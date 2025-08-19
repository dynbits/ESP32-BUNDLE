
#include "esp_log.h"
#include "string.h"
#include "driver/uart.h"

static const int32_t buff_len = 255;

// UART Listener, will loop all input to store in a buffer stored dynamically and pass it to Queue.
void listen_task(void* param){
    while(1){
        // Store up string up to the character \n
        QueueHandle_t* queue = (QueueHandle_t*)param;
        char* buff = (char*)calloc(buff_len,sizeof(char));
        int32_t index = 0;
        
        // Character fetched
        char c;
        int data_num;
        while(1){
            if((data_num = uart_read_bytes(UART_NUM_0, &c, sizeof(c),pdMS_TO_TICKS(100))) > 0 && (index < buff_len)) {
                if((c != '\n')) {
                    buff[index++] = c;
                } else {
                    buff[index++] = '\0';
                    break;
                }
            } else {
                buff[index] = '\0';
                break;
            }
        }
        xQueueSendToBack(*queue, buff, portMAX_DELAY);
        free(buff);
    }
}

// Output listener, will wait until it receives input from Queue and print it back before freeing the buffer.
void output_task(void* param) {
    while(1){
        // Store up string up to the character \n
        QueueHandle_t* queue = (QueueHandle_t*)param;
        char* buff = (char*)calloc(buff_len,sizeof(char));
        xQueueReceive(*queue, buff, portMAX_DELAY);
        uart_write_bytes(UART_NUM_0, buff, buff_len);
        free(buff);
    }
}

void run() {
    QueueHandle_t queue_handler;
    uart_driver_install(UART_NUM_0, 4096, 4096, 10, &queue_handler, 0);

    uart_config_t uart_conf = {
        .baud_rate = 115200,
        .data_bits = UART_DATA_8_BITS,
        .stop_bits = UART_STOP_BITS_1,
        .parity = UART_PARITY_DISABLE,
        .source_clk = UART_SCLK_REF_TICK,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE
    };

    uart_param_config(UART_NUM_0, &uart_conf);

    // Custom Queue Handler for multi task notifications
    QueueHandle_t cqueue_handler = xQueueCreate(10, buff_len);

    TaskHandle_t listen_handler;
    xTaskCreate(listen_task, "Listen Task", 4096, &cqueue_handler, 10, &listen_handler);

    TaskHandle_t output_handler;
    xTaskCreate(output_task, "Output Task", 4096, &cqueue_handler, 10, &output_handler);

    while(1){
        ESP_LOGI("INFO", "Keeping alive...");
        vTaskDelay(pdMS_TO_TICKS(10000));
    }

    return;
}