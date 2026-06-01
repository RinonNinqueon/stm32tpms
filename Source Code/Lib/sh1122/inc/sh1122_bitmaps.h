#include <stdint.h>

#ifndef __SH1122_BITMAPS_H__
#define __SH1122_BITMAPS_H__

#define FONT_1BIT	8
#define FONT_4BIT	4

typedef struct {
	uint16_t width;    /*!< Font width in pixels */
	uint16_t height;   /*!< Font height in pixels */
	const uint8_t *data; /*!< Pointer to data font data array */
} BitmapDef;

extern BitmapDef BitmapCarRLE;
extern BitmapDef BitmapCarFLRLE;
extern BitmapDef BitmapCarRLRLE;

extern BitmapDef BitmapWireless;
extern BitmapDef BitmapEeprom;
extern BitmapDef BitmapEepromBad;
extern BitmapDef BitmapRadio;
extern BitmapDef BitmapUsbRLE;

extern BitmapDef BitmapSun;
extern BitmapDef BitmapSnow;

extern BitmapDef BitmapChange;

extern BitmapDef BitmapLogoRLE;

#endif // __SH1122_BITMAPS_H__
