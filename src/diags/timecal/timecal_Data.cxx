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
// Module: timecal_Data.cxx
// Created: February 10, 2005
// Description:
//         Data manipulation routines for Timing Calibration.
//
// History:
//
//            050210  -mpb- Created from VX6 file.
//            050805  -mpb- SPR 101471 - Add check for compare cal factor spread.
//            050818  -mpb- SPR 102930 - Correct error printout for comp cal factor spread.
//                          Also make comp cal factor spread check per marker instead of per pin.
//            060524  -mpb- SPR 107958 - Remove SS code for VX6.
//            060606  -mpb- SPR 107958 - Added 'declared' pin function.
//            071210  -mpb- SPR 117649 - Added board type and diff drive cal.
//            080220  -mpb- SPR 118433 - Add checker workaround in Normalize for PECHD cards.
//            091222  -mpb- SPR 126980 - Fix issues with CheckCompFactorSpread causing the
//                          diag summary to be incorrect.
//            110620  -mpb- SPR 135746 - Convert over to Unison environment.   Remove
//                          all Source/Sync related code.
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(RTTS_STUBS_H)
#endif

#if !defined(RTLS_STUBS_H)
#endif

#if !defined(RTUS_STUBS_H)
#endif

#if !defined(RUNTIMEDATA_HXX)
#endif

#if !defined(EVE_ACTIVESITES_HXX)
#endif

#if !defined(GPMATH_HXX)
#endif

#if !defined(STANDARD_CAL_H)
#include <standard_cal.h>  //For BFT access enum FocusDataType
#endif

#if !defined(TIMECAL_HXX)
#endif

#if !defined(TIMECAL_DATA_HXX)
#include <timecal_Data.hxx>
#endif

#if !defined(TMU_CALVALUES_HXX)
#include <TMU_CalValues.hxx>
#include "msd/etic/EVm_TMU.h"
#endif

#if !defined(EVM_TMU_HXX)
#endif

#if !defined(VFILE_HXX)
#endif

#if !defined(TESTHEADSETUP_HXX)
#endif

#include <verilogSim.hxx>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#include "dev/UTL_ModelSupport.h"  //For UTL_Calibration
#include "PinToSlot.h"  //For UTL_Calibration

inline double Min(double a, double b)
{
   if (a == TR_NO_FLOAT) return b;
   if (b == TR_NO_FLOAT) return a;
   return ((a < b) ? a : b);
}
inline double Max(double a, double b)
{
   if (a == TR_NO_FLOAT) return b;
   if (b == TR_NO_FLOAT) return a;
   return ((a > b) ? a : b);
}

//Remove later
inline int max_comp_mode (int marker_num) {
   return ((marker_num == EVc_CT1 || marker_num == EVc_CT3) ?
           (int) EVc_MAX_COMP_SEARCH_INDEX : (int) EVc_MAX_COMP_SEARCH_INDEX);
}

//Find average function to find the average of four double values.
static double
EVc_find_average(double num1, double num2, double num3 = TR_NO_INT, double num4 = TR_NO_INT)
{
   int32 avenum = 2;
   double total = num1 + num2;

   if (num3 != TR_NO_INT)
   {
      avenum++;
      total += num3;
   }

   if (num4 != TR_NO_INT)
   {
      avenum++;
      total += num4;
   }

    return (total / avenum);
}


// ==================================================================================
// ==================================================================================
// ==================================================================================

//This constructor is used for standard cal
EVc_TCalDataClass::
EVc_TCalDataClass(EVc_PinAttrs &pin_attrs,
                  EVc_TCalPrims &tcal_prims,
                  EVc_VernCalClass *vern_cal,
                  EVc_SlewCalClass *slew_cal,
                  EVc_LB_LengthClass *lb_len,
                  EVc_TP_LengthClass *tp_len,
                  EVc_CompAlignClass *comp_cal,
                  EVc_DriveAlignClass *drive_cal,
                  EVc_GroupOffsetClass *group_off,
                  CalDLOG *dlog) :
   EVc_TimeCal(pin_attrs, tcal_prims, dlog),  //Initilization of base class member
   VernCal(vern_cal),
   SlewCal(slew_cal),
   LB_Len(lb_len),
   TP_Len(tp_len),
   CompCal(comp_cal),
   DriveCal(drive_cal),
   GroupOff(group_off),
   minimum_search_value(999),
   maximum_LB_length(-999)
{
   TR_DEBUG0(STD_CAL, BIT_0, FALSE, "Enter EVc_TCalDataClass::EVc_TCalDataClass");

   FocData.CalName("timing");

   //Save current info to SysInfo stuct
   SysData.FileTesterType(GetData(EVc_TesterType));
   if (CalType() == EVf_DiagCal)
      SysData.EVc_ReadInfoFile((Time_Cal_Type)CalType());

   //Save current info to FocusInfo stuct
   FocData.FileTesterType(GetData(EVc_TesterType));

   DiagData = NULL;

   int32 pinnum;
   for (pinnum = 0; pinnum < PINS_PER_TPA; pinnum++)
   {
      rtd_norm[pinnum] = 5.0e-9;
      rtd_diag[pinnum] = 5.0e-9;
   }

   for (pinnum = 0; pinnum < PINS_PER_TPA / 16; pinnum++)
      group_offsets[pinnum] = 0.0e-9;

   timeptr = new time_t;
   time(timeptr);  //Fill out date time struct
   tm t;
   current_time = localtime_r(timeptr, &t);  //Process into local time

   char acb[32];
   printf("\n             Current Date/Time = %s", EV_NS(asctime_r(current_time, acb)));

   TR_DEBUG0(STD_CAL, BIT_0, FALSE, "Exit EVc_TCalDataClass::EVc_TCalDataClass");
}


//This constructor is used for focus cal
EVc_TCalDataClass::
EVc_TCalDataClass(EVc_PinAttrs &pin_attrs,
                  EVc_TCalPrims &tcal_prims,
                  EVc_LB_LengthClass *lb_len,
                  EVc_DriveAlignClass *drive_cal,
                  EVO_CalId calID,  //EVO_Calibration *calobj_ptr,
                  CalDLOG *dlog) :
   EVc_TimeCal(pin_attrs, tcal_prims, dlog),  //Initilization of base class member
   VernCal(NULL),
   SlewCal(NULL),
   LB_Len(lb_len),
   TP_Len(NULL),
   CompCal(NULL),
   DriveCal(drive_cal),
   GroupOff(NULL),
   CalIdNum(calID),  //cal_object_ptr(calobj_ptr),
   minimum_search_value(999),
   maximum_LB_length(-999)
{
   TR_DEBUG0(STD_CAL, BIT_0, FALSE, "Enter EVc_TCalDataClass::EVc_TCalDataClass");

   UTLCalibration CalObject(CalIdNum);

   if (CalType() == EVf_FocusCal)
      FocData.CalName(CalObject.GetObjectName());
      //__FIX_ME__ need to get cal object from ID
//      FocData.CalName(cal_object_ptr->GetFileName());
   else if (CalType() == EVf_FixtureCal)
      //__FIX_ME__ need to have standardized name for temporary fixture cal file.
      FocData.CalName("tempFixtureCal");
   else
      FocData.CalName("default_timing_name");

   //Save current info to SysInfo stuct
   SysData.FileTesterType(GetData(EVc_TesterType));

   //Save current info to FocusInfo stuct
   FocData.FileTesterType(GetData(EVc_TesterType));

   DiagData = NULL;

   int32 pinnum;
   for (pinnum = 0; pinnum < PINS_PER_TPA; pinnum++)
   {
      rtd_norm[pinnum] = 6.4e-9;
      rtd_diag[pinnum] = 6.4e-9;
   }

   for (pinnum = 0; pinnum < PINS_PER_TPA / 16; pinnum++)
      group_offsets[pinnum] = 0.0e-9;

   timeptr = new time_t;
   time(timeptr);  //Fill out date time struct
   tm t;
   current_time = localtime_r(timeptr, &t);  //Process into local time

   char acb[32];
   DLOG->DLOGflt.dlog_printf("\n             Current Date/Time = %s", EV_NS(asctime_r(current_time, acb)));

   TR_DEBUG0(STD_CAL, BIT_0, FALSE, "Exit EVc_TCalDataClass::EVc_TCalDataClass");
}


EVc_TCalDataClass::~EVc_TCalDataClass()
{
   if (DiagData != NULL)
      delete DiagData;
   DiagData = NULL;

   if (timeptr != NULL)
      delete timeptr;
   timeptr = NULL;
}  //EVc_TCal_Pins destructor


// ==================================================================================
// ==================================================================================
// ==================================================================================

// ==================================================================================


signed int EVc_TCalDataClass::
GetTimeStamp(EVc_TCalIntData datatype)
{
   switch (datatype)
   {
      case EVc_TimeStamp: return(DateTime());
//      case EVc_TimeStampFile: return(SysData.DateTime());
      case EVc_TimeStampFile: return(SysData.TimeStamp());
   }
   return 0;
}


int32 EVc_TCalDataClass::
GetData(EVc_TCalIntData datatype)
{
   switch (datatype)
   {
      case EVc_TMBD_SN:
      case EVc_FACB_SN:
      case EVc_TesterType:
      case EVc_CalType:
      return(PinAttrs.GetData(datatype));
      default:
      printf("***UNSUPPORTED GetData type of %d! GetData(EVc_TCalIntData)\n", datatype);
      return (0);
   }
}

void EVc_TCalDataClass::
StuffData(EVc_TCalIntData datatype, int32 inval)
{
   switch (datatype)
   {
      case EVc_TMBD_SN:
      case EVc_FACB_SN:
      SysData.EVc_StuffData(datatype, 0, inval);
      FocData.EVc_StuffData(datatype, 0, inval);
      break;
      default:
      printf("***UNSUPPORTED StuffData type of %d! GetData(EVc_TCalIntData, int32)\n", datatype);
      break;
   }
}


// ==================================================================================


//GetData function for S/N and board-level PS capture values
int32 EVc_TCalDataClass::
GetData(EVc_TCalIntData datatype, int32 tchan)
{
   switch (datatype)
   {
      case EVc_PinToCal:
      case EVc_FailBucket:
      case EVc_CalValid:
      case EVc_MuxPin:
      case EVc_DiffPin:
      case EVc_LV_Pin:
      case EVc_XOR_Pin:
      case EVc_BoardToCal:
      case EVc_Tester_PEC_SN:
      case EVc_Tester_BoardType:
      case EVc_DeclaredPin:
      return(PinAttrs.GetData(datatype, tchan));
      case EVc_File_PEC_SN:
      case EVc_File_BoardType:
      return(SysData.EVc_GetData(datatype, tchan));
      case EVc_VCO_CT:
      case EVc_VCO:
       if ((VernCal != NULL) && (PinToCal(tchan)))
         return(VernCal->GetData(datatype, tchan));
      else
         return(SysData.EVc_GetBoardInfo(datatype, tchan));
      case EVc_PEPWADJ:
      if (SlewCal != NULL)
         return (SlewCal->GetData(tchan));
      else
         return(SysData.EVc_GetData(datatype, tchan));
      case EVc_PECRFADJ:  //PECHV Rise/Fall calibration
      if (SlewCal != NULL)
         return (SlewCal->GetData(tchan));
      else
         return(SysData.EVc_GetData(datatype, tchan));
      case EVc_Default_RTD_Int: return (TCalPrims.GetDefaultRTD_Int(tchan));
      case EVc_DiffDriveRF_Cal:  //PECHS / PECFX2 differential drive calibration
      if (DriveCal != NULL)
         return(DriveCal->GetData(datatype, tchan));
      else
         return (FocData.EVc_GetData(datatype, tchan));
      default:
      printf("***UNSUPPORTED GetData type of %d! GetData(EVc_TCalIntData,  int32)\n", datatype);
      return(TR_NO_INT);
   }
}


//StuffData function for S/N and board-level PS capture values
void EVc_TCalDataClass::
StuffData(EVc_TCalIntData datatype, int32 tchan, int32 inval)
{
   switch (datatype)
   {
      case EVc_PinToCal:
      case EVc_FailBucket:
      case EVc_DiffPin:
      case EVc_BoardToCal:
      PinAttrs.StuffData(datatype, tchan, inval);
      break;
      case EVc_File_PEC_SN:
      case EVc_File_BoardType:
      SysData.EVc_StuffData(datatype, tchan, inval);
      FocData.EVc_StuffData(datatype, tchan, inval);
      break;
      case EVc_VCO_CT:
      case EVc_VCO:
      SysData.EVc_StuffBoardInfo(datatype, tchan, inval);
      break;
      case EVc_CalValid:
      case EVc_PEIBal:
      case EVc_PEPWADJ:
      SysData.EVc_StuffData(datatype, tchan, inval);
      break;
      case EVc_DeclaredPin:
      PinAttrs.StuffData(datatype, tchan, inval);
      case EVc_PECRFADJ:
      SysData.EVc_StuffData(datatype, tchan, inval);
      break;
      case EVc_DiffDriveRF_Cal:
      FocData.EVc_StuffData(datatype, tchan, inval);
      break;
      default: printf("***UNSUPPORTED StuffData type of %d! StuffData(EVc_TCalIntData, int32, int32)\n", datatype);
   }
}


// ==================================================================================


//GetData function for length, RTD, and WFC values
double EVc_TCalDataClass::
GetData(EVc_TCalFltData datatype, int32 tchan, boolean useFileData)
{
   switch (datatype)
   {
      case EVc_DUT_Length:
      //If we're running focus cal then return the value DCL->Pogo length
      //stored in the file.
      if ((CalType() == EVf_FocusCal) || (CalType() == EVf_FixtureCal))
         return (SysData.EVc_GetLength(datatype, tchan));

      if ((LB_Len == NULL) || useFileData)
         return (SysData.EVc_GetLength(datatype, tchan));
      else
         return(LB_Len->GetData(tchan));

      case EVc_TP_LengthOffset:
      case EVc_TP_Length:
      if ((TP_Len == NULL) || useFileData)
         return (SysData.EVc_GetLength(datatype, tchan));
      else
         return(TP_Len->GetData(datatype, tchan));

      case EVc_DUT_FocusLength:
      if (LB_Len != NULL)
         return(LB_Len->GetData(tchan));
      else
         return (FocData.EVc_GetData(datatype, tchan));
      case EVc_WFCaptHigh:
      case EVc_WFCaptLow:
      if (CompCal != NULL)
         return(CompCal->GetData(datatype, tchan));
      else
         return (FocData.EVc_GetData(datatype, tchan));
      case EVc_RTD:
      return (FocData.EVc_GetData(datatype, tchan));
      case EVc_RTD_Norm:
      return(rtd_norm[tchan]);
      case EVc_RTD_Diag:
      return(rtd_diag[tchan]);
      case EVc_GroupOffset:
      if (GroupOff != NULL)
         return(GroupOff->GetData(tchan));
      else
         return(group_offsets[tchan]);
      case EVc_Default_RTD_Flt: return (TCalPrims.GetDefaultRTD_Flt(tchan));

      default:
      printf("***UNSUPPORTED GetData type of %d! GetData(EVc_TCalFltData, int32)\n", datatype);
      return(TR_NO_FLOAT);
   }
}


//StuffData function for length, RTD, and WFC values
void EVc_TCalDataClass::
StuffData(EVc_TCalFltData datatype, int32 tchan, double inval)
{
   switch (datatype)
   {
      case EVc_DUT_Length:
      case EVc_TP_LengthOffset:
      case EVc_TP_Length:
      SysData.EVc_StuffLength(datatype, tchan, inval);
      break;
      case EVc_DUT_FocusLength:
      case EVc_RTD:
      case EVc_WFCaptHigh:
      case EVc_WFCaptLow:
      FocData.EVc_StuffData(datatype, tchan, inval);
      break;
      case EVc_RTD_Norm:
      rtd_norm[tchan] = inval;
      break;
      case EVc_RTD_Diag:
      rtd_diag[tchan] = inval;
      break;
      case EVc_GroupOffset:
      if (GroupOff != NULL)
         GroupOff->StuffData(tchan, inval);
      else
         group_offsets[tchan] = inval;
      break;

      default: printf("***UNSUPPORTED StuffData type of %d! StuffData(EVc_TCalFltData, int32, double)\n", datatype);
   }
}


