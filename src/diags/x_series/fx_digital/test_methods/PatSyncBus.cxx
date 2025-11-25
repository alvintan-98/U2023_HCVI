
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
// Module:  PatSyncBus.cxx (was PecFx_PatSlaveSyncBusTest.cpp)
//
// Purpose: TestMethod file for PECFX checker
//
// | Authors:   	Rick Hall
// |
// | Description:	This module verifies the ability to have each pincard drive the syncbus and all others to recieve
// |                Global Flag as slave pincards.This test will also asure that the correct cycle count for each channel
// |                has been recorded and compared against expect value.
// |
// |                
// |
// | CURRENT VERSION  1.3
// |
// | ---------------------------------------------------------------------------------------------------------
// | Revision History:
// | 
// |    06/20/2005   1.0    Initial revision                                        Rick Hall
// |    07/27/2005   1.1    Fixed function references to calls                      Alexei Goriainov
// |    07/29/2005   1.2    Fix pgid vs channel number mismatch	                    Alexei
// |    07/30/2005   1.3    Changed expected cycle count to 105	                    Rick Hall
// | ---------------------------------------------------------------------------------------------------------
//
//-- PecFx_PatSlaveSyncBusTest Descrition:
//Declare three different versions of pin iterators due to nested loops.
//Perform Initialize routines to place the pecfx and syn line controls in proper state
//Load pattern file
//Begin loop that will tell each pecfx in the system to be a master driving all 7 sync lines to the fac
//The fac will be told to monitor the specified sync line and generate a global flag when the sync line is recieved.
//The pattern file will go into a loop that tells all pecf board to wait for global flag
//before the pattern file is forced to stop, all pecfx patgens will be checked to see if they are running after the pattern 
//should have already finished.
//All pecfx channel patgens cycle counters will be read to assure the expected number of vector cycles were recorded.
//The master pecfx loop will new perform the above sequence on the next available pecfx in the system.
//This loop will continue until all pecfx boards have been able to be a master.
//
// ---------------------------------------------------------------------------------------------------------
// History after conversion to TM:
//          060309  htc  Rev. 1.0  Created 
//          060310  htc  Rev. 1.1  Changed datalogger to global object.
//          070226 -mpb- Rev. 2.0  SPR 111920 - Remove useage of TS_Obj.
//
////////////////////////////////////////////////////////////////////////////////////

#include "PatSyncBus.hxx"
#include "PatSyncBus.mid"
#include "diagOpVar.hxx"
#include "diagRunPattern.hxx"
#include "diagLoaders.hxx"
#include "diagFindFile.hxx"
#include "PinToSlot.h"  //for PinToTestHeadSlot
#include <checker_dlog.hxx>
#include <dcv_Funcs.hxx>
#include "Source/IDrivers/IDrivers.h"
#include "Source/IDrivers/InitTester.h"

using namespace DCV;
// Local Utilities
//---------------------------------------------//
static void setupSynLineDrivers(int masterPecSlot, int syncLineIndex);
static void connectSyncBustoClock(int MasterPecPin, int syncLine);
static void disconnectAllSyncBustoClock(int MasterPecPin);
static void connectMasterPecSyncToBackplane(int MasterPecPin, int syncLine, boolean clearPrevious);
static void disconnectMasterPecSyncToBackplane(int MasterPecPin);
static void enablePatternGlobalFlagOnSync(int sync_line);
static void disablePatternGlobalFlagOnSync();
static  int loadFile(DiagLoaders& load, const char* PatFile, const char* TmgFile, const char* Sequence, DiagPinInfo& pinInfo, boolean noMker, dcv_Clksel refclk = Clk0, dcv_Boardtype Bdtype = dcv_PEC);    
static  int safeBurst (DiagNormalRun& ExecPatt, DiagLoaders& load,char * labelName, int timeout);
static void HVrelaysetup(DiagPinInfo& pinInfo);
static void maskAllPins(DiagPinInfo& pinInfo);

