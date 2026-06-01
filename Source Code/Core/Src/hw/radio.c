#include "hw\radio.h"

#include "cc1101.h"
#include "stm32f1xx_hal.h"
#include "protocols\tpms_protocols.h"

#define RETRY_COUNT_MAX		5

extern UART_HandleTypeDef huart1;

static uint8_t PARTNUM = 0;
static uint8_t VERSION = 0;

//static uint8_t buffer[16];

static void radio_configure(TpmsProtocol_t protocol);
static void radio_set_regs(TpmsProtocol_t protocol);
static uint8_t radio_verify_register(uint8_t reg, uint8_t defval);
static uint8_t radio_verify_config(TpmsProtocol_t protocol);

uint8_t radio_init(TpmsProtocol_t protocol)
{
	uint8_t resp = 0;

	cc1101_reset();

	resp = radio_verify_register(0, 0x29);

	if (resp == 0)
	{
		return CC1101_ERROR_VERIFY_29;
	}

	cc1101_setIDLEstate();
	radio_configure(protocol);

	HAL_Delay(1);

	cc1101_setIDLEstate();

	PARTNUM = cc1101_readStatusRegister(CC1101_PARTNUM);

	HAL_Delay(1);

	cc1101_setIDLEstate();

	VERSION = cc1101_readStatusRegister(CC1101_VERSION);

	HAL_Delay(1);

	cc1101_setIDLEstate();

	resp = radio_verify_config(protocol);

	if (resp > 0)
	{
		return resp;
	}

	cc1101_setRXstate();

	return 0;
}

static void radio_configure(TpmsProtocol_t protocol)
{
	radio_set_regs(protocol);
}

