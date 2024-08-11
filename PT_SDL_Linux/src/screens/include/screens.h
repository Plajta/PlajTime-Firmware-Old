#include "lvgl.h"

typedef lv_obj_t* (*pt_screen_cb_t)(void);

#define SCREENS_WIDTH 3
#define SCREENS_HEIGHT 1

#define DEFAULT_SCREEN_X 1
#define DEFAULT_SCREEN_Y 0

static uint8_t x = DEFAULT_SCREEN_X;
static uint8_t y = DEFAULT_SCREEN_Y;

static lv_obj_t* current_screen;

extern pt_screen_cb_t pt_screens[SCREENS_WIDTH][SCREENS_HEIGHT];

void pt_init_screens(void);
void pt_splash(void);
void pt_screen_transition(uint8_t x, uint8_t y, lv_screen_load_anim_t anim);
void pt_screen_swipe_event(lv_event_t * e);
void pt_screen_jump_default(void);
