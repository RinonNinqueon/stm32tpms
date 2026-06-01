#include "hw\leds.h"

#include "stm32f1xx_hal.h"

void LEDs_SetState(uint8_t led, uint8_t state)
{
	if (led == 0)
		HAL_GPIO_WritePin(GPIOB, LEDS_0_PIN, state);
	else if (led == 1)
		HAL_GPIO_WritePin(GPIOB, LEDS_1_PIN, state);
}
