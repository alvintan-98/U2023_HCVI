
//------------------------------------------------------------------------------
// History:
//   Date         Comments
// ---------- --- --------------------------------------------------------------
// 2001-12-20 daj LTXun18998 - In save_test_program_as(), only give an error if
//                the path exists and is not accessible.
// 08-28-02 phu   LTXun22982: added delay option between program loops
// 08-28-01 phu   LTXun18146: fixed load_test_program_browse shell not to grow
//                when displaying files.
// 06-20-01 phu   LTXun17289: A fix was made in display_program_state() so that
//                the pathname is displayed properly.
// 06-16-01 phu   LTXun16792: modified display_program_state() and
//                load_test_program() functions so that the pathname of the
//                testing program is displayed while it is loading.
// 11-07-00 yux   Actually too much unnecessary active qurey of information
//                from enVision takes time and caused problem at Philips;
//                continue my previous work to clean it up more - for the
//                front panel, update them only if necessary. We need a project
//                to achieve the goal that each update will only update those
//                fields(information) that are changed.
// 06-25-00 yux   Reset Improvement Project - Added routine for hard reset
//                do not update program states if is doing reset
// 05-17-00 yux   Replace program_loading with load_status to record load status
//                this can avoid unnecessary query of load status; also added
//                program_running global var to tell if the program is
//                running. Both the load and running status rely on state
//                notification, instead of actively/frequently querying the
//                status which causes optool hang if things goes wrong
// 05-11-00 stp   added clear_off_status_area to clear all including
//                userdefined status areas also
// 03-22-00 stp   added Stop_On_first_failure .
// 12-07-99 stp   Modified LoopControl dialog box and added Automatic,stop
//                on failure.
// 12-02-99 alam  Modified init_program_control() to fix hang while at
//                breakpoint or program running.
// 10-01-99 alam  LTXun06792: optool hangs on loop count 1000+. Loop count is
//                not correct for loop count 2+.
// 09-21-99 alam Modified display_program_state() to conditionally query the tester
// 09-02-99 alam Added status check after EVXA API call to catch timeouts and
//               other errors.
// 05-20-99 JHJ  LTXun04372:
//                init_automode_state():
//                  Added call to clearStatus() when the automode state is
//                  unavailable to prevent errors from being carried over and
//                  causing failures in unexpected places.
// 09/25/98  JT  Add another parameter to a call to load() and newProgram() for
//               the command line arguments that are unrecognized by optool and
//               need to be propagate to envif
// 12/04/98  RT  Add a radio-box for the Auto-Compilation of the Dynamic-Linked
//               Library Files
//------------------------------------------------------------------------------

#include <ctype.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <Xm/RowColumn.h>
#include <Xm/SeparatoG.h>
#include <Xm/ToggleB.h>

#include <X11/Intrinsic.h>    // LTXun22982 -phu

#include "include/tkn.h"
#include "include/multi_level.hxx"
#include "interface/StatusArea.hxx"
#include <Xm/SelectioB.h>
#include "xclasslib/shell.hxx"
#include "xclasslib/textf.hxx"
#include "xclasslib/radio_box.hxx"
#include "mtplib/mtp_find_file.hxx"
#include "mtplib/mtbf_log.hxx"
#include <mtplib/mtp_client.hxx>

#include <diagnostics.hxx>
#include <engr_prod.hxx>
#include <help.hxx>
#include <info.hxx>
#include "optool.hxx"
#include "tool_frames.hxx"
#include "classlib/hstring.hxx"
#include "xclasslib/file_select.hxx"
#include "optool/ss_streams_classes.hxx"
#include <object.hxx>
#include <program.hxx>

#include <states.hxx>
#include <streams.hxx>
#include <summary.hxx>
#include <alloca.h>
#include <SwTestObject.hxx>
#include "evxa/cached_state_info.hxx"
#include "sync_sem.hxx"


typedef struct {
    const char* option;
    EVX_Filter filter;
} EVXFilterCode;


typedef struct {
    char *load;
    char *overlay;
    char *overlayNoCadence;
} FileFilter;

const char *CadenceBrkMsg = "At Cadence Breakpoint";
const char *UnisonBrkMsg = "At Source Breakpoint";
const char *SessionBrkMsg = NULL;

ProgramControl* program;
Boolean new_program = False;
Boolean modified_program = False;
Boolean envision_program;
Boolean cadence_program;
//Boolean program_loading = False;
Load_Status load_status = NotStarted;
Boolean program_running = False;
Boolean tp_looping;
int loop_delay;          // LTXun22982 -phu 
char lot_user[MAX_INPUT] = ""; // Note: lot_user is set to the uid of the user who
                               // started a program session.  This value is fixed for the entire session.
char operatorTpArgv[MAX_LINE_SIZE];

//renamed tp_looping_run_done as tp_looping_next_run_pass, it's purpose is to
//record the state if a next run of loop control can start
//on receiving programRunDone, it is set to 1, on the next programReady, it is
//set to 2, which means next run start is ok
int tp_looping_next_run_pass;
Boolean need_to_update_front_panel = False;
int device_number = -1;
char fail_limit_value[MAX_INPUT];
char max_line_value[MAX_INPUT];
char default_prog_name[MAX_INPUT];
//the EVX break point
extern Boolean EvxBrkp;
extern Boolean in_resetting;
extern Boolean savedProgramFileisempty;

static MultiLevel *ml;
static char* test_program_path;
static HString tp_extension;
static SimpleInput* new_box;
static SimpleInput* fail_limit_box;
static SimpleInput* max_line_box;
static SimpleInput* rename_box;
static Widget load_file_browse;
#ifdef R10release
static Widget create_vti_toggle;
#endif
static Widget unload_save_box;
static Boolean unload_pending;
static Boolean ProgChekStatus=False;
static bool protectedProgram;

static Widget loop_control;
static Widget loop_start_button;
static Widget loop_stop_button;
static Widget loop_automatic_button;
static Widget loop_dismiss_button;
static Widget loop_count_text;
static Widget loop_delay_text;  // LTXun22982 -phu
static Widget loop_stop_sts;
static Widget loop_msg_box;
static int loop_counter;
static int loop_count;
static XtIntervalId loop_timeout_id = 0;  // LTXun22982 -phu
static signed int automatic_loop_counter;
static Boolean Keep_Looping = False;

static Widget pattern_reload_toggle;
static Widget pattern_object_name;
static Widget pattern_object_state;
static Widget pattern_override_toggle;

// 125788 
#define opbreakpoint_width 13
#define opbreakpoint_height 16
static unsigned char opbreakpoint_bits[] = {
   0xf8, 0x03, 0xfc, 0x07, 0x06, 0x0e, 0x07, 0x1c, 0xe7, 0x1c, 0xe7, 0x1c,
   0x07, 0x1e, 0x07, 0x1c, 0xe7, 0x1c, 0xe7, 0x1c, 0xe7, 0x1c, 0x07, 0x1c,
   0x07, 0x1e, 0xfe, 0x0f, 0xfc, 0x07, 0xf8, 0x03};		  
#define WIDGET_HEIGHT 27
static Widget brkForm = NULL, brkButton = NULL, brkField = NULL; // unison breakpoint assembly  
static Widget brkFinder = NULL; // unison breakpoint finder 
Pixmap brk_pixmap = None;  // must free this at end of program.

typedef struct
    {
    const char	           *name;	/* Entrypoint name */
    evo_flow_entry_point   epoint;       /* epoint code */
    } EpointName;

static EpointName FlowNameToEpointTable[] =
    {
      { "OnStart",           EVOF_ON_START},
      { "OnRestart",         EVOF_ON_RESTART},
      { "OnLoad",            EVOF_ON_LOAD},
      { "OnUnload",          EVOF_ON_UNLOAD},
      { "OnReset",           EVOF_ON_RESET},
      { "OnRunTimeError",    EVOF_ON_RUNTIME_ERROR},
      { "OnHalt",            EVOF_ON_HALT},
      { "OnFault",           EVOF_ON_FAULT},
      { "OnPowerDown",       EVOF_ON_POWERDOWN},
      { "OnBeginLot",        EVOF_ON_BEGIN_LOT},
      { "OnEndLot",          EVOF_ON_END_LOT},
      { "OnDebug",           EVOF_ON_DEBUG},
      { "OnGpibSrq",         EVOF_ON_GPIB_SRQ},
      { "OnInitFlow",        EVOF_ON_INIT_FLOW},
      { "OnAfterBin",        EVOF_ON_AFTER_BIN},
      { "OnWaferStart",      EVOF_START_OF_WAFER},
      { "OnWaferEnd",        EVOF_END_OF_WAFER},
      { "OnBinOverflow",     EVOF_BIN_OVERFLOW},
      { "Suspend",           EVOF_SUSPEND},
      { "Resume",            EVOF_RESUME},
      { "OnEndOfSite",       EVOF_ON_END_OF_SITE},
      { "UsrCal",            EVOF_USR_CAL},
      { "OnUsr0",            EVOF_USR_DEF_0},
      { "OnUsr1",            EVOF_USR_DEF_1},
      { "OnUsr2",            EVOF_USR_DEF_2},
      { "OnUsr3",            EVOF_USR_DEF_3},
      { "OnUsr4",            EVOF_USR_DEF_4},
      { "OnUsr5",            EVOF_USR_DEF_5},
      { "OnUsr6",            EVOF_USR_DEF_6},
      { "OnUsr7",            EVOF_USR_DEF_7},
      { "OnUsr8",            EVOF_USR_DEF_8},
      { "OnUsr9",            EVOF_USR_DEF_9},
      { NULL,                EVOF_NOT_ENTRY_POINT}
    };

static EVXFilterCode codes[] = {
    {"off", EVX_FilterOff},
    {"on", EVX_FilterOn},
    {"fail", EVX_FilterFail},
    {"trigger", EVX_FilterTrigger},
    {"fail_func_wave", EVX_FilterFailFunWave},
    {"fail_func_pattern", EVX_FilterFailFunPat},
};
const int num_codes = sizeof(codes) / sizeof(codes[0]);

static EVXFilterCode unisoncodes[] = { // 130727
    {"off", EVX_FilterOff},
    {"on", EVX_FilterOn},
    {"fail", EVX_FilterFail},
    {"clear", EVX_FilterClear},
};
const int num_unisoncodes = sizeof(unisoncodes) / sizeof(unisoncodes[0]);

static XtResource file_filter_rc[3]; // 133372 02-17-2011 MEM

int selected_loop_delay_units = 0;
int selected_compile_method = 0;
int selected_autobins = 0;
int selected_extref = 1;	// default to ON

// Table of Contents
static void browse_button_callback(Widget, XtPointer, XtPointer);
static void init_file_filter();
static int filter_code(const char* s, EVX_Filter* filter);
static const  char* filter_text(EVX_Filter filter);
static void filter_option(EVXAStatus (ProgramControl::*func)(EVX_Filter));
static void init_device_number();
static void internal_unload_test_program();
static void load_test_program_browse();
static void load_test_program_callback(Widget w, XtPointer,
                                       XmFileSelectionBoxCallbackStruct* cbs);
static void load_test_program_format(char* file, XtPointer);
static void loop_dismiss_callback(Widget, XtPointer, XtPointer);
static void stop_on_fail_callback(Widget, int i,  XmToggleButtonCallbackStruct* cbs);
void loop_message(const char* msg);
static void change_loop_delay_units_callback(XtPointer);
static void loop_start_callback(Widget, XtPointer, XtPointer);
static void loop_automatic_callback(Widget, XtPointer, XtPointer);
static void loop_stop_callback(Widget, XtPointer, XtPointer);
static void overlay_file_callback(Widget w, XtPointer,
                                  XmFileSelectionBoxCallbackStruct* cbs);
static void new_test_program_name(void*, char* name);
static int parse_progress_message(const char *msg, char **parsed_msg);
static Boolean program_name_validate(void*, char* test);
static void program_name_verify(Widget w, XtPointer, XmTextVerifyPtr cbs);
static void isdigit_verify(Widget w, XtPointer, XmTextVerifyPtr cbs);
static void save_test_program_callback(Widget w, XtPointer,
                                       XmFileSelectionBoxCallbackStruct* cbs);
static void save_as_help_callback(Widget w, XtPointer, XmAnyCallbackStruct * cbs);
static void set_dir_mask(Widget fs);
static void set_pattern(Widget fs, int for_overlay = False);
static void set_program_group_buttons(Boolean prog_loaded, Boolean no_prog);
static void show_unload_with_save_box();
static Boolean test_program_status(const char* cmd, const char* info = NULL);
static void tp_extension_selected(char *selection, void*);
void update_opvar_spreadsheet(); // LTXun04535 Opvars not being evaluated or updated.
static void unload_with_save_callback(Widget, XtPointer data, XtPointer);
static void update_program_data();
void update_other_program_data(const EVX_PROGRAM_STATE state);
static void set_datalog_filter(const char *fname);
static void set_loop_control_sensitivity(Boolean state);
void update_datalog_state();
void update_front_panel_lot_info();
void update_front_panel_quick();
void update_session_state( EVX_SESSION_TYPE sessiontype ); // 125788
void update_break_field(); // 130727
bool dont_display_error(const char* msg);

namespace {
    Widget uxi_warning_box;
    void close_uxi_release_warning(Widget, XtPointer, XtPointer)
    {
        XtUnmanageChild(uxi_warning_box);
    }

    void display_uxi_release_warning(std::string const& errorMessage)
    {
        static Widget message_label;

        if (!uxi_warning_box)
        {
            uxi_warning_box = CreateDialogShell(toplevel, NULL, "Optool Load Fail");

            ButtonBox* b_box = new ButtonBox(uxi_warning_box);
            b_box->addButton("Ok", NULL, close_uxi_release_warning, (XtPointer) 0, true);
            XtVaSetValues(uxi_warning_box, XmNdefaultButton, b_box->defaultButton, NULL);

            Widget sep = XtVaCreateManagedWidget("separator",
                xmSeparatorGadgetClass, uxi_warning_box,
                XmNleftAttachment, XmATTACH_FORM,
                XmNrightAttachment, XmATTACH_FORM,
                XmNbottomAttachment, XmATTACH_WIDGET,
                XmNbottomWidget, b_box->wBox,
                XmNbottomOffset, 10,
                NULL
            );

            message_label = XtVaCreateManagedWidget(
                "message_label",
                xmLabelWidgetClass, uxi_warning_box,
                XmNtopAttachment, XmATTACH_FORM,
                XmNtopOffset, 10,
                XmNleftAttachment, XmATTACH_FORM,
                XmNleftOffset, 10,
                XmNrightAttachment, XmATTACH_FORM,
                XmNrightOffset, 10,
                XmNbottomAttachment, XmATTACH_WIDGET,
                XmNbottomWidget, sep,
                XmNbottomOffset, 10,
                NULL
            );
        }

        HString message = "Loading failed: ";
        message += errorMessage.c_str();
        XmString xmessage = XmStringCreateLocalized((char *) message.data());
        XtVaSetValues(message_label, XmNlabelString, xmessage, NULL);
        XmStringFree(xmessage);

        if (!raise_if_managed(uxi_warning_box))
            XtManageChild(uxi_warning_box);
    }
}

