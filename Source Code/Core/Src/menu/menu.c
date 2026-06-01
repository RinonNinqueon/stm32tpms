#include "menu\menu.h"
#include "menu\root\menu_root.h"

#include "menu\id\menu_item_tire_id.h"

#include "data\tpms_data.h"
#include "decode\tpms_decode.h"
#include "hw\buttons.h"
#include "hw\eeprom.h"
#include "ui\blink.h"
#include "utils\preferences.h"
#include "utils\status.h"
#include "utils\utils.h"

#include <string.h>

static uint8_t menu_level = MENU_LEVEL_IDLE;			//idle, menu and submenus
static uint8_t menu_selected = 0;		//highlight menu item
static uint32_t menu_value = 0;			//menu item value

const Menu_t * MenuItems[] = {
		&menu_idle,
		&menu_root,
		&menu_id,
		&menu_change,
		&menu_learn,
		&menu_id_list,
		&menu_graph
};

const MenuItem_t * MenuRootItems[] = {
		&menu_item_protocol_id,
		&menu_item_id,
		&menu_item_tire_set,
		&menu_item_usb,
		&menu_item_timeout,
		&menu_item_alarm_l,
		&menu_item_alarm_h,
		&menu_item_temp,
		&menu_item_pres,
		&menu_item_lang,
		&menu_item_contrast,
		&menu_item_default,
		&menu_item_restart
};

void menu_routine(void)
{
	uint8_t level = menu_get_level();
	if (level >= MENU_COUNT)
		return;

	if (buttons_get_button_pressed(BUTTON_UP))
		MenuItems[level]->MenuButtonUp(&menu_selected, &menu_value);

	if (buttons_get_button_pressed(BUTTON_DOWN))
		MenuItems[level]->MenuButtonDown(&menu_selected, &menu_value);

	if (buttons_get_button_long(BUTTON_MENU))
	{
		if (menu_get_level() == MENU_LEVEL_IDLE && !menu_is_selected())
		{
			status_set_display_update();
			blink_clear_all();
			menu_enter(MENU_LEVEL_MENU);
			menu_selected = 0;
			menu_value = 0;
		}
		if (buttons_get_button_release(BUTTON_MENU))
			buttons_clear_button(BUTTON_MENU);
	}
	else if (buttons_get_button_pressed(BUTTON_MENU) && buttons_get_button_release(BUTTON_MENU))
		MenuItems[level]->MenuButtonMenu(&menu_selected, &menu_value);

	if (buttons_get_button_pressed(BUTTON_EXIT))
		MenuItems[level]->MenuButtonExit(&menu_selected, &menu_value);
}

void menu_display(void)
{
	uint8_t level = menu_get_level();
	if (level >= MENU_COUNT)
		return;

	MenuItems[level]->MenuDisplay(menu_selected, menu_value);
}

void menu_get_status_name(char * str)
{
	uint8_t level = menu_get_level();
	if (level >= MENU_COUNT)
		return;

	MenuItems[level]->MenuGetStatusName(str);
}

void menu_get_string(uint8_t selected, char * str)
{
	if (menu_get_level() == MENU_LEVEL_MENU)
	{
		if (selected >= MENU_MAIN_COUNT)
		{
			str[0] = '\0';
			return;
		}

		if (MenuRootItems[selected]->MenuItemGetName != NULL)
			MenuRootItems[selected]->MenuItemGetName(str);
	}
	else if (menu_get_level() == MENU_LEVEL_ID)
	{
		if (selected >= MENU_ID_COUNT)
		{
			str[0] = '\0';
			return;
		}

		menu_item_tire_id_get_name(selected, str);
	}
}

uint8_t menu_get_selected(void)
{
	return menu_selected;
}

uint8_t menu_get_value(void)
{
	return menu_value;
}

void menu_enter(uint8_t new_menu_level)
{
    menu_level = new_menu_level;
}

void menu_get_value_char(uint8_t selected, char * str)
{
	uint8_t is_selected;

	if (menu_get_level() == MENU_LEVEL_MENU)
	{
		if (selected >= MENU_MAIN_COUNT)
		{
			str[0] = '\0';
			return;
		}

		is_selected = menu_selected == selected && menu_is_selected() ? 1: 0;

		if (MenuRootItems[selected]->MenuItemGetString != NULL)
			MenuRootItems[selected]->MenuItemGetString(is_selected, menu_value, str);
	}
	else if (menu_get_level() == MENU_LEVEL_ID)
	{
		if (selected >= MENU_ID_COUNT)
		{
			str[0] = '\0';
			return;
		}

		is_selected = menu_selected == selected && menu_is_selected() ? 1: 0;
		menu_item_tire_id_get_string(selected, is_selected, menu_value, str);
	}
}

uint8_t menu_get_max_value(uint8_t index)
{
	if (index >= MENU_MAIN_COUNT)
		return 0;

	if (MenuRootItems[index]->MenuItemGetMax != NULL)
		return MenuRootItems[index]->MenuItemGetMax();

	return 0;
}

uint32_t menu_load_value(uint8_t selected)
{
	if (menu_get_level() == MENU_LEVEL_MENU)
	{
		if (selected >= MENU_MAIN_COUNT)
			return 0;

		if (MenuRootItems[selected]->MenuItemGetValue != NULL)
			return MenuRootItems[selected]->MenuItemGetValue();
	}
	else if (menu_get_level() == MENU_LEVEL_ID)
	{
		if (selected >= MENU_ID_COUNT)
			return 0;

		return menu_item_tire_id_get_value(selected);

	}

	return 0;
}

void menu_save_value(uint8_t selected, uint32_t value)
{
	if (menu_get_level() == MENU_LEVEL_MENU)
	{
		if (selected >= MENU_MAIN_COUNT)
			return;

		if (MenuRootItems[selected]->MenuItemSetValue != NULL)
			MenuRootItems[selected]->MenuItemSetValue(value);
	}
	else if (menu_get_level() == MENU_LEVEL_ID)
	{
		if (selected >= MENU_ID_COUNT)
			return;

		menu_item_tire_id_set_value(selected, value);
	}
}

uint8_t menu_get_level(void)
{
	return menu_level & (~(MENU_SELECTED_BIT | MENU_ALERT_BIT | MENU_DIALOG_BIT));
}

//--------------------------------------------

void menu_select(void)
{
	menu_level |= MENU_SELECTED_BIT;
}

void menu_deselect(void)
{
	menu_level &= ~MENU_SELECTED_BIT;
}

uint8_t menu_is_selected(void)
{
	return menu_level & MENU_SELECTED_BIT ? 1 : 0;
}

//--------------------------------------------

void menu_alert(void)
{
	menu_level |= MENU_ALERT_BIT;
}

void menu_dealert(void)
{
	menu_level &= ~MENU_ALERT_BIT;
}

uint8_t menu_is_alert(void)
{
	return menu_level & MENU_ALERT_BIT ? 1 : 0;
}

//--------------------------------------------

void menu_dialog(void)
{
	menu_level |= MENU_DIALOG_BIT;
}

void menu_dedialog(void)
{
	menu_level &= ~MENU_DIALOG_BIT;
}

uint8_t menu_is_dialog(void)
{
	return menu_level & MENU_DIALOG_BIT ? 1 : 0;
}
