//------------------------------------------------------------------------------
// History:
// Date(Most recent top)        Comments
// ---------- ----- ------------------------------------------------------------
// 2002-06-03 sherryl LTXun21176 - add do_send_now()
// 2002-04-15 ming  LTXun18103: Re-wrote routine to start the default dataviewer.
// 2002-01-28 daj   LTXun19534 - Consolidated non-interactive environment
//                  variable initialization into initialize_environment().
//                  Reshuffled these file header comments to make them all
//                  conform to the "Most recent top" directive above.
// 04-25-02  ming ALIGNMENT project: Removed MODEV related stuff.
// 04-15-02  ming LTXun18103: Re-wrote routine to start the default dataviewer.
// 10-16-01  ming LTXun17353: internal_invoke_tool() changed to start dataviewer differently.
// 07-16-01  shu  LTXun17147: remove photoTool
// 01-10-01  ming LTXun14913: show_exit_box changed to exit directly without
//                bringing up exit box if all items are to be dimmed out.
// 11-16-00  ming LTXun14342: optool max height control.
// 10-10-00  pal  Added pixmap icon
// 08-07-00  duan LTXun12296: modify parse_command_line function to avoid the
//                confusion between Motif and Optool for-t (or -ti) command option.
// 01-10-00  VG   LTXun08637 Some tool icons don't display head number
// 09/20/99  JHJ  LTXun04604: Added Enhanced Test Tool.
// 08/30/99  alam Added -timeout
// 08/10/99  yux  Add an extra NULL in function XtVaAppInitialize to conform to
//                X11 R5, can get rid of some umr error.
// 06/01/99  alam Added signal handlers and mtbf logging capabilities
// 03/26/99 JHJ   LTXun02934:
//                Removed "show_spr_box" command, since the script to display
//                the SPR web page is invoked directly from the uic file.
// 03/18/99  JT   Add debug flag setting for Led
// 02/05/99 JHJ   LTXun02430:
//                Removed "about_optool" command, since acroread is invoked
//                directly from the uic file.
// 12/04/98  RT   Add a radio-box for the Auto-Compilation of the Dynamic-Linked
//                Library Files
// 11/18/98  JT   need to wait til tester is ready before loading test program
// 11/10/98  JT   Add -new programname to load new program and after loading to
//                rename it to programname
// 09/30/98  JT   Add verification before propagate command line argument to envif
// 09/29/98  JT   Add -release and -run to the optool command line
// 09/25/98  JT   Add a global variable to hold all command line arguments that
//                are unrecognized by optool for further propagate to envif
//                Add another static variable to hold the name of the file to be
//                loaded given as a command line argument using -load
//------------------------------------------------------------------------------

#include <utime.h>
#include <cstdint>

#include <X11/IntrinsicP.h>
#include <X11/Xmu/Editres.h>
#include <Xm/Protocols.h>

#include <Xm/MainW.h>
#include <Xm/PanedW.h>

#include "classlib/tester.hxx"
#include "include/error_handler.hxx"
#include "include/hourglass_cursor.hxx"
#include "include/tkn.h"
#include "include/util.h"
#include "xclasslib/x_geometry.hxx"
#include "mtplib/mtbf_log.hxx"
#include "include/app_title.hxx"
#include "include/dev/ToolManager.h"
#include <iostream>

#include <comments.hxx>
#include <counters.hxx>
#include <diagnostics.hxx>
#include <eim.hxx>
#include <engr_prod.hxx>
#include <help.hxx>
#include <info.hxx>
#include "nic/tad_def_param.h"
#include "ss_streams_classes.hxx"
#include <object.hxx>
#include <performance.hxx>
#include <program.hxx>
#include <flowcontrol.hxx>
#include <streams.hxx>
#include <states.hxx>
#include <summary.hxx>
#include <stdlib.h>
#include <xpm_handling.hxx>

#include "optool.xpm"
#include "SwTestObject.hxx"
//#include <dev/XmRecordingManager.h> // AGUT
#include "cosmlib/file/FileUtil.h"
#include "cosmlib/process/ProcessInfo.h"

#include <pwd.h>
#include <sys/wait.h>
#include "stgcore_browser_support/browser_support.h"

using namespace std;
using namespace LTXC;
using namespace GUI;

extern char **environ;

EVX_DIGITAL_CRATE_TYPE digCrate;

const int TKN_SEMI_COLON = TKN_MAX_TYP + 1;

typedef struct {
    const char* cmd;
    void (*func)();
} CommandEntry;

SwTestObject *swtest = NULL;

Pixmap optool_bitmap = None;
Widget toplevel;
Widget menubar;
INTERFACE* uic;
Widget uic_widget;
Widget uic_panel;
XmAnyCallbackStruct* uic_callback_struct;
ErrorManager* errMgr;
char pid_string[32];
char* username;
char application_name[32] = "optool";
XtAppContext app_context;
Widget_List enVisionOnlyMenus;

char** unknown_args = NULL;     // JT unknown command line argument to propagate to envif
int exit_after_one_run = 0;     // JT 1 for unload and exit, 2 for unload only
Boolean kill_no_ask = False;    // 151889 MEM True, then we don't ask to save program or anything
Boolean run_after_load = False; // JT run immediately after load

// User Information
static char* user_sim_name = NULL;
//not used: static char* user_dir = NULL;
static Boolean sim_authorized;

static const char* default_tester_name;
static char* selected_uic_file = NULL;
static Boolean show_whizzer = True;
static Boolean show_dataviewer = True;
const char* selected_prog_load = ""; // JT program to be load, using -load
std::string selected_prog_tpra; // tpra file to be used with -load option
static Boolean is_new_nameprog = False; // -new with name(at selected_prog_load)
// SPR165818 sbadalya
Boolean diagnostics_panel = False; // -diags or @diags
static Boolean force_restart = False; // -restart switch
static Boolean spawn_xterm = False; // -xterm switch
static Widget work_area;
static Widget exit_box;
extern int selected_compile_method;
static char *ltx_path = (char *) ltx_transform_path("/opt/ltx/ltx_os");
// SPR LTXun11590 [dls]
extern Boolean savedProgramFileisempty;
// end SPR LTXun11590 [dls]
int exit_phase                 = 0;
const int MAX_USERNAME_LEN     = 24; 
const int MAX_CHECK_ARRAY_SIZE = 5; 
ToolManager *toolman = NULL;

extern Load_Status load_status; //defined in program.cxx

int argc_new;  // added for SPR LTXun12296; duan 08-08-00

// LTXun18103
extern char dv_client[MAX_CLIENT_NAME+1]; // streams.cxx
extern unsigned int reconnect_interval; // states.cxx
XtIntervalId startDefaultDataviewerTO = (XtIntervalId)0;

enum EXIT_OPTION
{
    EO_SAVE,
    EO_UNLOAD,
    EO_KILLTESTER,   //renamed KILLTESTER for both simulated mode and hardware mode
    EO_MAX
};

typedef struct { const char *name;
    const char *label;
    Widget toggle;
    Boolean user_state;
} ExitOption;

//Note: the label here is default to 'simulator', when create
//the dialog box the first time, if it's tester, we will change
//the text to be 'tester'
static const char *kill_sim_msg = "Kill simulator before exiting";
static const char *kill_tester_msg = "Kill tester before exiting";

ExitOption exit_options[EO_MAX] = {
    { "SaveOnExit", "Save program before exiting", NULL, False },
    { "UnloadOnExit", "Unload program before exiting", NULL, False },
    { "KillTesterOnExit", kill_sim_msg, NULL, True }
};

typedef struct {
    char *string_value;
} OptoolGeometry;

static XtResource optool_geometry_rc[] = {
  {const_cast<char*>("geometry"), const_cast<char*>("geometry"), XtRString, sizeof(String),
    XtOffset(OptoolGeometry *, string_value), XmRString, NULL},
};

static Widget exit_option_frame;

static ButtonBox* b_box_exit; // release on exit

// Table of Contents
void evxSetFilesearchPath(char * ltxhome); // In mtplib/envision_environment.cxx
extern "C" { static void cleanup(); }
static Boolean dispatch_command(char* cmd);
static void exit_callback(Widget w, XtPointer data, XtPointer);
static void exit_option_callback(Widget, int i,
                                 XmToggleButtonCallbackStruct* state);
static void exit_optool();
static Boolean initialize_proc(XtPointer);
static void invoke_tool();
static Widget make_exit_box();
static int verify_commandline_for_envif( char* args[], int* args_index,
                                         int max_args, char** envif_args,
                                         int envif_args_index );
static void parse_command_line(int argc, char* argv[]);
static void row_attach_kludge(const char *id);
static void program_button_align_kludge();
static void print_help(const char* prog_path);
static void show_exit_box();
static void show_prod_panel();
static void check_requirements();
static void check_shared_memory_and_simulators();
static bool alreadyAdded(char strArr[][MAX_USERNAME_LEN], int, const char *);
static void check_tester();
static void start_datavision(void); // obsolete - datavision is replaced by galaxy examinator tool
static void start_rts(void);
static void do_send_now(void);
static void do_setexpression(void);
static void do_check_tester_config(void);
static void initialize_environment(void);
static void uic_system_cmd();
static void update_tester_state(void);

// LTXun18103
static void start_default_dataviewer_proc(void);
static void init_default_dataviewer(void);

// LTXun18103
static void start_default_dataviewer_proc(void); // Timer proc.
static void init_default_dataviewer(void); // Called from the init proc.
static void internal_start_default_dataviewer(void); // Called from the optool menu item.

static void release_memory(void);

static void show_help_oncontents(); //130006
static void show_help_ontool();

// Don't display these errors, they are useless to the user
bool dont_display_error(const char* msg)
{
    if (strstr(msg, "returned a bad status") != 0 ||
            strstr(msg, "error writing message") != 0 ||
            strstr(msg, "SOCK_IPC") != 0)
    {
        PrintTimeMessage(msg); // print it for debug purposes
        return true;
    }
    return false;
}

// 125788 
extern Pixmap brk_pixmap;  
void update_session_state( EVX_SESSION_TYPE sessiontype );
void set_supported_tools();// 136707 MEM 2011-08-09

// b/c the uic->setSensitivity for envision only tools will be done much more often
// than the other stuff, I have to store the session type. This is set in the update_session_state
// in program.cxx
EVX_SESSION_TYPE g_session_type = EVX_NO_SESSION_TYPE;

// Keep in alphabetical order.
static CommandEntry commands[] = {
    {"abort_program_load", abort_program_load},
    {"abort_program_save", abort_program_save},
    {"about_evx", not_implemented_yet}, // temp invoke_tool acroread in .uic
    {"about_this_tester", about_this_tester},
    {"add", do_add},
    {"add_all_cals_and_checkers", do_add_all_cals_and_checkers},
    {"add_all_checkers", do_add_all_checkers},
    {"add_all_extended_checkers", do_add_all_extended_checkers},
    {"add_extended_cals_and_checkers", do_add_extended_cals_and_checkers},
    {"break_option", break_option},
    {"cal_interval", do_cal_interval},
    {"check_tester_config", do_check_tester_config},
    {"clear_summary", clear_summary},
    {"column", do_columns},
    {"debug_end", not_implemented_yet},
    {"diag_checker", do_diag_checker},
    {"diag_continue", do_diag_continue},
    {"diag_dlist", do_diag_dlist},
    {"diag_dlog", do_diag_dlog},
    {"diag_flagged_output", do_diag_flagged_output},
    {"diag_halt", do_diag_halt},
    {"diag_load", do_diag_load},
    {"diag_output", do_diag_output},
    {"diag_run_mode", do_diag_run_mode},
    {"diag_start", do_diag_start},
    {"diag_stop", do_diag_stop},
    {"diag_stop_on_fail", do_diag_fail},
    {"diag_summary", do_diag_summary},
    {"diag_unload", do_diag_unload},
    {"evx_dlog", evx_dlog},
    {"execute_flow", execute_flow},
    {"execute_test_flow", execute_test_flow},
    {"exit_optool", exit_optool},
    {"flow_policy_option", flow_policy_option},
    {"halt_program", halt_program},
    {"invoke_tool", invoke_tool},
    {"kill_tester", kill_tester},
    {"list_selection_values", do_list_selections},
    {"load_test_program", load_test_program},
    {"mvars_dialog", not_implemented_yet},
    {"new_test_program", new_test_program},
    {"output_eol", output_eol}, // 122347
    {"output_eow", output_eow}, // 122347
    {"output_summary", output_summary},
    {"overlay_file", overlay_file},
    {"popup_ts_dialog", do_popup_ts_dialog},
    {"quick_chk", do_quick_chk},
    {"recalibrate", recalibrate},
    {"remove", do_remove},
    {"rename_program", rename_program},
    {"reset_program", halt_program},
    {"restart_program", restart_program},
    {"restart_tester", restart_tester},
    {"save_geometries", save_geometries},
    {"save_test_program", save_test_program},
    {"save_test_program_as", save_test_program_as},
    {"select", do_select},
    {"send_now", do_send_now},
    {"set_activeobject", set_activeobject},
    {"set_comment", set_comment},
    {"set_datalog_fail", setDatalogFail},
    {"set_datalog_off", setDatalogOff},
    {"set_datalog_on", setDatalogOn},
    {"set_engr_mode", set_engr_mode},
    {"set_exp", do_setexpression},
    {"set_opvar", do_setexpression},
    {"set_prod_mode", set_production_mode},
    {"show_adapter_board_box", show_adapter_board_box},
    {"show_bin_map_box", show_bin_map_box},
    {"show_comments_box", show_comments_box},
    {"show_counters_box", show_counters_box},
    {"show_datalog_box", show_datalog_box },  // for testing 7-22-98 VG
    {"show_dataviewer_fail_limit_box", show_dataviewer_fail_limit_box},
    {"show_dataviewer_max_line_box", show_dataviewer_max_line_box},
    {"show_diag_panel", show_diag_panel},
    {"show_diags", do_show_hidden_diags},
    {"show_eim_box", show_eim_box},
    {"show_engr_mode_box", show_engr_mode_box},
    {"show_envision_dlog_box", not_implemented_yet},
    {"show_flow_box", show_flow_box},
    {"show_flow_control_box", show_flow_control_box},
    {"show_help_index_box", not_implemented_yet},
    {"show_help_oncontents", show_help_oncontents },
    {"show_help_ontool", show_help_ontool },
    {"show_io_streams_box", show_io_streams_box},
    {"show_kill_tester_box", show_kill_tester_box},
    {"show_limittable_box", show_limittable_box},
    {"show_load_test_program_box", show_load_test_program_box},
    {"show_loop_control_box", show_loop_control_box},
    {"show_new_test_program_box", show_new_test_program_box},
    {"show_overlay_file_box", show_overlay_file_box},
    {"show_pattern_map_box", show_pattern_map_box},
    {"show_performance_box", show_performance_box},
    {"show_prod_panel", show_prod_panel},
    {"show_rename_prog_box", show_rename_prog_box},
    {"show_reset_timeout_box", not_implemented_yet},
    {"show_restart_tester_box", show_restart_tester_box},
    {"show_save_as_tp_box", show_save_as_test_program_box},
    {"show_summary_box", show_summary_box},
    {"show_tester_status_box", not_implemented_yet},
    {"show_trigger_box", show_trigger_box},
    {"show_variables_box", show_variables_box },
    {"show_wafer_box", show_wafer_box},
    {"start_datavision", start_datavision},
    {"start_program", start_program},
    {"start_rts", start_rts},
    {"stop_loop", not_implemented_yet},
    {"system", uic_system_cmd},
    {"trace_option", trace_option},
    {"unload_test_program", unload_test_program},
    {"view", do_view},
};

const int num_command_entries = sizeof(commands) / sizeof(commands[0]);


/**
 *  Apparently cleans up allocated memory and open streams.  should only be called
 * ONCE before exit
 */
static void cleanup()
{
    static int cleanup_executed = 0 ;

    // cleanup is called from several Xm callbacks that call exit(), AND is registered
    // with atexit() early in main().   This can lead to a situation
    // where it ends called twice.  As an expedient we add this flag to 
    // note the we've cleaned up 'once', not to repeat the action.  
    // safe so long as optool remains single threaded.  SPR 109224
   
    if( cleanup_executed )
        return;
    cleanup_executed = 1 ;


    end_streams();
    end_states();
    cleanupDiag();

    if( unknown_args )
    {
        int ii = 0;
        while( unknown_args[ii++] != 0 )
        {
            delete[] unknown_args[ii - 1];
            unknown_args[ii - 1] = NULL;
        }
        delete[] unknown_args;
        unknown_args = NULL;
    }

    if (errMgr)
    {
        delete errMgr;
        errMgr = NULL;
    }

    // just before exit, clean up memory previously allocated
    release_memory();

}

