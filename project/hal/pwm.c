// <editor-fold defaultstate="collapsed" desc="Description/Instruction ">
/**
 * @file pwm.c
 *
 * @brief This module configures and enables the PWM Module 
 * 
 * Definitions in this file are for dsPIC33AK512MPS512
 *
 * Component: PWM
 *
 */
// </editor-fold>

// <editor-fold defaultstate="collapsed" desc="Disclaimer ">

/*******************************************************************************
* SOFTWARE LICENSE AGREEMENT
*
* © [2026] Microchip Technology Inc. and its subsidiaries
*
* Subject to your compliance with these terms, you may use this Microchip
* software and any derivatives exclusively with Microchip products.
* You are responsible for complying with third party license terms applicable to
* your use of third party software (including open source software) that may
* accompany this Microchip software.
*
* Redistribution of this Microchip software in source or binary form is allowed
* and must include the above terms of use and the following disclaimer with the
* distribution and accompanying materials.
*
* SOFTWARE IS "AS IS." NO WARRANTIES, WHETHER EXPRESS, IMPLIED OR STATUTORY,
* APPLY TO THIS SOFTWARE, INCLUDING ANY IMPLIED WARRANTIES OF NON-INFRINGEMENT,
* MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE. IN NO EVENT WILL
* MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, INCIDENTAL OR
* CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY KIND WHATSOEVER RELATED TO
* THE SOFTWARE, HOWEVER CAUSED, EVEN IF MICROCHIP HAS BEEN ADVISED OF THE
* POSSIBILITY OR THE DAMAGES ARE FORESEEABLE. TO THE FULLEST EXTENT ALLOWED BY
* LAW, MICROCHIP'S TOTAL LIABILITY ON ALL CLAIMS RELATED TO THE SOFTWARE WILL
* NOT EXCEED AMOUNT OF FEES, IF ANY, YOU PAID DIRECTLY TO MICROCHIP FOR THIS
* SOFTWARE
*
* You agree that you are solely responsible for testing the code and
* determining its suitability.  Microchip has no obligation to modify, test,
* certify, or support the code.
*
*******************************************************************************/
// </editor-fold>

// <editor-fold defaultstate="collapsed" desc="HEADER FILES ">

#include <xc.h>
#include <stdint.h>

#include "pwm.h"

// </editor-fold>

// <editor-fold defaultstate="expanded" desc="INTERFACE FUNCTIONS ">

/**
* <B> Function: InitPWMGenerators()    </B>
*
* @brief Function initializes the registers common for all PWM modules and 
* configures individual PWM module.
*        
* @param none.
* @return none.
* 
* @example
* <CODE> InitPWMGenerators();     </CODE>
*
*/
void InitPWMGenerators(void)
{

    PCLKCON      = 0x0000;
    /* PWM Clock Divider Selection bits
       0b11 = 1:16 ; 0b10 = 1:8 ;0b01 = 1:4 ; 0b00 = 1:2*/
    PCLKCONbits.DIVSEL = 0;
    /* PWM Master Clock Selection bits
     0 = Normal (1:2 of CPU clock) 
     1 = Clock Generator 5  */
    PCLKCONbits.MCLKSEL = 1;
    /* Lock bit: 0 = Write-protected registers and bits are unlocked   */
    PCLKCONbits.LOCK = 0;
    
    APCLKCON      = 0x0000;
    /* PWM Clock Divider Selection bits
       0b11 = 1:16 ; 0b10 = 1:8 ;0b01 = 1:4 ; 0b00 = 1:2*/
    APCLKCONbits.DIVSEL = 0;
    /* PWM Master Clock Selection bits
     0 = Normal (1:2 of CPU clock) 
     1 = Clock Generator 5  */
    APCLKCONbits.MCLKSEL = 1;
    /* Lock bit: 0 = Write-protected registers and bits are unlocked   */
    APCLKCONbits.LOCK = 0;

    /* Initialize Master Phase Register */
    MPHASE       = 0x0000;
    /* Initialize Master Duty Cycle */
    MDC          = 0x0000;
    /* Initialize Master Period Register */
    MPER         = LOOPTIME_TCY;
    
    /* Initialize Master Phase Register */
    AMPHASE       = 0x0000;
    /* Initialize Master Duty Cycle */
    AMDC          = 0x0000;
    /* Initialize Master Period Register */
    AMPER        = AUX_PWM_LOOPTIME_TCY;
    
    /* Initialize FREQUENCY SCALE REGISTER*/
    FSCL        = 0x0000;
    /* Initialize FREQUENCY SCALING MINIMUM PERIOD REGISTER */
    FSMINPER    = 0x0000;
    /* Initialize Linear Feedback Shift Register */
    LFSR        = 0x0000;
    /* Initialize Combinational Trigger Register */
    CMBTRIG     = 0x0000;
    /* Initialize LOGIC CONTROL REGISTER A */
    LOGCONA     = 0x0000;
    /* Initialize LOGIC CONTROL REGISTER B */
    LOGCONB     = 0x0000;
    /* Initialize LOGIC CONTROL REGISTER C */
    LOGCONC     = 0x0000;
    /* Initialize LOGIC CONTROL REGISTER D */
    LOGCOND     = 0x0000;
    /* Initialize LOGIC CONTROL REGISTER E */
    LOGCONE     = 0x0000;
    /* Initialize LOGIC CONTROL REGISTER F */
    LOGCONF     = 0x0000;
    /* PWM EVENT OUTPUT CONTROL REGISTER A */
    PWMEVTA     = 0x0000;     
    /* PWM EVENT OUTPUT CONTROL REGISTER B */
    PWMEVTB     = 0x0000;
    /* PWM EVENT OUTPUT CONTROL REGISTER C */
    PWMEVTC     = 0x0000;
    /* PWM EVENT OUTPUT CONTROL REGISTER D */
    PWMEVTD     = 0x0000;
    /* PWM EVENT OUTPUT CONTROL REGISTER E */
    PWMEVTE     = 0x0000;
    /* PWM EVENT OUTPUT CONTROL REGISTER F */
    PWMEVTF     = 0x0000;
    
    APWMEVTA = 0x0000;
    
    /* PWM Event Output Enable bit  
       1 = Event output signal is output on PWMEy pin
       0 = Event output signal is internal only */
    PWMEVTAbits.EVTAOEN  = 1;
    /* EVTyPOL: PWM Event Output Polarity bit
       1 = Event output signal is active-low
       0 = Event output signal is active-high */
    PWMEVTAbits.EVTAPOL  = 0;
    /* EVTySTRD: PWM Event Output Stretch Disable bit
       1 = Event output signal pulse width is not stretched
       0 = Event output signal is stretched to eight PWM clock cycles minimum */
    PWMEVTAbits.EVTASTRD = 1; 
    /* EVTySYNC: PWM Event Output Sync bit
       1 = Event output signal is synchronized to the system clock
       0 = Event output is not synchronized to the system clock
       Event output signal pulse will be two system clocks when this bit is set and EVTySTRD = 1 */
    PWMEVTAbits.EVTASYNC = 1;
    /* EVTySEL:  PWM Event Selection bits
        0b11111  = FEP Calibration Error event signal
        0b11110  = FEP Calibration Done event signal
        0b11101  = FEP Lock event signal
        0b11100  = FEP Lock Lost event signal
        0b11011  = FEP Lock Time Out event signal
        0b11010  = FEP Runt Pulse event signal
        0b11001-01100 Reserved
        0b01011  = DAC Trigger signal
        0b01010  = ADC Trigger 2 signal
        0b01001  = ADC Trigger 1 signal
        0b01000  = STEER signal (available in push-pull output modes only)
        0b00111  = PHASE signal (available in center aligned modes only)
        0b00110  = PCI Fault2 active output signal
        0b00101  = PCI Fault active output signal
        0b00100  = PCI current limit active output signal
        0b00011  = PCI feed-forward active output signal
        0b00010  = PCI Sync active output signal
        0b00001  = PWM Generator output signal(1)
        0b00000  = Source is selected by the PGTRGSEL[2:0] bits */
    PWMEVTAbits.EVTASEL  = 0b01010;
    /* EVTyPGS[2:0]: PWM Event Source Selection bits
        111 = PG8
        110 = PG7
        101 = PG6
        100 = PG5
        011 = PG4
        010 = PG3
        001 = PG2
        000 = PG1       */
    PWMEVTAbits.EVTAPGS  = 0;

       /* PWM Event Output Enable bit  
       1 = Event output signal is output on PWMEy pin
       0 = Event output signal is internal only */
    PWMEVTBbits.EVTBOEN  = 1;
    /* EVTyPOL: PWM Event Output Polarity bit
       1 = Event output signal is active-low
       0 = Event output signal is active-high */
    PWMEVTBbits.EVTBPOL  = 0;
    /* EVTySTRD: PWM Event Output Stretch Disable bit
       1 = Event output signal pulse width is not stretched
       0 = Event output signal is stretched to eight PWM clock cycles minimum */
    PWMEVTBbits.EVTBSTRD = 1; 
    /* EVTySYNC: PWM Event Output Sync bit
       1 = Event output signal is synchronized to the system clock
       0 = Event output is not synchronized to the system clock
       Event output signal pulse will be two system clocks when this bit is set and EVTySTRD = 1 */
    PWMEVTBbits.EVTBSYNC = 1;
    /* EVTySEL:  PWM Event Selection bits
        0b11111  = FEP Calibration Error event signal
        0b11110  = FEP Calibration Done event signal
        0b11101  = FEP Lock event signal
        0b11100  = FEP Lock Lost event signal
        0b11011  = FEP Lock Time Out event signal
        0b11010  = FEP Runt Pulse event signal
        0b11001-01100 Reserved
        0b01011  = DAC Trigger signal
        0b01010  = ADC Trigger 2 signal
        0b01001  = ADC Trigger 1 signal
        0b01000  = STEER signal (available in push-pull output modes only)
        0b00111  = PHASE signal (available in center aligned modes only)
        0b00110  = PCI Fault2 active output signal
        0b00101  = PCI Fault active output signal
        0b00100  = PCI current limit active output signal
        0b00011  = PCI feed-forward active output signal
        0b00010  = PCI Sync active output signal
        0b00001  = PWM Generator output signal(1)
        0b00000  = Source is selected by the PGTRGSEL[2:0] bits */
    PWMEVTBbits.EVTBSEL  = 0b00111;
    /* EVTyPGS[2:0]: PWM Event Source Selection bits
        111 = PG8
        110 = PG7
        101 = PG6
        100 = PG5
        011 = PG4
        010 = PG3
        001 = PG2
        000 = PG1       */
    PWMEVTBbits.EVTBPGS  = 0;
    
       /* PWM Event Output Enable bit  
       1 = Event output signal is output on PWMEy pin
       0 = Event output signal is internal only */
    PWMEVTCbits.EVTCOEN  = 1;
    /* EVTyPOL: PWM Event Output Polarity bit
       1 = Event output signal is active-low
       0 = Event output signal is active-high */
    PWMEVTCbits.EVTCPOL  = 0;
    /* EVTySTRD: PWM Event Output Stretch Disable bit
       1 = Event output signal pulse width is not stretched
       0 = Event output signal is stretched to eight PWM clock cycles minimum */
    PWMEVTCbits.EVTCSTRD = 1; 
    /* EVTySYNC: PWM Event Output Sync bit
       1 = Event output signal is synchronized to the system clock
       0 = Event output is not synchronized to the system clock
       Event output signal pulse will be two system clocks when this bit is set and EVTySTRD = 1 */
    PWMEVTCbits.EVTCSYNC = 1;
    /* EVTySEL:  PWM Event Selection bits
        0b11111  = FEP Calibration Error event signal
        0b11110  = FEP Calibration Done event signal
        0b11101  = FEP Lock event signal
        0b11100  = FEP Lock Lost event signal
        0b11011  = FEP Lock Time Out event signal
        0b11010  = FEP Runt Pulse event signal
        0b11001-01100 Reserved
        0b01011  = DAC Trigger signal
        0b01010  = ADC Trigger 2 signal
        0b01001  = ADC Trigger 1 signal
        0b01000  = STEER signal (available in push-pull output modes only)
        0b00111  = PHASE signal (available in center aligned modes only)
        0b00110  = PCI Fault2 active output signal
        0b00101  = PCI Fault active output signal
        0b00100  = PCI current limit active output signal
        0b00011  = PCI feed-forward active output signal
        0b00010  = PCI Sync active output signal
        0b00001  = PWM Generator output signal(1)
        0b00000  = Source is selected by the PGTRGSEL[2:0] bits */
    PWMEVTCbits.EVTCSEL  = 0b00111;
    /* EVTyPGS[2:0]: PWM Event Source Selection bits
        111 = PG8
        110 = PG7
        101 = PG6
        100 = PG5
        011 = PG4
        010 = PG3
        001 = PG2
        000 = PG1       */
    PWMEVTCbits.EVTCPGS  = 3;

    /* Function call to Initialize individual PWM modules*/
    
    InitPWMGenerator1 ();
    InitPWMGenerator2 ();
    InitPWMGenerator3 (); 
    InitPWMGenerator4 ();
    InitPWMGenerator5 ();
    InitPWMGenerator6 ();
    InitPWMGenerator7 ();
    InitPWMGenerator8 ();
    
    InitAuxPWMGenerator1 ();
    InitAuxPWMGenerator2 ();
    InitAuxPWMGenerator3 ();
    InitAuxPWMGenerator4 ();
    
    /* Enable the PWM module after initializing generators*/
    
    APG4CONbits.ON = 1; 
    APG3CONbits.ON = 1; 
    APG2CONbits.ON = 1; 
    APG1CONbits.ON = 1;
    
    PG8CONbits.ON = 1;      
    PG7CONbits.ON = 1;      
    PG6CONbits.ON = 1; 
    PG5CONbits.ON = 1;
    PG4CONbits.ON = 1;
	PG2CONbits.ON = 1;      
    PG3CONbits.ON = 1;      
    PG1CONbits.ON = 1;  
       
}

