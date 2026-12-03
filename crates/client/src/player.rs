//! The player's logic for native apps, as the web version plays on iPhones:
//! every song is audio from a URL, found here; the app's audio engine only
//! loads, plays and reports back.
//!
//! Where a song plays from (as `crates/web/src/player.rs` decides on iOS):
//! - YouTube videos: the server's `/api/youtube-audio`, then its relay;
//! - catalogue songs: the videos `resolve` finds, one after another, then the
//!   same song on SoundCloud or Bandcamp (`elsewhere`);
//! - SoundCloud: `/api/soundcloud-audio`; Mixcloud: the relay;
//! - Bandcamp: the address `stream` gives; Internet Archive / Reddit: theirs.
//! A song nothing plays is marked unplayable and skipped. Chapters of a long
//! video play their stretch of it. A play is recorded after 30 s (or half a
//! short song); random radio fetches more before the queue runs out.

use crate::{encode, runtime, EarshotClient};
use serde_json::{json, Value};
use std::collections::{HashMap, HashSet};
use std::sync::{Arc, Mutex};
use std::time::{Duration, Instant};

/// The app's audio engine.
#[cfg_attr(feature = "uniffi", uniffi::export(with_foreign))]
pub trait PlayerEngine: Send + Sync {
    /// Load `url` and start playing from `start_seconds` at `gain_db`
    /// (volume leveling; 0 = as is).
    fn load(&self, url: String, start_seconds: f64, gain_db: f64);
    fn play(&self);
    fn pause(&self);
    fn seek(&self, seconds: f64);
    fn stop(&self);
    /// Everything shown changed: PlayerSnapshot as JSON.
    fn changed(&self, snapshot_json: String);
}

struct State {
    queue: Vec<Value>,
    index: i64,
    context: String,
    playing: bool,
    loading: bool,
    started: bool,
    error: String,
    position: f64,
    /// A seek the audio hasn't reached yet (seconds into the song, when):
    /// the position stays there meanwhile, so a scrubber doesn't snap back
    /// while the server fetches that part.
    seeking: Option<(f64, Instant)>,
    duration: f64,
    shuffle: bool,
    /// 0 off, 1 all, 2 one.
    repeat: u8,
    radio: bool,
    radio_loading: bool,
    leveling: bool,
    /// Bumped on every new choice; late answers to an older one are dropped.
    request: u64,
    /// The current song's YouTube videos to try and which one is loaded.
    candidates: Vec<String>,
    candidate: usize,
    /// What's loaded: a video id, or "soundcloud:…", "relay:…", "audio:…".
    loaded: String,
    relay_tried: String,
    elsewhere_tried: String,
    failures: u32,
    unrecorded: Option<Value>,
    /// Song key → its videos (from `resolve`).
    found: HashMap<String, Vec<String>>,
    /// Song key → Bandcamp stream address and when it was given.
    streams: HashMap<String, (String, Instant)>,
    looking: HashSet<String>,
    relay_count: u32,
}

#[cfg_attr(feature = "uniffi", derive(uniffi::Object))]
pub struct EarshotPlayer {
    api: Arc<EarshotClient>,
    engine: Arc<dyn PlayerEngine>,
    state: Mutex<State>,
    save_path: Option<std::path::PathBuf>,
    /// Songs kept on the device: played from there first.
    offline: Mutex<Option<Arc<crate::offline::OfflineStore>>>,
}

fn s(v: &Value, k: &str) -> String {
    v[k].as_str().map(str::to_owned).unwrap_or_else(|| if v[k].is_number() { v[k].to_string() } else { String::new() })
}
fn num(v: &Value, k: &str) -> f64 {
    v[k].as_f64().unwrap_or(0.0)
}

