//
//  interface.cxx
//


//  Revision History:
//  ~~~~~~~~~~~~~~~~~
//      97-05-08    jtao        SPR 09995 - Added nwhiz to support for spin
//                              whizzer visibility.
//      96-11-26    shm         Fixed purify error in setOptionHistory
//      96-11-06    shm         Added createPanelOptionMenu(),postNullPanel and
//                              setOptionHistory routines. Added MultiPanel and
//                              SpecialPanel options to the parse routine.
//                              Added creation of new member, option_groups.
//      96-04-02    inna        SPR-8599: fixed compiler's warning messages.
//      96-01-18    dpt         Fixed purify UMR by initializing args[]
//      95-10-09    dano        Fixed Purify warnings.
//      95-09-29    dano        Fixed compiler warnings on Apollo.
//      95-09-27    dano        Added introductory dialog while the UIC file is parsed.
//      95-04-14    shm         Added missing_file variable and related lines to report
//                              correct uic file name in popup.
//      25-Jan-95   alb         setSensitivity: if group does not exist,
//                              create it so button sensitivity will work for
//                              popup menus
//      07-Dec-94   alb         added is_panel method
//      09-Nov-94   shm         Added error_print function and pointers to ErrorManager,
//                              ErrorWidgetOutput, ErrorFileOutput and ErrorOutputList
//                              class to print all sorts of errors on stderr. It also
//                              brings up a popup widget to indicate fatal errors.
//      02-Nov-94   alb         addMenuHandler: removed added key press handler
//      08-Oct-94   alb         initialize error_function member in constructor
//      07-Oct-94   alb         install default dynamic popups in constructor
//      06-Oct-94   alb         execute_syntax: return if command is NULL or
//                              empty string
//      05-Oct-94   alb         findConfigFile: return immediately if any
//                              step in search algorithm fails.
//      27-Sep-94   alb         Added getPopupVariables, and addArg call in
//                              post.
//      23-Sep-94   alb         Change findConfigFile so command line argument
//                              given precedence over tool-specific environment
//                              variable
//      20-Sep-94   alb         Added findConfigFile and recode INTERFACE::getConfigFile
//                              to call this function.  This is so can search for config
//                             file long before interface is create
//      25-Aug-94   alb         Changed variable character from * to
//      05-Aug-94   alb         Added translations to make panel menus u
//                              button 1 in addition to button 3
//      24-jun-94   alb         Changed variable reference from *var to *var*, switched
//                              to calling xclasslib expand_matched_char_variables in
//                              processVariable reference, latter calls former in a loop,
//                              took out call to str_expand_from_env in execute_syntax
//      21-Jun-94   alb         Changed variable reference from $var to *var
//      16-Jun-94   alb         Added support for variables, call
//                              processVariableReference in executey_syntax
//      94-May-25   alb         Accept "Option" as well as "Options"
//      94-May-17  alski        Made getConfigFile make sure that the command
//                              line arg has a length.
//      94-May-05  alski        Made execute_syntax expand the command.
//      94-Apr-19  alb          Added button_group methods
//      94-Apr-05  alski        Adding in call to locate the configuration file.
//      94-Apr-01  alski        Added check to make sure actions are added only
//                              once.
//      94-Mar-15  judd         Updated to new pprint style.
//                              Added status handling for TOKEN_FILE.
//      94-Mar-14  judd         Removed 'quit' member.  Changed -h- style.
//      94-Mar-07  judd         Comments now start with '!', not '#'.
//      93-Oct-08  judd         Adding context menu handler support.
//      93-Oct-05  judd         Adding support for f.action.
//      93-Oct-04  judd         Create a fake button that we can use to parent
//                              popup menus so that M3 works correctly.
//      93-Jul-28  judd         Changed INTERFACE::executor from CallbackProc to
//                              XtCallbackProc.
//	91-Oct-06  judd		Updated for X11R4/Motif1.1.
//	91-Aug-05  judd		Added 'is_registered' and 'do_default_action'.
//	??-???-??  judd		Created.
//

// #include <libc.h>

#include <X11/keysym.h>
#include <X11/Xatom.h>
#include <Xm/Xm.h>
#include <Xm/PushB.h>
#include <Xm/MessageB.h>
#include <Xm/Label.h>
#include <Xm/RowColumn.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/param.h>
#include <ctype.h>

// No assert on Apollo because including the assert.h header
// causes problems.
#  include <assert.h>

#include "include/filename.hxx"
#include "include/ltx_names.h"

#include "options_defn.hxx"
#include "menu_defn.hxx"
#include "menubar_defn.hxx"
#include "panel_defn.hxx"
#include "dialog_defn.hxx"
#include "panel_area.hxx"
#include "StatusArea.hxx"
//new
#include "multi_panel.hxx"
#include "special_option.hxx"
#include "special_panel.hxx"

