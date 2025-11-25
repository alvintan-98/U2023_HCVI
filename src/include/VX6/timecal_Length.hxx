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
// Module: VX6_timecal_Length.hxx
// Created: February 11, 2005
// Description:
//             Length measurement class definitions.
//
// History:
//            050211  -mpb- Created from VX6 file.
//            060626  -mpb- SPR 108877 - Modify code to reduce stack usage.
//            061006  -mpb- SPR 110099 - Add TCalData object and function to set it.
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(TIMECAL_LENGTH_HXX)
#define TIMECAL_LENGTH_HXX

#if !defined(VX6TIMCAL_HXX)
#endif

#if !defined(TIMECAL_TPCAL_HXX)
#include <timecal_TPCAL.hxx>
#endif

#if !defined(VFILE_HXX)
#endif

class EVc_TP_LengthClass : public EVc_TimeCal
{

   private:
      EVc_TPTCalClass &LBTP;

      EV_Pgid &CalPins;        //Main group of pins to cal.
      EV_Pgid &CompositePins;  //Pin group for all pins calibrated as using the TPCAL methodology.

      void *TCalData;  //To be used for a pointer to the TCalDataClass

      EVk_Quad_TDR_t QuadTDR[PINS_PER_TPA]; //TDR search results used for TPTCAL
      EVk_Quad_TDR_t LtimeSearch[PINS_PER_TPA], TtimeSearch[PINS_PER_TPA];  //Use arrays of structure to store search values.

      double SearchST;  // Edge Search Start
      double SearchSP;  // Edge Search Stop

      tr_float_t tp_length_values[PINS_PER_TPA];
      tr_float_t tp_length_offsets[PINS_PER_TPA];

      //Repeatability data
      double *search_vals;
      double *length_vals;
      EVk_Quad_TDR_t *lendat_vals;
      int32 repeat_max;

      void CheckLengthRepeatability(int32 inchan, VFile* rptfile);

      void WriteSearchData(EVk_Quad_TDR_t *ltimes, EVk_Quad_TDR_t *ttimes);

      /****************************************
       *    TimeCal :: SetupQTDRPin ()
       *   Tee-Pee TCal setup routine: Sets up a TDR pin after SetupShortedLB().
       *   This sets-up DC MODE LBTP, with CalPins, and then
       *   sets-up chn to be the TDR pin
       *   mode determines LBTP DC Mode levels, and drive data
       *    
       ****************************************/
      void EVc_SetupQTDRPin(EV_Pgid chn, int32 mode, double &search_st, double &search_sp);

   public:
      tr_float_t GetData(EVc_TCalFltData datatype, int32 tchan);
      void StuffData(EVc_TCalFltData datatype, int32 tchan, tr_float_t inval);

      void SetTCalDataPtr(void *data_ptr);  //{ TCalData = data_ptr; }

      boolean Execute();

      EVc_TP_LengthClass(EVc_PinAttrs &pin_attrs,
                         EVc_TCalPrims &tcal_prims,
                         EVc_TPTCalClass &lbtp,
                         CalDLOG *dlog);

      ~EVc_TP_LengthClass();

};  //End of EVc_TP_LengthClass


class EVc_LB_LengthClass  : public EVc_TimeCal
{

   private:
      char cache_suffix[256];

      EV_Pgid &CalPins;        //Main group of pins to cal.
      EV_Pgid &CompositePins;  //Pin group for all pins calibrated as using the TPCAL methodology.

      void *TCalData;  //To be used for a pointer to the TCalDataClass

      double lb_search_result[2][PINS_PER_TPA];

      double *search_vals;  //used to hold repeatability data
      int32 repeat_max;
      boolean flushLengthCache;

      tr_float_t lb_length_values[PINS_PER_TPA];

//NOTE: - this is a placehoder until the etic search is available in VX6
      tr_float_t Search_CVH(int32 pin_num,
                            tr_float_t first_attempt,
                            tr_float_t limit,
                            tr_float_t start_incr,
                            tr_float_t stop_incr,
                            int32 *status);

   public:
      void SetTCalDataPtr(void *data_ptr);  //{ TCalData = data_ptr; }

      void StuffData(int32 tchan, tr_float_t inval)
      { lb_length_values[tchan] = inval; }

      tr_float_t GetData(int32 tchan)
      { return(lb_length_values[tchan]); } 

      boolean Execute();

      EVc_LB_LengthClass(EVc_PinAttrs &pin_attrs,
                         EVc_TCalPrims &tcal_prims,
                         CalDLOG *dlog,
                         boolean flushLengthCache_arg = FALSE,
                         char *cache_suffix_arg = NULL);

      ~EVc_LB_LengthClass();

};  //End of EVc_LB_LengthClass


#endif