//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
namespace
{
   char PatternFile_arg[2][128]     = {"'PatSlaveSyncBusTest.pat'", "'PatSlaveSyncBusTest.pat'"};
   char TimingFile_arg[2][128]      = {"''", "''"};
   char SequenceTable_arg[2][128]   = {"'SyncStart'", "'SyncStart'"};
   char SubTitle_arg[2][128]        = {"PEC16_SlaveSyncBus", "PECHD_SlaveSyncBus"};

   int GenericInt_arg[2]            = {0x3000, 0x3000};
   int NumberOfTests_arg[2]         = {0, 0};
   int NumberOfFails_arg[2]         = {0, 0};

   BaseSymbol* PreMicroflow_arg[2]  = {NULL, NULL};
   BaseSymbol* PostMicroflow_arg[2] = {NULL, NULL};
}

tm_rslt PatSyncBus::Execute( void )
{
#if 0
   EVt_global_result = NO_TEST;
#endif
   boolean*                            TestEnable_arg       = ( boolean* )TestEnable.GetArray();
#if 0
   EV_String*                          PatternFile_arg      = ( EV_String* )PatternFile.GetArray(); 
   EV_String*                          TimingFile_arg       = ( EV_String* )TimingFile.GetArray(); 
   EV_String*                          SequenceTable_arg    = ( EV_String* )SequenceTable.GetArray(); 
   int*                                GenericInt_arg       = ( int* )GenericInt.GetArray(); 
#endif
   int*                                CycleCount_arg       = ( int* )CycleCount.GetArray(); 
   int*                                HiLimit_arg          = ( int* )HiLimit.GetArray(); 
   int*                                LoLimit_arg          = ( int* )LoLimit.GetArray(); 
#if 0
   BaseSymbol**                        PreMicroflow_arg     = ( BaseSymbol** )PreMicroflow.GetArray(); 
   BaseSymbol**                        PostMicroflow_arg    = ( BaseSymbol** )PostMicroflow.GetArray(); 
#endif
   boolean*                            NoMarkerCal_arg      = ( boolean* )NoMarkerCal.GetArray(); 
   dcv_Clksel*                         RefClock_arg         = ( dcv_Clksel* )RefClock.GetArray(); 
   dcv_Boardtype*                      BoardType_arg        = ( dcv_Boardtype* )BoardType.GetArray(); 
#if 0
   int*                                NumberOfTests_arg    = ( int* )NumberOfTests.GetArray(); 
   int*                                NumberOfFails_arg    = ( int* )NumberOfFails.GetArray(); 
#endif
   int                                 number_of_columns    = TestEnable.GetNumOfElements();
   int column = 0;
   for (column = 0; column < number_of_columns; column++)
   {
      NumberOfTests_arg[column] = 0;
      NumberOfFails_arg[column] = 0;
   }
   
   TotalTests = 0;
   TotalFails = 0;
   char    title[256];
   char	   msgBuff[1024];
   char    patternPath[512];
   int	   i, ii, iii, success;
   int	   channel  = 0;
   int	   pec_slot = 0;
   int	   MasterPec(0), MasterPecNum(0), SlavePec(0), SlavePecCycle(0), slavePecSlot(0), masterPecSlot(0), syncLineIndex(0);
   int	   Head = 0;
   int32   cycleCount;
   double  patternBurstTimeOut=0.2;  // 200ms seconds
   int32   expected = 0;
   int32   busybit = 0x1;
   int32   patternNotDonePec = 0,patternNotDoneFac = 0, patternDoneFac = 0 ;
   NewString     PatFile;
   NewString     TmgFile;
   NewString     SeqTbleName;
   DiagNormalRun  execPatt;
   DiagPinInfo   pinInfo(Head,PinUT);
   DiagOpVar     StoredState("MsdStoredState", EXPR_BOOLEAN, FALSE, __FILE__, __LINE__);
   msdStoredState(StoredState.Boolean());
   DiagLoaders load;
   DiagCriteriaInt log;

#if 0
   sprintf(title,"digital_ck:%s",(char*)(EV_NS(evc_RunTime::GetTestObjectName())));
#endif
   sprintf(title,"digital_ck:%s", "CheckSlaveSyncBus");
   DLog.SetTestTitle(title);
   DLog.setTestIDIncrement(0);
   maskAllPins(pinInfo);
   HVrelaysetup(pinInfo);
   //////////////////////////////////////////////////////////////////////////////////////////////
   // Start loop //
   //////////////////////////////////////////////////////////////////////////////////////////////
   
   for (column = 0; column < number_of_columns; column++)
   {
      ///////////////////////////////////////////////////////////////////////////////////////////
      // Check for test enable 
      ///////////////////////////////////////////////////////////////////////////////////////////
      
      if (!TestEnable_arg[column]) continue;

#if 0
      if( tr_sp->reset_flag != EVs_RUN_MODE)
         EVt_TM_RETURN(EVt_global_result, EVt_result_colors);
      DLog.DispSubTitle((char*)(EV_NS(evc_RunTime::GetTestColTitle(column))));
#endif
      DLog.DispSubTitle(SubTitle_arg[column]);
      DLog.SetFormat(HexFormat);
      DLog.SetParameters(1, 0, 1024);

      DiagNormalRun ExecPatt(PreMicroflow_arg[column], PostMicroflow_arg[column]);
      removeQuotes(PatternFile_arg[column], PatFile);
      removeQuotes(TimingFile_arg[column], TmgFile);
      removeQuotes(SequenceTable_arg[column], SeqTbleName);

      int timeout = GenericInt_arg[column] >= TR_NO_INT ? 0x3000 : GenericInt_arg[column];
      int entries = Entries(pinInfo, BdEnumToBd(BoardType_arg[column]));
      int32 lolim    = (LoLimit_arg[column] == TR_NO_INT) ? 0 : LoLimit_arg[column];
      int32 hilim    = (HiLimit_arg[column] == TR_NO_INT) ? 0 : HiLimit_arg[column];
      int32 ExpCount = (CycleCount_arg[column] == TR_NO_INT) ? 0 : CycleCount_arg[column];
      DLog.SetFormat(HexFormat);
      DLog.SetParameters(ExpCount, ExpCount - lolim, ExpCount + hilim);

      //////////////////////////////////////////////////////////////////////////////////////////////
      // Test PatSlaveSyncBus 
      //////////////////////////////////////////////////////////////////////////////////////////////
      
      loadFile(load, PatFile, TmgFile,SeqTbleName, pinInfo, NoMarkerCal_arg[column], RefClock_arg[column], BoardType_arg[column]); 
      
      //////////////////////////////////////////////////////////////////
      // Initial the Digital System with clocks, edge delays and formats
      //////////////////////////////////////////////////////////////////
      initDigitalSystem(PinUT);
      tr_write_int(FCMASKA, ~0,0xffffffff,0);//Disable fails from all pecfx boards

      //////////////////////////////////////////////////////////////////
      // Begin sync line master / slave testing ////////////////////////
      //////////////////////////////////////////////////////////////////
      
      for (i = 0, MasterPecNum = 0;  i < entries; i++)
      { //1
         if (tr_sp->reset_flag != EVs_RUN_MODE) break;
         MasterPec = pinAvailable(pinInfo, i, BdEnumToBd(BoardType_arg[column]));               
         if ((MasterPec%PINS_PER_PE) == 0)
         { //2
            DLog.setTestIDIncrement(0);
            initSyncBusSystem();
            masterPecSlot = PinToTestHeadSlot(MasterPec);
            for (syncLineIndex = 0; syncLineIndex < 8; syncLineIndex++) 
            {//3 
               sprintf(msgBuff, "        Test pattern with Master Pec Slot[%d] sync line[%d] \n",masterPecSlot,syncLineIndex+1);
#if 0
               if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
                  DLog.Printf(msgBuff);
               else
                  if (syncLineIndex == 0) DLog.Printf(".");
#endif
               log.dlog_printf(msgBuff);
               
               disablePatternGlobalFlagOnSync();
               patternNotDonePec = 0x0;//reset variable for each slot loop.
               cycleCount = 0;
               connectMasterPecSyncToBackplane(MasterPec, syncLineIndex,TRUE);// connect the selected master pec sync clk and trigger to backplane
               setupSynLineDrivers(masterPecSlot,syncLineIndex); //need to have sba gslot function in this setup;
               enablePatternGlobalFlagOnSync(syncLineIndex );
//                tr_write_int(FCMASKA, ~0,0xffffffff,0);//Disable fails from all pecfx boards
               EVt_delay(0.05, "Delay added", __FILE__, __LINE__);    //   WaitmSec(50);
               success = safeBurst(ExecPatt, load, SeqTbleName, timeout);
               if (!success) DLog.SetPinFail(MasterPec);

               // now check each pecfx control patgen to see if it thinks it is still busy running the pattern
               for (ii = 0; (ii < entries) && success; ii++)
               { //4                                  
                   if (tr_sp->reset_flag != EVs_RUN_MODE) break;
                   SlavePec = pinAvailable(pinInfo, ii, BdEnumToBd(BoardType_arg[column]));               
                   if ((SlavePec % PINS_PER_PE) == 0)
                   { //5
                      slavePecSlot = PinToTestHeadSlot(SlavePec);
                      patternNotDonePec = (tr_read_int(TPA_0,_TSSMODE16,~SlavePec,0) & busybit); //does the ctrl patgen think the local pec is busy? 
                      sprintf(msgBuff, "        PecFx Slave Syncbus Test Pattern BUSY check Slot[%d], sync line[%d] \n",slavePecSlot, syncLineIndex+1);
                   
                      if (!DLog.Equal(SlavePec,patternNotDonePec,expected,msgBuff ))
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
                   }//5
                }//4
             
                forceIdle();
               
               
               for (iii = 0 ; iii < entries; iii++)
               { //7                                  
                  if (tr_sp->reset_flag != EVs_RUN_MODE)    break;
                  SlavePecCycle = pinAvailable(pinInfo, iii, BdEnumToBd(BoardType_arg[column]));  
                  if ((SlavePecCycle%PINS_PER_PE != 0) || ( SlavePec != masterPecSlot)) continue; // For FRE purposes
                  cycleCount = tr_read_int(TPA_0, _TSTCA16, ~SlavePecCycle, 0);
                  slavePecSlot = PinToTestHeadSlot(SlavePecCycle);
                  sprintf(msgBuff, "Master Pec Slot[%d] Slave Slot[%d] sync line[%d] Slave Channel[%d]: Cycle Count = %d, Expected %d\n",masterPecSlot,slavePecSlot,syncLineIndex+1,SlavePecCycle, cycleCount,CycleCount_arg[column]);
                  
                  if (!DLog.Between(SlavePecCycle,cycleCount,ExpCount,msgBuff ))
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
               }//7; SlavePecCycle loop
               
               disconnectMasterPecSyncToBackplane(MasterPec);// disconnect the selected master pec sync clk and trigger to backplane
               
            } //3; Syncline 0 - 7 loop
            MasterPecNum++;
            if((MasterPecNum !=0)&&(MasterPecNum%32 == 0))  DLog.Printf("\n");
         } //2; MasterPec %16 loop
         DLog.setTestIDIncrement(1);
    
      }//1; MasterPec loop
   
      /////////////////////////////////////////////////////////////////////////////////
      // Clean up and pattern unload
      /////////////////////////////////////////////////////////////////////////////////
      DLog.Printf("\n");
      forceIdle();
      disconnectRelays();
      initSyncBusSystem();
      
      /////////////////////////////////////////////////////////////////////////////////
      // DLOG Final Test results
      /////////////////////////////////////////////////////////////////////////////////
      TotalTests += NumberOfTests_arg[column];
      TotalFails += NumberOfFails_arg[column];
#if 0
      DLog.DisplayFailPins();
#endif
   }
#if 0
   DLog.DisplayTestSummary();

   EVt_global_result = TotalTests <= 0 ? NO_TEST : TotalFails <= 0 ? PASS : FAIL;
   
   EVt_TM_RETURN(EVt_global_result, EVt_result_colors);
#endif

   return ((tm_rslt)FALSE);
} // PatSyncBus::Execute */

