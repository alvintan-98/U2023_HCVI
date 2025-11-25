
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
// Module:  TmpSyncbus.cxx
//
// Purpose: TestMethod file for PECFX checker
//
// History:
//          060309  htc  Rev. 1.0  Created 
//          060310  htc  Rev. 1.1  Changed datalogger to global object.
//
////////////////////////////////////////////////////////////////////////////////////

#include "TmpSyncbus.hxx"
#include "TmpSyncbus.mid"
#include "diagLoaders.hxx"
#include "diagRunPattern.hxx"
#include "diagFindFile.hxx"
#include "PinToSlot.h"  //for PinToTestHeadSlot
#include <checker_dlog.hxx>
#include <dcv_Funcs.hxx>
#include "dev/DcvApiDiagSupport.h"
#include "xs/XS_Utilities.h"  // For XS_VerifyPinGroup


using namespace LTXC;
using namespace DCV;
using namespace DCVAPI;

#define Upper16PinsSlot 32
// Local Utilities
//---------------------------------------------//
struct SyncStruct
{
      BaseSymbol*      PreMicroFlow;
      BaseSymbol*      PostMicroFlow;
      boolean          NoCal;
      dcv_Clksel       RefClk;
      dcv_Boardtype    BdType;
      int              Int;
      int              Int_1;
      int              Count;
      int              Hi;
      int              Lo;
      int              NumTests;
      int              NumFails;           
};

enum testOptions
{
   L33MhzInsTrg,
   ChClkInsTrg,
   L33MhzChTrg,
   PinEvenOddStart,
   ChClkPol,
   ChTrgPol,
   ClkTrgPulse,
   ClkTrgEdge,
   ClkTrgLatch
};
static void enablePatternGlobalFlagOnSync(int sync_line);
static void disablePatternGlobalFlagOnSync();
static int  loadFile(const char* PatFile, const char* TmgFile, const char* Sequence, DiagPinInfo& pinInfo, boolean noMker, dcv_Clksel refclk, int bd = 0 );
static void runSyncBus( SyncStruct& sb, DiagCriteriaInt& Criteria, DiagPinInfo& pinInfo, testOptions option); 
static void HVrelaysetup(DiagPinInfo& pinInfo);
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
void TmpSyncbus::setupTask(evc_Pgid testPins)
{
	    const int max_column = 1;

	    //set up test input parameters

	    std::string taskName = "Tmp_SyncbusSlave_Test";
		XS_VerifyPinGroup (testPins);
		PinUT = testPins;
		bool tmpBool = false;
		if(DiagSupportAPI::GetCharParameter("Sys33MhzWithInsTrg", tmpBool)) Sys33MhzWithInsTrg= tmpBool;
			else	Sys33MhzWithInsTrg= false;
		tmpBool = false;
		if(DiagSupportAPI::GetCharParameter("ChClkWithInsTrg", tmpBool)) ChClkWithInsTrg= tmpBool;
			else	ChClkWithInsTrg= false;
		tmpBool = false;
		if(DiagSupportAPI::GetCharParameter("Sys33MhzWithChTrg", tmpBool)) Sys33MhzWithChTrg= tmpBool;
			else	Sys33MhzWithChTrg= false;
		tmpBool = false;
		if(DiagSupportAPI::GetCharParameter("PinEvenAndOddStart", tmpBool)) PinEvenAndOddStart= tmpBool;
			else	PinEvenAndOddStart= false;
		tmpBool = false;
		if(DiagSupportAPI::GetCharParameter("ChClkPolarity", tmpBool)) ChClkPolarity= tmpBool;
			else	ChClkPolarity= false;
		tmpBool = false;
		if(DiagSupportAPI::GetCharParameter("ChTrgPolarity", tmpBool)) ChTrgPolarity= tmpBool;
			else	ChTrgPolarity= false;
		tmpBool = false;
		if(DiagSupportAPI::GetCharParameter("SysClkTrgPulse", tmpBool)) SysClkTrgPulse= tmpBool;
			else	SysClkTrgPulse= false;
		tmpBool = false;
		if(DiagSupportAPI::GetCharParameter("SysClkTrgEdge", tmpBool)) SysClkTrgEdge= tmpBool;
			else	SysClkTrgEdge= false;
		tmpBool = false;
		if(DiagSupportAPI::GetCharParameter("SysClkTrgLatch", tmpBool)) SysClkTrgLatch= tmpBool;
			else	SysClkTrgLatch= false;
		 const char *taskParName;
		DiagSupportAPI::GetTaskParameter("PatternFile", taskParName,NULL);
		PatternFile.copy(taskParName,strlen(taskParName),0);
		DiagSupportAPI::GetTaskParameter("TimingFile", taskParName,NULL);
		TimingFile.copy(taskParName,strlen(taskParName),0);
		DiagSupportAPI::GetTaskParameter("SequenceTableName", taskParName,NULL);
		SequenceTableName.copy(taskParName,strlen(taskParName),0);
		DiagSupportAPI::GetTaskParameter("SequenceTableName_1", taskParName,NULL);
		SequenceTableName_1.copy(taskParName,strlen(taskParName),0);
		DiagSupportAPI::GetTaskParameter("SequenceTableName_2", taskParName,NULL);
		SequenceTableName_2.copy(taskParName,strlen(taskParName),0);
		DiagSupportAPI::GetTaskParameter("SequenceTableName_3", taskParName,NULL);
		SequenceTableName_3.copy(taskParName,strlen(taskParName),0);
		DiagSupportAPI::GetTaskParameter("SequenceTableName_4", taskParName,NULL);
		SequenceTableName_4.copy(taskParName,strlen(taskParName),0);
		DiagSupportAPI::GetTaskParameter("SequenceTableName_5", taskParName,NULL);
		SequenceTableName_5.copy(taskParName,strlen(taskParName),0);
		DiagSupportAPI::GetTaskParameter("SequenceTableName_6", taskParName,NULL);
		SequenceTableName_6.copy(taskParName,strlen(taskParName),0);
		DiagSupportAPI::GetTaskParameter("SequenceTableName_7", taskParName,NULL);
		SequenceTableName_7.copy(taskParName,strlen(taskParName),0);
		DiagSupportAPI::GetTaskParameter("SequenceTableName_8", taskParName,NULL);
		SequenceTableName_8.copy(taskParName,strlen(taskParName),0);

		DiagSupportAPI::GetTaskParameter("CycleCount", CycleCount,0);
		DiagSupportAPI::GetTaskParameter("HiLimit", HiLimit,0);
		DiagSupportAPI::GetTaskParameter("LoLimit", LoLimit,0);
		int tBoardType = 0;
		DiagSupportAPI::GetTaskParameter("BoardType", tBoardType,0);
		BoardType = (dcv_Boardtype)tBoardType;

	    AnalysisSwitch = SWITCH_ON;
	    CharacterizationSwitch = SWITCH_ON;
	    NumberOfTests = 0;
	    NumberOfFails = 0;
	    TotalTests = 0;
	    TotalFails = 0;
	    PreExecMicroFlow =0;
	    PostExecMicroFlow =0;
	    NoMarkerCal = FALSE;
	    RefClockSel = Clk0;
	    GenericInt = 0;
	    GenericInt_1 =0;
}

