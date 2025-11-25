/*  Revision History:
 *
 *  96-04-02   inna     SPR-8599: fixed compiler's warning messages.
 *  95-05-25    shm     Added str and related lines to create_entry() to prevent memory leak
 *  10-Aug-94   alb     added 2nd parameter to create and changed name
 *  06-July-94  alb     used SYNTAX_LEN (interface.hxx) rather than magic
 *                      number for array size
 *  29-May-94   alb     added support for OPTION_FILE_DIR
 *	91-Oct-06  judd		Added support for -help and -result options.
 *	91-Aug-05  judd		Fixed source to prevent new compiler warnings.
 *	??-???-??  judd		Created.
 */

#include <stdio.h>
#include <string.h>

#include <Xm/PushB.h>

#include "include/debug.hxx"
#include "include/widget.h"
#include "option.hxx"
#include "interface/indentation.hxx"

/*-h-*/
void OPTION::print ()
{
    TRACE trace = "OPTION::print ()";

    iprintf ("<%s, %s>\n", label, value);
}

/*-h-*/
OPTION::OPTION (GROUP_DEFN * owner_group, TEXT * initial_token) : ENTRY (owner_group)
{
    TRACE trace = "OPTION::OPTION (INTERFACE * parent_interface)";

    this->label = (TEXT *)XtNewString(initial_token);

    TEXT token[SYNTAX_LEN];
    owner_group->parent_interface->configuration_file->get_token (token, NO);

    this->value = (TEXT *)XtNewString(initial_token);
    while (token[0] == '-')
	{
	ltx_debug ("args", "Found argument <%s> on button defn; ignoring for now.\n", token);
	if (strcmp (token, "-help") == 0)
	    {
	    owner_group->parent_interface->configuration_file->get_token (token, YES);
	    this->setHelp (token, owner_group->parent_interface);
	    }
	else if (strcmp (token, "-result") == 0)
	    {
	    owner_group->parent_interface->configuration_file->get_token (token,
                                                                      YES);
        XtFree (value);
	    this->value = (TEXT *)XtNewString(token);
	    }
	else
	    {
	    printf ("Unknown option '%s' will be ignored.\n", token);
	    }
	owner_group->parent_interface->configuration_file->get_token (token, NO);
	}

    owner_group->parent_interface->configuration_file->flush_tokens ();

    ltx_debug ("option", "Creating option labeled '%s' with value '%s'\n", label, value);
};

/*-h-*/
OPTION::~OPTION ()
{
    XtFree (this->label);
    XtFree (this->value);
};

/*-h-*/
Widget OPTION::create_entry (Widget parent, Boolean)
{ 

    XmString    str;
    
    DefineArgs (10);

    str = XmStringCreate (this->label, XmSTRING_DEFAULT_CHARSET);
    SetArg (XmNlabelString, str);
//    SetArg (XmNlabelString, XmStringCreate (this->label, XmSTRING_DEFAULT_CHARSET));
    SetArg (XmNuserData, this);
    Widget option_button = XmCreatePushButton (parent, const_cast<char *>("option_button"), args, n);
    XtManageChild (option_button);  
    if (this->hasHelp())
	XtAddCallback (option_button, XmNhelpCallback, interfaceHelpCB, (XtPointer)this);

    XmStringFree(str);
    return option_button;
}; 

/*-h-  
 *   OPTION_FILE_DIR (parent, name)
 *      Widget parent  -- parent which manages the item
 *      TEXT *name     -- a directory or file entry
 *
 *      OPTION_FILE_DIR: option menu pulldown item for FILELIST_OPTION_FV and
 *      DIRECTORY_OPTION_FV field types.
 */

OPTION_FILE_DIR::OPTION_FILE_DIR (Widget parent, TEXT *name)
    { 
    XmString str;
    TEXT *p;
    label = (TEXT *)XtNewString(name);
    p = &label[strlen(label)-1];
    //spr:161388 - Klocwork (ABV.UNKNOWN_SIZE)
    if (strlen(p) > 0)
    {
	if(*p == '\n')
            *p = '\0';
    }
    str = XmStringCreate (name, XmSTRING_DEFAULT_CHARSET);
    DefineArgs (10);
    SetArg (XmNlabelString, str);
    SetArg (XmNuserData, this);
    widget = XmCreatePushButton (parent, const_cast<char *>("option_button"), args, n);
    XmStringFree(str);
    XtManageChild (widget);
    } 

/*-h-  ~OPTION_FILE_DIR()
 */

OPTION_FILE_DIR::~OPTION_FILE_DIR ()
    {
    XtFree (label);
    }

