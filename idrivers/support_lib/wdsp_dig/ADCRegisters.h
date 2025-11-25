//#pragma once
//-----------------------------------------------------------------------------------------------------
// ADCRegisters.h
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

#ifndef ADCREGISTERS_H
#define ADCREGISTERS_H

// Addresses
// Register names ending in _LOCAL are per channel registers
extern unsigned const SPI_SOFT_RESET;
extern unsigned const SPI_CONFIG_B;
extern unsigned const CHIP_CONFIG;
extern unsigned const SYSREF_CTRL_1;
extern unsigned const SYSREF_CTRL_2;
extern unsigned const PLL_CAL; // Hidden register; From Analog Devices
extern unsigned const PLL_STARTUP_CTRL; // Hidden register; From Analog Devices
extern unsigned const PLL_LOL; // Hidden register; From Analog Devices
extern unsigned const IN_FULL_SCALE_LOCAL;
extern unsigned const DC_OFF_CAL_CTRL_1_LOCAL;
extern unsigned const DC_OFF_CAL_CTRL_2_LOCAL;

extern unsigned const FAST_DETECT_CONTROL_LOCAL;
extern unsigned const FAST_DETECT_UP_LSB_LOCAL;
extern unsigned const FAST_DETECT_UP_MSB_LOCAL;
extern unsigned const FAST_DETECT_LOW_LSB_LOCAL;
extern unsigned const FAST_DETECT_LOW_MSB_LOCAL;
extern unsigned const FAST_DETECT_DWELL_LSB_LOCAL;

extern unsigned const SYSREF_STATUS_3;
extern unsigned const CHIP_MODE;
extern unsigned const CHIP_DECIMATION_MODE;
extern unsigned const JESD_LINK_CONTROL_1;
extern unsigned const JESD_LANE_ASSIGN_1;
extern unsigned const JESD_LANE_ASSIGN_2;
extern unsigned const JESD_LANE_ASSIGN_3;
extern unsigned const JESD_LANE_ASSIGN_4;
extern unsigned const SERDOUT_DATA_INVERT;

extern unsigned const DDC_SYNC_CTRL;
extern unsigned const DDC_0_CTRL;
extern unsigned const DDC_0_INPUT_SELECT;
extern unsigned const DDC_0_PHASE_INCREMENT;
extern unsigned const DDC_0_TEST_ENABLE;

extern unsigned const DDC_1_CTRL;
extern unsigned const DDC_1_INPUT_SELECT;
extern unsigned const DDC_1_PHASE_INCREMENT;
extern unsigned const DDC_1_TEST_ENABLE;

extern unsigned const DDC_2_CTRL;
extern unsigned const DDC_2_INPUT_SELECT;
extern unsigned const DDC_3_CTRL;
extern unsigned const DDC_3_INPUT_SELECT;

extern unsigned const PLL_CTRL;
extern unsigned const PLL_LOCK;
extern unsigned const PLL_STAT;

extern unsigned const JESD_LANES;
extern unsigned const JESD_FRAMES;
extern unsigned const JESD_M;
extern unsigned const FIR_FILT_CTRL;
extern unsigned const FIR_FILT_PWR_UPDOWN;
extern unsigned const FIR_FILT_X_COEFF_FIRST;
extern unsigned const FIR_FILT_X_COEFF_LAST;
extern unsigned const FIR_FILT_Y_COEFF_FIRST;
extern unsigned const FIR_FILT_Y_COEFF_LAST;
extern unsigned const XFER_FIR_COEFF;
extern unsigned const ADC_TEST_MODE_CONTROL_LOCAL;
extern unsigned const ADC_TEST_MODE_USER_PATTERN;
extern unsigned const JESD_LINK_CONTROL_3;
extern unsigned const CHIP_PIN_CONTROL_1;
extern unsigned const OUT_OVERRANGE_CLEAR; 