#include "button.hxx"
// button 1 actions for panel menus
// widget translations augmented in MENU_DEFN::create_menu (menu_defn.cxx)

// for push buttons
char panel_pb_transtable[] =
        "<Btn1Down>,<Btn1Up>:  ArmAndActivate()";

XtTranslations panel_pb_translations;

//-h- VOID error_print (err_type,format, ...)
//
//      WORD     err_type  - error type
//      TEXT    *format    - error format string
//      ....               - the remaining parameter
//
//      prints a formatted error string in the error popup widget.
//
VOID INTERFACE::error_print(WORD err_type, const char *format, ...)
{
    va_list ap;
    char buf[1025];

    strcpy (buf, format);

    va_start (ap, format);
    errMgr->vissue (errList,err_type, buf, ap);
    va_end (ap);
}

//-h- TEXT *lookupConfigVariable (string, match_char, data)
//    TEXT *string    --    variable name
//    TEXT match_char --    unused
//    XtPointer data  --    INTERFACE * in this case.
//
//  The function passed to processVariableReference below to look up the
//  the values of variables.  Returns the value  or NULL
//  if the variable is undefined or unset.///
//
extern "C"
{
static TEXT *lookupConfigVariable (TEXT *string, TEXT, XtPointer data)
    {
    INTERFACE *interface = (INTERFACE *)data;

    ConfigVariable *cvar = interface->variables.lookup (string);
    if (cvar && cvar->isSet())
        return cvar->value();
    else
        return NULL;
    }
}
//  class MenuHandlerData
class MenuHandlerData
{
public:
    INTERFACE * interface;
    MenuHandlerProc cb;
};

//-h- static VOID popupContextMenuAction (Widget w, XEvent * event, String *, Cardinal *)
static VOID popupContextMenuAction (Widget w, XEvent * event, String *, Cardinal *)
{
   XButtonEvent btnEvent = *(XButtonEvent *)event;
   btnEvent.type = ButtonPress;
   btnEvent.button = 3;
   XSendEvent (event->xany.display, XtWindow(w), False, ButtonPressMask, (XEvent *)&btnEvent);
}

static XtActionsRec actions[] = { { const_cast<char *>("popupContextMenu"), popupContextMenuAction } };


//-h- VOID INTERFACE::setStatusArea (const char * name, const char * value, const char * color)
VOID INTERFACE::setStatusArea (const char * name, const char * value, const char * color)
{
    TRACE trace = "INTERFACE::INTERFACE::setStatusArea (TEXT * name, TEXT * value, TEXT * color)";

    StatusArea * sa = statusAreaList->find (name);
    if (!sa)
    {
	// LTXun25251 - allow user to restore Cadence Datalog/Dlist as in R10.8.  In this case,
	// there will be no Datalog_Status and no Summary_Status.  So do not issue error.
        if(strcmp(name, "Datalog_Status") && strcmp(name, "Summary_Status"))
           error_print(ERR_ERROR,"Can't find status area %s\n", name);
    }
    else
       sa->setValue (value, color);
}

//-h- Widget INTERFACE::statusAreaWidget(char* name)
Widget INTERFACE::statusAreaWidget(const char* name)
{
    TRACE trace = "INTERFACE::INTERFACE::statusAreaWidget(char* name)";

    StatusArea * sa = statusAreaList->find(name);
    if (!sa)
        {
        error_print(ERR_ERROR,"Can't find status area %s\n", name);
        return NULL;
        }
    return sa->widget;
}


//-h- static void internalInterfaceHelpCB (Widget, HELP_OBJ * help_obj, XmAnyCallbackStruct *)
static void internalInterfaceHelpCB (Widget, HELP_OBJ * help_obj, XmAnyCallbackStruct *)
    {
    TRACE trace = "void interfaceHelpCB (Widget, HELP_OBJ * help_obj, XmAnyCallbackStruct *)";

    ltx_debug ("help", "help_obj = 0x%x\n", help_obj);

    help_obj->displayHelp ();
    };

//-h-   BOOL findConfigFile (szBuffer, szEnvVar, szCmdLine, szLea
//      TEXT *szBuffer              -- full path of config file copied here
//      TEXT *szEnvVar              -- name supplied by this environment variable
//      TEXT *szCmdLine             -- name supplied by this command line argument
//      TEXT *szLeaf                -- leaf name of config file.
//
//  Searches for the interface config file.  Returns YES if found and NO if not.
//


