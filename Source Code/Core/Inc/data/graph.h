#ifndef GRAPH_H
#define GRAPH_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>

#define GRAPH_SIZE		32
#define GRAPH_ARRAYS	4

#define GRAPH_FLAG_P_MIN	0x01
#define GRAPH_FLAG_P_MAX	0x02
#define GRAPH_FLAG_T_MIN	0x04
#define GRAPH_FLAG_T_MAX	0x08

#define GRAPH_WRONG_VALUE	0xFF

typedef struct graph_struct {
	uint8_t pressure;		// psi
	uint8_t temperature;	// temp + 50
} graph_t;

void graph_reset(void);
uint8_t graph_get_index(uint8_t id, uint8_t point);
void graph_add_point(uint8_t id, uint8_t pres, uint8_t temp);
uint8_t graph_get_point_pres(uint8_t id, uint8_t point);
uint8_t graph_get_point_temp(uint8_t id, uint8_t point);
uint8_t graph_get_length(uint8_t id);
uint8_t graph_get_max_pres(uint8_t id);
uint8_t graph_get_min_pres(uint8_t id);
uint8_t graph_get_max_temp(uint8_t id);
uint8_t graph_get_min_temp(uint8_t id);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* UTILS_H */