// ==================================================================================


//GetData function for marker data
double EVc_TCalDataClass::
GetData(EVc_MarkerData datatype, int32 tchan, int32 mkrnum, int32 datanum)
{
   switch (datatype)
   {
      case EVc_DriveSearch:
      case EVc_DriveMuxSearch:
      if (DriveCal != NULL)
         return(DriveCal->GetData(datatype, tchan, mkrnum, datanum));
      else
         return (SysData.EVc_GetSearch(datatype, tchan, mkrnum, datanum));
      case EVc_CompSearch:
      case EVc_CompMuxSearch:
      case EVc_CompSearchZRTD:
      case EVc_CompMuxSearchZRTD:
      if (CompCal != NULL)
         return(CompCal->GetData(datatype, tchan, mkrnum, datanum));
      else
         return (SysData.EVc_GetSearch(datatype, tchan, mkrnum, datanum));
      case EVc_DriveCal:
      case EVc_CompCal:
      case EVc_CompCalZRTD:
      return (FocData.EVc_GetOffset(datatype, tchan, mkrnum, datanum));
      default:
      printf("***UNSUPPORTED GetData type!\n");
      return(TR_NO_FLOAT);
   }
}


//StuffData function for marker data
void EVc_TCalDataClass::
StuffData(EVc_MarkerData datatype, int32 tchan, int32 mkrnum, int32 datanum, double inval)
{
   switch (datatype)
   {
      case EVc_DriveSearch:
      case EVc_DriveMuxSearch:
      case EVc_CompSearch:
      case EVc_CompMuxSearch:
      case EVc_CompSearchZRTD:
      case EVc_CompMuxSearchZRTD:
      SysData.EVc_StuffSearch(datatype, tchan, mkrnum, datanum, inval);
      break;
      case EVc_DriveCal:
      case EVc_CompCal:
      case EVc_CompCalZRTD:
      FocData.EVc_StuffOffset(datatype, tchan, mkrnum, datanum, inval);
      break;
      default: printf("***UNSUPPORTED StuffData type!\n");
   }
}


// ==================================================================================
// ==================================================================================
// ==================================================================================

void EVc_TCalDataClass::
EVc_CalAction(EVc_TimeCalActions cal_act)
{
   switch (cal_act)
   {
      case EVc_Normalize:
      //First stage normalize - done before group offset cal is run
              //diag_file, use_group_offsets, load_from_file, use_mux
      Normalize(FALSE,     FALSE,             FALSE,          FALSE);
      break;
      case EVc_NormalizeDiag:
      Normalize(TRUE, TRUE, FALSE, FALSE);  //Create normal diagnostic file
      break;
      case EVc_NormalizeDiagMux:
      Normalize(TRUE, TRUE, FALSE, TRUE);  //Create MUX diagnostic file
      break;
      case EVc_NormalizeGroup:
      //Second stage normalize - done after group offset cal is run
      {
	  bool diag_focus_cal = (CalType() == EVf_FocusCal_DCV);
//	                        (EV_CURTP->IsDiagProg() == EV_DIAG_PROG &&
//				 ((CalType() == EVf_FocusCal) || (CalType() == EVf_FixtureCal)));
         if (diag_focus_cal/* && (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)*/)
             DLOG->DLOGflt.dlog_printf ("Focus cal called from a diagnostic program, will normalize accurate to the DCL.\n");
         Normalize(diag_focus_cal, TRUE, FALSE, FALSE);
      }
      break;
      case EVc_NormalizeFocusFile:
      //Normalize focus cal file, i.e. recalculate compare cal factors only
      Normalize(FALSE, TRUE, TRUE, FALSE);
      break;
      case EVc_DisplayTables:
      DisplayTables();
      break;
      case EVc_DumpCharInfo:
      DumpCharInfo();
      break;
      case EVc_StuffBFT:
      StuffBFT();
      break;
//      case EVc_GatherSysInfo:
//      GatherSysInfo();
//      break;
      case EVc_UploadPinRTD:
      InitPinRTD(TRUE);
      break;
      case EVc_InitPinRTD:
      InitPinRTD(FALSE);
      break;
      case EVc_UploadCalData:
      UploadCalData();
      break;
      case EVc_UploadCtmuLB_Offsets:
      UploadCtmuLB_Offsets();
      break;
      default:
      printf("***EVc_TCalDataClass::EVc_CalAction  Unsupported EVc_TimeCalActions  %d\n", cal_act);
      break;
   }
}  //EVc_TCalDataClass::EVc_CalAction


boolean EVc_TCalDataClass::
EVc_CalAction(EVc_CalFileActions cal_act)
{
   switch (cal_act)
   {
      case EVc_ChequeStdFiles:
      return(ChequeStdFiles());
      case EVc_LoadStandardCalFile:
      return(LoadCalFile());
      case EVc_LoadDiagCalFile:
      return(LoadCalFile(EVc_Diag_STD_Cal));
      case EVc_LoadDiagMuxCalFile:
      return(LoadCalFile(EVc_Diag_MUX_Cal));
      case EVc_ReadSysInfoFile:
      return(ReadSysInfoFile());
      case EVc_WriteSysInfoFile:
      return(WriteSysInfoFile());
      case EVc_ReadUserFocusFile:
      return(ReadUserFocusFile());
      case EVc_SaveDiagCalFactors:
      return(SaveCalFactors(EVc_Diag_STD_Cal));
      case EVc_SaveDiagMuxCalFactors:
      return(SaveCalFactors(EVc_Diag_MUX_Cal));
      case EVc_SaveStdCalFactors:
      return(SaveCalFactors(EVc_STD_Cal));
      case EVc_SaveFocusCalFactors:
      return(SaveCalFactors(EVc_Focus_Cal));
      case EVc_SaveFocusCalDcvFactors:
      return(SaveCalFactors(EVc_Focus_Cal_DCV));
      case EVc_CheckBoards:
      return(CheckBoards());
//      case EVc_CheckPinGroups:
//      return(CheckPinGroups());
      default:
      printf("***EVc_TCalDataClass::EVc_CalAction  Unsupported EVc_CalFileActions  %d\n", cal_act);
      return(FALSE);
   }
}  //EVc_TCalDataClass::EVc_CalAction


// ==================================================================================
// ==================================================================================
// ==================================================================================

boolean EVc_TCalDataClass::
WriteSysInfoFile()
{
   return (SysData.EVc_WriteInfoFile());
}


//Opens file usr/local/envision/sys_info_thx for reading.
//If the open is suscessful, load the file's contents into the SysInfo strcture.
//Load the PSCapture struct and if FocusCal then load the time-search arrays.

boolean EVc_TCalDataClass::
ReadSysInfoFile()
{
   TR_DEBUG0(TIMING_CAL, BIT_2, FALSE, "Enter -- TimeCal::ReadSysInfoFile");
   boolean retval = TRUE;  //Assume OK
   boolean fileok = TRUE;
   boolean pinStat = TRUE;
   boolean invalidPin = FALSE;

   if (SysData.EVc_ReadInfoFile((Time_Cal_Type)GetData(EVc_CalType)))
   {
      if (SysData.FileRev() != EVc_TIMECAL_FILE_REV)
      {
         if ((CalType() == EVf_FocusCal) || (CalType() == EVf_FixtureCal))
            printf("***ERROR***  ");
         else
            printf("***Attention***  ");
         printf("The system information file has incorrect revision! -- Found %3.1f,  Expected %3.1f\n",
                SysData.FileRev(), EVc_TIMECAL_FILE_REV);
         if ((CalType() == EVf_FocusCal) || (CalType() == EVf_FixtureCal))
            retval = FALSE;
         fileok = FALSE;
      }
      for (int32 channel = 0; channel < PINS_PER_TPA; channel++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

         pinStat = SysData.EVc_GetData(EVc_CalValid, channel);
         if (((CalType() == EVf_FocusCal) || (CalType() == EVf_FixtureCal) || (CalType() == EVf_FocusCal_DCV))
             && PinToCal(channel) && (!pinStat))
         {
            printf("-F- Channel %d failed standard cal\n", channel);
            invalidPin = TRUE;
         }

         PinAttrs.StuffData(EVc_CalValid, channel, pinStat);
      }
   }
   else
   {
      fileok = FALSE;
      retval = FALSE;
   }

   if (!fileok)
   {
      TCalPrims.EVc_SetErrStr("Read of SYSTEM calibration file FAILED!");

      for (int32 channel = 0; channel < PINS_PER_TPA; channel++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

         PinAttrs.StuffData(EVc_FailBucket, channel, SysData.EVc_GetData(EVc_CalValid, channel));

      }  //Pin loop
   }  //File NOT OK
   else if (invalidPin)
   {
      printf("Focus cal found one or more pins that failed standard cal!\n");
      retval = FALSE;
   }

   TR_DEBUG0(TIMING_CAL, BIT_2, FALSE, "Exit -- TimeCal::ReadSysInfoFile");
   return(retval);
}  // EVc_TCalDataClass::ReadSysInfoFile()


static boolean CompareTimeStamps(time_t focus, time_t sys)
{
   /* Return values:
    *
    *  0 (FALSE) - focus file postdates the sys file {good}
    *  1 (TRUE)  - focus file predates the sys file  {bad}
    */
   if (focus >= sys)
       return(FALSE);
   //otherwise
   return(TRUE);
}


boolean EVc_TCalDataClass::
ReadUserFocusFile()
{
  TR_DEBUG0(TIMING_CAL, BIT_2, FALSE, "Enter -- TimeCal::ReadUserFocusFile");

  boolean retval = FocData.EVc_ReadFocusFile();

  if (retval)
  {
//    LoadFocusValues();  //load data structure from timing_th1 file

//     if (SysInfo.FileRev() < EVc_TIMECAL_FILE_REV)
//         {
//         printf("###WARNING###  ###WARNING###  ###WARNING###  ###WARNING###  ###WARNING###  ###WARNING###  \n\n");
//         printf("###WARNING###  The System Calibration file is not at the latest revision!\n\t\tRunning Standard Calibration is recommended.\n");
//         printf("\n###WARNING###  ###WARNING###  ###WARNING###  ###WARNING###  ###WARNING###  ###WARNING###  \n\n");

//         ErrStr->Set("***WARNING*** The System Calibration file is not at the latest revision!");

//         retval = FALSE;
//         }

//     else
     if ((FocData.FileRev() < EVc_FOCUSCAL_FILE_REV) &&
         ((CalType() == EVf_FocusCal) || (CalType() == EVf_FixtureCal)))

     {
        printf("\n***ERROR***  The Focus Calibration file, %s, is not at the latest revision!\n", EV_NS(FocData.CalName()));
        printf("***ERROR***  Running Focus Calibration is recommended for this calibration object!\n\n");

        TCalPrims.EVc_SetErrStrF("%s %s %s\n","The Focus Calibration file", EV_NS(FocData.CalName()), "is not at the latest revision!");

        retval = FALSE;
     }

    if (CompareTimeStamps(FocData.TimeStamp(), SysData.TimeStamp()))//(baddate)
    {
       printf("###WARNING###  ###WARNING###  ###WARNING###  ###WARNING###  ###WARNING###  ###WARNING###  \n\n");
       printf("###WARNING###  Calibration file %s has been loaded, but the calibration factors in this cal table may be invalid!\n", EV_NS(FocData.CalName()));
       printf("\n###WARNING###  ###WARNING###  ###WARNING###  ###WARNING###  ###WARNING###  ###WARNING###  \n\n");

       TCalPrims.EVc_SetErrStrF("%s, %s, %s\n","***WARNING*** Focus Calibration file", EV_NS(FocData.CalName()), "predates the current System Calibration file!");

       retval = FALSE;
    }
  }
  else
     TCalPrims.EVc_SetErrStrF("%s %s %s\n","***ERROR*** Calibration file", EV_NS(FocData.CalName()),"has not been loaded!");
       //printf("***ERROR*** Calibration file %s has not been loaded!\n", EV_NS(FocusInfo.CalName()));

  //Update timestamp in file info
  if ((CalType() != EVf_FocusCal) || (CalType() == EVf_FixtureCal))
     SysData.DateTime(DateTime());
  FocData.DateTime(DateTime());

  TR_DEBUG0(TIMING_CAL, BIT_2, FALSE, "Exit -- TimeCal::ReadUserFocusFile");

  return(retval);
}  //EVc_TCalDataClass::ReadUserFocusFile()


static void PrintFileWarn(char *fname)
{
   printf("###WARNING###  ###WARNING###  ###WARNING###  ###WARNING###  ###WARNING###  ###WARNING###  \n\n");
   printf("###WARNING###  Calibration data CANNOT BE SAVED to %s due to file I/O problems!!!!!\n", EV_NS(fname));
   printf("###WARNING###  You have elected to OVERRIDE this failure and continue with calibration!!!!\n");
   printf("\n###WARNING###  ###WARNING###  ###WARNING###  ###WARNING###  ###WARNING###  ###WARNING###  \n\n");
}


static void FileSaveAdvise(const char *badname)
{
    printf("**ERROR** Failed to write new calfile to %s\n", EV_NS(badname));
    printf("Suggestions - 1) Get owner of file %s to chmod 666 %s or;\n", EV_NS(badname), EV_NS(badname));
    printf("              2) mv %s %s.owner and recalibrate\n", EV_NS(badname), EV_NS(badname));
}


//This function will save all calibration factors to files.  These factors will be transmitted down to
//the TPA to be used for marker offsets.

boolean EVc_TCalDataClass::
SaveCalFactors(evK_CalFileType file_type, const char *user_filename)
{
    boolean retval = TRUE;  //return value of function.
    char filepath[256];
    memset(filepath, char(0), sizeof(filepath));

    if (diagUseHW() || TR_DEBUG(TIMING_CAL, BIT_31, FALSE))
    {
       //if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
          printf("\nWriting new cal factors to disk. \n");

	switch (file_type)
	{
          case EVc_STD_Cal:  //Cal factors with loadboard offsets added in
           //__FIX_ME__  Replace olde th1
           sprintf(filepath, "timing_th1");
           break;

          case EVc_Diag_STD_Cal:
           sprintf(filepath, "diag_STD_th1");
           break;

          case EVc_Diag_MUX_Cal:
           sprintf(filepath, "diag_MUX_th1");
           break;

          case EVc_Focus_Cal:  //Focus cal tables already have a name, so no need to re-write it
          case EVc_Focus_Cal_DCV:
           break;

          default:
	    printf("SaveCalFactors -- Unknown Cal file type!\n");
	    retval = FALSE;  //if unknown, dont try to save any files.
	}

	if (retval)
	{
	    if (file_type == EVc_Focus_Cal)
            {
               if (FocData.EVc_WriteFocusFile(FALSE))
               {
                   DLOG->DLOGflt.dlog_printf("New FOCUS Cal Table written to %s\n", EV_NS(FocData.CalName()));
               }
               else
               {
                  retval = FALSE;
                  FileSaveAdvise(user_filename);
               }
            }
	    else  //STD_Cal or Diag_xxx_Cal
	    {   //writes new cal factors to disk, if problem, returns 1
                //this uses evK_save_std_cal and ONLY saves an image the size of EVk_timing_full_cal_t
		if (file_type != EVc_Focus_Cal_DCV)
		    FocData.CalName(filepath);

                if (FocData.EVc_WriteFocusFile(FALSE, file_type))
		{
		    if (file_type == EVc_Focus_Cal_DCV)
			printf("\nNew FOCUS Cal Table written to %s\n\n", EV_NS(FocData.CalName()));
		    else
			printf("New Cal Table written to %s\n", EV_NS(filepath));
		}
	    }  //Standard Cal
	}  //if retval
    }  //if diagUseHW()

    return(retval);
}  //SaveCalFactors


