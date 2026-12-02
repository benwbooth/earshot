//! Songs kept on the device: collections (a mix, a playlist, an album, liked
//! songs) chosen to work offline, downloaded one at a time from the same
//! places the player streams them from. The player plays a kept copy first.
//!
//! On disk: `<data_dir>/offline/index.json` and one audio file per song.

use crate::{encode, runtime, EarshotClient};
use serde_json::{json, Value};
use std::collections::{BTreeMap, HashSet, VecDeque};
use std::path::PathBuf;
use std::sync::{Arc, Mutex};

/// Told when what's kept (or being fetched) changed.
#[cfg_attr(feature = "uniffi", uniffi::export(with_foreign))]
pub trait OfflineListener: Send + Sync {
    /// OfflineStatus as JSON: { collections: [{id, name, total, kept}], active, queued, failed }.
    fn changed(&self, status_json: String);
}

#[derive(Default)]
struct Index {
    /// Collection id → (name, its songs).
    collections: BTreeMap<String, (String, Vec<Value>)>,
    /// Song key → file name.
    files: BTreeMap<String, String>,
}

struct State {
    index: Index,
    queue: VecDeque<Value>,
    active: Option<String>,
    failed: HashSet<String>,
    running: bool,
}

#[cfg_attr(feature = "uniffi", derive(uniffi::Object))]
pub struct OfflineStore {
    api: Arc<EarshotClient>,
    dir: PathBuf,
    state: Mutex<State>,
    listener: Mutex<Option<Arc<dyn OfflineListener>>>,
}

fn s(v: &Value, k: &str) -> String {
    v[k].as_str().map(str::to_owned).unwrap_or_else(|| if v[k].is_number() { v[k].to_string() } else { String::new() })
}

/// A file name from a song key ("dz:123" → "dz_123").
fn file_stem(key: &str) -> String {
    key.chars().map(|c| if c.is_ascii_alphanumeric() || c == '-' || c == '_' { c } else { '_' }).collect()
}

#[cfg_attr(feature = "uniffi", uniffi::export)]
impl OfflineStore {
    #[cfg_attr(feature = "uniffi", uniffi::constructor)]
    pub fn new(api: Arc<EarshotClient>, data_dir: String) -> Arc<Self> {
        let dir = PathBuf::from(data_dir).join("offline");
        let _ = std::fs::create_dir_all(&dir);
        let mut index = Index::default();
        if let Some(v) = std::fs::read_to_string(dir.join("index.json")).ok().and_then(|t| serde_json::from_str::<Value>(&t).ok()) {
            for c in v["collections"].as_array().into_iter().flatten() {
                index.collections.insert(s(c, "id"), (s(c, "name"), c["tracks"].as_array().cloned().unwrap_or_default()));
            }
            for (k, f) in v["files"].as_object().into_iter().flatten() {
                if let Some(f) = f.as_str() {
                    if dir.join(f).is_file() {
                        index.files.insert(k.clone(), f.to_owned());
                    }
                }
            }
        }
        Arc::new(OfflineStore {
            api,
            dir,
            state: Mutex::new(State { index, queue: VecDeque::new(), active: None, failed: HashSet::new(), running: false }),
            listener: Mutex::new(None),
        })
    }

    pub fn set_listener(&self, listener: Arc<dyn OfflineListener>) {
        *self.listener.lock().unwrap() = Some(listener);
        self.publish();
    }

    /// Keep these songs as collection `id` (replacing what it held), and
    /// fetch the ones not kept yet.
    pub fn keep(self: Arc<Self>, id: String, name: String, tracks_json: String) {
        let tracks: Vec<Value> = serde_json::from_str(&tracks_json).unwrap_or_default();
        {
            let mut st = self.state.lock().unwrap();
            st.index.collections.insert(id, (name, tracks.clone()));
            for t in tracks {
                let key = s(&t, "key");
                // Mixcloud shows play live through the relay; they can't be kept.
                if key.is_empty() || st.index.files.contains_key(&key) || t["service"] == "mixcloud" {
                    continue;
                }
                if !st.queue.iter().any(|q| s(q, "key") == key) {
                    st.failed.remove(&key);
                    st.queue.push_back(t);
                }
            }
        }
        self.save();
        self.publish();
        self.run();
    }

