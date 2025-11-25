////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2009 by LTX-Credence,        //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX-Credence reserves all rights, title and interest with respect to        //
//    copying, modification or the distribution of such software programs and     //
//    associated documentation.                                                   //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Module: hsioRegistry_cal.cxx
//
// Purpose: Contains titles base test number and the like for HSIO calibration.
//
// History:
//          2009/08/11 AdelS  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////


#if !defined(HSIO_CAL_REGISTRY_HXX)
#include "diagRegistryClass.hxx"
#endif

#if !defined(diagCriteria_hxx)
#include "stdint.h"
#include "climits"
#endif

//DC
#define HSIO_ADC_GAIN_CAL_BASE  10000
#define HSIO_ADC_GAIN_CAL_TOP (HSIO_ADC_GAIN_CAL_BASE+20000)
#define HSIO_ADC_OFF_CAL_BASE (HSIO_ADC_GAIN_CAL_TOP+1)
#define HSIO_ADC_OFF_CAL_TOP (HSIO_ADC_OFF_CAL_BASE+20000)
#define HSIO_ADC_XFER_RSENSE_BASE (HSIO_ADC_OFF_CAL_TOP+1)
#define HSIO_ADC_XFER_RSENSE_TOP (HSIO_ADC_XFER_RSENSE_BASE+20000)
//Levels
#define HSIO_LEVEL_VIH_BASE         (HSIO_ADC_XFER_RSENSE_TOP+1)
#define HSIO_LEVEL_VIH_MID          (HSIO_LEVEL_VIH_BASE+25000) 
#define HSIO_LEVEL_VIH_TOP          (HSIO_LEVEL_VIH_BASE+50000)
#define HSIO_LEVEL_VSWING_BASE      (HSIO_LEVEL_VIH_TOP+1)
#define HSIO_LEVEL_VSWING_TOP       (HSIO_LEVEL_VSWING_BASE+100000)
#define HSIO_LEVEL_VTERM_BASE       (HSIO_LEVEL_VSWING_TOP+1)
#define HSIO_LEVEL_VTERM_TOP        (HSIO_LEVEL_VTERM_BASE+50000)
    
#define HSIO_LEVEL_VSHIFT_POS_BASE  (HSIO_LEVEL_VTERM_TOP+1)
#define HSIO_LEVEL_VSHIFT_POS_TOP   (HSIO_LEVEL_VSHIFT_POS_BASE+50000)
#define HSIO_LEVEL_VSHIFT_NEG_BASE  (HSIO_LEVEL_VSHIFT_POS_TOP+1)
#define HSIO_LEVEL_VSHIFT_NEG_TOP   (HSIO_LEVEL_VSHIFT_NEG_BASE+50000)
#define HSIO_LEVEL_VODA_BASE        (HSIO_LEVEL_VSHIFT_NEG_TOP+1)
#define HSIO_LEVEL_VODA_TOP         (HSIO_LEVEL_VODA_BASE+50000)

//LVDS
#define HSIO_LVDS_EYE_CAL_BASE (HSIO_LEVEL_VODA_TOP+1)
#define HSIO_LVDS_EYE_CAL_TOP (HSIO_LVDS_EYE_CAL_BASE+20000)

//PPMU
#define HSIO_PPMU_VOLTAGE_MEASURE_CAL_BASE (HSIO_LVDS_EYE_CAL_TOP+1)
#define HSIO_PPMU_VOLTAGE_MEASURE_CAL_TOP  (HSIO_PPMU_VOLTAGE_MEASURE_CAL_BASE+50000)

#define HSIO_PPMU_VOLTAGE_FORCE_CAL_BASE (HSIO_PPMU_VOLTAGE_MEASURE_CAL_TOP+1)
#define HSIO_PPMU_VOLTAGE_FORCE_CAL_TOP  (HSIO_PPMU_VOLTAGE_FORCE_CAL_BASE+50000)

