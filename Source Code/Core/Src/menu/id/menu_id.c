#include "menu\menu.h"
#include "menu\id\menu_id.h"

#include "data\tpms_data.h"
#include "hw\buttons.h"
#include "ui\blink.h"
#include "ui\display_menu.h"
#include "utils\preferences.h"
#include "utils\status.h"

#include <string.h>

const Menu_t menu_id = {
		.MenuButtonUp		= menu_id_button_up,
		.MenuButtonDown 	= menu_id_button_down,
		.MenuButtonMenu 	= menu_id_button_menu,
		.MenuButtonExit 	= menu_id_button_exit,
		.MenuDisplay		= menu_id_display,
		.MenuGetStatusName	= menu_id_get_status_name
};

static const char * menu_strings_eng[] = {
		"ID Manual Setup",
};

static const char * menu_strings_rus[] = {
		"Ручная настройка ID"
};

static uint8_t sub_selected = 0;

void menu_id_button_up(uint8_t * menu_item, uint32_t * value)
{
	buttons_clear_button(BUTTON_UP);
	status_set_display_update();

	if (menu_is_selected())
	{
		uint32_t shift = 28 - sub_selected * 4;
		if (((*value) & (0xF << shift)) > 0)
			*value = *value - (1 << shift);
		else
			*value = * value | (0xF << shift);
	}
	else
	{
		if (*menu_item > 0)
			*menu_item = *menu_item - 1;
		else
			*menu_item = MENU_ID_COUNT-1;
	}
}

void menu_id_button_down(uint8_t * menu_item, uint32_t * value)
{
	buttons_clear_button(BUTTON_DOWN);
	status_set_display_update();

	if (menu_is_selected())
	{
		uint32_t shift = 28 - sub_selected * 4;
		if (((*value) & (0xF << shift)) < (0xF << shift))
			*value = *value + (1 << shift);
		else
			*value = *value & (~(0xF << shift));
	}
	else
	{
		if (*menu_item < MENU_ID_COUNT-1)
			*menu_item = *menu_item + 1;
		else
			*menu_item = 0;
	}
}

void menu_id_button_menu(uint8_t * menu_item, uint32_t * value)
{
	buttons_clear_button(BUTTON_MENU);
	status_set_display_update();

	if (menu_is_selected())
	{
		if (sub_selected < 7)
			sub_selected = sub_selected + 1;
		else
			sub_selected = 0;
	}
	else
	{
		sub_selected = 0;
		*value = menu_load_value(*menu_item);
		menu_select();
		blink_set(BLINK_MENU);
	}
}

void menu_id_button_exit(uint8_t * menu_item, uint32_t * value)
{
	buttons_clear_button(BUTTON_EXIT);
	status_set_display_update();

	if (menu_is_selected())
	{
		uint8_t season = preferences_get_value(PREFERENCES_UNITS) & PREFERENCES_UNITS_SEASON;

		menu_deselect();

		menu_save_value(*menu_item, *value);
		tpms_save_ids(season);

		blink_clear_all();
		menu_enter(MENU_LEVEL_ID);
	}
	else
	{
		menu_enter(MENU_LEVEL_MENU);
		*menu_item = MENU_ITEM_ID_SETUP;
		*value = 0;
	}
}

void menu_id_display(uint8_t menu_item, uint32_t value)
{
	display_draw_menu(MENU_LEVEL_ID, menu_item, blink() ? sub_selected : -1);
}

void menu_id_get_status_name(char * str)
{
	uint8_t units = preferences_get_value(PREFERENCES_UNITS);

	if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_ENG)
		strcpy(str, menu_strings_eng[0]);
	else if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_RUS)
		strcpy(str, menu_strings_rus[0]);
}
