//
//    special_panel.hxx
//
//    This class creates a special type of subpanel object for multipanel
//    objects. The subpanel will actually be created by the caller tool.
//

// 
// Revision History:
// 
// 96-11-06   shm     Created
//

#include "group_defn.hxx"
#include "include/debug.hxx"


#ifndef SPECIAL_PANEL_HXX
#define SPECIAL_PANEL_HXX


class SPECIAL_PANEL : public GROUP_DEFN
{
  public:
       SPECIAL_PANEL(INTERFACE *parent_interface);
        ~SPECIAL_PANEL() {};

    VOID   setMultiPanelParent(Widget multiParent);
    VOID   instantiate();
    const char *class_name() { return "SPECIAL_PANEL"; };
    VOID   parse();
    VOID   post(TEXT * args[], COUNT arg_count, Widget w, XtPointer);

  private:
    Widget   panelParent;
};


#endif  // SPECIAL_PANEL_HXX 
