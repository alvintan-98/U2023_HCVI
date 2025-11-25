/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "SemaphoreHelper.h"
using namespace LTXC::ExtItf;
/** @cond */
namespace {
    SemaphoreHelper NullSemaphoreHelper;
}
/** @endcond */
SemaphoreHelper::SemaphoreHelper(Semaphore &sem) : _lock(sem)
                                                 , _valid(!sem.isNull()) {
}

SemaphoreHelper::~SemaphoreHelper() {}

SemaphoreHelper SemaphoreHelper::getNullSemaphoreHelper() { return NullSemaphoreHelper; }
