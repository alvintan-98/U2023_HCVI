#ifndef  _CSC_MUTEX_LOCKER_H_

#include <pthread.h>

namespace CSC {

class MutexLocker
{
public:
	MutexLocker(pthread_mutex_t& mutex)
	  : m_mutex(mutex) {
		::pthread_mutex_lock(&m_mutex);
	}
	~MutexLocker() {
		::pthread_mutex_unlock(&m_mutex);
	}
																				
private:
	MutexLocker(const MutexLocker& source);
	MutexLocker& operator=(const MutexLocker& source);
																				
	pthread_mutex_t& m_mutex;
};

} // namespace CSC

#define   _CSC_MUTEX_LOCKER_H_
#endif // _CSC_MUTEX_LOCKER_H_
