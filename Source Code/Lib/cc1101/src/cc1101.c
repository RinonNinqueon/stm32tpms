#include <string.h>

#include "cc1101.h"
#include "stm32f1xx_hal.h"
//#include "schrader_c1100.h"

#define SPI_BUFFER_SIZE		8
//static const uint8_t BUFFER_SIZE = 64;

extern SPI_HandleTypeDef hspi1;

static void cc1101_wait_for_SPI_DMA_TX(void);

static uint8_t status[2];
static uint8_t spi_buffer[SPI_BUFFER_SIZE];

#define     WRITE_BURST         0x40                        //write burst
#define     READ_SINGLE         0x80                        //read single
#define     READ_BURST          0xC0                        //read burst
#define     BYTES_IN_RXFIFO     0x7F                        //byte number in RXfifo

static void cc1101_wait_for_SPI_DMA_TX(void)
{
	while(HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_9) == 0)
	{

	}
}

uint8_t cc1101_SPI_DMA_Ready(void)
{
	return HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_9) == 0 ? 0 : 1;
}

// Drives CSN to LOW and according to the SPI standard,
// CC1101 starts listening to SPI bus
void cc1101_chipSelect() {
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_9, 0);
}

// Drives CSN HIGH and CC1101 ignores the SPI bus
// TODO not quite drives MISO
void cc1101_chipDeselect() {
	HAL_GPIO_WritePin(GPIOB, GPIO_PIN_9, 1);
}

void cc1101_waitMISO(void)
{
//   uint8_t st = 0;

   while(HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_6) > 0)
   {
//	   st++;
   }
}

// writes a byte to a register address
void cc1101_writeRegister(uint8_t addr, uint8_t value) {
	spi_buffer[0] = addr;
	spi_buffer[1] = value;
	cc1101_chipSelect();
	cc1101_waitMISO();
    HAL_SPI_Transmit(&hspi1, spi_buffer, 2, 1);
    cc1101_chipDeselect();
}

// writes a buffer to a register address
void cc1101_writeBurstRegister(uint8_t addr, const uint8_t *buffer, uint8_t num) {
	uint8_t i, temp;
    temp = addr | WRITE_BURST;

    spi_buffer[0] = temp;
    for (i = 0; i < num; i++) {
        spi_buffer[i+1] = buffer[i];
    }
    cc1101_chipSelect();
    cc1101_waitMISO();
    HAL_SPI_Transmit(&hspi1, spi_buffer, num+1, 1);
    cc1101_chipDeselect();
}

// sends a strobe(a command) to CC1101
uint8_t cc1101_strobe(uint8_t strobe) {
	uint8_t reply = 0;
	spi_buffer[0] = strobe;
	cc1101_chipSelect();
	cc1101_waitMISO();
	HAL_SPI_Transmit(&hspi1, spi_buffer, 1, 1);
	HAL_SPI_Receive(&hspi1, spi_buffer, 1, 1);
//    byte reply = spi.transfer(strobe);
    cc1101_chipDeselect();
    reply = spi_buffer[0];
    return reply;
}


// readRegister reads data from register address
uint8_t cc1101_readRegister(uint8_t addr) {
	uint8_t temp, value;
    temp = addr|READ_SINGLE; // bit 7 is set for signe register read
    spi_buffer[0] = temp;

    cc1101_chipSelect();
    cc1101_waitMISO();
    HAL_SPI_Transmit(&hspi1, spi_buffer, 1, 1);
    HAL_SPI_Receive(&hspi1, spi_buffer, 1, 1);
    cc1101_chipDeselect();

    value = spi_buffer[0];
    return value;
}


// readBurstRegister reads burst data from register address
// and stores the data to buffer
/*void cc1101_readBurstRegister(byte addr, byte *buffer, byte num) {
    byte i,temp;
    temp = addr | READ_BURST;
    cc1101_chipSelect();
    waitMiso();
    spi.transfer(temp);
    for(i=0;i<num;i++) {
        buffer[i]=spi.transfer(0);
    }
    cc1101_chipDeselect();
}*/

