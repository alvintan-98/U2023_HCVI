#include <sstream>
#include "CSCOICSiteStatus.h"
#include <string>
#include "CSCOICSiteInformation.h"
#include "CSCOICTesterObjects.h"
#if defined(_MSC_VER)
#include <wx/msw/winundef.h>
#endif
#ifdef __WXGTK__
#include "gtk/gtkwidget.h"
#endif

using namespace CSC;
using namespace CSC::OIC;

static wxLongLong contStartTime = 0l;

DEFINE_EVENT_TYPE(EVT_STARTTIMER)

BEGIN_EVENT_TABLE(SiteStatus,  wxScrolledWindow)
	EVT_SIZE(SiteStatus::onSize)
	EVT_SCROLLWIN(SiteStatus::OnScroll)

	EVT_TIMER(UPDATE_SITES_TIMER, SiteStatus::onUpdateSites)
	EVT_COMMAND(wxID_ANY, EVT_STARTTIMER, SiteStatus::onStartTimer)
END_EVENT_TABLE()

enum SiteResult {
	SITE_NO_RESULT,
	SITE_TESTING,
	SITE_PASS,
	SITE_FAIL
};

wxMutex g_mutTestingSites;
std::map<unsigned int, SiteResult> g_testingSites;


SiteStatus *SiteStatus::m_instance = 0;

static const int vGap = 3;
static const int hGap = 5;

SiteStatus::SiteStatus(wxWindow *parent, wxWindowID id, const wxPoint& pos,
  const wxSize& size, signed int style, const wxString& name)
  : wxScrolledWindow(parent, id, pos, size, style, name),
	m_view(StatusOnly),
	m_prevView(StatusOnly),
	m_readyBitmap(0),
	m_notReadyBitmap(0),
	m_testingBitmap(0),
	m_unknownBitmap(0),
	m_passBitmap(0),
	m_failBitmap(0),
	m_offBitmap(0),
	m_unloadBitmap(0),
	m_updateSitesTimer(0),
	m_bCleaned(false)
{

	m_instance = this;
	SetScrollbars(0, 0, 0, 0);
	Show(true);
}

SiteStatus::~SiteStatus()
{
  reset();
}


void SiteStatus::StartTimer()
{
	contStartTime = wxGetLocalTimeMillis();//temp

	m_updateSitesTimer = new wxTimer(this, UPDATE_SITES_TIMER);
	m_updateSitesTimer->Start(100);
}

void SiteStatus::StopTimer()
{
	wxTimerEvent event;
	onUpdateSites(event);

	if (m_updateSitesTimer) {
	  m_updateSitesTimer->Stop();
	  delete m_updateSitesTimer;
	  m_updateSitesTimer = 0;
  }
}

void SiteStatus::Clean()
{
	if(m_bCleaned)
		return;

	DestroyChildren();
	reset();
	SetScrollbars(0, 0, 0, 0);
	m_bCleaned = true;
}

void SiteStatus::initialize(const std::map<unsigned int,Helper::SiteState>& siteStatus)
{
	Clean();

	m_siteStatus = siteStatus;
	std::vector<unsigned int> disabled;
	std::vector<unsigned int> unloaded;

	EVXAStatus status;
	if (Helper::type == TestExecUtl )
		status = CalcBinSize();
	else
		status = CalcBinSize_1();

	if(status != EVXA::OK) {
		return;
	}

	for (std::map<unsigned int,Helper::SiteState>::const_iterator pos =
	  m_siteStatus.begin(); pos != m_siteStatus.end(); ++pos) {

		unsigned int siteNumber = pos->first;
		wxStaticBoxSizer* pSizer = (wxStaticBoxSizer*)createSite(siteNumber);
		m_siteSizers[siteNumber] = pSizer;
		if (pos->second == Helper::Unloaded) {
			unloaded.push_back(pos->first);
		}else
		if (pos->second == Helper::Disabled) {
			disabled.push_back(pos->first);
		}
	}
	setView(m_view);
	if (unloaded.size() > 0) {
		setEnabled(unloaded, Helper::Unloaded);
	}
	if (disabled.size() > 0) {
		setEnabled(disabled, Helper::Disabled);
	}

	m_bCleaned = false;
}

void SiteStatus::setView(View view)
{
	int x, y;
	GetViewStart(&x, &y);
	if(y!=0) {
		SetScrollbars(0, 1, 0, 0);
	}

	m_prevView = m_view;
	m_view = view;
	if (view == StatusOnly) {

		set_StatusOnly_View();
		m_strView = "Status Only";

	} else if (view == HardBinNumbers) {

		set_HardBinNumbers_View();
		m_strView = "Hard Bin Numbers";

	} else if (view == SoftBinNumbers) {

		set_SoftBinNumbers_View();
		m_strView = "Soft Bin Numbers";

	}else if (view == Pass_Fail) {

		set_PassFail_View();
		m_strView = "Pass/Fail";

	} else if (view == Yields) {

		set_Yield_View();
		m_strView = "Yields";

	}else if(view == Binning ){

		set_Binning_View();
		m_strView = "Binning";

	}


	relayout();

}

void SiteStatus::relayout()
{
	std::map<unsigned int, wxSizer*>::iterator pos;
	for (pos = m_siteSizers.begin(); pos != m_siteSizers.end(); ++pos) {
		(pos->second)->Layout();
		if (pos == m_siteSizers.begin()) {
			m_siteSize = (pos->second)->GetMinSize();

		}
	}
	wxSizeEvent e(GetSize(), GetId());
	onSize(e);
}

void SiteStatus::SetBitmap(unsigned int siteNumber, BitmapStatus status)
{
	wxBitmap *bitmap = GetStatusBitmap(status);
	wxStaticBitmap* statBtmp = m_staticBitmaps[siteNumber];
	statBtmp->SetBitmap(*bitmap);
	m_status[siteNumber] = status;
}

void SiteStatus::setEnabled(const std::vector<unsigned int>& siteNumbers,
  Helper::SiteState state)
{
	for (std::vector<unsigned int>::const_iterator pos = siteNumbers.begin();
	  pos != siteNumbers.end(); ++pos) {
		// Site status may change before fully initialized.  Skip any
		// unknown sites.
		if (m_siteStatus.find(*pos) == m_siteStatus.end()) {
			continue;
		}

		m_siteStatus[*pos] = state;
		if (state == Helper::Selected) {
			SetBitmap(*pos, Ready);
		} else
		if (state == Helper::Disabled) {
			SetBitmap(*pos, Off);
		} else
		if (state == Helper::Unloaded) {
			SetBitmap(*pos, Unloaded);
		}

		bool enabled = state == Helper::Selected;

		m_siteTOwidgets[*pos][wLabel1]->Enable(enabled);
		m_siteTOwidgets[*pos][wColon1]->Enable(enabled);
		m_siteTOwidgets[*pos][wCount1]->Enable(enabled);
		m_siteTOwidgets[*pos][wBin1]->Enable(enabled);
		m_siteTOwidgets[*pos][wLeftParen1]->Enable(enabled);
		m_siteTOwidgets[*pos][wPercent1]->Enable(enabled);
		m_siteTOwidgets[*pos][wRightParen1]->Enable(enabled);
		m_siteTOwidgets[*pos][wLabel2]->Enable(enabled);
		m_siteTOwidgets[*pos][wColon2]->Enable(enabled);
		m_siteTOwidgets[*pos][wCount2]->Enable(enabled);
		m_siteTOwidgets[*pos][wBin2]->Enable(enabled);
		m_siteTOwidgets[*pos][wLeftParen2]->Enable(enabled);
		m_siteTOwidgets[*pos][wPercent2]->Enable(enabled);
		m_siteTOwidgets[*pos][wRightParen2]->Enable(enabled);
	}
}

