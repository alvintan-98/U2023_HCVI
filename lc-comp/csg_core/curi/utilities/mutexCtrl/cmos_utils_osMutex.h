#ifndef _CMOS_CURI_OS_MUTEX_UTIL_HEADER_INCLUDED_


namespace cmos {
	namespace utilities {
		
class osMutex {
public:
#ifdef CMOS_WIN_PLATFORM
	HANDLE          m_Mutex;
#else
	pthread_mutexattr_t m_attr;
	pthread_mutex_t m_Mutex;
#endif
public:
	osMutex() {
#ifdef CMOS_WIN_PLATFORM
#else
#endif
	}
};

	}
}



#define _CMOS_CURI_OS_MUTEX_UTIL_HEADER_INCLUDED_
#endif // _CMOS_CURI_OS_MUTEX_UTIL_HEADER_INCLUDED_
