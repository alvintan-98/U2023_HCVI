

 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : ProgramEntryPoints.cxx                
        VERSION NO.     : 1.103
        FILE CREATED    : 11/29/12 14:31:30
        PREVIOUS DELTA  : 07/05/12 20:52:55
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.ProgramEntryPoints.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  ProgramEntryPoints.cxx           ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.0     04/27/00    First releae of ProgramEntryPoints   ***/
/***  dvo   1.1     11/15/00    Put in Bin output                    ***/
/***  dvo   1.2     12/03/00    Remove extraneous "\n" from output   ***/
/***                            lines to make them one line each;    ***/
/***                            set boolean TestProgramLoadComplete  ***/
/***                            on event EndLoadTestProg; generate   ***/
/***                            BIN output to screen for each unit   ***/
/***  dvo   1.3     01/16/01    Get output line from EIM, but comment***/
/***                            out for now (timing issue)           ***/
/***  dvo   1.4     03/14/01    Read HandlerID and SWRev after load  ***/
/***                            complete (so we know EIM is ready)   ***/
/***  dvo   1.5     03/29/01    Uncomment output line                ***/
/***  dvo   1.6     03/29/01    Eliminate extra output line          ***/
/***  dvo   1.7     08/03/01    Support non-TIHandler EIMs in        ***/
/***                            EndOfUnit code                       ***/
/***  dvo   1.8     08/12/01    Update BuildDateTimeString calls to  ***/
/***                            accept time arg; Manage timer to     ***/
/***                            check for EIM OEE events             ***/
/***  dvo   1.9     08/19/01    Do PROGRAM_END in "unload" event and ***/
/***                            exitServerLoop when it happens       ***/
/***  dvo   1.10    10/02/01    Set TIHandlerID, TIHandlerSWRev,     ***/
/***                            TITesterSWRev, TITesterType at end   ***/
/***                            of program load                      ***/
/***  dvo   1.11    10/02/01    Add EndLot to Unload entrypoint      ***/
/***  dvo   1.12    10/25/01    Finally finish debug of screen output***/
/***  dvo   1.13    10/26/01    Avoid putting double quotes onto the ***/
/***                            global TIHandlerID/TIHandlerSWRev    ***/
/***  dvo   1.14    12/31/01    Move initial handler setups to new   ***/
/***                            routine HandlerInitialSetups in file ***/
/***                            TIHandlerInterface.cxx               ***/
/***  dvo   1.15    02/05/02    Send size of buffer to HandlerQuery  ***/
/***  dvo   1.16    05/13/02    Fix multisite output to screen       ***/
/***  dvo   1.17    05/20/02    Move EndLot to before unload         ***/
/***  dvo   1.18    05/21/02    Move SkipPatternLoad to handleLoad   ***/
/***  dvo   1.19    06/10/02    Fix "EOU NOT READY" loop in EndOfTest***/
/***  dvo   1.20    08/03/02    Support for tester-controlled reprobe***/
/***  dvo   1.21    03/02/03    Fix multisite test output line code  ***/
/***                            to handler more units than dual-site;***/
/***                            Add SPCRulesMidLot check every unit  ***/
/***  dvo   1.22    03/15/03    Add numsites to SPCRulesMidLot args  ***/
/***  dvo   1.23    03/29/03    Add banner for RELOAD_PATTERNS = 0   ***/
/***  dvo   1.24    09/11/03    LogError for bad EndOfUnit messages  ***/
/***  dvo   1.25    09/12/03    Put LogError for bad EndOfUnit in    ***/
/***                            right place                          ***/
/***  dvo   1.26    09/13/03    Do not do SPCRulesMidLot if all units***/
/***                            will be reinserted                   ***/
/***  dvo   1.27    09/26/03    Add TestInProgressTimer              ***/
/***  dvo   1.28    09/26/03    Add support for "MANUAL START TEST"  ***/
/***                            response to request for EOU string   ***/
/***  dvo   1.29    01/05/04    Exit LoadFusion when remote process  ***/
/***                            unloads the program                  ***/
/***  msh   1.30    02/14/04    Fix compiler warnings for +w         ***/
/***                            include UserInterfaceUtilities.hxx   ***/
/***                            Remove duplicate declarations for    ***/
/***                            HandlerQuery, HandlerReadID.         ***/
/***                            Change handleEvxioMessage decl to use***/
/***                            const char*.                         ***/
/***  dvo   1.31    02/24/04    Correct logic in handleChangeState   ***/
/***                            to finally get all notifications sent***/
/***                            during OnLoad flow                   ***/
/***  dvo   1.32    03/14/04    Fix up ChangeState to output state   ***/
/***                            changes during program load and when ***/
/***                            changing setups, but not during test ***/
/***  dvo   1.33    04/11/04    Add date/time to all output lines    ***/
/***  dvo   1.34    05/21/04    All exits through DeleteAndExit      ***/
/***  dvo   1.35    06/29/04    Update new ManualStart variable to   ***/
/***                            allow 'T' menu option to select start***/
/***                            or restart correctly                 ***/
/***  dvo   1.36    07/25/04    Do not log error for Manual start    ***/
/***  dvo   1.37    07/30/04    Change all fprintf to cout           ***/
/***  dvo   1.38    08/11/04    Set TestProgramLoad100Percent at 100 ***/
/***  dvo   1.39    08/11/04    Remove extraneous output line        ***/
/***  dvo   1.40    08/11/04    Change exit code to REMOTE_EXIT in   ***/
/***                            handleEndUnloadProgram               ***/
/***  dvo   1.41    08/25/04    Put back in the text_msg output, and ***/
/***                            flush every line of output           ***/
/***  dvo   1.42    08/27/04    Clean up new output                  ***/
/***  dvo   1.43    10/03/04    Set OnLoadExecutionStarted in OnLoad ***/
/***                            Continue response                    ***/
/***  dvo   1.44    10/04/04    Set OnLoadExecutionStarted in        ***/
/***                            ChangeState response                 ***/
/***  dvo   1.45    10/15/04    Add handleProgramDataLoad to support ***/
/***                            clean exit when program load fails;  ***/
/***                            Increase wait before errorlog of EOU ***/
/***                            not ready; Add handleRestartTester   ***/
/***  dvo   1.46    10/15/04    Add code to observe start of unload  ***/
/***                            process and wait for the unload to   ***/
/***                            complete. If unload times out, exit  ***/
/***                            gracefully with appropriate message  ***/
/***  dvo   1.47    12/03/04    Remove start of EIM OEE timer, which ***/
/***                            was preventing "real time" check of  ***/
/***                            OEE data                             ***/
/***  dvo   1.48    12/08/04    Correct position of TestInProgress   ***/
/***                            update in handleEndOfTest to prevent ***/
/***                            hangup                               ***/
/***  dvo   1.49    02/28/05    Detect OnLoad by OPERATOR or LOT chg ***/
/***  dvo   1.50    03/06/05    Add GetEIMTesterProfileEvents to     ***/
/***                            EndOfTest                            ***/
/***  dvo   1.51    06/03/05    Add "NO VALID TEST" to @EOU returns  ***/
/***  dvo   1.52    06/21/05    Remove "NO VALID TEST" support       ***/
/***  dvo   1.53    10/09/05    Get actual total tested instead of   ***/
/***                            using serial number                  ***/
/***  wbb   1.54    11/21/05    Add Site Map support                 ***/
/***  dvo   1.55    12/01/05    Fix UTT Rule check to avoid enVision ***/
/***                            "Gobbling Data" problem by going back***/
/***                            to serial #, actual total in SPCRule ***/
/***  dvo   1.56    12/01/05    Disable SPCSiteMapCheck              ***/
/***  dvo   1.57    01/02/06    Enable SPCSiteMapCheck               ***/
/***  dvo   1.58    01/16/06    Add pass array arg to SPCSiteMapCheck***/
/***  dvo   1.59    01/19/06    Disable SPCSiteMapCheck              ***/
/***  dvo   1.60    01/31/06    Check for EIM OEE Events at StartTest***/
/***  dvo   1.61    04/23/06    Log state and text message for remote***/
/***                            restart_tester commands              ***/
/***  dvo   1.62    04/28/06    Add RunTimeSPCRuleCheck to support   ***/
/***                            continuous output of SPCRule fails   ***/
/***  dvo   1.63    05/02/06    Disable SPC rule fail message when   ***/
/***                            SPC Rules not enabled                ***/
/***  dvo   1.64    06/23/06    Enable SiteMapCheck                  ***/
/***  dvo   1.65    06/27/06    Add swbin argument to SPCSiteMapCheck***/
/***  dvo   1.66    02/23/07    Clean up signal handling setup code; ***/
/***                            Add IgnoreSignals function and use   ***/
/***                            when LoadFusion is already exiting   ***/
/***  dvo   1.67    03/28/07    Add exit for Power Faults and log to ***/
/***                            Tester Profile                       ***/
/***  dvo   1.68    04/01/07    Modify messages to get text STATEs;  ***/
/***                            Add LogError to Unload and restart;  ***/
/***                            Add WaitForEvent to wait for EXIT in ***/
/***                            restart; Log POWER_FAULTs but do not ***/
/***                            Unload/Exit for now; Add handleAlarm ***/
/***                            and handleEvtcDisconnected           ***/
/***  dvo   1.69    04/14/07    Correct TesterProfiles so that ERROR ***/
/***                            BEGIN/END go back-to-back; Exit test ***/
/***                            program with CRASH for hard fails and***/
/***                            with ERROR for SA_SWITCH_OFF         ***/
/***  dvo   1.70    04/21/07    Only log ALARMS to screen for TILot  ***/
/***                            EngineeringLot                       ***/
/***  dvo   1.71    04/27/07    Do SiteMapCheckInit after DUT Cal is ***/
/***                            done and allow loading units to      ***/
/***                            handler during pattern load time     ***/
/***  dvo   1.72    05/02/07    Remove extraneous debug output       ***/
/***  dvo   1.73    05/13/07    Skip SiteMapCheck for EngineeringLot ***/
/***  dvo   1.74    09/03/07    Do SVC initialization and Load Parts ***/
/***                            message only during Program Load cal ***/
/***  dvo   1.75    09/03/07    Do LoadTime SVC initialization only  ***/
/***                            when more than one site is loaded    ***/
/***  dvo   1.76    11/08/07    Change RunTimeSPCRuleCheck to void   ***/
/***                            and move fail processing into the    ***/
/***                            routine                              ***/
/***  dvo   1.77    04/15/08    Stop logging runtime error traps to  ***/
/***                            testerprofile                        ***/
/***  dvo   1.78    06/16/08    Add SPCIllegalEntryPoint to fail SPC ***/
/***                            rules for for enVision entry points  ***/
/***                            that are illegal in a TestSPC        ***/
/***                            controlled program (like OVERLAY)    ***/
/***  dvo   1.79    11/17/08    Add support for DataCheck-based SPC  ***/
/***                            rules detected at EndOfTest          ***/
/***  dvo   1.80    11/17/08    Add a general TestWare error state   ***/
/***                            prompt for non-SPC DataChecks        ***/
/***  dvo   1.81    02/03/09    Set up handler for Site Map Verify   ***/
/***                            but not full SPCSiteMapCheckInit     ***/
/***  dvo   1.82    02/11/09    Change name of HandlerSetInitSiteMap ***/
/***                            to HandlerSetSiteMapVerifyMode       ***/
/***  dvo   1.83    03/16/09    Change ReadAndCheckTestWareDataCheck ***/
/***                            to TestWareDataCheckSPC              ***/
/***  dvo   1.84    04/14/09    Add HandlerSet("@DETW") to deal with ***/
/***                            an EVXA/EIM EndOfTest race condition ***/
/***                            which caused SiteMapVerification     ***/
/***                            errors and crashes if the EIM could  ***/
/***                            start and finish testing a second    ***/
/***                            unit before EVXA could finish running***/
/***                            EndOfTest code for first unit        ***/
/***  dvo   1.85    04/23/09    Add 200ms wait in handleEndOfTest to ***/
/***                            ensure EIM finishes first D message  ***/
/***  dvo   1.86    05/26/09    Increase handleEndOfTest wait from   ***/
/***                            200ms to 250ms                       ***/
/***  dvo   1.87    02/28/10    Changes to support new HandlerDriver ***/
/***                            classes                              ***/
/***  dvo   1.88    04/06/10    Keep track of highest serial number  ***/
/***                            tested to manage TestWare data with  ***/
/***                            GTR/GTS                              ***/
/***  dvo   1.89    05/26/10    Add delay after Load starts before   ***/
/***                            SetSkipPatternLoad and read it back  ***/
/***                            after set                            ***/
/***  dvo   1.90    08/04/10    Add BuildDateTimeString milliseconds ***/
/***                            option                               ***/
/***  dvo   1.91    08/04/10    Fix BuildDateTimeString declaration  ***/
/***  dvo   1.92    09/27/10    Add HardBin to SetCurrentUnitData    ***/
/***  dvo   1.93    10/16/10    Change args to SetCurrentUnitData to ***/
/***                            search for highest SerialNumber      ***/
/***  dvo   1.94    03/03/11    Get only the Test/Index time part of ***/
/***                            EndOfUnit string from EIM, do the    ***/
/***                            rest here                            ***/
/***  dvo   1.95    03/31/11    Eliminate output of bogus unit data  ***/
/***                            during SiteMapVerification           ***/
/***  dvo   1.96    05/03/11    NoTouchLot check for first test after***/
/***                            a NewLot Rules Initialize to reinit  ***/
/***                            the Handler related rules            ***/
/***  dvo   1.97    06/21/11    Sychronize EVXA to EIM at End Of Unit***/
/***                            using BinMsgDone                     ***/
/***  dvo   1.98    06/24/11    Fix timeout bug and handle simulation***/
/***                            mode in WaitForEIMBinning            ***/
/***  phb   1.99    11/11/11    Coverity Fixes                       ***/
/***  dvo   1.100   03/02/12    Add dimension size to extern char    ***/
/***                            array variables                      ***/
/***  dvo   1.101   04/18/12    Do not enforce TestSPC Rule 23E in   ***/
/***                            RESCREEN_AFTER_LOT_CLOSE or          ***/
/***                            RETEST_REJECTS segments              ***/
/***  phb   1.102   06/22/12    Add CTCS_Check to handleEndOfTest    ***/
/***  dvo   1.103   07/05/12    Move CTCS_Check to near end of       ***/
/***                            handleEndOfTest                      ***/
/***                                                                 ***/
/***********************************************************************/

