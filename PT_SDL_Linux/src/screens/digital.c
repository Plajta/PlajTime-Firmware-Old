#include <math.h>
#include <time.h>
#include <stdlib.h>
#include <stdio.h>

#include "../../lvgl/lvgl.h"
#include "include/digital.h"
#include "../styles/include/styles.h"

void pt_init_digital(lv_obj_t** pt_screen)
{
    digital = lv_obj_create(NULL);
    lv_obj_set_size(digital, 466, 466);
    lv_obj_center(digital);
    lv_obj_set_scrollbar_mode(digital, LV_SCROLLBAR_MODE_OFF);
    lv_obj_add_style(digital, &watchface_base, 0);
    lv_obj_set_style_bg_grad(digital, &watchface_grad, 0);

    lv_obj_t * digital_mask = lv_obj_create(digital);
    lv_obj_set_size(digital_mask, 350, 350);
    lv_obj_center(digital_mask);
    lv_obj_add_style(digital_mask, &watchface_base, 0);

    lv_obj_t * digital_mask2 = lv_obj_create(digital);
    lv_obj_set_size(digital_mask2, 466, 466);
    lv_obj_center(digital_mask2);
    lv_obj_remove_flag(digital_mask2, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_style(digital_mask2, &watchface_base, 0);
    lv_obj_set_style_bg_opa(digital_mask2, LV_OPA_20, 0);

    // create label
    lv_obj_t * label = lv_label_create(digital);
    lv_label_set_text(label, "Hello world");
    lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);

    *pt_screen = digital;
}