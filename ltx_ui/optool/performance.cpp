#include <Xm/Frame.h>
#include <Xm/Label.h>
#include <Xm/RowColumn.h>
#include <Xm/SeparatoG.h>
#include <Xm/ToggleB.h>
#include <errno.h>
#include <string.h>

#include "classlib/hstring.hxx"
#include "util/ltx_trans_path.h"
#include "xclasslib/radio_box.hxx"
#include "xclasslib/shell.hxx"
#include "xclasslib/textf.hxx"
#include "xclasslib/file_select.hxx"
#include <Xm/SelectioB.h>

#include <optool.hxx>
#include <program.hxx>
#include <string>
#include <sstream>

extern void dummy_cb (Widget w, XtPointer client_data, XtPointer call_data);

typedef enum {
    ProfilerOK,
    ProfilerApply,
    ProfilerReset,
    ProfilerStart,
    ProfilerStop,
    ProfilerTransfer,
    ProfilerDismiss
} ProfilerButton;

typedef enum {
    ProfilerModeOff,
    ProfilerModeAuto,
    ProfilerModeManual,
    ProfilerModeTest,
    ProfilerModeProgram
} ProfilerMode;


// makes up for the lack of performance state values
// for the fault_check and background_disable commands
typedef enum {
    PerformanceParameter = EVX_PerformanceParameter,
    PerformanceOverrideConfiguration = EVX_PerformanceOverrideConfiguration,
    PerformanceFlownodeSpecs = EVX_PerformanceFlownodeSpecs,
    PerformanceUseStoredStates = EVX_PerformanceUseStoredStates,
    PerformancePseqCache = EVX_PerformancePseqCache,
    PerformanceTpaLoadFlag = EVX_PerformanceTpaLoadFlag,
    PerformanceFaultCheck,
    PerformanceBackgroundDisable,
    PerformanceAllExecTime, //117417
    PerformanceVoltageEnable, // BSB 150549 11-20-2013 TransientDetect support
    PerformanceCurrentEnable,
    PerformanceUndefined,
} PerformanceToggleId;

class PerformanceToggle {
  public:
    EVX_PERFORMANCE_STATE state;
    PerformanceToggleId toggle_id;
    int state_value;
    const char* label;
    const char* state_cmd;
    Widget widget;

    PerformanceToggle(EVX_PERFORMANCE_STATE s, const char* l, const char* scmd);
    PerformanceToggle(const char* l, const char* scmd);

    void update();
    void setValue();

    virtual ~PerformanceToggle() {}
    virtual void displayValue();
    virtual void initialize(Widget parent);
    virtual const char* stateValueName();
    friend void toggle_callback(Widget, PerformanceToggle* cd,
                                XmToggleButtonCallbackStruct* cbs);
};

void toggle_callback(Widget, PerformanceToggle* cd,
                        XmToggleButtonCallbackStruct* cbs);

class StateRadio : public PerformanceToggle {
  public:
    char* value_label[2];
    RadioBox* radio_box;

    StateRadio(const char* l, const char* scmd, const char* vl1, const char* vl2) :
      PerformanceToggle(EVX_PerformanceTpaLoadFlag, l, scmd)
        {
            value_label[0] = const_cast<char*>(vl1);
            value_label[1] = const_cast<char*>(vl2);
        }

    void displayValue();
    void initialize(Widget parent);
    const char* stateValueName();
    friend void radio_notify(XtPointer cd);
};

void radio_notify(XtPointer cd);

class TransientBox : public PerformanceToggle {
  public:
    PerformanceToggle *toggle[2];

    TransientBox(const char* l, const char* scmd) :
      PerformanceToggle(l, scmd) {}

    void initialize(Widget parent);
};

class PerformanceLabel {
  public:
    EVX_PERFORMANCE_TYPE type;
    const char* label;
    const char* value;
    Widget label_w;
    Widget value_w;

    PerformanceLabel(EVX_PERFORMANCE_TYPE t, const char* l = NULL);

    void update();

    virtual ~PerformanceLabel() {}
    virtual void displayValue();
    virtual void initialize(Widget parent, Widget top_widget); // set top_widget = NULL if there is widget above it.
};

class TypeText : public PerformanceLabel {
  public:
    TypeText(EVX_PERFORMANCE_TYPE t) : PerformanceLabel(t) {}

    void displayValue();
    virtual void initialize(Widget parent, Widget top_widget);
};


PerformanceToggle::PerformanceToggle(EVX_PERFORMANCE_STATE s,
                                   const char* l, const char* scmd)
{
    state = s;
    label = l;
    state_cmd = scmd;
    state_value = 0;
    widget = 0;

    // added so that we can have specialized functions included in the
    // normal performance state handline
    toggle_id = (PerformanceToggleId)s;
}

// Alternate constructor for switches that don't use the ProgramControl class
// get/setPerformance methods
PerformanceToggle::PerformanceToggle(const char* l, const char* scmd)
{
    label = l;
    state_cmd = scmd;
    state_value = 0;
    widget = 0;

    // added so that we can have specialized functions included in the
    // normal performance state handline
    toggle_id = PerformanceUndefined;

    if(scmd && strcmp(scmd, "fault_check") == 0 )
    {
        toggle_id = PerformanceFaultCheck;
    }
    else if(scmd && strcmp(scmd, "background_disable") == 0 )
    {
        toggle_id = PerformanceBackgroundDisable;
    }
    else if(scmd && strcmp(scmd, "all_exec_time") == 0 ) // 117417
    {
        toggle_id = PerformanceAllExecTime;
    }
    // BSB 150549 11-20-2013 TransientDetect support
    else if(scmd && strcmp(scmd, "voltage_enable") == 0 )
    {
        toggle_id = PerformanceVoltageEnable;
    }
    else if(scmd && strcmp(scmd, "current_enable") == 0 )
    {
        toggle_id = PerformanceCurrentEnable;
    }
}
extern int get_engr_mode();