BOOL findConfigFile (char* szBuffer, const char* szEnvVar, char* szCmdLine, const char* szLeaf)
    {
		STS		sts;

        strcpy (szBuffer, "");

		// Check the file passed on the command line.
		if (szCmdLine != NULL && strlen (szCmdLine) != 0)
			{
				FILENAME	f (szCmdLine);

				// If it is a leaf, check the path.
				if (f.is_leaf ())
					{
						uicFile (szCmdLine, szBuffer, sts);
						if (sts.ok ())
							{
								return (YES);
							}
					}
				// Otherwise, see if the file exists.
				else
					{
						if (f.exists ())
							{
								strcpy (szBuffer, szCmdLine);
								return (YES);
							}
					}
            return NO; // could not find -uic <file> (command line switch)
                       // may be different from -uic: tool-specific
			}

		// Check the tool-specific environment variable
        sts.clear();
		if (szEnvVar != NULL)
			{
				TEXT	   *szEnvVal = getenv (szEnvVar);

				// See if the environment variable is set.
				if (szEnvVal != NULL)
					{
						FILENAME	f (szEnvVar);

						// If it is a leaf name, then check the path.
						if (f.is_leaf ())
							{
								uicFile (szEnvVal, szBuffer, sts);
								if (sts.ok ())
									{
									    return YES;
									}
							}
						// Otherwise, see if the file exists.
						else
							{
								if (f.exists ())
									{
										strcpy ((char*)szBuffer, szEnvVal);
										return YES;
									}
							}
                    return NO;  // tool-specific env. variable set but
                                // the value is not an existent file
					}
			}


		// Check the search path as a last ditch effort.
        // LTX_UICPATH value is searched if set.
        // Otherwise default search path is searched.
        sts.clear();
		if (szLeaf != NULL)
			{
				uicFile (szLeaf, szBuffer, sts);
				if (sts.ok ())
					{
						return (YES);
					}
			}
		return (NO);
    }


//
const TEXT *INTERFACE::configFileUsed (VOID)
    {
		return ((const TEXT *)szConfigFileUsed);
	}

//-h- BOOL INTERFACE::getConfigFile (const char* szBuffer, const char* szEnvVar, const char* szCmdLine, const char* szLeaf)
BOOL INTERFACE::getConfigFile (char* szBuffer, const char* szEnvVar, char* szCmdLine, const char* szLeaf)
    {
    return findConfigFile (szBuffer, szEnvVar, szCmdLine, szLeaf);
    }

XtCallbackProc interfaceHelpCB = (XtCallbackProc)internalInterfaceHelpCB;

static BOOL bActionsInit = NO;

//-h- INTERFACE::INTERFACE (TEXT * file_name, TEXT * /*menubar_name*/,
//		      Widget top_level, Widget menubar, Widget panel,
//		      XtCallbackProc command_executor, TEXT *env_var,
//                      TEXT *cmd_line, XtPointer error_func, BOOL nwhiz)
INTERFACE::INTERFACE (const char * file_name, const char * /*menubar_name*/,
		      Widget top_level, Widget menubar, Widget panel,
		      XtCallbackProc command_executor, const char *env_var,
                      char *cmd_line, XtPointer error_func, BOOL nwhiz)
{
// The argument 'menubar_name' is currently ignored.  Instantiate
// the first menuBar definition found.
//

    TEXT	missing_file [MAXPATHLEN];

    TRACE trace = "INTERFACE::INTERFACE (...)";

    for (int i=0; i<MAX_I_ARGS; i++) {
       this->args[i] = (char *)0;
    }

    this->top_level          = top_level;
    this->menubar      	     = menubar;
    this->applicationContext = XtWidgetToApplicationContext (top_level);
    this->panel_widget       = panel;
    this->panel_area         = new PANEL_AREA (this);
    this->executor           = command_executor;
    this->error_function     = error_func;
    this->groups	     = new LINKED_LIST;
    this->option_groups      = new LINKED_LIST;
    this->statusAreaList     = new StatusArea_LL;
    this->popupMenuParent    = XmCreatePushButton (top_level, const_cast<char *>(" fake "), NULL, 0);
    this->filename           = strdup(file_name);
    this->nwhiz = nwhiz;

    // updated to handle some specialty code that will check the buttons that are 
    // created in the menu
    this->_specialCriteria   = NULL;
    this->_specialGroupName  = NULL;
    this->numCriteria        = 0;

    //if(nwhiz)
    //postPacify(file_name);

    errMgr = new ErrorManager ("INTERFACE");

    //  set output widget to top level and file to stderr
    errWidget.setWidget(this->top_level);
    errFile.setFile(stderr);

    //make up the output list of widget and file, to show errors on both
    errList.append(&errFile);

    // Initialize data
    ignore_ifdef = 0;

    //  The opening and closing of the configuration file might better
    //  be done totally within 'parse'.  If this is done, make 'file_name'
    //  a parameter to 'parse'.
    STS uicStatus;

	if (!getConfigFile (szConfigFileUsed, env_var, cmd_line, file_name))
		{
          errList.append(&errWidget);
          // this will ensure that the proper uic file is reported in error popup
          if(cmd_line)
              strcpy(missing_file,cmd_line);
          else
              strcpy(missing_file,file_name);
          error_print(ERR_FATAL," Can't find config file '%s' (try setting the '%s' environment variable)\n", missing_file, UIC_PATH_ENV);
          errList.del_elem(&errWidget);
          exit (EXIT_FAILURE);
		}
    this->configuration_file = new TOKEN_FILE (szConfigFileUsed, "!", uicStatus);
    if (!uicStatus.ok())
        {
          error_print(ERR_ERROR,"%s\n", uicStatus.msg());
          exit (EXIT_FAILURE);
        }

    createFileContentsPopup ("__fileList__", "", error_function, False);
    createDirectoryContentsPopup ("__directoryList__", "", error_function, False);

    panel_pb_translations = XtParseTranslationTable (panel_pb_transtable);

    //move the postPacify function here
    if(nwhiz)
        postPacify(szConfigFileUsed);
    
    this->parse ();

    if(nwhiz)
	reversePacify(); // Change the direction of the logo.

    delete (this->configuration_file);  // effectively closing the file

	if (!bActionsInit)
		{
			XtAppAddActions (XtWidgetToApplicationContext (top_level),
							 actions, XtNumber(actions));
			bActionsInit = YES;
		}
}


