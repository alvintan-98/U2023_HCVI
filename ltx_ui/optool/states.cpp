//------------------------------------------------------------------------------
// History:
//  Dates       Comments
// -------- --- ----------------------------------------------------------------
// 08-28-02  phu   LTXun22982: added delay between loops
// 07-26-02  duan  LTXun22233: reset EvxBrkp for EVX_PROGRAM_READY
// 04-15-02  ming  LTXun18103: Removed calls to start the default dataviewer
//                   from testerReady notification.
// 10-02-01  phu   LTXun17975: disable Start button when program is at enV brkpt.
// 07-05-01  phu   fixed LTXun16860: modified OptoolStateNotification::programChange
//                 so the optool now shows hourglass and progress feedbacks during
//                 loading an overlay program.
// 07-11-00  yux   set in_resetting to be False after get restart_tester
//                 notification in order to update state in case reset fails;
//                 added display_program_state after get RESET_DONE notification
//                 in case states changed after reset
// 06-25-00  yux   Added more meaningful info message while at reset
// 05-04-00  stp   Added set_fast_binning_bts for expression notification
// 04-25-00  yux   Added CadBrkp and EvxBrkp to tell if it's at a Cadence/enVision
//                 program break point
// 04-13-00  alam  Added backup reconnect mechanism
// 02-22-00  alam  Fixed LTXun09476: only update cadence dlog info if not in
//                 the diags
// 11-02-99  alam  Added support for cadence/envision breakpoints
// 10-01-99  alam  LTXun06792: optool hangs on loop count 1000+. Loop count is
//                 not correct for loop count 2+.
// 03-05-99  alam  Added dlog state notifications
// 02-23-99  alam  Added reconnection mechanism
// 10-01-98  JT    Call routine runAfterLoad, unloadAfterRun, and exitAfterUnload
//                 to run test program immediately after load, to unload test
//                 program immediately after one run and to exit after unload has
//                 finished respectively at the appropriate time.
// 11-18-98  JT    When tester is ready, call dash_loadnew_dash_diags() since
//                 program may not load yet (due to tester not ready).  Now it is
//                 so load it.
//------------------------------------------------------------------------------

#include <stdio.h>
#include <sys/stat.h>
#include <strings.h>
#include <time.h>

#include "evxa/StateNotification.hxx"
#include <mtplib/mtp_client.hxx>

#include <diagnostics.hxx>
#include <info.hxx>
#include <optool.hxx>
#include "classlib/hstring.hxx"
#include "ss_streams_classes.hxx"
#include <object.hxx>
#include <program.hxx>
#include <states.hxx>
#include <engr_prod.hxx>
#include <SwTestObject.hxx>

#include <sys/ioctl.h>
#include <iostream>

using namespace std;
extern void exit_and_restart_in_release(const std::string& version, const std::string& buildNumber);
unsigned int reconnect_interval = 500;

XtIntervalId reconnectNotificationTO = (XtIntervalId)0;
XtIntervalId reconnectNicifTO = (XtIntervalId)0;
XtInputId notificationInputId = (XtInputId)0;
extern Boolean reconnect_successful;
extern XtIntervalId reconnectNotificationBackupTO;
extern Load_Status load_status;
extern Boolean program_running;
extern char fail_limit_value[MAX_INPUT];
extern char max_line_value[MAX_INPUT];
extern Boolean rerun_calibration; // defined in testhead.cxx
Boolean EvxBrkp = False;  //EVX break point
Boolean in_resetting = False;
Boolean RunFailedFlag = False;  // is True if any of pass[] is 0
static Boolean first_connection = True;
static bool programSaved = false;
static bool update_objects_needed = false;

// SPR LTXun11590 [dls]
Boolean savedProgramFileisempty = False;
// end SPR LTXun11590 [dls]
extern const char *SessionBrkMsg; //126655

// Table of Contents
static void state_notification_proc(XtPointer, int* sock_id, XtInputId*);
void reconnect_notification(void);
static void reconnect_nicif(void);
void update_session_state( EVX_SESSION_TYPE sessiontype ); // 125788
void update_datalog_setup();  // in ss_datalog.cpp 148615  VG

void finish_program_load()
{
    set_diag_opvars();
    //program_loading = False;
    load_status = Loaded;
    EvxBrkp = False;
    //declare program running to be false, since it's idle after program loaded done!
    program_running = False;
    
    reconnect_nicif();
    register_objects();
    if (!need_to_update_front_panel)
        need_to_update_front_panel = True;
    display_testhead_connection(TesterReady);
    display_program_state("");
    program_loaded();  /* LTXun03099 */
    set_diag_status(DiagLoadDone);
    runAfterLoad(); // -run
    strcpy(lot_user, program->getLotInformation(EVX_LotUser));
    updateLotUserItems(True);
}

