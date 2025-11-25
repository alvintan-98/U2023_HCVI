/*
  *    group_defn.cxx
 */


/* Revision History
 *
 *  96-04-02   inna     SPR-8599: fixed compiler's warning messages.
 *  10-Feb-95   alb     see PURIFY
 *  17-Jan-95   alb     check for EOF in parse() to avoid infinite loop
 *  18-Nov-94   shm     Added calls to error_print method of INTERFACE class
 *                      which uses ErrorManager class to show the errors. Removed
 *                      fprintf statements.
 *  27-Sep-94   alb     initialized dynamicArgv member in constructor, added
 *                      buildDynamicArgv, freeDynamicArgv
 *  03-Jun-94   alb     initialized leadSyntax member in constructor, free
 *                      value in destructor.
 *  94-May-13   alb     added parsing of justify options
 */

// #include <libc.h>

#include "include/debug.hxx"
#include "entry.hxx"
#include "interface/indentation.hxx"
#include "include/filename.hxx"

/*-h-
 */
GROUP_DEFN::GROUP_DEFN (INTERFACE * parent_interface)
{
    TRACE trace = "GROUP_DEFN::GROUP_DEFN ()";

    this->parent_interface = parent_interface;
    leadSyntax = NULL; 
    dynamicArgv = NULL; 
    extra_arg = NULL;  
    // PURIFY: initialize instance_widget member
    instance_widget = NULL;

}

/*-h-
 */
void GROUP_DEFN::parse (Boolean skip_add)
{
    TRACE trace = "void GROUP_DEFN::parse ()";

    TEXT token[256];
    // padding = YES - right justify all labels and buttons that contain them
    // padding = NO  - left justify all labels and buttons that contain them
    padding = YES; 

    TOKEN_FILE * tokens = this->parent_interface->configuration_file;
    tokens->get_token (name, TRUE);

    strcpy (title, name);
    tokens->get_token (token, TRUE);
/*
    if (strcmp(token, "{") != 0 && token[0] != '-')
        {
        strcpy (title, token);
        tokens->get_token (token, TRUE);
        }
*/
    while (token[0] == '-')
	{
	ltx_debug ("args", "Found argument <%s> on group_defn.\n", token);
	if (strcmp ("-help", token) == 0)
	    {
	    this->parent_interface->configuration_file->get_token (token, YES);
	    this->setHelp (token, this->parent_interface);
	    }
	else if (strcmp ("-title", token) == 0)
	    {
	    this->parent_interface->configuration_file->get_token (token, YES);
	    strcpy (title, token);
	    } 
    else if (strcmp ("-leftjustify", token) == 0)
        {
        padding = NO;
        }
    else if (strcmp ("-rightjustify", token) == 0)
        {
        padding = YES;
        }
	else
	    {
        this->parent_interface->error_print(ERR_ERROR,"Unknown option '%s' will be ignored.\n", token);
	    }
	this->parent_interface->configuration_file->get_token (token, YES);
	}

    if (strcmp(token, "{"))
      this->parent_interface->error_print(ERR_ERROR," Expecting '{' but found '%s'\n", token);

    tokens->get_token (token, TRUE);
    while (strcmp(token, "}") != 0)
        {
          if(!skip_add)
            {
              ENTRY * entry = this->build_entry (token); 
              entries.append ((VOID *) entry);
            }

        if (tokens->get_token (token, TRUE) == EOF)
            {
            this->parent_interface->error_print (ERR_ERROR, 
                                                 "Premature end of user config file.\n");
            break;
            }
        };

    if (ltx_debug ("group")) 
        {
        TEXT buffer[1024];
        sprintf (buffer, "Creating %s:\n", this->class_name ());
        this->print (buffer);
        }
};

/*-h-
 */
void GROUP_DEFN::print ()
{
    TRACE trace = "void GROUP_DEFN::print ()";

    this->print ("Shouldn't be in GROUP_DEFN::print()\n");
};

/*-h-
 */
void GROUP_DEFN::print(const char *title)
{
    TRACE trace = "void GROUP_DEFN::print ()";

    iprintf (title);
    INDENT;
        iprintf ("Name   : %s\n", this->name);
        iprintf ("Title  : %s\n", this->title);
        iprintf ("Entries: \n");

        INDENT;
            FOR_EACH (ENTRY *, entry, entries)
                entry->print();
            END_FOR_EACH
        UNDENT;
    UNDENT;
};

