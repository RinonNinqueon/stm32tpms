#include "sh1122.h"
#include "sh1122_fonts.h"
#include "sh1122_bitmaps.h"

#include "at24cxx.h"
#include "stm32f1xx_hal.h"

#include <stdlib.h>

#define SPI_BUFFER_SIZE		8

extern SPI_HandleTypeDef hspi1;

static uint8_t orientation = SH1122_DISP_NORMAL;
static uint8_t spi_buffer[SPI_BUFFER_SIZE];
static uint8_t FrameBuffer[SH1122_FRAME_BUFFER_SIZE] = {0};
static uint16_t CurrentX = 0;
static uint16_t CurrentY = 0;
/*
static uint16_t UpdateX_Min = SH1122_WIDTH;
static uint16_t UpdateY_Min = SH1122_HEIGHT;
static uint16_t UpdateX_Max = 0;
static uint16_t UpdateY_Max = 0;*/
static uint8_t draw_mode = 0;

static void SH1122_wait_for_SPI_DMA_TX(void);
//-------------------------------------------
static void SH1122_SendOneByteCommand(uint8_t cmd);
static void SH1122_SendDoubleByteCommand(uint8_t cmd_h, uint8_t cmd_l);
static void SH1122_SendOneByteCommandDMA(uint8_t cmd);
static void SH1122_SendDoubleByteCommandDMA(uint8_t cmd_h, uint8_t cmd_l);
//-------------------------------------------
static void SH1122_SetColumnAddress(uint8_t value);		//00H - 0FH 10H - 17H
//3. - 5. Blank
static void SH1122_SetDisplayStartLine(uint8_t value);	//40H - 7FH
//static void SH1122_SetContrast(uint8_t value);			//81H
static void SH1122_SetSegmentRemap(uint8_t value);		//A0H - A1H
static void SH1122_EntireDisplayOnOff(uint8_t state);	//A4H - A5H
static void SH1122_DisplayMode(uint8_t state);			//A6H - A7H
static void SH1122_SetMultiplexRation(uint8_t value);	//A8H
static void SH1122_DC_DC_Settings(uint8_t state, uint8_t freq);	//ADH
static void SH1122_DisplayPower(uint8_t state);			//AEH - AFH
static void SH1122_SetRowAddress(uint8_t value);		//B0H
static void SH1122_SetScanDirection(uint8_t direction);	//C0H - C8H
static void SH1122_SetDisplayOffset(uint8_t value);		//D3H
static void SH1122_SetDisplayClock(uint8_t divider, uint8_t frequency);	//D5H
static void SH1122_SetDisPreChargePeriod(uint8_t value);//D9H
static void SH1122_VCOMDeselectLevel(uint8_t value);	//DBH
static void SH1122_VSEGMLevel(uint8_t value);			//DCH
static void SH1122_SetDischargeVSLLevel(uint8_t value);	//30H - 3FH
//22. Read-Modify-Write: (E0H)
//23. End: (EEH)
//24. NOP: (E3H)
static void SH1122_WriteData(uint8_t *pData, uint16_t DataLen);
//-------------------------------------------
static void SH1122_Reset(void);
static void SH1122_ClearRAM(uint8_t value);
//static void SH1122_Set_Update_Area(uint16_t x_min, uint16_t y_min, uint16_t x_max, uint16_t y_max);
static uint32_t SSH1122_GetBufferPos(uint16_t x, uint16_t y);

//-------------------------------------------

void SH1122_set_mode(uint8_t new_mode)
{
	draw_mode = new_mode;
}

static void SH1122_wait_for_SPI_DMA_TX(void)
{
	while(HAL_GPIO_ReadPin(GPIOA, SH1122_PIN_CSn) == 0)
	{

	}
}

uint8_t SH1122_SPI_DMA_Ready(void)
{
	return HAL_GPIO_ReadPin(GPIOA, SH1122_PIN_CSn) == 0 ? 0 : 1;
}