tm_rslt TmpSyncbus::Execute( void )
{
	//EVt_global_result = NO_TEST;
   TotalTests = 0;
   TotalFails = 0;
   NumberOfTests = 0;
   NumberOfFails = 0;
   SyncStruct init;
   init.PreMicroFlow  = PreExecMicroFlow;    
   init.PostMicroFlow = PostExecMicroFlow;   
   init.NoCal         = NoMarkerCal;           
   init.RefClk        = RefClockSel;          
   init.BdType        = BoardType;             
   init.Int           = GenericInt >= TR_NO_INT ? 0 : GenericInt;             
   init.Int_1         = GenericInt_1 >= TR_NO_INT ? 0 : GenericInt_1;           
   init.Count         = CycleCount >= TR_NO_INT ? 0 : CycleCount;           
   init.Hi            = (HiLimit >= TR_NO_INT) ? 0 : HiLimit;              
   init.Lo            = (LoLimit >= TR_NO_INT) ? 0 : LoLimit;              
   init.NumTests      = 0;        
   init.NumFails      = 0;        
   int32         lolim       = (LoLimit == TR_NO_INT) ? 0 : LoLimit;
   int32         hilim       = (HiLimit == TR_NO_INT) ? 0 : HiLimit;
   int32         ExpCount    = (CycleCount == TR_NO_INT) ? 0 : CycleCount;
   char    title[256];
   char	   msgBuf[1024] = "";
//        FILE* the_file;
//        the_file= fopen("/u/pyakovle/Dump/ParametersDump.txt","w");
//        DebugDump( the_file,0 );
//        fclose(the_file	);
   dclLevelInit(PinUT);
   DiagPinInfo   pinInfo(0,PinUT);
   sprintf(title,"digital_ck:%s","Tmp_SyncbusSlave_Test");//(char*)(EV_NS(evc_RunTime::GetTestObjectName()))
   DiagCriteriaInt Criteria;
   Criteria.set(HexFormat);
   Criteria.setBounds(ExpCount - lolim, ExpCount + hilim);
   DLog.SetTestTitle(title);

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
   NewString     SeqTbleName8;
   removeQuotes(PatternFile, PatFile);
   removeQuotes(TimingFile, TmgFile);
   removeQuotes(SequenceTableName, SeqTbleName);
   removeQuotes(SequenceTableName_1, SeqTbleName1);
   removeQuotes(SequenceTableName_2, SeqTbleName2);
   removeQuotes(SequenceTableName_3, SeqTbleName3);
   removeQuotes(SequenceTableName_4, SeqTbleName4);
   removeQuotes(SequenceTableName_5, SeqTbleName5);
   removeQuotes(SequenceTableName_6, SeqTbleName6);
   removeQuotes(SequenceTableName_7, SeqTbleName7);
   removeQuotes(SequenceTableName_8, SeqTbleName8);

   //////////////////////////////////////////////////////////////////////////////////////////////
   // Check for test enable 
   /////////////////////////////////////////////////////////////////////////////////////////////

//   if (tr_sp->reset_flag != EVs_RUN_MODE)
//      EVt_TM_RETURN(EVt_global_result, EVt_result_colors);
   
//    initDigitalSystem(PinUT);
   HVrelaysetup(pinInfo);
   strcat(msgBuf, " - Halt On Test - After setup HV!");
   BreakInTest::create()->now(msgBuf);

   //////////////////////////////////////////////////////////////////
   // Begin sync line master / slave         ////////////////////////
   //////////////////////////////////////////////////////////////////

   if (Sys33MhzWithInsTrg)
   {
      Criteria.displaySubTitle("PecFx SyncBus Sys33MhzWithInsTrg Test");
      Criteria.setTestIDIncrement(0);
      loadFile(PatFile, TmgFile, SeqTbleName, pinInfo, init.NoCal, init.RefClk, BdEnumToBd(init.BdType));
      runSyncBus( init, Criteria, pinInfo, L33MhzInsTrg);
      NumberOfTests += init.NumTests;
      NumberOfFails += init.NumFails;
   }
 
   if (ChClkWithInsTrg)
   {
      Criteria.displaySubTitle("PecFx SyncBus ChClkWithInsTrg Test");
      Criteria.setTestIDIncrement(0);
      loadFile(PatFile, TmgFile, SeqTbleName1, pinInfo, init.NoCal, init.RefClk, BdEnumToBd(init.BdType));
      runSyncBus( init, Criteria, pinInfo, ChClkInsTrg);
      NumberOfTests += init.NumTests;
      NumberOfFails += init.NumFails;
   }
 
   if (Sys33MhzWithChTrg)
   {
      Criteria.displaySubTitle("PecFx SyncBus Sys33MhzWithChTrg Test");
      Criteria.setTestIDIncrement(0);
      loadFile(PatFile, TmgFile, SeqTbleName2, pinInfo, init.NoCal, init.RefClk, BdEnumToBd(init.BdType));
      runSyncBus( init, Criteria, pinInfo, L33MhzChTrg);
      NumberOfTests += init.NumTests;
      NumberOfFails += init.NumFails;
   }
 
   if (PinEvenAndOddStart)
   {
      Criteria.displaySubTitle("PecFx SyncBus PinEvenAndOddStart Test");
      Criteria.setTestIDIncrement(0);
      loadFile(PatFile, TmgFile, SeqTbleName3, pinInfo, init.NoCal, init.RefClk, BdEnumToBd(init.BdType));
      runSyncBus( init, Criteria, pinInfo, PinEvenOddStart);
      NumberOfTests += init.NumTests;
      NumberOfFails += init.NumFails;
   }
 
   if (ChClkPolarity)
   {
      Criteria.displaySubTitle("PecFx SyncBus ChClkPolarity Test");
      Criteria.setTestIDIncrement(0);
      loadFile(PatFile, TmgFile, SeqTbleName4, pinInfo, init.NoCal, init.RefClk, BdEnumToBd(init.BdType));
      runSyncBus( init, Criteria, pinInfo, ChClkPol);
      NumberOfTests += init.NumTests;
      NumberOfFails += init.NumFails;
   }
 
   if (ChTrgPolarity)
   {
      Criteria.displaySubTitle("PecFx SyncBus ChTrgPolarity Test");
      Criteria.setTestIDIncrement(0);
      loadFile(PatFile, TmgFile, SeqTbleName5, pinInfo, init.NoCal, init.RefClk, BdEnumToBd(init.BdType));
      runSyncBus( init, Criteria, pinInfo, ChTrgPol);
      NumberOfTests += init.NumTests;
      NumberOfFails += init.NumFails;
   }
 
   if (SysClkTrgPulse)
   {
      Criteria.displaySubTitle("PecFx SyncBus SysClkTrgPulse Test");
      Criteria.setTestIDIncrement(0);
      loadFile(PatFile, TmgFile, SeqTbleName6, pinInfo, init.NoCal, init.RefClk, BdEnumToBd(init.BdType));
      runSyncBus( init, Criteria, pinInfo, ClkTrgPulse);
      NumberOfTests += init.NumTests;
      NumberOfFails += init.NumFails;
   }
 
   if (SysClkTrgEdge)
   {
      Criteria.displaySubTitle("PecFx SyncBus SysClkTrgEdge Test");
      Criteria.setTestIDIncrement(0);
      loadFile(PatFile, TmgFile, SeqTbleName7, pinInfo, init.NoCal, init.RefClk, BdEnumToBd(init.BdType));
      runSyncBus( init, Criteria, pinInfo, ClkTrgEdge);
      NumberOfTests += init.NumTests;
      NumberOfFails += init.NumFails;
   }
 
   if (SysClkTrgLatch)
   {
      Criteria.displaySubTitle("PecFx SyncBus SysClkTrgLatch Test");
      Criteria.setTestIDIncrement(0);
      loadFile(PatFile, TmgFile, SeqTbleName8, pinInfo, init.NoCal, init.RefClk, BdEnumToBd(init.BdType));
      runSyncBus( init, Criteria, pinInfo, ClkTrgLatch);
      NumberOfTests += init.NumTests;
      NumberOfFails += init.NumFails;
   }
 
  
   /////////////////////////////////////////////////////////////////////////////////
   // Clean up and pattern unload
   /////////////////////////////////////////////////////////////////////////////////
   forceIdle();
   disconnectRelays();
   initSyncBusSystem();
   TmpResettriggerandClk();
   
   /////////////////////////////////////////////////////////////////////////////////
   // DLOG Final Test results
   /////////////////////////////////////////////////////////////////////////////////
   TotalTests += NumberOfTests;
   TotalFails += NumberOfFails;
  // Criteria.displayFailPinList();
  // Criteria.displayTestSummary();
   
   //EVt_global_result = TotalTests <= 0 ? NO_TEST : TotalFails <= 0 ? PASS : FAIL;
   tm_rslt testResult = TotalTests <= 0 ? NO_TEST : TotalFails <= 0 ? PASS : FAIL;
  // EVt_TM_RETURN(EVt_global_result, EVt_result_colors);
   return(testResult);
} // TmpSyncbus::Execute */

