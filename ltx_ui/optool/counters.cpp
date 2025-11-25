#include <Xm/Form.h>
#include <Xm/Label.h>
#include <Xm/RowColumn.h>
#include <Xm/SeparatoG.h>
#include <Xm/TextF.h>

#include "classlib/hstring.hxx"
#include "include/slist.hxx"
#include "xclasslib/shell.hxx"
#include "xclasslib/textf.hxx"

#include <optool.hxx>
#include <program.hxx>

static Widget counters_box;
static Widget apply_button;
static Widget reset_all_button;
static Widget counter_text;
static Widget value_text;
static SList* slist;
static int num_counters;
static int* counter_values;
static Boolean get_value_failed;
static Boolean any_non_zero;
static int selected_counter;
static int selected_value;
static Boolean counter_value_empty = True;

static ButtonBox* b_box = 0;

// Table of Contents
static void apply_callback(Widget, XtPointer, XtPointer);
static void counter_selected(char *selection, void*);
static void counter_callback(Widget w, XtPointer, XtPointer);
static void dismiss_callback(Widget, XtPointer, XtPointer);
static char* format_item(char* counter, char* value);
static char* format_item(char* counter, int value);
static char* get_item(int index);
static void make_counters_box();
static void reset_all_callback(Widget, XtPointer, XtPointer);
static void set_apply_button();
static void set_reset_all_button();
static Boolean update_counter_list();
static void value_callback(Widget w, XtPointer, XtPointer);
static Boolean check_value_limits(char* aval);

// SPR 140032
#define MAX_COUNTER_NUM 1000

static void apply_callback(Widget, XtPointer, XtPointer)
{
    HString cmd = "set_counter ";
    char* acnt = XmTextGetString(counter_text);
    int counter;
    sscanf(acnt, "%d", &counter);
    cmd += acnt;

    // SPR 140032
    int maxCntNum = program->getNumberCounters() - 1;

    if(maxCntNum < MAX_COUNTER_NUM)
        maxCntNum = MAX_COUNTER_NUM;

    if(counter > maxCntNum)
    {
        errMgr->issue (ERR_ERROR, "Counter Number maximum value is %d.\n", maxCntNum);
        XmTextSetString(counter_text, const_cast<char*>(""));
        return;
    }

    char* aval = XmTextGetString(value_text);
    int value;
    sscanf(aval, "%d", &value);
    cmd += " ";

    char aval_without_zero[300];
    sprintf(aval_without_zero, "%d", value);
    cmd += aval_without_zero;

    program->clearStatus();
    program->setCounterValue(counter, value);
    if (display_program_error_status(cmd))
    {
        if (counter < num_counters)
        {
            // need code for any_non_zero
            counter_values[counter] = value;
            slist->replaceItem(counter+1, format_item(acnt, aval_without_zero));
            XmTextSetString(counter_text, const_cast<char*>(""));
            XmTextSetString(value_text, const_cast<char*>(""));
            if (value)
            {
                any_non_zero = True;
                XtSetSensitive(reset_all_button, True);
            }
            else if (any_non_zero)
                set_reset_all_button();
        }
        else
            update_counter_list();
    }

    XtFree(acnt);
    XtFree(aval);
}

static void dismiss_callback(Widget, XtPointer, XtPointer)
{
    XtUnmanageChild(counters_box);
}

static void counter_callback(Widget w, XtPointer, XtPointer)
{
    char* p = XmTextGetString(w);

    if (*p)
        sscanf(p, "%d", &selected_counter);

    XtFree(p);
    set_apply_button();
}

static void value_callback(Widget w, XtPointer, XtPointer)
{
    char* p = XmTextGetString(w);

    if (p == NULL || (*p && !check_value_limits(p)) || !(*p))
    {
        counter_value_empty = True;
        XtSetSensitive(apply_button, False);
    }
    else
    {
        sscanf(p, "%d", &selected_value);
        counter_value_empty = False;
        set_apply_button();
    }

    XtFree(p);
}

static void counter_selected(char *selection, void*)
{
    char counter[16] = "";
    char value[16] = "";

    sscanf(selection, " %15s %15s ", counter, value);
    XmTextSetString(counter_text, counter);
    XmTextSetInsertionPosition(counter_text,
                               XmTextGetLastPosition(counter_text));
    XmTextSetString(value_text, value);
    XmTextSetInsertionPosition(value_text,
                               XmTextGetLastPosition(value_text));
    XtSetSensitive(apply_button, False);
}

static char* format_item(char* counter, char* value)
{
    static char item[64];

    sprintf(item, "%10s %15s", counter, value);
    return item;
}

static char* format_item(char* counter, int value)
{
    static char aval[64];

    sprintf(aval, "%d", value);
    return format_item(counter, aval);
}

