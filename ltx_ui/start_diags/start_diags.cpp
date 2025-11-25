#if defined(__GNUG__) && !defined(NO_GCC_PRAGMA)
#pragma implementation "start_diagsApp.h"
#endif

#include "wx/wxprec.h"

#ifdef __BORLANDC__
#pragma hdrstop
#endif

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif

#include <signal.h>
#include <errno.h>
#include <pwd.h>
#include <sys/wait.h>

//#define PRINT_TIME

#ifdef PRINT_TIME
#include <wx/textfile.h>
#endif

#include "start_diags.h"
#include "evxa/ProgramControl.hxx"
#include "start_diagsDlg.h"
#include "include/ltx_services.h"
#include "stdlib.h"
#include "cosmlib/process/ProcessInfo.h"

#define WAIT_TESTER_KILL 15 //seconds

static void* LaunchDiagnosticSession(void* arg);
static void* UnloadAndKillTester(void* arg);

void argsUsage();
void parseArgs(int argc, char **argv);
bool RestartTester(start_diagsApp* pstart_diagsApp);
wxString GetCurrentUser();
wxString GetProcessUser(wxString strProcess);
pid_t GetPid(wxString strProcess, wxString strTester);
pid_t GetPid(wxString strProcess);
void serverLoop();

static start_diagsApp* p_start_diagsApp = NULL;

int exitServerLoop = 0;  //Flag to exit server loop and program
int testerReconnect = 0; //Flag to reconnect to tester.
int selectLoop = 1;
bool g_abort = false;
bool gTesterStarted = false;
int gCheckRev = CHECK_REV_NONE;
bool gUnload = false;
bool gKill = false;
bool gAbortCancel = false;
bool gProcessDied = false;

char szStartDiagSes[64];
char szCreateTestObj[64];
char szWaitTstReady[64];
char szStartNewDiagSes[64];
char szInitDiagSes[64];
char szStartSmc[64];
char szStartTester[64];
char* pszDiffUserMsg = NULL;
char szUnloading[64];
char szInitStop[64];
char szKillTester[64];
char szUnloadCompleted[64];
char szUnloadKillCompleted[64];

wxMutex g_WaitGuiRespondMutex;
wxCondition g_GuiRespondCondition(g_WaitGuiRespondMutex);

wxMutex g_AbortCancelMutex;
wxCondition g_AbortCancelCondition(g_AbortCancelMutex);

bool gTesterStartedSameUser = false;
bool gUnloadTestProg = false;
bool gForseRestartTester = false;

#ifdef PRINT_TIME
wxTextFile fl;
wxDateTime time_0;
#endif

//External Globals ------------------------------------------
TesterObjectsStruct TesterObjects;

const int SIZE = 1024;

char testerName[SIZE];

void KillTester()
{
    char proc[1024];
    strcpy(proc, "/opt/ltx/bin/restart_tester -k ");
    strcat(proc, testerName);

    int iProcID;
    // Fork and exec the process
    switch (iProcID = ::fork()) {
    case -1: // Fork failed
        {
            fprintf(stderr, "Error: Fork failed!");
        }
        break;
    case 0:	 // This is the child
        {
            char szError[1024];
            int iMaxOpen = ::getdtablesize();
            for (int fd = 3; fd < iMaxOpen; fd++)
                ::close(fd);

            fflush(stdout);
            fflush(stderr);
            ::execl("/bin/sh", "sh", "-c", proc, (char *)0);
            fprintf(stderr, "Error: Failed to start 'restart_tester -k' process: errno = %s\n", strerror_r(errno, szError, 1024));
            exit(0);
        }
        break;
    }
}

bool isTheSameUser(wxString& strUserName)
{
    strUserName.Empty();
    char service_file[1024];
    const char *ltxHome = getenv("LTXHOME");
    if (!ltxHome)
        ltxHome = getenv("LTX");
    if (!ltxHome)
        ltxHome = "/ltx";
    snprintf(service_file, 1024, "%s/testers/%s/ports/%s", ltxHome, testerName, get_service_name(eDspif));

    struct stat sfstat;
    stat((const char *)service_file, &sfstat);
    if (sfstat.st_uid != getuid()) //not the same user
    {
        char buf_passw[1024];
        int rc;
        struct passwd password;
        struct passwd *upass;

        rc = getpwuid_r(sfstat.st_uid, &password, buf_passw, 1024, &upass);

        if (upass == NULL)
        {
            if (rc != 0)
                errno = rc;
        }
        if (upass && upass->pw_name)
            strUserName = upass->pw_name;

        return false;
    }
    return true;
}

void CheckRevisions(start_diagsDialog* pDlg)
{
    EVXAStatus code = EVXA::BAD_STATUS;
    const char* software_rev = EVXA::getRevision(1);
    TesterObjects.cxnPtr->clearStatus();
    const char* tester_rev = TesterObjects.cxnPtr->getTesterRevision(1);
    code = TesterObjects.cxnPtr->getStatus();
    if (code != EVXA::OK)
    {
        fprintf(stderr, "\"getTesterRevision\" returned bad status:\n\n   %s",
                      TesterObjects.cxnPtr->getStatusBuffer());

        return;
    }
    if (strcmp(tester_rev, software_rev) != 0)
    {
        wxMutexLocker lock(g_WaitGuiRespondMutex);

        char szRevisions[1024];
        strcpy(szRevisions, tester_rev);
        strcat(szRevisions, "\n");
        strcat(szRevisions, software_rev);
        wxCommandEvent evtAskRevision(wxEVT_COMMAND_MENU_SELECTED, SD_ASK_REVISIONS);
        evtAskRevision.SetClientData((void*)szRevisions);
        pDlg->AddPendingEvent(evtAskRevision);
        g_GuiRespondCondition.Wait();
    }
}

// start_diagsApp class implementation

IMPLEMENT_APP( start_diagsApp )

IMPLEMENT_CLASS( start_diagsApp, wxApp )

