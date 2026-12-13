#include "ben_common.hpp"

EarshotTheme theme__dark_theme() {
  BEN_TRACE_FN("theme__dark_theme", "src/theme.ben", 22);
  BEN_TRACE_LINE(23);
  return EarshotTheme{ui__rgb(static_cast<int64_t>(13LL), static_cast<int64_t>(15LL), static_cast<int64_t>(20LL)), ui__rgb(static_cast<int64_t>(9LL), static_cast<int64_t>(11LL), static_cast<int64_t>(15LL)), ui__rgb(static_cast<int64_t>(21LL), static_cast<int64_t>(24LL), static_cast<int64_t>(33LL)), ui__rgb(static_cast<int64_t>(28LL), static_cast<int64_t>(32LL), static_cast<int64_t>(48LL)), ui__rgb(static_cast<int64_t>(35LL), static_cast<int64_t>(40LL), static_cast<int64_t>(56LL)), ui__rgb(static_cast<int64_t>(38LL), static_cast<int64_t>(43LL), static_cast<int64_t>(58LL)), ui__rgb(static_cast<int64_t>(242LL), static_cast<int64_t>(243LL), static_cast<int64_t>(247LL)), ui__rgb(static_cast<int64_t>(154LL), static_cast<int64_t>(161LL), static_cast<int64_t>(181LL)), ui__rgb(static_cast<int64_t>(99LL), static_cast<int64_t>(106LL), static_cast<int64_t>(128LL)), ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(95LL), static_cast<int64_t>(126LL)), ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(122LL), static_cast<int64_t>(147LL)), ui__rgb(static_cast<int64_t>(122LL), static_cast<int64_t>(92LL), static_cast<int64_t>(255LL)), ui__rgb(static_cast<int64_t>(61LL), static_cast<int64_t>(220LL), static_cast<int64_t>(151LL)), ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(107LL), static_cast<int64_t>(107LL)), ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL)), ui__rgba(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL))};
}

