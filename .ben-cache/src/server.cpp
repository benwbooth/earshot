#include "ben_common.hpp"

int64_t server___bound_port(int64_t fd) {
  BEN_TRACE_FN("server___bound_port", "src/server.ben", 16);
  BEN_TRACE_LINE(17);
  auto h = ben::ffi_dlopen(ben::String(""));
  auto fn_gsn = ben::ffi_dlsym(h, ben::String("getsockname"));
  if ((fn_gsn == static_cast<int64_t>(0LL))) {
    return static_cast<int64_t>(0LL);
  }
  auto addr = ben::ffi_alloc(static_cast<int64_t>(16LL));
  auto len_p = ben::ffi_alloc(static_cast<int64_t>(8LL));
  ben::ffi_memset(addr, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL));
  ben::ffi_write_i32(len_p, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL));
  auto rc = ben::ffi_call3(fn_gsn, fd, addr, len_p);
  int64_t port = static_cast<int64_t>(0LL);
  if ((rc == static_cast<int64_t>(0LL))) {
    auto hi = ben::ffi_read_u8(addr, static_cast<int64_t>(2LL));
    auto lo = ben::ffi_read_u8(addr, static_cast<int64_t>(3LL));
    port = ((hi * static_cast<int64_t>(256LL)) + lo);
  }
  ben::ffi_free(addr);
  ben::ffi_free(len_p);
  return port;
}

ben::String server__find_web_dir() {
  BEN_TRACE_FN("server__find_web_dir", "src/server.ben", 36);
  BEN_TRACE_LINE(37);
  auto ew = ben::or_else(ben::env_get(ben::String("EARSHOT_WEB_DIR")), ben::String(""));
  BEN_TRACE_LINE(38);
  if ((!ew.empty())) {
    return ew;
  }
  BEN_TRACE_LINE(40);
  auto cands = ben::make_arr_or_tup(ben::String("/home/ben/src/earshot-ben/out/web"), ben::String("/home/ben/src/earshot-ben/dist"), ben::String("out/web"), ben::String("dist"), ben::String("web"));
  BEN_TRACE_LINE(47);
  { auto __ben_iter = cands;
  for (const auto& c : __ben_iter) {
    if (fs__path_exists((ben::to_str(c) + ben::String("/index.html")))) {
      return c;
    }
  } }
  BEN_TRACE_LINE(50);
  return ben::String("/home/ben/src/earshot-ben/out/web");
}

ben::Array<ben::String> server___parse_listen(const ben::String& addr) {
  BEN_TRACE_FN("server___parse_listen", "src/server.ben", 52);
  BEN_TRACE_LINE(53);
  auto host = ben::String("127.0.0.1");
  BEN_TRACE_LINE(54);
  auto port_s = ben::String("8790");
  BEN_TRACE_LINE(55);
  auto parts = ben::str_split(addr.trim(), ben::String(":"));
  BEN_TRACE_LINE(56);
  if ((__ben_field_or_len(parts) >= static_cast<int64_t>(2LL))) {
    if ((!ben::get_idx<0>(parts).empty())) {
      host = ben::get_idx<0>(parts);
    }
    if ((!ben::get_idx<1>(parts).empty())) {
      port_s = ben::get_idx<1>(parts);
    }
  }
  BEN_TRACE_LINE(61);
  return ben::make_arr_or_tup(ben::move(host), ben::move(port_s));
}

ben::String server___tracks_json(const ben::Array<Track>& tracks) {
  BEN_TRACE_FN("server___tracks_json", "src/server.ben", 63);
  BEN_TRACE_LINE(64);
  ben::Array<ben::String> items;
  BEN_TRACE_LINE(65);
  { auto __ben_iter = tracks;
  for (const auto& t : __ben_iter) {
    items.push_back(catalog__track_to_json(t));
  } }
  BEN_TRACE_LINE(67);
  return json__arr(items);
}

ben::String server___albums_json(const ben::Array<Album>& albums) {
  BEN_TRACE_FN("server___albums_json", "src/server.ben", 69);
  BEN_TRACE_LINE(70);
  ben::Array<ben::String> items;
  BEN_TRACE_LINE(71);
  { auto __ben_iter = albums;
  for (const auto& a : __ben_iter) {
    items.push_back(catalog__album_to_json(a));
  } }
  BEN_TRACE_LINE(73);
  return json__arr(items);
}

