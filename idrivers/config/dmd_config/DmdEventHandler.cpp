/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "DmdEventHandler.h" // Assure can compile standalone.
#include <iomanip>
#include <sys/time.h>
#include <stdexcept>
#include "testerbus/manager/TesterBusIf.h"
using namespace std;
using namespace LTXC;
using namespace Diamond;

//-----------------------------------------------------------------------
// Subclass of the action class
DmdEvent::Dmdaction::Dmdaction(const DmdEvent &event, const EventMessage::Intent& intent, const Core::ResourceCache& rsrc) : 
_event(event),  Core::EventMessage::Action(intent, rsrc) {}

DmdEvent::Dmdaction::~Dmdaction(){}

//-----------------------------------------------------------------------
// Subclass of the Event Message
DmdEvent::DmdEvent(Core::EventFolder &p, const Cosmos::PooledString &n):
	EventMessage(p, n), _dependsOn(0), _hwId(0) {}

DmdEvent::~DmdEvent() {}

//
// Get the cage in which the resources reside. This should only come into play
// when using a diamond IMA configuration in simulation mode. All other configurations
// will be single crate.
int DmdEvent::getCage() const
{
    int rval = -1;

    LTXC::Core::TesterBus::UserSystemTranslator const& translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    const Core::EventMessage::IntentList &gList(getGenerationIntent());
    for(unsigned int j(0); j < gList.size(); ++j)
    {
        int slot = gList[j]->getResource().getSlotId();
        int cage = -1;
        translator.systemSlot2physicalCageSlot(slot, cage);
        if (cage != -1)
            return cage;
    }

    const Core::EventMessage::IntentList &aList(getActionIntent());
    for(unsigned int j(0); j < aList.size(); ++j)
    {
        int slot = aList[j]->getResource().getSlotId();
        int cage = -1;
        translator.systemSlot2physicalCageSlot(slot, cage);
        if (cage != -1)
            return cage;
    }
    return rval;
}

//
// Event dependancy support, not sure if this is needed
bool DmdEvent::hasInvalidDependsOn(const Core::EventFolder *newDependOnFolder, const Core::EventFolder &folder, std::stringstream &err)
{
	// If msgFolder has any dependencies that are not the root folder then return true.
	const Core::EventFolder::MessageList &msgs(folder.getMessages());
	for(unsigned int i(0); i < msgs.size(); ++i) {
		if(msgs[i]->isDependent()) {
			const Core::EventFolder *folder(&msgs[i]->getDependsOn().getFolder());
			if(folder != newDependOnFolder) {
				err<< "DmdEvent::hasInvalidDependsOn: folder " << folder->getName()
				   << " for EventMessage " << msgs[i]->getName()
				   << " differs from " << newDependOnFolder->getName();
				return true;
			}
		}
	}
	return false;
}

//-----------------------------------------------------------------------
void DmdEvent::dependOn(const Core::EventMessage &msg)
{
	const DmdEvent &dmdEv(static_cast<const DmdEvent&>(msg));
	if ((_dependsOn != 0) && (_dependsOn != &dmdEv)) {
		std::stringstream detail;
		detail <<"Event["<<getUid()<<"]:"<<getName() << " already depends on "
               <<_dependsOn->getName()<<", cannot add dependence on "<<dmdEv.getName();
		COSMOS_THROW(Cosmos::RuntimeError,
					 "EventMessage::dependOn: Cannot over-ride dependence.", detail.str());
	}
	if(&msg.getFolder() == &getFolder()) {
		std::stringstream detail;
		detail <<"Event["<<getUid()<<"]:"<<getName();
		COSMOS_THROW(Cosmos::RuntimeError,
                     "EventMessage::dependOn: Messages within a folder cannot depend on each other.", 
                     detail.str());
	}
	// Find the root folder that msg depends on and
	// determine if I already have dependencies to a different folder.
	const Core::EventFolder *newDependOnFolder(msg.isDependent() ? &msg.getDependsOn().getFolder() : &msg.getFolder());
	std::stringstream err;
	if(hasInvalidDependsOn(newDependOnFolder, getFolder(), err)){
		std::stringstream detail;
		detail <<"Event["<<getUid()<<"]:"<<getName() << " " << err.str();
		COSMOS_THROW(Cosmos::RuntimeError,
                     "EventMessage::dependOn: Messages within a folder must all depend on the same EventFolder.", 
                     detail.str());
	}
	_dependsOn = &dmdEv;
}

