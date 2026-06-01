#include "decode\tpms_decode.h"

#include "decode\manchester.h"
#include "hw\eeprom.h"
#include "hw\radio.h"
#include "protocols\tpms_protocols.h"

#include "data\data_types.h"
#include "data\ringbuffer.h"
#include "data\table.h"
#include "data\tpms_data.h"
#include "ui\display_graph.h"		//TODO: Вынести отсюда UI
#include "utils\calc.h"
#include "utils\preferences.h"
#include "utils\status.h"
#include "utils\utils.h"

#include <stdlib.h>
#include <string.h>


static uint8_t			edge_state_prev = 0;
static TpmsProtocol_t	selected_protocol;
static uint8_t 			tpms_protocol_registers[TPMS_PROTOCOL_REGISTERS] = {0};
static uint8_t			init_error = 0;
/*
const Protocol_t * protocols[] = {
		&protocol_schrader_52933_C1100,
		&protocol_noname_china
};*/

static uint8_t tpms_analyse(packet_t packet);
static void tpms_table_init(void);
static void tpms_add_table(uint32_t id, uint8_t pres, uint8_t temp, uint8_t flags, uint8_t bat, uint8_t crc1, uint8_t crc2, uint8_t * data_na);

void tpms_decoder_init(void)
{
	uint8_t i;
//----Free memory----

	if (selected_protocol.data_structure.fields != NULL)
	{
		for (i = 0; i < selected_protocol.data_structure.length; i++)
		{
			if (selected_protocol.data_structure.fields[i].exp != NULL)
			{
				free(selected_protocol.data_structure.fields[i].exp);
				selected_protocol.data_structure.fields[i].exp = NULL;
			}
		}
		free(selected_protocol.data_structure.fields);
		selected_protocol.data_structure.fields = NULL;
	}
//----Get Memory----
//	if (selected_protocol.cc1101_registers == NULL)
//		free(selected_protocol.cc1101_registers);
//		selected_protocol.cc1101_registers = (uint8_t *)malloc(TPMS_PROTOCOL_REGISTERS * sizeof(uint8_t));
	selected_protocol.cc1101_registers = tpms_protocol_registers;	//get memory for array
//----Load----
	if (status_eeprom_is_ok())
	{
		uint8_t selected_id = preferences_get_value(PREFERENCES_PROTOCOL_ID);
		eeprom_read_protocol(selected_id, &selected_protocol);
	}
	else
	{
		selected_protocol = Schrader_52933_C1100;					//default protocol
	}

	manchester_init(selected_protocol.sync_freq_high,
					selected_protocol.sync_freq_low,
					selected_protocol.packet_length);

	init_error = radio_init(selected_protocol);
	if (init_error == 0)
		status_set_radio_ok();
	else
		status_set_radio_not_found();
}

void tpms_protocol_init_table(void)
{
	uint8_t selected_id = preferences_get_value(PREFERENCES_PROTOCOL_ID);

	if (selected_id >= eeprom_get_protocol_count())
		return;

	tpms_table_init();
}

void tpms_decoder_routine(uint8_t state, uint16_t period)
{
	if (state != edge_state_prev)
	{
		switch (selected_protocol.protocol)
		{
			case TPMS_PROTOCOL_MANCHESTER:
			case TPMS_PROTOCOL_PCM:
			default:
				manchester_decode(state, period);
				break;
		}
		edge_state_prev = state;
	}
}

void tpms_analyse_routine()
{
	static struct packet_struct packet;
	uint8_t selected_id;
	uint8_t tire;

	if (buffer_data_avaliable(BUFFER_RADIO))
	{
		packet = buffer_read(BUFFER_RADIO);

		if (packet.length == selected_protocol.packet_length)
		{
			selected_id = preferences_get_value(PREFERENCES_PROTOCOL_ID);

			if (selected_id >= eeprom_get_protocol_count())
				return;

			tire = tpms_analyse(packet);
			if (tire != TPMS_TIRE_NOT_FOUND)
			{
				uint8_t flags = tpms_get_flags(tire);
				flags &= ~TPMS_FLAG_NOSIGNAL;

				if (!(flags & (TPMS_FLAG_BLINK | TPMS_FLAG_LOCK)))
					flags |= TPMS_FLAG_BLINK;

				tpms_set_flags(tire, flags);
				tpms_timeout_clear(tire);

				graph_set_start();
			}
		}
		buffer_free_packet(BUFFER_RADIO, BUFFER_INCREASE);
	}
}

