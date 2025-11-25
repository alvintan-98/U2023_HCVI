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
// Module:  PatDpmDr.cxx (was PecFx_PatDpmDrCmpTest.cpp)
//
// Purpose: TestMethod file for PECFX checker
//
// Authors:   	Craig Arnzen / Bojan Rip
// 
// Description:	This module verifies the ability to burst a drive/compare pattern from 
//    			Deep Pattern Memory (DPM).
// 
//    			The test is performed as a 2 step process.
//    				 Verify drive & compare without fails.
//    				   1) drive patterns greater than the FIFO.
//    				   2) drive patterns patterns from deep in memory	
// 
//    			Verify drive & compare without fails:
//    				Each channel is tested for drive and compare data.  No failures are expected.
//                    For larger(deeper) patterns the tri-state mode is used to 
// 
//    			Each channel is verfied against itself thru the use of timing sets and the ability
//    			to drive data from period N into period N+1.  The drive data of a channel driven 
//    			into period N+1 is compared to itself also in period N+1.
// 
//    			In each step, the global fail (ReadGlobalFail), the read channel fails (ReadFails), and the 
//    			read channel fail counters (ReadFailCount) are verified.
//                
// CURRENT VERSION 1.8
// ---------------------------------------------------------------------------------------------------------
// Revision History:
// 
//  04/22/2005  1.0    Initial revision                                                   David L. Boudreau
//  05/24/2005  1.1    Updated for API and code corrections                               Craig Arnzen
//  06/08/2005  1.2    updated for code corrections and clean-up                          Craig Arnzen
//  06/14/2005  1.3    Major code update with timing setup fix                            Bojan Rip
//  06/15/2005  1.4    Optimized program and removed resets between two pattern bursts    Bojan Rip
//  06/15/2005  1.5    Added PecFx_Initialize() to end of test, verified operation        Bojan Rip
//  06/16/2005  1.6    Changed order of tests 					    Bojan Rip
//  07/12/2005  1.7    Corrected DLog statements                                          Craig Arnzen
//  08/02/2005  1.8    Corrected BurstEnable() calls                                      Alexei Goriainov
// ---------------------------------------------------------------------------------------------------------
//
// History after conversion to TM:
//          051213  htc  Rev. 1.0  Created from PecFx_PatDpmDrCmpTest.cpp
//          060208 -mpb- Rev. 1.1  Changed datalogger to global object.
//          060524 -htc- Rev. 1.2  SPR 108212 - Disable global fail and cycle counter check.
//          070226 -mpb- Rev. 2.0  SPR 111920 - Remove useage of TS_Obj.
//
////////////////////////////////////////////////////////////////////////////////////

#include "PatDpmDr.hxx"
#include "PatDpmDr.mid"
#include "diagOpVar.hxx"
#include "diagRunPattern.hxx"
#include "diagLoaders.hxx"
#include "diagFindFile.hxx"
#include <checker_dlog.hxx>
#include <dcv_Funcs.hxx>
#include "PinToSlot.h"  //for PinToTestHeadSlot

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

namespace
{
   char PatternFile_arg[2][128] = {"'PatDpmDrCmpTest1.pat'", "'PatDpmDrCmpTest1_HD.pat'"};
//   char PatternFile_1_arg[2][128] = {"'PatDpmDrCpmTest2.pat'", "'PatDpmDrCpmTest2_HD.pat'"};
   char TimingFile_arg[2][128] = {"''", "''"};
   char SequenceTable_arg[2][128] = {"'FIFO'", "'FIFO_HD'"};
   char SequenceTable_1_arg[2][128] = {"'deep'", "'deep_HD'"};
   dcv_Boardtype Boardtype_arg[2] = {dcv_PEC16, dcv_PECFX2 };
   BaseSymbol* PreMicroflow_arg[2]  = {NULL, NULL};
   BaseSymbol* PostMicroflow_arg[2] = {NULL, NULL};

   boolean FIFO_Test_arg[2] = {FALSE, FALSE};
   boolean Deep_Pattern_arg[2] = {FALSE, FALSE};

    boolean Global_Fail_arg[2] = {FALSE, FALSE};
    boolean Cycle_Count_arg[2] = {FALSE, FALSE};
    boolean NoMarkerCal_arg[2] = {TRUE, TRUE};
    dcv_Clksel RefClock_arg[2] = {Clk0, Clk0};
    int GenericInt_arg[2] = {0, 0}; //???

    int boardType = -1;
    const char *subTstTitle[] = {"PEC16_DpmDrive", "PECHD_DpmDrive"};
};


