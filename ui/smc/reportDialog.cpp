#include "wx/wxprec.h"

#ifndef WX_PRECOMP
    #include "wx/wx.h"
#endif

#include <wx/filefn.h>
#include "reportDialog.h"

//////////////////////////////////////////////////////////////////////////////
//  wxReportDialog

enum teRdMenuIDs
{
    rdMNU_POST_INIT,
    rdMNU_LAST
};

enum teRdGuiIDs
{
    ID_TEXT = wxID_HIGHEST + 1000,
    ID_BTN_SAVE,
//    ID_CBOX_CUSTOM_CB,
    ID_LAST
};

const int RD_LAST_GUI_ID = ID_LAST;

wxString wxReportDialog::ms_strPathToSave;
//wxString wxReportDialog::ms_strFileToSave;

wxSize  wxReportDialog::ms_dlgSize(600, 300);

IMPLEMENT_CLASS(wxReportDialog, wxDialog)
BEGIN_EVENT_TABLE(wxReportDialog, wxDialog)
    EVT_INIT_DIALOG(wxReportDialog::OnInitDialog)
    EVT_MENU(rdMNU_POST_INIT, wxReportDialog::OnInitialize)
    EVT_CLOSE(wxReportDialog::OnClose)
    EVT_BUTTON(wxID_OK, wxReportDialog::OnBtnOK)
    EVT_BUTTON(ID_BTN_SAVE, wxReportDialog::OnBtnSaveToFile)
END_EVENT_TABLE()


wxReportDialog::wxReportDialog(const wxString& strTitle, wxWindow* pParent, wxWindowID id, 
                               const wxPoint& pos, const wxSize& size)
// bool bOfferToSave, const wxString& strCustomCheckBox) 
    : wxDialog(pParent, id, strTitle, pos, size, wxDEFAULT_DIALOG_STYLE | wxDEFAULT_FRAME_STYLE)
    , m_pTxtCtrl(NULL)
    , m_pBtnSaveToFile(NULL)
//    , m_pChkBoxCustom(NULL)
    , m_sizeTxtCtrl(200, 100)
{
    if(ms_strPathToSave.IsEmpty())
        ms_strPathToSave = ::wxGetCwd();

//    CreateGUI(bOfferToSave, strCustomCheckBox);

//    wxCommandEvent evtInit(wxEVT_COMMAND_MENU_SELECTED, rdMNU_INIT);
//    AddPendingEvent(evtInit);
}


wxReportDialog::~wxReportDialog()
{
}


//void wxReportDialog::CreateGUI(bool  bOfferToSave, const wxString& strCustomCheckBox)
void wxReportDialog::BuildGUI(bool bAddSaveToFileButton)
{
    wxWindow* parent = this;

    wxBoxSizer* szrMain = new wxBoxSizer( wxVERTICAL );

    m_pTxtCtrl = new wxTextCtrl( parent, ID_TEXT, "", wxDefaultPosition, m_sizeTxtCtrl, 
                                wxTE_MULTILINE | wxTE_READONLY | wxVSCROLL | wxTE_DONTWRAP  );

    m_pTxtCtrl->SetBackgroundColour(wxSystemSettings::GetColour(wxSYS_COLOUR_BTNFACE));
    szrMain->Add(m_pTxtCtrl, 1, +wxEXPAND | wxALL, 5);

//    if(!strCustomCheckBox.IsEmpty())
//    {
//        m_pChkBoxCustom = new wxCheckBox(this, ID_CBOX_CUSTOM_CB, strCustomCheckBox);
//        szrMain->Add(m_pChkBoxCustom, 0, wxALIGN_LEFT|wxALL, 5);
//    }
    AddCustomPart(szrMain);

    wxBoxSizer* szrButtons = new wxBoxSizer(wxHORIZONTAL);

//    if(bAddSaveToFileButton)
//    {
//        m_pBtnSaveToFile = new wxButton(this, ID_BTN_SAVE, "Save to file", wxDefaultPosition, wxDefaultSize, 0);
//        szrButtons->Add(m_pBtnSaveToFile, 0, wxALIGN_CENTER|wxALL, 5);
//        m_pBtnSaveToFile->Enable(FALSE);
//    }

//    wxButton* btn = new wxButton(this, wxID_OK, "Close", wxDefaultPosition, wxDefaultSize, 0);
//    szrButtons->Add(btn, 0, wxALIGN_CENTER|wxALL, 5);

    AddButtons(szrButtons, bAddSaveToFileButton);

    szrMain->Add(szrButtons, 0, +wxEXPAND|wxALL, 5);

    parent->SetAutoLayout(true);
    parent->SetSizer(szrMain);

    szrMain->Fit(parent);
    szrMain->SetSizeHints(parent);

    SetSize(wxReportDialog::ms_dlgSize);

    CenterOnParent();
}