void tpms_protocol_get_name(char * str)
{
	strcpy(str, selected_protocol.name);
}

static uint8_t tpms_analyse(packet_t packet)
{
	uint8_t i;
	uint8_t packet_id = 0;
	uint8_t mask = 0x80;
//	Packet data

	uint32_t id = 0;
	uint8_t pres = 0;
	uint8_t temp = 0;
	uint8_t bat =TPMS_OPT_NO_BATTERY;
	uint8_t flags = 0xF0;
	uint32_t crc1 = 0;
	uint32_t crc2 = 0;//	Unused data

	uint8_t data_na[8];
	uint8_t id_na = 0;//	CRC

	uint8_t crc_type, crc_start, crc_length;

	for (i = 0; i < selected_protocol.data_structure.length; i++)
	{
		uint8_t counter = 0;
		Field_t field = selected_protocol.data_structure.fields[i];
		uint8_t dest = field.field >> 4;
		uint8_t bit_length = field.length;

		Variable_t data;
		data.type = field.field & 0x0F;
		data.data.u32 = 0;

		for (counter = 0; counter < bit_length; counter++)
		{
//			uint8_t pos = field.length - counter - bit_id - 1;
			uint8_t pos = (bit_length - counter - 1) & 0xF8; //(x >> 3) << 3 = x & 0x18;
//			data.data.u32 |= (packet.data[packet_id] & (1 << bit_id)) << pos;
			data.data.u32 |= (packet.data[packet_id] & mask) << pos;

			if (mask > 0x01)
				mask = mask >> 1;
			else
			{
				packet_id++;
				mask = 0x80;
			}
		}

		if (dest == FIELD_NA)
		{
			data_na[id_na] = data.data.u8;
			if (id_na < 8)
				id_na++;
			continue;
		}

		if (field.exp_length > 0)
			data = calculate(field.exp, field.exp_length, data.data.bytes);

		if (dest == FIELD_ID)
			id = data.data.u32;
		else if (dest == FIELD_PRES)
			pres = (uint8_t) data.data.u8;
		else if (dest == FIELD_TEMP)
			temp = (uint8_t) data.data.u8;
		else if (dest == FIELD_FLAGS)
			flags = (uint8_t) data.data.u8;
		else if (dest == FIELD_BAT)
			bat = (uint8_t) data.data.u8;
		else if (dest == FIELD_CRC1)
			crc1 = data.data.u32;
		else if (dest == FIELD_CRC2)
			crc2 = data.data.u32;
	}

	crc_start = selected_protocol.data_structure.crc1.start;
	crc_length = selected_protocol.data_structure.crc1.length;
	crc_type = selected_protocol.data_structure.crc1.type;
	if (crc_type == CRC_SUM8)
	{
		uint8_t crc = crc_sum8(packet.data + crc_start, crc_length);
		if (crc != crc1)
			return TPMS_TIRE_NOT_FOUND;
	}
	else if (crc_type == CRC_XOR8)
	{
		uint8_t crc = crc_xor8(packet.data + crc_start, crc_length);
		if (crc != crc1)
			return TPMS_TIRE_NOT_FOUND;
	}

	crc_start = selected_protocol.data_structure.crc2.start;
	crc_length = selected_protocol.data_structure.crc2.length;
	crc_type = selected_protocol.data_structure.crc2.type;
	if (crc_type == CRC_SUM8)
	{
		uint8_t crc = crc_sum8(packet.data + crc_start, crc_length);
		if (crc != crc2)
			return TPMS_TIRE_NOT_FOUND;
	}
	else if (crc_type == CRC_XOR8)
	{
		uint8_t crc = crc_xor8(packet.data + crc_start, crc_length);
		if (crc != crc2)
			return TPMS_TIRE_NOT_FOUND;
	}

	if (id > 0)
	{
		uint8_t tire = tpms_get_tire_by_id(id);

		if (status_is_learning())
			tpms_add_table(id, pres, temp, flags, bat, crc1, crc2, data_na);

		if (tire < TPMS_TIRES)
		{
			tpms_set_battery(tire, bat);

			if (flags != 0xF0)
				tpms_set_flags(tire, flags);

			if (tpms_set_pressure(tire, pres) ||
				tpms_set_temperature(tire, temp))
				status_set_display_update();

			return tire;
		}
	}

	return TPMS_TIRE_NOT_FOUND;
}

