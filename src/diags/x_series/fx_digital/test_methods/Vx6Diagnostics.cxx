//################################################################################
//
//   Copyright  (C) LTX San Jose Digital Division 2001. All rights reserved.
//
//   Module :   Vx6Diagnostics.cxx
//   Created:   Ronald E. Jones
//
//   Purpose:   This TestMethod is a framework used for most Waveform/Timing
//              diagnostics on the VX6 test platform.
//
//   History:
//
//   05/29/01  -rej- Initial Coding.  Cloned from PWTDiag and converted to
//                   Object Factory Design Pattern with each dcv_TestFunction
//                   coded as its own object.
//
//################################################################################

#include "Vx6Diagnostics.hxx"
#include "vx6DiagTestObjectBase.hxx"
#include "diagCriteria.hxx"
#include "TestHeadSetup.hxx"
#include "diagOpVar.hxx"


// include Diag Test Objects here

#include "LowSpeed.hxx"
#include "FailProcessing.hxx"
#include "WaveformCapture.hxx"
#include "HighSpeed.hxx"
#include "FX1_VariableBase.hxx"
#include "FX1_MuxMode.hxx"
#include "FX1_DualVectorMode.hxx"
#include "EMR.hxx"
#include "diagTrigger.hxx"
#include "PatternLog.hxx"
#include "Testscape.hxx"
#include "SyncClock.hxx"
#include "OverLayTest.hxx"
#include "HwSSTest.hxx"
#include "SequentialMatch.hxx"
#include "verilogSim.hxx"
#include "eyeTest.hxx"
// #include "AcLevels.hxx"
#include "DigitalSend.hxx"
#include "MicroInstructions.hxx"
#include "PeriodSwitch.hxx"
#include "TMU_Path.hxx"
#include "DiffDriveComp.hxx"
#include "diagFrequency.hxx"
#include "SeaOfScan.hxx"
#include "QuadChannelMux.hxx"
// Local Object Factory functions

static void displayBoards(DiagCriteriaInt& Criteria);
static void resetRegistersMode();
static void unMask();
static void restoredMask();
static void StartTest(Vx6DiagContext& ctx);
static void cleanupbeforeleavingTM();
static void HVrelaysetup(Vx6DiagContext& ctx);
static void HVrelayreset(Vx6DiagContext& ctx);

////////////////////////////////////////////////////////////////////////////////////////////
//                                                                                        //
//     Begin Test Method Execute                                                          //
//                                                                                        //
////////////////////////////////////////////////////////////////////////////////////////////

