#ifndef INCLUDED_RIGHTPANEL
#define INCLUDED_RIGHTPANEL

#include "Panel.h"

class CSCBringupFrame;
class CSCChanSelCombo;
class CSCTreeCtrl;
class wxNotebook;
class wxListCtrl;

#define ID_NOTEBOOK 10000
#define ID_COMBO_CHANNELSELECTOR 10001
#define ID_TREECTRL_REG 10002
#define ID_LISTCTRL 10003

class CSCRightPanel:public CSCPanel
{
  public:
    enum TreeType
    {
      Dpin
    };
  
    CSCRightPanel(CSCBringupFrame * pFrame, TreeType type = CSCRightPanel::Dpin);

    void OnSize(wxSizeEvent & event);

    CSCChanSelCombo *GetChannelSelCombo()
    {
        return m_pCmbChannelSel;
    }
    CSCTreeCtrl *GetTreeCtrl()
    {
        return m_pTreeView;
    }

     CSCRightPanel::TreeType GetTreeType()
     {
      return m_type;
     }

    void SetTree(CSCRightPanel::TreeType type);

  private:
    wxSizer * SetItems(wxWindow * parent, bool call_fit =
                       TRUE, bool set_sizer = TRUE, CSCRightPanel::TreeType type = CSCRightPanel::Dpin);

  private:

    CSCChanSelCombo * m_pCmbChannelSel;
    CSCTreeCtrl *m_pTreeView;

    CSCTreeCtrl *m_pDpinTreeView;

    TreeType m_type;

    DECLARE_EVENT_TABLE()
};

#endif
