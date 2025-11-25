#ifdef CLASS_DOC

/*-I-*/
NAME
    INTERFACE - user-configurable interface builder

/*-I-*/
SYNOPSIS
    INTERFACE (
        TEXT* file_name,
        TEXT* menubar_name,
        Widget top_level,
        Widget menubar,
        Widget panel,
        XtCallbackProc command_executor);

    const TEXT *configFileUsed (VOID);


    STATIC_MEMBER BOOL configFileExists (TEXT *szEnvVar, TEXT *szCmdLine,
										 TEXT *szLeaf);


    VOID register_menu     (TEXT* name, Widget menu);
    VOID register_dialog   (TEXT* name, Widget dialog);
    VOID register_panel    (TEXT* name, Widget panel);

    BOOL is_registered     (const char *name);

    VOID addMenuHandler    (Widget w, MenuHandlerProc cb);

    VOID do_default_action (TEXT* name, TEXT * args[], COUNT arg_count, Widget w, XEvent * event)
    VOID post              (TEXT* name, TEXT * args[], COUNT arg_count, Widget w, XEvent * event);

    VOID instantiate ();

    VOID setStatusArea (const char * name, const char * value, const char  *color = NULL);

    VOID execute_syntax (TEXT* command, Widget, XtPointer = NULL);

/*-I-*/
DESCRIPTION
    The class INTERFACE can be used to instantiate a user-defined interface
    for a tool.  The interface is configured with a menubar, pulldown and popup
    menus, panels, and dialogs.  The actual functionality supported is described
    in the sections INTERFACE SYNTAX and INTERFACE FUNCTIONS below.

    Creating a user interface is done in three parts: (1) parsing a configuration
    file, (2) registering any built-in components, and (3) instantiating the
    interface.  The first part is done by calling the 'INTERFACE' constructor.
    The second part is done by calling the 'register_*' member functions.  The
    last part is done by calling the 'instantiate' member function.

    Once instantiated, the interface is mostly self-driven.  Usually, no further
    programmatic interaction is required.  The various components of the interface
    will appear as the user interacts with the tool.  Menus will popdown, dialogs
    will be posted, panels will replace other panels all determined by the
    contents of the configuration file.

    Nevertheless, the program is allowed finer control.  Popup menus can be made
    to appear via the 'post' member function.  Dialogs and panels may also
    be posted.  The program can therefore use much more complicated logic to
    determine what to post when than the straightforward point and click interface
    described by the configuration file.

    Programmatic control must be used to set values for "status areas"; the
    'setStatusArea' member is defined for this purpose.

    /*** Note: The following is not currently true but it is where we are
     ***       headed.  We need to meld Help, Errors, and Interface together.
     ***/
    An INTERFACE can only be instantiated after instantiating the global ERRORS and
    HELP_WIDGET managers.

