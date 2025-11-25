/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "SharedResourceItem.h" // Assure can build standalone.
#include <sstream>

using namespace LTXC;
using Core::TesterBus::SharedResourceItem;

//--------------------------------------------------------------------------------------------		
SharedResourceItem::SharedResourceItem(int rnum, const Core::InstrumentInfo &info, Core::RegisterBus &bus):
	ResourceItem(rnum, info, bus), _condMutex(__FILE__), _threadID(0), _count(0)
{
}

SharedResourceItem::~SharedResourceItem() {
}
#ifdef fixLater
//--------------------------------------------------------------------------------------------		
/*
** lock()
**
** A OS thread must call lock() before using a shared resource.
** If nobody owns the resource, simply grab it.
** If the current hardware thread is the one owning the resource than increase the lock count.
** Otherwise wait for it to be free.
*/
//--------------------------------------------------------------------------------------------		
void SharedResourceItem::lock() 
{
    int hwThreadID(0);
    {
        // We need a CS lock here since we potentially change members that are critical
        // and used in unlock()
		SapLib::CsLock csLock(_cs);
        hwThreadID = TesterBusIf().getHwId();
        if ( _hwThreadID < 0 ) {
            // Nobody owns the resource so grab it
            _notInUse.reset();   // clear the signaled state so no other thread can grab it.
            _count = 1;
            _hwThreadID = hwThreadID;
            return;
        }
        else if ( hwThreadID == _hwThreadID ) {
            ++_count;
            return;
        }
    }
    // We get here if the hardware thread is different from the one that owns the resource.
    // We wait until the event is in signaled state indicating that nobody uses the resource
    // which might be already the case.

    // waitForEvent() can not be protected by the CS lock because it is waiting for
    // a thread to unlock and unlock() must be protected by the CS lock. 
	int status = SapLib::Event::waitForEvent(_notInUse, _timeout, SapLib::Event::AddAbortEvent);

    // We are done waiting so we can go back inside a CS protected scope.
    {
		SapLib::CsLock csLock(_cs);
        // In case we got a timeout, raise a exception. At least we avoided a dead-lock.
		if ( status == SapLib::Event::WaitEventTimeout ) {
 			std::ostringstream exception;
			exception << "SharedResource::lock() timeout after " << _timeout << "ms. "
                    << "Hardware thread [" << hwThreadID << "] can not use resource " 
                    << getName() << ":slot:" << getSlotId() << ":rsrc:" << getRsrcNum()
					<< " because it is already used by hardware thread [" 
                    << _hwThreadID << "].";
			SAPPHIRE_THROW(SapLib::RuntimeError, exception.str());
		}
		else if ( status == SapLib::Event::AbortWhileWait ) {
			// I think we should treat an abort as an attempt at freeing up a resource that for
			// some reason can not be freed up. So we do an unconditional unlock and then raise
			// an exception to explain what we did.
 			std::ostringstream exception;
			exception << "SharedResource::lock() abort occurred while attempting to access shared resource "
                    << "Hardware thread [" << _hwThreadID << "] was using the resource " 
                    << getName() << ":slot:" << getSlotId() << ":rsrc:" << getRsrcNum()
					<< ". The resource is now free";
			release(-1);
			SAPPHIRE_THROW(SapLib::RuntimeError, exception.str());
		}
		else if ( status != 0 ) {
 			std::ostringstream exception;
			exception << "SharedResource::lock() error occurred while attempting to access shared resource "
                    << "Hardware thread [" << hwThreadID << "] can not use resource " 
                    << getName() << ":slot:" << getSlotId() << ":rsrc:" << getRsrcNum();
			SAPPHIRE_THROW(SapLib::RuntimeError, exception.str());
		}
        // We use an auto-reset event so we know that the event state is non signaled now
        // and that only this thread has been signaled
        // Since we own the resource now, we can update the threadID and count
        _count = 1;
        _hwThreadID = hwThreadID;
    }
}

//--------------------------------------------------------------------------------------------		
/*
** unlock()
**
** Must be called by any OS thread that calls lock() previously when the thread is done
** using a shared resource.
** If the current hardware thread is the one owning the resource than decrease the lock count
** and if no lock remains free the resource.
*/
//--------------------------------------------------------------------------------------------		
void SharedResourceItem::unlock() 
{
    // We need a CS lock here since we potentially change members that are critical
    // and used in lock()
    SapLib::CsLock csLock(_cs);
    int hwThreadID(TesterBusIf().getHwId());
    if ( hwThreadID == _hwThreadID ) {
        --_count;
        if ( _count < 1 ) {
            _hwThreadID = -1;       // set the hardware thread ID to an invalid value
            _count = 0;
            _notInUse.set();    // set the signal state so that other threads can use the resource
        }
    }
}

//--------------------------------------------------------------------------------------------		
/*
** release()
**
** Unlock a shared resource locked by a hardware thread regardless of the lock count.
** The parameter hwThreadID is the ID of the hardware thread we want to unlock. A negative
** value means that we will unlock the shared resource regardless of the hardware thread owning it
*/
//--------------------------------------------------------------------------------------------		
void SharedResourceItem::release(int hwThreadID) 
{
    // We need a CS lock here since we potentially change members that are critical
    // and used in lock(). However if we do we could fall in a dead-lock which is 
    // what we are trying to prevent by providing an unconditional unlock method...
    if ( hwThreadID == _hwThreadID || hwThreadID < 1 ) {
        _count = 0;
        _hwThreadID = -1;
        _notInUse.set(); // set the signaled state so that other threads can use the resource
    }
}
#endif
