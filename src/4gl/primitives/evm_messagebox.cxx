////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2002 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Author:      Mylene Marquez (MEM)
// Module:      evm_messagebox.cxx (EV_MessageBox.cxx)
// Created:     5 10, 2002
//
//    This module follows programming conventions which I would prefer were
//    kept intact (at least as long as I am maintaining it).
//
//    1) Variable names
//       * Global variables, including (static) module globals, begin with
//     a capital letter
//   * Member variables begin with m_
//   * Local variables begin with a lowercase letter
//   * Constants are all-caps
//
//    2) Function names
//   * Global functions and public member functions begin with a capital
//     letter
//   * module-local functions and private and protected member functions
//         begin with a lowercase letter
//
//    3) Comments
//       * Normal (//-style) comments apply to contiguous (no empty lines)
//     code or complete code block below them
//   * Floating comments (no-contiguous code) apply generally to more
//     than the first commented code section below them
//   * Extended comments (blank // comment lines before and after) apply
//     to entire routine or line groups until next extended comment
//
// Purpose:     This file contains the support for the LTX common message box
///////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ***********************************************
// C Includes

// Envision Includes
#include <ev_motif_common.hxx>
#include <evm_messagebox.hxx>

#ifndef MAXPATHLEN
#define MAXPATHLEN	1024
#endif

// IMPORT -- LOCAL LIBRARIES **************************************************

// Local Tool includes

// CONSTANT DECLARATION *******************************************************
// MODULE DATA STRUCTURES DECLARATIONS ****************************************
// GLOBAL DECLARATIONS ********************************************************
// Ev_Do_Show = 1 means show the message. 0 means don't show it
// int Ev_Do_Show = 1;

// MODULE DECLARATIONS ********************************************************

// PROTOTYPES *****************************************************************
Widget evm_mb_messageShell = NULL;
Widget evm_mb_messageBox = NULL;

static void promptMessageBoxCallback( Widget w, XtPointer client_data, XtPointer call_data)
{
    XmAnyCallbackStruct *acs = (XmAnyCallbackStruct*)call_data;

    if(client_data != NULL) {
        XtCallbackProc client_callback = (XtCallbackProc)client_data;
        (*client_callback)(w, client_data, call_data);
    }
    XtUnmanageChild(evm_mb_messageBox);
    XtDestroyWidget(evm_mb_messageBox);
    XtDestroyWidget(evm_mb_messageShell);
    evm_mb_messageShell = NULL;
    evm_mb_messageBox = NULL;
}


/*
 * FUNCTION:    EV_MessageBox
 * PURPOSE:     Displays the message
 */
