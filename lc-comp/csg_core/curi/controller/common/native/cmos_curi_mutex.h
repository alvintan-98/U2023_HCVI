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

#endif

#include <iostream>
#ifndef DEBUG_ENTRY_EXIT
#define DEBUG_ENTRY_EXIT    false
#endif
#ifndef DEBUG_DEFAULT_SHOW
#define DEBUG_DEFAULT_SHOW  false
#endif

namespace curi {
namespace utilities {

class CMOS_CURI_API CmutexCtrl {
private:
    bool m_haveMutex;
    bool m_locked;
#if (CURI_WINDOWS_LOCK)
    HANDLE          m_Mutex;
#else
    pthread_mutexattr_t m_attr;
    pthread_mutex_t m_Mutex;
#endif
    std::string m_id;
    bool m_showThis;

public:
    CmutexCtrl() : m_id("") {
        if (DEBUG_ENTRY_EXIT) std::cerr << "Create unnamed mutex" << std::endl;
        m_showThis = DEBUG_DEFAULT_SHOW;
        m_locked = false;
#if (CURI_WINDOWS_LOCK)
        m_haveMutex = ((m_Mutex = CreateMutex(NULL, FALSE, NULL)) != NULL);
#else
        pthread_mutexattr_init(&m_attr);
        m_haveMutex = (pthread_mutex_init(&m_Mutex, &m_attr) ? false : true);
#endif
    }

    CmutexCtrl(const std::string& mutexName) : m_id(mutexName) {
        if (DEBUG_ENTRY_EXIT) std::cerr << "Create named mutex: " << mutexName << std::endl;
        m_showThis = DEBUG_DEFAULT_SHOW;
        m_locked = false; 
#if (CURI_WINDOWS_LOCK)
        m_haveMutex = ((m_Mutex = CreateMutex(NULL, FALSE, mutexName.c_str())) != NULL);
#else
        pthread_mutexattr_init(&m_attr);
        m_haveMutex = (pthread_mutex_init(&m_Mutex, &m_attr) ? false : true);
#endif
    }

    virtual ~CmutexCtrl() {
#if (CURI_WINDOWS_LOCK)
        if (m_haveMutex) CloseHandle(m_Mutex);
#else
        if (m_haveMutex) pthread_mutex_destroy(&m_Mutex);
#endif
        if (DEBUG_ENTRY_EXIT) std::cerr << "Destroyed mutex: " << m_id << std::endl;
    }

    inline void access(void) {
        if (DEBUG_ENTRY_EXIT && m_showThis) std::cerr << "Accessing mutex: " << m_id << std::endl;
#if (CURI_WINDOWS_LOCK)
        if (m_haveMutex) WaitForSingleObject(m_Mutex, INFINITE);
#else
        if (m_haveMutex) pthread_mutex_lock(&m_Mutex);
#endif
        m_locked = true;
        if (DEBUG_ENTRY_EXIT && m_showThis) std::cerr << "    Accessed mutex: " << m_id << std::endl;
    }

    inline void release(void) {
        if (DEBUG_ENTRY_EXIT && m_showThis) std::cerr << "Releasing mutex: " << m_id << std::endl;
        m_locked = false;
#if (CURI_WINDOWS_LOCK)
        if (m_haveMutex) ReleaseMutex(m_Mutex);
#else
        if (m_haveMutex) pthread_mutex_unlock(&m_Mutex);
#endif
        if (DEBUG_ENTRY_EXIT && m_showThis) std::cerr << "Released mutex: " << m_id << std::endl;
    }

    bool showThis(bool b) { m_showThis = b; return m_showThis; }
    bool showThis(void) { return m_showThis; }
    inline bool access(CURI_ULONG wait_ms) { access(); return true; } // no timer logic on mutex, so call blocking access();
    inline void waitFor(void) { access(); release(); }
    inline bool locked(void) { return m_locked; }
    inline bool lockStatus(void) { return m_locked; }