/*-H-*/
METHODS
    INTERFACE (
        TEXT* file_name,
        TEXT* menubar_name,
        Widget top_level,
        Widget menubar,
        Widget panel,
        XtCallbackProc command_executor,
		TEXT *env_var = NULL,
		TEXT *cmd_line = NULL);

        The first thing the constructor does is attempts to locate a config
        file. The search is based on the three parameters file_name, env_var,
        and cmd_line (see configFileExists() below).

        The constructor parses the configuration file found in it search
        and stores an internal representation of the interface.  The
        MenuBar definition found in the configuration file that corresonds
        to the name 'menubar_name' determines the contents of the 'menubar'
        widget.  (Currently, the 'menubar_name' parameter is ignored.  The
        first MenuBar definition in the file is used.)

        The programmer must previously initialize a top-level widget, a
        menubar widget, and a panel widget.  These are then supplied to
        constructor.  Since the programmer creates these widgets beforehand,
        they are managed exactly where the programmer requires them to be
        managed.  No hard assumptions are made about where the components
        appear in the overall interface.  However, the panel widget should
        be an XmForm created as an unmanaged child of a paned window in order
        to support the semantics designed for User Configurability.

        All syntax generated (via f.syntax and f.dialog functions) will be
        delivered to the callback function denoted by 'command_executor'.
        The callback returns a VOID value and takes a single TEXT*
        argument -- the argument being the command.

	BOOL configFileExists (TEXT *szEnvVar, TEXT *szCmdLine, TEXT *szLeaf)

        Attempt to locate a valid configuration file. Check parameters left
        to right until a file is found. Returns a boolean indicating whether
        or not a valid config file exists. szEnvVar is the name of an
        environment variable to check, szCmdLine is a path or leaf from the
        command line arguments, and szLeaf is the leaf name of the default
        config file. The search logic is as follows:
        szEnvVar set?
            is it a leaf and found in uic path?
                copy into buffer and mark one as found.
            else does it exist?
                copy it into buffer and mark one as found.
        szCmdLine set?
            is it a leaf and found in uic path?
                copy into buffer and return YES.
            else does it exist?
                copy it into buffer and return YES.
        szLeaf set and none found yet?
            found in uic path?
                copy into buffer and return YES.
        return one found.

    VOID register_menu   (TEXT* name, Widget menu);
    VOID register_dialog (TEXT* name, Widget dialog);
    VOID register_panel  (TEXT* name, Widget panel);

        Some components of an interface, due to their complexity, cannot be
        described via the syntax defined for user-configurability.  Such
        components will have to be hand-crafted and then registered with
        the interface manager.  In this manner, these so-called "built-in"
        components can at least be accessed via the user-defined components.
        The 'name' used on registering the component is the name that can
        be entered into the configuration file to access that component.
        The policy, then, is that each tool with built-in components should
        publish the names of such components so that they can be named from
        within a configuration file.

    BOOL is_registered (TEXT* name);

        Sometimes it is important to know whether a certain component exists.
        This function returns whether the component identified by 'name' is
        registered within the interface.

    const TEXT *configFileUsed (VOID);

        Returns the path of the file used to create the interface. This is
        determined during the constructor.

/*-p-*/
    typedef INT (*MenuHandlerProc) (Widget, XtPointer, String *, String *, Cardinal *);
    VOID addMenuHandler (Widget w, MenuHandlerProc = NULL);

        Calling 'addMenuHandler' with a widget 'w' permits the INTERFACE
        class to add an event handler to 'w' to monitor M3 press events
        in order to cause a registered menu to popup.  The name of the
        menu is formed by concatenating the value of XtName(w) and the
        string "PopupMenu" (e.g., "tpadPopupMenu").

    VOID do_default_action (TEXT* name, TEXT * args[], COUNT arg_count, Widget w, XEvent * event)

        The first item of a menu is termed the "default item".  Calling
        'do_default_action' is equivalent to posting the menu denoted by
        'menu_name' and then having the user select this first item.  See
        the description of 'post' for further details on the other parameters.

    VOID instantiate ();

        Once all components have been created -- user-configured ones by the
        constructor parsing the configuration file and tool-configured ones
        by the 'register_*' methods -- the interface can be instantiated via
        this member function.

    VOID setStatusArea (TEXT* name, TEXT* value, TEXT *color = NULL);

        Used to set the status area denoted by 'name' to contain the value
        'value' and to have the color 'color'.

    VOID post (TEXT* name, TEXT* args[], COUNT arg_count, Widget w, XEvent * event);

        A component of the interface can be made to appear programmatically.
        The 'post' member function will post the component whose name is
        denoted by 'name'.  Additionally, if the component is parameterized,
        the arguments are passed as an array of text strings in 'args' with the
        actual number of arguments being used passed in 'arg_count'.  The
        widget and event that trigger the posting should be passed in
        'widget' and 'event'; the widget is used to fire off actions; the
        event is used to position the component appropriately.

    VOID postPacify(TEXT * fname);
    VOID spinPacify(VOID);
    VOID killPacify(VOID);
    VOID reversePacify(VOID);

        These functions create and update a home-made dialog that keeps the
        user pacified when the interface is being constructed.  They are not
        meant to be used outside of the interface class.


    VOID         postNullPanel();
        posts the none (empty) panel.

    Widget createPanelOptionMenu(Widget parent, TEXT* label, TEXT* arg)
        creates an option menu on a panel. The function, value, and label
	of the menu items are provided by the caller tool.

    VOID setOptionHistory(const char* name, const char* value)
       	Given the name of the option menu(only those created by the above
        method), it finds the option menu and sets its XmNmenuHistory resource.

    Widget getOptionID(char* option_name)
       	Given the name of the option menu(only those created by the above
        method), it returns the option menu widget or NULL.

    Boolean updateOptionFunction(char *name, Widget button, TEXT* val, TEXT* whole_function)
        Given the name of the option menu(only those created by the above
        method), it returns the true if it is able to change the val and whole_function
        of the corresponding widget.

