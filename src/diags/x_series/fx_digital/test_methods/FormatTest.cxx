////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2006 by LTX,                 //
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
// Module:  FormatTest.cxx
//
// Purpose: TestMethod file for PECFX checker
//
// History:
//          060210  htc  Rev. 1.0  Created from PecFx_FormatTest.cpp
//          060213 -mpb- Rev. 1.1  Changed datalogger to global object.
//          060309 -mpb- Rev. 1.2  SPR 105949 - Removed global fail check per Dave B.
//          060524 -htc- Rev. 1.3  SPR 108212 - Disable global fail and cycle counter check.
//          070226 -mpb- Rev. 2.0  SPR 111920 - Remove useage of TS_Obj.
//
////////////////////////////////////////////////////////////////////////////////////

#include "FormatTest.hxx"
#include "FormatTest.mid"
#include "diagOpVar.hxx"
#include "diagRunPattern.hxx"
#include "diagLoaders.hxx"
#include "diagFindFile.hxx"
#include "PinToSlot.h"  //for PinToTestHeadSlot
#include <checker_dlog.hxx>
#include <dcv_Funcs.hxx>
#include "fxdig_check_wrappers.h"

// Put Unison header files after legacy Envision header files.  The Envision
// headers to not respect namespaces.
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter

#include "xs/XS_Utilities.h"  // For XS_VerifyPinGroup
#include "include/dev/UTLWaveformSupport.h"
#include "include/user/UnisonInclude.h"

using namespace LTXC;
using namespace DCVAPI;

// Local Utilities
//---------------------------------------------//
static void checkFailures(DiagPinInfo& pinInfo, int bd,int &NumTests, int &NumFails, const int& format, const bool& expect_failure = false, const bool& is_drive_fmt = true, boolean global_Fail = false, boolean cycle_Count = false);
static char* getFrmtName(char* fmt_name,const int& format, const bool& is_drive_fmt = true);
static  int loadFile(DiagLoaders& load, const char* PatFile, const char* TmgFile, DiagPinInfo& pinInfo, boolean noMker, dcv_Clksel refclk = Clk0, dcv_Boardtype Bdtype = dcv_PEC);    
static void safeBurst (DiagNormalRun& ExecPatt, DiagLoaders& load,char * labelName, int timeout);
static void HVrelaysetup(DiagPinInfo& pinInfo);
//--------------------------------------------//
namespace
{
   char PatternFile_arg[2][128]      = {"'PatFormatTest.pat'", "'PatFormatTest_HD.pat'"};
   char TimingFile_arg[2][128]       = {"''", "''"};
   char SequenceTable_arg[2][128]    = {"'comp_hi'", "'comp_hi_hd'"};
   char SequenceTable_1_arg[2][128]  = {"'comp_lo", "'comp_lo_hd'"};
   char SequenceTable_2_arg[2][128]  = {"'comp_mid", "'comp_mid_hd'" };
   char SequenceTable_3_arg[2][128]  = {"'comp_val", "'comp_val_hd'" };
   char SequenceTable_4_arg[2][128]  = {"'preceed_comp_old_data'", "'preceed_comp_old_data_hd'" };
   char SequenceTable_5_arg[2][128]  = {"'preceed_comp_data'", "'preceed_comp_data_hd'" };
   char SequenceTable_6_arg[2][128]  = {"'preceed_comp_old_data_n'", "'preceed_comp_old_data_n_hd'" };
   char SequenceTable_7_arg[2][128]  = {"'preceed_comp_data_n'", "'preceed_comp_data_n_hd'" };
   char SequenceTable_8_arg[2][128]  = {"'preceed_comp_1", "'preceed_comp_1_hd'"};
   char SequenceTable_9_arg[2][128]  = {"'preceed_comp_0", "'preceed_comp_0_hd'" };
   char SequenceTable_10_arg[2][128] = {"'drive_comp_data", "'drive_comp_data_hd'" };
   char SequenceTable_11_arg[2][128] = {"'drive_comp_data_n'", "'drive_comp_data_n_hd'" };
   char SequenceTable_12_arg[2][128] = {"'drive_comp_1'", "'drive_comp_1_hd'" };
   char SequenceTable_13_arg[2][128] = {"'drive_comp_0'", "'drive_comp_0_hd'" };
   char SequenceTable_14_arg[2][128] = {"'return_comp_data'", "'return_comp_data_hd'" };
   char SequenceTable_15_arg[2][128] = {"'return_comp_data_n'", "'return_comp_data_n_hd'" };
   char SequenceTable_16_arg[2][128] = {"'return_comp_1'", "'return_comp_1_hd'" };
   char SequenceTable_17_arg[2][128] = {"'return_comp_0'", "'return_comp_0_hd'" };
   dcv_Boardtype BoardType_arg[2] = {dcv_PEC16, dcv_PECFX2 };
   BaseSymbol* PreMicroflow_arg[2]  = {NULL, NULL};
   BaseSymbol* PostMicroflow_arg[2] = {NULL, NULL};