//------------------------------------------------------------------------------
tm_rslt PatDpmDr::Execute( void )
{

   XS_VerifyPinGroup(PinUT);

#if 0
//   EVt_global_result = NO_TEST;
   boolean*                            TestEnable_arg       = ( boolean* )TestEnable.GetArray(); 
   EV_String*                          PatternFile_arg      = ( EV_String* )PatternFile.GetArray(); 
//   EV_String*                          PatternFile_1_arg    = ( EV_String* )PatternFile_1.GetArray(); 
   EV_String*                          TimingFile_arg       = ( EV_String* )TimingFile.GetArray(); 
//   EV_String*                          TimingFile_1_arg     = ( EV_String* )TimingFile_1.GetArray(); 
   EV_String*                          SequenceTable_arg    = ( EV_String* )SequenceTable.GetArray(); 
   EV_String*                          SequenceTable_1_arg  = ( EV_String* )SequenceTable_1.GetArray(); 
   boolean*                            FIFO_Test_arg        = ( boolean* )FIFO_Test.GetArraxy(); 
   boolean*                            Deep_Pattern_arg     = ( boolean* )Deep_Pattern.GetArray(); 
   boolean*                            Global_Fail_arg      = ( boolean* )Global_Fail.GetArray(); 
   boolean*                            Cycle_Count_arg      = ( boolean* )Cycle_Count.GetArray(); 
   int*                                GenericInt_arg       = ( int* )GenericInt.GetArray(); 
//   int*                                GenericInt_1_arg     = ( int* )GenericInt_1.GetArray(); 
//   tr_float_t*                         GenericFloat_arg     = ( tr_float_t* )GenericFloat.GetArray(); 
//   const char**                        GenericFloat_unit    = GenericFloat.GetUnit(); 
   BaseSymbol**                        PreMicroflow_arg     = ( BaseSymbol** )PreMicroflow.GetArray(); 
   BaseSymbol**                        PostMicroflow_arg    = ( BaseSymbol** )PostMicroflow.GetArray(); 
   boolean*                            NoMarkerCal_arg      = ( boolean* )NoMarkerCal.GetArray(); 
   dcv_Clksel*                         RefClock_arg         = ( dcv_Clksel* )RefClock.GetArray(); 
   dcv_Boardtype*                      Boardtype_arg        = ( dcv_Boardtype* )Boardtype.GetArray(); 
   int*                                NumberOfTests_arg    = ( int* )NumberOfTests.GetArray(); 
   int*                                NumberOfFails_arg    = ( int* )NumberOfFails.GetArray(); 
   int                                 number_of_columns    = TestEnable.GetNumOfElements();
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
   char title[256];
   int channelFailed = 0;
//   boolean patternFailed = FALSE;
   char	   slotNumBuff[1024];
   char	   msgBuff[1024];
   char	   msgBuff2[1024];
//   char    patternPath[512];
   int	   pec_slot		= 0;
   int	   channelFailCnt	= 0;
   int	   i, pin;
   int	   Head = 0;
   int32   cycle_count;
//   double  patternBurstTimeOut=0.2;  // 200ms seconds
   int   globalFail = 0;
   int32 globalFailmask = 0x10001;
//   int   globalCount = 0;
   int32 expected0 = 0;
   int32 expected1 = 1;
//   int32 expected2 = 2;
//   int32 expected4 = 4;
   int32 expected296 = 296;
   int32 expected1077 = 1077;
   ev_multi_int32 mval;
   DiagPinInfo pinInfo(Head,PinUT);
   DiagOpVar   StoredState("MsdStoredState", EXPR_BOOLEAN, FALSE, __FILE__, __LINE__);
   msdStoredState(StoredState.Boolean());
   DiagLoaders load;
   NewString     PatFile;
   NewString     TmgFile;
   NewString     PatFile1;
   NewString     TmgFile1;
   NewString     SeqTbleName;
   NewString     SeqTbleName1;

   sprintf(title,"digital_ck:DpmDrive");  //%s",(char*)(EV_NS(evc_RunTime::GetTestObjectName())));
   DLog.SetTestTitle(title);
   DLog.setTestIDIncrement(0);
   
   maskAllPins(pinInfo);
//   HVrelaysetup(pinInfo);
  
   dclLevelInit(PinUT);
   setupMsdMode(PinUT, TRUE);

   //////////////////////////////////////////////////////////////////////////////////////////////
   // Start loop //
   //////////////////////////////////////////////////////////////////////////////////////////////

   DiagSupportLib::GetTaskParameter("BoardType", boardType, dcv_PEC16);

   column = (boardType == dcv_PEC16) ? 0 : 1;
   
//   for (column = 0; column < number_of_columns; column++)
   {

      DiagNormalRun ExecPatt(PreMicroflow_arg[column], PostMicroflow_arg[column]);
      removeQuotes(PatternFile_arg[column], PatFile);
      removeQuotes(TimingFile_arg[column], TmgFile);
      removeQuotes(SequenceTable_arg[column], SeqTbleName);
      removeQuotes(SequenceTable_1_arg[column], SeqTbleName1);
      
      DLog.DispSubTitle(subTstTitle[column]);
      DLog.setTestIDIncrement(0);
      DLog.SetFormat(HexFormat);
      DLog.SetParameters(1, 0, 1024);
      
      tr_write_int(FCMASKA, ~0, 0xffffffff, 0);
      loadFile(load, PatFile, TmgFile,SeqTbleName, pinInfo, NoMarkerCal_arg[column], RefClock_arg[column], Boardtype_arg[column]); 
 
      int entries = Entries(pinInfo, BdEnumToBd(Boardtype_arg[column]));
      unmaskTestedPins(pinInfo, BdEnumToBd(Boardtype_arg[column]));    
      
      if (FIFO_Test_arg[column])
      {
         //////////////////////////////////////////////////////////////////////////////////////////////
         // Test #1 - Verify drive & compare without fails
         //////////////////////////////////////////////////////////////////////////////////////////////
         DLog.Printf("      Pec DPM Drive/Compare: FIFO Test\n");
         DLog.setTestIDIncrement(0);
         
         // Run the pattern at the "pass" label.  All channels should pass
         load.setSequence(SeqTbleName);
         ExecPatt.start(GenericInt_arg[column] >= TR_NO_INT ? 0x3000 : GenericInt_arg[column]);
         
         // Read Cycle Counter
         if(Cycle_Count_arg[column])
         {
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pin = pinAvailable(pinInfo, i, BdEnumToBd(Boardtype_arg[column]));               
            
               if (pin%PINS_PER_PE != 0) continue;
               
               cycle_count = tr_read_int(TPA_0, _TSTCA16, ~pin, 0);
               sprintf(msgBuff, "        Cycle Count: %d, expected 296",cycle_count);
               
               if ((!DLog.Above(pin, cycle_count, expected1, msgBuff)) ||
                   (!DLog.Above(pin, cycle_count, expected296, msgBuff)))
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
         if(Global_Fail_arg[column])
         {
            sprintf(msgBuff, "        Pattern Test Global Fail ");
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pin = pinAvailable(pinInfo, i, BdEnumToBd(Boardtype_arg[column]));               

               if (pin%PINS_PER_PE != 0) continue;
               
               globalFail = (tr_read_int(TPA_0, TSFS, ~pin, 0) & globalFailmask) ? 1 : 0;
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
         for (i = 0; i < entries; i++) 
         {
            pin = pinAvailable(pinInfo, i, BdEnumToBd(Boardtype_arg[column]));               
            
            pec_slot = PinToTestHeadSlot(pin);
            sprintf (slotNumBuff,"Pec in Slot %d",pec_slot); 
            
            channelFailed = (tr_read_int(TPA_0, FAFPIN, ~pin, 0) & (1 << (pin%PINS_PER_PE))) ? 1 : 0;
            channelFailCnt = tr_read_int(TPA_0, PFCNT, ~pin, 0);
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
         
      }  //FIFO_Test
      
      if (Deep_Pattern_arg[column])
      {
         //////////////////////////////////////////////////////////////////////////////////////////////
         // Verify deep vector patterns:
         //////////////////////////////////////////////////////////////////////////////////////////////
         DLog.Printf("      Pec DPM Drive/Compare: Deep Pattern Test\n");
         DLog.setTestIDIncrement(0);
         
         loadFile(load, PatFile1, TmgFile1,SeqTbleName1, pinInfo, NoMarkerCal_arg[column], RefClock_arg[column], Boardtype_arg[column]); 
         
         // Run the pattern at the "pass" label.  All channels should pass
         load.setSequence(SeqTbleName1);
         ExecPatt.start(GenericInt_arg[column] >= TR_NO_INT ? 0x3000 : GenericInt_arg[column]);
         
         // Read Cycle Counter
         if(Cycle_Count_arg[column])
         {
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pin = pinAvailable(pinInfo, i, BdEnumToBd(Boardtype_arg[column]));               

               if (pin%PINS_PER_PE != 0) continue;
               
               cycle_count = tr_read_int(TPA_0, _TSTCA16, ~pin, 0);
               sprintf(msgBuff, "        Cycle Count : %d, expected 1077",cycle_count);
               
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               if ((!DLog.Above(pin, cycle_count, expected1, msgBuff)) ||
                   (!DLog.Above(pin, cycle_count, expected1077, msgBuff)))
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
         if(Global_Fail_arg[column])
         {
            sprintf(msgBuff, "        DPM Deep Pattern Test Global Fail ");
            for (i = 0; i < entries; i++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
               
               pin = pinAvailable(pinInfo, i, BdEnumToBd(Boardtype_arg[column]));               

               if (pin%PINS_PER_PE != 0) continue;
               
               globalFail = (tr_read_int(TPA_0, TSFS, ~pin, 0) & globalFailmask) ? 1 : 0;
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
         if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
         
         for (i = 0; i < entries; i++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return((tm_rslt)FALSE);
            
            pin = pinAvailable(pinInfo, i, BdEnumToBd(Boardtype_arg[column]));               
            
            pec_slot = PinToTestHeadSlot(pin);
            sprintf (slotNumBuff,"Pec in Slot %d",pec_slot); 
            
            channelFailed = (tr_read_int(TPA_0, FAFPIN, ~pin, 0) & (1 << (pin % PINS_PER_PE))) ? 1 : 0;
            channelFailCnt = tr_read_int(TPA_0, PFCNT, ~pin, 0);
            sprintf(msgBuff,  "        Channel[%d] : FailCount = %d, Expected 0", pin, channelFailCnt);
            sprintf(msgBuff2, "        Channel[%d] : FailFlag = %d, Expected 0", pin, channelFailed);
            
            if ((!DLog.Equal(pin, channelFailCnt, expected0, msgBuff)) ||
                (!DLog.Equal(pin, channelFailed, expected0, msgBuff2)))
            {
               DLog.HaltOnError("Drive/Compare: Deep Pattern - Halt On Test!");
               NumberOfTests_arg[column]++;
               NumberOfFails_arg[column]++;
            }
            else
            {
               DLog.HaltOnTest("Drive/Compare: Deep Pattern - Halt On Test!");
               NumberOfTests_arg[column]++;
            }
         }
         DLog.setTestIDIncrement(1);
      }  //Deep_Pattern
      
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
}
// PatDpmDr::Execute

void PatDpmDr::setupTask(evc_Pgid testPins)
{
    PinUT = testPins;
}

void MsdDpmDrChk::TaskSetup(const utl_IPinML&)
{
    bool tmpBool;

    if (DiagSupportLib::GetCharParameter("FIFO", tmpBool))
    { FIFO_Test_arg[0] = FIFO_Test_arg[1] = tmpBool; }
    else
    { FIFO_Test_arg[0] = FIFO_Test_arg[1] = false; }

    if (DiagSupportLib::GetCharParameter("DeepPattern", tmpBool))
    { Deep_Pattern_arg[0] = Deep_Pattern_arg[1] = tmpBool; }
    else
    { Deep_Pattern_arg[0] = Deep_Pattern_arg[1] = false; }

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

void MsdDpmDrChk::TaskCleanup(const utl_IPinML& iPins)
{
   std::unique_ptr<PatDpmDr> inst(new PatDpmDr);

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

//------------------------------------------------------------------------------
void PatDpmDr::MakeReady( EVt_MethodStages  )
{
} // PatDpmDr::MakeReady */

//------------------------------------------------------------------------------
void PatDpmDr::StartUp( void )
{
} // PatDpmDr::StartUp */

//------------------------------------------------------------------------------
boolean PatDpmDr::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // PatDpmDr::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue PatDpmDr::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // PatDpmDr::RTParamCheck */

//------------------------------------------------------------------------------
void PatDpmDr::Reset( void )
{
} // PatDpmDr::Reset */

//------------------------------------------------------------------------------
void PatDpmDr::Release( void )
{
} // PatDpmDr::Release */

//------------------------------------------------------------------------------
void PatDpmDr::Help( void )
{
} // PatDpmDr::Help */

//------------------------------------------------------------------------------
void PatDpmDr::ProgramLoad( void )
{
} // PatDpmDr::ProgramLoad */

//------------------------------------------------------------------------------
void PatDpmDr::ProgramUnLoad( void )
{
} // PatDpmDr::ProgramUnLoad */

//------------------------------------------------------------------------------
void PatDpmDr::ProcessStart( void )
{
} // PatDpmDr::ProcessStart */

//------------------------------------------------------------------------------
void PatDpmDr::ProcessEnd( void )
{
} // PatDpmDr::ProcessEnd */

//------------------------------------------------------------------------------
void PatDpmDr::ResetRecover( void )
{
} // PatDpmDr::ResetRecover */

//------------------------------------------------------------------------------
const char* PatDpmDr::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // PatDpmDr::CompileDate */