bool SiteStatus::isEnabled(unsigned int siteNumber) const
{
	bool enabled = false;
	std::map<unsigned int,Helper::SiteState>::const_iterator pos = m_siteStatus.find(siteNumber);

	if (pos != m_siteStatus.end()) {
		enabled = pos->second==Helper::Selected;
	}
	return enabled;
}

void SiteStatus::setReady()
{
	std::map<unsigned int,Helper::SiteState>::const_iterator pos;
	for ( pos = m_siteStatus.begin(); pos != m_siteStatus.end(); ++pos) {
		if (pos->second == Helper::Selected) {
			SetBitmap(pos->first, Ready);
		}
		setStatus(pos->first, static_cast<Datalog::TestStatus>(-1));
	}
}

void SiteStatus::setReady_Diamond(unsigned int numberOfSites, unsigned int* sites_array)
{
	unsigned int i = 0;
	for(i = 0; i < numberOfSites; ++i) {
		if(sites_array[i] == 1)
		break;
	}
	if(i == numberOfSites) {
		return;
	}

	unsigned int firstReadySite = i;
	unsigned int uiTh = Helper::GetThFromSite(firstReadySite);

	 unsigned int sitesCountPerTh = Helper::GetNumSitesPerTH();

	unsigned int siteFirstInTH = uiTh*sitesCountPerTh;
	unsigned int siteLastInTh = siteFirstInTH + sitesCountPerTh - 1;

	//amargary Jan 21, 2010:
	//This initialization is needed, otherwise sites, disabled by robot
	//will be shown as Ready, instead of No Device
	for (std::map<unsigned int,Helper::SiteState>::const_iterator pos =
	  m_siteStatus.begin(); pos != m_siteStatus.end(); ++pos) {
		//set "No Device" only for sites of current test head
		if(pos->first >= siteFirstInTH && pos->first <= siteLastInTh) {
			if (pos->second == Helper::Selected) {
				SetBitmap(pos->first, NotReady);
		}
		}
	}

	for (unsigned int site = siteFirstInTH; site <= siteLastInTh; ++site) {
		BitmapStatus btmStatus;
		bool bSetStatus = false;

		if( 1 == sites_array[site]) {
			btmStatus = Ready;
			bSetStatus = true;
		}else
		{
			if (m_siteStatus.find(site) == m_siteStatus.end()) {
				continue;
			}
			if(m_siteStatus[site] == Helper::Selected) {
				btmStatus = NotReady;
				bSetStatus = true;
			}
		}

		if(bSetStatus) {
			SetBitmap(site, btmStatus);

			setStatus(site, static_cast<Datalog::TestStatus>(-1));
		}
	}

}


void SiteStatus::setReady(unsigned int numberOfSites, unsigned int* sites_array)
{
	if (Helper::type == TestExecUtl )
		setReady_Unison(numberOfSites, sites_array);
	else
		setReady_Diamond(numberOfSites, sites_array);
}

void SiteStatus::setReady_Unison(unsigned int numberOfSites, unsigned int* sites_array)
{
	if(numberOfSites == 0) {
		return;
	}

	for (std::map<unsigned int,Helper::SiteState>::const_iterator pos =
		 m_siteStatus.begin(); pos != m_siteStatus.end(); ++pos) {

		if (pos->second == Helper::Selected) {
			SetBitmap(pos->first, Unloaded);
		}
	}

	std::map<unsigned int,Helper::SiteState>::const_iterator it;
	BitmapStatus btmStatus;

	for( unsigned int ind = 0; ind < numberOfSites; ++ind){

		unsigned int site = sites_array[ind];
		it = m_siteStatus.find(site);
		if (it == m_siteStatus.end()) {
				continue;
		}

		btmStatus = Ready;

		SetBitmap(site, btmStatus);

		setStatus(site, static_cast<Datalog::TestStatus>(-1));
	}

}


void SiteStatus::setTesting(unsigned int siteNumber)
{
	g_mutTestingSites.Lock();

	g_testingSites[siteNumber] = SITE_TESTING;

	g_mutTestingSites.Unlock();
}

wxColor SiteStatus::GetBackColor(BitmapStatus status)
{
	wxColor backgrColor = *wxWHITE;

	switch (status) {
		case SiteStatus::Ready:
			backgrColor = *wxWHITE;
		break;
		case SiteStatus::NotReady:
			backgrColor = notReadyColor;
		break;
		case SiteStatus::Testing:
			backgrColor = *wxWHITE;
		break;
		case SiteStatus::Unknown:
			backgrColor = unknColor;
		break;
		case SiteStatus::Pass:
			backgrColor = passColor;
		break;
		case SiteStatus::Fail:
			backgrColor = failColor;
		break;
		case SiteStatus::Off:
			backgrColor = offColor;
		break;
		case SiteStatus::Unloaded:
			backgrColor = unloadColor;
		break;
	}
	return backgrColor;
}

std::string SiteStatus::StatusToText(BitmapStatus status)
{

	std::string strStatus;
	switch (status) {
	  case SiteStatus::Ready:
		strStatus = "Ready";
		break;
	  case SiteStatus::NotReady:
		strStatus = "No Device";
		break;
	  case SiteStatus::Testing:
		 strStatus = "Testing";
	  break;
	  case SiteStatus::Unknown:
		  strStatus = "Unknown";
	  break;
	  case SiteStatus::Pass:
		  strStatus = "Pass";
	  break;
	  case SiteStatus::Fail:
		  strStatus = "Fail";
	  break;
	  case SiteStatus::Off:
		  strStatus = "Off";
	  break;
	  case SiteStatus::Unloaded:
		  strStatus = "Unloaded";
	  break;

	}

	return strStatus;
}

//bHard == true, hard bin, else soft
void SiteStatus::setBinNumbersStatusBitmap(bool bHard, unsigned int siteNumber )
{
	BitmapStatus status = m_status[siteNumber];


	int width = m_unknownBitmap->GetWidth();
	int height = m_unknownBitmap->GetHeight();

	std::ostringstream os;

	unsigned int binNum;
	if( bHard ) {
		binNum = SiteInformation::getInstance()->getHardBinNumber(siteNumber);
	}else{
		binNum = SiteInformation::getInstance()->getSoftBinNumber(siteNumber);
	}

	os << binNum;
	std::string binLabel( os.str());

	if(status != Pass && status != Fail) {
		binLabel = StatusToText(status);
	}

	wxColor backgrColor = GetBackColor(status);

	if(m_pSiteBinBitmaps.find(siteNumber) != m_pSiteBinBitmaps.end()) {
		DeleteBinBitmaps();
	}

	wxBitmap *bitmap = createBitmap(binLabel, backgrColor, width-3, height-3);
	m_pSiteBinBitmaps[siteNumber] = bitmap;
	//add bitmap to array for deleting

	wxStaticBitmap* statBtmp = m_staticBitmaps[siteNumber];
	statBtmp->SetBitmap(*bitmap);

}

