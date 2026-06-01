#include "data\ringbuffer.h"

static packet_t rx_packets[MAX_PACKETS_RX];
static packet_t tx_packets[MAX_PACKETS_TX];
static packet_t radio_packets[MAX_PACKETS_RADIO];

static buffer_t buffer[BUFFERS_COUNT] = {
		{
				.packets = rx_packets,
				.length = MAX_PACKETS_RX,
				.read_pos = 0,
				.write_pos = 0
		},
		{
				.packets = tx_packets,
				.length = MAX_PACKETS_TX,
				.read_pos = 0,
				.write_pos = 0
		},
		{
				.packets = radio_packets,
				.length = MAX_PACKETS_RADIO,
				.read_pos = 0,
				.write_pos = 0
		},
};

void buffer_reset(void)
{
	uint8_t id;
	uint8_t i;

	for (id = 0; id < BUFFERS_COUNT; id++)
	{
		for (i = 0; i < buffer[id].length; i++)
		{
			buffer[id].packets[i].length = 0;
			buffer[id].packets[i].status = PKT_FREE;
		}
	}
}

void buffer_write(packet_t packet, uint8_t id)
{
	if (id >= BUFFERS_COUNT)
		return;
	uint8_t write_pos = buffer[id].write_pos;

	if (buffer[id].packets[write_pos].status != PKT_FREE)
		return;

	buffer[id].packets[write_pos] = packet;
	buffer[id].packets[write_pos].status = PKT_END;

	write_pos++;

	if (write_pos == buffer[id].length)
		write_pos = 0;
	buffer[id].write_pos = write_pos;
}

packet_t buffer_read(uint8_t id)
{
	uint8_t read_pos;
	if (id >= BUFFERS_COUNT)
		read_pos = 0;
	else
		read_pos = buffer[id].read_pos;
	return buffer[id].packets[read_pos];
}

uint8_t buffer_data_avaliable(uint8_t id)
{
	uint8_t read_pos;
	if (id >= BUFFERS_COUNT)
		return 0;

	read_pos = buffer[id].read_pos;
	return (buffer[id].packets[read_pos].status == PKT_END) ? 1: 0;
}

void buffer_free_packet(uint8_t id, uint8_t increase)
{
	uint8_t read_pos;

	if (id >= BUFFERS_COUNT)
		return;

	read_pos = buffer[id].read_pos;
	buffer[id].packets[read_pos].status = PKT_FREE;

	if (increase)
	{
		read_pos++;

		if (read_pos == buffer[id].length)
			read_pos = 0;
		buffer[id].read_pos = read_pos;
	}
}