   boolean Compare_Formats_arg[2] = {FALSE, FALSE};
   boolean Drive_Pre_Data_arg[2] = {FALSE, FALSE};
   boolean Drive_Data_arg[2] = {FALSE, FALSE};
   boolean Drive_Post_Data_arg[2] = {FALSE, FALSE};

    boolean Global_Fail_arg[2] = {FALSE, FALSE};
    boolean Cycle_Count_arg[2] = {FALSE, FALSE};
    boolean NoMarkerCal_arg[2] = {TRUE, TRUE};
    dcv_Clksel RefClock_arg[2] = {Clk0, Clk0};
    int GenericInt_arg[2] = {0, 0}; //???

    int boardType = -1;
    //const char *subTstTitle[] = {"PEC16_FormatTest", "PECHD_FormatTest"};
};
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
tm_rslt FormatTest::Execute( void )
{
   XS_VerifyPinGroup(PinUT);

#if 0
   EVt_global_result = NO_TEST;
   boolean*                            TestEnable_arg       = ( boolean* )TestEnable.GetArray(); 
   EV_String*                          PatternFile_arg      = ( EV_String* )PatternFile.GetArray(); 
   EV_String*                          TimingFile_arg       = ( EV_String* )TimingFile.GetArray(); 
   EV_String*                          SequenceTable_arg    = ( EV_String* )SequenceTable.GetArray(); 
   EV_String*                          SequenceTable_1_arg  = ( EV_String* )SequenceTable_1.GetArray(); \
   EV_String*                          SequenceTable_2_arg  = ( EV_String* )SequenceTable_2.GetArray(); \
   EV_String*                          SequenceTable_3_arg  = ( EV_String* )SequenceTable_3.GetArray(); \
   EV_String*                          SequenceTable_4_arg  = ( EV_String* )SequenceTable_4.GetArray(); \
   EV_String*                          SequenceTable_5_arg  = ( EV_String* )SequenceTable_5.GetArray(); \
   EV_String*                          SequenceTable_6_arg  = ( EV_String* )SequenceTable_6.GetArray(); \
   EV_String*                          SequenceTable_7_arg  = ( EV_String* )SequenceTable_7.GetArray(); \
   EV_String*                          SequenceTable_8_arg  = ( EV_String* )SequenceTable_8.GetArray(); \
   EV_String*                          SequenceTable_9_arg  = ( EV_String* )SequenceTable_9.GetArray(); \
   EV_String*                          SequenceTable_10_arg = ( EV_String* )SequenceTable_10.GetArray(); \
   EV_String*                          SequenceTable_11_arg = ( EV_String* )SequenceTable_11.GetArray(); \
   EV_String*                          SequenceTable_12_arg = ( EV_String* )SequenceTable_12.GetArray(); \
   EV_String*                          SequenceTable_13_arg = ( EV_String* )SequenceTable_13.GetArray(); \
   EV_String*                          SequenceTable_14_arg = ( EV_String* )SequenceTable_14.GetArray(); \
   EV_String*                          SequenceTable_15_arg = ( EV_String* )SequenceTable_15.GetArray(); \
   EV_String*                          SequenceTable_16_arg = ( EV_String* )SequenceTable_16.GetArray(); \
   EV_String*                          SequenceTable_17_arg = ( EV_String* )SequenceTable_17.GetArray(); \
   boolean*                            Compare_Formats_arg  = ( boolean* )Compare_Formats.GetArray(); 
   boolean*                            Drive_Pre_Data_arg   = ( boolean* )Drive_Pre_Data.GetArray(); 
   boolean*                            Drive_Data_arg       = ( boolean* )Drive_Data.GetArray(); 
   boolean*                            Drive_Post_Data_arg  = ( boolean* )Drive_Post_Data.GetArray(); 
   boolean*                            Global_Fail_arg      = ( boolean* )Global_Fail.GetArray(); 
   boolean*                            Cycle_Count_arg      = ( boolean* )Cycle_Count.GetArray(); 
   int*                                GenericInt_arg       = ( int* )GenericInt.GetArray(); 
   int*                                GenericInt_1_arg     = ( int* )GenericInt_1.GetArray(); 
   tr_float_t*                         GenericFloat_arg     = ( tr_float_t* )GenericFloat.GetArray(); 
   const char**                        GenericFloat_unit    = GenericFloat.GetUnit(); 
   boolean*                            NoMarkerCal_arg      = ( boolean* )NoMarkerCal.GetArray(); 
   dcv_Clksel*                         RefClock_arg         = ( dcv_Clksel* )RefClock.GetArray(); 
   dcv_Boardtype*                      BoardType_arg        = ( dcv_Boardtype* )BoardType.GetArray(); 
   BaseSymbol**                        PreMicroflow_arg     = ( BaseSymbol** )PreMicroflow.GetArray(); 
   BaseSymbol**                        PostMicroflow_arg    = ( BaseSymbol** )PostMicroflow.GetArray();
#endif
   int                                NumberOfTests_arg[2] = {0, 0};  //  = ( int* )NumberOfTests.GetArray();
   int                                NumberOfFails_arg[2] = {0, 0};  //  = ( int* )NumberOfFails.GetArray();
   int                                number_of_columns    = 2;       //TestEnable.GetNumOfElements();
   int column = 0;
   const char *subTstTitle[] = {"PEC16_CheckFormat", "PECHD_CheckFormat"};


   for (column = 0; column < number_of_columns; column++)
   {
      NumberOfTests_arg[column] = 0;
      NumberOfFails_arg[column] = 0;
   }
   TotalTests = 0;
   TotalFails = 0;
   char    title[256];
   char	   msgBuff[1024];
   //char    patternPath[512];
   //int	   channel 		= 0;
   //int	   pec_slot		= 0;
   //int	   channelFailCnt	= 0;
   int	   format;
   int	   Head = 0;
   //double  patternBurstTimeOut = 2.0;  //0.3;  // 300ms seconds
   DiagNormalRun          execPatt;

   DiagPinInfo pinInfo(Head,PinUT);
   DiagOpVar   StoredState("MsdStoredState", EXPR_BOOLEAN, FALSE, __FILE__, __LINE__);
   msdStoredState(StoredState.Boolean());
   DiagLoaders load;
   NewString   PatFile;
   NewString   TmgFile;
   NewString   SeqTbleName;
   NewString   SeqTbleName1;
   NewString   SeqTbleName2;
   NewString   SeqTbleName3;
   NewString   SeqTbleName4;
   NewString   SeqTbleName5;
   NewString   SeqTbleName6;
   NewString   SeqTbleName7;
   NewString   SeqTbleName8;
   NewString   SeqTbleName9;
   NewString   SeqTbleName10;
   NewString   SeqTbleName11;
   NewString   SeqTbleName12;
   NewString   SeqTbleName13;
   NewString   SeqTbleName14;
   NewString   SeqTbleName15;
   NewString   SeqTbleName16;
   NewString   SeqTbleName17;
   DLog.SetFormat(HexFormat);
   DLog.SetParameters(1, 0, 1024);
   //sprintf(title,"digital_ck:%s",(char*)(EV_NS(evc_RunTime::GetTestObjectName())));
   sprintf(title,"digital_ck:CheckFormats");
   DLog.SetTestTitle(title);
   DLog.setTestIDIncrement(0);
   //////////////////////////////////////////////////////////////////////////////////////////////
   // Start loop //
   //////////////////////////////////////////////////////////////////////////////////////////////
   DiagSupportLib::GetTaskParameter("BoardType", boardType, dcv_PEC16);

   column = (boardType == dcv_PEC16) ? 0 : 1;
   //for (column = 0; column < number_of_columns; column++)
   {

      int timeout = GenericInt_arg[column] >= TR_NO_INT ? 0x3000 : GenericInt_arg[column];
      DiagNormalRun ExecPatt(PreMicroflow_arg[column], PostMicroflow_arg[column]);
      removeQuotes(PatternFile_arg[column], PatFile);
      removeQuotes(TimingFile_arg[column], TmgFile);
      removeQuotes(SequenceTable_arg[column], SeqTbleName);
      removeQuotes(SequenceTable_1_arg[column],  SeqTbleName1);
      removeQuotes(SequenceTable_2_arg[column],  SeqTbleName2);
      removeQuotes(SequenceTable_3_arg[column],  SeqTbleName3);
      removeQuotes(SequenceTable_4_arg[column],  SeqTbleName4);
      removeQuotes(SequenceTable_5_arg[column],  SeqTbleName5);
      removeQuotes(SequenceTable_6_arg[column],  SeqTbleName6);
      removeQuotes(SequenceTable_7_arg[column],  SeqTbleName7);
      removeQuotes(SequenceTable_8_arg[column],  SeqTbleName8);
      removeQuotes(SequenceTable_9_arg[column],  SeqTbleName9);
      removeQuotes(SequenceTable_10_arg[column], SeqTbleName10);
      removeQuotes(SequenceTable_11_arg[column], SeqTbleName11);
      removeQuotes(SequenceTable_12_arg[column], SeqTbleName12);
      removeQuotes(SequenceTable_13_arg[column], SeqTbleName13);
      removeQuotes(SequenceTable_14_arg[column], SeqTbleName14);
      removeQuotes(SequenceTable_15_arg[column], SeqTbleName15);
      removeQuotes(SequenceTable_16_arg[column], SeqTbleName16);
      removeQuotes(SequenceTable_17_arg[column], SeqTbleName17);
     
   //////////////////////////////////////////////////////////////////////////////////////////////
   // Check for test enable 
   /////////////////////////////////////////////////////////////////////////////////////////////

   //if (!TestEnable_arg[column]) continue;
   //if (tr_sp->reset_flag != EVs_RUN_MODE)
     // EVt_TM_RETURN(EVt_global_result, EVt_result_colors);

   DLog.DispSubTitle(subTstTitle[column]);
   DLog.SetFormat(HexFormat);
   DLog.SetParameters(1, 0, 1024);
   
   dclLevelInit(PinUT);
   setupMsdMode(PinUT, TRUE);

   loadFile(load, PatFile, TmgFile, pinInfo, NoMarkerCal_arg[column], RefClock_arg[column], BoardType_arg[column]); 
   //////////////////////////////////////////////////////////////////////////////////////////////
   // Test Format Test 
   //////////////////////////////////////////////////////////////////////////////////////////////
   // The format test will verify the following formats:	  
   //    MSD_DRVFMT_SBC  = 1, MSD_DRVFMT_SBCC = 2, MSD_DRVFMT_SBO = 3, MSD_DRVFMT_SBOC = 4,
   //    MSD_DRVFMT_SBZ = 5, MSD_DRVFMT_SBZC = 6, MSD_DRVFMT_PBC = 7, MSD_DRVFMT_PBCC = 8,
   //    MSD_DRVFMT_PBO = 9, MSD_DRVFMT_PBOC = 10, MSD_DRVFMT_PBZ = 11, MSD_DRVFMT_PBZC = 12,
   //    MSD_DRVFMT_NRZ = 13, MSD_DRVFMT_NRZC = 14, MSD_DRVFMT_RZ = 15, MSD_DRVFMT_RZC = 16,
   //    MSD_DRVFMT_RO = 17, MSD_DRVFMT_ROC = 18, MSD_DRVFMT_RC = 19, MSD_DRVFMT_RCC = 20,
   //    MSD_DRVFMT_MAN = 21, MSD_DRVFMT_MANC = 22, MSD_DRVFMT_CLK = 23, MSD_DRVFMT_CLKC = 24,
   //    MSD_DRVFMT_HI = 25, MSD_DRVFMT_LO = 26, MSD_DRVFMT_NUM = 27
      
   HVrelaysetup(pinInfo);

   // Enable all channel failures
   unMaskPins(PinUT);
   tr_write_int(FCMASKA, ~0, 0xffffffff, 0);

   firstFail(MSD_FIRST_FAIL_CONTINUE);	

   ///////////////////Compare Formats///////////////////////////
   //MSD_CMPFMT_PAT = 1, MSD_CMPFMT_HI = 2, MSD_CMPFMT_LO = 3, MSD_CMPFMT_MID = 4 ,
   //MSD_CMPFMT_VAL = 5, MSD_CMPFMT_OFF = 6
   /////////////////////////////////////////////////////////////

   if (Compare_Formats_arg[column])
   {
      // Burst the pattern based on the different COMPARE format and verify data BEFORE the drive END edge
      DLog.setTestIDIncrement(0);
      DLog.Printf("       Compare Formats Test\n");

      for (format = MSD_CMPFMT_PAT; format < MSD_CMPFMT_NUM; format++)
         //We are testing MSD_CMPFMT_PAT format fo falures here 
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);

         sprintf(msgBuff,"MSD_DRVFMT_NRZ.\n");
         BreakInTest::create()->now(msgBuff);
         switch (format) 
         {
            case MSD_CMPFMT_HI: 
            case MSD_CMPFMT_OFF:
            case MSD_CMPFMT_PAT:
            safeBurst(ExecPatt, load, SeqTbleName, timeout);
            break;
            case MSD_CMPFMT_LO: 
            safeBurst(ExecPatt, load, SeqTbleName1, timeout);
            break;
            case MSD_CMPFMT_MID:
            safeBurst(ExecPatt, load, SeqTbleName2, timeout);
            break;
            case MSD_CMPFMT_VAL:
            safeBurst(ExecPatt, load, SeqTbleName3, timeout);
            break;
            default:
            continue;
         } // switch

         if(format == MSD_CMPFMT_PAT)
            checkFailures(pinInfo,BdEnumToBd(BoardType_arg[column]),NumberOfTests_arg[column], NumberOfFails_arg[column],format,true,false,Global_Fail_arg[column],Cycle_Count_arg[column]);
         else
            checkFailures(pinInfo,BdEnumToBd(BoardType_arg[column]),NumberOfTests_arg[column], NumberOfFails_arg[column],format,false,false,Global_Fail_arg[column],Cycle_Count_arg[column]);
      } // for format
      DLog.setTestIDIncrement(1);
   }  //Compare_Formats

   /////////////////////////////////////////////////
   //////////////// Drive formats///////////////////
   /////////////////////////////////////////////////

   if (Drive_Pre_Data_arg[column])
   {
      // Burst the pattern based on the format and verify data BEFORE the drive start edge (pre-data test)
      DLog.Printf("       Drive Pre-Data Test\n");
      DLog.setTestIDIncrement(0);

      for (format = MSD_DRVFMT_SBC; format < MSD_DRVFMT_NUM; format++) 
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);

         sprintf(msgBuff,"MSD_DRVFMT.\n");
         BreakInTest::create()->now(msgBuff);
         switch (format) 
         {
            case MSD_DRVFMT_NRZ:
            case MSD_DRVFMT_RCC: 
            case MSD_DRVFMT_MAN: 
            safeBurst(ExecPatt, load, SeqTbleName4, timeout);
            break;
            case MSD_DRVFMT_SBCC: 
            case MSD_DRVFMT_PBCC: 
            safeBurst(ExecPatt, load, SeqTbleName5, timeout);
            break;
            case MSD_DRVFMT_NRZC: 
            case MSD_DRVFMT_RC: 
            case MSD_DRVFMT_MANC:
            safeBurst(ExecPatt, load, SeqTbleName6, timeout);
            break;
            case MSD_DRVFMT_SBC: 
            case MSD_DRVFMT_PBC:
            safeBurst(ExecPatt, load, SeqTbleName7, timeout);
            break;
            case MSD_DRVFMT_HI: 
            case MSD_DRVFMT_RZC: 
            case MSD_DRVFMT_RO: 
            case MSD_DRVFMT_CLKC: 
            case MSD_DRVFMT_SBO: 
            case MSD_DRVFMT_SBZC: 
            case MSD_DRVFMT_PBO: 
            case MSD_DRVFMT_PBZC:
            safeBurst(ExecPatt, load, SeqTbleName8, timeout);
            break;
            case MSD_DRVFMT_LO: 
            case MSD_DRVFMT_RZ: 
            case MSD_DRVFMT_ROC: 
            case MSD_DRVFMT_CLK: 
            case MSD_DRVFMT_SBOC: 
            case MSD_DRVFMT_SBZ: 
            case MSD_DRVFMT_PBOC: 
            case MSD_DRVFMT_PBZ: 
            safeBurst(ExecPatt, load, SeqTbleName9, timeout);
            break;
            default:
               continue;
         } // switch

         checkFailures(pinInfo,BdEnumToBd(BoardType_arg[column]), NumberOfTests_arg[column], NumberOfFails_arg[column],(const MSD_DRVFMT)format,false,true,Global_Fail_arg[column],Cycle_Count_arg[column]);

      } // for format
      DLog.setTestIDIncrement(1);
   }  // Drive_Pre_Data

   if (Drive_Data_arg[column])
   {
      // Burst the pattern based on the format and verify data BEFORE the drive end edge (data test)
      DLog.Printf("       Drive Data Test\n");
      DLog.setTestIDIncrement(0);

      for (format = MSD_DRVFMT_SBC; format < MSD_DRVFMT_NUM; format++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);

         sprintf(msgBuff,"MSD_DRVFMT.\n");
         BreakInTest::create()->now(msgBuff);
         switch (format) 
         {
            case MSD_DRVFMT_SBC:
            case MSD_DRVFMT_SBO:
            case MSD_DRVFMT_SBZ:
            case MSD_DRVFMT_PBC:
            case MSD_DRVFMT_PBO:
            case MSD_DRVFMT_PBZ:
            case MSD_DRVFMT_RC:
            case MSD_DRVFMT_NRZ:
            case MSD_DRVFMT_RZ:
            case MSD_DRVFMT_RO:
            case MSD_DRVFMT_MANC:
            safeBurst(ExecPatt, load, SeqTbleName10, timeout);
            break;
            case MSD_DRVFMT_SBCC:
            case MSD_DRVFMT_SBOC:
            case MSD_DRVFMT_SBZC:
            case MSD_DRVFMT_PBCC:
            case MSD_DRVFMT_PBOC:
            case MSD_DRVFMT_PBZC:
            case MSD_DRVFMT_RCC:
            case MSD_DRVFMT_NRZC:
            case MSD_DRVFMT_RZC:
            case MSD_DRVFMT_ROC:
            case MSD_DRVFMT_MAN:
            safeBurst(ExecPatt, load, SeqTbleName11, timeout);
            break;
            case MSD_DRVFMT_CLK:
            case MSD_DRVFMT_HI:
            safeBurst(ExecPatt, load, SeqTbleName12, timeout);
            break;
            case MSD_DRVFMT_CLKC:
            case MSD_DRVFMT_LO:
            safeBurst(ExecPatt, load, SeqTbleName13, timeout);
            break;
            default:
            safeBurst(ExecPatt, load, SeqTbleName10, timeout);
            break;
         } // switch format

         checkFailures(pinInfo,BdEnumToBd(BoardType_arg[column]),NumberOfTests_arg[column], NumberOfFails_arg[column],format,false,true,Global_Fail_arg[column],Cycle_Count_arg[column]);

      } // for format
      DLog.setTestIDIncrement(1);
   }  //Drive_Pre_Data

   if (Drive_Post_Data_arg[column])
   {
      // Burst the pattern based on the format and verify data AFTER the drive end edge (post-data test)
      DLog.Printf("       Drive Post-Data Test\n");
      DLog.setTestIDIncrement(0);

      for (format = MSD_DRVFMT_SBC; format < MSD_DRVFMT_NUM; format++) 
      {

         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);

         sprintf(msgBuff,"MSD_DRVFMT.\n");
         BreakInTest::create()->now(msgBuff);
         switch (format) 
         {
            case MSD_DRVFMT_PBC: 
            case MSD_DRVFMT_PBO: 
            case MSD_DRVFMT_PBZ: 
            case MSD_DRVFMT_SBCC: 
            case MSD_DRVFMT_RCC: 
            case MSD_DRVFMT_NRZ: 
            case MSD_DRVFMT_MAN:
            safeBurst(ExecPatt, load, SeqTbleName14, timeout);
            break;
            case MSD_DRVFMT_PBCC: 
            case MSD_DRVFMT_PBOC: 
            case MSD_DRVFMT_PBZC: 
            case MSD_DRVFMT_SBC: 
            case MSD_DRVFMT_RC:
            case MSD_DRVFMT_MANC:
            case MSD_DRVFMT_NRZC:
            safeBurst(ExecPatt, load, SeqTbleName15, timeout);
            break;
            case MSD_DRVFMT_SBO: 
            case MSD_DRVFMT_SBZC: 
            case MSD_DRVFMT_RO: 
            case MSD_DRVFMT_HI: 
            case MSD_DRVFMT_RZC: 
            case MSD_DRVFMT_CLKC: 
            safeBurst(ExecPatt, load, SeqTbleName16, timeout);
            break;
            case MSD_DRVFMT_SBOC: 
            case MSD_DRVFMT_SBZ: 
            case MSD_DRVFMT_RZ: 
            case MSD_DRVFMT_CLK: 
            case MSD_DRVFMT_ROC: 
            case MSD_DRVFMT_LO:
            safeBurst(ExecPatt, load, SeqTbleName17, timeout);
            break;
            default:
            safeBurst(ExecPatt, load, SeqTbleName10, timeout);
            break;
         } // switch

         checkFailures(pinInfo,BdEnumToBd(BoardType_arg[column]), NumberOfTests_arg[column], NumberOfFails_arg[column],format,false,true,Global_Fail_arg[column],Cycle_Count_arg[column]);

      } // for format
      DLog.setTestIDIncrement(1);
   }  //Drive_Post_Data

   // Clean up
   forceIdle();
   disconnectRelays();

   /////////////////////////////////////////////////////////////////////////////////
   // Clean up and pattern unload
   /////////////////////////////////////////////////////////////////////////////////

   /////////////////////////////////////////////////////////////////////////////////
   // DLOG Final Test results
   /////////////////////////////////////////////////////////////////////////////////
   TotalTests += NumberOfTests_arg[column];
   TotalFails += NumberOfFails_arg[column];
   //DLog.DisplayFailPins();
   }
   //DLog.DisplayTestSummary();

  // EVt_global_result = TotalTests <= 0 ? NO_TEST : TotalFails <= 0 ? PASS : FAIL;
   return((tm_rslt)FALSE);
   //EVt_TM_RETURN(EVt_global_result, EVt_result_colors);
} // FormatTest::Execute */

