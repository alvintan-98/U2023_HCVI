#include <cmos_curi_platform.h>

#if (defined(WIN32) || defined(_WINDOWS))
#define CMOS_WIN_PLATFORM
#else
#define CMOS_UNIX_PLATFORM
#include <stdlib.h>
#include <pthread.h>
#endif

#include "cmos_utils_osMutex.h"

#ifdef CMOS_WIN_PLATFORM
// #define CMOS_MUTEX_UTIL_API __declspec(dllexport)
#define CMOS_MUTEX_UTIL_API
#endif

#include "cmos_utils_mutex.h"


using namespace cmos::utilities;

int mutexCtrl::m_uniqueCounter = 0;


mutexCtrl::mutexCtrl() {
	m_locked = false;
	m_osMutex = new osMutex();
	if (m_osMutex == NULL) {
		throw -1;
	}

#ifdef CMOS_UNIX_PLATFORM

	pthread_mutexattr_init(&(m_osMutex->m_attr)); 
	m_haveMutex = ( pthread_mutex_init(&m_osMutex->m_Mutex, &m_osMutex->m_attr) ? false : true);
#endif
#ifdef CMOS_WIN_PLATFORM

	char buf[256];
	sprintf(buf, "INTERNAL_CURI_MUTEX_CTRL_%d", m_uniqueCounter);
	m_uniqueCounter++;
	m_haveMutex = ((m_osMutex->m_Mutex = CreateMutex(NULL, FALSE, buf)) != NULL);
#endif
}

mutexCtrl::mutexCtrl(const std::string& mutexName) {
	m_locked = false;
	m_osMutex = new osMutex();
	if (m_osMutex == NULL) {
		throw -1;
	}

#ifdef CMOS_UNIX_PLATFORM

	pthread_mutexattr_init(&(m_osMutex->m_attr)); 
	m_haveMutex = ( pthread_mutex_init(&m_osMutex->m_Mutex, &m_osMutex->m_attr) ? false : true);
#endif
#ifdef CMOS_WIN_PLATFORM

	m_haveMutex = ((m_osMutex->m_Mutex = CreateMutex(NULL, FALSE, mutexName.c_str())) != NULL);
#endif
}

mutexCtrl::~mutexCtrl()
{
	if (m_osMutex != NULL) {
#ifdef CMOS_WIN_PLATFORM
		if (m_osMutex->m_Mutex != 0) CloseHandle(m_osMutex->m_Mutex);
#else
		pthread_mutex_destroy(&m_osMutex->m_Mutex);
#endif
		delete m_osMutex;
		m_osMutex = NULL;
	}
}


void mutexCtrl::access(void) 
{
#ifdef CMOS_WIN_PLATFORM
	WaitForSingleObject(m_osMutex->m_Mutex, INFINITE);
#else
	pthread_mutex_lock(&m_osMutex->m_Mutex);
#endif
	m_locked = true;
}

void mutexCtrl::release(void)
{
	m_locked = false; 
#ifdef CMOS_WIN_PLATFORM
	ReleaseMutex(m_osMutex->m_Mutex); 
#else
	pthread_mutex_unlock(&m_osMutex->m_Mutex);
#endif
}

