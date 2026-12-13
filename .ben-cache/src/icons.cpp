#include "ben_common.hpp"

int64_t icons___r64(int64_t p, int64_t idx) {
  BEN_TRACE_FN("icons___r64", "src/icons.ben", 10);
  BEN_TRACE_LINE(11);
  return ben::ffi_read_i64(p, (idx * static_cast<int64_t>(8LL)));
}

void icons___w64(int64_t p, int64_t idx, int64_t v) {
  BEN_TRACE_FN("icons___w64", "src/icons.ben", 14);
  BEN_TRACE_LINE(15);
  {
    ben::ffi_write_i64(p, (idx * static_cast<int64_t>(8LL)), v);
  }
}

int64_t icons___icon_cache() {
  BEN_TRACE_FN("icons___icon_cache", "src/icons.ben", 19);
  BEN_TRACE_LINE(20);
  int64_t p = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(21);
  {
    p = ben::ffi_global_get(static_cast<int64_t>(20LL));
    if ((p == static_cast<int64_t>(0LL))) {
      p = ben::ffi_alloc((static_cast<int64_t>(128LL) * static_cast<int64_t>(32LL)));
      ben::ffi_memset(p, static_cast<int64_t>(0LL), (static_cast<int64_t>(128LL) * static_cast<int64_t>(32LL)));
      ben::ffi_global_set(static_cast<int64_t>(20LL), p);
    }
  }
  BEN_TRACE_LINE(27);
  return p;
}

ben::String icons___resolve_earshot_svg(const ben::String& name) {
  BEN_TRACE_FN("icons___resolve_earshot_svg", "src/icons.ben", 29);
  BEN_TRACE_LINE(30);
  auto cands = ben::make_arr_or_tup((ben::String("/home/ben/src/earshot-ben/assets/icons/") + ben::to_str(name) + ben::String(".svg")), (ben::String("assets/icons/") + ben::to_str(name) + ben::String(".svg")), (ben::String("/home/ben/src/earshot/qml/icons/") + ben::to_str(name) + ben::String(".svg")));
  BEN_TRACE_LINE(35);
  { auto __ben_iter = cands;
  for (const auto& p : __ben_iter) {
    if (fs__path_exists(p)) {
      return p;
    }
  } }
  BEN_TRACE_LINE(38);
  return ben::String("");
}

