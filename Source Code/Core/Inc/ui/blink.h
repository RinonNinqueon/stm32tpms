#ifndef BLINK_H
#define BLINK_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>

#define BLINK_SIZE	5
#define BLINK_PAUSE 0x80

enum {
	BLINK_ALARM	 = 0,
	BLINK_MENU	 = 1,
	BLINK_TIRE	 = 2,
	BLINK_SIGNAL = 3,
	BLINK_TIMEOUT= 4
};

void blink_set(uint8_t reason);
uint8_t blink_get(uint8_t reason);
void blink_clear(uint8_t reason);
void blink_clear_all(void);
void blink_routine(void);
uint8_t blink(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* BLINK_H */
