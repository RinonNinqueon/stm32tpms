#ifndef MENU_ITEM_RESTART_H
#define MENU_ITEM_RESTART_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>

#include "menu\menu.h"

extern const MenuItem_t menu_item_restart;

uint8_t menu_item_restart_get_max(void);
void menu_item_restart_get_string(uint8_t selected, uint8_t value, char * str);
void menu_item_restart_get_name(char * str);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* MENU_ITEM_RESTART_H */
