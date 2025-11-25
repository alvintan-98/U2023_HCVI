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
// Module:  PatCpmDr.cxx (was PecFx_PatCpmDrCmpTest.cpp)
//
// Purpose: TestMethod file for CPM Drive checker
//
// Authors:   	Bojan Rip, Dave Boudreau
// 
// Description:	This module verifies the ability to burst a drive/compare pattern from 
//    			Control Pattern Memory (CPM).
// 
//    			The test is performed as a 4 step process.
//    				1) Verify drive & compare without fails.
//    				2) Verify drive and compare with fails.
//    				3) Verify mask mode without fails
//    				4) Verify mask mode with fails
// 
//    			Verify drive & compare without fails:
//    				Each channel is tested for drive and compare data.  No failures are expected.
// 
//    			Verify drive & compare with fails:
//    				Each channel is tested for drive and compare data.  Failures are expected on each channel
// 
//    			Verify mask mode without fails:
//    				Mask mode vectors are enabled in the pattern to prevent failures from being detected.
//    				The compares during these mask mode enabled vectors would normally have passed and 
//    				should continue to pass.  All 16 channels are verified simultaneously.
// 
//    			Verify mask mode with fails:
//    				Mask mode vectors are enabled in the pattern to prevent failures from being detected.
//    				The compares during these mask mode enabled vectors would normally have caused failures.
//    				All 16 channels are verified simultaneously.
// 
//    			Each channel is verfied against itself thru the use of timing sets and the ability
//    			to drive data from period N into period N+1.  The drive data of a channel driven 
//    			into period N+1 is compared to itself also in period N+1.
// 
//    			In each step, the global fail (ReadGlobalFail), the read channel fails (ReadFails), and the 
//    			read channel fail counters (ReadFailCount) are verified.
//                
// 
// CURRENT VERSION  2.6
// 
// ---------------------------------------------------------------------------------------------------------
// Revision History:
// 
//    04/04/2005   1.0    Initial revision                                        David L. Boudreau
//    04/11/2005   1.1    Added init routine                                      Bojan Rip
//    04/12/2005   1.2    Added Waveset memory clear routine                      Bojan Rip
//    04/13/2005   1.3    Added Patgen init                                       Bojan Rip
//    04/18/2005   1.4    Added ClearPeriodsetMemories fn                         Bojan Rip
//    04/19/2005   1.5    Converted timing setup to use new APIs from Todor       Bojan Rip
//    04/25/2005   1.6    Added system reset code                                 Bojan Rip
//    05/03/2005   1.7    Added manual Global fail processing                     Bojan Rip
//    05/05/2005   1.8    Switched back to API for Global fail processing         Bojan Rip
//    05/06/2005   1.9    Modified mask mode test behaviour to match h/w          Bojan Rip
//    05/09/2005   2.0    Global fail mask set via API, added more tests          Bojan Rip
//    05/17/2005   2.1    Enhanced SafeBurst to report burst errors               Bojan Rip
//    05/19/2005   2.2    Added PecFx_Initialize call to end of test for          Bojan Rip
//                        stability of next in line test                               
//    05/26/2005   2.3    Added pass_loop test that uses loop counters            Bojan Rip
//    06/03/2005   2.4    Changed to DCV_SS mode of tr_system_reset               Bojan Rip
//    08/01/2005   2.5    Added PRESERVE_SEGMENTS switch to safeburst()           Bojan Rip
//    08/08/2005   2.6    Updated final test status output                        Bojan Rip
// ---------------------------------------------------------------------------------------------------------
// History after conversion to TM:
//          051213  htc  Rev. 1.0  Created from PecFx_PatCpmDrCmpTest.cpp
//          060203 -mpb- Rev. 1.1  Changed datalogger to global object.
//          060524 -htc- Rev. 1.2  SPR 108212 - Disable global fail and cycle counter check.
//
////////////////////////////////////////////////////////////////////////////////////

#include "PatCpmDr.hxx"
#include "PatCpmDr.mid"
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
static  int loadFile(DiagLoaders& load, const char* PatFile, const char* TmgFile, const char* Sequence, DiagPinInfo& pinInfo, boolean noMker, dcv_Clksel refclk = Clk0, dcv_Boardtype Bdtype = dcv_PEC);    
static void unmaskTestedPins(DiagPinInfo& pinInfo, int bd);
static void maskAllPins(DiagPinInfo& pinInfo);
static void HVrelaysetup(DiagPinInfo& pinInfo);

namespace
{
   char PatternFile_arg[2][128] = {"'PatCpmDrCmpTest.pat'", "'PatCpmDrCmpTest_HD.pat'"};
   char TimingFile_arg[2][128] = {"''", "''"};
   char SequenceTable_arg[2][128] = {"'pass'", "'pass_HD'"};
   char SequenceTable_1_arg[2][128] = {"'pass_j", "'pass_j_HD'"};
   char SequenceTable_2_arg[2][128] = {"'pass_loop", "pass_loop_HD'" };
   char SequenceTable_3_arg[2][128] = {"'fail1", "fail1_HD'" };
   char SequenceTable_4_arg[2][128] = {"'fail2", "fail2_HD'" };
   char SequenceTable_5_arg[2][128] = {"'fail4", "fail4_HD'" };
   char SequenceTable_6_arg[2][128] = {"'mask_no_fails'", "'mask_no_fails_HD'" };
   char SequenceTable_7_arg[2][128] = {"'mask_with_fails'", "'mask_with_fails_HD'" };
   dcv_Boardtype BoardType_arg[2] = {dcv_PEC16, dcv_PECFX2 };
   BaseSymbol* PreMicroflow_arg[2]  = {NULL, NULL};
   BaseSymbol* PostMicroflow_arg[2] = {NULL, NULL};

   boolean No_Fails_arg[2] = {FALSE, FALSE};
   boolean No_Fails_Loop_Counter_arg[2] = {FALSE, FALSE};
   boolean With_Fails_1_arg[2] = {FALSE, FALSE};
   boolean With_Fails_2_arg[2] = {FALSE, FALSE};
   boolean With_Fails_3_arg[2] = {FALSE, FALSE};
   boolean Mask_No_Fails_arg[2] = {FALSE, FALSE};
   boolean Mask_With_Fails_arg[2] = {FALSE, FALSE};
   boolean No_Fails_2_arg[2] = {FALSE, FALSE};

