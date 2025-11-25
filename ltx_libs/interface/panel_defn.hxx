//  Revision History:
//
//  96-11-05   shm    Added setMultiPanelParent(), isMultiPanelChild(), and
//                    the new constructor. Also added panelParent and
//                    multiPanelChild members.
//  09-Jun-94  alb    changed 4th argument of post to XtPointer
//  93-Oct-05  judd   Updated for new 'post' prototype.
//  ??-???-??  judd   Created.
//

#ifndef PANEL_DEFN_HXX
#define PANEL_DEFN_HXX

#include "group_defn.hxx"

class PANEL_DEFN : public GROUP_DEFN {
public:

         PANEL_DEFN (INTERFACE * parent_interface);
         PANEL_DEFN (INTERFACE * parent_interface, TEXT * name, Widget panel);
         ~PANEL_DEFN () {};

    const char *class_name() { return "PANEL_DEFN"; };

    void    post (TEXT * args[], COUNT arg_count, Widget w, XtPointer);
    void    instantiate ();
    //void    print ();
    ENTRY * build_entry (TEXT * token);
    VOID    setMultiPanelParent(Widget multiParent);
    BOOL    isMultiPanelChild() {return multiPanelChild;};


private: 
    Widget   panelParent;     //the parent widget for the panel
    BOOL     multiPanelChild; //True if this panel is a part of a multipanel 
    void     size_buttons (Widget buttons[], int button_count);
};

#endif // PANEL_DEFN_HXX 
