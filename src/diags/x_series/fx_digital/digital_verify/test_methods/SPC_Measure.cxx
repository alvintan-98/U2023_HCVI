////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2008 by LTX,                 //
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
// Module: SPC_Measure.cxx
// Created: May 20, 2008
// Description:
//         Source file for DCV version of SPCmesure test method.
//
// History:
//           080520  -mpb- Created.
//           080801  -mpb- SPR 121843 - Integrate updates for On/Off edge verification.
//           080902  -mpb- SPR 122231 - Update code to properly set up pin mode for On/Off edge verifications.
//           090630  -mpb- SPR 125857 - Change to use DIFF Comp for measuring DIFF Drive

//
// NOTE: IMPORTANT!!!!!  This test method requires that the pattern ALREADY BE LOADED
//       before execution.  This is planned to be accomplished by a stand-alone
//       test method in the on-init flow of the program.  This is VERY specialzed
//       method that should NOT be used in any other programs without a VERY good
//       understanding of its inner workings!
//
////////////////////////////////////////////////////////////////////////////////////


#include "SPC_Measure.hxx"
#include "include/etic/EVe_TestPins.hxx"
#include "include/etic/EVe_VoltagePs.hxx"
#include "include/etic/EVe_WriteFloat.hxx"
#include "include/gpib.hxx"
#include "include/etic/EVe_VXControl.hxx"
#include "include/hp34401a.hxx"
#include "include/etic/EVe_WriteInt.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include "SPC_Measure.mid"
#include <etic/EVe_TimeSearch.hxx>
#include <spc_DataFuncs.hxx>  //For ev_DBValues
#include <diagLoaders.hxx>  //For DCV pattern loader
#include "include/rtls_stubs.h"
#include <diagTestOpt.hxx>  //for dcvTestOpt class
#include <diagCriteria.hxx>  //for dcvCriteria class
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter

#include "xs/XS_Utilities.h" // For XS_VerifyPinGroup

using namespace DCV;

//#if !defined(GLOBOBJS_HXX)
//#include <globObjs.hxx>
//#endif
//static SPCFile *GlobSPC_ColumnFile = 0;

static int SPC_NUM_BINS = 80;
#define SPC_BIN_VALUE		12.5e-12
#define SPC_MAX_BIN_VALUE	((SPC_NUM_BINS / 2) * SPC_BIN_VALUE)
#define SPC_MIN_BIN_VALUE	(SPC_MAX_BIN_VALUE * -1)
//  SPC Specs - Drive +/- 200pS; Compare +/- 200pS; Dut Bd +/- 15pS
static double SPC_MAX_VALUE = 400e-12;
static double SPC_MIN_VALUE = -400e-12;
static double SPC_PECHS_MAX_VALUE = 300e-12;
static double SPC_PECHS_MIN_VALUE = -300e-12;
static double SPC_PECHV_MAX_VALUE = 2000e-12;
static double SPC_PECHV_MIN_VALUE = -2000e-12;
static double periodVal = 0.0;
static double edgeTime = 0.0;
double   periodValArr[6] = {18.75e-9, 10.0e-9, 14.999e-9, 27.6e-9, 51.0e-9, 100.0e-9};
double   edgeTimeArr[6][3] = {{ 0.0, 11.11e-9,  26.0e-9 }, { 0.0, 1.4e-9,  7.9e-9 }, { 0.0, 4.5e-9,  9.0e-9 }, { 0.0, 12.0e-9,  30.0e-9 }, { 0.0, 50.0e-9,  50.01e-9 }, { 0.0, 100.0e-9,  107.11e-9 }};
static double saveCVH, saveCVL;

//BEGIN HISTORGRAM STUFF
// \/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/
static ev_DBValues GlobalDB;		// statistics for this run of program
static ev_DBValues ColumnDB;		// statistics for this column
static signed int   HistogramArray[256];   	//This array is cleared at the StartOfTest will contain the
                                    	//counts for a Histogram with 41 bins from -1000pS to +1000pS
static double MaxHistogramCount;    	//Keep track of the largest Bin count in the histogram
static signed int   OutOfHistogramCount;  	//Keep a count of the Measurements that got thrown out of the histogram
static signed int   RemovedCount;
static int    FailingPinArray[MAX_TESTER_PINS_ARRAYSIZE];
static char   TestedPins[MAX_TESTER_PINS_ARRAYSIZE];
static char TestName[128];

//Global booleans for usage with OpVars
static boolean LogFailsOnly = FALSE;
static boolean LogHistOnly = FALSE;
static boolean HO_Test = FALSE;
static boolean HO_Error = FALSE;
static boolean oldSPC_Stats = FALSE;  //Olde style of SPC reporting

//Test ID related vars
static int32 testID_Cnt = 0;  //Keep track of current test ID - incremented by value of testID_Inc
static int32 testID_Inc = 100000;
static int32 testID_Save = 0;  //Initial value of test ID taken on first column
static int32 curPinType = EVc_PECFX;
static boolean columnBegin = FALSE;

namespace
{
    enum tstTypes {
	SPC_DCV_Norm = 0,
	SPC_DCV_Vtt = 1,
	SPC_DCV_Mux = 2,
	SPC_DCV_MuxVtt = 3,
	SPC_DCV_Diff = 4,
	SPC_DCV_DiffVtt = 5
    };
};
 
//=================================================================================

static boolean isDriveTest(SPC_Measure::EVs_TestMarker testMarker)
{
   switch (testMarker)
   {
      case SPC_Measure::EVs_TG1_H:
      case SPC_Measure::EVs_TG1_ON_H:
      case SPC_Measure::EVs_TG1_OFF_H:
      case SPC_Measure::EVs_TG2_H:
      case SPC_Measure::EVs_TG2_ON_H:
      case SPC_Measure::EVs_TG2_OFF_H:
      case SPC_Measure::EVs_TG3_H:
      case SPC_Measure::EVs_TG3_ON_H:
      case SPC_Measure::EVs_TG3_OFF_H:
      case SPC_Measure::EVs_TG1_L:
      case SPC_Measure::EVs_TG1_ON_L:
      case SPC_Measure::EVs_TG1_OFF_L:
      case SPC_Measure::EVs_TG2_L:
      case SPC_Measure::EVs_TG2_ON_L:
      case SPC_Measure::EVs_TG2_OFF_L:
      case SPC_Measure::EVs_TG3_L:
      case SPC_Measure::EVs_TG3_ON_L:
      case SPC_Measure::EVs_TG3_OFF_L:
      case SPC_Measure::EVs_TG4_H:
      case SPC_Measure::EVs_TG4_ON_H:
      case SPC_Measure::EVs_TG4_OFF_H:
      case SPC_Measure::EVs_TG4_L:
      case SPC_Measure::EVs_TG4_ON_L:
      case SPC_Measure::EVs_TG4_OFF_L:
         return TRUE;
   }
   return FALSE;
}


static boolean isCompTest(SPC_Measure::EVs_TestMarker testMarker)
{
   switch (testMarker)
   {
      case SPC_Measure::EVs_TG1_ES_H:
      case SPC_Measure::EVs_TG1_ES_L:
      case SPC_Measure::EVs_TG1_OW_H:
      case SPC_Measure::EVs_TG1_OW_L:
      case SPC_Measure::EVs_TG2_ES_L:
      case SPC_Measure::EVs_TG2_ES_H:
      case SPC_Measure::EVs_TG2_CW_H:
      case SPC_Measure::EVs_TG2_CW_L:
      case SPC_Measure::EVs_TG3_ES_H:
      case SPC_Measure::EVs_TG3_ES_L:
      case SPC_Measure::EVs_TG3_OW_H:
      case SPC_Measure::EVs_TG3_OW_L:
      case SPC_Measure::EVs_TG4_ES_H:
      case SPC_Measure::EVs_TG4_ES_L:
      case SPC_Measure::EVs_TG4_CW_H:
      case SPC_Measure::EVs_TG4_CW_L:
         return TRUE;
   }
   return FALSE;
}


//static const char *GetTestDesc (SPC_Measure::EVs_TestMarker testNo,
static void GetTestDesc (char *testDesc,
                         SPC_Measure::EVs_TestMarker testNo,
                         SPC_Measure::EVs_LoadMode loadMode,
                         SPC_Measure::EVs_PinMode pinMode)
{
   switch (testNo)
   {
      case SPC_Measure::EVs_TG1_H:     strcpy(testDesc, "TG1_High");      break;
//    case SPC_Measure::EVs_TG1_ON_H:  strcpy(testDesc, "TG1_ON_High_VTT");
      case SPC_Measure::EVs_TG1_ON_H:  strcpy(testDesc, "TG1_ON_High");   break;
//    case SPC_Measure::EVs_TG1_OFF_H: strcpy(testDesc, "TG1_OFF_High_VTT");
      case SPC_Measure::EVs_TG1_OFF_H: strcpy(testDesc, "TG1_OFF_High");  break;
      case SPC_Measure::EVs_TG1_L:     strcpy(testDesc, "TG1_Low");       break;
      case SPC_Measure::EVs_TG1_ON_L:  strcpy(testDesc, "TG1_ON_Low");    break;
      case SPC_Measure::EVs_TG1_OFF_L: strcpy(testDesc, "TG1_OFF_Low");   break;
      case SPC_Measure::EVs_TG2_H:     strcpy(testDesc, "TG2_High");      break;
      case SPC_Measure::EVs_TG2_ON_H:  strcpy(testDesc, "TG2_ON_High");   break;
      case SPC_Measure::EVs_TG2_OFF_H: strcpy(testDesc, "TG2_OFF_High");  break;
      case SPC_Measure::EVs_TG2_L:     strcpy(testDesc, "TG2_Low");       break;
      case SPC_Measure::EVs_TG2_ON_L:  strcpy(testDesc, "TG2_ON_Low");    break;
      case SPC_Measure::EVs_TG2_OFF_L: strcpy(testDesc, "TG2_OFF_Low");   break;
      case SPC_Measure::EVs_TG3_H:     strcpy(testDesc, "TG3_High");      break;
      case SPC_Measure::EVs_TG3_ON_H:  strcpy(testDesc, "TG3_ON_High");   break;
      case SPC_Measure::EVs_TG3_OFF_H: strcpy(testDesc, "TG3_OFF High");  break;
      case SPC_Measure::EVs_TG3_L:     strcpy(testDesc, "TG3_Low");       break;
      case SPC_Measure::EVs_TG3_ON_L:  strcpy(testDesc, "TG3_ON_Low");    break;
      case SPC_Measure::EVs_TG3_OFF_L: strcpy(testDesc, "TG3_OFF_Low");   break;
      case SPC_Measure::EVs_TG4_H:     strcpy(testDesc, "TG4_High");      break;
      case SPC_Measure::EVs_TG4_ON_H:  strcpy(testDesc, "TG4_ON_High");   break;
      case SPC_Measure::EVs_TG4_OFF_H: strcpy(testDesc, "TG4_OFF_High");  break;
      case SPC_Measure::EVs_TG4_L:     strcpy(testDesc, "TG4_Low");       break;
      case SPC_Measure::EVs_TG4_ON_L:  strcpy(testDesc, "TG4_ON_Low");    break;
      case SPC_Measure::EVs_TG4_OFF_L: strcpy(testDesc, "TG4_OFF_Low");   break;
      case SPC_Measure::EVs_TG1_ES_H:  strcpy(testDesc, "TG1_ES_High");   break;
      case SPC_Measure::EVs_TG1_ES_L:  strcpy(testDesc, "TG1_ES_Low");    break;
      case SPC_Measure::EVs_TG1_OW_H:  strcpy(testDesc, "TG1_OW_High");   break;
      case SPC_Measure::EVs_TG1_OW_L:  strcpy(testDesc, "TG1_OW_Low");    break;
      case SPC_Measure::EVs_TG2_ES_H:  strcpy(testDesc, "TG2_ES_High");   break;
      case SPC_Measure::EVs_TG2_ES_L:  strcpy(testDesc, "TG2_ES_Low");    break;
      case SPC_Measure::EVs_TG2_CW_H:  strcpy(testDesc, "TG2_CW_High");   break;
      case SPC_Measure::EVs_TG2_CW_L:  strcpy(testDesc, "TG2_CW_Low");    break;
      case SPC_Measure::EVs_TG3_ES_H:  strcpy(testDesc, "TG3_ES_High");   break;
      case SPC_Measure::EVs_TG3_ES_L:  strcpy(testDesc, "TG3_ES_Low");    break;
      case SPC_Measure::EVs_TG3_OW_H:  strcpy(testDesc, "TG3_OW_High");   break;
      case SPC_Measure::EVs_TG3_OW_L:  strcpy(testDesc, "TG3_OW_Low");    break;
      case SPC_Measure::EVs_TG4_ES_H:  strcpy(testDesc, "TG4_ES_High");   break;
      case SPC_Measure::EVs_TG4_ES_L:  strcpy(testDesc, "TG4_ES_Low");    break;
      case SPC_Measure::EVs_TG4_CW_H:  strcpy(testDesc, "TG4_CW_High");   break;
      case SPC_Measure::EVs_TG4_CW_L:  strcpy(testDesc, "TG4_CW_Low");    break;
      default:  strcpy(testDesc, "???");
   }
   switch(loadMode)
   {
      case SPC_Measure::EVs_Load_Active:
         strcat(testDesc, "_Act");
         break;
      case SPC_Measure::EVs_Load_VTT:
         strcat(testDesc, "_VTT");
         break;
      case SPC_Measure::EVs_Load_NA:
         break;
   }
   switch(pinMode)
   {
      case SPC_Measure::EVs_MuxMode:
         if (isDriveTest(testNo))
            strcat(testDesc, "_DMUX");
         else
            strcat(testDesc, "_CMUX");
         break;
      case SPC_Measure::EVs_DiffDrive:
         strcat(testDesc, "_DDIFF");
         break;
      case SPC_Measure::EVs_DiffComp:
         strcat(testDesc, "_CDIFF");
         break;
      case SPC_Measure::EVs_NormalMode:  break;
   }
}

static void InitColumnHist ()
{
   // Get the Param Values from the active spec category.
   ColumnDB.Init ();
   strcpy (TestName, EV_NS (ev_RunTime.GetTestName ()));
}

static void PutValIntoHistogram (double Val, int t_pin)
{
   int Bin = (int)rint ((Val + SPC_MAX_BIN_VALUE) / SPC_BIN_VALUE);
   if ((Bin < 0) || (Bin > SPC_NUM_BINS))
   {  
      OutOfHistogramCount++; 
      if (OutOfHistogramCount > MaxHistogramCount) 
         MaxHistogramCount=OutOfHistogramCount;
   }
   else
   {
      HistogramArray[Bin]++;
      if (HistogramArray[Bin] > MaxHistogramCount) 
         MaxHistogramCount=HistogramArray[Bin];
   }

   if (((ev_ts->UserConfig.FX_BoardChan_Map[t_pin] == EVb_PECFXHV) && ((Val > SPC_PECHV_MAX_VALUE) || (Val < SPC_PECHV_MIN_VALUE))) ||
       ((ev_ts->UserConfig.FX_BoardChan_Map[t_pin] != EVb_PECFXHV) && ((Val > SPC_MAX_VALUE) || (Val < SPC_MIN_VALUE))))
      FailingPinArray[t_pin]++;

   TestedPins[t_pin] = 1;
}

