// Revision History:
//
//  96-11-13    shm     Fixed purify problem for tearoff
//  96-11-06    shm     Added optionName and related parts for creating option
//                      menus on the panel.Also added tearoff for menus.
//                      Added check for f.multiPanel and multiPanel_activate()
//                      and other multi panel related lines.
//  96-04-02   inna     SPR-8599: fixed compiler's warning messages.
//  95-07-17    shm     Added str variables. changed delete to XtFree for label.
//  17-Jan-95   alb     BUTTON::create_entry - fixed NULL pointer error in
//                      f.popup clause.
//  29-Sep-94   alb     call setButton in create_entry when f.popup to store
//                      btn widget
//  29-Sep-94   alb     count arguments with MAX_I_ARGS rather than magic no.,
//                      use XtFree rather than delete in constructor
//  21-Sep-94   alb     constructor: tilde expand function arguments and
//                      -access argument; create_entry: set sensitivity based
//                      on both usable and isAccessible for f.dialog function
//  11-Aug-94   alb     added dismissMenu
//  09-Aug-94   alb     add 2nd parameter to create and changed name
//                      implemented ENTRY::create_entry here since (6.9)
//                      compiler would not accept it as an inline in entry.hxx
//  05-Aug-94   alb     create: for f.menu, pass 3rd argument to create_menu
//  06-July-94  alb     used SYNTAX_LEN (interface.hxx) rather than magic
//                      numbers for array sizes
//  27-Jun-94   alb     set dialog_defn->fromButton in dialog_activate
//  24-Jun-94   alb     call processVariableDefinition on arg[0] of f.syntax
//                      and str_expand_from_env on other args of f.syntax and
//                      other functions
//  16-Jun-94   alb     Call processVariableDefinition in constructor
//  07-Jun-94   alb     Added support for f.popup function in menu defns
//  94-Jun-06   alski   D-Day's 50th and made the pixmap create() expand
//                      the filename on the Sun since the Sun's fopen()
//                      does not expand ~.
//  05-Jun-94   alb     Added support for format string with f.dialog
//  94-Apr-19   alb     Added parsing of -group option and setting up
//                      button groups in create.
//      93-Oct-22  judd         Added support for pixmaps on buttons.
//      93-Oct-05  judd         Added action_activate routine and made
//                                  buttons with f.action call this routine
//                                  when activated.
//      93-Oct-04  judd         We now allow f.label in menus.
//      91-Oct-06  judd         Updated for X11R4/Motif1.1.
//      91-Sep-18  judd         Added support for -access and -help options.
//      91-Aug-05  judd         Added base class name ENTRY to BUTTON's constructor
//                                  to get rid of new compiler warning.
//      ??-???-??  judd         Created.
//
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include <Xm/PushB.h>
#include <Xm/Label.h>
#include <Xm/CascadeB.h>
#include <Xm/Separator.h>
#include <Xm/RowColumn.h>

#include "include/tkn.h"
#include "include/ltx_fopen.hxx"

//  NOTE: We shouldn't really be including the next three entries at this
//level. There must be some factoring to be done.

#include "menu_defn.hxx"
#include "interface/indentation.hxx"
#include "dialog_defn.hxx"
#include "panel_defn.hxx"
#include "multi_panel.hxx"
#include "panel_area.hxx"
#include "popup_defn.hxx"

#include "include/debug.hxx"
#include "include/widget.h"
#include "include/filename.hxx"
#include "button.hxx"

static Widget posted_menu = NULL;


