#include <stdio.h>
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/uart.h"

#define BUFFER_SIZE 256


void app_main(){
    //Establishes UART (Universal Aschnychronous Reciever/Transmiter)
    uart_port_t port_num = UART_0;
    QueueHandle_t queue;
    uart_driver_install(port_num, BUFFER_SIZE, 0, BUFFER_SIZE, &queue, 0);


    while(1){
        printf("ESP32-Shell> ");
    }
}