#[cfg_attr(feature = "uniffi", uniffi::export)]
impl EarshotPlayer {
    /// `data_dir`: where the queue is kept between launches ("" not kept).
    #[cfg_attr(feature = "uniffi", uniffi::constructor)]
    pub fn new(api: Arc<EarshotClient>, engine: Arc<dyn PlayerEngine>, data_dir: String) -> Arc<Self> {
        let save_path = (!data_dir.is_empty()).then(|| std::path::PathBuf::from(&data_dir).join("earshot-queue.json"));
        let mut st = State {
            queue: vec![],
            index: -1,
            context: String::new(),
            playing: false,
            loading: false,
            started: false,
            error: String::new(),
            position: 0.0,
            seeking: None,
            duration: 0.0,
            shuffle: false,
            repeat: 0,
            radio: false,
            radio_loading: false,
            leveling: false,
            request: 0,
            candidates: vec![],
            candidate: 0,
            loaded: String::new(),
            relay_tried: String::new(),
            elsewhere_tried: String::new(),
            failures: 0,
            unrecorded: None,
            found: HashMap::new(),
            streams: HashMap::new(),
            looking: HashSet::new(),
            relay_count: 0,
        };
        // The queue left from last time (not playing until asked).
        if let Some(saved) = save_path.as_ref().and_then(|p| std::fs::read_to_string(p).ok()).and_then(|t| serde_json::from_str::<Value>(&t).ok()) {
            st.queue = saved["queue"].as_array().cloned().unwrap_or_default();
            st.index = saved["index"].as_i64().unwrap_or(-1).min(st.queue.len() as i64 - 1);
            st.context = s(&saved, "context");
            st.position = num(&saved, "position");
            st.shuffle = saved["shuffle"].as_bool().unwrap_or(false);
            st.repeat = saved["repeat"].as_u64().unwrap_or(0) as u8;
            st.leveling = saved["leveling"].as_bool().unwrap_or(false);
        }
        let me = Arc::new(EarshotPlayer { api, engine, state: Mutex::new(st), save_path, offline: Mutex::new(None) });
        me.publish();
        me
    }

    /// Play kept songs from this store (offline) before streaming.
    pub fn set_offline(&self, store: Arc<crate::offline::OfflineStore>) {
        *self.offline.lock().unwrap() = Some(store);
    }

    /// Play `tracks_json` (an array of songs) from `start`; `context` names
    /// where they came from ("album:…", "playlist:…", "search").
    pub fn play_tracks(self: Arc<Self>, tracks_json: String, start: u32, context: String) {
        let tracks: Vec<Value> = serde_json::from_str(&tracks_json).unwrap_or_default();
        if tracks.is_empty() {
            return;
        }
        {
            let mut st = self.state.lock().unwrap();
            st.queue = tracks;
            st.index = (start as i64).min(st.queue.len() as i64 - 1);
            st.context = context;
            st.radio = false;
            st.failures = 0;
            st.position = 0.0;
            if st.shuffle {
                let i = st.index as usize;
                let current = st.queue.remove(i);
                fastrand::shuffle(&mut st.queue);
                st.queue.insert(0, current);
                st.index = 0;
            }
        }
        self.start_current(0.0);
    }

    /// Random radio from a song: it plays, then songs like it, forever.
    pub fn start_radio(self: Arc<Self>, track_json: String) {
        let Ok(track) = serde_json::from_str::<Value>(&track_json) else { return };
        {
            let mut st = self.state.lock().unwrap();
            st.queue = vec![track];
            st.index = 0;
            st.context = "radio".into();
            st.radio = true;
            st.failures = 0;
        }
        self.clone().start_current(0.0);
        self.extend_radio();
    }

    /// Add songs after the current one ("Play Next") or at the end.
    pub fn enqueue(self: Arc<Self>, tracks_json: String, next: bool) {
        let tracks: Vec<Value> = serde_json::from_str(&tracks_json).unwrap_or_default();
        let empty = {
            let mut st = self.state.lock().unwrap();
            let empty = st.queue.is_empty();
            let at = if next && st.index >= 0 { (st.index + 1) as usize } else { st.queue.len() };
            for (i, t) in tracks.into_iter().enumerate() {
                st.queue.insert(at + i, t);
            }
            if empty {
                st.index = 0;
            }
            empty
        };
        if empty {
            self.start_current(0.0);
        } else {
            self.publish();
        }
    }

    pub fn remove_from_queue(self: Arc<Self>, index: u32) {
        let restart = {
            let mut st = self.state.lock().unwrap();
            let i = index as i64;
            if i < 0 || i >= st.queue.len() as i64 {
                return;
            }
            st.queue.remove(i as usize);
            if i < st.index {
                st.index -= 1;
                false
            } else {
                i == st.index
            }
        };
        if restart {
            self.start_current(0.0);
        } else {
            self.publish();
        }
    }

