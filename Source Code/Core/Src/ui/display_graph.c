#include "ui\display_graph.h"
#include "ui\display.h"

#include "data\graph.h"
#include "data\table.h"
#include "data\tpms_data.h"
#include "menu\menu.h"
#include "ui\blink.h"
#include "utils\counters.h"
#include "utils\preferences.h"
#include "utils\status.h"
#include "utils\utils.h"

#include <string.h>

static uint8_t graph_start = 0;

static void display_graph_get_min_max(uint8_t * min_value, uint8_t * max_value, uint8_t grid);
static uint8_t display_convert_y(uint8_t value, uint8_t min_value, uint8_t max_value);
static void display_draw_grid_x(uint8_t length);
static void display_draw_grid_y(uint8_t min_value, uint8_t max_value, uint8_t step);
static void display_draw_bold_y(uint8_t value, uint8_t min_value, uint8_t max_value);
static void display_draw_grid_x_labels(uint8_t length);
static void display_draw_graph(uint8_t tire, uint8_t min_value, uint8_t max_value, uint8_t length, uint8_t (*graph_get_point)(uint8_t, uint8_t));
static void display_draw_current_pres(uint8_t value);
static void display_draw_current_temp(uint8_t value);
static void display_draw_arrow(uint8_t x, uint8_t y, uint8_t value1, uint8_t value2, uint8_t delta);
static void display_draw_label_pres(uint8_t x, uint8_t y, uint8_t align, uint8_t value);
static void display_draw_label_temp(uint8_t x, uint8_t y, uint8_t align, uint8_t value);

static void graph_add_tpms_data(void);
static void graph_test(void);

static const char * menu_strings_eng[] = {
		"min"
};

static const char * menu_strings_rus[] = {
		"мин"
};

void display_draw_graph_pres(uint8_t tire)
{
	uint8_t pres_l = preferences_get_value(PREFERENCES_P_ALERT_L);
	uint8_t pres_h = preferences_get_value(PREFERENCES_P_ALERT_H);
	uint8_t max_value = graph_get_max_pres(tire);
	uint8_t min_value = graph_get_min_pres(tire);
	uint8_t length = graph_get_length(tire);

	uint8_t x, y;
	uint8_t point_value;
//----MIN/MAX----
	if (max_value == GRAPH_WRONG_VALUE || min_value == GRAPH_WRONG_VALUE)
		return;

	display_graph_get_min_max(&min_value, &max_value, DISPLAY_GRID_P);
//----Y GRID----
	display_draw_grid_y(min_value, max_value, DISPLAY_GRID_P);
	display_draw_bold_y(pres_l, min_value, max_value);
	display_draw_bold_y(pres_h, min_value, max_value);
//----X GRID----
	display_draw_grid_x(length);
//----GRAPH----
	display_draw_graph(tire, min_value, max_value, length, graph_get_point_pres);
//----LABEL CURRENT----
	point_value = graph_get_point_pres(tire, length-1);//TODO:tpms_get_pres

	if ((point_value < pres_l || pres_h < point_value))
		blink_set(BLINK_ALARM);
	else
		blink_clear(BLINK_ALARM);

	display_draw_current_pres(point_value);
//----LABEL ALARMS----
	if (max_value >= pres_h && min_value <= pres_h)
	{
		y = display_convert_y(pres_h, min_value, max_value);
		display_draw_label_pres(0, y, DISPLAY_ALIGN_UP, pres_h);
	}
	if (max_value >= pres_l && min_value <= pres_l)
	{
		y = display_convert_y(pres_l, min_value, max_value);
		display_draw_label_pres(0, y, DISPLAY_ALIGN_DOWN, pres_l);
	}

	y = display_convert_y(max_value, min_value, max_value);
	display_draw_label_pres(32, y, DISPLAY_ALIGN_DOWN, max_value);

	y = display_convert_y(min_value, min_value, max_value);
	display_draw_label_pres(32, y, DISPLAY_ALIGN_UP, min_value);
//----LABEL MINUTES----
	display_draw_grid_x_labels(length);
//----LABEL CHANGE----
	if (length > 5)
	{
		uint8_t last_value = graph_get_point_pres(tire, length-5);
		x = (SH1122_WIDTH >> 1) + 29;
		display_draw_arrow(x, DISPLAY_CONTENT_Y-2, point_value, last_value, DISPLAY_PRES_DELTA);
	}
}

