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
// Module:  TsetTest.cxx
//
// Purpose: TestMethod file for PECFX checker
//
// History:
//          060210  htc  Rev. 1.0  Created from PecFx_TsetTest.cpp
//          060213 -mpb- Rev. 1.1  Changed datalogger to global object.
//          060524 -htc- Rev. 1.2  SPR 108212 - Disable global fail and cycle counter check.
//          070226 -mpb- Rev. 2.0  SPR 111920 - Remove useage of TS_Obj.
//
////////////////////////////////////////////////////////////////////////////////////

#include "TsetTest.hxx"
#include "TsetTest.mid"
#include "diagOpVar.hxx"
#include "diagRunPattern.hxx"
#include "diagLoaders.hxx"
#include "diagFindFile.hxx"
#include "PinToSlot.h"  //for PinToTestHeadSlot
#include <checker_dlog.hxx>
#include <dcv_Funcs.hxx>

// Put Unison header files after legacy Envision header files.  The Envision
// headers to not respect namespaces.
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter

#include "xs/XS_Utilities.h"  // For XS_VerifyPinGroup

#define NUM_SEGMENTS_TO_USE 8

// Local Utilities
static  int loadFile(DiagLoaders& load, const char* PatFile, const char* TmgFile, DiagPinInfo& pinInfo, boolean noMker, dcv_Clksel refclk = Clk0, dcv_Boardtype Bdtype = dcv_PEC);    
static void safeBurst (DiagNormalRun& ExecPatt, DiagLoaders& load,char * labelName, int timeout);
static void HVrelaysetup(DiagPinInfo& pinInfo);
static void unmaskTestedPins(DiagPinInfo& pinInfo, int bd);
//---------------------------------------------//
namespace
{
   const int PEC16_COL  = 0;
   const int PECFX2_COL = 1;

   char PatternFile_arg[2][128]      = {"'PatTsetTest2.pat'", "'PatTsetTest2_HD.pat'"};
   char SequenceTable_arg[2][128]    = {"'pass'", "'hd_pass'"};
   char SequenceTable_1_arg[2][128]  = {"'fail'", "'hd_fail'"};
   const char *subTestTitle[]        = {"PEC16_TSets", "PECHD_TSets"};

   dcv_Boardtype BoardType_arg[2]    = {dcv_PEC16, dcv_PECFX2};

   BaseSymbol* PreMicroflow_arg[2]   = {NULL, NULL};
   BaseSymbol* PostMicroflow_arg[2]  = {NULL, NULL};

   boolean TSet_No_Fails_arg[2]      = {TRUE, TRUE};
   boolean TSet_With_Fails_arg[2]    = {TRUE, TRUE};
   boolean Global_Fail_arg[2]        = {FALSE, FALSE};
   boolean Cycle_Count_arg[2]        = {FALSE, FALSE};
   boolean NoMarkerCal_arg[2]        = {TRUE, TRUE};
   int NumberOfTests_arg[2]          = {0, 0};
   int NumberOfFails_arg[2]          = {0, 0};
   int number_of_columns             = 2;

   dcv_Clksel RefClock_arg[2]        = {Clk0, Clk0};

