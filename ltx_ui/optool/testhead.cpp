//////////////////////////////////////////////////////////////////////////////////////
//             Copyright 1999, LTX Corporation, Westwood, MA
//
// testhead.cxx  --
//
// Revision History
//
// 08-28-02    phu    LTXun22982: modified code to show that the tester is
//                    currently looping to execute the test program.
// 08-20-02    phu    LTXun22871: Modify the code to print the correct tester
//                    type to the message box in Optool when performing Digital Reset.
// 04-01-02    ming   LTXun20342: Changed internal_restart_tester() to pop up an
//                    error message when SunTC doesn't start as expected.
// 10-10-01    ming   LTXun17586: Muted suntc options; SunTC will be tried as default.
// 11-08-00    ming   LTXun14063: Changed show_tester_box() to not support 
//                    SUNTC for simulators.
// 08-29-00    duan   LTXun12575: based on the new method from Andy Day, the way to check 
//                    whether SUNTC is supported has been changed to the following:
//                    check whether there is a file /dev/tcglbif.  If there is, SUNTC is supported
// 08-16-00    duan   LTXun12575: since not every tester supports SUNTC switch, added a function:
//                    check_suntc()
//                    to check /usr/kernel/drv/tc.conf file to see whether SUNTC is supported or not.
// 08-11-00    duan   LTXun12575: added SUNTC switch in optool.
// 06-27-00    pal    Changed the restart_tester/kill box for the new
//                    reportCrashTool.
// 04-13-00    alam   Added backup reconnect mechanism
// 00-01-10    jhj    LTXun07690: Changed to allow simulation of SUN TCs.
// 99-09-99    alam   Modified the call to display_program_state() to not
//                    query the tester always
// 99-08-25    alam   Using the default timeout of 20 sec
// 99-05-14    alam   Added the following functions:
//                    restart_options_callback() kill_options_callback()
//                    restart_reset_callback() kill_reset_callback()
//                    get_log_report_type_switch() get_radio_box_child()
//                    get_text_child() get_toggle_child()
// 99-05-07    alam   Added this header/function headers and re-wrote the following functions,
//                    show_restart_tester_box(), show_kill_tester_box(),
//                    show_tester_box(), send_command() to implement the new
//                    restart_tester/kill_tester dialog boxes for the Robustness/
//                    MTBF project.
//
//////////////////////////////////////////////////////////////////////////////////////


#include <sys/utsname.h>

#include <Xm/Frame.h>
#include <Xm/Label.h>
#include <Xm/RowColumn.h>
#include <Xm/SeparatoG.h>
#include <Xm/TextF.h>
#include <Xm/ToggleB.h>
#include <Xm/MwmUtil.h>

#include "classlib/hstring.hxx"
#include "classlib/tester.hxx"
#include "include/button_box.hxx"
#include "util/ltx_trans_path.h"
#include "include/colormap.hxx"
#include "include/tkn.h"
#include "xclasslib/shell.hxx"
#include <info.hxx>
#include <optool.hxx>
#include <engr_prod.hxx>
#include <program.hxx>
#include <testhead.hxx>
#include <stdlib.h>
#include "tpra/tpra.h"

#include <pwd.h>
#include "include/ltx_services.h"
#include <SwTestObject.hxx>
#include "include/util.h"
#include "cosmlib/process/ProcessInfo.h"
#include <iostream>
#include <fstream>
#include <sstream>

TestheadConnection* testhead = NULL;
const char*         selected_tester;
int                 selected_head = 1;
int                 selected_timeout = 20;
Boolean             is_simulator;
Boolean             tester_ready = NO;
Boolean             rerun_calibration = False;
TesterState prev_tester_state, cur_tester_state;

static Boolean      lower_TesterVersion = False;
static Boolean responded = NO;

static HString base_shell_title;
static std::string software_rev_title;

//Widgets for the new restart_tester/kill_tester dialog box
//The number of global widgets has been minimized. Several
//convenience functions has been written to obtain children
//of the following few widgets for the callbacks.
static Widget restart_tester_box_form;
static Widget kill_tester_box_form;
static Widget restart_options_frame;
static Widget kill_options_frame;

//data types for the new restart_tester/kill_tester dialog box
const char* options_toggle_labels[] = {"Verbose"}; // SPR 148928 2013-07-23 dc; GWGem code removed
enum OPTIONS_TOGGLE {
    VERBOSE = 0,
    MAX_OPTIONS_TOGGLE
};
static Widget vx250_ok_button;
static Widget vx250_tester;
static Widget vx250_memory;
static unsigned int vx250_mask;
Boolean reconnect_successful = NO;

//support backup reconnect
extern unsigned int reconnect_interval;
extern XtIntervalId reconnectNotificationTO;
extern XtInputId notificationInputId;
unsigned int reconnect_interval_backup = 500;
XtIntervalId reconnectNotificationBackupTO = (XtIntervalId)0;

extern Boolean program_running;
extern Load_Status load_status;
static bool cancelRestart = false;

