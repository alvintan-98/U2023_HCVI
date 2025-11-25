/*
  *  field.cxx
 */


/*  Revision History:
 *
 *  99-09-13   yux      Fix MLK problem with the constructor and destructor
 *  99-07-27   yux      Added re_del() call (defined in regex.c) in the destructor
 *                      of FIELD to free compiled_pattern(also defined in regex.c)
 *  97-04-28   shm      Added -password and isPassword(). The rest of code for
 *                      providing a password text widget is in STRING_FV.
 *  96-04-02   inna     SPR-8599: fixed compiler's warning messages.
 *  03-Feb-95   alb     fixed incorrect assignment of max rather than default
 *                      argument to variable for f.integer and f.real
 *  02-Feb-95   alb     added parsing of showdefault switch
 *  18-Nov-94   shm     Added calls to error_print method in INTERFACE class
 *                      which uses ErrorManager class to show the errors.
 *                      Removed fprintf calls.
 *  22-Oct-94   alb     apply_args: look for "%s", not '%' which would find
 *                      unexpanded property variable reference
 *  05-Oct-94   alb     added parsing of -set switch, added getDefinedVariable
 *  04-Oct-94   alb     allowed -match and -nomatch with f.popup
 *  29-Sep-94   alb     use MAX_I_ARGS rather than magic number to count
 *                      field arguments, use XtFree rather than delete in
 *                      constructor.
 *  21-Sep-94   alb     tilde expand function arguments
 *  10-Aug-94   alb     added 2nd parameter to create and changed name
 *  03-Aug-94   alb     FIELD::FIELD - added support for -filter switch
 *  20-July-94  jfs     altered field to use C++ interface to re_comp and
 *                      re_exec
 *  06-July-94  alb     used SYNTAX_LEN (interface.hxx) rather than magic
 *                      numbers for array sizes
 *  16-Jun-94   alb     call processVariableDefinition in constructor
 *  14-Jun-94   alb     initialize popup member in constructor
 *  08-Jun-94   alb     added support for f.popup used as a field in a dialog
 *  05-Jun-94   alb     changed -filter to -match, added -nomatch, supported
 *                      -nomatch.  Added testing on filter sense in matchFilter
 *  01-Jun-94   alb     added filter support
 *  29-May-94   alb     added support for f.filelist_option and
 *                      f.pathname_option
 *  25-May-94   alb     accept "f.options" as well as "f.option"
 *  94-May-16   alb     added sts argument to str_expand_from_env call
 *  94-May-13   alb     added parsing of -leftjustify and -rightjustify
 *  94-May-04  alski    Expanded all arguments.
 *	91-Oct-28  judd		FIELD_VALUE's 'create' member inside CTORs now.
 *	91-Oct-27  judd		Creation of label moved to FIELD_VALUE.
 *	91-Oct-27  judd		Rearranged code.  Added names to -h- line.
 *	91-Oct-06  judd		Added support for -help and -format options.
 *	??-???-??  judd		Created.
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <Xm/Xm.h>
#include <Xm/Label.h>

#include "include/debug.hxx"
#include "include/help.hxx"
#include "include/regex.h"
#include "include/filename.hxx"
#include "field_value.hxx"
#include "include/ltx_std.hxx"
#include "util/ltx_trans_path.h"

// defining next symbol causes full expansion of variables in scope of -set
// with full expansion "-set /path/%s:file", #file# == /path/<value>
// without full expansion "-set /path/%s:file", #file# == <value>
// as is always the case with "-format /path/%s:file"
// full expansion is never done in scope of -format
#define SET_SWITCH_FULL_EXPAND

/*-h-	FIELD::FIELD (GROUP_DEFN * owner_group, TEXT * initial_token)
 */
