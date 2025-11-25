// stop_dialog.cxx -- implements StopDialog class.  See include/stop_dialog.hxx


/* Revision History
 *
 *  96-10-07    tomb    Resolve compilation messages reported by insight of
 *                      insure++ 3.0 (SPR 9376).
 *  96-04-04    INNA    SPR 8587 - fixed compiler's warning message.
 *  95-04-25    alb     Created.
 */


#include <stdio.h>
#include <stdarg.h> 
#include <Xm/DialogS.h>
#include <Xm/MessageB.h>
#include <Xm/PushB.h>  
#include "include/stop_dialog.hxx" 
        
/*-h-   XtCallbackProc unmapped_callback (-- std args --)
 *
 *  Called when dialog gets unmapped.  Needed when dialog dismissed with
 *  window manager menu close item.
 */

static VOID unmap_callback (Widget, StopDialog *sd, XmAnyCallbackStruct *)
    {
    sd->setDisplayed (False);
    }
                                            
/*-h-   XtCallbackProc button_activate (-- std args --)
 *
 *  Called when stop button is clicked.
 */

static VOID button_activate (Widget, StopDialog *sd, 
                              XmPushButtonCallbackStruct *)
    {
    sd->stop();
    sd->hide();
    }


/*-h-    StopDialog (parent, title)
 *      Widget parent -- parent for dialog
 *      TEXT *title   -- title of dialog (default NULL)
 *      TEXT *button_label -- label of stop button (default NULL, "Stop" used
 *                                                  if NULL)
 */

StopDialog::StopDialog (Widget parent, TEXT *title, INT min_width,
                        TEXT *button_label)
    {    
    XmString ok_label;
    XmString dialog_title;
    Widget shell;

    stopped = False;
    displayed = False; 
    app_context = (XtAppContext)NULL;

    if (!title)
        title = (char *) "";  

    dialog_title = XmStringCreateLocalized (title);
    if (button_label)
        ok_label = XmStringCreateLocalized (button_label);
    else
        ok_label = XmStringCreateLocalized ((char *) "Stop");


    shell = XtVaCreatePopupShell ("stopDialog", 
                                  xmDialogShellWidgetClass, parent,
                                  XmNshellUnitType, XmPIXELS,
                                  XmNtitle, "Stop Dialog", 
                                  XmNminWidth, min_width,
                                  NULL); 

    sdiag  =  XtVaCreateWidget ("stopMessageBox",
                                 xmMessageBoxWidgetClass, shell,
                                 XmNokLabelString, ok_label,
                                 XmNdialogType, XmDIALOG_MESSAGE,
                                 XmNdialogTitle, dialog_title,
                                 XmNunitType, XmPIXELS, 
                            //     XmNmessageAlignment, XmALIGNMENT_CENTER,
                                 NULL);    


    XtUnmanageChild (XmMessageBoxGetChild (sdiag, XmDIALOG_CANCEL_BUTTON));
    XtUnmanageChild (XmMessageBoxGetChild (sdiag, XmDIALOG_HELP_BUTTON));

    ok_button = XmMessageBoxGetChild (sdiag, XmDIALOG_OK_BUTTON);

    XmStringFree (ok_label); 
    XmStringFree (dialog_title);

    XtAddCallback (ok_button, XmNactivateCallback, 
                   (XtCallbackProc) button_activate,
                   (XtPointer) this); 

    XtAddCallback (sdiag, XmNunmapCallback, 
                   (XtCallbackProc) unmap_callback,
                   (XtPointer) this); 

    }


/*-h-   VOID hide()
 *
 *  Pops down the dialog.
 */

VOID StopDialog::hide()
    {  
    if (!displayed)
        return;
    XtPopdown (XtParent (sdiag));
    displayed = False; 
    }


    
