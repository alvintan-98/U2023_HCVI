//
// panel_entry.cxx
//
// This creates a simple entry object. This is needed to take advantage of the 
// all the routines already in place to create subpanels for MULTI_PANEL
// objects without creating a button for the multi panel entries.
//

//  Revision History:
//
//  96-11-06	shm	Created
//

#include "panel_entry.hxx"
#include "include/debug.hxx"


// The constructor
PANEL_ENTRY::PANEL_ENTRY (GROUP_DEFN *owner_group, TEXT * token) : ENTRY (owner_group)
    {
    TRACE trace = "ENTRY::ENTRY (GROUP_DEFN *owner_group, TEXT *inital_token)";

    // Each entry for panels in the MultiPanel definition consists of 
    // the following three parts: label, function (f.panel), and a name.   

    label = (TEXT *)XtNewString (token);

    owner_group->parent_interface->configuration_file->get_token (token, YES);
    function = (TEXT *)XtNewString (token);

    owner_group->parent_interface->configuration_file->get_token (token, YES);
    panel_name = (TEXT *)XtNewString (token);

    }

// The destructor
PANEL_ENTRY::~PANEL_ENTRY ()
    {
    if(label)
        XtFree(label);
    if(function)
        XtFree(function);
    if(panel_name)
        XtFree(panel_name);
    }



//-h- VOID PANEL_ENTRY::findPanelEntry(Widget parentWidget)
//
//    This provides the connection for instantiating the panel entries.
//
//    Called by:    MULTI_PANEL::instantiate()
//
VOID PANEL_ENTRY::findPanelEntry(Widget parentWidget)
    {

    if (!strcmp(this->function, "f.panel") ||
        !strcmp(this->function, "f.specialPanel"))
        {
        GROUP_DEFN *defn = owner_group->parent_interface->find(panel_name);

        if(!defn)     // not found
            printf("ERROR: Panel '%s' is not defined.\n", panel_name);
        else          //not a panel definition
        if(strcmp (defn->class_name(), "PANEL_DEFN") &&
            strcmp (defn->class_name(), "SPECIAL_PANEL")) 
            printf("ERROR: '%s' does not denote a panel.\n", panel_name);
        else
            // Pass the paned window that should serve as the parent of the
            // panels in the MultiPanel
            defn->setMultiPanelParent(parentWidget);
        }
    else
        printf("Only f.panel and f.specialPanel are acceptable functions\n");
    }







