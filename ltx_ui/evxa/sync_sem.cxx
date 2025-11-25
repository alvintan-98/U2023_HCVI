#ifdef __sun
#   ifndef __EXTENSIONS__
#   define __EXTENSIONS__  // get fchmod
#   endif
#else
#   ifndef __USE_BSD
#   define __USE_BSD       // get fchmod
#   endif
#endif
#include <iostream>
#include <sys/types.h>
#include <sys/stat.h>   // permission codes, fchmod
#include <sys/ipc.h>
#include <unistd.h>     // open,access,close etc.
#include <fcntl.h>      // open flags
#include <time.h>       // clock_gettime, nanosleep
#include <math.h>       // floor
#include <assert.h>

#include "sync_sem.hxx"

#include <cstdlib>
#include <cstdio>
using namespace std;


#ifndef elem_count
#define elem_count(a) sizeof(a)/sizeof(a[0])
#endif


#if !defined (CDBG_INTRO)
#    define CDBG_INTRO cerr << __FILE__ << ":" << __LINE__ << " - "
#endif
#if !defined (DBG)
#if defined (OLD_DEBUG)
//    DBG executes statement within () when DEBUG is defined; NDBG is opposite
#    define DBG(tokens)            tokens
#    define DBG_OUT(tokens)        CDBG_INTRO << tokens << '\n'
#    define NDBG(tokens)
//    DBG_VAL prints out the value of the variable; ex: xyz=21
#    define DBG_VAL(var)         CDBG_INTRO #var "=" << (var) << '\n'
#else
#    define DBG(tokens)
#    define DBG_OUT(tokens)
#    define NDBG(tokens)            tokens
#    define DBG_VAL(var)
#endif // OLD_DEBUG
#endif // DBG


const short sem_permissions  = S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH; // 0666 rw-rw-rw- octal file permissions
const short permissions_mask = S_IRWXU | S_IRWXG | S_IRWXO; // 0777 rwxrwxrwx octal file permissions
const int  sleeptime_nsec   = 25000000; // 25ms

inline void sleep_a_little()
{
    struct timespec sleeptime;
    sleeptime.tv_sec  = 0;
    sleeptime.tv_nsec = sleeptime_nsec;
    nanosleep(&sleeptime, NULL);
}

// interrupt-safe versions of some common functions
inline int s_access(const char *pathname, int mode)
{
    int rc;
    while ((rc = access(pathname, mode)) < 0 && errno == EINTR);
    return rc;
}

inline int s_open(const char *pathname, int flags, mode_t mode)
{
    int rc;
    while ((rc = open(pathname, flags, mode)) < 0 && errno == EINTR);
    return rc;
}

inline int s_close(int fd)
{
    int rc;
    while ((rc = close(fd)) < 0 && errno == EINTR);
    return rc;
}

inline int s_unlink(const char *path)
{
    int rc;
    while ((rc = unlink(path)) < 0 && errno == EINTR);
    return rc;
}

inline int s_semget(key_t key, int nsems, int semflg)
{
    int rc;
    while ((rc = semget(key, nsems, semflg)) < 0 && errno == EINTR);
    return rc;
}

inline int s_fchmod(int fildes, mode_t mode)
{
    int rc;
    while ((rc = fchmod(fildes, mode)) < 0 && errno == EINTR);
    return rc;
}


#if defined (_REENTRANT) && !defined (HAVE_PTHREAD_MUTEX_TIMEDLOCK)
/////////////////////////////////////////////////////////////////////////////////
// pthread_mutex_timedlock
// Implementation of pthread_mutex_timedlock (timed pthread_mutex_lock) for
// systems that lack the function in the standard POSIX threads library.
/////////////////////////////////////////////////////////////////////////////////
int pthread_mutex_timedlock(pthread_mutex_t *mutex, const struct timespec *abs_timeout)
{
    if (!abs_timeout)
    {   return pthread_mutex_lock(mutex);
    }
    struct timespec sleeptime;
    sleeptime.tv_sec = 0;
    sleeptime.tv_nsec = sleeptime_nsec;
    const int min_attempts = 10;
    if (abs_timeout->tv_sec == 0 && abs_timeout->tv_nsec < (sleeptime.tv_nsec * min_attempts))
    {    sleeptime.tv_nsec = abs_timeout->tv_nsec / min_attempts;
    }
    int rc;
    while ((rc = pthread_mutex_trylock(mutex)) == EBUSY)
    {
        if (is_abs_timeout(abs_timeout))
        {
            return ETIMEDOUT;
        }
        nanosleep(&sleeptime, NULL);
    }
    return rc;
}
#endif // !HAVE_PTHREAD_MUTEX_TIMEDLOCK