//////////////////////////////////////
// Local functions                  //
//----------------------------------//

void setupSynLineDrivers(int masterPecSlot, int syncLineIndex)
{
   StiSba *sba;
   int ssbaSlot = 0;
   int sync = syncLineIndex;
   ssbaSlot = masterPecSlot;

   if (!EVt_CONNECTED_TO_TESTER)
      return;

   sba = (StiSba *)GetIDriverPointer(TH_SLOT_SBA);

   //determine what Ssba is associated with the currently selected master pec slot
   ssbaSlot = SbaSlotForCageSlot(masterPecSlot);
   
   //make sure all lines previously enabled are first disabled.
   sba->DisableSysSyncBusLine (ssbaSlot, SYNCBUS_LINE_1);
   sba->DisableSysSyncBusLine (ssbaSlot, SYNCBUS_LINE_2);
   sba->DisableSysSyncBusLine (ssbaSlot, SYNCBUS_LINE_3);
   sba->DisableSysSyncBusLine (ssbaSlot, SYNCBUS_LINE_4);
   sba->DisableSysSyncBusLine (ssbaSlot, SYNCBUS_LINE_5);
   sba->DisableSysSyncBusLine (ssbaSlot, SYNCBUS_LINE_6);
   sba->DisableSysSyncBusLine (ssbaSlot, SYNCBUS_LINE_7);
   sba->DisableSysSyncBusLine (ssbaSlot, SYNCBUS_LINE_8);

   switch (syncLineIndex)
   {
      case 0: //tell the sba to get backplane sync line and connect to system sync line
      sba->DriveSysSyncBusLine (ssbaSlot, SYNCBUS_LINE_1, SYNCBUS_LINE_1);
      break;
      case 1: //tell the sba to get backplane sync line and connect to system sync line
      sba->DriveSysSyncBusLine (ssbaSlot, SYNCBUS_LINE_2, SYNCBUS_LINE_2);
      break;
      case 2: //tell the sba to get backplane sync line and connect to system sync line
      sba->DriveSysSyncBusLine (ssbaSlot, SYNCBUS_LINE_3, SYNCBUS_LINE_3);
      break;
      case 3: //tell the sba to get backplane sync line and connect to system sync line
      sba->DriveSysSyncBusLine (ssbaSlot, SYNCBUS_LINE_4, SYNCBUS_LINE_4);
      break;
      case 4: //tell the sba to get backplane sync line and connect to system sync line
      sba->DriveSysSyncBusLine (ssbaSlot, SYNCBUS_LINE_5, SYNCBUS_LINE_5);
      break;
      case 5: //tell the sba to get backplane sync line and connect to system sync line
      sba->DriveSysSyncBusLine (ssbaSlot, SYNCBUS_LINE_6, SYNCBUS_LINE_6);
      break;
      case 6: //tell the sba to get backplane sync line and connect to system sync line
      sba->DriveSysSyncBusLine (ssbaSlot, SYNCBUS_LINE_7, SYNCBUS_LINE_7);
      break;
      case 7: //tell the sba to get backplane sync line and connect to system sync line
      sba->DriveSysSyncBusLine (ssbaSlot, SYNCBUS_LINE_8, SYNCBUS_LINE_8);
      break;
   }
}  //setupSynLineDrivers


