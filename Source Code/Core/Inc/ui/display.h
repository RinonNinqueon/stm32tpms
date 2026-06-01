#ifndef DISPLAY_H
#define DISPLAY_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>

#include "uart\uart_protocol.h"
#include "sh1122.h"

#define DISPLAY_CAR_X	((SH1122_WIDTH - BitmapCarRLE.width) >> 1)
#define DISPLAY_CAR_Y	13

#define DISPLAY_CAR_WHEEL_TOP_Y		(17 + DISPLAY_CAR_Y)
#define DISPLAY_CAR_WHEEL_BOT_Y		(43 + DISPLAY_CAR_Y)

#define DISPLAY_PRES_TOP_Y			12
#define DISPLAY_TEMP_TOP_Y			24
#define DISPLAY_PRES_BOT_Y			38
#define DISPLAY_TEMP_BOT_Y			50

#define DISPLAY_LINE_LENGTH			60
#define DISPLAY_LINE_DX				3
#define DISPLAY_LINE_DY				(DISPLAY_TEMP_TOP_Y + 13 - DISPLAY_CAR_WHEEL_TOP_Y)
#define DISPLAY_LINE_L_X			(DISPLAY_CAR_X - DISPLAY_LINE_DX - DISPLAY_LINE_DY)
#define DISPLAY_LINE_R_X			(DISPLAY_CAR_X + BitmapCarRLE.width + DISPLAY_LINE_DX + DISPLAY_LINE_DY)

#define DISPLAY_BATTERY_WIDTH		7
#define DISPLAY_BATTERY_HEIGHT		17
#define DISPLAY_BATTERY_L_X			(DISPLAY_LINE_L_X - DISPLAY_LINE_LENGTH - DISPLAY_BATTERY_WIDTH - DISPLAY_LINE_DX)
#define DISPLAY_BATTERY_R_X			(DISPLAY_LINE_R_X + DISPLAY_LINE_LENGTH + DISPLAY_LINE_DX)
#define DISPLAY_BATTERY_TOP_Y		(DISPLAY_CAR_WHEEL_TOP_Y + DISPLAY_LINE_DY - DISPLAY_BATTERY_HEIGHT)
#define DISPLAY_BATTERY_BOT_Y		(DISPLAY_CAR_WHEEL_BOT_Y + DISPLAY_LINE_DY - DISPLAY_BATTERY_HEIGHT)

#define DISPLAY_SIGNAL_L_X			(DISPLAY_BATTERY_L_X - DISPLAY_LINE_DX - 16)
#define DISPLAY_SIGNAL_R_X			(DISPLAY_BATTERY_R_X + DISPLAY_LINE_DX + DISPLAY_BATTERY_WIDTH + 1)
#define DISPLAY_SIGNAL_TOP_Y		(DISPLAY_PRES_TOP_Y + 10)
#define DISPLAY_SIGNAL_BOT_Y		(DISPLAY_PRES_BOT_Y + 10)

#define DISPLAY_STATUS_BAR_Y		11
#define DISPLAY_CONTENT_Y			13
#define DISPLAY_ICON_SPACING		4
#define DISPLAY_LINE_MARGIN0		7
#define DISPLAY_LINE_MARGIN1		5

#define DISPLAY_ALIGN_LEFT			0
#define DISPLAY_ALIGN_RIGHT			1

void display_init(void);
void display_routine(void);
void display_draw_home_screen(uint8_t tire);
void display_draw_change_screen(uint8_t tire1, uint8_t tire2);
void display_draw_learn_screen(uint8_t tire);

void print_tire_pressure(uint8_t tire, uint8_t x, uint8_t y, uint8_t on_the_right);
void print_tire_pressure_value(uint8_t data, uint8_t x, uint8_t y, FontDef font, uint8_t on_the_right, uint8_t show_units);
void print_tire_temperature(uint8_t tire, uint8_t x, uint8_t y, uint8_t on_the_right);
void print_tire_temperature_value(uint8_t data, uint8_t x, uint8_t y, FontDef font, uint8_t on_the_right);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* DISPLAY_H */
