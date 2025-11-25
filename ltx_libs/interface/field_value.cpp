/*
  *   field_value.cxx
 */


/*  Revision History:
 *  00-11-02    lembo   SPR LTXun14143: In function createOptionMenu, we
 *                      were freeing the XmString memory before it was
 *                      used to create a label. This caused X warnings.
 *  99-07-26    yux     Eliminate all the possible memory leaks reported
 *                      from Purify.
 *  99-06-16    yux     SPR LTXun03847: fixed the problem that
 *                      "the built-in function list in the Help menu
 *                      is not alphabetically sorted" by qsort the file
 *                      names after reading them. By doing this I also fixed
 *                      the same problem with 3 other help topics.
 *  97-04-28    shm     Provisions for password text widget in
 *                      STRING_FV constructor.
 *  97-03-24    shm     Disabled the help button on FileSelectionDialog
 *                      (in aid_pathname_CB).
 *  97-03-18    sgorin  SPR 9903:  Seed the pathname text widget with the
 *                      proper value, when the path contains a /.
 *  96-10-10    sgorin  Don't insert a / between the path and the filename
 *                      when the path ends in a /.
 *  96-09-24    sgorin  SPR 7066: display the concatantion of the pathname and
 *                      the filename in the PATHNAME_FV text widget.
 *                      Plug memory leak caused by never calling XmStringFree()
  *                     for the label string in CTOR AIDED_FV::AIDED_FV ().
 *  96-04-02    inna    SPR-8599: fixed compiler's warning messages.
 *  96-01-11    dpt     Fixed null-pointer derefence in ok_aid_pathname_CB()
 *                      for SPR 8019.
 *  95-10-24    shm     Added setting of filter_string in ok_aid_pathname_CB().
 *                      to make the file selection dialog to remeber the last filter.
 *  95-10-18    shm     Added checks for empty directory in DIRECTORY_OPTION_FV()
 *                       constructor to prevent crashes.
 *  95-05-25    shm     Added str and related changes to UNAIDED_FV::UNAIDED_FV()
 *  95-04-07    shm     Added put_hourglass, take_hourglass calls and
 *                      include/hourglass_cursor.hxx.
 *  02-Feb-95   alb     added initDefault() methods for subclasses of
 *                      FIELD_VALUE.  FILELIST_FV::FILELIST_FV - do not set
 *                      first entry in file as default value if -showdefault
 *                      switch in effect
 *  01-Feb-95   alb     popup_field_activate: remove call to initText,
 *                      initText: put expanded default value derived from
 *                      owner field in text widget if argument is NULL.
 *  18-Nov-94   shm     Added calls to error_print method in INTERFACE class which
 *                      uses ErrorManager class to show the errors. Removed fprintf
 *                      statements.
 *  22-Oct-94   alb     rewrote various::value to return NO if error_in_creation
 *  22-Oct-94   alb     initialized error_in_creation member in FIELD_VALUE
 *                      constructor:  various::apply_args, return if
 *                      error_in_creation is YES.
 *  07-Oct-94   alb     added isVariable() and checked for use of variable
 *                      reference as file or dir name in non-dynamic components,
 *                      made sure all file and dir names are tilde-expanded
 *  27-Sep-94   alb     added calls to buildDynamicArgv and setVariables
 *                       popup_field_activate
 *  03-Aug-94   alb     added support for -filter switch in  aid_pathname_CB
 *  06-July-94  alb     used SYNTAX_LEN and MAX_I_ENTRIES (interface.hxx) rather
 *                      than magic numbers for array sizes
 *  14-Jun-94   alb     POPUP_FV constructor: initialize owner_field popup
 *                      member,   popup_field_activate:
 *                      call popup->ownerField()
 *  08-Jun-94   alb     Added POPUP_FV constructor and methods
 *  06-06-94    alski   Replaced fopen() calls with ltx_fopen().
 *  03-Jun-94   alb     got rid of inactive apply buttons
 *  03-Jun-94   alb     fixed bug in filelist_fv: only got first word of
 *                      multiword lines in a file, also skipped blank line there
 *                      and in filelist_option_fv
 *  01-Jun-94   alb     added filter support in FILELIST_ and DIRECTORY_[OPTION_]FV,
 *                      made DIRECTORY_[OPTION_]FV check that argument is a directory,
 *                      make FILELIST_[OPTION_]FV check that argument is a regular file
 *  29-May-94   alb     added support for FILELIST_OPTION_FV and
 *                      DIRECTORY_OPTION_FV
 *      94-May-28  alb          fixed bug in SELECTION_FV constructor so
 *                              default value in user config file is not
 *                              overwritten by first entry in Options list
 *      94-May-25  alb          fixed bug in FILELIST_FV constructor so
 *                              default value in user config file is not
 *                              overwritten by first entry in file,
 *                              implemented default value for options
 *      94-May-13  alb          adding padding parameter to createLabelString
 *                              adding corresponding argument to calls in
 *                              AIDED_FV and UNAIDED_FV constructors
 *      94-May-12  alb          createLabelString: do not add colon if NULL
 *                              string label
 *      94-May-12  alb          LABEL_FV::value, copy back null string so
 *                              f.label does not generate syntax
 *      94-May-04  alski        Fixed title of f.selection, et. al.
 *      94-Mar-29  alski        Fixed type-o.
 *      94-Mar-29  alski        Made PATHNAME_FV set the dialog title.
 *      94-Mar-25  alski        Made DIRECTORY_FV set the dialog title.
 *      94-Mar-25  judd         BYE!!!
 *
 *                              Even though label on an option menu is
 *                              supposed to be null be default, the Sun
 *                              target needs a null label to be supplied.
 *
 *      94-Mar-15  judd         Changed INTEGER_FV and REAL_FV to be unaided.
 *                              Changed REAL_FV to use floats, not integers.
 *      93-Oct-05  judd         Adding ifdef's to support compilation on
 *                              Apollos.
 *      93-Jul-29  judd         Hardcoding marginWidth for labels in order to
 *                              block the fields better in dialogs.
 *	91-Oct-29  judd		Blocked the labels for the fields in a dialog.
 *	91-Oct-29  judd		Updated REAL_FV and FILELIST_FV to new MORE style.
 *	91-Oct-28  judd		Added UNAIDED_FV class.  Moved 'create' semantics
 *				into CTORs.
 *	91-Oct-27  judd		FIELD_VALUE and AIDED_FIELD_VALUE constructors and
 *				destructors brought in from .hxx file.
 *				Setting up to support MORE buttons.
 *	91-Oct-06  judd		Updated for X11R4/Motif1.1.
 *	91-Aug-05  judd		Fixed source to prevent new compiler warnings.
 *	??-???-??  judd		Created.
 */

#include <sys/types.h>
#include <dirent.h>
#include <unistd.h>
#include <errno.h>

// #include <libc.h>

#include <Xm/Text.h>
#include <Xm/FileSB.h>
#include <Xm/RowColumn.h>
#include <Xm/PushB.h>
#include <Xm/MessageB.h>
#include <Xm/Label.h>
#include <Xm/SelectioB.h>
#include <Xm/DialogS.h>
#include <Xm/List.h>

#include "include/debug.hxx"
#include "include/widget.h"
#include "include/filename.hxx"
#include "include/ltx_fopen.hxx"
#include "include/ltxprint.hxx"
#include "include/hourglass_cursor.hxx"

#include "option.hxx"
#include "dialog_defn.hxx"
#include "field_value.hxx"
#include "include/popup.hxx"



static const char *varstring = INTERFACE_VARIABLE_STRING;

/*-h-   BOOL isVariable (string)
 *      TEXT *string  -- file or directory name
 *
 *  Returns YES if string is a variable reference.  These are illegal in
 *  non-dynamic components when used as file or directory names.
 */

static BOOL isVariable (TEXT *string)
    {
    TEXT vchar;
    TEXT *p, *p1;

    if (! string || !*string)
        return NO;

    vchar = *varstring;
    p = strchr (string, vchar);
    if (!p || p != string || ! *(p+1))     // no variable symbol at beginning
        return NO;
    p1 = strchr (p+1, vchar);
    if (!p1)
        return NO;
    return ! *(p1+1);                     // variable symbol at end
    }




/*-h-	XmString createLabelString (TEXT * text)
 */
static XmString createLabelString (TEXT * text, int maxLabelLength, BOOL padding)
    {
    TRACE trace = "XmString createLabelString (TEXT * text)";

    TEXT buffer[SYNTAX_LEN];
    BOOL lastIsColon;
    int  padLength;

    if (strlen(text) == 0)
        lastIsColon = YES;
    else
        lastIsColon = text[strlen(text)-1] == ':';

    if (padding)
        padLength = maxLabelLength - strlen(text) - (lastIsColon ? 0 : 1);
    else
        padLength = 0;

    for (int i = 0; i < padLength; i++)
	    buffer[i] = ' ';
    buffer[padLength] = '\0';

    strcat (buffer, text);
    if (!lastIsColon)
	    strcat (buffer, ":");
    return XmStringCreateSimple (buffer);
    };

/*-h-	CTOR FIELD_VALUE::FIELD_VALUE (FIELD * owner_field)
 */
