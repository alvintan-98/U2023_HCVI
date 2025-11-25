////////////////////////////////////////////////////////////////////////////
// Name:        CSCQAFResultsDialog
// Class:	resultDialog
// Purpose:     Implementation of QAF Result Dialog 
// Author:      Jim Abbate
// Modified by:
// Created:     09/10/04
// Copyright:   (c) Credence Systems Corpoation
// Licence:     wxWindows license
/////////////////////////////////////////////////////////////////////////////

//----------------------------------------------------------------------------
// information
//----------------------------------------------------------------------------

// This file was created with vi tabstop=2 and shiftwidth=4
// Use these settings for best view


//----------------------------------------------------------------------------
// headers
//----------------------------------------------------------------------------
#include <wx/sizer.h>
#include <wx/dir.h>

#include "CSCQAFFrame.h"
#include "CSCQAFResultDialog.h"
#include "utility.h"

#define FILE_TEXT_WIDTH 220
#define MAX_DOTS_IN_ROW    		60 // 1 minute's worth at 1 per second

BEGIN_EVENT_TABLE (ResultDialog, wxDialog)
  EVT_BUTTON(RESULT_CLOSE_ID,		ResultDialog::onClose)
  EVT_BUTTON(RESULT_NEW_ID,		ResultDialog::OnNewResult)
  EVT_BUTTON(RESULT_MERGE_ID,		ResultDialog::OnMergeResults)
  EVT_BUTTON(RESULT_GROUP_ID,		ResultDialog::OnNewGroup)
  EVT_TEXT(QAF_BASE_FILE_ID,		ResultDialog::OnQafBaseTextChange)
  EVT_BUTTON(QAF_BASE_BROWSE_ID,	ResultDialog::OnQafBaseBrowse)
END_EVENT_TABLE()

ResultDialog::ResultDialog(wxWindow *parent, wxWindowID id, const wxString &title, 
			 const wxPoint &position, const wxSize& size, long style) 
  : wxDialog(parent, id, title, position, size, style)
{

  wxStaticText* label;

  wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);

  wxStaticBoxSizer* contentSizer = new wxStaticBoxSizer(new wxStaticBox(this, -1, wxT("")), 
							wxVERTICAL);

  // Put the working content into a grid sizer
  wxFlexGridSizer* contentGridSizer = new wxFlexGridSizer(0,3, 5, 5);
  contentGridSizer->AddGrowableCol(1);

  // The QAF Result Vault Directory
  label = new wxStaticText(this, -1, wxT("QA Result Repository Directory"));
  contentGridSizer->Add(label, 0, wxALIGN_LEFT, 0);
  m_qafBaseTextCtrl = new wxTextCtrl(this, QAF_BASE_FILE_ID, wxEmptyString, 
					   wxDefaultPosition, wxSize(FILE_TEXT_WIDTH,-1));
  contentGridSizer->Add(m_qafBaseTextCtrl, 1, wxEXPAND | wxALIGN_CENTER_VERTICAL);
  m_qafBaseBrowseButton = new wxButton(this, QAF_BASE_BROWSE_ID, wxT("..."));
  m_qafBaseBrowseButton->SetToolTip(wxT("Browse for QA Framework Result Repository Directory"));
  contentGridSizer->Add(m_qafBaseBrowseButton, 0, wxALIGN_RIGHT|wxALIGN_BOTTOM);

  // The QAF Result Group Definitions are the subdir's in the Result Vault Directory
  label = new wxStaticText(this, -1, wxT("Result Group Name"));
  contentGridSizer->Add(label, 0, wxALIGN_LEFT, 0);
  m_qafDefComboBox = new wxComboBox(this, QAF_DEF_COMBO_ID, wxEmptyString, wxDefaultPosition, 
				    wxDefaultSize, 0, NULL, wxCB_READONLY);
  contentGridSizer->Add(m_qafDefComboBox, 1, wxEXPAND | wxALIGN_CENTER_VERTICAL);
  contentGridSizer->Add(1, 0);

  contentSizer->Add(contentGridSizer, 0, wxEXPAND, 0);


  mainSizer->Add(contentSizer, 0, wxEXPAND, 0);

  wxBoxSizer* buttonSizer = new wxBoxSizer(wxHORIZONTAL);

  wxButton* newButton = new wxButton(this, RESULT_NEW_ID, wxT("Save Results"));
  buttonSizer->Add(newButton, 1, wxALIGN_LEFT|wxALIGN_BOTTOM);
  newButton->SetToolTip(wxT("Save current result to a new result file"));
  buttonSizer->Add(10,0);

  wxButton* groupButton = new wxButton( this, RESULT_GROUP_ID, wxT("Create Group"));
  buttonSizer->Add(groupButton, 1, wxALIGN_LEFT|wxALIGN_BOTTOM);
  groupButton->SetToolTip(wxT("Create a new result vault group directory"));
  buttonSizer->Add(10,0);

  wxButton* mergeButton = new wxButton( this, RESULT_MERGE_ID, wxT("Merge Group"));
  buttonSizer->Add(mergeButton, 1, wxALIGN_LEFT|wxALIGN_BOTTOM);
  mergeButton->SetToolTip(wxT("Merge all result files in this group into one result file"));
  buttonSizer->Add(10,0);
  mergeButton->Disable();

  wxButton* closeButton = new wxButton( this, RESULT_CLOSE_ID, wxT("Close"));
  buttonSizer->Add(closeButton, 1, wxALIGN_LEFT|wxALIGN_BOTTOM);
  buttonSizer->Add(10,0);

  mainSizer->Add(0,4); // space before the button
  mainSizer->Add(buttonSizer, 0, wxALIGN_RIGHT, 0);
  mainSizer->Add(0,4); // space after the button


  // Set the default values for the QAF Result Vault values
  wxString path;
  ::wxGetEnv("DMD_QA_RESULT_VAULT", &path);
  if (!path.IsEmpty()) {
	m_qafBaseTextCtrl->SetValue(path);
  } else {
	// Use CWD
	m_qafBaseTextCtrl->SetValue(::wxGetCwd());
  }

  SetAutoLayout(TRUE);
  SetSizer( mainSizer );
  mainSizer->Fit( this );
  mainSizer->SetSizeHints( this );
  Centre( wxBOTH );
}

