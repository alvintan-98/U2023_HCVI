#ifndef _CSC_OIC_SITES_DIALOG_H

#include <map>
#include <vector>
#include <wx/wx.h>
#include <wx/dialog.h>
#include <wx/radiobut.h>
#include "CSCOICHelper.h"
#include <sys/types.h>
#include <stdlib.h>

namespace CSC {
namespace OIC {

class OICStaticText;

class SitesDialog : public wxDialog
{
 enum{
	 ID_ALL_SITES = 10000,
	 ID_TESTHEAD_0,
	 ID_TESTHEAD_LAST = ID_TESTHEAD_0 + 2,
	 ID_0,
	 ID_LAST = ID_0 + 256,
	 ID_LINE,
 };

public:
	SitesDialog(wxWindow *parent, unsigned int siteNumber);
	virtual ~SitesDialog() {};

	unsigned int GetSiteNumber();
	EVXAStatus GetStatus(){ return m_status; }

private:
	SitesDialog(const SitesDialog& source);
	SitesDialog& operator=(const SitesDialog& source);

	void onOK(wxCommandEvent& event);
	void onSiteCheckClick(wxCommandEvent& event);
	void onTesthCheckClick(wxCommandEvent& event);
	void onAllSitesCheckClick(wxCommandEvent& event);

	void CheckAll(bool bCheck);

	void UpdateAllSitesChkb();

	wxSizer *SetControls_Utl( wxWindow *parent, bool call_fit = TRUE, bool set_sizer = TRUE );
	void SelectSite(unsigned int siteNumber);

	std::vector< std::map<unsigned int,Helper::SiteState> >m_thSiteStatus;
	std::vector<std::map<unsigned int, OICStaticText*> >m_sites;

	std::map<wxWindowID, wxCheckBox*> m_thChkBox;
	unsigned int m_siteNumber;
	EVXAStatus m_status;

	DECLARE_EVENT_TABLE()
};

} // namespace OIC
} // namespace CSC

#define  _CSC_OIC_SITES_DIALOG_H
#endif //_CSC_OIC_SITES_DIALOG_H
