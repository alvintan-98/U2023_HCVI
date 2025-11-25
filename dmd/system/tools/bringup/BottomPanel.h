#ifndef INCLUDED_BOTTOMPANEL
#define INCLUDED_BOTTOMPANEL

#include "Panel.h"

class CSCBringupFrame;
class CSCOutputText;
class wxNotebook;
class wxTextCtrl;

class CSCBottomPanel:public CSCPanel
{
  public:
    CSCBottomPanel(CSCBringupFrame * pFrame);

    void OnSize(wxSizeEvent & event);

    CSCOutputText *GetOutputText()
    {
        return m_pOutputText;
    }

#ifdef STATUS_MAILBOX
    wxTextCtrl *GetStatusTab()
    {
        return m_pStatusTab;
    }
#endif //STATUS_MAILBOX

    int GetSelection();
    int SetSelection(int iPage);

  private:
    wxNotebook * m_pOutNotebook;
    CSCOutputText *m_pOutputText;

#ifdef STATUS_MAILBOX
    wxTextCtrl *m_pStatusTab;
#endif //STATUS_MAILBOX
    DECLARE_EVENT_TABLE()
};

#endif