boolean EVc_TCalDataClass::
LoadCalFile(evK_CalFileType file_type)
{
    boolean retval = TRUE;

    if (diagUseHW())  //force to pass in simulate
    {
       if (file_type == EVc_Diag_STD_Cal)
       {
          if (evK_diskload_std_cal(EVk_TIMING_KEY, 0, "diag_STD"))
          {   // load cal factors from disk to TPA
             printf("***ERROR*** LoadCalFile - Failed to load cal factors to the TPA!!! \n");
             retval = FALSE;
          }
       }
       else
       {
          if (evK_diskload_std_cal(EVk_TIMING_KEY, 01, "timing"))
          {   // load cal factors from disk to TPA
             printf("***ERROR*** LoadCalFile - Failed to load cal factors to the TPA!!! \n");
             retval = FALSE;
          }
       }
    }  //if diagUseHW()
    return(retval);
}  //LoadCalFile


boolean EVc_TCalDataClass::
ChequeFile(evK_CalFileType filetype, const char *fname)
{
    char file_name[512] = "";
    char file_path[1024] = "";
    boolean retval = TRUE;

    snprintf(file_path, 1024, "%s/", EV_NS(getenv(EVk_cal_path)));

    int masksave = umask(0111);

    switch (filetype)
    {
       case EVc_SysInfo:
       strcpy(file_name, "sys_cal_th1");
       break;
       case EVc_STD_Cal:
       strcpy(file_name, "timing_th1");
       break;
       case EVc_Diag_STD_Cal:
       strcpy(file_name, "diag_STD_th1");
       break;
       case EVc_Diag_MUX_Cal:
       strcpy(file_name, "diag_MUX_th1");
       break;
       case EVc_Focus_Cal:
       strcpy(file_name, EV_NS(fname));
       break;
    }

    //First, try to open file without create option
    int32 fd = open(strcat( file_path, file_name ), O_WRONLY);

    if (fd == -1)
       fd = open(file_path, O_CREAT | O_WRONLY, 0666 );  //Try again, this time with create.

    if (fd == -1)
    {
       char datastr[1024];
       memset(datastr, (char)0, sizeof(datastr));

       if (filetype == EVc_SysInfo)
       {
          snprintf (datastr, 990, "\n***ERROR*** Cannot open SYSTEM information file %s", EV_NS(file_path));
       }
       else
          snprintf (datastr, 990, "\n***ERROR*** Cannot open timing cal file %s", EV_NS(file_path));

       strncat (datastr, "\n\nDo you wish to continue???\n", 34);

       retval = boolean(tr_error_handler (ERR_YES_NO, TIMING_CAL, ERR_TR, "!ERROR_1_STR", 0, NULL, -1, EV_NS(datastr)));
       if (retval)
          PrintFileWarn(file_path);
       else
          printf("**ERROR** Timing calibration failed due to the inability to open file %s\n", EV_NS(file_path));
    }
    else
    {
       close(fd);
       retval = TRUE;
    }

    return(retval);
}

boolean EVc_TCalDataClass::
EVc_ChequeFocusFile(const char *fname)
{
   return(ChequeFile(EVc_Focus_Cal, fname));
}

void EVc_TCalDataClass::
udateFCalFileName(const char *fname)
{
    FocData.CalName(fname);
}

boolean EVc_TCalDataClass::
ChequeStdFiles()
{
   if (!(ChequeFile(EVc_STD_Cal) &&
        ChequeFile(EVc_Diag_STD_Cal) &&
        ChequeFile(EVc_Diag_MUX_Cal) &&
        ChequeFile(EVc_SysInfo)))
      return FALSE;
   else
      return TRUE;
}

void EVc_TCalDataClass::
DumpCharInfo()
{
}  //DumpCharInfo()

void EVc_TCalDataClass::
DisplayTables()
{
}


//UploadCalData - This function uploads the data from the various cal modules
//into the cal file data structures in preperation for the data being saved to
//to the cal files.
void EVc_TCalDataClass::
UploadCalData()
{
   int32 channel = 0, marker_num = 0, marker_mode;
   int32 brdval = 0;
//   boolean usepin;

   TR_DEBUG0(TIMING_CAL, BIT_0, FALSE, "Enter -- EVc_TCalDataClass::UploadCalData");

   for (channel = 0; channel < PINS_PER_TPA; channel++)
   {
//      if (CalType() == EVf_FocusCal)
//         usepin = (PinToCal(channel) && CalValid(channel));  //If focus cal, normalize all pins specified by the user.
//      else
//         usepin = PinToCal(channel);
//      if (usepin)
      {
         StuffData(EVc_CalValid, channel, GetData(EVc_CalValid, channel));
         StuffData(EVc_TP_LengthOffset, channel, GetData(EVc_TP_LengthOffset, channel));
         StuffData(EVc_TP_Length, channel, GetData(EVc_TP_Length, channel));
         //Stuff length data into standard cal file
         StuffData(EVc_DUT_Length, channel, GetData(EVc_DUT_Length, channel));
         //Stuff length data into focus cal file
         StuffData(EVc_DUT_FocusLength, channel, GetData(EVc_DUT_FocusLength, channel));

         if (GetData(EVc_TesterType) == EVX_FX1)
         {
            if ((channel % 16) == 0)
               StuffData(EVc_VCO_CT, channel, GetData(EVc_VCO_CT, channel));
            if ((channel % 4) == 0)
               StuffData(EVc_VCO, channel, GetData(EVc_VCO, channel));
            if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFXHV)
               StuffData(EVc_PECRFADJ, channel, GetData(EVc_PECRFADJ, channel));
         }

         for (marker_num = 0; marker_num < EVc_MAX_TG_DRIVE_MARKERS; marker_num++)
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return;

            for (marker_mode = 0; marker_mode < EVc_MAX_DRIVE_SEARCH_INDEX; marker_mode++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return;

               StuffData(EVc_DriveSearch, channel, marker_num, marker_mode, GetData(EVc_DriveSearch, channel, marker_num, marker_mode));
               if ((channel % 2) != 0)
                  StuffData(EVc_DriveMuxSearch, channel, marker_num, marker_mode, GetData(EVc_DriveMuxSearch, channel, marker_num, marker_mode));
            }
         }

         for (marker_num = 0; marker_num < EVc_MAX_TG_COMP_MARKERS; marker_num++)
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return;

            for (marker_mode = 0; marker_mode < EVc_MAX_COMP_SEARCH_INDEX; marker_mode++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return;
               StuffData(EVc_CompSearch, channel, marker_num, marker_mode, GetData(EVc_CompSearch, channel, marker_num, marker_mode));
               if ((channel % 2) != 0)
                  StuffData(EVc_CompMuxSearch, channel, marker_num, marker_mode, GetData(EVc_CompMuxSearch, channel, marker_num, marker_mode));
            }
         }
         StuffData(EVc_WFCaptHigh, channel, GetData(EVc_WFCaptHigh, channel));
         StuffData(EVc_WFCaptLow, channel, GetData(EVc_WFCaptLow, channel));
      }  //if (usepin)
   }
   TR_DEBUG0(TIMING_CAL, BIT_0, FALSE, "Exit -- EVc_TCalDataClass::UploadCalData");
}

//Begin member functions associated with Normalize
//===========================================================================

void EVc_TCalDataClass::
FindMaxLB()
{
   int32 channel;
   boolean usepin;

   for (channel = 0; channel < PINS_PER_TPA; channel++)
   {
      if ((CalType() == EVf_FocusCal) || (CalType() == EVf_FixtureCal))
      {
         usepin = (PinToCal(channel) && CalValid(channel));  //If focus cal, normalize all pins specified by the user.
         int even_chan = channel - (channel % 2), odd_chan = even_chan + 1;
         //If other pin in pair is differential, and the even_pin isn't MUX
         //don't use this pin as it doesn't have search values.
         if ((((channel % 2) == 0) && DiffPin(odd_chan) && !MuxPin(even_chan)) ||
             (((channel % 2) == 1) && DiffPin(even_chan) && !MuxPin(even_chan)))
            usepin = FALSE;
      }
      else
         usepin = CalValid(channel);  //If std cal, normalize all pins marked as valid.

      if (usepin)
      {
         if (GetData(EVc_DUT_Length, channel) > MaxLB_Length())  //Check to see if pin is the new Max_LB_Offset
            MaxLB_Length(GetData(EVc_DUT_Length, channel));
      }
   }
}

void EVc_TCalDataClass::
ReadGroupOffsetFile()
{
   static const int32 LOCBUFSIZE = 256;
   char iinline[1024] = "";
   char rg_name[128]  = "";
   double offset = 0.0;
   int32 grpnum = 0/*, Num = 0*/;
   char *line_ptr=NULL;

   VFile input(256, "TimeCal::Normalize");

   if (input.fileopen("group_offsets", 1))
   {
      while ((line_ptr = fgets(iinline, 1024, input.file)) != NULL)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return;

         grpnum = 0;    //Initialize to known value every time in case of bad scanf.
         offset = 0.0;  //Ditto.
         rg_name[0] = 0;

         if (iinline[0] == 'G')
         {
            /*Num =*/ sscanf(iinline,"%254s %d %lfnS", (char*) &rg_name, &grpnum, &offset);
            if (strcmp(rg_name, "Group") == 0)
            {
               StuffData(EVc_GroupOffset, grpnum, offset * 1e-9);
               TR_DEBUG3(TIMING_CAL, BIT_0, FALSE, "Group offset for channels %3d -> %3d = %10.5fnS", grpnum * 16, (grpnum * 16) + 15, GetData(EVc_GroupOffset, grpnum) * 1e9);
            }
         }
      }
   }
}  //EVc_TCalDataClass::ReadGroupOffsetFile();


//This function makes the translation between two enums
static int32 GetCompDat(int marker_num, int mode_num, char *compName = NULL)
{
   if (compName != NULL)
   {
      switch(mode_num)
      {
         case EVc_COMP_ES_LOW_SEARCH:   strcpy(compName, "ES Low");   break;
         case EVc_COMP_ES_LOWI_SEARCH:  strcpy(compName, "ES LowI");  break;
         case EVc_COMP_ES_HIGH_SEARCH:  strcpy(compName, "ES High");  break;
         case EVc_COMP_ES_HIGHI_SEARCH: strcpy(compName, "ES HighI"); break;
         case EVc_COMP_WIN_LOW_SEARCH:
            if ((marker_num == EVc_CT1) || (marker_num == EVc_CT3))
               strcpy(compName, "OW High");
            else
               strcpy(compName, "CW High");
            break;
         case EVc_COMP_WIN_HIGH_SEARCH:
            if ((marker_num == EVc_CT1) || (marker_num == EVc_CT3))
               strcpy(compName, "OW Low");
            else
               strcpy(compName, "CW Low");
            break;
      }
   }

   if ((marker_num == EVc_CT1) || (marker_num == EVc_CT3))
      switch(mode_num)
      {
         case EVc_COMP_ES_LOW_SEARCH:   return(EVc_COMP_ES1_LOW_DATA);
         case EVc_COMP_ES_LOWI_SEARCH:  return(EVc_COMP_ES1_LOWI_DATA);
         case EVc_COMP_ES_HIGH_SEARCH:  return(EVc_COMP_ES1_HIGH_DATA);
         case EVc_COMP_ES_HIGHI_SEARCH: return(EVc_COMP_ES1_HIGHI_DATA);
         case EVc_COMP_WIN_LOW_SEARCH:  return(EVc_COMP_OW_LOW_DATA);
         case EVc_COMP_WIN_HIGH_SEARCH: return(EVc_COMP_OW_HIGH_DATA);
      }
   else
      switch(mode_num)
      {
         case EVc_COMP_ES_LOW_SEARCH:  return(EVc_COMP_ES2_LOW_DATA);
         case EVc_COMP_ES_LOWI_SEARCH:  return(EVc_COMP_ES2_LOWI_DATA);
         case EVc_COMP_ES_HIGH_SEARCH: return(EVc_COMP_ES2_HIGH_DATA);
         case EVc_COMP_ES_HIGHI_SEARCH: return(EVc_COMP_ES2_HIGHI_DATA);
         case EVc_COMP_WIN_LOW_SEARCH:   return(EVc_COMP_CW_LOW_DATA);
         case EVc_COMP_WIN_HIGH_SEARCH:  return(EVc_COMP_CW_HIGH_DATA);
      }

   return 0;
}


double EVc_TCalDataClass::
GetSearchValue(EVc_MarkerData mkrdat, int32 inchan, int32 mkrnum, int32 modenum)
{
   double io_rval, io_fval;
   switch (mkrdat)
   {
      case EVc_DriveSearch:
      case EVc_DriveMuxSearch:
      {
         switch (modenum)
         {
            case EVc_DRIVE_RISE_DATA:
            return(GetData(mkrdat, inchan, mkrnum, EVc_DRIVE_RISE_SEARCH));

            case EVc_DRIVE_FALL_DATA:
            return(GetData(mkrdat, inchan, mkrnum, EVc_DRIVE_FALL_SEARCH));

            case EVc_DRIVE_ON_DATA:
            io_rval = GetData(mkrdat, inchan, mkrnum, EVc_DRIVE_ON_RISE_SEARCH);
            io_fval = GetData(mkrdat, inchan, mkrnum, EVc_DRIVE_ON_FALL_SEARCH);
            return(EVc_find_average(io_rval, io_fval));

            case EVc_DRIVE_OFF_DATA:
            io_rval = GetData(mkrdat, inchan, mkrnum, EVc_DRIVE_OFF_RISE_SEARCH);
            io_fval = GetData(mkrdat, inchan, mkrnum, EVc_DRIVE_OFF_FALL_SEARCH);
            return(EVc_find_average(io_rval, io_fval));
         }
      }
      case EVc_CompSearch:
      case EVc_CompMuxSearch:
      return(GetData(mkrdat, inchan, mkrnum, modenum));
      default: return(TR_NO_FLOAT);
   }
}


void EVc_TCalDataClass::
DisplayCal(EVc_MarkerData mkrdat, int32 inchan, int32 mkrnum, int32 modenum, boolean load_file, boolean initial_val)
{
   double calval = GetData(EVc_DriveCal, inchan, mkrnum, modenum) * 1e9;
   int truemkr = mkrnum + 1;
   switch (modenum)
   {
      case EVc_DRIVE_RISE_DATA:
      if (load_file)
            printf("Channel %d  T%d Drive RISE = %f\n",
                   inchan, truemkr, calval);
      else
      {
         if (initial_val)
            printf("Channel %d  T%d Drive RISE -- Search = %f, initial offset = %f\n",
                   inchan, truemkr,
                   GetData(mkrdat, inchan, mkrnum, EVc_DRIVE_RISE_SEARCH) * 1e9,
                   calval);
         else
            printf("Channel %d  T%d Drive RISE  normalized offset = %f\n",
                   inchan, truemkr, calval);
      }
      break;
      case EVc_DRIVE_FALL_DATA:
      if (load_file)
         printf("Channel %d  T%d Drive FALL = %f\n",
                inchan, truemkr, calval);
      else
      {
         if (initial_val)
            printf("Channel %d  T%d Drive FALL -- Search  = %f, initial offset = %f\n",
                   inchan, truemkr,
                   GetData(mkrdat, inchan, mkrnum, EVc_DRIVE_FALL_SEARCH) * 1e9, calval);
         else
            printf("Channel %d  T%d Drive FALL  normalized offset = %f\n",
                   inchan, truemkr, calval);
      }
      break;
      case EVc_DRIVE_ON_DATA:
      if (load_file)
         printf("Channel %d  T%d Drive ON   = %f\n",
                inchan, truemkr, calval);
      else
      {
         if (initial_val)
            printf("Channel %d  T%d Drive ON - Rise Search = %f, Fall Search = %f, initial offset (RISE/FALL Average) = %f\n",
                   inchan, truemkr,
                   GetData(mkrdat, inchan, mkrnum, EVc_DRIVE_ON_RISE_SEARCH) * 1e9,
                   GetData(mkrdat, inchan, mkrnum, EVc_DRIVE_ON_FALL_SEARCH) * 1e9,
                   calval);
         else
            printf("Channel %d  T%d Drive ON   normalized offset (RISE/FALL Average) = %f\n",
                   inchan, truemkr, calval);

      }
      break;
      case EVc_DRIVE_OFF_DATA:
      if (load_file)
         printf("Channel %d  T%d Drive OFF  = %f",
                inchan, truemkr, calval);
      else
      {
         if (initial_val)
            printf("Channel %d  T%d Drive OFF -- Rise Search = %f, Fall Search = %f, initial offset (RISE/FALL Average) = %f\n",
                   inchan, truemkr,
                   GetData(mkrdat, inchan, mkrnum, EVc_DRIVE_OFF_RISE_SEARCH) * 1e9,
                   GetData(mkrdat, inchan, mkrnum, EVc_DRIVE_OFF_FALL_SEARCH) * 1e9,
                   calval);
         else
            printf("Channel %d  T%d Drive OFF   normalized offset (RISE/FALL Average) = %f\n",
                   inchan, truemkr, calval);
      }
      break;
   }  //switch (modenum)
}  //EVc_TCalDataClass::DisplayCal


