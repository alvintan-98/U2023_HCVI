#ifdef CLASSDOC

CLASS Popup

BASE CLASS ListWidgetType

DESCRIPTION
    Defines a popup based on the PageManagerWidgetType which is activated
by clicking on a menu button in a user-config menu.  The popup is declared in
a tool's code and registered with the tool's interface prior to instantiation.
The features of the ListWidgetType parent are used here (see
include/ListWidgetType.hxx) -- the list which appears in a PageManagerWidget
type chooser list is build from the tool's data structures using a'  <= second tick needed for gnu, do not remove
function of type ListBuildFunction defined in ListWidgetType.hxx. A notifier
function of type PageChangedCallback is also passed to the constructor.  This
is called when a selection is made by the user.  The notifier calls 
Popup::sendSyntax to send the selection back to user config.  User config then
executes the syntax and calls Popup::cleanup to do any specific cleanup actions
like removing an item from the chooser list if appropriate.

METHODS
    Popup 
            (  TEXT *name    -- the name of the popup as referenced by
                                an f.popup function in a menu item definition
                                in the user config file
               INTERFACE *interface -- the interface for the tool
               Widget parent        -- parent of chooser dialog, usually
                                       the top level widget for the tool
               TEXT const *dialog_title -- title of chooser dialog window
               PageChangedCallbackType notify  -- notifier
               ListBuildFunction builder       -- chooser builder
               BOOL      isBoxComplete	       --is a complete selection box or
				                 one without text, label, and
				                 apply widgets.
            )
   
   activate: brings up th chooser dialog
   VOID activate (XmAnyCallbackStruct *cbs = NULL)

   sendSyntax:  sends back the selection to user config for execution
   VOID sendSyntax (TEXT *choice)

   cleanup: called by  user config after executing syntax sends back the
            selection that it received
   VOID cleanup (TEXT *choice)

CLASS UIPopup

BASE CLASS  Popup 

CLASS HIERARCHY 

PageManagerType                 -- selection item management
   PageManagerWidgetType        -- Motif SelectionBox dialog
      ListWidgetType            -- ListBuildFunction argument
         Popup                  -- sendSyntax, virtual activate and cleanup
            UIPopup             -- std_popup_notifier, version of activate, cleanup
                                   PopupErrorFunction
            Some other class    -- different notifier, activate, cleanup ?


DESCRIPTION
    This is the class that is defines the standard Popup synchronized
with user config.  It differs from Popup only in using a built in notifier 
function and in offering an error function that is called if the list fails
to be build for some reason.  

    The standard behavior coded into UIPopup is to display the list only if
there is more than one item to display.  If there is only one item in the list,
the item is sent back to user config with no dialog created.  If there are no
items to display, or an error was encountered when trying to build the list,
the PopupErrorFunction is called without sending anything to user config if 
the error function is provided.  There is no PageChangedCallback argument to
the constructor since the standard behavior is encoded in a built-in notifier
function, std_popup_notifier.

    If the f.popup function appears in a menu, the selected item is sent back
to user config which then executes it after substitition into a -format
string.  This happens after double clicking an item in the list, after single
clicking and pressing the APPLY button, and after typing into the Item Selected box
and clicking APPLY.  The list remains on the screen.  The selection is also sent
back to user config after clicking and an item in the list and clicking the OK
button and after typing a selection into the Item Selected box and clicking OK.
In this case the selection dialog is removed from the screen.
    If delete_selection is passed as True to the constructor, the selected item
is removed from the list after the syntax is executed.  The default is False. 

    If the f.popup function appears in a dialog field, a Motif dialog appears
with a label and a text area.  Clicking on the label button brings up the
selection list.  Double clicking on an item puts the choice in the text area
and dismisses the dialog.  The same thing happens after single clicking on an
item and clicking OK or typing the item into the Item Selected box and clicking
OK.  When invoked from a dialog field, there is no APPLY button. However, if
instances of these classes are created given the value of False to isBoxComplete argument, then the resulted selection box will have no text, label or apply
widgets. This option is used in tif to bring up the list of programs in the
queue, when continue button is pushed.

MODIFYING BEHAVIOR
    The standard behavior of UIPopup is coded into the PageChangedCallbackType 
