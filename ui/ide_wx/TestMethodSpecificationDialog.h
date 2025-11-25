#pragma once

#include <UnisonFramework.h>

class TestMethodSpecificationDialog : public wxDialog
{

public:
    TestMethodSpecificationDialog(UnisonFrame*    parent,
                                  wxWindowID      id,
                                  const wxString& title,
                                  const wxPoint&  pos   = wxDefaultPosition,
                                  const wxSize&   size  = wxSize(600, 500),
                                  signed int      style = wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER,
                                  const wxString& name  = "Test Method Specification");

    ~TestMethodSpecificationDialog() {};

    std::string GetOutputFilePath()
    {
        return std::string(outputPath->GetValue());
    }

    std::vector<std::string> GetTestMethodNames()
    {
        std::vector<std::string> rval;
        if (testMethods)
        {
            for (int ii = 0; ii < testMethods->GetCount(); ++ii)
            {
                if (testMethods->GetString(ii).ToAscii())
                {
                    rval.push_back(testMethods->GetString(ii).ToAscii());
                }
            }
        }
        return rval;
    }

private:
    wxBoxSizer* InitializeGenericButtons();
    wxBoxSizer* InitializeTestMethodsSection();
    wxBoxSizer* InitializeFileLocationSection();

    void OnOutputButtonClick(wxCommandEvent& event);

    void OnFind(wxCommandEvent& event);
    void OnOk(wxCommandEvent& event);
    void OnCancel(wxCommandEvent& event);

    bool ValidateOutputFilePath();

    wxButton*       cancelButton;
    wxButton*       okButton;
    wxBitmapButton* outputFileButton;
    wxListBox*      testMethods;
    wxTextCtrl*     outputPath;
};