//The constructor
BUTTON::BUTTON (GROUP_DEFN * owner_group, TEXT * initial_token)
             : ENTRY (owner_group)
{
    TRACE trace = "BUTTON::BUTTON (GROUP_DEFN * owner_group, TEXT * initial_token)";
    //init all members
    this->function = NULL;
    this->accessPathname = NULL;
    this->accelerator = NULL;
    this->optionName = NULL;
    for (int i = 0; i < 10; i++)
        this->args[i] = NULL;
    this->noLabelOption = TRUE;
    
    this->label = (TEXT *)XtNewString(initial_token);
    this->lead_syntax = NULL;
    TEXT token[SYNTAX_LEN];
    TEXT expanded_arg[SYNTAX_LEN];
    BOOL put_back;
    STS sts;

    tearoff = False;
    owner_group->parent_interface->configuration_file->get_token (token, YES);
    mnemonic = '\0';
    if (token[0] == '_')
        {
        mnemonic = token[1];
        owner_group->parent_interface->configuration_file->get_token (token, YES);
        }

    this->accelerator = "";
    if (strchr (token, '<') != NULL) // Is this an accelerator?
     {
       this->accelerator = (TEXT *)XtNewString(token);
           if (strchr (this->accelerator, '>') < strchr (this->accelerator, '<'))
            {
              printf ("Invalid accelerator '%s' will be ignored.\n", token);
              this->accelerator = "";
            }
       owner_group->parent_interface->configuration_file->get_token (token, YES);
     }

    this->accessPathname = NULL;

    while (token[0] == '-')
        {
        ltx_debug ("args", "Found argument <%s> on button defn; ignoring for now.\n", token);
    put_back = NO;
        if (strcmp (token, "-access") == 0)
            {
            owner_group->parent_interface->configuration_file->get_token (token, YES);
            this->accessPathname = (TEXT *)XtNewString(expand_tilde_name(token));
            }
        if (strcmp(token, "-tearoff") == 0)
            {
            this->tearoff = TRUE;
            }
        else if (strcmp (token, "-help") == 0)
            {
            owner_group->parent_interface->configuration_file->get_token (token, YES);
            this->setHelp (token, owner_group->parent_interface);
            }
    // parse button groups -- -group bgroup1, bgroup2, ... f.<function>
    else if (strcmp (token, "-group") == 0)
        {
        tkn_set_delims (",", TOK_DELIM);
        owner_group->parent_interface->configuration_file->get_token (token, YES);
        this->button_group_names.append_uniq (str_make(token));
        while (!(owner_group->parent_interface->configuration_file->get_token (token, YES)))
            {
            if (token[0] != ',')
                {
                put_back = YES;
                break;
                }
            else
                {
                owner_group->parent_interface->configuration_file->get_token (token, YES);
                this->button_group_names.append_uniq (str_make(token));
                }
            }
        }
    else if (strcmp (token, "-format") == 0)
        {
        owner_group->parent_interface->configuration_file->get_token (token, YES);
        this->lead_syntax =
           (TEXT *)XtNewString(processVariableDefinition(owner_group->parent_interface,
                               token));
        }
    else
        {
        printf ("Unknown option '%s' will be ignored.\n", token);
        }
    if (!put_back)
        owner_group->parent_interface->configuration_file->get_token (token, YES);
        }
    this->function = (TEXT *)XtNewString(token);

    if ( strcmp (this->function, "f.specialOption") == 0)
        {
        owner_group->parent_interface->configuration_file->get_token (token, YES);
        this->optionName = (TEXT *)XtNewString( token);
        }
    else
        {
        for (int i = 0; i < MAX_I_ARGS; i++)
            {
            owner_group->parent_interface->configuration_file->get_token (token, NO);
            if (i == 0 && (strcmp (this->function, "f.syntax") == 0 ||
                           strcmp (this->function, "f.group_syntax") == 0))
                // processVariableDefinition is called to process %var% variables
	        // which need to have their % characters doubled -- this must not
	        // be done for other arguments of this or any function since the %
	        // signs must remain unchanged; for f.syntax arg[0],
	        // str_expand_from_env will be called by the tool's command
	        // processor later
                this->args[0] =
                    (TEXT *)XtNewString(processVariableDefinition (owner_group->parent_interface,
                                 token));
            else
                {
	        // clears sts each time called
                str_expand_from_env (token, expanded_arg, sts);
                this->args[i] = (TEXT *)XtNewString(expand_tilde_name(expanded_arg));
                if (!sts.ok())
                    fprintf (stderr, "ERROR in definition of %s: %s\n",
                             initial_token, sts.msg());
                }
	    }
        } //end else (if ( strcmp (this->function, "f.specialOption") == 0)

    if (this->lead_syntax && strcmp (this->function, "f.dialog") != 0 &&
                             strcmp (this->function, "f.popup")  != 0)
        fprintf (stderr, "Invalid use of -format switch in definition of %s. Ignored.\n",
                          initial_token);

    // assign default value to variable if any
    if (configVariable && (this->args[1][0] != '\0'))
        configVariable->value (this->args[1]);

    owner_group->parent_interface->configuration_file->flush_tokens ();

    ltx_debug ("help", "This (%x) button instantiated: named '%s'; mnemonic '%c'; accelerator '%s'; command '%s'\n", this, label, mnemonic, accelerator, args[0]);
};

