#include "core/lv_obj.h"
#include "misc/lv_color.h"
#include "flashlight.h"
#include "gui.h"

static void gui_flashlight_return_cb(lv_event_t * e)
{
    gui_screen_transition(0, 0, LV_SCR_LOAD_ANIM_FADE_IN); // Maybe turn off fade in, we'll see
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

    return flashlight;
}
