#include "menu\menu.h"
#include "menu\root\menu_item_id.h"

#include "utils\preferences.h"

#include <string.h>

const MenuItem_t menu_item_id = {
		.MenuItemGetMax 	= menu_item_id_get_max,
		.MenuItemGetValue	= menu_item_id_get_value,
		.MenuItemSetValue	= menu_item_id_set_value,
		.MenuItemGetString	= menu_item_id_get_string,
		.MenuItemGetName	= menu_item_id_get_name
};

static const char * menu_strings_eng[] = {
		"TPMS ID Setup",
		"Select"
};

static const char * menu_strings_rus[] = {
		"Настройка TPMS",
		"Перейти"
};

uint8_t menu_item_id_get_max(void)
{
	return 1;
}

uint8_t menu_item_id_get_value(void)
{
	return 0;
}

void menu_item_id_set_value(uint8_t value)
{
	return;
}

void menu_item_id_get_string(uint8_t selected, uint8_t value, char * str)
{
	uint8_t units = preferences_get_value(PREFERENCES_UNITS);

	if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_ENG)
		strcpy(str, menu_strings_eng[1]);
	else if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_RUS)
		strcpy(str, menu_strings_rus[1]);
}

void menu_item_id_get_name(char * str)
{
	uint8_t units = preferences_get_value(PREFERENCES_UNITS);

	if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_ENG)
		strcpy(str, menu_strings_eng[0]);
	else if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_RUS)
		strcpy(str, menu_strings_rus[0]);
}
