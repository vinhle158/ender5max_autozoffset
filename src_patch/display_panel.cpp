#include "display_panel.h"
#include "config.h"
#include "guppyscreen.h"
#include "spdlog/spdlog.h"

#include <algorithm>
#include <string>

LV_IMG_DECLARE(back);
LV_IMG_DECLARE(home);

std::vector<lv_obj_t *> DisplayPanel::registered_icons;
int DisplayPanel::current_icon_pct = -1;
int DisplayPanel::current_font_px = -1;

static const char *font_map[] = {"8", "10", "12", "14", ""};
static const int font_sizes[] = {8, 10, 12, 14};

void DisplayPanel::register_icon(lv_obj_t *img) {
  if (img == NULL) return;
  registered_icons.push_back(img);
  lv_img_set_zoom(img, get_icon_zoom());
}

void DisplayPanel::unregister_icon(lv_obj_t *img) {
  registered_icons.erase(
      std::remove(registered_icons.begin(), registered_icons.end(), img),
      registered_icons.end());
}

int DisplayPanel::get_icon_scale_pct() {
  if (current_icon_pct < 0) {
    Config *conf = Config::get_instance();
    auto v = conf->get_json("/icon_scale");
    if (!v.is_null()) {
      current_icon_pct = std::max(40, std::min(100, v.template get<int>()));
    } else {
#ifdef ZBOLT
      current_icon_pct = 72; // 64px * 72% ~= 46px
#else
      current_icon_pct = 100;
#endif
    }
  }
  return current_icon_pct;
}

uint16_t DisplayPanel::get_icon_zoom() {
  return (uint16_t)((get_icon_scale_pct() * 256) / 100);
}

void DisplayPanel::apply_icon_scale(int pct) {
  current_icon_pct = std::max(40, std::min(100, pct));
  uint16_t zoom = (uint16_t)((current_icon_pct * 256) / 100);
  for (auto *img : registered_icons) {
    if (img != NULL && lv_obj_is_valid(img)) {
      lv_img_set_zoom(img, zoom);
      lv_obj_t *parent = lv_obj_get_parent(img);
      if (parent != NULL) {
        lv_obj_mark_layout_as_dirty(parent);
      }
    }
  }
  lv_obj_mark_layout_as_dirty(lv_scr_act());
  Config *conf = Config::get_instance();
  conf->set<int>("/icon_scale", current_icon_pct);
  conf->save();
}

const lv_font_t *DisplayPanel::get_font_for_size(int px) {
  switch (px) {
    case 8: return &lv_font_montserrat_8;
    case 10: return &lv_font_montserrat_10;
    case 12: return &lv_font_montserrat_12;
    case 14: return &lv_font_montserrat_14;
    default: return &lv_font_montserrat_10;
  }
}

int DisplayPanel::get_font_size() {
  if (current_font_px < 0) {
    Config *conf = Config::get_instance();
    auto v = conf->get_json("/font_size");
    if (!v.is_null()) {
      current_font_px = v.template get<int>();
    } else {
      current_font_px = 10;
    }
  }
  return current_font_px;
}

void DisplayPanel::apply_font_size(int px) {
  current_font_px = px;
  const lv_font_t *font = get_font_for_size(px);
  lv_theme_t *th = lv_disp_get_theme(NULL);
  if (th != NULL) {
    th->font_small = font;
    th->font_normal = font;
    th->font_large = font;
    if (th->parent != NULL) {
      th->parent->font_small = font;
      th->parent->font_normal = font;
      th->parent->font_large = font;
    }
  }
  lv_obj_set_style_text_font(lv_scr_act(), font, 0);
  lv_obj_report_style_change(NULL);
  lv_obj_mark_layout_as_dirty(lv_scr_act());

  Config *conf = Config::get_instance();
  conf->set<int>("/font_size", current_font_px);
  conf->save();
}

