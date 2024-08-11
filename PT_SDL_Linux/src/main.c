#include "lvgl.h"

#include <stdint.h>
#include <unistd.h>
#include <pthread.h>
#include <stdlib.h>

#include "styles.h"
#include "screens.h"
#include "src/misc/lv_types.h"


static void lv_linux_disp_init(void)
{
    const int width = 466;
    const int height = 466;

    lv_sdl_window_create(width, height);
    lv_sdl_mouse_create();
    lv_sdl_mousewheel_create();
}

void pt_init(void){
    pt_init_styles();
    pt_init_screens();
}

int main(void)
{
    lv_init();

    /*Linux display device init*/
    lv_linux_disp_init();

    lv_obj_set_style_bg_color(lv_screen_active(), lv_color_black(), 0);

    pt_init();

    pt_splash();

    /*Handle LVGL tasks*/
    while(1) {
        lv_timer_handler();
        usleep(5000);
    }

    return 0;
}
