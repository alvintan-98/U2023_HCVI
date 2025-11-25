///////////////////////////////////////////////////////////////////////////////////////
//  CSCBottomPanel
//////////////////////////////////////////////////////////////////////////////////////


#include "BottomPanel.h"
#include "OutputText.h"

#include <wx/notebook.h>
#include <wx/textctrl.h>

#define ID_OUTNOTEBOOK 10001
 /* *INDENT-OFF* */ 
BEGIN_EVENT_TABLE(CSCBottomPanel, CSCPanel)
  EVT_SIZE(CSCBottomPanel::OnSize)  
END_EVENT_TABLE()
 /* *INDENT-ON* */
CSCBottomPanel::CSCBottomPanel(CSCBringupFrame * pFrame):CSCPanel(pFrame,
         CSCPanel::
         SIZE_HORIZ)
{
    //SetBackgroundColour(*wxGREEN);

    m_pOutNotebook =
        new wxNotebook(this, ID_OUTNOTEBOOK, wxDefaultPosition, wxDefaultSize,
                       wxNB_BOTTOM);

    m_pOutputText = new CSCOutputText(m_pOutNotebook, -1, _T(""),
                                      wxDefaultPosition, wxDefaultSize,
                                      wxTE_MULTILINE | wxSUNKEN_BORDER |
                                      wxTE_READONLY);

#ifdef __WXMSW__
    m_pOutputText->SetCursor(wxCursor(wxCURSOR_IBEAM)); //works only under windows 
#endif

    m_pOutNotebook->AddPage(m_pOutputText, "Script Output");

#ifdef STATUS_MAILBOX
    m_pStatusTab =
        new wxTextCtrl(m_pOutNotebook, -1, _T(""), wxDefaultPosition,
                       wxDefaultSize,
                       wxTE_MULTILINE | wxSUNKEN_BORDER | wxTE_READONLY |
                       wxTE_RICH);
    m_pOutNotebook->AddPage(m_pStatusTab, "Status Mailbox");
#endif //STATUS_MAILBOX
}


void
CSCBottomPanel::OnSize(wxSizeEvent & event)
{
    int iW, iH;
    wxSize size = event.GetSize();

    iW = size.GetWidth();
    iH = size.GetHeight();

    if (iW == 0 && iH == 0) {
        event.Skip();
        return;
    }
#ifdef BU_WXWIN_2_8
    m_pOutNotebook->SetSize(0, /*4*/CAPT_WIDTH, iW - 3, iH - /*8*/CAPT_WIDTH-4);      //1,2,1
#else
    m_pOutNotebook->SetSize(0, 4, iW - 3, iH - 8);      //1,2,1
#endif                                                                                      
//  wxSize size1 = m_pOutputText->GetSize();
}

int
CSCBottomPanel::SetSelection(int iPage)
{
    return m_pOutNotebook->SetSelection(iPage);
}

int
CSCBottomPanel::GetSelection()
{
    return m_pOutNotebook->GetSelection();
}
