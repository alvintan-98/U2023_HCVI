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
// Module: hsioRegistry_vrf.cxx
//
// Purpose: Contains titles base test number and the like for hsio
//
// History:
//          2009/05/08 Ovi C.  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(HSIO_VERIFY_REGISTRY_HXX)
#include "diagRegistryClass.hxx"
#endif

#if !defined(diagCriteria_hxx)
#include "stdint.h"
#include "climits"
#endif

//DC
#define HSIO_ADC_GAIN_VERIFY_BASE 10000
#define HSIO_ADC_GAIN_VERIFY_TOP (HSIO_ADC_GAIN_VERIFY_BASE+20000)
#define HSIO_ADC_OFF_VERIFY_BASE (HSIO_ADC_GAIN_VERIFY_TOP+1)
#define HSIO_ADC_OFF_VERIFY_TOP (HSIO_ADC_OFF_VERIFY_BASE+20000)
#define HSIO_ADC_XFER_RSENSE_BASE (HSIO_ADC_OFF_VERIFY_TOP+1)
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
#define HSIO_LEVEL_INTER_BASE       (HSIO_LEVEL_VODA_TOP+1)   
#define HSIO_LEVEL_INTER_TOP        (HSIO_LEVEL_INTER_BASE+10000)

// DC LoopBack connect
#define HSIO_DCLBCONNECT_BASE        (HSIO_LEVEL_INTER_TOP+1)
#define HSIO_DCLBCONNECT_TOP         (HSIO_DCLBCONNECT_BASE+50000)

// Driver Receiver Impedance
#define HSIO_DRVRCV_IMP_BASE        (HSIO_DCLBCONNECT_TOP+1)
#define HSIO_DRVRCV_IMP_TOP         (HSIO_DRVRCV_IMP_BASE+50000)

// Relay Leakage
#define HSIO_RLYLEAK_BASE        (HSIO_DRVRCV_IMP_TOP+1)
#define HSIO_RLYLEAK_TOP         (HSIO_RLYLEAK_BASE+50000)

// Lodi Heatsink
#define HSIO_HEATSINK_BASE       (HSIO_RLYLEAK_TOP + 1)
#define HSIO_HEATSINK_TOP        (HSIO_HEATSINK_BASE + 100)

//LVDSBus 
#define HSIO_LVDS_BUS_VERIFY_BASE (HSIO_HEATSINK_TOP+1)
#define HSIO_LVDS_BUS_VERIFY_TOP (HSIO_LVDS_BUS_VERIFY_BASE+20000)
//LoopBack Functional 
#define HSIO_FORCE_ACQUIRE_BASE (HSIO_LVDS_BUS_VERIFY_TOP+1)
#define HSIO_FORCE_ACQUIRE_TOP (HSIO_FORCE_ACQUIRE_BASE+20000)
#define HSIO_PATTERN_ATT_BASE (HSIO_FORCE_ACQUIRE_TOP+1)
#define HSIO_PATTERN_ATT_TOP (HSIO_PATTERN_ATT_BASE+20000)

