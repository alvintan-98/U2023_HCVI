#pragma once

// We really need to do something about unit_test/UnitModifier.h
#undef A
#undef F
#undef V
#undef W
#undef I
#undef sec

#include <boost/interprocess/sync/named_mutex.hpp>
#include <boost/interprocess/sync/scoped_lock.hpp>
#include <string>
#include <iostream>
#include "/vobs/sys/include/BacktraceSupport.h"

class tr_check_shm_sem_c
{
private:
    void ProcessFailedCheck(const char*file, int line);
public: 
    tr_check_shm_sem_c(const char *filename="??", int line_num = 0);
    ~tr_check_shm_sem_c();
};

// A set of macros to check to make sure that you have the semaphore that 
// were expected. These macros are for debug purposes and can be switched 
// in or out on compile time bases.

#ifdef NO_DEBUG_SEM_CHECK 

#define DEBUG_SHM_SEM_CHECK     

#else   /* NO_DEBUG_SEM_CHECK */

#define DEBUG_SHM_SEM_CHECK     tr_check_shm_sem_c DebugCheck(__FILE__,__LINE__)

#endif  /* !NO_DEBUG_SEM_CHECK */

/*
 * Note: boost named_mutex is stored under /dev/shm
 * Filename will be: /dev/shm/sem.unison.<tcid>, for example: /dev/shm/sem.unison.30
 * unisonif automatically removes this mutex before startup and after shutdown
 */

namespace SharedMemory
{
    namespace bipc = boost::interprocess;

    // Removes the /dev/shm/sem.unison.<tcid> mutex file
    // and invalidates the mutex
    void RemoveMutex();

    // True if the shared mutex is locked in this thread
    bool & Locked();

    // Used for the shmem tool
    // If you think you need to call this, reconsider.
    void UnsafelySetProcessLocked();

    struct try_to_lock_type {};
    static const try_to_lock_type try_to_lock = try_to_lock_type();

    // Used for special cases, for example when needing
    // to lock multiple mutexes at once
    class mutex
    {
    public:
        void lock();
        void unlock();
        bool try_lock();
    private:
        void post_lock();
    };

    // Get a named_mutex for shared memory
    mutex & Mutex();

    // like a unique_lock / scoped_lock
    // But uses a per-thread variable to implement a fast recursive lock
    class lock
    {
        typedef bipc::scoped_lock<mutex> lock_type;
    public:
        lock();
        lock(try_to_lock_type);

        // True if this lock is the one holding the mutex lock
        bool owns() const { return _lock.owns(); }

        // True if the mutex is locked in this thread
        // Literally a wrapper around Locked above
        bool locked() const { return Locked(); }

        // Like above, but easily used in an if statement
        operator bool() const
        {
            return Locked();
        }
    private:
        lock_type _lock;
    };

    // Will attempt to unlock and then relock the mutex
    // If we weren't locked when this is constructed,
    // then we won't try to lock afterward
    // Avoid using this if possible!
    class reverse_lock
    {
    public:
        reverse_lock();
        ~reverse_lock();
    private:
        bool _wasLocked;
    };
}