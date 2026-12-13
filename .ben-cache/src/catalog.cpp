#include "ben_common.hpp"

int64_t catalog___skip_ws(const ben::String& s, int64_t pos, int64_t n) {
  BEN_TRACE_FN("catalog___skip_ws", "src/catalog.ben", 63);
  BEN_TRACE_LINE(64);
  auto i = pos;
  BEN_TRACE_LINE(65);
  while ((i < n)) {
    auto b = ben::str_byte_at(s, i);
    if (((((b != static_cast<int64_t>(32LL)) && (b != static_cast<int64_t>(9LL))) && (b != static_cast<int64_t>(10LL))) && (b != static_cast<int64_t>(13LL)))) {
      break;
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(70);
  return i;
}

int64_t catalog___skip_json_str(const ben::String& s, int64_t pos, int64_t n) {
  BEN_TRACE_FN("catalog___skip_json_str", "src/catalog.ben", 72);
  BEN_TRACE_LINE(73);
  auto i = (pos + static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(74);
  while ((i < n)) {
    auto b = ben::str_byte_at(s, i);
    if ((b == static_cast<int64_t>(92LL))) {
      i += static_cast<int64_t>(2LL);
      continue;
    }
    if ((b == static_cast<int64_t>(34LL))) {
      return (i + static_cast<int64_t>(1LL));
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(82);
  return n;
}

int64_t catalog___find_matching(const ben::String& s, int64_t pos, int64_t n, int64_t open_b, int64_t close_b) {
  BEN_TRACE_FN("catalog___find_matching", "src/catalog.ben", 84);
  BEN_TRACE_LINE(85);
  auto i = pos;
  BEN_TRACE_LINE(86);
  int64_t depth = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(87);
  while ((i < n)) {
    auto b = ben::str_byte_at(s, i);
    if ((b == static_cast<int64_t>(34LL))) {
      i = catalog___skip_json_str(s, i, n);
      continue;
    }
    if ((b == open_b)) {
      depth += static_cast<int64_t>(1LL);
    } else {
      if ((b == close_b)) {
        depth -= static_cast<int64_t>(1LL);
        if ((depth == static_cast<int64_t>(0LL))) {
          return (i + static_cast<int64_t>(1LL));
        }
      }
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(99);
  return n;
}

ben::String catalog__extract_json_block(const ben::String& raw, const ben::String& key, int64_t open_b, int64_t close_b) {
  BEN_TRACE_FN("catalog__extract_json_block", "src/catalog.ben", 101);
  BEN_TRACE_LINE(102);
  auto needle = (ben::String("\"") + ben::to_str(key) + ben::String("\""));
  BEN_TRACE_LINE(103);
  auto n = __ben_field_or_len(raw);
  BEN_TRACE_LINE(104);
  auto nl = __ben_field_or_len(needle);
  BEN_TRACE_LINE(105);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(106);
  while (((i + nl) <= n)) {
    auto b = ben::str_byte_at(raw, i);
    if ((b == static_cast<int64_t>(34LL))) {
      auto matched = true;
      if (((i + nl) <= n)) {
        int64_t k = static_cast<int64_t>(0LL);
        while ((k < nl)) {
          if ((ben::str_byte_at(raw, (i + k)) != ben::str_byte_at(needle, k))) {
            matched = false;
            break;
          }
          k += static_cast<int64_t>(1LL);
        }
      } else {
        matched = false;
      }
      if (matched) {
        auto j = catalog___skip_ws(raw, (i + nl), n);
        if (((j < n) && (ben::str_byte_at(raw, j) == static_cast<int64_t>(58LL)))) {
          auto vpos = catalog___skip_ws(raw, (j + static_cast<int64_t>(1LL)), n);
          if (((vpos < n) && (ben::str_byte_at(raw, vpos) == open_b))) {
            auto vend = catalog___find_matching(raw, vpos, n, open_b, close_b);
            return ben::ben_slice(raw, vpos, vend);
          }
        }
      }
      i = catalog___skip_json_str(raw, i, n);
      continue;
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(129);
  return ben::String("");
}

ben::Array<ben::String> catalog__split_json_array(const ben::String& arr_raw) {
  BEN_TRACE_FN("catalog__split_json_array", "src/catalog.ben", 131);
  BEN_TRACE_LINE(132);
  ben::Array<ben::String> out;
  BEN_TRACE_LINE(133);
  auto n = __ben_field_or_len(arr_raw);
  BEN_TRACE_LINE(134);
  auto i = catalog___skip_ws(arr_raw, static_cast<int64_t>(0LL), n);
  BEN_TRACE_LINE(135);
  if (((i >= n) || (ben::str_byte_at(arr_raw, i) != static_cast<int64_t>(91LL)))) {
    return out;
  }
  BEN_TRACE_LINE(137);
  i += static_cast<int64_t>(1LL);
  BEN_TRACE_LINE(138);
  while ((i < n)) {
    i = catalog___skip_ws(arr_raw, i, n);
    if ((i >= n)) {
      break;
    }
    auto b = ben::str_byte_at(arr_raw, i);
    if ((b == static_cast<int64_t>(93LL))) {
      break;
    }
    if ((b == static_cast<int64_t>(44LL))) {
      i += static_cast<int64_t>(1LL);
      continue;
    }
    if ((b == static_cast<int64_t>(123LL))) {
      auto end = catalog___find_matching(arr_raw, i, n, static_cast<int64_t>(123LL), static_cast<int64_t>(125LL));
      out.push_back(ben::ben_slice(arr_raw, i, end));
      i = end;
    } else {
      if ((b == static_cast<int64_t>(91LL))) {
        auto end = catalog___find_matching(arr_raw, i, n, static_cast<int64_t>(91LL), static_cast<int64_t>(93LL));
        out.push_back(ben::ben_slice(arr_raw, i, end));
        i = end;
      } else {
        if ((b == static_cast<int64_t>(34LL))) {
          auto end = catalog___skip_json_str(arr_raw, i, n);
          out.push_back(ben::ben_slice(arr_raw, i, end));
          i = end;
        } else {
          auto j = i;
          while ((j < n)) {
            auto cb = ben::str_byte_at(arr_raw, j);
            if (((cb == static_cast<int64_t>(44LL)) || (cb == static_cast<int64_t>(93LL)))) {
              break;
            }
            j += static_cast<int64_t>(1LL);
          }
          out.push_back(ben::ben_slice(arr_raw, i, j).trim());
          i = j;
        }
      }
    }
  }
  BEN_TRACE_LINE(169);
  return out;
}

ben::String catalog__jstr(const ben::String& raw, const ben::String& key) {
  BEN_TRACE_FN("catalog__jstr", "src/catalog.ben", 171);
  BEN_TRACE_LINE(172);
  return ben::or_else(json__get(raw, key), ben::String(""));
}

int64_t catalog__jint(const ben::String& raw, const ben::String& key) {
  BEN_TRACE_FN("catalog__jint", "src/catalog.ben", 174);
  BEN_TRACE_LINE(175);
  auto v = ben::or_else(json__get(raw, key), ben::String("0"));
  BEN_TRACE_LINE(176);
  return ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(v.trim())), static_cast<int64_t>(0LL));
}

bool catalog__jbool(const ben::String& raw, const ben::String& key) {
  BEN_TRACE_FN("catalog__jbool", "src/catalog.ben", 178);
  BEN_TRACE_LINE(179);
  auto v = ben::or_else(json__get(raw, key), ben::String("")).trim();
  BEN_TRACE_LINE(180);
  return (v == ben::String("true"));
}

Track catalog__track_from_json(const ben::String& raw) {
  BEN_TRACE_FN("catalog__track_from_json", "src/catalog.ben", 182);
  BEN_TRACE_LINE(183);
  auto key = catalog__jstr(raw, ben::String("key"));
  BEN_TRACE_LINE(184);
  auto title = catalog__jstr(raw, ben::String("title"));
  BEN_TRACE_LINE(185);
  auto artist = catalog__jstr(raw, ben::String("artist"));
  BEN_TRACE_LINE(186);
  auto artist_id = catalog__jstr(raw, ben::String("artistId"));
  BEN_TRACE_LINE(187);
  auto album = catalog__jstr(raw, ben::String("album"));
  BEN_TRACE_LINE(188);
  auto album_id = catalog__jstr(raw, ben::String("albumId"));
  BEN_TRACE_LINE(189);
  auto duration = catalog__jint(raw, ben::String("duration"));
  BEN_TRACE_LINE(190);
  auto explicit_ = catalog__jbool(raw, ben::String("explicit"));
  BEN_TRACE_LINE(191);
  auto service = catalog__jstr(raw, ben::String("service"));
  BEN_TRACE_LINE(192);
  if (service.empty()) {
    if (ben::str_starts_with(key, ben::String("yt:"))) {
      service = ben::String("youtube");
    } else {
      if (ben::str_starts_with(key, ben::String("bc:"))) {
        service = ben::String("bandcamp");
      } else {
        if (ben::str_starts_with(key, ben::String("sc:"))) {
          service = ben::String("soundcloud");
        } else {
          if (ben::str_starts_with(key, ben::String("mc:"))) {
            service = ben::String("mixcloud");
          } else {
            if (ben::str_starts_with(key, ben::String("ia:"))) {
              service = ben::String("archive");
            } else {
              service = ben::String("deezer");
            }
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(205);
  auto page_url = catalog__jstr(raw, ben::String("url"));
  BEN_TRACE_LINE(206);
  return Track{ben::move(key), ben::move(title), ben::move(artist), ben::move(artist_id), ben::move(album), ben::move(album_id), ben::move(duration), ben::move(explicit_), ben::move(service), ben::move(page_url)};
}

ben::String catalog__track_to_json(const Track& t) {
  BEN_TRACE_FN("catalog__track_to_json", "src/catalog.ben", 208);
  BEN_TRACE_LINE(209);
  return json__obj(ben::make_arr_or_tup(json__kv(ben::String("key"), t.key), json__kv(ben::String("title"), t.title), json__kv(ben::String("artist"), t.artist), json__kv(ben::String("artistId"), t.artist_id), json__kv(ben::String("album"), t.album), json__kv(ben::String("albumId"), t.album_id), json__kv_int(ben::String("duration"), t.duration), json__kv_bool(ben::String("explicit"), t.explicit_), json__kv(ben::String("service"), t.service), json__kv(ben::String("url"), t.page_url)));
}

Album catalog__album_from_json(const ben::String& raw) {
  BEN_TRACE_FN("catalog__album_from_json", "src/catalog.ben", 222);
  BEN_TRACE_LINE(223);
  auto id = catalog__jstr(raw, ben::String("id"));
  BEN_TRACE_LINE(224);
  auto title = catalog__jstr(raw, ben::String("title"));
  BEN_TRACE_LINE(225);
  auto artist = catalog__jstr(raw, ben::String("artist"));
  BEN_TRACE_LINE(226);
  auto artist_id = catalog__jstr(raw, ben::String("artistId"));
  BEN_TRACE_LINE(227);
  auto year = catalog__jstr(raw, ben::String("year"));
  BEN_TRACE_LINE(228);
  auto track_count = catalog__jint(raw, ben::String("trackCount"));
  BEN_TRACE_LINE(229);
  auto service = catalog__jstr(raw, ben::String("service"));
  BEN_TRACE_LINE(230);
  if (service.empty()) {
    service = ben::String("deezer");
  }
  BEN_TRACE_LINE(232);
  return Album{ben::move(id), ben::move(title), ben::move(artist), ben::move(artist_id), ben::move(year), ben::move(track_count), ben::move(service)};
}

ben::String catalog__album_to_json(const Album& a) {
  BEN_TRACE_FN("catalog__album_to_json", "src/catalog.ben", 234);
  BEN_TRACE_LINE(235);
  return json__obj(ben::make_arr_or_tup(json__kv(ben::String("id"), a.id), json__kv(ben::String("title"), a.title), json__kv(ben::String("artist"), a.artist), json__kv(ben::String("artistId"), a.artist_id), json__kv(ben::String("year"), a.year), json__kv_int(ben::String("trackCount"), a.track_count), json__kv(ben::String("service"), a.service)));
}

Track catalog__deezer_track_from_json(const ben::String& raw) {
  BEN_TRACE_FN("catalog__deezer_track_from_json", "src/catalog.ben", 245);
  BEN_TRACE_LINE(246);
  auto id = catalog__jstr(raw, ben::String("id"));
  BEN_TRACE_LINE(247);
  auto title = catalog__jstr(raw, ben::String("title"));
  BEN_TRACE_LINE(248);
  auto art_obj = catalog__extract_json_block(raw, ben::String("artist"), static_cast<int64_t>(123LL), static_cast<int64_t>(125LL));
  BEN_TRACE_LINE(249);
  auto alb_obj = catalog__extract_json_block(raw, ben::String("album"), static_cast<int64_t>(123LL), static_cast<int64_t>(125LL));
  BEN_TRACE_LINE(250);
  auto artist = catalog__jstr(art_obj, ben::String("name"));
  BEN_TRACE_LINE(251);
  auto artist_id = catalog__jstr(art_obj, ben::String("id"));
  BEN_TRACE_LINE(252);
  auto album = catalog__jstr(alb_obj, ben::String("title"));
  BEN_TRACE_LINE(253);
  auto album_id = catalog__jstr(alb_obj, ben::String("id"));
  BEN_TRACE_LINE(254);
  auto duration = catalog__jint(raw, ben::String("duration"));
  BEN_TRACE_LINE(255);
  auto explicit_ = catalog__jbool(raw, ben::String("explicit_lyrics"));
  BEN_TRACE_LINE(256);
  return Track{(ben::String("dz:") + ben::to_str(id)), ben::move(title), ben::move(artist), ben::move(artist_id), ben::move(album), ben::move(album_id), ben::move(duration), ben::move(explicit_), ben::String("deezer"), (ben::String("https://www.deezer.com/track/") + ben::to_str(id))};
}

Album catalog__deezer_album_from_json(const ben::String& raw) {
  BEN_TRACE_FN("catalog__deezer_album_from_json", "src/catalog.ben", 269);
  BEN_TRACE_LINE(270);
  auto id = catalog__jstr(raw, ben::String("id"));
  BEN_TRACE_LINE(271);
  auto title = catalog__jstr(raw, ben::String("title"));
  BEN_TRACE_LINE(272);
  auto art_obj = catalog__extract_json_block(raw, ben::String("artist"), static_cast<int64_t>(123LL), static_cast<int64_t>(125LL));
  BEN_TRACE_LINE(273);
  auto artist = catalog__jstr(art_obj, ben::String("name"));
  BEN_TRACE_LINE(274);
  auto artist_id = catalog__jstr(art_obj, ben::String("id"));
  BEN_TRACE_LINE(275);
  auto rel = catalog__jstr(raw, ben::String("release_date"));
  BEN_TRACE_LINE(276);
  auto year = ben::String("");
  BEN_TRACE_LINE(277);
  if ((__ben_field_or_len(rel) >= static_cast<int64_t>(4LL))) {
    year = ben::ben_slice(rel, static_cast<int64_t>(0LL), static_cast<int64_t>(4LL));
  }
  BEN_TRACE_LINE(279);
  auto track_count = catalog__jint(raw, ben::String("nb_tracks"));
  BEN_TRACE_LINE(280);
  return Album{ben::move(id), ben::move(title), ben::move(artist), ben::move(artist_id), ben::move(year), ben::move(track_count), ben::String("deezer")};
}

ben::Array<Era> catalog__all_eras() {
  BEN_TRACE_FN("catalog__all_eras", "src/catalog.ben", 284);
  BEN_TRACE_LINE(285);
  return ben::make_arr_or_tup(Era{ben::String("2020s"), ben::String("2020s"), static_cast<int64_t>(255LL), static_cast<int64_t>(79LL), static_cast<int64_t>(109LL)}, Era{ben::String("2010s"), ben::String("2010s"), static_cast<int64_t>(255LL), static_cast<int64_t>(138LL), static_cast<int64_t>(61LL)}, Era{ben::String("2000s"), ben::String("2000s"), static_cast<int64_t>(245LL), static_cast<int64_t>(197LL), static_cast<int64_t>(66LL)}, Era{ben::String("90s"), ben::String("90s"), static_cast<int64_t>(61LL), static_cast<int64_t>(220LL), static_cast<int64_t>(151LL)}, Era{ben::String("80s"), ben::String("80s"), static_cast<int64_t>(61LL), static_cast<int64_t>(184LL), static_cast<int64_t>(255LL)}, Era{ben::String("70s"), ben::String("70s"), static_cast<int64_t>(139LL), static_cast<int64_t>(108LL), static_cast<int64_t>(255LL)}, Era{ben::String("60s"), ben::String("60s"), static_cast<int64_t>(211LL), static_cast<int64_t>(108LL), static_cast<int64_t>(255LL)}, Era{ben::String("50s"), ben::String("50s"), static_cast<int64_t>(255LL), static_cast<int64_t>(108LL), static_cast<int64_t>(181LL)});
}

ben::Array<Genre> catalog__all_genres() {
  BEN_TRACE_FN("catalog__all_genres", "src/catalog.ben", 296);
  BEN_TRACE_LINE(297);
  return ben::make_arr_or_tup(Genre{ben::String("132"), ben::String("Pop"), static_cast<int64_t>(0LL)}, Genre{ben::String("116"), ben::String("Rap/Hip Hop"), static_cast<int64_t>(1LL)}, Genre{ben::String("122"), ben::String("Reggaeton"), static_cast<int64_t>(2LL)}, Genre{ben::String("152"), ben::String("Rock"), static_cast<int64_t>(3LL)}, Genre{ben::String("113"), ben::String("Dance"), static_cast<int64_t>(4LL)}, Genre{ben::String("165"), ben::String("R&B"), static_cast<int64_t>(5LL)}, Genre{ben::String("85"), ben::String("Alternative"), static_cast<int64_t>(6LL)}, Genre{ben::String("186"), ben::String("Christian"), static_cast<int64_t>(0LL)}, Genre{ben::String("106"), ben::String("Electro"), static_cast<int64_t>(1LL)}, Genre{ben::String("466"), ben::String("Folk"), static_cast<int64_t>(2LL)}, Genre{ben::String("144"), ben::String("Reggae"), static_cast<int64_t>(3LL)}, Genre{ben::String("129"), ben::String("Jazz"), static_cast<int64_t>(4LL)}, Genre{ben::String("84"), ben::String("Country"), static_cast<int64_t>(5LL)}, Genre{ben::String("67"), ben::String("Salsa"), static_cast<int64_t>(6LL)}, Genre{ben::String("65"), ben::String("Traditional Mexicano"), static_cast<int64_t>(0LL)}, Genre{ben::String("98"), ben::String("Classical"), static_cast<int64_t>(1LL)}, Genre{ben::String("173"), ben::String("Films/Games"), static_cast<int64_t>(2LL)}, Genre{ben::String("464"), ben::String("Metal"), static_cast<int64_t>(3LL)}, Genre{ben::String("169"), ben::String("Soul & Funk"), static_cast<int64_t>(4LL)}, Genre{ben::String("2"), ben::String("African Music"), static_cast<int64_t>(5LL)}, Genre{ben::String("16"), ben::String("Asian Music"), static_cast<int64_t>(6LL)}, Genre{ben::String("153"), ben::String("Blues"), static_cast<int64_t>(0LL)}, Genre{ben::String("75"), ben::String("Brazilian Music"), static_cast<int64_t>(1LL)}, Genre{ben::String("71"), ben::String("Cumbia"), static_cast<int64_t>(2LL)}, Genre{ben::String("81"), ben::String("Indian Music"), static_cast<int64_t>(3LL)}, Genre{ben::String("95"), ben::String("Kids"), static_cast<int64_t>(4LL)}, Genre{ben::String("197"), ben::String("Latin Music"), static_cast<int64_t>(5LL)});
}

ben::Array<RadioStation> catalog__all_radio_stations() {
  BEN_TRACE_FN("catalog__all_radio_stations", "src/catalog.ben", 327);
  BEN_TRACE_LINE(328);
  return ben::make_arr_or_tup(RadioStation{ben::String("listentothis"), ben::String("r/listentothis"), ben::String("Discover"), ben::String("New and overlooked music")}, RadioStation{ben::String("Music"), ben::String("r/Music"), ben::String("Discover"), ben::String("Everything people are sharing")}, RadioStation{ben::String("ifyoulikeblank"), ben::String("r/ifyoulikeblank"), ben::String("Discover"), ben::String("Recommendations")}, RadioStation{ben::String("music_discovery"), ben::String("r/music_discovery"), ben::String("Discover"), ben::String("Fresh finds")}, RadioStation{ben::String("under10k"), ben::String("r/under10k"), ben::String("Discover"), ben::String("Artists with under 10k plays")}, RadioStation{ben::String("NewMusic"), ben::String("r/NewMusic"), ben::String("Discover"), ben::String("Just released")}, RadioStation{ben::String("indieheads"), ben::String("r/indieheads"), ben::String("Rock"), ben::String("Indie and alternative")}, RadioStation{ben::String("Rock"), ben::String("r/Rock"), ben::String("Rock"), ben::String("Rock of all kinds")}, RadioStation{ben::String("classicrock"), ben::String("r/classicrock"), ben::String("Rock"), ben::String("The greats")}, RadioStation{ben::String("postrock"), ben::String("r/postrock"), ben::String("Rock"), ben::String("Crescendos")}, RadioStation{ben::String("shoegaze"), ben::String("r/shoegaze"), ben::String("Rock"), ben::String("Walls of sound")}, RadioStation{ben::String("Punk"), ben::String("r/Punk"), ben::String("Rock"), ben::String("Fast and loud")}, RadioStation{ben::String("Metal"), ben::String("r/Metal"), ben::String("Rock"), ben::String("Heavy")}, RadioStation{ben::String("stonerrock"), ben::String("r/stonerrock"), ben::String("Rock"), ben::String("Fuzz and riffs")}, RadioStation{ben::String("progrockmusic"), ben::String("r/progrockmusic"), ben::String("Rock"), ben::String("Progressive rock")}, RadioStation{ben::String("electronicmusic"), ben::String("r/electronicmusic"), ben::String("Electronic"), ben::String("Electronic of all kinds")}, RadioStation{ben::String("House"), ben::String("r/House"), ben::String("Electronic"), ben::String("Four to the floor")}, RadioStation{ben::String("techno"), ben::String("r/techno"), ben::String("Electronic"), ben::String("Warehouse hours")}, RadioStation{ben::String("DnB"), ben::String("r/DnB"), ben::String("Electronic"), ben::String("Drum and bass")}, RadioStation{ben::String("ambientmusic"), ben::String("r/ambientmusic"), ben::String("Electronic"), ben::String("Slow and spacious")}, RadioStation{ben::String("synthwave"), ben::String("r/synthwave"), ben::String("Electronic"), ben::String("Neon nostalgia")}, RadioStation{ben::String("chillwave"), ben::String("r/chillwave"), ben::String("Electronic"), ben::String("Hazy and warm")}, RadioStation{ben::String("outrun"), ben::String("r/outrun"), ben::String("Electronic"), ben::String("Night drives")}, RadioStation{ben::String("hiphopheads"), ben::String("r/hiphopheads"), ben::String("Hip-hop & R&B"), ben::String("Hip-hop")}, RadioStation{ben::String("rnb"), ben::String("r/rnb"), ben::String("Hip-hop & R&B"), ben::String("Rhythm and blues")}, RadioStation{ben::String("trap"), ben::String("r/trap"), ben::String("Hip-hop & R&B"), ben::String("Trap")}, RadioStation{ben::String("LofiHipHop"), ben::String("r/LofiHipHop"), ben::String("Hip-hop & R&B"), ben::String("Beats to study to")}, RadioStation{ben::String("90sHipHop"), ben::String("r/90sHipHop"), ben::String("Hip-hop & R&B"), ben::String("Golden era")}, RadioStation{ben::String("Jazz"), ben::String("r/Jazz"), ben::String("Soul & Jazz"), ben::String("Jazz")}, RadioStation{ben::String("soulmusic"), ben::String("r/soulmusic"), ben::String("Soul & Jazz"), ben::String("Soul")}, RadioStation{ben::String("funk"), ben::String("r/funk"), ben::String("Soul & Jazz"), ben::String("Funk")}, RadioStation{ben::String("Blues"), ben::String("r/Blues"), ben::String("Soul & Jazz"), ben::String("Blues")}, RadioStation{ben::String("NuJazz"), ben::String("r/NuJazz"), ben::String("Soul & Jazz"), ben::String("Jazz meets electronics")}, RadioStation{ben::String("folk"), ben::String("r/folk"), ben::String("Folk & Country"), ben::String("Folk")}, RadioStation{ben::String("indiefolk"), ben::String("r/indiefolk"), ben::String("Folk & Country"), ben::String("Indie folk")}, RadioStation{ben::String("country"), ben::String("r/country"), ben::String("Folk & Country"), ben::String("Country")}, RadioStation{ben::String("Bluegrass"), ben::String("r/Bluegrass"), ben::String("Folk & Country"), ben::String("Bluegrass")}, RadioStation{ben::String("popheads"), ben::String("r/popheads"), ben::String("Pop"), ben::String("Pop")}, RadioStation{ben::String("kpop"), ben::String("r/kpop"), ben::String("Pop"), ben::String("K-pop")}, RadioStation{ben::String("indie_pop"), ben::String("r/indie_pop"), ben::String("Pop"), ben::String("Indie pop")}, RadioStation{ben::String("Disco"), ben::String("r/Disco"), ben::String("Pop"), ben::String("Disco")}, RadioStation{ben::String("WorldMusic"), ben::String("r/WorldMusic"), ben::String("World & more"), ben::String("Sounds from everywhere")}, RadioStation{ben::String("reggae"), ben::String("r/reggae"), ben::String("World & more"), ben::String("Reggae")}, RadioStation{ben::String("latinmusic"), ben::String("r/latinmusic"), ben::String("World & more"), ben::String("Latin")}, RadioStation{ben::String("Afrobeat"), ben::String("r/Afrobeat"), ben::String("World & more"), ben::String("Afrobeat")}, RadioStation{ben::String("classicalmusic"), ben::String("r/classicalmusic"), ben::String("World & more"), ben::String("Classical")}, RadioStation{ben::String("VintageObscura"), ben::String("r/VintageObscura"), ben::String("World & more"), ben::String("Rare and forgotten records")}, RadioStation{ben::String("70sMusic"), ben::String("r/70sMusic"), ben::String("World & more"), ben::String("The seventies")}, RadioStation{ben::String("80sMusic"), ben::String("r/80sMusic"), ben::String("World & more"), ben::String("The eighties")});
}

ben::Array<ben::String> catalog__bandcamp_tags() {
  BEN_TRACE_FN("catalog__bandcamp_tags", "src/catalog.ben", 380);
  BEN_TRACE_LINE(381);
  return ben::make_arr_or_tup(ben::String("electronic"), ben::String("ambient"), ben::String("indie"), ben::String("hip-hop"), ben::String("rock"), ben::String("jazz"), ben::String("metal"), ben::String("folk"), ben::String("experimental"), ben::String("synthwave"), ben::String("house"), ben::String("techno"));
}

ben::Array<ben::String> catalog__service_tags(const ben::String& svc) {
  BEN_TRACE_FN("catalog__service_tags", "src/catalog.ben", 383);
  BEN_TRACE_LINE(384);
  if ((svc == ben::String("youtube"))) {
    return ben::make_arr_or_tup(ben::String("Trending"), ben::String("Electronic"), ben::String("Ambient"), ben::String("Indie"), ben::String("Hip-Hop"), ben::String("Jazz"), ben::String("Synthwave"), ben::String("Live Sessions"));
  } else {
    if ((svc == ben::String("soundcloud"))) {
      return ben::make_arr_or_tup(ben::String("Electronic"), ben::String("Hip-Hop"), ben::String("House"), ben::String("Ambient"), ben::String("Indie"), ben::String("Techno"), ben::String("Drum & Bass"), ben::String("Lo-Fi"));
    } else {
      if ((svc == ben::String("mixcloud"))) {
        return ben::make_arr_or_tup(ben::String("Deep House"), ben::String("Ambient"), ben::String("Jazz"), ben::String("Soul & Funk"), ben::String("Techno"), ben::String("Balearic"), ben::String("Breaks"), ben::String("Dub"));
      } else {
        if ((svc == ben::String("archive"))) {
          return ben::make_arr_or_tup(ben::String("Live Concerts"), ben::String("Grateful Dead"), ben::String("78rpm & Swing"), ben::String("Jazz"), ben::String("Electronic"), ben::String("Field Recordings"), ben::String("Blues"));
        }
      }
    }
  }
  BEN_TRACE_LINE(392);
  return catalog__bandcamp_tags();
}

ben::Array<Track> catalog__default_tracks() {
  BEN_TRACE_FN("catalog__default_tracks", "src/catalog.ben", 394);
  BEN_TRACE_LINE(395);
  return ben::make_arr_or_tup(Track{ben::String("dz:281140021"), ben::String("Rapid Transport Links"), ben::String("Warrington-Runcorn New Town Development Plan"), ben::String("14552"), ben::String("Your Community Hub"), ben::String("6188201"), static_cast<int64_t>(374LL), false, ben::String("deezer"), ben::String("")}, Track{ben::String("dz:13791930"), ben::String("Midnight City"), ben::String("M83"), ben::String("1694"), ben::String("Hurry Up, We're Dreaming"), ben::String("1262014"), static_cast<int64_t>(243LL), false, ben::String("deezer"), ben::String("")}, Track{ben::String("dz:67238735"), ben::String("Instant Crush"), ben::String("Daft Punk feat. Julian Casablancas"), ben::String("27"), ben::String("Random Access Memories"), ben::String("6575789"), static_cast<int64_t>(337LL), false, ben::String("deezer"), ben::String("")}, Track{ben::String("dz:3135556"), ben::String("Harder, Better, Faster, Stronger"), ben::String("Daft Punk"), ben::String("27"), ben::String("Discovery"), ben::String("302127"), static_cast<int64_t>(224LL), false, ben::String("deezer"), ben::String("")}, Track{ben::String("dz:1109731"), ben::String("Everything In Its Right Place"), ben::String("Radiohead"), ben::String("399"), ben::String("Kid A"), ben::String("119606"), static_cast<int64_t>(251LL), false, ben::String("deezer"), ben::String("")}, Track{ben::String("dz:916424"), ben::String("Teardrop"), ben::String("Massive Attack"), ben::String("741"), ben::String("Mezzanine"), ben::String("103248"), static_cast<int64_t>(329LL), false, ben::String("deezer"), ben::String("")}, Track{ben::String("dz:7462109"), ben::String("Windowlicker"), ben::String("Aphex Twin"), ben::String("294"), ben::String("Windowlicker"), ben::String("691234"), static_cast<int64_t>(367LL), false, ben::String("deezer"), ben::String("")}, Track{ben::String("dz:8293104"), ben::String("Roygbiv"), ben::String("Boards of Canada"), ben::String("548"), ben::String("Music Has the Right to Children"), ben::String("821445"), static_cast<int64_t>(151LL), false, ben::String("deezer"), ben::String("")});
}

ben::Array<Album> catalog__default_albums() {
  BEN_TRACE_FN("catalog__default_albums", "src/catalog.ben", 406);
  BEN_TRACE_LINE(407);
  return ben::make_arr_or_tup(Album{ben::String("6188201"), ben::String("Your Community Hub"), ben::String("Warrington-Runcorn New Town Development Plan"), ben::String("14552"), ben::String("2024"), static_cast<int64_t>(8LL), ben::String("deezer")}, Album{ben::String("1262014"), ben::String("Hurry Up, We're Dreaming"), ben::String("M83"), ben::String("1694"), ben::String("2011"), static_cast<int64_t>(22LL), ben::String("deezer")}, Album{ben::String("6575789"), ben::String("Random Access Memories"), ben::String("Daft Punk"), ben::String("27"), ben::String("2013"), static_cast<int64_t>(13LL), ben::String("deezer")}, Album{ben::String("302127"), ben::String("Discovery"), ben::String("Daft Punk"), ben::String("27"), ben::String("2001"), static_cast<int64_t>(14LL), ben::String("deezer")}, Album{ben::String("119606"), ben::String("Kid A"), ben::String("Radiohead"), ben::String("399"), ben::String("2000"), static_cast<int64_t>(10LL), ben::String("deezer")}, Album{ben::String("103248"), ben::String("Mezzanine"), ben::String("Massive Attack"), ben::String("741"), ben::String("1998"), static_cast<int64_t>(11LL), ben::String("deezer")});
}

ben::Array<Mix> catalog__default_mixes() {
  BEN_TRACE_FN("catalog__default_mixes", "src/catalog.ben", 416);
  BEN_TRACE_LINE(417);
  auto tr = catalog__default_tracks();
  BEN_TRACE_LINE(418);
  return ben::make_arr_or_tup(Mix{ben::String("discover-weekly"), ben::String("Discover Weekly"), ben::String("New songs selected from your listening history and liked artists."), static_cast<int64_t>(1LL), tr}, Mix{ben::String("daily-1"), ben::String("Daily Mix 1"), ben::String("Electronic, synthwave & ambient essentials."), static_cast<int64_t>(0LL), ben::make_arr_or_tup(ben::get_idx<1>(tr), ben::get_idx<2>(tr), ben::get_idx<3>(tr), tr[static_cast<int64_t>(6LL)], tr[static_cast<int64_t>(7LL)])}, Mix{ben::String("daily-2"), ben::String("Daily Mix 2"), ben::String("Post-punk, shoegaze & indie classics."), static_cast<int64_t>(2LL), ben::make_arr_or_tup(ben::get_idx<4>(tr), ben::get_idx<5>(tr), ben::get_idx<0>(tr), ben::get_idx<1>(tr))}, Mix{ben::String("daily-3"), ben::String("Daily Mix 3"), ben::String("Analog synthesizers, public infrastructure & late-night krautrock."), static_cast<int64_t>(3LL), ben::make_arr_or_tup(ben::get_idx<0>(tr), tr[static_cast<int64_t>(7LL)], tr[static_cast<int64_t>(6LL)], ben::get_idx<5>(tr), ben::get_idx<4>(tr))});
}

ben::Array<Track> catalog__service_sample_tracks(const ben::String& svc, const ben::String& tag) {
  BEN_TRACE_FN("catalog__service_sample_tracks", "src/catalog.ben", 425);
  BEN_TRACE_LINE(426);
  if ((svc == ben::String("youtube"))) {
    return ben::make_arr_or_tup(Track{ben::String("yt:jfKfPfyJRdk"), (ben::String("lofi hip hop radio - beats to relax/study to (") + ben::to_str(tag) + ben::String(")")), ben::String("Lofi Girl"), ben::String(""), ben::String("YouTube Live"), ben::String("yt:jfKfPfyJRdk"), static_cast<int64_t>(3600LL), false, ben::String("youtube"), ben::String("https://www.youtube.com/watch?v=jfKfPfyJRdk")}, Track{ben::String("yt:4xDzrJKXOOY"), ben::String("synthwave radio - chill synth / retro beats"), ben::String("Lofi Girl Synthwave"), ben::String(""), ben::String("YouTube Mix"), ben::String("yt:4xDzrJKXOOY"), static_cast<int64_t>(2400LL), false, ben::String("youtube"), ben::String("https://www.youtube.com/watch?v=4xDzrJKXOOY")}, Track{ben::String("yt:5qap5aO4i9A"), ben::String("Tiny Desk Concert: Khruangbin"), ben::String("NPR Music"), ben::String(""), ben::String("Live Sessions"), ben::String("yt:5qap5aO4i9A"), static_cast<int64_t>(1120LL), false, ben::String("youtube"), ben::String("https://www.youtube.com/watch?v=5qap5aO4i9A")}, Track{ben::String("yt:9bZkp7q19f0"), ben::String("KEXP Live: Tycho"), ben::String("KEXP"), ben::String(""), ben::String("KEXP Sessions"), ben::String("yt:9bZkp7q19f0"), static_cast<int64_t>(1845LL), false, ben::String("youtube"), ben::String("https://www.youtube.com/watch?v=9bZkp7q19f0")});
  } else {
    if ((svc == ben::String("bandcamp"))) {
      return ben::make_arr_or_tup(Track{ben::String("bc:2190441"), (ben::String("Signals Through Concrete (") + ben::to_str(tag) + ben::String(")")), ben::String("Warrington-Runcorn New Town"), ben::String(""), ben::String("The Nation's Most Central Location"), ben::String("bc:https://warrington-runcorn.bandcamp.com/album/the-nations-most-central-location"), static_cast<int64_t>(312LL), false, ben::String("bandcamp"), (ben::String("https://bandcamp.com/discover/") + ben::to_str(tag))}, Track{ben::String("bc:2190442"), ben::String("Tidal Echoes"), ben::String("Slauson Malone 1"), ben::String(""), ben::String("Bandcamp Daily"), ben::String("bc:daily"), static_cast<int64_t>(218LL), false, ben::String("bandcamp"), (ben::String("https://bandcamp.com/discover/") + ben::to_str(tag))}, Track{ben::String("bc:2190443"), ben::String("Glass Harbour"), ben::String("Celer"), ben::String(""), ben::String("Ambient Selections"), ben::String("bc:ambient"), static_cast<int64_t>(405LL), false, ben::String("bandcamp"), (ben::String("https://bandcamp.com/discover/") + ben::to_str(tag))}, Track{ben::String("bc:2190444"), ben::String("Tape Loop No. 4"), ben::String("Rafael Anton Irisarri"), ben::String(""), ben::String("Ghostly Independent"), ben::String("bc:indie"), static_cast<int64_t>(288LL), false, ben::String("bandcamp"), (ben::String("https://bandcamp.com/discover/") + ben::to_str(tag))});
    } else {
      if ((svc == ben::String("soundcloud"))) {
        return ben::make_arr_or_tup(Track{ben::String("sc:881201"), (ben::String("Late Night Modular (") + ben::to_str(tag) + ben::String(")")), ben::String("Floating Points"), ben::String(""), ben::String("SoundCloud Discover"), ben::String("sc:881201"), static_cast<int64_t>(356LL), false, ben::String("soundcloud"), ben::String("https://soundcloud.com/discover")}, Track{ben::String("sc:881202"), ben::String("Subway Dub Edit"), ben::String("Four Tet"), ben::String(""), ben::String("SoundCloud Selects"), ben::String("sc:881202"), static_cast<int64_t>(294LL), false, ben::String("soundcloud"), ben::String("https://soundcloud.com/discover")}, Track{ben::String("sc:881203"), ben::String("Velvet Rain (Demo)"), ben::String("Bicep"), ben::String(""), ben::String("SoundCloud Underground"), ben::String("sc:881203"), static_cast<int64_t>(310LL), false, ben::String("soundcloud"), ben::String("https://soundcloud.com/discover")});
      } else {
        if ((svc == ben::String("mixcloud"))) {
          return ben::make_arr_or_tup(Track{ben::String("mc:/ntsradio/floating-points/"), (ben::String("NTS Radio: Floating Points (") + ben::to_str(tag) + ben::String(")")), ben::String("NTS Radio"), ben::String(""), ben::String("Mixcloud Shows"), ben::String("mc:/ntsradio/floating-points/"), static_cast<int64_t>(3600LL), false, ben::String("mixcloud"), ben::String("https://www.mixcloud.com/ntsradio/")}, Track{ben::String("mc:/residentadvisor/ra-900/"), ben::String("RA Podcast: Ambient & Deep Listening"), ben::String("Resident Advisor"), ben::String(""), ben::String("Mixcloud Shows"), ben::String("mc:/residentadvisor/ra-900/"), static_cast<int64_t>(4120LL), false, ben::String("mixcloud"), ben::String("https://www.mixcloud.com/residentadvisor/")}, Track{ben::String("mc:/worldwidefm/gilles-peterson/"), ben::String("Worldwide FM: Jazz & Broken Beat"), ben::String("Gilles Peterson"), ben::String(""), ben::String("Mixcloud Shows"), ben::String("mc:/worldwidefm/gilles-peterson/"), static_cast<int64_t>(3540LL), false, ben::String("mixcloud"), ben::String("https://www.mixcloud.com/worldwidefm/")});
        }
      }
    }
  }
  BEN_TRACE_LINE(452);
  return ben::make_arr_or_tup(Track{ben::String("ia:gd1977-05-08:01"), (ben::String("Scarlet Begonias > Fire on the Mountain (") + ben::to_str(tag) + ben::String(")")), ben::String("Grateful Dead"), ben::String(""), ben::String("Barton Hall, Cornell 1977-05-08"), ben::String("ia:gd1977-05-08.sbd.hicks.4982.sbeok.shnf"), static_cast<int64_t>(1510LL), false, ben::String("archive"), ben::String("https://archive.org/details/gd1977-05-08.sbd.hicks.4982.sbeok.shnf")}, Track{ben::String("ia:78rpm-miles-01"), ben::String("So What (Live Concert Archive)"), ben::String("Miles Davis Quintet"), ben::String(""), ben::String("Internet Archive Audio"), ben::String("ia:miles-1960"), static_cast<int64_t>(562LL), false, ben::String("archive"), ben::String("https://archive.org/details/audio_music")}, Track{ben::String("ia:fma-ambient-01"), ben::String("Arecibo Radio Signals"), ben::String("Free Music Archive"), ben::String(""), ben::String("Public Domain Electronics"), ben::String("ia:fma-electronic"), static_cast<int64_t>(284LL), false, ben::String("archive"), ben::String("https://archive.org/details/freemusicarchive")});
}

ben::String catalog__data_dir() {
  BEN_TRACE_FN("catalog__data_dir", "src/catalog.ben", 460);
  BEN_TRACE_LINE(461);
  auto ed = ben::or_else(ben::env_get(ben::String("EARSHOT_DATA_DIR")), ben::String(""));
  BEN_TRACE_LINE(462);
  if ((!ed.empty())) {
    return ed;
  }
  BEN_TRACE_LINE(464);
  auto xdg = ben::or_else(ben::env_get(ben::String("XDG_DATA_HOME")), ben::String(""));
  BEN_TRACE_LINE(465);
  auto base = ben::move(xdg);
  BEN_TRACE_LINE(466);
  if (base.empty()) {
    auto home = ben::or_else(ben::env_get(ben::String("HOME")), ben::String("/tmp"));
    base = (ben::to_str(home) + ben::String("/.local/share"));
  }
  BEN_TRACE_LINE(469);
  return (ben::to_str(base) + ben::String("/earshot"));
}

ben::String catalog__curl_get(const ben::String& url, int64_t timeout_sec) {
  BEN_TRACE_FN("catalog__curl_get", "src/catalog.ben", 471);
  BEN_TRACE_LINE(472);
  return ben::or_else(process__run_cmd(ben::String("curl"), ben::make_arr_or_tup(ben::String("-sL"), ben::String("--max-time"), ben::to_str(timeout_sec), ben::String("-A"), ben::String("Earshot/0.1"), url)), ben::String(""));
}

ben::String catalog__url_encode(const ben::String& s) {
  BEN_TRACE_FN("catalog__url_encode", "src/catalog.ben", 474);
  BEN_TRACE_LINE(475);
  auto out = ben::String("");
  BEN_TRACE_LINE(476);
  auto n = __ben_field_or_len(s);
  BEN_TRACE_LINE(477);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(478);
  while ((i < n)) {
    auto b = ben::str_byte_at(s, i);
    auto is_unres = ((((((((b >= static_cast<int64_t>(65LL)) && (b <= static_cast<int64_t>(90LL))) || ((b >= static_cast<int64_t>(97LL)) && (b <= static_cast<int64_t>(122LL)))) || ((b >= static_cast<int64_t>(48LL)) && (b <= static_cast<int64_t>(57LL)))) || (b == static_cast<int64_t>(45LL))) || (b == static_cast<int64_t>(95LL))) || (b == static_cast<int64_t>(46LL))) || (b == static_cast<int64_t>(126LL)));
    if (is_unres) {
      out += ben::str_from_byte(b);
    } else {
      if ((b == static_cast<int64_t>(32LL))) {
        out += ben::String("%20");
      } else {
        auto hi = ((b / static_cast<int64_t>(16LL)) % static_cast<int64_t>(16LL));
        auto lo = (b % static_cast<int64_t>(16LL));
        auto hex = ben::String("0123456789ABCDEF");
        out += (ben::String("%") + ben::to_str(ben::ben_slice(hex, hi, (hi + static_cast<int64_t>(1LL)))) + ben::to_str(ben::ben_slice(hex, lo, (lo + static_cast<int64_t>(1LL)))));
      }
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(491);
  return out;
}

ben::Array<Mix> catalog__load_cached_foryou() {
  BEN_TRACE_FN("catalog__load_cached_foryou", "src/catalog.ben", 493);
  BEN_TRACE_LINE(494);
  auto fy_path = (ben::to_str(catalog__data_dir()) + ben::String("/for-you.json"));
  BEN_TRACE_LINE(495);
  if ((!fs__path_exists(fy_path))) {
    return catalog__default_mixes();
  }
  BEN_TRACE_LINE(497);
  auto raw = ben::or_else(fs__read_text(fy_path), ben::String(""));
  BEN_TRACE_LINE(498);
  if ((__ben_field_or_len(raw) < static_cast<int64_t>(40LL))) {
    return catalog__default_mixes();
  }
  BEN_TRACE_LINE(500);
  ben::Array<Mix> mixes;
  BEN_TRACE_LINE(501);
  auto w_raw = catalog__extract_json_block(raw, ben::String("weekly"), static_cast<int64_t>(123LL), static_cast<int64_t>(125LL));
  BEN_TRACE_LINE(502);
  if ((!w_raw.empty())) {
    auto wt = catalog__jstr(w_raw, ben::String("title"));
    auto ws = catalog__jstr(w_raw, ben::String("subtitle"));
    auto warr = catalog__extract_json_block(w_raw, ben::String("tracks"), static_cast<int64_t>(91LL), static_cast<int64_t>(93LL));
    ben::Array<Track> wtracks;
    { auto __ben_iter = catalog__split_json_array(warr);
    for (const auto& item : __ben_iter) {
      auto t = catalog__track_from_json(item);
      if ((!t.title.empty())) {
        wtracks.push_back(t);
      }
    } }
    if ((!wtracks.empty())) {
      mixes.push_back(Mix{ben::String("discover-weekly"), ben::move(wt), ben::move(ws), static_cast<int64_t>(1LL), ben::move(wtracks)});
    }
  }
  BEN_TRACE_LINE(513);
  auto d_arr = catalog__extract_json_block(raw, ben::String("daily"), static_cast<int64_t>(91LL), static_cast<int64_t>(93LL));
  BEN_TRACE_LINE(514);
  int64_t di = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(515);
  { auto __ben_iter = catalog__split_json_array(d_arr);
  for (const auto& dobj : __ben_iter) {
    auto did = catalog__jstr(dobj, ben::String("id"));
    auto dtitle = catalog__jstr(dobj, ben::String("title"));
    auto dsub = catalog__jstr(dobj, ben::String("subtitle"));
    auto tarr = catalog__extract_json_block(dobj, ben::String("tracks"), static_cast<int64_t>(91LL), static_cast<int64_t>(93LL));
    ben::Array<Track> dtracks;
    { auto __ben_iter = catalog__split_json_array(tarr);
    for (const auto& item : __ben_iter) {
      auto t = catalog__track_from_json(item);
      if ((!t.title.empty())) {
        dtracks.push_back(t);
      }
    } }
    if ((!dtracks.empty())) {
      mixes.push_back(Mix{did, dtitle, dsub, ((di * static_cast<int64_t>(2LL)) % static_cast<int64_t>(6LL)), dtracks});
    }
    di += static_cast<int64_t>(1LL);
  } }
  BEN_TRACE_LINE(528);
  if (mixes.empty()) {
    return catalog__default_mixes();
  }
  BEN_TRACE_LINE(530);
  return mixes;
}

ben::Array<Track> catalog__fetch_deezer_chart(const ben::String& genre_id) {
  BEN_TRACE_FN("catalog__fetch_deezer_chart", "src/catalog.ben", 532);
  BEN_TRACE_LINE(533);
  auto raw = catalog__curl_get((ben::String("https://api.deezer.com/chart/") + ben::to_str(genre_id) + ben::String("?limit=25")), static_cast<int64_t>(4LL));
  BEN_TRACE_LINE(534);
  if (raw.empty()) {
    return catalog__default_tracks();
  }
  BEN_TRACE_LINE(536);
  auto tr_obj = catalog__extract_json_block(raw, ben::String("tracks"), static_cast<int64_t>(123LL), static_cast<int64_t>(125LL));
  BEN_TRACE_LINE(537);
  auto arr = catalog__extract_json_block(tr_obj, ben::String("data"), static_cast<int64_t>(91LL), static_cast<int64_t>(93LL));
  BEN_TRACE_LINE(538);
  ben::Array<Track> out;
  BEN_TRACE_LINE(539);
  { auto __ben_iter = catalog__split_json_array(arr);
  for (const auto& item : __ben_iter) {
    auto t = catalog__deezer_track_from_json(item);
    if ((!t.title.empty())) {
      out.push_back(t);
    }
  } }
  BEN_TRACE_LINE(543);
  if (out.empty()) {
    return catalog__default_tracks();
  }
  BEN_TRACE_LINE(545);
  return out;
}

ben::Array<Album> catalog__fetch_deezer_chart_albums(const ben::String& genre_id) {
  BEN_TRACE_FN("catalog__fetch_deezer_chart_albums", "src/catalog.ben", 547);
  BEN_TRACE_LINE(548);
  auto raw = catalog__curl_get((ben::String("https://api.deezer.com/chart/") + ben::to_str(genre_id) + ben::String("?limit=16")), static_cast<int64_t>(4LL));
  BEN_TRACE_LINE(549);
  if (raw.empty()) {
    return catalog__default_albums();
  }
  BEN_TRACE_LINE(551);
  auto alb_obj = catalog__extract_json_block(raw, ben::String("albums"), static_cast<int64_t>(123LL), static_cast<int64_t>(125LL));
  BEN_TRACE_LINE(552);
  auto arr = catalog__extract_json_block(alb_obj, ben::String("data"), static_cast<int64_t>(91LL), static_cast<int64_t>(93LL));
  BEN_TRACE_LINE(553);
  ben::Array<Album> out;
  BEN_TRACE_LINE(554);
  { auto __ben_iter = catalog__split_json_array(arr);
  for (const auto& item : __ben_iter) {
    auto a = catalog__deezer_album_from_json(item);
    if ((!a.title.empty())) {
      out.push_back(a);
    }
  } }
  BEN_TRACE_LINE(558);
  if (out.empty()) {
    return catalog__default_albums();
  }
  BEN_TRACE_LINE(560);
  return out;
}

ben::Array<Track> catalog__fetch_deezer_search(const ben::String& query) {
  BEN_TRACE_FN("catalog__fetch_deezer_search", "src/catalog.ben", 562);
  BEN_TRACE_LINE(563);
  if (query.trim().empty()) {
    return {};
  }
  BEN_TRACE_LINE(565);
  auto q = catalog__url_encode(query.trim());
  BEN_TRACE_LINE(566);
  auto raw = catalog__curl_get((ben::String("https://api.deezer.com/search/track?q=") + ben::to_str(q) + ben::String("&limit=25")), static_cast<int64_t>(4LL));
  BEN_TRACE_LINE(567);
  if (raw.empty()) {
    ben::Array<Track> out;
    auto lq = query.trim().to_lower();
    { auto __ben_iter = catalog__default_tracks();
    for (const auto& t : __ben_iter) {
      if (((ben::contains_any(t.title.to_lower(), lq) || ben::contains_any(t.artist.to_lower(), lq)) || ben::contains_any(t.album.to_lower(), lq))) {
        out.push_back(t);
      }
    } }
    return out;
  }
  BEN_TRACE_LINE(575);
  auto arr = catalog__extract_json_block(raw, ben::String("data"), static_cast<int64_t>(91LL), static_cast<int64_t>(93LL));
  BEN_TRACE_LINE(576);
  ben::Array<Track> out;
  BEN_TRACE_LINE(577);
  { auto __ben_iter = catalog__split_json_array(arr);
  for (const auto& item : __ben_iter) {
    auto t = catalog__deezer_track_from_json(item);
    if ((!t.title.empty())) {
      out.push_back(t);
    }
  } }
  BEN_TRACE_LINE(581);
  return out;
}

ben::Array<Track> catalog__fetch_deezer_album_tracks(const ben::String& album_id) {
  BEN_TRACE_FN("catalog__fetch_deezer_album_tracks", "src/catalog.ben", 583);
  BEN_TRACE_LINE(584);
  auto raw = catalog__curl_get((ben::String("https://api.deezer.com/album/") + ben::to_str(album_id) + ben::String("/tracks?limit=50")), static_cast<int64_t>(4LL));
  BEN_TRACE_LINE(585);
  if (raw.empty()) {
    return catalog__default_tracks();
  }
  BEN_TRACE_LINE(587);
  auto arr = catalog__extract_json_block(raw, ben::String("data"), static_cast<int64_t>(91LL), static_cast<int64_t>(93LL));
  BEN_TRACE_LINE(588);
  ben::Array<Track> out;
  BEN_TRACE_LINE(589);
  { auto __ben_iter = catalog__split_json_array(arr);
  for (const auto& item : __ben_iter) {
    auto t = catalog__deezer_track_from_json(item);
    if ((!t.title.empty())) {
      out.push_back(t);
    }
  } }
  BEN_TRACE_LINE(593);
  if (out.empty()) {
    return catalog__default_tracks();
  }
  BEN_TRACE_LINE(595);
  return out;
}

ben::Array<Track> catalog__fetch_reddit_station(const ben::String& sub) {
  BEN_TRACE_FN("catalog__fetch_reddit_station", "src/catalog.ben", 597);
  BEN_TRACE_LINE(599);
  auto rpath = (ben::to_str(catalog__data_dir()) + ben::String("/radio/") + ben::to_str(sub.to_lower()) + ben::String(".json"));
  BEN_TRACE_LINE(600);
  if (fs__path_exists(rpath)) {
    auto raw = ben::or_else(fs__read_text(rpath), ben::String(""));
    auto st_obj = catalog__extract_json_block(raw, ben::String("station"), static_cast<int64_t>(123LL), static_cast<int64_t>(125LL));
    auto tarr = catalog__extract_json_block(st_obj, ben::String("tracks"), static_cast<int64_t>(91LL), static_cast<int64_t>(93LL));
    ben::Array<Track> cached;
    { auto __ben_iter = catalog__split_json_array(tarr);
    for (const auto& item : __ben_iter) {
      auto t = catalog__track_from_json(item);
      if ((!t.title.empty())) {
        cached.push_back(t);
      }
    } }
    if ((!cached.empty())) {
      return cached;
    }
  }
  BEN_TRACE_LINE(612);
  auto rss = catalog__curl_get((ben::String("https://www.reddit.com/r/") + ben::to_str(sub) + ben::String("/hot/.rss?limit=25")), static_cast<int64_t>(4LL));
  BEN_TRACE_LINE(613);
  ben::Array<Track> out;
  BEN_TRACE_LINE(614);
  if ((!rss.empty())) {
    auto parts = ben::str_split(rss, ben::String("<entry>"));
    int64_t idx = static_cast<int64_t>(1LL);
    while (((idx < __ben_field_or_len(parts)) && (__ben_field_or_len(out) < static_cast<int64_t>(15LL)))) {
      auto ent = parts[idx];
      auto t0 = ben::str_split(ent, ben::String("<title>"));
      if ((__ben_field_or_len(t0) > static_cast<int64_t>(1LL))) {
        auto t1 = ben::str_split(ben::get_idx<1>(t0), ben::String("</title>"));
        auto raw_title = string__replace(string__replace(ben::get_idx<0>(t1), ben::make_arr_or_tup(ben::String("&amp;"), ben::String("&"))), ben::make_arr_or_tup(ben::String("&#39;"), ben::String("'")));
        auto artist = (ben::String("r/") + ben::to_str(sub));
        auto title = raw_title;
        auto dash = ben::str_split(raw_title, ben::String(" - "));
        if ((__ben_field_or_len(dash) >= static_cast<int64_t>(2LL))) {
          artist = ben::get_idx<0>(dash).trim();
          title = ben::get_idx<1>(dash).trim();
        }
        out.push_back(Track{(ben::String("rd:") + ben::to_str(sub) + ben::String(":") + ben::to_str(idx)), title, artist, ben::String(""), (ben::String("r/") + ben::to_str(sub)), sub, (static_cast<int64_t>(215LL) + ((idx * static_cast<int64_t>(17LL)) % static_cast<int64_t>(140LL))), false, ben::String("youtube"), (ben::String("https://www.reddit.com/r/") + ben::to_str(sub))});
      }
      idx += static_cast<int64_t>(1LL);
    }
  }
  BEN_TRACE_LINE(642);
  if (out.empty()) {
    out = ben::make_arr_or_tup(Track{(ben::String("rd:") + ben::to_str(sub) + ben::String(":1")), (ben::String("Station Pick #1 (") + ben::to_str(sub) + ben::String(")")), (ben::String("r/") + ben::to_str(sub) + ben::String(" Community")), ben::String(""), (ben::String("r/") + ben::to_str(sub)), sub, static_cast<int64_t>(242LL), false, ben::String("youtube"), (ben::String("https://www.reddit.com/r/") + ben::to_str(sub))}, Track{(ben::String("rd:") + ben::to_str(sub) + ben::String(":2")), (ben::String("Hidden Gem (") + ben::to_str(sub) + ben::String(")")), (ben::String("r/") + ben::to_str(sub) + ben::String(" Archive")), ben::String(""), (ben::String("r/") + ben::to_str(sub)), sub, static_cast<int64_t>(298LL), false, ben::String("youtube"), (ben::String("https://www.reddit.com/r/") + ben::to_str(sub))}, Track{(ben::String("rd:") + ben::to_str(sub) + ben::String(":3")), ben::String("Late Night Selection"), (ben::String("r/") + ben::to_str(sub) + ben::String(" Curated")), ben::String(""), (ben::String("r/") + ben::to_str(sub)), sub, static_cast<int64_t>(331LL), false, ben::String("youtube"), (ben::String("https://www.reddit.com/r/") + ben::to_str(sub))});
  }
  BEN_TRACE_LINE(648);
  return out;
}

ben::String catalog__verify_catalog() {
  BEN_TRACE_FN("catalog__verify_catalog", "src/catalog.ben", 650);
  BEN_TRACE_LINE(651);
  if ((__ben_field_or_len(catalog__all_eras()) != static_cast<int64_t>(8LL))) {
    return ben::String("eras len");
  }
  BEN_TRACE_LINE(653);
  if ((__ben_field_or_len(catalog__all_genres()) != static_cast<int64_t>(27LL))) {
    return ben::String("genres len");
  }
  BEN_TRACE_LINE(655);
  if ((__ben_field_or_len(catalog__all_radio_stations()) != static_cast<int64_t>(49LL))) {
    return ben::String("stations len");
  }
  BEN_TRACE_LINE(657);
  if ((__ben_field_or_len(catalog__bandcamp_tags()) != static_cast<int64_t>(12LL))) {
    return ben::String("bandcamp_tags len");
  }
  BEN_TRACE_LINE(659);
  { auto __ben_iter = ben::make_arr_or_tup(ben::String("youtube"), ben::String("bandcamp"), ben::String("soundcloud"), ben::String("mixcloud"), ben::String("archive"));
  for (const auto& svc : __ben_iter) {
    if (catalog__service_sample_tracks(svc, ben::String("electronic")).empty()) {
      return (ben::String("empty service ") + ben::to_str(svc));
    }
  } }
  BEN_TRACE_LINE(662);
  if ((__ben_field_or_len(catalog__default_mixes()) != static_cast<int64_t>(4LL))) {
    return ben::String("default_mixes len");
  }
  BEN_TRACE_LINE(664);
  auto t = ben::get_idx<0>(catalog__default_tracks());
  BEN_TRACE_LINE(665);
  auto t2 = catalog__track_from_json(catalog__track_to_json(t));
  BEN_TRACE_LINE(666);
  if ((((t2.key != t.key) || (t2.title != t.title)) || (t2.duration != t.duration))) {
    return ben::String("track json roundtrip");
  }
  BEN_TRACE_LINE(668);
  auto a = ben::get_idx<0>(catalog__default_albums());
  BEN_TRACE_LINE(669);
  auto a2 = catalog__album_from_json(catalog__album_to_json(a));
  BEN_TRACE_LINE(670);
  if (((a2.id != a.id) || (a2.title != a.title))) {
    return ben::String("album json roundtrip");
  }
  BEN_TRACE_LINE(672);
  return ben::String("ok");
}

