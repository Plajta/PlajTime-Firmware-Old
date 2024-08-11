#include "lvgl.h"
#include "bootsplash.h"
#include "../plajtime.c"

lv_obj_t* pt_bootsplash(void)
{
    lv_obj_t* boot_splash = lv_image_create(NULL);
    LV_IMAGE_DECLARE(plajtime);
    lv_image_set_src(boot_splash, &plajtime);

    return boot_splash;
}