static void tpms_table_init(void)
{
	uint8_t i;
	table_reset();

	for (i = 0; i < selected_protocol.data_structure.length; i++)
	{
		Field_t field = selected_protocol.data_structure.fields[i];
		uint8_t dest = field.field >> 4;
		uint8_t type = field.field & 0x0F;
		char str[8] = {0};

		if (dest == FIELD_NA)
		{
			uint2str(i, str);
			table_add_col(str, TYPE_BYTE);
		}
		else if (dest == FIELD_ID)
			table_add_col("ID", type);
		else if (dest == FIELD_PRES)
			table_add_col("Pres", TYPE_FLOAT);
		else if (dest == FIELD_TEMP)
			table_add_col("Temp", TYPE_INT8);
		else if (dest == FIELD_FLAGS)
			table_add_col("Flag", TYPE_BYTE);
		else if (dest == FIELD_BAT)
			table_add_col("Bat", TYPE_UINT8);
		else if (dest == FIELD_CRC1)
			table_add_col("CRC", type);
		else if (dest == FIELD_CRC2)
			table_add_col("CRC", type);
	}
}

static void tpms_add_table(uint32_t id, uint8_t pres, uint8_t temp, uint8_t flags, uint8_t bat, uint8_t crc1, uint8_t crc2, uint8_t * data_na)
{
	uint8_t units = preferences_get_value(PREFERENCES_UNITS);
	uint8_t row = table_get_row_by_col_uint32(0, id);
	float pres_table;
	int8_t temp_table = temp;
	uint8_t id_na = 0;
	uint8_t i;

	if (row == ID_LIST_NOT_FOUND)		//not found
		row = table_add_new_row() - 1;
	if (row == ID_LIST_NOT_FOUND)		//table is full
		return;

	if ((units & PREFERENCES_UNITS_PRES) == PREFERENCES_PRES_PSI)
		pres_table = pressure_psi(pres);
	else if ((units & PREFERENCES_UNITS_PRES) == PREFERENCES_PRES_BAR)
		pres_table = pressure_bar(pres);

	if ((units & PREFERENCES_UNITS_TEMP) == PREFERENCES_TEMP_C)
		temp_table = temp - 50;

	for (i = 0; i < selected_protocol.data_structure.length; i++)
	{
		Field_t field = selected_protocol.data_structure.fields[i];
		uint8_t dest = field.field >> 4;
		uint8_t type = field.field & 0x0F;

		if (dest == FIELD_NA)
		{
			table_add_row_byte(row, i, data_na[id_na]);
			if (id_na < 8)
				id_na++;
		}
		else if (dest == FIELD_ID)
			table_add_row_uint32(row, i, id);
		else if (dest == FIELD_PRES)
			table_add_row_float(row, i, pres_table);
		else if (dest == FIELD_TEMP)
			table_add_row_int8(row, i, temp_table);
		else if (dest == FIELD_FLAGS)
			table_add_row_byte(row, i, flags);
		else if (dest == FIELD_BAT)
			table_add_row_uint8(row, i, bat);
		else if (dest == FIELD_CRC1)
		{
			if (type == TYPE_UINT8)
				table_add_row_uint8(row, i, crc1 & 0xFF);
			else if (type == TYPE_UINT16)
				table_add_row_uint16(row, i, crc1 & 0xFFFF);
			else
				table_add_row_uint32(row, i, crc1);
		}
		else if (dest == FIELD_CRC2)
		{
			if (type == TYPE_UINT8)
				table_add_row_uint8(row, i, crc2 & 0xFF);
			else if (type == TYPE_UINT16)
				table_add_row_uint16(row, i, crc2 & 0xFFFF);
			else
				table_add_row_uint32(row, i, crc2);
		}
	}
}
