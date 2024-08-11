#include "screens.h"
#include "styles.h"
#include <src/display/lv_display.h>
#include <src/misc/lv_area.h>
#include <src/misc/lv_types.h>
#include <time.h>
#include <unistd.h>
#include <stdio.h>

#include "bootsplash.h"
#include "analog.h"
#include "digital.h"
#include "settings.h"

pt_screen_cb_t pt_screens[SCREENS_WIDTH][SCREENS_HEIGHT];

void pt_init_screens(void)
{
    pt_screens[DEFAULT_SCREEN_X][DEFAULT_SCREEN_Y] = pt_watchface_analog;
    pt_screens[DEFAULT_SCREEN_X+1][DEFAULT_SCREEN_Y] = pt_watchface_digital;
    pt_screens[DEFAULT_SCREEN_X-1][DEFAULT_SCREEN_Y] = pt_screen_setting;
}

void pt_splash(void)
{
    time_t seconds;
    seconds = time(NULL);
    lv_scr_load(pt_bootsplash());
    while(time(NULL)<(seconds+2)) {
        lv_timer_handler();
        usleep(100*1000);
    }
    pt_screen_transition(x, y, LV_SCR_LOAD_ANIM_FADE_OUT);
}

void pt_screen_transition(uint8_t new_x, uint8_t new_y, lv_screen_load_anim_t anim){
    if (new_x >= 0 && new_y >= 0 && new_x <= (SCREENS_WIDTH-1) && new_y <= (SCREENS_HEIGHT-1)){
        if (pt_screens[new_x][new_y] != NULL){
            current_screen = pt_screens[new_x][new_y]();
            lv_obj_add_event_cb(current_screen, pt_screen_swipe_event, LV_EVENT_GESTURE, NULL);
            lv_scr_load_anim(current_screen, anim, 200, 0, true);
            x = new_x;
            y = new_y;
        }
    }
}

void pt_screen_swipe_event(lv_event_t * e)
{
    //lv_obj_t * screen = lv_event_get_current_target(e);
    lv_screen_load_anim_t anim;
    uint8_t new_x = x;
    uint8_t new_y = y;
    lv_dir_t dir = lv_indev_get_gesture_dir(lv_indev_active());
    switch(dir) {
        case LV_DIR_LEFT:
            new_x++;
            anim = LV_SCR_LOAD_ANIM_OVER_LEFT;
            break;
        case LV_DIR_RIGHT:
            new_x--;
            anim = LV_SCR_LOAD_ANIM_OVER_RIGHT;
            break;
        case LV_DIR_TOP:
            new_y++;
            anim = LV_SCR_LOAD_ANIM_OVER_TOP;
            break;
        case LV_DIR_BOTTOM:
            new_y--;
            anim = LV_SCR_LOAD_ANIM_OVER_BOTTOM;
            break;
    }
    pt_screen_transition(new_x, new_y, anim);
}

void pt_screen_jump_default(void){
    pt_screen_transition(DEFAULT_SCREEN_X, DEFAULT_SCREEN_Y, LV_SCR_LOAD_ANIM_FADE_ON);
}
