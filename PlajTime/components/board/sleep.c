#include "sleep.h"
#include "amoled_co5300.h"
#include "ble_module.h"
#include "utils_module.h"
#include "button.h"
#include "esp_sleep.h"

void sleep_all_components(){
    display_sleep();
    ble_sleep();
}
void wake_up_all_components(){
    display_wakeup();
    ble_wakeup();
}

void sleep_all(){
    sleep_all_components();
    esp_deep_sleep_start();
}

void wake_up_all(){
    wake_up_all_components();
}

void sleep_init(void){
    ESP_ERROR_CHECK(esp_deep_sleep_enable_gpio_wakeup(BIT(BTN_GPIO), ESP_GPIO_WAKEUP_GPIO_HIGH));
    ESP_ERROR_CHECK(esp_sleep_enable_timer_wakeup(MS_TO_US(DEEPSLEEP_PERIOD_MS)));
}
