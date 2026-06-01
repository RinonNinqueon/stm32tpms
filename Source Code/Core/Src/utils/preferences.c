#include "utils\preferences.h"

#include "hw\eeprom.h"
#include "utils\status.h"

static uint8_t preferences[PREFERENCES_BYTE_COUNT];

void preferences_init(void)
{
	if (status_eeprom_is_ok())
	{
		eeprom_read_preferences(preferences, PREFERENCES_BYTE_COUNT);
	}
	else
	{
		preferences_set_default();
	}
}

void preferences_set_default(void)
{
	preferences[PREFERENCES_PROTOCOL_ID] = 0;
	preferences[PREFERENCES_CONTRAST] = 0x80;
	preferences[PREFERENCES_TIMEOUT] = 10;
	preferences[PREFERENCES_P_ALERT_L] = 30;
	preferences[PREFERENCES_P_ALERT_H] = 70;
	preferences[PREFERENCES_UNITS] = 0;
}

void preferences_save(void)
{
	eeprom_write_preferences(preferences, PREFERENCES_BYTE_COUNT);
}

uint8_t preferences_get_value(uint8_t pref)
{
	if (pref >= PREFERENCES_BYTE_COUNT)
		return 0;
	return preferences[pref];
}

void preferences_set_value(uint8_t pref, uint8_t value)
{
	if (pref >= PREFERENCES_BYTE_COUNT)
		return;
	preferences[pref] = value;
}