void EVc_TCalDataClass::
CheckGlobalMinMax(int32 inchan, double inval, boolean first_val,
                  double &min_val, int32 &min_val_chan,
                  double &max_val, int32 &max_val_chan)
{
   if (first_val && (inval != TR_NO_FLOAT))
   {
      min_val = inval;
      max_val = inval;
      min_val_chan = inchan;
      max_val_chan = inchan;
   }
   else
   {
      if (min_val > inval)
      {
         min_val = inval;
         min_val_chan = inchan;
      }

      if (max_val < inval)
      {
         max_val = inval;
         max_val_chan = inchan;
      }
   }
}  //EVc_TCalDataClass::CheckGlobalMinMax


double EVc_TCalDataClass::
GetDUT_Length(EVc_MarkerData mkrdat, int32 inchan, boolean diags, boolean all_mux)
{
   int32 lenchan;
   if (diags)
      return (0.0);
   else
   {
      if (mkrdat) ; //Shut up compiler.
      //If odd channel & even is MUX or if we are creating the diag mux mode cal file
      if (((inchan % 2) != 0) && (MuxPin(inchan - 1) || all_mux))
         //Since we are using the EVEN channel comparator to calibrate the
         //ODD driver, use the EVEN channel DUT_length.
         lenchan = inchan - 1;
      else
         lenchan = inchan;

      if ((CalType() == EVf_FocusCal) || (CalType() == EVf_FixtureCal))
         return (GetData(EVc_DUT_FocusLength, lenchan));
      else
         return (GetData(EVc_DUT_Length, lenchan));
   }
}  //EVc_TCalDataClass::GetDUT_Length


double EVc_TCalDataClass::
MinimumSearchValue() { return(minimum_search_value); }

void EVc_TCalDataClass::
MinimumSearchValue(double inval) { minimum_search_value = inval; }

double EVc_TCalDataClass::
MaxLB_Length() { return(maximum_LB_length); }

void EVc_TCalDataClass::
MaxLB_Length(double inval)
{
   maximum_LB_length =  inval;
   SysData.EVc_StuffLength(EVc_MaxLbLength, -1, inval);
   FocData.EVc_StuffData(EVc_MaxLbLength, -1, inval);
}


/****************************************************************************
 *                                 Normalize                                *
 ****************************************************************************/
//
//
//    NOTE:  The var use_mux is set ONLY when normalizing the diagnostic MUX cal factors (i.e.
//           using the cal actor of EVc_NormalizeDiagMux).
//
//
// Normalize algorithm for calculation drive cal factors, compare cal factors and RTD
//
// STEP 1 - Drive cal factors:
//
// The basic equation for Drive cal factors is:
//
// Drive cal factor = Drive Search result - group offset - dut length
//    Drive search result - the search value determined in the Drive Align function
//    Group Offset - a value measured as the skew between 64 pin TPCAL groups
//    Dut Length - the distance between the DCL and the user's DUT (or the pogo pin for standard cal)
//
// STEP 2 - Drive Cal Normalization
//
// Once the basic drive cal factor is calculated,we "normalize" it to a value friendlier to the
// system software. For drive cal factors, we find the smallest drive cal factor across all
// pins, markers and transition types and subtract the smallest overall cal factor from every
// drive cal factor.
//
// Drive cal factor = Drive cal factor - Minimum Drive Value
//    Minimum Drive Value - smallest Drive Cal factor calculated in step 1.
//
// STEP 3 - Compare cal factors
//
// The basic equation for Compare cal factors is:
//
// Compare cal factor = Compare search result - group offset + dut length
//    Compare search result - the search value determined in the Compare Align function
//    Group Offset - a value measured as the skew between 64 pin TPCAL groups
//    Dut Length - the distance between the DCL and the user's DUT (or the pogo pin for standard cal)
//
// STEP 4 - Compare Cal Normalization
//
// Once the basic compare cal factor is calculated, we normalize is to a value friendlier to the
// system software. Per-pin we find the smallest compare cal factor calculated in step 3 and
// subtract it from each cal factor. Also per-pin, we find the smallest cal factor calculated in step 1
// and add it to each cal factor. This aligns the compare cal factors to the drive cal factors
// minimizing drive to compare retrigger issues.
//
// Compare cal factor = Compare cal factor - per pin minimum compare value + per pin minimum drive value
//    Compare cal factor - cal factor calculated in step 3.
//    per pin minimum compare values - smallest cal factor (per pin) calculated in step 3.
//    per pin minimum drive value - smallest drive cal factor (per pin) calculated in step 2 (post normalize).
//
// STEP 5 - RTD calculation (1 calculated per pin)
//
// Now we have to take the adjustments made to the drive and compare cal factors in their respective
// normalization steps and account for them in the RTD factor. The equation for calculating RTD is:
//
// RTD cal factor = default RTD - Minimum Drive Value + per pin minimum compare value - per pin minimum drive value
//    default RTD - this is the RTD that was in place when doing all of the searches, so it is our base point
//                  For HFi this is 2.5nS, for EX pins except PECHV is it 10nS for PECHV is it 25nS.
//    Minimum Drive Value - smallest Drive Cal factor calculated in step 1.
//    per pin minimum compare values - smallest cal factor (per pin) calculated in step 3.
//    per pin minimum drive value - smallest drive cal factor (per pin) calculated in step 2 (post normalize).
// FINI
void EVc_TCalDataClass::
Normalize(boolean diag_file, boolean use_group_offsets, boolean load_from_file, boolean use_mux)
{
   if (TR_DEBUG(TIMING_CAL, BIT_26, FALSE))
   {
      printf("TCalDataClass::Normalize\n");
      printf("  diag_file = %d\n", diag_file);
      printf("  use_group_offsets = %d\n", use_group_offsets);
      printf("  load_from_file = %d\n", load_from_file);
      printf("  use_mux = %d\n", use_mux);
   }
   int32 channel = 0, marker_num = 0, grpcnt = 0;
   int32 drive_mode = 0, comp_mode = 0;
   int32 min_comp_channel = -1, max_comp_channel = -1;
   int32 min_drive_channel = -1, max_drive_channel = -1;
   int32 compdat = 0;
   int32 cal_type = CalType();
   boolean first_drive_pin = TRUE;
   boolean first_comp_pin = TRUE;
   //boolean first_mode = TRUE;
   boolean usepin = FALSE;
   double min_drive_val = 0.0, max_drive_val = 0.0;  //Min & Max drive offset value
   double min_comp_val = 0.0, max_comp_val = 0.0;    //Min & Max compare offset value
   double dutlen = 0.0, group_offset = 0.0;
   double tempdat = 0.0;
   char compName[64];

   //Read group offsets from file.
   if ((CalType() == EVf_FocusCal) || (CalType() == EVf_FixtureCal) || use_group_offsets)
      ReadGroupOffsetFile();

   if ((CalType() == EVf_FocusCal) || (CalType() == EVf_FixtureCal))
   {
      if (load_from_file)
      {
         //Get info from focus file object.
         MinimumSearchValue(FocData.MinSearchValue());
         MaxLB_Length(FocData.MaxLBOffset());
      }
      else
      {
         FindMaxLB();
      }
   }
   else
      FindMaxLB();

   //////////////////////////////////////////////////////////////
   // Loop over all drive cal factors to calculate initial values
   for (channel = 0; channel < PINS_PER_TPA; channel++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      if (((cal_type == EVf_FocusCal) || (cal_type == EVf_FixtureCal))
          && (!PinToCal(channel)))
          continue;

      if (!CalValid(channel))
          continue;

      //Use norm or MUX drive search?
      EVc_MarkerData driveSearch =
         (((channel % 2) != 0) &&
          (use_mux || GetData(EVc_MuxPin, channel) || GetData(EVc_XOR_Pin, channel))) ?
           EVc_DriveMuxSearch : EVc_DriveSearch;

      if ((CalType() != EVf_FocusCal) && (CalType() != EVf_FixtureCal))
         StuffData(EVc_CalValid, channel, CalValid(channel));

      int pins_per_grp = (GetData(EVc_TesterType) == EVX_FX1) ? 16 : 64;
      group_offset = (use_group_offsets) ? GetData(EVc_GroupOffset, channel / pins_per_grp) : 0;

      if (!load_from_file)
      {
         dutlen = GetDUT_Length(EVc_DriveSearch, channel, diag_file, use_mux);

         if (group_offset != TR_NO_FLOAT && dutlen != TR_NO_FLOAT && dutlen != 0)
            TR_DEBUG3(TIMING_CAL, BIT_26, FALSE, "\nChannel %d  lb_length = %f, group_offset = %f",
                      channel,
                      dutlen * 1e9,
                      group_offset * 1e9);
      }
      //Loop through all markers and drive modes to create initial drive cal factors.
      //first_mode = TRUE;
      for (marker_num = 0; marker_num < EVc_MAX_TG_DRIVE_MARKERS; marker_num++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return;

         for (drive_mode = 0; drive_mode < EVc_MAX_DRIVE_DATA_INDEX; drive_mode++)
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return;

               //Don't do these two modes.
            if ((drive_mode == EVc_DRIVE_ON_HIGH_DATA) || (drive_mode == EVc_DRIVE_ON_LOW_DATA))
               continue;

               //NOTE:  When loading drive cal factors from a focus cal file these factors will
               //       have already been normalized.
            if (!load_from_file)
            {
               double drive_search_value = GetSearchValue(driveSearch, channel, marker_num, drive_mode);
               double ave_val = 0;

               //If XOR or LV pin we don't currently run I/O mode cals.  Store an average
               //of the drive Rise/Fall search values instead.
               if ((GetData(EVc_XOR_Pin, channel) || GetData(EVc_LV_Pin, channel)) && ((drive_mode != EVc_DRIVE_RISE_SEARCH) && (drive_mode != EVc_DRIVE_FALL_SEARCH)))
                  drive_search_value = (GetSearchValue(driveSearch, channel, marker_num, EVc_DRIVE_RISE_SEARCH) + GetSearchValue(driveSearch, channel, marker_num, EVc_DRIVE_FALL_SEARCH)) / 2;

               if (drive_search_value == TR_NO_FLOAT || group_offset == TR_NO_FLOAT || dutlen == TR_NO_FLOAT)
               {
                  StuffData(EVc_DriveCal, channel, marker_num, drive_mode, TR_NO_FLOAT);
                  continue;
               }
               /////////////////////////////////////////////////////////////////
               // DRIVE CAL FACTOR CALCULATION
               //    START with drive search value
               //    SUBTRACT group_offset to normalize 64 pin groups to each other
               //    SUBTRACT dutlen to account for the extra time it takes for this
               //       channel's signals to reach user DUT
               double drive_cal_factor = drive_search_value - group_offset - dutlen;
               StuffData(EVc_DriveCal, channel, marker_num, drive_mode, drive_cal_factor);

               if (TR_DEBUG(TIMING_CAL, BIT_26, FALSE))
                  DisplayCal(driveSearch, channel, marker_num, drive_mode, load_from_file, TRUE);

               CheckGlobalMinMax(channel, drive_cal_factor,
                                 first_drive_pin,
                                 min_drive_val, min_drive_channel,
                                 max_drive_val, max_drive_channel);
               first_drive_pin = FALSE;
            } // !load_from_file
            else
            {
               min_drive_val = MinimumSearchValue();
               //Invert stored drive data for calculations
               StuffData(EVc_DriveCal, channel, marker_num, drive_mode, -GetData(EVc_DriveCal, channel, marker_num, drive_mode));
            }
         }  //Drive MODE loop

         if (load_from_file)
         {
            StuffData(EVc_DriveCal, channel, marker_num, EVc_DRIVE_ON_HIGH_DATA,
                      GetData(EVc_DriveCal, channel, marker_num, EVc_DRIVE_ON_DATA));
            StuffData(EVc_DriveCal, channel, marker_num, EVc_DRIVE_ON_LOW_DATA,
                      GetData(EVc_DriveCal, channel, marker_num, EVc_DRIVE_ON_DATA));
         }
      }  //Drive MARKER loop

      if ((ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECHS) || (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX2))
         StuffData(EVc_DiffDriveRF_Cal, channel, GetData(EVc_DiffDriveRF_Cal, channel));

   }  //Pin loop

   if (load_from_file)
      TR_DEBUG1(TIMING_CAL, BIT_26, FALSE, "Minimum drive value = %f", min_drive_val * 1e9);

   ///////////////////////////////////////////////////
   // Loop over drive cal factors and normalize them
   if (!load_from_file)
   {
      TR_DEBUG2(TIMING_CAL, BIT_26, FALSE, "\nMin drive offset = %f for channel %d",
                min_drive_val * 1e9,
                min_drive_channel);

      for (channel = 0; channel < PINS_PER_TPA; channel++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return;

         if (((cal_type == EVf_FocusCal) || (cal_type == EVf_FixtureCal))
             && (!PinToCal(channel)))
            continue;

         if (!CalValid(channel))
            continue;

         //Use norm or MUX drive search?
         EVc_MarkerData driveSearch =
            (((channel % 2) != 0) &&
             (use_mux || GetData(EVc_MuxPin, channel) || GetData(EVc_XOR_Pin, channel))) ?
            EVc_DriveMuxSearch : EVc_DriveSearch;

         for (marker_num = 0; marker_num < EVc_MAX_TG_DRIVE_MARKERS; marker_num++)
         {
            for (drive_mode = 0; drive_mode < EVc_MAX_DRIVE_DATA_INDEX; drive_mode++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return;

               //Don't do these two modes.
               if ((drive_mode == EVc_DRIVE_ON_HIGH_DATA) || (drive_mode == EVc_DRIVE_ON_LOW_DATA))
                  continue;

               double drive_cal_factor = GetData(EVc_DriveCal, channel, marker_num, drive_mode);

               //////////////////////////////////////////////////////////////////////////
               // DRIVE CAL FACTOR NORMALIZATION
               //    START with previously calculated drive cal factor
               //    SUBTRACT min_drive_cal to minimize drive cal factors
               if (drive_cal_factor == TR_NO_FLOAT || min_drive_val == TR_NO_FLOAT)
                  drive_cal_factor = -HalfCalLSB;
               else
                  drive_cal_factor = drive_cal_factor - min_drive_val;

               StuffData(EVc_DriveCal, channel, marker_num, drive_mode, drive_cal_factor);

               if (TR_DEBUG(TIMING_CAL, BIT_26, FALSE) && (drive_cal_factor != -HalfCalLSB))
                  DisplayCal(driveSearch, channel, marker_num, drive_mode, load_from_file, FALSE);
            }
            //Stuff Drive ON-HIGH and ON-LOW with drive ON edge value
            StuffData(EVc_DriveCal, channel, marker_num, EVc_DRIVE_ON_HIGH_DATA,
                      GetData(EVc_DriveCal, channel, marker_num, EVc_DRIVE_ON_DATA));
            StuffData(EVc_DriveCal, channel, marker_num, EVc_DRIVE_ON_LOW_DATA,
                      GetData(EVc_DriveCal, channel, marker_num, EVc_DRIVE_ON_DATA));
         }  //Drive MARKER loop
      }  //Pin loop
   }  //if !load_from_file

   MinimumSearchValue(min_drive_val);
   TR_DEBUG1(TIMING_CAL, BIT_26, FALSE, "Minimum drive value = %f", min_drive_val * 1e9);
   //
   // Loop over all channels for compare cal and RTD calculation
   for (channel = 0; channel < PINS_PER_TPA; channel++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      if (((cal_type == EVf_FocusCal) || (CalType() == EVf_FixtureCal))
          && (!PinToCal(channel)))
         continue;

      if (!CalValid(channel))
          continue;

      //Use norm or MUX comp search?
      EVc_MarkerData compSearch =
         (((channel % 2) != 0) && (use_mux || GetData(EVc_MuxPin, channel))) ?
         EVc_CompMuxSearch : EVc_CompSearch;

      dutlen = GetDUT_Length(EVc_CompSearch, channel, diag_file, use_mux);
      int pins_per_grp = (GetData(EVc_TesterType) == EVX_FX1) ? 16 : 64;
      group_offset = (use_group_offsets) ? GetData(EVc_GroupOffset, channel / pins_per_grp) : 0.0;

      if (dutlen != TR_NO_FLOAT && group_offset != TR_NO_FLOAT && dutlen != 0)
         TR_DEBUG3(TIMING_CAL, BIT_26, FALSE, "\nChannel %d  lb_length = %f, group_offset = %f",
                   channel,
                   dutlen * 1e9,
                   group_offset * 1e9);

      //
      // Calculate per-pin minimum drive cal factor
      double pin_min_drive_val = TR_NO_FLOAT, pin_min_comp_val = TR_NO_FLOAT;

      ///////////////////////////////////////////////////////////////////////////////////
      // Loop through all markers and compare modes to create initial compare cal factors.
      //first_mode = TRUE;
      for (marker_num = 0; marker_num < EVc_MAX_TG_COMP_MARKERS; marker_num++)
      {
         //Ignore CT3 and CT4 for PECFX2 channels above 512
         if (((channel > 511) && (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX2)) && (marker_num > 1))
            continue;

         for (comp_mode = 0; comp_mode < EVc_MAX_COMP_SEARCH_INDEX; comp_mode++)
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return;

            compdat = GetCompDat(marker_num, comp_mode, &compName[0]);

            double comp_search_value = GetSearchValue(compSearch, channel, marker_num, comp_mode);

            if (comp_search_value == TR_NO_FLOAT || dutlen == TR_NO_FLOAT || group_offset == TR_NO_FLOAT)
            {
               StuffData(EVc_CompCal, channel, marker_num, compdat, TR_NO_FLOAT);
               continue;
            }

            //////////////////////////////////////////////////////////////////////////////
            // COMPARE CAL FACTOR CALCULATION
            //    START with the compare search value
            //    SUBTRACT group_offset to align the different 64 pin groups with each other
            //    ADD dut length to account for the time it takes for the signal to travel
            //       from the user DUT to the comparator
            double comp_cal_factor = comp_search_value - group_offset + dutlen;
            StuffData(EVc_CompCal, channel, marker_num, compdat, comp_cal_factor);

            TR_DEBUG5(TIMING_CAL, BIT_26, FALSE, "Channel %d  CT%d %s Search = %f, initial offset = %f",
                      channel, marker_num + 1, EV_NS(compName),
                      GetData(compSearch, channel, marker_num, comp_mode) * 1e9,
                      GetData(EVc_CompCal, channel, marker_num, compdat) * 1e9);

            //Find minimum initial (unnormalized) compare cal factor for this pin
            pin_min_comp_val = Min (pin_min_comp_val, comp_cal_factor);
         }  //COMPARE mode loop
      }  //COMPARE marker loop


      //Find minimum drive cal factor for this pin
      for (marker_num = 0; marker_num < EVc_MAX_TG_DRIVE_MARKERS; marker_num++)
         for (drive_mode = 0; drive_mode < EVc_MAX_DRIVE_DATA_INDEX; drive_mode++)
            pin_min_drive_val = Min (pin_min_drive_val, GetData(EVc_DriveCal, channel, marker_num, drive_mode));

      if (pin_min_drive_val != TR_NO_FLOAT && pin_min_comp_val != TR_NO_FLOAT)
         TR_DEBUG3(TIMING_CAL, BIT_26, FALSE, "Channel %d minimum drive offset = %f, minimum compare offset = %f",
                      channel, pin_min_drive_val * 1e9, pin_min_comp_val * 1e9);

      ///////////////////////////////////////////////////////////
      // Loop over compare cal factors and normalize them
      for (marker_num = 0; marker_num < EVc_MAX_TG_COMP_MARKERS; marker_num++)
      {
         //Ignore CT3 and CT4 for PECFX2 channels above 512
         if (((channel > 511) && (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX2)) && (marker_num > 1))
            continue;

         for (comp_mode = 0; comp_mode < EVc_MAX_COMP_SEARCH_INDEX; comp_mode++)
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return;

            compdat = GetCompDat(marker_num, comp_mode, &compName[0]);

            double comp_cal_factor = GetData(EVc_CompCal, channel, marker_num, compdat);

            ///////////////////////////////////////////////////////////////////////////////
            // COMPARE CAL FACTOR NORMALIZATION
            //    START with previously calculated compare cal factor
            //    SUBTRACT pin_min_comp_val to minimize the size of the compare cal factor
            //    ADD pin_min_drive_val to align this channel's compare cal factors to its
            //       drive cal factors (minimize driver / comparator retrigger problems)
            if (comp_cal_factor == TR_NO_FLOAT || pin_min_comp_val == TR_NO_FLOAT || pin_min_drive_val == TR_NO_FLOAT)
               comp_cal_factor = -HalfCalLSB;
            else
               comp_cal_factor = (comp_cal_factor - pin_min_comp_val) + pin_min_drive_val;

            StuffData(EVc_CompCal, channel, marker_num, compdat, comp_cal_factor);

            if (comp_cal_factor != -HalfCalLSB)
            {
               TR_DEBUG4(TIMING_CAL, BIT_26, FALSE, "Channel %d  CT%d %s normalized offset = %f",
                         channel, marker_num + 1, EV_NS(compName),
                         GetData(EVc_CompCal, channel, marker_num, compdat) * 1e9);

               CheckGlobalMinMax(channel, comp_cal_factor, first_comp_pin,
                                 min_comp_val, min_comp_channel,
                                 max_comp_val, max_comp_channel);
               first_comp_pin = FALSE;
            }
         }  //Comp MODE loop
      }  //Comp MARKER loop

      ///////////////////////////////////////////////////////////////////////////////////
      // RTD CAL FACTOR CALCULATION
      //   START with default RTD (10.0ns for EX testers), the base RTD value that we did
      //   all searches with.  NOTE: For diagnostic cal files the RTD is always default.
      //   ADD pin_min_comp_val, because we subtracted it from the compare cal factors
      //   SUBTRACT pin_min_drive_val, because we added it to the compare factors
      //   SUBTRACT min_drive_val, because it was subtracted from drive cal factors
      //      so needs to be subtracted from comparators as well
      double RTD_cal_factor;
      double RTD_Default = GetData(EVc_Default_RTD_Flt, channel);

      if ((diag_file &&
	   ((CalType() != EVf_FocusCal)   &&
	    (CalType() != EVf_FixtureCal) &&
	    (CalType() != EVf_FocusCal_DCV)
	    )
	   )
          || pin_min_comp_val == TR_NO_FLOAT || pin_min_drive_val == TR_NO_FLOAT || min_drive_val == TR_NO_FLOAT)
         RTD_cal_factor = RTD_Default;
      else
         RTD_cal_factor =  RTD_Default + pin_min_comp_val - min_drive_val - pin_min_drive_val;

      //SPR 125857  add tweak to RTD for difference in compare path
      if (DiffPin(channel))
         RTD_cal_factor += 150e-12;

      if (!diagUseHW())
         StuffData(EVc_RTD, channel, RTD_Default + ((channel % 16) * 1e-9));  //Save simulated RTD value.
      else
         StuffData(EVc_RTD, channel, RTD_cal_factor);

      //SPR 118433 - If we're computing for a diag cal file then leave RTD default.
      if (!diag_file || (diag_file &&
			 ((CalType() == EVf_FocusCal) || (CalType() == EVf_FixtureCal) || (CalType() == EVf_FocusCal_DCV))))
      {
         if (CalType() == EVf_DiagCal)
         {
            if (RTD_cal_factor != RTD_Default)
               TR_DEBUG2(TIMING_CAL, BIT_26, FALSE, "Standard Cal adjusted RTD for channel %d = %7.3fnS",
                         channel, GetData(EVc_RTD, channel) * 1e9);
         }
         else
         {
            if (RTD_cal_factor != RTD_Default)
               TR_DEBUG2(TIMING_CAL, BIT_26, FALSE, "Focus Cal adjusted RTD for channel %d = %7.3fns",
                         channel, GetData(EVc_RTD, channel) * 1e9);
         }
      }  //if !diag_file

      // if RTD is default, we aren't calibrating this channel. So skip Source/Sync normalize
      if (RTD_cal_factor == RTD_Default)
         continue;

