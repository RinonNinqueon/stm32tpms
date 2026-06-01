#include "menu\menu.h"
#include "menu\idle\menu_graph.h"

#include "data\tpms_data.h"
#include "decode\tpms_decode.h"
#include "hw\buttons.h"
#include "ui\display.h"
#include "ui\display_graph.h"
#include "utils\preferences.h"
#include "utils\status.h"

#include <string.h>

const Menu_t menu_graph = {
		.MenuButtonUp		= menu_graph_button_up,
		.MenuButtonDown 	= menu_graph_button_down,
		.MenuButtonMenu 	= menu_graph_button_menu,
		.MenuButtonExit 	= menu_graph_button_exit,
		.MenuDisplay		= menu_graph_display,
		.MenuGetStatusName	= menu_graph_get_status_name
};

static const char * menu_strings_eng[] = {
		"Front Left",
		"Front Right",
		"Rear Left",
		"Rear Right",
		"Spare",
		"Pressure",
		"Temperature"
};

static const char * menu_strings_rus[] = {
		"Переднее левое",
		"Переднее правое",
		"Заднее левое",
		"Заднее правое",
		"Запаска",
		"Давление",
		"Температура"
};

void menu_graph_button_up(uint8_t * menu_item, uint32_t * value)
{
	buttons_clear_button(BUTTON_UP);
	status_set_display_update();

	if (*menu_item > 0)
		*menu_item = *menu_item - 1;
	else
		*menu_item = TPMS_TIRE_RR;
}

void menu_graph_button_down(uint8_t * menu_item, uint32_t * value)
{
	buttons_clear_button(BUTTON_DOWN);
	status_set_display_update();

	if (*menu_item < TPMS_TIRE_RR)
		*menu_item = *menu_item + 1;
	else
		*menu_item = 0;
}

void menu_graph_button_menu(uint8_t * menu_item, uint32_t * value)
{
	buttons_clear_button(BUTTON_MENU);
	status_set_display_update();

	if (*value < 1)
		*value = *value + 1;
	else
		*value = 0;
}

void menu_graph_button_exit(uint8_t * menu_item, uint32_t * value)
{
	buttons_clear_button(BUTTON_EXIT);
	status_set_display_update();

	menu_enter(MENU_LEVEL_IDLE);
	menu_select();
	*value = 0;
}

void menu_graph_display(uint8_t menu_item, uint32_t value)
{
	if (value == 0)
		display_draw_graph_pres(menu_item);
	else
		display_draw_graph_temp(menu_item);
}

void menu_graph_get_status_name(char * str)
{
	uint8_t units = preferences_get_value(PREFERENCES_UNITS);
	uint8_t menu_item = menu_get_selected();
	uint8_t value = menu_get_value();
//	char title[32] = {0};

	if (value > 1)	value = 1;

	if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_ENG)
	{
		strcpy(str, menu_strings_eng[menu_item]);
		strcat(str, ": ");
		strcat(str, menu_strings_eng[5 + value]);
	}
	else if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_RUS)
	{
		strcpy(str, menu_strings_rus[menu_item]);
		strcat(str, ": ");
		strcat(str, menu_strings_rus[5 + value]);
	}
}
