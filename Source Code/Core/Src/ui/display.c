#include "ui\display.h"
#include "ui\display_menu.h"

#include "data\tpms_data.h"
#include "hw\buttons.h"
#include "hw\eeprom.h"
#include "menu\menu.h"
#include "ui\blink.h"
#include "utils\counters.h"
#include "utils\preferences.h"
#include "utils\status.h"
#include "utils\utils.h"

#include "version.h"

#include "sh1122.h"
#include "sh1122_fonts.h"
#include "sh1122_bitmaps.h"

static void display_draw_status_bar(void);
static void display_tires_values(void);
static void display_tires_values_lines(uint8_t tire);
static void display_draw_wheels(uint8_t count, uint8_t selected);
static void display_draw_wheel(uint8_t x, uint8_t y, uint8_t form, uint8_t selected);

static uint8_t display_get_change_line_x(uint8_t tire);
static uint8_t display_get_change_line_y(uint8_t tire);

static void print_tire_id(uint8_t tire, uint8_t x, uint8_t y);
static void print_tire_alarm(uint8_t tire, uint8_t x, uint8_t y);
static void print_tire_signal(uint8_t tire, uint8_t x, uint8_t y);
static uint8_t print_tire_battery(uint8_t tire, uint8_t x, uint8_t y);

void display_init(void)
{
	uint8_t contrast = preferences_get_value(PREFERENCES_CONTRAST);

	SH1122_Init();
	SH1122_SetContrast(contrast);

	SH1122_set_mode(SH1122_MODE_TRANSPARENT);
	SH1122_DrawBitmapRLE(0, 4, BitmapLogoRLE, 0, 0);

	SH1122_SetCursor(210, 48);
	SH1122_WriteString(SOFTWARE_VERSION, 8, Font12x16);
	SH1122_SendFrame();
}

void display_routine(void)
{
	if (menu_get_level() == MENU_LEVEL_IDLE)
	{
		if (tpms_has_alarms())
			blink_set(BLINK_ALARM);
		else
			blink_clear(BLINK_ALARM);
	}

	if (menu_get_level() == MENU_LEVEL_MENU && display_scroll_value())
		status_set_display_update();

	if (status_get_display_update() && SH1122_SPI_DMA_Ready())
	{
		SH1122_ClearAll(0x00);

		if (menu_get_level() != MENU_LEVEL_ID_LIST)
			display_draw_status_bar();

		menu_display();

		SH1122_SendFrame();
		status_clr_display_update();
	}
}

static void display_draw_status_bar(void)
{
	static char str[32];
	uint8_t x = SH1122_WIDTH - DISPLAY_ICON_SPACING;
	uint8_t units = preferences_get_value(PREFERENCES_UNITS);

//---- TITLE ----
	menu_get_status_name(str);

	SH1122_SetCursor(5, 0);
	SH1122_WriteString(str, 32, Font8x12);

//---- ICONS ----
	if (status_is_radio_ok())
	{
		x -= BitmapRadio.width + DISPLAY_ICON_SPACING;
		SH1122_DrawBitmap(x, 0, BitmapRadio, 0, 0);
	}

	if (status_is_eeprom_exists())
	{
		if (status_get_eeprom_data_ok())
		{
			x -= BitmapEeprom.width + DISPLAY_ICON_SPACING;
			SH1122_DrawBitmap(x, 0, BitmapEeprom, 0, 0);
		}
		else
		{
			x -= BitmapEepromBad.width + DISPLAY_ICON_SPACING;
			SH1122_DrawBitmap(x, 0, BitmapEepromBad, 0, 0);
		}
	}

	if (status_get_uart_connected())
	{
		x -= BitmapUsbRLE.width + DISPLAY_ICON_SPACING;
		SH1122_DrawBitmapRLE(x, 0, BitmapUsbRLE, 0, 0);
	}

	if ((units & PREFERENCES_UNITS_SEASON) == PREFERENCES_SUMMER)
	{
		x -= BitmapSun.width + DISPLAY_ICON_SPACING;
		SH1122_DrawBitmap(x, 0, BitmapSun, 0, 0);
	}
	else if ((units & PREFERENCES_UNITS_SEASON) == PREFERENCES_WINTER)
	{
		x -= BitmapSnow.width + DISPLAY_ICON_SPACING;
		SH1122_DrawBitmap(x, 0, BitmapSnow, 0, 0);
	}

//---- LINE ----

	SH1122_DrawLine(0, DISPLAY_STATUS_BAR_Y, SH1122_WIDTH, 11, 0xF);
}

