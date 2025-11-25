#include <sstream>
#include "CSCOICSummaryDialog.h"
#include "CSCOICApp.h"
#include "CSCOICControl.h"
#include "system/include/API/CSCRemoteTypes.h"
#include "CSCOICDefs.h"
#include <string>
#include "CSCOICFrame.h"
#include "CSCOICIO.h"
#include "CSCOICSiteStatus.h"
#include "system/include/cscDatalog/CSCDatalogParametricTestRecord.h"
#include "CSCOICXMLUtils.h"
#include <xercesc/util/PlatformUtils.hpp>
#include <xercesc/util/XMLString.hpp>
#include "CSCOICTesterObjects.h"
#include <wx/filename.h>
#include <wx/statline.h>
#if defined(_MSC_VER)
#include <wx/msw/winundef.h>
#endif

using namespace CSC::OIC;

BEGIN_EVENT_TABLE(SummaryDialog, wxDialog)
	EVT_BUTTON(IdSummaryBrowse, SummaryDialog::onBrowse)
	EVT_CHECKBOX(IdSummaryPrint, SummaryDialog::onPrint)
	EVT_BUTTON(wxID_OK, SummaryDialog::onOK)
	EVT_RADIOBUTTON(IdRadioButtonAll, SummaryDialog::onAllSites)
	EVT_RADIOBUTTON(IdRadioButtonSelected, SummaryDialog::onSelectedSites)

	EVT_CHECKBOX( ID_CHECKBOX_ALL_SITES, SummaryDialog::onAllSitesCheckClick)
	EVT_COMMAND_RANGE(ID_CHECKBOX_TESTHEAD_0, ID_CHECKBOX_TESTHEAD_LAST,
					  wxEVT_COMMAND_CHECKBOX_CLICKED, SummaryDialog::onTesthCheckClick)

	EVT_COMMAND_RANGE(ID_CHECKBOX_0, ID_CHECKBOX_LAST,
					  wxEVT_COMMAND_CHECKBOX_CLICKED, SummaryDialog::onSiteCheckClick)

END_EVENT_TABLE()

SummaryDialog::SummaryDialog(wxWindow *parent)
  : wxDialog(parent, -1, "Generate Summary", wxDefaultPosition)
{
	wxBusyCursor busy;

	std::map<unsigned int,Helper::SiteState>siteStatus;
	m_status = Helper::GetEnbDisSites( m_thSiteStatus,siteStatus, false);

	SetControls2(this, true, true);
}

void SummaryDialog::onBrowse(wxCommandEvent& event)
{
	wxFileDialog dialog(Frame::getInstance(), "Summary Output File", "", "",
	  "Summary Files (*.sum)|*.sum|All File (*)|*", wxSAVE);
	if (dialog.ShowModal() == wxID_OK) {
		wxFileName fileName(dialog.GetPath());
		if (XML::trim(fileName.GetName().c_str()).empty() == false) {
			fileName.SetName(XML::trim(fileName.GetName().c_str()).c_str());
			fileName.SetExt("sum");
			if (::wxFileExists(fileName.GetFullPath()) == true) {
				wxString msg("File '");;
				msg += fileName.GetFullPath();
				msg += "' already exists, do you really want to overwrite it?";
				if (wxMessageBox(msg, "Confirm", wxYES_NO) == wxNO) {
					return;
				}
			}
			wxTextCtrl *t = dynamic_cast<wxTextCtrl*>(FindWindow(
			  IdSummaryFile));
			t->SetValue(fileName.GetFullPath());
			t->SetInsertionPointEnd();
		}
	}
}

void SummaryDialog::onPrint(wxCommandEvent& event)
{
	FindWindow(IdSummaryPrinterLabel)->Enable(event.IsChecked());
	FindWindow(IdSummaryPrinter)->Enable(event.IsChecked());
}

