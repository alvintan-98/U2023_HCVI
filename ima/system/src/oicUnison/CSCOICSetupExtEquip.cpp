#include <wx/statline.h>
#include "CSCOICSetupExtEquip.h"
#include "CSCOICSetRobotOptions.h"
#include <utility>
#include "CSCOICTesterObjects.h"

#include <map>

using namespace CSC::OIC;

namespace
{

void dispalyErrorMessage(wxWindow* parent, const wxString& message)
{
	wxString caption = _T("Error");
	wxMessageDialog dialog(parent, message, caption, +wxOK | wxICON_ERROR);
	dialog.ShowModal();
};

std::map < wxString, std::pair< wxString, RobOptions* > > g_objToEquipWithOpt;

}

BEGIN_EVENT_TABLE(CSCOICSetupExtEquip,wxDialog)
	EVT_UPDATE_UI(wxID_ANY, CSCOICSetupExtEquip::OnUpdateUI)
	EVT_BUTTON(ID_BUTTON_INSERT_OBJECT, CSCOICSetupExtEquip::OnInsertObject)
	EVT_BUTTON(ID_BUTTON_DELETE_OBJECT, CSCOICSetupExtEquip::OnDeleteObject)
	EVT_BUTTON(ID_BUTTON_INSERT_EQUIP, CSCOICSetupExtEquip::OnInsertEquip)
	EVT_BUTTON(ID_BUTTON_DELETE_EQUIP, CSCOICSetupExtEquip::OnDeleteEquip)
	EVT_BUTTON(ID_BUTTON_OPTIONS, CSCOICSetupExtEquip::OnOptions)

	EVT_BUTTON(wxID_OK, CSCOICSetupExtEquip::OnOk)
	EVT_BUTTON(wxID_CANCEL, CSCOICSetupExtEquip::OnCancel)

	EVT_LISTBOX(ID_LISTBOX_OBJ, CSCOICSetupExtEquip::OnObjectSelected)
END_EVENT_TABLE()

CSCOICSetupExtEquip::CSCOICSetupExtEquip(wxWindow *parent) :
	wxDialog(parent, wxID_ANY, wxString(_T("Setup External Equipment")),
		   wxDefaultPosition, wxDefaultSize,
		   wxDEFAULT_FRAME_STYLE)
{
	SetupDlg(this, TRUE);
	setObjectsFromEVXA();
}

void CSCOICSetupExtEquip::OnUpdateUI(wxUpdateUIEvent& event)
{
	//enable delete object and insert equip only if
	//objects list is not empty and there is a selected item in this list
	bool enable = false;
	if (!m_lstObjects->IsEmpty() &&
		m_lstObjects->GetSelection() != wxNOT_FOUND) {
		enable = true;
	}
	m_butDeleteObject->Enable(enable);
	m_butInsertEquip->Enable(enable);

	//enable delete equip and options only if equips list is not empty and
	//there is a selected item in this list
	enable = false;
	if (!m_lstEquip->IsEmpty() &&
		m_lstEquip->GetSelection() != wxNOT_FOUND) {
		enable = true;
	}
	m_butDeleteEquip->Enable(enable);
	m_butOptions->Enable(enable);
}

void CSCOICSetupExtEquip::OnInsertObject(wxCommandEvent &event)
{
	wxString objName = wxGetTextFromUser(_T("New external interface object name:"),
		_T("Insert external interface object"), "", this);

	if (!objName.IsEmpty()) {
		if (g_objToEquipWithOpt.find(objName) == g_objToEquipWithOpt.end()) {
			g_objToEquipWithOpt[objName] = std::pair<wxString, RobOptions*>("", static_cast<RobOptions*>(NULL));
			m_lstObjects->Append(objName);
		}
		else {
			wxString caption = _T("Object creation");
			wxString message = wxString::Format(_T("Object with name"
				" '%s' already exist!"), objName.c_str());

				wxMessageDialog dialog(this, message, caption,
				+wxOK | wxICON_EXCLAMATION);
			dialog.ShowModal();
		}
	}
}

