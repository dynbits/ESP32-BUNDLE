
#include "esp_log.h"
#include "driver/spi_slave.h"
#include "freertos/queue.h"

void send_receive_task(void*) {
    while(1){
        static char recv[255] = {0};
        static char send[255] = {0};
        spi_slave_transaction_t trans;
        trans.length = 255*8;
        trans.rx_buffer = recv;
        trans.tx_buffer = send;
        spi_slave_transmit(SPI2_HOST,&trans,portMAX_DELAY);
        ESP_LOGI("INFO","RECEIVED FROM MASTER: %s (%d)", recv, trans.length/8);
    }
}

void run() {

    spi_bus_config_t bus_conf = {
        .mosi_io_num = 23,
        .miso_io_num = 19,
        .sclk_io_num = 18
    };

    spi_slave_interface_config_t slave_conf = {
        .spics_io_num = 25,
        .queue_size = 10
    };

    ESP_ERROR_CHECK(spi_slave_initialize(SPI2_HOST,&bus_conf,&slave_conf,SPI_DMA_CH_AUTO));

    TaskHandle_t task;
    xTaskCreate(send_receive_task, "Receiver Task", 4096, NULL, tskIDLE_PRIORITY, &task);

    while(1){
        ESP_LOGI("PING","Keeping alive");
        vTaskDelay(pdMS_TO_TICKS(10000));
    }

}