// readStatus : read status register
uint8_t cc1101_readStatusRegister(uint8_t addr) {
	uint8_t value, temp;
    temp = addr | READ_BURST;
    spi_buffer[0] = temp;

    cc1101_chipSelect();
    cc1101_waitMISO();
    HAL_SPI_Transmit(&hspi1, spi_buffer, 1, 1);
    HAL_SPI_Receive(&hspi1, spi_buffer, 1, 1);
    cc1101_chipDeselect();

    value = spi_buffer[0];

    return value;
}

// writes the register settings which are common to all
// modes this library supports. For the other registers there are
// specific commands
void cc1101_setCommonRegisters()
{
	cc1101_setIDLEstate();
    //writeRegister(CC1101_IOCFG0, 0x01); // Rx report only. This is different than openelec and panstamp lib
    cc1101_writeRegister(CC1101_IOCFG0, 0x06); // Asserts when SyncWord is sent/received
    //
    cc1101_writeRegister(CC1101_FIFOTHR, 0x4F); // The "F" 0b1111 ensures that GDO0 assrets only if a full packet is received
    //
    cc1101_writeRegister(CC1101_MDMCFG3, 0x83);
    cc1101_writeRegister(CC1101_MCSM0, 0x18);
    cc1101_writeRegister(CC1101_FOCCFG, 0x16);
    cc1101_writeRegister(CC1101_AGCCTRL2, 0x43);
    cc1101_writeRegister(CC1101_WORCTRL, 0xFB);
    cc1101_writeRegister(CC1101_FSCAL3, 0xE9);
    cc1101_writeRegister(CC1101_FSCAL2, 0x2A);
    cc1101_writeRegister(CC1101_FSCAL1, 0x00);
    cc1101_writeRegister(CC1101_FSCAL0, 0x1F);
    cc1101_writeRegister(CC1101_TEST2, 0x81);
    cc1101_writeRegister(CC1101_TEST1, 0x35);
    cc1101_writeRegister(CC1101_TEST0, 0x09);
    //
    // max pkt size = 61. Dealing with larger packets is hard
    // and given the higher possibility of crc errors
    // probably not worth the effort. Generally the packets should be as
    // short as possible
    cc1101_writeRegister(CC1101_PKTLEN, MAX_PACKET_LEN); // 0x3D
    cc1101_writeRegister(CC1101_MCSM1,0x30); // CCA enabled TX->IDLE RX->IDLE
}

void cc1101_reset (void) {
	spi_buffer[0] = CC1101_SRES;

	cc1101_chipDeselect();
	HAL_Delay(1);
	cc1101_chipSelect();
	HAL_Delay(1);
	cc1101_chipDeselect();
	HAL_Delay(1);
	cc1101_chipSelect();

	cc1101_waitMISO();
    HAL_SPI_Transmit(&hspi1, spi_buffer, 1, 1);
    cc1101_waitMISO();

    cc1101_chipDeselect();
}

// CC1101 pin & registers initialization
uint8_t cc1101_begin(const uint32_t freq) {
	cc1101_reset();
	HAL_Delay(1);
    // Check the version of the Chip as reported by the chip itself
    // Should be 20 and this guves us a way to check if the CC1101 is
    // indeeed wireed corretly
    uint8_t version = cc1101_readStatusRegister(CC1101_VERSION);
    // CC1101 is not present or the wiring/pins is wrong
    if (version < 20)
    	return 0;
    //
    // do not comment the following function calls.
    // Every function sets multipurpose registers. some registers
    // will not be set and the library will not work.
    cc1101_setCommonRegisters();
    cc1101_disableWhitening();
    cc1101_setFrequency(freq);
    cc1101_setBaudrate19200bps();
    cc1101_optimizeSensitivity();
    cc1101_setPower10dbm();
    cc1101_disableAddressCheck();

    cc1101_writeRegister(CC1101_MDMCFG1, 0x21);
    return 1;
}

