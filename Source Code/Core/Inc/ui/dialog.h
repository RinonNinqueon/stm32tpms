#ifndef DIALOG_H
#define DIALOG_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>

void display_draw_dialog(uint8_t selected,
						 char * text, uint8_t text_length,
						 char * label1, uint8_t label1_length,
						 char * label2, uint8_t label2_length);
void display_draw_alert(char * text, uint8_t text_length);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* DIALOG_H */
