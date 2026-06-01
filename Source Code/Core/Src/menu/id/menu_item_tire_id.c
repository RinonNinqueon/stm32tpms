#include "menu\menu.h"
#include "menu\id\menu_item_tire_id.h"

#include "data\tpms_data.h"
#include "utils\preferences.h"
#include "utils\utils.h"

#include <string.h>

static const char * menu_strings_eng[] = {
		"Front Left",
		"Front Right",
		"Rear Left",
		"Rear Right",
		"Spare"
};

static const char * menu_strings_rus[] = {
		"Перед. лев.",
		"Перед. прав.",
		"Зад. лев.",
		"Зад. прав.",
		"Запаска"
};

uint8_t menu_item_tire_id_get_max(void)
{
	return 0xFF;
}

uint32_t menu_item_tire_id_get_value(uint8_t tire)
{
	return tpms_get_id(tire);
}

void menu_item_tire_id_set_value(uint8_t tire, uint32_t value)
{
	tpms_set_id(tire, value);
}

void menu_item_tire_id_get_string(uint8_t tire, uint8_t selected, uint32_t value, char * str)
{
	uint32_t index = 0;
	uint8_t length;

	if (selected)
		index = value;
	else
		index = menu_item_tire_id_get_value(tire);

	length = uint32str(index, str);
	str[length] = '\0';
}

void menu_item_tire_id_get_name(uint8_t tire, char * str)
{
	uint8_t units = preferences_get_value(PREFERENCES_UNITS);

	if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_ENG)
		strcpy(str, menu_strings_eng[tire]);
	else if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_RUS)
		strcpy(str, menu_strings_rus[tire]);
}
