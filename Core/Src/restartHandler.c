#include "../Inc/restartHandler.h"
#include "stm32g0xx_hal.h"


void restartDevice(){

    NVIC_SystemReset();
}