//////////////////////////////////////////////////////////////////////
//             copyright 1999, LTX Corporation, Westwood, MA
//
// 
// evxa_basic_entry_points.cxx  --  This program will demonstrate the basic
//                     features of the EVXA library, performing
//                     useful operations using the different classes
//                     that are provided in the library.
//
//
//
//  This file contains the user handle functions that are called by notifications.
//  This is the file that the user will add to and be custom.  All the handle 
//  routines are called by the functions in the evxa_basic_state_notification.cxx
//  file.  I moved them to a seperate file so this file can be modified by the user
//  and the notification functions can stay intact.
//
//  Revision History:
//
//  99-05-11  Jim Panopulos  Created
//////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <EVXASupport.hxx>
#include "event_timeout.hxx"
#include <TIStdglobal.hxx>
#include "UserInterfaceUtilities.hxx"


//---- External Globals -----------------------------------------------------
extern int resultsOn;
extern int startTestOn;
extern int evxioResponseFlag;
extern char TIHandlerID[20];
extern char TIHandlerSWRev[20];
extern TesterObjectsStruct TesterObjects;
extern ms_timer TestInProgressTimer; // Timer to count approximate TestInProgress time
extern boolean TestInProgress;       // Test in progress indicator
extern int exitServerLoop;  //Flag to quit server loop