BEGIN_EVENT_TABLE( start_diagsApp, wxApp )

END_EVENT_TABLE()

start_diagsApp::start_diagsApp() :
    m_TesterStartThread(0),
    m_TesterKillThread(0)
{
}

start_diagsApp::~start_diagsApp()
{
    if (g_abort && gTesterStartedSameUser && !gProcessDied)
    {
        if (TesterObjects.Program->isProgramLoaded())
            TesterObjects.Program->unload();
    }
    if (m_TesterKillThread)
    {
        pthread_join(m_TesterKillThread, NULL);
        m_TesterKillThread = 0;
    }
    if (g_abort)
    {
        pthread_cancel(m_TesterStartThread);
    }
    if (m_TesterStartThread)
    {
        pthread_join(m_TesterStartThread, NULL);
        m_TesterStartThread = 0;
    }
    if (g_abort && gTesterStarted)
    {
        // if tester is started by start_diags 'Abort' button will kill tester
        unsetenv("START_FROM_START_DIAG");

        bool bNotRestartTester = false;
        for (int i = 0; i < 20; i++)
        {
            pid_t pid = GetPid(wxString::Format("restart_tester"));
            if(pid == 0)
            {
                bNotRestartTester = true;
                break;
            }
            sleep(1);
        }

        if (bNotRestartTester)
        {
            KillTester();
        }
        else
        {
            fprintf(stderr, "Timeout. Can not launch 'restart_tester -k %s' \nbecause another instance of 'restart_tester' is running.\n", testerName);
        }
    }
}

bool start_diagsApp::OnInit()
{
    p_start_diagsApp = this;
    if (getenv("START_DIAGS_WAIT_ON_START") != NULL)
    {
        int wait_on_start = 1;
        while (wait_on_start == 1)
        {
            sleep(1);
        }
    }
    pid_t pid = GetPid("start_diags");
    if (pid < 0)
    {
        return false;
    }
    else if (pid == 0)
    {
        fprintf(stderr, "ERROR: pid of start_diags = %d\n", pid);
        return false;
    }
    parseArgs(argc, argv);
    if (!gKill && pid != getpid())
    {
        fprintf(stderr, "smcplus session is already running.\n");
        return false;
    }
    if (strlen(testerName) <= 0)
    {
        fprintf(stderr, "argument -t <tester name> is not specified.\n");
        argsUsage();
        return false;
    }

    InitProgressMessages();

#if wxUSE_XPM
    wxImage::AddHandler(new wxXPMHandler);
#endif
#if wxUSE_LIBPNG
    wxImage::AddHandler(new wxPNGHandler);
#endif
#if wxUSE_LIBJPEG
    wxImage::AddHandler(new wxJPEGHandler);
#endif
#if wxUSE_GIF
    wxImage::AddHandler(new wxGIFHandler);
#endif

    wxString strCaption("starting SMC+");
    if (gUnload || gKill)
    {
        strCaption = "stopping SMC+";
    }
    m_Dialog = new start_diagsDialog(NULL, strCaption);

    m_Dialog->Show(true);
    m_Dialog->Update();
    SetTopWindow(m_Dialog);
    m_Dialog->SetFocus();

    if (gUnload || gKill)
    {
        if (!CreateTesterKillThread())
        {
            fprintf(stderr, "Failed to create tester killing thread\n");
            return false;
        }
    }
    else if (!CreateMainActionsThread())
    {
        fprintf(stderr, "Failed to create smcplus launching thread\n");
        return false;
    }
    return TRUE;
}

void start_diagsApp::InitProgressMessages()
{
    strcpy(szStartDiagSes, "Starting diagnostic session."); 
    strcpy(szCreateTestObj, "Creating tester objects.");
    strcpy(szWaitTstReady, "Waiting for tester to be ready ..."); 
    strcpy(szStartNewDiagSes, "Tester is ready, starting new diagnostic session ...");
    strcpy(szInitDiagSes, "Initializing diagnostic session ...");
    strcpy(szStartSmc, "Starting smcplus ...");
    strcpy(szStartTester, "Starting tester ");
    strcat(szStartTester, testerName);
    strcpy(szUnloading, "Unloading test program ...");
    strcpy(szInitStop, "Connecting to tester ");
    strcat(szInitStop, testerName);
    strcpy(szKillTester, "Killing tester ");
    strcat(szKillTester, testerName);
    strcat(szUnloadCompleted, "Test program is unloaded");
    strcat(szUnloadKillCompleted, "Test program is unloaded, tester is killed");
}

bool start_diagsApp::CreateMainActionsThread()
{
    pthread_attr_t attr;
    if(pthread_attr_init(&attr) != 0)
    {
        return false;
    }
    if(pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_JOINABLE) != 0)
    {
        return false;
    }
    if(::pthread_create(&m_TesterStartThread, &attr, LaunchDiagnosticSession, this))
    {
        return false;
    }
    return true;
}

bool start_diagsApp::CreateTesterKillThread()
{
    pthread_attr_t attr;
    if(pthread_attr_init(&attr) != 0)
    {
        return false;
    }
    if(pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_JOINABLE) != 0)
    {
        return false;
    }
    if(::pthread_create(&m_TesterKillThread, &attr, UnloadAndKillTester, this))
    {
        return false;
    }
    return true;
}

void WaitAbortCancelled()
{
    wxMutexLocker lock(g_AbortCancelMutex);
    if (gAbortCancel)
        g_AbortCancelCondition.Wait();
}

pid_t CheckForProcess(wxString strProcess)
{
    pid_t pid = GetPid(strProcess);
    return pid;
}