void CSCOICSetupExtEquip::OnDeleteObject(wxCommandEvent &event)
{
	int sel = m_lstObjects->GetSelection();
	wxASSERT(sel == wxNOT_FOUND);

	wxString objName = m_lstObjects->GetStringSelection();

	wxString caption = _T("Confirm object deletion");
	wxString message = wxString::Format(_T("Are you sure you want to"
		" delete '%s' object?"), objName.c_str());

	wxMessageDialog dialog(this, message, caption,
		+wxYES_NO|wxNO_DEFAULT|wxICON_QUESTION);
	if (dialog.ShowModal() == wxID_YES) {
		std::map <wxString, std::pair<wxString, RobOptions* > >::iterator it;
		it = g_objToEquipWithOpt.find(objName);
		if(it != g_objToEquipWithOpt.end()) {
			delete it->second.second;
			it->second.second = 0;
			g_objToEquipWithOpt.erase(objName);
		}

		m_lstObjects->Delete(sel);
		//because we delete an object, equipment in this object should
		//be deleted also
		m_lstEquip->Clear();
	}
}

void CSCOICSetupExtEquip::OnInsertEquip(wxCommandEvent &event)
{
	wxArrayString equips;

	std::vector<std::string> robotList;
	ProgramControl* prog = TesterObjects::getProgram();
	EVXAStatus status = prog->getRobotNames(robotList);
	if(status != EVXA::OK) {
		return;
	}
	for(std::vector<std::string>::iterator it = robotList.begin();
		it != robotList.end(); ++it) {
		equips.Add(it->c_str());
	}

	wxString objName = m_lstObjects->GetStringSelection();

	wxString equipName = wxGetSingleChoice(_T("Equipment:"),
		_T("Equipment in object"), equips, this);

	if (!equipName.IsEmpty()) {
		std::map <wxString, std::pair<wxString, RobOptions* > >::iterator it;
		it = g_objToEquipWithOpt.find(objName);

		if(it != g_objToEquipWithOpt.end()) {
			it->second.first = equipName;
			//if there are options
			if(it->second.second) {
				delete it->second.second;
				it->second.second = 0;
			}
		}

		//this list may contain only one equipment
		m_lstEquip->Clear();
		m_lstEquip->Append(equipName);
	}
}

void CSCOICSetupExtEquip::OnDeleteEquip(wxCommandEvent &event)
{
	int sel = m_lstEquip->GetSelection();
	wxASSERT(sel == wxNOT_FOUND);

	sel = m_lstObjects->GetSelection();
	wxASSERT(sel == wxNOT_FOUND);

	wxString objName = m_lstObjects->GetStringSelection();
	wxString equipName = m_lstEquip->GetStringSelection();

	wxString caption = _T("Confirm equipment deletion");
	wxString message = wxString::Format(_T("Are you sure you want to"
		" delete '%s' equipment from '%s' object?"), equipName.c_str(),
		objName.c_str());

	wxMessageDialog dialog(this, message, caption,
		+wxYES_NO|wxNO_DEFAULT|wxICON_QUESTION);
	if (dialog.ShowModal() == wxID_YES) {
		std::map <wxString, std::pair<wxString, RobOptions* > >::iterator it;
		it = g_objToEquipWithOpt.find(objName);

		if(it != g_objToEquipWithOpt.end()) {
			it->second.first = "";
			//if there are options
			if(it->second.second) {
				delete it->second.second;
				it->second.second = 0;
			}
		}

		m_lstEquip->Clear();
	}
}

