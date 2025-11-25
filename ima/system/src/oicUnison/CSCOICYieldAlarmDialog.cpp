#include "CSCOICYieldAlarmDialog.h"
#include <wx/dialog.h>
#include "CSCOICControl.h"
#include "CSCOICHelper.h"
#include "CSCOICTesterObjects.h"
#include "info.xpm"
#include "warning.xpm"

using namespace CSC::OIC;

BEGIN_EVENT_TABLE(YieldAlarmDialog, wxDialog)
	EVT_BUTTON(IdClear, YieldAlarmDialog::onClear)
	EVT_BUTTON(IdClearRearm, YieldAlarmDialog::onClear)
	EVT_BUTTON(IdStop, YieldAlarmDialog::onStop)
	EVT_BUTTON(wxID_OK, YieldAlarmDialog::onOK)
END_EVENT_TABLE()

YieldAlarmDialog::YieldAlarmDialog(wxWindow *parent, Type type,
  const wxString& message)
  : wxDialog(parent, -1, type == SystemAlarm ? "System Alarm" :
	  "Equipment Alarm", wxDefaultPosition, wxDefaultSize, wxCAPTION)
{
	if (message.StartsWith("1)", 0) == true) {
		SetTitle(GetTitle() + "s");
	}
	wxBoxSizer *hSizer = new wxBoxSizer(wxHORIZONTAL);
	wxBitmap bitmap(type == SystemAlarm ? warning_xpm : info_xpm);
	hSizer->Add(new wxStaticBitmap(this, -1, bitmap), 0,
	  +wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT, 5);
	hSizer->Add(new wxStaticText(this, -1, message), 0,
	  +wxALIGN_CENTER_VERTICAL|wxALL|wxADJUST_MINSIZE, 5);

	wxBoxSizer *dialogSizer = new wxBoxSizer(wxVERTICAL);
	dialogSizer->Add(hSizer, 0, wxEXPAND);

	if (type == SystemAlarm) {
		wxBoxSizer *buttonSizer = new wxBoxSizer(wxHORIZONTAL);
		buttonSizer->Add(0, 0, 1);
		buttonSizer->Add(new wxButton(this, IdClear, "Clear"), 0,
		  +wxRIGHT|wxCENTER);
		buttonSizer->Add(10, 0);
		buttonSizer->Add(new wxButton(this, IdClearRearm, "Clear and Re-arm"),
		  0, +wxRIGHT|wxCENTER);
		buttonSizer->Add(10, 0);
		buttonSizer->Add(new wxButton(this, IdStop, "Stop"),
		  0, +wxRIGHT|wxCENTER);
		buttonSizer->Add(0, 0, 1);
		dialogSizer->Add(buttonSizer, 0, +wxCENTER|wxALL, 10);
	} else {
		dialogSizer->Add(CreateButtonSizer(wxOK), 0, +wxCENTER|wxALL, 10);
	}

	SetSizer(dialogSizer);
	Layout();
	wxSize sizerSize = dialogSizer->GetMinSize();
	SetClientSize(sizerSize);

	Center();
}

void YieldAlarmDialog::onClear(wxCommandEvent& event)
{
	if ( TesterObjects::getProgram()->clearAlarm(event.GetId() == IdClearRearm) != EVXA::OK)
		return;
}

void YieldAlarmDialog::onStop(wxCommandEvent& event)
{
	wxMessageDialog dialog(this,
	  "Are you sure you want to stop device testing?", "Confirm Stop",
	  +wxYES_NO|wxNO_DEFAULT|wxICON_QUESTION);
	if (dialog.ShowModal() == wxID_NO) {
		return;
	}
	std::string error;
	Helper::requestStop(error);
}

void YieldAlarmDialog::onOK(wxCommandEvent& event)
{
	wxCommandEvent e(EVT_CLEAR_ALARM, wxID_ANY);
	Control::getInstance()->GetEventHandler()->AddPendingEvent(e);
}