// 133372 02-17-2011 MEM initialize the file filter
static void init_file_filter()
{
 // static bool resource_is_inited = false;

  // these are static since they have to hang around 
  static std::string defaultLoadFilter;
  static std::string defaultOverlayFilter;
  static std::string defaultOverlayNoCadenceFilter;

 // if(!resource_is_inited)
  {
    if(program)
    {
      // this service lives in  /vobs/ltx_sys/nic/dsp_cmds.c
      program->getDefaultFileFilter("load", defaultLoadFilter);
      program->getDefaultFileFilter("overlay", defaultOverlayFilter);
      program->getDefaultFileFilter("OverlayNoCadence", defaultOverlayNoCadenceFilter);
    }

    file_filter_rc[0].resource_name = const_cast<char*>("load");
    file_filter_rc[0].resource_class = const_cast<char*>("Load");
    file_filter_rc[0].resource_type = XtRString;
    file_filter_rc[0].resource_size = sizeof(String);
    file_filter_rc[0].resource_offset = XtOffset(FileFilter *, load);
    file_filter_rc[0].default_type = XmRString;
    file_filter_rc[0].default_addr = defaultLoadFilter.empty() ? (void *)"*.(un[ao])": (void*)defaultLoadFilter.c_str(); 

    file_filter_rc[1].resource_name = const_cast<char*>("overlay");
    file_filter_rc[1].resource_class = const_cast<char*>("Overlay");
    file_filter_rc[1].resource_type = XtRString;
    file_filter_rc[1].resource_size = sizeof(String);
    file_filter_rc[1].resource_offset = XtOffset(FileFilter *, overlay);
    file_filter_rc[1].default_type = XmRString;
    file_filter_rc[1].default_addr = defaultOverlayFilter.empty() ? (void *)"*.(un[ao])| lib*.({un.,ut}so)":(void*)defaultOverlayFilter.c_str(); 

    file_filter_rc[2].resource_name = const_cast<char*>("overlayNoCadence");
    file_filter_rc[2].resource_class = const_cast<char*>("OverlayNoCadence");
    file_filter_rc[2].resource_type = XtRString;
    file_filter_rc[2].resource_size = sizeof(String);
    file_filter_rc[2].resource_offset = XtOffset(FileFilter *, overlayNoCadence);
    file_filter_rc[2].default_type = XmRString;
    file_filter_rc[2].default_addr = defaultOverlayNoCadenceFilter.empty() ? (void *)"*.(un[ao])| lib*.({un.,ut}so)":(void*)defaultOverlayNoCadenceFilter.c_str(); 

 //   resource_is_inited = true;
  }
}

void abort_program_load()
{
    set_busy_cursor(False);

    program->clearStatus();
    program->abortLoad();
    if(display_program_error_status(tkn_cur_tok.str))
    {
        info_message("Aborting program load");
        set_program_load_status(Aborting);  // internally will call turn_off_envision_tools
        set_diag_status(DiagLoadAborted); // exits if not in diag mode
    }
}

void abort_program_save()
{
    program->clearStatus();
    program->sendObjectmanAbort(EVX_OBJMAN_ABORT_SAVE);
    if(display_program_error_status(tkn_cur_tok.str))
    {
        info_message("Aborting program save");
        set_program_save_status(Aborting); // internally calls turn_off_envision_tools
    }
    else
    {  // if there is an error in aborting
       // err dialog will inform that to the user.
        info_message("");
        set_program_save_status(Idle); // internally calls turn_off_envision_tools
    }
}

void break_option()
{
  filter_option(&ProgramControl::setBreak);
  display_program_error_status(tkn_cur_tok.str);
}

static void browse_button_callback(Widget, XtPointer, XtPointer)
{
    ml->hideDialog();
    uic_widget = XtParent(ml->selection_box);
    uic_callback_struct = NULL;

    load_test_program_browse();
}

Boolean display_program_error_status(const char* cmd)
{
    if (program->getStatus() != EVXA::OK)
    {
        const char* msg = program->getStatusBuffer();

        // Don't display these STS error messages, they are useless
        if (dont_display_error(msg) == false)
        {
            errMgr->issue(ERR_ERROR,
                        "\"%s\" command:\n\n   %s",
                        (const char*)cmd, msg);
            program->clearStatus();
            // calling display_program_state() here this can end up in a recursive loop
            // causing socket backup and a hang; don't put it back unless you know what
            // you are doing and optool has been rewritten! - Michael Holman 2007-10-16
            // display_program_state();
        }
        return False;
    }

    return True;
}

void display_program_state(const char* info, Boolean query_tester)
{
    static Widget evx_dlog;

    //don't do this if is resetting
    if (in_resetting)
        return;

    if (!program)
        return;

    if (info)
        info_message(info);

    program->clearStatus();

    //the design was very stupid, doing some unnecessary query, we only need
    //to do this a couple of times
    //in case this optool is started after a program is loaded
    if (load_status == NotStarted || load_status == IsLoading)
    {
        if (program->isProgramLoaded())
            load_status = Loaded;
    }

    if (load_status == Loaded || load_status == Saved)  //display pathname after loaded
    {
        //LTXun17289 -phu
        const char* path = program->getProgramPath();

        //need to check is path is valid
        if (path && *path)
        {
            if (test_program_path)
                free(test_program_path);

            test_program_path = strdup(path);
            char* p = strrchr(test_program_path, '/');
            if (p)
                *p = '\0';
            else
            {
                free(test_program_path);
                test_program_path = NULL;
            }
        }

        if (query_tester && (load_status == Saved))
        {
            if (!display_program_error_status("display_program_state"))
                return;
        }

        uic->setStatusArea("Pathname", path);
    }
    else
    {
#if 0
        //  LTXun15351
        if (test_program_path)
            free(test_program_path);
        test_program_path = NULL;
#endif
        if (load_status != IsUnloading && load_status != IsLoading)  //LTXun16792 -phud
            uic->setStatusArea("Pathname", "");
    }

    Boolean loaded = NO;
    if (query_tester && (load_status != Loaded))
    {
        loaded = program->isProgramLoaded();
        if (program->getStatus() != EVXA::OK)
        {
            errMgr->issue(ERR_ERROR," %s",program->getStatusBuffer());
            program->clearStatus();
            return;
        }
        if (loaded)
        {
            if (program->isCadenceLoaded())
                cadence_program = True;
            if (program->isEnvisionLoaded())
                envision_program = True;
            load_status = Loaded;
        }
    }

    Boolean ok = tester_ready && (load_status == Loaded);

    set_program_group_buttons(ok, tester_ready && !ok); // internally calls turn_off_envision_tools

    if (load_status != Loaded)
    {
        envision_program = cadence_program = False;

        if (query_tester)
        	update_program_data();

        program_run_state(False);
        return;
    }

    if (program->getStatus() != EVXA::OK)
    {
        program->clearStatus();
        return;
    }

    static Boolean done = False;
    if (!done)
    {
        if (evx_dlog)
            XtSetSensitive(evx_dlog, ok && envision_program);
        done = True;
    }

    // data from envif can only be retrieved when the program is idle...
    if (!program_running && (load_status != IsLoading))
        update_program_data();

    program_run_state(program_running);
}

void evx_dlog()
{
  filter_option(&ProgramControl::setDatalog);
}

// Utility to grab the flow entrypoint code given the name
evo_flow_entry_point LookupEpointName(char* str)
{
  EpointName  *epname;
  
  if(str != NULL)
    {
      for (epname = FlowNameToEpointTable; epname && epname->name;  epname++)
        {
          if (strcasecmp(str, epname->name) == 0)        
            return(epname->epoint);
        }
    }
  
  return(EVOF_NOT_ENTRY_POINT);
}

Boolean exec_flow_str_to_entrypoint(char* str, evo_flow_entry_point& epoint)
{
  epoint = LookupEpointName(str);
  
  if(epoint != EVOF_NOT_ENTRY_POINT)
    return(TRUE);
  
  return(FALSE);
}

void execute_flow()
{
  HString cmd = tkn_cur_tok.str;
  evo_flow_entry_point flow_ep;
  COUNT tkn_typ = tkn_get();

  if ((tkn_typ != TKN_EOL) && exec_flow_str_to_entrypoint(tkn_cur_tok.str, flow_ep))
    {
      program->clearStatus();
      PrintTimeMessage("%s: Requesting execute flow\n", application_name);

      info_message("Executing %s flow...", tkn_cur_tok.str);
      program->executeFlow(flow_ep, EVXA::WAIT);
      info_message("");
      display_program_error_status(cmd);
    }
}

void execute_test_flow()
{
  HString cmd = tkn_cur_tok.str;
  evo_flow_entry_point flow_ep;
  COUNT tkn_typ = tkn_get();

  if ((tkn_typ != TKN_EOL) && exec_flow_str_to_entrypoint(tkn_cur_tok.str, flow_ep))
    {
      program->clearStatus();
      PrintTimeMessage("%s: Requesting execute test flow\n", application_name);

      info_message("Executing %s flow...", tkn_cur_tok.str);
      program->executeTestFlow(flow_ep, EVXA::WAIT);
      info_message("");
      display_program_error_status(cmd);
    }
}

static int filter_code(const char* s, EVX_Filter* filter)
{
  int code=0;
  if ( program->isSessionTypeUnison() ) // unison session 130727
  {
    for (code = 0; code < num_unisoncodes; ++code)
    {
      if (!strcmp(s, unisoncodes[code].option))
	{
	  *filter = unisoncodes[code].filter;
	  break;
	}
    }
    return (code <  num_unisoncodes);
  }
  else // legacy function 
  {
    for (code = 0; code < num_codes; ++code)
      {
	if (!strcmp(s, codes[code].option))
	  {
	    *filter = codes[code].filter;
	    break;
	  }
      }
    return (code < num_codes);
  }
}

static void filter_option(EVXAStatus (ProgramControl::*func)(EVX_Filter filter))
{
    HString cmd = tkn_cur_tok.str;
    EVX_Filter filter;

    COUNT tkn_typ = tkn_get();

    if (tkn_typ != TKN_EOL)
    {
        if (filter_code(tkn_cur_tok.str, &filter))
        {
            program->clearStatus();
            (program->*func)(filter);
            display_program_error_status(cmd); 
        }
        else
            errMgr->issue(ERR_ERROR,
                          "\"%s\" command invalid parameter:\n   %s",
                          (const char*)cmd,
                          tkn_cur_tok.str);
    }
    else
        errMgr->issue(ERR_ERROR, "\"%s\" command has no parameters",
                      (const char*)cmd);
}

static const char* filter_text(EVX_Filter filter)
{
  int code = 0;
  if ( program->isSessionTypeUnison() ) // unison session 130727
    {
      for (code = 0; code < num_unisoncodes; ++code)
	{
	  if (filter == unisoncodes[code].filter)
	    return unisoncodes[code].option;
	}
    }
  else  // else  legacy function 
    {
      for (code = 0; code < num_codes; ++code)
	{
	  if (filter == codes[code].filter)
	    return codes[code].option;
	}
    }
  return "";
}

void halt_program()
{
    /*static time_t previous_time = 0;
    time_t current_time = time(0);
    time_t time_delay = current_time - previous_time;
    previous_time = current_time;*/

    program->clearStatus();
    //first tell if program is running - this seems ok, but does not cover the case where the OnLoad flow is
    //running, need a better way to achieve this, probably should let evtc itself make the decision
    //if (!program->isProgramRunning())
    //{
    //  display_program_error_status ("Error: Requesting reset while the program is not running!\n");
    //  return;
    //}
    
    PrintTimeMessage("%s: Requesting program halt\n", application_name);

    //put a busy cursor here to indicate reset is working - per Raffaele's request - yux 08/31/2003
    set_busy_cursor(TRUE);
    program->halt("User requested a program reset from optool");
    info_message("Requesting program reset ...");
    display_program_error_status(tkn_cur_tok.str);
}


//no longer support hard reset in PMOS - yux 08/31/2003
//
//void hard_reset_program()
//{
//  program->clearStatus();
//  PrintTimeMessage("%s: Requesting hard reset\n", application_name);
//  //send out two continuous soft reset to stimulate a hard reset
//  info_message("Requesting hard reset ...");
//  program->halt();
//  program->halt();
//  display_program_error_status(tkn_cur_tok.str);
//}

static void init_device_number()
{
    const char* d = program->getExpression("TestProgData.CurSiteSerial",
                                           EVX_SHOW_MULTI_VALUE);
    if (program->getStatus() != EVXA::OK)
    {
        const char* msg = program->getStatusBuffer();
        PrintTimeMessage("Error: ProgramControl::getExpression("
                         "\"TestProgData.CurSiteSerial\", "
                         "EVX_SHOW_VALUE)\n"
                         "   return status - %s\n", msg);
        program->clearStatus();
        return;
    }

    PrintTimeMessage("ProgramControl::getExpression("
                     "\"TestProgData.CurSiteSerial\", "
                     "EVX_SHOW_MULTI_VALUE) returned \"%s\"\n",
                     d);

    const char* p = strrchr(d, ',');
    if (p)
        d = ++p;

    sscanf(d, "%d", &device_number);
}

void init_program_control()
{
    // Clear the testhead status object, since it will be inherited by the
    // new ProgramControl object...
    testhead->clearStatus();

    program = new ProgramControl(*testhead);
    if (program->getStatus() !=  EVXA::OK)
    {
        HString msg = "Failed to establish Program Control:\n   ";
        msg += testhead->getStatusBuffer();
        char *p = const_cast<char*>(errMgr->question(ERR_FATAL,
                                   (char *) "Exit", // option 1
                                   NULL,   // option 2
                                   NULL,   // option 3
                                   "Exit", // default
                                   msg.data()));
        XtFree(p);
        exit(1);
    }

    Boolean ok = program->isProgramLoaded();
    Boolean running = program->isProgramRunning();

    // Update the tester's state 
    // if there is a program currently running in the tester, the state is TESTER RUNNING
    if(running)
	display_testhead_connection(TesterRunning);
    else if (ok)  // if there is an active program loaded in the tester, the state = TESTER READY   
	display_testhead_connection(TesterReady);  

    if (ok)
        load_status = Loaded;
    if (running)
        program_running = True;

    if (running)
    {
        char pb1_label[] = "Continue";
        char pb2_label[] = "Exit";
        HString msg = "Program running, unable to properly initialize,\nContinuing may result in optool state mismatch";
        const char *p = errMgr->question(ERR_WARNING,
                                   pb1_label, // option 1
                                   pb2_label, // option 2
                                   NULL,      // option 3
                                   pb2_label, // default
                                   msg.data());

        if (strcmp(p, pb2_label) == 0)
            exit(0);

        program_run_state(running);
        load_spreadsheets();
    }
    else if (ok)
    {
        register_objects();
        envision_program = program->isEnvisionLoaded();
        cadence_program = program->isCadenceLoaded();
        program_run_state(program->isProgramRunning());
        init_device_number();
        load_spreadsheets(); //10-7-98 VG
        program->clearStatus();

        strcpy(lot_user, program->getLotInformation(EVX_LotUser));
        if (strcmp(username, lot_user) != 0)
        {
            char pb1_label[] = "Continue";
            char pb2_label[] = "Exit";
            HString msg = "User ";
            msg += lot_user;
            msg += " currently has a program loaded on this tester.";

            char comment[256];
            STS sts;
            sprintf(comment, "user '%s' attempted to start optool while user '%s' had"
                    " an active program loaded on the tester.", username, lot_user);
            log_event((char *)selected_tester, "session", "info", "optool", comment, &sts, selected_head);
            
            const char *p = errMgr->question(ERR_WARNING,
                                       pb1_label, // option 1
                                       pb2_label, // option 2
                                       NULL,      // option 3
                                       pb2_label, // default
                                       msg.data());
            if (strcmp(p, pb2_label) == 0)
                exit(0);
        }
    }

    display_program_state();

    if(ok)
        updateLotUserItems(True);
    else
        updateLotUserItems(False);
    
    Window window = XtWindow(toplevel);
    if (window)
        program->setWindowId(window);
}

void clear_off_status_areas()
{
// clear off status areas including user_defined ones.

 LL *ll = (LL *)uic->statusAreaList;
 LL_ENTRY *le = ll->head();
 int num_areas = ll->size();
 TEXT stat_widget[MAX_LINE_SIZE];

   for (int i = 0; i < num_areas; i++, le = le->next())
   {
      //   ((StatusArea *)le)->dump();
      strcpy(stat_widget,((StatusArea *)le)->getStatusAreaName());

      uic->setStatusArea(stat_widget, " ");
   }
}