void* LaunchDiagnosticSession(void* arg)
{
    sigset_t sigset;
    sigemptyset(&sigset);
    sigaddset(&sigset, SIGINT);
    pthread_sigmask(SIG_BLOCK, &sigset, 0);

    start_diagsApp* pThis = (start_diagsApp*)arg;
    assert(pThis != NULL);

#ifdef PRINT_TIME
    time_0 = wxDateTime::UNow();
    fl.Create("time.txt");
    fl.AddLine("Starting diagnostic session.");
#endif

    p_start_diagsApp->SetGaugePosition(5);
    p_start_diagsApp->PostMessage(szStartDiagSes);

    wxString strPid = wxString::Format("%d", getpid());
    setenv("START_FROM_START_DIAG", strPid.c_str(), 1);

    bool bCheckRevisions = false;

    while(true)
    {
        WaitAbortCancelled();
        if (!RestartTester(pThis))
        {
            p_start_diagsApp->CloseMainDlg();
    
            pthread_exit((void**)0);
        }

        WaitAbortCancelled();

#ifdef PRINT_TIME
        wxDateTime time_1 = wxDateTime::UNow();
        wxTimeSpan span_1 = time_1.Subtract(time_0);
        wxLongLong diff_1 = span_1.GetMilliseconds();
        wxString strDiff_1 = "Creating tester objects. - " + diff_1.ToString();
        fl.AddLine(strDiff_1);
#endif

        p_start_diagsApp->SetGaugePosition(50);
        p_start_diagsApp->PostMessage(szCreateTestObj);
    
        WaitAbortCancelled();
    
        int create_ok = TesterObjects.createTesterObjects(testerName);
        if(create_ok == -1)
        {
            // could not create objects so exit
            fprintf(stderr, "Could not connect to Tester %s, exiting\n", testerName);
    
            p_start_diagsApp->CloseMainDlg();
    
            pthread_exit((void**)0);
        }
        WaitAbortCancelled();
        if (gTesterStartedSameUser)
        {
            if (!bCheckRevisions)
            {
            // check revisions
            CheckRevisions(pThis->m_Dialog);
                bCheckRevisions = true;

            if (gCheckRev == CHECK_REV_RESTART_TESTER)     //restart_tester
            {
                TesterObjects.deleteTesterObjects();
                KillTester();
                int k;

                    //wait until the restart_tester starts
                    for (k = 0; k < 20; k++)
                    {
                        WaitAbortCancelled();
                        pid_t pid = GetPid("restart_tester");
                        if(pid != 0)
                            break;

                        sleep(1);
                    }
                    //wait until the restart_tester ends
                for (k = 0; k < 20; k++)
                {
                    WaitAbortCancelled();
                    pid_t pid = GetPid("restart_tester");
                    if(pid == 0)
                        break;

                    sleep(1);
                }
                if(k >= 20)
                {
                    fprintf(stderr, "ERROR: Tester is running and 'restart_tester -k' is trying to kill it. Exiting\n");

                    p_start_diagsApp->CloseMainDlg();

                    pthread_exit((void**)0);
                }
                continue;
            }
            else if (gCheckRev == CHECK_REV_EXIT)    //exit
            {
                p_start_diagsApp->CloseMainDlg();

                pthread_exit((void**)0);
            }
            }
            WaitAbortCancelled();
            if (TesterObjects.Program->isProgramLoaded())
            {
                // ask the user to unload the test program and continue or exit
                wxMutexLocker lock(g_WaitGuiRespondMutex);
                wxCommandEvent evtUnlodTestProg(wxEVT_COMMAND_MENU_SELECTED, SD_ASK_UNLOAD);
                pThis->m_Dialog->AddPendingEvent(evtUnlodTestProg);
                g_GuiRespondCondition.Wait();
    
                if (!gUnloadTestProg)
                {
                    // user answered 'no' to question 'Unload test program and continue?'
                    p_start_diagsApp->CloseMainDlg();
                    pthread_exit((void**)0);
                }
                p_start_diagsApp->PostMessage(szUnloading);

                // disable "Abort" button
                p_start_diagsApp->SetEnableAbortBtn(false);

                TesterObjects.Program->unload();

                // enable "Abort" button
                p_start_diagsApp->SetEnableAbortBtn(true);
            }
            break;
        }
    }
    pthread_testcancel();
    //waiting for testerReady notification
    if (!TesterObjects.cxnPtr->isTesterReady())
    {
        p_start_diagsApp->SetGaugePosition(60);
        p_start_diagsApp->PostMessage(szWaitTstReady);

        serverLoop();
    }

    pthread_testcancel();

    // enable "Abort" button
    // Tester is ready here
    p_start_diagsApp->SetEnableAbortBtn(true);
    p_start_diagsApp->SetGaugePosition(65);
    p_start_diagsApp->PostMessage(szStartNewDiagSes);

    WaitAbortCancelled();

    // newDiagnosticSession will launch envif -> smcplus
#ifdef PRINT_TIME
    wxDateTime time_2 = wxDateTime::UNow();
    wxTimeSpan span_2 = time_2.Subtract(time_0);
    wxLongLong diff_2 = span_2.GetMilliseconds();
    wxString strDiff_2 = "Starting new diagnostic session ... - " + diff_2.ToString();
    fl.AddLine(strDiff_2);
#endif

    TesterObjects.Program->newDiagnosticSession();

    WaitAbortCancelled();

#ifdef PRINT_TIME
    wxDateTime time_4 = wxDateTime::UNow();
    wxTimeSpan span_4 = time_4.Subtract(time_0);
    wxLongLong diff_4 = span_4.GetMilliseconds();
    wxString strDiff_4 = "Initializing diagnostic session ... - " + diff_4.ToString();
    fl.AddLine(strDiff_4);
#endif

    p_start_diagsApp->SetGaugePosition(70);
    p_start_diagsApp->PostMessage(szInitDiagSes);

// Bus FPGA updates may cause delayed start of utlrt. Wait for about 30 seconds until utlrt is ready. 
// SPR162604, tasatrya  
    
    bool utlrtWaitOnStart = false; //Corresponds to environment variable UTLRT_WAIT_ON_START
    if(getenv("UTLRT_WAIT_ON_START") != NULL) 
    {
        utlrtWaitOnStart = true;
    }
    wxString strProcName = "utlrt";
    pid_t pidUtlrtmain = CheckForProcess(strProcName);
    int iLoopsCount = 300;
    while(pidUtlrtmain == 0)
    {
        pthread_testcancel();

         pidUtlrtmain = CheckForProcess(strProcName);
         if (pidUtlrtmain > 0)   // utlrt
            break;
        else
        {
            if (iLoopsCount > 0)
            {
                if(utlrtWaitOnStart)
                {
                    fprintf( stderr, "Smc+ timeout disabled in process %d file %s line %d\n", getpid(), __FILE__, __LINE__);
                    fflush( stderr );
                    sleep (15);
                }
                else
                {
                    -- iLoopsCount;
                    usleep(100000);
                }
                continue;
            }
            gProcessDied = true;

            char szProcErrMsg[1024];
            strcpy(szProcErrMsg, "Could not start utlrtmain process. Click OK to abort.");
            strcat(szProcErrMsg, "\n");
            wxCommandEvent evtAbortStartDiags(wxEVT_COMMAND_MENU_SELECTED, SD_FORCE_ABORT);
            evtAbortStartDiags.SetClientData((void*)szProcErrMsg);
            pThis->m_Dialog->AddPendingEvent(evtAbortStartDiags);
            pthread_exit((void**)0);
        }
    }

    char szProcErrMsg[1024];
    while(true)
    {
        pthread_testcancel();

        strProcName.assign("utlrt");
        if (CheckForProcess(strProcName) == 0)  // utlrt
        {
            gProcessDied = true;
            strcpy(szProcErrMsg, "utlrtmain process died unexpectedly. Click OK to abort.");
        }

        strProcName.assign("utlmon");
        if (CheckForProcess(strProcName) == 0) // utlmon
        {
            gProcessDied = true;
            strcpy(szProcErrMsg, "utlmon process died unexpectedly. Click OK to abort.");
        }

        if (gProcessDied)
        {
            wxCommandEvent evtAbortStartDiags(wxEVT_COMMAND_MENU_SELECTED, SD_FORCE_ABORT);
            evtAbortStartDiags.SetClientData((void*)szProcErrMsg);
            pThis->m_Dialog->AddPendingEvent(evtAbortStartDiags);
            pthread_exit((void**)0);
        }

        if(CheckForProcess("smcplus") > 0)
        {
            break;
        }
        sleep(1);
    }

#ifdef PRINT_TIME
    wxDateTime time_5 = wxDateTime::UNow();
    wxTimeSpan span_5 = time_5.Subtract(time_0);
    wxLongLong diff_5 = span_5.GetMilliseconds();
    wxString strDiff_5 = "Starting smcplus ... - " + diff_5.ToString();
    fl.AddLine(strDiff_5);

    fl.Write();
    fl.Close();
#endif

    p_start_diagsApp->SetGaugePosition(100);
    p_start_diagsApp->PostMessage(szStartSmc);

    sleep(1);

    pthread_exit((void**)1);
}

