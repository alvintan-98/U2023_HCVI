#include <wx/wxprec.h>

#ifndef WX_PRECOMP
	#include <wx/wx.h>
#endif

#include <wx/statline.h>
#include <exception>

#include "CSCOICAboutDialog.h"
#include "CSCOICTesterObjects.h"

wxPoint  AboutDialog::ms_WndPosition = wxDefaultPosition;
wxSize   AboutDialog::ms_WndSize(500, 140);

IMPLEMENT_CLASS(AboutDialog, wxDialog)
BEGIN_EVENT_TABLE(AboutDialog, wxDialog)
	EVT_CLOSE(AboutDialog::OnClose)
	EVT_BUTTON(wxID_CANCEL, AboutDialog::OnBtnDismiss)
END_EVENT_TABLE()

void AboutDialog::AddNewMember(std::string const& text)
{
    wxBoxSizer* displayBox = new wxBoxSizer(wxHORIZONTAL);
    wxStaticText* pTxtStatic = new wxStaticText(parent, 0, text.c_str(), wxDefaultPosition, wxSize(450, -1), wxALIGN_CENTER);
    displayBox->Add(pTxtStatic, 0, +wxALIGN_LEFT|wxALL, 5);

    mainBox->Add(displayBox, 0, wxEXPAND, 5);
}


AboutDialog::AboutDialog(wxWindow* pParent)
   : wxDialog(pParent, 0, "About",
			  AboutDialog::ms_WndPosition, AboutDialog::ms_WndSize,
			  +wxDEFAULT_DIALOG_STYLE | wxDEFAULT_FRAME_STYLE)
    , parent(this)
    , mainBox(nullptr)
{
    mainBox = new wxBoxSizer(wxVERTICAL);

    TestheadConnection* testHead = TesterObjects::getTestheadConnection();
    if (testHead != nullptr)
    {
        const std::string testerLabel = std::string("Tester Name: ") + testHead->getName();
        AddNewMember(testerLabel);
        const std::string testerRevision = std::string("Tester Software Revision: ") + testHead->getTesterRevision(1);
        AddNewMember(testerRevision);
        const std::string buildNumber = std::string("Build Number: ") + testHead->getTesterBuildNumber();
        AddNewMember(buildNumber);
    }
    else
    {
        wxBoxSizer* displayBox = new wxBoxSizer(wxHORIZONTAL);
        wxStaticText* pTxtStatic = new wxStaticText(parent, 0, "Tester not connected.", wxDefaultPosition, wxSize(300, -1), wxALIGN_CENTER);
        displayBox->Add(pTxtStatic, 0, +wxALIGN_CENTER|wxALL, 5);

        mainBox->Add(displayBox, 0, wxEXPAND, 5);
    }

    wxStaticLine* line = new wxStaticLine(parent, -1, wxDefaultPosition, wxSize(480, -1), wxLI_HORIZONTAL);
    mainBox->Add(line, 0, +wxEXPAND|wxALL, 5);

    // Create buttons bar
    wxBoxSizer* pszrButtons = new wxBoxSizer(wxHORIZONTAL);

    wxButton* btn = new wxButton(parent, wxID_CANCEL, "Close", wxDefaultPosition, wxDefaultSize, 0);
    pszrButtons->Add(btn, 0, +wxALIGN_CENTER|wxALL, 5);

    mainBox->Add(pszrButtons, 0, +wxALIGN_CENTER|wxALL, 5);

    // Adjust sizes
    parent->SetAutoLayout(TRUE);
    parent->SetSizer(mainBox);
    mainBox->SetSizeHints(parent);

    parent->SetSize(ms_WndSize);
}

void AboutDialog::OnClose(wxCloseEvent& event)
{
    EndModal(wxID_CANCEL);
}


void AboutDialog::OnBtnDismiss(wxCommandEvent& event)
{
	EndModal(wxID_CANCEL);
}