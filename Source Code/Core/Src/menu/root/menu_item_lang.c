#include "menu\menu.h"
#include "menu\root\menu_item_lang.h"

#include "utils\preferences.h"

#include <string.h>

const MenuItem_t menu_item_lang = {
		.MenuItemGetMax 	= menu_item_lang_get_max,
		.MenuItemGetValue	= menu_item_lang_get_value,
		.MenuItemSetValue	= menu_item_lang_set_value,
		.MenuItemGetString	= menu_item_lang_get_string,
		.MenuItemGetName	= menu_item_lang_get_name
};

static const char * menu_strings[] = {
		"Lang/Язык",
		"Русский",
		"English"
};

uint8_t menu_item_lang_get_max(void)
{
	return 2;
}

uint8_t menu_item_lang_get_value(void)
{
	if ((preferences_get_value(PREFERENCES_UNITS) & PREFERENCES_UNITS_LANG) == PREFERENCES_RUS)
		return MENU_VALUE_RUS;
	else if ((preferences_get_value(PREFERENCES_UNITS) & PREFERENCES_UNITS_LANG) == PREFERENCES_ENG)
		return MENU_VALUE_ENG;

	return 0;
}

void menu_item_lang_set_value(uint8_t value)
{
	uint8_t pref_value = preferences_get_value(PREFERENCES_UNITS);
	pref_value &= ~PREFERENCES_UNITS_LANG;
	pref_value |= value * PREFERENCES_UNITS_LANG;
	preferences_set_value(PREFERENCES_UNITS, pref_value);
}

void menu_item_lang_get_string(uint8_t selected, uint8_t value, char * str)
{
	uint8_t index = 1;

	if (selected)
		index += value;
	else
		index += menu_item_lang_get_value();

	strcpy(str, menu_strings[index]);
}

void menu_item_lang_get_name(char * str)
{
	strcpy(str, menu_strings[0]);
}