static void internal_unload_test_program()
{
    if(savedProgramFileisempty)
    {
        char pb1_label[] = "Continue";
        char pb2_label[] = "Cancel";
        char msg[] = "Program was not saved successfully.\n"
                     "Continue to exit with a risk of losing modified data?";
        const char *ans = NULL;
        ans = errMgr->question(ERR_WARNING,
                             pb1_label, // option 1
                             pb2_label, // option 2
                             NULL,      // option 3
                             pb2_label, // default
                             msg);
        if (ans && strcmp(ans, pb2_label) == 0) // cancel requested
        {
            return;
        }
    }
    
    unload_pending = False;
    set_busy_cursor(True);
    info_message("Unloading test program");
    
    unload_streams();
    program->clearStatus();
    PrintTimeMessage("%s: Requesting program unload\n", application_name);
    program->unload(exit_phase ? EVXA::WAIT : EVXA::NO_WAIT);
    ProgChekStatus = False;
    
    if (!display_program_error_status(tkn_cur_tok.str))
    {
        set_busy_cursor(False);
        info_message("");
    }
    if (loop_count_text)
        XmTextSetString(loop_count_text, const_cast<char*>(""));  //LTXun18668 -phu
}

Boolean is_program_modified()
{
    if (program && load_status == Loaded)
    {
        // Currently, the isEnvisionProgramChanged() only returns True if one
        // or more enVision tools have been started, so it doesn't detect
        // changes to the program made directly from Optool.  The
        // modified_program variable is used to track those changes...
        return (modified_program
                || program->isEnvisionProgramChanged()
                || program->isCadenceProgramChanged());
    }
    else
        return False;
}

void reconnect_notification();
extern Boolean reconnect_successful;

void load_test_program()
{
    PrintTimeMessage("Entering load_test_program\n");
    std::string cmd = tkn_cur_tok.str;
    std::string programPath = (tkn_get() != TKN_EOL) ? tkn_cur_tok.str : "";
    std::string tpraPath = (tkn_get() != TKN_EOL) ? tkn_cur_tok.str : "";

    if (!programPath.empty())
    {
        // if we aren't already reconnected, force a check 
        // now instead of waiting for the backup timer (user got excited)
        if (!reconnect_successful)
            reconnect_notification();
        cmd += " ";
        cmd += programPath.c_str();
        HString info = "Loading program ";
        info += programPath.c_str();

        program->clearStatus();
        PrintTimeMessage("%s: %s\n", application_name, info.data());

        char* args_passing_along[100];
        int   num_args = 0;
        if( unknown_args )
           for( int ii = 0; unknown_args[ii]; ii++ )
           {
              args_passing_along[ num_args ] = new char[ strlen( unknown_args[ii] ) + 1 ];
              strcpy( args_passing_along[ num_args ], unknown_args[ii] );
              num_args++;
           }

        if( selected_compile_method )
        {
           const char* METHOD_COMPILE = "-compile";
           args_passing_along[ num_args ] = new char[ strlen( METHOD_COMPILE ) + 1 ];
           strcpy( args_passing_along[ num_args ], METHOD_COMPILE );
           num_args++;
        }

        if ( !tpraPath.empty() )
        {
           std::string tpraFlag = "-tpra";
           args_passing_along[ num_args ] = new char[ tpraFlag.size() + 1 ];
           strcpy( args_passing_along[ num_args ], tpraFlag.c_str() );
           num_args++;
           args_passing_along[ num_args ] = new char[ tpraPath.size() + 1 ];
           strcpy( args_passing_along[ num_args ], tpraPath.c_str() );
           num_args++;
        }

        args_passing_along[ num_args ] = 0;

        //program_loading = True;
        load_status = IsLoading;

        //LTXun16792 -phud
        uic->setStatusArea("Pathname", programPath.c_str());

        std::string orig_build_number;
        orig_build_number = testhead->getTesterBuildNumber();
        PrintTimeMessage("Calling ProgramControl::load() - current build number \"%s\"\n", orig_build_number.c_str());
        program->clearStatus();
        EVXAStatus sts = program->load(programPath.c_str(), EVXA::NO_WAIT, EVXA::DISPLAY,
                                const_cast<const char **> ( args_passing_along ));
        if (sts == EVXA::LOAD_FAILED)
        {
            set_program_load_status(Idle);
            update_progress_bar("Load", (std::string("Loading failed: ") + program->getStatusBuffer()).c_str());
            return;
        }
        else if (sts == EVXA::CONNECT_NOT_ALLOW)
        {
            // case where optool is attempting to load a program that is uxi native
            set_program_load_status(Idle);
            display_uxi_release_warning(program->getStatusBuffer());
            return;
        }
        PrintTimeMessage("Finished ProgramControl::load()\n");

        // reconnect_notification because load may have caused a restartTester
        reconnect_notification();

        uic->setSensitivity("no_prog", False);
        set_program_load_status(Requested); // internally will call turn_off_envision_tools
        update_progress_bar("Load %d%% complete", info);

        ProgChekStatus = True;

        Display* d = XtDisplay(toplevel);
        Window window = XtWindow(toplevel);
        XRaiseWindow(d, window);
        XWindowAttributes xwa;
        if (XGetWindowAttributes(d, window, &xwa) &&
            xwa.map_state == IsViewable)
           XSetInputFocus(d, window, RevertToNone, CurrentTime);

        for( int ii = 0; ii < num_args; ii++ )
           if( args_passing_along[ii] ) delete[] args_passing_along[ii];

    }
    else
        errMgr->issue(ERR_ERROR,
                      "\"%s\" command has no parameters", (char*)cmd.data());
}

static void display_compile_method( Widget the_parent )
{
   Widget compile_method = XtVaCreateManagedWidget( "DLLTitle",
                                                    xmRowColumnWidgetClass,
                                                    the_parent, XmNorientation,
                                                    XmHORIZONTAL, XmNmarginHeight,
                                                    0, NULL );

   XmString xmstr = XmStringCreateLtoR( const_cast<char*>("Auto Compilation of\nDynamic-Linked Method:"),
                                        XmSTRING_DEFAULT_CHARSET );
   XtVaCreateManagedWidget( "DLLTitle", xmLabelWidgetClass, compile_method,
                            XmNlabelString, xmstr, NULL );
   XmStringFree( xmstr );

   static char *compile_method_labels[] = { const_cast<char*>("Off"), const_cast<char*>("On") };

   RadioBox* compile_method_rb = new RadioBox( compile_method,
                                               XtNumber( compile_method_labels ),
                                               compile_method_labels,
                                               &selected_compile_method );

   XtVaSetValues( compile_method_rb->wRadio, XmNpacking, XmPACK_TIGHT,
                  XmNmarginHeight, 0, NULL );
} // display_compile_method */

 // 134290 - in order to handle the switching between session types,
 // I added the enableIt boolean to know if we should enable/disable the cadence bins
static void display_autobin_radiobox( Widget the_parent, bool enableIt )
{
   // 134290 - in order to handle the switching between session types,
   // I had to make these statically avalable so things could be reset and enabled/disabled
   // if reopened in the new session.
   static Widget autobins = NULL;
   static RadioBox* autobins_rb = NULL;

   if(!autobins)
   {
     autobins = XtVaCreateManagedWidget( "AutobinTitle",
                                  xmRowColumnWidgetClass,
                                  the_parent, XmNorientation,
                                  XmHORIZONTAL, XmNmarginHeight,
                                  0, NULL );

     XmString xmstr = XmStringCreateLtoR( const_cast<char*>("Auto Creation of \nCadence Bins:"),
                                          XmSTRING_DEFAULT_CHARSET );
     XtVaCreateManagedWidget( "AutobinTitle", xmLabelWidgetClass, autobins,
                              XmNlabelString, xmstr, NULL );
     XmStringFree( xmstr );

     static const char *autobins_labels[] = { "Off", "On" };

     autobins_rb = new RadioBox( autobins,
                                 XtNumber( autobins_labels ),
                                 (char **)autobins_labels,
                                 &selected_autobins );

     XtVaSetValues( autobins_rb->wRadio, XmNpacking, XmPACK_TIGHT,
                    XmNmarginHeight, 0, NULL );
   }

   // 134290 - in order to handle the switching between session types,
   if(!enableIt)
   {
     selected_autobins = 0; // make sure this is turned off if we're doing unison
     if (autobins_rb) autobins_rb->resetToggles(0); // make sure it LOOKS off

   }
   if (autobins)  XtSetSensitive(autobins, enableIt);// 134290

   XmString xmstr = XmStringCreateLtoR( const_cast<char*>("Auto Creation of \nCadence Bins:"),
                                        XmSTRING_DEFAULT_CHARSET );
   XtVaCreateManagedWidget( "AutobinTitle", xmLabelWidgetClass, autobins,
                            XmNlabelString, xmstr, NULL );
   XmStringFree( xmstr );

   static char *autobins_labels[] = { const_cast<char*>("Off"), const_cast<char*>("On") };
} // display_autobin_radiobox */

static void display_extref_radiobox( Widget the_parent )
{
   Widget extref = XtVaCreateManagedWidget( "ExtRefTitle",
                                                    xmRowColumnWidgetClass,
                                                    the_parent, XmNorientation,
                                                    XmHORIZONTAL, XmNmarginHeight,
                                                    0, NULL );

   XmString xmstr = XmStringCreateLtoR( const_cast<char*>("Create External Reference: "),
                                        XmSTRING_DEFAULT_CHARSET );
   XtVaCreateManagedWidget( "ExtRefTitle", xmLabelWidgetClass, extref,
                            XmNlabelString, xmstr, NULL );
   XmStringFree( xmstr );

   static char *extref_labels[] = { const_cast<char*>("Off"), const_cast<char*>("On") };

   RadioBox* extref_rb = new RadioBox( extref,
                                               XtNumber( extref_labels ),
                                               extref_labels,
                                               &selected_extref );

   XtVaSetValues( extref_rb->wRadio, XmNpacking, XmPACK_TIGHT,
                  XmNmarginHeight, 0, NULL );
} // display_extref_radiobox */

static void load_test_program_browse()
{
    if (!load_file_browse)
    {
        load_file_browse
            = CreateFileSelectionDialog(uic_widget,
                                        "LoadTestProgram",
                                        (XtCallbackProc)load_test_program_callback, 
                                        0);
                                        
        // Set the file dialog to a reasonable width/height so it
        // doesn't need to be resized by the user.  RM 2015-07-13
        XtVaSetValues(load_file_browse, XmNwidth,  400, NULL);
        XtVaSetValues(load_file_browse, XmNheight, 550, NULL);

        //XtVaSetValues(load_file_browse, XmNresizePolicy, XmRESIZE_NONE, NULL); //LTXun18146 -phud
        set_pattern(load_file_browse);
        display_compile_method( load_file_browse );
    }
    else if (raise_if_managed(load_file_browse))
        return;

    setFileSelectOkSensitive(load_file_browse);
    set_dir_mask(load_file_browse);
    XtManageChild(load_file_browse);

}

static void load_test_program_callback(Widget w, XtPointer,
                                       XmFileSelectionBoxCallbackStruct* cbs)
{
    XtUnmanageChild(w);

    if (cbs->reason == XmCR_CANCEL)
        return;

    char* path;

    if (!XmStringGetLtoR(((XmFileSelectionBoxCallbackStruct*)cbs)->value,
                         XmSTRING_DEFAULT_CHARSET, &path))
        return;

    load_test_program_format(path, NULL);
    
    XtFree(path);
}

static void load_test_program_format(char* path, XtPointer)
{
    extern std::string selected_prog_tpra; // tpra file to be used with -load option

    std::string cmd = "load_test_program ";
    cmd += path;
    if (!selected_prog_tpra.empty())
        cmd += " " + selected_prog_tpra;

    uic_callback(NULL, (char*)cmd.c_str(), NULL);
}

//113845 MEM added to get around the user's double clicking too fast
static void multi_load_test_program_format(char * path, XtPointer ptr)
{
	if (ml)
	{
		ml->hideDialog();
		load_test_program_format(path, ptr);
	}
}
static void load_test_program_multi_level(char* file,
                                          Boolean browse, Boolean leaf)
{
    static Widget help;
    STS sts;

    if (load_file_browse && raise_if_managed(load_file_browse))
        return;

    if (!ml)
    {
        ml = new MultiLevel(uic_widget, NULL,
                            (PageChangedCallbackType) multi_load_test_program_format,
                            "Select Test Program to Load", NULL, sts);
        if (!sts.ok())
        {
            printf("Cannot use multilevel file: %s\n", sts.msg());
            delete ml;
            ml = 0;
            return;
        }


        help = XmSelectionBoxGetChild(ml->selection_box,
                                      XmDIALOG_HELP_BUTTON);
        XtAddCallback(ml->selection_box, XmNhelpCallback,
                      (XtCallbackProc)browse_button_callback, (XtPointer)0);
    }
    else if (raise_if_managed(ml->selection_box))
        return;


    ml->displayDialog(file, sts);
    if (!sts.ok())
    {
        printf("Cannot display multilevel file '%s': %s\n",
               file, sts.msg());
    }

    if (browse)
        XtManageChild(help);
    else
        XtUnmanageChild(help);

    if (leaf)
        ml->setShowLeaf(True);
    else
        ml->setShowLeaf(False);

    return;
}