class OptoolStateNotification : public StateNotification
{
  private:

    Boolean StopOnFail;  // Toggle button on loop control dialog
    Boolean CadBrkp; //see if Cadence break point met

  public:


    OptoolStateNotification(const TestheadConnection &thc) :
      StateNotification(thc){ CadBrkp = False; StopOnFail = False;}

    void programChange(const EVX_PROGRAM_STATE state, const char* text_msg);

    void programRunDone(const int array_size, int site[], int dnum[], int sw_bin[],
                            int hw_bin[], int pass[], unsigned int dsp_status)
        {
            RunFailedFlag = False;   // is True if any of pass[] is 0
            program_running = False;
            PrintTimeMessage("OptoolStateNotification::programRunDone(): pid=%s\n"
                             "                         "
                             "num=%d\n",
                             pid_string, array_size-1);
            for (int i = 1; i < array_size; ++i)
            {
                PrintTimeMessage(" site[%d]=%d, dnum[%d]=%d, sw_bin[%d]=%d,\n"
                                 "                         "
                                 "hw_bin[%d]=%d, pass[%d]=%d, dsp_status=%d\n",
                                 i, site[i], i, dnum[i], i, sw_bin[i], i,
                                 hw_bin[i], i, pass[i], dsp_status);

                if (!pass[i] && StopOnFail)  // Stop on first fail,in  Loop control
                {
                    RunFailedFlag = True;
                    if (!in_resetting)
                      {
                        info_message(" Run Failed for site %d ",i);
                        loop_message("Stopped! Failure found...");                 
                      }
                    break;
                }
            }
            if (RunFailedFlag)
            {
                tp_looping_next_run_pass = 0;
            }
            else
            {
                device_number = dnum[array_size-1];
                if (tp_looping_next_run_pass == 0)
                    tp_looping_next_run_pass = 1;  //upon next programReady,
                //next run can start
                display_testhead_connection(ProgramRunDone);
                if (!in_resetting)
                    info_message("");
                if (CadBrkp)    uic->setSensitivity("cad_bkpt", True); 
                CadBrkp = False;
                EvxBrkp = False;
                uic->setSensitivity("prog_notrun", True);
                disableOverlay();
                disableSaveAs();
            }

            // Reclaim any unused memory.
            if (site)
                delete [] site;
            if (dnum)
                delete [] dnum;
            if (sw_bin)
                delete [] sw_bin;
            if (hw_bin)
                delete [] hw_bin;
            if (pass)
                delete [] pass;
            unloadAfterRun(); // -release and -exit
            set_diag_status(DiagRunDone);
            turn_off_non_session_tools(); // internally checks unison mode
        }

    void tcBooting(void)
        {
            PrintTimeMessage("OptoolStateNotification::tcBooting(): pid=%s\n",
                             pid_string);
            display_testhead_connection(TesterBooting);
            set_diag_status(DiagRebooting);
            info_message("Waiting for tester to be ready ...");
        }

    void testerReady(void)
        {
            PrintTimeMessage("OptoolStateNotification::testerReady(): pid=%s\n",
                             pid_string);
            need_to_update_front_panel = True;            

            clear_off_status_areas();
            update_tester_ready_status();
            if(tester_ready)
              {
        // In SEMI terms, this state is known as Tester Idle
                display_testhead_connection(TesterIdle);
                info_message("");    
              }

            dash_loadnew_dash_diags(NULL); // JT 11-18-98
            set_diag_status(DiagTesterReady);
        //update the operation mode
            testhead->setOperationMode((selected_user_mode == ProductionUserMode) ?
                       EVX_PRODUCTION_MODE : EVX_ENGINEERING_MODE);
        }