CTOR FIELD_VALUE::FIELD_VALUE (FIELD * owner_field)
    {
    TRACE trace = "CTOR FIELD_VALUE::FIELD_VALUE (FIELD * owner_field)";

    this->owner_field = owner_field;
    this->error_in_creation = NO;
    option_default_button = NULL;
    }

/*-h-	DTOR FIELD_VALUE::~FIELD_VALUE ()
 */
DTOR FIELD_VALUE::~FIELD_VALUE ()
    {
    TRACE trace = "DTOR FIELD_VALUE::~FIELD_VALUE ()";

    }

/*-h-	CTOR AIDED_FV::AIDED_FV (FIELD * owner_field)
 */
CTOR AIDED_FV::AIDED_FV (FIELD * owner_field) : FIELD_VALUE (owner_field)
    {
    TRACE trace = "CTOR AIDED_FV::AIDED_FV (FIELD * owner_field)";

    DIALOG_DEFN * dd = (DIALOG_DEFN*)(owner_field->owner_group);
    int maxLabelLength = dd->maxLabelLength;
    XmString label = createLabelString (owner_field->label, maxLabelLength,
                                        owner_field->getPad());
    this->label_widget =
        XtVaCreateManagedWidget ("aided_field_label",
                                 ltx_debug ("oldMore") ?
                                     xmLabelWidgetClass : xmPushButtonWidgetClass,
                                 owner_field->parent,
                                 XmNlabelString, label,
                                 NULL);
    XmStringFree(label);

    };

/*-h-	DTOR AIDED_FV::~AIDED_FV ()
 */
DTOR AIDED_FV::~AIDED_FV ()
    {
    TRACE trace = "DTOR AIDED_FV::~AIDED_FV ()";

    };

/*-h-	CTOR UNAIDED_FV::UNAIDED_FV (FIELD * owner_field)
 */
CTOR UNAIDED_FV::UNAIDED_FV (FIELD * owner_field) : FIELD_VALUE (owner_field)
    {
    TRACE trace = "CTOR UNAIDED_FV::UNAIDED_FV (FIELD * owner_field)";


    XmString    str;

    DIALOG_DEFN * dd = (DIALOG_DEFN*)(owner_field->owner_group);
    int maxLabelLength = dd->maxLabelLength;

    str = createLabelString(owner_field->label, maxLabelLength,
                            owner_field->getPad());
    this->label_widget =
	XtVaCreateManagedWidget ("unaided_field_label", xmLabelWidgetClass, owner_field->parent,
				 XmNlabelString, str,
//                 createLabelString (owner_field->label, maxLabelLength,
//                                    owner_field->getPad()),
				 XmNmarginWidth, 6,
				 NULL);

    XmStringFree(str);
    };

/*-h-	DTOR UNAIDED_FV::~UNAIDED_FV ()
 */
DTOR UNAIDED_FV::~UNAIDED_FV ()
    {
    TRACE trace = "DTOR UNAIDED_FV::~UNAIDED_FV ()";

    };

/*-h-*/
CTOR STRING_FV::STRING_FV (FIELD * owner_field) : UNAIDED_FV (owner_field)
    {
    Pixel   bg;

    TRACE trace = "CTOR STRING_FV::STRING_FV (FIELD * owner_field)";

    DefineArgs (10);
    SetArg (XmNvalue, owner_field->args[0]);
    this->value_widget = XmCreateText (owner_field->parent, const_cast<char *>("field_text"), args, n);
    //make the text unvisible (fg = bg) if this is a password text widget
    if ( owner_field->isPassword() )
	{
	XtVaGetValues(this->value_widget,
		      XtNbackground, &bg,
		      NULL);
	XtVaSetValues(this->value_widget,
		      XtNforeground, bg,
		      NULL);
	}
    }

/*-h-*/
void STRING_FV::apply_args (TEXT * /*args*/[], COUNT /*arg_count*/)
{
    TRACE trace = "STRING_FV::apply_args (TEXT * args[], COUNT /*arg_count*/)";

    if (this->error_in_creation)
        return;
    TEXT buffer[SYNTAX_LEN];
    FIELD * owner = this->owner_field;
    INTERFACE * interface = owner->owner_group->parent_interface;
    sprintf (buffer, owner->args[0], interface->args[0]);

    DefineArgs (10);
    SetArg (XmNvalue, buffer);
    SetValues (this->value_widget);
}

/*-h-*/
BOOL STRING_FV::value (TEXT buffer[])
{
    TRACE trace = "BOOL STRING_FV::value (TEXT buffer[])";
    if (!this->error_in_creation)
        {
        TEXT *buf = XmTextGetString(this->value_widget);
        strcpy (buffer, buf);
        XtFree(buf);
        return YES;
        }
    strcpy (buffer, "");
    return NO;
}

/*-h-*/
VOID STRING_FV::initDefault()
    {
    if (owner_field->show_default && !error_in_creation)
        XmTextSetString (this->value_widget, owner_field->args[0]);
    }

/*-h-*/
CTOR LABEL_FV::LABEL_FV (FIELD * owner_field) : UNAIDED_FV (owner_field)
{
    XmString str;
    TRACE trace = "CTOR LABEL_FV::LABEL_FV (FIELD * owner_field)";

    DefineArgs (10);
    str = XmStringCreate (owner_field->args[0], XmSTRING_DEFAULT_CHARSET);
    SetArg (XmNlabelString, str);
    this->value_widget = XmCreateLabel (owner_field->parent, const_cast<char *>("field_label"), args, n);
    XmStringFree (str);
}

/*-h-*/
void LABEL_FV::apply_args (TEXT * /*args*/[], COUNT /*arg_count*/)
{
    TRACE trace = "LABEL_FV::apply_args (TEXT * args[], COUNT /*arg_count*/)";

    if (this->error_in_creation)
        return;
    TEXT buffer[SYNTAX_LEN];
    FIELD * owner = this->owner_field;
    INTERFACE * interface = owner->owner_group->parent_interface;
    sprintf (buffer, owner->args[0], interface->args[0]);

    XmString str = XmStringCreate (buffer, XmSTRING_DEFAULT_CHARSET);
    DefineArgs (10);
    SetArg (XmNlabelString, str);
    SetValues (this->value_widget);
    XmStringFree (str);
}

/*-h-*/
BOOL LABEL_FV::value (TEXT buffer[])
{
    TRACE trace = "BOOL LABEL_FV::value (TEXT buffer[])";
/*
    XmString string;
    XtVaGetValues (this->value_widget, XmNlabelString, &string, NULL);

    TEXT * answer;
    XmStringGetLtoR (string, XmSTRING_DEFAULT_CHARSET, &answer);
    strcpy (buffer, answer);
*/

    // alb: labels (f.label) do not contribute to syntax strings
    buffer[0] = '\0';
    return YES;
}

/*-h-*/
void  OPTION_FV::apply_args (TEXT * [], COUNT) {};

CTOR OPTION_FV::OPTION_FV (FIELD * owner_field) : UNAIDED_FV (owner_field)
{
    TRACE trace = "CTOR OPTION_FV::OPTION_FV (FIELD * owner_field)";

    Widget first_button = NULL;
    Widget default_button = NULL;
    Widget options_pulldown_menu = NULL;
    DefineArgs (10);


    TEXT * options_name = owner_field->args[0];
    TEXT * default_name = owner_field->args[1];
    BOOL   default_value = (*default_name != '\0');
    FIELD * owner = this->owner_field;
    INTERFACE * interface = owner->owner_group->parent_interface;
    GROUP_DEFN * defn = interface->find (options_name);

    if (!defn) // not found?
        {
        interface->error_print(ERR_ERROR,"Options menu '%s' is not defined.\n", options_name);
        this->error_in_creation = YES;
        }
    else if (strcmp (defn->class_name(), "OPTIONS_DEFN") != 0) // not a OPTIONS_DEFN?
        {
        interface->error_print(ERR_ERROR,"'%s' does not denote an options menu.\n", options_name);
        this->error_in_creation = YES;
        }
    else
        this->error_in_creation = NO;

    if (!this->error_in_creation)
        {
        NoArgs ();
        SetArg (XmNuserData, this);
        options_pulldown_menu = XmCreatePulldownMenu (owner_field->parent, const_cast<char *>("options_pulldown_menu"), args, n);

        FOR_EACH (OPTION *, option, defn->entries)
            Widget option_button = option->create_entry (options_pulldown_menu);

            if (default_value)
                {
                if (strcmp (default_name, option->label) == 0)
                    {
                    default_button = option_button;
                    option_default_button = option_button;
                    }
                }

            if (!first_button)
                first_button = option_button;
            ltx_debug ("option", "Created option widget %x.\n", option_button);
        END_FOR_EACH
        }

    this->value_widget = createOptionMenu (this, options_pulldown_menu,
                                               first_button, default_button,
                                               owner_field,
                                               this->error_in_creation);

    }