//Function Prototypes
static void kill_ok_callback(Widget w, XtPointer, XtPointer);
static void internal_restart_tester(const char* options);
static Widget make_frame(Widget page, Boolean top, const char* label, Widget bottom);
static void make_connection(Boolean force_restart);
//static void make_vx250reset_box();
static void send_command(const char* in, Widget options_frame);
static void set_program_loaded_warning(Widget caution);
static void show_connection(TesterState state);
static void show_tester_box(const char* classname, Widget *tester_box_form, XtCallbackProc ok_proc,
                            Widget *caution_message, Widget *options_frame);
static void restart_ok_callback(Widget w, XtPointer, XtPointer);
static void tester_cancel_callback(Widget w, XtPointer, XtPointer);
static Widget *get_toggle_child(Widget parent, const char *label);
static Boolean is_tester_away();
extern void reconnect_notification(void);
//Boolean check_suntc();  // added for LTXun12575
const char *get_nic_name(const char *tname_in);

void display_testhead_connection(TesterState state)
{
    /* during loading of a program, do not show tester status */
    if(load_status != IsLoading)
        show_connection(state);
}

void update_tester_ready_status()
{
    // Query nicif tester ready status
    testhead->clearStatus();
    tester_ready = testhead->isTesterReady();
    if (testhead->getStatus() != EVXA::OK)
    {
      // We may get a bad status if the processes we're trying to query 
      // do not exist. Instead, just clear the status and move on...
      // The tester_ready variable still has the correct status.
      testhead->clearStatus();

      // Debugging:
      //errMgr->issue(ERR_ERROR,
      //                "\"isTesterReady\" returned bad status:\n\n   %s",
      //                testhead->getStatusBuffer());
    }
}

/*-h-  char *get_nic_name(char *tname_in)
 *
 *      char *tname_in    - name of tester or simulator
 *
 *  Returns the node name of the NIC. All errors are just ignored.
 *  The name of the NIC is found in the file /ltx/testers/<tester>/ports/nicif
 */
const char *get_nic_name(const char *tname_in)
    {
#define MAX_PATH_LEN 1024
    char ports_file[MAX_PATH_LEN+1];
    FILE *ports_file_fd;
    static const char *empty_name = "";
    char node_name[MAX_PATH_LEN+1];
    static char return_string[MAX_PATH_LEN+1+28]; /* add length of preface string */
    int bytes_read;
    const char *ltxHome = getenv("LTXHOME");
    if (!ltxHome)
        ltxHome = getenv("LTX");
    if (!ltxHome)
        ltxHome = "/ltx";
    if (is_simulator) 
        {
        char *tester_path = get_tester_path((char *)selected_tester, is_simulator);
        sprintf(ports_file, "%s/ports/nic_host",tester_path);
        }
    else
        {
        snprintf(ports_file, MAX_PATH_LEN+1, "%s/testers/%s/ports/nic_host",ltxHome,tname_in);
        }
    ports_file_fd = fopen (ports_file, "r");
    if (!ports_file_fd)
    {
        return(empty_name);
    }

    bytes_read = fscanf(ports_file_fd, "%1024s", node_name);

    fclose(ports_file_fd);
    if (bytes_read < 1)
    {
        return(empty_name);
    }

    /* Get rid of newline if it is there */
    if (node_name[strlen(node_name)] == '\n')
        node_name[strlen(node_name)] = '\0'; 

    sprintf(return_string, "%s", node_name);
    return (return_string);
    }


