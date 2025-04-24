#include "control.h"
#include "bluetooth.h"
#include "core/lv_obj.h"
#include "core/lv_obj_style_gen.h"
#include "esp_log.h"
#include "misc/lv_event.h"
#include "misc/lv_types.h"
#include "widgets/label/lv_label.h"
#include "widgets/button/lv_button.h"
#include "widgets/slider/lv_slider.h"
#include "plajtime_icons.h"
#include "flashlight.h"
#include "board.h"

lv_obj_t* brightness_slider;
bool ble_enabled = true;

static void gui_control_brightness_slider_cb(lv_event_t * e)
{
    lv_obj_t * slider = lv_event_get_target_obj(e);

    uint8_t brightness = (int)lv_slider_get_value(slider);

    // Don't allow the user to set brightness to 0
    // Also the math is pretty :)
    brightness = 55 + (2 * brightness);

    display_set_brightness(brightness);
}

static void gui_control_brightness_set_cb(lv_event_t * e)
{
    uint8_t brightness;
    display_get_brightness(&brightness);

    brightness = (brightness - 55) / 2; // Display brightness in percent

    lv_slider_set_value(brightness_slider, brightness, LV_ANIM_OFF);
}

static void gui_control_ble_toggle_cb(lv_event_t * e)
{
    lv_obj_t * toggle = lv_event_get_target_obj(e);
    bool checked = lv_obj_has_state(toggle, LV_STATE_CHECKED);

    ble_enabled = checked;
    if (ble_enabled) {
        ble_init();
    } else {
        ble_deinit();
    }
}

static void gui_control_flashlight_cb(lv_event_t * e)
{
    lv_obj_t* flashlight = gui_flashlight_init();
    lv_screen_load(flashlight);
}

lv_obj_t* gui_control_add_slider(lv_obj_t* parent, lv_event_cb_t event_cb)
{
    static lv_style_t style_main;
    static lv_style_t style_indicator;
    static lv_style_t style_knob;
    lv_style_init(&style_main);
    // lv_style_set_bg_opa(&style_main, LV_OPA_COVER);
    lv_style_set_bg_color(&style_main, lv_color_hex(0xff593b61));
    // lv_style_set_radius(&style_main, LV_RADIUS_CIRCLE);
    // lv_style_set_pad_ver(&style_main, -2); /*Makes the indicator larger*/

    lv_style_init(&style_indicator);
    lv_style_set_bg_color(&style_indicator, lv_color_hex(0xff7c5186));

    lv_style_init(&style_knob);
    lv_style_set_bg_color(&style_knob, lv_color_hex(0xff6d3782));

    lv_obj_t * slider = lv_slider_create(parent);
    lv_obj_set_size(slider, 280, 25);
    //lv_obj_set_style_pad_all(slider, 2, 0);
    lv_obj_set_style_margin_hor(slider, 40, 0);
    lv_obj_set_style_margin_ver(slider, 40, 0);

    lv_obj_add_style(slider, &style_main, LV_PART_MAIN);
    lv_obj_add_style(slider, &style_indicator, LV_PART_INDICATOR);
    lv_obj_add_style(slider, &style_knob, LV_PART_KNOB);

    if (event_cb != NULL){
        lv_obj_add_event_cb(slider, event_cb, LV_EVENT_VALUE_CHANGED, NULL);
    }

    return slider;
}

lv_obj_t* gui_control_add_toggle(lv_obj_t* parent, lv_event_cb_t event_cb)
{
    lv_obj_t * button = lv_button_create(parent);
    lv_obj_remove_style_all(button);
    lv_obj_set_size(button, 102, 102);
    if (event_cb != NULL){
        lv_obj_add_event_cb(button, event_cb, LV_EVENT_VALUE_CHANGED, NULL);
    }

    lv_obj_set_style_bg_color(button, lv_color_hex(0xffffffff), 0);
    lv_obj_set_style_bg_opa(button, 46, 0);
    lv_obj_set_style_radius(button, 50, 0);
    lv_obj_set_style_bg_color(button, lv_color_hex(0xff7c5186), LV_STATE_CHECKED);
    lv_obj_set_style_bg_opa(button, 255, LV_STATE_CHECKED);
    lv_obj_set_style_text_color(button, lv_palette_lighten(LV_PALETTE_GREY, 1), 0);
    lv_obj_add_flag(button, LV_OBJ_FLAG_CHECKABLE);

    return button;
}