/**
* <B> Function: InitPWMGenerator1()    </B>
*
* @brief Function to configure PWM Module # 1
*        
* @param none.
* @return none.
* 
* @example
* <CODE> InitPWMGenerator1();     </CODE>
*
*/
void InitPWMGenerator1 (void)
{

    /* Initialize PWM GENERATOR x CONTROL REGISTER */
    PG1CON      = 0x0000;
    /* PWM Generator 1 Enable bit : 1 = Is enabled, 0 = Is not enabled */
    /* Ensuring PWM Generator is disabled prior to configuring module */
    PG1CONbits.ON = 0;
    /* Clock Selection bits
       0b01 = PWM Generator uses the master clock selected by the MCLKSEL[1:0] 
       (PCLKCON[1:0]) control bits.*/
    PG1CONbits.CLKSEL = 1;
    /* PWM Mode Selection bits
     * 100 = Center-Aligned PWM mode*/
    PG1CONbits.MODSEL = 4;
    /* Trigger Count Select bits
       000 = PWM Generator produces 1 PWM cycle after triggered */
    PG1CONbits.TRGCNT = 0;
    
    /* Initialize PWM GENERATOR x CONTROL REGISTER */
    /* Master Duty Cycle Register Select bit
       1 = Macro uses the MDC register instead of PGxDC
       0 = Macro uses the PGxDC register*/
    PG1CONbits.MDCSEL = 0;
    /* Master Period Register Select bit
       1 = Macro uses the MPER register instead of PGxPER
       0 = Macro uses the PGxPER register */
    PG1CONbits.MPERSEL = 1;
    /* MPHSEL: Master Phase Register Select bit
       1 = Macro uses the MPHASE register instead of PGxPHASE
       0 = Macro uses the PGxPHASE register */
    PG1CONbits.MPHSEL = 0;
    /* Master Update Enable bit
       1 = PWM Generator broadcasts software set/clear of UPDATE status bit and 
           EOC signal to other PWM Generators
       0 = PWM Generator does not broadcast UPDATE status bit or EOC signal */
    PG1CONbits.MSTEN = 0;
    /* PWM Buffer Update Mode Selection bits 
       Update Data registers at start of next PWM cycle if UPDATE = 1. */
    PG1CONbits.UPDMOD = 0;
    /* PWM Generator Trigger Mode Selection bits
       0b01 =  PWM Generator operates in Retriggerable mode */
    PG1CONbits.TRGMOD = 1;
    /* Start of Cycle Selection bits
       0000 = Local EOC*/
    PG1CONbits.SOCS = 0;
    
    /* Clear PWM GENERATOR x STATUS REGISTER*/
    PG1STAT      = 0x0000;
    /* Initialize PWM GENERATOR x I/O CONTROL REGISTER */
    PG1IOCON2    = 0x0000;
    /* Current Limit Mode Select bit
       0 = If PCI current limit is active, then the CLDAT<1:0> bits define 
       the PWM output levels */
    PG1IOCON2bits.CLMOD = 0;
    /* Swap PWM Signals to PWMxH and PWMxL Device Pins bit 
       0 = PWMxH/L signals are mapped to their respective pins */
    PG1IOCON1bits.SWAP = 0;
    /* User Override Enable for PWMxH Pin bit
       0 = PWM Generator provides data for the PWMxH pin*/
    PG1IOCON2bits.OVRENH = 0;
    /* User Override Enable for PWMxL Pin bit
       0 = PWM Generator provides data for the PWMxL pin*/
    PG1IOCON2bits.OVRENL = 0;
    /* Data for PWMxH/PWMxL Pins if Override is Enabled bits
       If OVERENH = 1, then OVRDAT<1> provides data for PWMxH.
       If OVERENL = 1, then OVRDAT<0> provides data for PWMxL */
    PG1IOCON2bits.OVRDAT = 0;
    /* User Output Override Synchronization Control bits
       00 = User output overrides via the OVRENL/H and OVRDAT<1:0> bits are 
       synchronized to the local PWM time base (next start of cycle)*/
    PG1IOCON2bits.OSYNC = 0;
    /* Data for PWMxH/PWMxL Pins if FLT Event is Active bits
       If Fault is active, then FLTDAT<1> provides data for PWMxH.
       If Fault is active, then FLTDAT<0> provides data for PWMxL.*/
    PG1IOCON2bits.FLT1DAT = 0;
    /* Data for PWMxH/PWMxL Pins if CLMT Event is Active bits
       If current limit is active, then CLDAT<1> provides data for PWMxH.
       If current limit is active, then CLDAT<0> provides data for PWMxL.*/
    PG1IOCON2bits.CLDAT = 0;
    /* Data for PWMxH/PWMxL Pins if Feed-Forward Event is Active bits
       If feed-forward is active, then FFDAT<1> provides data for PWMxH.
       If feed-forward is active, then FFDAT<0> provides data for PWMxL.*/
    PG1IOCON2bits.FFDAT = 0;
    /* Data for PWMxH/PWMxL Pins if Debug Mode is Active and PTFRZ = 1 bits
       If Debug mode is active and PTFRZ=1,then DBDAT<1> provides PWMxH data.
       If Debug mode is active and PTFRZ=1,then DBDAT<0> provides PWMxL data. */
    PG1IOCON2bits.DBDAT = 0;
    
    /* Initialize PWM GENERATOR x I/O CONTROL REGISTER */    

    /* Time Base Capture Source Selection bits
       000 = No hardware source selected for time base capture ? software only*/
    PG1IOCON1bits.CAPSRC = 0;
    /* Dead-Time Compensation Select bit 
       0 = Dead-time compensation is controlled by PCI Sync logic */
    PG1IOCON1bits.DTCMPSEL = 0;
    /* PWM Generator Output Mode Selection bits
       00 = PWM Generator outputs operate in Complementary mode*/
    PG1IOCON1bits.PMOD = 0;
    /* PWMxH Output Port Enable bit
       1 = PWM Generator controls the PWMxH output pin
       0 = PWM Generator does not control the PWMxH output pin */
    PG1IOCON1bits.PENH = 1;
    /* PWMxL Output Port Enable bit
       1 = PWM Generator controls the PWMxL output pin
       0 = PWM Generator does not control the PWMxL output pin */
    PG1IOCON1bits.PENL = 1;
    /* PWMxH Output Polarity bit
       1 = Output pin is active-low
       0 = Output pin is active-high*/
    PG1IOCON1bits.POLH = 0;
    /* PWMxL Output Polarity bit
       1 = Output pin is active-low
       0 = Output pin is active-high*/
    PG1IOCON1bits.POLL = 0;
    
    /* Initialize PWM GENERATOR x EVENT REGISTER */
    PG1EVT1      = 0x0000;
    /* ADC Trigger 1 Post-scaler Selection bits
       00000 = 1:1 */
    PG1EVT1bits.ADTR1PS = 0;
    /* ADC Trigger 1 Source is PGxTRIGC Compare Event Enable bit
       0 = PG1TRIGC register compare event is disabled as trigger source for 
           ADC Trigger 1 */
    PG1EVT1bits.ADTR1EN3  = 0;
    /* ADC Trigger 1 Source is PGxTRIGB Compare Event Enable bit
       0 = PG1TRIGB register compare event is disabled as trigger source for 
           ADC Trigger 1 */
    PG1EVT1bits.ADTR1EN2 = 0;    
    /* ADC Trigger 1 Source is PGxTRIGA Compare Event Enable bit
       1 = PG1TRIGA register compare event is enabled as trigger source for 
           ADC Trigger 1 */
    PG1EVT1bits.ADTR1EN1 = 1;
    /* Update Trigger Select bits
       01 = A write of the PGxDC register automatically sets the UPDATE bit*/
    PG1EVT1bits.UPDTRG = 1;
    /* PWM Generator Trigger Output Selection bits
       000 = EOC event is the PWM Generator trigger*/
    PG1EVT1bits.PGTRGSEL = 0;
    
    /* Initialize PWM GENERATOR x EVENT REGISTER */
    /* FLTIEN: PCI Fault Interrupt Enable bit
       1 = Fault interrupt is enabled */
    PG1EVT1bits.FLT1IEN = 1;
    /* PCI Current Limit Interrupt Enable bit
       0 = Current limit interrupt is disabled */
    PG1EVT1bits.CLIEN = 0;
    /* PCI Feed-Forward Interrupt Enable bit
       0 = Feed-forward interrupt is disabled */
    PG1EVT1bits.FFIEN = 0;
    /* PCI Sync Interrupt Enable bit
       0 = Sync interrupt is disabled */
    PG1EVT1bits.SIEN = 0;
    /* Interrupt Event Selection bits
       00 = Interrupts CPU at EOC
       01 = Interrupts CPU at TRIGA compare event
       10 = Interrupts CPU at ADC Trigger 1 event
       11 = Time base interrupts are disabled */
    PG1EVT1bits.IEVTSEL = 3;

        /* ADC Trigger 2 Source is PGxTRIGC Compare Event Enable bit
       0 = PG1TRIGC register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    PG1EVT2bits.ADTR2EN3 = 0;
    /* ADC Trigger 2 Source is PGxTRIGB Compare Event Enable bit
       0 = PGxTRIGB register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    PG1EVT2bits.ADTR2EN2 = 1;
    /* ADC Trigger 2 Source is PGxTRIGA Compare Event Enable bit
       0 = PGxTRIGA register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    PG1EVT2bits.ADTR2EN1 = 0;
    /* ADC Trigger 1 Offset Selection bits
       00000 = No offset */
    PG1EVT1bits.ADTR1OFS = 0;  
    
    
    /* Initialize PWM GENERATOR x LEADING-EDGE BLANKING REGISTER */
    PG1LEB      = 0x0000;
     
    /* Initialize PWM GENERATOR x PHASE REGISTER */
    PG1PHASE     = MIN_DUTY;
    /* Initialize PWM GENERATOR x DUTY CYCLE REGISTER */
    PG1DC        = LOOPTIME_TCY>>1;
    /* Initialize PWM GENERATOR x DUTY CYCLE ADJUSTMENT REGISTER */
    PG1DCA       = 0x0000;
    /* Initialize PWM GENERATOR x PERIOD REGISTER */
    PG1PER       = 0x0000;
    /* Initialize PWM GENERATOR x DEAD-TIME REGISTER */
    PG1DTbits.DTH = DEADTIME;
    /* Initialize PWM GENERATOR x DEAD-TIME REGISTER */
    PG1DTbits.DTL = DEADTIME;

    /* Initialize PWM GENERATOR x TRIGGER A REGISTER */
    PG1TRIGA     = 0x0000;
    /* Initialize PWM GENERATOR x TRIGGER B REGISTER */
    PG1TRIGBbits.CAHALF    = 0;
    PG1TRIGBbits.TRIGB     = LOOPTIME_TCY/2;
    /* Initialize PWM GENERATOR x TRIGGER C REGISTER */
    PG1TRIGC     = 0x0000;
    
} 

/**
* <B> Function: InitPWMGenerator2()    </B>
*
* @brief Function to configure PWM Module # 2
*        
* @param none.
* @return none.
* 
* @example
* <CODE> InitPWMGenerator2();     </CODE>
*
*/
void InitPWMGenerator2 (void)
{

    /* Initialize PWM GENERATOR x CONTROL REGISTER */
    PG2CON      = 0x0000;
    /* PWM Generator 2 Enable bit : 1 = Is enabled, 0 = Is not enabled */
    /* Ensuring PWM Generator is disabled prior to configuring module */
    PG2CONbits.ON = 0;
    /* Clock Selection bits
       0b01 = Macro uses Master clock selected by the PCLKCON.MCLKSEL bits*/
    PG2CONbits.CLKSEL = 1;
    /* PWM Mode Selection bits
     * 100 = Center-Aligned PWM mode*/
    PG2CONbits.MODSEL = 4;
    /* Trigger Count Select bits
       000 = PWM Generator produces 1 PWM cycle after triggered */
    PG2CONbits.TRGCNT = 0;
    
    /* Initialize PWM GENERATOR 2 CONTROL REGISTER */
    /* Master Duty Cycle Register Select bit
       1 = Macro uses the MDC register instead of PGxDC
       0 = Macro uses the PGxDC register*/
    PG2CONbits.MDCSEL = 0;
    /* Master Period Register Select bit
       1 = Macro uses the MPER register instead of PGxPER
       0 = Macro uses the PGxPER register */
    PG2CONbits.MPERSEL = 1;
    /* MPHSEL: Master Phase Register Select bit
       1 = Macro uses the MPHASE register instead of PGxPHASE
       0 = Macro uses the PGxPHASE register */
    PG2CONbits.MPHSEL = 0;
    /* Master Update Enable bit
       1 = PWM Generator broadcasts software set/clear of UPDATE status bit and 
           EOC signal to other PWM Generators
       0 = PWM Generator does not broadcast UPDATE status bit or EOC signal */
    PG2CONbits.MSTEN = 0;
    /* PWM Buffer Update Mode Selection bits 
       Update Data registers at start of next PWM cycle if UPDATE = 1. */
    PG2CONbits.UPDMOD = 0;
    /* PWM Generator Trigger Mode Selection bits
       0b00 =  PWM Generator operates in Retriggerable mode */
    PG2CONbits.TRGMOD = 1;
    /* Start of Cycle Selection bits
       1 = PWMx PG Trigger output selected by PG1 PGTRGSEL[2:0] bits (PG1EVT[2:0]).*/
    PG2CONbits.SOCS = 1;
    
    /* Clear PWM GENERATOR x STATUS REGISTER*/
    PG2STAT      = 0x0000;
    /* Initialize PWM GENERATOR x I/O CONTROL REGISTER */
    PG2IOCON2    = 0x0000;

    /* Current Limit Mode Select bit
       0 = If PCI current limit is active, then the CLDAT<1:0> bits define 
       the PWM output levels */
    PG2IOCON2bits.CLMOD = 0;
    /* Swap PWM Signals to PWMxH and PWMxL Device Pins bit 
       0 = PWMxH/L signals are mapped to their respective pins */
    PG2IOCON1bits.SWAP = 0;
    /* User Override Enable for PWMxH Pin bit
       0 = PWM Generator provides data for the PWMxH pin*/
    PG2IOCON2bits.OVRENH = 0;
    /* User Override Enable for PWMxL Pin bit
       0 = PWM Generator provides data for the PWMxL pin*/
    PG2IOCON2bits.OVRENL = 0;
    /* Data for PWMxH/PWMxL Pins if Override is Enabled bits
       If OVERENH = 1, then OVRDAT<1> provides data for PWMxH.
       If OVERENL = 1, then OVRDAT<0> provides data for PWMxL */
    PG2IOCON2bits.OVRDAT = 0;
    /* User Output Override Synchronization Control bits
       10 = User output overrides via the SWAP, OVRENL/H and OVRDAT[1:0] bits 
           occur when specified by the UPMOD[2:0] bits in the PGxCON register.*/
    PG2IOCON2bits.OSYNC = 2;
    /* Data for PWMxH/PWMxL Pins if FLT Event is Active bits
       If Fault is active, then FLTDAT<1> provides data for PWMxH.
       If Fault is active, then FLTDAT<0> provides data for PWMxL.*/
    PG2IOCON2bits.FLT1DAT = 0;
    /* Data for PWMxH/PWMxL Pins if CLMT Event is Active bits
       If current limit is active, then CLDAT<1> provides data for PWMxH.
       If current limit is active, then CLDAT<0> provides data for PWMxL.*/
    PG2IOCON2bits.CLDAT = 0;
    /* Data for PWMxH/PWMxL Pins if Feed-Forward Event is Active bits
       If feed-forward is active, then FFDAT<1> provides data for PWMxH.
       If feed-forward is active, then FFDAT<0> provides data for PWMxL.*/
    PG2IOCON2bits.FFDAT = 0;
    /* Data for PWMxH/PWMxL Pins if Debug Mode is Active and PTFRZ = 1 bits
       If Debug mode is active and PTFRZ=1,then DBDAT<1> provides PWMxH data.
       If Debug mode is active and PTFRZ=1,then DBDAT<0> provides PWMxL data. */
    PG2IOCON2bits.DBDAT = 0;
    
    /* Initialize PWM GENERATOR x I/O CONTROL REGISTER */    

    /* Time Base Capture Source Selection bits
       000 = No hardware source selected for time base capture ? software only*/
    PG2IOCON1bits.CAPSRC = 0;
    /* Dead-Time Compensation Select bit 
       0 = Dead-time compensation is controlled by PCI Sync logic */
    PG2IOCON1bits.DTCMPSEL = 0;
    /* PWM Generator Output Mode Selection bits
       00 = PWM Generator outputs operate in Complementary mode*/
    PG2IOCON1bits.PMOD = 0;
    /* PWMxH Output Port Enable bit
       1 = PWM Generator controls the PWMxH output pin
       0 = PWM Generator does not control the PWMxH output pin */
    PG2IOCON1bits.PENH = 1;
    /* PWMxL Output Port Enable bit
       1 = PWM Generator controls the PWMxL output pin
       0 = PWM Generator does not control the PWMxL output pin */
    PG2IOCON1bits.PENL = 1;
    /* PWMxH Output Polarity bit
       1 = Output pin is active-low
       0 = Output pin is active-high*/
    PG2IOCON1bits.POLH = 0;
    /* PWMxL Output Polarity bit
       1 = Output pin is active-low
       0 = Output pin is active-high*/
    PG2IOCON1bits.POLL = 0;
    
    /* Initialize PWM GENERATOR x EVENT REGISTER */
    PG2EVT1      = 0x0000;
    /* ADC Trigger 1 Post-scaler Selection bits
       00000 = 1:1 */
    PG2EVT1bits.ADTR1PS = 0;
    /* ADC Trigger 1 Source is PGxTRIGC Compare Event Enable bit
       0 = PGxTRIGC register compare event is disabled as trigger source for 
           ADC Trigger 1 */
    PG2EVT1bits.ADTR1EN3  = 0;
    /* ADC Trigger 1 Source is PGxTRIGB Compare Event Enable bit
       0 = PGxTRIGB register compare event is disabled as trigger source for 
           ADC Trigger 1 */
    PG2EVT1bits.ADTR1EN2 = 0;    
    /* ADC Trigger 1 Source is PGxTRIGA Compare Event Enable bit
       1 = PGxTRIGA register compare event is enabled as trigger source for 
           ADC Trigger 1 */
    PG2EVT1bits.ADTR1EN1 = 0;
    /* Update Trigger Select bits
       01 = A write of the PG2DC register automatically sets the UPDATE bit*/
    PG2EVT1bits.UPDTRG = 1;
    /* PWM Generator Trigger Output Selection bits
       000 = EOC event is the PWM Generator trigger*/
    PG2EVT1bits.PGTRGSEL = 0;
    
    /* Initialize PWM GENERATOR x EVENT REGISTER */
    /* FLTIEN: PCI Fault Interrupt Enable bit
       1 = Fault interrupt is enabled */
    PG2EVT1bits.FLT1IEN = 1;
    /* PCI Current Limit Interrupt Enable bit
       0 = Current limit interrupt is disabled */
    PG2EVT1bits.CLIEN = 0;
    /* PCI Feed-Forward Interrupt Enable bit
       0 = Feed-forward interrupt is disabled */
    PG2EVT1bits.FFIEN = 0;
    /* PCI Sync Interrupt Enable bit
       0 = Sync interrupt is disabled */
    PG2EVT1bits.SIEN = 0;
    /* Interrupt Event Selection bits
       00 = Interrupts CPU at EOC
       01 = Interrupts CPU at TRIGA compare event
       10 = Interrupts CPU at ADC Trigger 1 event
       11 = Time base interrupts are disabled */
    PG2EVT1bits.IEVTSEL = 3;
    /* ADC Trigger 2 Source is PGxTRIGC Compare Event Enable bit
       0 = PGxTRIGC register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    PG2EVT2bits.ADTR2EN3 = 0;
    /* ADC Trigger 2 Source is PGxTRIGB Compare Event Enable bit
       0 = PGxTRIGB register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    PG2EVT2bits.ADTR2EN2 = 0;
    /* ADC Trigger 2 Source is PGxTRIGA Compare Event Enable bit
       0 = PGxTRIGA register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    PG2EVT2bits.ADTR2EN1 = 0;
    /* ADC Trigger 1 Offset Selection bits
       00000 = No offset */
    PG2EVT1bits.ADTR1OFS = 0;
    
    /* PWM GENERATOR x Current Limit PCI REGISTER */
    PG2CLPCI1    = 0x0000;
    /* PWM GENERATOR x Feed Forward PCI REGISTER  */
    PG2FFPCI1    = 0x0000;
    /* PWM GENERATOR x Sync PCI REGISTER */
    PG2SPCI1    = 0x0000;
    
    /* Initialize PWM GENERATOR x LEADING-EDGE BLANKING REGISTER */
    PG2LEB      = 0x0000;
    
    /* PWM PCI Source Selection bits
        0 = PWM Generator #1 output used as PCI signal */
    PG2EVT1bits.PWMPCI  = 0;
    
    /* Initialize PWM GENERATOR x PHASE REGISTER */
    PG2PHASE     = MIN_DUTY;
    /* Initialize PWM GENERATOR x DUTY CYCLE REGISTER */
    PG2DC        = LOOPTIME_TCY>>1;
    /* Initialize PWM GENERATOR x DUTY CYCLE ADJUSTMENT REGISTER */
    PG2DCA       = 0x0000;
    /* Initialize PWM GENERATOR x PERIOD REGISTER */
    PG2PER       = 0x0000;
    /* Initialize PWM GENERATOR x DEAD-TIME REGISTER */
    PG2DTbits.DTH = DEADTIME;
    /* Initialize PWM GENERATOR x DEAD-TIME REGISTER */
    PG2DTbits.DTL = DEADTIME;
    
}

