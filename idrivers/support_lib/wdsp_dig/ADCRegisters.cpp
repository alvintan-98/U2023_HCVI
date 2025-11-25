//#pragma once
//-----------------------------------------------------------------------------------------------------
// ADCRegisters.cpp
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
 *   WDSP/D ADC Registers
*/

#include "ADCRegisters.h"

// Addresses
// Register names ending in _LOCAL are per channel registers
unsigned const SPI_SOFT_RESET = 0x0;
unsigned const SPI_CONFIG_B = 0x1;
unsigned const CHIP_CONFIG = 0x2;
unsigned const SYSREF_CTRL_1  = 0x0120;
unsigned const SYSREF_CTRL_2  = 0x0121;
unsigned const PLL_CAL = 0x1222; // Hidden register; From Analog Devices
unsigned const PLL_STARTUP_CTRL = 0x1228; // Hidden register; From Analog Devices
unsigned const PLL_LOL = 0x1262; // Hidden register; From Analog Devices
unsigned const IN_FULL_SCALE_LOCAL = 0x1910;
unsigned const DC_OFF_CAL_CTRL_1_LOCAL = 0x0701;
unsigned const DC_OFF_CAL_CTRL_2_LOCAL = 0x073b;

unsigned const FAST_DETECT_CONTROL_LOCAL = 0x245;
unsigned const FAST_DETECT_UP_LSB_LOCAL = 0x247;
unsigned const FAST_DETECT_UP_MSB_LOCAL = 0x248;
unsigned const FAST_DETECT_LOW_LSB_LOCAL = 0x249;
unsigned const FAST_DETECT_LOW_MSB_LOCAL = 0x24a;
unsigned const FAST_DETECT_DWELL_LSB_LOCAL = 0x24b;

unsigned const SYSREF_STATUS_3 = 0x012a;
unsigned const CHIP_MODE = 0x0200;
unsigned const CHIP_DECIMATION_MODE = 0x0201;
unsigned const JESD_LINK_CONTROL_1 = 0x0571;
unsigned const JESD_LANE_ASSIGN_1 = 0x05B2;
unsigned const JESD_LANE_ASSIGN_2 = 0x05B3;
unsigned const JESD_LANE_ASSIGN_3 = 0x05B5;
unsigned const JESD_LANE_ASSIGN_4 = 0x05B6;
unsigned const SERDOUT_DATA_INVERT = 0x05BF;

unsigned const DDC_SYNC_CTRL = 0x0300;
unsigned const DDC_0_CTRL = 0x0310;
unsigned const DDC_0_INPUT_SELECT = 0x0311;
unsigned const DDC_0_PHASE_INCREMENT = 0x0316;
unsigned const DDC_0_TEST_ENABLE = 0x0327;

unsigned const DDC_1_CTRL = 0x0330;
unsigned const DDC_1_INPUT_SELECT = 0x0331;
unsigned const DDC_1_PHASE_INCREMENT = 0x0336;
unsigned const DDC_1_TEST_ENABLE = 0x0347;

unsigned const DDC_2_CTRL = 0x0350;
unsigned const DDC_2_INPUT_SELECT = 0x0351;
unsigned const DDC_3_CTRL = 0x0370;
unsigned const DDC_3_INPUT_SELECT = 0x0371;

unsigned const PLL_CTRL = 0x056e;
unsigned const PLL_LOCK = 0x80;
unsigned const PLL_STAT = 0x056f;

unsigned const JESD_LANES = 0x058b;
unsigned const JESD_FRAMES = 0x058c;
unsigned const JESD_M = 0x058e;
unsigned const FIR_FILT_CTRL = 0x0df8;
unsigned const FIR_FILT_PWR_UPDOWN = 0x20d8;
unsigned const FIR_FILT_X_COEFF_FIRST  = 0x0E00;
unsigned const FIR_FILT_X_COEFF_LAST   = 0x0E2F;
unsigned const FIR_FILT_Y_COEFF_FIRST  = 0x0F00;
unsigned const FIR_FILT_Y_COEFF_LAST   = 0x0F2F;
unsigned const XFER_FIR_COEFF          = 0x0F;
unsigned const ADC_TEST_MODE_CONTROL_LOCAL = 0x0550;
unsigned const ADC_TEST_MODE_USER_PATTERN = 0x0551;
unsigned const JESD_LINK_CONTROL_3 = 0x0573;
unsigned const CHIP_PIN_CONTROL_1 = 0x0040;
unsigned const OUT_OVERRANGE_CLEAR = 0x0562; 