uint8_t cc1101_sendPacketSlowMCU(const uint8_t *txBuffer,uint8_t size) {
    if (txBuffer==NULL || size==0) {
        return 0;
    }
    if (size>MAX_PACKET_LEN) {
        size=MAX_PACKET_LEN;
    }
    uint8_t txbytes = cc1101_readStatusRegister(CC1101_TXBYTES); // contains Bit:8 FIFO_UNDERFLOW + other bytes FIFO bytes
    if (txbytes!=0 || cc1101_getState()!=1 ) {
    	cc1101_setIDLEstate();
        cc1101_strobe(CC1101_SFTX);
        cc1101_strobe(CC1101_SFRX);
        cc1101_setRXstate();
    }
    cc1101_writeRegister(CC1101_TXFIFO, size);
    cc1101_writeBurstRegister(CC1101_TXFIFO, txBuffer, size); //write data to send

    HAL_Delay(1);

    cc1101_strobe(CC1101_STX);
    uint8_t state = cc1101_getState();
    // We poll the state of the chip (state byte)
    // until state==IDLE_STATE==0
    // note that due to library setting the chip return to IDLE after TX
    if (state==1) {
        // high RSSI
        // NOTE leaves the payload in the packet
        // No IDLE strobe here, we have potentially an incoming packet.
        return 0;
    } else  {
        while(1) {
            state = cc1101_getState();
            if (state==0) break;
        }
    }
    cc1101_setIDLEstate();
    cc1101_strobe(CC1101_SFTX);
    cc1101_setRXstate();
    return 1;
}

// Expects a char buffer terminated with 0
uint8_t cc1101_sendPacket_msg(const char* msg) {
    size_t msglen = strlen(msg);
    return cc1101_sendPacket((const uint8_t*)msg, (uint8_t)msglen, 0);
}

// Sends the SRX strobe (if needed) and waits until the state actually goes RX
// flushes FIFOs if needed
void cc1101_setRXstate(void) {
    while(1) {
    	uint8_t state=cc1101_getState();
        if      (state==0b001) break; // RX state = 1 SWRS061I doc page 31
        else if (state==0b110) cc1101_strobe(CC1101_SFRX);
        else if (state==0b111) cc1101_strobe(CC1101_SFTX);
        cc1101_strobe(CC1101_SRX);
    }
}

// getPacket read sdata received from RXfifo. Assumes (1 byte PacketLength) + (payload) + (2bytes CRCok, RSSI, LQI)
// requires a buffer with 64 bytes to store the data (max payload = 61)
uint8_t cc1101_getPacket(uint8_t *rxBuffer) {
	uint8_t state = cc1101_getState();
    if (state==1) { // RX
        return 0;
    }
    uint8_t rxbytes = cc1101_readStatusRegister(CC1101_RXBYTES);
    rxbytes = rxbytes & BYTES_IN_RXFIFO;
    uint8_t size=0;
    if(rxbytes) {
        size=cc1101_readRegister(CC1101_RXFIFO);
        if (size>0 && size<=MAX_PACKET_LEN) {
            if ( (size+3)<=rxbytes ) { // TODO
            	cc1101_readBurstRegister(CC1101_RXFIFO, rxBuffer, size);
                cc1101_readBurstRegister(CC1101_RXFIFO, status, 2);
                uint8_t rem=rxbytes-(size+3);
                if (rem>0) {

                }
            } else {
                size=0;
            }
        } else {
            size=0;
        }
    }
    cc1101_setIDLEstate();
    cc1101_strobe(CC1101_SFRX);
    cc1101_setRXstate();
    if (size==0) memset(status,0,2); // sets the crc to be wrong and clears old LQI RSSI values
    return size;
}

// settings from RF studio. This is the defauklt
void cc1101_optimizeSensitivity() {
	cc1101_setIDLEstate();
	cc1101_writeRegister(CC1101_FSCTRL1, 0x06);
	cc1101_writeRegister(CC1101_MDMCFG2, 0x88); //2-FSK Manchester // 0b0-001-0-111 OptSensit-GFSK-MATCHESTER-32bitSyncWord+CarrSense
	cc1101_setRXstate();
}

