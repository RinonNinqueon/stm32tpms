#include "menu\menu.h"
#include "menu\root\menu_item_tire_set.h"

#include "data\tpms_data.h"
#include "utils\preferences.h"

#include <string.h>

const MenuItem_t menu_item_tire_set = {
		.MenuItemGetMax 	= menu_item_tire_set_get_max,
		.MenuItemGetValue	= menu_item_tire_set_get_value,
		.MenuItemSetValue	= menu_item_tire_set_set_value,
		.MenuItemGetString	= menu_item_tire_set_get_string,
		.MenuItemGetName	= menu_item_tire_set_get_name
};

static const char * menu_strings_eng[] = {
		"Set of Tires",
		"Summer",
		"Winter"
};

static const char * menu_strings_rus[] = {
		"Набор колёс",
		"Лето",
		"Зима",
};

uint8_t menu_item_tire_set_get_max(void)
{
	return 2;
}

uint8_t menu_item_tire_set_get_value(void)
{
	if ((preferences_get_value(PREFERENCES_UNITS) & PREFERENCES_UNITS_SEASON) == PREFERENCES_SUMMER)
		return 0;
	else if ((preferences_get_value(PREFERENCES_UNITS) & PREFERENCES_UNITS_SEASON) == PREFERENCES_WINTER)
		return 1;

	return 0;
}

void menu_item_tire_set_set_value(uint8_t value)
{
	uint8_t pref_value = preferences_get_value(PREFERENCES_UNITS);
	pref_value &= ~PREFERENCES_UNITS_SEASON;
	pref_value |= value * PREFERENCES_UNITS_SEASON;
	preferences_set_value(PREFERENCES_UNITS, pref_value);

	tpms_data_init();
}

void menu_item_tire_set_get_string(uint8_t selected, uint8_t value, char * str)
{
	uint8_t units = preferences_get_value(PREFERENCES_UNITS);
	uint8_t index = 1;

	if (selected)
		index += value;
	else
		index += menu_item_tire_set_get_value();

	if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_ENG)
		strcpy(str, menu_strings_eng[index]);
	else if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_RUS)
		strcpy(str, menu_strings_rus[index]);
}

void menu_item_tire_set_get_name(char * str)
{
	uint8_t units = preferences_get_value(PREFERENCES_UNITS);

	if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_ENG)
		strcpy(str, menu_strings_eng[0]);
	else if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_RUS)
		strcpy(str, menu_strings_rus[0]);
}