//-h- void INTERFACE::parse ()
void INTERFACE::parse ()
{
    TRACE trace = "INTERFACE::parse()";
    static Boolean created_menubar = FALSE;
    static TOKEN_FILE *last_uic_file = this->configuration_file;

    // Default the static variables if we're parsing a new UIC file
    if(last_uic_file != this->configuration_file)
      {
        created_menubar = FALSE;
        last_uic_file = this->configuration_file;
      }

    TEXT token[256];
    while (configuration_file->get_token(token, TRUE) != EOF)
        {
        ltx_debug ("token", "Input token = <%s>\n", token);

        if      ((strcmp(token, "Menu")       == 0) && (!ignore_ifdef))
          groups->append(new MENU_DEFN    (this));
        else if ((strcmp(token, "MenuBar")    == 0) && (!ignore_ifdef))
          {
            // Ignore multiple MenuBar definitions
            if(!created_menubar)
              {
                groups->append(new MENUBAR_DEFN (this));
                created_menubar = TRUE;
              }
            else
              {
                // parse the menubar, but skip adding the elements.
                //MENUBAR_DEFN *temp = new MENUBAR_DEFN (this,1); 
                //delete temp;
              }
          }        
        else if (((strcmp(token, "Options")    == 0 ||
                 strcmp (token, "Option") == 0)) && (!ignore_ifdef))
          groups->append(new OPTIONS_DEFN (this));
        
        else if ((strcmp(token, "MultiPanel") == 0) && (!ignore_ifdef))
          groups->append(new MULTI_PANEL (this));
        
        else if ((strcmp(token, "Panel")      == 0) && (!ignore_ifdef))
          groups->append(new PANEL_DEFN   (this));
        
        else if ((strcmp(token, "#include")    == 0) && (!ignore_ifdef))
          {
            configuration_file->get_token(token, TRUE);
            parse_include(&token[0]);
          }
        
        else if ((strcmp(token, "#ifdef")    == 0) && (!ignore_ifdef))
          {
            configuration_file->get_token(token, TRUE);
            parse_ifdef(&token[0]);
          }
        
        else if ((strcmp(token, "#endif") == 0))
          parse_ifdef(NULL);
        
        else if ((strcmp(token, "SpecialPanel") == 0) && (!ignore_ifdef))
          groups->append(new SPECIAL_PANEL(this));
        
        // Note that an option causes the status dialog to spin.
        else if ((strcmp(token, "Dialog")     == 0) && (!ignore_ifdef))
          {
            groups->append(new DIALOG_DEFN  (this));
            if(nwhiz)
              spinPacify();
          }
        
        else if(!ignore_ifdef)
          error_print(ERR_ERROR,
                      " Expecting 'Menu', 'Dialog', 'Options', 'Panel', or 'MenuBar'but found '%s'\n",token);
        }

}

TEXT* INTERFACE::interfaceGetEnv(TEXT *string, TEXT, XtPointer data)
{
  const char* mystring = string;
  char* temp;
  temp = getenv(mystring);

  if(temp && data)
    return(temp);
  else return(NULL);
}

//-h- void INTERFACE::parse_ifdef (TEXT* env_var)
void INTERFACE::parse_ifdef (TEXT* env_var)
{
  char *var_no_lb, *p;  

  if(env_var == NULL)
    {
      // Return to normal parsing mode
      ignore_ifdef = 0;
      return;
    }
  else
    {
      var_no_lb = (char*) malloc (strlen(env_var) + 1);
      strcpy(var_no_lb, env_var);

      // Remove $'s if any 
      p = strstr(var_no_lb, "$");
      if(p)
        {
          p++;
          strcpy(var_no_lb, p);
          p = strstr(var_no_lb, "$");
          *p = '\0';
        }

      // If the variable is set, continue. Otherwise ignore everything till #endif.
      if(getenv(var_no_lb) == NULL)
        ignore_ifdef = 1;
      else
        ignore_ifdef = 0;

      free(var_no_lb);
    } 
}