#define HSIO_PPMU_CURRENT_MEASURE_RngA_CAL_BASE (HSIO_PPMU_VOLTAGE_FORCE_CAL_TOP+1)
#define HSIO_PPMU_CURRENT_MEASURE_RngA_CAL_TOP  (HSIO_PPMU_CURRENT_MEASURE_RngA_CAL_BASE+25000)
#define HSIO_PPMU_CURRENT_MEASURE_RngB_CAL_BASE (HSIO_PPMU_CURRENT_MEASURE_RngA_CAL_TOP+1)
#define HSIO_PPMU_CURRENT_MEASURE_RngB_CAL_TOP  (HSIO_PPMU_CURRENT_MEASURE_RngB_CAL_BASE+12500)
#define HSIO_PPMU_CURRENT_MEASURE_RngC_CAL_BASE (HSIO_PPMU_CURRENT_MEASURE_RngB_CAL_TOP+1)
#define HSIO_PPMU_CURRENT_MEASURE_RngC_CAL_TOP  (HSIO_PPMU_CURRENT_MEASURE_RngC_CAL_BASE+12500)

#define HSIO_PPMU_CURRENT_FORCE_RngA_CAL_BASE (HSIO_PPMU_CURRENT_MEASURE_RngC_CAL_TOP+1)
#define HSIO_PPMU_CURRENT_FORCE_RngA_CAL_TOP  (HSIO_PPMU_CURRENT_FORCE_RngA_CAL_BASE+25000)
#define HSIO_PPMU_CURRENT_FORCE_RngB_CAL_BASE (HSIO_PPMU_CURRENT_FORCE_RngA_CAL_TOP+1)
#define HSIO_PPMU_CURRENT_FORCE_RngB_CAL_TOP  (HSIO_PPMU_CURRENT_FORCE_RngB_CAL_BASE+25000)

#define HSIO_PPMU_VOLTAGE_CLAMP_CAL_BASE (HSIO_PPMU_CURRENT_FORCE_RngB_CAL_TOP+1)
#define HSIO_PPMU_VOLTAGE_CLAMP_CAL_TOP  (HSIO_PPMU_VOLTAGE_CLAMP_CAL_BASE+50000)

#define HSIO_PPMU_CURRENT_CLAMP_RngA_CAL_BASE (HSIO_PPMU_VOLTAGE_CLAMP_CAL_TOP+1)
#define HSIO_PPMU_CURRENT_CLAMP_RngA_CAL_TOP  (HSIO_PPMU_CURRENT_CLAMP_RngA_CAL_BASE +25000)
#define HSIO_PPMU_CURRENT_CLAMP_RngB_CAL_BASE (HSIO_PPMU_CURRENT_CLAMP_RngA_CAL_TOP+1)
#define HSIO_PPMU_CURRENT_CLAMP_RngB_CAL_TOP  (HSIO_PPMU_CURRENT_CLAMP_RngB_CAL_BASE +25000)

//BIBB Fault Alarm Check Test
#define HSIO_BIBB_FAULT_ALARM_CAL_BASE (HSIO_PPMU_CURRENT_CLAMP_RngB_CAL_TOP+1)
#define HSIO_BIBB_FAULT_ALARM_CAL_TOP  (HSIO_BIBB_FAULT_ALARM_CAL_BASE +10000)

#define HSIO_SAVECAL_CAL_BASE (HSIO_BIBB_FAULT_ALARM_CAL_TOP)
#define HSIO_SAVECAL_CAL_TOP  (HSIO_SAVECAL_CAL_BASE +10000)