/**
* <B> Function: InitPWMGenerator3()    </B>
*
* @brief Function to configure PWM Module # 3
*        
* @param none.
* @return none.
* 
* @example
* <CODE> InitPWMGenerator3();     </CODE>
*
*/
void InitPWMGenerator3 (void)
{

    /* Initialize PWM GENERATOR x CONTROL REGISTER */
    PG3CON      = 0x0000;
    /* PWM Generator x Enable bit : 1 = Is enabled, 0 = Is not enabled */
    /* Ensuring PWM Generator is disabled prior to configuring module */
    PG3CONbits.ON = 0;
    /* Clock Selection bits
       0b01 = Macro uses Master clock selected by the PCLKCON.MCLKSEL bits*/
    PG3CONbits.CLKSEL = 1;
    /* PWM Mode Selection bits
        100 = Center-Aligned PWM mode */
    PG3CONbits.MODSEL = 4;
    /* Trigger Count Select bits
       000 = PWM Generator produces 1 PWM cycle after triggered */
    PG3CONbits.TRGCNT = 0;
    
    /* Initialize PWM GENERATOR x CONTROL REGISTER */
    /* Master Duty Cycle Register Select bit
       1 = Macro uses the MDC register instead of PGxDC
       0 = Macro uses the PGxDC register*/
    PG3CONbits.MDCSEL = 0;
    /* Master Period Register Select bit
       1 = Macro uses the MPER register instead of PGxPER
       0 = Macro uses the PGxPER register */
    PG3CONbits.MPERSEL = 1;
    /* MPHSEL: Master Phase Register Select bit
       1 = Macro uses the MPHASE register instead of PGxPHASE
       0 = Macro uses the PGxPHASE register */
    PG3CONbits.MPHSEL = 0;
    /* Master Update Enable bit
       1 = PWM Generator broadcasts software set/clear of UPDATE status bit and 
           EOC signal to other PWM Generators
       0 = PWM Generator does not broadcast UPDATE status bit or EOC signal */
    PG3CONbits.MSTEN = 0;
    /* PWM Buffer Update Mode Selection bits 
       Update Data registers at start of next PWM cycle if UPDATE = 1. */
    PG3CONbits.UPDMOD = 0;
    /* PWM Generator Trigger Mode Selection bits
       0b00 = PWM Generator operates in Single Trigger mode */
    PG3CONbits.TRGMOD = 1;
    /* Start of Cycle Selection bits
        1 = PWM1 PG Trigger output selected by PG1 PGTRGSEL[2:0] bits (PG1EVT[2:0]).*/
    PG3CONbits.SOCS = 1;
    
    /* Clear PWM GENERATOR x STATUS REGISTER*/
    PG3STAT      = 0x0000;
    /* Initialize PWM GENERATOR x I/O CONTROL REGISTER */
    PG3IOCON2    = 0x0000;

    /* Current Limit Mode Select bit
       0 = If PCI current limit is active, then the CLDAT<1:0> bits define 
       the PWM output levels */
    PG3IOCON2bits.CLMOD = 0;
    /* Swap PWM Signals to PWMxH and PWMxL Device Pins bit 
       0 = PWMxH/L signals are mapped to their respective pins */
    PG3IOCON1bits.SWAP = 0;
    /* User Override Enable for PWMxH Pin bit
       0 = PWM Generator provides data for the PWMxH pin*/
    PG3IOCON2bits.OVRENH = 0;
    /* User Override Enable for PWMxL Pin bit
       0 = PWM Generator provides data for the PWMxL pin*/
    PG3IOCON2bits.OVRENL = 0;
    /* Data for PWMxH/PWMxL Pins if Override is Enabled bits
       If OVERENH = 1, then OVRDAT<1> provides data for PWMxH.
       If OVERENL = 1, then OVRDAT<0> provides data for PWMxL */
    PG3IOCON2bits.OVRDAT = 0;
    /* User Output Override Synchronization Control bits
       10 = User output overrides via the SWAP, OVRENL/H and OVRDAT[1:0] bits occur 
            when specified by the UPMOD[2:0] bits in the PGxCON register.*/
    PG3IOCON2bits.OSYNC = 2;
    /* Data for PWMxH/PWMxL Pins if FLT Event is Active bits
       If Fault is active, then FLTDAT<1> provides data for PWMxH.
       If Fault is active, then FLTDAT<0> provides data for PWMxL.*/
    PG3IOCON2bits.FLT1DAT = 0;
    /* Data for PWMxH/PWMxL Pins if CLMT Event is Active bits
       If current limit is active, then CLDAT<1> provides data for PWMxH.
       If current limit is active, then CLDAT<0> provides data for PWMxL.*/
    PG3IOCON2bits.CLDAT = 0;
    /* Data for PWMxH/PWMxL Pins if Feed-Forward Event is Active bits
       If feed-forward is active, then FFDAT<1> provides data for PWMxH.
       If feed-forward is active, then FFDAT<0> provides data for PWMxL.*/
    PG3IOCON2bits.FFDAT = 0;
    /* Data for PWMxH/PWMxL Pins if Debug Mode is Active and PTFRZ = 1 bits
       If Debug mode is active and PTFRZ=1,then DBDAT<1> provides PWMxH data.
       If Debug mode is active and PTFRZ=1,then DBDAT<0> provides PWMxL data. */
    PG3IOCON2bits.DBDAT = 0;
    
    /* Initialize PWM GENERATOR x I/O CONTROL REGISTER */    

    /* Time Base Capture Source Selection bits
       000 = No hardware source selected for time base capture ? software only*/
    PG3IOCON1bits.CAPSRC = 0;
    /* Dead-Time Compensation Select bit 
       0 = Dead-time compensation is controlled by PCI Sync logic */
    PG3IOCON1bits.DTCMPSEL = 0;
    /* PWM Generator Output Mode Selection bits
       00 = PWM Generator outputs operate in Complementary mode*/
    PG3IOCON1bits.PMOD = 0;
    /* PWMxH Output Port Enable bit
       1 = PWM Generator controls the PWMxH output pin
       0 = PWM Generator does not control the PWMxH output pin */
    PG3IOCON1bits.PENH = 1;
    /* PWMxL Output Port Enable bit
       1 = PWM Generator controls the PWMxL output pin
       0 = PWM Generator does not control the PWMxL output pin */
    PG3IOCON1bits.PENL = 1;
    /* PWMxH Output Polarity bit
       1 = Output pin is active-low
       0 = Output pin is active-high*/
    PG3IOCON1bits.POLH = 0;
    /* PWMxL Output Polarity bit
       1 = Output pin is active-low
       0 = Output pin is active-high*/
    PG3IOCON1bits.POLL = 0;
    
    /* Initialize PWM GENERATOR x EVENT REGISTER */
    PG3EVT1      = 0x0000;
    /* ADC Trigger 1 Post-scaler Selection bits
       00000 = 1:1 */
    PG3EVT1bits.ADTR1PS = 0;
    /* ADC Trigger 1 Source is PGxTRIGC Compare Event Enable bit
       0 = PG3TRIGC register compare event is disabled as trigger source for 
           ADC Trigger 1 */
    PG3EVT1bits.ADTR1EN3  = 0;
    /* ADC Trigger 1 Source is PGxTRIGB Compare Event Enable bit
       0 = PGxTRIGB register compare event is disabled as trigger source for 
           ADC Trigger 1 */
    PG3EVT1bits.ADTR1EN2 = 0;    
    /* ADC Trigger 1 Source is PGxTRIGA Compare Event Enable bit
       1 = PGxTRIGA register compare event is enabled as trigger source for 
           ADC Trigger 1 */
    PG3EVT1bits.ADTR1EN1 = 0;
    /* Update Trigger Select bits
       01 = A write of the PGxDC register automatically sets the UPDATE bit*/
    PG3EVT1bits.UPDTRG = 1;
    /* PWM Generator Trigger Output Selection bits
       000 = EOC event is the PWM Generator trigger*/
    PG3EVT1bits.PGTRGSEL = 0;
    
    /* Initialize PWM GENERATOR x EVENT REGISTER */
    /* FLTIEN: PCI Fault Interrupt Enable bit
       1 = Fault interrupt is enabled */
    PG3EVT1bits.FLT1IEN = 1;
    /* PCI Current Limit Interrupt Enable bit
       0 = Current limit interrupt is disabled */
    PG3EVT1bits.CLIEN = 0;
    /* PCI Feed-Forward Interrupt Enable bit
       0 = Feed-forward interrupt is disabled */
    PG3EVT1bits.FFIEN = 0;
    /* PCI Sync Interrupt Enable bit
       0 = Sync interrupt is disabled */
    PG3EVT1bits.SIEN = 0;
    /* Interrupt Event Selection bits
       00 = Interrupts CPU at EOC
       01 = Interrupts CPU at TRIGA compare event
       10 = Interrupts CPU at ADC Trigger 1 event
       11 = Time base interrupts are disabled */
    PG3EVT1bits.IEVTSEL = 3;

        /* ADC Trigger 2 Source is PGxTRIGC Compare Event Enable bit
       0 = PGxTRIGC register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    PG3EVT2bits.ADTR2EN3 = 0;
    /* ADC Trigger 2 Source is PGxTRIGB Compare Event Enable bit
       0 = PGxTRIGB register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    PG3EVT2bits.ADTR2EN2 = 0;
    /* ADC Trigger 2 Source is PGxTRIGA Compare Event Enable bit
       0 = PGxTRIGA register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    PG3EVT2bits.ADTR2EN1 = 0;
    /* ADC Trigger 1 Offset Selection bits
       00000 = No offset */
    PG3EVT1bits.ADTR1OFS = 0;
    
    /* PWM GENERATOR x Current Limit PCI REGISTER */
    PG3CLPCI1    = 0x0000;
    /* PWM GENERATOR x Feed Forward PCI REGISTER  */
    PG3FFPCI1    = 0x0000;
    /* PWM GENERATOR x Sync PCI REGISTER */
    PG3SPCI1    = 0x0000;
    
    /* Initialize PWM GENERATOR x LEADING-EDGE BLANKING REGISTER */
    PG3LEB      = 0x0000;
    
    /* Initialize PWM GENERATOR x PHASE REGISTER */
    PG3PHASE     = MIN_DUTY;
    /* Initialize PWM GENERATOR x DUTY CYCLE REGISTER */
    PG3DC        = LOOPTIME_TCY>>1;
    /* Initialize PWM GENERATOR x DUTY CYCLE ADJUSTMENT REGISTER */
    PG3DCA       = 0x0000;
    /* Initialize PWM GENERATOR x PERIOD REGISTER */
    PG3PER       = 0x0000;
    /* Initialize PWM GENERATOR x DEAD-TIME REGISTER */
    PG3DTbits.DTH = DEADTIME;
    /* Initialize PWM GENERATOR x DEAD-TIME REGISTER */
    PG3DTbits.DTL = DEADTIME;

    /* Initialize PWM GENERATOR x TRIGGER A REGISTER */
    PG3TRIGA     = 0x0000;
    /* Initialize PWM GENERATOR x TRIGGER B REGISTER */
    PG3TRIGB     = 0x0000;
    /* Initialize PWM GENERATOR x TRIGGER C REGISTER */
    PG3TRIGC     = 0x0000;
    
}

/**
* <B> Function: InitPWMGenerator4()    </B>
*
* @brief Function to configure PWM Module # 4
*        
* @param none.
* @return none.
* 
* @example
* <CODE> InitPWMGenerator4();     </CODE>
*
*/
void InitPWMGenerator4 (void)
{
    /* Initialize PWM GENERATOR x CONTROL REGISTER */
    PG4CON      = 0x0000;
    /* PWM Generator x Enable bit : 1 = Is enabled, 0 = Is not enabled */
    /* Ensuring PWM Generator is disabled prior to configuring module */
    PG4CONbits.ON = 0;
    /* Clock Selection bits
       0b01 = Macro uses Master clock selected by the PCLKCON.MCLKSEL bits*/
    PG4CONbits.CLKSEL = 1;
    /* PWM Mode Selection bits
        100 = Center-Aligned PWM mode */
    PG4CONbits.MODSEL = 4;
    /* Trigger Count Select bits
       000 = PWM Generator produces 1 PWM cycle after triggered */
    PG4CONbits.TRGCNT = 0;
    
    /* Initialize PWM GENERATOR x CONTROL REGISTER */
    /* Master Duty Cycle Register Select bit
       1 = Macro uses the MDC register instead of PGxDC
       0 = Macro uses the PGxDC register*/
    PG4CONbits.MDCSEL = 0;
    /* Master Period Register Select bit
       1 = Macro uses the MPER register instead of PGxPER
       0 = Macro uses the PGxPER register */
    PG4CONbits.MPERSEL = 1;
    /* MPHSEL: Master Phase Register Select bit
       1 = Macro uses the MPHASE register instead of PGxPHASE
       0 = Macro uses the PGxPHASE register */
    PG4CONbits.MPHSEL = 0;
    /* Master Update Enable bit
       1 = PWM Generator broadcasts software set/clear of UPDATE status bit and 
           EOC signal to other PWM Generators
       0 = PWM Generator does not broadcast UPDATE status bit or EOC signal */
    PG4CONbits.MSTEN = 0;
    /* PWM Buffer Update Mode Selection bits 
       Update Data registers at start of next PWM cycle if UPDATE = 1. */
    PG4CONbits.UPDMOD = 0;
    /* PWM Generator Trigger Mode Selection bits
       0b00 = PWM Generator operates in Single Trigger mode */
    PG4CONbits.TRGMOD = 1;
    /* Start of Cycle Selection bits
       1111 = TRIG bit or PCI Sync function only (no hardware trigger source selected)*/
    PG4CONbits.SOCS = 0xF;
    
    /* Clear PWM GENERATOR x STATUS REGISTER*/
    PG4STAT      = 0x0000;
    /* Initialize PWM GENERATOR x I/O CONTROL REGISTER */
    PG4IOCON2    = 0x0000;

    /* Current Limit Mode Select bit
       0 = If PCI current limit is active, then the CLDAT<1:0> bits define 
       the PWM output levels */
    PG4IOCON2bits.CLMOD = 0;
    /* Swap PWM Signals to PWMxH and PWMxL Device Pins bit 
       0 = PWMxH/L signals are mapped to their respective pins */
    PG4IOCON1bits.SWAP = 0;
    /* User Override Enable for PWMxH Pin bit
       0 = PWM Generator provides data for the PWMxH pin*/
    PG4IOCON2bits.OVRENH = 0;
    /* User Override Enable for PWMxL Pin bit
       0 = PWM Generator provides data for the PWMxL pin*/
    PG4IOCON2bits.OVRENL = 0;
    /* Data for PWMxH/PWMxL Pins if Override is Enabled bits
       If OVERENH = 1, then OVRDAT<1> provides data for PWMxH.
       If OVERENL = 1, then OVRDAT<0> provides data for PWMxL */
    PG4IOCON2bits.OVRDAT = 0;
    /* User Output Override Synchronization Control bits
       10 = User output overrides via the SWAP, OVRENL/H and OVRDAT[1:0] bits occur 
            when specified by the UPMOD[2:0] bits in the PGxCON register.*/
    PG4IOCON2bits.OSYNC = 2;
    /* Data for PWMxH/PWMxL Pins if FLT Event is Active bits
       If Fault is active, then FLTDAT<1> provides data for PWMxH.
       If Fault is active, then FLTDAT<0> provides data for PWMxL.*/
    PG4IOCON2bits.FLT1DAT = 0;
    /* Data for PWMxH/PWMxL Pins if CLMT Event is Active bits
       If current limit is active, then CLDAT<1> provides data for PWMxH.
       If current limit is active, then CLDAT<0> provides data for PWMxL.*/
    PG4IOCON2bits.CLDAT = 0;
    /* Data for PWMxH/PWMxL Pins if Feed-Forward Event is Active bits
       If feed-forward is active, then FFDAT<1> provides data for PWMxH.
       If feed-forward is active, then FFDAT<0> provides data for PWMxL.*/
    PG4IOCON2bits.FFDAT = 0;
    /* Data for PWMxH/PWMxL Pins if Debug Mode is Active and PTFRZ = 1 bits
       If Debug mode is active and PTFRZ=1,then DBDAT<1> provides PWMxH data.
       If Debug mode is active and PTFRZ=1,then DBDAT<0> provides PWMxL data. */
    PG4IOCON2bits.DBDAT = 0;
    
    /* Initialize PWM GENERATOR x I/O CONTROL REGISTER */    

    /* Time Base Capture Source Selection bits
       000 = No hardware source selected for time base capture ? software only*/
    PG4IOCON1bits.CAPSRC = 0;
    /* Dead-Time Compensation Select bit 
       0 = Dead-time compensation is controlled by PCI Sync logic */
    PG4IOCON1bits.DTCMPSEL = 0;
    /* PWM Generator Output Mode Selection bits
       00 = PWM Generator outputs operate in Complementary mode*/
    PG4IOCON1bits.PMOD = 0;
    /* PWMxH Output Port Enable bit
       1 = PWM Generator controls the PWMxH output pin
       0 = PWM Generator does not control the PWMxH output pin */
    PG4IOCON1bits.PENH = 1;
    /* PWMxL Output Port Enable bit
       1 = PWM Generator controls the PWMxL output pin
       0 = PWM Generator does not control the PWMxL output pin */
    PG4IOCON1bits.PENL = 1;
    /* PWMxH Output Polarity bit
       1 = Output pin is active-low
       0 = Output pin is active-high*/
    PG4IOCON1bits.POLH = 0;
    /* PWMxL Output Polarity bit
       1 = Output pin is active-low
       0 = Output pin is active-high*/
    PG4IOCON1bits.POLL = 0;
    
    /* Initialize PWM GENERATOR x EVENT REGISTER */
    PG4EVT1      = 0x0000;
    /* ADC Trigger 1 Post-scaler Selection bits
       00000 = 1:1 */
    PG4EVT1bits.ADTR1PS = 0;
    /* ADC Trigger 1 Source is PGxTRIGC Compare Event Enable bit
       0 = PG4TRIGC register compare event is disabled as trigger source for 
           ADC Trigger 1 */
    PG4EVT1bits.ADTR1EN3  = 0;
    /* ADC Trigger 1 Source is PGxTRIGB Compare Event Enable bit
       0 = PGxTRIGB register compare event is disabled as trigger source for 
           ADC Trigger 1 */
    PG4EVT1bits.ADTR1EN2 = 0;    
    /* ADC Trigger 1 Source is PGxTRIGA Compare Event Enable bit
       1 = PGxTRIGA register compare event is enabled as trigger source for 
           ADC Trigger 1 */
    PG4EVT1bits.ADTR1EN1 = 1;
    /* Update Trigger Select bits
       01 = A write of the PGxDC register automatically sets the UPDATE bit*/
    PG4EVT1bits.UPDTRG = 1;
    /* PWM Generator Trigger Output Selection bits
       000 = EOC event is the PWM Generator trigger*/
    PG4EVT1bits.PGTRGSEL = 0;
    
    /* Initialize PWM GENERATOR x EVENT REGISTER */
    /* FLTIEN: PCI Fault Interrupt Enable bit
       1 = Fault interrupt is enabled */
    PG4EVT1bits.FLT1IEN = 1;
    /* PCI Current Limit Interrupt Enable bit
       0 = Current limit interrupt is disabled */
    PG4EVT1bits.CLIEN = 0;
    /* PCI Feed-Forward Interrupt Enable bit
       0 = Feed-forward interrupt is disabled */
    PG4EVT1bits.FFIEN = 0;
    /* PCI Sync Interrupt Enable bit
       0 = Sync interrupt is disabled */
    PG4EVT1bits.SIEN = 0;
    /* Interrupt Event Selection bits
       00 = Interrupts CPU at EOC
       01 = Interrupts CPU at TRIGA compare event
       10 = Interrupts CPU at ADC Trigger 1 event
       11 = Time base interrupts are disabled */
    PG4EVT1bits.IEVTSEL = 3;

        /* ADC Trigger 2 Source is PGxTRIGC Compare Event Enable bit
       0 = PGxTRIGC register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    PG4EVT2bits.ADTR2EN3 = 0;
    /* ADC Trigger 2 Source is PGxTRIGB Compare Event Enable bit
       0 = PGxTRIGB register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    PG4EVT2bits.ADTR2EN2 = 0;
    /* ADC Trigger 2 Source is PGxTRIGA Compare Event Enable bit
       0 = PGxTRIGA register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    PG4EVT2bits.ADTR2EN1 = 0;
    /* ADC Trigger 1 Offset Selection bits
       00000 = No offset */
    PG4EVT1bits.ADTR1OFS = 0;
    
    /* PWM GENERATOR x Current Limit PCI REGISTER */
    PG4CLPCI1    = 0x0000;
    /* PWM GENERATOR x Feed Forward PCI REGISTER  */
    PG4FFPCI1    = 0x0000;
    /* PWM GENERATOR x Sync PCI REGISTER */
    PG4SPCI1    = 0x0000;
    
    /* Initialize PWM GENERATOR x LEADING-EDGE BLANKING REGISTER */
    PG4LEB      = 0x0000;
    
    /*PWM SPCI Polarity Select bit
        0 = Not inverted */
    PG4SPCI1bits.PPS = 0 ;
    /*PCI Source Selection bits
        PSS 23rd bit (0x800000) = PWM event A*/
    PG4SPCI2 = 0x800000; 
    
    /* Initialize PWM GENERATOR x PHASE REGISTER */
    PG4PHASE     = MIN_DUTY;
    /* Initialize PWM GENERATOR x DUTY CYCLE REGISTER */
    PG4DC        = LOOPTIME_TCY>>1;
    /* Initialize PWM GENERATOR x DUTY CYCLE ADJUSTMENT REGISTER */
    PG4DCA       = 0x0000;
    /* Initialize PWM GENERATOR x PERIOD REGISTER */
    PG4PER       = 0x0000;
    /* Initialize PWM GENERATOR x DEAD-TIME REGISTER */
    PG4DTbits.DTH = DEADTIME;
    /* Initialize PWM GENERATOR x DEAD-TIME REGISTER */
    PG4DTbits.DTL = DEADTIME;

    /* Initialize PWM GENERATOR x TRIGGER A REGISTER */
    PG4TRIGA     = 0x0000;
    /* Initialize PWM GENERATOR x TRIGGER B REGISTER */
    PG4TRIGB     = 0x0000;
    /* Initialize PWM GENERATOR x TRIGGER C REGISTER */
    PG4TRIGC     = 0x0000;
    
}

