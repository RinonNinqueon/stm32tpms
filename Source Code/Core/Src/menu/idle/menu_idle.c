#include "menu\menu.h"
#include "menu\idle\menu_idle.h"

#include "data\tpms_data.h"
#include "decode\tpms_decode.h"
#include "hw\buttons.h"
#include "ui\blink.h"
#include "ui\display.h"
#include "utils\status.h"

const Menu_t menu_idle = {
		.MenuButtonUp		= menu_idle_button_up,
		.MenuButtonDown 	= menu_idle_button_down,
		.MenuButtonMenu 	= menu_idle_button_menu,
		.MenuButtonExit 	= menu_idle_button_exit,
		.MenuDisplay		= menu_idle_display,
		.MenuGetStatusName	= menu_idle_get_status_name
};

void menu_idle_button_up(uint8_t * menu_item, uint32_t * value)
{
	buttons_clear_button(BUTTON_UP);
	status_set_display_update();

	if (menu_is_selected())
	{
		if (*menu_item > 0)
			*menu_item = *menu_item - 1;
		else
			*menu_item = TPMS_TIRE_RR;
	}
	else
	{
		blink_clear_all();
		menu_enter(MENU_LEVEL_CHANGE);
		*value = 0;
	}
}

void menu_idle_button_down(uint8_t * menu_item, uint32_t * value)
{
	buttons_clear_button(BUTTON_DOWN);
	status_set_display_update();

	if (menu_is_selected())
	{
		if (*menu_item < TPMS_TIRE_RR)
			*menu_item = *menu_item + 1;
		else
			*menu_item = 0;
	}
	else
	{
		blink_clear_all();
		menu_enter(MENU_LEVEL_LEARN);
		*value = 0xFF;
	}
}

void menu_idle_button_menu(uint8_t * menu_item, uint32_t * value)
{
	buttons_clear_button(BUTTON_MENU);
	status_set_display_update();

	if (menu_is_selected())
	{
		blink_clear_all();
		menu_enter(MENU_LEVEL_GRAPH);
		*value = 0;
	}
	else
	{
		menu_select();
		blink_set(BLINK_TIRE);
		*menu_item = 0;
	}
}

void menu_idle_button_exit(uint8_t * menu_item, uint32_t * value)
{
	buttons_clear_button(BUTTON_EXIT);
	status_set_display_update();

	if (menu_is_selected())
	{
		blink_clear(BLINK_TIRE);
		menu_deselect();
	}
}

void menu_idle_display(uint8_t menu_item, uint32_t value)
{
	if (menu_is_selected())
		display_draw_home_screen(menu_item);
	else
		display_draw_home_screen(0xFF);
}

void menu_idle_get_status_name(char * str)
{
	tpms_protocol_get_name(str);
}