//#define HAVE_EFFECTIVE_SEMTIMEDOP
// Solaris 8 and Linux 2.4 kernel both bave ineffective timeout in semtimedop
#if defined (HAVE_EFFECTIVE_SEMTIMEDOP)
int s_semtimedop(int semid, struct sembuf *sops, unsigned nsops, const struct timespec* abs_timeout)
{
    int rc;
    while ((rc = semtimedop(semid, sops, nsops, abs_timeout)) && errno == EINTR);
    return rc;
}
#else
int s_semtimedop(int semid, struct sembuf *sops, unsigned nsops, const struct timespec* abs_timeout)
{
    int rc;
    if (!abs_timeout)
    {   while ((rc = semop(semid, sops, nsops)) < 0 && errno == EINTR)
        return rc;
    }
    // do a timed version
    struct sembuf local_sops = *sops;
    local_sops.sem_flg |= IPC_NOWAIT; // local copy uses NO_WAIT to avoid blocking
    struct timespec sleeptime;
    sleeptime.tv_sec  = 0;
    sleeptime.tv_nsec = sleeptime_nsec;
    for (;;)
    {
        // check for a timeout, and if none, sleep some & try again
        // note the timeout check is first since the design is that if the
        // absolute timeout expires before the function is called no semop is done.
        if (is_abs_timeout(abs_timeout))
        {   rc = -1;
            errno = EAGAIN;
            break;
        }
        // do the op & if no error, or if error is not EAGAIN or EINTR quit the loop
        if ((rc = semop(semid, &local_sops, nsops)) == 0) { break; }
        // quit if original flags specified NO WAIT or timeout was 0
        if (errno == EAGAIN)
        {   if (sops->sem_flg & IPC_NOWAIT ||
               (abs_timeout->tv_sec == 0 && abs_timeout->tv_nsec == 0))
            {   break;
            }
        }
        else if (errno != EINTR) { break; }
        nanosleep(&sleeptime, NULL);
    }


    return rc;
}
#endif // !HAVE_EFFECTIVE_SEMTIMEDOP



/////////////////////////////////////////////////////////////////////////////////
// relative timeout to absolute timeout timespec support
/////////////////////////////////////////////////////////////////////////////////

struct timespec absolute_timeout(double timeout_s)
{
    struct timespec abs_timeout;
    clock_gettime(CLOCK_REALTIME, &abs_timeout);
    if (timeout_s < 0.0) { timeout_s = 0.0; }
    double whole_secs = floor(timeout_s);
    abs_timeout.tv_sec  += static_cast<time_t>(whole_secs);
    abs_timeout.tv_nsec += static_cast<int>((timeout_s - whole_secs)*1000000000); // MAGIC!! ns
    return abs_timeout;
}
// return NULL if timeout < 0
struct timespec* absolute_timeout(struct timespec* abs_timeout, double timeout_s)
{
    if (timeout_s < 0.0) { return NULL; }
    *abs_timeout = absolute_timeout(timeout_s);
    return abs_timeout;
}

// is_abs_timeout returns true if the current time is past the absolute time
// given in the abs_timeout argument. If the argument is NULL it returns false.
bool is_abs_timeout(const struct timespec *abs_timeout)
{
    if (!abs_timeout) { return false; }
    struct timespec timenow;
    clock_gettime(CLOCK_REALTIME, &timenow);
    if (timenow.tv_sec >  abs_timeout->tv_sec ||
       (timenow.tv_sec == abs_timeout->tv_sec && timenow.tv_nsec > abs_timeout->tv_nsec))
    {   return true;
    }
    return false;
}



