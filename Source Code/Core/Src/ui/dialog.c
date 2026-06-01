#include "ui\dialog.h"
#include "ui\display.h"

#include "sh1122.h"

void display_draw_dialog(uint8_t selected,
						 char * text, uint8_t text_length,
						 char * label1, uint8_t label1_length,
						 char * label2, uint8_t label2_length)
{
	uint8_t x = 0;
	uint8_t longest = 0;		//0 -> label; 1 -> text
	uint16_t text_width = SH1122_Strlen(text, text_length, Font12x16);
	uint16_t label1_width = SH1122_Strlen(label1, label1_length, Font12x16);
	uint16_t label2_width = SH1122_Strlen(label2, label2_length, Font12x16);

	uint8_t rect_x;
	uint16_t text_x;
	uint16_t label1_x;
	uint16_t label2_x;

	if ((text_width >> 1) > label1_width + 16 + 10 &&
		(text_width >> 1) > label2_width + 16 + 10 + DISPLAY_LINE_MARGIN0)
		longest = 1;

	if (label1_width > (SH1122_WIDTH >> 1) - 16 - 10)
		label1_x = 16;
	else
		label1_x = (SH1122_WIDTH >> 1) - label1_width - 16;
	label2_x = (SH1122_WIDTH >> 1) + 16;

	if (longest == 1)	//text
	{
		if (text_width > SH1122_WIDTH - 16*2)
			rect_x = 0;
		else
			rect_x = (SH1122_WIDTH - text_width - 16*2) >> 1;

		text_x = rect_x + 16;
	}
	else				//Label
	{
		text_x = (SH1122_WIDTH - text_width) >> 1;

		if (label1_width > (SH1122_WIDTH >> 1) - 16 - 10 ||
			label2_width > (SH1122_WIDTH >> 1) - 16 - 10)
			rect_x = 0;
		else
		{
			if (label1_width > label2_width)
				rect_x = label1_x - 16 - 10;
			else
				rect_x = (SH1122_WIDTH >> 1) - label2_width - DISPLAY_LINE_MARGIN0 - 16 - 10;
		}
	}

	SH1122_DrawRectangleFilled(rect_x, 9, SH1122_WIDTH - rect_x, 55, 0x0F, 0x00);
	SH1122_DrawLine(rect_x, 40, SH1122_WIDTH - rect_x, 40, 0x0F);
//	SH1122_DrawLine(127, 9, 127, 63, 0x0F);

	SH1122_SetCursor(text_x, 16);
	SH1122_WriteString(text, text_length, Font12x16);

	SH1122_SetCursor(label1_x, 40);
	x = SH1122_WriteString(label1, label1_length, Font10x15);

	if (selected == 0)
	{
		SH1122_SetCursor(label1_x - 10, 40);
		SH1122_DrawChar('<', Font10x15, 0, 0);

		if (x < SH1122_WIDTH - DISPLAY_LINE_MARGIN0)
		{
			SH1122_SetCursor(x + DISPLAY_LINE_MARGIN0, 40);
			SH1122_DrawChar('>', Font10x15, 0, 0);
		}
	}

	SH1122_SetCursor(label2_x, 40);
	x = SH1122_WriteString(label2, label2_length, Font10x15);

	if (selected == 1)
	{
		SH1122_SetCursor(label2_x - 10, 40);
		SH1122_DrawChar('<', Font10x15, 0, 0);

		if (x < SH1122_WIDTH - DISPLAY_LINE_MARGIN0)
		{
			SH1122_SetCursor(x + DISPLAY_LINE_MARGIN0, 40);
			SH1122_DrawChar('>', Font10x15, 0, 0);
		}
	}
}

void display_draw_alert(char * text, uint8_t text_length)
{
	uint8_t x = 0;
	uint16_t text_width = SH1122_Strlen(text, text_length, Font12x16);

	uint8_t rect_x;
	uint16_t text_x;
	uint8_t label1_x = (SH1122_WIDTH >> 1) - 8;

	if (text_width > SH1122_WIDTH - 16*2)
		rect_x = 0;
	else
		rect_x = (SH1122_WIDTH - text_width - 16*2) >> 1;

	text_x = rect_x + 16;

	SH1122_DrawRectangleFilled(rect_x, 9, SH1122_WIDTH - rect_x, 55, 0x0F, 0x00);
	SH1122_DrawLine(rect_x, 40, SH1122_WIDTH - rect_x, 40, 0x0F);
//	SH1122_DrawLine(127, 9, 127, 63, 0x0F);

	SH1122_SetCursor(text_x, 16);
	SH1122_WriteString(text, text_length, Font12x16);

	SH1122_SetCursor(label1_x, 40);
	x = SH1122_WriteString("OK", 2, Font10x15);

	SH1122_SetCursor(label1_x - 10, 40);
	SH1122_DrawChar('<', Font10x15, 0, 0);
	SH1122_SetCursor(x + DISPLAY_LINE_MARGIN0, 40);
	SH1122_DrawChar('>', Font10x15, 0, 0);
}
