////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 1998 by LTX,                 //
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
// Written by Mark Edel
//
//    This module follows programming conventions which I would prefer were
//    kept intact (at least as long as I am maintaining it).  Please see
//    main.c for the details.  -- Mark
//
// This file contains miscelaneous common utility functions, mostly
// convenience functions for programming in X/Motif, not specific to the
// pattern tool (it should eventually be made part of the other common
// tool-support routines).
//

#include <stdio.h>
#include <stdarg.h>
#include <X11/Xatom.h>
#include <Xm/Xm.h>
#include <Xm/Protocols.h>
#include <Xm/CascadeB.h>
#include <Xm/PushB.h>
#include <Xm/ToggleB.h>
#include <Xm/RowColumn.h>
#include <Xm/Separator.h>
#include <Xm/MessageB.h>
#include <Xm/SelectioB.h>
#include <Xm/DialogS.h>
#include <Xm/TextF.h>
#include <Xm/Text.h>
#include <Xm/Form.h>
#include <Xm/Label.h>
#include <Xm/ScrolledW.h>
#include <Xm/List.h>
#include <ev_motif_common.hxx>
#include <Xm/ScrollBar.h>
#include <Xm/AtomMgr.h>
#include <stdlib.h>
#include <X11/Xlib.h>
#include "pt.hxx"
#include "patTool.hxx" // 118642 02-01-2008 AE
#include "util.hxx"
#include "include/tr_typedefs.h"
#ifndef _motif_common_hxx_
#include <motif_common.hxx>
#endif

// Indicator for DialogContext::complete that return value should be
// transformed to the index of the cancel button.  Must not conflict
// with valid return values from dialog methods
const int CANCEL_BTN = -2;

// Hack for passing file and line in error macros
static char *ErrFileName = NULL;
static int ErrLineNum = 0;


static void btn0CB(Widget w, XtPointer clientData, XtPointer callData);
static void btn1CB(Widget w, XtPointer clientData, XtPointer callData);
static void btn2CB(Widget w, XtPointer clientData, XtPointer callData);
static void btn3CB(Widget w, XtPointer clientData, XtPointer callData);
static void btn4CB(Widget w, XtPointer clientData, XtPointer callData);
static void cancelCB(Widget w, XtPointer clientData, XtPointer callData);
static void SubsetCancelCB(Widget w, XtPointer clientData, XtPointer callData);
static void SubsetBtn0CB(Widget w, XtPointer clientData, XtPointer callData);


Boolean KeepChangedPatternDialog(); // 118642 02-01-2008 AE

// pattern selection and segment selection
static char *pattyName = NULL;
static int segNum = 0;

//
// Set up closeCB to be called when the user selects close from the
// window menu.  The close menu item usually activates f.kill which
// sends a WM_DELETE_WINDOW protocol request for the window.
//
void AddMotifCloseCallback(Widget shell, XtCallbackProc closeCB, void *arg)
{
    // deactivate the built in delete response of killing the application
    XtVaSetValues(shell, XmNdeleteResponse, XmDO_NOTHING, NULL);	// 32_to_64_porting

    // add a delete window protocol callback instead
    static Atom wmpAtom, dwAtom = 0;
    if (dwAtom == 0) {
      wmpAtom = XmInternAtom(XtDisplay(shell), (String)"WM_PROTOCOLS", TRUE);
      dwAtom = XmInternAtom(XtDisplay(shell), (String)"WM_DELETE_WINDOW", TRUE);
    }
    XmAddProtocolCallback(shell, wmpAtom, dwAtom, closeCB, arg);
}



//
// Create a menu or sub-menu
//
Widget CreateMenu(const Widget parent, const char *name, const char *label,
	const char mnemonic, Widget *cascadeBtn)
{
    Widget menu, cascade;
    XmString st1;

    menu = XmCreatePulldownMenu(parent, (String)name, NULL, 0);
    cascade = XtVaCreateWidget(name, xmCascadeButtonWidgetClass, parent,
			       XmNlabelString, st1=XmStringCreateSimple((char*)label),
    	    XmNsubMenuId, menu, NULL);		// 32_to_64_porting
    XmStringFree(st1);
    if (mnemonic != 0)
    	XtVaSetValues(cascade, XmNmnemonic, mnemonic, NULL);	// 32_to_64_porting
    XtManageChild(cascade);
    if (cascadeBtn != NULL)
    	*cascadeBtn = cascade;
    return menu;
}