    void expressionChange(const char *expr_obj_name, const char *expr_name,
                          const char *expr_value, int site)
        {
            update_objects_needed = false; 	// if we got here, the register objects is correct
            PrintTimeMessage("OptoolStateNotification::expressionChange():\n"
                             "                          pid=%s\n"
                             "                          expr_obj_name = %s\n"
                             "                          expr_name = %s\n"
                             "                          expr_value = %s\n"
                             "                          site = %d\n",
                             pid_string, expr_obj_name ? expr_obj_name : "", expr_name ? expr_name : "",
                             expr_value ? expr_value : "", site);

            // Optool only needs to know TestProgData's expressions 
            if (expr_obj_name && strcmp(expr_obj_name, "TestProgData") == 0)
            {
                // expr_name is an extended name in this format:<object_name>.<expr_name>
                if (expr_name && expr_value)
                {
                    if (strcmp(expr_name, "TestProgData.Device") == 0)
                    {   
                        uic->setStatusArea("DeviceNumber", expr_value); // note: badly named
                    }
                    else if (strcmp(expr_name, "TestProgData.ActiveFlowName") == 0)
                    {   update_object_status(EVX_ActiveFlow, expr_value);
                        uic->setStatusArea("Flow", expr_value);
                    }
                    else if (strcmp(expr_name, "TestProgData.ActiveBinMapName") == 0)
                    {   update_object_status(EVX_ActiveBinmap, expr_value);
                        uic->setStatusArea("BinMap", expr_value);
                    }
                    else if (strcmp(expr_name, "TestProgData.ActiveLoadBrdName") == 0)
                    {   update_object_status(EVX_ActiveAdapter, expr_value);  
                        uic->setStatusArea("AdapterBoard", expr_value);
                    }
                }
            }
        }


    void alarmChange(const EVX_ALARM_STATE state, const ALARM_TYPE type, const time_t time, const char *description)
    {
    static char buf[30];
    static ALARM_LEVEL alarmLevel;

    alarmLevel = get_alarm_level(type);
        tm t;
        strftime(buf, sizeof(buf), "%m/%d/%Y %T", localtime_r(&time, &t));

        switch (state)
        {
          case EVX_ALARM_SET:
            PrintTimeMessage("OptoolStateNotification::alarmChange(): pid=%s\n"
                             "\t\t\tAlarm state = %d (EVX_ALARM_SET)\n"
                             "\t\t\tAlarm level = %d (%s)\n"
                             "\t\t\tAlarm ID/Type = %d (%s)\n"
                             "\t\t\tTime of occurence: %s\n"
                             "\t\t\tComment: %s\n",
                             pid_string, EVX_ALARM_SET, alarmLevel, get_alarm_level_description(alarmLevel),
                             type, get_alarm_description(type), buf, description ? description : "");
            if (cur_tester_state != TesterAlarmPaused) // multiple alarms in a series?
            {
                prev_tester_state = cur_tester_state;
                tester_info_message(TesterAlarmPaused); // this call will update the cur_tester_state
            }
            break;

          case EVX_ALARM_CLEAR:
            PrintTimeMessage("OptoolStateNotification::alarmChange(): pid=%s\n"
                             "\t\t\tAlarm state = %d (EVX_ALARM_CLEAR)\n"
                             "\t\t\tAlarm level = %d (%s)\n"
                             "\t\t\tAlarm ID/Type = %d (%s)\n"
                             "\t\t\tTime of occurence: %s\n"
                             "\t\t\tComment: %s\n",
                             pid_string, EVX_ALARM_CLEAR, alarmLevel, get_alarm_level_description(alarmLevel),
                             type, get_alarm_description(type), buf, description ? description : "");
            
            if (cur_tester_state == TesterAlarmPaused)  // tester state suddently changed during alarm pause?
            {
                tester_info_message(prev_tester_state); // this call will update the cur_tester_state
                prev_tester_state = TesterAlarmPaused;
            }
            break;

          default:
            PrintTimeMessage("OptoolStateNotification::alarmChange(): pid=%s, state=%d\n",
                             pid_string, state);
        }
    }

    void testerStateChange(const EVX_TESTER_STATE state)
    {
        switch (state)
        {
          case EVX_TESTER_PAUSED:
            PrintTimeMessage("OptoolStateNotification::testerStateChange(): pid=%s\n"
                             "\t\t\tState = %d (EVX_TESTER_PAUSED)\n", pid_string, state); 
            if (cur_tester_state != TesterPaused)  // multiple pause commands received?
            {
                prev_tester_state = cur_tester_state;
                tester_info_message(TesterPaused);
            }
            uic->setSensitivity("exec_pause", (Boolean) False); // don't need turn_off_envision_tools since Fasle
            break;

          case EVX_TESTER_RESUMED:
            PrintTimeMessage("OptoolStateNotification::testerStateChange(): pid=%s\n"
                             "\t\t\tState = %d (EVX_TESTER_RESUMED)\n", pid_string, state);
            if (cur_tester_state == TesterPaused)  // tester state changed suddently during the pause?
            {
                tester_info_message(prev_tester_state);
                prev_tester_state = TesterPaused;
            }
            uic->setSensitivity("exec_pause", (Boolean) True);
            break;

          default:
            PrintTimeMessage("OptoolStateNotification::testerStateChange(): pid=%s, state=%d\n",
                             pid_string, state);
        }
        display_program_state(); //eventually calls turn_off_envision_tools
    }