void EV_MessageBox(Widget parent,
                   EV_MESSAGE_TYPE mb_type,
                   EV_MESSAGE_STYLE mb_style,
                   const char *mb_title,
                   const char *mb_message,
                   XtCallbackProc ok_yes_callback,    // send to the ok and yes buttons
                   XtCallbackProc cancel_no_callback) // send to the cancel and yes button
{
    Cardinal          ac     = 0;
    Arg               args[256];
    const char              *title    = "Error";                           // default window title
    XmString          msgString = NULL;
    const char              *message = "No message string is available.";
    XmString          no = NULL;
    XmString          yes = NULL;

    if(mb_type == EV_MB_DONT_SHOW){
        return ; // user doesn't want us to show this error as it
                 // is probably a duplicate of the error tool
    }
    if(evm_mb_messageBox) {
        return;
    }
    // set up the title and message. Use defaults if necessary
    if(mb_title) {
        title = (char*)mb_title;
    }
    if(mb_message != NULL) {
        message = (char*)mb_message;   // default message
    }

    // create the dialog box shell
    ac = 0;
    XtSetArg(args[ac], XmNtitle, title); ac++;
    XtSetArg(args[ac], XmNwidth, 499); ac++;
    XtSetArg(args[ac], XmNheight, 130); ac++;
    evm_mb_messageShell = XtCreatePopupShell("messageShell",
                                      xmDialogShellWidgetClass,
                                      parent,
                                      args,
                                      ac);

    // standard setup kinds of things
    ac = 0;
    XtSetArg(args[ac], XmNdialogStyle, XmDIALOG_APPLICATION_MODAL); ac++;
    XtSetArg(args[ac], XmNsensitive, True); ac++;
    XtSetArg(args[ac], XmNdialogType, mb_type); ac++;
    XtSetArg(args[ac], XmNdefaultPosition, True); ac++;
    XtSetArg(args[ac], XmNmarginWidth, 10); ac++;
    XtSetArg(args[ac], XmNresizePolicy, XmRESIZE_GROW); ac++;
    XtSetArg(args[ac], XmNx, 0); ac++;
    XtSetArg(args[ac], XmNy, 0); ac++;
 //   XtSetArg(args[ac], XmNwidth, 499); ac++;
 //   XtSetArg(args[ac], XmNheight, 130); ac++;
    XtSetArg(args[ac], XmNdefaultButtonType, XmDIALOG_OK_BUTTON); ac++;


    // configure what the button labels say
    if(mb_style == EV_MB_YES_NO_STYLE) {
        no = XmStringCreate( (char *)"No", XmSTRING_DEFAULT_CHARSET );
        yes = XmStringCreate((char *)"Yes", XmSTRING_DEFAULT_CHARSET);
        XtSetArg(args[ac], XmNcancelLabelString, no); ac++;
        XtSetArg(args[ac], XmNokLabelString, yes); ac++;
    }

    evm_mb_messageBox = XmCreateMessageBox(evm_mb_messageShell,
                                    (String)"messageBox",
                                    args,
                                    ac);

    XtUnmanageChild(XmMessageBoxGetChild(evm_mb_messageBox, XmDIALOG_HELP_BUTTON));

    if(mb_style == EV_MB_OK_STYLE) {
        XtUnmanageChild(XmMessageBoxGetChild(evm_mb_messageBox, XmDIALOG_CANCEL_BUTTON));
    }

    // change to a XmStringLtoR kind of thing so that we can count newlines etc.
    // to fake out our text wrapping.
    msgString = XmStringCreateLtoR((char *)message, XmSTRING_DEFAULT_CHARSET);

    // promptMessageBoxCallback calls the included callback prior to destroying
    // the message box shell and box.
    XtAddCallback(evm_mb_messageBox, XmNokCallback, promptMessageBoxCallback,
                  (XtPointer)ok_yes_callback);
    XtAddCallback(evm_mb_messageBox, XmNcancelCallback, promptMessageBoxCallback,
                  (XtPointer)cancel_no_callback);

    XtVaSetValues(evm_mb_messageBox, XmNmessageString, msgString, NULL );
    XtManageChild(evm_mb_messageBox);
    if(no != NULL) {
        XmStringFree(no);
    }
    if(yes != NULL) {
        XmStringFree(yes);
    }
    if(msgString) {
        XmStringFree(msgString);
    }
}




//
// Set up closeCB to be called when the user selects close from the
// window menu.  The close menu item usually activates f.kill which
// sends a WM_DELETE_WINDOW protocol request for the window.
//
static void AddMotifCloseCallback(Widget shell, XtCallbackProc closeCB, void *arg)
{

    // deactivate the built in delete response of killing the application
    XtVaSetValues(shell, XmNdeleteResponse, XmDO_NOTHING, NULL);

    // add a delete window protocol callback instead
    static Atom wmpAtom, dwAtom = 0;
    if (dwAtom == 0) {
    	wmpAtom = XmInternAtom(XtDisplay(shell), (String)"WM_PROTOCOLS", TRUE);
    	dwAtom = XmInternAtom(XtDisplay(shell), (String)"WM_DELETE_WINDOW", TRUE);
    }
    XmAddProtocolCallback(shell, wmpAtom, dwAtom, closeCB, arg);
}

