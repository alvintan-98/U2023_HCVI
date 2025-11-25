
/*  Revision History:
 *
 *  96-02-09    dano    SPR 8200, 8037 - Added lastManagedPopup so we can
 *                      save the id of the most recently managed popup menu.
 *  95-07-17    shm     added str and related code to prevent memory leak
 *  11-Feb-95   alb     see PURIFY
 *  11-Aug-94   alb     defined m1Activate, called in create_menu, added dismiss
 *                      button to panel menus.
 *  09-Aug-94   alb     create_menu: passed 2nd parameter to create and changed
 *                      name to create_entry
 *  05-Aug-94   alb     added panel_menu parameter to create_menu, augment
 *                      translations if True
 *  25-Jun-94   alb     create_popup_instance: manage the parent push button
 *                      widget if on SUN
 *  22-Jun-94   alb     Fixed bug in post
 *  09-Jun-94   alb     Changed 4th argument of post
 *      93-Oct-05  judd         Adding support for f.action.
 *      93-Oct-04  judd         'create_popup_instance' now uses 'create_menu'.
 *                              If a menu has a non-empty title, it is used as
 *                              the title for popup menus.
 *      93-Oct-04  judd         In 'create_popup_instance', parent the popup
 *                              menu on the owner's interface's popupMenuParent
 *                              widget so that M3 works properly.
 *	91-Oct-06  judd		Updated for X11R4/Motif1.1.
 *	91-Sep-09  judd		When posting a menu via an explicit command rather than
 *				user action, the event may not be filled in.  Don't position
 *				the menu off the event in this case.
 *	91-Aug-05  judd		Added base class name to derived class constructors.
 *				Added 'do_default_action' and support for such in 
 *				'create_menu' and 'create_popup_instance'.
 *	??-???-??  judd		Created.
 */

#include <stdio.h>

#include <Xm/RowColumn.h>
#include <Xm/Label.h>
#include <Xm/Separator.h> 
#include <Xm/PushBP.h>

#include "menu_defn.hxx"
#include "include/debug.hxx"
#include "button.hxx"
#include "include/widget.h"
  
/*-h-   void m1Activate (btn)
 *      Widget btn
 *
 *  Augments button so it responds to m1.  Should only be called on
 *  PushButtons (not CascadeButtons or Separators) in panel menus.
 */

static void m1Activate (Widget btn)
    {
    extern XtTranslations panel_pb_translations; // interface.cxx

    XtAugmentTranslations (btn, panel_pb_translations);
    XtAddCallback (btn, XmNactivateCallback, (XtCallbackProc)dismissMenu, NULL); 
    }


/*-h-*/  
MENU_DEFN::MENU_DEFN (INTERFACE * parent_interface) : GROUP_DEFN (parent_interface) 
{
    TRACE trace = "MENU_DEFN::MENU_DEFN (INTERFACE * parent_interface) : (parent_interface)";

    // PURIFY: umr -- initialize popup_instance member
    this->popup_instance = NULL;
    this->parse ();
};

/*-h-*/
ENTRY * MENU_DEFN::build_entry (TEXT * token)
{
    TRACE trace = "ENTRY * MENU_DEFN::build_entry (TEXT * token)";

    return new BUTTON (this, /* this->parent_interface, */ token);
}

