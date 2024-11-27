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
}

bool touch_is_int(){
    return !gpio_get_level(TOUCH_INT_GPIO);
}

struct Cords touch_canculate_cords(uint8_t* buff){
    struct Cords cords = {0,0,0};
    uint8_t sector_byte = buff[0];
    uint8_t x = buff[1];
    uint8_t y = buff[2];
    bool pressed = (sector_byte & 0x01);
    uint8_t sector_base = sector_byte & 0xF0;
    int sector_index = (sector_base - 0x10) / 0x40;
    bool X_mutiply = (sector_index & 0b01);
    bool Y_mutiply = (sector_index & 0b10);
    cords.x = (X_mutiply * 0xFF) + x;
    cords.y = (Y_mutiply * 0xFF) + y;
    cords.pressed = pressed;
    return cords;
}

void touch_get_cords(struct Cords* cords){
    if (!touch_is_int()) return;
    uint8_t rx_buf[TOUCH_READ_LEN];
    i2c_master_transmit_receive(touch_dev_handle,
        (uint8_t[]){ADR_READ_CORDS}, 1, rx_buf, TOUCH_READ_LEN, -1);
    *cords = touch_canculate_cords(rx_buf);
}


void touch_lvgl_cb (lv_indev_t * indev, lv_indev_data_t * data){
    if (!touch_is_int()) return;
    struct Cords cords = {0,0,0};
    touch_get_cords(&cords);
    data->point.x = cords.x;
    data->point.y = cords.y;
    data->state = LV_INDEV_STATE_PRESSED;
    printf("touched! %i, %i \n", cords.x, cords.y);
}