    boolean Global_Fail_arg[2] = {FALSE, FALSE};
    boolean Cycle_Count_arg[2] = {FALSE, FALSE};
    boolean NoMarkerCal_arg[2] = {TRUE, TRUE};
    dcv_Clksel RefClock_arg[2] = {Clk0, Clk0};
    int GenericInt_arg[2] = {0, 0}; //???

    int boardType = -1;
    const char *subTstTitle[] = {"PEC16_CpmDrive", "PECHD_CpmDrive"};
};

//------------------------------------------------------------------------------
tm_rslt PatCpmDr::Execute( void )
{

   XS_VerifyPinGroup(PinUT);

// Initialization //

#if 0   
   EVt_global_result = NO_TEST;
   boolean*                            TestEnable_arg       = ( boolean* )TestEnable.GetArray(); 
   EV_String*                          PatternFile_arg      = ( EV_String* )PatternFile.GetArray(); 
   EV_String*                          TimingFile_arg       = ( EV_String* )TimingFile.GetArray(); 
   boolean*                            No_Fails_arg         = ( boolean* )No_Fails.GetArray(); 
   boolean*                            No_Fails_Loop_Counter_arg = ( boolean* )No_Fails_Loop_Counter.GetArray(); 
   boolean*                            With_Fails_1_arg     = ( boolean* )With_Fails_1.GetArray(); 
   boolean*                            With_Fails_2_arg     = ( boolean* )With_Fails_2.GetArray(); 
   boolean*                            With_Fails_3_arg     = ( boolean* )With_Fails_3.GetArray(); 
   boolean*                            Mask_No_Fails_arg    = ( boolean* )Mask_No_Fails.GetArray(); 
   boolean*                            Mask_With_Fails_arg  = ( boolean* )Mask_With_Fails.GetArray(); 
   boolean*                            No_Fails_2_arg       = ( boolean* )No_Fails_2.GetArray(); 
   boolean*                            Global_Fail_arg      = ( boolean* )Global_Fail.GetArray(); 
   boolean*                            Cycle_Count_arg      = ( boolean* )Cycle_Count.GetArray(); 
   EV_String*                          SequenceTable_arg    = ( EV_String* )SequenceTable.GetArray(); 
   EV_String*                          SequenceTable_1_arg  = ( EV_String* )SequenceTable_1.GetArray(); 
   EV_String*                          SequenceTable_2_arg  = ( EV_String* )SequenceTable_2.GetArray();
   EV_String*                          SequenceTable_3_arg  = ( EV_String* )SequenceTable_3.GetArray(); 
   EV_String*                          SequenceTable_4_arg  = ( EV_String* )SequenceTable_4.GetArray(); 
   EV_String*                          SequenceTable_5_arg  = ( EV_String* )SequenceTable_5.GetArray(); 
   EV_String*                          SequenceTable_6_arg  = ( EV_String* )SequenceTable_6.GetArray(); 
   EV_String*                          SequenceTable_7_arg  = ( EV_String* )SequenceTable_7.GetArray(); 
   int*                                GenericInt_arg       = ( int* )GenericInt.GetArray(); 
//   int*                                GenericInt_1_arg     = ( int* )GenericInt_1.GetArray(); 
//   tr_float_t*                         GenericFloat_arg     = ( tr_float_t* )GenericFloat.GetArray(); 
//   const char**                        GenericFloat_unit    = GenericFloat.GetUnit(); 
   BaseSymbol**                        PreMicroflow_arg     = ( BaseSymbol** )PreMicroflow.GetArray(); 
   BaseSymbol**                        PostMicroflow_arg    = ( BaseSymbol** )PostMicroflow.GetArray(); 
   boolean*                            NoMarkerCal_arg      = ( boolean* )NoMarkerCal.GetArray(); 
   dcv_Clksel*                         RefClock_arg         = ( dcv_Clksel* )RefClock.GetArray(); 
   dcv_Boardtype*                      BoardType_arg        = ( dcv_Boardtype* )BoardType.GetArray(); 
#endif

   int                                NumberOfTests_arg[2] = {0, 0};  //  = ( int* )NumberOfTests.GetArray(); 
   int                                NumberOfFails_arg[2] = {0, 0};  //  = ( int* )NumberOfFails.GetArray(); 
   int                                 number_of_columns    = 2;  //TestEnable.GetNumOfElements();

   int column = 0;

   for (column = 0; column < number_of_columns; column++)
   {
      NumberOfTests_arg[column] = 0;
      NumberOfFails_arg[column] = 0;
   }
   TotalTests = 0;
   TotalFails = 0;
   char  title[256];
   char	 slotNumBuff[1024];
   char	 msgBuff[1024];
   char	 msgBuff2[1024];
   int	 pec_slot	= 0;
   int   channelFailed  = 0;
   int	 channelFailCnt	= 0;
   int	 i = 0, pin = 0;
   int	 Head = 0;
   int32 cycle_count = 0;
   int   globalFail  = 0;
   int32 globalFailmask = 0x10001;
//   int   globalCount = 0;
   int32 expected0 = 0;
   int32 expected1 = 1;
   int32 expected2 = 2;
   int32 expected4 = 4;
   NewString     PatFile;
   NewString     TmgFile;
   NewString     SeqTbleName;
   NewString     SeqTbleName1;
   NewString     SeqTbleName2;
   NewString     SeqTbleName3;
   NewString     SeqTbleName4;
   NewString     SeqTbleName5;
   NewString     SeqTbleName6;
   NewString     SeqTbleName7;
   DiagNormalRun  execPatt;
   ev_multi_int32 mval;
   DiagPinInfo    pinInfo(Head,PinUT);
   DiagOpVar      StoredState("MsdStoredState", EXPR_BOOLEAN, FALSE, __FILE__, __LINE__);
   msdStoredState(StoredState.Boolean());
   DiagLoaders load;

   sprintf(title,"digital_ck:CpmDrive");  //%s",(char*)(EV_NS(evc_RunTime::GetTestObjectName())));
   DLog.SetTestTitle(title);
   DLog.setTestIDIncrement(0);

   maskAllPins(pinInfo);
   HVrelaysetup(pinInfo);

   dclLevelInit(PinUT);
   setupMsdMode(PinUT, TRUE);

   //////////////////////////////////////////////////////////////////////////////////////////////
   // Start loop //
   //////////////////////////////////////////////////////////////////////////////////////////////

   DiagSupportLib::GetTaskParameter("BoardType", boardType, dcv_PEC16);

   column = (boardType == dcv_PEC16) ? 0 : 1;

//   for (column = 0; column < number_of_columns; column++)
   {
      
      //////////////////////////////////////////////////////////////////////////////////////////////
      // Check for test enable 
      /////////////////////////////////////////////////////////////////////////////////////////////
      
      DLog.DispSubTitle(subTstTitle[column]);
      DLog.SetFormat(HexFormat);
      DLog.SetParameters(1, 0, 1024);

      DiagNormalRun ExecPatt(PreMicroflow_arg[column], PostMicroflow_arg[column]);
      removeQuotes(PatternFile_arg[column], PatFile);
      removeQuotes(TimingFile_arg[column], TmgFile);
      removeQuotes(SequenceTable_arg[column], SeqTbleName);
      removeQuotes(SequenceTable_1_arg[column], SeqTbleName1);
      removeQuotes(SequenceTable_2_arg[column], SeqTbleName2);
      removeQuotes(SequenceTable_3_arg[column], SeqTbleName3);
      removeQuotes(SequenceTable_4_arg[column], SeqTbleName4);
      removeQuotes(SequenceTable_5_arg[column], SeqTbleName5);
      removeQuotes(SequenceTable_6_arg[column], SeqTbleName6);
      removeQuotes(SequenceTable_7_arg[column], SeqTbleName7);
      
      loadFile(load, PatFile, TmgFile,SeqTbleName, pinInfo, NoMarkerCal_arg[column], RefClock_arg[column], BoardType_arg[column]); 
      int entries = Entries(pinInfo, BdEnumToBd(BoardType_arg[column]));
      unmaskTestedPins(pinInfo, BdEnumToBd(BoardType_arg[column]));        

      if (No_Fails_arg[column])
      {
         //////////////////////////////////////////////////////////////////////////////////////////////
         // Test #1 - Verify drive & compare without fails
         //////////////////////////////////////////////////////////////////////////////////////////////
         DLog.Printf("       Pec CPM Drive/Compare: No Fails\n");
         DLog.setTestIDIncrement(0);
         // Run the pattern at the "pass" label.  All channels should pass
         load.setSequence(SeqTbleName);
         ExecPatt.start(GenericInt_arg[column] >= TR_NO_INT ? 0x3000 : GenericInt_arg[column]);
         
         // Read Cycle Counter
         if (Cycle_Count_arg[column])
         {
            sprintf(msgBuff, "Pattern Test (w/o Fails) Cycle Count ");
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);

               pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               

               if (pin%PINS_PER_PE != 0) continue;
               
               cycle_count =  tr_sp->hwp_to_hw ? tr_read_int(TPA_0, _TSTCA16, ~pin, 0) : (expected1 + 1);
               
               if (!DLog.Above(pin, cycle_count, expected1, msgBuff))
               {
                  strcat(msgBuff, " - Halt On Error!");
                  DLog.HaltOnError(msgBuff);
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  strcat(msgBuff, " - Halt On Test!");
                  DLog.HaltOnTest(msgBuff);
                  NumberOfTests_arg[column]++;
               }
            }
         }
         
         if (Global_Fail_arg[column])
         {
            sprintf(msgBuff, "Pattern Test (w/o Fails) Global Fail ");
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));  
             
               if (pin%PINS_PER_PE != 0) continue;
     
               globalFail = tr_sp->hwp_to_hw ? 
                            ((tr_read_int(TPA_0, TSFS, ~pin, 0) & globalFailmask) ? 1 : 0) :
                            expected0;
               if (!DLog.Equal(pin, globalFail, expected0, msgBuff))
               {
                  strcat(msgBuff, " - Halt On Error!");
                  DLog.HaltOnError(msgBuff);
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  strcat(msgBuff, " - Halt On Test!");
                  DLog.HaltOnTest(msgBuff);
                  NumberOfTests_arg[column]++;
               }
            }
         }
         
         //Check per pin fail count and fail flag
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));  
           
            pec_slot = PinToTestHeadSlot(pin);
            sprintf (slotNumBuff,"Pec in Slot %d", pec_slot); 
            
            channelFailed = tr_sp->hwp_to_hw ? 
                            ((tr_read_int(TPA_0, FAFPIN, ~pin, 0) & (1 << (pin%PINS_PER_PE))) ? 1 : 0) : 
                            expected0;
            channelFailCnt = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, PFCNT, ~pin, 0) : expected0;
            sprintf(msgBuff,  "        Channel[%d] : FailCount = %d, Expected 0", i, channelFailCnt);
            sprintf(msgBuff2, "        Channel[%d] : FailFlag = %d, Expected 0", i, channelFailed);
            
            if ((!DLog.Equal(pin, channelFailCnt, expected0, msgBuff)) ||
                (!DLog.Equal(pin, channelFailed, expected0, msgBuff2)))
            {
               DLog.HaltOnError("Drive/Compare: No Fails Test - Halt On Error!");
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               DLog.HaltOnTest("Drive/Compare: No Fails Test - Halt On Test!");
               NumberOfTests_arg[column]++;
            }
         }
         DLog.setTestIDIncrement(1);
      }  //No_Fails
      
      if (No_Fails_Loop_Counter_arg[column])
      {
         //////////////////////////////////////////////////////////////////////////////////////////////
         // Test #1a - Verify drive & compare without fails USING LOOP COUNTERS
         //////////////////////////////////////////////////////////////////////////////////////////////
         DLog.Printf("       Pec CPM Drive/Compare: No Fails Loop Counter Test\n");
         DLog.setTestIDIncrement(0);
         
         // Run the pattern at the "pass" label.  All channels should pass
         load.setSequence(SeqTbleName2);
         ExecPatt.start(GenericInt_arg[column] >= TR_NO_INT ? 0x3000 : GenericInt_arg[column]);
         
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
         
         // Read Cycle Counter if enabled
         if (Cycle_Count_arg[column])
         {
            sprintf(msgBuff, "        Pattern Test (w/o Fails) Cycle Count ");
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));  
               if (pin%PINS_PER_PE != 0) continue;
               
               cycle_count = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, _TSTCA16, ~pin, 0) : (expected1 + 1);
               if (!DLog.Above(pin, cycle_count, expected1, msgBuff))
               {
                  strcat(msgBuff, " - Halt On Error!");
                  DLog.HaltOnError(msgBuff);
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  strcat(msgBuff, " - Halt On Test!");
                  DLog.HaltOnTest(msgBuff);
                  NumberOfTests_arg[column]++;
               }
            }
         }
         
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
         
         // Read Global Fail if enabled
         if (Global_Fail_arg[column])
         {
            sprintf(msgBuff, "Pattern Test (w/o Fails) Global Fail");
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));  

               if (pin%PINS_PER_PE != 0) continue;
               
               globalFail = tr_sp->hwp_to_hw ? 
                            ((tr_read_int(TPA_0, TSFS, ~pin, 0) & globalFailmask) ? 1 : 0) :
                            expected0;
               if (!DLog.Equal(pin, globalFail, expected0, msgBuff))
               {
                  strcat(msgBuff, " - Halt On Error!");
                  DLog.HaltOnError(msgBuff);
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  strcat(msgBuff, " - Halt On Test!");
                  DLog.HaltOnTest(msgBuff);
                  NumberOfTests_arg[column]++;
               }
            }
         }
         
         //Check per pin fail count and fail flag
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));  
            
            pec_slot = PinToTestHeadSlot(pin);
            sprintf (slotNumBuff,"Pec in Slot %d",pec_slot); 
            
            channelFailed = tr_sp->hwp_to_hw ? 
                            ((tr_read_int(TPA_0, FAFPIN, ~pin, 0) & (1 << (pin%PINS_PER_PE))) ? 1 : 0) :
                            expected0;
            channelFailCnt = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, PFCNT, ~pin, 0) : expected0;
            sprintf(msgBuff,  "        Channel[%d] : FailCount = %d, Expected 0", pin, channelFailCnt);
            sprintf(msgBuff2, "        Channel[%d] : FailFlag = %d, Expected 0", pin, channelFailed);
            
            if ((!DLog.Equal(pin, channelFailCnt, expected0, msgBuff)) ||
                (!DLog.Equal(pin, channelFailed, expected0, msgBuff2)))
            {
               DLog.HaltOnError("Drive/Compare: No Loop Counter Fails Test - Halt On Error!");
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               DLog.HaltOnTest("Drive/Compare: No Loop Counter Fails Test - Halt On Test!");
               NumberOfTests_arg[column]++;
            }
         }
         DLog.setTestIDIncrement(1);
      }  //No_Fails_Loop_Counter
      
      if (With_Fails_1_arg[column])
      {
         //////////////////////////////////////////////////////////////////////////////////////////////
         // Test #2 - Verify drive & compare with fails #1 (1 fail per channel):
         //////////////////////////////////////////////////////////////////////////////////////////////
         DLog.Printf("       Pec CPM Drive/Compare: With Fails Test #1\n");
         DLog.setTestIDIncrement(0);
         
         unMaskPins(PinUT);
         
         // Run the pattern at the "fail" label.  All channels should pass
         load.setSequence(SeqTbleName3);
         ExecPatt.start(GenericInt_arg[column] >= TR_NO_INT ? 0x3000 : GenericInt_arg[column]);
         
         // Read Cycle Counter
         if(Cycle_Count_arg[column])
         {
            sprintf(msgBuff, "        Pattern Test (w/o Fails) Cycle Count ");
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));  
               if (pin%PINS_PER_PE != 0) continue;
               
               cycle_count = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, _TSTCA16, ~pin, 0) : (expected1 + 1);
               if (!DLog.Above(pin, cycle_count, expected1, msgBuff))
               {
                  strcat(msgBuff, " - Halt On Error!");
                  DLog.HaltOnError(msgBuff);
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  strcat(msgBuff, " - Halt On Test!");
                  DLog.HaltOnTest(msgBuff);
                  NumberOfTests_arg[column]++;
               }
            }
         }
         
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
         
         if (Global_Fail_arg[column])
         {
            sprintf(msgBuff, "        Pattern Test (w/ Fails) Global Fail ");
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));  

               if (pin%PINS_PER_PE != 0) continue;
            
               globalFail = tr_sp->hwp_to_hw ? 
                            ((tr_read_int(TPA_0, TSFS, ~pin, 0) & globalFailmask) ? 1 : 0) : 
                            expected1;
               if (!DLog.Equal(pin, globalFail, expected1, msgBuff))
               {
                  strcat(msgBuff, " - Halt On Error!");
                  DLog.HaltOnError(msgBuff);
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  strcat(msgBuff, " - Halt On Test!");
                  DLog.HaltOnTest(msgBuff);
                  NumberOfTests_arg[column]++;
               }
            }
         }
         
         //Check per pin fail count and fail flag
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
         
         for (i = 0;  i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));  
            
            pec_slot = PinToTestHeadSlot(pin);
            sprintf (slotNumBuff,"Pec in Slot %d",pec_slot); 
            
            channelFailed = tr_sp->hwp_to_hw ? 
                            ((tr_read_int(TPA_0, FAFPIN, ~pin, 0) & (1 << (pin % PINS_PER_PE))) ? 1 : 0) : 
                            expected1;
            channelFailCnt = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, PFCNT, ~pin, 0) : expected1;
            sprintf(msgBuff, "        Channel[%d] : FailCount = %d, Expected 1", pin, channelFailCnt);
            sprintf(msgBuff2, "        Channel[%d] : FailFlag = %d, Expected 1", pin, channelFailed);
            
            DLog.setTestIDIncrement(0);
            if ((!DLog.Equal(pin, channelFailCnt, expected1, msgBuff)) ||
                (!DLog.Equal(pin, channelFailed, expected1, msgBuff2)))
            {
               DLog.HaltOnError("Drive/Compare:  With Fails Test - Halt On Error!");
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               DLog.HaltOnTest("Drive/Compare:  With Fails Test - Halt On Test!");
               NumberOfTests_arg[column]++;
            }
         }
         DLog.setTestIDIncrement(1);
      }  //With_Fails_1
      
      if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
      
      if (With_Fails_2_arg[column])
      {
         //////////////////////////////////////////////////////////////////////////////////////////////
         // Test #3 - Verify drive & compare with fails #2 (2 fails per channel):
         //////////////////////////////////////////////////////////////////////////////////////////////
         DLog.Printf("       Pec CPM Drive/Compare: With Fails Test #2\n");
         DLog.setTestIDIncrement(0);
         
         unMaskPins(PinUT);
         
         // Run the pattern at the "fail" label.  All channels should pass
         load.setSequence(SeqTbleName4);
         ExecPatt.start(GenericInt_arg[column] >= TR_NO_INT ? 0x3000 : GenericInt_arg[column]);
         
         // Read Cycle Counter
         if (Cycle_Count_arg[column])
         {
            sprintf(msgBuff, "        Pattern Test (w/ Fails) Cycle Count ");
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));  

               if (pin%PINS_PER_PE != 0) continue;
          
               cycle_count = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, _TSTCA16, ~pin, 0) : (expected1 + 1);
               if (!DLog.Above(pin, cycle_count, expected1, msgBuff))
               {
                  DLog.HaltOnError("Pattern Test (w/ Fails) Cycle Count - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  DLog.HaltOnTest("Pattern Test (w/ Fails) Cycle Count - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
            }
         }
         
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
         
         // read the global fail, channel fails, and channel fail counters
         if (Global_Fail_arg[column]) 
         {
            sprintf(msgBuff, "        Pattern Test (w/ Fails) Global Fail ");
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));  

               if (pin%PINS_PER_PE != 0) continue;
              
               globalFail = tr_sp->hwp_to_hw ? 
                            ((tr_read_int(TPA_0, TSFS, ~pin, 0) & globalFailmask) ? 1 : 0) : 
                            expected1;
               if (!DLog.Equal(pin, globalFail, expected1, msgBuff))
               {
                  strcat(msgBuff, " - Halt On Error!");
                  DLog.HaltOnError(msgBuff);
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  strcat(msgBuff, " - Halt On Test!");
                  DLog.HaltOnTest(msgBuff);
                  NumberOfTests_arg[column]++;
               }
            }
         }
         
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
         
         //Check per pin fail count and fail flag
         for ( i = 0; i < entries; i++)
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));  
            
            pec_slot = PinToTestHeadSlot(pin);
            sprintf (slotNumBuff,"Pec in Slot %d",pec_slot); 
            
            channelFailed = tr_sp->hwp_to_hw ? 
                            ((tr_read_int(TPA_0, FAFPIN, ~pin, 0) & (1 << (pin % PINS_PER_PE))) ? 1 : 0) : 
                            expected1;
            channelFailCnt = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, PFCNT, ~pin, 0) : expected2;
            sprintf(msgBuff,  "        Channel[%d] : FailCount = %d, Expected 2", pin, channelFailCnt);
            sprintf(msgBuff2, "        Channel[%d] : FailFlag = %d, Expected 2", pin, channelFailed);
            
            if ((!DLog.Equal(pin, channelFailCnt, expected2, msgBuff)) ||
                (!DLog.Equal(pin, channelFailed, expected1, msgBuff2)))
            {
               DLog.HaltOnError("Drive/Compare: With Fails Test #2 - Halt On Error!");
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               DLog.HaltOnTest("Drive/Compare: With Fails Test #2 - Halt On Test!");
               NumberOfTests_arg[column]++;
            }
         }
         DLog.setTestIDIncrement(1);
      }  //With_Fails_2
      
      if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
      
      if (With_Fails_3_arg[column])
      {
         //////////////////////////////////////////////////////////////////////////////////////////////
         // Test #4 - Verify drive & compare with fails #3 (4 fails per channel):
         //////////////////////////////////////////////////////////////////////////////////////////////
         DLog.Printf("       Pec CPM Drive/Compare: With Fails Test #3\n");
         DLog.setTestIDIncrement(0);
         
         unMaskPins(PinUT);
         // Run the pattern at the "fail" label.  All channels should pass
         load.setSequence(SeqTbleName5);
         ExecPatt.start(GenericInt_arg[column] >= TR_NO_INT ? 0x3000 : GenericInt_arg[column]);
         
         // Read Cycle Counter
         if (Cycle_Count_arg[column])
         {
            sprintf(msgBuff, "        Pattern Test (w/ Fails) Cycle Count ");
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));  
               
               if (pin%PINS_PER_PE != 0) continue;
              
               cycle_count = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, _TSTCA16, ~pin, 0) : (expected0 + 1);
               if (!DLog.Above(pin, cycle_count, expected0, msgBuff))
               {
                  DLog.HaltOnError("Pattern Test (w/ Fails) Cycle Count - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  DLog.HaltOnTest("Pattern Test (w/ Fails) Cycle Count - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
            }
         }
         
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
         
         // read the global fail, channel fails, and channel fail counters
         if (Global_Fail_arg[column])
         {
            sprintf(msgBuff, "        Pattern Test (w/o Fails) Global Fail ");
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));  
               
               if (pin%PINS_PER_PE != 0) continue;
               
               globalFail = tr_sp->hwp_to_hw ? 
                            ((tr_read_int(TPA_0, TSFS, ~pin, 0) & globalFailmask) ? 1 : 0) : 
                            expected1;
               if (!DLog.Equal(pin, globalFail, expected1, msgBuff))
               {
                  strcat(msgBuff, " - Halt On Error!");
                  DLog.HaltOnError(msgBuff);
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  strcat(msgBuff, " - Halt On Test!");
                  DLog.HaltOnTest(msgBuff);
                  NumberOfTests_arg[column]++;
               }
            }
         }
         
         //Check per pin fail count and fail flag
         for ( i = 0; i < entries; i++)
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));  
            
            pec_slot = PinToTestHeadSlot(pin);
            sprintf (slotNumBuff,"Pec in Slot %d",pec_slot); 
            
            channelFailed = tr_sp->hwp_to_hw ? 
                            ((tr_read_int(TPA_0, FAFPIN, ~pin, 0) & (1 << (pin % PINS_PER_PE))) ? 1 : 0) : 
                            expected1;
            channelFailCnt = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, PFCNT, ~pin, 0) : expected4;
            sprintf(msgBuff,  "        Channel[%d] : FailCount = %d, Expected 4", pin, channelFailCnt);
            sprintf(msgBuff2, "        Channel[%d] : FailFlag = %d, Expected 4", pin, channelFailed);
            
            if ((!DLog.Equal(pin, channelFailCnt, expected4, msgBuff)) ||
                (!DLog.Equal(pin, channelFailed, expected1, msgBuff2)))
            {
               DLog.HaltOnError("Drive/Compare: No Fails Test - Halt On Error!");
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               DLog.HaltOnTest("Drive/Compare: No Fails Test - Halt On Test!");
               NumberOfTests_arg[column]++;
            }
         }
         DLog.setTestIDIncrement(1);
      }  //With_Fails_3
      
      if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
      
      if (Mask_No_Fails_arg[column])
      {
         //////////////////////////////////////////////////////////////////////////////////////////////
         // Test #5 - Verify mask mode (ignore fail instruction) without fails
         // Expecting all channels to have 0 failures
         //////////////////////////////////////////////////////////////////////////////////////////////
         DLog.Printf("       Pec CPM Drive/Compare: Mask mode no fails\n");
         DLog.setTestIDIncrement(0);
         
         // Run the pattern at the "fail" label.  All channels should pass
         load.setSequence(SeqTbleName6);
         ExecPatt.start(GenericInt_arg[column] >= TR_NO_INT ? 0x3000 : GenericInt_arg[column]);
         
         // Process the failures
         
         // Read Cycle Counter
         if(Cycle_Count_arg[column])
         {
            sprintf(msgBuff, "        Pattern Test (Mask_no_fails) Cycle Count ");
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));  
        
               if (pin%PINS_PER_PE != 0) continue;
               
               cycle_count = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, _TSTCA16, ~pin, 0) : (expected1 + 1);
               if (!DLog.Above(pin, cycle_count, expected1, msgBuff))
               {
                  DLog.HaltOnError("Pattern Test (Mask_no_fails) Cycle Count - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  DLog.HaltOnTest("Pattern Test (Mask_no_fails) Cycle Count - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
            }
         }
         
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
         
         // read the global fail, channel fails, and channel fail counters
         if (Global_Fail_arg[column])
         {
            sprintf(msgBuff, "        Pattern Test (Mask_no_fails) Global Fail ");
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));  

               if (pin%PINS_PER_PE != 0) continue;
               
               globalFail = tr_sp->hwp_to_hw ? 
                            ((tr_read_int(TPA_0, TSFS, ~pin, 0) & globalFailmask) ? 1 : 0) : 
                            expected0;
               if (!DLog.Equal(pin, globalFail, expected0, msgBuff))
               {
                  strcat(msgBuff, " - Halt On Error!");
                  DLog.HaltOnError(msgBuff);
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  strcat(msgBuff, " - Halt On Test!");
                  DLog.HaltOnTest(msgBuff);
                  NumberOfTests_arg[column]++;
               }
            }
         }
         
         //Check per pin fail count and fail flag
         for (i = 0; i < entries; i++)
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));  
            
            pec_slot = PinToTestHeadSlot(pin);
            sprintf (slotNumBuff,"Pec in Slot %d",pec_slot); 
            
            channelFailed = tr_sp->hwp_to_hw ? 
                            ((tr_read_int(TPA_0, FAFPIN, ~pin, 0) & (1 << (pin % PINS_PER_PE))) ? 1 : 0) : 
                            expected0;
            channelFailCnt = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, PFCNT, ~pin, 0) : expected0;
            sprintf(msgBuff,  "        Channel[%d] : FailCount = %d, Expected 0", pin, channelFailCnt);
            sprintf(msgBuff2, "        Channel[%d] : FailFlag = %d, Expected 0", pin, channelFailed);
            
            if ((!DLog.Equal(pin, channelFailCnt, expected0, msgBuff)) ||
                (!DLog.Equal(pin, channelFailed, expected0, msgBuff2)))
            {
               DLog.HaltOnError("Drive/Compare: No Fails Test - Halt On Error!");
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               DLog.HaltOnTest("Drive/Compare: No Fails Test - Halt On Test!");
               NumberOfTests_arg[column]++;
            }
         }
         DLog.setTestIDIncrement(1);
      }  //Mask_No_Fails
      
      if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
      
      if (Mask_With_Fails_arg[column])
      {
         //////////////////////////////////////////////////////////////////////////////////////////////
         // Test #6 - Verify mask mode (ignore fail instruction) with fails
         // Expecting all even channels to have 1 failure, all odd channels to have 2 failures
         //////////////////////////////////////////////////////////////////////////////////////////////
         DLog.Printf("       Pec CPM Drive/Compare: Mask mode with fails\n");
         DLog.setTestIDIncrement(0);
         
         // Run the pattern at the "fail" label.  All channels should pass
         load.setSequence(SeqTbleName7);
         ExecPatt.start(GenericInt_arg[column] >= TR_NO_INT ? 0x3000 : GenericInt_arg[column]);
         
         // Process the failures
         
         // Read Cycle Counter
         if(Cycle_Count_arg[column])
         {
            sprintf(msgBuff, "        Pattern Test (Mask_with_fails) Cycle Count ");
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));  
               if (pin%PINS_PER_PE != 0) continue;
               
               cycle_count = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, _TSTCA16, ~pin, 0) : (expected1 + 1);
               if (!DLog.Above(pin, cycle_count, expected1, msgBuff))
               {
                  DLog.HaltOnError("Pattern Test (Mask_with_fails) Cycle Count - Halt On Error!");
               }
               else
                  DLog.HaltOnTest("Pattern Test (Mask_with_fails)   Cycle Count - Halt On Test!");
            }
         }
         
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
         
         // read the global fail, channel fails, and channel fail counters
         if (Global_Fail_arg[column])
         {
            sprintf(msgBuff, "        Pattern Test (mask_with_fails) Global Fail ");
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));  

               if (pin%PINS_PER_PE != 0) continue;
             
               globalFail = tr_sp->hwp_to_hw ? 
                            ((tr_read_int(TPA_0, TSFS, ~pin, 0) & globalFailmask) ? 1 : 0) : 
                            expected1;
               if (!DLog.Equal(pin, globalFail, expected1, msgBuff))
               {
                  strcat(msgBuff, " - Halt On Error!");
                  DLog.HaltOnError(msgBuff);
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  strcat(msgBuff, " - Halt On Test!");
                  DLog.HaltOnTest(msgBuff);
                  NumberOfTests_arg[column]++;
               }
            }
         }
         
         //Check per pin fail count and fail flag
         for (i = 0; i < entries; i++)
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));  
            
            pec_slot = PinToTestHeadSlot(pin);
            sprintf (slotNumBuff,"Pec in Slot %d",pec_slot); 
            
            channelFailed = tr_sp->hwp_to_hw ? 
                            ((tr_read_int(TPA_0, FAFPIN, ~pin, 0) & (1 << (pin % PINS_PER_PE))) ? 1 : 0) : 
                            expected1;
            channelFailCnt = tr_sp->hwp_to_hw ? 
                             tr_read_int(TPA_0, PFCNT, ~pin, 0) : 
                             ( (pin % 2) == 0 ? expected1 : expected2);
            
            if ((pin % 2) == 0) 
            {
               sprintf(msgBuff,  "        Channel[%d] : FailCount = %d, Expected 1", pin, channelFailCnt);
               sprintf(msgBuff2, "        Channel[%d] : FailFlag = %d, Expected 1", pin, channelFailed);
               if ((!DLog.Equal(pin, channelFailCnt, expected1, msgBuff)) ||
                   (!DLog.Equal(pin, channelFailed, expected1, msgBuff2)))
               {
                  DLog.HaltOnError("Drive/Compare: No Fails Test - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  DLog.HaltOnTest("Drive/Compare: No Fails Test - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
            }
            else
            {
               sprintf(msgBuff,  "        Channel[%d] : FailCount = %d, Expected 2", pin, channelFailCnt);
               sprintf(msgBuff2, "        Channel[%d] : FailFlag = %d, Expected 1", pin, channelFailed);
               if ((!DLog.Equal(pin, channelFailCnt, expected2, msgBuff)) ||
                   (!DLog.Equal(pin, channelFailed, expected1, msgBuff2)))
               {
                  DLog.HaltOnError("Drive/Compare: No Fails Test - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  DLog.HaltOnTest("Drive/Compare: No Fails Test - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }         
            }
         }//end for
      DLog.setTestIDIncrement(1);
      }  //Mask_With_Fails
      
      if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
      
      if (No_Fails_2_arg[column])
      {
         //////////////////////////////////////////////////////////////////////////////////////////////
         // Test #7 - Verify drive & compare without fails #2
         //////////////////////////////////////////////////////////////////////////////////////////////
         DLog.Printf("       Pec CPM Drive/Compare: No Fails Test #2\n");
         DLog.setTestIDIncrement(0);
         
         // Run the pattern at the "pass" label.  All channels should pass
         load.setSequence(SeqTbleName);
         ExecPatt.start(GenericInt_arg[column] >= TR_NO_INT ? 0x3000 : GenericInt_arg[column]);
         
         // Read Cycle Counter
         if(Cycle_Count_arg[column])
         {
            sprintf(msgBuff, "        Pattern Test (w/o Fails) Cycle Count ");
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));  
 
               if (pin%PINS_PER_PE != 0) continue;
              
               cycle_count = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, _TSTCA16, ~pin, 0) : (expected1 + 1);
               
               if (!DLog.Above(pin, cycle_count, expected1, msgBuff))
               {
                  DLog.HaltOnError("Pattern Test (w/o Fails) Cycle Count - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
                  
               {
                  DLog.HaltOnTest("Pattern Test (w/o Fails)   Cycle Count - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
            }
         }
         
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
         
         if (Global_Fail_arg[column])
         {
            sprintf(msgBuff, "Pattern Test (w/o Fails) Global Fail ");
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));  

               if (pin%PINS_PER_PE != 0) continue;
               
               globalFail = tr_sp->hwp_to_hw ? 
                            ((tr_read_int(TPA_0, TSFS, ~pin, 0) & globalFailmask) ? 1 : 0) : 
                            expected0;
               sprintf(msgBuff, "        Pattern Test (w/o Fails) Global Fail ");
               
               if (!DLog.Equal(pin, globalFail, expected0, msgBuff))
               {
                  strcat(msgBuff, " - Halt On Error!");
                  DLog.HaltOnError(msgBuff);
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  strcat(msgBuff, " - Halt On Test!");
                  DLog.HaltOnTest(msgBuff);
                  NumberOfTests_arg[column]++;
               }
            }
         }
         
         //Check per pin fail count and fail flag
         for ( i = 0; i < entries; i++)
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pin = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));  
            
            pec_slot = PinToTestHeadSlot(pin);
            sprintf (slotNumBuff,"Pec in Slot %d",pec_slot); 
            
            channelFailed = tr_sp->hwp_to_hw ? 
                            ((tr_read_int(TPA_0, FAFPIN, ~pin, 0) & (1 << (pin % PINS_PER_PE))) ? 1 : 0) : 
                            expected0;
            channelFailCnt = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, PFCNT, ~pin, 0) : expected0;
            sprintf(msgBuff,  "        Channel[%d] : FailCount = %d, Expected 0", pin, channelFailCnt);
            sprintf(msgBuff2, "        Channel[%d] : FailFlag = %d, Expected 0", pin, channelFailed);
            
            if ((!DLog.Equal(pin, channelFailCnt, expected0, msgBuff)) ||
                (!DLog.Equal(pin, channelFailed, expected0, msgBuff2)))
            {
               DLog.HaltOnError("Drive/Compare: No Fails Test #2 - Halt On Error!");
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               DLog.HaltOnTest("Drive/Compare: No Fails Test #2 - Halt On Test!");
               NumberOfTests_arg[column]++;
            }
         }
         DLog.setTestIDIncrement(1);
      }  //No_Fails_2
      if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
      
      /////////////////////////////////////////////////////////////////////////////////
      // Clean up and pattern unload
      /////////////////////////////////////////////////////////////////////////////////
      forceIdle();
      
      /////////////////////////////////////////////////////////////////////////////////
      // DLOG Final Test results
      /////////////////////////////////////////////////////////////////////////////////
      TotalTests += NumberOfTests_arg[column];
      TotalFails += NumberOfFails_arg[column];
   }

   setupMsdMode(PinUT, FALSE);

   return((tm_rslt)FALSE);

} // PatCpmDr::Execute //

