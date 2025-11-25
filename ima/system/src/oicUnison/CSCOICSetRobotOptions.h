#ifndef __CSCOICSetRobotOptions_H__
#define __CSCOICSetRobotOptions_H__

#include <wx/wx.h>
#include <list>

class wxGrid;

namespace CSC {
namespace OIC {

typedef std::list< std::pair< wxString, wxString > > RobOptions;

class CSCOICSetRobotOptions: public wxDialog
{
public:
	CSCOICSetRobotOptions(wxWindow *parent);

	RobOptions* getOptions();
	void setOptions(RobOptions* pOptions);

private:
	DECLARE_EVENT_TABLE()

	wxSizer* SetupDlg(wxWindow *parent, bool call_fit = TRUE,
		bool set_sizer = TRUE);

	void OnUpdateUI(wxUpdateUIEvent& event);
	void onSize(wxSizeEvent& event);
	void OnAddOpt(wxCommandEvent &event);
	void OnRemoveOpt(wxCommandEvent &event);
	void OnModifyOpt(wxCommandEvent &event);

	void OnOk(wxCommandEvent &event);
	void OnCancel(wxCommandEvent &event);

	enum {
		ID_BUTTON_ADD_OPT = wxID_HIGHEST + 3000,
		ID_BUTTON_REMOVE_OPT,
		ID_BUTTON_MODIFY_OPT,
		ID_GRID_OPTIONS
	};

	wxGrid* m_opt;
	wxButton* m_butAdd;
	wxButton* m_butRemove;
	wxButton* m_butModify;
};

} // namespace OIC
} // namespace CSC

#endif
