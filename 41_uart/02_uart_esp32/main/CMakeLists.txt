idf_component_register(SRCS "main.c" "protocol.c" "button_fsm.c"
                       INCLUDE_DIRS "."
                       REQUIRES esp_driver_uart esp_driver_gpio esp_timer)