void PerformanceToggle::update()
{
    if(!widget && toggle_id != PerformanceTpaLoadFlag)
      return;
    program->clearStatus();

    // Hack: special handling for Fault Check checkbox and Background Results Enable...
    if(toggle_id == PerformanceFaultCheck)
    {
        state_value = program->getFaultCheck();
    }
    else if(toggle_id == PerformanceBackgroundDisable)
    {
        // this button has to use reverse logic... When the button is
        // set, the feature is disabled so the system will return 0 when
        // the button is set and 1 when the button is cleared
        state_value = program->getMainBackgroundResults() == 0? 1: 0;
        XtSetSensitive(widget, get_engr_mode()); // sensitive if in engr mode
    }
    else if(toggle_id == PerformanceAllExecTime ) // 117417
    {
        state_value = program->getShowAllExecTime(); // get value from ???
    }
    // BSB 150549 11-20-2013 TransientDetect support
    else if(toggle_id == PerformanceVoltageEnable )
    {
        state_value = program->getTransientDetect("VoltageEnable");
    }
    else if(toggle_id == PerformanceCurrentEnable )
    {
        state_value = program->getTransientDetect("CurrentEnable");
    }
    else 
    {
        state_value = program->getPerformanceState(state);
    }

    if (state_value > 1)
        state_value = 1;

    displayValue();
}

// BSB 150549 11-20-2013 TransientDetect support
static void displaySetTransDetectError()
{
    if(errMgr)
    {
        const char* msg = program->getStatusBuffer();
        errMgr->issue(ERR_ERROR,
                      "Voltage and Current flags can be\nenabled one at a time. Both can be disabled.");
    }
}

void PerformanceToggle::setValue()
{
    HString cmd("set_performance ");
    cmd += state_cmd;
    cmd += " ";
    cmd += stateValueName();

    program->clearStatus();

    // Hack: special handling for Fault Check checkbox and Background Results Enable...
    if(toggle_id == PerformanceFaultCheck)
    {
        program->setFaultCheck(state_value);
    }
    else if(toggle_id == PerformanceBackgroundDisable)
    {
        // this button has to use reverse logic... When the button is
        // set, the feature is disabled.
        if (state_value == 0) program->enableMainBackgroundResults();
        else program->disableMainBackgroundResults();
    }
    else if(toggle_id == PerformanceAllExecTime ) // 117417
    {
        program->setShowAllExecTime( state_value );
    }
    // BSB 150549 11-20-2013 TransientDetect support
    else if(toggle_id == PerformanceVoltageEnable )
    {
        if(state_value != 0 && program->getTransientDetect("CurrentEnable"))
        {
            displaySetTransDetectError();
            program->clearStatus();
        }
        else
        {
            program->clearStatus();
            program->setTransientDetect("VoltageEnable", state_value);
        }
    }
    else if(toggle_id == PerformanceCurrentEnable )
    {
        if(state_value != 0 && program->getTransientDetect("VoltageEnable"))
        {
            displaySetTransDetectError();
            program->clearStatus();
        }
        else
        {
            program->clearStatus();
            program->setTransientDetect("CurrentEnable", state_value);
        }
    }
    else 
    {
        program->setPerformanceState(state, state_value);
    }

    display_program_error_status(cmd);

    // I'm doing it this way b/c none of the other toggles get refreshed in case there
    // is an error. Since this wasn't done this way, I'm only doing it for the background
    // flag to minimize risk. If you find you want to update the other toggles, then you
    // should and then test.
    // In addition update() will be called for VoltageEnable and CurrentEnable flags.
    // They can only be enabled one at a time.
    // Both can be disabled. (SPR 150549 TransientDetect support)
    if(toggle_id == PerformanceBackgroundDisable ||
       toggle_id == PerformanceVoltageEnable || toggle_id == PerformanceCurrentEnable)
    {
        update();
    }

}

void PerformanceToggle::displayValue()
{
    if(!widget)
      return;
    XmToggleButtonSetState(widget, (Boolean)state_value, False);
}

void PerformanceToggle::initialize(Widget parent)
{
    widget = XtVaCreateManagedWidget(const_cast<char*>(label),
                                     xmToggleButtonWidgetClass, parent,
                                     XmNnavigationType, XmTAB_GROUP,
                                     NULL);
    XtAddCallback(widget, XmNvalueChangedCallback,
                  (XtCallbackProc)toggle_callback, (XtPointer) this);
}

const char* PerformanceToggle::stateValueName()
{
    return (state_value) ? "on" : "off";
}

void toggle_callback(Widget, PerformanceToggle* cd,
                     XmToggleButtonCallbackStruct* cbs)
{
    if (cbs->set == cd->state_value)
        return;

    cd->state_value = cbs->set;
    cd->setValue();
}

void StateRadio::displayValue()
{
    radio_box->resetToggles(state_value);
}

void StateRadio::initialize(Widget parent)
{
    Widget mgr = XtVaCreateManagedWidget("perf_radio_mgr",
                                         xmRowColumnWidgetClass, parent,
                                         XmNorientation, XmHORIZONTAL,
                                         XmNmarginHeight, 0,
                                         NULL);

    XtVaCreateManagedWidget(const_cast<char*>(label),
                            xmLabelWidgetClass, mgr,
                            NULL);
    radio_box = new RadioBox(mgr, XtNumber(value_label), value_label,
                             &state_value, False);
    radio_box->notifyProc(radio_notify, (XtPointer) this);
    XtVaSetValues(radio_box->wRadio,
                  XmNpacking, XmPACK_TIGHT,
                  XmNmarginHeight, 0,
                  NULL);
}

const char* StateRadio::stateValueName()
{
    return (state_value) ? "onload" : "ondemand";
}

void radio_notify(XtPointer cd)
{
    ((StateRadio*) cd)->setValue();
}

void TransientBox::initialize(Widget parent)
{
    Widget mgr = XtVaCreateManagedWidget("transient_detect_mgr",
                                         xmRowColumnWidgetClass, parent,
                                         XmNorientation, XmHORIZONTAL,
                                         XmNmarginHeight, 0,
                                         NULL);

    XtVaCreateManagedWidget(const_cast<char*>(label),
                            xmLabelWidgetClass, mgr,
                            NULL);
    toggle[0] = new PerformanceToggle( "Voltage", "voltage_enable");
    toggle[1] = new PerformanceToggle( "Current", "current_enable");
    for(int i = 0; i < XtNumber(toggle); ++i)
      toggle[i]->initialize(mgr);
}

PerformanceLabel::PerformanceLabel(EVX_PERFORMANCE_TYPE t, const char* l)
{
    type = t;
    label = l;
}

void PerformanceLabel::update()
{
    program->clearStatus();
    value = program->getPerformanceString(type);

    displayValue();
}