    pub fn move_in_queue(self: Arc<Self>, from: u32, to: u32) {
        let mut st = self.state.lock().unwrap();
        let (from, to) = (from as usize, to as usize);
        if from >= st.queue.len() || to > st.queue.len() {
            return;
        }
        let t = st.queue.remove(from);
        let to = if to > from { to - 1 } else { to };
        st.queue.insert(to, t);
        let idx = st.index as usize;
        st.index = if from == idx { to as i64 } else if from < idx && to >= idx { st.index - 1 } else if from > idx && to <= idx { st.index + 1 } else { st.index };
        drop(st);
        self.publish();
    }

    pub fn toggle(self: Arc<Self>) {
        let (playing, started, has) = {
            let st = self.state.lock().unwrap();
            (st.playing, st.started || st.loading, st.index >= 0)
        };
        if !has {
            return;
        }
        if playing {
            self.pause();
        } else if started {
            self.state.lock().unwrap().playing = true;
            self.engine.play();
            self.publish();
        } else {
            // The song left from last time: from where it was.
            let at = self.state.lock().unwrap().position;
            self.start_current(at);
        }
    }

    pub fn play(self: Arc<Self>) {
        if !self.state.lock().unwrap().playing {
            self.toggle();
        }
    }

    pub fn pause(self: Arc<Self>) {
        self.state.lock().unwrap().playing = false;
        self.engine.pause();
        self.publish();
    }

    pub fn next(self: Arc<Self>) {
        self.advance(false);
    }

    pub fn previous(self: Arc<Self>) {
        let (position, index) = {
            let st = self.state.lock().unwrap();
            (st.position, st.index)
        };
        if position > 3.0 || index <= 0 {
            self.seek(0.0);
            return;
        }
        self.jump(index as u32 - 1);
    }

    pub fn jump(self: Arc<Self>, index: u32) {
        {
            let mut st = self.state.lock().unwrap();
            if index as usize >= st.queue.len() {
                return;
            }
            st.index = index as i64;
            st.failures = 0;
        }
        self.start_current(0.0);
    }

    /// Seconds from the start of the current song (which may be a chapter).
    pub fn seek(self: Arc<Self>, seconds: f64) {
        let start = {
            let mut st = self.state.lock().unwrap();
            if !st.started && !st.loading {
                st.position = seconds.max(0.0);
                drop(st);
                self.publish();
                return;
            }
            st.position = seconds.max(0.0);
            st.seeking = Some((st.position, Instant::now()));
            current(&st).map(|t| num(&t, "start")).unwrap_or(0.0)
        };
        self.engine.seek(start + seconds.max(0.0));
        self.publish();
    }

    pub fn set_shuffle(self: Arc<Self>, on: bool) {
        let mut st = self.state.lock().unwrap();
        if st.shuffle == on {
            return;
        }
        st.shuffle = on;
        if on && st.index >= 0 {
            let i = st.index as usize;
            let mut rest = st.queue.split_off(i + 1);
            fastrand::shuffle(&mut rest);
            st.queue.extend(rest);
        }
        drop(st);
        self.publish();
    }

    /// 0 off, 1 the whole queue, 2 this song.
    pub fn set_repeat(self: Arc<Self>, mode: u8) {
        self.state.lock().unwrap().repeat = mode.min(2);
        self.publish();
    }

    pub fn set_radio(self: Arc<Self>, on: bool) {
        self.state.lock().unwrap().radio = on;
        self.publish();
        if on {
            self.extend_radio();
        }
    }

    /// Volume leveling (each song brought to the same loudness).
    pub fn set_leveling(self: Arc<Self>, on: bool) {
        self.state.lock().unwrap().leveling = on;
        self.publish();
    }

    // ---- from the audio engine ----