void display_draw_graph_temp(uint8_t tire)
{
	uint8_t max_value = graph_get_max_temp(tire);
	uint8_t min_value = graph_get_min_temp(tire);
	uint8_t length = graph_get_length(tire);

	uint8_t x, y;
	uint8_t point_value;

	if (max_value == GRAPH_WRONG_VALUE || min_value == GRAPH_WRONG_VALUE)
		return;

	display_graph_get_min_max(&min_value, &max_value, DISPLAY_GRID_T);
//----Y GRID----
	display_draw_grid_y(min_value, max_value, DISPLAY_GRID_T);
	display_draw_bold_y(50, min_value, max_value);
//----X GRID----
	display_draw_grid_x(length);
//----GRAPH----
	display_draw_graph(tire, min_value, max_value, length, graph_get_point_temp);
//----LABEL CURRENT----
	point_value = graph_get_point_temp(tire, length-1);
	display_draw_current_temp(point_value);
//----LABEL ZERO----
	if (max_value >= 50 && min_value <= 50)
	{
		y = display_convert_y(50, min_value, max_value);
		display_draw_label_temp(0, y, DISPLAY_ALIGN_UP, 50);
	}

	y = display_convert_y(max_value, min_value, max_value);
	display_draw_label_temp(32, y, DISPLAY_ALIGN_DOWN, max_value);

	y = display_convert_y(min_value, min_value, max_value);
	display_draw_label_temp(32, y, DISPLAY_ALIGN_UP, min_value);
//----LABEL MINUTES----
	display_draw_grid_x_labels(length);
//----LABEL CHANGE----
	if (length > 5)
	{
		uint8_t last_value = graph_get_point_temp(tire, length-6);
		x = (SH1122_WIDTH >> 1) + 21;
		display_draw_arrow(x, DISPLAY_CONTENT_Y-2, point_value, last_value, DISPLAY_TEMP_DELTA);
	}
}

static void display_graph_get_min_max(uint8_t * min_value, uint8_t * max_value, uint8_t grid)
{
	if (*max_value == 0)
		*max_value = 1;
	if (*min_value >= *max_value)
		*min_value = *max_value - 1;

	*max_value = (*max_value / grid) + 1;
	*max_value = (*max_value) * grid;

	*min_value = (*min_value / grid);
	*min_value = (*min_value) * grid;
}

static uint8_t display_convert_y(uint8_t value, uint8_t min_value, uint8_t max_value)
{
	return SH1122_HEIGHT-1 - ((value-min_value) * (SH1122_HEIGHT-1 - DISPLAY_CONTENT_Y) / (max_value - min_value));
}

static void display_draw_grid_y(uint8_t min_value, uint8_t max_value, uint8_t step)
{
	uint8_t y, i;
	for (i = min_value; i <= max_value; i+=step)
	{
		y = display_convert_y(i, min_value, max_value);
		SH1122_DrawLine(0, y, SH1122_WIDTH, y, 0x02);
	}
}

static void display_draw_bold_y(uint8_t value, uint8_t min_value, uint8_t max_value)
{
	uint8_t y;
	if (max_value >= value && min_value <= value)
	{
		y = display_convert_y(value, min_value, max_value);
		SH1122_DrawLine(0, y, SH1122_WIDTH, y, 0xA);
	}
}

static void display_draw_grid_x(uint8_t length)
{
	uint16_t x;
	uint8_t i;

	for (i = 0; i < GRAPH_SIZE; i++)
	{
		x = i * DISPLAY_GRAPH_DX;

		if (x >= 256)
			x = 255;

		if ((i >= (GRAPH_SIZE - length)) && ((i - (GRAPH_SIZE - length)) % 10) == 0)
			SH1122_DrawLine(x, DISPLAY_CONTENT_Y, x, SH1122_HEIGHT-1, 0x09);
		else
			SH1122_DrawLine(x, DISPLAY_CONTENT_Y, x, SH1122_HEIGHT-1, 0x02);
	}
}