static Boolean dispatch_command(char* cmd)
{
   int lo = 0;
    int hi = num_command_entries - 1;

    while (lo <= hi)
    {
        int ret;

        int mid = (lo + hi) / 2;
        if ((ret = strcmp(cmd, commands[mid].cmd)) < 0)
            hi = mid - 1;
        else if (ret > 0)
            lo = mid + 1;
        else
        {
            commands[mid].func();
            return True;
        }
    }

    //if the command could not be found in the command table, then we assume
    //this is a unix shell command.
    tkn_back(); // push back the last token
    char system_cmd[MAX_LINE_SIZE] = "";
    strcpy(system_cmd, tkn_rest_line());
    tkn_set_line(""); //clear the buffer

    int sys_result = system(system_cmd);


    if (sys_result != -1) // execute the command as a unix shell command
        return True;
    else
    {
        // must be an error if we get here: either the specified command is not
        // a valid unix shell command, the system() failed, etc.
        // For simplicity, just assume the error is due to invalid command.
        info_message("dispatch_command(): unrecognized command \"%s\"", cmd);
        return False;
    }
}

std::vector<ToolManager::LaunchPoint> mylaunchpoints;

//-h- static void launch_point_callback(Widget wid, XtPointer client, XtPointer call)
// 2014-04-15 MEM 152945
// Gets called when the user selects a 3rd party menu
static void launch_point_callback(Widget wid, XtPointer client, XtPointer call)
{
  int which_lp = reinterpret_cast<intptr_t>(client); // get the lp index to use // 32_to_64_porting
  if (which_lp >= 0 && which_lp < mylaunchpoints.size())
  {
	ToolManager::LaunchPoint lp = mylaunchpoints[which_lp];
	PrintTimeMessage("[%d] menuItem = %s and command = %s\n", which_lp, lp.GetMenuItem().c_str(), lp.GetCommand().c_str());
	string result = lp.LaunchTool();
	if (!result.empty())
	{
	  errMgr->issue(ERR_ERROR, "%s", result.c_str());
	}
  }
}

//-h- static bool menu_matches(Widget wid, string& target)
// 2014-04-15 MEM 152945
// Does the dirty work of comparing the widget's label with target
static bool menu_matches(Widget wid, string& target)
{
// Position xx = 0, yy = 0, xr = 0, yr = 0;
//  Dimension ww = 0, hh = 0;
  char *classname = XtClass(wid)->core_class.class_name;

  bool matches = false;

 // XtVaGetValues(wid, XmNx, &xx, XmNy, &yy, XmNwidth, &ww, XmNheight, &hh, NULL);

//  if (!(xx == 0 && yy == 0))
 // {
//	XtTranslateCoords(wid, 0, 0, &xr, &yr);
//  }

  XmString xstr = NULL;
  char *char_label = NULL;

  XtVaGetValues(wid, XmNlabelString, &xstr, NULL);
  if (xstr)
  {
	XmStringGetLtoR(xstr, XmSTRING_DEFAULT_CHARSET, &char_label);
	if (char_label && target.compare(char_label) == 0)
	{
	  matches = true;
	}
	XmStringFree(xstr);
	if (char_label)
	{
	  XtFree(char_label);
	}
  }
  return matches;
}

//-h- static Widget find_menu_widget(Widget wid, string& target)
// 2014-04-15 MEM 152945
// recursively walk through the widget tree looking for widget that
// matches that of target
static Widget find_menu_widget(Widget wid, string& target)
{
  int ii = 0;

  if (!wid)
	return NULL; // gadgets dont have children

  // we found what we were looking for so, pass it on up the chain.
  if (menu_matches(wid, target))
	return wid;

  if (!XtIsWidget(wid))
	return NULL; // gadgets dont have children

  // need this to get past the menubar shell
  if (wid->core.num_popups > 0)
  {
	for (ii = 0; ii < wid->core.num_popups; ii++)
	{
	  if (wid->core.popup_list[ii])
	  {
		Widget found_widget = find_menu_widget(wid->core.popup_list[ii], target);
		if (found_widget && XtIsWidget(found_widget))
		{
		  return found_widget;
		}
	  }
	}
  }

  if (XtIsComposite(wid))
  {
	CompositeWidget cw = (CompositeWidget)wid;
	if (cw->composite.num_children > 0)
	{
	  for (ii = 0; ii < cw->composite.num_children; ii++)
		if (cw->composite.children[ii])
		{
		  Widget found_widget = find_menu_widget(cw->composite.children[ii], target);
		  if (found_widget && XtIsWidget(found_widget))
		  {
			return found_widget;
		  }
		}
	}
  }
  return NULL;
}


//-h- static string convert_menu_target(string& menuItem, string& menu_name)
// 2014-04-15 MEM 152945
//
// Parse menu item and find out if we should use Tools, or Tools|submenu
// the menu target. menu_name is what remains
//
static string convert_menu_target(string& menuItem, string& menu_name)
{
  string menu_target = ""; // this would be an error

  if (!menuItem.empty())
  {
	size_t found = menuItem.find('|');
	if (found == string::npos)
	{
	  // Although Motif can handle this or we could devise some default place
	  // to stick it, for now, we're going to force the user to give us the 
	  // menu path
	}
	else if (menuItem.find("Tools|") != string::npos)
	{
	  string submenu = menuItem.substr(found + 1);
	  if ((found = submenu.find('|')) == string::npos)
	  {
		menu_name = submenu; // this is the case when menuItem is Tools|name.
		menu_target = "Tools"; // default, stick it directly in Tools
	  }
	  else
	  {
		// only thing left is pulling out the submenu
		menu_name = submenu.substr(found + 1);
		menu_target = submenu.substr(0, found);
	  }
	}
  }
  return menu_target;
}

//-h- static void create_plugin_menu(Widget menubar, Widget parent)
// 2014-04-15 MEM 152945
//
// Create the 3rd party menus here.
//
static void create_plugin_menu(Widget menubar, Widget parent) 
{ 
  if (toolman)
  {
	return; // only do this once.
  }
  toolman = ToolManager::GetInstance();
  if (toolman)
  {
	// we must tell the tool manager to read the config.xml files 
	// this can only occur AFTER the tester/simulator has started
	// since it expects to find its ui.log file in the tester 
	// directory
	toolman->LoadConfigFiles();

	/// Obtain all launch points for a parent tool:
	try
	{
	  // the name passed in is case sensitive. 
	  mylaunchpoints = toolman->GetLaunchPoints("optool");
	}
	catch (std::exception& ex)
	{
	  // this is only worth knowing about if the user was expecting a launch point.
	  // most users won't be.
	  if (ex.what())
	  {
		PrintTimeMessage("%s\n", ex.what());
	  }
	}

	for (intptr_t ii = 0; ii < mylaunchpoints.size(); ii++)
	{
	  ToolManager::LaunchPoint lp = mylaunchpoints[ii];

	  // the menu item could be just the name, Tools|name, or Tools|submenu|name the menu target
	  string command = lp.GetCommand();
	  string menu_item =  lp.GetMenuItem();
	  string menu_name;

	  // parse the menu_item to find what menu we're going to stuff this in
	  string menu_target = convert_menu_target(menu_item, menu_name);

	  PrintTimeMessage("[%d] menu_target = %s menu_name = %s command = %s\n", ii,
					   menu_target.empty() ? "no menu found" : menu_target.c_str(),
					   menu_name.empty() ? "no menu name found" : menu_name.c_str(),
					   command.empty() ? "no command found" : command.c_str());

	  if (!menu_target.empty() && !menu_name.empty())
	  {
		// we search the menubar for the cascade button named menu_target
		Widget found_widget = find_menu_widget(menubar, menu_target);
		if (found_widget && XtIsWidget(found_widget) && XtIsSubclass(found_widget, xmCascadeButtonWidgetClass))
		{
		  // get menu_target cascade button's associated pulldown menu  
		  Widget submenu = NULL;
		  XtVaGetValues(found_widget, XmNsubMenuId, &submenu, NULL);
		  if (submenu && XtIsWidget(submenu))
		  {
			// NOW we can create the button in the menu.
			Cardinal ac = 0;
			Arg      args[256];
			XmString    tmp0;

			ac = 0;
			XtSetArg(args[ac], XmNrecomputeSize, False);
			ac++;
			tmp0 = XmStringCreateSimple(const_cast<char *>(menu_name.c_str()));
			XtSetArg(args[ac], XmNlabelString, tmp0);
			ac++;
			Widget thirdPartyButton = XmCreatePushButton(submenu,(String)menu_name.c_str(), /* Fix for -Wwrite-strings */
														 args,ac);
			XtManageChild(thirdPartyButton);
			XtAddCallback(thirdPartyButton, XmNactivateCallback, launch_point_callback, reinterpret_cast<XtPointer>(ii));

			/*
			 * Free any memory allocated for resources.
			 */
		     XmStringFree((XmString)tmp0);
		  }
		}
	  }
	}
  }
}
//-h- static void exit_option_callback(Widget, int i, XmToggleButtonCallbackStruct* state)
//
//  Callback for the options frame  in the Restart Tester Dialog
//
static void exit_option_callback(Widget, int i, XmToggleButtonCallbackStruct* state)
{
    // update user-selected state for this option.
    exit_options[i].user_state = state->set;

    if (i == EO_KILLTESTER)
    {
        // If the Kill Tester switch is set, we want to gray-out the Unload
        // toggle, since the user has no control over this, but we want to
        // check the box to indicate that the program will be unloaded.
        if (state->set)
        {
            if (program && program->isProgramLoaded())
            {
                XmToggleButtonSetState(exit_options[EO_UNLOAD].toggle,
                                       True, False);
                XtSetSensitive(exit_options[EO_UNLOAD].toggle, False);
            }
        }
        else
        {
            if (program && program->isProgramLoaded())
            {
                // if the Kill Tester option is deselected, we want to restore
                // the unload option to the user-selected value...
                XtSetSensitive(exit_options[EO_UNLOAD].toggle, True);
                XmToggleButtonSetState(exit_options[EO_UNLOAD].toggle,
                                       exit_options[EO_UNLOAD].user_state,
                                       False);
            }
        }
    }
}

//-h- static void exit_optool()
void exit_optool()
{
    if (program && program->isProgramRunning()) //need to make sure 'program' is not null - yux 08/18/2003
    {
       errMgr->issue(ERR_WARNING,
                       "Warning: A program is currently running \"Reset\" the program before exiting\n");
        return;
    }
    else if (exit_after_one_run)
    {
       	// removed  toolman->TerminateToolInstances(); as Todor says this is unnecessary and causes problems with AGUT

        //release_memory(); // move to cleanup() to avoid memory corruptions
        //should we kill tester here automatically too?
        exit (0);
    }
    else
    {
        show_exit_box();
    }
}

Boolean do_exit (XtPointer)
{
    switch (exit_phase)
    {
      case 0:     // This should never happen.
        break;

      case 1:
        {
            exit_phase++;
            Widget toggle = exit_options[EO_SAVE].toggle;
            if (toggle && XmToggleButtonGetState(toggle))
            {
                save_test_program();
                break;
            }

            // If save wasn't needed, just fall through to next phase...
         }
      case 2:
        {
            exit_phase++;
            Widget toggle = exit_options[EO_UNLOAD].toggle;
            if (toggle && XmToggleButtonGetState(toggle))
            {
                uic_callback( NULL, (XtPointer)"unload_test_program", NULL );
                break;
            }
            // If unload wasn't needed, just fall through to next phase...
        }
      case 3:
        {
		  // Do this BEFORE we kill the tester or toolman will complain about
		  // not being able to write to the tester directory... A LOT!
                   	// removed  toolman->TerminateToolInstances(); as Todor says this is unnecessary and causes problems with AGUT

            Widget toggle = exit_options[EO_KILLTESTER].toggle;
            if (toggle && XmToggleButtonGetState(toggle))
            {
                // optool can't exit cleanly once the tester's been killed, so
                // we'll explicitly do the cleanup now before we kill the
                // tester.
                cleanup();
                uic_callback(NULL, (XtPointer) "kill_tester", NULL);
            }
			exit(0);
        }
    }

    return True;  // Exit until AddWorkProc called for next phase
}

    //-h- static void exit_callback(Widget w, XtPointer data, XmAnyCallbackStruct * cbs)
static void exit_callback(Widget w, XtPointer data, XtPointer call_data)
{
  XmAnyCallbackStruct *cbs = (XmAnyCallbackStruct *)call_data;
  intptr_t button = reinterpret_cast<intptr_t>(data); // 32_to_64_porting

    switch (button)
    {
      case 0:  // "Exit" Button - check options and exit...
        {
            XtUnmanageChild(exit_box);
            exit_phase = 1;
            savedProgramFileisempty = False; // So that optool will not check for this again
            XtAppAddWorkProc(app_context, (XtWorkProc)do_exit, NULL);

            if (b_box_exit)
            {
                delete b_box_exit;
                b_box_exit = NULL;
            }
            //release_memory(); // move to cleanup() to avoid memory corruptions
        }

      case 1:  // "Cancel" Button - Just remove dialog box
        {
            XtUnmanageChild(exit_box);
            break;
        }
      case 2:
        {
            char help_file[MAXPATHLEN];

            const char *temp = ltx_transform_path("/ltx/help/optool/optool_exit.hlp");
            strcpy (help_file,
                    temp);
            ShowHelpFile(w, help_file, cbs->event);
            delete [] temp;
            break;
        }
    }

}

Boolean dash_loadnew_dash_diags(XtPointer)
{
   static Boolean done = False;    // flag to indicate that this has executed
   if( !tester_ready ) return True; // need to wait til tester is ready
   // when the tester is ready, the testerReady() will call this function again.
   if( done == True ) return True;  // already load, don't do anything
   done = True;

   // 2014-04-15 MEM 152945
	  create_plugin_menu(menubar, toplevel);

   if( is_new_nameprog == True ) // load new test program
   {
      if( selected_prog_load && ( selected_prog_load[0] != 0 ))
      {
         std::string loadcmd = "new_test_program ";
         loadcmd += selected_prog_load;
         if (!selected_prog_tpra.empty())
            loadcmd += " " + selected_prog_tpra;
         uic_callback( NULL, (XtPointer)loadcmd.c_str(), NULL );
      }
      else uic_callback( NULL, (XtPointer)"new_test_program Untitled", NULL );
   }
   else
   {  // if there is a -load, load it
      if( selected_prog_load && ( selected_prog_load[0] != 0 ))
      {
         std::string loadcmd = "load_test_program ";
         loadcmd += selected_prog_load;
         if (!selected_prog_tpra.empty())
            loadcmd += " " + selected_prog_tpra;
         uic_callback( NULL, (XtPointer)loadcmd.c_str(), NULL );
      }
   }

   if( diagnostics_panel == True )
      uic_callback( NULL, (XtPointer)"show_diag_panel", NULL );
   return True;
}

static Boolean initialize_proc(XtPointer)
{
    check_requirements();

    // Check the testhead variable, because it may have already been initialized
    // by calls made in the check_requirements() routine.
    if(testhead == NULL)
      init_testhead_connection(force_restart);
    init_state_notification();
    init_program_control(); 

    EVX_SESSION_TYPE sessiontype = EVX_NO_SESSION_TYPE;
    if ( program->isSessionTypeUnison() )
	sessiontype = EVX_UNISON_SESSION_TYPE;
#ifdef UNUSED_CADENCE
    else if ( program->isSessionTypeCadence() )
	sessiontype = EVX_CADENCE_SESSION_TYPE;
#endif // UNUSED_CADENCE

    PrintTimeMessage ("initialize_proc() current sessiontype = %d\n", (int)sessiontype);

    // For a tester, we need to check if there are any other existing shared memory
    // allocated in the machine and if there are any other simulators running.
    if (!is_simulator)
        check_shared_memory_and_simulators(); 
    init_diag_panel();
    init_default_dataviewer();
    // Do a final update on the tester state
    update_tester_state();
    
    // check if the session type is set, indicating that
    // a test program is already loaded 125788
#ifdef UNUSED_CADENCE
     if ( sessiontype == EVX_UNISON_SESSION_TYPE
	 || sessiontype == EVX_CADENCE_SESSION_TYPE ) 
#else
     if (sessiontype == EVX_UNISON_SESSION_TYPE)
#endif // UNUSED_CADENCE
    {
	PrintTimeMessage ("initialize_proc() handle sessiontype = %d\n", (int)sessiontype);
	update_session_state(sessiontype); //125788 
     }

    if( spawn_xterm )
    {
        char* command = const_cast<char*>("invoke_tool xterm");
        uic_callback(NULL, (XtPointer)command, NULL);
        spawn_xterm = False;
    }

    set_supported_tools();

    XtAppAddWorkProc( app_context, dash_loadnew_dash_diags, NULL );

    return True;
}

