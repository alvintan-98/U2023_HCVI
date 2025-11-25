#ifdef _USE_LEGACY_LOCK_SYSTEM_
#include <cmos_curi_mutex.h>
#endif

#ifndef _CMOS_CURI_MUTEX_HEADER_INCLUDED_
#define _CMOS_CURI_MUTEX_HEADER_INCLUDED_

#if (defined(WIN32) || defined(_WINDOWS))
#define CURI_WINDOWS_LOCK  1
#define CURI_LINUX_LOCK    0

#define CURI_MUTEX HANDLE
#define CURI_SEMAPHORE HANDLE

#else
// NOTE IF USING semaphoreCtrl from this file in any project, then the rt library
// must be linked into the project (-lrt)

#include <fcntl.h>
#include <sys/types.h>
#include <semaphore.h>
#include <pthread.h>
#include <time.h>
#include <errno.h>

#define CURI_WINDOWS_LOCK  0
#define CURI_LINUX_LOCK    1

#define CURI_MUTEX pthread_mutex_t
#define CURI_SEMAPHORE sem_t

#if (__GNUC__ >= 10)
#include <cstring>
#endif

#endif


namespace curi {
namespace utilities {


template<typename T>
class EntryLock {
private:
    T& m_access;
    bool m_myLock;
    bool m_localLock;

    EntryLock();
public:
    EntryLock(T& accessCtrl, CURI_ULONG wait_ms = 10, bool needLock = true) : m_access(accessCtrl), m_localLock(needLock) {
        if (needLock) m_myLock = accessCtrl.access(wait_ms);
        else m_myLock = false;
    }

    virtual ~EntryLock() {
        release();
    }

    void release(void) {
        if (m_myLock && m_access.lockStatus()) {
            m_myLock = false;
            m_access.release();
        }
    }
/*
    bool locked(void) {
        return m_myLock;
    }
*/
    bool locked(void) {
        if (m_localLock) return m_myLock;
        return m_access.lockStatus();
    }

    bool keyStatus(void) {
        return m_access.lockStatus();
    }
};

class CMOS_CURI_API CmutexCtrl {
private:
    bool m_haveMutex;
#if (CURI_WINDOWS_LOCK)
    HANDLE          m_Mutex;
#else
    pthread_mutex_t m_Mutex;
#endif


#if (CURI_WINDOWS_LOCK)

    void createMutexLock(bool lockState, bool recursive) {
        m_haveMutex = ((m_Mutex = CreateMutex(NULL, FALSE, NULL)) != NULL);
        if (lockState) access();
    }

    void destroyMutexLock(void) {
		if (m_haveMutex) {
			CloseHandle(m_Mutex);
			m_Mutex = NULL;
		}
    }

    #define MUTEX_ACCESS(a) WaitForSingleObject(a, INFINITE)
    #define MUTEX_RELEASE(a) ReleaseMutex(a)


#else

    void createMutexLock(bool lockState, bool recursive) {
        m_haveMutex = false;
    	pthread_mutexattr_t l_attr;
        if (pthread_mutexattr_init(&l_attr) == 0) {
			pthread_mutexattr_settype(&l_attr, (recursive ? PTHREAD_MUTEX_RECURSIVE : PTHREAD_MUTEX_NORMAL));	
            m_haveMutex = (pthread_mutex_init(&m_Mutex, &l_attr) ? false : true);
            if (m_haveMutex && lockState) {
                pthread_mutex_lock(&m_Mutex);
            }
            pthread_mutexattr_destroy(&l_attr);
        }
    }

    void destroyMutexLock(void) {
        if (!m_haveMutex) {
            pthread_mutex_destroy(&m_Mutex);
        }
    }

    #define MUTEX_ACCESS(a) pthread_mutex_lock(&a)
    #define MUTEX_RELEASE(a) pthread_mutex_unlock(&a)

#endif

public:
    CmutexCtrl() { // Default to recursive
        createMutexLock(false, true);
    }

