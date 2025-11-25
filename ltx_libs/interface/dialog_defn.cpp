/*  Revision History:
 *
 *      96-04-02   inna     SPR-8599: fixed compiler's warning messages.
 *      95-11-03    shm     Took do_help out to fix compiler warning. spr #7727
 *      95-08-10   dano     Removed 'free'ing of diag_title in ::post() because
 *                              it was freeing the same memory multiple times.
 *      95-05-25    shm     Added the global diag_title to prevent memory leaks
 *      02-Feb-95   alb     post: call initDefault rather than initText
 *      01-Feb-95   alb     added initText to post, remove from do_ok and
 *                          do_cancel
 *      21-Jan-95   alb     DIALOG_DEFN::instantiate - unmanage help buttons for dialogs
 *                          that not defined with -help option
 *      08-Oct-94   alb     do_ok: removed argument in  call to initText
 *      10-Aug-94   alb     changed create to create_entry
 *      06-July-94  alb     used SYNTAX_LEN (interface.hxx) rather than
 *                          magic numbers for array sizes
 *      27-Jun-94   alb     initialized fromButton member in constructors,
 *                          checked value in post.
 *      24-Jun-94   alb     post: return if NULL firstField (externally defined
 *                          dialog.
 *      21-Jun-94   alb     DIALOG_DEFN constructor: took out line that
 *                          suppresses syntax generation if dialog title begins
 *                          with 'a'.
 *      16-Jun-94   alb     do_ok: assign variable value
 *      14-Jun-94   alb     do_ok: call POPUP_FV::initText if field has popup
 *      09-Jun-94   alb     changed 4th param of post to XtPointer
 *      03-Jun-94   alb     DIALOG_DEFN::do_ok, added support for lead
 *                          syntax (a -format <format string> before
 *                          opening { of definition)
 *      94-may-15  alb          DIALOG_DEFN constructor, corrected array
 *                              underflow for zero length label strings
 *      94-Mar-15  judd         When posting a builtin dialog or a empty dialog,
 *                              don't try to set the focus on the first field.
 *      93-Oct-05  judd         Adding support for f.action.
 *      93-Oct-04  judd         Force dialog to be raised if it is already
 *                              managed.
 *      93-Jul-29  judd         Setting focus to first value_widget in the
 *                              dialog on every posting.
 *      93-Jul-28  judd         Hard-coded XmNorientation, XmNpacking, and
 *                              XmNadjustLast for 'dialogPane'.
 *	91-Nov-01  judd		No longer add callback to Help button in dialog.
 *				Adding help to the dialog itself was enough.
 *				We were popping help twice for each hit of the Help
 *				button.
 *	91-Oct-29  judd		Blocked the labels for the contained fields.
 *	91-Oct-06  judd		Updated for X11R4/Motif1.1.
 *	91-Aug-05  judd		Fixed source to prevent new compiler warnings.
 *	??-???-??  judd		Created.
 */


#include <string.h>
#include <stdio.h>

#include <Xm/Form.h>
#include <Xm/PushB.h>
#include <Xm/BulletinB.h>
#include <Xm/RowColumn.h>
#include <Xm/PanedW.h>
#include <Xm/Separator.h>
#include <Xm/SelectioB.h>

#include "dialog_defn.hxx"
#include "include/debug.hxx"
#include "button.hxx"
#include "field_value.hxx"
//#include "include/widget.h"
    
/*-h-	CTOR DIALOG_DEFN::DIALOG_DEFN (INTERFACE * parent_interface) : GROUP_DEFN (parent_interface) 
 */
CTOR DIALOG_DEFN::DIALOG_DEFN (INTERFACE * parent_interface) : GROUP_DEFN (parent_interface) 
/* This version is called when parsing the userConfig file. 
   Move this comment to the header file.
*/
{        
    BOOL lastIsColon;
    TRACE trace = "DIALOG_DEFN::DIALOG_DEFN (INTERFACE * parent_interface) : (parent_interface)";

    this->parse ();

    this->maxLabelLength = 0;
    FOR_EACH (FIELD *, field, entries)
        int length = strlen(field->label);
    if (length == 0)
        lastIsColon = NO;
    else  // index < 0 for zero length labels
	    lastIsColon = field->label[length-1] == ':';
	this->maxLabelLength = LTX_MAX (this->maxLabelLength, length + (lastIsColon ? 0 : 1));
    END_FOR_EACH
    ltx_debug ("lSize", "Maximum label length: %d\n", maxLabelLength);
    
    this->generateSyntax = True;
    this->fromButton = False;
};

/*-h-	CTOR DIALOG_DEFN::DIALOG_DEFN (INTERFACE * parent_interface, TEXT * name, Widget dialog) 
 */
CTOR DIALOG_DEFN::DIALOG_DEFN (INTERFACE * parent_interface, const char* name, Widget dialog) 
     : GROUP_DEFN (parent_interface)