void* UnloadAndKillTester(void* arg)
{
    sigset_t sigset;
    sigemptyset(&sigset);
    sigaddset(&sigset, SIGINT);
    pthread_sigmask(SIG_BLOCK, &sigset, 0);

    p_start_diagsApp->SetGaugePosition(5);
    p_start_diagsApp->PostMessage(szInitStop);

    EVXAStatus code = EVXA::BAD_STATUS;

    // trying to connect to tester  
    int i;
    for (i = 0; i < WAIT_TESTER_KILL; i++)
    {
        TesterConnection tester(testerName);
        code = tester.getStatus();
        if (code != EVXA::OK)
            break;

        // sim or tester is running
        // make sure if 'restart_tester -k' is not launched
        pid_t pid = GetPid("restart_tester");
        if(pid == 0)
        {
            // 'restart_tester -k' is not running
            // try to connect to tester again
            continue;
        }
        else
        {
            // 'restart_tester -k' is running

            fprintf(stderr, "Tester is being killed by another instance of 'restart_tester -k'.\n");

            p_start_diagsApp->CloseMainDlg();
            pthread_exit((void**)0);
        }
    }
    // restart_tester
    TestheadConnection testhead(testerName, 1);
    code = testhead.getStatus();
    if (code != EVXA::OK)
    {
        if (testhead.reconnect(10, 5) != EVXA::OK)
        {
            fprintf(stderr, "ERROR in TestheadConnection: - \n%s\n", testhead.getStatusBuffer());

            p_start_diagsApp->CloseMainDlg();
            pthread_exit((void**)0);
        }
    }

    int create_ok = TesterObjects.createTesterObjects(testerName);

    if(create_ok == -1)
    {
        // could not create objects so exit
        fprintf(stderr, "Could not connect to Tester %s, exiting\n", testerName);

        p_start_diagsApp->CloseMainDlg();
        pthread_exit((void**)0);
    }
    // check if test program is loaded
    p_start_diagsApp->SetGaugePosition(15);
    p_start_diagsApp->PostMessage(szUnloading);

    if (TesterObjects.Program->isProgramLoaded())
    {
        // the test program is loaded
        // unloading test program
        TesterObjects.Program->unload();
        if (gUnload && !gKill)
        {
            p_start_diagsApp->SetGaugePosition(100);
            p_start_diagsApp->PostMessage(szUnloadCompleted);
        }
    }
    if (gKill)
    {
        p_start_diagsApp->SetGaugePosition(60);
        p_start_diagsApp->PostMessage(szKillTester);

        // now kill tester and check if 'utlmon' is killed
        KillTester();
        int k;
        for (k = 0; k < 450; ++k)
        {
            if (GetPid("utlmon", testerName) == 0 && GetPid("restart_tester", testerName) == 0) 
                break;
            sleep(1);
        }
        if (k >= 450)
        {
            // could not kill the tester
            p_start_diagsApp->CloseMainDlg();
            pthread_exit((void**)0);
        }
        p_start_diagsApp->SetGaugePosition(100);
        p_start_diagsApp->PostMessage(szUnloadKillCompleted);
    }
    sleep(3);

    p_start_diagsApp->CloseMainDlg();
    pthread_exit((void**)1);
}