    void waferChange(const EVX_WAFER_STATE wafer_state, const char *wafer_id)
        {
        switch (wafer_state)
        {
          case EVX_WAFER_START:
            PrintTimeMessage("OptoolStateNotification::waferChange(): pid=%s\n"
                             "\t\t\tstate = %d (EVX_WAFER_START)\n"
                             "\t\t\twafer id = %s\n", pid_string, wafer_state, wafer_id ? wafer_id : "n/a");
            break;

          case EVX_WAFER_END:
            PrintTimeMessage("OptoolStateNotification::waferChange(): pid=%s\n"
                             "\t\t\tstate = %d (EVX_WAFER_END)\n"
                             "wafer id = %s\n", pid_string, wafer_state, wafer_id ? wafer_id : "n/a");
            break;
            
          default:
            PrintTimeMessage("OptoolStateNotification::waferChange(): pid=%s, state = %d\n", pid_string, wafer_state);
        }
    }

    void lotChange(const EVX_LOT_STATE lot_state, const char *lot_id)
    {
        switch (lot_state)
        {
          case EVX_LOT_START:
            PrintTimeMessage("OptoolStateNotification::lotChange(): pid=%s\n"
                             "\t\t\tstate = %d (EVX_LOT_START)\n"
                             "\t\t\tlot id = %s\n", pid_string, lot_state, lot_id ? lot_id : "n/a");
            break;
            
          case EVX_LOT_END:
            PrintTimeMessage("OptoolStateNotification::lotChange(): pid=%s\n"
                             "\t\t\tstate = %d (EVX_LOT_END)\n"
                             "\t\t\tlot id = %s\n", pid_string, lot_state, lot_id ? lot_id : "n/a");
            break;
            
          default:
            PrintTimeMessage("OptoolStateNotification::lotChange(): pid=%s, state = %d\n", pid_string, lot_state);
        }
    }

    void testerMessage(const EVX_TESTER_MESSAGE_TYPE msg_type, const char *msg_txt)
    {
	// for now send all message types to the info window of optool.
	switch (msg_type)
	{
	case EVX_MSG_MESSAGE:
	case EVX_MSG_ADVISORY:
	case EVX_MSG_STATUS:
	    if (msg_txt != NULL)
		info_message(msg_txt);
	    break;
	default:
	    break;
	}
    }
    
    void evtcConnected(void)
       {
        PrintTimeMessage("OptoolStateNotification::evtcConnected(): pid=%s\n",
                         pid_string);         

        if(!tester_ready)
          {
            update_tester_ready_status();
            if(tester_ready)
              info_message("evtc connected successfully");                    
          }
        
       }

    void evtcDisconnected(void)
       {
        PrintTimeMessage("OptoolStateNotification::evtcDisconnected(): pid=%s\n",
                         pid_string);

        update_tester_ready_status();
        if(!tester_ready)
          {
            display_testhead_connection(TesterNotReady);
            info_message("evtc lost connection ...");    
          }
       }

    void restartTester(void)
        {
        PrintTimeMessage("OptoolStateNotification::restartTester(): pid=%s\n",
                         pid_string);

        //in case reset fails(ie: can't get RESET_DONE notification from
        //Ev_exec),user has to restart tester, then we need to reset the
        //in_resetting flag so we can update states        
        in_resetting = False;
        EvxBrkp = False;
        clear_off_status_areas();
        if (!need_to_update_front_panel)
            need_to_update_front_panel = True;
        display_testhead_connection(TesterNotReady);
        set_program_load_status(Idle);
        info_message("Trying to reconnect to tester ...");
        set_diag_status(DiagRestarting);
    
        if (notificationInputId && notificationInputId != swto_InputId)
        {
            XtRemoveInput (notificationInputId);
            notificationInputId = (XtInputId)0;
        }

        if (reconnectNotificationTO && reconnectNotificationBackupTO != swto_InputId)
            {
            XtRemoveTimeOut(reconnectNotificationTO);
            reconnectNotificationTO = (XtIntervalId)0;
            }

        // Set up an X timer routine to try to reconnect to the
        // notification server
        PrintTimeMessage("restart_tester -> Queue a notification connection in %dmS\n", reconnect_interval);
        reconnectNotificationTO
            = XtAppAddTimeOut (app_context,
                               reconnect_interval,
                               (XtTimerCallbackProc)reconnect_notification,
                               NULL);
        program_running = False;
        load_status     = NotStarted;
        bzero(lot_user, MAX_INPUT);
        }

    void  set_StopOnFailFlag(Boolean flag)
        {
            StopOnFail = flag;
        }
};

