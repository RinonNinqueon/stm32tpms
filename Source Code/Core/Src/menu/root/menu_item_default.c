#include "menu\menu.h"
#include "menu\root\menu_item_default.h"

#include "utils\preferences.h"

#include <string.h>

const MenuItem_t menu_item_default = {
		.MenuItemGetMax 	= menu_item_default_get_max,
		.MenuItemGetValue	= NULL,
		.MenuItemSetValue	= NULL,
		.MenuItemGetString	= menu_item_default_get_string,
		.MenuItemGetName	= menu_item_default_get_name
};

static const char * menu_strings_eng[] = {
		"Reset Defaults & ID",
		"Enter",
		"No",
		"Yes"
};

static const char * menu_strings_rus[] = {
		"Сброс настр. и ID",
		"Выбрать",
		"Нет",
		"Да",
};

uint8_t menu_item_default_get_max(void)
{
	return 2;
}

void menu_item_default_get_string(uint8_t selected, uint8_t value, char * str)
{
	uint8_t units = preferences_get_value(PREFERENCES_UNITS);
	uint8_t index = 1;

	if (selected)
		index = 2 + value;

	if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_ENG)
		strcpy(str, menu_strings_eng[index]);
	else if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_RUS)
		strcpy(str, menu_strings_rus[index]);
}

void menu_item_default_get_name(char * str)
{
	uint8_t units = preferences_get_value(PREFERENCES_UNITS);

	if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_ENG)
		strcpy(str, menu_strings_eng[0]);
	else if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_RUS)
		strcpy(str, menu_strings_rus[0]);
}