static Widget loop_control_make()
{
    Widget form = CreateDialogShell(uic_widget, uic_callback_struct->event, "LoopControl");

    XtVaSetValues(form, XmNwidth, 500, XmNmarginWidth, 3,  XmNmarginHeight, 10,  NULL);
    
    Widget label = XtVaCreateManagedWidget("Loop Count: ",
                                           xmLabelWidgetClass, form,
                                           XmNalignment, XmALIGNMENT_BEGINNING,
                                           XmNtopAttachment, XmATTACH_FORM,
                                           XmNleftAttachment, XmATTACH_FORM,
                                           XmNleftOffset, 90,
                                           NULL);
    

    loop_count_text = XtVaCreateManagedWidget("loop_count_text",
                                              xmTextFieldWidgetClass, form,
                                              XmNleftAttachment, XmATTACH_WIDGET,
                                              XmNleftWidget, label,
                                              XmNleftOffset, 5,
                                              XmNrightAttachment, XmATTACH_FORM,
                                              XmNrightOffset, 25,
                                              XmNtopAttachment, XmATTACH_FORM,
                                              NULL);
    
    //LTXun22982  -phu: added Delay (secs) Between Loops option:
   
    label = XtVaCreateManagedWidget("Delay Between Runs: ",
                                    xmLabelWidgetClass, form,
                                    XmNalignment, XmALIGNMENT_BEGINNING,
                                    XmNtopAttachment, XmATTACH_WIDGET,
                                    XmNtopWidget, label,
                                    XmNtopOffset, 10,
                                    //XmNleftAttachment, XmATTACH_FORM,
                                    XmNrightAttachment, XmATTACH_OPPOSITE_WIDGET,
                                    XmNrightWidget, label,
                                    NULL);
    
    loop_delay_text =  XtVaCreateManagedWidget("loop_delay_text",
                                               xmTextFieldWidgetClass, form,
                                               XmNleftAttachment, XmATTACH_WIDGET,
                                               XmNleftWidget, label,
                                               XmNleftOffset, 5,
                                               XmNtopAttachment, XmATTACH_WIDGET,
                                               XmNtopWidget, loop_count_text,
                                               //XmNtopOffset, 10,
                                               XmNrightAttachment, XmATTACH_FORM,
                                               XmNrightOffset, 25,
                                               NULL);
    
    XmTextSetString(loop_delay_text, const_cast<char*>("0"));  // default value is 0 seconds
    
    check_unsigned(loop_count_text);
    check_unsigned(loop_delay_text);

    label = XtVaCreateManagedWidget("Delay Units: ",
                                    xmLabelWidgetClass, form,
                                    XmNalignment, XmALIGNMENT_BEGINNING,
                                    XmNtopAttachment, XmATTACH_WIDGET,
                                    XmNtopWidget, label,
                                    XmNtopOffset, 12,
                                    //XmNleftAttachment, XmATTACH_FORM,
                                    XmNrightAttachment, XmATTACH_OPPOSITE_WIDGET,
                                    XmNrightWidget, label,
                                    NULL);

    Widget radio_form = XtVaCreateManagedWidget("radio_form",
                                                xmFormWidgetClass, form,
                                                XmNleftAttachment, XmATTACH_WIDGET,
                                                XmNleftWidget, label,
                                                XmNleftOffset, 5,
                                                XmNtopAttachment, XmATTACH_WIDGET,
                                                XmNtopWidget, loop_delay_text,
                                                XmNtopOffset, 10,
                                                XmNrightAttachment, XmATTACH_FORM,
                                                NULL);
    
    static char *labels[] = { const_cast<char*>("sec"), const_cast<char*>("msec") };
    RadioBox* units_rb = new RadioBox( radio_form,
                                       XtNumber( labels ),
                                       labels,
                                       &selected_loop_delay_units );
    XtVaSetValues( units_rb->wRadio, XmNpacking, XmPACK_TIGHT,
                   XmNmarginHeight, 0,                 
                   NULL );    
    units_rb->notifyProc(change_loop_delay_units_callback, (XtPointer) NULL);
    
    loop_stop_sts = XtVaCreateManagedWidget("Stop On First Failure",
                                            xmToggleButtonWidgetClass, form,
                                            XmNalignment, XmALIGNMENT_BEGINNING,
                                            XmNtopAttachment, XmATTACH_WIDGET,
                                            XmNtopWidget, label,
                                            XmNtopOffset, 10,
                                            XmNleftAttachment, XmATTACH_FORM,
                                            XmNleftOffset, 20,
                                            NULL);

    XtAddCallback(loop_stop_sts, XmNvalueChangedCallback,
                 (XtCallbackProc) stop_on_fail_callback,
                 (XtPointer) NULL);


    HandleTextFieldTraversal(loop_count_text);
    HandleTextFieldTraversal(loop_delay_text);  // LTXun22982 -phu

    Widget loopsep
        = XtVaCreateManagedWidget("separator",
                                  xmSeparatorGadgetClass, form,
                                  XmNtopAttachment, XmATTACH_WIDGET,
                                  XmNtopWidget,loop_stop_sts ,
                                  XmNtopOffset, 25,
                                  XmNleftAttachment, XmATTACH_FORM,
                                  XmNrightAttachment, XmATTACH_FORM,
                                  NULL);

    ButtonBox* b_box = new ButtonBox(form);
    ButtonBox* dismiss_b_box = new ButtonBox(form);
    b_box->addButton("Start", NULL, loop_start_callback, 0, true);
    b_box->addButton("Stop", NULL, loop_stop_callback, 0);
    b_box->addButton("Automatic", NULL, loop_automatic_callback, 0);
    dismiss_b_box->addButton(" Dismiss ", NULL, loop_dismiss_callback, 0);
    loop_start_button = b_box->children[0];
    loop_stop_button = b_box->children[1];
    loop_automatic_button = b_box->children[2];
    loop_dismiss_button = dismiss_b_box->children[0];
    XtVaSetValues(form, XmNdefaultButton, b_box->defaultButton, NULL);

    constrainShellSize(XtParent(form),
                       ShellMinWidth| ShellMaxHeight | ShellMinHeight);

    XtAddCallback(loop_count_text, XmNactivateCallback, defaultButtonActivate,
                  (XtPointer) b_box->defaultButton);

    // LTXun22982  -phu
    XtAddCallback(loop_delay_text, XmNactivateCallback, defaultButtonActivate,
                  (XtPointer) b_box->defaultButton);

    // Message Window
    Widget LogLabel = XtVaCreateManagedWidget("Status:",
                                              xmLabelWidgetClass, form,
                                              XmNtopAttachment, XmATTACH_WIDGET,
                                              XmNtopWidget, loopsep,
                                              XmNtopOffset, 5,
                                              XmNrightOffset, 5,
                                              XmNleftAttachment, XmATTACH_FORM,
                                              XmNleftOffset, 5,
                                              NULL);
    Widget loopsep2
        = XtVaCreateManagedWidget("separator",
                                  xmSeparatorGadgetClass, form,
                                  XmNtopAttachment, XmATTACH_WIDGET,
                                  XmNtopWidget, LogLabel ,
                                  XmNtopOffset, 5,
                                  XmNleftAttachment, XmATTACH_FORM,
                                  XmNrightAttachment, XmATTACH_FORM,
                                  NULL);

    loop_msg_box = XtVaCreateManagedWidget("MsgArea",
                                           xmTextFieldWidgetClass, form,
                                           XmNeditable, False,
                                           XmNcursorPositionVisible, False,
                                           XmNhighlightThickness, 0,
                                           XmNnavigationType, XmNONE,
                                           XmNtopAttachment, XmATTACH_WIDGET,
                                           XmNtopWidget, loopsep,
                                           XmNtopOffset, 1,
                                           XmNleftAttachment, XmATTACH_WIDGET,
                                           XmNleftWidget, LogLabel,
                                           XmNleftOffset, 3,
                                           XmNrightAttachment, XmATTACH_FORM,
                                           XmNrightOffset, 5,
                                           //XmNbottomAttachment, loopsep2,
                                           //XmNbottomOffset, 5,
                                           NULL);
    loop_message(NULL);


    XtVaSetValues(b_box->wBox,
                  XmNtopAttachment, XmATTACH_WIDGET,
                  XmNtopWidget, loopsep2,
                  XmNtopOffset, 10,
                  XmNleftAttachment, XmATTACH_FORM,
                  XmNrightAttachment, XmATTACH_FORM,
                  XmNbottomAttachment, XmATTACH_WIDGET,
                  XmNbottomWidget,dismiss_b_box->wBox,
                  XmNbottomOffset,10,
                  NULL);


    XtVaSetValues(dismiss_b_box->wBox,
                  XmNleftAttachment, XmATTACH_FORM,
                  XmNrightAttachment, XmATTACH_FORM,
                  XmNbottomAttachment, XmATTACH_FORM,
                  XmNbottomOffset,10,
                  NULL);

    return form;
}

static void loop_dismiss_callback(Widget, XtPointer, XtPointer)
{
    XtUnmanageChild(loop_control);
}

static void change_loop_delay_units_callback(XtPointer)
{
  if(selected_loop_delay_units)
    {      
      selected_loop_delay_units = 1;
      //fprintf(stderr, "\nChanged UNITS to millisecs...\n");
    }
  else
    {
      selected_loop_delay_units = 0;
      //fprintf(stderr, "\nChanged UNITS to secs...\n");  
    }
}

static void stop_on_fail_callback(Widget, int, XmToggleButtonCallbackStruct* cbs)
{
   if(cbs->set)
     set_stop_on_first_fail(True);
   else
     set_stop_on_first_fail(False);
}

static void loop_automatic_callback(Widget, XtPointer, XtPointer)
{
    // LTXun22982 -phu
    // Store the loop delay input.
    char *p = XmTextGetString(loop_delay_text);
    if ( sscanf(p, "%d", &loop_delay) == 0 )
        loop_delay = 0;
    XtFree(p);

    Keep_Looping = True;
    automatic_loop_counter = 0;
    loop_count = 1;
    loop_counter = 0;
    tp_looping = True;
    tp_looping_next_run_pass = 0;
    set_loop_control_sensitivity(False);  // LTXun22982 -phu
    start_program();
}

static void loop_start_callback(Widget, XtPointer, XtPointer)
{
    char* p = XmTextGetString(loop_count_text);
    int i = sscanf(p, "%d", &loop_count);
    XtFree(p);

    // LTXun22982 -phu
    // Store the loop delay input.
    p = XmTextGetString(loop_delay_text);
    if ( sscanf(p, "%d", &loop_delay) == 0 )
        loop_delay = 0;
    XtFree(p);

    if ((loop_count == 0) || (i == 0))
        loop_count = 1;
    loop_counter = 0;
    tp_looping = True;
    tp_looping_next_run_pass = 0;
    set_loop_control_sensitivity(False);  // LTXun22982 -phu
    start_program();
    loop_message(NULL);
}

static void loop_stop_callback(Widget, XtPointer, XtPointer)
{
    tp_looping = False;
    Keep_Looping = False;

    // LTXun22982 -phu
    //set loop_count, loop_delay, loop_counter to 0
    loop_counter = loop_count = loop_delay = 0; 
    set_loop_control_sensitivity(True); 
    if (loop_timeout_id && loop_timeout_id != swto_InputId)
    {
        XtRemoveTimeOut(loop_timeout_id);
        loop_timeout_id = 0;
    }
    uic->setStatusArea("ExecuteMode", "Idle");
    display_testhead_connection(TesterReady);
    loop_message(NULL);
    info_message("");    
}


static void set_loop_control_sensitivity(Boolean state)
{
    // do this only if the loop control tool exists
    if (loop_control)
    {
        XtSetSensitive(loop_automatic_button, state);
        XtSetSensitive(loop_start_button, state);
        XtSetSensitive(loop_count_text, state);
        XtSetSensitive(loop_delay_text, state);
    }
}

static void new_program_name(void*, char* name)
{
    char cmd[MAXPATHLEN+24] = "";
    rename_box = NULL;

    if (!name)
        return;
    else if (strlen(name) > MAXPATHLEN)
    {
         errMgr->issue(ERR_ERROR, "Cannot rename test program: new name given is too long.");
         return;
    }

    sprintf(cmd, "rename_program %s", name);
    uic_callback(NULL, cmd, NULL);
}

void new_test_program()
{
    HString cmd = tkn_cur_tok.str;

    COUNT tkn_typ = tkn_get();
    if (tkn_typ != TKN_EOL)
    {
        program->clearStatus();
        PrintTimeMessage("%s: Requesting new program\n", application_name);
        set_program_load_status(Requested);
        program->newProgram( EVX_UNISON_SESSION_TYPE, tkn_cur_tok.str,  //129043 VG
                            EVXA::NO_WAIT, EVXA::DISPLAY, const_cast<const char **>(unknown_args));
        if (test_program_status(cmd.data(), (char *) "Loading new test program"))
        {
            uic->setSensitivity("no_prog", False);
            new_program = True;
        }
    } 
}

static void new_test_program_name(void*, char* name)
{
    new_box = NULL;

    if (!name)
        return;

    HString cmd = "new_test_program ";
    cmd += name;
    uic_callback(NULL, (char*) cmd.data(), NULL); 
}

static void new_fail_limit_value(void*, char* value)
{
    fail_limit_box = NULL;

    if (!value)
        return;

    strcpy(fail_limit_value, value);
}

static void new_max_line_value(void*, char* value)
{
    max_line_box = NULL;

    if (!value)
        return;

    strcpy(max_line_value, value);
}

// -h- static int parse_progress_message(const char *msg, **parsed_msg)
//
// Certain state notifications generate messages of the form "<pct>; <msg>",
// where <pct> represents the percentage of the current operation that has
// been completed so far, and <msg> is an accompanying text message..  This
// routine parses these messages, returning the percent value and setting
// *parsed_msg to point to the accompanying message.  If the input string
// doesn't begin with a legitimate percent value or contains no delimiter
// (";"), we return -1.
static int parse_progress_message(const char *msg, char **parsed_msg)
{
    signed int pct;
    char *tmp, *tmp2;

    *parsed_msg = (char *)msg;

    if (msg == NULL)
        return -1;

    pct = strtol(msg, &tmp, 10);

    if (tmp == msg)                       // no integer value found
        return -1;
    else
    {
        if (!(tmp2 = strchr(tmp, ';')))   // no delimiter found
            return -1;
        else
            while (*tmp2 == ';' || isspace(*tmp2))
                tmp2++;                   // skip over delimiter and space
    }

    *parsed_msg = tmp2;

    if (pct > 100)
        pct = 100;
    if (pct < 0)
        pct = 0;

    return (int)pct;
}

void show_new_test_program_box()
{
    if (new_box == NULL)
        {
        strcpy(default_prog_name, "Untitled");
        new_box = new SimpleInput(uic_widget,
                                  "NewProgram",
                                  "Program Name:",
                                  new_test_program_name,
                                  NULL,
                                  (char *)default_prog_name,
                                  (XtCallbackProc) program_name_verify,
                                  (uic_callback_struct) ?
                                  uic_callback_struct->event : NULL,
                                  False);
        new_box->validateProc(program_name_validate);
        }
    new_box->display();
}

void overlay_file()
{
    HString cmd = tkn_cur_tok.str;
    HString info = "Overlaying file ";

    COUNT tkn_typ = tkn_get();
    if (tkn_typ != TKN_EOL)
    {
        cmd += " ";
        cmd += tkn_cur_tok.str;
        info += tkn_cur_tok.str;
        program->clearStatus();
        PrintTimeMessage("%s: Requesting program overlay\n", application_name);
	// check if the file is the exact same eva file
	// in the process model project, only eva file is supported
	if(envision_program)
	{
            char str[MAX_PATH_LEN];
            char *str1;
	    str1 = strrchr(tkn_cur_tok.str, '/');
	    if(str1)
	        str1 += 1;
	    else
	        str1 = tkn_cur_tok.str;
	    sprintf(str, "%s.eva", program->getProgramName());
	    if(str1 && *str1 && !strcmp(str1, str))
	    {
	        errMgr->issue(ERR_ERROR,
                  "\"%s\" cannot overlay the same program", (char*)cmd.data());
	        return;
	    }
	}

        EVXAStatus status;
        uic->setSensitivity("prog_notrun", False); // don't need to call turn_off_envision_tools since this is an off
        status = program->overlay(tkn_cur_tok.str, selected_compile_method, selected_autobins, selected_extref, EVXA::NO_WAIT);
        if (status != EVXA::OK)  // if overlay request failed, we need to enable the buttons back
        {
            errMgr->issue(ERR_ERROR,"Overlaying \"%s\" failed!\nReason: %s", (char*)cmd.data(), program->getStatusBuffer());
            uic->setSensitivity("prog_notrun", True);
            disableOverlay();
            disableSaveAs();
            turn_off_non_session_tools(); // internally checks if in session type
        } 
        //test_program_status(cmd, info); // Don't update buttons here. Wait for appropriate state notification to update then
    }
    else
        errMgr->issue(ERR_ERROR,
                      "\"%s\" command has no parameters", (char*)cmd.data());
}

static void overlay_file_callback(Widget w, XtPointer,
                                  XmFileSelectionBoxCallbackStruct* cbs)
{
    XtUnmanageChild(w);
    XmUpdateDisplay(XtParent(w)); //this will cause the fileselection dialog to unmanage immediately

    if (cbs->reason == XmCR_CANCEL)
        return;

    char* path;

    if (!XmStringGetLtoR(((XmFileSelectionBoxCallbackStruct*)cbs)->value,
                         XmSTRING_DEFAULT_CHARSET, &path))
        return;

    char cmd[MAXPATHLEN+128];
    sprintf(cmd, "overlay_file %s", path);
    uic_callback(NULL, cmd, NULL);
    XtFree(path);
}

void flow_policy_option()
{
    HString cmd = tkn_cur_tok.str;
    EVX_FlowPolicy policy = EVX_FlowPolicyFastBin; // this is the default state?

    COUNT tkn_typ = tkn_get();
    if (tkn_typ != TKN_EOL)
    {
        Boolean match = TRUE;
        if (strcmp(tkn_cur_tok.str, "fast_binning") == 0)
            policy = EVX_FlowPolicyFastBin;
        else if (strcmp(tkn_cur_tok.str, "run_to_end") == 0)
            policy = EVX_FlowPolicyRunToEnd;
        else if (strcmp(tkn_cur_tok.str, "override_fails") == 0)
            policy = EVX_FlowPolicyOverrideFails;
        else if (strcmp(tkn_cur_tok.str, "override_trigger") == 0)
            policy = EVX_FlowPolicyOverrideTrigger;
        else
            match = FALSE;

        if (match)
        {
            program->clearStatus();
            program->setFlowPolicy (policy);
            display_program_error_status(cmd);
        }
        else
            errMgr->issue(ERR_ERROR,
                          "\"%s\" command invalid parameter:\n   %s",
                          (const char*)cmd,
                          tkn_cur_tok.str);
    }
    else
        errMgr->issue(ERR_ERROR, "\"%s\" command has no parameters",
                      (const char*)cmd);
}