ben::String server___handle_api(const LibraryStore& store, const ben::String& method, const ben::String& body) {
  BEN_TRACE_FN("server___handle_api", "src/server.ben", 75);
  BEN_TRACE_LINE(76);
  if ((method == ben::String("home"))) {
    auto tracks = catalog__default_tracks();
    auto albums = catalog__default_albums();
    ben::Array<ben::String> eras_j;
    { auto __ben_iter = catalog__all_eras();
    for (const auto& e : __ben_iter) {
      eras_j.push_back(json__obj(ben::make_arr_or_tup(json__kv(ben::String("id"), e.id), json__kv(ben::String("name"), e.name))));
    } }
    ben::Array<ben::String> genres_j;
    { auto __ben_iter = catalog__all_genres();
    for (const auto& g : __ben_iter) {
      genres_j.push_back(json__obj(ben::make_arr_or_tup(json__kv(ben::String("id"), g.id), json__kv(ben::String("name"), g.name))));
    } }
    return json__obj(ben::make_arr_or_tup((ben::String("\"tracks\":") + ben::to_str(server___tracks_json(tracks))), (ben::String("\"albums\":") + ben::to_str(server___albums_json(albums))), (ben::String("\"eras\":") + ben::to_str(json__arr(eras_j))), (ben::String("\"genres\":") + ben::to_str(json__arr(genres_j)))));
  } else {
    if ((method == ben::String("forYou"))) {
      auto mixes = catalog__load_cached_foryou();
      ben::Array<ben::String> mj;
      { auto __ben_iter = mixes;
      for (const auto& m : __ben_iter) {
        mj.push_back(json__obj(ben::make_arr_or_tup(json__kv(ben::String("id"), m.id), json__kv(ben::String("title"), m.title), json__kv(ben::String("subtitle"), m.subtitle), (ben::String("\"tracks\":") + ben::to_str(server___tracks_json(m.tracks))))));
      } }
      return json__obj(ben::make_arr_or_tup(json__kv_bool(ben::String("needMore"), false), (ben::String("\"daily\":") + ben::to_str(json__arr(mj)))));
    } else {
      if ((method == ben::String("radioStations"))) {
        ben::Array<ben::String> stj;
        { auto __ben_iter = catalog__all_radio_stations();
        for (const auto& st : __ben_iter) {
          stj.push_back(json__obj(ben::make_arr_or_tup(json__kv(ben::String("id"), st.id), json__kv(ben::String("name"), st.name), json__kv(ben::String("group"), st.group_name), json__kv(ben::String("about"), st.about))));
        } }
        return json__arr(stj);
      } else {
        if (((method == ben::String("radioStation")) || (method == ben::String("radio")))) {
          auto sub = ben::or_else(json__get(body, ben::String("subreddit")), ben::String("listentothis"));
          auto trs = catalog__fetch_reddit_station(sub);
          return json__obj(ben::make_arr_or_tup(json__kv(ben::String("title"), (ben::String("r/") + ben::to_str(sub))), json__kv(ben::String("subreddit"), sub), (ben::String("\"tracks\":") + ben::to_str(server___tracks_json(trs)))));
        } else {
          if ((method == ben::String("savedStations"))) {
            auto sts = library__custom_stations(store);
            ben::Array<ben::String> sj;
            { auto __ben_iter = sts;
            for (const auto& s : __ben_iter) {
              sj.push_back(json__obj(ben::make_arr_or_tup(json__kv(ben::String("id"), s), json__kv(ben::String("name"), (ben::String("r/") + ben::to_str(s))), json__kv(ben::String("about"), ben::String("Added by you")))));
            } }
            return json__arr(sj);
          } else {
            if ((method == ben::String("saveStation"))) {
              auto sub = ben::or_else(json__get(body, ben::String("subreddit")), ben::String(""));
              if ((!sub.trim().empty())) {
                library__add_custom_station(store, sub);
                return json__obj(ben::make_arr_or_tup(json__kv_bool(ben::String("saved"), true), json__kv(ben::String("subreddit"), sub.trim())));
              }
              return json__obj([&]() { auto _v0 = json__kv_bool(ben::String("saved"), false); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
            } else {
              if ((method == ben::String("genre"))) {
                auto gid = ben::or_else(json__get(body, ben::String("id")), ben::String("0"));
                auto trs = catalog__fetch_deezer_chart(gid);
                auto albs = catalog__fetch_deezer_chart_albums(gid);
                return json__obj(ben::make_arr_or_tup((ben::String("\"tracks\":") + ben::to_str(server___tracks_json(trs))), (ben::String("\"albums\":") + ben::to_str(server___albums_json(albs)))));
              } else {
                if ((method == ben::String("era"))) {
                  auto trs = catalog__fetch_deezer_chart(ben::String("0"));
                  auto albs = catalog__fetch_deezer_chart_albums(ben::String("0"));
                  return json__obj(ben::make_arr_or_tup((ben::String("\"tracks\":") + ben::to_str(server___tracks_json(trs))), (ben::String("\"albums\":") + ben::to_str(server___albums_json(albs)))));
                } else {
                  if ((method == ben::String("album"))) {
                    auto aid = ben::or_else(json__get(body, ben::String("id")), ben::String("6188201"));
                    auto trs = catalog__fetch_deezer_album_tracks(aid);
                    return json__obj(ben::make_arr_or_tup(json__kv(ben::String("id"), aid), (ben::String("\"tracks\":") + ben::to_str(server___tracks_json(trs)))));
                  } else {
                    if ((method == ben::String("search"))) {
                      auto q = ben::or_else(json__get(body, ben::String("query")), ben::String(""));
                      auto trs = catalog__fetch_deezer_search(q);
                      return json__obj([&]() { auto _v0 = (ben::String("\"tracks\":") + ben::to_str(server___tracks_json(trs))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
                    } else {
                      if ((method == ben::String("searchBandcamp"))) {
                        auto q = ben::or_else(json__get(body, ben::String("query")), ben::String("electronic"));
                        auto trs = catalog__service_sample_tracks(ben::String("bandcamp"), q);
                        return json__obj([&]() { auto _v0 = (ben::String("\"tracks\":") + ben::to_str(server___tracks_json(trs))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
                      } else {
                        if ((method == ben::String("searchSoundcloud"))) {
                          auto q = ben::or_else(json__get(body, ben::String("query")), ben::String("electronic"));
                          auto trs = catalog__service_sample_tracks(ben::String("soundcloud"), q);
                          return json__obj([&]() { auto _v0 = (ben::String("\"tracks\":") + ben::to_str(server___tracks_json(trs))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
                        } else {
                          if ((method == ben::String("searchMixcloud"))) {
                            auto q = ben::or_else(json__get(body, ben::String("query")), ben::String("ambient"));
                            auto trs = catalog__service_sample_tracks(ben::String("mixcloud"), q);
                            return json__obj([&]() { auto _v0 = (ben::String("\"tracks\":") + ben::to_str(server___tracks_json(trs))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
                          } else {
                            if ((method == ben::String("searchArchive"))) {
                              auto q = ben::or_else(json__get(body, ben::String("query")), ben::String("live"));
                              auto trs = catalog__service_sample_tracks(ben::String("archive"), q);
                              return json__obj([&]() { auto _v0 = (ben::String("\"tracks\":") + ben::to_str(server___tracks_json(trs))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
                            } else {
                              if ((method == ben::String("playlists"))) {
                                auto pls = library__playlists(store);
                                ben::Array<ben::String> pj;
                                { auto __ben_iter = pls;
                                for (const auto& p : __ben_iter) {
                                  pj.push_back(json__obj(ben::make_arr_or_tup(json__kv(ben::String("id"), p.id), json__kv(ben::String("name"), p.name), json__kv_bool(ben::String("special"), p.special), json__kv_int(ben::String("count"), ben::RsValue::field_or_count(p)))));
                                } }
                                return json__arr(pj);
                              } else {
                                if ((method == ben::String("playlist"))) {
                                  auto pid = ben::or_else(json__get(body, ben::String("id")), ben::String("liked"));
                                  auto pls = library__playlists(store);
                                  { auto __ben_iter = pls;
                                  for (const auto& p : __ben_iter) {
                                    if ((p.id == pid)) {
                                      return json__obj(ben::make_arr_or_tup(json__kv(ben::String("id"), p.id), json__kv(ben::String("name"), p.name), json__kv_bool(ben::String("special"), p.special), json__kv_int(ben::String("count"), ben::RsValue::field_or_count(p)), (ben::String("\"tracks\":") + ben::to_str(server___tracks_json(p.tracks)))));
                                    }
                                  } }
                                  return json__obj(ben::make_arr_or_tup(json__kv(ben::String("id"), pid), json__kv(ben::String("name"), pid), ben::String("\"tracks\":[]")));
                                } else {
                                  if ((method == ben::String("createPlaylist"))) {
                                    auto pname = ben::or_else(json__get(body, ben::String("name")), ben::String("New Playlist"));
                                    auto pid = library__create_playlist(store, pname, {});
                                    return json__obj(ben::make_arr_or_tup(json__kv(ben::String("id"), pid), json__kv(ben::String("name"), pname)));
                                  } else {
                                    if ((method == ben::String("isLiked"))) {
                                      auto k = ben::or_else(json__get(body, ben::String("key")), ben::String(""));
                                      return json__obj([&]() { auto _v0 = json__kv_bool(ben::String("liked"), library__is_liked(store, k)); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
                                    } else {
                                      if ((method == ben::String("setLiked"))) {
                                        auto liked_v = (ben::or_else(json__get(body, ben::String("liked")), ben::String("false")) == ben::String("true"));
                                        auto t = catalog__track_from_json(body);
                                        if ((!t.key.empty())) {
                                          library__set_liked(store, t, liked_v);
                                        }
                                        return json__obj([&]() { auto _v0 = json__kv_bool(ben::String("ok"), true); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
                                      } else {
                                        if ((method == ben::String("savedAlbums"))) {
                                          return server___albums_json(library__saved_albums(store));
                                        } else {
                                          if ((method == ben::String("isAlbumSaved"))) {
                                            auto aid = ben::or_else(json__get(body, ben::String("id")), ben::String(""));
                                            return json__obj([&]() { auto _v0 = json__kv_bool(ben::String("saved"), library__is_album_saved(store, aid)); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
                                          } else {
                                            if ((method == ben::String("library"))) {
                                              auto pls = library__playlists(store);
                                              ben::Array<ben::String> pj;
                                              { auto __ben_iter = pls;
                                              for (const auto& p : __ben_iter) {
                                                pj.push_back(json__obj(ben::make_arr_or_tup(json__kv(ben::String("id"), p.id), json__kv(ben::String("name"), p.name), json__kv_bool(ben::String("special"), p.special), json__kv_int(ben::String("count"), ben::RsValue::field_or_count(p)))));
                                              } }
                                              return json__obj(ben::make_arr_or_tup((ben::String("\"playlists\":") + ben::to_str(json__arr(pj))), (ben::String("\"albums\":") + ben::to_str(server___albums_json(library__saved_albums(store))))));
                                            } else {
                                              if (((method == ben::String("history")) || (method == ben::String("recentlyPlayed")))) {
                                                return server___tracks_json(library__history_tracks(store, static_cast<int64_t>(50LL)));
                                              } else {
                                                if ((method == ben::String("bandcampTags"))) {
                                                  ben::Array<ben::String> tags_j;
                                                  { auto __ben_iter = catalog__bandcamp_tags();
                                                  for (const auto& t : __ben_iter) {
                                                    tags_j.push_back(json__quote(t));
                                                  } }
                                                  return json__arr(tags_j);
                                                } else {
                                                  if ((method == ben::String("browse"))) {
                                                    auto svc = ben::or_else(json__get(body, ben::String("service")), ben::String("bandcamp"));
                                                    auto tag = ben::or_else(json__get(body, ben::String("tag")), ben::String("electronic"));
                                                    auto trs = catalog__service_sample_tracks(svc, tag);
                                                    return json__obj(ben::make_arr_or_tup((ben::String("\"tracks\":") + ben::to_str(server___tracks_json(trs))), ben::String("\"albums\":[]")));
                                                  } else {
                                                    if ((method == ben::String("loudness"))) {
                                                      auto id = ben::or_else(json__get(body, ben::String("id")), ben::String(""));
                                                      return audio__level_json(id, false, (-14.0));
                                                    }
                                                  }
                                                }
                                              }
                                            }
                                          }
                                        }
                                      }
                                    }
                                  }
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(239);
  return json__obj(ben::make_arr_or_tup(json__kv(ben::String("status"), ben::String("ok")), json__kv(ben::String("method"), method)));
}

void server___handle_conn(const LibraryStore& store, const ben::String& web_dir, int64_t cfd) {
  BEN_TRACE_FN("server___handle_conn", "src/server.ben", 241);
  BEN_TRACE_LINE(242);
  auto raw = net__net_read(cfd, static_cast<int64_t>(16384LL));
  BEN_TRACE_LINE(243);
  if (raw.empty()) {
    net__net_close(cfd);
    return;
  }
  BEN_TRACE_LINE(246);
  auto req = http__http_parse_request(raw);
  BEN_TRACE_LINE(247);
  auto path = req.path;
  BEN_TRACE_LINE(248);
  auto qsplit = ben::str_split(path, ben::String("?"));
  BEN_TRACE_LINE(249);
  path = ben::get_idx<0>(qsplit);
  BEN_TRACE_LINE(251);
  auto resp = http__http_text(static_cast<int64_t>(404LL), ben::String("Not Found"));
  BEN_TRACE_LINE(252);
  if (((path == ben::String("/")) || (path == ben::String("/index.html")))) {
    auto idx_path = (ben::to_str(web_dir) + ben::String("/index.html"));
    if (fs__path_exists(idx_path)) {
      auto html = ben::or_else(fs__read_text(idx_path), ben::String("<h1>Earshot Web</h1>"));
      resp = http__http_html(static_cast<int64_t>(200LL), html);
    } else {
      resp = http__http_html(static_cast<int64_t>(200LL), ben::String("<!doctype html><html><body style=\"background:#0d0f14;color:#f2f3f7;font-family:sans-serif;padding:32px\"><h1>Earshot Web</h1><p>Native BenLang HTTP server running.</p></body></html>"));
    }
  } else {
    if ((path == ben::String("/api/events"))) {
      resp = HttpResponse{static_cast<int64_t>(200LL), ben::String("text/event-stream"), ben::String("event: library\ndata: ready\n\n")};
    } else {
      if (((path == ben::String("/api/levels")) || (path == ben::String("/api/envelope")))) {
        auto bands = audio__goertzel_6bands(ben::make_arr_or_tup(0.25, 0.5, (-0.25), (-0.5), 0.3, 0.6, (-0.3), (-0.6)), static_cast<int64_t>(44100LL));
        auto csv = audio__format_bands_csv(bands);
        resp = HttpResponse{static_cast<int64_t>(200LL), ben::String("text/event-stream"), (ben::String("event: levels\ndata: ") + ben::to_str(csv) + ben::String("\n\n"))};
      } else {
        if (ben::str_starts_with(path, ben::String("/api/"))) {
          auto method = ben::ben_slice(path, static_cast<int64_t>(5LL), static_cast<int64_t>(path.size()));
          auto out_json = server___handle_api(store, method, req.body);
          resp = http__http_json(static_cast<int64_t>(200LL), out_json);
        }
      }
    }
  }
  BEN_TRACE_LINE(270);
  (void)(net__net_write(cfd, http__http_format_response(resp)));
  BEN_TRACE_LINE(271);
  net__net_close(cfd);
}

int64_t server__run_server(const ben::String& listen_addr) {
  BEN_TRACE_FN("server__run_server", "src/server.ben", 273);
  BEN_TRACE_LINE(274);
  auto store = library__open_library();
  BEN_TRACE_LINE(275);
  auto web_dir = server__find_web_dir();
  BEN_TRACE_LINE(276);
  auto hp = server___parse_listen(listen_addr);
  BEN_TRACE_LINE(277);
  auto host = ben::get_idx<0>(hp);
  BEN_TRACE_LINE(278);
  auto req_port = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<1>(hp))), static_cast<int64_t>(8790LL));
  BEN_TRACE_LINE(280);
  auto lfd = ben::or_else(net__net_listen(host, req_port), (-static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(281);
  if ((lfd < static_cast<int64_t>(0LL))) {
    ben::print((ben::String("earshot-server: failed to bind ") + ben::to_str(listen_addr)));
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(285);
  auto actual_port = req_port;
  BEN_TRACE_LINE(286);
  if ((actual_port == static_cast<int64_t>(0LL))) {
    auto bp = server___bound_port(lfd);
    if ((bp > static_cast<int64_t>(0LL))) {
      actual_port = ben::move(bp);
    }
  }
  BEN_TRACE_LINE(291);
  ben::print((ben::String("Earshot's web version: http://") + ben::to_str(host) + ben::String(":") + ben::to_str(actual_port) + ben::String(" (interface from ") + ben::to_str(web_dir) + ben::String(", data dir: ") + ben::to_str(catalog__data_dir()) + ben::String(")")));
  BEN_TRACE_LINE(294);
  auto hold = ben::or_else(ben::env_get(ben::String("EARSHOT_SERVER_HOLD")), ben::String(""));
  BEN_TRACE_LINE(295);
  if (((req_port == static_cast<int64_t>(0LL)) && hold.empty())) {
    net__net_close(lfd);
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(299);
  while (true) {
    auto cfd = ben::or_else(net__net_accept(lfd), (-static_cast<int64_t>(1LL)));
    if ((cfd < static_cast<int64_t>(0LL))) {
      break;
    }
    server___handle_conn(store, web_dir, cfd);
  }
  BEN_TRACE_LINE(304);
  net__net_close(lfd);
  BEN_TRACE_LINE(305);
  return static_cast<int64_t>(0LL);
}

