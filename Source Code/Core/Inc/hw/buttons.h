#ifndef BUTTONS_H
#define BUTTONS_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>

#define BUTTON_FILTER_COUNT	50
#define BUTTON_LONG_COUNT	500

#define KEYS_COUNT		4

#define BUTTON_0		0
#define BUTTON_1		1
#define BUTTON_2		2
#define BUTTON_3		3

/*
 * 0	1
 *  OLED
 * 2	3
 */

#define BUTTON_GPIO_0	GPIO_PIN_0
#define BUTTON_GPIO_1	GPIO_PIN_1
#define BUTTON_GPIO_2	GPIO_PIN_4
#define BUTTON_GPIO_3	GPIO_PIN_5

#define BUTTON_MENU	BUTTON_2
#define BUTTON_UP	BUTTON_1
#define BUTTON_DOWN	BUTTON_3
#define BUTTON_EXIT	BUTTON_0

void buttons_routine(void);
uint8_t buttons_get_button_pressed(unsigned char button);
uint8_t buttons_get_button_long(unsigned char button);
uint8_t buttons_get_button_release(unsigned char button);
void buttons_clear_button(unsigned char button);
void buttons_clear_all_buttons(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* BUTTONS_H */
