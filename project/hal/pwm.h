// <editor-fold defaultstate="collapsed" desc="Description/Instruction ">
/**
 * @file pwm.h
 *
 * @brief This header file lists the functions and definitions to configure the 
 * PWM Module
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

#ifndef _PWM_H
#define _PWM_H

#ifdef __cplusplus  // Provide C++ Compatability
    extern "C" {
#endif

// <editor-fold defaultstate="collapsed" desc="HEADER FILES ">

#include <xc.h>
#include <stdint.h>
        
#include "clock.h"

// </editor-fold>

// <editor-fold defaultstate="expanded" desc="DEFINITIONS/CONSTANTS ">
                    
/*Specify PWM Switching Frequency in Hertz*/
#define PWMFREQUENCY_HZ                     20000
/*Specify PWM Module Clock in Mega Hertz*/
#define PWM_CLOCK_MHZ                       400   
/* Specify PWM module dead time in micro seconds*/
#define DEADTIME_MICROSEC                   1.0f
#define MC1_LOOPTIME_SEC                    (float)(1.0/PWMFREQUENCY_HZ)        
/*Dead time in terms of PWM clock period*/  
#define DEADTIME                            (uint32_t)(DEADTIME_MICROSEC*8*PWM_CLOCK_MHZ)
/* Loop Time in micro seconds*/
#define LOOPTIME_MICROSEC                   (MC1_LOOPTIME_SEC * 1000000.0f)
/*Loop time in terms of PWM clock period*/
#define LOOPTIME_TCY                        (uint32_t)((LOOPTIME_MICROSEC*8*PWM_CLOCK_MHZ)-16)

#define AUX_PWM_LOOPTIME_TCY               (uint32_t)((LOOPTIME_MICROSEC*8*PWM_CLOCK_MHZ)-16)       
/*Specify ADC Triggering Point w.r.t PWM Output for sensing Analog Inputs*/ 
#define ADC_SAMPLING_POINT                  0
#define SYNC_POINT_DEGREE                   (float) (0/360)
#define SYNC_POINT_COUNTS                   (uint32_t)(0)        
#define SYNC_POINT_COUNTS_PWMVT_B           (uint32_t)(SYNC_POINT_COUNTS*8) 
        
#define AUX_SYNC_POINT_DEGREE               0
#define AUX_SYNC_POINT_COUNTS               (uint32_t)(AUX_PWM_LOOPTIME_TCY/12)
        
#define MIN_DUTY            (uint32_t)(DEADTIME)
#define MAX_DUTY            LOOPTIME_TCY - (uint32_t)(DEADTIME)
// </editor-fold>      

// <editor-fold defaultstate="expanded" desc="INTERFACE FUNCTIONS ">
        
void InitPWMGenerators(void);  

void InitPWMGenerator1 (void);
void InitPWMGenerator2 (void);
void InitPWMGenerator3 (void);
void InitPWMGenerator4 (void);
void InitPWMGenerator5 (void);
void InitPWMGenerator6 (void);
void InitPWMGenerator7 (void);
void InitPWMGenerator8 (void);

void InitAuxPWMGenerator1 (void);
void InitAuxPWMGenerator2 (void);
void InitAuxPWMGenerator3 (void);
void InitAuxPWMGenerator4 (void);
 

// </editor-fold>
        
#ifdef __cplusplus  // Provide C++ Compatibility
    }
#endif
#endif      // end of PWM_H


