#ifndef DISPLAY_MENU_H
#define DISPLAY_MENU_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>

void display_draw_menu(uint8_t mode, uint8_t selected, uint8_t value);
void display_draw_list(uint8_t menu_item);
uint8_t display_scroll_value(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* DISPLAY_MENU_H */
