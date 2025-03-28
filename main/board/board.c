#include "board.h"
#include <stdint.h>
#include <sys/types.h>
#include "ble_module.h"
#include "board.h"
#include "esp_sleep.h"
#include "board_button_types.h"

// If choosed PLAJTIME_BOARD
#include "nvs_flash.h"
#include "plajtime_board.h"

void btn_callback(int event){
    static bool sleep = true;
    switch (event) {
        case BUTTON_STATE_CLICKED:
            if (sleep){
                //sleep_all();
                sleep = false;
            }
            else {
                //wake_up_all();
                sleep = true;
            }
        break;
        case BUTTON_STATE_HOLD:
            //board_power_off();
        break;
    }
}

esp_err_t init_nvs(){
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        nvs_flash_erase();
        ret = nvs_flash_init();
    }
    return ret;
}

void board_init(void) {
    setup_lvgl();
    board_minimal_init();
    switch (esp_sleep_get_wakeup_cause()) {
        case ESP_SLEEP_WAKEUP_GPIO:
            //init after sleep

            break;
        case ESP_SLEEP_WAKEUP_TIMER:
            //init to check battery level
            break;
        default:
            board_components_full_init();
            init_nvs();
            ble_init();
            break;
    }
}