lv_obj_t* gui_control_add_button(lv_obj_t* parent, lv_event_cb_t event_cb)
{
    lv_obj_t * button = lv_button_create(parent);
    lv_obj_remove_style_all(button);
    lv_obj_set_size(button, 102, 102);
    if (event_cb != NULL){
        lv_obj_add_event_cb(button, event_cb, LV_EVENT_RELEASED, NULL);
    }

    lv_obj_set_style_bg_color(button, lv_color_hex(0xffffffff), 0);
    lv_obj_set_style_bg_opa(button, 46, 0);
    lv_obj_set_style_radius(button, 50, 0);
    lv_obj_set_style_bg_color(button, lv_color_hex(0xff7c5186), LV_STATE_PRESSED);
    lv_obj_set_style_bg_opa(button, 255, LV_STATE_PRESSED);
    lv_obj_set_style_text_color(button, lv_palette_lighten(LV_PALETTE_GREY, 1), 0);

    return button;
}

lv_obj_t* gui_control_add_label(lv_obj_t* parent, const char* text, const lv_font_t* font)
{
    lv_obj_t * label = lv_label_create(parent);
    lv_obj_set_style_text_font(label, font, 0);
    lv_label_set_text(label, text);
    lv_obj_center(label);

    return label;
}

lv_obj_t* gui_control_init(void)
{
    // Parent container
    lv_obj_t* control = lv_obj_create(NULL);
    lv_obj_set_size(control, 466, 466);
    lv_obj_center(control);
    lv_obj_remove_flag(control, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_scrollbar_mode(control, LV_SCROLLBAR_MODE_OFF);
    lv_obj_set_style_bg_color(control, lv_color_hex(0x212121), LV_PART_MAIN);

    // Outer container to stack rows
    lv_obj_t* outer_cont = lv_obj_create(control);
    lv_obj_remove_style_all(outer_cont);
    lv_obj_set_size(outer_cont, 345, LV_SIZE_CONTENT);
    lv_obj_center(outer_cont);  // center in parent

    lv_obj_set_style_pad_row(outer_cont, 12, LV_PART_MAIN);

    lv_obj_set_flex_flow(outer_cont, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(outer_cont, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    for(uint8_t i = 0; i < GUI_CONTROL_N_ROWS; i++) {
        lv_obj_t* row = lv_obj_create(outer_cont);
        lv_obj_remove_style_all(row);
        lv_obj_set_size(row, 345, LV_SIZE_CONTENT);  // Width same as outer_cont
        lv_obj_remove_flag(row, LV_OBJ_FLAG_SCROLLABLE);
        lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW);
        lv_obj_set_flex_align(row, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
        lv_obj_set_style_bg_color(row, lv_color_hex(0x333333), LV_PART_MAIN);
        lv_obj_set_style_pad_column(row, 12, LV_PART_MAIN);

        gui_control_rows[i] = row;
    }

    brightness_slider = gui_control_add_slider(gui_control_rows[0], gui_control_brightness_slider_cb);
    lv_obj_t* ble_toggle = gui_control_add_toggle(gui_control_rows[1], gui_control_ble_toggle_cb);
    gui_control_add_label(ble_toggle, PLAJTIME_BLE, &plajtime_icons);
    if(ble_enabled) {
        lv_obj_add_state(ble_toggle, LV_STATE_CHECKED);
    }
    lv_obj_t* flash_toggle = gui_control_add_button(gui_control_rows[1], gui_control_flashlight_cb);
    gui_control_add_label(flash_toggle, PLAJTIME_FLASHLIGHT, &plajtime_icons);

    lv_obj_add_event_cb(control, gui_control_brightness_set_cb, LV_EVENT_SCREEN_LOADED, NULL);

    return control;
}