void BuildDateTimeString(time_t tt, char* datetime, boolean use_ms);
void GetSoftBinName(int swbin, char* softbinname);

extern struct SiteConfigRecord SiteConfigValues;


boolean WaitForEIMBinning()
{
  const int MAX_BIN_TIME = 4000;  // MAX_BIN_TIME to wait is 4s (4000 ms)
  const int LOOPWAIT = 25;        // Recheck status of EIM Bin status every 25ms
  int totalwait = 0;              // Wait time countere
  boolean rtnstat = FALSE;        // boolean return value for function
  
  if (OnHardware())
  {
    while (totalwait <= MAX_BIN_TIME)
    {

     bool clearGate =  false;
#if defined (UNISON)
     std::string inquiry("@ENDBINNING");
     std::string rslt("false");
     if (TesterObjects.Program->faprocSendCommand(inquiry, inquiry, 0, true) == EVXA::OK) {
         if (EVXA::OK == (TesterObjects.Program->faprocGet( inquiry, rslt))) {
             clearGate = (strcasecmp("true", rslt.c_str()) == 0);    
         }
     }

#else
      clearGate = (strcasecmp(GetEnvisionParam("BinMsgDone.Typ"), "TRUE") == 0);    
#endif

     if (clearGate)
      {
        rtnstat = TRUE;
        break;                                                                // BINning complete in EIM, end loop with TRUE result
      }
      ms_sleep(LOOPWAIT);
      totalwait += LOOPWAIT;
    }
  }
  else
  {
    rtnstat = TRUE;
  }
  return rtnstat;
  
}