/*-H-*/
EXAMPLES

    /* Create the overall window appearance. */
    XtToolkitInitialize ();
    const XtAppContext applicationContext = XtCreateApplicationContext ();
      :
    const Widget top_level = XtAppCreateShell (...);

    const Widget main_window = XmCreateMainWindow (top_level, ...);
    XtManageChild (main_window);

    const Widget menubar = XmCreateMenuBar (main_window, ...);
    XtManageChild (menubar);

    const Widget paned_window = XmCreatePanedWindow (main_window, ...);
    XtManageChild (paned_window);

    /* Note that the panel area will be managed by the interface when required.
     * It should not be managed here.
     */
    const Widget panel = XmCreateForm (paned_window, ...);

    /* Create an interface initially filled with user-defined components
     * described in the configuration file "config.uic".
     */
    extern XtCallbackProc cmd_processor;
    INTERFACE interface ("config.uic", "<ignored>",
                         top_level, menubar, panel,
                         cmd_processor);

    /* Create a built-in dialog and register it with the interface. */
    XtSetArg (args[0], XmNmessageString, XmStringCreateLtoR ("<some message", ...));
    Widget builtin = XmCreateQuestionDialog (top_level, ...);

    interface.register_dialog ("builtin-dialog", builtin);

    /* Now instantiate the entire interface. */
    interface->instantiate ();

    /* Realize the entire interface and enter the event loop. */
    XtRealizeWidget(top_level);
    XtMainLoop();

    -----------------------------------------------------------------------

    /* Access to any component (user-defined or tool-defined) may be
     * programmatically controlled.  Such code would normally be embedded in a
     * callback function that is called via the XtMainLoop dispatcher.
     */
    interface.post ("builtin-dialog", (TEXT **) NULL, 0, (Widget)NULL, NULL);

    /* Add a menu handler to the text widget of the output pad within a
     * transcript pad.
     */
    interface.addMenuHandler (tpad->opad->wText);

    -----------------------------------------------------------------------

    /* See interfaceTest.cxx for an example of using a specialized menu handler
     * to post a menu whose actions are parameterized by the value of the
     * current selection.
     */

/*-H-*/
INTERFACE SYNTAX

 Legend:

    [...]       Optional item.
    '...'       Literal.
    (...)       English description of an item.
    function    A legal function defined in CONFIGURATION FUNCTIONS below.

    Any syntactic item ending in the suffix 'String' is simply a string token;
    the prefix gives some semantic intent.  A string token is either a single
    word or a quoted string (when whitespace is required).

 Syntax:

    interfaceDefn ::= groupDefn ...

    groupDefn     ::= menuBarDefn
                  ::= menuDefn
                  ::= panelDefn
                  ::= dialogDefn
                  ::= optionsDefn

    menuBarDefn   ::= 'MenuBar' nameString [title] [help] '{' buttonDefn ... '}'
    menuDefn      ::= 'Menu'    nameString [title] [help] '{' buttonDefn ... '}'
    panelDefn     ::= 'Panel'   nameString [title] [help] '{' buttonDefn ... '}'
    dialogDefn    ::= 'Dialog'  nameString [title] [help] '{' fieldDefn  ... '}'
    optionsDefn   ::= 'Options' nameString [title] [help] '{' optionDefn ... '}'

    buttonDefn    ::= label [mnemonic] [accelerator] [help] [access] function [args]
    mnemonic      ::= _character (e.g., "_B")
    accelerator   ::= (keyEvent as defined by X; e.g., "Shift<Key>F2")

    fieldDefn     ::= label [format] [help] function [args]
    format        ::= '-format' (printf-style format as defined in C language)

    optionDefn    ::= label ['-result' resultString] [help]

    label         ::= labelString | bitmapFile
    bitmapFile    ::= @pathnameString

    help          ::= '-help' [ helpSring | @pathnameString ]
    title         ::= '-title' titleString
    access        ::= '-access' pathnameString

    args          ::= argString ...

 Comments:

    A '!' character starts a comment; the '!' character and the
    remainder of the line are ignored by the interface builder.

 Notes:

    The "feel" of this syntax is intended to be similar to the syntax defined
    for a Motif configuration file.  You can sometimes garner semantic intent
    here by reflecting on the Motif syntax as well.

    For any groupDefn, the "nameString" is used as the title of the group if
    "title" is not present.  In the case of a PanelDefn, you must explicitly set
    title to "" in order to prevent a title from being displayed.

    Each buttonDefn, fieldDefn, and optionDefn must be completed on a single line.



    Such definitions cannot span lines.