/*-h-*/
BOOL OPTION_FV::value (TEXT buffer[])
{
    TRACE trace = "BOOL OPTION_FV::value (TEXT buffer[])";

    DefineArgs (10);

    if (!this->error_in_creation) // created OK?
        {
        Widget menu_history;
        SetArg (XmNmenuHistory, &menu_history);
        GetValues (this->value_widget);
        ltx_debug ("option", "Menu history: %x\n", menu_history);

        OPTION * option;
        NoArgs ();
        SetArg (XmNuserData, &option);
        GetValues (menu_history);

        if (ltx_debug ("option")) option->print();

        strcpy (buffer, option->value);
        return YES;
        }
    else // since error in creating value, pass back null string
        strcpy (buffer, "");

    return NO;
}

/*-h-*/
void OPTION_FV::initDefault()
    {

    if (!owner_field->show_default || error_in_creation ||
        !option_default_button)
        return;

    XtVaSetValues (value_widget, XmNmenuHistory, option_default_button, NULL);
    }

/*-h-*/
void okSB (Widget, AIDED_FV * field_value, XmSelectionBoxCallbackStruct * str)
{
    TRACE trace = "void okSB (Widget, AIDED_FV * field_value, XmSelectionBoxCallbackStruct * str)";

    TEXT *answer;
    XmStringGetLtoR (str->value, XmSTRING_DEFAULT_CHARSET, &answer);

    DefineArgs (10);
    SetArg (XmNvalue, answer);
    SetValues (field_value->text_widget);
}


/*-h-*/
static void manageAid (Widget, XtPointer /*Widget*/ dialog, XtPointer)
{
    TRACE trace = "void manageAid (Widget, Widget * dialog, XtPointer)";

    XtManageChild ((Widget)dialog);
}


/*-h-   void popup_field_activate (label, defn, call_data)
 *      Widget label      -- the label widget in the dialog field
 *      GROUP_DEFN *defn  -- the parent of the DIALOG_DEFN containing the field
 *      XtPointer         -- unused standard action procedure parameter
 *
 *  Called when the label button in dialog 1 is clicked.  The POPUP_FV
 *  constructor does the following when adding a call back to the label widget
 *  of the dialog 1 field:
 *    1.  passes the GROUP_DEFN pointer to XtAddCallback as client data
 *    2.  sets the user data of the label widget to the POPUP_FV parent's
 *        text widget. (The parent is an AIDED_FV object.)
 *    3.  passes this function to XtAddCallback as the activate procedure
 *  The GROUP_DEFN pointer is used to derive the pointer of the child POPUP_DEFN
 *  The POPUP_DEFN pointer is used to get the address of the Popup object which
 *  it stores as a member. The Popup object is the parent of the UIPopup instantiated
 *  in the tool's code.
 *
 *  The label widget's user data is used to derive the text widget address.  This
 *  is set in the Popup which stores it as a member.  Popup sendSyntax is called
 *  when the dynamic dialog's OK button is clicked;  since the Popup's
 *  used_in_field member has been set to True, the selection reported by the
 *  notifier function supplied to the UIPopup child of the Popup is copied to
 *  the text widget.  If the used_in_field member were left False, sendSyntax
 *  would call INTERFACE::sendSyntax which executes the syntax at that point.
 *  This is what happens when the dynamic popup is invoked from a menu.  From a
 *  dialog field, however, this is inappropriate since there are potientially
 *  other fields contributing to the syntax that the user may wish to set.  This is
 *  also why the APPLY button of the PageManagerWidgetType parent of the Popup is
 *  unmanaged: the APPLY button is inappropriate for the same reason.  sendSyntax
 *  restores the state of the Popup to (used_in_field: False, APPLY button: managed).
 *  The third component of the state, text_widget, is reset each time the Popup is
 *  invoked if invoked from a dialog field.  The call to setVariables ensures that
 *  variables defined in the same dialog receive current values.  The call to buildDynamicArgv
 *  creates the argument list accessed by ListBuildFunctions -- it expands and tilde-expands
 *  all variable references: interface, environment, and property variables.
 */

static void popup_field_activate (Widget label, XtPointer defn, XtPointer call_data)
    {
    //must add two different hourglasses to cover entire application
    //widget including this dialog
    Widget shellW,topW;
    for(shellW = label; !XtIsShell(shellW); shellW = XtParent(shellW))
        ;
    put_hourglass(shellW);
    for(topW = label; !XtIsTopLevelShell(topW); topW = XtParent(topW))
        ;
    put_hourglass(topW);


    POPUP_FV *popup_fv;
    POPUP_DEFN *pdefn = (POPUP_DEFN *)defn;    // get the POPUP_DEFN from client data
    Popup *popup = pdefn->getPopup();          // get the Popup from the POPUP_DEFN

    popup->usedInField (True);                 // set Popup used_in_field state  component

    XtVaGetValues (label, XmNuserData, &popup_fv, NULL);  // get POPUP_FV from user data in aid button
    pdefn->setVariables (popup_fv->owner_field);          // get values assigned to variables
    pdefn->buildDynamicArgv (popup_fv->owner_field->args); // set up argument array to be
                                                          // used by list build function
                                                          // which will call getPopupInfo
                                                          // and related retrieval functions
//    popup_fv->initText(pdefn);
    popup->setTextWidget (popup_fv->text_widget); // set Popup text widget state component
    popup->ownerField ((XtPointer)(popup_fv->owner_field));
    popup->disableApply();                    // set APPLY state component to unmanaged
    popup->activate ((XmPushButtonCallbackStruct *)call_data); // call UIPopup::activate

    // take both hourglasses out
    take_hourglass(shellW);
    take_hourglass(topW);
    }


/*-h-*/
void noMatchSB (Widget w, caddr_t, XmSelectionBoxCallbackStruct *)
{
    TRACE trace = "void noMatchSB (Widget, AIDED_FV * field_value, XmSelectionBoxCallbackStruct * str)";

    XBell (XtDisplay(w), 100);
}

/*-h-*/
CTOR SELECTION_FV::SELECTION_FV (FIELD * owner_field) : AIDED_FV (owner_field)
{
    TRACE trace = "CTOR SELECTION_FV::SELECTION_FV (FIELD * owner_field)";

    DefineArgs (10);

    TEXT * options_name = owner_field->args[0];
    FIELD * owner = this->owner_field;
    INTERFACE * interface = owner->owner_group->parent_interface;
    GROUP_DEFN * defn = interface->find (options_name);

    if (!defn) // not found?
        {
        interface->error_print(ERR_ERROR,"Options menu '%s' is not defined.\n", options_name);
        this->error_in_creation = YES;
        }
    else if (strcmp (defn->class_name(), "OPTIONS_DEFN") != 0) // not a OPTIONS_DEFN?
        {
       interface->error_print(ERR_ERROR,"'%s' does not denote an options menu.\n", options_name);
        this->error_in_creation = YES;
        }
    else
        this->error_in_creation = NO;

    if (!this->error_in_creation)
        {
	Widget value_row;
	if (ltx_debug ("oldMore"))
	{
        NoArgs ();
        value_row = XmCreateRowColumn (owner_field->parent, const_cast<char *>("value_row"), args, n);
        this->value_widget = value_row;
	}

        NoArgs ();
        SetArg (XmNvalue, owner_field->args[1]);
        this->text_widget = XmCreateText (ltx_debug ("oldMore") ? value_row : owner_field->parent, const_cast<char *>("field_text"), args, n);
        XtManageChild (this->text_widget);

        NoArgs ();
        SetArg (XmNuserData, this);
        SetArg (XmNmustMatch, TRUE);

        Widget dir_selection_box = XmCreateSelectionDialog (this->text_widget, const_cast<char *>("dir_selection_box"), args, n);
        XtAddCallback (dir_selection_box, XmNokCallback, (XtCallbackProc)okSB, (XtPointer)this);
        XtAddCallback (dir_selection_box, XmNnoMatchCallback, (XtCallbackProc)noMatchSB, (XtPointer)this);
        XtUnmanageChild (XmSelectionBoxGetChild (dir_selection_box,
                               XmDIALOG_APPLY_BUTTON));


        // Set the title.
        XtVaSetValues (XtParent (dir_selection_box),
                       XmNtitle, owner_field->label,
                       NULL);

	if (ltx_debug ("oldMore"))
	{
        NoArgs ();
        XmString str = XmStringCreate (const_cast<char *>("..."), XmSTRING_DEFAULT_CHARSET);
        SetArg (XmNlabelString, str);
        Widget aid_button = XmCreatePushButton (value_row, const_cast<char *>("aid_button"), args, n);
        XtAddCallback (aid_button, XmNactivateCallback, manageAid, (XtPointer)dir_selection_box);
        XtManageChild (aid_button);
        XmStringFree (str);
	}
	else
	{
        this->value_widget = this->text_widget;
        XtAddCallback (this->label_widget, XmNactivateCallback, manageAid, (XtPointer)dir_selection_box);
	}

        XmString entries[MAX_I_ENTRIES];
        int i = 0;
        FOR_EACH (OPTION *, option, defn->entries)
            if (i == MAX_I_ENTRIES)
                break;
            entries[i] = XmStringCreate (option->label, XmSTRING_DEFAULT_CHARSET);
            // don't write over default value if present
            if (i == 0 && !(owner_field->args[1][0]))
                {
                NoArgs ();
                SetArg (XmNvalue, option->label);
                SetValues (this->text_widget);
                }
            i++;
        END_FOR_EACH

        NoArgs ();
        SetArg (XmNlistItems, entries);
        SetArg (XmNlistItemCount, i);
        SetValues (dir_selection_box);

        for (int j = 0; j < i; j++)
            XmStringFree (entries[j]);
        }
    else
        {
        NoArgs ();
        XmString str = XmStringCreate (const_cast<char *>("!error-in-selection!"), XmSTRING_DEFAULT_CHARSET);
        SetArg (XmNlabelString, str);
        SetArg (XmNuserData, this);
        this->value_widget = XmCreateLabel (owner_field->parent, const_cast<char *>("field_text"), args, n);
        XmStringFree (str);
        }
}