//----------------------------------------------------------------------------
// handleLoadTestProg gets called when the test program has started to load.
void handleLoadTestProg(const EVX_PROGRAM_STATE state, const char *text_msg)
{
  char  dt[DATETIME_BUF_SIZE];
  BuildDateTimeString(time(0), dt);
  if (CheckPatternLoad())
  {
    PrintBanner("SKIP PAT LOAD");
    sleep(10);  // Sleep 10s to let Load get started before trying this
    EVXA_ChkError(TesterObjects.Program->SetSkipPatternLoad(TRUE), "SetSkipPatternLoad");
    fprintf(stdout, "SkipPatternLoad state is now %d\n", TesterObjects.Program->GetSkipPatternLoad());
    EVXA_ChkError("Reading SkipPatternLoad state");
    
  }
  cout << dt << "  Loading " << text_msg << "... State: " << TesterObjects.statePtr->getProgramStateName(state) << "\n" << flush;
}


//----------------------------------------------------------------------------
// handleEndLoadTestProg is called when the test program has completed loading
// and the OnLoadFlow has executed.
void handleEndLoadTestProg(const EVX_PROGRAM_STATE state, const char *text_msg)
{
  char  dt[DATETIME_BUF_SIZE];
  BuildDateTimeString(time(0), dt);
  cout << dt << "  End Load Test Prog: " << text_msg << " State: " << TesterObjects.statePtr->getProgramStateName(state) <<  "\n" << flush;
  TesterObjects.TestProgramLoadComplete = TRUE;
}


//----------------------------------------------------------------------------
// handleSaveTestProg is called when the test program has started to be saved.
void handleSaveTestProg(const EVX_PROGRAM_STATE state, const char *text_msg)
{
  char  dt[DATETIME_BUF_SIZE];
  BuildDateTimeString(time(0), dt);
  cout << dt << "  Saving Test Prog: " << text_msg << " State: " << TesterObjects.statePtr->getProgramStateName(state) <<  "\n" << flush;
}


//----------------------------------------------------------------------------
// handleEndSaveTestProg is called when the test program has completed being 
// saved.
void handleEndSaveTestProg(const EVX_PROGRAM_STATE state, const char *text_msg)
{
  char  dt[DATETIME_BUF_SIZE];
  BuildDateTimeString(time(0), dt);
  cout << dt << "  End Save Test Prog: " << text_msg << " State: " << TesterObjects.statePtr->getProgramStateName(state) <<  "\n" << flush;
}