// The destructor
BUTTON::~BUTTON ()
{
   XtFree(label);
   //     delete label;
    delete function;
    delete lead_syntax;
    for (int i = 0; i < MAX_I_ARGS; i++)
        XtFree (args[i]);
    TEXT *p = NULL;
    for (int j = 0; j < button_group_names.len(); j++)
      if ((p = button_group_names[j]))
	delete [] p;
};



Widget ENTRY::create_entry (Widget, Boolean)
    {
    return NULL;
    }


//-h- void BUTTON::print ()
void BUTTON::print ()
{
    TRACE trace = "BUTTON::print ()";

    iprintf ("<%s, _%c, '%s', %s, %s>\n", label, mnemonic, accelerator, function, args[0]);
}



//  NOTE: These *_activate routines should be delegated to the appropriate
//  classes instead (though I don't know what "appropriate" means quite yet.


//-h- static void syntax_activate (Widget widget, BUTTON * btn, XmAnyCallbackStruct * /* str */)
static void syntax_activate (Widget widget, BUTTON * btn,
                             XmAnyCallbackStruct * cbs)
    {
    TRACE trace = "syntax_activate (Widget widget, BUTTON * btn, XmAnyCallbackStruct * str)";

    if (ltx_debug ("syntax"))
        {
        iprintf ("Activating: \n");
        INDENT;
            btn->print();
        UNDENT;
        };

    TEXT buffer[1024];
    btn->apply_args (buffer);

    btn->owner_group->parent_interface->execute_syntax (buffer, widget, cbs);
    };

//-h- static void action_all_activate (Widget, BUTTON * btn, XmPushButtonCallbackStruct * cbs)
//
//  Activate all active buttons which are common children of this button.
//
static void action_all_activate (Widget widget, BUTTON * btn, XmPushButtonCallbackStruct * cbs)
{
    TRACE trace = "action_all_activate (Widget widget, BUTTON * btn, XmAnyCallbackStruct * str)";

    TEXT buffer[1024];
    XmString str;
    Boolean enabled;
    char* mystr;
    char buf[1024];
    int debug = 0;

    btn->apply_args (buffer);

    // Get the parent widget,we'll click on all it's active children
    WidgetList children;
    Cardinal num_children;
    XtVaGetValues(XtParent(widget),
                  XmNchildren, &children,
                  XmNnumChildren, &num_children,
                  NULL);
    if(debug)
      fprintf(stdout, "--- Got %i num_children -- \n", num_children);

    // For each child, check if the widget item is sensitive.
    // If it is, execute it's activate callback.
    for (Cardinal i = 0; i < num_children; ++i)
    {
      XtVaGetValues (children[i],
                     XmNlabelString, &str, 
                     XmNsensitive, &enabled,
                     NULL);
         
      mystr = buf;
      XmStringGetLtoR(str, XmSTRING_DEFAULT_CHARSET, &mystr);
      if(debug)
        fprintf(stdout, "STRING %i: %s \n", i, mystr);
      XmStringFree(str);

      // Activate the child, but if it's this one, skip it or we'll be in 
      // an infinite loop. 
      if((widget != children[i]) && XtIsSensitive(children[i]))
        {
          if(debug)
            fprintf(stdout, "             -- ExecuteCallback!\n");
          XtCallCallbacks (children[i], XmNactivateCallback, NULL);
        }
    }

    // Now execute any syntax we have associated with this entry
    if(strcmp(buffer, "") != 0)
      {
        if(debug)
          fprintf(stdout, "-- Syntax was used: [%s]\n", buffer);
        btn->owner_group->parent_interface->execute_syntax (buffer, widget, cbs);
      }
}