// the examples do not use this setting, sensitivity is more importand than 1-2mA
void cc1101_optimizeCurrent() {
	cc1101_setIDLEstate();
	cc1101_writeRegister(CC1101_FSCTRL1, 0x08);
	cc1101_writeRegister(CC1101_MDMCFG2, 0x88); // 0b1-001-0-111  OptCurrent-GFSK-MATCHESTER-32bitSyncWord+CarrSense
}

void cc1101_disableAddressCheck() {
	cc1101_setIDLEstate();
    // two status bytes will be appended to the payload + no address check
	cc1101_writeRegister(CC1101_PKTCTRL1,0);
}

void cc1101_enableAddressCheck(uint8_t addr) {
	cc1101_setIDLEstate();
	cc1101_writeRegister(CC1101_ADDR, addr);
    // two status bytes will be appended to the payload + address check
	cc1101_writeRegister(CC1101_PKTCTRL1, CC1101_PKTCTRL1_DEFAULT_VAL+1);
}

void cc1101_enableAddressCheckBcast(uint8_t addr) {
	cc1101_setIDLEstate();
	cc1101_writeRegister(CC1101_ADDR, addr);
    // two status bytes will be appended to the payload + address check + accept 0 address
	cc1101_writeRegister(CC1101_PKTCTRL1, CC1101_PKTCTRL1_DEFAULT_VAL+2);
}

void cc1101_setBaudrate4800bps() {
	cc1101_setIDLEstate();
	cc1101_writeRegister(CC1101_MDMCFG4, 0xC7);
	cc1101_writeRegister(CC1101_DEVIATN, 0x40);
}

void cc1101_setBaudrate38000bps() {
	cc1101_setIDLEstate();
	cc1101_writeRegister(CC1101_MDMCFG4, 0xCA);
	cc1101_writeRegister(CC1101_DEVIATN, 0x35);
}

void cc1101_setBaudrate9600bps() {
	cc1101_setIDLEstate();
	cc1101_writeRegister(CC1101_MDMCFG4, 0x88);
	cc1101_writeRegister(CC1101_DEVIATN, 0x40);
}

void cc1101_setBaudrate19200bps() {
	cc1101_setIDLEstate();
	cc1101_writeRegister(CC1101_MDMCFG4, 0x89);
	cc1101_writeRegister(CC1101_DEVIATN, 0x40);
}


void cc1101_setBaudrate(const uint16_t baudrate) {
    if (baudrate >= 10000)
    	cc1101_setBaudrate38000bps();
    else
    	cc1101_setBaudrate4800bps();
}

// 10mW
void cc1101_setPower10dbm() {
    //setIDLEstate();
	cc1101_writeRegister(CC1101_PATABLE, 0xC5);
}

// 3.2mW
void cc1101_setPower5dbm() {
    //setIDLEstate();
	cc1101_writeRegister(CC1101_PATABLE, 0x86);
}

// 1mW
void cc1101_setPower0dbm() {
    //setIDLEstate();
	cc1101_writeRegister(CC1101_PATABLE, 0x50);
}

// reports the signal strength of the last received packet in dBm
// it is always a negative number and can be -30 to -100 dbm sometimes even less.
int16_t cc1101_getRSSIdbm() {
    // from TI app note
    uint8_t rssi_dec = status[0];
    int16_t rssi_dBm;
    // uint8_t rssi_offset = 74;
    const int16_t rssi_offset = 74;
    if (rssi_dec >= 128) {
        rssi_dBm = (int16_t)((int16_t)(rssi_dec - 256) / 2) - rssi_offset;
    } else {
        rssi_dBm = (rssi_dec / 2) - rssi_offset;
    }
    return rssi_dBm;
}

// reports if the last packet has correct CRC
uint8_t cc1101_crcok() {
    return status[1]>>7 ? 1 : 0;
}

// reports how easily the last packet is demodulated (is read)
uint8_t cc1101_getLQI() {
    return status[1] & 0b01111111;
    // return 0x3F - status[1]&0b01111111;;
}

void cc1101_setIDLEstate() {
	cc1101_strobe(CC1101_SIDLE);
    while (cc1101_getState()!=0); // wait until state is IDLE(=0)
}

