#include "decode\manchester.h"

#include "data\ringbuffer.h"

#define MANCH_BUFFER_SIZE	9

static uint16_t expected_rate_high;
static uint16_t expected_rate_low;
static uint8_t expected_packet_length;
static uint8_t edges_count;  //count edges on the preamble stage
static uint8_t first_edge;  //keep track of the 2T timing

static uint8_t received_byte;
static uint8_t bits_pos;

static uint8_t decode_status;

static struct packet_struct packet;

#define rate_0_75(rate)		(rate   - (rate >> 2))	//0.75
#define rate_1_25(rate)		(rate   + (rate >> 2))	//1.25
#define rate_1_50(rate)		(rate   + (rate >> 1))	//1.5
#define rate_1_75(rate)		(rate*2 - (rate >> 2))	//1.75
#define rate_2_00(rate)		(rate*2)							//2.0
#define rate_2_25(rate)		(rate*2   + (rate >> 2))	//2.25
#define rate_2_50(rate)		(rate*2   + (rate >> 1))	//2.5

void manchester_init(uint16_t rate_high, uint16_t rate_low, uint8_t packet_length)
{
	expected_rate_high = rate_high;
	expected_rate_low  = rate_low;
	decode_status = RESYNC;
	expected_packet_length = packet_length;
}

void manchester_decode(uint8_t edge, uint16_t period)
{
	edges_count++;

	if ((edge == 0 && (period < rate_0_75(expected_rate_low) || period > rate_2_25(expected_rate_low))) ||
		(edge == 1 && (period < rate_0_75(expected_rate_high) || period > rate_2_25(expected_rate_high))))
	{
		decode_status = RESYNC;
	}

	switch (decode_status)
	{
		case RESYNC:
			edges_count = 0;
			first_edge = 0;

			received_byte = 0x0;  //clear bits buffer
			bits_pos = 0;

			packet.status = PKT_FREE;
			packet.length = 0;

			decode_status = PREAMBLE;
//			HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, 1);
			break;
		case PREAMBLE:
			if (edges_count > 3)
			{
				if (edges_count < 12)	//6 bit sync
				{
					if ((edge == 0 && period > rate_1_25(expected_rate_low)) ||
						(edge == 1 && period > rate_1_25(expected_rate_high)))
					{
						decode_status = RESYNC;
						break;
					}
				}
				else
				{
					if ((edge == 0 && period > rate_1_75(expected_rate_low) && period < rate_2_25(expected_rate_low)) ||
						(edge == 1 && period > rate_1_75(expected_rate_high) && period < rate_2_25(expected_rate_high)))
					{
						decode_status = SYNC;
						edges_count = 0;
//						HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, 0);
					}
				}
			}
			break;
		case SYNC:
			//decode
			if ((edge == 0 && period > rate_1_50(expected_rate_low)) ||
				(edge == 1 && period > rate_1_50(expected_rate_high)))
			{
				received_byte = received_byte | edge << (7 - bits_pos);
				bits_pos++;
			}
			else
			{        //T
				if (first_edge < 1)  //first t
				{
					first_edge = 1;
				}
				else  //second t
				{
					received_byte = received_byte | edge << (7 - bits_pos);
					bits_pos++;
					first_edge = 0;
				}
			}

			if (bits_pos > 7)
			{
				packet.data[packet.length] = received_byte;

				if (packet.length < MAX_PACKET_DATA_SIZE)
					packet.length++;

				if (packet.length == expected_packet_length)
				{
					buffer_write(packet, BUFFER_RADIO);
					packet.length = 0;
				}

				received_byte = 0x0;  //clear
				bits_pos = 0;
			}
			break;
		default:
			break;
	}
}
