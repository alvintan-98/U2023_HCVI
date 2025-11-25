#include "CSCOICPercentBar.h"
#include "CSCOICBinFrame.h"
#include <string>
#include "CSCOICSiteInformation.h"
#include "CSCOICTesterObjects.h"
#include <wx/statline.h>

using namespace CSC;
using namespace CSC::OIC;

BEGIN_EVENT_TABLE(BinBarGraph, wxScrolledWindow)
	EVT_COMMAND_RANGE(ID_NUMBER_BUTTON, ID_COUNT_BUTTON,
					  wxEVT_COMMAND_BUTTON_CLICKED, BinBarGraph::onButtonClick)
END_EVENT_TABLE()

static const int vGap = 3;

BinBarGraph::BinBarGraph(wxWindow *parent, wxWindowID id,
	Type type, const wxPoint& pos,
  const wxSize& size, signed int style, const wxString& name)
  : wxScrolledWindow(parent, id, pos, size, style, name),
	m_siteNumber(AllSites),
	m_type(type),
	m_status(EVXA::OK)
{
	std::map< X::ValueType, std::vector<int> > typeCol;
	std::vector<int> ints;
	ints.push_back(col_number);
	ints.push_back(col_count);
	std::vector<int> doubles;
	doubles.push_back(col_percent1);

	if(m_type == SoftBins) {
		std::vector<int> strs;
		strs.push_back(col_name);
		typeCol[X::string_] = strs;
	}
	typeCol[X::int_] = ints;
	typeCol[X::double_] = doubles;


	InitSortData(cols_count, col_percent1, typeCol);


	ProgramControlBinInfoStruct *binPtr = NULL;

	ProgramControl *pProgram = TesterObjects::getProgram();

	if (Helper::type == TestExecUtl) {

		m_status = pProgram->GetBinInfo(binPtr);
		if ( m_status != EVXA::OK ) {
#ifdef LOG_EVXA
			fprintf(stderr, "BinBarGraph: ERROR in GetBinInfo: %s\n", pProgram->getStatusBuffer());
#endif
			pProgram->clearStatus();
			return;
		}

		m_binDmdHwPtr = m_binDmdSwPtr = binPtr;

		CreateControls(binPtr);
	}
}