/*-h-*/
Widget MENU_DEFN::create_menu (Widget parent, TEXT * menu_name, TBOOL is_pulldown, 
                               Boolean panel_menu)
{
    TRACE trace = "Widget MENU_DEFN::create_menu (Widget parent, TBOOL is_pulldown /* vs. popup */)";

    char widget_name[] = "menu";
    char *pchar;
    if (strlen(menu_name))
      pchar = menu_name;
    else
      pchar = widget_name;

    DefineArgs (5);
    Widget menu;
    
    if (is_pulldown)
        menu = XmCreatePulldownMenu (parent, pchar, args, n);
    else
        {
        menu = XmCreatePopupMenu    (parent, pchar, args, n);
        if (strcmp (this->title, "") != 0)
            {
            XmString  str = XmStringCreateSimple (this->title);
            XtVaCreateManagedWidget (" title ", xmLabelWidgetClass, menu,
                                     XmNlabelString, str, NULL);
            XmStringFree(str);
//            XtVaCreateManagedWidget (" title ", xmLabelWidgetClass, menu,
//                                     XmNlabelString, XmStringCreateSimple (this->title),
//                                     NULL);
            XtVaCreateManagedWidget (" sep ", xmSeparatorWidgetClass, menu, NULL);
            }
        }


    BOOL first = YES;
    FOR_EACH (BUTTON *, button, entries)
	Widget btn = button->create_entry (menu, panel_menu); 

    // make panel menu buttons work with m1
    if (panel_menu && XmIsPushButton (btn))
        m1Activate (btn);


    parent_interface->checkButton(btn, (void*)button);

	if (first)
	    {
	    this->default_button = btn;
	    first = NO;
	    }
    END_FOR_EACH 
  
    // add cancel button
    if (panel_menu && !is_pulldown)
        { 
        Widget cancel;

        XmString  str;
        
        DefineArgs (10);

        str =  XmStringCreate  (const_cast<char *>("Dismiss Menu"), XmSTRING_DEFAULT_CHARSET);
        SetArg (XmNlabelString, str);
//        SetArg (XmNlabelString, XmStringCreate  ("Dismiss Menu", XmSTRING_DEFAULT_CHARSET)); 
        XtVaCreateManagedWidget (" sep2 ", xmSeparatorWidgetClass, menu, NULL); 
        XtManageChild (cancel = XmCreatePushButton (menu, const_cast<char *>("cancel"), args, n));
        m1Activate (cancel);
        XmStringFree(str);
        }
    
    return menu;
}

/*-h-*/
void MENU_DEFN::create_popup_instance ()
{
    TRACE trace = "void MENU_DEFN::create_popup_instance ()";

    if (ltx_debug ("menu")) this->print ("Instantiating popup MENU_DEFN:\n");

// Voodoo for Bluestone toolkit:  it doesn't work if you do it once
// when the popupMenuParent push button widget is created.  You must have to
// do it after the widgets are realized.  When unmanaged, context sensitive
// menus don't pop up.

    this->popup_instance = 
        this->create_menu (this->parent_interface->popupMenuParent, (char *)"", False);
}; 

/*-h-*/
void MENU_DEFN::instantiate ()
{
    TRACE trace = "MENU_DEFN::instantiate ()";

    ltx_debug ("menu", "Instantiating a MENU_DEFN is a NOP.\n");
    /*  NOTE: This could be used to instantiate the single popup instance
        but shouldn't be used to create the instances that are created
        as a result of instantiating other group_defns.

        NOTE: Is this the routine that does semantic checking?  If so,
        then we may want to instantiate the popup version of the menu_defn
        so that the semantic checking is done at least.
     */
};

/*-h-*/
void MENU_DEFN::post (TEXT * /*args*/[], COUNT /*arg_count*/, Widget, 
                      XtPointer  ev)
{
    TRACE trace = "MENU_DEFN::post (TEXT * args[], COUNT arg_count, XEvent * event)";

  //  XButtonPressedEvent *event = (XButtonPressedEvent *)(ev);
      XButtonEvent *event = (XButtonEvent *)ev;

    if (this->popup_instance == NULL)
        this->create_popup_instance ();
    
    ltx_debug ("post" "Posting widget: %s\n", XtName (this->parent_interface->postingWidget));

    if (event)
	    XmMenuPosition (this->popup_instance, event);
    XtManageChild (this->popup_instance);  

    // Save the id of the popup menu so we can unmanage it before posting
    // modal dialogues.
    ErrorWidgetOutput::setLastManagedPopup (this->popup_instance);
}


