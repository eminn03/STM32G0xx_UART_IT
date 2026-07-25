#include "../Inc/uartTx.h"


static UART_HandleTypeDef* p_huart2;
static rawData_t rawText;


void uartTxInit(UART_HandleTypeDef* huart2){

    p_huart2 = huart2;
}


void uartTxTransmitACK(rawData_t* text){

    rawText = *text;
    rawText.value[DATA_IDX_PRIO] = 0x01;
    HAL_UART_Transmit_IT(p_huart2, rawText.value , rawText.len);
}

void uartTxTransmitERR(rawData_t* text){

    rawText = *text;
    rawText.value[DATA_IDX_PRIO] = 0x00;
    HAL_UART_Transmit_IT(p_huart2, rawText.value , rawText.len);
}
