#include "include/settings.h"
#include "styles.h"
#include "screens.h"
#include <src/core/lv_obj_event.h>
#include <src/widgets/button/lv_button.h>

lv_obj_t* pt_screen_setting(void){
    //Background
    lv_obj_t * settings = lv_obj_create(NULL);
    lv_obj_set_size(settings, 466, 466);
    lv_obj_center(settings);
    lv_obj_remove_flag(settings, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_scrollbar_mode(settings, LV_SCROLLBAR_MODE_OFF);
    lv_obj_add_style(settings, &watchface_base, 0);
    lv_obj_set_style_bg_grad(settings, &watchface_grad, 0);

    //Mask over gradient
    lv_obj_t * settings_mask = lv_obj_create(settings);
    lv_obj_set_size(settings_mask, 350, 350);
    lv_obj_center(settings_mask);
    lv_obj_add_style(settings_mask, &watchface_base, 0);

    lv_obj_t * cont = lv_obj_create(settings);
    lv_obj_set_size(cont, 300, 220);
    lv_obj_center(cont);
    lv_obj_set_flex_flow(cont, LV_FLEX_FLOW_COLUMN_REVERSE);

    lv_obj_t * button = lv_button_create(cont);
    lv_obj_set_size(button, 140, 100);
    lv_obj_add_event_cb(button, pt_settings_button_event, LV_EVENT_CLICKED, NULL);

    lv_obj_t * button_label = lv_label_create(button);
    lv_label_set_text(button_label, "Reset");
    lv_obj_center(button_label);
    return settings;
}

void pt_settings_button_event(lv_event_t * e)
{
    pt_screen_jump_default();
}