//  LTXun03099 4-9-99 VG
// called after a program is loaded, other things in
// init_program_control() probably should go in here also,
// because when a program is unloaded, then re-loaded, it
// is not called again, which is the mistake I made...
void program_loaded()
{
    PrintTimeMessage("program_loaded()\n" );


    EVX_SESSION_TYPE sessiontype = EVX_NO_SESSION_TYPE;
    if ( program->isSessionTypeUnison() )
	sessiontype = EVX_UNISON_SESSION_TYPE;
#ifdef UNUSED_CADENCE
    else if ( program->isSessionTypeCadence() )
	sessiontype = EVX_CADENCE_SESSION_TYPE;
#endif // UNUSED_CADENCE

    update_session_state(sessiontype);
    set_program_load_status(Idle); // internally will call turn_off_envision_tools
    load_spreadsheets(); //10-7-98 VG

    modified_program = False;
    dlogsetup_loadstatus();
    uic->setSensitivity("pause_curi", true);
}

static Boolean program_name_validate(void*, char* test)
{
    return (!isdigit(*test));
}

static void program_name_verify(Widget w, XtPointer, XmTextVerifyPtr cbs)
{
    if (cbs->text->ptr)
    {
        for (int i = 0; i < cbs->text->length; ++i)
        {
            char c = cbs->text->ptr[i];
            if (isalpha(c) || (c == '_') || isdigit(c))
                continue;

            cbs->doit = False;
            XBell(XtDisplay(w), 50);
            return;
        }
    }
}

static void isdigit_verify(Widget w, XtPointer, XmTextVerifyPtr cbs)
{
    if (cbs->text->ptr)
    {
        for (int i = 0; i < cbs->text->length; ++i)
        {
            char c = cbs->text->ptr[i];
			if ((c == '-') || isdigit(c))
                continue;

            cbs->doit = False;
            XBell(XtDisplay(w), 50);
            return;
        }
    }
}

void program_run_state(Boolean running)
{
    program->clearStatus();

    // isProgramLoading returns True even if the program is still being
    // loaded, so we need to check the program_loading flag too...
    //fprintf(stderr, "Current load status is: %d\n", load_status);

    if (load_status != Loaded)
    {
        uic->setStatusArea("ExecuteMode", "");
        return;
    }

    const char* exec;
    char loop_msg[128];

    if (!EvxBrkp)
    {
        uic->setSensitivity("prog_notrun", !running);
        if (!running)
        {
            disableOverlay();
            disableSaveAs();
        }
        updateLotUserItems(!running); // internally calls turn_off_envision_tools
    }

    if (!envision_program)    uic->setSensitivity("envision", False); // don't need turn_off_envision_tools since False
    if (!cadence_program)
    {
        //uic->setSensitivity("cadence", False);
        //uic->setSensitivity("cadence_dlog", False); // cadence_dlog no longer supported
    }

    if (running && (loop_counter < loop_count) && !Keep_Looping)
    {
        sprintf(loop_msg, "Looping (%d/%d)", loop_counter+1, loop_count);
        exec = loop_msg;
        loop_message(exec);
    }
    else if (running && Keep_Looping)
    {
        sprintf(loop_msg, "Automatic Loop count %ld", automatic_loop_counter+1);
        exec = loop_msg;
        loop_message(exec);
    }
    else if (running)
        exec = "Running";
    else if (tp_looping)
    {
        if (tp_looping_next_run_pass == 2 && (++loop_counter < loop_count)&& !Keep_Looping)
        {
            tp_looping_next_run_pass = 0;
            PrintTimeMessage("program_run_state(): starting next run; "
                             "state=%s, loop=%d/%d\n",
                             (running) ? "starting" : "done",
                             loop_counter+1, loop_count);
      
            // LTXun22982 -phu
            // If delay is specified, set the Xserver timer to that many seconds.
            // When the timer expires, invokes start_program to run the next execution.
            //info_message("Pausing for %d seconds.  Please wait...", loop_delay);
            if(selected_loop_delay_units == 1)
              loop_timeout_id =  XtAppAddTimeOut(app_context, loop_delay, (XtTimerCallbackProc)start_program, NULL);
            else
              loop_timeout_id =  XtAppAddTimeOut(app_context, loop_delay * 1000, (XtTimerCallbackProc)start_program, NULL);

        }
        else if (tp_looping_next_run_pass == 2 && Keep_Looping)
        {
            tp_looping_next_run_pass = 0;
            PrintTimeMessage("program_run_state(): starting next run; "
                             "state=%s, loop=%d/%d\n",
                             (running) ? "starting" : "done",
                             loop_counter+1, loop_count);

            // LTXun22982 -phu
            // If delay is specified, set the Xserver timer to that many seconds.
            // When the timer expires, invokes start_program to run the next execution.
            //info_message("Pausing for %d seconds.  Please wait...", loop_delay);
            if(selected_loop_delay_units == 1)
              loop_timeout_id =  XtAppAddTimeOut(app_context, loop_delay, (XtTimerCallbackProc)start_program, NULL);
            else
              loop_timeout_id =  XtAppAddTimeOut(app_context, loop_delay * 1000, (XtTimerCallbackProc)start_program, NULL);
            
            automatic_loop_counter++;
        }
        else
        {
            PrintTimeMessage("program_run_state(): state=%s, loop=%d/%d\n",
                             (running) ? "starting" : "done",
                             loop_counter, loop_count);
        }
        if ((loop_counter == loop_count) && !Keep_Looping)
        {
            // Now update the Loop Control tool
            exec = "Idle";
            tp_looping = False;
            tp_looping_next_run_pass = 0;
            loop_counter = loop_count = loop_delay = 0;
            uic->setStatusArea("ExecuteMode", exec);
            set_loop_control_sensitivity(True); 
            loop_message(NULL);
        }
        return; //do an early return to avoid update too often(causes flickering
        //effect
    }
    else
    {
        exec = "Idle";
        tp_looping = False;
        tp_looping_next_run_pass = 0;
        loop_counter = loop_count = 0;
    }
    uic->setStatusArea("ExecuteMode", exec);

    if (!running) update_front_panel_quick(); // 129913 update front panel on ready/idle VG

    PrintTimeMessage("program_run_state(): state=%s, loop=%d/%d\n",
                     (running) ? "starting" : "done", loop_counter, loop_count);
}

void program_saved()
{
    PrintTimeMessage("program_saved()\n" );
    set_program_save_status(Idle); // internally calls turn_off_envision_tools
    if (unload_pending)
    {
        internal_unload_test_program();
    }

    // If this save was generated on exit, resume the exit process...
    if ( (exit_phase > 0) )
    {
        XtAppAddWorkProc(app_context, (XtWorkProc)do_exit, NULL);
    }
}

void program_unloaded()
{
    uic->setSensitivity("pause_curi", false);
    modified_program = False;
    new_program = False;
    load_status = UnLoaded;
    clear_off_status_areas();

    // If this unload was generated on exit, resume the exit process...
    if (exit_phase > 0)
        XtAppAddWorkProc(app_context, (XtWorkProc)do_exit, NULL);

}

void program_unloading()
{
    PrintTimeMessage("program_unloading ()\n" );
    set_busy_cursor(True);
    load_status = IsUnloading;
    set_program_group_buttons(False, False); // internally calls turn_off_envision_tools
    unload_spreadsheets(); // 10-7-98 VG
    unload_datalog_box();
    info_message("Test program unloading");
}


void rename_program()
{
    //    not_implemented_yet();
    HString cmd = tkn_cur_tok.str;
    char program_name[MAXPATHLEN];

    tkn_get();
    
    PrintTimeMessage("%s: Renaming program: %s\n", application_name, tkn_cur_tok.str);
    sprintf(program_name, "'%s'", tkn_cur_tok.str);

    program->setProgramName(program_name);
    if(!display_program_error_status(cmd))
        return;

    // Display modified name in the window
    const char* prog = program->getExpression("TestProgData.ObjName", EVX_SHOW_VALUE);
    uic->setStatusArea("Program", prog);

    if(display_program_error_status(cmd))
        modified_program = True;
}

void restart_program()
{
    program->clearStatus();
    PrintTimeMessage("%s: Requesting program restart\n", application_name);
    program->restart(EVXA::NO_WAIT);
    //uic->setSensitivity("prog_notrun", False);
    display_program_error_status(tkn_cur_tok.str);
}

void save_test_program()
{
    if (new_program)
    {
        show_save_as_test_program_box();
        return;
    }

    program->clearStatus();
    const char* prog = program->getProgramPath();
    PrintTimeMessage("save_test_program() prog = `%s`\n", prog?prog:"NULL" );
    if (display_program_error_status(tkn_cur_tok.str))
    {
        if (access(prog, W_OK) != 0)
        { // no write access - issue a warning...
            char szError[1024];
            errMgr->issue(ERR_ERROR,
                          "Unable to write to file %s.\n\n%s",
                          prog, strerror_r(errno, szError, 1024));
            return;
        }
        PrintTimeMessage("%s: Requesting program save\n", application_name);
        set_program_save_status(Requested); // internally calls turn_off_envision_tools
        update_progress_bar("Save %d%% complete", "Saving test program");
        uic->setSensitivity("no_prog", False);
        // don't need to do this here b/c of the set_program_save_status above and the set is False .
        // turn_off_envision_tools(); // internally checks unison mode   
        program->save(prog, EVXA::NO_WAIT);
    }
    if(display_program_error_status(tkn_cur_tok.str))
        modified_program = False;
}

void save_test_program_as()
{
    HString cmd = tkn_cur_tok.str;

    COUNT tkn_typ = tkn_get();

    // LTXun18164 -phud
    char* path = (char*)alloca(strlen(tkn_cur_tok.str)+1);
    strcpy(path, tkn_cur_tok.str);
    
    // LTXun18998 - daj - Rework LTXun18164 to give an error if we can not
    //  write to this file, unless the path doesn't exist.  The internals
    //  will handle this exceptional case.
    bool newfile = true;
    if (access(path, F_OK) == 0)
      {
	newfile = false;
      }
    FILE *fp = fopen(path, "a");
    if ( fp == NULL )
      {
        char szError[1024];
	/* should not proceed even if errno == 0 */
        errMgr->issue(ERR_ERROR, "Unable to write to file %s.\n\n%s",
                      tkn_cur_tok.str, strerror_r(errno, szError, 1024));
        return;
      }
    fclose(fp);
    if (newfile)
      {
	unlink(path);
      }
    // end LTXun18998
    // end LTXun18164
    
    if (tkn_typ != TKN_EOL)
    { 
        program->clearStatus();
        PrintTimeMessage("%s: Requesting program save as\n", application_name);
        set_program_save_status(Requested); // internally calls turn_off_envision_tools
        update_progress_bar("Save %d%% complete", "Saving test program");
        program->save(tkn_cur_tok.str, EVXA::NO_WAIT);
        cmd += " ";
        cmd += tkn_cur_tok.str;
        if(display_program_error_status(cmd))
        {
            new_program = False;
            modified_program = False;
	    PrintTimeMessage("program save as to `%s`\n", path );
        }
    }
    else
        errMgr->issue(ERR_ERROR,
                      "\"%s\" command has no parameters", (const char*)cmd);
}

static void save_test_program_callback(Widget w, XtPointer,
                                       XmFileSelectionBoxCallbackStruct* cbs)
{
    if (cbs->reason == XmCR_CANCEL)
    {
        // if the save was prompted for while exiting, cancelling the save
        // cancels the exit as well...
        exit_phase = 0;
        XtUnmanageChild(w);
        return;
    }

    char* path;

    if (!XmStringGetLtoR(((XmFileSelectionBoxCallbackStruct*)cbs)->value,
                         XmSTRING_DEFAULT_CHARSET, &path))
    {
        XtUnmanageChild(w);
        return;
    }

    HString  cmd = "save_test_program_as ";
    cmd += path;

    char* p = strrchr(path, '/');
    if (!p)
        p = path;
    else
        ++p;
    if (!strrchr(p, '.'))
    {
       const char* ext = tp_extension.data();
       PrintTimeMessage("sa - no ext, save test program as `%s`, extension is `%s` \n",
			path?path:"(NULL)", ext?ext:"(NULL)"); // 7-10-08 VG
       switch( ext[0] ) // since we havent had evcs for a decade or two, we will
	 {              // use the 1st car to make decision instead of the last. VG
          case 'e': cmd += ".eva"; break;
//           case 'c': cmd += ".evc"; break;  // LTXun01555 until resolved
          case 't': cmd += ".tp"; break;
          case 'm': cmd += ".mod"; break;
          case 'u': cmd += ".una"; break;  // 7-10-08 VG
       }
     }

      else
      {
         PrintTimeMessage("sa - has .ext, save test program as `%s`\n", path?path:"(NULL)"); // 7-10-08 VG
         char* dot_ptr = NULL;
         const char* una_ext = ".una";  // 7-10-08 VG
         const char* eva_ext = ".eva";
//          const char* evc_ext = ".evc";  // LTXun01555 until resolved
         const char* tp_ext =".tp";
         const char* mod_ext = ".mod";

	 const char* ext = tp_extension.data();
	 PrintTimeMessage("sa - ext (type of save) is `%s`\n", ext ? ext :"(NULL)"); // 7-10-08 VG

         // Check to see if the file extension is correct if not correct then append
         // the correct extension onto the file
         dot_ptr = strrchr(p,'.');
         PrintTimeMessage("sa - dot_ptr check is `%s`\n", dot_ptr ? dot_ptr :"(NULL)"); // 7-10-08 VG

         if (strcmp(dot_ptr, eva_ext) != 0 
	     && strcmp(dot_ptr, una_ext ) != 0  // 7-10-08 VG
//             &&  strcmp(dot_ptr,evc_ext) != 0   // LTXun01555 until resolved
             && strcmp(dot_ptr,tp_ext) != 0 
	     && strcmp(dot_ptr,mod_ext) != 0 )
	     {  //  The extension is not recogonized and the correct extension needs to be appended.
		 
		 PrintTimeMessage("sa - extension type not recogonized, dot_ptr %s for a  `%s`\n", 
				  dot_ptr ? dot_ptr :"(NULL)", ext ? ext :"(NULL)"); // 7-10-08 VG
		 switch( ext[0] )
		     {
		     case 'e': cmd += eva_ext; break;
//              case 'c': cmd += ".evc"; break; // LTXun01555 until resolved
		     case 't': cmd += tp_ext; break;
		     case 'm': cmd += mod_ext; break;
		     case 'u': cmd += una_ext; break;  // 7-10-08 VG
		     }
	     }
	 else if ( strcmp( "una (Unison ASCII)", ext) == 0 // the user wants a una but the .ext 
		   && strcmp ( dot_ptr, una_ext ) != 0 )   // doesnt match, append correct type. 123740
	     {
		 PrintTimeMessage("sa - una ext type mismatch, dot_ptr = `%s` ext = `%s`, fixing.\n", 
				  dot_ptr ? dot_ptr :"(NULL)", ext ? ext :"(NULL)");  
		 cmd += una_ext; // append the right thing
	     }
	 else if ( strcmp( "eva (enVision ASCII)", ext) == 0 && strcmp (dot_ptr, eva_ext ) != 0 ) 
	     {
		 PrintTimeMessage("sa - eva ext type mismatch, dot_ptr = `%s` ext = `%s`, fixing.\n", 
				  dot_ptr ? dot_ptr :"(NULL)", ext ? ext :"(NULL)"); 
		 cmd += eva_ext; 
		 
	     }
 	 else if ( strcmp( "tp  (cadence ASCII)", ext) == 0 && strcmp (dot_ptr, tp_ext ) != 0 ) 
	     {
		 PrintTimeMessage("sa - tp ext type mismatch, dot_ptr = `%s` ext = `%s`, fixing.\n", 
				  dot_ptr ? dot_ptr :"(NULL)", ext ? ext :"(NULL)"); 
	         cmd += tp_ext;
	     }
 	 else if ( strcmp( "mod (cadence ASCII)", ext ) == 0 && strcmp (dot_ptr, mod_ext ) != 0 ) 
	     {
		 PrintTimeMessage("sa - mod ext type mismatch, dot_ptr = `%s` ext = `%s`, fixing.\n", 
				  dot_ptr ? dot_ptr :"(NULL)", ext ? ext :"(NULL)");  
	         cmd += mod_ext;
	     }
      }
    
    PrintTimeMessage("sa - cmd is `%s`\n", cmd.data() ? cmd.data() :"(NULL)"); // 7-10-08 VG

    XtUnmanageChild(w);
    uic_callback(NULL, (char*)cmd.data(), NULL);
    XtFree(path);
}