void check_testhead_connection()
{
    EVXAStatus code;

    if(is_tester_away())
    {  //  Tester processes and Session processes are on different hosts
       //  then terminate

        const char *test_sim_device;
        char *default_tester_name;
        struct utsname hname;
        uname (&hname);

	if ((default_tester_name = const_cast<char*>(DefaultTesterName())))
	  {
	    //Running on tester
	    test_sim_device = "tester";
	  }
	else
	  {
	    //Running on simulator

	    test_sim_device = "simulator";
	    
	    uid_t uid = getuid();
        char buf_passw[1024];
        int rc;
        struct passwd password;
        struct passwd *passwd_info;

    // Use the passwd info to set the tester name based on the user name.
        rc = getpwuid_r(uid, &password, buf_passw, 1024, &passwd_info);

	    if (!passwd_info)
	      {
                if (rc != 0)
                    errno = rc;
		default_tester_name = const_cast<char*>("sim");
	      }
	    else
	      {
		default_tester_name = passwd_info->pw_name;
		strcat(default_tester_name, "_sim");
	      }
	  }
       
        char pb0_label[] = " Exit ";
        HString msg = "Tester and Operator Tool processes are\n   ";
        msg += "            running on different hosts.\n";
        msg += "      EnVision has to be run on the same\n";
        msg += "        host as the tester or simulator.\n";
        msg += " Envision is being started on node ";
        msg += hname.nodename;
        msg += ".\n";
        msg += "The ";
        msg += test_sim_device;
        msg += " is running on node";
        msg += get_nic_name(default_tester_name);
        msg += ".\n";
        msg += testhead->getStatusBuffer();
        errMgr->question(ERR_FATAL,
                                   pb0_label, // option 1
                                   NULL,      // option 2
                                   NULL,      // option 3
                                   pb0_label, // default
                                   msg.data());
        exit(1);
    }

    std::string software_rev = EVXA::getRevision() ?: "";
    std::string software_build_number = EVXA::getBuildNumber() ?: "";
    testhead->clearStatus();
    std::string tester_rev = testhead->getTesterRevision() ?: "";
    std::string tester_build_number = testhead->getTesterBuildNumber() ?: "";
    code = testhead->getStatus();
    if (code != EVXA::OK)
    {
        errMgr->issue(ERR_ERROR,
                      "\"getTesterRevision\" returned bad status:\n\n   %s",
                      testhead->getStatusBuffer());
    }
    else
    {
        software_rev_title = tester_rev;
    }

    // if the build number or version has changed, update the environment
    if (software_rev != tester_rev ||
        (!tester_rev.empty() && !tester_build_number.empty() && software_build_number != tester_build_number))
        EVXA::setLtxhome(tester_rev.c_str(), nullptr, tester_build_number.empty() ? nullptr : tester_build_number.c_str());

    // if (strcmp(tester_rev, software_rev) != 0 || strcmp(tester_build_number, software_build_number) != 0)
    // {
    //     char pb1_label[] = "Restart Tester";
    //     char pb2_label[] = "Exit";
    //     char pb3_label[] = "Continue";
    //     HString msg = "Version Mismatch:\n\n   Tester Revision: ";
    //     msg += tester_rev;
    //     msg += "\n\n   Software Revision: ";
    //     msg += software_rev;
    //     const char *p = errMgr->question(ERR_ERROR,
    //                                pb1_label, // option 1
    //                                pb2_label, // option 2
    //                                ((selected_user_mode == AnyUserMode) &&
    //                                (lower_TesterVersion != True)) ?
    //                                 pb3_label : NULL,      // option 3
    //                                pb1_label, // default
    //                                (char*) msg.data());
    //     if (strcmp(p, pb2_label) == 0)
    //         exit(1);

    //     if (strcmp(p, pb1_label) == 0)
    //     {
    //         internal_restart_tester("");  // SPR 148928 2013-07-23 dc
    //         return;
    //     }
    // }

    testhead_operation_mode();
}
void check_multiple_sim_linux(Boolean force_restart)
{
        const char *test_sim_device;
        const char *default_tester_name;
        struct utsname hname;
        uname (&hname);
 if (!is_simulator)
	  {
	    //Running on tester
	    test_sim_device = "tester";
        return;
	  }
    test_sim_device = "simulator";
    default_tester_name = selected_tester;
    static const char *old_name = get_nic_name(default_tester_name) ;
    int wait_for_restart ;

    if (strcmp (old_name,"")) 
    {
    if (strcmp (old_name,hname.nodename)) 
        {
        if (force_restart) { 
            const char *ltxHome = getenv("LTXHOME");
            if (!ltxHome)
                ltxHome = getenv("LTX");
            if (!ltxHome)
                ltxHome = "/ltx";

            TEXT restart_file[PATH_MAX] = "";
            snprintf(restart_file, PATH_MAX, "rsh %s %s/com/restart_tester %s -k -hang -unload_timeout 10",old_name, ltxHome,default_tester_name );

            wait_for_restart =  system(restart_file);


            force_restart = False;
            internal_restart_tester("");
            }
        else
            {
            char pb0_label[] = " Exit to Kill Sim";
            char pb1_label[] = " Force Restart ";
            HString msg = "The Tester and Operator Tool processes appear\n";
            msg += "         to be running on different hosts.         \n";
            msg += "         EnVision has to be run on the same      \n";
            msg += "          host as the tester or simulator.       \n";
            msg += "     Envision is being started on node ";
            msg += hname.nodename;
            msg += "\n";
            msg += " The ";
            msg += test_sim_device;
            msg += " is already running on node ";
            msg += old_name;
            msg += "\n\n";
            msg += " Please Exit and kill all simulator processes for (";
            msg += default_tester_name;
            msg += ") on ";
            msg += old_name;
            msg += "\n";   
            msg += "\n";   
            msg += "       If that is not the case, then select force_restart";
            msg += "\n";   

            const char *p = errMgr->question(ERR_FATAL,
                                       pb0_label, // option 1
                                       pb1_label,      // option 2
                                       NULL,      // option 3
                                       pb0_label, // default
                                       (char*) msg.data());      

            if (strcmp(p, pb1_label) == 0) 
            {
                const char *ltxHome = getenv("LTXHOME");
                if (!ltxHome)
                    ltxHome = getenv("LTX");
                if (!ltxHome)
                    ltxHome = "/ltx";

                TEXT restart_file[PATH_MAX] = "";
                snprintf(restart_file, PATH_MAX, "rsh %s %s/com/restart_tester %s -k -hang -unload_timeout 10",old_name, ltxHome,default_tester_name );

                wait_for_restart = system(restart_file);
                force_restart = False;
                internal_restart_tester("");

            }
              else
		{
                exit(1);
		}

            }
        }
    }
}

void init_testhead_connection(Boolean force_restart)
{
    PrintTimeMessage("Enter %s\n", __PRETTY_FUNCTION__);

    static char* base = NULL;
    if (!base)
        XtVaGetValues(toplevel, XmNtitle, &base, NULL);

    base_shell_title = base;
    software_rev_title = EVXA::getRevision();

    make_connection(force_restart);
    check_testhead_connection();
    //clear the info area
    info_message("");
}