// Writen values
extern unsigned const RESET_SPI_VALUE;
extern unsigned const DPATH_SOFT_RESET_VAL;
extern unsigned const INIT_CHIP_MODE;
extern unsigned const INIT_CHIP_DECIMATION_MODE;
extern unsigned const INIT_SYSREF_CTRL_1; // we program this reg to 0x4, but once it receives the sysref pulses, it will auto-clear to 0
extern unsigned const INIT_SYSREF_CTRL_1_SIM_VAL; // we program this reg to 0x4, but once it receives the sysref pulses, it will auto-clear to 0
extern unsigned const INIT_SYSREF_CTRL_2;
extern unsigned const INIT_DDC_SYNC_CTRL;
extern unsigned const INIT_DDC_SYNC_CTRL_SIM_VAL;
extern unsigned const INIT_DDC_0_CTRL;
extern unsigned const INIT_DDC_1_CTRL;
extern unsigned const INIT_PLL_CTRL;
extern unsigned const INIT_JESD_LANES;
extern unsigned const INIT_JESD_FRAMES;
extern unsigned const INIT_JESD_M;
extern unsigned const INIT_FIR_FILT_CTRL;
extern unsigned const INIT_FIR_FILT_X_COEFF_0;
extern unsigned const INIT_FIR_FILT_X_COEFF_1;
extern unsigned const INIT_XFER_FIR_COEFF; // we program this reg to 0x1, but once the coefficients transfer from the master to the slaves it will auto-clear to 0
extern unsigned const INIT_XFER_FIR_COEFF_SIM_VAL; // we program this reg to 0x1, but once the coefficients transfer from the master to the slaves it will auto-clear to 0
extern unsigned const JESD_LINK_CONTROL_PWR_UP;
extern unsigned const JESD_LINK_CONTROL_PWR_DOWN;
extern unsigned const INIT_JESD_RESET_0;
extern unsigned const INIT_JESD_RESET_1;
extern unsigned const INIT_PLL_RESET_0;
extern unsigned const INIT_PLL_RESET_1;
extern unsigned const INIT_PLL_RESET_2;
extern unsigned const INIT_CHIP_PIN_CONTROL_1;
extern unsigned const INIT_IN_FULL_SCALE_LOCAL;
extern unsigned const INIT_DC_OFF_CAL_CTRL_1_LOCAL;
extern unsigned const INIT_DC_OFF_CAL_CTRL_2_LOCAL;
extern unsigned const INIT_FAST_DETECT_CONTROL_LOCAL;
extern unsigned const INIT_FAST_DETECT_UP_LSB_LOCAL;
extern unsigned const INIT_FAST_DETECT_UP_MSB_LOCAL;
extern unsigned const INIT_FAST_DETECT_LOW_LSB_LOCAL;
extern unsigned const INIT_FAST_DETECT_LOW_MSB_LOCAL;
extern unsigned const INIT_FAST_DETECT_DWELL_LSB_LOCAL;
extern unsigned const INIT_FIR_FILT_PWR_UPDOWN_0;
extern unsigned const INIT_FIR_FILT_PWR_UPDOWN_1;
extern unsigned const INIT_FIR_FILT_PWR_UPDOWN_2;
extern unsigned const INIT_FIR_FILT_PWR_UPDOWN_3;
extern unsigned const OUT_OVERRANGE_CLEAR_SET_CLEAR;
extern unsigned const OUT_OVERRANGE_CLEAR_UNSET_CLEAR;
extern unsigned const PLL_LOL_VAL_0;
extern unsigned const PLL_LOL_VAL_1;
extern unsigned const INIT_OUT_OVERRANGE_CLEAR;
extern unsigned const XFER_FIR_COEFF_SYNC_XFER;
extern unsigned const FIR_FILT_CTRL_BYPASS;

extern unsigned const SYSREF_SETUP_HOLD_ADR;
extern unsigned const SYSREF_SETUP_HOLD_WIDTH;
extern unsigned const SYSREF_HOLD_OFFSET;
extern unsigned const JESD_SETUP_HOLD_GOOD_VAL;
extern unsigned const SERDOUT_DATA_INVERT_VAL;

extern unsigned const DDC_MODE_OFFSET;
extern unsigned const DDC_CTRL_WIDTH; // 2 bits wide for bits [4:5]
extern unsigned const DDC_6DB_GAIN_SELECT; 

extern unsigned const PRBS23_TEST_SEQUENCE;
extern unsigned const PRBS23_NORMAL_OPERATION;

// Values specific to the WDSP-1817 version
extern unsigned const JESD_LANE_ASSIGN_1_1817;
extern unsigned const JESD_LANE_ASSIGN_2_1817;
extern unsigned const JESD_LANE_ASSIGN_3_1817;
extern unsigned const JESD_LANE_ASSIGN_4_1817;

#endif /* !ADCREGISTERS_H */

