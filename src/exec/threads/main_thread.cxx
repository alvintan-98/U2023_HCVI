//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// main_thread.cxx  --  
//
// This is the main thread. The duty of this thread include the following:
//
// 1. create/start the signal handler thread - handles all async signals
// 2. create a server socket, listen for requests
//
//    - reset         :     A reset request (no explicit hard reset support)
//    - program state :     Is program loaded? Is it running? etc
//    - prog loading  :     Listen for the program loading command from envif
//                          at that point it can start the execution thread
//    - others?
// 3. create a pipe used for communication with any other thread, one particular
//    use is to restart execution thread in case it crashes - not used for now
// 4. listening for unloading command and forward the command to exec thread,
//    then wait for it to terminate
//////////////////////////////////////////////////////////////////////

#include <fcntl.h>

#include "GhostExec.hxx"
#include "mtplib/mtp_client.hxx"
#include "evxa/EVXA_Structs.hxx"
#include "TestProg.hxx"
#include "include/tc_main.ph"
#include "mtplib/mtbf_log.hxx"
#include "include/tcif_cmds.h"
#include "include/cctm_conv.h"
#include "include/proc_args.hxx"  // for ltx_path
#include <pthread.h>
#include "thread_common.hxx"
#include "UTLErrorHandler.hxx"
#include <stdio.h>
// hnalband: SPR164770 - added for init_comm
#include "uxi/UxiIf.h"

// CosmLib includes.
#include "cosmlib/file/FileUtil.h"
#include <vector>
#include "cosmlib/string_util/EnvAccess.h"
#include "comm_utils/TraceLog.h"
#include "mtplib/LockFd.h"
#include <atomic>

extern bool init_thread();
void restart_exec_threads();

// All our work is in LTXC.  This is the only namespace that should be global to whole file.
using namespace std;
using namespace LTXC;

//default reset timeout
const int RESET_TIMEOUT = 5; //default 5 second timeout for soft reset

int EV_GhostDispatch(IPC_MSG& msg_arg);
int EV_CadenceJobs(IPC_MSG&);

//defined in evtc_main.cxx now
void envision_session_init(int tcid, int progno);
void envision_evtc_exec_init();
void unison_init_exec_out(const char *tester_name, int head);  // ghost_output.cpp

// Global reset flag, defined in Ghost.cxx
extern boolean evtc_is_resetting;
extern boolean exec_reset_started; //defined in Ghost.cxx
extern char* unison_tester_name; // hnalband: SPR145566 - Defined in utlrt_main.cpp.  Holds tester name from argv.
extern boolean unison_connect_to_dataviewer; // hnalband: SPR145566 - Defined in utlrt_main.cpp

// Global variables for partial powerup
extern int partial_powerup;
extern POWER_HDWR ppu_hdwr;

extern void evSetThreadIndex(int index);


atomic<bool> utlrtDoneInitializing;



ev_FileLock::ev_FileLock(const char *file_name, const char *path, bool setLock) : FileName(), Path("/tmp"), FullPath(), LockingProcessUser(), 
								    IsLockedByMe(false), FilePathValid(false)
{
    SetFileName(file_name);
    SetFilePath(path);
    if (setLock)
        SetLock();
}

ev_FileLock::~ev_FileLock()
{
    UnsetLock();
}

const char *ev_FileLock::GetLockingProcessUser() const
{
    return LockingProcessUser.c_str();
}

void  ev_FileLock::UpdateFullPath()
{
    if (FileName.size() > 0) {
	if (Path.size() < 1)
	    Path = "/tmp";
	const char *path = Path.c_str();
	const char *fn = FileName.c_str();
	if ((path != NULL) && (fn != NULL)) {
	    int plen = strlen(path);
	    int flen = strlen(fn);
	    if ((plen > 0) && (flen > 0)) {
	    	FullPath = path;
		if (path[plen - 1] != '/')
		    FullPath += "/";
		FullPath += fn;
		FilePathValid = true;
		return;
	    }
	}
    }
    FilePathValid = false;
}

void ev_FileLock::SetFileName(const char *name)
{
    if ((name != NULL) && (strlen(name) > 0)) {
    	FileName = name;
    	UpdateFullPath();
    }
}

void ev_FileLock::SetFilePath(const char *path)
{
    if ((path != NULL) && (strlen(path) > 0)) {
    	Path = path;
    	UpdateFullPath();
    }
}

