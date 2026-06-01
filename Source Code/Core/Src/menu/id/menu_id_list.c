#include "menu\menu.h"
#include "menu\id\menu_id_list.h"

#include "data\table.h"
#include "data\tpms_data.h"
#include "hw\buttons.h"
#include "ui\display_menu.h"
#include "utils\preferences.h"
#include "utils\status.h"
#include "utils\utils.h"

#include <string.h>

const Menu_t menu_id_list = {
		.MenuButtonUp		= menu_id_list_button_up,
		.MenuButtonDown 	= menu_id_list_button_down,
		.MenuButtonMenu 	= menu_id_list_button_menu,
		.MenuButtonExit 	= menu_id_list_button_exit,
		.MenuDisplay		= menu_id_list_display,
		.MenuGetStatusName	= menu_id_list_get_status_name
};


void menu_id_list_button_up(uint8_t * menu_item, uint32_t * value)
{
	buttons_clear_button(BUTTON_UP);
	status_set_display_update();

	if (*menu_item > 0)
		*menu_item = *menu_item - 1;
	else
		*menu_item = table_get_rows()-1;
}

void menu_id_list_button_down(uint8_t * menu_item, uint32_t * value)
{
	buttons_clear_button(BUTTON_DOWN);
	status_set_display_update();

	if (*menu_item < table_get_rows()-1)
		*menu_item = *menu_item + 1;
	else
		*menu_item = 0;
}

void menu_id_list_button_menu(uint8_t * menu_item, uint32_t * value)
{
	uint8_t tire = *value;
	uint8_t row = *menu_item;
	uint8_t season = preferences_get_value(PREFERENCES_UNITS) & PREFERENCES_UNITS_SEASON;
	uint32_t id = table_get_cell_uint32(row, 0);	//TODO: replace with get id from protocol array of functions

	buttons_clear_button(BUTTON_MENU);
	status_set_display_update();

	tpms_set_id(tire, id);
	tpms_save_ids(season);
	status_end_learn();

	menu_enter(MENU_LEVEL_LEARN);

	*menu_item = 0;
	*value = 0xFF;
}

void menu_id_list_button_exit(uint8_t * menu_item, uint32_t * value)
{
	buttons_clear_button(BUTTON_EXIT);
	status_set_display_update();

	status_end_learn();
	menu_enter(MENU_LEVEL_LEARN);

	*menu_item = 0;
	*value = 0xFF;
}

void menu_id_list_display(uint8_t menu_item, uint32_t value)
{
	display_draw_list(menu_item);
}

void menu_id_list_get_status_name(char * str)
{
	str[0] = '\0';
}

//-----------------------------------------

