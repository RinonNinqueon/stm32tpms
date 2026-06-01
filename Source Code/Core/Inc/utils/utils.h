#ifndef UTILS_H
#define UTILS_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>

uint8_t str2len(char *str, uint8_t n);
char byte2char(uint8_t byte);
char byte2char10(uint8_t byte);
uint8_t int2str(int8_t value, char * str);
uint8_t uint2str(uint8_t value, char * str);
uint8_t uint32str(uint32_t value, char * str);
uint8_t float2str(float value, char * str);
uint8_t byte2str(uint8_t value, char * str);
float pressure_bar(uint8_t pres);
float pressure_psi(uint8_t pres);

uint8_t crc_sum8(uint8_t * values, uint8_t length);
uint8_t crc_xor8(uint8_t * values, uint8_t length);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* UTILS_H */
