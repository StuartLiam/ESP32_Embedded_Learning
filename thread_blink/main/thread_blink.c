#include <stdio.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "driver/gpio.h"


#define BLINK_LED_ONE 25
#define BLINK_LED_TWO 26
#define HIGH 1
#define LOW 0

void blink_one(void *pvParameter)
{
    gpio_reset_pin(BLINK_LED_ONE);
    gpio_set_direction(BLINK_LED_ONE,GPIO_MODE_OUTPUT);
    for (;;){
        gpio_set_level(BLINK_LED_ONE, HIGH);
            vTaskDelay(1000/portTICK_PERIOD_MS);
        gpio_set_level(BLINK_LED_ONE, LOW);
        vTaskDelay(1000/portTICK_PERIOD_MS);
    }
}
void blink_two(void *pvParameter)
{
   gpio_reset_pin(BLINK_LED_TWO);
    gpio_set_direction(BLINK_LED_TWO,GPIO_MODE_OUTPUT);
    for (;;){
        gpio_set_level(BLINK_LED_TWO, HIGH);
            vTaskDelay(1000/portTICK_PERIOD_MS);
        gpio_set_level(BLINK_LED_TWO, LOW);
        vTaskDelay(1000/portTICK_PERIOD_MS);
    }
}


void app_main()
{
    xTaskCreate(&blink_one, "blink_one", configMINIMAL_STACK_SIZE, NULL, 1, NULL);
    xTaskCreate(&blink_two, "blink_two", configMINIMAL_STACK_SIZE, NULL,1,NULL );
    for (;;)
    {
        // Infinite loop to prevent the main function from returning
        vTaskDelay(1000/portTICK_PERIOD_MS);
    }
}