void BinBarGraph::CreateControls(ProgramControlBinInfoStruct *binPtr)
{
	wxFlexGridSizer *gridSizer = new wxFlexGridSizer(8, vGap);
	gridSizer->AddGrowableCol(3);

	int  iBinCount = binPtr->d_no_bin_objs;

	for ( int i = 0; i < iBinCount; ++i)
	{
		std::vector<wxWindow*> brackets;

		int iBinNumber;
		if(m_type == HardBins) {
		    // if the binnumber is already in the vector of hwBins 
		    // then don't add it again and continue.
		    // This is slow but it only happens at load time
		    // since bins cannot be modified in oicu.
		    iBinNumber = binPtr->d_hwbin[i];
		    bool foundBin = false;
		    for (std::vector<RowInfo>::const_iterator it = m_rowInfo.begin();
			it != m_rowInfo.end(); ++it) {
			if (it->binNumber == iBinNumber) {
			    foundBin = true;
			    break;
			}
		    }
		    if (foundBin) {
			continue;
		    }
		}
		else {
		    iBinNumber = binPtr->d_swbin[i];
		}

		m_rowInfo.push_back({iBinNumber, i});

		wxWindowID baseId = getBaseId(iBinNumber);

		wxStaticText* stBinNumber = new wxStaticText(this, -1, wxString::Format("%d",
		  iBinNumber), wxDefaultPosition, wxDefaultSize, +wxST_NO_AUTORESIZE|wxALIGN_CENTER);

		gridSizer->Add(stBinNumber, 0, +wxALIGN_CENTER_VERTICAL|wxEXPAND);

		wxString name;
		if (binPtr->d_bin_name[i]!=NULL && strlen(binPtr->d_bin_name[i]) != 0) {
			name = "";
			if(m_type == SoftBins)
				name +=  binPtr->d_bin_name[i];
		}

		wxStaticText* stBinName = new wxStaticText(this, -1, name);

		gridSizer->Add( stBinName, 0, wxALIGN_CENTER_VERTICAL);

		wxWindow *win;
		gridSizer->Add(win = new wxStaticText(this, -1, ": "), 0, wxALIGN_CENTER_VERTICAL);
		m_wColon = win->GetSize().GetWidth();
		brackets.push_back(win);

		char* pType = binPtr->d_bin_type[i];


		PercentBar* percBar = new PercentBar(this, baseId + IdBar,
			strcasecmp(pType, "PASS") == 0 ? passColor : failColor);

		gridSizer->Add( percBar, 1, wxEXPAND);

		wxClientDC dc(this);
		wxCoord w, h;
		dc.GetTextExtent(" 99999", &w, &h);

		wxStaticText* stCount = new wxStaticText(this, baseId + IdCount, "0",
		  wxDefaultPosition, wxSize(w, -1), wxALIGN_RIGHT);

		gridSizer->Add(stCount, 0, +wxALIGN_CENTER_VERTICAL | wxALIGN_RIGHT);

		gridSizer->Add(win = new wxStaticText(this, -1, "  ("), 0, wxALIGN_CENTER_VERTICAL);
		m_wNotChng = win->GetSize().GetWidth();
		brackets.push_back(win);

		dc.GetTextExtent("99.99", &w, &h);

		wxStaticText* stPercent = new wxStaticText(this, baseId + IdPercent, "0", wxDefaultPosition, wxSize(w, -1), +wxST_NO_AUTORESIZE|wxALIGN_RIGHT);
		gridSizer->Add(stPercent, 0, wxALIGN_CENTER_VERTICAL);
		m_wNotChng += stPercent->GetSize().GetWidth();

		gridSizer->Add(win = new wxStaticText(this, -1, "%)"), 0, wxALIGN_CENTER_VERTICAL);
		m_wNotChng += win->GetSize().GetWidth();
		brackets.push_back(win);

		std::vector<wxWindow*> line;
		line.push_back(stBinNumber);
		line.push_back(stBinName);
		line.push_back(percBar);
		line.push_back(stCount);
		line.push_back(stPercent);
		m_Controls.push_back(line);

		m_brackets.push_back(brackets);
	}

	wxButton* pBtn;
	m_HeaderSizer = new wxBoxSizer(wxHORIZONTAL);

	m_HeaderSizer->Add(pBtn = new wxButton(this, ID_NUMBER_BUTTON, "Number", wxDefaultPosition,
		wxDefaultSize));
	m_vpBtn.push_back(pBtn);

	if(m_type == SoftBins) {
		m_HeaderSizer->Add(pBtn = new wxButton(this, ID_NAME_BUTTON, "Name", wxDefaultPosition,
		  wxDefaultSize));
		m_vpBtn.push_back(pBtn);
	}

	m_HeaderSizer->Add(pBtn =new wxButton(this, ID_YIELD_BUTTON, "Yield", wxDefaultPosition,
	  wxDefaultSize), 1, wxEXPAND);
	m_vpBtn.push_back(pBtn);

	m_HeaderSizer->Add(pBtn =new wxButton(this, ID_COUNT_BUTTON, "Count", wxDefaultPosition,
	  wxDefaultSize));
	m_vpBtn.push_back(pBtn);


	wxBoxSizer *lineSizer = new wxBoxSizer(wxHORIZONTAL);
	lineSizer->Add(new wxStaticLine(this, -1), 1, wxEXPAND);

	wxBoxSizer *vSizer = new wxBoxSizer(wxVERTICAL);
	vSizer->Add(m_HeaderSizer, 0, wxEXPAND);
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
	SetSizer(pageSizer);
	Layout();

	if(iBinCount != 0) {
		SetScrollbars(0, m_Controls[0][col_percent1]->GetRect().height + vGap, 0, m_rowInfo.size());
	}

}


void BinBarGraph::UpdateFlexGrid()
{
	int widthSmax[3]={GetTextWidth("Number"),
					m_type == SoftBins ? GetTextWidth("Name"):0,
					GetTextWidth("Count")};

	int index[3] = { col_number, col_name, col_count};

	wxString value;
	std::vector< std::vector<wxWindow*> >::const_iterator it;
	for(it = m_Controls.begin(); it!= m_Controls.end(); ++it) {

		std::vector<wxWindow*>::const_iterator cItCtrls;
		int col = col_number;
		for(cItCtrls=it->begin(); cItCtrls != it->end(); ++cItCtrls, ++col) {
			wxWindow* pWin =  *cItCtrls;
			int ind = -1;
			if(col == index[0]) ind = 0;
			else if(col == index[1]) ind = 1;
			else if(col == index[2]) ind = 2;

			if(ind >=0) {
				value = ((wxStaticText*)pWin)->GetLabel();
				int val = GetTextWidth(value);

				if(widthSmax[ind] < val) {
					widthSmax[ind] = val;
				}
			}
		}
	}

	wxWindow* pCntrls[3] = { m_Controls[0][ index[0] ],
							 m_Controls[0][ index[1] ],
							 m_Controls[0][ index[2] ] };

	for(int ind = 0; ind< 3; ++ind) {

		int w = widthSmax[ind];

		int oldW = pCntrls[ind]->GetSize().GetWidth();
		if(w + 10 > oldW) {
			int newWidth =  w + 10;
			ChangeColWidth( index[ind], newWidth);
		}
	}

	Layout();


	//update buttons
	wxWindow* pWnd = m_Controls[0][col_number];
	wxSize size;
	if(m_type == SoftBins) {
		size = wxSize(pWnd->GetSize().GetWidth(), -1);
	}else{
			int wNumber = pWnd->GetSize().GetWidth();
			pWnd = m_Controls[0][col_name];
			int wName = pWnd->GetSize().GetWidth();
			 wName+= m_wColon;
			size = wxSize(wNumber + wName, -1);
	}
	m_vpBtn[col_number]->SetMinSize(size);
	int col =  col_number;

	if(m_type == SoftBins) {
		pWnd = m_Controls[0][col_name];
		size = wxSize(pWnd->GetSize().GetWidth() + m_wColon, -1);
		m_vpBtn[col_name]->SetMinSize(size);
		col = col_name;
	}

	col++;
	pWnd = m_Controls[0][col_count];
	size = wxSize(pWnd->GetSize().GetWidth()+ m_wNotChng, -1);
	m_vpBtn[col]->SetMinSize(size);

	m_HeaderSizer->Layout();

}

