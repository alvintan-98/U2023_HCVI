//////////////////////////////////////////////////////////////////////
//             Copyright 2002, LTX Corporation, Westwood, MA
//
// Author: Yufeng Xiong
// thread_common.hxx  --  
// 
//////////////////////////////////////////////////////////////////////
#ifndef THREAD_COMMON_HXX
#define THREAD_COMMON_HXX

#include <stdio.h>
#include <pthread.h>
#include <mutex>
#include <thread_exception.hxx>
#include "include/ltx_std.h"


// To add a new non-BET thread, must add to the following:
//    1) ThreadIndex (thread_index.hxx>
//    2) Thread IDs
//    3) thread_name in "exec/threads/thread_logs.cxx"
//    4) thread_index function in "exec/threads/thread_logs.cxx"
//
// To add a new BET thread:
//    1) Increment MAX_BE_THREADS  (thread_index.hxx)
//    2) Add to thread_name in "exec/threads/thread_logs.cxx"

// SPR112200 -- Shirley moves to thread_index.hxx because AutoProfiler need the
//              thread index stuff, but there should not be thread related in
//              the PHASE_LTX_COM
#include <thread_index.hxx>

// Thread IDs except for BETs, which are handled in ThreadInfo array

extern pthread_t top_tid;           // Main entry point (main() function) thread id - the monitor
extern pthread_t sig_tid;           // Asynchronous signal handler thread id
extern pthread_t exec_tid;          // Runtime execution thread id - a new id per program load
extern pthread_t ppu_tid;           // Partial powerup thread id
extern pthread_t wait_tm_sims_tid;  // For simulator: Spawn a separate thread to wait to tm sims connection

extern pthread_t old_exec_tid;      // Thread id of previous exec thread
extern pthread_t crash_tid;         // Thread that crashed -- will always equal as one of other tids

// Mutexes to mitigate thread contention
extern std::mutex error_handler_mutex;

// Actually declaration is in /vobs/src/primitives/thread_name.cxx, needed for
// StandAlone AutoProfiler.
extern char** thread_name;


// ThreadInfo and associated declarations

typedef struct
{
    pthread_t       tid;
    int             tindex;
    unsigned int   flag;
    FILE            *fp;
} ThreadInfo;

extern ThreadInfo thread_info[NUM_TINDEXS];

typedef enum
{
    THREAD_INIT = 0x000000001      // 1 for init, 0 for reset
} ThreadMask;
    
// BOBG: Future possibility:
//#define top_tid  thread_info[TOP_TINDEX].tid

//these globals are from tc side code ltx_sys/pwrup - proc_args.hxx
extern TEXT sim_tester_name[MAX_PNAME-13];
extern BOOL using_sim; //I'm simulator
extern BOOL cx_tester_flag;
extern BOOL debug_threads;

// Macros and Functions
// Tells if thread is alive
#define thread_alive(tid)  ((tid) != 0 && pthread_kill((tid), 0) == 0)


// Returns index for a thread (indexes start from 0)
int thread_index(pthread_t tid);

// Returns an ASCII name for a thread
inline char *tid_to_name(pthread_t tid)
{
    return thread_name[thread_index(tid)];
}

// Returns an ASCII name for a thread (removes "evtc_")
inline char *tindex_to_short_name(int tindex)
{
    return (thread_name[tindex] + 5);  // + 5 removes "evtc_"
}

// Returns YES if thread index belongs to either 
// a BET thread, the exec thread, or the dlog thread
inline BOOL execution_thread_index(int tindex)
{
    if (tindex < MAX_BE_THREADS || tindex == EXEC_TINDEX)
        return YES;
    else
        return NO;
}

struct pthread_args
{
    boolean Special_debug;
    boolean Special_break;
    boolean debug;
    int     tcid;   //tcid of a session
    int     progno; //progno of this session
};

// Global thread arguments, may be useful to all threads
extern pthread_args* thread_args;