//
// Create a menu item in menu "parent"
//
Widget CreateMenuItem(const Widget parent, const char *name,
	const char *label, const char mnemonic, const menuCallbackProc callback,
    	void *cbArg, XtArgVal userData)
{
    Widget button;
    XmString st1;

    button = XtVaCreateManagedWidget(name, xmPushButtonWidgetClass, parent,
    	    XmNlabelString, st1=XmStringCreateSimple((char *)label),
    	    XmNmnemonic, mnemonic, XmNuserData, userData, NULL);	// 32_to_64_porting
    XtAddCallback(button, XmNactivateCallback, (XtCallbackProc)callback, cbArg);
    XmStringFree(st1);
    return button;
}

//
// Add a toggle button item to an already established pull-down or pop-up
// menu, including mnemonics and callbacks.
//
Widget CreateMenuToggle(const Widget parent, const char *name,
	const char *label, const char mnemonic, const menuCallbackProc callback,
	void *cbArg, int set, XtArgVal userData)
{
    Widget button;
    XmString st1;

    button = XtVaCreateManagedWidget(name, xmToggleButtonWidgetClass, parent,
    	    XmNlabelString, st1=XmStringCreateSimple((char *)label),
    	    XmNmnemonic, mnemonic, XmNset, set, XmNuserData, userData, NULL);	// 32_to_64_porting
    XtAddCallback(button, XmNvalueChangedCallback, (XtCallbackProc)callback,
    	    cbArg);
    XmStringFree(st1);
    return button;
}

Widget CreateMenuSeparator(const Widget parent, const char *name)
{
    Widget button;

    button = XmCreateSeparator(parent, (String)name, NULL, 0);
    XtManageChild(button);
    return button;
}

//
// Raise a window to the top and give it the input focus.  Setting input focus
// is important on systems which use explict (rather than pointer) focus.
//
// The X alternatives XMapRaised, and XSetInputFocus both have problems.
// XMapRaised only gives the window the focus if it was initially not visible,
// and XSetInputFocus sets the input focus, but crashes if the window is not
// visible.
//
// This routine should also be used in the case where a dialog is popped up and
// subsequent calls to the dialog function use a flag, or the XtIsManaged, to
// decide whether to create a new instance of the dialog, because on slower
// systems, events can intervene while a dialog is still on its way up and its
// window is still invisible, causing a subtle crash potential if
// XSetInputFocus is used.
//
void RaiseShellWindow(Widget shell)
{
    RaiseWindow(XtDisplay(shell), XtWindow(shell));
}
void RaiseWindow(Display *display, Window w)
{
    XWindowAttributes winAttr;

    XGetWindowAttributes(display, w, &winAttr);
    if (winAttr.map_state == IsViewable)
    	XSetInputFocus(display, w, RevertToParent, CurrentTime);
    UnisonRaiseTool (display, w); //140398 replace XMapRaised
}

//
// ManageDialogCenteredOnPointer is used in place of XtManageChild for
// popping up a dialog to enable the dialog to be centered under the
// mouse pointer.  For users with their window managers set to pointer-focus,
// pointer-centered dialogs are almost essential, because without them, they
// can't simply begin typing or activating keyboard shortcuts, without first
// moving the pointer into the dialog.
//
void ManageDialogCenteredOnPointer(Widget dialogChild)
{

    // Temporarily set value of XmNmappedWhenManaged
    // to stop the dialog from popping up right away
    Widget shell = XtParent(dialogChild);
    XtVaSetValues(shell, XmNmappedWhenManaged, False, NULL);	// 32_to_64_porting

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
    XtVaSetValues(shell, XmNmappedWhenManaged, True, NULL);	// 32_to_64_porting
}





