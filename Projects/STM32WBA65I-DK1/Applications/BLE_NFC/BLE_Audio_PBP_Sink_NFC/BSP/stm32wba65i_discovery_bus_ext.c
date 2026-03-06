/**
  ******************************************************************************
  * @file    stm32wba65i_discovery_bus_ext.c
  * @author  MCD Application Team
  * @brief   This file is an extension of the stm32wba65i_discovery_bus.c file
  *          to add support for SPI2 BSP functions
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

/* Includes ------------------------------------------------------------------*/
#include "stm32wba65i_discovery_bus_ext.h"
#include "stm32wba65i_discovery_errno.h"
#include "main.h"

SPI_HandleTypeDef hbus_spi2;

static void SPI2_MspInit(SPI_HandleTypeDef* hspi);
static void SPI2_MspDeInit(SPI_HandleTypeDef* hspi);
static uint32_t SPI_GetPrescaler( uint32_t clk_src_hz, uint32_t baudfreq_mbps );


/**
  * @brief  Initializes SPI HAL.
  * @retval BSP status
  */
int32_t BSP_SPI2_Init(void)
{
  int32_t ret = BSP_ERROR_NONE;

  hbus_spi2.Instance  = BUS_SPI2_INSTANCE;

  if (HAL_SPI_GetState(&hbus_spi2) == HAL_SPI_STATE_RESET)
  {
    /* Init the SPI Msp */
    SPI2_MspInit(&hbus_spi2);

    /* Init the SPI */
    if (MX_SPI2_Init(&hbus_spi2, SPI_GetPrescaler( HAL_RCC_GetPCLK1Freq(), BUS_SPI2_BAUDRATE)) != HAL_OK)
    {
      ret = BSP_ERROR_BUS_FAILURE;
    }
  }

  return ret;
}

/**
  * @brief  DeInitializes SPI HAL.
  * @retval BSP status
  */
int32_t BSP_SPI2_DeInit(void)
{
  int32_t ret  = BSP_ERROR_NONE;

  SPI2_MspDeInit(&hbus_spi2);

  /* DeInit the SPI*/
  if(HAL_SPI_DeInit(&hbus_spi2) == HAL_OK)
  {
    ret = BSP_ERROR_BUS_FAILURE;
  }

  return ret;
}

/**
  * @brief  Initializes MX SPI2 HAL.
  * @param  phspi             SPI handler
  * @param  BaudratePrescaler prsecaler to set for SPI baudrate
  * @retval HAL status
  */
__weak HAL_StatusTypeDef MX_SPI2_Init(SPI_HandleTypeDef* phspi, uint32_t BaudratePrescaler)
{
  HAL_StatusTypeDef ret = HAL_OK;

  phspi->Init.Mode                    = SPI_MODE_MASTER;
  phspi->Init.Direction               = SPI_DIRECTION_2LINES;
  phspi->Init.DataSize                = SPI_DATASIZE_8BIT;
  phspi->Init.CLKPolarity             = SPI_POLARITY_LOW;
  phspi->Init.CLKPhase                = SPI_PHASE_1EDGE;
  phspi->Init.NSS                     = SPI_NSS_SOFT;
  phspi->Init.BaudRatePrescaler       = SPI_BAUDRATEPRESCALER_8;
  phspi->Init.FirstBit                = SPI_FIRSTBIT_MSB;
  phspi->Init.TIMode                  = SPI_TIMODE_DISABLE;
  phspi->Init.CRCCalculation          = SPI_CRCCALCULATION_DISABLE;
  phspi->Init.CRCPolynomial           = 7;
  phspi->Init.NSSPMode                = SPI_NSS_PULSE_DISABLE;
  phspi->Init.NSSPolarity             = SPI_NSS_POLARITY_LOW;
  phspi->Init.FifoThreshold           = SPI_FIFO_THRESHOLD_01DATA;
  phspi->Init.MasterSSIdleness        = SPI_MASTER_SS_IDLENESS_00CYCLE;
  phspi->Init.MasterInterDataIdleness = SPI_MASTER_INTERDATA_IDLENESS_00CYCLE;
  phspi->Init.MasterReceiverAutoSusp  = SPI_MASTER_RX_AUTOSUSP_DISABLE;
  phspi->Init.MasterKeepIOState       = SPI_MASTER_KEEP_IO_STATE_DISABLE;
  phspi->Init.IOSwap                  = SPI_IO_SWAP_DISABLE;
  phspi->Init.ReadyMasterManagement   = SPI_RDY_MASTER_MANAGEMENT_INTERNALLY;
  phspi->Init.ReadyPolarity           = SPI_RDY_POLARITY_HIGH;

  if(HAL_SPI_Init(phspi) != HAL_OK)
  {
    ret = HAL_ERROR;
  }

  return ret;
}

