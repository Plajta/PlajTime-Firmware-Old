#include "amoled_co5300.h"
#include "display/lv_display.h"
#include "esp_log.h"
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <strings.h>
#include <sys/types.h>
#include "amoled_co5300.h"
#include "ioe_tca6408a.h"
#include "board.h"
static const char *TAG = "CO5300";

spi_device_handle_t spi_lcd_handle;


void add_spi_CO5300_dev(spi_device_handle_t *spi_lcd_handle) {
    spi_device_interface_config_t lcd_interface_conf = {
        .spics_io_num = DISPLAY_SPI_CS,          // Chip Select pin
        .clock_speed_hz = 80 * 1000 * 1000, // 80 MHz clock
        .mode = 0,                          // SPI mode 0
        .queue_size = 1,                    // Transaction queue size
        .flags = SPI_DEVICE_NO_DUMMY | SPI_DEVICE_HALFDUPLEX // Config flags
    };
    ESP_ERROR_CHECK(spi_bus_add_device(DISPLAY_SPI_HOST, &lcd_interface_conf, spi_lcd_handle));

}

void display_write_command(uint8_t *data, size_t size) {
    size_t tx_len = 4 + size;
    uint8_t tx_buffer[tx_len];
    tx_buffer[0] = 0x02;
    tx_buffer[1] = 0x00;
    tx_buffer[2] = data[0];
    tx_buffer[3] = 0x00;
    for (int i = 1; i < size; i++) {
        tx_buffer[3 + i] = data[i];
    }
    spi_transaction_t t = {
        .length = tx_len * 8,
        .tx_buffer = tx_buffer,
    };
    ESP_ERROR_CHECK(spi_device_polling_transmit(spi_lcd_handle, &t));
}

void display_hw_reset(){
    ioe_set_reg_pin(ioe_reg_output, 1, 0);
    vTaskDelay(pdMS_TO_TICKS(200));
    ioe_set_reg_pin(ioe_reg_output, 1, 1);
    vTaskDelay(pdMS_TO_TICKS(100));
    ioe_set_reg_pin(ioe_reg_output, 1, 0);
    vTaskDelay(pdMS_TO_TICKS(200));
    ioe_set_reg_pin(ioe_reg_output, 1, 1);
    vTaskDelay(pdMS_TO_TICKS(50));
}

void display_send_init_commands(){
    for (int i=0; i<sizeof(init_commands) / sizeof(init_commands[0]); i++){
        struct InitCommand cmd = init_commands[i];
        display_write_command(cmd.data, cmd.data_len_bytes);
        if (cmd.delay_after_ms){
            vTaskDelay(pdMS_TO_TICKS(cmd.delay_after_ms));
        }

    }
}

void init_CO5300(void)
{
    add_spi_CO5300_dev(&spi_lcd_handle);
    display_hw_reset();
    display_send_init_commands();
    ESP_LOGI(TAG, "INIT DONE!");
}


void display_set_draw_zone(uint16_t Xstart, uint16_t Xend, uint16_t Ystart, uint16_t Yend){
	Xstart=Xstart+0x06;
	Xend=Xend+0x06;
	display_write_command((uint8_t[]){0x2A, Xstart>>8, Xstart&0xff, Xend>>8, Xend&0xff}, 5); //Set Column Start Address
	display_write_command((uint8_t[]){0x2B, Ystart>>8, Ystart&0xff, Yend>>8, Yend&0xff}, 5); //Set Row Start Address
	display_write_command((uint8_t[]){0x2C}, 1);//Memory Write
}

void display_set_send_mode_1l(){
    spi_transaction_t t;
    memset(&t, 0, sizeof(t));
    uint8_t start_command[] = {0x02, 0x00, 0x2C, 0x00};
    t.length = sizeof(start_command) * 8;
    t.tx_buffer = start_command;
    t.flags = SPI_TRANS_CS_KEEP_ACTIVE;
    ESP_ERROR_CHECK(spi_device_polling_transmit(spi_lcd_handle, &t));
}

void display_set_send_mode_4l(){
    spi_transaction_t t;
    uint8_t start_command[] = {0x02, 0x00, 0x2C, 0x00};
    t.length = sizeof(start_command) * 8;
    t.tx_buffer = start_command;
    t.flags = SPI_TRANS_CS_KEEP_ACTIVE;
    ESP_ERROR_CHECK(spi_device_polling_transmit(spi_lcd_handle, &t));
}

void display_send_pixels_1l(uint8_t* pixels, size_t len){
    spi_transaction_t t;
    t.tx_buffer = pixels;
    t.length = len;
    t.flags = SPI_TRANS_CS_KEEP_ACTIVE;
    ESP_ERROR_CHECK(spi_device_polling_transmit(spi_lcd_handle, &t));
}

void display_flush_cb(lv_display_t * display, const lv_area_t * area, uint8_t * px_map){
    display_set_draw_zone(area->x1, area->x2, area->y1, area->y2);
    spi_device_acquire_bus(spi_lcd_handle, portMAX_DELAY);
    display_set_send_mode_1l();
    display_send_pixels_1l(px_map, LVGL_BUFFER * 8);
    spi_device_release_bus(spi_lcd_handle);
    lv_display_flush_ready(display);
}