void SiteStatus::setPassFailStatusBitmap( unsigned int siteNumber)
{
	BitmapStatus status = m_status[siteNumber];

	int width = m_unknownBitmap->GetWidth();
	int height = m_unknownBitmap->GetHeight();

	std::ostringstream os;
	os << siteNumber;

	std::string siteLabel( os.str());
	if(status != Pass && status != Fail) {
		siteLabel = StatusToText(status);
	}

	wxColor backgrColor = GetBackColor(status);

	if(m_pSiteBinBitmaps.find(siteNumber) != m_pSiteBinBitmaps.end()) {
		DeleteBinBitmaps();
	}

	wxBitmap *bitmap = createBitmap(siteLabel, backgrColor, width-3, height-3);
	m_pSiteBinBitmaps[siteNumber] = bitmap;

	wxStaticBitmap* statBtmp = m_staticBitmaps[siteNumber];
	statBtmp->SetBitmap(*bitmap);

}

void SiteStatus::setStatusBitmap(unsigned int siteNumber, Datalog::TestStatus status)
{
	//wxLogDebug("setStatusBitmap: siteNumber=%d, status=%d", siteNumber, status);
	if ( status != static_cast<Datalog::TestStatus>(-1)) {
		BitmapStatus bmp_status = Ready;

		switch (status) {
		  case Datalog::NoTestStatus:
			  bmp_status = Unknown;
			break;
		  case Datalog::Pass:
			  bmp_status = Pass;
			break;
		  case Datalog::Fail:
			  bmp_status = Fail;
			break;
		}

		SetBitmap(siteNumber, bmp_status);
	}

}
void SiteStatus::changeTestingSites(unsigned int siteNumber, Datalog::TestStatus status)
{
	g_mutTestingSites.Lock();

	if ( status != static_cast<Datalog::TestStatus>(-1)) {

#ifdef LOG_EVXA
	//std::string strStatus = StatusToText(convertStatus(status));
	//fprintf(stderr, "changeTestingSites: siteNumber=%d, status = %s \n", siteNumber, strStatus.c_str());
#endif


		std::map<unsigned int, SiteResult>::iterator it =
			g_testingSites.find(siteNumber);

		if (g_testingSites.end() != it) {
			switch (status) {
			case Datalog::NoTestStatus:
				it->second = SITE_NO_RESULT;
				break;
			case Datalog::Pass:
				it->second = SITE_PASS;
				break;
			case Datalog::Fail:
				it->second = SITE_FAIL;
				break;
			}
		}

	}
	g_mutTestingSites.Unlock();
}

wxBitmap* SiteStatus::GetStatusBitmap(BitmapStatus status)
{
	wxBitmap *bitmap = 0;

	switch (status) {
	  case SiteStatus::Ready:
		bitmap = m_readyBitmap;
		break;
	  case SiteStatus::NotReady:
		bitmap = m_notReadyBitmap;
		break;
	  case SiteStatus::Testing:
		 bitmap = m_testingBitmap;
	  break;
	  case SiteStatus::Unknown:
		  bitmap = m_unknownBitmap;
	  break;
	  case SiteStatus::Pass:
		  bitmap = m_passBitmap;
	  break;
	  case SiteStatus::Fail:
		  bitmap = m_failBitmap;
	  break;
	  case SiteStatus::Off:
		  bitmap = m_offBitmap;
	  break;
	  case SiteStatus::Unloaded:
		  bitmap = m_unloadBitmap;
	  break;

	}
	return bitmap;
}

void SiteStatus::setStatusBitmap_1(unsigned int siteNumber)
{
	BitmapStatus status = m_status[siteNumber];

	wxBitmap *bitmap = GetStatusBitmap(status);
	wxStaticBitmap* statBtmp = m_staticBitmaps[siteNumber];
	statBtmp->SetBitmap(*bitmap);

}

SiteStatus::BitmapStatus SiteStatus::convertStatus(Datalog::TestStatus status)
{
	switch(status) {
	case Datalog::NoTestStatus:
		return SiteStatus::Unknown;
	case Datalog::Pass:
		return SiteStatus::Pass;
	case Datalog::Fail:
		return SiteStatus::Fail;
	}
	wxASSERT(true);
	return SiteStatus::Ready;
}

void SiteStatus::setStatus(unsigned int siteNumber, Datalog::TestStatus status)
{
	if ( status != static_cast<Datalog::TestStatus>(-1)) {

		m_status[siteNumber] = convertStatus(status);
		changeTestingSites(siteNumber, status);
	}

	if (m_view == HardBinNumbers) {
		setBinNumbersStatusBitmap(true, siteNumber);
		return;
	}
	if (m_view == SoftBinNumbers) {
		setBinNumbersStatusBitmap(false, siteNumber);
		return;
	}


	if (m_view == Pass_Fail) {
		setPassFailStatusBitmap( siteNumber);
		return;
	}


	setStatusBitmap(siteNumber, status);

	if (m_view == Yields)
	{
		setYieldStatus(siteNumber);

	}else if (m_view == Binning) {
		setBinningStatus(siteNumber);
	}
}

void SiteStatus::reset()
{
	m_siteStatus.clear();
	wxSize zeroSize(0, 0);
	m_siteSize = zeroSize;
	m_colonSize = zeroSize;
	m_countSize = zeroSize;
	m_binSize = zeroSize;
	m_leftParenSize = zeroSize;
	m_percentSize = zeroSize;
	m_rightParenSize = zeroSize;
	for (std::map<unsigned int, wxSizer*>::iterator pos = m_siteSizers.begin();
	  pos != m_siteSizers.end(); ++pos) {
		delete pos->second;
	}
	m_siteSizers.clear();
	m_line1Sizers.clear();
	m_line2Sizers.clear();
	delete m_readyBitmap;
	m_readyBitmap = 0;
	delete m_notReadyBitmap;
	m_notReadyBitmap = 0;
	delete m_testingBitmap;
	m_testingBitmap = 0;
	delete m_unknownBitmap;
	m_unknownBitmap = 0;
	delete m_passBitmap;
	m_passBitmap = 0;
	delete m_failBitmap;
	m_failBitmap = 0;
	delete m_offBitmap;
	m_offBitmap = 0;
	delete m_unloadBitmap;
	m_unloadBitmap = 0;

	DeleteBinBitmaps();
	m_staticBitmaps.clear();
	m_status.clear();
	m_siteTOwidgets.clear();
}