// Put CC1101 into power-down state.
void cc1101_setPowerDownState() {
	cc1101_setIDLEstate();
	cc1101_strobe(CC1101_SFRX); // Flush RX buffer
	cc1101_strobe(CC1101_SFTX); // Flush TX buffer
    // Enter Power-down state
	cc1101_strobe(CC1101_SPWD);
}

void cc1101_enableWhitening() {
	cc1101_setIDLEstate();
	cc1101_writeRegister(CC1101_PKTCTRL0, 0x41); // WHITE_DATA=1 PKT_FORMAT=0(normal) CRC_EN=1 LENGTH_CONFIG=1(var len)
}

void cc1101_disableWhitening() {
	cc1101_setIDLEstate();
	cc1101_writeRegister(CC1101_PKTCTRL0, 0x01); // WHITE_DATA=0 PKT_FORMAT=0(normal) CRC_EN=1 LENGTH_CONFIG=1(var len)
}

void cc1101_whitening(const uint8_t w) {
    if (w)
    	cc1101_enableWhitening();
    else
    	cc1101_enableWhitening();
}

// return the state of the chip SWRS061I page 31
uint8_t cc1101_getState() { // we read 2 times due to errata note
	uint8_t old_state=cc1101_strobe(CC1101_SNOP);
    while(1) {
    	uint8_t state = cc1101_strobe(CC1101_SNOP);
        if (state==old_state) {
            return (state>>4)&0b00111;
        }
        old_state=state;
    }
}

// calculate the value that is written to the register for settings the base frequency
// that the CC1101 should use for sending/receiving over the air.
void cc1101_setFrequency(const uint32_t freq) {
    // We use uint64_t as the <<16 overflows uint32_t
    // however the division with 26000000 allows the final
    // result to be uint32 again
    uint32_t reg_freq = ((uint64_t)freq<<16) / CC1101_CRYSTAL_FREQUENCY;
    //
    // this is split into 3 bytes that are written to 3 different registers on the CC1101
    uint8_t FREQ2 = (reg_freq>>16) & 0xFF;   // high byte, bits 7..6 are always 0 for this register
    uint8_t FREQ1 = (reg_freq>>8) & 0xFF;    // middle byte
    uint8_t FREQ0 = reg_freq & 0xFF;         // low byte
    cc1101_setIDLEstate();
    cc1101_writeRegister(CC1101_CHANNR, 0);
    cc1101_writeRegister(CC1101_FREQ2, FREQ2);
    cc1101_writeRegister(CC1101_FREQ1, FREQ1);
    cc1101_writeRegister(CC1101_FREQ0, FREQ0);
}

void cc1101_setSyncWord(uint8_t sync0, uint8_t sync1) {
	cc1101_setIDLEstate();
	cc1101_writeRegister(CC1101_SYNC0, sync0);
	cc1101_writeRegister(CC1101_SYNC1, sync1);
}

void cc1101_setSyncWord10(uint8_t sync1, uint8_t sync0) {
	cc1101_setIDLEstate();
	cc1101_writeRegister(CC1101_SYNC1, sync1);
	cc1101_writeRegister(CC1101_SYNC0, sync0);
}

void cc1101_setMaxPktSize(uint8_t size) {
	cc1101_setIDLEstate();
    if (size<1) size=1;
    if (size>MAX_PACKET_LEN) size=MAX_PACKET_LEN;
    cc1101_writeRegister(CC1101_PKTLEN, size);
}