void PerformanceLabel::displayValue()
{
    XmString s = XmStringCreateLocalized(const_cast<char*>(value));
    XtVaSetValues(value_w, XmNlabelString, s, NULL);
    XmStringFree(s);
}

void PerformanceLabel::initialize(Widget parent, Widget top_widget)
{
    
    char name[64];
    sprintf(name, "perf_value_%d", type);
    
    if (!top_widget) // the first label in the form!
    {
        label_w = XtVaCreateManagedWidget(const_cast<char*>(label),
                                          xmLabelWidgetClass, parent,
                                          //XmNtopAttachment, XmATTACH_FORM,
                                          NULL);

        value_w = XtVaCreateManagedWidget(name,
                                          xmLabelWidgetClass, parent,
                                          XmNleftAttachment, XmATTACH_WIDGET,
                                          XmNleftWidget, label_w,
                                          XmNleftOffset, 5,
                                          //XmNtopAttachment, XmATTACH_FORM,
                                          NULL);

    }
    else // additional labels
    {
        label_w = XtVaCreateManagedWidget(const_cast<char*>(label),
                                          xmLabelWidgetClass, parent,
                                          XmNtopAttachment, XmATTACH_WIDGET,
                                          XmNtopWidget, top_widget,
                                          XmNtopOffset, 5,
                                          XmNrightAttachment, XmATTACH_OPPOSITE_WIDGET,
                                          XmNrightWidget, top_widget,
                                          NULL);
        
        value_w = XtVaCreateManagedWidget(name,
                                          xmLabelWidgetClass, parent,
                                          XmNleftAttachment, XmATTACH_WIDGET,
                                          XmNleftWidget, label_w,
                                          XmNleftOffset, 5,
                                          XmNtopAttachment, XmATTACH_WIDGET,
                                          XmNtopWidget, top_widget,
                                          XmNtopOffset, 5,
                                          NULL);
    }
}

void TypeText::displayValue()
{
    XmTextSetString(value_w, const_cast<char*>(value));
}

void TypeText::initialize(Widget parent, Widget /* top_widget */)
{
    Arg arg[1];
    XtSetArg(arg[0], XmNscrollHorizontal, False);
    value_w = XmCreateScrolledText(parent, const_cast<char*>("PerformaceExecutionText"), arg, 1);
    XtVaSetValues(XtParent(value_w),
                  XmNleftAttachment, XmATTACH_FORM,
                  XmNrightAttachment, XmATTACH_FORM,
                  XmNtopAttachment, XmATTACH_FORM,
                  XmNbottomAttachment, XmATTACH_FORM,
                  NULL);
    XtVaSetValues(value_w,
                  XmNeditMode, XmMULTI_LINE_EDIT,
                  XmNrows, 4,
                  XmNcolumns, 60,
                  XmNwordWrap, True,
                  XmNeditable, False,
                  XmNcursorPositionVisible, False,
                  XmNnavigationType, XmNONE,
                  XmNtraversalOn, False,
                  NULL);
    XtManageChild(value_w);
}

static PerformanceToggle* state_table[] = {
    new PerformanceToggle(EVX_PerformanceParameter,
                          "ParameterCheck", "parameter_check"),
    // LTXun25394
    //new PerformanceToggle("FaultCheck", "fault_check"),
    new PerformanceToggle(EVX_PerformanceOverrideConfiguration,
                         "OverrideConfigurationCheck", "override_config"),
    new PerformanceToggle(EVX_PerformanceFlownodeSpecs,
                         "CheckFlowNodeSpecs", "flownode_specs"),

    new PerformanceToggle( "Show All Exec Time", "all_exec_time"), // 117417

    new PerformanceToggle("BackgroundExecution", "background_disable"),

    new PerformanceToggle(EVX_PerformanceUseStoredStates,
                         "CreateandUseStoredStates", "use_stored_states"),
    new PerformanceToggle(EVX_PerformancePseqCache,
                         "UsePatternSequenceCache", "pseq_cache"),
    new StateRadio("TPALoadFlag:", "tpa_load_flag", "OnLoad", "OnDemand"),

    // BSB 150549 11-20-2013 TransientDetect support
    // new PerformanceToggle( "Voltage", "voltage_enable"),
    // new PerformanceToggle( "Current", "current_enable"),
    new TransientBox("Transient Detect:", "transient_detect"),

};
const int num_states = sizeof(state_table) / sizeof(state_table[0]);

static PerformanceLabel* type_table[] = {
    new PerformanceLabel(EVX_PerformanceSMSize, "SharedMemoryAllocated"),
    new PerformanceLabel(EVX_PerformanceVMSize, "VirtualMemorySize"),
    new PerformanceLabel(EVX_PerformanceProgramSize, "ProgramSize"),
    new PerformanceLabel(EVX_PerformanceStoredStates, "StoredStatesCreated"),
    new PerformanceLabel(EVX_PerformanceProgramLoad, "TestProgramLoadTime"),
    new PerformanceLabel(EVX_PerformancePatternLoad, "PatternLoadTime"),
    new PerformanceLabel(EVX_PerformanceTimingResolve, "TimingResolveTime"),
    new PerformanceLabel(EVX_PerformanceFocusCalibration, "FocusCalibrationTime"),
    new PerformanceLabel(EVX_Performance1stExecution, "1stExecutionTime"),
};
const int num_types = sizeof(type_table) / sizeof(type_table[0]);

static TypeText type_text = TypeText(EVX_PerformanceExecution);

static Widget performance_form;
static Widget profiler_form;
static Widget ok_button;
static Widget apply_button;
static Widget start_button;
static Widget stop_button;
static Widget transfer_button;
static Widget reset_button;
static Widget profiler_name;
static Widget tc_info;
static Widget tpa_info;
static Widget html_info;
static Widget makecsv_info;
static Widget ascii_info;
static Widget waveform_info;
static Widget path_button;
static Widget path_name;
static Widget dirSelectionBox; 
static RadioBox* profiler_mode_rb;
static ProfilerMode profiler_mode;
static Widget show_allexec; //  117417
static Widget put_enable; // 149487 VG
static Widget put_label; // 149487 VG
static Widget put_samples; // 149487 VG

static ButtonBox* b_box1 = 0;
static ButtonBox* b_box2 = 0;
static ButtonBox* b_box3 = 0;
static ButtonBox* b_box4 = 0;