DiagRegistry localHsioRegistry_cal[] = {
  { "hsiox_cal:ADC Gain",               HSIO_ADC_GAIN_CAL_BASE,     HSIO_ADC_GAIN_CAL_TOP },
  { "hsiox_cal:ADC Offset",             HSIO_ADC_OFF_CAL_BASE,      HSIO_ADC_OFF_CAL_TOP },

  {"hsiox_cal: Vih Levels",             HSIO_LEVEL_VIH_BASE,        HSIO_LEVEL_VIH_MID},
  {"hsiox_cal: Vih 1.8V Levels",        HSIO_LEVEL_VIH_MID,         HSIO_LEVEL_VIH_TOP},
  {"hsiox_cal: Vswing Levels",          HSIO_LEVEL_VSWING_BASE,     HSIO_LEVEL_VSWING_TOP },
  {"hsiox_cal: Vterm Levels",           HSIO_LEVEL_VTERM_BASE,      HSIO_LEVEL_VTERM_TOP},
  {"hsiox_cal: Vshift Positive Levels", HSIO_LEVEL_VSHIFT_POS_BASE, HSIO_LEVEL_VSHIFT_POS_TOP },
  {"hsiox_cal: Vshift Negative Levels", HSIO_LEVEL_VSHIFT_NEG_BASE, HSIO_LEVEL_VSHIFT_NEG_TOP},
  {"hsiox_cal: Voda Levels",            HSIO_LEVEL_VODA_BASE,       HSIO_LEVEL_VODA_TOP },

  { "hsiox_cal: ADC Transfer and Resistor", HSIO_ADC_XFER_RSENSE_BASE, HSIO_ADC_XFER_RSENSE_TOP},
  { "hsiox_cal:LVDSEye Cal",            HSIO_LVDS_EYE_CAL_BASE,     HSIO_LVDS_EYE_CAL_TOP },

  { "hsiox_cal: Ppmu Measure Voltage", HSIO_PPMU_VOLTAGE_MEASURE_CAL_BASE, HSIO_PPMU_VOLTAGE_MEASURE_CAL_TOP },
  { "hsiox_cal: Ppmu Force Voltage",   HSIO_PPMU_VOLTAGE_FORCE_CAL_BASE,   HSIO_PPMU_VOLTAGE_FORCE_CAL_TOP },
  { "hsiox_cal: Ppmu Measure Current RangeA", HSIO_PPMU_CURRENT_MEASURE_RngA_CAL_BASE, HSIO_PPMU_CURRENT_MEASURE_RngA_CAL_TOP },
  { "hsiox_cal: Ppmu Measure Current RangeB", HSIO_PPMU_CURRENT_MEASURE_RngB_CAL_BASE, HSIO_PPMU_CURRENT_MEASURE_RngB_CAL_TOP },
  { "hsiox_cal: Ppmu Measure Current RangeC", HSIO_PPMU_CURRENT_MEASURE_RngC_CAL_BASE, HSIO_PPMU_CURRENT_MEASURE_RngC_CAL_TOP },
  { "hsiox_cal: Ppmu Force Current RangeA",   HSIO_PPMU_CURRENT_FORCE_RngA_CAL_BASE,   HSIO_PPMU_CURRENT_FORCE_RngA_CAL_TOP },
  { "hsiox_cal: Ppmu Force Current RangeB",   HSIO_PPMU_CURRENT_FORCE_RngB_CAL_BASE,   HSIO_PPMU_CURRENT_FORCE_RngB_CAL_TOP },
  { "hsiox_cal: Ppmu Voltage Clamp",   HSIO_PPMU_VOLTAGE_CLAMP_CAL_BASE,   HSIO_PPMU_VOLTAGE_CLAMP_CAL_TOP },
  { "hsiox_cal: Ppmu Current Clamp RangeA",   HSIO_PPMU_CURRENT_CLAMP_RngA_CAL_BASE,   HSIO_PPMU_CURRENT_CLAMP_RngA_CAL_TOP },
  { "hsiox_cal: Ppmu Current Clamp RangeB",   HSIO_PPMU_CURRENT_CLAMP_RngB_CAL_BASE,   HSIO_PPMU_CURRENT_CLAMP_RngB_CAL_TOP },

  { "hsiox_cal: BIBB Fault Alarm",     HSIO_BIBB_FAULT_ALARM_CAL_BASE,     HSIO_BIBB_FAULT_ALARM_CAL_TOP },
  { "hsiox_cal: Save Cal File",         HSIO_SAVECAL_CAL_BASE,              HSIO_SAVECAL_CAL_TOP   },
  { "", 0, 0 }
};