tm_rslt Vx6Diagnostics::Execute(void)
{
   Vx6DiagContext   ctx("Vx6Diagnostics", *this);               // Contains the Pass-in Parameters 
   int&             column     = ctx.column;                     // Alias for Context column
   int&             Head       = ctx.Head;                       // Alias for Test Head
   tm_rslt*         testResult = ctx.TestResult;
   int*             noOfTests  = ctx.NumberOfTests;
   int*             noOfFails  = ctx.NumberOfFails;
   int              NumberOfColumns = TestEnabled.GetNumOfElements();
   boolean          lastColFailed = FALSE;
   char             title[256];

   DiagOpVar        PmMode("ExtendedMode", EXPR_BOOLEAN, FALSE, __FILE__, __LINE__);
   DiagOpVar        simErrors(SimulateErrorsName, EXPR_BOOLEAN, FALSE, __FILE__, __LINE__);

   TotalTests = 0;
   TotalFails = 0;
   sprintf(title, "digital_ck:%s", (char*)ctx.testObjectName);

   for (column = 0; column < NumberOfColumns; column++)
   {
      testResult[column] = NO_TEST;
      noOfTests[column] = noOfFails[column] = 0;
   }  //  for (column = 0; column < NumberOfColumns; column++)
   EVt_global_result = NO_TEST;
    
   // ***************************************************************************************
   // *   Tester Setup
   // ***************************************************************************************
    
   DiagCriteriaInt& Criteria = ctx.Criteria;
   Criteria.displayTestTitle(title);
   ResetPins(PinsUT);                                    // reset the pin's relays and modes
   
   if (ctx.UseDataLogger) 
      displayBoards(Criteria);               // Current version crashes Tpa server

   ctx.SimulateErrors = simErrors.Boolean();
   
   // ***************************************************************************************
   // *   Loop through each Test column
   // ***************************************************************************************
    
   for (column = 0; column < NumberOfColumns; column++)
   {
      if (!ctx.TestEnabled[column] || tr_sp->reset_flag != EVs_RUN_MODE)
         continue;

      // *************************************************************************************
      // *   Verify Tester Baseline matches tests minimum baseline requirement
      // *************************************************************************************

      if ((ctx.BaseLineMin[column] != TR_NO_INT) && (ev_ts->TesterHWConfig.GetBaseline() < ctx.BaseLineMin[column]))
         continue;
      // *************************************************************************************
      // *   Verify Prevent Maintenant condition.
      // *************************************************************************************

      if ((ctx.PreventMaint[column]) && (!PmMode.Boolean()))
         continue;

      ctx.setColumnName();
      Criteria.displaySubTitle(*ctx.columnName);
      resetRegistersMode();
      HVrelaysetup(ctx);
      unMask();
    
      ev_RunTime.ExecuteColumnSetup(column, ctx.PinLevels[column]);

      // *************************************************************************************
      // *   Call the function to Load and Run the dcv_TestFunction Object
      // *************************************************************************************
      
      StartTest(ctx);
      if (tr_sp->reset_flag != EVs_RUN_MODE)
         continue;

      testResult[column] = noOfTests[column] <= 0 ? NO_TEST : noOfFails[column] <= 0 ? PASS : FAIL;

      TotalTests += noOfTests[column];
      TotalFails += noOfFails[column];
    
      Criteria.displayFailPinList();
      lastColFailed = noOfFails[column] != 0;       
   }  //  for (column = 0; column < NumberOfColumns; column++)

   // ***************************************************************************************
   // *   Cleanup and Test Results
   // ***************************************************************************************
  
   Criteria.displayTestSummary();
  
   EVt_global_result = TotalTests <= 0 ? NO_TEST : TotalFails <= 0 ? PASS : FAIL;
  
   cleanupbeforeleavingTM();
  // HVrelayreset(ctx);   
   EVt_TM_RETURN(EVt_global_result, EVt_result_colors);  //  Returns to Test Indicator Box in upper right corner
}  //  tm_rslt Vx6Diagnostics::Execute(void)


// Display boards being tested.

static void displayBoards(DiagCriteriaInt& Criteria)
{
   int     BoardIndex;
   int     serialNo = 0;
  
   Criteria.printf("\nPECVX Boards Under Test:\n\n");

   for (BoardIndex = 0; BoardIndex < NoPexBoardsPerHead; BoardIndex++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE)
         return;
      if (ev_ts->GetUserBdStatus(PEXBID, ~0, BoardIndex) == INSTALLED)
      {
	 serialNo = diagUseHW() ? ev_ts->GetBdSerialNum(PEXBID, 0, BoardIndex) : PEXBID * 10000 + BoardIndex;
	 Criteria.printf("%02i-PECVX  Pins %04i-%04i  Serial #%04i\n", BoardIndex, BoardIndex*16, BoardIndex*16+15, serialNo);
      }  //  if (ev_ts->GetUserBdStatus(PEXBID, ~0, BoardIndex) == INSTALLED)
   }  //  for (BoardIndex = 0; BoardIndex < NoPexBoardsPerHead; BoardIndex++)
}  //  static void displayBoards(DiagCriteriaInt& Criteria)

static void resetRegistersMode()
{
   int Err;

   tr_read_int(TPA_0, PSTT, ~0, &Err);

   tr_write_int(CBALL,   ~0,          3, 0);              
   tr_write_int(FAFMTMD, ~0, 0x0020002F, 0);              //  IO = ON ;  DATA HI          
   tr_write_int(FAFMTMD, ~0, 0x0020002B, 0);              //  IO = ON ;  DATA LO          
   tr_write_int(FAFMTMD, ~0, 0x00200022, 0);              //  IO = OFF ; DATA = FORCE OFF
   tr_write_int(FAFMTMD, ~0, 0x00200020, 0);              //  IO & DATA = FORCE OFF      
   tr_write_int(CBALL, ~0,            2, 0);

}
static void HVrelaysetup(Vx6DiagContext& ctx)
{  
   int pin, i;
   for (i = 0; i < ctx.pinInfo.noHVEntries; i++)
   {
      pin = ctx.pinInfo.availHVPins[i];
      tr_write_int(PERLY, ~pin, 0x3300, 0);
   }
}