// Table of Contents
static void dismiss_callback(Widget, XtPointer, XtPointer);
static void make_performance_box();
static void make_profiler_box(XEvent*);
static void profiler_callback(Widget, XtPointer, XtPointer);
static void profiler_mode_notify(XtPointer);
static void profiler_update();
static void show_profiler_callback(Widget, XtPointer, XtPointer);
static void update_callback(Widget, XtPointer, XtPointer);
static void update_all();
static void update_callback(Widget, XtPointer, XtPointer);
static void update_types();
static void show_directory_search_box(Widget, XtPointer, XtPointer);
static void dirSelectionBox_callback(Widget, XtPointer, XtPointer);
static void putsamples_callback(Widget, XtPointer, XtPointer); // 149487 VG



static void dismiss_callback(Widget, XtPointer, XtPointer)
{
    if (profiler_form)
        XtUnmanageChild(profiler_form);
    XtUnmanageChild(performance_form);
}

static void make_performance_box()
{
    int i=0;
    performance_form = CreateDialogShell(uic_widget, uic_callback_struct->event,
                                         "EditPerformance");
    constrainShellSize(XtParent(performance_form), ShellMaxHeight);
    XtVaSetValues(performance_form,
                  XmNmarginWidth, 3,
                  XmNmarginHeight, 10,
                  NULL);

    ButtonBox* b_box = new ButtonBox(performance_form);
    b_box1 = b_box;
    b_box->addButton("Dismiss", NULL,
                     dismiss_callback, (XtPointer) 0);
    XtVaSetValues(performance_form, XmNdefaultButton,
                  b_box->defaultButton, NULL);

    Widget sep = XtVaCreateManagedWidget("separator",
                                         xmSeparatorGadgetClass,
                                         performance_form,
                                         XmNleftAttachment, XmATTACH_FORM,
                                         XmNrightAttachment, XmATTACH_FORM,
                                         XmNbottomAttachment, XmATTACH_WIDGET,
                                         XmNbottomWidget, b_box->wBox,
                                         XmNbottomOffset, 10,
                                         NULL);

    b_box = new ButtonBox(performance_form);
    b_box2 = b_box;
    b_box->addButton("Update", NULL, update_callback, (XtPointer) 0);
    b_box->addButton("Profiler...", NULL, show_profiler_callback,
                     (XtPointer) 0);
    XtVaSetValues(b_box->wBox,
                  XmNleftAttachment, XmATTACH_FORM,
                  XmNrightAttachment, XmATTACH_FORM,
                  XmNbottomAttachment, XmATTACH_WIDGET,
                  XmNbottomWidget, sep,
                  XmNbottomOffset, 10,
                  NULL);

    Widget type_form
        = XtVaCreateManagedWidget("type_form",
                                  xmFormWidgetClass, performance_form,
                                  XmNleftAttachment, XmATTACH_FORM,
                                  XmNrightAttachment, XmATTACH_FORM,
                                  XmNbottomAttachment, XmATTACH_WIDGET,
                                  XmNbottomWidget, b_box->wBox,
                                  XmNbottomOffset, 10,
                                  NULL);

    Widget aligner
        = XtVaCreateManagedWidget("type_alignerleft",
                                  xmFormWidgetClass, type_form,
                                  XmNtopAttachment, XmATTACH_FORM,
                                  XmNbottomAttachment, XmATTACH_FORM,
                                  XmNleftAttachment, XmATTACH_FORM,
                                  XmNrightAttachment, XmATTACH_POSITION,
                                  XmNrightPosition, 50,
                                  NULL);
    // do all type labels here
    for (i = 0; i < num_types; i++)
        type_table[i]->initialize(aligner, i == 0 ? NULL : type_table[i-1]->label_w);

    Widget type_exec_label_form
        = XtVaCreateManagedWidget("type_exec_label_form",
                                  xmFormWidgetClass, type_form,
                                  XmNtopAttachment, XmATTACH_FORM,
                                  XmNrightAttachment, XmATTACH_FORM,
                                  XmNrightOffset, 5,
                                  XmNleftAttachment, XmATTACH_POSITION,
                                  XmNleftPosition, 50,
                                  NULL);
    XtVaCreateManagedWidget("Site",
                            xmLabelWidgetClass, type_exec_label_form,
                            XmNalignment, XmALIGNMENT_BEGINNING,
                            XmNleftAttachment, XmATTACH_FORM,
                            XmNleftOffset, 0,
                            XmNtopAttachment, XmATTACH_FORM,
                            XmNbottomAttachment, XmATTACH_FORM,
                            NULL);
    XtVaCreateManagedWidget("Runs",
                            xmLabelWidgetClass, type_exec_label_form,
                            XmNalignment, XmALIGNMENT_END,
                            XmNleftAttachment, XmATTACH_FORM,
                            XmNrightAttachment, XmATTACH_POSITION,
                            XmNrightPosition, 25,
                            XmNtopAttachment, XmATTACH_FORM,
                            XmNbottomAttachment, XmATTACH_FORM,
                            NULL);
    XtVaCreateManagedWidget("LastExecTime",
                            xmLabelWidgetClass, type_exec_label_form,
                            XmNalignment, XmALIGNMENT_END,
                            XmNleftAttachment, XmATTACH_FORM,
                            XmNrightAttachment, XmATTACH_POSITION,
                            XmNrightPosition, 48,
                            XmNtopAttachment, XmATTACH_FORM,
                            XmNbottomAttachment, XmATTACH_FORM,
                            NULL);
    XtVaCreateManagedWidget("AvgExecTime",
                            xmLabelWidgetClass, type_exec_label_form,
                            XmNalignment, XmALIGNMENT_END,
                            XmNleftAttachment, XmATTACH_FORM,
                            XmNrightAttachment, XmATTACH_POSITION,
                            XmNrightPosition, 75,
                            XmNtopAttachment, XmATTACH_FORM,
                            XmNbottomAttachment, XmATTACH_FORM,
                            NULL);
    XtVaCreateManagedWidget("TotalExecTime",
                            xmLabelWidgetClass, type_exec_label_form,
                            XmNalignment, XmALIGNMENT_END,
                            XmNrightAttachment, XmATTACH_POSITION,
                            XmNleftAttachment, XmATTACH_FORM,
                            XmNrightPosition, 100,
                            XmNtopAttachment, XmATTACH_FORM,
                            XmNbottomAttachment, XmATTACH_FORM,
                            NULL);

    Widget text_form
        = XtVaCreateManagedWidget("type_exec_form",
                                  xmFormWidgetClass, type_form,
                                  XmNtopAttachment, XmATTACH_WIDGET,
                                  XmNtopWidget, type_exec_label_form,
                                  XmNbottomAttachment, XmATTACH_FORM,
                                  XmNrightAttachment, XmATTACH_FORM,
                                  XmNleftAttachment, XmATTACH_POSITION,
                                  XmNleftPosition, 50,
                                  NULL);
    // do type text here
    type_text.initialize(text_form, NULL);

    sep = XtVaCreateManagedWidget("separator",
                                  xmSeparatorGadgetClass,
                                  performance_form,
                                  XmNleftAttachment, XmATTACH_FORM,
                                  XmNrightAttachment, XmATTACH_FORM,
                                  XmNbottomAttachment, XmATTACH_WIDGET,
                                  XmNbottomWidget, type_form,
                                  XmNbottomOffset, 10,
                                  NULL);

    Widget mgr = XtVaCreateManagedWidget("state_mgr_left",
                                         xmRowColumnWidgetClass,
                                         performance_form,
                                         XmNleftAttachment, XmATTACH_FORM,
                                         XmNrightAttachment, XmATTACH_POSITION,
                                         XmNrightPosition, 50,
                                         XmNtopAttachment, XmATTACH_FORM,
                                         XmNbottomAttachment, XmATTACH_WIDGET,
                                         XmNbottomWidget, sep,
                                         XmNbottomOffset, 5,
                                         NULL);
    for (i = 0; i < num_states/2; ++i)
        state_table[i]->initialize(mgr);

    mgr = XtVaCreateManagedWidget("state_mgr_right",
                                  xmRowColumnWidgetClass,
                                  performance_form,
                                  XmNleftAttachment, XmATTACH_POSITION,
                                  XmNleftPosition, 50,
                                  XmNtopAttachment, XmATTACH_FORM,
                                  XmNbottomAttachment, XmATTACH_WIDGET,
                                  XmNbottomWidget, sep,
                                  XmNbottomOffset, 5,
                                  NULL);
    for (i = num_states/2; i < num_states; ++i)
        state_table[i]->initialize(mgr);
}

