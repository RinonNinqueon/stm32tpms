#ifndef MENU_ID_H
#define MENU_ID_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>

extern const Menu_t menu_id;

void menu_id_button_up(uint8_t * menu_item, uint32_t * value);
void menu_id_button_down(uint8_t * menu_item, uint32_t * value);
void menu_id_button_menu(uint8_t * menu_item, uint32_t * value);
void menu_id_button_exit(uint8_t * menu_item, uint32_t * value);
void menu_id_display(uint8_t menu_item, uint32_t value);
void menu_id_get_status_name(char * str);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* MENU_ID_H */
