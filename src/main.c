#include <stdio.h>
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

int app_main(){
    //Output registers (0-31) W1TS
    volatile uint32_t* led_high = (uint32_t * ) 0x3FF44008;

    //Output registers (0-31) W1TC
    volatile uint32_t* led_low = (uint32_t * ) 0x3FF4400C;

    //Enable registers W1TS
    volatile uint32_t* output_enable = (uint32_t * ) 0x3FF44024;

    int on = 1 << 2;
    *output_enable = on;

    while(1){
        //set led to high
        *led_high = on;

        //wait 1 second
        vTaskDelay(pdMS_TO_TICKS(1000));

        //set led to low
        *led_low = on;

        //wait 1 second
        vTaskDelay(pdMS_TO_TICKS(1000));
    }

    return 0;
}