bool icons__draw_svg(int64_t c, const ben::String& name, int64_t lx, int64_t ly, int64_t lsize, const Color& col, bool keep_color) {
  BEN_TRACE_FN("icons__draw_svg", "src/icons.ben", 42);
  BEN_TRACE_LINE(43);
  auto slot_c = ui_canvas__canvas_slot(c);
  BEN_TRACE_LINE(44);
  if ((((slot_c == static_cast<int64_t>(0LL)) || name.empty()) || (lsize <= static_cast<int64_t>(0LL)))) {
    return false;
  }
  BEN_TRACE_LINE(46);
  auto sc = icons___r64(slot_c, static_cast<int64_t>(2LL));
  BEN_TRACE_LINE(47);
  auto px = (lsize * sc);
  BEN_TRACE_LINE(48);
  auto key = ui_canvas__str_hash64(name, (px * static_cast<int64_t>(131LL)));
  BEN_TRACE_LINE(49);
  auto idx = (key % static_cast<int64_t>(128LL));
  BEN_TRACE_LINE(50);
  if ((idx < static_cast<int64_t>(0LL))) {
    idx = (static_cast<int64_t>(0LL) - idx);
  }
  BEN_TRACE_LINE(52);
  auto slot = (icons___icon_cache() + (idx * static_cast<int64_t>(32LL)));
  BEN_TRACE_LINE(53);
  int64_t buf = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(54);
  if ((((icons___r64(slot, static_cast<int64_t>(0LL)) == key) && (icons___r64(slot, static_cast<int64_t>(1LL)) == px)) && (icons___r64(slot, static_cast<int64_t>(3LL)) != static_cast<int64_t>(0LL)))) {
    buf = icons___r64(slot, static_cast<int64_t>(3LL));
  } else {
    auto path = icons___resolve_earshot_svg(name);
    if (path.empty()) {
      return false;
    }
    auto svg = ui_canvas__load_svg();
    buf = SvgLoader__rasterize_file(svg, path, px);
    if ((buf == static_cast<int64_t>(0LL))) {
      return false;
    }
    auto old_b = icons___r64(slot, static_cast<int64_t>(3LL));
    if ((old_b != static_cast<int64_t>(0LL))) {
      {
        ben::ffi_free(old_b);
      }
    }
    icons___w64(slot, static_cast<int64_t>(0LL), key);
    icons___w64(slot, static_cast<int64_t>(1LL), px);
    icons___w64(slot, static_cast<int64_t>(2LL), static_cast<int64_t>(1LL));
    icons___w64(slot, static_cast<int64_t>(3LL), buf);
  }
  BEN_TRACE_LINE(73);
  vulkan__batch_flush(c);
  BEN_TRACE_LINE(74);
  auto dx0 = (lx * sc);
  BEN_TRACE_LINE(75);
  auto dy0 = (ly * sc);
  BEN_TRACE_LINE(76);
  auto ua = col.a;
  BEN_TRACE_LINE(77);
  if (((ua <= static_cast<int64_t>(0LL)) || (ua > static_cast<int64_t>(255LL)))) {
    ua = static_cast<int64_t>(255LL);
  }
  BEN_TRACE_LINE(79);
  {
    int64_t y = static_cast<int64_t>(0LL);
    while ((y < px)) {
      int64_t x = static_cast<int64_t>(0LL);
      while ((x < px)) {
        auto sp = ben::ffi_read_u32(buf, (((y * px) + x) * static_cast<int64_t>(4LL)));
        auto sa = ((sp / static_cast<int64_t>(16777216LL)) % static_cast<int64_t>(256LL));
        if ((sa > static_cast<int64_t>(0LL))) {
          auto eff_a = ((sa * ua) / static_cast<int64_t>(255LL));
          if ((eff_a > static_cast<int64_t>(0LL))) {
            auto sr = col.r;
            auto sg = col.g;
            auto sb = col.b;
            if (keep_color) {
              sr = ((sp / static_cast<int64_t>(65536LL)) % static_cast<int64_t>(256LL));
              sg = ((sp / static_cast<int64_t>(256LL)) % static_cast<int64_t>(256LL));
              sb = (sp % static_cast<int64_t>(256LL));
              if ((sa < static_cast<int64_t>(255LL))) {
                sr = ((sr * static_cast<int64_t>(255LL)) / sa);
                sg = ((sg * static_cast<int64_t>(255LL)) / sa);
                sb = ((sb * static_cast<int64_t>(255LL)) / sa);
                if ((sr > static_cast<int64_t>(255LL))) {
                  sr = static_cast<int64_t>(255LL);
                }
                if ((sg > static_cast<int64_t>(255LL))) {
                  sg = static_cast<int64_t>(255LL);
                }
                if ((sb > static_cast<int64_t>(255LL))) {
                  sb = static_cast<int64_t>(255LL);
                }
              }
            }
            ui_canvas__blend_pixel(slot_c, (dx0 + x), (dy0 + y), sr, sg, sb, eff_a);
          }
        }
        x += static_cast<int64_t>(1LL);
      }
      y += static_cast<int64_t>(1LL);
    }
  }
  BEN_TRACE_LINE(109);
  return true;
}

