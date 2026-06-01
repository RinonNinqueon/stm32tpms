#ifndef MENU_ITEM_PRES_H
#define MENU_ITEM_PRES_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>

#include "menu\menu.h"

extern const MenuItem_t menu_item_pres;

uint8_t menu_item_pres_get_max(void);
uint8_t menu_item_pres_get_value(void);
void menu_item_pres_set_value(uint8_t value);
void menu_item_pres_get_string(uint8_t selected, uint8_t value, char * str);
void menu_item_pres_get_name(char * str);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* MENU_ITEM_LANG_H */