void CSCOICSetupExtEquip::OnOptions(wxCommandEvent &event)
{
	CSCOICSetRobotOptions dlg(this);

	wxString objName = m_lstObjects->GetStringSelection();
	std::map <wxString, std::pair<wxString, RobOptions* > >::iterator it;
	it = g_objToEquipWithOpt.find(objName);
	if (it != g_objToEquipWithOpt.end()) {
		RobOptions* pOptions = it->second.second;
		if(pOptions) {
			dlg.setOptions(pOptions);
		}
	}

	if (dlg.ShowModal() == wxID_OK) {
		RobOptions* pOptionsNew = dlg.getOptions();
		if (it != g_objToEquipWithOpt.end()) {
			RobOptions* pOptionsOld = it->second.second;
			if(pOptionsOld) {
				delete pOptionsOld;
			}
			it->second.second = pOptionsNew;
		}
	}
}

void CSCOICSetupExtEquip::OnOk(wxCommandEvent &event)
{
	setObjectsToEVXA();
	event.Skip();
}

void CSCOICSetupExtEquip::OnCancel(wxCommandEvent &event)
{
	event.Skip();
}

void CSCOICSetupExtEquip::OnObjectSelected(wxCommandEvent &event)
{
	wxString objName = m_lstObjects->GetStringSelection();

	wxString equipName = "";
	std::map <wxString, std::pair<wxString, RobOptions* > >::iterator it;
	it = g_objToEquipWithOpt.find(objName);
	if (it != g_objToEquipWithOpt.end()) {
		equipName = it->second.first;
	}

	//this list may contain only one equipment
	m_lstEquip->Clear();

	if (!equipName.IsEmpty()) {
		m_lstEquip->Append(equipName);
	}
}

void CSCOICSetupExtEquip::setObjectsFromEVXA()
{
	g_objToEquipWithOpt.clear();
	m_lstObjects->Clear();

	std::vector<std::string> objectNames;
	ProgramControl* prog = TesterObjects::getProgram();
	EVXAStatus status = prog->getExtInterfaceNames(objectNames);

	if(status != EVXA::OK) {
		wxString message = wxString::Format(_T("Unable to retrieve a"
			" list of external interface objects!"));
		dispalyErrorMessage(this, message);
		return;
	}

	std::vector<std::string>::const_iterator it;
	for(it = objectNames.begin(); it != objectNames.end(); ++it) {
		std::string equipName = prog->getRobotEquipFromObject(*it);

		 std::vector<std::string> optionNames;
		 std::vector<std::string> optionValues;

		status = prog->getRobotOptionsFromObject(*it,
			optionNames, optionValues);
		if(status != EVXA::OK) {
			wxString message = wxString::Format(_T("Unable to retrieve robot"
				" options from '%s' object!"), (*it).c_str());
			dispalyErrorMessage(this, message);
			return;
		}

		RobOptions* pRobOptions = 0;
		int optCount = optionNames.size();
		if(optCount != 0) {
			pRobOptions = new RobOptions;
			for(int i = 0; i < optCount; ++i) {
				wxString strName = optionNames[i].c_str();
				wxString strValue = optionValues[i].c_str();
				pRobOptions->push_back(std::pair<wxString,
					wxString>(strName, strValue));
			}
		}
		g_objToEquipWithOpt[*it] =
			std::pair< wxString, RobOptions* >(equipName.c_str(), pRobOptions);
		m_lstObjects->Append(*it);
	}
}