/*-H-*/
INTERFACE ELEMENTS AND FUNCTIONS

/*-I-*/
MenuBar Definition

  Syntax:

    menubarDefn ::= 'MenuBar' nameString [title] [help] '{' buttonDefn ... '}'

    buttonDefn    ::= label [mnemonic] [accelerator] [help] [access] function [args]

  Description:

    A menuBar is usually instantiated at the top of the main window for an
    application.  The optional title is ignored for menubars since menubars do
    not have a title component to them.

  Allowed Functions:

    'f.menu' menuNameString args

        Creates a button that, when pressed, pops up the named menu after
        substituting args for the formal parameters in the menu definition.

/*-H-*/
Menu Definition

  Syntax:

    menuDefn   ::= 'Menu' nameString [title] [help] '{' buttonDefn ... '}'

    buttonDefn ::= label [mnemonic] [accelerator] [help] [access] function [args]

  Description:

    A menuDefn can be used to define pulldown and popup menus.  The title
    component is only valid for popup menus.

  Allowed Functions:

    'f.action' actionString

        Creates a button that, when pressed, causes an action to be called.
        Note that actions are not defined within a user interface configuration
        file; rather, they are defined by the widgets themselves.

    'f.dialog' dialogNameString args

        Creates a button that, when pressed, pops up the named dialog after
        substituting args for the formal parameters in the dialog definition.

    'f.menu' menuNameString args

        See MenuBar functions.

    'f.nop'

        Creates a button that, when pressed, causes the menu to be unmapped.

    'f.panel' panelNameString args

        Creates a button that, when pressed, displays the named panel in the
        panel area after substituting args for the formal parameters in the
        panel definition.  Any previously displayed panel is unmapped.

    'f.multiPanel' panelName

	creates a button to map a panel, which contains other panels.

    'f.separator'

        Creates a horizontal line.  The label associated with the menu
        entry is ignored (but must be present).

    'f.syntax' commandString

        Creates a button that, when pressed, causes the commandString argument
        to be delivered to a command executor.

/*-H-*/
Panel Definition

  Syntax:

    panelDefn ::= 'Panel' nameString [title] [help] '{' buttonDefn ... '}'

    buttonDefn    ::= label [mnemonic] [accelerator] [help] [access] function [args]

  Description:

    Panels can serve to cluster related sets of actions and/or status
    information.  An icon bar can be instantiated easily as a panel.

    Each panel is composed of rows of items.

    The first row is the title of the panel. If the title option is not present,
    the value of nameString is substituted as the title.  The title row is
    omitted if the title is "" (i.e., explicitly provided as ... -title "" ...).

  Allowed Functions:

    'f.dialog' dialogNameString args

        See "Menu Functions" above.

    'f.label'

        Creates a label within a panel.  Often used as a blank placeholder when
        trying to create a grid-like appearance in a panel.  For instance, if
        there are 5 buttons in all rows of a panel except the last which
        contains 3, say, then fill out the last row with 2 'f.label' areas that
        contain null labels.

    'f.specialPanel' panelName

	Calls the wellknown routine that the calling application is supposed to
	provide. With this option, it is the caller application that effective-
	ly creates the panel. See tif for an example. The wellknown routine
	is called "makeSubPanel".

    'f.specialOption' optionName

	Calls the wellknown routine that the calling application is supposed to
	provide. The entries and their functions for the option menus declared
	this way, are given by the calling application. UIC creates the option
	menus given these information. See tif for an example. The wellknown
	routine is be called "makeOptionEntries".

    'f.nop'

        Creates a button that, when pressed, does nothing.

    'f.panel' panelNameString args

        See "Menu Functions" above.