// facilitate simple check to ensure that address is on the stack
// when placed in static space it will get an early value for the sp
struct approx_stack_start
{
    approx_stack_start()
    {   char sp_top;
        stack_start = &sp_top;
    }
	const void* stack_start;
};

static approx_stack_start approx_stack_start_instance;

////////////////////////////////////////////////////////////////////////////////
// make_key
//
// Uses the file path argument path and the project id proj_id to create a
// semaphore key using ftok. If the file does not exist, it will be created as
// an empty file if possible; otherwise an error results. Returns a key value or
// -1 on error (note: valid keys may be negative so check explicitly for -1).
// The errno variable will contain the appropriate error code from the underlying
// system call or EINVAL if the path is a NULL pointer or empty string.
////////////////////////////////////////////////////////////////////////////////
key_t make_key(const char* path, int proj_id)
{
    const char* err_intro = "make_key: ";
    if (!path || *path == '\0')
    {
        errno = EINVAL;
        cerr << err_intro << "Null file path\n";
        return -1;
    }
    const int    access_mode = F_OK;
    const int    open_mode   = O_CREAT | O_WRONLY;
    const mode_t open_perms  = S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH;
    DBG_VAL(path);
    DBG_VAL(proj_id);
    if (s_access(path, access_mode) < 0)
    {
        // ENOENT  - A component of the path file_name does not exist, or the path is an empty string.
        if (errno != ENOENT)
        {   cerr << err_intro << "access(\"" << path << "\", " << access_mode << "): errno = " << errno << endl;
            return -1;
        }
        int fd = s_open(path, open_mode, open_perms);
        if (fd >= 0) { s_fchmod(fd, open_perms); } // override umask
        if (fd < 0 || s_close(fd) < 0)
        {   cerr << err_intro << "Could not create file \"" << path << "\": errno = " << errno << endl;
            return -1;
        }
    }
    // file/path exists - create the semaphore key
    key_t sem_key = ftok(path, proj_id);
    DBG_VAL(sem_key);
    if (sem_key == -1)
    {
        // possible ftok errors are those of stat:
        // ENOENT  - A component of the path file_name does not exist, or the path is an empty string.
        // ENOTDIR - A component of the path is not a directory.
        // ELOOP   - Too many symbolic links encountered while traversing the path.
        // EFAULT  - Bad address.
        // EACCES  - Permission denied.
        // ENOMEM  - Out of memory (i.e. kernel memory).
        // ENAMETOOLONG - File name too long.
        cerr << err_intro << "ftok(\"" << path << "\", " << proj_id << "): errno = " << errno << endl;
        return -1;
    }
    DBG_VAL(sem_key);
    return sem_key;
}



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
int get_sem(int sem_key, short permissions, int nsems)
{
    // don't create a sem
    if (sem_key == IPC_PRIVATE)
    {   errno = EINVAL;
        return -1;
    }
    permissions &= permissions_mask; // only allow permission; no creation flags
    if (permissions <= 0) { permissions = sem_permissions; }

    int sem_id = s_semget(sem_key, nsems, permissions);
    DBG_VAL(sem_id);
    if (sem_id < 0)
    {
        DBG(cerr << "get_sem: semget(0x" << hex << sem_key << dec << ", " << nsems << ", " << permissions << "): errno = " << errno << endl);
    }
    return sem_id;
}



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
int make_sem(int sem_key, short permissions, int nsems, bool exclusive, bool* created)
{
    int sem_id = -1;
    permissions &= permissions_mask; // only allow permission; no creation flags
    if (permissions <= 0) { permissions = sem_permissions; }
    // if !exclusive then initially try without IPC_CREAT
    int flags = permissions;
    if (exclusive) { flags |= (IPC_CREAT | IPC_EXCL); }

    for (;;)
    {
        sem_id = s_semget(sem_key, nsems, flags);
        DBG_VAL(sem_id);
        if (sem_id >= 0) { break; }
        if (errno == ENOENT && !(flags & IPC_CREAT) && sem_key != IPC_PRIVATE)
        {   // doesn't exist so create it
            flags |= IPC_CREAT;
            continue;
        }
        DBG(cerr << "make_sem: semget(0x" << hex << sem_key << dec << ", " << nsems << ", " << oct << flags << dec << "): errno = " << errno << endl);
        return -1;
    }
    if (flags & IPC_CREAT)
    {
        if (created) { *created = true; }
    }
    return sem_id;
}



