#include "sleep.h"
#include "ble_module.h"
#include "esp_sleep.h"
#include "board.h"
#include "gui.h"

sleep_t sleep_handler;
static sleep_conf_t sleep_conf;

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
}

void enter_sleep(){
    gui_stop_timers();
    sleep_conf.enter_components_sleep();
    if(sleep_handler.deep){
        ble_sleep();
    }
    sleep_handler.active = true;
}

void exit_sleep(){
    sleep_conf.exit_components_sleep();
    gui_start_timers();
    if(sleep_handler.deep){
        ble_wakeup();
    }
    sleep_handler.active = false;
}