#define SAMPLES_NUMBER 12

void putsamples_callback(Widget, XtPointer, XtPointer cbx ) // 149487 VG
{
    XmToggleButtonCallbackStruct* state = (XmToggleButtonCallbackStruct*) cbx;
    if ( state)
	{
	    XtSetSensitive( put_label, (profiler_mode == ProfilerModeProgram && state->set ));
	    XtSetSensitive( put_samples, (profiler_mode == ProfilerModeProgram && state->set ));
	}
}

static void make_profiler_box(XEvent* event)
{
    Widget form = CreateDialogShell(uic_widget, event, "Profiler");
    profiler_form = form;
    constrainShellSize(XtParent(form), ShellMaxHeight);
    XtVaSetValues(form,
                  XmNmarginWidth, 3,
                  XmNmarginHeight, 10,
                  NULL);

    ButtonBox* b_box = new ButtonBox(form);
    b_box3 = b_box;
    b_box->addButton("OK", NULL, profiler_callback,
                     (XtPointer) ProfilerOK);
    b_box->addButton("Apply", NULL, profiler_callback,
                     (XtPointer) ProfilerApply);
    b_box->addButton("Dismiss", NULL, profiler_callback,
                     (XtPointer) ProfilerDismiss);
    ok_button = b_box->children[0];
    apply_button = b_box->children[1];

    Widget sep = XtVaCreateManagedWidget("separator",
                                         xmSeparatorGadgetClass,
                                         form,
                                         XmNleftAttachment, XmATTACH_FORM,
                                         XmNrightAttachment, XmATTACH_FORM,
                                         XmNbottomAttachment, XmATTACH_WIDGET,
                                         XmNbottomWidget, b_box->wBox,
                                         XmNbottomOffset, 10,
                                         NULL);

    b_box = new ButtonBox(form);
    b_box4 = b_box;
    b_box->addButton("Start", NULL, profiler_callback,
                     (XtPointer) ProfilerStart);
    b_box->addButton("Stop", NULL, profiler_callback,
                     (XtPointer) ProfilerStop);
    b_box->addButton("Transfer", NULL, profiler_callback,
                     (XtPointer) ProfilerTransfer);
    b_box->addButton("Reset", NULL, profiler_callback,
                     (XtPointer) ProfilerReset);
    start_button = b_box->children[0];
    stop_button = b_box->children[1];
    transfer_button = b_box->children[2];
    reset_button = b_box->children[3];
    XtVaSetValues(b_box->wBox,
                  XmNleftAttachment, XmATTACH_FORM,
                  XmNrightAttachment, XmATTACH_FORM,
                  XmNbottomAttachment, XmATTACH_WIDGET,
                  XmNbottomWidget, sep,
                  XmNbottomOffset, 10,
                  NULL);

    
    Widget aligner
        = XtVaCreateManagedWidget("perrormance_aligner",
                                  xmFormWidgetClass, form,
                                  XmNbottomAttachment, XmATTACH_WIDGET,
                                  XmNbottomWidget, b_box->wBox,
                                  XmNbottomOffset, 10,
                                  XmNleftAttachment, XmATTACH_FORM,
                                  XmNrightAttachment, XmATTACH_FORM,
                                  NULL);
    
    Widget profiler_label = XtVaCreateManagedWidget("Profiler Name:",
                                                    xmLabelWidgetClass, aligner,
                                                    XmNalignment, XmALIGNMENT_BEGINNING,
                                                    XmNleftAttachment, XmATTACH_FORM,
                                                    XmNbottomAttachment, XmATTACH_FORM,
                                                    XmNbottomOffset, 15,
                                                    NULL);

    HString cname = "profiler_name_text";
    profiler_name = XtVaCreateManagedWidget(const_cast<char*>(cname.data()),
                                            xmTextFieldWidgetClass, aligner,
                                            XmNbottomAttachment, XmATTACH_FORM,
                                            XmNbottomOffset, 10,
                                            XmNrightAttachment, XmATTACH_FORM,
                                            XmNleftAttachment, XmATTACH_WIDGET,
                                            XmNleftWidget, profiler_label,
                                            XmNleftOffset, 5,
                                            XmNcolumns, 40,
                                            NULL);
    XtAddCallback (profiler_name, XmNvalueChangedCallback, dummy_cb, NULL);   

    path_button =  XtVaCreateManagedWidget("Path Name:",
                                           xmPushButtonWidgetClass, aligner,
                                           XmNalignment, XmALIGNMENT_BEGINNING,
                                           XmNtopAttachment, XmATTACH_NONE,
                                           XmNbottomAttachment, XmATTACH_WIDGET,
                                           XmNbottomWidget, profiler_label,
                                           XmNbottomOffset, 23,
                                           XmNleftAttachment, XmATTACH_FORM,
                                           XmNrightAttachment,  XmATTACH_OPPOSITE_WIDGET,
                                           XmNrightWidget, profiler_label,
                                           NULL);

    XtAddCallback(path_button, XmNactivateCallback, show_directory_search_box, NULL);
    
    path_name = XtVaCreateManagedWidget("path_name_text",
                                        xmTextFieldWidgetClass, aligner,
                                        XmNrightAttachment, XmATTACH_FORM,
                                        XmNleftAttachment, XmATTACH_WIDGET,
                                        XmNleftWidget, path_button,
                                        XmNleftOffset, 5,
                                        //XmNtopAttachment, XmATTACH_FORM,
                                        XmNbottomAttachment, XmATTACH_WIDGET,
                                        XmNbottomWidget, profiler_name,
                                        XmNbottomOffset, 10,
                                        XmNcolumns, 40,
                                        NULL);
    XtAddCallback (path_name, XmNvalueChangedCallback, dummy_cb, NULL);   


    Widget put_form = XtVaCreateManagedWidget("put_aligner",  // 149487
					      xmFormWidgetClass, form,
					      XmNbottomAttachment, XmATTACH_WIDGET,
					      XmNbottomWidget, aligner,
					      XmNbottomOffset, 10,
					      XmNleftAttachment, XmATTACH_FORM,
					      XmNrightAttachment, XmATTACH_FORM,
					      NULL);

    put_enable = XtVaCreateManagedWidget("Enable Statistics",
					 xmToggleButtonWidgetClass, put_form,
					 XmNnavigationType, XmTAB_GROUP,
					 XmNbottomAttachment, XmATTACH_FORM,
					 XmNtopAttachment, XmATTACH_FORM,
					 XmNleftAttachment, XmATTACH_FORM,
					 NULL);

    XtAddCallback(put_enable, XmNvalueChangedCallback, putsamples_callback, 0);


    put_samples = XtVaCreateManagedWidget("samples_text",
					  xmTextFieldWidgetClass, put_form,
					  XmNrightAttachment, XmATTACH_FORM,
					  XmNbottomAttachment, XmATTACH_FORM,
					  XmNtopAttachment, XmATTACH_FORM,
					  XmNleftAttachment, XmATTACH_NONE,
					  XmNcolumns, SAMPLES_NUMBER,
					  XmNrightOffset, 2,
					  NULL);
    XtAddCallback (put_samples, XmNvalueChangedCallback, dummy_cb, NULL);   

    put_label = XtVaCreateManagedWidget("Sample Size",
					xmLabelWidgetClass, put_form,
					XmNbottomAttachment, XmATTACH_FORM,
					XmNtopAttachment, XmATTACH_FORM,
					XmNrightAttachment, XmATTACH_WIDGET,
					XmNrightWidget, put_samples,
					XmNleftAttachment, XmATTACH_NONE,
					NULL);
    
    makecsv_info = XtVaCreateManagedWidget("Generate CSV files.",
                                           xmToggleButtonWidgetClass, form,
                                           XmNnavigationType, XmTAB_GROUP,
                                           XmNbottomAttachment, XmATTACH_WIDGET,
                                        XmNbottomWidget, put_form,
                                        XmNbottomOffset, 10,
                                        XmNleftAttachment, XmATTACH_FORM,
                                        NULL);
    XtAddCallback (makecsv_info, XmNvalueChangedCallback, dummy_cb, NULL);   
 
    html_info = XtVaCreateManagedWidget("HTML of AutoProfiler Summary",
                                         xmToggleButtonWidgetClass, form,
                                         XmNnavigationType, XmTAB_GROUP,
                                         XmNbottomAttachment, XmATTACH_WIDGET,
                                         XmNbottomWidget, makecsv_info,
                                         XmNbottomOffset, 10,
                                         XmNleftAttachment, XmATTACH_FORM,
                                         NULL);
    XtAddCallback (html_info, XmNvalueChangedCallback, dummy_cb, NULL);   

    ascii_info = XtVaCreateManagedWidget("ASCII Version of Waveform Object",
                                         xmToggleButtonWidgetClass, form,
                                         XmNnavigationType, XmTAB_GROUP,
                                         XmNbottomAttachment, XmATTACH_WIDGET,
                                         XmNbottomWidget, html_info,
                                         XmNbottomOffset, 10,
                                         XmNleftAttachment, XmATTACH_FORM,
                                         NULL);  
    XtAddCallback (ascii_info, XmNvalueChangedCallback, dummy_cb, NULL);   

    waveform_info = XtVaCreateManagedWidget("Waveform Object Generation",
                                            xmToggleButtonWidgetClass, form,
                                            XmNnavigationType, XmTAB_GROUP,
                                            XmNbottomAttachment, XmATTACH_WIDGET,
                                            XmNbottomWidget, ascii_info,
                                            XmNbottomOffset, 10,
                                            XmNleftAttachment, XmATTACH_FORM,
                                            NULL);    
    XtAddCallback (waveform_info, XmNvalueChangedCallback, dummy_cb, NULL);   
    
    tc_info = XtVaCreateManagedWidget("Collect TC Information",
                                      xmToggleButtonWidgetClass, form,
                                      XmNnavigationType, XmTAB_GROUP,
                                      XmNbottomAttachment, XmATTACH_WIDGET,
                                      XmNbottomWidget, waveform_info,
                                      XmNbottomOffset, 10,
                                      XmNleftAttachment, XmATTACH_FORM,
                                      NULL);
    XtAddCallback (tc_info, XmNvalueChangedCallback, dummy_cb, NULL);   
    
    tpa_info = XtVaCreateManagedWidget("Collect TPA Information",
                                       xmToggleButtonWidgetClass, form,
                                       XmNnavigationType, XmTAB_GROUP,
                                       XmNbottomAttachment, XmATTACH_WIDGET,
                                       XmNbottomWidget, tc_info,
                                       XmNbottomOffset, 10,
                                       XmNleftAttachment, XmATTACH_FORM,
                                       NULL);
    XtAddCallback (tpa_info, XmNvalueChangedCallback, dummy_cb, NULL);   

    
    
    Widget frame
        = XtVaCreateManagedWidget("profiler_mode_frame",
                                  xmFrameWidgetClass, form,
                                  XmNtopAttachment, XmATTACH_FORM,
                                  XmNbottomAttachment, XmATTACH_WIDGET,
                                  XmNbottomWidget, tpa_info,
                                  XmNbottomOffset,  20,
                                  XmNleftAttachment, XmATTACH_FORM,
                                  XmNleftOffset, 5,
                                  XmNrightAttachment, XmATTACH_FORM,
                                  XmNrightOffset, 5,
                                  NULL);
    XtVaCreateManagedWidget("Profiler Mode",
                            xmLabelWidgetClass, frame,
                            XmNchildType, XmFRAME_TITLE_CHILD,
                            NULL);
    Widget form1 = XtVaCreateManagedWidget("profiler_mode_form",
                                           xmFormWidgetClass, frame,
                                           XmNmarginHeight, 10,
                                           NULL);
    char* mode_labels[] = {
        const_cast<char*>("Off"),
        const_cast<char*>("Automatic"),
        const_cast<char*>("Manual"),
        const_cast<char*>("Individual Test Automation"),
        const_cast<char*>("Whole Program Automation")
    };
    profiler_mode_rb = new RadioBox(form1, XtNumber(mode_labels), mode_labels,
                                    (int*)&profiler_mode, True);
    profiler_mode_rb->notifyProc(profiler_mode_notify, (XtPointer) NULL);
}

