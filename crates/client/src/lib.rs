//! Earshot for native apps: the server's API (the same `call(method, args)`
//! the web version uses) and [`player::EarshotPlayer`], the player's logic.
//!
//! Everything JSON stays JSON: the core and server speak it, and the app
//! decodes what it shows. The work runs on this crate's own Tokio runtime;
//! the app gets answers as futures (async in Swift) and listeners.

pub mod offline;
pub mod player;

use futures_util::StreamExt;
use serde_json::Value;
use std::sync::{Arc, Mutex, OnceLock};
use std::time::Duration;

#[cfg(feature = "uniffi")]
uniffi::setup_scaffolding!();

#[derive(Debug, thiserror::Error)]
#[cfg_attr(feature = "uniffi", derive(uniffi::Error))]
pub enum EarshotError {
    /// The server couldn't be reached.
    #[error("Can't reach Earshot's server: {message}")]
    Offline { message: String },
    /// The server (or the site behind it) said no.
    #[error("{message}")]
    Failed { message: String },
}

pub(crate) fn runtime() -> &'static tokio::runtime::Runtime {
    static RT: OnceLock<tokio::runtime::Runtime> = OnceLock::new();
    RT.get_or_init(|| {
        let _ = rustls::crypto::ring::default_provider().install_default();
        tokio::runtime::Builder::new_multi_thread()
            .worker_threads(2)
            .thread_name("earshot-client")
            .enable_all()
            .build()
            .expect("tokio runtime")
    })
}

/// Told when the library (likes, playlists, history) changed, here or on
/// another device.
#[cfg_attr(feature = "uniffi", uniffi::export(with_foreign))]
pub trait LibraryListener: Send + Sync {
    fn library_changed(&self);
}

#[cfg_attr(feature = "uniffi", derive(uniffi::Object))]
pub struct EarshotClient {
    base: String,
    http: reqwest::Client,
    events: Mutex<Option<tokio::task::JoinHandle<()>>>,
}

#[cfg_attr(feature = "uniffi", uniffi::export(async_runtime = "tokio"))]
impl EarshotClient {
    /// `base_url`: Earshot's server ("https://earshot.example.org").
    #[cfg_attr(feature = "uniffi", uniffi::constructor)]
    pub fn new(base_url: String) -> Arc<Self> {
        let _ = runtime();
        let http = reqwest::Client::builder()
            .connect_timeout(Duration::from_secs(10))
            .timeout(Duration::from_secs(90))
            .build()
            .expect("http client");
        Arc::new(EarshotClient { base: base_url.trim_end_matches('/').to_string(), http, events: Mutex::new(None) })
    }

    pub fn base_url(&self) -> String {
        self.base.clone()
    }

    /// Any of the core's methods ("home", "search", "album", "library", …)
    /// with JSON arguments; JSON back.
    pub async fn call(&self, method: String, args_json: String) -> Result<String, EarshotError> {
        let args: Value = if args_json.trim().is_empty() { Value::Null } else { serde_json::from_str(&args_json).map_err(|e| EarshotError::Failed { message: e.to_string() })? };
        self.call_value(&method, &args).await.map(|v| v.to_string())
    }

    /// The server's version (checks it's reachable).
    pub async fn version(&self) -> Result<String, EarshotError> {
        let resp = self.http.get(format!("{}/api/version", self.base)).send().await.map_err(offline)?;
        resp.text().await.map_err(offline)
    }

    /// Follow the library's changes until `stop_events`.
    pub fn start_events(&self, listener: Arc<dyn LibraryListener>) {
        self.stop_events();
        let (http, url) = (self.http.clone(), format!("{}/api/events", self.base));
        let task = runtime().spawn(async move {
            loop {
                if let Ok(resp) = http.get(&url).timeout(Duration::from_secs(24 * 3600)).send().await {
                    let mut stream = resp.bytes_stream();
                    while let Some(Ok(chunk)) = stream.next().await {
                        if String::from_utf8_lossy(&chunk).contains("event: library") {
                            listener.library_changed();
                        }
                    }
                }
                tokio::time::sleep(Duration::from_secs(5)).await;
            }
        });
        *self.events.lock().unwrap() = Some(task);
    }

    pub fn stop_events(&self) {
        if let Some(t) = self.events.lock().unwrap().take() {
            t.abort();
        }
    }
}

impl EarshotClient {
    pub(crate) async fn call_value(&self, method: &str, args: &Value) -> Result<Value, EarshotError> {
        let resp = self.http.post(format!("{}/api/{method}", self.base)).json(args).send().await.map_err(offline)?;
        let ok = resp.status().is_success();
        let value: Value = resp.json().await.map_err(|e| EarshotError::Failed { message: format!("unexpected reply: {e}") })?;
        if ok {
            Ok(value)
        } else {
            Err(EarshotError::Failed { message: value["error"].as_str().unwrap_or("Earshot's server refused").to_string() })
        }
    }

    /// Fire and forget (history, unplayable marks, warm-ups).
    pub(crate) fn send(self: &Arc<Self>, method: &str, args: Value) {
        let (me, method) = (self.clone(), method.to_string());
        runtime().spawn(async move {
            let _ = me.call_value(&method, &args).await;
        });
    }

    /// A GET that only warms the server's cache (the next song's audio).
    pub(crate) fn warm(self: &Arc<Self>, path: String) {
        let me = self.clone();
        runtime().spawn(async move {
            let _ = me.http.get(format!("{}{path}", me.base)).send().await;
        });
    }

    pub(crate) fn http(&self) -> &reqwest::Client {
        &self.http
    }

    pub(crate) fn url(&self, path: &str) -> String {
        format!("{}{path}", self.base)
    }
}

fn offline(e: reqwest::Error) -> EarshotError {
    EarshotError::Offline { message: e.without_url().to_string() }
}

/// Percent-encoding for query values.
pub(crate) fn encode(s: &str) -> String {
    let mut out = String::with_capacity(s.len());
    for b in s.bytes() {
        match b {
            b'A'..=b'Z' | b'a'..=b'z' | b'0'..=b'9' | b'-' | b'_' | b'.' | b'~' => out.push(b as char),
            _ => out.push_str(&format!("%{b:02X}")),
        }
    }
    out
}

/// "3:07", "1:02:03".
#[cfg_attr(feature = "uniffi", uniffi::export)]
pub fn format_duration(seconds: f64) -> String {
    let s = seconds.max(0.0).round() as u64;
    if s >= 3600 { format!("{}:{:02}:{:02}", s / 3600, s / 60 % 60, s % 60) } else { format!("{}:{:02}", s / 60, s % 60) }
}

/// A bigger copy of an artwork address where the site has one (Deezer's
/// 250px covers → 1000px, YouTube's thumbnails → high resolution).
#[cfg_attr(feature = "uniffi", uniffi::export)]
pub fn bigger_artwork(url: String) -> String {
    if url.contains("dzcdn.net") {
        return url.replace("/250x250-", "/1000x1000-").replace("/56x56-", "/1000x1000-");
    }
    if url.contains("ytimg.com") {
        return url.replace("/default.jpg", "/hqdefault.jpg").replace("/mqdefault.jpg", "/hqdefault.jpg");
    }
    url
}
