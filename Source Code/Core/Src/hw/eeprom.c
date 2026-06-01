#include "hw\eeprom.h"

#include "data\tpms_data.h"
#include "protocols\tpms_protocols.h"
#include "utils\preferences.h"
#include "utils\status.h"
#include "utils\utils.h"

#include "at24cxx.h"

#include <stdlib.h>

static uint8_t protocol_count = 1;

static uint8_t eeprom_check(uint8_t read_write, uint8_t section);
static uint16_t eeprom_get_protocol_id_address(uint8_t id);

uint8_t eeprom_init(void)
{
	uint8_t resp;

	resp = at24_isConnected();

	if (resp == 0)
	{
		status_set_eeprom_not_found();
		return EEPROM_NOT_FOUND;	//No EEPROM Found
	}

	status_set_eeprom_exists();

	resp = eeprom_check(EEPROM_CRC_READ, EEPROM_SECTION_PROTOCOL);

	if (resp > 0)
	{
		status_set_eeprom_data_error();
		return resp + 1;	//EEPROM Data Error
	}

	status_set_eeprom_data_ok();
	return EEPROM_OK;	//OK
}

//--------CHECK--------

static uint8_t eeprom_check(uint8_t read_write, uint8_t section)
{
	uint16_t addr = EEPROM_START;
	uint8_t eeprom_data[64];
	uint8_t crc = 0;
	uint8_t i;
	uint8_t index = 0;
	uint16_t * index_table;

	at24_read(addr, eeprom_data, 64, 100);

	if (eeprom_data[0] != EEPROM_HEADER_0 ||
		eeprom_data[1] != EEPROM_HEADER_1 ||
		eeprom_data[2] != EEPROM_HEADER_2 ||
		eeprom_data[3] != EEPROM_HEADER_3)
		return EEPROM_ERROR_HEADER;

	addr += EEPROM_HEADER_LENGTH;							//0x04
	index += EEPROM_HEADER_LENGTH;
	if (eeprom_data[index] != EEPROM_SECTION_PREFERENCES)
		return EEPROM_ERROR_PREFERENCES;

	addr += PREFERENCES_BYTE_COUNT + 1;						//0x0B
	index += PREFERENCES_BYTE_COUNT + 1;
	if (eeprom_data[index] != EEPROM_SECTION_ID)
		return EEPROM_ERROR_TIRE;

//------------------------------------------------
	addr += 1;												//0x0C
	index += 1;
	if (eeprom_data[index +  0] != 0x00 ||					//0x0C
		eeprom_data[index +  5] != 0x01 ||					//0x11
		eeprom_data[index + 10] != 0x02 ||					//0x16
		eeprom_data[index + 15] != 0x03 ||					//0x1B
		eeprom_data[index + 20] != 0x04)						//0x20
		return EEPROM_ERROR_TIRE_ID;

	addr += 25;												//0x25
	index += 25;
	if (eeprom_data[index +  0] != 0x10 ||					//0x25
		eeprom_data[index +  5] != 0x11 ||					//0x2A
		eeprom_data[index + 10] != 0x12 ||					//0x2F
		eeprom_data[index + 15] != 0x13 ||					//0x34
		eeprom_data[index + 20] != 0x14)						//0x39
		return EEPROM_ERROR_TIRE_ID;

//------------------------------------------------

	addr += 25;												//0x3E
	index += 25;
	crc = crc ^ crc_xor8(eeprom_data + EEPROM_TIRES_SHIFT, index-EEPROM_TIRES_SHIFT);
//	for (i = EEPROM_TIRES_SHIFT; i < index; i++)				//0x0C - 0x3D
//		crc = crc ^ eeprom_data[i];

	if (eeprom_data[index] != EEPROM_SECTION_CRC)			//0x3E
		return EEPROM_ERROR_CRC_ID;

	addr += 1;												//0x3F
	index += 1;
	if (read_write == EEPROM_CRC_READ)
	{
		if (eeprom_data[index] != crc)
			return EEPROM_ERROR_CRC;
	}
	else if (read_write == EEPROM_CRC_WRITE)
	{
		eeprom_data[0] = crc;
		at24_write(addr, eeprom_data, 1, 100);
		HAL_Delay(10);
	}

	addr += 1;												//0x40
	index += 1;

	if (section == EEPROM_SECTION_ID)
		return 0;

//------------------------------------------------

	at24_read(addr, eeprom_data, 2, 100);					//0x40 EEPROM_SECTION_PROTOCOL
	HAL_Delay(10);											//0x41 Protocols Count
	addr += 2;

	if (eeprom_data[0] != EEPROM_SECTION_PROTOCOL)
		return EEPROM_ERROR_PROTOCOL;

	protocol_count = eeprom_data[1];
	crc = eeprom_data[1];

//------------------------------------------------

	index_table = (uint16_t *)malloc(protocol_count * sizeof(uint16_t));
	for (i = 0; i < protocol_count; i++)
	{
		at24_read(addr, eeprom_data, 2, 100);
		HAL_Delay(10);
		addr += 2;

		index_table[i] = (eeprom_data[0] << 8) | eeprom_data[1];
		crc = crc ^ crc_xor8(eeprom_data, 2);
	}

//------------------------------------------------

	for (i = 0; i < protocol_count; i++)
	{
		uint8_t j;
		uint8_t len_f, len_e;

		if (addr != index_table[i])
		{
			free(index_table);
			return EEPROM_ERROR_INDEX_TABLE;
		}

		at24_read(addr, eeprom_data, 7, 100);
		HAL_Delay(10);
		addr += 7;

		crc = crc ^ crc_xor8(eeprom_data, 7);
//		for (j = 0; j < 7; j++)
//			crc = crc ^ eeprom_data[j];

		if (eeprom_data[0] != i)							//ID
		{
			free(index_table);
			return EEPROM_ERROR_PROTOCOL_ID;
		}


		at24_read(addr, eeprom_data, TPMS_PROTOCOL_REGISTERS, 100);			//uint8_t registers x47
		HAL_Delay(10);
		addr += TPMS_PROTOCOL_REGISTERS;

		crc = crc ^ crc_xor8(eeprom_data, TPMS_PROTOCOL_REGISTERS);
//		for (j = 0; j < TPMS_PROTOCOL_REGISTERS; j++)
//			crc = crc ^ eeprom_data[j];

		at24_read(addr, eeprom_data, TPMS_PROTOCOL_NAME_SIZE, 100);			//uint8_t * Name
		HAL_Delay(10);
		addr += TPMS_PROTOCOL_NAME_SIZE;

		crc = crc ^ crc_xor8(eeprom_data, TPMS_PROTOCOL_NAME_SIZE);
//		for (j = 0; j < TPMS_PROTOCOL_NAME_SIZE; j++)
//			crc = crc ^ eeprom_data[j];

//------------------------------------------------

		at24_read(addr, eeprom_data, 1, 100);
		HAL_Delay(10);
		addr += 1;

		len_f = eeprom_data[0];
		crc = crc ^ eeprom_data[0];

		for (j = 0; j < len_f; j++)
		{
			at24_read(addr, eeprom_data, 3, 100);
			HAL_Delay(10);
			addr += 3;

			crc = crc ^ crc_xor8(eeprom_data, 3);

			len_e = eeprom_data[2];
			if (len_e > 0)
			{
				at24_read(addr, eeprom_data, len_e, 100);
				HAL_Delay(10);
				addr += len_e;

				crc = crc ^ crc_xor8(eeprom_data, len_e);
			}
		}

		at24_read(addr, eeprom_data, 6, 100);
		HAL_Delay(10);
		addr += 6;

		crc = crc ^ crc_xor8(eeprom_data, 6);
	}

//------------------------------------------------

	if (read_write == EEPROM_CRC_READ)
	{
		at24_read(addr, eeprom_data, 2, 100);					//CRC Marker, CRC Value
		if (eeprom_data[0] != EEPROM_SECTION_CRC)				//CRC Marker
		{
			free(index_table);
			return EEPROM_ERROR_CRC_ID | 0x80;
		}

		if (eeprom_data[1] != crc)							//CRC Value
		{
			free(index_table);
			return EEPROM_ERROR_CRC | 0x80;
		}
	}
	else if (read_write == EEPROM_CRC_WRITE)
	{
		eeprom_data[0] = EEPROM_SECTION_CRC;
		eeprom_data[1] = crc;
		at24_write(addr, eeprom_data, 2, 100);
		HAL_Delay(10);
	}
	HAL_Delay(10);

	free(index_table);
	return 0;
}