////////////////////////////////////////////////////////////////////////////////
// Setup 
/////////////////////////////////////////////////////////////////////////////////

void connectMasterPecSyncToBackplane(int MasterPecPin, int syncLine, boolean clearPrevious)
{
   int index = 0;
   
   if(clearPrevious)
   {
      disconnectAllSyncBustoClock(MasterPecPin);
   }
   
   connectSyncBustoClock (MasterPecPin, syncLine); //connect A0 clock for allpins to sync line 1 (0=sync1, 1=sync2...)
}


void disconnectMasterPecSyncToBackplane(int MasterPecPin)
{
   disconnectAllSyncBustoClock(MasterPecPin);
}
#define CTC_TRIGGER_OFF     0x22
#define CTC_TRIGGER_ON      0x20

#define CTC_CLOCK_OFF       0x28
#define CTC_CLOCK_ON        0x20

void connectSyncBustoClock(int MasterPecPin, int syncLine)
{
   StiSba *sba;
   int enable = 1;
   // Get PEC slot
   int pecSlot = PinToTestHeadSlot(MasterPecPin);
   sba = (StiSba *)GetIDriverPointer(TH_SLOT_SBA);

   //disconnect previous master set Sba into the slave mode)
   sba->ReceiveBPSyncBusLine(pecSlot, (SYNCBUS_LINE)syncLine);

   // Disable syncbus transceivers for all lines first
   StiIDriver::WriteRegister(pecSlot, 0x00C, 0x0);
   EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);
   
   // Enable syncbus LVDS transceivers for line to be used in test
   // Drive and receive enable for LINE 'k+1' of syncbus trigger and clock 
   StiIDriver::WriteRegister(pecSlot, 0x00C, enable << syncLine );
   EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);
   
   // DRIVE syncbus TRIGGER HIGH
   tr_write_int(FAFMTMDCTC, ~MasterPecPin, CTC_CLOCK_ON | CTC_TRIGGER_ON,0);
   EVt_delay(0.1, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);
   //setup timeset for clock
   tr_write_int(TSPTRCTC,~0,0x80,0);
   tr_write_int(TGD12EVCTC,~MasterPecPin,0x0a300a2,0);
   tr_write_int(TGD34EVCTC,~MasterPecPin,0x0a000a4,0);
   tr_write_int(TGD1CTC,~MasterPecPin,0x000,0);
   tr_write_int(TGD2CTC,~MasterPecPin,0x200,0);
   tr_write_int(TGD3CTC,~MasterPecPin,0x0,0);
   tr_write_int(TGD4CTC,~MasterPecPin,0x0,0);
   tr_write_int(TSPTRCTC,~0,0x81,0);
   tr_write_int(TGD12EVCTC,~MasterPecPin,0x0a300a2,0);
   tr_write_int(TGD34EVCTC,~MasterPecPin,0x0a000a5,0);
   tr_write_int(TGD1CTC,~MasterPecPin,0x000,0);
   tr_write_int(TGD2CTC,~MasterPecPin,0x200,0);
   tr_write_int(TGD3CTC,~MasterPecPin,0x0,0);
   tr_write_int(TGD4CTC,~MasterPecPin,0x00,0);
   
   EVt_delay(1, "Delay added", __FILE__, __LINE__);
}

