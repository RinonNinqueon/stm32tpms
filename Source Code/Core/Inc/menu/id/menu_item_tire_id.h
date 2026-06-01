#ifndef MENU_ITEM_TIRE_ID_H
#define MENU_ITEM_TIRE_ID_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>

uint8_t menu_item_tire_id_get_max(void);
uint32_t menu_item_tire_id_get_value(uint8_t tire);
void menu_item_tire_id_set_value(uint8_t tire, uint32_t value);
void menu_item_tire_id_get_string(uint8_t tire, uint8_t selected, uint32_t value, char * str);
void menu_item_tire_id_get_name(uint8_t tire, char * str);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* MENU_ITEM_TIRE_ID_H */