static void ReportValue (DiagCriteriaFlt &diagDLog, tr_float_t val, int t_pin,
                         SPC_Measure::EVs_TestMarker testNo,
                         SPC_Measure::EVs_LoadMode loadMode,
                         SPC_Measure::EVs_PinMode pinMode,
                         tm_rslt &TM_result, 
						 unsigned int& s)
{
   double Val = val;
   char dlogStr[256];
   char dlogMsg[256];
   char testDesc[256];

   if (tr_sp -> hwp_to_hw == 0)  // in Simulate mode
   {
      int rand_val = rand_r (&s);
      switch (rand_val & 7) {
         case 6:
            Val = (SPC_BIN_VALUE * -8) + (((rand_val >> 3) & 0xf) * SPC_BIN_VALUE) + (SPC_BIN_VALUE / 4);
            break;
         case 7:
            Val = (SPC_BIN_VALUE * -16) + (((rand_val >> 6) & 0x1f) * SPC_BIN_VALUE) + (SPC_BIN_VALUE / 4);
            break;
         default:
            Val = (SPC_BIN_VALUE * -3) + ((rand_val & 0x7) * SPC_BIN_VALUE) + (SPC_BIN_VALUE / 4);
            break;
      }
   }

   GetTestDesc (testDesc, testNo, loadMode, pinMode);

   sprintf(dlogStr, "  ");
   if ((Val > SPC_MIN_BIN_VALUE) && (Val < SPC_MAX_BIN_VALUE))
   {
      //If value is at least between reasnable limits then we include it in
      //our historgram
      ColumnDB.AddValue (Val);
      PutValIntoHistogram (Val, t_pin);
      ColumnDB.Calc ();
      if (oldSPC_Stats)
      {
         if (((ev_ts->UserConfig.FX_BoardChan_Map[t_pin] == EVb_PECFXHV) && ((Val > SPC_PECHV_MAX_VALUE) || (Val < SPC_PECHV_MIN_VALUE))) ||
             ((ev_ts->UserConfig.FX_BoardChan_Map[t_pin] != EVb_PECFXHV) && ((Val > SPC_MAX_VALUE) || (Val < SPC_MIN_VALUE))))
         {
            sprintf(dlogStr, "%s", "FAIL");
            // Force fail if test_result still passes
            if (TM_result == (tm_rslt)PASS)
               TM_result = (tm_rslt)FAIL;
            ColumnDB.Calc ();
	    // 32_to_64_porting
            printf("%6.0f   %4d %-15s %-25s %8.3fnS %8.3fnS %10.3fpS %9.3fpS %9.3fpS %9.3fpS %9.3fpS %9.3fpS %7d %s\n",
//                   ColumnDB.Count, t_pin, EV_NS (TestName), EV_NS (GetTestDesc (testNo)), 
                   ColumnDB.Count, t_pin, EV_NS (TestName), EV_NS (testDesc), 
                   periodVal * 1e9, edgeTime * 1e9, Val * 1e12, 
                   ColumnDB.Min * 1e12, ColumnDB.Max * 1e12, ColumnDB.Mean * 1e12, 
                   ColumnDB.StandardDeviation * 1e12, ColumnDB.Spread * 1e12, RemovedCount,
                   dlogStr);
         }
         else if (LogFailsOnly == FALSE)
         {
	    // 32_to_64_porting
            printf("%6.0f   %4d %-15s %-25s %8.3fnS %8.3fnS %10.3fpS %9.3fpS %9.3fpS %9.3fpS %9.3fpS %9.3fpS %7d %s\n",
//                   ColumnDB.Count, t_pin, EV_NS (TestName), EV_NS (GetTestDesc (testNo)), 
                   ColumnDB.Count, t_pin, EV_NS (TestName), EV_NS (testDesc), 
                   periodVal * 1e9, edgeTime * 1e9, Val * 1e12, 
                   ColumnDB.Min * 1e12, ColumnDB.Max * 1e12, ColumnDB.Mean * 1e12, 
                   ColumnDB.StandardDeviation * 1e12, ColumnDB.Spread * 1e12, RemovedCount,
                   dlogStr);
         }
      }  //if (oldSPC_Stats)
   }
   else
   {					/* It's a skipped measurement */
      ColumnDB.Calc ();
      if (oldSPC_Stats)
      {
         sprintf(dlogStr, "%s", "SKIP");
         // Force fail if test_result still passes
         if (TM_result == (tm_rslt)PASS)
            TM_result = (tm_rslt)FAIL;
         RemovedCount++;
	 // 32_to_64_porting
         printf("%6.0f   %4d %-15s %-25s %8.3fnS %8.3fnS %10.3fpS %9.3fpS %9.3fpS %9.3fpS %9.3fpS %9.3fpS %7d %s\n",
//                ColumnDB.Count, t_pin, EV_NS (TestName), EV_NS (GetTestDesc (testNo)), 
                ColumnDB.Count, t_pin, EV_NS (TestName), EV_NS (testDesc), 
                periodVal * 1e9, edgeTime * 1e9, Val * 1e12, 
                ColumnDB.Min * 1e12, ColumnDB.Max * 1e12, ColumnDB.Mean * 1e12, 
                ColumnDB.StandardDeviation * 1e12, ColumnDB.Spread * 1e12, RemovedCount,
                dlogStr);
      }
   }

   if (!oldSPC_Stats)
   {
//      sprintf(dlogStr, "%s_%.3fnS_%.3fnS", EV_NS (GetTestDesc (testNo)), periodVal * 1e9, edgeTime * 1e9);
//      sprintf(dlogMsg, "%s_%.3fnS_%.3fnS", EV_NS (GetTestDesc (testNo)), periodVal * 1e9, edgeTime * 1e9);
      snprintf(dlogStr, sizeof(dlogStr), "%s_%.3fnS_%.3fnS", EV_NS (testDesc), periodVal * 1e9, edgeTime * 1e9);
      snprintf(dlogMsg, sizeof(dlogMsg), "%s_%.3fnS_%.3fnS", EV_NS (testDesc), periodVal * 1e9, edgeTime * 1e9);

      int32 curID = diagDLog.getTestID();
      int32 pinType = ev_ts->UserConfig.FX_BoardChan_Map[t_pin];
      int32 pecHV_Offset = 10000;
      int32 pecFX2_Offset = 20000;
      int32 pecHS_Offset = 30000;

      if (!columnBegin && (pinType != curPinType))
      {
         //First, remove the current pin type offset from the test ID
         switch (curPinType)
         {
            case EVb_PECFXHV:
               curID -= pecHV_Offset;
               break;
            case EVb_PECFX2:
               curID -= pecFX2_Offset;
               break;
            case EVb_PECHS:
               curID -= pecHS_Offset;
               break;
         }
      }

      if (columnBegin || (pinType != curPinType))
      {
         columnBegin = FALSE;
         //Next set the new ID and limits
         switch (pinType)
         {
            case EVb_PECFX:
               diagDLog.setLower(SPC_MIN_VALUE);
               diagDLog.setUpper(SPC_MAX_VALUE);
               break;
            case EVb_PECFXHV:
               curID += pecHV_Offset;
               diagDLog.setLower(SPC_PECHV_MIN_VALUE);
               diagDLog.setUpper(SPC_PECHV_MAX_VALUE);
               break;
            case EVb_PECFX2:
               curID += pecFX2_Offset;
               diagDLog.setLower(SPC_MIN_VALUE);
               diagDLog.setUpper(SPC_MAX_VALUE);
               break;
            case EVb_PECHS:
               curID += pecHS_Offset;
               diagDLog.setLower(SPC_PECHS_MIN_VALUE);
               diagDLog.setUpper(SPC_PECHS_MAX_VALUE);
               break;
         }
      }  //if (pinType != curPinType)
      curPinType = pinType;

      diagDLog.setTestID(curID);

      if (!diagDLog.between(t_pin, dlogStr, Val, dlogMsg))
      {
         if (HO_Error)
         {
            char dlogStr[128];
//            sprintf(dlogStr, "Measurement %s failed", EV_NS (GetTestDesc (testNo)));
            snprintf(dlogStr, sizeof(dlogStr), "Measurement %s failed", EV_NS (testDesc));
            EV_BreakPoint(dlogStr);
         }

         if (TM_result == (tm_rslt)PASS)
            TM_result = (tm_rslt)FAIL;
      }
   }
}  //ReportValue

static tr_float_t ColumnSummary (SPC_Measure::EVs_TestMarker testNo,
                                 SPC_Measure::EVs_LoadMode loadMode,
                                 SPC_Measure::EVs_PinMode pinMode)
{
   char testDesc[256];
   GetTestDesc (testDesc, testNo, loadMode, pinMode);

   ColumnDB.Calc ();
//   if (!oldSPC_Stats || LogHistOnly)
//      printf(".");  //Print out something to let us know that we're running
//   else
   if (oldSPC_Stats && !LogHistOnly)
      printf("%6.0f Column %-25s %-20s %8.3fnS %8.3fnS                %9.3fpS %9.3fpS  %9.3fpS %9.3fpS %9.3fpS %7d\n",	  // 32_to_64_porting
//             ColumnDB.Count, EV_NS (TestName), EV_NS (GetTestDesc (testNo)), 
             ColumnDB.Count, EV_NS (TestName), EV_NS (testDesc), 
             periodVal * 1e9, edgeTime * 1e9,
             ColumnDB.Min * 1e12, ColumnDB.Max * 1e12, ColumnDB.Mean * 1e12, 
             ColumnDB.StandardDeviation * 1e12, ColumnDB.Spread * 1e12, RemovedCount);

//   if (GlobSPC_ColumnFile)
//   {
//      fprintf(GlobSPC_ColumnFile->file, "%d  %f   %f\n", (int)testNo, ColumnDB.Mean * 1e12, ColumnDB.Spread * 1e12);
//   }

   GlobalDB.Update (ColumnDB);
   GlobalDB.Calc ();
   if (oldSPC_Stats && (!LogHistOnly))
      printf("%6.0f Global %-25s %-20s %8.3fnS %8.3fnS                %9.3fpS %9.3fpS  %9.3fpS %9.3fpS %9.3fpS %7d\n",	// 32_to_64_porting
//             GlobalDB.Count, EV_NS (TestName), EV_NS (GetTestDesc (testNo)), 
             GlobalDB.Count, EV_NS (TestName), EV_NS (testDesc), 
             periodVal * 1e9, edgeTime * 1e9,
             GlobalDB.Min * 1e12, GlobalDB.Max * 1e12, GlobalDB.Mean * 1e12, 
             GlobalDB.StandardDeviation * 1e12, GlobalDB.Spread * 1e12, RemovedCount);

   return(ColumnDB.StandardDeviation);
}

#define SPC_HIST_RESO		40
#if __NOT_READY_YET
static void PrintHistogram()
{
   int CountPerAsteric = (int)ceil (MaxHistogramCount / SPC_HIST_RESO);
   int ii = SPC_HIST_RESO; 

   if (LogHistOnly)
      printf("\n");

   MaxHistogramCount = CountPerAsteric * SPC_HIST_RESO;
   if (CountPerAsteric == 0) 
      CountPerAsteric = 1;
   printf("Counts per Asteric = %d, Biggest Count = %8.0f\n\n", CountPerAsteric, MaxHistogramCount);

   for ( ii = SPC_HIST_RESO; ii > 0; ii--)
   {
      if ((ii % 5) == 0)
         printf("%9d -+", ii * CountPerAsteric);
      else
         printf("           |");
      int test_val = CountPerAsteric * ii;
      for (int bin = 0; bin <= SPC_NUM_BINS; bin++)
      {
         if (HistogramArray[bin] > test_val)
            printf("*");
         else
            printf(" ");
      }
      printf("\n");
   }
   printf ("%9d  |", 0);
   int bin = 0; 
   for ( bin = 0; bin <= SPC_NUM_BINS; bin++)
   {
      if (HistogramArray[bin] > 0)
      {
         if ((HistogramArray[bin] >= CountPerAsteric) || (HistogramArray[bin] > 9))
            printf("*");
         else
            printf("%d", HistogramArray[bin]);	// 32_to_64_porting
      }
      else
         printf(" ");
   }
   printf("\n           -");

   for (bin = 0; bin <= SPC_NUM_BINS; bin++)
      printf("%c", (bin % 5) ? '-' : '+');
   printf("\n");

   for (ii = 2; ii >= 0; ii--)
   {
      printf("            ");
      for (bin = 0; bin <= SPC_NUM_BINS; bin++)
      {
         if ((bin % 5) || (bin == 0) || (bin == SPC_NUM_BINS))
            printf(" ");
         else
         {
            int bin_val = int (fabs ((SPC_MIN_BIN_VALUE + (bin * SPC_BIN_VALUE)) * 1e12) + 0.5); 
            int digit = 0;
            switch (ii)
            {
               case 1:	digit = (bin_val / 10) % 10; break;
               case 2:	digit = (bin_val / 100) % 10; break;
               case 3:	digit = (bin_val / 1000) % 10; break;
               default:	digit = bin_val % 10; break;
            }
            printf("%d", digit);
         }
      }
      printf("\n");
   }

   printf("            ");
   for (bin = 0; bin <= SPC_NUM_BINS; bin++)
      printf("%c", ((bin % 5) || (bin == 0) || (bin == SPC_NUM_BINS)) ? ' ' : 'p');
   printf("\n");

   printf("            ");
   for (bin = 0; bin <= SPC_NUM_BINS; bin++)
      printf("%c", ((bin % 5) || (bin == 0) || (bin == SPC_NUM_BINS)) ? ' ' : 'S');

   printf("\n\n");
}

static const char *FindPinName (int tpin)
{
   ev_SiteIterator Iter (&EVs_LOADED_SITES);
   for (int ii = 0; ii < MAX_PINS; ii++)
   {
      for (int site = Iter.Start (); !Iter.Done (); site = Iter.Next ())
      {
         if (EV_CURTP -> GetPinLog (ii, site) == tpin)
         {
            EV_Pgid temp (ii);
            return temp.GetName ();
         }
      }
   }
   return "";
}

static void PrintTestedPins()
{
   printf("Digital Pins tested:\n    ");
   int start = -1;
   boolean First = TRUE;
   for (int ii = 0; ii < MAX_TESTER_PINS; ii++)
   {
      if (TestedPins[ii])
      {
         if (start < 0)
            start = ii;
      }
      else if (start >= 0)
      {
         if (First)
            First = FALSE;
         else
            printf(",");
         if ((ii - start) == 1)
            printf("%d", start);
         else if ((ii - start == 2))
            printf("%d,%d", start, ii - 1);
         else
            printf("%d..%d", start, ii - 1);
         start = -1;
      }
   }

   if (First)
      printf("    No pins were selected to be tested!\n\n");
   else
      printf("\n\n");     
}

