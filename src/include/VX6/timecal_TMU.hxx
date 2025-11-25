////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2005 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Author: Michael P. Bruno
// Module: VX6_timecal_TMU.hxx
// Created: February 11, 2005
// Description:
//         TMU calibration object definition.
//
// History:
//           050211  -mpb- Created from VX6 file.
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(TIMECAL_TMU_HXX)
#define TIMECAL_TMU_HXX

#if !defined(TMU_CALVALUES_HXX)
#include <TMU_CalValues.hxx>  //for TMU Calibration Data
#include "msd/etic/EVm_TMU.h"
#endif

#if !defined(TIMECAL_DATA_HXX)
#include <timecal_Data.hxx>  //for EVc_TCalData
#endif

#if !defined(TIMECAL_TPCAL_HXX)
#endif
#include <stdio.h>

class EVc_TMU_CalClass : public EVc_TimeCal
{
   private:
      TMU_CalValues calValues; // All calibration values stored here
      EV_Pgid &CalPins;        // Main group of pins to cal.
      EV_Pgid &CompositePins;  // Pin group for all pins calibrated as using the TPCAL methodology.
      EV_Pgid ref_pin;         // Pin to be used as a reference for TMU cal.

      EVc_TPTCalClass &LBTP;
      EVc_TCalDataClass &TCalData;

      boolean ctmu_fail_bucket[PINS_PER_TPA];  // Will only Keep track of failed pins in the CTMU
                                               // cal and not fail on each test
      boolean CTMU_result;
      boolean DirectPathChecker_result;
      boolean CTMU_loop_result;

      void SetupPin(EV_Pgid temp_pin, boolean term);

   public:
      boolean Execute();
      boolean tmu_verify(boolean ted_mux);
      boolean Verify_TMU_Calibration();
      boolean Verify_TED_Calibration();
      EVc_TMU_CalClass(EVc_PinAttrs &pin_attrs,
                       EVc_TCalPrims &tcal_prims,
                       EVc_TPTCalClass &tp_ptr,    //Pointer to TP object
                       EVc_TCalDataClass &data_ptr,
                       CalDLOG *dlog);
};

#endif