void internal_invoke_tool(pid_t* pid)
{
    char* options[100];
    int argc = 0;

    COUNT tkn_typ = tkn_get();
    while ((tkn_typ != TKN_EOL) &&
           (tkn_typ != TKN_SEMI_COLON) &&
           (argc < 99))
    {
        options[argc] = new char[strlen(tkn_cur_tok.str) + 1];
        strcpy(options[argc++], tkn_cur_tok.str);
        tkn_typ = tkn_get();
    }

    if (argc == 0)
    {
        errMgr->issue(ERR_ERROR, "\"invoke_tool\" command has no parameters");
        return;
    }

    EVXAStatus status = EVXA::OK;
    EVX_Tool tool_num;
    int len;
    HString s_msg;

    char debug_toolname[1025]; // no tool will have a name this long
    if ((argc == 1) &&
        (sscanf(options[0], "%d%n", ((int*)&tool_num), (int*)&len) == 1) &&     //SPR 161389
        (strlen(options[0]) == len))
    {
      
        PrintTimeMessage("internal_invoke for %d\n",tool_num);// 136707 MEM 2011-08-09
        const char *toolname = program->getToolName(tool_num);
        if(toolname) // 136707 MEM 2011-08-09 so we don't crash
        {
          strcpy(debug_toolname, toolname);
          info_message_timeout(10, "Starting %s...", toolname);
  
          if ( strcmp(toolname, "dataviewer") == 0 )
              internal_start_default_dataviewer();
          else
          {
          status = program->startTool(tool_num);
          s_msg = program->getStatusBuffer();        
          program->clearStatus(); // otherwise same status will be reported again
          }
        }
        else
        {
          PrintTimeMessage("No toolname was found for tool_num %d\n",tool_num); // 136707 MEM 2011-08-09
        }
    }
    else
    {
        strcpy(debug_toolname, options[0]);
        info_message_timeout(10, "Starting %s...", options[0]);
        if ( strcmp(options[0], "dataviewer") == 0 )
            internal_start_default_dataviewer();
        else
        {
        options[argc] = NULL;

        status = EVXA::startTool(options, pid);
        s_msg = EVXA::getStatusBuffer();
        EVXA::clearStatus(); // otherwise same status will be reported again
        }
    }

    if (status != EVXA::OK)
    {
        HString msg = "\"invoke_tool\" unable to invoke:\n    ";
        int msg_len = msg.length();
        for (int i = 0; i < argc; ++i)
        {
            int n = msg.length();
            if ((n - msg_len) >= 60)
            {
                msg += "\n   ";
                msg_len = n;
            }
            msg += " ";
            msg += debug_toolname;

            char statusNum[5];
            sprintf(statusNum, "%d", status);
            msg += "\nStatus is: ";
            msg += statusNum;
        }
        msg += "\n\n";
        msg += s_msg;

        errMgr->issue(ERR_ERROR,
                      "%s", (const char*)msg);

        //after issuing the error message, we should clear the status
        EVXA::clearStatus();
    }

    for (int i = 0; i < argc; ++i)
        delete [] options[i];
}

static void invoke_tool()
{
    internal_invoke_tool();
}

//-h- static Widget make_exit_box()
static Widget make_exit_box()
{
    //adjust the kill ... message for hardware mode or simulated mode
    if (is_simulator)
        exit_options[EO_KILLTESTER].label = kill_sim_msg;
    else
        exit_options[EO_KILLTESTER].label = kill_tester_msg;
    
    exit_box = CreateDialogShell(toplevel,
                                 NULL,
                                 ("Exit Operator Tool"));
    ButtonBox* b_box = new ButtonBox(exit_box);

    b_box_exit = b_box; // for later release

    b_box->addButton("Exit", NULL, exit_callback, (XtPointer) 0, true);
    b_box->addButton("Cancel", NULL, exit_callback, (XtPointer) 1);
    b_box->addButton("Help", NULL, exit_callback, (XtPointer) 2);
    XtVaSetValues(exit_box,
                  XmNdefaultButton, b_box->defaultButton,
                  NULL);

    Widget sep
        = XtVaCreateManagedWidget("separator",
                                  xmSeparatorGadgetClass, exit_box,
                                  XmNleftAttachment, XmATTACH_FORM,
                                  XmNrightAttachment, XmATTACH_FORM,
                                  XmNbottomAttachment, XmATTACH_WIDGET,
                                  XmNbottomWidget, b_box->wBox,
                                  XmNbottomOffset, 10,
                                  NULL);

    Widget frame
        = XtVaCreateManagedWidget("exit_frame",
                                  xmFrameWidgetClass, exit_box,
                                  XmNtopAttachment, XmATTACH_FORM,
                                  XmNtopOffset, 10,
                                  XmNleftAttachment, XmATTACH_FORM,
                                  XmNleftOffset, 5,
                                  XmNrightAttachment, XmATTACH_FORM,
                                  XmNrightOffset, 5,
                                  XmNbottomAttachment, XmATTACH_WIDGET,
                                  XmNbottomWidget, sep,
                                  XmNbottomOffset,  10,
                                  NULL);

    XtVaCreateManagedWidget("Exit Options",
                            xmLabelWidgetClass, frame,
                            XmNchildType, XmFRAME_TITLE_CHILD,
                            NULL);

    exit_option_frame = XtVaCreateManagedWidget("ExitOptions",
                                        xmRowColumnWidgetClass,
                                        frame,
                                        XmNtopAttachment, XmATTACH_FORM,
                                        XmNtopOffset, 10,
                                        XmNleftAttachment, XmATTACH_FORM,
                                        XmNleftOffset, 10,
                                        NULL);



    //create option toggle buttons
    for (intptr_t i = 0; i < EO_MAX; i++)
    {
        XmString xmstr
            = XmStringCreateLtoR( (char *)exit_options[i].label,
                                  XmSTRING_DEFAULT_CHARSET );
        exit_options[i].toggle
            = XtVaCreateManagedWidget(exit_options[i].name,
                                      xmToggleButtonWidgetClass,
                                      exit_option_frame,
                                      XmNlabelString, xmstr,
                                      NULL);
        XmStringFree( xmstr );
        XtAddCallback(exit_options[i].toggle, XmNvalueChangedCallback,
                      (XtCallbackProc) exit_option_callback,
                      reinterpret_cast<XtPointer>(i));
    }
        // Set default to kill tester  .MED.
    XmToggleButtonSetState(exit_options[EO_KILLTESTER].toggle, True, False);

    return (exit_box);
}

const char* makeOptionEntries(char* option)
{
    // 02-11-2005, phu - removed cadence dlog related code from this routine.

    if (!strcmp(option, "Break"))
      {
	// note this sequencing is insideous. This information is
	// only asked for once (into tkn_cur_tok?)by uic, and stays for
	// for the life of the optool. If both sessions types are 
	//  supported this code will have to change. 130727
#ifdef UNUSED_CADENCE
	if(g_session_type == EVX_CADENCE_SESSION_TYPE )
 	  {
	    return ("break_option;"
		    "Off, off;"
		    "On, on, engr;"
		    "Fail, fail, engr;"
		    "Trigger, trigger, engr");
	  }
	else  
	  {
#endif // UNUSED_CADENCE
	    return ("break_option;"
		    "Off, off;"
		    "On, on, engr;"
		    "Fail, fail, engr;"
		    "Clear, clear, engr");
#ifdef UNUSED_CADENCE
	  }
#endif // UNUSED_CADENCE
       }
    if (!strcmp(option, "Flow_Policy"))
        return ("flow_policy_option;"
                "Fast Binning, fast_binning;"
                "Run to End, run_to_end;"
                "Override Fails, override_fails, engr;"
                "Override Trigger, override_trigger, engr, envisionOnly");

    if (!strcmp(option, "Trace"))
        return ("trace_option;"
                "Off, off;"
                "On, on, engr;"
                "Fail, fail, engr;"
                "Trigger, trigger, engr");

    // Diag panel stuff

    if (!strcmp(option, "Diag_output"))
        return ("diag_output;"
                "All, all;"
                "Fails only, fail;"
                "Minimum, min");

    if (!strcmp(option, "Diag_checker"))
        return ("diag_checker;"
                "Functional, functional;"
                "Complete, complete;"
                "Diagnostic, diagnostic");

    if (!strcmp(option, "Diag_run_mode"))
        return ("diag_run_mode;"
                "Run All, all;"
                "Step Through, step;"
                "Loop Through, loop");

    if (!strcmp(option, "Diag_dlog"))
        return ("diag_dlog;"
                "Off, off;"
                "All, all;"
                "Fails Only, fails_only");	

    if (!strcmp(option, "Diag_dlist"))
        return ("diag_dlist;"
                "Off, off;"
                "All, all;"
                "Fails Only, fails_only");

    if (!strcmp(option, "Diag_stop_fail"))
        return ("diag_stop_on_fail;"
                "Continue, no;"
                "Stop, yes");

    if (!strcmp(option, "Diag_flagged_output"))
        return ("diag_flagged_output;"
                "Off, off;"
                "On, on");

    static char t[2048];
    sprintf(t, "unrecognized special option; %s, %s;", option, option);
    return t;
}

void not_implemented_yet()
{
    HString msg = "Not Implemented Yet: command \"";
    msg += tkn_cur_tok.str;
    msg += "\"";

    COUNT tkn_typ = tkn_get();
    while ((tkn_typ != TKN_EOL)  && (tkn_typ != TKN_SEMI_COLON))
    {
        msg += " ";
        msg += tkn_cur_tok.str;
        tkn_typ = tkn_get();
    }
    msg += "\"";
    info_message(msg);
}

// execute the test program immediately after load
void runAfterLoad()  // command line -run
{
   if( current_panel_mode == DiagPanelMode ) return;
   if( run_after_load == False ) return;
   uic_callback( NULL, (XtPointer)"start_program", NULL );
}

// unload after one run
void unloadAfterRun() // command line -release and -unload
{
   if( current_panel_mode == DiagPanelMode ) return;
   if( exit_after_one_run == 0 ) return;
   uic_callback( NULL, (XtPointer)"unload_test_program", NULL );
}

// exit after unload
void exitAfterUnload() // command line -release and -exit
{
   if( current_panel_mode == DiagPanelMode ) return;
   if( exit_after_one_run == 1 )  // it is unload only
      uic_callback( NULL, (XtPointer)"exit_optool", NULL );
}