/**
  * @brief  Write Data through SPI BUS.
  * @param  pData  Pointer to data buffer to send
  * @param  Length Length of data in byte
  * @retval BSP status
  */
int32_t BSP_SPI2_Send(uint8_t *pData, uint16_t Length)
{
  int32_t ret = BSP_ERROR_NONE;
  int16_t remaining_length = Length;

  if (IS_SPI_LIMITED_INSTANCE(hbus_spi2.Instance))
  {
    while (( remaining_length > BUS_SPI2_TSIZE_MAX) && (ret == BSP_ERROR_NONE))
    {
      if(HAL_SPI_Transmit(&hbus_spi2, pData, BUS_SPI2_TSIZE_MAX, BUS_SPI2_TIMEOUT) == HAL_OK)
      {
        ret = BSP_ERROR_NONE;
      }
      else
      {
        ret = BSP_ERROR_UNKNOWN_FAILURE;
      }
      remaining_length = remaining_length - BUS_SPI2_TSIZE_MAX;
      pData += BUS_SPI2_TSIZE_MAX;
    }
    if ((ret == BSP_ERROR_NONE) && (HAL_SPI_Transmit(&hbus_spi2, pData, remaining_length, BUS_SPI2_TIMEOUT) == HAL_OK))
    {
      ret = BSP_ERROR_NONE;
    }
    else
    {
      ret = BSP_ERROR_UNKNOWN_FAILURE;
    }
  }
  else
  {
    if(HAL_SPI_Transmit(&hbus_spi2, pData, Length, BUS_SPI2_TIMEOUT) == HAL_OK)
    {
      ret = BSP_ERROR_NONE;
    }
  }
  return ret;
}

/**
  * @brief  Receive Data from SPI BUS
  * @param  pData  Pointer to data buffer to receive
  * @param  Length Length of data in byte
  * @retval BSP status
  */
int32_t  BSP_SPI2_Recv(uint8_t *pData, uint16_t Length)
{
  int32_t ret = BSP_ERROR_NONE;
  int32_t remaining_length = Length;

  if (IS_SPI_LIMITED_INSTANCE(hbus_spi2.Instance))
  {
    while (( remaining_length > BUS_SPI2_TSIZE_MAX) && (ret == BSP_ERROR_NONE))
    {
      if(HAL_SPI_Receive(&hbus_spi2, pData, BUS_SPI2_TSIZE_MAX, BUS_SPI2_TIMEOUT) == HAL_OK)
      {
        ret = BSP_ERROR_NONE;
      }
      else
      {
        ret = BSP_ERROR_UNKNOWN_FAILURE;
      }
      remaining_length = remaining_length - BUS_SPI2_TSIZE_MAX;
      pData += BUS_SPI2_TSIZE_MAX;
    }
    if ((ret == BSP_ERROR_NONE) && (HAL_SPI_Receive(&hbus_spi2, pData, remaining_length, BUS_SPI2_TIMEOUT) == HAL_OK))
    {
      ret = BSP_ERROR_NONE;
    }
    else
    {
      ret = BSP_ERROR_UNKNOWN_FAILURE;
    }
  }
  else
  {
    if(HAL_SPI_Receive(&hbus_spi2, pData, Length, BUS_SPI2_TIMEOUT) == HAL_OK)
    {
      ret = BSP_ERROR_NONE;
    }
  }
  return ret;
}

/**
  * @brief  Send and Receive data to/from SPI BUS (Full duplex)
  * @param  pTxData  Pointer to data buffer to send
  * @param  pRxData  Pointer to data buffer to receive
  * @param  Length   Length of data in byte
  * @retval BSP status
  */
int32_t BSP_SPI2_SendRecv(uint8_t *pTxData, uint8_t *pRxData, uint16_t Length)
{
  int32_t ret = BSP_ERROR_UNKNOWN_FAILURE;

  if(HAL_SPI_TransmitReceive(&hbus_spi2, pTxData, pRxData, Length, BUS_SPI2_TIMEOUT) == HAL_OK)
  {
    ret = BSP_ERROR_NONE;
  }

  return ret;
}

/**
  * @brief  Initializes SPI MSP.
  * @param  hspi  SPI handler
  * @retval None
  */