/*-h-*/
void SELECTION_FV::apply_args (TEXT * /*args*/[], COUNT /*arg_count*/)
{
    TRACE trace = "SELECTION_FV::apply_args (TEXT * args[], COUNT /*arg_count*/)";

    if (this->error_in_creation)
        return;
    TEXT buffer[SYNTAX_LEN];
    FIELD * owner = this->owner_field;
    INTERFACE * interface = owner->owner_group->parent_interface;
    sprintf (buffer, owner->args[0], interface->args[0]);
interface->error_print(ERR_ERROR,"SELECTION_FV::SELECTION_FV\n");
    DefineArgs (10);
    SetArg (XmNvalue, buffer);
    SetValues (this->text_widget);
}

/*-h-*/
BOOL SELECTION_FV::value (TEXT buffer[])
{
    TRACE trace = "BOOL SELECTION_FV::value (TEXT buffer[])";

    if (!this->error_in_creation) // no error at creation time?
        {
        TEXT *buf =  XmTextGetString(this->text_widget);
        strcpy (buffer, buf);
        XtFree(buf);
        return YES;
        }
    else // since error at creation, return null string
        strcpy (buffer, "");
    return NO;
}

/*-h-*/
VOID SELECTION_FV::initDefault()
    {
    if (!owner_field->show_default || error_in_creation)
        return;

    XmTextSetString (this->text_widget, owner_field->args[1]);
    }

/*-h-*/
CTOR FILELIST_FV::FILELIST_FV (FIELD * owner_field) : AIDED_FV (owner_field)
{
    TRACE trace = "CTOR FILELIST_FV::FILELIST_FV (FIELD * owner_field)";

    DefineArgs (10);

    TEXT * file_name = owner_field->args[0];
    FIELD * owner = this->owner_field;
    INTERFACE * interface = owner->owner_group->parent_interface;
    BOOL is_filter = owner_field->initFilter();
    FILE *file;

    this->error_in_creation = NO;
    FILENAME temp;
    temp = file_name;

    if (isVariable (file_name) && temp.exists() && temp.is_reg())
        {
        interface->error_print(ERR_ERROR,"Illegal use of variable reference '%s' as file name in field labeled '%s'.\n",  file_name, owner_field->label);
        this->error_in_creation = YES;
        }


    if (!temp.exists() || !temp.is_reg())
        {
        interface->error_print(ERR_ERROR," File '%s' referenced in field labeled '%s' cannot be accessed.\n",file_name, owner_field->label);
        this->error_in_creation = YES;
        }

    else
        {
        STS     sts;

        file = ltx_fopen (file_name, "r", sts);  // this tilde-expands the file name
        if (!file) // busy, etc.
            {
            interface->error_print(ERR_ERROR,"File '%s' referenced in field labeled '%s' cannot be opened.\n", file_name, owner_field->label);
            this->error_in_creation = YES;
            }
        }

    if (!this->error_in_creation)
        {
	Widget value_row;
	if (ltx_debug ("oldMore"))
	{
        NoArgs ();
        value_row = XmCreateRowColumn (owner_field->parent, const_cast<char *>("value_row"), args, n);
        this->value_widget = value_row;
	}

        NoArgs ();
        SetArg (XmNvalue, owner_field->args[1]);
        this->text_widget = XmCreateText (ltx_debug ("oldMore") ? value_row : owner_field->parent, const_cast<char *>("field_text"), args, n);
        XtManageChild (this->text_widget);

        NoArgs ();
        SetArg (XmNuserData, this);
        Widget dir_filelist_box = XmCreateSelectionDialog (this->text_widget, const_cast<char *>("dir_filelist_box"), args, n);
        XtAddCallback (dir_filelist_box, XmNokCallback, (XtCallbackProc)okSB, (XtPointer)this);
        XtUnmanageChild (XmSelectionBoxGetChild (dir_filelist_box,
                               XmDIALOG_APPLY_BUTTON));


	if (ltx_debug ("oldMore"))
	{
        NoArgs ();
        XmString str = XmStringCreate (const_cast<char *>("..."), XmSTRING_DEFAULT_CHARSET);
        SetArg (XmNlabelString, str);
        Widget aid_button = XmCreatePushButton (value_row, const_cast<char *>("aid_button"), args, n);
        XtAddCallback (aid_button, XmNactivateCallback, manageAid, (XtPointer)dir_filelist_box);
        XtManageChild (aid_button);
        XmStringFree (str);
	}
	else
	{
	this->value_widget = this->text_widget;
        XtAddCallback (this->label_widget, XmNactivateCallback, manageAid, (XtPointer)dir_filelist_box);
	}

        XmString entries[MAX_I_ENTRIES];
        int i = 0;
        TEXT line[SYNTAX_LEN];
        while (fgets (line, SYNTAX_LEN, file))
            {
            if (i == MAX_I_ENTRIES)
                break;
            // sscanf only gets first word of multiword line
            //TEXT token[1024];
            //sscanf (line, "%s", &token);
            line[strlen(line) -1] = '\0';
            if (strlen (line) == 0)
                continue;
            if (is_filter && !(owner_field->matchFilter (line)))
                continue;
            entries[i] = XmStringCreate (line, XmSTRING_DEFAULT_CHARSET);
            // do not overwrite XmNvalue of text widget if there is a
            // default value specified
            // 02-Feb-95: also do not do this if -showdefault switch
            // -showdefault switch now
            if (i == 0 && !(owner_field->args[1][0]) &&
                !(owner_field->show_default))
                {
                NoArgs ();
                SetArg (XmNvalue, line);
                SetValues (this->text_widget);
                }
            i++;
            }

        fclose (file);

        if (is_filter)
            this->error_in_creation = owner_field->checkFilter (i);
        if (!(this->error_in_creation))
            {
            NoArgs ();
            SetArg (XmNlistItems, entries);
            SetArg (XmNlistItemCount, i);
            SetValues (dir_filelist_box);

            for (int j = 0; j < i; j++)
                XmStringFree (entries[j]);
            }
        }
    if (this->error_in_creation)
        {
        NoArgs ();
        XmString str = XmStringCreate (const_cast<char *>("!error-in-filelist!"), XmSTRING_DEFAULT_CHARSET);
        SetArg (XmNlabelString, str);
        SetArg (XmNuserData, this);
        this->value_widget = XmCreateLabel (owner_field->parent, const_cast<char *>("field_label"), args, n);
        XmStringFree (str);
        }

}

/*-h-*/
void FILELIST_FV::apply_args (TEXT * /*args*/[], COUNT /*arg_count*/)
{
    TRACE trace = "FILELIST_FV::apply_args (TEXT * args[], COUNT /*arg_count*/)";

    if (this->error_in_creation)
        return;
    TEXT buffer[SYNTAX_LEN];
    FIELD * owner = this->owner_field;
    INTERFACE * interface = owner->owner_group->parent_interface;
    sprintf (buffer, owner->args[0], interface->args[0]);

    DefineArgs (10);
    SetArg (XmNvalue, buffer);
    SetValues (this->text_widget);
}

/*-h-*/
BOOL FILELIST_FV::value (TEXT buffer[])
{
    TRACE trace = "BOOL FILELIST_FV::value (TEXT buffer[])";

    if (!this->error_in_creation) // no error at creation time?
        {
        TEXT *buf =  XmTextGetString(this->text_widget);
        strcpy (buffer, buf);
        XtFree(buf);
        return YES;
        }
    else // since error at creation, return null string
        strcpy (buffer, "");
    return NO;
}

/*-h-*/
VOID FILELIST_FV::initDefault()
    {
    if (!owner_field->show_default || error_in_creation)
        return;

    XmTextSetString (this->text_widget, owner_field->args[1]);
    }

void FILELIST_OPTION_FV::apply_args (TEXT * [], COUNT) { }

/*-h-    FILELIST_OPTION_FV  (FIELD * owner_field)
 */

