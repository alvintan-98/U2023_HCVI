#include <sstream>
#include "CSCOICSitesDialog.h"
#include "CSCOICStaticText.h"
#include "CSCOICDefs.h"
#include <string>
#include <wx/statline.h>

using namespace CSC::OIC;

BEGIN_EVENT_TABLE(SitesDialog, wxDialog)
	EVT_BUTTON(wxID_OK, SitesDialog::onOK)
	EVT_CHECKBOX( ID_ALL_SITES, SitesDialog::onAllSitesCheckClick)
	EVT_COMMAND_RANGE(ID_TESTHEAD_0, ID_TESTHEAD_LAST,
					  wxEVT_COMMAND_CHECKBOX_CLICKED, SitesDialog::onTesthCheckClick)
	EVT_COMMAND_RANGE(ID_0, ID_LAST,
					  wxEVT_COMMAND_CHECKBOX_CLICKED, SitesDialog::onSiteCheckClick)
END_EVENT_TABLE()

SitesDialog::SitesDialog(wxWindow *parent, unsigned int siteNumber)
  : wxDialog(parent, -1, "Sites", wxDefaultPosition)
{
	m_siteNumber = siteNumber;

	wxBusyCursor busy;

	std::map<unsigned int,Helper::SiteState>siteStatus;
	m_status = Helper::GetEnbDisSites( m_thSiteStatus,siteStatus, false);

	wxSizer *dialogSizer = NULL;

	if (Helper::type == TestExecUtl ) {
		dialogSizer = SetControls_Utl(this);
	}


	SelectSite(siteNumber);

	Layout();
	wxSize sizerSize = dialogSizer->GetMinSize();
	SetClientSize(sizerSize);
	Center();

}


unsigned int SitesDialog::GetSiteNumber()
{
	unsigned int siteNumber = AllSites;
	bool bFind = false;

	std::map<wxWindowID, wxCheckBox*>::const_iterator mIt;
	for( mIt = m_thChkBox.begin(); mIt != m_thChkBox.end(); ++mIt)
	{
		if(mIt->second->GetValue()==true) {
			siteNumber -= mIt->first - ID_ALL_SITES;
			bFind = true;
			break;
		}
	}

	if(bFind) {
		return siteNumber;
	}

	std::vector<std::map<unsigned int, OICStaticText*> >::const_iterator vIt;
	for(vIt = m_sites.begin(); vIt != m_sites.end()&& !bFind; ++vIt)
	{
		std::map<unsigned int, OICStaticText*>::const_iterator mIt;
		for( mIt = vIt->begin(); mIt != vIt->end(); ++mIt){

			if(mIt->second->GetValue() == true) {
				siteNumber = mIt->first;
				bFind = true;
				break;
			}
		}
	}
	if(bFind) {
		return siteNumber;
	}

	return ~0U;

}

void SitesDialog::onOK(wxCommandEvent& event)
{
	event.Skip();
}


