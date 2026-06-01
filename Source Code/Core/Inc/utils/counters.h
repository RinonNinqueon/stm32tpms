#ifndef COUNTERS_H
#define COUNTERS_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>

typedef uint32_t millis_t;

#define COUNTERS_COUNT				7

#define COUNTER_DISPLAY_BLINK		0
#define COUNTER_DISPLAY_SCROLL		1
#define COUNTER_UART_RX_TIMEOUT		2
#define COUNTER_UART_TX				3
#define COUNTER_UART_TPMS			4
#define COUNTER_UART_DISCONNECT		5
#define COUNTER_GRAPH_ADD			6

#define DISPLAY_BLINK_COUNTER_MAX	500
#define DISPLAY_SCROLL_COUNTER_MAX	250

#define UART_TIMEOUT_MAX			0xFF
#define UART_TIMEOUT				10
#define UART_TIMER_TX				15
#define UART_TIMER_TPMS				1000
#define UART_TIMER_DISCONNECT		3000
#define GRAPH_TIMER_MINUTE			60000

millis_t millis(void);
void counter_reset(uint8_t counter);
uint8_t counter_BGE(uint8_t counter, uint32_t compare);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* COUNTERS_H */
