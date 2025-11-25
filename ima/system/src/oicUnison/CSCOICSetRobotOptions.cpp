#include<wx/grid.h>
#include "CSCOICSetRobotOptions.h"
#include <utility>

using namespace CSC::OIC;

namespace
{

void dispalyErrorMessage(wxWindow* parent, const wxString& message)
{
	wxString caption = _T("Error");
	wxMessageDialog dialog(parent, message, caption, +wxOK | wxICON_ERROR);
	dialog.ShowModal();
};

bool isOptionNameUnique(wxWindow* parent, const wxString& optName,
	wxGrid* grid, int rows)
{
	for (int i = 0; i < rows; ++i) {
		if (grid->GetCellValue(i, 0) == optName) {
			wxString message = wxString::Format(_T("Option with name"
				" '%s' already exist!"), optName.c_str());
			dispalyErrorMessage(parent, message);
			return false;
		}
	}
	return true;
}

};

BEGIN_EVENT_TABLE(CSCOICSetRobotOptions,wxDialog)
	EVT_UPDATE_UI(wxID_ANY, CSCOICSetRobotOptions::OnUpdateUI)
	EVT_SIZE(CSCOICSetRobotOptions::onSize)

	EVT_BUTTON(ID_BUTTON_ADD_OPT, CSCOICSetRobotOptions::OnAddOpt)
	EVT_BUTTON(ID_BUTTON_REMOVE_OPT, CSCOICSetRobotOptions::OnRemoveOpt)
	EVT_BUTTON(ID_BUTTON_MODIFY_OPT, CSCOICSetRobotOptions::OnModifyOpt)

	EVT_BUTTON(wxID_OK, CSCOICSetRobotOptions::OnOk)
	EVT_BUTTON(wxID_CANCEL, CSCOICSetRobotOptions::OnCancel)
END_EVENT_TABLE()

CSCOICSetRobotOptions::CSCOICSetRobotOptions(wxWindow *parent) :
	wxDialog(parent, wxID_ANY, wxString(_T("Robot Options")),
		   wxDefaultPosition, wxDefaultSize,
		   wxDEFAULT_FRAME_STYLE)
{
	SetupDlg(this, TRUE);

	m_opt->SetRowLabelSize(30);
	m_opt->SetColLabelValue(0, "Field");
	m_opt->SetColLabelValue(1, "Value");
}

void CSCOICSetRobotOptions::OnUpdateUI(wxUpdateUIEvent& event)
{
	wxArrayInt arrRows = m_opt->GetSelectedRows();

	bool enable = false;
	if (arrRows.size() == 1) {
		enable = true;
	}
	m_butRemove->Enable(enable);
	m_butModify->Enable(enable);
}

void CSCOICSetRobotOptions::onSize(wxSizeEvent& event)
{
	int wc = (m_opt->GetSize().GetWidth() -
		GetWindowBorderSize().GetWidth() - 60) / 2;
	m_opt->SetColSize(0, wc);
	m_opt->SetColSize(1, wc);
	m_opt->ForceRefresh();
	Layout();
}

void CSCOICSetRobotOptions::OnAddOpt(wxCommandEvent &event)
{
	wxString optName = wxGetTextFromUser(_T("Option name:"),
		_T("Add robot option"), "", this);

	if (optName.IsEmpty()) {
		return;
	}

	int rows = m_opt->GetNumberRows();

	//search through option names, the name should be unique
	if (!isOptionNameUnique(this, optName, m_opt, rows)) {
		return;
	}

	wxString optValue = wxGetTextFromUser(_T("Option value:"),
		_T("Add robot option"), "", this);

	if (optValue.IsEmpty()) {
		return;
	}

	if(!m_opt->InsertRows(rows)) {
		dispalyErrorMessage(this, _T("Unable to insert new row into"
			" grid control"));
		return;
	}
	m_opt->SetCellValue(rows, 0, optName);
	m_opt->SetCellValue(rows, 1, optValue);
}

void CSCOICSetRobotOptions::OnRemoveOpt(wxCommandEvent &event)
{
	//make sure no more than one line is selected, see update UI
	wxArrayInt arrRows = m_opt->GetSelectedRows();
	wxASSERT(arrRows.size() == 1);

	int row = arrRows[0];

	wxString optName = m_opt->GetCellValue(row, 0);
	wxString optValue = m_opt->GetCellValue(row, 1);

	wxString caption = _T("Confirm option deletion");
	wxString message = wxString::Format(_T("Are you sure you want to"
		" delete '%s' option?"), optName.c_str());

	wxMessageDialog dialog(this, message, caption,
		+wxYES_NO|wxNO_DEFAULT|wxICON_QUESTION);
	if (dialog.ShowModal() == wxID_YES) {
		m_opt->DeleteRows(row);
	}
}