static void PrintFailingPins()
{
   EV_Pgid first (0);
   EV_Pgid second (1);
   int modulo = second.GetTCNum () - first.GetTCNum ();
   boolean NeedHeader = TRUE;

   if (modulo < 1)
      modulo = 2;

   for (int tpin = 0; tpin < MAX_TESTER_PINS; tpin++)
   {
      if (((tpin / modulo) & 1) == 0)  // first of the pair
      {
         if ((FailingPinArray[tpin] > 0) || (FailingPinArray[tpin + modulo] > 0))
         {
            if (NeedHeader)
            {
               printf("Failing pin pairs:   Pin ---- Left ------ #Fails     Pin ---- Right ----- #Fails \n");
               printf("                     ----  ------------  --------    ----  ------------  --------\n");
               NeedHeader = FALSE;
		    
            }
            printf("                     %4d  %12s  %8d    %4d  %12s  %8d\n",
                     tpin, EV_NS (FindPinName (tpin)), FailingPinArray[tpin],
                     tpin + modulo, EV_NS (FindPinName (tpin + modulo)), 
                     FailingPinArray[tpin + modulo]);
         }
      }
   }
}

void ev_SPC_start_of_test()
{
   if (oldSPC_Stats && (!LogHistOnly))
   {
      printf("\nSoftware Revision : %s\n\n", EV_NS(ev_GetTargetName()));
      printf("TesterSPC Specs - Drive +/- 200pS; Compare +/- 200pS; Dut Board +/- 15 pS;\n");
      printf("================================================================================\n");
      printf("TesterSPC Test Program running on Test Head #%d\n", tr_sp -> test_head + 1);
//            123456 123456 123456789012345 12345678901234567890 1234567890 1234567890 123456789012
      printf("Count  Pin    TestObject                TestColTitle           PER         EdgeTime   Measurement");
//            12345678901 12345678901 12345678901 12345678901 12345678901 1234567 1234
      printf("  Min          Max          Mean        Std_Dev     Spread     Removed\n");
//            123456 123456 123456789012345 12345678901234567890 1234567890 1234567890 123456789012
      printf("------ ------ ------------------        --------------------   ----------  ---------- ------------ ");
//            12345678901 12345678901 12345678901 12345678901 12345678901 1234567 1234
      printf("-----------  -----------  ----------- ----------- ----------- ------- ----\n");

      GlobalDB.Init ();
      RemovedCount = 0;
      MaxHistogramCount = 0;
      OutOfHistogramCount = 0;
      memset (HistogramArray, char (0), sizeof (HistogramArray));
      memset (FailingPinArray, char (0), sizeof (FailingPinArray));
      memset (TestedPins, char (0), sizeof (TestedPins));

      dcvTestOpt LogFailsOnly_DT ("LogFailsOnly");
      if( LogFailsOnly_DT.Exist())
         LogFailsOnly = LogFailsOnly_DT.Boolean (__FILE__, __LINE__);
   }
}

/* This function is to be called upon the end of test event by the datalogger */
void ev_SPC_end_of_test()
{ 
   if (oldSPC_Stats)
   {
      GlobalDB.Calc ();
      printf("\n================================================================================\n");
      printf("  Min         Max         Mean        Std_Dev     Spread  Removed\n");
      // 32_to_64_porting
      printf("%9.3fpS %9.3fpS %9.3fpS %9.3fpS %9.3fpS %d\n",
             GlobalDB.Min * 1e12,  GlobalDB.Max * 1e12,  GlobalDB.Mean * 1e12, GlobalDB.StandardDeviation * 1e12, GlobalDB.Spread * 1e12, RemovedCount);

      PrintHistogram();
      PrintTestedPins();
      PrintFailingPins();
   }
}
#endif // #if __NOT_READY_YET

// /\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/\/
//END OF HISTORGRAM STUFF

//static int curState = 0;
#define MAX_TS_CNT 3

struct timingVals
{
      double periodVal;
      double markerVal;
};

struct prevReg
{
   reg_names prevRegT1[2][MAX_TS_CNT];
   reg_names prevRegT2[2][MAX_TS_CNT];
   reg_names prevRegT3[2][MAX_TS_CNT];
   reg_names prevRegT4[2][MAX_TS_CNT];
   reg_names prevRegCT1[2][MAX_TS_CNT];
   reg_names prevRegCT2[2][MAX_TS_CNT];
   reg_names prevRegCT3[2][MAX_TS_CNT];
   reg_names prevRegCT4[2][MAX_TS_CNT];
};

static prevReg holdRegVals; 

enum Pecfx2Mode
{
   spc_D2R2,    //SETUP = 0x000xxxx
   spc_D3R1_A,  //TG3/CT2, i.e. SETUP = 0x400xxxx
   spc_D3R1_B   //TG4/CT1, i.e. SETUP = 0xC00xxxx
};

static Pecfx2Mode currPecFx2Mode;
static Pecfx2Mode prevPecFx2Mode;

static void LoadPeriod(double periodVal)
{
//   printf("Loading period of %fnS\n", periodVal * 1e9);
   tr_write_int(TSPLTSA, ~0, 0x0, 0);
   tr_write_float(TSPER, ~0, periodVal, 0);
}


static const char *getTestType(SPC_Measure::EVs_PinMode pinMode)
{
   switch(pinMode)
   {
      case SPC_Measure::EVs_NormalMode: return("Norm");
      case SPC_Measure::EVs_MuxMode:    return("Mux ");
      case SPC_Measure::EVs_DiffDrive:
      case SPC_Measure::EVs_DiffComp:   return("Diff");
   }

   return("");
}
static void setupPecfx2Mode(SPC_Measure::EVs_TestMarker testMarker, EV_Pgid inPins)
{
   switch (testMarker)
   {
      case SPC_Measure::EVs_TG1_H:
      case SPC_Measure::EVs_TG1_ON_H:
      case SPC_Measure::EVs_TG1_OFF_H:
      case SPC_Measure::EVs_TG2_H:
      case SPC_Measure::EVs_TG2_ON_H:
      case SPC_Measure::EVs_TG2_OFF_H:
      case SPC_Measure::EVs_TG3_H:
      case SPC_Measure::EVs_TG3_ON_H:
      case SPC_Measure::EVs_TG3_OFF_H:
      case SPC_Measure::EVs_TG1_L:
      case SPC_Measure::EVs_TG1_ON_L:
      case SPC_Measure::EVs_TG1_OFF_L:
      case SPC_Measure::EVs_TG2_L:
      case SPC_Measure::EVs_TG2_ON_L:
      case SPC_Measure::EVs_TG2_OFF_L:
      case SPC_Measure::EVs_TG3_L:
      case SPC_Measure::EVs_TG3_ON_L:
      case SPC_Measure::EVs_TG3_OFF_L:
         write_int(SETUP, inPins, 0x14000000, __FILE__, __LINE__);  //Set D3R1_A
         currPecFx2Mode = spc_D3R1_A;
         break;
      case SPC_Measure::EVs_TG1_ES_H:
      case SPC_Measure::EVs_TG1_ES_L:
      case SPC_Measure::EVs_TG1_OW_H:
      case SPC_Measure::EVs_TG1_OW_L:
      case SPC_Measure::EVs_TG2_ES_L:
      case SPC_Measure::EVs_TG2_ES_H:
      case SPC_Measure::EVs_TG2_CW_H:
      case SPC_Measure::EVs_TG2_CW_L:
         write_int(SETUP, inPins, 0x10000000, __FILE__, __LINE__);  //Set D2R2
         currPecFx2Mode = spc_D2R2;
         break;
      case SPC_Measure::EVs_TG4_H:
      case SPC_Measure::EVs_TG4_ON_H:
      case SPC_Measure::EVs_TG4_OFF_H:
      case SPC_Measure::EVs_TG4_L:
      case SPC_Measure::EVs_TG4_ON_L:
      case SPC_Measure::EVs_TG4_OFF_L:
         write_int(SETUP, inPins, 0x1C000000, __FILE__, __LINE__);  //Set D3R1_B
         currPecFx2Mode = spc_D3R1_B;
         break;
   }
}


static boolean d3r1Switch()
{
   if ((prevPecFx2Mode != spc_D2R2) && (currPecFx2Mode != spc_D2R2))
   {
      if (prevPecFx2Mode != currPecFx2Mode)
         return(TRUE);
   }
   return(FALSE);
}


static boolean INVERT_COMP_FOR_DRIVE_LOW = FALSE;  //TRUE;
static boolean DEBUG_LOAD_MKRS = FALSE;  //TRUE;
static boolean DEBUG_INFO = FALSE;  //TRUE;