//--------READ--------

void eeprom_read_preferences(uint8_t* buffer, uint8_t size)
{
	uint16_t addr = EEPROM_PREFERENCES_ADDR;

	if (size > PREFERENCES_BYTE_COUNT)
		size = PREFERENCES_BYTE_COUNT;

	at24_read(addr, buffer, size, 100);
	HAL_Delay(10);
}

uint32_t eeprom_read_tire_id(uint8_t tire)
{
	uint16_t addr;
	uint8_t eeprom_data[4];
	uint32_t id = 0;

	uint8_t tire_i = tire & 0x0F;
	uint8_t season = tire & 0xF0;

	if (tire_i < TPMS_TIRES && (season == 0x00 || season == 0x10))
	{
		addr = EEPROM_TIRES_ADDR + tire_i * 5 + 1;
		if (season & 0x10)	addr += 25;

		at24_read(addr, eeprom_data, 4, 100);

		id = (eeprom_data[0] << 24) |
			 (eeprom_data[1] << 16) |
			 (eeprom_data[2] <<  8) |
			 (eeprom_data[3] <<  0);
		HAL_Delay(10);
	}

	return id;
}

static uint16_t eeprom_get_protocol_id_address(uint8_t id)
{
	uint16_t addr = EEPROM_PROTOCOLS_ADDR + 2;
	uint8_t eeprom_data[2];

	if (id >= protocol_count)	//Protocols Count
		return 0xFFFF;

	addr += id * 2;

	at24_read(addr, eeprom_data, 2, 100);
	HAL_Delay(10);

	addr = (eeprom_data[0] << 8) | eeprom_data[1];
	return addr;
}

