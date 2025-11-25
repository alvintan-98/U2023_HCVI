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
// Module: timecal_FocusCal.cxx
// Created: February 10, 2005
// Description:
//          Code for RTLS ev_FocusTiming.
//
// History:
//            050210  -mpb- Created from VX6 file.
//            051013  -mpb- SPR 104010 - Add call to make sure CPM is marked dirty.
//            051028  -mpb- SPR 103855 - Add call to update diag datalogger status.
//            060626  -mpb- SPR 108877 - Modify code to reduce stack usage.
//            060731  -mpb- SPR 109283 - Add function to check compare cal factor spreads.
//            061016  -mpb- SPR 110098 - Move LB trace length calculation from Tcal
//                                       TM into this file.
//            110620  -mpb- SPR 135746 - Convert over to Unison environment. 
//
///////////////////////////////////////////////////////////////////////////////////

#if !defined(RTLS_STUBS_H)
#endif

#if !defined(RUNTIMEDATA_HXX)
#endif

#if !defined(TIMCAL_HXX)
#endif

#if !defined(TIMECAL_DRIVEALIGN_HXX)
#endif

#if !defined(TIMECAL_DATA)
#include <timecal_Data.hxx>
#endif

#if !defined(TIMECAL_LENGTH_HXX)
#endif

#if !defined(TIMECAL_TMU_HXX)
#include "TMU_CalValues.hxx"
#include "msd/etic/EVm_TMU.h"
#include "stdio.h"
#endif

#if !defined(TM_GLOBALS_H)
#include "tm_globals.hxx"
#endif

#if !defined(SIMPLESTRING_HXX)
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#endif

#if !defined(EVE_TIMESEARCH_HXX)
#include <etic/EVe_TimeSearch.hxx>
#endif

#if !defined(EVM_TMU_HXX)
#endif

#if !defined(EVE_ACTIVESITES_HXX)
#include <etic/EVe_Sites.hxx>  //For set_active_sites.
#endif

#if !defined(diagOpVar_hxx)
#endif

#if !defined(EVITERATOR_HXX)
#include <evIterator.hxx>  //evPinIterator
#endif

#include <verilogSim.hxx>


#include "dev/UTL_ModelSupport.h"  //For UTL_Calibration

#if !defined(CLASSDIAGREGISTRY)
#endif

using namespace std;