void FormatTest::setupTask(evc_Pgid testPins)
{
    PinUT = testPins;
}

void MsdFormatsChk::TaskSetup(const utl_IPinML&)
{
    bool tmpBool;

    if (DiagSupportLib::GetCharParameter("CompareFormats", tmpBool))
    { Compare_Formats_arg[0] = Compare_Formats_arg[1] = tmpBool; }
    else
    { Compare_Formats_arg[0] = Compare_Formats_arg[1] = false; }

    if (DiagSupportLib::GetCharParameter("DrivePreData", tmpBool))
    { Drive_Pre_Data_arg[0] = Drive_Pre_Data_arg[1] = tmpBool; }
    else
    { Drive_Pre_Data_arg[0] = Drive_Pre_Data_arg[1] = false; }

    if (DiagSupportLib::GetCharParameter("DriveData", tmpBool))
    { Drive_Data_arg[0] = Drive_Data_arg[1] = tmpBool; }
    else
    { Drive_Data_arg[0] = Drive_Data_arg[1] = false; }

    if (DiagSupportLib::GetCharParameter("DrivePostData", tmpBool))
    { Drive_Post_Data_arg[0] = Drive_Post_Data_arg[1] = tmpBool; }
    else
    { Drive_Post_Data_arg[0] = Drive_Post_Data_arg[1] = false; }
}

