#include "signal_handler.h"
#include "ev_signal.hxx"
#include "rtm.hxx"
#include "common_code.hxx"
#include "evx_commands.hxx"

extern const char * program_name;

static void (*otherCleanupFunc)() = 0;

void exit_tool_really(int sig);

void tool_sig_handler(int sig, int code, sigcontext* scp, char* addr)
{  // re-re-engineer of Ivys newfangled sig trapper
    TR_DEBUG2( TOOL_CLASS, BIT_11, 0, "tool_sig_handler (%d) abh = %d",
    sig, already_been_here );

    sur_main_rtm.set_exit_stack(sig,code,scp,addr);

    //log crash to file (if this was a crash)
    switch (sig)
    {
    case EV_X_FATAL_ERROR_SIGNAL : // comes from our X error handler.
    case 0 :       // called directly
    case SIGHUP :
    case SIGINT :
    case SIGTERM :
    case SIGPIPE : // these are not crashes
        break;
    default :
        std::string mystack;
        if ( TR_DEBUG ( TRIGGER_TOOL, BIT_31, 0 ) ) 
            evm_get_stack(sig,mystack); // stack collection 145836 MEM
        ev_mtbfErrorLog(sig, "crash", program_name, mystack.c_str() );            
        break;
    }

    if (sig == SIGSEGV || sig == SIGBUS)
    {
        if (otherCleanupFunc)
            otherCleanupFunc();
        tr_cleanup();
    }
    exit_tool_really(sig); // in enVisionInit.cxx 11-3-93 VG
}


// We only need to handle three groups of signals: (SIGSEGV || SIGBUS), (SIGHUP || SIGINT || SIGTERM || SIGPIPE), everything else
// Or if we need to quit: (SIGINT, etc)
static XtSignalId signalHandlerQuit;
// If we crash and need to cleanup: (SIGSEGV/SIGBUS)
static XtSignalId signalHandlerCrashWithCleanup;
// If we just crash: (Everything else)
static XtSignalId signalHandlerCrash;

static void unixSignalHandler(int sig)
{
    switch(sig)
    {
    case SIGHUP:
    case SIGINT:
    case SIGTERM:
    case SIGPIPE:
        XtNoticeSignal(signalHandlerQuit);
        break;
    case SIGSEGV:
    case SIGBUS:
        XtNoticeSignal(signalHandlerCrashWithCleanup);
        break;
    // Ignore stop/continue here as they make debugging annoying
    case SIGCONT:
    case SIGSTOP:
        break;
    default:
        XtNoticeSignal(signalHandlerCrash);
        break;
    }
}
// We probably don't care too much about the specific signal that was sent
// The only thing that might is sur_main_rtm.set_exit_stack.
static void xtSignalHandler (XtPointer, XtSignalId * sig)
{
    if (*sig == signalHandlerQuit)
        tool_sig_handler(SIGQUIT);
    else if (*sig == signalHandlerCrash)
        tool_sig_handler(SIGILL);
    else if (*sig == signalHandlerCrashWithCleanup)
        tool_sig_handler(SIGSEGV);
}

void SetupMotifSignalHandler(XtAppContext app, void(*func)())
{
    signalHandlerQuit = XtAppAddSignal(app, xtSignalHandler, NULL);
    signalHandlerCrash = XtAppAddSignal(app, xtSignalHandler, NULL);
    signalHandlerCrashWithCleanup = XtAppAddSignal(app, xtSignalHandler, NULL);
    ev_signal_handler( (void*)unixSignalHandler);
    otherCleanupFunc = func;
}