void BinBarGraph::ChangeColWidth(int col, int width)
{
	std::vector< std::vector<wxWindow*> >::iterator it;
	for(it = m_Controls.begin(); it!= m_Controls.end(); ++it) {
		wxWindow* pWnd = (*it)[col];
		pWnd->SetMinSize(wxSize(width, -1));
	}
}

int BinBarGraph::GetTextWidth(wxString value)
{
	wxClientDC dc(this);
	wxCoord w, h;
	dc.GetTextExtent(value, &w, &h);
	return w;
}

void BinBarGraph::showSite(unsigned int siteNumber)
{
	m_siteNumber = siteNumber;
	update();
}

void BinBarGraph::update()
{
	int binRow = 0;
	for (std::vector<RowInfo>::const_iterator pos = m_rowInfo.begin();
	  pos != m_rowInfo.end(); ++pos, ++binRow) {
		updateBin(*pos, binRow);
	}
	if (!m_rowInfo.empty()) {
		UpdateFlexGrid();
	}
}

void BinBarGraph::updateBin(const RowInfo &rowInfo, int binRow)
{
	unsigned int binNumber = rowInfo.binNumber;

	BinFrame::Type type = dynamic_cast<BinFrame*>(GetParent())->getType();

	//update number column
	dynamic_cast<wxStaticText*>(m_Controls[binRow][col_number])->
		SetLabel(wxString::Format("%d",binNumber));

	ProgramControlBinInfoStruct *binPtr;
	if (Helper::type == TestExecUtl) {
		binPtr = m_binDmdHwPtr;
	}else if (m_type == SoftBins) {
		binPtr = m_binDmdSwPtr;
	}else{
		binPtr = m_binDmdHwPtr;
	}

	//update name column
	wxString name = "";
	if (binPtr->d_bin_name[binRow]!=NULL && strlen(binPtr->d_bin_name[binRow]) != 0) {

		if (m_type == SoftBins)
			name +=  binPtr->d_bin_name[binRow];
	}

	dynamic_cast<wxStaticText*>(m_Controls[binRow][col_name])->SetLabel(name);


	//update count column
	float yield;
	if (type == BinFrame::HardBins) {

		dynamic_cast<wxStaticText*>(m_Controls[binRow][col_count])->
		  SetLabel(wxString::Format("%u", SiteInformation::getInstance()->
		  getHardBinCount(binNumber, m_siteNumber)));
		yield = SiteInformation::getInstance()->getHardBinYield(
		  binNumber, m_siteNumber);
	} else {

		dynamic_cast<wxStaticText*>(m_Controls[binRow][col_count])->
		  SetLabel(wxString::Format("%u", SiteInformation::getInstance()->
		  getSoftBinCount(binNumber, m_siteNumber)));
		yield = SiteInformation::getInstance()->getSoftBinYield(
		  binNumber, m_siteNumber);
	}

	wxString yieldString;
	if (yield == 0) {
		yieldString = "0";
	} else if (yield == 100.0) {
		yieldString = "100";
	} else {
		yieldString = wxString::Format("%2.2f", yield);
	}


	dynamic_cast<wxStaticText*>(m_Controls[binRow][col_countPerc])->
	  SetLabel(yieldString);


	//update yield column
	char* pType = binPtr->d_bin_type[rowInfo.binIndex];
	dynamic_cast<PercentBar*>(m_Controls[binRow][col_percent1])->setPercent1(yield);
	dynamic_cast<PercentBar*>(m_Controls[binRow][col_percent1])->setColor1(
		strcasecmp(pType, "PASS") == 0 ? passColor : failColor );
}

void BinBarGraph::onButtonClick(wxCommandEvent& event)
{
	int selCol = event.GetId() - ID_NUMBER_BUTTON;

	Sort(m_Controls, m_brackets, selCol, 0);
}

int BinBarGraph::MenuColToTableCol(int selCol)
{
	int iCol = selCol;
	if(iCol > col_percent1)
		iCol++;
	return iCol;
}

wxWindowID BinBarGraph::getBaseId(unsigned int binNumber) const
{
	if (( (int)binNumber) < 0 )
	{
		int iID = IdBar + (binNumber * IdLast);

		int binId = 0x7FFF + iID;
		return static_cast<wxWindowID>(binId);
	}

	return static_cast<wxWindowID>(IdBar + (binNumber * IdLast));
}

