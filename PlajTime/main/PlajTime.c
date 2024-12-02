#include "core/lv_obj.h"
#include "core/lv_obj_pos.h"
#include "display/lv_display.h"
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <sys/types.h>
#include <time.h>
#include "amoled_co5300.h"
#include "board.h"
#include "esp_log.h"
#include "indev/lv_indev.h"
#include "lv_init.h"
#include "lvgl.h"
#include "touch_chsc6x.h"
#include "widgets/label/lv_label.h"
#include "freertos/task.h"
#include "esp_timer.h"


#define LVGL_TICK_PERIOD_MS 2

// static const char *TAG = "PlajTime";

static void btn_event_cb(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * btn = lv_event_get_target(e);
    if(code == LV_EVENT_CLICKED) {
        static uint8_t cnt = 0;
        cnt++;

        /*Get the first child of the button which is the label and change its text*/
        lv_obj_t * label = lv_obj_get_child(btn, 0);
        lv_label_set_text_fmt(label, "Button: %d", cnt);
    }
}

static void increase_lvgl_tick(void *arg)
{
    /* Tell LVGL how many milliseconds has elapsed */
    lv_tick_inc(LVGL_TICK_PERIOD_MS);
}

static lv_obj_t * slider_label;

static void slider_event_cb(lv_event_t * e)
{
    lv_obj_t * slider = lv_event_get_target(e);
    char buf[8];
    lv_snprintf(buf, sizeof(buf), "%d%%", (int)lv_slider_get_value(slider));
    lv_label_set_text(slider_label, buf);
    lv_obj_align_to(slider_label, slider, LV_ALIGN_OUT_BOTTOM_MID, 0, 10);
}


void logtest(void *pvParameter){
    lv_indev_read(lv_indev_get_next(NULL));
    ESP_LOGI("CALBACK", "GG");
    vTaskDelete(NULL);
}

void touch_cb(void* arg){
    xTaskCreate(logtest, "logtest_task", 2048, arg, 5, NULL);
}

void app_main() {
    board_init();
    lv_init();
    static uint8_t buf1[LVGL_BUFFER];
    init_CO5300();
    // Fill_Display_24bit_Optimized(0xFF0000);
    // DISPLAY
    lv_display_t * display = lv_display_create(466, 466);
    lv_display_set_buffers(display, buf1, NULL, sizeof(buf1), LV_DISPLAY_RENDER_MODE_PARTIAL);
    lv_display_set_flush_cb(display, display_flush_cb);
    // TOUCH
    lv_indev_t * indev = lv_indev_create();
    lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
    lv_indev_set_mode(indev, LV_INDEV_MODE_EVENT); // delete it if you want to test touch
    lv_indev_set_read_cb(indev, touch_lvgl_cb);
    touch_set_callback(touch_cb, indev);
    // TICK TIMER
    const esp_timer_create_args_t lvgl_tick_timer_args = {
        .callback = &increase_lvgl_tick,
        .name = "lvgl_tick"
    };
    esp_timer_handle_t lvgl_tick_timer = NULL;
    ESP_ERROR_CHECK(esp_timer_create(&lvgl_tick_timer_args, &lvgl_tick_timer));
    ESP_ERROR_CHECK(esp_timer_start_periodic(lvgl_tick_timer, LVGL_TICK_PERIOD_MS * 1000));
    // SCREEN
    lv_obj_t * scr1 = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(scr1, lv_color_hex(0xa20000), LV_PART_MAIN);
    // WIDGETS

    lv_obj_t * slider = lv_slider_create(scr1);
    lv_obj_add_event_cb(slider, slider_event_cb, LV_EVENT_VALUE_CHANGED, NULL);
    lv_obj_center(slider);
    /*Create a label below the slider*/
    slider_label = lv_label_create(scr1);
    lv_label_set_text(slider_label, "0%");

    lv_obj_align_to(slider_label, slider, LV_ALIGN_OUT_BOTTOM_MID, 0, 10);


    // LOAD all to screen
    lv_screen_load(scr1);
    while (1){
        lv_task_handler();
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}
