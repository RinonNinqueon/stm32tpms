#include "utils\calc.h"

#include "data\data_types.h"
#include "data\stack.h"

static void calc_operand_add(void);
static void calc_operand_sub(void);
static void calc_operand_mult(void);
static void calc_operand_div(void);
static void calc_operand_and(void);
static void calc_operand_or(void);
static void calc_operand_not(void);
static void calc_operand_xor(void);
static void calc_operand_lsh(void);
static void calc_operand_rsh(void);

static float calc_to_float(Variable_t variable);

Operand_t operands[] = {
		calc_operand_add,
		calc_operand_sub,
		calc_operand_mult,
		calc_operand_div,
		calc_operand_and,
		calc_operand_or,
		calc_operand_not,
		calc_operand_xor,
		calc_operand_lsh,
		calc_operand_rsh
};

Variable_t calculate(uint8_t * expression, uint8_t length, uint8_t * arg)
{
	uint8_t i = 0;
	uint8_t j = 0;

	while (i < length)
	{
		uint8_t operand = expression[i++];
		uint8_t type = expression[i++];
		uint8_t use_arg = type & TYPE_X;
		type = type & ~TYPE_X;

		uint8_t variable_length = 1;

		Variable_t variable;
		variable.type = type;
		variable.data.u32 = 0;

		if (operand == CALC_OPERAND_PUSH || operand == CALC_OPERAND_RAW)
		{
			if (type == TYPE_UINT8 || type == TYPE_INT8)
				variable_length = 1;
			else if (type == TYPE_UINT16)
				variable_length = 2;
			else if (type == TYPE_UINT32 || type == TYPE_FLOAT || type == TYPE_BYTE)
				variable_length = 4;
			for (j = 0; j < variable_length; j++)
			{
				if (use_arg)
					variable.data.bytes[j] = arg[j];
				else
				{
					variable.data.bytes[j] = expression[i];
					i++;
				}
			}
		}

		if (operand == CALC_OPERAND_RAW)
			return variable;
		else if (operand == CALC_OPERAND_PUSH)
			stack_push(variable);
		else if (operand == CALC_OPERAND_POP)
			return stack_pop();
		else if (operand <= CALC_OPERAND_RSH)
		{
			operand -= CALC_OPERAND_ADD;
			operands[operand]();
		}
	}
	return stack_get_zero();
}


static void calc_operand_add(void)
{
	Variable_t value2 = stack_pop();
	Variable_t value1 = stack_pop();

	if (value1.type == TYPE_FLOAT || value2.type == TYPE_FLOAT)
	{
		value1.data.f = calc_to_float(value1) + calc_to_float(value2);
		value1.type = TYPE_FLOAT;
	}
	else
	switch (value1.type)
	{
		case TYPE_INT8:
			if (value2.type == TYPE_INT8)
				value1.data.i8 = value1.data.i8 + value2.data.i8;
			else
				value1.data.i8 = value1.data.i8 + value2.data.u8;
			break;
		case TYPE_UINT8:
			if (value2.type == TYPE_INT8)
				value1.data.u8 = value1.data.u8 + value2.data.i8;
			else
				value1.data.u8 = value1.data.u8 + value2.data.u8;
			break;
		case TYPE_UINT16:
			if (value2.type == TYPE_INT8)
				value1.data.u16 = value1.data.u16 + value2.data.i8;
			else
				value1.data.u16 = value1.data.u16 + value2.data.u16;
			break;
		case TYPE_UINT32:
			if (value2.type == TYPE_INT8)
				value1.data.u32 = value1.data.u32 + value2.data.i8;
			else
				value1.data.u32 = value1.data.u32 + value2.data.u32;
			break;
	}

	stack_push(value1);
}

static void calc_operand_sub(void)
{
	Variable_t value2 = stack_pop();
	Variable_t value1 = stack_pop();

	if (value1.type == TYPE_FLOAT || value2.type == TYPE_FLOAT)
	{
		value1.data.f = calc_to_float(value1) - calc_to_float(value2);
		value1.type = TYPE_FLOAT;
	}
	else
	switch (value1.type)
	{
		case TYPE_INT8:
			if (value2.type == TYPE_INT8)
				value1.data.i8 = value1.data.i8 - value2.data.i8;
			else
				value1.data.i8 = value1.data.i8 - value2.data.u8;
			break;
		case TYPE_UINT8:
			if (value2.type == TYPE_INT8)
				value1.data.u8 = value1.data.u8 - value2.data.i8;
			else
				value1.data.u8 = value1.data.u8 - value2.data.u8;
			break;
		case TYPE_UINT16:
			if (value2.type == TYPE_INT8)
				value1.data.u16 = value1.data.u16 - value2.data.i8;
			else
				value1.data.u16 = value1.data.u16 - value2.data.u16;
			break;
		case TYPE_UINT32:
			if (value2.type == TYPE_INT8)
				value1.data.u32 = value1.data.u32 - value2.data.i8;
			else
				value1.data.u32 = value1.data.u32 - value2.data.u32;
			break;
	}

	stack_push(value1);
}