static void save_as_help_callback(Widget w, XtPointer, XmAnyCallbackStruct * cbs)
{
    char help_file[MAXPATHLEN];

    const char *temp = ltx_transform_path("/ltx/help/optool/optool_save_as.hlp");
    strcpy (help_file, temp);
    ShowHelpFile(w, help_file, cbs->event);
    delete [] temp;
}

static void set_dir_mask(Widget fs)
{
    if (!test_program_path)
        return;

    XmString xm_pattern;
    XtVaGetValues(fs, XmNpattern, &xm_pattern, NULL);
    char* pattern;
    if (XmStringGetLtoR(xm_pattern, XmSTRING_DEFAULT_CHARSET, &pattern))
    {
        HString dirmask = test_program_path;
        dirmask += "/";
        dirmask += pattern;
        XmString xm_dirmask = XmStringCreateSimple((char*)dirmask.data());
        XmFileSelectionDoSearch(fs, xm_dirmask);
        XtFree(pattern);
        XmStringFree(xm_dirmask);
        XmStringFree(xm_pattern);
    }
}

static void set_pattern(Widget fs, int for_overlay)
{
    static FileFilter file_filter;
    init_file_filter(); // 133372 initialize file_filter_rc if not already done

    XtGetApplicationResources(toplevel,&file_filter,file_filter_rc,XtNumber(file_filter_rc),NULL,0);

    char *filter_str;

    if (for_overlay)
    {
        // The overlayNoCadence string doesn't include Cadence file suffixes (.tp and .vti).
        // It's used if we're doing an overlay when there are already Cadence program
        // elements loaded, since we currently don't support the overlay of additional
        // Cadence files...
        if (cadence_program)
            filter_str = file_filter.overlayNoCadence;
        else
            filter_str = file_filter.overlay;
    }
    else
    {
        filter_str = file_filter.load;
    }

    XmString string = XmStringCreateSimple(filter_str);
    XtVaSetValues(fs, XmNpattern, string, NULL);
    XmStringFree(string);
}

static void set_program_group_buttons(Boolean prog_loaded, Boolean no_prog)
{
    static Boolean old_loaded = False;
    if (!(old_loaded && prog_loaded))
        {
            uic->setSensitivity("prog_loaded", prog_loaded);
            uic->setSensitivity("dlog", prog_loaded);

            protectedProgram = (prog_loaded && program && program->getProtectedProgram());
            if (prog_loaded)
            {
                disableOverlay();
                disableSaveAs();
            }
        }
    if(no_prog)  // tester ready and no program loaded
        show_diag_panel_tester_ready();
    updateLotUserItems(prog_loaded);
    old_loaded = prog_loaded;
    uic->setSensitivity("no_prog", no_prog);
    if(current_panel_mode == ProductionPanelMode)
        uic->setSensitivity("prod_prg_loaded", prog_loaded);

    // LTXun22982 -phu
    if (loop_stop_button)
        XtSetSensitive(loop_stop_button, (load_status == Loaded));   

    turn_off_non_session_tools();// internally checks if the state is unison or legacy
}

Boolean set_program_load_status(ProgressStatus new_status)
{
    static ProgressStatus current_status = Idle;

    if (new_status == current_status)
        return False;

    switch (new_status)
    {
      case Idle:
        set_busy_cursor(False);
        if (current_status != Aborting)
        {
            uic->unmanageButtonGroup("abrtload_btn");
            uic->manageButtonGroup("load_btn");
            show_tester_status_area();
        }
        break;
      case Requested:
        set_busy_cursor(True);
        show_progress_bar("Load %d%% complete");
        break;
      case InProgress:
        uic->unmanageButtonGroup("load_btn");
		  uic->manageButtonGroup("abrtload_btn");

        if (current_status != Requested)
        {
            set_busy_cursor(True);
            show_progress_bar("Load %d%% complete");
        }
        break;
      case Aborting:
        uic->unmanageButtonGroup("abrtload_btn");
        if (!kill_no_ask) // MEM 03/12/2015 153152
        {
              uic->manageButtonGroup("load_btn");
        }
	show_tester_status_area();
        break;
    }
    current_status = new_status;

    turn_off_non_session_tools(); // internally checks if this is unison mode and turns envision only tools off

    return True;
}

Boolean set_program_save_status(ProgressStatus new_status)
{
    static ProgressStatus current_status = Idle;

    if (new_status == current_status)
        return False;

    switch (new_status)
    {
      case Idle:
        set_busy_cursor(False);
        if (current_status != Aborting)
        {
            uic->unmanageButtonGroup("abrtsave_btn");
            uic->manageButtonGroup("save_btn");
            uic->setSensitivity("notsaving", True);
            show_tester_status_area();
        }
        break;
      case Requested:
        set_busy_cursor(True);
        uic->unmanageButtonGroup("save_btn");
        uic->manageButtonGroup("abrtsave_btn");
        uic->setSensitivity("notsaving", False);
        show_progress_bar("Save %d%% complete");
        break;
      case InProgress:
        if (current_status != Requested)
        {
            set_busy_cursor(True);
            uic->unmanageButtonGroup("save_btn");
            uic->manageButtonGroup("abrtsave_btn");
            uic->setSensitivity("notsaving", False);
            show_progress_bar("Save %d%% complete");
        }
        break;
      case Aborting:
        uic->unmanageButtonGroup("abrtsave_btn");
        uic->manageButtonGroup("save_btn");
        uic->setSensitivity("notsaving", True);
        show_tester_status_area();
        break;
    }

    turn_off_non_session_tools();// internally checks if the state is unison or legacy

    current_status = new_status;
    return True;
}


void show_normal_load_program_box()
{
    char file[MAXPATHLEN];
    char tmpfile[MAXPATHLEN];
    Boolean browse = True;
    Boolean leaf = False;

    // restore the operator tp info
    tkn_set_line(operatorTpArgv);

    COUNT tkn_typ = tkn_get();
    if (tkn_typ == TKN_EOL)
    {
        load_test_program_browse();
        return;
    }

    strcpy(file, tkn_cur_tok.str);
   
    tkn_typ = tkn_get();
    while (tkn_typ != TKN_EOL)
    {
        if (strcmp(tkn_cur_tok.str, "-nobrowse") == 0)
            browse = False;
        else if (strcmp(tkn_cur_tok.str, "-leaf") == 0)
            leaf = True;
        tkn_typ = tkn_get();
    }
    if (access(file, R_OK))
    {
        strcpy (tmpfile, file);
        mtp_find_file (file, tmpfile, getenv("OPERATOR_TP_PATH"));
        if (strlen(file) == 0)
        {
            load_test_program_browse();
            return;
        }
    }
    load_test_program_multi_level(file, browse, leaf);
}

void loop_message(const char* msg)
{
  if(msg)
    XmTextFieldSetString(loop_msg_box, const_cast<char*>(msg));
  else
    XmTextFieldSetString(loop_msg_box, const_cast<char*>("Loop Control Ready"));
}

void show_load_test_program_box()
{
    COUNT tkn_typ = tkn_get();
    if (tkn_typ == TKN_EOL)
    {
        load_test_program_browse();
        return;
    }

    // If gem is given in the arg list (always the first arg), get it
    if (strcmp(tkn_cur_tok.str, "gem") == 0)
    {
        // First store the operator_tp related arguments
        strcpy(operatorTpArgv, tkn_rest_line()); 
        tkn_set_line("");
        show_normal_load_program_box();
    }
    else  // no gem arg specified
    {
	tkn_back();  // restore the first argument
	strcpy(operatorTpArgv, tkn_rest_line());
	show_normal_load_program_box();
    }
}


void show_loop_control_box()
{
    if (!loop_control)
    {
        loop_control = loop_control_make();
        set_stop_on_first_fail(False);
    }
    else if (raise_if_managed(loop_control))
        return;
    
    XtManageChild(loop_control);
}


void show_overlay_file_box()
{
    static Widget overlay_file = NULL;
    static Widget overlay_options = NULL;

    if (protectedProgram)
    {
        std::string overlayError = "Cannot overlay file in a protected program";
        info_message(overlayError.c_str());
        return;
    }

    if (!overlay_file)
    {
        overlay_file = CreateFileSelectionDialog(uic_widget,
                                                 "OverlayFile",
                                                 (XtCallbackProc)overlay_file_callback,
                                                 0);
        set_pattern(overlay_file, 1);
        overlay_options = XtVaCreateManagedWidget( "OptionTitle",
                                                    xmRowColumnWidgetClass,
                                                    overlay_file, XmNorientation,
                                                    XmVERTICAL, XmNmarginHeight,
                                                    0, NULL );

        display_compile_method( overlay_options );

        // 134290
        display_autobin_radiobox( overlay_options, !program->isSessionTypeUnison() );
	display_extref_radiobox( overlay_options );
    }
    else
    {
        set_pattern(overlay_file, 1);
         // 134290 - the autobin will have already been created but needs to be updated for sensitivity
        display_autobin_radiobox( overlay_options, !program->isSessionTypeUnison() );
       if (raise_if_managed(overlay_file))
            return;
    }

    setFileSelectOkSensitive(overlay_file);
    set_dir_mask(overlay_file);
    XtManageChild(overlay_file);
}

//-h- void show_progress_info_message(char *msg)
//
// Reformat and display progress msg in the optool info text area.
void show_progress_info_message(const char *msg)
{
    char info_msg[256];
    char *msg_ptr;
    int percentage = parse_progress_message(msg, &msg_ptr);

    if (percentage >= 0)
    {
        // Yikes!  Between the sprintf here and the vsprintf in info_message()
        // we end up needing 4 percent signs just to display one!
        sprintf(info_msg, "%s  (%d%%%% complete)", msg_ptr, percentage);
    }
    else
    {
        if (msg_ptr)
            strcpy(info_msg, msg_ptr);
        else
            strcpy(info_msg, "");
    }
    info_message(info_msg);
}

void show_rename_prog_box()
{
    if (rename_box == NULL)
    {
        const char* prog = program->getExpression("TestProgData.ObjName",
                                                  EVX_SHOW_VALUE);
        rename_box = new SimpleInput(uic_widget,
                                    "RenameProgram",
                                    "Program Name:",
                                     new_program_name,
                                     NULL,
                                     (char *)prog,
                                     (XtCallbackProc)program_name_verify,
                                     (uic_callback_struct) ?
                                     uic_callback_struct->event : NULL,
                                     False);
        rename_box->validateProc(program_name_validate);
    }

    rename_box->display();
}

void show_dataviewer_fail_limit_box()
{
    if (fail_limit_box == NULL)
    {
        fail_limit_box = new SimpleInput(uic_widget,
                                 "FailLimit",
                                 "FailLimit Value: (-1 for no limit)",
                                  new_fail_limit_value,
                                  NULL,
                                  (char *)fail_limit_value,
                                  (XtCallbackProc)isdigit_verify,
                                  (uic_callback_struct) ?
                                  uic_callback_struct->event : NULL,
                                  False);
    }
    fail_limit_box->display();
}

void show_dataviewer_max_line_box()
{
    if (max_line_box == NULL)
    {
        max_line_box = new SimpleInput(uic_widget,
                                 "MaxLine",
                                 "MaxLine Value: (-1 for no limit)",
                                  new_max_line_value,
                                  NULL,
                                  (char *)max_line_value,
                                  (XtCallbackProc)isdigit_verify,
                                  (uic_callback_struct) ?
                                  uic_callback_struct->event : NULL,
                                  False);
    }
    max_line_box->display();
}

void show_save_as_test_program_box()
{
    static Widget save_file;

    if (!save_file)
    {
        save_file = CreateFileSelectionDialog(
            uic_widget,
            "SaveAsTestProgram",
            (XtCallbackProc)save_test_program_callback,
            0);

        XtManageChild(
            XmFileSelectionBoxGetChild(save_file, XmDIALOG_HELP_BUTTON));

        XtAddCallback(save_file,
                      XmNhelpCallback,  (XtCallbackProc) save_as_help_callback,
                      (XtPointer) 0);

        Widget rc = XtVaCreateManagedWidget("SATP_work",
                                            xmRowColumnWidgetClass,
                                            save_file,
                                            NULL);
        SList* tp_extension_list = new SList(rc, "Extension",
                                             tp_extension_selected, 0);
	int num_items = 0;
	const char *first_str = NULL;
 	if ( program->isSessionTypeUnison()  ) 
	{
	  first_str = "una (Unison ASCII)";
	  tp_extension_list->addItem( first_str,  num_items++ ); // 7/10/08 VG
	}
	else
	{
	  first_str = "eva (enVision ASCII)";
	  tp_extension_list->addItem(first_str,  num_items++ );
	  //             "evc (enVision CACHE)",  // LTXun01555 until resolved
	  tp_extension_list->addItem("tp  (cadence ASCII)", num_items++ );
	  tp_extension_list->addItem("mod (cadence ASCII)", num_items++ );  
	  tp_extension_list->addItem("una (Unison ASCII)",  num_items++ ); // 7/10/08 VG
	} 

	tp_extension_list->selectItem ( first_str, True );        

        XtVaSetValues(tp_extension_list->wList,
                      XmNvisibleItemCount, 4,
                      NULL);

#ifdef R10release
        create_vti_toggle = XtVaCreateManagedWidget(
            "CreateVtiToggle",
            xmToggleButtonWidgetClass, rc,
            NULL);
#endif
        set_pattern(save_file);
    }
    else if (raise_if_managed(save_file))
        return;

    setFileSelectOkSensitive(save_file);
    set_dir_mask(save_file);

    XtManageChild(save_file);
}

//-h- static void show_unload_with_save_box()
static void show_unload_with_save_box()
{
    static Widget message_label;
    char progname[MAX_PATH_LEN];

    if (!unload_save_box)
    {
        unload_save_box = CreateDialogShell(toplevel,
                                            NULL,
                                            "Save Program and Unload");

        ButtonBox* b_box = new ButtonBox(unload_save_box);
        b_box->addButton("Yes", NULL, unload_with_save_callback, (XtPointer) 0, true);
        b_box->addButton("No", NULL, unload_with_save_callback, (XtPointer) 1);
        b_box->addButton("Cancel", NULL, unload_with_save_callback,
                         (XtPointer) 2);
        XtVaSetValues(unload_save_box,
                      XmNdefaultButton, b_box->defaultButton,
                      NULL);

        Widget sep
            = XtVaCreateManagedWidget("separator",
                                      xmSeparatorGadgetClass, unload_save_box,
                                      XmNleftAttachment, XmATTACH_FORM,
                                      XmNrightAttachment, XmATTACH_FORM,
                                      XmNbottomAttachment, XmATTACH_WIDGET,
                                      XmNbottomWidget, b_box->wBox,
                                      XmNbottomOffset, 10,
                                      NULL);

        message_label
            = XtVaCreateManagedWidget(
                "message_label",
                xmLabelWidgetClass, unload_save_box,
                XmNtopAttachment, XmATTACH_FORM,
                XmNtopOffset, 10,
                XmNleftAttachment, XmATTACH_FORM,
                XmNleftOffset, 10,
                XmNrightAttachment, XmATTACH_FORM,
                XmNrightOffset, 10,
                XmNbottomAttachment, XmATTACH_WIDGET,
                XmNbottomWidget, sep,
                XmNbottomOffset, 10,
                NULL);
    }

    if (new_program)
        sprintf(progname, "program %s",
                program->getExpression("TestProgData.ObjName",
                                       EVX_SHOW_VALUE));
    else
        strcpy(progname, program->getProgramPath());

    HString message = "Warning: The current program has not been saved.\n\n";
    message += "Save changes to ";
    message += progname;
    message += " before unloading?";
    XmString xmessage = XmStringCreateLocalized((char *) message.data());
    XtVaSetValues(message_label, XmNlabelString, xmessage, NULL);
    XmStringFree(xmessage);

    if (! raise_if_managed(unload_save_box))
        XtManageChild(unload_save_box);
}