void eeprom_read_protocol(uint8_t id, TpmsProtocol_t * protocol)
{
	uint16_t addr = EEPROM_PROTOCOLS_ADDR + 2;
	uint8_t eeprom_data[8];
	uint8_t i;

	if (id >= protocol_count)	//Protocols Count
		return;

	addr = eeprom_get_protocol_id_address(id);

	at24_read(addr, eeprom_data, 7, 100);
	HAL_Delay(10);
	addr += 7;

	if (id != eeprom_data[0])
		return;

	protocol->protocol		 =  eeprom_data[1];
	protocol->packet_length	 =  eeprom_data[2];
	protocol->sync_freq_high = (eeprom_data[3] << 8) | eeprom_data[4];
	protocol->sync_freq_low	 = (eeprom_data[5] << 8) | eeprom_data[6];

	at24_read(addr, protocol->cc1101_registers, TPMS_PROTOCOL_REGISTERS, 100);
	HAL_Delay(10);
	addr += TPMS_PROTOCOL_REGISTERS;

	at24_read(addr, (uint8_t *) protocol->name, TPMS_PROTOCOL_NAME_SIZE, 100);
	HAL_Delay(10);
	addr += TPMS_PROTOCOL_NAME_SIZE;

//----Structure----

	at24_read(addr, eeprom_data, 1, 100);
	HAL_Delay(10);
	addr += 1;

	protocol->data_structure.length = eeprom_data[0];
	protocol->data_structure.fields = (Field_t *)malloc(protocol->data_structure.length * sizeof(Field_t));

	if (protocol->data_structure.fields == NULL)
		return;

	for (i = 0; i < protocol->data_structure.length; i++)
	{
		at24_read(addr, eeprom_data, 3, 100);
		HAL_Delay(10);
		addr += 3;

		protocol->data_structure.fields[i].length	  = eeprom_data[0];
		protocol->data_structure.fields[i].field 	  = eeprom_data[1];
		protocol->data_structure.fields[i].exp_length = eeprom_data[2];

		if (protocol->data_structure.fields[i].exp_length > 0)
		{
			protocol->data_structure.fields[i].exp = (uint8_t *)malloc(protocol->data_structure.fields[i].exp_length * sizeof(uint8_t));

			if (protocol->data_structure.fields[i].exp == NULL)
				return;

			at24_read(addr, protocol->data_structure.fields[i].exp, protocol->data_structure.fields[i].exp_length, 100);
			HAL_Delay(10);
			addr += protocol->data_structure.fields[i].exp_length;
		}
		else
			protocol->data_structure.fields[i].exp = NULL;
	}

	at24_read(addr, eeprom_data, 6, 100);
	HAL_Delay(10);
	addr += 6;

	protocol->data_structure.crc1.type	 = eeprom_data[0];
	protocol->data_structure.crc1.start	 = eeprom_data[1];
	protocol->data_structure.crc1.length = eeprom_data[2];
	protocol->data_structure.crc2.type	 = eeprom_data[3];
	protocol->data_structure.crc2.start	 = eeprom_data[4];
	protocol->data_structure.crc2.length = eeprom_data[5];
}