//----------------------------------------------------------------------------
// handleUnloadTestProg is called when the test program has started to be 
// unloaded.
void handleUnloadTestProg(const EVX_PROGRAM_STATE state, const char *text_msg)
{
  char  dt[DATETIME_BUF_SIZE];
  BuildDateTimeString(time(0), dt);
  IgnoreSignals();
  TesterObjects.TestProgramExternalUnloadInitiated = TRUE;
  cout << dt << "  Unloading Test Prog: " << text_msg << " State: " << TesterObjects.statePtr->getProgramStateName(state) <<  "\n" << flush;
  LogError("External Program Unload initiated: %s : State = %s", text_msg, TesterObjects.statePtr->getProgramStateName(state));
  WaitForChangeState(EVX_PROGRAM_UNLOADED, 65000);   // Wait 65 seconds for unload to complete
  DeleteAndExit(FAILURE_EXIT, "Remote Program End failed");
}


//----------------------------------------------------------------------------
// handleEndUnloadTestProg is called when the test program has completed unloading.
void handleEndUnloadTestProg(const EVX_PROGRAM_STATE state, const char *text_msg)
{
  char  dt[DATETIME_BUF_SIZE];
  BuildDateTimeString(time(0), dt);
  cout << dt << "  End Unload Test Prog: " << text_msg << " State: " << TesterObjects.statePtr->getProgramStateName(state) <<  "\n" << flush;
  TesterObjects.TestProgramLoadInitiated = FALSE;
  TesterObjects.TestProgramLoadComplete = FALSE;
  DeleteAndExit(REMOTE_EXIT, "Program End by remote");
}


//----------------------------------------------------------------------------
// handleStartTest is called when the test program has started execution.
void handleStartTest(const EVX_PROGRAM_STATE state, const char *text_msg)
{
  char  dt[DATETIME_BUF_SIZE];
  BuildDateTimeString(time(0), dt);
  TestInProgress = TRUE;
  TestInProgressTimer.start();
  switch (GetCurrentTIScreenType())
  {
    case RESCREEN_ALL:
    case RESCREEN_AFTER_LOT_CLOSE:  SPCUpdateHandlerChucksEnabled(StartOfLot); break;
    default: break;
  }
  NoTouchSPCRules->CheckFirstUnitTested();
  GetEIMTesterProfileEvents();
  if((resultsOn == 1) || (startTestOn == 1))
    cout << dt << "  Start Test: " << text_msg << " State: " << TesterObjects.statePtr->getProgramStateName(state) <<  "\n" << flush;
}


//----------------------------------------------------------------------------
// handleReset is called when the test program starts reset.
void handleReset(const EVX_PROGRAM_STATE state, const char *text_msg)
{
  char  dt[DATETIME_BUF_SIZE];
  BuildDateTimeString(time(0), dt);
  cout << dt << "  Reset Test Prog: " << text_msg << " State: " << TesterObjects.statePtr->getProgramStateName(state) <<  "\n" << flush;
}


//----------------------------------------------------------------------------
// handleEndOfReset is called when the test program completes reset.
void handleEndOfReset(const EVX_PROGRAM_STATE state, const char *text_msg)
{
  char  dt[DATETIME_BUF_SIZE];
  BuildDateTimeString(time(0), dt);
  cout << dt << "  End Reset Test Prog: " << text_msg << " State: " << TesterObjects.statePtr->getProgramStateName(state) <<  "\n" << flush;
}


//----------------------------------------------------------------------------
// handleChangeState is called for specific state changes such as pattern resolving.
// see evxa_core_state_notification.cxx for specif states that call this function.
void handleChangeState(const EVX_PROGRAM_STATE state, const char *text_msg)
{
  char  dt[DATETIME_BUF_SIZE];
  if ((state == EVX_PROGRAM_OPERATOR_CHANGE) || (state == EVX_PROGRAM_LOT_ID_CHANGE))
  {
    TesterObjects.OnLoadExecutionStarted = TRUE;
  }
  BuildDateTimeString(time(0), dt);
  if (!TestInProgress && !(state==EVX_PROGRAM_READY))
    cout << dt << "  Change State: " << text_msg << " State: " << TesterObjects.statePtr->getProgramStateName(state) <<  "\n" << flush;
}


//----------------------------------------------------------------------------
// handleProgramDataLoad is called for state changes related to loading program data
// such as PatternLoad, Calibration, Timing Resolve
void handleProgramDataLoad(const EVX_PROGRAM_STATE state, const char *text_msg)
{
  char  dt[DATETIME_BUF_SIZE];
  TesterObjects.OnLoadExecutionStarted = TRUE;
  BuildDateTimeString(time(0), dt);
  if ((state == EVX_PROGRAM_CALIBRATING_DONE) && (TILotType != EngineeringLot) && !TesterObjects.TestProgramLoadComplete)
  {
    if ((TesterObjects.Program->getNumberOfLoadedSites()-1) > 1)
    {
      sleep(2);                                          // Make sure TIHandler EIM is done with handler comm before doing any handler IO
      if (SiteConfigValues.handlercommlog) { HandlerSet("@HCL"); }    // Enable HandlerCommLog if in SiteConfig
      CurrHandler->HandlerSetSiteMapVerifyMode(SVCNUM);
    }
    cout << "\n\n\n\n\n\n\n\n OK TO LOAD PARTS TO HANDLER NOW\n\n\n\n\n\n";
    PrintBanner("OK TO LOAD");
    cout << "\n\n\n\n\n\n\n\n OK TO LOAD PARTS TO HANDLER NOW\n\n\n\n\n\n";
    CurrHandler->HandlerSetIntocontactor(TRUE);
  }
  if (!TestInProgress && !(state==EVX_PROGRAM_READY))
    cout << dt << "  Change LoadState: " << text_msg << " State: " << TesterObjects.statePtr->getProgramStateName(state) <<  "\n" << flush;
}


