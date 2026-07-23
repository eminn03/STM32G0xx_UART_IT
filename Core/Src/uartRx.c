#include "../Inc/uartRx.h"
#include "stm32g070xx.h"
#include "stm32g0xx_hal.h"


static UART_HandleTypeDef* p_huart2;

static rawData_t rxData;

static uint8_t rxValue;
static uint8_t rxBuffIndex = 0;

static volatile bool dataReady;


static void uartRxAddToBuffer(uint8_t rxValue);


void uartRxInit(UART_HandleTypeDef* huart2){

    p_huart2 = huart2;
    dataReady = false;
    rxBuffIndex = 0;
 
    HAL_UART_ReceiverTimeout_Config(p_huart2, 30);
    HAL_UART_EnableReceiverTimeout(p_huart2);
    __HAL_UART_ENABLE_IT(p_huart2, UART_IT_RTO);   

    HAL_UART_Receive_IT(p_huart2, &rxValue, 1);
}

bool uartRxGetDataReady(){

    return dataReady;
}

void uartRxResetDataReady(){

    dataReady = false;
}

const uint8_t* uartRxGetBuffer(){

    return rxData.value;
}

int8_t uartRxSetBufferValue(uint8_t index, uint8_t value){

    if(index >= rxData.len)
        return -1;

    rxData.value[index] = value;
    return 0;
}

uint8_t uartRxGetDataLen(){

    return rxData.len;
}

rawData_t uartRxGetRawData(){

    return rxData;
}


void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart){

    uartRxAddToBuffer(rxValue);

    HAL_UART_Receive_IT(p_huart2, &rxValue, 1);
}

void uartRxTimeoutHandler(){
        
    if(__HAL_UART_GET_FLAG(p_huart2, UART_FLAG_RTOF)){
    
        __HAL_UART_CLEAR_FLAG(p_huart2, UART_FLAG_RTOF);

        if(!dataReady)
            rxBuffIndex = 0;
    }
}


static void uartRxAddToBuffer(uint8_t rxValue){

    if(rxBuffIndex == DATA_IDX_STRT){
     
        if(rxValue != DATA_STRT)
            return;
        
        rxData.value[rxBuffIndex] = rxValue;
        rxBuffIndex++;
    }
    else if(rxBuffIndex == DATA_IDX_LEN){
        
        if(rxValue < 3 || rxValue > BUFFER_SIZE){

            rxBuffIndex = 0;
            return;
        }
        rxData.len = rxValue;
        rxData.value[rxBuffIndex] = rxValue;
        rxBuffIndex++;
    }
    else if(rxBuffIndex == rxData.len - 1){
        
        if(rxValue == DATA_END){
            
            rxData.value[rxBuffIndex] = rxValue;
            dataReady = true;
        }

        rxBuffIndex = 0;
    }
    else {

        rxData.value[rxBuffIndex] = rxValue;
        rxBuffIndex++;
    }
}