wxString GetCurrentUser()
{
    char szError[1024];
    wxString strFile = wxString::Format("/tmp/cur_user_%d.txt", getpid());
    mode_t mask = umask(0);
    int fd = ::open(strFile, O_CREAT | O_RDWR | O_TRUNC, S_IRWXU | S_IRWXG | S_IRWXO);
    umask(mask);
    if (fd == -1)
    {
        fprintf(stderr, "Error: GetCurrentUser(), failed to open %s file: errno = %s", strFile.c_str(), strerror_r(errno, szError, 1024));
        return "";
    }

    wxString strCmd = "whoami";

    strCmd += " >& " + strFile;

    int iStatus = system(strCmd);
    if (iStatus == 127)
    {
        fprintf(stderr, "Error: GetCurrentUser() could not executed 'whoami' command.\n");
        ::close (fd);
        return "";
    }
    else if (iStatus == -1)
    {
        fprintf(stderr, "Error: the following error occured in GetCurrentUser()\n, errno %d, %s.\n", errno, strerror_r(errno, szError, 1024));
        ::close (fd);
        return "";
    }

    off_t uiFileSize = lseek(fd, 0, SEEK_END);
    if(uiFileSize == -1)
    {
        fprintf(stderr, "Error: GetCurrentUser(), failed to get %s file size: errno = %s", strFile.c_str(), strerror_r(errno, szError, 1024));
        ::close (fd);
        return "";
    } 
    else if(uiFileSize == 0)
    {
        ::close (fd);
        return "";
    }

    if(lseek(fd, 0, SEEK_SET) == -1)
    {
        fprintf(stderr, "Error: GetCurrentUser(), failed to set the begining of the %s file for reading file content: errno = %s", strFile.c_str(), strerror_r(errno, szError, 1024));
        ::close (fd);
        return "";
    }
    char *pchFileContent = new char[uiFileSize + 1];

    // Read from file
    ssize_t uiRead = read(fd, pchFileContent, uiFileSize);
    ::close(fd);

    if (uiRead < uiFileSize)
    {
        fprintf(stderr, "Error: GetCurrentUser(), reading %s file: errno = %s", strFile.c_str(), strerror_r(errno, szError, 1024));
        delete [] pchFileContent;
        pchFileContent = NULL;
        return "";
    }
    else
    {
        *(pchFileContent + uiFileSize) = '\0';
    }

    wxString strWho(pchFileContent);

    delete [] pchFileContent;
    pchFileContent = NULL;

    return strWho;
}

// Returns the owner of the process (strProcess)
wxString GetProcessUser(wxString strProcess)
{
    char szError[1024];
    // create a text file (name: <proc_name>_user.txt) in the /tmp directory for storing
    // the acquired pid 
    wxString strFile = wxString::Format("/tmp/%s_user_%d.txt", strProcess.c_str(), getpid());
    mode_t mask = umask(0);
    int fd = ::open(strFile, O_CREAT | O_RDWR | O_TRUNC, S_IRWXU | S_IRWXG | S_IRWXO);
    umask(mask);
    if (fd == -1)
    {
        fprintf(stderr, "Error: GetProcessUser(), failed to open %s file: errno = %s", strFile.c_str(), strerror_r(errno, szError, 1024));
        return "";
    }

    // compose the shell command for acquiring the strProcess user
    // set terminal width to 1024 (it is enough for the longest line printed by 'ps' command SPR142907)
    // print the output of 'ps' sorted by processes' start time
    // we need to get the oldest process 
    wxString strCmd = "ps axo user:50,pid,pcpu,pmem,vsz,rss,tty,stat,start,time,comm --cols 1024 --sort=start_time | ";

    strCmd += "grep '[";
    strCmd += strProcess[0];
    strCmd += "]";
    strCmd +=  strProcess.Mid(1);
    strCmd += "' | grep -v \"grep\" | ";

    // put a subset of strings separated by '/' sign into the array Arr and take 
    // the last item, here should be the pure process name without path
    strCmd += "awk  '{ln=split($11,Arr,\"/\");if(Arr[ln]==\"";
    strCmd += strProcess;
    strCmd += "\" && user == \"\"){user=$1}}END{if(user==\"\") {print \"\"} else {print user}}'";
    strCmd += " >& " + strFile;

    int iStatus = system(strCmd);
    if (iStatus == 127)
    {
        fprintf(stderr, "Error: GetProcessUser() could not executed 'ps' command to acquire pid of %s process.\n", strProcess.c_str());
        ::close (fd);
        return "";
    }
    else if (iStatus == -1)
    {
        fprintf(stderr, "Error: the following error occured in GetProcessUser()\n, errno %d, %s.\n", errno, strerror_r(errno, szError, 1024));
        ::close (fd);
        return "";
    }

    off_t uiFileSize = lseek(fd, 0, SEEK_END);
    if(uiFileSize == -1)
    {
        fprintf(stderr, "Error: GetProcessUser(), failed to get %s file size: errno = %s", strFile.c_str(), strerror_r(errno, szError, 1024));
        ::close (fd);
        return "";
    } 
    else if(uiFileSize == 0)
    {
        ::close (fd);
        return "";
    }

    if(lseek(fd, 0, SEEK_SET) == -1)
    {
        fprintf(stderr, "Error: GetProcessUser(), failed to set the begining of the %s file for reading file content: errno = %s", strFile.c_str(), strerror_r(errno, szError, 1024));
        ::close (fd);
        return "";
    }
    char *pchFileContent = new char[uiFileSize + 1];

    // Read from file
    ssize_t uiRead = read(fd, pchFileContent, uiFileSize);
    ::close(fd);

    if (uiRead < uiFileSize)
    {
        fprintf(stderr, "Error: GetProcessUser(), reading %s file: errno = %s", strFile.c_str(), strerror_r(errno, szError, 1024));
        delete [] pchFileContent;
        pchFileContent = NULL;
        return "";
    }
    else
    {
        *(pchFileContent + uiFileSize) = '\0';
    }

    wxString strProcUser(pchFileContent);

    delete [] pchFileContent;
    pchFileContent = NULL;

    return strProcUser;
}