    CmutexCtrl(bool locked, bool recursive = true) {
        createMutexLock(locked, recursive);
    }

    virtual ~CmutexCtrl() {
        destroyMutexLock();
    }

    inline void access(void) {
        if (m_haveMutex) {
            MUTEX_ACCESS(m_Mutex);
        }
    }

    inline void release(void) {
        if (m_haveMutex) {
            MUTEX_RELEASE(m_Mutex);
        }
    }

    inline bool access(CURI_ULONG wait_ms) { access(); return true; } // no timer logic on mutex, so call blocking access();
    inline void waitFor(void) { access(); release(); }
    inline bool lockStatus(void) { return true; }
};

class CsemaphoreCtrl {
private:

#if (CURI_WINDOWS_LOCK)
    HANDLE m_semaphore;
#else
    sem_t m_semaphore;
#endif

    CmutexCtrl m_crit;

    bool m_haveSemaphore;
    bool m_semaphoreLocked;

private: // private lock init/destroy functions

#if (CURI_WINDOWS_LOCK)

    void createSemLock(bool lockState) {
    	size_t semSize = sizeof(HANDLE);
        memset(&m_semaphore, 0, semSize);

        m_semaphoreLocked = false;
        m_haveSemaphore = ((m_semaphore = CreateSemaphore(NULL, 1, 1, NULL)) != NULL);
       if (lockState) access();
    }

    void destroySemLock(void) {
        if (m_haveSemaphore) CloseHandle(m_semaphore);
    }

    #define SEMAPHORE_ACCESS(a) WaitForSingleObject(a, INFINITE)
    #define SEMAPHORE_RELEASE(a) ReleaseSemaphore(a, 1, NULL)


#else

    void createSemLock(bool lockState) {
        size_t semSize = sizeof(sem_t);
        memset(&m_semaphore, 0, semSize);

        m_semaphoreLocked = false;
        m_haveSemaphore = (sem_init(&m_semaphore, 0, (lockState ? 0 : 1)) == -1 ? false : true);
        if (m_haveSemaphore) m_semaphoreLocked = lockState;
    }

    void destroySemLock(void) {
        if (m_haveSemaphore) sem_destroy(&m_semaphore);
    }

    #define SEMAPHORE_ACCESS(a) sem_wait(&a)
    #define SEMAPHORE_RELEASE(a) sem_post(&a)

#endif

public:
	CsemaphoreCtrl() : m_crit(true) {
        createSemLock(false);
		m_crit.release();
    }

	CsemaphoreCtrl(bool locked) : m_crit(true) {
        createSemLock(locked);
		m_crit.release();
    }

    virtual ~CsemaphoreCtrl() {
        EntryLock<CmutexCtrl> el(m_crit, 0);
        destroySemLock();
    }

    bool lockStatus(void) { 
        EntryLock<CmutexCtrl> el(m_crit, 0);
        return m_semaphoreLocked;
    }

    inline bool locked(void) { return lockStatus(); }

    bool haveSemaphore(void) {
        EntryLock<CmutexCtrl> el(m_crit, 0);
        return m_haveSemaphore;
    }

    inline void access(void) { access(0); }

    bool access(CURI_ULONG wait_ms) {
        if (!wait_ms) { 
            if (0 == SEMAPHORE_ACCESS(m_semaphore)) {
                EntryLock<CmutexCtrl> el(m_crit, 0);
                m_semaphoreLocked = true;
                return m_semaphoreLocked;
            }
            return false;
        }

#if (CURI_WINDOWS_LOCK)
        DWORD retVal = WaitForSingleObject(m_semaphore, wait_ms);
        if (retVal == WAIT_TIMEOUT) return false;
#else
        struct timespec t;
	memset(&t, 0, sizeof(struct timespec));
        if (clock_gettime(CLOCK_REALTIME, &t) < 0)	return false; // bad error...
        t.tv_sec += (time_t)wait_ms / 1000;
        t.tv_nsec += (int32_t)(wait_ms % 1000) * 1000000;
        // Take care of overflows.
        t.tv_sec += (t.tv_nsec / 1000000000);
        t.tv_nsec %= 1000000000;

        int s = 0;
        while (((s = sem_timedwait(&m_semaphore, &t)) == -1) && (errno == EINTR)) continue;

        if (s == -1) return false; // dont care why it failed, it failed.
#endif
        EntryLock<CmutexCtrl> el(m_crit, 0);
        m_semaphoreLocked = true;
        return m_semaphoreLocked;
    }