static char* get_item(int index)
{
    if (get_value_failed)
        return const_cast<char*>("");

    program->clearStatus();
    counter_values[index] = program->getCounterValue(index);
    if (counter_values[index])
        any_non_zero = True;

    HString msg = "getcounterValue(";
    char acnt[32];
    sprintf(acnt, "%d", index);
    msg += acnt;
    msg += ")";
    if (!display_program_error_status(msg))
    {
        get_value_failed = True;
        return const_cast<char*>("");
    }

    return (format_item(acnt, counter_values[index]));
}

static void make_counters_box()
{
    counters_box = CreateDialogShell(uic_widget, uic_callback_struct->event,
                                     "EditCounters");
    constrainShellSize(XtParent(counters_box),
                       ShellMinWidth | ShellMinHeight | ShellMaxWidth);

    b_box = new ButtonBox(counters_box);
    b_box->addButton("Apply", NULL,
                     apply_callback, (XtPointer) 0, true);
    b_box->addButton("Reset All", NULL,
                     reset_all_callback, (XtPointer) 0);
    b_box->addButton("Dismiss", NULL,
                     dismiss_callback, (XtPointer) 0);
    apply_button = b_box->children[0];
    reset_all_button = b_box->children[1];
    XtVaSetValues(reset_all_button, XmNtraversalOn, False, NULL);
    XtVaSetValues(b_box->children[2], XmNtraversalOn, False, NULL);

    Widget sep
        = XtVaCreateManagedWidget("separator",
                                  xmSeparatorGadgetClass, counters_box,
                                  XmNleftAttachment, XmATTACH_FORM,
                                  XmNrightAttachment, XmATTACH_FORM,
                                  XmNbottomAttachment, XmATTACH_WIDGET,
                                  XmNbottomWidget, b_box->wBox,
                                  XmNbottomOffset, 10,
                                  NULL);

    Widget aligner
        = XtVaCreateManagedWidget("EditCountersAligner",
                                  xmFormWidgetClass, counters_box,
                                  XmNbottomAttachment, XmATTACH_WIDGET,
                                  XmNbottomWidget, sep,
                                  XmNbottomOffset, 10,
                                  XmNleftAttachment, XmATTACH_FORM,
                                  XmNleftOffset, 5,
                                  XmNrightAttachment, XmATTACH_FORM,
                                  XmNrightOffset, 5,
                                  NULL);
    
    Widget number_label = XtVaCreateManagedWidget("Counter Number",
                                                   xmLabelWidgetClass, aligner,
                                                   XmNalignment, XmALIGNMENT_BEGINNING,
                                                   XmNleftAttachment, XmATTACH_FORM,
                                                   XmNtopAttachment, XmATTACH_FORM,
                                                   XmNtopOffset, 15,
                                                   NULL);
    
    counter_text = XtVaCreateManagedWidget("counter_text",
                                           xmTextFieldWidgetClass, aligner,
                                           XmNtopAttachment, XmATTACH_FORM,
                                           XmNtopOffset, 10,
                                           XmNrightAttachment, XmATTACH_FORM,
                                           XmNleftAttachment, XmATTACH_WIDGET,
                                           XmNleftWidget, number_label,
                                           XmNleftOffset, 5,
                                           NULL);
    
    XtAddCallback(counter_text, XmNvalueChangedCallback, counter_callback, 0);
    check_unsigned(counter_text);
    HandleTextFieldTraversal(counter_text);
    XtAddCallback(counter_text, XmNactivateCallback, defaultButtonActivate,
                  (XtPointer) b_box->defaultButton);

    Widget value_label = XtVaCreateManagedWidget("Counter Value",
                                                 xmLabelWidgetClass, aligner,
                                                 XmNalignment, XmALIGNMENT_BEGINNING,
                                                 XmNtopAttachment, XmATTACH_WIDGET,
                                                 XmNtopWidget, number_label,
                                                 XmNtopOffset, 13,
                                                 XmNbottomAttachment, XmATTACH_FORM,
                                                 //XmNleftAttachment, XmATTACH_FORM,
                                                 XmNrightAttachment,  XmATTACH_OPPOSITE_WIDGET,
                                                 XmNrightWidget, number_label,
                                                 NULL);
    
    value_text = XtVaCreateManagedWidget("value_text",
                                         xmTextFieldWidgetClass, aligner,
                                         XmNrightAttachment, XmATTACH_FORM,
                                         XmNleftAttachment, XmATTACH_WIDGET,
                                         XmNleftWidget, value_label,
                                         XmNleftOffset, 5,
                                         //XmNbottomAttachment, XmATTACH_FORM,
                                         XmNtopAttachment, XmATTACH_WIDGET,
                                         XmNtopWidget, counter_text,
                                         XmNtopOffset, 10,
                                         NULL);
    
    check_integer(value_text);
    XtAddCallback(value_text, XmNvalueChangedCallback, value_callback, 0);
    HandleTextFieldTraversal(value_text);
    XtAddCallback(value_text, XmNactivateCallback, defaultButtonActivate,
                  (XtPointer) b_box->defaultButton);

    slist = new SList(counters_box, NULL, counter_selected, NULL);
    XtVaSetValues(slist->wMain,
                  XmNtopAttachment, XmATTACH_FORM,
                  XmNleftAttachment, XmATTACH_FORM,
                  XmNleftOffset, 5,
                  XmNrightAttachment, XmATTACH_FORM,
                  XmNrightOffset, 5,
                  XmNbottomAttachment, XmATTACH_WIDGET,
                  XmNbottomWidget, aligner,
                  XmNbottomOffset, 10,
                  NULL);

	Widget lmgr = XtVaCreateManagedWidget("label_mgr",
                                          xmFormWidgetClass,
                                          slist->wMain,
                                          NULL);
	XtVaCreateManagedWidget("Counter",
							xmLabelWidgetClass, lmgr,
                            XmNleftAttachment, XmATTACH_FORM,
                            XmNrightAttachment, XmATTACH_POSITION,
                            XmNrightPosition, 50,
							NULL);
	XtVaCreateManagedWidget("Value",
							xmLabelWidgetClass, lmgr,
                            XmNleftAttachment, XmATTACH_POSITION,
                            XmNleftPosition, 50,
                            XmNrightAttachment, XmATTACH_FORM,
							NULL);
    slist->replaceLabel(lmgr);
}