static void radio_set_regs(TpmsProtocol_t protocol)
{
	cc1101_writeRegister(CC1101_IOCFG2,		protocol.cc1101_registers[CC1101_REGL_IOCFG2]);
	cc1101_writeRegister(CC1101_IOCFG1,		protocol.cc1101_registers[CC1101_REGL_IOCFG1]);
	cc1101_writeRegister(CC1101_IOCFG0,		protocol.cc1101_registers[CC1101_REGL_IOCFG0]);
	cc1101_writeRegister(CC1101_FIFOTHR,	protocol.cc1101_registers[CC1101_REGL_FIFOTHR]);
	cc1101_writeRegister(CC1101_SYNC1,		protocol.cc1101_registers[CC1101_REGL_SYNC1]);
	cc1101_writeRegister(CC1101_SYNC0,		protocol.cc1101_registers[CC1101_REGL_SYNC0]);
	cc1101_writeRegister(CC1101_PKTLEN,		protocol.cc1101_registers[CC1101_REGL_PKTLEN]);
	cc1101_writeRegister(CC1101_PKTCTRL1,	protocol.cc1101_registers[CC1101_REGL_PKTCTRL1]);
	cc1101_writeRegister(CC1101_PKTCTRL0,	protocol.cc1101_registers[CC1101_REGL_PKTCTRL0]);
	cc1101_writeRegister(CC1101_ADDR,		protocol.cc1101_registers[CC1101_REGL_ADDR]);
	cc1101_writeRegister(CC1101_CHANNR,		protocol.cc1101_registers[CC1101_REGL_CHANNR]);


  // Set default synchronization word
  //setSyncWord(syncWord);

  // Set default device address
  //setDevAddress(devAddress);

  // Set default frequency channel
  //setChannel(channel);

	cc1101_writeRegister(CC1101_FSCTRL1,	protocol.cc1101_registers[CC1101_REGL_FSCTRL1]);
	cc1101_writeRegister(CC1101_FSCTRL0,	protocol.cc1101_registers[CC1101_REGL_FSCTRL0]);

//  // Set default carrier frequency = 868 MHz
//  //setCarrierFreq(carrierFreq);
//  writeReg(CC1101_FREQ2,  protocol.cc1101_registers[CC1101_REGL_FREQ2_868]);
//  writeReg(CC1101_FREQ1,  protocol.cc1101_registers[CC1101_REGL_FREQ1_868]);
//  writeReg(CC1101_FREQ0,  protocol.cc1101_registers[CC1101_REGL_FREQ0_868]);


	cc1101_writeRegister(CC1101_FREQ2,		protocol.cc1101_registers[CC1101_REGL_FREQ2]);
	cc1101_writeRegister(CC1101_FREQ1,		protocol.cc1101_registers[CC1101_REGL_FREQ1]);
	cc1101_writeRegister(CC1101_FREQ0,		protocol.cc1101_registers[CC1101_REGL_FREQ0]);
	cc1101_writeRegister(CC1101_DEVIATN,	protocol.cc1101_registers[CC1101_REGL_DEVIATN]);
	cc1101_writeRegister(CC1101_MDMCFG4,	protocol.cc1101_registers[CC1101_REGL_MDMCFG4]);
	cc1101_writeRegister(CC1101_MDMCFG3,	protocol.cc1101_registers[CC1101_REGL_MDMCFG3]);

	cc1101_writeRegister(CC1101_MDMCFG2,	protocol.cc1101_registers[CC1101_REGL_MDMCFG2]);
	cc1101_writeRegister(CC1101_MDMCFG1,	protocol.cc1101_registers[CC1101_REGL_MDMCFG1]);
	cc1101_writeRegister(CC1101_MDMCFG0,	protocol.cc1101_registers[CC1101_REGL_MDMCFG0]);

	cc1101_writeRegister(CC1101_MCSM2,		protocol.cc1101_registers[CC1101_REGL_MCSM2]);
	cc1101_writeRegister(CC1101_MCSM1,		protocol.cc1101_registers[CC1101_REGL_MCSM1]);
	cc1101_writeRegister(CC1101_MCSM0,		protocol.cc1101_registers[CC1101_REGL_MCSM0]);
	cc1101_writeRegister(CC1101_FOCCFG,		protocol.cc1101_registers[CC1101_REGL_FOCCFG]);
	cc1101_writeRegister(CC1101_BSCFG,		protocol.cc1101_registers[CC1101_REGL_BSCFG]);
	cc1101_writeRegister(CC1101_AGCCTRL2,	protocol.cc1101_registers[CC1101_REGL_AGCCTRL2]);
	cc1101_writeRegister(CC1101_AGCCTRL1,	protocol.cc1101_registers[CC1101_REGL_AGCCTRL1]);
	cc1101_writeRegister(CC1101_AGCCTRL0,	protocol.cc1101_registers[CC1101_REGL_AGCCTRL0]);
	cc1101_writeRegister(CC1101_WOREVT1,	protocol.cc1101_registers[CC1101_REGL_WOREVT1]);
	cc1101_writeRegister(CC1101_WOREVT0,	protocol.cc1101_registers[CC1101_REGL_WOREVT0]);
	cc1101_writeRegister(CC1101_WORCTRL,	protocol.cc1101_registers[CC1101_REGL_WORCTRL]);
	cc1101_writeRegister(CC1101_FREND1,		protocol.cc1101_registers[CC1101_REGL_FREND1]);
	cc1101_writeRegister(CC1101_FREND0,		protocol.cc1101_registers[CC1101_REGL_FREND0]);
	cc1101_writeRegister(CC1101_FSCAL3,		protocol.cc1101_registers[CC1101_REGL_FSCAL3]);
	cc1101_writeRegister(CC1101_FSCAL2,		protocol.cc1101_registers[CC1101_REGL_FSCAL2]);
	cc1101_writeRegister(CC1101_FSCAL1,		protocol.cc1101_registers[CC1101_REGL_FSCAL1]);
	cc1101_writeRegister(CC1101_FSCAL0,		protocol.cc1101_registers[CC1101_REGL_FSCAL0]);
	cc1101_writeRegister(CC1101_RCCTRL1,	protocol.cc1101_registers[CC1101_REGL_RCCTRL1]);
	cc1101_writeRegister(CC1101_RCCTRL0,	protocol.cc1101_registers[CC1101_REGL_RCCTRL0]);
	cc1101_writeRegister(CC1101_FSTEST,		protocol.cc1101_registers[CC1101_REGL_FSTEST]);
	cc1101_writeRegister(CC1101_PTEST,		protocol.cc1101_registers[CC1101_REGL_PTEST]);
	cc1101_writeRegister(CC1101_AGCTEST,	protocol.cc1101_registers[CC1101_REGL_AGCTEST]);
	cc1101_writeRegister(CC1101_TEST2,		protocol.cc1101_registers[CC1101_REGL_TEST2]);
	cc1101_writeRegister(CC1101_TEST1,		protocol.cc1101_registers[CC1101_REGL_TEST1]);
	cc1101_writeRegister(CC1101_TEST0,		protocol.cc1101_registers[CC1101_REGL_TEST0]);
}

static uint8_t radio_verify_register(uint8_t reg, uint8_t defval)
{
	uint8_t retry_count = 0;
	uint8_t resp = 0;

	while (retry_count < RETRY_COUNT_MAX)
	{
		resp = cc1101_readRegister(reg);
		if (resp == defval)
			return 1;

		retry_count++;
		HAL_Delay(1);
	}

/*	uint8_t a, b;
	a = (reg >> 4) & 0x0F;
	b = (reg >> 0) & 0x0F;

	buffer[0] = 'R';
	buffer[1] = 'e';
	buffer[2] = 'g';
	buffer[3] = ' ';
	buffer[4] = byte2char(a);
	buffer[5] = byte2char(b);
	buffer[6] = ' ';
	buffer[7] = '=';
	buffer[8] = ' ';
	buffer[9] = '0';
	buffer[10] = 'x';

	a = (resp >> 4) & 0x0F;
	b = (resp >> 0) & 0x0F;
	buffer[11] = byte2char(a);
	buffer[12] = byte2char(b);
	buffer[13] = '\r';
	buffer[14] = '\n';
	HAL_UART_Transmit_DMA(&huart1, buffer, 15);
*/
	return 0;
}