// Returns pid of the process
// This function is required because the process for the right tester is needed to monitor if the right process is terminated.
// if strTester is empty
// strProcess - the process name for which the pid will be returned
// 
// if strTester is not empty
// strProcess - the process name for which the pid will be acquired
// strTester - the tester/simulator for which the process was launched
pid_t GetPid(wxString strProcess, wxString strTester)
{
    char szError[1024];
    // create a text file (name: <proc_name>_pid.txt) in the /tmp directory for storing
    // the acquired pid 
    wxString strFile = wxString::Format("/tmp/%s_pid_%d.txt", strProcess.c_str(), getpid());
    mode_t mask = umask(0);
    int fd = ::open(strFile, O_CREAT | O_RDWR | O_TRUNC, S_IRWXU | S_IRWXG | S_IRWXO);
    umask(mask);
    if (fd == -1)
    {
        fprintf(stderr, "Error: GetPid(), failed to open %s file: errno = %s", strFile.c_str(), strerror_r(errno, szError, 1024));
        return -1;
    }

    wxString strCmd;
    strCmd = "ps aux | ";
    strCmd += "grep ";
    strCmd += strProcess;
    strCmd += " | grep ";
    strCmd += strTester;
    strCmd += " >& " + strFile;

    int iStatus = system(strCmd);
    if (iStatus == 127)
    {
        fprintf(stderr, "Error: GetPid() could not executed 'ps' command to acquire pid of %s process.\n", strProcess.c_str());
        ::close (fd);
        return -1;
    }
    else if (iStatus == -1)
    {
        fprintf(stderr, "Error: the following error occured in GetPid()\n, errno %d, %s.\n", errno, strerror_r(errno, szError, 1024));
        ::close (fd);
        return -1;
    }

    off_t uiFileSize = lseek(fd, 0, SEEK_END);
    if(uiFileSize == -1)
    {
        fprintf(stderr, "Error: GetPid(), failed to get %s file size: errno = %s", strFile.c_str(), strerror_r(errno, szError, 1024));
        ::close (fd);
        return -1;
    } 
    else if(uiFileSize == 0)
    {
        ::close (fd);
        return 0;
    }

    if(lseek(fd, 0, SEEK_SET) == -1)
    {
        fprintf(stderr, "Error: GetPid(), failed to set the begining of the %s file for reading file content: errno = %s", strFile.c_str(), strerror_r(errno, szError, 1024));
        ::close (fd);
        return -1;
    }
    char* pchFileContent = new char[uiFileSize + 1];

    // Read from file
    ssize_t uiRead = read(fd, pchFileContent, uiFileSize);
    ::close(fd);

    if (uiRead < uiFileSize)
    {
        fprintf(stderr, "Error: GetPid(), reading %s file: errno = %s", strFile.c_str(), strerror_r(errno, szError, 1024));
        delete [] pchFileContent;
        pchFileContent = NULL;
        return -1;
    }
    else
    {
        *(pchFileContent + uiFileSize) = '\0';
    }

    //fprintf(stdout, "pid of \"%s\" = %s\n", strProcess.c_str(),  pchFileContent);

    pid_t iPid = atoi(pchFileContent);

    delete [] pchFileContent;
    pchFileContent = NULL;


    // if GetProcessUser() and GetCurrentUser() return different values
    // then the process strProcess passed as an argument to GetPid() is started
    // by another user
    if (GetProcessUser(strProcess).Cmp(GetCurrentUser()) == 0)
        return iPid;

    return 0;
}

// Returns pid of the process
// 
// strProcess - the process name for which the pid will be returned
// 
pid_t GetPid(wxString strProcess)
{
    std::string strProcess_str ( strProcess);
    std::vector<unsigned int> strProcess_pids = LTXC::Cosmos::ProcessInfo::getProcessIds(strProcess_str);

    if (strProcess_pids.size() == 0)
        return 0;

    return strProcess_pids[0];
}

int start_diagsApp::OnExit()
{    
    fflush(stdout);
    fflush(stderr);
    return wxApp::OnExit();
}

// This function shows the szMsg on the main dialog
void start_diagsApp::PostMessage(const char* szMsg)
{    
    wxCommandEvent evtWriteLog(wxEVT_COMMAND_MENU_SELECTED, SD_WRITE_LOG);
    evtWriteLog.SetClientData(const_cast<char*>(szMsg));
    m_Dialog->AddPendingEvent(evtWriteLog);
}

// This function enables (bState = true) or disables (bState = false) 
// 'Abort' button on the main dialog
void start_diagsApp::SetEnableAbortBtn(bool bState)
{    
    int iEnable = (bState == true ? 1 : 0);
    wxCommandEvent evtSetEnableAbortBtn(wxEVT_COMMAND_MENU_SELECTED, SD_ENABLE_ABORT_BTN);
    evtSetEnableAbortBtn.SetClientData((void*)&iEnable);
    m_Dialog->AddPendingEvent(evtSetEnableAbortBtn);
}

// This function sets the gauge position (iPos = nnn(percent)) 
void start_diagsApp::SetGaugePosition(int iPos)
{
    m_iGauge = iPos;
    wxCommandEvent evtSetGaugePos(wxEVT_COMMAND_MENU_SELECTED, SD_GAUGE_POS);
    evtSetGaugePos.SetClientData(&m_iGauge);
	m_Dialog->AddPendingEvent(evtSetGaugePos);
}

void start_diagsApp::CloseMainDlg()
{
    wxCommandEvent evtCloseMainDlg(wxEVT_COMMAND_MENU_SELECTED, SD_CLOSE_MAIN_DLG);
    m_Dialog->AddPendingEvent(evtCloseMainDlg);
}

