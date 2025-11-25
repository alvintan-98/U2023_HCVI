#ifndef OPTOOL_HXX
#define OPTOOL_HXX

#include <Xm/Xm.h>

#include <include/interface.hxx>
#include <evxa/EVX_Types.hxx>

extern Widget toplevel;
extern INTERFACE* uic;
extern Widget uic_widget;
extern Widget uic_panel;
extern XmAnyCallbackStruct* uic_callback_struct;
extern ErrorManager* errMgr;
extern char pid_string[32];
extern char* username;
extern char application_name[32];
extern XtAppContext app_context;
extern char** unknown_args; // list of unrecognize command line arguments
extern int exit_after_one_run; // flag to unload and exit optool after one run
// 0 for doing nothing, 1 for unload and exit, 2 for unload only
extern Boolean run_after_load; // flag to run immediately after load
extern Boolean exiting;
extern int exit_phase;
extern EVX_SESSION_TYPE g_session_type;
extern Boolean kill_no_ask; // 151889 MEM 2014-04-01

extern void not_implemented_yet();
extern void internal_invoke_tool(pid_t* pid = 0);
extern Boolean raise_if_managed(Widget child);
extern Boolean set_busy_cursor(Boolean new_state);
extern void set_panel_height();
extern void show_exit_with_unload_box();
extern void uic_callback(Widget w, XtPointer command_string, XtPointer cbs);
extern void post_new_panel(const char *panel_name);
extern void runAfterLoad();  // -run
extern void unloadAfterRun();  // -release and -unload
extern void exitAfterUnload();  // -release and -exit
extern Boolean dash_loadnew_dash_diags(XtPointer); // -load and -new
extern void remove_eng_mode_tools();
extern Boolean do_exit (XtPointer);
extern void turn_off_non_session_tools(); // turn off the envision only tools IF this is a unison session

void save_geometries();

//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif

