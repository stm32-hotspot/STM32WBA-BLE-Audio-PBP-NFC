/**
  ******************************************************************************
  * @file    stm32wba65i_discovery_bus_ext.h
  * @author  MCD Application Team
  * @brief   This file contains the common defines and functions prototypes for
  *          the stm32wba65i_discovery_bus_ext.c driver.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef STM32WBA65I_DK1_BUS_EXT_H
#define STM32WBA65I_DK1_BUS_EXT_H

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */


/* Includes ------------------------------------------------------------------*/
#include "stm32wba65i_discovery_conf.h"

#if defined(BSP_USE_CMSIS_OS)
#include "cmsis_os.h"
#endif /* BSP_USE_CMSIS_OS */

/*##################### SPI2 ###################################*/
#define BUS_SPI2_INSTANCE                 SPI2
#define BUS_SPI2_CLOCK_ENABLE()           __HAL_RCC_SPI2_CLK_ENABLE()
#define BUS_SPI2_FORCE_RESET()            __HAL_RCC_SPI2_FORCE_RESET()
#define BUS_SPI2_RELEASE_RESET()          __HAL_RCC_SPI2_RELEASE_RESET()
#define BUS_SPI2_CLOCK_DISABLE()          __HAL_RCC_SPI2_CLK_DISABLE()

#define BUS_SPI2_SCK_GPIO_PORT            GPIOB
#define BUS_SPI2_SCK_PIN                  GPIO_PIN_10                 /* PB.10*/
#define BUS_SPI2_SCK_AF                   GPIO_AF5_SPI2
#define BUS_SPI2_SCK_GPIO_CLK_ENABLE()    __HAL_RCC_GPIOB_CLK_ENABLE()
#define BUS_SPI2_SCK_GPIO_CLK_DISABLE()   __HAL_RCC_GPIOB_CLK_DISABLE()

#define BUS_SPI2_MOSI_GPIO_PORT           GPIOC
#define BUS_SPI2_MOSI_PIN                 GPIO_PIN_3                 /* PC.03 */
#define BUS_SPI2_MOSI_AF                  GPIO_AF5_SPI2
#define BUS_SPI2_MOSI_GPIO_CLK_ENABLE()   __HAL_RCC_GPIOC_CLK_ENABLE()
#define BUS_SPI2_MOSI_GPIO_CLK_DISABLE()  __HAL_RCC_GPIOC_CLK_DISABLE()

#define BUS_SPI2_MISO_GPIO_PORT           GPIOA
#define BUS_SPI2_MISO_PIN                 GPIO_PIN_9                 /* PA.09 */
#define BUS_SPI2_MISO_AF                  GPIO_AF5_SPI2
#define BUS_SPI2_MISO_GPIO_CLK_ENABLE()   __HAL_RCC_GPIOA_CLK_ENABLE()
#define BUS_SPI2_MISO_GPIO_CLK_DISABLE()  __HAL_RCC_GPIOA_CLK_DISABLE()

/* test */
#define BUS_SPI2_TIMEOUT                  ((uint32_t)0x3)


#ifndef BUS_SPI2_BAUDRATE
   #define BUS_SPI2_BAUDRATE  12500000    /* baud rate of SPIn = 12.5 Mbps*/
#endif

/* SPI2 is a limited instance. TSIZE for transfer is limited to 1023 Bytes */
/* Need to split LCD transfer in 2 parts for size > 1023 Bytes */
#define BUS_SPI2_TSIZE_MAX               0x3FF /* 1023 Bytes */
#define BUS_SPI2_TSIZE_DIV2              0x200 /*  512 Bytes */

extern SPI_HandleTypeDef hbus_spi2;

int32_t BSP_SPI2_Init(void);
int32_t BSP_SPI2_DeInit(void);
int32_t BSP_SPI2_SendRecv(uint8_t *pTxData, uint8_t *pRxData, uint16_t Length);

HAL_StatusTypeDef MX_SPI2_Init(SPI_HandleTypeDef* phspi, uint32_t BaudratePrescaler);

#ifdef __cplusplus
}
#endif

#endif /* STM32WBA65I_DK1_BUS_EXT_H */
