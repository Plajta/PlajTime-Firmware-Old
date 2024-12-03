#include "touch_chsc6x.h"
#include "driver/gpio.h"
#include "driver/i2c_master.h"
#include "hal/gpio_types.h"


static i2c_master_dev_handle_t touch_dev_handle;

void touch_init(i2c_master_bus_handle_t bus_handle) {
    i2c_device_config_t dev_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = TOUCH_I2C_ADDRESS,
        .scl_speed_hz = TOUCH_I2C_CLOCK,
    };
    ESP_ERROR_CHECK(i2c_master_bus_add_device(bus_handle, &dev_cfg, &touch_dev_handle));
    gpio_set_direction(TOUCH_INT_GPIO,  GPIO_MODE_INPUT);
    gpio_set_intr_type(TOUCH_INT_GPIO, GPIO_INTR_POSEDGE);
    gpio_install_isr_service(0);
}

void touch_set_callback(void (*cb)(), void* args){
    gpio_isr_handler_add(TOUCH_INT_GPIO, cb, args);
}

bool touch_is_int(){
    return !gpio_get_level(TOUCH_INT_GPIO);
}

struct TouchData touch_calculate_cords(uint8_t* buff){
    struct TouchData touch_data = {0,0,0};
    uint8_t sector_byte = buff[0];
    uint8_t x = buff[1];
    uint8_t y = buff[2];
    bool pressed = (sector_byte & 0x01);
    uint8_t sector_base = sector_byte & 0xF0;
    int sector_index = (sector_base - 0x10) / 0x40;
    bool X_multiply = (sector_index & 0b01);
    bool Y_multiply = (sector_index & 0b10);
    touch_data.x = (X_multiply * 0xFF) + x;
    touch_data.y = (Y_multiply * 0xFF) + y;
    touch_data.pressed = pressed;
    return touch_data;
}

struct TouchData touch_get_data(void){
    uint8_t rx_buf[TOUCH_READ_LEN];
    i2c_master_transmit_receive(touch_dev_handle,
        (uint8_t[]){ADR_READ_CORDS}, 1, rx_buf, TOUCH_READ_LEN, -1);
    return touch_calculate_cords(rx_buf);
}

void touch_lvgl_cb (lv_indev_t * indev, lv_indev_data_t * data){
    // if (touch_is_int()){
        struct TouchData touch_data = touch_get_data();
        data->point.x = touch_data.x;
        data->point.y = touch_data.y;
        data->state = touch_data.pressed;
    // }
}
