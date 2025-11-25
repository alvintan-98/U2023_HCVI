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
// Module: timecal.hxx
// Created: February 11, 2005
// Description:
//         Base timing calibration class definition.
//
// History:
//           050211  -mpb- Created from VX6 file.
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(TIMECAL_HXX)
#define TIMECAL_HXX

#if !defined(EVC_TCALDEFS_HXX)
#include <EVc_TCalDefs.hxx>
#include "include/RunTimeData.hxx"
#endif

#if !defined(TM_GLOBALS_H)
#include <tm_globals.h>  //For EVt_delay
#include "include/rtts_stubs.h"
#endif

const int32 EVc_MaxSearchRpt = 256;
const int32 EVc_Set_CompMux_EvenChan = 0x1900;
const int32 EVc_Set_CompMux_OddChan = 0x1A00;
const int32 EVc_Set_ZRTD_EvenChan = 0x1500;
const int32 EVc_Set_ZRTD_OddChan = 0x1600;
const int32 EVc_Set_ZRTD_Mux_EvenChan = 0x1D00;
const int32 EVc_Reset_Comp_Mode = 0x1000;

const int32 EVc_Set_JPEC_CompMux_EvenChan = 0x2020000;
const int32 EVc_Set_JPEC_CompMux_OddChan = 0x2040000;
const int32 EVc_Reset_JPEC_Comp_Mode = 0x1000;


/************************************************************************/
/*****               Timing Calibration Base Class                 ******/
/************************************************************************/

class EVc_TimeCal
{
//   private:
   protected:
      EVc_PinAttrs &PinAttrs;
      EVc_TCalPrims &TCalPrims;
      CalDLOG *DLOG;

      double T_IO;  // Initial I/O on/off placement
      double T_25;  // Approx. 25% period
      double T_50;  // Approx. 50% period
      double T_75;  // Approx. 75% period

   public:
      void StuffData();
      int32 GetData(EVc_TCalIntData dattype);
      double GetData(EVc_TCalFltData dattype);

      boolean PinToCal(int32 tchan);               // { return PinAttrs.GetData(EVc_PinToCal, tchan); }

      boolean FailBucket(int32 tchan);              // { return PinAttrs.GetData(EVc_FailBucket, tchan); }
      void FailBucket(int32 tchan, boolean inval);  // { PinAttrs.StuffData(EVc_FailBucket, tchan, inval);}

      boolean CalValid(int32 tchan);              // { return PinAttrs.GetData(EVc_CalValid, tchan); }
      void CalValid(int32 tchan, boolean inval);  // { PinAttrs.StuffData(EVc_CalValid, tchan, inval); }

      double Period();        // { return TCalPrims.GetData(EVc_Period); }

      boolean MuxPin(int32 tchan);   // { return PinAttrs.GetData(EVc_MuxPin, tchan); }
      boolean DiffPin(int32 tchan);  // { return PinAttrs.GetData(EVc_DiffPin, tchan); }
      boolean LV_Pin(int32 tchan);   // { return PinAttrs.GetData(EVc_LV_Pin, tchan); }
      boolean XOR_Pin(int32 tchan);  // { return PinAttrs.GetData(EVc_XOR_Pin, tchan); }
      boolean SS_Mode4(int32 tchan);

      boolean BoardToCal(int32 brdnum);              // { return PinAttrs.GetData(EVc_BoardToCal, brdnum); }

      int32 TesterType();   // { return PinAttrs.GetData(EVc_TesterType); }
      int32 CalType();      // { return PinAttrs.GetData(EVc_CalType); }

      void ProcessRepeatInfo(double *values,
                             double *min_srch,
                             double *max_srch,
                             double *slope_val,
                             double *stddev_val,
                             double *ave_val,
                             int32 maxRpts = EVc_MaxSearchRpt)
           { TCalPrims.EVc_ProcessRepeatInfo(values, min_srch, max_srch,
                                             slope_val, stddev_val, ave_val, maxRpts); }

      void RunShmooPlot(int32 channel,
                        int32 search_mkr,
                        int32 voltsteps,
                        tr_float_t voltstart,
                        tr_float_t voltstop,
                        int32 timesteps,
                        tr_float_t timestart,
                        tr_float_t timestop,
                        int32 shmootype,
                        int32 voltsel)
           { TCalPrims.EVc_RunShmooPlot(channel, search_mkr,
                                        voltsteps, voltstart, voltstop,
                                        timesteps, timestart, timestop,
                                        shmootype, voltsel); }

      void CalAction(EVc_TimeCalActions cal_act) { TCalPrims.EVc_CalAction(cal_act); }
      void SetMask(int32 maskpin, EVc_MaskMode maskval) { TCalPrims.SetMask(maskpin, maskval); }

      void LoadPeriod (double perval, double peroff, int32 ts_num = -1);

      void LoadTiming( EV_Pgid pin_group, int32 ts_num,
                       double dt1_in, int32 dt1_event,
                       double dt2_in, int32 dt2_event,
                       double dt3_in, int32 dt3_event,
                       double dt4_in, int32 dt4_event,
                       double ct1_in, int32 ct1_event,
                       double ct2_in, int32 ct2_event,
                       double ct3_in, int32 ct3_event,
                       double ct4_in, int32 ct4_event);

      void EVc_SetupPEDIFF(EV_Pgid pin_group, int32 inval);
      void EVc_ResetPEIC(int32 inchan = -1);

      void EVc_DisableClamps(int32 inchan = -1);

      void EVc_SetupMUX(int32 inchan, int32 whichMUX, boolean enable);

      int32 GetTestID_Off(int32 inchan) { return TCalPrims.EVc_getTestID_Off(inchan); }

      EVc_TimeCal(EVc_PinAttrs &pin_attrs,
                  EVc_TCalPrims &tcal_prims,
                  CalDLOG *diag_dlog);
      ~EVc_TimeCal();

};  //End of EVc_TimeCal class.

#if PHASE_EXEC_LIB
/*
   Add these definitions for stuff that used to be supplied when
   the modules this file supports were compiled in EXEC_TOOLS.
*/


#define EVt_CONNECTED_TO_TESTER tr_sp->hwp_to_hw

#endif  //if PHASE_EXEC_LIB


#endif  //ifndef TIMECAL_HXX