    inline const std::string& id(const std::string& s, bool b = true) { m_id = s; m_showThis = b; return m_id; }
    inline const std::string& id(void) const { return m_id; }
};

class CsemaphoreCtrl {
private:
    bool m_haveSemaphore;
    bool m_semaphoreLocked;
#if (CURI_WINDOWS_LOCK)
    HANDLE m_semaphore;
#else
    sem_t m_semaphore;
#endif
    std::string m_id;
    bool m_showThis;

public:
    CsemaphoreCtrl() : m_id("") {
        if (DEBUG_ENTRY_EXIT) std::cerr << "Create unnamed semaphore" << std::endl;
        m_showThis = DEBUG_DEFAULT_SHOW;
        m_semaphoreLocked = false;
#if (CURI_WINDOWS_LOCK)
        m_haveSemaphore = ((m_semaphore = CreateSemaphore(NULL, 1, 1, NULL)) != NULL);
#else
        m_haveSemaphore = (sem_init(&m_semaphore, 0, 1) == -1 ? false : true);
#endif
    }

    CsemaphoreCtrl(bool locked) : m_id("") {
        if (DEBUG_ENTRY_EXIT) std::cerr << "Create unnamed semaphore" << std::endl;
        m_showThis = DEBUG_DEFAULT_SHOW;
        m_semaphoreLocked = false;
#if (CURI_WINDOWS_LOCK)
        m_haveSemaphore = ((m_semaphore = CreateSemaphore(NULL, 1, 1, NULL)) != NULL);
        if (locked) access();
#else
        m_haveSemaphore = (sem_init(&m_semaphore, 0, (locked ? 0 : 1)) == -1 ? false : true);
        if (m_haveSemaphore) m_semaphoreLocked = locked;
#endif
    }

    CsemaphoreCtrl(const std::string& semName) : m_id(semName) {
        if (DEBUG_ENTRY_EXIT) std::cerr << "Create named semaphore: " << semName << std::endl;
        m_showThis = DEBUG_DEFAULT_SHOW;
        m_semaphoreLocked = false;
#if (CURI_WINDOWS_LOCK)
        m_haveSemaphore = ((m_semaphore = CreateSemaphore(NULL, 1, 1, NULL)) != NULL);
#else
        m_haveSemaphore = (sem_init(&m_semaphore, 0, 1) == -1 ? false : true);
#endif
    }

    CsemaphoreCtrl(bool locked, const std::string& semName) : m_id(semName) {
        if (DEBUG_ENTRY_EXIT) std::cerr << "Create named semaphore: " << semName << std::endl;
        m_showThis = DEBUG_DEFAULT_SHOW;
        m_semaphoreLocked = false;
#if (CURI_WINDOWS_LOCK)
        m_haveSemaphore = ((m_semaphore = CreateSemaphore(NULL, 1, 1, NULL)) != NULL);
        if (locked) access();
#else
        m_haveSemaphore = (sem_init(&m_semaphore, 0, (locked ? 0 : 1)) == -1 ? false : true);
        if (m_haveSemaphore) m_semaphoreLocked = locked;
#endif
    }

    virtual ~CsemaphoreCtrl() {
#if (CURI_WINDOWS_LOCK)
        if (m_haveSemaphore) CloseHandle(m_semaphore);
#else
        if (m_haveSemaphore) sem_destroy(&m_semaphore);
#endif
        if (DEBUG_ENTRY_EXIT) std::cerr << "Destroyed semaphore: " << m_id << std::endl;
    }

    inline const std::string& id(const std::string& s, bool b = true) { m_id = s; m_showThis = b; return m_id; }
    inline const std::string& id(void) const { return m_id; }

    bool lockStatus(void) { return m_semaphoreLocked; }
    bool haveSemaphore(void) { return m_haveSemaphore; }
    bool showThis(bool b) { m_showThis = b; return m_showThis; }
    bool showThis(void) { return m_showThis; }