#define FL_FILE_MODE (S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH)

bool ev_FileLock::SetLock(double timeOut)
{
    IsLockedByMe = false;
    if (!FilePathValid)
        return false;

    // open lock file
    mode_t mode = umask(0);
    int openFlags = O_WRONLY | O_TRUNC | O_CREAT;
    int fd = open(FullPath.c_str(), O_WRONLY | O_TRUNC | O_CREAT, FL_FILE_MODE);
    umask(mode);
    if (fd < 0)
        return false;

    struct flock lock{};
    lock.l_type = F_WRLCK;
    lock.l_start = 0;
    lock.l_whence = SEEK_SET;
    lock.l_len = 0; /* lock entire file */

    bool printed = false;
    bool failedToGetLock = false;
    auto start = chrono::high_resolution_clock::now();
    while (fcntl(fd, F_SETLK, &lock) < 0 && !failedToGetLock)
    {
        /* file already locked, wait for it to be available */
        if ((errno == EACCES || errno == EAGAIN))
        {
            // try to figure out who locked it for the error message
            if (fcntl(fd, F_GETLK, &lock) >= 0)
            {
                struct stat buf;
                std::string fileName("/proc/");
                fileName += to_string(lock.l_pid);
                if (stat(fileName.c_str(), &buf) < 0)
                    close(fd);
                else
                {
                    char buf_passw[1024];
                    int rc;
                    struct passwd password;
                    struct passwd *pwdPtr;

                    rc = getpwuid_r(buf.st_uid, &password, buf_passw, 1024, &pwdPtr);

                    if (pwdPtr == NULL)
                    {
                        if (rc != 0)
                            errno = rc;
                    }
                    LockingProcessUser = (pwdPtr != NULL) ? pwdPtr->pw_name : "";
                    if (!printed)
                    {
                        std::cerr << "Tester hardware locked by process ID=" << lock.l_pid << " user " << LockingProcessUser;
                        if (timeOut >= 0)
                            cerr << " waiting";
                        printed = true;
                    }
                }
            }
            if (timeOut == 0 || chrono::duration_cast<chrono::seconds>(chrono::high_resolution_clock::now() - start).count() < timeOut)
            {
                if (printed)
                    std::cerr << ".";
                usleep(1000000);
            }
            else
            {
                failedToGetLock = true;
            }
        }
        else // timeout expired, give up
        {
            failedToGetLock = true;
        }
    }
    if (!failedToGetLock)
    {
        struct stat buf{};
        std::string fileName("/proc/");
        fileName += to_string(lock.l_pid);
        if (stat(fileName.c_str(), &buf) >= 0)
        {
            char buf_passw[1024];
            int rc;
            struct passwd password;
            struct passwd *pwdPtr;

            rc = getpwuid_r(buf.st_uid, &password, buf_passw, 1024, &pwdPtr);

            if (pwdPtr == NULL)
            {
                if (rc != 0)
                    errno = rc;
            }
            LockingProcessUser = (pwdPtr != NULL) ? pwdPtr->pw_name : "";
        }
        else
            LockingProcessUser = "";
        IsLockedByMe = true;
    }
    if (printed)
        cerr << endl;

    return (IsLockedByMe);
}

bool ev_FileLock::UnsetLock()
{
    if (IsLockedByMe)
    {
        IsLockedByMe = false;
        mode_t mode = umask(0);
        int fd = -1;
        int openFlags = O_WRONLY | O_TRUNC;
        if ((fd = open(FullPath.c_str(), O_WRONLY | O_TRUNC | O_CREAT, FL_FILE_MODE)) < 0)
        {
            umask(mode);
            return false;
        }
        umask(mode);
        struct flock lock;
        lock.l_type = F_UNLCK;
        lock.l_start = 0;
        lock.l_whence = SEEK_SET;
        lock.l_len = 0; /* lock entire file */

        fcntl(fd, F_SETLK, &lock);
        close(fd);
        return true;
    }
    return false;
}

//use this variable to record if an envision session exists. This global will
//help the main thread record the state of envision execution (e.g. is tc running,
//is program loaded etc)
static boolean envision_session = FALSE;
extern boolean envision_running;
extern boolean envision_breakpoint;
extern boolean evtc_exec_dying;

//this variable helps main thread to decide if need to do tester
//initialization (pwrup) again
static boolean pwrup_done = FALSE;