// check all unknow arguments before propagate to envif to see if it really is
// an envif command line argument
// args -- command line argument list of optool
// args_index -- index for argument list of optool
// max_args   -- total number of arguments of optool
// envif_args -- arguments to propagate to envif
// envif_args_index -- index of envif arguments
static int verify_commandline_for_envif( char* args[], int* args_index,
                                         int max_args, char** envif_args,
                                         int envif_args_index )
{
   if(( strcmp( args[*args_index], "-datalog" ) == 0 ) ||
      ( strcmp( args[*args_index], "@datalog" ) == 0 ))
   {
      envif_args[envif_args_index] = new char[9];
      strcpy( envif_args[envif_args_index], "-datalog" );
      envif_args[envif_args_index+1] = new char[9];
      if((( *args_index + 1 ) < max_args ) &&
         ( args[*args_index+1][0] != '-' ) && ( args[*args_index+1][0] != '@' ))
      {
         *args_index += 1;
         if(( strcmp( args[*args_index], "off" ) == 0 ) ||
            ( strcmp( args[*args_index], "on" ) == 0 ) ||
            ( strcmp( args[*args_index], "fail" ) == 0 ))
         {
            strcpy( envif_args[envif_args_index+1], args[*args_index] );
            return 2;
         }
      }
      strcpy( envif_args[envif_args_index+1], "off" );
      return 2;
   }
   else if(( strcmp( args[*args_index], "-tpaflag" ) == 0 ) ||
           ( strcmp( args[*args_index], "@tpaflag" ) == 0 ))
   {
      envif_args[envif_args_index] = new char[9];
      strcpy( envif_args[envif_args_index], "-tpaflag" );
      envif_args[envif_args_index+1] = new char[7];
      if((( *args_index + 1 ) < max_args ) &&
         ( args[*args_index+1][0] != '-' ) && ( args[*args_index+1][0] != '@' ))
      {
         *args_index += 1;
         if(( strcmp( args[*args_index], "load" ) == 0 ) ||
            ( strcmp( args[*args_index], "demand" ) == 0 ))
         {
            strcpy( envif_args[envif_args_index+1], args[*args_index] );
            return 2;
         }
      }
      strcpy( envif_args[envif_args_index+1], "demand" );
      return 2;
   }
   else if(( strcmp( args[*args_index], "-storedstate" ) == 0 ) ||
           ( strcmp( args[*args_index], "@storedstate" ) == 0 ))
   {
      envif_args[envif_args_index] = new char[12];
      strcpy( envif_args[envif_args_index], "-storedstate" );
      envif_args[envif_args_index+1] = new char[4];
      if((( *args_index + 1 ) < max_args ) &&
         ( args[*args_index+1][0] != '-' ) && ( args[*args_index+1][0] != '@' ))
      {
         *args_index += 1;
         if(( strcmp( args[*args_index], "off" ) == 0 ) ||
            ( strcmp( args[*args_index], "on" ) == 0 ))
         {
            strcpy( envif_args[envif_args_index+1], args[*args_index] );
            return 2;
         }
      }
      strcpy( envif_args[envif_args_index+1], "off" );
      return 2;
   }
   else if(( strcmp( args[*args_index], "-paramcheck" ) == 0 ) ||
           ( strcmp( args[*args_index], "@paramcheck" ) == 0 ))
   {
      envif_args[envif_args_index] = new char[12];
      strcpy( envif_args[envif_args_index], "-paramcheck" );
      envif_args[envif_args_index+1] = new char[4];
      if((( *args_index + 1 ) < max_args ) &&
         ( args[*args_index+1][0] != '-' ) && ( args[*args_index+1][0] != '@' ))
      {
         *args_index += 1;
         if(( strcmp( args[*args_index], "off" ) == 0 ) ||
            ( strcmp( args[*args_index], "on" ) == 0 ))
         {
            strcpy( envif_args[envif_args_index+1], args[*args_index] );
            return 2;
         }
      }
      strcpy( envif_args[envif_args_index+1], "off" );
      return 2;
   }
   else if( strcmp( args[*args_index], "-AutoProfiler" ) == 0 )
   {
      envif_args[envif_args_index] = new char[ strlen( args[*args_index] ) + 1];
      strcpy( envif_args[envif_args_index], args[*args_index] );
      if((( *args_index + 1 ) < max_args ) &&
         ( args[*args_index+1][0] != '-' ) && ( args[*args_index+1][0] != '@' ))
      {
         *args_index += 1;
         envif_args[envif_args_index+1] = new char[ strlen( args[*args_index] ) + 1];
         strcpy( envif_args[envif_args_index+1], args[*args_index] );
         return 2;
      }
      return 1;
   }
   //pass -nopattern to envif
   else if ( strcmp( args[*args_index], "-nopattern" ) == 0 )
   {
       envif_args[envif_args_index] = new char[ strlen( args[*args_index] ) +1];
       strcpy( envif_args[envif_args_index], args[*args_index] );
       return 1;
   }
   else if(( strcmp( args[*args_index], "-axis" ) == 0 ) ||
           ( strcmp( args[*args_index], "-bin" ) == 0 ) ||
           ( strcmp( args[*args_index], "-capture" ) == 0 ) ||
           ( strcmp( args[*args_index], "-comfiguration" ) == 0 ) ||
           ( strcmp( args[*args_index], "-package" ) == 0 ) ||
           ( strcmp( args[*args_index], "-c++test" ) == 0 ) ||
           ( strcmp( args[*args_index], "-expression" ) == 0 ) ||
           ( strcmp( args[*args_index], "-flow" ) == 0 ) ||
   // removed hardware UOX 12/08/2010 MEM SPR 132575
           ( strcmp( args[*args_index], "-levels" ) == 0 ) ||
           ( strcmp( args[*args_index], "-log" ) == 0 ) ||
           ( strcmp( args[*args_index], "-method" ) == 0 ) ||
           ( strcmp( args[*args_index], "-microflow" ) == 0 ) ||
           ( strcmp( args[*args_index], "-objectmanager" ) == 0 ) ||
           ( strcmp( args[*args_index], "-pattern" ) == 0 ) ||
           ( strcmp( args[*args_index], "-patternsequence" ) == 0 ) ||
//           ( strcmp( args[*args_index], "-photo" ) == 0 ) ||
           ( strcmp( args[*args_index], "-plotdata" ) == 0 ) ||
           ( strcmp( args[*args_index], "-plotview" ) == 0 ) ||
           ( strcmp( args[*args_index], "-spec" ) == 0 ) ||
           ( strcmp( args[*args_index], "-test" ) == 0 ) ||
           ( strcmp( args[*args_index], "-trigger" ) == 0 ) ||
           ( strcmp( args[*args_index], "-wafermap" ) == 0 ) ||
           ( strcmp( args[*args_index], "-waveform" ) == 0 ) ||
           ( strcmp( args[*args_index], "-waveformcell" ) == 0 ) ||
           ( strcmp( args[*args_index], "-diags" ) == 0 ) ||
           ( strcmp( args[*args_index], "@axis" ) == 0 ) ||
           ( strcmp( args[*args_index], "@bin" ) == 0 ) ||
           ( strcmp( args[*args_index], "@capture" ) == 0 ) ||
           ( strcmp( args[*args_index], "@comfiguration" ) == 0 ) ||
           ( strcmp( args[*args_index], "@package" ) == 0 ) ||
           ( strcmp( args[*args_index], "@c++test" ) == 0 ) ||
           ( strcmp( args[*args_index], "@expression" ) == 0 ) ||
           ( strcmp( args[*args_index], "@flow" ) == 0 ) ||
           // removed hardware UOX 12/08/2010 MEM SPR 132575
           ( strcmp( args[*args_index], "@levels" ) == 0 ) ||
           ( strcmp( args[*args_index], "@log" ) == 0 ) ||
           ( strcmp( args[*args_index], "@method" ) == 0 ) ||
           ( strcmp( args[*args_index], "@microflow" ) == 0 ) ||
           ( strcmp( args[*args_index], "@objectmanager" ) == 0 ) ||
           ( strcmp( args[*args_index], "@pattern" ) == 0 ) ||
           ( strcmp( args[*args_index], "@patternsequence" ) == 0 ) ||
//           ( strcmp( args[*args_index], "@photo" ) == 0 ) ||
           ( strcmp( args[*args_index], "@plotdata" ) == 0 ) ||
           ( strcmp( args[*args_index], "@plotview" ) == 0 ) ||
           ( strcmp( args[*args_index], "@spec" ) == 0 ) ||
           ( strcmp( args[*args_index], "@test" ) == 0 ) ||
           ( strcmp( args[*args_index], "@trigger" ) == 0 ) ||
           ( strcmp( args[*args_index], "@wafermap" ) == 0 ) ||
           ( strcmp( args[*args_index], "@waveform" ) == 0 ) ||
           ( strcmp( args[*args_index], "@waveformcell" ) == 0 ) ||
           ( strcmp( args[*args_index], "@diags" ) == 0 ))
   {
      envif_args[envif_args_index] = new char[strlen( args[*args_index] )+1];
      strcpy( envif_args[envif_args_index], args[*args_index]);
      envif_args[envif_args_index][0] = '-';
      return 1;
   }
   // argument for led
   else if(( strcmp( args[*args_index], "-o" ) == 0 ) ||
           ( strcmp( args[*args_index], "-no" ) == 0 ) ||
           ( strcmp( args[*args_index], "-sp" ) == 0 ) ||
           ( strcmp( args[*args_index], "-nsp" ) == 0 ) ||
           ( strcmp( args[*args_index], "-dm" ) == 0 ) ||
           ( strcmp( args[*args_index], "-ndm" ) == 0 ) ||
           ( strcmp( args[*args_index], "-invisible" ) == 0 ) ||
           ( strcmp( args[*args_index], "-fd" ) == 0 ) ||
           ( strcmp( args[*args_index], "-nfd" ) == 0 ) ||
           ( strcmp( args[*args_index], "-b" ) == 0 ) ||
           ( strcmp( args[*args_index], "-nb" ) == 0 ) ||
           ( strcmp( args[*args_index], "-chku" ) == 0 ) ||
           ( strcmp( args[*args_index], "-nchku" ) == 0 ) ||
           ( strcmp( args[*args_index], "-chkx" ) == 0 ) ||
           ( strcmp( args[*args_index], "-nchkx" ) == 0 ) ||
           ( strcmp( args[*args_index], "-fu" ) == 0 ) ||
           ( strcmp( args[*args_index], "-nfu" ) == 0 ) ||
           ( strcmp( args[*args_index], "-np" ) == 0 ) ||
           ( strcmp( args[*args_index], "-batch" ) == 0 ) ||
           ( strcmp( args[*args_index], "-nbatch" ) == 0 ) ||
           ( strcmp( args[*args_index], "-mm" ) == 0 ) ||
           ( strcmp( args[*args_index], "-cmd" ) == 0 ) ||
           ( strcmp( args[*args_index], "-dr" ) == 0 ) ||
           ( strcmp( args[*args_index], "-ndr" ) == 0 ) ||
           ( strcmp( args[*args_index], "-de" ) == 0 ) ||
           ( strcmp( args[*args_index], "-nde" ) == 0 ) ||
           ( strcmp( args[*args_index], "-di" ) == 0 ) ||
           ( strcmp( args[*args_index], "-ndi" ) == 0 ) ||
           ( strcmp( args[*args_index], "-dp" ) == 0 ) ||
           ( strcmp( args[*args_index], "-ndp" ) == 0 ) ||
           ( strcmp( args[*args_index], "-dcd" ) == 0 ) ||
           ( strcmp( args[*args_index], "-ndcd" ) == 0 ) ||
           ( strcmp( args[*args_index], "-fsp" ) == 0 ) ||
           ( strcmp( args[*args_index], "-dsp" ) == 0 ) ||
           ( strcmp( args[*args_index], "-da" ) == 0 ) ||
           ( strcmp( args[*args_index], "-nda" ) == 0 ) ||
           ( strcmp( args[*args_index], "-dmr" ) == 0 ) ||
           ( strcmp( args[*args_index], "-ndmr" ) == 0 ) ||
           ( strcmp( args[*args_index], "-dmw" ) == 0 ) ||
           ( strcmp( args[*args_index], "-ndmw" ) == 0 ) ||
           ( strcmp( args[*args_index], "-tm" ) == 0 ) ||
           ( strcmp( args[*args_index], "-ntm" ) == 0 ) ||
           ( strcmp( args[*args_index], "-dsq" ) == 0 ) ||
           ( strcmp( args[*args_index], "-dpn" ) == 0 ) ||
           ( strcmp( args[*args_index], "-ndpn" ) == 0 ) ||
           ( strcmp( args[*args_index], "-ddseg" ) == 0 ) ||
           ( strcmp( args[*args_index], "-nddseg" ) == 0 ) ||
           ( strcmp( args[*args_index], "-?" ) == 0 ) ||
           ( strcmp( args[*args_index], "-atl" ) == 0 ) ||
           ( strcmp( args[*args_index], "-atln" ) == 0 ) ||
           ( strcmp( args[*args_index], "-nobj" ) == 0 ) ||
           ( strcmp( args[*args_index], "-nsave" ) == 0 ) ||
           ( strcmp( args[*args_index], "-save" ) == 0 ) ||
           ( strcmp( args[*args_index], "-dwdgt" ) == 0 ) ||
           ( strcmp( args[*args_index], "-ndwdgt" ) == 0 ) ||
           ( strcmp( args[*args_index], "-nwiz" ) == 0 ) ||
           ( strcmp( args[*args_index], "-dtime" ) == 0 ))
   {
      envif_args[envif_args_index] = new char[strlen( args[*args_index] )+1];
      strcpy( envif_args[envif_args_index], args[*args_index]);
      return 1;
   }
   else if(( strcmp( args[*args_index], "-wd" ) == 0 ) ||
           ( strcmp( args[*args_index], "-sm" ) == 0 ) ||
           ( strcmp( args[*args_index], "-ato" ) == 0 ) ||
           ( strcmp( args[*args_index], "-r" ) == 0 ) ||
           ( strcmp( args[*args_index], "-I" ) == 0 ))
   {
      envif_args[envif_args_index] = new char[5];
      strcpy( envif_args[envif_args_index], args[*args_index] );
      if((( *args_index + 1 ) < max_args ) &&
         ( args[*args_index+1][0] != '-' ) && ( args[*args_index+1][0] != '@' ))
      {
         *args_index += 1;
         int len = strlen( args[*args_index] );
         envif_args[envif_args_index+1] = new char[len + 1];
         strcpy( envif_args[envif_args_index+1], args[*args_index] );
         return 2;
      }
      return 1;
   }
   else if (strcmp(args[*args_index], "-isTC") == 0)
   {
       envif_args[envif_args_index] = new char[6];
       strcpy(envif_args[envif_args_index], args[*args_index]);
       return 1;
   }
   else if (strcmp( args[*args_index], "-tpra" ) == 0)
   {
      envif_args[envif_args_index] = new char[strlen(args[*args_index] ) + 1];
      strcpy( envif_args[envif_args_index], args[*args_index] );
      int nextIdx = *args_index + 1;
      if (nextIdx  < max_args && args[nextIdx][0] != '-' && args[nextIdx][0] != '@')
      {
         *args_index += 1;
         envif_args[envif_args_index + 1] = new char[strlen(args[*args_index]) + 1];
         strcpy(envif_args[envif_args_index + 1], args[*args_index]);
         return 2;
      }
      return 1;
   }
   
   return 0;
}

//-h- static void parse_command_line(int argc, char* argv[])
//
//       argc   - number of command_line arguments
//       argv[] - list of command line arguments
// Parses the command line arguments
static void parse_command_line(int argc, char* argv[])
{
   int num_unknown_args = 0;
   Boolean ok = (restricted_user_mode != ProductionUserMode);

   char *arg_flag = new char[argc];  // added for SPR LTXun12296; duan 08-08-00
   char *argv_tmp[256];  // added for SPR LTXun12296; duan 08-08-00

   for( int i=0; i<argc; i++)  // added for LTXun12296
   {
      argv_tmp[i] = new char[strlen(argv[i])+1];
      strcpy(argv_tmp[i],argv[i]);
      arg_flag[i]='Y';
   }


   for( int ii = 1; ii < argc; ii++ )
   {
      int n = strlen( argv[ii] );

      if(( n == 1 ) && ( *argv[ii] == '-' )) continue; // ignore "-"

      if( strncmp( argv[ii], "-production", n ) == 0 ) // -prod
         selected_user_mode = ProductionUserMode;
      else if( strncmp( argv[ii], "-simulator", n ) == 0 ) // -sim
      {  // engineer only, default is tester when on a tester else username_sim
          if(ok)
          {
              is_simulator = True;                           // JT 09-24-98
              if((( ii+1 ) < argc ) && ( *argv[ii+1] != '-' ) &&
                 ( *argv[ii+1] != '@' ))
                  selected_tester = argv[++ii];
              else
                  selected_tester = user_sim_name;
          }
          else
              fprintf( stderr, "optool: Warning: User %s is not authorized to use option %s. Option ignored.\n",
                       (username) ? username : "unknown user", argv[ii] );

      }
      else if( strncmp( argv[ii], "-timeout", n ) == 0 ) // -timeout
      {

          arg_flag[ii] = 'N';  // added for LTXun12296
          if((( ii+1 ) < argc ) && ( *argv[ii+1] != '-' ) &&
              ( *argv[ii+1] != '@' ))
          {
              arg_flag[ii+1] = 'N';  // added for LTXun12296

              selected_timeout = atoi(argv[++ii]);
              fprintf( stderr, "optool: Warning: Using non-default timeout '%d' seconds\n",selected_timeout);
          }
          else if ( (( ii+1 ) < argc ) && (*argv[ii+1] == '@' ) )
                        // added for LTXun12296
          {
              arg_flag[++ii] = 'N';
              selected_timeout = 20;
          }
          else
              selected_timeout = 20;
      }
      else if( strcmp( argv[ii], "-uic" ) == 0) // -uic
      {  // default is optool.uic
          if(ok)
          {
              if((( ii+1 ) < argc ) && ( *argv[ii+1] != '-' ) &&
                 ( *argv[ii+1] != '@' ))
                  selected_uic_file = argv[++ii];
          }
          else
              fprintf( stderr, "optool: Warning: User %s is not authorized to use option %s. Option ignored.\n",
                       (username) ? username : "unknown user", argv[ii] );

      }
      else if(( strcmp( argv[ii], "-nwiz" ) == 0 ) || // -nowhiz
               ( strcmp( argv[ii], "-nowiz" ) == 0) ||
               ( strncmp( argv[ii], "-nowhizzer", n ) == 0 ))
          if(ok)
              show_whizzer = False;
          else
              fprintf( stderr, "optool: Warning: User %s is not authorized to use option %s. Option ignored.\n",
                       (username) ? username : "unknown user", argv[ii] );

      else if( strncmp( argv[ii], "-nodataviewer", n ) == 0 )
         show_dataviewer = False;
      else if( strcmp( argv[ii], "-debug" ) == 0 )
      {
         char* f;
         if((( ii+1 ) < argc ) && ( *argv[ii+1] != '-' ) &&
            ( *argv[ii+1] != '@' ))
            f = argv[++ii];
         else
            f = NULL;
         PrintTimeMessages( f, False );
         if( num_unknown_args == 0 ) unknown_args = new char*[argc - ii + 1];
         unknown_args[num_unknown_args] = new char[7];
         strcpy( unknown_args[num_unknown_args++], "-debug" );
      }
      else if( strcmp( argv[ii], "-debug_c" ) == 0 )
      {
         char* f;
         if((( ii+1 ) < argc ) && ( *argv[ii+1] != '-' ) &&
            ( *argv[ii+1] != '@' ))
            f = argv[++ii];
         else
            f = NULL;
         PrintTimeMessages( f, True );
         if( num_unknown_args == 0 ) unknown_args = new char*[argc - ii + 1];
         unknown_args[num_unknown_args] = new char[7];
         strcpy( unknown_args[num_unknown_args++], "-debug" );
      }
      else if( strcmp( argv[ii], "-load" ) == 0 )  // JT 09-24-98 -load
      {
         if((( ii+1 ) < argc ) && ( *argv[ii+1] != '-' ) &&
            ( *argv[ii+1] != '@' ))
            selected_prog_load = argv[++ii]; // file to be load
      }
      else if( strcmp( argv[ii], "-tpra" ) == 0 )
      {
         if((( ii+1 ) < argc ) && ( *argv[ii+1] != '-' ) &&
            ( *argv[ii+1] != '@' ))
            selected_prog_tpra = argv[++ii]; // tpra file to be used for -load
      }
      else if( strcmp( argv[ii], "-new" ) == 0 )
      {
         is_new_nameprog = True;
         if((( ii+1 ) < argc ) && ( *argv[ii+1] != '-' ) &&
            ( *argv[ii+1] != '@' ))
            selected_prog_load = argv[++ii]; // program name for new program
      }
      else if(( strcmp( argv[ii], "-release" ) == 0 ) || // exit optool after
              ( strcmp( argv[ii], "@release" ) == 0 ) || // one run
              ( strcmp( argv[ii], "-exit" ) == 0 ))
         exit_after_one_run = 1;
      else if( strcmp( argv[ii], "-unload" ) == 0 ) // unload after one run
      {
         if( exit_after_one_run == 0 ) // -exit or -release
            exit_after_one_run = 2;
      }
	  else if( strcmp( argv[ii], "-kill" ) == 0 ) // kill on exit 151889 MEM 2014-02-17
	  {
		 kill_no_ask = True;
	  }
      else if(( strcmp( argv[ii], "-run" ) == 0 ) || // run immediately after
              ( strcmp( argv[ii], "@run" ) == 0 ))   // load
         run_after_load = True;
      else if(( strcmp( argv[ii], "-diags" ) == 0 ) ||
              ( strcmp( argv[ii], "@diags" ) == 0 ))
         diagnostics_panel = True; // show diagnostics panel
      else if( strcmp( argv[ii], "-compile" ) == 0 )
         selected_compile_method = 1;
      else if( strcmp( argv[ii], "-restart" ) == 0 )
         force_restart = True;
      else if( strcmp( argv[ii], "-xterm" ) == 0 )
          spawn_xterm = True;
      else // handle all unrecognized command line args
      {
         if( num_unknown_args == 0 ) unknown_args = new char*[argc - ii + 1];
         int good = verify_commandline_for_envif( argv, &ii, argc, unknown_args,
                                                  num_unknown_args );
         if( good > 0 ) num_unknown_args += good;
         else fprintf( stderr, "optool: Warning: Unknown option [%s] "
                          "ignored.\n", argv[ii] );
      } // else
   }
   if( unknown_args ) unknown_args[ num_unknown_args ] = (char*)0;

//  Following code is added to get rid of -t[imeout] from argv so that Motif
//  won't be confused by -t or -ti, which will change the widget title by Motif.
//  The same thing may be applied to other command arguments if needed. duan 08-08-00
   argc_new = argc;
   for (int i0=1, j0=1; i0<argc; i0++)
   {
      if (arg_flag[i0] == 'N')
         argc_new--;
      else
         strcpy(argv[j0++],argv_tmp[i0]);
   }

   for (int k=0;k<argc;k++)
      delete [] argv_tmp[k];
   delete[] arg_flag;  // end of the added code for LTXun12296.

   char *dbgfile = getenv("DEBUG_OPTOOL");
   if (dbgfile) {
      fprintf(stderr, "DEBUG_OPTOOL enabled: %s\n", dbgfile);
      PrintTimeMessages(dbgfile, False);
   }
}

