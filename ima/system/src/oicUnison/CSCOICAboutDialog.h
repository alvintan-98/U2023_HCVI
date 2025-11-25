#pragma once

#include <wx/grid.h>
#include <wx/colour.h>
#include "wx/dialog.h"

class wxButton;

class AboutDialog  :  public wxDialog
{
public:
    AboutDialog(wxWindow* pParent); // production mode by default
    virtual ~AboutDialog()  {}

protected:

    // Event handlers
    void OnClose(wxCloseEvent& event);

    void OnBtnDismiss(wxCommandEvent& event);

    //  Data members
    //---------------
    wxButton*   			buttonClose;

    static wxPoint  ms_WndPosition;
    static wxSize   ms_WndSize;

private:
    DECLARE_CLASS(AboutDialog)

    DECLARE_EVENT_TABLE()

    void AddNewMember(std::string const& text);

    wxWindow* parent;
    wxBoxSizer* mainBox;
};