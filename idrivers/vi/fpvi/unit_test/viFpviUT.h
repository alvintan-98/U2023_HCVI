#pragma once
/*************************************************************************\
* (c) Copyright 2022-2023, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.  All Rights Reserved.               *
\*************************************************************************/
#include "XDB/Phoenix/derived/registers/PHX_FPVI.h"

namespace {
  // Gate
  constexpr double FPVI_GATE_TIME_MIN(1e-6); // TODO This value is copy from QFVIGlobals.h, it inconsistant with FS 20ns=(0 + 1) / clock freq 50MHz. Need further investigation
  constexpr double FPVI_GATE_TIME_MAX((LTXC::PHX_FPVI::SEG1::FPVI::GATE_TIME_TIME + 1.0) / 33e6); // (max 23bits + 1) / clock freq 33MHz ~= 254.20024ms (FPVIx hardcoded the gate time as 0.25420024)
  constexpr double FPVI_GATE_TIME_MAX_QFVI(0.25420024); // FPVIx hardcoded the gate time as 0.25420024

  // Misc Rails
  constexpr double FPVI_RAILSV_BAL_MIN(-25.0);
  constexpr double FPVI_RAILSV_BAL_MAX( 25.0);
  constexpr double FPVI_RAILSV_POS_MIN(- 1.0);
  constexpr double FPVI_RAILSV_POS_MAX( 60.0);
  constexpr double FPVI_RAILSV_NEG_MIN(-60.0);
  constexpr double FPVI_RAILSV_NEG_MAX(  1.0);

  // Force
  constexpr double FPVI_VOLTAGE_MIN(FPVI_RAILSV_NEG_MIN);
  constexpr double FPVI_VOLTAGE_MAX(FPVI_RAILSV_POS_MAX);
  constexpr double FPVI_CURRENT_MIN(-5.0);
  constexpr double FPVI_CURRENT_MAX( 5.0);
  constexpr double FPVI_CURRENT_CONTINUOUS_MODE_MAX(2.5);
  constexpr double FPVI_FV_DEF(0.0);
  constexpr double FPVI_FVRANGE_DEF(FPVI_VOLTAGE_MAX);
  constexpr double FPVI_MVRANGE_DEF(FPVI_VOLTAGE_MAX);
  constexpr double FPVI_FI_DEF(0.0);
  constexpr double FPVI_IRANGE_DEF(FPVI_CURRENT_MAX); // MIRange = FIRange
  constexpr double FPVI_CV_MIN_DEF(FPVI_RAILSV_BAL_MIN);
  constexpr double FPVI_CV_MAX_DEF(FPVI_RAILSV_BAL_MAX);
  constexpr double FPVI_CV_LSB(62.53 / LTXC::PHX_FPVI::SEG1::FPVI::CH_CDAC_C_DATA);
  constexpr double FPVI_CI_MIN_DEF(-5.0);
  constexpr double FPVI_CI_MAX_DEF(FPVI_CURRENT_MAX);
  constexpr double FPVI_CI_LSB(5.693 / LTXC::PHX_FPVI::SEG1::FPVI::CH_CDAC_C_DATA);

  // Measure 
  constexpr unsigned FPVI_SAMPLE_PERIOD_MIN_HW(110); // mininum sample period hw reg value (offset)
  constexpr double FPVI_SAMPLE_PERIOD_LSB(30.0e-9); // 1/(100MHz/3) = 30.0ns
  constexpr double FPVI_SAMPLE_PERIOD_MIN(FPVI_SAMPLE_PERIOD_LSB * (FPVI_SAMPLE_PERIOD_MIN_HW + 0)); // min value (110 + 0x0) * 30.0ns = 3.3us
  constexpr double FPVI_SAMPLE_PERIOD_MAX(FPVI_SAMPLE_PERIOD_LSB * (FPVI_SAMPLE_PERIOD_MIN_HW + LTXC::PHX_FPVI::SEG1::FPVI::CH_MDLY_INTERVAL)); // max value (110 + 0x7FFF) * 30.0ns = 986.31us
  constexpr unsigned FPVI_MEASURE_SAMPLES_MIN(1);
  constexpr unsigned FPVI_MEASURE_SAMPLES_MAX(8192);
  constexpr unsigned FPVI_MEASURE_SAMPLES_DEF(FPVI_MEASURE_SAMPLES_MIN);

  constexpr double FPVI_RIPPLE_GAIN_DEF(1.0);
  constexpr double FPVI_MEASURE_FILTER_FREQUENCY_DEF(20.0e3);

  // Waveform
  unsigned constexpr FPVI_WF_SINE_SAMPLES(1024);
  unsigned constexpr FPVI_WF_SINE_INDEX_DEF(FPVI_WF_SINE_SAMPLES - 1);

  // Ammeter and Load Compensation
  constexpr double FPVI_COMP_MIN(0.0);
  constexpr double FPVI_COMP_DEF(FPVI_COMP_MIN);
  constexpr double FPVI_BANDWIDTH_MIN(5000.0);
  constexpr double FPVI_BANDWIDTH_DEF(FPVI_BANDWIDTH_MIN);
  constexpr double FPVI_BANDWIDTH_GAIN_MIN(0.0);
  constexpr double FPVI_BANDWIDTH_GAIN_MAX(4.0);
  constexpr double FPVI_BANDWIDTH_GAIN_DEF(FPVI_BANDWIDTH_GAIN_MIN);

  // Miscellaneous
  constexpr double FPVI_TIMEOUT_DEF(1.0);
}