   int GenericInt_arg[2]             = {0, 0};
   int boardType = -1;
}
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
tm_rslt TsetTest::Execute( void )
{
   XS_VerifyPinGroup(PinUT);

#if 0
   EVt_global_result = NO_TEST;
   boolean*                            TestEnable_arg       = ( boolean* )TestEnable.GetArray(); 
   EV_String*                          PatternFile_arg      = ( EV_String* )PatternFile.GetArray(); 
   EV_String*                          TimingFile_arg       = ( EV_String* )TimingFile.GetArray(); 
   EV_String*                          SequenceTable_arg    = ( EV_String* )SequenceTable.GetArray(); 
   EV_String*                          SequenceTable_1_arg  = ( EV_String* )SequenceTable_1.GetArray(); 
   boolean*                            TSet_No_Fails_arg    = ( boolean* )TSet_No_Fails.GetArray(); 
   boolean*                            TSet_With_Fails_arg  = ( boolean* )TSet_With_Fails.GetArray(); 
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
   int                                 NumberOfTests_arg[2] = ( int* )NumberOfTests.GetArray();
   int                                 NumberOfFails_arg[2] = ( int* )NumberOfFails.GetArray();
   int                                 number_of_columns    = TestEnable.GetNumOfElements();
#endif
   int column = 0;
   for (column = 0; column < number_of_columns; column++)
   {
      NumberOfTests_arg[column] = 0;
      NumberOfFails_arg[column] = 0;
   }
   TotalTests = 0;
   TotalFails = 0;
   int channelFailed = 0;
   char	   slotNumBuff[1024];
   char	   msgBuff[1024];
   char	   msgBuff2[1024];
   int	   pec_slot		= 0;
   int	   channelFailCnt	= 0;
   int	   pinNum, i;
   int	   Head = 0;
   int32   cycle_count(0);
   int	   timeout(0);
   int     globalFail = 0;
   int32   globalFailmask = 0x10001;
   int32 expected0 = 0;
   int32 expected1 = 1;
   int32 expected62 = 62;
   char    title[256];
   DiagPinInfo pinInfo(Head,PinUT);
   DiagOpVar   StoredState("MsdStoredState", EXPR_BOOLEAN, FALSE, __FILE__, __LINE__);
   msdStoredState(StoredState.Boolean());
   DiagLoaders load;
   NewString     PatFile;
   NewString     TmgFile;
   NewString     SeqTbleName;
   NewString     SeqTbleName1;
   sprintf(title,"digital_ck:%s", "CheckTSets");
   DLog.SetFormat(HexFormat);
   DLog.SetParameters(1, 0, 1024);
   DLog.SetTestTitle(title);

   dclLevelInit(PinUT);
   setupMsdMode(PinUT, TRUE);

   //////////////////////////////////////////////////////////////////////////////////////////////
   // Start loop //
   //////////////////////////////////////////////////////////////////////////////////////////////

   DiagSupportLib::GetTaskParameter("BoardType", boardType, dcv_PEC16);

   column = (dcv_PEC16 == boardType) ? PEC16_COL : PECFX2_COL;
   {
      DiagNormalRun ExecPatt(PreMicroflow_arg[column], PostMicroflow_arg[column]);
      removeQuotes(PatternFile_arg[column], PatFile);
      removeQuotes(SequenceTable_arg[column], SeqTbleName);
      removeQuotes(SequenceTable_1_arg[column], SeqTbleName1);
      timeout = GenericInt_arg[column] >= TR_NO_INT ? 0x3000 : GenericInt_arg[column];
      
      //////////////////////////////////////////////////////////////////////////////////////////////
      // Check for test enable 
      /////////////////////////////////////////////////////////////////////////////////////////////

      DLog.DispSubTitle(subTestTitle[column]);
      DLog.SetFormat(HexFormat);
      DLog.SetParameters(1, 0, 1024);
      
      //////////////////////////////////////////////////////////////////////////////////////////////
      // Test TsetTest Test 
      //////////////////////////////////////////////////////////////////////////////////////////////
      
      loadFile(load, PatFile, TmgFile, pinInfo, NoMarkerCal_arg[column], RefClock_arg[column], BoardType_arg[column]); 
      int entries = Entries(pinInfo, BdEnumToBd(BoardType_arg[column]));
      
      // set the drive, compare, load and PPMU levels
      HVrelaysetup(pinInfo);
      firstFail(MSD_FIRST_FAIL_CONTINUE);
      EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(10);
      
      if (TSet_No_Fails_arg[column])
      {
         ///////////////////////////////////////////////////////////////////////////////
         // Test all channels "PASS"
         ///////////////////////////////////////////////////////////////////////////////
         DLog.Printf("       PecFx Tset: No Fails Test\n");
         DLog.setTestIDIncrement(0);
         
         // Run the pattern at the "pass" label.  All channels should pass
         safeBurst(ExecPatt, load, SeqTbleName, timeout);
         
         // Read Cycle Counter
         if(Cycle_Count_arg[column])
         {
            sprintf(msgBuff, "        Tset Test (w/o Fails) Cycle Count: %d",cycle_count);
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
               if (pinNum%PINS_PER_PE != 0) continue;
               
               cycle_count = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, _TSTCA16, ~pinNum, 0) : (expected1 + 1);
               
               if (!DLog.Above(pinNum, cycle_count, expected1, msgBuff))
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
         // read the global fail, channel fails, and channel fail counters
         if(Global_Fail_arg[column])
         {
            sprintf(msgBuff, "        Tset Test (w/o Fails) Global Fail: Expected Pass");
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
               if (pinNum%PINS_PER_PE != 0) continue;
               
               globalFail = tr_sp->hwp_to_hw ? 
                            ((tr_read_int(TPA_0, TSFS, ~pinNum, 0) & globalFailmask) ? 1 : 0) : 
                            expected0;
               
               // Process the failures
               if (!DLog.Equal(pinNum, globalFail, expected0, msgBuff))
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
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            
            pec_slot = PinToTestHeadSlot(pinNum);
            sprintf(slotNumBuff,"PecFx in Slot %d",pec_slot); 
            
            channelFailed = tr_sp->hwp_to_hw ? 
                            ((tr_read_int(TPA_0, FAFPIN, ~pinNum, 0) & (1 << (pinNum%PINS_PER_PE))) ? 1 : 0) : 
                            expected0;
            channelFailCnt = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, PFCNT, ~pinNum, 0) : expected0;
            sprintf(msgBuff,  "        Channel[%d] : FailCount = %d, Expected 0", pinNum, channelFailCnt);
            sprintf(msgBuff2, "        Channel[%d] : FailFlag = %d, Expected 0", pinNum, channelFailed);
            
            if ((!DLog.Equal(pinNum, channelFailCnt, expected0, msgBuff)) ||
                (!DLog.Equal(pinNum, channelFailed, expected0, msgBuff2)))
            {
               DLog.HaltOnError("Tset: No Fails Test - Halt On Error!");
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               DLog.HaltOnTest("Tset: No Fails Test - Halt On Test!");
               NumberOfTests_arg[column]++;
            }
         }
         DLog.setTestIDIncrement(1);
      }  //TSet_No_Fails_arg[column]
      
      if (TSet_With_Fails_arg[column])
      {
         ///////////////////////////////////////////////////////////////////////////////
         // Test all channels "FAIL"
         ///////////////////////////////////////////////////////////////////////////////
         DLog.Printf("       PecFx Tset: With Fails Test\n");
         DLog.setTestIDIncrement(0);
         
         unmaskTestedPins(pinInfo, BdEnumToBd(BoardType_arg[column]));
         
         // Run the pattern at the "fail" label.  All channels should pass
         safeBurst(ExecPatt, load, SeqTbleName1, timeout);
         
         // Read Cycle Counter
         if(Cycle_Count_arg[column])
         {
            sprintf(msgBuff, "        Tset Test (w/Fails) Cycle Count: %d",cycle_count);
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));  
               if (pinNum%PINS_PER_PE != 0) continue;
               
               cycle_count = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, _TSTCA16, ~pinNum, 0) : (expected1 + 1);
               
               if (!DLog.Above(pinNum, cycle_count, expected1, msgBuff))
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
         // read the global fail, channel fails, and channel fail counters
         if(Global_Fail_arg[column])
         {
            sprintf(msgBuff, "        Tset Test (w/o Fails) Global Fail: Expected Fail");
            // Process the failures
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
               if (pinNum%PINS_PER_PE != 0) continue;
               
               globalFail = tr_sp->hwp_to_hw ? 
                            ((tr_read_int(TPA_0, TSFS, ~pinNum, 0) & globalFailmask) ? 1 : 0) : 
                            expected1;
               if (!DLog.Equal(pinNum, globalFail, expected1, msgBuff))
               {
                  DLog.HaltOnError("Tset Test (w/ Fails) Global Fail - Halt On Error!");
                  NumberOfTests_arg[column]++;
                  NumberOfFails_arg[column]++;
               }
               else
               {
                  DLog.HaltOnTest("Tset Test (w/ Fails) Global Fail - Halt On Test!");
                  NumberOfTests_arg[column]++;
               }
            }
         }
         
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pinNum = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
            
            pec_slot = PinToTestHeadSlot(pinNum);
            sprintf (slotNumBuff,"PecFx in Slot %d",pec_slot); 
            
            channelFailed = tr_sp->hwp_to_hw ? 
                            ((tr_read_int(TPA_0, FAFPIN, ~pinNum, 0) & (1 << (pinNum % PINS_PER_PE))) ? 1 : 0) : 
                            expected1;
            channelFailCnt = tr_sp->hwp_to_hw ? tr_read_int(TPA_0, PFCNT, ~pinNum, 0) : expected62;
            sprintf(msgBuff,  "        Channel[%d] : FailCount = %d, Expected %d", pinNum, channelFailCnt, expected62);
            sprintf(msgBuff2, "        Channel[%d] : FailFlag = %d, Expected %d", pinNum, channelFailed, expected1);
            
            if ((!DLog.Equal(pinNum, channelFailCnt, expected62, msgBuff)) ||
                (!DLog.Equal(pinNum, channelFailed, expected1, msgBuff2)))
            {
               DLog.HaltOnError("Tset Test:  With Fails Test - Halt On Error!");
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               DLog.HaltOnTest("Tset Test:  With Fails Test - Halt On Test!");
               NumberOfTests_arg[column]++;
            }
         }
         DLog.setTestIDIncrement(1);
      }  //TSet_With_Fails_arg[column]
      
      /////////////////////////////////////////////////////////////////////////////////
      // DLOG Final Test results
      /////////////////////////////////////////////////////////////////////////////////
      TotalTests += NumberOfTests_arg[column];
      TotalFails += NumberOfFails_arg[column];
   }

   return((tm_rslt)FALSE);
} // TsetTest::Execute */