FIELD::FIELD (GROUP_DEFN * owner_group, TEXT * initial_token)
           : ENTRY (owner_group)
{
    TRACE trace = "FIELD::FIELD (GROUP_DEFN * owner_group, TEXT * initial_token)";
    // padding = YES: right justify labels and buttons that contain them by default
    // padding = NO: left justify labels and buttons that contain them by default
    // current default is YES, set in GROUP_DEFN constructor, group_defn.cxx

    this->filter_string = NULL;
    this->filter_sense = YES;
    this->dir_switch = NO;
    this->set_switch = NO;
    this->padding = owner_group->getPad();
    this->popup = NULL;
    this->label = (TEXT *)XtNewString(initial_token);
    this->defined_variable = NULL;
    this->show_default = NO;
    this->password = NO;
    Boolean dynamic = False;
    Boolean format_switch = False;

    TEXT ffilter[SYNTAX_LEN];  // argument of -match/-nomatch
    TEXT pfilter[SYNTAX_LEN];  // argument of -filter
    TEXT token[SYNTAX_LEN];
    TEXT    szExpandedArg [SYNTAX_LEN];
    TEXT variable_name[SYNTAX_LEN];
    STS sts;
    int dindex = 1;


    ffilter[0] = '\0';
    pfilter[0] = '\0';
    variable_name[0] = '\0';

    TOKEN_FILE * tokens = this->owner_group->parent_interface->configuration_file;

    this->format = (TEXT *)XtNewString("%s ");

    tokens->get_token (token, YES);
    while (token[0] == '-')
	{
	if (strcmp (token, "-help") == 0)
	    {
	    owner_group->parent_interface->configuration_file->get_token (token, YES);
	    this->setHelp (token, owner_group->parent_interface);
	    }
	else if (strcmp (token, "-format") == 0)
	    {
        format_switch = True;
	    owner_group->parent_interface->configuration_file->get_token (token,
                                                                      YES);
        XtFree(format);
        this->format = (TEXT *)XtNewString
                       (processVariableDefinition(owner_group->parent_interface,
                                                  token, variable_name));
        if (this->set_switch)
            {
             owner_group->parent_interface->error_print(ERR_WARNING,"-set switch ignored within %s, field %s\n", owner_group->name, initial_token );
            this->set_switch = NO;
            }
	    }

	else if (strcmp (token, "-set") == 0)
	    {
        this->set_switch = YES;
	    owner_group->parent_interface->configuration_file->get_token (token, YES);
        if(!format_switch)
            {
            XtFree(format);
            this->format = (TEXT *)XtNewString
                (processVariableDefinition(owner_group->parent_interface,
                                           token, variable_name));
            }
        else
            {
             owner_group->parent_interface->error_print(ERR_ERROR," -set switch ignored  within %s, field %s\n",owner_group->name, initial_token );
            this->set_switch = NO;
            }
	    }

	else if (strcmp (token, "-leftjustify") == 0)
	    {
	    this->padding = NO;
	    }
	else if (strcmp (token, "-rightjustify") == 0)
	    {
	    this->padding = YES;
	    }
    else if (strcmp (token, "-match") == 0 || strcmp (token, "-nomatch") == 0)
        {
        if (strcmp (token, "-nomatch") == 0)
            this->filter_sense = NO;
        owner_group->parent_interface->configuration_file->get_token (token, YES);
        strcpy (ffilter, token);
        }
    else if (strcmp (token, "-filter") == 0)
        {
        owner_group->parent_interface->configuration_file->get_token (token, YES);
        strcpy (pfilter, token);
        }
    else if (strcmp (token, "-dir") == 0)
        {
        this->dir_switch = YES;
        }
     else if (strcmp (token, "-dynamic") == 0)
        {
        dynamic = True;
        }
    else if (strcmp (token, "-password") == 0)
	{
	password = YES;
	}
    else if (strcmp (token, "-showdefault") == 0)
        {
        this->show_default = YES;
        }
	else
	    {
          owner_group->parent_interface->error_print(ERR_ERROR,"Unknown switch '%s' ignored within %s, field %s\n", token, owner_group->name, initial_token);
	    }
	tokens->get_token (token, YES);
	}

    this->function = (TEXT *)XtNewString(token);
    if (strcmp (this->function, "f.popup") == 0)
        dynamic = True;

    if (variable_name[0] && !this->defined_variable)
        this->defined_variable = (TEXT *)XtNewString(variable_name);

    if (ffilter[0] != '\0')
        {
        if ((strcmp (this->function, "f.directory") == 0) ||
            (strcmp (this->function, "f.directory_option") == 0) ||
            (strcmp (this->function, "f.directory_options") == 0) ||
            (strcmp (this->function, "f.filelist") == 0) ||
            (strcmp (this->function, "f.filelist_option") == 0) ||
            (strcmp (this->function, "f.filelist_options") == 0) ||
            (strcmp (this->function, "f.popup") == 0))
            {
            XtFree(this->filter_string);
            this->filter_string = (TEXT *)XtNewString(ffilter);
            }
        else
            {
            if (this->filter_sense)
                owner_group->parent_interface->error_print(ERR_WARNING," -match switch ignored within %s, field %s\n", owner_group->name, initial_token );
            else
               owner_group->parent_interface->error_print(ERR_WARNING," -nomatch switch ignored within %s, field %s\n", owner_group->name, initial_token );
           }

        }

    if (pfilter[0] != '\0')
        {
        if (strcmp (this->function, "f.pathname") != 0)
           owner_group->parent_interface->error_print(ERR_WARNING," -filter switch ignored within %s, field %s\n", owner_group->name, initial_token);
        else
            {
            XtFree(this->filter_string);
            this->filter_string = (TEXT *)XtNewString(pfilter);
            }
        }

    if (this->dir_switch && (strcmp (this->function, "f.pathname") != 0))
           owner_group->parent_interface->error_print(ERR_WARNING," -dir switch ignored within %s, field %s\n", owner_group->name, initial_token);


    for (int i = 0; i < MAX_I_ARGS; i++)
        {
        tokens->get_token (token, NO);

        // defer argument expansion of arguments for dynamic components
        if (dynamic)
            {
            this->args[i] = (TEXT *)XtNewString(token);
            continue;
            }
        str_expand_from_env (token, szExpandedArg, sts);
        this->args[i] = (TEXT *)XtNewString(expand_tilde_name(szExpandedArg));
        };

    // assign default value to variable if any unless dynamic in which
    // case assignment is deferred because value is not expanded yet.

    if (strcmp (this->function, "f.integer") == 0 ||
       (strcmp (this->function, "f.real")    == 0))
        dindex = 2;

    if (configVariable && (args[dindex][0] != '\0') && !dynamic)
        configVariable->value (this->args[dindex]);

    tokens->flush_tokens ();

    if (ltx_debug ("field"))
        this->print ();

    TEXT *new_arg_name;
    TEXT *new_arg_key;
    TEXT *new_arg_def;

//                TRANSLATION FROM A NON-DYNAMIC TO A DYNAMIC COMPONENT
//--------------------------------------------------------------------------------
// f.filelist               file default-arg   |  --> this
// #arg                      0       1         |
// f.popup    __fileList__  file default-arg   |  <-- becomes this
// #arg            0         1       2         |
//            --------------------------------------------------
// f.directory                    directory   default-arg   |  --> this
// #arg                               0           1         |
// f.popup    __directoryList__   directory   default-arg   |  <-- becomes this
// #arg                0              1          2          |
//----------------------------------------------------------------------------------

    if (dynamic)
        {
        if (strcmp (this->function, "f.popup") == 0)
            return;
        else if (strcmp (this->function, "f.filelist") == 0)
            new_arg_name = (TEXT *)XtNewString("__fileList__");
        else if (strcmp (this->function, "f.directory") == 0)
            new_arg_name = (TEXT *)XtNewString("__directoryList__");
        else
            {
              owner_group->parent_interface->error_print(ERR_ERROR,"-dynamic switch ignored within %s, field %s\n", owner_group->name, initial_token );
            return;
            }

        XtFree (this->function);
        this->function = (TEXT *)XtNewString("f.popup");
        new_arg_key = (TEXT *)XtNewString(this->args[0]);
        new_arg_def = (TEXT *)XtNewString(this->args[1]);

        XtFree (this->args[DN_FD_NAME]);
        this->args[DN_FD_NAME] = new_arg_name;

        XtFree (this->args[DN_FD_KEY]);
        this->args[DN_FD_KEY] = new_arg_key;

        XtFree (this->args[DN_FD_DEF]);
        this->args[DN_FD_DEF] = new_arg_def;
        } // if dynamic
}

