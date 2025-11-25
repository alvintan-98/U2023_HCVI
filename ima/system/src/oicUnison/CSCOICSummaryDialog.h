#ifndef _CSC_OIC_SUMMARY_DIALOG_H_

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

class SummaryDialog : public wxDialog
{
public:
	SummaryDialog(wxWindow *parent);
	virtual ~SummaryDialog() {};

	EVXAStatus GetStatus(){ return m_status; }

private:
	SummaryDialog(const SummaryDialog& source);
	SummaryDialog& operator=(const SummaryDialog& source);

	void onSite(wxCommandEvent& event);
	void onBrowse(wxCommandEvent& event);
	void onPrint(wxCommandEvent& event);
	void onOK(wxCommandEvent& event);
	void onAllSites(wxCommandEvent& event);
	void onSelectedSites(wxCommandEvent& event);

	void onSiteCheckClick(wxCommandEvent& event);
	void onTesthCheckClick(wxCommandEvent& event);
	void onAllSitesCheckClick(wxCommandEvent& event);
	void UpdateAllSitesChkb();

	void HandleErrorStatus(EVXAStatus status, std::string error);

	wxSizer *SetControls2( wxWindow *parent, bool call_fit= TRUE, bool set_sizer = TRUE);
	wxSizer *SetSitesControls( wxWindow *parent, bool call_fit = TRUE, bool set_sizer = TRUE );

	std::vector< std::map<unsigned int,Helper::SiteState> >m_thSiteStatus;
	std::map<wxWindowID, wxCheckBox*> m_thCheck;
	std::vector<std::map<unsigned int, wxCheckBox*> >m_sites;

	wxPanel *pSitesPanel;
	wxBoxSizer *item0;
	wxRadioButton *m_rdAll;
	EVXAStatus m_status;

	enum {
		IdSummary = wxID_HIGHEST + 10000,
		IdRadioButtonAll,
		IdRadioButtonSelected,
		IdPanel,
		IdSummaryAllSites,
		IdSummaryFile,
		IdSummaryBrowse,
		IdSummaryPrint,
		IdSummaryPrinterLabel,
		IdSummaryPrinter,
		IdSummarySite,  // Must be last!!!
	};
	enum{
		ID_CHECKBOX_ALL_SITES = 10000,
		ID_CHECKBOX_TESTHEAD_0,
		ID_CHECKBOX_TESTHEAD_LAST = ID_CHECKBOX_TESTHEAD_0 + 2,
		ID_CHECKBOX_0,
		ID_CHECKBOX_LAST = ID_CHECKBOX_0 + 256,
		ID_LINE
	};


	DECLARE_EVENT_TABLE()
};

} // namespace OIC
} // namespace CSC

#define  _CSC_OIC_SUMMARY_DIALOG_H_
#endif //_CSC_OIC_SUMMARY_DIALOG_H_