/**
* <B> Function: InitPWMGenerator5()    </B>
*
* @brief Function to configure PWM Module # 5
*        
* @param none.
* @return none.
* 
* @example
* <CODE> InitPWMGenerator5();     </CODE>
*
*/
void InitPWMGenerator5 (void)
{

    /* Initialize PWM GENERATOR x CONTROL REGISTER */
    PG5CON      = 0x0000;
    /* PWM Generator x Enable bit : 1 = Is enabled, 0 = Is not enabled */
    /* Ensuring PWM Generator is disabled prior to configuring module */
    PG5CONbits.ON = 0;
    /* Clock Selection bits
       0b01 = Macro uses Master clock selected by the PCLKCON.MCLKSEL bits*/
    PG5CONbits.CLKSEL = 1;
    /* PWM Mode Selection bits
        100 = Center-Aligned PWM mode */
    PG5CONbits.MODSEL = 4;
    /* Trigger Count Select bits
       000 = PWM Generator produces 1 PWM cycle after triggered */
    PG5CONbits.TRGCNT = 0;
    
    /* Initialize PWM GENERATOR x CONTROL REGISTER */
    /* Master Duty Cycle Register Select bit
       1 = Macro uses the MDC register instead of PGxDC
       0 = Macro uses the PGxDC register*/
    PG5CONbits.MDCSEL = 0;
    /* Master Period Register Select bit
       1 = Macro uses the MPER register instead of PGxPER
       0 = Macro uses the PGxPER register */
    PG5CONbits.MPERSEL = 1;
    /* MPHSEL: Master Phase Register Select bit
       1 = Macro uses the MPHASE register instead of PGxPHASE
       0 = Macro uses the PGxPHASE register */
    PG5CONbits.MPHSEL = 0;
    /* Master Update Enable bit
       1 = PWM Generator broadcasts software set/clear of UPDATE status bit and 
           EOC signal to other PWM Generators
       0 = PWM Generator does not broadcast UPDATE status bit or EOC signal */
    PG5CONbits.MSTEN = 0;
    /* PWM Buffer Update Mode Selection bits 
       Update Data registers at start of next PWM cycle if UPDATE = 1. */
    PG5CONbits.UPDMOD = 0;
    /* PWM Generator Trigger Mode Selection bits
       0b00 = PWM Generator operates in Single Trigger mode */
    PG5CONbits.TRGMOD = 1;
    /* Start of Cycle Selection bits
       1111 = TRIG bit or PCI Sync function only (no hardware trigger source selected)*/
    PG5CONbits.SOCS = 0xF;
    
    /* Clear PWM GENERATOR x STATUS REGISTER*/
    PG5STAT      = 0x0000;
    /* Initialize PWM GENERATOR x I/O CONTROL REGISTER */
    PG5IOCON2    = 0x0000;

    /* Current Limit Mode Select bit
       0 = If PCI current limit is active, then the CLDAT<1:0> bits define 
       the PWM output levels */
    PG5IOCON2bits.CLMOD = 0;
    /* Swap PWM Signals to PWMxH and PWMxL Device Pins bit 
       0 = PWMxH/L signals are mapped to their respective pins */
    PG5IOCON1bits.SWAP = 0;
    /* User Override Enable for PWMxH Pin bit
       0 = PWM Generator provides data for the PWMxH pin*/
    PG5IOCON2bits.OVRENH = 0;
    /* User Override Enable for PWMxL Pin bit
       0 = PWM Generator provides data for the PWMxL pin*/
    PG5IOCON2bits.OVRENL = 0;
    /* Data for PWMxH/PWMxL Pins if Override is Enabled bits
       If OVERENH = 1, then OVRDAT<1> provides data for PWMxH.
       If OVERENL = 1, then OVRDAT<0> provides data for PWMxL */
    PG5IOCON2bits.OVRDAT = 0;
    /* User Output Override Synchronization Control bits
       10 = User output overrides via the SWAP, OVRENL/H and OVRDAT[1:0] bits occur 
            when specified by the UPMOD[2:0] bits in the PGxCON register.*/
    PG5IOCON2bits.OSYNC = 2;
    /* Data for PWMxH/PWMxL Pins if FLT Event is Active bits
       If Fault is active, then FLTDAT<1> provides data for PWMxH.
       If Fault is active, then FLTDAT<0> provides data for PWMxL.*/
    PG5IOCON2bits.FLT1DAT = 0;
    /* Data for PWMxH/PWMxL Pins if CLMT Event is Active bits
       If current limit is active, then CLDAT<1> provides data for PWMxH.
       If current limit is active, then CLDAT<0> provides data for PWMxL.*/
    PG5IOCON2bits.CLDAT = 0;
    /* Data for PWMxH/PWMxL Pins if Feed-Forward Event is Active bits
       If feed-forward is active, then FFDAT<1> provides data for PWMxH.
       If feed-forward is active, then FFDAT<0> provides data for PWMxL.*/
    PG5IOCON2bits.FFDAT = 0;
    /* Data for PWMxH/PWMxL Pins if Debug Mode is Active and PTFRZ = 1 bits
       If Debug mode is active and PTFRZ=1,then DBDAT<1> provides PWMxH data.
       If Debug mode is active and PTFRZ=1,then DBDAT<0> provides PWMxL data. */
    PG5IOCON2bits.DBDAT = 0;
    
    /* Initialize PWM GENERATOR x I/O CONTROL REGISTER */    

    /* Time Base Capture Source Selection bits
       000 = No hardware source selected for time base capture ? software only*/
    PG5IOCON1bits.CAPSRC = 0;
    /* Dead-Time Compensation Select bit 
       0 = Dead-time compensation is controlled by PCI Sync logic */
    PG5IOCON1bits.DTCMPSEL = 0;
    /* PWM Generator Output Mode Selection bits
       00 = PWM Generator outputs operate in Complementary mode*/
    PG5IOCON1bits.PMOD = 0;
    /* PWMxH Output Port Enable bit
       1 = PWM Generator controls the PWMxH output pin
       0 = PWM Generator does not control the PWMxH output pin */
    PG5IOCON1bits.PENH = 1;
    /* PWMxL Output Port Enable bit
       1 = PWM Generator controls the PWMxL output pin
       0 = PWM Generator does not control the PWMxL output pin */
    PG5IOCON1bits.PENL = 1;
    /* PWMxH Output Polarity bit
       1 = Output pin is active-low
       0 = Output pin is active-high*/
    PG5IOCON1bits.POLH = 0;
    /* PWMxL Output Polarity bit
       1 = Output pin is active-low
       0 = Output pin is active-high*/
    PG5IOCON1bits.POLL = 0;
    
    /* Initialize PWM GENERATOR x EVENT REGISTER */
    PG5EVT1      = 0x0000;
    /* ADC Trigger 1 Post-scaler Selection bits
       00000 = 1:1 */
    PG5EVT1bits.ADTR1PS = 0;
    /* ADC Trigger 1 Source is PGxTRIGC Compare Event Enable bit
       0 = PG5TRIGC register compare event is disabled as trigger source for 
           ADC Trigger 1 */
    PG5EVT1bits.ADTR1EN3  = 0;
    /* ADC Trigger 1 Source is PGxTRIGB Compare Event Enable bit
       0 = PGxTRIGB register compare event is disabled as trigger source for 
           ADC Trigger 1 */
    PG5EVT1bits.ADTR1EN2 = 0;    
    /* ADC Trigger 1 Source is PGxTRIGA Compare Event Enable bit
       1 = PGxTRIGA register compare event is enabled as trigger source for 
           ADC Trigger 1 */
    PG5EVT1bits.ADTR1EN1 = 1;
    /* Update Trigger Select bits
       01 = A write of the PGxDC register automatically sets the UPDATE bit*/
    PG5EVT1bits.UPDTRG = 1;
    /* PWM Generator Trigger Output Selection bits
       000 = EOC event is the PWM Generator trigger*/
    PG5EVT1bits.PGTRGSEL = 0;
    
    /* Initialize PWM GENERATOR x EVENT REGISTER */
    /* FLTIEN: PCI Fault Interrupt Enable bit
       1 = Fault interrupt is enabled */
    PG5EVT1bits.FLT1IEN = 1;
    /* PCI Current Limit Interrupt Enable bit
       0 = Current limit interrupt is disabled */
    PG5EVT1bits.CLIEN = 0;
    /* PCI Feed-Forward Interrupt Enable bit
       0 = Feed-forward interrupt is disabled */
    PG5EVT1bits.FFIEN = 0;
    /* PCI Sync Interrupt Enable bit
       0 = Sync interrupt is disabled */
    PG5EVT1bits.SIEN = 0;
    /* Interrupt Event Selection bits
       00 = Interrupts CPU at EOC
       01 = Interrupts CPU at TRIGA compare event
       10 = Interrupts CPU at ADC Trigger 1 event
       11 = Time base interrupts are disabled */
    PG5EVT1bits.IEVTSEL = 3;

        /* ADC Trigger 2 Source is PGxTRIGC Compare Event Enable bit
       0 = PGxTRIGC register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    PG5EVT2bits.ADTR2EN3 = 0;
    /* ADC Trigger 2 Source is PGxTRIGB Compare Event Enable bit
       0 = PGxTRIGB register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    PG5EVT2bits.ADTR2EN2 = 0;
    /* ADC Trigger 2 Source is PGxTRIGA Compare Event Enable bit
       0 = PGxTRIGA register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    PG5EVT2bits.ADTR2EN1 = 0;
    /* ADC Trigger 1 Offset Selection bits
       00000 = No offset */
    PG5EVT1bits.ADTR1OFS = 0;
    
    /* PWM GENERATOR x Current Limit PCI REGISTER */
    PG5CLPCI1    = 0x0000;
    /* PWM GENERATOR x Feed Forward PCI REGISTER  */
    PG5FFPCI1    = 0x0000;
    /* PWM GENERATOR x Sync PCI REGISTER */
    PG5SPCI1    = 0x0000;
    
    /* Initialize PWM GENERATOR x LEADING-EDGE BLANKING REGISTER */
    PG5LEB      = 0x0000;
    
    /* PWM PCI Source Selection bits
        0 = PWM Generator #1 output used as PCI signal */
    PG5EVT1bits.PWMPCI  = 0;
    
    /*PWM SPCI Polarity Select bit
        0 = Not inverted */
    PG5SPCI1bits.PPS = 0 ;
    /*PCI Source Selection bits
        PSS 23rd bit (0x800000) = PWM event A*/
    PG5SPCI2 = 0x800000; 
    
    /* Initialize PWM GENERATOR x PHASE REGISTER */
    PG5PHASE     = MIN_DUTY;
    /* Initialize PWM GENERATOR x DUTY CYCLE REGISTER */
    PG5DC        = LOOPTIME_TCY>>1;
    /* Initialize PWM GENERATOR x DUTY CYCLE ADJUSTMENT REGISTER */
    PG5DCA       = 0x0000;
    /* Initialize PWM GENERATOR x PERIOD REGISTER */
    PG5PER       = 0x0000;
    /* Initialize PWM GENERATOR x DEAD-TIME REGISTER */
    PG5DTbits.DTH = DEADTIME;
    /* Initialize PWM GENERATOR x DEAD-TIME REGISTER */
    PG5DTbits.DTL = DEADTIME;

    /* Initialize PWM GENERATOR x TRIGGER A REGISTER */
    PG5TRIGA     = 0x0000;
    /* Initialize PWM GENERATOR x TRIGGER B REGISTER */
    PG5TRIGB     = 0x0000;
    /* Initialize PWM GENERATOR x TRIGGER C REGISTER */
    PG5TRIGC     = 0x0000;
    
}


