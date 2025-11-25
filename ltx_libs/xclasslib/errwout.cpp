//
// Revision History
// ~~~~~~~~~~~~~~~~
//  99-09-22    jhj     LTXun06494: The event loops in questionError() and
//                        issueError() interfere with X-Runner and QA Partner
//                        in that they only dispatch some X events.  Replaced
//                        them with a more traditional event loop that does not
//                        cause led to crash and does not interfere with
//                        X-Runner and QA Partner.
//  97-07-08    sgorin  SPR 10598: The event loops in questionError() and
//                      issueError() now dispatch only expose and structure
//                      events to all windows, because led crashed when it
//                      dispatched focus events.  Also, a question mark cursor
//                      is displayed in the application window, while the box
//                      name of is up, in order to indicate the modal state.
//                      Changed buttonCallback() to button_callback() nad made
//                      it a friend function to compile cleanly on Apollo and
//                      avoid name conflicts.
//  96-05-06    lembo   Changed XmStringCreateSimple to XmStringCreateLtoR in
//                      issueError, (XtIsShell), so newlines can be included
//                      in the message text.
// 09-Feb-96    dano    SPR 8200, 8037 - Unmanage last popup before posting
//                      modal dialogue.
// 06-Jan-96    dano    Changed XmStringCreateSimple to XmStringCreateLtoR in
//                      questionError so that we can have newlines in the text.
// 23-May-94    alb     fixed gnu warning in issueError
// 11-15-93    alski    Made issueError use the proper icon in the message box to
//                      display the error.
//

#include <X11/cursorfont.h>
#include <Xm/Xm.h>
#include <Xm/Text.h>
#include <Xm/TextF.h>
#include <Xm/Label.h>
#include <Xm/LabelG.h>
#include <Xm/MessageB.h>
#include <Xm/MwmUtil.h>

#include "include/errwout.hxx"
#include "include/errfout.hxx"
#include "include/xmisc.hxx"

static Cursor cursor;

static void set_cursor(Widget w);
static void unset_cursor(Widget w);

void dummy_callback (Widget w, XtPointer client_data, XtPointer call_data)
{
}

Widget ErrorWidgetOutput::lastManagedPopup = NULL;

 ErrorWidgetOutput::ErrorWidgetOutput (VOID)
{
    w = NULL;
}

 ErrorWidgetOutput::ErrorWidgetOutput (Widget wMyWidget)
{
    w = wMyWidget;
}

 ErrorWidgetOutput::~ErrorWidgetOutput ()
{
}


