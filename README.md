# STM32WBA BLE Audio PBP NFC

This project provides examples of implementing the Public Broadcast Profile (PBP), using NFC to select the Broadcast Source on the Broadcast Sink.

The project uses STM32WBA discovery kits along with expansion boards for ST25DV64KC and ST25R100/ST25R200.

To expose Broadcast Source information on the NFC tag, the project uses the Broadcast Audio URI format defined by the Bluetooth® SIG.

## Demo Presentation

This example runs on the **STM32WBA55G-DK1** and **STM32WBA65I-DK1** boards.

To build the projects, you need one of the following IDEs:
- IAR Embedded Workbench for ARM (EWARM) 9.60.3
- RealView Microcontroller Development Kit (MDK-ARM) 5.38
- STM32CubeIDE 1.19.0

### Setup

To replicate the demo, you need:
- Two [**STM32WBA55G-DK1**](https://www.st.com/en/evaluation-tools/stm32wba55g-dk1.html) or [**STM32WBA65I-DK1**](https://www.st.com/en/evaluation-tools/stm32wba65i-dk1.html) boards running the BLE_Audio_PBP_Source_NFC project
- Two [**X-NUCLEO-NFC07A1**](https://www.st.com/en/ecosystems/x-nucleo-nfc07a1.html) expansion boards connected to the PBP Source discovery kits via Arduino connectors
- One [**STM32WBA55G-DK1**](https://www.st.com/en/evaluation-tools/stm32wba55g-dk1.html) or [**STM32WBA65I-DK1**](https://www.st.com/en/evaluation-tools/stm32wba65i-dk1.html) board running the BLE_Audio_PBP_Sink_NFC project
- One [**X-NUCLEO-NFC09A1**](https://www.st.com/en/ecosystems/x-nucleo-nfc09a1.html) or [**X-NUCLEO-NFC10A1**](https://www.st.com/en/ecosystems/x-nucleo-nfc10a1.html) expansion board connected to the PBP Sink discovery kit via Arduino connectors
- Two music sources with 3.5mm jack output (laptop or smartphone). If using a laptop, use a ground loop isolator or run it on battery to avoid ground issues
- A music renderer with a 3.5mm jack input (headphones or speakers)

The following diagram shows the demo setup:
<div align="left">
    <img src="Utilities/Media/BLE_Audio_PBP_NFC_Setup.png" alt="BLE_Audio_PBP_NFC setup" width="800" height="auto">
</div>

### Demo Operation

1. At startup, the **Public Broadcast Source** starts broadcasting and writes the Broadcast Audio URI to the NFC tag via I2C.
2. At startup, the **Public Broadcast Sink** initializes the NFC reader and scans for nearby NFC tags.
3. Bringing the NFC reader close to an NFC tag reads the Broadcast Audio URI. The Public Broadcast Sink then synchronizes with the corresponding Broadcast Source.

> [!NOTE] 
> ### Some middleware libraries and drivers are unavailable in this repository
> 
> In this repository, the middleware libraries and BSP drivers listed below are **not available** as they are subject to some restrictive license terms requiring the user's approval via a "click thru" procedure.
> * `./Drivers/BSP/NFC09A1`
> * `./Drivers/BSP/Components/st25r200`
> * `./Middlewares/ST/rfal`
> 
> They can be found inside the full firmware package available on our website `st.com` and downloadable from [here](https://www.st.com/en/embedded-software/x-cube-nfc9.html). You will be prompted to login or to register in case you have no account.
>
### Arduino Connector Pinout

This section details the GPIO pins configured on each project and STM32WBA discovery kits to interface correctly with the NFC X-Nucleos.

#### BLE_Audio_PBP_Source_NFC

| X-NUCLEO-NFC07A1 Signal | STM32WBA55G-DK1 Pin | STM32WBA65I-DK1 Pin |
|-------------------------|---------------------|---------------------|
| ST25DV_SCL              | PA6                 | PB2                 |
| ST25DV_SDA              | PA7                 | PB1                 |
| ST25DV_GPO              | PB9                 | PA9                 |
| MCU_LED1 (GREEN)        | PA15                | PB14                |
| MCU_LED2 (BLUE)         | PC13                | PC13                |
| MCU_LED3 (YELLOW)       | PB1                 | PE0                 |

#### BLE_Audio_PBP_Sink_NFC

| X-NUCLEO-NFC09A1 or <br/> X-NUCLEO-NFC10A1 Signal | STM32WBA55G-DK1 Pin | STM32WBA65I-DK1 Pin |
|-------------------------|---------------------|---------------------|
| IRQ_MCU                 | PA2                 | PA4                 |
| MCU_LED1                | PA1                 | PA6                 |
| MCU_LED2                | PA5<sup>1</sup>     | PA2                 |
| MCU_LED3                | PB9<sup>2</sup>     | PA1                 |
| MCU_LED4                | PA12                | PD14                |
| MCU_LED5                | PA10                | PB0                 |
| MCU_LED6                | PA15                | PB14                |
| SCLK_MCU                | PA0                 | PB10                |
| MISO_MCU                | PB9                 | PA9                 |
| MOSI_MCU                | PB8                 | PC3                 |
| /SS_MCU                 | PA5                 | PB9                 |
| RESET                   | PB15                | PA10                |

<sup>1</sup> Conflicts with SPI2 /SS; disable LED2
<sup>2</sup> Conflicts with SPI2 MISO; disable LED3

## Broadcast Audio Uniform Resource Identifier (URI)

The Broadcast Audio URI conveys information about a Broadcast Source in an out-of-band (OOB) medium like NFC. It is specified by the Bluetooth® SIG:
https://www.bluetooth.com/specifications/specs/broadcast-audio-uniform-resource-identifier/

### Base Elements of a Broadcast Audio URI

| Parameter               | Requirement | ID | Value                                                                                  |
|-------------------------|-------------|----|----------------------------------------------------------------------------------------|
| Broadcast_Name          | Mandatory   | BN | UTF-8 string (4–32 characters), Base64 encoded                                        |
| Advertiser_Address_Type | Optional    | AT | "0" for Public Device Address, "1" for Random Device Address                          |
| Advertiser_Address      | Optional    | AD | Advertiser Address as 12 uppercase hexadecimal characters                             |
| Broadcast_ID            | Mandatory if static or dynamic BAU supported | BI | 3-octet Broadcast ID in hexadecimal                                                  |
| Broadcast_Code          | Mandatory if encrypted stream | BC | 128-bit (16 octets) Base64 encoded value                                              |
| Standard_Quality        | Optional    | SQ | "1" if standard quality, "0" otherwise                                                |
| High_Quality            | Optional    | HQ | "1" if high quality, "0" otherwise                                                    |
| Vendor_Specific         | Optional    | VS | Vendor-specific data safely ignored by standard features                              |

### Additional Elements for Dynamic Broadcast Audio URI (e.g., QR codes)

| Parameter                      | Requirement | ID | Value                                                                                      |
|--------------------------------|-------------|----|--------------------------------------------------------------------------------------------|
| Advertising_SID               | Optional    | AS | Range: 00 to 0F (2 uppercase hexadecimal characters)                                      |
| PA_Interval                  | Optional    | PI | SyncInfo field interval (4 uppercase hexadecimal characters). "FFFF" means unknown         |
| Num_Subgroups                | Optional    | NS | Number of subgroups in the BIG (Broadcast Isochronous Group)                              |
| BIS_Sync                     | Optional    | BS | BIS_Sync parameter for the subgroup (refer to the [BASS Specification]())                 |
| SG_Number_of_BISes           | Optional    | NB | Number of BIS for the subgroup                                                            |
| SG_Metadata                  | Optional    | SM | Subgroup metadata                                                                         |
| Public_Broadcast_Announcement_Metadata | Optional    | HQ | Metadata contained in the Public Broadcast Announcement                                  |

### Default Project Configuration

- **Broadcast Name:** `PBP_WBA_XXXX` where `XXXX` are the last 4 hex characters of the BD Address. Base64 encoded as: `BN:UEJQX1dCQV9YWFhY`
- **BAP Configuration:** 48_4_1 (high quality): `HQ:1`
- **Advertising Address Type:** Public: `AT:0`
- **Advertising Address:** `AD:0080XXXXXXXX`
- **Advertising SID:** `AS:0`
- **Broadcast ID:** Randomly generated: `BI:XXXXXX`
- **Periodic Advertising Interval:** 0x40 (80 ms): `PI:0040`
- **Number of Subgroups:** 1: `NS:1`
- **Sync to BIS number:** 1: `BS:1`

The resulting Broadcast URI is the following:
```
BLUETOOTH:UUID:184F;BN:UEJQX1dCQV9YWFhY;HQ:1;AT:0;AD:0080XXXXXXXX;AS:0;BI:XXXXXX;PI:0040;NS:1;BS:1
```
## Troubleshooting

**Caution** : Issues and the pull-requests are **not supported** to submit problems or suggestions related to the software delivered in this repository. The STM32WBA-BLE-Audio-PBP-NFC example is being delivered as-is, and not necessarily supported by ST.

**For any other question** related to the product, the hardware performance or characteristics, the tools, the environment, you can submit it to the **ST Community** on the STM32 MCUs related [page](https://community.st.com/s/topic/0TO0X000000BSqSWAW/stm32-mcus).