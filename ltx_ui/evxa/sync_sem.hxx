/*******************************************************************************
Sync Sem 
--------

Copyright (C) LTX Corp. 2007-2008 ALL RIGHTS RESERVED

Module : sync_sem.hxx

Purpose:
Process and thread syncrhonization utilities including 
sync_sem_container classes. Implements utility functions for
simplifying use of semaphores and absolute timeouts. Implments interrupt-safe
versions of common semaphore functions.

Tabs: set at 4 places.

History:
    2007.11.26 - Michael Holman
        -Original.
    2008.04.02 - Michael Holman
        -mutex_container - added mutex_container(int kind), trylock spinlock
    2008.06.27 - Michael Holman
        -Add pthread_mutexattr_init to mutex_container::mutex_container(int kind).
*******************************************************************************/
#ifndef SYNC_SEM_HXX
#define SYNC_SEM_HXX
#include <sys/sem.h>
#include <limits.h> // PATH_MAX
#include <errno.h>
#include <mutex>

#if defined (_REENTRANT)
#   include <pthread.h>
#   if defined (__linux) && defined (__USE_XOPEN2K) && !defined (HAVE_PTHREAD_MUTEX_TIMEDLOCK)
#       define HAVE_PTHREAD_MUTEX_TIMEDLOCK 1
#   endif
#endif


/////////////////////////////////////////////////////////////////////////////////
// absolute timeout timespec support
// The following functions take the relative timeout in seconds (double) or
// milliseconds (int) and return an absolute timeout as a struct timespec.
struct timespec absolute_timeout(double timeout_s);
// The following functions are similar to the above except that they modify
// the struct timespec pointed to by the abs_timeout argument if the relative
// timeout specified is greater or equal to zero and return a pointer to the
// argument. Otherwise (if the timeout is less than zero) they do not modify
// the struct and return a NULL pointer. This simplifies use in calling
// functions that acccept struct timespec pointers for absolute timeouts or NULL
// for indefinite (infinite) timeouts.
struct timespec* absolute_timeout(struct timespec* abs_timeout, double timeout_s);

// is_abs_timeout returns true if the current time is past the absolute time
// given in the abs_timeout argument. If the argument is NULL it returns false.
bool is_abs_timeout(const struct timespec *abs_timeout);


#if defined (_REENTRANT) && !defined (HAVE_PTHREAD_MUTEX_TIMEDLOCK)
int pthread_mutex_timedlock(pthread_mutex_t *mutex, const struct timespec *abs_timeout);
#endif


#if defined(__GNU_LIBRARY__) && !defined(_SEM_SEMUN_UNDEFINED)
/* union semun is defined by including <sys/sem.h> */
#elif defined(__linux)
/* according to X/OPEN we have to define it ourselves */
union semun
{
    int val;                  /* value for SETVAL */
    struct semid_ds *buf;     /* buffer for IPC_STAT, IPC_SET */
    unsigned short *array;    /* array for GETALL, SETALL */
                              /* Linux specific part: */
    struct seminfo *__buf;    /* buffer for IPC_INFO */
};
#else
// Solaris et al
union semun
{ 
    int val; 
    struct semid_ds *buf; 
    ushort *array; 
}; 
#endif
 

// sem operations mnemonics
enum
{
    sem_wait_for_zero =  0,
    sem_increment     =  1,
    sem_decrement     = -1
};



////////////////////////////////////////////////////////////////////////////////
// s_semtimedop
//
// Like semtimedop but performing retries if interrupted (errno==EINTR);
// otherwise, the same as regular semtimedop except that if the timespec has
// the tv_sec and tv_nsec members both set to zero the function behaves as if
// the IPC_NOWAIT flag was set in the submuf sem_flg member. If the specified
// time has already expired no operations are performed.
////////////////////////////////////////////////////////////////////////////////
int s_semtimedop(int semid, struct sembuf *sops, unsigned nsops, const struct timespec* abs_timeout);
inline int s_semtimedop(int semid, const struct sembuf *sops, unsigned nsops, const struct timespec* abs_timeout)
{
    return s_semtimedop(semid, const_cast<struct sembuf*>(sops), nsops, abs_timeout);
}

inline int s_semtimedop(int semid, const struct sembuf *sops, unsigned nsops, double timeout)
{
    return s_semtimedop(semid, const_cast<struct sembuf*>(sops), nsops, timeout);
}

////////////////////////////////////////////////////////////////////////////////
// s_semctl
//
// Interrupt-safe versions of semctl.
////////////////////////////////////////////////////////////////////////////////
inline int s_semctl(int semid, int semnum, int cmd);
inline int s_semctl(int semid, int semnum, int cmd, union semun arg);


