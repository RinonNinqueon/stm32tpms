#include "menu\menu.h"
#include "menu\root\menu_root.h"
#include "menu\root\menu_item_default.h"
#include "menu\root\menu_item_restart.h"

#include "decode\tpms_decode.h"
#include "hw\buttons.h"
#include "hw\eeprom.h"
#include "ui\dialog.h"
#include "ui\display_menu.h"
#include "utils\preferences.h"
#include "utils\status.h"

#include "main.h"
#include "sh1122.h"

#include <string.h>

const Menu_t menu_root = {
		.MenuButtonUp		= menu_root_button_up,
		.MenuButtonDown 	= menu_root_button_down,
		.MenuButtonMenu 	= menu_root_button_menu,
		.MenuButtonExit 	= menu_root_button_exit,
		.MenuDisplay		= menu_root_display,
		.MenuGetStatusName	= menu_root_get_status_name
};

static const char * menu_strings_eng[] = {
		"Settings",
};

static const char * menu_strings_rus[] = {
		"Настройки"
};

void menu_root_button_up(uint8_t * menu_item, uint32_t * value)
{
	buttons_clear_button(BUTTON_UP);
	status_set_display_update();

	if (menu_is_selected())
	{
		if (*menu_item == MENU_ITEM_CONTRAST)
		{
			if (*value > 8)
				*value = *value - 8;
			else if (*value > 0)
				*value = 0;
			SH1122_SetContrast(*value);
		}
		else
		{
			if (*value > 0)
				*value = *value - 1;
			else
				*value = menu_get_max_value(*menu_item) - 1;
		}
	}
	else
	{
		if (*menu_item > 0)
			*menu_item = *menu_item - 1;
		else
			*menu_item = MENU_MAIN_COUNT-1;
	}
}

void menu_root_button_down(uint8_t * menu_item, uint32_t * value)
{
	buttons_clear_button(BUTTON_DOWN);
	status_set_display_update();

	if (menu_is_selected())
	{
		if (*menu_item == MENU_ITEM_CONTRAST)
		{
			if (*value < menu_get_max_value(*menu_item)-8)
				*value = *value + 8;
			else if (*value < menu_get_max_value(*menu_item)-1)
				*value = menu_get_max_value(*menu_item);
			SH1122_SetContrast(*value);
		}
		else
		{
			if (*value < menu_get_max_value(*menu_item)-1)
				*value = *value + 1;
			else
				*value = 0;
		}
	}
	else
	{
		if (*menu_item < MENU_MAIN_COUNT-1)
			*menu_item = *menu_item + 1;
		else
			*menu_item = 0;
	}
}

void menu_root_button_menu(uint8_t * menu_item, uint32_t * value)
{
	status_set_display_update();
	buttons_clear_button(BUTTON_MENU);

	if (menu_is_selected())
	{
		if (*menu_item == MENU_ITEM_ID_SETUP)
		{
			menu_enter(MENU_LEVEL_ID);
			*menu_item = 0;
		}
		else if (*menu_item == MENU_ITEM_DEFAULT)
		{
			if (*value == MENU_VALUE_NO)
				menu_enter(MENU_LEVEL_MENU);
			else if (*value == MENU_VALUE_YES)
			{
				eeprom_restore_defaults();
				NVIC_SystemReset();
			}
		}
		else if (*menu_item == MENU_ITEM_RESTART)
		{
			if (*value == MENU_VALUE_NO)
				menu_enter(MENU_LEVEL_MENU);
			else if (*value == MENU_VALUE_YES)
				NVIC_SystemReset();
		}
	}
	else
	{
		menu_select();
		*value = menu_load_value(*menu_item);
	}
}

void menu_root_button_exit(uint8_t * menu_item, uint32_t * value)
{
	status_set_display_update();
	buttons_clear_button(BUTTON_EXIT);

	if (menu_is_selected())
	{
		menu_save_value(*menu_item, *value);
		preferences_save();

		if (*menu_item == MENU_ITEM_PROTOCOL)
		{
			main_timers_stop();
			tpms_decoder_init();
			main_timers_start();
		}

		menu_deselect();
	}
	else
	{
		menu_enter(MENU_LEVEL_IDLE);
		*menu_item = 0;
		*value = 0;
	}
}

void menu_root_display(uint8_t menu_item, uint32_t value)
{
	display_draw_menu(MENU_LEVEL_MENU, menu_item, value);

	if (menu_is_selected() && menu_item == MENU_ITEM_RESTART)
	{
		char title[20];
		char label1[4];
		char label2[4];

		menu_item_restart_get_name(title);
		menu_item_restart_get_string(1, 0, label1);
		menu_item_restart_get_string(1, 1, label2);
		display_draw_dialog(value, title, 20, label1, 4, label2, 4);
	}
	else if (menu_is_selected() && menu_item == MENU_ITEM_DEFAULT)
	{
		char title[20];
		char label1[4];
		char label2[4];

		menu_item_default_get_name(title);
		menu_item_default_get_string(1, 0, label1);
		menu_item_default_get_string(1, 1, label2);
		display_draw_dialog(value, title, 20, label1, 4, label2, 4);
	}
}

void menu_root_get_status_name(char * str)
{
	uint8_t units = preferences_get_value(PREFERENCES_UNITS);

	if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_ENG)
		strcpy(str, menu_strings_eng[0]);
	else if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_RUS)
		strcpy(str, menu_strings_rus[0]);
}
