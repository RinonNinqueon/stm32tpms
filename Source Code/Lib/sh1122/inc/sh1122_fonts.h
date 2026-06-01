#include <stdint.h>

#ifndef __SH1122_FONTS_H__
#define __SH1122_FONTS_H__

typedef struct {
	uint8_t width;    /*!< Font width in pixels */
	uint8_t height;   /*!< Font height in pixels */
	const uint8_t *data; /*!< Pointer to data font data array */
	const uint16_t *index; /*!< Pointer to data font data array */
} FontDef;

#define CHAR_DEGREE		'`'
#define CHAR_ARROW_UP	'{'
#define CHAR_ARROW_DOWN	'}'

extern FontDef Font8x12;
extern FontDef Font10x15;
extern FontDef Font12x16;

#endif // __SH1122_FONTS_H__
