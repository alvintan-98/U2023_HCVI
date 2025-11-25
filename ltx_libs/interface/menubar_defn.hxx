/*  Revision History:
 *
 *  09-Jun-94   alb     changed 4th arg of post to XtPointer
 *      93-Oct-05  judd         Updated for new 'post' prototype.
 *      ??-???-??  judd         Created.
 */

#ifndef MENUBAR_DEFN_HXX
#define MENUBAR_DEFN_HXX

#include "group_defn.hxx"

class MENUBAR_DEFN : public GROUP_DEFN {
public:

         MENUBAR_DEFN (INTERFACE * parent_interface, Boolean skip_add=0);
         ~MENUBAR_DEFN () {};

    const char *class_name() { return "MENUBAR_DEFN"; };

    void    post (TEXT * args[], COUNT arg_count, Widget w, XtPointer);
    void    instantiate ();
    ENTRY * build_entry (TEXT * token);
};

#endif /* MENUBAR_DEFN_HXX */
