#include "core/lv_obj.h"
#include "display/lv_display.h"
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <sys/types.h>
#include "amoled_co5300.h"
#include "board.h"
#include "lv_init.h"
#include "lvgl.h"
#include "widgets/label/lv_label.h"

static const char *TAG = "PlajTime";

#define LCD_BIT_PER_PIXEL   (24)


void app_main() {
    board_init();
    lv_init();
    static uint8_t buf1[LVGL_BUFFER];
    init_CO5300();
    // Fill_Display_24bit_Optimized(0xFF0000);
    lv_display_t * display = lv_display_create(466, 466);
    lv_display_set_buffers(display, buf1, NULL, sizeof(buf1), LV_DISPLAY_RENDER_MODE_PARTIAL);
    lv_display_set_flush_cb(display, Flush_CO5300_cb);
    lv_obj_t * scr1 = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(scr1, lv_color_hex(0xa20000), LV_PART_MAIN);
    lv_obj_t * label = lv_label_create(scr1);
    lv_label_set_text(label, "Hello world");
    lv_obj_set_style_text_color(scr1, lv_color_hex(0xffffff), LV_PART_MAIN);
    lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);
    lv_screen_load(scr1);
    while (1){
        lv_task_handler();
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}