//-h- void INTERFACE::parse_include (TEXT* full_include_path)
void INTERFACE::parse_include (TEXT* full_include_path)
{
  TOKEN_FILE * old_uic_file;
  char include_path_w_env_vars[SYNTAX_LEN];
  char include_path_w_all_vars[SYNTAX_LEN];
  char final_include_path[SYNTAX_LEN];
  int debug = 0;

  if(debug)
    fprintf(stderr, "Including uic file [%s]... \n", full_include_path);

  // Save a copy of the old TOKEN FILE pointer to move back to...
  old_uic_file = this->configuration_file;

  // Support environment variables, string freed below 
  processVariableReference (full_include_path, 
                            include_path_w_env_vars,
                            "$",
                            (VariableLookupFunction)this->interfaceGetEnv, 
                            this); 

  // Support interface variables, set to "final_include_path", freed below
  processVariableReference (include_path_w_env_vars, include_path_w_all_vars,
                            INTERFACE_VARIABLE_STRING,
                            lookupConfigVariable, this);

  // Resolve the ltxpath if needed
  const char *temp = ltx_transform_path(include_path_w_all_vars);
  strcpy(include_path_w_all_vars,temp);
  delete [] temp;

  // Fills the final include path
  strcpy(final_include_path, include_path_w_all_vars);

  // Open the new file, create another token file
  STS uicStatus;
  if(getConfigFile (szConfigFileUsed, NULL, NULL, final_include_path))
    {
      this->configuration_file = new TOKEN_FILE (szConfigFileUsed, "!", uicStatus);
      if (!uicStatus.ok())
        {
          error_print(ERR_ERROR,"%s\n", uicStatus.msg());
          exit (EXIT_FAILURE);
        }  
      
      // Parse this uic file as well into the linked group list
      this->parse();
      
      delete (this->configuration_file);  // effectively closing the file
    }
  else fprintf(stderr, "Warning: included uic file [%s] was not found!\n", final_include_path);

  // Set the this pointer back to the original config file
  this->configuration_file = old_uic_file;
}

// NOTE: This is a cheap, but potentially error prone way to determine the match
// realistically, a user could type invoke_tool<SPACE><SPACE># and my check won't 
// find it. I'm gambling that it doesn't occur. If we find it is an issue, the
// this function will need to be changed to be like the internal_invoke_tool in
// optool.cxx
BOOL INTERFACE::buttonIsSpecial(const char * str)
{
  if(str && _specialCriteria && numCriteria > 0)
  {
    for(int ii = 0; ii < numCriteria; ii++)
    {
      if( _specialCriteria[ii] && strcmp(str, _specialCriteria[ii]) == 0)
      {
        return True; 
      }
    }
  }
  return False;
}
void INTERFACE::checkButton(Widget btn, void*buttonPtr)
{
  BUTTON*button = (BUTTON*)buttonPtr;
  if(btn && XmIsPushButton(btn) && button && getSpecialGroup())
  {
    TEXT buffer[1024];
    button->apply_args (buffer);

  //  if(strcmp(buffer, "invoke_tool 11") == 0)
    if(buttonIsSpecial(buffer))
    {
      addButtonToGroup (getSpecialGroup(), btn, BG_OFF);
    }
  }
}



//-h- void INTERFACE::instantiate ()
void INTERFACE::instantiate ()
{
    TRACE trace = "INTERFACE::instantiate()";

    // I don't know what advantage there is to this syntax.
    FOR_EACH (GROUP_DEFN *, group, *groups)

        if(nwhiz)
	    spinPacify(); // Spin once at each group.

        if (strcmp (group->class_name(), "MENUBAR_DEFN") == 0)
            {
            ltx_debug ("menubar", "Found definition of MENUBAR.\n");
            // This is a trivial "capture" of the menubar denoted by  'menubar'.
            }
        group->instantiate ();

    END_FOR_EACH

    if(nwhiz)
	killPacify(); // We are done with it at this point.
}

//-h- static BOOL match (GROUP_DEFN * group_defn, TEXT * name)
static BOOL match (GROUP_DEFN * group_defn, TEXT * name)
{
    TRACE trace = "match (GROUP_DEFN * group_defn, TEXT * name)";

    return !strcmp (group_defn->name, name);
};