/**
* <B> Function: InitPWMGenerator6()    </B>
*
* @brief Function to configure PWM Module # 6
*        
* @param none.
* @return none.
* 
* @example
* <CODE> InitPWMGenerator6();     </CODE>
*
*/
void InitPWMGenerator6 (void)
{


    /* Initialize PWM GENERATOR x CONTROL REGISTER */
    PG6CON      = 0x0000;
    /* PWM Generator x Enable bit : 1 = Is enabled, 0 = Is not enabled */
    /* Ensuring PWM Generator is disabled prior to configuring module */
    PG6CONbits.ON = 0;
    /* Clock Selection bits
       0b01 = Macro uses Master clock selected by the PCLKCON.MCLKSEL bits*/
    PG6CONbits.CLKSEL = 1;
    /* PWM Mode Selection bits
        100 = Center-Aligned PWM mode */
    PG6CONbits.MODSEL = 4;
    /* Trigger Count Select bits
       000 = PWM Generator produces 1 PWM cycle after triggered */
    PG6CONbits.TRGCNT = 0;
    
    /* Initialize PWM GENERATOR x CONTROL REGISTER */
    /* Master Duty Cycle Register Select bit
       1 = Macro uses the MDC register instead of PGxDC
       0 = Macro uses the PGxDC register*/
    PG6CONbits.MDCSEL = 0;
    /* Master Period Register Select bit
       1 = Macro uses the MPER register instead of PGxPER
       0 = Macro uses the PGxPER register */
    PG6CONbits.MPERSEL = 1;
    /* MPHSEL: Master Phase Register Select bit
       1 = Macro uses the MPHASE register instead of PGxPHASE
       0 = Macro uses the PGxPHASE register */
    PG6CONbits.MPHSEL = 0;
    /* Master Update Enable bit
       1 = PWM Generator broadcasts software set/clear of UPDATE status bit and 
           EOC signal to other PWM Generators
       0 = PWM Generator does not broadcast UPDATE status bit or EOC signal */
    PG6CONbits.MSTEN = 0;
    /* PWM Buffer Update Mode Selection bits 
       Update Data registers at start of next PWM cycle if UPDATE = 1. */
    PG6CONbits.UPDMOD = 0;
    /* PWM Generator Trigger Mode Selection bits
       0b00 = PWM Generator operates in Single Trigger mode */
    PG6CONbits.TRGMOD = 1;
    /* Start of Cycle Selection bits
       1111 = TRIG bit or PCI Sync function only (no hardware trigger source selected)*/
    PG6CONbits.SOCS = 0xF;
    
    /* Clear PWM GENERATOR x STATUS REGISTER*/
    PG6STAT      = 0x0000;
    /* Initialize PWM GENERATOR x I/O CONTROL REGISTER */
    PG6IOCON2    = 0x0000;

    /* Current Limit Mode Select bit
       0 = If PCI current limit is active, then the CLDAT<1:0> bits define 
       the PWM output levels */
    PG6IOCON2bits.CLMOD = 0;
    /* Swap PWM Signals to PWMxH and PWMxL Device Pins bit 
       0 = PWMxH/L signals are mapped to their respective pins */
    PG6IOCON1bits.SWAP = 0;
    /* User Override Enable for PWMxH Pin bit
       0 = PWM Generator provides data for the PWMxH pin*/
    PG6IOCON2bits.OVRENH = 0;
    /* User Override Enable for PWMxL Pin bit
       0 = PWM Generator provides data for the PWMxL pin*/
    PG6IOCON2bits.OVRENL = 0;
    /* Data for PWMxH/PWMxL Pins if Override is Enabled bits
       If OVERENH = 1, then OVRDAT<1> provides data for PWMxH.
       If OVERENL = 1, then OVRDAT<0> provides data for PWMxL */
    PG6IOCON2bits.OVRDAT = 0;
    /* User Output Override Synchronization Control bits
       10 = User output overrides via the SWAP, OVRENL/H and OVRDAT[1:0] bits occur 
            when specified by the UPMOD[2:0] bits in the PGxCON register.*/
    PG6IOCON2bits.OSYNC = 2;
    /* Data for PWMxH/PWMxL Pins if FLT Event is Active bits
       If Fault is active, then FLTDAT<1> provides data for PWMxH.
       If Fault is active, then FLTDAT<0> provides data for PWMxL.*/
    PG6IOCON2bits.FLT1DAT = 0;
    /* Data for PWMxH/PWMxL Pins if CLMT Event is Active bits
       If current limit is active, then CLDAT<1> provides data for PWMxH.
       If current limit is active, then CLDAT<0> provides data for PWMxL.*/
    PG6IOCON2bits.CLDAT = 0;
    /* Data for PWMxH/PWMxL Pins if Feed-Forward Event is Active bits
       If feed-forward is active, then FFDAT<1> provides data for PWMxH.
       If feed-forward is active, then FFDAT<0> provides data for PWMxL.*/
    PG6IOCON2bits.FFDAT = 0;
    /* Data for PWMxH/PWMxL Pins if Debug Mode is Active and PTFRZ = 1 bits
       If Debug mode is active and PTFRZ=1,then DBDAT<1> provides PWMxH data.
       If Debug mode is active and PTFRZ=1,then DBDAT<0> provides PWMxL data. */
    PG6IOCON2bits.DBDAT = 0;
    
    /* Initialize PWM GENERATOR x I/O CONTROL REGISTER */    

    /* Time Base Capture Source Selection bits
       000 = No hardware source selected for time base capture ? software only*/
    PG6IOCON1bits.CAPSRC = 0;
    /* Dead-Time Compensation Select bit 
       0 = Dead-time compensation is controlled by PCI Sync logic */
    PG6IOCON1bits.DTCMPSEL = 0;
    /* PWM Generator Output Mode Selection bits
       00 = PWM Generator outputs operate in Complementary mode*/
    PG6IOCON1bits.PMOD = 0;
    /* PWMxH Output Port Enable bit
       1 = PWM Generator controls the PWMxH output pin
       0 = PWM Generator does not control the PWMxH output pin */
    PG6IOCON1bits.PENH = 1;
    /* PWMxL Output Port Enable bit
       1 = PWM Generator controls the PWMxL output pin
       0 = PWM Generator does not control the PWMxL output pin */
    PG6IOCON1bits.PENL = 1;
    /* PWMxH Output Polarity bit
       1 = Output pin is active-low
       0 = Output pin is active-high*/
    PG6IOCON1bits.POLH = 0;
    /* PWMxL Output Polarity bit
       1 = Output pin is active-low
       0 = Output pin is active-high*/
    PG6IOCON1bits.POLL = 0;
    
    /* Initialize PWM GENERATOR x EVENT REGISTER */
    PG6EVT1      = 0x0000;
    /* ADC Trigger 1 Post-scaler Selection bits
       00000 = 1:1 */
    PG6EVT1bits.ADTR1PS = 0;
    /* ADC Trigger 1 Source is PGxTRIGC Compare Event Enable bit
       0 = PG6TRIGC register compare event is disabled as trigger source for 
           ADC Trigger 1 */
    PG6EVT1bits.ADTR1EN3  = 0;
    /* ADC Trigger 1 Source is PGxTRIGB Compare Event Enable bit
       0 = PGxTRIGB register compare event is disabled as trigger source for 
           ADC Trigger 1 */
    PG6EVT1bits.ADTR1EN2 = 0;    
    /* ADC Trigger 1 Source is PGxTRIGA Compare Event Enable bit
       1 = PGxTRIGA register compare event is enabled as trigger source for 
           ADC Trigger 1 */
    PG6EVT1bits.ADTR1EN1 = 1;
    /* Update Trigger Select bits
       01 = A write of the PGxDC register automatically sets the UPDATE bit*/
    PG6EVT1bits.UPDTRG = 1;
    /* PWM Generator Trigger Output Selection bits
       000 = EOC event is the PWM Generator trigger*/
    PG6EVT1bits.PGTRGSEL = 0;
    
    /* Initialize PWM GENERATOR x EVENT REGISTER */
    /* FLTIEN: PCI Fault Interrupt Enable bit
       1 = Fault interrupt is enabled */
    PG6EVT1bits.FLT1IEN = 1;
    /* PCI Current Limit Interrupt Enable bit
       0 = Current limit interrupt is disabled */
    PG6EVT1bits.CLIEN = 0;
    /* PCI Feed-Forward Interrupt Enable bit
       0 = Feed-forward interrupt is disabled */
    PG6EVT1bits.FFIEN = 0;
    /* PCI Sync Interrupt Enable bit
       0 = Sync interrupt is disabled */
    PG6EVT1bits.SIEN = 0;
    /* Interrupt Event Selection bits
       00 = Interrupts CPU at EOC
       01 = Interrupts CPU at TRIGA compare event
       10 = Interrupts CPU at ADC Trigger 1 event
       11 = Time base interrupts are disabled */
    PG6EVT1bits.IEVTSEL = 3;

        /* ADC Trigger 2 Source is PGxTRIGC Compare Event Enable bit
       0 = PGxTRIGC register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    PG6EVT2bits.ADTR2EN3 = 0;
    /* ADC Trigger 2 Source is PGxTRIGB Compare Event Enable bit
       0 = PGxTRIGB register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    PG6EVT2bits.ADTR2EN2 = 0;
    /* ADC Trigger 2 Source is PGxTRIGA Compare Event Enable bit
       0 = PGxTRIGA register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    PG6EVT2bits.ADTR2EN1 = 0;
    /* ADC Trigger 1 Offset Selection bits
       00000 = No offset */
    PG6EVT1bits.ADTR1OFS = 0;
    
    /* PWM GENERATOR x Current Limit PCI REGISTER */
    PG6CLPCI1    = 0x0000;
    /* PWM GENERATOR x Feed Forward PCI REGISTER  */
    PG6FFPCI1    = 0x0000;
    /* PWM GENERATOR x Sync PCI REGISTER */
    PG6SPCI1    = 0x0000;
    
    /* Initialize PWM GENERATOR x LEADING-EDGE BLANKING REGISTER */
    PG6LEB      = 0x0000;
    
    /*PWM SPCI Polarity Select bit
        0 = Not inverted */
    PG6SPCI1bits.PPS = 0 ;
    /*PCI Source Selection bits
        PSS 23rd bit (0x800000) = PWM event A*/
    PG6SPCI2 = 0x800000; 
    
    /* Initialize PWM GENERATOR x PHASE REGISTER */
    PG6PHASE     = MIN_DUTY;
    /* Initialize PWM GENERATOR x DUTY CYCLE REGISTER */
    PG6DC        = LOOPTIME_TCY>>1;
    /* Initialize PWM GENERATOR x DUTY CYCLE ADJUSTMENT REGISTER */
    PG6DCA       = 0x0000;
    /* Initialize PWM GENERATOR x PERIOD REGISTER */
    PG6PER       = 0x0000;
    /* Initialize PWM GENERATOR x DEAD-TIME REGISTER */
    PG6DTbits.DTH = DEADTIME;
    /* Initialize PWM GENERATOR x DEAD-TIME REGISTER */
    PG6DTbits.DTL = DEADTIME;

    /* Initialize PWM GENERATOR x TRIGGER A REGISTER */
    PG6TRIGA     = 0x0000;
    /* Initialize PWM GENERATOR x TRIGGER B REGISTER */
    PG6TRIGB     = 0x0000;
    /* Initialize PWM GENERATOR x TRIGGER C REGISTER */
    PG6TRIGC     = 0x0000;
    
}

/**
* <B> Function: InitPWMGenerator7()    </B>
*
* @brief Function to configure PWM Module # 7
*        
* @param none.
* @return none.
* 
* @example
* <CODE> InitPWMGenerator7();     </CODE>
*
*/
void InitPWMGenerator7 (void)
{

    /* Initialize PWM GENERATOR x CONTROL REGISTER */
    PG7CON      = 0x0000;
    /* PWM Generator x Enable bit : 1 = Is enabled, 0 = Is not enabled */
    /* Ensuring PWM Generator is disabled prior to configuring module */
    PG7CONbits.ON = 0;
    /* Clock Selection bits
       0b01 = Macro uses Master clock selected by the PCLKCON.MCLKSEL bits*/
    PG7CONbits.CLKSEL = 1;
    /* PWM Mode Selection bits
        100 = Center-Aligned PWM mode */
    PG7CONbits.MODSEL = 4;
    /* Trigger Count Select bits
       000 = PWM Generator produces 1 PWM cycle after triggered */
    PG7CONbits.TRGCNT = 0;
    
    /* Initialize PWM GENERATOR x CONTROL REGISTER */
    /* Master Duty Cycle Register Select bit
       1 = Macro uses the MDC register instead of PGxDC
       0 = Macro uses the PGxDC register*/
    PG7CONbits.MDCSEL = 0;
    /* Master Period Register Select bit
       1 = Macro uses the MPER register instead of PGxPER
       0 = Macro uses the PGxPER register */
    PG7CONbits.MPERSEL = 1;
    /* MPHSEL: Master Phase Register Select bit
       1 = Macro uses the MPHASE register instead of PGxPHASE
       0 = Macro uses the PGxPHASE register */
    PG7CONbits.MPHSEL = 0;
    /* Master Update Enable bit
       1 = PWM Generator broadcasts software set/clear of UPDATE status bit and 
           EOC signal to other PWM Generators
       0 = PWM Generator does not broadcast UPDATE status bit or EOC signal */
    PG7CONbits.MSTEN = 0;
    /* PWM Buffer Update Mode Selection bits 
       Update Data registers at start of next PWM cycle if UPDATE = 1. */
    PG7CONbits.UPDMOD = 0;
    /* PWM Generator Trigger Mode Selection bits
       0b00 = PWM Generator operates in Single Trigger mode */
    PG7CONbits.TRGMOD = 1;
    /* Start of Cycle Selection bits
       1111 = TRIG bit or PCI Sync function only (no hardware trigger source selected)*/
    PG7CONbits.SOCS = 0xF;
    
    /* Clear PWM GENERATOR x STATUS REGISTER*/
    PG7STAT      = 0x0000;
    /* Initialize PWM GENERATOR x I/O CONTROL REGISTER */
    PG7IOCON2    = 0x0000;

    /* Current Limit Mode Select bit
       0 = If PCI current limit is active, then the CLDAT<1:0> bits define 
       the PWM output levels */
    PG7IOCON2bits.CLMOD = 0;
    /* Swap PWM Signals to PWMxH and PWMxL Device Pins bit 
       0 = PWMxH/L signals are mapped to their respective pins */
    PG7IOCON1bits.SWAP = 0;
    /* User Override Enable for PWMxH Pin bit
       0 = PWM Generator provides data for the PWMxH pin*/
    PG7IOCON2bits.OVRENH = 0;
    /* User Override Enable for PWMxL Pin bit
       0 = PWM Generator provides data for the PWMxL pin*/
    PG7IOCON2bits.OVRENL = 0;
    /* Data for PWMxH/PWMxL Pins if Override is Enabled bits
       If OVERENH = 1, then OVRDAT<1> provides data for PWMxH.
       If OVERENL = 1, then OVRDAT<0> provides data for PWMxL */
    PG7IOCON2bits.OVRDAT = 0;
    /* User Output Override Synchronization Control bits
       10 = User output overrides via the SWAP, OVRENL/H and OVRDAT[1:0] bits occur 
            when specified by the UPMOD[2:0] bits in the PGxCON register.*/
    PG7IOCON2bits.OSYNC = 2;
    /* Data for PWMxH/PWMxL Pins if FLT Event is Active bits
       If Fault is active, then FLTDAT<1> provides data for PWMxH.
       If Fault is active, then FLTDAT<0> provides data for PWMxL.*/
    PG7IOCON2bits.FLT1DAT = 0;
    /* Data for PWMxH/PWMxL Pins if CLMT Event is Active bits
       If current limit is active, then CLDAT<1> provides data for PWMxH.
       If current limit is active, then CLDAT<0> provides data for PWMxL.*/
    PG7IOCON2bits.CLDAT = 0;
    /* Data for PWMxH/PWMxL Pins if Feed-Forward Event is Active bits
       If feed-forward is active, then FFDAT<1> provides data for PWMxH.
       If feed-forward is active, then FFDAT<0> provides data for PWMxL.*/
    PG7IOCON2bits.FFDAT = 0;
    /* Data for PWMxH/PWMxL Pins if Debug Mode is Active and PTFRZ = 1 bits
       If Debug mode is active and PTFRZ=1,then DBDAT<1> provides PWMxH data.
       If Debug mode is active and PTFRZ=1,then DBDAT<0> provides PWMxL data. */
    PG7IOCON2bits.DBDAT = 0;
    
    /* Initialize PWM GENERATOR x I/O CONTROL REGISTER */    

    /* Time Base Capture Source Selection bits
       000 = No hardware source selected for time base capture ? software only*/
    PG7IOCON1bits.CAPSRC = 0;
    /* Dead-Time Compensation Select bit 
       0 = Dead-time compensation is controlled by PCI Sync logic */
    PG7IOCON1bits.DTCMPSEL = 0;
    /* PWM Generator Output Mode Selection bits
       00 = PWM Generator outputs operate in Complementary mode*/
    PG7IOCON1bits.PMOD = 0;
    /* PWMxH Output Port Enable bit
       1 = PWM Generator controls the PWMxH output pin
       0 = PWM Generator does not control the PWMxH output pin */
    PG7IOCON1bits.PENH = 1;
    /* PWMxL Output Port Enable bit
       1 = PWM Generator controls the PWMxL output pin
       0 = PWM Generator does not control the PWMxL output pin */
    PG7IOCON1bits.PENL = 1;
    /* PWMxH Output Polarity bit
       1 = Output pin is active-low
       0 = Output pin is active-high*/
    PG7IOCON1bits.POLH = 0;
    /* PWMxL Output Polarity bit
       1 = Output pin is active-low
       0 = Output pin is active-high*/
    PG7IOCON1bits.POLL = 0;
    
    /* Initialize PWM GENERATOR x EVENT REGISTER */
    PG7EVT1      = 0x0000;
    /* ADC Trigger 1 Post-scaler Selection bits
       00000 = 1:1 */
    PG7EVT1bits.ADTR1PS = 0;
    /* ADC Trigger 1 Source is PGxTRIGC Compare Event Enable bit
       0 = PG7TRIGC register compare event is disabled as trigger source for 
           ADC Trigger 1 */
    PG7EVT1bits.ADTR1EN3  = 0;
    /* ADC Trigger 1 Source is PGxTRIGB Compare Event Enable bit
       0 = PGxTRIGB register compare event is disabled as trigger source for 
           ADC Trigger 1 */
    PG7EVT1bits.ADTR1EN2 = 0;    
    /* ADC Trigger 1 Source is PGxTRIGA Compare Event Enable bit
       1 = PGxTRIGA register compare event is enabled as trigger source for 
           ADC Trigger 1 */
    PG7EVT1bits.ADTR1EN1 = 1;
    /* Update Trigger Select bits
       01 = A write of the PGxDC register automatically sets the UPDATE bit*/
    PG7EVT1bits.UPDTRG = 1;
    /* PWM Generator Trigger Output Selection bits
       000 = EOC event is the PWM Generator trigger*/
    PG7EVT1bits.PGTRGSEL = 0;
    
    /* Initialize PWM GENERATOR x EVENT REGISTER */
    /* FLTIEN: PCI Fault Interrupt Enable bit
       1 = Fault interrupt is enabled */
    PG7EVT1bits.FLT1IEN = 1;
    /* PCI Current Limit Interrupt Enable bit
       0 = Current limit interrupt is disabled */
    PG7EVT1bits.CLIEN = 0;
    /* PCI Feed-Forward Interrupt Enable bit
       0 = Feed-forward interrupt is disabled */
    PG7EVT1bits.FFIEN = 0;
    /* PCI Sync Interrupt Enable bit
       0 = Sync interrupt is disabled */
    PG7EVT1bits.SIEN = 0;
    /* Interrupt Event Selection bits
       00 = Interrupts CPU at EOC
       01 = Interrupts CPU at TRIGA compare event
       10 = Interrupts CPU at ADC Trigger 1 event
       11 = Time base interrupts are disabled */
    PG7EVT1bits.IEVTSEL = 3;

        /* ADC Trigger 2 Source is PGxTRIGC Compare Event Enable bit
       0 = PGxTRIGC register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    PG7EVT2bits.ADTR2EN3 = 0;
    /* ADC Trigger 2 Source is PGxTRIGB Compare Event Enable bit
       0 = PGxTRIGB register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    PG7EVT2bits.ADTR2EN2 = 0;
    /* ADC Trigger 2 Source is PGxTRIGA Compare Event Enable bit
       0 = PGxTRIGA register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    PG7EVT2bits.ADTR2EN1 = 0;
    /* ADC Trigger 1 Offset Selection bits
       00000 = No offset */
    PG7EVT1bits.ADTR1OFS = 0;
    
    /* PWM GENERATOR x Current Limit PCI REGISTER */
    PG7CLPCI1    = 0x0000;
    /* PWM GENERATOR x Feed Forward PCI REGISTER  */
    PG7FFPCI1    = 0x0000;
    /* PWM GENERATOR x Sync PCI REGISTER */
    PG7SPCI1    = 0x0000;
    
    /* Initialize PWM GENERATOR x LEADING-EDGE BLANKING REGISTER */
    PG7LEB      = 0x0000;
    
    /*PWM SPCI Polarity Select bit
        0 = Not inverted */
    PG7SPCI1bits.PPS = 0 ;
    /*PCI Source Selection bits
        PSS 24th bit (0x1000000) = PWM event B*/
    PG7SPCI2 = 0x1000000; 
    
    /* Initialize PWM GENERATOR x PHASE REGISTER */
    PG7PHASE     = MIN_DUTY;
    /* Initialize PWM GENERATOR x DUTY CYCLE REGISTER */
    PG7DC        = LOOPTIME_TCY>>1;
    /* Initialize PWM GENERATOR x DUTY CYCLE ADJUSTMENT REGISTER */
    PG7DCA       = 0x0000;
    /* Initialize PWM GENERATOR x PERIOD REGISTER */
    PG7PER       = 0x0000;
    /* Initialize PWM GENERATOR x DEAD-TIME REGISTER */
    PG7DTbits.DTH = DEADTIME;
    /* Initialize PWM GENERATOR x DEAD-TIME REGISTER */
    PG7DTbits.DTL = DEADTIME;

    /* Initialize PWM GENERATOR x TRIGGER A REGISTER */
    PG7TRIGA     = 0x0000;
    /* Initialize PWM GENERATOR x TRIGGER B REGISTER */
    PG7TRIGB     = 0x0000;
    /* Initialize PWM GENERATOR x TRIGGER C REGISTER */
    PG7TRIGC     = 0x0000;
    
}

