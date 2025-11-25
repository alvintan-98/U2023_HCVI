////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2004 by LTX,                 //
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
// Module: VX6_timecal_SourceSync.hxx
// Created: January 21, 2004
// Description:
//             Source / Sync calibration class definition.
//
// History:
//            040121  -mpb-  New!
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(VX6_TIMECAL_SOURCESYNC_HXX)
#define VX6_TIMECAL_SOURCESYNC_HXX

#if !defined(TIMECAL_HXX)
#include <timecal.hxx>
#endif

#if !defined(TIMECAL_TPCAL_HXX)
#include <timecal_TPCAL.hxx>
#endif

#if !defined(VFILE_HXX)
#include <VFile.hxx>
#include "/vobs/src/include/tr_typedefs.h"
#endif

class EVc_SS_Cal_Class : public EVc_TimeCal
{

   private:
      enum EVc_SS_CALMODE
      {
         EVc_SS_DDR,
         EVc_SS_SDR
      };

      enum EVc_SS_CLKSEL
      {
         EVc_SS_CLK_INT,
         EVc_SS_CLK_EXT
      };

      const EV_Pgid &CalPins;        //Main group of pins to cal.
      const EV_Pgid &CompositePins;  //Pin group for all pins calibrated as using the TPCAL methodology.

      void *TCalData;  //To be used for a pointer to the TCalDataClass

      EVc_TPTCalClass &LBTP;

      int BoardRev[EVc_MAX_GROUPS];
      int min_fine_bit;
      boolean ss_valid[PINS_PER_TPA];

      tr_float_t ss_comp_H_PathDiff[PINS_PER_TPA];
      tr_float_t ss_comp_L_PathDiff[PINS_PER_TPA];
      tr_float_t ss_comp_H_Coarse[PINS_PER_TPA][EVc_NUM_SS_VERN_BITS];
      tr_float_t ss_comp_H_Fine[PINS_PER_TPA][EVc_NUM_SS_VERN_BITS];
      tr_float_t ss_comp_L_Coarse[PINS_PER_TPA][EVc_NUM_SS_VERN_BITS];
      tr_float_t ss_comp_L_Fine[PINS_PER_TPA][EVc_NUM_SS_VERN_BITS];

      tr_float_t ss_Int_clk[PINS_PER_TPA][EVc_NUM_SS_CLK_VALS];
      tr_float_t ss_Ext_clk[PINS_PER_TPA][EVc_NUM_SS_CLK_VALS];
      tr_float_t ss_clk_Coarse[PINS_PER_TPA][EVc_NUM_SS_VERN_BITS];
      tr_float_t ss_clk_Fine[PINS_PER_TPA][EVc_NUM_SS_VERN_BITS];

      tr_float_t comp_reclock_search[PINS_PER_TPA];
      tr_float_t comp_reclock_Raw[PINS_PER_TPA];
      tr_float_t comp_reclock_RawMax[PINS_PER_TPA];
      tr_float_t comp_reclock_Offset[PINS_PER_TPA];
      tr_float_t drive_reclock_Offset[PINS_PER_TPA];

// ---------------------------------------------------------------------------

      tr_float_t GetLength(int32 tchan, EVc_TCalFltData datatype);

      tr_float_t GetCompSearch(int32 tchan, EVc_MarkerData datatype, int32 mkrnum, int32 searchnum);

      boolean Char_SS_CompDelay(int32 inchan, int32 comp_mode);

      boolean Char_SS_ClockDelay(int32 inchan);

      boolean Cal_SS_ClockData(int32 inchan, EVc_SS_CALMODE calmode, EVc_COMP_VOLT_SELECT compsel, EVc_SS_CLKSEL clksel);

      boolean Meas_SS_PathDiff(int32 inchan, int32 comp_mode);

      void SetupCompositePulse() { LBTP.EVc_SetupCompositePulse(); }

      void LoadCompositeTiming(int32 compmkr = EVc_CT1, int32 channel = -1, boolean use_float = FALSE) //, int32 slope = rising)
      { LBTP.EVc_LoadCompositeTiming(compmkr, channel, use_float); }  //, slope); }

      void SetTepeeComp(EV_Pgid  temp_pin, int32 calmkr, int32 caltype, boolean muxmd = FALSE)
      { LBTP.EVc_SetTepeeComp(temp_pin, calmkr, caltype, muxmd); }

      void CreateDataFiles(boolean cal_values = FALSE);

      void WriteSS_ClkDly(int32 inchan, double value);

      boolean CalCompReclock(int32 inchan, int32 comp_mode);

      tr_float_t GetData(int32 inchan, EVc_TCalFltData datatype);
      void StuffData(int32 inchan, EVc_TCalFltData ssdat, tr_float_t inval);
      void StuffData(int32 inchan, EVc_SS_DataType ssdat, tr_float_t inval);
      void StuffData(int32 inchan, EVc_SS_DataType ssdat, EVc_DelayType dlytype, int32 datnum, tr_float_t inval);

   public:
      void SetTCalDataPtr(void *data_ptr);

      //For EVc_SS_PathDiff
//      tr_float_t Get_SS_Data(EVc_TCalFltData datatype, int32 inchan, EVc_SS_DataType ssdat);
      tr_float_t GetData(int32 inchan, EVc_SS_DataType ssdat);

//      tr_float_t Get_SS_Data(EVc_TCalFltData datatype, int32 inchan, EVc_SS_DataType ssdat, EVc_DelayType dlytype, int32 datnum);
      tr_float_t GetData(int32 inchan, EVc_SS_DataType ssdat, EVc_DelayType dlytype, int32 datnum);

//      double Get_SS_Data(EVc_TCalFltData datatype, int32 inchan, EVc_SS_DataType ssdat, EVc_DelayType dlytype)
//      { return (TCalData.GetData(datatype, inchan, ssdat, dlytype, 0)); }

      void NormalizeSourceSync();

      boolean Execute();

      EVc_SS_Cal_Class(EVc_PinAttrs &pin_attrs,
                       EVc_TCalPrims &tcal_prims,
                       EVc_TPTCalClass &tp_ptr,    //Pointer to TP object
                       CalDLOG *dlog);
};

#endif
