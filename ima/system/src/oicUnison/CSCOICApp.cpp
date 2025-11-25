#include <iostream>
#include <sstream>
#if defined(_MSC_VER)
#include "getopts.h"
#else
#include <fcntl.h>
#include <getopt.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#endif
#include "CSCOICApp.h"
#include "CSCOICControl.h"
#include "CSCOICFrame.h"
#include "CSCOICTesterObjects.h"
#include "CSCOICProperties.h"


// VERSION INFO - AUTOUPDATE BY CLEARCASE TRIGGER - DO NOT MODIFY
//#define COMPONENT "OIC"
//#define CCASE_ID_STR ""
//#define CCASE_BUGFIX_LABEL ""
//#define BASELINE "V1.0.0 BLD8"
// VERSION INFO - AUTOUPDATE BY CLEARCASE TRIGGER - DO NOT MODIFY

using namespace CSC::OIC;

static const std::string lockFile("/tmp/.oic.pid");

IMPLEMENT_APP(App)

namespace {
bool initXML()
{
	bool bRet = false;
	try {
		XMLPlatformUtils::Initialize();
		bRet = true;
	}
	catch(const XMLException& toCatch)
	{
		char *pMsg = XMLString::transcode(toCatch.getMessage());
			XERCES_STD_QUALIFIER cerr << "Error during Xerces-c Initialization.\n"
			   << "  Exception message:" << pMsg;
		XMLString::release(&pMsg);
	}
	return bRet;
}

void unsetXML()
{
	XMLPlatformUtils::Terminate();
}

}
bool App::OnInit()
{
	// Initialize the XML library before attempting to the load the OIC properities.
	if (!initXML())
		return false;

	std::string hostName("localhost");
	std::string loadPath;
#if defined(_MSC_VER)

	Options options;
	options.addOption("j", "job", "Job File", true);
	options.addOption("v", "version", "Display version", false);
	if (options.parseOptions(wxApp::argc, wxApp::argv)) {
		int optIndex;
		while ((optIndex = options.cycleOptions()) >= 0) {
			switch(optIndex) {
			  case 0:   // --job
				loadPath = options.getArgs(optIndex);
				break;
			  case 1:   // --version
				std::cout << "Baseline: " << BASELINE << std::endl;
				return false;
			}
		}
	}
#else

	Helper::GetTesterName(hostName);
	bool ret = Helper::parse_command_line(argc, argv, loadPath);
	if(ret == false) {
		return ret;
	}

#endif

	wxPoint framePosition;
	wxSize frameSize(0, 600);
	wxRect frameRect = Properties::getInstance()->getFrameRect();
	if (frameRect.width > 0 && frameRect.height > 0) {
		framePosition.x = frameRect.x;
		framePosition.y = frameRect.y;
		frameSize.SetWidth(frameRect.width);
		frameSize.SetHeight(frameRect.height);
	}
	Frame *frame; 
	SetTopWindow(frame = new Frame(0, -1, "", framePosition, frameSize)); 

	wxRect r = frame->GetRect();

	unsigned int y = (r.y + (r.height / 2)) + Control::getInstance()->
	  GetRect().GetBottom() + 10;
	wxPoint yieldPosition;
	wxSize yieldSize(600, 200);
	yieldPosition.x = (r.x + (r.width / 2)) - (yieldSize.GetWidth() / 2);
	yieldPosition.y = y;
	wxRect yieldRect = Properties::getInstance()->getYieldRect();
	if (yieldRect.width > 0 && yieldRect.height > 0) {
		yieldPosition.x = yieldRect.x;
		yieldPosition.y = yieldRect.y;
		yieldSize.SetWidth(yieldRect.width);
		yieldSize.SetHeight(yieldRect.height);
	}
	m_yieldDisplay = new YieldFrame(0, -1, yieldPosition, yieldSize);
	if (Properties::getInstance()->showYield() == true) {
		m_yieldDisplay->Show(true);
		m_yieldDisplay->Raise();
	}

	wxPoint hardBinPosition;
	wxSize hardBinSize(500, 200);
	hardBinPosition.x = (r.x + (r.width / 2)) - hardBinSize.GetWidth() - 10;
	hardBinPosition.y = y;
	wxRect hardBinRect = Properties::getInstance()->getHardBinRect();
	if (hardBinRect.width > 0 && hardBinRect.height > 0) {
		hardBinPosition.x = hardBinRect.x;
		hardBinPosition.y = hardBinRect.y;
		hardBinSize.SetWidth(hardBinRect.width);
		hardBinSize.SetHeight(hardBinRect.height);
	}
	m_hardBinDisplay = new BinFrame(0, -1, BinFrame::HardBins,
	  hardBinPosition, hardBinSize);
	if (Properties::getInstance()->showHardBin() == true) {
		m_hardBinDisplay->Show(true);
		m_hardBinDisplay->Raise();
	}

	wxPoint softBinPosition;
	wxSize softBinSize(500, 200);
	softBinPosition.x = (r.x + (r.width / 2)) + 10;
	softBinPosition.y = y;
	wxRect softBinRect = Properties::getInstance()->getSoftBinRect();
	if (softBinRect.width > 0 && softBinRect.height > 0) {
		softBinPosition.x = softBinRect.x;
		softBinPosition.y = softBinRect.y;
		softBinSize.SetWidth(softBinRect.width);
		softBinSize.SetHeight(softBinRect.height);
	}
	m_softBinDisplay = new BinFrame(0, -1, BinFrame::SoftBins,
	  softBinPosition, softBinSize);
	if (Properties::getInstance()->showSoftBin() == true) {
		m_softBinDisplay->Show(true);
		m_softBinDisplay->Raise();
	}

	Control::getInstance()->setHostName(hostName);
	Control::getInstance()->setLoadPath(loadPath);

	if(!loadPath.empty()) {
		if (::wxFileExists(loadPath) == true) {

			wxCommandEvent e(wxEVT_COMMAND_BUTTON_CLICKED,Control::getInstance()->getActionId());
			Control::getInstance()->AddPendingEvent(e);
		}else{

			char err_msg[256];
			sprintf(err_msg, "Error loading program: %s.\n File does not exist.", loadPath.c_str());
			::wxMessageBox(err_msg, "Error", wxICON_ERROR|wxOK);
			loadPath = "";
		}
	}


#if !defined(_MSC_VER)
	int fd = ::open(lockFile.c_str(), O_WRONLY|O_CREAT|O_TRUNC);
	if (fd != -1) {
		::fchmod(fd, S_IRUSR|S_IWUSR|S_IRGRP|S_IWGRP|S_IROTH|S_IWOTH);
		std::ostringstream os;
		os << ::getpid() << std::endl;
		::write(fd, os.str().c_str(), os.str().size());
		::close(fd);
	}
#endif

	wxString strUnl;
	Helper::m_bShowUnloaded = true;
	if(::wxGetEnv( "DISPLAY_UNLOADED_SITES", &strUnl) == true) {
		long val;
		bool bToNumb = strUnl.ToLong(&val);
		if(bToNumb && val == 1) {
			Helper::m_bShowUnloaded = true;
		}else{
			Helper::m_bShowUnloaded = false;
		}
	}

	wxString strColCount;
	Helper::m_iSiteResColCount = -1;
	if(::wxGetEnv( "SITES_PER_ROW", &strColCount) == true) {
		long val;
		bool bToNumb = strColCount.ToLong(&val);
		if(bToNumb && val > 0) {
			Helper::m_iSiteResColCount = val;
		}else{
			Helper::m_iSiteResColCount = -1;
		}
	}

	return true;
}

int App::OnExit()
{
	unsetXML();
	TesterObjects::unload();
	Helper::CleaUnknownArgs();

#if !defined(_MSC_VER)
	::unlink(lockFile.c_str());
#endif
	return 0;
}