//-h- static void print_help(const char* prog_path)
//
//       prog_path - command line argv[0]
// Called for -help argument. Prints help text to stderr. Needs to be done.
static void print_help(const char* prog_path)
{
   const char* p = strrchr(prog_path, '/');
   if (!p) p = prog_path;
   else ++p;

   fprintf( stderr, "Usage : optool [-prod] [-head number_of_head] [-sim "
            "sim_name] [-uic uic_file]\n        [-nowhiz] [-nodataviewer] "
            "[-debug file_name] [-new program_name]\n        [-load "
            "program_name] [-nopattern] [-run] [-unload] [-exit] [-datalog opt]\n"
			"        [-kill] [-compile] [-timeout seconds]\n");
   fprintf( stderr, "  -prod         -- start in production mode\n" );
   fprintf( stderr, "  -head         -- number of heads, default is 1\n" );
   fprintf( stderr, "  -sim          -- simulation mode, default is tester when"
            " on a tester.  If\n                   sim_name is given, set it to"
            " sim_name, otherwise it is set to\n                   "
            "<username>_sim.\n" );
   fprintf( stderr, "  -uic          -- default is optool.uic.  If uic_file is "
            "given, use uic_file.\n" );
   fprintf( stderr, "  -nowhiz       -- no uic whizzer\n" );
   fprintf( stderr, "  -nodataviewer -- no dataviewer\n" );
   fprintf( stderr, "  -debug        -- start in debug mode, if file_name is "
            "given, print debug\n                   messages to file_name, if "
            "not, print them to standard output\n" );
   fprintf( stderr, "  -new          -- load new test program.  If program_name"
            " is given, name the\n                   new program program_name."
            "\n" );
   fprintf( stderr, "  -load         -- load test program\n" );
   fprintf( stderr, "  -nopattern    -- skip loading pattern\n" );
   fprintf( stderr, "  -run          -- run test program after load\n" );
   fprintf( stderr, "  -unload       -- unload after one run\n" );
   fprintf( stderr, "  -exit         -- unload and exit after one run\n" );
   fprintf( stderr, "  -restart      -- restart the tester automatically without prompting\n");
   fprintf( stderr, "  -datalog      -- set EVX_Dlog when opt is on, off, "
            "or fail\n" );
   fprintf( stderr, "  -compile      -- auto-compile all the Dynamic-Linked "
            "Library files in .eva\n" );
   fprintf( stderr, "  -timeout      -- set timeout, default is 20 seconds\n" );
   fprintf( stderr, "  -kill         -- automatically unload and kill tester\n");
   exit(0);
}

static void row_attach_kludge(const char *id)
{
    if (!id)
	return;

    Widget status = uic->statusAreaWidget(id);
    if (!status)
        return;

    WidgetList children;
    Cardinal num_children;
    XtVaGetValues(XtParent(status),
                  XmNchildren, &children,
                  XmNnumChildren, &num_children,
                  NULL);
    if (num_children != 2)
        return;

    Widget label = NULL;
    for (Cardinal i = 0; i < num_children; ++i)
    {
        if (XmIsLabel(children[i]))
        {
            label = children[i];
            break;
        }
    }
    if (!label)
        return;

    const int position = 100/6;
    XtVaSetValues(label,
                  XmNrightPosition, position,
                  NULL);
    XtVaSetValues(status,
                  XmNleftPosition, position,
                  NULL);
}

static void program_button_align_kludge()
{
    Widget status = uic->statusAreaWidget("Program");
    if (!status)
        return;

    WidgetList children;
    Cardinal num_children;
    XtVaGetValues(XtParent(status),
                  XmNchildren, &children,
                  XmNnumChildren, &num_children,
                  NULL);

    Widget pb = NULL;
    for (Cardinal i = 0; i < num_children; ++i)
    {
        if (XmIsPushButton(children[i]))
        {
            pb = children[i];
            break;
        }
    }
    if (!pb)
        return;

    XtVaSetValues(pb,
                  XmNalignment, XmALIGNMENT_END,
                  NULL);
}

Boolean raise_if_managed(Widget child)
{
    if (!XtIsManaged(child))
        return False;

    Widget p = XtParent(child);
    Display* d = XtDisplay(p);
    Window w = XtWindow(p);
    XRaiseWindow(d, w);
    XWindowAttributes xwa;
    if (XGetWindowAttributes(d, w, &xwa) && xwa.map_state == IsViewable)
        XSetInputFocus(d, w, RevertToNone, CurrentTime);
    return True;
}

Boolean set_busy_cursor(Boolean new_state)
{
    static Boolean current_state = False;

    if ((work_area == NULL) || (new_state == current_state))
        return False;

    if (new_state)
    {
        if (current_panel_mode == DiagPanelMode)
            return False;
        else
            put_hourglass(work_area);
    }
    else
        take_hourglass(work_area);

    current_state = new_state;
    return True;
}

// reset panel and main window heights when contents of panel has changed.
void set_panel_height()
{
    XtWidgetGeometry  geometry;
    Dimension height, width, bw;
    int new_mw_height, mw_max_height;

    XtVaGetValues(uic_panel, XmNheight, &height, NULL);
    XtQueryGeometry(uic_panel, NULL, &geometry);
    if (height == geometry.height)
        return;

    XtVaSetValues(uic_panel,
                  XmNheight, geometry.height,
                  XmNpaneMinimum, geometry.height,
                  XmNpaneMaximum, geometry.height,
                  NULL);

    XtVaGetValues(toplevel,
                  XmNwidth, &width,
                  XmNborderWidth, &bw,
                  XmNmaxHeight, &mw_max_height,
                  NULL);

    new_mw_height = (int) mw_max_height + ((int) geometry.height - (int) height);

    XtVaSetValues(toplevel,
                  XmNmaxHeight, new_mw_height,
                  NULL);

    //    unconstrainShellSizeOnce(toplevel);
    XtResizeWidget(toplevel, width, new_mw_height, bw);
}

// -h- void post_new_panel(const char *panel_name)
// post new panel and adjust main window height based on new panel height.
void post_new_panel(const char *panel_name)
{
    XtWidgetGeometry  geometry;
    Dimension height, width, bw;
    int new_mw_height, mw_max_height;

    XtVaGetValues(uic_panel, XmNheight, &height, NULL);

    uic->post(panel_name, NULL, 0, NULL, NULL);

    XtQueryGeometry(uic_panel, NULL, &geometry);
    if (height == geometry.height)
        return;

    XtVaSetValues(uic_panel,
                  XmNheight, geometry.height,
                  XmNpaneMinimum, geometry.height,
                  XmNpaneMaximum, geometry.height,
                  NULL);

    XtVaGetValues(toplevel,
                  XmNwidth, &width,
                  XmNborderWidth, &bw,
                  XmNmaxHeight, &mw_max_height,
                  NULL);

    new_mw_height = (int) mw_max_height + ((int) geometry.height - (int) height);

    XtVaSetValues(toplevel,
                  XmNmaxHeight, new_mw_height,
                  NULL);

    // unconstrainShellSizeOnce(toplevel);
    XtResizeWidget(toplevel, width, new_mw_height, bw);
}


void uic_callback(Widget w, XtPointer command_string, XtPointer cbs)
{
    char cmd[MAX_LINE_SIZE];
    STS sts;

    uic_widget = (w) ? w : toplevel;
    uic_callback_struct = (XmAnyCallbackStruct*)cbs;

    str_expand_from_env ((char*)command_string, cmd, sts);
    if (!sts.ok())
    {
        errMgr->issue(ERR_WARNING,
                      "uic_callback(): error expanding command: \"%s\":\n   %s",
                      command_string, sts.msg());
        return;
    }

    tkn_set_line(cmd);
    COUNT tkn_typ = tkn_get();

    while (tkn_typ != TKN_EOL)
    {
        if (!dispatch_command(tkn_cur_tok.str))
           break;
        tkn_typ = tkn_get();
        while (tkn_typ == TKN_SEMI_COLON)
            tkn_typ=tkn_get();
    }
}

//-h- static void show_exit_box()
static void show_exit_box()
{
    Boolean newbox = False;

    // LTXun14913
    // Check if all items will be dimmed out.
    // If they will, no need to bring up the exit box. Exit directly.
    //always show it in new process model (R12) - yux 02/20/2004
    //changed to check if tester is killed (or being killed), if so,
    //just exit
    /*if ( (!is_simulator) && !(program && program->isProgramLoaded()
            && (strcmp(username, lot_user) == 0)) )
    {
        if (exit_box)
            XtUnmanageChild(exit_box);
        if (b_box_exit)
            delete b_box_exit;
        release_memory();
        exit (0);
    }*/

    if (!exit_box)
    {
        exit_box = make_exit_box();
        newbox = True;
    }

// SPR LTXun11590 [dls] Check if program file is empty.
    if ( savedProgramFileisempty )
    {
        char pb1_label[] = "Continue";
        char pb2_label[] = "Cancel";
        char msg[] = "program was not saved successfully last time.\n"
                     "Continue to exit with a risk of losing modified data?";
        const char *ans = NULL;
        XtUnmanageChild( exit_box );
        ans = errMgr->question(ERR_WARNING,
                             pb1_label, // option 1
                             pb2_label, // option 2
                             NULL,      // option 3
                             pb2_label, // default
                             msg);
        if (ans && strcmp(ans, pb2_label) == 0) // cancel requested
            return;
    }
// end SPR LTXun11590 [dls]
    if (newbox)// Save initial default states...
        for (int i = 0; i < EO_MAX; i++)
            exit_options[i].user_state
                = XmToggleButtonGetState(exit_options[i].toggle);

    // Begin with toggles set to the user's last selected states...
    for (int i = 0; i < EO_MAX; i++)
        XmToggleButtonSetState(exit_options[i].toggle,
                               exit_options[i].user_state,
                               False);

    //R12 starts tester as owned by the user, normally when exit optool also
    //should give option for the user to kill the tester - yux 02/20/2004
    /*if (!is_simulator) // only allow kill-on-exit for simulators.
    {
        XtSetSensitive(exit_options[EO_KILLTESTER].toggle, False);
        XmToggleButtonSetState(exit_options[EO_KILLTESTER].toggle, False, False);
    }*/

    //don't make extra program-> calls which can hang optool until get reply, use already
    //existing information - yux 04/09/2004
    if ((program && load_status == Loaded) /*program loaded*/
        //in R12 (new process model), a different user can not even connect to tester
        //started by other, so we don't need check user, call program->getLotInformation
        //can hang optool (a better way could be to check owner of the tester processes)
        // && (strcmp(username, program->getLotInformation(EVX_LotUser)) ==  0))
        && (strcmp(username, lot_user) ==  0))
    {
        const char* path = program->getProgramPath();
        if (new_program
            || ((is_program_modified() && access(path, W_OK) == 0)))
        {
            XtSetSensitive(exit_options[EO_SAVE].toggle, True);
        }
        else
        {
            XtSetSensitive(exit_options[EO_SAVE].toggle, False);
            XmToggleButtonSetState(exit_options[EO_SAVE].toggle, False, False);
        }

        if (XmToggleButtonGetState(exit_options[EO_KILLTESTER].toggle))
        {
            XtSetSensitive(exit_options[EO_UNLOAD].toggle, False);
            XmToggleButtonSetState(exit_options[EO_UNLOAD].toggle, True, False);
        }
        else
            XtSetSensitive(exit_options[EO_UNLOAD].toggle, True);
    }
    else
    {
        XtSetSensitive(exit_options[EO_SAVE].toggle, False);
        XmToggleButtonSetState(exit_options[EO_SAVE].toggle, False, False);
        XtSetSensitive(exit_options[EO_UNLOAD].toggle, False);
        XmToggleButtonSetState(exit_options[EO_UNLOAD].toggle, False, False);
    }

    //on tester, depends on if permission control is used, if used
    //unload program/kill tester options should be automatically selected
    //and disabled (greyed out so user can not deselect the options)
    if (!is_simulator)
    {
        if (kill_tester_permission_ctrl_enabled())
        {
            XmToggleButtonSetState(exit_options[EO_KILLTESTER].toggle, True, True); //selected
            //pass True to call the callback, which will takes care of setting up Unload option automatically
            XtSetSensitive(exit_options[EO_KILLTESTER].toggle, False); //selected and not active
        }
        else
        {
            //this is to deal with the case where the permission control is removed while optool
            //is up (we don't want it's old state to stay)
            XmToggleButtonSetState(exit_options[EO_KILLTESTER].toggle, exit_options[EO_KILLTESTER].user_state, True); //default selected
            XtSetSensitive(exit_options[EO_KILLTESTER].toggle, True); //make active
        }
    }
    
	// 151889 MEM 2014-02-17
	if (kill_no_ask)
	{
	  // make sure that we don't try to unload the test program
	  // when none is loaded. Otherwise, we'll get into an endless loop
	  Widget toggle = exit_options[EO_UNLOAD].toggle;	  
	   if (toggle)
	   {
		 XmToggleButtonSetState(toggle, (program && program->isProgramLoaded()), False);
		 XtSetSensitive(toggle, False);
	   }

	   toggle = exit_options[EO_KILLTESTER].toggle;	  
	   if (toggle)
	   {
		 XmToggleButtonSetState(toggle, True, False);
		 XtSetSensitive(toggle, False);
	   }
	}

    //raise the box at the end, after all necessary processing is done - yux 04/09/2004
    if (! raise_if_managed(exit_box))
        XtManageChild(exit_box);

}

//-h- void show_prod_panel()
static void show_prod_panel()
{
    // restore summary stream which was disabled in diagnostics panel...
    if (current_panel_mode == DiagPanelMode)
        restore_client_streams();

    current_panel_mode = ProductionPanelMode;
    post_new_panel("prodPanel");
    uic->setSensitivity("diagGroup", (Boolean) False);
    uic->setSensitivity("noDiagGroup", (Boolean) True);
    if (program && program->isProgramLoaded())
        uic->setSensitivity("prod_prg_loaded", (Boolean) True);

    if(selected_user_mode != ProductionUserMode)
    {
        uic->manageButtonGroup("engr");
        uic->manageButtonGroup("prod_btn");
        if (diagnostics_panel) // SPR165818 sbadalya
        {
            uic->manageButtonGroup("diag_panel_btn");
        }
    }

    turn_off_non_session_tools(); // internally checks if this is unison mode and turns envision only tools off
}

