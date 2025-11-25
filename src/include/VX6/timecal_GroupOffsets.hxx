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
// Module: VX6_timecal_GroupOffsets.hxx
// Created: February 11, 2005
// Description:
//         Group offset class definition.
// History:
//           050211  -mpb- Created from VX6 file.
//
////////////////////////////////////////////////////////////////////////////////////


#if !defined(TIMECAL_GROUPOFFSET_HXX)
#define TIMECAL_GROUPOFFSET_HXX

#if !defined(TIMCAL_HXX)
#include "include/rtus_stubs.h"
#include "include/etic/EVe_Levels.hxx"
#include "include/etic/EVe_PinMode.hxx"
#include "include/etic/EVe_Connect.hxx"
#endif

#if !defined(TIMECAL_TPCAL_HXX)
#include <timecal_TPCAL.hxx>
#endif

class EVc_GroupOffsetClass : public EVc_TimeCal
{

   private:
      EV_Pgid &CompositePins;  //Pin group for all pins calibrated as using the TPCAL methodology.

      EVc_TPTCalClass &LBTP;

      double group_offsets[EVc_MAX_GROUPS];  //16-pin group offsets

      //LBTP related functions
      void SetupCompositePulse();

      void SetTepeeComp(EV_Pgid  temp_pin, int32 calmkr, int32 caltype, boolean muxmd = FALSE)
      { LBTP.EVc_SetTepeeComp(temp_pin, calmkr, caltype, muxmd); }

      void SetupTrigger();

      void GetUserInput(double offset_factor[EVc_MAX_GROUPS]);
      double GetPhaseDetectorMeasurement(double vrange);
      void UpdateTimesets(int groupIdx, double offset);
      void GroupOffsetFXTPCAL2(double offset_factor[EVc_MAX_GROUPS]);
   public:

      tr_float_t GetData(int32 grpnum) { return(group_offsets[grpnum]); }
      void StuffData(int32 grpnum, double inval) { group_offsets[grpnum] = inval; }

      boolean Execute(boolean save_file);  //, boolean relay_lb);

      EVc_GroupOffsetClass(EVc_PinAttrs &pin_attrs,
                           EVc_TCalPrims &tcal_prims,
                           EVc_TPTCalClass &tp_ptr,
                           CalDLOG *ptr);

      ~EVc_GroupOffsetClass();
};


#endif