// end of start_diagsApp class implementation

//---- TestObjects class functions ---------------------------
TesterObjectsStruct::TesterObjectsStruct() : Tester(NULL), cxnPtr(NULL), Program(NULL), statePtr(NULL)
{
}

TesterObjectsStruct::~TesterObjectsStruct()
{
    deleteTesterObjects();
}

//-----------------------------------------------------------------------------
/*CreateTesterObjects creates the pointers necessary to communicate with the 
  tester.
 */
int TesterObjectsStruct::createTesterObjects(char *testerName1)
{
  //Try to connect to tester up to 7 times, waiting 1 sec in between tries.
  int NotConnected = 1;
  int SleepCnt = 0;

  while((NotConnected == 1) && (SleepCnt < 10)) {
    Tester = new TesterConnection(testerName1);
    if(Tester->getStatus() != EVXA::OK) {
      fprintf(stderr, "ERROR in TesterConnection constructor: %s\n", Tester->getStatusBuffer());
      deleteTesterObjects();
      sleep(1);
      SleepCnt++;
      continue;
    }
    cxnPtr = new TestheadConnection(testerName1, 1);
    if(cxnPtr->getStatus() !=  EVXA::OK) {
      fprintf(stderr, "ERROR in TestheadConnection constructor:%s\n%s\n", cxnPtr->getStatusBuffer(), testerName1);
      deleteTesterObjects();
      sleep(1);
      SleepCnt++;
      continue;
    }
    Program = new ProgramControl(*cxnPtr);
    if(Program->getStatus() !=  EVXA::OK) {
      fprintf(stderr, "ERROR in Program constructor:%s\n", Program->getStatusBuffer());
      deleteTesterObjects(); 
      sleep(1);
      SleepCnt++;
      continue;
    }
    statePtr = new StartDiagsStateNotification(*cxnPtr);
    if(statePtr->getStatus() !=  EVXA::OK) {
      fprintf(stderr, "ERROR in statePtr constructor:%s\n", Program->getStatusBuffer());
      deleteTesterObjects();
      sleep(1);
      SleepCnt++;
      continue;
    }
    else
    {
      NotConnected = 0;
    }

    sleep(1);
    SleepCnt ++;
  }
  if(SleepCnt == 10)
    return -1;
  return 1;
}

//-----------------------------------------------------------------------------
/* DeleteTesterObjects is called when a connection is broken. 
*/
void TesterObjectsStruct::deleteTesterObjects()
{
  if(Program != NULL) {
    delete Program;
    Program = NULL;
  }
  if(cxnPtr != NULL) {
    delete cxnPtr;
    cxnPtr = NULL;
  }
  if(Tester != NULL) {
    delete Tester;
    Tester = NULL;
  }
  if(statePtr != NULL) {
    delete statePtr;
    statePtr = NULL;
  }
}


bool RestartTester(start_diagsApp* pstart_diagsApp)
{
    EVXAStatus code = EVXA::BAD_STATUS;

    // trying to connect to tester  
    int i;
    for (i = 0; i < WAIT_TESTER_KILL; i++)
    {
        TesterConnection tester(testerName);
        code = tester.getStatus();
        if (code != EVXA::OK)
            break;

        // sim or tester is running
        // make sure if 'restart_tester -k' is not launched
        pid_t pid = GetPid("restart_tester");

//        fprintf(stderr, "1. restart_tester pid = %d\n", pid);

        if(pid == 0)
        {
            // 'restart_tester -k' is not running
            // check for the same user
            wxString strUserName;
            if (!isTheSameUser(strUserName)) //not the same user
            {
                fprintf(stderr, "The tester %s is started by a different user %s.\nExiting.", 
                        testerName, !strUserName.IsEmpty() ? strUserName.c_str() : "unknown");
                return false;
            }
            break;
        }
        else
        {
            // 'restart_tester -k' is running
            // wait some time while 'restart_tester -k' is running
            #define LOOP_COUNT  20
            int k;
            for (k = 0; k < LOOP_COUNT; k++)
            {
                pid_t pid = GetPid("restart_tester");
                if(pid == 0)
                    break;

                sleep(1);

//                fprintf(stderr, "2. restart_tester pid = %d\n", pid);
//                fprintf(stderr, "k = %d\n", k);
            }
            if(k >= LOOP_COUNT)
            {
                fprintf(stderr, "ERROR: Tester is running and 'restart_tester -k' is trying to kill it. Exiting\n");
                return false;
            }
        }
    }
    if (code == EVXA::OK)
    {
        // tester is already started by the same user
        gTesterStartedSameUser = true;
        return true;
    }

    // The tester is not started so we need to start it

#ifdef PRINT_TIME
    wxDateTime time_16 = wxDateTime::UNow();
    wxTimeSpan span_16 = time_16.Subtract(time_0);
    wxLongLong diff_16 = span_16.GetMilliseconds();
    wxString strDiff_16 = "Starting tester - " + diff_16.ToString();
    fl.AddLine(strDiff_16);
#endif

    p_start_diagsApp->SetGaugePosition(20);
    p_start_diagsApp->PostMessage(szStartTester);

    gTesterStarted = true;

    // restart_tester
    TesterConnection tester(testerName);
    for (i = 0; i < 5; i++)
    {
//        fprintf(stderr, "Attempt %d to restart the tester %s\n", i+1, testerName);

        code = tester.restartTester(const_cast<char*>("-nfaproc"));
        if (code == EVXA::OK)
            break;
    }
    if (code != EVXA::OK)
    {
        fprintf(stderr, "ERROR: Restart tester failed.\n%s\n", tester.getStatusBuffer());
        return false;
    }
    return true;
}


//-----------------------------------------------------------------------------
/* Takes care of command line arguments.
 */