void SiteStatus::DeleteBinBitmaps()
{
	std::map<unsigned int, wxBitmap*>::iterator cIt;
	for(cIt = m_pSiteBinBitmaps.begin(); cIt != m_pSiteBinBitmaps.end(); ++cIt) {
		delete cIt->second;
	}
	m_pSiteBinBitmaps.clear();
}


EVXAStatus SiteStatus::CalcBinSize()
{

	if (m_binSize.GetWidth() == 0) {
		m_binSize.SetHeight(-1);

		ProgramControlBinInfoStruct *binPtr = NULL;

		ProgramControl *pProgram = TesterObjects::getProgram();
		EVXAStatus status = pProgram->GetBinInfo(binPtr);
		if ( status != EVXA::OK ) {
#ifdef LOG_EVXA
			fprintf(stderr, "CalcBinSize: ERROR in GetBinInfo: %s\n", pProgram->getStatusBuffer());
#endif
			pProgram->clearStatus();
			return status;
		}

		int  iBinCount = binPtr->d_no_bin_objs;

		wxClientDC dc(this);

		for ( int i = 0; i < iBinCount; ++i){
			//hard bins
			std::string hardBin;
			int iHardBinNumber = binPtr->d_hwbin[i];
			int iSoftBinNumber = binPtr->d_swbin[i];
			char* pHardName = (char *) "";
			char* pSoftName = binPtr->d_bin_name[i];

			SiteInformation::getInstance()->setBinNames( iHardBinNumber, iSoftBinNumber,
								   (std::string) pHardName, (std::string) pSoftName);


			if ( iHardBinNumber != (int)Datalog::MissingUInt) {
				std::ostringstream os;
				os << iHardBinNumber;
				hardBin += os.str();

				if (strlen(pHardName) != 0) {
					hardBin += ' ';
					hardBin += pHardName;
				}
			}
			if (hardBin.empty() == false) {
				wxCoord w, h;
				dc.GetTextExtent(hardBin.c_str(), &w, &h);
				m_binSize.SetWidth(w > m_binSize.GetWidth()
				  ? w : m_binSize.GetWidth());
			}

			//soft bins
			std::string softBin;
			if (iSoftBinNumber != (int)Datalog::MissingUInt) {
				std::ostringstream os;
				os << iSoftBinNumber;
				softBin += os.str();

				if (strlen(pSoftName) != 0) {
					softBin += ' ';
					softBin += pSoftName;
				}
			}
			if (softBin.empty() == false) {
				wxCoord w, h;
				dc.GetTextExtent(softBin.c_str(), &w, &h);
				m_binSize.SetWidth(w > m_binSize.GetWidth()
				  ? w : m_binSize.GetWidth());
			}
		}

	}
	return EVXA::OK;
}

EVXAStatus SiteStatus::CalcBinSize_1()
{

	if (m_binSize.GetWidth() == 0) {
		m_binSize.SetHeight(-1);

		ProgramControl *pProgram = TesterObjects::getProgram();

		ProgramControlBinInfoStruct *binDmdHwPtr = NULL;
		ProgramControlBinInfoStruct *binDmdSwPtr = NULL;

		EVXAStatus status = EVXA::OK;
		if (Helper::type == TestExecUtl) {
			status = pProgram->GetBinInfo(binDmdHwPtr);
			binDmdSwPtr = binDmdHwPtr;
		}

		if ( status != EVXA::OK ) {
#ifdef LOG_EVXA
			fprintf(stderr, "CalcBinSize: ERROR in GetBinInfo: %s\n", pProgram->getStatusBuffer());
#endif
			pProgram->clearStatus();
			return status;
		}

		int iHwBinCount = binDmdHwPtr->d_no_bin_objs;
		int iSwBinCount = binDmdSwPtr->d_no_bin_objs;

		wxClientDC dc(this);


		//hard bins
		for ( int i = 0; i < iHwBinCount; ++i){
			std::string hardBin;
			int iHardBinNumber = binDmdHwPtr->d_hwbin[i];
			const char* pHardName = "";

			SiteInformation::getInstance()->setHardBinName( iHardBinNumber, (std::string)pHardName);

			if ( iHardBinNumber != (int)Datalog::MissingUInt) {
				std::ostringstream os;
				os << iHardBinNumber;
				hardBin += os.str();

				if (strlen(pHardName) != 0) {
					hardBin += ' ';
					hardBin += pHardName;
				}
			}
			if (hardBin.empty() == false) {
				wxCoord w, h;
				dc.GetTextExtent(hardBin.c_str(), &w, &h);
				m_binSize.SetWidth(w > m_binSize.GetWidth()
				  ? w : m_binSize.GetWidth());
			}
		}


		//soft bins
		for ( int i = 0; i < iSwBinCount; ++i){

			int iSoftBinNumber = binDmdSwPtr->d_swbin[i];
			char* pSoftName = binDmdSwPtr->d_bin_name[i];

			SiteInformation::getInstance()->setSoftBinName( iSoftBinNumber, (std::string) pSoftName);

			std::string softBin;
			if (iSoftBinNumber != (int)Datalog::MissingUInt) {
				std::ostringstream os;
				os << iSoftBinNumber;
				softBin += os.str();

				if (strlen(pSoftName) != 0) {
					softBin += ' ';
					softBin += pSoftName;
				}
			}
			if (softBin.empty() == false) {
				wxCoord w, h;
				dc.GetTextExtent(softBin.c_str(), &w, &h);
				m_binSize.SetWidth(w > m_binSize.GetWidth()
				  ? w : m_binSize.GetWidth());
			}
		}

	}
	return EVXA::OK;
}