static void reconnect_notification_backup()
    {

    if (reconnect_successful)
        {
        PrintTimeMessage("Reconnect Backup Timeout, returning without reconnecting\n");
        return;
        }
    else
        {
        PrintTimeMessage("Reconnect Backup Timeout, attempting backup reconnect\n");

        if (notificationInputId && notificationInputId != swto_InputId)
            {
            XtRemoveInput (notificationInputId);
            notificationInputId = (XtInputId)0;
            }

        if (reconnectNotificationTO && reconnectNotificationTO != swto_InputId)
            {
            XtRemoveTimeOut(reconnectNotificationTO);
            reconnectNotificationTO = (XtIntervalId)0;
            }

        // Set up an X timer routine to try to reconnect to the
        // notification server
        PrintTimeMessage("reconnect_notification_backup -> Queue a notification connection in %dmS\n", reconnect_interval_backup);
        reconnectNotificationTO
            = XtAppAddTimeOut (app_context,
                               reconnect_interval,
                               (XtTimerCallbackProc)reconnect_notification,
                               NULL);
        }
    }
static void internal_restart_tester(const char* options)
    {
    PrintTimeMessage("%s\n", __PRETTY_FUNCTION__);

    extern std::string selected_prog_tpra; // tpra file to be used with -load option
    extern const char* selected_prog_load; // -load option. Check for associated tpra file

    reconnect_successful = NO;

    //added more stuff
    program_running = False;
    load_status = NotStarted; //could be unloading first

    std::string restartTesterOptions = options ?: "";
    std::string restartTesterTpraFile = selected_prog_tpra; // default to passed in tpra file
    if (restartTesterTpraFile.empty() && selected_prog_load && selected_prog_load[0]) // check for tpra file associated with test program
        restartTesterTpraFile = UTL::TPRA::ReplaceUnaWithTpra(selected_prog_load, true);

    if (!restartTesterTpraFile.empty() && restartTesterOptions.find("-tpra") == std::string::npos)
        restartTesterOptions += (restartTesterOptions.empty() ? "" : " ") + std::string("-tpra ") + restartTesterTpraFile;
    
    info_message("restarting tester %s options(%s)",
                 selected_tester, restartTesterOptions.c_str());

    PrintTimeMessage("Calling TestheadConnection::restartTester(%s)\n",
                     restartTesterOptions.c_str());
    info_message((tester_ready) ? "Waiting for tester %s to shutdown ..." :
                 "Waiting for tester %s to start up ...", selected_tester);    
    // Create the Testhead with the selected timeout, if not found. 
    if(testhead == NULL)
      testhead = new TestheadConnection(selected_tester, selected_head, selected_timeout);
    EVXAStatus code = testhead->restartTester(const_cast<char *>(restartTesterOptions.c_str()));
    PrintTimeMessage("Returned from TestheadConnection::restartTester(%s)\n",
                     restartTesterOptions.c_str());

    if (code != EVXA::OK)
        {
        char pb1_label[] = "Exit";
        HString msg = "Restart tester failed:\n   ";
        msg += testhead->getStatusBuffer();
        msg += "\n   status code=";
        char s[16];
        sprintf(s, "%d", code);
        msg += s;
        errMgr->question(ERR_FATAL,
                         pb1_label, // option 1
                         NULL,      // option 2
                         NULL,      // option 3
                         pb1_label, // default
                         (char*) msg.data());
        exit(1);
        }

    // Set up an X timer routine to try to reconnect to the
    // notification server as a backup mechanism
    if (reconnectNotificationBackupTO && reconnectNotificationBackupTO != swto_InputId)
        {
        XtRemoveTimeOut(reconnectNotificationBackupTO);
        reconnectNotificationBackupTO = (XtIntervalId)0;
        }
        PrintTimeMessage("internal_restart_tester -> Queue a reconnect_notification_backup in %dmS\n", reconnect_interval_backup);
    reconnectNotificationBackupTO
        = XtAppAddTimeOut (app_context,
                           reconnect_interval_backup,
                           (XtTimerCallbackProc)reconnect_notification_backup,
                           NULL);
    }

void kill_tester()
{
    HString options = "";
    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL)
    {
        options += " ";
        options += tkn_cur_tok.str;
        tkn_typ = tkn_get();
    }

    //added more information
    program_running = False;
    load_status = NotStarted; //could be unloading
    show_connection(TesterShuttingDown);
    info_message("killing tester %s %s",
                 selected_tester, (const char*)options);
    PrintTimeMessage("Calling EVXA::endTester(%s, %s)\n",
                     selected_tester, (const char*)options);

    EVXAStatus code = EVXA::endTester(selected_tester, options, "");
    PrintTimeMessage("EVXA::endTester(%s, %s) returned\n",
                     selected_tester, (const char*)options);

    if (code != EVXA::OK)
    {
        const char *p;

        p = EVXA::getStatusBuffer();
        errMgr->issue(ERR_ERROR,
                      "\"kill_tester\" command:\n\n   %s", (p) ? p : "");
    }

    //show_connection(TesterNotReady);
    info_message("Waiting for tester %s to shut down ...", selected_tester);
    tester_ready = NO;
    uic->setSensitivity("tester", tester_ready);
    turn_off_non_session_tools(); // internally unison mode 
}

