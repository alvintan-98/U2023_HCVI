#pragma once

#include "IdeFrame.h"

class RemoteDebugDialog : public wxDialog 
{
protected:
  DECLARE_EVENT_TABLE()

private:

    // define controls which we need to perform actions on
    wxButton * enableButton, *closeButton;
    wxTextCtrl *password;
    IdeFrame* m_parent;
    wxStaticText* statusText, *delayText;
    wxColour defaultStatusTextColor;
    wxColour defaultTextColor;
    wxTimer reattemptTimer;

    time_t timeSinceLastAttempt;

    bool IsInputOk();
    bool DelayAttempt();

public:
    RemoteDebugDialog(IdeFrame*       parent,
                 wxWindowID      id,
                 const wxString& title,
                 const wxPoint&  pos   = wxDefaultPosition,
                 const wxSize&   size  = wxSize(300, 150),
                 signed int      style = wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER,
                 const wxString& name  = "Remote Debug Session Enable");
    ~RemoteDebugDialog() {}

    void SaveWindowSettings(); // store the window position and size for later use
    void SetStatusText(const std::string& text, bool isError = false);
    void SetDelayText(const std::string& text);
    void OnClose(wxCommandEvent& event);
    void OnEnable(wxCommandEvent& event);
    void OnTimer(wxTimerEvent& event);
};
