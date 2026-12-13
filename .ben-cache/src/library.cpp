#include "ben_common.hpp"

void library___ensure_schema(const Db& db) {
  BEN_TRACE_FN("library___ensure_schema", "src/library.ben", 14);
  BEN_TRACE_LINE(15);
  (void)(sqlite__exec(db, ben::String("PRAGMA journal_mode = WAL;")));
  BEN_TRACE_LINE(16);
  (void)(sqlite__exec(db, ben::String("PRAGMA foreign_keys = ON;")));
  BEN_TRACE_LINE(17);
  (void)(sqlite__exec(db, ben::String("CREATE TABLE IF NOT EXISTS playlists (id TEXT PRIMARY KEY, name TEXT NOT NULL, created INTEGER NOT NULL, position INTEGER NOT NULL);")));
  BEN_TRACE_LINE(18);
  (void)(sqlite__exec(db, ben::String("CREATE TABLE IF NOT EXISTS playlist_tracks (playlist TEXT NOT NULL REFERENCES playlists(id) ON DELETE CASCADE, position INTEGER NOT NULL, key TEXT NOT NULL, track TEXT NOT NULL, PRIMARY KEY (playlist, position));")));
  BEN_TRACE_LINE(19);
  (void)(sqlite__exec(db, ben::String("CREATE TABLE IF NOT EXISTS albums (id TEXT PRIMARY KEY, album TEXT NOT NULL, saved_at INTEGER NOT NULL);")));
  BEN_TRACE_LINE(20);
  (void)(sqlite__exec(db, ben::String("CREATE TABLE IF NOT EXISTS videos (key TEXT PRIMARY KEY, video TEXT NOT NULL);")));
  BEN_TRACE_LINE(21);
  (void)(sqlite__exec(db, ben::String("CREATE TABLE IF NOT EXISTS history (id INTEGER PRIMARY KEY AUTOINCREMENT, key TEXT NOT NULL, played_at INTEGER NOT NULL, entry TEXT NOT NULL);")));
  BEN_TRACE_LINE(22);
  (void)(sqlite__exec(db, ben::String("CREATE TABLE IF NOT EXISTS unplayable (key TEXT PRIMARY KEY, at INTEGER NOT NULL);")));
  BEN_TRACE_LINE(23);
  (void)(sqlite__exec(db, ben::String("CREATE TABLE IF NOT EXISTS stations (subreddit TEXT PRIMARY KEY COLLATE NOCASE, added INTEGER NOT NULL);")));
  BEN_TRACE_LINE(25);
  auto rows = sqlite__query(db, ben::String("SELECT id FROM playlists WHERE id = 'liked';"));
  BEN_TRACE_LINE(26);
  if (rows.empty()) {
    auto now = ben::time_unix_millis();
    (void)(sqlite__exec(db, (ben::String("INSERT OR IGNORE INTO playlists (id, name, created, position) VALUES ('liked', 'Liked songs', ") + ben::to_str(now) + ben::String(", 0);"))));
  }
}

LibraryStore library__open_library_at(const ben::String& ddir) {
  BEN_TRACE_FN("library__open_library_at", "src/library.ben", 30);
  BEN_TRACE_LINE(31);
  (void)(fs__mkdir_p(ddir));
  BEN_TRACE_LINE(32);
  auto db_path = (ben::to_str(ddir) + ben::String("/earshot.db"));
  BEN_TRACE_LINE(33);
  auto db = sqlite__open(db_path);
  BEN_TRACE_LINE(34);
  if (sqlite__is_open(db)) {
    library___ensure_schema(db);
  }
  BEN_TRACE_LINE(36);
  return LibraryStore{ben::move(db_path), ben::move(db)};
}

LibraryStore library__open_library() {
  BEN_TRACE_FN("library__open_library", "src/library.ben", 38);
  BEN_TRACE_LINE(39);
  return library__open_library_at(catalog__data_dir());
}

bool library__is_liked(const LibraryStore& store, const ben::String& key) {
  BEN_TRACE_FN("library__is_liked", "src/library.ben", 41);
  BEN_TRACE_LINE(42);
  if (((!sqlite__is_open(store.db)) || key.empty())) {
    return false;
  }
  BEN_TRACE_LINE(44);
  auto rows = sqlite__query(store.db, (ben::String("SELECT 1 FROM playlist_tracks WHERE playlist = 'liked' AND key = ") + ben::to_str(sqlite__sql_quote(key)) + ben::String(" LIMIT 1;")));
  BEN_TRACE_LINE(45);
  return (!rows.empty());
}

