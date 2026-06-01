#include "uart\uart_cmd.h"
#include "uart\uart_protocol.h"

#include "data\tpms_data.h"


uint8_t uart_calculate_crc(packet_t packet)
{
	uint8_t i;
	uint8_t crc = HEADER_1;

	crc = crc ^ HEADER_2;
	crc = crc ^ packet.length;

	for (i = 3; i < packet.length-1; i++)
		crc = crc ^ packet.data[i-3];

	return crc;
}

packet_t uart_send_id(uint8_t tpms)
{
	uint32_t id = tpms_get_id(tpms);
	uint8_t tire_c = tpms + 1;

	packet_t packet;

	packet.length = 9;
	packet.data[0] = tire_c;
	packet.data[1] = (id >> 24) & 0xFF;
	packet.data[2] = (id >> 16) & 0xFF;
	packet.data[3] = (id >>  8) & 0xFF;
	packet.data[4] = (id >>  0) & 0xFF;

	return packet;
}

packet_t uart_send_tire_status(uint8_t tpms, uint8_t protocol)
{
	uint8_t pres = tpms_get_pressure(tpms);
	uint8_t temp = tpms_get_temperature(tpms);
//	uint8_t flag = tpms_get_flags(tpms);

	uint8_t tire_c = tpms2tire(tpms);

	packet_t packet;
	packet.length = 0;

	if (protocol == RX_CMD_NEW)
	{
		packet.length = 8;
		packet.data[0] = tire_c;
		packet.data[1] = pres;
		packet.data[2] = temp;
		packet.data[3] = 0x00;//flag;
	}
	else if (protocol == RX_CMD_OLD)
	{
		packet.length = 10;
		packet.data[0] = tire_c;
		packet.data[1] = pres;
		packet.data[2] = temp;
		packet.data[3] = 0x00;//flag;
		packet.data[4] = 0x1F;
	}

	return packet;
}

packet_t uart_send_ping(void)
{
	packet_t packet;

	packet.length = 6;
	packet.data[0] = TX_CMD_ACK1;
	packet.data[1] = CMD_DATA_ACK1;

	return packet;
}

packet_t uart_send_tire_exchange(uint8_t data1, uint8_t data2)
{
	packet_t packet;

	packet.length = 7;
	packet.data[0] = TX_CMD_CHANGE;
	packet.data[1] = data1;
	packet.data[2] = data2;

	return packet;
}

packet_t uart_send_protocol(uint8_t protocol, uint8_t pswin)
{
	packet_t packet;

	packet.length = 6;

	if (protocol == RX_CMD_NEW)
	{
		packet.data[0] = TX_CMD_NEW;
		packet.data[1] = ((((((((pswin ^ 0x20) ^ 0x17) ^ 0x01) ^ 0x86) ^ 0x64) ^ 0x01) ^ 0x82) ^ 0x76);		//0x21
	}
	else if (protocol == RX_CMD_OLD)
	{
		packet.data[0] = TX_CMD_OLD;
		packet.data[1] = ((((((((pswin ^ 0x20) ^ 0x15) ^ 0x10) ^ 0x01) ^ 0x02) ^ 0x03) ^ 0x04) ^ 0x05);		//0x24
	}
	else
	{
		packet.data[0] = 0;
		packet.data[1] = 0;
	}

	return packet;
}