//
// ManageDialogCenteredOnPointer is used in place of XtManageChild for
// popping up a dialog to enable the dialog to be centered under the
// mouse pointer.  For users with their window managers set to pointer-focus,
// pointer-centered dialogs are almost essential, because without them, they
// can't simply begin typing or activating keyboard shortcuts, without first
// moving the pointer into the dialog.
//
static void ManageDialogCenteredOnPointer(Widget dialogChild)
{

    // Temporarily set value of XmNmappedWhenManaged
    // to stop the dialog from popping up right away
    Widget shell = XtParent(dialogChild);
    XtVaSetValues(shell, XmNmappedWhenManaged, False, NULL);

    // Manage the dialog
    XtManageChild(dialogChild);

    // Get the pointer position (x, y)
    Window root, child;
    int x, y, winX, winY;
    unsigned int mask;
    XQueryPointer(XtDisplay(shell), XtWindow(shell), &root, &child,
	    &x, &y, &winX, &winY, &mask);

    // Translate the pointer position (x, y) into a position for the new
    // window that will place the pointer at its center
    unsigned int width, height, borderWidth, depth;
    XGetGeometry(XtDisplay(shell), XtWindow(shell), &root, &winX, &winY,
    	    &width, &height, &borderWidth, &depth);
    width += 2 * borderWidth;
    height += 2 * borderWidth;
    x -= width/2;
    y -= height/2;

    // Ensure that the dialog remains on screen
    int maxX = XtScreen(shell)->width - width;
    int maxY = XtScreen(shell)->height - height;
    if (x < 0) x = 0;
    if (x > maxX) x = maxX;
    if (y < 0) y = 0;
    if (y > maxY) y = maxY;

    // Set desired window position in the DialogShell
    XtVaSetValues(shell, XmNx, x, XmNy, y, NULL);

    // Map the widget
    XtMapWidget(shell);

    // Restore the value of XmNmappedWhenManaged
    XtVaSetValues(shell, XmNmappedWhenManaged, True, NULL);
}

//
// Dialog button callbacks
//
static void btn0CB(Widget, XtPointer clientData, XtPointer)
{
    ((EV_DialogContext *)clientData)->complete(0);
}
static void btn1CB(Widget, XtPointer clientData, XtPointer)
{
    ((EV_DialogContext *)clientData)->complete(1);
}
static void btn2CB(Widget, XtPointer clientData, XtPointer)
{
    ((EV_DialogContext *)clientData)->complete(2);
}
static void btn3CB(Widget, XtPointer clientData, XtPointer)
{
    ((EV_DialogContext *)clientData)->complete(3);
}
static void btn4CB(Widget, XtPointer clientData, XtPointer)
{
    ((EV_DialogContext *)clientData)->complete(4);
}
static void cancelCB(Widget, XtPointer clientData, XtPointer)
{
    ((EV_DialogContext *)clientData)->complete(EVM_CANCEL_BTN);
}

//
// In EnVision tools, pop-up dialogs must be abortable, since requests from the
// workspace can arrive at any time, including when a pop-up is displayed.  The
// dialog context supports a set of pop-up dialogs with cached information,
// and provides a handle with which the currently displayed pop-up can be found
// and aborted.
//
// Note, destroying (deleting) a EV_DialogContext does not destroy the widgets.
// For now, that's left for the hierarchical destruction of the parent.
//
EV_DialogContext::EV_DialogContext(Widget parent)
{
    m_parent = parent;
    m_dialog = NULL;
    m_objDialog = NULL;
    m_fileDialog = NULL;
    m_promptedString = NULL;
    m_objPromptWidget = NULL;
    m_filePromptWidget = NULL;
    m_promptWidget = NULL;
    m_doneFlag = True;
    m_returnValue = 0;
    m_cancelIndex = 0;
    m_charlist = NULL;
    int ii = 0;
    for ( ii=0; ii< EVM_MAX_DIALOG_BUTTONS - 1; ii++ )
      {
        m_buttons[ii] = NULL;
	m_objBtns[ii] = NULL;
      }
}

EV_DialogContext::~EV_DialogContext()
{
  if ( m_charlist ) delete m_charlist;
  m_charlist = NULL;
  m_doneFlag = True;
  m_returnValue = 0;
  m_cancelIndex = 0;

  m_parent = NULL;
  m_dialog = NULL;
  m_objDialog = NULL;
  m_fileDialog = NULL;
  m_promptedString = NULL;
  m_objPromptWidget = NULL;
  m_filePromptWidget = NULL;
  m_promptWidget = NULL;
  int ii = 0;
  for ( ii=0; ii< EVM_MAX_DIALOG_BUTTONS - 1; ii++ )
    {
      m_buttons[ii] = NULL;
      m_objBtns[ii] = NULL;
    }
}

