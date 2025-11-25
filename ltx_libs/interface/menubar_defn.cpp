/*  Revision History:
 *
 *  10-Aug-94   alb     changed create to create_entry
 *  09-Jun-94   alb     changed fourth param of post to XtPointer
 *      93-Oct-05  judd         Adding support for f.action.
 *	91-Aug-05  judd		Fixed source to prevent new compiler warnings.
 *	??-???-??  judd		Created.
 */

#include <stdio.h>

#include "menubar_defn.hxx"
#include "include/debug.hxx"
#include "button.hxx"
    
/*-h-*/
MENUBAR_DEFN::MENUBAR_DEFN (INTERFACE * parent_interface, Boolean skip_add) : GROUP_DEFN (parent_interface) 
{
    TRACE trace = "MENUBAR_DEFN::MENUBAR_DEFN (INTERFACE * parent_interface) : (parent_interface)";

    this->parse (skip_add);
};

/*-h-*/
void MENUBAR_DEFN::instantiate ()
{
    /*  QUESTION: The 'parent' is somewhat bogus here.  We're retrieving the
        menubar straight out of 'parent_interface->menubar' instead.
        Why do we have this 'parent' parameter at the GROUP_DEFN level?
        Each derived class of GROUP_DEFN has its own particular way of
        finding its 'parent': panels go in the panel_area, the entries in
        a menubar go in the menubar, dialogs go in the main_window.

        ACTION: We used to have the parameter "Widget parent" here.  It
        has been dropped.
     */

    TRACE trace = "MENUBAR_DEFN::instantiate ()";

    if (this->hasHelp ())
	XtAddCallback (parent_interface->menubar, XmNhelpCallback, interfaceHelpCB, (XtPointer)this);

    FOR_EACH (BUTTON *, button, entries)
        Widget btn = button->create_entry (parent_interface->menubar);

        if (!strcmp (button->label, "Help"))
            XtVaSetValues (this->parent_interface->menubar, 
			   XmNmenuHelpWidget, btn,
			   NULL);
    END_FOR_EACH
};

/*-h-*/
ENTRY * MENUBAR_DEFN::build_entry (TEXT * token)
{
    TRACE trace = "ENTRY * MENUBAR_DEFN::build_entry (TEXT * token)";

    return new BUTTON (this, /* this->parent_interface, */ token);
}

/*-h-*/
void MENUBAR_DEFN::post (TEXT * /*args*/[], COUNT /*arg_count*/, Widget, XtPointer)
{
    TRACE trace = "MENUBAR_DEFN::post (TEXT * args[], COUNT arg_count, XEvent * /* event */)";

    printf ("Error: You cannot post a menubar.\n");
}
