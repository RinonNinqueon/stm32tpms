#include "data\data_types.h"
#include "data\stack.h"

static uint8_t stack_depth = 0;
static Variable_t stack[STACK_DEPTH];

void stack_push(Variable_t value)
{
	uint8_t i;
	if (stack_depth < STACK_DEPTH - 1)
		stack_depth++;
	for (i = stack_depth-1; i > 0; i--)
		stack[i] = stack[i-1];
	stack[0] = value;
}

Variable_t stack_pop(void)
{
	uint8_t i;
	Variable_t value = stack[0];
	if (stack_depth > 0)
	{
		for (i = 0; i < stack_depth-1; i++) {
			stack[i] = stack[i+1];
		}
		stack_depth--;
	}
	return value;
}

void stack_flush(void)
{
	stack_depth = 0;
}

Variable_t stack_get_zero(void)
{
	return stack[0];
}
