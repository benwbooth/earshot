#include "ben_common.hpp"

void _print_help() {
  BEN_TRACE_FN("_print_help", "src/main.ben", 19);
  BEN_TRACE_LINE(20);
  ben::print(ben::String("Earshot 0.1.0 — Multi-source music player (Deezer, YouTube, Bandcamp, SoundCloud, Mixcloud, Internet Archive, Reddit radio)"));
  BEN_TRACE_LINE(21);
  ben::print(ben::String(""));
  BEN_TRACE_LINE(22);
  ben::print(ben::String("Usage: earshot [OPTIONS]"));
  BEN_TRACE_LINE(23);
  ben::print(ben::String(""));
  BEN_TRACE_LINE(24);
  ben::print(ben::String("Options:"));
  BEN_TRACE_LINE(25);
  ben::print(ben::String("  -h, --help            Print this help message and exit"));
  BEN_TRACE_LINE(26);
  ben::print(ben::String("  -V, --version         Print version information and exit"));
  BEN_TRACE_LINE(27);
  ben::print(ben::String("      --background      Start minimized to the system tray"));
  BEN_TRACE_LINE(28);
  ben::print(ben::String("      --server          Start the standalone HTTP web/API server"));
  BEN_TRACE_LINE(29);
  ben::print(ben::String("      --screenshot PATH Render initial UI frame to a PPM file and exit"));
  BEN_TRACE_LINE(30);
  ben::print(ben::String("      --self-test       Run native core/audio/catalog/library verification"));
  BEN_TRACE_LINE(31);
  ben::print(ben::String(""));
  BEN_TRACE_LINE(32);
  ben::print(ben::String("Environment:"));
  BEN_TRACE_LINE(33);
  ben::print(ben::String("  EARSHOT_LISTEN        Bind HTTP server on host:port (e.g. 127.0.0.1:8790 or 127.0.0.1:0)"));
  BEN_TRACE_LINE(34);
  ben::print(ben::String("  EARSHOT_DATA_DIR      Directory for earshot.db and cached radio/mix data"));
  BEN_TRACE_LINE(35);
  ben::print(ben::String("  EARSHOT_WEB_DIR       Directory containing static Web UI assets"));
}

int64_t _run_background_tray(const LibraryStore& store) {
  BEN_TRACE_FN("_run_background_tray", "src/main.ben", 37);
  BEN_TRACE_LINE(38);
  (void)(process__run_cmd(ben::String("gdbus"), ben::make_arr_or_tup(ben::String("call"), ben::String("--session"), ben::String("--dest"), ben::String("org.kde.StatusNotifierWatcher"), ben::String("--object-path"), ben::String("/StatusNotifierWatcher"), ben::String("--method"), ben::String("org.freedesktop.DBus.Peer.Ping"))));
  BEN_TRACE_LINE(44);
  auto pls = library__playlists(store);
  BEN_TRACE_LINE(45);
  ben::print((ben::String("earshot: started in background tray mode (") + ben::to_str(__ben_field_or_len(pls)) + ben::String(" playlist(s), db=") + ben::to_str(store.db_path) + ben::String(")")));
  BEN_TRACE_LINE(46);
  return static_cast<int64_t>(0LL);
}

void _reload_library(AppState& st, const LibraryStore& store) {
  BEN_TRACE_FN("_reload_library", "src/main.ben", 48);
  BEN_TRACE_LINE(49);
  st.playlists = library__playlists(store);
  BEN_TRACE_LINE(50);
  st.liked_keys = library__liked_keys(store);
  BEN_TRACE_LINE(51);
  st.saved_albums = library__saved_albums(store);
  BEN_TRACE_LINE(52);
  st.history = library__history_tracks(store, static_cast<int64_t>(50LL));
  BEN_TRACE_LINE(53);
  st.custom_stations = library__custom_stations(store);
}

AppState _init_state(const LibraryStore& store) {
  BEN_TRACE_FN("_init_state", "src/main.ben", 55);
  BEN_TRACE_LINE(56);
  auto mixes = catalog__load_cached_foryou();
  BEN_TRACE_LINE(57);
  auto def_tracks = catalog__default_tracks();
  BEN_TRACE_LINE(58);
  ben::Array<Track> def_queue = def_tracks;
  BEN_TRACE_LINE(59);
  if (((__ben_field_or_len(mixes) > static_cast<int64_t>(0LL)) && (!ben::get_idx<0>(mixes).tracks.empty()))) {
    def_queue = ben::get_idx<0>(mixes).tracks;
  }
  BEN_TRACE_LINE(61);
  auto cur_track = ben::get_idx<0>(def_queue);
  BEN_TRACE_LINE(62);
  auto cur_ctx = ben::String("Daily Mix 3");
  BEN_TRACE_LINE(63);
  if ((__ben_field_or_len(mixes) > static_cast<int64_t>(0LL))) {
    cur_ctx = ben::get_idx<0>(mixes).title;
  }
  BEN_TRACE_LINE(66);
  auto pls = library__playlists(store);
  BEN_TRACE_LINE(67);
  auto liked = library__liked_keys(store);
  BEN_TRACE_LINE(68);
  auto salbs = library__saved_albums(store);
  BEN_TRACE_LINE(69);
  auto hist = library__history_tracks(store, static_cast<int64_t>(50LL));
  BEN_TRACE_LINE(70);
  auto csts = library__custom_stations(store);
  BEN_TRACE_LINE(71);
  if ((__ben_field_or_len(hist) > static_cast<int64_t>(0LL))) {
    cur_track = ben::get_idx<0>(hist);
  }
  BEN_TRACE_LINE(74);
  return AppState{ben::String("home"), ben::String(""), {}, {}, static_cast<int64_t>(1320LL), static_cast<int64_t>(860LL), static_cast<int64_t>(0LL), ben::String(""), false, false, false, false, ben::String(""), ben::String(""), ben::String(""), ben::move(cur_track), true, false, false, static_cast<int64_t>(82LL), static_cast<int64_t>(78LL), false, false, static_cast<int64_t>(0LL), false, true, false, true, ben::move(cur_ctx), ben::move(def_queue), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), ben::String("discover-weekly"), ben::move(mixes), def_tracks, catalog__default_albums(), {}, ben::String("Top Hits"), ben::String("Most popular right now"), def_tracks, catalog__default_albums(), ben::get_idx<0>(catalog__default_albums()), def_tracks, ben::String(""), {}, ben::String("electronic"), catalog__service_sample_tracks(ben::String("bandcamp"), ben::String("electronic")), ben::move(pls), ben::move(salbs), ben::move(hist), ben::move(csts), ben::move(liked)};
}