//----------------------------------------------------------------------------
// handleUserChangeState is called when a user defined state occured.
void handleUserChangeState(const EVX_PROGRAM_STATE state, const char *text_msg)
{
  char  dt[DATETIME_BUF_SIZE];
  BuildDateTimeString(time(0), dt);
  cout << dt << "  User State: " << text_msg << " State: " << TesterObjects.statePtr->getProgramStateName(state) <<  "\n" << flush;
}


//----------------------------------------------------------------------------
// handleChangeDlog is called when the dlog state of a program is changed.
void handleChangeDlog(const EVX_DLOG_STATE state, const char *text_msg)
{
  char  dt[DATETIME_BUF_SIZE];
  BuildDateTimeString(time(0), dt);
  cout << dt << "  Change Dlog: " << text_msg << " State: " << state <<  "\n" << flush;
}


//----------------------------------------------------------------------------
// handleEndOfTest is called when the test program completes execution.
// The bin results are available from this entry point.
// array_size is always 1 greater than number of sites.
void handleEndOfTest(const int array_size, int site[], int serial[], int swbin[], int hwbin[], int pass[])
{
  int tdcodestat;

  startTestOn = 0;                         //turn off the start test flag.
  TestInProgress = FALSE;
  //agilligan - UNISON - Temp fix, buffer too small for 16 site data, change to per site query later.
  //char outbuf[DATA_REC_BUF_SIZE] = {'\0'}; //Make sure it's same size as TIHandler.hxx DATA_REC_BUF_SIZE
  char outbuf[DATA_REC_BUF_SIZE*64] = {'\0'}; //Make sure it's same size as TIHandler.hxx DATA_REC_BUF_SIZE
  char *unittimes;
  int ii;

  char DateTime[DATETIME_BUF_SIZE];
  char softbinname[256];
  BuildDateTimeString(time(0), DateTime);
  CurrHandler->SetCurrentUnitData(array_size, serial, site, hwbin);  // Saves the serial number, site number and bin of highest sernum unit

  WaitForEIMBinning();
  tdcodestat= ReadAndCheckTestWareDataCheck();
  if (tdcodestat== 0)
  {
    for ( ii=1; ii<1000; ii++)
    {
      HandlerQuery("@EOU", outbuf, sizeof(outbuf));
      if (!strstr(outbuf, "EOU NOT READY"))
        break;
      us_sleep(100);
    }
    if (ii > 5) 
    {
      LogError("EOU NOT READY until try = %d", ii);
    }
    if (strstr(outbuf, "REINSERTING ALL UNITS.") != NULL) { cout << outbuf <<  "\n"; }
    else
    {
      if (strstr(outbuf, "MANUAL START TEST") != NULL)
      {
        ManualStart = TRUE;
        for (int actsites = 1; actsites < array_size; actsites++)          // LOG RESULTS FOR MANUAL START TEST
        {
          if (serial[actsites] > 0)
          {
            fprintf(stdout, "%s : TestUTT#=%5d. Bin=  BIN%02d. Data bin= %8d %20s.\n", DateTime, serial[actsites], hwbin[actsites], swbin[actsites], outbuf);
          }
        }
      }
      // agilligan - UNISON - Added this else to handle sites >= 16. The size of outbuf becomes > 1024
      else if (strstr(outbuf, "EOU PER SITE") != NULL) {
          ManualStart = FALSE;
          char buf[256];

          for (int actsites = 1; actsites < array_size; actsites++)
          {
            if (serial[actsites] > 0)
            {
              sprintf(buf, "@EOUS %d", actsites);
              outbuf[0] = '\0';
              HandlerQuery(buf, outbuf, sizeof(outbuf));

              unittimes = outbuf;
              GetSoftBinName(swbin[actsites], softbinname);
              fprintf(stdout, "%s : UTT#=%5d Site=%2d Bin= BIN%02d DataBin= %20.20s Type= %10.10s Avg BIN%02d %s\n", DateTime, 
                              serial[actsites], actsites, hwbin[actsites], softbinname, TITestType, hwbin[actsites], 
                              unittimes == NULL ? "" : unittimes);
            }
          }
          RunTimeSPCRuleCheck();
          HandlerQuery("@EOUS ", outbuf, sizeof(outbuf));

      }
      else if (strlen(outbuf) > 0) // Compatability mode
      {
        ManualStart = FALSE;
        for (int actsites = 1; actsites < array_size; actsites++)
        {
          if (serial[actsites] > 0)
          {
            unittimes = strtok(outbuf, "\n");
            GetSoftBinName(swbin[actsites], softbinname);
            fprintf(stdout, "%s : UTT#=%5d Site=%2d Bin= BIN%02d DataBin= %20.20s Type= %10.10s Avg BIN%02d %s\n", DateTime, 
                            serial[actsites], actsites, hwbin[actsites], softbinname, TITestType, hwbin[actsites], 
                            unittimes == NULL ? "" : unittimes);
          }
        }
        RunTimeSPCRuleCheck();
      }
      else
      {
        ManualStart = FALSE;
        for (int actsites = 1; actsites < array_size; actsites++)
        {
          if (serial[actsites] > 0)
          {
            fprintf(stdout, "%s : TestUTT#=%5d. Bin=  BIN%02d. Data bin= %8d.\n", DateTime, serial[actsites], hwbin[actsites], swbin[actsites]);
            LogError(": TestUTT#=%5d. Bin=  BIN%02d. Data bin= %8d.\n", serial[actsites], hwbin[actsites], swbin[actsites]);
          }
        }
      }
      GetEIMTesterProfileEvents();                                  // Get any OEE events ready to be logged
      SPCRulesMidLot(serial[array_size-1], (array_size-1));             // Serial number of highest site unit; max site tested
    }
  }
  else
  {
    for (int actsites = 1; actsites < array_size; actsites++)
    {
      fprintf(stdout, "%s : TestUTT#=%5d. Bin=  BIN%02d. Data bin= %8d. Tdcode ERROR STATE!\n", DateTime, serial[actsites], hwbin[actsites], swbin[actsites]);
      LogError("Returned from ReadAndCheckTestWareDataCheck() with %d", tdcodestat);
    }
  }
  SPCSiteMapCheck(serial, (array_size-1), swbin, hwbin, pass, TRUE);
  CTCS_Check();
  HandlerSet("@DETW");                                                 // Enable EIM to start processing on "CE" timeouts
}