void PatCpmDr::setupTask(evc_Pgid testPins)
{
    PinUT = testPins;
}

void MsdCpmDrChk::TaskSetup(const utl_IPinML&)
{
    bool tmpBool;

    if (DiagSupportLib::GetCharParameter("NoFails", tmpBool))
    { No_Fails_arg[0] = No_Fails_arg[1] = tmpBool; }

    else
    { No_Fails_arg[0] = No_Fails_arg[1] = false; }

    if (DiagSupportLib::GetCharParameter("NoFailsLoopCounter", tmpBool))
    { No_Fails_Loop_Counter_arg[0] = No_Fails_Loop_Counter_arg[1] = tmpBool; }
    else
    { No_Fails_Loop_Counter_arg[0] = No_Fails_Loop_Counter_arg[1] = false; }

    if (DiagSupportLib::GetCharParameter("WithFails1", tmpBool))
    { With_Fails_1_arg[0] = With_Fails_1_arg[1] = tmpBool; }
    else
    { With_Fails_1_arg[0] = With_Fails_1_arg[1] = false; }

    if (DiagSupportLib::GetCharParameter("WithFails2", tmpBool))
    { With_Fails_2_arg[0] = With_Fails_2_arg[1] = tmpBool; }
    else
    { With_Fails_2_arg[0] = With_Fails_2_arg[1] = false; }

    if (DiagSupportLib::GetCharParameter("WithFails3", tmpBool))
    { With_Fails_3_arg[0] = With_Fails_3_arg[1] = tmpBool; }
    else
    { With_Fails_3_arg[0] = With_Fails_3_arg[1] = false; }

    if (DiagSupportLib::GetCharParameter("MaskNoFails", tmpBool))
    { Mask_No_Fails_arg[0] = Mask_No_Fails_arg[1] = tmpBool; }
    else
    { Mask_No_Fails_arg[0] = Mask_No_Fails_arg[1] = false; }

    if (DiagSupportLib::GetCharParameter("MaskWithFails", tmpBool))
    { Mask_With_Fails_arg[0] = Mask_With_Fails_arg[1] = tmpBool; }
    else
    { Mask_With_Fails_arg[0] = Mask_With_Fails_arg[1] = false; }

    if (DiagSupportLib::GetCharParameter("NoFails2", tmpBool))
    { No_Fails_2_arg[0] = No_Fails_2_arg[1] = tmpBool; }
    else
    { No_Fails_2_arg[0] = No_Fails_2_arg[1] = false; }

    if (DiagSupportLib::GetCharParameter("GlobalFail", tmpBool))
    { Global_Fail_arg[0] = Global_Fail_arg[1] = tmpBool; }
    else
    { Global_Fail_arg[0] = Global_Fail_arg[1] = false; }

    if (DiagSupportLib::GetCharParameter("CycleCount", tmpBool))
    { Cycle_Count_arg[0] = Cycle_Count_arg[1] = tmpBool; }
    else
    { Cycle_Count_arg[0] = Cycle_Count_arg[1] = false; }

    if (DiagSupportLib::GetCharParameter("NoMarkerCal", tmpBool))
    { NoMarkerCal_arg[0] = NoMarkerCal_arg[1] = tmpBool; }
    else
    { NoMarkerCal_arg[0] = NoMarkerCal_arg[1] = false; }

    int tmpInt;
    if (DiagSupportLib::GetCharParameter("RefClock", tmpInt))
    { RefClock_arg[0] = RefClock_arg[1] = (dcv_Clksel)tmpInt; }
    else
    { RefClock_arg[0] = RefClock_arg[1] = Clk0; }

    if (DiagSupportLib::GetCharParameter("GenericInt", tmpInt))
    { GenericInt_arg[0] = GenericInt_arg[1] = false; }
    else
    { GenericInt_arg[0] = GenericInt_arg[1] = 0; }
}

