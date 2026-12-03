#ifndef __DISPLAY_PANEL_H__
#define __DISPLAY_PANEL_H__

#include "button_container.h"
#include "lvgl/lvgl.h"

#include <vector>

class DisplayPanel {
 public:
  DisplayPanel();
  ~DisplayPanel();

  void foreground();
  void background();

  static void register_icon(lv_obj_t *img);
  static void unregister_icon(lv_obj_t *img);
  static uint16_t get_icon_zoom();
  static int get_icon_scale_pct();
  static void apply_icon_scale(int pct);

  static const lv_font_t *get_font_for_size(int px);
  static int get_font_size();
  static void apply_font_size(int px);

  static void _handle_callback(lv_event_t *event) {
    DisplayPanel *panel = (DisplayPanel *)event->user_data;
    panel->handle_callback(event);
  }

 private:
  void handle_callback(lv_event_t *event);
  void update_ui_labels();

  lv_obj_t *cont;
  lv_obj_t *icon_label;
  lv_obj_t *icon_slider;
  lv_obj_t *icon_minus_btn;
  lv_obj_t *icon_plus_btn;
  lv_obj_t *font_label;
  lv_obj_t *font_btnm;
  lv_obj_t *preview_cont;
  lv_obj_t *preview_img;
  lv_obj_t *preview_text;
  ButtonContainer back_btn;

  static std::vector<lv_obj_t *> registered_icons;
  static int current_icon_pct;
  static int current_font_px;
};

#endif // __DISPLAY_PANEL_H__
