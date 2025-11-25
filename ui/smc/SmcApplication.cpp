#include "SmcApplication.h"
#include "SmcTesterConfig.h"
#include "SmcMainFrame.h"
#include "SmcRoleManager.h"
#include "SmcPdbClient.h"

#include <TestProg.hxx>
#include <evxa/ProgramControl.hxx>

using namespace UDS;
 
#ifndef PRIMITIVES_H
#endif
#ifndef TESTPROG_HXX
#endif
#ifndef _WX_UTILSH__
#include <wx/utils.h>
#endif

#include <wx/cmdline.h>
#include <wx/config.h>


#ifdef __WXGTK__
// do some platform specific things... namely with X11 data structures
// so we can talk with enVision
#include <X11/Xlib.h>
extern Display *DisplayP; 
extern Window WindowID;
#endif

// the code below defines a IMPLEMENT_WXWIN_MAIN macro which you can use if
// your compiler really, really wants main() to be in your main program (e.g.
// hello.cpp). Now IMPLEMENT_APP should add this code if required.
#ifdef IMPLEMENT_WXWIN_MAIN
#undef IMPLEMENT_WXWIN_MAIN
#endif

void check_for_wait()
{
 int wait_on_start = 0; 
    if(getenv("SMCPLUS_WAIT_ON_START") != NULL) 
        wait_on_start = 1; 
    
    while (wait_on_start == 1) 
    {
        sleep (1);
    }
}

// need to redirect the main to be a tr_main to be enVision.
#define IMPLEMENT_WXWIN_MAIN \
    int tr_main(int argc, char **argv) \
{ \
    check_for_wait(); \
    return wxEntry(argc, argv); \
}

// Create a new application object: this macro will allow wxWidgets to create
// the application object during program execution (it's better than using a
// static object for many reasons) and also implements the accessor function
// wxGetApp() which will return the reference of the right type (i.e. MyApp and
// not wxApp)
 
/** @note IMPLEMENT_APP(className) is used in the wxWidgets 
    application class implementation file to make the application
    class known to wxWidgets for dynamic construction. You use
    this instead of the Old form: MyApp myApp; 
    the new form: IMPLEMENT_APP(MyApp)
*/ 
IMPLEMENT_APP( SmcApplication )

/** @note IMPLEMENT_CLASS(className, baseClassName) is used in
    a C++ implementation file to complete the declaration of a 
    class that has run-time type information. The same as 
    IMPLEMENT_ABSTRACT_CLASS.
*/
IMPLEMENT_CLASS(SmcApplication, wxApp)
 

