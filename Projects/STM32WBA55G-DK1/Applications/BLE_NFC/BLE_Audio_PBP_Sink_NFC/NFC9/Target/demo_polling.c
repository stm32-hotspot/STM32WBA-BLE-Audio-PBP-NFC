/**
  ******************************************************************************
  * @file           : ndef_poling.c
  * @brief          : Ndef Polling file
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

/*! \file
 *
 *  \author
 *
 *  \brief Demo application
 *
 *  This demo shows how to poll for several types of NFC cards/devices and how
 *  to exchange data with these devices, using the RFAL library.
 *
 *  This demo does not fully implement the activities according to the standards,
 *  it performs the required to communicate with a card/device and retrieve
 *  its UID. Also blocking methods are used for data exchange which may lead to
 *  long periods of blocking CPU/MCU.
 *  For standard compliant example please refer to the Examples provided
 *  with the RFAL library.
 *
 */

/*
 ******************************************************************************
 * INCLUDES
 ******************************************************************************
 */
#include "demo.h"
#include "utils.h"
#include "rfal_nfc.h"
#include "rfal_t2t.h"
#include "logger.h"
#include "pbp_app.h"

/** @addtogroup X-CUBE-NFC9_Applications
 *  @{
 */

/** @addtogroup PollingTagDetect
 *  @{
 */

/** @addtogroup PTD_Demo
 * @{
 */

/*
******************************************************************************
* GLOBAL DEFINES
******************************************************************************
*/
/** @defgroup PTD_Demo_Private_Define
 * @{
 */
/* Definition of possible states the demo state machine could have */
#define DEMO_ST_NOTINIT               0     /*!< Demo State:  Not initialized | Stopped */
#define DEMO_ST_START_DISCOVERY       1     /*!< Demo State:  Start Discovery           */
#define DEMO_ST_DISCOVERY             2     /*!< Demo State:  Discovery                 */

#define DEMO_NFCV_BLOCK_LEN           4     /*!< NFCV Block len                         */

#define DEMO_NFCV_USE_SELECT_MODE     false /*!< NFCV demonstrate select mode           */

/*
 ******************************************************************************
 * GLOBAL MACROS
 ******************************************************************************
 */

/*
 ******************************************************************************
 * LOCAL VARIABLES
 ******************************************************************************
 */
/** @defgroup PTD_Demo_Private_Variables
 * @{
 */
/* P2P communication data */
static uint8_t NFCID3[] = {0x01, 0xFE, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A};
static uint8_t GB[] = {0x46, 0x66, 0x6d, 0x01, 0x01, 0x11, 0x02, 0x02, 0x07, 0x80, 0x03, 0x02, 0x00, 0x03, 0x04, 0x01, 0x32, 0x07, 0x01, 0x03};

/*
 ******************************************************************************
 * LOCAL VARIABLES
 ******************************************************************************
 */

static rfalNfcDiscoverParam discParam;
static uint8_t              state = DEMO_ST_NOTINIT;
static bool                 multiSel;

/**
  * @}
  */

/*
******************************************************************************
* LOCAL FUNCTION PROTOTYPES
******************************************************************************
*/

static void demoNfcv( rfalNfcvListenDevice *nfcvDev );
static void demoNotif( rfalNfcState st );

/*!
 *****************************************************************************
 * \brief Returns the RFAL NFC Discovery Parameter: Tech2Find
 *****************************************************************************
 */
uint16_t demoGetDiscoverTechs2Find( void )
{
    return discParam.techs2Find;
}

/*!
 *****************************************************************************
 * \brief Returns the RFAL NFC Discovery Parameter: Total Duration
 *****************************************************************************
 */
uint16_t demoGetDiscoverTotalDuration( void )
{
    return discParam.totalDuration;
}

/*!
 *****************************************************************************
 * \brief Demo Notification
 *
 *  This function receives the event notifications from RFAL
 *****************************************************************************
 */