	bool accessIfNoLock(void) {
        EntryLock<CmutexCtrl> el(m_crit, 0);
		if (m_semaphoreLocked) return true;
		return access(0); // m_crit is reentrant
	}



    void release(void) {
        if (m_semaphoreLocked) {
            EntryLock<CmutexCtrl> el(m_crit, 0);
            if (m_semaphoreLocked) {
                SEMAPHORE_RELEASE(m_semaphore);
                m_semaphoreLocked = false;
            }
        }
    }

	bool releaseIfLock(void) {
        EntryLock<CmutexCtrl> el(m_crit, 0);
		if (!m_semaphoreLocked) return true;
		release();
		return true;
	}

	// convert this to trywait()
    bool waitForAccess(CURI_ULONG time_ms) {
        if (access(time_ms)) {
            release();
        } else return false;
        return true;
    }
};
class CboolCtrl { // can be used to quickly replace CsemaphoreCtrl logic with simple boolean operations.
private:

    bool m_bool;
    CmutexCtrl m_crit;

    bool m_haveBool;
    bool m_boolLocked;

private: // private lock init/destroy functions


    void createBoolLock(bool lockState) {
        m_boolLocked = false;
        m_haveBool = true;
        if (lockState) access();
    }

    void destroyBoolLock(void) {
        if (m_haveBool) m_haveBool = false;
    }

public:
	CboolCtrl() : m_crit(true) {
        createBoolLock(false);
		m_crit.release();
    }

	CboolCtrl(bool locked) : m_crit(true) {
        createBoolLock(locked);
		m_crit.release();
    }

    virtual ~CboolCtrl() {
        EntryLock<CmutexCtrl> el(m_crit, 0);
        destroyBoolLock();
    }

    bool lockStatus(void) { 
        EntryLock<CmutexCtrl> el(m_crit, 0);
        return m_boolLocked;
    }

    inline bool locked(void) { return lockStatus(); }

    bool haveBool(void) {
        EntryLock<CmutexCtrl> el(m_crit, 0);
        return m_haveBool;
    }

    inline void access(void) { access(0); }

    bool access(CURI_ULONG wait_ms) {
        EntryLock<CmutexCtrl> el(m_crit, 0);
        if (m_boolLocked) return false;
		m_boolLocked = true;

        return m_boolLocked;
    }

	bool accessIfNoLock(void) {
        EntryLock<CmutexCtrl> el(m_crit, 0);
		m_boolLocked = true;
		return m_boolLocked; // m_crit is reentrant
	}



    void release(void) {
        EntryLock<CmutexCtrl> el(m_crit, 0);
        m_boolLocked = false;
    }

	bool releaseIfLock(void) {
        EntryLock<CmutexCtrl> el(m_crit, 0);
        m_boolLocked = false;
		return true;
	}

	// convert this to trywait()
    bool waitForAccess(CURI_ULONG time_ms) {
        if (access(time_ms)) {
            release();
        } else return false;
        return true;
    }
};

    typedef EntryLock<CmutexCtrl> MutexEntryLock;
    typedef EntryLock<CsemaphoreCtrl> SemEntryLock;

};
};

#endif // _CMOS_CURI_MUTEX_HEADER_INCLUDED_