/////////////////////////////////////////////////////////////////////////////////
// init_sem
//
// Initializes a semaphore set according to the init_array or sem_val argument
// for the respective versions. Simplifies the use of semctl. Handles interrupts
// etc.
/////////////////////////////////////////////////////////////////////////////////
int init_sem(int sem_id, int nsems, unsigned short* init_array)
{
    const char* err_intro = "init_sem: ";
    // this eliminates any SEM_UNDO lists and wakes all waiting processes
    union semun arg;
    int rc = 0;
    if (init_array)
    {   arg.array = init_array; 
        rc = s_semctl(sem_id, nsems, SETALL, arg); // nsems ignored with SETALL (should be an array length param)
        if (rc < 0)
        {   cerr << err_intro << "semctl(" << sem_id << ", 0, SETALL, arg): errno = " << errno << endl;
        }
    }
    else
    {   rc = -1;
        errno = EINVAL;
        cerr << err_intro << "semctl(" << sem_id << ", 0, SETALL, <NULL pointer>): errno = " << errno << endl;
    }
    return rc;
}


/////////////////////////////////////////////////////////////////////////////////
// sync_sem operations
/////////////////////////////////////////////////////////////////////////////////


// Semaphore initialization
// Note: struct sembuf { unsigned short, short, short }
const int sync_sem_nsems = 1;
const unsigned short sync_sem_semnum = 0;
// sem is initialized to 0
static unsigned short sync_sem_init_array[sync_sem_nsems] = { 0 };

// idle (end-of-test) sem ops - w/o IPC_NOWAIT it would block if sem value was 0
static struct sembuf sops_idle[] =
{
    { sync_sem_semnum, sem_decrement, IPC_NOWAIT }
};
const unsigned nsops_idle = elem_count(sops_idle);

// busy (start-of-test) sem ops - always returns immediately
static struct sembuf sops_busy[] =
{
    { sync_sem_semnum, sem_increment, SEM_UNDO }
};
const unsigned nsops_busy = elem_count(sops_busy);

// wait for all processes to acknowledge idle (ready) sem ops
// this blocks until the semaphore is zero
static struct sembuf sops_wait[] =
{
    { sync_sem_semnum, sem_wait_for_zero, 0 },
};
const unsigned nsops_wait = elem_count(sops_wait);



/////////////////////////////////////////////////////////////////////////////////
// sync_sem_container
//
// Don't mess with this code unless you really know what you are doing. There are
// things that seem redundant that are not. The _init() routine may be called in
// unexpected places because the semaphore key and id can change and things like
// destroy must verify being the creator have before taking action.
// There are a number of functions that are const which obviously affect the
// internal state of the class. This is allowed because the affected variables
// are mutable and is done to allow certain public functions to be declared const
// which do not affect the semaphore itself.
/////////////////////////////////////////////////////////////////////////////////


sync_sem_container::sync_sem_container(int proj_id, double timeout)
    : _sem_id(-1), _sem_key(-1), _creator(false), _busy_flag(false),
      _proj_id(proj_id), _override(false), _wait_forces_idle(default_wait_forces_idle)
{ 
    *_path = '\0';
    sem_timeout(timeout);
    // allow a method of disabling the sync sem mechanism
    if (getenv("LTX_SYNC_SEM_OVERRIDE"))
    {
        _override = true;
        cerr << "sync_sem_container - override\n";
    }
}


sync_sem_container::~sync_sem_container()
{
    // yes it really is checking _creator twice; check() may affect the flag
    // but won't set it true if it was false so the first test is for efficiency
    // and the second is for an updated verification that we are indeed still
    // the creator; yes that fact can change if multiple processes are being killed
    // and created and doing sem init and cleanup asynchronously
    if (_creator && check() >= 0 && _creator)
    {
        _destroy();
    }
}


