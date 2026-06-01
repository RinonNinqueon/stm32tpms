#ifndef UART_CMD_H
#define UART_CMD_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>
#include "data\ringbuffer.h"

uint8_t uart_calculate_crc(struct packet_struct packet);
struct packet_struct uart_send_id(uint8_t tpms);
struct packet_struct uart_send_tire_status(uint8_t tpms, uint8_t protocol);
struct packet_struct uart_send_ping(void);
struct packet_struct uart_send_tire_exchange(uint8_t data1, uint8_t data2);
struct packet_struct uart_send_protocol(uint8_t protocol, uint8_t pswin);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* UART_CMD_H */
