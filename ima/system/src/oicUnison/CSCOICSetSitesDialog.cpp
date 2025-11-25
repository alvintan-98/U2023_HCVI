#include <sstream>
#include "CSCOICSetSitesDialog.h"
#include "CSCOICStaticText.h"
#include "CSCOICDefs.h"
#include <string>
#include <wx/statline.h>

using namespace CSC::OIC;

BEGIN_EVENT_TABLE(SetSitesDialog, wxDialog)
	EVT_BUTTON(wxID_APPLY, SetSitesDialog::onApply)
	EVT_CHECKBOX( ID_CHECKBOX_ALL_SITES, SetSitesDialog::onAllSitesCheckClick)
	EVT_COMMAND_RANGE(ID_CHECKBOX_TESTHEAD_0, ID_CHECKBOX_TESTHEAD_LAST,
					  wxEVT_COMMAND_CHECKBOX_CLICKED, SetSitesDialog::onTesthCheckClick)

	EVT_COMMAND_RANGE(ID_CHECKBOX_0, ID_CHECKBOX_LAST,
					  wxEVT_COMMAND_CHECKBOX_CLICKED, SetSitesDialog::onSiteCheckClick)

END_EVENT_TABLE()

SetSitesDialog::SetSitesDialog(wxWindow *parent)
  : wxDialog(parent, -1, "Set Sites", wxDefaultPosition)
{
	wxBusyCursor busy;

	std::map<unsigned int,Helper::SiteState> siteStatus;
	m_status = Helper::GetEnbDisSites( m_thSiteStatus,siteStatus, false);

	wxSizer *dialogSizer = NULL;

	if (Helper::type == TestExecUtl ) {
		dialogSizer = SetControls_Utl(this);
	}

	Layout();
	wxSize sizerSize = dialogSizer->GetMinSize();
	SetClientSize(sizerSize);
	Center();

	DisableUnloadedSites();
}

void SetSitesDialog::onApply(wxCommandEvent& event)
{
	wxBusyCursor busy;

	std::vector<unsigned int>enabledSites;
	std::vector<unsigned int>disabledSites;
	int iThdNum=0;
	for ( std::vector<std::map<unsigned int,OICStaticText*> >::const_iterator vIt =
		  m_sites.begin(); vIt != m_sites.end(); ++vIt, ++iThdNum ) {
		for (std::map<unsigned int,OICStaticText*>::const_iterator pos =
			 vIt->begin(); pos != vIt->end(); ++pos) {
			if (pos->second->IsChecked() == true &&
				m_thSiteStatus[iThdNum][pos->first] == Helper::Disabled) {
				enabledSites.push_back(pos->first);
			} else if (pos->second->IsChecked() == false &&
					   m_thSiteStatus[iThdNum][pos->first] == Helper::Selected) {
				disabledSites.push_back(pos->first);
			}
		}
	}
	EVXAStatus status;
	std::string error;
	if (enabledSites.size() > 0) {

		status = Helper::enableSites(enabledSites, error);
		if (status != EVXA::OK) {
			Helper::HandleDialogErrorStatus(this, status, error );
		}
	}
	if (disabledSites.size() > 0) {

		status = Helper::disableSites(disabledSites, error);
		if (status != EVXA::OK) {
			Helper::HandleDialogErrorStatus(this, status, error );
		}
	}
	EndModal(wxID_OK);

}