//-h- static void action_activate (Widget, BUTTON * btn, XmPushButtonCallbackStruct * cbs)
static void action_activate (Widget, BUTTON * btn, XmPushButtonCallbackStruct * cbs)
{
    TRACE trace = "action_activate (Widget widget, BUTTON * btn, XmAnyCallbackStruct * str)";

    TEXT buffer[1024];
    btn->apply_args (buffer);

    if (ltx_debug ("action"))
        {
        iprintf ("Activating action: \n");
        INDENT;
            btn->print();
        UNDENT;
        iprintf ("Action: %s\n", buffer);
        iprintf ("Posting widget: %s\n", XtName (btn->owner_group->parent_interface->postingWidget));
        };

    XtCallActionProc (btn->owner_group->parent_interface->postingWidget, buffer, cbs->event, NULL, 0);
};

//-h- void BUTTON::apply_args (TEXT * buffer)
void BUTTON::apply_args (TEXT * buffer)
{
    TRACE trace = "void BUTTON::apply_args (TEXT * buffer)";

    TEXT * argument = this->owner_group->parent_interface->args[0];
    ltx_debug ("syntax", "Applying argument '%s' to syntax '%s'.\n", argument, this->args[0]);

    sprintf (buffer, this->args[0], argument);
    ltx_debug ("syntax", "Resulting syntax is '%s'\n", buffer);
}

//-h- static void dialog_activate (Widget w, DIALOG_DEFN * dialog_defn, XmAnyCallbackStruct * str)
static void dialog_activate (Widget w, DIALOG_DEFN * dialog_defn, XmAnyCallbackStruct * str)
{
    TRACE trace = "void dialog_activate (Widget widget, DIALOG_DEFN * dialog_defn, XmAnyCallbackStruct * str)";

    TEXT * args[10];
    dialog_defn->fromButton = True;
    dialog_defn->post (args, 0, w, str->event);
    dialog_defn->fromButton = False;
};

//-h- static void popup_activate (Widget w, POPUP_DEFN * popup_defn, XmPushButtonCallbackStruct *cbs)
static void popup_activate (Widget w, POPUP_DEFN * popup_defn, XmPushButtonCallbackStruct *cbs)
    {
    popup_defn->post (NULL, 0, w, cbs);
    }


//-h- static void panel_deactivate (Widget /* widget */, INTERFACE * interface, XmAnyCallbackStruct * /* str */)
static void panel_deactivate (Widget /* widget */, INTERFACE * interface, XmAnyCallbackStruct * /* str */)
{
    TRACE trace = "void panel_activate (Widget widget, INTERFACE * interface, XmAnyCallbackStruct * str)";

    interface->panel_area->post (NULL);
};

//-h- static void panel_activate (Widget w, PANEL_DEFN * panel_defn, XmAnyCallbackStruct * str)
static void panel_activate (Widget w, PANEL_DEFN * panel_defn, XmAnyCallbackStruct * str)
{
    TRACE trace = "void panel_activate (Widget widget, PANEL_DEFN * panel_defn, XmAnyCallbackStruct * str)";

    TEXT * args[10];
    panel_defn->post (args, 0, w, str->event);
};


//-h- static void multiPanel_activate (Widget w, MULTI_PANEL *multi_panel, XmAnyCallbackStruct * str)
//
// Callback function to post a MULTI_PANEL panel
//
static void multiPanel_activate (Widget w, MULTI_PANEL *multi_panel, XmAnyCallbackStruct * str)
{
    TRACE trace = "void multiPanel_activate (Widget widget, MULTI_PANEL * multi_panel, XmAnyCallbackStruct * str)";

    TEXT * args[10];
    multi_panel->post (args, 0, w, str->event);
};


