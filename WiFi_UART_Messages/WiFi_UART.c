/**
 * Copyright (c) 2022 Raspberry Pi (Trading) Ltd.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdio.h>

#include "pico/stdlib.h"
#include "pico/cyw43_arch.h"

int main() {
    stdio_init_all();

    if (cyw43_arch_init()) {
        printf("failed to initialise\n");
        return 1;
    }

    cyw43_arch_enable_sta_mode();

    // Crear una variable llamada message_num = 0
    int message_num = 0;
    // Crear un estado booleano llamado led_state = false
    bool led_state = false;
    while(true) {
        printf("Message number: %d\n", message_num++);
        // Check if message_num is the last number available
        if (message_num > 254) {
            printf("Last message number reached: %d\n", message_num);
            // Reset message_num to 0
            message_num = 0;
        }
        // Cambiar el estado del LED
        led_state = !led_state;
        // Encender o apagar el LED según el estado
        cyw43_arch_gpio_put(CYW43_WL_GPIO_LED_PIN, led_state);
        // Esperar 100 mili segundos
        sleep_ms(100);
    }

    cyw43_arch_deinit();
    return 0;
}