    /// The loaded audio started playing.
    pub fn engine_started(self: Arc<Self>) {
        let (track, loaded, catalogue) = {
            let mut st = self.state.lock().unwrap();
            if st.started {
                return;
            }
            st.started = true;
            st.loading = false;
            st.failures = 0;
            st.error.clear();
            let track = current(&st);
            st.unrecorded = track.clone();
            let catalogue = track.as_ref().map(|t| s(t, "youtubeId").is_empty() && t["service"].is_null()).unwrap_or(false);
            (track, st.loaded.clone(), catalogue)
        };
        // The video that played a catalogue song is remembered for next time.
        if let (Some(t), true) = (&track, catalogue && !loaded.contains(':') && !loaded.is_empty()) {
            self.api.send("rememberVideo", json!({ "key": s(t, "key"), "video": loaded }));
        }
        self.publish();
        self.prefetch();
    }

    /// Where playback is (seconds into the loaded audio) and how long it is.
    pub fn engine_position(self: Arc<Self>, seconds: f64, duration: f64) {
        let (record, at_end) = {
            let mut st = self.state.lock().unwrap();
            let Some(track) = current(&st) else { return };
            let start = num(&track, "start");
            let at = (seconds - start).max(0.0);
            match st.seeking {
                Some((target, when)) if (at - target).abs() > 2.0 && when.elapsed() < Duration::from_secs(30) => {}
                _ => {
                    st.seeking = None;
                    st.position = at;
                }
            }
            let end = num(&track, "end");
            st.duration = if end > 0.0 { end - start } else if duration > 0.0 { duration - start } else { num(&track, "duration") };
            let record = st.unrecorded.as_ref().filter(|u| s(u, "key") == s(&track, "key")).is_some()
                && st.position >= 30f64.min((st.duration / 2.0).max(5.0));
            let unrecorded = if record { st.unrecorded.take() } else { None };
            let at_end = end > 0.0 && st.started && seconds >= end - 0.2;
            (unrecorded.map(|u| (u, st.loaded.clone())), at_end)
        };
        if let Some((track, loaded)) = record {
            let video = if loaded.contains(':') { String::new() } else { loaded };
            self.api.send("recordPlay", json!({ "track": track, "video": video }));
        }
        if at_end {
            self.advance(true);
        } else {
            self.publish_throttled();
        }
    }

    pub fn engine_ended(self: Arc<Self>) {
        self.advance(true);
    }

    /// The loaded audio couldn't play: try the next way, else give up on it.
    pub fn engine_failed(self: Arc<Self>, reason: String) {
        // A SoundCloud song that won't play (encrypted, or refused): the same
        // song on YouTube instead, as for a catalogue song (as the web does).
        let soundcloud = {
            let st = self.state.lock().unwrap();
            current(&st).filter(|t| s(t, "service") == "soundcloud").map(|_| st.position)
        };
        if let Some(at) = soundcloud {
            self.play_as_catalogue(at);
            return;
        }
        let next = {
            let mut st = self.state.lock().unwrap();
            let Some(track) = current(&st) else { return };
            let loaded = st.loaded.clone();
            let youtube = !loaded.is_empty() && !loaded.contains(':');
            if youtube && st.relay_tried != loaded {
                // The server's relay plays videos it can't fetch the audio of.
                st.relay_tried = loaded.clone();
                st.relay_count += 1;
                Step::Load(self.api.url(&format!("/api/relay?v={}&t={:.1}&n={}", encode(&loaded), num(&track, "start") + st.position, st.relay_count)), format!("relay:{loaded}"))
            } else if track["service"].is_null() && st.candidate + 1 < st.candidates.len() {
                // Another upload of the same song.
                st.candidate += 1;
                let video = st.candidates[st.candidate].clone();
                Step::Video(video)
            } else if track["service"].is_null() && num(&track, "start") == 0.0 && st.elsewhere_tried != s(&track, "key") {
                st.elsewhere_tried = s(&track, "key");
                Step::Elsewhere(track)
            } else {
                Step::Fail(format!("Couldn't play \"{}\". ({reason})", s(&track, "title")))
            }
        };
        match next {
            Step::Load(url, loaded) => self.load(url, loaded),
            Step::Video(v) => self.load_video(&v),
            Step::Elsewhere(track) => {
                let (me, request) = (self.clone(), self.state.lock().unwrap().request);
                runtime().spawn(async move {
                    let found = me.api.call_value("elsewhere", &json!({ "track": track })).await.ok().filter(|v| !v.is_null());
                    if me.state.lock().unwrap().request != request {
                        return;
                    }
                    match found {
                        Some(song) => {
                            {
                                let mut st = me.state.lock().unwrap();
                                let i = st.index as usize;
                                if let Some(slot) = st.queue.get_mut(i) {
                                    *slot = song;
                                }
                            }
                            me.start_current(0.0);
                        }
                        None => me.fail(format!("Couldn't play \"{}\".", s(&track, "title"))),
                    }
                });
            }
            Step::Fail(message) => self.fail(message),
        }
    }