//      if (CalPins.IsPin())
//         break;  // Single Pin -> NEXT

      //SPR 118433 - The PATGEN2 has a bug which causes fail information to be
      //reported in the wrong cycle if the RTD for the upper channel is greater
      //than the RTD for the lower channel.  Specifically, any of the bits 8 - 10
      //must be matched between the upper and lower channels.
      //SPR 129262 - The fix in SPR 118433 did not correctly address the issue.
      //The pin with the greater RTD will need to have its RTD lowered to match the
      //pin with the lesser RTD.
      if (((channel > 511) && (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX2)) && !diag_file)
      {
         int32 lowerChan = channel - 512;
         double RTD_LSB = 19.53125e-12;
         double chanRTD = GetData(EVc_RTD, channel);
         double lowChanRTD = GetData(EVc_RTD, lowerChan);

         //SPR 120573 - if we're not focus calibrating the lower channel of the pair then
         //set the lower channel RTD equal to the upper channel.
         if (!PinToCal(lowerChan))
         {
            StuffData(EVc_RTD, lowerChan, chanRTD);
         }
         else
         {
            double tweakRTD = 0.0;
            int32 tweakRTD_Bitz = 0;
            int32 tweakChan = -1;
            int32 chanRTD_Bitz = (int32)(chanRTD / RTD_LSB);
            int32 lowChanRTD_Bitz = (int32)(lowChanRTD / RTD_LSB);

            if (chanRTD > lowChanRTD)
            {
               //If upper channel RTD is greater, bring upper channel RTD down
               //to match lower by subtracting difference.  This will cause upper
               //channel's cal factors to increase
               tweakRTD = chanRTD - lowChanRTD;
               tweakChan = channel;

               TR_DEBUG6(TIMING_CAL, BIT_26, FALSE, "    Adjusting channel %d RTD = %fnS (0x%X), lower channel %d RTD = %fnS (0x%X)",
                         tweakChan, chanRTD * 1e9, chanRTD_Bitz,
                         lowerChan, lowChanRTD * 1e9, lowChanRTD_Bitz);

               StuffData(EVc_RTD, tweakChan, chanRTD - tweakRTD);
               tweakRTD_Bitz = (int32)(GetData(EVc_RTD, tweakChan) / RTD_LSB);
               TR_DEBUG3(TIMING_CAL, BIT_26, FALSE, "Channel %d new RTD = %fnS (0x%X)",
                      tweakChan, GetData(EVc_RTD, tweakChan) * 1e9, tweakRTD_Bitz);
            }
            else if (chanRTD < lowChanRTD)
            {
               //If lower channel RTD is greater, bring lower channel RTD down
               //to match upper by subtracting difference.  This will cause lower
               //channel's cal factors to increase
               tweakRTD = lowChanRTD - chanRTD;
               tweakChan = lowerChan;

               TR_DEBUG6(TIMING_CAL, BIT_26, FALSE, "    Adjusting channel %d RTD = %fnS (0x%X), upper channel %d RTD = %fnS (0x%X)",
                         tweakChan, lowChanRTD * 1e9, lowChanRTD_Bitz,
                         channel, chanRTD * 1e9, chanRTD_Bitz);

               StuffData(EVc_RTD, tweakChan, lowChanRTD - tweakRTD);
               tweakRTD_Bitz = (int32)(GetData(EVc_RTD, tweakChan) / RTD_LSB);
               TR_DEBUG3(TIMING_CAL, BIT_26, FALSE, "Channel %d new RTD = %fnS (0x%X)",
                      tweakChan, GetData(EVc_RTD, tweakChan) * 1e9, tweakRTD_Bitz);
            }

            if (tweakChan != -1)
            {
               ///////////////////////////////////////////////////////////
               // Loop over compare cal factors and adjust them
               double comp_cal_factor;
               for (marker_num = 0; marker_num < EVc_MAX_TG_COMP_MARKERS; marker_num++)
               {
                  //If we're correcting pins above 512 we don't need to redo CT3/CT4.
                  if ((tweakChan > 511) && (marker_num == EVc_CT3))
                     break;

                  for (comp_mode = 0; comp_mode < EVc_MAX_COMP_SEARCH_INDEX; comp_mode++)
                  {
                     if (tr_sp->reset_flag != EVs_RUN_MODE) return;

                     compdat = GetCompDat(marker_num, comp_mode, &compName[0]);
                     comp_cal_factor = GetData(EVc_CompCal, tweakChan, marker_num, compdat);
                     StuffData(EVc_CompCal, tweakChan, marker_num, compdat, comp_cal_factor + tweakRTD);

                     TR_DEBUG3(TIMING_CAL, BIT_26, FALSE, "           CT%d %s recalculated offset = %f",
                               marker_num + 1, compName, GetData(EVc_CompCal, tweakChan, marker_num, compdat) * 1e9);

                  }  //comp mode loop
               }  //comp marker loop
            }
         }  //Lower channel of pair is being calibrated
      }  //PECFX2 channel > 511
   }  //Pin Loop

   //Now invert the sign of all factors before storage
   first_drive_pin = TRUE;
   for (channel = 0; channel < PINS_PER_TPA; channel++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      if (((cal_type == EVf_FocusCal) || (cal_type == EVf_FixtureCal))
          && (!PinToCal(channel)))
         continue;

      if (!CalValid(channel))
          continue;

      //Check DRIVE cal values against global min and max
      for (marker_num = 0; marker_num < EVc_MAX_TG_DRIVE_MARKERS; marker_num++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return;

         for (drive_mode = 0; drive_mode < EVc_MAX_DRIVE_DATA_INDEX; drive_mode++)
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return;
            double drive_cal_factor = GetData(EVc_DriveCal, channel, marker_num, drive_mode);

            CheckGlobalMinMax(channel, drive_cal_factor,
                              first_drive_pin,
                              min_drive_val, min_drive_channel,
                              max_drive_val, max_drive_channel);
            first_drive_pin = FALSE;

            StuffData(EVc_DriveCal, channel, marker_num, drive_mode, -drive_cal_factor);

            if (drive_cal_factor != -HalfCalLSB)
               TR_DEBUG4(TIMING_CAL, BIT_26, FALSE, "Channel %d  T%d #%d final offset = %f",
                         channel, marker_num + 1, drive_mode,
                         -drive_cal_factor * 1e9);
         }
      }

      for (marker_num = 0; marker_num < EVc_MAX_TG_COMP_MARKERS; marker_num++)
      {
         double pin_comp_min = 999;
         double pin_comp_max = -999;

         //Ignore CT3 and CT4 for PECFX2 channels above 512
         if (((channel > 511) && (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX2)) && (marker_num > 1))
            continue;
         for (comp_mode = 0; comp_mode < EVc_MAX_COMP_SEARCH_INDEX; comp_mode++)
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return;

            compdat = GetCompDat(marker_num, comp_mode, &compName[0]);
            double compare_cal_factor = GetData(EVc_CompCal, channel, marker_num, compdat);
            StuffData(EVc_CompCal, channel, marker_num, compdat, -compare_cal_factor);

            if (compare_cal_factor != -HalfCalLSB)
            {
               double test_cal = -compare_cal_factor;
               TR_DEBUG4(TIMING_CAL, BIT_26, FALSE, "Channel %d  CT%d %s final offset = %f",
                         channel, marker_num + 1, EV_NS(compName),
                         test_cal * 1e9);

               if (test_cal < pin_comp_min)
                  pin_comp_min = test_cal;
               if (test_cal > pin_comp_max)
                  pin_comp_max = test_cal;
            }
         }
      }  //Marker loop
   }  //Pin Loop

  // if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
   {
      printf("\nNormalize\n\n");
      printf("Minimum drive factor = %f\n", MinimumSearchValue() * 1e9);
//   printf("Max loadboard offset = %f\n\n", MaxLB_Length() * 1e9);
   }

   if (((CalType() == EVf_FocusCal) || (CalType() == EVf_FixtureCal) || (CalType() == EVf_FocusCal_DCV))
       && (!load_from_file))
   {
      //Store minimum search values and maximum loadboard offsets in cal file data structures.
      SysData.MinSearchValue(MinimumSearchValue());
      SysData.MaxLBOffset(MaxLB_Length());
      FocData.MinSearchValue(MinimumSearchValue());
      FocData.MaxLBOffset(MaxLB_Length());
   }

  // if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
   {
      printf("\n\nResource    Pin   MIN        Pin   MAX      SPREAD \n");
      printf("--------------------------------------------------- \n");
      printf("Drive    ch %3d %7.3f   ch %3d %7.3f   %7.3f \n",
             min_drive_channel, min_drive_val * 1.0e+9,
             max_drive_channel, max_drive_val * 1.0e+9,
             (max_drive_val - min_drive_val) * 1.0e+9);
      printf("Compare  ch %3d %7.3f   ch %3d %7.3f   %7.3f \n",
             min_comp_channel, min_comp_val * 1.0e+9,
             max_comp_channel, max_comp_val * 1.0e+9,
             (max_comp_val - min_comp_val) * 1.0e+9);
      printf("Time Search Normalization complete. \n\n");
   }

}  //Normalize

