#ifndef UART_H
#define UART_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>

void uart_init(void);
void uart_routine(void);
void uart_irq_tx_routine(void);
void uart_irq_rx_routine(void);
void uart_timer_irq(void);
uint8_t tire2tpms(uint8_t tire);
uint8_t tpms2tire(uint8_t tire);

#define TIRE_FL		0x00
#define TIRE_FR		0x01
#define TIRE_RL		0x10
#define TIRE_RR		0x11
#define TIRE_SP		0x05

// 55 AA LL CC DD ...
// 55 AA 06 01 P1 			Pair
// 55 AA 07 03 P1 P2 		Tire Change			FL 0 FR 1 RL 16 RR 17 S 5
// 55 AA 06 06 P1 			Pair Stop
// 55 AA 06 07 00 			Query IDs
// 55 AA 06 19 00 	 		Ping
// 55 AA 06 58 55 E0		Reset
// 55 AA 06 5A 00 	 		Old Protocol
// 55 AA 06 5B 00 	 		New Protocol

#define HEADER_1		0x55
#define HEADER_2		0xAA

#define RX_CMD_ACK		0x00
#define RX_CMD_PAIR		0x01
#define RX_CMD_CHANGE	0x03	//
#define RX_CMD_STOP		0x06
#define RX_CMD_ID		0x07	//
#define RX_CMD_PING		0x19	//
#define RX_CMD_RESET	0x58	//
#define RX_CMD_OLD		0x5A	//
#define RX_CMD_NEW		0x5B	//


#define TX_CMD_ACK1		0x00
#define TX_CMD_FL		0x01
#define TX_CMD_FR		0x02
#define TX_CMD_RL		0x03
#define TX_CMD_RR		0x04
#define TX_CMD_SP		0x05
#define TX_CMD_ACK2		0x16
#define TX_CMD_PAIR_OK	0x19
#define TX_CMD_CHANGE	0x30
#define TX_CMD_OLD		0x5A
#define TX_CMD_NEW		0xB5

#define CMD_DATA_RESET	0x55
#define CMD_DATA_ACK1	0x88

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* UART_H */