FILELIST_OPTION_FV::FILELIST_OPTION_FV (FIELD *owner_field):
                    UNAIDED_FV (owner_field)
    {
    DefineArgs (10);

    Widget first_button = NULL;
    Widget default_button = NULL;
    Widget options_pulldown_menu = NULL;
    TEXT * file_name = owner_field->args[0];
    TEXT * default_name = owner_field->args[1];
    BOOL default_value = (*default_name != '\0');
    BOOL is_filter = owner_field->initFilter();
    FILE *file;

    // pointer to interface to be able to use it's error_print method
    FIELD      *owner = this->owner_field;
    INTERFACE  *interface =owner->owner_group->parent_interface;

    this->error_in_creation = NO;
    FILENAME temp;
    temp = file_name;

    if (isVariable (file_name) && temp.exists() && temp.is_reg())
        {
        interface->error_print(ERR_ERROR,"Illegal use of variable reference '%s' as file name in field labeled '%s'.\n", file_name, owner_field->label);
        this->error_in_creation = YES;
        }

    if (!temp.exists() || !temp.is_reg())
        {
         interface->error_print(ERR_ERROR,"File '%s' referenced in field labeled '%s' cannot be accessed.\n",file_name, owner_field->label);
         this->error_in_creation = YES;
        }
    else
        {
        STS      sts;

        file = ltx_fopen (file_name, "r", sts);
        if (!file) // busy, etc.
            {
            interface->error_print(ERR_ERROR,"File '%s' referenced in field labeled '%s' cannot be opened.\n", file_name, owner_field->label);
            this->error_in_creation = YES;
            }
        }

    if (!this->error_in_creation)
        {
        NoArgs();
        SetArg (XmNuserData, this);
        options_pulldown_menu = XmCreatePulldownMenu (owner_field->parent,
                           const_cast<char *>("options_pulldown_menu"), args, n);

        TEXT line[SYNTAX_LEN];
        while (fgets (line, SYNTAX_LEN, file))
            {
            line[strlen (line) -1] = '\0';
            if (strlen (line) == 0)
                continue;
            if (is_filter && !(owner_field->matchFilter (line)))
                continue;
            OPTION_FILE_DIR *ofd = new OPTION_FILE_DIR (options_pulldown_menu, line);
            Widget option_button = ofd->widget;

            if (default_value)
                {
                if (strcmp (default_name, ofd->label) == 0)
                    {
                    default_button = option_button;
                    option_default_button = option_button;
                    }
                }

            if (!first_button)
                first_button = option_button;
            }
            fclose (file);

            if (is_filter)
                this->error_in_creation = owner_field->checkFilter (first_button);
        }

        this->value_widget = createOptionMenu (this, options_pulldown_menu,
                                               first_button, default_button,
                                               owner_field,
                                               this->error_in_creation);

    }

/*-h BOOL FILELIST_OPTION_FV::value (TEXT buffer[])
 *
 */

BOOL FILELIST_OPTION_FV::value (TEXT buffer[])
    {

    return returnOptionValue (this->value_widget, buffer,
                              this->error_in_creation);

    }

/*-h-*/
VOID FILELIST_OPTION_FV::initDefault ()
    {
    if (!owner_field->show_default || error_in_creation ||
        !option_default_button)
        return;

    XtVaSetValues (value_widget, XmNmenuHistory, option_default_button, NULL);
    }



void DIRECTORY_OPTION_FV::apply_args (TEXT * [], COUNT) { }

/*-h-    DIRECTORY_OPTION_FV  (FIELD * owner_field)
 */

DIRECTORY_OPTION_FV::DIRECTORY_OPTION_FV (FIELD *owner_field):
                    UNAIDED_FV (owner_field)
    {
    Widget first_button = NULL;
    Widget default_button = NULL;
    Widget options_pulldown_menu = NULL;

    DefineArgs (10);

    TEXT * directory_name = owner_field->args[0];
    TEXT * default_name = owner_field->args[1];
    BOOL default_value = (*default_name != '\0');
    BOOL is_filter = owner_field->initFilter();

    FIELD * owner = this->owner_field;

    INTERFACE  *interface =owner->owner_group->parent_interface;

    FILENAME temp;
    temp = directory_name;

    if (isVariable (directory_name) && temp.exists() && temp.is_dir())
        {
         interface->error_print(ERR_ERROR,"Illegal use of variable reference '%s' as directory name in field labeled '%s'.\n", directory_name, owner_field->label);
         this->error_in_creation = YES;
        }

    if (!temp.exists() || !temp.is_dir())
        {
         this->error_in_creation = YES;
         interface->error_print(ERR_ERROR,"Can't read directory '%s' referenced by field labeled '%s'.\n", directory_name, owner_field->label);
        }

    else
        this->error_in_creation = NO;

    if (!this->error_in_creation)
        {
        NoArgs();
        SetArg (XmNuserData, this);
        options_pulldown_menu = XmCreatePulldownMenu (owner_field->parent,
                           const_cast<char *>("options_pulldown_menu"), args, n);

        DIR *dirp = opendir (temp.name());   // this tilde-expands name
        struct dirent *dp;
        int i = 0;

        errno = 0;
        while (true)
            {
            dp = readdir(dirp);
            if (dp == NULL || errno != 0)
                break;
            if (dp->d_name[0] == '.')
                continue;

            if (is_filter && !(owner_field->matchFilter (dp->d_name)))
                continue;

            OPTION_FILE_DIR *ofd = new OPTION_FILE_DIR (options_pulldown_menu,
                                                        dp->d_name);
            Widget option_button = ofd->widget;
            i++;

            if (default_value)
                {
                if (strcmp (default_name, ofd->label) == 0)
                    {
                    default_button = option_button;
                    option_default_button = option_button;
                    }
                }

            if (!first_button)
                first_button = option_button;
            }
/*		if (errno != 0)
		{
			char szError[1024];
			strerror_r(errno, szError, 1024);
			fprintf(stderr, "DIRECTORY_OPTION_FV() : readdir_r error: errno #%d, %s\n", errno, szError);
        }
 */
        closedir (dirp);

        // If the directory was empty
        if (i == 0)
            {
            // If a printer (e.g. LTX_PRINTER) was specified in .uic file
            if(default_value)
                {
                OPTION_FILE_DIR *ofd = new OPTION_FILE_DIR (options_pulldown_menu,
                                                       default_name);
                Widget option_button = ofd->widget;
                if (!first_button)
                    first_button = option_button;
                }
            else // give an error
                {
                this->error_in_creation = YES;
                interface->error_print(ERR_ERROR,
                    "Directory %s is empty and no default name is specified in %s file\n",
                    directory_name, interface->configFileUsed() );
                }
            }

        if (is_filter)
            this->error_in_creation = owner_field->checkFilter (first_button);
        }


        this->value_widget = createOptionMenu (this, options_pulldown_menu,
                                               first_button, default_button,
                                               owner_field,
                                               this->error_in_creation);

    }

/*-h-*/
VOID  DIRECTORY_OPTION_FV::initDefault()
    {
    if (!owner_field->show_default || error_in_creation ||
        !option_default_button)
        return;

    XtVaSetValues (this->value_widget, XmNmenuHistory, option_default_button,
                   NULL);
    }

/*-h-   Widget createOptionMenu (creator, pulldown, first_button,
 *                             default_button, owner_field, error)
 *      XtPointer creator        -- object creating the menu
 *      Widget pulldown          -- the items in the menu
 *      Widget first_button      -- default selection if not specified
 *      Widget default_button    -- the specified default selection
 *      FIELD *owner_field       -- field containing the option button
 *      BOOL error               -- previous error in creation
 *
 *  Creates the options button for an options menu.  Returns the address
 *  of the created widget.  This function was introduced to eliminate some
 *  redundancy in the constructors for OPTION_FV, FILELIST_OPTION_FV, and
 *  DIRECTORY_OPTION_FV.
 */

Widget createOptionMenu (XtPointer creator, Widget pulldown, Widget first_button,
                         Widget default_button, FIELD *owner_field,
                         BOOL error)
    {
    DefineArgs (10);
    if (!error)
        {
        NoArgs ();
        SetArg (XmNsubMenuId, pulldown);
        SetArg (XmNuserData, creator);
        XmString str = XmStringCreate (const_cast<char *>(""), XmSTRING_DEFAULT_CHARSET);
        SetArg (XmNlabelString, str);
        Widget options_menu = XmCreateOptionMenu (owner_field->parent, const_cast<char *>("options_menu"), args, n);
        XtManageChild (options_menu);
        XmStringFree (str);

        NoArgs ();
        if (default_button)
            first_button = default_button;
        SetArg (XmNmenuHistory, first_button);
        SetValues (options_menu);
        return options_menu;
        }
    else
        {
        NoArgs ();
        XmString str = XmStringCreate (const_cast<char *>("!error-in-option!"), XmSTRING_DEFAULT_CHARSET);
        SetArg (XmNlabelString, str);
        SetArg (XmNuserData, creator);
        Widget label = XmCreateLabel (owner_field->parent, const_cast<char *>("field_text"), args, n);
        XmStringFree (str);
        return label;
        }
    }

/*-h-   BOOL returnOptionValue (value_widget, buffer, error)
 *      Widget value_widget    -- widget from which value is obtained
 *      TEXT buffer[]          -- buffer to place value in
 *      BOOL error             -- previous error in creation
 *
 *  Called by DIRECTORY_OPTION_FV::value and FILELIST_OPTION_FV::value to
 *  recover value of selection from the options menu.  This function was
 *  introduced to eliminate some redundancy.
 */