// Send one-byte command to SH1122
static void SH1122_SendOneByteCommand(uint8_t cmd)
{
	SH1122_wait_for_SPI_DMA_TX();

	spi_buffer[0] = cmd;

    HAL_GPIO_WritePin(GPIOA, SH1122_PIN_CSn, 0); // Select OLED
    HAL_GPIO_WritePin(GPIOA, SH1122_PIN_DC, 0);   // Command mode
    HAL_SPI_Transmit(&hspi1, spi_buffer, 1, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(GPIOA, SH1122_PIN_CSn, 1); // Deselect OLED
}

// Send double-byte command to SH1122
static void SH1122_SendDoubleByteCommand(uint8_t cmd_h, uint8_t cmd_l)
{
	SH1122_wait_for_SPI_DMA_TX();

	spi_buffer[0] = cmd_h;
	spi_buffer[1] = cmd_l;

    HAL_GPIO_WritePin(GPIOA, SH1122_PIN_CSn, 0); // Select OLED
    HAL_GPIO_WritePin(GPIOA, SH1122_PIN_DC, 0);   // Command mode
    HAL_SPI_Transmit(&hspi1, spi_buffer, 2, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(GPIOA, SH1122_PIN_CSn, 1); // Deselect OLED
}

// Send one-byte command to SH1122
static void SH1122_SendOneByteCommandDMA(uint8_t cmd)
{
	spi_buffer[0] = cmd;

    HAL_GPIO_WritePin(GPIOA, SH1122_PIN_CSn, 0); // Select OLED
    HAL_GPIO_WritePin(GPIOA, SH1122_PIN_DC, 0);   // Command mode
    HAL_SPI_Transmit_DMA(&hspi1, spi_buffer, 1);

    SH1122_wait_for_SPI_DMA_TX();
}

// Send double-byte command to SH1122
static void SH1122_SendDoubleByteCommandDMA(uint8_t cmd_h, uint8_t cmd_l)
{
	spi_buffer[0] = cmd_h;
	spi_buffer[1] = cmd_l;

    HAL_GPIO_WritePin(GPIOA, SH1122_PIN_CSn, 0); // Select OLED
    HAL_GPIO_WritePin(GPIOA, SH1122_PIN_DC, 0);   // Command mode
    HAL_SPI_Transmit_DMA(&hspi1, spi_buffer, 2);

    SH1122_wait_for_SPI_DMA_TX();
}

//-------------------------------------------

/**
 * Set Lower Column Address of display RAM: (00H - 0FH)
 * Set Higher Column Address of display RAM: (10H - 17H)
 * Specify column address of display RAM.
 * Divide the column address into 3 higher bits and 4 lower bits. Set each of them into successions.
 * When the microprocessor repeats to access to the display RAM, the column address counter is incremented during each access until address 127 is accessed.
 * The row address is not changed during this time.
*/
static void SH1122_SetColumnAddress(uint8_t value)
{
	uint8_t cmd_h;
	uint8_t cmd_l;

    if (value > 0x7F)
        return;

    cmd_h = (value >> 4) + 0x10;
    cmd_l = value & 0x0F;
    SH1122_SendDoubleByteCommand(cmd_h, cmd_l);
}

//3. - 5. Blank

//6.
/**
 *  Set Display Start Line: (40H - 7FH)
 *  Specify Row address to determine the initial display line or COM0.
 *  The RAM display data becomes the top line of OLED screen.
 *  It is followed by the higher number of lines in ascending order, corresponding to the duty cycle.
 *  When this command changes the Row address, the smooth scrolling or page change takes place.
*/
static void SH1122_SetDisplayStartLine(uint8_t value)
{
	uint8_t cmd;
    if (value > 0x3F)
        return;

    cmd = value + 0x40;
    SH1122_SendOneByteCommand(cmd);
}

/**
 * 7. Set Contrast Control Register: (Double Bytes Command) (81H)
 * This command is to set contrast setting of the display.
 * The chip has 256 contrast steps from 00 to FF.
 * The segment output current increases as the contrast step value increases.
 * Segment output current setting: ISEG = α/256 X IREF X scale factor Where:
 * α is contrast step; IREF is reference current equals to 15.625µA; Scale factor = 32.
*/
void SH1122_SetContrast(uint8_t value)
{
    uint8_t cmd = SH1122_CMD_CONTRAST;
    SH1122_SendDoubleByteCommand(cmd, value);
}

/**
 * 8. Set Segment Re-map: (A0H - A1H)
 * Change the relationship between RAM column address and segment driver.
 * The order of segment driver output pads can be reversed by software.
 * This allows flexible IC layout during OLED module assembly.
 * For details, refer to the column address section of ADC.
 * When display data is written or read, the column address is incremented by 1.
*/
static void SH1122_SetSegmentRemap(uint8_t value)
{
    uint8_t cmd = value + SH1122_CMD_SEG_RMAP;
    SH1122_SendOneByteCommand(cmd);
}

/**
 * 9. Set Entire Display OFF/ON: (A4H - A5H)
 * Forcibly turn the entire display on regardless of the contents of the display data RAM.
 * At this time, the contents of the display data RAM are held.
 * This command has priority over the normal/reverse display command.
 */
static void SH1122_EntireDisplayOnOff(uint8_t state)
{
    uint8_t cmd = SH1122_CMD_EDISP_OFF;
    if (state == SH1122_ENTIRE_ON)
    	cmd = SH1122_CMD_EDISP_ON;
    SH1122_SendOneByteCommand(cmd);
}

/**
 * 10. Set Normal/Reverse Display: (A6H - A7H)
 * Reverse the display ON/OFF status without rewriting the contents of the display data RAM.
 */
static void SH1122_DisplayMode(uint8_t state)
{
    uint8_t cmd = SH1122_CMD_MODE_NRM;
    if (state == SH1122_MODE_REVERSE)
    	cmd = SH1122_CMD_MODE_REV;
    SH1122_SendOneByteCommand(cmd);
}

/**
 * 11. Set Multiplex Ration: (Double Bytes Command) (A8H)
 * This command switches default 64 multiplex modes to any multiplex ratio from 1 to 64.
 * The output pads COM0-COM63 will be switched to corresponding common signal.
 */
static void SH1122_SetMultiplexRation(uint8_t value)
{
	uint8_t cmd;
    if (value > 0x3F)
        return;

    cmd = SH1122_CMD_MODE_MUX;
    SH1122_SendDoubleByteCommand(cmd, value);
}

//12. DC-DC Setting: (Double Bytes Command) (ADH)
/*
 * This command is to control the DC-DC voltage converter status and the switch frequency. Issuing this command then
display ON command will turn on the converter. The panel display must be off while issuing this command.
 */
static void SH1122_DC_DC_Settings(uint8_t state, uint8_t freq)
{
    uint8_t value = state | freq;
    SH1122_SendDoubleByteCommand(SH1122_CMD_DC_DC_MODE, value);
}

/**
 * 13. Display OFF/ON: (AEH - AFH)
 * Alternatively turns the display on and off.
 */
static void SH1122_DisplayPower(uint8_t state)
{
    uint8_t cmd = SH1122_CMD_DISP_OFF;
    if (state == SH1122_POWER_ON)
    	cmd = SH1122_CMD_DISP_ON;
    SH1122_SendOneByteCommand(cmd);
}

/**
 * 14. Set Row Address of Display RAM: (Double Bytes Command) (B0H)
 * Specify Row address to load display RAM data to Row address register.
 * Any RAM data bit can be accessed when its Row address and column address are specified.
 * The display remains unchanged even when the Row address is changed.
 */
static void SH1122_SetRowAddress(uint8_t value)
{
	uint8_t cmd;
    if (value > 0x3F)
        return;

    cmd = SH1122_CMD_MODE_ROW;
    SH1122_SendDoubleByteCommand(cmd, value);
}

/**
 * 15. Set Common Output Scan Direction: (C0H - C8H)
 * This command sets the scan direction of the common output allowing layout flexibility in OLED module design.
 * In addition, the display will have immediate effect once this command is issued.
 * That is, if this command is sent during normal display, the graphic display will be vertically flipped.
 */
static void SH1122_SetScanDirection(uint8_t direction)
{
    uint8_t cmd = SH1122_CMD_SCAN_N0;
    if (direction == SH1122_SCAN_NORMAL)
    	cmd = SH1122_CMD_SCAN_0N;
    SH1122_SendOneByteCommand(cmd);
}

/**
 * 16. Set Display Offset: (Double Bytes Command) (D3H)
 * The next command specifies the mapping of display start line to one of COM0-63
 * (it is assumed that COM0 is the display start line, that equals to 0).
 * For example, to move the COM16 towards the COM0 direction for 16 lines, the 6-bit data in the second byte should be given by 010000.
 * To move in the opposite direction by 16 lines, the 6-bit data should be given by (64-16), so the second byte should be 100000.
 */
static void SH1122_SetDisplayOffset(uint8_t value)
{
	uint8_t cmd;
    if (value > 0x3F)
        return;

    cmd = SH1122_CMD_MODE_OFFSET;
    SH1122_SendDoubleByteCommand(cmd, value);
}

/**
 * 17. Set Display Clock Divide Ratio/Oscillator Frequency: (Double Bytes Command) (D5H)
 * This command is used to set the frequency of the internal display clocks (DCLKs).
 * It is defined as the divide ratio (Value from 1 to 16) used to divide the oscillator frequency.
 * POR is 1. Frame frequency is determined by divide ratio, number of display clocks per row, MUX ratio and oscillator frequency.
 */
static void SH1122_SetDisplayClock(uint8_t divider, uint8_t frequency)
{
	uint8_t cmd;
	uint8_t value;

    if ((divider > 0x0F) || (frequency > 0x0F))
        return;

    cmd = SH1122_CMD_MODE_DIVIDE;
    value = (frequency << 4) & divider;
    SH1122_SendDoubleByteCommand(cmd, value);
}

/**
 * 18. Set Discharge/Precharge Period: (Double Bytes Command) (D9H)
 * This command is used to set the duration of the Precharge/Discharge period.
 * The interval is counted in number of DCLK.
 * POR is 2 DCLKs.
 */
static void SH1122_SetDisPreChargePeriod(uint8_t value)
{
    uint8_t cmd = SH1122_CMD_MODE_CHARGE;
    SH1122_SendDoubleByteCommand(cmd, value);
}

/**
 * 19. Set VCOM Deselect Level: (Double Bytes Command) (DBH)
 * This command is to set the common pad output voltage level at deselect stage.
 */
static void SH1122_VCOMDeselectLevel(uint8_t value)
{
    uint8_t cmd = SH1122_CMD_MODE_VCOM;
    SH1122_SendDoubleByteCommand(cmd, value);
}

/**
 * 20. Set VSEGM Level: (Double Bytes Command) (DCH)
 * This command is to set the segment pad output voltage level at pre-charge stage.
 */
static void SH1122_VSEGMLevel(uint8_t value)
{
    uint8_t cmd = SH1122_CMD_MODE_VSEGM;
    SH1122_SendDoubleByteCommand(cmd, value);
}

/**
 * 21. Set Discharge VSL Level (30H - 3FH)
 * This command is to set the Segment output discharge voltage level.
 */
static void SH1122_SetDischargeVSLLevel(uint8_t value)
{
    if (value > 0x0F)
        return;

    uint8_t cmd = value + SH1122_CMD_DISCHARGE_LVL;
    SH1122_SendOneByteCommand(cmd);
}

//22. Read-Modify-Write: (E0H)
/* A pair of Read-Modify-Write and End commands must always be used. Once read-modify-write is issued, column address
is not incremental by read display data command but incremental by write display data command only. It continues until End
command is issued. When the End is issued, column address returns to the address when read-modify-write is issued. This
can reduce the microprocessor load when data of a specific display area is repeatedly changed during cursor blinking or
others. */

//23. End: (EEH)
/* Cancels Read-Modify-Write mode and returns column address to the original address (when Read-Modify-Write is issued.)*/

//24. NOP: (E3H)
/* Non-Operation Command. */

/**
 * 25. Write Display Data
 * Write 8-bit data in display RAM.
 * As the column address is incremental by 1 automatically after each write, the microprocessor can continue to write data of multiple words.
 */
static void SH1122_WriteData(uint8_t *pData, uint16_t DataLen)
{
    HAL_GPIO_WritePin(GPIOA, SH1122_PIN_CSn, GPIO_PIN_RESET); // Select OLED
    HAL_GPIO_WritePin(GPIOA, SH1122_PIN_DC, GPIO_PIN_SET);   // Data mode
    HAL_SPI_Transmit_DMA(&hspi1, (uint8_t *)pData, DataLen);
//    HAL_GPIO_WritePin(GPIOA, SH1122_PIN_CSn, GPIO_PIN_SET); // Deselect OLED
    SH1122_wait_for_SPI_DMA_TX();
}

//26. Read Status
//27. Read Display Data
/*Reads 8-bit data from display RAM area specified by column address and Row address. As the column address is
increment by 1 automatically after each writing, the microprocessor can continue to read data of multiple words. A single
dummy read is required immediately after column address being setup. Refer to the display RAM section of FUNCTIONAL
DESCRIPTION for details. Note that no display data can be read via the serial interface. */

//-------------------------------------------

static void SH1122_Reset(void)
{
    HAL_GPIO_WritePin(GPIOA, SH1122_PIN_RESn, GPIO_PIN_RESET);
    HAL_Delay(10);
    HAL_GPIO_WritePin(GPIOA, SH1122_PIN_RESn, GPIO_PIN_SET);
    HAL_Delay(10);
}

static void SH1122_ClearRAM(uint8_t value)
{
	uint16_t i;
	for (i = 0; i < SH1122_FRAME_BUFFER_SIZE; i++)
		FrameBuffer[i] = (value & 0x0F) | ((value & 0x0F) << 4);
//	SH1122_SetColumnAddress(3);
//	SH1122_SetRowAddress(0);
    SH1122_WriteData(FrameBuffer, SH1122_FRAME_BUFFER_SIZE);
}

 void SH1122_ClearAll(uint8_t value)
{
	uint16_t i;
	for (i = 0; i < SH1122_FRAME_BUFFER_SIZE; i++)
		FrameBuffer[i] = (value & 0x0F) | ((value & 0x0F) << 4);
}

//-------------------------------------------
/*
static void SH1122_Set_Update_Area(uint16_t x_min, uint16_t y_min, uint16_t x_max, uint16_t y_max)
{
	if (UpdateX_Min > x_min)
		UpdateX_Min = x_min;
	if (UpdateY_Min > y_min)
		UpdateY_Min = y_min;

	if (UpdateX_Max < x_max)
		UpdateX_Max = x_max;
	if (UpdateY_Max < y_max)
		UpdateY_Max = y_max;
}
*/
void SH1122_SetOrienation(uint8_t state)
{
    if (state == SH1122_DISP_ROTATE180)
    {
        SH1122_SetSegmentRemap(SH1122_DISP_ROTATE180);
        SH1122_SetScanDirection(SH1122_SCAN_REVERSE);
        SH1122_SetDisplayStartLine(32);
    }
    else
    {
    	SH1122_SetSegmentRemap(SH1122_DISP_NORMAL);
		SH1122_SetScanDirection(SH1122_SCAN_NORMAL);
		SH1122_SetDisplayStartLine(0);
    }
    orientation = state;
}

void SH1122_Init(void)
{
    SH1122_Reset();
    SH1122_ClearRAM(0);

    SH1122_DC_DC_Settings(SH1122_MODE_IDLE, SH1122_FREQ_06SF);
    SH1122_SetMultiplexRation(0x3F);
    SH1122_SetContrast(0x80);
	SH1122_SetOrienation(SH1122_DISP_ROTATE180);
	SH1122_SetDisplayClock(0x0F, 0x05);
	SH1122_SetDisPreChargePeriod(0x22);
	SH1122_VCOMDeselectLevel(0x35);
	SH1122_VSEGMLevel(0x35);
	SH1122_SetDischargeVSLLevel(0x00);

    SH1122_DisplayPower(SH1122_POWER_ON);
    HAL_Delay(100);
}

void SH1122_SendFrame(void)
{
//	SH1122_SetColumnAddress(0);
//	SH1122_SetRowAddress(0);
    SH1122_WriteData(FrameBuffer, SH1122_FRAME_BUFFER_SIZE);
}
/*
void SH1122_UpdateArea(void)
{
	uint8_t y;
	uint32_t pos_start;
	uint8_t length;

	for (y = UpdateY_Min; y < UpdateY_Max; y++)
	{
		pos_start = SSH1122_GetBufferPos(UpdateX_Min, y);
		length = (UpdateX_Max >> 1) - (UpdateX_Min >> 1) + 1;

		SH1122_SetColumnAddress(UpdateX_Min >> 1);
		SH1122_SetRowAddress(y);
		SH1122_WriteData(FrameBuffer + pos_start, length);
	}

	//Reset values
	UpdateX_Min = SH1122_WIDTH;
	UpdateY_Min = SH1122_HEIGHT;
	UpdateX_Max = 0;
	UpdateY_Max = 0;
}
*/
static uint32_t SSH1122_GetBufferPos(uint16_t x, uint16_t y)
{
	return (x + (y * SH1122_WIDTH)) >> 1;
}

void SH1122_DrawPixel(uint16_t x, uint16_t y, uint8_t color)
{
	uint32_t pos;
	uint8_t blend_color = color & (~SH1122_BIT_BLEND);

    if ((x >= SH1122_WIDTH) || (y >= SH1122_HEIGHT))
        return;

    pos = SSH1122_GetBufferPos(x, y);

    if (x & 0x01)
    {
    	if (color & SH1122_BIT_BLEND)
    	{
			blend_color += FrameBuffer[pos] & 0x0F;
			if (blend_color > 1)
				blend_color = blend_color >> 1;
    	}
    	FrameBuffer[pos] = (FrameBuffer[pos] & 0xF0) | (blend_color & 0x0F);
    }
    else
    {
    	if (color & SH1122_BIT_BLEND)
		{
			blend_color += FrameBuffer[pos] >> 4;
			if (blend_color > 1)
				blend_color = blend_color >> 1;
		}
    	FrameBuffer[pos] = (FrameBuffer[pos] & 0x0F) | ((blend_color & 0x0F) << 4);
    }

//    SH1122_Set_Update_Area(x, y, x, y);
}

void SH1122_DrawLine(int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint8_t color)
{
    int16_t deltaX = abs(x2 - x1);
    int16_t deltaY = abs(y2 - y1);
    int16_t signX = x1 < x2 ? 1 : -1;
    int16_t signY = y1 < y2 ? 1 : -1;

    int16_t error = deltaX - deltaY;

    SH1122_DrawPixel(x2, y2, color);

    while (x1 != x2 || y1 != y2)
    {
    	SH1122_DrawPixel(x1, y1, color);
        int16_t error2 = error * 2;

        if (error2 > -deltaY)
        {
            error -= deltaY;
            x1 += signX;
        }

        if (error2 < deltaX)
        {
            error += deltaX;
            y1 += signY;
        }
    }
//    SH1122_Set_Update_Area(x1, y1, x2, y2);
}

void SH1122_DrawRectangle(int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint8_t color)
{
	SH1122_DrawLine(x1, y1, x1, y2, color);
	SH1122_DrawLine(x2, y1, x2, y2, color);
	SH1122_DrawLine(x1, y1, x2, y1, color);
	SH1122_DrawLine(x1, y2, x2, y2, color);
//	SH1122_Set_Update_Area(x1, y1, x2, y2);
}

void SH1122_DrawRectangleFilled(int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint8_t bColor, uint8_t fColor)
{
	int16_t tmp;
	int16_t y_start;

    if (x1 > x2)
    {
    	tmp = x1;
        x1 = x2;
        x2 = tmp;
    }

    if (y1 > y2)
    {
    	tmp = y1;
        y1 = y2;
        y2 = tmp;
    }

    // Fill
    y_start = y1;

    while (y_start <= y2)
    {
    	SH1122_DrawLine(x1, y_start, x2, y_start, fColor);
        y_start++;
    }

    // Border
    SH1122_DrawLine(x1, y1, x1, y2, bColor);
    SH1122_DrawLine(x2, y1, x2, y2, bColor);
    SH1122_DrawLine(x1, y1, x2, y1, bColor);
    SH1122_DrawLine(x1, y2, x2, y2, bColor);

//    SH1122_Set_Update_Area(x1, y1, x2, y2);
}

uint8_t SH1122_DrawChar(char character, FontDef font, uint8_t char_accent, uint8_t length_mode)
{
    uint16_t x, y, fontData, pos;
    uint8_t selectedChar = (uint8_t) character;
    uint16_t symbol_pos;
    uint8_t length = 0;

    uint16_t char_x_start;
    uint16_t char_y_start;

	uint16_t size_x = font.width;
	uint16_t size_y = font.height;

    if (character < 32 ||
       (character > 0x7E && character < 0xA8) ||	//Ё
	   (character > 0xA8 && character < 0xB8) ||	//ё
	   (character > 0xB8 && character < 0xC0))		//Кирилица
    	selectedChar = ' ';
//        return 0;

    if (selectedChar < 0x7F)		selectedChar -= 32;
    else if (selectedChar == 0xA8)	selectedChar  = 95;	//Ё
    else if (selectedChar == 0xB8)	selectedChar  = 96;	//ё
    else if (selectedChar >= 0xC0)	selectedChar -= 95;	//Кирилица

    if (SH1122_WIDTH < (CurrentX + font.width))
    {
    	CurrentX = 0;
    	CurrentY = CurrentY + font.height;

    	if (SH1122_HEIGHT < (CurrentY + font.height))
			return 0;
    }

    if (selectedChar > 0)	//not space
    {
    	selectedChar--;	//skip space

		symbol_pos    = font.index[selectedChar];

		char_x_start = font.data[symbol_pos];
		size_x       = font.data[symbol_pos + 1];		//char_x_end
		char_y_start = font.data[symbol_pos + 2];
		size_y       = font.data[symbol_pos + 3];		//char_y_end

		size_x = size_x - char_x_start + 1;
		size_y = size_y - char_y_start + 1;

		if (length_mode == 0)
		{
			if (char_accent > 0)
				SH1122_DrawRectangleFilled(CurrentX, CurrentY+1, CurrentX + size_x, CurrentY + font.height - 2, 0x0F, 0x0F);

			for (y = 0; y < size_y; y++)
			{
				for(x = 0; x < size_x; x++)
				{
					pos = x + y * size_x;

					if (pos & 0x01)
					{
						pos = pos >> 1;
						fontData = font.data[symbol_pos + pos + 4] & 0x0F;
					}
					else
					{
						pos = pos >> 1;
						fontData = font.data[symbol_pos + pos + 4] >> 4;
					}

					//Add Brightness
					if (fontData < 0x07)
						fontData = fontData << 1;
					else
						fontData = 0x0F;

					if (char_accent > 0)
						fontData = 0x0F - fontData;

					//Draw
					if (length_mode == 0 && (draw_mode == SH1122_MODE_SOLID ||
							(draw_mode == SH1122_MODE_TRANSPARENT && fontData > 0) || char_accent > 0))
						SH1122_DrawPixel(CurrentX + x + char_x_start, CurrentY + y + char_y_start, fontData);
				}
			}
	//		SH1122_Set_Update_Area(CurrentX, CurrentY, CurrentX + size_x + 1, CurrentY + Font.height);
			CurrentX += size_x + 1;
		}
		else
			length += size_x + 1;
    }
    else
    {
    	if (length_mode == 0)
    	{
			if (char_accent > 0)
				SH1122_DrawRectangleFilled(CurrentX, CurrentY, CurrentX + (font.width >> 1), CurrentY + font.height, 0x0F, 0x0F);
			CurrentX += font.width >> 1;
    	}
    	else
    		length += font.width >> 1;
//    	SH1122_Set_Update_Area(CurrentX, CurrentY, CurrentX + Font.width, CurrentY + Font.height);
    }

    if (length_mode == 0)
    	return CurrentX;
    else
    	return length;
}

uint16_t SH1122_Strlen(char * str, uint8_t size, FontDef Font)
{
	uint16_t length = 0;
	for (uint8_t i = 0; i < size; i++)
	{
		if (str[i] == 0)
			break;
		length += SH1122_DrawChar(str[i], Font, 0, 1);
	}

	// Everything ok
	return length;
}

uint8_t SH1122_WriteString(char * str, uint8_t size, FontDef Font)
{
	for (uint8_t i = 0; i < size; i++)
	{
		if (str[i] == 0)
			break;
        SH1122_DrawChar(str[i], Font, 0, 0);
    }

    // Everything ok
    return CurrentX;
}

uint8_t SH1122_WriteStringAccent(char * str, uint8_t size, FontDef Font, int8_t char_accent)
{
	for (uint8_t i = 0; i < size; i++)
	{
		if (str[i] == 0)
			break;
		if (i == char_accent)
			SH1122_DrawChar(str[i], Font, 1, 0);
		else
			SH1122_DrawChar(str[i], Font, 0, 0);
    }

    // Everything ok
    return CurrentX;
}

void SH1122_SetCursor(uint16_t x, uint16_t y)
{
    CurrentX = x;
    CurrentY = y;
}

void SH1122_DrawBitmap(uint16_t img_x, uint16_t img_y, BitmapDef bitmap, uint8_t mirror_h, uint8_t mirror_v)
{
	uint16_t x, y, imgData;
	uint16_t x_final, y_final;
	uint16_t pos;

	for (y = 0; y < bitmap.height; y++)
	{
		for (x = 0; x < bitmap.width; x++)
		{
			pos = x + y * bitmap.width;

			if (pos & 0x01)
			{
				pos = pos >> 1;
				imgData = bitmap.data[pos] & 0x0F;
			}
			else
			{
				pos = pos >> 1;
				imgData = bitmap.data[pos] >> 4;
			}

			if (mirror_h)
				x_final = img_x + (bitmap.width - x - 1);
			else
				x_final = img_x + x;

			if (mirror_v)
				y_final = img_y + (bitmap.height - y - 1);
			else
				y_final = img_y + y;

			if (draw_mode == SH1122_MODE_SOLID ||
					(draw_mode == SH1122_MODE_TRANSPARENT && imgData > 0))
				SH1122_DrawPixel(x_final, y_final, imgData);
		}
	}
}

void SH1122_DrawBitmapRLE(uint16_t img_x, uint16_t img_y, BitmapDef bitmap, uint8_t mirror_h, uint8_t mirror_v)
{
	uint16_t x = 0;
	uint16_t y = 0;
	uint8_t imgData;
	uint16_t x_final, y_final;
	uint16_t pos = 0;
	uint8_t i, repeats;

	while (y < bitmap.height)
//	for (y = 0; y < bitmap.height; y++)
	{
		while (x < bitmap.width)
//		for (x = 0; x < bitmap.width; x++)
		{
			repeats = (bitmap.data[pos] >> 4) + 1;
			imgData = bitmap.data[pos] & 0x0F;
			pos++;

			for (i = 0; i < repeats; i++)
			{
				if (mirror_h)
					x_final = img_x + (bitmap.width - x - 1);
				else
					x_final = img_x + x;

				if (mirror_v)
					y_final = img_y + (bitmap.height - y - 1);
				else
					y_final = img_y + y;

				if (draw_mode == SH1122_MODE_SOLID ||
						(draw_mode == SH1122_MODE_TRANSPARENT && imgData > 0))
					SH1122_DrawPixel(x_final, y_final, imgData);

				if (x < bitmap.width - 1)
					x++;
				else
				{
					x = 0;
					y++;
				}
				if (y == bitmap.height)
					break;
			}
			if (y == bitmap.height)
				break;
		}
		if (y == bitmap.height)
			break;
	}
}

void SH1122_DrawScreenEeprom(uint32_t address, uint8_t mirror_h, uint8_t mirror_v)
{
	uint16_t addr = address;
	uint16_t index = 0;
	uint16_t i = 0;

	for (i = 0; i < SH1122_FRAME_BUFFER_SIZE/EEPROM_CHUNK_SIZE; i++)
	{
		at24_read(address, FrameBuffer + index, EEPROM_CHUNK_SIZE, HAL_MAX_DELAY);
		index += EEPROM_CHUNK_SIZE;
		addr += EEPROM_CHUNK_SIZE;
	}
}