bool CSCOICSetupExtEquip::deleteEquipObjects()
{
	std::vector<std::string> objectNames;
	ProgramControl* prog = TesterObjects::getProgram();
	EVXAStatus status = prog->getExtInterfaceNames(objectNames);

	if(status != EVXA::OK) {
		wxString message = wxString::Format(_T("Unable to retrieve a"
			" list of external interface objects!"));
		dispalyErrorMessage(this, message);
		return false;
	}
	std::vector<std::string>::const_iterator it;
	for(it = objectNames.begin(); it != objectNames.end(); ++it) {
		std::string objectName = *it;

		std::vector<std::string> optionNames;
		std::vector<std::string> optionValues;
		status = prog->getRobotOptionsFromObject(objectName,
			optionNames, optionValues);
		if (status != EVXA::OK) {
			wxString message = wxString::Format(_T("Unable to retrieve robot"
				" options from '%s' object!"), (*it).c_str());
			dispalyErrorMessage(this, message);
			return false;
		}
		status = prog->deleteRobotOptions(objectName, optionNames);
		if (status != EVXA::OK) {
			wxString message = wxString::Format(_T("Unable to delete robot"
				" options from '%s' object!"), objectName.c_str());
			dispalyErrorMessage(this, message);
			return false;
		}
		status = prog->deleteEquipObject(objectName);
		if (status != EVXA::OK) {
			wxString message = wxString::Format(_T("Unable to delete robot"
				" object '%s'!"), objectName.c_str());
			dispalyErrorMessage(this, message);
			return false;
		}
	}

	return true;
}

void CSCOICSetupExtEquip::setObjectsToEVXA()
{
	if (!deleteEquipObjects()) {
		return;
	}

	std::map < wxString, std::pair< wxString, RobOptions* > >::iterator it;
	for (it = g_objToEquipWithOpt.begin();
		it != g_objToEquipWithOpt.end(); ++it) {
		std::string objectName = it->first.c_str();
		std::string equipName = it->second.first.c_str();
		RobOptions* pRobOptions = it->second.second;
		std::vector<std::string> optionNames;
		std::vector<std::string> optionValues;
		if(pRobOptions) {
			RobOptions::iterator itRob;
			for (itRob=pRobOptions->begin();
				itRob != pRobOptions->end(); ++itRob ) {
				optionNames.push_back(itRob->first.c_str());
				optionValues.push_back(itRob->second.c_str());
			}
		}

		ProgramControl* prog = TesterObjects::getProgram();
		EVXAStatus status = prog->insertEquipObject(objectName);
		if (status != EVXA::OK) {
			wxString message = wxString::Format(_T("Unable to insert"
				" '%s' object!"), objectName.c_str());
			dispalyErrorMessage(this, message);
			return;
		}

		status = prog->insertRobotEquip(objectName, equipName);
		if (status != EVXA::OK) {
			wxString message = wxString::Format(_T("Unable to insert robot"
				" '%s' to object '%s'!"), equipName.c_str(),
				objectName.c_str());
			dispalyErrorMessage(this, message);
			return;
		}

		status = prog->setRobotOptions(objectName, optionNames,
			optionValues);
		if (status != EVXA::OK) {
			wxString message = wxString::Format(_T("Unable to set robot"
				" options to object '%s'!"), objectName.c_str());
			dispalyErrorMessage(this, message);
			return;
		}
	}

	for (it = g_objToEquipWithOpt.begin();
		it != g_objToEquipWithOpt.end(); ++it) {
		RobOptions* pRobOptions = it->second.second;
		if(pRobOptions ) {
			delete pRobOptions;
			it->second.second = 0;
		}
	}
}

