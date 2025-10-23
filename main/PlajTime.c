#include "display/lv_display.h"
#include "lv_init.h"
#include "gui.h"
#include "board.h"

// static const char *TAG = "PlajTime";

void app_main() {
    lv_init();
    board_init();
    gui_init();
    gui_start_timers();
    gui_screen_transition(DEFAULT_SCREEN_X, DEFAULT_SCREEN_Y, LV_SCREEN_LOAD_ANIM_NONE);
}
