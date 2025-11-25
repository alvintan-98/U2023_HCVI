/* debug_signal.c
 * 
 *  Copyright 2000, LTX Corporation, Westwood, MA
 * 
 *  Revision History: 
 *  ~~~~~~~~~~~~~~~~~ 
 * 
 *  00-01-20    wbm     Created sun extended signal debug capability 
 */

#include <signal.h>
#include <stdio.h>
#include <string.h>

#ifdef LINUX_TARGET
#define MAX_SIGNALS (__SIGRTMAX +1)
#else
#define MAX_SIGNALS (_SIGRTMAX +1)
#endif

#define IFMASK(mask) if ((signal_description->si_code & mask) != 0)\
    source_name="##mask"

static void (*user_signal_handlers[MAX_SIGNALS])(int signal_number);
static FILE *debug_streams[MAX_SIGNALS];
#ifdef LINUX_TARGET
static const char *signal_names[] =
    {
     "SIGNAL DEBUG INTERNAL ERROR"  /* No signal generated */
    ,"SIGHUP"	/* hangup */
    ,"SIGINT"	/* interrupt (rubout) */
    ,"SIGQUIT"	/* quit (ASCII FS) */
    ,"SIGILL"	/* illegal instruction (not reset when caught) */
    ,"SIGTRAP"	/* trace trap (not reset when caught) */
    ,"SIGABRT"	/* used by abort, replace SIGIOT in the future */
    ,"SIGBUS"	/* bus error */
    ,"SIGFPE"	/* floating point exception */
    ,"SIGKILL"	/* kill (cannot be caught or ignored) */
    ,"SIGUSR1"  /* User-defined signal 1 (POSIX).  */
    ,"SIGSEGV"	/* segmentation violation */
    ,"SIGUSR2"  /* User-defined signal 2 (POSIX).  */
    ,"SIGPIPE"	/* write on a pipe with no one to read it */
    ,"SIGALRM"	/* alarm clock */
    ,"SIGTERM"	/* software termination signal from kill */
    ,"SIGSTKFLT"  /* Stack fault.  */
    ,"SIGCLD"   /* Child status has changed (POSIX).  */
    ,"SIGCONT"  /* Continue (POSIX).  */
    ,"SIGSTOP"  /* Stop, unblockable (POSIX).  */
    ,"SIGTSTP"  /* Keyboard stop (POSIX).  */
    ,"SIGTTIN"  /* Background read from tty (POSIX).  */
    ,"SIGTTOU"  /* Background write to tty (POSIX).  */
    ,"SIGURG"   /* Urgent condition on socket (4.2 BSD).  */
    ,"SIGXCPU"  /* CPU limit exceeded (4.2 BSD).  */
    ,"SIGXFSZ"  /* File size limit exceeded (4.2 BSD).  */
    ,"SIGVTALRM"  /* Virtual alarm clock (4.2 BSD).  */
    ,"SIGPROF"  /* Profiling alarm clock (4.2 BSD).  */
    ,"SIGWINCH" /* Window size change (4.3 BSD, Sun).  */
    ,"SIGPOLL"  /* Pollable event occurred (System V).  */
    ,"SIGPWR"   /* Power failure restart (System V).  */
    ,"SIGSYS"   /* Bad system call.  */
    };