ben::Array<ben::String> library__liked_keys(const LibraryStore& store) {
  BEN_TRACE_FN("library__liked_keys", "src/library.ben", 47);
  BEN_TRACE_LINE(48);
  ben::Array<ben::String> out;
  BEN_TRACE_LINE(49);
  if ((!sqlite__is_open(store.db))) {
    return out;
  }
  BEN_TRACE_LINE(51);
  auto rows = sqlite__query(store.db, ben::String("SELECT key FROM playlist_tracks WHERE playlist = 'liked' ORDER BY position;"));
  BEN_TRACE_LINE(52);
  { auto __ben_iter = rows;
  for (const auto& r : __ben_iter) {
    if ((__ben_field_or_len(r) >= static_cast<int64_t>(1LL))) {
      out.push_back(ben::get_idx<0>(r));
    }
  } }
  BEN_TRACE_LINE(55);
  return out;
}

void library__set_liked(const LibraryStore& store, const Track& t, bool liked) {
  BEN_TRACE_FN("library__set_liked", "src/library.ben", 57);
  BEN_TRACE_LINE(58);
  if (((!sqlite__is_open(store.db)) || t.key.empty())) {
    return;
  }
  BEN_TRACE_LINE(60);
  auto qkey = sqlite__sql_quote(t.key);
  BEN_TRACE_LINE(61);
  if (liked) {
    if (library__is_liked(store, t.key)) {
      return;
    }
    auto rows = sqlite__query(store.db, ben::String("SELECT COALESCE(MAX(position), -1) + 1 FROM playlist_tracks WHERE playlist = 'liked';"));
    int64_t pos = static_cast<int64_t>(0LL);
    if (((__ben_field_or_len(rows) > static_cast<int64_t>(0LL)) && (__ben_field_or_len(ben::get_idx<0>(rows)) > static_cast<int64_t>(0LL)))) {
      pos = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<0>(ben::get_idx<0>(rows)))), static_cast<int64_t>(0LL));
    }
    auto tj = sqlite__sql_quote(catalog__track_to_json(t));
    (void)(sqlite__exec(store.db, (ben::String("INSERT OR REPLACE INTO playlist_tracks (playlist, position, key, track) VALUES ('liked', ") + ben::to_str(pos) + ben::String(", ") + ben::to_str(qkey) + ben::String(", ") + ben::to_str(tj) + ben::String(");"))));
  } else {
    (void)(sqlite__exec(store.db, (ben::String("DELETE FROM playlist_tracks WHERE playlist = 'liked' AND key = ") + ben::to_str(qkey) + ben::String(";"))));
  }
}

ben::Array<Playlist> library__playlists(const LibraryStore& store) {
  BEN_TRACE_FN("library__playlists", "src/library.ben", 73);
  BEN_TRACE_LINE(74);
  ben::Array<Playlist> out;
  BEN_TRACE_LINE(75);
  if ((!sqlite__is_open(store.db))) {
    out.push_back(Playlist{ben::String("liked"), ben::String("Liked songs"), true, static_cast<int64_t>(0LL), {}});
    return out;
  }
  BEN_TRACE_LINE(78);
  auto rows = sqlite__query(store.db, ben::String("SELECT id, name FROM playlists ORDER BY position, created;"));
  BEN_TRACE_LINE(79);
  { auto __ben_iter = rows;
  for (const auto& r : __ben_iter) {
    if ((__ben_field_or_len(r) >= static_cast<int64_t>(2LL))) {
      auto pid = ben::get_idx<0>(r);
      auto pname = ben::get_idx<1>(r);
      auto trows = sqlite__query(store.db, (ben::String("SELECT track FROM playlist_tracks WHERE playlist = ") + ben::to_str(sqlite__sql_quote(pid)) + ben::String(" ORDER BY position;")));
      ben::Array<Track> trs;
      { auto __ben_iter = trows;
      for (const auto& tr : __ben_iter) {
        if ((__ben_field_or_len(tr) >= static_cast<int64_t>(1LL))) {
          auto parsed = catalog__track_from_json(ben::get_idx<0>(tr));
          if ((!parsed.title.empty())) {
            trs.push_back(parsed);
          }
        }
      } }
      out.push_back(Playlist{pid, pname, (pid == ben::String("liked")), __ben_field_or_len(trs), trs});
    }
  } }
  BEN_TRACE_LINE(91);
  if (out.empty()) {
    out.push_back(Playlist{ben::String("liked"), ben::String("Liked songs"), true, static_cast<int64_t>(0LL), {}});
  }
  BEN_TRACE_LINE(93);
  return out;
}

