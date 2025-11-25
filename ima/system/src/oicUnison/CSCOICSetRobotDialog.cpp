#include "CSCOICSetRobotDialog.h"
#include "CSCOICDefs.h"
#include <string>
#include "CSCOICTesterObjects.h"
#include "CSCOICHelper.h"
#include <wx/choice.h>
#include <wx/combobox.h>
#include <wx/statline.h>
#if defined(_MSC_VER)
#include <wx/msw/winundef.h>
#endif

using namespace CSC::OIC;

extern const char* g_szManual;

BEGIN_EVENT_TABLE(SetRobotDialog, wxDialog)
	EVT_BUTTON(wxID_APPLY, SetRobotDialog::onApply)
END_EVENT_TABLE()

SetRobotDialog::SetRobotDialog(wxWindow *parent)
  : wxDialog(parent, -1, "Set Robot Type", wxDefaultPosition)
{
	wxBusyCursor busy;
	wxBoxSizer *dialogSizer = new wxBoxSizer(wxVERTICAL);
	wxBoxSizer *boxSizer = new wxBoxSizer(wxHORIZONTAL);
	boxSizer->Add(3, 0);
	boxSizer->Add(new wxStaticText(this, -1, "Robot Type: "), 0, wxCENTER);

	m_cbRobots = CreateRobotFieldUnison(-1);

	boxSizer->Add(m_cbRobots, 0, wxCENTER);

	boxSizer->Add(3, 0);

	wxBoxSizer *lineSizer = new wxBoxSizer(wxHORIZONTAL);
	lineSizer->Add(new wxStaticLine(this, -1), 1, wxEXPAND);

	wxBoxSizer *buttonSizer = new wxBoxSizer(wxHORIZONTAL);
	buttonSizer->Add(0, 0, 1);
	buttonSizer->Add(new wxButton(this, wxID_APPLY, "Apply"), 0,
	  +wxRIGHT|wxCENTER);
	buttonSizer->Add(10, 0);
	buttonSizer->Add(new wxButton(this, wxID_CANCEL, "Cancel"), 0,
	  +wxRIGHT|wxCENTER);
	buttonSizer->Add(0, 0, 1);

	wxBoxSizer *vSizer = new wxBoxSizer(wxVERTICAL);
	vSizer->Add(boxSizer, 0, wxEXPAND);
	vSizer->Add(0, 10);
	vSizer->Add(lineSizer, 0, wxEXPAND);
	wxBoxSizer *hSizer = new wxBoxSizer(wxHORIZONTAL);
	hSizer->Add(10, 0);
	hSizer->Add(vSizer, 0, wxEXPAND);
	hSizer->Add(10, 0);
	dialogSizer->Add(hSizer, 0, wxEXPAND);
	dialogSizer->Add(0, 10);
	dialogSizer->Add(buttonSizer, 0, wxEXPAND);
	dialogSizer->Add(0, 10);

	SetSizer(dialogSizer);
	Layout();
	wxSize sizerSize = dialogSizer->GetMinSize();
	SetClientSize(sizerSize);

	Center();
}

void SetRobotDialog::onApply(wxCommandEvent& event)
{
	wxBusyCursor busy;
	std::string robotType = m_cbRobots->GetStringSelection().c_str();

	if (robotType != TesterObjects::getProgram()->getActiveExtInterfaceObject())
	{
		std::map<std::string, std::string>::const_iterator extIntObj = m_mapRobotObjects.find(robotType);
		robotType = (extIntObj == m_mapRobotObjects.end()   ?   ""  :  extIntObj->second);
		// Here in case of "Manual" type we are going to have robotType = "", which is desired brhavior

		m_status = TesterObjects::getProgram()->setActiveExtInterfaceObject(robotType);
	}

	if ( m_status != EVXA::OK ) {
		Helper::HandleDialogErrorStatus(this, m_status, TesterObjects::getProgram()->getStatusBuffer());
	} else {
		m_robotType = robotType;
		EndModal(wxID_OK);
	}
}


wxComboBox* SetRobotDialog::CreateRobotFieldUnison(wxWindowID id)
{
	std::vector<std::string> sarrExtIntList;

	if(EVXA::OK != TesterObjects::getProgram()->getExtInterfaceNames(sarrExtIntList)) {
		// Do anything?
	}

	wxComboBox *cb = new wxComboBox(this, id, "", wxDefaultPosition,
									wxSize(40 * GetCharWidth(), -1),
									0, 0, +wxCB_DROPDOWN | wxCB_READONLY);

//  	wxChoice *cb = new wxChoice(this, id, wxDefaultPosition,
//  													wxDefaultSize, 0, 0);

	std::string strRobotEq;
	int nRobotTypes = sarrExtIntList.size();
	m_mapRobotObjects.clear();

	// See if "Manual" robot type is present
	bool bManualFound = false;

	for(int i = 0;   i < nRobotTypes;   ++i)
	{
		strRobotEq = TesterObjects::getProgram()->getRobotEquipFromObject(sarrExtIntList[i]);

		if(!bManualFound  &&  0 == strcasecmp(strRobotEq.c_str(), g_szManual))
		{
			bManualFound = true;
		}

		strRobotEq = sarrExtIntList[i] + " (" + strRobotEq + ")";
		m_mapRobotObjects[strRobotEq] = sarrExtIntList[i];

		cb->Append(strRobotEq.c_str());
	}

	// Add "Manual" to the beginning of the list if not found
	if(!bManualFound)
	{
		cb->Insert(g_szManual, 0);
	}

	std::string currExtIntObj = TesterObjects::getProgram()->getActiveExtInterfaceObject();
	if(!currExtIntObj.empty())
	{
		strRobotEq = TesterObjects::getProgram()->getRobotEquipFromObject(currExtIntObj);
		currExtIntObj += " (" + strRobotEq + ")";
	}
	else
	{
		currExtIntObj = g_szManual;
	}
	cb->SetValue(currExtIntObj);

	return cb;
}