static void demoNotif( rfalNfcState st )
{
    uint8_t       devCnt;
    rfalNfcDevice *dev;

    if( st == RFAL_NFC_STATE_WAKEUP_MODE )
    {
        platformLog("Wake Up mode started \n");
    }
    else if( st == RFAL_NFC_STATE_POLL_TECHDETECT )
    {
        if( discParam.wakeupEnabled )
        {
            platformLog("Wake Up mode terminated. Polling for devices \n");
        }
    }
    else if( st == RFAL_NFC_STATE_POLL_SELECT )
    {
        /* Check if in case of multiple devices, selection is already attempted */
        if( (!multiSel) )
        {
            multiSel = true;
            /* Multiple devices were found, activate first of them */
            rfalNfcGetDevicesFound( &dev, &devCnt );
            rfalNfcSelect( 0 );

            platformLog("Multiple Tags detected: %d \n", devCnt);
        }
        else
        {
            rfalNfcDeactivate( RFAL_NFC_DEACTIVATE_DISCOVERY );
        }
    }
    else if( st == RFAL_NFC_STATE_START_DISCOVERY )
    {
        /* Clear multiple device selection flag */
        multiSel = false;
    }
}

/*!
 *****************************************************************************
 * \brief Demo Ini
 *
 *  This function initializes the required layers for the demo
 *
 * \return true  : Initialization ok
 * \return false : Initialization failed
 *****************************************************************************
 */
bool demoIni( void )
{
    ReturnCode err;

    err = rfalNfcInitialize();
    if( err == RFAL_ERR_NONE )
    {
        rfalNfcDefaultDiscParams( &discParam );

        discParam.devLimit      = 1U;

        ST_MEMCPY( &discParam.nfcid3, NFCID3, sizeof(NFCID3) );
        ST_MEMCPY( &discParam.GB, GB, sizeof(GB) );
        discParam.GBLen         = sizeof(GB);
        discParam.p2pNfcaPrio   = true;

        discParam.notifyCb             = demoNotif;
        discParam.totalDuration        = 1000U;
        discParam.techs2Find          |= RFAL_NFC_POLL_TECH_V;

        err = rfalNfcDiscover( &discParam );
        if( err != RFAL_ERR_NONE )
        {
            return false;
        }

        state = DEMO_ST_START_DISCOVERY;
        return true;
    }
    return false;
}

/*!
 *****************************************************************************
 * \brief Demo Cycle
 *
 *  This function executes the demo state machine.
 *  It must be called periodically
 *****************************************************************************
 */
void demoCycle( void )
{
    static rfalNfcDevice *nfcDevice;

    rfalNfcWorker();                                    /* Run RFAL worker periodically */

    switch( state )
    {
        /*******************************************************************************/
        case DEMO_ST_START_DISCOVERY:

          platformLedOff(PLATFORM_LED_A_PORT, PLATFORM_LED_A_PIN);
          platformLedOff(PLATFORM_LED_B_PORT, PLATFORM_LED_B_PIN);
          platformLedOff(PLATFORM_LED_F_PORT, PLATFORM_LED_F_PIN);
          platformLedOff(PLATFORM_LED_V_PORT, PLATFORM_LED_V_PIN);
          platformLedOff(PLATFORM_LED_AP2P_PORT, PLATFORM_LED_AP2P_PIN);
          platformLedOff(PLATFORM_LED_FIELD_PORT, PLATFORM_LED_FIELD_PIN);

          multiSel = false;
          state    = DEMO_ST_DISCOVERY;
          break;

        /*******************************************************************************/
        case DEMO_ST_DISCOVERY:

            if( rfalNfcIsDevActivated( rfalNfcGetState() ) )
            {
                rfalNfcGetActiveDevice( &nfcDevice );

                switch( nfcDevice->type )
                {
                    /*******************************************************************************/
                    case RFAL_NFC_LISTEN_TYPE_NFCV:
                        {
                            uint8_t devUID[RFAL_NFCV_UID_LEN];

                            platformLedOn(PLATFORM_LED_V_PORT, PLATFORM_LED_V_PIN);

                            ST_MEMCPY( devUID, nfcDevice->nfcid, nfcDevice->nfcidLen );   /* Copy the UID into local var */
                            REVERSE_BYTES( devUID, RFAL_NFCV_UID_LEN );                 /* Reverse the UID for display purposes */
                            platformLog("ISO15693/NFC-V card found. UID: %s\n", hex2Str(devUID, RFAL_NFCV_UID_LEN));

                            demoNfcv( &nfcDevice->dev.nfcv );
                        }
                        break;

                    /*******************************************************************************/
                    default:
                        break;
                }

                rfalNfcDeactivate( RFAL_NFC_DEACTIVATE_DISCOVERY );
                state = DEMO_ST_START_DISCOVERY;
            }
            break;

        /*******************************************************************************/
        case DEMO_ST_NOTINIT:
        default:
            break;
    }
}

/*!
 *****************************************************************************
 * \brief Demo Stop
 *
 *  This function stops the demo operation
 *
 *****************************************************************************
 */