void start_program()
{
    program->clearStatus();
    PrintTimeMessage("%s: Requesting program start\n", application_name);
    program->start(EVXA::NO_WAIT);

    //uic->setSensitivity("prog_notrun", False);
    display_program_error_status(tkn_cur_tok.str);
}

static Boolean test_program_status(const char* cmd, const char* info)
{
    if (!display_program_error_status(cmd))
    {
        // LTXun25754, if a program is already loaded, and an overlay may cause error
        // (e.g., non-existed overlayed file), but the related buttons should not be greyed out
        if(load_status != Loaded)
        {
            uic->setSensitivity("prog_loaded", False);
            uic->setSensitivity("no_prog", True);
            //clear the Pathname
            uic->setStatusArea("Pathname", NULL);
            if(current_panel_mode == ProductionPanelMode)
                uic->setSensitivity("prod_prg_loaded", False);

            turn_off_non_session_tools(); // internally checks for unison mode
        }
        return False;
    }
    else
        display_program_state(info);

    return True;
}

static void tp_extension_selected(char *selection, void*)
{
    tp_extension = selection;
}

void trace_option()
{
  filter_option(&ProgramControl::setTrace);
}

//-h- static void unload_with_unload_callback(Widget, XtPointer data, XtPointer)
static void unload_with_save_callback(Widget, XtPointer data, XtPointer)
{
    intptr_t button = reinterpret_cast<intptr_t>(data); // 32_to_64_porting
    switch (button)
    {
      case 0:  // "Yes" Button - save and unload...
        XtUnmanageChild(unload_save_box);
        unload_pending = True;
        save_test_program();
        break;
      case 1:  // "No" Button - Don't save, just unload.
        XtUnmanageChild(unload_save_box);
        internal_unload_test_program();
        break;
      case 2:  // "Cancel" Button
        XtUnmanageChild(unload_save_box);
        break;
    }
}

void unload_test_program()
{
   Boolean show_save_box = False;

   //    if(cadence_summary_box && XtIsManaged ((Widget) cadence_summary_box))
   //XtUnmanageChild((Widget) cadence_summary_box);
   if (!exit_phase)
   {
       if (program && program->isProgramLoaded()
           && strcmp(username, lot_user) ==  0)
       {
           const char* path = program->getProgramPath();
             
           if ((new_program
               || ((is_program_modified() && access(path, W_OK) == 0)))
               && (selected_user_mode != ProductionUserMode))
           {
               show_unload_with_save_box();
               show_save_box = True;
           }
       }
   }

   if (!show_save_box)
   {
       internal_unload_test_program();
   }
}

void remove_eng_mode_tools()
{
  if(ProgChekStatus)
    program->RemoveEngrTools();

}

//now this function is changed, it will call the functions to update the front
//panel everytime a run done or other event happens; instead, the front panel
//is updated only if necessary(either first time, or the flag
//need_to_update_front_panel is true - Yufeng Xiong(11/07/00)
//We'll find a better solution to clean up the mess in optool
//That doesnt help our customers any... 3/16/05 VG
static void update_program_data()
{
    static Boolean first_time = True;
    //for each loaded program, assume no name change, this should be done only
    //once
    if (first_time || need_to_update_front_panel)
    {
        if (first_time)
            first_time = False;
        if (need_to_update_front_panel)
            need_to_update_front_panel = False;

        //it seems these two pieces of information will be updated upon state
        //notification

        update_object_status();
        //update the lower panel, and prog name/path (six fields)
        update_front_panel_lot_info();
    }
    else
      update_front_panel_quick(); // 98131 front panel & lot updates.

    update_opvar_spreadsheet(); // LTXun04535 Opvars not being evaluated or updated.
    // so that we get the latest settings... read them now
    read_summary_status();
    update_summary_status();
}

void update_front_panel_lot_info()
{
    //update the lower panel, and prog name/path (six fields)
    update_other_program_data(EVX_ENVISION_DLOG_CHANGE);
    update_other_program_data(EVX_PROGRAM_OVERRIDE_CHANGE);
    update_other_program_data(EVX_PROGRAM_BREAK_CHANGE);
    update_other_program_data(EVX_PROGRAM_TRACE_CHANGE);
    update_other_program_data(EVX_PROGRAM_NAME_CHANGED);
    update_other_program_data(EVX_PROGRAM_PATHNAME_CHANGED);
	// Device, lot, sublot
    update_front_panel_quick();
}

// we HAVE to update at least the 3 values (lotid,sublotid and
// device after each test execution. 98131 front panel & lot updates.
void update_front_panel_quick()
{
    using namespace cached_state;
    const char *value = NULL;
    cached_state_info cache;

    cached_state_data::pstr s = cache.data().getDevice();
    if (s.valid) { value = s; }
    else
    {   value = program->getLotInformation(EVX_LotDevice);
        if (program->getStatus() != EVXA::OK)
        {    program->clearStatus();
             return;
        }
    }
    // update_lot_info_status(EVX_LotDevice, value);
    uic->setStatusArea("DeviceNumber", value);
}


//this function is signled out to accomplish the update of:
// program name, path, envision dlog, envision break, trace and override, it
// takes one argument of state, which determines which one to update
// exactly. Before this change, any single change will trigger an update of all
// six pieces of information, which is very bad. - Yufeng Xiong 11/15/00
void update_other_program_data(const EVX_PROGRAM_STATE state)
{
    //assume in production mode that the user will not change these fields
    if (load_status == Loaded && !program_running)
    {
        EVX_Filter filter;
        EVX_FlowPolicy policy;
        const char *prog = NULL, *path = NULL;

        switch (state)
        {
          case EVX_PROGRAM_NAME_CHANGED:
            prog = program->getExpression("TestProgData.ObjName", EVX_SHOW_VALUE);
            if (program->getStatus() == EVXA::OK)
                uic->setStatusArea("Program", prog);
            else
                program->clearStatus();
            break;
          case EVX_PROGRAM_PATHNAME_CHANGED:
            path = program->getProgramPath();
            if (program->getStatus() == EVXA::OK)
                uic->setStatusArea("Pathname", path);
            else
                program->clearStatus();
            break;
          case EVX_PROGRAM_BREAK_CHANGE:
            filter = program->getBreak();
            if (program->getStatus() == EVXA::OK)
                uic->setOptionHistory("Break", filter_text(filter));
            else
                program->clearStatus();
	     update_break_field(); // 130727
            break;
          case EVX_PROGRAM_TRACE_CHANGE:
            filter = program->getTrace();
            if (program->getStatus() == EVXA::OK)
                uic->setOptionHistory("Trace", filter_text(filter));
            else
                program->clearStatus();
            break;
          case EVX_PROGRAM_OVERRIDE_CHANGE:
            policy = program->getFlowPolicy();
            if (program->getStatus() == EVXA::OK)
            {
                switch (policy)
                {
                  case EVX_FlowPolicyFastBin :
                    uic->setOptionHistory("Flow_Policy", "fast_binning");
                    break;
                  case EVX_FlowPolicyRunToEnd :
                    uic->setOptionHistory("Flow_Policy", "run_to_end");
                    break;
                  case EVX_FlowPolicyOverrideFails :
                    uic->setOptionHistory("Flow_Policy", "override_fails");
                    break;
                  case EVX_FlowPolicyOverrideTrigger :
                    uic->setOptionHistory("Flow_Policy", "override_trigger");
                    break;
                }
            }
            else
                program->clearStatus();
            break;
          case EVX_ENVISION_DLOG_CHANGE:
            update_datalog_state();
            break;
        default:
            break;
        } //end switch
    }
    else if (load_status != Loaded)
    {
        uic->setStatusArea("Program", "");
        uic->setStatusArea("Pathname", "");
        uic->setStatusArea("Datalog_Status", "");
    }
    else
    {
      // The states have been changed during a run (and couldn't be processed
      // immediately by optool). Queue optool's front panel update for the 
      // next update_program_data() call.
      need_to_update_front_panel = TRUE;
    }
}

// -h- void update_progress_bar(const char *format, const char *text)
// parse contents of text string (received with state notification in format
// "<pct>; <message>") and update progress bar widget and info area accordingly.
//
void update_progress_bar(const char *format, const char *text)
{
    char *msg;
    int pct;
    char bartext[256];

    pct = parse_progress_message(text, &msg);

    if (pct >= 0)
    {
        show_progress_bar(format);  // Switch to the progress bar mode
        set_progress_value(pct); // Update the process bar with pct message
    }

    if(msg)
        info_message(msg);
}
void update_datalog_state()
{
  EVX_Filter filter;

  filter = program->getDatalog();
  if (program->getStatus() == EVXA::OK)
    {
      if ( strcmp(filter_text(filter),"off") == 0)
        {
          uic->setStatusArea("Datalog_Status", "Off");
          //info_message("New Datalog State...Off");
        }
      else if ( strcmp(filter_text(filter),"fail") == 0)
        {
          uic->setStatusArea("Datalog_Status", "Fails Only");
          //info_message("New Datalog State...Fails");
        }
      else
        {
          uic->setStatusArea("Datalog_Status", "On");
          //info_message("New Datalog State...On");
        }
    }
  else
    {
      //fprintf(stderr, "ERROR: Couldn't set new datalog filter state. (ltx/optool)\n");
      program->clearStatus();
    }
}

static void set_datalog_filter(const char *fname)
{
  EVX_Filter filter;
  EVXAStatus status;

    if (filter_code(fname, &filter))
    {
       program->clearStatus();
       status =  program->setDatalog(filter);
       if (status != EVXA::OK)
          display_program_error_status(program->getStatusBuffer());
    }
    else
       errMgr->issue(ERR_ERROR," Could not set datalog filter ");
}

void setDatalogFail()
{
    set_datalog_filter("fail");
}

void setDatalogOn()
{
    set_datalog_filter("on");
}

void setDatalogOff()
{
    set_datalog_filter("off");
}

void updateLotUserItems(Boolean new_val)
{
    if (strcmp(username, lot_user) == 0)
    {
        uic->setSensitivity("lot_user", new_val);
    }
    else
        uic->setSensitivity("lot_user", False); // non lot owner does not have access

    turn_off_non_session_tools(); // internally checks unison mode
}

// 136707 2011-08-02 this is an extremely limited function to fix the Trigger/Clear function
// cached in the corresponding OPTION_BUTTON.
void update_break_menu(const char *omb,const char *val, const char* whole_function )
{
  Widget somb = uic->getOptionId(omb ); // get the option menu
  if(somb && XmIsRowColumn(somb))
  {
    unsigned char sombt = XmWORK_AREA;
    XtVaGetValues(somb, XmNrowColumnType, &sombt, NULL);
    if(sombt == XmMENU_OPTION) // check widget type == XmMENU_OPTION.
    {
      XmString mystr = NULL;
      Widget submenu = NULL;  // widget for popup menu
      XtVaGetValues( somb, XmNsubMenuId, &submenu, NULL ); // get popup menu from optionmenu
      if(submenu)
      {
        int numc = 0;  // number of children in the popup menu
        Widget *children = NULL;  // widgets in the popup menu
        XtVaGetValues ( submenu, XmNchildren, &children, XmNnumChildren, &numc, NULL );
        if( children && numc >= 3 )   // check to make sure
        {
          //136707 2011-08-05 MEM go fix the 4th menu 
          uic->updateOptionFunction((TEXT*)omb, children[3], (TEXT*)val, (TEXT*)whole_function );
        }
      }
    }
  }
}

// 125788 add unison breakpoints to optool
// function to guss up the Break option menu
void change_break_menu ( const char *omb, 
			  const char *entry1,
			  const char *entry2,
			  const char *entry3,
			  const char *entry4 )
{
  Widget somb = uic->getOptionId(omb ); // get the option menu
  if (somb)
    {
      if ( XmIsRowColumn(somb) ) // check widget type == XmRowColumn
	{
	  unsigned char sombt = XmWORK_AREA;
	  XtVaGetValues(somb, XmNrowColumnType, &sombt, NULL);
	  if (sombt == XmMENU_OPTION) // check widget type == XmMENU_OPTION.
	    {
	      XmString mystr = NULL;
	      Widget submenu = NULL;  // widget for popup menu
	      XtVaGetValues( somb, XmNsubMenuId, &submenu, NULL ); // get popup menu from optionmenu
	      if (submenu)
		{
		  int nn, numc = 0;  // number of children in the popup menu
		  Widget *children = NULL;  // widgets in the popup menu
		  XtVaGetValues ( submenu, XmNchildren, &children, XmNnumChildren, &numc, NULL );
		  if ( children && numc > 0 )   // check to make sure
		    {
		      for (nn=0; nn<numc; nn++)
			{
			  if ( nn==0 && entry1 != NULL ) // change entry1 label
			    {
			      mystr = XmStringCreateSimple((char *)entry1 ); // create the new label
			      XtVaSetValues( children[nn], XmNlabelString, mystr, NULL); // and set it
			      XmStringFree(mystr);
			    }
			  else if ( nn==1 && entry2 != NULL ) 
			    {
			      mystr = XmStringCreateSimple((char *)entry2 ); // create the new label
			      XtVaSetValues( children[nn], XmNlabelString, mystr, NULL); // and set it
			      XmStringFree(mystr);
			    }
			  else if ( nn==2 && entry3 != NULL ) 
			    {
			      mystr = XmStringCreateSimple((char *)entry3 ); // create the new label
			      XtVaSetValues( children[nn], XmNlabelString, mystr, NULL); // and set it
			      XmStringFree(mystr);
			    }
			  else if ( nn==3 && entry4 != NULL )  
			    {
			      mystr = XmStringCreateSimple((char *)entry4 ); // create the new label
			      XtVaSetValues( children[nn], XmNlabelString, mystr, NULL); // and set it
			      XmStringFree(mystr);
        }
			  else
			    XtUnmanageChild (children[nn]); // hide this entry
			}
		    }
		}
	    }
	}
    }
}

