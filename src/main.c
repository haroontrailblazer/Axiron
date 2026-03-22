#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

#define SOL1 GPIO_NUM_18  // D18
#define SOL2 GPIO_NUM_19  // D19
#define SOL3 GPIO_NUM_21  // D21
#define SOL4 GPIO_NUM_22  // D22

static const gpio_num_t pins[] = {SOL1, SOL2, SOL3, SOL4};

void init_gpio()
{
    gpio_config_t io_conf = {
        .mode = GPIO_MODE_OUTPUT,
        .pin_bit_mask = 0,
        .pull_down_en = 0,
        .pull_up_en = 0,
        .intr_type = GPIO_INTR_DISABLE
    };

    for (int i = 0; i < 4; i++) {
        io_conf.pin_bit_mask |= (1ULL << pins[i]);
    }

    gpio_config(&io_conf);
}

void play_note(gpio_num_t pin, int duration)
{
    gpio_set_level(pin, 1);
    vTaskDelay(pdMS_TO_TICKS(duration));
    gpio_set_level(pin, 0);
}

void xylophone_task(void *arg)
{
    while (1)
    {
        play_note(SOL1, 150);
        play_note(SOL2, 150);
        play_note(SOL3, 150);
        play_note(SOL4, 150);

        vTaskDelay(pdMS_TO_TICKS(300));

        play_note(SOL4, 150);
        play_note(SOL3, 150);
        play_note(SOL2, 150);
        play_note(SOL1, 150);

        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void app_main(void)
{
    init_gpio();

    xTaskCreate(
        xylophone_task,
        "xylophone_task",
        2048,
        NULL,
        5,
        NULL
    );
}