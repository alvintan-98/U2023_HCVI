#pragma once

//////////////////////////////////////////////////////////////////////////////////
// Author:       Andranik Araratyan
// Module:       reportDialog.h
// Created:      Feb 22, 2011
//
// Description:  This wxWidgets-based dialog is supposed to be used instead of 
//               standard message dialogs in cases when the text displayed is 
//               too long and requires scrolling.
// 
//               Convenient to show summarized errors and warnings.
//
//               Can offer saving the text to a file (can be switched on/off)
// 
//               Usage example:
// 
//                      wxReportDialog myReportDialog("My nice report");
// 
//                      // The text can be added as Headers/Context
//                      myReportDialog.AddText("My section 1", 0);
//                      while(have records for section 1)
//                      {
//                          // Context text can be added with shifting
//                          // right by number of tabs set
//                          // (See wxReportDialog::AddText() description)
//                          myReportDialog.AddText(szRecordOne, 1); 
//                      }
//
//                      . . . . . . . .
//
//                      myReportDialog.AddText("My section N", 0);
//                      while(have records for section N)
//                          myReportDialog.AddText(szRecordOne, N);
// 
//                      myReportDialog.ShowModal();
//
//               The simplest usage:
// 
//                      wxReportDialog myReportDialog;
//                      myReportDialog.AddText(szLargeText);
//                      myReportDialog.ShowModal();
// 
// History:
//   Date        Comments
// --------     -----------------------------------------------------------------
// 02/22/11      Created
//               WARNING! This first version is not implemented to handle very huge text yet.
//______________________________________________________________________________
// Definition for member functions for class:
//
//////////////////////////////////////////////////////////////////////////////////

#include <wx/sizer.h>
#include <wx/dialog.h>
#include <wx/textctrl.h>


extern const int RD_LAST_GUI_ID;

class wxReportDialog    :   public wxDialog
{
public:
    // if 'bOfferToSave' = false then "Save to file" button will not appear
    wxReportDialog(const wxString& strTitle, wxWindow* pParent = NULL, wxWindowID id = -1,
                   const wxPoint& pos = wxDefaultPosition,
                   const wxSize& size = wxDefaultSize);
//                   bool  bOfferToSave = true,
//                   const wxString& strCustomCheckBox = wxEmptyString);

    virtual ~wxReportDialog();

    // BuildGUI() should be called after creating an instance of wxReportDialog
    // to build its GUI
    void BuildGUI(bool bAddSaveToFileButton = true);

    // Adds 'szText' to the whole text to be displayed
    // If 'nAddIndents' > 0 then newly added text will be appear
    // in the wholetext shifted right by 'nAddIndents' tabulations
    virtual void AddText(const wxString& strText, size_t nAddIndents = 0);

//    enum teRdGuiIDs
//    {
//        ID_TEXT = wxID_HIGHEST + 1000,
//        ID_BTN_SAVE,
//        ID_CBOX_CUSTOM_CB,
//        ID_LAST
//    };

protected:

//    virtual void Initialize() {}
//    void CreateGUI(bool bOfferToSave, const wxString& strCustomCheckBox);

    // This function allows to add custom controls between text control and buttons
    // Called from BuildGUI after finishing main part and before creating buttons
    virtual void AddCustomPart(wxBoxSizer* pMainSizer) {};

    // This function allows to add custom buttons. Default implementation
    // creates ["Close"[ or ["Save to file", "Close"] buttons depending on 'bOfferToSave'
    virtual void AddButtons(wxBoxSizer* pSzrButtons, bool bAddSaveToFileButton);

    // Event handlers:
    //=================
    void OnInitDialog(wxInitDialogEvent& event);
    void OnInitialize(wxCommandEvent& event);
    void OnClose(wxCloseEvent& event);
    void OnBtnOK(wxCommandEvent& event);
//  void OnBtnCancel(wxCommandEvent& event);
    void OnBtnSaveToFile(wxCommandEvent& event);

    DECLARE_CLASS(wxReportDialog)

    DECLARE_EVENT_TABLE()

protected:
    wxTextCtrl*             m_pTxtCtrl;
    wxButton*               m_pBtnSaveToFile;
//    wxCheckBox*             m_pChkBoxCustom;
    wxSize                  m_sizeTxtCtrl;

    static wxString         ms_strPathToSave;
//    static wxString         ms_strFileToSave;
    static wxSize           ms_dlgSize;
};