//
// The functions QuestionDialog, ErrorDialog, InfoDialog, MessageDialog, and
// WarningDialog pop-up the various types of Motif popup message dialogs, to
// display a message composed with optional printf-style arguments.
// PromptDialog includes in the dialog a field where the user may enter a
// text string, and writes the string into the (caller allocated) string
// "promptedString".  "nButtons" is the number of buttons (and the number of
// arguments to read as button names).  The variable arguments are the button
// names, followed by the printf arguments.  First button must be default,
// bound to return, last button must be "Cancel" or "Dismiss", bound to
// escape.  From one to six buttons are allowed.  Returns the number of the
// button pushed (zero based), or -1 for abort.  Only one dialog per-context
// may operate at a time.
//
// Modal dialogs are a can of worms, because they execute a local event-
// processing loop, and code may execute between the call and return.  This
// sets XmDIALOG_FULL_APPLICATION_MODAL, to minimize GUI events being
// processed, but applications, like EnVision tools, will still recieve input
// during the call.  The Abort call is intended to be used in situations
// where one of these intervening calls wants to back out any dialog-using
// thread in progress.  Callers must be aware of the possible processing
// that can happen between call and return, and not depend on data that may
// change.  Callers who use Abort and recieve the DIALOG_ABORT return
// value from a dialog should return PROMPTLY to the main event loop and
// expect something drastic to have happened.
//
int EV_DialogContext::QuestionDialog(const char *message, int nButtons, ...)
{
    va_list var;
    va_start(var, nButtons);
    return genericDialog(XmDIALOG_QUESTION, message, nButtons, var);
}
int EV_DialogContext::WarningDialog(const char *message, int nButtons, ...)
{
    va_list var;
    va_start(var, nButtons);
    return genericDialog(XmDIALOG_WARNING, message, nButtons, var);
}
int EV_DialogContext::ErrorDialog(const char *message, int nButtons, ...)
{
    va_list var;
    va_start(var, nButtons);
    return genericDialog(XmDIALOG_ERROR, message, nButtons, var);
}

