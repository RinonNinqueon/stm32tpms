#include "hw\buttons.h"

#include "stm32f1xx_hal.h"

static uint8_t buttons_pressed;
static uint8_t buttons_pressed_long;
static uint8_t buttons_released;
static uint16_t buttons_counter[KEYS_COUNT];

static void button_handler(uint8_t button, uint8_t state);

void buttons_routine(void)
{
	uint8_t state;

	state = HAL_GPIO_ReadPin(GPIOB, BUTTON_GPIO_0);
	button_handler(BUTTON_0, state);

	state = HAL_GPIO_ReadPin(GPIOB, BUTTON_GPIO_1);
	button_handler(BUTTON_1, state);

	state = HAL_GPIO_ReadPin(GPIOB, BUTTON_GPIO_2);
	button_handler(BUTTON_2, state);

	state = HAL_GPIO_ReadPin(GPIOB, BUTTON_GPIO_3);
	button_handler(BUTTON_3, state);
}

static void button_handler(uint8_t button, uint8_t state)
{
	if (state == 0)
	{
		if (buttons_counter[button] == BUTTON_FILTER_COUNT)             //if over filter count
			buttons_pressed |= 1 << button;                       		//Set pressed

		if (buttons_counter[button] < BUTTON_LONG_COUNT)                //Count till long press
			buttons_counter[button]++;
		if (buttons_counter[button] >= BUTTON_LONG_COUNT)               //if pressed long
			buttons_pressed_long |= 1 << button;                  		//Set long press
	}
	else
	{

        if (buttons_counter[button] > BUTTON_FILTER_COUNT)              //restore filter to shord press
            buttons_counter[button] = BUTTON_FILTER_COUNT;

        if (buttons_counter[button] > 0)                                //Decrease till zero
            buttons_counter[button]--;
        if (buttons_counter[button] == 1)
        {
//            if (!(buttons_pressed & (1 << button)) &&
//                !(buttons_pressed_long & (1 << button)))            	//we can clear before released be set
                buttons_released |= (1 << button);                  	//Set released
        }
	}
}

uint8_t buttons_get_button_pressed(unsigned char button)
{
    return (buttons_pressed & (1 << button)) ? 1 : 0;
}

uint8_t buttons_get_button_long(unsigned char button)
{
    return (buttons_pressed_long & (1 << button)) ? 1 : 0;
}

uint8_t buttons_get_button_release(unsigned char button)
{
    return (buttons_released & (1 << button)) ? 1 : 0;
}

void buttons_clear_button(unsigned char button)
{
	buttons_pressed 	 &= ~(1 << button);
    buttons_pressed_long &= ~(1 << button);
    buttons_released	 &= ~(1 << button);
}

void buttons_clear_all_buttons(void)
{
    buttons_pressed 	 = 0;
    buttons_pressed_long = 0;
    buttons_released 	 = 0;
}
