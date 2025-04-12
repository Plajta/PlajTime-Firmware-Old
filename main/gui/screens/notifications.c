#include "core/lv_obj.h"
#include "misc/lv_color.h"
#include "misc/lv_types.h"
#include "widgets/label/lv_label.h"
#include "esp_log.h"

lv_obj_t* create_notification_widget(lv_obj_t* parent, const char* title, const char* content, const char* datetime) {
    // Create main container
    lv_obj_t* notif_cont = lv_obj_create(parent);
    lv_obj_set_size(notif_cont, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_style_pad_all(notif_cont, 10, 0);
    lv_obj_set_style_pad_row(notif_cont, 6, 0); // controls vertical gap between children
    lv_obj_set_style_radius(notif_cont, 12, 0);
    lv_obj_set_style_bg_color(notif_cont, lv_color_hex(0x333333), 0);
    lv_obj_set_style_text_color(notif_cont, lv_color_white(), 0);
    lv_obj_set_flex_flow(notif_cont, LV_FLEX_FLOW_COLUMN);

    // Horizontal row container for title, icon and datetime
    lv_obj_t* title_row = lv_obj_create(notif_cont);
    lv_obj_set_size(title_row, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_style_pad_all(title_row, 0, 0);
    lv_obj_set_style_pad_gap(title_row, 12, 0);
    lv_obj_set_style_bg_opa(title_row, LV_OPA_TRANSP, 0); // Transparent background
    lv_obj_set_style_border_width(title_row, 0, 0);
    lv_obj_set_flex_flow(title_row, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(title_row, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER);

    // Icon label
    lv_obj_t* icon_label = lv_label_create(title_row);
    lv_label_set_text(icon_label, LV_SYMBOL_EYE_CLOSE);
    lv_obj_set_style_text_font(icon_label, &lv_font_montserrat_26, 0); // Adjust font size as needed
    lv_obj_set_style_text_color(icon_label, lv_color_hex(0xffffff), 0);
    // lv_obj_set_style_pad_right(icon_label, 2, 0); // Spacing between icon and title row

    // Title label
    lv_obj_t* title_label = lv_label_create(title_row);
    lv_label_set_text(title_label, title);
    lv_obj_set_style_text_font(title_label, &lv_font_montserrat_26, 0);
    lv_obj_set_style_text_color(title_label, lv_color_hex(0xbf62de), 0);

    // Spacer to push date/time to the right
    lv_obj_t* spacer = lv_obj_create(title_row);
    lv_obj_set_size(spacer, LV_SIZE_CONTENT, 1);
    lv_obj_set_flex_grow(spacer, 1);
    lv_obj_set_style_bg_opa(spacer, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(spacer, 0, 0);

    // DateTime label
    lv_obj_t* datetime_label = lv_label_create(title_row);
    lv_label_set_text(datetime_label, datetime);
    lv_obj_set_style_text_font(datetime_label, &lv_font_montserrat_16, 0);
    lv_obj_set_style_text_color(datetime_label, lv_color_hex(0xaaaaaa), 0);

    // Content label
    lv_obj_t* content_label = lv_label_create(notif_cont);
    lv_label_set_text(content_label, content);
    lv_label_set_long_mode(content_label, LV_LABEL_LONG_MODE_WRAP);
    lv_obj_set_width(content_label, lv_pct(90));
    lv_obj_set_style_text_font(content_label, &lv_font_montserrat_26, 0);

    return notif_cont;
}

static void scroll_event_cb(lv_event_t * e)
{
    lv_obj_t * cont = lv_event_get_target(e);

    lv_area_t cont_a;
    lv_obj_get_coords(cont, &cont_a);
    int32_t cont_y_center = lv_area_get_height(&cont_a) / 2;

    // int32_t scroll_y = lv_obj_get_scroll_y(cont);

    int32_t child_cnt = (int32_t)lv_obj_get_child_count(cont);
    for (int i = 0; i < child_cnt; i++) {
        lv_obj_t * child = lv_obj_get_child(cont, i);

        lv_area_t child_a;
        lv_obj_get_coords(child, &child_a);

        int32_t child_y_center = child_a.y1 + lv_area_get_height(&child_a) / 2;

        int32_t diff_y = LV_ABS(child_y_center - cont_y_center);

        lv_opa_t opa = (lv_opa_t)lv_map(diff_y, cont_y_center, 0, 100, LV_OPA_COVER);
        lv_obj_set_style_opa(child, opa, 0);

        uint8_t pct = (lv_opa_t)lv_map(diff_y, cont_y_center, 0, 80, 100);
        lv_obj_set_width(child, lv_pct(pct));
    }
}

lv_obj_t* gui_notifications_init(void){
    lv_obj_t * shade = lv_obj_create(NULL);
    lv_obj_set_size(shade, 466, 466);
    lv_obj_center(shade);
    lv_obj_set_flex_flow(shade, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(shade, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_add_event_cb(shade, scroll_event_cb, LV_EVENT_SCROLL, NULL);
    lv_obj_set_style_radius(shade, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_pad_hor(shade, 20, LV_PART_MAIN);
    // lv_obj_set_style_clip_corner(shade, true, 0);
    lv_obj_set_scroll_dir(shade, LV_DIR_VER);
    lv_obj_set_scroll_snap_y(shade, LV_SCROLL_SNAP_CENTER);
    lv_obj_set_scrollbar_mode(shade, LV_SCROLLBAR_MODE_OFF);
    lv_obj_set_style_bg_color(shade, lv_color_hex(0x212121), LV_PART_MAIN);

    for(uint8_t i = 0; i < 10; i++) {
        create_notification_widget(shade, "App", "Test notification pleas e work plis", "RIGHT NOW!!");
    }

    lv_obj_scroll_to_view(lv_obj_get_child(shade, 0), LV_ANIM_OFF);

    return shade;
}
