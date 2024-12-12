#include "draw/lv_draw_rect.h"
#include "misc/lv_timer.h"
#include "esp_timer.h"
#include "gui.h"

lv_style_t watchface_base;

void gui_increase_lvgl_tick() {
    /* Tell LVGL how many milliseconds has elapsed */
    lv_tick_inc(PERIOD_MS);
}

bool gui_mux_lock(int timeout_ms) {
    assert(gui_mux);

    const TickType_t timeout_ticks = (timeout_ms == -1) ? portMAX_DELAY : pdMS_TO_TICKS(timeout_ms);
    return xSemaphoreTake(gui_mux, timeout_ticks) == pdTRUE;
}

void gui_mux_unlock(void) {
    assert(gui_mux);
    xSemaphoreGive(gui_mux);
}

void gui_task() {
    uint32_t task_delay_ms = LVGL_TASK_MAX_DELAY;
    while (1) {
        // Lock the mutex due to the LVGL APIs not being thread-safe
        if (gui_mux_lock(-1)) {
            task_delay_ms = lv_timer_handler();
            // Release the mutex
            gui_mux_unlock();
        }
        // Clamp delay
        if (task_delay_ms > LVGL_TASK_MAX_DELAY) {
            task_delay_ms = LVGL_TASK_MAX_DELAY;
        } else if (task_delay_ms < LVGL_TASK_MAX_DELAY) {
            task_delay_ms = LVGL_TASK_MAX_DELAY;
        }
        vTaskDelay(pdMS_TO_TICKS(task_delay_ms));
    }
}

void gui_init(void) {
    // Tick interface for LVGL (using esp_timer to generate 2ms periodic event)
    const esp_timer_create_args_t lvgl_tick_timer_args = {
        .callback = &gui_increase_lvgl_tick,
        .name = "lvgl_tick"
    };
    esp_timer_handle_t lvgl_tick_timer = NULL;
    ESP_ERROR_CHECK(esp_timer_create(&lvgl_tick_timer_args, &lvgl_tick_timer));
    ESP_ERROR_CHECK(esp_timer_start_periodic(lvgl_tick_timer, PERIOD_MS * 1000));

    gui_mux = xSemaphoreCreateMutex();
    assert(gui_mux);
    xTaskCreate(gui_task, "LVGL", LVGL_TASK_STACK_SIZE, NULL, LVGL_TASK_PRIORITY, NULL);

    lv_style_init(&watchface_base);
    lv_style_set_bg_color(&watchface_base, lv_color_hex(0x000000));
    lv_style_set_border_width(&watchface_base, 0);
    lv_style_set_border_side(&watchface_base, LV_BORDER_SIDE_NONE);
    lv_style_set_radius(&watchface_base, LV_RADIUS_CIRCLE);
    lv_style_set_pad_all(&watchface_base, 0);
}
