#ifndef	_AT24CXX_H
#define	_AT24CXX_H

/*
  Author:     Suman Kumar D.
  WebSite:    https://github.com/sumancvb
  Version:    1.0.0
*/

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stddef.h>

#include "stm32f1xx_hal.h"

/********************************* Configuration Start *********************************/
#define		_EEPROM_SIZE_KBIT		64       /* 256K (32,768 x 8) */
#define		_EEPROM_I2C				hi2c1
#define		_EEPROM_ADDRESS			0xA0

/* For watchdog timer refresh, required during erase operation */
#if (_EEPROM_USE_IWDG == 1)
#define		_EEPROM_IWDG			hiwdg
#endif

/********************************* Configuration End *********************************/

#if defined(_EEPROM_I2C)
extern I2C_HandleTypeDef _EEPROM_I2C;
#endif
/**
  * @brief  Checks if memory device is ready for communication.
  * @param  none
  * @retval uint8_t
  */
uint8_t at24_isConnected(void);

/**
  * @brief  Write an amount of data in blocking mode to a specific memory address
  * @param  address Internal memory address
  * @param  data Pointer to data buffer
  * @param  len Amount of data to be sent
  * @param  timeout Timeout duration
  * @retval uint8_t status
  */
uint8_t at24_write(uint16_t address, uint8_t *data, size_t lenInBytes, uint32_t timeout);

/**
  * @brief  Read an amount of data in blocking mode to a specific memory address
  * @param  address Internal memory address
  * @param  data Pointer to data buffer
  * @param  len Amount of data to be sent
  * @param  timeout Timeout duration
  * @retval uint8_t status
  */
uint8_t at24_read(uint16_t address, uint8_t *data, size_t lenInBytes, uint32_t timeout);

/**
  * @brief  Erase memory.
  * @note   This requires time in seconds
  * @param  none
  * @retval uint8_t status
  */
uint8_t at24_eraseChip(void);

#ifdef __cplusplus
}
#endif

#endif

/* EOF */
