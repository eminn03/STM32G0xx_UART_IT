#include <stdint.h>
#include "../Inc/uartRx.h"
#include "../Inc/dataDefinitons.h"
#include "stm32g0xx_hal.h"
#include "stm32g0xx_hal_gpio.h"
#include "stm32g0xx_hal_uart.h"
#include "stm32g0xx_hal_uart_ex.h"


static UART_HandleTypeDef* p_huart2;

static uint8_t rxValue;
static uint8_t rxBuff[BUFFER_SIZE];
static uint8_t rxBuffIndex = 0;
static uint8_t rxDataLen;

static volatile bool dataReady;


static void uartRxAddToBuffer(uint8_t rxValue);


void uartRxInit(UART_HandleTypeDef* huart2){

    p_huart2 = huart2;
    dataReady = false;

    HAL_UART_Receive_IT(p_huart2, &rxValue, 1);
}

bool uartRxGetDataReady(){

    return dataReady;
}

void uartRxResetDataReady(){

    dataReady = false;
}

const uint8_t* uartRxGetBuffer(){

    return rxBuff;
}

int8_t uartRxSetBufferValue(uint8_t index, uint8_t value){

    if(index >= rxDataLen)
        return -1;

    rxBuff[index] = value;
}

uint8_t uartRxGetDataLen(){

    return rxDataLen;
}



void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size){

    uartRxAddToBuffer(rxValue);

    HAL_UART_Receive_IT(p_huart2, &rxValue, 1);
}


static void uartRxAddToBuffer(uint8_t rxValue){

    if(rxBuffIndex == DATA_IDX_STRT){
     
        if(rxValue != DATA_STRT)
            return;
        
        rxBuff[rxBuffIndex] = rxValue;
        rxBuffIndex++;
    }
    else if(rxBuffIndex == DATA_IDX_LEN){
        
        if(rxValue <= BUFFER_SIZE)
            rxDataLen = rxValue;
        else
            rxDataLen = BUFFER_SIZE;

        rxBuff[rxBuffIndex] = rxValue;
        rxBuffIndex++;
    }
    else if(rxBuffIndex == rxDataLen - 1){
        
        if(rxValue == DATA_END){
            
            rxBuff[rxBuffIndex] = rxValue;
            dataReady = true;
        }

        rxBuffIndex = 0;
    }
    else {

        rxBuff[rxBuffIndex] = rxValue;
        rxBuffIndex++;
    }
}

