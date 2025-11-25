#include "CSCOICNewLotDialog.h"
#include "CSCOICDefs.h"
#include <string>
#include "CSCOICFrame.h"
#include "CSCNumericTextCtrl.h"
#include "wx/textctrl.h"
#include "CSCOICTesterObjects.h"
#include "CSCOICHelper.h"
#include <wx/choice.h>
#include <wx/combobox.h>
#include <wx/statline.h>
#if defined(_MSC_VER)
#include <wx/msw/winundef.h>
#endif

using namespace CSC::OIC;


const char* g_szManual = "Manual";

BEGIN_EVENT_TABLE(NewLotDialog, wxDialog)
	EVT_BUTTON(wxID_APPLY, NewLotDialog::onApply)
END_EVENT_TABLE()

NewLotDialog::NewLotDialog(wxWindow *parent,
  const std::vector<NewLot::Entry*>& entries)
  : wxDialog(parent, -1, "New Lot", wxDefaultPosition),
	m_entries(entries),
	m_status(EVXA::OK)
{
	wxBusyCursor busy;
	
 // SPR 161384 Klocwork memory leak
	//wxTextCtrl *tc = new wxTextCtrl(this, -1, "");
	//wxSize textSize = tc->GetSize();
	//tc->Destroy();
	std::map<CSC::Remote::DatalogKey,std::string> datalogDefaults;
	std::map<std::string,std::string> userDefaults;

	wxBoxSizer *dialogSizer = new wxBoxSizer(wxVERTICAL);
	wxFlexGridSizer *gridSizer = new wxFlexGridSizer(3, 3);
	wxWindowID id = IdNewLot;
	for (std::vector<NewLot::Entry*>::iterator pos = m_entries.begin();
		pos != m_entries.end(); ++pos) {
		wxBoxSizer *boxSizer = new wxBoxSizer(wxVERTICAL);
		boxSizer->Add(0, 0, 1);
		boxSizer->Add(new wxStaticText(this, -1, (*pos)->getLabel().c_str(),
									   wxDefaultPosition, wxDefaultSize, wxALIGN_LEFT));
		boxSizer->Add(0, 0, 1);
		gridSizer->Add(boxSizer, 0, wxEXPAND);
		boxSizer = new wxBoxSizer(wxVERTICAL);
		boxSizer->Add(0, 0, 1);
		boxSizer->Add(new wxStaticText(this, -1, " : "));
		boxSizer->Add(0, 0, 1);
		gridSizer->Add(boxSizer, 0, wxEXPAND);

		std::string defaultValue = (*pos)->getDefaultValue();

		if (defaultValue == "%SYSTEM%"  ||  defaultValue.empty()) {

			defaultValue.clear();
			//dynamic_cast<NewLot::DatalogValue*>(*pos)->getKey();

			defaultValue = TesterObjects::getProgram()->getLotInformation((*pos)->getEvxaLotInfoType());
		}

		wxControl* pCtrl = NULL;
		switch ((*pos)->getType()) {
		case NewLot::Entry::Text:

			if ((*pos)->getLabel() == "ProberHandlerID")
			{
					pCtrl = CreateRobotFieldUnison(id);
			}
			else if ((*pos)->getValues().size() > 0) {
					wxComboBox *cb = new wxComboBox(this, id, "", wxDefaultPosition,
													wxSize(20 * GetCharWidth(), -1),
													0, 0, wxCB_DROPDOWN);

					pCtrl = static_cast<wxControl*>(cb);

					std::vector<std::string>values = (*pos)->getValues();

					for (std::vector<std::string>::const_iterator vpos =
						 values.begin(); vpos != values.end(); ++vpos) {
						cb->Append(vpos->c_str());
					}
					cb->SetValue(defaultValue.c_str());
				}

			if(pCtrl == NULL) {
				pCtrl = static_cast<wxControl*>(new wxTextCtrl(this, id, defaultValue.c_str(),
															   wxDefaultPosition,
															   wxSize(20 * GetCharWidth(), -1)));
			}
			break;
		case NewLot::Entry::Unsigned:
			pCtrl = static_cast<wxControl*>(new CSCNumericTextCtrl(this, id,
												defaultValue.c_str(), CSCNumericTextCtrl::Unsigned,
												wxDefaultPosition, wxSize(20 * GetCharWidth(), -1)));
			break;
		case NewLot::Entry::Signed:
			pCtrl = static_cast<wxControl*>(new CSCNumericTextCtrl(this, id,
													defaultValue.c_str(), CSCNumericTextCtrl::Signed,
													wxDefaultPosition, wxSize(20 * GetCharWidth(), -1)));
			break;
		case NewLot::Entry::Float:
			pCtrl = static_cast<wxControl*>(new CSCNumericTextCtrl(this, id,
												  defaultValue.c_str(), CSCNumericTextCtrl::Float,
												  wxDefaultPosition, wxSize(20 * GetCharWidth(), -1)));
			break;
		case NewLot::Entry::Choice: {
				if ((*pos)->getLabel() == "ProberHandlerID") {
					// ignore robot choice in xml /aararaty/
					pCtrl = CreateRobotFieldUnison(id);
					break;
				}

				wxChoice *choice = new wxChoice(this, id, wxDefaultPosition,
												wxDefaultSize, 0, 0);

				pCtrl = static_cast<wxControl*>(choice);

				std::vector<std::string>values = (*pos)->getValues();

				for (std::vector<std::string>::const_iterator vpos =
					 values.begin(); vpos != values.end(); ++vpos) {
					choice->Append(vpos->c_str());
				}
				if (defaultValue.empty() == false && choice->FindString(defaultValue.c_str()) >= 0) {
					choice->SetStringSelection(defaultValue.c_str());
				} else {
					choice->SetSelection(0);
				}
				break;}
		}
		wxASSERT(pCtrl);
		gridSizer->Add(pCtrl, 0, wxEXPAND);
		if((*pos)->isReadOnly())
		{
			pCtrl->Enable(false);
		}
		(*pos)->setWindowId(id++);
	}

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
	vSizer->Add(gridSizer, 0, wxEXPAND);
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

NewLotDialog::~NewLotDialog()
{
	for (std::vector<NewLot::Entry*>::iterator pos = m_entries.begin();
	  pos != m_entries.end(); ++pos) {
		delete *pos;
	}
}


wxControl* NewLotDialog::CreateRobotFieldUnison(wxWindowID id)
{
	std::vector<std::string> sarrExtIntList;

	if(EVXA::OK != TesterObjects::getProgram()->getExtInterfaceNames(sarrExtIntList)) {
		// Do anything?
	}

	wxComboBox *cb = new wxComboBox(this, id, "", wxDefaultPosition,
									wxSize(20 * GetCharWidth(), -1),
									0, 0, +wxCB_DROPDOWN | wxCB_READONLY);

//  	wxChoice *cb = new wxChoice(this, id, wxDefaultPosition,
//  													wxDefaultSize, 0, 0);

	std::string strRobotEq;
	std::string strGneralized;

	// See if "Manual" robot type is present
	bool bManualFound = false;
	int nRobotTypes = sarrExtIntList.size();
	m_mapRobotObjects.clear();

	for(int i = 0;   i < nRobotTypes;   ++i)
	{
		strRobotEq = TesterObjects::getProgram()->getRobotEquipFromObject(sarrExtIntList[i]);
		strRobotEq = sarrExtIntList[i] + " (" + strRobotEq + ")";
		m_mapRobotObjects[strRobotEq] = sarrExtIntList[i];

		if(!bManualFound  &&  0 == strcasecmp(strRobotEq.c_str(), g_szManual))
		{
			bManualFound = true;
		}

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

	return static_cast<wxControl*>(cb);
}



void NewLotDialog::onApply(wxCommandEvent& event)
{
	wxBusyCursor busy;

	std::map< CSC::Remote::DatalogKey, std::string> datalogValues;
	std::string robotType;
	m_robotType.clear();

	for (std::vector<NewLot::Entry*>::iterator pos = m_entries.begin();
		pos != m_entries.end(); ++pos) {
		std::string value;
		wxWindow *win = FindWindow((*pos)->getWindowId());
		if (dynamic_cast<wxTextCtrl*>(win) != 0) {
			value = dynamic_cast<wxTextCtrl*>(win)->GetValue().c_str();
		} else if (dynamic_cast<wxComboBox*>(win) != 0) {
			value = dynamic_cast<wxComboBox*>(win)->GetValue().c_str();
		} else if (dynamic_cast<wxChoice*>(win) != 0) {
			value = dynamic_cast<wxChoice*>(win)->GetStringSelection().
					c_str();
		}
		if (value.empty() == true && (*pos)->isOptional() == false) {
			std::string error("Value required for \"");
			error += (*pos)->getLabel();
			error += '"';
			::wxMessageBox(error.c_str(), errorString,
						   +wxICON_ERROR|wxOK, Frame::getInstance());
			return;
		}
		if((*pos)->getLabel() == "ProberHandlerID") {
			//robotType = m_mapRobotObjects[value];
			std::map<std::string, std::string>::const_iterator extIntObj = m_mapRobotObjects.find(value);
			robotType = (extIntObj == m_mapRobotObjects.end()   ?   ""  :  extIntObj->second);
			if(0 == strcasecmp(value.c_str(), g_szManual))
			{
				robotType = g_szManual;
			}
		}
		TesterObjects::getProgram()->clearStatus();
		TesterObjects::getProgram()->setLotInformation((*pos)->getEvxaLotInfoType(), value.c_str() );
	}

	if (robotType != TesterObjects::getProgram()->getActiveExtInterfaceObject())
	{
		m_status = TesterObjects::getProgram()->setActiveExtInterfaceObject(robotType);
	}

	if ( m_status != EVXA::OK )
	{
		Helper::HandleDialogErrorStatus(this, m_status,
										TesterObjects::getProgram()->getStatusBuffer());
	}
	m_robotType = robotType;

	EndModal(wxID_OK);

}