    /// Everything shown, as JSON (also sent to the engine on every change).
    pub fn snapshot(&self) -> String {
        snapshot(&self.state.lock().unwrap()).to_string()
    }
}

enum Step {
    Load(String, String),
    Video(String),
    Elsewhere(Value),
    Fail(String),
}

fn current(st: &State) -> Option<Value> {
    (st.index >= 0).then(|| st.queue.get(st.index as usize).cloned()).flatten()
}

fn snapshot(st: &State) -> Value {
    json!({
        "queue": st.queue,
        "index": st.index,
        "context": st.context,
        "track": current(st),
        "playing": st.playing,
        "loading": st.loading,
        "error": st.error,
        "position": st.position,
        "duration": st.duration,
        "shuffle": st.shuffle,
        "repeat": st.repeat,
        "radio": st.radio,
        "radioLoading": st.radio_loading,
        "leveling": st.leveling,
    })
}

impl EarshotPlayer {
    fn publish(&self) {
        let (snap, save) = {
            let st = self.state.lock().unwrap();
            let save = json!({ "queue": st.queue, "index": st.index, "context": st.context, "position": st.position, "shuffle": st.shuffle, "repeat": st.repeat, "leveling": st.leveling });
            (snapshot(&st).to_string(), save)
        };
        self.engine.changed(snap);
        if let Some(path) = &self.save_path {
            let path = path.clone();
            runtime().spawn_blocking(move || {
                let tmp = path.with_extension("tmp");
                if std::fs::write(&tmp, save.to_string()).is_ok() {
                    let _ = std::fs::rename(tmp, path);
                }
            });
        }
    }

    /// Position ticks: at most a few snapshots a second.
    fn publish_throttled(&self) {
        static LAST: Mutex<Option<Instant>> = Mutex::new(None);
        let mut last = LAST.lock().unwrap();
        if last.is_none_or(|t| t.elapsed() > Duration::from_millis(400)) {
            *last = Some(Instant::now());
            drop(last);
            self.publish();
        }
    }

    fn advance(self: Arc<Self>, automatic: bool) {
        enum Next {
            Again,
            Jump(u32),
            Radio,
            Stop,
            Nothing,
        }
        let next = {
            let st = self.state.lock().unwrap();
            let len = st.queue.len() as i64;
            if len == 0 {
                Next::Nothing
            } else if automatic && st.repeat == 2 {
                Next::Again
            } else if st.index + 1 < len {
                Next::Jump((st.index + 1) as u32)
            } else if st.repeat == 1 {
                Next::Jump(0)
            } else if st.radio {
                Next::Radio
            } else if automatic {
                Next::Stop
            } else {
                Next::Nothing
            }
        };
        match next {
            Next::Again => {
                self.clone().seek(0.0);
                self.engine.play();
            }
            Next::Jump(i) => self.jump(i),
            Next::Radio => {
                self.state.lock().unwrap().loading = true;
                self.publish();
                self.extend_radio();
            }
            Next::Stop => {
                {
                    let mut st = self.state.lock().unwrap();
                    st.playing = false;
                    st.loading = false;
                }
                self.engine.pause();
                self.publish();
            }
            Next::Nothing => {}
        }
    }