void update_software_rev_title()
{
    std::string old_title = software_rev_title;
    if (testhead) // try to use actual running OS
    {
        software_rev_title = testhead->getTesterRevision();
    }
    else 
    {
        // fall to backup...may be wrong if TPRA
        software_rev_title = EVXA::getRevision();
    }
    if (old_title != software_rev_title)
    {
        char title[256];
        sprintf(title, "%s %s ( %s )",
            (const char*)base_shell_title,
            software_rev_title.c_str(),
            selected_tester);
        XtVaSetValues(toplevel, XmNtitle, title, NULL);
    }
}

static void make_connection(Boolean force_restart)
{
    PrintTimeMessage("%s\n", __PRETTY_FUNCTION__ );
    // We'll assume a bad status until the connection is successful.
    EVXAStatus code = EVXA::BAD_STATUS;

    // Clear the old connection
    if (testhead != NULL)
      {
        delete testhead;
        testhead = NULL;
      }

    check_multiple_sim_linux ( force_restart);
    // Attempt a normal connection if we're not forcing a restart
    if(!force_restart)
      {
        tester_info_message(TesterNotReady);
        info_message("Connecting to tester...");
        testhead = new TestheadConnection(selected_tester, selected_head, force_restart ? 0 : selected_timeout);    
        code = testhead->getStatus();
      }

    //if made the connection, check if the tester is started by a different user, if so,
    //issue warning messages
    if (code == EVXA::OK)
    {
        //check session user against tester owner (tester process owner)
        std::vector<unsigned int> utlmonPids = LTXC::Cosmos::ProcessInfo::getProcessIds("utlmon", true);
        for (unsigned int utlmonPid : utlmonPids)
        {
            std::string utlmonCommandLine = LTXC::Cosmos::ProcessInfo::getCommandLine(utlmonPid);
            if (utlmonCommandLine.find(selected_tester) != std::string::npos)
            {
                uid_t ownerId = LTXC::Cosmos::ProcessInfo::getProcessOwner(utlmonPid);
                if (ownerId != getuid())            //not the same user
                {
                    char           buf_passw[1024];
                    struct passwd  password;
                    struct passwd* upass = nullptr;

                    getpwuid_r(ownerId, &password, buf_passw, 1024, &upass);

                    char pb1_label[] = "Restart Tester";
                    char pb2_label[] = "Exit";
                    char msg[512] = "";
                    sprintf(msg, "Warning: you are now connected to tester '%s' that is started by a different user '%s'.\n"
                            "\nYou will not be able to load test program without restarting the tester.\n",
                            selected_tester, (upass && upass->pw_name) ? upass->pw_name : "unknown");
                    
                    const char *p = errMgr->question(ERR_WARNING,
                                            pb1_label, // option 1
                                            pb2_label, // option 2
                                            NULL,      // option 3
                                            pb2_label, // default exit
                                            msg);
                    
                    if (strcmp(p, pb2_label) == 0) //exit
                        exit(0);

                    if (strcmp(p, pb1_label) == 0) //restart tester
                    {
                        internal_restart_tester(""); // SPR 148928 2013-07-23 dc
                        delete testhead;
                        info_message("Connecting to tester...", selected_tester);
                        testhead = new TestheadConnection(selected_tester, selected_head, selected_timeout);
                        //when this returns, it should be restart tester started (new nicif started)
                        code = testhead->getStatus();
                        //don't return, let it fall through, the code below checks status again
                    }
                }
            }
        }
    }
    
    // If we're forcing the connection, or if the connection was unsuccessful, 
    // prompt the user for an immediate restart tester.
    while (code != EVXA::OK)
    {
        PrintTimeMessage("%s: restarting_tester\n", __PRETTY_FUNCTION__);
        show_connection(TesterNotReady);
        info_message("Failed to connect with tester %s", selected_tester);
        if (!force_restart)
        {
            // restart tester
            force_restart = True;
            internal_restart_tester(""); // SPR 148928 2013-07-23 dc
        }
        else
        {
            // If we go through this loop more than once, something serious is
            // wrong.  Give the user the option to exit.
            force_restart = False;
            internal_restart_tester("");
        }

        if(testhead)
          delete testhead;
        if (cancelRestart) exit(1);
        info_message("Connecting to tester...", selected_tester);
        testhead = new TestheadConnection(selected_tester, selected_head, selected_timeout);
        code = testhead->getStatus();
    }
     
    //connect with tester ok, tell if tester is ready
    show_connection(TesterNotReady);
    info_message("Waiting for tester connection...");
    update_tester_ready_status();


    /* TesterReady = Ready to run a process program
       TesterIdle = Ready to load a process program 
       After making a connection with the tester, at this point we
       don't know yet if a process program is currently loaded into 
       the tester.  So we can only say the tester is idle. */
    show_connection((tester_ready) ? TesterIdle : TesterBooting);
    info_message("Connected with tester %s", selected_tester);
}