//-h- static void post_menu (Widget /* widget */, Widget menu, XmAnyCallbackStruct * str)
static void post_menu (Widget /* widget */, Widget menu, XmAnyCallbackStruct * str)
{
    TRACE trace = "void post_menu (Widget /* widget */, caddr_t, XmAnyCallbackStruct * str)";

//  DefineArgs (10);
//  SetArg (XmNwhichButton, &button);
//  GetValues (menu);

//  if (str->event->xbutton.button == button)
    if (str && str->event)
        {
        XmMenuPosition (menu, (XButtonPressedEvent *)(str->event));
        }
    else
        {
        ltx_debug ("posting", "callback struct = %x\n", str);
        if (str)
            ltx_debug ("posting", "callback event  = %x\n", str->event);
        }

    posted_menu = menu;
    XtManageChild (menu);
}

//-h-   XtCallbackProc dismissMenu (Widget, menu, XmAnyCallbackStruct *)
//      Widget                  -- unused
//      XtPointer menu          -- unused
//      XmAnyCallbackStruct *   -- unused
//
//  Added to the activateCallback list for menu buttons in panel menus so
//  selecting the button with m1 dismisses the menu.
//
void dismissMenu (Widget, XtPointer, XmAnyCallbackStruct *)
    {
    if (posted_menu)
        {
        XtUnmanageChild (posted_menu);
        posted_menu = NULL;
        }
    }


//-h-   VOID set_button_groups (button, btn, access)
//      BUTTON *button          -- a BUTTON object
//      Widget btn              -- the associated widget
//      Boolean access          -- -access option result
//
//  Sets up button groups associated with a BUTTON object.
//
static VOID set_button_groups (BUTTON *button, Widget btn, Boolean access)
    {

    for (INT i = 0; i < button->button_group_names.len(); i++)
        {
        ButtonGroup *bgroup;
        bgroup = button->owner_group->parent_interface->addButtonToGroup
            ( button->button_group_names[i], btn);
        delete [] (button->button_group_names[i]);
        if (!access)
            bgroup->forceOff (btn);
        }
    button->button_group_names.clear();
    }