extern "C" void main_cleanup_handler(void *);

//define how hard reset happens
HARD_RESET_TYPE hr_type = HR_CANCEL; //default use pthread_cancel

//define an enum used by NotifyErrorToolReset & NotifyEvxioReset to return
//a more useful state (instead of just TRUE/FALSE), this can help document
//the nicif/evxio hang state
enum ResetSysState
{
    HAS_NOTHING = 0, //nothing
    ERR_BLOCKED,     //evtc execution thread blocked on error or dataviewer input
    ERR_SYS          //nicif/evxio hang caused timeout and not return real status (or errortool died unexpected)
};

//let errorTool know evtc is resetting in case it may be blocked
static void NotifyErrorToolReset()
{
    if (LTXC::WaitingOnErrorResponse::isWaiting())
    {
        // Unconditionally send a message to any error tool that might be up that reset is starting
        const char* tester_name = getenv("LTX_TESTER");
        std::unique_ptr<LTXC::Uipc::RemoteServer> m_remoteServer = std::unique_ptr<LTXC::Uipc::RemoteServer>(new LTXC::Uipc::RemoteServer(tester_name, "UxiSessionServer"));
        std::unique_ptr<LTXC::Uxi::ErrorPublisher> m_publisher = std::unique_ptr<LTXC::Uxi::ErrorPublisher>(new LTXC::Uxi::ErrorPublisher(*m_remoteServer, "ErrorPublisher"));
        m_publisher->Respond(Uxi::ErrorButton::Reset, -1, -1);
        LTXC::WaitingOnErrorResponse::wait(std::chrono::seconds(10)); // wait to exit error
    }
}

//notify evxio system reset, return boolean to indicate if the system is blocked on getting
//user input (e.g. dataviewer user input)
static ResetSysState NotifyEvxioReset()
{
    IPC_MSG ipc_msg;
    STS sts;
    SOCK_IPC *nic_tcif = MTP_Client::GetSocket(eTcif, sts);
	LockFd lock(nic_tcif);

    //as long as nicif is working, 'nic_tcif' should always be OK, but there's rare chances it
    //can return NULL, just check to make sure, if it's NULL, return ERR_SYS so that the main
    //thread can kill the current execution and restart it, doesn't matter what it is doing, the
    //reason is that since we know nicif is not working (correctly), there's no point of continue
    //the execution thread
    if (!nic_tcif)
        return ERR_SYS;
    
    //to handle the situation where the nicif->evxio path is blocked (because either nicif or evxio)
    //is blocked, we use a localized read timeout (5 seconds) to guard against this situation,
    //if timeout happens, we issue an automatic hard reset
    //nic_tcif->set_read_timeout(5); //5 seconds wait for reply
    
    //no need to check nic_tcif here because it has to be OK
    ipc_msg.write_msg(nic_tcif, DEV_EVXIO, MTP_SOFT_RESET,
                      1, STS_OK, sts);
    ipc_msg.close_write(sts);
    if (!sts.ok())
    {
        //reset nic_tcif read timeout before return
        return HAS_NOTHING; //this should not happen
    }
    else
    {
        //wait for the MTP_SOFT_RESET_ACK reply
        LWORD status = 0;
        ipc_msg.read_reply_msg(MTP_SOFT_RESET_ACK, status, sts);
        if (sts.ok())
            ipc_msg.close_read(sts);

        //reset nic_tcif read timeout before return
        //nic_tcif->set_read_timeout(-1); //give a negative number to disable read timeout

        //if sts is not good, default to be timeout
        return (status == 0 && sts.ok()) ? HAS_NOTHING : ((status == 0) ? ERR_SYS : ERR_BLOCKED);
    }
}

//this function starts the partial powerup thread which partially powers up
//the tester
static void start_partial_powerup_thread()
{

    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 16 * 1024 * 1024); //16MB
    int err = pthread_create(&ppu_tid, &attr, ppu_thread, 0);
    char szError[1024];
    while (err)
    {
        char szError[1024];
        //immediately retry
        sleep(1);
        err = pthread_create(&ppu_tid, &attr, ppu_thread, 0);
    }
    pthread_attr_destroy(&attr); //destroy it after use to prevent memory leak

    //created - wait for it to finish
    void *join_status = NULL;
    if(ppu_tid > (unsigned int)0)
        pthread_join(ppu_tid, (void **)&join_status);
    ppu_tid = 0;
    
    partial_powerup = FALSE;
}