/*-p-*/
    'f.row' ['-separator' | '""'] ['-sizeAdjustible' | '-sizeEqual' | '-sizeVariable']

        Causes any buttons still to be defined in a panel to be displayed in
        another row.  A separator between rows is drawn if the first argument is
        '-separator'.

        If 'f.row' has a non-null label (see 'fieldDefn' definition in syntax),
        a label widget is created which spans the width of the panel and acts as
        a title for subsequent rows.  No label widget is created if the label is
        "".

        The second argument depicts how the elements in the new row will be
        drawn: (default '-sizeAdjustible')

            -sizeAdjustible     If there are 'n' elements in the row, each
                                element takes up '1/nth' of the row. The elements
                                in the row rescale when the panel is resized.
                                (See 'f.status' for an exception to this rule.)

            -sizeEqual          Each element is as large as the largest element.
                                The elements in the row do not rescale when
                                the panel is resized.

            -sizeVariable       Each element is sized independent of any other.
                                The elements in the row do not rescale when
                                the panel is resized.  This scheme seems most
                                appropriate for a row of bitmap icons.

        BUG: Currently, these arguments are order-dependent.  If you need to enter
             one of the '-size' parameters, the first argument must be present.
             (This is why the null string '""' is stated in the syntax.)

        BUG: Any invalid '-size' value implies "-sizeVariable".  No warning
             message is generated.

    'f.status'

        Creates a labeled text area (called a "status area") normally used to
        display some status information.  The width of the text area is made to
        be twice the width of the label in order to maintain some control over
        the grid-like appearance of a panel.  So, when adjusting the size (due
        to the use of the '-sizeAdjustible' argument to 'f.row'), an 'f.status'
        element counts as 3 elements: 1 for the label and 2 for the text field.
        This implies that 3 buttons take up the same space as 1 status area.

    'f.syntax' commandString

        See "Menu Functions" above.

/*-H-*/
Dialog Definition

  Syntax:

    dialogDefn ::= 'Dialog' nameString [title] [help] '{' fieldDefn  ... '}'

    fieldDefn  ::= label [format] [help] function [args]

  Description:

    Dialogs are forms to be filled in.  Each of the fields of a dialog
    must be entered correctly before pressing the OK button.

    The format option of each field is actually a C-style printf format string.
    When the OK button is pressed, the value of each field is sprintf-ed into a
    buffer using this format and then all these buffers are concatenated into a
    single piece of syntax that is delivered to the command callback.

  Allowed Functions:

    'f.directory' defaultNameString pathnameString

        Creates a labeled text field into which the user is expected to enter
        the name of an entry in the directory denoted by pathnameString.  The
        initial value is denoted by defaultNameString.  Pressing the label
        button causes a selection box to be displayed to aid in entering a value
        into this field.

    'f.integer' minString maxString defaultValueString

        Creates a labeled text field into which the user is expected to enter
        an integer value within the interval [minString..maxString].  The
        initial value is denoted by defaultValue.

    'f.label' defaultLabelString

        Creates a labeled label containing the value denoted by
        defaultLabelString.  The user cannot change this value.  Normal
        parameterization can affect this default label.

    'f.option' optionsNameString

        Creates a labeled option button.  The valid options for this button are
        defined by the Option definition denoted by optionsNameString.

    'f.pathname' defaultNameString pathnameString

        Creates a labeled text field into which the user is expected to enter a
        pathname.  The initial value is denoted by defaultNameString.  Pressing
        the label button causes a file selection box to be displayed to aid in
        entering a value into this field.

    'f.real' minString maxString defaultValueString

        Creates a labeled text field into which the user is expected to enter an
        real value within the interval [minString..maxString].  The initial
        value is denoted by defaultValueString.

    'f.selection' optionsNameString

        Creates a labeled text field into which the user is expected to enter an
        option as defined by the Option definition denoted by optionsNameString.
        The initial value is the first option in the definition.  Pressing the
        label button causes a selection box to be displayed to aid in entering a
        value into this field.

    'f.string' defaultValueString

        Creates a labeled text field into which the user is expected to enter a
        simple string.  The initial value is denoted by defaultValueString.