static void calc_operand_mult(void)
{
	Variable_t value2 = stack_pop();
	Variable_t value1 = stack_pop();

	if (value1.type == TYPE_FLOAT || value2.type == TYPE_FLOAT)
	{
		value1.data.f = calc_to_float(value1) * calc_to_float(value2);
		value1.type = TYPE_FLOAT;
	}
	else
	switch (value1.type)
	{
		case TYPE_INT8:
			if (value2.type == TYPE_INT8)
				value1.data.i8 = value1.data.i8 * value2.data.i8;
			else
				value1.data.i8 = value1.data.i8 * value2.data.u8;
			break;
		case TYPE_UINT8:
			if (value2.type == TYPE_INT8)
				value1.data.u8 = value1.data.u8 * value2.data.i8;
			else
				value1.data.u8 = value1.data.u8 * value2.data.u8;
			break;
		case TYPE_UINT16:
			if (value2.type == TYPE_INT8)
				value1.data.u16 = value1.data.u16 * value2.data.i8;
			else
				value1.data.u16 = value1.data.u16 * value2.data.u16;
			break;
		case TYPE_UINT32:
			if (value2.type == TYPE_INT8)
				value1.data.u32 = value1.data.u32 * value2.data.i8;
			else
				value1.data.u32 = value1.data.u32 * value2.data.u32;
			break;
	}

	stack_push(value1);
}

static void calc_operand_div(void)
{
	Variable_t value2 = stack_pop();
	Variable_t value1 = stack_pop();

	if (value1.type == TYPE_FLOAT || value2.type == TYPE_FLOAT)
	{
		value1.data.f = calc_to_float(value1) / calc_to_float(value2);
		value1.type = TYPE_FLOAT;
	}
	else
	switch (value1.type)
	{
		case TYPE_INT8:
			if (value2.type == TYPE_INT8)
				value1.data.i8 = value1.data.i8 / value2.data.i8;
			else
				value1.data.i8 = value1.data.i8 / value2.data.u8;
			break;
		case TYPE_UINT8:
			if (value2.type == TYPE_INT8)
				value1.data.u8 = value1.data.u8 / value2.data.i8;
			else
				value1.data.u8 = value1.data.u8 / value2.data.u8;
			break;
		case TYPE_UINT16:
			if (value2.type == TYPE_INT8)
				value1.data.u16 = value1.data.u16 / value2.data.i8;
			else
				value1.data.u16 = value1.data.u16 / value2.data.u16;
			break;
		case TYPE_UINT32:
			if (value2.type == TYPE_INT8)
				value1.data.u32 = value1.data.u32 / value2.data.i8;
			else
				value1.data.u32 = value1.data.u32 / value2.data.u32;
			break;
	}

	stack_push(value1);
}

static void calc_operand_and(void)
{
	Variable_t value2 = stack_pop();
	Variable_t value1 = stack_pop();

	value1.data.u32 = value1.data.u32 & value2.data.u32;

	stack_push(value1);
}

static void calc_operand_or(void)
{
	Variable_t value2 = stack_pop();
	Variable_t value1 = stack_pop();

	value1.data.u32 = value1.data.u32 | value2.data.u32;

	stack_push(value1);
}

static void calc_operand_not(void)
{
	Variable_t value1 = stack_pop();

	value1.data.u32 = ~value1.data.u32;

	stack_push(value1);
}

static void calc_operand_xor(void)
{
	Variable_t value2 = stack_pop();
	Variable_t value1 = stack_pop();

	value1.data.u32 = value1.data.u32 ^ value2.data.u32;

	stack_push(value1);
}

static void calc_operand_lsh(void)
{
	Variable_t value2 = stack_pop();
	Variable_t value1 = stack_pop();

	value1.data.u32 = value1.data.u32 << value2.data.u32;

	stack_push(value1);
}

static void calc_operand_rsh(void)
{
	Variable_t value2 = stack_pop();
	Variable_t value1 = stack_pop();

	value1.data.u32 = value1.data.u32 >> value2.data.u32;

	stack_push(value1);
}

static float calc_to_float(Variable_t variable)
{
    switch (variable.type)
    {
        case TYPE_FLOAT: return variable.data.f;
        case TYPE_INT8:  return variable.data.i8;
        case TYPE_UINT8: return variable.data.u8;
        case TYPE_UINT16:return variable.data.u16;
        default:         return variable.data.u32;
    }
}
