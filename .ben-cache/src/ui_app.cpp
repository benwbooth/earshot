#include "ben_common.hpp"

bool ui_app___has_key(const ben::Array<ben::String>& keys, const ben::String& k) {
  BEN_TRACE_FN("ui_app___has_key", "src/ui_app.ben", 69);
  BEN_TRACE_LINE(70);
  { auto __ben_iter = keys;
  for (const auto& x : __ben_iter) {
    if ((x == k)) {
      return true;
    }
  } }
  BEN_TRACE_LINE(73);
  return false;
}

bool ui_app___is_album_saved(const ben::Array<Album>& saved, const ben::String& aid) {
  BEN_TRACE_FN("ui_app___is_album_saved", "src/ui_app.ben", 75);
  BEN_TRACE_LINE(76);
  { auto __ben_iter = saved;
  for (const auto& a : __ben_iter) {
    if ((a.id == aid)) {
      return true;
    }
  } }
  BEN_TRACE_LINE(79);
  return false;
}

ben::String ui_app___remaining_queue(const AppState& st) {
  BEN_TRACE_FN("ui_app___remaining_queue", "src/ui_app.ben", 81);
  BEN_TRACE_LINE(82);
  auto rem = ((__ben_field_or_len(st.queue) - st.queue_idx) - static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(83);
  if ((rem > static_cast<int64_t>(0LL))) {
    return ben::to_str(rem);
  }
  BEN_TRACE_LINE(85);
  return ben::String("");
}

El ui_app___icon_btn(const ben::String& icon_name, const ben::String& action, int64_t sz, const Color& bg) {
  BEN_TRACE_FN("ui_app___icon_btn", "src/ui_app.ben", 87);
  BEN_TRACE_LINE(88);
  return ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), sz, sz, static_cast<int64_t>(0LL), (sz / static_cast<int64_t>(2LL)), true, bg, (ben::String("ico:") + ben::to_str(icon_name) + ben::String(":") + ben::to_str(action)), {});
}

El ui_app___nav_item(const ben::String& label, const ben::String& icon_name, const ben::String& action, bool selected, const ben::String& detail, const EarshotTheme& th) {
  BEN_TRACE_FN("ui_app___nav_item", "src/ui_app.ben", 90);
  BEN_TRACE_LINE(91);
  auto bg = th.transparent;
  BEN_TRACE_LINE(92);
  auto fg = th.text_muted;
  BEN_TRACE_LINE(93);
  if (selected) {
    bg = th.surface_raised;
    fg = th.text;
  }
  BEN_TRACE_LINE(96);
  ben::Array<El> kids = ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), {}), ui__Label(label, static_cast<int64_t>(14LL), selected, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), fg, ben::String("")));
  BEN_TRACE_LINE(100);
  if ((!detail.empty())) {
    kids.push_back(ui__Label(detail, static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), th.text_faint, ben::String("")));
  }
  BEN_TRACE_LINE(102);
  return ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(8LL), static_cast<int64_t>(38LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), true, bg, action, kids);
}

El ui_app___pill_btn(const ben::String& label, const ben::String& action, bool primary, const EarshotTheme& th) {
  BEN_TRACE_FN("ui_app___pill_btn", "src/ui_app.ben", 104);
  BEN_TRACE_LINE(105);
  auto bg = th.surface_raised;
  BEN_TRACE_LINE(106);
  auto fg = th.text;
  BEN_TRACE_LINE(107);
  if (primary) {
    bg = th.accent;
    fg = th.white;
  }
  BEN_TRACE_LINE(110);
  return ui__Button(label, static_cast<int64_t>(0LL), static_cast<int64_t>(32LL), static_cast<int64_t>(16LL), static_cast<int64_t>(16LL), static_cast<int64_t>(13LL), true, primary, true, true, bg, true, fg, action);
}

El ui_app___track_row(int64_t idx, const Track& t, bool is_cur, bool liked, const EarshotTheme& th) {
  BEN_TRACE_FN("ui_app___track_row", "src/ui_app.ben", 112);
  BEN_TRACE_LINE(113);
  auto row_bg = th.transparent;
  BEN_TRACE_LINE(114);
  auto title_fg = th.text;
  BEN_TRACE_LINE(115);
  if (is_cur) {
    row_bg = th.surface_raised;
    title_fg = th.accent;
  }
  BEN_TRACE_LINE(118);
  auto dur = theme__format_duration(t.duration);
  BEN_TRACE_LINE(119);
  auto heart_ico = ben::String("heart");
  BEN_TRACE_LINE(120);
  if (liked) {
    heart_ico = ben::String("heart-filled");
  }
  BEN_TRACE_LINE(122);
  return ui__Row(static_cast<int64_t>(12LL), static_cast<int64_t>(8LL), static_cast<int64_t>(54LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), true, row_bg, (ben::String("play:idx:") + ben::to_str(idx)), ben::make_arr_or_tup(ui__Label(ben::to_str((idx + static_cast<int64_t>(1LL))), static_cast<int64_t>(12LL), false, true, static_cast<int64_t>(26LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), th.text_faint, ben::String("")), ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(38LL), static_cast<int64_t>(38LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), true, th.surface_raised, (ben::String("trcover:") + ben::to_str(idx) + ben::String(":") + ben::to_str(t.key)), {}), ui__Column(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(t.title, static_cast<int64_t>(14LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), title_fg, ben::String("")), ui__Label(t.artist, static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")))), ui__Label(t.album, static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(180LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_faint, ben::String("")), ui_app___icon_btn(heart_ico, (ben::String("like:track:") + ben::to_str(idx)), static_cast<int64_t>(28LL), th.transparent), ui__Label(dur, static_cast<int64_t>(12LL), false, true, static_cast<int64_t>(48LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), th.text_muted, ben::String("")), ui_app___icon_btn(ben::String("plus"), (ben::String("addpl:track:") + ben::to_str(idx)), static_cast<int64_t>(28LL), th.transparent)));
}

El ui_app___album_card(const Album& a, int64_t idx, const EarshotTheme& th) {
  BEN_TRACE_FN("ui_app___album_card", "src/ui_app.ben", 135);
  BEN_TRACE_LINE(136);
  auto sub = a.artist;
  BEN_TRACE_LINE(137);
  if ((!a.year.empty())) {
    sub = (ben::to_str(a.year) + ben::String(" · ") + ben::to_str(a.artist));
  }
  BEN_TRACE_LINE(139);
  return ui__Card(static_cast<int64_t>(12LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(12LL), th.surface, th.border, (ben::String("open:album:") + ben::to_str(a.id)), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(118LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), true, th.surface_raised, (ben::String("albcover:") + ben::to_str(a.id)), {}), ui__Label(a.title, static_cast<int64_t>(14LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("")), ui__Label(sub, static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String(""))));
}

El ui_app___build_topbar(const AppState& st, const EarshotTheme& th) {
  BEN_TRACE_FN("ui_app___build_topbar", "src/ui_app.ben", 145);
  BEN_TRACE_LINE(146);
  auto back_bg = th.transparent;
  BEN_TRACE_LINE(147);
  if ((__ben_field_or_len(st.nav_stack_pages) > static_cast<int64_t>(0LL))) {
    back_bg = th.surface;
  }
  BEN_TRACE_LINE(149);
  auto home_bg = th.transparent;
  BEN_TRACE_LINE(150);
  if ((st.page == ben::String("home"))) {
    home_bg = th.surface_raised;
  }
  BEN_TRACE_LINE(152);
  auto grid_ico = ben::String("list");
  BEN_TRACE_LINE(153);
  if (st.album_list_mode) {
    grid_ico = ben::String("grid");
  }
  BEN_TRACE_LINE(155);
  int64_t search_w = static_cast<int64_t>(420LL);
  BEN_TRACE_LINE(156);
  if ((st.win_w < static_cast<int64_t>(1050LL))) {
    search_w = static_cast<int64_t>(340LL);
  }
  BEN_TRACE_LINE(159);
  auto search_ph = st.search_query;
  BEN_TRACE_LINE(160);
  auto search_fg = th.text;
  BEN_TRACE_LINE(161);
  if (search_ph.empty()) {
    search_ph = ben::String("What do you want to hear?");
    search_fg = th.text_faint;
  }
  BEN_TRACE_LINE(165);
  ben::Array<El> search_kids = ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String("ico:search:nav:search"), {}), ui__Label(search_ph, static_cast<int64_t>(14LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), search_fg, ben::String("input:search")));
  BEN_TRACE_LINE(169);
  if ((!st.search_query.empty())) {
    search_kids.push_back(ui_app___icon_btn(ben::String("close"), ben::String("action:clear_search"), static_cast<int64_t>(24LL), th.transparent));
  }
  BEN_TRACE_LINE(172);
  return ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(10LL), static_cast<int64_t>(56LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, th.sidebar, ben::String("window:drag"), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(34LL), static_cast<int64_t>(232LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String("brand:logo"), {}), ui__Label(ben::String("Earshot"), static_cast<int64_t>(18LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.text, ben::String("")))), ui_app___icon_btn(ben::String("back"), ben::String("nav:back"), static_cast<int64_t>(32LL), back_bg), ui_app___icon_btn(ben::String("home"), ben::String("nav:home"), static_cast<int64_t>(32LL), home_bg), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(10LL), static_cast<int64_t>(38LL), search_w, static_cast<int64_t>(0LL), static_cast<int64_t>(19LL), true, th.surface, ben::String("input:search"), search_kids), ui__Spacer(static_cast<int64_t>(1LL)), ui_app___icon_btn(grid_ico, ben::String("action:toggle_album_list"), static_cast<int64_t>(32LL), th.transparent), ui_app___icon_btn(ben::String("more"), ben::String("menu:toggle"), static_cast<int64_t>(32LL), th.transparent), ui__ChromeButtons()));
}

