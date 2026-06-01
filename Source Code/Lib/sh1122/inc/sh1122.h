#ifndef SH1122_H
#define SH1122_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>
#include "sh1122_bitmaps.h"
#include "sh1122_fonts.h"

#define EEPROM_CHUNK_SIZE	128
// Display size
#define SH1122_WIDTH	256
#define SH1122_HEIGHT	64
#define SH1122_FRAME_BUFFER_SIZE (SH1122_WIDTH * SH1122_HEIGHT / 2)

#define SH1122_POWER_OFF 0
#define SH1122_POWER_ON 1

#define SH1122_ENTIRE_OFF 0
#define SH1122_ENTIRE_ON 1

#define SH1122_MODE_NORMAL 0
#define SH1122_MODE_REVERSE 1

#define SH1122_SCAN_NORMAL 0
#define SH1122_SCAN_REVERSE 1

#define SH1122_DISP_NORMAL 0
#define SH1122_DISP_ROTATE180 1

enum {
	SH1122_MODE_SOLID,
	SH1122_MODE_TRANSPARENT,
};

#define SH1122_BIT_BLEND	0x80

#define SH1122_MODE_SLEEP	0
#define SH1122_MODE_IDLE	1

#define SH1122_FREQ_06SF	0x00
#define SH1122_FREQ_07SF	0x02
#define SH1122_FREQ_08SF	0x04
#define SH1122_FREQ_09SF	0x06
#define SH1122_FREQ_SF		0x08
#define SH1122_FREQ_11SF	0x0A
#define SH1122_FREQ_12SF	0x0C
#define SH1122_FREQ_13SF	0x0E

#define LEFT 0
#define RIGHT 1
#define CENTER 2
#define TOP 3
#define BOTTOM 4

#define SH1122_PIN_CSn	GPIO_PIN_2
#define SH1122_PIN_DC	GPIO_PIN_3
#define SH1122_PIN_RESn	GPIO_PIN_4

#define SH1122_CMD_CONTRAST	0x81
#define SH1122_CMD_SEG_RMAP	0xA0
#define SH1122_CMD_EDISP_OFF 0xA4
#define SH1122_CMD_EDISP_ON	0xA5
#define SH1122_CMD_MODE_NRM	0xA6
#define SH1122_CMD_MODE_REV	0xA7
#define SH1122_CMD_MODE_MUX	0xA8
#define SH1122_CMD_DC_DC_MODE 0xAD
#define SH1122_CMD_DISP_OFF	0xAE
#define SH1122_CMD_DISP_ON	0xAF
#define SH1122_CMD_MODE_ROW	0xB0
#define SH1122_CMD_SCAN_0N	0xC0
#define SH1122_CMD_SCAN_N0	0xC8
#define SH1122_CMD_MODE_OFFSET	0xD3
#define SH1122_CMD_MODE_DIVIDE	0xD5
#define SH1122_CMD_MODE_CHARGE	0xD9
#define SH1122_CMD_MODE_VCOM	0xDB
#define SH1122_CMD_MODE_VSEGM	0xDC
#define SH1122_CMD_DISCHARGE_LVL 0x30

/*
void SH1122_SetColumnAddress(uint8_t value);
void SH1122_SetDisplayStartLine(uint8_t value);
void SH1122_SetContrast(uint8_t value);
void SH1122_EntireDisplayOnOff(uint8_t state);
void SH1122_DisplayMode(uint8_t state);
void SH1122_SetMultiplexRation(uint8_t value);
void SH1122_DisplayPower(uint8_t state);
void SH1122_SetDisplayOffset(uint8_t value);
void SH1122_VCOMDeselectLevel(uint8_t value);
void SH1122_VSEGMLevel(uint8_t value);
void SH1122_SetDischargeVSLLevel(uint8_t value);
void SH1122_WriteData(uint8_t *pData, uint16_t DataLen);
void SH1122_SetOrienation(uint8_t state);
*/
void SH1122_SetContrast(uint8_t value);
void SH1122_ClearAll(uint8_t value);
void SH1122_set_mode(uint8_t new_mode);
uint8_t SH1122_SPI_DMA_Ready(void);
void SH1122_Init(void);
void SH1122_SendFrame(void);
void SH1122_DrawPixel(uint16_t x, uint16_t y, uint8_t color);
void SH1122_DrawLine(int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint8_t color);
void SH1122_DrawRectangle(int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint8_t color);
void SH1122_DrawRectangleFilled(int16_t x1, int16_t y1, int16_t x2, int16_t y2, uint8_t bColor, uint8_t fColor);
uint8_t SH1122_DrawChar(char character, FontDef font, uint8_t char_accent, uint8_t length_mode);
uint16_t SH1122_Strlen(char * str, uint8_t size, FontDef Font);
uint8_t SH1122_WriteString(char * str, uint8_t size, FontDef Font);
uint8_t SH1122_WriteStringAccent(char * str, uint8_t size, FontDef Font, int8_t char_accent);
void SH1122_SetCursor(uint16_t x, uint16_t y);
void SH1122_DrawBitmap(uint16_t img_x, uint16_t img_y, BitmapDef bitmap, uint8_t mirror_h, uint8_t mirror_v);
void SH1122_DrawBitmapRLE(uint16_t img_x, uint16_t img_y, BitmapDef bitmap, uint8_t mirror_h, uint8_t mirror_v);
void SH1122_DrawScreenEeprom(uint32_t address, uint8_t mirror_h, uint8_t mirror_v);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* SH1122_H */
