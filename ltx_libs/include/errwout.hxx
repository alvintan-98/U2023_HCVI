#ifndef _ERRWOUT_HXX_
#define _ERRWOUT_HXX_

#include <stdio.h>
#include <stdlib.h>
#include <Xm/Xm.h>

#include "include/errout.hxx"


/*----------------------------------------------------------------------------
 *
 * NAME
 *    ErrorWidgetOutput (errout.hxx)
 *
 * BASE CLASSES
 *    ErrorOutput
 *
 * DESCRIPTION
 *        The ErrorWidgetOutput is an object that will output error messages to a
 *    widget. The widget can be one of the following: label, label gadget, text,
 *    text field, or a shell. The member function take the appropriate action
 *    based on the widget type. The widget can be changed dynamically through the
 *    setWidget member function.
 *
 * REVISION HISTORY
 *    97-06-26    sgorin  SPR 10598: Changed buttonCallback() to
 *                          button_callback() and changed its declaration from
 *                          STATIC_MEMBER to friend, so that it compiles without
 *                          warnings on Apollo and avoids name conflicts.
 *    03-21-94    alski    Made the destructor virtual.
 *    07-12-93    alski    Big Bang!
 *
 */

// Declaration for friend (needed for GCC 4.x)
void button_callback (Widget w, XtPointer cd, 
                            XmAnyCallbackStruct *cbs);

class ErrorWidgetOutput : public ErrorOutput
{
public:
    
    // Class Functions
    ErrorWidgetOutput (Widget wMyWidget);
        /* Creates the object with the specified widget to be used for the
        output destination. */
    ErrorWidgetOutput (VOID);
        /* Creates the object with no widget specified. It can be specified by
        use of the setWidget member function. You should be sure that the widget
        is set before using the member functions to issue errors. If the widget
        is NULL, then stderr is used to output the message. */
    virtual ~ErrorWidgetOutput ();
        /* Destroys the object. */
    
    // Function to Change the Target Widget
    VOID setWidget (Widget wMyWidget) {w = wMyWidget;};
        /* Sets the widget to be used for outputing the messages. */
    
    // Virtual Output Functions
    VOID issueError(const char *szAppName, WORD wErrorType, TEXT *szMsg) const;
        /* Display the error message in the specified widget. A shell widget
        will result in the display of a popup box. The other widget types will
        simply display the message in whatever form is appropriate. For example,
        the text widget append the text to the bottom and scrolls to it. If
        a shell is the widget, the dialog box is truly application modal. */
    const char *questionError(const char *szAppName, WORD wErrorType, const char *szMsg,
                         const char *szOption1, const char *szOption2, const char *szOption3,
                         const char *szDefaultOption) const;
        /* Displays a popup question box with the specified message and options.
        The dialog is modal and is managed within the class. It will return one
        of the specified options by pointer. */

    static void setLastManagedPopup (Widget last) { lastManagedPopup = last; }

private:
    // The Widget
    Widget w;

    // The last managed popup (used primarily by the UIC code)
    static Widget lastManagedPopup;

    // The Callback to Handle Question Dialogs
    friend void button_callback (Widget w, XtPointer cd, 
                                       XmAnyCallbackStruct *cbs);
};
/*
 * CALLBACKS
 *        None
 *
 * ACTIONS
 *        None
 *
 * EXAMPLES
 *        main ()
 *            {
 *                Widget                wTopLevel;
 *                ErrorWidgetOutput    *out;
 *                ErrorManager        *errMgr;
 *                
 *                wTopLevel = XtAppInitialize (...);
 *                out = new ErrorWidgetOutput (wTopLevel);
 *                errMgr = new ErrorManager ("MyApp", &out);
 *                errMgr.issue (ERR_WARN, "The sky is falling!\n");
 *            }
 *
 * SEE ALSO
 *        ErrorManager (errmgr.hxx)
 *        
 *    End of Class ErrorWidgetOutput
 *
 *----------------------------------------------------------------------------
 */

#endif // _ERRWOUT_HXX_
