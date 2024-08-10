#include "../../lvgl/lvgl.h"
#include "bootsplash.h"

void pt_init_bootsplash(lv_obj_t** pt_screen){
    lv_obj_set_style_bg_color(lv_screen_active(), lv_color_black(), 0);

    lv_obj_t *boot_splash = lv_image_create(NULL);
    LV_IMAGE_DECLARE(PlajTime);
    lv_image_set_src(boot_splash, &PlajTime);

    *pt_screen = boot_splash;
}