static void start_session_exec_threads()
{
    restart_exec_threads();
    
    //declare envision session exists
    envision_session = TRUE;
    extern boolean envision_cleanedup;
    envision_cleanedup = FALSE;

    // Moved this to exec_thread.cxx after envision_session_init which ends up initializing the DriverManager   // utlrtDoneInitializing = true;
}

extern TEXT sim_tester_name[MAX_PNAME-13];

static int send_xmsg_lock (const std::string &msg)
{
    TEXT procname[256] ="evtc.";
    strcat(procname, sim_tester_name);
    TEXT xmsg_cmd[MAX_PNAME] = "";
    TEXT *xmsg_args[6] = {0};
    int argcnt = 0;

    snprintf(xmsg_cmd, sizeof(xmsg_cmd), "%s/com/xmsg", ltx_path);
    xmsg_args[argcnt++] = procname;
    xmsg_args[argcnt++] = (TEXT *)"-err";
    xmsg_args[argcnt++] = (TEXT *)msg.c_str();
    xmsg_args[argcnt++] = (TEXT *)"-title";
    TEXT xmsg_title[256] = "";
    snprintf(xmsg_title, sizeof(xmsg_cmd), "%s %s", sim_tester_name, "Tester Lock Error");
    xmsg_args[argcnt++] = xmsg_title;
    xmsg_args[argcnt] = NULL;

    int pid = 0;
    switch (pid = fork())
        {
        case -1:
            {
            char szError[1024];
            fprintf(stderr, "Warning: can not fork xmsg process to show evtc lock error messages for tester %s - %s\n",
                    sim_tester_name, strerror_r(errno, szError, 1024));
            return -1;
            }
        case 0: //child process
            if (execv(xmsg_cmd, xmsg_args))
                {
                char szError[1024];
                fprintf(stderr, "Error: can not execute xmsg process for tester %s - %s\n",
                        sim_tester_name, strerror_r(errno, szError, 1024));
                return 0;
                }
            break;
        default: //parent process
            //return pid;
            break;
        }
    return pid;

}

// Start the exex thread
void restart_exec_threads()
{
	// Before anything uses DMD force back to the release relative area.
	Cosmos::EnvAccess::putStr((Cosmos::FileUtil::getArchPath()+"/SiteConfig"),"DMD");
    pthread_attr_t attr;
    configure_evtc_thread_stack_attr("EXEC", &attr, 32*1024*1024);
    exec_tid = 0;
    pthread_create(&exec_tid, &attr, exec_thread, reinterpret_cast<void *>(1));
    pthread_attr_destroy(&attr); //destroy it after use to prevent memory leak
}