Color theme__scale_color(const Color& c, int64_t num, int64_t den) {
  BEN_TRACE_FN("theme__scale_color", "src/theme.ben", 41);
  BEN_TRACE_LINE(42);
  if ((den <= static_cast<int64_t>(0LL))) {
    return c;
  }
  BEN_TRACE_LINE(44);
  auto r = ((c.r * num) / den);
  BEN_TRACE_LINE(45);
  auto g = ((c.g * num) / den);
  BEN_TRACE_LINE(46);
  auto b = ((c.b * num) / den);
  BEN_TRACE_LINE(47);
  if ((r > static_cast<int64_t>(255LL))) {
    r = static_cast<int64_t>(255LL);
  }
  BEN_TRACE_LINE(49);
  if ((g > static_cast<int64_t>(255LL))) {
    g = static_cast<int64_t>(255LL);
  }
  BEN_TRACE_LINE(51);
  if ((b > static_cast<int64_t>(255LL))) {
    b = static_cast<int64_t>(255LL);
  }
  BEN_TRACE_LINE(53);
  if ((r < static_cast<int64_t>(0LL))) {
    r = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(55);
  if ((g < static_cast<int64_t>(0LL))) {
    g = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(57);
  if ((b < static_cast<int64_t>(0LL))) {
    b = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(59);
  return ui__rgba(r, g, b, c.a);
}

ben::String theme__format_duration(int64_t secs) {
  BEN_TRACE_FN("theme__format_duration", "src/theme.ben", 61);
  BEN_TRACE_LINE(62);
  auto s = secs;
  BEN_TRACE_LINE(63);
  if ((s < static_cast<int64_t>(0LL))) {
    s = static_cast<int64_t>(0LL);
  }
  BEN_TRACE_LINE(65);
  auto h = (s / static_cast<int64_t>(3600LL));
  BEN_TRACE_LINE(66);
  auto m = ((s % static_cast<int64_t>(3600LL)) / static_cast<int64_t>(60LL));
  BEN_TRACE_LINE(67);
  auto rem = (s % static_cast<int64_t>(60LL));
  BEN_TRACE_LINE(68);
  auto ss = ben::to_str(rem);
  BEN_TRACE_LINE(69);
  if ((rem < static_cast<int64_t>(10LL))) {
    ss = (ben::String("0") + ben::to_str(rem));
  }
  BEN_TRACE_LINE(71);
  if ((h > static_cast<int64_t>(0LL))) {
    auto mm = ben::to_str(m);
    if ((m < static_cast<int64_t>(10LL))) {
      mm = (ben::String("0") + ben::to_str(m));
    }
    return (ben::to_str(h) + ben::String(":") + ben::to_str(mm) + ben::String(":") + ben::to_str(ss));
  }
  BEN_TRACE_LINE(76);
  return (ben::to_str(m) + ben::String(":") + ben::to_str(ss));
}

ben::String theme__format_long_duration(int64_t secs) {
  BEN_TRACE_FN("theme__format_long_duration", "src/theme.ben", 78);
  BEN_TRACE_LINE(79);
  auto mins = ((secs + static_cast<int64_t>(30LL)) / static_cast<int64_t>(60LL));
  BEN_TRACE_LINE(80);
  if ((mins < static_cast<int64_t>(60LL))) {
    return (ben::to_str(mins) + ben::String(" min"));
  }
  BEN_TRACE_LINE(82);
  auto h = (mins / static_cast<int64_t>(60LL));
  BEN_TRACE_LINE(83);
  auto m = (mins % static_cast<int64_t>(60LL));
  BEN_TRACE_LINE(84);
  return (ben::to_str(h) + ben::String(" hr ") + ben::to_str(m) + ben::String(" min"));
}

Color theme__swatch_a(int64_t idx) {
  BEN_TRACE_FN("theme__swatch_a", "src/theme.ben", 86);
  BEN_TRACE_LINE(87);
  auto k = (idx % static_cast<int64_t>(7LL));
  BEN_TRACE_LINE(88);
  if ((k == static_cast<int64_t>(0LL))) {
    return ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(95LL), static_cast<int64_t>(126LL));
  } else {
    if ((k == static_cast<int64_t>(1LL))) {
      return ui__rgb(static_cast<int64_t>(122LL), static_cast<int64_t>(92LL), static_cast<int64_t>(255LL));
    } else {
      if ((k == static_cast<int64_t>(2LL))) {
        return ui__rgb(static_cast<int64_t>(61LL), static_cast<int64_t>(184LL), static_cast<int64_t>(255LL));
      } else {
        if ((k == static_cast<int64_t>(3LL))) {
          return ui__rgb(static_cast<int64_t>(61LL), static_cast<int64_t>(220LL), static_cast<int64_t>(151LL));
        } else {
          if ((k == static_cast<int64_t>(4LL))) {
            return ui__rgb(static_cast<int64_t>(245LL), static_cast<int64_t>(197LL), static_cast<int64_t>(66LL));
          } else {
            if ((k == static_cast<int64_t>(5LL))) {
              return ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(138LL), static_cast<int64_t>(61LL));
            }
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(100);
  return ui__rgb(static_cast<int64_t>(211LL), static_cast<int64_t>(108LL), static_cast<int64_t>(255LL));
}

Color theme__swatch_b(int64_t idx) {
  BEN_TRACE_FN("theme__swatch_b", "src/theme.ben", 102);
  BEN_TRACE_LINE(103);
  auto k = (idx % static_cast<int64_t>(6LL));
  BEN_TRACE_LINE(104);
  if ((k == static_cast<int64_t>(0LL))) {
    return ui__rgb(static_cast<int64_t>(122LL), static_cast<int64_t>(92LL), static_cast<int64_t>(255LL));
  } else {
    if ((k == static_cast<int64_t>(1LL))) {
      return ui__rgb(static_cast<int64_t>(61LL), static_cast<int64_t>(220LL), static_cast<int64_t>(151LL));
    } else {
      if ((k == static_cast<int64_t>(2LL))) {
        return ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(95LL), static_cast<int64_t>(126LL));
      } else {
        if ((k == static_cast<int64_t>(3LL))) {
          return ui__rgb(static_cast<int64_t>(61LL), static_cast<int64_t>(184LL), static_cast<int64_t>(255LL));
        } else {
          if ((k == static_cast<int64_t>(4LL))) {
            return ui__rgb(static_cast<int64_t>(255LL), static_cast<int64_t>(138LL), static_cast<int64_t>(61LL));
          }
        }
      }
    }
  }
  BEN_TRACE_LINE(114);
  return ui__rgb(static_cast<int64_t>(122LL), static_cast<int64_t>(92LL), static_cast<int64_t>(255LL));
}

int64_t theme__str_hash(const ben::String& s) {
  BEN_TRACE_FN("theme__str_hash", "src/theme.ben", 116);
  BEN_TRACE_LINE(117);
  int64_t h = static_cast<int64_t>(5381LL);
  BEN_TRACE_LINE(118);
  auto n = __ben_field_or_len(s);
  BEN_TRACE_LINE(119);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(120);
  while ((i < n)) {
    h = (((h * static_cast<int64_t>(33LL)) + ben::str_byte_at(s, i)) % static_cast<int64_t>(1000000007LL));
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(123);
  if ((h < static_cast<int64_t>(0LL))) {
    h = (static_cast<int64_t>(0LL) - h);
  }
  BEN_TRACE_LINE(125);
  return h;
}

ben::String theme__verify_theme() {
  BEN_TRACE_FN("theme__verify_theme", "src/theme.ben", 127);
  BEN_TRACE_LINE(128);
  auto d0 = theme__format_duration(static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(129);
  if ((d0 != ben::String("0:00"))) {
    return (ben::String("format_duration 0=") + ben::to_str(d0));
  }
  BEN_TRACE_LINE(131);
  auto d1 = theme__format_duration(static_cast<int64_t>(82LL));
  BEN_TRACE_LINE(132);
  if ((d1 != ben::String("1:22"))) {
    return (ben::String("format_duration 82=") + ben::to_str(d1));
  }
  BEN_TRACE_LINE(134);
  auto d2 = theme__format_duration(static_cast<int64_t>(3665LL));
  BEN_TRACE_LINE(135);
  if ((d2 != ben::String("1:01:05"))) {
    return (ben::String("format_duration 3665=") + ben::to_str(d2));
  }
  BEN_TRACE_LINE(137);
  auto ld1 = theme__format_long_duration(static_cast<int64_t>(2400LL));
  BEN_TRACE_LINE(138);
  if ((ld1 != ben::String("40 min"))) {
    return (ben::String("format_long_duration 2400=") + ben::to_str(ld1));
  }
  BEN_TRACE_LINE(140);
  auto th = theme__dark_theme();
  BEN_TRACE_LINE(141);
  if (((th.bg.r != static_cast<int64_t>(13LL)) || (th.accent.r != static_cast<int64_t>(255LL)))) {
    return ben::String("dark_theme color mismatch");
  }
  BEN_TRACE_LINE(143);
  if ((theme__str_hash(ben::String("earshot")) <= static_cast<int64_t>(0LL))) {
    return ben::String("str_hash failed");
  }
  BEN_TRACE_LINE(145);
  return ben::String("ok");
}