#define OS_KEY "LTX ENVISION++ SOFTWARE"   //the keyword to detect OS line in log 
const char *reggrep = "/bin/grep";
#ifdef LINUX_TARGET
const char *xpggrep = "/bin/grep";
#else
const char *xpggrep = "/usr/xpg4/bin/grep";
#endif
const char *pscmd   = "/bin/ps";

static void check_user_mismatch()
{
    //first check if tester is started (just check nicmond process)
    TEXT cmd[256] = "";
    sprintf(cmd, "%s -elf | %s %s | %s -v grep | %s nicmond",
            pscmd, reggrep, selected_tester, reggrep, reggrep);
    FILE *fp = popen((const char*)cmd, "r");
    if (!fp)
        return;
    char result[256] = "";
    fgets(result, 256, fp);
    pclose(fp); //we don't need it now
    if (!*result) //nothing
    {
        return; //no nicmond process exists for this tester, no need to check)
    }
                    
    TEXT service_file[PATH_MAX] = "";
    const char *ltxHome = getenv("LTXHOME");
    if (!ltxHome)
        ltxHome = getenv("LTX");
    if (!ltxHome)
        ltxHome = "/ltx";
    snprintf(service_file,PATH_MAX,  "%s/testers/%s/ports/%s", ltxHome, selected_tester, get_service_name(eDspif));
    struct stat sfstat;
    if (stat((const char *)service_file, &sfstat) == 0 && sfstat.st_uid != getuid()) //not the same user
    {
        char buf_passw[1024];
        int rc;
        struct passwd password;
        struct passwd *upass;

        rc = getpwuid_r(sfstat.st_uid, &password, buf_passw, 1024, &upass);

        if (upass == NULL)
        {
            if (rc != 0)
                errno = rc;
        }

        //if it's owned by 'ltx', which means old model, allow try connect? Or it does not matter since OS mismatch
        
        char pb1_label[] = "Restart Tester";
        char pb2_label[] = "Exit";
        char msg[512] = "";
        sprintf(msg, "You are trying to connect to tester '%s', which was started by user '%s'.\n"
                "\nYou will not be able to load a test program without restarting the tester.\n",
                selected_tester, (upass && upass->pw_name) ? upass->pw_name : "unknown");
            
        const char *p = NULL;
        if (kill_tester_permission_allowed(selected_tester))
            p = errMgr->question(ERR_WARNING,
                             pb1_label, // option 1
                             pb2_label, // option 2
                             NULL,      // option 3
                             pb2_label, // default exit
                             msg);
        else
            p = errMgr->question(ERR_WARNING,
                             pb2_label, // option 1
                             NULL,      // option 2
                             NULL,      // option 3
                             pb2_label, // default exit
                             msg);
            
        if (strcmp(p, pb2_label) == 0) //exit
            exit(0);

        if (strcmp(p, pb1_label) == 0) //restart tester
        {  
          // Initialize the testhead connection with a forced restart.
          // This will result in the restart tester box being displayed, 
          // and the testhead connection will be initialized so that the restart won't
          // fail in this scope.
          init_testhead_connection(TRUE);
        }
    }
}

static void check_os_compatibility()
{
    //the purpose of this check is to make sure we are not trying to connect
    //to an older release tester that does not talk with this process because of
    //communication data format change (e.g. R12 optool can not talk to R11 nicif),
    //We do the check by looking for any old process model only tester processes associated
    //with this tester, this include: tcif/tc/pifcomm/Ev_exec

    const char *pattern = "-e tcif -e pifcomm -e Ev_exec";
    char cmd[256] = "";
    sprintf(cmd, "%s -elf | %s %s |%s -v grep | %s %s",
            pscmd,
            reggrep, selected_tester, reggrep,
            xpggrep, pattern);

    FILE *fp = popen((const char *)cmd, "r");
    if (!fp) //shouldn't happen
        return;

    char results[256] = ""; //choose random size to read
    fgets(results, 256, fp);
    if (*results) //has stuff, we don't even need to read it out
    {
        //fprintf(stderr, "Check tester processes: %s\n", results);
        pclose(fp);
        //now read the tester nicmond log file for tester OS
        char tester_os[100] = "";
        char nicmond_log[PATH_MAX] = "";
        const char *ltxHome = getenv("LTXHOME");
        if (!ltxHome)
            ltxHome = getenv("LTX");
        if (!ltxHome)
            ltxHome = "/ltx";
        snprintf(nicmond_log, PATH_MAX, "%s/testers/%s/log/nicmond.log", ltxHome, selected_tester);
        fp = fopen(nicmond_log, "r");
        if (!fp)
            strcpy(nicmond_log, "Unknown OS");
        else
        {
            char line[256] = "";
            char* l;
            while (fgets(line, 256, fp))
            {
                line[strlen(line) - 1] = '\0'; //change newline to null terminate
                if (strstr(line, OS_KEY))
                {
                    strtok_r(line, ":", &l); //get the keyword
                    char *os = strtok_r(NULL, " \t:", &l); //get the OS
                    if (os)
                        strcpy(tester_os, os);
                    else
                        strcpy(tester_os, "Unknown_OS");
                    break;
                }
            }
            fclose(fp);
        }

        //restart tester is allowed if permission is allowed
        char pb1_label[] = "Restart Tester";
        char pb2_label[] = "Exit";
        char msg[512] = "";
        sprintf(msg, "You are using optool from an OS that is not functionally compatible with the OS\n"
                "the tester is currently running (%s).", tester_os);
        const char *p = NULL;
        if (kill_tester_permission_allowed(selected_tester))
        {
            strcat(msg, " Please restart tester first.");
            p = errMgr->question(ERR_WARNING,
                             pb1_label, // option 1
                             pb2_label, // option 2
                             NULL,      // option 3
                             pb2_label, // default
                                 msg);
        }
        else
            p = errMgr->question(ERR_WARNING,
                             pb2_label, // option 1
                             NULL,      // option 2
                             NULL,      // option 3
                             pb2_label, // default
                             msg);
        
        if (strcmp(p, pb2_label) == 0)
            exit(1);
        else if (strcmp(p, pb1_label) == 0) //restart tester
          {
            // Initialize the testhead connection with a forced restart.
            // This will result in the restart tester box being displayed, 
            // and the testhead connection will be initialized so that the restart won't
            // fail in this scope.
            init_testhead_connection(TRUE);
          }
    }
    else //just close
        pclose(fp);
}

static void check_requirements()
{
    // Check OS before checking for user mismatch. Otherwise, the user check will catch the "ltx"
    // username mismatch and request a restart before we ever get to report the os mismatch.
    check_os_compatibility();
    check_user_mismatch();
}

static bool alreadyAdded(char strArr[][MAX_USERNAME_LEN], int size, const char *str)
{
    assert(size >= 0);
    
    if (!str)
        return false;

    for (int i = 0; i < size; i++)
        if (strArr[i] && strcmp(str, strArr[i]) == 0)
            return true;

    return false;
}


static void check_shared_memory_and_simulators()
{
    FILE *fd;
    char buf[MAX_MESSAGE_LEN] = "";
    char envif_users[MAX_CHECK_ARRAY_SIZE][MAX_USERNAME_LEN]   = {"", "", "", "", ""};
    char testers[MAX_CHECK_ARRAY_SIZE][MAX_USERNAME_LEN] = {"", "", "", "", ""};
    char simulators_list[MAX_CHECK_ARRAY_SIZE][MAX_USERNAME_LEN] = {"", "", "", "", ""};
    char unix_cmd[128], comment[128];
    char *ptr;
    STS sts;
    int noIssues = 1, noEnvifs = 0, noSimulators = 0;

    const char *problem_statement = 
        "Optool detected the following problem(s):";
    const char *session_resources_issue = 
        ". Unused Session Resources Issue:\n"
        "    It appears that the following users still have previous session resources\n"
        "    allocated in this tester:\n";
    const char *simulators_issue = 
        ". Existing Active Simulators Issue:\n"
        "    The following simulators are currently running on this node:\n";
    
    const char *advice = 
        "These issues can affect the tester's performance because they use the system's\n"
        "resources (i.e., memory & cpu) and should be resolved before starting a new\n"
        "session. You may choose to continue with your session but you might encounter\n"
        "some performance problems later.\n\n"
        "You may try to stop the simulators and/or remove previous session resources\n"
        "by using the command:\n"
        "    restart_tester -k <tester_or_simulator_name>.\n"
        "If this does not resolve the issue, you will need to have the previous user(s)\n"
        "of the tester/simulator log in and terminate their simulators and sessions\n" 
        "using the restart_tester command.\n";
    
    // get a list of envifs currently running on this tester, their respective
    // users and the testers they belong to.
    sprintf(unix_cmd, "/bin/ps -e -o fname,user,args| grep \\^envif |"
            " grep ' %s '| /bin/awk '{print $2 \" \" $6}' | sort", selected_tester);

    if ((fd = popen(unix_cmd, "r")))
    {
        noEnvifs = 0;
        const char *envif_owner = 0;
        bool programIsLoaded = program->isProgramLoaded();
        
        if (programIsLoaded)
            envif_owner = program->getUserName();
        
        while ((fscanf(fd, "%23s", envif_users[noEnvifs]) != EOF) 
               && noEnvifs < MAX_CHECK_ARRAY_SIZE)
        {
            fscanf(fd, "%23s", testers[noEnvifs]); // must valid

            // case 1: no program loaded in this tester
            if (!programIsLoaded)
            {
                if (!alreadyAdded(envif_users, noEnvifs, envif_users[noEnvifs]))
                    noEnvifs++;
            }
            else  // case 2: a program is loaded in this tester
            {
                // If this is not the same user, warn it
                if (envif_owner==NULL || strcmp(envif_owner, envif_users[noEnvifs]) != 0)
                {
                    if (!alreadyAdded(envif_users, noEnvifs, envif_users[noEnvifs]))
                        noEnvifs++;
                }
            }
        }            
        pclose(fd);
        fd = 0; 
    }

    // get a list of simulators that are currently running in this tester
    sprintf(unix_cmd, "/bin/ps -e -o fname,args| grep \\^nicmond"
            "| /bin/awk '{print $4}' | grep -v \\^%s$", selected_tester);
    
    if ((fd = popen(unix_cmd, "r")))
    {
        while ((fscanf(fd, "%23s", simulators_list[noSimulators]) != EOF)
               && noSimulators < 5)
            noSimulators++;
            
        pclose(fd);
        fd = 0; 
    }
    
    // Assemble the warning message and display it
    ptr = buf; 
    sprintf(ptr, "\n%s\n", problem_statement);
    ptr = &buf[strlen(buf)]; 
    
    if (noEnvifs)
    {
        sprintf(ptr, "\n%d%s", noIssues++, session_resources_issue);
        sprintf(comment, "Detected users owning session resources"
                " while no program is currently loaded in the tester: ");
        
        for (int i = 0; i < noEnvifs; i++)
        {
            ptr = &buf[strlen(buf)];
            sprintf(ptr, "%-8s%s\n", "",  envif_users[i]);
            strcat(comment, envif_users[i]);
            if (i != noEnvifs - 1)
                strcat(comment, ", ");
        }
        
        ptr = &buf[strlen(buf)];
        log_event((char *)selected_tester, "session", "info", "optool", comment, &sts, selected_head);
    }
    
    if (noSimulators)
    {
        sprintf(ptr, "\n%d%s", noIssues++, simulators_issue);
        strcpy(comment, "Detected simulators running on this tester: ");
        
        for (int i = 0; i < noSimulators; i++)
        {
            ptr = &buf[strlen(buf)];
            sprintf(ptr, "%-8s%s\n", "", simulators_list[i]);
            strcat(comment, simulators_list[i]);
            if (i != noSimulators - 1)
                strcat(comment, ", ");
        }
        ptr = &buf[strlen(buf)];
        log_event((char *)selected_tester, "session", "info", "optool", comment, &sts, selected_head);
    }
    
    sprintf(ptr,"\n%s", advice);
    
    if (noEnvifs || noSimulators)
    {
        char cont_label[] = "Continue";
        char exit_label[] = "Exit";
        const char *answer      = errMgr->question(ERR_WARNING, cont_label,
                                             exit_label, NULL, exit_label, (char *)buf);
        if (!strcmp(answer, exit_label))
        {
            exit (1);
        }
    }
    
    return;
}


/*-h- static void check_tester()
 *
 * Check to see that a tester directory for the tester or simulator exists and
 * that the selected head number is valid.
 */
static void check_tester()
{
    char *tester_path = get_tester_path((char *)selected_tester, is_simulator);
    user_config_struct* config = NULL;
    STS sts;
    int num_heads = 2;                          // number of tester heads

    if (!tester_path)
    {
        errMgr->issue(ERR_FATAL,
                      "Unable to locate configuration information for %s %s.\n",
                      is_simulator ? "simulator" : "tester",
                      selected_tester);
        exit(1);
    }

    read_user_config(tester_path, config, &sts);
    if(sts.ok())
      {
        digCrate = config->digital_crate;
      }

    if (config == NULL)
    {
        errMgr->issue(ERR_FATAL,
                      "Could not open user config  files.\n");
        exit(1);
    }

    num_heads = config->head_count;

    PrintTimeMessage ("%s: Located head count of %d\n",
                      application_name, num_heads);

    if (selected_head > num_heads)
    {
        errMgr->issue(ERR_FATAL,
                      "Specified head number (%d) is unavailable on tester %s.\n",
                      selected_head, selected_tester);
        exit(1);
    } 
}

/*-h- static void exit_handler(int sig)
 *
 * Handle the signals
 */
#ifdef __cplusplus
extern "C"
{
#endif
static void exit_handler(int sig)
{
    char *sig_buf = (char *)evx_signal_name(sig);
    char comment[MAX_PNAME]="None";
    STS sts;
    
    if (sig != SIGTERM)
    {
        fprintf(stderr,"\nCaught %s, generating report and exiting.<ltx/optool>\n",sig_buf);

        log_event(selected_tester, "crash", sig_buf, "optool", ltx_path, &sts);
        if (!sts.ok())
            fprintf(stderr,"%s\n",sts.msg());

        sts.clear();
        sprintf(comment,"optool received %s signal",sig_buf);
        log_event_detail(selected_tester, "optool",  Cosmos::FileUtil::getTargetName().c_str(), NULL, comment, &sts);
        if (!sts.ok())
            fprintf(stderr,"%s\n",sts.msg());
    }
	if (toolman)
	{
              	// removed  toolman->TerminateToolInstances(); as Todor says this is unnecessary and causes problems with AGUT

	}
    exit(sig);
}

extern pid_t utlrt_pid; // in ProgramControl.cxx

void
checkForUtlrtExit(XtPointer ,
                  XtIntervalId*	/* id */)
{
    
    // reap zombie child
    pid_t p;
    int status;
    STS sts;

    while ((p=waitpid(-1, &status, WNOHANG)) > 0)
    {
        if (p == utlrt_pid && program && program->isProgramLoaded())
        {
            char buf[80];
            sprintf (buf, "Utlrt crashed", p);
            log_event(selected_tester, "exit", "child", "optool", buf, &sts);
        }
    }
}

void childSigCatcher(int /* the_sig */)
{
    // If this child was utlrt, we want to update the display
    // to reflect that a program is no longer loaded. That's 
    // more than should be done in a signal handler, though so
    // set a timout callback and do it in the main loop
    if (app_context)
        XtAppAddTimeOut(app_context,
            1, // interval 1 mS
            &checkForUtlrtExit,
            nullptr);
}

#ifdef __cplusplus
}
#endif

/*-h- static void optool_add_signal_handlers(void)
 *
 *  Add the signal handlers
 */
