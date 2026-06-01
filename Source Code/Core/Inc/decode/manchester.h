#ifndef MANCHESTER_H
#define MANCHESTER_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>

enum {
  PREAMBLE,  //waiting for checksum
  SYNC,      //synced signal
  CHECK,     //passed checksum
  RESYNC     //lost sync
};

void manchester_init(uint16_t rate_high, uint16_t rate_low, uint8_t packet_length);
void manchester_decode(uint8_t edge, uint16_t period);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* MANCHESTER_H */
