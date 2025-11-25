//
// special_panel.cxx
//
//

//  Revision History:
// 
//  96-11-06   shm    created
//

#include "special_panel.hxx"


extern  INT makeSubPanel (TEXT *panel_name, Widget parent);


//-h- constructor
SPECIAL_PANEL::SPECIAL_PANEL(INTERFACE *parent_interface):
               GROUP_DEFN (parent_interface)
    {
    TRACE trace = "SPECIAL_PANEL::SPECIAL_PANEL (INTERFACE *parent_interface, TEXT *name) : (parent_interface)";

    parse();
    }


VOID SPECIAL_PANEL::parse()
    {
    TRACE trace = "void SPECIAL_PANEL::parse ()";
    //Note that 'name' is defined in parent class ( GROUP_DEFN)
    this->parent_interface->configuration_file->get_token (name, TRUE);
    }


//
// VOID SPECIAL_PANEL::setMultiPanelParent(Widget multiParent)
//
// This sets the parent widget of the panel to the paned window that
// the MULTI_PANEL class provides.
//
//   Called by:    PANEL_ENTRY::findPanelEntry() 
//
VOID SPECIAL_PANEL::setMultiPanelParent(Widget multiParent)
    { 
    panelParent = multiParent;
    }


//-h- VOID SPECIAL_PANEL::instantiate()
//
//   This calls the extern function that the caller tool must provide.
//   The extern function actually creates the subpanel (or special panel).
//   This is the highlight of this class.
VOID SPECIAL_PANEL::instantiate()
    {
    //Note that 'name' is defined in parent class ( GROUP_DEFN)
    if(!makeSubPanel(name, panelParent))
        printf("The special sub panel '%s' was not created properly", name);
    } 


//-h- VOID SPECIAL_PANEL::post (TEXT * /*args*/[], COUNT /*arg_count*/, Widget, XtPointer)
//
VOID SPECIAL_PANEL::post (TEXT * /*args*/[], COUNT /*arg_count*/, Widget, XtPointer)
    {
    TRACE trace = "VOID SPECIAL_PANEL::post (TEXT * args[], COUNT arg_count, XEvent * event)";

    parent_interface->error_print(ERR_WARNING,"SPECIAL_PANEL::post() shouldn't be called. This is not a stand alone panel.\n");

    }
 