El ui_app___build_sidebar(const AppState& st, const EarshotTheme& th) {
  BEN_TRACE_FN("ui_app___build_sidebar", "src/ui_app.ben", 186);
  BEN_TRACE_LINE(187);
  ben::Array<El> items = ben::make_arr_or_tup(ui_app___nav_item(ben::String("Home"), ben::String("home"), ben::String("nav:home"), (st.page == ben::String("home")), ben::String(""), th), ui_app___nav_item(ben::String("Search"), ben::String("search"), ben::String("nav:search"), (st.page == ben::String("search")), ben::String(""), th), ui_app___nav_item(ben::String("Trending"), ben::String("trending"), ben::String("nav:trending"), (st.page == ben::String("trending")), ben::String(""), th), ui_app___nav_item(ben::String("YouTube"), ben::String("youtube"), ben::String("nav:svc:youtube"), ((st.page == ben::String("service")) && (st.page_arg == ben::String("youtube"))), ben::String(""), th), ui_app___nav_item(ben::String("Reddit radio"), ben::String("radio"), ben::String("nav:radio"), (st.page == ben::String("radio")), ben::String(""), th), ui_app___nav_item(ben::String("Bandcamp"), ben::String("tag"), ben::String("nav:bandcamp"), (st.page == ben::String("bandcamp")), ben::String(""), th), ui_app___nav_item(ben::String("SoundCloud"), ben::String("cloud"), ben::String("nav:svc:soundcloud"), ((st.page == ben::String("service")) && (st.page_arg == ben::String("soundcloud"))), ben::String(""), th), ui_app___nav_item(ben::String("Mixcloud"), ben::String("mix"), ben::String("nav:svc:mixcloud"), ((st.page == ben::String("service")) && (st.page_arg == ben::String("mixcloud"))), ben::String(""), th), ui_app___nav_item(ben::String("Internet Archive"), ben::String("archive"), ben::String("nav:svc:archive"), ((st.page == ben::String("service")) && (st.page_arg == ben::String("archive"))), ben::String(""), th), ui_app___nav_item(ben::String("Queue"), ben::String("queue"), ben::String("nav:queue"), (st.page == ben::String("queue")), ui_app___remaining_queue(st), th), ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), {}), ui__Label(ben::String("YOUR LIBRARY"), static_cast<int64_t>(11LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_faint, ben::String("")));
  BEN_TRACE_LINE(202);
  auto alb_cnt = ben::String("");
  BEN_TRACE_LINE(203);
  if ((__ben_field_or_len(st.saved_albums) > static_cast<int64_t>(0LL))) {
    alb_cnt = ben::to_str(__ben_field_or_len(st.saved_albums));
  }
  BEN_TRACE_LINE(205);
  auto liked_cnt = ben::String("");
  BEN_TRACE_LINE(206);
  if (((__ben_field_or_len(st.playlists) > static_cast<int64_t>(0LL)) && (ben::RsValue::field_or_count(ben::get_idx<0>(st.playlists)) > static_cast<int64_t>(0LL)))) {
    liked_cnt = ben::to_str(ben::RsValue::field_or_count(ben::get_idx<0>(st.playlists)));
  }
  BEN_TRACE_LINE(209);
  items.push_back(ui_app___nav_item(ben::String("Albums"), ben::String("album"), ben::String("nav:albums"), (st.page == ben::String("albums")), alb_cnt, th));
  BEN_TRACE_LINE(210);
  items.push_back(ui_app___nav_item(ben::String("Liked songs"), ben::String("heart"), ben::String("nav:pl:liked"), ((st.page == ben::String("playlist")) && (st.page_arg == ben::String("liked"))), liked_cnt, th));
  BEN_TRACE_LINE(211);
  items.push_back(ui_app___nav_item(ben::String("History"), ben::String("history"), ben::String("nav:history"), (st.page == ben::String("history")), ben::String(""), th));
  BEN_TRACE_LINE(213);
  items.push_back(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), {}));
  BEN_TRACE_LINE(214);
  items.push_back(ui__Row(static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("PLAYLISTS"), static_cast<int64_t>(11LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.text_faint, ben::String("")), ui_app___icon_btn(ben::String("link"), ben::String("modal:import"), static_cast<int64_t>(24LL), th.transparent), ui_app___icon_btn(ben::String("plus"), ben::String("modal:new_playlist"), static_cast<int64_t>(24LL), th.transparent))));
  BEN_TRACE_LINE(220);
  ben::Array<Playlist> user_pls;
  BEN_TRACE_LINE(221);
  { auto __ben_iter = st.playlists;
  for (const auto& p : __ben_iter) {
    if ((!p.special)) {
      user_pls.push_back(p);
    }
  } }
  BEN_TRACE_LINE(224);
  if (user_pls.empty()) {
    items.push_back(ui__WrapLabel(ben::String("Make a playlist with +, or add songs from any list with +."), static_cast<int64_t>(12LL), false, th.text_faint));
  } else {
    int64_t pi = static_cast<int64_t>(0LL);
    while (((pi < __ben_field_or_len(user_pls)) && (pi < static_cast<int64_t>(8LL)))) {
      auto p = user_pls[pi];
      auto cnt_s = ben::String("");
      if ((ben::RsValue::field_or_count(p) > static_cast<int64_t>(0LL))) {
        cnt_s = ben::to_str(ben::RsValue::field_or_count(p));
      }
      items.push_back(ui_app___nav_item(p.name, ben::String("playlist"), (ben::String("nav:pl:") + ben::to_str(p.id)), ((st.page == ben::String("playlist")) && (st.page_arg == p.id)), cnt_s, th));
      pi += static_cast<int64_t>(1LL);
    }
  }
  BEN_TRACE_LINE(236);
  return ui__Column(static_cast<int64_t>(2LL), static_cast<int64_t>(14LL), static_cast<int64_t>(248LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, th.sidebar, items);
}

