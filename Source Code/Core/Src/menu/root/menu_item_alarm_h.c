#include "menu\menu.h"
#include "menu\root\menu_item_alarm_h.h"

#include "utils\preferences.h"
#include "utils\utils.h"

#include <string.h>

const MenuItem_t menu_item_alarm_h = {
		.MenuItemGetMax 	= menu_item_alarm_h_get_max,
		.MenuItemGetValue	= menu_item_alarm_h_get_value,
		.MenuItemSetValue	= menu_item_alarm_h_set_value,
		.MenuItemGetString	= menu_item_alarm_h_get_string,
		.MenuItemGetName	= menu_item_alarm_h_get_name
};

static const char * menu_strings_eng[] = {
		"Alert High Pres"
};

static const char * menu_strings_rus[] = {
		"Высокое давление"
};

uint8_t menu_item_alarm_h_get_max(void)
{
	return 0xFF;
}

uint8_t menu_item_alarm_h_get_value(void)
{
	return preferences_get_value(PREFERENCES_P_ALERT_H);
}

void menu_item_alarm_h_set_value(uint8_t value)
{
	preferences_set_value(PREFERENCES_P_ALERT_H, value);
}

void menu_item_alarm_h_get_string(uint8_t selected, uint8_t value, char * str)
{
	uint8_t units = preferences_get_value(PREFERENCES_UNITS);
	uint8_t index = 1;
	float value_f;

	if ((units & PREFERENCES_UNITS_PRES) == PREFERENCES_PRES_PSI)
	{
		if (selected)
			value_f = pressure_psi(value);
		else
			value_f = pressure_psi(menu_item_alarm_h_get_value());

		index = float2str(value_f, str);

		str[index++] = ' ';
		str[index++] = 'P';
		str[index++] = 'S';
		str[index++] = 'I';
	}
	else if ((units & PREFERENCES_UNITS_PRES) == PREFERENCES_PRES_BAR)
	{
		if (selected)
			value_f = pressure_bar(value);
		else
			value_f = pressure_bar(menu_item_alarm_h_get_value());

		index = float2str(value_f, str);

		str[index++] = ' ';
		str[index++] = 'B';
		str[index++] = 'a';
		str[index++] = 'r';

	}
	str[index++] = '\0';
}

void menu_item_alarm_h_get_name(char * str)
{
	uint8_t units = preferences_get_value(PREFERENCES_UNITS);

	if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_ENG)
		strcpy(str, menu_strings_eng[0]);
	else if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_RUS)
		strcpy(str, menu_strings_rus[0]);
}