void display_draw_home_screen(uint8_t tire)
{

	SH1122_DrawBitmapRLE(DISPLAY_CAR_X, DISPLAY_CAR_Y, BitmapCarRLE, 0, 0);

	display_tires_values(); //calculate alarms here

	print_tire_alarm(TPMS_TIRE_FL, DISPLAY_CAR_X - 10, DISPLAY_CAR_Y);
	print_tire_alarm(TPMS_TIRE_RL, DISPLAY_CAR_X - 10, DISPLAY_CAR_Y + (DISPLAY_CAR_WHEEL_BOT_Y - DISPLAY_CAR_WHEEL_TOP_Y));

	print_tire_alarm(TPMS_TIRE_FR, DISPLAY_CAR_X + BitmapCarRLE.width - 5, DISPLAY_CAR_Y);
	print_tire_alarm(TPMS_TIRE_RR, DISPLAY_CAR_X + BitmapCarRLE.width - 5, DISPLAY_CAR_Y + (DISPLAY_CAR_WHEEL_BOT_Y - DISPLAY_CAR_WHEEL_TOP_Y));

	display_tires_values_lines(tire);
}

static void display_tires_values(void)
{
	//----FL----
	print_tire_pressure   (TPMS_TIRE_FL, DISPLAY_LINE_L_X - 8,   DISPLAY_PRES_TOP_Y, DISPLAY_ALIGN_RIGHT);
	print_tire_temperature(TPMS_TIRE_FL, DISPLAY_LINE_L_X - 12,  DISPLAY_TEMP_TOP_Y, DISPLAY_ALIGN_RIGHT);

	if (print_tire_battery(TPMS_TIRE_FL, DISPLAY_BATTERY_L_X,    DISPLAY_BATTERY_TOP_Y) == 0)
		print_tire_signal (TPMS_TIRE_FL, DISPLAY_SIGNAL_L_X,     DISPLAY_SIGNAL_TOP_Y);
	else
		print_tire_signal (TPMS_TIRE_FL, DISPLAY_SIGNAL_L_X + 9, DISPLAY_SIGNAL_TOP_Y);

	//----FR----
	print_tire_pressure   (TPMS_TIRE_FR, DISPLAY_LINE_R_X + DISPLAY_LINE_LENGTH,      DISPLAY_PRES_TOP_Y, DISPLAY_ALIGN_RIGHT);
	print_tire_temperature(TPMS_TIRE_FR, DISPLAY_LINE_R_X + DISPLAY_LINE_LENGTH - 4,  DISPLAY_TEMP_TOP_Y, DISPLAY_ALIGN_RIGHT);
	if (print_tire_battery(TPMS_TIRE_FR, DISPLAY_BATTERY_R_X,						  DISPLAY_BATTERY_TOP_Y) == 0)
		print_tire_signal (TPMS_TIRE_FR, DISPLAY_SIGNAL_R_X,						  DISPLAY_SIGNAL_TOP_Y);
	else
		print_tire_signal (TPMS_TIRE_FR, DISPLAY_SIGNAL_R_X - 10,					  DISPLAY_SIGNAL_TOP_Y);

	//----RL----
	print_tire_pressure   (TPMS_TIRE_RL, DISPLAY_LINE_L_X - 8,   DISPLAY_PRES_BOT_Y, DISPLAY_ALIGN_RIGHT);
	print_tire_temperature(TPMS_TIRE_RL, DISPLAY_LINE_L_X - 12,  DISPLAY_TEMP_BOT_Y, DISPLAY_ALIGN_RIGHT);
	if (print_tire_battery(TPMS_TIRE_RL, DISPLAY_BATTERY_L_X,    DISPLAY_BATTERY_BOT_Y) == 0)
		print_tire_signal (TPMS_TIRE_RL, DISPLAY_SIGNAL_L_X,     DISPLAY_SIGNAL_BOT_Y);
	else
		print_tire_signal (TPMS_TIRE_RL, DISPLAY_SIGNAL_L_X + 9, DISPLAY_SIGNAL_BOT_Y);

	//----RR----
	print_tire_pressure   (TPMS_TIRE_RR, DISPLAY_LINE_R_X + DISPLAY_LINE_LENGTH,      DISPLAY_PRES_BOT_Y, DISPLAY_ALIGN_RIGHT);
	print_tire_temperature(TPMS_TIRE_RR, DISPLAY_LINE_R_X + DISPLAY_LINE_LENGTH - 4,  DISPLAY_TEMP_BOT_Y, DISPLAY_ALIGN_RIGHT);
	if (print_tire_battery(TPMS_TIRE_RR, DISPLAY_BATTERY_R_X,						  DISPLAY_BATTERY_BOT_Y) == 0)
		print_tire_signal (TPMS_TIRE_RR, DISPLAY_SIGNAL_R_X,						  DISPLAY_SIGNAL_BOT_Y);
	else
		print_tire_signal (TPMS_TIRE_RR, DISPLAY_SIGNAL_R_X - 10,					  DISPLAY_SIGNAL_BOT_Y);
}