//-h- Widget BUTTON::create_entry (Widget parent, Boolean hasPanelAncestor)
Widget BUTTON::create_entry (Widget parent, Boolean hasPanelAncestor)
{
    Widget btn;
    XmString str = NULL;

    TRACE trace = "Widget BUTTON::create_entry (Widget parent, Boolean hasPanelAncestor)";
    Boolean isPixmap = (strlen (this->label) > 0) && this->label[0] == '@';
    Boolean usable = False;

    //  In order to ensure a uniform naming policy, check here to make sure
    //  that an f.dialog button has a "..." suffix.  If not, add the suffix.
    if (!isPixmap && (strcmp (this->function, "f.dialog") == 0 ||
                      strcmp (this->function, "f.popup")  == 0))
        {
        if ((strlen (this->label) < 3)
            ||
            (strcmp ((TEXT *)(this->label + strlen(this->label) - 3), "...") != 0))
            {
            TEXT buffer[256];
            strcpy (buffer, this->label);
            strcat (buffer, "...");
            XtFree(label);
            this->label = (TEXT *)XtNewString (buffer);
            }
        }

    XmString acceleratorString = NULL;
    DefineArgs (10);
    SetArg (XmNmnemonic, this->mnemonic);
    if (strlen (this->accelerator) > 0)
       {
       char buffer[1024];
       strcpy (buffer, this->accelerator);
       *strchr (buffer, '<') = '\0';
       const char *beyond = strchr(this->accelerator, '>') + 1;
       if (buffer[0] != '\0')
	  strcat (buffer, "+");
       strcat (buffer, beyond);
       acceleratorString = XmStringCreateSimple (buffer);
       SetArg (XmNacceleratorText, acceleratorString);

       // Set XmNaccelerator if not "led.uic" or if accelerator is not
       // cntl-C.  This case is handled in "editor/debugger.cxx" and
       // "editor/gui_server.cxx" because cntl-C has two meanings in
       // led: it resets a Cadence program and it copies selected text.
       if (strcmp("led.uic", owner_group->parent_interface->filename) != 0 ||
           (strcmp(this->accelerator, "Ctrl<Key>C") != 0 && strcmp(this->accelerator, "Ctrl<Key>c") != 0))
           {
           SetArg (XmNaccelerator, this->accelerator);
           }
       }

    if (isPixmap)
       {
       Pixel fg, bg;
       XtVaGetValues (parent,
		      XmNforeground, &fg,
		      XmNbackground, &bg,
		      NULL);

#if defined(LINUX_TARGET)
       TEXT szPixmapPath [MAXPATHLEN];

       if (this->label[1] == '~')
           {
           struct passwd password;
	       sprintf (szPixmapPath, "%s/%s", ltx_getHomeDir(password), &this->label[2]);
           }
       else
           {
           strcpy (szPixmapPath, &this->label[1]);
           }

       Pixmap pixmap = XmGetPixmap (XtScreen(parent), szPixmapPath, fg, bg);
#else
       Pixmap pixmap = XmGetPixmap (XtScreen(parent), (char *)&this->label[1], fg, bg);
#endif // LINUX_TARGET

       if (pixmap == XmUNSPECIFIED_PIXMAP)
	  {
          printf ("Error: Can't read pixmap '%s'.\n", &this->label[1]);
	  SetArg (XmNlabelString, XmStringCreateSimple(const_cast<char *>("!error-in-pixmap!")));
	  }
       else
	  {
	  SetArg (XmNlabelType, XmPIXMAP);
	  SetArg (XmNlabelPixmap, pixmap);
	  }
       }
    else // i.e., is not a pixmap
       {
       str = XmStringCreate (this->label, XmSTRING_DEFAULT_CHARSET);
       SetArg (XmNlabelString, str);
      // SetArg (XmNlabelString, XmStringCreate (this->label, XmSTRING_DEFAULT_CHARSET));
       }

    const Boolean isAccessible = (this->accessPathname == NULL) ||
     	                         (access (this->accessPathname, X_OK) == 0);

    ltx_debug ("panel", "Button within %s\n", this->owner_group->class_name());


    if (!strcmp (this->function, "f.syntax"))
        {
          SetArg (XmNsensitive, isAccessible);
          XtManageChild (btn = XmCreatePushButton (parent, this->label, args, n));
          XtAddCallback (btn, XmNactivateCallback, (XtCallbackProc)syntax_activate, (XtPointer)this);
          set_button_groups (this, btn, isAccessible);
        }
    else if(!strcmp (this->function, "f.group_syntax"))
        {
          SetArg (XmNsensitive, isAccessible);
          XtManageChild (btn = XmCreatePushButton (parent, this->label, args, n));
          XtAddCallback (btn, XmNactivateCallback, (XtCallbackProc)syntax_activate, (XtPointer)this);
          this->button_group_names.append_uniq (str_make((TEXT*)this->label));
          set_button_groups (this, btn, isAccessible);
        }
    else if (!strcmp (this->function, "f.action"))
        {
	SetArg (XmNsensitive, isAccessible);
        XtManageChild (btn = XmCreatePushButton (parent, this->label, args, n));
        XtAddCallback (btn, XmNactivateCallback, (XtCallbackProc)action_activate, (XtPointer)this);
        set_button_groups (this, btn, isAccessible);
        }
    else if (!strcmp (this->function, "f.allbutton"))
        {
	SetArg (XmNsensitive, isAccessible);
        XtManageChild (btn = XmCreatePushButton (parent, this->label, args, n));
        XtAddCallback (btn, XmNactivateCallback, (XtCallbackProc)action_all_activate, (XtPointer)this);
        set_button_groups (this, btn, isAccessible);
        }
    else if (!strcmp (this->function, "f.menu"))
        {
        //  NOTE: The code here for f.menu, f.dialog, and f.panel is very
	//similar. There must be some factoring to be done.
        SetArg (XmNsensitive, FALSE);
        TBOOL in_panel = !ltx_debug ("menuBarInPanel") &&
	                 strcmp (this->owner_group->class_name(), "PANEL_DEFN") == 0;
        if (in_panel)
            XtManageChild (btn = XmCreatePushButton (parent, this->label, args, n));
        else
            XtManageChild (btn = XmCreateCascadeButton (parent, this->label, args, n));

        //  set_button_groups (this, btn, isAccessible);
        TEXT * menu_name = this->args[0];
        GROUP_DEFN * defn = this->owner_group->parent_interface->find (menu_name);
        if (!defn) // not found?
            printf ("Error: Menu '%s' is not defined.\n", menu_name);
        else if (strcmp (defn->class_name(), "MENU_DEFN") != 0) // not a MENU_DEFN?
            printf ("Error: '%s' does not denote a menu.\n", menu_name);
        else // MENU_DEFN!
            {
	    Widget menu = ((MENU_DEFN *) defn)->create_menu (parent, menu_name, !in_panel,
	                   in_panel || hasPanelAncestor);

            //if a -tearoff was found for this menu
            if(this->tearoff)
                XtVaSetValues(menu,
                              XmNtearOffModel, XmTEAR_OFF_ENABLED,
                              NULL);

            NoArgs ();
            SetArg (XmNsensitive, isAccessible);
            if (!in_panel)
                {
                SetArg (XmNsubMenuId, menu); // macro needs braces around it!
                }
            else // in_panel
                XtAddCallback (btn, XmNactivateCallback, (XtCallbackProc)post_menu, (XtPointer)menu);
            SetValues (btn);
            set_button_groups (this, btn, isAccessible);
            }
        }
    else if (!strcmp (this->function, "f.dialog"))
        {
        XtManageChild (btn = XmCreatePushButton (parent, const_cast<char *>("menu_button"), args, n));

        TEXT * dialog_name = this->args[0];
        GROUP_DEFN * defn = this->owner_group->parent_interface->find (dialog_name);

	// It seems that when we desensitive bitmap, it doesn't know how
	// to be displayed "grayed-out".  This makes some sort of sense
	// but I don't know what to do about it.
        if (!defn) // not found?
            printf ("Error: Dialog '%s' is not defined.\n", dialog_name);
        else if (strcmp (defn->class_name(), "DIALOG_DEFN") != 0) // not a DIALOG_DEFN?
            printf ("Error: '%s' does not denote a dialog.\n", dialog_name);
        else // DIALOG_DEFN!
            {
            XtAddCallback (btn, XmNactivateCallback, (XtCallbackProc)dialog_activate, (XtPointer)defn);
            usable = True;
            }
	    XtVaSetValues (btn, XmNsensitive, usable && isAccessible,
                            XmNuserData, (XtPointer)this, NULL);

        set_button_groups (this, btn, isAccessible && usable);
        }

    else if (!strcmp (this->function, "f.popup"))
        {
        XtManageChild (btn = XmCreatePushButton (parent, const_cast<char *>("menu_button"), args, n));

        TEXT * popup_name = this->args[0];
        GROUP_DEFN * defn = this->owner_group->parent_interface->find (popup_name);

        if (!defn) // not found?
            printf ("Error: Popup '%s' is not defined.\n", popup_name);
        else if (strcmp (defn->class_name(), "POPUP_DEFN") != 0) // not a POPUP_DEFN?
            printf ("Error: '%s' does not denote a popup.\n", popup_name);
        else // POPUP_DEFN!
            {
            XtAddCallback (btn, XmNactivateCallback, (XtCallbackProc)popup_activate, (XtPointer)defn);
            usable = True;
            }
	    XtVaSetValues (btn, XmNsensitive, usable && isAccessible,
                            XmNuserData, (XtPointer)this, NULL);

        POPUP_DEFN *pdefn = (POPUP_DEFN *)defn;
        if (pdefn)
            pdefn->setWidget (btn);

        set_button_groups (this, btn, isAccessible && usable);
        }

    else if (!strcmp (this->function, "f.panel"))
        {
        SetArg (XmNsensitive, FALSE);
        XtManageChild (btn = XmCreatePushButton (parent, const_cast<char *>("panel_button"), args, n));

        TEXT * panel_name = this->args[0];
        //  NOTE: This may be a kludge for 'panel_defn's.  Why can't we use
        //  this code at the GROUP_DEFN level?  This check for a null panel
        //  name screws up the attempt to move this code up a level.
        if (strcmp (panel_name, "") == 0)
            {
            XtAddCallback (btn, XmNactivateCallback, (XtCallbackProc)panel_deactivate,
			   (XtPointer)(this->owner_group->parent_interface));

            NoArgs ();
            SetArg (XmNsensitive, isAccessible);
            SetValues (btn);
            set_button_groups (this, btn, isAccessible);
            }
        else
            {
            GROUP_DEFN * defn = this->owner_group->parent_interface->find (panel_name);
            if (!defn) // not found?
                printf ("Error: Panel '%s' is not defined.\n", panel_name);
            else if (strcmp (defn->class_name(), "PANEL_DEFN") != 0) // not a PANEL_DEFN?
                printf ("Error: '%s' does not denote a panel.\n", panel_name);
            else // PANEL_DEFN!
                {
		//if not a multi panel's subpanel.
                if(! defn->isMultiPanelChild() )
                    XtAddCallback (btn, XmNactivateCallback, (XtCallbackProc)panel_activate, (XtPointer)defn);

                NoArgs ();
                SetArg (XmNsensitive, isAccessible);
                SetValues (btn);
                set_button_groups (this, btn, isAccessible);
                }
            }
        }
    //is it a multi panel?
    else if (!strcmp (this->function, "f.multiPanel"))
        {

        SetArg (XmNsensitive, FALSE);
        XtManageChild (btn = XmCreatePushButton (parent, const_cast<char *>("multipanel_button"), args, n));

        TEXT * multiPanel_name = this->args[0];

        if (strcmp (multiPanel_name, ""))
            {
            GROUP_DEFN * defn = this->owner_group->parent_interface->find (multiPanel_name);
            if (!defn) // not found?
                printf ("Error: multiPanel '%s' is not defined.\n", multiPanel_name);
            else if (strcmp (defn->class_name(), "MULTI_PANEL") != 0) // not a MULTI_PANEL?
                printf ("Error: '%s' does not denote a panel.\n", multiPanel_name);
            else // MULTI_PANEL!
                {
                XtAddCallback (btn, XmNactivateCallback, (XtCallbackProc)multiPanel_activate, (XtPointer)defn);

                NoArgs ();
                SetArg (XmNsensitive, isAccessible);
                SetValues (btn);
                set_button_groups (this, btn, isAccessible);
                }
            }
	else
	    printf ("Error: f.multiPanel function requires a name\n");
        }
    else if (!strcmp (this->function, "f.specialOption"))
        {
        btn = this->owner_group->parent_interface->createPanelOptionMenu(parent, this->label, this->optionName);
        set_button_groups (this, btn, isAccessible);
        }
    else if (!strcmp (this->function, "f.separator"))
        {
        XtManageChild (btn = XmCreateSeparator (parent, const_cast<char *>("separator"), args, n));
        }
    else if (!strcmp (this->function, "f.label"))
        {
        XtManageChild (btn = XmCreateLabel (parent, const_cast<char *>("f_dot_label"), args, n));
        }
    else if (!strcmp (this->function, "f.nop"))
        {
        XtManageChild (btn = XmCreatePushButton (parent, const_cast<char *>("nop_button"), args, n));
        //  NOTE: The function 'f.nop' is a valid function.  Unlike the MWM
        //  equivalent, it is sensitive.  It's used to effectively cancel
        //  actions at the end of a menu chain.  Should there be another
        //  function to signal insensitive buttons?
        }
    else
        {
        printf ("Error: Function '%s' is invalid within '%s'.\n", this->function, this->owner_group->name);
        SetArg (XmNsensitive, FALSE);
        XtManageChild (btn = XmCreateCascadeButton (parent, const_cast<char *>("error_button"), args, n));
        //  NOTE: We used to instantiate a push button for an invalid function
        //  but a push button is not allowed within a menubar.  The X toolkit
        //  was issuing a warning.  Now we use a cascade button which should
        //  be legal everywhere (though it might look weird).
        //
        //  NOTE: It seems, on further inspection, that cascade buttons that
        //  are insensitive appear like push buttons.  Therefore, the
	//  "weirdness' factor may not come into play.
        }

    if (str)
        XmStringFree(str);
    
    XmStringFree (acceleratorString);
    
    if (this->hasHelp())
        XtAddCallback (btn, XmNhelpCallback, interfaceHelpCB, (XtPointer)this);

    ltx_debug ("help", "This (%x) button created: widget '%x'.\n", this, btn);
    return btn;
};