ben::String library__create_playlist(const LibraryStore& store, const ben::String& name, const ben::Array<Track>& tracks) {
  BEN_TRACE_FN("library__create_playlist", "src/library.ben", 95);
  BEN_TRACE_LINE(96);
  if ((!sqlite__is_open(store.db))) {
    return ben::String("");
  }
  BEN_TRACE_LINE(98);
  auto now = ben::time_unix_millis();
  BEN_TRACE_LINE(99);
  auto pid = (ben::String("pl-") + ben::to_str(now));
  BEN_TRACE_LINE(100);
  auto pos_rows = sqlite__query(store.db, ben::String("SELECT COALESCE(MAX(position), 0) + 1 FROM playlists;"));
  BEN_TRACE_LINE(101);
  int64_t pos = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(102);
  if (((__ben_field_or_len(pos_rows) > static_cast<int64_t>(0LL)) && (__ben_field_or_len(ben::get_idx<0>(pos_rows)) > static_cast<int64_t>(0LL)))) {
    pos = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<0>(ben::get_idx<0>(pos_rows)))), static_cast<int64_t>(1LL));
  }
  BEN_TRACE_LINE(104);
  (void)(sqlite__exec(store.db, (ben::String("INSERT INTO playlists (id, name, created, position) VALUES (") + ben::to_str(sqlite__sql_quote(pid)) + ben::String(", ") + ben::to_str(sqlite__sql_quote(name)) + ben::String(", ") + ben::to_str(now) + ben::String(", ") + ben::to_str(pos) + ben::String(");"))));
  BEN_TRACE_LINE(105);
  int64_t ti = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(106);
  { auto __ben_iter = tracks;
  for (const auto& t : __ben_iter) {
    (void)(sqlite__exec(store.db, (ben::String("INSERT INTO playlist_tracks (playlist, position, key, track) VALUES (") + ben::to_str(sqlite__sql_quote(pid)) + ben::String(", ") + ben::to_str(ti) + ben::String(", ") + ben::to_str(sqlite__sql_quote(t.key)) + ben::String(", ") + ben::to_str(sqlite__sql_quote(catalog__track_to_json(t))) + ben::String(");"))));
    ti += static_cast<int64_t>(1LL);
  } }
  BEN_TRACE_LINE(109);
  return pid;
}

void library__add_to_playlist(const LibraryStore& store, const ben::String& pid, const Track& t) {
  BEN_TRACE_FN("library__add_to_playlist", "src/library.ben", 111);
  BEN_TRACE_LINE(112);
  if ((((!sqlite__is_open(store.db)) || pid.empty()) || t.key.empty())) {
    return;
  }
  BEN_TRACE_LINE(114);
  auto rows = sqlite__query(store.db, (ben::String("SELECT COALESCE(MAX(position), -1) + 1 FROM playlist_tracks WHERE playlist = ") + ben::to_str(sqlite__sql_quote(pid)) + ben::String(";")));
  BEN_TRACE_LINE(115);
  int64_t pos = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(116);
  if (((__ben_field_or_len(rows) > static_cast<int64_t>(0LL)) && (__ben_field_or_len(ben::get_idx<0>(rows)) > static_cast<int64_t>(0LL)))) {
    pos = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<0>(ben::get_idx<0>(rows)))), static_cast<int64_t>(0LL));
  }
  BEN_TRACE_LINE(118);
  (void)(sqlite__exec(store.db, (ben::String("INSERT OR REPLACE INTO playlist_tracks (playlist, position, key, track) VALUES (") + ben::to_str(sqlite__sql_quote(pid)) + ben::String(", ") + ben::to_str(pos) + ben::String(", ") + ben::to_str(sqlite__sql_quote(t.key)) + ben::String(", ") + ben::to_str(sqlite__sql_quote(catalog__track_to_json(t))) + ben::String(");"))));
}

ben::Array<Album> library__saved_albums(const LibraryStore& store) {
  BEN_TRACE_FN("library__saved_albums", "src/library.ben", 120);
  BEN_TRACE_LINE(121);
  ben::Array<Album> out;
  BEN_TRACE_LINE(122);
  if ((!sqlite__is_open(store.db))) {
    return out;
  }
  BEN_TRACE_LINE(124);
  auto rows = sqlite__query(store.db, ben::String("SELECT album FROM albums ORDER BY saved_at DESC;"));
  BEN_TRACE_LINE(125);
  { auto __ben_iter = rows;
  for (const auto& r : __ben_iter) {
    if ((__ben_field_or_len(r) >= static_cast<int64_t>(1LL))) {
      auto a = catalog__album_from_json(ben::get_idx<0>(r));
      if ((!a.title.empty())) {
        out.push_back(a);
      }
    }
  } }
  BEN_TRACE_LINE(130);
  return out;
}