static void optool_add_signal_handlers(void)
{
    signal(SIGPIPE, SIG_IGN);

    signal (SIGABRT,    exit_handler);
    signal (SIGALRM,    exit_handler);
    signal (SIGBUS,     exit_handler);
    signal (SIGFPE,     exit_handler);
    signal (SIGHUP,     exit_handler);
    signal (SIGILL,     exit_handler);
    signal (SIGIOT ,    exit_handler);
    signal (SIGSEGV,    exit_handler);
    signal (SIGSYS,     exit_handler);
    signal (SIGTERM,    exit_handler);
    signal (SIGCHLD,    childSigCatcher);
}

static void start_datavision(void)
{
    char dv_path[MAXPATHLEN];
    char command[MAXPATHLEN];
    char *dv_root = getenv("DVROOT_DIR");

    if (dv_root)
        snprintf(dv_path,MAXPATHLEN, "%s/datavision/bin/ldv", dv_root);
    else  // for compatibility with older dataVision releases...
        sprintf(dv_path, "/usr/datavision/bin/ldv");

    if (access(dv_path, X_OK) == 0)
    {
        snprintf(command, MAXPATHLEN, "invoke_tool %s", dv_path);
        uic_callback(NULL, (XtPointer)command, NULL);
    }
    else
    {
        HString msg = "Unable to start ";
        msg += dv_path;
        msg += "...\n\n";
        msg += "To run dataVision, the following conditions must be true:\n\n";
        msg += "    1.  dataVision must be installed on your system or network.\n\n";
        msg += "    2.  The DVROOT_DIR environment variable must be set to\n";
        msg += "    point to the directory where datavision is installed.\n\n";
        msg += "    3.  The VNI_DIR environment variable must be set to\n";
        msg += "    $DVROOT_DIR/datavision/vni.\n\n";
        msg += "    4.  The appropriate setup script ($VNI_DIR/ipt/bin/iptsetup.sh\n";
        msg += "    or $VNI_DIR/ipt/bin/iptsetup.csh) must be sourced.\n";

        errMgr->issue(ERR_ERROR,
                      "%s", (const char*)msg);
    }
}

/*
 * RealTimeStats can be started with or without a test program loaded. But, we must pass the simulator.
 */
static void start_rts(void)
{
  // when a test program is NOT loaded, then we use this function directly.
  // The reason for doing it differently is if we are using the U2E bridge, then we
  // want legacy to handle this. But, we also want this to work if we don't have a 
  // program loaded.
  if (program == NULL ||  !program->isProgramLoaded())
  {
    PrintTimeMessage ("starting_rts directly\n");
    char *arg_list[4] = {0, 0, 0, 0};
    int argcnt = 0;

    arg_list[argcnt++] = const_cast<char*>("realTimeStats");

    arg_list[argcnt++] = const_cast<char*>("-tester");
    arg_list[argcnt++] = const_cast<char*>(selected_tester);

    pid_t pid;
    info_message_timeout(10, "Starting RealTimeStats tool...");
    
    if (EVXA::startTool(arg_list, &pid) != EVXA::OK)
    {
        HString msg = "Unable to start RealTimeStats tool because: \n    ";
        msg += EVXA::getStatusBuffer();
        errMgr->issue(ERR_ERROR,"%s", (const char*)msg);
    }
  }
  else if(program)
  {
    EVXAStatus status = EVXA::OK;
    size_t len;
    HString s_msg;
    char debug_toolname[1025]; // no tool will have a name this long

    PrintTimeMessage ("starting_rts letting legacy start rts\n");
    const char *toolname = program->getToolName(EVX_rts);
    if(toolname == NULL)
    {
      PrintTimeMessage ("starting_rts toolname is NULL\n");
      return;
    }
    PrintTimeMessage ("starting_rts toolname is %s\n", toolname);

    strcpy(debug_toolname, toolname);
    info_message_timeout(10, "Starting %s...", toolname);

    status = program->startTool(EVX_rts);
    s_msg = program->getStatusBuffer();        
    program->clearStatus(); // otherwise same status will be reported again

    if (status != EVXA::OK)
    {
        HString msg = "\"invoke_tool\" unable to invoke:\n    ";
        int msg_len = msg.length();
        int n = msg.length();
        if ((n - msg_len) >= 60)
        {
            msg += "\n   ";
            msg_len = n;
        }
        msg += " ";
        msg += debug_toolname;

        char statusNum[5];
        sprintf(statusNum, "%d", status);
        msg += "\nStatus is: ";
        msg += statusNum;
        msg += "\n\n";
        msg += s_msg;

        errMgr->issue(ERR_ERROR,
                      "%s", (const char*)msg);

        //after issuing the error message, we should clear the status
        EVXA::clearStatus();
    }
  }
}

/*-h- static void uic_system_cmd(void)
 *
 *  Allows users to  create customized UIC files with explict system calls. This 
 *  can be useful in starting scripts within xterm windows, etc. Anything accessible
 *  to the system can be executed using the UIC "system" syntax.
 */
static void uic_system_cmd(void)
{
  char system_cmd[MAX_LINE_SIZE] = "";
  int stat = 0;
  strcpy(system_cmd, tkn_rest_line());
  tkn_set_line(""); //clear the buffer

  stat = system(system_cmd);

  if ( stat != 0) // execute the command as a unix shell command
    info_message("uic system cmd failed: \"%s\" (code %i)", system_cmd, stat);
}

/*-h- static void do_send_now(void)
 *
 * Creates or touches the send_now file that is used to make the tester archive
 * daemon send the data immediately, even if it is not yet the designated time.
 *
 */
static void do_send_now(void)
{
    // First make sure that the tester archive daemon is actually running and
    // if not, let them know that nothing will be sent.
    char invokeLine[MAX_LINE_LEN+1];
    if (MAX_LINE_LEN < snprintf(invokeLine, MAX_LINE_LEN, 
                            "/bin/ps -elf | /bin/grep tad-%s | /bin/grep -v grep > /dev/null", selected_tester)) {
    // We got here because we can't build the command, this should never happen, 
    // but we never want to overrun a text buffer
    errMgr->issue(ERR_ERROR, "Unable to build the ps/grep command to check for the tad process.\n\
Please report this to LTX.\nCannot Send Tester Archive Data Now.");
    return;
    }

    int sys_result = system(invokeLine);


    if (sys_result != 0) {
    errMgr->issue(ERR_ERROR, "It seems that the Tester Archive process is not running.\n\
It may not be configured properly, or it may not be set up at all.\n\
Consult the Tester Archive chapter of the Factory Automation Interfaces Manual\n\
and/or contact LTX for assistance.\n\
No data will be sent.");
    return;
    }

    // Now ask them if they really mean to do it
    // We use char*'s here because the ErrorWidgetOutput class wants the pointers 
    // for the option and the default option to be identical.
    const char *yes_str = "Yes";
    const char *no_str = "No";
    const char *p = errMgr->question(ERR_INFO,
                               yes_str, // option 1
                               no_str,  // option 2
                               NULL,  // option 3
                               no_str,  // default
                               "Continuing will cause the Tester Archive data to be sent immediately.\n\nDo you really want to send the tester archive data now?");

    char answer[4]; // holds Yes or No, max 4 chars;
    strcpy(answer, p);

    if (!strcmp(answer,"Yes")) {
    // create or touch the file
        char sendNowFile[MAX_PATH_LEN+1];
        if (MAX_PATH_LEN < snprintf(sendNowFile, MAX_PATH_LEN, "%s/%s/%s",
                                    get_tester_path((char *)selected_tester, is_simulator), 
                                    ARCHIVE_DIR_NAME, ARCHIVE_SEND_NOW_FILE)) {
            // We got here because we can't build the file name, this should never happen, 
            // but we never want to overrun a text buffer
                errMgr->issue(ERR_ERROR, "Unable to build the send_now file name.\n\
Please report this to LTX.\nCannot Send Tester Archive Data Now.");
                return;
        }
        
        struct stat stat_buf;
        if (stat(sendNowFile, &stat_buf) != 0) {
            // need to create the file open enough so that all users can later
            // touch it.
            mode_t holdMask = umask(0);
            int fId = creat(sendNowFile, 0666);
            umask(holdMask);
            if (fId == -1) {
                char szError[1024];
                errMgr->issue(ERR_ERROR, "Cannot create file %s.\n%s\n\
Tester Archive Data will not be sent now.", sendNowFile, strerror_r(errno, szError, 1024)); 
                return;
            }
            if (close(fId) != 0) {
                char szError[1024];
                errMgr->issue(ERR_ERROR, "Cannot close file %s.\n%s\n\
Tester Archive Data may not be sent now.", sendNowFile, strerror_r(errno, szError, 1024)); 
                return;
            }
        }
        else {
            // need to modify the file's time (touch it)
            if (utime(sendNowFile, NULL) != 0) {
                char szError[1024];
                errMgr->issue(ERR_ERROR, "Cannot touch file %s\n%s\n\
Tester Archive Data will not be sent now.", sendNowFile, strerror_r(errno, szError, 1024)); 
                return;
    
            }
        }
    }
    return;
}

static void do_setexpression(void)
{
    TEXT        exp_name[MAX_LINE_SIZE];
    TEXT       *next_char;
    TEXT        widg[MAX_LINE_SIZE];
    TEXT        value[MAX_LINE_SIZE];
    int         vallen;
    HString msg = "set_exp: Unable to set Expression \n";


    COUNT tkn_typ = tkn_get();

    if  ( tkn_typ == TKN_EOL || tkn_typ == TKN_COMM )
        msg += "Expression name missing";

    program->clearStatus();
    while ( tkn_typ != TKN_EOL && tkn_typ != TKN_COMM )
    {
        strcpy (exp_name,tkn_cur_tok.str);  // Expression

        tkn_typ = tkn_get();

        strcpy (widg, tkn_cur_tok.str);     // Get Widget name

        tkn_typ = tkn_get();
        strcpy (value, tkn_cur_tok.str);    //Expression Value

        vallen = strlen(value);
        value[vallen - 1] = '\0';

        next_char = (TEXT *)program->setExpression(exp_name, &value[1]);

        if (program->getStatus() != EVXA::OK)
        {
           if (program->getStatus() == EVXA::ILLEGAL_EXPR_TYPE)
                msg += " Can not set arrays";
           else if (program->getStatus() == EVXA::ILLEGAL_EXPR_VALUE)
                msg += " Illegal Expression Value";
           else
                msg += program->getStatusBuffer();
           errMgr->issue(ERR_ERROR,
                               "%s", (const char*)msg);
           msg = "";
           uic->setStatusArea(widg,"" );

           tkn_typ = tkn_get();
           break;
        }
        else
           uic->setStatusArea(widg, &value[1] );

        // Reset the line based on what we were returned
        tkn_set_line(next_char);

        // advance the token so we're looking at the next variable
        tkn_typ = tkn_get();
    }
}

void do_check_tester_config()
{
  check_tester_config(uic_widget, uic_callback_struct->event);
}

//-h- void save_geometries()
//
//  Method to get the current tool geometry and send it off to
//  xclasslib/x_geometry.cxx for saving.
//
void save_geometries()
{

 FILE *fp;
 std::string reply;
 char buf[MAXPATHLEN];

 // If the console is there, make sure the print goes to the console
 if ( (fp = fopen("/dev/console", "a+")) )
     {
     reply = save_position(toplevel);
     strcpy( buf, reply.c_str() );
     fprintf(fp, "%s", &buf[0] );
     fclose(fp);
     }
 else // No console, no message
     reply = save_position(toplevel);

}


//-h- static void initialize_environment()
//
//  This function will hammer out all of the initial environment settings
//   that optool and the lower level libraries will need to perform before
//   entering the AppMainLoop.  Further initialization, which may require
//   graphical interaction with the user, will happen in check_environment(),
//   which is called within initialize_proc().
//
static void initialize_environment()
{
    // Set LTX_TESTER.
    static char ltx_tester_var[MAXPATHLEN]= "";
    strcpy(ltx_tester_var, "LTX_TESTER=");
    strcat(ltx_tester_var, selected_tester);
    putenv(ltx_tester_var);
  
    // Set the HEAD environment variable - LTXun12792
    static char headenv[7] = "";
    sprintf(headenv, "HEAD=%d", selected_head);
    putenv(headenv);

    // Setup the XFILESEARCHPATH and XUSERFILESEARCHPATH for optool.
    // This is so optool find its own app-default file if started without
    // using launcher.

    void updateENVDebugLibrary( int the_reset = 0 );
    updateENVDebugLibrary();

    EVXA::initEnv();

    evxSetFilesearchPath((char *)EVXA::getLtxhome());

    return;
}

// The following code was added to deal with the greying out of some menu buttons 
// when in unison mode. We have to create a button group which is turned off when
// in unison mode.

// these are globals that we pass into the interface and should be held for
// the life of the tool.
const char ** envisionTools;
int numEnvisionTools = 0;

void init_envision_only()
{
  envisionTools = new const char *[12];

  // 0
  // 1
  envisionTools[numEnvisionTools] = "show_trigger_box"; // ActiveObject Menu
  numEnvisionTools++;

  // 2
  char * buffer = new char[20];
  memset(buffer, 0, 20);
  sprintf(buffer, "invoke_tool %d", EVX_method);  // methodTool from DevelopmentMenu
  envisionTools[numEnvisionTools] = buffer; 
  numEnvisionTools++;

  // 3
  buffer = new char[20];
  memset(buffer, 0, 20);
  sprintf(buffer, "invoke_tool %d", EVX_microflow);  //MicroFlowTool from Flow menu
  envisionTools[numEnvisionTools] = buffer; 
  numEnvisionTools++;

  // 4
  buffer = new char[20];
  memset(buffer, 0, 20);
  sprintf(buffer, "invoke_tool %d", EVX_trigger);   // Trigger tool from Flow menu
  envisionTools[numEnvisionTools] = buffer; 
  numEnvisionTools++;

  // 5
  buffer = new char[20];
  memset(buffer, 0, 20);
  sprintf(buffer, "invoke_tool %d", EVX_objectmanager);  //objectManagerTool from Flow menu
  envisionTools[numEnvisionTools] = buffer; 
  numEnvisionTools++;

  // 6
  // 136707 MEM 2011-08-09 Added
  buffer = new char[20];
  memset(buffer, 0, 20);
  sprintf(buffer, "invoke_tool %d", EVX_config);  //configureation tool
  envisionTools[numEnvisionTools] = buffer; 
  numEnvisionTools++;

  // 7
  // 136707 MEM 2011-08-09 Added
  buffer = new char[20];
  memset(buffer, 0, 20);
  sprintf(buffer, "invoke_tool %d", EVX_awt);  // awt
  envisionTools[numEnvisionTools] = buffer; 
  numEnvisionTools++;

  // 8
  // 146870 MEM 2013-02-12 Added
  buffer = new char[20];
  memset(buffer, 0, 20);
  sprintf(buffer, "invoke_tool %d", EVX_pseq);  // PatternSequenceTool
  envisionTools[numEnvisionTools] = buffer; 
  numEnvisionTools++;

  // 9
  // 146870 MEM 2013-02-12 Added
  buffer = new char[20];
  memset(buffer, 0, 20);
  sprintf(buffer, "invoke_tool %d", EVX_waveform);  // WaveformTool
  envisionTools[numEnvisionTools] = buffer; 
  numEnvisionTools++;

  // 10
  // 146870 MEM 2013-02-12 Added
  buffer = new char[20];
  memset(buffer, 0, 20);
  sprintf(buffer, "invoke_tool %d", EVX_wfcell);  // WaveformCellTool
  envisionTools[numEnvisionTools] = buffer; 
  numEnvisionTools++;

  // 11
  // 146870 MEM 2013-02-12 Added
  envisionTools[numEnvisionTools] = "show_pattern_map_box"; // ActiveObject Menu
  numEnvisionTools++;
}


// The following code was added to deal with the greying out of some menu buttons 
// when in unison mode. We have to create a button group which is turned off when
// in unison mode.

// these are globals that we pass into the interface and should be held for
// the life of the tool.
const char ** unisonTools;
int numUnisonTools = 0;

// can't do this until after uic has been instantiated.
// 136707 2011-08-05 MEM turns out that if you do this after instantiation, you never
// get the group created. So instead, I've updated the optool.uic file to have 
// show_limittable_box in prog_load and unisionOnly groups. 
void init_unison_only()
{
  unisonTools = new const char *[6];

  unisonTools[numUnisonTools] = "show_limittable_box"; // ActiveObject Menu
  numUnisonTools++;
  unisonTools[numUnisonTools] = "show_flow_control_box"; // check box on the menu
  numUnisonTools++;

}