static void HVrelayreset(Vx6DiagContext& ctx)
{
   int pin, i;
   for (i = 0; i < ctx.pinInfo.noHVEntries; i++)
   {
      pin = ctx.pinInfo.availHVPins[i];
      tr_write_int(PERLY, ~pin, 0x2200, 0);
   }
}

static void unMask()
{
    tr_write_int(CBALL,   ~0,          3, 0);              
    tr_write_int(FAPFM, ~0,   0xAAAAAAAA, 0);              
    tr_write_int(CBALL, ~0,            2, 0);
}

static void restoredMask()
{
    tr_write_int(CBALL,   ~0,          3, 0);              
    tr_write_int(FAPFM, ~0,   0xFFFFFFFF, 0);              
    tr_write_int(CBALL, ~0,            2, 0);
}

static void cleanupbeforeleavingTM()
{  
   resetRegistersMode();
   restoredMask();
   tr_write_int(CLKSEL,  ~0, Clk0, 0);
   system_reset((ev_RTLS_sys_resources)(RESET_DCV));
   clearPatternTimingfileNames();
}

// Start SubTest here.
//   One can create an object from the heap or just call a function and return.
//   The subtest is responsible for incrementing its copy of NumberOfTests and NumberOfFails 
//   to return status information to the main loop above.

static void StartTest(Vx6DiagContext& ctx)
{
   dcv_TestFunction test = ctx.TestFunction[ctx.column];
   switch (test)
   {
    case dcv_DigitalSend:
      ExecuteDigitalSendTest(ctx);
      return;

    case dcv_FreqMeasure: 
      ExecuteFrequencyTest(ctx);
      return;
   case dcv_MUX:
      runMuxMode(ctx);
      return;
   case dcv_QuadChannelMode:
      runQuadChannelMux(ctx);
      return;
   case dcv_SequentialMatch:
      ExecuteSequentialMatchTest(ctx);
      return;
   case dcv_DriverStateLowSpeed:
      runLowSpeed(ctx);
      return;
   case dcv_TGStrobe:
   case dcv_TGDrive:
      runHighSpeed(ctx);
      return;
   case dcv_SyncClockNormal: 
   case dcv_SyncClockFreeRunGated:
      executeSyncClockTest(test, ctx);
      return;
   case dcv_Extended:
      ExecuteEMRTest(ctx);
      return;
   case dcv_PerPinFail:
      runFailPerPin(ctx);
      return;
   case dcv_PerBoardFail:
      runFailPerBoard(ctx);
      return;
   case dcv_CPMPatternLog:
   case dcv_DPMPatternLog:
      runPatternLog(ctx);
      return;
   case dcv_MicroInstruction:
      ExecuteMicroIn(ctx);
      return;
   case dcv_CaptureWaveform:
      runWaveformCapture(ctx);
      return;
   case dcv_TmuPath:  ///temporary use for now
      runTmuPath(ctx);
      return;
   case dcv_PeriodSwitch:
      ExecutePeriodSwitchTest(ctx);
      return;
   case dcv_Testscape:
      runTestscape(ctx);
      return;
   case dcv_DPSTrig:
      rundiagTrigger(ctx);
      return;
   case dcv_OverLay:
      runOverLayTest(ctx);
      return;
   case dcv_StoredState:
      runHwSSTest(ctx);
      return;
   case dcv_EyeTest:
      runEyeTest(ctx);
      return;
   case dcv_VariableBase:
      runVariableBase(ctx);
      return;
   case dcv_DualVectorMode:
      runDualVectorMode(ctx);
      return;
   case dcv_DiffDrvCmp:
      runDiffDrvCmp(ctx);
      return;
   case dcv_SeaOfScan:
      runSeaOfScan(ctx);
      return;
   default:
      ctx.Criteria.printf("Error: Object not found\n");
      return;
   }  //  switch (test)
}  //  static void StartTest(Vx6DiagContext& ctx)

inline boolean Vx6Diagnostics::ParamCheck(void) {return ev_True;}
const  char*   Vx6Diagnostics::CompileDate ()   {return __DATE__ " " __TIME__;}

#include "Vx6Diagnostics.mid"
//------------------------------------------------------------------------------
void Vx6Diagnostics::init_local_member_data( void )
{
// This is to be implemented for local member data.
} // Vx6Diagnostics::init_local_member_data */

//------------------------------------------------------------------------------
void Vx6Diagnostics::free_local_member_data( void )
{
// This is to be implemented for local member data.
} // Vx6Diagnostics::free_local_member_data */
