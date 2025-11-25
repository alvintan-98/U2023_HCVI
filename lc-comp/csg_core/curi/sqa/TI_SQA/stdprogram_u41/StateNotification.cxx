

 
/***********************************************************************
                        SCCS    INFO                                 
 
        MODULE          : StateNotification.cxx                
        VERSION NO.     : 1.13
        FILE CREATED    : 11/29/12 14:31:30
        PREVIOUS DELTA  : 04/01/07 21:22:45
        SCCS FILE       : /test/dohmart/ltx_stdprogram/SCCS/s.StateNotification.cxx
        copyright          Texas Instruments, Inc.
 
 ***********************************************************************/

/***********************************************************************/
/***                    TI Standard Program Template                 ***/
/***                                                                 ***/
/***                    File Name:  StateNotification.cxx            ***/
/***                                                                 ***/
/***                                                                 ***/
/***      Revision History:                                          ***/
/***        1.1     10/13/00    First releae of StateNotification    ***/
/***        1.2     10/13/00    Fix release-related compile errors   ***/
/***        1.3     11/15/00    Chg ProgramRunDone to programRunDone ***/
/***   dvo  1.4     11/17/01    Added HandleChangeState to default   ***/
/***   msh  1.5     11/26/03    Fix unused variable warning.         ***/
/***                            Change handleEvxioMessage evxio_msg  ***/
/***                            arg to const.                        ***/
/***                            Change BasicEvxioStreamClient::      ***/
/***                            EvxioMessage evxio_msg arg to const. ***/
/***  dvo   1.6     02/24/04    Reformat switch/case for readability ***/
/***  dvo   1.7     02/25/04    Remove default switch fprintf        ***/
/***  dvo   1.8     05/01/04    Save CurrentEVXProgramState          ***/
/***  dvo   1.9     10/15/04    Add restartTester detection; Add new ***/
/***                            handleProgramLoadData to separate    ***/
/***                            OnLoadFlow events from the general   ***/
/***                            ChangeState events to support the new***/
/***                            capability to detect and exit clean  ***/
/***                            when the program load fails          ***/
/***  dvo   1.10    10/24/04    Remove EVX_PROGRAM_BEGIN_CALIBRATION ***/
/***                            for R11 compatibility                ***/
/***  dvo   1.11    10/25/04    Put EVX_PROGRAM_BEGIN_CALIBRATION    ***/
/***                            back for R12 releases                ***/
/***  dvo   1.12    03/28/07    Add exit for Power Faults and log to ***/
/***                            Tester Profile                       ***/
/***  dvo   1.13    03/01/07    Add evtcDisconnected and alarmChange ***/
/***                            to call handleEvtcDisconnected and   ***/
/***                            handleAlarm to put RunTimeErrorsin   ***/
/***                            testerprofile and ErrorLog           ***/
/***                                                                 ***/
/***********************************************************************/

//////////////////////////////////////////////////////////////////////
//             Copyright 1999, LTX Corporation, Westwood, MA
//
// 
// evxa_basic_state_notification.cxx  --  This program will demonstrate the basic
//                     features of the EVXA library, performing
//                     useful operations using the different classes
//                     that are provided in the library.
//
//
//
//  This file has all the Notification functions defined.  Each Notification
//  function calls a handle function hwere the user action can be coded.
//  Code the user function in the handle routines located in evxa_basic_entry_points.cxx.
//
//  Revision History:
//
//  99-05-11  Jim Panopulos  Created
//////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <EVXASupport.hxx>



//---- External Functions -----------------------------------------------------
extern void handleLoadTestProg(const EVX_PROGRAM_STATE state, const char *text_msg);
extern void handleEndLoadTestProg(const EVX_PROGRAM_STATE state, const char *text_msg);
extern void handleSaveTestProg(const EVX_PROGRAM_STATE state, const char *text_msg);
extern void handleEndSaveTestProg(const EVX_PROGRAM_STATE state, const char *text_msg);
extern void handleUnloadTestProg(const EVX_PROGRAM_STATE state, const char *text_msg);
extern void handleEndUnloadTestProg(const EVX_PROGRAM_STATE state, const char *text_msg);
extern void handleStartTest(const EVX_PROGRAM_STATE state, const char *text_msg);
extern void handleReset(const EVX_PROGRAM_STATE state, const char *text_msg);
extern void handleEndOfReset(const EVX_PROGRAM_STATE state, const char *text_msg);
extern void handleChangeState(const EVX_PROGRAM_STATE state, const char *text_msg);
extern void handleProgramDataLoad(const EVX_PROGRAM_STATE state, const char *text_msg);
extern void handleUserChangeState(const EVX_PROGRAM_STATE state, const char *text_msg);
extern void handleChangeDlog(const EVX_DLOG_STATE state, const char *text_msg);
extern void handleEndOfTest(const int array_size,int site[],int serial[],int swbin[],int hwbin[],int pass[]);
extern void handleTcBooting();
extern void handleRestartTester();
extern void handleTesterReady();
extern void handleEvxioMessage(int responseNeeded, int responseAquired, const char *evxio_msg);
extern void handleLoadCont(const EVX_PROGRAM_STATE state, const char *text_msg);
extern void handleOnDemandCont(const EVX_PROGRAM_STATE state, const char *text_msg);
extern void handleOnLoadCont(const EVX_PROGRAM_STATE state, const char *text_msg);
extern void handleSaveCont(const EVX_PROGRAM_STATE state, const char *text_msg);
extern void handleOverlayCont(const EVX_PROGRAM_STATE state, const char *text_msg);
extern void handlePowerFault(const EVX_PROGRAM_STATE state, const char *text_msg);
extern void handleEvtcDisconnected();
extern void handleAlarm(const EVX_ALARM_STATE alarm_state, const ALARM_TYPE alarm_type,
                        const long time_occurred, const char *descr);



