//#pragma once
//-----------------------------------------------------------------------------------------------------
// HMCRegisters.h
//-----------------------------------------------------------------------------------------------------
/*************************************************************************\
* (c) Copyright 2020, Cohu Inc.                                           *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
/*! @file
 *   WDSP/D HMC Registers
*/

#ifndef HMCREGISTERS_H
#define HMCREGISTERS_H

// Addresses
extern unsigned const GLOBAL_SOFT_RESET_CTRL;
extern unsigned const GLOBAL_REQUEST_MODE_CTRL;
extern unsigned const GLOBAL_ENABLE_CTRL_0;
extern unsigned const GLOBAL_ENABLE_CTRL_1;
extern unsigned const CLK_IN_0_IN_BUFFER_CTRL;
extern unsigned const PULSE_GEN_CTRL;
extern unsigned const SYNC_CTRL;
extern unsigned const SYSREF_TIMER_CTRL_0;
extern unsigned const SYSREF_TIMER_CTRL_1;
extern unsigned const CLK_IN_CTRL;
extern unsigned const BIAS_SETTINGS_LOW_POWER;
extern unsigned const BIAS_SETTINGS_HIGH_POWER;
extern unsigned const CH_0_OUT_CTRL_0;
extern unsigned const CH_0_OUT_CTRL_1;
extern unsigned const CH_0_OUT_CTRL_7;
extern unsigned const CH_0_OUT_CTRL_8;
extern unsigned const CH_1_OUT_CTRL_0;
extern unsigned const CH_1_OUT_CTRL_1;
extern unsigned const CH_1_OUT_CTRL_2;
extern unsigned const CH_1_FINE_DELAY;
extern unsigned const CH_1_OUT_CTRL_7;
extern unsigned const CH_1_OUT_CTRL_8;
extern unsigned const CH_2_OUT_CTRL_0;
extern unsigned const CH_2_OUT_CTRL_1;
extern unsigned const CH_2_OUT_CTRL_2;
extern unsigned const CH_2_OUT_CTRL_7;
extern unsigned const CH_2_OUT_CTRL_8;
extern unsigned const CH_3_OUT_CTRL_0;
extern unsigned const CH_3_OUT_CTRL_1;
extern unsigned const CH_3_OUT_CTRL_2;
extern unsigned const CH_3_OUT_CTRL_7;
extern unsigned const CH_3_OUT_CTRL_8;
extern unsigned const CH_4_OUT_CTRL_0;
extern unsigned const CH_4_OUT_CTRL_1;
extern unsigned const CH_4_OUT_CTRL_2;
extern unsigned const SEG_2_CLK_DELAY;
extern unsigned const CH_4_OUT_CTRL_7;
extern unsigned const CH_4_OUT_CTRL_8;
extern unsigned const CH_5_OUT_CTRL_0;
extern unsigned const CH_5_OUT_CTRL_1;
extern unsigned const SEG_2_DATA_DELAY;
extern unsigned const CH_5_OUT_CTRL_2;
extern unsigned const CH_5_OUT_CTRL_7;
extern unsigned const CH_5_OUT_CTRL_8;
extern unsigned const CH_6_OUT_CTRL_0;
extern unsigned const CH_6_OUT_CTRL_1;
extern unsigned const CH_6_OUT_CTRL_2;
extern unsigned const SEG_1_CLK_DELAY;
extern unsigned const CH_6_OUT_CTRL_7;
extern unsigned const CH_6_OUT_CTRL_8;
extern unsigned const CH_7_OUT_CTRL_0;
extern unsigned const CH_7_OUT_CTRL_1;
extern unsigned const CH_7_OUT_CTRL_2;
extern unsigned const SEG_1_DATA_DELAY;
extern unsigned const CH_7_OUT_CTRL_7;
extern unsigned const CH_7_OUT_CTRL_8;
extern unsigned const CH_8_OUT_CTRL_0;
extern unsigned const CH_8_OUT_CTRL_1;
extern unsigned const CH_8_OUT_CTRL_7;
extern unsigned const CH_8_OUT_CTRL_8;
extern unsigned const CH_9_OUT_CTRL_0;
extern unsigned const CH_9_OUT_CTRL_2;
extern unsigned const CH_9_OUT_CTRL_7;
extern unsigned const CH_9_OUT_CTRL_8;
extern unsigned const CH_10_OUT_CTRL_0;
extern unsigned const CH_10_OUT_CTRL_1;
extern unsigned const CH_10_OUT_CTRL_7;
extern unsigned const CH_10_OUT_CTRL_8;
extern unsigned const CH_11_OUT_CTRL_0;
extern unsigned const CH_11_OUT_CTRL_1;
extern unsigned const CH_11_OUT_CTRL_2;
extern unsigned const SEG_1_ADC_FINE_DELAY;
extern unsigned const CH_11_OUT_CTRL_7;
extern unsigned const CH_11_OUT_CTRL_8;
extern unsigned const CH_12_OUT_CTRL_0;
extern unsigned const CH_12_OUT_CTRL_1;
extern unsigned const CH_12_OUT_CTRL_7;
extern unsigned const CH_12_OUT_CTRL_8;
extern unsigned const CH_13_OUT_CTRL_0;
extern unsigned const CH_13_OUT_CTRL_1;
extern unsigned const CH_13_OUT_CTRL_2;
extern unsigned const SEG_2_ADC_FINE_DELAY;
extern unsigned const CH_13_OUT_CTRL_7;
extern unsigned const CH_13_OUT_CTRL_8;


