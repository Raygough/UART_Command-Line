#include <stdio.h>
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/uart.h"

#define BUFFER_SIZE 256


void app_main(){
    //Which UART port we are using
    const uart_port_t port_num = UART_NUM_0;

    //Establishes UART (Universal Aschnychronous Reciever/Transmiter)
    //Checks that driver installation was succesful
    ESP_ERROR_CHECK(uart_driver_install(port_num, BUFFER_SIZE, 0, 0, NULL, 0));

    //Key
    char key;

    //Shell Prompt
    printf("ESP32-Shell> ");
    fflush(stdout);

    //Read inputs from bare-metal shell
    while(1){
        //Reads keys from the buffer (stdin)
        int bytes_read = uart_read_bytes(port_num, &key, 1, pdMS_TO_TICKS(100));
        if(bytes_read < 0){
            fprintf(stderr, "Could not read from stdin.\n");
        } else if (bytes_read == 0){
            continue;
        } else {
            printf("%c", key);
        }
        fflush(stdout);
    }
}