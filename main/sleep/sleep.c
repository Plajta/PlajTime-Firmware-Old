#include "sleep.h"
#include "bluetooth.h"
#include "esp_log.h"
#include "esp_sleep.h"
#include "board.h"
#include "esp_timer.h"
#include "gui.h"
#include "esp_pm.h"

static const char* TAG = "Sleep";

sleep_t sleep_handler;
static sleep_conf_t sleep_conf;
static esp_timer_handle_t sleep_timer = NULL;


void sleep_by_timer_cb(){
    if (sleep_handler.duration < 0) return;
    enter_sleep();
}

void create_sleep_timer(){
        const esp_timer_create_args_t sleep_enter_timer_args = {
            .callback = sleep_by_timer_cb,
            .name = "Sleep timer"
        };
        esp_timer_create(&sleep_enter_timer_args, &sleep_timer);
}

void sleep_start_timer(){
    if (sleep_handler.interval > 0){
        esp_timer_start_once(sleep_timer, sleep_handler.interval * 1000);
    }
}

void sleep_stop_timer(){
    if (esp_timer_is_active(sleep_timer)){
        esp_timer_stop(sleep_timer);
    }
}

void sleep_reset_timer(){
    if (esp_timer_is_active(sleep_timer)){
        esp_timer_restart(sleep_timer, sleep_handler.interval * 1000);
    }
}

void sleep_set_defaults(){
//TODO: Save defaults to flash and restore them on boot
    sleep_handler.deep = false; // TODO: Implement deep sleep
    sleep_handler.duration = CONFIG_DEFAULT_SLEEP_INTERVAL_VALUE;
    sleep_handler.interval = CONFIG_SLEEP_PERIOD_MS; // only in deep sleep
}

void sleep_init(sleep_conf_t* conf){
    sleep_conf = *conf;
    sleep_set_defaults();
    esp_deep_sleep_enable_gpio_wakeup(BIT(MAIN_BUTTON_GPIO), ESP_GPIO_WAKEUP_GPIO_HIGH);
    esp_sleep_enable_timer_wakeup(DEEPSLEEP_PERIOD_US);
    create_sleep_timer();
    sleep_start_timer();
    #if CONFIG_PM_ENABLE
    esp_pm_config_t pm_config = {
        .max_freq_mhz = 160,
        .min_freq_mhz = 80,
        .light_sleep_enable = false
    };
    ESP_ERROR_CHECK(esp_pm_configure(&pm_config));
    #endif // CONFIG_PM_ENABLE
}

void enter_sleep(){
    gui_stop_timers();
    sleep_conf.enter_components_sleep();
    if(sleep_handler.deep){
        ble_sleep();
    }
    sleep_handler.active = true;
    sleep_stop_timer();
    ESP_LOGI(TAG, "Enter sleep with duration: %i, deepsleep: %s", sleep_handler.duration, sleep_handler.deep ? "yes" : "no");
}

void exit_sleep(){
    sleep_conf.exit_components_sleep();
    gui_start_timers();
    if(sleep_handler.deep){
        ble_wakeup();
    }
    sleep_handler.active = false;
    sleep_start_timer();
    ESP_LOGI(TAG, "Exit sleep");
}