static Boolean is_tester_away()
{
   // LTXun08038

   long optool_hostid;
   long tester_hostid;

   optool_hostid = gethostid();
   testhead->clearStatus();
   tester_hostid = testhead->getTesterHostid();
   if(tester_hostid != 0)
   {
      if (tester_hostid != optool_hostid)
         return True;  // On different hosts
      else
      {
         lower_TesterVersion = False;
         return False; // On same host
      }
   }
   else  // lower version of tester
      lower_TesterVersion = True;
   return(False);
}

static Widget make_frame(Widget parent, Boolean top, const char* label, Widget bottom)
{
    Widget frame
        = XtVaCreateManagedWidget("generic_frame",
                                  xmFrameWidgetClass, parent,
                                  XmNleftAttachment, XmATTACH_FORM,
                                  XmNleftOffset, 5,
                                  XmNrightAttachment, XmATTACH_FORM,
                                  XmNrightOffset, 5,
                                  XmNbottomAttachment, XmATTACH_WIDGET,
                                  XmNbottomWidget, bottom,
                                  XmNbottomOffset,  10,
                                  NULL);
    if (top)
        XtVaSetValues(frame,
                      XmNtopAttachment, XmATTACH_FORM,
                      XmNtopOffset, 10,
                      NULL);


    if (label)
        XtVaCreateManagedWidget(const_cast<char*>(label),
                                xmLabelWidgetClass, frame,
                                XmNchildType, XmFRAME_TITLE_CHILD,
                                NULL);

    Widget rc = XtVaCreateManagedWidget("rc",
                                        xmRowColumnWidgetClass,
                                        frame,
                                        XmNtopAttachment, XmATTACH_FORM,
                                        XmNtopOffset, 10,
                                        XmNleftAttachment, XmATTACH_FORM,
                                        XmNleftOffset, 10,
                                        NULL);
    return rc;
}

void recalibrate()
{
    //show_connection(TesterRecalibrating);
    //info_message("Running focus calibration");

    program->clearStatus();
    PrintTimeMessage("Calling ProgramControl::recalibrateTester()\n");
    EVXAStatus code = program->recalibrateTester();
    PrintTimeMessage("Returned from ProgramControl::recalibateTester()\n");

    if (code != EVXA::OK)
    {
        errMgr->issue(ERR_ERROR,
                      "\"%s\" command:\n\n   %s", tkn_cur_tok.str,
                      program->getStatusBuffer());
    }
    else
    {
        rerun_calibration = True;
        program_run_state(True);
        show_connection(TesterRecalibrating);
        info_message("Rerun focus calibration");
        program_running = True;
    }
}

void restart_tester()
{
    PrintTimeMessage("%s\n", __PRETTY_FUNCTION__ );
    HString options = "";
    COUNT tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL)
    {
        options += " ";
        options += tkn_cur_tok.str;
        tkn_typ = tkn_get();
    }

    internal_restart_tester((const char*) options);
}

//-h- static Widget *get_toggle_child(Widget parent, const char *label)
//
//  Convenience function to get the toggle button child with the label
//
static Widget *get_toggle_child(Widget parent, const char *label)
{
    WidgetList children;
    int num_children;

    XtVaGetValues(parent,
                  XmNnumChildren, &num_children,
                  XmNchildren, &children,
                  NULL);
    for (int i = 0; i < num_children; ++i)
    {
        if (XmIsToggleButton(children[i]))
        {
            XmString string;
            char *text;
            XtVaGetValues(children[i],XmNlabelString, &string, NULL);
            XmStringGetLtoR (string, XmSTRING_DEFAULT_CHARSET, &text);
            if (!strcmp(text,label))
            {
                XmStringFree(string);
                XtFree(text);
                return (&children[i]);
            }
            XmStringFree(string);
            XtFree(text);
        }
    }
    return NULL;
}

//-h- static void send_command(const char* in, Widget options_frame,Widget report_type_frame)
//
//    Builds the complete syntax for the restart_tester command
//    and sends it in.
//
//  Revision History:
//
//  99-05-13  Shah Alam  Completely re-wrote, added the get_*_child
//                       functions to avoid globals and reduced parameters
//
//static void send_command(const char* in, Widget options_frame, Widget report_type_frame)
static void send_command(const char* in, Widget options_frame)
{
    HString cmd = in;

    
    //get the switch for the verbose toggle
    Widget *verbose_toggle = get_toggle_child(options_frame,options_toggle_labels[VERBOSE]);
    if (verbose_toggle && XmToggleButtonGetState(*verbose_toggle))
        cmd += " -verbose";
    // SPR 148928 2013-07-23 dc; GWGem code deleted
    uic_callback(NULL, (XtPointer) cmd.data(), NULL);
}