EVX_PROGRAM_STATE CurrentEVXProgramState;

/*************************************************************************************** 
***************************************************************************************/ 
void BasicStateNotification::programChange(const EVX_PROGRAM_STATE state, const char *text_msg) 
{ 
  CurrentEVXProgramState = state;
  
  switch (state) { 
    case EVX_PROGRAM_LOADING:        handleLoadTestProg(state, text_msg);            break; 
    case EVX_PROGRAM_LOADED:         handleEndLoadTestProg(state, text_msg);         break; 
    case EVX_PROGRAM_SAVING:         handleSaveTestProg(state, text_msg);            break; 
    case EVX_PROGRAM_SAVED:          handleEndSaveTestProg(state, text_msg);         break; 
    case EVX_PROGRAM_UNLOADING:      handleUnloadTestProg(state, text_msg);          break; 
    case EVX_PROGRAM_UNLOADED:       handleEndUnloadTestProg(state, text_msg);       break; 
    case EVX_PROGRAM_START:          handleStartTest(state, text_msg);               break; 
    case EVX_PROGRAM_RESET:          handleReset(state, text_msg);                   break; 
    case EVX_PROGRAM_RESET_DONE:     handleEndOfReset(state, text_msg);              break; 
    case EVX_PROGRAM_BEGIN_CALIBRATION:
    case EVX_PROGRAM_CALIBRATING:
    case EVX_PROGRAM_CALIBRATING_DONE:
    case EVX_PROGRAM_PATLOADING: 
    case EVX_PROGRAM_CALFILE_LOAD: 
    case EVX_PROGRAM_RESOLVING:      handleProgramDataLoad(state, text_msg);         break;
    case EVX_PROGRAM_READY:
    case EVX_PROGRAM_RUNNING:        handleChangeState(state, text_msg);             break; 
    case EVX_USER_DEFINED:           handleUserChangeState(state, text_msg);         break; 
    case EVX_ENVISION_DLOG_CHANGE:   handleChangeDlog(MAX_EVX_DLOG_STATE, text_msg); break; 
    case EVX_PROGRAM_LOAD_CONT:      handleLoadCont(state, text_msg);                break;
    case EVX_PROGRAM_ON_DEMAND_CONT: handleOnDemandCont(state, text_msg);            break;
    case EVX_PROGRAM_ON_LOAD_CONT:   handleOnLoadCont(state, text_msg);              break;
    case EVX_PROGRAM_SAVE_CONT:      handleSaveCont(state, text_msg);                break;
    case EVX_PROGRAM_OVERLAY_CONT:   handleOverlayCont(state, text_msg);             break;
    case EVX_POWER_FAULT:            handlePowerFault(state, text_msg);              break;
    default:                         handleChangeState(state, text_msg);             break; 
  }  // end switch 
} 
  

/*************************************************************************************** 
***************************************************************************************/ 
void BasicStateNotification::programRunDone(const int array_size, int site[], int serial[], int sw_bin[],
                                int hw_bin[], int pass[], unsigned long /*dsp_status*/)
{ 
//fprintf(stdout, "Calling handleEndOfTest\n");
  handleEndOfTest(array_size, site, serial, sw_bin, hw_bin, pass);
//fprintf(stdout, "Returned from handleEndOfTest\n");
 
  //delete the arguments
  if(site != NULL) {
    delete []site;
    site = NULL;
  }
  if(serial != NULL) {
    delete []serial;
    serial = NULL;
  }
  if(hw_bin != NULL) {
    delete []hw_bin;
    hw_bin = NULL;
  }
  if(sw_bin != NULL) {
    delete []sw_bin;
    sw_bin = NULL;
  }
  if(pass != NULL) {
    delete []pass;
    pass = NULL;
  }
} 
  


/*************************************************************************************** 
***************************************************************************************/ 
void BasicStateNotification::dlogChange(const EVX_DLOG_STATE state)
{
  handleChangeDlog(state, "dlogChange Notification");
}


/*************************************************************************************
*************************************************************************************/
void BasicStateNotification::tcBooting(void)
{
  handleTcBooting();
}


/*************************************************************************************
*************************************************************************************/
void BasicStateNotification::restartTester(void)
{
  handleRestartTester();
}


/*************************************************************************************
*************************************************************************************/
void BasicStateNotification::testerReady(void)
{
  handleTesterReady();
}

/*************************************************************************************
*************************************************************************************/
void BasicStateNotification::evtcDisconnected(void)
{
  handleEvtcDisconnected();
}

/*************************************************************************************
*************************************************************************************/
void BasicStateNotification::alarmChange(const EVX_ALARM_STATE alarm_state, const ALARM_TYPE alarm_type,
                             const long time_occurred, const char *description)
{
  handleAlarm(alarm_state, alarm_type, time_occurred, description);
}



/**************************************************************************************
***************************************************************************************/
void BasicEvxioStreamClient::EvxioMessage(int responseNeeded, int responseAquired, const char *evxio_msg)
{
  handleEvxioMessage(responseNeeded, responseAquired, evxio_msg);
}

