#include "touch_chsc6x.h"
#include "driver/gpio.h"
#include "esp_err.h"
#include "esp_log.h" // IWYU pragma: keep
#include "hal/gpio_types.h"
#include "freertos/FreeRTOS.h" // IWYU pragma: keep
#include "freertos/task.h"
#include "freertos/queue.h"
#include "freertos/task.h"
#include "touch_communication.h"
#include "touch_math.h"
#include <stdint.h>

static void (*touch_callback)(void *) = NULL;
static void* touch_callback_args = NULL;
static QueueHandle_t irq_queue_handle = NULL;
static QueueHandle_t touch_lvgl_queue_handle = NULL;
static TaskHandle_t touch_task_handle = NULL;

static void touch_task(void* arg){
    touch_data_t last_touch = {0,0,0};
    while (true) {
        if (xQueueReceive(irq_queue_handle, NULL, portMAX_DELAY)) {
            touch_data_t touch_now = touch_get_data();
            if (!are_touches_same(last_touch, touch_now)){
                if (touch_now.pressed && touch_callback != NULL){
                    touch_callback(touch_callback_args);
                }
                xQueueSendToBack(touch_lvgl_queue_handle, &touch_now, 0);

                //ESP_LOGI("Touch", "x %i y %i touch %i", touch_now.x, touch_now.y, touch_now.pressed); /*In future must be deleted*/

                last_touch = touch_now;
            }
        }
    }
    vTaskDelete(NULL);
}

static void IRAM_ATTR touch_isr_handler(void* arg){
    xQueueSendFromISR(irq_queue_handle, &arg, NULL);
}

esp_err_t touch_init_gpio_int(){
    ESP_ERROR_CHECK(touch_conf_gpio());
    ESP_ERROR_CHECK(gpio_set_intr_type(TOUCH_INT_GPIO, GPIO_INTR_ANYEDGE));
    ESP_ERROR_CHECK(gpio_isr_handler_add(TOUCH_INT_GPIO, touch_isr_handler, 0));
    return ESP_OK;
}

void create_queues(){
    irq_queue_handle = xQueueCreate(IRQ_QUEUE_SIZE, 0);
    touch_lvgl_queue_handle = xQueueCreate(TOUCH_LVGL_QUEUE_SIZE, sizeof(touch_data_t));
}

esp_err_t touch_init(i2c_master_bus_handle_t bus_handle) {
    create_queues();
    ESP_ERROR_CHECK(init_i2c_dev(bus_handle));
    ESP_ERROR_CHECK(touch_init_gpio_int());
    xTaskCreate(touch_task, "touch_task", TOUCH_TASK_STACK_SIZE, NULL, 10, &touch_task_handle);
    return ESP_OK;
}

void touch_set_callback(void (*cb)(), void* args){
    touch_callback = cb;
    touch_callback_args = args;
}

void touch_lvgl_cb (lv_indev_t * indev, lv_indev_data_t * data){
    touch_data_t touch_data;
    if (xQueueReceive(touch_lvgl_queue_handle, &touch_data, 0)) {
        data->point.x = touch_data.x;
        data->point.y = touch_data.y;
        data->state = touch_data.pressed;
        if (uxQueueSpacesAvailable(touch_lvgl_queue_handle) > 0){
            data->continue_reading = true;
        }
        else {
            data->continue_reading = false;
        }
    }
}

void touch_sleep(void){
    vTaskSuspend(touch_task_handle);
}

void touch_wakeup(void){
    vTaskResume(touch_task_handle);
}
