#ifndef _CSC_OIC_SET_SITES_DIALOG_H_

#include <map>
#include <vector>
#include <wx/wx.h>
#include <wx/dialog.h>
#include <wx/checkbox.h>

#include "CSCOICHelper.h"
#include <sys/types.h>
#include <stdlib.h>

namespace CSC {
namespace OIC {

class OICStaticText;

class SetSitesDialog : public wxDialog
{
enum{
	 ID_CHECKBOX_ALL_SITES = 10000,
	 ID_CHECKBOX_TESTHEAD_0,
	 ID_CHECKBOX_TESTHEAD_LAST = ID_CHECKBOX_TESTHEAD_0 + 2,
	 ID_CHECKBOX_0,
	 ID_CHECKBOX_LAST = ID_CHECKBOX_0 + 256,
	 ID_LINE
 };

public:
	SetSitesDialog(wxWindow *parent);
	virtual ~SetSitesDialog(){};

	EVXAStatus GetStatus(){ return m_status; }

private:
	SetSitesDialog(const SetSitesDialog& source);
	SetSitesDialog& operator=(const SetSitesDialog& source);

	void onApply(wxCommandEvent& event);
	void onSiteCheckClick(wxCommandEvent& event);
	void onTesthCheckClick(wxCommandEvent& event);
	void onAllSitesCheckClick(wxCommandEvent& event);
    
	void DisableUnloadedSites();

	std::vector< std::map<unsigned int,Helper::SiteState> >m_thSiteStatus;
	std::vector<std::map<unsigned int,OICStaticText*> >m_sites;

	std::map<wxWindowID,wxCheckBox*> m_thCheck;//checkboxes for testheads
    
	wxSizer *SetControls_Utl( wxWindow *parent, bool call_fit = TRUE, bool set_sizer = TRUE );

	void HandleErrorStatus(EVXAStatus status, std::string error);

	EVXAStatus m_status;

	DECLARE_EVENT_TABLE()
};

} // namespace OIC
} // namespace CSC

#define  _CSC_OIC_SET_SITES_DIALOG_H_
#endif //_CSC_OIC_SET_SITES_DIALOG_H_