/*-h-	FIELD::~FIELD ()
 */
FIELD::~FIELD ()
{
    TRACE trace = "FIELD::~FIELD ()";

    XtFree(label);
    XtFree(format);
    XtFree(function);;
    XtFree(filter_string);
    XtFree(defined_variable);
    for (int i = 0; i < MAX_I_ARGS; i++)
        XtFree (args[i]);
    re_del();
};

//-h-  BOOL   FIELD::isPassword()
BOOL   FIELD::isPassword()
    {
    if (password)
	return YES;
    else
	return NO;
    }

/*-h-	void FIELD::print ()
 */
void FIELD::print ()
{
    TRACE trace = "FIELD::print ()";

    iprintf ("<%s, %s, %s, %s>\n", label, format, function, args[0]);
}

/*-h-	Widget FIELD::create_entry (Widget parent)
 */
Widget FIELD::create_entry (Widget parent, Boolean)
{
    TRACE trace = "FIELD::create (Widget parent)";
    this->parent = parent;

    typedef enum
	{
	    _OPTION, _SELECTION, _FILELIST, _INTEGER, _REAL, _LABEL,
	    _PATHNAME, _DIRECTORY, _STRING, _FILELIST_OPTION,
        _DIRECTORY_OPTION, _PRINTER_LIST, _POPUP, _ERROR
	} FIELD_TYPE;

    FIELD_TYPE field_type =
        (strcmp (this->function, "f.string")     == 0) ? _STRING    :
        (strcmp (this->function, "f.real")       == 0) ? _REAL      :
        (strcmp (this->function, "f.option")     == 0 ||
         strcmp (this->function, "f.options") == 0) ? _OPTION    :
        (strcmp (this->function, "f.selection")  == 0) ? _SELECTION :
        (strcmp (this->function, "f.filelist")   == 0) ? _FILELIST  :
        (strcmp (this->function, "f.pathname")   == 0) ? _PATHNAME  :
        (strcmp (this->function, "f.label")      == 0) ? _LABEL     :
        (strcmp (this->function, "f.directory")  == 0) ? _DIRECTORY :
        (strcmp (this->function, "f.integer")    == 0) ? _INTEGER   :
        (strcmp (this->function, "f.filelist_option") == 0 ||
         strcmp (this->function, "f.filelist_options") == 0) ? _FILELIST_OPTION :
        (strcmp (this->function, "f.directory_option") == 0 ||
         strcmp (this->function, "f.directory_options") == 0) ? _DIRECTORY_OPTION :
        (strcmp (this->function, "f.printer_list")    == 0) ? _PRINTER_LIST :
        (strcmp (this->function, "f.popup")      == 0) ? _POPUP : _ERROR;
    if (field_type == _ERROR)
        owner_group->parent_interface->error_print(
            ERR_ERROR,
            " Function '%s' is invalid within the dialog '%s'.\n",
            this->function, this->owner_group->name);

    switch (field_type)
        {
        case _STRING     : this->value = new STRING_FV    (this); break;
        case _OPTION     : this->value = new OPTION_FV    (this); break;
        case _SELECTION  : this->value = new SELECTION_FV (this); break;
        case _FILELIST   : this->value = new FILELIST_FV  (this); break;
        case _PATHNAME   : this->value = new PATHNAME_FV  (this); break;
        case _LABEL      : this->value = new LABEL_FV     (this); break;
        case _DIRECTORY  : this->value = new DIRECTORY_FV (this); break;
        case _REAL       : this->value = new REAL_FV      (this); break;
        case _INTEGER    : this->value = new INTEGER_FV   (this); break;
        case _FILELIST_OPTION : this->value = new FILELIST_OPTION_FV (this); break;
        case _DIRECTORY_OPTION : this->value = new DIRECTORY_OPTION_FV (this); break;
        case _PRINTER_LIST : this->value = new PRINTER_LIST_FV (this); break;
        case _POPUP      : this->value = new POPUP_FV     (this); break;
        case _ERROR      : this->value = new ERROR_FV     (this); break;
        }

    XtManageChild (this->value->value_widget);
//  XmAddTabGroup (this->value->value_widget);

    if (this->hasHelp ())
        {
	TEXT buffer[1024];
	sprintf (buffer, "UserConfig,%s", this->storedText);
	TEXT *sz = (TEXT *)XtNewString(buffer);
        helpMgr->setWidgetHelp (this->value->value_widget, sz);
	helpMgr->setWidgetHelp (this->value->label_widget, sz);
	}
    //	XtAddCallback (this->value->value_widget, XmNhelpCallback, interfaceHelpCB, (XtPointer)this);

    return NULL; // The virtual 'create' at the ENTRY level returns Widget
                 // for menu_defn purposes unfortunately.  This is probably
                 // wrong.
};

