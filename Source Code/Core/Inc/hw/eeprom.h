#ifndef EEPROM_H
#define EEPROM_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>
#include "protocols\tpms_protocols.h"

uint8_t eeprom_init(void);

void eeprom_read_preferences(uint8_t* buffer, uint8_t size);
uint32_t eeprom_read_tire_id(uint8_t tire);
void eeprom_read_protocol(uint8_t id, TpmsProtocol_t * protocol);
void eeprom_read_protocol_name(uint8_t id, char * str);

void eeprom_write_preferences(uint8_t* buffer, uint8_t size);
void eeprom_write_tire_id(uint8_t tire, uint32_t id, uint8_t check);
void eeprom_write_protocol(TpmsProtocol_t * protocol, uint8_t id, uint8_t check);

uint8_t eeprom_get_protocol_count(void);

void eeprom_restore_defaults(void);

#define EEPROM_HEADER_0	'T'
#define EEPROM_HEADER_1	'P'
#define EEPROM_HEADER_2	'M'
#define EEPROM_HEADER_3	'S'

#define EEPROM_HEADER_LENGTH	4

//Section ID Markers
#define EEPROM_SECTION_PREFERENCES	0x24
#define EEPROM_SECTION_ID		0x07
#define EEPROM_SECTION_PROTOCOL	0x19
#define EEPROM_SECTION_CRC		0xFE

//Section Address
#define EEPROM_LOGO				0x0000
#define EEPROM_START			0x0000
#define EEPROM_PREFERENCES_ADDR	EEPROM_START + 0x05
#define EEPROM_TIRES_ADDR		EEPROM_START + 0x0C
#define EEPROM_TIRES_SHIFT		0x0C
#define EEPROM_PROTOCOLS_ADDR	EEPROM_START + 0x40

//EEPROM Modes
#define EEPROM_CRC_READ			0x00
#define EEPROM_CRC_WRITE		0x01

//Errors
#define EEPROM_ERROR_HEADER		0x01
#define EEPROM_ERROR_PREFERENCES 0x02
#define EEPROM_ERROR_TIRE		0x03
#define EEPROM_ERROR_TIRE_ID	0x04
#define EEPROM_ERROR_CRC_ID		0x05
#define EEPROM_ERROR_CRC		0x06
#define EEPROM_ERROR_PROTOCOL	0x07
#define EEPROM_ERROR_PROTOCOL_ID 0x08
#define EEPROM_ERROR_INDEX_TABLE 0x09

/*-----
	| 0x00 - 0x03 | 54 50 4D 53 | Header     |
	| 0x04        | 24          | Preferences Marker |
	| 0x05 - 0x0A | 00 00 00 00 | Preferences |
	------------------------------------------
	| 0x0B        | 07          | ID Marker  |
	------------------------------------------	Summer
	| 0x0C        | 00          | Tire       |
	| 0x0D - 0x10 | 00 00 00 00 | ID         |
	| 0x11        | 01          | Tire       |
	| 0x12 - 0x15 | 00 00 00 00 | ID         |
	| 0x16        | 02          | Tire       |
	| 0x17 - 0x1A | 00 00 00 00 | ID         |
	| 0x1B        | 03          | Tire       |
	| 0x1C - 0x1F | 00 00 00 00 | ID         |
	| 0x20        | 04          | Tire       |
	| 0x21 - 0x24 | 00 00 00 00 | ID         |
	------------------------------------------
	| 0x25        | 10          | Tire       |	Winter
	| 0x26 - 0x29 | 00 00 00 00 | ID         |
	| 0x2A        | 11          | Tire       |
	| 0x2B - 0x2E | 00 00 00 00 | ID         |
	| 0x2F        | 12          | Tire       |
	| 0x30 - 0x33 | 00 00 00 00 | ID         |
	| 0x34        | 13          | Tire       |
	| 0x35 - 0x38 | 00 00 00 00 | ID         |
	| 0x39        | 14          | Tire       |
	| 0x3A - 0x3D | 00 00 00 00 | ID         |
	------------------------------------------
	| 0x3E        | FE          | CRC Marker |
	| 0x3F        | 00          | CRC        |
	------------------------------------------
	------------------------------------------
	| 0x40        | 19          | Protocols  |
	| 0x41        | 01          | Count      |
	------------------------------------------
	| 0x00        | 00          | Protocl ID |
	| 0x01        | 00          | Decoder    |
	| 0x02        | 09          | Packet Len |
	| 0x03 - 0x04 | 00 00       | Freq High  |
	| 0x05 - 0x06 | 00 00       | Freq Low   |
	| 0x07 - 0x36 | ** ** ** ** | Registers  |
	| 0x37 - 0x56 | ** ** ** ** | Name       |
	------------------------------------------
	| N           | FE          | CRC Marker |
	| N+1         | 00          | CRC        |
	------------------------------------------
----*/

#define	EEPROM_OK			0
#define	EEPROM_NOT_FOUND	1
#define	EEPROM_DATA_ERROR	2

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* EEPROM_H */