void TsetTest::setupTask(evc_Pgid testPins)
{
   bool tmpBool;

   PinUT = testPins;

   if (DiagSupportLib::GetCharParameter("TSet_With_Fails", tmpBool))
      { TSet_No_Fails_arg[0] = TSet_No_Fails_arg[1] = tmpBool; }
    else
      { TSet_No_Fails_arg[0] = TSet_No_Fails_arg[1] = false; }

   if (DiagSupportLib::GetCharParameter("TSet_With_Fails", tmpBool))
      { TSet_With_Fails_arg[0] = TSet_With_Fails_arg[1] = tmpBool; }
    else
      { TSet_With_Fails_arg[0] = TSet_With_Fails_arg[1] = false; }
}

//////////////////////////////////////
// Local functions                  //
//----------------------------------//

//*********************************************************************************/
//*********************************Local Function**********************************/
//*********************************************************************************/

int loadFile(DiagLoaders& load, const char* PatFile, const char* TmgFile, DiagPinInfo& pinInfo, boolean noMker, dcv_Clksel refclk, dcv_Boardtype Bdtype) { 

   boolean  loaded = FALSE; 

  // **************************************************************************************
  // *  Load the Pattern, Timing and sequence table Objects
  // **************************************************************************************

   loaded = load.both(PatFile, &pinInfo, TmgFile, noMker, refclk, Bdtype);

   return loaded ;
}
void safeBurst (DiagNormalRun& ExecPatt, DiagLoaders& load,char * labelName, int timeout)
{
  
   load.setSequence(labelName);
   ExecPatt.start(timeout);
} // burstHere
void unmaskTestedPins(DiagPinInfo& pinInfo, int bd)
{
   write_int(FAPFM, getValidPins(pinInfo, 0), 0xFFFFFFFF,0);
   write_int(FAPFM, getValidPins(pinInfo, bd), 0xAAAAAAAA,0);
}
void HVrelaysetup(DiagPinInfo& pinInfo)
{
      write_int(PERLY, getValidPins(pinInfo, 2), 0x3300, 0);
}