void eeprom_read_protocol_name(uint8_t id, char * str)
{
	uint16_t addr = EEPROM_PROTOCOLS_ADDR + 2;
	uint8_t eeprom_data[8];
//	tpms_protocol protocol;

	if (id >= protocol_count)	//Protocols Count
	{
		str[0] = '\0';
		return;
	}

	addr = eeprom_get_protocol_id_address(id);

	at24_read(addr, eeprom_data, 1, 100);
	HAL_Delay(10);

	if (id != eeprom_data[0])
	{
		str[0] = '\0';
		return;
	}

	addr += 7;
	addr += TPMS_PROTOCOL_REGISTERS;

	at24_read(addr, (uint8_t *) str, TPMS_PROTOCOL_NAME_SIZE, 100);
	HAL_Delay(10);
}

//--------WRITE--------

void eeprom_write_preferences(uint8_t* buffer, uint8_t size)
{
	uint16_t addr = EEPROM_PREFERENCES_ADDR;

	if (size > PREFERENCES_BYTE_COUNT)
		size = PREFERENCES_BYTE_COUNT;

	at24_write(addr, buffer, size, 100);
	HAL_Delay(10);
}

void eeprom_write_tire_id(uint8_t tire, uint32_t id, uint8_t check)
{
	uint8_t eeprom_data[4];
	uint16_t addr;

	uint8_t tire_i = tire & 0x0F;
	uint8_t season = tire & 0xF0;

	if (tire_i < TPMS_TIRES && (season == 0x00 || season == 0x10))
	{
		addr = EEPROM_TIRES_ADDR + tire_i * 5 + 1;
		if (season & 0x10)	addr += 25;

		eeprom_data[0] = (id >> 24) & 0xFF;
		eeprom_data[1] = (id >> 16) & 0xFF;
		eeprom_data[2] = (id >>  8) & 0xFF;
		eeprom_data[3] = (id >>  0) & 0xFF;

		at24_write(addr, eeprom_data, 4, 100);
		HAL_Delay(10);

		if (check)
			eeprom_check(EEPROM_CRC_WRITE, EEPROM_SECTION_ID);
	}
}

