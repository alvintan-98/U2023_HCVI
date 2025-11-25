#include <iostream>
#include <sstream>
#include <fcntl.h>
#include <getopt.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include "CSCQAFApp.h"
#include "CSCQAFFrame.h"
#include "wx/filename.h"

// VERSION INFO - AUTOUPDATE BY CLEARCASE TRIGGER - DO NOT MODIFY
#define COMPONENT "OIC"
#define CCASE_ID_STR ""
#define CCASE_BUGFIX_LABEL ""
#define BASELINE "N/A - not an official release"
// VERSION INFO - AUTOUPDATE BY CLEARCASE TRIGGER - DO NOT MODIFY

static const std::string lockFile("/tmp/.qaf.pid");

IMPLEMENT_APP(MyApp)

bool MyApp::OnInit()
{
	static struct option args[] = {
	  { "help",		0, 0, 'h' },
	  { "tester",	0, 0, 't' },
	  { "version",	0, 0, 'v' },
	  { 0,			0, 0, 0   }
	};
	while (1) {
		int optIndex = 0;
		int opt = ::getopt_long(argc, argv, "ht:v", args, &optIndex);
		if (opt == -1) {
			break;
		}
		switch (opt) {
		  case 'h':
			return printHelp();
		  case 'v':
			std::cout << "Version ID: " << CCASE_ID_STR << std::endl;
			std::cout << "Baseline: " << BASELINE << std::endl;
			return false;
		  case ':':
		  case '?':
			return printHelp();
		}
	}

	wxPoint framePosition;
	wxSize frameSize(1100, 800);
	framePosition.x = 100;
	framePosition.y = 100;
#if 0
	wxRect frameRect = Properties::getInstance()->getFrameRect();
	if (frameRect.width > 0 && frameRect.height > 0) {
		framePosition.x = frameRect.x;
		framePosition.y = frameRect.y;
		frameSize.SetWidth(frameRect.width);
		frameSize.SetHeight(frameRect.height);
	}
#endif

	// Initialize the XML result handler
	CSCCmdResult::initXML();

	qafFrame *frame;
	SetTopWindow(frame = new qafFrame(0, -1, "", framePosition, frameSize));

#if 0
	wxRect r = frame->GetRect();
#endif


	int fd = ::open(lockFile.c_str(), O_WRONLY|O_CREAT|O_TRUNC);
	if (fd != -1) {
		::fchmod(fd, S_IRUSR|S_IWUSR|S_IRGRP|S_IWGRP|S_IROTH|S_IWOTH);
		std::ostringstream os;
		os << ::getpid() << std::endl;
		::write(fd, os.str().c_str(), os.str().size());
		::close(fd);
	}

	return true;
}

int MyApp::OnExit()
{
	::unlink(lockFile.c_str());
	return 0;
}

bool MyApp::printHelp()
{
	std::cout << "Usage:" << std::endl;
	std::cout << "  oic [options [args]] [<job path>]" << std::endl
	  << std::endl;
	std::cout << "  Options:" << std::endl;
	std::cout << "  --help              -h                Displays this information" << std::endl;
	std::cout << "  --version           -v                Display version" << std::endl;
	return false;
}