void MsdCpmDrChk::TaskCleanup(const utl_IPinML& iPins)
{
   std::unique_ptr<PatCpmDr> inst(new PatCpmDr);

   inst->setupTask(iPins.GetPgid());
   inst->Reset();
}


//*********************************************************************************/
//*********************************Local Function**********************************/
//*********************************************************************************/

int loadFile(DiagLoaders& load, const char* PatFile, const char* TmgFile, const char* Sequence, DiagPinInfo& pinInfo, boolean noMker, dcv_Clksel refclk, dcv_Boardtype Bdtype) { 
   int32 Err;
   boolean  loaded = FALSE; 
   int32 sequenceloadaddress = 0;
   //int32 stpcnt = 0;
//   int ssCodeselect = 0;
//   int i = 0;

  // **************************************************************************************
  // *  Load the Pattern, Timing and sequence table Objects
  // **************************************************************************************

  loaded = load.both(PatFile, &pinInfo, TmgFile, noMker, refclk, BdEnumToBd(Bdtype));

  if (loaded && *Sequence)
   {
        loaded = load.setSequence(Sequence);
        sequenceloadaddress = tr_read_int(TPA_0, SQST, ~0, &Err);

        tr_write_int(DPASTR,  ~0, sequenceloadaddress, 0);

        /*stpcnt    =*/ (((tr_read_int(TPA_0, SQSO, ~0, &Err)&0xE0000000) == 0) ||
                     ((tr_read_int(TPA_0, SQSO, ~0, &Err)&0xE0000000) == 0x20000000)) ?
                                                        (tr_read_int(TPA_0, CPASOC, ~0, &Err)) : 
                    ((tr_read_int(TPA_0, SQSO, ~0, &Err)&0xE0000000) == 0x40000000) ?
                                                        (tr_read_int(TPA_0, SQCN,   ~0, &Err)) :
                    1023;
   }

  return loaded ;
}
void unmaskTestedPins(DiagPinInfo& pinInfo, int bd)
{
   write_int(FAPFM, getValidPins(pinInfo, 0), 0xFFFFFFFF,0);
   write_int(FAPFM, getValidPins(pinInfo, bd), 0xAAAAAAAA,0);
}
void maskAllPins(DiagPinInfo& pinInfo)
{
   write_int(FAPFM, getValidPins(pinInfo, 0), 0xFFFFFFFF,0);
}
void HVrelaysetup(DiagPinInfo& pinInfo)
{
      write_int(PERLY, getValidPins(pinInfo, 2), 0x3300, 0);
}

