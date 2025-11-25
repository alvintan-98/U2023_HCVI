/*************************************************************************\    
* (c) Copyright 2002-2011 LTX-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of LTX-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "CapContext.h" // Assure can build standalone.
#include "cosmlib/thread_support/Mutex.h"
#include <sstream>
#include <iomanip>


using namespace LTXC;
using Cosmos::CapContext;

namespace {
	//! template to delete context memory map
	template<typename MemoryMap> void deleteMemoryMap(MemoryMap &memoryMap) {
		typedef typename MemoryMap::iterator MMiter;
		const MMiter cxtEnd(memoryMap.end());
		for (MMiter itr(memoryMap.begin()); itr != cxtEnd; ++itr) 
			itr->second->destroy();
		memoryMap.clear();
	}

	Cosmos::Mutex _myMutex;
	unsigned int  shareId(0);
	unsigned int  contextId(0);

	unsigned int newShareId() {
		Cosmos::Mutex::Lock lock(_myMutex);
		return ++shareId;
	}
}

unsigned int CapContext::allocUid()
{
	Cosmos::Mutex::Lock lock(_myMutex);
	return ++contextId;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
CapContext::CapContext(CapContext *parent): 
	_uid(allocUid()),
	_sharedContext(parent ? parent->_sharedContext.get() : new SharedContext()),
	_creationThread(pthread_self()),
	_ownerThread(_creationThread), 
	_activeThread(_creationThread),
    _transactionId(0),
    _parentWorker(0),
	_mode(0)
{
	_activeThread = 0;			// Context is created, clear active thread reference.
}

CapContext::~CapContext()
{
	updateGlobalDelay(); // Update delay and clear table prior to driver de-reference.
	_dlyDrvs.clear();
	_driverMap.clear(); // Assure drivers clear before shared references. 
	_sharedContext = 0; // Then clear our shared reference.
	// Finally all the misc cleanup occurs.
}

//-----------------------------------------------------------------------------
void CapContext::openActiveSession()
{
	pthread_t curThread(pthread_self());

	Mutex::Lock lockit(_myMutex); // Lock after getInfo to avoid possible deadlock.
	if (_activeThread == 0) {
		if ((_ownerThread != 0) && (curThread != _ownerThread)) {
			if (curThread != _creationThread) { // Allow creation thread thru for a transfer ownership command
				std::stringstream sstr;                //   if not it will be caught in the closeActiveSession.
				sstr <<"Creation threadId#"<<std::hex<<_creationThread;
				if (_ownerThread != _creationThread) sstr << ", owner threadId#"<<_ownerThread;
				sstr << ", open threadId#"<<curThread<<std::dec;
				COSMOS_THROW(Cosmos::RuntimeError, ("CAP::"+getAreaName()+": Multi-thread CapArea access detected"), sstr.str());
			}
		}
		_activeThread = curThread;
	}
	else if (_activeThread != curThread) { // Allow recursion within same thread, but always block others.
		std::stringstream sstr;
		sstr << "Active threadId#"<<std::hex<<_activeThread<< ", open threadId#"<<curThread<<std::dec;
		COSMOS_THROW(Cosmos::RuntimeError, ("CAP::"+getAreaName()+": Multi-thread CapArea access detected"), sstr.str());
	}
	_activeCount.inc();
	++_transactionId;
}

void CapContext::closeActiveSession()
{
	pthread_t curThread(pthread_self());
	// TesterBus::HwThreadInfo &curThread
	//    (TesterBus::TesterBusIf().getHwThreadInfo((TesterBus::ThreadTag::Codes)
	//       (TesterBus::ThreadTag::Ita + TesterBus::ThreadTag::Close)));

	Cosmos::Mutex::Lock lockit(_myMutex); // Lock after getInfo to avoid possible deadlock.
	if (_activeThread != curThread) {
		// This error type should not be possible.  If this happens there is a SW issue.
		//  The entry into this condition should be stopped in the open condition so that 
		//   the only way this can be created is if the CapContext open/close ActiveSession 
		//   is not properly exception protected, so that all opens are guaranteed to be closed. 
		//  That is the main thing this is check looking for.
		std::stringstream sstr;
		if (_activeThread != 0) sstr <<"Active threadId#"<<std::hex<<_activeThread;
		else                    sstr <<"CapArea not active";
		sstr << ", closing threadId#"<<curThread<<std::dec;
		COSMOS_THROW(Cosmos::RuntimeError, ("CAP::"+getAreaName()+": Mis-matched CapArea close detected"), sstr.str());
	}
	if (_activeCount.dec()) _activeThread = 0;

	// This test is to check that the creation thread does not try to access 
	//  the CapArea unless the context ownership is properly transfered. 
	//  The creator access is not blocked in the session open because it needs
	//  to be able to make the tranfer transaction which requires an OpenSession.
	if ((_ownerThread != 0) && (_ownerThread != curThread)) {
		std::stringstream sstr;
		sstr << "Creation threadId#"<<std::hex<<_creationThread;
		if (_ownerThread != _creationThread) sstr << ", owner threadId#"<<_ownerThread;
		sstr << ", closing threadId#"<<curThread<<std::dec;
		COSMOS_THROW(Cosmos::RuntimeError, ("CAP::"+getAreaName()+": Multi-thread CapArea access detected"), sstr.str());
	}
}

void CapContext::enableAlternateThreadAccess(bool enableFlg)
{
	pthread_t curThread(pthread_self());
	// TesterBus::HwThreadInfo &curThread
	//    (TesterBus::TesterBusIf().getHwThreadInfo((TesterBus::ThreadTag::Codes)
	//       (TesterBus::ThreadTag::Ita + TesterBus::ThreadTag::Access)));

	Cosmos::Mutex::Lock lockit(_myMutex); // Lock after getInfo to avoid possible deadlock.
	if ((curThread != _creationThread) && (_ownerThread != 0) && (_ownerThread != curThread)) {
		std::stringstream sstr;
		sstr << "Creation threadId#"<<std::hex<<_creationThread;
		if (_ownerThread != _creationThread) sstr<<", owner threadId#"<<_ownerThread;
		sstr << ", usage threadId#"<<curThread<<std::dec;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 ("CAP::"+getAreaName()+": CapArea threadAccess control only allowed from creation or owner Thread"), 
					 sstr.str());
	}
	if (enableFlg)          _ownerThread = 0;
	else if (!_ownerThread) _ownerThread = curThread; // This locks ownership to current thread.
	else                    _ownerThread = _creationThread;
}

//-----------------------------------------------------------------------------
std::string CapContext::getAreaName() const
{ 
	return _routeLocation.getPath();}

//-----------------------------------------------------------------------------
int CapContext::getReadMode() const 
{   // Return ReadMode piece of mode value.
	return _mode & ReadModeMASK;
}

const char *CapContext::readModeName(int mode)
{ 
	switch(mode & ReadModeMASK) {
	case ReadModeANY:    return "ANY";
	case ReadModeAND:    return "AND";
	case ReadModeOR:     return "OR";
	case ReadModeBITAND: return "BitAND";
	case ReadModeBITOR:  return "BitOR";
	case ReadModeMIN:    return "MIN";
	case ReadModeMAX:    return "MAX";
	case ReadModeADD:    return "ADD";
	default: return "Unknown";
	}
}

//-----------------------------------------------------------------------------
void CapContext::updateGlobalDelay()
{
	for(unsigned int i(0); i < _dlyDrvs.size(); ++i) {
		Cosmos::CapDriver *drv(_dlyDrvs[i]);
		if (drv) drv->updateGlobalDelay();
	}
}

//-----------------------------------------------------------------------------
void CapContext::setDriver(Cosmos::CapFactory *fac, Cosmos::CapDriver *driver)
{
	if (!driver) removeDriver(fac);
	else {
		_driverMap.insert(fac,driver);
		if (driver->supportsGlobalDelay())
			_dlyDrvs.push_back(driver);
	}
}

Cosmos::CapDriver *CapContext::getDriver(Cosmos::CapFactory *fac) const
{
	return _driverMap.find(fac);
}

void CapContext::removeDriver(Cosmos::CapFactory *fac)
{
	Cosmos::CapDriver *drv(_driverMap.find(fac));
 	if (drv) { // Assure we clear from the dlyDvr list.
		for(unsigned int i(0); i < _dlyDrvs.size(); ++i)
			if (_dlyDrvs[i] == drv) _dlyDrvs[i] = 0;
	}
	_driverMap.erase(fac);
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
// SystemDebug analysis methods:
int CapContext::getShrCxtRefCount() const {
	return _sharedContext->getRefCount();
}

Cosmos::long64 CapContext::getShrCxtId() const {
	return ((long)_sharedContext.get());
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
CapContext::SharedContext::SharedContext():
	_uid(newShareId())
{
}

CapContext::SharedContext::~SharedContext()
{
	if (!_factoryMemoryMap.empty()) deleteMemoryMap<FactoryMemoryMap>(_factoryMemoryMap);
	if (!_namedMemoryMap.empty())   deleteMemoryMap<NamedMemoryMap>  (_namedMemoryMap);
}

//-----------------------------------------------------------------------------