static void LoadMkrs(DiagPinInfo &inPins,
                     SPC_Measure::EVs_TestMarker testMarker,
                     SPC_Measure::EVs_LoadMode loadMode,
                     SPC_Measure::EVs_PinMode pinMode,
                     int initAll = FALSE)
{
   EV_Pgid allPins = inPins.GetValidPins();
   XS_VerifyPinGroup(allPins);
   EV_Pgid tPins = inPins.GetValidPinsPEC16();
   XS_VerifyPinGroup(tPins);
   EV_Pgid pecfx2Pins = inPins.GetValidPinsFX2();
   XS_VerifyPinGroup(pecfx2Pins);
   //Each of these arrays currently has three elements.  Their contents are
   //loaded into timesets 3, 4, and 5 in that order.
   //
   //For most tests:
   //TS 3 is the search timeset
   //TS 4 is the drive timeset
   //TS 5 is the drive complement timeset.
   //
   //The exceptions to the above usage are the compare window close events
   //where TS 3 is used as both the search and drive complement timeset
   //and TS 5 is NO-OP.
   //
   reg_names  regT1[2][MAX_TS_CNT] = {{FATG1_DNOA, FATG1_DNOA, FATG1_DNOA}, {FATG1_DNOA, FATG1_DNOA, FATG1_DNOA}};
   reg_names  regT2[2][MAX_TS_CNT] = {{FATG2_DNOA, FATG2_DNOA, FATG2_DNOA}, {FATG2_DNOA, FATG2_DNOA, FATG2_DNOA}};
   reg_names  regT3[2][MAX_TS_CNT] = {{FATG3_DNOA, FATG3_DNOA, FATG3_DNOA}, {FATG3_DNOA, FATG3_DNOA, FATG3_DNOA}};
   reg_names  regT4[2][MAX_TS_CNT] = {{FATG4_DNOA, FATG4_DNOA, FATG4_DNOA}, {FATG4_DNOA, FATG4_DNOA, FATG4_DNOA}};
   reg_names regCT1[2][MAX_TS_CNT] = {{FATG1_RNOA, FATG1_RNOA, FATG1_RNOA}, {FATG1_RNOA, FATG1_RNOA, FATG1_RNOA}};
   reg_names regCT2[2][MAX_TS_CNT] = {{FATG2_RNOA, FATG2_RNOA, FATG2_RNOA}, {FATG2_RNOA, FATG2_RNOA, FATG2_RNOA}};
   reg_names regCT3[2][MAX_TS_CNT] = {{FATG3_RNOA, FATG3_RNOA, FATG3_RNOA}, {FATG3_RNOA, FATG3_RNOA, FATG3_RNOA}};
   reg_names regCT4[2][MAX_TS_CNT] = {{FATG4_RNOA, FATG4_RNOA, FATG4_RNOA}, {FATG4_RNOA, FATG4_RNOA, FATG4_RNOA}};
   double mkrValT1 = 0.0;
   double mkrValT2 = 0.0;
   double mkrValT3 = 0.0;
   double mkrValT4 = 0.0;
   double mkrValCT1 = 0.0;
   double mkrValCT2 = 0.0;
   double mkrValCT3 = 0.0;
   double mkrValCT4 = 0.0;
   int32 tsPtrWrite, fx2ModeSave = 0; 
   int mkrCnt, eventNum;
   boolean fx16Found = (tPins.NumPins() > 0) ? TRUE : FALSE;
   boolean pecfx2Found = (pecfx2Pins.NumPins() > 0) ? TRUE : FALSE;

   if (initAll)
   {
      if (fx16Found)
      {
         write_int(FATSPTR, tPins, 0x80, __FILE__, __LINE__);  //Set Drive TS
         write_float(FATG1_ON_L, tPins, 0.0, __FILE__, __LINE__);
         write_float(FATG2_DNOA, tPins, 0.0, __FILE__, __LINE__);
         write_float(FATG3_DNOA, tPins, 0.0, __FILE__, __LINE__);
         write_float(FATG4_DNOA, tPins, 0.0, __FILE__, __LINE__);
         write_float(FATG1_RNOA, tPins, 0.0, __FILE__, __LINE__);
         write_float(FATG2_RNOA, tPins, 0.0, __FILE__, __LINE__);
         write_float(FATG3_RNOA, tPins, 0.0, __FILE__, __LINE__);
         write_float(FATG4_RNOA, tPins, 0.0, __FILE__, __LINE__);
         write_int(FATSPTR, tPins, 0x81, __FILE__, __LINE__);  //Set Drive TS
         write_float(FATG1_ON_H, tPins, 0.0, __FILE__, __LINE__);
         write_float(FATG2_DNOA, tPins, 0.0, __FILE__, __LINE__);
         write_float(FATG3_DNOA, tPins, 0.0, __FILE__, __LINE__);
         write_float(FATG4_DNOA, tPins, 0.0, __FILE__, __LINE__);
         write_float(FATG1_RNOA, tPins, 0.0, __FILE__, __LINE__);
         write_float(FATG2_RNOA, tPins, 0.0, __FILE__, __LINE__);
         write_float(FATG3_RNOA, tPins, 0.0, __FILE__, __LINE__);
         write_float(FATG4_RNOA, tPins, 0.0, __FILE__, __LINE__);
      }

      if (pecfx2Found)
      {
//         printf("Initialzing PECFX2 pins\n");
         write_int(SETUP, pecfx2Pins, 0x14000000, __FILE__, __LINE__);  //Set D3R1_A
         write_int(FATSPTR, pecfx2Pins, 0x80, __FILE__, __LINE__);  //Set Drive TS
         write_float(FATG1_ON_L, pecfx2Pins, 0.0, __FILE__, __LINE__);
         write_float(FATG2_DNOA, pecfx2Pins, 0.0, __FILE__, __LINE__);
         write_float(FATG3_DNOA, pecfx2Pins, 0.0, __FILE__, __LINE__);
         write_float(FATG2_RNOA, pecfx2Pins, 0.0, __FILE__, __LINE__);
         write_int(FATSPTR, pecfx2Pins, 0x81, __FILE__, __LINE__);  //Set Drive TS
         write_float(FATG1_ON_H, pecfx2Pins, 0.0, __FILE__, __LINE__);
         write_float(FATG2_DNOA, pecfx2Pins, 0.0, __FILE__, __LINE__);
         write_float(FATG3_DNOA, pecfx2Pins, 0.0, __FILE__, __LINE__);
         write_float(FATG2_RNOA, pecfx2Pins, 0.0, __FILE__, __LINE__);
      }

      //Clear out timesets 2 - 5
      for (eventNum = 2; eventNum < 6; eventNum++)
      {
         tsPtrWrite = 0x80 + eventNum;
         write_int(FATSPTR, tPins, tsPtrWrite, __FILE__, __LINE__);  //Set Drive TS

         if (fx16Found)
         {
            write_float(FATG1_DNOA, tPins, 0.0, __FILE__, __LINE__);
            write_float(FATG2_DNOA, tPins, 0.0, __FILE__, __LINE__);
            write_float(FATG3_DNOA, tPins, 0.0, __FILE__, __LINE__);
            write_float(FATG4_DNOA, tPins, 0.0, __FILE__, __LINE__);
            write_float(FATG1_RNOA, tPins, 0.0, __FILE__, __LINE__);
            write_float(FATG2_RNOA, tPins, 0.0, __FILE__, __LINE__);
            write_float(FATG3_RNOA, tPins, 0.0, __FILE__, __LINE__);
            write_float(FATG4_RNOA, tPins, 0.0, __FILE__, __LINE__);
         }

         if (pecfx2Found)
         {
            write_int(FATSPTR, pecfx2Pins, tsPtrWrite, __FILE__, __LINE__);  //Set Drive TS
            write_int(SETUP, pecfx2Pins, 0x14000000, __FILE__, __LINE__);  //Set D3R1_A
            write_float(FATG1_DNOA, pecfx2Pins, 0.0, __FILE__, __LINE__);
            write_float(FATG2_DNOA, pecfx2Pins, 0.0, __FILE__, __LINE__);
            write_float(FATG3_DNOA, pecfx2Pins, 0.0, __FILE__, __LINE__);
            write_float(FATG1_RNOA, pecfx2Pins, 0.0, __FILE__, __LINE__);
            write_int(SETUP, pecfx2Pins, 0x1C000000, __FILE__, __LINE__);  //Set D3R1_B
            write_float(FATG4_DNOA, pecfx2Pins, 0.0, __FILE__, __LINE__);
            write_float(FATG2_RNOA, pecfx2Pins, 0.0, __FILE__, __LINE__);
            write_int(SETUP, pecfx2Pins, 0x14000000, __FILE__, __LINE__);  //Set D3R1
         }
      }
      return;
   }
   else
   {
      if (pecfx2Found)
         setupPecfx2Mode(testMarker, pecfx2Pins);

      //NOTE - this setup works just fine for PECFX and PECHS but has issues for PECFX2
      switch (testMarker)
      {
         case SPC_Measure::EVs_TG1_H:
         case SPC_Measure::EVs_TG2_H:
         case SPC_Measure::EVs_TG3_H:
         case SPC_Measure::EVs_TG1_ON_H:
         case SPC_Measure::EVs_TG1_OFF_H:
         case SPC_Measure::EVs_TG2_ON_H:
         case SPC_Measure::EVs_TG2_OFF_H:
         case SPC_Measure::EVs_TG3_ON_H:
         case SPC_Measure::EVs_TG3_OFF_H:
            regCT2[0][0] = FATG2_ES2H;  //Search TS
            regCT2[1][0] = FATG2_ES2H;  //Search TS
            break;
         case SPC_Measure::EVs_TG4_H:
         case SPC_Measure::EVs_TG4_ON_H:
         case SPC_Measure::EVs_TG4_OFF_H:
            regCT1[0][0] = FATG1_ES1H;  //Search TS
            regCT1[1][0] = FATG1_ES1H;  //Search TS
            break;
         case SPC_Measure::EVs_TG1_L:
         case SPC_Measure::EVs_TG2_L:
         case SPC_Measure::EVs_TG3_L:
         case SPC_Measure::EVs_TG1_ON_L:
         case SPC_Measure::EVs_TG1_OFF_L:
         case SPC_Measure::EVs_TG2_ON_L:
         case SPC_Measure::EVs_TG2_OFF_L:
         case SPC_Measure::EVs_TG3_ON_L:
         case SPC_Measure::EVs_TG3_OFF_L:
            regCT2[0][0] = FATG2_ES2L;  //Search TS
            regCT2[1][0] = FATG2_ES2L;  //Search TS
            mkrValCT2 = edgeTime;
            break;
         case SPC_Measure::EVs_TG4_L:
         case SPC_Measure::EVs_TG4_ON_L:
         case SPC_Measure::EVs_TG4_OFF_L:
            regCT1[0][0] = FATG1_ES1L;  //Search TS
            regCT1[1][0] = FATG1_ES1L;  //Search TS
            break;
         case SPC_Measure::EVs_TG1_ES_H:
         case SPC_Measure::EVs_TG2_ES_H:
         case SPC_Measure::EVs_TG3_ES_H:
         case SPC_Measure::EVs_TG4_ES_H:
         case SPC_Measure::EVs_TG1_OW_H:
         case SPC_Measure::EVs_TG3_OW_H:
            regT1[0][0] = FATG1_H;  //Search TS
            regT2[0][2] = FATG2_L;
            regT1[1][0] = FATG1_H;  //Search TS
            regT2[1][2] = FATG2_L;
            mkrValT1 = edgeTime;
            mkrValT2 = edgeTime;
            break;
         case SPC_Measure::EVs_TG1_ES_L:
         case SPC_Measure::EVs_TG2_ES_L:
         case SPC_Measure::EVs_TG3_ES_L:
         case SPC_Measure::EVs_TG4_ES_L:
         case SPC_Measure::EVs_TG1_OW_L:
         case SPC_Measure::EVs_TG3_OW_L:
            regT1[0][0] = FATG1_L;  //Search TS
            regT2[0][2] = FATG2_H;
            regT1[1][0] = FATG1_L;  //Search TS
            regT2[1][2] = FATG2_H;
            mkrValT1 = edgeTime;
            mkrValT2 = edgeTime;
            break;
         case SPC_Measure::EVs_TG2_CW_H:
         case SPC_Measure::EVs_TG4_CW_H:
            regT1[0][1] = FATG1_H;
            regT2[0][0] = FATG2_L;  //Search TS
            regT1[1][1] = FATG1_H;
            regT2[1][0] = FATG2_L;  //Search TS
            mkrValT1 = edgeTime;
            mkrValT2 = edgeTime;
            break;
         case SPC_Measure::EVs_TG2_CW_L:
         case SPC_Measure::EVs_TG4_CW_L:
            regT1[0][1] = FATG1_L;
            regT2[0][0] = FATG2_H;  //Search TS
            regT1[1][1] = FATG1_L;
            regT2[1][0] = FATG2_H;  //Search TS
            mkrValT1 = edgeTime;
            mkrValT2 = edgeTime;
            break;
      }  //Initial setup switch

      switch (testMarker)
      {
//Measure DRIVE timing
//- -------------------\   /----------------\   /-------------------
//                      \ /                  \ /
//-                      +                    +
//                      / \                  / \                   -
//- -------------------/   \----------------/   \-------------------
//
//                       T1                   T2 
//                       T2                   T3 
//                       T3                   T1 
//                       T4                   T1 
//                  ^^^^^^
//                      CTx
//            TS3                  TS4                  TS5
//   Comp Search Mkr.       Measured Drive Mkr   Complement Drive Mkr
//  +--------------------+--------------------+--------------------+
//For drive NORM the even pin compare does the searching for even pin drive
//For drive MUX the even pin compare does the searching for odd pin drive
//For drive DIFF the even pin compare does the searching for even pin drive
//and the odd pin does the searching on the odd pin drive
         case SPC_Measure::EVs_TG1_H:
            regT1[0][1] = FATG1_H;
            regT2[0][2] = FATG2_L;
            regT1[1][1] = FATG1_H;
            regT2[1][2] = FATG2_L;
            mkrValT1 = edgeTime;
            mkrValT2 = edgeTime;
            break;
         case SPC_Measure::EVs_TG1_L:
            regT1[0][1] = FATG1_L;
            regT2[0][2] = FATG2_H;
            regT1[1][1] = FATG1_L;
            regT2[1][2] = FATG2_H;
            mkrValT1 = edgeTime;
            mkrValT2 = edgeTime;
            break;
         case SPC_Measure::EVs_TG2_H:
            regT2[0][1] = FATG2_H;
            regT3[0][2] = FATG3_L;
            regT2[1][1] = FATG2_H;
            regT3[1][2] = FATG3_L;
            mkrValT2 = edgeTime;
            mkrValT3 = edgeTime;
            break;
         case SPC_Measure::EVs_TG2_L:
            regT2[0][1] = FATG2_L;
            regT3[0][2] = FATG3_H;
            regT2[1][1] = FATG2_L;
            regT3[1][2] = FATG3_H;
            mkrValT2 = edgeTime;
            mkrValT3 = edgeTime;
            break;
         case SPC_Measure::EVs_TG3_H:
            regT3[0][1] = FATG3_H;
            regT1[0][2] = FATG1_L;
            regT3[1][1] = FATG3_H;
            regT1[1][2] = FATG1_L;
            mkrValT3 = edgeTime;
            mkrValT1 = edgeTime;
            break;
         case SPC_Measure::EVs_TG3_L:
            regT3[0][1] = FATG3_L;
            regT1[0][2] = FATG1_H;
            regT3[1][1] = FATG3_L;
            regT1[1][2] = FATG1_H;
            mkrValT3 = edgeTime;
            mkrValT1 = edgeTime;
            break;
         case SPC_Measure::EVs_TG4_H:
            regT4[0][1] = FATG4_H;
            regT1[0][2] = FATG1_L;
            regT4[1][1] = FATG4_H;
            regT1[1][2] = FATG1_L;
            mkrValT4 = edgeTime;
            mkrValT1 = edgeTime;
            break;
         case SPC_Measure::EVs_TG4_L:
            regT4[0][1] = FATG4_L;
            regT1[0][2] = FATG1_H;
            regT4[1][1] = FATG4_L;
            regT1[1][2] = FATG1_H;
            mkrValT4 = edgeTime;
            mkrValT1 = edgeTime;
            break;
//      }

//Measure ON timing
//-                        /----------------\                      -
//                        /                  \                     -
//- ---------------------+                    +---------------------
//                        \                  /
//-                        \----------------/
//
//                       T1                   T2 
//                       T2                   T3 
//                       T3                   T1 
//                       T4                   T1 
//                  ^^^^^^
//                      CTx
//            TS3                  TS4                  TS5
//   Comp Search Mkr.       Measured Drive Mkr   Complement Drive Mkr
//  +--------------------+--------------------+--------------------+
//For drive non-MUX the even pin compare does the searching for even pin drive
//For drive MUX the even pin compare does the searching for odd pin drive
         case SPC_Measure::EVs_TG1_ON_H:
         case SPC_Measure::EVs_TG1_ON_L:
            regT1[0][1] = FATG1_ON;
            regT2[0][2] = FATG2_OFF;
            regT1[1][1] = FATG1_ON;
            regT2[1][2] = FATG2_OFF;
            mkrValT1 = edgeTime;
            mkrValT2 = edgeTime;
            break;
         case SPC_Measure::EVs_TG2_ON_H:
         case SPC_Measure::EVs_TG2_ON_L:
            regT2[0][1] = FATG2_ON;
            regT3[0][2] = FATG3_OFF;
            regT2[1][1] = FATG2_ON;
            regT3[1][2] = FATG3_OFF;
            mkrValT2 = edgeTime;
            mkrValT3 = edgeTime;
            break;
         case SPC_Measure::EVs_TG3_ON_H:
         case SPC_Measure::EVs_TG3_ON_L:
            regT3[0][1] = FATG3_ON;
            regT1[0][2] = FATG1_OFF;
            regT3[1][1] = FATG3_ON;
            regT1[1][2] = FATG1_OFF;
            mkrValT3 = edgeTime;
            mkrValT1 = edgeTime;
            break;
         case SPC_Measure::EVs_TG4_ON_H:
         case SPC_Measure::EVs_TG4_ON_L:
            regT4[0][1] = FATG4_ON;
            regT1[0][2] = FATG1_OFF;
            regT4[1][1] = FATG4_ON;
            regT1[1][2] = FATG1_OFF;
            mkrValT4 = edgeTime;
            mkrValT1 = edgeTime;
            break;

//Measure OFF timing
//- ---------------------\                    /---------------------
//                        \                  /
//-                        +----------------+
//                        /                  \                     -
//- ---------------------/                    \---------------------
//
//                       T1                   T2 
//                       T2                   T3 
//                       T3                   T2 
//                       T4                   T1 
//                  ^^^^^^
//                      CTx
//            TS3                  TS4                  TS5
//   Comp Search Mkr.       Measured Drive Mkr   Complement Drive Mkr
//  +--------------------+--------------------+--------------------+
//For drive non-MUX the even pin compare does the searching for even pin drive
//For drive MUX the even pin compare does the searching for odd pin drive
         case SPC_Measure::EVs_TG1_OFF_H:
         case SPC_Measure::EVs_TG1_OFF_L:
            regT1[0][1] = FATG1_OFF;
            regT2[0][2] = FATG2_ON;
            regT1[1][1] = FATG1_OFF;
            regT2[1][2] = FATG2_ON;
            mkrValT1 = edgeTime;
            mkrValT2 = edgeTime;
            break;
         case SPC_Measure::EVs_TG2_OFF_H:
         case SPC_Measure::EVs_TG2_OFF_L:
            regT2[0][1] = FATG2_OFF;
            regT3[0][2] = FATG3_ON;
            regT2[1][1] = FATG2_OFF;
            regT3[1][2] = FATG3_ON;
            mkrValT1 = edgeTime;
            mkrValT2 = edgeTime;
            break;
         case SPC_Measure::EVs_TG3_OFF_H:
         case SPC_Measure::EVs_TG3_OFF_L:
            regT3[0][1] = FATG3_OFF;
            regT1[0][2] = FATG1_ON;
            regT3[1][1] = FATG3_OFF;
            regT1[1][2] = FATG1_ON;
            mkrValT3 = edgeTime;
            mkrValT1 = edgeTime;
            break;
         case SPC_Measure::EVs_TG4_OFF_H:
         case SPC_Measure::EVs_TG4_OFF_L:
            regT4[0][1] = FATG4_OFF;
            regT1[0][2] = FATG1_ON;
            regT4[1][1] = FATG4_OFF;
            regT1[1][2] = FATG1_ON;
            mkrValT4 = edgeTime;
            mkrValT1 = edgeTime;
            break;

//      switch (testMarker)  //compEvents[eventNum][mkrCnt])
//      {
//===============================================================
//Measure COMPARE timing

//All compare edge strobes will follow this format 
//- ----------------\\\\   /------------------------------------\   /-------------------
//                   \\\\ /                                      \ /
//-                   ++++                                        +
//                   //// \                                      / \                   -
//- ----------------////   \------------------------------------/   \-------------------
//
//                   T1                                          T2 
//                       ^
//                      CTx
//            TS3                  TS4                TS2                  TS5
//     Drive Search Mkr.   Measured Comp Mkr          NOPs          Complement Drive Mkr
//  +--------------------+--------------------+--------------------+--------------------+
//For compare non-MUX the even pin drive does the searching for even pin compare
//For compare MUX the even pin drive does the searching for odd pin compare
//For compare DIFF the even pin drive does the searching on the even pin compare
            case SPC_Measure::EVs_TG1_ES_H:
               regCT1[0][1] = FATG1_ES1H;
               regCT1[1][1] = FATG1_ES1H;
               mkrValCT1 = edgeTime;
               break;
            case SPC_Measure::EVs_TG1_ES_L:
               regCT1[0][1] = FATG1_ES1L;
               regCT1[1][1] = FATG1_ES1L;
               mkrValCT1 = edgeTime;
               break;
            case SPC_Measure::EVs_TG2_ES_H:
               regCT2[0][1] = FATG2_ES2H;
               regCT2[1][1] = FATG2_ES2H;
               mkrValCT2 = edgeTime;
               break;
            case SPC_Measure::EVs_TG2_ES_L: 
               regCT2[0][1] = FATG2_ES2L;
               regCT2[1][1] = FATG2_ES2L;
               mkrValCT2 = edgeTime;
               break;
            case SPC_Measure::EVs_TG3_ES_H:
               regCT3[0][1] = FATG3_ES1H;
               regCT3[1][1] = FATG3_ES1H;
               mkrValCT3 = edgeTime;
               break;
            case SPC_Measure::EVs_TG3_ES_L:
               regCT3[0][1] = FATG3_ES1L;
               regCT3[1][1] = FATG3_ES1L;
               mkrValCT3 = edgeTime;
               break;
            case SPC_Measure::EVs_TG4_ES_H:
               regCT4[0][1] = FATG4_ES2H;
               regCT4[1][1] = FATG4_ES2H;
               mkrValCT4 = edgeTime;
               break;
            case SPC_Measure::EVs_TG4_ES_L:
               regCT4[0][1] = FATG4_ES2L;
               regCT4[1][1] = FATG4_ES2L;
               mkrValCT4 = edgeTime;
               break;

//All compare OPEN window strobes will follow this format 
//- ----------------\\\\   /-------------------------------------\   /-------------------
//                   \\\\ /                                       \ /
//-                   ++++                                         +
//                   //// \                                       / \                   -
//- ----------------////   \-------------------------------------/   \-------------------
//
//                   T1                                            T2 
//                       ^          |
//                       CT1/3 OW  CT4CW
//            TS3                  TS4                 TS2                  TS5
//     Drive Search Mkr.   Measured Comp Mkr           NOPs         Complement Drive Mkr
//  +--------------------+--------------------+--------------------+--------------------+
//For compare non-MUX the even pin drive does the searching for even pin compare
//For compare MUX the even pin drive does the searching for odd pin compare
//For compare DIFF the even pin drive does the searching on the even pin compare
            case SPC_Measure::EVs_TG1_OW_H:
            {
               regCT1[0][1] = FATG1_OW_H;
               regCT2[0][1] = FATG2_CW_H;
               regCT1[1][1] = FATG1_OW_H;
               regCT2[1][1] = FATG2_CW_H;
               mkrValCT1 = edgeTime;
               mkrValCT2 = edgeTime + (periodVal / 2);
            }
            break;
            case SPC_Measure::EVs_TG1_OW_L:
            {
               regCT1[0][1] = FATG1_OW_L;
               regCT2[0][1] = FATG2_CW_L;
               regCT1[1][1] = FATG1_OW_L;
               regCT2[1][1] = FATG2_CW_L;
               mkrValCT1 = edgeTime;
               mkrValCT2 = edgeTime + (periodVal / 2);
            }
            break;
            case SPC_Measure::EVs_TG3_OW_H:
            {
               regCT3[0][1] = FATG3_OW_H;
               regCT4[0][1] = FATG4_CW_H;
               regCT3[1][1] = FATG3_OW_H;
               regCT4[1][1] = FATG4_CW_H;
               mkrValCT3 = edgeTime;
               mkrValCT4 = edgeTime + (periodVal / 2);
            }
            break;
            case SPC_Measure::EVs_TG3_OW_L:
            {
               regCT3[0][1] = FATG3_OW_L;
               regCT4[0][1] = FATG4_CW_L;
               regCT3[1][1] = FATG3_OW_L;
               regCT4[1][1] = FATG4_CW_L;
               mkrValCT3 = edgeTime;
               mkrValCT4 = edgeTime + (periodVal / 2);
            }
            break;
//All compare CLOSE window strobes will follow this format 
//NOTE: To keep things constant we need to swap CVH and CVL
//so they will be at the 25% point of the respective edges.
//- -------------------\   /---------------------------------\\\\   /--------------------
//                      \ /                                   \\\\ /
//-                      +                                     ++++
//                      / \                                   //// \                    -
//- -------------------/   \---------------------------------////   \--------------------
//
//                      T1                                      T2 
//                                                                ^
//                                                 CT1/3 OW    CT2/4CW
//
//            TS4                  TS2                  TS3                  TS5
//     Drive Mkr.                NO-OP         Measured Comp Mkr             NO-OP
//                                           Complement Drive Search Mkr
//  +--------------------+--------------------+--------------------+--------------------+
//For compare non-MUX the even pin drive does the searching for even pin compare
//For compare MUX the even pin drive does the searching for odd pin compare
            case SPC_Measure::EVs_TG2_CW_H:
            {
               regCT1[0][0] = FATG1_OW_H;
               regCT2[0][0] = FATG2_CW_H;
               regCT1[1][0] = FATG1_OW_H;
               regCT2[1][0] = FATG2_CW_H;
               mkrValCT2 = periodVal + edgeTime;
               mkrValCT1 = mkrValCT2 - (periodVal / 2);
            }
            break;
            case SPC_Measure::EVs_TG2_CW_L:
            {
               regCT1[0][0] = FATG1_OW_L;
               regCT2[0][0] = FATG2_CW_L;
               regCT1[1][0] = FATG1_OW_L;
               regCT2[1][0] = FATG2_CW_L;
               mkrValCT2 = periodVal + edgeTime;
               mkrValCT1 = mkrValCT2 - (periodVal / 2);
            }
            break;
            case SPC_Measure::EVs_TG4_CW_H:
            {
               regCT3[0][0] = FATG3_OW_H;
               regCT4[0][0] = FATG4_CW_L;
               regCT3[1][0] = FATG3_OW_H;
               regCT4[1][0] = FATG4_CW_L;
               mkrValCT4 = periodVal + edgeTime;
               mkrValCT3 = mkrValCT4 - (periodVal / 2);
            }
            break;
            case SPC_Measure::EVs_TG4_CW_L:
            {
               regCT3[0][0] = FATG3_OW_L;
               regCT4[0][0] = FATG4_CW_L;
               regCT3[1][0] = FATG3_OW_L;
               regCT4[1][0] = FATG4_CW_L;
               mkrValCT4 = periodVal + edgeTime;
               mkrValCT3 = mkrValCT4 - (periodVal / 2);
            }
            break;
      }
   }  //!initAll)

   boolean USE_HACK = FALSE;
   int tsOff = 3;
   //Write markers
   for (eventNum = 0; eventNum < MAX_TS_CNT; eventNum++)
   {
      tsPtrWrite = 0x83 + eventNum;
      write_int(FATSPTR, allPins, tsPtrWrite, __FILE__, __LINE__);  //Set Drive TS

      //If there are any cards in 16 channel mode (PECFX, PECHS, PECHV)
      //load timing on these cards
      if (fx16Found)
      {
//======================
//Update T1 Marker
         if (holdRegVals.prevRegT1[0][eventNum] != regT1[0][eventNum])
         {
            write_float(regT1[0][eventNum], tPins, mkrValT1, __FILE__, __LINE__);
            holdRegVals.prevRegT1[0][eventNum] = regT1[0][eventNum];
            if (DEBUG_LOAD_MKRS)
               printf("Writing TS %d T1 to %fnS\n", eventNum + tsOff, mkrValT1 * 1e9);
         }
//======================
//Update T2 Marker
         if (holdRegVals.prevRegT2[0][eventNum] != regT2[0][eventNum])
         {
            write_float(regT2[0][eventNum], tPins, mkrValT2, __FILE__, __LINE__);
            holdRegVals.prevRegT2[0][eventNum] = regT2[0][eventNum];
            if (DEBUG_LOAD_MKRS)
               printf("Writing TS %d T2 to %fnS\n", eventNum + tsOff, mkrValT2 * 1e9);
         }
//======================
//Update T3 Marker
         if (holdRegVals.prevRegT3[0][eventNum] != regT3[0][eventNum])
         {
            write_float(regT3[0][eventNum], tPins, mkrValT3, __FILE__, __LINE__);
            holdRegVals.prevRegT3[0][eventNum] = regT3[0][eventNum];
            if (DEBUG_LOAD_MKRS)
               printf("Writing TS %d T3 to %fnS\n", eventNum + tsOff, mkrValT3 * 1e9);
         }
//======================
//Update T4 Marker
         if (holdRegVals.prevRegT4[0][eventNum] != regT4[0][eventNum])
         {
            write_float(regT4[0][eventNum], tPins, mkrValT4, __FILE__, __LINE__);
            holdRegVals.prevRegT4[0][eventNum] = regT4[0][eventNum];
            if (DEBUG_LOAD_MKRS)
               printf("Writing TS %d T4 to %fnS\n", eventNum + tsOff, mkrValT4 * 1e9);
         }
//======================
//Update CT1 Marker
         if (holdRegVals.prevRegCT1[0][eventNum] != regCT1[0][eventNum])
         {
            if ((pinMode == SPC_Measure::EVs_DiffDrive) ||
                (pinMode == SPC_Measure::EVs_DiffComp) ||
                (pinMode == SPC_Measure::EVs_DiffBoth))
            {
               //Write only even pins compare
               int32 pinIndex;
               int32 pinTC;
               EV_Pgid allPins = inPins.GetValidPins();
               EV_Pgid tempPin;
               for (pinIndex = 0; pinIndex < allPins.NumPins(); pinIndex++)
               {
                  tempPin = allPins.GetPgid(pinIndex);
                  pinTC = tempPin.GetTCNum();

                  if ((ev_ts->UserConfig.FX_BoardChan_Map[pinTC] != EVb_PECHS) &&
                      (ev_ts->UserConfig.FX_BoardChan_Map[pinTC] != EVb_PECFX2))
                     continue;

                  if ((pinTC % 2) != 0)
                     continue;

                  write_float(regCT1[0][eventNum], tempPin, mkrValCT1, __FILE__, __LINE__);
               }
            }  //If DIFF
            else
               write_float(regCT1[0][eventNum], tPins, mkrValCT1, __FILE__, __LINE__);
            holdRegVals.prevRegCT1[0][eventNum] = regCT1[0][eventNum];
            if (DEBUG_LOAD_MKRS)
               printf("Writing TS %d CT1 to %fnS\n", eventNum + tsOff, mkrValCT1 * 1e9);
         }
//======================
//Update CT2 Marker
         if (holdRegVals.prevRegCT2[0][eventNum] != regCT2[0][eventNum])
         {
            if ((pinMode == SPC_Measure::EVs_DiffDrive) ||
                (pinMode == SPC_Measure::EVs_DiffComp) ||
                (pinMode == SPC_Measure::EVs_DiffBoth))
            {
               //Write only even pins compare
               int32 pinIndex;
               int32 pinTC;
               EV_Pgid allPins = inPins.GetValidPins();
               EV_Pgid tempPin;
               for (pinIndex = 0; pinIndex < allPins.NumPins(); pinIndex++)
               {
                  tempPin = allPins.GetPgid(pinIndex);
                  pinTC = tempPin.GetTCNum();

                  if ((ev_ts->UserConfig.FX_BoardChan_Map[pinTC] != EVb_PECHS) &&
                      (ev_ts->UserConfig.FX_BoardChan_Map[pinTC] != EVb_PECFX2))
                     continue;

                  if ((pinTC % 2) != 0)
                     continue;

                  write_float(regCT2[0][eventNum], tempPin, mkrValCT2, __FILE__, __LINE__);
               }
            }  //If DIFF
            else
               write_float(regCT2[0][eventNum], tPins, mkrValCT2, __FILE__, __LINE__);
            holdRegVals.prevRegCT2[0][eventNum] = regCT2[0][eventNum];
            if (DEBUG_LOAD_MKRS)
               printf("Writing TS %d CT2 to %fnS\n", eventNum + tsOff, mkrValCT2 * 1e9);
         }
//======================
//Update CT3 Marker (FX16 ONLY)
         if (holdRegVals.prevRegCT3[0][eventNum] != regCT3[0][eventNum])
         {
            if ((pinMode == SPC_Measure::EVs_DiffComp) ||
                (pinMode == SPC_Measure::EVs_DiffBoth))
            {
               //Write only even pins compare
               int32 pinIndex;
               int32 pinTC;
               EV_Pgid allPins = inPins.GetValidPins();
               EV_Pgid tempPin;
               for (pinIndex = 0; pinIndex < allPins.NumPins(); pinIndex++)
               {
                  tempPin = allPins.GetPgid(pinIndex);
                  pinTC = tempPin.GetTCNum();

                  if (ev_ts->UserConfig.FX_BoardChan_Map[pinTC] != EVb_PECHS)
                     continue;

                  if ((pinTC % 2) != 0)
                     continue;

                  write_float(regCT3[0][eventNum], tempPin, mkrValCT3, __FILE__, __LINE__);
               }
            }  //If DIFF Comp
            else
               write_float(regCT3[0][eventNum], tPins, mkrValCT3, __FILE__, __LINE__);
            holdRegVals.prevRegCT3[0][eventNum] = regCT3[0][eventNum];
            if (DEBUG_LOAD_MKRS)
               printf("Writing TS %d CT3 to %fnS\n", eventNum + tsOff, mkrValCT3 * 1e9);
         }

//======================
//Update CT4 Marker (FX16 ONLY)
         if (holdRegVals.prevRegCT4[0][eventNum] != regCT4[0][eventNum])
         {
            if ((pinMode == SPC_Measure::EVs_DiffComp) ||
                (pinMode == SPC_Measure::EVs_DiffBoth))
            {
               //Write only even pins compare
               int32 pinIndex;
               int32 pinTC;
               EV_Pgid allPins = inPins.GetValidPins();
               EV_Pgid tempPin;
               for (pinIndex = 0; pinIndex < allPins.NumPins(); pinIndex++)
               {
                  tempPin = allPins.GetPgid(pinIndex);
                  pinTC = tempPin.GetTCNum();

                  if (ev_ts->UserConfig.FX_BoardChan_Map[pinTC] != EVb_PECHS)
                     continue;

                  if ((pinTC % 2) != 0)
                     continue;

                  write_float(regCT4[0][eventNum], tempPin, mkrValCT4, __FILE__, __LINE__);
               }
            }  //If DIFF Comp
            else
               write_float(regCT4[0][eventNum], tPins, mkrValCT4, __FILE__, __LINE__);
            holdRegVals.prevRegCT4[0][eventNum] = regCT4[0][eventNum];
            if (DEBUG_LOAD_MKRS)
               printf("Writing TS %d CT4 to %fnS\n", eventNum + tsOff, mkrValCT4 * 1e9);
         }
      }  //if (fx16Found)

//==================================================================
//==================================================================
//==================================================================

      //If there are any PECFX2 cards load timing on these cards
      if (pecfx2Found)
      {
//======================
//Update T1 Marker
         if ((holdRegVals.prevRegT1[1][eventNum] != regT1[1][eventNum]) &&
          (testMarker < SPC_Measure::EVs_MAX_PECFX2_TEST))
         {
            write_float(regT1[1][eventNum], pecfx2Pins, mkrValT1, __FILE__, __LINE__);
            holdRegVals.prevRegT1[1][eventNum] = regT1[1][eventNum];
            if (DEBUG_LOAD_MKRS)
               printf("Writing PECFX2 TS %d T1 to %fnS\n", eventNum + tsOff, mkrValT1 * 1e9);
         }

//======================
//Update T2 Marker
         if ((holdRegVals.prevRegT2[1][eventNum] != regT2[1][eventNum]) &&
             (testMarker < SPC_Measure::EVs_MAX_PECFX2_TEST))
         {
            write_float(regT2[1][eventNum], pecfx2Pins, mkrValT2, __FILE__, __LINE__);
            holdRegVals.prevRegT2[1][eventNum] = regT2[1][eventNum];
            if (DEBUG_LOAD_MKRS)
               printf("Writing PECFX2 TS %d T2 to %fnS\n", eventNum + tsOff, mkrValT2 * 1e9);
         }

//======================
//Update T3 Marker
//REMEMBER - PECFX2 cards share their T3 marker memory with CT1 and their T4 marker memory
//with CT2.  Also, at this point the SETUP register has already been programmed to the
//correct mode to use either T3/4 and CT1/2

         if (((holdRegVals.prevRegT3[1][eventNum] != regT3[1][eventNum]) || d3r1Switch()) &&
             (testMarker < SPC_Measure::EVs_MAX_PECFX2_TEST))
         {
            write_float(regT3[1][eventNum], pecfx2Pins, mkrValT3, __FILE__, __LINE__);
            holdRegVals.prevRegT3[1][eventNum] = regT3[1][eventNum];
            if (DEBUG_LOAD_MKRS)
               printf("Writing PECFX2 TS %d T3 to %fnS\n", eventNum + tsOff, mkrValT3 * 1e9);
         }

//======================
//Update T4 Marker
         if (((holdRegVals.prevRegT4[1][eventNum] != regT4[1][eventNum]) || d3r1Switch()) &&
             (testMarker < SPC_Measure::EVs_MAX_PECFX2_TEST))
         {
            write_float(regT4[1][eventNum], pecfx2Pins, mkrValT4, __FILE__, __LINE__);
            holdRegVals.prevRegT4[1][eventNum] = regT4[1][eventNum];
            if (DEBUG_LOAD_MKRS)
               printf("Writing PECFX2 TS %d T4 to %fnS\n", eventNum + tsOff, mkrValT4 * 1e9);
         }
//======================
//Update CT1 Marker
         if (((holdRegVals.prevRegCT1[1][eventNum] != regCT1[1][eventNum]) || d3r1Switch()) &&
             (testMarker < SPC_Measure::EVs_MAX_PECFX2_TEST))
//         if ((holdRegVals.prevRegCT1[1][eventNum] != regCT1[1][eventNum]))
         {
            write_float(regCT1[1][eventNum], pecfx2Pins, mkrValCT1, __FILE__, __LINE__);
            holdRegVals.prevRegCT1[1][eventNum] = regCT1[1][eventNum];
            if (DEBUG_LOAD_MKRS)
               printf("Writing PECFX2 TS %d CT1 to %fnS\n", eventNum + tsOff, mkrValCT1 * 1e9);
         }

         //Make T3/CT1 is cleared
         if ((eventNum > 0) && d3r1Switch())
         {
            //if D3R1_A this clears out T3
            //if D3R1_B this clears out CT1
            write_float(FATG1_RNOA,  pecfx2Pins, 0.0, __FILE__, __LINE__);
         }


//======================
//Update CT2 Marker
         if ((holdRegVals.prevRegCT2[1][eventNum] != regCT2[1][eventNum]) &&
             (testMarker < SPC_Measure::EVs_MAX_PECFX2_TEST))
         {
            write_float(regCT2[1][eventNum], pecfx2Pins, mkrValCT2, __FILE__, __LINE__);
            holdRegVals.prevRegCT2[1][eventNum] = regCT2[1][eventNum];
            if (DEBUG_LOAD_MKRS)
               printf("Writing PECFX2 TS %d CT2 to %fnS\n", eventNum + tsOff, mkrValCT2 * 1e9);
         }

         //Make T4/CT2 is cleared
         if ((eventNum > 0) && d3r1Switch())
         {
            //if D3R1_A this clears out CT2
            //if D3R1_B this clears out T4
            write_float(FATG2_RNOA,  pecfx2Pins, 0.0, __FILE__, __LINE__);
         }
      }  // (pecfx2Found) 
   
   }  //Marker loop

   ev_RTLS_pin_mode pin_LoadMode = NO_TERMINATION;

   switch (testMarker)
   {
      case SPC_Measure::EVs_TG1_ON_H:
      case SPC_Measure::EVs_TG1_OFF_H:
      case SPC_Measure::EVs_TG2_ON_H:
      case SPC_Measure::EVs_TG2_OFF_H:
      case SPC_Measure::EVs_TG3_ON_H:
      case SPC_Measure::EVs_TG3_OFF_H:
      case SPC_Measure::EVs_TG4_ON_H:
      case SPC_Measure::EVs_TG4_OFF_H:
      case SPC_Measure::EVs_TG1_ON_L:
      case SPC_Measure::EVs_TG1_OFF_L:
      case SPC_Measure::EVs_TG2_ON_L:
      case SPC_Measure::EVs_TG2_OFF_L:
      case SPC_Measure::EVs_TG3_ON_L:
      case SPC_Measure::EVs_TG3_OFF_L:
      case SPC_Measure::EVs_TG4_ON_L:
      case SPC_Measure::EVs_TG4_OFF_L:
         if (loadMode == SPC_Measure::EVs_Load_VTT)
            pin_LoadMode = LOAD_VTT;
         else
            pin_LoadMode = NO_TERMINATION;
         if (fx16Found)
         {
            pin_mode(tPins, EV_DRIVER_NC, EV_STROBE_NC, pin_LoadMode,  __FILE__, __LINE__, FALSE );

            //Clear out any low-speed settings.
            write_int(FAFMTMD, tPins, 0x20, __FILE__, __LINE__);
         }
         if (pecfx2Found)
         {
            pin_mode(pecfx2Pins, EV_DRIVER_NC, EV_STROBE_NC, pin_LoadMode,  __FILE__, __LINE__, FALSE );

            //Clear out any low-speed settings.
            write_int(FAFMTMD, pecfx2Pins, 0x20, __FILE__, __LINE__);
         }
         break;
      default:
         if (fx16Found)
            pin_mode(tPins, EV_DRIVER_NC, EV_STROBE_NC, NO_TERMINATION,  __FILE__, __LINE__, FALSE );
         if (pecfx2Found)
            pin_mode(pecfx2Pins, EV_DRIVER_NC, EV_STROBE_NC, NO_TERMINATION,  __FILE__, __LINE__, FALSE );
   }

   if (prevPecFx2Mode != currPecFx2Mode)
      prevPecFx2Mode = currPecFx2Mode;

}  //LoadMkrs