/** This must be provided by the application, and will usually 
    create the application's main window, optionally calling
    wxApp::SetTopWindow. You may use OnExit to clean up anything
    initialized here, provided that the function returns true.
    Notice that if you want to to use the command line processing 
    provided by wxWidgets you have to call the base class version 
    in the derived class OnInit().

    @return  bool true to continue processing, false to exit the
    application immediately.
*/
bool SmcApplication::OnInit()
{
    m_iRestartTester = SMC_EXIT_NO_UNLOAD_NO_RT;
	tr_sp->SetSmcPid(getpid());
	//cerr << "tr_sp->GetSmcPid() "  << tr_sp->GetSmcPid() << endl;

	SetAppName ("smcplus");
	SetVendorName ("LTX-Credence Corporation");

#if wxUSE_SYSTEM_OPTIONS
	wxSystemOptions::SetOption(wxT("no-maskblt"), 1);
#endif

	wxInitAllImageHandlers();
#if wxUSE_LIBPNG
	wxImage::AddHandler(new wxPNGHandler);
#endif
#if wxUSE_LIBJPEG
	wxImage::AddHandler(new wxJPEGHandler);
#endif
#if wxUSE_GIF
	wxImage::AddHandler(new wxGIFHandler);
#endif

	//  wxFileSystem::AddHandler(new wxZipFSHandler);

    // create application frame
	SmcMainFrame* frame = CreateMainFrame();

    char* pid = getenv("START_FROM_START_DIAG");
    if (pid)
    {
        kill((pid_t)atoi(pid), SIGKILL);
    }

#ifdef __WXGTK__ 
	DisplayP = (Display *)wxGetDisplay();
	WindowID = (Window)frame->GetId();	// this isnt right OR there is no handler for it.
	// fprintf ( stderr, "levelsToolApp::OnInit() DisplayP = %X, WindowID = %X\n", DisplayP, WindowID );
#endif

//	frame->Layout ();  // open application frame
	frame->Show (true);
	SetTopWindow (frame); 

    SharedMemory::lock shmLock;
#ifdef __WXGTK__ 
    EV_CURTP->GetProgramControlPtr()->setWindowId(WindowID);
#endif

	if (!EV_CURTP->GetUDSGlobalOptions())
	{
		wxMessageBox("Failed to create GetUDSGlobalOptions object!","Shmem Error:",wxOK | wxICON_ERROR,frame);
		//cerr << "Shmem Error: Failed to create GetUDSGlobalOptions object!" << endl;
		frame->Quit();
        return true;
	}

    EV_CURTP->SetDiagBreakpoint();

	// If diagnostic session started from optool the test program should be unloaded and loaded 
	// again before running SMC+. 
	// This needs to be done as each task should be initialized only once in current 
	// diagnostic session and there is no way for SMC+ to get information which tasks 
	// have been initialized before its start.
	if(EV_CURTP->GetUDSGlobalOptions()->GetUserRole() != UDS::ROLE_UNDEFINED)
	{
		wxMessageBox("Before running SMC+ unload and load test program in OpTool.", "Initialization Error:",wxOK | wxICON_ERROR,frame);
		//cerr << "Initialization Error: Before running SMC+ unload and load test program in OpTool." << endl;
		frame->Quit();
        return true;
	}

	if (!EV_CURTP->GetUDSGlobalTaskList())
	{
		wxMessageBox("Failed to create GetUDSGlobalTaskList object!","Shmem Error:",wxOK | wxICON_ERROR,frame);
		//cerr << "Shmem Error: Failed to create GetUDSGlobalTaskList object!" << endl;
		frame->Quit();
        return true;
	}


	// Obtain tester inventory info
	try {
		if(SmcTesterConfig::getInstance().systemConfigurator() == SmcTesterConfig::SC_UNKOWN)
		{
			wxString msg = wxString::Format("Non expected System Configurator \"%s\" detected.", 
											SmcTesterConfig::getInstance().sysConfiguratorName()); 
			wxMessageBox(msg,"TesterBus Error:",wxOK | wxICON_ERROR,frame);
			//std::cout << "TesterBus Error: " <<  msg.c_str() << std::endl;
			frame->Quit();
			return true;
		}
		if(!SmcTesterConfig::getInstance().testerInventory())
		{
			frame->Quit();
			return true;
		}
	} catch (Cosmos::RuntimeError& err) {
		wxMessageBox(err.getErrorData().getDetail().c_str(),"TesterBus Error:",wxOK | wxICON_ERROR,frame);
		//std::cout << "TesterBus Error:" << err.getErrorData().getDetail().c_str() << std::endl;
		frame->Quit();
        return true;
    } catch (wxString& msg) {
		wxMessageBox(msg,"TesterBus Error:",wxOK | wxICON_ERROR,frame);
		//std::cout << "TesterBus Error:" << msg.c_str() << std::endl;
		frame->Quit();
        return true;
	} catch (...) {
		wxMessageBox("Can not get Tester inventory info from TesterBus!","TesterBus Error:",wxOK | wxICON_ERROR,frame);
		//std::cout << "TesterBus Error:" << "TesterBus Error:" <<  "Can not get Tester inventory info from TesterBus!" << std::endl;
		frame->Quit();
        return true;
	}


	// Load PDB to get last run status of tasks 
	// for current tester configuration
	try {
		SmcPdbClient::getInstance().loadPdb();
	} catch (Cosmos::RuntimeError& err) {
		wxMessageBox(err.getErrorData().getDetail().c_str(),"PdbClient Error:",wxOK | wxICON_ERROR,frame);
		//std::cout << "PdbClient Error:" << err.getErrorData().getDetail().c_str() << std::endl;
		frame->Quit();
        return true;
    } catch (wxString& msg) {
		wxMessageBox(msg,"PdbClient Error:",wxOK | wxICON_ERROR,frame);
		//std::cout << "PdbClient Error:" << msg.c_str() << std::endl;
		frame->Quit();
        return true;
	} catch (...) {
		wxMessageBox("Can not get PDB info from pdbServer!","PdbClient Error:",wxOK | wxICON_ERROR,frame);
		//std::cout << "PdbClient Error:" << "cmiClient Error:" <<  "Can not get PDB info from pdbServer!" << std::endl;
		frame->Quit();
        return true;
	}

    if (!ReadCmdLineArgs())
	{
		frame->Quit();
		return false;
	}

	//wxCommandEvent evtInit(wxEVT_COMMAND_MENU_SELECTED, SMC::mnu_Initialize);
	//frame->AddPendingEvent(evtInit);

	return true;
}

