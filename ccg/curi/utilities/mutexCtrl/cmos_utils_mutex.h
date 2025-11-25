#ifndef _CMOS_CURI_MUTEX_UTIL_HEADER_INCLUDED_


#ifndef CMOS_MUTEX_UTIL_API

#if (defined(WIN32) || defined(_WINDOWS))
// #define CMOS_MUTEX_UTIL_API __declspec(dllimport)
#define CMOS_MUTEX_UTIL_API
#else
#define CMOS_MUTEX_UTIL_API
#endif

#endif

namespace cmos {
	namespace utilities {
		
		class osMutex;

		class CMOS_MUTEX_UTIL_API mutexCtrl {
		private:
			static int m_uniqueCounter;
			bool m_haveMutex;
			bool m_locked;

			osMutex *m_osMutex;

		public: 

			mutexCtrl();
			mutexCtrl(const std::string& mutexName);
			virtual ~mutexCtrl();

			void access(void);
			void release(void);

			inline void waitFor(void) { access(); release();}
			inline bool locked(void) { return m_locked;}
		};

		class CMOS_MUTEX_UTIL_API LockIt {
		public:
			// This is how it should look, however I am getting lockup blocking that needs to be resolved,
			// so disabling for the moment.

			// Constructor - also takes the lock
			LockIt(mutexCtrl& lockMutex) : m_mutex(lockMutex) { m_mutex.access();}
			// Destructor - releases the lock
			virtual ~LockIt() { m_mutex.release();}
			// Unlock before destruction
			inline void Unlock(void) { m_mutex.release();}
			inline void Relock(void) { m_mutex.access();}
		private:
			mutexCtrl& m_mutex;
		};
	}
}



#define _CMOS_CURI_MUTEX_UTIL_HEADER_INCLUDED_
#endif // _CMOS_CURI_MUTEX_UTIL_HEADER_INCLUDED_