void argsUsage()
{
    fprintf(stderr, "Usage:\n");
    fprintf(stderr, "start_diags -t <tester_name> [-r/role <role>] [-x <setup_list>] [-a/autostart <ON, OFF>\n");
    fprintf(stderr, "\t-t <tester name>.\n");
    fprintf(stderr, "\t-r/role <role> Set current user role, <role> accepts only 'EngDev', 'BoardUser', 'ExtSysUser', 'SysUser', 'PmUser' values.\n");
    fprintf(stderr, "\t-x <setup_list> Set current setup list, <setup_list> accepts only valid setup list .xml file.\n");
    fprintf(stderr, "\t-a <ON/OFF> Auto Start and Stop the smcplus.\n");
}

void parseArgs(int argc, char **argv)
{
    for (int i = 1; i < argc; i++)
    {
        if (!strcmp(argv[i], "-t") || !strcmp(argv[i], "-tester"))
        {
            if ( ++i >= argc )
            {
                fprintf(stderr, "ERROR: found -t/-tester argument but no tester name, tester '%s' will be used.\n\n", testerName);
                argsUsage();
                break;
            }
            else
            {
                testerName[strlen(argv[i])] = '\0';
                strcpy(testerName, argv[i]);
            }
        }
        else if (!(strcmp(argv[i], "-r")) || !(strcmp(argv[i], "-role")))
        {
            if ( ++i >= argc )
            {
                fprintf(stderr, "ERROR: found -r/role argument whithout value\n\n");
                argsUsage();
                break;
            } 
            else
            {
                setenv("SMC_SET_ROLE", argv[i], 1);  
            }
        }
        else if (!(strcmp(argv[i], "-k")))
        {
            gKill = true;
            if ( ++i >= argc )
            {
                fprintf(stderr, "ERROR: found -k argument but no tester name, tester '%s' will be used.\n\n", testerName);
                argsUsage();
                break;
            }
            else
            {
                testerName[strlen(argv[i])] = '\0';
                strcpy(testerName, argv[i]);
            }
        }
        else if (!(strcmp(argv[i], "-u")))
        {
            gUnload = true;
            if ( ++i >= argc )
            {
                fprintf(stderr, "ERROR: found -k argument but no tester name, tester '%s' will be used.\n\n", testerName);
                argsUsage();
                break;
            }
            else
            {
                testerName[strlen(argv[i])] = '\0';
                strcpy(testerName, argv[i]);
            }
        }
        else if (!(strcmp(argv[i], "-x")))
        {
            if ( ++i >= argc )
            {
                fprintf(stderr, "ERROR: found -x argument whithout value\n\n");
                argsUsage();
                break;
            } 
            else
            {
                setenv("SMC_SETUP_LIST", argv[i], 1);  
            }
        }
        else if (!(strcmp(argv[i], "-a")))
        {
            if ( ++i >= argc )
            {
                fprintf(stderr, "ERROR: found -a argument without value\n\n");
                argsUsage();
                break;
            } 
            else
            {
                setenv("SMC_AUTO_START", argv[i], 1);  
            }
        }        
        else
        {
            fprintf(stderr, "ERROR: found unknown argument '%s'.\n\n", argv[i]);
            argsUsage();
            if ( ++i >= argc )
                break;

            continue;
        }
    }
    return;
}

int main_serverLoop()
{
  fd_set read_fd;
  int stateSockId = TesterObjects.statePtr->getSocketId();

  FD_ZERO(&read_fd);
  FD_SET(stateSockId, &read_fd); //add state notifications to select
   
  int num_fds = stateSockId+1;
  int num_ready;
  struct timeval timeout;
  timeout.tv_sec = 0;
  timeout.tv_usec = 500000; // 500 milliseconds
if((num_ready = select(num_fds, &read_fd, NULL, NULL, &timeout)) < 0) {
    perror("main_serverLoop select failed ");
  }

  if(FD_ISSET(stateSockId, &read_fd)) {//handle requests for state notifications.
    if(TesterObjects.statePtr->respond(stateSockId) != EVXA::OK) {
      const char *errbuf = TesterObjects.statePtr->getStatusBuffer();
      fprintf(stdout, "ERROR state respond: %s\n", errbuf);
      testerReconnect = 1;
      return 0;
    }
  }

  return 1;
}


void serverLoop()
{
  int mainLoop = 1;
  //fprintf(stderr, "Entering Server Loop\n");
  while(mainLoop == 1) { // This is to allow reconnects if needed
      pthread_testcancel();

    selectLoop = 1;
while((selectLoop == 1) && (exitServerLoop == 0) && !TesterObjects.cxnPtr->isTesterReady()) { // This is to go back to select loop after select is handled.
      selectLoop = main_serverLoop();
    }
    if(testerReconnect == 1) {//try to reconnect to tester
      testerReconnect = 0;
      exitServerLoop = 0;
      fprintf(stderr, "serverLoop trying to reconnect\n");
      TesterObjects.deleteTesterObjects();
      int conn_ok = TesterObjects.createTesterObjects(testerName);
      if(conn_ok == 1)
        fprintf(stdout, "reconnect successful\n");
      else {
        fprintf(stdout, "reconnect unsuccessful, exiting\n");
        mainLoop = 0;
      }  
    }
    else
      mainLoop = 0;
  }
}

void StartDiagsStateNotification::testerReady(void)
{
    exitServerLoop = 1;
}

void StartDiagsStateNotification::testerMessage(const EVX_TESTER_MESSAGE_TYPE msg_type, const char *msg_txt)
{
    // for now send all message types to the info window of optool.
    switch (msg_type)
    {
    case EVX_MSG_MESSAGE:
    case EVX_MSG_ADVISORY:
    case EVX_MSG_STATUS:
        if (msg_txt != NULL && p_start_diagsApp != NULL)
        {
//            std::cout << msg_txt << std::endl;
            // disable "Abort" button
            p_start_diagsApp->SetEnableAbortBtn(false);

            // post the message
            p_start_diagsApp->PostMessage(msg_txt);
        }

        break;
    default:
        break;
    }
}