BOOL returnOptionValue (Widget value_widget, TEXT buffer[], BOOL error)
    {
    DefineArgs (10);

    if (!error)
        {
        Widget menu_history;
        SetArg (XmNmenuHistory, &menu_history);
        GetValues (value_widget);
        OPTION_FILE_DIR *option;
        NoArgs();
        SetArg (XmNuserData, &option);
        GetValues (menu_history);
        strcpy (buffer, option->label);
        return YES;
        }
    else
        strcpy (buffer, "");

    return NO;
}



/*-h- BOOL DIRECTORY_OPTION_FV::value (TEXT buffer[])
 */

BOOL DIRECTORY_OPTION_FV::value (TEXT buffer [])
    {

    return returnOptionValue (this->value_widget, buffer,
                              this->error_in_creation);
    }


/*-h-*/

PRINTER_LIST_FV::PRINTER_LIST_FV (FIELD *owner_field):
  UNAIDED_FV (owner_field)
{
    DefineArgs (10);

    char** printers;
    int default_printer_pos;
    int count = ltxprint_printers(&printers, &default_printer_pos);
    --default_printer_pos;

    Widget options_pulldown_menu;
    option_default_button = NULL;

    NoArgs();
    SetArg (XmNuserData, this);
    options_pulldown_menu = XmCreatePulldownMenu (owner_field->parent,
                                                  const_cast<char *>("printer_list_pulldown_menu"),
                                                  args, n);
    for (int i = 0; i < count; ++i)
    {
        OPTION_FILE_DIR *ofd = new OPTION_FILE_DIR (options_pulldown_menu,
                                                    printers[i]);
        if (default_printer_pos == i)
            option_default_button = ofd->widget;
    }

    for (int j = 0; j < count; j++)
        free (printers[j]);
    free(printers);

    this->error_in_creation = (count == 0);


    this->value_widget = createOptionMenu (this, options_pulldown_menu,
                                           option_default_button, NULL,
                                           owner_field,
                                           this->error_in_creation);
}


void PRINTER_LIST_FV::apply_args (TEXT * [], COUNT) { }


/*-h-*/
VOID  PRINTER_LIST_FV::initDefault()
    {
    }

/*-h- BOOL PRINTER_LIST_FV::value (TEXT buffer[])
 */

BOOL PRINTER_LIST_FV::value (TEXT buffer [])
{

    return returnOptionValue (this->value_widget, buffer,
                              this->error_in_creation);
}


/*-h-*/
void ok_aid_pathname_CB (Widget dialog, XtPointer, XmFileSelectionBoxCallbackStruct *str)
{
//  NOTE: 96-01-11 dpt  Fixed derefence of ptr when strrchr fails to find slash.
    TRACE trace = "void ok_aid_pathname_CB (Widget dialog, XtPointer, XmFileSelectionBoxCallbackStruct *str)";

    PATHNAME_FV * field_value;
    XmString dirMask;

    DefineArgs (10);
    SetArg (XmNuserData, &field_value);
    SetArg (XmNdirMask, &dirMask);
    GetValues (dialog);

    TEXT *answer;
    XmStringGetLtoR (str->value, XmSTRING_DEFAULT_CHARSET, &answer);

    NoArgs ();
    SetArg (XmNvalue, answer);
    SetValues (field_value->text_widget);

    // set the filter_string member to the current filter. It can be used
    // on later invocation.
    TEXT *filter;
    XmStringGetLtoR (dirMask, XmSTRING_DEFAULT_CHARSET, &filter);
    field_value->owner_field->filter_string = filter;

    XtDestroyWidget (dialog); // a new dialog is created on every button push (yuk!)
}

/*-h-*/
void cancel_aid_pathname_CB (Widget dialog, XtPointer, XtPointer)
{
    TRACE trace = "void cancel_aid_pathname_CB (Widget dialog, XtPointer, XtPointer)";

    XtDestroyWidget (dialog); // a new dialog is created on every button push (yuk!)
}

/*-h-*/
void aid_pathname_CB (Widget widget, PATHNAME_FV * field_value, XmAnyCallbackStruct *)
{
    //must add two different hourglasses to cover entire application
    //widget including this dialog
    Widget shellW,topW;
    for(shellW = widget; !XtIsShell(shellW); shellW = XtParent(shellW))
        ;
    put_hourglass(shellW);
    for(topW = widget; !XtIsTopLevelShell(topW); topW = XtParent(topW))
        ;
    put_hourglass(topW);


    TRACE trace = "void aid_pathname_CB (Widget, PATHNAME_FV * field_value, XmAnyCallbackStruct *)";
    XmString dstring;
    XmString pstring;
    TEXT dir[SYNTAX_LEN];
    TEXT pattern[SYNTAX_LEN];



    DefineArgs (10);
    SetArg (XmNuserData, field_value);

    TEXT *filter_string = field_value->owner_field->filter_string;
    if (filter_string)
        {
        FILENAME fn;
	fn = filter_string;
        fn.leaf (pattern);
        fn.path (dir, YES);
        dstring = XmStringCreateSimple (dir);
        pstring = XmStringCreateSimple (pattern);
        SetArg (XmNdirectory, dstring);
        SetArg (XmNpattern, pstring);
        }

    if (field_value->owner_field->dir_switch)
        {
        SetArg (XmNfileTypeMask, XmFILE_DIRECTORY);
        SetArg (XmNfileFilterStyle, XmFILTER_HIDDEN_FILES);
        }

    Widget fsd = XmCreateFileSelectionDialog (widget, const_cast<char *>("fsd"), args, n);

    //disable the help button, when we don't intend to put up help
    XtUnmanageChild(XmFileSelectionBoxGetChild(fsd, XmDIALOG_HELP_BUTTON));

    XtAddCallback (fsd, XmNokCallback,     (XtCallbackProc)ok_aid_pathname_CB,     NULL);
    XtAddCallback (fsd, XmNcancelCallback, (XtCallbackProc)cancel_aid_pathname_CB, NULL);

    if (filter_string)
        {
        XmStringFree (dstring);
        XmStringFree (pstring);
        }

	NoArgs();
	SetArg (XmNtitle, field_value->owner_field->label);
	SetValues (XtParent (fsd));


    XtManageChild (fsd);

    // take both hourglasses out
    take_hourglass(shellW);
    take_hourglass(topW);
};


/*-h-*/
CTOR PATHNAME_FV::PATHNAME_FV (FIELD * owner_field) : AIDED_FV (owner_field)
    {
    TRACE trace = "CTOR PATHNAME_FV::PATHNAME_FV (FIELD * owner_field)";
    if (!ltx_debug ("oldMore"))
        {
        char fullpath[MAXPATHLEN];
        char *ptr;

        // When the filename has no slash, construct the full path
        if (!strchr(owner_field->args[0], '/'))
            {
            if (!getcwd (fullpath, MAXPATHLEN))
                fullpath[0] = '\0';
            else if (fullpath[strlen (fullpath)-1] != '/')
                strcat (fullpath, "/");
            strcat (fullpath, owner_field->args[0]);
            ptr = fullpath;
            }
        else
            ptr = owner_field->args[0];

        short columns = strlen(ptr) + 5;

        this->value_widget = this->text_widget =
            XtVaCreateWidget ("field_text",
                              xmTextWidgetClass, owner_field->parent,
                              XmNvalue, ptr,
                              XmNcolumns, columns,
                              NULL);
        XmTextSetInsertionPosition(this->text_widget,
                                   XmTextGetLastPosition(this->text_widget));
        XtAddCallback (this->label_widget, XmNactivateCallback,
                       (XtCallbackProc)aid_pathname_CB, (XtPointer)this);

        }
    else
        {
        DefineArgs (10);

        NoArgs ();
        Widget value_row = XmCreateRowColumn (owner_field->parent, const_cast<char *>("value_row"),
                                              args, n);
        XtManageChild (value_row);
        this->value_widget = value_row;

        NoArgs ();
        SetArg (XmNvalue, owner_field->args[0]);
        this->text_widget = XmCreateText (value_row, const_cast<char *>("field_text"), args, n);
        XtManageChild (this->text_widget);

        NoArgs ();
        XmString str = XmStringCreate (const_cast<char *>("..."),XmSTRING_DEFAULT_CHARSET);
        SetArg (XmNlabelString, str);
        Widget aid_button = XmCreatePushButton (value_row, const_cast<char *>("pathname_aid_button"),
                                                args, n);
        XtAddCallback (aid_button, XmNactivateCallback,
                       (XtCallbackProc)aid_pathname_CB, (XtPointer)this);
        XtManageChild (aid_button);
        XmStringFree (str);
        }
    }

/*-h-*/
void PATHNAME_FV::apply_args (TEXT * /*args*/[], COUNT /*arg_count*/)
{
    TRACE trace = "PATHNAME_FV::apply_args (TEXT * args[], COUNT /*arg_count*/)";

    if (this->error_in_creation)
        return;
    TEXT buffer[SYNTAX_LEN];
    FIELD * owner = this->owner_field;
    INTERFACE * interface = owner->owner_group->parent_interface;
    sprintf (buffer, owner->args[0], interface->args[0]);

    DefineArgs (10);
    SetArg (XmNvalue, buffer);
    SetValues (this->text_widget);
}