void MsdFormatsChk::TaskCleanup(const utl_IPinML& iPins)
{
   std::unique_ptr<FormatTest> inst(new FormatTest);

   inst->setupTask(iPins.GetPgid());
   inst->Reset();
}

//////////////////////////////////////
// Local functions                  //
//----------------------------------//


static void checkFailures(DiagPinInfo& pinInfo,int bd, int &NumTests, int &NumFails, const int& format, const bool& expect_failure, const bool& is_drive_fmt, boolean global_Fail,boolean cycle_Count)
{
   char	buff[128], slot_num_buff[128];
   char fmt_name [12];
   int  pec_slot = -1;
   int  result, pinNum, cycle_count = 0, i = 0, pin = 0;
   int  fail_flag, chan_failure = 0, globalFail = 0;
   int expected = (expect_failure == TRUE) ? 1 : 0; 
   int32 globalFailmask = 0x10001;
   int entries = Entries(pinInfo, bd);

   DLog.SetParameters(1, 0, 1024);

   getFrmtName(fmt_name,format,is_drive_fmt);
   sprintf (buff,"        Format %s ...\n", fmt_name );
   if(global_Fail)
   {
      sprintf (buff,"            Global fail " );
      for (i = 0; i < entries; i++) 
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) break;
         
         pin = pinAvailable(pinInfo, i, bd);               
         if (pin%PINS_PER_PE != 0) continue;
         
         globalFail = tr_sp->hwp_to_hw ? 
                      ((tr_read_int(TPA_0, TSFS, ~pin, 0) & globalFailmask) ? 1 : 0) : 
                      expected;
         if (!DLog.Equal(pin, globalFail, expected, buff))
         {
            strcat(buff, " - Halt On Test!");
            DLog.HaltOnTest(buff);
            NumTests++;
            NumFails++;
         }
         else
         {
            strcat(buff, " - Halt On Test!");
            DLog.HaltOnTest(buff);
            NumTests++;
         }
      }
   }
   // Read Cycle Counter
   if(cycle_Count)
   {
      sprintf(buff, "            Cycle Count ");
      for (i = 0; i < entries; i++) 
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) break;
         
         pin = pinAvailable(pinInfo, i, bd);               
         if (pin%PINS_PER_PE != 0) continue;
         
         cycle_count = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, _TSTCA16, ~pin, 0) : 2;
         
         if (!DLog.Above(pin, cycle_count, 1 , buff))
         {
            strcat(buff, " - Halt On Error!");
            DLog.HaltOnError(buff);
            NumTests++;
            NumFails++;
         }
         else
            
         {
            strcat(buff, " - Halt On Test!");
            DLog.HaltOnTest(buff);
            NumTests++;
         }
      }
   }
   for (pinNum = 0; pinNum < entries; pinNum++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return;

      pin = pinAvailable(pinInfo, pinNum, bd);               

      result = ((tr_read_int(TPA_0, PFCNT, ~pin, 0) !=0) && expect_failure) ? 1 : 0 ;     
      fail_flag = (tr_read_int(TPA_0, FAFPIN, ~pin, 0) & (1 << (pin % PINS_PER_PE))) ? 1 : 0;
      
      chan_failure = tr_sp->hwp_to_hw ? (result & fail_flag) : expected;

      pec_slot = PinToTestHeadSlot(pin);
      sprintf (slot_num_buff, "PecFx in SLOT %d, CH %d", pec_slot, pin % PINS_PER_PE);

      if (!DLog.Equal(pin, chan_failure, expected, slot_num_buff))
      {
         DLog.HaltOnError("Format Test: - Halt On Error!");
         NumTests++;
         NumFails++;
      }
      else
      {
         DLog.HaltOnTest("Format Test:  - Halt On Test!");
         NumTests++;
      }
   }
}  //checkFailures