/* This version is called via an external API register call. */
{
    TRACE trace = "CTOR DIALOG_DEFN::DIALOG_DEFN (INTERFACE * parent_interface, TEXT * name, Widget dialog)";

    this->generateSyntax = True;
    strcpy (this->name,             name);
    strcpy (this->title,            "<built-in>");
            this->instance_widget = dialog;
    this->fromButton = False; 
};

/*-h-	ENTRY * DIALOG_DEFN::build_entry (TEXT * token)
 */
ENTRY * DIALOG_DEFN::build_entry (TEXT * token)
{
    TRACE trace = "FIELD * DIALOG_DEFN::build_entry (TEXT * token)";

    return new FIELD (this, /* this->parent_interface, */ token);
};

/*-h-	void do_* (Widget, DIALOG_DEFN *, XmAnyCallbackStruct) 
 */
static void do_ok (Widget, DIALOG_DEFN * dialog_defn, XmPushButtonCallbackStruct * cbs)
{
    dialog_defn->do_ok (cbs);
};

static void do_cancel (Widget, DIALOG_DEFN * dialog_defn, XmAnyCallbackStruct *)
{
    dialog_defn->do_cancel ();
};

/*  to get rid of compiler warning
static void do_help (Widget, DIALOG_DEFN * dialog_defn, XmAnyCallbackStruct *)
{
    dialog_defn->do_help ();
};
*/


/*-h-	void DIALOG_DEFN::instantiate ()
 */
void DIALOG_DEFN::instantiate ()
{
    TRACE trace = "DIALOG_DEFN::instantiate ()";

    if (ltx_debug ("dialog")) this->print ("Instantiating DIALOG_DEFN:\n");

    if (this->instance_widget) return; // if already set, then built-in

    Widget dialog_bb = XmCreatePromptDialog (this->parent_interface->top_level, const_cast<char *>("dialog_pbb"), NULL, 0);

    diag_title = XmStringCreateSimple (this->title);
    XtVaSetValues (dialog_bb, XmNdialogTitle, diag_title, NULL);
   // XtVaSetValues (dialog_bb, XmNdialogTitle, XmStringCreateSimple (this->title), NULL);
    XtUnmanageChild (XmSelectionBoxGetChild (dialog_bb, XmDIALOG_TEXT));
    XtUnmanageChild (XmSelectionBoxGetChild (dialog_bb, XmDIALOG_SELECTION_LABEL));
    if (this->hasHelp())
	    XtAddCallback (dialog_bb, XmNhelpCallback, interfaceHelpCB, (XtPointer)this);
    else
        XtUnmanageChild (XmSelectionBoxGetChild (dialog_bb, XmDIALOG_HELP_BUTTON));

    /*   NOTE: This parenthesizes the logical function 'create-dialog-controls'. */
    Widget dialog_rc = XmCreateRowColumn (dialog_bb, const_cast<char *>("dialog_rc"), NULL, 0);
//    Widget dialog_rc = XmCreatePanedWindow (dialog_bb, "dialog_rc", NULL, 0);
    XtManageChild (dialog_rc);

    int maxWidth = 0;
    FOR_EACH (FIELD *, field, entries)
	Widget dialogPane = 
	    XtVaCreateManagedWidget ("dialogPane", xmRowColumnWidgetClass, dialog_rc, 
				     XmNorientation, XmHORIZONTAL,
                                     XmNpacking,     XmPACK_TIGHT,
				     XmNadjustLast,  True,
				     NULL);
        field->create_entry (dialogPane);

        if (ltx_debug ("lWidth"))
	    {
	    XtWidgetGeometry panelGeometry;
	    panelGeometry.request_mode = (CWHeight | CWWidth);
	    XtQueryGeometry (field->value->label_widget, NULL, &panelGeometry);
	    ltx_debug ("lWidth", "Label width: %d x %d\n", panelGeometry.width, panelGeometry.height);
	    maxWidth = LTX_MAX (maxWidth, panelGeometry.width);
	    }
    END_FOR_EACH
    ltx_debug ("lWidth", "Maximum width: %d\n", maxWidth);
    
//    int length = this->entries.length();
//    XtVaSetValues (dialog_rc, XmNnumColumns, max (length, 1), NULL);
    /*   NOTE: This parenthesizes the logical function 'create-dialog-controls'. */

    XtAddCallback (XmSelectionBoxGetChild (dialog_bb, XmDIALOG_OK_BUTTON),
		   XmNactivateCallback, (XtCallbackProc)::do_ok, (XtPointer)this);
    XtAddCallback (XmSelectionBoxGetChild (dialog_bb, XmDIALOG_CANCEL_BUTTON),
		   XmNactivateCallback, (XtCallbackProc)::do_cancel, (XtPointer)this);
    // Help callback added above on 'dialog_bb' itself.
//    XtAddCallback (XmSelectionBoxGetChild (dialog_bb, XmDIALOG_HELP_BUTTON),
//		   XmNactivateCallback, (XtCallbackProc)::do_help, (XtPointer)this);

    this->instance_widget = dialog_bb;
};

