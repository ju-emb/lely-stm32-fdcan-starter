/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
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
#include "stm32g0xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include "jg_uart.h"
#include "usart_Cmd_Handler.h"
#include "version.h"
#include "io.h"
#include "ZD24C08A_EEPROM.h"
#include "device_config.h"
#include "sdev_io_4in_4out.h"
#include <lely_node.h>
#include "canopen_app.h"


/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */
extern jg_uart_t jg_uart1;
extern uint8_t debug_Level;
extern uint8_t print_Outputs;
extern uint8_t print_Inputs;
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

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define Can_ShtDwn_Pin GPIO_PIN_0
#define Can_ShtDwn_GPIO_Port GPIOA
#define DI_01_Pin GPIO_PIN_0
#define DI_01_GPIO_Port GPIOB
#define DI_02_Pin GPIO_PIN_1
#define DI_02_GPIO_Port GPIOB
#define DI_04_Pin GPIO_PIN_2
#define DI_04_GPIO_Port GPIOB
#define DO_04_Pin GPIO_PIN_8
#define DO_04_GPIO_Port GPIOA
#define DIn_En_Pin GPIO_PIN_6
#define DIn_En_GPIO_Port GPIOC
#define DO_01_Pin GPIO_PIN_15
#define DO_01_GPIO_Port GPIOA
#define DI_03_Pin GPIO_PIN_3
#define DI_03_GPIO_Port GPIOB
#define DO_02_Pin GPIO_PIN_4
#define DO_02_GPIO_Port GPIOB
#define DO_03_Pin GPIO_PIN_5
#define DO_03_GPIO_Port GPIOB
#define U1_TX_Pin GPIO_PIN_6
#define U1_TX_GPIO_Port GPIOB
#define U1_RX_Pin GPIO_PIN_7
#define U1_RX_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */
void JG_Error_Handler(char *file, int line);
/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
