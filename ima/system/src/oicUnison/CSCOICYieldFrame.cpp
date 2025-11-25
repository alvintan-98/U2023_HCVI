#include "CSCOICYieldFrame.h"
#include <string>
#include "CSCOICPercentBar.h"
#include "CSCOICSiteInformation.h"
#include "CSCOICTesterObjects.h"

#include <wx/statline.h>
#include <wx/notebook.h>

using namespace CSC;
using namespace CSC::OIC;
using namespace std;

BEGIN_EVENT_TABLE(YieldFrame, wxFrame)
	EVT_CLOSE(YieldFrame::onClose)

	EVT_COMMAND_RANGE(ID_SITE_BUTTON, ID_TOTAL_BUTTON4,
					  wxEVT_COMMAND_BUTTON_CLICKED, YieldFrame::onButtonClick)

	EVT_NOTEBOOK_PAGE_CHANGED(IdYieldNotebook, YieldFrame::onPageChanged)
END_EVENT_TABLE()

static const int vGap = 3;

YieldFrame::YieldFrame(wxWindow *parent, wxWindowID id, const wxPoint& pos,
  const wxSize& size, signed int style, const wxString& name)
  : wxFrame(parent, id, "Site Yields", pos, size, style, name)
{

	InitSort();
	Show(false);

	m_pbPageUpdated = NULL;
}

void YieldFrame::InitSort()
{
	std::map< X::ValueType, std::vector<int> > typeCol;
	std::vector<int> ints;
	ints.push_back(col_site);
	ints.push_back(col_passCount);
	ints.push_back(col_failCount);
	ints.push_back(col_totalCount);
	std::vector<int> doubles;
	doubles.push_back(col_percent1);

	typeCol[X::int_] = ints;
	typeCol[X::double_] = doubles;

	InitSortData(cols_count, col_percent1, typeCol);
}

void YieldFrame::ClearOldData()
{
	m_tabsControls.clear();
	m_brackets.clear();
	m_vpYieldBtn.clear();
	m_vpPassBtn.clear();
	m_vpFailBtn.clear();
	m_vpTotalBtn.clear();
	m_vHeaderSizer.clear();
	m_vTabPage.clear();
	m_clicksCount.clear();

	if(m_pbPageUpdated) {
		delete[] m_pbPageUpdated;
		m_pbPageUpdated = NULL;
	}
}

void YieldFrame::initializeOne()
{
	ClearOldData();

	TabControls tabs_0;
	m_tabsControls.push_back(tabs_0);

	TabControls brakets_0;
	m_brackets.push_back(brakets_0);

	wxPanel *tPage = new wxPanel(this, IdYieldAll);
	m_vTabPage.push_back(tPage);

	addAllTabControls(tPage );

	m_pbPageUpdated = new bool[1];
	m_pbPageUpdated[0] = false;
}


