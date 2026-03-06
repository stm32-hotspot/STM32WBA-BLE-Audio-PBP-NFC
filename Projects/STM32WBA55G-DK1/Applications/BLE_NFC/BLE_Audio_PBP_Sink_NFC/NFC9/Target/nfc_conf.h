/**
  ******************************************************************************
  * @file           : nfc_conf.h
  * @brief          : This file contains definitions for the NFC6/8 components bus interfaces
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __NFC0XA1_CONF_H__
#define __NFC0XA1_CONF_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32wbaxx_hal.h"
#include "stm32wba55g_discovery_bus.h"
#include "stm32wba55g_discovery_errno.h"
#include "stm32wbaxx_hal_exti.h"
#include "RTE_Components.h"
//#include "st25r3916_irq.h"
#include "timer.h"
#include "rfal_defConfig.h"

#define TEST               0
#define TEST_LINE          EXTI2_IRQn

#define TEST_RFAL_DEFAULT

#define TESTED_VAR_OK_BMP

//#define LED_FIELD_Pin 1         /*!< Enable usage of led field pin on the platform      */
//#define LED_FIELD_GPIO_Port 1   /*!< Enable usage of led field port on the platform     */
//#define USE_LOGGER 1

#define NFC09A1_LED1_PIN_CLK_ENABLE()     __HAL_RCC_GPIOA_CLK_ENABLE()
#define NFC09A1_LED2_PIN_CLK_ENABLE()     __HAL_RCC_GPIOA_CLK_ENABLE()
#define NFC09A1_LED3_PIN_CLK_ENABLE()     __HAL_RCC_GPIOA_CLK_ENABLE()
#define NFC09A1_LED4_PIN_CLK_ENABLE()     __HAL_RCC_GPIOA_CLK_ENABLE()
#define NFC09A1_LED5_PIN_CLK_ENABLE()     __HAL_RCC_GPIOA_CLK_ENABLE()
#define NFC09A1_LED6_PIN_CLK_ENABLE()     __HAL_RCC_GPIOA_CLK_ENABLE()
#define NFC09A1_LED1_PIN                  GPIO_PIN_1
#define NFC09A1_LED1_PIN_PORT             GPIOA
#define NFC09A1_LED2_PIN                  GPIO_PIN_1 /* LED2 is in conflict with SPI2 NSS pin */
#define NFC09A1_LED2_PIN_PORT             GPIOA
#define NFC09A1_LED3_PIN                  GPIO_PIN_1 /* LED3 is in conflict with SPI2 MISO pin */
#define NFC09A1_LED3_PIN_PORT             GPIOA
#define NFC09A1_LED4_PIN                  GPIO_PIN_12
#define NFC09A1_LED4_PIN_PORT             GPIOA
#define NFC09A1_LED5_PIN                  GPIO_PIN_10
#define NFC09A1_LED5_PIN_PORT             GPIOA
#define NFC09A1_LED6_PIN                  GPIO_PIN_15
#define NFC09A1_LED6_PIN_PORT             GPIOA

#define PLATFORM_LED_RX_PIN              GPIO_PIN_15
#define PLATFORM_LED_RX_PORT             GPIOA

#define NFC09A1_ALLLED_GPIO_CLK_ENABLE() {NFC09A1_LED1_PIN_CLK_ENABLE();NFC09A1_LED2_PIN_CLK_ENABLE();NFC09A1_LED3_PIN_CLK_ENABLE();NFC09A1_LED4_PIN_CLK_ENABLE();NFC09A1_LED5_PIN_CLK_ENABLE();NFC09A1_LED6_PIN_CLK_ENABLE();}
#define NFC09A1_NFCTAG_INSTANCE         (0)
#define NFC09A1_NFCTAG_GPO_PRIORITY     (0)

#ifdef LED_FIELD_Pin
/* Case of ST25R3916 */
#define PLATFORM_LED_FIELD_PIN       GPIO_PIN_1         /*!< GPIO pin used as field LED                        */
#endif

#ifdef LED_FIELD_GPIO_Port
/* Case of ST25R3916 */
#define PLATFORM_LED_FIELD_PORT       GPIOA    /*!< GPIO port used as field LED                       */
#endif