static void display_tires_values_lines(uint8_t tire)
{
	if (tire != TPMS_TIRE_FL || blink())
	{
		SH1122_DrawLine(DISPLAY_LINE_L_X, 						DISPLAY_CAR_WHEEL_TOP_Y + DISPLAY_LINE_DY,
						DISPLAY_LINE_L_X + DISPLAY_LINE_DY,     DISPLAY_CAR_WHEEL_TOP_Y,                   0x0F);
		SH1122_DrawLine(DISPLAY_LINE_L_X, 						DISPLAY_CAR_WHEEL_TOP_Y + DISPLAY_LINE_DY,
						DISPLAY_LINE_L_X - DISPLAY_LINE_LENGTH, DISPLAY_CAR_WHEEL_TOP_Y + DISPLAY_LINE_DY, 0x0F);
	}

	if (tire != TPMS_TIRE_RL || blink())
	{
		SH1122_DrawLine(DISPLAY_LINE_L_X, 						DISPLAY_CAR_WHEEL_BOT_Y + DISPLAY_LINE_DY,
						DISPLAY_LINE_L_X + DISPLAY_LINE_DY,     DISPLAY_CAR_WHEEL_BOT_Y,                   0x0F);
		SH1122_DrawLine(DISPLAY_LINE_L_X, 						DISPLAY_CAR_WHEEL_BOT_Y + DISPLAY_LINE_DY,
						DISPLAY_LINE_L_X - DISPLAY_LINE_LENGTH, DISPLAY_CAR_WHEEL_BOT_Y + DISPLAY_LINE_DY, 0x0F);
	}

	if (tire != TPMS_TIRE_FR || blink())
	{
		SH1122_DrawLine(DISPLAY_LINE_R_X, 						DISPLAY_CAR_WHEEL_TOP_Y + DISPLAY_LINE_DY,
						DISPLAY_LINE_R_X - DISPLAY_LINE_DY,     DISPLAY_CAR_WHEEL_TOP_Y,                   0x0F);
		SH1122_DrawLine(DISPLAY_LINE_R_X, 						DISPLAY_CAR_WHEEL_TOP_Y + DISPLAY_LINE_DY,
						DISPLAY_LINE_R_X + DISPLAY_LINE_LENGTH, DISPLAY_CAR_WHEEL_TOP_Y + DISPLAY_LINE_DY, 0x0F);
	}

	if (tire != TPMS_TIRE_RR || blink())
	{
		SH1122_DrawLine(DISPLAY_LINE_R_X, 						DISPLAY_CAR_WHEEL_BOT_Y + DISPLAY_LINE_DY,
						DISPLAY_LINE_R_X - DISPLAY_LINE_DY,     DISPLAY_CAR_WHEEL_BOT_Y,                   0x0F);
		SH1122_DrawLine(DISPLAY_LINE_R_X, 						DISPLAY_CAR_WHEEL_BOT_Y + DISPLAY_LINE_DY,
						DISPLAY_LINE_R_X + DISPLAY_LINE_LENGTH, DISPLAY_CAR_WHEEL_BOT_Y + DISPLAY_LINE_DY, 0x0F);
	}
}