void YieldFrame::addAllTabControls(wxWindow *page)
{
	wxScrolledWindow *scrollWin = new wxScrolledWindow(page, -1);
	m_scrollWinAll = scrollWin;
	wxFlexGridSizer *gridSizer = new wxFlexGridSizer(12, vGap);
	gridSizer->AddGrowableCol(2);
	unsigned int pfWidth = 0;
	unsigned int totalWidth = 0;
	unsigned int stWidth = 0;


	wxClientDC dc(scrollWin);
	wxCoord w, h;
	dc.GetTextExtent("Site", &w, &h);
	stWidth = w;

	wxWindowID baseId = setBaseId(0, AllSites);
	wxString siteLabel = "All";
	bool bCalcWidth = true;
	AddControls(scrollWin, gridSizer, siteLabel, baseId, bCalcWidth, stWidth, pfWidth, totalWidth, &m_tabsControls[0], &m_brackets[0] );//NULL/*
	bCalcWidth = false;

	vector< map<unsigned int,Helper::SiteState> >::const_iterator thStatusIt;
	std::map<unsigned int,Helper::SiteState>::const_iterator pos;

	for(thStatusIt = m_thSiteStatus.begin(); thStatusIt != m_thSiteStatus.end(); ++thStatusIt) {

		for ( pos = thStatusIt->begin(); pos!= thStatusIt->end();  ++pos) {
			baseId = setBaseId(0, pos->first);
			siteLabel = wxString::Format("%u", pos->first);
			AddControls(scrollWin, gridSizer, siteLabel, baseId, bCalcWidth, stWidth, pfWidth, totalWidth, &m_tabsControls[0], &m_brackets[0]);
		}
	}

	stWidth = w + 10;

	wxButton* pBtn;
	wxBoxSizer *headerSizer = new wxBoxSizer(wxHORIZONTAL);
	m_vHeaderSizer.push_back(headerSizer);
	headerSizer->Add(new wxButton(scrollWin, ID_SITE_BUTTON, "Site", wxDefaultPosition,
	 wxSize(stWidth, -1), wxBU_LEFT));
	headerSizer->Add(pBtn = new wxButton(scrollWin, ID_YIELD_BUTTON, "Yield", wxDefaultPosition,
	  wxDefaultSize), 1, wxEXPAND);
	m_vpYieldBtn.push_back(pBtn);
	headerSizer->Add(pBtn =new wxButton(scrollWin, ID_PASS_BUTTON, "Pass", wxDefaultPosition,
	  wxSize(pfWidth, -1)));
	m_vpPassBtn.push_back(pBtn);
	headerSizer->Add(pBtn =new wxButton(scrollWin, ID_FAIL_BUTTON, "Fail", wxDefaultPosition,
	  wxSize(pfWidth, -1)));
	m_vpFailBtn.push_back(pBtn);
	headerSizer->Add(pBtn =new wxButton(scrollWin, ID_TOTAL_BUTTON, "Total", wxDefaultPosition,
	  wxSize(totalWidth, -1)));
	m_vpTotalBtn.push_back(pBtn);

	wxBoxSizer *lineSizer = new wxBoxSizer(wxHORIZONTAL);
	lineSizer->Add(new wxStaticLine(scrollWin, -1), 1, wxEXPAND);

	wxBoxSizer *vSizer = new wxBoxSizer(wxVERTICAL);
	vSizer->Add(headerSizer, 0, wxEXPAND);
	vSizer->Add(lineSizer, 0, wxEXPAND);
	vSizer->Add(0, vGap);
	vSizer->Add(gridSizer, 1, wxEXPAND);

	wxBoxSizer *pageSizer = new wxBoxSizer(wxVERTICAL);
	pageSizer->Add(0, vGap);
	wxBoxSizer *hSizer = new wxBoxSizer(wxHORIZONTAL);
	hSizer->Add(5, 0);
	hSizer->Add(vSizer, 1, wxEXPAND);
	hSizer->Add(5, 0);
	pageSizer->Add(hSizer, 1, wxEXPAND);
	scrollWin->SetSizer(pageSizer);
	scrollWin->Show(true);
	int height1 = m_tabsControls[0][0][col_percent1]->GetRect().height;
	scrollWin->SetScrollbars(0, height1 + vGap, 0, GetAllSiteCount() + 2);
	pageSizer = new wxBoxSizer(wxVERTICAL);
	pageSizer->Add(scrollWin, 1, wxEXPAND);
	page->SetSizer(pageSizer);
	page->Layout();
	page->SetAutoLayout(true);
}