void eeprom_write_protocol(TpmsProtocol_t * protocol, uint8_t id, uint8_t check)
{
	uint16_t addr = EEPROM_PROTOCOLS_ADDR + 1;	//Count
	uint8_t eeprom_data[8];
	uint8_t real_id = id;

	if (id >= protocol_count)
	{
		if (protocol_count == 0xFF)
			return;

		protocol_count++;
		eeprom_data[0] = protocol_count;
		at24_write(addr, eeprom_data, 1, 100);
		HAL_Delay(10);

		real_id = protocol_count - 1;
	}

	addr += 1 + (7 + TPMS_PROTOCOL_REGISTERS + TPMS_PROTOCOL_NAME_SIZE) * real_id;

	eeprom_data[0] = real_id;
	eeprom_data[1] = protocol->protocol;
	eeprom_data[2] = protocol->packet_length;
	eeprom_data[3] = (protocol->sync_freq_high >> 8) & 0xFF;
	eeprom_data[4] = (protocol->sync_freq_high >> 0) & 0xFF;
	eeprom_data[5] = (protocol->sync_freq_low >> 8) & 0xFF;
	eeprom_data[6] = (protocol->sync_freq_low >> 0) & 0xFF;

	at24_write(addr, eeprom_data, 7, 100);
	HAL_Delay(10);

	addr += 7;

	at24_write(addr, protocol->cc1101_registers, TPMS_PROTOCOL_REGISTERS, 100);
	HAL_Delay(10);

	addr += TPMS_PROTOCOL_REGISTERS;

	at24_write(addr, (uint8_t *) protocol->name, TPMS_PROTOCOL_NAME_SIZE, 100);
	HAL_Delay(10);

	addr += TPMS_PROTOCOL_NAME_SIZE;

	if (check)
		eeprom_check(EEPROM_CRC_WRITE, EEPROM_SECTION_PROTOCOL);
}

uint8_t eeprom_get_protocol_count(void)
{
	return protocol_count;
}

void eeprom_restore_defaults(void)
{
	uint8_t eeprom_data[8];
	uint16_t addr = EEPROM_START;
	uint8_t i;

//	at24_eraseChip();
	preferences_set_default();

	eeprom_data[0] = EEPROM_HEADER_0;
	eeprom_data[1] = EEPROM_HEADER_1;
	eeprom_data[2] = EEPROM_HEADER_2;
	eeprom_data[3] = EEPROM_HEADER_3;
	eeprom_data[4] = EEPROM_SECTION_PREFERENCES;
	at24_write(addr, eeprom_data, 5, 100);
	preferences_save();

	addr = EEPROM_TIRES_ADDR - 1;
	eeprom_data[0] = EEPROM_SECTION_ID;
	at24_write(addr, eeprom_data, 1, 100);

	addr++;

	for (i = 0; i < TPMS_TIRES; i++)
	{
		eeprom_data[0] = i;
		eeprom_data[1] = 0;
		eeprom_data[2] = 0;
		eeprom_data[3] = 0;
		eeprom_data[4] = 0;

		at24_write(addr, eeprom_data, 5, 100);

		addr += TPMS_TIRES;
	}

	for (i = 0; i < TPMS_TIRES; i++)
	{
		eeprom_data[0] = i | PREFERENCES_UNITS_SEASON;
		eeprom_data[1] = 0;
		eeprom_data[2] = 0;
		eeprom_data[3] = 0;
		eeprom_data[4] = 0;

		at24_write(addr, eeprom_data, 5, 100);

		addr += TPMS_TIRES;
	}
/*
	addr = EEPROM_PROTOCOLS_ADDR - 2;
	eeprom_data[0] = EEPROM_SECTION_CRC;
	eeprom_data[1] = 0x00;
	eeprom_data[2] = EEPROM_SECTION_PROTOCOL;
	at24_write(addr, eeprom_data, 5, 100);

	protocol_count = 0;

	eeprom_write_protocol(&Schrader_52933_C1100, 0, 0);
*/
	eeprom_check(EEPROM_CRC_WRITE, EEPROM_SECTION_ID);
	eeprom_check(EEPROM_CRC_WRITE, EEPROM_SECTION_PROTOCOL);
}
