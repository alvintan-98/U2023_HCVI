#include <ctype.h>

#include <Xm/SeparatoG.h>
#include <Xm/Xm.h>
#include <Xm/AtomMgr.h>
#include <Xm/Protocols.h>

#include "xclasslib/shell.hxx"

#include <textf.hxx>
#include "util/ltx_trans_path.h"

const int OK_BUTTON = 0;


static void free_click(Widget, Boolean * click, XtPointer);
static void text_field_traversal_handler(Widget w, Boolean * click,
                                         XEvent * event, Boolean *);



void button_sensitive_callback(Widget w, XtPointer me, XtPointer)
{
    SimpleInput* sid = (SimpleInput*) me;
    Boolean sensitive;

    sensitive = (XmTextGetLastPosition(w) > 0);
    if (sensitive && sid->valid_proc)
    {
        char *input = (sid->hide_input) ?
                      sid->input_data : XmTextGetString(sid->text);
        sensitive = (*sid->valid_proc)(sid->valid_context, input);
        if (!sid->hide_input)
            XtFree(input);
    }

    sid->b_box->setDefaultButtonSensitive(sensitive);
}

void hide_input_callback(Widget w, XtPointer me, XtPointer cb)
{
    SimpleInput* sid = (SimpleInput*) me;
    XmTextVerifyCallbackStruct* cbs = (XmTextVerifyCallbackStruct*) cb;

    if (cbs->text->ptr == NULL && sid->input_data)
    {
        // backspace
        cbs->endPos = strlen(sid->input_data); // delete from here to end
        sid->input_data[cbs->startPos] = '\0';
        return;
    }

    if (XmTextFieldGetLastPosition(w) != cbs->currInsert)
    {
        cbs->doit = False; // disallow insert
        return;
    }

    char* p = XtMalloc((unsigned)(cbs->endPos + 2));
    if (sid->input_data)
    {
        strcpy(p, sid->input_data);
        XtFree(sid->input_data);
    }
    else
        *p = '\0';

    sid->input_data = p;
    strncat(sid->input_data, cbs->text->ptr, cbs->text->length);
    sid->input_data[cbs->endPos + cbs->text->length] = '\0';

    for(int i = 0; i < cbs->text->length; ++i)
        cbs->text->ptr[i] = '*';
}

SimpleInput::~SimpleInput()
{
    if (input_data)
        XtFree(input_data);
    if (form)
    {
        XtRemoveCallback(form, XmNdestroyCallback,
                         (XtCallbackProc) deleteSimpleInput, (XtPointer) this);
        XtDestroyWidget(XtParent(form));
    }
}

void deleteSimpleInput(Widget, XtPointer me, XtPointer)
{
    ((SimpleInput*) me)->form = NULL;
    delete (SimpleInput*) me;
}

void simple_input_callback(Widget w, XtPointer tag, XtPointer)
{
    SimpleInput* sid;
    char* input;

    XtVaGetValues(w, XmNuserData, &sid, NULL);
    XtPopdown(XtParent(sid->form));
    if (reinterpret_cast<intptr_t>(tag) == OK_BUTTON) // 32_to_64_porting
        input = (sid->hide_input) ?
                sid->input_data : XmTextGetString(sid->text);
    else
        input = NULL;

    sid->return_proc(sid->retn_context, input);

    if (input && !sid->hide_input)
        XtFree(input);

    XtDestroyWidget(XtParent(sid->form));
}

void exit_callback(Widget, XtPointer ptr, XtPointer)
{
    SimpleInput* sid = (SimpleInput *)ptr;

    if (!sid)
        return;

    XtPopdown(XtParent(sid->form));

    sid->return_proc(sid->retn_context, NULL);

    XtDestroyWidget(XtParent(sid->form));
}

void SimpleInput::validateProc(Boolean (*proc)(void *data, char *input),
                               void *context)
{
    valid_proc = proc;
    valid_context = context;
}

SimpleInput::SimpleInput(Widget parent,
                         const char* shell_title,
                         const char* prompt,
                         void (*return_func)(void* context, char* input),
                         void* return_context,
                         char* initial_input,
                         XtCallbackProc verify_callback,
                         XEvent* event,
                         Boolean immediate_display)
{
    hide_input = False;
    input_data = NULL;
    valid_proc = NULL;
    valid_context = NULL;
    return_proc = return_func;
    retn_context = return_context;

    form = CreateDialogShell(parent, event, shell_title);
    Widget popup = XtParent(form);
    constrainShellSize(popup, ShellMinHeight | ShellMaxHeight);
    XmAddWMProtocolCallback(popup,
                            XmInternAtom(XtDisplay (popup),
                                         const_cast<char *>("WM_DELETE_WINDOW"), False),
                            (XtCallbackProc)exit_callback, (XtPointer) this);
    XtVaSetValues(popup,
                  XmNdeleteResponse, XmDESTROY,
                  NULL);
    XtAddCallback(form, XmNdestroyCallback, (XtCallbackProc) deleteSimpleInput,
                  (XtPointer) this);

    Widget label = XtVaCreateManagedWidget(prompt,
                                           xmLabelGadgetClass, form,
                                           XmNtopAttachment, XmATTACH_FORM,
                                           XmNtopOffset, 10,
                                           XmNleftAttachment, XmATTACH_FORM,
                                           XmNleftOffset, 5,
                                           NULL);

    int columns;
    if (initial_input)
        columns = strlen(initial_input);
    else
        columns = 0;
    columns += 20;
    int n = strlen(shell_title) + 5;
    if (columns < n)
        columns = n;
    text = XtVaCreateManagedWidget("simple_input_text",
                                   xmTextFieldWidgetClass, form,
                                   XmNcolumns, columns,
                                   XmNuserData, this,
                                   XmNtopAttachment, XmATTACH_WIDGET,
                                   XmNtopWidget, label,
                                   XmNtopOffset, 5,
                                   XmNleftAttachment, XmATTACH_OPPOSITE_WIDGET,
                                   XmNleftWidget, label,
                                   XmNrightAttachment, XmATTACH_FORM,
                                   XmNrightOffset, 5,
                                   NULL);

    b_box = new ButtonBox(form);
    b_box->addButton("Ok", this,
                     simple_input_callback, (XtPointer) OK_BUTTON, true);
    b_box->addButton("Cancel", this,
                     simple_input_callback, (XtPointer) ~OK_BUTTON);

    XtVaSetValues(form, XmNdefaultButton, b_box->defaultButton, NULL);

    XtVaCreateManagedWidget("separator",
                            xmSeparatorGadgetClass, form,
                            XmNleftAttachment, XmATTACH_FORM,
                            XmNrightAttachment, XmATTACH_FORM,
                            XmNtopAttachment, XmATTACH_WIDGET,
                            XmNtopWidget, text,
                            XmNtopOffset, 10,
                            XmNbottomAttachment, XmATTACH_WIDGET,
                            XmNbottomWidget, b_box->wBox,
                            NULL);
    if (verify_callback)
        XtAddCallback(text, XmNmodifyVerifyCallback, verify_callback, 0);
    XtAddCallback(text, XmNvalueChangedCallback,
                  button_sensitive_callback, (XtPointer) this);
    if (initial_input)
        XmTextSetString(text, initial_input);
    else
        b_box->setDefaultButtonSensitive(False);

    if (immediate_display)
        XtManageChild(form);
}


