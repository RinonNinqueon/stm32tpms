#include "menu\menu.h"
#include "menu\root\menu_item_timeout.h"

#include "utils\preferences.h"
#include "utils\utils.h"

#include <string.h>

const MenuItem_t menu_item_timeout = {
		.MenuItemGetMax 	= menu_item_timeout_get_max,
		.MenuItemGetValue	= menu_item_timeout_get_value,
		.MenuItemSetValue	= menu_item_timeout_set_value,
		.MenuItemGetString	= menu_item_timeout_get_string,
		.MenuItemGetName	= menu_item_timeout_get_name
};

static const char * menu_strings_eng[] = {
		"Timeout",
		"sec",
		"Off"
};

static const char * menu_strings_rus[] = {
		"Время ожидания",
		"сек",
		"Выкл"
};

uint8_t menu_item_timeout_get_max(void)
{
	return 99;
}

uint8_t menu_item_timeout_get_value(void)
{
	return preferences_get_value(PREFERENCES_TIMEOUT);
}

void menu_item_timeout_set_value(uint8_t value)
{
	preferences_set_value(PREFERENCES_TIMEOUT, value);
}

void menu_item_timeout_get_string(uint8_t selected, uint8_t value, char * str)
{
	uint8_t units = preferences_get_value(PREFERENCES_UNITS);
	uint8_t index;

	if (selected)
		index = value;
	else
		index = menu_item_timeout_get_value();

	if (index > 0)
	{
		index = uint2str(index, str);
		str[index++] = ' ';
		str[index++] = '\0';

		if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_ENG)
			strcat(str, menu_strings_eng[1]);
		else if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_RUS)
			strcat(str, menu_strings_rus[1]);
	}
	else
	{
		if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_ENG)
			strcpy(str, menu_strings_eng[2]);
		else if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_RUS)
			strcpy(str, menu_strings_rus[2]);
	}
}

void menu_item_timeout_get_name(char * str)
{
	uint8_t units = preferences_get_value(PREFERENCES_UNITS);

	if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_ENG)
		strcpy(str, menu_strings_eng[0]);
	else if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_RUS)
		strcpy(str, menu_strings_rus[0]);
}