static uint8_t radio_verify_config(TpmsProtocol_t protocol)
{
	if (radio_verify_register(CC1101_IOCFG2, protocol.cc1101_registers[CC1101_REGL_IOCFG2]) == 0)
		return(1);
	if (radio_verify_register(CC1101_IOCFG1, protocol.cc1101_registers[CC1101_REGL_IOCFG1]) == 0)
		return(2);
	if (radio_verify_register(CC1101_IOCFG0, protocol.cc1101_registers[CC1101_REGL_IOCFG0]) == 0)
		return(3);
	if (radio_verify_register(CC1101_FIFOTHR, protocol.cc1101_registers[CC1101_REGL_FIFOTHR]) == 0)
		return(4);
	if (radio_verify_register(CC1101_PKTLEN, protocol.cc1101_registers[CC1101_REGL_PKTLEN]) == 0)
		return(5);
	if (radio_verify_register(CC1101_PKTCTRL1, protocol.cc1101_registers[CC1101_REGL_PKTCTRL1]) == 0)
		return(6);
	if (radio_verify_register(CC1101_PKTCTRL0, protocol.cc1101_registers[CC1101_REGL_PKTCTRL0]) == 0)
		return(7);
	if (radio_verify_register(CC1101_FSCTRL1, protocol.cc1101_registers[CC1101_REGL_FSCTRL1]) == 0)
		return(8);
	if (radio_verify_register(CC1101_FSCTRL0, protocol.cc1101_registers[CC1101_REGL_FSCTRL0]) == 0)
		return(9);
	if (radio_verify_register(CC1101_FREQ2, protocol.cc1101_registers[CC1101_REGL_FREQ2]) == 0)
		return(10);
	if (radio_verify_register(CC1101_FREQ1, protocol.cc1101_registers[CC1101_REGL_FREQ1]) == 0)
		return(11);
	if (radio_verify_register(CC1101_FREQ0, protocol.cc1101_registers[CC1101_REGL_FREQ0]) == 0)
		return(12);
	if (radio_verify_register(CC1101_DEVIATN, protocol.cc1101_registers[CC1101_REGL_DEVIATN]) == 0)
		return(13);
	if (radio_verify_register(CC1101_MDMCFG4, protocol.cc1101_registers[CC1101_REGL_MDMCFG4]) == 0)
		return(14);
	if (radio_verify_register(CC1101_MDMCFG3, protocol.cc1101_registers[CC1101_REGL_MDMCFG3]) == 0)
		return(15);
	if (radio_verify_register(CC1101_MDMCFG2, protocol.cc1101_registers[CC1101_REGL_MDMCFG2]) == 0)
		return(16);
	if (radio_verify_register(CC1101_MDMCFG1, protocol.cc1101_registers[CC1101_REGL_MDMCFG1]) == 0)
		return(17);
	if (radio_verify_register(CC1101_MDMCFG0, protocol.cc1101_registers[CC1101_REGL_MDMCFG0]) == 0)
		return(18);
	if (radio_verify_register(CC1101_MCSM2, protocol.cc1101_registers[CC1101_REGL_MCSM2]) == 0)
		return(19);
	if (radio_verify_register(CC1101_MCSM1, protocol.cc1101_registers[CC1101_REGL_MCSM1]) == 0)
		return(20);
	if (radio_verify_register(CC1101_MCSM0, protocol.cc1101_registers[CC1101_REGL_MCSM0]) == 0)
		return(21);
	if (radio_verify_register(CC1101_FOCCFG, protocol.cc1101_registers[CC1101_REGL_FOCCFG]) == 0)
		return(22);
	if (radio_verify_register(CC1101_BSCFG, protocol.cc1101_registers[CC1101_REGL_BSCFG]) == 0)
		return(23);
	if (radio_verify_register(CC1101_AGCCTRL2, protocol.cc1101_registers[CC1101_REGL_AGCCTRL2]) == 0)
		return(24);
	if (radio_verify_register(CC1101_AGCCTRL1, protocol.cc1101_registers[CC1101_REGL_AGCCTRL1]) == 0)
		return(25);
	if (radio_verify_register(CC1101_AGCCTRL0, protocol.cc1101_registers[CC1101_REGL_AGCCTRL0]) == 0)
		return(26);
//   if (cc1101_readRegister(CC1101_IOCFG2,CC1101_CONFIG_REGISTER) !=  protocol.cc1101_registers[CC1101_REGL_IOCFG1])
//      return(27);
//   if (cc1101_readRegister(CC1101_IOCFG2,CC1101_CONFIG_REGISTER) !=  protocol.cc1101_registers[CC1101_REGL_IOCFG1])
//      return(28);
//   if (cc1101_readRegister(CC1101_IOCFG2,CC1101_CONFIG_REGISTER) !=  protocol.cc1101_registers[CC1101_REGL_IOCFG1]);
//      return(29);


   return(0);
}
