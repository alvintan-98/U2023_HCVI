/*************************************************************************\    
* (c) Copyright 2002-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "TraceEventHandler.h" // Assure can build standalone
#include "cosmlib/autolog/AutoLog.h"

using namespace LTXC;
using Core::TesterBus::EventTracer;

//------------------------------------------------------------------------
EventTracer::EventTracer(Core::TesterBus::EventHandler &hdlr):
	_handler(hdlr)
{
}

EventTracer::~EventTracer()
{
}

const Core::TesterBus::EventHandler::SystemCapabilities &EventTracer::getSystemCapabilities() const
{
	return _handler.getSystemCapabilities();
}

//------------------------------------------------------------------
void EventTracer::initHw(HWContext &hwc)
{
	if (Cosmos::AutoLog::isEnabled(Cosmos::AutoLog::TesterBus)) {
		Cosmos::AutoLog log; // AutoLog must be temp object since it CS-Locks/Unlocks.
		log << "#   <EventHandler initHw requested/>"<<std::endl;
	}
	_handler.initHw(hwc); 
}

//------------------------------------------------------------------
Core::EventMessage *EventTracer::createMessage(Core::EventFolder &ef, const Cosmos::PooledString &msgName)
{
	return _handler.createMessage(ef, msgName);
}

void EventTracer::allocateEvents(Core::EventFolder &ef)
{
	_handler.allocateEvents(ef); 
}

void EventTracer::displayEvents(std::ostream &str) { _handler.displayEvents(str); }
void EventTracer::displayErrors(std::ostream &str) { _handler.displayErrors(str); }
void EventTracer::displayConfig(std::ostream &str) { _handler.displayConfig(str); }

//------------------------------------------------------------------
void EventTracer::setCurrentTime(Core::EventTimeMark &tm)
{
	_handler.setCurrentTime(tm);
	if (Cosmos::AutoLog::isEnabled(Cosmos::AutoLog::TesterBus)) {
		Cosmos::AutoLog log; // AutoLog must be temp object since it CS-Locks/Unlocks.
		log << "#   <EventHandler setCurrentTime::"<<tm<<"/>"<<std::endl;
	}
}

//------------------------------------------------------------------
void EventTracer::registerEvents(HWContext &hwc, Core::EventFolder &ef)
{
	if (Cosmos::AutoLog::isEnabled(Cosmos::AutoLog::TesterBus)) {
		Cosmos::AutoLog log; // AutoLog must be temp object since it CS-Locks/Unlocks.
		log << "#   <EventHandler Folder"<<ef.getName()<<" eventsRegistered/>"<<std::endl;
	}
	_handler.registerEvents(hwc,ef); 
}

void EventTracer::clearHistory(HWContext &hwc, Core::EventFolder &ef) 
{
	if (Cosmos::AutoLog::isEnabled(Cosmos::AutoLog::TesterBus)) {
		Cosmos::AutoLog log; // AutoLog must be temp object since it CS-Locks/Unlocks.
		log << "#   <EventHandler Folder"<<ef.getName()<<" historyCleared for re-exec/>"<<std::endl;
	}
	_handler.clearHistory(hwc,ef);
}

void EventTracer::releaseEvents(HWContext &hwc, Core::EventFolder &ef) 
{
	if (Cosmos::AutoLog::isEnabled(Cosmos::AutoLog::TesterBus)) {
		Cosmos::AutoLog log; // AutoLog must be temp object since it CS-Locks/Unlocks.
		log << "#   <EventHandler Folder"<<ef.getName()<<" eventsReleased/>"<<std::endl;
	}
	_handler.releaseEvents(hwc,ef);
}

void EventTracer::generateEvent(HWContext &hwc, Core::EventMessage &ev) 
{
	if (Cosmos::AutoLog::isEnabled(Cosmos::AutoLog::TesterBus)) {
		Cosmos::AutoLog log; // AutoLog must be temp object since it CS-Locks/Unlocks.
		log << "#   <EventHandler generate::"<<ev<<"/>"<<std::endl;
	}
	_handler.generateEvent(hwc, ev);
}

bool EventTracer::hasEventOccured(HWContext &hwc, const Core::EventMessage &ev, bool rc)
{ 
	bool ok = _handler.hasEventOccured(hwc,ev,rc);
	if (Cosmos::AutoLog::isEnabled(Cosmos::AutoLog::TesterBus)) {
		Cosmos::AutoLog log; // AutoLog must be temp object since it CS-Locks/Unlocks.
		log << "#   <EventHandler event"<<ev;
		if (ok) {
			log << " has occured";
			if (rc) log << " and was cleared";
		}
		else log << " did not occur";
		log << "/>" << std::endl;
	}
	return ok;
}

//------------------------------------------------------------------
void EventTracer::iThreadTraceEvent(const Core::EventTimeMark &tm) 
{
	if (Cosmos::AutoLog::isEnabled(Cosmos::AutoLog::TesterBus)) {
		Cosmos::AutoLog log; // AutoLog must be temp object since it CS-Locks/Unlocks.
		log << "#   <EventHandler event detect:"<<tm<<"/>"<<std::endl;
	}
	_handler.iThreadTraceEvent(tm);
}

void EventTracer::iThreadTraceError(const Core::EventTimeMark &tm) 
{
	if (Cosmos::AutoLog::isEnabled(Cosmos::AutoLog::TesterBus)) {
		Cosmos::AutoLog log; // AutoLog must be temp object since it CS-Locks/Unlocks.
		log << "#   <EventHandler event error:"<<tm<<" **** />"<<std::endl;
	}
	_handler.iThreadTraceError(tm);
}
//-----------------------------------------------------------------------------