void YieldFrame::AddControls(wxScrolledWindow *scrollWin, wxFlexGridSizer *gridSizer,wxString siteLabel, wxWindowID baseId, bool bCalcWidth,
							  unsigned int &stWidth, unsigned int &pfWidth, unsigned int &totalWidth, TabControls* tabControls, TabControls* vBrackets)
{
	vector<wxWindow*> brackets;

	wxSize szSiteLabel = (stWidth==0)? wxDefaultSize : wxSize(stWidth, -1);
	wxStaticText* stSiteLabel = new wxStaticText(scrollWin, baseId + IdNumber, siteLabel,
	  wxDefaultPosition, szSiteLabel , +wxST_NO_AUTORESIZE|wxALIGN_RIGHT);
	gridSizer->Add( stSiteLabel, 0, +wxALIGN_CENTER_VERTICAL|wxEXPAND);

	wxWindow* win;
	gridSizer->Add(win = new wxStaticText(scrollWin, baseId + IdColon, ": "), 0,
	  wxALIGN_CENTER_VERTICAL);
	brackets.push_back(win);

	PercentBar* percBar = new PercentBar(scrollWin, baseId + IdBar, passColor, failColor);
	gridSizer->Add( percBar, 1, wxEXPAND);

	wxClientDC dc(scrollWin);
	wxCoord w, h;
	dc.GetTextExtent("  99999", &w, &h);
	wxStaticText* stPassCount = new wxStaticText(scrollWin, baseId + IdPassCount, "0",
	  wxDefaultPosition, wxSize(w, -1), wxALIGN_RIGHT);
	gridSizer->Add( stPassCount, 0, +wxALIGN_CENTER_VERTICAL|wxALIGN_RIGHT);
	if (bCalcWidth) {
		pfWidth += w;
	}

	gridSizer->Add(win = new wxStaticText(scrollWin, baseId + IdPassLeft,
	  "  ("), 0, wxALIGN_CENTER_VERTICAL);
	if (bCalcWidth) {
		pfWidth += win->GetSize().GetWidth();
		m_wNotChng = win->GetSize().GetWidth();
	}
	brackets.push_back(win);

	dc.GetTextExtent("99.99", &w, &h);
	wxStaticText* stPassPercent = new wxStaticText(scrollWin, baseId + IdPassPercent, "0",
	  wxDefaultPosition, wxSize(w, -1), +wxST_NO_AUTORESIZE|wxALIGN_RIGHT);
	gridSizer->Add(stPassPercent, 0, +wxALIGN_CENTER_VERTICAL|wxALIGN_RIGHT);
	if (bCalcWidth) {
		pfWidth += w;
		m_wNotChng += stPassPercent->GetSize().GetWidth();;
	}

	gridSizer->Add(win = new wxStaticText(scrollWin, baseId + IdPassRight,
	  "%)"), 0, wxALIGN_CENTER_VERTICAL);
	if (bCalcWidth) {
		pfWidth += win->GetSize().GetWidth();
		m_wNotChng += win->GetSize().GetWidth();
	}
	brackets.push_back(win);


	dc.GetTextExtent("  99999", &w, &h);
	wxStaticText* stFailCount = new wxStaticText(scrollWin, baseId + IdFailCount, "0",
	 wxDefaultPosition, wxSize(w, -1), wxALIGN_RIGHT);
	gridSizer->Add(stFailCount, 0, +wxALIGN_CENTER_VERTICAL|wxALIGN_RIGHT);

	gridSizer->Add(win = new wxStaticText(scrollWin, baseId + IdFailLeft, "  ("),
	  0, wxALIGN_CENTER_VERTICAL);
	brackets.push_back(win);

	dc.GetTextExtent("99.99", &w, &h);
	wxStaticText* stFailPercent = new wxStaticText(scrollWin, baseId + IdFailPercent, "0",
	  wxDefaultPosition, wxSize(w, -1), +wxST_NO_AUTORESIZE|wxALIGN_RIGHT);
	gridSizer->Add(stFailPercent, 0, wxALIGN_CENTER_VERTICAL);

	gridSizer->Add(win = new wxStaticText(scrollWin, baseId + IdFailRight, "%)"),
	  0, wxALIGN_CENTER_VERTICAL);
	brackets.push_back(win);

	dc.GetTextExtent("  99999", &w, &h);
	wxStaticText* stTotalCount = new wxStaticText(scrollWin, baseId + IdTotalCount, "0",
	  wxDefaultPosition, wxSize(w, -1), wxALIGN_RIGHT);
	gridSizer->Add(stTotalCount, 0, +wxALIGN_CENTER_VERTICAL|wxALIGN_RIGHT);

	if (bCalcWidth) {
		totalWidth = w;
		}

	if(NULL != tabControls) {
		vector<wxWindow*> line;
		line.push_back(stSiteLabel);
		line.push_back(percBar);
		line.push_back(stPassCount);
		line.push_back(stPassPercent);
		line.push_back(stFailCount);
		line.push_back(stFailPercent);
		line.push_back(stTotalCount);
		tabControls->push_back(line);
	}
	vBrackets->push_back(brackets);
}


void YieldFrame::initialize(const vector< map<unsigned int,Helper::SiteState> >& thSiteStatus)
{
	DestroyChildren();
	m_thSiteStatus = thSiteStatus;

	initializeOne();

	DoLayout();

}