//SetPinMode
//There is something screwy with how the system set up MUX mode.  It seems that if 
//MUX mode is set on both even and odd pins then I get no waveform out of the even
//pin.  If I disable strobe MUX on the even pin then things seem to work OK.
static void SetPinMode(DiagPinInfo &inPins,
                       SPC_Measure::EVs_TestMarker testMarker,
                       SPC_Measure::EVs_PinMode pinMode)
{
   EV_Pgid EvenPins = inPins.GetAllEvenPins();
   EV_Pgid OddPins = inPins.GetAllOddPins();

   if (pinMode == SPC_Measure::EVs_MuxMode)
   {
      int32 pinIndex;
      EV_Pgid tempPin;
      for (pinIndex = 0; pinIndex < EvenPins.NumPins(); pinIndex++)
      {
         tempPin = EvenPins.GetPgid(pinIndex);
         write_int(TGMODE, tempPin, 0x800000, __FILE__, __LINE__);
      }
      for (pinIndex = 0; pinIndex < OddPins.NumPins(); pinIndex++)
      {
         tempPin = OddPins.GetPgid(pinIndex);
         if (isDriveTest(testMarker))
            write_int(TGMODE, tempPin, 0xB00000, __FILE__, __LINE__);
         else if (isCompTest(testMarker))
             write_int(TGMODE, tempPin, 0xC00000, __FILE__, __LINE__);
      }
//      write_int(TGMODE, EvenPins, 0x800000, __FILE__, __LINE__);
//      write_int(TGMODE, OddPins,  0xB00000, __FILE__, __LINE__);
   }
   else if ((pinMode == SPC_Measure::EVs_DiffDrive) ||
            (pinMode == SPC_Measure::EVs_DiffComp) ||
            (pinMode == SPC_Measure::EVs_DiffBoth))
   {
      int32 pinIndex;
      EV_Pgid tempPin;
      for (pinIndex = 0; pinIndex < EvenPins.NumPins(); pinIndex++)
      {
         tempPin = EvenPins.GetPgid(pinIndex);
         write_int(DCLCR, tempPin, 0x990000, __FILE__, __LINE__);  //Diff Drive and Comp
      }
   }

}  //SetPinMode