/**
* <B> Function: InitPWMGenerator8()    </B>
*
* @brief Function to configure PWM Module # 8
*        
* @param none.
* @return none.
* 
* @example
* <CODE> InitPWMGenerator8();     </CODE>
*
*/
void InitPWMGenerator8 (void)
{


    /* Initialize PWM GENERATOR x CONTROL REGISTER */
    PG8CON      = 0x0000;
    /* PWM Generator x Enable bit : 1 = Is enabled, 0 = Is not enabled */
    /* Ensuring PWM Generator is disabled prior to configuring module */
    PG8CONbits.ON = 0;
    /* Clock Selection bits
       0b01 = Macro uses Master clock selected by the PCLKCON.MCLKSEL bits*/
    PG8CONbits.CLKSEL = 1;
    /* PWM Mode Selection bits
        100 = Center-Aligned PWM mode */
    PG8CONbits.MODSEL = 4;
    /* Trigger Count Select bits
       000 = PWM Generator produces 1 PWM cycle after triggered */
    PG8CONbits.TRGCNT = 0;
    
    /* Initialize PWM GENERATOR x CONTROL REGISTER */
    /* Master Duty Cycle Register Select bit
       1 = Macro uses the MDC register instead of PGxDC
       0 = Macro uses the PGxDC register*/
    PG8CONbits.MDCSEL = 0;
    /* Master Period Register Select bit
       1 = Macro uses the MPER register instead of PGxPER
       0 = Macro uses the PGxPER register */
    PG8CONbits.MPERSEL = 1;
    /* MPHSEL: Master Phase Register Select bit
       1 = Macro uses the MPHASE register instead of PGxPHASE
       0 = Macro uses the PGxPHASE register */
    PG8CONbits.MPHSEL = 0;
    /* Master Update Enable bit
       1 = PWM Generator broadcasts software set/clear of UPDATE status bit and 
           EOC signal to other PWM Generators
       0 = PWM Generator does not broadcast UPDATE status bit or EOC signal */
    PG8CONbits.MSTEN = 0;
    /* PWM Buffer Update Mode Selection bits 
       Update Data registers at start of next PWM cycle if UPDATE = 1. */
    PG8CONbits.UPDMOD = 0;
    /* PWM Generator Trigger Mode Selection bits
       0b00 = PWM Generator operates in Single Trigger mode */
    PG8CONbits.TRGMOD = 1;
    /* Start of Cycle Selection bits
       1111 = TRIG bit or PCI Sync function only (no hardware trigger source selected)*/
    PG8CONbits.SOCS = 0xF;
    
    /* Clear PWM GENERATOR x STATUS REGISTER*/
    PG8STAT      = 0x0000;
    /* Initialize PWM GENERATOR x I/O CONTROL REGISTER */
    PG8IOCON2    = 0x0000;

    /* Current Limit Mode Select bit
       0 = If PCI current limit is active, then the CLDAT<1:0> bits define 
       the PWM output levels */
    PG8IOCON2bits.CLMOD = 0;
    /* Swap PWM Signals to PWMxH and PWMxL Device Pins bit 
       0 = PWMxH/L signals are mapped to their respective pins */
    PG8IOCON1bits.SWAP = 0;
    /* User Override Enable for PWMxH Pin bit
       0 = PWM Generator provides data for the PWMxH pin*/
    PG8IOCON2bits.OVRENH = 0;
    /* User Override Enable for PWMxL Pin bit
       0 = PWM Generator provides data for the PWMxL pin*/
    PG8IOCON2bits.OVRENL = 0;
    /* Data for PWMxH/PWMxL Pins if Override is Enabled bits
       If OVERENH = 1, then OVRDAT<1> provides data for PWMxH.
       If OVERENL = 1, then OVRDAT<0> provides data for PWMxL */
    PG8IOCON2bits.OVRDAT = 0;
    /* User Output Override Synchronization Control bits
       10 = User output overrides via the SWAP, OVRENL/H and OVRDAT[1:0] bits occur 
            when specified by the UPMOD[2:0] bits in the PGxCON register.*/
    PG8IOCON2bits.OSYNC = 2;
    /* Data for PWMxH/PWMxL Pins if FLT Event is Active bits
       If Fault is active, then FLTDAT<1> provides data for PWMxH.
       If Fault is active, then FLTDAT<0> provides data for PWMxL.*/
    PG8IOCON2bits.FLT1DAT = 0;
    /* Data for PWMxH/PWMxL Pins if CLMT Event is Active bits
       If current limit is active, then CLDAT<1> provides data for PWMxH.
       If current limit is active, then CLDAT<0> provides data for PWMxL.*/
    PG8IOCON2bits.CLDAT = 0;
    /* Data for PWMxH/PWMxL Pins if Feed-Forward Event is Active bits
       If feed-forward is active, then FFDAT<1> provides data for PWMxH.
       If feed-forward is active, then FFDAT<0> provides data for PWMxL.*/
    PG8IOCON2bits.FFDAT = 0;
    /* Data for PWMxH/PWMxL Pins if Debug Mode is Active and PTFRZ = 1 bits
       If Debug mode is active and PTFRZ=1,then DBDAT<1> provides PWMxH data.
       If Debug mode is active and PTFRZ=1,then DBDAT<0> provides PWMxL data. */
    PG8IOCON2bits.DBDAT = 0;
    
    /* Initialize PWM GENERATOR x I/O CONTROL REGISTER */    

    /* Time Base Capture Source Selection bits
       000 = No hardware source selected for time base capture ? software only*/
    PG8IOCON1bits.CAPSRC = 0;
    /* Dead-Time Compensation Select bit 
       0 = Dead-time compensation is controlled by PCI Sync logic */
    PG8IOCON1bits.DTCMPSEL = 0;
    /* PWM Generator Output Mode Selection bits
       00 = PWM Generator outputs operate in Complementary mode*/
    PG8IOCON1bits.PMOD = 0;
    /* PWMxH Output Port Enable bit
       1 = PWM Generator controls the PWMxH output pin
       0 = PWM Generator does not control the PWMxH output pin */
    PG8IOCON1bits.PENH = 1;
    /* PWMxL Output Port Enable bit
       1 = PWM Generator controls the PWMxL output pin
       0 = PWM Generator does not control the PWMxL output pin */
    PG8IOCON1bits.PENL = 1;
    /* PWMxH Output Polarity bit
       1 = Output pin is active-low
       0 = Output pin is active-high*/
    PG8IOCON1bits.POLH = 0;
    /* PWMxL Output Polarity bit
       1 = Output pin is active-low
       0 = Output pin is active-high*/
    PG8IOCON1bits.POLL = 0;
    
    /* Initialize PWM GENERATOR x EVENT REGISTER */
    PG8EVT1      = 0x0000;
    /* ADC Trigger 1 Post-scaler Selection bits
       00000 = 1:1 */
    PG8EVT1bits.ADTR1PS = 0;
    /* ADC Trigger 1 Source is PGxTRIGC Compare Event Enable bit
       0 = PG8TRIGC register compare event is disabled as trigger source for 
           ADC Trigger 1 */
    PG8EVT1bits.ADTR1EN3  = 0;
    /* ADC Trigger 1 Source is PGxTRIGB Compare Event Enable bit
       0 = PGxTRIGB register compare event is disabled as trigger source for 
           ADC Trigger 1 */
    PG8EVT1bits.ADTR1EN2 = 0;    
    /* ADC Trigger 1 Source is PGxTRIGA Compare Event Enable bit
       1 = PGxTRIGA register compare event is enabled as trigger source for 
           ADC Trigger 1 */
    PG8EVT1bits.ADTR1EN1 = 1;
    /* Update Trigger Select bits
       01 = A write of the PGxDC register automatically sets the UPDATE bit*/
    PG8EVT1bits.UPDTRG = 1;
    /* PWM Generator Trigger Output Selection bits
       000 = EOC event is the PWM Generator trigger*/
    PG8EVT1bits.PGTRGSEL = 0;
    
    /* Initialize PWM GENERATOR x EVENT REGISTER */
    /* FLTIEN: PCI Fault Interrupt Enable bit
       1 = Fault interrupt is enabled */
    PG8EVT1bits.FLT1IEN = 1;
    /* PCI Current Limit Interrupt Enable bit
       0 = Current limit interrupt is disabled */
    PG8EVT1bits.CLIEN = 0;
    /* PCI Feed-Forward Interrupt Enable bit
       0 = Feed-forward interrupt is disabled */
    PG8EVT1bits.FFIEN = 0;
    /* PCI Sync Interrupt Enable bit
       0 = Sync interrupt is disabled */
    PG8EVT1bits.SIEN = 0;
    /* Interrupt Event Selection bits
       00 = Interrupts CPU at EOC
       01 = Interrupts CPU at TRIGA compare event
       10 = Interrupts CPU at ADC Trigger 1 event
       11 = Time base interrupts are disabled */
    PG8EVT1bits.IEVTSEL = 3;

        /* ADC Trigger 2 Source is PGxTRIGC Compare Event Enable bit
       0 = PGxTRIGC register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    PG8EVT2bits.ADTR2EN3 = 0;
    /* ADC Trigger 2 Source is PGxTRIGB Compare Event Enable bit
       0 = PGxTRIGB register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    PG8EVT2bits.ADTR2EN2 = 0;
    /* ADC Trigger 2 Source is PGxTRIGA Compare Event Enable bit
       0 = PGxTRIGA register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    PG8EVT2bits.ADTR2EN1 = 0;
    /* ADC Trigger 1 Offset Selection bits
       00000 = No offset */
    PG8EVT1bits.ADTR1OFS = 0;
    
    /* PWM GENERATOR x Current Limit PCI REGISTER */
    PG8CLPCI1    = 0x0000;
    /* PWM GENERATOR x Feed Forward PCI REGISTER  */
    PG8FFPCI1    = 0x0000;
    /* PWM GENERATOR x Sync PCI REGISTER */
    PG8SPCI1    = 0x0000;
    
    /* Initialize PWM GENERATOR x LEADING-EDGE BLANKING REGISTER */
    PG8LEB      = 0x0000;
    
    /*PWM SPCI Polarity Select bit
        0 = Not inverted */
    PG8SPCI1bits.PPS = 0 ;
    /*PCI Source Selection bits
        PSS 24th bit (0x1000000) = PWM event B*/
    PG8SPCI2 = 0x1000000; 
    
    /* Initialize PWM GENERATOR x PHASE REGISTER */
    PG8PHASE     = MIN_DUTY;
    /* Initialize PWM GENERATOR x DUTY CYCLE REGISTER */
    PG8DC        = LOOPTIME_TCY>>1;
    /* Initialize PWM GENERATOR x DUTY CYCLE ADJUSTMENT REGISTER */
    PG8DCA       = 0x0000;
    /* Initialize PWM GENERATOR x PERIOD REGISTER */
    PG8PER       = 0x0000;
    /* Initialize PWM GENERATOR x DEAD-TIME REGISTER */
    PG8DTbits.DTH = DEADTIME;
    /* Initialize PWM GENERATOR x DEAD-TIME REGISTER */
    PG8DTbits.DTL = DEADTIME;

    /* Initialize PWM GENERATOR x TRIGGER A REGISTER */
    PG8TRIGA     = 0x0000;
    /* Initialize PWM GENERATOR x TRIGGER B REGISTER */
    PG8TRIGB     = 0x0000;
    /* Initialize PWM GENERATOR x TRIGGER C REGISTER */
    PG8TRIGC     = 0x0000;
    
}

/**
* <B> Function: InitAuxPWMGenerator1()    </B>
*
* @brief Function to configure APWM Module # 1
*        
* @param none.
* @return none.
* 
* @example
* <CODE> InitAuxPWMGenerator1 ();     </CODE>
*
*/
void InitAuxPWMGenerator1 (void)
{

    /* Initialize PWM GENERATOR x CONTROL REGISTER */
    APG1CON      = 0x0000;
    /* PWM Generator x Enable bit : 1 = Is enabled, 0 = Is not enabled */
    /* Ensuring PWM Generator is disabled prior to configuring module */
    APG1CONbits.ON = 0;
    /* Clock Selection bits
       0b01 = Macro uses Master clock selected by the PCLKCON.MCLKSEL bits*/
    APG1CONbits.CLKSEL = 1;
    /* PWM Mode Selection bits
        100 = Center-Aligned PWM mode */
    APG1CONbits.MODSEL = 4;
    /* Trigger Count Select bits
       000 = PWM Generator produces 1 PWM cycle after triggered */
    APG1CONbits.TRGCNT = 0;
    
    /* Initialize PWM GENERATOR x CONTROL REGISTER */
    /* Master Duty Cycle Register Select bit
       1 = Macro uses the MDC register instead of PGxDC
       0 = Macro uses the PGxDC register*/
    APG1CONbits.MDCSEL = 0;
    /* Master Period Register Select bit
       1 = Macro uses the MPER register instead of PGxPER
       0 = Macro uses the PGxPER register */
    APG1CONbits.MPERSEL = 1;
    /* MPHSEL: Master Phase Register Select bit
       1 = Macro uses the MPHASE register instead of PGxPHASE
       0 = Macro uses the PGxPHASE register */
    APG1CONbits.MPHSEL = 0;
    /* Master Update Enable bit
       1 = PWM Generator broadcasts software set/clear of UPDATE status bit and 
           EOC signal to other PWM Generators
       0 = PWM Generator does not broadcast UPDATE status bit or EOC signal */
    APG1CONbits.MSTEN = 0;
    /* PWM Buffer Update Mode Selection bits 
       Update Data registers at start of next PWM cycle if UPDATE = 1. */
    APG1CONbits.UPDMOD = 0;
    /* PWM Generator Trigger Mode Selection bits
       0b00 = PWM Generator operates in Single Trigger mode */
    APG1CONbits.TRGMOD = 1;
    /* Start of Cycle Selection bits
       1111 = TRIG bit or PCI Sync function only (no hardware trigger source selected)*/
    APG1CONbits.SOCS = 0xF;
    
    /* Clear PWM GENERATOR x STATUS REGISTER*/
    APG1STAT      = 0x0000;
    /* Initialize PWM GENERATOR x I/O CONTROL REGISTER */
    APG1IOCON2    = 0x0000;

    /* Current Limit Mode Select bit
       0 = If PCI current limit is active, then the CLDAT<1:0> bits define 
       the PWM output levels */
    APG1IOCON2bits.CLMOD = 0;
    /* Swap PWM Signals to PWMxH and PWMxL Device Pins bit 
       0 = PWMxH/L signals are mapped to their respective pins */
    APG1IOCON1bits.SWAP = 0;
    /* User Override Enable for PWMxH Pin bit
       0 = PWM Generator provides data for the PWMxH pin*/
    APG1IOCON2bits.OVRENH = 0;
    /* User Override Enable for PWMxL Pin bit
       0 = PWM Generator provides data for the PWMxL pin*/
    APG1IOCON2bits.OVRENL = 0;
    /* Data for PWMxH/PWMxL Pins if Override is Enabled bits
       If OVERENH = 1, then OVRDAT<1> provides data for PWMxH.
       If OVERENL = 1, then OVRDAT<0> provides data for PWMxL */
    APG1IOCON2bits.OVRDAT = 0;
    /* User Output Override Synchronization Control bits
       10 = User output overrides via the SWAP, OVRENL/H and OVRDAT[1:0] bits occur 
            when specified by the UPMOD[2:0] bits in the PGxCON register.*/
    APG1IOCON2bits.OSYNC = 2;
    /* Data for PWMxH/PWMxL Pins if FLT Event is Active bits
       If Fault is active, then FLTDAT<1> provides data for PWMxH.
       If Fault is active, then FLTDAT<0> provides data for PWMxL.*/
    APG1IOCON2bits.FLT1DAT = 0;
    /* Data for PWMxH/PWMxL Pins if CLMT Event is Active bits
       If current limit is active, then CLDAT<1> provides data for PWMxH.
       If current limit is active, then CLDAT<0> provides data for PWMxL.*/
    APG1IOCON2bits.CLDAT = 0;
    /* Data for PWMxH/PWMxL Pins if Feed-Forward Event is Active bits
       If feed-forward is active, then FFDAT<1> provides data for PWMxH.
       If feed-forward is active, then FFDAT<0> provides data for PWMxL.*/
    APG1IOCON2bits.FFDAT = 0;
    /* Data for PWMxH/PWMxL Pins if Debug Mode is Active and PTFRZ = 1 bits
       If Debug mode is active and PTFRZ=1,then DBDAT<1> provides PWMxH data.
       If Debug mode is active and PTFRZ=1,then DBDAT<0> provides PWMxL data. */
    APG1IOCON2bits.DBDAT = 0;
    
    /* Initialize PWM GENERATOR x I/O CONTROL REGISTER */    

    /* Time Base Capture Source Selection bits
       000 = No hardware source selected for time base capture ? software only*/
    APG1IOCON1bits.CAPSRC = 0;
    /* Dead-Time Compensation Select bit 
       0 = Dead-time compensation is controlled by PCI Sync logic */
    APG1IOCON1bits.DTCMPSEL = 0;
    /* PWM Generator Output Mode Selection bits
       00 = PWM Generator outputs operate in Complementary mode*/
    APG1IOCON1bits.PMOD = 0;
    /* PWMxH Output Port Enable bit
       1 = PWM Generator controls the PWMxH output pin
       0 = PWM Generator does not control the PWMxH output pin */
    APG1IOCON1bits.PENH = 1;
    /* PWMxL Output Port Enable bit
       1 = PWM Generator controls the PWMxL output pin
       0 = PWM Generator does not control the PWMxL output pin */
    APG1IOCON1bits.PENL = 1;
    /* PWMxH Output Polarity bit
       1 = Output pin is active-low
       0 = Output pin is active-high*/
    APG1IOCON1bits.POLH = 0;
    /* PWMxL Output Polarity bit
       1 = Output pin is active-low
       0 = Output pin is active-high*/
    APG1IOCON1bits.POLL = 0;
    
    /* Initialize PWM GENERATOR x EVENT REGISTER */
    APG1EVT1      = 0x0000;
    /* ADC Trigger 1 Post-scaler Selection bits
       00000 = 1:1 */
    APG1EVT1bits.ADTR1PS = 0;
    /* ADC Trigger 1 Source is PGxTRIGC Compare Event Enable bit
       0 = APG1TRIGC register compare event is disabled as trigger source for 
           ADC Trigger 1 */
    APG1EVT1bits.ADTR1EN3  = 0;
    /* ADC Trigger 1 Source is PGxTRIGB Compare Event Enable bit
       0 = PGxTRIGB register compare event is disabled as trigger source for 
           ADC Trigger 1 */
    APG1EVT1bits.ADTR1EN2 = 0;    
    /* ADC Trigger 1 Source is PGxTRIGA Compare Event Enable bit
       1 = PGxTRIGA register compare event is enabled as trigger source for 
           ADC Trigger 1 */
    APG1EVT1bits.ADTR1EN1 = 1;
    /* Update Trigger Select bits
       01 = A write of the PGxDC register automatically sets the UPDATE bit*/
    APG1EVT1bits.UPDTRG = 1;
    /* PWM Generator Trigger Output Selection bits
       000 = EOC event is the PWM Generator trigger*/
    APG1EVT1bits.PGTRGSEL = 0;
    
    /* Initialize PWM GENERATOR x EVENT REGISTER */
    /* FLTIEN: PCI Fault Interrupt Enable bit
       1 = Fault interrupt is enabled */
    APG1EVT1bits.FLT1IEN = 1;
    /* PCI Current Limit Interrupt Enable bit
       0 = Current limit interrupt is disabled */
    APG1EVT1bits.CLIEN = 0;
    /* PCI Feed-Forward Interrupt Enable bit
       0 = Feed-forward interrupt is disabled */
    APG1EVT1bits.FFIEN = 0;
    /* PCI Sync Interrupt Enable bit
       0 = Sync interrupt is disabled */
    APG1EVT1bits.SIEN = 0;
    /* Interrupt Event Selection bits
       00 = Interrupts CPU at EOC
       01 = Interrupts CPU at TRIGA compare event
       10 = Interrupts CPU at ADC Trigger 1 event
       11 = Time base interrupts are disabled */
    APG1EVT1bits.IEVTSEL = 3;

        /* ADC Trigger 2 Source is PGxTRIGC Compare Event Enable bit
       0 = PGxTRIGC register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    APG1EVT2bits.ADTR2EN3 = 0;
    /* ADC Trigger 2 Source is PGxTRIGB Compare Event Enable bit
       0 = PGxTRIGB register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    APG1EVT2bits.ADTR2EN2 = 0;
    /* ADC Trigger 2 Source is PGxTRIGA Compare Event Enable bit
       0 = PGxTRIGA register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    APG1EVT2bits.ADTR2EN1 = 0;
    /* ADC Trigger 1 Offset Selection bits
       00000 = No offset */
    APG1EVT1bits.ADTR1OFS = 0;
    
    /* PWM GENERATOR x Current Limit PCI REGISTER */
    APG1CLPCI1    = 0x0000;
    /* PWM GENERATOR x Feed Forward PCI REGISTER  */
    APG1FFPCI1    = 0x0000;
    /* PWM GENERATOR x Sync PCI REGISTER */
    APG1SPCI1    = 0x0000;
    
    /* Initialize PWM GENERATOR x LEADING-EDGE BLANKING REGISTER */
    APG1LEB      = 0x0000;
    
    /*PWM SPCI Polarity Select bit
        0 = Not inverted */
    APG1SPCI1bits.PPS = 0 ;
    /*PCI Source Selection bits
        PSS 24th bit (0x1000000) = PWM event B*/
    APG1SPCI2 = 0x1000000; 
    
    /* Initialize PWM GENERATOR x PHASE REGISTER */
    APG1PHASE     = MIN_DUTY;
    /* Initialize PWM GENERATOR x DUTY CYCLE REGISTER */
    APG1DC        = LOOPTIME_TCY>>1;
    /* Initialize PWM GENERATOR x DUTY CYCLE ADJUSTMENT REGISTER */
    APG1DCA       = 0x0000;
    /* Initialize PWM GENERATOR x PERIOD REGISTER */
    APG1PER       = 0x0000;
    /* Initialize PWM GENERATOR x DEAD-TIME REGISTER */
    APG1DTbits.DTH = DEADTIME;
    /* Initialize PWM GENERATOR x DEAD-TIME REGISTER */
    APG1DTbits.DTL = DEADTIME;

    /* Initialize PWM GENERATOR x TRIGGER A REGISTER */
    APG1TRIGA     = 0x0000;
    /* Initialize PWM GENERATOR x TRIGGER B REGISTER */
    APG1TRIGB     = 0x0000;
    /* Initialize PWM GENERATOR x TRIGGER C REGISTER */
    APG1TRIGC     = 0x0000;
    
} 

