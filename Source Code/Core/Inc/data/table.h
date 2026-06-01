#ifndef TABLE_H
#define TABLE_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>

#include "data\data_types.h"

#define MAX_ROW_COUNT	8
#define MAX_COL_COUNT	7

#define ID_LIST_NOT_FOUND	0xFF

void table_reset(void);

void table_add_col(char * name, uint8_t type);
uint8_t table_add_new_row(void);
void table_add_row(uint8_t row, uint8_t col, Variable_t value);
void table_add_row_uint32(uint8_t row, uint8_t col, uint32_t value);
void table_add_row_uint16(uint8_t row, uint8_t col, uint16_t value);
void table_add_row_uint8(uint8_t row, uint8_t col, uint8_t value);
void table_add_row_int8(uint8_t row, uint8_t col, int8_t value);
void table_add_row_float(uint8_t row, uint8_t col, float value);
void table_add_row_byte(uint8_t row, uint8_t col, uint8_t value);

uint8_t table_get_row_by_col_uint32(uint8_t col, uint32_t value);

void table_get_col_name(uint8_t col, char * str);
uint8_t table_get_col_type(uint8_t col);
uint32_t table_get_cell_uint32(uint8_t row, uint8_t col);
uint16_t table_get_cell_uint16(uint8_t row, uint8_t col);
uint8_t table_get_cell_uint8(uint8_t row, uint8_t col);
int8_t table_get_cell_int8(uint8_t row, uint8_t col);
float table_get_cell_float(uint8_t row, uint8_t col);
uint8_t table_get_cell_byte(uint8_t row, uint8_t col);

uint8_t table_get_cell_str(uint8_t row, uint8_t col, char * str);

uint8_t table_get_cols(void);
uint8_t table_get_rows(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* TABLE_H */