void YieldFrame::update()
{
	updateOne();
}


//non IMA mode, update sites
void YieldFrame::updateOne()
{
	if (!IsShown()) {
		return;
	}

	int th = 0;

	int iRow = 1;//0 row is AllSites
	for ( vector< map<unsigned int,Helper::SiteState> >::const_iterator vIt =
		  m_thSiteStatus.begin(); vIt!=m_thSiteStatus.end(); ++vIt, ++th) {

		for (std::map<unsigned int,Helper::SiteState>::const_iterator pos =
			 vIt->begin(); pos != vIt->end(); ++pos) {

			updateSite_One( iRow, pos->first, pos->second==Helper::Selected);
			++iRow;
		}
	}
	updateSite_One(0, AllSites, true);


	UpdateFlexGrid();
}

//update selected page
void YieldFrame::updateNotebookPage_(int selPage)
{
	if(selPage == -1)
		return;

	if(selPage != 0) {

		unsigned int uiTh = (unsigned int)(selPage - 1);
		map<unsigned int,Helper::SiteState>& thStatus = m_thSiteStatus[uiTh];

		for (std::map<unsigned int,Helper::SiteState>::const_iterator pos =
			 thStatus.begin(); pos != thStatus.end(); ++pos) {

			updateSite(selPage, pos->first, pos->second==Helper::Selected);
		}

	}else{

		for( vector< map<unsigned int,Helper::SiteState> >::const_iterator vIt =
			 m_thSiteStatus.begin(); vIt!=m_thSiteStatus.end(); ++vIt){

		for (std::map<unsigned int,Helper::SiteState>::const_iterator pos =
		  vIt->begin(); pos != vIt->end(); ++pos) {

			updateSite(0, pos->first, pos->second==Helper::Selected);
			}
		}
		updateSite(0, AllSites, true);
		int thCount = GetTestheadCount();

		for(int i = 0; i < thCount; ++i) {
			updateSite(0, AllTesthead_0_Sites - i, true);
		}
	}

	UpdateFlexGrid_NB_Page(selPage);
	m_pbPageUpdated[selPage] = true;
}


void YieldFrame::UpdateFlexGrid_NB_Page(int iTabNum)
{
	bool bTabWidthChanged;

	//for(unsigned int iTabNum = 0; iTabNum < iTabCount; ++iTabNum)
	 {
		bTabWidthChanged = false;

		int countSmax[3]={0,0,0};// col_passCount,  col_failCount, col_totalCount
		int index[3] = { col_passCount, col_failCount, col_totalCount};


		wxString value;
		std::vector< std::vector<wxWindow*> >::const_iterator it;
		for(it = m_tabsControls[iTabNum].begin(); it!= m_tabsControls[iTabNum].end(); ++it) {
			vector<wxWindow*>::const_iterator cItCtrls;
			int col = col_site;
			for(cItCtrls=it->begin(); cItCtrls != it->end(); ++cItCtrls, ++col) {
				wxWindow* pWin =  *cItCtrls;
				int ind = -1;
				if(col == index[0]) ind = 0;
				else if(col == index[1]) ind = 1;
				else if(col == index[2]) ind = 2;

				if(ind >=0) {
					value = ((wxStaticText*)pWin)->GetLabel();
					long val;
					value.ToLong(&val);
					if(countSmax[ind]<val) {
						countSmax[ind] = val; }
					}
			}
		}
		wxWindow* pCntrls[3] = { m_tabsControls[iTabNum][0][ index[0] ],
											m_tabsControls[iTabNum][0][ index[1] ],
											m_tabsControls[iTabNum][0][ index[2] ] };

		for(int ind = 0; ind< 3; ++ind) {
			value = wxString::Format("%d",countSmax[ind]);
			wxClientDC dc(m_scrollWinAll);
			wxCoord w, h;
			dc.GetTextExtent(value, &w, &h);
			int oldW = pCntrls[ind]->GetSize().GetWidth();
			if(w + 10 > oldW) {
				int newWidth =  w + 10;
				ChangeColWidth( iTabNum, index[ind], newWidth);
				bTabWidthChanged = true;
			}
		}
	}

	if( bTabWidthChanged )
		m_vTabPage[iTabNum]->Layout();

	//update buttons

	if( bTabWidthChanged) {
		wxWindow* pWnd = m_tabsControls[iTabNum][0][col_passCount];
		wxSize size = wxSize(pWnd->GetSize().GetWidth() + m_wNotChng, -1);
		m_vpPassBtn[iTabNum]->SetMinSize(size);
		pWnd =m_tabsControls[iTabNum][0][col_failCount];
		size = wxSize(pWnd->GetSize().GetWidth() + m_wNotChng, -1);
		m_vpFailBtn[iTabNum]->SetMinSize(size);
		pWnd =m_tabsControls[iTabNum][0][col_totalCount];
		size = wxSize(pWnd->GetSize().GetWidth(), -1);
		m_vpTotalBtn[iTabNum]->SetMinSize(size);
	}

	if( bTabWidthChanged )
		m_vHeaderSizer[iTabNum]->Layout();

}