//PPMU Tests
#define HSIO_PPMU_VOLTAGE_MEASURE_VRF_BASE (HSIO_PATTERN_ATT_TOP+1)
#define HSIO_PPMU_VOLTAGE_MEASURE_VRF_TOP  (HSIO_PPMU_VOLTAGE_MEASURE_VRF_BASE+50000)
#define HSIO_PPMU_VOLTAGE_FORCE_VRF_BASE (HSIO_PPMU_VOLTAGE_MEASURE_VRF_TOP+1)
#define HSIO_PPMU_VOLTAGE_FORCE_VRF_TOP  (HSIO_PPMU_VOLTAGE_FORCE_VRF_BASE+50000)
#define HSIO_PPMU_CURRENT_MEASURE_RngA_VRF_BASE (HSIO_PPMU_VOLTAGE_FORCE_VRF_TOP+1)
#define HSIO_PPMU_CURRENT_MEASURE_RngA_VRF_TOP  (HSIO_PPMU_CURRENT_MEASURE_RngA_VRF_BASE+25000)
#define HSIO_PPMU_CURRENT_MEASURE_RngB_VRF_BASE (HSIO_PPMU_CURRENT_MEASURE_RngA_VRF_TOP+1)
#define HSIO_PPMU_CURRENT_MEASURE_RngB_VRF_TOP  (HSIO_PPMU_CURRENT_MEASURE_RngB_VRF_BASE+12500)
#define HSIO_PPMU_CURRENT_MEASURE_RngC_VRF_BASE (HSIO_PPMU_CURRENT_MEASURE_RngB_VRF_TOP+1)
#define HSIO_PPMU_CURRENT_MEASURE_RngC_VRF_TOP  (HSIO_PPMU_CURRENT_MEASURE_RngC_VRF_BASE+12500)
#define HSIO_PPMU_CURRENT_FORCE_RngA_VRF_BASE (HSIO_PPMU_CURRENT_MEASURE_RngC_VRF_TOP+1)
#define HSIO_PPMU_CURRENT_FORCE_RngA_VRF_TOP  (HSIO_PPMU_CURRENT_FORCE_RngA_VRF_BASE+25000)
#define HSIO_PPMU_CURRENT_FORCE_RngB_VRF_BASE (HSIO_PPMU_CURRENT_FORCE_RngA_VRF_TOP+1)
#define HSIO_PPMU_CURRENT_FORCE_RngB_VRF_TOP  (HSIO_PPMU_CURRENT_FORCE_RngB_VRF_BASE+25000)
#define HSIO_PPMU_VOLTAGE_CLAMP_VRF_BASE (HSIO_PPMU_CURRENT_FORCE_RngB_VRF_TOP+1)
#define HSIO_PPMU_VOLTAGE_CLAMP_VRF_TOP  (HSIO_PPMU_VOLTAGE_CLAMP_VRF_BASE+50000)
#define HSIO_PPMU_CURRENT_CLAMP_RngA_VRF_BASE (HSIO_PPMU_VOLTAGE_CLAMP_VRF_TOP+1)
#define HSIO_PPMU_CURRENT_CLAMP_RngA_VRF_TOP  (HSIO_PPMU_CURRENT_CLAMP_RngA_VRF_BASE+25000)
#define HSIO_PPMU_CURRENT_CLAMP_RngB_VRF_BASE (HSIO_PPMU_CURRENT_CLAMP_RngA_VRF_TOP+1)
#define HSIO_PPMU_CURRENT_CLAMP_RngB_VRF_TOP  (HSIO_PPMU_CURRENT_CLAMP_RngB_VRF_BASE+25000)
#define HSIO_PPMU_CORNER_VRF_BASE (HSIO_PPMU_CURRENT_CLAMP_RngB_VRF_TOP+1)
#define HSIO_PPMU_CORNER_VRF_TOP  (HSIO_PPMU_CORNER_VRF_BASE+50000)
#define HSIO_PPMU_TO_DUT_RESISTANCE_BASE (HSIO_PPMU_CORNER_VRF_TOP+1)
#define HSIO_PPMU_TO_DUT_RESISTANCE_TOP  (HSIO_PPMU_TO_DUT_RESISTANCE_BASE+500)
#define HSIO_PPMU_VCOM_BASE (HSIO_PPMU_TO_DUT_RESISTANCE_TOP+1)
#define HSIO_PPMU_VCOM_TOP  (HSIO_PPMU_VCOM_BASE+500)


//Pattern Load test Cases
#define HSIO_PAT_LOAD_BASIC_BASE (HSIO_PPMU_CORNER_VRF_TOP+1)
#define HSIO_PAT_LOAD_BASIC_TOP (HSIO_PAT_LOAD_BASIC_BASE+1024)
#define HSIO_PAT_LOAD_P31_LOOP_BASE (HSIO_PAT_LOAD_BASIC_TOP+1)
#define HSIO_PAT_LOAD_P31_LOOP_TOP (HSIO_PAT_LOAD_P31_LOOP_BASE+2048)
#define HSIO_PAT_LOAD_BUILT_IN_BASE (HSIO_PAT_LOAD_P31_LOOP_TOP+1)
#define HSIO_PAT_LOAD_BUILT_IN_TOP (HSIO_PAT_LOAD_BUILT_IN_BASE+1024)
#define HSIO_PAT_LOAD_NO_CLOCK_BASE (HSIO_PAT_LOAD_BUILT_IN_TOP+1)
#define HSIO_PAT_LOAD_NO_CLOCK_TOP (HSIO_PAT_LOAD_NO_CLOCK_BASE+1024)
#define HSIO_PAT_LOAD_SEED_PR_LN_BASE (HSIO_PAT_LOAD_NO_CLOCK_TOP+1)
#define HSIO_PAT_LOAD_SEED_PR_LN_TOP (HSIO_PAT_LOAD_SEED_PR_LN_BASE+1024)
#define HSIO_PAT_LOAD_SDRAM_BUS_BASE (HSIO_PAT_LOAD_SEED_PR_LN_TOP+1)
#define HSIO_PAT_LOAD_SDRAM_BUS_TOP (HSIO_PAT_LOAD_SDRAM_BUS_BASE+1024)
#define HSIO_PAT_LOAD_MCH_PR_LN_BASE (HSIO_PAT_LOAD_SDRAM_BUS_TOP+1)
#define HSIO_PAT_LOAD_MCH_PR_LN_TOP (HSIO_PAT_LOAD_MCH_PR_LN_BASE+1024)
#define HSIO_PAT_LOAD_JIT_MEASURE_BASE (HSIO_PAT_LOAD_MCH_PR_LN_TOP +1)
#define HSIO_PAT_LOAD_JIT_MEASURE_TOP (HSIO_PAT_LOAD_JIT_MEASURE_BASE+100240)