// breakpoint dialog box OK callback  125788
void brkfinder_ok_callback(Widget widget, XtPointer, XtPointer call )  
{
  XmSelectionBoxCallbackStruct *acs = (XmSelectionBoxCallbackStruct*)call;
  char *text = NULL;
  int nn = 0, cc = 0; 
  XmStringTable allitems = NULL, selected_items; // Note : do NOT free. This means you.
  int selected_item_count = 0, allcount = 0 ;
  int *selected_item_positions = NULL;
  BOOL selectx = false;
  Widget xlist = XmSelectionBoxGetChild ( widget, XmDIALOG_LIST );
  char *new_bname = NULL;
 
  // note to maintainers : since this selection dialog box has had is
  // XmNselectionPolicy changed to XmMULTIPLE_SELECT, some things dont work
  // exactly right for this mode. if you double click selections, it builds
  // a string and jams it into the text field (bad). we only want text that 
  // the user enters, and we can find this out by looking at the event->type,
  // for text entry it will be KeyPress(2) for all other actions it will be
  // ButtonRelease(5), and we will ignore this text. you dont wanna know how
  // I found this out...

  switch ( acs->reason )
    {
    case XmCR_OK:
    case XmCR_APPLY:
      {

	// this section of code handles typed in text strings in the selection dialog
	if (XmStringGetLtoR( acs->value, XmSTRING_DEFAULT_CHARSET, &new_bname ))
	  {
	    if (new_bname  // if the name has contents, send it upstream
		&& strlen(new_bname) > 0 ) 
	      {
		EVXAStatus didit = program->setBreakpointStatus( (const char*)new_bname, TRUE );
		PrintTimeMessage( "brkfinder_ok_callback() ADD setBreakpointStatus(%s,TRUE) = %s\n",
				  (const char*)new_bname, EVXA::codeString(didit));
		free ( new_bname ); // and clean up
	      }
	  }

	// this section processes changes in the list selection
	if (xlist && XmIsList(xlist))
	  {
	    XtVaGetValues( xlist, XmNitems, &allitems, 
			   XmNitemCount, &allcount,
			   XmNselectedItems, &selected_items,
			   XmNselectedItemCount, &selected_item_count, NULL );
	    
	    for ( nn=0; nn<allcount; nn++ )
	      {
		selectx = false;
		if ( XmStringGetLtoR ( allitems[nn], XmSTRING_DEFAULT_CHARSET, &text ) ) 
		  {
		    for ( cc=0; cc<selected_item_count; cc++ )
		      if ( XmStringCompare ( allitems[nn], selected_items[cc]) ) selectx = true;
		    
		    PrintTimeMessage( "brkfinder_ok_callback() allitems[%d] = [%d]`%s` = %s\n",
				      nn,
				      nn+1,
				      text?text:"NULL", 
				      selectx ?"Selected":"Unselected" );
		    
		    EVXAStatus what = program->setBreakpointStatus( (const char*)text, selectx );
		    
		    PrintTimeMessage( "brkfinder_ok_callback() setBreakpointStatus(%s,%s) = %s\n",
				      (const char*)text, 
				      selectx ? "True" : "False", 
				      EVXA::codeString(what));
		  }
	      }
	  }
      }
    case XmCR_CANCEL:
    default:
      break;
    }
  // and update the break text since it doesnt have an event to do this
   if (brkField)
     XmTextFieldSetString(brkField, (char*)program->getBreakpointState().c_str() ); //125788 need api here

}

// fill the breakpoint dialog box 125788  
void brkfinder_map_callback(Widget widget, XtPointer data, XtPointer call ) 
{
  Widget xlist = XmSelectionBoxGetChild ( widget, XmDIALOG_LIST );
  if (xlist && XmIsList(xlist))
    {
      XmListDeleteAllItems(xlist); // clear list
      XmString xmstr = NULL;

      EVX_BREAKPOINT_LIST foo = program->getBreakpointList();

      // do a 2 pass loop of items, 1st pass add names to the list

      for(std::list<EVX_BREAKPOINT>::iterator list_names = foo.begin();
	  list_names != foo.end();
	  list_names++)
	{
	  xmstr = XmStringCreateSimple( (char*)list_names->name.c_str() );
	  XmListAddItem (xlist, xmstr, 0 );
	  XmStringFree((XmString)xmstr );
	}
      
      // 2nd pass, select items in the list

      for(std::list<EVX_BREAKPOINT>::iterator list_select = foo.begin();
	  list_select != foo.end();
	  list_select++)
	{
	  if ( list_select->selected  ) // its selected
	    {
	      xmstr = XmStringCreateSimple( (char*)list_select->name.c_str() );
	      XmListSelectItem (xlist, xmstr, False );
	      XmStringFree((XmString)xmstr );
	    }
	}
    }
  // because we turned on multiple select in the list, the native behavior
  // for a selectiondialog is to put a selection string in the text, in our
  // case thats bad, clear it.
  Widget xtext = XmSelectionBoxGetChild ( widget, XmDIALOG_TEXT );
  if (xtext)
    XmTextSetString(xtext, NULL);
}

// spawn the breakpoint finder dialog box 125788
void spawn_brkfinder(Widget widget, XtPointer data, XtPointer call ) // 122132
{
  // note uic_panel is a global variable for a top level widget of optool
  if ( brkFinder == NULL && uic_panel ) 
    {
      brkFinder = XmCreateSelectionDialog( uic_panel, (String)"brkFinder", NULL, 0 );
      XtAddCallback ( brkFinder, XmNokCallback, (XtCallbackProc)brkfinder_ok_callback, NULL );
      XtAddCallback ( brkFinder, XmNmapCallback, (XtCallbackProc)brkfinder_map_callback, NULL );
      XtUnmanageChild ( XmSelectionBoxGetChild ( brkFinder, XmDIALOG_HELP_BUTTON ));
      XtUnmanageChild ( XmSelectionBoxGetChild ( brkFinder, XmDIALOG_APPLY_BUTTON ));
      Widget xlist = XmSelectionBoxGetChild ( brkFinder, XmDIALOG_LIST );
      XtVaSetValues( xlist, XmNselectionPolicy, XmMULTIPLE_SELECT, NULL );  // fix0R the list...

      XtRemoveAllCallbacks(xlist, XmNdefaultActionCallback); // hnalband: SPR153951 - disabled double-click behavior.

      XmString title = XmStringCreateSimple((char*)"Breakpoint Finder");
      XmString message = XmStringCreateSimple((char*)"Enter new Breakpoint name");
      XtVaSetValues(brkFinder, XmNdialogTitle, title, XmNselectionLabelString, message, NULL );
      XmStringFree(title);
      XmStringFree(message);
      // get auto mode graying
      uic->addButtonToGroup ( "prog_loaded", brkFinder, BG_OFF );
      uic->addButtonToGroup ( "prog_notrun", brkFinder, BG_OFF );
      uic->addButtonToGroup ( "cad_bkpt", brkFinder, BG_OFF );
    }

  if (brkFinder)
    {
      if (!XtIsManaged(brkFinder)) // if it is not displayed
	XtManageChild (brkFinder); // bring it up
      else 
	XtCallCallbacks ( brkFinder, XmNmapCallback, NULL ); // else manually call map callback    
    }

  // and update the break text since it doesnt have an event to do this
   if (brkField)
     XmTextFieldSetString(brkField, (char*)program->getBreakpointState().c_str() ); //125788 need api here
}

 
// creates the unison breakpoint assembly 125788
void create_unision_breaker()  
{
  if ( brkForm != NULL ) return; // weve SO done this.

  Arg args[20];
  int ac = 0; 
  Widget parentw = NULL;  // setupTraceRowColumn
  unsigned char lat=0, rat=0, bat=0, tat=0; // attachments 
  int lo = 0, ro=0, to=0, bo=0; // offsets
  int lp = 0, rp=0, tp=0, bp=0; // positions
  Pixel bg = 0, fg = 1;
  int planes = 0;

  Widget traceomb = uic->getOptionId("Trace" ); // get the option menu
  if (traceomb)
    {
      parentw = XtParent(traceomb);
      // PrintTimeMessage("create_unision_breaker() parentw=%s\n",
      //   XtName (parentw)? XtName (parentw): "NULL" );   
      XtVaGetValues(traceomb,
		    XmNleftAttachment, &lat, 	    
		    XmNtopAttachment, &tat,
		    XmNrightAttachment, &rat, 	    
		    XmNbottomAttachment, &bat,
		    XmNleftOffset, &lo, 	    
		    XmNtopOffset, &to,
		    XmNrightOffset, &ro, 	    
		    XmNbottomOffset, &bo,
		    XmNleftPosition, &lp, 	    
		    XmNtopPosition, &tp,
		    XmNrightPosition, &rp, 	    
		    XmNbottomPosition, &bp,
		    XmNbackground, &bg, // for pixmap creation
		    XmNforeground, &fg, // for pixmap creation
		    NULL);
      planes = XDisplayPlanes( XtDisplay(traceomb), DefaultScreen(XtDisplay(traceomb)) ); // for pixmap creation
    }

  // make form 1st
  XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_NONE); ac++;  // XmRESIZE_GROW ); ac++;   
  XtSetArg(args[ac], XmNresizable, False );  ac++;           // dont resize children
  XtSetArg(args[ac], XmNleftAttachment, lat ); ac++;
  XtSetArg(args[ac], XmNtopAttachment, tat ); ac++;
  XtSetArg(args[ac], XmNrightAttachment, rat ); ac++;
  XtSetArg(args[ac], XmNbottomAttachment, bat ); ac++;
  XtSetArg(args[ac], XmNleftOffset, lo ); ac++;
  XtSetArg(args[ac], XmNrightOffset, ro ); ac++;
  XtSetArg(args[ac], XmNtopOffset, to ); ac++;
  XtSetArg(args[ac], XmNbottomOffset, bo ); ac++; 
  XtSetArg(args[ac], XmNleftPosition, lp ); ac++;
  XtSetArg(args[ac], XmNrightPosition, rp ); ac++;	
  XtSetArg(args[ac], XmNtopPosition, tp ); ac++;
  XtSetArg(args[ac], XmNbottomPosition, bp ); ac++;
  brkForm = XmCreateForm( parentw, (String) "breakpointForm", args, ac);  // create form

  // embed icon for button...
  brk_pixmap = XCreatePixmapFromBitmapData( XtDisplay(traceomb), 
					    XtWindow(traceomb),
					    (char*)opbreakpoint_bits, 
					    opbreakpoint_width, 
					    opbreakpoint_height,
					    fg, bg, planes );
  
  ac = 0;
  XtSetArg(args[ac], XmNlabelType, XmPIXMAP); ac++;
  XtSetArg(args[ac], XmNlabelPixmap, brk_pixmap ); ac++;
  XtSetArg(args[ac], XmNleftAttachment, XmATTACH_FORM ); ac++; 
  XtSetArg(args[ac], XmNrightAttachment, XmATTACH_NONE ); ac++; 
  XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM ); ac++; 
  XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM ); ac++; 
  XtSetArg(args[ac], XmNtopOffset, 3 ); ac++;	  // to make it match the existing controls
  XtSetArg(args[ac], XmNbottomOffset, 3 ); ac++;	
  XtSetArg(args[ac], XmNwidth, WIDGET_HEIGHT ); ac++;
  brkButton = XmCreatePushButton( brkForm, (String) "brkButton", args, ac);
  XtManageChild(brkButton);

  ac = 0;
  XtSetArg(args[ac], XmNleftAttachment, XmATTACH_WIDGET ); ac++; 
  XtSetArg(args[ac], XmNleftWidget, brkButton ); ac++; 
  XtSetArg(args[ac], XmNrightAttachment, XmATTACH_FORM ); ac++; 
  XtSetArg(args[ac], XmNrightOffset, 40 ); ac++; // to make it match the existing controls	
  XtSetArg(args[ac], XmNtopOffset, 2 ); ac++;	
  XtSetArg(args[ac], XmNbottomOffset, 2 ); ac++;	
  XtSetArg(args[ac], XmNtopAttachment, XmATTACH_FORM ); ac++; 
  XtSetArg(args[ac], XmNbottomAttachment, XmATTACH_FORM ); ac++; 
  XtSetArg(args[ac], XmNeditable, False ); ac++;
  XtSetArg(args[ac], XmNcursorPositionVisible, False ); ac++;
  brkField = XmCreateTextField( brkForm, (String) "brkField", args, ac);
  XtManageChild(brkField);
  XtManageChild(brkForm);
  
  XtAddCallback( brkButton, XmNactivateCallback,
  		 (XtCallbackProc)spawn_brkfinder, (XtPointer)0);

  // How to grey ubreak assembly like the break, flowpolicy OMBs that are in there.
  uic->addButtonToGroup ( "prog_loaded", brkButton, BG_OFF );
  uic->addButtonToGroup ( "prog_notrun", brkButton, BG_OFF );
  uic->addButtonToGroup ( "cad_bkpt", brkButton, BG_OFF );
  uic->addButtonToGroup ( "prog_loaded", brkField, BG_OFF );
  uic->addButtonToGroup ( "prog_notrun", brkField, BG_OFF );
  uic->addButtonToGroup ( "cad_bkpt", brkField, BG_OFF );

}


// 125788 add unison breakpoints to optool
// this function is called when the session state
// changes and gui elements must change. 
void update_session_state( EVX_SESSION_TYPE sessiontype )
{
  if (sessiontype==EVX_NO_SESSION_TYPE)
    PrintTimeMessage( "update_session_state(EVX_NO_SESSION_TYPE)\n" );
#ifdef UNUSED_CADENCE
  else if (sessiontype==EVX_CADENCE_SESSION_TYPE )
    PrintTimeMessage( "update_session_state(EVX_CADENCE_SESSION_TYPE)\n" );
#endif // UNUSED_CADENCE
  else if (sessiontype==EVX_UNISON_SESSION_TYPE )
    PrintTimeMessage( "update_session_state(EVX_UNISON_SESSION_TYPE)\n" );
#ifdef UNUSED_CADENCE
  else if (sessiontype==EVX_BOTH_SESSION_TYPES )
    PrintTimeMessage( "update_session_state(EVX_BOTH_SESSION_TYPES)\n" );
#endif // UNUSED_CADENCE

  g_session_type = sessiontype; // I need to store this becuase the button updating is much
                                // more fluid than the breakpoint stuff. I'll have to check alot
  switch ( sessiontype )
    {
#ifdef UNUSED_CADENCE
    case EVX_CADENCE_SESSION_TYPE : // switch to legacy mode
      {
        SessionBrkMsg = CadenceBrkMsg; //126655 message to users

	// switch in the legacy Break menu items
	change_break_menu ( "Break", "Off", "On", "Fail", "Trigger" ); 
  update_break_menu("Break","trigger", "break_option trigger" );

	// switch out unison brkpt assembly
	if (brkForm)
	  if ( XtIsManaged(brkForm) )
	    {
	      XtUnmanageChild ( brkForm );
	      if (brkField) // clear field 125979
		XmTextFieldSetString(brkField, const_cast<char*>("") );  

	    }
	
	// switch in the Trace option menu
	Widget traceomb = uic->getOptionId( "Trace" ); // get the option menu
	if ( traceomb )
	  if ( !XtIsManaged(traceomb) )
	    XtManageChild ( traceomb );
	
	// and freshen the trace current value
	EVX_Filter tfilter = program->getTrace();
	if (program->getStatus() == EVXA::OK)
	  uic->setOptionHistory("Trace", filter_text(tfilter));

	// and fix everything...
	XtManageChild ( XtParent(traceomb) );  
      }
      break;
#endif // UNUSED_CADENCE
    // 133524 07-15-2011 MEM assume this will set the tool back to the default settings = Unison right now.
    case EVX_NO_SESSION_TYPE: 
    // 133524 07-15-2011 MEM It means that we show it as Unison since Unison is our future
#ifdef UNUSED_CADENCE
    case EVX_BOTH_SESSION_TYPES: 
#endif // UNUSED_CADENCE
    case EVX_UNISON_SESSION_TYPE : // switch to unison mode  
      {
        SessionBrkMsg = UnisonBrkMsg; //126655 message to users

	// switch in the unison Break menu items
 	change_break_menu ( "Break", "Off", "On", "Fail", "Clear" ); 
  update_break_menu("Break","clear", "break_option clear" );
	
	// switch out legacy trace menu
	Widget traceomb = uic->getOptionId( "Trace" ); // get the option menu
	if ( traceomb )
	  if ( XtIsManaged(traceomb) )
	    XtUnmanageChild (traceomb );
	
	// switch in breakpoint button/text assembly
	create_unision_breaker();  // create once
	
	if (brkForm)
	  if ( !XtIsManaged(brkForm) )
	    {
	      XtManageChild ( brkForm );
	      if (brkField) // initial conditions 125979
		XmTextFieldSetString(brkField, const_cast<char*>(program->getBreakpointState().c_str()) );  
	    }

	// fix everything...
	XtManageChild ( XtParent(traceomb) ); 
      }
      break;
    default :
      break;
    }  

  turn_off_non_session_tools();
}

void update_break_field()
{
  if ( brkField && XtIsManaged(brkField) )
    {
      XmTextFieldSetString(brkField, (char*)program->getBreakpointState().c_str() );  
    }
}

void disableSaveAs()
{
    if (protectedProgram)
        uic->setSensitivity("saveas_btn", false);
}

void disableOverlay()
{
    if (protectedProgram)
        uic->setSensitivity("overlay_btn", false);
}

//
// Local Variables:
// c-file-style: "envision"
// End:
//