void disconnectAllSyncBustoClock(int MasterPecPin)
{
   int disable = 0;
   // Get PEC slot
   int pecSlot = PinToTestHeadSlot(MasterPecPin);
   // Disable syncbus transceivers for all lines first
   StiIDriver::WriteRegister(pecSlot, 0x00C, 0);
   EVt_delay(0.01, "Delay added", __FILE__, __LINE__);//    WaitmSec(1000);
  
}

#define FAC_SB_ENABLE_RW	0x20000
#define FAC_SB_ENABLE		0xFF
#define FAC_SB_FLAG_RW 		0x80
#define FAC_SB_FLAG_ENABLE 	0x40

void enablePatternGlobalFlagOnSync(int sync_line)
{
   //enable SyncFlag for all segments
   tr_write_int(FCSNKBEN, ~0, FAC_SB_ENABLE_RW | FAC_SB_ENABLE,0);
   
   //go through all segments, enable them and select the line
   int32 mask =  FAC_SB_FLAG_RW | FAC_SB_FLAG_ENABLE | sync_line;
   int32 value = 0;
   for (int i = 0; i<4; i++) {
      value = value | (mask << (i*8));
   }
   tr_write_int(FCSNKFLGS0, ~0, value,0);
   tr_write_int(FCSNKFLGS1, ~0, value,0);
}

