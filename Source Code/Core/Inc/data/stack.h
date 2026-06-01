#ifndef STACK_H
#define STACK_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>
#include "utils\utils.h"

#define STACK_DEPTH		4

void stack_push(Variable_t value);
Variable_t stack_pop();
void stack_flush(void);
Variable_t stack_get_zero(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* STACK_H */