void icons__draw_h_gradient_rect(int64_t c, int64_t lx, int64_t ly, int64_t lw, int64_t lh, int64_t lrad, const Color& c0, const Color& c1) {
  BEN_TRACE_FN("icons__draw_h_gradient_rect", "src/icons.ben", 112);
  BEN_TRACE_LINE(113);
  if (((lw <= static_cast<int64_t>(0LL)) || (lh <= static_cast<int64_t>(0LL)))) {
    return;
  }
  BEN_TRACE_LINE(115);
  vulkan__batch_flush(c);
  BEN_TRACE_LINE(116);
  auto sc = ui_canvas__canvas_scale(c);
  BEN_TRACE_LINE(117);
  auto rx = (lx * sc);
  BEN_TRACE_LINE(118);
  auto ry = (ly * sc);
  BEN_TRACE_LINE(119);
  auto rw = (lw * sc);
  BEN_TRACE_LINE(120);
  auto rh = (lh * sc);
  BEN_TRACE_LINE(121);
  auto rad = (lrad * sc);
  BEN_TRACE_LINE(122);
  if ((rad > (rw / static_cast<int64_t>(2LL)))) {
    rad = (rw / static_cast<int64_t>(2LL));
  }
  BEN_TRACE_LINE(124);
  if ((rad > (rh / static_cast<int64_t>(2LL)))) {
    rad = (rh / static_cast<int64_t>(2LL));
  }
  BEN_TRACE_LINE(126);
  if ((rad < static_cast<int64_t>(0LL))) {
    rad = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(128);
  auto cx0 = ui_canvas__canvas_clip_x0(c);
  BEN_TRACE_LINE(129);
  auto cy0 = ui_canvas__canvas_clip_y0(c);
  BEN_TRACE_LINE(130);
  auto cx1 = ui_canvas__canvas_clip_x1(c);
  BEN_TRACE_LINE(131);
  auto cy1 = ui_canvas__canvas_clip_y1(c);
  BEN_TRACE_LINE(132);
  auto x0 = rx;
  BEN_TRACE_LINE(133);
  auto y0 = ry;
  BEN_TRACE_LINE(134);
  auto x1 = (rx + rw);
  BEN_TRACE_LINE(135);
  auto y1 = (ry + rh);
  BEN_TRACE_LINE(136);
  if ((x0 < cx0)) {
    x0 = ben::move(cx0);
  }
  BEN_TRACE_LINE(138);
  if ((y0 < cy0)) {
    y0 = ben::move(cy0);
  }
  BEN_TRACE_LINE(140);
  if ((x1 > cx1)) {
    x1 = ben::move(cx1);
  }
  BEN_TRACE_LINE(142);
  if ((y1 > cy1)) {
    y1 = ben::move(cy1);
  }
  BEN_TRACE_LINE(144);
  if (((x0 >= x1) || (y0 >= y1))) {
    return;
  }
  BEN_TRACE_LINE(146);
  auto slot_c = ui_canvas__canvas_slot(c);
  BEN_TRACE_LINE(147);
  auto px = icons___r64(slot_c, static_cast<int64_t>(9LL));
  BEN_TRACE_LINE(148);
  auto pw = icons___r64(slot_c, static_cast<int64_t>(3LL));
  BEN_TRACE_LINE(149);
  auto y = ben::move(y0);
  BEN_TRACE_LINE(150);
  while ((y < y1)) {
    auto x = x0;
    while ((x < x1)) {
      int64_t cov = static_cast<int64_t>(255LL);
      if ((rad > static_cast<int64_t>(0LL))) {
        int64_t dx = static_cast<int64_t>(0LL);
        int64_t dy = static_cast<int64_t>(0LL);
        if ((x < (rx + rad))) {
          dx = ((rx + rad) - x);
        } else {
          if ((x >= ((rx + rw) - rad))) {
            dx = ((x - ((rx + rw) - rad)) + static_cast<int64_t>(1LL));
          }
        }
        if ((y < (ry + rad))) {
          dy = ((ry + rad) - y);
        } else {
          if ((y >= ((ry + rh) - rad))) {
            dy = ((y - ((ry + rh) - rad)) + static_cast<int64_t>(1LL));
          }
        }
        if (((dx > static_cast<int64_t>(0LL)) && (dy > static_cast<int64_t>(0LL)))) {
          auto d2 = ((dx * dx) + (dy * dy));
          auto r2 = (rad * rad);
          auto ro = ((rad + static_cast<int64_t>(1LL)) * (rad + static_cast<int64_t>(1LL)));
          if ((d2 >= ro)) {
            cov = static_cast<int64_t>(0LL);
          } else {
            if ((d2 > r2)) {
              cov = (((ro - d2) * static_cast<int64_t>(255LL)) / (ro - r2));
            }
          }
        }
      }
      if ((cov > static_cast<int64_t>(0LL))) {
        auto t = (x - rx);
        auto rr = (c0.r + (((c1.r - c0.r) * t) / rw));
        auto gg = (c0.g + (((c1.g - c0.g) * t) / rw));
        auto bb = (c0.b + (((c1.b - c0.b) * t) / rw));
        if ((cov >= static_cast<int64_t>(255LL))) {
          {
            ben::ffi_write_i32(px, (((y * pw) + x) * static_cast<int64_t>(4LL)), ui_canvas__pack_argb(rr, gg, bb, static_cast<int64_t>(255LL)));
          }
        } else {
          ui_canvas__blend_pixel(slot_c, x, y, rr, gg, bb, cov);
        }
      }
      x += static_cast<int64_t>(1LL);
    }
    y += static_cast<int64_t>(1LL);
  }
}

void icons__draw_v_wash(int64_t c, int64_t lx, int64_t ly, int64_t lw, int64_t lh, const Color& col, int64_t max_alpha) {
  BEN_TRACE_FN("icons__draw_v_wash", "src/icons.ben", 187);
  BEN_TRACE_LINE(188);
  if ((((lw <= static_cast<int64_t>(0LL)) || (lh <= static_cast<int64_t>(0LL))) || (max_alpha <= static_cast<int64_t>(0LL)))) {
    return;
  }
  BEN_TRACE_LINE(190);
  vulkan__batch_flush(c);
  BEN_TRACE_LINE(191);
  auto sc = ui_canvas__canvas_scale(c);
  BEN_TRACE_LINE(192);
  auto rx = (lx * sc);
  BEN_TRACE_LINE(193);
  auto ry = (ly * sc);
  BEN_TRACE_LINE(194);
  auto rw = (lw * sc);
  BEN_TRACE_LINE(195);
  auto rh = (lh * sc);
  BEN_TRACE_LINE(196);
  auto cx0 = ui_canvas__canvas_clip_x0(c);
  BEN_TRACE_LINE(197);
  auto cy0 = ui_canvas__canvas_clip_y0(c);
  BEN_TRACE_LINE(198);
  auto cx1 = ui_canvas__canvas_clip_x1(c);
  BEN_TRACE_LINE(199);
  auto cy1 = ui_canvas__canvas_clip_y1(c);
  BEN_TRACE_LINE(200);
  auto x0 = rx;
  BEN_TRACE_LINE(201);
  auto y0 = ry;
  BEN_TRACE_LINE(202);
  auto x1 = (rx + rw);
  BEN_TRACE_LINE(203);
  auto y1 = (ry + rh);
  BEN_TRACE_LINE(204);
  if ((x0 < cx0)) {
    x0 = ben::move(cx0);
  }
  BEN_TRACE_LINE(206);
  if ((y0 < cy0)) {
    y0 = ben::move(cy0);
  }
  BEN_TRACE_LINE(208);
  if ((x1 > cx1)) {
    x1 = ben::move(cx1);
  }
  BEN_TRACE_LINE(210);
  if ((y1 > cy1)) {
    y1 = ben::move(cy1);
  }
  BEN_TRACE_LINE(212);
  if (((x0 >= x1) || (y0 >= y1))) {
    return;
  }
  BEN_TRACE_LINE(214);
  auto slot_c = ui_canvas__canvas_slot(c);
  BEN_TRACE_LINE(215);
  if ((slot_c == static_cast<int64_t>(0LL))) {
    return;
  }
  BEN_TRACE_LINE(217);
  auto y = ben::move(y0);
  BEN_TRACE_LINE(218);
  while ((y < y1)) {
    auto dist = (y - ry);
    auto a = ((max_alpha * (rh - dist)) / rh);
    if ((a > static_cast<int64_t>(0LL))) {
      auto x = x0;
      while ((x < x1)) {
        ui_canvas__blend_pixel(slot_c, x, y, col.r, col.g, col.b, a);
        x += static_cast<int64_t>(1LL);
      }
    }
    y += static_cast<int64_t>(1LL);
  }
}

void icons__draw_cover(int64_t c, int64_t lx, int64_t ly, int64_t lw, int64_t lh, int64_t rad, const ben::String& seed, const ben::String& icon_name) {
  BEN_TRACE_FN("icons__draw_cover", "src/icons.ben", 229);
  BEN_TRACE_LINE(230);
  if (((lw <= static_cast<int64_t>(0LL)) || (lh <= static_cast<int64_t>(0LL)))) {
    return;
  }
  BEN_TRACE_LINE(232);
  auto h = theme__str_hash(seed);
  BEN_TRACE_LINE(233);
  auto c_top = theme__scale_color(theme__swatch_b(h), static_cast<int64_t>(62LL), static_cast<int64_t>(100LL));
  BEN_TRACE_LINE(234);
  auto c_bot = theme__scale_color(theme__swatch_b((h + static_cast<int64_t>(2LL))), static_cast<int64_t>(42LL), static_cast<int64_t>(100LL));
  BEN_TRACE_LINE(235);
  vulkan__batch_flush(c);
  BEN_TRACE_LINE(236);
  auto sc = ui_canvas__canvas_scale(c);
  BEN_TRACE_LINE(237);
  auto rx = (lx * sc);
  BEN_TRACE_LINE(238);
  auto ry = (ly * sc);
  BEN_TRACE_LINE(239);
  auto rw = (lw * sc);
  BEN_TRACE_LINE(240);
  auto rh = (lh * sc);
  BEN_TRACE_LINE(241);
  auto pr = (rad * sc);
  BEN_TRACE_LINE(242);
  if ((pr > (rw / static_cast<int64_t>(2LL)))) {
    pr = (rw / static_cast<int64_t>(2LL));
  }
  BEN_TRACE_LINE(244);
  if ((pr > (rh / static_cast<int64_t>(2LL)))) {
    pr = (rh / static_cast<int64_t>(2LL));
  }
  BEN_TRACE_LINE(246);
  auto cx0 = ui_canvas__canvas_clip_x0(c);
  BEN_TRACE_LINE(247);
  auto cy0 = ui_canvas__canvas_clip_y0(c);
  BEN_TRACE_LINE(248);
  auto cx1 = ui_canvas__canvas_clip_x1(c);
  BEN_TRACE_LINE(249);
  auto cy1 = ui_canvas__canvas_clip_y1(c);
  BEN_TRACE_LINE(250);
  auto x0 = rx;
  BEN_TRACE_LINE(251);
  auto y0 = ry;
  BEN_TRACE_LINE(252);
  auto x1 = (rx + rw);
  BEN_TRACE_LINE(253);
  auto y1 = (ry + rh);
  BEN_TRACE_LINE(254);
  if ((x0 < cx0)) {
    x0 = ben::move(cx0);
  }
  BEN_TRACE_LINE(256);
  if ((y0 < cy0)) {
    y0 = ben::move(cy0);
  }
  BEN_TRACE_LINE(258);
  if ((x1 > cx1)) {
    x1 = ben::move(cx1);
  }
  BEN_TRACE_LINE(260);
  if ((y1 > cy1)) {
    y1 = ben::move(cy1);
  }
  BEN_TRACE_LINE(262);
  auto slot_c = ui_canvas__canvas_slot(c);
  BEN_TRACE_LINE(263);
  auto px = icons___r64(slot_c, static_cast<int64_t>(9LL));
  BEN_TRACE_LINE(264);
  auto pw = icons___r64(slot_c, static_cast<int64_t>(3LL));
  BEN_TRACE_LINE(265);
  auto y = ben::move(y0);
  BEN_TRACE_LINE(266);
  while ((y < y1)) {
    auto ty = (y - ry);
    auto rr = (c_top.r + (((c_bot.r - c_top.r) * ty) / rh));
    auto gg = (c_top.g + (((c_bot.g - c_top.g) * ty) / rh));
    auto bb = (c_top.b + (((c_bot.b - c_top.b) * ty) / rh));
    auto packed = ui_canvas__pack_argb(rr, gg, bb, static_cast<int64_t>(255LL));
    auto x = x0;
    while ((x < x1)) {
      int64_t cov = static_cast<int64_t>(255LL);
      if ((pr > static_cast<int64_t>(0LL))) {
        int64_t dx = static_cast<int64_t>(0LL);
        int64_t dy = static_cast<int64_t>(0LL);
        if ((x < (rx + pr))) {
          dx = ((rx + pr) - x);
        } else {
          if ((x >= ((rx + rw) - pr))) {
            dx = ((x - ((rx + rw) - pr)) + static_cast<int64_t>(1LL));
          }
        }
        if ((y < (ry + pr))) {
          dy = ((ry + pr) - y);
        } else {
          if ((y >= ((ry + rh) - pr))) {
            dy = ((y - ((ry + rh) - pr)) + static_cast<int64_t>(1LL));
          }
        }
        if (((dx > static_cast<int64_t>(0LL)) && (dy > static_cast<int64_t>(0LL)))) {
          auto d2 = ((dx * dx) + (dy * dy));
          auto r2 = (pr * pr);
          auto ro = ((pr + static_cast<int64_t>(1LL)) * (pr + static_cast<int64_t>(1LL)));
          if ((d2 >= ro)) {
            cov = static_cast<int64_t>(0LL);
          } else {
            if ((d2 > r2)) {
              cov = (((ro - d2) * static_cast<int64_t>(255LL)) / (ro - r2));
            }
          }
        }
      }
      if ((cov >= static_cast<int64_t>(255LL))) {
        {
          ben::ffi_write_i32(px, (((y * pw) + x) * static_cast<int64_t>(4LL)), packed);
        }
      } else {
        if ((cov > static_cast<int64_t>(0LL))) {
          ui_canvas__blend_pixel(slot_c, x, y, rr, gg, bb, cov);
        }
      }
      x += static_cast<int64_t>(1LL);
    }
    y += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(302);
  if (((lw >= static_cast<int64_t>(28LL)) && (lh >= static_cast<int64_t>(28LL)))) {
    auto isz = ((lw * static_cast<int64_t>(34LL)) / static_cast<int64_t>(100LL));
    if ((lh < lw)) {
      isz = ((lh * static_cast<int64_t>(34LL)) / static_cast<int64_t>(100LL));
    }
    if ((isz < static_cast<int64_t>(14LL))) {
      isz = static_cast<int64_t>(14LL);
    }
    if ((isz > static_cast<int64_t>(32LL))) {
      isz = static_cast<int64_t>(32LL);
    }
    (void)(icons__draw_svg(c, icon_name, (lx + ((lw - isz) / static_cast<int64_t>(2LL))), (ly + ((lh - isz) / static_cast<int64_t>(2LL))), isz, ui__rgba(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(160LL)), false));
  }
}

void icons__draw_tilted_badge(int64_t c, int64_t lx, int64_t ly, int64_t lw, int64_t lh, int64_t rad, const ben::String& seed, int64_t cx0, int64_t cy0, int64_t cw, int64_t ch) {
  BEN_TRACE_FN("icons__draw_tilted_badge", "src/icons.ben", 314);
  BEN_TRACE_LINE(315);
  if (((lw < static_cast<int64_t>(120LL)) || (lh < static_cast<int64_t>(64LL)))) {
    return;
  }
  BEN_TRACE_LINE(317);
  auto sz = ((lh * static_cast<int64_t>(76LL)) / static_cast<int64_t>(100LL));
  BEN_TRACE_LINE(318);
  auto bx = (((lx + lw) - sz) + static_cast<int64_t>(10LL));
  BEN_TRACE_LINE(319);
  auto by = (((ly + lh) - sz) + static_cast<int64_t>(12LL));
  BEN_TRACE_LINE(320);
  auto h = theme__str_hash(seed);
  BEN_TRACE_LINE(321);
  auto c1 = theme__scale_color(theme__swatch_a(h), static_cast<int64_t>(78LL), static_cast<int64_t>(100LL));
  BEN_TRACE_LINE(322);
  auto c2 = theme__scale_color(theme__swatch_b((h + static_cast<int64_t>(2LL))), static_cast<int64_t>(58LL), static_cast<int64_t>(100LL));
  BEN_TRACE_LINE(323);
  auto ix0 = lx;
  BEN_TRACE_LINE(324);
  auto iy0 = ly;
  BEN_TRACE_LINE(325);
  auto ix1 = (lx + lw);
  BEN_TRACE_LINE(326);
  auto iy1 = (ly + lh);
  BEN_TRACE_LINE(327);
  if (((cw > static_cast<int64_t>(0LL)) && (ch > static_cast<int64_t>(0LL)))) {
    if ((cx0 > ix0)) {
      ix0 = cx0;
    }
    if ((cy0 > iy0)) {
      iy0 = cy0;
    }
    if (((cx0 + cw) < ix1)) {
      ix1 = (cx0 + cw);
    }
    if (((cy0 + ch) < iy1)) {
      iy1 = (cy0 + ch);
    }
  }
  BEN_TRACE_LINE(336);
  if (((ix1 <= ix0) || (iy1 <= iy0))) {
    return;
  }
  BEN_TRACE_LINE(338);
  ui__ui_clip_set(c, ix0, iy0, (ix1 - ix0), (iy1 - iy0));
  BEN_TRACE_LINE(339);
  ui__ui_fill_shadow(c, (bx - static_cast<int64_t>(2LL)), (by - static_cast<int64_t>(2LL)), sz, sz, static_cast<int64_t>(8LL), static_cast<int64_t>(5LL), static_cast<int64_t>(60LL));
  BEN_TRACE_LINE(340);
  icons__draw_h_gradient_rect(c, bx, by, sz, sz, static_cast<int64_t>(8LL), c1, c2);
  BEN_TRACE_LINE(341);
  ui__ui_stroke_rect(c, bx, by, sz, sz, static_cast<int64_t>(8LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(32LL));
  BEN_TRACE_LINE(342);
  (void)(icons__draw_svg(c, ben::String("music"), ((bx + (sz / static_cast<int64_t>(2LL))) - static_cast<int64_t>(12LL)), ((by + (sz / static_cast<int64_t>(2LL))) - static_cast<int64_t>(12LL)), static_cast<int64_t>(20LL), ui__rgba(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(185LL)), false));
  BEN_TRACE_LINE(343);
  if (((cw > static_cast<int64_t>(0LL)) && (ch > static_cast<int64_t>(0LL)))) {
    ui__ui_clip_set(c, cx0, cy0, cw, ch);
  } else {
    ui__ui_clip_clear(c);
  }
}

void icons__draw_waveform(int64_t c, int64_t lx, int64_t ly, int64_t lw, int64_t lh, bool playing, int64_t tick, const EarshotTheme& th) {
  BEN_TRACE_FN("icons__draw_waveform", "src/icons.ben", 349);
  BEN_TRACE_LINE(350);
  auto bar_w = static_cast<int64_t>(5LL);
  BEN_TRACE_LINE(351);
  auto gap = static_cast<int64_t>(3LL);
  BEN_TRACE_LINE(352);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(353);
  while ((i < static_cast<int64_t>(6LL))) {
    auto bx = (lx + (i * (bar_w + gap)));
    int64_t pct = static_cast<int64_t>(16LL);
    if (playing) {
      auto phase = (((tick * static_cast<int64_t>(3LL)) + (i * static_cast<int64_t>(19LL))) % static_cast<int64_t>(100LL));
      auto tri = phase;
      if ((tri > static_cast<int64_t>(50LL))) {
        tri = (static_cast<int64_t>(100LL) - tri);
      }
      pct = (static_cast<int64_t>(24LL) + ((tri * static_cast<int64_t>(72LL)) / static_cast<int64_t>(50LL)));
    } else {
      pct = (static_cast<int64_t>(18LL) + ((i * static_cast<int64_t>(11LL)) % static_cast<int64_t>(24LL)));
    }
    auto bh = ((lh * pct) / static_cast<int64_t>(100LL));
    if ((bh < static_cast<int64_t>(6LL))) {
      bh = static_cast<int64_t>(6LL);
    }
    auto by = (ly + ((lh - bh) / static_cast<int64_t>(2LL)));
    auto col = th.accent;
    if ((i >= static_cast<int64_t>(3LL))) {
      col = th.accent2;
    }
    ui__ui_fill_rect(c, bx, by, bar_w, bh, static_cast<int64_t>(2LL), col.r, col.g, col.b, static_cast<int64_t>(220LL));
    i += static_cast<int64_t>(1LL);
  }
}

void icons__draw_slider(int64_t c, int64_t lx, int64_t ly, int64_t lw, int64_t lh, int64_t pct, bool hovered, const EarshotTheme& th) {
  BEN_TRACE_FN("icons__draw_slider", "src/icons.ben", 375);
  BEN_TRACE_LINE(376);
  if ((lw <= static_cast<int64_t>(10LL))) {
    return;
  }
  BEN_TRACE_LINE(378);
  auto p = pct;
  BEN_TRACE_LINE(379);
  if ((p < static_cast<int64_t>(0LL))) {
    p = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(381);
  if ((p > static_cast<int64_t>(100LL))) {
    p = static_cast<int64_t>(100LL);
  }
  BEN_TRACE_LINE(383);
  auto track_h = static_cast<int64_t>(4LL);
  BEN_TRACE_LINE(384);
  auto ty = (ly + ((lh - track_h) / static_cast<int64_t>(2LL)));
  BEN_TRACE_LINE(385);
  ui__ui_fill_rect(c, lx, ty, lw, track_h, static_cast<int64_t>(2LL), th.surface_hover.r, th.surface_hover.g, th.surface_hover.b, static_cast<int64_t>(255LL));
  BEN_TRACE_LINE(386);
  auto fw = ((lw * p) / static_cast<int64_t>(100LL));
  BEN_TRACE_LINE(387);
  if ((fw > static_cast<int64_t>(0LL))) {
    auto fill_c = th.white;
    if (hovered) {
      fill_c = th.accent;
    }
    ui__ui_fill_rect(c, lx, ty, fw, track_h, static_cast<int64_t>(2LL), fill_c.r, fill_c.g, fill_c.b, static_cast<int64_t>(255LL));
  }
  BEN_TRACE_LINE(392);
  auto thumb_r = static_cast<int64_t>(6LL);
  BEN_TRACE_LINE(393);
  auto tx = ((lx + fw) - thumb_r);
  BEN_TRACE_LINE(394);
  auto tcy = ((ly + (lh / static_cast<int64_t>(2LL))) - thumb_r);
  BEN_TRACE_LINE(395);
  ui__ui_fill_rect(c, tx, tcy, (thumb_r * static_cast<int64_t>(2LL)), (thumb_r * static_cast<int64_t>(2LL)), thumb_r, static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL));
}

