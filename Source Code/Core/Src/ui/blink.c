#include "ui\blink.h"
#include "utils\counters.h"
#include "utils\status.h"

static uint8_t status_register = 0;

void blink_set(uint8_t reason)
{
	if (reason >= BLINK_SIZE)
		return;

	status_register |= (1 << reason);
}

uint8_t blink_get(uint8_t reason)
{
	if (reason >= BLINK_SIZE)
		return 0;

	return status_register & (1 << reason);
}

void blink_clear(uint8_t reason)
{
	if (reason >= BLINK_SIZE)
		return;

	status_register &= ~(1 << reason);
}

void blink_clear_all(void)
{
	status_register = 0;
}

uint8_t blink(void)
{
	return status_get_blink();
}

void blink_routine(void)
{
	if (status_register && !status_is_blink_enabled())
		status_blink_enable();
	if (!status_register && status_is_blink_enabled())
		status_blink_disable();

	if (status_is_blink_enabled())
	{
		if (counter_BGE(COUNTER_DISPLAY_BLINK, DISPLAY_BLINK_COUNTER_MAX))
		{
			status_blink();
			counter_reset(COUNTER_DISPLAY_BLINK);
			status_set_display_update();
		}
	}
}
