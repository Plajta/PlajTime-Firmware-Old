#include "sleep.h"
#include "amoled_co5300.h"
#include "button.h"
#include "esp_sleep.h"

RTC_DATA_ATTR int after_sleep = 0;

void RTC_IRAM_ATTR wake_stub_entry(void) {
    esp_default_wake_deep_sleep();
    after_sleep=1;
}

int get_after_sleep_state(){
    return after_sleep;
}

void sleep_all_components(){
    display_sleep();
}

void sleep_all(){
    esp_deep_sleep_enable_gpio_wakeup(1ULL<<BTN_GPIO, ESP_GPIO_WAKEUP_GPIO_HIGH);
    esp_set_deep_sleep_wake_stub(wake_stub_entry);
    sleep_all_components();
    esp_deep_sleep_start();
}

void wake_up_all(){
    display_wakeup();
}