static void profiler_callback(Widget, XtPointer cd, XtPointer)
{
    intptr_t button = reinterpret_cast<intptr_t>(cd); // 32_to_64_porting
    HString cmd;

    program->clearStatus();
    switch (button)
    {
      case ProfilerOK:
      case ProfilerApply:
        {
            int tpa      = XmToggleButtonGetState(tpa_info);
            int tc       = XmToggleButtonGetState(tc_info);
            boolean waveform = XmToggleButtonGetState(waveform_info);
            boolean html     = XmToggleButtonGetState(html_info);
            boolean makecsv  = XmToggleButtonGetState(makecsv_info);
            boolean ascii    = XmToggleButtonGetState(ascii_info);
            boolean putena = XmToggleButtonGetState(put_enable); // 149487

            if (program->setProfilerState(tpa, tc) != EVXA::OK)
            {
                cmd = "ProgramControl::setProfilerState()";
                break;
            }

            if (program->setProfilerLevel(ascii) != EVXA::OK)
            {
                cmd = "ProgramControl::setProfilerLevel()";
                break;
            }
            
            if (program->setProfilerWFC(waveform) != EVXA::OK)
            {
                cmd = "ProgramControl::setProfilerWFC()";
                break;
            }
            
            if (program->setProfilerHTML(html) != EVXA::OK)
            {
                cmd = "ProgramControl::setProfilerHTML()";
                break;
            }
                
            if (program->setProfilerMakecsv(makecsv) != EVXA::OK)
             {
                 cmd = "ProgramControl::setProfilerMakecsv()";
                 break;
             }

            char* p = XmTextGetString(profiler_name);
            if (program->setProfilerName(p) != EVXA::OK)
            {
                XtFree(p);
                cmd = "ProgramControl::setProfilerName()";
                break;
            }
 
            p = XmTextGetString(path_name);
            // Check if we have write access permission for a directory if the
            // mode is either "Test" or "Program"
            if(( profiler_mode == ProfilerModeTest ) ||
               ( profiler_mode == ProfilerModeProgram ))
            {
            if (access(p, W_OK) == -1) // Bad
            {
                char szError[1024];
                errMgr->issue(ERR_ERROR, "Profiler Tool: %s cannot be selected because: %s", p, strerror_r(errno, szError, 1024));
                XtFree(p);
                break;
            }
            else if (program->setProfilerPath(p) != EVXA::OK)
            {
                XtFree(p);
                cmd = "ProgramControl::setProfilerPath()";
                break;
            }
            }            
            XtFree(p);
            cmd = "ProgramControl::setProfilerMode()";
            program->setProfilerMode((EVX_PROFILER_MODE)profiler_mode);
             

	    if (program->setProfilerEnableStats (putena) != EVXA::OK) // 149487
             {
                 cmd = "ProgramControl::setProfilerEnableStats ()";
                 break;
             }
	    if ( putena )  // if the thing is enabled, also program the sample size
	    {
		p = XmTextGetString(put_samples);
		if ( p )
		{
		    int myvalue = atoi(p);
		    if ( myvalue >= 0 )  // minimal error checking
			if (program->setProfilerSampleSize( myvalue ) != EVXA::OK ) // 149487
			{
			    cmd = "ProgramControl::setProfilerSampleSize()";
			    break;
			}
		}
		XtFree(p);
	    }
            break;
        }

      case ProfilerReset:
        program->profilerReset();
        cmd = "ProgramControl::profilerReset()";
        break;

      case ProfilerStart:
        {
            int do_tpa = XmToggleButtonGetState(tpa_info);
            int do_tc = XmToggleButtonGetState(tc_info);
            program->profilerStart(do_tpa, do_tc);
            cmd = "ProgramControl::profilerStart()";
            break;
        }

      case ProfilerStop:
        program->profilerStop();
        cmd = "ProgramControl::profilerStop()";
        break;

      case ProfilerTransfer:
        {
            char* p = XmTextGetString(profiler_name);
            program->profilerTransfer(p);
            cmd = "ProgramControl::profilerTransfer()";
            XtFree(p);
            break;
        }

      case ProfilerDismiss:
        XtUnmanageChild(profiler_form);
        return;
    }

    display_program_error_status(cmd);

    if (button == ProfilerOK)
        XtUnmanageChild(profiler_form);
    if (button == ProfilerApply)
        profiler_update();
}