const char *ErrorWidgetOutput::questionError(const char *szAppName,
                                        WORD wErrorType, const char *szMsg,
                                        const char *szOption1, const char *szOption2,
                                        const char *szOption3,
                                        const char *szDefaultOption) const
{
    XmString        xmsLabel;
    XmString        xmsMsg;
    Widget          wShell = w, wDialog;
    Cardinal        cDefaultButton = XmDIALOG_OK_BUTTON;
    TEXT            szFullMsg [MAX_MESSAGE_LEN];
    char            *szResult = NULL;

    // Make sure the widget is valid. If not output to stdout.
    if (w == NULL)
        {
            ErrorFileOutput    eoFile (stderr);

            return (eoFile.questionError (szAppName, wErrorType, szMsg,
                                          szOption1, szOption2, szOption3,
                                          szDefaultOption));

        }

    // Get the shell.
    while (!XtIsShell (wShell))
        {
            wShell = XtParent (wShell);
        }

    // Print the message
    sprintf (szFullMsg, "%s%s%s", errorText (wErrorType),
             wErrorType != ERR_INFO ? ": " : "",
             szMsg);

    // Create the strings.
    xmsMsg = XmStringCreateLtoR(szFullMsg, XmFONTLIST_DEFAULT_TAG);

    // Figure out the true default button.
    if (szDefaultOption == szOption1 || szDefaultOption == NULL)
        {
                cDefaultButton = XmDIALOG_OK_BUTTON;
        }
    else if (szDefaultOption == szOption2)
        {
                cDefaultButton = XmDIALOG_CANCEL_BUTTON;
        }
    else if (szDefaultOption == szOption3)
        {
                cDefaultButton = XmDIALOG_HELP_BUTTON;
        }

    // Create the information popup dialog.
    wDialog = XmCreateQuestionDialog (wShell, (char *) "Question", NULL, 0);
    XtVaSetValues (wDialog,
                   XmNdialogStyle, XmDIALOG_FULL_APPLICATION_MODAL,
                   XmNmessageString, xmsMsg,
                   XmNdefaultButtonType, cDefaultButton,
                   NULL);

    // Disable the close action of the widget.  The user must explicitly 
    // answer the question
    XtVaSetValues(XtParent(wDialog), XmNmwmFunctions, MWM_FUNC_ALL | MWM_FUNC_CLOSE, NULL);

    // Set the title.
    XtVaSetValues (XtParent (wDialog), XmNtitle, szAppName, NULL);

    // Free the strings.
    XmStringFree (xmsMsg);

    // Raise wShell's window.  Since led can come up unmapped and in
    // IconicState, the initial state needs to be first set to NormalState.
    XtVaSetValues(wShell, XmNinitialState, NormalState, NULL);  
    raise_widget_window(wShell);

    // Pop up the dialog.
    XtManageChild (wDialog);

    // Setup the buttons.
    if (szOption1 == NULL)
        {
            XtUnmanageChild (XmMessageBoxGetChild (wDialog,
                                                   XmDIALOG_OK_BUTTON));
        }
    else
        {
            xmsLabel = XmStringCreateSimple ((char *)szOption1);
            XtVaSetValues (XmMessageBoxGetChild (wDialog,
                                                 XmDIALOG_OK_BUTTON),
                           XmNlabelString, xmsLabel,
                           NULL);
            XmStringFree (xmsLabel);
            XtManageChild (XmMessageBoxGetChild (wDialog,
                                                 XmDIALOG_OK_BUTTON));
        }

    if (szOption2 == NULL)
        {
            XtUnmanageChild (XmMessageBoxGetChild (wDialog,
                                                   XmDIALOG_CANCEL_BUTTON));
        }
    else
        {
            xmsLabel = XmStringCreateSimple ((char *)szOption2);
            XtVaSetValues (XmMessageBoxGetChild (wDialog,
                                                 XmDIALOG_CANCEL_BUTTON),
                           XmNlabelString, xmsLabel,
                           NULL);
            XmStringFree (xmsLabel);
            XtManageChild (XmMessageBoxGetChild (wDialog,
                                                 XmDIALOG_CANCEL_BUTTON));
        }
    if (szOption3 == NULL)
        {
            XtUnmanageChild (XmMessageBoxGetChild (wDialog,
                                                   XmDIALOG_HELP_BUTTON));
        }
    else
        {
            xmsLabel = XmStringCreateSimple ((char *)szOption3);
            XtVaSetValues (XmMessageBoxGetChild (wDialog,
                                                 XmDIALOG_HELP_BUTTON),
                           XmNlabelString, xmsLabel,
                           NULL);
            XmStringFree (xmsLabel);
            XtManageChild (XmMessageBoxGetChild (wDialog,
                                                 XmDIALOG_HELP_BUTTON));
        }

    // Add the callbacks.
    XtAddCallback (wDialog, XmNokCallback, (XtCallbackProc) button_callback,
                   (XtPointer) NULL);
    XtAddCallback (wDialog, XmNcancelCallback,
                   (XtCallbackProc) button_callback, (XtPointer) NULL);
    XtAddCallback (wDialog, XmNhelpCallback, (XtCallbackProc) button_callback,
                   (XtPointer) NULL);

    // Go into the event loop looking for the response.

    // If managed popup is around, the modal dialog created here fights with
    // it and can lock up the X server on the display node.  We save the last
    // managed popup widget and check here to see if it is still managed.  If
    // so, get rid of it!

    if (lastManagedPopup && XtIsWidget(lastManagedPopup) &&
        XtIsManaged(lastManagedPopup))
        XtUnmanageChild(lastManagedPopup);

    set_cursor(wShell);
    XtAppContext appc = XtWidgetToApplicationContext(wDialog);
    XEvent event;
    while (szResult == NULL)
        {
        XtAppNextEvent (appc, &event);
        XtDispatchEvent (&event);
        XtVaGetValues (wDialog, XmNuserData, &szResult, NULL);
        }

    // Clean up.
    XtUnmanageChild (wDialog);
    unset_cursor(wShell);
    XSync (XtDisplay (wDialog), 0);
    XmUpdateDisplay (wDialog);

    // Find out which was selected.
    if (strcmp (szResult, szOption1) == 0)
        {
            XtFree (szResult);
            szResult = const_cast<char*>(szOption1);
        }
    else if (strcmp (szResult, szOption2) == 0)
        {
            XtFree (szResult);
            szResult = const_cast<char*>(szOption2);
        }
    else if (strcmp (szResult, szOption3) == 0)
        {
            XtFree (szResult);
            szResult = const_cast<char*>(szOption3);
        }

    // Get rid of the dialog box.
    XtDestroyWidget (wDialog);

    return (szResult);
}