static void show_connection(TesterState state)
{

    show_tester_status_area();
    char title[256];
    switch(state) 
    {
        case TesterIdle:
            sprintf(title, "%s %s ( %s )",
                (const char*)base_shell_title,
                software_rev_title.c_str(),
                selected_tester);
            XtVaSetValues(toplevel, XmNtitle, title, NULL);
	        tester_info_message(state);
            break;
        case TesterReady:
        case ProgramRunDone:
            tester_info_message(TesterReady);
            break;
        case TesterRunning:
        case TesterRecalibrating:
            // if the tester is currently running, just display the
            // tester's status in the tester's status box and return.  
            // Do not update other stuff like optool's buttons....
            tester_info_message(state);
            return;
        default:
            sprintf(title, "%s %s",
                (const char*)base_shell_title,
                software_rev_title.c_str());
            XtVaSetValues(toplevel,
                      XmNtitle, title, NULL);
            tester_info_message(state);
            break;
    }

    tester_ready = (Boolean) ((state == TesterReady) || (state == TesterIdle) || (state == ProgramRunDone));
	uic->setSensitivity("tester", tester_ready);

    // I'm assuming that either way, display_program_state will get called and turn_off_envision_tools
    // will get called.
    if ((state == TesterRecalibrating) || (state == ProgramRunDone))
        display_program_state();
    else if ((state != TesterBooting) &&
             (state != TesterShuttingDown))
    {
        display_program_state(NULL,NO);
    }
}

// -h- static void set_program_loaded_warning(Widget caution)
// manage or unmanage the program loaded warning message.
static void set_program_loaded_warning(Widget caution)
{
    int loaded = 0;

    if(program)
    {
        program->clearStatus();
        loaded = program->isTesterLoaded();
    }

    if (loaded)
    {
        if (!XtIsManaged(caution))
            XtManageChild(caution);
    }
    else
    {
        if(XtIsManaged(caution))
            XtUnmanageChild(caution);
    }
}

//-h- void show_restart_tester_box()
//
//  Calls show_tester_box() to create the Restart Tester Options dialog box
//
void show_restart_tester_box()
{
    static Widget caution;

    show_tester_box("Restart Tester", &restart_tester_box_form, restart_ok_callback,
                     &caution, &restart_options_frame);
}

//-h- void show_kill_tester_box()
//
//  Calls show_tester_box() to create the Kill Tester Options dialog box
//
void show_kill_tester_box()
{
    static Widget caution;

    show_tester_box("Kill Tester",&kill_tester_box_form, kill_ok_callback,
                     &caution, &kill_options_frame);
}

//-h- static void show_tester_box(char* classname, Widget *tester_box_form, XtCallbackProc ok_proc,
//                                Widget *reset_button, XtCallbackProc reset_callback,
//                                Widget *report_type_frame,
//                                Widget *options_frame, XtCallbackProc options_callback)
//
//  classname          - classname to create dialog shell for kill_tester or the restart_tester
//  tester_box_form    - widget id of either of the two dialog boxes
//  ok_proc            - ok button call back procedure for the above two types
//  reset_button       - widget id of  the Reset button for the above two types
//  reset_callback     - reset button call back procedure for the above two types
//  report_type_frame  - widget id of  the report type frame for the above two types
//  options_frame      - widget id of  the options frame for the above two types
//  options_callback   - call back for the options frame
//
//
//  This function has been completely re-written to display the new switches
//  to the restart_tester script as identified in the Robustness/MTBF project.
//  This function now displays appropriate widgets for the -verbose, -crash,
//  -hang and the -comment switches.
//
//  Revision History:
//
//  99-05-07  Shah Alam  Completely re-wrote and added function headers and comments.
//
static void show_tester_box(const char* classname, Widget *tester_box_form, XtCallbackProc ok_proc,
                            Widget *caution_message, Widget *options_frame)