void disablePatternGlobalFlagOnSync()
{
   //disable SyncFlag
   tr_write_int(FCSNKBEN, ~0, FAC_SB_ENABLE_RW,0);
   
   //go through all segments and clear all values
   int32 mask =  FAC_SB_FLAG_RW;
   int32 value = 0;
   for (int i=0; i<4; i++) {
      value = value | (mask << (i*8));
   }
   tr_write_int(FCSNKFLGS0, ~0, value,0);
   tr_write_int(FCSNKFLGS1, ~0, value,0);
  
}
int loadFile(DiagLoaders& load, const char* PatFile, const char* TmgFile, const char* Sequence, DiagPinInfo& pinInfo, boolean noMker, dcv_Clksel refclk, dcv_Boardtype Bdtype) { 
   int32 Err;
   boolean  loaded = FALSE; 
   int32 sequenceloadaddress = 0;
   //int32 stpcnt = 0;
   int ssCodeselect = 0;
   int i = 0;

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

void maskAllPins(DiagPinInfo& pinInfo)
{
   write_int(FAPFM, getValidPins(pinInfo, 0), 0xFFFFFFFF,0);
}
void HVrelaysetup(DiagPinInfo& pinInfo)
{
      write_int(PERLY, getValidPins(pinInfo, 2), 0x3300, 0);
}

int safeBurst (DiagNormalRun& ExecPatt, DiagLoaders& load,char * labelName, int timeout)
{
  
   load.setSequence(labelName);
   return (ExecPatt.start(timeout));
} // burstHere

//------------------------------------------------------------------------------
void PatSyncBus::MakeReady( EVt_MethodStages  )
{
} // PatSyncBus::MakeReady */

//------------------------------------------------------------------------------
void PatSyncBus::StartUp( void )
{
} // PatSyncBus::StartUp */

//------------------------------------------------------------------------------
boolean PatSyncBus::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // PatSyncBus::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue PatSyncBus::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // PatSyncBus::RTParamCheck */

//------------------------------------------------------------------------------
void PatSyncBus::Reset( void )
{
} // PatSyncBus::Reset */

//------------------------------------------------------------------------------
void PatSyncBus::Release( void )
{
} // PatSyncBus::Release */

//------------------------------------------------------------------------------
void PatSyncBus::Help( void )
{
} // PatSyncBus::Help */

//------------------------------------------------------------------------------
void PatSyncBus::ProgramLoad( void )
{
} // PatSyncBus::ProgramLoad */

//------------------------------------------------------------------------------
void PatSyncBus::ProgramUnLoad( void )
{
} // PatSyncBus::ProgramUnLoad */

//------------------------------------------------------------------------------
void PatSyncBus::ProcessStart( void )
{
} // PatSyncBus::ProcessStart */

//------------------------------------------------------------------------------
void PatSyncBus::ProcessEnd( void )
{
} // PatSyncBus::ProcessEnd */

//------------------------------------------------------------------------------
void PatSyncBus::ResetRecover( void )
{
} // PatSyncBus::ResetRecover */

//------------------------------------------------------------------------------
const char* PatSyncBus::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // PatSyncBus::CompileDate */