/*-h-	void FIELD::apply_args (TEXT * arguments[], COUNT arg_count)
 */
void FIELD::apply_args (TEXT * arguments[], COUNT arg_count)
{
    TRACE trace = "void FIELD::apply_args (TEXT * arguments[], COUNT arg_count)";

    // formerly, strchr (this->args[0], '%'), but this also finds
    // unexpanded property variables
    if (strstr (this->args[0], "%s"))
        this->value->apply_args (arguments, arg_count);
};

/*-h-	BOOL FIELD::format_value (TEXT buffer[])
 */
BOOL FIELD::format_value (TEXT buffer[])
{
    TRACE trace = "BOOL FIELD::format_value (TEXT buffer[])";

    TEXT answer[SYNTAX_LEN];

    BOOL ok = this->value->value (answer);
    if (ok)
        {
        // assign value to variable if it exists
#ifdef SET_SWITCH_FULL_EXPAND
        if (this->set_switch) // -set: whole format string assigned to variable
            {
            TEXT lbuffer[SYNTAX_LEN];
            sprintf (lbuffer, this->format, answer);
            strcpy (answer, lbuffer);
            }
#endif
        if (configVariable)
            configVariable->value (answer);
        if (!this->set_switch)   // -set does not generate syntax
            sprintf (buffer, this->format, answer);
        else
            strcpy (buffer, "");
        }
    return ok;
}