#else
static char *signal_names[] =
    {
     "SIGNAL DEBUG INTERNAL ERROR"  /* No signal generated */
    ,"SIGHUP"	/* hangup */
    ,"SIGINT"	/* interrupt (rubout) */
    ,"SIGQUIT"	/* quit (ASCII FS) */
    ,"SIGILL"	/* illegal instruction (not reset when caught) */
    ,"SIGTRAP"	/* trace trap (not reset when caught) */
    ,"SIGABRT"	/* used by abort, replace SIGIOT in the future */
    ,"SIGEMT"	/* EMT instruction */
    ,"SIGFPE"	/* floating point exception */
    ,"SIGKILL"	/* kill (cannot be caught or ignored) */
    ,"SIGBUS"	/* bus error */
    ,"SIGSEGV"	/* segmentation violation */
    ,"SIGSYS"	/* bad argument to system call */
    ,"SIGPIPE"	/* write on a pipe with no one to read it */
    ,"SIGALRM"	/* alarm clock */
    ,"SIGTERM"	/* software termination signal from kill */
    ,"SIGUSR1"	/* user defined signal 1 */
    ,"SIGUSR2"	/* user defined signal 2 */
    ,"SIGCLD"	/* child status change */
    ,"SIGPWR"	/* power-fail restart */
    ,"SIGWINCH"	/* window size change */
    ,"SIGURG"	/* urgent socket condition */
    ,"SIGPOLL"	/* pollable event occured */
    ,"SIGSTOP"	/* stop (cannot be caught or ignored) */
    ,"SIGTSTP"	/* user stop requested from tty */
    ,"SIGCONT"	/* stopped process has been continued */
    ,"SIGTTIN"	/* background tty read attempted */
    ,"SIGTTOU"	/* background tty write attempted */
    ,"SIGVTALRM"	/* virtual timer expired */
    ,"SIGPROF"	/* profiling timer expired */
    ,"SIGXCPU"	/* exceeded cpu limit */
    ,"SIGXFSZ"	/* exceeded file size limit */
    ,"SIGWAITING"	/* process's lwps are blocked */
    ,"SIGLWP"	/* special signal used by thread library */
    ,"SIGFREEZE"	/* special signal used by CPR */
    ,"SIGTHAW"	/* special signal used by CPR */
    ,"SIGCANCEL"	/* thread cancellation signal used by libthread */
    ,"_SIGRTMIN"	/* first (highest-priority) realtime signal */
    ,"_SIGRT1"
    ,"_SiGRT2"
    ,"_SIGRT3"
    ,"_SIGRT4"
    ,"_SIGRT5"
    ,"_SIGRT6"
    ,"_SIGRTMAX"	/* last (lowest-priority) realtime signal */
    };
#endif

/*
 * -h- internal_debug_signal_handler
 *     Actual system handler for a "debugged" signal
 */

extern "C" {
    
static void internal_debug_signal_handler(int signal_number,
    siginfo_t *signal_description, void */*other_info*/)
    {
    FILE    *debug = debug_streams[signal_number];
    const char *signal_name = signal_names[signal_number];
    const char *error_name;
    const char *source_name;

    /*
     * Notify of top level error info
     */
    
    if (signal_description->si_errno == 0)
        {
        error_name = "NOT Generated";
        }
    else
        {
        char szError[1024]; 
        error_name = strerror_r(signal_description->si_errno, szError, 1024);
        }

    if (error_name == (char *) NULL)
        {
        fprintf(debug, "System Error number %d not defined\n",
            signal_description->si_errno);
        fflush(debug);
        return;
        }

    fprintf(debug,"Signal %s was caught with error %s\n",
        signal_name, error_name);
    fflush(debug);

    /*
     * Beakout signal dependent info
     */

    /* handle user generated signals */

    source_name = "NOT SET";

    IFMASK(SI_USER);

#ifndef LINUX_TARGET
    IFMASK(SI_LWP);
#endif

    IFMASK(SI_QUEUE);
    IFMASK(SI_TIMER);
    IFMASK(SI_ASYNCIO);
    IFMASK(SI_MESGQ);

    fprintf(debug, 
        "Signal %s was generated by user %d from pid %d source %s\n",
            signal_name, (signed int)signal_description->si_uid,
                (signed int)signal_description->si_pid,
                    source_name); 
    fflush(debug); 

    /* Other signals (TBD) */
    /* Add your favorite signal as needed! */

    /*
     * After all debug is done, call user's handler
     */

    (*user_signal_handlers[signal_number])(signal_number);

    return;

    }
           } /*end extern "C"*/
/*
 * -h- setup_signal_debug
 *     Apply "debugging" to a signal
 */

int setup_signal_debug(int signal_number, FILE *debug_channel, 
    void (*user_signal_handler)(int user_signal_number) )
    {
    struct sigaction signal_action;
 

    /*
     * Register the user's signal handler
     */

    if (signal_number > MAX_SIGNALS)
        {
        fprintf(debug_channel, "Signal %d not defined\n", signal_number);
         fflush(debug_channel);
        return -1;
        }

    user_signal_handlers[signal_number] = user_signal_handler;
    debug_streams[signal_number] = debug_channel;
    
    /*
     * Save the current signal environment for the signal
     */

    sigaction(signal_number, (struct sigaction *) NULL, &signal_action);

    /*
     * Register the debug signal handler as the system handler
     */

    signal_action.sa_flags |= SA_SIGINFO;

    signal_action.sa_handler = NULL;

    signal_action.sa_sigaction = &internal_debug_signal_handler;

    sigaction(signal_number, &signal_action, (struct sigaction *) NULL);

    return 0;

    }
    
