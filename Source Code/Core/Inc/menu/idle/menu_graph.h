#ifndef MENU_GRAPH_H
#define MENU_GRAPH_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>

extern const Menu_t menu_graph;

void menu_graph_button_up(uint8_t * menu_item, uint32_t * value);
void menu_graph_button_down(uint8_t * menu_item, uint32_t * value);
void menu_graph_button_menu(uint8_t * menu_item, uint32_t * value);
void menu_graph_button_exit(uint8_t * menu_item, uint32_t * value);
void menu_graph_display(uint8_t menu_item, uint32_t value);
void menu_graph_get_status_name(char * str);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* MENU_GRAPH_H */