void DmdEvent::clearDependOn()
{
	_dependsOn = 0;
}

bool DmdEvent::isDependent() const
{
	return _dependsOn != 0;        
}

bool DmdEvent::isDependValid() const
{
	if (!_dependsOn) return true; // No depends, always valid.
	pthread_t tId(getThreadId());
	if (!tId) return true;		// Is always valid if we are not active.
	return tId == _dependsOn->getThreadId(); // ThreadId must match.
}

const Core::EventMessage& DmdEvent::getDependsOn() const
{
	if (!_dependsOn) {
		COSMOS_THROW(Cosmos::RuntimeError,
                     "DmdEvent::getDependsOn: called for uninitialized dependsOn.", "");
	}
	if(_dependsOn->isDependent())
		return _dependsOn->getDependsOn();
	return *_dependsOn;
}

//
// Populate the intents with corresponding actions
void DmdEvent::createActions()
{
    const Core::EventMessage::IntentList &gList(getGenerationIntent());
    for(unsigned int j(0); j < gList.size(); ++j)
        addAction (new DmdEvent::Dmdaction (*this, *(gList[j]), gList[j]->getResource()), false); 
    const Core::EventMessage::IntentList &aList(getActionIntent());
    for(unsigned int j(0); j < aList.size(); ++j)
        addAction (new DmdEvent::Dmdaction (*this, *(aList[j]), aList[j]->getResource()), true); 
}

//------------------------------------------------------------------
// The event handler
DmdEventHandler::DmdEventHandler() : allocator(NULL)
{
    allocator = DMD_SyncAllocator::Instance(); // instantiate the allocator
}

DmdEventHandler::~DmdEventHandler() {}


void DmdEventHandler::initHw(Core::HWContext &hwc)
{
    // not supported
}

//-----------------------------------------------------------------------------------------
// Initialize the events in the event folder with actions
void DmdEventHandler::allocateEvents(Core::EventFolder &folder)
{
    if (folder.isRegistered())
        COSMOS_THROW(Cosmos::RuntimeError,
                     "DmdEventHandler::AllocateEvents folder is active", ("Folder:"+folder.getName()));

    // Delete existing actions
     const Core::EventFolder::MessageList &msgs(folder.getMessages());
     for(unsigned int i(0); i < msgs.size(); ++i)
             msgs[i]->clearForRebuild();

     // Create Actions Here
     for(unsigned int i(0); i < msgs.size(); ++i)
     {
         DmdEvent &eMsg(*static_cast<DmdEvent*>(msgs[i]));
         eMsg.createActions();
     }
     
     // For all Folder events, have the created actions perform the needed configuration.
     // NOP on diamond
     for(unsigned int i(0); i < msgs.size(); ++i)
         msgs[i]->configureActions();

     // After all have configured, now check for validity. This may default undefined actions.
     // NOP on diamond
     bool hasErr(false);
     std::stringstream detail;
     for(unsigned int i(0); i < msgs.size(); ++i)
             hasErr |= msgs[i]->validateActions(detail);

     if (hasErr)
         COSMOS_USER_THROW(Cosmos::RuntimeError, 
                           "EvsEventHandler::AllocateEvents Allocation error.", detail.str());
}

//
// Allocate system sync lines for the event messages in the folder
void DmdEventHandler::registerEvents(Core::HWContext &hwc, Core::EventFolder &folder)
{
    const Core::EventFolder::MessageList &msgs(folder.getMessages());
    for(unsigned int i(0); i < msgs.size(); ++i) {
        DmdEvent &eMsg(*static_cast<DmdEvent*>(msgs[i]));
        int line = -1;
        // only allocate line if the message has both a source and a destination
        const Core::EventMessage::IntentList &gList(eMsg.getGenerationIntent());
        const Core::EventMessage::IntentList &aList(eMsg.getActionIntent());
        if (gList.size() > 0 && aList.size() > 0)
        {
            int cage = eMsg.getCage();
            if (cage != -1)
            {
                line = allocator->allocateSyncLine(cage);
                if (line == -1)
                {
                    releaseEvents (hwc, folder);
                    COSMOS_THROW(Core::EventAllocationError,
                                 "DmdEventHandler::RegisterEvents Ran out of available sync lines", "");
                }
            }
        }
        eMsg.setHwId(line); // Since the event has only the one sync line allocated, store it in the event message
    }
}