void OptoolStateNotification::programChange(const EVX_PROGRAM_STATE state,
                                            const char* text_msg)
{
    HString msg;

    PrintTimeMessage("OptoolStateNotification::programChange(): pid = %s"
                   "\n                        state = %d (%s)"
                   "\n                        text_msg = %s\n",
                     pid_string, (int)state,
                     getProgramStateName(state), text_msg);

    const char* prog;
    struct stat fileStatus;
        
    //EvxBrkp = False;
    switch (state)
    {
      case EVX_ENVISION_DLOG_CHANGE:
      case EVX_PROGRAM_OVERRIDE_CHANGE:
      case EVX_PROGRAM_BREAK_CHANGE:
      case EVX_PROGRAM_TRACE_CHANGE:
      case EVX_PROGRAM_NAME_CHANGED:
      case EVX_PROGRAM_PATHNAME_CHANGED:
        //display_program_state();
        update_other_program_data(state);
        break;

      case EVX_PROGRAM_SAVING:
	programSaved = false;
	break;

      case EVX_PROGRAM_SAVED:
// SPR LTXun11590 [dls] Do not allow 0 length file to be saved when disk is full
        program->clearStatus();
        prog = program->getProgramPath();
        if (strcmp(prog, text_msg) != 0) {
            program->setProgramPath(text_msg);
            prog = program->getProgramPath();  // get the current programPath.
        }
        

        savedProgramFileisempty = False;
        if ( stat(prog, &fileStatus) != 0 ) // file does not exist!
        {
            errMgr->issue(ERR_ERROR,"Error: program %s\n"
                          "did not get saved successfully. Please check the error tool or console for exact errors.",
                          prog);
            savedProgramFileisempty = True;
        }
        // if program file has 0 size, put up warning box.
        else if( fileStatus.st_size == 0 )
        {
            errMgr->issue(ERR_WARNING,
                          "Warning: Check the disk free blocks. The saved program file is empty.");
            savedProgramFileisempty = True;
        }
        else
        {
        savedProgramFileisempty = False;
    // end SPR LTXun11590 [dls]
        }
        load_status = Saved;
        display_program_state("");
        program_saved();  // eventually  calls turn_off_envision_tools
        load_status = Loaded;  //Change back
        programSaved = true;
        break;

      case EVX_PROGRAM_LOADED:
        finish_program_load();
        break;

      case EVX_PROGRAM_UNLOADED:
        MTP_Client::SetSessionType( EVX_NO_SESSION_TYPE );
        //program_loading = False;
        load_status = UnLoaded;
        if (!need_to_update_front_panel)
            need_to_update_front_panel = True;
        display_program_state("", False); //don't query tester
        if(!set_program_load_status(Idle))
            set_busy_cursor(False);
        program_unloaded();
        program_running = False;
        savedProgramFileisempty = False;
        bzero(lot_user, MAX_INPUT); // just to be sure, set to NULL again! 
    if(tester_ready)
            display_testhead_connection(TesterIdle);
        set_diag_status(DiagUnloadDone);
        device_number = -1;
        exitAfterUnload(); // -release and -unload
        updateLotUserItems(False);
	update_session_state( EVX_NO_SESSION_TYPE ); //125788 
        break;

      case EVX_PROGRAM_LOAD_FAILED:
        //program_loading = False;
        load_status = LoadFail;
        set_program_load_status(Idle);
        set_diag_status(DiagLoadFailed);
        display_testhead_connection(TesterIdle);  // Update tester status 
        bzero(lot_user, MAX_INPUT); // just to be sure, set to NULL again! 

        msg = "Loading failed: ";
        msg += text_msg;
        update_progress_bar("Load", msg);
        break;

      case EVX_ENVISION_LOADED:
        envision_program = True;
        break;

      case EVX_CADENCE_LOADED:
        cadence_program = True;
        break;

      case EVX_PROGRAM_LOADING:
        //program_loading = True;
        load_status = IsLoading;
        set_program_load_status(InProgress);
        msg = "Loading program ";
        msg += text_msg;
        update_progress_bar("Load", msg);
        update_objects_needed = true;
        break;

      case EVX_PROGRAM_UNLOADING:
        EvxBrkp = False;
        //program_loading = False;
        load_status = IsUnloading;
        program_running = False;
        program_unloading();  // eventually calls turn_off_envision_tools
    tester_info_message(TesterUnloading);
        break;

      case EVX_PROGRAM_START:
        EvxBrkp = False;
        program_run_state(True);
        display_testhead_connection(TesterRunning);
        info_message("Program started");
        program_running = True;
        break;

      case EVX_PROGRAM_RESET:
        EvxBrkp = False;
        tp_looping = False;
        tp_looping_next_run_pass = 0;
        //if it's doing resetting, don't update program data until
        //reset done
        in_resetting = True;
        program_run_state(False);
        info_message(text_msg);
        break;

      case EVX_PROGRAM_RESET_DONE:
        in_resetting = False;
        info_message("");
        //remove the busy cursor
        set_busy_cursor(FALSE);
        program_running = False;
        rerun_calibration = False;
        set_diag_status(DiagTesterReady);
        //display program state that may be changed during reset
        if (!need_to_update_front_panel)
            need_to_update_front_panel = True;
        //display_program_state();
        display_testhead_connection(TesterReady);
        break;

      case EVX_PROGRAM_CALIBRATING:
        EvxBrkp = CadBrkp = False;
        program_run_state(True);
        info_message("Running focus calibration");
        uic->setSensitivity("no_recalibrate", False); 
        if (rerun_calibration)
        {
            uic->setSensitivity("prog_notrun", False);
            uic->setSensitivity("reset_btn", True);
        }
        program_running = True;
        break;

      case EVX_PROGRAM_CALIBRATING_DONE:
        info_message("Done running focus calibration");
        uic->setSensitivity("no_recalibrate", True);
        if (rerun_calibration) // indicate user reran calibration from this Optool
        {
            rerun_calibration = False;
            //make 'reset' available
            uic->setSensitivity("reset_btn", True);
            uic->setSensitivity("prog_notrun", True);
            disableOverlay();
            disableSaveAs();
            program_running = False;
            display_testhead_connection(TesterIdle);
            info_message("");
        }
        break;

      case EVX_PROGRAM_PATLOADING:
        EvxBrkp = False;
        info_message("Loading patterns");
        break;

      case EVX_PROGRAM_CALFILE_LOAD:
        EvxBrkp = False;
        info_message("Loading calibration file");
        break;

      case EVX_PROGRAM_CALFILE_SAVE:
        info_message("Saving calibration file");
        break;

      case EVX_PROGRAM_TRANSLATING:
        EvxBrkp = False;
        info_message("Translating patterns");
        break;

      case EVX_PROGRAM_RESOLVING:
        EvxBrkp = False;
        program_running = True;
        info_message("Resolving timing");
        break;

      case EVX_PROGRAM_RUNNING:
        EvxBrkp = False;
        program_run_state(True);
        if (in_resetting)
            info_message("Program resetting continue ...");
        else
        {
            if (load_status == IsUnloading)
            {
                //if we got this, it must be running the unload flow
                info_message("Program on_unload flow running");
            }
            else
                info_message("Program running");
            //make 'reset' available
            uic->setSensitivity("reset_btn", True);
        }
        if (CadBrkp)    uic->setSensitivity("cad_bkpt", True);
        CadBrkp = False;
        uic->setSensitivity("prog_notrun", False);
        program_running = True;
        break;

      case EVX_AT_CADENCE_BREAKPOINT:
        info_message(SessionBrkMsg); //126655 "At Cadence Breakpoint");
        uic->setSensitivity("cad_bkpt", False);
        CadBrkp = True;
        EvxBrkp = False;
        //uic->setSensitivity("evx_dlog", False);
        //uic->setSensitivity("cadence_dlog", True); // cadence_dlog no longer supported
        program_running = False;
        break;

      case EVX_AT_EVX_BREAKPOINT:
        program_running = False;
        if (text_msg)
            info_message(text_msg);
        else
            info_message("At Breakpoint");
        if (CadBrkp)    uic->setSensitivity("cad_bkpt", True);
        CadBrkp = False;
        EvxBrkp = True;
        uic->setSensitivity("prog_notrun", False);
        uic->setSensitivity("evx", True);
        if (envision_program)
            uic->setSensitivity("evx_dlog", True);
        if (cadence_program)
        {
            //uic->setSensitivity("cadence_dlog", True); //cadence_dlog no longer supported
        }
        break;

      case EVX_PROGRAM_LIBCOMPILING:
        uic->setSensitivity("prog_notrun", False);
        info_message("Compiling in progress");
        break;

      case EVX_PROGRAM_LIBCOMPILED:
        uic->setSensitivity("prog_notrun", True);
        disableOverlay();
        disableSaveAs();
	update_datalog_setup();  // 148615, VG
         break;

      case EVX_PROGRAM_READY:
        display_testhead_connection(TesterReady);
        if (tp_looping_next_run_pass == 1)
            tp_looping_next_run_pass = 2; //ok to start next run
        EvxBrkp = False;
        program_run_state(False);
        tp_looping_next_run_pass = 0;
        if (tp_looping)                  // LTXun22982  -phu
          {
            if(loop_delay > 0 && !RunFailedFlag)
              {                
                if(selected_loop_delay_units == 1)
                  info_message("Pausing for %d msecond(s) before executing next loop...", 
                               loop_delay);
                else
                  info_message("Pausing for %d second(s) before executing next loop...", 
                               loop_delay);
            
              }

            uic->setSensitivity("prog_notrun", False);
          }
        else
          info_message("");
        program_running = False;
        rerun_calibration = False;
        break;

      case EVX_PROGRAM_LOAD_CONT:
        set_program_load_status(InProgress);

        // give user a chance to reset the program during OnLoadFlow...
        if (strncmp(text_msg, "100;", 4) == 0)
        {
            uic->setSensitivity("reset_btn", True);
            //don't allow abort load since load is 100% done, user can reset
            //if there's any problem in the on_load subflow
            uic->unmanageButtonGroup("abrtload_btn");
        }

        update_progress_bar("Load", text_msg);
        break;

      case EVX_PROGRAM_SAVE_CONT:
        // process only if received after EVX_PROGRAM_SAVING and before EVX_PROGRAM_SAVED
        if (!programSaved) {
           set_program_save_status(InProgress);
           update_progress_bar("Save", text_msg);
        }
        break;

      case EVX_PROGRAM_ON_LOAD_CONT:
      case EVX_PROGRAM_ON_DEMAND_CONT:
        show_progress_info_message(text_msg);
        break;

      case EVX_PROGRAM_OVERLAY_CONT:
        show_progress_info_message(text_msg);
    set_program_load_status(InProgress);     // LTXun16860 -phu
    update_progress_bar("Load", text_msg);   // LTXun16860 -phu
    
        if (strncmp(text_msg, "100;", 4) == 0)
    {
           if (!need_to_update_front_panel)
               need_to_update_front_panel = True;
       set_program_load_status(Idle);       // LTXun16860 -phu
           display_program_state(""); //if OVERLAY DONE show program state
    }
    break;

     case EVX_PROGRAM_UTL:
        MTP_Client::SetSessionType( EVX_UNISON_SESSION_TYPE );
	update_session_state( EVX_UNISON_SESSION_TYPE ); //125788 
        update_objects_needed = true;
        break;
     case EVX_PROGRAM_NONE:
        MTP_Client::SetSessionType( EVX_NO_SESSION_TYPE );
        break;

      default:
        break;
    }

     turn_off_non_session_tools(); // internally checks unison mode
}

