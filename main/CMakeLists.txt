idf_component_register(SRCS "button.cpp" "buzzer.cpp" "debouncer.cpp" "dht11.cpp" "lcd1602.cpp" "led.cpp" "light_sensor.cpp" "main.cpp" "motion_sensor.cpp" "pwm_led.cpp" "relay.cpp" "rgb_led.cpp"
                       PRIV_REQUIRES    esp_driver_gpio esp_driver_ledc esp_adc esp_timer esp_driver_i2c)
