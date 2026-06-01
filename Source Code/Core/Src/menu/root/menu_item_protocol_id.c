#include "menu\menu.h"
#include "menu\root\menu_item_protocol_id.h"

#include "decode\tpms_decode.h"
#include "hw\eeprom.h"
#include "utils\preferences.h"

#include <string.h>

const MenuItem_t menu_item_protocol_id = {
		.MenuItemGetMax 	= menu_item_protocol_id_get_max,
		.MenuItemGetValue	= menu_item_protocol_id_get_value,
		.MenuItemSetValue	= menu_item_protocol_id_set_value,
		.MenuItemGetString	= menu_item_protocol_id_get_string,
		.MenuItemGetName	= menu_item_protocol_id_get_name
};

static const char * menu_strings_eng[] = {
		"TPMS Protocol"
};

static const char * menu_strings_rus[] = {
		"Протокол TPMS"
};

uint8_t menu_item_protocol_id_get_max(void)
{
	return eeprom_get_protocol_count();
}

uint8_t menu_item_protocol_id_get_value(void)
{
	return preferences_get_value(PREFERENCES_PROTOCOL_ID);
}

void menu_item_protocol_id_set_value(uint8_t value)
{
	preferences_set_value(PREFERENCES_PROTOCOL_ID, value);
}

void menu_item_protocol_id_get_string(uint8_t selected, uint8_t value, char * str)
{
	uint8_t index;

	if (selected)
		index = value;
	else
		index = menu_item_protocol_id_get_value();

	eeprom_read_protocol_name(index, str);
}

void menu_item_protocol_id_get_name(char * str)
{
	uint8_t units = preferences_get_value(PREFERENCES_UNITS);

	if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_ENG)
		strcpy(str, menu_strings_eng[0]);
	else if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_RUS)
		strcpy(str, menu_strings_rus[0]);
}