static OptoolStateNotification* state_notification;

void register_objects()
{
    PrintTimeMessage("enter register_objects\n");
    const char* objects[] = {
        "TestProgData"  // Need to register this object to get its expression change notes
    };

    for (int i = 0; i < (const int)XtNumber(objects); i++)
    {
        state_notification->registerObject(1, &objects[i]);
        if (state_notification->getStatus() != EVXA::OK)
        {
            const char* msg = state_notification->getStatusBuffer();
            errMgr->issue(ERR_ERROR,
                          "StateNotification::registerObject(\"%s\")\n"
                          "    %s",
                          objects[i], msg);
            state_notification->clearStatus();
        }
    }
    
}

static void state_notification_proc(XtPointer, int* sock_id, XtInputId*)
{
  const int max_notifications_to_process = 250;
  int result, len_data, n ;
  /*
  * read all of the available messages
  */
  n = 0 ;

  while( notificationInputId && n < max_notifications_to_process ) {
    // First, check to see if the socket is ready to read.
    struct timeval timeout = { 0 };
    fd_set readFds;
    FD_ZERO(&readFds);
    FD_SET(*sock_id, &readFds);
    select(*sock_id + 1, &readFds, NULL, NULL, &timeout);
    if (!FD_ISSET(*sock_id, &readFds)) {
      // socket not ready
      break;
    }

    // Socket is ready to read.  Check to see if there is any data.
    errno = 0;
    result = ioctl(*sock_id, FIONREAD, &len_data) ;
    if( result == -1 ) {
      if (errno == EINTR) { continue; }
      char szError[1024];
      fprintf(stderr, "# checking state socket length of data failed errno=%s(%d)\n", 
              strerror_r(errno, szError, 1024), errno) ;
      break;
    }
    if (len_data == 0) {
      // Socket is ready and has no data.  It has been closed.
      state_notification->restartTester();
      break; 
    }
    state_notification->respond(*sock_id);
    ++n ;
  }

}

