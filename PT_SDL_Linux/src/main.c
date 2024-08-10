#include "../lvgl/lvgl.h"
#include "../lvgl/src/core/lv_obj_style.h"
#include "../lvgl/src/core/lv_obj_style_gen.h"
#include "../lvgl/src/display/lv_display.h"
#include "../lvgl/src/lv_api_map_v8.h"
#include "../lvgl/src/misc/lv_area.h"
#include "../lvgl/src/misc/lv_color.h"

#include <stdint.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>

#include "styles/styles.h"
#include "screens/screens.h"
#include "../lvgl/src/misc/lv_types.h"

static lv_obj_t * scale;
static lv_obj_t * minute_hand;
static lv_obj_t * hour_hand;

lv_point_precise_t p[12][2];
lv_point_precise_t hour_points[2];
lv_point_precise_t min_points[2];

static const char *getenv_default(const char *name, const char *dflt)
{
    return getenv(name) ? : dflt;
}

static void lv_linux_disp_init(void)
{
    const int width = atoi(getenv("LV_SDL_VIDEO_WIDTH") ? : "466");
    const int height = atoi(getenv("LV_SDL_VIDEO_HEIGHT") ? : "466");

    lv_sdl_window_create(width, height);
    lv_sdl_mouse_create();
    lv_sdl_mousewheel_create();
}

void update_time(){
    time_t now = time(NULL);
    struct tm *tm_struct = localtime(&now);
    int time_hour = (tm_struct->tm_hour)%12;
    int time_min = (tm_struct->tm_min);
}

void pt_init(void){
    pt_init_styles();
    pt_init_menus();
}

int main(void)
{
    lv_init();

    /*Linux display device init*/
    lv_linux_disp_init();

    pt_init();

    pt_splash();

    /*Handle LVGL tasks*/
    while(1) {
        lv_timer_handler();
        usleep(5000);
    }

    return 0;
}