#define PLATFORM_LED_FIELD_PIN        GPIO_PIN_1         /*!< GPIO pin used as field LED                        */
#define PLATFORM_LED_FIELD_PORT       GPIOA    /*!< GPIO port used as field LED                       */

/* Case of ST25R3916 */
#define PLATFORM_LED_A_PIN           NFC09A1_LED1_PIN         /*!< GPIO pin used for LED A    */
#define PLATFORM_LED_A_PORT          NFC09A1_LED1_PIN_PORT    /*!< GPIO port used for LED A   */
#define PLATFORM_LED_B_PIN           NFC09A1_LED1_PIN         /*!< GPIO pin used for LED B    */
#define PLATFORM_LED_B_PORT          NFC09A1_LED1_PIN_PORT    /*!< GPIO port used for LED B   */
#define PLATFORM_LED_F_PIN           NFC09A1_LED5_PIN        /*!< GPIO pin used for LED F    */
#define PLATFORM_LED_F_PORT          NFC09A1_LED5_PIN_PORT    /*!< GPIO port used for LED F   */
#define PLATFORM_LED_V_PIN           NFC09A1_LED1_PIN        /*!< GPIO pin used for LED V    */
#define PLATFORM_LED_V_PORT          NFC09A1_LED1_PIN_PORT    /*!< GPIO port used for LED V   */
#define PLATFORM_LED_AP2P_PIN        NFC09A1_LED1_PIN         /*!< GPIO pin used for LED AP2P */
#define PLATFORM_LED_AP2P_PORT       NFC09A1_LED1_PIN_PORT    /*!< GPIO port used for LED AP2P*/

#define BUS_SPI3_NSS_GPIO_PIN           GPIO_PIN_5
#define BUS_SPI3_NSS_GPIO_PORT          GPIOA
#define BUS_SPI3_IRQ_GPIO_PIN           GPIO_PIN_2
#define BUS_SPI3_IRQ_GPIO_PORT          GPIOA

/* Exported constants --------------------------------------------------------*/
/** @defgroup PTD_Platform_Exported_Constants
 *  @{
 */
#define ST25R_SS_PIN             BUS_SPI3_NSS_GPIO_PIN    /*!< GPIO pin used for ST25R SPI SS                */
#define ST25R_SS_PORT            BUS_SPI3_NSS_GPIO_PORT   /*!< GPIO port used for ST25R SPI SS port          */

#define ST25R_INT_PIN            BUS_SPI3_IRQ_GPIO_PIN    /*!< GPIO pin used for ST25R IRQ                   */
#define ST25R_INT_PORT           BUS_SPI3_IRQ_GPIO_PORT   /*!< GPIO port used for ST25R IRQ port             */

#define ST25R_RESET_PIN          GPIO_PIN_15              /*!< GPIO pin used for ST25R Reset                     */
#define ST25R_RESET_PORT         GPIOB                    /*!< GPIO port used for ST25R Reset                    */

#define IRQ_ST25R_EXTI_IRQn      EXTI2_IRQn

#define USR_INT_LINE                   H_EXTI_2
#define USR_INT_LINE_NUM               EXTI_LINE_2
#define BSP_NFC0XCOMM_Init             BSP_SPI3_Init
#define BSP_NFC0XCOMM_IRQ_Callback     BSP_SPI3_IRQ_Callback

void BSP_SPI3_IRQ_Callback(void);
/**
  * @}
  */

/**
  * @}
  */

/*
******************************************************************************
* GLOBAL VARIABLES
******************************************************************************
*/

/* Exported variables --------------------------------------------------------*/
extern SPI_HandleTypeDef hbus_spi3;

extern uint8_t globalCommProtectCnt;
extern  EXTI_HandleTypeDef H_EXTI_2;
/* Exported functions ------------------------------------------------------- */
int32_t BSP_NFC0XCOMM_SendRecv(const uint8_t * const pTxData, uint8_t * const pRxData, uint16_t Length);

int32_t BSP_NFC0XCOMM_Init(void);

#define  COMM_HANDLE                                     hbus_spi3

void MX_NFC9_PollingTagDetect_Process(void);
void MX_NFC9_PollingDemo_Init(void);

void _Error_Handler(char * file, int line);

#ifdef __cplusplus
}
#endif

#endif /* __NFC0XA1_CONF_H__*/