static void profiler_mode_notify(XtPointer)
{
    Boolean is_manual  = (profiler_mode == ProfilerModeManual);
    Boolean state  = (profiler_mode == ProfilerModeTest ||
                      profiler_mode == ProfilerModeProgram);

    XtSetSensitive(start_button, is_manual);
    XtSetSensitive(stop_button, is_manual);
    XtSetSensitive(transfer_button, is_manual);
    XtSetSensitive(reset_button, is_manual);
    XtSetSensitive(waveform_info, state);
    XtSetSensitive(html_info,state);
    XtSetSensitive(makecsv_info,state);
    XtSetSensitive(ascii_info, state);
    XtSetSensitive(path_button, state);
    XtSetSensitive(path_name, state);
    XtSetSensitive(tpa_info, !state && (profiler_mode != ProfilerModeOff));
    XtSetSensitive(tc_info, !state && (profiler_mode != ProfilerModeOff));
    XtSetSensitive( put_enable, (profiler_mode == ProfilerModeProgram ));
    XtSetSensitive( put_label, (profiler_mode == ProfilerModeProgram && XmToggleButtonGetState(put_enable)));
    XtSetSensitive( put_samples, (profiler_mode == ProfilerModeProgram && XmToggleButtonGetState(put_enable)));
}

static void profiler_update()
{
    program->clearStatus();
    profiler_mode = (ProfilerMode) program->getProfilerMode();
    if (!display_program_error_status("ProgramControl::getProfilerMode()"))
        return;
    profiler_mode_rb->resetToggles((int) profiler_mode);
    profiler_mode_notify(NULL);

    int state = program->getProfilerTpaState();
    if (!display_program_error_status("ProgramControl::getProfilerTpaState()"))
        return;
    XmToggleButtonSetState(tpa_info, state, False);

    state = program->getProfilerTcState();
    if (!display_program_error_status("ProgramControl::getProfilerTcState()"))
        return;
    XmToggleButtonSetState(tc_info, state, False);

    state = program->getProfilerLevel();
    if (!display_program_error_status("ProgramControl::getProfilerLevel()"))
        return;
    XmToggleButtonSetState(ascii_info, state, False);

    state = program->getProfilerWFC();
    if (!display_program_error_status("ProgramControl::getProfilerWFC()"))
        return;
    XmToggleButtonSetState(waveform_info, state, False);

    state = program->getProfilerHTML();
    if (!display_program_error_status("ProgramControl::getProfilerHTML()"))
        return;
    XmToggleButtonSetState(html_info, state, False);

    state = program->getProfilerMakecsv();
     if (!display_program_error_status("ProgramControl::getProfilerMakecsv()"))
         return;
     XmToggleButtonSetState(makecsv_info, state, False);

    const char* p = program->getProfilerName();
    if (display_program_error_status("ProgramControl::getProfilerName()"))
        XmTextSetString(profiler_name, const_cast<char*>(p));

    p = program->getProfilerPath();
    // If path is null or empty, provide the current directory as a default path
    if (!p || !strlen(p))
        if ((p = getenv("PWD")) == NULL)
            p = "/";        
    if (display_program_error_status("ProgramControl::getProfilerPath()"))
        XmTextSetString(path_name, const_cast<char*>(p));
    
    state = program->getProfilerEnableStats ();  // 149487
    if (!display_program_error_status("ProgramControl::getProfilerEnableStats ()"))
	return;
    XmToggleButtonSetState(put_enable, state, False);
    
    std::string str;
    std::stringstream outi;
    outi << program->getProfilerSampleSize();
    str = outi.str();
    XmTextSetString(put_samples, const_cast<char*>(str.c_str()));   
}

