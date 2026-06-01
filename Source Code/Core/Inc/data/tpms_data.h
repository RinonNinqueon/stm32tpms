#ifndef TPMS_DATA_H
#define TPMS_DATA_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>

typedef struct tpms_struct {
	uint32_t id;
	uint8_t pressure;		// psi
	uint8_t temperature;	// temp + 50
	uint8_t flags;			// flags
	uint8_t battery;			// battery
} tpms_t;

#define TPMS_TIRES		5

enum {
  TPMS_TIRE_FL = 0,
  TPMS_TIRE_FR = 1,
  TPMS_TIRE_RL = 2,
  TPMS_TIRE_RR = 3,
  TPMS_TIRE_SP = 4
};

#define TPMS_TIMEOUT_5		5
#define TPMS_TIMEOUT_10		10
#define TPMS_TIMEOUT_15		15
#define TPMS_TIMEOUT_20		20

#define TPMS_TIRE_NOT_FOUND	0xFF

#define TPMS_FLAG_LEAKAGE	0x08
#define TPMS_FLAG_LOCK		0x10
#define TPMS_FLAG_NOSIGNAL	0x20
#define TPMS_FLAG_BLINK		0x40
#define TPMS_FLAG_ALARM		0x80

#define TPMS_OPT_NO_BATTERY	0xFF

void tpms_data_init(void);
//void tpms_read_id(void);
//void tpms_save_id(void);

void tpms_exchange(uint8_t tire1, uint8_t tire2);

uint32_t tpms_get_id(uint8_t tire);
uint8_t tpms_get_temperature(uint8_t tire);
uint8_t tpms_get_pressure(uint8_t tire);
uint8_t tpms_get_flags(uint8_t tire);
uint8_t tpms_get_battery(uint8_t tire);

void tpms_save_ids(uint8_t season);
uint8_t tpms_set_id(uint8_t tire, uint32_t id);
uint8_t tpms_set_pressure(uint8_t tire, uint8_t pressure);
uint8_t tpms_set_temperature(uint8_t tire, uint8_t temperature);
uint8_t tpms_set_flags(uint8_t tire, uint8_t flags);
uint8_t tpms_set_battery(uint8_t tire, uint8_t battery);

uint8_t tpms_get_tire_by_id(uint32_t id);
uint8_t tpms_has_alarms(void);

void tpms_timeout_inc(uint8_t tire);
void tpms_timeout_clear(uint8_t tire);
uint8_t tpms_timeout_BGE(uint8_t tire, uint8_t compare);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* TPMS_DATA_H */