//-h- GROUP_DEFN * INTERFACE::find (TEXT * name)
GROUP_DEFN *INTERFACE::find (const char *name)
{
    TRACE trace = "INTERFACE::find (TEXT * name)";

    return (GROUP_DEFN *) groups->find ((MATCH_RTN) match, name);
}

//-h- void INTERFACE::post (const char* name, TEXT * args[], COUNT arg_count, Widget w, XEvent * event)
void INTERFACE::post (const char* name, TEXT * args[], COUNT arg_count, Widget w, XEvent * event)
{
    TRACE trace = "INTERFACE::post (TEXT * name, TEXT * args[], COUNT arg_count, XEvent * event)";

    GROUP_DEFN * defn = this->find (name);
    if (!defn)
      {
        errList.append(&errWidget);
        error_print(ERR_FATAL,"Interface definition '%s' is not defined.\n", name);
        errList.del_elem(&errWidget);
      }
    else
        {
        this->args[0] = (TEXT *)XtNewString (arg_count > 0 ? args[0] : ""); // Shouldn't be dynamic in the end!!!
	    this->postingWidget = w;
        defn->post (args, arg_count, w, event);
        }

}


//-h- void INTERFACE::execute_syntax (TEXT * command, Widget widget)
void INTERFACE::execute_syntax (TEXT * command, Widget widget, XtPointer cbs)
{
    TEXT  expanded_command [1056];

    if (!command || !*command)
        return;

    TRACE trace = "INTERFACE::execute_syntax (TEXT * command, Widget widget)";


    processVariableReference (command, expanded_command,
                                     INTERFACE_VARIABLE_STRING,
                                     lookupConfigVariable, this);

    this->executor (widget, (XtPointer)expanded_command, cbs);
}

//-h- BOOL INTERFACE::is_registered (TEXT * name
BOOL INTERFACE::is_registered(const char *name)
{
    TRACE trace = "BOOL INTERFACE::is_registered (TEXT * name)";

    return (this->find (name) != NULL);
}


//-h-   ButtonGroup *addButtonToGroup (name, button, initial_state)
//      TEXT *name          -- name of button group
//      Widget button       -- first button to added to group
//      BG_STATE initial_state -- initial state of group (default BG_ON)
//                                when adding first button
//
//  Adds a new button group starting with button 'button' if the
//  group was not seen before.  Otherwise, adds the button to a pre-existing
//  button group.  Returns the address of the button group.
//
ButtonGroup *INTERFACE::addButtonToGroup (const char *name, Widget button,
                                  BG_STATE initial_state)
    {
    ButtonGroup *group = button_groups.lookup (const_cast<char*>(name));

    if (group)
        group->addButton (button);

    else
        {
        group = new ButtonGroup (name, button, initial_state);
        button_groups.add (const_cast<char*>(name), group);
        }
    return group;
    }

//-h-   Boolean getSensitivity (name)
//      TEXT *name      -- name of button group
//
Boolean INTERFACE::getSensitivity (const char *name)
    {
    ButtonGroup *group = (ButtonGroup *)button_groups.lookup (const_cast<char*>(name));
    BG_STATE state;

    if (group)
      {
        state = group->getState();
        if(state == BG_ON)
          return(TRUE);
      }

    return(FALSE);

    }

//-h-   VOID setSensitivity (name, state)
//      TEXT *name      -- name of button group
//      BG_STATE state  -- state to set
//
//  Turns sensitivity of buttons in named button group on or off.
//

VOID INTERFACE::setSensitivity (const char *name, BG_STATE state)
    {
    ButtonGroup *group = (ButtonGroup *)button_groups.lookup (const_cast<char*>(name));

    // For popup menus, the group may not be created yet.
    // This happens in BUTTON::create_entry which does not run
    // until the first time the menu comes up
    if (!group)
        {
        group = new ButtonGroup (name, NULL, state);
        button_groups.add (const_cast<char*>(name), group);
        }
    else
        {
        group->setState (state);
        group->applyBoolFunction ((BoolStateFunction)XtSetSensitive);
        }
    }

//-h-   VOID setSensitivity (name, state)
//      TEXT *name      -- name of button group
//      Boolean state   -- True or False
//
//  Calls setSensitivity (TEXT *, BG_STATE) after converting the
//  Boolean argument to a BG_STATE.
//

VOID INTERFACE::setSensitivity (const char  *name, Boolean state)
    {
    if (state)
        setSensitivity (name, BG_ON);
    else
        setSensitivity (name, BG_OFF);
    }


void INTERFACE::manageButtonGroup (const char* group_name)
    {
    ButtonGroup *group = (ButtonGroup *)button_groups.lookup (const_cast<char*>(group_name));

    // For popup menus, the group may not be created yet.
    // This happens in BUTTON::create_entry which does not run
    // until the first time the menu comes up
    if (!group)
        printf("INTERFACE::manageButtonGroup(): group %s not created yet."
               " Need to add managed state to ButtonGroup class\n",
               group_name);
    else
        {
        group->setState (BG_ON);
        group->applyNoArgFunction (XtManageChild);
        }
    }