// The following code was added to deal with the greying out of some menu buttons 
// when in unison mode. We have to create a button group which is turned off when
// in unison mode.

// these are globals that we pass into the interface and should be held for
// the life of the tool.
const char ** qualModeTools;
int numQualModeTools = 0;

// can't do this until after uic has been instantiated.
// 136707 2011-08-05 MEM turns out that if you do this after instantiation, you never
// get the group created. So instead, I've updated the optool.uic file to have 
// show_limittable_box in prog_load and unisionOnly groups. 
void init_qual_mode()
{
  qualModeTools = new const char *[6];

  qualModeTools[numQualModeTools] = "unload_test_program"; // ActiveObject Menu
  numQualModeTools++;

}

// 136707 MEM 2011-08-09
// these are globals that we pass into the interface and should be held for
// the life of the tool.
const char ** awtTool = NULL;
int numAwtTools = 0;
void init_awt_supported()
{
  awtTool = new const char *[6];

  char * buffer = new char[20];
  memset(buffer, 0, 20);
  sprintf(buffer, "invoke_tool %d", EVX_awt);  // AWT
  awtTool[numAwtTools] = buffer; 
  numAwtTools++;
}

// 136707 MEM 2011-08-09
// these are globals that we pass into the interface and should be held for
// the life of the tool.
const char ** rtsTool = NULL;
int numRtstTools = 0;
void init_rts_supported()
{
  rtsTool = new const char *[6];
  rtsTool[numRtstTools] = "start_rts"; 
  numRtstTools++;
}

// 136707 MEM 2011-08-09
// we grey these out depending upon whether a program is loaded and if running legacy, which version
void set_supported_tools()
{
  // at the time of this writing, RTS and AWT are available in R15.8.X and UOX. 
  // to support the legacy bridge, we must be able to detect when
  // RTS and AWT are available.
  // The way we do this is if the toolname returned is NULL, then we say it is not
  // supported. 
  bool isProgramLoaded = false;
  const char * toolname = NULL;
  if(program)
  {
    toolname = program->getToolName(EVX_awt);
    isProgramLoaded = program->isProgramLoaded();  
  }
//   PrintTimeMessage ("set_supported_tools() awt = %s\n",  toolname?toolname:"Is NULL");
  uic->setSpecialCriteria("awtSupported", awtTool, numAwtTools);
  uic->setSensitivity("awtSupported", toolname != NULL && isProgramLoaded); // Only available when program IS loaded

  if(program)
  {
    toolname = program->getToolName(EVX_rts);
  }
//   PrintTimeMessage ("set_supported_tools() rts = %s\n",  toolname?toolname:"Is NULL");
  uic->setSpecialCriteria("rtsSupported", rtsTool, numRtstTools);
  uic->setSensitivity("rtsSupported", toolname != NULL || !isProgramLoaded); // available when program is NOT loaded

  if (isProgramLoaded && kill_no_ask)
  {
	uic->setSpecialCriteria("qual_mode", qualModeTools, numQualModeTools);
	uic->setSensitivity("qual_mode", False); // Never available in qual mode
  }

}

int main(int argc, char* argv[])
{    
    errMgr = new ErrorManager("EVX Operator Tool");
    if ((argc == 2) && !strcmp(argv[1], "-help"))
        print_help(argv[0]);

    atexit(cleanup);

    // Determine user mode
    base_user_mode();

    user_sim_name = (char*) default_sim_name();

    if ((default_tester_name = DefaultTesterName()))
    {
        // We are running on a tester
        selected_tester = default_tester_name;
        is_simulator = False;
    }
    else
    {
        selected_tester = user_sim_name;
        is_simulator = True;
    }

    username = strdup(get_username());
// not used:   user_dir = strdup(get_user_directory());

    if (!default_tester_name &&
        !((restricted_user_mode == AnyUserMode) || sim_authorized))
    {
        errMgr->issue(ERR_FATAL,
                      "User %s is not authorized to run a simulator.\n",
                      (username) ? username : "unknown user");
        exit(1);
    }

    sprintf(pid_string, "%d", getpid());

    parse_command_line(argc, argv);

    // Make sure the tester or simulator exists and the head number is valid.
    check_tester();

    //add signal handlers
    optool_add_signal_handlers();

    // LTXun19534 - daj - consolidated environment initialization.
    initialize_environment();

    //If CX tester, set LTX_CXTESTER env var so #ifdef
    //in optool.uic will include cx_optool.uic
    if (digCrate == EVX_CX)
        {
        static char cx_env[20];
        static char cxtool_env[20];
        
        sprintf(cx_env,"LTX_CXTESTER=CX");
        putenv(cx_env);
        sprintf(cxtool_env,"LTX_CXTOOLS=CX");//To limit tools displayed in optool
        putenv(cxtool_env);

        }
	else if (digCrate == EVX_FX1)
        {
        static char cx_env[20];
        
        sprintf(cx_env,"LTX_CXTESTER=FX1");
        putenv(cx_env);
        }

    // Build the user interface and wait for the user to push a button

    argc = argc_new;  // added for LTXun12296

    toplevel = XtVaAppInitialize(&app_context,
                                 const_cast<char*>("Optool"),
                                 NULL,           // Options
                                 0,              // Number of options
                                 &argc, argv,
                                 NULL,       // fallbacks
                                 XmNdeleteResponse, XmDO_NOTHING,
                                 XtNmappedWhenManaged, False,
                                 NULL);
    
    uic_widget = toplevel;

    XmAddWMProtocolCallback(toplevel,
                            XmInternAtom(XtDisplay (toplevel),
                                         const_cast<char*>("WM_DELETE_WINDOW"), False),
                            (XtCallbackProc)exit_optool, (XtPointer) 0);
    //    constrainShellSize(toplevel, ShellMaxHeight);


    OptoolGeometry optool_geometry;
    int geo_x, geo_y, geo_flags;
    unsigned int  geo_width, geo_height;
    char temp[256];
    XtGetApplicationResources(toplevel,
                              &optool_geometry,
                              optool_geometry_rc,
                              XtNumber(optool_geometry_rc),
                              NULL,
                              0);
    if (optool_geometry.string_value)
    {
        geo_flags = XParseGeometry(optool_geometry.string_value, &geo_x, &geo_y,
                                   &geo_width, &geo_height);
        if (WidthValue & geo_flags)
        {
	    // LTXun15211
            sprintf(temp, "%d+%d+%d", geo_width, geo_x, geo_y);
            XtVaSetValues(toplevel,
                          XmNgeometry, temp,
                          NULL);
        }
    }

    XtAddEventHandler(toplevel, 0, True,
                      (XtEventHandler)_XEditResCheckMessages, NULL);
    SetErrorHandler(toplevel, application_name);
    errMgr->setOutput(new ErrorWidgetOutput(toplevel));
    setIconTitle ( toplevel, "optool", selected_head );

    // Moved the icon creation here now that we're using an xpm. It seems to
    // take more time to create so we call XSync which will call the error handling
    // code.... make sure we've got error handlers attached
    XpmAttributes xattr;
    xattr.valuemask = 0;
    XpmImage xxpm;  // make transparent icons
  
    int status = XpmCreateXpmImageFromData( (char**)optool_bits, &xxpm, NULL );
    if(status == XpmSuccess)
    {
      optool_bitmap = CreateXpmPixmap( toplevel, &xxpm);
      XpmFreeXpmImage(&xxpm);
      XSync(XtDisplay (toplevel),True);
    }
    // end of icon creation

    Widget main_window
        = XtVaCreateManagedWidget("main_window",
                                  xmMainWindowWidgetClass, toplevel,
                                  NULL);
    menubar = XmCreateMenuBar(main_window, const_cast<char*>("menuBar"), NULL, 0);
    XtManageChild (menubar);
    work_area = XtVaCreateManagedWidget("top_mgr",
                                        xmPanedWindowWidgetClass, main_window,
                                        NULL);
    uic_panel = XmCreateForm(work_area, const_cast<char*>("panel"), NULL, 0);

    uic = new INTERFACE("optool.uic", "",
                        toplevel, menubar, uic_panel,
                        uic_callback, "LTX_OPTOOLUIC",
                        selected_uic_file, NULL, show_whizzer);
    tkn_set_delims (";", TKN_SEMI_COLON);

    // Create the popup for continue button on diagnostics panel
    new UIPopup ("continueList", uic, toplevel,
                 "Continue run with:", giveContList,
                 popup_error_function, False, False);

    // get ready to build our envisionOnly group of envison tools that are greyed out if we
    // end up in unison mode.
    init_envision_only();
    uic->setSpecialCriteria("envisionOnly", envisionTools, numEnvisionTools);


    // now parse the uic file and build the interface
    uic->instantiate();
    uic->post((char *) "prodPanel", NULL, 0, NULL, NULL);
    uic->unmanageButtonGroup("abrtload_btn");
    uic->unmanageButtonGroup("abrtsave_btn");

    // get ready to build our unisonOnly group of unison tools that are greyed out if we
    // end up in envision mode 
    init_unison_only(); // 136707
    init_rts_supported();// 136707
    init_awt_supported();// 136707
	init_qual_mode(); // 151889

    uic->setSensitivity("diagGroup", (Boolean) False);
    uic->setSensitivity("diagGroup", (Boolean) False);
    uic->setSensitivity("noDiagGroup", (Boolean) True);
    uic->setSensitivity("oneProg", (Boolean)False);
    
    program_button_align_kludge();
    // Beautify selected rows in Optool's front panel
    row_attach_kludge("Pathname");
    row_attach_kludge("Program");

    init_info_area(work_area);
    
    XtRealizeWidget(toplevel);

    XtWidgetGeometry geometry;
    XtQueryGeometry(toplevel, NULL, &geometry);

    XtVaSetValues(toplevel,
                  XmNmaxHeight, geometry.height,
                  XtNmappedWhenManaged, True,
                  NULL);

    XtMapWidget(toplevel);

    // Adjust the panel height
    set_panel_height();

    // Set maximize max width to screen width
    XtVaSetValues(toplevel,
                  XmNmaxWidth, WidthOfScreen(XtScreen(toplevel)) - 10,
                  XmNiconPixmap, optool_bitmap,
                  NULL);
    
    // LTXun15211
    if (HeightValue & geo_flags)
        XtVaSetValues(toplevel,
                      XmNheight, geo_height,
                      NULL);

    update_session_state(g_session_type); // 133524 07-15-2011 MEM  so we will initially
    set_supported_tools();// 136707 2011-08-09 MEM inital setting of the tools/buttons effected.

    // show the unison panel

    XtAppAddWorkProc(app_context, initialize_proc, NULL);

    // 133524 MEM 07-15-2011 changed from turn_off_envision_tools since we need to be 
    // turning off either envision tools and unison tools
    turn_off_non_session_tools(); 
    uic->setSensitivity("unisonOnly", (Boolean) False);

    // SPR165818 sbadalya
    // Hide  Setup->"Diagnostics Panel", "Diagnostics",
    // Options->"Diagnostics: Max Lines Displayed" and Options->"Diagnostics: Print Max Fails" menu items.
    // Available only when Optool is running with "-diags" or "@diags" command line options (for internal use)
    if (!diagnostics_panel)
    {
        uic->unmanageButtonGroup("diag_panel_btn");
        uic->unmanageButtonGroup("diagGroup");
    }

    // adding a swtestobject for GUITest Support 03-21-2005 MEM 88916
    swtest = new SwTestObject(app_context, "optool", toplevel);

    XtAppMainLoop(app_context);

    cleanup();
    XtDestroyApplicationContext (app_context);

    return 0;
}

// LTXun18103
// During the initialization of the optool, if first attempt to start the default
// dataviewer fails, this timer proc will be running trying to start it every
// five seconds. After the tester ready notification is received, this proc will
// make one more try and stop if failed.
static void start_default_dataviewer_proc(void)
{
    static Boolean last_try;

    last_try = tester_ready;

    if (! (start_default_dataviewer(False)) ) // Not started yet.
    {
        if (!last_try) // After tester_ready, try one more time.
        {
            // Set up an X timer routine to try to start the default dataviewer.
            startDefaultDataviewerTO
                = XtAppAddTimeOut (app_context,
                                   reconnect_interval,
                                   (XtTimerCallbackProc)start_default_dataviewer_proc,
                                   NULL);
        }
        else // Something wrong -- kill the timer and notify the user.
            errMgr->issue(ERR_ERROR, "Couldn't start dataviewer [%s];\n\n Try Optool->Tools->Default Dataviewer please.\n", dv_client);
    }
            
    return;
}


// LTXun18103
// Now this is the only place where we try to start the default dataviewer when
// optool starts. The call when receiving CMD_TESTER_READY notification is
// removed. This has following advantages:
// 1. No race conditions;
// 2. Not rely on non-reliable state notification;
// 3. Timer proc makes sure it'll start eventually.
// If there are issues in the future, try to change reconnect_interval to an optimal value
// (currently, we wait for 5 seconds to make another try).
static void init_default_dataviewer()
{

    if (show_dataviewer) // The user asks for it
        if ( !(start_default_dataviewer(False)) ) // Not started yet.
        {
            if (startDefaultDataviewerTO  && startDefaultDataviewerTO != swto_InputId)
            {
                XtRemoveTimeOut(startDefaultDataviewerTO);
                startDefaultDataviewerTO = (XtIntervalId)0;
            }
            
            // Set up an X timer routine to try to start the default dataviewer.
            startDefaultDataviewerTO
                = XtAppAddTimeOut (app_context,
                                   reconnect_interval,
                                   (XtTimerCallbackProc)start_default_dataviewer_proc,
                                   NULL);
        }
}



void internal_start_default_dataviewer()
{
    if (tester_ready)
        if ( !(start_default_dataviewer(True)) )
            errMgr->issue(ERR_ERROR, "Couldn't start dataviewer [%s];\n\n Wait a few seconds or restart the tester and try again please.\n", dv_client);
}



/* static void update_tester_state()
 * This method is intended for use right after initialize_proc() has completed
 */
static void update_tester_state(void)
{
    update_tester_ready_status(); // update the tester_ready var
    if (tester_ready)
    {
        if (program)
        {
            if (program->isProgramLoaded() && program->isProgramRunning())
                display_testhead_connection(TesterRunning);
            else if (program->isProgramLoaded())
                display_testhead_connection(TesterReady);
            else
                display_testhead_connection(TesterIdle);
        }
        else // something wrong with the tester
            display_testhead_connection(TesterNotReady);       
    }
    else
        display_testhead_connection(TesterBooting);
}
    
        
// get rid of X11 server memory things         
void release_memory_for_X11()
{
    if ( optool_bitmap != None) 
	XFreePixmap( XtDisplay (uic_widget), optool_bitmap );
    if (brk_pixmap != None) 
	XFreePixmap( XtDisplay (uic_widget), brk_pixmap  );
} 


void release_memory()
{
    // release locally allocated memory -- ming
    release_memory_for_summary_box();
    release_memory_for_about_this_tester();
    release_memory_for_check_tester_config();
    release_memory_for_comments_box();
    release_memory_for_counters_box();
    release_memory_for_performance_box();
    release_memory_for_eim_box();
    release_memory_for_datalog_box();
    release_memory_for_X11(); // 125788
}

void turn_off_non_session_tools()
{
  bool isLoaded = false;
  if (program && program->isProgramLoaded()) //need to make sure 'program' is not null - yux 08/18/2003
      isLoaded = true;

//   PrintTimeMessage("turn_off_non_session_tools() envisionOnly = Off\n" );
  uic->setSpecialCriteria("unisonOnly", unisonTools, numUnisonTools);
  uic->setSensitivity("unisonOnly", True && isLoaded); // 136707 turn them on // 158109 5/4/2015 we need the extra isLoaded for Flow Control menu now

  uic->setSpecialCriteria("envisionOnly", envisionTools, numEnvisionTools);
  uic->setSensitivity("envisionOnly", False);

  set_supported_tools(); // 136707
}

void show_help_oncontents()
{
    stgcore::Browser::OpenHelp();
}

void show_help_ontool()
{
    stgcore::Browser::OpenHelp("Programming_Tools", "section_OperatorTool");
}
    


//
// Local Variables:
// c-file-style: "envision"
// End:
//