//setSeqTab
//This function calls the setSequence function in the DCV pattern loader
//to set up the tester to run a specified pattern sequence.  There are
//currently ten patterns:
// 1) NRZ_1
// 2) NRZ_0
// 3) ON_H
// 4) ON_L
// 5) CompCW_NRZ_1
// 6) CompCW_NRZ_0
// 7) NRZ_MUX_1
// 8) NRZ_MUX_0
// 9) ON_MUX_H
//10) ON_MUX_L
static boolean setSeqTab(SPC_Measure::EVs_TestMarker testMarker, SPC_Measure::EVs_PinMode pinMode)
{
   boolean loadOK = TRUE;
   DiagLoaders load;
   switch(testMarker)
   {
      case SPC_Measure::EVs_TG1_H:
      case SPC_Measure::EVs_TG2_H:
      case SPC_Measure::EVs_TG3_H:
      case SPC_Measure::EVs_TG4_H:
      case SPC_Measure::EVs_TG1_OFF_H:
      case SPC_Measure::EVs_TG2_OFF_H:
      case SPC_Measure::EVs_TG3_OFF_H:
      case SPC_Measure::EVs_TG4_OFF_H:
         switch (pinMode)
         {
            case SPC_Measure::EVs_NormalMode:
            loadOK = load.setSequence("SPC_NRZ_1");
            break;
            case SPC_Measure::EVs_MuxMode:
            loadOK = load.setSequence("SPC_NRZ_MUX_1");
            break;
            case SPC_Measure::EVs_DiffDrive:
            loadOK = load.setSequence("SPC_NRZ_DDIFF_1");
            break;
         }
         break;
      case SPC_Measure::EVs_TG1_L:
      case SPC_Measure::EVs_TG2_L:
      case SPC_Measure::EVs_TG3_L:
      case SPC_Measure::EVs_TG4_L:
      case SPC_Measure::EVs_TG1_OFF_L:
      case SPC_Measure::EVs_TG2_OFF_L:
      case SPC_Measure::EVs_TG3_OFF_L:
      case SPC_Measure::EVs_TG4_OFF_L:
         switch (pinMode)
         {
            case SPC_Measure::EVs_NormalMode:
            loadOK = load.setSequence("SPC_NRZ_0");
            break;
            case SPC_Measure::EVs_MuxMode:
            loadOK = load.setSequence("SPC_NRZ_MUX_0");
            break;
            case SPC_Measure::EVs_DiffDrive:
            loadOK = load.setSequence("SPC_NRZ_DDIFF_0");
            break;
         }
         break;
      case SPC_Measure::EVs_TG1_ON_H:
      case SPC_Measure::EVs_TG2_ON_H:
      case SPC_Measure::EVs_TG3_ON_H:
      case SPC_Measure::EVs_TG4_ON_H:
         switch (pinMode)
         {
            case SPC_Measure::EVs_NormalMode:
            loadOK = load.setSequence("SPC_ON_H");
            break;
            case SPC_Measure::EVs_MuxMode:
            loadOK = load.setSequence("SPC_ON_MUX_H");
            break;
         }
         break;
      case SPC_Measure::EVs_TG1_ON_L:
      case SPC_Measure::EVs_TG2_ON_L:
      case SPC_Measure::EVs_TG3_ON_L:
      case SPC_Measure::EVs_TG4_ON_L:
         switch (pinMode)
         {
            case SPC_Measure::EVs_NormalMode:
            loadOK = load.setSequence("SPC_ON_L");
            break;
            case SPC_Measure::EVs_MuxMode:
            loadOK = load.setSequence("SPC_ON_MUX_L");
            break;
         }
         break;
      case SPC_Measure::EVs_TG1_ES_H:
      case SPC_Measure::EVs_TG2_ES_H:
      case SPC_Measure::EVs_TG3_ES_H:
      case SPC_Measure::EVs_TG4_ES_H:
      case SPC_Measure::EVs_TG1_OW_H:
      case SPC_Measure::EVs_TG3_OW_H:
         switch (pinMode)
         {
            case SPC_Measure::EVs_NormalMode:
            loadOK = load.setSequence("SPC_NRZ_1");
            break;
            case SPC_Measure::EVs_MuxMode:
            loadOK = load.setSequence("SPC_COMP_MUX_1");
            break;
            case SPC_Measure::EVs_DiffComp:
            loadOK = load.setSequence("SPC_COMP_CDIFF_1");
            break;
         }
         break;
      case SPC_Measure::EVs_TG1_ES_L:
      case SPC_Measure::EVs_TG2_ES_L:
      case SPC_Measure::EVs_TG3_ES_L:
      case SPC_Measure::EVs_TG4_ES_L:
      case SPC_Measure::EVs_TG1_OW_L:
      case SPC_Measure::EVs_TG3_OW_L:
         switch (pinMode)
         {
            case SPC_Measure::EVs_NormalMode:
            loadOK = load.setSequence("SPC_NRZ_0");
            break;
            case SPC_Measure::EVs_MuxMode:
            loadOK = load.setSequence("SPC_COMP_MUX_0");
            break;
            case SPC_Measure::EVs_DiffComp:
            loadOK = load.setSequence("SPC_COMP_CDIFF_0");
            break;
         }
         break;
      case SPC_Measure::EVs_TG2_CW_H:
      case SPC_Measure::EVs_TG4_CW_H:
         switch (pinMode)
         {
            case SPC_Measure::EVs_NormalMode:
               loadOK = load.setSequence("SPC_CompCW_NRZ_1");
            break;
            case SPC_Measure::EVs_MuxMode:
               loadOK = load.setSequence("SPC_CompCW_MUX_1");
            break;
            case SPC_Measure::EVs_DiffComp:
            loadOK = load.setSequence("SPC_CompCW_CDIFF_1");
            break;
         }
         break;
      case SPC_Measure::EVs_TG2_CW_L:
      case SPC_Measure::EVs_TG4_CW_L:
         switch (pinMode)
         {
            case SPC_Measure::EVs_NormalMode:
               loadOK = load.setSequence("SPC_CompCW_NRZ_0");
            break;
            case SPC_Measure::EVs_MuxMode:
               loadOK = load.setSequence("SPC_CompCW_MUX_0");
            break;
            case SPC_Measure::EVs_DiffComp:
            loadOK = load.setSequence("SPC_CompCW_CDIFF_0");
            break;
         }
         break;
   }

   return(loadOK);
}

