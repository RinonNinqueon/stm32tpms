/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */
void main_timers_start(void);
void main_timers_stop(void);
/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define Data_In1_Pin GPIO_PIN_1
#define Data_In1_GPIO_Port GPIOA
#define CSn1_Pin GPIO_PIN_2
#define CSn1_GPIO_Port GPIOA
#define D_C_Pin GPIO_PIN_3
#define D_C_GPIO_Port GPIOA
#define RESn_Pin GPIO_PIN_4
#define RESn_GPIO_Port GPIOA
#define Button0_Pin GPIO_PIN_0
#define Button0_GPIO_Port GPIOB
#define Button1_Pin GPIO_PIN_1
#define Button1_GPIO_Port GPIOB
#define LED1_Pin GPIO_PIN_10
#define LED1_GPIO_Port GPIOB
#define PWR_Pin GPIO_PIN_12
#define PWR_GPIO_Port GPIOB
#define LED0_Pin GPIO_PIN_3
#define LED0_GPIO_Port GPIOB
#define Button2_Pin GPIO_PIN_4
#define Button2_GPIO_Port GPIOB
#define Button3_Pin GPIO_PIN_5
#define Button3_GPIO_Port GPIOB
#define CS0_Pin GPIO_PIN_9
#define CS0_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
