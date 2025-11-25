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
// Module: hsioRegistry_char.cxx
//
// Purpose: Contains titles base test number and the like for hsio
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
#define HSIO_DYNAMIC_VIH_VERIFY_BASE 20000
#define HSIO_DYNAMIC_VIH_VERIFY_TOP (HSIO_DYNAMIC_VIH_VERIFY_BASE+20000)
#define HSIO_DYNAMIC_VIL_VERIFY_BASE (HSIO_DYNAMIC_VIH_VERIFY_TOP+1)
#define HSIO_DYNAMIC_VIL_VERIFY_TOP (HSIO_DYNAMIC_VIL_VERIFY_BASE+20000)
//AC
#define HSIO_BASIC_FUNCTION_VERIFY_BASE 100000
#define HSIO_BASIC_FUNCTION_VERIFY_TOP (HSIO_BASIC_FUNCTION_VERIFY_BASE+20000)
#define HSIO_EMBEDDED_PATTERN_VERIFY_BASE (HSIO_BASIC_FUNCTION_VERIFY_TOP+1)
#define HSIO_EMBEDDED_PATTERN_VERIFY_TOP (HSIO_EMBEDDED_PATTERN_VERIFY_BASE+20000)
#define HSIO_SUBRATE_K285_VERIFY_BASE (HSIO_EMBEDDED_PATTERN_VERIFY_TOP+1)
#define HSIO_SUBRATE_K285_VERIFY_TOP (HSIO_SUBRATE_K285_VERIFY_BASE+20000)
#define HSIO_NEG_BASIC_FUNCTION_VERIFY_BASE (HSIO_SUBRATE_K285_VERIFY_TOP+1)
#define HSIO_NEG_BASIC_FUNCTION_VERIFY_TOP (HSIO_NEG_BASIC_FUNCTION_VERIFY_BASE+20000)
#define HSIO_EMBEDDED_TRACK_VERIFY_BASE (HSIO_NEG_BASIC_FUNCTION_VERIFY_TOP+1)
#define HSIO_EMBEDDED_TRACK_VERIFY_TOP (HSIO_EMBEDDED_TRACK_VERIFY_BASE+20000)
#define HSIO_MTD_VERIFY_BASE (HSIO_EMBEDDED_TRACK_VERIFY_TOP+1)
#define HSIO_MTD_VERIFY_TOP (HSIO_MTD_VERIFY_BASE+20000)
#define HSIO_EYM_VERIFY_BASE (HSIO_MTD_VERIFY_TOP+1)
#define HSIO_EYM_VERIFY_TOP (HSIO_EYM_VERIFY_BASE+20000)
#define HSIO_OOB_VERIFY_BASE (HSIO_EYM_VERIFY_TOP+1)
#define HSIO_OOB_VERIFY_TOP (HSIO_OOB_VERIFY_BASE+20000)
#define HSIO_TRANS_NOISE_VERIFY_BASE (HSIO_OOB_VERIFY_TOP+1)
#define HSIO_TRANS_NOISE_VERIFY_TOP (HSIO_TRANS_NOISE_VERIFY_BASE+20000)
#define HSIO_TRANS_REFCLK_VERIFY_BASE (HSIO_TRANS_NOISE_VERIFY_TOP+1)
#define HSIO_TRANS_REFCLK_VERIFY_TOP (HSIO_TRANS_REFCLK_VERIFY_BASE+20000)
#define HSIO_TRANS_NOISE_EMB_VERIFY_BASE (HSIO_TRANS_REFCLK_VERIFY_TOP+1)
#define HSIO_TRANS_NOISE_EMB_VERIFY_TOP (HSIO_TRANS_NOISE_EMB_VERIFY_BASE+20000)
#define HSIO_TRANS_TXRX_EMB_VERIFY_BASE (HSIO_TRANS_NOISE_EMB_VERIFY_TOP+1)
#define HSIO_TRANS_TXRX_EMB_VERIFY_TOP (HSIO_TRANS_TXRX_EMB_VERIFY_BASE+20000)
#define HSIO_TRANS_NOISE_HKALN_VERIFY_BASE (HSIO_TRANS_TXRX_EMB_VERIFY_TOP+1)
#define HSIO_TRANS_NOISE_HKALN_VERIFY_TOP (HSIO_TRANS_NOISE_HKALN_VERIFY_BASE+20000)
#define HSIO_TRANS_NOISE_JI_VERIFY_BASE (HSIO_TRANS_NOISE_HKALN_VERIFY_TOP+1)
#define HSIO_TRANS_NOISE_JI_VERIFY_TOP (HSIO_TRANS_NOISE_JI_VERIFY_BASE+20000)
#define HSIO_RECEV_NOISE_VERIFY_BASE (HSIO_TRANS_NOISE_JI_VERIFY_TOP+1)
#define HSIO_RECEV_NOISE_VERIFY_TOP (HSIO_RECEV_NOISE_VERIFY_BASE+20000)
#define HSIO_LBRXTOTX_NOISE_VERIFY_BASE (HSIO_RECEV_NOISE_VERIFY_TOP+1)
#define HSIO_LBRXTOTX_NOISE_VERIFY_TOP (HSIO_LBRXTOTX_NOISE_VERIFY_BASE+20000)
#define HSIO_RECEV_NOISE_EYE_MASK_VERIFY_BASE (HSIO_LBRXTOTX_NOISE_VERIFY_TOP+1)
#define HSIO_RECEV_NOISE_EYE_MASK_VERIFY_TOP (HSIO_RECEV_NOISE_EYE_MASK_VERIFY_BASE+20000)
#define HSIO_THERMAL_FULL_TXRX_PPMU_VERIFY_BASE (HSIO_RECEV_NOISE_EYE_MASK_VERIFY_TOP+1)
#define HSIO_THERMAL_FULL_TXRX_PPMU_VERIFY_TOP (HSIO_THERMAL_FULL_TXRX_PPMU_VERIFY_BASE+20000)

