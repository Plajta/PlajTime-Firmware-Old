#include "sleep.h"
#include "amoled_co5300.h"
#include "ble_module.h"
#include "esp_err.h"
#include "utils_module.h"
#include "button.h"
#include "esp_sleep.h"
#include "esp_log.h" // IWYU pragma: keep
static const char* TAG = "Sleep";

esp_err_t sleep_all_components(){
    CHECK_ERROR(display_sleep(), "Failed to put display to sleep");
    CHECK_ERROR(ble_sleep(), "Failed to put ble to sleep");
    return ESP_OK;
}
esp_err_t wake_up_all_components(){
    CHECK_ERROR(display_wakeup(), "Failed to wake up display");
    CHECK_ERROR(ble_wakeup(), "Failed to wake up ble");
    return ESP_OK;
}

esp_err_t sleep_all(){
    esp_err_t ret = sleep_all_components();
    esp_deep_sleep_start();
    return ret;
}

esp_err_t wake_up_all(){
    return wake_up_all_components();
}

esp_err_t sleep_init(void){
    CHECK_ERROR(esp_deep_sleep_enable_gpio_wakeup(BIT(BTN_GPIO), ESP_GPIO_WAKEUP_GPIO_HIGH), "Failed to enable gpio wakeup");
    CHECK_ERROR(esp_sleep_enable_timer_wakeup(MS_TO_US(DEEPSLEEP_PERIOD_MS)), "Failed to enable timer wakeup");
    return ESP_OK;
}