//
// In EnVision tools, pop-up dialogs must be abortable, since requests from the
// workspace can arrive at any time, including when a pop-up is displayed.  The
// dialog context supports a set of pop-up dialogs with cached information,
// and provides a handle with which the currently displayed pop-up can be found
// and aborted.
//
// Note, destroying (deleting) a DialogContext does not destroy the widgets.
// For now, that's left for the hierarchical destruction of the parent.
//
DialogContext::DialogContext(Widget parent)
{
    m_parent = parent;
    m_dialog = NULL;
    m_objDialog = NULL;
    m_fileDialog = NULL;
    m_doneFlag = True;
    m_promptedString = NULL;
    m_charlist = NULL;
    m_patSelDialog = NULL;
    m_mainSelForm = NULL;
    m_patSelText = NULL;
    m_dmsdFilterToggle = NULL;
    m_vlsiFilterToggle = NULL;
    m_segmentList = NULL;
    m_patternList = NULL;
    m_single_segment = FALSE;
    m_subsetList = NULL;
}

//
// Set the parent widget for dialogs from this DialogContext.  This should
// only be done once, and must be done (here, or by the constructor) for
// dialogs to function.  This alternative to the constructor is provided
// so that DialogContexts can be embedded in a structure which is assembled
// before the widget hierarchy is created.  Multiple calls to this are
// allowed (for the case where the original parent is known to be destroyed,
// and therefore the widgets managed by the dialog context), and will result
// in new dialog widgets being created, but it does not destroy the original
// dialog widgets, so take care not to leak server resources.
//
void DialogContext::SetParent(Widget parent)
{
    m_parent = parent;
    m_dialog = NULL;
    m_objDialog = NULL;
    m_fileDialog = NULL;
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
int DialogContext::QuestionDialog(const char *message, int nButtons, ...)
{
    va_list var;
    va_start(var, nButtons);
    return genericDialog(XmDIALOG_QUESTION, message, nButtons, var);
}
int DialogContext::InfoDialog(const char *message, int nButtons, ...)
{
    va_list var;
    va_start(var, nButtons);
    return genericDialog(XmDIALOG_INFORMATION, message, nButtons, var);
}
int DialogContext::MessageDialog(const char *message, int nButtons, ...)
{
    va_list var;
    va_start(var, nButtons);
    return genericDialog(XmDIALOG_MESSAGE, message, nButtons, var);
}
int DialogContext::WarningDialog(const char *message, int nButtons, ...)
{
    va_list var;
    va_start(var, nButtons);
    return genericDialog(XmDIALOG_WARNING, message, nButtons, var);
}
int DialogContext::PromptDialog(const char *message, char *promptedString,
	int nButtons, ...)
{
    va_list var;
    va_start(var, nButtons);
    return genericDialog(XmDIALOG_MESSAGE, message, nButtons, var,
	    promptedString);
}
int DialogContext::genericDialog(unsigned dialogType, const char *message,
	int nButtons, va_list var, char *promptedString)
{
    // Disallow nested calls
   if (!m_doneFlag) {
      return DIALOG_ABORT;
   }
   return genericNestableDialog(dialogType, message, nButtons, var, promptedString); // 118642 02-01-2008 AE
}

int DialogContext::genericNestableDialog(unsigned dialogType, const char *message,
	int nButtons, va_list var, char *promptedString)
{
    // Check for buttons in range
    if (nButtons < 1 || nButtons > MAX_DIALOG_BUTTONS) {
       return DIALOG_ABORT;
    }
    // If dialog has not yet been created, do so
    XmString s1;
    if (m_dialog == NULL) {
    	Widget shell = XmCreateDialogShell(m_parent, (String)"messageDialog", NULL, 0);
    	AddMotifCloseCallback(shell, cancelCB, this);
	m_dialog = XtVaCreateWidget("messageBox",
		xmMessageBoxWidgetClass, shell,
		XmNdialogTitle, s1=XmStringCreateSimple((char*)" "),
		XmNdialogStyle, XmDIALOG_FULL_APPLICATION_MODAL, NULL);		// 32_to_64_porting
	XmStringFree(s1);
	m_buttons[0] = XmMessageBoxGetChild(m_dialog, XmDIALOG_OK_BUTTON);
	XtAddCallback(m_dialog, XmNokCallback, btn0CB, this);
	XtAddCallback(m_dialog, XmNcancelCallback, cancelCB, this);
	m_buttons[1] = XtVaCreateManagedWidget("btn1",
		xmPushButtonWidgetClass, m_dialog, NULL);	// 32_to_64_porting
	XtAddCallback(m_buttons[1], XmNactivateCallback, btn1CB, this);
	m_buttons[2] = XtVaCreateManagedWidget("btn2",
		xmPushButtonWidgetClass, m_dialog, NULL);	// 32_to_64_porting
	XtAddCallback(m_buttons[2], XmNactivateCallback, btn2CB, this);
	m_buttons[3] = XtVaCreateManagedWidget("btn3",
		xmPushButtonWidgetClass, m_dialog, NULL);	// 32_to_64_porting
	XtAddCallback(m_buttons[3], XmNactivateCallback, btn3CB, this);
	m_buttons[4] = XtVaCreateManagedWidget("btn4",
		xmPushButtonWidgetClass, m_dialog, NULL);	// 32_to_64_porting
	XtAddCallback(m_buttons[4], XmNactivateCallback, btn4CB, this);
	XtUnmanageChild(XmMessageBoxGetChild(m_dialog, XmDIALOG_HELP_BUTTON));
	m_promptWidget = XtVaCreateManagedWidget("promptText",
		xmTextFieldWidgetClass, m_dialog,
		XmNmaxLength, DIALOG_MAX_PROMPT_LENGTH-1, NULL);	// 32_to_64_porting
    }

    // Set button names and manage requested buttons.
    Widget cancelBtn = XmMessageBoxGetChild(m_dialog, XmDIALOG_CANCEL_BUTTON);
    int b = 0;
    for (b=0; b<nButtons; b++) {
	Widget btn = b == nButtons-1 && nButtons != 1 ? cancelBtn: m_buttons[b];
	char *label = va_arg(var, char *);
	XtVaSetValues(btn, XmNlabelString,
		s1=XmStringCreateLtoR(label, XmSTRING_DEFAULT_CHARSET), NULL);	// 32_to_64_porting
	XmStringFree(s1);
	XtManageChild(btn);
    }
    m_cancelIndex = nButtons-1;

    // Unmanage unused buttons
    if (nButtons == 1)
	XtUnmanageChild(cancelBtn);
    for (b=Max(1, nButtons-1); b<MAX_DIALOG_BUTTONS-1; b++)
	XtUnmanageChild(m_buttons[b]);

    // Set dialog type and message
    char fmtMessage[DIALOG_MAX_MSG_LENGTH+1];
    vsprintf(fmtMessage, message, var);
    va_end(var);
    XtVaSetValues(m_dialog, XmNdialogType, dialogType, XmNmessageString,
	    s1=XmStringCreateLtoR(fmtMessage, XmSTRING_DEFAULT_CHARSET), NULL);		// 32_to_64_porting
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
	XmTextFieldSetString(m_promptWidget, (char*)"");
	XtManageChild(m_promptWidget);
	XtVaSetValues(m_dialog, XmNinitialFocus, m_promptWidget, NULL);		// 32_to_64_porting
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




// present a list of subset pin entries, and return the
// resulting header ID and the button state
int DialogContext::SubsetDialog( char_list *liststr,
				 bool isUSeq,  //SPR160444
				 int nButtons, 
				 ... )  // UDIG
{
  va_list var;
  va_start(var, nButtons );

  // Disallow nested calls, check for buttons in range
  if ( !m_doneFlag)
    return DIALOG_ABORT;

  // If dialog has not yet been created, do so
  XmString s1 = NULL;
  if ( m_subsetList == NULL)
    {
      Widget shell = XmCreateDialogShell(m_parent, (String)"subsetDialog", NULL, 0);
      AddMotifCloseCallback(shell, SubsetCancelCB, this);
      m_subsetList  = XtVaCreateWidget("selBox",
				     xmSelectionBoxWidgetClass, shell,
				     XmNdialogTitle, s1=XmStringCreateSimple((char*)" "),
				     XmNdialogStyle, XmDIALOG_FULL_APPLICATION_MODAL,
				     NULL);	// 32_to_64_porting
      XmStringFree(s1);
      XtAddCallback(m_subsetList, XmNokCallback, SubsetBtn0CB, this);
      XtVaCreateWidget("dummy", xmSeparatorWidgetClass, m_subsetList, NULL);	// 32_to_64_porting
      XtUnmanageChild(XmSelectionBoxGetChild(m_subsetList, XmDIALOG_APPLY_BUTTON));  //VG
      XtUnmanageChild(XmSelectionBoxGetChild(m_subsetList, XmDIALOG_HELP_BUTTON));
      XtUnmanageChild( XmSelectionBoxGetChild(m_subsetList, XmDIALOG_TEXT) );
      XtUnmanageChild(XmSelectionBoxGetChild(m_subsetList, XmDIALOG_SELECTION_LABEL));
      m_objPromptWidget = NULL;
    }

  Widget cancelBtn = XmSelectionBoxGetChild(m_subsetList, XmDIALOG_CANCEL_BUTTON);
  XtVaSetValues(cancelBtn, XmNlabelString, s1=XmStringCreateLtoR((char*)"Cancel", XmSTRING_DEFAULT_CHARSET), NULL);	// 32_to_64_porting
  XmStringFree(s1);
  XtManageChild(cancelBtn);
  Widget okBtn = XmSelectionBoxGetChild(m_subsetList, XmDIALOG_OK_BUTTON);
  XtVaSetValues(okBtn, XmNlabelString, s1=XmStringCreateLtoR((char*)"OK", XmSTRING_DEFAULT_CHARSET), NULL);	// 32_to_64_porting
  XmStringFree(s1);
  XtManageChild(okBtn);
  m_cancelIndex = -1;

  // Set dialog type and message
  char fmtMessage[DIALOG_MAX_MSG_LENGTH+1];
  sprintf(fmtMessage, "%s", (isUSeq) ? "Select USeq Pins" : "Select Subset Pins" );  //SPR160444 Set apropriate label
  XtVaSetValues(m_subsetList, XmNlistLabelString, s1=XmStringCreateLtoR(fmtMessage, XmSTRING_DEFAULT_CHARSET), NULL);	// 32_to_64_porting
  XmStringFree(s1);

  XtRemoveAllCallbacks(m_subsetList, XmNmapCallback);
  XtRemoveAllCallbacks(m_subsetList, XmNcancelCallback);
  XtAddCallback(m_subsetList, XmNcancelCallback, SubsetCancelCB, this);

  Widget listw = XmSelectionBoxGetChild(m_subsetList, XmDIALOG_LIST);  // fill the list with supplied strings
  if (listw && liststr && liststr->list_length() > 0 )
    {
      XmListDeleteAllItems ( listw );      // just clear it out, no items
      char_list_xt *Items = new char_list_xt ( liststr->list_length(), OBJECT_NAME_LENGTH );   // create str container
      int nn=0;
      for ( nn=0; nn<liststr->list_length(); nn++) Items->set_entry ( nn, liststr->get_entry (nn) );
      XmListAddItems ( listw, Items->create_string_table(),  liststr->list_length(), 0 );
      delete Items;                            // destroy transport data structures
      Items = NULL;
      XmListSelectPos( listw, 1, False);  // and select the 1st item as the default.
  }

  // Pop up the dialog
  ManageDialogCenteredOnPointer(m_subsetList);

  // Loop processing events until a selection is made, or the dialog is
  // aborted.
  m_doneFlag = False;
  while (!m_doneFlag)
    XtAppProcessEvent(XtWidgetToApplicationContext(m_subsetList), XtIMAll);

  // Since AbortDialog does nothing to force an exit of the modal event loop,
  // popping up a dialog after aborting can result in nested invocation, so
  // make sure that if there is an outer loop, it is properly terminated, and
  // does not receive the values from the inner call.
  int retVal = m_returnValue;

  m_returnValue = DIALOG_ABORT;

  // collect selected items from list and stuff the char_list with them.

  // Return the value from the button or abort callback.  If nButtons == 0,
  // return true or false, instead.
  return retVal;
}



//
// Cancel the dialog in this context currently in progress.  Use with caution
//
// Note that exit from the modal event loop may not happen until the next
// event processed.
//
void DialogContext::AbortDialog()
{
    m_doneFlag = True;
    m_returnValue = DIALOG_ABORT;
    if (m_promptedString != NULL)
	m_promptedString[0] = '\0';
    if (m_dialog != NULL && XtIsManaged(m_dialog)) // 145846 2013-03-28 MEM
    	XtUnmanageChild(m_dialog);
    if (m_objDialog != NULL && XtIsManaged(m_objDialog))// 145846 2013-03-28 MEM
    	XtUnmanageChild(m_objDialog);
    if (m_fileDialog != NULL && XtIsManaged(m_fileDialog))// 145846 2013-03-28 MEM
    	XtUnmanageChild(m_fileDialog);
    if (m_subsetList  != NULL)
    	XtUnmanageChild(m_subsetList);
}

//
// Common completion routine for generic (message, prompt) dialog button
// callbacks
//
void DialogContext::complete(int returnValue)
{
    // Request modal event loop to exit
    m_doneFlag = True;
    m_returnValue = returnValue == CANCEL_BTN ? m_cancelIndex : returnValue;
    if (m_promptedString != NULL) {
	char *string = XmTextFieldGetString(m_promptWidget);
	strcpy (m_promptedString, string);
        XtFree(string);
    }

    if(m_dialog && XtIsManaged(m_dialog))// 145846 2013-03-28 MEM
    {
      // Pop down the dialog
      XtUnmanageChild(m_dialog);
    }
}


//
// Dialog button callbacks
//
static void btn0CB(Widget, XtPointer clientData, XtPointer)
{
    ((DialogContext *)clientData)->complete(0);
}
static void btn1CB(Widget, XtPointer clientData, XtPointer)
{
    ((DialogContext *)clientData)->complete(1);
}
static void btn2CB(Widget, XtPointer clientData, XtPointer)
{
    ((DialogContext *)clientData)->complete(2);
}
static void btn3CB(Widget, XtPointer clientData, XtPointer)
{
    ((DialogContext *)clientData)->complete(3);
}
static void btn4CB(Widget, XtPointer clientData, XtPointer)
{
    ((DialogContext *)clientData)->complete(4);
}
static void cancelCB(Widget, XtPointer clientData, XtPointer)
{
    ((DialogContext *)clientData)->complete(CANCEL_BTN);
}


//
// Completion routine for subset dialog button callbacks
//
void DialogContext::subsetComplete( int returnValue )
{
  if (returnValue == -1)
    {
      m_returnValue = returnValue;
      m_doneFlag = True;
      XtUnmanageChild(m_subsetList);
      return;
    }

  m_returnValue = -1;
  // segment is the selected position in the segment list
  int *pos_list = NULL;
  int pos_count = 0;

  Widget mlist = XmSelectionBoxGetChild ( m_subsetList, XmDIALOG_LIST );
  int mem_alloc = XmListGetSelectedPos( mlist, &pos_list, &pos_count);
  if (mem_alloc) {
    m_returnValue = pos_list[0] - 1;
    XtFree((char*)pos_list);
  }

  // Request modal event loop to exit
  m_doneFlag = True;
  // Pop down the dialog
  XtUnmanageChild(m_subsetList);
}

static void SubsetCancelCB(Widget, XtPointer clientData, XtPointer)
{
  ((DialogContext *)clientData)->subsetComplete(-1);
}

static void SubsetBtn0CB(Widget, XtPointer clientData, XtPointer call_back)
{
    DialogContext *cntxt = (DialogContext*)clientData;
    XmListCallbackStruct *cbs = (XmListCallbackStruct*)call_back;
    char *selected_item = NULL;
   
  TR_DEBUG0 ( PATTERN_TOOL, BIT_12, 0, "SubsetBtn0CB() entry" );
  
  if (cntxt == NULL || cbs == NULL) {
    return;
  }
  
  // the user has clicked something in the subset list. We have to figure  
  // out which one was selected 
  if (!XmStringEmpty( cbs->item )) {
    XmStringGetLtoR( cbs->item, XmSTRING_DEFAULT_CHARSET, &selected_item );
  }
  
  if ( selected_item ) // got a name ...
    {
      TR_DEBUG1 ( PATTERN_TOOL, BIT_12, 0, "SubsetBtn0CB() selects the entry `%s`", selected_item );
      PatternEditor *ed = ThePatApp->GetPatternEditor();
      if ( ed )
	{
	  CapPatted *cpx = ed->GetDataPort( ed->GetLastFocus() ); 
	  PatternData *data = ed->GetData();
	  if ( data ) 
	    {
	      Selection *sel = data->GetSelection();
	      int fromVector = 0, toVector = 0;
	      TR_DEBUG1 ( PATTERN_TOOL, BIT_12, 0, "SubsetBtn0CB() selection type = %d", (int)sel->Type() );

	      if( sel->Type()==VECTOR_SELECTION          // service if vectors are selected
		  || sel->Type()==RECTANGULAR_SELECTION  // or a rectangular selection (assumed vectors)
		  || sel->Type() == NO_SELECTION || sel->Type() == CHARACTER_SELECTION ) // or no selection, service the current vector 155956
		{
		  if ( sel->Type() == NO_SELECTION || sel->Type() == CHARACTER_SELECTION ) // 155956 
		    {
		      int vc=0, fl=0, po=0;
		      PatDispGetCursorPos(ed->GetLastFocus(), &vc, &fl, &po); // what vector is the cursor on?
		      fromVector = vc; 
		      toVector = vc+1;
		    }
		  else // rect or vector
		    {
		      fromVector = sel->StartVector();
		      toVector = sel->EndVector();
		    }
		  TR_DEBUG3 ( PATTERN_TOOL, BIT_12, 0, "SubsetBtn0CB()   selected (%d) vectors %d..%d", (int)sel->Type(), fromVector, toVector );
		  
		  const HeaderDataArray *hda = ThePatApp->GetHeaderDataArray( ThePatApp->GetTargetDomain() );
		  if (hda)
		    {
		      HeaderData *hdr = hda->GetHeaderByName( selected_item );
		      if (hdr) 
			{
			  int shid = hdr->GetID();
			  TR_DEBUG1 ( PATTERN_TOOL, BIT_12, 0, "SubsetBtn0CB() new shid = %d", (int)shid );
			  
			  cpx->ClearTranslation(); ///< 153271 API for request of vector translation 
			    
			    int nn = 0;
			    int myshid = -1;
			    char *mywfref = NULL;
			    char *myvec = NULL;
			    for ( nn=0; nn<(toVector-fromVector); nn++ )  // count vectors, fill the tx buffer
			      {
				myshid = data->GetSignalHeaderID( nn+fromVector ); 
				mywfref = data->GetFieldString( nn+fromVector, PDFV_WFREF );
				myvec = data->GetFieldString( nn+fromVector, PDFV_VECTOR );
				
				TR_DEBUG5 ( PATTERN_TOOL, BIT_12, 0, "SubsetBtn0CB() AddTranslation ( vec=%d, shid=%d, %s, %s, toshid=%d)", 
					    nn+fromVector, myshid, EV_NS(mywfref), EV_NS(myvec), shid ); // 153271 
				
				cpx->AddTranslation ( nn+fromVector, myshid, EV_NS(mywfref), EV_NS(myvec), shid ); // 153271 
				delete []mywfref;
				delete []myvec;
			      }

			    cpx->RequestTranslation(); // 153271 API for request of vector translation  
			}
		    }
		}
	    }
	}
    }
  
  // clean 'er up
  if (selected_item) XtFree(selected_item);
  
  ((DialogContext *)clientData)->subsetComplete(0);
}


