#include "menu\menu.h"
#include "menu\root\menu_item_temp.h"

#include "utils\preferences.h"

#include <string.h>

const MenuItem_t menu_item_temp = {
		.MenuItemGetMax 	= menu_item_temp_get_max,
		.MenuItemGetValue	= menu_item_temp_get_value,
		.MenuItemSetValue	= menu_item_temp_set_value,
		.MenuItemGetString	= menu_item_temp_get_string,
		.MenuItemGetName	= menu_item_temp_get_name
};

static const char * menu_strings_eng[] = {
		"Temp Units",
};

static const char * menu_strings_rus[] = {
		"Ед изм температ.",
};

static const char * menu_strings_temp[] = {
		"`C",
		"`F"
};

uint8_t menu_item_temp_get_max(void)
{
	return 2;
}

uint8_t menu_item_temp_get_value(void)
{
	if ((preferences_get_value(PREFERENCES_UNITS) & PREFERENCES_UNITS_TEMP) == PREFERENCES_TEMP_C)
		return MENU_VALUE_C;
	else if ((preferences_get_value(PREFERENCES_UNITS) & PREFERENCES_UNITS_TEMP) == PREFERENCES_TEMP_F)
		return MENU_VALUE_F;

	return 0;
}

void menu_item_temp_set_value(uint8_t value)
{
	uint8_t pref_value = preferences_get_value(PREFERENCES_UNITS);
	pref_value &= ~PREFERENCES_UNITS_TEMP;
	pref_value |= value * PREFERENCES_UNITS_TEMP;
	preferences_set_value(PREFERENCES_UNITS, pref_value);
}

void menu_item_temp_get_string(uint8_t selected, uint8_t value, char * str)
{
	uint8_t index = 0;

	if (selected)
		index = value;
	else
		index = menu_item_temp_get_value();

	if (index == MENU_VALUE_C)
		strcpy(str, menu_strings_temp[0]);
	else if (index == MENU_VALUE_F)
		strcpy(str, menu_strings_temp[1]);
}

void menu_item_temp_get_name(char * str)
{
	uint8_t units = preferences_get_value(PREFERENCES_UNITS);

	if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_ENG)
		strcpy(str, menu_strings_eng[0]);
	else if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_RUS)
		strcpy(str, menu_strings_rus[0]);
}