//BIBB Fault Alarm Check Test
#define HSIO_BIBB_FAULT_ALARM_VRF_BASE (HSIO_PAT_LOAD_JIT_MEASURE_TOP +1)
#define HSIO_BIBB_FAULT_ALARM_VRF_TOP  (HSIO_BIBB_FAULT_ALARM_VRF_BASE +10000)

DiagRegistry localHsioRegistry_vrf[] = {
  { "hsiox_vrf:ADC Gain",                  HSIO_ADC_GAIN_VERIFY_BASE, HSIO_ADC_GAIN_VERIFY_TOP },
  { "hsiox_vrf:ADC Offset",                HSIO_ADC_OFF_VERIFY_BASE,  HSIO_ADC_OFF_VERIFY_TOP },

  {"hsiox_vrf: Vih 1.8V Levels",        HSIO_LEVEL_VIH_MID         , HSIO_LEVEL_VIH_TOP},
  {"hsiox_vrf: Vswing Levels",          HSIO_LEVEL_VSWING_BASE     , HSIO_LEVEL_VSWING_TOP },
  {"hsiox_vrf: Vterm Levels",           HSIO_LEVEL_VTERM_BASE      , HSIO_LEVEL_VTERM_TOP},
  {"hsiox_vrf: Vshift Positive Levels", HSIO_LEVEL_VSHIFT_POS_BASE , HSIO_LEVEL_VSHIFT_POS_TOP },
  {"hsiox_vrf: Vshift Negative Levels", HSIO_LEVEL_VSHIFT_NEG_BASE , HSIO_LEVEL_VSHIFT_NEG_TOP},
  {"hsiox_vrf: Voda Levels",            HSIO_LEVEL_VODA_BASE       , HSIO_LEVEL_VODA_TOP },
  {"hsiox_vrf: Level Interaction",      HSIO_LEVEL_INTER_BASE      , HSIO_LEVEL_INTER_TOP },

  { "hsiox_vrf: ADC Transfer and Resistor", HSIO_ADC_XFER_RSENSE_BASE, HSIO_ADC_XFER_RSENSE_TOP},

  { "hsiox_vrf: Driver Receiver Impedance",  HSIO_DRVRCV_IMP_BASE, HSIO_DRVRCV_IMP_TOP },
  { "hsiox_vrf: Relay Leakage", HSIO_RLYLEAK_BASE, HSIO_RLYLEAK_TOP},
  { "hsiox_vrf:LodiHeatSink", HSIO_HEATSINK_BASE, HSIO_HEATSINK_TOP},
  { "hsiox_vrf:LVDSBus Vrf",  HSIO_LVDS_BUS_VERIFY_BASE, HSIO_LVDS_BUS_VERIFY_TOP },
  { "hsiox_vrf:ForceAcquire", HSIO_FORCE_ACQUIRE_BASE, HSIO_FORCE_ACQUIRE_TOP },
  { "hsiox_vrf:Pattern Attributes", HSIO_PATTERN_ATT_BASE, HSIO_PATTERN_ATT_TOP },
  { "hsiox_vrf: DC LoopBack Connection", HSIO_DCLBCONNECT_BASE, HSIO_DCLBCONNECT_TOP },

//PPMU Tests
  { "hsiox_vrf: Ppmu Measure Voltage",        HSIO_PPMU_VOLTAGE_MEASURE_VRF_BASE,      HSIO_PPMU_VOLTAGE_MEASURE_VRF_TOP },
  { "hsiox_vrf: Ppmu Force Voltage",          HSIO_PPMU_VOLTAGE_FORCE_VRF_BASE,        HSIO_PPMU_VOLTAGE_FORCE_VRF_TOP },
  { "hsiox_vrf: Ppmu Measure Current RangeA", HSIO_PPMU_CURRENT_MEASURE_RngA_VRF_BASE, HSIO_PPMU_CURRENT_MEASURE_RngA_VRF_TOP },
  { "hsiox_vrf: Ppmu Measure Current RangeB", HSIO_PPMU_CURRENT_MEASURE_RngB_VRF_BASE, HSIO_PPMU_CURRENT_MEASURE_RngB_VRF_TOP },
  { "hsiox_vrf: Ppmu Measure Current RangeC", HSIO_PPMU_CURRENT_MEASURE_RngC_VRF_BASE, HSIO_PPMU_CURRENT_MEASURE_RngC_VRF_TOP },
  { "hsiox_vrf: Ppmu Force Current RangeA",   HSIO_PPMU_CURRENT_FORCE_RngA_VRF_BASE,   HSIO_PPMU_CURRENT_FORCE_RngA_VRF_TOP },
  { "hsiox_vrf: Ppmu Force Current RangeB",   HSIO_PPMU_CURRENT_FORCE_RngB_VRF_BASE,   HSIO_PPMU_CURRENT_FORCE_RngB_VRF_TOP },
  { "hsiox_vrf: Ppmu Voltage Clamp",          HSIO_PPMU_VOLTAGE_CLAMP_VRF_BASE,        HSIO_PPMU_VOLTAGE_CLAMP_VRF_TOP },
  { "hsiox_vrf: Ppmu Current Clamp RangeA",   HSIO_PPMU_CURRENT_CLAMP_RngA_VRF_BASE,   HSIO_PPMU_CURRENT_CLAMP_RngA_VRF_TOP },
  { "hsiox_vrf: Ppmu Current Clamp RangeB",   HSIO_PPMU_CURRENT_CLAMP_RngB_VRF_BASE,   HSIO_PPMU_CURRENT_CLAMP_RngB_VRF_TOP },
  { "hsiox_vrf: Ppmu Corner",                 HSIO_PPMU_CORNER_VRF_BASE,               HSIO_PPMU_CORNER_VRF_TOP },
  { "hsiox_vrf: PPMU to DUT Resistance",      HSIO_PPMU_TO_DUT_RESISTANCE_BASE,        HSIO_PPMU_TO_DUT_RESISTANCE_TOP },
  { "hsiox_vrf: Ppmu Vcom Voltage",           HSIO_PPMU_VCOM_BASE,                     HSIO_PPMU_VCOM_TOP },

  { "hsiox_vrf: Basic Pattern Loading", HSIO_PAT_LOAD_BASIC_BASE, HSIO_PAT_LOAD_BASIC_TOP },
  { "hsiox_vrf: PRBS31 Frequency Scan loop", HSIO_PAT_LOAD_P31_LOOP_BASE, HSIO_PAT_LOAD_P31_LOOP_TOP },
  { "hsiox_vrf: Built In Patterns", HSIO_PAT_LOAD_BUILT_IN_BASE, HSIO_PAT_LOAD_BUILT_IN_TOP },
  { "hsiox_vrf: No Clock Restart", HSIO_PAT_LOAD_NO_CLOCK_BASE, HSIO_PAT_LOAD_NO_CLOCK_TOP },
  { "hsiox_vrf: Prbs Seed Per Lane", HSIO_PAT_LOAD_SEED_PR_LN_BASE, HSIO_PAT_LOAD_SEED_PR_LN_TOP},
  { "hsiox_vrf: Sdram Bus Char", HSIO_PAT_LOAD_SDRAM_BUS_BASE, HSIO_PAT_LOAD_SDRAM_BUS_TOP},
  { "hsiox_vrf: Per Lane Match Word", HSIO_PAT_LOAD_MCH_PR_LN_BASE, HSIO_PAT_LOAD_MCH_PR_LN_TOP },
  { "hsiox_vrf: Jitter Measure", HSIO_PAT_LOAD_JIT_MEASURE_BASE, HSIO_PAT_LOAD_JIT_MEASURE_TOP },

  //BIBB Fault Alarm Check Test
  { "hsiox_vrf: BIBB Fault Alarm",   HSIO_BIBB_FAULT_ALARM_VRF_BASE,     HSIO_BIBB_FAULT_ALARM_VRF_TOP },
  { "", 0, 0 }
};