VOID button_callback (Widget w, XtPointer, XmAnyCallbackStruct *cbs)
{
    
    XmString     xmsLabel;
    TEXT        *szResult;

    switch (cbs->reason)
        {
            case XmCR_OK:
                XtVaGetValues (XmMessageBoxGetChild (w, XmDIALOG_OK_BUTTON),
                               XmNlabelString, &xmsLabel, NULL);
                break;
            case XmCR_CANCEL:
                XtVaGetValues (XmMessageBoxGetChild (w, XmDIALOG_CANCEL_BUTTON),
                               XmNlabelString, &xmsLabel, NULL);
                break;
            case XmCR_HELP:
                XtVaGetValues (XmMessageBoxGetChild (w, XmDIALOG_HELP_BUTTON),
                               XmNlabelString, &xmsLabel, NULL);
                break;
        }

    XmStringGetLtoR (xmsLabel, XmSTRING_DEFAULT_CHARSET, &szResult);
    XtVaSetValues (w, XmNuserData, szResult, NULL);
    XmStringFree(xmsLabel);
}

VOID ErrorWidgetOutput::issueError(const char *szAppName, WORD wErrorType,
                                    TEXT *szMsg) const
{
    // Check the widget types.
    if (w == NULL)
        {
            ErrorFileOutput    eoFile (stderr);

            eoFile.issueError (szAppName, wErrorType, szMsg);
        }
    else if (XmIsLabel (w) || XmIsLabelGadget (w))
        {
            XmString    xmsMsg;
            TEXT        szFullMsg [MAX_MESSAGE_LEN];

            // Form the full message.
            sprintf (szFullMsg, "%s%s%s", errorText (wErrorType),
                     (wErrorType != ERR_INFO) ? ": " : "", szMsg);

            // Create the message.
            xmsMsg = XmStringCreateSimple (szFullMsg);

            // Set the label to the message.
            XtVaSetValues (w, XmNlabelString, xmsMsg, NULL);

            // Free the string.
            XmStringFree (xmsMsg);
        }
    else if (XmIsText (w))
        {
            TEXT szFullMsg [MAX_MESSAGE_LEN];

            // Form the full message.
            sprintf (szFullMsg, "%s%s%s", errorText (wErrorType),
                     (wErrorType != ERR_INFO) ? ": " : "", szMsg);

            // Insert the text at the bottom.
            XmTextInsert (w, XmTextGetLastPosition (w), szFullMsg);

            // Show the message.
            XmTextShowPosition (w, XmTextGetLastPosition (w));
        }
    else if (XmIsTextField (w))
        {
            TEXT szFullMsg [MAX_MESSAGE_LEN];

            // Form the message.
            sprintf (szFullMsg, "%s%s%s", errorText (wErrorType),
                     (wErrorType != ERR_INFO) ? ": " : "", szMsg);

            // Strip a new line!
            if (*(szFullMsg + strlen (szFullMsg) - 1) == '\n')
                { // gnu wants ascii 0, not NULL
                    *(szFullMsg + strlen (szFullMsg) - 1) = '\0';
                }

            // Set the text field to the message.
            XmTextFieldSetString (w, szFullMsg);
        }
    else if (XtIsShell (w))
        {
            XmString         xmsMsg;
            TEXT             szTitle [MAX_MESSAGE_LEN];
            Widget             wDialog;
            TEXT            *szResult = NULL;
            unsigned char    ucIcon = XmDIALOG_ERROR;

            // Create the strings.
            xmsMsg = XmStringCreateLtoR(szMsg, XmFONTLIST_DEFAULT_TAG);

            // Create the information popup dialog.
            wDialog = XmCreateInformationDialog (w, errorText (wErrorType),
                                                 NULL, 0);

            // Get the icon type.
            switch (wErrorType)
                {
                    case ERR_INFO:    ucIcon = XmDIALOG_INFORMATION; break;
                    case ERR_WARNING: ucIcon = XmDIALOG_WARNING;     break;
                    case ERR_FATAL:
                    case ERR_ERROR:   ucIcon = XmDIALOG_ERROR;       break;
                }

            // Create the dialog.
            XtVaSetValues (wDialog,
                           XmNdialogStyle, XmDIALOG_FULL_APPLICATION_MODAL,
                           XmNmessageString, xmsMsg,
                           XmNdialogType, ucIcon,
                           NULL);
            XtUnmanageChild (XmMessageBoxGetChild (wDialog,
                                                   XmDIALOG_HELP_BUTTON));
            XtUnmanageChild (XmMessageBoxGetChild (wDialog,
                                                   XmDIALOG_CANCEL_BUTTON));

            // Add the callback.
            XtAddCallback (wDialog, XmNokCallback,
                           (XtCallbackProc) button_callback, (XtPointer) NULL);
			
        // Disable the close action of the widget.  The user must explicitly 
        // acknowledge the error
        XtVaSetValues(XtParent(wDialog), XmNmwmFunctions, MWM_FUNC_ALL | MWM_FUNC_CLOSE, NULL);
            
        // Form the title.
            sprintf (szTitle, "%s %s", szAppName, errorText (wErrorType));

            // Set the title.
            XtVaSetValues (XtParent (wDialog),
                           XmNtitle, szTitle,
                           XmNminWidth, strlen(szTitle)*10,
                           NULL);

            // Free the strings.
            XmStringFree (xmsMsg);

            // Raise w's window.  Since led can come up unmapped and in IconicState, 
            // the initial state needs to be first set to NormalState.
            XtVaSetValues(w, XmNinitialState, NormalState, NULL);
            raise_widget_window(w);

            // Pop up the dialog.
            XtManageChild (wDialog);

            // Go into the event loop looking for the "OK" response.

            // If managed popup is around, the modal dialog created here fights with
            // it and can lock up the X server on the display node.  We save the last
            // managed popup widget and check here to see if it is still managed.  If
            // so, get rid of it!

            if (lastManagedPopup && XtIsWidget(lastManagedPopup) && XtIsManaged(lastManagedPopup))
            {
                XtUnmanageChild(lastManagedPopup);
            }

            set_cursor(XtParent(wDialog));
            XtAppContext appc = XtWidgetToApplicationContext(XtParent(wDialog));
            XEvent event;
			
            while (szResult == NULL)
                {
                XtAppNextEvent (appc, &event);
                XtDispatchEvent (&event);
                XtVaGetValues (wDialog, XmNuserData, &szResult, NULL);
                }

            // Clean up.
            //XtFree (szResult);
           // XtUnmanageChild (wDialog);
           // unset_cursor(XtParent(wDialog));
            //XSync (XtDisplay (wDialog), 0);
            //XmUpdateDisplay (wDialog);
            XSync (XtDisplay (XtParent(wDialog)), 0);
            XmUpdateDisplay (XtParent(wDialog));
            
            // Get rid of the dialog box.
           // XtDestroyWidget (wDialog);
        }
}


static void set_cursor(Widget w)
    {
    Display *dpy = XtDisplay(w);

    if (!cursor)
        cursor = XCreateFontCursor(dpy, XC_question_arrow);
    XDefineCursor(dpy, XtWindow(w), cursor);
    }


static void unset_cursor(Widget w)
    {
    XUndefineCursor(XtDisplay(w), XtWindow(w));
    }

