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
// Module: timecal_DriveAlign.hxx
// Created: February 11, 2005
// Description:
//             Drive Align class definition.
//
// History:
//           050211  -mpb- Created from VX6 file.
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(TIMECAL_DRIVEALIGN_HXX)
#define TIMECAL_DRIVEALIGN_HXX

#if !defined(TIMECAL_HXX)
#include <timecal.hxx>
#endif

#if !defined(VFILE_HXX)
#include <VFile.hxx>
#include "include/tr_typedefs.h"
#endif

class EVc_DriveAlignClass : public EVc_TimeCal
{

   private:
      int32 sstatus[PINS_PER_TPA];
      int32 xor_sstatus[PINS_PER_TPA];
      int32 search_pins[PINS_PER_TPA];
      int32 mux_search_pins[PINS_PER_TPA];
      int32 diff_drive_rf_cal[PINS_PER_TPA];
      double search_parallel_results[EVc_MaxSearchRpt][PINS_PER_TPA];
      double search_vals[EVc_MaxSearchRpt];  //used to hold repeatability data
      double parallel_results[PINS_PER_TPA];
      double xor_results[PINS_PER_TPA];
      int xor_pins[PINS_PER_TPA];


      const EV_Pgid &CalPins;        //Main group of pins to cal.
      const EV_Pgid &CompositePins;  //Pin group for all pins calibrated as using the TPCAL methodology.

      void *TCalData;  //To be used for a pointer to the TCalDataClass

      char Drive_Cal_Names[EVc_MAX_DRIVE_SEARCH_INDEX][64];   //Storage array for drive calibration names.
      boolean flushDriverCache;

#define EVc_Pull_DOWN 0x6
#define EVc_Pull_UP 0x7
#define EVc_LV_Drive 0xC0000
#define EVc_LV_DVH 0x280000

      tr_float_t drive_search_results[PINS_PER_TPA][EVc_MAX_TG_DRIVE_MARKERS][EVc_MAX_DRIVE_SEARCH_INDEX];
      tr_float_t drive_mux_search_results[PINS_PER_TPA][EVc_MAX_TG_DRIVE_MARKERS][EVc_MAX_DRIVE_SEARCH_INDEX];

      tr_float_t GetSearchData(EVc_MarkerData datatype, int32 tchan, int32 mkrnum, int32 searchnum);
      void StuffSearchData(EVc_MarkerData datatype, int32 tchan, int32 mkrnum, int32 searchnum, tr_float_t inval);

      //Get compare search data via EVc_TCalDataClass
      tr_float_t GetCompSearch( EVc_MarkerData datatype, int32 tchan,int32 mkrnum, int32 searchnum);

      int32 GetDiffRF_Data(EVc_TCalIntData datatype, int32 tchan)
      { if (datatype) ; return(diff_drive_rf_cal[tchan]); }

      void StuffDiffRF_Data(int32 tchan, int32 inval)
      { diff_drive_rf_cal[tchan] = inval; }

      tr_float_t CalLevel(int32 tchan, EVc_CalLevelNames levelname);  // { return PinAttrs.EVc_CalLevel(tchan, levelname); }

      void WriteCharData(const VFile& fileptr);

      void DriveAlignInit();

/****************************************
*    TimeCal :: LoadDriveLevels()
*    
*    Loads DVL, DVH, VREF from CAL_LEVELS array.
*    The load currents are set at 30mA.
*    This array was initialized by reading the tester.
*    Called only by DriveAlign.
****************************************/
      void LoadDriveLevels();

/****************************************
*    TimeCal :: SetupDriveAlign()
*    
*    
****************************************/

      void SetupDriveAlign(int32 edgenum, int32 tstmkr);


/****************************************
*    TimeCal :: SetupDriveTiming()
*    
*    
****************************************/
      void SetupDriveTiming(EV_Pgid inpin,
                            int32 searchnum,
                            int32 tstmkr,
                            int32 pintype = EVc_DriveSearch,
                            boolean invert = FALSE);

      void SetupLevels(EV_Pgid inpin, int32 drmode, boolean invert = FALSE);

   public:
      void SetTCalDataPtr(void *data_ptr);  //{ TCalData = data_ptr; }

      tr_float_t GetData(EVc_MarkerData datatype, int32 tchan, int32 mkrnum, int32 searchnum)
      { return(GetSearchData(datatype, tchan, mkrnum, searchnum)); }

      void StuffData(EVc_MarkerData datatype, int32 tchan, int32 mkrnum, int32 searchnum, tr_float_t inval)
      { StuffSearchData(datatype, tchan, mkrnum, searchnum, inval); }

      int32 GetData(EVc_TCalIntData datatype, int32 tchan)
      { return(GetDiffRF_Data(datatype, tchan)); }

      void LoadSearchData(EVc_TCal_SystemInfo *);  //Load drive search data into object - for partial cals
      //Are there any differential pins to calibrate?
      boolean DiffPinsToCal();

/****************************************
*    EVc_DriveAlignClass :: CalibrateDiffPair()
*    
*    Focus cal only function that deskews PECHS differential
*    pair pins using the PEDHIDEL register
****************************************/
      boolean CalibrateDiffPairs();

/****************************************
*    EVc_DriveAlignClass :: SetupDrivePinMode()
*    
*    Function that sets up the appropriate
*    pin mode depending on what is being calibrated.
****************************************/
      void SetupDrivePinMode(int32 searchnum);

/****************************************
*    EVc_DriveAlignClass :: Execute()
*    
*    Runs Driver Alignment for all edges / modes.
****************************************/
      boolean Execute();

      EVc_DriveAlignClass(EVc_PinAttrs &pin_attrs,
                          EVc_TCalPrims &tcal_prims,
//                          EVc_CompAlignClass *comp_data,
                          CalDLOG *dlog,
                          boolean flushDriverCache_arg = FALSE);

};  //End of EVc_DriveAlignClass

#endif