// Writen values
extern unsigned const GLOBAL_SOFT_RESET_CTRL_ASSERT_RESET;
extern unsigned const GLOBAL_SOFT_RESET_CTRL_RELEASE_RESET;
extern unsigned const GLOBAL_REQUEST_MODE_CTRL_HIGH_PERFORMANCE;
extern unsigned const GLOBAL_REQUEST_MODE_CTRL_HIGH_PERFORMANCE_RESTART_DIV;
extern unsigned const GLOBAL_REQUEST_MODE_CTRL_HIGH_PERFORMANCE_PULSE_SYSREF;
extern unsigned const GLOBAL_REQUEST_MODE_CTRL_RESEED_HIGH_PERFORMANCE;
extern unsigned const GLOBAL_ENABLE_CTRL_0_SYSREF_ENTIMER_OFF;
extern unsigned const GLOBAL_ENABLE_CTRL_0_SYSREF_ENTIMER;
extern unsigned const GLOBAL_ENABLE_CTRL_1_OUTPUT_CHAN;
extern unsigned const CLK_IN_0_IN_BUFFER_CTRL_BUFFER_ENABLE;
extern unsigned const PULSE_GEN_CTRL_FOUR_PULSES;
extern unsigned const SYNC_CTRL_NO_EXT_SYNC;
extern unsigned const SYSREF_TIMER_CTRL_0_VAL;
extern unsigned const SYSREF_TIMER_CTRL_1_VAL;
extern unsigned const CLK_IN_CTRL_DIV_BY_TWO_OFF;
extern unsigned const BIAS_SETTINGS_LOW_POWER_SET;
extern unsigned const BIAS_SETTINGS_HIGH_POWER_SET;
extern unsigned const DISABLED_OUTPUT;
extern unsigned const HIGH_PERF_FPGA_CLK;
extern unsigned const SYSREF_OUTPUT;
extern unsigned const ADC_CLK;
extern unsigned const INIT_FPGA_DIV_LSB;
extern unsigned const INIT_FPGA_DIV_MSB;
extern unsigned const LVPECL_OUTPUT;
extern unsigned const INIT_SYSREF_RATIO_LSB;
extern unsigned const INIT_SYSREF_RATIO_MSB;
extern unsigned const LVPECL_SYSREF;
extern unsigned const UNDIVIDED_CLK;
extern unsigned const DIV_RATIO_0;
extern unsigned const ANALOG_DELAY;

#endif /* !HMCREGISTERS_H */

