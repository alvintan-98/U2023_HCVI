#pragma once

#include <pthread.h>

class EvxaMutex
{
public:
    EvxaMutex(pthread_mutex_t &mutex);
    ~EvxaMutex();

private:
    pthread_mutex_t *mutex;
};

extern pthread_mutex_t evxaMutex;