static char* getFrmtName(char* fmt_name,const int& format, const bool& is_drive_fmt)
{
   //bool globalFail = FALSE;
   //    MSD_DRVFMT_SBC  = 1, MSD_DRVFMT_SBCC = 2, MSD_DRVFMT_SBO = 3, MSD_DRVFMT_SBOC = 4,
   //    MSD_DRVFMT_SBZ = 5, MSD_DRVFMT_SBZC = 6, MSD_DRVFMT_PBC = 7, MSD_DRVFMT_PBCC = 8,
   //    MSD_DRVFMT_PBO = 9, MSD_DRVFMT_PBOC = 10, MSD_DRVFMT_PBZ = 11, MSD_DRVFMT_PBZC = 12,
   //    MSD_DRVFMT_NRZ = 13, MSD_DRVFMT_NRZC = 14, MSD_DRVFMT_RZ = 15, MSD_DRVFMT_RZC = 16,
   //    MSD_DRVFMT_RO = 17, MSD_DRVFMT_ROC = 18, MSD_DRVFMT_RC = 19, MSD_DRVFMT_RCC = 20,
   //    MSD_DRVFMT_MAN = 21, MSD_DRVFMT_MANC = 22, MSD_DRVFMT_CLK = 23, MSD_DRVFMT_CLKC = 24,
   //    MSD_DRVFMT_HI = 25, MSD_DRVFMT_LO = 26, MSD_DRVFMT_NUM = 27
   
   char FTMS_NAME[][12] = {
      "",
      "SBC","SBCC", "SBO", "SBOC", "SBZ", "SBZC",
      "PBC", "PBCC", "PBO", "PBOC", "PBZ", "PBZC",
      "NRZ", "NRZC", "RZ", "RZC", "RO", "ROC",
      "RC", "RCC", "MAN", "MANC", "CLK", "CLKC",
      "HI", "LO"
   };
   //MSD_CMPFMT_PAT = 1, MSD_CMPFMT_HI = 2, MSD_CMPFMT_LO = 3, MSD_CMPFMT_MID = 4 ,
   //MSD_CMPFMT_VAL = 5, MSD_CMPFMT_OFF = 6
   char CMP_FTMS_NAME[][12] = {
      "",
      "CMP_PAT","CMP_HI", "CMP_LO", "CMP_MID", "CMP_VAL", "CMP_OFF"
   };

   if (is_drive_fmt)
      sprintf(fmt_name,"%s",FTMS_NAME[format]);
   else
      sprintf(fmt_name,"%s",CMP_FTMS_NAME[format]);

   return fmt_name;
}  //getFrmtName


