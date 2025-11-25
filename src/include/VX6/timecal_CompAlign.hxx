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
// Module: timecal_CompAlign.hxx
// Created: February 11, 2005
// Description:
//             Compare Align class definition.
//
// History:
//           050211  -mpb- Created from VX6 file.
//           061006  -mpb- SPR 110099 - Add function GetGroupAveLength.
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(TIMECAL_COMPALIGN_HXX)
#define TIMECAL_COMPALIGN_HXX

#if !defined(TIMECALDEFS_HXX)
#endif
//#if !defined(EVC_TCALDEFS_HXX)
//#include <EVc_TCalDefs.hxx>
//#endif

#if !defined(TIMECAL_HXX)
#endif

#if !defined(TIMECAL_TPCAL_HXX)
#include <timecal_TPCAL.hxx>
#endif

#if !defined(VFILE_HXX)
#endif

#define EVc_Set_CompMux_EvenChan 0x1900
#define EVc_Set_CompMux_OddChan 0x1A00
#define EVc_Set_ZRTD_EvenChan 0x1500
#define EVc_Set_ZRTD_OddChan 0x1600
#define EVc_Set_ZRTD_Mux_EvenChan 0x1D00
#define EVc_Reset_Comp_Mode 0x1000

#define EVc_Set_JPEC_CompMux_EvenChan 0x2020000
#define EVc_Set_JPEC_CompMux_OddChan 0x2040000
#define EVc_Reset_JPEC_Comp_Mode 0x1000

class EVc_CompAlignClass : public EVc_TimeCal
{

   private:
      EVc_TPTCalClass &LBTP;

      void *TCalData;  //To be used for a pointer to the TCalDataClass

      char Comp_Cal_Names[2][EVc_MAX_COMP_SEARCH_INDEX][64]; //Storage array for compare calibration names.

      enum EVc_CompSearchType
      {
         EVc_CompNorm,
         EVc_CompZRTD,
         EVc_CompMux,
         EVc_CompMuxZRTD
      };

      //===========================================================

      //Data storage for compare marker search values
      EVc_TCal_Comp_Searches comp_search_results[PINS_PER_TPA];
      EVc_TCal_Comp_Searches comp_mux_search_results[PINS_PER_TPA];
      EVc_TCal_Comp_Searches comp_ZRTD_search_results[PINS_PER_TPA];
      EVc_TCal_Comp_Searches comp_ZRTD_mux_search_results[PINS_PER_TPA];

      //Data storage for WF capture calibration values.
      tr_float_t wfcapt_comphi[PINS_PER_TPA];
      tr_float_t wfcapt_complo[PINS_PER_TPA];

      //===========================================================
      //Data manipulation functions

      //CheckCompRepeatability
      //Runs xx time searches on the specified channel/marker/mode
      void CheckCompRepeatability(int32 inchan, int32 cmpmkr, int32 cmpmode, VFile* rptfile, VFile* rptallfile, VFile* deltafile);

      //WriteSearchDataFile
      //Write out compare search values to XYPlot file.
      void WriteSearchDataFile();

      //GetSearchData / StuffSearchData
      //Used to tranfer marker search results to/from data storage
      tr_float_t GetSearchData(EVc_MarkerData datatype, int32 tchan, int32 mkrnum, int32 searchnum);
      void StuffSearchData(EVc_MarkerData datatype, int32 tchan, int32 mkrnum, int32 searchnum, tr_float_t inval);

      //Get_WFC_Data / Stuff_WFC_Data
      //Used to tranfer WF capture calibration results to/from data storage
      tr_float_t Get_WFC_Data(EVc_TCalFltData datatype, int32 tchan);
      void Stuff_WFC_Data(EVc_TCalFltData datatype, int32 tchan, tr_float_t inval);

//      void LoadData(EVc_TCal_SystemInfo *);  //Load compare search data into object - for partial cals

      //===========================================================
      //LBTP related functions

      //LBTP_pn
      //Get the TPCAL part number
      int32 LBTP_pn() { return LBTP.GetData(EVc_LBTP_pn); }

      //GetTP_LengthData
      //Get the TPCAL length information
      tr_float_t GetTP_LengthData(int32 data_type, int32 tchan);
//      { return LBTP.GetData(EVc_TP_LengthOffset, tchan ); }

      //SetupCompositePulse
      //Sets up the tester channels to form a composite pulse
      void SetupCompositePulse() { LBTP.EVc_SetupCompositePulse(); }

      //LoadCompositeTiming
      //Loads the appropriate composite pulse timing for the specified channel/marker/mode
      void LoadCompositeTiming(int32 compmkr = EVc_CT1, int32 channel = -1, boolean use_float = FALSE)  //, int32 slope = rising)
      { LBTP.EVc_LoadCompositeTiming(compmkr, channel, use_float); }  //, slope); }

      //SetTepeeComp
      //Sets up the comparator for the specified pin to look at the composite pulse.
      void SetTepeeComp(EV_Pgid  temp_pin, int32 calmkr, int32 caltype, boolean muxmd = FALSE)
      { LBTP.EVc_SetTepeeComp(temp_pin, calmkr, caltype, muxmd); }

      //DisconnectCompositePins
      //Disconnects all pins from the TPCAL
      void DisconnectCompositePins() { LBTP.EVc_DisconnectCompositePins(); }

      //===========================================================
      //Functions for executing calibration

      //SetupCompareLevels
      //Sets up the appropriate compare level based on the compare mode
      void SetupCompareLevels(int32 inchan, int32 inmkr, int32 inmode);

      //GetSearchValue
      //Runs the time search and returns the time search
      //value for the given channel
      double GetSearchValue(int32 inchan, reg_names inmkr, int32 inmode, boolean comp_mux, int32 *status);

      //ProcessResult
      //Does the processing on the search result and handles halt on test/fail actions.
      boolean ProcessResult(int32 inchan, double result, int32 inmkr, int32 inmode, EVc_CompSearchType stype, int32 status);

      //PulseSlope
      //Returns the correct pulse slope depending on the compare mode and marker.
      int PulseSlope(int32 comp_mode, int mkrnum);

      //GetGroupAveLength
      //Returns the average DCL->TP length of the specified pin group.
      double GetGroupAveLength(int32 grpnum);
   public:
       void SetTCalDataPtr(void *data_ptr);  //{ TCalData = data_ptr; }

      //GetData
      //Returns marker search result
      tr_float_t GetData(EVc_MarkerData datatype, int32 tchan, int32 mkrnum, int32 searchnum)
      { return(GetSearchData(datatype, tchan, mkrnum, searchnum)); }

//      void StuffData(EVc_MarkerData datatype, int32 tchan, int32 mkrnum, int32 searchnum, tr_float_t inval)
//      { StuffSearchData(datatype, tchan, mkrnum, searchnum, inval); }

      //GetData
      //Returns WF capture calibration result
      tr_float_t GetData(EVc_TCalFltData datatype, int32 tchan)
      { return(Get_WFC_Data(datatype, tchan)); }
     //Main function for class
      boolean Execute();

      EVc_CompAlignClass(EVc_PinAttrs &pin_attrs,
                         EVc_TCalPrims &tcal_prims,
                         EVc_TPTCalClass &tp_ptr,    //Pointer to TP object
                         CalDLOG *dlog);

};  //End of EVc_CompAlignClass


#endif