    /// Load and play the current song from `at` seconds into it.
    fn start_current(self: Arc<Self>, at: f64) {
        let (track, request) = {
            let mut st = self.state.lock().unwrap();
            let Some(track) = current(&st) else { return };
            st.request += 1;
            st.started = false;
            st.loading = true;
            st.playing = true;
            st.error.clear();
            st.position = at;
            st.seeking = None;
            st.duration = num(&track, "duration");
            st.candidates.clear();
            st.candidate = 0;
            st.relay_tried.clear();
            (track, st.request)
        };
        self.publish();
        let start = num(&track, "start") + at;
        let key = s(&track, "key");
        // Kept on the device: no network needed.
        let kept = self.offline.lock().unwrap().as_ref().map(|o| o.local_path(key.clone())).unwrap_or_default();
        if !kept.is_empty() {
            self.load_at(format!("file://{}", kept.replace(' ', "%20")), format!("audio:{kept}"), start);
            return;
        }
        match track["service"].as_str().unwrap_or("") {
            // SoundCloud only streams it encrypted (DRM): the same song elsewhere.
            "soundcloud" if track["encrypted"].as_bool() == Some(true) => self.play_as_catalogue(at),
            "soundcloud" => {
                let id = s(&track, "soundcloudId");
                self.load_at(self.api.url(&format!("/api/soundcloud-audio?id={}", encode(&id))), format!("soundcloud:{id}"), start);
            }
            "mixcloud" => {
                let show = format!("mc:{}", s(&track, "mixcloudKey"));
                let n = {
                    let mut st = self.state.lock().unwrap();
                    st.relay_tried = show.clone();
                    st.relay_count += 1;
                    st.relay_count
                };
                self.load_at(self.api.url(&format!("/api/relay?v={}&t={start:.1}&n={n}", encode(&show))), format!("relay:{show}"), 0.0);
            }
            "archive" | "reddit" => {
                let url = s(&track, "streamUrl");
                self.load_at(url.clone(), format!("audio:{url}"), start);
            }
            "bandcamp" => {
                if let Some(url) = self.stream_for(&key) {
                    self.load_at(url.clone(), format!("audio:{url}"), start);
                    return;
                }
                let me = self.clone();
                runtime().spawn(async move {
                    let result = me.api.call_value("stream", &json!({ "track": track })).await;
                    if me.state.lock().unwrap().request != request {
                        return;
                    }
                    match result {
                        Ok(r) => {
                            let url = s(&r, "url");
                            me.state.lock().unwrap().streams.insert(key, (url.clone(), Instant::now()));
                            me.load_at(url.clone(), format!("audio:{url}"), start);
                        }
                        Err(e) => me.fail(e.to_string()),
                    }
                });
            }
            _ => {
                let known = track["youtubeId"].as_str().filter(|v| !v.is_empty()).map(|v| vec![v.to_owned()]).or_else(|| self.state.lock().unwrap().found.get(&key).cloned());
                if let Some(videos) = known.filter(|v| !v.is_empty()) {
                    self.start_videos(videos);
                    return;
                }
                let me = self.clone();
                runtime().spawn(async move {
                    let result = me.api.call_value("resolve", &json!({ "track": track })).await;
                    if me.state.lock().unwrap().request != request {
                        return;
                    }
                    match result {
                        Ok(r) => {
                            let videos: Vec<String> = r["videos"].as_array().into_iter().flatten().filter_map(|v| v.as_str().map(str::to_owned)).collect();
                            me.state.lock().unwrap().found.insert(key, videos.clone());
                            if videos.is_empty() {
                                me.engine_failed("no video".into());
                            } else {
                                me.start_videos(videos);
                            }
                        }
                        Err(e) => me.fail(e.to_string()),
                    }
                });
            }
        }
    }

    /// The current song looked up by artist and title (YouTube, then other
    /// sites) instead of played from its own service; it keeps its key, so
    /// likes, playlists and history still find it.
    fn play_as_catalogue(self: &Arc<Self>, at: f64) {
        {
            let mut st = self.state.lock().unwrap();
            let i = st.index as usize;
            if let Some(fields) = st.queue.get_mut(i).and_then(Value::as_object_mut) {
                for field in ["service", "soundcloudId", "youtubeId", "encrypted"] {
                    fields.remove(field);
                }
            }
        }
        self.clone().start_current(at);
    }

    fn start_videos(self: &Arc<Self>, videos: Vec<String>) {
        let Some(first) = videos.first().cloned() else { return };
        {
            let mut st = self.state.lock().unwrap();
            st.candidates = videos;
            st.candidate = 0;
        }
        self.load_video(&first);
    }

    fn load_video(self: &Arc<Self>, video: &str) {
        let start = {
            let st = self.state.lock().unwrap();
            current(&st).map(|t| num(&t, "start")).unwrap_or(0.0) + st.position
        };
        self.load_at(self.api.url(&format!("/api/youtube-audio?v={}", encode(video))), video.to_owned(), start);
    }