wxBoxSizer *SiteStatus::createSite(unsigned int siteNumber)
{
	wxWindowID baseId = getBaseId(siteNumber);

	wxBoxSizer *siteSizer = new wxStaticBoxSizer(new wxStaticBox(this, -1,
	  wxString::Format("Site %u", siteNumber)), wxHORIZONTAL);

	wxBoxSizer *vSizer = new wxBoxSizer(wxVERTICAL);

	std::vector<wxWindow*> vWidgets(wCount);
	wxBoxSizer *hSizer = new wxBoxSizer(wxHORIZONTAL);
	m_line1Sizers[siteNumber] = hSizer;
	wxWindow *win;
	hSizer->Add(win = new wxStaticText(this, baseId + IdLabel1, " "));
	vWidgets[wLabel1] = win;

	hSizer->Add(win = new wxStaticText(this, baseId + IdColon1, ": "));
	vWidgets[wColon1] = win;
	m_colonSize = win->GetSize();

	hSizer->Add(win = new wxStaticText(this, baseId + IdCount1, " ",
	  wxDefaultPosition, wxSize(3 * GetCharWidth(), -1),
	  wxST_NO_AUTORESIZE|wxALIGN_RIGHT));
	vWidgets[wCount1] = win;
	m_countSize = win->GetSize();

	hSizer->Add(win = new wxStaticText(this, baseId + IdBin1, " ",
	  wxDefaultPosition, m_binSize));
	vWidgets[wBin1] = win;
	m_binSize = win->GetSize();

	hSizer->Add(win = new wxStaticText(this, baseId + IdLeftParen1, "  ("));
	vWidgets[wLeftParen1] = win;
	m_leftParenSize = win->GetSize();

	wxClientDC dc(this);
	wxCoord w, h;
	dc.GetTextExtent("99.99", &w, &h);
	hSizer->Add(win = new wxStaticText(this, baseId + IdPercent1, " ",
	  wxDefaultPosition, wxSize(w, -1), wxST_NO_AUTORESIZE|wxALIGN_RIGHT));
	vWidgets[wPercent1] = win;
	m_percentSize = win->GetSize();

	hSizer->Add(win = new wxStaticText(this, baseId + IdRightParen1, "%)"));
	vWidgets[wRightParen1] = win;
	m_rightParenSize = win->GetSize();
	vSizer->Add(hSizer, 0, wxEXPAND);

	hSizer = new wxBoxSizer(wxHORIZONTAL);
	m_line2Sizers[siteNumber] = hSizer;
	hSizer->Add(win = new wxStaticText(this, baseId + IdLabel2, " "));
	vWidgets[wLabel2] = win;
	hSizer->Add(win = new wxStaticText(this, baseId + IdColon2, ": "));
	vWidgets[wColon2] = win;
	hSizer->Add(win = new wxStaticText(this, baseId + IdCount2, " ",
	  wxDefaultPosition, wxDefaultSize, wxST_NO_AUTORESIZE|wxALIGN_RIGHT));
	vWidgets[wCount2] = win;
	hSizer->Add(win = new wxStaticText(this, baseId + IdBin2, " "));
	vWidgets[wBin2] = win;
	hSizer->Add(win = new wxStaticText(this, baseId + IdLeftParen2, "  ("));
	vWidgets[wLeftParen2] = win;
	hSizer->Add(win = new wxStaticText(this, baseId + IdPercent2, " ",
	  wxDefaultPosition, wxDefaultSize, wxST_NO_AUTORESIZE|wxALIGN_RIGHT));
	vWidgets[wPercent2] = win;
	hSizer->Add(win = new wxStaticText(this, baseId + IdRightParen2, "%)"));
	vWidgets[wRightParen2] = win;
	vSizer->Add(hSizer, 0, wxEXPAND);
	if (m_readyBitmap == 0) {
		vSizer->Layout();
		int height = vSizer->GetMinSize().GetHeight();
		std::vector<std::string>labels;
		std::string readyLabel("Ready");
		std::string notReadyLabel("No Device");
		std::string testingLabel("Testing");
		std::string unknownLabel("Unknown");
		std::string passLabel("Pass");
		std::string failLabel("Fail");
		std::string offLabel("Off");
		std::string unloadLabel("Unloaded");

		labels.push_back(readyLabel);
		labels.push_back(notReadyLabel);
		labels.push_back(testingLabel);
		labels.push_back(unknownLabel);
		labels.push_back(passLabel);
		labels.push_back(failLabel);
		labels.push_back(offLabel);

		wxBitmap bitmap(200, 200);
		wxMemoryDC dc;
		dc.SelectObject(bitmap);
		int width = 0;
		for (std::vector<std::string>::const_iterator pos = labels.begin();
		  pos != labels.end(); ++pos) {
			wxCoord w, h;
			dc.GetTextExtent(pos->c_str(), &w, &h);
			w += 2 * 3;
			width = w > width ? w : width;
		}
		m_readyBitmap = createBitmap(readyLabel, *wxWHITE, width, height);
		m_notReadyBitmap = createBitmap(notReadyLabel, wxColor(225, 225, 225),
		  width, height);
		m_testingBitmap = createBitmap(testingLabel, *wxWHITE, width, height);
		m_unknownBitmap = createBitmap(unknownLabel, wxColor(255, 165, 0),
		  width, height);
		m_passBitmap = createBitmap(passLabel, passColor, width, height);
		m_failBitmap = createBitmap(failLabel, failColor, width, height);
		m_offBitmap = createBitmap(offLabel, offColor, width, height);
		m_unloadBitmap = createBitmap(unloadLabel, unloadColor, width, height);
	}

	wxStaticBitmap* pStBitmap;
	siteSizer->Add(pStBitmap = new wxStaticBitmap(this, baseId + IdBitmap,*m_readyBitmap));

	m_staticBitmaps[siteNumber]=pStBitmap;
	m_status[siteNumber] = SiteStatus::Ready;

	siteSizer->Add(3, 0);
	siteSizer->Add(vSizer, 0, wxEXPAND);
	siteSizer->Add(3, 0);

	m_siteTOwidgets[siteNumber] = vWidgets;

	return siteSizer;
}

wxBitmap *SiteStatus::createBitmap(const std::string& label,
  const wxColor& color, int width, int height)
{
	// Emperical offset to get button text centered.  GetTextExtent()
	// in 2.8 does return the right sizes.
	const unsigned int offset = 3;
	wxBitmap *bitmap = new wxBitmap(width + offset, height + offset);
	wxMemoryDC dc;
	dc.SelectObject(*bitmap);
	wxPen pen(*wxBLACK, 2, wxSOLID);
	dc.SetPen(pen);
	wxBrush brush(color, wxSOLID);
	dc.SetBrush(brush);
	dc.DrawPoint(0, 0);
	dc.DrawRectangle(1, 1, width + offset - 1, height + offset - 1);
	wxCoord w, h;
	dc.GetTextExtent(label.c_str(), &w, &h);
	dc.DrawText(label.c_str(), (width - w) / 2, (height - h) / 2);
	return bitmap;
}

void SiteStatus::onSize(wxSizeEvent& event)
{
	if (m_siteSizers.size() == 0)
		return;

	if(m_view == Pass_Fail) {
		onSize_PassFail(event);
		return;
	}


	int x = hGap;
	int y = vGap;

	int siteWidth = m_siteSize.GetWidth();
	int siteHeight = m_siteSize.GetHeight();

	unsigned int numPerRow = 0;
	bool bFixedCol = (Helper::m_iSiteResColCount > -1);
	if(bFixedCol) {
		numPerRow = Helper::m_iSiteResColCount;
		if(m_siteSizers.size() < numPerRow) {
			numPerRow = m_siteSizers.size();
		}
	}else
	{
		int width = GetClientSize().GetWidth();
		width -= hGap;
		numPerRow = width / (m_siteSize.GetWidth() + hGap);
	}

	if (numPerRow == 0) {
		numPerRow = 1;
	}

	size_t i = 0;
	std::map<unsigned int, wxSizer*>::iterator pos;
	for ( pos = m_siteSizers.begin(); pos != m_siteSizers.end(); ++pos) {

		(pos->second)->SetDimension(x, y, siteWidth, siteHeight);

		++i;
		if (i < m_siteSizers.size() && i % numPerRow == 0) {
			x = hGap;
			y += siteHeight + vGap;
		} else {
			x += siteWidth + hGap;
		}
	}

	if(bFixedCol) {
		SetScrollbars(1, 1, (hGap + siteWidth)*numPerRow, y + siteHeight + vGap);
	}else{
		SetScrollbars(0, 1, 0, y + m_siteSize.GetHeight() + vGap);
	}

	//flags sizer and its child windows to have their sizes renegotiated
	wxSizer* sizer = m_siteSizers.begin()->second;
	wxStaticBoxSizer* stsizer = (wxStaticBoxSizer*)sizer;
	wxStaticBox* pSt = stsizer->GetStaticBox();

#ifdef __WXGTK__
	GtkWidget  *widget = GTK_WIDGET(pSt->m_widget);
	gtk_widget_queue_resize(widget);
#endif

}