std_popup_notifier, in its version of virtual Popup::activate, in its
version of virtual Popup::cleanup, and in Popup::sendSyntax.  To change the
behavior, define a new subclass of Popup with possibly a different notifier
function, a different version of activate() and a different version of cleanup().
Although Popup::activate is not a pure virtual function, some version of it is
needed or else the popup will never be invoked.  The cleanup() function, however,
can be omitted or can have a null body.  Popup::sendSyntax() cannot be altered
or else the child will not synch properly with user config, but there is no
reason why the child notifier function needs to call sendSyntax.  You may
prefer to execute syntax directly from there.  The parent class of Popup is
ListWidgetType which passes its this pointer as client_data to its parent,
PageManagerWidgetType.  Therefore your notifier is guaranteed to receive a
pointer to your popup object which, after appropriate casting, can be used
among other things to call INTERFACE::execute_syntax directly.  It is also
possible to re-install the APPLY button when invoked from a dialog field.
Your activate function simply calls PageManagerWidgetType::enableApply().
Your class will have access to this member function since PageManagerWidgetType
is its great-great-grandfather class.   The Popup class has members available
to your activate, cleanup, and notifier functions that should provide all the
information you need to synch with user config:  

    - the popup name as known to user config (TEXT *popup_name);
    - the address of the interface object (INTERFACE *interface);
    - whether or not your popup was invoked from a dialog field 
      (Boolean used_in_field);
    - the address of the text widget in the Motif dialog (Widget text_widget)
      if used_in_field is True. 

    One last detail: the UIPopup constructor calls INTERFACE::register_popup().
Your constructor should do the same.

    The coding for UIPopup methods in interface/popup.cxx should be a sufficient
example.


UIPopup 
    UIPopup 
            (  TEXT *name    -- the name of the popup as referenced by
                                an f.popup function in a menu item definition
                                in the user config file
               INTERFACE *interface -- the interface for the tool
               Widget parent        -- parent of chooser dialog, usually
                                       the top level widget for the tool
               TEXT const *dialog_title         -- title of chooser dialog window
               ListBuildFunction builder,       -- chooser builder 
               Boolean delete_selection         -- selection deleted from
                                                   list after executing syntax,
                                                   useful with apply button
               BOOL     isBoxComplete	   --is a complete selection box or
				             one without text, label, and apply
				             widgets.
            )  

EXAMPLE
    This example creates two dynamic popups.  In one, the selected item is
    deleted from the list after causing syntax to execute with the apply
    button of the dialog containing the list.  With the other popup, the
    selection remains in the list.  Other examples are found in interface/
    interfaceTest.cxx.

                          USER CONFIG FILE  

Menu
    {
    Delete  -format "del %s"       f.popup listVars_d
    Print   -format "print_var %s" f.popup listVars  
    Other   f.dialog popupDialog
    } 

Dialog popupDialog
    {
    Display -format "show %s" f.popup listVars
    }

                              PROGRAM 
...
#include <util/ltx_trans_path.h>
#include "include/interface.hxx"
#include "include/ltx_std.hxx"
#include "include/strm.hxx"
#include "include/ltx_std.h"
#include "util/ltx_trans_path.h"
#include "include/sts.hxx"
#include "include/hash.hxx"
#include "include/sts.hxx"
#include "util/ltx_trans_path.h"
#include "include/ltx_std.h"
#include "include/ltx_std.hxx"
#include "include/strm.hxx"
#include "include/ll.hxx"
#include "include/sts.hxx"
#include "include/string.hxx"
#include "include/ll.h"
#include "include/popup.hxx"
... 
// define an error function  (optional, can pass NULL to constructor instead)

static VOID error_function (const char *msg, Popup *)
    {
    fprinf (stderr, "%s\n", msg);
    }

// define a list building function (see include/ListWidgetType.hxx for details)
// assume global list of variables: TEXTP_LIST var_list;

static Boolean  list_build_function (PageManagerWidgetType *pmgr)
    { 
    if (var_list.len() == 0)
        {
        fprintf(stderr, "No variables to display");
        return False;
        }
    
    for (INT i = 0; i < var_list.len(); i++)
        pmgr->addPage (var_list[i]);
    return True;
    }

