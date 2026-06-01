#ifndef STATUS_H
#define STATUS_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>

uint8_t status_get_uart_connected(void);
void status_set_uart_connect(void);
void status_set_uart_disconnect(void);

uint8_t status_get_display_update(void);
void status_set_display_update(void);
void status_clr_display_update(void);

uint8_t status_is_eeprom_exists(void);
void status_set_eeprom_exists(void);
void status_set_eeprom_not_found(void);

uint8_t status_get_eeprom_data_ok(void);
void status_set_eeprom_data_ok(void);
void status_set_eeprom_data_error(void);

uint8_t status_eeprom_is_ok(void);

void status_blink(void);
uint8_t status_get_blink(void);
void status_blink_enable(void);
void status_blink_disable(void);
uint8_t status_is_blink_enabled(void);

void status_set_radio_ok(void);
void status_set_radio_not_found(void);
uint8_t status_is_radio_ok(void);

void status_start_learn(void);
void status_end_learn(void);
uint8_t status_is_learning(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* STATUS_H */
