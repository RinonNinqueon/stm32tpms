#ifndef TPMS_PROTOCOLS_H
#define TPMS_PROTOCOLS_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>

#include "data\data_types.h"
#include "data\ringbuffer.h"

#define TPMS_PROTOCOLS_COUNT	2

#define TPMS_PROTOCOLS_SCHRADER_52933_C1100		0
#define TPMS_PROTOCOLS_NONAME_CHINA				1

#define TPMS_PROTOCOL_REGISTERS	47
#define TPMS_PROTOCOL_NAME_SIZE	32
/*
typedef struct {
	void (*ProtocolTableInit)(void);
	void (*ProtocolTableAdd)(uint8_t *);
	uint8_t (*ProtocolAnalyse)(packet_t);
} Protocol_t;
*/
typedef struct {
	char name[TPMS_PROTOCOL_NAME_SIZE];
	uint8_t protocol;	//manchester/pcm
	uint8_t packet_length;
	uint16_t sync_freq_high;
	uint16_t sync_freq_low;
	DataStructure_t data_structure;
	uint8_t * cc1101_registers;
} TpmsProtocol_t;

enum {
  TPMS_PROTOCOL_MANCHESTER,
  TPMS_PROTOCOL_PCM
};

#define CC1101_REGL_IOCFG2		0x00	// GDO2 Output Pin Configuration - Serial out (synchronous)
#define CC1101_REGL_IOCFG1		0x01	// GDO1 Output Pin Configuration - not used
#define CC1101_REGL_IOCFG0		0x02	// GDO0 Output Pin Configuration - Carrier Sense output
#define CC1101_REGL_FIFOTHR		0x03	// RX FIFO and TX FIFO Thresholds - 64 bytes in FIFO
#define CC1101_REGL_SYNC1		0x04	// Synchronization word, high byte  11010101 01001111
#define CC1101_REGL_SYNC0		0x05	// Synchronization word, low byte
#define CC1101_REGL_PKTLEN		0x06	// Packet Length
#define CC1101_REGL_PKTCTRL1	0x07	// Packet Automation Control
#define CC1101_REGL_PKTCTRL0	0x08	// Packet Automation Control - synchronous data
#define CC1101_REGL_ADDR		0x09	// Device Address
#define CC1101_REGL_CHANNR		0x0A	// Channel Number
#define CC1101_REGL_FSCTRL1		0x0B	// Frequency Synthesizer Control (was 0x06)
#define CC1101_REGL_FSCTRL0		0x0C	// Frequency Synthesizer Control

// Carrier frequency = 433.919830 MHz
#define CC1101_REGL_FREQ2		0x0D	// Frequency Control Word, High Byte
#define CC1101_REGL_FREQ1		0x0E	// Frequency Control Word, Middle Byte
#define CC1101_REGL_FREQ0		0x0F	// Frequency Control Word, Low Byte

#define CC1101_REGL_DEVIATN		0x10	// Modem Deviation Setting (+/-25.390625kHz)

#define CC1101_REGL_MDMCFG4		0x11	// Modem Configuration (59 = data rate = 20kHz - actual data rate is 10kHz but due to bi-phase coding need to double the rate, RX bandwidth 325kHz)
#define CC1101_REGL_MDMCFG3		0x12	// Modem Configuration (now 93 = data rate = 20kHz)
#define CC1101_REGL_MDMCFG2		0x13	// Modem Configuration (GFSK, No Sync or Manchester coding)
#define CC1101_REGL_MDMCFG1		0x14	// Modem Configuration Channel spacing 100kHz
#define CC1101_REGL_MDMCFG0		0x15	// Modem Configuration

#define CC1101_REGL_AGCCTRL2	0x16	// AGC Control
#define CC1101_REGL_AGCCTRL1	0x17	// AGC Control
#define CC1101_REGL_AGCCTRL0	0x18	// AGC Control

#define CC1101_REGL_MCSM2		0x19	// Main Radio Control State Machine Configuration
#define CC1101_REGL_MCSM1		0x1A	// Main Radio Control State Machine Configuration
#define CC1101_REGL_MCSM0		0x1B	// Main Radio Control State Machine Configuration
#define CC1101_REGL_FOCCFG		0x1C	// Frequency Offset Compensation Configuration
#define CC1101_REGL_BSCFG		0x1D	// Bit Synchronization Configuration


#define CC1101_REGL_WOREVT1		0x1E	// High Byte Event0 Timeout
#define CC1101_REGL_WOREVT0		0x1F	// Low Byte Event0 Timeout
#define CC1101_REGL_WORCTRL		0x20	// Wake On Radio Control
#define CC1101_REGL_FREND1		0x21	// Front End RX Configuration
#define CC1101_REGL_FREND0		0x22	// Front End TX Configuration

#define CC1101_REGL_FSCAL3		0x23	// Frequency Synthesizer Calibration
#define CC1101_REGL_FSCAL2		0x24	// Frequency Synthesizer Calibration
#define CC1101_REGL_FSCAL1		0x25	// Frequency Synthesizer Calibration
#define CC1101_REGL_FSCAL0		0x26	// Frequency Synthesizer Calibration

#define CC1101_REGL_RCCTRL1		0x27	// RC Oscillator Configuration
#define CC1101_REGL_RCCTRL0		0x28	// RC Oscillator Configuration

#define CC1101_REGL_FSTEST		0x29	// Frequency Synthesizer Calibration Control

#define CC1101_REGL_PTEST		0x2A	// Production Test
#define CC1101_REGL_AGCTEST		0x2B	// AGC Test

#define CC1101_REGL_TEST2		0x2C	// Various Test Settings
#define CC1101_REGL_TEST1		0x2D	// Various Test Settings
#define CC1101_REGL_TEST0		0x2E	// Various Test Settings

extern TpmsProtocol_t Schrader_52933_C1100;	//basic protocol from flash
/*
extern const Protocol_t protocol_schrader_52933_C1100;
extern const Protocol_t protocol_noname_china;
*/
#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* TPMS_PROTOCOLS_H */
