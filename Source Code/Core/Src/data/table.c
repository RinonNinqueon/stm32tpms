#include "data\table.h"

#include "data\data_types.h"
#include "utils\utils.h"

#include <string.h>

typedef struct {
	UniversalData_t values[MAX_COL_COUNT];
} list_row;

typedef struct {
	uint8_t type;
	char name[4];
} list_col;

static list_row list_rows[MAX_ROW_COUNT];
static list_col list_cols[MAX_COL_COUNT];
static uint8_t list_row_count = 0;
static uint8_t list_col_count = 0;

//-----------------------------------------
/*	Usage
 *	for
 * 		table_add_col
 *	for
 *		table_add_new_row
 *		table_add_row_uint32/uint8/int8/float/byte
 */

void table_add_col(char * name, uint8_t type)
{
	if (list_col_count >= MAX_COL_COUNT)
		return;

	strcpy(list_cols[list_col_count].name, name);
	list_cols[list_col_count].type = type;
	list_col_count++;
}

uint8_t table_add_new_row(void)
{
	if (list_row_count >= MAX_ROW_COUNT)
		return ID_LIST_NOT_FOUND;

	list_row_count++;
	return list_row_count;
}

//-----------------------------------------

void table_add_row(uint8_t row, uint8_t col, Variable_t value)
{
	if (row >= list_row_count)
		return;
	if (col >= list_col_count)
		return;
	if (list_cols[col].type != value.type)
		return;

	list_rows[row].values[col] = value.data;
}

void table_add_row_uint32(uint8_t row, uint8_t col, uint32_t value)
{
	if (row >= list_row_count)
		return;
	if (col >= list_col_count)
		return;
	if (list_cols[col].type != TYPE_UINT32)
		return;

	list_rows[row].values[col].u32 = value;
}

void table_add_row_uint16(uint8_t row, uint8_t col, uint16_t value)
{
	if (row >= list_row_count)
		return;
	if (col >= list_col_count)
		return;
	if (list_cols[col].type != TYPE_UINT16)
		return;

	list_rows[row].values[col].u16 = value;
}

void table_add_row_uint8(uint8_t row, uint8_t col, uint8_t value)
{
	if (row >= list_row_count)
		return;
	if (col >= list_col_count)
		return;
	if (list_cols[col].type != TYPE_UINT8)
		return;

	list_rows[row].values[col].u8 = value;
}

void table_add_row_int8(uint8_t row, uint8_t col, int8_t value)
{
	if (row >= list_row_count)
		return;
	if (col >= list_col_count)
		return;
	if (list_cols[col].type != TYPE_INT8)
		return;

	list_rows[row].values[col].i8 = value;
}

void table_add_row_float(uint8_t row, uint8_t col, float value)
{
	if (row >= list_row_count)
		return;
	if (col >= list_col_count)
		return;
	if (list_cols[col].type != TYPE_FLOAT)
		return;

	list_rows[row].values[col].f = value;
}

void table_add_row_byte(uint8_t row, uint8_t col, uint8_t value)
{
	if (row >= list_row_count)
		return;
	if (col >= list_col_count)
		return;
	if (list_cols[col].type != TYPE_BYTE)
		return;

	list_rows[row].values[col].u8 = value;
}

//-----------------------------------------

uint8_t table_get_row_by_col_uint32(uint8_t col, uint32_t value)
{
	uint8_t i;

	if (col >= list_col_count)
		return 0;
	if (list_cols[col].type != TYPE_UINT32)
		return 0;

	for (i = 0; i < MAX_ROW_COUNT; i++)
		if (list_rows[i].values[col].u32 == value)
			return i;
	return ID_LIST_NOT_FOUND;
}

//-----------------------------------------

void table_get_col_name(uint8_t col, char * str)
{
	if (col >= list_col_count)
	{
		str[0] = '\0';
		return;
	}

	strcpy(str, list_cols[col].name);
}

uint8_t table_get_col_type(uint8_t col)
{
	if (col >= list_col_count)
		return ID_LIST_NOT_FOUND;
	return list_cols[col].type;
}

//-----------------------------------------

uint32_t table_get_cell_uint32(uint8_t row, uint8_t col)
{
	if (row >= list_row_count)
		return 0;
	if (col >= list_col_count)
		return 0;
	if (list_cols[col].type != TYPE_UINT32)
		return 0;
	return list_rows[row].values[col].u32;
}

uint16_t table_get_cell_uint16(uint8_t row, uint8_t col)
{
	if (row >= list_row_count)
		return 0;
	if (col >= list_col_count)
		return 0;
	if (list_cols[col].type != TYPE_UINT16)
		return 0;
	return list_rows[row].values[col].u16;
}

uint8_t table_get_cell_uint8(uint8_t row, uint8_t col)
{
	if (row >= list_row_count)
		return 0;
	if (col >= list_col_count)
		return 0;
	if (list_cols[col].type != TYPE_UINT8)
		return 0;
	return list_rows[row].values[col].u8;
}

int8_t table_get_cell_int8(uint8_t row, uint8_t col)
{
	if (row >= list_row_count)
		return 0;
	if (col >= list_col_count)
		return 0;
	if (list_cols[col].type != TYPE_INT8)
		return 0;
	return list_rows[row].values[col].i8;
}

float table_get_cell_float(uint8_t row, uint8_t col)
{
	if (row >= list_row_count)
		return 0;
	if (col >= list_col_count)
		return 0;
	if (list_cols[col].type != TYPE_FLOAT)
		return 0;
	return list_rows[row].values[col].f;
}

uint8_t table_get_cell_byte(uint8_t row, uint8_t col)
{
	if (row >= list_row_count)
		return 0;
	if (col >= list_col_count)
		return 0;
	if (list_cols[col].type != TYPE_BYTE)
		return 0;
	return list_rows[row].values[col].u8;
}

uint8_t table_get_cell_str(uint8_t row, uint8_t col, char * str)
{
	uint8_t length = 0;
	if (row >= list_row_count)
	{
		str[0] = '\0';
		return 0;
	}
	if (col >= list_col_count)
	{
		str[0] = '\0';
		return 0;
	}

	if (table_get_col_type(col) == TYPE_UINT32)
		length = uint32str(table_get_cell_uint32(row, col), str);
	else if (table_get_col_type(col) == TYPE_UINT8)
		length = uint2str(table_get_cell_uint8(row, col), str);
	else if (table_get_col_type(col) == TYPE_INT8)
		length = int2str(table_get_cell_int8(row, col), str);
	else if (table_get_col_type(col) == TYPE_FLOAT)
		length = float2str(table_get_cell_float(row, col), str);
	else if (table_get_col_type(col) == TYPE_BYTE)
		length = byte2str(table_get_cell_byte(row, col), str);

	return length;
}

//-----------------------------------------

void table_reset(void)
{
	uint8_t i, j;
	list_row_count = 0;
	list_col_count = 0;

	for (i = 0; i < MAX_COL_COUNT; i++)
	{
		list_cols[i].name[0] = '\0';
		list_cols[i].name[1] = '\0';
		list_cols[i].name[2] = '\0';
		list_cols[i].name[3] = '\0';
	}

	for (j = 0; j < MAX_ROW_COUNT; j++)
		for (i = 0; i < MAX_COL_COUNT; i++)
			list_rows[j].values[i].u32 = 0;
}

uint8_t table_get_cols(void)
{
	return list_col_count;
}

uint8_t table_get_rows(void)
{
	return list_row_count;
}
