#include "RemoteDebugDialog.h"
#include "IdeFrame.h"
#include "encryption/EncryptionInterface.h"
#include "include/UTLErrorHandlerSA.hxx"

#include <wx/timer.h>

using namespace stgcore;

DECLARE_EVENT_TYPE(TIMER_ID, -1);
DEFINE_EVENT_TYPE(TIMER_ID);


BEGIN_EVENT_TABLE(RemoteDebugDialog, wxDialog)
    EVT_TIMER(TIMER_ID, RemoteDebugDialog::OnTimer)
END_EVENT_TABLE()

RemoteDebugDialog::RemoteDebugDialog(IdeFrame*       parent,
                           wxWindowID      id,
                           const wxString& title,
                           const wxPoint&  pos,
                           const wxSize&   size,
                           signed int      style,
                           const wxString& name)
    : wxDialog(parent, id, title, pos, size, style, name)
    , m_parent(parent), reattemptTimer(this, TIMER_ID)
{ 

    wxBoxSizer* dialogSizer = new wxBoxSizer(wxVERTICAL);
    wxBoxSizer* passSizer = new wxBoxSizer(wxHORIZONTAL);
    wxStaticText* passLabel = new wxStaticText(this, wxID_ANY, wxT("Password"), wxDefaultPosition, wxDefaultSize);
    password = new wxTextCtrl(this, wxID_ANY, wxT(""), wxDefaultPosition, wxDefaultSize, wxTE_PASSWORD|wxTE_PROCESS_ENTER);
    password->SetToolTip("Password for encrypted program");
    passSizer->Add(passLabel, wxSizerFlags().Align(wxALIGN_CENTRE|wxALIGN_RIGHT).Border(wxLEFT, 5));
    passSizer->Add(password, wxSizerFlags(1).Expand().Border(wxLEFT | wxRIGHT, 5));

    dialogSizer->AddSpacer(10);
    dialogSizer->Add(passSizer, wxSizerFlags().Expand().Align(wxALIGN_LEFT).Border(wxLEFT, 5));
    dialogSizer->AddSpacer(10);

    statusText  = new wxStaticText(this, wxID_ANY, wxT(""), wxDefaultPosition, wxDefaultSize);
    defaultStatusTextColor = statusText->GetForegroundColour();
    dialogSizer->Add(statusText, wxSizerFlags().Align(wxALIGN_LEFT).Border(wxLEFT, 12));
    delayText  = new wxStaticText(this, wxID_ANY, wxT(""), wxDefaultPosition, wxDefaultSize);
    delayText->SetForegroundColour(wxColour("RED"));
    dialogSizer->Add(delayText, wxSizerFlags().Align(wxALIGN_LEFT).Border(wxLEFT, 12));
    dialogSizer->AddSpacer(5);

    dialogSizer->AddStretchSpacer();

    closeButton = new wxButton(this, wxID_ANY, wxT("Close"), wxDefaultPosition, wxDefaultSize, 0);
    closeButton->SetToolTip("Close this dialog box");
    enableButton = new wxButton(this, wxID_ANY, wxT("Enable"), wxDefaultPosition, wxDefaultSize, 0);
    enableButton->SetToolTip("Enable remote debug");
    wxBoxSizer* mainButtonSizer = new wxBoxSizer(wxHORIZONTAL);
    mainButtonSizer->Add(closeButton, 0, wxRIGHT, 10);
    mainButtonSizer->Add(enableButton);
    dialogSizer->Add(mainButtonSizer, wxSizerFlags().Align(wxALIGN_BOTTOM | wxALIGN_RIGHT).Border(wxALL, 5));

    password->Connect(password->GetId(), wxEVT_COMMAND_TEXT_ENTER, 
                                           wxCommandEventHandler (RemoteDebugDialog::OnEnable), NULL, this );
    enableButton->Connect( enableButton->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
			 wxCommandEventHandler ( RemoteDebugDialog::OnEnable), NULL, this );
    closeButton->Connect( closeButton->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
			 wxCommandEventHandler ( RemoteDebugDialog::OnClose), NULL, this );
    SetSizer(dialogSizer);
    SetMinSize(wxDefaultSize);

    if (DelayAttempt())
    {
        SetStatusText("Recent failed Enable attempts within a short time exceeds threshold.", true);
        reattemptTimer.Start(1000);
    }
    password->SetFocus();
}

bool RemoteDebugDialog::DelayAttempt()
{
    auto info = m_parent->GetRemoteDebugAttemptInfo();
    time_t lastTime =  info.rapidAttemptTimes.size() > 0 ? info.rapidAttemptTimes.back() : 0;

    time_t timeSinceLastAttempt = time(NULL) - lastTime;
    if (info.isRapidAttack && timeSinceLastAttempt < info.rapidAttackDelay)
    {
        if (!wxIsBusy())
            wxBeginBusyCursor();
        enableButton->Disable();
        wxString msg;
        msg.Printf("Please wait %ld seconds to try again...", info.rapidAttackDelay - timeSinceLastAttempt);
        delayText->SetLabel(msg);
        return true;
    }
    else
    {
        if (wxIsBusy())
            wxEndBusyCursor();
        enableButton->Enable();
        delayText->SetLabel("");
        return false;
    }
}

void RemoteDebugDialog::OnTimer(wxTimerEvent& event)
{
    if (!DelayAttempt())
    {
        if (statusText && statusText->GetLabel() == wxT("Recent failed Enable attempts within a short time exceeds threshold."))
            SetStatusText("", false); 
        reattemptTimer.Stop();
    }
}

void RemoteDebugDialog::SetStatusText(const std::string& text, bool isError)
{
    if (!statusText)
        return;

    statusText->SetLabel(text);
    if (isError)
    {
        statusText->SetForegroundColour(wxColour("RED"));
    }
    else
        statusText->SetForegroundColour(defaultStatusTextColor);
}

void RemoteDebugDialog::OnEnable(wxCommandEvent& event)
{
    if (!IsInputOk())
        return;

    if (!delayText->GetLabel().IsEmpty())
        return; // rapid attack, ignore until delay is gone

    try
    {
        if (Encryption::EnableRemoteDebugWithPassword(password->GetValue().c_str()))
        {
            m_parent->ResetRemoteDebugAttemptInfo();
            SaveWindowSettings();
            EndModal(wxOK);
        }
        else
        {
            m_parent->UpdateRemoteDebugAttemptInfo();
            SetStatusText("Incorrect password", true);
            if (DelayAttempt())
            {
                reattemptTimer.Start(1000);
            }
        }
    }
    catch (const std::exception& ex)
    {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, ex.what());
        SetStatusText("Failed to enable remote debug.", true);
    }
}

void RemoteDebugDialog::OnClose(wxCommandEvent& event)
{
    SaveWindowSettings();
    if (wxIsBusy())
        wxEndBusyCursor();
    reattemptTimer.Stop();
    EndModal(wxCANCEL);
}

bool RemoteDebugDialog::IsInputOk()
{
    static wxColour pink(255, 192, 203);

    std::string errText;
    unsigned long ulVal;

    if (password->IsEmpty())
    {
        errText = "Password is required.\n";
        password->SetBackgroundColour(pink);
    }
    else
    {
        password->SetBackgroundColour(*wxWHITE);
    }

    SetStatusText(errText, !errText.empty());

    return errText.empty();
}

void RemoteDebugDialog::SaveWindowSettings()
{
}