/**
* <B> Function: InitAuxPWMGenerator2()    </B>
*
* @brief Function to configure APWM Module # 2
*        
* @param none.
* @return none.
* 
* @example
* <CODE> InitAuxPWMGenerator2 ();     </CODE>
*
*/
void InitAuxPWMGenerator2 (void)
{

    /* Initialize PWM GENERATOR x CONTROL REGISTER */
    APG2CON      = 0x0000;
    /* PWM Generator x Enable bit : 1 = Is enabled, 0 = Is not enabled */
    /* Ensuring PWM Generator is disabled prior to configuring module */
    APG2CONbits.ON = 0;
    /* Clock Selection bits
       0b01 = Macro uses Master clock selected by the PCLKCON.MCLKSEL bits*/
    APG2CONbits.CLKSEL = 1;
    /* PWM Mode Selection bits
        100 = Center-Aligned PWM mode */
    APG2CONbits.MODSEL = 4;
    /* Trigger Count Select bits
       000 = PWM Generator produces 1 PWM cycle after triggered */
    APG2CONbits.TRGCNT = 0;
    
    /* Initialize PWM GENERATOR x CONTROL REGISTER */
    /* Master Duty Cycle Register Select bit
       1 = Macro uses the MDC register instead of PGxDC
       0 = Macro uses the PGxDC register*/
    APG2CONbits.MDCSEL = 0;
    /* Master Period Register Select bit
       1 = Macro uses the MPER register instead of PGxPER
       0 = Macro uses the PGxPER register */
    APG2CONbits.MPERSEL = 1;
    /* MPHSEL: Master Phase Register Select bit
       1 = Macro uses the MPHASE register instead of PGxPHASE
       0 = Macro uses the PGxPHASE register */
    APG2CONbits.MPHSEL = 0;
    /* Master Update Enable bit
       1 = PWM Generator broadcasts software set/clear of UPDATE status bit and 
           EOC signal to other PWM Generators
       0 = PWM Generator does not broadcast UPDATE status bit or EOC signal */
    APG2CONbits.MSTEN = 0;
    /* PWM Buffer Update Mode Selection bits 
       Update Data registers at start of next PWM cycle if UPDATE = 1. */
    APG2CONbits.UPDMOD = 0;
    /* PWM Generator Trigger Mode Selection bits
       0b00 = PWM Generator operates in Single Trigger mode */
    APG2CONbits.TRGMOD = 1;
    /* Start of Cycle Selection bits
       1111 = TRIG bit or PCI Sync function only (no hardware trigger source selected)*/
    APG2CONbits.SOCS = 0xF;
    
    /* Clear PWM GENERATOR x STATUS REGISTER*/
    APG2STAT      = 0x0000;
    /* Initialize PWM GENERATOR x I/O CONTROL REGISTER */
    APG2IOCON2    = 0x0000;

    /* Current Limit Mode Select bit
       0 = If PCI current limit is active, then the CLDAT<1:0> bits define 
       the PWM output levels */
    APG2IOCON2bits.CLMOD = 0;
    /* Swap PWM Signals to PWMxH and PWMxL Device Pins bit 
       0 = PWMxH/L signals are mapped to their respective pins */
    APG2IOCON1bits.SWAP = 0;
    /* User Override Enable for PWMxH Pin bit
       0 = PWM Generator provides data for the PWMxH pin*/
    APG2IOCON2bits.OVRENH = 0;
    /* User Override Enable for PWMxL Pin bit
       0 = PWM Generator provides data for the PWMxL pin*/
    APG2IOCON2bits.OVRENL = 0;
    /* Data for PWMxH/PWMxL Pins if Override is Enabled bits
       If OVERENH = 1, then OVRDAT<1> provides data for PWMxH.
       If OVERENL = 1, then OVRDAT<0> provides data for PWMxL */
    APG2IOCON2bits.OVRDAT = 0;
    /* User Output Override Synchronization Control bits
       10 = User output overrides via the SWAP, OVRENL/H and OVRDAT[1:0] bits occur 
            when specified by the UPMOD[2:0] bits in the PGxCON register.*/
    APG2IOCON2bits.OSYNC = 2;
    /* Data for PWMxH/PWMxL Pins if FLT Event is Active bits
       If Fault is active, then FLTDAT<1> provides data for PWMxH.
       If Fault is active, then FLTDAT<0> provides data for PWMxL.*/
    APG2IOCON2bits.FLT1DAT = 0;
    /* Data for PWMxH/PWMxL Pins if CLMT Event is Active bits
       If current limit is active, then CLDAT<1> provides data for PWMxH.
       If current limit is active, then CLDAT<0> provides data for PWMxL.*/
    APG2IOCON2bits.CLDAT = 0;
    /* Data for PWMxH/PWMxL Pins if Feed-Forward Event is Active bits
       If feed-forward is active, then FFDAT<1> provides data for PWMxH.
       If feed-forward is active, then FFDAT<0> provides data for PWMxL.*/
    APG2IOCON2bits.FFDAT = 0;
    /* Data for PWMxH/PWMxL Pins if Debug Mode is Active and PTFRZ = 1 bits
       If Debug mode is active and PTFRZ=1,then DBDAT<1> provides PWMxH data.
       If Debug mode is active and PTFRZ=1,then DBDAT<0> provides PWMxL data. */
    APG2IOCON2bits.DBDAT = 0;
    
    /* Initialize PWM GENERATOR x I/O CONTROL REGISTER */    

    /* Time Base Capture Source Selection bits
       000 = No hardware source selected for time base capture ? software only*/
    APG2IOCON1bits.CAPSRC = 0;
    /* Dead-Time Compensation Select bit 
       0 = Dead-time compensation is controlled by PCI Sync logic */
    APG2IOCON1bits.DTCMPSEL = 0;
    /* PWM Generator Output Mode Selection bits
       00 = PWM Generator outputs operate in Complementary mode*/
    APG2IOCON1bits.PMOD = 0;
    /* PWMxH Output Port Enable bit
       1 = PWM Generator controls the PWMxH output pin
       0 = PWM Generator does not control the PWMxH output pin */
    APG2IOCON1bits.PENH = 1;
    /* PWMxL Output Port Enable bit
       1 = PWM Generator controls the PWMxL output pin
       0 = PWM Generator does not control the PWMxL output pin */
    APG2IOCON1bits.PENL = 1;
    /* PWMxH Output Polarity bit
       1 = Output pin is active-low
       0 = Output pin is active-high*/
    APG2IOCON1bits.POLH = 0;
    /* PWMxL Output Polarity bit
       1 = Output pin is active-low
       0 = Output pin is active-high*/
    APG2IOCON1bits.POLL = 0;
    
    /* Initialize PWM GENERATOR x EVENT REGISTER */
    APG2EVT1      = 0x0000;
    /* ADC Trigger 1 Post-scaler Selection bits
       00000 = 1:1 */
    APG2EVT1bits.ADTR1PS = 0;
    /* ADC Trigger 1 Source is PGxTRIGC Compare Event Enable bit
       0 = APG2TRIGC register compare event is disabled as trigger source for 
           ADC Trigger 1 */
    APG2EVT1bits.ADTR1EN3  = 0;
    /* ADC Trigger 1 Source is PGxTRIGB Compare Event Enable bit
       0 = PGxTRIGB register compare event is disabled as trigger source for 
           ADC Trigger 1 */
    APG2EVT1bits.ADTR1EN2 = 0;    
    /* ADC Trigger 1 Source is PGxTRIGA Compare Event Enable bit
       1 = PGxTRIGA register compare event is enabled as trigger source for 
           ADC Trigger 1 */
    APG2EVT1bits.ADTR1EN1 = 1;
    /* Update Trigger Select bits
       01 = A write of the PGxDC register automatically sets the UPDATE bit*/
    APG2EVT1bits.UPDTRG = 1;
    /* PWM Generator Trigger Output Selection bits
       000 = EOC event is the PWM Generator trigger*/
    APG2EVT1bits.PGTRGSEL = 0;
    
    /* Initialize PWM GENERATOR x EVENT REGISTER */
    /* FLTIEN: PCI Fault Interrupt Enable bit
       1 = Fault interrupt is enabled */
    APG2EVT1bits.FLT1IEN = 1;
    /* PCI Current Limit Interrupt Enable bit
       0 = Current limit interrupt is disabled */
    APG2EVT1bits.CLIEN = 0;
    /* PCI Feed-Forward Interrupt Enable bit
       0 = Feed-forward interrupt is disabled */
    APG2EVT1bits.FFIEN = 0;
    /* PCI Sync Interrupt Enable bit
       0 = Sync interrupt is disabled */
    APG2EVT1bits.SIEN = 0;
    /* Interrupt Event Selection bits
       00 = Interrupts CPU at EOC
       01 = Interrupts CPU at TRIGA compare event
       10 = Interrupts CPU at ADC Trigger 1 event
       11 = Time base interrupts are disabled */
    APG2EVT1bits.IEVTSEL = 3;

        /* ADC Trigger 2 Source is PGxTRIGC Compare Event Enable bit
       0 = PGxTRIGC register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    APG2EVT2bits.ADTR2EN3 = 0;
    /* ADC Trigger 2 Source is PGxTRIGB Compare Event Enable bit
       0 = PGxTRIGB register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    APG2EVT2bits.ADTR2EN2 = 0;
    /* ADC Trigger 2 Source is PGxTRIGA Compare Event Enable bit
       0 = PGxTRIGA register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    APG2EVT2bits.ADTR2EN1 = 0;
    /* ADC Trigger 1 Offset Selection bits
       00000 = No offset */
    APG2EVT1bits.ADTR1OFS = 0;
    
    /* PWM GENERATOR x Current Limit PCI REGISTER */
    APG2CLPCI1    = 0x0000;
    /* PWM GENERATOR x Feed Forward PCI REGISTER  */
    APG2FFPCI1    = 0x0000;
    /* PWM GENERATOR x Sync PCI REGISTER */
    APG2SPCI1    = 0x0000;
    
    /* Initialize PWM GENERATOR x LEADING-EDGE BLANKING REGISTER */
    APG2LEB      = 0x0000;
    
    /*PWM SPCI Polarity Select bit
        0 = Not inverted */
    APG2SPCI1bits.PPS = 0 ;
    /*PCI Source Selection bits
        PSS 25th bit (0x2000000) = PWM event C*/
    APG2SPCI2 = 0x2000000; 
    
    /* Initialize PWM GENERATOR x PHASE REGISTER */
    APG2PHASE     = MIN_DUTY;
    /* Initialize PWM GENERATOR x DUTY CYCLE REGISTER */
    APG2DC        = LOOPTIME_TCY>>1;
    /* Initialize PWM GENERATOR x DUTY CYCLE ADJUSTMENT REGISTER */
    APG2DCA       = 0x0000;
    /* Initialize PWM GENERATOR x PERIOD REGISTER */
    APG2PER       = 0x0000;
    /* Initialize PWM GENERATOR x DEAD-TIME REGISTER */
    APG2DTbits.DTH = DEADTIME;
    /* Initialize PWM GENERATOR x DEAD-TIME REGISTER */
    APG2DTbits.DTL = DEADTIME;

    /* Initialize PWM GENERATOR x TRIGGER A REGISTER */
    APG2TRIGA     = 0x0000;
    /* Initialize PWM GENERATOR x TRIGGER B REGISTER */
    APG2TRIGB     = 0x0000;
    /* Initialize PWM GENERATOR x TRIGGER C REGISTER */
    APG2TRIGC     = 0x0000;
    
} 