////////////////////////////////////////////////////////////////////////////////
// make_key
//
// Uses the file path argument path and the project id proj_id to create a
// key using ftok. If the file does not exist, it will be created as an empty
// file if possible; otherwise an error results. Returns a key value or -1 on
// error (note: valid keys may be negative so check explicitly for -1).
// The errno variable will contain the appropriate error code from the underlying
// system call or EINVAL if the path is a NULL pointer or empty string.
// Note: If the file is removed the key value may change on a subsequent call
// even if the path is unchanged.
////////////////////////////////////////////////////////////////////////////////
key_t make_key(const char* path, int proj_id);



////////////////////////////////////////////////////////////////////////////////
// get_sem
//
// Gets an existing semaphore set id. If the semaphore already exists the id is
// returned and the access permissions and number of sems are verified. Returns
// ENOENT if the semaphore does not exist. This function is a wrapper for semget
// that will never create a semaphore set. Use make_sem to create a semaphore set.
// If permissions is <= 0 then the permissions will be set to open (rw-rw-rw-).
// Using the sem_key value IPC_PRIVATE will result in an EINVAL error.
//
// Handles interrupts and retries.
/////////////////////////////////////////////////////////////////////////////////
int get_sem(int sem_key, short permissions = 0, int nsems = 1);



/////////////////////////////////////////////////////////////////////////////////
// make_sem
//
// Creates a semaphore set. If the semaphore does not exist and exclusive is true
// then it is created using the permissions given. If the semaphore exists and
// exclusive is true then EEXIST is returned. If the semaphore does not exist
// and exclusive is false it will be created. If the semaphore exists and
// exclusive is false the id is returned. If the created pointer is not NULL and
// the semaphore was created the bool value pointed to by created is set to true;
// otherwise, it is left unmodified. Note that it does not force the value
// *created to false if the sem is not created in order to preserve any existing
// condition flags. This means, initially the bool pointed to by created should
// be set to false before calling this function. Note that if created exclusive
// is false then it is possible that another process created the sem just after
// this one tried to get the sem w/o CREAT and just before it tried with CREAT.

// If any errors occur the value -1 is returned and errno is set accordingly;
// otherwise, the semaphore id is returned.
//
// Handles interrupts and retries.
//
// If permissions is <= 0 then the permissions will be set to open (rw-rw-rw-).
/////////////////////////////////////////////////////////////////////////////////
int make_sem(int sem_key, short permissions, int nsems, bool exclusive = true, bool* created = NULL);


/////////////////////////////////////////////////////////////////////////////////
// init_sem
//
// Initializes a semaphore set according to the init_array or sem_val argument
// for the respective versions. Simplifies the use of semctl. Handles interrupts
// etc.
/////////////////////////////////////////////////////////////////////////////////
int init_sem(int sem_id, int nsems, unsigned short* init_array);

/////////////////////////////////////////////////////////////////////////////////
// sync_sem operations
/////////////////////////////////////////////////////////////////////////////////
const double sync_sem_timeout = 10.0;
const int    sync_sem_proj_id_master = 0xEB; // master id for enVision process sync
const bool   default_wait_forces_idle = true; // sad - read explanation


/////////////////////////////////////////////////////////////////////////////////
// sync_sem_container
//
// Create a single instance per process. Current usage is to create an instance to
// ensure that no program start is issued until all processes are ready (idle).
// Processes will call the busy() function after receiving a start-of-test
// event and idle() after an end-of-test notification has been received and
// processed. The init() function will create the semaphore if it doesn't already
// exist otherwise it just returns. The wait() function is to be called before
// issuing a start to enVision (e.g. EAL_CLIENT::EAL_test(STS &sts)). The wait()
// function will wait until all processes are idle(). A mutex protected flag
// ensures that each process only increments the semaphore (busy) once per
// busy-idle-wait cycle regardless of how many times the busy() function is
// called within a given process. The idle() function is controlled in a similar
// fashion. This allows the busy() and idle() functions to be used in multiple
// locations within a program as might occur due to loading of libraries. This
// behavior depends on the singleton being non-static as multiple static
// instances are possible within an executable. A non-static single instance is
// declared within this module (cxx) for use in enVision start synchronization;
// there should be no other instances of this class used for that specific
// purpose although other instances can be used for other synchronization tasks.
// The proj_id is used by ftok to create a sem key; only the least significant
// 8-bits are used. However, only one instance should be created per process
// using the proj_id of sync_sem_proj_id_master.
//
// If the environment variable LTX_SYNC_SEM_TIMEOUT is set, it will be converted
// to a double value and used as the semphore timeout bypassing the value used in
// the constructor and subsequent calls to sem_timeout().
//
// The environment variable LTX_TESTER is used to obtain the name of the tester.
// A file will be created named "/tmp/<tester name>.sync" for use by  ftok in
// obtaining a unique semaphore key.
//
// If the environment variable LTX_SYNC_SEM_OVERRIDE is defined, the sync_sem
// mechanism is bypassed by causing the wait function to always return with a
// value of 0 (success) immediately.
/////////////////////////////////////////////////////////////////////////////////
class sync_sem_container
{
    public:
    sync_sem_container(int proj_id, double timeout = sync_sem_timeout);
    sync_sem_container(int proj_id, bool create, double timeout = sync_sem_timeout);
    ~sync_sem_container();

