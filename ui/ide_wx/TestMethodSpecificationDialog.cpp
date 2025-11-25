#include "TestMethodSpecificationDialog.h"
#include "ewObjectFinder.h"
#include "utility.h"
#include "IconSupport.h"

#include "boost/filesystem.hpp"
#include <wx/artprov.h>

TestMethodSpecificationDialog::TestMethodSpecificationDialog(
    UnisonFrame*    parent,
    wxWindowID      id,
    const wxString& title,
    const wxPoint&  pos,
    const wxSize&   size,
    signed int      style,
    const wxString& name)
    : wxDialog(parent, id, title, pos, size, style, name)
{
    wxBoxSizer* topSizer = new wxBoxSizer(wxVERTICAL);
    topSizer->Add(InitializeTestMethodsSection(), wxSizerFlags(1).Expand().Border(wxALL, 10));
    topSizer->Add(InitializeFileLocationSection(), wxSizerFlags().Expand().Border(wxALL, 10));
    topSizer->Add(InitializeGenericButtons(), wxSizerFlags().Expand().Border(wxALL, 10));
    SetSizer(topSizer);
    SetMinSize(wxDefaultSize);
}

wxBoxSizer* TestMethodSpecificationDialog::InitializeTestMethodsSection()
{
    wxBoxSizer*   testMethodSizer = new wxBoxSizer(wxHORIZONTAL);
    wxStaticText* testMethodLabel = new wxStaticText(this, wxID_ANY, wxT("Test Methods:      "), wxDefaultPosition, wxDefaultSize);
    testMethods = new wxListBox(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxArrayString(), wxLB_SINGLE, wxDefaultValidator, wxT("testMethods"));
    wxBitmapButton* finderIcon = new wxBitmapButton(this, wxID_ANY, cell_exec_xpm, wxDefaultPosition, wxSize(36, 36), wxBU_EXACTFIT);
    Connect(finderIcon->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
            wxCommandEventHandler(TestMethodSpecificationDialog::OnFind), NULL, this);

    testMethodSizer->Add(testMethodLabel, wxSizerFlags().Align(wxALIGN_TOP).Border(wxTOP | wxLEFT, 5));
    testMethodSizer->Add(finderIcon, wxSizerFlags().Align(wxALIGN_CENTER_HORIZONTAL).Border(wxLEFT, 5));
    testMethodSizer->Add(testMethods, wxSizerFlags(1).Expand().Border(wxLEFT | wxRIGHT | wxDOWN, 5));
    return testMethodSizer;
}

wxBoxSizer* TestMethodSpecificationDialog::InitializeFileLocationSection()
{
    wxBoxSizer* fileSelectionSizer = new wxBoxSizer(wxHORIZONTAL);

    wxStaticText* outputPathLabel = new wxStaticText(this, wxID_ANY, wxT("Output File Path:"), wxDefaultPosition, wxDefaultSize);
    outputPath                    = new wxTextCtrl(this, wxID_ANY, wxT(""), wxDefaultPosition, wxDefaultSize);
    outputPath->SetToolTip("Path to the output file");
    outputFileButton = new wxBitmapButton(this, wxID_ANY, wxArtProvider::GetBitmap(wxART_FOLDER), wxDefaultPosition, wxDefaultSize, wxBU_AUTODRAW);
    Connect(outputFileButton->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
            wxCommandEventHandler(TestMethodSpecificationDialog::OnOutputButtonClick), NULL, this);

    fileSelectionSizer->Add(outputPathLabel, wxSizerFlags().Align(wxALIGN_CENTRE | wxALIGN_RIGHT).Border(wxLEFT, 5));
    fileSelectionSizer->Add(outputFileButton, wxSizerFlags().Border(wxALIGN_CENTER_HORIZONTAL, 5));
    fileSelectionSizer->Add(outputPath, wxSizerFlags(1).Expand().Border(wxLEFT | wxRIGHT, 5));

    return fileSelectionSizer;
}

wxBoxSizer* TestMethodSpecificationDialog::InitializeGenericButtons()
{
    wxBoxSizer* mainButtonSizer = new wxBoxSizer(wxHORIZONTAL);
    mainButtonSizer->AddStretchSpacer();
    {
        cancelButton = new wxButton(this, wxID_CANCEL, wxT("Cancel"), wxDefaultPosition, wxDefaultSize, 0);
        cancelButton->SetToolTip("Close Dialog");
        cancelButton->Enable(true);
        Connect(cancelButton->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                wxCommandEventHandler(TestMethodSpecificationDialog::OnCancel), nullptr, this);
        mainButtonSizer->Add(cancelButton, wxSizerFlags().Border(wxLEFT | wxRIGHT, 5));
    }

    {
        okButton = new wxButton(this, wxID_OK, wxT("Ok"), wxDefaultPosition, wxDefaultSize, 0);
        okButton->SetToolTip("Generate .yaml file");
        okButton->Enable(true);
        Connect(okButton->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                wxCommandEventHandler(TestMethodSpecificationDialog::OnOk), nullptr, this);
        mainButtonSizer->Add(okButton, wxSizerFlags().Border(wxLEFT | wxRIGHT, 5));
    }
    return mainButtonSizer;
}

bool TestMethodSpecificationDialog::ValidateOutputFilePath()
{
    boost::filesystem::path outFileString(outputPath->GetValue());
    if (outFileString.extension() != ".yaml")
        return false;
    return true;
}

void TestMethodSpecificationDialog::OnFind(wxCommandEvent& event)
{
    SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
    wxArrayString      arrytypes;
    arrytypes.Add("UTLFunction");
    arrytypes.Add("UTLTestMethod");
    arrytypes.Add(GetSureTestString().c_str());
    wxArrayString objectList;
    int num_objs = ewFindObjectName2(this, arrytypes, objectList, wxString(), false, true);
    if (num_objs > 0)
    {
        // clear and re-insert newly selected test methods
        testMethods->Clear();
        testMethods->InsertItems(objectList, 0);
    }
}

void TestMethodSpecificationDialog::OnOutputButtonClick(wxCommandEvent& event)
{
    static const char* defaultHomeDir = getenv("HOME");
    if (outputPath->GetValue() == wxEmptyString && defaultHomeDir != nullptr)
        outputPath->SetValue(defaultHomeDir);

    static const wxString ffilter = "Transcript files (*.yaml)|*.yaml";
    wxGenericFileDialog   outputDirDialog(this, "Output directory", outputPath->GetValue(), wxT(""), ffilter, wxFD_SAVE | wxFD_OVERWRITE_PROMPT, wxDefaultPosition);
    if (outputDirDialog.ShowModal() == wxID_OK)
    {
        outputPath->SetValue(outputDirDialog.GetPath());
    }
}

void TestMethodSpecificationDialog::OnOk(wxCommandEvent& event)
{
    if (!ValidateOutputFilePath())
    {
        wxMessageBox("Output file must end with extension \".yaml\"", wxT("Invalid extension"), wxOK | wxICON_ERROR, this);
        return;
    }
    else if (testMethods->GetCount() == 0)
    {
        wxMessageBox("At least one Test Method must be selected", wxT("Test Method Required"), wxOK | wxICON_ERROR, this);
        return;
    }
    EndModal(wxID_OK);
}

void TestMethodSpecificationDialog::OnCancel(wxCommandEvent& event)
{
    EndModal(wxID_CANCEL);
}