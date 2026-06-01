#ifndef TPMS_DECODE_H
#define TPMS_DECODE_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>

void tpms_decoder_init(void);
void tpms_decoder_routine(uint8_t state, uint16_t period);
void tpms_analyse_routine();
void tpms_protocol_get_name(char * str);
void tpms_protocol_init_table(void);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* TPMS_DECODE_H */
