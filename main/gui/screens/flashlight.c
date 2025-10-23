#include "core/lv_obj.h"
#include "misc/lv_color.h"
#include "flashlight.h"
#include "board.h"
#include "gui.h"

uint8_t preflashlight_brightness;

static void gui_flashlight_unload_cb(lv_event_t * e)
{
    display_set_brightness(preflashlight_brightness);
}

static void gui_flashlight_return_cb(lv_event_t * e)
{
    gui_screen_transition(0, 0, LV_SCREEN_LOAD_ANIM_FADE_IN); // Maybe turn off fade in, we'll see
}

lv_obj_t* gui_flashlight_init(void)
{
    lv_obj_t* flashlight = lv_obj_create(NULL);
    lv_obj_set_size(flashlight, 466, 466);
    lv_obj_center(flashlight);
    lv_obj_remove_flag(flashlight, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_scrollbar_mode(flashlight, LV_SCROLLBAR_MODE_OFF);
    lv_obj_set_style_bg_color(flashlight, lv_color_white(), LV_PART_MAIN);

    lv_obj_add_event_cb(flashlight, gui_flashlight_return_cb, LV_EVENT_RELEASED, NULL);
    lv_obj_add_event_cb(flashlight, gui_flashlight_unload_cb, LV_EVENT_SCREEN_UNLOAD_START, NULL);

    display_get_brightness(&preflashlight_brightness);

    display_set_brightness(255); // Maximum brightness

    return flashlight;
}
