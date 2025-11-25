#ifndef _CSC_OIC_NEW_LOT_DIALOG_H_

#include <vector>
#include <wx/wx.h>
#include <wx/dialog.h>
#include "CSCOICNewLotEntry.h"
#include "evxa/EVXA.hxx"
#include <map>

namespace CSC {
namespace OIC {

class NewLotDialog : public wxDialog
{
public:
	NewLotDialog(wxWindow *parent, const std::vector<NewLot::Entry*>&entries);
	virtual ~NewLotDialog();

	const std::string& getRobotType() const { return m_robotType; }

	EVXAStatus GetStatus() { return m_status;}

private:
	NewLotDialog(const NewLotDialog& source);
	NewLotDialog& operator=(const NewLotDialog& source);

	void onApply(wxCommandEvent& event);

	wxControl* CreateRobotFieldUnison(wxWindowID id);

	std::vector<NewLot::Entry*> m_entries;
	std::string m_robotType;
	std::map<std::string, std::string>  m_mapRobotObjects; // Used when using not Dmd Remote Interface

	EVXAStatus m_status;

	enum {
		IdNewLot = wxID_HIGHEST + 6000,
	};

	DECLARE_EVENT_TABLE()
};

} // namespace OIC
} // namespace CSC

#define  _CSC_OIC_NEW_LOT_DIALOG_H_
#endif //_CSC_OIC_NEW_LOT_DIALOG_H_