int sync_sem_container::init(const char* name)
{
    // set up the absolute timeout (before mutex in case there is a delay there)
    struct timespec abs_timeout;
    struct timespec* pabs_timeout = absolute_timeout(&abs_timeout, sem_timeout());

    lock_guard<mutex> lock(guardMutex);

    if (sem_base_name(name) < 0) { return -1; }

    for (;;)
    {
        if (_init() < 0)
        {
            if (errno != ENOENT || is_abs_timeout(pabs_timeout)) { return -1; }
            sleep_a_little();
        }
        else { break; }
    }
    return _sem_id;
}


int sync_sem_container::create(const char* name)
{
    // set up the absolute timeout (before mutex in case there is a delay there)
    struct timespec abs_timeout;
    struct timespec* pabs_timeout = absolute_timeout(&abs_timeout, sem_timeout());

    lock_guard<mutex> lock(guardMutex);

    if (sem_base_name(name) < 0) { return -1; }

    for (;;)
    {
        if (_create() >= 0) { break; }
        // keep trying if it was not created (ENOENT)
        if ((errno != ENOENT) || is_abs_timeout(pabs_timeout)) { return -1; }
        sleep_a_little();
    }
    return _sem_id;
}


int sync_sem_container::destroy()
{
    lock_guard<mutex> lock(guardMutex);

    int rc = check();
    if (rc >= 0)
    {
        if (!_creator)
        {   errno = EPERM;
            return -1;
        }
        rc = _destroy();
    }
    return rc;
}


int sync_sem_container::nuke()
{
    // a brute force function - no mutex
    // use _init() rather than check() because check only verifies sem created by this instance
    int rc = _init();
    if (rc > 0) { rc = _destroy(); }
    return rc;
}


int sync_sem_container::sem_base_name(const char* name) const
{
    if (is_path()) { return 0; }
    if (!name || *name == '\0')
    {   name = "$LTX_TESTER";
    }
    if (*name == '$')
    {
        const char* env_val = getenv(++name);
        if (!env_val || *env_val == '\0')
        {   errno  = EINVAL;
            cerr << "sync_sem_container::sem_base_name: Cannot get environment variable $" << name << "\n";
            return -1;
        }
        name = env_val;
    }
    int n = snprintf(_path, PATH_MAX, "/opt/ltx/testers/%s/ports/%s.utl_sync", name,name);   
    if (n < 0 || n >= PATH_MAX)
    {   errno  = EINVAL;
        cerr << "sync_sem_container::sem_base_name: Invalid name (too long)\n";
        return -1;
    }
    return 0;
}


int sync_sem_container::make_sem_key() const
{
    if (!is_path() && sem_base_name(NULL) < 0) { return -1; }
    key_t old_key = _sem_key;
    // key can change if file (path) is deleted and gets a new inode
    _sem_key = make_key(path(), _proj_id);
    if (old_key != -1 && old_key != _sem_key)
    {   // the previous sem is gone, we are no longer the creator and the old
        // sem id is no longer valid
        _creator = false;
        _sem_id = -1;
    }
    if (_sem_key == -1)
    {   return -1;
    }
    return 0;
}


int sync_sem_container::_create()
{
    _busy_flag = false;
    if (make_sem_key() < 0) { return -1; }

    if (_sem_id < 0)
    {   // if sem already exists, returns EEXIST
        _sem_id = make_sem(_sem_key, sem_permissions, sync_sem_nsems, true);
        if (_sem_id >= 0)
        {   _creator = true;
            int rc = init_sem(_sem_id, sync_sem_nsems, sync_sem_init_array);
            if (rc < 0) { return -1; }
        }
    }
    return _sem_id;
}


// this calls make_sem_key which will actually create the key file if it does
// not exist. That's not exactly passive if this is not a creator instance but
// it allows ftok to succeed since it needs a real file; that, in turn, allows
// for a valid key to be generated in case something happened to the key file
// but the sem is actually still there
int sync_sem_container::_init() const
{
    if (make_sem_key() < 0) { return -1; }
    int old_id = _sem_id;
    _sem_id = get_sem(_sem_key, sem_permissions, sync_sem_nsems);
    if (old_id != -1 && old_id != _sem_id)
    {   // the previous sem is gone, we are no longer the creator and the old
        // sem id is no longer valid
        _creator = false;
    }
    return _sem_id;
}