int EV_DialogContext::genericDialog(unsigned dialogType, const char *message,
	int nButtons, va_list var, char *promptedString)
{
    // Disallow nested calls, check for buttons in range
    if (nButtons < 1 || nButtons >= EVM_MAX_DIALOG_BUTTONS || !m_doneFlag)
	return DIALOG_ABORT;

    if ( dialogType == XmDIALOG_WARNING || dialogType == XmDIALOG_ERROR )
      { // ring bell
	XBell(XtDisplay(m_parent), 0);
      }

    // If dialog has not yet been created, do so
    XmString s1;
    if (m_dialog == NULL) {
    	Widget shell = XmCreateDialogShell(m_parent, (String)"messageDialog", NULL, 0);
    	AddMotifCloseCallback(shell, cancelCB, this);
	m_dialog = XtVaCreateWidget("messageBox",
		xmMessageBoxWidgetClass, shell,
		XmNdialogTitle, s1=XmStringCreateSimple((char *)" "),
		XmNdialogStyle, XmDIALOG_FULL_APPLICATION_MODAL, NULL);
	XmStringFree(s1);
	m_buttons[0] = XmMessageBoxGetChild(m_dialog, XmDIALOG_OK_BUTTON);

	XtAddCallback(m_dialog, XmNokCallback, btn0CB, this);
	XtAddCallback(m_dialog, XmNcancelCallback, cancelCB, this);
	m_buttons[1] = XtVaCreateManagedWidget("btn1",
		xmPushButtonWidgetClass, m_dialog, NULL);
	XtAddCallback(m_buttons[1], XmNactivateCallback, btn1CB, this);
	m_buttons[2] = XtVaCreateManagedWidget("btn2",
		xmPushButtonWidgetClass, m_dialog, NULL);
	XtAddCallback(m_buttons[2], XmNactivateCallback, btn2CB, this);
	m_buttons[3] = XtVaCreateManagedWidget("btn3",
		xmPushButtonWidgetClass, m_dialog, NULL);
	XtAddCallback(m_buttons[3], XmNactivateCallback, btn3CB, this);
	m_buttons[4] = XtVaCreateManagedWidget("btn4",
		xmPushButtonWidgetClass, m_dialog, NULL);
	XtAddCallback(m_buttons[4], XmNactivateCallback, btn4CB, this);
	XtUnmanageChild(XmMessageBoxGetChild(m_dialog, XmDIALOG_HELP_BUTTON));
	m_promptWidget = XtVaCreateManagedWidget("promptText",
		xmTextFieldWidgetClass, m_dialog,
		XmNmaxLength, EVM_DIALOG_MAX_PROMPT_LENGTH-1, NULL);
    }

    // Set button names and manage requested buttons.
    Widget cancelBtn = XmMessageBoxGetChild(m_dialog, XmDIALOG_CANCEL_BUTTON);
    int b = 0;
    for (b=0; b<nButtons; b++) {
	Widget btn = b == nButtons-1 && nButtons != 1 ? cancelBtn: m_buttons[b];
	char *label = va_arg(var, char *);
	XtVaSetValues(btn, XmNlabelString,
		s1=XmStringCreateLtoR(label, XmSTRING_DEFAULT_CHARSET), NULL);
	XmStringFree(s1);
	XtManageChild(btn);
    }
    m_cancelIndex = nButtons-1;

    // Unmanage unused buttons
    if (nButtons == 1)
	XtUnmanageChild(cancelBtn);
    for (b=(1 >= nButtons-1 ? 1 : nButtons-1); b<EVM_MAX_DIALOG_BUTTONS-1; b++)
	XtUnmanageChild(m_buttons[b]);

    // Set dialog type and message
    char fmtMessage[EVM_DIALOG_MAX_MSG_LENGTH+1];
    vsprintf(fmtMessage, message, var);
    va_end(var);
    XtVaSetValues(m_dialog, XmNdialogType, dialogType, XmNmessageString,
	    s1=XmStringCreateLtoR(fmtMessage, XmSTRING_DEFAULT_CHARSET), NULL);
    XmStringFree(s1);

    // For prompt dialogs, manage the text input field and clear it, and pass
    // the string to be set on to the button press routine.  Motif is quite
    // resistant to giving the text area in the prompt dialog initial focus.
    // To do it, we need to temporarily revoke default button status for the
    // first button in the dialog.  Motif automatically restores this status
    // once the dialog is up (for reasons unknown).  If it stops doing this
    // at some future time, the default-button can be restored via a focus
    // callback for the m_promptWidget text field as is done in NEdit.
    m_promptedString = promptedString;
    if (promptedString != NULL) {
	XmTextFieldSetString(m_promptWidget, (char *)"");
	XtManageChild(m_promptWidget);
	XtVaSetValues(m_dialog, XmNinitialFocus, m_promptWidget, NULL);
	XmProcessTraversal(m_promptWidget, XmTRAVERSE_CURRENT);
    } else
	XtUnmanageChild(m_promptWidget);

    // Pop up the dialog
    ManageDialogCenteredOnPointer(m_dialog);

    // Loop processing events until a selection is made, or the dialog is
    // aborted.
    m_doneFlag = False;
    while (!m_doneFlag)
	XtAppProcessEvent(XtWidgetToApplicationContext(m_dialog), XtIMAll);

    // Since AbortDialog does nothing to force an exit of the modal event loop,
    // popping up a dialog after aborting can result in nested invocation, so
    // make sure that if there is an outer loop, it is properly terminated, and
    // does not receive the values from the inner call.
    int retVal = m_returnValue;
    m_promptedString = NULL;
    m_returnValue = DIALOG_ABORT;

    // Return the value from the button or abort callback
    return retVal;
}


//
// Common completion routine for generic (message, prompt) dialog button
// callbacks
//
void EV_DialogContext::complete(int returnValue)
{
    // Request modal event loop to exit
    m_doneFlag = True;
    m_returnValue = returnValue == EVM_CANCEL_BTN ? m_cancelIndex : returnValue;
    if (m_promptedString != NULL) {
	char *string = XmTextFieldGetString(m_promptWidget);
	strcpy (m_promptedString, string);
        XtFree(string);
    }

    // Pop down the dialog
    XtUnmanageChild(m_dialog);
}
