#include "CSCOICBinFrame.h"
#include "CSCOICSitesDialog.h"
#include "CSCOICDefs.h"
#include <string>

using namespace CSC;
using namespace CSC::OIC;

BEGIN_EVENT_TABLE(BinFrame, wxFrame)
	EVT_CLOSE(BinFrame::onClose)
	EVT_SIZE(BinFrame::onSize)
	EVT_TOOL(ID_SITES, BinFrame::onSites)

END_EVENT_TABLE()

BinFrame::BinFrame(wxWindow *parent, wxWindowID id, Type type,
  const wxPoint& pos, const wxSize& size, signed int style, const wxString& name)
  : wxFrame(parent, id, "", pos, size, style, name),
	m_type(type),
	m_barGraph(0),
	m_currentSiteNumber(AllSites)
{
	signed int lStyle = wxTB_FLAT | wxTB_HORIZONTAL | wxTB_TEXT | wxTB_NOICONS ;
	wxToolBar *toolBar = new wxToolBar(this, ID_SITE_TOOLBAR, wxDefaultPosition,
									   wxDefaultSize, lStyle);
	toolBar->AddTool(ID_SITES, "Sites", wxNullBitmap);
	toolBar->Realize();
	toolBar->EnableTool(ID_SITES, false);
	SetToolBar(toolBar);

	Show(false);
}

void BinFrame::initialize(const std::vector< std::map<unsigned int,Helper::SiteState> >& thSiteStatus)
{
	if (m_barGraph != 0) {
		m_barGraph->Destroy();
	}
	m_thSiteStatus = thSiteStatus;
	GetToolBar()->EnableTool(ID_SITES, true);

	BinBarGraph::Type type = m_type == HardBins ? BinBarGraph::HardBins : BinBarGraph::SoftBins;

	m_barGraph = new BinBarGraph(this, -1, type,  wxPoint(0, 0), GetClientSize());

	EVXAStatus status = m_barGraph->GetStatus();
	if(status != EVXA::OK) {
		return;
	}

	SetSite(AllSites);
}

void BinFrame::update()
{
	if(!IsShown()) {
		return;
	}
	m_barGraph->update();
}

void BinFrame::setEnabled(const std::vector<unsigned int>& siteNumbers,
  Helper::SiteState enable)
{
	for (std::vector<unsigned int>::const_iterator pos =
	  siteNumbers.begin(); pos != siteNumbers.end(); ++pos) {
		// Site status may change before fully initialized.  Skip any
		// unknown sites.
		int iTh = 0;
		std::vector< std::map<unsigned int,Helper::SiteState> >::const_iterator cvIt;
		for(cvIt = m_thSiteStatus.begin(); cvIt != m_thSiteStatus.end(); ++cvIt, ++iTh){

			if (cvIt->find(*pos) != cvIt->end()) {
				break;
			}
		}

		if(cvIt != m_thSiteStatus.end() ) {
			m_thSiteStatus[iTh][*pos] = enable;

			if (*pos == m_currentSiteNumber) {
			 EnableSite(*pos);
			}
		}
	}
}

void BinFrame::onClose(wxCloseEvent& event)
{
	if (event.CanVeto() == true) {
		Show(false);
		event.Veto();
	} else {
		Destroy();
	}
}

void BinFrame::onSize(wxSizeEvent& event)
{
	wxRect r(0, 0, GetClientSize().GetWidth(), GetClientSize().GetHeight());
	if (m_barGraph != 0) {
		m_barGraph->SetSize(r);
		m_barGraph->Layout();
	}
}

void BinFrame::onSites(wxCommandEvent& event)
{
	SitesDialog sitesDialog(this, m_currentSiteNumber);
	if (sitesDialog.ShowModal() == wxID_OK) {

		unsigned int siteNumber = sitesDialog.GetSiteNumber();
		SetSite(siteNumber);
	}
}

void BinFrame::SetSite(unsigned int siteNumber)
{
	wxString title(m_type == HardBins ? "Hard Bins" : "Soft Bins");
	title += " [ ";
	if (siteNumber == AllSites) {
		title += "All Sites";
	} else if(siteNumber >= AllTesthead_N_Sites && siteNumber < AllSites){
		title += wxString::Format("Module %d", AllTesthead_0_Sites - siteNumber );

	} else {

		title += wxString::Format("Site %u", siteNumber);
	}
	title += " ]";
	SetTitle(title);

	EnableSite(siteNumber);

	m_currentSiteNumber = siteNumber;
}

void BinFrame::EnableSite(unsigned int siteNumber)
{
	if (m_barGraph != 0) {
		m_barGraph->showSite(siteNumber);
		wxWindowList winList = m_barGraph->GetChildren();
		wxWindowListNode *node = winList.GetFirst();
		while (node) {
			bool bEnable = GetSiteState(siteNumber)==Helper::Selected;
			dynamic_cast<wxWindow*>(node->GetData())->Enable(bEnable);

			node = node->GetNext();
		}
	}
}

Helper::SiteState BinFrame::GetSiteState(unsigned int siteNumber)
{
	if( siteNumber >= AllTesthead_N_Sites && siteNumber <= AllSites )
		return Helper::Selected;

	int iTh = 0;
	std::vector< std::map<unsigned int,Helper::SiteState> >::const_iterator cvIt;
	for(cvIt = m_thSiteStatus.begin(); cvIt != m_thSiteStatus.end(); ++cvIt, ++iTh){

		std::map<unsigned int,Helper::SiteState>::const_iterator mIt=
		cvIt->find(siteNumber);
		if (mIt != cvIt->end())
			return mIt->second;
	}

	return Helper::Unloaded;
}