//===========================================================================

boolean EVc_TCalDataClass::
CheckCompFactorSpread()
{
   int32 channel, marker_num;
   int32 comp_mode, compdat;
   int32 cal_type = CalType();
   boolean retval = TRUE;
   double pin_comp_min, pin_comp_max;
   double compare_cal_factor, test_cal;
   double pin_comp_spread;
   double max_spread;

   //SPR 126980 2009/12/22 -mpb-
   //Change the title from SubTest to Test to ensure that the datalog
   //testing gets logged to the correct test title.  This will not affect
   //focus cal as it doesn't use the per-pin summary but it will cause an
   //extra test to appear in standard cal.

  // if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
   {
      if (cal_type == EVf_FixtureCal)
         DLOG->SetTestTitle("FixtureCal: Compare Cal Factor Check");
      else if ((cal_type == EVf_FocusCal) || (cal_type == EVf_FocusCal_DCV))
         DLOG->SetTestTitle("FocusCal: Compare Cal Factor Check");
      else
         DLOG->SetTestTitle("TimeCal Compare Cal Factor Check");
   }

   DLOG->DLOGflt.incrementTestID(0);

   int32 test_id_save = DLOG->DLOGflt.getTestID();

   for (channel = 0; channel < PINS_PER_TPA; channel++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

      if (((cal_type == EVf_FocusCal) || (cal_type == EVf_FixtureCal)) &&
          (!PinToCal(channel)))
         continue;

      if (!CalValid(channel))
          continue;

      char dlogStr[128];

      int32 testIdOff = GetTestID_Off(channel);
      DLOG->DLOGflt.setTestID(test_id_save + testIdOff);

      for (marker_num = 0; marker_num < EVc_MAX_TG_COMP_MARKERS; marker_num++)
      {
         sprintf(dlogStr, "Channel %4d CT%d compare cal factor spread", channel, marker_num + 1);

         pin_comp_min = 999;
         pin_comp_max = -999;
         for (comp_mode = 0; comp_mode < EVc_MAX_COMP_SEARCH_INDEX; comp_mode++)
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return(FALSE);

            compdat = GetCompDat(marker_num, comp_mode);
            compare_cal_factor = GetData(EVc_CompCal, channel, marker_num, compdat);

            if (compare_cal_factor != -HalfCalLSB)
            {
               test_cal = -compare_cal_factor;

               if (test_cal < pin_comp_min)
                  pin_comp_min = test_cal;
               if (test_cal > pin_comp_max)
                  pin_comp_max = test_cal;
            }
         }

         boolean checkPecHS = FALSE;
         if (TR_DEBUG(TIMING_CAL, BIT_12, FALSE))
            checkPecHS = TRUE;

         if (diagUseHW())
         {
            //This test not needed on PECHS/FX2 - the PATGEN is different.
            if (((ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECHS) || (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX2))
               && (!checkPecHS))
               continue;

            if (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFXHV)
               DLOG->SetParameters(0.0, -2.5e-9, 2.5e-9);
            else
               DLOG->SetParameters(0.0, -500e-12, 500e-12);

            pin_comp_spread = pin_comp_max - pin_comp_min;

            if (!DLOG->TestFloat(channel, dlogStr, pin_comp_spread, "Check Compare Cal Factor Spread" ))
            {
               StuffData(EVc_FailBucket, channel, TRUE);
               retval = FALSE;
            }
         }
      }  //Marker loop
   }  //Pin Loop
   return(retval);
}


//End of member functions associated with Normalize

/**********************************************************
 **********************************************************
 **  STUFF CAL OFFSET VALUES INTO THE BIG 'FOCUS' TABLE  **
 **********************************************************
 **********************************************************/

