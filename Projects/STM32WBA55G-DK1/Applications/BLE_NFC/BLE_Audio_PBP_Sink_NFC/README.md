# BLE_Audio_PBP_Sink_NFC STM32WBA55G-DK1 project

This project provides examples of implementing the Public Broadcast Profile (PBP) in Public Broadcast Sink role, using a NFC reader to read the Broadcast Source's information.

The project uses **STM32WBA55G-DK1** discovery kit along with the **X-NUCLEO-NFC09A1** or **X-NUCLEO-NFC10A1** expansion board. It's based on the BLE_Audio_PBP_Sink project delivered in the STM32CubeWBA firmware 1.8.0 available on [ST website](https://www.st.com/en/embedded-software/stm32cubewba.html) and on [Github](https://github.com/STMicroelectronics/STM32CubeWBA).

To read Broadcast Source information from the NFC tag, the project uses the Broadcast Audio URI format defined by the Bluetooth® SIG.

## Demo Presentation

This example runs on the **STM32WBA55G-DK1** board.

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
    <img src="../../../../../Utilities/Media/BLE_Audio_PBP_NFC_Setup.png" alt="BLE_Audio_PBP_NFC setup" width="800" height="auto">
</div>

### Demo Operation

1. At startup, the **Public Broadcast Source** starts broadcasting and writes the Broadcast Audio URI to the NFC tag via I2C.
2. At startup, the **Public Broadcast Sink** initializes the NFC reader and scans for nearby NFC tags.
3. Bringing the NFC reader close to an NFC tag reads the Broadcast Audio URI. The Public Broadcast Sink then synchronizes with the corresponding Broadcast Source.