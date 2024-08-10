#include "../../../lvgl/lvgl.h"

static const lv_color_t grad_colors[2] = {
    LV_COLOR_MAKE(0xE5, 0x39, 0x35),
    LV_COLOR_MAKE(0x00, 0x00, 0x00),
};

extern lv_grad_dsc_t watchface_grad;
extern lv_style_t watchface_base;
extern lv_style_t digital_base;

void pt_init_styles();