void YieldFrame::setEnabled(const std::vector<unsigned int>& siteNumbers,
  Helper::SiteState state)
{

	for (std::vector<unsigned int>::const_iterator pos =
	  siteNumbers.begin(); pos != siteNumbers.end(); ++pos) {
		// Site status may change before fully initialized.  Skip any
		// unknown sites.
		int iTh = 0;
		std::vector< std::map<unsigned int,Helper::SiteState> >::const_iterator cvIt;
		for( cvIt = m_thSiteStatus.begin(); cvIt != m_thSiteStatus.end(); ++cvIt, ++iTh ){

			if (cvIt->find(*pos) != cvIt->end()) {
				break;
			}
		}
		if(cvIt!= m_thSiteStatus.end() ) {
			m_thSiteStatus[iTh][*pos] = state;
			enableSite(*pos, (state==Helper::Selected));
		}
	}
}


void YieldFrame::UpdateFlexGrid()
{

	unsigned int iTabCount = 1;
	bool* pbTabWidthChanged = new bool[iTabCount];
	static int a = 0;
	a++;

	for(unsigned int iTabNum = 0; iTabNum < iTabCount; ++iTabNum) {
		pbTabWidthChanged[iTabNum] = false;

		int countSmax[3]={0,0,0};// col_passCount,  col_failCount, col_totalCount
		int index[3] = { col_passCount, col_failCount, col_totalCount};


		wxString value;
		std::vector< std::vector<wxWindow*> >::const_iterator it;
		for(it = m_tabsControls[iTabNum].begin(); it!= m_tabsControls[iTabNum].end(); ++it) {
			vector<wxWindow*>::const_iterator cItCtrls;
			int col = col_site;
			for(cItCtrls=it->begin(); cItCtrls != it->end(); ++cItCtrls, ++col) {
				wxWindow* pWin =  *cItCtrls;
				int ind = -1;
				if(col == index[0]) ind = 0;
				else if(col == index[1]) ind = 1;
				else if(col == index[2]) ind = 2;

				if(ind >=0) {
					value = ((wxStaticText*)pWin)->GetLabel();
					long val;
					value.ToLong(&val);
					if(countSmax[ind]<val) {
						countSmax[ind] = val; }
					}
			}
		}
		wxWindow* pCntrls[3] = { m_tabsControls[iTabNum][0][ index[0] ],
											m_tabsControls[iTabNum][0][ index[1] ],
											m_tabsControls[iTabNum][0][ index[2] ] };

		for(int ind = 0; ind< 3; ++ind) {
			value = wxString::Format("%d",countSmax[ind]);
			wxClientDC dc(m_scrollWinAll);
			wxCoord w, h;
			dc.GetTextExtent(value, &w, &h);
			int oldW = pCntrls[ind]->GetSize().GetWidth();
			if(w + 10 > oldW) {
				int newWidth =  w + 10;
				ChangeColWidth( iTabNum, index[ind], newWidth);
				pbTabWidthChanged[iTabNum] = true;
			}
		}
	}
	int iTabNum = 0;
	for(std::vector<wxPanel*>::const_iterator it = m_vTabPage.begin(); it != m_vTabPage.end(); ++it, ++iTabNum) {
		if( pbTabWidthChanged[iTabNum] )
			(*it)->Layout();
	}

	//update buttons
	int count = iTabCount; //GetTestheadCount() + 1;
	for(int i = 0; i< count; ++i) {
		if( pbTabWidthChanged[i] ) {
			wxWindow* pWnd =m_tabsControls[i][0][col_passCount];
			wxSize size =wxSize(pWnd->GetSize().GetWidth()+m_wNotChng, -1);
			m_vpPassBtn[i]->SetMinSize(size);
			pWnd =m_tabsControls[i][0][col_failCount];
			size = wxSize(pWnd->GetSize().GetWidth()+m_wNotChng, -1);
			m_vpFailBtn[i]->SetMinSize(size);
			pWnd =m_tabsControls[i][0][col_totalCount];
			size = wxSize(pWnd->GetSize().GetWidth(), -1);
			m_vpTotalBtn[i]->SetMinSize(size);
		}
	}

	for(unsigned int i = 0; i< m_vHeaderSizer.size(); ++i) {
		if( pbTabWidthChanged[i] )
			m_vHeaderSizer[i]->Layout();
	}

	delete[] pbTabWidthChanged;
}

