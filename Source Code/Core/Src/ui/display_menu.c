#include "ui\display_menu.h"
#include "ui\display.h"

#include "data\data_types.h"
#include "data\table.h"
#include "menu\menu.h"
#include "ui\blink.h"
#include "utils\counters.h"
#include "utils\status.h"
#include "utils\utils.h"

static uint8_t scroll_position =  0;
static uint8_t scroll_max =  0;

#define SCROLL_DEAD_ZONE	3
#define VALUE_MAX_LENGTH	14

static uint8_t display_table_get_col_width(uint8_t col);
static void display_draw_selectors(uint8_t x, uint8_t y);
static void display_draw_slider(uint8_t x, uint8_t y,  uint8_t value, uint8_t selected);
static void display_draw_text(char * str, uint8_t x, uint8_t y, uint8_t selected, uint8_t accent);
static void display_draw_text_scroll(char * str, uint8_t x, uint8_t y, uint8_t selected);

void display_draw_menu(uint8_t level, uint8_t selected, uint8_t value)
{
	uint8_t item_id;
	uint8_t start_id = (selected / MENU_ON_SCREEN_SELECT) * MENU_ON_SCREEN_SELECT;
	uint8_t end_id = start_id + MENU_ON_SCREEN_DISPL;

	if (level == MENU_LEVEL_MENU)
	{
		if (end_id > MENU_MAIN_COUNT)
			end_id = MENU_MAIN_COUNT;
	}
	else if (level == MENU_LEVEL_ID)
	{
		if (end_id > MENU_ID_COUNT)
			end_id = MENU_ID_COUNT;
	}

	for (item_id = start_id; item_id < end_id; item_id++)
	{
		char menu_string[32] = {0};
		uint8_t x = 0;
		uint8_t y = 0;
		int8_t char_accent = -1;
//----MENU----
		menu_get_string(item_id, menu_string);
		y = item_id - start_id;
		y = DISPLAY_CONTENT_Y + y * 11;

		SH1122_SetCursor(DISPLAY_LINE_MARGIN0, y);
		SH1122_WriteString(menu_string, 20, Font10x15);

//----vALUE----
		menu_get_value_char(item_id, menu_string);

		if (level == MENU_LEVEL_ID && menu_is_selected() && item_id == selected)
			char_accent = value;		//blink one character

		x = (SH1122_WIDTH >> 1) + 10 + DISPLAY_LINE_MARGIN0;

		if (level == MENU_LEVEL_MENU && item_id == MENU_ITEM_CONTRAST)
		{
			uint8_t slider_value;

			if (item_id == selected && menu_is_selected())
				slider_value = value;
			else
				slider_value = menu_load_value(item_id);
			display_draw_slider(x, y, slider_value, item_id == selected);
		}
		else if (level == MENU_LEVEL_MENU && item_id == MENU_ITEM_PROTOCOL)
			display_draw_text_scroll(menu_string, x, y, item_id == selected);
		else
			display_draw_text(menu_string, x, y, item_id == selected, char_accent);
	}

	SH1122_DrawLine(SH1122_WIDTH / 2, 13, SH1122_WIDTH / 2, SH1122_HEIGHT, 0xF);
}

void display_draw_list(uint8_t selected)
{
	uint8_t row, col;
	uint8_t x = 0;
	uint8_t y = 0;
	uint8_t length = 0;

	uint8_t start_row = (selected / MENU_ON_SCREEN_SELECT) * MENU_ON_SCREEN_SELECT;
	uint8_t end_row = start_row + MENU_ON_SCREEN_DISPL;

	if (end_row > table_get_rows())
		end_row = table_get_rows();

	SH1122_DrawLine(0, 11, SH1122_WIDTH, 11, 0xF);

//	Status Bar
	for (col = 0; col < table_get_cols(); col++)
	{
		char str[8] = {0};

		if (col == 0)
			x += DISPLAY_LINE_MARGIN0;
		else
			x += DISPLAY_LINE_MARGIN1;

		table_get_col_name(col, str);

		SH1122_SetCursor(x, 0);
		SH1122_WriteString(str, 4, Font8x12);

		x += display_table_get_col_width(col);
		x += DISPLAY_LINE_MARGIN1;	//from value to line

		SH1122_DrawLine(x, 0, x, SH1122_HEIGHT, 0xF);
	}

	for (row = start_row; row < end_row; row++)
	{
		x = DISPLAY_LINE_MARGIN0;
		y = row - start_row;
		y = DISPLAY_CONTENT_Y + y * 11;

		for (col = 0; col < table_get_cols(); col++)
		{
			char str[8] = {0};

			length = table_get_cell_str(row, col, str);

			if (length < 8)
				str[length] = '\0';

			SH1122_SetCursor(x, y);
			SH1122_WriteString(str, length, Font10x15);

			x += display_table_get_col_width(col);
			x += DISPLAY_LINE_MARGIN1;	//from value to line
			x += DISPLAY_LINE_MARGIN1;	//from line to value
		}

		if (row == selected)
		{
			SH1122_SetCursor(1, y);
			SH1122_DrawChar('>', Font10x15, 0, 0);
		}
	}
}

