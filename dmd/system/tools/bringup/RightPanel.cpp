///////////////////////////////////////////////////////////////////////////////////////
//  CSCRightPanel
//////////////////////////////////////////////////////////////////////////////////////

#include <wx/wxprec.h>
#include <wx/treectrl.h>

#include <wx/listctrl.h>
#include <wx/notebook.h>

#include "RightPanel.h"
#include "TreeCtrl.h"
#include "ChanSelCombo.h"
using namespace std;

/* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCRightPanel, CSCPanel)
  EVT_SIZE(CSCRightPanel::OnSize)  
END_EVENT_TABLE()
 /* *INDENT-ON* */

CSCRightPanel::CSCRightPanel(CSCBringupFrame * pFrame, CSCRightPanel::TreeType type):CSCPanel(pFrame,
         CSCPanel::
         SIZE_VERT)
{
    m_pCmbChannelSel = 0;
    m_pTreeView = 0;
    m_type = type;

    m_pDpinTreeView = 0;

    SetItems(this, 1, 1, type);

#ifdef __WXMSW__
    m_pCmbChannelSel->SetCursor(wxNullCursor);  //wxCURSOR_IBEAM 
    m_pTreeView->SetCursor(*wxSTANDARD_CURSOR);
#endif

    //SetBackgroundColour(*wxBLUE);  
}

void
CSCRightPanel::OnSize(wxSizeEvent & event)
{
    int iW, iH;
    wxSize size = event.GetSize();

//  GetSize(&iW, &iH);
    iW = size.GetWidth();
    iH = size.GetHeight();

    if (iW == 0 && iH == 0) {
        event.Skip();
        return;
    }
    //OnSizeFirstPage(iW-7,iH-20);

    //combo box 
    int iHeightC, iWidth;

    m_pCmbChannelSel->GetSize(&iWidth, &iHeightC);

    m_pCmbChannelSel->SetSize(4, 0, iW - 8, iHeightC);

    //m_pTreeView->SetSize(4, iHeightC, iW - 8, iH - iHeightC - 4); 
#ifdef BU_WXWIN_2_8
    m_pDpinTreeView->SetSize(/*4*/CAPT_WIDTH, iHeightC, iW - /*8*/CAPT_WIDTH - 4, iH - iHeightC - 4);
#else
    m_pDpinTreeView->SetSize(4, iHeightC, iW - 8, iH - iHeightC - 4);
#endif

}

wxSizer *
CSCRightPanel::SetItems(wxWindow * parent, bool call_fit, bool set_sizer, CSCRightPanel::TreeType type)
{
    m_pCmbChannelSel =
        new CSCChanSelCombo(parent, ID_COMBO_CHANNELSELECTOR, wxT(""),
                            wxDefaultPosition, wxSize(100, -1), 0,
                            (wxString *) NULL, wxCB_DROPDOWN);

#if wxUSE_TOOLTIPS
    m_pCmbChannelSel->SetToolTip(_T("Channels"));
#endif // wxUSE_TOOLTIPS

#ifndef BU_WXWIN_2_8

    m_pDpinTreeView =
        new CSCDpinTreeCtrl(parent, ID_TREECTRL_REG, wxDefaultPosition,
                        wxSize(111, 111),
                        wxTR_DEFAULT_STYLE | wxTR_HIDE_ROOT |
                        wxSUNKEN_BORDER);

#else

    long style = wxTR_DEFAULT_STYLE | wxTR_HIDE_ROOT | wxSUNKEN_BORDER;
  
    m_pDpinTreeView =
        new CSCDpinTreeCtrl(parent, ID_TREECTRL_REG, wxDefaultPosition,
                        wxSize(111, 111), style);

    style &= ~wxTR_NO_LINES;
    m_pDpinTreeView->SetWindowStyle(style);

#endif

    SetTree(type);
    return 0;
}

void CSCRightPanel::SetTree(CSCRightPanel::TreeType type)
{  
  switch(type)
  {
  case Dpin:
	((CSCDpinTreeCtrl*)m_pDpinTreeView)->initAddrFromTo();
    m_pTreeView = m_pDpinTreeView;
    m_type = CSCRightPanel::Dpin;
    m_pDpinTreeView->Show();
    break;
  }
  
}
