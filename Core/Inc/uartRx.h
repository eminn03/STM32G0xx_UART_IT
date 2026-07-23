#ifndef UART_RX_H
#define UART_RX_H

#include <stdbool.h>
#include <stdint.h>
#include "stm32g0xx_hal.h"
#include "../Inc/dataDefinitons.h"


void uartRxInit(UART_HandleTypeDef* huart2);
int8_t uartRxSetBufferValue(uint8_t index, uint8_t value);
const uint8_t* uartRxGetBuffer();
uint8_t uartRxGetDataLen();
bool uartRxGetDataReady();
void uartRxResetDataReady();
rawData_t uartRxGetRawData();
void uartRxTimeoutHandler();


#endif
