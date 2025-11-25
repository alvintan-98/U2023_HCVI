#include <pthread.h>
#include "Thread.h"
#include "HSMShelper.h"
#include <time.h>
#include <winsock2.h>

Thread::Thread(void * (*start_routine)(void *), void * arg)
{
	if (pthread_create(&m_threadPtr, NULL, start_routine, arg))
	{
		throw ThreadCreateError();
	}
}

Thread::~Thread()
{
}

void Thread::Join()
{
	if (pthread_join(m_threadPtr, NULL))
	{
		throw ThreadJoinError();
	}
}

Mutex::Mutex()
{
	m_mut = PTHREAD_MUTEX_INITIALIZER;
}

void Lock(Mutex* mut)
{
	pthread_mutex_lock(&((*mut).m_mut));
}

void Unlock(Mutex* mut)
{
	pthread_mutex_unlock(&((*mut).m_mut));
}

MutexLocker::MutexLocker(Mutex* mut)
{
	Lock(mut);
	m_mut = mut;
}

MutexLocker::~MutexLocker()
{
	Unlock(m_mut);
}

Cond::Cond()
{
	m_cond  = PTHREAD_COND_INITIALIZER;
}
	
int CondTimeWait(Cond* cond,Mutex* mutex,struct timespec ts)
{
	return pthread_cond_timedwait(&((*cond).m_cond), &((*mutex).m_mut), &ts );
}

void Cond::CondSignal()
{
	pthread_cond_signal(&m_cond);
}

int CondWait(Cond* cond,Mutex* mutex)
{
	return pthread_cond_wait(&((*cond).m_cond), &((*mutex).m_mut));
}