    void access(void) {
        if (DEBUG_ENTRY_EXIT && m_showThis) std::cerr << "        Accessing semaphore: " << m_id << std::endl;
#if (CURI_WINDOWS_LOCK)
        WaitForSingleObject(m_semaphore, INFINITE);
#else
        sem_wait(&m_semaphore);
#endif
        m_semaphoreLocked = true;
        if (DEBUG_ENTRY_EXIT && m_showThis) std::cerr << "        Accessed semaphore: " << m_id << std::endl;

    }
    bool access(CURI_ULONG wait_ms) {
        if (!wait_ms) {access(); return m_semaphoreLocked; }
        if (DEBUG_ENTRY_EXIT && m_showThis) std::cerr << "        Timed Accessing semaphore: " << m_id << std::endl;
#if (CURI_WINDOWS_LOCK)
        DWORD retVal = WaitForSingleObject(m_semaphore, wait_ms);
        if (retVal == WAIT_TIMEOUT) return false;
#else
        struct timespec t;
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
        m_semaphoreLocked = true;
        return m_semaphoreLocked;
        if (DEBUG_ENTRY_EXIT && m_showThis) std::cerr << "        Timed Accessed semaphore: " << m_id << std::endl;

    }


    void release(void) {
        if (DEBUG_ENTRY_EXIT && m_showThis) std::cerr << "        Releasing semaphore: " << m_id << std::endl;
        if (m_semaphoreLocked) {
            m_semaphoreLocked = false;
#if (CURI_WINDOWS_LOCK)
            ReleaseSemaphore(m_semaphore, 1, NULL);
#else
            sem_post(&m_semaphore);
#endif
            if (DEBUG_ENTRY_EXIT && m_showThis) std::cerr << "        Released semaphore: " << m_id << std::endl;
        }
    }

// convert this to trywait()

    bool waitForAccess(CURI_ULONG time_ms) {
        if (access(time_ms)) {
            release();
        } else return false;
        return true;
    }

};

template<typename T>
class EntryLock {
private:
    T& m_access;
    bool m_myLock;
    std::string m_info;

    EntryLock();
public:
    EntryLock(T& accessCtrl, CURI_ULONG wait_ms = 10, bool needLock = true, const std::string& info = "") : m_access(accessCtrl) {
        m_info = info;
        if (DEBUG_ENTRY_EXIT && m_access.showThis()) std::cerr << "Enter Entry Lock, " << info << ": " << (needLock ? "with lock, " : "without lock, ") << m_access.id() << std::endl;
        if (needLock) m_myLock = accessCtrl.access(wait_ms);
        else m_myLock = false;
    }

    virtual ~EntryLock() {
        release();
        if (DEBUG_ENTRY_EXIT && m_access.showThis()) std::cerr << "Exit Entry Lock, " << m_info << ": " << m_access.id() << std::endl;
    }

    void release(void) {
        if (DEBUG_ENTRY_EXIT && m_access.showThis()) std::cerr << "    Release Entry Lock, " << m_info << ": " << (m_myLock ? "with lock " : "without lock, ") << m_access.id() << std::endl;
        if (m_myLock && m_access.lockStatus()) {
            m_access.release();
            m_myLock = false;
        }
        if (DEBUG_ENTRY_EXIT && m_access.showThis()) std::cerr << "    Release Entry Lock, released, " << m_info << ": " << m_access.id() << std::endl;
    }

    bool locked(void) {
        return m_myLock;
    }

    bool keyStatus(void) {
        return m_access.lockStatus();
    }
};
};
};

typedef curi::utilities::CmutexCtrl mutexCtrl; // for compatibilty
typedef curi::utilities::CsemaphoreCtrl semaphoreCtrl; // for compatibilty
typedef curi::utilities::EntryLock<curi::utilities::CmutexCtrl> LockIt;
typedef curi::utilities::EntryLock<curi::utilities::CsemaphoreCtrl> CSemLock;

#endif // _CMOS_CURI_MUTEX_HEADER_INCLUDED_