int main (int argc, char **argv)
    {  
    XtAppContext appcontext;
    Widget top_level = XtVaAppInitialize (&appcontext, ... );
    ...
    
    INTERFACE *interface = new INTERFACE ( ... );

    new UIPopup ("listVars_d", interface, top_level, "Delete Variables Dialog",
                  list_build_function, error_function, True);

    new UIPopup ("listVars", interface, top_level, "Print Variables Dialog",
                 list_build_function, error_function);
   
    interface->instantiate ();
    ...

    XtAppMainLoop (appcontext);
    }

A chooser style dialog comes up when the user clicks the menu button "Delete"
or the menu button "Print" unless there is only one variable in which case
it is returned to the syntax string following "-format" in the uic definitions
above.  The selection from the dialog is returned to the appropriate syntax 
string after the user clicks the OK or APPLY button.  If APPLY and the
listVars_d dialog is up, the selection is removed from the list which stays on
the screen.  If the listVars dialog is up, the selection is not removed.  Both
dialogs can be up at the same time. 

HISTORY
    96-12-16    jtao    Added PopupCallbackType uipopup_notifier and
                        popup_notifier. They are only used in Editor/debugger
                        to print procedures.
    96-11-06    shm     Added isBoxComplete argument to both constructors.
    04-Oct-94   alb     added getPopupInformation, getPopupInfo and POPUP_INFO
    14-Jun-94   alb     Added Popup * parameter to PopupErrorFunction
    08-Jun-94   alb     Added used_in_field and text_widget members, and
                        related inlines/prototypes
    06-Jun-94   alb     Created

#endif // CLASSDOC

#ifndef POPUP_HXX
#define POPUP_HXX

#include "include/interface.hxx"
#include "include/ListWidgetType.hxx"
#include "util/ltx_trans_path.h"

typedef VOID (*PopupErrorFunction)(TEXT *message, Popup *popup);

typedef struct popupinfo {
                          TEXT *fdname;
                          TEXT *default_value;
                          TEXT *pattern;  
                          TEXT **other_args;
                          TEXT *title;
                          INT argcount;
                          INT filter_sense;
                          } POPUP_INFO;

 
   
class Popup: public ListWidgetType
    { 
    protected:

    const char *popup_name; 
    INTERFACE *interface; 
    Boolean used_in_field;
    Widget text_widget; 
    XtPointer dialog_defn; 
    XtPointer owner_field;

    public:

    Popup 
                    (
                    const char *name,
                    INTERFACE *interface,
                    Widget parent,
                    const char *dialog_title,
                    PageChangedCallbackType notify,
                    ListBuildFunction builder,
                    BOOL   isBoxComplete = True
                    );

    ~Popup ();

    virtual VOID activate (XmPushButtonCallbackStruct *) { }
    virtual VOID cleanup (TEXT *) { } 
    VOID sendSyntax (TEXT *choice);
    VOID dismissDialog (); 


    VOID dialogDefn (XtPointer dd) 
        { dialog_defn = dd; }

    XtPointer dialogDefn ()
        { return dialog_defn; }

    Boolean usedInField ()
        { return used_in_field; } 

    VOID usedInField (Boolean uif)
        { used_in_field = uif; }

    VOID setTextWidget (Widget tw)
        { text_widget = tw; }  

    VOID ownerField (XtPointer of)
        { owner_field = of; }

    XtPointer ownerField ()
        { return owner_field; } 


    }; 

typedef Boolean (*PopupCallbackType)(void);

class UIPopup: public Popup
    {
    PopupErrorFunction error_function;
    Boolean dselection;
    TEXT title[MAX_PNAME];
    PopupCallbackType  uipopup_notifier;
    
    public: 

    UIPopup
                    (
                    const char *name,
                    INTERFACE *interface,
                    Widget parent,
                    const char *dialog_title,
                    ListBuildFunction builder,
                    PopupErrorFunction error_funct = NULL,
                    Boolean delete_selection = False,
                    BOOL  isBoxComplete = True,
		    PopupCallbackType popup_notifier = NULL
                    );

    ~UIPopup () { }

    VOID activate (XmPushButtonCallbackStruct *cbs);
    VOID cleanup (TEXT *choice); 
    VOID getPopupInformation (POPUP_INFO *popup_info);
    
    };

extern VOID getPopupInfo (PageManagerWidgetType *pmgr, POPUP_INFO *pinfo); 
extern VOID freePopupInfo (POPUP_INFO *pinfo);

#endif // POPUP_HXX

    
              