/*-h-
 */
ENTRY * GROUP_DEFN::build_entry (TEXT * /*token*/)
{
    TRACE trace = "GROUP_DEFN::build_entry (TEXT * token)";

    /*  NOTE: Shouldn't ever call this but we had to define it since the
     *  compiler was complaining of error 1406:
     *      call of pure virtual function GROUP_DEFN::build_entry() 
     *                     in constructor GROUP_DEFN::GROUP_DEFN()
     */

    exit (1);

    return NULL;
};

/*-h-
 */
GROUP_DEFN::~GROUP_DEFN ()
{
    TRACE trace = "GROUP_DEFN::~GROUP_DEFN ()"; 
    if (leadSyntax)
        XtFree (leadSyntax);
    if (dynamicArgv)
        freeDynamicArgv();
    if (extra_arg)
        XtFree (extra_arg);

};

/*-h-   VOID buildDynamicArgv (TEXT *argv[])
 *      TEXT *argv[]            -- arglist for a component
 *
 *  Stores a copy of the arg list of a component in the dynamicArgv member
 *  after expanding and tilde-expanding the arguments.  This member is accessed
 *  by the function getPopupArgs (interface.cxx) by list building functions for
 *  dynamic popups.  The 'extra' argument is an argument passed through
 *  the mechanism " -format "cmd popup_name %s" f.something  where the extra
 *  argument is the substitution for %s. 'cmd' in this case will most likely
 *  be a cmd that pops up a dynamic dialog. extra_arg is set only for menus,
 *  not dialogs.  
 *    With the DN_* constant values currently defined in interface.hxx, the
 *  following syntax is assumed:
 *  f.popop popup-name [key-argument [[default-argument or ""] other_arg...]]]
 *  where key-argument is a file name or directory name for fileList style
 *  popups.   The DN_* constants are supposed to maintain consistency here,
 *  in Popup::getPopupInformation, and POPUP_FV::POPUP_FV in field_value.cxx.
 */

VOID GROUP_DEFN::buildDynamicArgv (TEXT *argv[])
    { 
    STS sts;
    TEXT expanded_variable[SYNTAX_LEN]; 
    TEXT expanded_name[SYNTAX_LEN];
    INT argcount = 0; 
    INT extra_argcount = -1;
    

    if (dynamicArgv)
        freeDynamicArgv();
                           
    // unset arguments are "" thus **p is 0
    // the affect of the loop termination condition below is to ensure that
    // the popup-name, key-argument, and default-arguments are always
    // represented, but the last 2 may be "".  The size of the argv argument
    // is MAX_I_ARGS.

    for (TEXT **p = argv ; *p && argcount < MAX_I_ARGS; p++, argcount++)
        {
        if (! **p && argcount > DN_FD_DEF)
            break;
        } 

    if (extra_arg)
        {
        extra_argcount = argcount;
        argcount ++; 
        }

    dynamicArgv = new TEXT *[argcount+1];  
    dynamicArgv[argcount] = NULL;

    for (INT i = 0; i < argcount; i++)
        { 
        TEXT *txt;

        if (i == extra_argcount)
            txt = extra_arg;
        else
            //spr:161388 Klocwork (ABV.MEMBER)
	    if(i < MAX_I_ARGS)
                txt = argv[i];

        parent_interface->processVariableReference (
                                                txt, expanded_variable, 
                                                INTERFACE_VARIABLE_STRING,
                                                NULL, parent_interface);
        str_expand_from_env (expanded_variable, expanded_name, sts);
        dynamicArgv[i] = 
           (TEXT *)XtNewString(expand_tilde_name(expanded_name)); 

        // assign default value to variable if variable exists
        if (i == DN_FD_DEF &&  configVariable && 
            (dynamicArgv[DN_FD_DEF][0] != '\0'))
            configVariable->value (dynamicArgv[DN_FD_DEF]);

        }
    } 

/*-h-   VOID freeDynamicArgv()
 *     
 *  Frees the dynamic argument member.
 */

VOID GROUP_DEFN::freeDynamicArgv()
    {
    if (! dynamicArgv)
        return;

    for (INT i = 0; dynamicArgv[i]; i++)
        XtFree (dynamicArgv[i]);

    delete[] dynamicArgv;

    dynamicArgv = NULL;
    }

 


