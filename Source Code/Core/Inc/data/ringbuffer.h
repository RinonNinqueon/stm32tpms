#ifndef RINGBUFFER_H
#define RINGBUFFER_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>

#define BUFFERS_COUNT			3
#define MAX_PACKET_DATA_SIZE	12	//only Data without Length, Command and CRC
#define MAX_PACKETS_RX			8	//
#define MAX_PACKETS_TX			32	//25 for ID request
#define MAX_PACKETS_RADIO		8	//

#define PKT_FREE	0x00
#define PKT_END		0x01
#define PKT_HEADER	0x02
#define PKT_START	0x03
#define PKT_USED	0x04
#define PKT_ERROR	0x05

#define PKT_TIMEOUT	0x08

typedef struct packet_struct {
	uint8_t status;
	uint8_t length;
	uint8_t data[MAX_PACKET_DATA_SIZE];
	uint8_t crc;
} packet_t;

typedef struct buffer_struct {
	packet_t * packets;
	uint8_t length;
	uint8_t read_pos;
	uint8_t write_pos;
} buffer_t;

enum buffers_e {
  BUFFER_RX = 0,
  BUFFER_TX = 1,
  BUFFER_RADIO = 2
};

enum {
	BUFFER_DONT_CHANGE = 0,
	BUFFER_INCREASE = 1
};

void buffer_reset(void);
void buffer_write(packet_t packet, uint8_t buffer_name);
packet_t buffer_read(uint8_t buffer_name);
uint8_t buffer_data_avaliable(uint8_t buffer_name);
void buffer_free_packet(uint8_t buffer_name, uint8_t increase);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* RINGBUFFER_H */