    /// Stop keeping collection `id`; songs no other collection keeps are deleted.
    pub fn remove(self: Arc<Self>, id: String) {
        {
            let mut st = self.state.lock().unwrap();
            st.index.collections.remove(&id);
            let wanted: HashSet<String> = st.index.collections.values().flat_map(|(_, ts)| ts.iter().map(|t| s(t, "key"))).collect();
            st.queue.retain(|t| wanted.contains(&s(t, "key")));
            let gone: Vec<(String, String)> = st.index.files.iter().filter(|(k, _)| !wanted.contains(*k)).map(|(k, f)| (k.clone(), f.clone())).collect();
            for (k, f) in gone {
                let _ = std::fs::remove_file(self.dir.join(&f));
                st.index.files.remove(&k);
            }
        }
        self.save();
        self.publish();
    }

    pub fn is_kept(&self, id: String) -> bool {
        self.state.lock().unwrap().index.collections.contains_key(&id)
    }

    /// A kept song's file ("" when it isn't kept).
    pub fn local_path(&self, key: String) -> String {
        let st = self.state.lock().unwrap();
        st.index.files.get(&key).map(|f| self.dir.join(f).to_string_lossy().into_owned()).unwrap_or_default()
    }

    /// A kept collection's songs (to play offline).
    pub fn tracks(&self, id: String) -> String {
        let st = self.state.lock().unwrap();
        json!(st.index.collections.get(&id).map(|(_, t)| t.clone()).unwrap_or_default()).to_string()
    }

    pub fn status(&self) -> String {
        status(&self.state.lock().unwrap()).to_string()
    }

    /// Retry the songs that couldn't be fetched.
    pub fn retry(self: Arc<Self>) {
        {
            let mut st = self.state.lock().unwrap();
            st.failed.clear();
            let missing: Vec<Value> = st
                .index
                .collections
                .values()
                .flat_map(|(_, ts)| ts.iter().cloned())
                .filter(|t| !t["service"].eq("mixcloud"))
                .collect();
            for t in missing {
                let key = s(&t, "key");
                if !st.index.files.contains_key(&key) && !st.queue.iter().any(|q| s(q, "key") == key) {
                    st.queue.push_back(t);
                }
            }
        }
        self.publish();
        self.run();
    }
}

fn status(st: &State) -> Value {
    let collections: Vec<Value> = st
        .index
        .collections
        .iter()
        .map(|(id, (name, ts))| {
            let kept = ts.iter().filter(|t| st.index.files.contains_key(&s(t, "key"))).count();
            json!({ "id": id, "name": name, "total": ts.len(), "kept": kept })
        })
        .collect();
    json!({ "collections": collections, "active": st.active, "queued": st.queue.len(), "failed": st.failed.len() })
}

impl OfflineStore {
    fn publish(&self) {
        let text = self.status();
        if let Some(l) = self.listener.lock().unwrap().clone() {
            l.changed(text);
        }
    }

    fn save(&self) {
        let v = {
            let st = self.state.lock().unwrap();
            let collections: Vec<Value> = st.index.collections.iter().map(|(id, (name, ts))| json!({ "id": id, "name": name, "tracks": ts })).collect();
            json!({ "collections": collections, "files": st.index.files })
        };
        let path = self.dir.join("index.json");
        let tmp = path.with_extension("tmp");
        if std::fs::write(&tmp, v.to_string()).is_ok() {
            let _ = std::fs::rename(tmp, path);
        }
    }