//////////////////////////////////////
// Local functions                  //
//----------------------------------//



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
//*********************************************************************************/
//*********************************Local Function**********************************/
//*********************************************************************************/

int loadFile(const char* PatFile, const char* TmgFile, const char* Sequence, DiagPinInfo& pinInfo, boolean noMker, dcv_Clksel refclk, int bd ) 
{
   DiagLoaders load;
   int32 Err;
   boolean  loaded = FALSE; 
   int32 sequenceloadaddress = 0;
   int32 stpcnt = 0, stopCount = 0;
   int i = 0;

  // **************************************************************************************
  // *  Load the Pattern, Timing and sequence table Objects
  // **************************************************************************************

   loaded = load.both(PatFile, &pinInfo, TmgFile, noMker, refclk, bd);
  
  if (loaded && *Sequence)
  {
     loaded = load.setSequence(Sequence);
       sequenceloadaddress = tr_read_int(TPA_0, SQST, ~0, &Err);
       
       tr_write_int(DPASTR,  ~0, sequenceloadaddress, 0);
  }    
  return loaded ;
}


static void runSyncBus( SyncStruct& sb, DiagCriteriaInt& Criteria, DiagPinInfo& pinInfo, testOptions option)
{
   char	         msgBuff[1024];
   int	         channel     = 0, realCount(0);
   int           i(0), k(0),j(0);
   int	         pec_slot    = 0;
   int	         MasterPecNum(0), MasterPecPin(0), SlavePecPin(0), slavePecSlot(0), masterPecSlot(0), syncLineIndex(0);
   int	         Head        = 0;
   int32         expected    = 0;
   int           pstmux_sp   = 0x9080;
   int           pstmux_st   = 0x8090;
   int           pinIncment  = PINS_PER_PE;
   int           pstmux_mask = 0xf;
   int           pstmux_cmp  = 1;
   int32         /*patternNotDonePec = 0,*/ patternNotDoneFac = 0, patternDoneFac = 0 ;
   int32         curTestID(Criteria.getTestID());
   Criteria.set(HexFormat);
   Criteria.setBounds(sb.Count - sb.Lo, sb.Count + sb.Hi);
   DiagNormalRun ExecPatt(sb.PreMicroFlow, sb.PostMicroFlow);
   int entries = Entries(pinInfo, BdEnumToBd(sb.BdType));
  for (i = 0, MasterPecNum = 0;  i < entries; i++)
   { //1
      if (tr_sp->reset_flag != EVs_RUN_MODE) break;
      
      MasterPecPin = pinAvailable(pinInfo, i, BdEnumToBd(sb.BdType));

      MasterPecNum = MasterPecPin/PINS_PER_PE;

      if (!TmpSlotAvailable (MasterPecNum%Upper16PinsSlot)) continue;
      
      if ((MasterPecPin % pinIncment ) == 0)
      { //2
         sprintf(msgBuff,"Syncbus initialized.\n");
         initSyncBusSystem();

         BreakInTest::create()->now(msgBuff);

         tr_write_int(CBALL, ~0, 3,0);
         tr_write_int(FAFMTMD, ~0, 0x20,0);
         tr_write_int(CBALL, ~0, 2,0);
         
         masterPecSlot = PinToTestHeadSlot(MasterPecPin);
         for (syncLineIndex = 0; syncLineIndex < 8; syncLineIndex++) 
         {//3 
            sprintf(msgBuff, "        Test pattern with Master Pec Slot[%d] sync line[%d] \n",masterPecSlot,syncLineIndex+1);
            Criteria.dlog_printf(msgBuff);

            disablePatternGlobalFlagOnSync();
            //patternNotDonePec = 0x0;//reset variable for each slot loop.

            switch (option)
            {
               case L33MhzInsTrg:
               {
                  tr_write_int (PSTMUX, ~MasterPecPin, (((((MasterPecPin%PINS_PER_PE)% 4) << 2) & pstmux_mask)  | pstmux_cmp) | pstmux_st | ((((((((MasterPecPin%PINS_PER_PE) + 1)% 4) << 2) & pstmux_mask)  | pstmux_cmp) << 8) | pstmux_sp), 0); // CPMH0
                  tr_write_int (TMUSEL, ~MasterPecPin, 0x924, 0);                                // initialize
                  tr_write_int (TMUSEL2, ~MasterPecPin, 0x80808080, 0);                 // initialize
                  tr_write_int (TMUSEL, ~MasterPecPin, 0xa00 | ((0x4 | ((MasterPecPin%PINS_PER_PE)/4))<<6) | 0x20 | (0x4 | ((MasterPecPin%PINS_PER_PE)/4)), 0);  // TMU stop select
                  int pin_sel = (MasterPecPin < 512) ? ((MasterPecPin%PINS_PER_PE)/4) : (((MasterPecPin%PINS_PER_PE)/4) | 0x4);
                  tr_write_int (TMUSEL2, ~MasterPecPin, (0x81808080 | pin_sel), 0);    // TMU stop select
                  EVt_delay(5e-3, "Delay added", __FILE__, __LINE__);    //   WaitmSec(50);
                  TmpsetuptriggerandClk(MasterPecNum%Upper16PinsSlot, true, true, syncLineIndex, 0, false, false, 1, 0);
                  SetupSynlineDriver(masterPecSlot, syncLineIndex);
                  enablePatternGlobalFlagOnSync(syncLineIndex );
                  tr_write_int(FCMASKA, ~0,0xffffffff,0);//Disable fails from all pecfx boards
                  EVt_delay(5e-3, "Delay added", __FILE__, __LINE__);    //   WaitmSec(50);
               }
               break;
               case ChClkInsTrg:
               {
                  tr_write_int (PSTMUX, ~MasterPecPin, (((((MasterPecPin%PINS_PER_PE)% 4) << 2) & pstmux_mask)  | pstmux_cmp) | pstmux_st | ((((((((MasterPecPin%PINS_PER_PE) + 1)% 4) << 2) & pstmux_mask)  | pstmux_cmp) << 8) | pstmux_sp), 0); // CPMH0
                  tr_write_int (TMUSEL, ~MasterPecPin, 0x924, 0);                                // initialize
                  tr_write_int (TMUSEL2, ~MasterPecPin, 0x80808080, 0);                 // initialize
                  tr_write_int (TMUSEL, ~MasterPecPin, 0xa00 | ((0x4 | ((MasterPecPin%PINS_PER_PE)/4))<<6) | 0x20 | (0x4 | ((MasterPecPin%PINS_PER_PE)/4)), 0);  // TMU stop select
                  int pin_sel = (MasterPecPin < 512) ? ((MasterPecPin%PINS_PER_PE)/4) : (((MasterPecPin%PINS_PER_PE)/4) | 0x4);
                  tr_write_int (TMUSEL2, ~MasterPecPin, (0x81808080 | pin_sel), 0);    // TMU stop select
                  EVt_delay(5e-3, "Delay added", __FILE__, __LINE__);    //   WaitmSec(50);
                  TmpsetuptriggerandClk(MasterPecNum%Upper16PinsSlot, true, true, syncLineIndex, 0, false, false, 0, 0);
                  SetupSynlineDriver(masterPecSlot, syncLineIndex);
                  enablePatternGlobalFlagOnSync(syncLineIndex );
                  tr_write_int(FCMASKA, ~0,0xffffffff,0);//Disable fails from all pecfx boards
                  EVt_delay(5e-3, "Delay added", __FILE__, __LINE__);    //   WaitmSec(50);
               }
               break;
               case L33MhzChTrg:
               {
                  tr_write_int (PSTMUX, ~MasterPecPin, (((((MasterPecPin%PINS_PER_PE)% 4) << 2) & pstmux_mask)  | pstmux_cmp) | pstmux_st | ((((((((MasterPecPin%PINS_PER_PE) + 1)% 4) << 2) & pstmux_mask)  | pstmux_cmp) << 8) | pstmux_sp), 0); // CPMH0
                  tr_write_int (TMUSEL, ~MasterPecPin, 0x924, 0);                                // initialize
                  tr_write_int (TMUSEL2, ~MasterPecPin, 0x80808080, 0);                 // initialize
                  tr_write_int (TMUSEL, ~MasterPecPin, 0xa00 | ((0x4 | ((MasterPecPin%PINS_PER_PE)/4))<<6) | 0x20 | (0x4 | ((MasterPecPin%PINS_PER_PE)/4)), 0);  // TMU stop select
                  EVt_delay(5e-3, "Delay added", __FILE__, __LINE__);    //   WaitmSec(50);
                  int pin_sel = (MasterPecPin < 512) ? ((MasterPecPin%PINS_PER_PE)/4) : (((MasterPecPin%PINS_PER_PE)/4) | 0x4);
                  tr_write_int (TMUSEL2, ~MasterPecPin, (0x81808080 | pin_sel), 0);    // TMU stop select
                  TmpsetuptriggerandClk(MasterPecNum%Upper16PinsSlot, true, true, syncLineIndex, 0, false, false, 1, 0);
                                    SetupSynlineDriver(masterPecSlot, syncLineIndex);
                  enablePatternGlobalFlagOnSync(syncLineIndex );
                  tr_write_int(FCMASKA, ~0,0xffffffff,0);//Disable fails from all pecfx boards
                  EVt_delay(5e-3, "Delay added", __FILE__, __LINE__);    //   WaitmSec(50);
               }
               break;
               case PinEvenOddStart:
               {
                  tr_write_int (PSTMUX, ~MasterPecPin, (((((MasterPecPin%PINS_PER_PE)% 4) << 2) & pstmux_mask)  | pstmux_cmp) | pstmux_st | ((((((((MasterPecPin%PINS_PER_PE) + 1)% 4) << 2) & pstmux_mask)  | pstmux_cmp) << 8) | pstmux_sp), 0); // CPMH0
                  tr_write_int (TMUSEL, ~MasterPecPin, 0x924, 0);                                // initialize
                  tr_write_int (TMUSEL2, ~MasterPecPin, 0x80808080, 0);                 // initialize
                  tr_write_int (TMUSEL, ~MasterPecPin, 0xa00 | ((0x4 | ((MasterPecPin%PINS_PER_PE)/4))<<6) | 0x20 | (0x4 | ((MasterPecPin%PINS_PER_PE)/4)), 0);  // TMU stop select
                  int pin_sel = (MasterPecPin < 512) ? ((MasterPecPin%PINS_PER_PE)/4) : (((MasterPecPin%PINS_PER_PE)/4) | 0x4);
                  tr_write_int (TMUSEL2, ~MasterPecPin, (0x81808080 | pin_sel | (pin_sel << 16)), 0);    // TMU stop select
                  EVt_delay(5e-3, "Delay added", __FILE__, __LINE__);    //   WaitmSec(50);
                  TmpsetuptriggerandClk(MasterPecNum%Upper16PinsSlot, true, true, syncLineIndex, 0, false, false, 0, 0);
                  SetupSynlineDriver(masterPecSlot, syncLineIndex);
                  enablePatternGlobalFlagOnSync(syncLineIndex );
                  tr_write_int(FCMASKA, ~0,0xffffffff,0);//Disable fails from all pecfx boards
                  EVt_delay(5e-3, "Delay added", __FILE__, __LINE__);    //   WaitmSec(50);
               }
               break;
               case ChClkPol:
               {
                  tr_write_int (PSTMUX, ~MasterPecPin, (((((MasterPecPin%PINS_PER_PE)% 4) << 2) & pstmux_mask)  | pstmux_cmp) | pstmux_st | ((((((((MasterPecPin%PINS_PER_PE) + 1)% 4) << 2) & pstmux_mask)  | pstmux_cmp) << 8) | pstmux_sp), 0); // CPMH0
                  tr_write_int (TMUSEL, ~MasterPecPin, 0x924, 0);                                // initialize
                  tr_write_int (TMUSEL2, ~MasterPecPin, 0x80808080, 0);                 // initialize
                  tr_write_int (TMUSEL, ~MasterPecPin, 0xa00 | ((0x4 | ((MasterPecPin%PINS_PER_PE)/4))<<6) | 0x20 | (0x4 | ((MasterPecPin%PINS_PER_PE)/4)), 0);  // TMU stop select
                  int pin_sel = (MasterPecPin < 512) ? ((MasterPecPin%PINS_PER_PE)/4) : (((MasterPecPin%PINS_PER_PE)/4) | 0x4);
                  tr_write_int (TMUSEL2, ~MasterPecPin, (0x81808080 | pin_sel), 0);    // TMU stop select
                  EVt_delay(5e-3, "Delay added", __FILE__, __LINE__);    //   WaitmSec(50);
                  TmpsetuptriggerandClk(MasterPecNum%Upper16PinsSlot, true, true, syncLineIndex, 0, true, false, 0, 0);
                  SetupSynlineDriver(masterPecSlot, syncLineIndex);
                  enablePatternGlobalFlagOnSync(syncLineIndex );
                  tr_write_int(FCMASKA, ~0,0xffffffff,0);//Disable fails from all pecfx boards
                  EVt_delay(5e-3, "Delay added", __FILE__, __LINE__);    //   WaitmSec(50);
               }
               break;
               case ChTrgPol:
               {
                  tr_write_int (PSTMUX, ~MasterPecPin, (((((MasterPecPin%PINS_PER_PE)% 4) << 2) & pstmux_mask)  | pstmux_cmp) | pstmux_st | ((((((((MasterPecPin%PINS_PER_PE) + 1)% 4) << 2) & pstmux_mask)  | pstmux_cmp) << 8) | pstmux_sp), 0); // CPMH0
                  tr_write_int (TMUSEL, ~MasterPecPin, 0x924, 0);                                // initialize
                  tr_write_int (TMUSEL2, ~MasterPecPin, 0x80808080, 0);                 // initialize
                  tr_write_int (TMUSEL, ~MasterPecPin, 0xa00 | ((0x4 | ((MasterPecPin%PINS_PER_PE)/4))<<6) | 0x20 | (0x4 | ((MasterPecPin%PINS_PER_PE)/4)), 0);  // TMU stop select
                  int pin_sel = (MasterPecPin < 512) ? ((MasterPecPin%PINS_PER_PE)/4) : (((MasterPecPin%PINS_PER_PE)/4) | 0x4);
                  tr_write_int (TMUSEL2, ~MasterPecPin, (0x81808080 | pin_sel), 0);    // TMU stop select
                  EVt_delay(5e-3, "Delay added", __FILE__, __LINE__);    //   WaitmSec(50);
                  TmpsetuptriggerandClk(MasterPecNum%Upper16PinsSlot, true, true, syncLineIndex, 0, false, true, 0, 0);
                  SetupSynlineDriver(masterPecSlot, syncLineIndex);
                  enablePatternGlobalFlagOnSync(syncLineIndex );
                  tr_write_int(FCMASKA, ~0,0xffffffff,0);//Disable fails from all pecfx boards
                  EVt_delay(5e-3, "Delay added", __FILE__, __LINE__);    //   WaitmSec(50);
               }
               break;
               case ClkTrgPulse:
               {
                  tr_write_int (PSTMUX, ~MasterPecPin, (((((MasterPecPin%PINS_PER_PE)% 4) << 2) & pstmux_mask)  | pstmux_cmp) | pstmux_st | ((((((((MasterPecPin%PINS_PER_PE) + 1)% 4) << 2) & pstmux_mask)  | pstmux_cmp) << 8) | pstmux_sp), 0); // CPMH0
                  tr_write_int (TMUSEL, ~MasterPecPin, 0x924, 0);                                // initialize
                  tr_write_int (TMUSEL2, ~MasterPecPin, 0x80808080, 0);                 // initialize
                  tr_write_int (TMUSEL, ~MasterPecPin, 0xa00 | ((0x4 | ((MasterPecPin%PINS_PER_PE)/4))<<6) | 0x20 | (0x4 | ((MasterPecPin%PINS_PER_PE)/4)), 0);  // TMU stop select
                  int pin_sel = (MasterPecPin < 512) ? ((MasterPecPin%PINS_PER_PE)/4) : (((MasterPecPin%PINS_PER_PE)/4) | 0x4);
                  tr_write_int (TMUSEL2, ~MasterPecPin, (0x81808080 | pin_sel), 0);    // TMU stop select
                  EVt_delay(5e-3, "Delay added", __FILE__, __LINE__);    //   WaitmSec(50);
                  TmpsetuptriggerandClk(MasterPecNum%Upper16PinsSlot, true, true, syncLineIndex, 0, false, false, 1, 1);
                  SetupSynlineDriver(masterPecSlot, syncLineIndex);
                  enablePatternGlobalFlagOnSync(syncLineIndex );
                  tr_write_int(FCMASKA, ~0,0xffffffff,0);//Disable fails from all pecfx boards
                  EVt_delay(5e-3, "Delay added", __FILE__, __LINE__);    //   WaitmSec(50);
               }
               break;
               case ClkTrgEdge:
               {
                  tr_write_int (PSTMUX, ~MasterPecPin, (((((MasterPecPin%PINS_PER_PE)% 4) << 2) & pstmux_mask)  | pstmux_cmp) | pstmux_st | ((((((((MasterPecPin%PINS_PER_PE) + 1)% 4) << 2) & pstmux_mask)  | pstmux_cmp) << 8) | pstmux_sp), 0); // CPMH0
                  tr_write_int (TMUSEL, ~MasterPecPin, 0x924, 0);                                // initialize
                  tr_write_int (TMUSEL2, ~MasterPecPin, 0x80808080, 0);                 // initialize
                  tr_write_int (TMUSEL, ~MasterPecPin, 0xa00 | ((0x4 | ((MasterPecPin%PINS_PER_PE)/4))<<6) | 0x20 | (0x4 | ((MasterPecPin%PINS_PER_PE)/4)), 0);  // TMU stop select
                  int pin_sel = (MasterPecPin < 512) ? ((MasterPecPin%PINS_PER_PE)/4) : (((MasterPecPin%PINS_PER_PE)/4) | 0x4);
                  tr_write_int (TMUSEL2, ~MasterPecPin, (0x81808080 | pin_sel), 0);    // TMU stop select
                  EVt_delay(5e-3, "Delay added", __FILE__, __LINE__);    //   WaitmSec(50);
                  TmpsetuptriggerandClk(MasterPecNum%Upper16PinsSlot, true, true, syncLineIndex, 0, false, false, 0, 0);
                  SetupSynlineDriver(masterPecSlot, syncLineIndex);
                  enablePatternGlobalFlagOnSync(syncLineIndex );
                  tr_write_int(FCMASKA, ~0,0xffffffff,0);//Disable fails from all pecfx boards
                  EVt_delay(5e-3, "Delay added", __FILE__, __LINE__);    //   WaitmSec(50);
               }
               break;
               case ClkTrgLatch:
               {
                  tr_write_int (PSTMUX, ~MasterPecPin, (((((MasterPecPin%PINS_PER_PE)% 4) << 2) & pstmux_mask)  | pstmux_cmp) | pstmux_st | ((((((((MasterPecPin%PINS_PER_PE) + 1)% 4) << 2) & pstmux_mask)  | pstmux_cmp) << 8) | pstmux_sp), 0); // CPMH0
                  tr_write_int (TMUSEL, ~MasterPecPin, 0x924, 0);                                // initialize
                  tr_write_int (TMUSEL2, ~MasterPecPin, 0x80808080, 0);                 // initialize
                  tr_write_int (TMUSEL, ~MasterPecPin, 0xa00 | ((0x4 | ((MasterPecPin%PINS_PER_PE)/4))<<6) | 0x20 | (0x4 | ((MasterPecPin%PINS_PER_PE)/4)), 0);  // TMU stop select
                  int pin_sel = (MasterPecPin < 512) ? ((MasterPecPin%PINS_PER_PE)/4) : (((MasterPecPin%PINS_PER_PE)/4) | 0x4);
                  tr_write_int (TMUSEL2, ~MasterPecPin, (0x81808080 | pin_sel), 0);    // TMU stop select
                  EVt_delay(5e-3, "Delay added", __FILE__, __LINE__);    //   WaitmSec(50);
                  TmpsetuptriggerandClk(MasterPecNum%Upper16PinsSlot, true, true, syncLineIndex, 0, false, false, 0, 0);
                  SetupSynlineDriver(masterPecSlot, syncLineIndex);
                  enablePatternGlobalFlagOnSync(syncLineIndex );
                  tr_write_int(FCMASKA, ~0,0xffffffff,0);//Disable fails from all pecfx boards
                  EVt_delay(5e-3, "Delay added", __FILE__, __LINE__);    //   WaitmSec(50);
               }
               break;
               default:
               break;
            }
            
            strcat(msgBuff, " - Halt On Test - After setup!");
            BreakInTest::create()->now(msgBuff);

            ExecPatt.start(sb.Int >= TR_NO_INT ? 0x3000 : sb.Int);
            
            // now check each pecfx control patgen to see if it thinks it is still busy running the pattern
            for (j = 0,SlavePecPin = 0; j < entries; j++)
            { //4                                  
               Criteria.setTestID(curTestID + ((syncLineIndex + 1) * 10));
               if (tr_sp->reset_flag != EVs_RUN_MODE) break;
               SlavePecPin = pinAvailable(pinInfo, j, BdEnumToBd(sb.BdType));
              if (SlavePecPin%PINS_PER_PE == 0)
                  slavePecSlot = PinToTestHeadSlot(SlavePecPin);
               Criteria.setTarget(sb.Count);
               realCount = tr_read_int(TPA_0, _TSTCA4, ~SlavePecPin, 0);
               sprintf(msgBuff, "Master Pec Slot[%d] Slave Slot[%d] Slave Channel[%d] : Cycle Count = %d, Expected %d\n",masterPecSlot,slavePecSlot, SlavePecPin, realCount, sb.Count);
             
               if (!Criteria.between(SlavePecPin,realCount,msgBuff ))
               {
                  strcat(msgBuff, " - Halt On Error!");
                  //BreakOnFail::create()->now(msgBuff);
                  sb.NumTests++;
                  sb.NumFails++;
               }
               else
               {
                  strcat(msgBuff, " - Halt On Test!");
                  BreakInTest::create()->now(msgBuff);
                  sb.NumTests++;
               }
            }
         } //3; Syncline 0 - 7 loop
         tr_write_int (TMUSEL, ~MasterPecPin, 0x924, 0);                                // initialize
         tr_write_int (TMUSEL2, ~MasterPecPin, 0x80808080, 0);                 // initialize
  	 EVt_delay(5e-3, "Delay added", __FILE__, __LINE__);    //   WaitmSec(50);
         MasterPecNum++;
      } //2; MasterPec %16 loop

   }//1; MasterPec loop

  Criteria.setTestID(curTestID + 1000);

  disablePatternGlobalFlagOnSync();
  Criteria.printf("\n");
}
void HVrelaysetup(DiagPinInfo& pinInfo)
{
   write_int(PERLY, getValidPins(pinInfo, 2), 0x3300, 0);
}

