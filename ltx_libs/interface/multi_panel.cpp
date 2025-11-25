//
// multi_panel.cxx
//
// This creates a paned window to contain the regular panels 
// defined in the .uic file. Because it does not create a button 
// (unlike other derived classes from GROUP_DEFN) for each panel
// entry in its list, it creates instances of "PANEL_ENTRY". 
//

//  Revision History:
// 
//  96-11-06	shm	Created
//

#include "multi_panel.hxx"
#include "panel_area.hxx"
#include "include/debug.hxx"
#include "panel_entry.hxx"

#include <Xm/PanedW.h>



//The constructor
MULTI_PANEL::MULTI_PANEL (INTERFACE *parent_interface) :
               GROUP_DEFN (parent_interface)
    {
    this->parent_interface = parent_interface;
    this->parse();
    }


//-h-  ENTRY * MULTI_PANEL::build_entry (TEXT * token)
//
//     Creates a PANEL_ENTRY instance for each subpanel.
//     Called by:   GROUP_DEFN::parse()
//
ENTRY * MULTI_PANEL::build_entry (TEXT * token)
{
    TRACE trace = "ENTRY * MULTI_PANEL::build_entry (TEXT * token)";
    //create a entry object for each panel defined 
    return new PANEL_ENTRY (this, token);
}


//-h-  VOID MULTI_PANEL::post (TEXT * /*args*/[], COUNT /*arg_count*/, Widget /* w */, XtPointer)
//
//  
VOID MULTI_PANEL::post (TEXT * /*args*/[], COUNT /*arg_count*/, Widget /* w */, XtPointer)
{
    TRACE trace = "MULTI_PANEL::post (TEXT * args[], COUNT arg_count, XEvent * /*event*/)";

    if (ltx_debug ("panel")) this->print ("Posting MULTI_PANEL:\n");

    this->parent_interface->panel_area->post (panelsParent);
}



/*-h- VOID MULTI_PANEL::instantiate()
 */
VOID MULTI_PANEL::instantiate()
{
    TRACE trace = "MULTI_PANEL::instantiate (INTERFACE * parent_interface):(parent_interface)";

    Widget parent = this->parent_interface->panel_area->wid ();

    //create the paned window that contains all the panels
    panelsParent = XmCreatePanedWindow (parent, const_cast<char *>("panelsParent"), NULL, 0);

    XtVaSetValues(panelsParent,
                  XmNsashHeight, 1,
                  XmNsashWidth, 1,
                  XmNseparatorOn, False,
                  XmNspacing, 1,
	          XmNleftAttachment,    XmATTACH_FORM,
	          XmNrightAttachment,   XmATTACH_FORM,
                  NULL);

    FOR_EACH (PANEL_ENTRY *, panel_entry, entries) 
          //give the pane window that should be the parent of the all panels 
          panel_entry->findPanelEntry(panelsParent);    
    END_FOR_EACH 
    
    
}