SmcApplication::~SmcApplication()
{
	tr_sp->SetSmcPid(-1);

    if(m_iRestartTester != SMC_EXIT_NO_UNLOAD_NO_RT)
    {
        // smcplus before exit should send command start_diags -k <tester_name>
        //  to unload and kill tester
        char proc[1024];
        char* p;
        if ((p = getenv ("CUSTOMER_DIR")))
	        strcpy(proc, p);
        else
	        strcpy(proc, "/ltx");
        strcat(proc, "/com/start_diags ");
        if(m_iRestartTester == SMC_EXIT_UNLOAD_NO_RT)
            strcat(proc, "-u ");
        else if (m_iRestartTester == SMC_EXIT_UNLOAD_RT)
            strcat(proc, "-k ");

        strcat(proc, tr_sp->tester_name);

        if(!m_startDiagsCmd.IsEmpty())
        {
            strcat(proc, ";");
            strcat(proc, m_startDiagsCmd.c_str());
        }
        //cerr << proc << endl;

        int iProcID;
        // Fork and exec the process
        switch (iProcID = ::fork()) {
        case -1: // Fork failed
            {
                fprintf(stderr, "Error: Fork failed!");
                return;
            }
            break;
        case 0:	 // This is the child
            {
                int iMaxOpen = ::getdtablesize();
                for (int fd = 3; fd < iMaxOpen; fd++)
                    ::close(fd);

                fflush(stdout);
                fflush(stderr);
                ::execl("/bin/sh", "sh", "-c", proc, (char *)0);
                char szError[1024];
                fprintf(stderr, "Error: Failed to start 'start_diags -k' process: errno = %s\n", strerror_r(errno, szError, 1024));
                exit(0);
            }
            break;
        }
    }
}


/** Override this member function for any processing which 
    needs to be done as the application is about to exit. 
    OnExit is called after destroying all application windows 
    and controls, but before wxWidgets cleanup. Note that 
    it is not called at all if OnInit failed.
    @return  the return value of this function is currently 
    ignored, return the same value as returned by the base
    class method if you override it.
*/
int SmcApplication::OnExit ()
{
  return 0;
}