/*-h- set_variable()
 *
 *  Used to assign values to variables for use by a dynamic popup which shares
 *  a dialog with a field that has a variable definition.  The value must be set befor
 *  the dialog's OK button is clicked.  format_value above is called too late.
 *  Returns YES if a variable is set and NO if not.
 */

BOOL FIELD::set_variable ()
    {
    TEXT buffer[SYNTAX_LEN];
    TEXT answer[SYNTAX_LEN];
    BOOL def = NO;

    if (!configVariable)
        return NO;

    BOOL ok = this->value->value (answer);

    if (ok && getDefinedVariable())
        {
        def = YES;
#ifdef SET_SWITCH_FULL_EXPAND
        if (set_switch) // -set: include whole format string in value
            sprintf (buffer, this->format, answer);
        else           //  -format: include only variable part in value
#endif
            strcpy (buffer, answer);
        configVariable->value (buffer);
        }
    return def;
    }

/*-h- BOOL initFilter ()
 *
 *  Initializes for regular expression matching to support -match and -nomatch
 *  switches.  Returns NO if invalid filter expression or no filter expression.
 */

BOOL FIELD::initFilter ()
    {
    TEXT *p;

    if (filter_string == NULL)
        return NO;

    p = re_comp (filter_string);
    if (p)
        {
          owner_group->parent_interface->error_print(ERR_WARNING,"Invalid filter expression '%s' in field labeled %s. Ignored\n",filter_string, label);
         owner_group->parent_interface->error_print(ERR_ERROR,"Error message from OS: %s\n", p);
        return NO;
        }
    return YES;
    }


/*-h-   BOOL matchFilter (string)
 *      TEXT *string            -- string to match
 *
 *  Returns YES if regular expression match on filter string for field, if
 *  the filter_sense is YES. Returns YES if no match and
 *  filter_sense is NO.  Returns NO if result of match does not match filter
 *  sense.
 */

BOOL FIELD::matchFilter (TEXT *string)
    {
    BOOL res;
    res = (re_exec (string) == 1);
    return (res == filter_sense);
    }

/*-h-   BOOL checkFilter (first_button)
 *      Widget first_button;
 *
 *  Issues error message and returns YES if first_button is NULL
 *  indicating that no entry matched a filter expression.
 */

BOOL FIELD::checkFilter (Widget first_button)
    {
    if (first_button == NULL)
        {
          owner_group->parent_interface->error_print(ERR_ERROR,"no entry matched filter expression '%s' in field labeled %s\n", filter_string, label);
        return YES;
        }
    return NO;
    }

/*-h-   BOOL checkFilter (number)
 *      INT number   -- number of entries
 *
 *  Issues error message and returns YES if number is zero
 *  indicating that no entry matched a filter expression.
 */

BOOL FIELD::checkFilter (INT number)
    {
    if (number == 0)
        {
          owner_group->parent_interface->error_print(ERR_ERROR,"no entry matched filter expression '%s' in field labeled %s\n",filter_string, label);
        return YES;
        }
    return NO;
    }