{
    Widget sep;
    char options_frame_label[256];

    responded = NO;
    //create the main dialog shell
    if (!*tester_box_form)
    {
        *tester_box_form = CreateDialogShell(uic_widget,
                                             uic_callback_struct ?
                                             uic_callback_struct->event : NULL,
                                             classname);
        constrainShellSize(XtParent(*tester_box_form),
                       ShellMinWidth | ShellMaxWidth | ShellMaxHeight | ShellMinHeight);

    //create the button box to contain the buttons
    ButtonBox* b_box = new ButtonBox(*tester_box_form);
    b_box->addButton("Ok", NULL, ok_proc, (XtPointer) *tester_box_form, true);
    b_box->addButton("Cancel", NULL, tester_cancel_callback, (XtPointer) *tester_box_form);

    //Initially Desensitize the Reset Button

    XtVaSetValues(*tester_box_form,
                  XmNdefaultButton, b_box->defaultButton,
                  NULL);

    //create the separator above the buttons
    sep = XtVaCreateManagedWidget("separator",
                                  xmSeparatorGadgetClass,
                                  *tester_box_form,
                                  XmNleftAttachment, XmATTACH_FORM,
                                  XmNrightAttachment, XmATTACH_FORM,
                                  XmNbottomAttachment, XmATTACH_WIDGET,
                                  XmNbottomWidget, b_box->wBox,
                                  XmNbottomOffset, 10,
                                  NULL);

    XmString message
        = XmStringCreateLocalized(const_cast<char*>("CAUTION: A program is loaded on the tester!"));

    *caution_message
        = XtVaCreateManagedWidget(const_cast<char*>("caution_label"),
                                  xmLabelWidgetClass, *tester_box_form,
                                  XmNleftAttachment, XmATTACH_FORM,
                                  XmNleftOffset, 10,
                                  XmNrightAttachment, XmATTACH_FORM,
                                  XmNrightOffset, 10,
                                  XmNbottomAttachment, XmATTACH_WIDGET,
                                  XmNbottomWidget, sep,
                                  XmNbottomOffset, 10,
                                  XmNmarginLeft, 2,
                                  XmNmarginRight, 2,
                                  XmNlabelString, message,
                                  XmNforeground,
                                      NameToPixel(*tester_box_form, "red"),
                                  XmNbackground,
                                      NameToPixel(*tester_box_form, "white"),
                                  XmNborderWidth, 1,
                                  XmNborderColor,
                                      NameToPixel(*tester_box_form, "red"),
                                  NULL);
    XmStringFree(message);

    //create the frame to contain the Kill switches
    sprintf(options_frame_label,"%s Options",classname);
    *options_frame = make_frame(*tester_box_form, True, options_frame_label,*caution_message);
    //create the toggle buttons
    for (int i = 0; i < MAX_OPTIONS_TOGGLE; i++)
    {
	XtVaCreateManagedWidget(options_toggle_labels[i],
				xmToggleButtonWidgetClass,
				*options_frame,
				NULL);
    }
    // SPR 148928 2013-07-23 dc; GWGem code deleted
    
    //set modality
    XtVaSetValues(*tester_box_form,
                  XmNdialogStyle, XmDIALOG_FULL_APPLICATION_MODAL,
                  NULL);
    } //end if(!*rester_box_form)

    XtVaSetValues(XtParent(*tester_box_form), XmNinitialState, NormalState, NULL);
    XtVaSetValues(XtParent(*tester_box_form),
                  XmNmwmFunctions, MWM_FUNC_ALL | MWM_FUNC_CLOSE | MWM_FUNC_MAXIMIZE | MWM_FUNC_MINIMIZE,
                  NULL);


    XtManageChild(*tester_box_form);

    XtPopup(XtParent(*tester_box_form), XtGrabNone);

    // set the warning message if a program is loaded.
    set_program_loaded_warning(*caution_message);

    //go into a loop, wait for user action
    XtAppContext appc = XtWidgetToApplicationContext(*tester_box_form);
    XEvent event;
	
    //Waiting for user action
    while (!responded)
        {
        XtAppNextEvent (appc, &event);
        XtDispatchEvent (&event);
        }
}

static void restart_ok_callback(Widget, XtPointer w, XtPointer)
{
    XtUnmanageChild((Widget) w);
    XSync (XtDisplay ((Widget)w), 0);
    XmUpdateDisplay ((Widget)w);

    show_connection((tester_ready) ? TesterShuttingDown : TesterBooting);
    XmUpdateDisplay(XtParent((Widget(w)))); // Update Optool after unmanage

    send_command("restart_tester", restart_options_frame);
    responded = YES;
    //info_message("");
}

static void kill_ok_callback(Widget, XtPointer w, XtPointer)
{
    XtUnmanageChild((Widget) w);
    XSync (XtDisplay ((Widget)w), 0);
    XmUpdateDisplay ((Widget)w);
    XmUpdateDisplay(XtParent((Widget(w)))); // Update Optool after unmanage

    send_command("kill_tester", kill_options_frame);
    responded = YES;
}

static void tester_cancel_callback(Widget, XtPointer w, XtPointer)
{
    XtUnmanageChild((Widget) w);
    responded = YES;
    info_message("");
    cancelRestart = true;
}

void tester_info_message(TesterState state)
{
    char msg[32];
    if (state == TesterNotReady)
        strcpy(msg, "Tester Not Ready");
    else if (state == TesterBooting)
        strcpy(msg, "Tester Booting");
    else if (state == TesterIdle)
	strcpy(msg, "Tester Idle");
    else if (state == TesterReady)
        strcpy(msg, "Tester Ready");
    else if (state == TesterShuttingDown)
        strcpy(msg, "Tester Shutting Down");
    else if (state == TesterRecalibrating)
        strcpy(msg, "Tester Recalibrating");
    else if (state == TesterRunning)
        strcpy(msg, "Tester Running");
    else if (state == TesterUnloading)
	strcpy(msg, "Tester Unloading");
    else if (state == TesterAborting)
	strcpy(msg, "Tester Aborting");
    else if (state == TesterAlarmPaused)
	strcpy(msg, "Tester Alarm Paused");
    else if (state == TesterPaused)
	strcpy(msg, "Tester Paused");

    cur_tester_state = state;  // save the current tester state for future pref.

    XmTextFieldSetString(tester_status_area, msg);
    XSync(XtDisplay(tester_status_area), False);
}
//-h- Boolean check_suntc()
//
//  Check whether SUNTC switch is supported or not.  If SUNTC is supported,
//  there should be a file tcglbif in /dev/
//
//  added for LTXun12575
//

/*
Boolean check_suntc()
{
    const char *FILE_NAME="/dev/tcglbif";

    if(access(FILE_NAME, F_OK) == -1)
        return false;
    return true;
}
*/

//
// Local Variables:
// c-file-style: "envision"
// End:
//












