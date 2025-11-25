#ifndef _CSC_OIC_SET_ROBOT_DIALOG_H_

#include <string>
#include <vector>
#include <map>
#include <wx/wx.h>
#include <wx/dialog.h>
#include <wx/choice.h>
#include "evxa/EVXA.hxx"
#include <sys/types.h>
#include <stdlib.h>

namespace CSC {
namespace OIC {

class SetRobotDialog : public wxDialog
{
public:
	SetRobotDialog(wxWindow *parent);
	virtual ~SetRobotDialog() {};

	const std::string& getRobotType() const { return m_robotType; }
/*  const std::string& getRobotGPIBAddress() const {
		return m_robotGPIBAddress;
	}
	*/
	EVXAStatus GetStatus(){ return m_status; }

private:
	// Code just copied from NewLotDialog untill we see what we really need /aararaty/
	wxComboBox* CreateRobotFieldUnison(wxWindowID id);

	SetRobotDialog(const SetRobotDialog& source);
	SetRobotDialog& operator=(const SetRobotDialog& source);

	void onApply(wxCommandEvent& event);

//  wxChoice *m_robotChoice;
	wxComboBox* m_cbRobots;
	std::string m_robotType;
	std::map<std::string, std::string>  m_mapRobotObjects; // Used when using not Dmd Remote Interface

	//std::string m_robotGPIBAddress;
	EVXAStatus m_status;

	DECLARE_EVENT_TABLE()
};

} // namespace OIC
} // namespace CSC

#define  _CSC_OIC_SET_ROBOT_DIALOG_H_
#endif //_CSC_OIC_SET_ROBOT_DIALOG_H_