/*-H-*/
Option Menu Definition

  Syntax:

    optionsDefn ::= 'Options' nameString [title] [help] '{' optionDefn ... '}'

    optionDefn  ::= label ['-result' resultString] [help]

  Description:

    Creates an option menu for use within a dialog.  The individual buttons
    within the option menu are displayed using the given labels.  The value
    formated into the dialog syntax is taken from the resultString associated
    with the current menu option.

  Allowed Functions:

    None.  The individual entries of the option menu do not support actions to
    be executed as with other menus.  Rather, they define the individual values
    possible for a given field.


/*-H-*/
BUGS
    See INTERFACE FUNCTIONS:Panel Functions:'f.row' for a discussion
        of the order-dependency of arguments.

    See INTERFACE FUNCTIONS:Panel Functions:'f.row' for a discussion
        of the '-sizeVariable' argument.

    INTERFACE::register_menu seems never to have been implemented.  It should
        be implemented similar to register_dialog and register_panel if and
        when it is ever required.

    The args member is arbitrarily dimensioned at 10.  Stupid!  Should probably
        be in a linked list anyway so we save storage when they are not used.

KEYWORDS
    INTERFACE   -   interface menu dialog panel menubar user-configurable

/*-I-*/
REVISION HISTORY
    97-05-08   jtao     SPR 09995 - Added nwhiz to support for spin whizzer visibility.
    96-11-06   shm      Added option_groups member plus postNullPanel(),
	                createpanelOptionMenu(),and setOptionHistory() methods.
    20-Sep-95  dano     Added the initial status box support.
    13-Jan-94  shm      Changed MenuHandlerProc type from VOID to INT, to keep
                        compiler quite.
    07-Dec-94  alb      added prototype of is_panel
    18-Nov-94  shm      added instances of ErrorManager, ErrorWidgetOuput, errorOutputList and
                        ErrorFileOuput classes and method error_print() to print errors using ErrorManage
                        class and its supporting classes.
    08-Oct-94  alb      add optional error_func parameter to constructor and
                        error_function member, also client_arg and client_argument
    06-Oct-94  alb      install default dynamic popups in constructor
    05-Oct-94  alb      added prototypes for createFileContentsPopup and
                        createDirectoryContentsPopup
    28-Sep-94  alb      added prototype for dynamicPopup
    27-Sep-94  alb      added prototypes for getPopupArgs and getPopupArgCount,
                        added defines for INTERFACE_VARIABLE_STRING and
                        MAX_I_ARGS
    20-Sep-94   alb     added prototype for findConfigFile
    06-July-94  alb     added defines SYNTAX_LEN and MAX_I_ENTRIES to get rid
                        of magic numbers
    23-Jun-94   alb     Changed second argument of processVariableReference
    14-Jun-94   alb     Added support for variables
    06-Jun-94   alb     Added registerPopup
    94-Apr-19   alb     Added button_group support
    94-Apr-07   alski   Added configFileUsed() and associated data member.
    94-Apr-06   alski   Added configFileExists() to class. Modified
                        constructor to accept parameters to help locate the
                        config file automatically.
    94-Mar-14   judd    Added additional documentation.
                        Deleted 'quit' (bogus) and 'restart' (never implemented)
                            member functions.
    94-Jan-21   judd    Access statusAreaList via a pointer allowing us
                           to make StatusArea.hxx local to the interface
                           subsystem instead of global.
    93-Oct-08   judd    Added 'addMenuHandler' functionality.
    93-Oct-05   judd    We now support for f.action:
                           Added postingWidget data member.
                           Added widget parameter to 'post' and
                              'do_default_action'.
    93-Oct-04   judd    Added 'popupMenuParent' to allow popup menus to
                        have a parent that allows proper usage of M3.
    93-Jul-28   judd    Changed type of callback procedure from
                        'CommandProc' to 'XtCallbackProc'.
    91-Oct-18   judd    Took out 'application_context' parameter.  Can
                        get this information from the 'top_level' widget.

                        An INTERFACE object should only be instantiated after
                        instantiating the ERRORS and HELP_WIDGET objects.  Each
                        INTERFACE uses the global 'help_widget' instance
                        defined with the HELP_WIDGET class when displaying
                        help information.  The previous 'help_widget' member
                        of the class INTERFACE has been deleted.

                        The callback 'help_callback' has been renamed to
                        be 'interfaceHelpCB'.

                        Changed typedef-ed 'commandCallbck' to 'CommandProc'.

    91-Oct-06   judd    Added application_context for R4 reasons.
                        Also added support for -help option.
                        Changed the command_executor parameter type
                        from XtCallbackProc to commandCallback.
    91-Aug-02   judd    Added 'do_default' function.
    91-Jul-22   judd    Added 'is_registered' function.
    91-Jul-19   judd    Commented out parameter names that were causing
                        compiler warning messages to be generated.
