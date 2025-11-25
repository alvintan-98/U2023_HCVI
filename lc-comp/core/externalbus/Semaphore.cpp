/*************************************************************************\
* (c) Copyright 2018 Ltx-Credence Inc, unpublished work.                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
#include "Semaphore.h"
#include "utils/Utilities.h"
#include <boost/interprocess/sync/named_recursive_mutex.hpp>
#include <iostream>
using namespace LTXC::ExtItf;
using namespace boost;
/** @cond */
#undef DEBUG_SEMAPHORE
namespace {
#ifdef DEBUG_SEMAPHORE
    bool _debugSemaphore(true);
#else
    bool _debugSemaphore(false);
#endif

    const std::string _suffix(".extbus");
    Semaphore nullSemaphore;

    std::string getSemaphoreName(const std::string &deviceName) {
        std::string semaphoreName(deviceName);
        semaphoreName += ".";
        semaphoreName += utilities::getUserName();
        semaphoreName += _suffix;
        return semaphoreName;
    }
}
/** @endcond */
Semaphore::Semaphore() : _name("")
                       , _internalSemaphore()
                       , _isNull(true) {}

Semaphore::Semaphore(const std::string & devName) : _name(getSemaphoreName(devName))
                                                  , _internalSemaphore(new boost::interprocess::named_recursive_mutex(interprocess::open_or_create, getSemaphoreName(devName).c_str()))
                                                  , _isNull(false) {
}

Semaphore::~Semaphore() {
}

Semaphore::Lock::Lock(Semaphore &semaphore) : _semaphore(semaphore) {
    if (!semaphore.isNull())_semaphore._internalSemaphore->lock();
    if (_debugSemaphore) std::cout<<utilities::getTimeStamp()<<":Unison semaphore locked"<<std::endl;
}

Semaphore::Lock::~Lock() {
    if (_debugSemaphore) std::cout<<utilities::getTimeStamp()<<":Unison semaphore about to unlock"<<std::endl;
    if (!_semaphore.isNull()) _semaphore._internalSemaphore->unlock();
}

Semaphore &Semaphore::getNullSemaphore() { return nullSemaphore; }