void YieldFrame::ChangeColWidth(int iTabNum, int col, int width)
{
	std::vector< std::vector<wxWindow*> >::iterator it;
	for(it = m_tabsControls[iTabNum].begin(); it!= m_tabsControls[iTabNum].end(); ++it) {
		wxWindow* pWnd = (*it)[col];
		pWnd->SetMinSize(wxSize(width, -1));
	}
}

void YieldFrame::enableSite(unsigned int siteNumber, bool enable)
{
	//for all tab
	int uiTab = 0;
	int row = GetRowOfSite( uiTab, siteNumber);
	enableRow(uiTab, row, enable);
}

void YieldFrame::enableRow(unsigned int uiTab, int row, bool enable)
{
	std::vector<wxWindow*>::const_iterator it;

	std::vector<wxWindow*>& siteControls = m_tabsControls[uiTab][row];
	for(it = siteControls.begin(); it!= siteControls.end();++it) {
		(*it)->Enable(enable);
	}
	std::vector<wxWindow*>& siteBrack = m_brackets[uiTab][row];
	for(it = siteBrack.begin(); it!= siteBrack.end();++it) {
		(*it)->Enable(enable);
	}

}


void YieldFrame::updateSite(int iTab, unsigned int siteNumber, bool bEnable)
{
	TestExecType type;
	if (TesterObjects::getProgram()->getTestExecType(type) != EVXA::OK) {
		return;
	}

	int row = siteNumber;

	if (type == TestExecUtl && siteNumber < AllTesthead_N_Sites){
			--row;
	}


	if(iTab == 0 ) {
		if(siteNumber < AllTesthead_N_Sites) {
			row += GetTestheadCount() + 1;
		}
		else
			row = AllSites - row;
	}
	else{
		unsigned int iTh = iTab -1;
		unsigned numSitesPerTH = Helper::GetNumSitesPerTH();
		row -= iTh*numSitesPerTH;
	}

	wxWindow* pWin;
	bool bIsEnable = true;//by default "All", "Th..." is enabled

	//site
	if(siteNumber < AllTesthead_N_Sites){
		pWin = m_tabsControls[iTab][row][col_site];
		dynamic_cast<wxStaticText*>(pWin)->SetLabel(wxString::Format("%u", siteNumber));
		bIsEnable = pWin->IsEnabled();
	}//general concept labels does not change, cos they not allowed to sort

	//pass count
	pWin = m_tabsControls[iTab][row][col_passCount];
	dynamic_cast<wxStaticText*>(pWin)->SetLabel(
	  wxString::Format("%u", SiteInformation::getInstance()->getPassCount(
	  siteNumber)));

	//pass percent
	wxString yield;
	if (SiteInformation::getInstance()->getPassYield(siteNumber) == 0) {
		yield = "0";
	} else if (SiteInformation::getInstance()->getPassYield(siteNumber) ==
			   100.0) {
		yield = "100";
	} else {
		yield = wxString::Format("%2.2f", SiteInformation::getInstance()->
								 getPassYield(siteNumber));
	}
	pWin = m_tabsControls[iTab][row][col_passPerc];
	dynamic_cast<wxStaticText*>(pWin)->SetLabel(yield);


	//fail count
	pWin = m_tabsControls[iTab][row][col_failCount];
	dynamic_cast<wxStaticText*>(pWin)->SetLabel(
	   wxString::Format("%u", SiteInformation::getInstance()->getFailCount(
	   siteNumber)));

	//fail percent
	if (SiteInformation::getInstance()->getFailYield(siteNumber) == 0) {
		yield = "0";
	} else if (SiteInformation::getInstance()->getFailYield(siteNumber) ==
			   100.0) {
		yield = "100";
	} else {
		yield = wxString::Format("%2.2f", SiteInformation::getInstance()->
								 getFailYield(siteNumber));
	}
	pWin = m_tabsControls[iTab][row][col_failPerc];
	dynamic_cast<wxStaticText*>(pWin)->SetLabel(yield);

	//total count
	pWin = m_tabsControls[iTab][row][col_totalCount];
	dynamic_cast<wxStaticText*>(pWin)->SetLabel(
		wxString::Format("%u", SiteInformation::getInstance()->getTotalCount(
		siteNumber)));

	//percent bar
	pWin = m_tabsControls[iTab][row][col_percent1];
	PercentBar *bar = dynamic_cast<PercentBar*>(pWin);
	bar->setPercent1(SiteInformation::getInstance()->getPassYield(siteNumber),
					 false);
	bar->setPercent2(SiteInformation::getInstance()->getFailYield(siteNumber));

	if (bIsEnable != bEnable) {//needs to enable/disable

		enableSite(iTab, row, bEnable);
	}
}