//----------------------------------------------------------------------------
// handleEvxioMessage is called when there is data on an IO Stream this application
// is interested in.  
void handleEvxioMessage(int responseNeeded, int responseAquired, const char *evxio_msg)
{
  if(evxio_msg != NULL)
    cout << evxio_msg << "\n";
  
  if(responseNeeded == 1)
    evxioResponseFlag = 1;
  
  if(responseAquired == 1)
    evxioResponseFlag = 0;
}



//----------------------------------------------------------------------------
// handleTcBooting is called when the tester has started booting
//   
void handleTcBooting()
{
  char  dt[DATETIME_BUF_SIZE];
  BuildDateTimeString(time(0), dt);
  cout << "TC Booting\n";
}



//----------------------------------------------------------------------------
// handleRestartTester is called whenever a restart_tester function is called
//   
void handleRestartTester()
{
  char  dt[DATETIME_BUF_SIZE];
  BuildDateTimeString(time(0), dt);
  cout << dt << "Detected restart_tester. Program will exit.\n";
  LogError("restart_tester Unload initiated");
  WaitForChangeState(EVX_PROGRAM_UNLOADED, 65000);   // Wait 65 seconds for unload to complete
  DeleteAndExit(FAILURE_EXIT, "restart_tester Exit failed");
}



//----------------------------------------------------------------------------
// handleTesterReady is called when the tester is ready for use
//   
void handleTesterReady()
{
  char  dt[DATETIME_BUF_SIZE];
  BuildDateTimeString(time(0), dt);
  cout << dt << "Tester ready for use\n";
}


//-----------------------------------------------------------------------------
// handleLoadCont is called when load continue notifies come
//
void handleLoadCont(const EVX_PROGRAM_STATE state, const char *text_msg)
{
  char  dt[DATETIME_BUF_SIZE];
  BuildDateTimeString(time(0), dt);
  char   outmsg[200]; 
  char * tmpoutmsg;
  if(text_msg != NULL)
  {
    cout << dt << "  Loading Program: " << text_msg << " State: " << TesterObjects.statePtr->getProgramStateName(state) << "\n" << flush;
    memset(outmsg,0x00,sizeof(outmsg));
    strncpy(outmsg,text_msg,sizeof(outmsg)-1); 
    tmpoutmsg = strtok(outmsg,";");
    if ((tmpoutmsg != NULL)  && (atoi(tmpoutmsg) == 100))
    {
      TesterObjects.TestProgramLoad100Percent = TRUE;
    }
  }
  else
    cout << dt << "  Loading Program: " << " text_msg is NULL\n" << flush;
}


//-----------------------------------------------------------------------------
// handleOnDemandCont is called when on demand conte notifies come
//
void handleOnDemandCont(const EVX_PROGRAM_STATE state, const char *text_msg)
{
  char  dt[DATETIME_BUF_SIZE];
  BuildDateTimeString(time(0), dt);
  if(text_msg != NULL)
    cout << dt << "  ON_LOAD_CONT: " << text_msg << " State: " << TesterObjects.statePtr->getProgramStateName(state) << "\n" << flush;
  else
    cout << dt << "  ON_LOAD_CONT: " << " text_msg is NULL\n" << flush;
}


//-----------------------------------------------------------------------------
// handleOnLoadCont is called when on load continue notifies come
//
void handleOnLoadCont(const EVX_PROGRAM_STATE state, const char *text_msg)
{
  char  dt[DATETIME_BUF_SIZE];
  TesterObjects.OnLoadExecutionStarted = TRUE;
  BuildDateTimeString(time(0), dt);
  if(text_msg != NULL)
    cout << dt << "  ON_LOAD_CONT: " << text_msg << " State: " << TesterObjects.statePtr->getProgramStateName(state) << "\n" << flush;
  else
    cout << dt << "  ON_LOAD_CONT: " << " text_msg is NULL\n" << flush;
}


