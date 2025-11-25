#include "evxa/MutexSupport.hxx"

pthread_mutex_t evxaMutex = PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP;

EvxaMutex::EvxaMutex(pthread_mutex_t &mutex) : mutex(&mutex)
{
    pthread_mutex_lock(&mutex);
}

EvxaMutex::~EvxaMutex()
{
    pthread_mutex_unlock(mutex);
}

