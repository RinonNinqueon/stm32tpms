#include "menu\menu.h"
#include "menu\change\menu_change.h"

#include "data\tpms_data.h"
#include "hw\buttons.h"
#include "ui\dialog.h"
#include "ui\display.h"
#include "utils\preferences.h"
#include "utils\status.h"

#include <string.h>

/*
 * Tire1	1 2 3 4   2 3 4   3 4   4
 * TIre2	0 0 0 0   1 1 1   2 2   3
 */

const Menu_t menu_change = {
		.MenuButtonUp		= menu_change_button_up,
		.MenuButtonDown 	= menu_change_button_down,
		.MenuButtonMenu 	= menu_change_button_menu,
		.MenuButtonExit 	= menu_change_button_exit,
		.MenuDisplay		= menu_change_display,
		.MenuGetStatusName	= menu_change_get_status_name
};

static const char * menu_strings_eng[] = {
		"Wheels Swap",
		"Swapped"
};

static const char * menu_strings_rus[] = {
		"Поменять местами",
		"Замена выполнена"
};

void menu_change_button_up(uint8_t * menu_item, uint32_t * value)
{
	buttons_clear_button(BUTTON_UP);
	status_set_display_update();

	if (menu_is_selected())
	{
		uint8_t tire1 = *value & 0x0F;
		uint8_t tire2 = (*value >> 4) & 0x0F;

		if (tire1 > tire2 + 1)
			tire1--;
		else if (tire2 > 0)
		{
			tire1 = TPMS_TIRE_SP;
			tire2--;
		}
		else
		{
			tire1 = TPMS_TIRE_SP;
			tire2 = TPMS_TIRE_RR;
		}

		*value = tire1 | (tire2 << 4);
	}
	else
	{
		menu_enter(MENU_LEVEL_LEARN);
		*value = 0xFF;
	}
}

void menu_change_button_down(uint8_t * menu_item, uint32_t * value)
{
	buttons_clear_button(BUTTON_DOWN);
	status_set_display_update();

	if (menu_is_alert())
	{

	}
	else if (menu_is_selected())
	{
		uint8_t tire1 = *value & 0x0F;
		uint8_t tire2 = (*value >> 4) & 0x0F;

		if (tire1 < TPMS_TIRE_SP)
			tire1++;
		else if (tire2 < TPMS_TIRE_RR)
		{
			tire2++;
			tire1 = tire2 + 1;
		}
		else
		{
			tire1 = TPMS_TIRE_FR;
			tire2 = TPMS_TIRE_FL;
		}
		*value = tire1 | (tire2 << 4);
	}
	else
	{
		menu_enter(MENU_LEVEL_IDLE);
		*value = 0;
	}
}

void menu_change_button_menu(uint8_t * menu_item, uint32_t * value)
{
	buttons_clear_button(BUTTON_MENU);
	status_set_display_update();

	if (menu_is_alert())
	{
		menu_dealert();
	}
	else if (menu_is_selected())
	{
		uint8_t tire1 = *value & 0x0F;
		uint8_t tire2 = (*value >> 4) & 0x0F;

		uint8_t season = preferences_get_value(PREFERENCES_UNITS) & PREFERENCES_UNITS_SEASON;

		tpms_exchange(tire1, tire2);
		tpms_save_ids(season);

		menu_alert();
	}
	else
	{
		menu_select();
		*value = 1;
	}
}

void menu_change_button_exit(uint8_t * menu_item, uint32_t * value)
{
	buttons_clear_button(BUTTON_EXIT);
	status_set_display_update();

	if (menu_is_alert())
	{
		menu_dealert();
	}
	else if (menu_is_selected())
	{
		menu_deselect();
		*value = 0;
	}
	else
		menu_enter(MENU_LEVEL_IDLE);
}

void menu_change_display(uint8_t menu_item, uint32_t value)
{
	uint8_t tire1 = value & 0x0F;
	uint8_t tire2 = (value >> 4) & 0x0F;

	display_draw_change_screen(tire1, tire2);

	if (menu_is_alert())
	{
		char str[17];
		uint8_t units = preferences_get_value(PREFERENCES_UNITS);

		if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_ENG)
			strcpy(str, menu_strings_eng[1]);
		else if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_RUS)
			strcpy(str, menu_strings_rus[1]);

		display_draw_alert(str, 16);
	}
}

void menu_change_get_status_name(char * str)
{
	uint8_t units = preferences_get_value(PREFERENCES_UNITS);

	if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_ENG)
		strcpy(str, menu_strings_eng[0]);
	else if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_RUS)
		strcpy(str, menu_strings_rus[0]);
}