static DiagRegistry localRegistry[]
= {
//////////////////////////////////////////////////////////////////////////
// Description                                         First  Last+1
// ------------------------------------------          -----  ------

//////////////////////////////////////////////////////////////////////////
// Timing Cal
   { "FocusCal:",                                    100000,    300000 },
   { "FocusCal: DUT Board Length Measurements",   700000000, 710000000 },
   { "FocusCal: Drive Marker Alignment",          710000000, 720000000 },
   { "FocusCal: Compare Cal Factor Check",        750000000, 760000000 },
   { "FocusCal: Differential Drive Deskew",       760000000, 770000000 },
   { "FixtureCal:",                                  100000,    300000 },
   { "FixtureCal: DUT Board Length Measurements", 700000000, 710000000 },
   { "FixtureCal: Drive Marker Alignment",        710000000, 720000000 },
   { "FixtureCal: Compare Cal Factor Check",      750000000, 760000000 },
// End Timing Cal
//////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};

using namespace DCV;

// Local Functions

boolean dspErrorMsgWait(const char* msg, boolean isError);

//-----------------------------------------------
//utl_FixtureCal
//-----------------------------------------------
extern "C" int utl_FixtureCal(FCalOptInfo options,
                              FcalFixtureVector &fixtureLengths,
                              FcalStatusVector &fcalResults)
{
#define STORED_STATE_OFF  if (EV_CURTP -> GetSSFlag()) EV_CURTP -> SetSSFlag (FALSE);    // turn OFF stored state
#define STORED_STATE_ON   EV_CURTP -> SetSSFlag (TRUE);
   boolean StoredState;    // save current status

   boolean save_cal_factors = TRUE ;
   ev_multi_int32 Cal_result  = PASS;
   boolean error_occured = FALSE;
   char datastr[128];
   UTLCalibration CalObject(options.calID);

   if (options.calPins.Valid())
   { // check for a valid Test_pins  pin group
      StoredState = EV_CURTP -> GetSSFlag();    // save current status
      STORED_STATE_OFF;

      int32 CalID = options.calID;

      TR_DEBUG1(TIMING_CAL, BIT_25, FALSE, "utl_FixtureCal - CalID = %d", CalID);
         
      //if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
		  printf("\n\n\n\nFixture Calibration\n");

     	// Was tempInfo(0,0) - GCC 4.3 cannot chew it 
	FcalModeVector tempInfo(0);  //dummy vector - not used in fixture cal
      if (!ev_FocusTiming(options, fixtureLengths, tempInfo, fcalResults))
      {
         Cal_result = FAIL;
         error_occured = TRUE;
      }

      if (tr_sp->reset_flag != EVs_RUN_MODE) {
         CalObject.SetToStandardCal();
         return FAIL;
      }

      EV_CURTP -> SetSSFlag (StoredState);             // return to previous stored state state
   }  //if any valid Test_pins                             
   else
   {
      printf("\n**FAIL**\n");
      printf("***** No Valid Pins found! Focus Calibration not run! *****\n\n");
      Cal_result = FAIL;
   }

   if (Cal_result == PASS)
      CalObject.SetToFocusCal();
   else
      CalObject.SetToStandardCal();

   if (error_occured)
   {
      sprintf (datastr, "Fixture Calibration Failed\nSee Output for Error Messages");
      tr_error_handler (ERR_CONTINUE, TIMING_CAL, ERR_TR, "!ERROR_1_STR", 0, NULL, -1, datastr);
   }
   return PASS;
   //===============================================
}

extern "C" int utl_FocusCal(FCalOptInfo options,
                            FcalFixtureVector &fixtureLengths,
                            FcalModeVector &lsModes,
                            FcalStatusVector &fcalResults)
{
#define STORED_STATE_OFF  if (EV_CURTP -> GetSSFlag()) EV_CURTP -> SetSSFlag (FALSE);    // turn OFF stored state
#define STORED_STATE_ON   EV_CURTP -> SetSSFlag (TRUE);
   boolean StoredState;    // save current status

   boolean save_cal_factors = TRUE ;
   ev_multi_int32 Cal_result  = PASS;
   boolean error_occured = FALSE;
   char datastr[128];
   UTLCalibration CalObject(options.calID);

   if (options.calPins.Valid())
   { // check for a valid Test_pins  pin group
      StoredState = EV_CURTP -> GetSSFlag();    // save current status
      STORED_STATE_OFF;

      if (TR_DEBUG(TIMING_CAL, BIT_0, FALSE))
      {
         cout << "    CalObject Reserved CalID = " << CalObject.GetReservedCalID() << endl;
         cout << "    CalObject Local CalID = " << CalObject.GetLocalCalID() << endl;
         cout << "    CalObject Name = " << CalObject.GetObjectName() << endl;
         cout << "    CalObject FileName = " << CalObject.GetFileName() << endl;
      }

      int32 CalID = CalObject.GetReservedCalID();

      strcpy(&datastr[0], CalObject.GetFileName());

      TR_DEBUG1(TIMING_CAL, BIT_25, FALSE, "utl_FocusCal - CalID = %d", CalID);
         
     // if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
      {
         if (CalID == CalObject.IsStandardCal())
         {
        	 printf("\n\n\n\nFocus Timing Calibration found Cal ID of 0 (Standard Cal) for setup %s\n\n", EV_NS(datastr));
        	 printf("Focus Timing Calibration not run.\n");
         }
         else
         {
        	 printf("\n\n\n\nFocus Timing Calibration ");
            if (options.use_calfile)
            	printf("Loading setup %s  from file\n\n", EV_NS(datastr));
            else
            {
            	printf("Running for setup %s \n\n", EV_NS(datastr));
            }
         }
      }

      if (!ev_FocusTiming(options, fixtureLengths, lsModes, fcalResults))
      {
         Cal_result = FAIL;
         error_occured = TRUE;
      }

      if (tr_sp->reset_flag != EVs_RUN_MODE) {
         CalObject.SetToStandardCal();
         return FAIL;
      }

      EV_CURTP -> SetSSFlag (StoredState);             // return to previous stored state state
   }  //if any valid Test_pins                             
   else
   {
      printf("\n**FAIL**\n");
      printf("***** No Valid Pins found! Focus Calibration not run! *****\n\n");
      Cal_result = FAIL;
   }

//   if ((Cal_result == PASS) && (CalObject.GetLocalCalID() != (CalObject.IsStandardCal())))
   if (Cal_result == PASS)
      CalObject.SetToFocusCal();
   else
      CalObject.SetToStandardCal();

   if (error_occured)
   {
      sprintf (datastr, "Focus Calibration Failed\nSee Output for Error Messages");
      tr_error_handler (ERR_CONTINUE, TIMING_CAL, ERR_TR, "!ERROR_1_STR", 0, NULL, -1, datastr);
   }
   return PASS;
   //===============================================
}

// =============================

//
// Start this class with a pointer to a dynamically allocated
// object and when this class goes out of scope the object
// will be deleted
class EVc_FocusCalCleanUp
{
   private:
      EVc_LB_LengthClass *LB_LengthCal;
      EVc_DriveAlignClass *DriveAlign;
      EVc_TCalDataClass *TCalData;
      EVc_PinAttrs *PinAttrs;
      EVc_TCalPrims *TCalPrims;
      CalDLOG* DLOG;       
   public:
      EVc_FocusCalCleanUp(
                  EVc_LB_LengthClass *LB_LengthCal_arg,
                  EVc_DriveAlignClass *DriveAlign_arg,
                  EVc_TCalDataClass *TCalData_arg,
                  EVc_PinAttrs *PinAttrs_arg,
                  EVc_TCalPrims *TCalPrims_arg,
                  CalDLOG* DLOG_arg) :
                  LB_LengthCal(LB_LengthCal_arg),
                  DriveAlign(DriveAlign_arg),
                  TCalData(TCalData_arg),
                  PinAttrs(PinAttrs_arg),
                  TCalPrims(TCalPrims_arg),
                  DLOG(DLOG_arg) {}
      ~EVc_FocusCalCleanUp()
      {
         if (LB_LengthCal) delete LB_LengthCal;
         if (DriveAlign) delete DriveAlign;
         if (TCalData) delete TCalData;
         if (PinAttrs) delete PinAttrs;
         if (TCalPrims) delete TCalPrims;
         if (DLOG) delete DLOG;
      }
};

//******************************************************************************************
//                               FOCUS TIMING CAL MAIN MODULE                                      
//******************************************************************************************

//This version of ev_FocusTiming is used for the Test Method version of
//timing calibration which can be used to either deskew system timing to
//the DUT socket and, if desired, deskew the timing based off of different
//user levels.
int32 ev_FocusTiming(FCalOptInfo options,
                     FcalFixtureVector &fixtureLengths,
                     FcalModeVector &lsModes,
                     FcalStatusVector &fcalResults)
{
 
   TR_DEBUG0(TIMING_CAL, BIT_0, FALSE, "Enter ev_FocusTiming");

   boolean calcont          = TRUE;              //Used if focus cal fails.
   //boolean save_cal_factors = TRUE;
   boolean Cal_Result       = TRUE;              //Assume PASS
   Time_Cal_Type cal_type   = options.tctype;
   UTLCalibration CalObject(options.calID);
   int caltable_ID = CalObject.GetReservedCalID();

   boolean logSTDF_Data = FALSE;

   //SPR 126239 - Look for op-var FCAL_LOG_STDF.  If found, pay attention to it,
   //otherwise set logging of STDF data to FALSE for focus cal.
   if (TR_SymbolExists("FCAL_LOG_STDF"))
   {
      BaseSymbol *symb;
      Expr *ee;

      symb = TR_FindSymbol ("FCAL_LOG_STDF");
      if ((symb != NULL) && (symb->GetType() == EV_TEST_OPTIONS))
      {
         ee = ((EVO_Option *) symb)->GetContent();
         if ((ee != NULL) && (ee->GetFundementalType() == EXPR_BOOLEAN))
             logSTDF_Data = ee->GetIntValue();
         printf("Found FCAL_LOG_STDF OP-VAR of value %d\n", logSTDF_Data);
      }
   }

   CalDLOG* DLOG = new CalDLOG(logSTDF_Data);  //Create new datalog object

   //SPR 126392 - Add init of test ID registry to default.
   DiagCriteria::useRegistry(localRegistry);

   if (cal_type == EVf_FixtureCal)
       DLOG->SetTestTitle("FixtureCal:");
//   else
//       DLOG->SetTestTitle("FocusCal:");

   DLOG->DLOGflt.dlog_printf("Test object name = %s\n",EV_NS(evc_RunTime::GetTestObjectName()));

   // Force Base Period to 1nS.  This needs to be done BEFORE the timecal
   //class is instantiated.
   write_float(BASE_PER, TCH(0), 625e-12, __FILE__, __LINE__);

   EVc_PinAttrs *PinAttrs = new EVc_PinAttrs(options.calPins, options.calPins, cal_type, lsModes, options.calID);
   EVc_TCalPrims *TCalPrims = new EVc_TCalPrims(*PinAttrs);

   //Create LB length class if LB cal is selected.
   EVc_LB_LengthClass *LB_LengthCal = NULL;
   if ((options.lb_cal) && (!options.use_calfile))  //SPR 100100 - Don't create object if loading from file.
   {
      boolean flushLengthCache = (options.flush_length_cache || (caltable_ID == 1 && FALSE));
//__FIX_ME__  Change LengthClass to get file name from calId->Object
      char tmpBuff[256];
      strcpy(tmpBuff, options.cache_suffix.c_str());

      LB_LengthCal = new EVc_LB_LengthClass(*PinAttrs, *TCalPrims, DLOG, flushLengthCache, tmpBuff);
   }

   //Create drive align class if drive align is selected.
   EVc_DriveAlignClass *DriveAlign = NULL;
   if ((options.drive_align) && (!options.use_calfile))  //SPR 100100 - Don't create object if loading from file.
   {
      boolean flushDriverCache = (options.flush_driver_cache || (caltable_ID == 1 && FALSE));
      DriveAlign = new EVc_DriveAlignClass(*PinAttrs, *TCalPrims, DLOG, flushDriverCache);
   }

   //Create data class
   EVc_TCalDataClass *TCalData = new EVc_TCalDataClass(*PinAttrs,
                                                       *TCalPrims,
                                                       LB_LengthCal,
                                                       DriveAlign,
                                                       options.calID,
                                                       DLOG);

   // When this object goes out of scope, the destructor will free all of these dynamically
   // allocated objects.
   EVc_FocusCalCleanUp focusCalCleanUp(LB_LengthCal, DriveAlign, TCalData, PinAttrs, TCalPrims, DLOG);

   //=====================================================================================================
   //Load cal factors from file
   //=====================================================================================================
   if (options.use_calfile)
   {
      //Read in system related information from file
      if ((!TCalData->EVc_CalAction(EVc_ReadSysInfoFile)) && !dspErrorMsgWait(TCalPrims->EVc_GetErrStr(), FALSE)) 
         return FALSE;

      if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

      //Get current information from system
      PinAttrs->EVc_CalAction(EVc_GatherSysInfo);

      if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

      //Check current system against previously saved data
      if ((!TCalData->EVc_CalAction(EVc_CheckBoards)) && !dspErrorMsgWait(TCalPrims->EVc_GetErrStr(), FALSE))
         return FALSE;

      //Get levels and low-speed information
      if (!PinAttrs->EVc_CalAction(EVc_GetUserModes))
         return FALSE;

      if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

      //Read in focus cal values.
      if ((!TCalData->EVc_CalAction(EVc_ReadUserFocusFile)) && !dspErrorMsgWait(TCalPrims->EVc_GetErrStr(), FALSE))
         return FALSE;
      
      if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

      bool installedTMU[TMU_Board_Count];
     
      EVm_InstalledTMUs(installedTMU);
      if (installedTMU[0] || installedTMU[1] || installedTMU[2] || installedTMU[3])
         TCalData->EVc_CalAction(EVc_UploadCtmuLB_Offsets);  //Upload focus cal loadboard offsets to the CTMU object.

      if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

      //Normalize compare values
      TCalData->EVc_CalAction(EVc_NormalizeFocusFile);  //Comp values only.

      if (!TCalData->CheckCompFactorSpread())
         Cal_Result = FALSE;

      if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

      TCalData->EVc_CalAction(EVc_StuffBFT);  //Send cal factors to TPA

      if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

      //Update status vector with cal results
      ev_SiteNumber siteNum;
      ev_SiteInfo active = EV_CURTP->GetActiveSites();
      ev_SiteIterator siteIter(EV_CURTP->GetSelectedSites());
      set_active_sites(active);

      int32 pinCnt = 0, tstrChan;
      EV_Pgid temp_pin;

      evPinIterator pinInfo(options.calPins);
      for (temp_pin = pinInfo.Next(); !pinInfo.Done(); temp_pin = pinInfo.Next())  //Check group.
      {
         //Now iterate through all sites for the current temp_pin.
         for (siteNum = siteIter.Start(); !siteIter.Done(); siteNum = siteIter.Next())
         {
            tstrChan = temp_pin.GetTCNum(siteNum);  //Get real tester channel for this pgid pin for this site.

            //Update data structure with pass/fail status
            fcalResults[siteNum][pinCnt] = !TCalData->GetData(EVc_FailBucket, tstrChan);
         }  //Site loop

         pinCnt++;

      }  //Pin loop

      return TRUE;

   }  //if (options.use_calfile)

   //=====================================================================================================
   //If we're not using the cal file then run calibration
   //=====================================================================================================

   //Set up pointer back to data class in our cal classes
   if ((options.lb_cal) && (LB_LengthCal != NULL))
      LB_LengthCal->SetTCalDataPtr(TCalData);

   if ((options.drive_align) && (DriveAlign != NULL))
      DriveAlign->SetTCalDataPtr(TCalData);

   char calfileName[128];
   if (cal_type == EVf_FixtureCal)
      //__FIX_ME__ need to have standardized name for temporary fixture cal file.
      strcpy(&calfileName[0], "tempFixtureCal");
   else
   {
       if (cal_type == EVf_FocusCal_DCV)
       {
 	   strcpy(&calfileName[0], options.dcvFcalName.c_str());
           TCalData->udateFCalFileName(calfileName);
	   char dlogMsg[256];
	   sprintf(dlogMsg, "\n\n\n\nFocus Timing Calibration Running for setup %s \n\n", options.dcvFcalName.c_str());
	   DCV::GenericDlog::DLogTestMessage(1, dlogMsg);
       }
       else
 	   strcpy(&calfileName[0], CalObject.GetFileName());
   }

   //Check to see if we can create/write the cal file
   if (!TCalData->EVc_ChequeFocusFile(calfileName))
      return FALSE;

   TCalPrims->EVc_CalAction(EVc_PreCalInit);

   if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

   //Read in system information file to get previously generated
   //calibration data.
   if ((!TCalData->EVc_CalAction(EVc_ReadSysInfoFile)) && !dspErrorMsgWait(TCalPrims->EVc_GetErrStr(), FALSE)) 
      return FALSE;
    
   //Saves initial state of tester to be restored later.
   //Gets user setups from entry objects.
   if (!PinAttrs->EVc_CalAction(EVc_SaveInitialCondition))
      return FALSE;

   if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

   //Force Base Period to 1nS.  This is the proper place for this.  The reson it's done at
   //the top of the function as well is that the TimeCal class currently doesn't reset the
   //LSBs based on the user base period.
   write_float(BASE_PER, TCH(0), 625e-12, __FILE__, __LINE__);

   TCalData->EVc_CalAction(EVc_InitPinRTD);                                  //Init all RTD values to default

   if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

   PinAttrs->EVc_CalAction(EVc_GatherSysInfo);           //Get system board IDs, etc.

   if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

   if ((!TCalData->EVc_CalAction(EVc_CheckBoards)) && !dspErrorMsgWait(TCalPrims->EVc_GetErrStr(), FALSE)) 
   {
      PinAttrs->EVc_CalAction(EVc_RestoreInitialCondition);
      return FALSE;
   }
  
   TCalPrims->EVc_CalAction(EVc_LoadTimeCalPat);  //Load timing cal pattern
   TimeCalSearchOptions::create()->SetUseCalibratedValues(FALSE);  //Reset flag to run searches calibrated
   TimeCalSearchOptions::create()->SetNeedCpmReload(TRUE);  //Set flag to reload CPM

   if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

   pin_mode(options.calPins, EV_DRIVER_DROFF, EV_STROBE_MASK, LOAD_OFF_PIN, __FILE__, __LINE__, FALSE );

   tr_disconnect(options.calPins, (MEAS_RELAY | DCL_RELAY | CAL_RELAY | CAL1_RELAY), 5.0e-3);

   TCalPrims->EVc_CalAction(EVc_StopPat);  // make sure busy is off.

   if (options.drive_align)
   {
//      EVc_DriveAlignClass DriveAlign(PinAttrs, TCalPrims, DLOG);
      if (!DriveAlign->Execute())
      {
         Cal_Result = FALSE;
         printf("DriveAlign Failed!\n");
      }
   }

   if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

   boolean matchPins = FALSE;
   // PAR - ERT 95249 - If focus cal is called from a diag program, 
   // use the diag option to calibrate accurate to the DCL
   bool diag_focus_cal = (EV_CURTP->IsDiagProg() == EV_DIAG_PROG);
   if (diag_focus_cal || (cal_type == EVf_FocusCal_DCV))
   {
     // if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
	   DLOG->DLOGflt.dlog_printf ("Focus cal called from a diagnostic, will skip measuring DUT lengths\n");
   }
   else
   {
      //Copy current LB data into LB_LengchCal class object
      ev_SiteNumber siteNum;
      ev_SiteInfo active = EV_CURTP->GetActiveSites();
      ev_SiteIterator siteIter(EV_CURTP->GetSelectedSites());
      set_active_sites(active);

      int32 pinCnt = 0, tstrchan;
      EV_Pgid temp_pin;

      EVc_TCal_SystemInfo *SysInfo = new EVc_TCal_SystemInfo;
      SysInfo->EVc_ReadInfoFile(EVf_FocusCal);  //This will work for Focus or Fixture cal

      evPinIterator pinInfo(options.calPins);
      for (temp_pin = pinInfo.Next(); !pinInfo.Done(); temp_pin = pinInfo.Next())  //Check group.
      {
         //Now iterate through all sites for the current temp_pin.
         for (siteNum = siteIter.Start(); !siteIter.Done(); siteNum = siteIter.Next())
         {
            tstrchan = temp_pin.GetTCNum(siteNum);  //Get real tester channel for this pgid pin for this site.

            //If we're running fixture cal, then stuff the LB length object.
            //Otherwise, directly stuff the TcalData object with the standard
            //DCL->Pogo length + fixture length. 
            if (options.lb_cal)
               LB_LengthCal->StuffData(tstrchan, fixtureLengths[siteNum][pinCnt]);
            else
            {
               //__FIX_ME__  Need to check to see if the fixture cal value
               //being passed in is a default of some kind.  If it is then
               //add 0.0
		double dcl_dut_length = (cal_type == EVf_FocusCal_DCV) ? 0 : fixtureLengths[siteNum][pinCnt];
               dcl_dut_length += SysInfo->EVc_GetLength(EVc_DUT_Length, tstrchan);
            
               TCalData->StuffData(EVc_DUT_FocusLength, tstrchan, dcl_dut_length);
            }
         }  //Site loop

         pinCnt++;

      }  //Pin loop

      if (SysInfo != NULL)
      {
         delete(SysInfo);
         SysInfo = NULL;
      }

      if (options.lb_cal)
      {
         if (!LB_LengthCal->Execute())
         {
            Cal_Result = FALSE;
            printf("Fixture Cal - Loadboard Length Measurement Failed!\n");
         }
      }


   }
//   else
//__FIX_ME__  Need exception for focus cal as lb_cal isn't enabled
//for focus cal now!!!
//      TCalData->EVc_CalAction(EVc_InitLB_Offsets);         // init to zero, so I can still normalize values.

   if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

   //Upload focus cal loadboard offsets to the CTMU object
   bool installedTMU[TMU_Board_Count];
   EVm_InstalledTMUs(installedTMU);  //Find installed TMU boards
   if (installedTMU[0] || installedTMU[1] || installedTMU[2] || installedTMU[3])
      TCalData->EVc_CalAction(EVc_UploadCtmuLB_Offsets);

   if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

   if (options.lb_cal || options.drive_align)
   {
      TCalData->EVc_CalAction(EVc_NormalizeGroup);

      if (!TCalData->CheckCompFactorSpread())
         Cal_Result = FALSE;

      if (TR_DEBUG(TIMING_CAL, BIT_0, FALSE))
         TCalData->EVc_CalAction(EVc_DisplayTables);
   }

   if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

   EVc_CalFileActions saveAct = (cal_type == EVf_FocusCal_DCV) ? EVc_SaveFocusCalDcvFactors : EVc_SaveFocusCalFactors;
   if (options.savecal)
   {
      if (!TCalData->EVc_CalAction(saveAct))
         /*save_cal_factors = FALSE*/;

      if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;
   }  //if save_cal_factors
   else
   {
      printf("\n****************************************************\n");
      printf("****************************************************\n");
      printf("** WARNING:  Cal files have not been saved due to **\n");
      printf("** the SaveCalFile option being set to FALSE.     **\n");
      printf("****************************************************\n");
      printf("****************************************************\n\n");
   }


   //If we have PECHS differential pins in our pins to cal set then we need
   //to deskew both sides of the differential.
   if (options.drive_align && DriveAlign->DiffPinsToCal())
   {
//         if (!TCalData->EVc_CalAction(EVc_LoadStandardCalFile))
//            Cal_Result = FALSE;         //Load in new focus cal factors

      if (!DriveAlign->CalibrateDiffPairs())
      {
         Cal_Result = FALSE;
         printf("DriveAlign Differential Drive Cal Failed!\n");
      }

      if (options.savecal)
      {	
         if ((!TCalData->EVc_CalAction(saveAct)))
            /*save_cal_factors = FALSE*/;
      }
   }

   if (!TCalData->EVc_CalAction(EVc_LoadStandardCalFile))
      Cal_Result = FALSE;  //Reload standard cal factors

   if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

   if (PinAttrs->EVc_CalAction(EVc_CheckFailPins))  //SPR 102930 - Check for failing pins after normalization.
      Cal_Result = FALSE;

   if (Cal_Result)
   {
      if (cal_type == EVf_FixtureCal)
         TR_DEBUG0(TIMING_CAL, BIT_0, FALSE, "\nFixture Calibration complete. All pins Passed.");
      else if (cal_type == EVf_FocusCal)
         TR_DEBUG0(TIMING_CAL, BIT_0, FALSE, "\nFocus Calibration complete. All pins Passed.");
   }
   else
      PinAttrs->EVc_CalAction(EVc_ListFailPins);

   if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

   if (TR_DEBUG(TIMING_CAL, BIT_9, FALSE))
      TCalData->EVc_CalAction(EVc_DumpCharInfo);

   if (options.lb_cal || options.drive_align)
      TCalData->EVc_CalAction(EVc_StuffBFT);

   if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

   PinAttrs->EVc_CalAction(EVc_RestoreInitialCondition);

   if (Cal_Result)
      DLOG->DLOGflt.pass();
   else                
      DLOG->DLOGflt.fail();

   if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

   EVc_TCal_SystemInfo *SysInfo(0);
   EVc_TCal_FocusInfo *FocusInfo(0);


   if (cal_type == EVf_FixtureCal)
   {
      //Create new SystemInfo and FocusInfo objects
      SysInfo = new EVc_TCal_SystemInfo;
      SysInfo->EVc_ReadInfoFile(EVf_FocusCal);  //This will work for Focus or Fixture cal

      FocusInfo = new EVc_TCal_FocusInfo;

      //Initialize FocusInfo object
      FocusInfo->CalName(EV_NS(calfileName));

      //Read in calfile info into new object
      FocusInfo->EVc_ReadFocusFile();
   }  //cal_type == EVf_FixtureCal

   double measLength = 0.0;
   double user_lb_length = 0;

   ev_SiteNumber siteNum;
   ev_SiteInfo active = EV_CURTP->GetActiveSites();
   ev_SiteIterator siteIter(EV_CURTP->GetSelectedSites());
   set_active_sites(active);

   int32 pinCnt = 0, tstrChan;
   EV_Pgid temp_pin;

   evPinIterator pinInfo(options.calPins);
   for (temp_pin = pinInfo.Next(); !pinInfo.Done(); temp_pin = pinInfo.Next())  //Check group.
   {
      //Now iterate through all sites for the current temp_pin.
      for (siteNum = siteIter.Start(); !siteIter.Done(); siteNum = siteIter.Next())
      {
         tstrChan = temp_pin.GetTCNum(siteNum);  //Get real tester channel for this pgid pin for this site.

         if (cal_type == EVf_FixtureCal)
         {
            //For simulate mode, only stuff the simulated length
            if (FocusInfo)
               measLength = FocusInfo->EVc_GetData(EVc_DUT_FocusLength, tstrChan);
            if (diagUseHW() && SysInfo)
               user_lb_length = measLength - SysInfo->EVc_GetLength(EVc_DUT_Length, tstrChan);

            if (SysInfo && FocusInfo)
               TR_DEBUG3(CALIBRATION, BIT_0, FALSE, "Channel %4d STD CAL TDR length = %fnS, FOCUS CAL TDR length = %fnS",
                      tstrChan, SysInfo->EVc_GetLength(EVc_DUT_Length, tstrChan) * 1e9, FocusInfo->EVc_GetData(EVc_DUT_FocusLength, tstrChan) * 1e9);
            TR_DEBUG2(CALIBRATION, BIT_0, FALSE, "Stuffing tester channel %4d with TDR length of %fnS", tstrChan, user_lb_length * 1e9);

            // \/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/
            //SPR LTXun22220 (ERT 68249)
            //This code block looks at the measured DCL to pogo pin length and the DCL to
            //user loadboard socket length, subtracts the latter from the former, and stuffs
            //the difference (i.e. the length of the user loadbord trace) into the calibration
            //object.  This was requested by TI in order to do sanity checking on their DUT boards.

//__FIX_ME__ Can we use this and its companion function GetUserLB_Length
//           to store the LB lengths in cal ID 0?
//         options.calobj_info->StuffUserLB_Length(tstrchan, user_lb_length);

            //New for Unison - stuff fixture cal value here
            fixtureLengths[siteNum][pinCnt] = user_lb_length;
         }  //cal_type == EVf_FixtureCal

         //Update data structure with pass/fail status
         fcalResults[siteNum][pinCnt] = !TCalData->GetData(EVc_FailBucket, tstrChan);
      }  //Site loop

      pinCnt++;

   }  //Pin loop

   if (cal_type == EVf_FixtureCal)
   {
      if (SysInfo != NULL)
      {
         delete(SysInfo);
         SysInfo = NULL;
      }

      if (FocusInfo != NULL)
      {
         delete(FocusInfo);
         FocusInfo = NULL;
      }
   }  //cal_type == EVf_FixtureCal

   // /\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/

   return Cal_Result;
}  //ev_FocusTiming


boolean dspErrorMsgWait(const char* msg_local, boolean isError)
{
   char buf[256];
   int  rslt;

   if (isError)
   {
      sprintf (buf, "\n***ERROR*** %s\nUnable to continue with FOCUS Calibration.", msg_local);

      tr_error_handler(ERR_EVERROR, TIMING_CAL, ERR_TR, "!ERROR_1_STR", 0, NULL, -1, buf);

      return FALSE;
   }

   sprintf (buf, "\n***ERROR*** %s\nDo you wish to continue with FOCUS Calibration???", msg_local);

   rslt = tr_error_handler(ERR_YES_NO, TIMING_CAL, ERR_TR, "!ERROR_1_STR", 0, NULL, -1, buf);

   if (!rslt)
   {
      printf("\n***ERROR*** %s\nDid not continue with Focus Calibration!\n\n", msg_local); 
      return FALSE;
   }

   return TRUE;
}
