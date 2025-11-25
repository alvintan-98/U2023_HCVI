#include "CSCOICUserInputDlg.h"
#include <wx/dialog.h>
#include <wx/checkbox.h>
#include "CSCOICTesterObjects.h"
#include "CSCOICStateNotification.h"
#include "CSCOICHelper.h"

#include <vector>

using namespace CSC::OIC;

const int SIZE = 1024;

BEGIN_EVENT_TABLE(UserInputDlg,  wxDialog)
	EVT_BUTTON(wxID_OK, UserInputDlg::onButtonOk)
	EVT_UPDATE_UI(wxID_OK, UserInputDlg::onUpdateOk)
	EVT_CHECKBOX(IdCheckSendToAll, UserInputDlg::onSendToAllCheckClick)
	EVT_COMMAND_RANGE(IdCheckModule0, IdCheckModuleLast,
					  wxEVT_COMMAND_CHECKBOX_CLICKED, UserInputDlg::onTesthCheckClick)
	EVT_BUTTON(wxID_CANCEL, UserInputDlg::onButtonCancel)
	EVT_CLOSE(UserInputDlg::OnClose)
END_EVENT_TABLE()

UserInputDlg::UserInputDlg(wxWindow *parent)
	: wxDialog(parent, -1, "Send User Input", wxDefaultPosition),
	m_bResponse(false)
{
	CreateControls(this);
}

UserInputDlg::UserInputDlg(wxWindow *parent, const int iModuleNum)
	: wxDialog(parent, -1, "Send the response"),
	m_bResponse(true),
	m_iModuleNum(iModuleNum)
{
	CreateControls(this);

	if(Helper::isIma() && Helper::type == TestExecUtl && iModuleNum >= 0)
		SetTitle(wxString::Format("Send the response to Module%d", iModuleNum));
}

void UserInputDlg::onButtonOk(wxCommandEvent& event)
{
	wxBusyCursor busy;

	EVXAStatus status = EVXA::OK;
	wxString userInput = m_userInput->GetValue();

	if (m_bResponse) {
		EvxioResponse(userInput);
		EndModal(wxID_OK);
		return;
	}
	
	static int ok_count = 1;
	if(Helper::isIma() && (Helper::type == TestExecUtl)) {
		for (unsigned int i = 0; i < m_thCheck.size(); ++i) {

			bool bCheck = m_thCheck[i]->IsEnabled() && m_thCheck[i]->IsChecked();
			if(bCheck) {
				m_modText[i] = userInput;
				m_thCheck[i]->Enable(false);
			}
		}
		if(m_modText.size() != m_thCheck.size()) {
			ok_count++;
			return;
		}

		if(ok_count == 1) {
			status = TesterObjects::getProgram()->writeln(STDOUT, "%s\n", userInput.c_str());
			Helper::HandleErrorStatus(status,
								  TesterObjects::getProgram()->getStatusBuffer() );
		}else{
			std::map<unsigned int, wxString>::const_iterator itMod;
			for(itMod = m_modText.begin(); itMod != m_modText.end(); ++itMod) {

				status = TesterObjects::getProgram()->writelnWithModule(itMod->first, STDOUT, "%s\n", (itMod->second).c_str());
				Helper::HandleErrorStatus(status,
									  TesterObjects::getProgram()->getStatusBuffer() );

			}
		}
	} else {

		status = TesterObjects::getProgram()->writeln(STDOUT, "%s\n", userInput.c_str());
		Helper::HandleErrorStatus(status,
								  TesterObjects::getProgram()->getStatusBuffer() );
	}

	EndModal(wxID_OK);
}

void UserInputDlg::onUpdateOk(wxUpdateUIEvent& event)
{
	wxString userInput = m_userInput->GetValue();
	event.Enable(!userInput.IsEmpty());
}

void UserInputDlg::onSendToAllCheckClick(wxCommandEvent& event)
{
	bool bCheck = m_SendToAllCheck->IsChecked();

	for (unsigned int i = 0; i < m_thCheck.size(); ++i) {
		if(m_thCheck[i]->IsEnabled()) {
			m_thCheck[i]->SetValue(bCheck);
		}
	}
}