void SummaryDialog::onOK(wxCommandEvent& event)
{
	wxBusyCursor busy;
	bool print = dynamic_cast<wxCheckBox*>(FindWindow(IdSummaryPrint))->
				 GetValue();
	bool remove = false;
	std::string file = XML::trim(dynamic_cast<wxTextCtrl*>(FindWindow(
																	 IdSummaryFile))->GetValue().c_str());
	if (file.empty() == true && print == true) {
		file = "/tmp/";
		file += Helper::getDefaultFileSpec(
										  Control::getInstance()->getJobName(),
										  Control::getInstance()->getLotId());
		file += ".sum";
		remove = true;
	}
	std::vector<unsigned int>siteNumbers;

	bool bAllSites = m_rdAll->GetValue();
	if (bAllSites) {
		int iThdNum=0;
		std::vector< std::map<unsigned int,Helper::SiteState> >::const_iterator cvIt;
		for ( cvIt = m_thSiteStatus.begin(); cvIt != m_thSiteStatus.end(); ++cvIt, ++iThdNum ) {
			std::map<unsigned int,Helper::SiteState>::const_iterator cmIt;
			for (cmIt = cvIt->begin(); cmIt != cvIt->end(); ++cmIt) {
				siteNumbers.push_back(cmIt->first);
			}
		}

	} else {
		int iThdNum=0;
		std::vector<std::map<unsigned int,wxCheckBox*> >::const_iterator vIt;
		for ( vIt = m_sites.begin(); vIt != m_sites.end(); ++vIt, ++iThdNum ) {
			std::map<unsigned int,wxCheckBox*>::const_iterator pos;
			for (pos = vIt->begin(); pos != vIt->end(); ++pos) {
				if (pos->second->IsChecked() == true ) {

					siteNumbers.push_back(pos->first);

				}
			}
		}

	}
	if (siteNumbers.size() == 0) {
		::wxMessageBox("No sites selected.", errorString,
					   +wxICON_ERROR|wxOK, Frame::getInstance());
		return;
	}

	std::vector<EVX_PROGRAM_STATE> states1 = {EVX_SUMMARY_COMPLETE, MAX_EVX_PROGRAM_STATE};
	SNWaitObject::GetInstance().setupProgramNotification(states1);
	EVXAStatus status = TesterObjects::getProgram()->outputFinalSummary(EVXA::NO_WAIT);

	if (status != EVXA::OK) {
		HandleErrorStatus(status, TesterObjects::getProgram()->getStatusBuffer());
	}
	SNWaitObject::GetInstance().waitForNotification();
	EndModal(wxID_OK);

	event.Skip();
}


