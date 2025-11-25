#ifndef _CMOS_CURI_MUTEX_HEADER_INCLUDED_


#if (defined(WIN32) || defined(_WINDOWS))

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

#define CURI_MUTEX pthread_mutex_t
#define CURI_SEMAPHORE sem_t

#endif


class CMOS_CURI_API mutexCtrl {
private:
	static int m_uniqueCounter;
	bool m_haveMutex;
	bool m_locked;

public: 
#if (defined(WIN32) || defined(_WINDOWS))
	HANDLE          m_Mutex;
	mutexCtrl() {
		m_locked = false;
#if 0
		char buf[256];
		sprintf(buf, "INTERNAL_CURI_MUTEX_CTRL_%d", m_uniqueCounter);
		m_uniqueCounter++;
		m_haveMutex = ((m_Mutex = CreateMutex(NULL, FALSE, buf)) != NULL);
#else
        m_haveMutex = ((m_Mutex = CreateMutex(NULL, FALSE, NULL)) != NULL);
#endif
	}

	mutexCtrl(const std::string& mutexName) {
		m_locked = false;
		m_haveMutex = ((m_Mutex = CreateMutex(NULL, FALSE, mutexName.c_str())) != NULL);
	}

	virtual ~mutexCtrl() {}
	//	CloseHandle(m_Mutex);
	//}

	inline void access(void) {
		WaitForSingleObject(m_Mutex, INFINITE);
		m_locked = true;
	}
	inline void release(void) {  m_locked = false; ReleaseMutex(m_Mutex); }

#else
    pthread_mutexattr_t m_attr;
    pthread_mutex_t m_Mutex;

	mutexCtrl() { 
		m_locked = false; 
		pthread_mutexattr_init(&m_attr); 
		m_haveMutex = ( pthread_mutex_init(&m_Mutex, &m_attr) ? false : true);
	}

	mutexCtrl(const std::string& mutexName) {
		m_locked = false; 
		pthread_mutexattr_init(&m_attr); 
		m_haveMutex = ( pthread_mutex_init(&m_Mutex, &m_attr) ? false : true);
	}

	virtual ~mutexCtrl() {
		pthread_mutex_destroy(&m_Mutex);
	}

	inline void access(void) { pthread_mutex_lock(&m_Mutex); m_locked = true; }
	inline void release(void) { m_locked = false; pthread_mutex_unlock(&m_Mutex); }
#endif

	inline void waitFor(void) { access(); release(); }
	inline bool locked(void) { return m_locked; }
};

class Lock
{
public:
#if 0 
	// This is how it should look, however I am getting lockup blocking that needs to be resolved,
	// so disabling for the moment.

	// Constructor - also takes the lock
	Lock(mutexCtrl& lockMutex) : m_mutex(lockMutex) { m_mutex.access(); }
	// Destructor - releases the lock
	virtual ~Lock() { m_mutex.release(); }
	// Unlock before destruction
	void Unlock(void) { m_mutex.release(); }
	void Relock(void) { m_mutex.access(); }
#else
	// Constructor - also takes the lock
	Lock(mutexCtrl& lockMutex) : m_mutex(lockMutex) {}
	// Destructor - releases the lock
	virtual ~Lock() { }
	// Unlock before destruction
	void Unlock(void) {}
	void Relock(void) {}

#endif
private:
	mutexCtrl& m_mutex;
};

class LockIt // Used internally while fixing above lock
{
public:
	// This is how it should look, however I am getting lockup blocking that needs to be resolved,
	// so disabling for the moment.

	// Constructor - also takes the lock
	LockIt(mutexCtrl& lockMutex) : m_mutex(lockMutex) { m_mutex.access(); }
	// Destructor - releases the lock
	virtual ~LockIt() { m_mutex.release(); }
	// Unlock before destruction
	void Unlock(void) { m_mutex.release(); }
	void Relock(void) { m_mutex.access(); }
private:
	mutexCtrl& m_mutex;
};



		class semaphoreCtrl {
		private:
			bool m_haveSemaphore;
			bool m_semaphoreLocked;
#if (defined(WIN32) || defined(_WINDOWS))
			HANDLE m_semaphore;
#else
			sem_t m_semaphore;
#endif

		public:
			semaphoreCtrl() {
				m_semaphoreLocked = false;
#if (defined(WIN32) || defined(_WINDOWS))
				m_haveSemaphore = ((m_semaphore = CreateSemaphore(NULL, 1, 1, NULL)) != NULL);
#else
				m_haveSemaphore = (sem_init(&m_semaphore, 0, 1) == -1 ? false : true);
#endif
			}

			semaphoreCtrl(bool locked) {
				m_semaphoreLocked = false;
#if (defined(WIN32) || defined(_WINDOWS))
				m_haveSemaphore = ((m_semaphore = CreateSemaphore(NULL, 1, 1, NULL)) != NULL);
				if (locked) access();
#else
				m_haveSemaphore = (sem_init(&m_semaphore, 0, (locked ? 0 : 1)) == -1 ? false : true);
				if (m_haveSemaphore) m_semaphoreLocked = locked;
#endif
			}

			virtual ~semaphoreCtrl() {
#if (defined(WIN32) || defined(_WINDOWS))
				CloseHandle(m_semaphore);
#else
				if (m_haveSemaphore) sem_destroy(&m_semaphore);
#endif
			}


			bool lockStatus(void) { return m_semaphoreLocked; }
			bool haveSemaphore(void) { return m_haveSemaphore; }

			void access(void) {
//				if (m_semaphoreLocked) return; // Already have it blocked.
#if (defined(WIN32) || defined(_WINDOWS))
				WaitForSingleObject(m_semaphore, INFINITE);
#else
				sem_wait(&m_semaphore);
#endif
				m_semaphoreLocked = true;

			}
			bool access(unsigned long wait_ms) {
//				if (m_semaphoreLocked) return; // Already have it blocked.
#if (defined(WIN32) || defined(_WINDOWS))
				if (!wait_ms) WaitForSingleObject(m_semaphore, INFINITE);
				else {
					DWORD retVal = WaitForSingleObject(m_semaphore, wait_ms);
					if (retVal == WAIT_TIMEOUT) return false;
				}
#else
				if (!wait_ms) sem_wait(&m_semaphore);
				else {
					struct timespec t;
					if (clock_gettime(CLOCK_REALTIME, &t) < 0)	return false; // bad error...
					t.tv_sec += (time_t) wait_ms/1000;
					t.tv_nsec += (long) (wait_ms%1000)*1000000;
					// Take care of overflows.
					t.tv_sec += (t.tv_nsec/1000000000);
					t.tv_nsec %= 1000000000;

					int s = 0;
					while ((s = sem_timedwait(&m_semaphore, &t)) == -1 && errno == EINTR) continue;

					if (s == -1) return false; // dont care why it failed, it failed.
				}
#endif
				m_semaphoreLocked = true;
				return m_semaphoreLocked;

			}


			void release(void) {
				if (m_semaphoreLocked) {
					m_semaphoreLocked = false;
#if (defined(WIN32) || defined(_WINDOWS))
					ReleaseSemaphore(m_semaphore, 1, NULL);
#else
				        sem_post(&m_semaphore);
#endif
				}
			}

			bool waitForAccess(unsigned long time_ms) {
				if (access(time_ms)) {
					release();
				}
				else return false;
				return true;
			}
		};


#define _CMOS_CURI_MUTEX_HEADER_INCLUDED_
#endif // _CMOS_CURI_MUTEX_HEADER_INCLUDED_
