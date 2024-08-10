#include <math.h>

#include "../../lvgl/lvgl.h"
#include "watchface.h"
#include "../styles/styles.h"

void pt_init_watchface(lv_obj_t** pt_screen){
    lv_obj_t * watchface = lv_obj_create(NULL);
    lv_obj_set_size(watchface, 466, 466);
    lv_obj_center(watchface);
    lv_obj_set_scrollbar_mode(watchface, LV_SCROLLBAR_MODE_OFF);
    lv_obj_add_style(watchface, &watchface_base, 0);
    lv_obj_set_style_bg_grad(watchface, &watchface_grad, 0);

    lv_obj_t * watchface_mask = lv_obj_create(watchface);
    lv_obj_set_size(watchface_mask, 350, 350);
    lv_obj_center(watchface_mask);
    lv_obj_add_style(watchface_mask, &watchface_base, 0);

    lv_obj_t * watchface_mask2 = lv_obj_create(watchface);
    lv_obj_set_size(watchface_mask2, 466, 466);
    lv_obj_center(watchface_mask2);
    lv_obj_remove_flag(watchface_mask2, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_style(watchface_mask2, &watchface_base, 0);
    lv_obj_set_style_bg_opa(watchface_mask2, LV_OPA_20, 0);

    uint8_t i;
    for(i = 0; i < NUM_OF_LINES; i++) {
        lv_obj_t * line = lv_line_create(watchface_mask2);
        lv_obj_set_style_line_color(line, lv_palette_main(LV_PALETTE_GREY), 0);

        uint8_t width = i%THICKER_LINE_FREQ==0 ? 3 : 2;
        lv_obj_set_style_line_width(line, width, 0);

        uint8_t inner_mod = i%LONG_LINE_FREQ==0 ? 7 : 0;
        inner_mod += i%LONGER_LINE_FREQ==0 ? 5 : 0;

        float angle = DEG6_IN_RAD*i;

        p[i][0].x=(int32_t)(OUTER_RADIUS*cos(angle))+DISPLAY_RADIUS;
        p[i][0].y=(int32_t)(OUTER_RADIUS*sin(angle))+DISPLAY_RADIUS;
        p[i][1].x=(int32_t)((INNER_RADIUS-inner_mod)*cos(angle))+DISPLAY_RADIUS;
        p[i][1].y=(int32_t)((INNER_RADIUS-inner_mod)*sin(angle))+DISPLAY_RADIUS;

        lv_line_set_points(line, p[i], 2);
    }

    lv_obj_t * watchface_axis = lv_obj_create(watchface_mask2);
    lv_obj_set_size(watchface_axis, 15, 15);
    lv_obj_center(watchface_axis);
    lv_obj_add_style(watchface_axis, &watchface_base, 0);
    lv_obj_set_style_bg_color(watchface_axis, lv_color_white(), 0);

    *pt_screen = watchface;
}