void CSCOICSetRobotOptions::OnModifyOpt(wxCommandEvent &event)
{
	//make sure no more than one line is selected, see update UI
	wxArrayInt arrRows = m_opt->GetSelectedRows();
	wxASSERT(arrRows.size() == 1);

	int row = arrRows[0];

	wxString optName = m_opt->GetCellValue(row, 0);
	wxString optValue = m_opt->GetCellValue(row, 1);

	wxString optNewValue = wxGetTextFromUser(_T("Option value:"),
		_T("Modify robot option"), optValue, this);

	if (optNewValue.IsEmpty() || optNewValue == optValue) {
		return;
	}

	m_opt->SetCellValue(row, 1, optNewValue);
}

void CSCOICSetRobotOptions::OnOk(wxCommandEvent &event)
{
	event.Skip();
}

void CSCOICSetRobotOptions::OnCancel(wxCommandEvent &event)
{
	event.Skip();
}

void CSCOICSetRobotOptions::setOptions(RobOptions* pOptions)
{
	int rows = pOptions->size();

	if(!m_opt->InsertRows(0, rows)) {
		dispalyErrorMessage(this, _T("Unable to insert rows into"
			" grid control"));
		return;
	}

	int iRow = 0;
	std::list< std::pair< wxString, wxString > >::iterator it;
	for(it = pOptions->begin(); it != pOptions->end(); ++it) {
		wxString strName = it->first;
		wxString strValue = it->second;
		m_opt->SetCellValue(iRow, 0, strName);
		m_opt->SetCellValue(iRow, 1, strValue);
		++iRow;
	}
}

RobOptions* CSCOICSetRobotOptions::getOptions()
{
	int rows = m_opt->GetNumberRows();
	if(rows == 0) {
		return 0;
	}

	RobOptions* pOptions = new RobOptions;

	for(int i = 0; i < rows; ++i) {
		wxString strName = m_opt->GetCellValue(i, 0);
		wxString strValue = m_opt->GetCellValue(i, 1);
		pOptions->push_back(std::pair<wxString, wxString>(strName, strValue));
	}

	return pOptions;
}

wxSizer* CSCOICSetRobotOptions::SetupDlg(wxWindow *parent, bool call_fit,
	bool set_sizer)
{
	wxFlexGridSizer *item0 = new wxFlexGridSizer(1, 0, 0);
	item0->AddGrowableCol(0);
	item0->AddGrowableRow(1);

	wxBoxSizer *item1 = new wxBoxSizer(wxHORIZONTAL);

	m_butAdd = new wxButton(parent, ID_BUTTON_ADD_OPT,
		wxT("Add"), wxDefaultPosition, wxDefaultSize, 0);
	m_butAdd->SetName(wxT("m_butAdd"));
	item1->Add(m_butAdd, 0, +wxALIGN_CENTER|wxALL, 5);

	m_butRemove = new wxButton(parent, ID_BUTTON_REMOVE_OPT,
		wxT("Remove"), wxDefaultPosition, wxDefaultSize, 0);
	m_butRemove->SetName(wxT("m_butRemove"));
	item1->Add(m_butRemove, 0, +wxALIGN_CENTER|wxALL, 5);

	m_butModify = new wxButton(parent, ID_BUTTON_MODIFY_OPT,
		wxT("Modify"), wxDefaultPosition, wxDefaultSize, 0);
	m_butModify->SetName(wxT("m_butModify"));
	item1->Add(m_butModify, 0, +wxALIGN_CENTER|wxALL, 5);

	item0->Add(item1, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 5);

	m_opt = new wxGrid(parent, ID_GRID_OPTIONS,
		wxDefaultPosition, wxSize(200,160), wxWANTS_CHARS);
	m_opt->CreateGrid(0, 2, wxGrid::wxGridSelectRows);
	m_opt->SetEditable(FALSE);
	m_opt->SetName(wxT("m_opt"));
	item0->Add(m_opt, 0, +wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 10);

	wxBoxSizer *item6 = new wxBoxSizer(wxHORIZONTAL);

	wxButton *item7 = new wxButton(parent, wxID_OK,
		wxT("OK"), wxDefaultPosition, wxDefaultSize, 0);
	item6->Add(item7, 0, +wxALIGN_CENTER|wxALL, 5);

	wxButton *item8 = new wxButton(parent, wxID_CANCEL,
		wxT("Cancel"), wxDefaultPosition, wxDefaultSize, 0);
	item6->Add(item8, 0, +wxALIGN_CENTER|wxALL, 5);

	item0->Add(item6, 0, +wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

	if (set_sizer)
	{
		parent->SetSizer(item0);
		if (call_fit)
			item0->SetSizeHints(parent);
	}

	return item0;
}