void init_state_notification()
{
    PrintTimeMessage("init_state_notification\n");
    state_notification = new OptoolStateNotification(*testhead);
    notificationInputId
        = XtAppAddInput(app_context,
                        state_notification->getSocketId(),
                        (XtPointer)XtInputReadMask,
                        (XtInputCallbackProc)state_notification_proc,
                        NULL);
    // Initialize fail_limit_value and max_line_value here
	strcpy(fail_limit_value,"-1");
	strcpy(max_line_value,"-1");
    PrintTimeMessage("init_state_notification result is %s\n", state_notification->getStatus() == EVXA::OK ? "pass" : "fail");
}

void set_stop_on_first_fail(Boolean flag)
{
    state_notification->set_StopOnFailFlag(flag);
}

void end_states()
{
    if (state_notification)
    {
        delete state_notification;
        state_notification = NULL;
    }

    if (notificationInputId && notificationInputId != swto_InputId)
    {
        XtRemoveInput (notificationInputId);
        notificationInputId = (XtInputId)0;
    }
}


static void reconnect_nicif(void)
{
    PrintTimeMessage("entering reconnect_nicif\n");
    EVXAStatus stat = state_notification->getTestheadConnection()->reconnect();
    if (stat == EVXA::OK)
        update_tester_ready_status();
    
    if (tester_ready && (stat == EVXA::OK))
    {
      // Check to see whether this version of optool matches the new session.
      const char* software_rev = EVXA::getRevision();
      const char* software_build_number = EVXA::getBuildNumber();
      std::string tester_rev = testhead->getTesterRevision() ?: "";
      std::string tester_build_number = testhead->getTesterBuildNumber() ?: "";

        // if the build number or version has changed, update the environment
        if (software_rev != tester_rev ||
            (!tester_rev.empty() && !tester_build_number.empty() && software_build_number != tester_build_number))
            EVXA::setLtxhome(tester_rev.c_str(), nullptr, tester_build_number.empty() ? nullptr : tester_build_number.c_str());

      info_message("Reconnection successful");
      PrintTimeMessage("Nicif connection successful\n");
      
      display_testhead_connection(TesterIdle);
      std::string connect_msg = "";
      if ((tester_rev.empty() == false) && (tester_build_number.empty() == false))
          connect_msg = tester_rev + ":" + tester_build_number;
      info_message(connect_msg.c_str()); 
      
      // Load the program if it hasn't yet happened.
      dash_loadnew_dash_diags(NULL);
    }
    else
    {
        PrintTimeMessage("Retry nicif connection in %dmS\n", reconnect_interval);
        reconnectNicifTO
            = XtAppAddTimeOut (app_context,
                               reconnect_interval,
                               (XtTimerCallbackProc)reconnect_nicif,
                               NULL);
    }
    return;
}