void EVc_TCalDataClass::
StuffBFT()
{
   int32 caltable_id = 0, channel = 0, daccnt = 0;
   int32 brdnum = 0, startpin = 0;

   TR_DEBUG0(TIMING_CAL, BIT_25, FALSE, "Enter -- EVc_TCalDataClass::StuffBFT ");

   EVO_FlowNode *fn = (EVO_FlowNode *)ev_RunTime.GetEVOFlowNode();
   if (fn != NULL)
   {
      UTLCalibration CalObject(CalIdNum);  //Get cal object using ID number
//      if (CalObject != NULL)
      {
         caltable_id = CalObject.GetReservedCalID();
         const char *ObjName = CalObject.GetFileName();
         TR_DEBUG2(TIMING_CAL, BIT_25, FALSE, "TimeCal::StuffBFT Cal Table ID #%d - Name = %s\n", caltable_id, EV_NS(ObjName));

         if (TR_DEBUG(TIMING_CAL, BIT_0, FALSE))
            printf("Passing info to ev_bft_stuff:\n");

         //Stuff per-pin info into BFT
         for (channel = 0; channel < PINS_PER_TPA; channel++)
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return;

            if (PinToCal(channel))
            {
               double tempVal = 0.0;
               if (FailBucket(channel) &&
                   (diagUseHW() ||
                    (!diagUseHW() && !TR_DEBUG(TIMING_CAL, BIT_31, FALSE))))  //If simulate and !BIT_31
                  continue;  // bad channel, so get next channel. leave default values

               TR_DEBUG0(TIMING_CAL, BIT_25, FALSE, "                    Rise          Fall          On            Off");
//             ev_bft_stuff(CalTable ID, Marker,      channel, Marker Event,           Data);
               ev_bft_stuff(caltable_id, EVc_BFT_T1,  channel, EVc_DRIVE_FALL_DATA,    GetData(EVc_DriveCal, channel, EVc_T1, EVc_DRIVE_FALL_DATA));
               ev_bft_stuff(caltable_id, EVc_BFT_T1,  channel, EVc_DRIVE_RISE_DATA,    GetData(EVc_DriveCal, channel, EVc_T1, EVc_DRIVE_RISE_DATA));
               ev_bft_stuff(caltable_id, EVc_BFT_T1,  channel, EVc_DRIVE_OFF_DATA,     GetData(EVc_DriveCal, channel, EVc_T1, EVc_DRIVE_OFF_DATA));
               ev_bft_stuff(caltable_id, EVc_BFT_T1,  channel, EVc_DRIVE_ON_DATA,      GetData(EVc_DriveCal, channel, EVc_T1, EVc_DRIVE_ON_DATA));
               ev_bft_stuff(caltable_id, EVc_BFT_T1,  channel, EVc_DRIVE_ON_LOW_DATA,  GetData(EVc_DriveCal, channel, EVc_T1, EVc_DRIVE_ON_LOW_DATA));
               ev_bft_stuff(caltable_id, EVc_BFT_T1,  channel, EVc_DRIVE_ON_HIGH_DATA, GetData(EVc_DriveCal, channel, EVc_T1, EVc_DRIVE_ON_HIGH_DATA));
               TR_DEBUG5(TIMING_CAL, BIT_25, FALSE, "Channel %04d  T1  %8.4fnS    %8.4fnS    %8.4fnS    %8.4fnS",
                         channel,
                         GetData(EVc_DriveCal, channel, EVc_T1, EVc_DRIVE_RISE_DATA) * 1e9,
                         GetData(EVc_DriveCal, channel, EVc_T1, EVc_DRIVE_FALL_DATA) * 1e9,
                         GetData(EVc_DriveCal, channel, EVc_T1, EVc_DRIVE_ON_DATA) * 1e9,
                         GetData(EVc_DriveCal, channel, EVc_T1, EVc_DRIVE_OFF_DATA) * 1e9 );

               ev_bft_stuff(caltable_id, EVc_BFT_T2,  channel, EVc_DRIVE_FALL_DATA,    GetData(EVc_DriveCal, channel, EVc_T2, EVc_DRIVE_FALL_DATA));
               ev_bft_stuff(caltable_id, EVc_BFT_T2,  channel, EVc_DRIVE_RISE_DATA,    GetData(EVc_DriveCal, channel, EVc_T2, EVc_DRIVE_RISE_DATA));
               ev_bft_stuff(caltable_id, EVc_BFT_T2,  channel, EVc_DRIVE_OFF_DATA,     GetData(EVc_DriveCal, channel, EVc_T2, EVc_DRIVE_OFF_DATA));
               ev_bft_stuff(caltable_id, EVc_BFT_T2,  channel, EVc_DRIVE_ON_DATA,      GetData(EVc_DriveCal, channel, EVc_T2, EVc_DRIVE_ON_DATA));
               ev_bft_stuff(caltable_id, EVc_BFT_T2,  channel, EVc_DRIVE_ON_LOW_DATA,  GetData(EVc_DriveCal, channel, EVc_T2, EVc_DRIVE_ON_LOW_DATA));
               ev_bft_stuff(caltable_id, EVc_BFT_T2,  channel, EVc_DRIVE_ON_HIGH_DATA, GetData(EVc_DriveCal, channel, EVc_T2, EVc_DRIVE_ON_HIGH_DATA));
               TR_DEBUG5(TIMING_CAL, BIT_25, FALSE, "Channel %04d  T2  %8.4fnS    %8.4fnS    %8.4fnS    %8.4fnS",
                         channel,
                         GetData(EVc_DriveCal, channel, EVc_T2, EVc_DRIVE_RISE_DATA) * 1e9,
                         GetData(EVc_DriveCal, channel, EVc_T2, EVc_DRIVE_FALL_DATA) * 1e9,
                         GetData(EVc_DriveCal, channel, EVc_T2, EVc_DRIVE_ON_DATA) * 1e9,
                         GetData(EVc_DriveCal, channel, EVc_T2, EVc_DRIVE_OFF_DATA) * 1e9 );

               ev_bft_stuff(caltable_id, EVc_BFT_T3,  channel, EVc_DRIVE_FALL_DATA,    GetData(EVc_DriveCal, channel, EVc_T3, EVc_DRIVE_FALL_DATA));
               ev_bft_stuff(caltable_id, EVc_BFT_T3,  channel, EVc_DRIVE_RISE_DATA,    GetData(EVc_DriveCal, channel, EVc_T3, EVc_DRIVE_RISE_DATA));
               ev_bft_stuff(caltable_id, EVc_BFT_T3,  channel, EVc_DRIVE_OFF_DATA,     GetData(EVc_DriveCal, channel, EVc_T3, EVc_DRIVE_OFF_DATA));
               ev_bft_stuff(caltable_id, EVc_BFT_T3,  channel, EVc_DRIVE_ON_DATA,      GetData(EVc_DriveCal, channel, EVc_T3, EVc_DRIVE_ON_DATA));
               ev_bft_stuff(caltable_id, EVc_BFT_T3,  channel, EVc_DRIVE_ON_LOW_DATA,  GetData(EVc_DriveCal, channel, EVc_T3, EVc_DRIVE_ON_LOW_DATA));
               ev_bft_stuff(caltable_id, EVc_BFT_T3,  channel, EVc_DRIVE_ON_HIGH_DATA, GetData(EVc_DriveCal, channel, EVc_T3, EVc_DRIVE_ON_HIGH_DATA));
               TR_DEBUG5(TIMING_CAL, BIT_25, FALSE, "Channel %04d  T3  %8.4fnS    %8.4fnS    %8.4fnS    %8.4fnS",
                         channel,
                         GetData(EVc_DriveCal, channel, EVc_T3, EVc_DRIVE_RISE_DATA) * 1e9,
                         GetData(EVc_DriveCal, channel, EVc_T3, EVc_DRIVE_FALL_DATA) * 1e9,
                         GetData(EVc_DriveCal, channel, EVc_T3, EVc_DRIVE_ON_DATA) * 1e9,
                         GetData(EVc_DriveCal, channel, EVc_T3, EVc_DRIVE_OFF_DATA) * 1e9 );

               ev_bft_stuff(caltable_id, EVc_BFT_T4,  channel, EVc_DRIVE_FALL_DATA,    GetData(EVc_DriveCal, channel, EVc_T4, EVc_DRIVE_FALL_DATA));
               ev_bft_stuff(caltable_id, EVc_BFT_T4,  channel, EVc_DRIVE_RISE_DATA,    GetData(EVc_DriveCal, channel, EVc_T4, EVc_DRIVE_RISE_DATA));
               ev_bft_stuff(caltable_id, EVc_BFT_T4,  channel, EVc_DRIVE_OFF_DATA,     GetData(EVc_DriveCal, channel, EVc_T4, EVc_DRIVE_OFF_DATA));
               ev_bft_stuff(caltable_id, EVc_BFT_T4,  channel, EVc_DRIVE_ON_DATA,      GetData(EVc_DriveCal, channel, EVc_T4, EVc_DRIVE_ON_DATA));
               ev_bft_stuff(caltable_id, EVc_BFT_T4,  channel, EVc_DRIVE_ON_LOW_DATA,  GetData(EVc_DriveCal, channel, EVc_T4, EVc_DRIVE_ON_LOW_DATA));
               ev_bft_stuff(caltable_id, EVc_BFT_T4,  channel, EVc_DRIVE_ON_HIGH_DATA, GetData(EVc_DriveCal, channel, EVc_T4, EVc_DRIVE_ON_HIGH_DATA));
               TR_DEBUG5(TIMING_CAL, BIT_25, FALSE, "Channel %04d  T4  %8.4fnS    %8.4fnS    %8.4fnS    %8.4fnS",
                         channel,
                         GetData(EVc_DriveCal, channel, EVc_T4, EVc_DRIVE_RISE_DATA) * 1e9,
                         GetData(EVc_DriveCal, channel, EVc_T4, EVc_DRIVE_FALL_DATA) * 1e9,
                         GetData(EVc_DriveCal, channel, EVc_T4, EVc_DRIVE_ON_DATA) * 1e9,
                         GetData(EVc_DriveCal, channel, EVc_T4, EVc_DRIVE_OFF_DATA) * 1e9 );

               ev_bft_stuff(caltable_id, EVc_BFT_CT1,  channel, EVc_COMP_OW_LOW_DATA,   GetData(EVc_CompCal, channel, EVc_CT1, EVc_COMP_OW_LOW_DATA));
               ev_bft_stuff(caltable_id, EVc_BFT_CT1,  channel, EVc_COMP_OW_HIGH_DATA,  GetData(EVc_CompCal, channel, EVc_CT1, EVc_COMP_OW_HIGH_DATA));
               tempVal = (GetData(EVc_CompCal, channel, EVc_CT1, EVc_COMP_OW_LOW_DATA) + GetData(EVc_CompCal, channel, EVc_CT1, EVc_COMP_OW_HIGH_DATA)) / 2;
               ev_bft_stuff(caltable_id, EVc_BFT_CT1,  channel, EVc_COMP_OW_FLOAT_DATA,  tempVal);
               ev_bft_stuff(caltable_id, EVc_BFT_CT1,  channel, EVc_COMP_OW_VALID_DATA,  tempVal);

               ev_bft_stuff(caltable_id, EVc_BFT_CT1,  channel, EVc_COMP_ES1_LOW_DATA,  GetData(EVc_CompCal, channel, EVc_CT1, EVc_COMP_ES1_LOW_DATA));
               ev_bft_stuff(caltable_id, EVc_BFT_CT1,  channel, EVc_COMP_ES1_HIGH_DATA, GetData(EVc_CompCal, channel, EVc_CT1, EVc_COMP_ES1_HIGH_DATA));
               tempVal = (GetData(EVc_CompCal, channel, EVc_CT1, EVc_COMP_ES1_LOW_DATA) + GetData(EVc_CompCal, channel, EVc_CT1, EVc_COMP_ES1_HIGH_DATA)) / 2;
               ev_bft_stuff(caltable_id, EVc_BFT_CT1,  channel, EVc_COMP_ES1_FLOAT_DATA,  tempVal);
//               ev_bft_stuff(caltable_id, EVc_BFT_CT1,  channel, EVc_COMP_ES1_VALID_DATA,  tempVal);

               ev_bft_stuff(caltable_id, EVc_BFT_CT1,  channel, EVc_COMP_ES1_LOWI_DATA,  GetData(EVc_CompCal, channel, EVc_CT1, EVc_COMP_ES1_LOWI_DATA));
               ev_bft_stuff(caltable_id, EVc_BFT_CT1,  channel, EVc_COMP_ES1_HIGHI_DATA, GetData(EVc_CompCal, channel, EVc_CT1, EVc_COMP_ES1_HIGHI_DATA));
               TR_DEBUG0(TIMING_CAL, BIT_25, FALSE, "              CT1 ESH        CT1 ESL        CT1 OWH        CT1 OWL        CT1 ESLI       CT1 ESHI");
               TR_DEBUG7(TIMING_CAL, BIT_25, FALSE, "Channel %03d  %8.4fnS       %8.4fnS       %8.4fnS       %8.4fnS       %8.4fnS       %8.4fnS",
                         channel,
                         GetData(EVc_CompCal, channel, EVc_CT1, EVc_COMP_ES1_HIGH_DATA) * 1e9,
                         GetData(EVc_CompCal, channel, EVc_CT1, EVc_COMP_ES1_LOW_DATA) * 1e9,
                         GetData(EVc_CompCal, channel, EVc_CT1, EVc_COMP_OW_HIGH_DATA) * 1e9,
                         GetData(EVc_CompCal, channel, EVc_CT1, EVc_COMP_OW_LOW_DATA) * 1e9,
                         GetData(EVc_CompCal, channel, EVc_CT1, EVc_COMP_ES1_HIGHI_DATA) * 1e9,
                         GetData(EVc_CompCal, channel, EVc_CT1, EVc_COMP_ES1_LOWI_DATA) * 1e9);

               ev_bft_stuff(caltable_id, EVc_BFT_CT2,  channel, EVc_COMP_CW_LOW_DATA,   GetData(EVc_CompCal, channel, EVc_CT2, EVc_COMP_CW_LOW_DATA));
               ev_bft_stuff(caltable_id, EVc_BFT_CT2,  channel, EVc_COMP_CW_HIGH_DATA,  GetData(EVc_CompCal, channel, EVc_CT2, EVc_COMP_CW_HIGH_DATA));
               tempVal = (GetData(EVc_CompCal, channel, EVc_CT2, EVc_COMP_CW_LOW_DATA) + GetData(EVc_CompCal, channel, EVc_CT2, EVc_COMP_CW_HIGH_DATA)) / 2;
               ev_bft_stuff(caltable_id, EVc_BFT_CT2,  channel, EVc_COMP_CW_FLOAT_DATA,  tempVal);
               ev_bft_stuff(caltable_id, EVc_BFT_CT2,  channel, EVc_COMP_CW_VALID_DATA,  tempVal);

               ev_bft_stuff(caltable_id, EVc_BFT_CT2,  channel, EVc_COMP_ES2_LOW_DATA,  GetData(EVc_CompCal, channel, EVc_CT2, EVc_COMP_ES2_LOW_DATA));
               ev_bft_stuff(caltable_id, EVc_BFT_CT2,  channel, EVc_COMP_ES2_HIGH_DATA, GetData(EVc_CompCal, channel, EVc_CT2, EVc_COMP_ES2_HIGH_DATA));
               tempVal = (GetData(EVc_CompCal, channel, EVc_CT2, EVc_COMP_ES2_LOW_DATA) + GetData(EVc_CompCal, channel, EVc_CT2, EVc_COMP_ES2_HIGH_DATA)) / 2;
               ev_bft_stuff(caltable_id, EVc_BFT_CT2,  channel, EVc_COMP_ES2_FLOAT_DATA,  tempVal);
//               ev_bft_stuff(caltable_id, EVc_BFT_CT2,  channel, EVc_COMP_ES2_VALID_DATA,  tempVal);

               ev_bft_stuff(caltable_id, EVc_BFT_CT2,  channel, EVc_COMP_ES2_LOWI_DATA,  GetData(EVc_CompCal, channel, EVc_CT2, EVc_COMP_ES2_LOWI_DATA));
               ev_bft_stuff(caltable_id, EVc_BFT_CT2,  channel, EVc_COMP_ES2_HIGHI_DATA, GetData(EVc_CompCal, channel, EVc_CT2, EVc_COMP_ES2_HIGHI_DATA));
               TR_DEBUG0(TIMING_CAL, BIT_25, FALSE, "              CT2 ESH        CT2 ESL        CT2 CWH        CT2 CWL        CT2 ESLI       CT2 ESHI");
               TR_DEBUG7(TIMING_CAL, BIT_25, FALSE, "Channel %03d  %8.4fnS%       8.4fnS       %8.4fnS       %8.4fnS       %8.4fnS       %8.4fnS",
                         channel,
                         GetData(EVc_CompCal, channel, EVc_CT2, EVc_COMP_ES2_HIGH_DATA) * 1e9,
                         GetData(EVc_CompCal, channel, EVc_CT2, EVc_COMP_ES2_LOW_DATA) * 1e9,
                         GetData(EVc_CompCal, channel, EVc_CT2, EVc_COMP_CW_HIGH_DATA) * 1e9,
                         GetData(EVc_CompCal, channel, EVc_CT2, EVc_COMP_CW_LOW_DATA) * 1e9,
                         GetData(EVc_CompCal, channel, EVc_CT2, EVc_COMP_ES2_HIGHI_DATA) * 1e9,
                         GetData(EVc_CompCal, channel, EVc_CT2, EVc_COMP_ES2_LOWI_DATA) * 1e9);

               ev_bft_stuff(caltable_id, EVc_BFT_CT3,  channel, EVc_COMP_OW_LOW_DATA,   GetData(EVc_CompCal, channel, EVc_CT3, EVc_COMP_OW_LOW_DATA));
               ev_bft_stuff(caltable_id, EVc_BFT_CT3,  channel, EVc_COMP_OW_HIGH_DATA,  GetData(EVc_CompCal, channel, EVc_CT3, EVc_COMP_OW_HIGH_DATA));
               tempVal = (GetData(EVc_CompCal, channel, EVc_CT3, EVc_COMP_OW_LOW_DATA) + GetData(EVc_CompCal, channel, EVc_CT3, EVc_COMP_OW_HIGH_DATA)) / 2;
               ev_bft_stuff(caltable_id, EVc_BFT_CT3,  channel, EVc_COMP_OW_FLOAT_DATA,  tempVal);
               ev_bft_stuff(caltable_id, EVc_BFT_CT3,  channel, EVc_COMP_OW_VALID_DATA,  tempVal);

               ev_bft_stuff(caltable_id, EVc_BFT_CT3,  channel, EVc_COMP_ES1_LOW_DATA,  GetData(EVc_CompCal, channel, EVc_CT3, EVc_COMP_ES1_LOW_DATA));
               ev_bft_stuff(caltable_id, EVc_BFT_CT3,  channel, EVc_COMP_ES1_HIGH_DATA, GetData(EVc_CompCal, channel, EVc_CT3, EVc_COMP_ES1_HIGH_DATA));
               tempVal = (GetData(EVc_CompCal, channel, EVc_CT3, EVc_COMP_ES1_LOW_DATA) + GetData(EVc_CompCal, channel, EVc_CT3, EVc_COMP_ES1_HIGH_DATA)) / 2;
               ev_bft_stuff(caltable_id, EVc_BFT_CT3,  channel, EVc_COMP_ES1_FLOAT_DATA,  tempVal);
//               ev_bft_stuff(caltable_id, EVc_BFT_CT3,  channel, EVc_COMP_ES1_VALID_DATA,  tempVal);

               ev_bft_stuff(caltable_id, EVc_BFT_CT3,  channel, EVc_COMP_ES1_LOWI_DATA,  GetData(EVc_CompCal, channel, EVc_CT3, EVc_COMP_ES1_LOWI_DATA));
               ev_bft_stuff(caltable_id, EVc_BFT_CT3,  channel, EVc_COMP_ES1_HIGHI_DATA, GetData(EVc_CompCal, channel, EVc_CT3, EVc_COMP_ES1_HIGHI_DATA));
               TR_DEBUG0(TIMING_CAL, BIT_25, FALSE, "              CT3 ESH        CT3 ESL        CT3 OWH        CT3 OWL        CT3 ESLI       CT3 ESHI");
               TR_DEBUG7(TIMING_CAL, BIT_25, FALSE, "Channel %03d  %8.4fnS       %8.4fnS       %8.4fnS       %8.4fnS       %8.4fnS       %8.4fnS",
                         channel,
                         GetData(EVc_CompCal, channel, EVc_CT3, EVc_COMP_ES1_HIGH_DATA) * 1e9,
                         GetData(EVc_CompCal, channel, EVc_CT3, EVc_COMP_ES1_LOW_DATA) * 1e9,
                         GetData(EVc_CompCal, channel, EVc_CT3, EVc_COMP_OW_HIGH_DATA) * 1e9,
                         GetData(EVc_CompCal, channel, EVc_CT3, EVc_COMP_OW_LOW_DATA) * 1e9,
                         GetData(EVc_CompCal, channel, EVc_CT3, EVc_COMP_ES1_HIGHI_DATA) * 1e9,
                         GetData(EVc_CompCal, channel, EVc_CT3, EVc_COMP_ES1_LOWI_DATA) * 1e9);

               ev_bft_stuff(caltable_id, EVc_BFT_CT4,  channel, EVc_COMP_CW_LOW_DATA,   GetData(EVc_CompCal, channel, EVc_CT4, EVc_COMP_CW_LOW_DATA));
               ev_bft_stuff(caltable_id, EVc_BFT_CT4,  channel, EVc_COMP_CW_HIGH_DATA,  GetData(EVc_CompCal, channel, EVc_CT4, EVc_COMP_CW_HIGH_DATA));
               tempVal = (GetData(EVc_CompCal, channel, EVc_CT4, EVc_COMP_CW_LOW_DATA) + GetData(EVc_CompCal, channel, EVc_CT4, EVc_COMP_CW_HIGH_DATA)) / 2;
               ev_bft_stuff(caltable_id, EVc_BFT_CT4,  channel, EVc_COMP_CW_FLOAT_DATA,  tempVal);
               ev_bft_stuff(caltable_id, EVc_BFT_CT4,  channel, EVc_COMP_CW_VALID_DATA,  tempVal);

               ev_bft_stuff(caltable_id, EVc_BFT_CT4,  channel, EVc_COMP_ES2_LOW_DATA,  GetData(EVc_CompCal, channel, EVc_CT4, EVc_COMP_ES2_LOW_DATA));
               ev_bft_stuff(caltable_id, EVc_BFT_CT4,  channel, EVc_COMP_ES2_HIGH_DATA, GetData(EVc_CompCal, channel, EVc_CT4, EVc_COMP_ES2_HIGH_DATA));
               tempVal = (GetData(EVc_CompCal, channel, EVc_CT4, EVc_COMP_ES2_LOW_DATA) + GetData(EVc_CompCal, channel, EVc_CT4, EVc_COMP_ES2_HIGH_DATA)) / 2;
               ev_bft_stuff(caltable_id, EVc_BFT_CT4,  channel, EVc_COMP_ES2_FLOAT_DATA,  tempVal);
//               ev_bft_stuff(caltable_id, EVc_BFT_CT4,  channel, EVc_COMP_ES2_VALID_DATA,  tempVal);

               ev_bft_stuff(caltable_id, EVc_BFT_CT4,  channel, EVc_COMP_ES2_LOWI_DATA,  GetData(EVc_CompCal, channel, EVc_CT4, EVc_COMP_ES2_LOWI_DATA));
               ev_bft_stuff(caltable_id, EVc_BFT_CT4,  channel, EVc_COMP_ES2_HIGHI_DATA, GetData(EVc_CompCal, channel, EVc_CT4, EVc_COMP_ES2_HIGHI_DATA));
               TR_DEBUG0(TIMING_CAL, BIT_25, FALSE, "              CT4 ESH        CT4 ESL        CT4 CWH        CT4 CWL        CT4 ESLI       CT4 ESHI");
               TR_DEBUG7(TIMING_CAL, BIT_25, FALSE, "Channel %03d  %8.4fnS%       8.4fnS       %8.4fnS       %8.4fnS       %8.4fnS       %8.4fnS",
                         channel,
                         GetData(EVc_CompCal, channel, EVc_CT4, EVc_COMP_ES2_HIGH_DATA) * 1e9,
                         GetData(EVc_CompCal, channel, EVc_CT4, EVc_COMP_ES2_LOW_DATA) * 1e9,
                         GetData(EVc_CompCal, channel, EVc_CT4, EVc_COMP_CW_HIGH_DATA) * 1e9,
                         GetData(EVc_CompCal, channel, EVc_CT4, EVc_COMP_CW_LOW_DATA) * 1e9,
                         GetData(EVc_CompCal, channel, EVc_CT4, EVc_COMP_ES2_HIGHI_DATA) * 1e9,
                         GetData(EVc_CompCal, channel, EVc_CT4, EVc_COMP_ES2_LOWI_DATA) * 1e9);

//               ev_bft_stuff(caltable_id, EVc_BFT_PS_Tgen, channel, 0, GetData(EVc_PS_PinNorm, channel));
//               ev_bft_stuff(caltable_id, EVc_BFT_FPS_Tgen, channel, 0, GetData(EVc_PS_PinSync, channel));

               ev_bft_stuff(caltable_id, EVc_BFT_PinRTD, channel, 0, GetData(EVc_RTD, channel));

               if ((ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECHS) || (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX2))
               {
                  ev_bft_stuff(caltable_id, EVc_BFT_DiffDriveRF_Cal, channel, 0, (tr_float_t)GetData(EVc_DiffDriveRF_Cal, channel));
                  ev_bft_stuff(caltable_id, EVc_BFT_DiffDriveRF_Cal, channel + 1, 0, (tr_float_t)GetData(EVc_DiffDriveRF_Cal, channel + 1));
               }

               //SPR 122491  Make sure lower pin of pair has same RTD as upper if it is not used.
               if ((channel > 511) && (ev_ts->UserConfig.FX_BoardChan_Map[channel] == EVb_PECFX2))
               {
                  int32 lowerChan = channel - 512;
                  if (!PinToCal(lowerChan))
                     ev_bft_stuff(caltable_id, EVc_BFT_PinRTD, lowerChan, 0, GetData(EVc_RTD, channel));
               }

            }  //if pins_to_cal
         }  //pin loop

//base_per value
//         ev_bft_stuff(caltable_id, , brdnum, 0, FocusInfo.(brdnum));

         ev_bft_finished(caltable_id);
      }  //if valid Cal Object
   }  //if !NULL flow node.
   TR_DEBUG0(TIMING_CAL, BIT_25, FALSE, "Exit -- EVc_TCalDataClass::StuffBFT ");
}  //EVc_TCalDataClass::StuffBFT