static uint8_t display_table_get_col_width(uint8_t col)
{
	switch (table_get_col_type(col))
	{
		case TYPE_UINT32:
			return 8 * 7;
		case TYPE_UINT16:
			return 6 * 7;
		case TYPE_UINT8:
		case TYPE_INT8:
			return 3 * 7;
		case TYPE_FLOAT:
			return 4 * 7;
		case TYPE_BYTE:
			return 2 * 7;
		default:
			return 2 * 7;
	}
}

//----ELEMENTS----

static void display_draw_selectors(uint8_t x, uint8_t y)
{
	SH1122_SetCursor(1, y);
	SH1122_DrawChar('>', Font10x15, 0, 0);

	if (menu_get_level() == MENU_LEVEL_MENU && menu_is_selected())
	{
		SH1122_SetCursor(SH1122_WIDTH / 2 + DISPLAY_LINE_MARGIN0, y);
		SH1122_DrawChar('<', Font10x15, 0, 0);

		if (x < SH1122_WIDTH - DISPLAY_LINE_MARGIN0)
		{
			SH1122_SetCursor(x + DISPLAY_LINE_MARGIN0, y);
			SH1122_DrawChar('>', Font10x15, 0, 0);
		}
	}
}

static void display_draw_text(char * str, uint8_t x, uint8_t y, uint8_t selected, uint8_t accent)
{
	uint8_t x1;

	SH1122_SetCursor(x, y);
	if (selected)
	{
		x1 = SH1122_WriteStringAccent(str, VALUE_MAX_LENGTH, Font10x15, accent);
		display_draw_selectors(x1, y);
	}
	else
	{
		SH1122_WriteStringAccent(str, VALUE_MAX_LENGTH, Font10x15, accent);
	}
}

static void display_draw_text_scroll(char * str, uint8_t x, uint8_t y, uint8_t selected)
{
	uint8_t text_length;
	uint8_t str_id = 0;

	if (selected)
	{
		text_length = str2len(str, 32);
		scroll_max = text_length - VALUE_MAX_LENGTH + SCROLL_DEAD_ZONE*2;

		if (text_length > VALUE_MAX_LENGTH)
		{
			if (scroll_position <= SCROLL_DEAD_ZONE)
				str_id = 0;
			else if (scroll_position < scroll_max - SCROLL_DEAD_ZONE)
				str_id = scroll_position - SCROLL_DEAD_ZONE;
			else
				str_id = text_length - VALUE_MAX_LENGTH;
		}
	}

	display_draw_text(str + str_id, x, y, selected, -1);
}

static void display_draw_slider(uint8_t x, uint8_t y, uint8_t value, uint8_t selected)
{
	uint8_t x1 = SH1122_WIDTH - DISPLAY_LINE_MARGIN0 - 10;
	uint8_t bar_length = x1 - x;
	uint16_t pos;
	uint8_t i;

	pos = (value * bar_length) >> 8;

	if (selected)
	{
		display_draw_selectors(x1, y);

		if (menu_is_selected())
			blink_set(BLINK_MENU);
		else
			blink_clear(BLINK_MENU);
	}

	for (i = x; i < x1; i++)
	{
		if ((i == pos+x) && blink())
			SH1122_DrawLine(i, y+3, i, y+11, 0x0F);
		else if (i & 0x01)
			SH1122_DrawLine(i, y+3, i, y+11, 0x02);
		else
			SH1122_DrawLine(i, y+3, i, y+11, 0x01);
	}
}

uint8_t display_scroll_value(void)
{
	if (counter_BGE(COUNTER_DISPLAY_SCROLL, DISPLAY_SCROLL_COUNTER_MAX))
	{
		scroll_position++;
		if (scroll_position >= scroll_max)
			scroll_position = 0;

		counter_reset(COUNTER_DISPLAY_SCROLL);
		return 1;
	}
	return 0;
}