void SimpleInput::display()
{
    if (!XtIsManaged(form))
        XtManageChild(form);
    else
    {
        Widget p = XtParent(form);
        Display* d = XtDisplay(p);
        Window w = XtWindow(p);
        XRaiseWindow(d, w);
        XSetInputFocus(d, w, RevertToNone, CurrentTime);
    }
}

void SimpleInput::hideInput()
{
    hide_input = True;
    XtAddCallback(text, XmNmodifyVerifyCallback,
                  hide_input_callback, (XtPointer) this);
}
static void free_click(Widget, Boolean * click, XtPointer)
{
    XtFree(click);
}

void HandleTextFieldTraversal(Widget w)
{
    Boolean *click;

    click = (Boolean *) XtMalloc(sizeof(Boolean));
    XtAddCallback(w, XmNdestroyCallback,
                  (XtCallbackProc) free_click, (XtPointer) click);
    *click = False;
    XtAddEventHandler(w,
                      ButtonPressMask | FocusChangeMask,
                      False,
                      (XtEventHandler) text_field_traversal_handler,
                      (XtPointer) (click));
}

static void text_field_traversal_handler(Widget w, Boolean * click,
                                         XEvent * event, Boolean *)
{
    static int last_event_type;

    if ((event->type == ButtonPress) && (event->xbutton.button == Button1))
    {
        *click = True;
        return;
    }
    else if ((!(*click)) && (event->type == FocusIn) &&
             ((last_event_type == FocusOut) || !last_event_type))
        XmTextSetSelection(w, 0, XmTextGetLastPosition(w),
                           XtLastTimestampProcessed(event->xany.display));
    else if (event->type == FocusIn)
        *click = False;
    else if (event->type == FocusOut)
    {
        XmTextClearSelection(w,
                         XtLastTimestampProcessed(XtDisplay(w)));
        *click = False;
    }

    last_event_type = event->type;
}


void integer_check_callback(Widget w, XtPointer, XtPointer call)
{
    XmTextVerifyPtr cbs = (XmTextVerifyPtr) call;
	if (!cbs->text->ptr)
        return;

    for (int i = 0; i < cbs->text->length; ++i)
    {
        char c = cbs->text->ptr[i];
        if (!isdigit(c) && (c != '+') && (c != '-'))
        {
            cbs->doit = False;
            XBell(XtDisplay(w), 50);
            return;
        }
    }
}

void unsigned_check_callback(Widget w, XtPointer, XtPointer call)
{
    XmTextVerifyPtr cbs = (XmTextVerifyPtr) call;
	if (!cbs->text->ptr)
        return;

    for (int i = 0; i < cbs->text->length; ++i)
    {
        if (!isdigit(cbs->text->ptr[i]))
        {
            cbs->doit = False;
            XBell(XtDisplay(w), 50);
            return;
        }
    }
}

void printable_check_callback(Widget w, XtPointer, XtPointer call)
{
    XmTextVerifyPtr cbs = (XmTextVerifyPtr) call;
	if (!cbs->text->ptr)
        return;

    for (int i = 0; i < cbs->text->length; ++i)
    {
        if (!isprint(cbs->text->ptr[i]) && !isspace(cbs->text->ptr[i]))
        {
            cbs->doit = False;
            XBell(XtDisplay(w), 50);
            return;
        }
    }
}
void check_integer(Widget text)
{
    XtAddCallback(text, XmNmodifyVerifyCallback,
                  (XtCallbackProc) integer_check_callback, (XtPointer) 0);
}

void check_unsigned(Widget text)
{
    XtAddCallback(text, XmNmodifyVerifyCallback,
                  (XtCallbackProc) unsigned_check_callback, (XtPointer) 0);
}

void check_printable(Widget text)
{
    XtAddCallback(text, XmNmodifyVerifyCallback,
                  (XtCallbackProc) printable_check_callback, (XtPointer) 0);
}


//
// Local Variables:
// c-file-style: "envision"
// End:
//

