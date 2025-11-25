#include <pthread.h>
#include "myThread.h"
#include "HSMShelper.h"
#include <time.h>
#include <winsock2.h>

myThread::myThread(void * (*start_routine)(void *), void * arg)
{
	if (pthread_create(&threadPtr, NULL, start_routine, arg))
	{
		throw ThreadCreateError();
	}
}

myThread::~myThread()
{
}

void myThread::myJoin()
{
	if (pthread_join(threadPtr, NULL))
	{
		throw ThreadJoinError();
	}
}

bool myThread::myCondTimeWait(pthread_cond_t *cond,pthread_mutex_t *mutex,int timeMSec,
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
}