//------------------------------------------------------------------------------
tm_rslt SPC_Measure::Execute( void )
{
   SPC_Measure_ARGUMENT_ARRAYS;  //Include macro for argument arrays.
   unsigned int seed = 1;

   const EV_Pgid& tempPinsUT(PinsUT);
   XS_VerifyPinGroup(tempPinsUT);

   dcvTestOpt LogHistOnly_DT ("LogHistogramOnly");
   if( LogHistOnly_DT.Exist())
       LogHistOnly = LogHistOnly_DT.Boolean (__FILE__, __LINE__);

//   dcvTestOpt HO_Test_DT ("BreakInTest");
//   if( HO_Test_DT.Exist())
//      HO_Test = HO_Test_DT.Boolean (__FILE__, __LINE__);

//   dcvTestOpt HO_Error_DT ("BreakOnFail");
//   if( HO_Error_DT.Exist())
//      HO_Error = HO_Error_DT.Boolean (__FILE__, __LINE__);

   HO_Test = HaltOnTest_arg[0];
   HO_Error = HaltOnError_arg[0];

//Special code to deal with start and end of test.
//The way this works is that there is an instance of this TM in the OnInit flow
//that is named 'DisplayHead' and this causes the SPC header to be dislayed via
//the 'ev_SPC_start_of_test function.  Similarly, there is an instance of this
//TM in the PowerDown flow named 'DisplayEnd' which will cause the test summary 
//and historgram to be displayed.  This is copied from the original TesterSPC
//program and I thought about making a specialize TM to do this but it requires
//passing a lot of data back and forth so it's staying as is for now. 
#if __NOT_READY_YET
   const char* objName =  evc_RunTime::GetTestObjectName();
   if ((!strcmp(objName, "DisplayHeader")) && oldSPC_Stats)
   {
      ev_SPC_start_of_test ();
//      if (SaveDataToFile_arg[0])
//      {
//         if (!GlobSPC_ColumnFile)
//         {
//            GlobSPC_ColumnFile = new SPCFile();
//            if (!GlobSPC_ColumnFile->fileopen("spc_column_data.gnp", "wb"))
//               return((tm_rslt) FALSE);
//         }
//      }
      return (tm_rslt)TRUE;
   }

   if ((!strcmp(objName, "DisplayEnd")) || (!strcmp(objName, "PowerDown")))
   {
      ev_SPC_end_of_test ();
//      if (GlobSPC_ColumnFile)
//      {
////         if (SaveDataToFile_arg[0])
////            fprintf(GlobSPC_ColumnFile->file, "\n");
//         GlobSPC_ColumnFile->fileclose();
//         delete GlobSPC_ColumnFile;
//         GlobSPC_ColumnFile = 0;
//      }
      return (tm_rslt)TRUE;
   }
//End special code
#endif
   EV_Pgid tempPin;

   tm_rslt retVal = (tm_rslt)TRUE;  //Assume PASS
   reg_names smkr = TGR1;

   char tnameString[256];

   boolean patLoaded = FALSE;
   boolean firstCol = TRUE;
   boolean firstPin = TRUE;
   boolean compPat = FALSE;

   const int SEARCH_TIMESET = 3;

   const int32 EVc_MaxSearchRpt = 256;
   int32 search_pins[PINS_PER_TPA];
   int32 sstatus[PINS_PER_TPA];
   int32 pinIndex, pinTC, cnt;

   double search_parallel_results[EVc_MaxSearchRpt][PINS_PER_TPA];
   double search_vals[EVc_MaxSearchRpt];  //used to hold repeatability data
   double parallel_results[PINS_PER_TPA];

   int typCnt, column;
   int NumberOfColumns = Test_enable.GetNumOfElements();

   boolean useCalTimeSearch = TRUE;
   TimeCalSearchOptions::create()->SetUseCalibratedValues(useCalTimeSearch);  //Set flag to run searches calibrated
   TimeCalSearchOptions::create()->SetUseCarePinOffset(FALSE);                //Set flag to NOT use special pin offset
   TimeCalSearchOptions::create()->SetCarePinOffset(TR_NO_INT);               //Set special pin offset

//   if(EV_CURTP->IsDiagProg() == EV_CHECKER_PROG)
//      printf("TestProg thinks we have a checker loaded\n");
//   else if(EV_CURTP->IsDiagProg() == EV_DIAG_PROG)
//      printf("TestProg thinks we have a diagnostic loaded\n");

   DiagCriteriaFlt diagDLog(0, SPC_MIN_VALUE, SPC_MAX_VALUE);
   //diagDLog.displayTestTitle("Verify Digital Timing");
   diagDLog.setTestIDIncrement(0);

   double savePatternTimeout;
   SPC_Measure::EVs_LoadMode loadMode(EVs_Load_NA);
   SPC_Measure::EVs_PinMode pinMode(EVs_NormalMode);

   write_int(TGMODE, tempPinsUT, 0x800000, __FILE__, __LINE__); //Clear MUX Drive and Comp
   write_int(DCLCR, tempPinsUT, 0x880000, __FILE__, __LINE__); //Clear DIFF Drive and Comp

   for (int preiod_index = 0; preiod_index < 6; ++preiod_index )
   {
       periodVal = periodValArr[preiod_index];

       for (int marker_index = 0; marker_index < 3; ++marker_index )
       {
	   firstCol = TRUE;
	   edgeTime = edgeTimeArr[preiod_index][marker_index];
	   LoadPeriod(periodValArr[preiod_index]);

	   oldSPC_Stats = UseOldeDatalog_arg[0];

	   currPecFx2Mode = spc_D3R1_A;

	   for (cnt = 0; cnt < PINS_PER_TPA; cnt++)
	   {
	       search_pins[cnt] = 0;
	       sstatus[cnt] = 1;
	   }

	   for (cnt = 0; cnt < MAX_TS_CNT; cnt++)
	   {
	       for (typCnt = 0; typCnt < 2; typCnt++)
	       {
		   holdRegVals.prevRegT1[typCnt][cnt] = FATG1_DNOA;
		   holdRegVals.prevRegT2[typCnt][cnt] = FATG2_DNOA;
		   holdRegVals.prevRegT3[typCnt][cnt] = FATG3_DNOA;
		   holdRegVals.prevRegT4[typCnt][cnt] = FATG4_DNOA;
		   holdRegVals.prevRegCT1[typCnt][cnt] = FATG1_RNOA;
		   holdRegVals.prevRegCT2[typCnt][cnt] = FATG2_RNOA;
		   holdRegVals.prevRegCT3[typCnt][cnt] = FATG3_RNOA;
		   holdRegVals.prevRegCT4[typCnt][cnt] = FATG4_RNOA;
	       }
	   }

	   savePatternTimeout = TimeCalSearchOptions::create()->GetPatternTimeout();
	   //printf("Initial TimeSearch pattern timeout = %fuS\n", savePatternTimeout * 1e6);
	   //   TimeCalSearchOptions::create()->SetPatternTimeout(PatternTimeout_arg[0]);
	   TimeCalSearchOptions::create()->SetPatternTimeout(500e-6);
	   //printf("New TimeSearch pattern timeout = %fuS\n", TimeCalSearchOptions::create()->GetPatternTimeout() * 1e6);

	   boolean prevWinClose = FALSE;
	   boolean prevIO_Val = FALSE;

	   int tmpInt(0);
	   int testType(-1);
	   if (DiagSupportLib::GetTaskParameter("Test_load_mode", tmpInt, -1))
	   {
	       loadMode = (EVs_LoadMode)tmpInt;
	       if (DEBUG_INFO)
		   printf("Found test loadMode of %d\n", loadMode);
	   }

	   if (DiagSupportLib::GetTaskParameter("Test_pin_mode", tmpInt, -1))
	   {
	       pinMode = (EVs_PinMode)tmpInt;
	       if (DEBUG_INFO)
		   printf("Found test pinMode of %d\n", pinMode);
	   }

	   if (pinMode >= 2) //Diff mode
	       levels(tempPinsUT, 0.0, 0.5, 0.25, 0.25, -10e-3, -20e-3, 10e-3, 20e-3, 0.25, -500e-3, 1.0, __FILE__, __LINE__, FALSE);
	   else
	       levels(tempPinsUT, 0.0, 3.0, 2.25, 750e-3, -10e-3, -20e-3, 10e-3, 20e-3, 1.5, -500e-3, 3.5, __FILE__, __LINE__, FALSE);

	   if (loadMode == 0)
	   {
	       switch (pinMode)
	       {
	       case 1:  //MUX
		   testType = SPC_DCV_Mux;
		   break;
	       case 2:  //DIFF
		   testType = SPC_DCV_Diff;
		   break;
	       default: //0 NORM
		   testType = SPC_DCV_Norm;
	       }
	   }
	   else
	   {
	       switch (pinMode)
	       {
	       case 1:  //MUX
		   testType = SPC_DCV_MuxVtt;
		   break;
	       case 2:  //DIFF
		   testType = SPC_DCV_DiffVtt;
		   break;
	       default: //0
		   testType = SPC_DCV_Vtt;
	       }
	   }

	   switch (testType)
	   {
	   case SPC_DCV_Vtt:
	       evK_diskload_std_cal(EVk_TIMING_KEY, 1, "dcv_FCalVtt");
	       break;
	   case SPC_DCV_Mux:
	       evK_diskload_std_cal(EVk_TIMING_KEY, 1, "dcv_FCalMux");
	       break;
	   case SPC_DCV_MuxVtt:
	       evK_diskload_std_cal(EVk_TIMING_KEY, 1, "dcv_FCalMuxVtt");
	       break;
	   case SPC_DCV_Diff:
	       evK_diskload_std_cal(EVk_TIMING_KEY, 1, "dcv_FCalDiff");
	       break;
	   case SPC_DCV_DiffVtt:
	       evK_diskload_std_cal(EVk_TIMING_KEY, 1, "dcv_FCalDiffVtt");
	       break;
	   default: //SPC_DCV_Norm
	       evK_diskload_std_cal(EVk_TIMING_KEY, 1, "dcv_FCalNorm");
	   }

	   //Loop through all coloumns
	   for (column = 0; column < NumberOfColumns; column++)
	   {
	       if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt) FALSE);

	       if (!Test_enable_arg[column] || tr_sp->reset_flag != EVs_RUN_MODE)
		   continue;

	       //Disable TG4_CW for Unison.  This is currently disabled in enVision via a test method argument.
	       if ((Test_marker_arg[column] == EVs_TG4_CW_H) || (Test_marker_arg[column] == EVs_TG4_CW_L))
		   continue;

	       //      if (Test_marker_value_arg[column] == EVs_MAX_PECFX2_TEST)
	       //         continue;

	       tm_rslt Column_result  = NO_TEST;
	       DiagPinInfo pinInfo(1, (evc_Pgid)tempPinsUT);

	       if (tempPinsUT.NumPins() > 0)
	       {
		   columnBegin = TRUE;
		   InitColumnHist();
		   if (firstCol)
		   {
		       firstCol = FALSE;

		       testID_Save = diagDLog.getTestID();
		       testID_Cnt = 0;
		       EV_Pgid hvPins = pinInfo.GetValidPinsHV();
		       XS_VerifyPinGroup(hvPins);

		       if (hvPins.NumPins() > 0)
			   write_int(PERLY, hvPins, 0x3000B300, __FILE__, __LINE__);  //close special PECHV relays

		       //Clear special drive and comp modes
		       //            write_int(DCLCR, tempPinsUT, 0x8800000, __FILE__, __LINE__);
		       //Clear out any low-speed settings.
		       //            write_int(FAFMTMD, tempPinsUT, 0x20, __FILE__, __LINE__);

		       //periodVal = Test_period_arg[column];
		       //edgeTime = Test_marker_value_arg[column];
		       //LoadPeriod(Test_period_arg[column]);
		       LoadMkrs(pinInfo, Test_marker_arg[column], loadMode, pinMode, TRUE);  //Init TS 3 - 5
		       if (!oldSPC_Stats)
		       {
			   switch (Test_marker_arg[column])
			   {
			   case EVs_TG1_H:
			   case EVs_TG1_L:
			   case EVs_TG2_H:
			   case EVs_TG2_L:
			   case EVs_TG3_H:
			   case EVs_TG3_L:
			   case EVs_TG4_H:
			   case EVs_TG4_L:
			       sprintf(tnameString, "Testing %s Drive H/L Markers                -- Period = %8.3fnS, Marker = %8.3fnS",
				       EV_NS(getTestType(pinMode)), periodVal * 1e9, edgeTime * 1e9);
			       break;
			   case EVs_TG1_ON_H:
			   case EVs_TG1_ON_L:
			   case EVs_TG2_ON_H:
			   case EVs_TG2_ON_L:
			   case EVs_TG3_ON_H:
			   case EVs_TG3_ON_L:
			   case EVs_TG4_ON_H:
			   case EVs_TG4_ON_L:
			       if (loadMode == EVs_Load_VTT)
				   sprintf(tnameString, "Testing %s Drive ON (VTT) Markers           -- Period = %8.3fnS, Marker = %8.3fnS",
					   EV_NS(getTestType(pinMode)), periodVal * 1e9, edgeTime * 1e9);
			       else
				   sprintf(tnameString, "Testing %s Drive ON (Active Load) Markers   -- Period = %8.3fnS, Marker = %8.3fnS",
					   EV_NS(getTestType(pinMode)), periodVal * 1e9, edgeTime * 1e9);
			       break;
			   case EVs_TG1_OFF_H:
			   case EVs_TG1_OFF_L:
			   case EVs_TG2_OFF_H:
			   case EVs_TG2_OFF_L:
			   case EVs_TG3_OFF_H:
			   case EVs_TG3_OFF_L:
			   case EVs_TG4_OFF_H:
			   case EVs_TG4_OFF_L:
			       if (loadMode == EVs_Load_VTT)
				   sprintf(tnameString, "Testing %s Drive OFF (VTT) Markers          -- Period = %8.3fnS, Marker = %8.3fnS",
					   EV_NS(getTestType(pinMode)), periodVal * 1e9, edgeTime * 1e9);
			       else
				   sprintf(tnameString, "Testing %s Drive OFF (Active Load) Markers  -- Period = %8.3fnS, Marker = %8.3fnS",
					   EV_NS(getTestType(pinMode)), periodVal * 1e9, edgeTime * 1e9);
			       break;
			   case EVs_TG1_ES_H:
			   case EVs_TG2_ES_H:
			   case EVs_TG3_ES_H:
			   case EVs_TG4_ES_H:
			   case EVs_TG1_ES_L:
			   case EVs_TG2_ES_L:
			   case EVs_TG3_ES_L:
			   case EVs_TG4_ES_L:
			       sprintf(tnameString, "Testing %s Compare Edge Markers             -- Period = %8.3fnS, Marker = %8.3fnS",
				       EV_NS(getTestType(pinMode)), periodVal * 1e9, edgeTime * 1e9);
			       break;
			   case EVs_TG1_OW_H:
			   case EVs_TG3_OW_H:
			   case EVs_TG1_OW_L:
			   case EVs_TG3_OW_L:
			   case EVs_TG2_CW_H:
			   case EVs_TG4_CW_H:
			   case EVs_TG2_CW_L:
			   case EVs_TG4_CW_L:
			       sprintf(tnameString, "Testing %s Compare Window Markers           -- Period = %8.3fnS, Marker = %8.3fnS",
				       EV_NS(getTestType(pinMode)), periodVal * 1e9, edgeTime * 1e9);
			       break;
			   }
			   diagDLog.displaySubTitle(tnameString);
		       }

		       if ((pinMode == EVs_MuxMode) ||
			   (pinMode == EVs_DiffDrive) ||
			   (pinMode == EVs_DiffComp) ||
			   (pinMode == EVs_DiffBoth))
			   SetPinMode(pinInfo, Test_marker_arg[column], pinMode);

		   }  //if (firstCol)

		   int32 numPinsToTest = 0;
		   for (pinIndex = 0; pinIndex < tempPinsUT.NumPins(); pinIndex++)
		   {
		       if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt) FALSE);

		       tempPin = tempPinsUT.GetPgid(pinIndex);
		       pinTC = tempPin.GetTCNum();

		       if (((pinTC % 2) != 0) &&
			   ((pinMode == EVs_MuxMode) ||
			    (pinMode == EVs_DiffDrive) ||
			    (pinMode == EVs_DiffComp) ||
			    (pinMode == EVs_DiffBoth))
			   )
			   continue;

		       if (firstPin)
		       {
			   saveCVH = read_float(PECVH, tempPin, __FILE__, __LINE__);
			   saveCVL = read_float(PECVL, tempPin, __FILE__, __LINE__);
			   curPinType = ev_ts->UserConfig.FX_BoardChan_Map[pinTC];
			   firstPin = FALSE;
		       }

		       if ((ev_ts->UserConfig.FX_BoardChan_Map[pinTC] == EVb_PECFX2) &&
			   (Test_marker_arg[column] > EVs_MAX_PECFX2_TEST))
			   //Dont run CT3/CT4 tests on PECFX2 pins
			   search_pins[pinTC] = 0;
		       else
		       {
			   search_pins[pinTC] = 1;
			   numPinsToTest++;
		       }
		   }

		   if (numPinsToTest == 0)
		       continue;

		   boolean loadOK = setSeqTab(Test_marker_arg[column], pinMode);
		   if (!loadOK)
		   {
		       char locbuff[128];
		       snprintf(locbuff, sizeof(locbuff), " Failed to properly set sequence table for %s!!!!!\n", EV_NS (TestName));
		       diagDLog.fail(0, locbuff);
		       return((tm_rslt) FALSE);
		   }

		   //For window close events we need to swap around the compare levels due
		   //to the way things work in this test.
		   double dvhVal = read_float(PEDVH, tempPin, __FILE__, __LINE__);
		   double dvlVal = read_float(PEDVL, tempPin, __FILE__, __LINE__);
		   switch(Test_marker_arg[column])
		   {
		   case EVs_TG2_CW_H:
		   case EVs_TG2_CW_L:
		   case EVs_TG4_CW_H:
		   case EVs_TG4_CW_L:
		       levels(tempPinsUT, TR_NO_FLOAT, TR_NO_FLOAT,
			      saveCVH, saveCVL,  //750e-3, 2.25,
			      TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,
			      __FILE__, __LINE__, FALSE);
		       prevWinClose = TRUE;
		       break;
		   case EVs_TG1_ON_H:  //VREF -> DVH
		   case EVs_TG2_ON_H:
		   case EVs_TG3_ON_H:
		   case EVs_TG4_ON_H:
		       {
			   double cvhVal = dvhVal - ((dvhVal - dvlVal) / 4);
			   levels(tempPinsUT, TR_NO_FLOAT, TR_NO_FLOAT,
				  TR_NO_FLOAT, cvhVal,
				  TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,
				  __FILE__, __LINE__, FALSE);
			   prevIO_Val = TRUE;
		       }
		       break;
		   case EVs_TG1_OFF_L:  //DVH -> VREF
		   case EVs_TG2_OFF_L:
		   case EVs_TG3_OFF_L:
		   case EVs_TG4_OFF_L:
		       {
			   double cvlVal = dvhVal - ((dvhVal - dvlVal) / 4);
			   levels(tempPinsUT, TR_NO_FLOAT, TR_NO_FLOAT,
				  cvlVal, TR_NO_FLOAT,
				  TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,
				  __FILE__, __LINE__, FALSE);
			   prevIO_Val = TRUE;
		       }
		       break;
		   case EVs_TG1_ON_L:  //VREF -> DVL
		   case EVs_TG2_ON_L:
		   case EVs_TG3_ON_L:
		   case EVs_TG4_ON_L:
		       {
			   double cvlVal = dvlVal + ((dvhVal - dvlVal) / 4);
			   levels(tempPinsUT, TR_NO_FLOAT, TR_NO_FLOAT,
				  cvlVal, TR_NO_FLOAT,
				  TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,
				  __FILE__, __LINE__, FALSE);
			   prevIO_Val = TRUE;
		       }
		       break;
		   case EVs_TG1_OFF_H:  //DVL -> VREF
		   case EVs_TG2_OFF_H:
		   case EVs_TG3_OFF_H:
		   case EVs_TG4_OFF_H:
		       {
			   double cvhVal = dvlVal + ((dvhVal - dvlVal) / 4);
			   levels(tempPinsUT, TR_NO_FLOAT, TR_NO_FLOAT,
				  TR_NO_FLOAT, cvhVal,
				  TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,
				  __FILE__, __LINE__, FALSE);
			   prevIO_Val = TRUE;
		       }
		       break;
		   default:
		       if ((prevWinClose) || (prevIO_Val))
		       {
			   levels(tempPinsUT, TR_NO_FLOAT, TR_NO_FLOAT,
				  saveCVL, saveCVH,  //2.25, 750e-3,
				  TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT,
				  __FILE__, __LINE__, FALSE);
			   prevWinClose = FALSE;
			   prevIO_Val = FALSE;
		       }
		   }

		   //__HACK__  Set compare differential after levels.  I suspect that the levels
		   //statement is resetting this bit
		   if ((pinMode == EVs_DiffComp) ||
		       (pinMode == EVs_DiffBoth))
		       SetPinMode(pinInfo, Test_marker_arg[column], pinMode);
		   //__END_HACK__

		   switch(Test_marker_arg[column])
		   {
		   case EVs_TG1_H:
		   case EVs_TG1_ON_H:
		   case EVs_TG1_OFF_H:
		   case EVs_TG2_H:
		   case EVs_TG2_ON_H:
		   case EVs_TG2_OFF_H:
		   case EVs_TG3_H:
		   case EVs_TG3_ON_H:
		   case EVs_TG3_OFF_H:
		   case EVs_TG1_L:
		   case EVs_TG1_ON_L:
		   case EVs_TG1_OFF_L:
		   case EVs_TG2_L:
		   case EVs_TG2_ON_L:
		   case EVs_TG2_OFF_L:
		   case EVs_TG3_L:
		   case EVs_TG3_ON_L:
		   case EVs_TG3_OFF_L:
		       smkr = TGR2;
		       break;
		   case EVs_TG4_H:
		   case EVs_TG4_ON_H:
		   case EVs_TG4_OFF_H:
		   case EVs_TG4_L:
		   case EVs_TG4_ON_L:
		   case EVs_TG4_OFF_L:
		       smkr = TGR1;
		       break;
		   case EVs_TG1_ES_H:
		   case EVs_TG1_ES_L:
		   case EVs_TG1_OW_H:
		   case EVs_TG1_OW_L:
		   case EVs_TG2_ES_H:
		   case EVs_TG2_ES_L:
		   case EVs_TG3_ES_H:
		   case EVs_TG3_ES_L:
		   case EVs_TG3_OW_H:
		   case EVs_TG3_OW_L:
		   case EVs_TG4_ES_H:
		   case EVs_TG4_ES_L:
		       smkr = TGD1;
		       break;
		   case EVs_TG2_CW_H:
		   case EVs_TG2_CW_L:
		   case EVs_TG4_CW_H:
		   case EVs_TG4_CW_L:
		       smkr = TGD2;
		       break;
		   }

		   //         strcpy(tstName, GetTestDesc(Test_marker_arg[column]));

		   //printf("tstName = %s\n", tstName);

		   LoadMkrs(pinInfo, Test_marker_arg[column], loadMode, pinMode);  //&drive_events[0], &comp_events[0]);

		   if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt) FALSE);

		   double mkrVal = periodVal + edgeTime;
		   double sStart = mkrVal - 5e-9;
		   double sStop  = mkrVal + 5e-9;
		   if (periodVal > 25e-9)
		   {
		       sStart -= 10e-9;
		       sStop += 10e-9;
		   }
		   boolean driveMux = ((pinMode == EVs_MuxMode) && (isDriveTest(Test_marker_arg[column]))) ? TRUE : FALSE;
		   boolean compMux = ((pinMode == EVs_MuxMode) && (isCompTest(Test_marker_arg[column]))) ? TRUE : FALSE;

		   if (compMux)
		   {
		       //Tell time search to look at channel + 1 for fails
		       TimeCalSearchOptions::create()->SetUseCarePinOffset(TRUE);
		       TimeCalSearchOptions::create()->SetCarePinOffset(1);
		   }
		   else
		   {
		       TimeCalSearchOptions::create()->SetUseCarePinOffset(FALSE);
		       TimeCalSearchOptions::create()->SetCarePinOffset(TR_NO_INT);
		   }

		   if (HO_Test)
		       //         printf("sStart = %fnS, sStop = %fnS\n", sStart * 1e9, sStop * 1e9);
		       EV_BreakPoint("Before Time Search");

		   //For drive non-MUX tests the EVEN pin compare does the searching for even pin
		   //drive with the result being monitored on the EVEN pin
		   //
		   //For drive MUX tests the EVEN pin compare does the searching for odd pin drive
		   //with the result being monitored on the EVEN pin
		   //
		   //For drive DIFF tests the EVEN pin compare does the searching for EVEN pin drive
		   //and the ODD pin compare does the searching on the ODD pin output resulting from
		   //the EVEN pin data.
		   //
		   //For compare non-MUX tests the EVEN pin drive does the searching for even pin
		   //compare with the result being monitored on the EVEN pin
		   //
		   //For compare MUX tests the EVEN pin drive does the searching for odd pin compare
		   //with the result being monitored on the ODD pin
		   //
		   //For compare DIFF tests the EVEN pin drive does the searching for DIFF compare
		   //with the result being monitored on the EVEN pin
		   //
		   //NOTE: This time search is tailored for use in timing calibration.  As such,
		   //      we can't use it in quite the same way.  By this, I mean that we can't
		   //      use the compMux and driveMux arguments.  This is because:
		   //
		   //      1) If you select drive mux the search assumes that you want to search
		   //      using a drive marker on the odd pin.  The way this test works is
		   //      that we search the odd drive marker coming through the even channel
		   //      using the even pin compare.
		   //
		   //      2) If you select comp mux the search assumes that you want to search
		   //      using a compare marker on the odd pin.  The way that this test works
		   //      is that we search the odd compare marker using an even pin drive marker.
		   CalibrationSearch_Parallel (search_pins,
					       parallel_results,
					       smkr,
					       SEARCH_TIMESET,
					       FALSE,  //compMux,
					       sStart,
					       sStop,
					       FALSE,  //driveMux,
					       sstatus);

		   if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt) FALSE);

		   if (HO_Test)
		       EV_BreakPoint("After Time Search");

		   //Process search values
		   double sVal = 0;
		   for (pinIndex = 0; pinIndex < tempPinsUT.NumPins(); pinIndex++)
		   {
		       if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt) FALSE);

		       tempPin = tempPinsUT.GetPgid(pinIndex);
		       pinTC = tempPin.GetTCNum();

		       // if we are not calibrating this pin or if odd chan and the corresponding even pin is a Mux pin or Diff pin
		       if (!search_pins[pinTC])
			   continue;

		       if (sstatus[pinTC])
		       {
			   printf("Channel %4d time search failed!\n", pinTC);
			   if (HO_Error)
			       EV_BreakPoint("Time Search FAILED!\n");
			   retVal = (tm_rslt)FALSE;
			   diagDLog.fail(pinTC);
		       }
		       else
		       {
			   sVal = parallel_results[pinTC] - mkrVal;
			   ReportValue(diagDLog, sVal, pinTC, Test_marker_arg[column], loadMode, pinMode, retVal, seed );
			   //               printf("Channel %4d %s measured %fnS (%fnS raw - %fnS period - %fnS marker val)\n",
			   //                      pinTC, EV_NS(tstName), sVal * 1e9, parallel_results[pinTC] * 1e9, periodVal * 1e9, edgeTime * 1e9);
		       }
		   }

		   double std_dev = ColumnSummary (Test_marker_arg[column], loadMode, pinMode);

		   testID_Cnt += testID_Inc;
		   diagDLog.setTestID(testID_Save + testID_Cnt);
	       }  //if (tempPinsUT.NumPins() > 0)
	   }  //column loop
       }  //marker loop
   }  //period loop

   //Make sure we clean up after MUX or DIFF mode tests
   if (pinMode == SPC_Measure::EVs_MuxMode)
      write_int(TGMODE, tempPinsUT, 0x800000, __FILE__, __LINE__);
   else if ((pinMode == SPC_Measure::EVs_DiffDrive) ||
            (pinMode == SPC_Measure::EVs_DiffComp) ||
            (pinMode == SPC_Measure::EVs_DiffBoth))
      write_int(DCLCR, tempPinsUT, 0x880000, __FILE__, __LINE__);

   TimeCalSearchOptions::create()->SetPatternTimeout(savePatternTimeout);
   TimeCalSearchOptions::create()->SetUseCarePinOffset(FALSE);
   TimeCalSearchOptions::create()->SetCarePinOffset(TR_NO_INT);

   return(retVal); // default return.  Need to be replaced by programmer
} // SPC_Measure::Execute */