//
// Deallocate the system sync lines for the event messages in the folder
void DmdEventHandler::releaseEvents (Core::HWContext &hwc, Core::EventFolder &folder)
{
    const Core::EventFolder::MessageList &msgs(folder.getMessages());
    for(unsigned int i(0); i < msgs.size(); ++i) {
        DmdEvent &eMsg(*static_cast<DmdEvent*>(msgs[i]));
        // Get line from Action
        int line = eMsg.getHwId();
        int cage = eMsg.getCage();
        if (line == -1 || cage == -1)
            continue;

        allocator->freeSyncLine (cage, line);
    }
}

//-----------------------------------------------------------------------------------------
// Create a new event message
Core::EventMessage *DmdEventHandler::createMessage(Core::EventFolder &folder, const Cosmos::PooledString &msgName)
{
    Core::EventMessage *rval = new DmdEvent(folder, msgName);
    return rval;
}

void DmdEventHandler::generateEvent(Core::HWContext &hwc, Core::EventMessage &msg)
{
    COSMOS_THROW(Cosmos::RuntimeError,
                 "DmdEventHandler::generateEvent not supported on Diamond", "");
}

//-----------------------------------------------------------------------------------------
bool DmdEventHandler::hasEventOccured(Core::HWContext &hwc, const Core::EventMessage &msg, bool rdClr)
{
    return false; // NOP on Diamond
}

void DmdEventHandler::clearHistory(Core::HWContext &hwc, Core::EventFolder &folder)
{
    // NOP on Diamond
}

//-----------------------------------------------------------------------------------------
void DmdEventHandler::setCurrentTime(Core::EventTimeMark &tMark)
{
    // NOP on Diamond
}

void DmdEventHandler::displayConfig(std::ostream &str)
{
    // NOP on Diamond
}

void DmdEventHandler::displayEvents(std::ostream &str)
{
    // NOP on Diamond
}

void DmdEventHandler::displayErrors(std::ostream &str)
{
    // NOP on Diamond
}

//------------------------------------------------------------------


// ***************************************************************************************
//     DMD_SyncAllocator class
//         This class tracks the usage of the Diamond sync lines on the backplane
// ***************************************************************************************

// Diamond has 8 backplane sync lines; lines 0 and 3 are reserved for system use
#define NUM_SYNC_LINES 8
#define AVAIL_SYNCS_MASK 0xf6

DMD_SyncAllocator* DMD_SyncAllocator::_instance = 0;    // static singleton pointer

// get pointer to singleton
DMD_SyncAllocator * DMD_SyncAllocator::Instance()
{
    if (_instance == NULL) {
        _instance = new DMD_SyncAllocator();
    }
    return _instance;
}

int DMD_SyncAllocator::allocateSyncLine(int cage)
{
    if (cage >= 0) {
        if (cage >= _availSyncLinesByCage.size()) {
            _availSyncLinesByCage.resize(cage+1, AVAIL_SYNCS_MASK);
        }
        for (int i = 0; i < NUM_SYNC_LINES; i++) {
            int syncLineBit = 1 << i;
            if (_availSyncLinesByCage[cage] & syncLineBit) {
                _availSyncLinesByCage[cage] &= ~syncLineBit;    // clear avail allocation bit
                return i;
            }
        }
    }
    return -1;
}

bool DMD_SyncAllocator::freeSyncLine(int cage, int syncLine)
{
    bool status = true;
    char errMsg[256];
    if (cage >= 0 && cage < _availSyncLinesByCage.size() && syncLine >= 0 && syncLine < NUM_SYNC_LINES) {
        int syncLineBit = 1 << syncLine;
        if (!(_availSyncLinesByCage[cage] & syncLineBit)) {
            _availSyncLinesByCage[cage] |= syncLineBit;         // set avail allocation bit
        }
        else {
            status = false;
        }
    }
    else {
        status = false;
    }
    return status;
}

void DMD_SyncAllocator::freeAllSyncLines()
{
    _availSyncLinesByCage.clear();
}