/*-h-*/
BOOL PATHNAME_FV::value (TEXT buffer[])
{
    TRACE trace = "BOOL PATHNAME_FV::value (TEXT buffer[])";
    if (!this->error_in_creation)
        {
        TEXT *buf =  XmTextGetString(this->text_widget);
        strcpy (buffer, buf);
        XtFree(buf);
        return YES;
        }
    strcpy (buffer, "");
    return NO;
}

/*-h-*/

VOID PATHNAME_FV::initDefault ()
    {
    if (!owner_field->show_default || error_in_creation)
        return;

    XmTextSetString (this->text_widget, owner_field->args[1]);
    }

/*-h-*/
CTOR DIRECTORY_FV::DIRECTORY_FV (FIELD * owner_field) : AIDED_FV (owner_field)
{
    TRACE trace = "CTOR DIRECTORY_FV::DIRECTORY_FV (FIELD * owner_field)";

    DefineArgs (10);
    SetArg (XmNvalue, owner_field->args[0]);
    this->value_widget = XmCreateText (owner_field->parent, const_cast<char *>("field_text"), args, n);

    TEXT *directory_name = owner_field->args[0];
    FILENAME temp;
    temp = directory_name;

    // pointer to interface class to be able to call error_print method
    FIELD * owner = this->owner_field;
    INTERFACE * interface = owner->owner_group->parent_interface;


    if (isVariable (directory_name) && temp.exists() && temp.is_dir())
        {
         interface->error_print(ERR_ERROR,"Illegal use of variable reference '%s' as directory  name in field labeled '%s'.\n", directory_name, owner_field->label);
         this->error_in_creation = YES;
        }

    if (!temp.exists() || !temp.is_dir())
        {
        this->error_in_creation = YES;
        interface->error_print(ERR_ERROR,"Can't read directory '%s' referenced by field labeled '%s'.\n",
                               directory_name, owner_field->label);
        NoArgs ();
        this->value_widget = XmCreateLabel (owner_field->parent, const_cast<char *>("!error-in-directory!"), args, n);
        }

    else
        {  // open block
        this->error_in_creation = NO;

	Widget value_row;
	if (ltx_debug ("oldMore"))
	{
        NoArgs ();
        value_row = XmCreateRowColumn (owner_field->parent, const_cast<char *>("value_row"), args, n);
        XtManageChild (value_row);
        this->value_widget = value_row;
	}

        NoArgs ();
        SetArg (XmNvalue, owner_field->args[1]);
        this->text_widget = XmCreateText (ltx_debug ("oldMore") ? value_row : owner_field->parent, const_cast<char *>("field_text"), args, n);
        XtManageChild (this->text_widget);

        NoArgs ();
        //the background color is not good, change to be default
        Pixel bg;
        XtVaGetValues(XtParent(this->value_widget), XmNbackground, &bg, NULL);
        SetArg (XmNbackground, bg);
        Widget dir_selection_box = XmCreateSelectionDialog (this->value_widget, const_cast<char *>("dir_selection_box"), args, n);
        NoArgs ();
	SetArg (XmNtitle, owner_field->label);
	SetValues (XtParent (dir_selection_box));
        XtAddCallback (dir_selection_box, XmNokCallback, (XtCallbackProc)okSB, (XtPointer)this);
        XtUnmanageChild (XmSelectionBoxGetChild (dir_selection_box,
                               XmDIALOG_APPLY_BUTTON));
        //the help button is useless, get rid of it
        XtUnmanageChild(XmSelectionBoxGetChild(dir_selection_box, XmDIALOG_HELP_BUTTON));

	if (ltx_debug ("oldMore"))
	{
        NoArgs ();
        XmString str = XmStringCreate (const_cast<char *>("..."), XmSTRING_DEFAULT_CHARSET);
        SetArg (XmNlabelString, str);
        Widget aid_button = XmCreatePushButton (value_row, const_cast<char *>("dir_aid_button"), args, n);
        XtAddCallback (aid_button, XmNactivateCallback, manageAid, (XtPointer)dir_selection_box);
        XtManageChild (aid_button);
	}
	else
	{
	this->value_widget = this->text_widget;
	XtAddCallback (this->label_widget, XmNactivateCallback, manageAid, (XtPointer)dir_selection_box);
	}

        BOOL is_filter = owner_field->initFilter();

        DIR *dirp = opendir (temp.name());  // temp.name() is tilde-expanded
        struct dirent *dp;

        //A temporary char string array to hold all the file names
        char* file_names[MAX_I_ENTRIES];

        //the item numbers
        int item_num = 0;
        errno = 0;
        while (true)
            {
            dp = readdir(dirp);
            if (dp != NULL || errno != 0)
                break;
            if (item_num == MAX_I_ENTRIES)
                break;
            ltx_debug ("path", "Entry: <%s>\n", dp->d_name);
            if (dp->d_name[0] == '.')
                continue;

            if (is_filter && !(owner_field->matchFilter (dp->d_name)))
                    continue;

            //allocate memory for each file_names item
            file_names[item_num] = new char[strlen(dp->d_name)+1];
       
            strcpy(file_names[item_num], dp->d_name);
            item_num++;
            }

/*		if (errno != 0)
		{
			char szError[1024];
			strerror_r(errno, szError, 1024);
			fprintf(stderr, "DIRECTORY_FV() : readdir_r error: errno #%d, %s\n", errno, szError);
        }
*/
        closedir (dirp);

        //the following codes order the entries alphabetically
        qsort(file_names, item_num, sizeof(char *), ascii_qsort);

        XmString entries[MAX_I_ENTRIES];

        //write it back to the entries
        for (int li = 0; li < item_num; li++)
            {
            //create XmString using the filenames
            entries[li] = XmStringCreate (file_names[li],XmSTRING_DEFAULT_CHARSET);
            //free memory for each file_names item
            delete [] file_names[li];
            }

        if (is_filter)
            this->error_in_creation = owner_field->checkFilter (item_num);

        if (!(this->error_in_creation))
            {
            NoArgs ();
            SetArg (XmNlistItems, entries);
            SetArg (XmNlistItemCount, item_num);
            SetValues (dir_selection_box);

            for (int j = 0; j < item_num; j++)
                XmStringFree (entries[j]);
            }
        else
            {
            NoArgs ();
            this->value_widget = XmCreateLabel (owner_field->parent, const_cast<char *>("!error-in-directory!"), args, n);
            }
        }  // close block
}

/*-h-*/
void DIRECTORY_FV::apply_args (TEXT * /*args*/[], COUNT /*arg_count*/)
{
    TRACE trace = "DIRECTORY_FV::apply_args (TEXT * args[], COUNT /*arg_count*/)";

    if (this->error_in_creation)
        return;
    TEXT buffer[SYNTAX_LEN];
    FIELD * owner = this->owner_field;
    INTERFACE * interface = owner->owner_group->parent_interface;
    sprintf (buffer, owner->args[0], interface->args[0]);

    DefineArgs (10);
    SetArg (XmNvalue, buffer);
    SetValues (this->text_widget);
}

/*-h-*/
BOOL DIRECTORY_FV::value (TEXT buffer[])
{
    TRACE trace = "BOOL DIRECTORY_FV::value (TEXT buffer[])";

    if (!this->error_in_creation) // no error during creation?
        {
        TEXT *buf =  XmTextGetString(this->text_widget);
        strcpy (buffer, buf);
        XtFree(buf);
        return YES;
        }
    else // since error in creation, return null string
        strcpy (buffer, "");
    return NO;
}

/*-h-*/
VOID DIRECTORY_FV::initDefault()
    {
    if (!owner_field->show_default || error_in_creation)
        return;

    XmTextSetString (this->text_widget, owner_field->args[1]);
    }


/*-h-    POPUP_FV (owner_field)
 *      FIELD *owner_field
 *
 *  Represents a dialog field 'owner_field' with an f.popup function.
 *  The convention is that the default argument is argument 2, DN_FD_DEF,
 *  and will always be present even if only "".  This has the affect of
 *  clearing the dialog 1 text field when no default argument.  There must
 *  be agreement among this function, GROUP_DEFN::buildDynamicArgv and
 *  Popup::getPopupInformation on the position and handling of the default
 *  argument.  The constant DN_FD_DEF defined in interface.hxx is designed to
 *  obtain consistency with  regard to the index of the default argument.
 *  The following syntax is assumed:
 *    f.popup popup-name [key-argument [[default-arg or ""] other-args...]]]
 */