void UserInputDlg::onTesthCheckClick(wxCommandEvent& event)
{
	UpdateSendToAllChkb();
}

void UserInputDlg::UpdateSendToAllChkb()
{
	bool bCheck = true;
	for (unsigned int i = 0; i < m_thCheck.size() && bCheck; ++i) {
		bCheck = bCheck &&  m_thCheck[i]->IsChecked();
	}

	m_SendToAllCheck->SetValue(bCheck);
}

wxSizer* UserInputDlg::CreateControls(wxWindow* parent, bool call_fit, bool set_sizer)
{
	wxBoxSizer *item0 = new wxBoxSizer( wxVERTICAL );

	wxFlexGridSizer *item1 = new wxFlexGridSizer( 1, 0, 0 );

	if (Helper::isIma() && !m_bResponse) {

		wxCheckBox *item2 = new wxCheckBox( parent, IdCheckSendToAll, wxT("Send to all"), wxDefaultPosition, wxDefaultSize, 0 );
		item1->Add( item2, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 5 );
		m_SendToAllCheck = item2;
		item2->SetValue(true);

		wxBoxSizer *item3 = new wxBoxSizer( wxHORIZONTAL );

		int iTestheadCount = Helper::getTestheadCount();
		m_thCheck.resize(iTestheadCount);

		for (int iTh = 0; iTh < iTestheadCount; ++iTh) {
			wxCheckBox *item4 = new wxCheckBox( parent, IdCheckModule0+iTh, wxString::Format("Module%d", iTh ),
												 wxDefaultPosition, wxDefaultSize, 0 );
			item3->Add( item4, 0, +wxALIGN_CENTER|wxALL, 5 );

			m_thCheck[iTh] = item4;
			item4->SetValue(true);
		}

		item1->Add( item3, 0, wxALIGN_CENTER_VERTICAL, 5 );
	}

	wxTextCtrl *item7 = new wxTextCtrl( parent, IdTextctrlUserText, wxT(""), wxDefaultPosition, wxSize(80,-1), 0 );
	item1->Add( item7, 0, +wxGROW | wxALIGN_CENTER_VERTICAL|wxALL, 5 );
	m_userInput = item7;

	wxBoxSizer *item8 = new wxBoxSizer( wxHORIZONTAL );

	wxButton *item9 = new wxButton( parent, wxID_OK, wxT("OK"), wxDefaultPosition, wxDefaultSize, 0 );
	item8->Add( item9, 0, +wxALIGN_CENTER|wxALL, 5 );

	if(m_bResponse && m_iModuleNum >= 0)
		item8->Add( 40, 0, 0, +wxALIGN_CENTER_HORIZONTAL|wxALL, 5 );

	wxButton *item10 = new wxButton( parent, wxID_CANCEL, wxT("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
	item8->Add( item10, 0, +wxALIGN_CENTER|wxALL, 5 );

	item1->Add( item8, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 5 );

	item0->Add( item1, 0, +wxALIGN_CENTER|wxALL, 5 );

	if (set_sizer)
	{
		parent->SetSizer( item0 );
		if (call_fit)
			item0->SetSizeHints( parent );
	}

	return item0;
}

void UserInputDlg::onButtonCancel(wxCommandEvent& event)
{
	if (m_bResponse)
		EvxioResponse("");

	event.Skip();
}

void UserInputDlg::OnClose(wxCloseEvent& event)
{
	if (m_bResponse)
		EvxioResponse("");

	event.Skip();
}

void UserInputDlg::EvxioResponse(const wxString& str)
{
	EVXAStatus status = EVXA::OK;
	BasicEvxioStreamClient *evxio = TesterObjects::getInstance()->m_pEvxio;
	wxString strResponse = wxString::Format("%s\n", str.c_str());

	if(Helper::isIma() && Helper::type == TestExecUtl && m_iModuleNum >= 0)
		status = evxio->EvxioResponseAndModule(strResponse.c_str(), m_iModuleNum);
	else 
		status = evxio->EvxioResponse(strResponse.c_str());

	Helper::HandleErrorStatus(status, TesterObjects::getProgram()->getStatusBuffer() );
}

