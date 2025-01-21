#include "sleep.h"
#include "amoled_co5300.h"
#include "button.h"
#include "esp_sleep.h"

int wake_count;

void RTC_IRAM_ATTR esp_wake_deep_sleep(void) {
    esp_default_wake_deep_sleep();
    esp_rom_printf("Wake count %d\n", wake_count++);
}

void sleep_all(){
    esp_deep_sleep_enable_gpio_wakeup(1ULL<<BTN_GPIO, ESP_GPIO_WAKEUP_GPIO_HIGH);
    display_sleep();
    esp_deep_sleep_start();
}