void display_draw_change_screen(uint8_t tire1, uint8_t tire2)
{
	uint8_t x1, x2, y1, y2;

	display_draw_wheels(5, 0xFF);
	display_tires_values();
	display_tires_values_lines(0xFF);

	if (tire1 == tire2)
	{
		x1 = (SH1122_WIDTH - 16) >> 1;
		y1 = DISPLAY_CONTENT_Y + ((SH1122_HEIGHT - DISPLAY_CONTENT_Y - 16) >> 1) + 1;

		SH1122_DrawBitmap(x1, y1, BitmapChange, 0, 0);
	}
	else
	{
		x1 = display_get_change_line_x(tire1);
		y1 = display_get_change_line_y(tire1);

		x2 = display_get_change_line_x(tire2);
		y2 = display_get_change_line_y(tire2);

		SH1122_DrawLine(x1, y1, x2, y2, 0xF);
	}
}

static uint8_t display_get_change_line_x(uint8_t tire)
{
	if (tire == TPMS_TIRE_FL)
		return DISPLAY_CAR_X + 7;
	else if (tire == TPMS_TIRE_FR)
		return DISPLAY_CAR_X + BitmapCarRLE.width - 7;
	else if (tire == TPMS_TIRE_RL)
		return DISPLAY_CAR_X + 7;
	else if (tire == TPMS_TIRE_RR)
		return DISPLAY_CAR_X + BitmapCarRLE.width - 7;
	else if (tire == TPMS_TIRE_SP)
		return DISPLAY_CAR_X + (BitmapCarRLE.width >> 1);

	return 0;
}

static uint8_t display_get_change_line_y(uint8_t tire)
{
	if (tire == TPMS_TIRE_FL)
		return DISPLAY_CAR_WHEEL_TOP_Y - 5;
	else if (tire == TPMS_TIRE_FR)
		return DISPLAY_CAR_WHEEL_TOP_Y - 5;
	else if (tire == TPMS_TIRE_RL)
		return DISPLAY_CAR_WHEEL_BOT_Y - 5;
	else if (tire == TPMS_TIRE_RR)
		return DISPLAY_CAR_WHEEL_BOT_Y - 5;
	else if (tire == TPMS_TIRE_SP)
		return DISPLAY_CAR_Y + BitmapCarRLE.height - 7;

	return 0;
}

static void display_draw_wheels(uint8_t count, uint8_t selected)
{
	display_draw_wheel(DISPLAY_CAR_X,                          DISPLAY_CAR_WHEEL_TOP_Y, 0, selected == 0 ? 1 : 0);
	display_draw_wheel(DISPLAY_CAR_X + BitmapCarRLE.width - 4, DISPLAY_CAR_WHEEL_TOP_Y, 0, selected == 1 ? 1 : 0);
	display_draw_wheel(DISPLAY_CAR_X,                          DISPLAY_CAR_WHEEL_BOT_Y, 0, selected == 2 ? 1 : 0);
	display_draw_wheel(DISPLAY_CAR_X + BitmapCarRLE.width - 4, DISPLAY_CAR_WHEEL_BOT_Y, 0, selected == 3 ? 1 : 0);

	if (count >= 5)
		display_draw_wheel(DISPLAY_CAR_X + (BitmapCarRLE.width >> 1) - 5,
						   DISPLAY_CAR_Y + BitmapCarRLE.height - 4, 1, selected == 5 ? 1 : 0);
}

