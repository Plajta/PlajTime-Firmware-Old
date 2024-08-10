#include "../../lvgl/lvgl.h"
#include "../../lvgl/src/misc/lv_style.h"
#include "include/styles.h"
#include <stdio.h>

lv_grad_dsc_t watchface_grad;

// Styles:
lv_style_t watchface_base;
lv_style_t digital_base;

void pt_init_styles(){
    //Watchface gradient
    lv_gradient_init_stops(&watchface_grad, grad_colors, NULL, NULL, sizeof(grad_colors) / sizeof(lv_color_t));
    lv_grad_radial_init(&watchface_grad, LV_GRAD_CENTER, LV_GRAD_CENTER, LV_PCT(77), LV_PCT(77), LV_GRAD_EXTEND_REFLECT);

    //Watchface base - circle with black background - probably only for the PC version
    lv_style_init(&watchface_base);
    lv_style_set_bg_color(&watchface_base, lv_color_hex(0x000000));
    lv_style_set_border_width(&watchface_base, 0);
    lv_style_set_border_side(&watchface_base, LV_BORDER_SIDE_NONE);
    lv_style_set_radius(&watchface_base, LV_RADIUS_CIRCLE);
    lv_style_set_pad_all(&watchface_base, 0);
}
