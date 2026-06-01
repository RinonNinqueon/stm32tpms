#ifndef RADIO_H
#define RADIO_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include <stdint.h>

#include "protocols\tpms_protocols.h"

#define CC1101_ERROR_VERIFY_29	0xFF

#define CC1101_DEFVAL_IOCFG2     0x0D //async      0x0C // GDO2 Output Pin Configuration - Serial out (synchronous)
#define CC1101_DEFVAL_IOCFG1     0x2E        // GDO1 Output Pin Configuration - not used
#define CC1101_DEFVAL_IOCFG0     0x0D //not used   0x0E // GDO0 Output Pin Configuration - Carrier Sense output
#define CC1101_DEFVAL_FIFOTHR    0x0F  //47?      // RX FIFO and TX FIFO Thresholds - 64 bytes in FIFO
#define CC1101_DEFVAL_SYNC1      0xD3 //not used   0xD5 // Synchronization word, high byte  11010101 01001111
#define CC1101_DEFVAL_SYNC0      0x91 //not used   0x4F // Synchronization word, low byte
#define CC1101_DEFVAL_PKTLEN     0xFF //           0x09 // Packet Length
#define CC1101_DEFVAL_PKTCTRL1   0x00        // Packet Automation Control
#define CC1101_DEFVAL_PKTCTRL0   0x32 //12 //0x30        // Packet Automation Control - synchronous data
#define CC1101_DEFVAL_ADDR       0x00        // Device Address
#define CC1101_DEFVAL_CHANNR     0x00        // Channel Number
#define CC1101_DEFVAL_FSCTRL1    0x0F        // Frequency Synthesizer Control (was 0x06)
#define CC1101_DEFVAL_FSCTRL0    0x00        // Frequency Synthesizer Control

// Carrier frequency = 433.919830 MHz
#define CC1101_DEFVAL_FREQ2  0x10        // Frequency Control Word, High Byte
#define CC1101_DEFVAL_FREQ1  0xB0        // Frequency Control Word, Middle Byte
#define CC1101_DEFVAL_FREQ0  0x71        // Frequency Control Word, Low Byte

#define CC1101_DEFVAL_DEVIATN    0x40        // Modem Deviation Setting (+/-25.390625kHz)

#define CC1101_DEFVAL_MDMCFG4    0x59        // Modem Configuration (59 = data rate = 20kHz - actual data rate is 10kHz but due to bi-phase coding need to double the rate, RX bandwidth 325kHz)
#define CC1101_DEFVAL_MDMCFG3    0x93        // Modem Configuration (now 93 = data rate = 20kHz)
#define CC1101_DEFVAL_MDMCFG2    0x00 //2-FSK	//0x10        // Modem Configuration (GFSK, No Sync or Manchester coding)
#define CC1101_DEFVAL_MDMCFG1    0x01//      0x21 // Modem Configuration Channel spacing 100kHz
#define CC1101_DEFVAL_MDMCFG0    0xF8        // Modem Configuration

#define CC1101_DEFVAL_AGCCTRL2   0x87        // AGC Control
#define CC1101_DEFVAL_AGCCTRL1   0x58        // AGC Control
#define CC1101_DEFVAL_AGCCTRL0   0x80        // AGC Control

#define CC1101_DEFVAL_MCSM2      0x07        // Main Radio Control State Machine Configuration
#define CC1101_DEFVAL_MCSM1      0x3C        // Main Radio Control State Machine Configuration
#define CC1101_DEFVAL_MCSM0      0x18        // Main Radio Control State Machine Configuration
#define CC1101_DEFVAL_FOCCFG     0x16        // Frequency Offset Compensation Configuration
#define CC1101_DEFVAL_BSCFG      0x6C        // Bit Synchronization Configuration


#define CC1101_DEFVAL_WOREVT1    0x87        // High Byte Event0 Timeout
#define CC1101_DEFVAL_WOREVT0    0x6B        // Low Byte Event0 Timeout
#define CC1101_DEFVAL_WORCTRL    0xFB        // Wake On Radio Control
#define CC1101_DEFVAL_FREND1     0x56        // Front End RX Configuration
#define CC1101_DEFVAL_FREND0     0x10        // Front End TX Configuration

#define CC1101_DEFVAL_FSCAL3     0xE9        // Frequency Synthesizer Calibration
#define CC1101_DEFVAL_FSCAL2     0x2A        // Frequency Synthesizer Calibration
#define CC1101_DEFVAL_FSCAL1     0x00        // Frequency Synthesizer Calibration
#define CC1101_DEFVAL_FSCAL0     0x1F        // Frequency Synthesizer Calibration

#define CC1101_DEFVAL_RCCTRL1    0x41        // RC Oscillator Configuration
#define CC1101_DEFVAL_RCCTRL0    0x00        // RC Oscillator Configuration

#define CC1101_DEFVAL_FSTEST     0x59        // Frequency Synthesizer Calibration Control

#define CC1101_DEFVAL_PTEST      0x7F        // Production Test
#define CC1101_DEFVAL_AGCTEST    0x3F        // AGC Test

#define CC1101_DEFVAL_TEST2      0x88 //     0x81 // Various Test Settings
#define CC1101_DEFVAL_TEST1      0x31 //     0x35        // Various Test Settings
#define CC1101_DEFVAL_TEST0      0x09        // Various Test Settings

uint8_t radio_init(TpmsProtocol_t protocol);

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* RADIO_H */