static void display_draw_wheel(uint8_t x, uint8_t y, uint8_t form, uint8_t selected)
{
	uint8_t blinked = selected ? blink() : 1;

	if (form == 0)
	{
		SH1122_DrawLine(x + 1, y - 10,
						x + 3, y - 10, 0x0F);
		SH1122_DrawLine(x + 1, y     ,
						x + 3, y     , 0x0F);

		SH1122_DrawRectangleFilled(x, y-9, x+4, y-1, 0x0F, blinked * 0x0F);
	}
	else
	{
		SH1122_DrawLine(x + 1, y,
						x + 9, y,     0x0F);
		SH1122_DrawLine(x + 1, y + 4,
						x + 9, y + 4, 0x0F);

		SH1122_DrawRectangleFilled(x, y+1, x+10, y+3, 0x0F, blinked * 0x0F);
	}
}

void display_draw_learn_screen(uint8_t tire)
{
	display_draw_wheels(4, tire);
	print_tire_id(TPMS_TIRE_FL, DISPLAY_LINE_L_X - DISPLAY_LINE_LENGTH, DISPLAY_TEMP_TOP_Y);
	print_tire_id(TPMS_TIRE_FR, DISPLAY_LINE_R_X, DISPLAY_TEMP_TOP_Y);
	print_tire_id(TPMS_TIRE_RL, DISPLAY_LINE_L_X - DISPLAY_LINE_LENGTH, DISPLAY_TEMP_BOT_Y);
	print_tire_id(TPMS_TIRE_RR, DISPLAY_LINE_R_X, DISPLAY_TEMP_BOT_Y);
	display_tires_values_lines(tire);
}

//--------------------------------------------------------------------------------------------------------------------

static void print_tire_id(uint8_t tire, uint8_t x, uint8_t y)
{
	char str[10] = {0};

	uint32_t id = tpms_get_id(tire);
	uint8_t length = uint32str(id, str);
	str[length] = '\0';

	SH1122_SetCursor(x, y);
	SH1122_WriteString(str, 8, Font10x15);
}

void print_tire_pressure_value(uint8_t data, uint8_t x, uint8_t y, FontDef font, uint8_t align, uint8_t show_units)
{
	uint8_t units = preferences_get_value(PREFERENCES_UNITS);
	uint8_t length = 0;
	uint8_t draw_x = x;
	uint8_t len_x;

	float data_f = 0.0;
	char str[16] = {0};	//0.00 -- 7.00 Bar

	if ((units & PREFERENCES_UNITS_PRES) == PREFERENCES_PRES_PSI)
	{
		data_f = pressure_psi(data);
		length = float2str(data_f, str);
		if (show_units)
		{
			str[length++] = ' ';
			str[length++] = 'P';
			str[length++] = 'S';
			str[length++] = 'I';
		}
	}
	else if ((units & PREFERENCES_UNITS_PRES) == PREFERENCES_PRES_BAR)
	{
		data_f = pressure_bar(data);
		length = float2str(data_f, str);
		if (show_units)
		{
			str[length++] = ' ';
			str[length++] = 'B';
			str[length++] = 'a';
			str[length++] = 'r';
		}
	}

	str[length++] = '\0';

	if (align == DISPLAY_ALIGN_RIGHT)
	{
		len_x = SH1122_Strlen(str, length, font);
		if (x > len_x)
			draw_x = x - len_x;
		else
			draw_x = x;
	}

	SH1122_SetCursor(draw_x, y);
	SH1122_WriteString(str, length, font);
}

void print_tire_pressure(uint8_t tire, uint8_t x, uint8_t y, uint8_t align)
{
	uint8_t data = tpms_get_pressure(tire);
	print_tire_pressure_value(data, x, y, Font12x16, align, 1);
}

void print_tire_temperature_value(uint8_t data, uint8_t x, uint8_t y, FontDef font, uint8_t align)
{
	int8_t data_i = data;
	int8_t length = 0;
	uint8_t draw_x = x;
	uint8_t len_x;

	uint8_t units = preferences_get_value(PREFERENCES_UNITS);

	char str[8] = {0};	//-127C -- 0C		5-2

	if ((units & PREFERENCES_UNITS_TEMP) == PREFERENCES_TEMP_C)
		data_i = data_i - 50;

	length = int2str(data_i, str);

	str[length++] = CHAR_DEGREE;

	if ((units & PREFERENCES_UNITS_TEMP) == PREFERENCES_TEMP_F)
		str[length++] = 'F';
	else
		str[length++] = 'C';

	str[length++] = '\0';

	if (align == DISPLAY_ALIGN_RIGHT)
	{
		len_x = SH1122_Strlen(str, length, font);
		if (x > len_x)
			draw_x = x - len_x;
		else
			draw_x = x;
	}

	SH1122_SetCursor(draw_x, y);
	SH1122_WriteString(str, length, font);
}

