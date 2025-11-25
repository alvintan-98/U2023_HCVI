// popup_defn.hxx  -- definitions for POPUP_DEFN class

/* Revision History
 *
 *  06-Oct-94   alb     added setVariables
 *  28-Sep-94   alb     added postingWidget member and related inlines
 *  09-Jun-94   alb     Changed 4th argument of post to XtPointer
 *  06-Jun-94   alb     Created
 *
 */

#ifndef POPUP_DEFN_HXX
#define POPUP_DEFN_HXX


#include "field.hxx"

class POPUP_DEFN: public GROUP_DEFN
    {  

    Popup *popup;
    Widget postingWidget;

    public: 

    POPUP_DEFN (INTERFACE *parent_interface, const char *name, Popup *popup);
    ~POPUP_DEFN () { }

    const char *class_name() { return "POPUP_DEFN"; }  

    ENTRY *build_entry (TEXT *) { return NULL; }

    void post (TEXT * args[], COUNT arg_count, Widget w, XtPointer); 

    void setVariables (FIELD *field);

    void instantiate () {}

    Popup *getPopup()
        { return popup; }

    Widget getWidget()
        { return postingWidget; }

    VOID setWidget (Widget w)
        { postingWidget = w; }
        

    };

#endif  // POPUP_DEFN_HXX