void EVc_TCalDataClass::
UploadCtmuLB_Offsets()
{
   double CTMU_LB_Offsets[EVc_MAX_CTMUPINS];
   memset(CTMU_LB_Offsets, (char) 0, sizeof(CTMU_LB_Offsets));

   int32 pincnt = 0;
   bool installedTMU[TMU_Board_Count];

   EVm_InstalledTMUs(installedTMU);

   if (installedTMU[0] || installedTMU[1] || installedTMU[2] || installedTMU[3])
   {
      for (pincnt = 0; pincnt < EVc_MAX_CTMUPINS; pincnt++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE)
            return;

         if (CalValid(pincnt) && !FailBucket(pincnt))
            //Subtract focus lb_offset (includes user lb trace length) from system lb_offset (DCL to pogo only).
            CTMU_LB_Offsets[pincnt] = GetData(EVc_DUT_FocusLength, pincnt ) - GetData(EVc_DUT_Length, pincnt);
         else
            CTMU_LB_Offsets[pincnt] = 0;
      }  //Pin Loop
      //
      // Pass loadboard lengths into TMU driver here
       EVm_LoadLBLengths(CTMU_LB_Offsets);

   }  //if (TMU is present)
}


//InitPinRTD
//
//If the boolean "update" is TRUE this function will write the RTD value to
//what has been loaded into the rtd_norm array.  This is used when we want
//to do some remeasuring after the RTD has been calculated.
//If "update" is FALSE then the RTD value is set to default in SETUP.
//
void EVc_TCalDataClass::
InitPinRTD(boolean update)
{
   int32 pinnum;

   for (pinnum = 0; pinnum < PINS_PER_TPA; pinnum++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      if (PinToCal(pinnum))
      {
         if (update)
            write_float(FAPRTD, TCH(pinnum), rtd_norm[pinnum], __FILE__, __LINE__);
         else
         {
            if (CalType() == EVf_DiagCal)
            {
               tr_write_int(SETUP, ~pinnum, GetData(EVc_Default_RTD_Int, pinnum) | 0x1000, 0);  //Set DEFAULT RTD
            }
            else
               write_float(FAPRTD, TCH(pinnum), GetData(EVc_Default_RTD_Flt, pinnum), __FILE__, __LINE__);
         }
      }
   }
}  //EVc_TCalDataClass::InitPinRTD


//EVc_TCalDataClass::CheckBoards()
//
//This function compares the boards in TesterBoards (current tester)
//with the boards in SysInfo (loaded from file).
//If the TMBD or FACB are different, ALL tester pins will be have
//cal_valid set to false.  If a PECx is different, the tester pins
//associated with the board will have cal_valid set to false.
//
boolean EVc_TCalDataClass::
CheckBoards()
{
   int32 tempsysid, tempfileid;
   int32 startpin, stoppin, stoploop;
   int32 brdnum, pinnum;
   reg_names BdIDReg;
   boolean retval = RETURN_PASS;  //Assume OK
   int32 cal_type = CalType();


   TR_DEBUG0(TIMING_CAL, BIT_0, FALSE, "Enter -- EVc_TCalDataClass::CheckBoards");

   StuffData(EVc_TMBD_SN, GetData(EVc_TMBD_SN));  //Stuff data into file data structure
   StuffData(EVc_FACB_SN, GetData(EVc_FACB_SN));  //Stuff data into file data structure

   //If simulate mode stuff the data structures with the current board serial numbers.
   if (!diagUseHW() && (TR_DEBUG (TIMING_CAL, BIT_14, 0) == 0))
   {
      for (brdnum = 0; brdnum < EVc_MAX_GROUPS; brdnum++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

         BdIDReg = ev_name_to_reg_name("PEXBID");
         if (ev_ts->GetUserBdStatus(BdIDReg, ~0, brdnum) == INSTALLED)
         {
            if ((brdnum == 2) && (TR_DEBUG(TIMING_CAL, BIT_0, FALSE)))  //Gives us a board difference error for simulation error checking.
               StuffData(EVc_File_PEC_SN, brdnum, GetData(EVc_Tester_PEC_SN, brdnum) & 0x3FFFF);
            else  //Stuff data into file data structure
               StuffData(EVc_File_PEC_SN, brdnum, GetData(EVc_Tester_PEC_SN, brdnum));
         }
      }

      return retval;
   }  //if !diagUseHW() && !TIMING_CAL BIT_14

   for (brdnum = 0; brdnum < EVc_MAX_GROUPS; brdnum++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

      startpin = brdnum * EVc_PINS_PER_GROUP;
      stoploop = startpin + EVc_PINS_PER_GROUP;
      stoppin = stoploop - 1;

      BdIDReg	= ev_name_to_reg_name("PEXBID");
      startpin = brdnum * EVc_PINS_PER_GROUP;
      stoploop = startpin + EVc_PINS_PER_GROUP;
      stoppin = stoploop - 1;

      int slotNum = PinToTestHeadSlot(startpin); // convert board number to a testhead slot ID

      if (ev_ts->GetUserBdStatus(BdIDReg, ~0, brdnum) == INSTALLED)
      {
         tempsysid = GetData(EVc_Tester_PEC_SN, brdnum);  //Get current board info
         tempfileid = GetData(EVc_File_PEC_SN, brdnum);   //Get file board info

         if (tempsysid != tempfileid)
         {
            if (cal_type == EVf_FocusCal)
               printf("***ERROR***");
            else
               printf("           ");
            printf("  Current PEC #%d (pins %d - %d) and PEC in the sys_cal file are different!  ", slotNum, startpin, stoppin);
            if (cal_type == EVf_FocusCal)
               printf("Default calibration factors will be applied to these channels!\n");
            else
               printf("\n");
            printf("             System = S/N 0x%X -- File = S/N 0x%X\n", tempsysid, tempfileid);

            for (pinnum = startpin; pinnum < stoppin + 1; pinnum++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

               if (!PinToCal(pinnum) && CalValid(pinnum) && (CalType() != EVf_FocusCal))
                  printf("***WARNING*** Pin %3d cal has been marked as invalid and is not being calibrated!!!!\n", pinnum);
               else if (!PinToCal(pinnum))
                  printf("              Pin %3d cal has been marked as invalid!\n", pinnum);

               if (!PinToCal(pinnum))
                  CalValid(pinnum, FALSE);

               if (cal_type == EVf_FocusCal)
                  FailBucket(pinnum, TRUE);
            }
            retval = RETURN_FAIL;
         }
         else
            TR_DEBUG2(TIMING_CAL, BIT_0, FALSE, "Found a match for PEC #%2d -- ID Info =  0x%X", slotNum, tempsysid);

         StuffData(EVc_File_PEC_SN, brdnum, GetData(EVc_Tester_PEC_SN, brdnum));  //Stuff data into file data structure
         StuffData(EVc_File_BoardType, brdnum, GetData(EVc_Tester_BoardType, brdnum));  //Stuff data into file data structure

         if (ev_ts->UserConfig.FX_BoardChan_Map[brdnum * 16] == EVb_PECFX2)
         {
            //Stuff PECFX2 upper pin data with board type and serial number info
            int32 pecfx2BdNum = brdnum + 32;
            StuffData(EVc_File_PEC_SN, pecfx2BdNum, GetData(EVc_Tester_PEC_SN, brdnum));  //Stuff data into file data structure
            StuffData(EVc_File_BoardType, pecfx2BdNum, GetData(EVc_Tester_BoardType, brdnum));  //Stuff data into file data structure
         }

      }  //if PEC board is installed
      else
      {
         for (pinnum = startpin; pinnum < stoploop; pinnum++)
            if (!PinToCal(pinnum))
               CalValid(pinnum, FALSE);
      }
   }  //Group Loop

   TR_DEBUG0(TIMING_CAL, BIT_0, FALSE, "Exit -- EVc_TCalDataClass::CheckBoards");

   if (!retval)
      TCalPrims.EVc_SetErrStr("Board mismatch has been found.\n");

   return(retval);
}  //EVc_TCalDataClass::CheckBoards


#if DO_NOT_USE
void EVc_TCalDataClass::
EVc_FindMaxLB_Length()
{
   double temp_len, max_LB = -999.0;
   for (int32 channel = 0; channel < PINS_PER_TPA; channel++)
   {
      if (pins_to_cal[channel] && (!fail_bucket[channel]))
      {
         temp_len = GetData(EVc_DUT_FocusLength, channel);
         if (temp_len > max_LB)
            max_LB = temp_len;
      }
   }
   MaxLB_Length(max_LB);
}


//NOTE: This function isn't currently called.  I't being left here for future use.
void EVc_TCalDataClass::
CalcMinSearch(boolean use_mux)
{
   int32 channel, marker_num, modecnt;
   boolean usepin;
   MinimumSearchValue(999);   // reset minimum search value
   double tempdat = 999;
   EVc_MarkerData driveSearch, compSearch;

   for (channel = 0; channel < PINS_PER_TPA; channel++)
   {
      driveSearch =
         (((channel % 2) != 0) && (use_mux || MuxPin(channel))) ?
           EVc_DriveMuxSearch : EVc_DriveSearch;

      compSearch =
         (((channel % 2) != 0) && (use_mux || MuxPin(channel))) ?
           EVc_CompMuxSearch : EVc_CompSearch;

      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      usepin = FALSE;

      if (cal_type == EVf_FocusCal)
      {
         usepin = (pins_to_cal[channel] && cal_valid[channel]);  //If focus cal, normalize all pins specified by the user.
         int even_chan = channel - (channel % 2), odd_chan = even_chan + 1;
         //If other pin in pair is differential, and the even_pin isn't MUX
         //don't use this pin as it doesn't have search values.
         if ((((channel % 2) == 0) && DIFF_pins[odd_chan] && !MUX_pins[even_chan]) ||
             (((channel % 2) == 1) && DIFF_pins[even_chan] && !MUX_pins[even_chan]))
            usepin = FALSE;
      }
      else
         usepin = cal_valid[channel];  //If std cal, normalize all pins marked as valid.

      if (usepin)
      {
         if (GetData(EVc_DUT_Length, channel) > MaxLB_Length())  //Check to see if pin is the new Max_LB_Offset
            MaxLB_Length(GetData(EVc_DUT_Length, channel));

         for (marker_num = 0; marker_num < EVc_MAX_TG_DRIVE_MARKERS; marker_num++)
         {
            for (modecnt = EVc_DRIVE_RISE_SEARCH; modecnt < EVc_MAX_DRIVE_SEARCH_INDEX; modecnt++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return;

               if ((modecnt == EVc_DRIVE_ON_HIGH_SEARCH) || (modecnt == EVc_DRIVE_ON_LOW_SEARCH))
                  continue;

               if ((GetData(driveSearch, channel, marker_num, modecnt) < MinimumSearchValue()) && (!fail_bucket[channel]))
               {
                  MinimumSearchValue(GetData(driveSearch, channel, marker_num, modecnt));
               }
            }  //drive mode loop
         }  //drive marker loop

         for (marker_num = 0; marker_num < EVc_MAX_TG_COMP_MARKERS; marker_num++)
         {
            for (modecnt = 0; modecnt < EVc_MAX_COMP_SEARCH_INDEX; modecnt++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return;

               tempdat = GetData(EVc_CompSearch, channel, marker_num, modecnt);

               //SPR LTXun21566 - If any of the inverted compare searches read back as
               //zero stuff the data with the value of the non-inverted comapre search.
               //This is to guard against using an older revision cal files that doesn't
               //have these new search values.
               switch(marker_num)
               {
                  case EVc_CT1:
                  case EVc_CT3:
                  switch (modecnt)
                  {
                     case EVc_COMP_ES1_HIGHI_SEARCH:
                     if (tempdat == 0)
                     {
                        StuffData(compSearch, channel, marker_num, modecnt, GetData(compSearch, channel, marker_num, EVc_COMP_ES1_HIGH_SEARCH));
                        tempdat = GetData(compSearch, channel, marker_num, modecnt);
                     }
                     break;
                     case EVc_COMP_ES1_LOWI_SEARCH:
                     if (tempdat == 0)
                     {
                        StuffData(compSearch, channel, marker_num, modecnt, GetData(compSearch, channel, marker_num, EVc_COMP_ES1_LOW_SEARCH));
                        tempdat = GetData(compSearch, channel, marker_num, modecnt);
                     }
                     break;
                  }
                  break;
                  case EVc_CT2:
                  case EVc_CT4:
                  switch (modecnt)
                  {
                     case EVc_COMP_ES2_HIGHI_SEARCH:
                     if (tempdat == 0)
                     {
                        StuffData(compSearch, channel, marker_num, modecnt, GetData(compSearch, channel, marker_num, EVc_COMP_ES2_HIGH_SEARCH));
                        tempdat = GetData(compSearch, channel, marker_num, modecnt);
                     }
                     break;
                     case EVc_COMP_ES2_LOWI_SEARCH:
                     if (tempdat == 0)
                     {
                        StuffData(compSearch, channel, marker_num, modecnt, GetData(compSearch, channel, marker_num, EVc_COMP_ES2_LOW_SEARCH));
                        tempdat = GetData(compSearch, channel, marker_num, modecnt);
                     }
                     break;
                  }
                  break;
               }  //switch(marker_num)

               if ((tempdat < MinimumSearchValue()) && (!fail_bucket[channel]))
                  MinimumSearchValue(tempdat);

            }  //comp mode loop
         }  //comp marker loop
      }  //if (usepin)
   }  //Pin Loop
}  //EVc_TCalDataClass::CalcMinSearch()

boolean EVc_TCalDataClass::
UsePin(int32 inchan)
{
   //If focus cal, normalize all pins specified by the user.
   if ((cal_type == EVf_FocusCal) || (cal_type == EVf_FixtureCal))
   {
      boolean usepin = (PinToCal(inchan) && CalValid(inchan));
      int even_chan = inchan - (inchan % 2), odd_chan = even_chan + 1;
      //If other pin in pair is differential, and the even_pin isn't MUX
      //don't use this pin as it doesn't have search values.
      if ((((inchan % 2) == 0) && DiffPin(odd_chan) && !MuxPin(even_chan)) ||
          (((inchan % 2) == 1) && DiffPin(even_chan) && !MuxPin(even_chan)))
         return(FALSE);
      else
         return(TRUE);
   }
   else
      return(CalValid(inchan));
}  //EVc_TCalDataClass::UsePin


#endif
