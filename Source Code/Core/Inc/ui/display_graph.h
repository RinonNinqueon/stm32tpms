#ifndef DISPLAY_GRAPH_H
#define DISPLAY_GRAPH_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>

#define DISPLAY_GRAPH_MAX_Y	0x80
#define DISPLAY_GRAPH_DX	(SH1122_WIDTH / GRAPH_SIZE)				//x * 256 / 32
#define DISPLAY_PRES_DELTA	2
#define DISPLAY_TEMP_DELTA	2

#define DISPLAY_ALIGN_UP	0
#define DISPLAY_ALIGN_DOWN	1

#define DISPLAY_GRID_P		29
#define DISPLAY_GRID_T		10

#define DISPLAY_GRAPH_NO_POSITION	0xFF

void display_draw_graph_pres(uint8_t tire);
void display_draw_graph_temp(uint8_t tire);
void graph_routine(void);
void graph_set_start(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* DISPLAY_GRAPH_H */
