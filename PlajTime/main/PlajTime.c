#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/spi_common.h"
#include "driver/spi_master.h"
#include "esp_log.h"

static const char *TAG = "QSPI Example";

#define QSPI_HOST    VSPI_HOST
#define PIN_NUM_MISO 19
#define PIN_NUM_MOSI 23
#define PIN_NUM_CLK  18
#define PIN_NUM_CS   5

void qspi_example_task(void *pvParameter) {
    // Configuration for the SPI bus
    spi_bus_config_t buscfg = {
        .miso_io_num = PIN_NUM_MISO,
        .mosi_io_num = PIN_NUM_MOSI,
        .sclk_io_num = PIN_NUM_CLK,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = 4096
    };

    // Initialize the SPI bus
    ESP_ERROR_CHECK(spi_bus_initialize(QSPI_HOST, &buscfg, 1));

    // Configuration for the SPI device on the bus
    spi_device_interface_config_t devcfg = {
        .clock_speed_hz = 10*1000*1000,           // Clock out at 10 MHz
        .mode = 0,                                // SPI mode 0
        .spics_io_num = PIN_NUM_CS,               // CS pin
        .queue_size = 7,                          // We want to be able to queue 7 transactions at a time
        .flags = SPI_DEVICE_HALFDUPLEX,
    };

    // Attach the device to the SPI bus
    spi_device_handle_t handle;
    ESP_ERROR_CHECK(spi_bus_add_device(QSPI_HOST, &devcfg, &handle));

    // Example: Write data to the device
    char sendbuf[] = "Hello, QSPI!";
    spi_transaction_t t;
    memset(&t, 0, sizeof(t));
    t.length = 8 * strlen(sendbuf);                // Length is in bits
    t.tx_buffer = sendbuf;
    ESP_ERROR_CHECK(spi_device_transmit(handle, &t));

    // Example: Read data from the device
    char recvbuf[16];
    memset(&t, 0, sizeof(t));
    t.length = 8 * sizeof(recvbuf);                // Length is in bits
    t.rx_buffer = recvbuf;
    ESP_ERROR_CHECK(spi_device_transmit(handle, &t));

    ESP_LOGI(TAG, "Received: %s", recvbuf);

    // Clean up
    spi_bus_remove_device(handle);
    spi_bus_free(QSPI_HOST);

    vTaskDelete(NULL);
}

void app_main() {
    xTaskCreate(&qspi_example_task, "qspi_example_task", 2048, NULL, 5, NULL);
}