    fn load(self: &Arc<Self>, url: String, loaded: String) {
        // The relay starts where it's told (t=); the stream begins at 0.
        self.load_at(url, loaded, 0.0);
    }

    fn load_at(self: &Arc<Self>, url: String, loaded: String, start: f64) {
        let (leveling, track) = {
            let mut st = self.state.lock().unwrap();
            st.loaded = loaded.clone();
            st.started = false;
            (st.leveling, current(&st))
        };
        self.engine.load(url, start, 0.0);
        if leveling {
            if let Some(track) = track {
                self.level(loaded, track);
            }
        }
    }

    /// Volume leveling: how loud this song is, asked of the server.
    fn level(self: &Arc<Self>, id: String, track: Value) {
        let id = id.strip_prefix("relay:").map(str::to_owned).unwrap_or(id);
        let (me, request) = (self.clone(), self.state.lock().unwrap().request);
        runtime().spawn(async move {
            let Ok(r) = me.api.call_value("loudness", &json!({ "id": id, "track": track })).await else { return };
            if me.state.lock().unwrap().request != request {
                return;
            }
            // A video played from its audio file isn't leveled by YouTube's player.
            let raw = !id.contains(':');
            let gain = r[if raw { "raw" } else { "gain" }].as_f64().unwrap_or(0.0);
            // Apply by reloading the gain through the engine: the engine keeps
            // its source and only changes the volume.
            me.engine.changed(json!({ "gainDb": gain }).to_string());
        });
    }

    fn stream_for(&self, key: &str) -> Option<String> {
        self.state.lock().unwrap().streams.get(key).filter(|(_, at)| at.elapsed() < Duration::from_secs(3600)).map(|(u, _)| u.clone())
    }

    fn fail(self: &Arc<Self>, message: String) {
        let advance = {
            let mut st = self.state.lock().unwrap();
            st.loading = false;
            st.error = message;
            st.failures += 1;
            if let Some(t) = current(&st) {
                // Nothing plays it: left out of mixes and playlists until it does.
                self.api.send("setUnplayable", json!({ "key": s(&t, "key") }));
            }
            (st.failures < 3 && st.index + 1 < st.queue.len() as i64).then_some(st.request)
        };
        self.publish();
        if let Some(request) = advance {
            let me = self.clone();
            runtime().spawn(async move {
                tokio::time::sleep(Duration::from_millis(1200)).await;
                if me.state.lock().unwrap().request == request {
                    me.advance(true);
                }
            });
        }
    }

    /// Look up the next songs' sources while this one plays.
    fn prefetch(self: &Arc<Self>) {
        let (upcoming, radio_low) = {
            let st = self.state.lock().unwrap();
            let up: Vec<Value> = st.queue.iter().skip((st.index + 1).max(0) as usize).take(2).cloned().collect();
            (up, st.radio && st.index >= st.queue.len() as i64 - 2)
        };
        for track in upcoming {
            self.look_ahead(track);
        }
        if radio_low {
            self.clone().extend_radio();
        }
    }

    fn look_ahead(self: &Arc<Self>, track: Value) {
        let service = s(&track, "service");
        if let Some(video) = track["youtubeId"].as_str().filter(|v| !v.is_empty()) {
            self.api.warm(format!("/api/youtube-warm?v={}", encode(video)));
            return;
        }
        if service == "soundcloud" || ["mixcloud", "archive", "reddit"].contains(&service.as_str()) {
            return;
        }
        let key = s(&track, "key");
        {
            let mut st = self.state.lock().unwrap();
            if !st.looking.insert(key.clone()) || st.found.contains_key(&key) {
                return;
            }
        }
        let me = self.clone();
        runtime().spawn(async move {
            if service == "bandcamp" {
                if let Ok(r) = me.api.call_value("stream", &json!({ "track": track })).await {
                    me.state.lock().unwrap().streams.insert(key.clone(), (s(&r, "url"), Instant::now()));
                }
            } else if let Ok(r) = me.api.call_value("resolve", &json!({ "track": track })).await {
                let videos: Vec<String> = r["videos"].as_array().into_iter().flatten().filter_map(|v| v.as_str().map(str::to_owned)).collect();
                if let Some(first) = videos.first() {
                    me.api.warm(format!("/api/youtube-warm?v={}", encode(first)));
                }
                me.state.lock().unwrap().found.insert(key.clone(), videos);
            }
            me.state.lock().unwrap().looking.remove(&key);
        });
    }