//------------------------------------------------------------------------------
void TmpSyncbus::MakeReady( EVt_MethodStages  )
{
} // TmpSyncbus::MakeReady */

//------------------------------------------------------------------------------
void TmpSyncbus::StartUp( void )
{
} // TmpSyncbus::StartUp */

//------------------------------------------------------------------------------
boolean TmpSyncbus::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // TmpSyncbus::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue TmpSyncbus::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // TmpSyncbus::RTParamCheck */

//------------------------------------------------------------------------------
void TmpSyncbus::Reset( void )
{
} // TmpSyncbus::Reset */

//------------------------------------------------------------------------------
void TmpSyncbus::Release( void )
{
} // TmpSyncbus::Release */

//------------------------------------------------------------------------------
void TmpSyncbus::Help( void )
{
} // TmpSyncbus::Help */

//------------------------------------------------------------------------------
void TmpSyncbus::ProgramLoad( void )
{
} // TmpSyncbus::ProgramLoad */

//------------------------------------------------------------------------------
void TmpSyncbus::ProgramUnLoad( void )
{
} // TmpSyncbus::ProgramUnLoad */

//------------------------------------------------------------------------------
void TmpSyncbus::ProcessStart( void )
{
} // TmpSyncbus::ProcessStart */

//------------------------------------------------------------------------------
void TmpSyncbus::ProcessEnd( void )
{
} // TmpSyncbus::ProcessEnd */

//------------------------------------------------------------------------------
void TmpSyncbus::ResetRecover( void )
{
} // TmpSyncbus::ResetRecover */

//------------------------------------------------------------------------------
const char* TmpSyncbus::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TmpSyncbus::CompileDate */

