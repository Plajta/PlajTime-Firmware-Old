#include "include/screens.h"
#include "../styles/include/styles.h"
#include "../PlajTime.c"
#include <time.h>
#include <unistd.h>
#include <stdio.h>

#include "include/bootsplash.h"
#include "include/watchface.h"
#include "include/digital.h"

lv_obj_t* pt_screens[NUM_RESOURCES];

void pt_init_menus(void)
{
    pt_init_bootsplash(&pt_screens[BOOT_SPLASH]);
    pt_init_watchface(&pt_screens[WATCHFACE]);
    pt_init_digital(&pt_screens[DIGITAL]);
}

void pt_splash(void)
{
    time_t seconds;
    seconds = time(NULL);
    lv_scr_load(pt_screens[BOOT_SPLASH]);
    while(time(NULL)<(seconds+2)) {
        lv_timer_handler();
        usleep(100*1000);
    }
    lv_scr_load_anim(pt_screens[DIGITAL], LV_SCR_LOAD_ANIM_FADE_OUT, 200, 0, true);
}

void pt_update_time(void)
{
    pt_watchface_update_time();
}