void SiteStatus::onSize_PassFail(wxSizeEvent& event)
{
	if (m_siteSizers.size() == 0)
		return;

	int width1 = 0, height1 = 0;
	if(m_unknownBitmap) {
		width1 = m_unknownBitmap->GetWidth();
		height1 = m_unknownBitmap->GetHeight();
	}

	unsigned int numPerRow = 0;
	bool bFixedCol = (Helper::m_iSiteResColCount > -1);
	if( bFixedCol ) {

		numPerRow = Helper::m_iSiteResColCount;
		if(m_siteSizers.size() < numPerRow) {
			numPerRow = m_siteSizers.size();
		}
	}else{
		int width = GetClientSize().GetWidth();
		width -= 2*hGap;
		numPerRow = 1 + (width - width1)/ (width1 - 2);
	}

	if (numPerRow == 0) {
		numPerRow = 1;
	}

	int x = hGap;
	int y = vGap;
	size_t i = 0;

	std::map<unsigned int, wxStaticBitmap*>::iterator pos;
	for (pos = m_staticBitmaps.begin();pos != m_staticBitmaps.end(); ++pos) {

		(pos->second)->Move(x, y);
		++i;
		if (i < m_siteSizers.size() && i % numPerRow == 0) {
			x = hGap;
			y += height1 - 2;
		} else {
			x += width1 - 2;
		}
	}

	if(bFixedCol) {
		SetScrollbars(1, 1, hGap + (width1-2)*numPerRow+hGap + hGap, y + height1 + vGap);
	}else{
		SetScrollbars(0, 1, 0, y + m_siteSize.GetHeight() + vGap);
	}

	wxStaticBitmap* stBtm = m_staticBitmaps.begin()->second;

#ifdef __WXGTK__
	GtkWidget  *widget = GTK_WIDGET(stBtm->m_widget);
	gtk_widget_queue_resize(widget);
#endif

}

void SiteStatus::OnScroll(wxScrollWinEvent& event)
{
	if( m_siteSizers.empty())
		return;

	if(m_view == Pass_Fail) {
		event.Skip();
		return;
	}

	int pos = event.GetPosition();
	wxPoint pt(0, pos);

	int width = GetClientSize().GetWidth() - hGap;
	int height = GetClientSize().GetHeight() - vGap;

	unsigned int numPerRow = width / (m_siteSize.GetWidth() + hGap);
	if (numPerRow == 0) {
		numPerRow = 1;
	}

	int y = vGap + m_siteSize.GetHeight();
	unsigned int numRow = pt.y / y;
	unsigned int rowCountInView = 1 + (height / y) + 1;

	unsigned int apprxInd1 = numRow*numPerRow;
	unsigned int apprxInd2 = apprxInd1 + rowCountInView*numPerRow;

	TestExecType type;
	if (TesterObjects::getProgram()->getTestExecType(type) != EVXA::OK) {
		::wxMessageBox("Can not determine tester executive type\n");
		return;
	}

	if (type == TestExecUtl ) {
		apprxInd1+=1;

		if (apprxInd2> m_siteSizers.size()) {
			apprxInd2 = m_siteSizers.size();
		}
	}

	for(unsigned int ind = apprxInd1; ind <= apprxInd2; ++ind) {
		wxSizer* sizer = m_siteSizers[ind];
		wxStaticBoxSizer* stsizer = (wxStaticBoxSizer*)sizer;
		wxStaticBox* pSt = stsizer->GetStaticBox();//

	#ifdef __WXGTK__
		GtkWidget  *widget = GTK_WIDGET(pSt->m_widget);
		gtk_widget_queue_resize(widget);
	#endif

	}

	event.Skip();
}

void SiteStatus::hideAllControls()
{
	std::map<unsigned int,Helper::SiteState>::const_iterator pos;
	for ( pos = m_siteStatus.begin(); pos != m_siteStatus.end(); ++pos) {
		unsigned int siteNumber = pos->first;

		wxSizer *sizer = m_line1Sizers[siteNumber];
		wxWindow *win = m_siteTOwidgets[siteNumber][wLabel1];
		win->Show(false);
		sizer->SetItemMinSize(win, wxSize(0, 0));

		win = m_siteTOwidgets[siteNumber][wColon1];
		win->Show(false);
		sizer->SetItemMinSize(win, wxSize(0, 0));

		win = m_siteTOwidgets[siteNumber][wCount1];
		win->Show(false);
		sizer->SetItemMinSize(win, wxSize(0, 0));

		win = m_siteTOwidgets[siteNumber][wBin1];
		win->Show(false);
		sizer->SetItemMinSize(win, wxSize(0, 0));

		win = m_siteTOwidgets[siteNumber][wLeftParen1];
		win->Show(false);
		sizer->SetItemMinSize(win, wxSize(0, 0));

		win = m_siteTOwidgets[siteNumber][wPercent1];
		win->Show(false);
		sizer->SetItemMinSize(win, wxSize(0, 0));

		win = m_siteTOwidgets[siteNumber][wRightParen1];
		win->Show(false);
		sizer->SetItemMinSize(win, wxSize(0, 0));

		sizer = m_line2Sizers[siteNumber];
		win = m_siteTOwidgets[siteNumber][wLabel2];
		win->Show(false);
		sizer->SetItemMinSize(win, wxSize(0, 0));
		win = m_siteTOwidgets[siteNumber][wColon2];
		win->Show(false);
		sizer->SetItemMinSize(win, wxSize(0, 0));
		win = m_siteTOwidgets[siteNumber][wCount2];
		win->Show(false);
		sizer->SetItemMinSize(win, wxSize(0, 0));
		win = m_siteTOwidgets[siteNumber][wBin2];
		win->Show(false);
		sizer->SetItemMinSize(win, wxSize(0, 0));
		win = m_siteTOwidgets[siteNumber][wLeftParen2];
		win->Show(false);
		sizer->SetItemMinSize(win, wxSize(0, 0));
		win = m_siteTOwidgets[siteNumber][wPercent2];
		win->Show(false);
		sizer->SetItemMinSize(win, wxSize(0, 0));
		win = m_siteTOwidgets[siteNumber][wRightParen2];
		win->Show(false);
		sizer->SetItemMinSize(win, wxSize(0, 0));
	}

}

