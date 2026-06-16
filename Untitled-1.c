#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

#define LED_PIN    GPIO_NUM_13
#define BUTTON_PIN GPIO_NUM_12

void app_main(void)
{
    gpio_reset_pin(LED_PIN);
    gpio_set_direction(LED_PIN, GPIO_MODE_OUTPUT);

    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << BUTTON_PIN),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&io_conf);

    while (1)
    {
    int state = gpio_get_level(BUTTON_PIN);
    printf("Button: %d\n", state);

    if (state == 0)
        gpio_set_level(LED_PIN, 0);
    else
        gpio_set_level(LED_PIN, 1);

    vTaskDelay(pdMS_TO_TICKS(200));
    }
}