void YieldFrame::updateSite_One(int iRow, unsigned int siteNumber, bool bEnable)
{
	int iTab = 0;

	int row = iRow;

	wxWindow* pWin;
	bool bIsEnable = true;//by default "All", "Th..." is enabled

	//site
	if (siteNumber < AllTesthead_N_Sites) {
		pWin = m_tabsControls[iTab][row][col_site];
		dynamic_cast<wxStaticText*>(pWin)->SetLabel(wxString::Format("%u", siteNumber));
		bIsEnable = pWin->IsEnabled();
	}

	//pass count
	pWin = m_tabsControls[iTab][row][col_passCount];
	dynamic_cast<wxStaticText*>(pWin)->SetLabel(
	   wxString::Format("%u", SiteInformation::getInstance()->getPassCount(
	   siteNumber)));

	//pass percent
	wxString yield;
	if (SiteInformation::getInstance()->getPassYield(siteNumber) == 0) {
		yield = "0";
	} else if (SiteInformation::getInstance()->getPassYield(siteNumber) ==
			   100.0) {
		yield = "100";
	} else {
		yield = wxString::Format("%2.2f", SiteInformation::getInstance()->
		  getPassYield(siteNumber));
	}
	pWin = m_tabsControls[iTab][row][col_passPerc];
	dynamic_cast<wxStaticText*>(pWin)->SetLabel(yield);


	//fail count
	pWin = m_tabsControls[iTab][row][col_failCount];
	dynamic_cast<wxStaticText*>(pWin)->SetLabel(
	  wxString::Format("%u", SiteInformation::getInstance()->getFailCount(
	  siteNumber)));

	//fail percent
	if (SiteInformation::getInstance()->getFailYield(siteNumber) == 0) {
		yield = "0";
	} else if (SiteInformation::getInstance()->getFailYield(siteNumber) ==
	  100.0) {
		yield = "100";
	} else {
		yield = wxString::Format("%2.2f", SiteInformation::getInstance()->
		  getFailYield(siteNumber));
	}
	pWin = m_tabsControls[iTab][row][col_failPerc];
	dynamic_cast<wxStaticText*>(pWin)->SetLabel(yield);

	//total count
	pWin = m_tabsControls[iTab][row][col_totalCount];
	dynamic_cast<wxStaticText*>(pWin)->SetLabel(
	  wxString::Format("%u", SiteInformation::getInstance()->getTotalCount(
	  siteNumber)));

	//percent bar
	pWin = m_tabsControls[iTab][row][col_percent1];
	PercentBar *bar = dynamic_cast<PercentBar*>(pWin);
	bar->setPercent1(SiteInformation::getInstance()->getPassYield(siteNumber),
	  false);
	bar->setPercent2(SiteInformation::getInstance()->getFailYield(siteNumber));

	if(bIsEnable != bEnable) {//needs to enable/disable

		enableSite(iTab, row, bEnable);
	}
}

