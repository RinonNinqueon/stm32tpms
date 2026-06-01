#ifndef MENU_ID_LIST_H
#define MENU_ID_LIST_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>

extern const Menu_t menu_id_list;

void menu_id_list_button_up(uint8_t * menu_item, uint32_t * value);
void menu_id_list_button_down(uint8_t * menu_item, uint32_t * value);
void menu_id_list_button_menu(uint8_t * menu_item, uint32_t * value);
void menu_id_list_button_exit(uint8_t * menu_item, uint32_t * value);
void menu_id_list_display(uint8_t menu_item, uint32_t value);
void menu_id_list_get_status_name(char * str);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* MENU_ID_LIST_H */
