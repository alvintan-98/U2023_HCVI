/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "cosmlib/numeric/EngValue.h"
#include "EventMessage.h"

using namespace LTXC;
using Core::EventTimeMark;

//-----------------------------------------------------------------------
EventTimeMark::EventTimeMark(enum mtype mt):
	_eventUid(mt==Init?0:mt==Sys?SysTimeMark:ClrTimeMark), _threadId(0), _markTime(0)
{
}

EventTimeMark::EventTimeMark(double mTime):
	_eventUid(0), _threadId(0), _markTime(mTime)
{
}

EventTimeMark::EventTimeMark(double mTime, const EventMessage &msg, bool isCpu):
	_eventUid(msg.getUid()), _threadId(msg.getThreadId()), _markTime(mTime)
{
	_eventUid &= EventIdMask;
	if (isCpu) _eventUid |=  EventIsCpu;
}

//-----------------------------------------------------------------------
EventTimeMark::EventTimeMark(const EventTimeMark &rhs):
	_eventUid(rhs._eventUid), _threadId(rhs._threadId), _markTime(rhs._markTime)
{
}

//-----------------------------------------------------------------------
EventTimeMark::~EventTimeMark()
{
}

//-----------------------------------------------------------------------
EventTimeMark &EventTimeMark::operator=(const EventTimeMark &rhs)
{
	if (&rhs != this) {
		_eventUid = rhs._eventUid;
		_threadId = rhs._threadId;
		_markTime = rhs._markTime;
	}
	return *this;
}

bool EventTimeMark::operator<(const EventTimeMark &rhs) const
{
    return _markTime < rhs._markTime;
}

//-----------------------------------------------------------------------
void EventTimeMark::setTime(double time)
{
	_markTime = time;
}

void EventTimeMark::updateMark(const Core::EventMessage &pMsg, bool isCpu)
{
	_threadId = pMsg.getThreadId();
	_eventUid = pMsg.getUid() & EventIdMask;
	if (isCpu) _eventUid |=  EventIsCpu;
	else       _eventUid &= ~EventIsCpu;
}

//-----------------------------------------------------------------------
pthread_t EventTimeMark::getThreadId() const
{
	return _threadId;
}

unsigned int EventTimeMark::getEventUid() const
{
	return _eventUid & EventIdMask;
}

bool EventTimeMark::isCpuGenerated() const
{
	return (_eventUid & EventIsCpu) != 0;
}

bool EventTimeMark::isSysTimeMark() const
{
	return _eventUid == SysTimeMark;
}

bool EventTimeMark::isClrTimeMark() const
{
	return _eventUid == ClrTimeMark;
}

double EventTimeMark::getTime(const EventTimeMark *ref) const
{
	if (ref) return _markTime - ref->_markTime;
	return _markTime;
}

//-----------------------------------------------------------------------
namespace LTXC { namespace Core {
	std::ostream &operator<<(std::ostream &str, Core::EventTimeMark const &rhs) {
		str << "Event[" << rhs.getEventUid() << "]:";
		if (rhs._threadId != 0) {
			str << "Thread[" << rhs._threadId << "]";
			if (rhs.isCpuGenerated()) str << ":CpuGen";
			else                      str << "       ";
		}
		else if (rhs.isSysTimeMark()) str << "SysTimeMark";
        else if (rhs.isClrTimeMark()) str << "ClrTimeMark";
        else str << "**Unexpected**";
		str << "@" << Cosmos::SecondsValue(rhs._markTime);
		return str;
	}
}}

//-----------------------------------------------------------------------
