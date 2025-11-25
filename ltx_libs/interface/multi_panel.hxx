//
// multi_panel.hxx
//  
// Class that creates a container to include a number of panels. 
// The subpanels may be created differently. For instance, tool created panels
// (indicated by f.specialPanel) or uic created panels (indicated by f.panel).
//

//  Revision History:
// 
//  96-11-06	shm	Created
//

#ifndef MULTI_PANEL_HXX
#define MULTI_PANEL_HXX


#include "group_defn.hxx"


class MULTI_PANEL : public GROUP_DEFN 
{
   public:
         MULTI_PANEL (INTERFACE *parent_interface);
          ~MULTI_PANEL ()  {};
     
     Widget         panelsParent;  //the paned window, which is the 
                                   //parent of all the panels 

     const char *class_name() { return "MULTI_PANEL"; }; 
     VOID   post(TEXT * args[], COUNT arg_count, Widget w, XtPointer);    
     ENTRY  *build_entry(TEXT * token);
     VOID   instantiate ();
};




#endif  // MULTI_PANEL_HXX 