void YieldFrame::enableSite(int iTab, unsigned int row, bool enable)
{
	std::vector<wxWindow*>& vControls = m_tabsControls[iTab][row];
	std::vector<wxWindow*>::const_iterator cvIt;
	for(cvIt = vControls.begin(); cvIt != vControls.end(); ++cvIt) {
		(*cvIt)->Enable(enable);
	}
	std::vector<wxWindow*>& vBrackets = m_brackets[iTab][row];
	for(cvIt = vBrackets.begin(); cvIt != vBrackets.end(); ++cvIt) {
		(*cvIt)->Enable(enable);
	}
}

void YieldFrame::onClose(wxCloseEvent& event)
{
	if (event.CanVeto() == true) {
		Show(false);
		event.Veto();
	} else {
		Destroy();
	}
}

void YieldFrame::onButtonClick(wxCommandEvent& event)
{
	int index = event.GetId() - ID_SITE_BUTTON;
	int tabN = index%TAB_COUNT;
	int selCol = index/TAB_COUNT;

	int sizeNotToSort = Helper::isIMA && 1;
	Sort(m_tabsControls[tabN], m_brackets[tabN], selCol, tabN==0 ? sizeNotToSort : 0);
}

unsigned int YieldFrame::GetRowOfSite(unsigned int uiTab, unsigned int siteNumber)const
{
	//if sites are arranged by some attribute,
	// then its number does not correspond to its row in the table

	const TabControls& controls = m_tabsControls[uiTab];
	std::vector< std::vector<wxWindow*> >::const_iterator it = controls.begin();
	unsigned int row = 0;
	for(;it != controls.end(); ++it, ++row ) {
		wxStaticText* stSiteLabel = (wxStaticText*)*(it->begin());
		wxString label = stSiteLabel->GetLabel();
		if(label == wxString::Format("%u", siteNumber )) {
			return row;
		}
	}
	return ~0U;
}

wxWindowID YieldFrame::setBaseId(unsigned int uiTab, unsigned int siteNumber) const
{
	if(uiTab == 0) {
		unsigned int offset = siteNumber;
		unsigned int allSiteCount = GetAllSiteCount();

		if( siteNumber >= AllTesthead_N_Sites && siteNumber <= AllSites)
			offset = allSiteCount + (AllSites - siteNumber);

		return static_cast<wxWindowID>(IdBar + (offset * IdLast));
	}
	else
	return  setTabBaseId(uiTab-1, siteNumber);
}


wxWindowID YieldFrame::setTabBaseId(unsigned int uiTh, unsigned int siteNumber) const {
		unsigned int siteCount = GetAllSiteCount();
		unsigned int testheadCount = GetTestheadCount();

		int offsetAllTab = IdLast*(siteCount + 1 + testheadCount  );
		int offsetThTabsBef = 0;
		for(unsigned int  th = 0; th < uiTh; ++th) {
			offsetThTabsBef += IdLast * GetSiteCountInTesthead(th);
		}

		int offset = offsetAllTab + offsetThTabsBef;
		return static_cast<wxWindowID>(IdBar + offset + siteNumber*IdLast);
	}


int YieldFrame::GetAllSiteCount() const
{
	int count = 0;
	std::vector< std::map<unsigned int,Helper::SiteState> >::const_iterator cIt = m_thSiteStatus.begin();
	for(;cIt !=m_thSiteStatus.end(); ++cIt) {
		count += cIt->size();
	}
	return count;
}

int YieldFrame::MenuColToTableCol(int selCol)
{
	int col = selCol;

	if(selCol == 2) col = col_passCount;

	if(selCol == 3) col = col_failCount;

	if(selCol == 4) col = col_totalCount;
	if(col > col_percent1) {
		col ++;
	}

	return col;
}

void YieldFrame::onPageChanged(wxNotebookEvent& event)
{
	int selPage = event.GetSelection();
	if( m_pbPageUpdated && m_pbPageUpdated[selPage] == false) {
		updateNotebookPage_(selPage);
	}

	event.Skip();
}
