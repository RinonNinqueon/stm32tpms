#ifndef DATA_TYPES_H
#define DATA_TYPES_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>

typedef union {
    uint8_t  u8;
    int8_t	 i8;
    uint16_t  u16;
    uint32_t u32;
    float    f;
    uint8_t bytes[4];
} UniversalData_t;

typedef struct {
	uint8_t type;
	uint8_t start;
	uint8_t length;
} crc_t;

typedef struct {
	uint8_t length;
	uint8_t field;
	uint8_t exp_length;
	uint8_t * exp;
} Field_t;

typedef struct {
	uint8_t length;
	Field_t * fields;
	crc_t crc1;
	crc_t crc2;
} DataStructure_t;

typedef struct {
	UniversalData_t data;
	uint8_t type;
} Variable_t;

enum types_e {
	TYPE_NONE		= 0x00,

	TYPE_UINT8		= 0x02,
	TYPE_UINT16		= 0x04,
	TYPE_UINT32		= 0x05,
	TYPE_FLOAT		= 0x06,

	TYPE_SIGNED		= 0x40,
	TYPE_INT8		= 0x42,
	TYPE_INT16		= 0x44,
	TYPE_INT32		= 0x45,

	TYPE_BYTE 		= 0x01,
	TYPE_X			= 0x80,
};

enum fields_e {
	FIELD_NA	= 0,
	FIELD_ID	= 1,
	FIELD_PRES	= 2,
	FIELD_TEMP	= 3,
	FIELD_FLAGS	= 4,
	FIELD_BAT	= 5,
	FIELD_CRC1	= 7,
	FIELD_CRC2	= 8,
};

enum crc_e {
	CRC_NONE	= 0,
	CRC_SUM8	= 1,
	CRC_XOR8	= 2,
};

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* DATA_TYPES_H */
