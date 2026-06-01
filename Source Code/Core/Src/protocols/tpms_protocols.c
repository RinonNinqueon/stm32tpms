#include "protocols\tpms_protocols.h"

static const uint8_t Schrader_52933_C1100_data[TPMS_PROTOCOL_REGISTERS] = {
		 0x0D,		//CC1101_DEFVAL_IOCFG2		//async		//0x0C	//GDO2 Output Pin Configuration - Serial out (synchronous)
	     0x2E,		//CC1101_DEFVAL_IOCFG1        					// GDO1 Output Pin Configuration - not used
	     0x0D,		//CC1101_DEFVAL_IOCFG0		//not used	//0x0E	// GDO0 Output Pin Configuration - Carrier Sense output
	     0x0F,		//CC1101_DEFVAL_FIFOTHR  				//47?	// RX FIFO and TX FIFO Thresholds - 64 bytes in FIFO
	     0xD3,		//CC1101_DEFVAL_SYNC1		//not used	//0xD5	// Synchronization word, high byte  11010101 01001111
	     0x91,		//CC1101_DEFVAL_SYNC0		//not used	//0x4F	// Synchronization word, low byte
	     0xFF,		//CC1101_DEFVAL_PKTLEN					//0x09	// Packet Length
	     0x00,		//CC1101_DEFVAL_PKTCTRL1						// Packet Automation Control
	     0x32,		//CC1101_DEFVAL_PKTCTRL0	//12		//0x30	// Packet Automation Control - synchronous data
	     0x00,		//CC1101_DEFVAL_ADDR							// Device Address
	     0x00,		//CC1101_DEFVAL_CHANNR							// Channel Number
	     0x06,		//CC1101_DEFVAL_FSCTRL1					//0x0F	// Frequency Synthesizer Control (was 0x06)
	     0x00,		//CC1101_DEFVAL_FSCTRL0							// Frequency Synthesizer Control

	    // Carrier frequency = 433.919830 MHz
	     0x10,		//CC1101_DEFVAL_FREQ2							// Frequency Control Word, High Byte
	     0xB0,		//CC1101_DEFVAL_FREQ1							// Frequency Control Word, Middle Byte
	     0x71,		//CC1101_DEFVAL_FREQ0							// Frequency Control Word, Low Byte

	     0x40,		//CC1101_DEFVAL_DEVIATN							// Modem Deviation Setting (+/-25.390625kHz)

	     0x59,		//CC1101_DEFVAL_MDMCFG4		//58 kHz	//0x59	// Modem Configuration (59 = data rate = 20kHz - actual data rate is 10kHz but due to bi-phase coding need to double the rate, RX bandwidth 325kHz)
	     0x83,		//CC1101_DEFVAL_MDMCFG3					//0x93	// Modem Configuration (now 93 = data rate = 20kHz)
	     0x00,		//CC1101_DEFVAL_MDMCFG2		//2-FSK		//0x10	// Modem Configuration (GFSK, No Sync or Manchester coding)
	     0x01,		//CC1101_DEFVAL_MDMCFG1					//0x21	// Modem Configuration Channel spacing 100kHz
	     0xF8,		//CC1101_DEFVAL_MDMCFG0							// Modem Configuration

	     0x03,		//CC1101_DEFVAL_AGCCTRL2				//0x87	// AGC Control	0x03
	     0x40,		//CC1101_DEFVAL_AGCCTRL1				//0x58	// AGC Control	0x40
	     0x91,		//CC1101_DEFVAL_AGCCTRL0				//0x80	// AGC Control	0x91

	     0x07,		//CC1101_DEFVAL_MCSM2							// Main Radio Control State Machine Configuration
	     0x3C,		//CC1101_DEFVAL_MCSM1							// Main Radio Control State Machine Configuration
	     0x18,		//CC1101_DEFVAL_MCSM0							// Main Radio Control State Machine Configuration
	     0x16,		//CC1101_DEFVAL_FOCCFG							// Frequency Offset Compensation Configuration
	     0x6C,		//CC1101_DEFVAL_BSCFG							// Bit Synchronization Configuration

	     0x87,		//CC1101_DEFVAL_WOREVT1							// High Byte Event0 Timeout
	     0x6B,		//CC1101_DEFVAL_WOREVT0							// Low Byte Event0 Timeout
	     0xFB,		//CC1101_DEFVAL_WORCTRL							// Wake On Radio Control
	     0x56,		//CC1101_DEFVAL_FREND1							// Front End RX Configuration
	     0x10,		//CC1101_DEFVAL_FREND0							// Front End TX Configuration

	     0xE9,		//CC1101_DEFVAL_FSCAL3							// Frequency Synthesizer Calibration
	     0x2A,		//CC1101_DEFVAL_FSCAL2							// Frequency Synthesizer Calibration
	     0x00,		//CC1101_DEFVAL_FSCAL1							// Frequency Synthesizer Calibration
	     0x1F,		//CC1101_DEFVAL_FSCAL0							// Frequency Synthesizer Calibration

	     0x41,		//CC1101_DEFVAL_RCCTRL1							// RC Oscillator Configuration
	     0x00,		//CC1101_DEFVAL_RCCTRL0							// RC Oscillator Configuration

	     0x59,		//CC1101_DEFVAL_FSTEST							// Frequency Synthesizer Calibration Control

	     0x7F,		//CC1101_DEFVAL_PTEST							// Production Test
	     0x3F,		//CC1101_DEFVAL_AGCTEST							// AGC Test

	     0x88,		//CC1101_DEFVAL_TEST2					//0x81	// Various Test Settings
	     0x31,		//CC1101_DEFVAL_TEST1					//0x35	// Various Test Settings
	     0x09		//CC1101_DEFVAL_TEST0							// Various Test Settings
};

TpmsProtocol_t Schrader_52933_C1100 = {
		.name = "Schrader 52933-C1100",
		.protocol = TPMS_PROTOCOL_MANCHESTER,
		.packet_length = 9,
		.sync_freq_high = 52,
		.sync_freq_low = 48,
		.cc1101_registers = (uint8_t *) Schrader_52933_C1100_data
};
/*
tpms_protocol tpms_protocols[TPMS_PROTOCOLS_COUNT] =
{
		{		//0x00 ---- Default Protocol ----
				"Universal Chinese TPMS",
				TPMS_PROTOCOL_MANCESTER,
				10,
				104,
				104,
				Schrader_52933_C1100_data
		},
		{
				"Schrader 52933-C1100",
				TPMS_PROTOCOL_MANCESTER,
				9,
				52,
				48,
				Schrader_52933_C1100_data
		}
};
*/
