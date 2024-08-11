#include "lvgl.h"
#include "bootsplash.h"
#include "../PlajTime.c"

lv_obj_t* pt_bootsplash(void)
{
    lv_obj_t* boot_splash = lv_image_create(NULL);
    LV_IMAGE_DECLARE(PlajTime);
    lv_image_set_src(boot_splash, &PlajTime);

    return boot_splash;
}