//separate the reset command function 
void evtc_reset()
{
    STS sts;
    ResetSysState istat = HAS_NOTHING;
    int nusleep=0;

    // If execution thread is blocked on getting user response from errorTool,
    // respond to the error automatically.
    NotifyErrorToolReset();

    // Received a reset request while in reset. This can happen if the user hits
    // reset while unison is handling a critical error.
    if (evtc_is_resetting)
    {
        //send a notification so optool can update the display
        EV_CURTP->EVXStateNotification(EVX_PROGRAM_RESET_DONE, "Done reset");
        return;
    }

    //if reset - do reset

    // Reset the is_paused flag to FALSE
    tr_sp->is_paused = FALSE;
    
    //this should not happen, in case it does happen, take care of it
    if (!envision_session)
    {
        // a session has not start yet)

        // Log the reset rejected event to Tester Archive data files...
        log_event((char *)MTP_GetTesterName(), (char*)"reset", (char*)"rejected", (char*)"evtc",
                  (char*)"Reset rejected since envision session has not yet started", &sts);

        //although we didn't really do reset, send a notification so optool can update
        //the display
        if (EV_CURTP)
            EV_CURTP->EVXStateNotification(EVX_PROGRAM_RESET_DONE, "Done reset");
        return;
    }

    //if it's not executing, simply run the on_reset flow
    if (!envision_running)
    {
        // Log the reset event to Tester Archive data files...
        log_event((char *)MTP_GetTesterName(), (char*)"reset", (char*)"received", (char*)"evtc", (char*)"Reset request received by main thread", &sts);


        boolean synchronous = FALSE;
        EV_Command(EXEC_FLOW_ENTRYPOINT, BaseSharedObjectPtr::SHMNULL(), EVOF_ON_RESET, 0, 0, 0,synchronous);

        //send a notification so optool can update the display
        EV_CURTP->EVXStateNotification(EVX_PROGRAM_RESET_DONE, "Done reset");
        return;
    }


    //state notification - send notification before setting flag, otherwise it may finish reset before
    //send the actual reset notification - yux 09/11/2003
    // PAR - this hangs on a file lock if error tool is waiting on a response. Hope nobody needed this notification
    EV_CURTP->EVXStateNotification(EVX_PROGRAM_RESET, "Resetting program ...");
          
    // Log the reset event to Tester Archive data files...
    log_event((char *)MTP_GetTesterName(), (char*)"reset", (char*)"received", (char*)"evtc", (char*)"Reset request received by main thread", &sts);

    //now set the flag, wait RESET_TIMEOUT seconds for a regular reset finishes
    evtc_is_resetting = TRUE;
    exec_reset_started = FALSE; //declare the execution thread hasn't processing reset yet (set in FinishReset)
    tr_sp->reset_flag = EVs_SOFT_RESET;

    //note: we check envision breakpoint first in case it's at a point that cadence transfered breakpoint
    //to envision, if that's the case, we should think it is at envision breakpoint instead of cadence
    //breakpoint
    if (envision_breakpoint)
    {
        //else if at envision++ breakpoint, also needs to tell the execution thread to exit local server loop
        EV_MsgToGhost(EXEC_RESET);
    }

    /** Special Case 2: **/
    // Check evxio to see if execution thread is blocked on getting user input
    if ((istat = NotifyEvxioReset()) != HAS_NOTHING)
    {
      pthread_kill (exec_tid, SIGUSR1); // signal exec thread to throw an exception  
    }
}


//this routine deals with main thread server service (e.g. reset)
static int main_thread_job(IPC_MSG& msg)
{
    //before we start the execution thread, we allow client to send message
    //to evtc (e.g. query evtc state, is it running? is it a debug session, etc), e.g.
    //we want to take over tcif's job in the main thread
    DSP_HDR *read_header = msg.rhdr();
    STS sts;

    //cache the read socket sid, check the sid to make sure it's valid at the end when
    //reply the message, it is possible that the socket is disconnected and deleted
    //in the middle (e.g. during each EV_COMMAND call, envif can be destroyed and disconnected)
    int rd_sid = msg.rd_ipc()->sid();
    
    //partial powerup
    if( read_header->cmd == POWER_HDWR_CRATE)
        {
        partial_powerup = YES;
        ppu_hdwr.type   = POWER_HDWR_CRATE; //partial powerup individual crate
        msg.read_data(&ppu_hdwr.crate_num, sizeof(unsigned short), sts, YES);
        if (!sts.ok())
            fprintf(stderr, "Error reading POWER_HDWR_CRATE flag : %s\n", sts.msg());
        sts.clear();
        msg.read_data(&ppu_hdwr.inv, sizeof(int), sts, YES);
        if (!sts.ok())
            fprintf(stderr, "Error reading POWER_HDWR_CRATE flag : %s\n", sts.msg());
        sts.clear();
        msg.close_read(sts);  
        
        }
    else if (read_header->cmd == POWER_HDWR_TH)
    {
        partial_powerup     = YES;
        ppu_hdwr.type       = POWER_HDWR_TH; //partial powerup test head
        ppu_hdwr.crate_num  = TH_CC_BASE;
        msg.read_data(&ppu_hdwr.inv, sizeof(int), sts, YES);
        if (!sts.ok())
            fprintf(stderr, "Error reading POWER_HDWR_TH flag : %s\n", sts.msg());
        sts.clear();
        msg.close_read(sts);  
      
    }
    else if (read_header->cmd == POWER_HDWR_NO_INV)
    {
        partial_powerup     = YES;
        ppu_hdwr.type       = POWER_HDWR_NO_INV; //partial powerup all digital
        ppu_hdwr.inv        = NO;
    }
    if(partial_powerup)
    {
        //start the partial powerup thread
        start_partial_powerup_thread();
        return 0;
    }

    //reset command now sent to evtc main thread directly
    if (read_header->cmd == MTP_SOFT_RESET)
    {
        evtc_reset();
        return 0;
    }

    
    //get command from message
    msgstruct localmsg;
    boolean synchronous = FALSE;

    sts.clear();
    msg.read_data(&localmsg, sizeof(localmsg), sts);
    if (!sts.ok())
    {
        return 1; //terminate the loop
    }

    sts.clear();
    msg.read_data(&synchronous, sizeof(synchronous), sts);
    if (!sts.ok())
    {
        return 1; //terminate the loop
    }

    //don't care about other stuff, switch on command
    sts.clear();
    int rval = 0; //return value
    boolean ok = TRUE;

    switch (localmsg.mtype)
    {
      case EXEC_DIE:
        {
            // kill the exec thread
            if (exec_tid)
            {
                pthread_cancel(exec_tid);
                exec_tid = 0;
            }
	    }
	break;
      case EXEC_RESET:
        {
        // Reset command, do reset - no longer used since command has changed 
        // to MTP_SOFT_RESET and is sent from the client to evtc main thread 
        // directly - yufeng 12/13/2004
        evtc_reset();
        }
        break;

      default:
        rval = 1; //error
        ok = FALSE; //error command
        break;
    }
    //if synchronous command, reply the command and then reply the result
    if (synchronous == TRUE)
    {
        //need to handle the special case where envif (or other client) has already disconnected
        MTP_Server_ServerLoop *top_server = MTP_Server_ServerLoop::Get_MTP_Server();

        //top_server has to be non-null, check for the special case just to make sure
        fd_set cur_fds;
        FD_ZERO(&cur_fds);
        if (top_server)
            cur_fds = top_server->GetFdSet();

        if (FD_ISSET(rd_sid, &cur_fds))
        {
            sts.clear();
            msg.reply(STS_OK, sts); //send reply to the command
            sts.clear();
            msg.write_data(&ok, sizeof(ok), sts); //send result back
            sts.clear();
            msg.close_write(sts);
        }
        else
        {
        }
    }
    
    return rval; //return 0 to indicate continue loop
    //return 1 on error
}