void INTERFACE::unmanageButtonGroup (const char* group_name)
    {
    ButtonGroup *group = (ButtonGroup *)button_groups.lookup (const_cast<char*>(group_name));

    // For popup menus, the group may not be created yet.
    // This happens in BUTTON::create_entry which does not run
    // until the first time the menu comes up
    if (!group)
        printf("INTERFACE::unmanageButtonGroup(): group %s not created yet."
               " Need to add managed state to ButtonGroup class\n",
               group_name);
    else
        {
        group->setState (BG_ON);
        group->applyNoArgFunction (XtUnmanageChild);
        }
    }

//-h-   Constructor for ConfigVariable.
//      TEXT *vname      --      name of variable
//      TEXT *vvalue    --       value (default NULL);
//

ConfigVariable::ConfigVariable (TEXT *vname, TEXT *vvalue)
    {
    name = (TEXT *)XtNewString (vname);
    val = NULL;
    if (vvalue)
        val = (TEXT *)XtNewString (vvalue);
    }



//-h-   ConfigVariable *installVariable (name, found, vvalue)
//      TEXT *name          -- name of variable
//      BOOL *found         -- YES if defined before
//      TEXT *vvalue        -- initial value of variable (default NULL)
//
//  Creates a new variable and installs it if not already present in table.
//  Returns address of variable whether seen before or not. If already
//  present in table, sets found to YES.
//

ConfigVariable *INTERFACE::installVariable (TEXT *name, BOOL *found, TEXT *vvalue)
    {
    *found = NO;
    ConfigVariable *var = variables.lookup (name);
    if (var)
        {
        *found = YES;
        return var;
        }

    var = new ConfigVariable (name, vvalue);

    variables.add (name, var);
    return var;
    }





//-h- VOID processVariableReference (syntax, delims, lookup_value, client_data)
//    TEXT *syntax         -- syntax string containing variable reference
//    TEXT *delimiters     -- characters that begin and end variables
//    VariableLookupFunction lookup_value --used to look up values of variables
//    XtPointer client_data  -- passed to lookup_value routine
//
// Expands variable references of the form *var* in the syntax string 'syntax'
// See xclasslib/str_expand.cxx/expand_matched_char_variables for a detailed
// description of the behaviour of this function.  The address of the converted
// string is returned from static storage.  The expand function is called in a
//  loop until all multiple indirection is resolved.
VOID INTERFACE::processVariableReference (TEXT *syntax, TEXT *output, const char *delims,
                                           VariableLookupFunction lookup_value,
                                           XtPointer client_data)
    {
    TEXT in[SYNTAX_LEN];
    TEXT out[SYNTAX_LEN];
    STS dont_care;

    if (!lookup_value)
        lookup_value = (VariableLookupFunction)lookupConfigVariable;
    if (!client_data)
        client_data = (XtPointer)this;

    strcpy (in, syntax);

    for (;;)
        {
        expand_matched_char_variables (in, out, delims, lookup_value,
                                       client_data, dont_care);

        if (strcmp (in, out) == 0)
            {
            strcpy (output, out);
            return;
            }
        strcpy (in, out);
        }
    }


//-h-   TEXT **getPopupVariables (popup_name)
//      TEXT *popup_name;
//
//  Used by list building functions associated with dynamic popups to retrieve
//  the argv-list of variables passed to the f.popup function.  argv[0] is the
//  name of the popup and will match 'popup_name'.  The rest of the arguments
//  in the NULL-terminated list of argument strings are the arguments appearing
//  in component definitions as follows:
//   ... f.popup <popup_name> <arg1> ... <argn>
//

TEXT **INTERFACE::getPopupArgs(const char *popup_name)
    {

    if (!popup_name)
        return NULL;

    GROUP_DEFN *defn = find (popup_name);

    if (!defn)
        return NULL;

    return defn->dynamicArgv;
    }


//-h-   INT getPopupArgCount (argv)
//      TEXT **argv   -- argument list
//
//  Returns the number of arguments in the argument list 'argv'.
//

INT INTERFACE::getPopupArgCount (TEXT **argv)
    {
    INT argcount = 0;

    if (!argv)
        return 0;

    for (INT i = 0; argv[i]; i++)
        argcount ++;

    return argcount;
    }



//-h- VOID INTERFACE::spinPacify(VOID)
//
//  Calling this will spin the LTX logo on the status box.
//

VOID INTERFACE::spinPacify(VOID)
    {
    pacify_whizzer->spinWhizzer();
    }

//-h- VOID INTERFACE::reversePacify(VOID)
//
//  Reverses the direction of the spinning logo.
//
VOID INTERFACE::reversePacify(VOID)
    {
    pacify_whizzer->reverseWhizzer();
    }