void cc1101_wor(uint16_t timeout) {
    if (timeout<15) timeout=15; // CC1101 has an ERRATA note we should not WOR for less than 15ms
    const uint16_t maxtimeout=750ul*0xffff/(CC1101_CRYSTAL_FREQUENCY/1000);
    // timeout<=1890msec for 26Mhz crystal.
    if (timeout>maxtimeout) timeout=maxtimeout;
    //
    // RC_CAL=1 probably is the RC counting event0 event1
    // 0x78 EVENT1=7 ((1.333ms) 0x38-> EVENT1=3(346.15us) for 1sec WoR mean current difference is 2-4uA
    // which is very small so 7 is the safest. TI APP NOTE gives example
    // with event1=3 however the crystal must is known brand with known startup time ?
    // 0x58 is probably very good 0.667 – 0.692 ms. I suppose most crustals can do this ?
    // manual says that CHP_RDYn asserts in 150us but this depends on crystal type (or quality ?)
    // we choose 7 to be sure
    cc1101_writeRegister(CC1101_WORCTRL,  0x78); // wor_res=0 EVENT1=7 (1.333ms)
    //
    // 12.5% duty cycle but with LOW RSSI just reuturn to SLEEP (because RX_TIME_RSSI=1)
    // so the actual power consumption will be very small unless of course the peer
    // activates the module constantly
    cc1101_writeRegister(CC1101_MCSM2,   0b11000);
    //
    cc1101_writeRegister(CC1101_MCSM0,  0x38); // autocal every 4th time from rx/tx to idle
    //
    uint16_t evt01=timeout*(CC1101_CRYSTAL_FREQUENCY/1000)/750;
    cc1101_writeRegister(CC1101_WOREVT0, evt01 & 0xff);
    cc1101_writeRegister(CC1101_WOREVT1, evt01>>8);
    // 750*0x876A/26000000.0 =~ 1.0000 sec
    cc1101_strobe(CC1101_SWOR);
}

void cc1101_wor2rx() {
	cc1101_writeRegister(CC1101_WORCTRL,0xFB);
	cc1101_writeRegister(CC1101_MCSM2, 0x07);
	cc1101_writeRegister(CC1101_MCSM0, 0x18);
    //cc1101_writeRegister(CC1101_IOCFG0, 0x01); // Rx report only. This is different than openelec and panstamp lib
	cc1101_writeRegister(CC1101_WOREVT0, 0x6B); // probably not needed
	cc1101_writeRegister(CC1101_WOREVT1, 0x87); // probably not needed
}

uint8_t cc1101_sendPacket(const uint8_t *txBuffer, uint8_t size, const uint32_t duration) {
    if (txBuffer==NULL || size==0) {
        return 0;
    }
    if (size>MAX_PACKET_LEN) {
        size=MAX_PACKET_LEN;
    }
    cc1101_setIDLEstate();
    cc1101_strobe(CC1101_SFTX);
    cc1101_strobe(CC1101_SFRX);

    HAL_Delay(1);
    cc1101_strobe(CC1101_STX);
    uint8_t state = cc1101_getState();
    // CC1101_RF lib has register IOCFG0==0x01 which is good for RX
    // but does not give TX info. So we poll the state of the chip (state byte)
    // until state=IDLE_STATE=0
    // note that due to library setting the chip return to IDLE after TX
    if (state==1) {
        // high RSSI
        // No IDLE strobe here, we have potentially an incoming packet.
        return 0;
    } else  {
        cc1101_writeRegister(CC1101_TXFIFO, size); // write the size of the packet
        cc1101_writeBurstRegister(CC1101_TXFIFO, txBuffer, size); // write the packet data to txbuffer
        HAL_Delay(1);
        //
        while(1) {
            state = cc1101_getState();
            if (state==0) break; // we wait for IDLE state
        }
    }
    cc1101_setIDLEstate();
    cc1101_strobe(CC1101_SFTX);
//    cc1101_setRXstate();
    return 1;
}

void getExpMant(float target, uint16_t mantOffset, uint8_t divExp, uint8_t expMax, uint8_t exp, uint8_t mant) {
  // get table origin point (exp = 0, mant = 0)
  float origin = (mantOffset * CC1101_CRYSTAL_FREQUENCY * 1000000.0f)/((uint32_t)1 << divExp);

  // iterate over possible exponent values
  for(int8_t e = expMax; e >= 0; e--) {
    // get table column start value (exp = e, mant = 0);
    float intervalStart = ((uint32_t)1 << e) * origin;

    // check if target value is in this column
    if(target >= intervalStart) {
      // save exponent value
      exp = e;

      // calculate size of step between table rows
      float stepSize = intervalStart/(float)mantOffset;

      // get target point position (exp = e, mant = m)
      mant = ((target - intervalStart) / stepSize);

      // we only need the first match, terminate
      return;
    }
  }
}

// END //