#ifdef __cplusplus
extern "C"
{
#endif

    // Start functions
    void main_thread();
    void *exec_thread(void *);
    void *ppu_thread (void *);
  
    // Generic start and terminate functions 
    void terminate_generic_thread(pthread_t& tid, int tindex);

#ifdef __cplusplus
}
#endif

#ifdef LINUX
inline void *GetStackPointer() {
    volatile int val;  // 32_to_64_porting
    //register void *addr;    // 32_to_64_porting
    void *addr = (void *)&val;  // 32_to_64_porting
    return addr;
}
#else
inline void *GetStackPointer() {
    volatile int val;
    void *ptr = (void *)&val;
    return ptr;
}
#endif

// timer/SIGALRM related funcs

//process file lock, to be called from the synchronous signal handler in case
//the thread crashes while doing I/O
void process_filelock();

// Enum that defines how a thread terminated.  
// Used as return value in terminate_thread() in "terminate_process.cxx".
enum THREAD_TERMINATE_STATE
{
    THREAD_DOES_NOT_EXIST = 0,   // thread does not exist
    THREAD_TERMINATED_NORMAL,    // thread terminated normally
    THREAD_TERMINATED_CRASHED,   // thread crashed
    THREAD_TERMINATED_CANCELED,  // thread is canceled
    THREAD_TERMINATE_ERROR       // thread is already terminated and joined,
                                 //   or it cannot be joined
};
    

//this enum defines how the execution thread is get 'hard reseted'
enum HARD_RESET_TYPE
{
    HR_MSG = 0,  //send a message when the execution thread is idle (e.g. errorTool)
    HR_CANCEL,   //use pthread_cancel when we know it's not idle
    HR_SIGNAL    //use signal when we know pthread_cancel didn't work
};

extern HARD_RESET_TYPE hr_type; //define how hard reset happens, help the cleanup handler


// Thread log utilities
//1. call this function to start the calling thread's log file
void thread_log_start();
//2. call this function to add a timed event to the calling thread's log file
void thread_debug_log_event(const char *format, ...) GCC_PRINTF_ARG_ATTRS(1) ;
void thread_log_event(const char *format, ...) GCC_PRINTF_ARG_ATTRS(1) ;
//3. close the calling thread's log file
void thread_log_close();
//5. log the event and print it out to stdout
void thread_log_print_event(const char *format, ...) GCC_PRINTF_ARG_ATTRS(1);

/**
 * Configure the attributes of the thread from environmental
 * variables.  Values of 0 indicate that it will not be changed
 * from the system default.
 * 
 * LTX_EVTC_{threadclass}_THREAD_STACK_SIZE     Size of the
 * stack
 * 
 * LTX_EVTC_{threadclass}_THREAD_GUARD_SIZE    Size of the guard
 * page
 * 
 * 
 * @param thread_class   Used to select the env variables that
 *                       configure this thread.  Typical values
 *                       are 'MAIN', 'EXEC', 'DLOG', 'BCE'
 *  
 * @param attrPtr  pointer to pthread attributes to configure.
 * pthread_attr_init will be called on this value
 * @param default_stack_size   default size to use if no env var
 *                             is present
 */
void configure_evtc_thread_stack_attr(const char *thread_class, pthread_attr_t *attrPtr, size_t default_size = 16*1024*1024) ;


// *****************************************************************************

class ev_FileLock {
    public:
	ev_FileLock(const char *file_name = NULL, const char *path = NULL, bool setLock = false);
	~ev_FileLock();

	const char *GetLockingProcessUser() const;
	void SetFileName(const char *name);
	void SetFilePath(const char *path);

	bool SetLock(double timeOut = 0.0);
	bool UnsetLock();
    bool IsLocked() { return IsLockedByMe; }
    private:
	std::string FileName;
	std::string Path;
	std::string FullPath;
	std::string LockingProcessUser;
	bool IsLockedByMe;
	bool FilePathValid;

	void UpdateFullPath();
	ev_FileLock(const ev_FileLock &);
	ev_FileLock &operator = (const ev_FileLock &);
};
//
// Local Variables:
// c-file-style: "envision"
// End:
//
#endif