bool library__is_album_saved(const LibraryStore& store, const ben::String& aid) {
  BEN_TRACE_FN("library__is_album_saved", "src/library.ben", 132);
  BEN_TRACE_LINE(133);
  if (((!sqlite__is_open(store.db)) || aid.empty())) {
    return false;
  }
  BEN_TRACE_LINE(135);
  auto rows = sqlite__query(store.db, (ben::String("SELECT 1 FROM albums WHERE id = ") + ben::to_str(sqlite__sql_quote(aid)) + ben::String(" LIMIT 1;")));
  BEN_TRACE_LINE(136);
  return (!rows.empty());
}

bool library__toggle_save_album(const LibraryStore& store, const Album& a) {
  BEN_TRACE_FN("library__toggle_save_album", "src/library.ben", 138);
  BEN_TRACE_LINE(139);
  if (((!sqlite__is_open(store.db)) || a.id.empty())) {
    return false;
  }
  BEN_TRACE_LINE(141);
  if (library__is_album_saved(store, a.id)) {
    (void)(sqlite__exec(store.db, (ben::String("DELETE FROM albums WHERE id = ") + ben::to_str(sqlite__sql_quote(a.id)) + ben::String(";"))));
    return false;
  }
  BEN_TRACE_LINE(144);
  auto now = ben::time_unix_millis();
  BEN_TRACE_LINE(145);
  (void)(sqlite__exec(store.db, (ben::String("INSERT OR REPLACE INTO albums (id, album, saved_at) VALUES (") + ben::to_str(sqlite__sql_quote(a.id)) + ben::String(", ") + ben::to_str(sqlite__sql_quote(catalog__album_to_json(a))) + ben::String(", ") + ben::to_str(now) + ben::String(");"))));
  BEN_TRACE_LINE(146);
  return true;
}

void library__record_history(const LibraryStore& store, const Track& t) {
  BEN_TRACE_FN("library__record_history", "src/library.ben", 148);
  BEN_TRACE_LINE(149);
  if (((!sqlite__is_open(store.db)) || t.key.empty())) {
    return;
  }
  BEN_TRACE_LINE(151);
  auto now = ben::time_unix_millis();
  BEN_TRACE_LINE(152);
  (void)(sqlite__exec(store.db, (ben::String("INSERT INTO history (key, played_at, entry) VALUES (") + ben::to_str(sqlite__sql_quote(t.key)) + ben::String(", ") + ben::to_str(now) + ben::String(", ") + ben::to_str(sqlite__sql_quote(catalog__track_to_json(t))) + ben::String(");"))));
}

ben::Array<Track> library__history_tracks(const LibraryStore& store, int64_t limit) {
  BEN_TRACE_FN("library__history_tracks", "src/library.ben", 154);
  BEN_TRACE_LINE(155);
  ben::Array<Track> out;
  BEN_TRACE_LINE(156);
  if ((!sqlite__is_open(store.db))) {
    return out;
  }
  BEN_TRACE_LINE(158);
  auto rows = sqlite__query(store.db, (ben::String("SELECT entry FROM history ORDER BY played_at DESC LIMIT ") + ben::to_str(limit) + ben::String(";")));
  BEN_TRACE_LINE(159);
  { auto __ben_iter = rows;
  for (const auto& r : __ben_iter) {
    if ((__ben_field_or_len(r) >= static_cast<int64_t>(1LL))) {
      auto t = catalog__track_from_json(ben::get_idx<0>(r));
      if ((!t.title.empty())) {
        out.push_back(t);
      }
    }
  } }
  BEN_TRACE_LINE(164);
  return out;
}

ben::Array<ben::String> library__custom_stations(const LibraryStore& store) {
  BEN_TRACE_FN("library__custom_stations", "src/library.ben", 166);
  BEN_TRACE_LINE(167);
  ben::Array<ben::String> out;
  BEN_TRACE_LINE(168);
  if ((!sqlite__is_open(store.db))) {
    return out;
  }
  BEN_TRACE_LINE(170);
  auto rows = sqlite__query(store.db, ben::String("SELECT subreddit FROM stations ORDER BY added;"));
  BEN_TRACE_LINE(171);
  { auto __ben_iter = rows;
  for (const auto& r : __ben_iter) {
    if ((__ben_field_or_len(r) >= static_cast<int64_t>(1LL))) {
      out.push_back(ben::get_idx<0>(r));
    }
  } }
  BEN_TRACE_LINE(174);
  return out;
}

