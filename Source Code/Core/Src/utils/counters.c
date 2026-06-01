#include "utils\counters.h"

#include "stm32f1xx_hal.h"

#include <assert.h>

static millis_t counters[COUNTERS_COUNT] = {0};

millis_t millis(void)
{
	static_assert(sizeof (millis_t) == sizeof (uint32_t), "The size of millis_t is expected to be equal than the size of uint32_t.");
	const millis_t ms = HAL_GetTick();
	return (ms);
}

void counter_reset(uint8_t counter)
{
	if (counter >= COUNTERS_COUNT)
		return;
	millis_t ms = millis();
	counters[counter] = ms;
}

uint8_t counter_BGE(uint8_t counter, uint32_t compare)
{
	if (counter >= COUNTERS_COUNT)
		return 0;

	 millis_t ms = millis();

	if (ms - counters[counter] >= compare)
	{
//		counters[counter] = ms;
		return 1;
	}

	return 0;
}