// this is like _init() as far as the verification goes, but it will not
// create the path or make the key file
int sync_sem_container::check() const
{
    // check if the previous sem is gone & we are no longer the creator
    // first a quick check to get an appropriate error code
    int _errno = 0;
    if (s_semctl(_sem_id, 0, GETVAL) < 0)
    {   _errno = errno;
    }
    key_t old_key = _sem_key;
    _sem_key = ftok(path(), _proj_id);
    if (old_key != -1 && old_key != _sem_key)
    {   _creator = false;
        _sem_id = -1;
        if (_errno) { errno = _errno; }
        return -1;
    }
    int old_id = _sem_id;
    _sem_id = get_sem(_sem_key, sem_permissions, sync_sem_nsems);
    if (old_id != -1 && old_id != _sem_id)
    {   _creator = false;
        if (_errno) { errno = _errno; }
        return -1;
    }
    return _sem_id;
}


int sync_sem_container::_destroy()
{
    int rc = 0;
    if (_sem_id > 0)
    {
        rc = s_semctl(_sem_id, 0, IPC_RMID); // remove the semaphore
        if (is_path()) { s_unlink(_path); }
        _busy_flag = false;
        _creator = false;
        _sem_id = -1;
        _sem_key = -1;
    }
    return rc;
}


int sync_sem_container::idle()
{
    if (_override) { return 0; }

    // set up the absolute timeout
    struct timespec abs_timeout;
    struct timespec* pabs_timeout = absolute_timeout(&abs_timeout, sem_timeout());

    lock_guard<mutex> lock(guardMutex);

    if (!_busy_flag) { return 0; } // don't dec flag more than once per process

    int rc = semop(sops_idle, nsops_idle, pabs_timeout);
    if (rc == 0) { _busy_flag = false; }
    return rc;
}


int sync_sem_container::busy()
{
    if (_override) { return 0; }

    // set up the absolute timeout (before mutex in case there is a delay there)
    struct timespec abs_timeout;
    struct timespec* pabs_timeout = absolute_timeout(&abs_timeout, sem_timeout());

    lock_guard<mutex> lock(guardMutex);

    if (_busy_flag) { return 0; } // don't inc flag more than once per process

    int rc = semop(sops_busy, nsops_busy, pabs_timeout);
    if (rc == 0) { _busy_flag = true; }
    return rc;
}


int sync_sem_container::wait(double timeout)
{
    if (_override) { return 0; }

    // set up the absolute timeout (before mutex in case there is a delay there)
    struct timespec abs_timeout;
    struct timespec* pabs_timeout = absolute_timeout(&abs_timeout, timeout);

    lock_guard<mutex> lock(guardMutex);

    if (_busy_flag && _wait_forces_idle)
    {   // this process has set the busy state so we will set it to idle but this is
        // actually a kludge until we move the wait out of eal_client and into evtc!!!
        // I do not like this but I'm doing this because processes can deadlock themselves
        // at least for the timeout period without doing this or moving the wait to evtc
        // or eal_server (which would then need to be multithreaded). - msh
        if (semop(sops_idle, nsops_idle, pabs_timeout) == 0) { _busy_flag = false; }
    }
    int rc = semop(sops_wait, nsops_wait, pabs_timeout);
    return rc;
}


double sync_sem_container::sem_timeout(double timeout)
{
    const char* timeout_str = getenv("LTX_SYNC_SEM_TIMEOUT");
    if (timeout_str) { timeout = atof(timeout_str); }
    return (_sem_timeout = timeout);
}


bool sync_sem_container::is_busy() const
{
    lock_guard<mutex> lock(guardMutex);

    return _busy_flag;
}


int sync_sem_container::peek() const
{
    lock_guard<mutex> lock(guardMutex);

    int val = semctl(GETVAL);
    if (val < 0)
    {   cerr << "sync_sem_container::peek: semctl(" << _sem_id << ", 0, GETVAL): errno = " << errno << endl;
    }
    return val;
}