extern bool DA_MessageHandler(int sock_fd);
BOOL DA_MessageDispatch (SOCK_IPC *msg)
{
    int sock_fd = (msg) ? msg->sid() : -1;  // get the socket file descriptor
    return (DA_MessageHandler (sock_fd) ? TRUE : FALSE);
}

#ifdef __cplusplus
extern "C"
{
#endif

void main_cleanup_handler(void *)
{
    //mask out all signals inside the thread cleanup handler to avoid getting
    //into signal handler again while being cancelled
    sigset_t new_mask, old_mask;
    sigfillset(&new_mask); //all signals
    pthread_sigmask(SIG_SETMASK, &new_mask, &old_mask); //this is not a cancellation point
    
    process_filelock(); //process file lock in cleanup handler

    //explicitly delete the server loop object
    MTP_Server_ServerLoop * top_server = MTP_Server_ServerLoop::Get_MTP_Server();
    if (top_server)
        delete top_server;
    //restore the old signal mask (put this at the end of this function)
    //this is not important because in all those cases the thread will be terminated anyway, doing
    //this just to be complete
    pthread_sigmask(SIG_SETMASK, &old_mask, NULL);
}

//main thread entry point
void main_thread()
{
    stgcore::CommUtils::TraceLog::info(__FUNCTION__) << std::endl;
    // Totalview 2020 supports showing thread names
    pthread_setname_np(pthread_self(), "main_thread");
    // Get the session type to decide whether to start execs
    // in utlrt, the session type will be EVX_UNISON_SESSION_TYPE
    // in utlmon, it's EVX_NO_SESSION_TYPE
    EVX_SESSION_TYPE evSessionType = MTP_Client::GetSessionType();    

    const char* tester_name = getenv("LTX_TESTER");
    string lockFileName = tester_name ? (string(tester_name) + "_lock") : string ("diamond_tester_lock");
    //
    // This lock is to prevent multiple processes from attempting to access hardware
    // at the same time. Currently, it prevents utlrt from accessing hardware before
    // utlmon has finished doing the tester inventory.
	ev_FileLock LK(tester_name, nullptr, true);
    if (LK.IsLocked() == false)
    {
		char buff[256];
        sprintf(buff, "Unison session already locked by user %s... Aborting!\n", LK.GetLockingProcessUser());
		send_xmsg_lock(buff);
		fprintf(stderr, "%s\n", buff);
        // exit myself
        kill(getpid(), SIGINT);
    }

    // Initialize thread_info.  Since thread_info contains thread log
    // file ptrs, this must be done before opening any logs.
    memset(thread_info, 0, sizeof(thread_info));
    for (int i = 0; i < NUM_TINDEXS; i++)
        thread_info[i].tindex = i;

    evSetThreadIndex(MAIN_TINDEX); 	/* tell the library who the thread is */

    // hnalband: SPR145566 - Initialize stdout and stderror to dataviewer.
    if (getenv("UTLINV_TO_DATAVIEWER") != NULL)
    {
        unison_connect_to_dataviewer = true;
        unison_init_exec_out(unison_tester_name, 0);
    }

    //we can use both the nicif eTc and eNicif service to connect to nicif, but since the eTc servic
    //will later reserved for the execution thread for talking to nicif, it's better use the eNicif
    //service here, so when later we implement partial pwrup, we won't compete with the execution thread
    //for this service. - yux 06/24/2003
    //note: change to use a separate socket by using 'new SOCK_IPC' here instead of doing
    //MTP_Client::GetSocket because that function call returns a global instance, there may be cases where
    //the global object is deleted but this pointer will have no knowledge of it - yux 09/12/2003
    //nicif_sock_ptr = new SOCK_IPC((char *)MTP_GetTesterName(), eNicif, sts); //MTP_Client::GetSocket(eNicif,sts); //this has to return ok
    STS sts;
    nicif_sock_ptr = new MT_SOCK_IPC();
    nicif_sock_ptr = MTP_Client::GetSocket(nicif_sock_ptr, eNicif, sts); //this has to return ok

    // 2. Init thread and execution thread service (this is a client socket connection to nicif eTc service)
    // note that MTP_Client::RegisterCallback does not guarantee a connection will be made, so we will call
    // MTP_Client::GetSocket until a connection is made, otherwise since evtc is started immediately after nicif
    // there's no guarantee that the connection will be made the first try

    while (!MTP_Client::RegisterCallback(eTc, EV_CadenceJobs, sts)) //eTc job (led -> nicif -> evtc) - why not use direct link?
    {
        sleep(1);
    }

    // 3. main thread eTcif client connection to nicif eTcif service, to assume the old TCIF process
    // jobs. Note that nicif create eTcif service right after eTc service, so no need to try wait here
    //if we reach here, the eTcif connection is established, register the callback, use the same function
    //to process TCIF specific commands.
    while (!MTP_Client::RegisterCallback(eTcif, EV_CadenceJobs, sts))
    {
        sleep(1);
    }
        
    stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "call init_thread" << std::endl;
    init_thread(); // call tc_init() to load the hardware drivers and initialize them
    stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "after init_thread" << std::endl;

    // Unlock hardware if we are running from utlmon
    if (evSessionType == EVX_NO_SESSION_TYPE)
        LK.UnsetLock();

    //now create mtp server/client services for all threads, each thread will choose a service
    //to serve (by creating MTP_Server_ServerLoop object)
    // 1. Main thread service
    MTP_Server_RegisterCallback(eEvTC_main, main_thread_job);

    // 4. execution thread service
    // note: this service needs to be created when we about to start the execution thread, because we
    // need to know which head it is for, if we assume we only support one head, we can do it here
    MTP_Server_RegisterCallback(eEv_execOT_1, EV_GhostDispatch);

    //
    // Message handler for DataAnalysis tool
    MTP_Server_RegisterCallback(eDataAnalysis, DA_MessageDispatch);

    // start the exec thread
    stgcore::CommUtils::TraceLog::info(__FUNCTION__) << "start exec thread" << std::endl;
    if (evSessionType != EVX_NO_SESSION_TYPE)
        start_session_exec_threads(); 

    LTXServiceMask main_thread_services(eEvTC_main);
    //push cleanup handler
    pthread_cleanup_push(main_cleanup_handler, (void *)0);
    //note: we'll have eTcif service here later
    MTP_Server_ServerLoop * main_thread_loop = new MTP_Server_ServerLoop(main_thread_services | LTXServiceMask(eTcif));
    main_thread_loop->Start_ServerLoop(); //this should never return

    delete main_thread_loop; //explicitly delete the object
    pthread_cleanup_pop(0);
}

#ifdef __cplusplus
}
#endif

//
// Local Variables:
// c-file-style: "envision"
// End:
//
