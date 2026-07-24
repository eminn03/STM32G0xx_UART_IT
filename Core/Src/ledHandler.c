#include "../Inc/ledHandler.h"
#include "stm32g0xx_hal.h"


static volatile bool resetRequired = false;


bool ledON(){

    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
    return true;
}

void ledOFF(){

    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
}

bool ledBlink(uint8_t count, uint16_t delay){

	typedef enum{
		LED_INIT,
		LED_HIGH,
		LED_LOW
	} ledState;

	static ledState state = LED_INIT;
	static uint8_t blinkCount = 0;
	static uint16_t timer = 0;

    if(resetRequired){

        resetRequired = false;
        state = LED_INIT;
        blinkCount = 0;
        timer = 0;
    }

	if(state != LED_INIT)
		if(HAL_GetTick() - timer < delay)
			return true;

	timer = HAL_GetTick();

	switch (state){

		case LED_INIT:
			state = LED_HIGH;
			HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
			break;

		case LED_HIGH:
			state = LED_LOW;
			HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
			break;

		case LED_LOW:
			state = LED_HIGH;
			blinkCount++;
			HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
			break;
	}

	if(blinkCount >= count){

		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
        return false;
	}

    return true;
}

void ledReset(){

    resetRequired = true;
}

