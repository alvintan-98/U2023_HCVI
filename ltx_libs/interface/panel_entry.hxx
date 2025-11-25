//
// panel_entry.hxx
//
// Class that provides most functionalities of a BUTTON class without
// creating a push button. This is used for creating subpanels for  
// objects of type MULTI_PANEL.
//

//
// Revision History:
// 
// 96-11-06   shm     Created
//

#ifndef PANEL_ENTRY_HXX
#define PANEL_ENTRY_HXX

#include "entry.hxx"


class PANEL_ENTRY : public ENTRY
{
   public:
         PANEL_ENTRY (GROUP_DEFN *owner_group, TEXT *token);
          ~PANEL_ENTRY ();
     VOID           findPanelEntry(Widget parentWidget);

   private:
     TEXT        *label;       //The label of the panel
     TEXT        *function;    //The function for the panel
     TEXT        *panel_name;  //The panel's name

  
};

#endif // PANEL_ENTRY_HXX     