int sync_sem_container::pid() const
{
    int val = semctl(GETPID);
    if (val < 0)
    {   cerr << "sync_sem_container::pid: semctl(" << _sem_id << ", 0, GETPID): errno = " << errno << endl;
    }
    return val;
}


int sync_sem_container::waiting() const
{
    int val = semctl(GETZCNT);
    if (val < 0)
    {   cerr << "sync_sem_container::waiting: semctl(" << _sem_id << ", 0, GETZCNT): errno = " << errno << endl;
    }
    return val;
}


int sync_sem_container::clear()
{
    // no mutex on this part -- just clear semaphore
    union semun arg;
    arg.val = 0; 
    int rc = semctl(SETVAL, arg);

    // now get the mutex
    lock_guard<mutex> lock(guardMutex);

    if (rc < 0)
    {   // cerr << "sync_sem_container::clear: semctl(" << _sem_id << ", 0, SETVAL, arg): errno = " << errno << endl;
    }
    else
    {   _busy_flag = false;
    }
    return rc;
}


int sync_sem_container::semop(const struct sembuf* sops, unsigned nsops, const struct timespec *abs_timeout)
{
    // Retry and re-init if sem set is removed (EIRDM|EINVAL); loops until
    // timeout in that case. Otherwise, with valid sem id, the loop quits
    // on success, any other error or a timeout.
    int _errno = 0;
    for (;;)
    {
        if (_sem_id < 0 && _init() < 0)
        {
            if (errno != ENOENT || is_abs_timeout(abs_timeout)) { break; }
            sleep_a_little();
            continue;
        }

        // returns -1 with errno=EAGAIN if timeout expires
        int rc = s_semtimedop(_sem_id, sops, nsops, abs_timeout);
        if (rc == 0) { return rc; }
        _errno = errno;
        if (errno == EIDRM || errno == EINVAL) { _sem_id = -1; }
        else { break; }
    }
    if (_errno) { errno = _errno; }
    return -1;
}


int sync_sem_container::semctl(int cmd) const
{
    // disallow removal
    if (cmd == IPC_RMID)
    {   errno = EINVAL;
        return -1;
    }
    struct timespec abs_timeout;
    struct timespec* pabs_timeout = absolute_timeout(&abs_timeout, sem_timeout());

    // Retry and re-init if sem set is removed (EIRDM|EINVAL), but only keep
    // trying if it was previously valid
    bool was_valid = is_valid();
    int _errno = 0;
    for (;;)
    {
        if (_sem_id < 0 && _init() < 0)
        {
            if (errno != ENOENT || is_abs_timeout(pabs_timeout) || !was_valid) { break; }
            sleep_a_little();
            continue;
        }
        int val = s_semctl(_sem_id, 0, cmd);
        if (val >= 0) { return val; }
        _errno = errno;
        if (errno == EIDRM || errno == EINVAL) { _sem_id = -1; } // force a re-init
        else { break; }
    }
    if (_errno) { errno = _errno; }
    return -1;
}


int sync_sem_container::semctl(int cmd, union semun arg)
{
    struct timespec abs_timeout;
    struct timespec* pabs_timeout = absolute_timeout(&abs_timeout, sem_timeout());

    // Retry and re-init if sem set is removed (EIRDM|EINVAL), but only keep
    // trying if it was previously valid
    bool was_valid = is_valid();
    int _errno = 0;
    for (;;)
    {
        if (_sem_id < 0 && _init() < 0)
        {
            if (errno != ENOENT || is_abs_timeout(pabs_timeout) || !was_valid) { break; }
            sleep_a_little();
            continue;
        }
        int val = s_semctl(_sem_id, 0, cmd, arg);
        if (val >= 0) { return val; }
        _errno = errno;
        if (errno == EIDRM || errno == EINVAL) { _sem_id = -1; } // force a re-init
        else { break; }
    }
    if (_errno) { errno = _errno; }
    return -1;
}


// the singleton instance of this class used to coordinate enVision processes
sync_sem_container master_sync(sync_sem_proj_id_master);