//------------------------------------------------------------------------------
void PatCpmDr::MakeReady( EVt_MethodStages  )
{
} // PatCpmDr::MakeReady */

//------------------------------------------------------------------------------
void PatCpmDr::StartUp( void )
{
} // PatCpmDr::StartUp */

//------------------------------------------------------------------------------
boolean PatCpmDr::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // PatCpmDr::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue PatCpmDr::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // PatCpmDr::RTParamCheck */

//------------------------------------------------------------------------------
void PatCpmDr::Reset( void )
{
} // PatCpmDr::Reset */

//------------------------------------------------------------------------------
void PatCpmDr::Release( void )
{
} // PatCpmDr::Release */

//------------------------------------------------------------------------------
void PatCpmDr::Help( void )
{
} // PatCpmDr::Help */

//------------------------------------------------------------------------------
void PatCpmDr::ProgramLoad( void )
{
} // PatCpmDr::ProgramLoad */

//------------------------------------------------------------------------------
void PatCpmDr::ProgramUnLoad( void )
{
} // PatCpmDr::ProgramUnLoad */

//------------------------------------------------------------------------------
void PatCpmDr::ProcessStart( void )
{
} // PatCpmDr::ProcessStart */

//------------------------------------------------------------------------------
void PatCpmDr::ProcessEnd( void )
{
} // PatCpmDr::ProcessEnd */

//------------------------------------------------------------------------------
void PatCpmDr::ResetRecover( void )
{
} // PatCpmDr::ResetRecover */

//------------------------------------------------------------------------------
const char* PatCpmDr::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // PatCpmDr::CompileDate */