void print_tire_temperature(uint8_t tire, uint8_t x, uint8_t y, uint8_t align)
{
	uint8_t data = tpms_get_temperature(tire);
	print_tire_temperature_value(data, x, y, Font10x15, align);
}

static void print_tire_alarm(uint8_t tire, uint8_t x, uint8_t y)
{
	uint8_t flags = tpms_get_flags(tire);

	if ((flags & TPMS_FLAG_ALARM) > 0 && blink())
	{
		if (tire == TPMS_TIRE_FL)
			SH1122_DrawBitmapRLE(x, y, BitmapCarFLRLE, 0, 0);
		if (tire == TPMS_TIRE_FR)
			SH1122_DrawBitmapRLE(x, y, BitmapCarFLRLE, 1, 0);
		if (tire == TPMS_TIRE_RL)
			SH1122_DrawBitmapRLE(x, y, BitmapCarRLRLE, 0, 0);
		if (tire == TPMS_TIRE_RR)
			SH1122_DrawBitmapRLE(x, y, BitmapCarRLRLE, 1, 0);
	}
}

static void print_tire_signal(uint8_t tire, uint8_t x, uint8_t y)
{
	uint8_t flags = tpms_get_flags(tire);

	if ((flags & TPMS_FLAG_NOSIGNAL) == 0)
	{
		if ((flags & TPMS_FLAG_BLINK) && !blink())
		{
			flags &= ~TPMS_FLAG_BLINK;
			flags |= TPMS_FLAG_LOCK;			//TODO: убрать дублирование функций lock и BLINK_SIGNAL
			tpms_set_flags(tire, flags);
			blink_set(BLINK_SIGNAL);
			return;
		}

		blink_clear(BLINK_SIGNAL);
		if (tire == TPMS_TIRE_FL)
			SH1122_DrawBitmap(x, y, BitmapWireless, 1, 0);
		if (tire == TPMS_TIRE_FR)
			SH1122_DrawBitmap(x, y, BitmapWireless, 0, 0);
		if (tire == TPMS_TIRE_RL)
			SH1122_DrawBitmap(x, y, BitmapWireless, 1, 0);
		if (tire == TPMS_TIRE_RR)
			SH1122_DrawBitmap(x, y, BitmapWireless, 0, 0);

		if (tpms_timeout_BGE(tire, TPMS_TIMEOUT_20))
			flags |= TPMS_FLAG_NOSIGNAL;
		else if (tpms_timeout_BGE(tire, TPMS_TIMEOUT_5))
			flags |= TPMS_FLAG_BLINK;

		flags &= ~TPMS_FLAG_LOCK;
		tpms_set_flags(tire, flags);
	}
}

static uint8_t print_tire_battery(uint8_t tire, uint8_t x, uint8_t y)
{
	uint8_t data = tpms_get_battery(tire);

	uint8_t width = DISPLAY_LINE_MARGIN0;
	uint8_t height_fill;

	if (data == TPMS_OPT_NO_BATTERY)
		return TPMS_OPT_NO_BATTERY;

	height_fill = (DISPLAY_BATTERY_HEIGHT - 6) - ((DISPLAY_BATTERY_HEIGHT - 6) * data / 100);

	SH1122_DrawRectangle(x+1, y, x + width - 1, y + 2, 0x0F);															//top
	SH1122_DrawRectangle(x, y + 2, x + width, y + DISPLAY_BATTERY_HEIGHT, 0x0F);										//contour
	SH1122_DrawRectangleFilled(x + 2, y + 4 + height_fill, x + width - 2, y + DISPLAY_BATTERY_HEIGHT - 2, 0x0F, 0x0F);	//fill

	return 0;
}