//-h- VOID INTERFACE::killPacify(VOID)
//
//  Destroys the status box and frees the pixmaps allocated for it.
//
VOID INTERFACE::killPacify(VOID)
    {
    delete pacify_whizzer;

    XtDestroyWidget(tshell);
    }

//-h- VOID INTERFACE::postPacify(TEXT * fname)
//
//  Creates the status dialog and posts it.  It may not be displayed until
//  the first spinPacify() call is made.  The string passed in should be the
//  name of the UIC file being processed.
//
VOID INTERFACE::postPacify(TEXT * fname)
    {
    XmString m;
    Widget rc;
    TEXT f[MAX_PNAME];

    // Had to create a top-level shell so that it was position-able.  The
    // dialogShell could not be positioned (at least I could not figure it
    // out).
    tshell = XtVaAppCreateShell("pacshell", "pacclass",
                                topLevelShellWidgetClass,
                                XtDisplay(top_level),
                                XtNtitle, " ",
                                XmNgeometry, "+0+100",
                                NULL);

    XtRealizeWidget(tshell);

    sprintf(f, "Loading %s.  Please wait.", fname);
    m=XmStringCreateLocalized(f);

    rc = XtVaCreateWidget("pacrowcol",
                          xmRowColumnWidgetClass, tshell,
                          XmNnumColumns, 1,
                          NULL);

    wPacify = XtVaCreateManagedWidget("rc", xmLabelWidgetClass, rc, NULL);
    pacify_whizzer = new Whizzer(wPacify, False);

    XtVaCreateManagedWidget("lab", xmLabelWidgetClass, rc,
                            XmNlabelString, m,
                            NULL);

    XmStringFree(m);

    XtManageChild(rc);
    XtRealizeWidget(rc);

    // Make sure it is raised to the top.
    XMapRaised(XtDisplay(tshell), XtWindow(tshell));
    }



//-h- Widget INTERFACE::createPanelOptionMenu(Widget parent, TEXT* label, TEXT* arg)
//    This creates an instance of SPECIAL_OPTION on a panel, which is a tool
//    defined option menu. Meaning that the content of the option menu is
//    given by calling tool. It adds this newly created object to the linked
//    list of option menus. The linked list is used later on to find the
//    option menu and update it. It returns the widget id of the option menu
//    to the caller, BUTTON::create_entry.
//
Widget INTERFACE::createPanelOptionMenu(Widget parent, TEXT* label, TEXT* optionName)
    {
    SPECIAL_OPTION *spec_option;

    spec_option =  new SPECIAL_OPTION(this,parent,label,optionName);
    option_groups->append(spec_option);
    return spec_option->getOptionId();
    }

Widget INTERFACE::getOptionId(const char* name)
    {
    FOR_EACH (SPECIAL_OPTION* , option, *option_groups)

        if(!strcmp(option->getName(), name))
            return option->getOptionId();
    END_FOR_EACH

    error_print(ERR_WARNING, "Failed to find option menu %s \n", name);
    return NULL;
    }

Boolean INTERFACE::updateOptionFunction(char *name, Widget button, TEXT * val, TEXT* whole_function )
    {
    FOR_EACH (SPECIAL_OPTION* , option, *option_groups)

        if(!strcmp(option->getName(), name))
        {
          INT num_options = option->num_options;
           // we found our option menu, now find our option button
           for(int ii = 0; ii < num_options; ii++)
           {
             OPTION_BUTTON * optButton = option->getOptionButton(ii);
             if(optButton && optButton->getWidget() == button)
             {
               optButton->setValue(val);
               optButton->setFunction(whole_function);
               return TRUE;
             }
           }
          return true;
        }
    END_FOR_EACH

    error_print(ERR_WARNING, "Failed to update option menu %s \n", name);
    return FALSE;
    }


//-h- VOID INTERFACE::setOptionHistory(const char* name, const char* value)
//    this finds the requested option menu (on the panel), using the linked
//    list of option menus created on a panel for this application. It then
//    sets the XmNmenuHistory resource for the option menu.
VOID INTERFACE::setOptionHistory(const char * name, const char* value)
    {
    INT found = False;

    FOR_EACH (SPECIAL_OPTION* , option, *option_groups)

        if(!strcmp(option->getName(), name))
            {
            for (INT i=0; i<option->num_options; i++)
	        {
                if(!strcmp(option->getValue(i), value))
		    {
		    XtVaSetValues(option->getOptionId(),
                                  XmNmenuHistory, option->getWidgetId(i),
                                  NULL);
	            found = True;
	            break;
		    }
	        }
	    if (!found)
	        error_print(ERR_WARNING,"value '%s' is not valid for '%s' option menu \n", value, name);
            }
    END_FOR_EACH
    }

