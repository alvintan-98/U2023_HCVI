/*  Revision History:
 *
 *  09-Jun-94   alb     added 4th argument of post to XtPointer
 *      93-Oct-05  judd         Updated for new 'post' prototype.
 *      ??-???-??  judd         Created.
 */

#ifndef OPTIONS_DEFN_HXX
#define OPTIONS_DEFN_HXX

#include "group_defn.hxx"

class OPTIONS_DEFN : public GROUP_DEFN {
public:

         OPTIONS_DEFN (INTERFACE * parent_interface);
         ~OPTIONS_DEFN ();

    const char *class_name() { return "OPTIONS_DEFN"; };

    void    post (TEXT * args[], COUNT arg_count, Widget w, XtPointer); // shouldn't need to exist for Options
    void    instantiate ();
    ENTRY * build_entry (TEXT * token);
};

#endif /* OPTIONS_DEFN_HXX */
