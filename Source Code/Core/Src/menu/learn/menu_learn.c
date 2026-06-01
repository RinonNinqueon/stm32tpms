#include "menu\menu.h"
#include "menu\learn\menu_learn.h"

#include "data\tpms_data.h"
#include "data\table.h"
#include "decode\tpms_decode.h"
#include "hw\buttons.h"
#include "ui\blink.h"
#include "ui\display.h"
#include "utils\preferences.h"
#include "utils\status.h"

#include <string.h>

const Menu_t menu_learn = {
		.MenuButtonUp		= menu_learn_button_up,
		.MenuButtonDown 	= menu_learn_button_down,
		.MenuButtonMenu 	= menu_learn_button_menu,
		.MenuButtonExit 	= menu_learn_button_exit,
		.MenuDisplay		= menu_learn_display,
		.MenuGetStatusName	= menu_learn_get_status_name
};

static const char * menu_strings_eng[] = {
		"Sensor Learning",
};

static const char * menu_strings_rus[] = {
		"Привязка датчиков"
};

void menu_learn_button_up(uint8_t * menu_item, uint32_t * value)
{
	buttons_clear_button(BUTTON_UP);
	status_set_display_update();

	if (menu_is_selected())
	{
		if (*value > 0)
			*value = *value - 1;
		else
			*value = TPMS_TIRE_RR;
	}
	else
		menu_enter(MENU_LEVEL_IDLE);
}

void menu_learn_button_down(uint8_t * menu_item, uint32_t * value)
{
	buttons_clear_button(BUTTON_DOWN);
	status_set_display_update();

	if (menu_is_selected())
	{
		if (*value < TPMS_TIRE_RR)
			*value = *value + 1;
		else
			*value = TPMS_TIRE_FL;
	}
	else
		menu_enter(MENU_LEVEL_CHANGE);
}

void menu_learn_button_menu(uint8_t * menu_item, uint32_t * value)
{
	buttons_clear_button(BUTTON_MENU);
	status_set_display_update();

	if (menu_is_selected())
	{
		menu_enter(MENU_LEVEL_ID_LIST);
		menu_deselect();
		blink_clear_all();
		tpms_protocol_init_table();
		status_start_learn();
	}
	else
	{
		menu_select();
		blink_set(BLINK_TIRE);
		*value = 0;
	}
}

void menu_learn_button_exit(uint8_t * menu_item, uint32_t * value)
{
	buttons_clear_button(BUTTON_EXIT);
	status_set_display_update();

	if (menu_is_selected())
	{
		menu_deselect();
		blink_clear_all();
		*value = 0xFF;
	}
	else
		menu_enter(MENU_LEVEL_IDLE);
}

void menu_learn_display(uint8_t menu_item, uint32_t value)
{
	display_draw_learn_screen(value);
}

void menu_learn_get_status_name(char * str)
{
	uint8_t units = preferences_get_value(PREFERENCES_UNITS);

	if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_ENG)
		strcpy(str, menu_strings_eng[0]);
	else if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_RUS)
		strcpy(str, menu_strings_rus[0]);
}
