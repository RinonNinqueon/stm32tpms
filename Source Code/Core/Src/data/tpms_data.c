#include "data\tpms_data.h"

#include "hw\eeprom.h"
#include "utils\counters.h"
#include "utils\preferences.h"
#include "utils\status.h"

tpms_t tpms[TPMS_TIRES];
uint8_t tpms_timeout_counter[TPMS_TIRES-1];		//without spare

static void tpms_read_ids(void);

void tpms_data_init(void)
{
	if (status_eeprom_is_ok())
	{
		tpms_read_ids();
	}
	else
	{
		tpms[TPMS_TIRE_FL].id = 0x8185FC25;
		tpms[TPMS_TIRE_FR].id = 0x8185F8F6;
		tpms[TPMS_TIRE_RL].id = 0x8185FC63;
		tpms[TPMS_TIRE_RR].id = 0x8185FBE3;
		tpms[TPMS_TIRE_SP].id = 0x8028B053;
	}

	tpms[TPMS_TIRE_FL].flags = TPMS_FLAG_NOSIGNAL | TPMS_FLAG_ALARM;
	tpms[TPMS_TIRE_FR].flags = TPMS_FLAG_NOSIGNAL | TPMS_FLAG_ALARM;
	tpms[TPMS_TIRE_RL].flags = TPMS_FLAG_NOSIGNAL | TPMS_FLAG_ALARM;
	tpms[TPMS_TIRE_RR].flags = TPMS_FLAG_NOSIGNAL | TPMS_FLAG_ALARM;
	tpms[TPMS_TIRE_SP].flags = TPMS_FLAG_NOSIGNAL;

	tpms[TPMS_TIRE_FL].battery = TPMS_OPT_NO_BATTERY;
	tpms[TPMS_TIRE_FR].battery = TPMS_OPT_NO_BATTERY;
	tpms[TPMS_TIRE_RL].battery = TPMS_OPT_NO_BATTERY;
	tpms[TPMS_TIRE_RR].battery = TPMS_OPT_NO_BATTERY;
	tpms[TPMS_TIRE_SP].battery = TPMS_OPT_NO_BATTERY;
}

static void tpms_read_ids(void)
{
	uint8_t season = preferences_get_value(PREFERENCES_UNITS) & PREFERENCES_UNITS_SEASON;

	tpms[TPMS_TIRE_FL].id = eeprom_read_tire_id(TPMS_TIRE_FL | season);
	tpms[TPMS_TIRE_FR].id = eeprom_read_tire_id(TPMS_TIRE_FR | season);
	tpms[TPMS_TIRE_RL].id = eeprom_read_tire_id(TPMS_TIRE_RL | season);
	tpms[TPMS_TIRE_RR].id = eeprom_read_tire_id(TPMS_TIRE_RR | season);
	tpms[TPMS_TIRE_SP].id = eeprom_read_tire_id(TPMS_TIRE_SP | season);
}

void tpms_save_ids(uint8_t season)
{
	if (status_eeprom_is_ok())
	{
		eeprom_write_tire_id(TPMS_TIRE_FL | season, tpms[TPMS_TIRE_FL].id, 0);
		eeprom_write_tire_id(TPMS_TIRE_FR | season, tpms[TPMS_TIRE_FR].id, 0);
		eeprom_write_tire_id(TPMS_TIRE_RL | season, tpms[TPMS_TIRE_RL].id, 0);
		eeprom_write_tire_id(TPMS_TIRE_RR | season, tpms[TPMS_TIRE_RR].id, 0);
		eeprom_write_tire_id(TPMS_TIRE_SP | season, tpms[TPMS_TIRE_SP].id, 1);
	}
}

void tpms_exchange(uint8_t tire1, uint8_t tire2)
{
	uint32_t id = tpms[tire1].id;
	uint8_t pressure = tpms[tire1].pressure;
	uint8_t temperature = tpms[tire1].temperature;
	uint8_t flags = tpms[tire1].flags;

	tpms[tire1].id			= tpms[tire2].id;
	tpms[tire1].pressure	= tpms[tire2].pressure;
	tpms[tire1].temperature = tpms[tire2].temperature;
	tpms[tire1].flags		= tpms[tire2].flags;

	tpms[tire2].id			= id;
	tpms[tire2].pressure	= pressure;
	tpms[tire2].temperature = temperature;
	tpms[tire2].flags		= flags;
}