void wxReportDialog::AddButtons(wxBoxSizer* pSzrButtons, bool bAddSaveToFileButton)
{
    if(bAddSaveToFileButton)
    {
        m_pBtnSaveToFile = new wxButton(this, ID_BTN_SAVE, "Save to file", wxDefaultPosition, wxDefaultSize, 0);
        pSzrButtons->Add(m_pBtnSaveToFile, 0, +wxEXPAND|wxALL, 5);
        m_pBtnSaveToFile->Enable(FALSE);
    }

    wxButton* btn = new wxButton(this, wxID_OK, "Close", wxDefaultPosition, wxDefaultSize, 0);
    pSzrButtons->Add(btn, 0, +wxEXPAND|wxALL, 5);
}



void wxReportDialog::OnInitDialog(wxInitDialogEvent& event)
{
    wxCommandEvent evtPostInit(wxEVT_COMMAND_MENU_SELECTED, rdMNU_POST_INIT);
    AddPendingEvent(evtPostInit);

    m_pTxtCtrl->Hide();
//    m_pTxtCtrl->ShowPosition(m_pTxtCtrl->XYToPosition(0,0));
}


void wxReportDialog::OnInitialize(wxCommandEvent& event)
{
    m_pTxtCtrl->ShowPosition(m_pTxtCtrl->XYToPosition(0,0));
    m_pTxtCtrl->Show(true);
}


void wxReportDialog::OnClose(wxCloseEvent& event)
{
    EndModal(wxID_CANCEL);
}


void wxReportDialog::OnBtnOK(wxCommandEvent& event)
{
    EndModal(wxID_OK);
}


void wxReportDialog::OnBtnSaveToFile(wxCommandEvent& event)
{
    wxString strFile = ::wxFileSelector("Choose file to save...",
                                        ms_strPathToSave, "", "txt",
                                        wxT("Text files (*.txt)|*.txt|All files (*.*)|*.*"),
                                        wxSAVE | wxOVERWRITE_PROMPT, this);

    if(!strFile.IsEmpty())
    {
        if(!m_pTxtCtrl->SaveFile(strFile))
        {
            strFile = "Error saving " + strFile;
            ::wxMessageBox(strFile, "File Saving Error", wxOK, this);
        }
    }
}


void wxReportDialog::AddText(const wxString& strText, size_t nAddTabs)
{
        wxASSERT(m_pTxtCtrl);

    // TODO: Check for size overflow in the future...
    if(nAddTabs > 0)
    {
        // Shift the text right by nAddTabs tabulations
        wxString str;
        wxString strTabs = "\n";

        while(nAddTabs--)
        {
            strTabs += "\t";
            str += "\t";
        }

        str += strText;
        str.Replace("\n", strTabs.c_str(), TRUE);

        m_pTxtCtrl->AppendText(str);
    }
    else
    {
        m_pTxtCtrl->AppendText(strText);
    }

//    if(m_pTxtCtrl->GetLastPosition() > 0)
    if(m_pBtnSaveToFile   &&   !m_pTxtCtrl->IsEmpty())
        m_pBtnSaveToFile->Enable(true);
}