/*-h-*/
void DIALOG_DEFN::post (TEXT * args[], COUNT arg_count, Widget w , XtPointer)
{    
    BUTTON *button;
    TRACE trace = "DIALOG_DEFN::post (TEXT * args[], COUNT arg_count, XEvent * event)";

    if (ltx_debug ("dialog")) this->print ("Posting DIALOG_DEFN:\n");

    FOR_EACH (FIELD *, field, entries)
        field->apply_args (args, arg_count); 

        if (fromButton && field->value)
            field->value->initDefault();
    END_FOR_EACH

    XtManageChild (this->instance_widget);

    XRaiseWindow (XtDisplay (this->instance_widget), 
                  XtWindow  (XtParent (this->instance_widget)));
    
    FIELD * firstField = (FIELD *)entries.first()->data;
    /* In certain cases, firstField will be NULL: builtin dialogs
     * (i.e., dialogs registered by the application, not parsed within
     * a 'uic' file); a dialog with no fields defined.
     */
    if (firstField)
        {
	    Widget wLabel = firstField->value->label_widget;
	    Widget wValue = firstField->value->value_widget;
	    Widget wFocus = XtIsSubclass (wLabel, xmPushButtonWidgetClass) ? wLabel : wValue;
	    XmProcessTraversal (wFocus, XmTRAVERSE_CURRENT);
	    }   
    else
        return; 
   
    // fromButton is set to True by dialog_activate (button.cxx) which is called
    // when a dialog is posted from a menu button.  dialog_activate
    // sets it to False after the post.  If the dialog is posted by
    // rcl or from some other mechanism, fromButton is False and the
    // rest of the code which would could blow up is skipped.  The problem
    // is that the userData resource of the widget may not be set resulting
    // in a memory fault in XtVaGetValues.  Under these conditions, 
    // lead_syntax is ignored (which makes sense: this is menu button data), and
    // variable references are also ignored which makes sense for the same
    // reason.

    if (!fromButton)
        return;

    // menu subcomponent containing f.dialog with -format string
    // BUTTON * containing format string was stored as user data in menu button 
    // widget.
    // transfered to leadSyntax member of group_defn for dialog
    // at time of activation so different buttons with -format can
     // use same dialog but do different syntax
    if (leadSyntax)
        {  
        delete leadSyntax;
        leadSyntax = NULL;
        }
    configVariable = NULL;
    XtVaGetValues (w, XmNuserData, &button, NULL);
    if (button->lead_syntax)
        {
        leadSyntax = (TEXT *)XtNewString(button->lead_syntax); 
        configVariable = button->configVariable;
        }  

}

/*-h-	void DIALOG_DEFN::do_cancel ()
 */
void DIALOG_DEFN::do_cancel ()
{
    TRACE trace = "void DIALOG_DEFN::do_cancel ()"; 

    // clear text widget of dynamic popup or else contents
    // will redisplay next time the popup comes up even though
    // no syntax is generated
//    FOR_EACH (FIELD *, field, entries)
//        if (field->popup)
//            field->popup->initText();
//    END_FOR_EACH  

    this->unpost ();
}


/*-h-*/
void DIALOG_DEFN::do_ok (XmPushButtonCallbackStruct * cbs)
{
    TRACE trace = "void DIALOG_DEFN::do_ok ()";

    TEXT answer[SYNTAX_LEN], buffer[SYNTAX_LEN];
    strcpy (answer, "");

    if (this->generateSyntax) 
       {
       FOR_EACH (FIELD *, field, entries)
           if (!field->format_value (buffer))  // illegal value in field?
               return;
          strcat (answer, buffer);
    //      if (field->popup)
    //        field->popup->initText();
       END_FOR_EACH  

       if (this->leadSyntax)
            {    
            // assign value to variable if it exists
            if (configVariable)
                configVariable->value (answer);
            sprintf (buffer, this->leadSyntax, answer);
            strcpy (answer, buffer);
            }
       
       this->unpost ();
       this->parent_interface->execute_syntax (answer, NULL);
       }
    else
       {
       printf ("Should generate action\n");
       String args[100];
       Cardinal argCount = 0;
      
       FOR_EACH (FIELD *, field, entries)
           if (!field->format_value (buffer))  // illegal value in field?
               return;
	   printf ("arg: %s\n", buffer);
           args[argCount++] = (TEXT *)XtNewString(buffer);
       END_FOR_EACH

       String action = (TEXT *)XtNewString(args[0]);
       String pos = strchr (action, ' ');
       *pos = '\0';
       printf ("Action: %s\n", action);
       args[0] = pos+1;
       printf ("Arg[0]: %s\n", args[0]);
       
       this->unpost ();
       printf ("Posting Widget for dialog: %s\n", XtName(this->parent_interface->postingWidget));
       XtCallActionProc (this->parent_interface->postingWidget, action, cbs->event, args, argCount);
       }
};

/*-h-	void DIALOG_DEFN::unpost ()
 */
void DIALOG_DEFN::unpost ()
{
    TRACE trace = "void DIALOG_DEFN::unpost ()";

    XtUnmanageChild (this->instance_widget);
};