static void SPI2_MspInit(SPI_HandleTypeDef* hspi)
{
  GPIO_InitTypeDef   GPIO_InitStructure;
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /* Prevent unused argument(s) compilation warning */
  UNUSED(hspi);

  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_SPI2;
  PeriphClkInit.Spi2ClockSelection = RCC_SPI2CLKSOURCE_PCLK1;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }

  /* enable SCK GPIO clock */
  BUS_SPI2_SCK_GPIO_CLK_ENABLE();

  /* Enable MOSI GPIO clock */
  BUS_SPI2_MOSI_GPIO_CLK_ENABLE();

  /* Enable MISO GPIO clock */
  BUS_SPI2_MISO_GPIO_CLK_ENABLE();

  /* configure SPIx SCK, MOSI */
  GPIO_InitStructure.Pin       = BUS_SPI2_SCK_PIN;
  GPIO_InitStructure.Mode      = GPIO_MODE_AF_PP;
  GPIO_InitStructure.Pull      = GPIO_NOPULL;
  GPIO_InitStructure.Speed     = GPIO_SPEED_FREQ_HIGH;
  GPIO_InitStructure.Alternate = BUS_SPI2_SCK_AF;
  HAL_GPIO_Init(BUS_SPI2_SCK_GPIO_PORT, &GPIO_InitStructure);

  GPIO_InitStructure.Pin       = BUS_SPI2_MOSI_PIN;
  GPIO_InitStructure.Mode      = GPIO_MODE_AF_PP;
  GPIO_InitStructure.Pull      = GPIO_NOPULL;
  GPIO_InitStructure.Speed     = GPIO_SPEED_FREQ_HIGH;
  GPIO_InitStructure.Alternate = BUS_SPI2_MOSI_AF;
  HAL_GPIO_Init(BUS_SPI2_MOSI_GPIO_PORT, &GPIO_InitStructure);

  GPIO_InitStructure.Pin       = BUS_SPI2_MISO_PIN;
  GPIO_InitStructure.Mode      = GPIO_MODE_AF_PP;
  GPIO_InitStructure.Pull      = GPIO_NOPULL;
  GPIO_InitStructure.Speed     = GPIO_SPEED_FREQ_HIGH;
  GPIO_InitStructure.Alternate = BUS_SPI2_MISO_AF;
  HAL_GPIO_Init(BUS_SPI2_MISO_GPIO_PORT, &GPIO_InitStructure);

  /*** Configure the SPI peripheral ***/
  /* Enable SPI clock */
  BUS_SPI2_CLOCK_ENABLE();

  /* Force the SPI peripheral clock reset */
  BUS_SPI2_FORCE_RESET();

  /* Release the SPI peripheral clock reset */
  BUS_SPI2_RELEASE_RESET();
}

/**
  * @brief  DeInitializes SPI MSP.
  * @param  hspi  SPI handler
  * @retval None
  */
static void SPI2_MspDeInit(SPI_HandleTypeDef* hspi)
{
  /* Prevent unused argument(s) compilation warning */
  UNUSED(hspi);

  GPIO_InitTypeDef gpio_init_structure;

  /* DeInitialize SPI SCK and MOSI  */
  gpio_init_structure.Pin = BUS_SPI2_SCK_PIN;
  HAL_GPIO_DeInit(BUS_SPI2_SCK_GPIO_PORT, gpio_init_structure.Pin);
  gpio_init_structure.Pin = BUS_SPI2_MOSI_PIN;
  HAL_GPIO_DeInit(BUS_SPI2_MOSI_GPIO_PORT, gpio_init_structure.Pin);

  /* Peripheral clock disable */
  __HAL_RCC_SPI2_CLK_DISABLE();
}

/**
  * @brief  Convert the SPI baudfreq into tpresc.
  * @param  clock_src_freq : SPI source clock in HZ.
  * @param  baudfreq_mbps : SPI baud freq in mbps.
  * @retval Prescaler divisor
  */
static uint32_t SPI_GetPrescaler( uint32_t clock_src_freq, uint32_t baudfreq_mbps )
{
  uint32_t divisor = 0;
  uint32_t spi_clk = clock_src_freq;
  uint32_t presc = 0;

  static const uint32_t baudfreq[]=
  {
    SPI_BAUDRATEPRESCALER_2,
    SPI_BAUDRATEPRESCALER_4,
    SPI_BAUDRATEPRESCALER_8,
    SPI_BAUDRATEPRESCALER_16,
    SPI_BAUDRATEPRESCALER_32,
    SPI_BAUDRATEPRESCALER_64,
    SPI_BAUDRATEPRESCALER_128,
    SPI_BAUDRATEPRESCALER_256,
  };

  while( spi_clk > baudfreq_mbps)
  {
    presc = baudfreq[divisor];
    if (++divisor > 7U)
      break;

    spi_clk= ( spi_clk >> 1);
  }

  return presc;
}
