#include <stdio.h>
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/uart.h"
#include <string.h>

//Allows up to 256 Keys in our buffer
#define BUFFER_SIZE 256

//Longest command + '\0'
#define LINE_SIZE 256

//Token Struct for parser
typedef struct {
    char* tokens[3];
    int token_count;
} Token;

//run commands
int run_command(Token token){
    if(token.token_count == 0){
        return 1;
    } else if(strcmp(token.tokens[0], "help") == 0){
        printf("peek [address]\n");
        printf("poke [address]\n");
        return 0;
    } else if (strcmp(token.tokens[0], "peek") == 0){
        if(token.token_count != 2){
            printf("Incorrect number of arguments: %d given\n", token.token_count);
        } else {
            printf("Peek!\n");
            return 0;
        }
    } else if (strcmp(token.tokens[0], "poke") == 0) {
        if(token.token_count != 3){
            printf("Incorrect number of arguments: %d given\n", token.token_count);
        } else {
            printf("Poke!\n");
            return 0;
        }
    } else {
        printf("Unknown Command: %s\n", token.tokens[0]);
        return 1;
    }
    return 0;
}

//Splits our line into seperate tokens
Token parser(char* line){
    Token token_container;
    token_container.token_count = 0;

    char* token = strtok(line, " ,;");
        while(token != NULL){
            token_container[token_container.token_count] = token;
            token_container.token_count++;
            token = strtok(NULL, " ,;");
        }
    return token_container;
    }
}


void app_main(){
    //Which UART port we are using
    const uart_port_t port_num = UART_NUM_0;

    //Establishes UART (Universal Aschnychronous Reciever/Transmiter)
    //Checks that driver installation was succesful
    ESP_ERROR_CHECK(uart_driver_install(port_num, BUFFER_SIZE, 0, 0, NULL, 0));

    //input key
    char key;

    //Shell Prompt
    printf("ESP32-Shell> ");
    fflush(stdout);

    //"Line" for storing keys
    char line[LINE_SIZE];
    int line_len = 0;

    //Read inputs from bare-metal shell
    while(1){
        //Reads keys from the buffer (stdin): UART port to use, address
        //of input key, number of bytes to expect, and time to wait for
        //an input (100 ms)
        int bytes_read = uart_read_bytes(port_num, &key, 1, pdMS_TO_TICKS(100));
        
        //Input could not be read
        if(bytes_read < 0){
            fprintf(stderr, "Could not read from stdin.\n");
        } else if (bytes_read == 0){
            //no input
            continue;
        } else if (key == '\n'){
            continue;
        } else if(key == '\b'){
            if(line_len == 0){
                continue;
            } else {
                printf("\b \b");
                line_len--;
            }
        } else {
            //check if user pressed return/enter
            if(key == '\r'){
                line[line_len] = '\0';
                printf("%c", '\n');
                Token tokens = parser(line);
                run_command(tokens);
                printf("ESP32-Shell> ");
                line_len = 0;
                fflush(stdout);
            } else {
            //something besides return
                if((line_len + 1) < LINE_SIZE){
                    line[line_len] = key;
                    line_len++;
                    //Prints each key as we type
                    printf("%c", key);
                }
            }
        }
        fflush(stdout);
    } 
}