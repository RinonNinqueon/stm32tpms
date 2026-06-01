#ifndef LEDS_H
#define LEDS_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>
#include "stm32f1xx_hal.h"

#define LEDS_0_PIN	GPIO_PIN_3
#define LEDS_1_PIN	GPIO_PIN_10

enum {
	LED_OFF=1,
	LED_ON=0
};

void LEDs_SetState(uint8_t led, uint8_t state);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* LEDS_H */
