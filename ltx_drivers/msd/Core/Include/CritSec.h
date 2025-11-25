/*
 * Copyright (c) 1999-2004 Ed Dean
 * All Rights Reserved
 *
 * This software has been provided as part of an overall software project
 * to StepTech Inc. of Hopkington Mass and LTX of Westwood Mass through a software license.
 *
 * This copyright may not be removed or altered in any way.
 */

#ifndef __CritSec_h__
#define __CritSec_h__

#include "ClassUtilsDLL.h"

#include <pthread.h>
#include <semaphore.h>
#include <string>

#define CRITICAL_SECTION pthread_mutex_t

class ClassUtilsExport CriticalSection 
{
 public:

     CriticalSection();
     ~CriticalSection();

     void Enter(void) const;
     void Leave(void) const;
 private:

     void Init();

     signed int             m_curThreadID;
     signed int             m_enterCount;

     CRITICAL_SECTION m_criticalSection;
     CRITICAL_SECTION m_master;

};

#endif

