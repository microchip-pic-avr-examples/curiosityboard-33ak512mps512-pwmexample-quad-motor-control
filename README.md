<picture>
    <source media="(prefers-color-scheme: dark)" srcset="images/microchip_logo_white_red.png">
  <source media="(prefers-color-scheme: light)" srcset="images/microchip_logo_black_red.png">
    <img alt="Microchip Logo." src="images/microchip_logo_black_red.png">
</picture> 

# PWM Peripheral Example: 
# PWM Switching Scheme for Quad Motor Control : Curiosity Platform Development Board and dsPIC33AK512MPS512 GP DIM.

## 1. INTRODUCTION
This document describes implementation of PWM switching scheme used for the Quad-motor control. The example is implemented on [EV74H48A](https://www.microchip.com/en-us/development-tool/ev74h48a) "Curiosity Platform Development Board" and [EV80L65A](https://www.microchip.com/en-us/development-tool/ev80l65a) "dsPIC33AK512MPS512 General Purpose Dual In-line Module(DIM)".This example demonstrates the Synchronization feature of the High Resolution PWM module in the dsPIC33A Digital Signal Controllers.

The PWM generators are configured to control four three-phase motor control inverters, each independently driving four three-phase motors.  

Synchronization helps in :

- Best utilization of ADC cores.
- Staggers the interrupts for executing motor control algorithms. 
- Allows selective sampling to minimize noise in the measured signals due to switching transients of other converters.
- Distributes switching noise across the cycle, compared to peak noise produced if all converters were turned on simultaneously.  

### 1.1 PWM Switching Scheme  

- All PWM generators are configured in center aligned mode with complementary outputs and operate at a switching frequency of 20 kHz.
    - PWM generators PG1 to PG3 control the first three-phase motor control inverter (MC1).
    - PWM generators PG4 to PG6 control the second three-phase motor control inverter (MC2).
    - PWM generators PG7, PG8, and the auxiliary PWM generator APG1 are used for the third three-phase motor control inverter (MC3).
    - The auxiliary PWM generators APG2 to APG4 are utilized for the fourth three-phase motor control inverter (MC4). 

- Three PWM events are generated for synchronization:
    - PWM Event A is generated at one-quarter of PG1’s total time period, i.e., the midpoint of the first half of the center-aligned PWM cycle.
    - PWM Event B is configured as the PHASE signal of PG1.
    - PWM Event C is configured as the PHASE signal of PG4.
- PWM Generator Synchronization Scheme for Four Motor Control are as follows:
    - PG1 operates in self-running mode; PG2 and PG3 are synchronized to the End of Cycle (EOC) of PG1.
    - PG4, PG5, and PG6 are synchronized to PWM Event A, which occurs at one-quarter of PG1’s total time period.
    - PG7, PG8, and APG1 are synchronized to the rising edge of PWM Event B, corresponding to half of PG1’s total time period.
    - APG2, APG3, and APG4 are synchronized to the rising edge of PWM Event C, which occurs at three-quarters of PG1’s total time period.
    - This interleaved operation of MC1, MC2, MC3, and MC4 enables optimal utilization of controller resources.
- The figure below illustrates the PWM generation scheme for MC1, MC2, MC3, and MC4.

  <p align="left" >
  <img  src="images/Quad_PWM_Scheme.png"></p>

## 2.	SUGGESTED DEMONSTRATION REQUIREMENTS
### 2.1 Application Example Firmware Required for the Demonstration
To clone or download this application firmware on GitHub, 
- Navigate to the [main page of this repository](https://github.com/microchip-pic-avr-examples/curiosityboard-33ak512mps512-pwmexample-quad-motor-control) and 
- On the tab **<> Code**, above the list of files in the right-hand corner, click Code, then from the menu, click **Download ZIP** or copy the repository URL to **clone.**

### 2.2	Software Tools Used for Testing the firmware
- MPLAB® X IDE **v6.30** 
- MPLAB® XC-DSC Compiler **v3.31.01**
- DFP: **dsPIC33AK-MP_DFP v1.3.185**

> **_NOTE:_**
>The software used to test the code example during release is listed above. It is recommended, to build the code example using the tool version listed above or later.

### 2.3	Hardware Tools Required for the Demonstration
- Curiosity Platform Development Board ([EV74H48A](https://www.microchip.com/en-us/development-tool/EV74H48A))
- dsPIC33AK512MPS512 General Purpose Dual In-Line Module ([EV67N21A](https://www.microchip.com/en-us/development-tool/ev80l65a))

> **_NOTE:_**
>All items listed under this section Hardware Tools Required for the Demonstration are available at [microchip DIRECT](https://www.microchipdirect.com/).

## 3. HARDWARE SETUP
This section describes the hardware setup required for the demonstration.
> **Note:** </br>
>In this document, hereinafter Curiosity Platform Development Board is referred as **development board**.

1. Insert the **dsPIC33AK512MPS512 GP DIM** into the DIM Interface **connector J1** on the development board. Make sure the DIM is placed correctly and oriented before going ahead.

     <p align="left" >
     <img  src="images/dimconnected.png"width="500"></p> 

2. The development board has an onboard programmer **PICkit™ On Board (PKoBv4)**, which can be used for programming or debugging the microcontroller or dsPIC DSC on the DIM. To use the onboard programmer, connect a Micro-C® cable between the Host PC and **connector J24** on the development board.

    The development board is also powered by this USB itself.

      <p align="left">
     <img  src="images/pkob4.png"width="500"></p>

3. PWM signals can be monitored using the oscilloscope. For signal mappings refer to the [dsPIC33AK512MPS512 General Purpose Dual In-Line Module (DIM) Information Sheet](https://ww1.microchip.com/downloads/aemDocuments/documents/MCU16/ProductDocuments/InformationSheet/dsPIC33AK512MPS512-General-Purpose-DIM-Info-Sheet-DS70005563.pdf)

## 4.	BASIC DEMONSTRATION
### 4.1 Firmware Description
The firmware version needed for the demonstration is mentioned in the section [Application Example Firmware Required for the Demonstration](#21-application-example-firmware-required-for-the-demonstration) section. This firmware is implemented to work on Microchip’s Digital Signal Controller (dsPIC® DSC) **dsPIC33AK512MPS512**. For more information, see the **dsPIC33AK512MPS512 Family datasheet [(DS70005591)](https://ww1.microchip.com/downloads/aemDocuments/documents/MCU16/ProductDocuments/DataSheets/dsPIC33AK512MPS512-Family-Data-Sheet-DS70005591.pdf)**.

### 4.2 Basic Demonstration
<p style='text-align: justify;'> Follow the instructions step-by-step, to set up and run the demo example:</p>

1. Start **MPLAB X IDE** and open the project **pmsm.X (File > Open Project)** with device selection **dsPIC33AK512MPS512.**  
    <p align="left">
       <img  src="images/idedeviceselection.png"width="500"></p>
  

2. Set the project **pmsm.X** as the main project by right clicking on the project name and selecting **Set as Main Project** as shown. The project **pmsm.X** will then appear in **bold.**
    <p align="left">
     <img  src="images/ideprojectsetup.png"></p>

3. Right-click on the main project **pmsm.X** and select **Properties** to open its **Project Properties** Dialog. Click the **Conf:[default]** category to reveal the general project configuration information. The development tools used for testing the firmware are listed in section [2.2 Software Tools Used for Testing the firmware.](#22-software-tools-used-for-testing-the-firmware).

     In the **Conf:[default]** category window: 
     - Ensure the selected **Device** is **dsPIC33AK512MPS512.**
     - Select the **Connected Hardware Tool** to be used for programming and debugging. 
     - Select the specific Device Family Pack (DFP) from the available list of **Packs.** In this case, **dsPIC33AK-MC_DFP 1.3.185** is selected. 
    - Select the specific **Compiler Toolchain** from the available list of **XC-DSC** compilers. 
     In this case, **XC-DSC(v3.31.01)** is selected.
     - After selecting Hardware Tool and Compiler Toolchain, Device Pack, click the button **Apply**.

     Please ensure that the selected MPLAB® XC-DSC Compiler and Device Pack support the device configured in the firmware.

     <p align="left">
     <img  src="images/projectpropertiessettings.png"width="500"></p>

4. To build the project (in this case, **pmsm.X**) and program the device dsPIC33AK512MPS512, click **Make and Program Device Main project** on the toolbar.

    <p align="left">
    <img  src="images/deviceprogramming.png"width="500"></p>
  
5. If the device is successfully programmed, **RGB LED** will be turned **ON**, indicating that the dsPIC® DSC is enabled.
    <p align="left">
     <img  src="images/led_1.png"width="500"></p>

6. Monitor the PWM signal through oscilloscope as shown below : 
     <p align="left" >
     <img  src="images/pwm_scope_waveform.png"width="500"></p>

## 	5. REFERENCES:
For more information, refer to the following documents or links.
1. Curiosity Platform Development Board User's Guide ([DS70005562](https://ww1.microchip.com/downloads/aemDocuments/documents/MCU16/ProductDocuments/UserGuides/Curiosity-Platform-Development-Board-Users-Guide-DS70005562.pdf))
2. dsPIC33AK512MPS512 General Purpose Dual In-Line Module (DIM) Information Sheet ([DS70005563A](https://ww1.microchip.com/downloads/aemDocuments/documents/MCU16/ProductDocuments/InformationSheet/dsPIC33AK512MPS512-General-Purpose-DIM-Info-Sheet-DS70005563.pdf))
3. dsPIC33AK512MPS512 Family datasheet ([DS70005591](https://ww1.microchip.com/downloads/aemDocuments/documents/MCU16/ProductDocuments/DataSheets/dsPIC33AK512MPS512-Family-Data-Sheet-DS70005591.pdf))
4. MPLAB® X IDE User’s Guide ([DS50002027](https://ww1.microchip.com/downloads/en/DeviceDoc/50002027E.pdf)) or [MPLAB® X IDE help](https://microchipdeveloper.com/xwiki/bin/view/software-tools/x/)
5. [MPLAB® X IDE installation](http://microchipdeveloper.com/mplabx:installation)
6. [MPLAB® XC-DSC Compiler installation](https://developerhelp.microchip.com/xwiki/bin/view/software-tools/xc-dsc/install/)
7. [Microchip Packs Repository](https://packs.download.microchip.com/)