//*********************************************************************************/
//*********************************Local Function**********************************/
//*********************************************************************************/

int loadFile(DiagLoaders& load, const char* PatFile, const char* TmgFile, DiagPinInfo& pinInfo, boolean noMker, dcv_Clksel refclk, dcv_Boardtype Bdtype) { 

   boolean  loaded = FALSE; 

  // **************************************************************************************
  // *  Load the Pattern, Timing and sequence table Objects
  // **************************************************************************************

   loaded = load.both(PatFile, &pinInfo, TmgFile, noMker, refclk, BdEnumToBd(Bdtype));

   return loaded ;
}

void safeBurst (DiagNormalRun& ExecPatt, DiagLoaders& load,char * labelName, int timeout)
{
  
   load.setSequence(labelName);
   ExecPatt.start(timeout);
} // burstHere

void HVrelaysetup(DiagPinInfo& pinInfo)
{
      write_int(PERLY, getValidPins(pinInfo, 2), 0x3300, 0);
}


//------------------------------------------------------------------------------
void FormatTest::MakeReady( EVt_MethodStages  )
{
} // FormatTest::MakeReady */

//------------------------------------------------------------------------------
void FormatTest::StartUp( void )
{
} // FormatTest::StartUp */

//------------------------------------------------------------------------------
boolean FormatTest::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // FormatTest::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue FormatTest::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // FormatTest::RTParamCheck */

//------------------------------------------------------------------------------
void FormatTest::Reset( void )
{
} // FormatTest::Reset */

//------------------------------------------------------------------------------
void FormatTest::Release( void )
{
} // FormatTest::Release */

//------------------------------------------------------------------------------
void FormatTest::Help( void )
{
} // FormatTest::Help */

//------------------------------------------------------------------------------
void FormatTest::ProgramLoad( void )
{
} // FormatTest::ProgramLoad */

//------------------------------------------------------------------------------
void FormatTest::ProgramUnLoad( void )
{
} // FormatTest::ProgramUnLoad */

//------------------------------------------------------------------------------
void FormatTest::ProcessStart( void )
{
} // FormatTest::ProcessStart */

//------------------------------------------------------------------------------
void FormatTest::ProcessEnd( void )
{
} // FormatTest::ProcessEnd */

//------------------------------------------------------------------------------
void FormatTest::ResetRecover( void )
{
} // FormatTest::ResetRecover */

//------------------------------------------------------------------------------
const char* FormatTest::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // FormatTest::CompileDate */

