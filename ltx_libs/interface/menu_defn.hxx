/*  Revision History:
 *
 *  05-Aug-94   alb     added 2nd parameter to create_menu
 *  09-Jun-94   alb     changed 4th argument of post to XtPointer
 *      93-Oct-05  judd         Updated for new 'post' and 'do_default_action'
 *                              prototypes in order to support f.action.
 *	91-Aug-05  judd		Created 'do_default_action'.
 *	??-???-??  judd		Created.
 */

#ifndef MENU_DEFN_HXX
#define MENU_DEFN_HXX

#include <Xm/Xm.h>

#include "group_defn.hxx"

class MENU_DEFN : public GROUP_DEFN {
public:

         MENU_DEFN (INTERFACE * parent_interface); 
         ~MENU_DEFN () {};

    const char *class_name() { return "MENU_DEFN"; };

    void    post              (TEXT * args[], COUNT arg_count, Widget w, XtPointer);

    void    instantiate ();
    ENTRY * build_entry (TEXT * token);

    Widget  create_menu (Widget parent, TEXT * menu_name, TBOOL is_pulldown, 
                         Boolean panel_menu = False);
private:
    void    create_popup_instance ();
    Widget  popup_instance;  // readable for interface::post_menu
    Widget  default_button;
};

#endif /* MENU_DEFN_HXX */
