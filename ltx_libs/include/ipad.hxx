#ifndef _IPAD_HXX_
#define _IPAD_HXX_

#ifdef CLASSDOC

NAME
    InputPadWidgetClass (ipad.hxx)
    
BASE CLASSES
    None
    
SYNOPSIS
    See class definition.
        
DATA TYPES
    InputPad
        
DESCRIPTION
        The input pad widget type provides a simple interface to an input box.
    The input pad consists of a form wrapped around a label and a text field.
        There is complete public access to the widgets created. The parent
    widget must be created prior to constructing an input pad. The label,
    if unspecified during construction, will revert to the LTX logo pixmap.
        The callback supplied will be called whenever the contents of the
    text field are activated unless the bAcceptInput member is False. In the
    case that input is not being accepted, the user will be allowed to edit the
    contents of the text field, but will not be allowed to activate it. Attempts
    to activate will result in a bell.
        There are several rudimentary "action" routines that are available
    publicly. They are also used by internal widget callbacks.

METHODS
    Boolean bAcceptInput
        Enables/disable the input pad activate callback.
    
    InputPad (Widget wParent,
                                    String szNameTemplate,
                                    XtCallbackProc icbt,
                    XtPointer client_data,
                                    String szLabel = NULL)
            Builds the input pad widgets with the specified parent. The names
        are derived as follows from the name template:
            1) <name>Form (XmForm)
            2) <name>Label (XmLabel) & <name>TextField (XmText)
                                                 
            The 'icbt' callback is an owner supplied function that will receive
        strings that are activated in the text field; 'client_data' is passed
        to this callback routine.  If a label is not supplied then the 
        LTX logo pixmap will be created.
                
    ~InputPad ()
            Destroy all of the widgets in the class.
                
    Boolean isWidgetMember (Widget w)
            Returns a boolean indicating whether the specified widget was
        created as part of the class.
    
    Boolean activate (VOID)
            If bAcceptInput is True, then call the input callback with the
        string that is in the text field, and then clear the text field. If
        False, then just ring the bell.
                
    void changePixmap(Pixmap p)
            Replaces the label pixmap with the specified pixmap.
        
    Boolean set (String szInput)
            Replaces the existing text field contents with the specified string.
                
    Boolean clear (VOID)
            Remove all of the contents of the text field.
                
    Boolean insert (String szInput)
            Inserts the specified text into the text field at the text fields
        current insertion point.
        
    VOID remoteCommand (TEXT * command)
        Send 'command' to the activate routine.  This does not
        disturb the actual text in the InputPad.
    
    Widget wForm, wLabel, wTextField
            The widgets created for the class. 

    VOID noclear()
            Instructs ipad not to clear its text field widget.  This lasts for
            one activation only.

    void DisableAgain(void)
            Sets disable_again to True, so that subsequent calls to SaveAgain()
            will not set activate_string.
    
    void EnableAgain(void)
            Sets disable_again to False, so that subsequent calls to SaveAgain()
            will set activate_string.  This is the initial default setting.

    void SaveAgain(char *string)
             Saves a copy of string in activate_string, when disable_again
             is False.

    void InsertAgain(void)
             Sets activate_string into the input pad text field widget.
    
CALLBACKS
    XtCallbackProc icbt - called when the text field is allowed to be 
            activated.
                
ACTIONS
    None
        
EXAMPLES
    main ()
    {
    InputPad    *ipad;
            
    wTopLevel = XtAppInitialize (...);
    wMainWindow = XtCreateManagedWidget ("main", xmMainWindowWidgetClass,
                                         wTopLevel, ...);
    ipad = new InputPad (wMainWindow, "Input", inputCallback,
                                   "Input:");
    XtAppMainLoop (...);
    }
    
    Boolean inputCallback (Widget, String szInput)
    {
        printf ("Input: %s\n", szInput);
        
        return (True);
    }
            
SEE ALSO
    XmText
    XmForm
    XmLabel
    Pixmap
            