//------------------------------------------------------------------------------
void SPC_Measure::MakeReady( EVt_MethodStages  )
{
//   printf("SPC_Measure::MakeReady\n");
} // SPC_Measure::MakeReady */

//------------------------------------------------------------------------------
void SPC_Measure::StartUp( void )
{
//   printf("SPC_Measure::StartUp\n");
} // SPC_Measure::StartUp */

//------------------------------------------------------------------------------
boolean SPC_Measure::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // SPC_Measure::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue SPC_Measure::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // SPC_Measure::RTParamCheck */

//------------------------------------------------------------------------------
void SPC_Measure::Reset( void )
{
//   printf("Running SPC_Measure::Reset function!\n");
} // SPC_Measure::Reset */

//------------------------------------------------------------------------------
void SPC_Measure::Release( void )
{
} // SPC_Measure::Release */

//------------------------------------------------------------------------------
void SPC_Measure::Help( void )
{
} // SPC_Measure::Help */

//------------------------------------------------------------------------------
void SPC_Measure::ProgramLoad( void )
{
} // SPC_Measure::ProgramLoad */

//------------------------------------------------------------------------------
void SPC_Measure::ProgramUnLoad( void )
{
} // SPC_Measure::ProgramUnLoad */

//------------------------------------------------------------------------------
void SPC_Measure::ProcessStart( void )
{
//   printf("SPC_Measure::ProcessStart\n");
} // SPC_Measure::ProcessStart */

//------------------------------------------------------------------------------
void SPC_Measure::ProcessEnd( void )
{
//   printf("SPC_Measure::ProcessEnd\n");
} // SPC_Measure::ProcessEnd */

//------------------------------------------------------------------------------
void SPC_Measure::ResetRecover( void )
{
} // SPC_Measure::ResetRecover */

//------------------------------------------------------------------------------
const char* SPC_Measure::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // SPC_Measure::CompileDate */