    /// Fetch the queue, one song at a time.
    fn run(self: Arc<Self>) {
        {
            let mut st = self.state.lock().unwrap();
            if st.running {
                return;
            }
            st.running = true;
        }
        runtime().spawn(async move {
            loop {
                let next = {
                    let mut st = self.state.lock().unwrap();
                    let n = st.queue.pop_front();
                    st.active = n.as_ref().map(|t| s(t, "title"));
                    if n.is_none() {
                        st.running = false;
                    }
                    n
                };
                self.publish();
                let Some(track) = next else { return };
                let key = s(&track, "key");
                match self.fetch(&track).await {
                    Ok(file) => {
                        self.state.lock().unwrap().index.files.insert(key, file);
                        self.save();
                    }
                    Err(_) => {
                        self.state.lock().unwrap().failed.insert(key);
                    }
                }
            }
        });
    }

    /// Download one song from the first of its sources that works.
    async fn fetch(&self, track: &Value) -> Result<String, String> {
        let stem = file_stem(&s(track, "key"));
        for url in sources(&self.api, track).await {
            let Ok(resp) = self.api.http().get(&url).timeout(std::time::Duration::from_secs(600)).send().await else { continue };
            if !resp.status().is_success() {
                continue;
            }
            let ext = match resp.headers().get(reqwest::header::CONTENT_TYPE).and_then(|v| v.to_str().ok()).unwrap_or("") {
                t if t.contains("mp4") || t.contains("m4a") || t.contains("aac") => "m4a",
                t if t.contains("ogg") => "ogg",
                t if t.contains("flac") => "flac",
                t if t.contains("wav") => "wav",
                _ => "mp3",
            };
            let Ok(bytes) = resp.bytes().await else { continue };
            // A few kilobytes is an error page, not a song.
            if bytes.len() < 32 * 1024 {
                continue;
            }
            let name = format!("{stem}.{ext}");
            let tmp = self.dir.join(format!("{name}.part"));
            std::fs::write(&tmp, &bytes).map_err(|e| e.to_string())?;
            std::fs::rename(&tmp, self.dir.join(&name)).map_err(|e| e.to_string())?;
            return Ok(name);
        }
        Err("no source worked".into())
    }
}

/// Where a song can be fetched from, best first: the same choices the
/// player makes (its YouTube videos through the server, SoundCloud through
/// the server, Bandcamp's and the Archive's own files), then the same song
/// elsewhere. Mixcloud's relay is live, so it has none.
pub(crate) async fn sources(api: &Arc<EarshotClient>, track: &Value) -> Vec<String> {
    let mut out = Vec::new();
    match track["service"].as_str().unwrap_or("") {
        "mixcloud" => {}
        "soundcloud" => out.push(api.url(&format!("/api/soundcloud-audio?id={}", encode(&s(track, "soundcloudId"))))),
        "archive" | "reddit" => out.push(s(track, "streamUrl")),
        "bandcamp" => {
            if let Ok(r) = api.call_value("stream", &json!({ "track": track })).await {
                out.push(s(&r, "url"));
            }
        }
        _ => {
            let videos: Vec<String> = match track["youtubeId"].as_str().filter(|v| !v.is_empty()) {
                Some(v) => vec![v.to_owned()],
                None => api
                    .call_value("resolve", &json!({ "track": track }))
                    .await
                    .map(|r| r["videos"].as_array().into_iter().flatten().filter_map(|v| v.as_str().map(str::to_owned)).collect())
                    .unwrap_or_default(),
            };
            for v in videos.iter().take(3) {
                out.push(api.url(&format!("/api/youtube-audio?v={}", encode(v))));
            }
            if track["service"].is_null() {
                if let Ok(other) = api.call_value("elsewhere", &json!({ "track": track })).await {
                    if !other.is_null() {
                        out.extend(Box::pin(sources(api, &other)).await);
                    }
                }
            }
        }
    }
    out.retain(|u| !u.is_empty());
    out
}
