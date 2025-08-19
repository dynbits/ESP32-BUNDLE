set(app_sources src/wifi_scan.c src/wifi_funcs.c src/uart_funcs.c)

idf_component_register(SRCS ${app_sources}
                       INCLUDE_DIRS include
                       PRIV_REQUIRES nvs_flash esp_wifi esp_driver_uart)
