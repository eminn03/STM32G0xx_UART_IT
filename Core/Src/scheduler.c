#include "../Inc/scheduler.h"
#include "stm32g0xx_hal.h"
#include "../Inc/dataDefinitons.h"
#include "../Inc/dataCheck.h"
#include "../Inc/uartRx.h"
#include "../Inc/uartTx.h"


void scheduler(){

    if(uartRxGetDataReady()){

        uartRxResetDataReady();

        HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_5);

        rawData_t text = uartRxGetRawData();

        if(checkData(&text)){
            
            uartTxTransmitACK(&text);
        }
        else {

            uartTxTransmitERR(&text);
        }
        
    }

}
