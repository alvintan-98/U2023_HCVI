#include <pthread.h>
#include "Thread.h"
#include "HSMShelper.h"
#include <time.h>
#include <winsock2.h>

Thread::Thread(void * (*start_routine)(void *), void * arg)
{
	if (pthread_create(&threadPtr, NULL, start_routine, arg))
	{
		throw ThreadCreateError();
	}
}

Thread::~Thread()
{
}

void Thread::Join()
{
	if (pthread_join(threadPtr, NULL))
	{
		throw ThreadJoinError();
	}
}

/*bool Thread::CondTimeWait(pthread_cond_t *cond,pthread_mutex_t *mutex,int timeMSec,
							  bool& conditionWhile)
{

	*mutex = PTHREAD_MUTEX_INITIALIZER;

	*cond  = PTHREAD_COND_INITIALIZER;


	struct timeval now;
	struct timespec ts;		  
	gettimeofday(&now);	 
			
	ts.tv_sec = now.tv_sec + timeMSec/60;
	ts.tv_nsec = now.tv_usec + timeMSec;
			  
	pthread_mutex_lock(mutex);

		int res = -1;
		while (res != ETIMEDOUT && conditionWhile)	
			res = pthread_cond_timedwait( cond, mutex, &ts );

	pthread_mutex_unlock(mutex);

	return res != ETIMEDOUT;
}*/


Mutex::Mutex()
{
	m_mut = PTHREAD_MUTEX_INITIALIZER;
}

void Mutex::Lock()
{
	pthread_mutex_lock(&m_mut);
}

void Mutex::Lock()
{
	pthread_mutex_unlock(&m_mut);
}

MutexLocker::MutexLocker(Mutex& mut)
{
	mutex.lock();
	m_mut = &mut;
}

MutexLocker::~MutexLocker()
{
	m_mut.unlock();
}

Cond::Cond()
{
	m_cond  = PTHREAD_COND_INITIALIZER;
}
int Cond::CondTimeWait(Mutex& mutex,struct timespec ts)
{
	pthread_cond_timedwait(m_cond, &mutex.m_mut, &ts );

}
void Cond::CondSignal()
{
	pthread_cond_signal(&m_cond);
}

