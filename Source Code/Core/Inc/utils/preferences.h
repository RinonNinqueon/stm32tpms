#ifndef PREFERENCES_H
#define PREFERENCES_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>

#define PREFERENCES_BYTE_COUNT	6

#define PREFERENCES_PROTOCOL_ID	0
#define PREFERENCES_CONTRAST	1
#define PREFERENCES_TIMEOUT		2
#define PREFERENCES_P_ALERT_L	3
#define PREFERENCES_P_ALERT_H	4
#define PREFERENCES_UNITS		5	// C/F  Bar/PSI/MPa  ID_Summer/Winter

#define PREFERENCES_UNITS_TEMP	0x01
#define PREFERENCES_UNITS_PRES	0x02
#define PREFERENCES_UNITS_SEASON 0x10
#define PREFERENCES_UNITS_LANG	0x80

#define PREFERENCES_TEMP_C		0
#define PREFERENCES_TEMP_F		PREFERENCES_UNITS_TEMP
#define PREFERENCES_PRES_BAR	0
#define PREFERENCES_PRES_PSI	PREFERENCES_UNITS_PRES
#define PREFERENCES_SUMMER		0
#define PREFERENCES_WINTER		PREFERENCES_UNITS_SEASON
#define PREFERENCES_RUS			0
#define PREFERENCES_ENG			PREFERENCES_UNITS_LANG

void preferences_init(void);
void preferences_set_default(void);
void preferences_save(void);
uint8_t preferences_get_value(uint8_t pref);
void preferences_set_value(uint8_t pref, uint8_t value);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* PREFERENCES_H */