DiagRegistry localHsioRegistry_vrf[] = {
  { "hsiox_vrf:AC Embedded Track",     HSIO_EMBEDDED_TRACK_VERIFY_BASE, HSIO_EMBEDDED_TRACK_VERIFY_TOP },
  { "hsiox_vrf:AC Basic Function",     HSIO_BASIC_FUNCTION_VERIFY_BASE, HSIO_BASIC_FUNCTION_VERIFY_TOP },
  { "hsiox_vrf:AC Embedded Pattern",     HSIO_EMBEDDED_PATTERN_VERIFY_BASE, HSIO_EMBEDDED_PATTERN_VERIFY_TOP },
  { "hsiox_vrf:AC SubRateK285",     HSIO_SUBRATE_K285_VERIFY_BASE, HSIO_SUBRATE_K285_VERIFY_TOP },
  { "hsiox_vrf:AC Negative Basic Function",     HSIO_NEG_BASIC_FUNCTION_VERIFY_BASE, HSIO_NEG_BASIC_FUNCTION_VERIFY_TOP },
  { "hsiox_vrf:AC Multi-Time Domain",     HSIO_MTD_VERIFY_BASE, HSIO_MTD_VERIFY_TOP },
  { "hsiox_vrf:AC Eye Mask",     HSIO_EYM_VERIFY_BASE, HSIO_EYM_VERIFY_TOP },
  { "hsiox_vrf:AC Out Of Band",     HSIO_OOB_VERIFY_BASE, HSIO_OOB_VERIFY_TOP },
  { "hsiox_char:DC Dynamic Vih",  HSIO_DYNAMIC_VIH_VERIFY_BASE, HSIO_DYNAMIC_VIH_VERIFY_TOP },
  { "hsiox_char:DC Dynamic Vil",  HSIO_DYNAMIC_VIL_VERIFY_BASE, HSIO_DYNAMIC_VIL_VERIFY_TOP },
  { "hsiox_char:AC Transmitter Noise",     HSIO_TRANS_NOISE_VERIFY_BASE, HSIO_TRANS_NOISE_VERIFY_TOP },
  { "hsiox_char:AC Transmitter Ref Clk",     HSIO_TRANS_REFCLK_VERIFY_BASE, HSIO_TRANS_REFCLK_VERIFY_TOP },
  { "hsiox_char:AC Transmitter Embedded Pattern Noise",     HSIO_TRANS_NOISE_EMB_VERIFY_BASE, HSIO_TRANS_NOISE_EMB_VERIFY_TOP },
  { "hsiox_char:AC Transmitter Embedded TxRx Loopback",     HSIO_TRANS_TXRX_EMB_VERIFY_BASE, HSIO_TRANS_TXRX_EMB_VERIFY_TOP },
  { "hsiox_char:AC Transmitter HKA LnBist Noise",     HSIO_TRANS_NOISE_HKALN_VERIFY_BASE, HSIO_TRANS_NOISE_HKALN_VERIFY_TOP },
  { "hsiox_char:AC Transmitter Jitter Injection Noise",     HSIO_TRANS_NOISE_JI_VERIFY_BASE, HSIO_TRANS_NOISE_JI_VERIFY_TOP },
  { "hsiox_char:AC Receiver Noise",     HSIO_RECEV_NOISE_VERIFY_BASE, HSIO_RECEV_NOISE_VERIFY_TOP },
  { "hsiox_char:AC RxToTx Loopback Noise",     HSIO_LBRXTOTX_NOISE_VERIFY_BASE, HSIO_LBRXTOTX_NOISE_VERIFY_TOP },
  { "hsiox_char:AC Receiver Noise Eye Mask",     HSIO_RECEV_NOISE_EYE_MASK_VERIFY_BASE, HSIO_RECEV_NOISE_EYE_MASK_VERIFY_TOP },
  { "hsiox_vrf:AC Thermal Full TxRx Ppmu",     HSIO_THERMAL_FULL_TXRX_PPMU_VERIFY_BASE, HSIO_THERMAL_FULL_TXRX_PPMU_VERIFY_TOP },
  { "", 0, 0 }
};
