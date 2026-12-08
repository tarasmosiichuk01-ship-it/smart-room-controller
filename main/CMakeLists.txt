idf_component_register(SRCS "button.cpp" "buzzer.cpp" "debouncer.cpp" "led.cpp" "main.cpp" "pwm_led.cpp" "rgb_led.cpp"
                       PRIV_REQUIRES    esp_driver_gpio esp_driver_ledc)