void demoStop( void )
{
    rfalNfcDeactivate( RFAL_NFC_DEACTIVATE_IDLE );
    state = DEMO_ST_NOTINIT;
}

/*!
 *****************************************************************************
 * \brief Demo NFC-V Exchange
 *
 * Example how to exchange read and write blocks on a NFC-V tag
 *
 *****************************************************************************
 */
static void demoNfcv( rfalNfcvListenDevice *nfcvDev )
{
  ReturnCode            err;
  uint16_t              rcvLen;
  uint8_t               blockNum = 0;
  uint8_t               rxBuf[ 1 + DEMO_NFCV_BLOCK_LEN + RFAL_CRC_LEN ];                        /* Flags + Block Data + CRC */
  uint8_t               *uid;
  uint8_t               reqFlag;
  uint8_t               payload[150];
  uint8_t               payload_len = 0;
  uint8_t               payload_i = 0;

  uid     = nfcvDev->InvRes.UID;
  reqFlag = RFAL_NFCV_REQ_FLAG_DEFAULT;

#if DEMO_NFCV_USE_SELECT_MODE
  /*
  * Activate selected state
  */
  err = rfalNfcvPollerSelect( reqFlag, nfcvDev->InvRes.UID );
  platformLog(" Select %s \n", (err != RFAL_ERR_NONE) ? "FAIL (revert to addressed mode)": "OK" );
  if( err == RFAL_ERR_NONE )
  {
      reqFlag = (RFAL_NFCV_REQ_FLAG_DEFAULT | RFAL_NFCV_REQ_FLAG_SELECT);
      uid     = NULL;
  }
#endif /* DEMO_NFCV_USE_SELECT_MODE */

  /*
  * Read block using Read Single Block command
  * with addressed mode (uid != NULL) or selected mode (uid == NULL)
  */
  err = rfalNfcvPollerReadSingleBlock(reqFlag, uid, blockNum++, rxBuf, sizeof(rxBuf), &rcvLen);
  if (rxBuf[3] == 0x00)
  {
    blockNum++;
  }
    
  err = rfalNfcvPollerReadSingleBlock(reqFlag, uid, blockNum++, rxBuf, sizeof(rxBuf), &rcvLen);
  platformLog(" Read Block %d: %s %s\n", blockNum-1, (err != RFAL_ERR_NONE) ? "FAIL": "OK Length", (err != RFAL_ERR_NONE) ? "" : hex2Str( &rxBuf[1], DEMO_NFCV_BLOCK_LEN));

  if ((err == RFAL_ERR_NONE) && (rcvLen == 5))
  {
    /* Retrieve payload length and start of the payload from 1st block*/
    payload_len = rxBuf[2];
    payload[0] = rxBuf[3];
    payload[1] = rxBuf[4];
    payload_i += 2;

    /* Read block by blocks of 4 bytes until the end of the payload */
    while((payload_i < payload_len) && (err == RFAL_ERR_NONE))
    {
      err = rfalNfcvPollerReadSingleBlock(reqFlag, uid, blockNum++, rxBuf, sizeof(rxBuf), &rcvLen);
      platformLog(" Read Block %d: %s %s\n", blockNum-1, (err != RFAL_ERR_NONE) ? "FAIL": "OK Length", (err != RFAL_ERR_NONE) ? "" : hex2Str( &rxBuf[1], DEMO_NFCV_BLOCK_LEN));

      if ((err == RFAL_ERR_NONE) && (rcvLen == 5))
      {
        memcpy(&payload[payload_i], &rxBuf[1], MIN(payload_len - payload_i, DEMO_NFCV_BLOCK_LEN));
        payload_i += MIN(payload_len - payload_i, DEMO_NFCV_BLOCK_LEN);
      }
      else
      {
        break;
      }
    }

    if (err == RFAL_ERR_NONE)
    {
      char payload_text[150];

      /* Retrieve the payload text string */
      memcpy(&payload_text[0], &payload[5], payload_len - 5);
      payload_text[payload_len - 5] = '\0';
      platformLog("Payload read: %s\n", hex2Str( &payload[0], payload_len));
      platformLog("Text: %s\n", payload_text);

      if (strncmp(payload_text, "BLUETOOTH:UUID:184F", 4) == 0)
      {
        /* Switch Broadcast Source based on received Broadcast Audio URI */
        PBPAPP_SwitchBrdSource(payload_text);
      }

    }
  }
}

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