static void display_draw_grid_x_labels(uint8_t length)
{
	uint8_t units = preferences_get_value(PREFERENCES_UNITS);
	uint16_t x, x1;
	uint8_t i, l;

	for (i = 0; i < length; i+=10)
	{
		if (length >= i)
		{
			char str[6] = {0};

			x = (GRAPH_SIZE - length + i) * DISPLAY_GRAPH_DX;
			if (i > 0)
			{
				x -= 7;
				x1 = x+14;
			}
			else
				x1 = x + 28;

			SH1122_DrawRectangleFilled(x, SH1122_HEIGHT-11, x1, SH1122_HEIGHT-1, 0xF, SH1122_BIT_BLEND);
			SH1122_SetCursor(x+2, SH1122_HEIGHT-12);
			l = uint2str(i, str);

			if (i == 0)
			{
				if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_ENG)
					strcat(str, menu_strings_eng[0]);
				else if ((units & PREFERENCES_UNITS_LANG) == PREFERENCES_RUS)
					strcat(str, menu_strings_rus[0]);
				l+=3;
			}
			SH1122_WriteString(str, l, Font8x12);
		}
	}
}

static void display_draw_graph(uint8_t tire, uint8_t min_value, uint8_t max_value, uint8_t length, uint8_t (*graph_get_point)(uint8_t, uint8_t))
{
	uint8_t i;
	uint16_t x;
	uint8_t y;
	uint16_t x_last = DISPLAY_GRAPH_NO_POSITION;
	uint8_t y_last = DISPLAY_GRAPH_NO_POSITION;
	uint8_t point_value;

	for (i = 0; i < GRAPH_SIZE; i++)
	{
		if (i >= length)
			continue;

		point_value = graph_get_point(tire, i);

		x = (GRAPH_SIZE - length + i) * DISPLAY_GRAPH_DX;
		if (x >= 256)
			x = 255;

		if (point_value == GRAPH_WRONG_VALUE)
		{
//			x_last = DISPLAY_GRAPH_NO_POSITION;
			y_last = DISPLAY_GRAPH_NO_POSITION;
//			continue;
		}

		if (i == 0)
		{
			SH1122_DrawLine(x, DISPLAY_CONTENT_Y, x, SH1122_HEIGHT-1, 0x0F);
			SH1122_DrawLine(x+1, DISPLAY_CONTENT_Y, x+1, SH1122_HEIGHT-1, 0x0D);
		}

		if (/*x_last != DISPLAY_GRAPH_NO_POSITION &&*/ y_last != DISPLAY_GRAPH_NO_POSITION)
		{
			y = display_convert_y(point_value, min_value, max_value);
			SH1122_DrawLine(x_last, y_last, x, y, 0x0F);
		}
		else
		{
			y = y_last;
			SH1122_DrawLine(x_last, y_last, x, y_last, 0x0F | SH1122_BIT_BLEND);
		}

		x_last = x;
		y_last = y;
	}
}

static void display_draw_current_pres(uint8_t value)
{
	uint8_t x = (SH1122_WIDTH >> 1) - 30;
	uint8_t x1 = (SH1122_WIDTH >> 1) + 34;
	uint8_t i = blink() ? 0x01 : 0x0F;	//color

	SH1122_DrawRectangleFilled(x, DISPLAY_CONTENT_Y, x1+4, DISPLAY_CONTENT_Y + 15, i, (i == 1) | SH1122_BIT_BLEND);

	if (value != GRAPH_WRONG_VALUE)
		print_tire_pressure_value(value, x1 - 6, DISPLAY_CONTENT_Y, Font12x16, DISPLAY_ALIGN_RIGHT, 1);
	else
	{
		SH1122_SetCursor(x + 6, DISPLAY_CONTENT_Y);
		SH1122_WriteString("----------", 10, Font12x16);
	}
}

static void display_draw_current_temp(uint8_t value)
{
	uint8_t x = (SH1122_WIDTH >> 1) - 22;
	uint8_t x1 = (SH1122_WIDTH >> 1) + 26;

	SH1122_DrawRectangleFilled(x, DISPLAY_CONTENT_Y, x1+4, DISPLAY_CONTENT_Y + 15, 0xF, SH1122_BIT_BLEND);
	if (value != GRAPH_WRONG_VALUE)
		print_tire_temperature_value(value, x1 - 6, DISPLAY_CONTENT_Y, Font12x16, DISPLAY_ALIGN_RIGHT);
	else
	{
		SH1122_SetCursor(x + 6, DISPLAY_CONTENT_Y);
		SH1122_WriteString("-------", 8, Font12x16);
	}
}