//------------------------------------------------------------------------------
void TsetTest::MakeReady( EVt_MethodStages  )
{
} // TsetTest::MakeReady */

//------------------------------------------------------------------------------
void TsetTest::StartUp( void )
{
} // TsetTest::StartUp */

//------------------------------------------------------------------------------
boolean TsetTest::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // TsetTest::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue TsetTest::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // TsetTest::RTParamCheck */

//------------------------------------------------------------------------------
void TsetTest::Reset( void )
{
} // TsetTest::Reset */

//------------------------------------------------------------------------------
void TsetTest::Release( void )
{
} // TsetTest::Release */

//------------------------------------------------------------------------------
void TsetTest::Help( void )
{
} // TsetTest::Help */

//------------------------------------------------------------------------------
void TsetTest::ProgramLoad( void )
{
} // TsetTest::ProgramLoad */

//------------------------------------------------------------------------------
void TsetTest::ProgramUnLoad( void )
{
} // TsetTest::ProgramUnLoad */

//------------------------------------------------------------------------------
void TsetTest::ProcessStart( void )
{
} // TsetTest::ProcessStart */

//------------------------------------------------------------------------------
void TsetTest::ProcessEnd( void )
{
} // TsetTest::ProcessEnd */

//------------------------------------------------------------------------------
void TsetTest::ResetRecover( void )
{
} // TsetTest::ResetRecover */

//------------------------------------------------------------------------------
const char* TsetTest::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TsetTest::CompileDate */