wxSizer *SetSitesDialog::SetControls_Utl( wxWindow *parent, bool call_fit, bool set_sizer )
{
	wxBoxSizer *item0 = new wxBoxSizer( wxVERTICAL );
	wxCheckBox *item1 = new wxCheckBox( parent, ID_CHECKBOX_ALL_SITES, wxT("All Sites"), wxDefaultPosition, wxDefaultSize, 0 );

	item0->Add( item1, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 5 );

	m_thCheck[ID_CHECKBOX_ALL_SITES] = item1;
	bool bCheckAll = true;

	std::vector< std::map<unsigned int,Helper::SiteState> >::const_iterator it;
	int iThdNum;
	for (it = m_thSiteStatus.begin(), iThdNum=0; it != m_thSiteStatus.end(); ++it, ++iThdNum) {

		wxBoxSizer *item3 = new wxBoxSizer( wxHORIZONTAL );

		bool bCheck = true;
		int iCount = it->size();
		int iGridSize = iCount >= 20 ? 20 : iCount;

		wxGridSizer *item5 = new wxGridSizer( iGridSize, 0, 0 );

		std::map<unsigned int,OICStaticText*> thMap;
		for (std::map<unsigned int,Helper::SiteState>::const_iterator pos = it->begin(); pos != it->end(); ++pos) {
			std::ostringstream os;
			os << pos->first;

			int iSite  = pos->first;
			wxWindowID id_check = ID_CHECKBOX_0 + iSite;
			OICStaticText *item7 = new OICStaticText( parent, id_check, os.str().c_str(),
													  wxDefaultPosition, wxDefaultSize, 0 );
			id_check++;
			item5->Add( item7, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 2 );

			bool bEn = pos->second==Helper::Selected;
			item7->SetValue(bEn);
			thMap[pos->first] = item7;
			bCheck = bCheck && bEn;
		}
		bCheckAll = bCheckAll && bCheck;

		m_sites.push_back(thMap);

		item3->Add( item5, 0, +wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, 5 );
		item0->Add( item3, 0, +wxALIGN_CENTER|wxLEFT|wxRIGHT|wxBOTTOM, 5 );
	}


	item1->SetValue(bCheckAll);

	wxStaticLine *item9 = new wxStaticLine( parent, ID_LINE, wxDefaultPosition, wxSize(20,-1), wxLI_HORIZONTAL );
	item0->Add( item9, 0, +wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

	wxBoxSizer *item10 = new wxBoxSizer( wxHORIZONTAL );

	wxButton *item11 = new wxButton( parent, wxID_APPLY, wxT("Apply"), wxDefaultPosition, wxDefaultSize, 0 );
	item10->Add( item11, 0, +wxALIGN_CENTER|wxALL, 5 );

	wxButton *item12 = new wxButton( parent, wxID_CANCEL, wxT("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
	item10->Add( item12, 0, +wxALIGN_CENTER|wxALL, 5 );

	item0->Add( item10, 0, +wxALIGN_CENTER|wxALL, 5 );

	if (set_sizer) {
		parent->SetSizer( item0 );
		if (call_fit)
			item0->SetSizeHints( parent );
	}

	return item0;
}


void SetSitesDialog::onSiteCheckClick(wxCommandEvent& event)
{
	if (Helper::type == TestExecUtl ) {

	int iThdNum=0;

	bool bCheck = true;
	for (std::map<unsigned int,OICStaticText*>::const_iterator pos =m_sites[iThdNum].begin();
		   pos != m_sites[iThdNum].end(); ++pos) {
		bCheck = bCheck && (pos->second)->IsChecked();
		if (bCheck == false)
			break;
	}

	m_thCheck[ID_CHECKBOX_ALL_SITES]->SetValue(bCheck);
	}
}

void SetSitesDialog::onTesthCheckClick(wxCommandEvent& event)
{
}


void SetSitesDialog::onAllSitesCheckClick(wxCommandEvent& event)
{
	bool bCheck = m_thCheck[ID_CHECKBOX_ALL_SITES]->IsChecked();

	int iThdNum=0;
	for( std::vector<std::map<unsigned int,OICStaticText*> >::const_iterator vIt = m_sites.begin(); vIt != m_sites.end(); ++vIt, ++iThdNum ){
		for (std::map<unsigned int,OICStaticText*>::const_iterator pos =vIt->begin(); pos != vIt->end(); ++pos) {
			if(pos->second->IsEnabled()) {
				pos->second->SetValue(bCheck);
			}
		}
	}
}

void SetSitesDialog::DisableUnloadedSites()
{
	std::vector<std::map<unsigned int,OICStaticText*> >::const_iterator vIt;
	std::map<unsigned int,OICStaticText*>::const_iterator pos;

	int iThdNum=0;
	for ( vIt = m_sites.begin(); vIt != m_sites.end(); ++vIt, ++iThdNum ) {
		for ( pos = vIt->begin(); pos != vIt->end(); ++pos) {

			if ( m_thSiteStatus[iThdNum][pos->first] == Helper::Unloaded)
				pos->second->Enable(false);
		}
	}
}