    /// Random radio: more songs like the current one, before the queue runs out.
    fn extend_radio(self: Arc<Self>) {
        let (seed, video) = {
            let mut st = self.state.lock().unwrap();
            if !st.radio || st.radio_loading {
                return;
            }
            let Some(seed) = current(&st) else { return };
            st.radio_loading = true;
            let found = st.found.get(&s(&seed, "key")).and_then(|v| v.first().cloned());
            let video = seed["youtubeId"].as_str().filter(|v| !v.is_empty()).map(str::to_owned).or(found).unwrap_or_else(|| {
                if seed["service"].is_null() && !st.loaded.contains(':') { st.loaded.clone() } else { String::new() }
            });
            (seed, video)
        };
        self.publish();
        let me = self.clone();
        runtime().spawn(async move {
            let result = me.api.call_value("radioMore", &json!({ "track": seed, "video": video })).await;
            let resume = {
                let mut st = me.state.lock().unwrap();
                st.radio_loading = false;
                let waiting = st.loading && !st.started && st.index + 1 >= st.queue.len() as i64;
                if let Ok(r) = result {
                    let mut seen: HashSet<String> = HashSet::new();
                    for t in &st.queue {
                        seen.insert(s(t, "key"));
                        if let Some(id) = t["youtubeId"].as_str().filter(|v| !v.is_empty()) {
                            seen.insert(format!("yt:{id}"));
                        }
                    }
                    for t in r["tracks"].as_array().into_iter().flatten() {
                        let key = s(t, "key");
                        let yt = t["youtubeId"].as_str().map(|id| format!("yt:{id}")).unwrap_or_default();
                        if seen.contains(&key) || (!yt.is_empty() && seen.contains(&yt)) {
                            continue;
                        }
                        seen.insert(key);
                        st.queue.push(t.clone());
                    }
                }
                waiting
            };
            me.publish();
            if resume {
                me.advance(true);
            }
        });
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    struct Recorder(Mutex<Vec<String>>);
    impl PlayerEngine for Recorder {
        fn load(&self, url: String, start: f64, _gain: f64) {
            self.0.lock().unwrap().push(format!("load {url} @{start}"));
        }
        fn play(&self) {}
        fn pause(&self) {}
        fn seek(&self, _s: f64) {}
        fn stop(&self) {}
        fn changed(&self, _snapshot: String) {}
    }

    #[test]
    fn sources_by_service() {
        let api = EarshotClient::new("https://e.example".into());
        let rec = Arc::new(Recorder(Mutex::new(vec![])));
        let p = EarshotPlayer::new(api, rec.clone(), String::new());
        let tracks = json!([
            {"key": "yt:abc", "title": "A", "youtubeId": "abc"},
            {"key": "sc:1", "title": "B", "service": "soundcloud", "soundcloudId": 42},
            {"key": "ia:x", "title": "C", "service": "archive", "streamUrl": "https://archive.org/x.mp3"},
            {"key": "yt:long#2", "title": "Ch2", "youtubeId": "long", "start": 120.0, "end": 300.0},
        ]);
        p.clone().play_tracks(tracks.to_string(), 0, "test".into());
        p.clone().jump(1);
        p.clone().jump(2);
        p.clone().jump(3);
        let log = rec.0.lock().unwrap().clone();
        assert_eq!(log[0], "load https://e.example/api/youtube-audio?v=abc @0");
        assert_eq!(log[1], "load https://e.example/api/soundcloud-audio?id=42 @0");
        assert_eq!(log[2], "load https://archive.org/x.mp3 @0");
        assert_eq!(log[3], "load https://e.example/api/youtube-audio?v=long @120");
        // A failing video falls back to the relay, from where it was.
        p.clone().engine_failed("403".into());
        let last = rec.0.lock().unwrap().last().cloned().unwrap();
        assert!(last.starts_with("load https://e.example/api/relay?v=long&t=120.0"), "{last}");
    }
}