//  ??-???-??   judd    Created.

#endif /* CLASS_DOC */

/*-p-*/
#ifndef INTERFACE_HXX
#define INTERFACE_HXX

#include <Xm/Xm.h>
#include <sys/param.h>

#include <stdarg.h>

#include "include/token_file.hxx"
#include "include/button_group.hxx"
#include "include/config_variable.hxx"
#include "include/str_expand.hxx"
#include "include/errmgr.hxx"
#include "include/errwout.hxx"
#include "include/errfout.hxx"
#include "include/whizzer.hxx"

#define SYNTAX_LEN 1056
#define MAX_I_ENTRIES 1056
#define MAX_I_ARGS  10
#define INTERFACE_VARIABLE_STRING "#"

// definitions for dynamic popups
// indices in argument arrays
#define DN_FD_NAME 0   // name of popup (fileList, directoryList style)
#define DN_FD_KEY  1   // key argument - file or directory name
#define DN_FD_DEF  2   // default argument

class StatusArea_LL;

extern XtCallbackProc interfaceHelpCB;

class GROUP_DEFN;
class PANEL_AREA;
class LINKED_LIST;
class Popup;

/*
 *  NOTE:
 *  Type INT keeps the compiler quite. It should return type VOID.
 */
 typedef INT (*MenuHandlerProc) (Widget, XtPointer, String *, String *, Cardinal *);

 typedef INT (*MenuHandlerProc) (Widget, XtPointer, String *, String *, Cardinal *);


/*-I-*/
class INTERFACE {
public:

     INTERFACE (const char* file_name, const char* menubar_name,
                            Widget top_level, Widget menubar, Widget panel,
                            XtCallbackProc command_executor,
			    const char *env_var = NULL, char *cmd_line = NULL,
                            XtPointer err_func = NULL, BOOL nwhiz = True);
     ~INTERFACE () {};

    const TEXT * configFileUsed (VOID);

    VOID post (const char* name, TEXT* args[],
	       COUNT arg_count, Widget w,
	       XEvent * event);


    VOID         execute_syntax (TEXT* command, Widget, XtPointer = NULL);

    VOID         register_menu     (TEXT* /*name*/, Widget /*menu*/) {};
    VOID         register_popup    (const char *name, Popup *popup);
    VOID         sendSyntax        (const char *name, TEXT *choice);

    BOOL         is_registered     (const char *name);

    VOID         setStatusArea     (const char* name, const char* value, const char* color = NULL);
    Widget       statusAreaWidget  (const char* name);


    GROUP_DEFN * find (const char *name);

