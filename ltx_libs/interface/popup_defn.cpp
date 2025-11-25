/*
  *  popup_defn.cxx -- code for popup_defn class and interface class support
 */


/* Revision History 
 *
 *  96-04-02   inna   SPR-8599: fixed compiler's warning message.
 *  02-Mar-95   alb  POPUP_DEFN::post -- check that widget is a pushbutton
 *                   before attempting variable and argument handling
 *  18-Nov-94   shm  Added calls to error_print method of INTERFACE class, which
 *                   uses ErrorManager class to show the errors. Removed fprintf
 *                   calls.
 *  05-Oct-94   alb  added setVariables function
 *  28-Sep-94   alb  initialize button member in constructor and use it in post
 *  27-Sep-94   alb  added call to  buildDynamicArgv to post, added dynamicPopup
 *  06-July-94  alb  use SYNTAX_LEN (interface.hxx) rather than magic number
 *                   for array sizes
 *  16-Jun-94   alb  set variable value in sendSyntax
 *  09-Jun-94   alb  Changed 4th argument of post to XtPointer
 *  06-Jun-94   alb         Created
 *
 */

#include <Xm/PushB.h>
#include "popup_defn.hxx"
#include "include/popup.hxx"
#include "button.hxx"  


/*-h-    POPUP_DEFN (interface, name, popup)
 *      INTERFACE *interface    -- the parent interface
 *      TEXT *name              -- name known to user config
 *      UIPopup *popup          -- tool defined UIPopup object
 */

POPUP_DEFN::POPUP_DEFN (INTERFACE *interface, const char *nm, Popup *pop):
   GROUP_DEFN (interface)
    {
    popup = pop; 
    postingWidget = NULL;
    strcpy (name, nm);
    }  

/*-h-   VOID setVariables (this_field)
 *      FIELD *this_field
 *
 *  Used before posting a dynamic popup appearing as a dialog field
 *  to set variables created by co-components of the dialog because
 *  otherwise the variable which may be passed to the dynamic popup will
 *  not get set until the outer dialog is dismissed.
 */

VOID POPUP_DEFN::setVariables (FIELD *this_field)
    { 
    FOR_EACH (FIELD *, field, this_field->owner_group->entries)
        if (field != this_field)
            field->set_variable();
    END_FOR_EACH
    }

/*-h- VOID post (Widget w)
 *    Widget w   -- the posting menu button
 */

VOID POPUP_DEFN::post (TEXT **, COUNT, Widget w, XtPointer cbs)
    { 
    BUTTON *button; 
                    
    if (leadSyntax)
        {
        XtFree (leadSyntax);
        leadSyntax = NULL; 
        } 
   configVariable = NULL;
   if (XmIsPushButton (w))
        {
        XtVaGetValues (w, XmNuserData, &button, NULL);
        if (button->lead_syntax)  
            {
            leadSyntax = (TEXT *)XtNewString(button->lead_syntax);
            configVariable = button->configVariable;
            } 
        buildDynamicArgv (button->args); 
        }
   getPopup()->activate ((XmPushButtonCallbackStruct *)cbs);
    }


/*-h- VOID register_popup (name, popup)
 *         TEXT *name      -- name of UIPopup known to user config
 *         UIPopup *popup  -- popup being registered 
 *
 *  Registers a Popup object or subclass with user config.
 */

VOID INTERFACE::register_popup(const char *name, Popup *popup)
    {
    if (is_registered (name))
       error_print(ERR_ERROR," popup %s registered more than once\n", name);
    else
        this->groups->append (new POPUP_DEFN (this, name, popup));
    }

 
/*-h-   VOID sendSyntax (name, syntax)
 *      TEXT *name   -- name of UIPopup registered with user config
 *      TEXT *syntax -- string derived from user selection in chooser dialog
 *
 *  Called by Popup subclass notifier to send and execute syntax.
 */

VOID INTERFACE::sendSyntax(const char *name, TEXT *syntax)
    {
    TEXT buffer[SYNTAX_LEN]; 
    POPUP_DEFN *popup_defn;
    GROUP_DEFN *defn = find (name);
    if (defn && strcmp (defn->class_name(), "POPUP_DEFN") == 0)
        {
        if (defn->leadSyntax)
            sprintf (buffer, defn->leadSyntax, syntax);
        else
            strcpy (buffer, syntax);
        // note: INTERFACE::execute_syntax called with NULL Widget argument 
        // the syntax procedure that is called cannot use the Widget argument
        if (defn->configVariable)
            defn->configVariable->value (syntax);
        execute_syntax (buffer, NULL); 
        popup_defn = (POPUP_DEFN *) defn;
        popup_defn->getPopup()->cleanup(syntax);
        }
    }

        