wxSizer *SitesDialog::SetControls_Utl( wxWindow *parent, bool call_fit, bool set_sizer )
{
	wxBoxSizer *item0 = new wxBoxSizer( wxVERTICAL );
	wxCheckBox *item1 = new wxCheckBox( parent, ID_ALL_SITES, wxT("All Sites"), wxDefaultPosition, wxDefaultSize);

	item0->Add( item1, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 5 );

	m_thChkBox[ID_ALL_SITES] = item1;
	bool bCheckAll = true;

	std::vector< std::map<unsigned int,Helper::SiteState> >::const_iterator it;
	int iThdNum;
	for(it = m_thSiteStatus.begin(), iThdNum=0; it != m_thSiteStatus.end(); ++it, ++iThdNum){

		wxBoxSizer *item3 = new wxBoxSizer( wxHORIZONTAL );

		bool bCheck = true;

		int iCount = it->size();
		int iGridSize = iCount >= 20 ? 20 : iCount;

		wxGridSizer *item5 = new wxGridSizer( iGridSize, 0, 0 );

		std::map<unsigned int, OICStaticText*> thMap;
		for (std::map<unsigned int,Helper::SiteState>::const_iterator pos = it->begin(); pos != it->end(); ++pos) {
			std::ostringstream os;
			os << pos->first;

			int iSite  = pos->first;
			wxWindowID id_check = ID_0 + iSite;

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

	wxButton *item11 = new wxButton( parent, wxID_OK, wxT("OK"), wxDefaultPosition, wxDefaultSize, 0 );
	item10->Add( item11, 0, +wxALIGN_CENTER|wxALL, 5 );

	wxButton *item12 = new wxButton( parent, wxID_CANCEL, wxT("Cancel"), wxDefaultPosition, wxDefaultSize, 0 );
	item10->Add( item12, 0, +wxALIGN_CENTER|wxALL, 5 );

	item0->Add( item10, 0, +wxALIGN_CENTER|wxALL, 5 );

	if (set_sizer)
	{
		parent->SetSizer( item0 );
		if (call_fit)
			item0->SetSizeHints( parent );
	}

	return item0;
}

void SitesDialog::SelectSite(unsigned int siteNumber)
{
	wxCommandEvent event;

	if( siteNumber == AllSites)
	{
		onAllSitesCheckClick(event);
	}
	else
		if(siteNumber >= AllTesthead_N_Sites && siteNumber < AllSites) {
			int iThdNum = AllTesthead_0_Sites - siteNumber;
			event.SetId(ID_TESTHEAD_0 + iThdNum);
			onTesthCheckClick(event);
		}
		else
		{
			OICStaticText* pStText = NULL;
			bool bFind = false;
			std::vector<std::map<unsigned int, OICStaticText*> >::const_iterator vIt;
			for(vIt = m_sites.begin(); vIt != m_sites.end() && !bFind; ++vIt) {
				std::map<unsigned int, OICStaticText*>::const_iterator mIt;

				for( mIt = vIt->begin(); mIt != vIt->end(); ++mIt) {
					if(mIt->first == siteNumber) {
						pStText = mIt->second;
						bFind = true;
						break;
					}
				}
			}

			if(pStText != NULL) {
				event.SetId(pStText->GetId());
				onSiteCheckClick(event);
			}
		}
}

void SitesDialog::onAllSitesCheckClick(wxCommandEvent& event)
{
	CheckAll(true);
}

void SitesDialog::onTesthCheckClick(wxCommandEvent& event)
{
	CheckAll(false);

	m_thChkBox[event.GetId()]->SetValue(true);

	wxWindowID Id = event.GetId() ;
	int ind = Id - ID_TESTHEAD_0;
	for (std::map<unsigned int,OICStaticText*>::const_iterator pos = m_sites[ind].begin(); pos != m_sites[ind].end(); ++pos) {
			pos->second->SetValue(true);
		}
}

void SitesDialog::onSiteCheckClick(wxCommandEvent& event)
{
  CheckAll(false);

  unsigned int iSite = event.GetId() - ID_0;

  bool bFindTh = false;
  for( std::vector<std::map<unsigned int,OICStaticText*> >::const_iterator vIt = m_sites.begin();
	   vIt != m_sites.end() ; ++vIt ){
	  for (std::map<unsigned int,OICStaticText*>::const_iterator pos =vIt->begin(); pos != vIt->end(); ++pos) {
		  if( pos->first == iSite){
			  pos->second->SetValue(true);
			  bFindTh = true;
			  break;
		  }
	  }
	  if( bFindTh == true) break;
  }
}

void SitesDialog::CheckAll(bool bCheck)
{
	if (Helper::type == TestExecUtl ) {

		m_thChkBox[ID_ALL_SITES]->SetValue(bCheck);
	}

	std::vector<std::map<unsigned int, OICStaticText*> >::const_iterator vIt;
	for (vIt = m_sites.begin(); vIt != m_sites.end(); ++vIt) {
		std::map<unsigned int, OICStaticText*>::const_iterator mIt;
		for ( mIt = vIt->begin(); mIt != vIt->end(); ++mIt)
			mIt->second->SetValue(bCheck);
	}
}