wxSizer *SummaryDialog::SetControls2( wxWindow *parent, bool call_fit, bool set_sizer )
{
	item0 = new wxBoxSizer( wxVERTICAL );

	m_rdAll = new wxRadioButton( parent, IdRadioButtonAll, wxT("All Sites"), wxDefaultPosition, wxDefaultSize, wxRB_GROUP );
	item0->Add( m_rdAll, 0, wxALIGN_CENTER_VERTICAL, 5 );

	wxRadioButton *item2 = new wxRadioButton( parent, IdRadioButtonSelected, wxT("Selected Sites"), wxDefaultPosition, wxDefaultSize, 0 );
	item0->Add( item2, 0, wxALIGN_CENTER_VERTICAL, 5 );
	m_rdAll->SetValue(true);

	pSitesPanel = new wxPanel( parent, IdPanel, wxDefaultPosition, wxSize(200,160), 0 );
	item0->Add(pSitesPanel,  0, +wxGROW | wxALIGN_CENTER_VERTICAL, 5 );

	SetSitesControls(pSitesPanel);
	pSitesPanel->SetMinSize(wxSize(0,0));
	pSitesPanel->Show(false);


	wxStaticBox *item5 = new wxStaticBox( parent, -1, wxT("Summary File") );
	wxStaticBoxSizer *item4 = new wxStaticBoxSizer( item5, wxVERTICAL );

	wxBoxSizer *item6 = new wxBoxSizer( wxHORIZONTAL );

	wxTextCtrl *item7 = new wxTextCtrl( parent, IdSummaryFile, wxT(""), wxDefaultPosition, wxSize(150,-1), 0 );
	item6->Add( item7, 0, wxGROW, 5 );

	item6->Add( 5, 0, 0, wxALIGN_CENTER, 5 );

	wxButton *item8 = new wxButton( parent, IdSummaryBrowse, wxT("Browse..."), wxDefaultPosition, wxDefaultSize, 0 );
	item6->Add( item8, 0, wxALIGN_CENTER, 5 );

	item4->Add( item6, 0, wxGROW, 5 );

	item0->Add( item4, 0, wxGROW, 5 );

	wxStaticBox *item10 = new wxStaticBox( parent, -1, wxT("Print") );
	wxStaticBoxSizer *item9 = new wxStaticBoxSizer( item10, wxVERTICAL );

	wxBoxSizer *item11 = new wxBoxSizer( wxHORIZONTAL );

	wxCheckBox *item12 = new wxCheckBox( parent, IdSummaryPrint, wxT(""), wxDefaultPosition, wxDefaultSize, 0 );
	item11->Add( item12, 0, wxALIGN_CENTER, 5 );

	wxStaticText *item13 = new wxStaticText( parent, IdSummaryPrinterLabel, wxT("Printer:"), wxDefaultPosition, wxDefaultSize, 0 );
	item11->Add( item13, 0, wxALIGN_CENTER, 5 );

	wxChoice *item14 = new wxChoice( parent, IdSummaryPrinter, wxDefaultPosition, wxDefaultSize, 0, 0 );
	/////////////////////////////////////////////////////////
	// EVXA problem: printing files
	/////////////////////////////////////////////////////////
	std::vector<std::string>printers;

	if (printers.size() > 0) {
		item14->SetSelection(0);
	} else {
		FindWindow(IdSummaryPrint)->Enable(false);
	}
	item11->Add(5, 0);

	item11->Add( item14, 0, wxALIGN_CENTER, 5 );

	item9->Add( item11, 0, +wxGROW|wxALIGN_CENTER_VERTICAL, 5 );

	item0->Add( item9, 0, +wxGROW|wxALIGN_CENTER_VERTICAL, 5 );

	FindWindow(IdSummaryPrinterLabel)->Enable(false);
	FindWindow(IdSummaryPrinter)->Enable(false);


	wxStaticLine *item15 = new wxStaticLine( parent, -1, wxDefaultPosition, wxDefaultSize, wxLI_HORIZONTAL );
	item0->Add( item15, 0, +wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

	item0->Add(CreateButtonSizer(+wxOK|wxCANCEL), 0, +wxCENTER|wxALL, 10);

	if (set_sizer)
	{
		parent->SetSizer( item0 );
		if (call_fit)
			item0->SetSizeHints( parent );
	}


	parent->Layout();
	wxSize sizerSize = item0->GetMinSize();
	parent->SetClientSize(sizerSize);

	parent->Center();

	return item0;

}

wxSizer *SummaryDialog::SetSitesControls( wxWindow *parent, bool call_fit, bool set_sizer )
{
	wxStaticBox *item3_1 = new wxStaticBox(parent, -1, wxT("") );
	wxStaticBoxSizer *item0 = new wxStaticBoxSizer(item3_1, wxVERTICAL);

	wxCheckBox *item1 = new wxCheckBox( parent, ID_CHECKBOX_ALL_SITES, wxT("All Sites"), wxDefaultPosition, wxDefaultSize, 0 );
	item0->Add( item1, 0, wxALIGN_CENTER_VERTICAL/*|wxALL*/, 5 );
	m_thCheck[ID_CHECKBOX_ALL_SITES] = item1;
	bool bCheckAll = true;

	wxCheckBox *itemMaxChB = new wxCheckBox( parent, -1, "256", wxDefaultPosition, wxDefaultSize, 0 );
	wxSize szMax = itemMaxChB->GetSize();
	delete itemMaxChB;

	wxCheckBox *testheadChkb;

	std::vector< std::map<unsigned int,Helper::SiteState> >::const_iterator it;
	int iThdNum;
	for(it = m_thSiteStatus.begin(), iThdNum=0; it != m_thSiteStatus.end(); ++it, ++iThdNum){

		wxBoxSizer *item2 = new wxBoxSizer( wxVERTICAL );
		wxBoxSizer *item3 = new wxBoxSizer( wxHORIZONTAL );

		bool bCheck = true;
		wxCheckBox *item4 = new wxCheckBox( parent, ID_CHECKBOX_TESTHEAD_0 + iThdNum,
											wxT("Module ") + wxString::Format("%d", iThdNum) ,
			wxDefaultPosition, wxDefaultSize, 0 );

		if ( !Helper::isIMA) {
			testheadChkb = item4;
			item3->Add( item4, 0, wxALIGN_CENTER_HORIZONTAL, 0 );
		} else {
			item3->Add( item4, 0, wxALIGN_CENTER_HORIZONTAL/*|wxALL*/, 5 );
		}

		m_thCheck[ID_CHECKBOX_TESTHEAD_0 + iThdNum] = item4;

		 int iCount = it->size();
		 int iGridSize = iCount >= 20 ? 20 : iCount;

		wxGridSizer *item5 = new wxGridSizer( iGridSize, 0, 0 );

		std::map<unsigned int,wxCheckBox*> thMap;
		for (std::map<unsigned int,Helper::SiteState>::const_iterator pos = it->begin(); pos != it->end(); ++pos) {
			std::ostringstream os;
			os << pos->first;

			int iSite  = pos->first;
			wxWindowID id_check = ID_CHECKBOX_0 + iSite;
			wxCheckBox *item7 = new wxCheckBox( parent, id_check, os.str().c_str(),
												wxDefaultPosition, /*wxDefaultSize*/szMax, 0 );
			id_check++;
			item5->Add( item7, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 0 );//2 );

			bool bEn = pos->second==Helper::Selected;
			item7->SetValue(bEn);
			thMap[pos->first] = item7;
			bCheck = bCheck && bEn;
		}
		item4->SetValue(bCheck);
		bCheckAll = bCheckAll && bCheck;

		m_sites.push_back(thMap);
		if ( !Helper::isIMA) {
			item3->Add( item5, 0, +wxGROW|wxALIGN_CENTER_VERTICAL|wxLEFT|wxRIGHT|wxBOTTOM, 5 );

			item2->Add( item3, 0, wxALIGN_CENTER, 5 );

			item0->Add( item2, 0, +wxALIGN_CENTER|wxLEFT|wxRIGHT|wxBOTTOM, 5 );
		} else {
			item3->Add( item5, 0, +wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

			item2->Add( item3, 0, wxALIGN_CENTER/*|wxALL*/, 5 );

			item0->Add( item2, 0, +wxALIGN_CENTER|wxALL, 5 );
		}
	}

	if ( !Helper::isIMA) {
		testheadChkb->Hide();
		testheadChkb->SetMinSize(wxSize(0,0));
		testheadChkb->SetSize(wxSize(0,0));
	}

	item1->SetValue(bCheckAll);


	if (set_sizer)
	{
		parent->SetSizer( item0 );
		if (call_fit)
			item0->SetSizeHints( parent );
	}

	return item0;
}

void SummaryDialog::onAllSites(wxCommandEvent& event)
{
	pSitesPanel->SetMinSize(wxSize(0,0));
	pSitesPanel->Show(false);
	Layout();
	wxSize sizerSize = item0->GetMinSize();
	SetMinSize(sizerSize);
	SetClientSize(sizerSize);
}

void SummaryDialog::onSelectedSites(wxCommandEvent& event)
{
	pSitesPanel->Show(true);
	wxSize sizePanel = pSitesPanel->GetSize();
	pSitesPanel->SetMinSize(sizePanel);
	Layout();


	wxSize sizerSize = item0->GetMinSize();
	SetMinSize(sizerSize);
	SetClientSize(sizerSize);
}

void SummaryDialog::onSiteCheckClick(wxCommandEvent& event)
{
	unsigned int iSite = event.GetId() - ID_CHECKBOX_0;
	int iThdNum=0;
	bool bFindTh = false;
	for( std::vector<std::map<unsigned int,wxCheckBox*> >::const_iterator vIt = m_sites.begin();
		 vIt != m_sites.end() ; ++vIt, ++iThdNum ){
		for (std::map<unsigned int,wxCheckBox*>::const_iterator pos =vIt->begin(); pos != vIt->end(); ++pos) {
			if( pos->first == iSite){
				bFindTh = true;
				break;
			}
		}
		if( bFindTh == true) break;
	}

	bool bCheck = true;
	for (std::map<unsigned int,wxCheckBox*>::const_iterator pos =m_sites[iThdNum].begin(); pos != m_sites[iThdNum].end(); ++pos) {
		bCheck = bCheck && (pos->second)->IsChecked();
		if(bCheck == false)
		 break;
	}
	wxWindowID Id = ID_CHECKBOX_TESTHEAD_0 +  iThdNum;
	m_thCheck[Id]->SetValue(bCheck);

	UpdateAllSitesChkb();
}

void SummaryDialog::onTesthCheckClick(wxCommandEvent& event)
{
	wxWindowID Id = event.GetId() ;
	int ind = Id - ID_CHECKBOX_TESTHEAD_0;
	bool bCheck = m_thCheck[Id]->IsChecked();
	for (std::map<unsigned int,wxCheckBox*>::const_iterator pos =m_sites[ind].begin(); pos != m_sites[ind].end(); ++pos) {
			pos->second->SetValue(bCheck);
		}

	UpdateAllSitesChkb();
}

void SummaryDialog::UpdateAllSitesChkb()
{
	bool bCheck = true;
	for(unsigned int i = 0; i < m_sites.size() && bCheck; ++i) {
		wxWindowID id_ = ID_CHECKBOX_TESTHEAD_0 +i;
		bCheck = bCheck &&  m_thCheck[id_]->IsChecked();
	}

	m_thCheck[ID_CHECKBOX_ALL_SITES]->SetValue(bCheck);
}

void SummaryDialog::onAllSitesCheckClick(wxCommandEvent& event)
{
	bool bCheck = m_thCheck[ID_CHECKBOX_ALL_SITES]->IsChecked();

	int iThdNum=0;
	for( std::vector<std::map<unsigned int,wxCheckBox*> >::const_iterator vIt = m_sites.begin(); vIt != m_sites.end(); ++vIt, ++iThdNum ){
		m_thCheck[ID_CHECKBOX_TESTHEAD_0 + iThdNum]->SetValue(bCheck);
		for (std::map<unsigned int,wxCheckBox*>::const_iterator pos =vIt->begin(); pos != vIt->end(); ++pos) {
			pos->second->SetValue(bCheck);
		}
	}
}

void SummaryDialog::HandleErrorStatus(EVXAStatus status, std::string error)
{

	if (status == EVXA::DMD_RI_CONNECTION_LOST ||
		status == EVXA::DMD_RI_SOCKET_ERROR )
		EndModal(wxID_CANCEL);
	else
		if (status == EVXA::DMD_RI_TEST_EXECUTIVE_ERROR  )
		::wxMessageBox(error.c_str(), errorString, +wxICON_ERROR|wxOK, Frame::getInstance());
	else
		if ( status == EVXA::DMD_RI_UNKNOWN_ERROR  )
		Frame::getInstance()->fatalError(error);
}

