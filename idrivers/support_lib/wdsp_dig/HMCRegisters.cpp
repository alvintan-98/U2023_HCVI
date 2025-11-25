//#pragma once
//-----------------------------------------------------------------------------------------------------
// HMCRegisters.cpp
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

#include "HMCRegisters.h"

// Addresses
unsigned const GLOBAL_SOFT_RESET_CTRL = 0x000;
unsigned const GLOBAL_REQUEST_MODE_CTRL = 0x001;
unsigned const GLOBAL_ENABLE_CTRL_0 = 0x003;
unsigned const GLOBAL_ENABLE_CTRL_1 = 0x004;
unsigned const CLK_IN_0_IN_BUFFER_CTRL = 0x00a;
unsigned const PULSE_GEN_CTRL = 0x05a;
unsigned const SYNC_CTRL = 0x05b;
unsigned const SYSREF_TIMER_CTRL_0 = 0x05c;
unsigned const SYSREF_TIMER_CTRL_1 = 0x05d;
unsigned const CLK_IN_CTRL = 0x064;
unsigned const BIAS_SETTINGS_LOW_POWER = 0x09f;
unsigned const BIAS_SETTINGS_HIGH_POWER = 0x0a0;
unsigned const CH_0_OUT_CTRL_0 = 0x0c8;
unsigned const CH_0_OUT_CTRL_1 = 0x0c9;
unsigned const CH_0_OUT_CTRL_7 = 0x0cf;
unsigned const CH_0_OUT_CTRL_8 = 0x0d0;
unsigned const CH_1_OUT_CTRL_0 = 0x0d2;
unsigned const CH_1_OUT_CTRL_1 = 0x0d3;
unsigned const CH_1_OUT_CTRL_2 = 0x0d4;
unsigned const CH_1_FINE_DELAY = 0x0d5;
unsigned const CH_1_OUT_CTRL_7 = 0x0d9;
unsigned const CH_1_OUT_CTRL_8 = 0x0da;
unsigned const CH_2_OUT_CTRL_0 = 0x0dc;
unsigned const CH_2_OUT_CTRL_1 = 0x0dd;
unsigned const CH_2_OUT_CTRL_2 = 0x0de;
unsigned const CH_2_OUT_CTRL_7 = 0x0e3;
unsigned const CH_2_OUT_CTRL_8 = 0x0e4;
unsigned const CH_3_OUT_CTRL_0 = 0x0e6;
unsigned const CH_3_OUT_CTRL_1 = 0x0e7;
unsigned const CH_3_OUT_CTRL_2 = 0x0e8;
unsigned const CH_3_OUT_CTRL_7 = 0x0ed;
unsigned const CH_3_OUT_CTRL_8 = 0x0ee;
unsigned const CH_4_OUT_CTRL_0 = 0x0f0;
unsigned const CH_4_OUT_CTRL_1 = 0x0f1;
unsigned const CH_4_OUT_CTRL_2 = 0x0f2;
unsigned const SEG_2_CLK_DELAY = 0x0f4;
unsigned const CH_4_OUT_CTRL_7 = 0x0f7;
unsigned const CH_4_OUT_CTRL_8 = 0x0f8;
unsigned const CH_5_OUT_CTRL_0 = 0x0fa;
unsigned const CH_5_OUT_CTRL_1 = 0x0fb;
unsigned const CH_5_OUT_CTRL_2 = 0x0fc;
unsigned const SEG_2_DATA_DELAY = 0x0fe;
unsigned const CH_5_OUT_CTRL_7 = 0x101;
unsigned const CH_5_OUT_CTRL_8 = 0x102;
unsigned const CH_6_OUT_CTRL_0 = 0x104;
unsigned const CH_6_OUT_CTRL_1 = 0x105;
unsigned const CH_6_OUT_CTRL_2 = 0x106;
unsigned const SEG_1_CLK_DELAY = 0x108;
unsigned const CH_6_OUT_CTRL_7 = 0x10B;
unsigned const CH_6_OUT_CTRL_8 = 0x10C;
unsigned const CH_7_OUT_CTRL_0 = 0x10e;
unsigned const CH_7_OUT_CTRL_1 = 0x10f;
unsigned const CH_7_OUT_CTRL_2 = 0x110;
unsigned const SEG_1_DATA_DELAY = 0x112;
unsigned const CH_7_OUT_CTRL_7 = 0x115;
unsigned const CH_7_OUT_CTRL_8 = 0x116;
unsigned const CH_8_OUT_CTRL_0 = 0x118;
unsigned const CH_8_OUT_CTRL_1 = 0x119;
unsigned const CH_8_OUT_CTRL_7 = 0x11F;
unsigned const CH_8_OUT_CTRL_8 = 0x120;
unsigned const CH_9_OUT_CTRL_0 = 0x122;
unsigned const CH_9_OUT_CTRL_2 = 0x124;
unsigned const CH_9_OUT_CTRL_7 = 0x129;
unsigned const CH_9_OUT_CTRL_8 = 0x12A;
unsigned const CH_10_OUT_CTRL_0 = 0x12c;
unsigned const CH_10_OUT_CTRL_1 = 0x12d;
unsigned const CH_10_OUT_CTRL_7 = 0x133;
unsigned const CH_10_OUT_CTRL_8 = 0x134;
unsigned const CH_11_OUT_CTRL_0 = 0x136;
unsigned const CH_11_OUT_CTRL_1 = 0x137;
unsigned const CH_11_OUT_CTRL_2 = 0x138;
unsigned const SEG_1_ADC_FINE_DELAY = 0x139;
unsigned const CH_11_OUT_CTRL_7 = 0x13D;
unsigned const CH_11_OUT_CTRL_8 = 0x13E;
unsigned const CH_12_OUT_CTRL_0 = 0x140;
unsigned const CH_12_OUT_CTRL_1 = 0x141;
unsigned const CH_12_OUT_CTRL_7 = 0x147;
unsigned const CH_12_OUT_CTRL_8 = 0x148;
unsigned const CH_13_OUT_CTRL_0 = 0x14a;
unsigned const CH_13_OUT_CTRL_1 = 0x14b;
unsigned const CH_13_OUT_CTRL_2 = 0x14c;
unsigned const SEG_2_ADC_FINE_DELAY = 0x14D;
unsigned const CH_13_OUT_CTRL_7 = 0x151;
unsigned const CH_13_OUT_CTRL_8 = 0x152;