wxSizer *CSCOICSetupExtEquip::SetupDlg(wxWindow *parent, bool call_fit,
	bool set_sizer)
{
	wxFlexGridSizer *item0 = new wxFlexGridSizer(1, 0, 0);
	item0->AddGrowableCol(0);
	item0->AddGrowableRow(0);

	wxFlexGridSizer *item1 = new wxFlexGridSizer(2, 0, 0, 0);
	item1->AddGrowableCol(0);
	item1->AddGrowableCol(1);
	item1->AddGrowableRow(1);

	wxStaticText *item2 = new wxStaticText(parent, ID_TEXT,
		wxT("External Interface Objects:"), wxDefaultPosition,
		wxDefaultSize, 0);
	item1->Add(item2, 0, +wxGROW|wxALL, 5);

	wxStaticText *item3 = new wxStaticText(parent, ID_TEXT,
		wxT("Equipment In Object:"), wxDefaultPosition, wxDefaultSize, 0);
	item1->Add(item3, 0, +wxGROW|wxALL, 5);

	wxString *strs4 = (wxString*) NULL;
	m_lstObjects = new wxListBox(parent, ID_LISTBOX_OBJ,
		wxDefaultPosition, wxSize(200,150), 0, strs4, wxLB_SINGLE);
	item1->Add(m_lstObjects, 0, +wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

	wxString *strs5 = (wxString*) NULL;
	m_lstEquip = new wxListBox(parent, ID_LISTBOX_EQUIP,
		wxDefaultPosition, wxSize(200,150), 0, strs5, wxLB_SINGLE);
	item1->Add(m_lstEquip, 0, +wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

	item0->Add(item1, 0, +wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

	wxBoxSizer *item6 = new wxBoxSizer(wxHORIZONTAL);

	m_butInsertObject = new wxButton(parent, ID_BUTTON_INSERT_OBJECT,
		wxT("Insert Object ..."), wxDefaultPosition, wxDefaultSize, 0);
	m_butInsertObject->SetName(wxT("m_butInsertObject"));
	item6->Add(m_butInsertObject, 0, +wxALIGN_CENTER|wxALL, 5);

	m_butDeleteObject = new wxButton(parent, ID_BUTTON_DELETE_OBJECT,
		wxT("Delete Object"), wxDefaultPosition, wxDefaultSize, 0);
	m_butDeleteObject->SetName(wxT("m_butDeleteObject"));
	item6->Add(m_butDeleteObject, 0, +wxALIGN_CENTER|wxALL, 5);

	m_butInsertEquip = new wxButton(parent, ID_BUTTON_INSERT_EQUIP,
		wxT("Insert Equipment ..."), wxDefaultPosition, wxDefaultSize, 0);
	m_butInsertEquip->SetName(wxT("m_butInsertEquip"));
	item6->Add(m_butInsertEquip, 0, +wxALIGN_CENTER|wxALL, 5);

	m_butDeleteEquip = new wxButton(parent, ID_BUTTON_DELETE_EQUIP,
		wxT("Delete Equipment"), wxDefaultPosition, wxDefaultSize, 0);
	m_butDeleteEquip->SetName(wxT("m_butDeleteEquip"));
	item6->Add(m_butDeleteEquip, 0, +wxALIGN_CENTER|wxALL, 5);

	m_butOptions = new wxButton(parent, ID_BUTTON_OPTIONS,
		wxT("Options ..."), wxDefaultPosition, wxDefaultSize, 0);
	m_butOptions->SetName(wxT("m_butOptions"));
	item6->Add(m_butOptions, 0, +wxALIGN_CENTER|wxALL, 5);

	item0->Add(item6, 0, +wxALIGN_CENTER|wxALL, 5);

	wxStaticLine *item12 = new wxStaticLine(parent, ID_LINE,
		wxDefaultPosition, wxSize(20,-1), wxLI_HORIZONTAL);
	item0->Add(item12, 0, +wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5);

	wxBoxSizer *item13 = new wxBoxSizer(wxHORIZONTAL);

	wxButton *item14 = new wxButton(parent, wxID_OK,
		wxT("OK"), wxDefaultPosition, wxDefaultSize, 0);
	item13->Add(item14, 0, +wxALIGN_CENTER|wxALL, 5);

	wxButton *item15 = new wxButton(parent, wxID_CANCEL,
		wxT("Cancel"), wxDefaultPosition, wxDefaultSize, 0);
	item13->Add(item15, 0, +wxALIGN_CENTER|wxALL, 5);

	item0->Add(item13, 0, +wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5);

	if (set_sizer)
	{
		parent->SetSizer(item0);
		if (call_fit)
			item0->SetSizeHints(parent);
	}

	return item0;
}