uint32_t tpms_get_id(uint8_t tire)
{
	if (tire >= TPMS_TIRES)
		return 0;

	return tpms[tire].id;
}

uint8_t tpms_get_pressure(uint8_t tire)
{
	if (tire >= TPMS_TIRES)
		return 0;

	return tpms[tire].pressure;
}

uint8_t tpms_get_temperature(uint8_t tire)
{
	if (tire >= TPMS_TIRES)
		return 0;

	return tpms[tire].temperature;
}

uint8_t tpms_get_flags(uint8_t tire)
{
	if (tire >= TPMS_TIRES)
		return 0;

	return tpms[tire].flags;
}

uint8_t tpms_get_battery(uint8_t tire)
{
	if (tire >= TPMS_TIRES)
		return 0;

	return tpms[tire].battery;
}

//----------------------------------------------------------

uint8_t tpms_set_id(uint8_t tire, uint32_t id)
{
	if (tire >= TPMS_TIRES)
		return 0;
	tpms[tire].id = id;
	return 1;
}

uint8_t tpms_set_pressure(uint8_t tire, uint8_t pressure)
{
	if (tire >= TPMS_TIRES)
		return 0;
	if (tpms[tire].pressure != pressure)
	{
		uint8_t pres_l = preferences_get_value(PREFERENCES_P_ALERT_L);
		uint8_t pres_h = preferences_get_value(PREFERENCES_P_ALERT_H);

		tpms[tire].pressure = pressure;

		if (tpms[tire].pressure <= pres_l || tpms[tire].pressure >= pres_h)
			tpms[tire].flags |= TPMS_FLAG_ALARM;
		else
			tpms[tire].flags &= ~TPMS_FLAG_ALARM;

		return 1;
	}
	return 0;
}

uint8_t tpms_set_temperature(uint8_t tire, uint8_t temperature)
{
	if (tire >= TPMS_TIRES)
		return 0;
	if (tpms[tire].temperature != temperature)
	{
		tpms[tire].temperature = temperature;
		return 1;
	}
	return 0;
}

uint8_t tpms_set_flags(uint8_t tire, uint8_t flags)
{
	if (tire >= TPMS_TIRES)
		return 0;
	if (tpms[tire].flags != flags)
	{
		tpms[tire].flags = flags;
		return 1;
	}
	return 0;
}

uint8_t tpms_set_battery(uint8_t tire, uint8_t battery)
{
	if (tire >= TPMS_TIRES)
		return 0;
	if (tpms[tire].battery != battery)
	{
		tpms[tire].battery = battery;
		return 1;
	}
	return 0;
}

//----------------------------------------------------------

uint8_t tpms_get_tire_by_id(uint32_t id)
{
	uint8_t i;
	for (i = 0; i < TPMS_TIRES; i++)
	{
		if (tpms[i].id == id)
			return i;
	}
	return TPMS_TIRE_NOT_FOUND;
}

//----------------------------------------------------------

uint8_t tpms_has_alarms(void)
{
	uint8_t i;

	for (i = 0; i < TPMS_TIRES-1; i++)		//without spare
	{
		if (tpms[i].flags & TPMS_FLAG_ALARM)
			return 1;
	}

	return 0;
}

void tpms_timeout_inc(uint8_t tire)
{
	if (tire >= TPMS_TIRES-1)
		return;
	tpms_timeout_counter[tire]++;
}


void tpms_timeout_clear(uint8_t tire)
{
	if (tire >= TPMS_TIRES-1)
		return;
	tpms_timeout_counter[tire] = 0;
}

uint8_t tpms_timeout_BGE(uint8_t tire, uint8_t compare)
{
	if (tire >= TPMS_TIRES-1)
		return 0;
	return tpms_timeout_counter[tire] >= compare ? 1 : 0;
}