void _push_nav(AppState& st, const ben::String& page, const ben::String& arg) {
  BEN_TRACE_FN("_push_nav", "src/main.ben", 128);
  BEN_TRACE_LINE(129);
  if (((st.page == page) && (st.page_arg == arg))) {
    return;
  }
  BEN_TRACE_LINE(131);
  st.nav_stack_pages.push_back(st.page);
  BEN_TRACE_LINE(132);
  st.nav_stack_args.push_back(st.page_arg);
  BEN_TRACE_LINE(133);
  st.page = page;
  BEN_TRACE_LINE(134);
  st.page_arg = arg;
  BEN_TRACE_LINE(135);
  st.scroll_y = static_cast<int64_t>(0LL);
}

void _pop_nav(AppState& st) {
  BEN_TRACE_FN("_pop_nav", "src/main.ben", 137);
  BEN_TRACE_LINE(138);
  auto n = __ben_field_or_len(st.nav_stack_pages);
  BEN_TRACE_LINE(139);
  if ((n == static_cast<int64_t>(0LL))) {
    return;
  }
  BEN_TRACE_LINE(141);
  st.page = st.nav_stack_pages[(n - static_cast<int64_t>(1LL))];
  BEN_TRACE_LINE(142);
  st.page_arg = st.nav_stack_args[(n - static_cast<int64_t>(1LL))];
  BEN_TRACE_LINE(143);
  ben::Array<ben::String> np;
  BEN_TRACE_LINE(144);
  ben::Array<ben::String> na;
  BEN_TRACE_LINE(145);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(146);
  while ((i < (n - static_cast<int64_t>(1LL)))) {
    np.push_back(st.nav_stack_pages[i]);
    na.push_back(st.nav_stack_args[i]);
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(150);
  st.nav_stack_pages = ben::move(np);
  BEN_TRACE_LINE(151);
  st.nav_stack_args = ben::move(na);
  BEN_TRACE_LINE(152);
  st.scroll_y = static_cast<int64_t>(0LL);
}

void _play_list(AppState& st, const LibraryStore& store, const ben::Array<Track>& trs, int64_t idx, const ben::String& ctx) {
  BEN_TRACE_FN("_play_list", "src/main.ben", 154);
  BEN_TRACE_LINE(155);
  if (trs.empty()) {
    return;
  }
  BEN_TRACE_LINE(157);
  auto i = idx;
  BEN_TRACE_LINE(158);
  if (((i < static_cast<int64_t>(0LL)) || (i >= __ben_field_or_len(trs)))) {
    i = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(160);
  st.queue = trs;
  BEN_TRACE_LINE(161);
  st.queue_idx = i;
  BEN_TRACE_LINE(162);
  st.current_track = trs[i];
  BEN_TRACE_LINE(163);
  st.has_current = true;
  BEN_TRACE_LINE(164);
  st.playing = true;
  BEN_TRACE_LINE(165);
  st.position_sec = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(166);
  st.play_context = ctx;
  BEN_TRACE_LINE(167);
  library__record_history(store, st.current_track);
  BEN_TRACE_LINE(168);
  st.history = library__history_tracks(store, static_cast<int64_t>(50LL));
}

ben::Array<Track> _active_page_tracks(const AppState& st) {
  BEN_TRACE_FN("_active_page_tracks", "src/main.ben", 170);
  BEN_TRACE_LINE(171);
  if ((st.page == ben::String("home"))) {
    { auto __ben_iter = st.mixes;
    for (const auto& m : __ben_iter) {
      if ((m.id == st.selected_mix_id)) {
        return m.tracks;
      }
    } }
    if ((__ben_field_or_len(st.mixes) > static_cast<int64_t>(0LL))) {
      return ben::get_idx<0>(st.mixes).tracks;
    }
    return st.trending_tracks;
  } else {
    if ((st.page == ben::String("trending"))) {
      return st.trending_tracks;
    } else {
      if ((st.page == ben::String("search"))) {
        return st.search_tracks;
      } else {
        if ((st.page == ben::String("radio"))) {
          return st.station_tracks;
        } else {
          if (((st.page == ben::String("bandcamp")) || (st.page == ben::String("service")))) {
            return st.service_tracks;
          } else {
            if ((st.page == ben::String("chart"))) {
              return st.chart_tracks;
            } else {
              if ((st.page == ben::String("album"))) {
                return st.album_tracks;
              } else {
                if ((st.page == ben::String("queue"))) {
                  return st.queue;
                } else {
                  if ((st.page == ben::String("history"))) {
                    return st.history;
                  } else {
                    if ((st.page == ben::String("playlist"))) {
                      { auto __ben_iter = st.playlists;
                      for (const auto& p : __ben_iter) {
                        if ((p.id == st.page_arg)) {
                          return p.tracks;
                        }
                      } }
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
  BEN_TRACE_LINE(198);
  return st.trending_tracks;
}

bool _has_key(const ben::Array<ben::String>& keys, const ben::String& k) {
  BEN_TRACE_FN("_has_key", "src/main.ben", 200);
  BEN_TRACE_LINE(201);
  { auto __ben_iter = keys;
  for (const auto& x : __ben_iter) {
    if ((x == k)) {
      return true;
    }
  } }
  BEN_TRACE_LINE(204);
  return false;
}

ben::String _unwrap_ico(const ben::String& act) {
  BEN_TRACE_FN("_unwrap_ico", "src/main.ben", 206);
  BEN_TRACE_LINE(207);
  if (ben::str_starts_with(act, ben::String("ico:"))) {
    auto rest = ben::ben_slice(act, static_cast<int64_t>(4LL), static_cast<int64_t>(act.size()));
    auto cpos = ben::str_split(rest, ben::String(":"));
    if ((__ben_field_or_len(cpos) >= static_cast<int64_t>(2LL))) {
      auto prefix_len = (__ben_field_or_len(ben::get_idx<0>(cpos)) + static_cast<int64_t>(1LL));
      return ben::ben_slice(rest, prefix_len, static_cast<int64_t>(rest.size()));
    }
  }
  BEN_TRACE_LINE(214);
  return act;
}

Rect _node_rect(const UiTree& tree, const ben::String& act) {
  BEN_TRACE_FN("_node_rect", "src/main.ben", 216);
  BEN_TRACE_LINE(217);
  { auto __ben_iter = tree.nodes;
  for (const auto& n : __ben_iter) {
    if ((n.action == act)) {
      return n.rect;
    }
  } }
  BEN_TRACE_LINE(220);
  return Rect{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)};
}

bool _dispatch_action(AppState& st, const LibraryStore& store, const UiTree& tree, const ben::String& raw_act, int64_t mx) {
  BEN_TRACE_FN("_dispatch_action", "src/main.ben", 222);
  BEN_TRACE_LINE(223);
  auto act = _unwrap_ico(raw_act);
  BEN_TRACE_LINE(224);
  if (act.empty()) {
    return false;
  }
  BEN_TRACE_LINE(226);
  if ((act == ben::String("window:drag"))) {
    ui__window_start_move();
    return false;
  } else {
    if ((act == ben::String("window:minimize"))) {
      ui__window_minimize();
      return false;
    } else {
      if ((act == ben::String("window:maximize"))) {
        ui__window_toggle_maximize();
        return false;
      } else {
        if ((act == ben::String("window:close"))) {
          return true;
        }
      }
    }
  }
  BEN_TRACE_LINE(238);
  if ((act == ben::String("menu:toggle"))) {
    st.show_menu = (!st.show_menu);
    return false;
  } else {
    if ((act == ben::String("menu:close"))) {
      st.show_menu = false;
      return false;
    }
  }
  BEN_TRACE_LINE(245);
  st.show_menu = false;
  BEN_TRACE_LINE(247);
  if ((act == ben::String("input:search"))) {
    st.search_focused = true;
    st.modal_input = st.modal_input;
    return false;
  } else {
    if ((act == ben::String("action:clear_search"))) {
      st.search_query = ben::String("");
      st.search_tracks = {};
      return false;
    } else {
      if ((act == ben::String("input:modal"))) {
        return false;
      } else {
        if ((act == ben::String("modal:close"))) {
          st.modal = ben::String("");
          st.modal_input = ben::String("");
          return false;
        } else {
          if ((act == ben::String("modal:new_playlist"))) {
            st.modal = ben::String("new_playlist");
            st.modal_input = ben::String("");
            return false;
          } else {
            if ((act == ben::String("modal:import"))) {
              st.modal = ben::String("import");
              st.modal_input = ben::String("");
              return false;
            } else {
              if ((act == ben::String("modal:add_station"))) {
                st.modal = ben::String("add_station");
                st.modal_input = ben::String("");
                return false;
              } else {
                if ((act == ben::String("modal:about"))) {
                  st.modal = ben::String("about");
                  st.modal_input = ben::String("");
                  return false;
                } else {
                  if ((act == ben::String("modal:submit"))) {
                    auto val = st.modal_input.trim();
                    if (((st.modal == ben::String("new_playlist")) && (!val.empty()))) {
                      auto pid = library__create_playlist(store, val, {});
                      _reload_library(st, store);
                      if ((!pid.empty())) {
                        _push_nav(st, ben::String("playlist"), pid);
                      }
                    } else {
                      if (((st.modal == ben::String("add_station")) && (!val.empty()))) {
                        auto clean = ben::move(val);
                        if ((ben::str_starts_with(clean, ben::String("r/")) || ben::str_starts_with(clean, ben::String("R/")))) {
                          clean = ben::ben_slice(clean, static_cast<int64_t>(2LL), static_cast<int64_t>(clean.size()));
                        }
                        library__add_custom_station(store, clean);
                        _reload_library(st, store);
                        st.selected_station = clean;
                        st.station_tracks = catalog__fetch_reddit_station(clean);
                        _push_nav(st, ben::String("radio"), clean);
                      } else {
                        if (((st.modal == ben::String("import")) && (!val.empty()))) {
                          (void)(library__create_playlist(store, ben::String("Imported Playlist"), catalog__default_tracks()));
                          _reload_library(st, store);
                        }
                      }
                    }
                    st.modal = ben::String("");
                    st.modal_input = ben::String("");
                    return false;
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(300);
  st.search_focused = false;
  BEN_TRACE_LINE(302);
  if ((act == ben::String("nav:back"))) {
    _pop_nav(st);
  } else {
    if ((act == ben::String("nav:home"))) {
      _push_nav(st, ben::String("home"), ben::String(""));
    } else {
      if ((act == ben::String("nav:search"))) {
        _push_nav(st, ben::String("search"), ben::String(""));
        st.search_focused = true;
      } else {
        if ((act == ben::String("nav:trending"))) {
          _push_nav(st, ben::String("trending"), ben::String(""));
        } else {
          if ((act == ben::String("nav:radio"))) {
            _push_nav(st, ben::String("radio"), ben::String(""));
          } else {
            if ((act == ben::String("nav:radio_clear"))) {
              st.selected_station = ben::String("");
              st.station_tracks = {};
            } else {
              if ((act == ben::String("nav:bandcamp"))) {
                st.service_tag = ben::String("electronic");
                st.service_tracks = catalog__service_sample_tracks(ben::String("bandcamp"), ben::String("electronic"));
                _push_nav(st, ben::String("bandcamp"), ben::String(""));
              } else {
                if (ben::str_starts_with(act, ben::String("nav:svc:"))) {
                  auto svc = ben::ben_slice(act, static_cast<int64_t>(8LL), static_cast<int64_t>(act.size()));
                  auto tags = catalog__service_tags(svc);
                  auto first_tag = ben::String("Trending");
                  if ((__ben_field_or_len(tags) > static_cast<int64_t>(0LL))) {
                    first_tag = ben::get_idx<0>(tags);
                  }
                  st.service_tag = first_tag;
                  st.service_tracks = catalog__service_sample_tracks(svc, first_tag);
                  _push_nav(st, ben::String("service"), svc);
                } else {
                  if ((act == ben::String("nav:queue"))) {
                    _push_nav(st, ben::String("queue"), ben::String(""));
                  } else {
                    if ((act == ben::String("nav:albums"))) {
                      _push_nav(st, ben::String("albums"), ben::String(""));
                    } else {
                      if ((act == ben::String("nav:history"))) {
                        _push_nav(st, ben::String("history"), ben::String(""));
                      } else {
                        if (ben::str_starts_with(act, ben::String("nav:pl:"))) {
                          _push_nav(st, ben::String("playlist"), ben::ben_slice(act, static_cast<int64_t>(7LL), static_cast<int64_t>(act.size())));
                        } else {
                          if (ben::str_starts_with(act, ben::String("svctag:"))) {
                            auto parts = ben::str_split(ben::ben_slice(act, static_cast<int64_t>(7LL), static_cast<int64_t>(act.size())), ben::String(":"));
                            if ((__ben_field_or_len(parts) >= static_cast<int64_t>(2LL))) {
                              st.service_tag = ben::get_idx<1>(parts);
                              st.service_tracks = catalog__service_sample_tracks(ben::get_idx<0>(parts), ben::get_idx<1>(parts));
                            }
                          } else {
                            if (ben::str_starts_with(act, ben::String("mix:"))) {
                              auto parts = ben::str_split(ben::ben_slice(act, static_cast<int64_t>(4LL), static_cast<int64_t>(act.size())), ben::String(":"));
                              if ((__ben_field_or_len(parts) >= static_cast<int64_t>(2LL))) {
                                st.selected_mix_id = ben::get_idx<1>(parts);
                              }
                            } else {
                              if (ben::str_starts_with(act, ben::String("era:"))) {
                                auto eid = ben::ben_slice(act, static_cast<int64_t>(4LL), static_cast<int64_t>(act.size()));
                                st.chart_title = (ben::String("Best of the ") + ben::to_str(eid));
                                st.chart_subtitle = (ben::String("The biggest songs of the ") + ben::to_str(eid));
                                st.chart_tracks = catalog__fetch_deezer_chart(ben::String("0"));
                                _push_nav(st, ben::String("chart"), eid);
                              } else {
                                if (ben::str_starts_with(act, ben::String("genre:"))) {
                                  auto parts = ben::str_split(ben::ben_slice(act, static_cast<int64_t>(6LL), static_cast<int64_t>(act.size())), ben::String(":"));
                                  if ((__ben_field_or_len(parts) >= static_cast<int64_t>(3LL))) {
                                    auto gid = ben::get_idx<0>(parts);
                                    auto gname = ben::get_idx<2>(parts);
                                    st.chart_title = ben::move(gname);
                                    st.chart_subtitle = ben::String("Most popular right now");
                                    st.chart_tracks = catalog__fetch_deezer_chart(gid);
                                    _push_nav(st, ben::String("chart"), gid);
                                  }
                                } else {
                                  if (ben::str_starts_with(act, ben::String("radio:"))) {
                                    auto parts = ben::str_split(ben::ben_slice(act, static_cast<int64_t>(6LL), static_cast<int64_t>(act.size())), ben::String(":"));
                                    if ((__ben_field_or_len(parts) >= static_cast<int64_t>(2LL))) {
                                      auto sub = ben::get_idx<1>(parts);
                                      st.selected_station = sub;
                                      st.station_tracks = catalog__fetch_reddit_station(sub);
                                      _push_nav(st, ben::String("radio"), sub);
                                    }
                                  } else {
                                    if (ben::str_starts_with(act, ben::String("open:album:"))) {
                                      auto aid = ben::ben_slice(act, static_cast<int64_t>(11LL), static_cast<int64_t>(act.size()));
                                      { auto __ben_iter = st.trending_albums;
                                      for (const auto& a : __ben_iter) {
                                        if ((a.id == aid)) {
                                          st.selected_album = a;
                                          break;
                                        }
                                      } }
                                      { auto __ben_iter = st.saved_albums;
                                      for (const auto& a : __ben_iter) {
                                        if ((a.id == aid)) {
                                          st.selected_album = a;
                                          break;
                                        }
                                      } }
                                      st.album_tracks = catalog__fetch_deezer_album_tracks(aid);
                                      _push_nav(st, ben::String("album"), aid);
                                    } else {
                                      if ((act == ben::String("action:toggle_album_list"))) {
                                        st.album_list_mode = (!st.album_list_mode);
                                      } else {
                                        if ((act == ben::String("action:toggle_save_album"))) {
                                          (void)(library__toggle_save_album(store, st.selected_album));
                                          _reload_library(st, store);
                                        } else {
                                          if ((act == ben::String("action:refresh_mixes"))) {
                                            st.mixes = catalog__load_cached_foryou();
                                          } else {
                                            if ((act == ben::String("action:save_mix_pl"))) {
                                              auto trs = _active_page_tracks(st);
                                              (void)(library__create_playlist(store, ben::String("Saved Mix"), trs));
                                              _reload_library(st, store);
                                            } else {
                                              if (ben::str_starts_with(act, ben::String("play:idx:"))) {
                                                auto idx = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(act, static_cast<int64_t>(9LL), static_cast<int64_t>(act.size())))), static_cast<int64_t>(0LL));
                                                auto trs = _active_page_tracks(st);
                                                _play_list(st, store, trs, idx, st.page);
                                              } else {
                                                if (ben::str_starts_with(act, ben::String("play:trending:"))) {
                                                  auto idx = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(act, static_cast<int64_t>(14LL), static_cast<int64_t>(act.size())))), static_cast<int64_t>(0LL));
                                                  _play_list(st, store, st.trending_tracks, idx, ben::String("Trending now"));
                                                } else {
                                                  if ((act == ben::String("play:mix"))) {
                                                    auto trs = _active_page_tracks(st);
                                                    _play_list(st, store, trs, static_cast<int64_t>(0LL), st.selected_mix_id);
                                                  } else {
                                                    if ((act == ben::String("play:shuffle_mix"))) {
                                                      st.shuffle = true;
                                                      auto trs = _active_page_tracks(st);
                                                      _play_list(st, store, trs, static_cast<int64_t>(0LL), st.selected_mix_id);
                                                    } else {
                                                      if ((act == ben::String("play:station"))) {
                                                        _play_list(st, store, st.station_tracks, static_cast<int64_t>(0LL), (ben::String("r/") + ben::to_str(st.selected_station)));
                                                      } else {
                                                        if ((act == ben::String("play:service"))) {
                                                          _play_list(st, store, st.service_tracks, static_cast<int64_t>(0LL), st.service_tag);
                                                        } else {
                                                          if ((act == ben::String("play:chart"))) {
                                                            _play_list(st, store, st.chart_tracks, static_cast<int64_t>(0LL), st.chart_title);
                                                          } else {
                                                            if ((act == ben::String("play:album"))) {
                                                              _play_list(st, store, st.album_tracks, static_cast<int64_t>(0LL), st.selected_album.title);
                                                            } else {
                                                              if ((act == ben::String("play:curlist"))) {
                                                                auto trs = _active_page_tracks(st);
                                                                _play_list(st, store, trs, static_cast<int64_t>(0LL), st.page);
                                                              } else {
                                                                if ((act == ben::String("player:toggle"))) {
                                                                  if (st.has_current) {
                                                                    st.playing = (!st.playing);
                                                                  }
                                                                } else {
                                                                  if ((act == ben::String("player:prev"))) {
                                                                    if ((st.queue_idx > static_cast<int64_t>(0LL))) {
                                                                      st.queue_idx -= static_cast<int64_t>(1LL);
                                                                      st.current_track = st.queue[st.queue_idx];
                                                                      st.position_sec = static_cast<int64_t>(0LL);
                                                                      st.playing = true;
                                                                    } else {
                                                                      st.position_sec = static_cast<int64_t>(0LL);
                                                                    }
                                                                  } else {
                                                                    if ((act == ben::String("player:next"))) {
                                                                      if (((st.queue_idx + static_cast<int64_t>(1LL)) < __ben_field_or_len(st.queue))) {
                                                                        st.queue_idx += static_cast<int64_t>(1LL);
                                                                        st.current_track = st.queue[st.queue_idx];
                                                                        st.position_sec = static_cast<int64_t>(0LL);
                                                                        st.playing = true;
                                                                      } else {
                                                                        if (((st.repeat_mode == static_cast<int64_t>(1LL)) && (__ben_field_or_len(st.queue) > static_cast<int64_t>(0LL)))) {
                                                                          st.queue_idx = static_cast<int64_t>(0LL);
                                                                          st.current_track = ben::get_idx<0>(st.queue);
                                                                          st.position_sec = static_cast<int64_t>(0LL);
                                                                          st.playing = true;
                                                                        }
                                                                      }
                                                                    } else {
                                                                      if ((act == ben::String("player:shuffle"))) {
                                                                        st.shuffle = (!st.shuffle);
                                                                      } else {
                                                                        if ((act == ben::String("player:repeat"))) {
                                                                          st.repeat_mode = ((st.repeat_mode + static_cast<int64_t>(1LL)) % static_cast<int64_t>(3LL));
                                                                        } else {
                                                                          if ((act == ben::String("player:radio"))) {
                                                                            st.radio_mode = (!st.radio_mode);
                                                                          } else {
                                                                            if ((act == ben::String("player:mute"))) {
                                                                              st.muted = (!st.muted);
                                                                            } else {
                                                                              if ((act == ben::String("player:mini"))) {
                                                                                st.mini_mode = (!st.mini_mode);
                                                                                if (st.mini_mode) {
                                                                                  st.win_w = static_cast<int64_t>(420LL);
                                                                                  st.win_h = static_cast<int64_t>(220LL);
                                                                                } else {
                                                                                  st.win_w = static_cast<int64_t>(1320LL);
                                                                                  st.win_h = static_cast<int64_t>(860LL);
                                                                                }
                                                                              } else {
                                                                                if ((act == ben::String("player:like"))) {
                                                                                  if (st.has_current) {
                                                                                    auto now_liked = (!_has_key(st.liked_keys, st.current_track.key));
                                                                                    library__set_liked(store, st.current_track, now_liked);
                                                                                    _reload_library(st, store);
                                                                                  }
                                                                                } else {
                                                                                  if ((act == ben::String("player:seek"))) {
                                                                                    auto r = _node_rect(tree, ben::String("player:seek"));
                                                                                    if ((((r.w > static_cast<int64_t>(0LL)) && st.has_current) && (st.current_track.duration > static_cast<int64_t>(0LL)))) {
                                                                                      auto frac = (((mx - r.x) * static_cast<int64_t>(100LL)) / r.w);
                                                                                      if ((frac < static_cast<int64_t>(0LL))) {
                                                                                        frac = static_cast<int64_t>(0LL);
                                                                                      }
                                                                                      if ((frac > static_cast<int64_t>(100LL))) {
                                                                                        frac = static_cast<int64_t>(100LL);
                                                                                      }
                                                                                      st.position_sec = ((st.current_track.duration * frac) / static_cast<int64_t>(100LL));
                                                                                    }
                                                                                  } else {
                                                                                    if ((act == ben::String("player:volume"))) {
                                                                                      auto r = _node_rect(tree, ben::String("player:volume"));
                                                                                      if ((r.w > static_cast<int64_t>(0LL))) {
                                                                                        auto pct = (((mx - r.x) * static_cast<int64_t>(100LL)) / r.w);
                                                                                        if ((pct < static_cast<int64_t>(0LL))) {
                                                                                          pct = static_cast<int64_t>(0LL);
                                                                                        }
                                                                                        if ((pct > static_cast<int64_t>(100LL))) {
                                                                                          pct = static_cast<int64_t>(100LL);
                                                                                        }
                                                                                        st.volume_pct = ben::move(pct);
                                                                                        st.muted = false;
                                                                                      }
                                                                                    } else {
                                                                                      if (ben::str_starts_with(act, ben::String("like:track:"))) {
                                                                                        auto idx = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(act, static_cast<int64_t>(11LL), static_cast<int64_t>(act.size())))), static_cast<int64_t>(0LL));
                                                                                        auto trs = _active_page_tracks(st);
                                                                                        if (((idx >= static_cast<int64_t>(0LL)) && (idx < __ben_field_or_len(trs)))) {
                                                                                          auto t = trs[idx];
                                                                                          auto now_liked = (!_has_key(st.liked_keys, t.key));
                                                                                          library__set_liked(store, t, now_liked);
                                                                                          _reload_library(st, store);
                                                                                        }
                                                                                      } else {
                                                                                        if (ben::str_starts_with(act, ben::String("addpl:track:"))) {
                                                                                          auto idx = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::ben_slice(act, static_cast<int64_t>(12LL), static_cast<int64_t>(act.size())))), static_cast<int64_t>(0LL));
                                                                                          auto trs = _active_page_tracks(st);
                                                                                          if (((idx >= static_cast<int64_t>(0LL)) && (idx < __ben_field_or_len(trs)))) {
                                                                                            auto t = trs[idx];
                                                                                            auto target_pid = ben::String("");
                                                                                            { auto __ben_iter = st.playlists;
                                                                                            for (const auto& p : __ben_iter) {
                                                                                              if ((!p.special)) {
                                                                                                target_pid = p.id;
                                                                                                break;
                                                                                              }
                                                                                            } }
                                                                                            if (target_pid.empty()) {
                                                                                              target_pid = library__create_playlist(store, ben::String("My Earshot Playlist"), [&]() { auto _v0 = ben::move(t); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
                                                                                            } else {
                                                                                              library__add_to_playlist(store, target_pid, t);
                                                                                            }
                                                                                            _reload_library(st, store);
                                                                                          }
                                                                                        } else {
                                                                                          if ((act == ben::String("opt:leveling"))) {
                                                                                            st.leveling = (!st.leveling);
                                                                                          } else {
                                                                                            if ((act == ben::String("opt:explicit"))) {
                                                                                              st.hide_explicit = (!st.hide_explicit);
                                                                                            } else {
                                                                                              if ((act == ben::String("opt:prefer_music"))) {
                                                                                                st.prefer_music = (!st.prefer_music);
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
  BEN_TRACE_LINE(507);
  return false;
}

int64_t _run_self_tests() {
  BEN_TRACE_FN("_run_self_tests", "src/main.ben", 509);
  BEN_TRACE_LINE(510);
  int64_t fails = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(511);
  auto r_th = theme__verify_theme();
  BEN_TRACE_LINE(512);
  ben::print((ben::String("theme: ") + ben::to_str(r_th)));
  BEN_TRACE_LINE(513);
  if ((r_th != ben::String("ok"))) {
    fails += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(515);
  auto r_au = audio__verify_audio();
  BEN_TRACE_LINE(516);
  ben::print((ben::String("audio: ") + ben::to_str(r_au)));
  BEN_TRACE_LINE(517);
  if ((r_au != ben::String("ok"))) {
    fails += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(519);
  auto r_ca = catalog__verify_catalog();
  BEN_TRACE_LINE(520);
  ben::print((ben::String("catalog: ") + ben::to_str(r_ca)));
  BEN_TRACE_LINE(521);
  if ((r_ca != ben::String("ok"))) {
    fails += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(523);
  auto r_li = library__verify_library_sqlite();
  BEN_TRACE_LINE(524);
  ben::print((ben::String("library: ") + ben::to_str(r_li)));
  BEN_TRACE_LINE(525);
  if ((r_li != ben::String("ok"))) {
    fails += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(527);
  if ((fails > static_cast<int64_t>(0LL))) {
    return static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(529);
  return static_cast<int64_t>(0LL);
}

int64_t main_run() {
  BEN_TRACE_FN("main_run", "src/main.ben", 531);
  BEN_TRACE_LINE(532);
  auto args = ben::cli_args();
  BEN_TRACE_LINE(533);
  auto bg_flag = false;
  BEN_TRACE_LINE(534);
  auto srv_flag = false;
  BEN_TRACE_LINE(535);
  auto self_test_flag = false;
  BEN_TRACE_LINE(536);
  auto shot_arg = ben::String("");
  BEN_TRACE_LINE(538);
  int64_t ai = static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(539);
  while ((ai < __ben_field_or_len(args))) {
    auto a = args[ai];
    if (((a == ben::String("--help")) || (a == ben::String("-h")))) {
      _print_help();
      return static_cast<int64_t>(0LL);
    } else {
      if ((((a == ben::String("--version")) || (a == ben::String("-V"))) || (a == ben::String("-v")))) {
        ben::print(ben::String("earshot 0.1.0"));
        return static_cast<int64_t>(0LL);
      } else {
        if ((a == ben::String("--background"))) {
          bg_flag = true;
        } else {
          if ((a == ben::String("--server"))) {
            srv_flag = true;
          } else {
            if ((a == ben::String("--self-test"))) {
              self_test_flag = true;
            } else {
              if ((a == ben::String("--screenshot"))) {
                if (((ai + static_cast<int64_t>(1LL)) < __ben_field_or_len(args))) {
                  shot_arg = args[(ai + static_cast<int64_t>(1LL))];
                  ai += static_cast<int64_t>(1LL);
                }
              }
            }
          }
        }
      }
    }
    ai += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(559);
  if (self_test_flag) {
    return _run_self_tests();
  }
  BEN_TRACE_LINE(562);
  auto listen_env = ben::or_else(ben::env_get(ben::String("EARSHOT_LISTEN")), ben::String(""));
  BEN_TRACE_LINE(563);
  if ((srv_flag || (!listen_env.empty()))) {
    auto addr = ben::move(listen_env);
    if (addr.empty()) {
      addr = ben::String("127.0.0.1:8790");
    }
    return server__run_server(addr);
  }
  BEN_TRACE_LINE(569);
  auto store = library__open_library();
  BEN_TRACE_LINE(570);
  if (bg_flag) {
    return _run_background_tray(store);
  }
  BEN_TRACE_LINE(573);
  auto st = _init_state(store);
  BEN_TRACE_LINE(574);
  if ((!ben::or_else(ben::env_get(ben::String("EARSHOT_OPEN_MENU")), ben::String("")).empty())) {
    st.show_menu = true;
  }
  BEN_TRACE_LINE(577);
  if ((!shot_arg.empty())) {
    auto c = ui__canvas_new(st.win_w, st.win_h);
    auto tree = ui_app__build_tree(st);
    ui_app__render_with_overlays(c, tree, st, ben::String(""));
    (void)(ui__save_ppm(c, shot_arg));
    return static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(584);
  auto is_shot = (!ben::or_else(ben::env_get(ben::String("BENUI_SCREENSHOT")), ben::String("")).empty());
  BEN_TRACE_LINE(585);
  auto quit = false;
  BEN_TRACE_LINE(587);
  if (ui__window_open_app(ben::String("Earshot"), ben::String("earshot"), true)) {
    auto init_w = ui__window_width();
    auto init_h = ui__window_height();
    if (((init_w >= static_cast<int64_t>(480LL)) && (init_h >= static_cast<int64_t>(360LL)))) {
      st.win_w = ben::move(init_w);
      st.win_h = ben::move(init_h);
    }
    auto canvas = ui__canvas_new(st.win_w, st.win_h);
    auto dirty = true;
    auto hovered = ben::String("");
    auto tree = ui_app__build_tree(st);
    int64_t tick_ms = static_cast<int64_t>(0LL);
    while ((!quit)) {
      if (dirty) {
        tree = ui_app__build_tree(st);
        if ((!st.mini_mode)) {
          st.scroll_y = ui__ui_scroll_value(tree);
        }
        ui_app__render_with_overlays(canvas, tree, st, hovered);
        (void)(ui__window_present(canvas));
        dirty = false;
      }
      int64_t ev = (-static_cast<int64_t>(1LL));
      if (is_shot) {
        ev = ui__window_wait_event();
      } else {
        ev = ui__window_wait_event_timeout(static_cast<int64_t>(200LL));
      }
      if ((ev == static_cast<int64_t>(0LL))) {
        if ((st.playing && st.has_current)) {
          st.wave_tick += static_cast<int64_t>(1LL);
          tick_ms += static_cast<int64_t>(200LL);
          if ((tick_ms >= static_cast<int64_t>(1000LL))) {
            tick_ms = static_cast<int64_t>(0LL);
            st.position_sec += static_cast<int64_t>(1LL);
            if (((st.current_track.duration > static_cast<int64_t>(0LL)) && (st.position_sec >= st.current_track.duration))) {
              (void)(_dispatch_action(st, store, tree, ben::String("player:next"), static_cast<int64_t>(0LL)));
            }
          }
          dirty = true;
        }
      } else {
        if ((ev < static_cast<int64_t>(0LL))) {
          quit = true;
        } else {
          if ((ev == static_cast<int64_t>(1LL))) {
            auto mx = ui__mouse_x();
            auto my = ui__mouse_y();
            auto act = ui__hit_test(tree, mx, my);
            if (_dispatch_action(st, store, tree, act, mx)) {
              quit = true;
            }
            dirty = true;
          } else {
            if ((ev == static_cast<int64_t>(2LL))) {
              auto nw = ui__window_width();
              auto nh = ui__window_height();
              if (((nw >= static_cast<int64_t>(420LL)) && (nh >= static_cast<int64_t>(200LL)))) {
                st.win_w = nw;
                st.win_h = nh;
                ui__canvas_resize(canvas, st.win_w, st.win_h);
                dirty = true;
              }
            } else {
              if ((ev == static_cast<int64_t>(3LL))) {
                st.scroll_y += ui__ui_scroll_dy();
                if ((st.scroll_y < static_cast<int64_t>(0LL))) {
                  st.scroll_y = static_cast<int64_t>(0LL);
                }
                dirty = true;
              } else {
                if ((ev == static_cast<int64_t>(4LL))) {
                  auto kc = ui__key_code();
                  auto ch = ui__key_char();
                  if ((kc == static_cast<int64_t>(1LL))) {
                    st.show_menu = false;
                    st.modal = ben::String("");
                    st.search_focused = false;
                    dirty = true;
                  } else {
                    if (((!st.modal.empty()) && (st.modal != ben::String("about")))) {
                      if ((kc == static_cast<int64_t>(28LL))) {
                        (void)(_dispatch_action(st, store, tree, ben::String("modal:submit"), static_cast<int64_t>(0LL)));
                      } else {
                        st.modal_input = ui__key_edit(st.modal_input, kc, ch);
                      }
                      dirty = true;
                    } else {
                      if (st.search_focused) {
                        if ((kc == static_cast<int64_t>(28LL))) {
                          st.search_tracks = catalog__fetch_deezer_search(st.search_query);
                          _push_nav(st, ben::String("search"), st.search_query);
                        } else {
                          st.search_query = ui__key_edit(st.search_query, kc, ch);
                        }
                        dirty = true;
                      } else {
                        if ((kc == static_cast<int64_t>(57LL))) {
                          (void)(_dispatch_action(st, store, tree, ben::String("player:toggle"), static_cast<int64_t>(0LL)));
                          dirty = true;
                        } else {
                          if (((ch == ben::String("m")) || (ch == ben::String("M")))) {
                            (void)(_dispatch_action(st, store, tree, ben::String("player:mute"), static_cast<int64_t>(0LL)));
                            dirty = true;
                          } else {
                            if (((ch == ben::String("n")) || (ch == ben::String("N")))) {
                              (void)(_dispatch_action(st, store, tree, ben::String("player:next"), static_cast<int64_t>(0LL)));
                              dirty = true;
                            } else {
                              if (((ch == ben::String("p")) || (ch == ben::String("P")))) {
                                (void)(_dispatch_action(st, store, tree, ben::String("player:prev"), static_cast<int64_t>(0LL)));
                                dirty = true;
                              } else {
                                if ((ch == ben::String("/"))) {
                                  st.search_focused = true;
                                  dirty = true;
                                }
                              }
                            }
                          }
                        }
                      }
                    }
                  }
                } else {
                  if ((ev == static_cast<int64_t>(5LL))) {
                    auto nhov = ui__hit_test(tree, ui__mouse_x(), ui__mouse_y());
                    if ((nhov != hovered)) {
                      hovered = nhov;
                      dirty = true;
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  } else {
    ben::print((ben::String("earshot-ben: ready (") + ben::to_str(__ben_field_or_len(st.playlists)) + ben::String(" playlist(s), ") + ben::to_str(__ben_field_or_len(st.trending_tracks)) + ben::String(" tracks)")));
  }
  BEN_TRACE_LINE(690);
  return static_cast<int64_t>(0LL);
}