static void reset_all_callback(Widget, XtPointer, XtPointer)
{
    program->clearStatus();
    program->resetAllCounters();
    if (display_program_error_status("reset_all_counters"))
        update_counter_list();
}

static void set_apply_button()
{
    Boolean state = (XmTextGetLastPosition(counter_text) > 0);

    if (state)
        state = (selected_counter >= num_counters) ||
                (!counter_value_empty &&
                 (selected_value != counter_values[selected_counter]));
    XtSetSensitive(apply_button, state);
}

static void set_reset_all_button()
{
    for (int i = 0; i < num_counters; ++i)
    {
        if (counter_values[i])
            return;
    }
    any_non_zero = False;
    XtSetSensitive(reset_all_button, False);
}

void show_counters_box()
{
    if (!counters_box)
        make_counters_box();
    else if (raise_if_managed(counters_box))
        return;

    if (update_counter_list())
        XtManageChild(counters_box);
}

static Boolean update_counter_list()
{
    program->clearStatus();
    num_counters = program->getNumberCounters();
    if (!display_program_error_status("getCounters"))
        return False;

    if (counter_values)
        delete [] counter_values;
    counter_values = new int [num_counters];

    get_value_failed = False;
    any_non_zero = False;
    slist->setItems(num_counters, get_item);

    XmTextSetString(counter_text, const_cast<char*>(""));
    XmTextSetString(value_text, const_cast<char*>(""));
    XtSetSensitive(reset_all_button, any_non_zero);

    return !get_value_failed;
}

void release_memory_for_counters_box()
{
    if (b_box) delete b_box;
}

Boolean check_value_limits(char* aval)
{
    // integer_check_callback() allows to reach here only digits and '+' and '-'
    int i = 0;
    while(*(aval + i) != '\0')
    {
        // first position of aval can be any symbol after the filter of integer_check_callback()
        // beginning from the second symbol only digits are allowed
        if (i > 0 && !isdigit(*(aval + i)))
        {
            errMgr->issue (ERR_ERROR, "Incorrect symbol entered for counter value.\nCounter value can be integer only.");
            return false; 
        }
        i++;
    }
    if (strlen(aval) == 1 && !isdigit(*aval))
        return false;

    int value = 0;
    sscanf(aval, "%d", &value);
    // if the value exceeds 'int' limit (2147483647) then 
    // set it to 2147483647 and correct in the counters dialog too 
    char new_aval[300];
    int j = 0;
    i = 0;
    if (strlen(aval) != 0 && value < 0) //user has entered a negative value, e.g -012345
    {
        i = 1;
        j = 1;
    }

    //exclude +000... prefix for positive integer counter value
    //e.g. get 123 from +00000123
    while(*(aval + i) == '0' || *(aval + i) == '+') i++;  //user has entered a value which begins with one or more '0', e.g 00012345

    if (strlen(aval) != 0)
        sprintf(new_aval, "%d", value);

    while(*(new_aval + j) == '0') j++;

    // show message to inform the user that the counter value 
    // was set within the range of 'int' limits
    if (strlen(aval) != 0 && value != 0 && strcmp((new_aval + j), (aval + i)) != 0)
    {
        if (value < 0)
            errMgr->issue (ERR_ERROR, "The lowest value for counter is -2147483648");
        else
            errMgr->issue (ERR_ERROR, "The highest value for counter is 2147483647");

        return false;
    }
    return true;
}

//
// Local Variables:
// c-file-style: "envision"
// End:
//