void SiteStatus::set_StatusOnly_View()
{
	if( m_prevView == Pass_Fail ){
			recover_after_PassFail_View();
	}

	hideAllControls();

	if(m_prevView == HardBinNumbers ||m_prevView == SoftBinNumbers ||
	   m_prevView == Pass_Fail )
	{
		std::map<unsigned int,Helper::SiteState>::const_iterator pos;
		for ( pos = m_siteStatus.begin(); pos != m_siteStatus.end(); ++pos) {
			setStatusBitmap_1(pos->first);
		}
	}
}


void SiteStatus::set_HardBinNumbers_View()
{
	if( m_prevView == Pass_Fail ){
			recover_after_PassFail_View();
	}

	hideAllControls();

	std::map<unsigned int,Helper::SiteState>::const_iterator pos;
	for ( pos = m_siteStatus.begin(); pos != m_siteStatus.end(); ++pos) {
		setBinNumbersStatusBitmap(true, pos->first);
	}
}

void SiteStatus::set_SoftBinNumbers_View()
{
	if( m_prevView == Pass_Fail ){
			recover_after_PassFail_View();
	}

	hideAllControls();

	std::map<unsigned int,Helper::SiteState>::const_iterator pos;
	for ( pos = m_siteStatus.begin(); pos != m_siteStatus.end(); ++pos) {
		setBinNumbersStatusBitmap(false, pos->first);
	}
}

void SiteStatus::set_PassFail_View()
{
	hideAllControls();
	std::map<unsigned int, wxSizer*>::iterator itSizer;

	for (itSizer = m_siteSizers.begin(); itSizer != m_siteSizers.end(); ++itSizer) {

		(itSizer->second)->Detach(m_staticBitmaps[itSizer->first]);
		wxStaticBox *box = ((wxStaticBoxSizer*)(itSizer->second))->GetStaticBox();
		 box->Hide();
		(itSizer->second)->Layout();
	}


	std::map<unsigned int,Helper::SiteState>::const_iterator pos;
	for ( pos = m_siteStatus.begin(); pos != m_siteStatus.end(); ++pos) {
		setPassFailStatusBitmap( pos->first);
	}

}

void SiteStatus::recover_after_PassFail_View()
{
	std::map<unsigned int, wxSizer*>::iterator itSizer;

	for (itSizer = m_siteSizers.begin(); itSizer != m_siteSizers.end(); ++itSizer) {

		(itSizer->second)->Insert(0, m_staticBitmaps[itSizer->first]);
		wxStaticBox *box = ((wxStaticBoxSizer*)(itSizer->second))->GetStaticBox();
		 box->Show();
	}
}

void SiteStatus::set_Yield_View()
{
	if( m_prevView == Pass_Fail ){
			recover_after_PassFail_View();
	}

	wxString label1("Pass");
	wxString label2("Fail");

	std::map<unsigned int,Helper::SiteState>::const_iterator pos;

	for (pos = m_siteStatus.begin(); pos != m_siteStatus.end(); ++pos) {

		 unsigned int siteNumber = pos->first;
		wxStaticText *label1Text = dynamic_cast<wxStaticText*>(m_siteTOwidgets[siteNumber][wLabel1]);
		label1Text->Show(true);
		label1Text->SetLabel(label1);

		wxSize label1Size = label1Text->GetSize();
		wxStaticText *label2Text = dynamic_cast<wxStaticText*>(m_siteTOwidgets[siteNumber][wLabel2]);
		label2Text->Show(true);
		label2Text->SetLabel(label2);

		wxSize label2Size = label2Text->GetSize();
		label1Size.SetWidth(label1Size.GetWidth() > label2Size.GetWidth() ?
			  label1Size.GetWidth() : label2Size.GetWidth());

		wxSizer *sizer = m_line1Sizers[pos->first];
		sizer->SetItemMinSize(label1Text, label1Size);
		wxWindow *win = m_siteTOwidgets[siteNumber][wColon1];
		win->Show(true);
		sizer->SetItemMinSize(win, m_colonSize);

		win = m_siteTOwidgets[siteNumber][wBin1];
		win->Show(false);
		sizer->SetItemMinSize(win, wxSize(0, 0));

		win = m_siteTOwidgets[siteNumber][wCount1];
		win->Show(true);
		sizer->SetItemMinSize(win, m_countSize);

		win = m_siteTOwidgets[siteNumber][wLeftParen1];
		win->Show(true);
		sizer->SetItemMinSize(win, m_leftParenSize);

		win = m_siteTOwidgets[siteNumber][wPercent1];
		win->Show(true);
		sizer->SetItemMinSize(win, m_percentSize);

		win = m_siteTOwidgets[siteNumber][wRightParen1];
		win->Show(true);
		sizer->SetItemMinSize(win, m_rightParenSize);

		sizer = m_line2Sizers[pos->first];
		sizer->SetItemMinSize(label2Text, label1Size);
		win = m_siteTOwidgets[siteNumber][wColon2];
		win->Show(true);
		sizer->SetItemMinSize(win, m_colonSize);

		win = m_siteTOwidgets[siteNumber][wBin2];
		win->Show(false);
		sizer->SetItemMinSize(win, wxSize(0, 0));

		win = m_siteTOwidgets[siteNumber][wCount2];
		win->Show(true);
		sizer->SetItemMinSize(win, m_countSize);

		win = m_siteTOwidgets[siteNumber][wLeftParen2];
		win->Show(true);
		sizer->SetItemMinSize(win, m_leftParenSize);

		win = m_siteTOwidgets[siteNumber][wPercent2];
		win->Show(true);
		sizer->SetItemMinSize(win, m_percentSize);

		win = m_siteTOwidgets[siteNumber][wRightParen2];
		win->Show(true);
		sizer->SetItemMinSize(win, m_rightParenSize);

		setYieldStatus(pos->first);
	}

	if(m_prevView == HardBinNumbers ||m_prevView == SoftBinNumbers ||
	   m_prevView == Pass_Fail )
	{
		std::map<unsigned int,Helper::SiteState>::const_iterator pos;
		for ( pos = m_siteStatus.begin(); pos != m_siteStatus.end(); ++pos) {
			setStatusBitmap_1(pos->first);
		}
	}


}

