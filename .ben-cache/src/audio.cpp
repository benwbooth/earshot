#include "ben_common.hpp"

double audio__target_lufs() {
  BEN_TRACE_FN("audio__target_lufs", "src/audio.ben", 6);
  BEN_TRACE_LINE(6);
  return (-16.0);
}

double audio__youtube_ceiling() {
  BEN_TRACE_FN("audio__youtube_ceiling", "src/audio.ben", 7);
  BEN_TRACE_LINE(7);
  return (-14.0);
}

double audio__ln10() {
  BEN_TRACE_FN("audio__ln10", "src/audio.ben", 8);
  BEN_TRACE_LINE(8);
  return 2.302585092994046;
}

double audio__two_pi() {
  BEN_TRACE_FN("audio__two_pi", "src/audio.ben", 9);
  BEN_TRACE_LINE(9);
  return 6.283185307179586;
}

double audio__round_tenths(double x) {
  BEN_TRACE_FN("audio__round_tenths", "src/audio.ben", 11);
  BEN_TRACE_LINE(12);
  auto scaled = (x * 10.0);
  BEN_TRACE_LINE(13);
  if ((scaled >= 0.0)) {
    scaled = (scaled + 0.5);
  } else {
    scaled = (scaled - 0.5);
  }
  BEN_TRACE_LINE(17);
  int64_t iv = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(19);
  auto pos = scaled;
  BEN_TRACE_LINE(20);
  if ((pos < 0.0)) {
    pos = (0.0 - pos);
  }
  BEN_TRACE_LINE(22);
  while (((pos >= 1.0) && (iv < static_cast<int64_t>(10000LL)))) {
    pos = (pos - 1.0);
    iv += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(25);
  auto res = 0.0;
  BEN_TRACE_LINE(26);
  int64_t k = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(27);
  while ((k < iv)) {
    res = (res + 0.1);
    k += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(30);
  if ((scaled < 0.0)) {
    return (0.0 - res);
  }
  BEN_TRACE_LINE(32);
  return res;
}

double audio__log10(double x) {
  BEN_TRACE_FN("audio__log10", "src/audio.ben", 34);
  BEN_TRACE_LINE(35);
  if ((x <= 0.0)) {
    return (-100.0);
  }
  BEN_TRACE_LINE(37);
  return (math__ln(x) / audio__ln10());
}

bool audio__is_youtube_id(const ben::String& id) {
  BEN_TRACE_FN("audio__is_youtube_id", "src/audio.ben", 39);
  BEN_TRACE_LINE(40);
  if ((__ben_field_or_len(id) != static_cast<int64_t>(11LL))) {
    return false;
  }
  BEN_TRACE_LINE(42);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(43);
  while ((i < static_cast<int64_t>(11LL))) {
    auto b = ben::str_byte_at(id, i);
    auto is_ok = ((((((b >= static_cast<int64_t>(65LL)) && (b <= static_cast<int64_t>(90LL))) || ((b >= static_cast<int64_t>(97LL)) && (b <= static_cast<int64_t>(122LL)))) || ((b >= static_cast<int64_t>(48LL)) && (b <= static_cast<int64_t>(57LL)))) || (b == static_cast<int64_t>(45LL))) || (b == static_cast<int64_t>(95LL)));
    if ((!is_ok)) {
      return false;
    }
    i += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(49);
  return true;
}

double audio__compute_gain_db(bool youtube, double lufs, bool has_lufs) {
  BEN_TRACE_FN("audio__compute_gain_db", "src/audio.ben", 52);
  BEN_TRACE_LINE(53);
  auto ceil = audio__youtube_ceiling();
  BEN_TRACE_LINE(54);
  auto targ = audio__target_lufs();
  BEN_TRACE_LINE(55);
  auto heard = ceil;
  BEN_TRACE_LINE(56);
  if (has_lufs) {
    if ((youtube && (lufs > ceil))) {
      heard = ben::move(ceil);
    } else {
      heard = lufs;
    }
  }
  BEN_TRACE_LINE(61);
  auto g = (targ - heard);
  BEN_TRACE_LINE(62);
  if ((g < (-24.0))) {
    g = (-24.0);
  } else {
    if ((g > 12.0)) {
      g = 12.0;
    }
  }
  BEN_TRACE_LINE(66);
  return audio__round_tenths(g);
}

double audio__measure_lufs_samples(const ben::Array<double>& samples, int64_t sample_rate) {
  BEN_TRACE_FN("audio__measure_lufs_samples", "src/audio.ben", 69);
  BEN_TRACE_LINE(70);
  if ((samples.empty() || (sample_rate <= static_cast<int64_t>(0LL)))) {
    return (-70.0);
  }
  BEN_TRACE_LINE(72);
  auto win = ((sample_rate * static_cast<int64_t>(4LL)) / static_cast<int64_t>(10LL));
  BEN_TRACE_LINE(73);
  auto hop = (sample_rate / static_cast<int64_t>(10LL));
  BEN_TRACE_LINE(74);
  if ((hop < static_cast<int64_t>(1LL))) {
    hop = static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(76);
  ben::Array<double> block_powers;
  BEN_TRACE_LINE(77);
  if ((__ben_field_or_len(samples) < win)) {
    auto sum_sq = 0.0;
    { auto __ben_iter = samples;
    for (const auto& s : __ben_iter) {
      sum_sq = (sum_sq + (s * s));
    } }
    auto p = (sum_sq / (__ben_field_or_len(samples) * 1.0));
    if ((p > 0.0)) {
      block_powers.push_back(p);
    }
  } else {
    int64_t start = static_cast<int64_t>(0LL);
    while (((start + win) <= __ben_field_or_len(samples))) {
      auto sum_sq = 0.0;
      auto j = start;
      auto limit = (start + win);
      while ((j < limit)) {
        auto s = samples[j];
        sum_sq = (sum_sq + (s * s));
        j += static_cast<int64_t>(1LL);
      }
      auto p = (sum_sq / (win * 1.0));
      if ((p > 0.000000117)) {
        block_powers.push_back(p);
      }
      start += hop;
    }
  }
  BEN_TRACE_LINE(99);
  if (block_powers.empty()) {
    return (-70.0);
  }
  BEN_TRACE_LINE(101);
  auto sum_abs = 0.0;
  BEN_TRACE_LINE(102);
  { auto __ben_iter = block_powers;
  for (const auto& p : __ben_iter) {
    sum_abs = (sum_abs + p);
  } }
  BEN_TRACE_LINE(104);
  auto mean_abs = (sum_abs / (__ben_field_or_len(block_powers) * 1.0));
  BEN_TRACE_LINE(106);
  auto rel_thresh = (mean_abs * 0.1);
  BEN_TRACE_LINE(107);
  auto sum_rel = 0.0;
  BEN_TRACE_LINE(108);
  int64_t rel_cnt = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(109);
  { auto __ben_iter = block_powers;
  for (const auto& p : __ben_iter) {
    if ((p >= rel_thresh)) {
      sum_rel = (sum_rel + p);
      rel_cnt += static_cast<int64_t>(1LL);
    }
  } }
  BEN_TRACE_LINE(113);
  if ((rel_cnt == static_cast<int64_t>(0LL))) {
    return (-70.0);
  }
  BEN_TRACE_LINE(115);
  auto gated_mean = (sum_rel / (rel_cnt * 1.0));
  BEN_TRACE_LINE(116);
  return ((-0.691) + (10.0 * audio__log10(gated_mean)));
}

ben::String audio__level_json(const ben::String& id, bool has_lufs, double lufs) {
  BEN_TRACE_FN("audio__level_json", "src/audio.ben", 118);
  BEN_TRACE_LINE(119);
  auto yt = audio__is_youtube_id(id);
  BEN_TRACE_LINE(120);
  auto gain = audio__compute_gain_db(yt, lufs, has_lufs);
  BEN_TRACE_LINE(121);
  auto raw = audio__compute_gain_db(false, lufs, has_lufs);
  BEN_TRACE_LINE(122);
  auto how = ben::String("guessed");
  BEN_TRACE_LINE(123);
  if (has_lufs) {
    if (yt) {
      how = ben::String("youtube");
    } else {
      how = ben::String("measured");
    }
  }
  BEN_TRACE_LINE(128);
  auto lufs_val = ben::String("null");
  BEN_TRACE_LINE(129);
  if (has_lufs) {
    lufs_val = ben::to_str(audio__round_tenths(lufs));
  }
  BEN_TRACE_LINE(131);
  return json__obj(ben::make_arr_or_tup((ben::String("\"gain\":") + ben::to_str(gain)), (ben::String("\"raw\":") + ben::to_str(raw)), (ben::String("\"lufs\":") + ben::to_str(lufs_val)), json__kv(ben::String("how"), how)));
}

double audio__goertzel_mag(const ben::Array<double>& samples, double freq, int64_t sample_rate) {
  BEN_TRACE_FN("audio__goertzel_mag", "src/audio.ben", 139);
  BEN_TRACE_LINE(140);
  if ((samples.empty() || (sample_rate <= static_cast<int64_t>(0LL)))) {
    return 0.0;
  }
  BEN_TRACE_LINE(142);
  auto n = (__ben_field_or_len(samples) * 1.0);
  BEN_TRACE_LINE(143);
  auto w = ((audio__two_pi() * freq) / (sample_rate * 1.0));
  BEN_TRACE_LINE(144);
  auto coeff = (2.0 * math__cos(w));
  BEN_TRACE_LINE(145);
  auto q0 = 0.0;
  BEN_TRACE_LINE(146);
  auto q1 = 0.0;
  BEN_TRACE_LINE(147);
  auto q2 = 0.0;
  BEN_TRACE_LINE(148);
  { auto __ben_iter = samples;
  for (const auto& s : __ben_iter) {
    q0 = (((coeff * q1) - q2) + s);
    q2 = ben::move(q1);
    q1 = q0;
  } }
  BEN_TRACE_LINE(152);
  auto mag2 = (((q1 * q1) + (q2 * q2)) - ((q1 * q2) * coeff));
  BEN_TRACE_LINE(153);
  if ((mag2 <= 0.0)) {
    return 0.0;
  }
  BEN_TRACE_LINE(155);
  return (math__sqrt_f64(mag2) / n);
}

ben::Array<int64_t> audio__goertzel_6bands(const ben::Array<double>& samples, int64_t sample_rate) {
  BEN_TRACE_FN("audio__goertzel_6bands", "src/audio.ben", 158);
  BEN_TRACE_LINE(159);
  auto centres = ben::make_arr_or_tup(70.0, 180.0, 450.0, 1100.0, 2800.0, 7000.0);
  BEN_TRACE_LINE(160);
  ben::Array<double> mags;
  BEN_TRACE_LINE(161);
  auto peak = 0.0001;
  BEN_TRACE_LINE(162);
  { auto __ben_iter = centres;
  for (const auto& f : __ben_iter) {
    auto m = audio__goertzel_mag(samples, f, sample_rate);
    mags.push_back(m);
    if ((m > peak)) {
      peak = m;
    }
  } }
  BEN_TRACE_LINE(167);
  ben::Array<int64_t> out;
  BEN_TRACE_LINE(168);
  { auto __ben_iter = mags;
  for (const auto& m : __ben_iter) {
    auto norm = ((m / peak) * 255.0);
    int64_t iv = static_cast<int64_t>(0LL);
    auto rem = norm;
    while (((rem >= 1.0) && (iv < static_cast<int64_t>(255LL)))) {
      rem = (rem - 1.0);
      iv += static_cast<int64_t>(1LL);
    }
    out.push_back(iv);
  } }
  BEN_TRACE_LINE(176);
  return out;
}

ben::String audio__format_bands_csv(const ben::Array<int64_t>& bands) {
  BEN_TRACE_FN("audio__format_bands_csv", "src/audio.ben", 178);
  BEN_TRACE_LINE(179);
  ben::Array<ben::String> parts;
  BEN_TRACE_LINE(180);
  { auto __ben_iter = bands;
  for (const auto& b : __ben_iter) {
    parts.push_back(ben::to_str(b));
  } }
  BEN_TRACE_LINE(182);
  return ben::str_join(parts, ben::String(","));
}

ben::String audio__verify_audio() {
  BEN_TRACE_FN("audio__verify_audio", "src/audio.ben", 184);
  BEN_TRACE_LINE(185);
  if ((!audio__is_youtube_id(ben::String("jfKfPfyJRdk")))) {
    return ben::String("is_youtube_id valid failed");
  }
  BEN_TRACE_LINE(187);
  if (audio__is_youtube_id(ben::String("dz:123"))) {
    return ben::String("is_youtube_id invalid accepted");
  }
  BEN_TRACE_LINE(189);
  auto g_yt = audio__compute_gain_db(true, (-8.0), true);
  BEN_TRACE_LINE(190);
  if (((g_yt < (-2.1)) || (g_yt > (-1.9)))) {
    return (ben::String("compute_gain_db yt=") + ben::to_str(g_yt));
  }
  BEN_TRACE_LINE(192);
  auto g_q = audio__compute_gain_db(false, (-20.0), true);
  BEN_TRACE_LINE(193);
  if (((g_q < 3.9) || (g_q > 4.1))) {
    return (ben::String("compute_gain_db quiet=") + ben::to_str(g_q));
  }
  BEN_TRACE_LINE(195);
  auto g_hi = audio__compute_gain_db(false, (-40.0), true);
  BEN_TRACE_LINE(196);
  if (((g_hi > 12.1) || (g_hi < 11.9))) {
    return (ben::String("compute_gain_db clamp=") + ben::to_str(g_hi));
  }
  BEN_TRACE_LINE(198);
  auto lj = audio__level_json(ben::String("jfKfPfyJRdk"), true, (-10.0));
  BEN_TRACE_LINE(199);
  if ((!ben::contains_any(lj, ben::String("\"how\":\"youtube\"")))) {
    return (ben::String("level_json=") + ben::to_str(lj));
  }
  BEN_TRACE_LINE(201);
  auto lufs = audio__measure_lufs_samples(ben::make_arr_or_tup(0.5, (-0.5), 0.5, (-0.5), 0.5, (-0.5), 0.5, (-0.5)), static_cast<int64_t>(44100LL));
  BEN_TRACE_LINE(202);
  if (((lufs <= (-10.0)) || (lufs >= 0.0))) {
    return (ben::String("measure_lufs_samples=") + ben::to_str(lufs));
  }
  BEN_TRACE_LINE(204);
  auto bands = audio__goertzel_6bands(ben::make_arr_or_tup(0.4, 0.8, 0.4, (-0.4), (-0.8), (-0.4), 0.4, 0.8), static_cast<int64_t>(44100LL));
  BEN_TRACE_LINE(205);
  if ((__ben_field_or_len(bands) != static_cast<int64_t>(6LL))) {
    return (ben::String("goertzel_6bands len=") + ben::to_str(__ben_field_or_len(bands)));
  }
  BEN_TRACE_LINE(207);
  auto csv = audio__format_bands_csv(bands);
  BEN_TRACE_LINE(208);
  if ((!ben::contains_any(csv, ben::String(",")))) {
    return (ben::String("format_bands_csv=") + ben::to_str(csv));
  }
  BEN_TRACE_LINE(210);
  return ben::String("ok");
}