void reconnect_notification(void)
    {
    //display_testhead_connection(TesterNotReady);
    PrintTimeMessage("entering reconnect_notification\n");
    EVXAStatus stat = state_notification->reconnectNotification();
    if (stat == EVXA::OK)
        {
        update_software_rev_title();
        PrintTimeMessage("reconnect_notification successful\n");
        info_message("State Notification reconnection successful");
        reconnect_successful = YES;

        //disable backup reconnect mechanism
        PrintTimeMessage("Disable backup reconnect mechanism\n");
        if (reconnectNotificationBackupTO && reconnectNotificationBackupTO != swto_InputId)
            {
            XtRemoveTimeOut(reconnectNotificationBackupTO);
            reconnectNotificationBackupTO = (XtIntervalId)0;
            }

        notificationInputId
            = XtAppAddInput(app_context,
                            state_notification->getSocketId(),
                            (XtPointer)XtInputReadMask,
                            (XtInputCallbackProc)state_notification_proc,
                            NULL);

        if (reconnectNicifTO && reconnectNicifTO != swto_InputId)
            {
            XtRemoveTimeOut(reconnectNicifTO);
            reconnectNicifTO = (XtIntervalId)0;
            }

        // Set up an X timer routine to try to reconnect to nicif
        PrintTimeMessage("reconnect_notification -> Queue a call to reconnect_nicif\n");
        reconnectNicifTO
            = XtAppAddTimeOut (app_context,
                               0,
                               (XtTimerCallbackProc)reconnect_nicif,
                               NULL);
        set_busy_cursor(False);
        }
    else
        {
        //keep trying to reconnect to the notification server
        PrintTimeMessage("Queue retry reconnect_notification in %dmS\n", reconnect_interval);
        reconnectNotificationTO
            = XtAppAddTimeOut (app_context,
                               reconnect_interval,
                               (XtTimerCallbackProc)reconnect_notification,
                               NULL);
        }
    return;
    }

//
// Local Variables:
// c-file-style: "envision"
// End:
//