// Writen values
unsigned const GLOBAL_SOFT_RESET_CTRL_ASSERT_RESET = 0x01;
unsigned const GLOBAL_SOFT_RESET_CTRL_RELEASE_RESET = 0x00;
unsigned const GLOBAL_REQUEST_MODE_CTRL_HIGH_PERFORMANCE = 0x40;
unsigned const GLOBAL_REQUEST_MODE_CTRL_HIGH_PERFORMANCE_RESTART_DIV = 0x42;
unsigned const GLOBAL_REQUEST_MODE_CTRL_HIGH_PERFORMANCE_PULSE_SYSREF = 0x44;
unsigned const GLOBAL_REQUEST_MODE_CTRL_RESEED_HIGH_PERFORMANCE = 0xC0;
unsigned const GLOBAL_ENABLE_CTRL_0_SYSREF_ENTIMER_OFF = 0x10;
unsigned const GLOBAL_ENABLE_CTRL_0_SYSREF_ENTIMER = 0x14;
unsigned const GLOBAL_ENABLE_CTRL_1_OUTPUT_CHAN = 0x6C;
unsigned const CLK_IN_0_IN_BUFFER_CTRL_BUFFER_ENABLE = 0x03;
unsigned const PULSE_GEN_CTRL_FOUR_PULSES = 0x03;
unsigned const SYNC_CTRL_NO_EXT_SYNC = 0x00;
unsigned const SYSREF_TIMER_CTRL_0_VAL = 0x00;
unsigned const SYSREF_TIMER_CTRL_1_VAL = 0x0C;
unsigned const CLK_IN_CTRL_DIV_BY_TWO_OFF = 0x00;
unsigned const BIAS_SETTINGS_LOW_POWER_SET = 0x4D;
unsigned const BIAS_SETTINGS_HIGH_POWER_SET = 0xDF;
unsigned const DISABLED_OUTPUT = 0x90;
unsigned const HIGH_PERF_FPGA_CLK = 0xD1;
unsigned const SYSREF_OUTPUT = 0xDD;
unsigned const ADC_CLK = 0x91;
unsigned const INIT_FPGA_DIV_LSB = 0x08;
unsigned const INIT_FPGA_DIV_MSB = 0x00;
unsigned const LVPECL_OUTPUT = 0x09;
unsigned const INIT_SYSREF_RATIO_LSB = 0x00;
unsigned const INIT_SYSREF_RATIO_MSB = 0x0C;
unsigned const LVPECL_SYSREF = 0x89;
unsigned const UNDIVIDED_CLK = 0x03;
unsigned const DIV_RATIO_0 = 0x00;
unsigned const ANALOG_DELAY = 0x01;