    ButtonGroup  *addButtonToGroup (const char *name, Widget button,
                                    BG_STATE initial_state = BG_ON);

    Boolean      getSensitivity (const char *name);
    VOID         setSensitivity (const char *name, BG_STATE state);
    VOID         setSensitivity (const char *name, Boolean  state);
    void         manageButtonGroup(const char * group_name);
    void         unmanageButtonGroup(const char * group_name);


    ConfigVariable *installVariable (TEXT *name, BOOL *found,
				     TEXT *vvalue = NULL);
    VOID         processVariableReference (TEXT *syntax,
                                           TEXT *output,
                                           const char *delims,
                                           VariableLookupFunction lookup,
                                           XtPointer client_data);
    TEXT         **getPopupArgs (const char *popup_name);
    INT           getPopupArgCount (TEXT **dynamic_args);
    TEXT          *filename;

    Boolean  ignore_ifdef;

    Widget createPanelOptionMenu(Widget parent, TEXT* label, TEXT* arg/*, BOOL noLabel*/);
    Widget getOptionId(const char* option_name);
    Boolean updateOptionFunction(char *name, Widget button, TEXT* val, TEXT* whole_function);

    VOID setOptionHistory(const char * name, const char* value);

    VOID   createFileContentsPopup (const char *name = "fileList",
                                    const char *title = "",
                                    XtPointer error_funct = NULL,
                                    Boolean delete_selection = False);

    VOID   createDirectoryContentsPopup (const char *name = "directoryList",
                                    const char *title = "",
                                    XtPointer error_funct = NULL,
                                    Boolean delete_selection = False);



    VOID            error_print(WORD err_type, const char *format, ...);

    TOKEN_FILE * configuration_file; //should be private???

//readable:
    TEXT *        args[10];

//private:

    StatusArea_LL * statusAreaList;

    XtCallbackProc  executor;
    Widget          top_level;
    Widget          popupMenuParent;
    Widget          menubar;  // presently needs to be seen by MENUBAR_DEFN;
    Widget          panel_widget;
    Widget          postingWidget;

    Widget          wPacify; // label widget for status box
    Widget          tshell;  // top-level shell for the initial status box
    Whizzer*        pacify_whizzer;
    BOOL            nwhiz;  //post whizzer or not

    XtPointer       error_function;
    XtPointer       client_argument;

    PANEL_AREA *    panel_area; // needs to be seen by PANEL_DEFN::post

    ErrorManager         *errMgr;
    ErrorWidgetOutput    errWidget;
    ErrorFileOutput      errFile;
    ErrorOutputList      errList;

    VOID            postPacify(TEXT * fname);
    VOID            parse ();
    VOID            parse_include(TEXT * full_include_path);
    VOID            parse_ifdef(TEXT * env_var);
    
    VOID            instantiate ();
    static BOOL    getConfigFile(char* szBuffer, const char* szEnvVar = NULL,
                                  char* szCmdLine = NULL, const char* szLeaf = NULL);
    static TEXT    *interfaceGetEnv(TEXT *string, TEXT, XtPointer data);

    VOID            spinPacify(VOID);
    VOID            killPacify(VOID);
    VOID            reversePacify(VOID);

    LINKED_LIST *   groups;
    LINKED_LIST *   option_groups;

    XtAppContext    applicationContext;

    TEXT            szConfigFileUsed [MAXPATHLEN];

    ButtonGroupTable  button_groups;
    ConfigVariableTable variables;


    // specialty functions
    const char  *_specialGroupName; // not owned by the library, so don't destroy it here
    const char  **_specialCriteria; // not owned by the library, so don't destroy it here
    INT         numCriteria;

    VOID checkButton(Widget btn, void*buttonPtr); // check if the application special cases this button
    const char* getSpecialGroup(){return _specialGroupName;}
    VOID setSpecialCriteria(const char* groupName, const char** criteria, int num) 
                {_specialGroupName = groupName;_specialCriteria = criteria; numCriteria = num;}
    BOOL buttonIsSpecial(const char * str);
};

extern "C" BOOL findConfigFile (char* , const char* , char* , const char* );

#endif /* INTERFACE_HXX */