void library__add_custom_station(const LibraryStore& store, const ben::String& sub) {
  BEN_TRACE_FN("library__add_custom_station", "src/library.ben", 176);
  BEN_TRACE_LINE(177);
  if (((!sqlite__is_open(store.db)) || sub.trim().empty())) {
    return;
  }
  BEN_TRACE_LINE(179);
  auto now = ben::time_unix_millis();
  BEN_TRACE_LINE(180);
  (void)(sqlite__exec(store.db, (ben::String("INSERT OR IGNORE INTO stations (subreddit, added) VALUES (") + ben::to_str(sqlite__sql_quote(sub.trim())) + ben::String(", ") + ben::to_str(now) + ben::String(");"))));
}

ben::String library__verify_library_sqlite() {
  BEN_TRACE_FN("library__verify_library_sqlite", "src/library.ben", 182);
  BEN_TRACE_LINE(183);
  auto tdir = ben::String("/tmp/earshot_ben_unit_lib");
  BEN_TRACE_LINE(184);
  (void)(fs__remove_file((ben::to_str(tdir) + ben::String("/earshot.db"))));
  BEN_TRACE_LINE(185);
  (void)(fs__remove_file((ben::to_str(tdir) + ben::String("/earshot.db-wal"))));
  BEN_TRACE_LINE(186);
  (void)(fs__remove_file((ben::to_str(tdir) + ben::String("/earshot.db-shm"))));
  BEN_TRACE_LINE(187);
  auto st = library__open_library_at(tdir);
  BEN_TRACE_LINE(188);
  if ((!sqlite__is_open(st.db))) {
    return ben::String("sqlite.open failed");
  }
  BEN_TRACE_LINE(190);
  auto t = ben::get_idx<0>(catalog__default_tracks());
  BEN_TRACE_LINE(191);
  library__set_liked(st, t, true);
  BEN_TRACE_LINE(192);
  if ((!library__is_liked(st, t.key))) {
    sqlite__close(st.db);
    return ben::String("set_liked/is_liked failed");
  }
  BEN_TRACE_LINE(195);
  auto pid = library__create_playlist(st, ben::String("Test Mix"), [&]() { auto _v0 = t; ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
  BEN_TRACE_LINE(196);
  if (pid.empty()) {
    sqlite__close(st.db);
    return ben::String("create_playlist failed");
  }
  BEN_TRACE_LINE(199);
  auto pls = library__playlists(st);
  BEN_TRACE_LINE(200);
  if ((__ben_field_or_len(pls) < static_cast<int64_t>(2LL))) {
    sqlite__close(st.db);
    return (ben::String("playlists count=") + ben::to_str(__ben_field_or_len(pls)));
  }
  BEN_TRACE_LINE(203);
  auto a = ben::get_idx<0>(catalog__default_albums());
  BEN_TRACE_LINE(204);
  if ((!library__toggle_save_album(st, a))) {
    sqlite__close(st.db);
    return ben::String("toggle_save_album failed");
  }
  BEN_TRACE_LINE(207);
  if ((!library__is_album_saved(st, a.id))) {
    sqlite__close(st.db);
    return ben::String("is_album_saved failed");
  }
  BEN_TRACE_LINE(210);
  library__record_history(st, t);
  BEN_TRACE_LINE(211);
  if (library__history_tracks(st, static_cast<int64_t>(10LL)).empty()) {
    sqlite__close(st.db);
    return ben::String("history_tracks empty");
  }
  BEN_TRACE_LINE(214);
  library__add_custom_station(st, ben::String("vaporwave"));
  BEN_TRACE_LINE(215);
  if (library__custom_stations(st).empty()) {
    sqlite__close(st.db);
    return ben::String("custom_stations empty");
  }
  BEN_TRACE_LINE(218);
  sqlite__close(st.db);
  BEN_TRACE_LINE(219);
  (void)(fs__remove_file((ben::to_str(tdir) + ben::String("/earshot.db"))));
  BEN_TRACE_LINE(220);
  (void)(fs__remove_file((ben::to_str(tdir) + ben::String("/earshot.db-wal"))));
  BEN_TRACE_LINE(221);
  (void)(fs__remove_file((ben::to_str(tdir) + ben::String("/earshot.db-shm"))));
  BEN_TRACE_LINE(222);
  return ben::String("ok");
}

