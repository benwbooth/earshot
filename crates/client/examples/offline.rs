//! cargo run -p earshot-client --example offline -- https://earshot.example.org DATA_DIR
//! Keeps the most recently played song offline and waits for the download.
use earshot_client::offline::OfflineStore;
use earshot_client::EarshotClient;

fn main() {
    let a: Vec<String> = std::env::args().skip(1).collect();
    let api = EarshotClient::new(a[0].clone());
    let rt = tokio::runtime::Runtime::new().unwrap();
    let recent = rt.block_on(api.call("recentlyPlayed".into(), "{}".into())).expect("recentlyPlayed");
    let tracks: Vec<serde_json::Value> = serde_json::from_str(&recent).unwrap();
    let first = tracks.into_iter().find(|t| t["youtubeId"].is_string()).expect("a YouTube song");
    println!("keeping {} — {}", first["artist"], first["title"]);
    let store = OfflineStore::new(api, a[1].clone());
    store.clone().keep("test".into(), "Test".into(), serde_json::json!([first]).to_string());
    for _ in 0..120 {
        std::thread::sleep(std::time::Duration::from_secs(1));
        let st: serde_json::Value = serde_json::from_str(&store.status()).unwrap();
        if st["active"].is_null() && st["queued"] == 0 {
            println!("status {st}");
            break;
        }
    }
    let key = first["key"].as_str().unwrap().to_owned();
    let path = store.local_path(key);
    println!("file {path} ({} bytes)", std::fs::metadata(&path).map(|m| m.len()).unwrap_or(0));
}
