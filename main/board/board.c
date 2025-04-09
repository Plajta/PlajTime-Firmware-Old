#include "board.h"
#include <stdint.h>
#include "ble_settings.h"
#include "board_types.h"
#include "esp_log.h"
#include "nvs_flash.h"
#include "esp_sleep.h"

#include "bluetooth.h"
#include "board.h"
#include "board_button_types.h"
#include "plajtime_board.h"
#include "settings.h"
#include "sleep.h"


void btn_callback(int event){
    switch (event) {
        case BUTTON_STATE_CLICKED:
            ESP_LOGI("BUTTON", "Button clicked");
            if (!sleep_handler.active){
                enter_sleep();
            }
            else {
                exit_sleep();
            }
        break;
        case BUTTON_STATE_HOLD:
            ESP_LOGI("BUTTON", "Button hold detected");
            board_poweroff();
        break;
    }
}

void battery_state_callback(void* battery_state, void* supply_state){
    #ifdef BATTERY_DEBUG_LOGGING
    ESP_LOGI("BATTERY", "Battery voltage: %i", ((battery_state_t*)battery_state)->voltage);
    ESP_LOGI("BATTERY", "Battery current: %i", ((battery_state_t*)battery_state)->current);
    ESP_LOGI("BATTERY", "Supply voltage: %i", ((supply_state_t*)supply_state)->voltage);
    ESP_LOGI("BATTERY", "Supply current: %i", ((supply_state_t*)supply_state)->current);
    #endif
    ble_update_battery_level(&((battery_state_t*)battery_state)->percent);
}

void init_nvs(void){
    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        err = nvs_flash_init();
    }
    ESP_ERROR_CHECK(err);
}


void board_init(void) {
    board_t board = {
        .button_callback = btn_callback,
        .sleep_reset_timer = sleep_reset_timer,
        .battery_state_callback = battery_state_callback,
    };
    sleep_conf_t sleep_conf = {
        .enter_components_sleep = board_sleep_all_components,
        .exit_components_sleep = board_wakeup_all_components,
    };
    setup_lvgl();
    init_nvs();
    if (!is_settings_valid()){
        set_default_settings();
    }
    board_minimal_init(&board);
    sleep_init(&sleep_conf);
    switch (esp_sleep_get_wakeup_cause()) {
        case ESP_SLEEP_WAKEUP_GPIO:
            //init after sleep

            break;
        case ESP_SLEEP_WAKEUP_TIMER:
            //init to check battery level
            break;
        default:
            board_components_full_init();
            break;
    }
    if (esp_sleep_get_wakeup_cause() != ESP_SLEEP_WAKEUP_TIMER){
        ble_settings_t ble_settings;
        open_ble_settings();
        get_ble_settings(&ble_settings);
        close_ble_settings();
        if (ble_settings.enabled){
            ble_init();
        }
    }
}
