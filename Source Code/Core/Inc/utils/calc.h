#ifndef CALC_H
#define CALC_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>
#include "data\data_types.h"

#define CALC_MAX_EXP_LENGTH		32
#define CALC_EXP_COUNT			4

typedef void (*Operand_t)(void);

enum operands_e {
	CALC_OPERAND_RAW	= 0,
	CALC_OPERAND_PUSH	= 1,
	CALC_OPERAND_POP	= 2,

	CALC_OPERAND_ADD	= 3,
	CALC_OPERAND_SUB	= 4,
	CALC_OPERAND_MULT	= 5,
	CALC_OPERAND_DIV	= 6,

	CALC_OPERAND_AND	= 7,
	CALC_OPERAND_OR		= 8,
	CALC_OPERAND_NOT	= 9,
	CALC_OPERAND_XOR	= 10,

	CALC_OPERAND_LSH	= 11,
	CALC_OPERAND_RSH	= 12,
};

Variable_t calculate(uint8_t * expression, uint8_t length, uint8_t * arg);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* CALC_H */
