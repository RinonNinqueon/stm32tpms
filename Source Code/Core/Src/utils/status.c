#include "utils\status.h"

#define STATUS_BIT_CONNECTED	0
#define STATUS_BIT_REQUEST		1
#define STATUS_BIT_EEPROM_FOUND	2
#define STATUS_BIT_EEPROM_OK	3
#define STATUS_BIT_BLINK		4
#define STATUS_BIT_BLINK_EN		5
#define STATUS_BIT_RADIO_OK		6
#define STATUS_BIT_LEARN		7

static uint8_t status_register = 0;

uint8_t status_get_uart_connected(void)
{
	return (status_register & (1 << STATUS_BIT_CONNECTED)) ? 1 : 0;
}

void status_set_uart_connect(void)
{
	status_register |= 1 << STATUS_BIT_CONNECTED;
}

void status_set_uart_disconnect(void)
{
	status_register &= ~(1 << STATUS_BIT_CONNECTED);
}

//------------------------------------

uint8_t status_get_display_update(void)
{
	return (status_register & (1 << STATUS_BIT_REQUEST)) ? 1 : 0;
}

void status_set_display_update(void)
{
	status_register |= 1 << STATUS_BIT_REQUEST;
}

void status_clr_display_update(void)
{
	status_register &= ~(1 << STATUS_BIT_REQUEST);
}

//------------------------------------

uint8_t status_is_eeprom_exists(void)
{
	return (status_register & (1 << STATUS_BIT_EEPROM_FOUND)) ? 1 : 0;
}

void status_set_eeprom_exists(void)
{
	status_register |= 1 << STATUS_BIT_EEPROM_FOUND;
}

void status_set_eeprom_not_found(void)
{
	status_register &= ~(1 << STATUS_BIT_EEPROM_FOUND);
}

//------------------------------------

uint8_t status_get_eeprom_data_ok(void)
{
	return (status_register & (1 << STATUS_BIT_EEPROM_OK)) ? 1 : 0;
}

void status_set_eeprom_data_ok(void)
{
	status_register |= 1 << STATUS_BIT_EEPROM_OK;
}

void status_set_eeprom_data_error(void)
{
	status_register &= ~(1 << STATUS_BIT_EEPROM_OK);
}

//------------------------------------

uint8_t status_eeprom_is_ok(void)
{
	return status_is_eeprom_exists() & status_get_eeprom_data_ok();
}

//------------------------------------

void status_blink(void)
{
	status_register ^= (1 << STATUS_BIT_BLINK);
}

uint8_t status_get_blink(void)
{
	if ((status_register & (1 << STATUS_BIT_BLINK_EN)))
		return (status_register & (1 << STATUS_BIT_BLINK)) ? 1 : 0;
	else
		return 1;
}

void status_blink_enable(void)
{
	status_register |= 1 << STATUS_BIT_BLINK_EN;
	status_register &= ~(1 << STATUS_BIT_BLINK);		//reset blink to zero
}


void status_blink_disable(void)
{
	status_register &= ~(1 << STATUS_BIT_BLINK_EN);
}

uint8_t status_is_blink_enabled(void)
{
	return (status_register & (1 << STATUS_BIT_BLINK_EN)) ? 1 : 0;
}

//------------------------------------

void status_set_radio_ok(void)
{
	status_register |= 1 << STATUS_BIT_RADIO_OK;
}

void status_set_radio_not_found(void)
{
	status_register &= ~(1 << STATUS_BIT_RADIO_OK);
}

uint8_t status_is_radio_ok(void)
{
	return (status_register & (1 << STATUS_BIT_RADIO_OK)) ? 1 : 0;
}

//------------------------------------

void status_start_learn(void)
{
	status_register |= 1 << STATUS_BIT_LEARN;
}

void status_end_learn(void)
{
	status_register &= ~(1 << STATUS_BIT_LEARN);
}

uint8_t status_is_learning(void)
{
	return (status_register & (1 << STATUS_BIT_LEARN)) ? 1 : 0;
}