    int     idle();
    int     busy();
    int     wait(double timeout);
    int     wait() { return wait(sem_timeout()); }
    int     clear();
    // init/create take a base name argument for ftok. if name is NULL, the existing
    // name is used if it is set; otherwise, environment variable $LTX_TESTER is used.
    // if name begins with $ it is fetched from the environment.
    // if init is not called explicitly it is called implicitly by other functions and
    // will expect the $LTX_TESTER environment variable to be set.
    int     init(const char* name = NULL);    // explicit init with base name
    int     create(const char* name = NULL);  // create the sem; only one process should/can do this
    int     destroy(); // explicit destroy; normally destroyed by destructor; only creator can destroy; otherwise EPERM
    int     nuke();    // destroy even if not creator (no mutex)
    double  sem_timeout(double s);

    int     sem_id()      const { return _sem_id; }
    key_t   sem_key()     const { return _sem_key; }
    int     proj_id()     const { return _proj_id; }
    bool    is_busy()     const; // uses mutex
    int     peek()        const; // uses mutex
    int     pid()         const; // pid of last process to operate on sem
    int     waiting()     const; // number of processes waiting on sem
    double  sem_timeout() const { return _sem_timeout; }
    const char* path()    const { return _path; }
    bool    is_valid()    const { return (_sem_id >= 0); }
    bool    is_override() const { return _override; }
    bool    override(bool f)    { return (_override = f); }
    bool    is_creator()  const { return _creator; }
    bool    is_path()     const { return (*_path != '\0'); }
    // when true a wait can override the busy state set by its own process (but
    // not that of others). Designed to prevent certain deadlocks in inferior
    // deployments of the sync_sem_container elements. Ideally this would be false.
    bool    wait_forces_idle(bool f) { return (_wait_forces_idle = f); }
    bool    wait_forces_idle() const { return _wait_forces_idle; }
    // low level control
    int     semop(const struct sembuf* sops, unsigned nsops, const struct timespec *abs_timeout);
    int     semctl(int cmd) const; // disallows IPC_RMID (EINVAL)
    int     semctl(int cmd, union semun arg);
    // check does and immediate verify that sem is still there w/o retries etc.
    // may set creator status to false
    int     check() const;

    private:
    int     _create();
    int     _destroy();
    // these are not really const but mutables allow it for implicit init/re-init;
    // they are const in the sense that they don't affect the semaphore
    int     _init() const;
    int     sem_base_name(const char* name) const; // used to set the name used for ftok (/tmp/<base name>.sync)
    int     make_sem_key() const;

    // note mutable variables allow implicit init and re-init (recovery) even with
    // const functions
    mutable int   _sem_id;
    mutable key_t _sem_key;
    mutable bool  _creator;
    mutable char  _path[PATH_MAX];
    mutable std::mutex guardMutex;
    bool    _busy_flag;
    int     _proj_id;
    int     _override;
    bool    _wait_forces_idle;
    double  _sem_timeout;
    double  _mutex_timeout; // currently unused
};

// declaration referenceing the singleton instance
extern sync_sem_container master_sync;


// interrupt-safe versions of semctl
inline int s_semctl(int semid, int semnum, int cmd)
{
    int rc;
    while ((rc = semctl(semid, semnum, cmd)) < 0 && errno == EINTR) {}
    return rc;
}

inline int s_semctl(int semid, int semnum, int cmd, union semun arg)
{
    int rc;
    while ((rc = semctl(semid, semnum, cmd, arg)) < 0 && errno == EINTR) {}
    return rc;
}

#endif // SYNC_SEM_HXX
