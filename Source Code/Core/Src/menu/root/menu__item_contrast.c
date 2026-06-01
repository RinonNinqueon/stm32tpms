#include "menu\menu.h"
#include "menu\root\menu_item_contrast.h"

#include "utils\preferences.h"

#include <string.h>

const MenuItem_t menu_item_contrast = {
		.MenuItemGetMax 	= menu_item_contrast_get_max,
		.MenuItemGetValue	= menu_item_contrast_get_value,
		.MenuItemSetValue	= menu_item_contrast_set_value,
		.MenuItemGetString	= menu_item_contrast_get_string,
		.MenuItemGetName	= menu_item_contrast_get_name
};

static const char * menu_strings_eng[] = {
		"Contrast",
};

static const char * menu_strings_rus[] = {
		"Контраст",
};

uint8_t menu_item_contrast_get_max(void)
{
	return 0xFF;
}

uint8_t menu_item_contrast_get_value(void)
{
	return preferences_get_value(PREFERENCES_CONTRAST);
}

void menu_item_contrast_set_value(uint8_t value)
{
	preferences_set_value(PREFERENCES_CONTRAST, value);
}

void menu_item_contrast_get_string(uint8_t selected, uint8_t value, char * str)
{
	str[0] = '\0';
}

void menu_item_contrast_get_name(char * str)
{
	uint8_t units = preferences_get_value(PREFERENCES_UNITS);

	if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_ENG)
		strcpy(str, menu_strings_eng[0]);
	else if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_RUS)
		strcpy(str, menu_strings_rus[0]);
}