/**
* <B> Function: InitAuxPWMGenerator3()    </B>
*
* @brief Function to configure APWM Module # 3
*        
* @param none.
* @return none.
* 
* @example
* <CODE> InitAuxPWMGenerator3 ();     </CODE>
*
*/
void InitAuxPWMGenerator3 (void)
{

    /* Initialize PWM GENERATOR x CONTROL REGISTER */
    APG3CON      = 0x0000;
    /* PWM Generator x Enable bit : 1 = Is enabled, 0 = Is not enabled */
    /* Ensuring PWM Generator is disabled prior to configuring module */
    APG3CONbits.ON = 0;
    /* Clock Selection bits
       0b01 = Macro uses Master clock selected by the PCLKCON.MCLKSEL bits*/
    APG3CONbits.CLKSEL = 1;
    /* PWM Mode Selection bits
        100 = Center-Aligned PWM mode */
    APG3CONbits.MODSEL = 4;
    /* Trigger Count Select bits
       000 = PWM Generator produces 1 PWM cycle after triggered */
    APG3CONbits.TRGCNT = 0;
    
    /* Initialize PWM GENERATOR x CONTROL REGISTER */
    /* Master Duty Cycle Register Select bit
       1 = Macro uses the MDC register instead of PGxDC
       0 = Macro uses the PGxDC register*/
    APG3CONbits.MDCSEL = 0;
    /* Master Period Register Select bit
       1 = Macro uses the MPER register instead of PGxPER
       0 = Macro uses the PGxPER register */
    APG3CONbits.MPERSEL = 1;
    /* MPHSEL: Master Phase Register Select bit
       1 = Macro uses the MPHASE register instead of PGxPHASE
       0 = Macro uses the PGxPHASE register */
    APG3CONbits.MPHSEL = 0;
    /* Master Update Enable bit
       1 = PWM Generator broadcasts software set/clear of UPDATE status bit and 
           EOC signal to other PWM Generators
       0 = PWM Generator does not broadcast UPDATE status bit or EOC signal */
    APG3CONbits.MSTEN = 0;
    /* PWM Buffer Update Mode Selection bits 
       Update Data registers at start of next PWM cycle if UPDATE = 1. */
    APG3CONbits.UPDMOD = 0;
    /* PWM Generator Trigger Mode Selection bits
       0b00 = PWM Generator operates in Single Trigger mode */
    APG3CONbits.TRGMOD = 1;
    /* Start of Cycle Selection bits
       1111 = TRIG bit or PCI Sync function only (no hardware trigger source selected)*/
    APG3CONbits.SOCS = 0xF;
    
    /* Clear PWM GENERATOR x STATUS REGISTER*/
    APG3STAT      = 0x0000;
    /* Initialize PWM GENERATOR x I/O CONTROL REGISTER */
    APG3IOCON2    = 0x0000;

    /* Current Limit Mode Select bit
       0 = If PCI current limit is active, then the CLDAT<1:0> bits define 
       the PWM output levels */
    APG3IOCON2bits.CLMOD = 0;
    /* Swap PWM Signals to PWMxH and PWMxL Device Pins bit 
       0 = PWMxH/L signals are mapped to their respective pins */
    APG3IOCON1bits.SWAP = 0;
    /* User Override Enable for PWMxH Pin bit
       0 = PWM Generator provides data for the PWMxH pin*/
    APG3IOCON2bits.OVRENH = 0;
    /* User Override Enable for PWMxL Pin bit
       0 = PWM Generator provides data for the PWMxL pin*/
    APG3IOCON2bits.OVRENL = 0;
    /* Data for PWMxH/PWMxL Pins if Override is Enabled bits
       If OVERENH = 1, then OVRDAT<1> provides data for PWMxH.
       If OVERENL = 1, then OVRDAT<0> provides data for PWMxL */
    APG3IOCON2bits.OVRDAT = 0;
    /* User Output Override Synchronization Control bits
       10 = User output overrides via the SWAP, OVRENL/H and OVRDAT[1:0] bits occur 
            when specified by the UPMOD[2:0] bits in the PGxCON register.*/
    APG3IOCON2bits.OSYNC = 2;
    /* Data for PWMxH/PWMxL Pins if FLT Event is Active bits
       If Fault is active, then FLTDAT<1> provides data for PWMxH.
       If Fault is active, then FLTDAT<0> provides data for PWMxL.*/
    APG3IOCON2bits.FLT1DAT = 0;
    /* Data for PWMxH/PWMxL Pins if CLMT Event is Active bits
       If current limit is active, then CLDAT<1> provides data for PWMxH.
       If current limit is active, then CLDAT<0> provides data for PWMxL.*/
    APG3IOCON2bits.CLDAT = 0;
    /* Data for PWMxH/PWMxL Pins if Feed-Forward Event is Active bits
       If feed-forward is active, then FFDAT<1> provides data for PWMxH.
       If feed-forward is active, then FFDAT<0> provides data for PWMxL.*/
    APG3IOCON2bits.FFDAT = 0;
    /* Data for PWMxH/PWMxL Pins if Debug Mode is Active and PTFRZ = 1 bits
       If Debug mode is active and PTFRZ=1,then DBDAT<1> provides PWMxH data.
       If Debug mode is active and PTFRZ=1,then DBDAT<0> provides PWMxL data. */
    APG3IOCON2bits.DBDAT = 0;
    
    /* Initialize PWM GENERATOR x I/O CONTROL REGISTER */    

    /* Time Base Capture Source Selection bits
       000 = No hardware source selected for time base capture ? software only*/
    APG3IOCON1bits.CAPSRC = 0;
    /* Dead-Time Compensation Select bit 
       0 = Dead-time compensation is controlled by PCI Sync logic */
    APG3IOCON1bits.DTCMPSEL = 0;
    /* PWM Generator Output Mode Selection bits
       00 = PWM Generator outputs operate in Complementary mode*/
    APG3IOCON1bits.PMOD = 0;
    /* PWMxH Output Port Enable bit
       1 = PWM Generator controls the PWMxH output pin
       0 = PWM Generator does not control the PWMxH output pin */
    APG3IOCON1bits.PENH = 1;
    /* PWMxL Output Port Enable bit
       1 = PWM Generator controls the PWMxL output pin
       0 = PWM Generator does not control the PWMxL output pin */
    APG3IOCON1bits.PENL = 1;
    /* PWMxH Output Polarity bit
       1 = Output pin is active-low
       0 = Output pin is active-high*/
    APG3IOCON1bits.POLH = 0;
    /* PWMxL Output Polarity bit
       1 = Output pin is active-low
       0 = Output pin is active-high*/
    APG3IOCON1bits.POLL = 0;
    
    /* Initialize PWM GENERATOR x EVENT REGISTER */
    APG3EVT1      = 0x0000;
    /* ADC Trigger 1 Post-scaler Selection bits
       00000 = 1:1 */
    APG3EVT1bits.ADTR1PS = 0;
    /* ADC Trigger 1 Source is PGxTRIGC Compare Event Enable bit
       0 = APG3TRIGC register compare event is disabled as trigger source for 
           ADC Trigger 1 */
    APG3EVT1bits.ADTR1EN3  = 0;
    /* ADC Trigger 1 Source is PGxTRIGB Compare Event Enable bit
       0 = PGxTRIGB register compare event is disabled as trigger source for 
           ADC Trigger 1 */
    APG3EVT1bits.ADTR1EN2 = 0;    
    /* ADC Trigger 1 Source is PGxTRIGA Compare Event Enable bit
       1 = PGxTRIGA register compare event is enabled as trigger source for 
           ADC Trigger 1 */
    APG3EVT1bits.ADTR1EN1 = 1;
    /* Update Trigger Select bits
       01 = A write of the PGxDC register automatically sets the UPDATE bit*/
    APG3EVT1bits.UPDTRG = 1;
    /* PWM Generator Trigger Output Selection bits
       000 = EOC event is the PWM Generator trigger*/
    APG3EVT1bits.PGTRGSEL = 0;
    
    /* Initialize PWM GENERATOR x EVENT REGISTER */
    /* FLTIEN: PCI Fault Interrupt Enable bit
       1 = Fault interrupt is enabled */
    APG3EVT1bits.FLT1IEN = 1;
    /* PCI Current Limit Interrupt Enable bit
       0 = Current limit interrupt is disabled */
    APG3EVT1bits.CLIEN = 0;
    /* PCI Feed-Forward Interrupt Enable bit
       0 = Feed-forward interrupt is disabled */
    APG3EVT1bits.FFIEN = 0;
    /* PCI Sync Interrupt Enable bit
       0 = Sync interrupt is disabled */
    APG3EVT1bits.SIEN = 0;
    /* Interrupt Event Selection bits
       00 = Interrupts CPU at EOC
       01 = Interrupts CPU at TRIGA compare event
       10 = Interrupts CPU at ADC Trigger 1 event
       11 = Time base interrupts are disabled */
    APG3EVT1bits.IEVTSEL = 3;

        /* ADC Trigger 2 Source is PGxTRIGC Compare Event Enable bit
       0 = PGxTRIGC register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    APG3EVT2bits.ADTR2EN3 = 0;
    /* ADC Trigger 2 Source is PGxTRIGB Compare Event Enable bit
       0 = PGxTRIGB register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    APG3EVT2bits.ADTR2EN2 = 0;
    /* ADC Trigger 2 Source is PGxTRIGA Compare Event Enable bit
       0 = PGxTRIGA register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    APG3EVT2bits.ADTR2EN1 = 0;
    /* ADC Trigger 1 Offset Selection bits
       00000 = No offset */
    APG3EVT1bits.ADTR1OFS = 0;
    
    /* PWM GENERATOR x Current Limit PCI REGISTER */
    APG3CLPCI1    = 0x0000;
    /* PWM GENERATOR x Feed Forward PCI REGISTER  */
    APG3FFPCI1    = 0x0000;
    /* PWM GENERATOR x Sync PCI REGISTER */
    APG3SPCI1    = 0x0000;
    
    /* Initialize PWM GENERATOR x LEADING-EDGE BLANKING REGISTER */
    APG3LEB      = 0x0000;
    
    /*PWM SPCI Polarity Select bit
        0 = Not inverted */
    APG3SPCI1bits.PPS = 0 ;
    /*PCI Source Selection bits
        PSS 25th bit (0x2000000) = PWM event C*/
    APG3SPCI2 = 0x2000000; 
    
    /* Initialize PWM GENERATOR x PHASE REGISTER */
    APG3PHASE     = MIN_DUTY;
    /* Initialize PWM GENERATOR x DUTY CYCLE REGISTER */
    APG3DC        = LOOPTIME_TCY>>1;
    /* Initialize PWM GENERATOR x DUTY CYCLE ADJUSTMENT REGISTER */
    APG3DCA       = 0x0000;
    /* Initialize PWM GENERATOR x PERIOD REGISTER */
    APG3PER       = 0x0000;
    /* Initialize PWM GENERATOR x DEAD-TIME REGISTER */
    APG3DTbits.DTH = DEADTIME;
    /* Initialize PWM GENERATOR x DEAD-TIME REGISTER */
    APG3DTbits.DTL = DEADTIME;

    /* Initialize PWM GENERATOR x TRIGGER A REGISTER */
    APG3TRIGA     = 0x0000;
    /* Initialize PWM GENERATOR x TRIGGER B REGISTER */
    APG3TRIGB     = 0x0000;
    /* Initialize PWM GENERATOR x TRIGGER C REGISTER */
    APG3TRIGC     = 0x0000;
    
}

/**
* <B> Function: InitAuxPWMGenerator4()    </B>
*
* @brief Function to configure APWM Module # 4
*        
* @param none.
* @return none.
* 
* @example
* <CODE> InitAuxPWMGenerator4 ();     </CODE>
*
*/
void InitAuxPWMGenerator4 (void)
{

    /* Initialize PWM GENERATOR x CONTROL REGISTER */
    APG4CON      = 0x0000;
    /* PWM Generator x Enable bit : 1 = Is enabled, 0 = Is not enabled */
    /* Ensuring PWM Generator is disabled prior to configuring module */
    APG4CONbits.ON = 0;
    /* Clock Selection bits
       0b01 = Macro uses Master clock selected by the PCLKCON.MCLKSEL bits*/
    APG4CONbits.CLKSEL = 1;
    /* PWM Mode Selection bits
        100 = Center-Aligned PWM mode */
    APG4CONbits.MODSEL = 4;
    /* Trigger Count Select bits
       000 = PWM Generator produces 1 PWM cycle after triggered */
    APG4CONbits.TRGCNT = 0;
    
    /* Initialize PWM GENERATOR x CONTROL REGISTER */
    /* Master Duty Cycle Register Select bit
       1 = Macro uses the MDC register instead of PGxDC
       0 = Macro uses the PGxDC register*/
    APG4CONbits.MDCSEL = 0;
    /* Master Period Register Select bit
       1 = Macro uses the MPER register instead of PGxPER
       0 = Macro uses the PGxPER register */
    APG4CONbits.MPERSEL = 1;
    /* MPHSEL: Master Phase Register Select bit
       1 = Macro uses the MPHASE register instead of PGxPHASE
       0 = Macro uses the PGxPHASE register */
    APG4CONbits.MPHSEL = 0;
    /* Master Update Enable bit
       1 = PWM Generator broadcasts software set/clear of UPDATE status bit and 
           EOC signal to other PWM Generators
       0 = PWM Generator does not broadcast UPDATE status bit or EOC signal */
    APG4CONbits.MSTEN = 0;
    /* PWM Buffer Update Mode Selection bits 
       Update Data registers at start of next PWM cycle if UPDATE = 1. */
    APG4CONbits.UPDMOD = 0;
    /* PWM Generator Trigger Mode Selection bits
       0b00 = PWM Generator operates in Single Trigger mode */
    APG4CONbits.TRGMOD = 1;
    /* Start of Cycle Selection bits
       1111 = TRIG bit or PCI Sync function only (no hardware trigger source selected)*/
    APG4CONbits.SOCS = 0xF;
    
    /* Clear PWM GENERATOR x STATUS REGISTER*/
    APG4STAT      = 0x0000;
    /* Initialize PWM GENERATOR x I/O CONTROL REGISTER */
    APG4IOCON2    = 0x0000;

    /* Current Limit Mode Select bit
       0 = If PCI current limit is active, then the CLDAT<1:0> bits define 
       the PWM output levels */
    APG4IOCON2bits.CLMOD = 0;
    /* Swap PWM Signals to PWMxH and PWMxL Device Pins bit 
       0 = PWMxH/L signals are mapped to their respective pins */
    APG4IOCON1bits.SWAP = 0;
    /* User Override Enable for PWMxH Pin bit
       0 = PWM Generator provides data for the PWMxH pin*/
    APG4IOCON2bits.OVRENH = 0;
    /* User Override Enable for PWMxL Pin bit
       0 = PWM Generator provides data for the PWMxL pin*/
    APG4IOCON2bits.OVRENL = 0;
    /* Data for PWMxH/PWMxL Pins if Override is Enabled bits
       If OVERENH = 1, then OVRDAT<1> provides data for PWMxH.
       If OVERENL = 1, then OVRDAT<0> provides data for PWMxL */
    APG4IOCON2bits.OVRDAT = 0;
    /* User Output Override Synchronization Control bits
       10 = User output overrides via the SWAP, OVRENL/H and OVRDAT[1:0] bits occur 
            when specified by the UPMOD[2:0] bits in the PGxCON register.*/
    APG4IOCON2bits.OSYNC = 2;
    /* Data for PWMxH/PWMxL Pins if FLT Event is Active bits
       If Fault is active, then FLTDAT<1> provides data for PWMxH.
       If Fault is active, then FLTDAT<0> provides data for PWMxL.*/
    APG4IOCON2bits.FLT1DAT = 0;
    /* Data for PWMxH/PWMxL Pins if CLMT Event is Active bits
       If current limit is active, then CLDAT<1> provides data for PWMxH.
       If current limit is active, then CLDAT<0> provides data for PWMxL.*/
    APG4IOCON2bits.CLDAT = 0;
    /* Data for PWMxH/PWMxL Pins if Feed-Forward Event is Active bits
       If feed-forward is active, then FFDAT<1> provides data for PWMxH.
       If feed-forward is active, then FFDAT<0> provides data for PWMxL.*/
    APG4IOCON2bits.FFDAT = 0;
    /* Data for PWMxH/PWMxL Pins if Debug Mode is Active and PTFRZ = 1 bits
       If Debug mode is active and PTFRZ=1,then DBDAT<1> provides PWMxH data.
       If Debug mode is active and PTFRZ=1,then DBDAT<0> provides PWMxL data. */
    APG4IOCON2bits.DBDAT = 0;
    
    /* Initialize PWM GENERATOR x I/O CONTROL REGISTER */    

    /* Time Base Capture Source Selection bits
       000 = No hardware source selected for time base capture ? software only*/
    APG4IOCON1bits.CAPSRC = 0;
    /* Dead-Time Compensation Select bit 
       0 = Dead-time compensation is controlled by PCI Sync logic */
    APG4IOCON1bits.DTCMPSEL = 0;
    /* PWM Generator Output Mode Selection bits
       00 = PWM Generator outputs operate in Complementary mode*/
    APG4IOCON1bits.PMOD = 0;
    /* PWMxH Output Port Enable bit
       1 = PWM Generator controls the PWMxH output pin
       0 = PWM Generator does not control the PWMxH output pin */
    APG4IOCON1bits.PENH = 1;
    /* PWMxL Output Port Enable bit
       1 = PWM Generator controls the PWMxL output pin
       0 = PWM Generator does not control the PWMxL output pin */
    APG4IOCON1bits.PENL = 1;
    /* PWMxH Output Polarity bit
       1 = Output pin is active-low
       0 = Output pin is active-high*/
    APG4IOCON1bits.POLH = 0;
    /* PWMxL Output Polarity bit
       1 = Output pin is active-low
       0 = Output pin is active-high*/
    APG4IOCON1bits.POLL = 0;
    
    /* Initialize PWM GENERATOR x EVENT REGISTER */
    APG4EVT1      = 0x0000;
    /* ADC Trigger 1 Post-scaler Selection bits
       00000 = 1:1 */
    APG4EVT1bits.ADTR1PS = 0;
    /* ADC Trigger 1 Source is PGxTRIGC Compare Event Enable bit
       0 = APG4TRIGC register compare event is disabled as trigger source for 
           ADC Trigger 1 */
    APG4EVT1bits.ADTR1EN3  = 0;
    /* ADC Trigger 1 Source is PGxTRIGB Compare Event Enable bit
       0 = PGxTRIGB register compare event is disabled as trigger source for 
           ADC Trigger 1 */
    APG4EVT1bits.ADTR1EN2 = 0;    
    /* ADC Trigger 1 Source is PGxTRIGA Compare Event Enable bit
       1 = PGxTRIGA register compare event is enabled as trigger source for 
           ADC Trigger 1 */
    APG4EVT1bits.ADTR1EN1 = 1;
    /* Update Trigger Select bits
       01 = A write of the PGxDC register automatically sets the UPDATE bit*/
    APG4EVT1bits.UPDTRG = 1;
    /* PWM Generator Trigger Output Selection bits
       000 = EOC event is the PWM Generator trigger*/
    APG4EVT1bits.PGTRGSEL = 0;
    
    /* Initialize PWM GENERATOR x EVENT REGISTER */
    /* FLTIEN: PCI Fault Interrupt Enable bit
       1 = Fault interrupt is enabled */
    APG4EVT1bits.FLT1IEN = 1;
    /* PCI Current Limit Interrupt Enable bit
       0 = Current limit interrupt is disabled */
    APG4EVT1bits.CLIEN = 0;
    /* PCI Feed-Forward Interrupt Enable bit
       0 = Feed-forward interrupt is disabled */
    APG4EVT1bits.FFIEN = 0;
    /* PCI Sync Interrupt Enable bit
       0 = Sync interrupt is disabled */
    APG4EVT1bits.SIEN = 0;
    /* Interrupt Event Selection bits
       00 = Interrupts CPU at EOC
       01 = Interrupts CPU at TRIGA compare event
       10 = Interrupts CPU at ADC Trigger 1 event
       11 = Time base interrupts are disabled */
    APG4EVT1bits.IEVTSEL = 3;

        /* ADC Trigger 2 Source is PGxTRIGC Compare Event Enable bit
       0 = PGxTRIGC register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    APG4EVT2bits.ADTR2EN3 = 0;
    /* ADC Trigger 2 Source is PGxTRIGB Compare Event Enable bit
       0 = PGxTRIGB register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    APG4EVT2bits.ADTR2EN2 = 0;
    /* ADC Trigger 2 Source is PGxTRIGA Compare Event Enable bit
       0 = PGxTRIGA register compare event is disabled as 
           trigger source for ADC Trigger 2 */
    APG4EVT2bits.ADTR2EN1 = 0;
    /* ADC Trigger 1 Offset Selection bits
       00000 = No offset */
    APG4EVT1bits.ADTR1OFS = 0;
    
    /* PWM GENERATOR x Current Limit PCI REGISTER */
    APG4CLPCI1    = 0x0000;
    /* PWM GENERATOR x Feed Forward PCI REGISTER  */
    APG4FFPCI1    = 0x0000;
    /* PWM GENERATOR x Sync PCI REGISTER */
    APG4SPCI1    = 0x0000;
    
    /* Initialize PWM GENERATOR x LEADING-EDGE BLANKING REGISTER */
    APG4LEB      = 0x0000;
    
    /*PWM SPCI Polarity Select bit
        0 = Not inverted */
    APG4SPCI1bits.PPS = 0 ;
    /*PCI Source Selection bits
        PSS 25th bit (0x2000000) = PWM event C*/
    APG4SPCI2 = 0x2000000; 
    
    /* Initialize PWM GENERATOR x PHASE REGISTER */
    APG4PHASE     = MIN_DUTY;
    /* Initialize PWM GENERATOR x DUTY CYCLE REGISTER */
    APG4DC        = LOOPTIME_TCY>>1;
    /* Initialize PWM GENERATOR x DUTY CYCLE ADJUSTMENT REGISTER */
    APG4DCA       = 0x0000;
    /* Initialize PWM GENERATOR x PERIOD REGISTER */
    APG4PER       = 0x0000;
    /* Initialize PWM GENERATOR x DEAD-TIME REGISTER */
    APG4DTbits.DTH = DEADTIME;
    /* Initialize PWM GENERATOR x DEAD-TIME REGISTER */
    APG4DTbits.DTL = DEADTIME;

    /* Initialize PWM GENERATOR x TRIGGER A REGISTER */
    APG4TRIGA     = 0x0000;
    /* Initialize PWM GENERATOR x TRIGGER B REGISTER */
    APG4TRIGB     = 0x0000;
    /* Initialize PWM GENERATOR x TRIGGER C REGISTER */
    APG4TRIGC     = 0x0000;
    
}
// </editor-fold>