bool SmcApplication::ReadCmdLineArgs()
{
    int iRole = 0;
    wxString strCmdRole;
    wxString strCmdSetupList;
    ERoleSource iSource = SMC_ROLE_CMD_LINE;
    wxCmdLineParser parser(argc, argv);
    parser.AddOption("r", wxEmptyString, "Set current user role, <str> accepts only 'EngDev', 'BoardUser', 'ExtSysUser', 'SysUser', 'PmUser' values.", wxCMD_LINE_VAL_STRING);
    parser.AddOption("x", wxEmptyString, "Set current setup list, <str> accepts only valid setup list .xml file.", wxCMD_LINE_VAL_STRING);
    parser.AddOption("shmptr", wxEmptyString, "", wxCMD_LINE_VAL_STRING);
    OnInitCmdLine(parser);
	wxWindow* wndFrame = GetTopWindow();
	smcASSERT(wndFrame);

    int res = parser.Parse(true);
	if (res != 0)
        return false;

	// If user role is defined in smcplus command line
	if (parser.Found("r", &strCmdRole))
	{
		iSource = SMC_ROLE_CMD_LINE;
		for(iRole=0; iRole < SMC_ROLES && strCmdRole.CmpNoCase(SmcRoleManager::getInstance().m_arrRoleNames[iRole])!=0; iRole++);
		if( iRole==SMC_ROLES )
		{
			parser.Usage();
			return false;
		}
	}
	else
	{
		char* szRole = getenv("SMC_SET_ROLE");
		// If user role is defined in start_diags command line
		if (szRole)
		{
			iSource = SMC_ROLE_CMD_LINE;
			unsetenv("SMC_SET_ROLE");
			for(iRole=0; iRole < SMC_ROLES && ::wxStricmp(szRole, SmcRoleManager::getInstance().m_arrRoleNames[iRole])!=0; iRole++);
			if( iRole==SMC_ROLES ) {
				wxString str = wxString::Format("Invalid role defined in command line:\n\n\"%s\"\n\n", szRole);
				str += "Role accepts only 'EngDev', 'BoardUser', 'ExtSysUser', 'SysUser', 'PmUser' values.";
				::wxMessageBox(str, "Set User Role error:", wxICON_ERROR, wndFrame);
				// std::cout << "Set User Role error:" << szRole << std::endl;
				// std::cout << "Role accepts only 'EngDev', 'BoardUser', 'ExtSysUser', 'SysUser', 'PmUser' values."<< szRole << std::endl;
				return false;
			}
		}
		// If user role is defined in /opt/ltx/site/options.cfg
		else
		{
			iSource = SMC_ROLE_OPTIONS_FILE;
			iRole = SmcRoleManager::getInstance().GetRoleFromOptionsFile();
			if(iRole ==-1)
				return false;
		}
	}
	// If user role not defined
	if(iRole == UDS::ROLE_UNDEFINED)
	{
		iSource = SMC_ROLE_DEFAULT;
		iRole = UDS::PM_USER;
	}

	// If setup list file is defined in smcplus command line
	if (parser.Found("x", &strCmdSetupList))
	{
		if (!ResolvePath(strCmdSetupList.c_str()))
		{
			wxString strErr = wxString::Format("In argument '-x' file %s\ndoes not exist.", strCmdSetupList.c_str());
			::wxMessageBox(strErr, "Set Setup List error", wxICON_ERROR, wndFrame);
			// std::cout << "Set Setup List erro:" << szRole << std::endl;
			// std::cout << strErr << std::endl;
			return false;
		}
	}
	// If setup list file is defined in start_diags command line
	else 
	{
		strCmdSetupList = getenv("SMC_SETUP_LIST");
		if (!strCmdSetupList.IsEmpty())
		{
			unsetenv("SMC_SETUP_LIST");
			if (!ResolvePath(strCmdSetupList.c_str()))
			{
				wxString strErr = wxString::Format("In argument '-x' file %s\ndoes not exist.", strCmdSetupList.c_str());
				::wxMessageBox(strErr, "Set Setup List error", wxICON_ERROR, wndFrame);
				// std::cout << "Set Setup List erro:" << szRole << std::endl;
				// std::cout << strErr << std::endl;
				return false;
			}
		}
	}

	if (!strCmdSetupList.IsEmpty())
		SmcMainFrame::GetInstance()->SetUserSetupList(strCmdSetupList);

	SmcRoleManager::getInstance().SetDiagRole(iRole, iSource);
	
	//AUTO START/STOP feature only supported in START_DIAG 
 	if (getenv("START_FROM_START_DIAG"))
	{
		wxString strCmdAutoStartStop =  getenv("SMC_AUTO_START");
		bool autoStartStop = false;
		if (!strCmdAutoStartStop.IsEmpty())
		{
			unsetenv("SMC_AUTO_START");
			if(strCmdAutoStartStop.CmpNoCase("ON") == 0)
			{
				autoStartStop = true;
			}
		}
		SmcMainFrame::GetInstance()->SetAutoStartStop(autoStartStop);	
	}

	return true;
}

bool SmcApplication::ResolvePath(const char* file)
{
    char resolvePath[1024];
    if (realpath(file, resolvePath))
        return true;
    return false;
}


SmcMainFrame* SmcApplication::CreateMainFrame()
{
    wxConfigBase* pCfg = SmcMainFrame::GetConfig();

    pCfg->SetPath(SmcMainFrame::ms_szLayoutName);

    signed int left, top, width, height;

    pCfg->Read("Left",   &left,     50);
    pCfg->Read("Top",    &top,      50);
    pCfg->Read("Width",  &width,  1000);
    pCfg->Read("Height", &height,  800);

    return new SmcMainFrame("SmcPlus", wxPoint(left, top), wxSize(width, height), pCfg);
}