KEYWORDS
    InputPad
            
REVISION HISTORY
    99-04-06    jhj     LTXun02613:
                          Added valueChangedCallback() to handle carriage
                          returns being pasted into the text widget (this
                          should cause a command to activate).
                          Corrected any leftover XmTextField function calls to
                          be XmText function calls.
    96-12-18    sgorin  SPR 9602.  Replace XmTextInsertString() with
                        XmTextSetString() in InsertAgain().
    96-10-23    sgorin  Added ipad_hook_proc to InputPad prototype.
                        Replaced tabs with spaces.
    96-07-10    sgorin  Added support for Again key, including public in;line
                        functions EnableAgain(), DisableAgain(), SaveAgain(),
                        and InsertAgain(); and private members activate_string
                        and disable_again. 
                        Moved the following member functions to ipad.cxx to
                        make them inline: set(), clear(), insert(), noclear(),
                        changePixmap(), isWidgetMember(), and remoteCommand().
    13-Sep-95    dano   Added changePixmap() stuff.
    27-Oct-94    alb    Added noclear() and clear_text member
    10-06-93    judd    Stripped *WidgetType suffix.
    09-03-93    judd    Added remoteCommand.
    08-23-93    judd    Changed InputCallbackType to XtCallbackProc.
    06-29-93    Alski   Added the isWidgetMember function.
    06-29-93    Alski   Made the input callback pass back the widget.
        06-23-93    Alski   Big Bang!
                        
#endif // CLASSDOC

#include <stdio.h>
#include <Xm/Xm.h>
#include <Xm/Text.h>
#include <Xm/TextF.h>


class InputPad
{
public:
    
    // Data
    Boolean bAcceptInput;
    
    // Class Functions
    InputPad (Widget wParent,
                          const char* szNameTemplate,
                          XtCallbackProc icbt,
                          XtPointer client_data,
                          String szLabel = NULL,
                          Widget (*hook_proc) (const InputPad *pad,
                                               const char* class_prefix,
                                               Boolean *manage_text) = NULL);
    ~InputPad ();
    
    // Action Members
    Boolean activate (void);

    Boolean set (String szInput)
    {
    XmTextSetString (wTextField, szInput);
    
    return (True);
    }

    Boolean clear (void)
    {
    return (set (const_cast<char *>("")));
    }

    Boolean insert (String szInput)
    {
    XmTextInsert (wTextField, XmTextGetInsertionPosition(wTextField), szInput);
    
    return (True);
    }

    void noclear(void)
    {
    clear_text = False;
    }

    void changePixmap(Pixmap p)
    {
    XtVaSetValues(wLabel,
                  XmNlabelPixmap, p,
                  NULL);
    }
    void EnableAgain(void) {disable_again = False;}
    void DisableAgain(void) {disable_again = True;}
    void SaveAgain(char *string)
    {
        if (!disable_again)
            {
            if (activate_string)
                XtFree(activate_string);
            activate_string = (char *) XtNewString(string);
            }
    }
    void InsertAgain(void)
    {
        XmTextSetString(wTextField, activate_string);
    }

    // The Widgets
    Widget wForm, wLabel, wTextField;
    
    // Widget Check
    Boolean isWidgetMember (Widget w)
    {
    return ((wForm == w) || (wLabel == w) || (wTextField == w));
    }

    void remoteCommand (char * command)
    {
    icb (wTextField, command, clientData); 
    }   
    
private:
    
    // The Owners Callback
    XtCallbackProc    icb;
    XtPointer         clientData; 
    char             *activate_string;
    Boolean           clear_text;
    Boolean           disable_again;

    // The Callbacks for the Widgets
    static void valueChangedCallback (Widget w, XtPointer cd,
                                      XmAnyCallbackStruct *cbs);
    static void activateCallback (Widget w, XtPointer cd,
                                  XmAnyCallbackStruct *cbs);
    static void again(Widget w, XEvent *, String *args, Cardinal *);
};

#endif //_IPAD_HXX_