//-----------------------------------------------------------------------------
// handleSaveCont is called when save continue notifies come
//
void handleSaveCont(const EVX_PROGRAM_STATE state, const char *text_msg)
{
  char  dt[DATETIME_BUF_SIZE];
  BuildDateTimeString(time(0), dt);
  if(text_msg != NULL)
    cout << dt << "  SAVE_CONT: "  << text_msg << " State: " << TesterObjects.statePtr->getProgramStateName(state) <<  "\n" << flush;
  else
    cout << dt << "  SAVE_CONT: " << " text_msg is NULL\n" << flush;
  SPCIllegalEntryPoint(text_msg);
}
 

//-----------------------------------------------------------------------------
// handleOverlayCont is called when overlay continue notifies come
//
void handleOverlayCont(const EVX_PROGRAM_STATE state, const char *text_msg)
{
  char  dt[DATETIME_BUF_SIZE];
  BuildDateTimeString(time(0), dt);
  if(text_msg != NULL)
    cout << dt << "  OVERLAY_CONT: " << text_msg << " State: " << TesterObjects.statePtr->getProgramStateName(state) <<  "\n" << flush;
  else
    cout << dt << "  OVERLAY_CONT: " << " text_msg is NULL\n" << flush;
  SPCIllegalEntryPoint(text_msg);

}

//-----------------------------------------------------------------------------
// handlePowerFault is called when Power Fault notifications come
//
void handlePowerFault(const EVX_PROGRAM_STATE state, const char *text_msg)
{
  char  dt[DATETIME_BUF_SIZE];
  char  faultstr[DFLT_BUF_SIZE];
  char statename[DFLT_BUF_SIZE];
  memset(statename,0x00,sizeof(statename));
  strncpy(statename, TesterObjects.statePtr->getProgramStateName(state) ? TesterObjects.statePtr->getProgramStateName(state) : "NoState",sizeof(statename)-1);
  BuildDateTimeString(time(0), dt);
  sprintf(faultstr, "POWER FAULT: %s : %s", text_msg, statename);
  cout << dt << " " << faultstr << "\n" << flush;
  LogError(faultstr);
  if (strstr(text_msg, "SA_PWR_TOGGLED") != NULL)
  {
    TesterProfile(faultstr,  ERROR_TRAP_BEGIN);
    TesterProfileDateTime(faultstr, ERROR_TRAP_END, time(0));     // Log immediately
  }
  else if (strstr(text_msg, "SA_SWITCH_OFF") != NULL)
  {
    cout << "\n\n\n ATTEMPT TO TEST WITH SOCKET ADAPTER SWITCH TURNED OFF \n";
    cout << "EXITING PROGRAM NOW\n\n\n\n\n";
    TesterProfile(faultstr,  ERROR_TRAP_BEGIN);
    TesterProfileDateTime(faultstr, ERROR_TRAP_END, time(0));     // Log immediately
    DeleteAndExit(FAILURE_EXIT, faultstr);
  }
  else
  {
    TesterProfile(faultstr,  PROGRAM_CRASH_BEGIN);
    TesterProfileDateTime(faultstr, PROGRAM_CRASH_END, time(0));     // Log immediately
    DeleteAndExit(FAILURE_EXIT, faultstr);
  }

}

//-----------------------------------------------------------------------------
// handleEvtcDisconnected is called when evtc releases tester for some reasons
//
void handleEvtcDisconnected()
{
  char  dt[DATETIME_BUF_SIZE];
  BuildDateTimeString(time(0), dt);
  cout << dt << "  evtc FAULT\n" << flush;
  LogError("EVTC FAULT");
  TesterProfile("EVTC FAULT", PROGRAM_CRASH_BEGIN);
  TesterProfile("EVTC FAULT", PROGRAM_CRASH_END);
  DeleteAndExit(FAILURE_EXIT, "EVTC DISCONNECT");
}

//-----------------------------------------------------------------------------
// handleAlarm is called when evtc releases tester for some reasons
//
void handleAlarm(const EVX_ALARM_STATE alarm_state, const ALARM_TYPE alarm_type,
                  const long time_occurred, const char *descr)
{
  char  dt[DATETIME_BUF_SIZE];
  char  alarmstr[DFLT_BUF_SIZE];
  BuildDateTimeString(time(0), dt);
  sprintf(alarmstr, "ALARM: %d : %s : %s",  alarm_state, descr ? descr : "No Description", get_alarm_description(alarm_type));
  if (TILotType == EngineeringLot) { cout << dt << " " << alarmstr << "\n" << flush; }
  LogError(alarmstr);
//  TesterProfile(alarmstr, ERROR_TRAP_BEGIN);
//  TesterProfileDateTime(alarmstr, ERROR_TRAP_END, time(0)); // Do not wait, log immediately
//  DeleteAndExit(FAILURE_EXIT, alarmstr);
}