void ResultDialog::OnQafBaseBrowse(wxCommandEvent &event)
{
    wxString path;
    wxString current;
    if ( !m_qafBaseTextCtrl->GetValue().IsEmpty() )
    {
	current = m_qafBaseTextCtrl->GetValue();
	current.Append("/");
	wxFileName fn = current;
	path = fn.GetPath();
    }

    if ( event.GetEventObject() == m_qafBaseBrowseButton)
    {
	// It's a directory file control
	wxString dirname = wxDirSelector(wxT("Select Directory"), path);
	if ( !dirname.empty() ) {
		m_qafBaseTextCtrl->SetValue(dirname);
	}
    }
}

void ResultDialog::OnQafBaseTextChange(wxCommandEvent &event )
{
  // modify the Group combo box for the new directory
  if (!event.GetString().IsEmpty()) {
    wxDir baseDir;
    if (baseDir.Exists(event.GetString())) {
      baseDir.Open(event.GetString());
      if (baseDir.IsOpened() ) {
	m_qafDefComboBox->Clear();
	wxString direntry;

	bool cont = baseDir.GetFirst(&direntry, wxEmptyString, wxDIR_DIRS);
	while (cont) {
	  m_qafDefComboBox->Append(direntry);
	  cont = baseDir.GetNext(&direntry);
	}
      }
    }
  }
}

void ResultDialog::onClose(wxCommandEvent &event)
{
  Destroy();
}

void ResultDialog::OnNewGroup(wxCommandEvent &event)
{
	wxTextEntryDialog dirText (this, "New Result Vault Group", "Please enter a directory name");
	if (dirText.ShowModal() == wxID_CANCEL) {
		return;
	}
	wxString newDir = m_qafBaseTextCtrl->GetValue() + "/" + dirText.GetValue();

	// Create the directory and add it to the group combo box
	::wxMkdir(newDir);
	m_qafDefComboBox->Append(dirText.GetValue());
	m_qafDefComboBox->SetValue(dirText.GetValue());
}

// Save the info into a XML File
void ResultDialog::OnNewResult(wxCommandEvent &event)
{
  std::string qafBase;
  std::string qafGroup;

  wxStringTostring(m_qafBaseTextCtrl->GetValue(), qafBase);
  wxStringTostring(m_qafDefComboBox->GetValue(), qafGroup);

  qafFrame::getInstance()->getSuite()->SaveResult(qafBase, qafGroup);
}

void ResultDialog::OnMergeResults(wxCommandEvent &event)
{

}