DisplayPanel::DisplayPanel()
  : cont(lv_obj_create(lv_scr_act()))
  , icon_label(lv_label_create(cont))
  , icon_slider(lv_slider_create(cont))
  , icon_minus_btn(lv_btn_create(cont))
  , icon_plus_btn(lv_btn_create(cont))
  , font_label(lv_label_create(cont))
  , font_btnm(lv_btnmatrix_create(cont))
  , preview_cont(lv_obj_create(cont))
  , preview_img(lv_img_create(preview_cont))
  , preview_text(lv_label_create(preview_cont))
  , back_btn(cont, &back, "Back", &DisplayPanel::_handle_callback, this)
{
  lv_obj_move_background(cont);
  lv_obj_clear_flag(cont, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_size(cont, LV_PCT(100), LV_PCT(100));
  lv_obj_set_style_pad_all(cont, 8, 0);

  // Title / Icon Size row
  lv_obj_set_pos(icon_label, 8, 6);
  lv_slider_set_range(icon_slider, 40, 100);
  lv_slider_set_value(icon_slider, get_icon_scale_pct(), LV_ANIM_OFF);
  lv_obj_set_size(icon_slider, 220, 14);
  lv_obj_set_pos(icon_slider, 65, 34);
  lv_obj_add_event_cb(icon_slider, &DisplayPanel::_handle_callback, LV_EVENT_VALUE_CHANGED, this);

  lv_obj_set_size(icon_minus_btn, 36, 28);
  lv_obj_set_pos(icon_minus_btn, 10, 27);
  lv_obj_t *mlbl = lv_label_create(icon_minus_btn);
  lv_label_set_text(mlbl, "-");
  lv_obj_center(mlbl);
  lv_obj_add_event_cb(icon_minus_btn, &DisplayPanel::_handle_callback, LV_EVENT_CLICKED, this);

  lv_obj_set_size(icon_plus_btn, 36, 28);
  lv_obj_set_pos(icon_plus_btn, 305, 27);
  lv_obj_t *plbl = lv_label_create(icon_plus_btn);
  lv_label_set_text(plbl, "+");
  lv_obj_center(plbl);
  lv_obj_add_event_cb(icon_plus_btn, &DisplayPanel::_handle_callback, LV_EVENT_CLICKED, this);

  // Font Size row
  lv_obj_set_pos(font_label, 8, 72);
  lv_btnmatrix_set_map(font_btnm, font_map);
  lv_btnmatrix_set_btn_ctrl_all(font_btnm, LV_BTNMATRIX_CTRL_CHECKABLE);
  lv_btnmatrix_set_one_checked(font_btnm, true);
  lv_obj_set_size(font_btnm, 330, 38);
  lv_obj_set_pos(font_btnm, 10, 96);
  lv_obj_set_style_pad_all(font_btnm, 3, 0);
  lv_obj_add_event_cb(font_btnm, &DisplayPanel::_handle_callback, LV_EVENT_VALUE_CHANGED, this);

  int cur_f = get_font_size();
  for (int i = 0; i < 4; i++) {
    if (font_sizes[i] == cur_f) {
      lv_btnmatrix_set_btn_ctrl(font_btnm, i, LV_BTNMATRIX_CTRL_CHECKED);
      break;
    }
  }

  // Live preview box
  lv_obj_set_size(preview_cont, 330, 88);
  lv_obj_set_pos(preview_cont, 10, 148);
  lv_obj_clear_flag(preview_cont, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_flex_flow(preview_cont, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(preview_cont, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  lv_obj_set_style_pad_column(preview_cont, 12, 0);
  lv_obj_set_style_border_width(preview_cont, 1, 0);
  lv_obj_set_style_border_color(preview_cont, lv_palette_darken(LV_PALETTE_GREY, 1), 0);

  lv_img_set_src(preview_img, &home);
  register_icon(preview_img);
  lv_label_set_text(preview_text, "Extruder 205 / 210\nPreview Text");

  // Back button bottom-right
  lv_obj_add_flag(back_btn.get_container(), LV_OBJ_FLAG_FLOATING);
  lv_obj_align(back_btn.get_container(), LV_ALIGN_BOTTOM_RIGHT, -6, -6);

  update_ui_labels();
}

DisplayPanel::~DisplayPanel() {
  unregister_icon(preview_img);
  if (cont != NULL) {
    lv_obj_del(cont);
    cont = NULL;
  }
}

void DisplayPanel::update_ui_labels() {
  std::string ilbl = "Icon Size: " + std::to_string(get_icon_scale_pct()) + "%";
  lv_label_set_text(icon_label, ilbl.c_str());

  std::string flbl = "Text Size: " + std::to_string(get_font_size()) + " px";
  lv_label_set_text(font_label, flbl.c_str());
}

void DisplayPanel::foreground() {
  lv_slider_set_value(icon_slider, get_icon_scale_pct(), LV_ANIM_OFF);
  update_ui_labels();
  lv_obj_move_foreground(cont);
}

void DisplayPanel::background() {
  lv_obj_move_background(cont);
}

void DisplayPanel::handle_callback(lv_event_t *event) {
  lv_event_code_t code = lv_event_get_code(event);
  lv_obj_t *target = lv_event_get_target(event);

  if (code == LV_EVENT_CLICKED) {
    if (target == back_btn.get_container()) {
      background();
      return;
    }
    if (target == icon_minus_btn) {
      int v = std::max(40, get_icon_scale_pct() - 5);
      lv_slider_set_value(icon_slider, v, LV_ANIM_OFF);
      apply_icon_scale(v);
      update_ui_labels();
      return;
    }
    if (target == icon_plus_btn) {
      int v = std::min(100, get_icon_scale_pct() + 5);
      lv_slider_set_value(icon_slider, v, LV_ANIM_OFF);
      apply_icon_scale(v);
      update_ui_labels();
      return;
    }
  } else if (code == LV_EVENT_VALUE_CHANGED) {
    if (target == icon_slider) {
      int v = lv_slider_get_value(icon_slider);
      apply_icon_scale(v);
      update_ui_labels();
      return;
    }
    if (target == font_btnm) {
      uint16_t idx = lv_btnmatrix_get_selected_btn(font_btnm);
      if (idx < 4) {
        apply_font_size(font_sizes[idx]);
        update_ui_labels();
      }
      return;
    }
  }
}