void SiteStatus::set_Binning_View()
{
	if( m_prevView == Pass_Fail ){
			recover_after_PassFail_View();
	}

	wxString label1("HB");
	wxString label2("SB");

	std::map<unsigned int,Helper::SiteState>::const_iterator pos;

	for (pos = m_siteStatus.begin(); pos != m_siteStatus.end(); ++pos) {

		unsigned int siteNumber = pos->first;
		wxStaticText *label1Text = dynamic_cast<wxStaticText*>(m_siteTOwidgets[siteNumber][wLabel1]);
		label1Text->Show(true);
		label1Text->SetLabel(label1);

		wxSize label1Size = label1Text->GetSize();
		wxStaticText *label2Text = dynamic_cast<wxStaticText*>(m_siteTOwidgets[siteNumber][wLabel2]);
		label2Text->Show(true);
		label2Text->SetLabel(label2);

		wxSize label2Size = label2Text->GetSize();
		label1Size.SetWidth(label1Size.GetWidth() > label2Size.GetWidth() ?
			  label1Size.GetWidth() : label2Size.GetWidth());

		wxSizer *sizer = m_line1Sizers[pos->first];
		sizer->SetItemMinSize(label1Text, label1Size);
		wxWindow *win = m_siteTOwidgets[siteNumber][wColon1];
		win->Show(true);
		sizer->SetItemMinSize(win, m_colonSize);


		win = m_siteTOwidgets[siteNumber][wCount1];
		win->Show(false);
		sizer->SetItemMinSize(win, wxSize(0, 0));

		win = m_siteTOwidgets[siteNumber][wBin1];
		win->Show(true);
		sizer->SetItemMinSize(win, m_binSize);

		win = m_siteTOwidgets[siteNumber][wLeftParen1];
		win->Show(false);
		sizer->SetItemMinSize(win, wxSize(0, 0));

		win = m_siteTOwidgets[siteNumber][wPercent1];
		win->Show(false);
		sizer->SetItemMinSize(win, wxSize(0, 0));

		win = m_siteTOwidgets[siteNumber][wRightParen1];
		win->Show(false);
		sizer->SetItemMinSize(win, wxSize(0, 0));


		sizer = m_line2Sizers[pos->first];
		sizer->SetItemMinSize(label2Text, label1Size);
		win = m_siteTOwidgets[siteNumber][wColon2];
		win->Show(true);
		sizer->SetItemMinSize(win, m_colonSize);

		win = m_siteTOwidgets[siteNumber][wCount2];
		win->Show(false);
		sizer->SetItemMinSize(win, wxSize(0, 0));
		win = m_siteTOwidgets[siteNumber][wBin2];
		win->Show(true);
		sizer->SetItemMinSize(win, m_binSize);
		win = m_siteTOwidgets[siteNumber][wLeftParen2];
		win->Show(false);
		sizer->SetItemMinSize(win, wxSize(0, 0));
		win = m_siteTOwidgets[siteNumber][wPercent2];
		win->Show(false);
		sizer->SetItemMinSize(win, wxSize(0, 0));
		win = m_siteTOwidgets[siteNumber][wRightParen2];
		win->Show(false);
		sizer->SetItemMinSize(win, wxSize(0, 0));

		setBinningStatus(pos->first);
	}

	if(m_prevView == HardBinNumbers ||m_prevView == SoftBinNumbers ||
	   m_prevView == Pass_Fail )
	{
		std::map<unsigned int,Helper::SiteState>::const_iterator pos;
		for ( pos = m_siteStatus.begin(); pos != m_siteStatus.end(); ++pos) {
			setStatusBitmap_1(pos->first);
		}
	}

}

void SiteStatus::setYieldStatus(unsigned int siteNumber )
{
	wxStaticText *text = dynamic_cast<wxStaticText*>(m_siteTOwidgets[siteNumber][wCount1]);

	text->SetLabel(wxString::Format("%u", SiteInformation::getInstance()->
	  getPassCount(siteNumber)));

	wxCoord w, h;
	wxClientDC dc(this);
	dc.GetTextExtent(text->GetLabel(), &w, &h);
	if (w + 2 > m_countSize.GetWidth()) {
		m_countSize.SetWidth(w + 2);
		// Force the a re-layout of the sites.
		setView(m_view);
	}
	wxString yield;
	if (SiteInformation::getInstance()->getPassYield(siteNumber) == 0) {
		yield = "0";
	} else if (SiteInformation::getInstance()->getPassYield(siteNumber)
	  == 100.0) {
		yield = "100";
	} else {
		yield = wxString::Format("%2.2f", SiteInformation::getInstance()->
		  getPassYield(siteNumber));
	}
	dynamic_cast<wxStaticText*>(m_siteTOwidgets[siteNumber][wPercent1])->SetLabel(yield);

	text = dynamic_cast<wxStaticText*>(m_siteTOwidgets[siteNumber][wCount2]);
	text->SetLabel(wxString::Format("%u", SiteInformation::getInstance()->
	  getFailCount(siteNumber)));
	dc.GetTextExtent(text->GetLabel(), &w, &h);
	if (w + 2 > m_countSize.GetWidth()) {
		m_countSize.SetWidth(w + 2);
		// Force the a re-layout of the sites.
		setView(m_view);
	}
	if (SiteInformation::getInstance()->getFailYield(siteNumber) == 0) {
		yield = "0";
	} else if (SiteInformation::getInstance()->getFailYield(siteNumber)
	  == 100.0) {
		yield = "100";
	} else {
		yield = wxString::Format("%2.2f", SiteInformation::getInstance()->
		  getFailYield(siteNumber));
	}

	dynamic_cast<wxStaticText*>(m_siteTOwidgets[siteNumber][wPercent2])->SetLabel(yield);

}

void SiteStatus::setBinningStatus(unsigned int siteNumber)
{
	std::string hardBin;

	if (m_siteStatus[siteNumber] == Helper::Selected &&
	  SiteInformation::getInstance()->getHardBinNumber(siteNumber) !=
	  Datalog::MissingUInt) {
		std::ostringstream os;
		os << SiteInformation::getInstance()->getHardBinNumber(siteNumber);
		hardBin += os.str();
		if (SiteInformation::getInstance()->
		  getHardBinName(siteNumber).empty() == false) {
			hardBin += ' ' + SiteInformation::getInstance()->
			  getHardBinName(siteNumber);
		}
	}

	dynamic_cast<wxStaticText*>(m_siteTOwidgets[siteNumber][wBin1])->SetLabel(hardBin.c_str());

	std::string softBin;
	if (m_siteStatus[siteNumber] == Helper::Selected &&
	  SiteInformation::getInstance()->getSoftBinNumber(siteNumber) !=
	  Datalog::MissingUInt) {
		std::ostringstream os;
		os << SiteInformation::getInstance()->getSoftBinNumber(siteNumber);
		softBin += os.str();
		if (SiteInformation::getInstance()->
		  getSoftBinName(siteNumber).empty() == false) {
			softBin += ' ' + SiteInformation::getInstance()->
			  getSoftBinName(siteNumber);
		}
	}

	dynamic_cast<wxStaticText*>(m_siteTOwidgets[siteNumber][wBin2])->SetLabel(softBin.c_str());

}


void SiteStatus::onUpdateSites(wxTimerEvent& event)
{
#ifdef LOG_EVXA
	//fprintf(stderr, "UPDATE_SITES_TIMER\n\n\n");
#endif

	g_mutTestingSites.Lock();
	if (!g_testingSites.empty()) {
#ifdef LOG_EVXA
	//fprintf(stderr, "NOT EMPTY\n\n\n\n");
#endif

		std::map<unsigned int, SiteResult>::iterator it;

		for(it = g_testingSites.begin(); it != g_testingSites.end(); ++it) {

			if (it->second != SITE_PASS &&  it->second != SITE_FAIL && it->second != SITE_NO_RESULT) {

				SetBitmap(it->first, Testing);
			}
		}
		g_testingSites.clear();
	}
	g_mutTestingSites.Unlock();

}


void SiteStatus::onStartTimer(wxCommandEvent& event)
{
	StartTimer();
}