CTOR POPUP_FV::POPUP_FV (FIELD * owner_field): AIDED_FV (owner_field)
    {
    DefineArgs (10);
    posted = NO;
    TEXT * popup_name = owner_field->args[0];
    INTERFACE *interface = owner_field->owner_group->parent_interface;
    GROUP_DEFN *defn = interface->find (popup_name);


    if (!defn)
        {
        interface->error_print(ERR_ERROR," Popup '%s' not defined.\n", popup_name);
        this->error_in_creation = YES;
        }
    else if (strcmp (defn->class_name(), "POPUP_DEFN") != 0)
        {
       interface->error_print(ERR_ERROR," '%s' does not denote a popup.\n", popup_name);
        this->error_in_creation = YES;
        }
    else
        this->error_in_creation = NO;

    if (!this->error_in_creation)
        {
        owner_field->popup = this;
        NoArgs();
        SetArg (XmNvalue, owner_field->args[DN_FD_DEF]);
        this->text_widget = XmCreateText (owner_field->parent, const_cast<char *>("field_text"), args, n);
        XtManageChild (this->text_widget);
        this->value_widget = this->text_widget;
        XtAddCallback (this->label_widget, XmNactivateCallback, popup_field_activate,
                       (XtPointer) defn);
        XtVaSetValues (this->label_widget, XmNuserData, (XtPointer) this, NULL);
        }
    else
        {
        NoArgs();
        XmString str = XmStringCreate (const_cast<char *>("!error_in_popup!"),XmSTRING_DEFAULT_CHARSET);
        SetArg (XmNlabelString, str);
        SetArg (XmNuserData, this);
        this->value_widget = XmCreateLabel (owner_field->parent, const_cast<char *>("field_text"), args, n);
        XmStringFree (str);
        }
    }

/*-h-   POPUP_DEFN *POPUP_FV::getDefn()
 *
 *  Returns the POPUP_DEFN pointer associated with a POPUP_FV.
 */

POPUP_DEFN *POPUP_FV::getDefn ()
    {
    INTERFACE *interface = owner_field->owner_group->parent_interface;
    TEXT *popup_name = owner_field->args[0];
    GROUP_DEFN *defn = interface->find (popup_name);

    if (!defn || strcmp (defn->class_name(), "POPUP_DEFN") != 0)
        return NULL;

    return (POPUP_DEFN *)defn;
    }

/*-h-*/
VOID POPUP_FV::initDefault()
    {
    if (error_in_creation)
        return;

    if (owner_field->show_default || !posted)
        owner_field->popup->initText();

    posted = YES;
    }

/*-h-   VOID initText (pdefn)
 *      POPUP_DEFN *pdefn;
 *
 *  Reinitializes text widget to default string or null string.
 */

VOID POPUP_FV::initText (POPUP_DEFN *pdefn)
    {
    TEXT expanded_arg1[SYNTAX_LEN];
    TEXT expanded_arg[SYNTAX_LEN];
    STS sts;
    POPUP_DEFN *defn;
    TEXT *darg;
    INTERFACE *interface;

    if (!text_widget)
        return;

    darg = owner_field->args[DN_FD_DEF];

    if (!pdefn)
        {

        // if -showdefault switch in effect and no default given,
        // put empty string in text widget
        if (! *darg && owner_field->show_default)
            {
            XmTextSetString (text_widget, const_cast<char *>(""));
            posted = YES;
            return;
            }

        defn = getDefn();
        if (defn)
            {
            interface = owner_field->owner_group->parent_interface;
            defn->setVariables (owner_field);
            interface->processVariableReference (darg, expanded_arg1,
                                               INTERFACE_VARIABLE_STRING,
                                               NULL, interface);
            }
        else
            strcpy (expanded_arg1, darg);

        str_expand_from_env (expanded_arg1, expanded_arg, sts);

        if (!sts.ok())
            XmTextSetString (text_widget, const_cast<char *>(""));
        else
            XmTextSetString (text_widget, expanded_arg);
        return;
        }

    TEXT **argv = pdefn->dynamicArgv;

    if (argv)
        XmTextSetString (text_widget, argv[DN_FD_DEF]);
    else
        XmTextSetString (text_widget, const_cast<char *>(""));
    }

/*-h-*/
BOOL POPUP_FV::value (TEXT buffer[])
    {
    if (!this->error_in_creation)
        {
        TEXT *buf = XmTextGetString (this->text_widget);
        strcpy (buffer, buf);
        XtFree(buf);
        return YES;
        }
    else
        strcpy (buffer, "");
    return NO;
    }


/*-h-*/
void POPUP_FV::apply_args (TEXT **, COUNT)
    {
    if (this->error_in_creation)
        return;
    TEXT *text = XmTextGetString (text_widget);
    if (strcmp (text, owner_field->args[1]) != 0)
        XmTextSetString (text_widget, const_cast<char *>(""));

    XtFree(text);
    }

/*-h-*/
void INTEGER_FV::apply_args (TEXT * [], COUNT) {};

CTOR INTEGER_FV::INTEGER_FV (FIELD * owner_field) : UNAIDED_FV (owner_field)
{
    TRACE trace = "CTOR INTEGER_FV::INTEGER_FV (FIELD * owner_field)";

    this->value_widget =
	XtVaCreateWidget ("field_text", xmTextWidgetClass, owner_field->parent,
			  XmNvalue, owner_field->args[2],
			  NULL);
}

/*-h-*/
BOOL INTEGER_FV::value (TEXT buffer[])
{
    TRACE trace = "BOOL INTEGER_FV::value (TEXT buffer[])";

    TEXT * result = XmTextGetString (this->value_widget);
    int int_result = atoi (result);
    //free result
    XtFree(result);
    int int_min    = atoi (this->owner_field->args[0]);
    int int_max    = atoi (this->owner_field->args[1]);

    Widget message_box = NULL;

    BOOL legal_value = int_result >= int_min && int_result <= int_max;

    if (!legal_value)
        {
        TEXT message[1024];
        sprintf (message, "\
Illegal integer value entered for field \"%s\".\n\
Value entered (%d) must be within the interval [%d .. %d].",
            this->owner_field->label, int_result, int_min, int_max);

        DefineArgs (10);
        XmString str = XmStringCreateLtoR (message, XmSTRING_DEFAULT_CHARSET);
        SetArg (XmNmessageString, str);

        message_box = XmCreateWarningDialog (
            this->owner_field->owner_group->parent_interface->top_level,
            const_cast<char *>("error_message"), args, n);

        // Remove the help button before manage, there's no callback for it.
        XtUnmanageChild(XmMessageBoxGetChild(message_box, XmDIALOG_HELP_BUTTON));

        XtManageChild(message_box);

        XmStringFree (str);
        }
    else {
        TEXT *buf = XmTextGetString(this->value_widget);
        strcpy (buffer, buf);
        XtFree(buf);
    }

    return legal_value;
}

/*-h-*/
VOID INTEGER_FV::initDefault()
    {
    if (!owner_field->show_default || error_in_creation)
        return;

    XmTextSetString (value_widget, owner_field->args[2]);
    }

/*-h-*/
void    REAL_FV::apply_args (TEXT * [], COUNT) {};

CTOR REAL_FV::REAL_FV (FIELD * owner_field) : UNAIDED_FV (owner_field)
{
    TRACE trace = "CTOR REAL_FV::REAL_FV (FIELD * owner_field)";

    this->value_widget =
	XtVaCreateWidget ("field_text", xmTextWidgetClass, owner_field->parent,
			  XmNvalue, owner_field->args[2],
			  NULL);
}

/*-h-*/
BOOL REAL_FV::value (TEXT buffer[])
{
    TRACE trace = "BOOL REAL_FV::value (TEXT buffer[])";

    TEXT * result = XmTextGetString (this->value_widget);
    float flt_result = atof (result);
    //free result
    XtFree(result);
    float flt_min    = atof (this->owner_field->args[0]);
    float flt_max    = atof (this->owner_field->args[1]);

    BOOL legal_value = flt_result >= flt_min && flt_result <= flt_max;

    if (!legal_value)
        {
        TEXT message[SYNTAX_LEN];
        sprintf (message, "\
Illegal real value entered for field \"%s\".\n\
Value entered (%f) must be within the interval [%f .. %f].",
            this->owner_field->label, flt_result, flt_min, flt_max);

        DefineArgs (10);
        XmString str = XmStringCreateLtoR (message, XmSTRING_DEFAULT_CHARSET);
        SetArg (XmNmessageString, str);
        XtManageChild (XmCreateWarningDialog (
            this->owner_field->owner_group->parent_interface->top_level,
            const_cast<char *>("error_message"), args, n));
        XmStringFree (str);
        }
    else {
        TEXT *buf =  XmTextGetString(this->value_widget);
        strcpy (buffer, buf);
        XtFree(buf);
    }

    return legal_value;
}

/*-h-*/
VOID REAL_FV::initDefault()
    {
    if (!owner_field->show_default || error_in_creation)
        return;

    XmTextSetString (value_widget, owner_field->args[2]);
    }



/*-h-*/
void   ERROR_FV::apply_args (TEXT * [], COUNT) {};

CTOR ERROR_FV::ERROR_FV (FIELD * owner_field) : UNAIDED_FV (owner_field)
{
    TRACE trace = "CTOR ERROR_FV::ERROR_FV (FIELD * owner_field)";

    DefineArgs (10);
    XmString str = XmStringCreate (const_cast<char *>("!error!"), XmSTRING_DEFAULT_CHARSET);
    SetArg (XmNlabelString, str);
    this->value_widget = XmCreateLabel (owner_field->parent, const_cast<char *>("field_text"), args, n);
    XmStringFree (str);
}

/*-h-*/
BOOL ERROR_FV::value (TEXT buffer[])
{
    TRACE trace = "BOOL ERROR_FV::value (TEXT buffer[])";

    strcpy (buffer, "");
    return YES;
}































