// Writen values
unsigned const RESET_SPI_VALUE = 0x81;
unsigned const DPATH_SOFT_RESET_VAL = 0x2;
unsigned const INIT_CHIP_MODE = 0x00;
unsigned const INIT_CHIP_DECIMATION_MODE = 0x00;
unsigned const INIT_SYSREF_CTRL_1  = 0x00; // we program this reg to 0x4, but once it receives the sysref pulses, it will auto-clear to 0
unsigned const INIT_SYSREF_CTRL_1_SIM_VAL  = 0x04; // we program this reg to 0x4, but once it receives the sysref pulses, it will auto-clear to 0
unsigned const INIT_SYSREF_CTRL_2  = 0x03;
unsigned const INIT_DDC_SYNC_CTRL = 0x02;
unsigned const INIT_DDC_SYNC_CTRL_SIM_VAL = 0x03;
unsigned const INIT_DDC_0_CTRL = 0x010;
unsigned const INIT_DDC_1_CTRL = 0x010;
unsigned const INIT_PLL_CTRL = 0x00;
unsigned const INIT_JESD_LANES = 0x87;
unsigned const INIT_JESD_FRAMES = 0x01;
unsigned const INIT_JESD_M = 0x01;
unsigned const INIT_FIR_FILT_CTRL = 0x02;
unsigned const INIT_FIR_FILT_X_COEFF_0 = 0xff;
unsigned const INIT_FIR_FILT_X_COEFF_1 = 0x7f;
unsigned const INIT_XFER_FIR_COEFF = 0x00; // we program this reg to 0x1, but once the coefficients transfer from the master to the slaves it will auto-clear to 0
unsigned const INIT_XFER_FIR_COEFF_SIM_VAL = 0x01; // we program this reg to 0x1, but once the coefficients transfer from the master to the slaves it will auto-clear to 0
unsigned const JESD_LINK_CONTROL_PWR_UP = 0x14;
unsigned const JESD_LINK_CONTROL_PWR_DOWN = 0x15;
unsigned const INIT_JESD_RESET_0 = 0x4F;
unsigned const INIT_JESD_RESET_1 = 0x0F;
unsigned const INIT_PLL_RESET_0 = 0x00;
unsigned const INIT_PLL_RESET_1 = 0x04;
unsigned const INIT_PLL_RESET_2 = 0x00;
unsigned const INIT_CHIP_PIN_CONTROL_1 = 0x00;
unsigned const INIT_IN_FULL_SCALE_LOCAL = 0x00;
unsigned const INIT_DC_OFF_CAL_CTRL_1_LOCAL = 0x06;
unsigned const INIT_DC_OFF_CAL_CTRL_2_LOCAL = 0xB7;
unsigned const INIT_FAST_DETECT_CONTROL_LOCAL = 0x01;
unsigned const INIT_FAST_DETECT_UP_LSB_LOCAL = 0xfe;
unsigned const INIT_FAST_DETECT_UP_MSB_LOCAL = 0x1f;
unsigned const INIT_FAST_DETECT_LOW_LSB_LOCAL = 0xfe;
unsigned const INIT_FAST_DETECT_LOW_MSB_LOCAL = 0x1f;
unsigned const INIT_FAST_DETECT_DWELL_LSB_LOCAL = 0x30;
unsigned const INIT_FIR_FILT_PWR_UPDOWN_0 = 0x10;
unsigned const INIT_FIR_FILT_PWR_UPDOWN_1 = 0x90;
unsigned const INIT_FIR_FILT_PWR_UPDOWN_2 = 0xB0;
unsigned const INIT_FIR_FILT_PWR_UPDOWN_3 = 0xA0;
unsigned const OUT_OVERRANGE_CLEAR_SET_CLEAR = 0xFF;
unsigned const OUT_OVERRANGE_CLEAR_UNSET_CLEAR = 0x00;
unsigned const PLL_LOL_VAL_0 = 0x08;
unsigned const PLL_LOL_VAL_1 = 0x00;
unsigned const INIT_OUT_OVERRANGE_CLEAR = 0x00;
unsigned const XFER_FIR_COEFF_SYNC_XFER = 0x01;
unsigned const FIR_FILT_CTRL_BYPASS = 0x00;

unsigned const SYSREF_SETUP_HOLD_ADR = 0x0128;
unsigned const SYSREF_SETUP_HOLD_WIDTH = 0x0f;
unsigned const SYSREF_HOLD_OFFSET = 4;
unsigned const JESD_SETUP_HOLD_GOOD_VAL = 0x08;
unsigned const SERDOUT_DATA_INVERT_VAL = 0xFF;

unsigned const DDC_MODE_OFFSET = 0x04;
unsigned const DDC_CTRL_WIDTH  = 0x03; // 2 bits wide for bits [4:5]
unsigned const DDC_6DB_GAIN_SELECT  = 0x40; 

unsigned const PRBS23_TEST_SEQUENCE = 0x24; // Written to JESD_LINK_CONTROL_3 (0x573)
unsigned const PRBS23_NORMAL_OPERATION = 0x00; // Written to JESD_LINK_CONTROL_3 (0x573)

// Values specific to the WDSP-1817 version
unsigned const JESD_LANE_ASSIGN_1_1817 = 0x67;
unsigned const JESD_LANE_ASSIGN_2_1817 = 0x45;
unsigned const JESD_LANE_ASSIGN_3_1817 = 0x23;
unsigned const JESD_LANE_ASSIGN_4_1817 = 0x01;