static void display_draw_arrow(uint8_t x, uint8_t y, uint8_t value1, uint8_t value2, uint8_t delta)
{
	SH1122_SetCursor(x, y);
	if (value1 > value2 + delta)
		SH1122_DrawChar(CHAR_ARROW_UP, Font12x16, 0, 0);

	if (value1 + delta < value2)
		SH1122_DrawChar(CHAR_ARROW_DOWN, Font12x16, 0, 0);
}

static void display_draw_label_pres(uint8_t x, uint8_t y, uint8_t align, uint8_t value)
{
	uint8_t x1 = x + 24;
	uint8_t draw_y = y;

	if (align == DISPLAY_ALIGN_UP)
	{
		if (y > DISPLAY_CONTENT_Y + 10)
			draw_y -= 10;
	}
	if (align == DISPLAY_ALIGN_DOWN)
	{
		if (y > SH1122_HEIGHT-1 - 10)
			draw_y -= 10;
	}

	SH1122_DrawRectangleFilled(x, draw_y, x1, draw_y + 10, 0xF, SH1122_BIT_BLEND);
	print_tire_pressure_value(value, x+2, draw_y-1, Font8x12, DISPLAY_ALIGN_LEFT, 0);
}

static void display_draw_label_temp(uint8_t x, uint8_t y, uint8_t align, uint8_t value)
{
	uint8_t x1 = x;
	uint8_t draw_y = y;

	if (value < 50)			//-50 -- -1
		x1 += 32;
	else if (value < 60)	//0 - 9
		x1 += 24;
	else if (value < 150)	//10 - 99
		x1 += 28;
	else					//100 -- 155
		x1 += 32;

	if (align == DISPLAY_ALIGN_UP)
	{
		if (y > DISPLAY_CONTENT_Y + 10)
			draw_y -= 10;
	}
	if (align == DISPLAY_ALIGN_DOWN)
	{
		if (y > SH1122_HEIGHT-1 - 10)
			draw_y -= 10;
	}

	SH1122_DrawRectangleFilled(x, draw_y, x1, draw_y + 10, 0xF, SH1122_BIT_BLEND);
	print_tire_temperature_value(value, x+2, draw_y-1, Font8x12, DISPLAY_ALIGN_LEFT);
}

void graph_routine(void)
{
	if (!counter_BGE(COUNTER_GRAPH_ADD, GRAPH_TIMER_MINUTE))
		return;

	status_set_display_update();
	counter_reset(COUNTER_GRAPH_ADD);

	if (graph_start == 0)
		return;

//	graph_test();
	graph_add_tpms_data();
}

static void graph_add_tpms_data(void)
{
	uint8_t pres, temp, i;
	for (i = 0; i < TPMS_TIRES-1; i++)
	{
		pres = tpms_get_pressure(i);
		temp = tpms_get_temperature(i);

		if (!tpms_timeout_BGE(i, 0xFE))
			tpms_timeout_inc(i);

		if (tpms_timeout_BGE(i, TPMS_TIMEOUT_5))
		{
			pres = GRAPH_WRONG_VALUE;
			temp = GRAPH_WRONG_VALUE;
		}
		graph_add_point(i, pres, temp);
	}
}

static void graph_test(void)
{
	static uint8_t pres = 0;
	static uint8_t temp = 0;

	static int8_t dp = 1;
	static int8_t dt = 1;

	if (pres >= 100)
		dp = -1;
	if (pres <= 30)
		dp = 1;
	if (temp >= 100)
		dt = -1;
	if (temp <= 30)
		dt = 1;

	pres = pres + dp;
	temp = temp + dt;

	if (pres > 60 && pres < 85)
		tpms_set_pressure(0, GRAPH_WRONG_VALUE);
	else
		tpms_set_pressure(0, pres);

	if (temp > 45 && temp < 55)
		tpms_set_temperature(0, GRAPH_WRONG_VALUE);
	else
		tpms_set_temperature(0, temp);
}

void graph_set_start(void)
{
	if (graph_start > 0)
		return;

	graph_start = 1;
	graph_add_tpms_data();

	status_set_display_update();
	counter_reset(COUNTER_GRAPH_ADD);
}