void change_performance_box() // for changes in user mode
{
  if ( performance_form )
  {
      update_all();
  }
}
void show_performance_box()
{
    if (!performance_form)
        make_performance_box();
    else if (raise_if_managed(performance_form))
        return;

    update_all();

    XtManageChild(performance_form);
}

static void show_profiler_callback(Widget, XtPointer, XtPointer ev)
{
    if (!profiler_form)
        make_profiler_box(((XmAnyCallbackStruct*)ev)->event);
    else if (raise_if_managed(profiler_form))
        return;
    
    profiler_update();

    XtManageChild(profiler_form);
}

static void show_directory_search_box(Widget, XtPointer, XtPointer)
{
    if (!dirSelectionBox)
    {
        dirSelectionBox =
            CreateFileSelectionDialog(profiler_form,
                                      const_cast<char*>("DirectorySearch"),
                                      (XtCallbackProc)dirSelectionBox_callback,
                                      0);

        XtVaSetValues(dirSelectionBox, XmNfileTypeMask, XmFILE_DIRECTORY, NULL);
        
        // Raise the widget
        XtManageChild(dirSelectionBox);
    }
    else if (raise_if_managed(dirSelectionBox))
        return;
    else
        XtManageChild(dirSelectionBox);
}   

static void dirSelectionBox_callback(Widget w, XtPointer, XtPointer call_data)
{
    char *path;
    XmFileSelectionBoxCallbackStruct *cbs =
        (XmFileSelectionBoxCallbackStruct *)call_data;
    
    switch(cbs->reason)
    {
      case XmCR_OK:
        if (!XmStringGetLtoR(cbs->value, XmFONTLIST_DEFAULT_TAG, &path))
            return;
        if(path)
        {
            // Check if we can write stuff in this directory
            if (access(path, W_OK) == -1) // Bad
            {
                char szError[1024];
                errMgr->issue(ERR_ERROR, "Profiler Tool: %s cannot be selected because: %s", path, strerror_r(errno, szError, 1024));
                XtFree(path);
                return;
            }
            XmTextSetString(path_name, path);
            XtFree(path);
        }
        break;
      case XmCR_CANCEL:
        break;
    }

    XtUnmanageChild(w);
}

static void update_all()
{
    for (int i = 0; i < num_states; ++i)
        state_table[i]->update();
    update_types();
}

static void update_callback(Widget, XtPointer, XtPointer)
{
    program->clearStatus();
    program->updatePerformance();
    if (display_program_error_status("Update Performance"))
        update_types();
}

static void update_types()
{
    for (int i = 0; i < num_types; i++)
        type_table[i]->update();

    type_text.update();
}


        
void release_memory_for_performance_box()
{
    if (b_box1) delete b_box1;
    if (b_box2) delete b_box2;
    if (b_box3) delete b_box3;
    if (b_box4) delete b_box4;
}

//
// Local Variables:
// c-file-style: "envision"
// End:
//

