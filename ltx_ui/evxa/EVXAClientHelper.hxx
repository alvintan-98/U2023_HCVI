#ifndef EVXACLIENTHELPER_HXX
#define EVXACLIENTHELPER_HXX

#include <map>
#include <vector>

#include <semaphore.h>
#include <errno.h>

#include <time.h>

class ProgramControl; // forward declaration.
class ProgramControlSingle; // forward declaration.

class EVXAClientHelper
{
public:
    static bool ILoadedProgram();  
    static void SetLoadedProgram( bool ld_prog, ProgramControl *program = NULL);
    static void StoreLoadedSites(int max_site, std::vector<int> site_arr);
    static void StoreLoadedSitesPerModule(std::vector<int> moduleSiteList, int iModule);
    static void StoreProgramControlSingle(int iModule, ProgramControlSingle* pSingle);
    static void SendLoadedSites(); 
    static void DeleteLoadedSiteArr();
    static int GetModuleForSite(int siteNum);  // returns module number or -1 if not found in any module.

private:
    EVXAClientHelper(); 
    EVXAClientHelper(const EVXAClientHelper&);
    ~EVXAClientHelper();
    const EVXAClientHelper& operator=(const EVXAClientHelper&);

    static bool UpdateLoadedSitesPerModule();
    static int GetNumModules();


    static const int SITES_PER_WORD; // number of sites per word used in vectors.
    static int m_numModules;
    static bool m_loadedProgram; // true if this process did the load.
    static ProgramControl* m_program; // pointer to this procces ProgramControl. Valid if this process did the load.
    static int m_loadedSiteArrSize; // The size of the loaded sites array to be passed to ProgramControl.
    static int * m_loadedSiteArr;  // The loaded sites array to be passed to ProgramControl.
    static std::map<int, std::vector<int> > m_overallLoadedSites; // map of vectors for each module that contain sites for each module.
    static std::map<int, ProgramControlSingle* > m_programControlSingle; // map of ProgramControlSingle pointers..
};


class evxaSemaphoreCtrl {
private:
    bool m_haveSemaphore;
    bool m_semaphoreLocked;
    sem_t m_semaphore;

public:
    evxaSemaphoreCtrl() {
	m_semaphoreLocked = false;
	m_haveSemaphore = (sem_init(&m_semaphore, 0, 1) == -1 ? false : true);
    }

    evxaSemaphoreCtrl(bool locked) {
	m_semaphoreLocked = false;
	m_haveSemaphore = (sem_init(&m_semaphore, 0, (locked ? 0 : 1)) == -1 ? false : true);
	if (m_haveSemaphore) m_semaphoreLocked = locked;
    }

    virtual ~evxaSemaphoreCtrl() {
	if (m_haveSemaphore) sem_destroy(&m_semaphore);
    }


    bool lockStatus(void) { return m_semaphoreLocked; }
    bool haveSemaphore(void) { return m_haveSemaphore; }

    void access(void) {
	//				if (m_semaphoreLocked) return; // Already have it blocked.
	sem_wait(&m_semaphore);
	m_semaphoreLocked = true;

    }
    bool access(unsigned int wait_ms) {
	//				if (m_semaphoreLocked) return; // Already have it blocked.
	if (!wait_ms) sem_wait(&m_semaphore);
	else {
	    struct timespec t;
	    if (clock_gettime(CLOCK_REALTIME, &t) < 0)	return false; // bad error...
	    t.tv_sec += (time_t) wait_ms/1000;
	    t.tv_nsec += (int) (wait_ms%1000)*1000000;
	    // Take care of overflows.
	    t.tv_sec += (t.tv_nsec/1000000000);
	    t.tv_nsec %= 1000000000;

	    int s = 0;
	    while (((s = sem_timedwait(&m_semaphore, &t)) == -1) && (errno == EINTR)) continue;

	    if (s == -1) return false; // dont care why it failed, it failed.
	}
	m_semaphoreLocked = true;
	return m_semaphoreLocked;

    }


    void release(void) {
	if (m_semaphoreLocked) {
	    m_semaphoreLocked = false;
	    sem_post(&m_semaphore);
	}
    }

    bool waitForAccess(unsigned int time_ms) {
	if (access(time_ms)) {
	    release();
	}
	else return false;
	return true;
    }
};

class evxaLockThread {
private:
    evxaSemaphoreCtrl& m_access;
    bool m_myAccess;

    evxaLockThread();
public:
    evxaLockThread(evxaSemaphoreCtrl& accessCtrl, unsigned int wait_ms) : m_access(accessCtrl), m_myAccess(false) {
	m_myAccess = m_access.access(wait_ms);
    }
    ~evxaLockThread() {
	if (m_myAccess && m_access.lockStatus()) m_access.release();
    }

    bool access(void) {
	return m_access.lockStatus();
    }

};

#endif //EVXACLIENTHELPER_HXX

