#ifndef MENU_ROOT_H
#define MENU_ROOT_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>

extern const Menu_t menu_root;
extern const MenuItem_t menu_item_protocol_id;
extern const MenuItem_t menu_item_id;
extern const MenuItem_t menu_item_tire_set;
extern const MenuItem_t menu_item_usb;
extern const MenuItem_t menu_item_timeout;
extern const MenuItem_t menu_item_alarm_l;
extern const MenuItem_t menu_item_alarm_h;
extern const MenuItem_t menu_item_temp;
extern const MenuItem_t menu_item_pres;
extern const MenuItem_t menu_item_lang;
extern const MenuItem_t menu_item_contrast;
extern const MenuItem_t menu_item_default;
extern const MenuItem_t menu_item_restart;

void menu_root_button_up(uint8_t * menu_item, uint32_t * value);
void menu_root_button_down(uint8_t * menu_item, uint32_t * value);
void menu_root_button_menu(uint8_t * menu_item, uint32_t * value);
void menu_root_button_exit(uint8_t * menu_item, uint32_t * value);
void menu_root_display(uint8_t menu_item, uint32_t value);
void menu_root_get_status_name(char * str);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* MENU_ROOT_H */