int64_t ui_app___grid_cols(int64_t win_w, int64_t min_w, int64_t max_c) {
  BEN_TRACE_FN("ui_app___grid_cols", "src/ui_app.ben", 238);
  BEN_TRACE_LINE(239);
  auto avail = ((win_w - static_cast<int64_t>(248LL)) - static_cast<int64_t>(64LL));
  BEN_TRACE_LINE(240);
  auto c = (avail / min_w);
  BEN_TRACE_LINE(241);
  if ((c < static_cast<int64_t>(1LL))) {
    c = static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(243);
  if ((c > max_c)) {
    c = max_c;
  }
  BEN_TRACE_LINE(245);
  return c;
}

ben::Array<El> ui_app___browse_sections(const AppState& st, const EarshotTheme& th) {
  BEN_TRACE_FN("ui_app___browse_sections", "src/ui_app.ben", 247);
  BEN_TRACE_LINE(248);
  ben::Array<El> out;
  BEN_TRACE_LINE(251);
  out.push_back(ui__Label(ben::String("Browse by era"), static_cast<int64_t>(20LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("")));
  BEN_TRACE_LINE(252);
  auto eras = catalog__all_eras();
  BEN_TRACE_LINE(253);
  auto era_cols = ui_app___grid_cols(st.win_w, static_cast<int64_t>(165LL), static_cast<int64_t>(4LL));
  BEN_TRACE_LINE(254);
  int64_t ei = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(255);
  while ((ei < __ben_field_or_len(eras))) {
    ben::Array<El> rkids;
    int64_t col_i = static_cast<int64_t>(0LL);
    while (((col_i < era_cols) && ((ei + col_i) < __ben_field_or_len(eras)))) {
      auto e = eras[(ei + col_i)];
      rkids.push_back(ui__Card(static_cast<int64_t>(14LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(82LL), static_cast<int64_t>(1LL), static_cast<int64_t>(10LL), th.surface, th.transparent, (ben::String("era:") + ben::to_str(e.id)), ben::make_arr_or_tup(ui__Label(e.name, static_cast<int64_t>(18LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.white, ben::String("")), ui__Label(ben::String("Greatest hits"), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")))));
      col_i += static_cast<int64_t>(1LL);
    }
    while ((col_i < era_cols)) {
      rkids.push_back(ui__Spacer(static_cast<int64_t>(1LL)));
      col_i += static_cast<int64_t>(1LL);
    }
    out.push_back(ui__Row(static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), rkids));
    ei += era_cols;
  }
  BEN_TRACE_LINE(272);
  out.push_back(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), {}));
  BEN_TRACE_LINE(273);
  out.push_back(ui__Label(ben::String("Browse by genre"), static_cast<int64_t>(20LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("")));
  BEN_TRACE_LINE(274);
  auto genres = catalog__all_genres();
  BEN_TRACE_LINE(275);
  auto g_cols = ui_app___grid_cols(st.win_w, static_cast<int64_t>(210LL), static_cast<int64_t>(3LL));
  BEN_TRACE_LINE(276);
  int64_t gi = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(277);
  while ((gi < __ben_field_or_len(genres))) {
    ben::Array<El> gkids;
    int64_t ci = static_cast<int64_t>(0LL);
    while (((ci < g_cols) && ((gi + ci) < __ben_field_or_len(genres)))) {
      auto g = genres[(gi + ci)];
      gkids.push_back(ui__Card(static_cast<int64_t>(16LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(96LL), static_cast<int64_t>(1LL), static_cast<int64_t>(10LL), th.surface, th.transparent, (ben::String("genre:") + ben::to_str(g.id) + ben::String(":") + ben::to_str(g.tint_idx) + ben::String(":") + ben::to_str(g.name)), [&]() { auto _v0 = ui__Label(g.name, static_cast<int64_t>(17LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.white, ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()));
      ci += static_cast<int64_t>(1LL);
    }
    while ((ci < g_cols)) {
      gkids.push_back(ui__Spacer(static_cast<int64_t>(1LL)));
      ci += static_cast<int64_t>(1LL);
    }
    out.push_back(ui__Row(static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), gkids));
    gi += g_cols;
  }
  BEN_TRACE_LINE(293);
  out.push_back(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), {}));
  BEN_TRACE_LINE(294);
  out.push_back(ui__Row(static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Reddit radio"), static_cast<int64_t>(20LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.text, ben::String("")), ui__Button(ben::String("ALL STATIONS"), static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(12LL), static_cast<int64_t>(14LL), static_cast<int64_t>(11LL), true, false, true, true, th.surface, true, th.text_muted, ben::String("nav:radio")))));
  BEN_TRACE_LINE(298);
  auto sts = catalog__all_radio_stations();
  BEN_TRACE_LINE(299);
  ben::Array<El> r_row;
  BEN_TRACE_LINE(300);
  int64_t ri = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(301);
  while (((ri < static_cast<int64_t>(3LL)) && (ri < __ben_field_or_len(sts)))) {
    auto rs = sts[ri];
    r_row.push_back(ui__Card(static_cast<int64_t>(14LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(88LL), static_cast<int64_t>(1LL), static_cast<int64_t>(10LL), th.surface, th.transparent, (ben::String("radio:") + ben::to_str(ri) + ben::String(":") + ben::to_str(rs.id)), ben::make_arr_or_tup(ui__Label(rs.name, static_cast<int64_t>(17LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.white, ben::String("")), ui__Label(rs.about, static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")))));
    ri += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(308);
  out.push_back(ui__Row(static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), r_row));
  BEN_TRACE_LINE(309);
  return out;
}

Mix ui_app___find_mix(const AppState& st) {
  BEN_TRACE_FN("ui_app___find_mix", "src/ui_app.ben", 311);
  BEN_TRACE_LINE(312);
  { auto __ben_iter = st.mixes;
  for (const auto& m : __ben_iter) {
    if ((m.id == st.selected_mix_id)) {
      return m;
    }
  } }
  BEN_TRACE_LINE(315);
  if ((__ben_field_or_len(st.mixes) > static_cast<int64_t>(0LL))) {
    return ben::get_idx<0>(st.mixes);
  }
  BEN_TRACE_LINE(317);
  return Mix{ben::String("discover-weekly"), ben::String("Discover Weekly"), ben::String("New songs selected for you."), static_cast<int64_t>(1LL), {}};
}

ben::Array<El> ui_app___page_home(const AppState& st, const EarshotTheme& th) {
  BEN_TRACE_FN("ui_app___page_home", "src/ui_app.ben", 319);
  BEN_TRACE_LINE(320);
  ben::Array<El> kids = [&]() { auto _v0 = ui__Row(static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Column(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(ben::String("MADE FOR YOU"), static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")), ui__Label(ben::String("Good afternoon"), static_cast<int64_t>(34LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(42LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("")), ui__WrapLabel(ben::String("Mixes of new songs like your favourites, new releases from your artists and albums you might like. Your listening history stays on this computer."), static_cast<int64_t>(13LL), false, th.text_muted))), ui_app___pill_btn(ben::String("Make new mixes"), ben::String("action:refresh_mixes"), false, th))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  BEN_TRACE_LINE(332);
  auto m_cols = ui_app___grid_cols(st.win_w, static_cast<int64_t>(210LL), static_cast<int64_t>(4LL));
  BEN_TRACE_LINE(333);
  int64_t mi = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(334);
  while ((mi < __ben_field_or_len(st.mixes))) {
    ben::Array<El> mrow;
    int64_t ci = static_cast<int64_t>(0LL);
    while (((ci < m_cols) && ((mi + ci) < __ben_field_or_len(st.mixes)))) {
      auto m = st.mixes[(mi + ci)];
      auto bd = th.transparent;
      if ((m.id == st.selected_mix_id)) {
        bd = th.white;
      }
      mrow.push_back(ui__Card(static_cast<int64_t>(14LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(98LL), static_cast<int64_t>(1LL), static_cast<int64_t>(10LL), th.surface, bd, (ben::String("mix:") + ben::to_str((mi + ci)) + ben::String(":") + ben::to_str(m.id)), ben::make_arr_or_tup(ui__Label(m.title, static_cast<int64_t>(16LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.white, ben::String("")), ui__Label((ben::to_str(__ben_field_or_len(m.tracks)) + ben::String(" songs")), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")))));
      ci += static_cast<int64_t>(1LL);
    }
    while ((ci < m_cols)) {
      mrow.push_back(ui__Spacer(static_cast<int64_t>(1LL)));
      ci += static_cast<int64_t>(1LL);
    }
    kids.push_back(ui__Row(static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), mrow));
    mi += m_cols;
  }
  BEN_TRACE_LINE(354);
  auto cur_mix = ui_app___find_mix(st);
  BEN_TRACE_LINE(355);
  if ((!cur_mix.tracks.empty())) {
    kids.push_back(ui__Row(static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(34LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(cur_mix.title, static_cast<int64_t>(18LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.text, ben::String("")), ui_app___pill_btn(ben::String("Play"), ben::String("play:mix"), true, th), ui_app___pill_btn(ben::String("Shuffle"), ben::String("play:shuffle_mix"), false, th), ui_app___pill_btn(ben::String("Save as playlist"), ben::String("action:save_mix_pl"), false, th))));
    int64_t ti = static_cast<int64_t>(0LL);
    while (((ti < __ben_field_or_len(cur_mix.tracks)) && (ti < static_cast<int64_t>(4LL)))) {
      auto t = cur_mix.tracks[ti];
      auto is_cur = (st.has_current && (st.current_track.key == t.key));
      kids.push_back(ui_app___track_row(ti, t, is_cur, ui_app___has_key(st.liked_keys, t.key), th));
      ti += static_cast<int64_t>(1LL);
    }
  }
  BEN_TRACE_LINE(369);
  { auto __ben_iter = ui_app___browse_sections(st, th);
  for (const auto& b : __ben_iter) {
    kids.push_back(b);
  } }
  BEN_TRACE_LINE(371);
  return kids;
}

ben::Array<El> ui_app___page_trending(const AppState& st, const EarshotTheme& th) {
  BEN_TRACE_FN("ui_app___page_trending", "src/ui_app.ben", 373);
  BEN_TRACE_LINE(374);
  ben::Array<El> kids = ben::make_arr_or_tup(ui__Label(ben::String("Trending"), static_cast<int64_t>(34LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(42LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("")), ui__Label(ben::String("What's popular right now: the top songs and albums."), static_cast<int64_t>(14LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")));
  BEN_TRACE_LINE(379);
  auto q_cols = ui_app___grid_cols(st.win_w, static_cast<int64_t>(240LL), static_cast<int64_t>(3LL));
  BEN_TRACE_LINE(380);
  int64_t qi = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(381);
  while (((qi < static_cast<int64_t>(6LL)) && (qi < __ben_field_or_len(st.trending_tracks)))) {
    ben::Array<El> qrow;
    int64_t ci = static_cast<int64_t>(0LL);
    while ((((ci < q_cols) && ((qi + ci) < static_cast<int64_t>(6LL))) && ((qi + ci) < __ben_field_or_len(st.trending_tracks)))) {
      auto idx = (qi + ci);
      auto t = st.trending_tracks[idx];
      auto tfg = th.text;
      if ((st.has_current && (st.current_track.key == t.key))) {
        tfg = th.accent;
      }
      qrow.push_back(ui__Row(static_cast<int64_t>(12LL), static_cast<int64_t>(6LL), static_cast<int64_t>(64LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(8LL), true, th.surface, (ben::String("play:trending:") + ben::to_str(idx)), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(52LL), static_cast<int64_t>(52LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), true, th.surface_raised, (ben::String("trcover:") + ben::to_str(idx) + ben::String(":") + ben::to_str(t.key)), {}), ui__Column(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(t.title, static_cast<int64_t>(14LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), tfg, ben::String("")), ui__Label(t.artist, static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")))))));
      ci += static_cast<int64_t>(1LL);
    }
    while ((ci < q_cols)) {
      qrow.push_back(ui__Spacer(static_cast<int64_t>(1LL)));
      ci += static_cast<int64_t>(1LL);
    }
    kids.push_back(ui__Row(static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), qrow));
    qi += q_cols;
  }
  BEN_TRACE_LINE(404);
  kids.push_back(ui__Label(ben::String("Trending songs"), static_cast<int64_t>(20LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("")));
  BEN_TRACE_LINE(405);
  int64_t ti = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(406);
  while (((ti < __ben_field_or_len(st.trending_tracks)) && (ti < static_cast<int64_t>(12LL)))) {
    auto t = st.trending_tracks[ti];
    auto is_cur = (st.has_current && (st.current_track.key == t.key));
    kids.push_back(ui_app___track_row(ti, t, is_cur, ui_app___has_key(st.liked_keys, t.key), th));
    ti += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(412);
  kids.push_back(ui__Label(ben::String("Popular albums"), static_cast<int64_t>(20LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("")));
  BEN_TRACE_LINE(413);
  ben::Array<El> arow;
  BEN_TRACE_LINE(414);
  int64_t ai = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(415);
  while (((ai < static_cast<int64_t>(4LL)) && (ai < __ben_field_or_len(st.trending_albums)))) {
    arow.push_back(ui_app___album_card(st.trending_albums[ai], ai, th));
    ai += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(418);
  if ((!arow.empty())) {
    kids.push_back(ui__Row(static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), arow));
  }
  BEN_TRACE_LINE(420);
  return kids;
}

ben::Array<El> ui_app___page_search(const AppState& st, const EarshotTheme& th) {
  BEN_TRACE_FN("ui_app___page_search", "src/ui_app.ben", 422);
  BEN_TRACE_LINE(423);
  ben::Array<El> kids = [&]() { auto _v0 = ui__Label(ben::String("Search"), static_cast<int64_t>(34LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(42LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("")); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  BEN_TRACE_LINE(426);
  if (st.search_query.trim().empty()) {
    kids.push_back(ui__Label(ben::String("Search Deezer catalog, YouTube, Bandcamp, SoundCloud, Mixcloud & Internet Archive."), static_cast<int64_t>(14LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")));
    { auto __ben_iter = ui_app___browse_sections(st, th);
    for (const auto& b : __ben_iter) {
      kids.push_back(b);
    } }
  } else {
    kids.push_back(ui__Label((ben::String("Results for \"") + ben::to_str(st.search_query) + ben::String("\"")), static_cast<int64_t>(16LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")));
    if (st.search_tracks.empty()) {
      kids.push_back(ui__Label(ben::String("No tracks found. Press Enter or type another query."), static_cast<int64_t>(14LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_faint, ben::String("")));
    } else {
      int64_t i = static_cast<int64_t>(0LL);
      { auto __ben_iter = st.search_tracks;
      for (const auto& t : __ben_iter) {
        auto is_cur = (st.has_current && (st.current_track.key == t.key));
        kids.push_back(ui_app___track_row(i, t, is_cur, ui_app___has_key(st.liked_keys, t.key), th));
        i += static_cast<int64_t>(1LL);
      } }
    }
  }
  BEN_TRACE_LINE(440);
  return kids;
}

ben::Array<El> ui_app___page_radio(const AppState& st, const EarshotTheme& th) {
  BEN_TRACE_FN("ui_app___page_radio", "src/ui_app.ben", 442);
  BEN_TRACE_LINE(443);
  ben::Array<El> kids = [&]() { auto _v0 = ui__Row(static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Column(static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(ben::String("Reddit radio"), static_cast<int64_t>(34LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(42LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("")), ui__Label(ben::String("Curated music subreddits played in order — plus your own stations."), static_cast<int64_t>(14LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")))), ui_app___pill_btn(ben::String("+ Add subreddit"), ben::String("modal:add_station"), true, th))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  BEN_TRACE_LINE(452);
  if ((!st.selected_station.empty())) {
    kids.push_back(ui__Row(static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(34LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label((ben::String("r/") + ben::to_str(st.selected_station)), static_cast<int64_t>(22LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.accent, ben::String("")), ui_app___pill_btn(ben::String("Play station"), ben::String("play:station"), true, th), ui_app___pill_btn(ben::String("All stations"), ben::String("nav:radio_clear"), false, th))));
    int64_t ti = static_cast<int64_t>(0LL);
    { auto __ben_iter = st.station_tracks;
    for (const auto& t : __ben_iter) {
      auto is_cur = (st.has_current && (st.current_track.key == t.key));
      kids.push_back(ui_app___track_row(ti, t, is_cur, ui_app___has_key(st.liked_keys, t.key), th));
      ti += static_cast<int64_t>(1LL);
    } }
  }
  BEN_TRACE_LINE(464);
  if ((!st.custom_stations.empty())) {
    kids.push_back(ui__Label(ben::String("Your stations"), static_cast<int64_t>(18LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("")));
    ben::Array<El> crow;
    int64_t ci = static_cast<int64_t>(0LL);
    { auto __ben_iter = st.custom_stations;
    for (const auto& sub : __ben_iter) {
      crow.push_back(ui__Card(static_cast<int64_t>(12LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(78LL), static_cast<int64_t>(1LL), static_cast<int64_t>(10LL), th.surface, th.border, (ben::String("radio:") + ben::to_str(ci) + ben::String(":") + ben::to_str(sub)), ben::make_arr_or_tup(ui__Label((ben::String("r/") + ben::to_str(sub)), static_cast<int64_t>(16LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.white, ben::String("")), ui__Label(ben::String("Added by you"), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")))));
      ci += static_cast<int64_t>(1LL);
    } }
    kids.push_back(ui__Row(static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), crow));
  }
  BEN_TRACE_LINE(476);
  auto groups = ben::make_arr_or_tup(ben::String("Discover"), ben::String("Rock"), ben::String("Electronic"), ben::String("Hip-hop & R&B"), ben::String("Soul & Jazz"), ben::String("Folk & Country"), ben::String("Pop"), ben::String("World & more"));
  BEN_TRACE_LINE(477);
  auto all_sts = catalog__all_radio_stations();
  BEN_TRACE_LINE(478);
  auto g_cols = ui_app___grid_cols(st.win_w, static_cast<int64_t>(210LL), static_cast<int64_t>(3LL));
  BEN_TRACE_LINE(479);
  { auto __ben_iter = groups;
  for (const auto& grp : __ben_iter) {
    kids.push_back(ui__Label(grp, static_cast<int64_t>(18LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(26LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("")));
    ben::Array<RadioStation> gsts;
    { auto __ben_iter = all_sts;
    for (const auto& s : __ben_iter) {
      if ((s.group_name == grp)) {
        gsts.push_back(s);
      }
    } }
    int64_t si = static_cast<int64_t>(0LL);
    while ((si < __ben_field_or_len(gsts))) {
      ben::Array<El> rrow;
      int64_t ci = static_cast<int64_t>(0LL);
      while (((ci < g_cols) && ((si + ci) < __ben_field_or_len(gsts)))) {
        auto rs = gsts[(si + ci)];
        rrow.push_back(ui__Card(static_cast<int64_t>(14LL), static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(82LL), static_cast<int64_t>(1LL), static_cast<int64_t>(10LL), th.surface, th.transparent, (ben::String("radio:") + ben::to_str((si + ci)) + ben::String(":") + ben::to_str(rs.id)), ben::make_arr_or_tup(ui__Label(rs.name, static_cast<int64_t>(16LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.white, ben::String("")), ui__Label(rs.about, static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")))));
        ci += static_cast<int64_t>(1LL);
      }
      while ((ci < g_cols)) {
        rrow.push_back(ui__Spacer(static_cast<int64_t>(1LL)));
        ci += static_cast<int64_t>(1LL);
      }
      kids.push_back(ui__Row(static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), rrow));
      si += g_cols;
    }
  } }
  BEN_TRACE_LINE(501);
  return kids;
}

ben::Array<El> ui_app___page_service(const AppState& st, const ben::String& svc, const EarshotTheme& th) {
  BEN_TRACE_FN("ui_app___page_service", "src/ui_app.ben", 503);
  BEN_TRACE_LINE(504);
  auto title = ben::String("Bandcamp");
  BEN_TRACE_LINE(505);
  auto sub = ben::String("Independent music, albums, and tags directly from artists.");
  BEN_TRACE_LINE(506);
  if ((svc == ben::String("youtube"))) {
    title = ben::String("YouTube");
    sub = ben::String("Music videos, live sessions, mixes, and full albums from YouTube.");
  } else {
    if ((svc == ben::String("soundcloud"))) {
      title = ben::String("SoundCloud");
      sub = ben::String("Independent releases, mixes, demos, and underground electronic.");
    } else {
      if ((svc == ben::String("mixcloud"))) {
        title = ben::String("Mixcloud");
        sub = ben::String("DJ sets, radio shows, and long-form mixes.");
      } else {
        if ((svc == ben::String("archive"))) {
          title = ben::String("Internet Archive");
          sub = ben::String("Live concert recordings, 78rpm archives, and public-domain music.");
        }
      }
    }
  }
  BEN_TRACE_LINE(519);
  auto tags = catalog__service_tags(svc);
  BEN_TRACE_LINE(520);
  ben::Array<El> tag_chips;
  BEN_TRACE_LINE(521);
  int64_t ti = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(522);
  while (((ti < __ben_field_or_len(tags)) && (ti < static_cast<int64_t>(8LL)))) {
    auto tg = tags[ti];
    auto tbg = th.surface_raised;
    auto tfg = th.text_muted;
    if ((tg == st.service_tag)) {
      tbg = th.accent;
      tfg = th.white;
    }
    tag_chips.push_back(ui__Button(tg, static_cast<int64_t>(0LL), static_cast<int64_t>(28LL), static_cast<int64_t>(12LL), static_cast<int64_t>(14LL), static_cast<int64_t>(12LL), (tg == st.service_tag), false, true, true, tbg, true, tfg, (ben::String("svctag:") + ben::to_str(svc) + ben::String(":") + ben::to_str(tg))));
    ti += static_cast<int64_t>(1LL);
  }
  BEN_TRACE_LINE(532);
  ben::Array<El> kids = ben::make_arr_or_tup(ui__Label(title, static_cast<int64_t>(34LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(42LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("")), ui__Label(sub, static_cast<int64_t>(14LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")), ui__Flow(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), tag_chips), ui__Row(static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(34LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label((ben::String("Featured in ") + ben::to_str(st.service_tag)), static_cast<int64_t>(18LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.text, ben::String("")), ui_app___pill_btn(ben::String("Play all"), ben::String("play:service"), true, th))));
  BEN_TRACE_LINE(541);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(542);
  { auto __ben_iter = st.service_tracks;
  for (const auto& t : __ben_iter) {
    auto is_cur = (st.has_current && (st.current_track.key == t.key));
    kids.push_back(ui_app___track_row(i, t, is_cur, ui_app___has_key(st.liked_keys, t.key), th));
    i += static_cast<int64_t>(1LL);
  } }
  BEN_TRACE_LINE(546);
  return kids;
}

ben::Array<El> ui_app___page_chart(const AppState& st, const EarshotTheme& th) {
  BEN_TRACE_FN("ui_app___page_chart", "src/ui_app.ben", 548);
  BEN_TRACE_LINE(549);
  ben::Array<El> kids = [&]() { auto _v0 = ui__Row(static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Column(static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(st.chart_title, static_cast<int64_t>(34LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(42LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("")), ui__Label(st.chart_subtitle, static_cast<int64_t>(14LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")))), ui_app___pill_btn(ben::String("Play chart"), ben::String("play:chart"), true, th))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  BEN_TRACE_LINE(558);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(559);
  { auto __ben_iter = st.chart_tracks;
  for (const auto& t : __ben_iter) {
    auto is_cur = (st.has_current && (st.current_track.key == t.key));
    kids.push_back(ui_app___track_row(i, t, is_cur, ui_app___has_key(st.liked_keys, t.key), th));
    i += static_cast<int64_t>(1LL);
  } }
  BEN_TRACE_LINE(563);
  return kids;
}

ben::Array<El> ui_app___page_album(const AppState& st, const EarshotTheme& th) {
  BEN_TRACE_FN("ui_app___page_album", "src/ui_app.ben", 565);
  BEN_TRACE_LINE(566);
  auto a = st.selected_album;
  BEN_TRACE_LINE(567);
  auto is_saved = ui_app___is_album_saved(st.saved_albums, a.id);
  BEN_TRACE_LINE(568);
  auto save_lbl = ben::String("Save album");
  BEN_TRACE_LINE(569);
  if (is_saved) {
    save_lbl = ben::String("Saved");
  }
  BEN_TRACE_LINE(571);
  ben::Array<El> kids = [&]() { auto _v0 = ui__Row(static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(140LL), static_cast<int64_t>(140LL), static_cast<int64_t>(0LL), static_cast<int64_t>(12LL), true, th.surface_raised, (ben::String("albcover:") + ben::to_str(a.id)), {}), ui__Column(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(ben::String("ALBUM"), static_cast<int64_t>(11LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_faint, ben::String("")), ui__Label(a.title, static_cast<int64_t>(28LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(34LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("")), ui__Label((ben::to_str(a.artist) + ben::String(" · ") + ben::to_str(a.year)), static_cast<int64_t>(15LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")), ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(36LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui_app___pill_btn(ben::String("Play album"), ben::String("play:album"), true, th), ui_app___pill_btn(save_lbl, ben::String("action:toggle_save_album"), false, th))))))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  BEN_TRACE_LINE(585);
  int64_t i = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(586);
  { auto __ben_iter = st.album_tracks;
  for (const auto& t : __ben_iter) {
    auto is_cur = (st.has_current && (st.current_track.key == t.key));
    kids.push_back(ui_app___track_row(i, t, is_cur, ui_app___has_key(st.liked_keys, t.key), th));
    i += static_cast<int64_t>(1LL);
  } }
  BEN_TRACE_LINE(590);
  return kids;
}

ben::Array<El> ui_app___page_track_list(const ben::String& title, const ben::String& sub, const ben::Array<Track>& trs, const AppState& st, const EarshotTheme& th) {
  BEN_TRACE_FN("ui_app___page_track_list", "src/ui_app.ben", 592);
  BEN_TRACE_LINE(593);
  ben::Array<El> kids = [&]() { auto _v0 = ui__Row(static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Column(static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(title, static_cast<int64_t>(34LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(42LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("")), ui__Label(sub, static_cast<int64_t>(14LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")))), ui_app___pill_btn(ben::String("Play"), ben::String("play:curlist"), true, th))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }();
  BEN_TRACE_LINE(602);
  if (trs.empty()) {
    kids.push_back(ui__Card(static_cast<int64_t>(20LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(12LL), th.surface, th.border, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("Nothing here yet"), static_cast<int64_t>(16LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("")), ui__Label(ben::String("Play songs or tap the heart icon on any track to fill your library."), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")))));
  } else {
    int64_t i = static_cast<int64_t>(0LL);
    { auto __ben_iter = trs;
    for (const auto& t : __ben_iter) {
      auto is_cur = (st.has_current && (st.current_track.key == t.key));
      kids.push_back(ui_app___track_row(i, t, is_cur, ui_app___has_key(st.liked_keys, t.key), th));
      i += static_cast<int64_t>(1LL);
    } }
  }
  BEN_TRACE_LINE(613);
  return kids;
}

ben::Array<El> ui_app___page_albums(const AppState& st, const EarshotTheme& th) {
  BEN_TRACE_FN("ui_app___page_albums", "src/ui_app.ben", 615);
  BEN_TRACE_LINE(616);
  ben::Array<El> kids = ben::make_arr_or_tup(ui__Label(ben::String("Albums"), static_cast<int64_t>(34LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(42LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("")), ui__Label((ben::to_str(__ben_field_or_len(st.saved_albums)) + ben::String(" saved album(s) in your library")), static_cast<int64_t>(14LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")));
  BEN_TRACE_LINE(620);
  if (st.saved_albums.empty()) {
    kids.push_back(ui__Card(static_cast<int64_t>(20LL), static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(12LL), th.surface, th.border, ben::String(""), ben::make_arr_or_tup(ui__Label(ben::String("No saved albums yet"), static_cast<int64_t>(16LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("")), ui__Label(ben::String("Open any album from Home or Trending and click Save album."), static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")))));
  } else {
    if (st.album_list_mode) {
      { auto __ben_iter = st.saved_albums;
      for (const auto& a : __ben_iter) {
        kids.push_back(ui__Row(static_cast<int64_t>(12LL), static_cast<int64_t>(10LL), static_cast<int64_t>(56LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(8LL), true, th.surface, (ben::String("open:album:") + ben::to_str(a.id)), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(40LL), static_cast<int64_t>(40LL), static_cast<int64_t>(0LL), static_cast<int64_t>(6LL), true, th.surface_raised, (ben::String("albcover:") + ben::to_str(a.id)), {}), ui__Column(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(a.title, static_cast<int64_t>(14LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("")), ui__Label((ben::to_str(a.artist) + ben::String(" · ") + ben::to_str(a.year)), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")))))));
      } }
    } else {
      auto cols = ui_app___grid_cols(st.win_w, static_cast<int64_t>(190LL), static_cast<int64_t>(4LL));
      int64_t i = static_cast<int64_t>(0LL);
      while ((i < __ben_field_or_len(st.saved_albums))) {
        ben::Array<El> rrow;
        int64_t ci = static_cast<int64_t>(0LL);
        while (((ci < cols) && ((i + ci) < __ben_field_or_len(st.saved_albums)))) {
          rrow.push_back(ui_app___album_card(st.saved_albums[(i + ci)], (i + ci), th));
          ci += static_cast<int64_t>(1LL);
        }
        while ((ci < cols)) {
          rrow.push_back(ui__Spacer(static_cast<int64_t>(1LL)));
          ci += static_cast<int64_t>(1LL);
        }
        kids.push_back(ui__Row(static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), rrow));
        i += cols;
      }
    }
  }
  BEN_TRACE_LINE(648);
  return kids;
}

El ui_app___build_main_scroll(const AppState& st, const EarshotTheme& th) {
  BEN_TRACE_FN("ui_app___build_main_scroll", "src/ui_app.ben", 650);
  BEN_TRACE_LINE(651);
  ben::Array<El> content;
  BEN_TRACE_LINE(652);
  if ((st.page == ben::String("home"))) {
    content = ui_app___page_home(st, th);
  } else {
    if ((st.page == ben::String("trending"))) {
      content = ui_app___page_trending(st, th);
    } else {
      if ((st.page == ben::String("search"))) {
        content = ui_app___page_search(st, th);
      } else {
        if ((st.page == ben::String("radio"))) {
          content = ui_app___page_radio(st, th);
        } else {
          if ((st.page == ben::String("bandcamp"))) {
            content = ui_app___page_service(st, ben::String("bandcamp"), th);
          } else {
            if ((st.page == ben::String("service"))) {
              content = ui_app___page_service(st, st.page_arg, th);
            } else {
              if ((st.page == ben::String("chart"))) {
                content = ui_app___page_chart(st, th);
              } else {
                if ((st.page == ben::String("album"))) {
                  content = ui_app___page_album(st, th);
                } else {
                  if ((st.page == ben::String("albums"))) {
                    content = ui_app___page_albums(st, th);
                  } else {
                    if ((st.page == ben::String("queue"))) {
                      content = ui_app___page_track_list(ben::String("Queue"), (ben::to_str(__ben_field_or_len(st.queue)) + ben::String(" track(s) in queue")), st.queue, st, th);
                    } else {
                      if ((st.page == ben::String("history"))) {
                        content = ui_app___page_track_list(ben::String("History"), ben::String("Recently played songs (kept locally in earshot.db)"), st.history, st, th);
                      } else {
                        if ((st.page == ben::String("playlist"))) {
                          auto pl_name = ben::String("Liked songs");
                          ben::Array<Track> pl_tracks;
                          { auto __ben_iter = st.playlists;
                          for (const auto& p : __ben_iter) {
                            if ((p.id == st.page_arg)) {
                              pl_name = p.name;
                              pl_tracks = p.tracks;
                              break;
                            }
                          } }
                          content = ui_app___page_track_list(pl_name, (ben::to_str(__ben_field_or_len(pl_tracks)) + ben::String(" song(s)")), pl_tracks, st, th);
                        } else {
                          content = ui_app___page_home(st, th);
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
  BEN_TRACE_LINE(686);
  return ui__Scroll(st.scroll_y, static_cast<int64_t>(28LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), content);
}

El ui_app___build_player_bar(const AppState& st, const EarshotTheme& th) {
  BEN_TRACE_FN("ui_app___build_player_bar", "src/ui_app.ben", 688);
  BEN_TRACE_LINE(689);
  auto title = ben::String("Nothing playing");
  BEN_TRACE_LINE(690);
  auto artist = ben::String("Pick a song, album or radio station");
  BEN_TRACE_LINE(691);
  auto ctx = ben::String("");
  BEN_TRACE_LINE(692);
  int64_t dur = static_cast<int64_t>(0LL);
  BEN_TRACE_LINE(693);
  auto liked = false;
  BEN_TRACE_LINE(694);
  if (st.has_current) {
    title = st.current_track.title;
    artist = st.current_track.artist;
    if ((!st.play_context.empty())) {
      ctx = (ben::String("From ") + ben::to_str(st.play_context));
    }
    dur = st.current_track.duration;
    liked = ui_app___has_key(st.liked_keys, st.current_track.key);
  }
  BEN_TRACE_LINE(702);
  auto pos_str = theme__format_duration(st.position_sec);
  BEN_TRACE_LINE(703);
  auto dur_str = ben::String("-:--");
  BEN_TRACE_LINE(704);
  if ((dur > static_cast<int64_t>(0LL))) {
    dur_str = theme__format_duration(dur);
  }
  BEN_TRACE_LINE(707);
  auto play_ico = ben::String("play");
  BEN_TRACE_LINE(708);
  if (st.playing) {
    play_ico = ben::String("pause");
  }
  BEN_TRACE_LINE(710);
  auto heart_ico = ben::String("heart");
  BEN_TRACE_LINE(711);
  if (liked) {
    heart_ico = ben::String("heart-filled");
  }
  BEN_TRACE_LINE(713);
  auto vol_ico = ben::String("volume");
  BEN_TRACE_LINE(714);
  if ((st.muted || (st.volume_pct == static_cast<int64_t>(0LL)))) {
    vol_ico = ben::String("volume-mute");
  }
  BEN_TRACE_LINE(716);
  auto rep_ico = ben::String("repeat");
  BEN_TRACE_LINE(717);
  if ((st.repeat_mode == static_cast<int64_t>(2LL))) {
    rep_ico = ben::String("repeat-one");
  }
  BEN_TRACE_LINE(720);
  auto shuf_bg = th.transparent;
  BEN_TRACE_LINE(721);
  if (st.shuffle) {
    shuf_bg = th.surface_raised;
  }
  BEN_TRACE_LINE(723);
  auto rep_bg = th.transparent;
  BEN_TRACE_LINE(724);
  if ((st.repeat_mode > static_cast<int64_t>(0LL))) {
    rep_bg = th.surface_raised;
  }
  BEN_TRACE_LINE(726);
  auto rad_bg = th.transparent;
  BEN_TRACE_LINE(727);
  if (st.radio_mode) {
    rad_bg = th.surface_raised;
  }
  BEN_TRACE_LINE(730);
  ben::Array<El> song_cols = ben::make_arr_or_tup(ui__Label(title, static_cast<int64_t>(14LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("")), ui__Label(artist, static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")));
  BEN_TRACE_LINE(734);
  if ((!ctx.empty())) {
    song_cols.push_back(ui__Label(ctx, static_cast<int64_t>(11LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_faint, ben::String("")));
  }
  BEN_TRACE_LINE(737);
  int64_t left_w = static_cast<int64_t>(370LL);
  BEN_TRACE_LINE(738);
  int64_t right_w = static_cast<int64_t>(220LL);
  BEN_TRACE_LINE(739);
  if ((st.win_w < static_cast<int64_t>(1050LL))) {
    left_w = static_cast<int64_t>(320LL);
    right_w = static_cast<int64_t>(186LL);
  }
  BEN_TRACE_LINE(743);
  return ui__Row(static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(92LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, th.sidebar, ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(92LL), left_w, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(92LL), static_cast<int64_t>(90LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String("player:cover"), {}), ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(52LL), static_cast<int64_t>(44LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String("player:waveform"), {}), ui__Column(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, song_cols), ui_app___icon_btn(heart_ico, ben::String("player:like"), static_cast<int64_t>(28LL), th.transparent))), ui__Column(static_cast<int64_t>(6LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(14LL), static_cast<int64_t>(0LL), static_cast<int64_t>(44LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui_app___icon_btn(ben::String("shuffle"), ben::String("player:shuffle"), static_cast<int64_t>(30LL), shuf_bg), ui_app___icon_btn(ben::String("previous"), ben::String("player:prev"), static_cast<int64_t>(32LL), th.transparent), ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(42LL), static_cast<int64_t>(42LL), static_cast<int64_t>(0LL), static_cast<int64_t>(21LL), true, th.white, (ben::String("ico:") + ben::to_str(play_ico) + ben::String(":player:toggle")), {}), ui_app___icon_btn(ben::String("next"), ben::String("player:next"), static_cast<int64_t>(32LL), th.transparent), ui_app___icon_btn(rep_ico, ben::String("player:repeat"), static_cast<int64_t>(30LL), rep_bg), ui_app___icon_btn(ben::String("dice"), ben::String("player:radio"), static_cast<int64_t>(30LL), rad_bg), ui__Spacer(static_cast<int64_t>(1LL)))), ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Label(pos_str, static_cast<int64_t>(11LL), false, true, static_cast<int64_t>(44LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(2LL), th.text_muted, ben::String("")), ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String("player:seek"), {}), ui__Label(dur_str, static_cast<int64_t>(11LL), false, true, static_cast<int64_t>(44LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")))))), ui__Row(static_cast<int64_t>(6LL), static_cast<int64_t>(12LL), static_cast<int64_t>(92LL), right_w, static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui_app___icon_btn(ben::String("mini"), ben::String("player:mini"), static_cast<int64_t>(30LL), th.transparent), ui_app___icon_btn(ben::String("queue"), ben::String("nav:queue"), static_cast<int64_t>(30LL), th.transparent), ui_app___icon_btn(vol_ico, ben::String("player:mute"), static_cast<int64_t>(30LL), th.transparent), ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(74LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String("player:volume"), {})))));
}

El ui_app___glass_menu_item(const ben::String& text, const ben::String& action, bool checked, bool checkable, const EarshotTheme& th) {
  BEN_TRACE_FN("ui_app___glass_menu_item", "src/ui_app.ben", 779);
  BEN_TRACE_LINE(780);
  auto mark = ben::String("");
  BEN_TRACE_LINE(781);
  if ((checkable && checked)) {
    mark = ben::String("✓");
  }
  BEN_TRACE_LINE(783);
  return ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(8LL), static_cast<int64_t>(30LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(7LL), true, th.transparent, action, ben::make_arr_or_tup(ui__Label(mark, static_cast<int64_t>(12LL), true, false, static_cast<int64_t>(14LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), th.accent, ben::String("")), ui__Label(text, static_cast<int64_t>(13LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.text, ben::String(""))));
}

El ui_app___build_menu(const AppState& st, const EarshotTheme& th) {
  BEN_TRACE_FN("ui_app___build_menu", "src/ui_app.ben", 788);
  BEN_TRACE_LINE(789);
  auto mx = (st.win_w - static_cast<int64_t>(284LL));
  BEN_TRACE_LINE(790);
  if ((mx < static_cast<int64_t>(16LL))) {
    mx = static_cast<int64_t>(16LL);
  }
  BEN_TRACE_LINE(792);
  auto rep_lbl = ben::String("Repeat: Off");
  BEN_TRACE_LINE(793);
  if ((st.repeat_mode == static_cast<int64_t>(1LL))) {
    rep_lbl = ben::String("Repeat: All");
  } else {
    if ((st.repeat_mode == static_cast<int64_t>(2LL))) {
      rep_lbl = ben::String("Repeat: This Song");
    }
  }
  BEN_TRACE_LINE(797);
  auto glass_bg = ui__rgba(static_cast<int64_t>(22LL), static_cast<int64_t>(24LL), static_cast<int64_t>(32LL), static_cast<int64_t>(238LL));
  BEN_TRACE_LINE(798);
  auto glass_rim = ui__rgba(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(48LL));
  BEN_TRACE_LINE(799);
  return ui__Popup(mx, static_cast<int64_t>(54LL), static_cast<int64_t>(268LL), ben::String("menu:close"), [&]() { auto _v0 = ui__Card(static_cast<int64_t>(6LL), static_cast<int64_t>(2LL), static_cast<int64_t>(268LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(12LL), glass_bg, glass_rim, ben::String("menu:panel"), [&]() { auto _v0 = ui__Column(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui_app___glass_menu_item(ben::String("New Playlist…"), ben::String("modal:new_playlist"), false, false, th), ui_app___glass_menu_item(ben::String("Import a Playlist…"), ben::String("modal:import"), false, false, th), ui_app___glass_menu_item(ben::String("Add Reddit Station…"), ben::String("modal:add_station"), false, false, th), ui__Divider(), ui_app___glass_menu_item(ben::String("Level Volume Between Songs"), ben::String("opt:leveling"), st.leveling, true, th), ui_app___glass_menu_item(ben::String("Hide Explicit Songs"), ben::String("opt:explicit"), st.hide_explicit, true, th), ui_app___glass_menu_item(ben::String("Prefer Music in YouTube"), ben::String("opt:prefer_music"), st.prefer_music, true, th), ui__Divider(), ui_app___glass_menu_item(ben::String("Shuffle"), ben::String("player:shuffle"), st.shuffle, true, th), ui_app___glass_menu_item(rep_lbl, ben::String("player:repeat"), (st.repeat_mode > static_cast<int64_t>(0LL)), true, th), ui_app___glass_menu_item(ben::String("Random Radio"), ben::String("player:radio"), st.radio_mode, true, th), ui_app___glass_menu_item(ben::String("Show Albums as a List"), ben::String("action:toggle_album_list"), st.album_list_mode, true, th), ui_app___glass_menu_item(ben::String("Mini Player"), ben::String("player:mini"), st.mini_mode, true, th), ui__Divider(), ui_app___glass_menu_item(ben::String("About Earshot"), ben::String("modal:about"), false, false, th), ui_app___glass_menu_item(ben::String("Quit Earshot"), ben::String("window:close"), false, false, th))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }()); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
}

El ui_app___build_modal(const AppState& st, const EarshotTheme& th) {
  BEN_TRACE_FN("ui_app___build_modal", "src/ui_app.ben", 822);
  BEN_TRACE_LINE(823);
  auto glass_bg = ui__rgba(static_cast<int64_t>(26LL), static_cast<int64_t>(28LL), static_cast<int64_t>(36LL), static_cast<int64_t>(236LL));
  BEN_TRACE_LINE(824);
  auto glass_rim = ui__rgba(static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(48LL));
  BEN_TRACE_LINE(825);
  if ((st.modal == ben::String("about"))) {
    return ui__Sheet([&]() { auto _v0 = ui__Card(static_cast<int64_t>(22LL), static_cast<int64_t>(12LL), static_cast<int64_t>(400LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), glass_bg, glass_rim, ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(12LL), static_cast<int64_t>(0LL), static_cast<int64_t>(40LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(36LL), static_cast<int64_t>(36LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String("brand:logo"), {}), ui__Column(static_cast<int64_t>(2LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(ben::String("Earshot"), static_cast<int64_t>(20LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("")), ui__Label(ben::String("Version 0.1.0 · Pure BenLang + BenUI"), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")))))), ui__WrapLabel(ben::String("Multi-source music player for Deezer charts, YouTube, Reddit radio, Bandcamp, SoundCloud, Mixcloud, and Internet Archive with local SQLite library."), static_cast<int64_t>(13LL), false, th.text_muted), ui__Row(static_cast<int64_t>(8LL), static_cast<int64_t>(0LL), static_cast<int64_t>(34LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui_app___pill_btn(ben::String("Close"), ben::String("modal:close"), true, th))))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
  }
  BEN_TRACE_LINE(842);
  auto title = ben::String("New playlist");
  BEN_TRACE_LINE(843);
  auto msg = ben::String("Enter a name for your new playlist.");
  BEN_TRACE_LINE(844);
  auto ph = ben::String("Playlist name");
  BEN_TRACE_LINE(845);
  auto accept_lbl = ben::String("Create");
  BEN_TRACE_LINE(846);
  if ((st.modal == ben::String("import"))) {
    title = ben::String("Import a playlist");
    msg = ben::String("Paste a YouTube, SoundCloud, or Bandcamp link.");
    ph = ben::String("https://…");
    accept_lbl = ben::String("Import");
  } else {
    if ((st.modal == ben::String("add_station"))) {
      title = ben::String("Add Reddit radio station");
      msg = ben::String("Type a subreddit name like r/vaporwave or shoegaze.");
      ph = ben::String("r/...");
      accept_lbl = ben::String("Add");
    }
  }
  BEN_TRACE_LINE(856);
  return ui__Sheet([&]() { auto _v0 = ui__Card(static_cast<int64_t>(22LL), static_cast<int64_t>(12LL), static_cast<int64_t>(420LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(14LL), glass_bg, glass_rim, ben::String(""), ben::make_arr_or_tup(ui__Label(title, static_cast<int64_t>(18LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("")), ui__WrapLabel(msg, static_cast<int64_t>(13LL), false, th.text_muted), ui__TextField(st.modal_input, ph, true, static_cast<int64_t>(376LL), ben::String("input:modal"), ben::String(""), static_cast<int64_t>(0LL)), ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(0LL), static_cast<int64_t>(34LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui_app___pill_btn(ben::String("Cancel"), ben::String("modal:close"), false, th), ui_app___pill_btn(accept_lbl, ben::String("modal:submit"), true, th))))); ben::Array<ben::decay_t<decltype(_v0)>> _a; _a.push_back(_v0); return _a; }());
}

El ui_app___build_mini(const AppState& st, const EarshotTheme& th) {
  BEN_TRACE_FN("ui_app___build_mini", "src/ui_app.ben", 869);
  BEN_TRACE_LINE(870);
  auto title = ben::String("Nothing playing");
  BEN_TRACE_LINE(871);
  auto artist = ben::String("Earshot mini player");
  BEN_TRACE_LINE(872);
  if (st.has_current) {
    title = st.current_track.title;
    artist = st.current_track.artist;
  }
  BEN_TRACE_LINE(875);
  auto play_ico = ben::String("play");
  BEN_TRACE_LINE(876);
  if (st.playing) {
    play_ico = ben::String("pause");
  }
  BEN_TRACE_LINE(878);
  return ui__Column(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), true, th.bg, ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(10LL), static_cast<int64_t>(12LL), static_cast<int64_t>(44LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), true, th.sidebar, ben::String("window:drag"), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String("brand:logo"), {}), ui__Label(ben::String("Earshot Mini"), static_cast<int64_t>(14LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), th.text, ben::String("")), ui_app___icon_btn(ben::String("expand"), ben::String("player:mini"), static_cast<int64_t>(28LL), th.surface), ui__ChromeButtons())), ui__Column(static_cast<int64_t>(16LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(96LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(96LL), static_cast<int64_t>(96LL), static_cast<int64_t>(0LL), static_cast<int64_t>(10LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String("player:cover"), {}), ui__Column(static_cast<int64_t>(4LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::make_arr_or_tup(ui__Label(title, static_cast<int64_t>(18LL), true, false, static_cast<int64_t>(0LL), static_cast<int64_t>(24LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text, ben::String("")), ui__Label(artist, static_cast<int64_t>(14LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(20LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_muted, ben::String("")), ui__Label((ben::String("From ") + ben::to_str(st.play_context)), static_cast<int64_t>(12LL), false, false, static_cast<int64_t>(0LL), static_cast<int64_t>(18LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), th.text_faint, ben::String("")))))), ui__Row(static_cast<int64_t>(16LL), static_cast<int64_t>(0LL), static_cast<int64_t>(48LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui__Spacer(static_cast<int64_t>(1LL)), ui_app___icon_btn(ben::String("previous"), ben::String("player:prev"), static_cast<int64_t>(36LL), th.surface), ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(44LL), static_cast<int64_t>(44LL), static_cast<int64_t>(0LL), static_cast<int64_t>(22LL), true, th.white, (ben::String("ico:") + ben::to_str(play_ico) + ben::String(":player:toggle")), {}), ui_app___icon_btn(ben::String("next"), ben::String("player:next"), static_cast<int64_t>(36LL), th.surface), ui__Spacer(static_cast<int64_t>(1LL))))))));
}

UiTree ui_app__build_tree(const AppState& st) {
  BEN_TRACE_FN("ui_app__build_tree", "src/ui_app.ben", 904);
  BEN_TRACE_LINE(905);
  auto th = theme__dark_theme();
  BEN_TRACE_LINE(906);
  if (st.mini_mode) {
    return ui__build(ui_app___build_mini(st, th), st.win_w, st.win_h);
  }
  BEN_TRACE_LINE(909);
  ben::Array<El> root_kids = ben::make_arr_or_tup(ui_app___build_topbar(st, th), ui__Row(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), false, Color{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL)}, ben::String(""), ben::make_arr_or_tup(ui_app___build_sidebar(st, th), ui_app___build_main_scroll(st, th))), ui_app___build_player_bar(st, th));
  BEN_TRACE_LINE(917);
  if (st.show_menu) {
    root_kids.push_back(ui_app___build_menu(st, th));
  }
  BEN_TRACE_LINE(919);
  if ((!st.modal.empty())) {
    root_kids.push_back(ui_app___build_modal(st, th));
  }
  BEN_TRACE_LINE(922);
  auto root = ui__Column(static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), static_cast<int64_t>(1LL), true, th.bg, root_kids);
  BEN_TRACE_LINE(923);
  return ui__build(root, st.win_w, st.win_h);
}

void ui_app___draw_era_overlay(int64_t c, const UiNode& n, const ben::String& hovered, const EarshotTheme& th) {
  BEN_TRACE_FN("ui_app___draw_era_overlay", "src/ui_app.ben", 927);
  BEN_TRACE_LINE(928);
  auto eid = ben::ben_slice(n.action, static_cast<int64_t>(4LL), static_cast<int64_t>(n.action.size()));
  BEN_TRACE_LINE(929);
  auto er = static_cast<int64_t>(122LL);
  BEN_TRACE_LINE(930);
  auto eg = static_cast<int64_t>(92LL);
  BEN_TRACE_LINE(931);
  auto eb = static_cast<int64_t>(255LL);
  BEN_TRACE_LINE(932);
  { auto __ben_iter = catalog__all_eras();
  for (const auto& e : __ben_iter) {
    if ((e.id == eid)) {
      er = e.r;
      eg = e.g;
      eb = e.b;
      break;
    }
  } }
  BEN_TRACE_LINE(938);
  auto base = ui__rgb(er, eg, eb);
  BEN_TRACE_LINE(939);
  auto c0 = theme__scale_color(base, static_cast<int64_t>(52LL), static_cast<int64_t>(100LL));
  BEN_TRACE_LINE(940);
  auto c1 = theme__scale_color(base, static_cast<int64_t>(30LL), static_cast<int64_t>(100LL));
  BEN_TRACE_LINE(941);
  if ((hovered == n.action)) {
    c0 = theme__scale_color(base, static_cast<int64_t>(66LL), static_cast<int64_t>(100LL));
    c1 = theme__scale_color(base, static_cast<int64_t>(40LL), static_cast<int64_t>(100LL));
  }
  BEN_TRACE_LINE(944);
  auto r = n.rect;
  BEN_TRACE_LINE(945);
  icons__draw_h_gradient_rect(c, r.x, r.y, r.w, r.h, static_cast<int64_t>(10LL), c0, c1);
  BEN_TRACE_LINE(946);
  ui__ui_draw_text(c, (r.x + static_cast<int64_t>(14LL)), (r.y + static_cast<int64_t>(14LL)), eid, static_cast<int64_t>(17LL), true, static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL));
  BEN_TRACE_LINE(947);
  ui__ui_draw_text(c, (r.x + static_cast<int64_t>(14LL)), (r.y + static_cast<int64_t>(42LL)), ben::String("Greatest hits"), static_cast<int64_t>(12LL), false, static_cast<int64_t>(220LL), static_cast<int64_t>(222LL), static_cast<int64_t>(232LL), static_cast<int64_t>(210LL));
}

void ui_app___draw_genre_overlay(int64_t c, const UiNode& n, const ben::String& hovered, const Rect& srect) {
  BEN_TRACE_FN("ui_app___draw_genre_overlay", "src/ui_app.ben", 949);
  BEN_TRACE_LINE(950);
  auto rest = ben::ben_slice(n.action, static_cast<int64_t>(6LL), static_cast<int64_t>(n.action.size()));
  BEN_TRACE_LINE(951);
  auto parts = ben::str_split(rest, ben::String(":"));
  BEN_TRACE_LINE(952);
  if ((__ben_field_or_len(parts) < static_cast<int64_t>(3LL))) {
    return;
  }
  BEN_TRACE_LINE(954);
  auto tidx = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<1>(parts))), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(955);
  auto gname = ben::get_idx<2>(parts);
  BEN_TRACE_LINE(956);
  auto base = theme__swatch_a(tidx);
  BEN_TRACE_LINE(957);
  auto c0 = theme__scale_color(base, static_cast<int64_t>(54LL), static_cast<int64_t>(100LL));
  BEN_TRACE_LINE(958);
  auto c1 = theme__scale_color(base, static_cast<int64_t>(32LL), static_cast<int64_t>(100LL));
  BEN_TRACE_LINE(959);
  if ((hovered == n.action)) {
    c0 = theme__scale_color(base, static_cast<int64_t>(68LL), static_cast<int64_t>(100LL));
    c1 = theme__scale_color(base, static_cast<int64_t>(42LL), static_cast<int64_t>(100LL));
  }
  BEN_TRACE_LINE(962);
  auto r = n.rect;
  BEN_TRACE_LINE(963);
  icons__draw_h_gradient_rect(c, r.x, r.y, r.w, r.h, static_cast<int64_t>(10LL), c0, c1);
  BEN_TRACE_LINE(964);
  icons__draw_tilted_badge(c, r.x, r.y, r.w, r.h, static_cast<int64_t>(10LL), gname, srect.x, srect.y, srect.w, srect.h);
  BEN_TRACE_LINE(965);
  ui__ui_draw_text(c, (r.x + static_cast<int64_t>(14LL)), (r.y + static_cast<int64_t>(16LL)), gname, static_cast<int64_t>(16LL), true, static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL));
}

void ui_app___draw_radio_overlay(int64_t c, const UiNode& n, const ben::String& hovered) {
  BEN_TRACE_FN("ui_app___draw_radio_overlay", "src/ui_app.ben", 967);
  BEN_TRACE_LINE(968);
  auto rest = ben::ben_slice(n.action, static_cast<int64_t>(6LL), static_cast<int64_t>(n.action.size()));
  BEN_TRACE_LINE(969);
  auto parts = ben::str_split(rest, ben::String(":"));
  BEN_TRACE_LINE(970);
  if ((__ben_field_or_len(parts) < static_cast<int64_t>(2LL))) {
    return;
  }
  BEN_TRACE_LINE(972);
  auto idx = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<0>(parts))), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(973);
  auto sub = ben::get_idx<1>(parts);
  BEN_TRACE_LINE(974);
  auto base = theme__swatch_a((idx + static_cast<int64_t>(5LL)));
  BEN_TRACE_LINE(975);
  auto c0 = theme__scale_color(base, static_cast<int64_t>(48LL), static_cast<int64_t>(100LL));
  BEN_TRACE_LINE(976);
  auto c1 = theme__scale_color(base, static_cast<int64_t>(26LL), static_cast<int64_t>(100LL));
  BEN_TRACE_LINE(977);
  if ((hovered == n.action)) {
    c0 = theme__scale_color(base, static_cast<int64_t>(62LL), static_cast<int64_t>(100LL));
    c1 = theme__scale_color(base, static_cast<int64_t>(35LL), static_cast<int64_t>(100LL));
  }
  BEN_TRACE_LINE(980);
  auto r = n.rect;
  BEN_TRACE_LINE(981);
  icons__draw_h_gradient_rect(c, r.x, r.y, r.w, r.h, static_cast<int64_t>(10LL), c0, c1);
  BEN_TRACE_LINE(982);
  ui__ui_draw_text(c, (r.x + static_cast<int64_t>(14LL)), (r.y + static_cast<int64_t>(14LL)), (ben::String("r/") + ben::to_str(sub)), static_cast<int64_t>(16LL), true, static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL));
  BEN_TRACE_LINE(983);
  auto about = ben::String("Music community");
  BEN_TRACE_LINE(984);
  { auto __ben_iter = catalog__all_radio_stations();
  for (const auto& rs : __ben_iter) {
    if ((rs.id == sub)) {
      about = rs.about;
      break;
    }
  } }
  BEN_TRACE_LINE(988);
  ui__ui_draw_text(c, (r.x + static_cast<int64_t>(14LL)), (r.y + static_cast<int64_t>(42LL)), about, static_cast<int64_t>(12LL), false, static_cast<int64_t>(220LL), static_cast<int64_t>(222LL), static_cast<int64_t>(232LL), static_cast<int64_t>(210LL));
}

void ui_app___draw_mix_overlay(int64_t c, const UiNode& n, const AppState& st, const ben::String& hovered, const Rect& srect) {
  BEN_TRACE_FN("ui_app___draw_mix_overlay", "src/ui_app.ben", 990);
  BEN_TRACE_LINE(991);
  auto rest = ben::ben_slice(n.action, static_cast<int64_t>(4LL), static_cast<int64_t>(n.action.size()));
  BEN_TRACE_LINE(992);
  auto parts = ben::str_split(rest, ben::String(":"));
  BEN_TRACE_LINE(993);
  if ((__ben_field_or_len(parts) < static_cast<int64_t>(2LL))) {
    return;
  }
  BEN_TRACE_LINE(995);
  auto idx = ben::or_else(([&](const ben::String& _s) -> ben::Option<int64_t> { char* _e = nullptr; long long _v = ::strtoll(_s.c_str(), &_e, 10); if (_e && _e != _s.c_str()) return ben::some(static_cast<int64_t>(_v)); return ben::None; }(ben::get_idx<0>(parts))), static_cast<int64_t>(0LL));
  BEN_TRACE_LINE(996);
  auto mid = ben::get_idx<1>(parts);
  BEN_TRACE_LINE(997);
  auto base = theme__swatch_a((idx + static_cast<int64_t>(1LL)));
  BEN_TRACE_LINE(998);
  auto c0 = theme__scale_color(base, static_cast<int64_t>(54LL), static_cast<int64_t>(100LL));
  BEN_TRACE_LINE(999);
  auto c1 = theme__scale_color(base, static_cast<int64_t>(30LL), static_cast<int64_t>(100LL));
  BEN_TRACE_LINE(1000);
  if ((hovered == n.action)) {
    c0 = theme__scale_color(base, static_cast<int64_t>(68LL), static_cast<int64_t>(100LL));
    c1 = theme__scale_color(base, static_cast<int64_t>(40LL), static_cast<int64_t>(100LL));
  }
  BEN_TRACE_LINE(1003);
  auto r = n.rect;
  BEN_TRACE_LINE(1004);
  icons__draw_h_gradient_rect(c, r.x, r.y, r.w, r.h, static_cast<int64_t>(10LL), c0, c1);
  BEN_TRACE_LINE(1005);
  icons__draw_tilted_badge(c, r.x, r.y, r.w, r.h, static_cast<int64_t>(10LL), mid, srect.x, srect.y, srect.w, srect.h);
  BEN_TRACE_LINE(1006);
  if ((mid == st.selected_mix_id)) {
    ui__ui_stroke_rect(c, r.x, r.y, r.w, r.h, static_cast<int64_t>(10LL), static_cast<int64_t>(242LL), static_cast<int64_t>(243LL), static_cast<int64_t>(247LL), static_cast<int64_t>(220LL));
  }
  BEN_TRACE_LINE(1008);
  auto title = mid;
  BEN_TRACE_LINE(1009);
  auto cnt_s = ben::String("");
  BEN_TRACE_LINE(1010);
  { auto __ben_iter = st.mixes;
  for (const auto& m : __ben_iter) {
    if ((m.id == mid)) {
      title = m.title;
      cnt_s = (ben::to_str(__ben_field_or_len(m.tracks)) + ben::String(" songs"));
      break;
    }
  } }
  BEN_TRACE_LINE(1015);
  ui__ui_draw_text(c, (r.x + static_cast<int64_t>(14LL)), (r.y + static_cast<int64_t>(16LL)), title, static_cast<int64_t>(16LL), true, static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL));
  BEN_TRACE_LINE(1016);
  ui__ui_draw_text(c, (r.x + static_cast<int64_t>(14LL)), (r.y + static_cast<int64_t>(44LL)), cnt_s, static_cast<int64_t>(12LL), false, static_cast<int64_t>(225LL), static_cast<int64_t>(228LL), static_cast<int64_t>(238LL), static_cast<int64_t>(220LL));
}

ben::String ui_app___nav_icon_for(const ben::String& act) {
  BEN_TRACE_FN("ui_app___nav_icon_for", "src/ui_app.ben", 1018);
  BEN_TRACE_LINE(1019);
  if ((act == ben::String("nav:home"))) {
    return ben::String("home");
  } else {
    if ((act == ben::String("nav:search"))) {
      return ben::String("search");
    } else {
      if ((act == ben::String("nav:trending"))) {
        return ben::String("trending");
      } else {
        if ((act == ben::String("nav:svc:youtube"))) {
          return ben::String("youtube");
        } else {
          if ((act == ben::String("nav:radio"))) {
            return ben::String("radio");
          } else {
            if ((act == ben::String("nav:bandcamp"))) {
              return ben::String("tag");
            } else {
              if ((act == ben::String("nav:svc:soundcloud"))) {
                return ben::String("cloud");
              } else {
                if ((act == ben::String("nav:svc:mixcloud"))) {
                  return ben::String("mix");
                } else {
                  if ((act == ben::String("nav:svc:archive"))) {
                    return ben::String("archive");
                  } else {
                    if ((act == ben::String("nav:queue"))) {
                      return ben::String("queue");
                    } else {
                      if ((act == ben::String("nav:albums"))) {
                        return ben::String("album");
                      } else {
                        if ((act == ben::String("nav:pl:liked"))) {
                          return ben::String("heart");
                        } else {
                          if ((act == ben::String("nav:history"))) {
                            return ben::String("history");
                          } else {
                            if (ben::str_starts_with(act, ben::String("nav:pl:"))) {
                              return ben::String("playlist");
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
  BEN_TRACE_LINE(1047);
  return ben::String("");
}

bool ui_app___is_nav_selected(const AppState& st, const ben::String& act) {
  BEN_TRACE_FN("ui_app___is_nav_selected", "src/ui_app.ben", 1049);
  BEN_TRACE_LINE(1050);
  if ((act == ben::String("nav:home"))) {
    return (st.page == ben::String("home"));
  } else {
    if ((act == ben::String("nav:search"))) {
      return (st.page == ben::String("search"));
    } else {
      if ((act == ben::String("nav:trending"))) {
        return (st.page == ben::String("trending"));
      } else {
        if ((act == ben::String("nav:radio"))) {
          return (st.page == ben::String("radio"));
        } else {
          if ((act == ben::String("nav:bandcamp"))) {
            return (st.page == ben::String("bandcamp"));
          } else {
            if ((act == ben::String("nav:queue"))) {
              return (st.page == ben::String("queue"));
            } else {
              if ((act == ben::String("nav:albums"))) {
                return (st.page == ben::String("albums"));
              } else {
                if ((act == ben::String("nav:history"))) {
                  return (st.page == ben::String("history"));
                } else {
                  if (ben::str_starts_with(act, ben::String("nav:svc:"))) {
                    return ((st.page == ben::String("service")) && (st.page_arg == ben::ben_slice(act, static_cast<int64_t>(8LL), static_cast<int64_t>(act.size()))));
                  } else {
                    if (ben::str_starts_with(act, ben::String("nav:pl:"))) {
                      return ((st.page == ben::String("playlist")) && (st.page_arg == ben::ben_slice(act, static_cast<int64_t>(7LL), static_cast<int64_t>(act.size()))));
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
  BEN_TRACE_LINE(1070);
  return false;
}

void ui_app__render_with_overlays(int64_t c, const UiTree& tree, const AppState& st, const ben::String& hovered) {
  BEN_TRACE_FN("ui_app__render_with_overlays", "src/ui_app.ben", 1072);
  BEN_TRACE_LINE(1073);
  ui__render_tree_hovered(c, tree, hovered);
  BEN_TRACE_LINE(1074);
  auto th = theme__dark_theme();
  BEN_TRACE_LINE(1077);
  auto has_scroll = false;
  BEN_TRACE_LINE(1078);
  auto srect = Rect{static_cast<int64_t>(0LL), static_cast<int64_t>(0LL), st.win_w, st.win_h};
  BEN_TRACE_LINE(1079);
  int64_t popup_id = (-static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(1080);
  int64_t sheet_id = (-static_cast<int64_t>(1LL));
  BEN_TRACE_LINE(1081);
  { auto __ben_iter = tree.nodes;
  for (const auto& n : __ben_iter) {
    if ((n.kind == ben::String("scroll"))) {
      has_scroll = true;
      srect = n.rect;
    } else {
      if ((n.kind == ben::String("popup"))) {
        popup_id = n.id;
      } else {
        if ((n.kind == ben::String("center"))) {
          sheet_id = n.id;
        }
      }
    }
  } }
  BEN_TRACE_LINE(1091);
  { auto __ben_iter = tree.nodes;
  for (const auto& n : __ben_iter) {
    auto r = n.rect;
    if (((r.w <= static_cast<int64_t>(0LL)) || (r.h <= static_cast<int64_t>(0LL)))) {
      continue;
    }
    if (((n.action == ben::String("input:search")) && (n.radius >= static_cast<int64_t>(15LL)))) {
      auto bcol = th.border;
      if (st.search_focused) {
        bcol = th.text;
      }
      ui__ui_stroke_rect(c, r.x, r.y, r.w, r.h, n.radius, bcol.r, bcol.g, bcol.b, static_cast<int64_t>(255LL));
      if (st.search_focused) {
        auto tw = ui__ui_measure_text(st.search_query, static_cast<int64_t>(14LL));
        auto cx = (((r.x + static_cast<int64_t>(38LL)) + tw) + static_cast<int64_t>(2LL));
        ui__ui_fill_rect(c, cx, (r.y + static_cast<int64_t>(10LL)), static_cast<int64_t>(2LL), (r.h - static_cast<int64_t>(20LL)), static_cast<int64_t>(1LL), th.accent.r, th.accent.g, th.accent.b, static_cast<int64_t>(255LL));
      }
    } else {
      if ((n.action == ben::String("brand:logo"))) {
        (void)(icons__draw_svg(c, ben::String("earshot-app"), r.x, r.y, r.w, th.white, true));
      } else {
        if (ben::str_starts_with(n.action, ben::String("nav:"))) {
          auto ico = ui_app___nav_icon_for(n.action);
          if ((!ico.empty())) {
            auto ic_col = th.text_muted;
            if (ui_app___is_nav_selected(st, n.action)) {
              ic_col = th.accent;
            } else {
              if ((hovered == n.action)) {
                ic_col = th.text;
              }
            }
            (void)(icons__draw_svg(c, ico, (r.x + static_cast<int64_t>(12LL)), (r.y + ((r.h - static_cast<int64_t>(18LL)) / static_cast<int64_t>(2LL))), static_cast<int64_t>(18LL), ic_col, false));
          }
        } else {
          if (ben::str_starts_with(n.action, ben::String("ico:"))) {
            if ((ben::contains_any(n.action, ben::String(":track:")) && has_scroll)) {
              continue;
            }
            auto rest = ben::ben_slice(n.action, static_cast<int64_t>(4LL), static_cast<int64_t>(n.action.size()));
            auto parts = ben::str_split(rest, ben::String(":"));
            if ((__ben_field_or_len(parts) >= static_cast<int64_t>(1LL))) {
              auto iname = ben::get_idx<0>(parts);
              auto isz = static_cast<int64_t>(17LL);
              if ((r.w >= static_cast<int64_t>(40LL))) {
                isz = static_cast<int64_t>(20LL);
              } else {
                if ((r.w <= static_cast<int64_t>(26LL))) {
                  isz = static_cast<int64_t>(14LL);
                }
              }
              auto ic_col = th.text_muted;
              if ((iname == ben::String("heart-filled"))) {
                ic_col = th.accent;
              } else {
                if (((iname == ben::String("play")) || (iname == ben::String("pause")))) {
                  if ((r.w >= static_cast<int64_t>(40LL))) {
                    ic_col = th.sidebar;
                  }
                } else {
                  if (((((hovered == n.action) || (ben::contains_any(n.action, ben::String("player:shuffle")) && st.shuffle)) || (ben::contains_any(n.action, ben::String("player:repeat")) && (st.repeat_mode > static_cast<int64_t>(0LL)))) || (ben::contains_any(n.action, ben::String("player:radio")) && st.radio_mode))) {
                    if (((((iname == ben::String("shuffle")) || (iname == ben::String("repeat"))) || (iname == ben::String("repeat-one"))) || (iname == ben::String("dice")))) {
                      ic_col = th.accent;
                    } else {
                      ic_col = th.text;
                    }
                  } else {
                    if ((((iname == ben::String("previous")) || (iname == ben::String("next"))) || (iname == ben::String("back")))) {
                      ic_col = th.text;
                    }
                  }
                }
              }
              auto ix = (r.x + ((r.w - isz) / static_cast<int64_t>(2LL)));
              auto iy = (r.y + ((r.h - isz) / static_cast<int64_t>(2LL)));
              (void)(icons__draw_svg(c, iname, ix, iy, isz, ic_col, false));
            }
          } else {
            if ((n.action == ben::String("player:cover"))) {
              auto seed = ben::String("earshot-default");
              if (st.has_current) {
                seed = st.current_track.key;
              }
              icons__draw_cover(c, r.x, r.y, r.w, r.h, static_cast<int64_t>(0LL), seed, ben::String("music"));
            } else {
              if ((n.action == ben::String("player:waveform"))) {
                icons__draw_waveform(c, r.x, r.y, r.w, r.h, st.playing, st.wave_tick, th);
              } else {
                if ((n.action == ben::String("player:seek"))) {
                  int64_t pct = static_cast<int64_t>(0LL);
                  if ((st.has_current && (st.current_track.duration > static_cast<int64_t>(0LL)))) {
                    pct = ((st.position_sec * static_cast<int64_t>(100LL)) / st.current_track.duration);
                  }
                  icons__draw_slider(c, r.x, r.y, r.w, r.h, pct, (hovered == ben::String("player:seek")), th);
                } else {
                  if ((n.action == ben::String("player:volume"))) {
                    auto vpct = st.volume_pct;
                    if (st.muted) {
                      vpct = static_cast<int64_t>(0LL);
                    }
                    icons__draw_slider(c, r.x, r.y, r.w, r.h, vpct, (hovered == ben::String("player:volume")), th);
                  }
                }
              }
            }
          }
        }
      }
    }
  } }
  BEN_TRACE_LINE(1162);
  if (has_scroll) {
    ui__ui_clip_set(c, srect.x, srect.y, srect.w, srect.h);
    { auto __ben_iter = tree.nodes;
    for (const auto& n : __ben_iter) {
      auto r = n.rect;
      if (((r.w <= static_cast<int64_t>(0LL)) || (r.h <= static_cast<int64_t>(0LL)))) {
        continue;
      }
      if ((((r.y + r.h) < srect.y) || (r.y > (srect.y + srect.h)))) {
        continue;
      }
      if (ben::str_starts_with(n.action, ben::String("era:"))) {
        ui_app___draw_era_overlay(c, n, hovered, th);
      } else {
        if (ben::str_starts_with(n.action, ben::String("genre:"))) {
          ui_app___draw_genre_overlay(c, n, hovered, srect);
        } else {
          if (ben::str_starts_with(n.action, ben::String("radio:"))) {
            ui_app___draw_radio_overlay(c, n, hovered);
          } else {
            if (ben::str_starts_with(n.action, ben::String("mix:"))) {
              ui_app___draw_mix_overlay(c, n, st, hovered, srect);
            } else {
              if (ben::str_starts_with(n.action, ben::String("trcover:"))) {
                auto parts = ben::str_split(n.action, ben::String(":"));
                auto seed = n.action;
                if ((__ben_field_or_len(parts) >= static_cast<int64_t>(3LL))) {
                  seed = ben::get_idx<2>(parts);
                }
                icons__draw_cover(c, r.x, r.y, r.w, r.h, static_cast<int64_t>(6LL), seed, ben::String("music"));
              } else {
                if (ben::str_starts_with(n.action, ben::String("albcover:"))) {
                  icons__draw_cover(c, r.x, r.y, r.w, r.h, static_cast<int64_t>(8LL), n.action, ben::String("album"));
                } else {
                  if ((ben::str_starts_with(n.action, ben::String("ico:")) && ben::contains_any(n.action, ben::String(":track:")))) {
                    auto rest = ben::ben_slice(n.action, static_cast<int64_t>(4LL), static_cast<int64_t>(n.action.size()));
                    auto parts = ben::str_split(rest, ben::String(":"));
                    if ((__ben_field_or_len(parts) >= static_cast<int64_t>(1LL))) {
                      auto iname = ben::get_idx<0>(parts);
                      auto ic_col = th.text_muted;
                      if ((iname == ben::String("heart-filled"))) {
                        ic_col = th.accent;
                      } else {
                        if ((hovered == n.action)) {
                          ic_col = th.text;
                        }
                      }
                      (void)(icons__draw_svg(c, iname, (r.x + ((r.w - static_cast<int64_t>(14LL)) / static_cast<int64_t>(2LL))), (r.y + ((r.h - static_cast<int64_t>(14LL)) / static_cast<int64_t>(2LL))), static_cast<int64_t>(14LL), ic_col, false));
                    }
                  }
                }
              }
            }
          }
        }
      }
    } }
    ui__ui_clip_clear(c);
  }
  BEN_TRACE_LINE(1200);
  if ((!st.mini_mode)) {
    ui__ui_draw_line(c, static_cast<int64_t>(0LL), static_cast<int64_t>(55LL), st.win_w, static_cast<int64_t>(55LL), th.border.r, th.border.g, th.border.b, static_cast<int64_t>(255LL));
    ui__ui_draw_line(c, static_cast<int64_t>(0LL), (st.win_h - static_cast<int64_t>(92LL)), st.win_w, (st.win_h - static_cast<int64_t>(92LL)), th.border.r, th.border.g, th.border.b, static_cast<int64_t>(255LL));
  }
  BEN_TRACE_LINE(1205);
  if ((popup_id >= static_cast<int64_t>(0LL))) {
    { auto __ben_iter = tree.nodes;
    for (const auto& n : __ben_iter) {
      if ((n.action == ben::String("menu:panel"))) {
        auto pr = n.rect;
        if (((pr.w > static_cast<int64_t>(0LL)) && (pr.h > static_cast<int64_t>(0LL)))) {
          ui__ui_fill_shadow(c, pr.x, pr.y, pr.w, pr.h, static_cast<int64_t>(12LL), static_cast<int64_t>(18LL), static_cast<int64_t>(125LL));
          ui__ui_fill_rect(c, (pr.x + static_cast<int64_t>(12LL)), (pr.y + static_cast<int64_t>(1LL)), (pr.w - static_cast<int64_t>(24LL)), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(55LL));
        }
        break;
      }
    } }
    ui__ui_render_node(c, tree, popup_id);
    { auto __ben_iter = tree.nodes;
    for (const auto& n : __ben_iter) {
      if ((n.action == ben::String("menu:panel"))) {
        auto pr = n.rect;
        if (((pr.w > static_cast<int64_t>(0LL)) && (pr.h > static_cast<int64_t>(0LL)))) {
          ui__ui_fill_rect(c, (pr.x + static_cast<int64_t>(12LL)), (pr.y + static_cast<int64_t>(1LL)), (pr.w - static_cast<int64_t>(24LL)), static_cast<int64_t>(1LL), static_cast<int64_t>(0LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(48LL));
        }
        break;
      }
    } }
    if ((!hovered.empty())) {
      { auto __ben_iter = tree.nodes;
      for (const auto& n : __ben_iter) {
        if ((((n.id > popup_id) && (n.action == hovered)) && (n.action != ben::String("menu:panel")))) {
          auto rr = n.rect;
          if (((rr.w > static_cast<int64_t>(0LL)) && (rr.h > static_cast<int64_t>(0LL)))) {
            ui__ui_fill_rect(c, rr.x, rr.y, rr.w, rr.h, static_cast<int64_t>(7LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(255LL), static_cast<int64_t>(24LL));
          }
          break;
        }
      } }
    }
  }
  BEN_TRACE_LINE(1227);
  if ((sheet_id >= static_cast<int64_t>(0LL))) {
    ui__ui_render_node(c, tree, sheet_id);
    { auto __ben_iter = tree.nodes;
    for (const auto& n : __ben_iter) {
      if (((n.id > sheet_id) && (n.action == ben::String("brand:logo")))) {
        auto rr = n.rect;
        if (((rr.w > static_cast<int64_t>(0LL)) && (rr.h > static_cast<int64_t>(0LL)))) {
          (void)(icons__draw_svg(c, ben::String("earshot-app"), rr.x, rr.y, rr.w, th.white, true));
        }
      }
    } }
  }
}

