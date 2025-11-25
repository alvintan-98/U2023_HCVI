//**************************************************************
//
//  Revision Information:
//
//  $Revision: 19 $
//  $Date:  06/02/03 2:15p $
//  $Author:    sbaghdas $
//
//**************************************************************
//
//  $Workfile:   CSCEvent.cpp $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2003
//
//  Version:    1.0
//
//  Date:       07/24/06
//
//  Author:     Suren Baghdasaryan
//
//  Description:    Class describing event path from channel to event line.
//
//--------------------------------------------------------------

#ifdef WIN32
#pragma warning(disable:4786)
#pragma warning(disable:4800)
#endif  //  WIN32

#include "CSCEvent.h"
#include "CSCEventTypeUtils.h"
using namespace std;
using namespace csc;
using namespace CSC::DMD;

CSCEvent::CSCEvent()
{
    m_channel = 0;
}

CSCEvent::CSCEvent(Channel channel, CSCEventType eventType)
{
    set(channel, eventType);
}

CSCEvent::CSCEvent(const CSCEvent& path)
{
    m_channel = path.getChannel();
    m_eventType = path.getEventType();
}

void CSCEvent::set(const Channel channel, const CSCEventType eventType)
{
    m_eventType = eventType;
    if (CSCEventTypeUtils::isChanAssocEventType(eventType))
    {
        m_channel = channel;
    }
    else
    {
        m_channel = RESERVED_CHAN;
    }
}

void CSCEvent::print(ostream& out) const
{
    if (m_channel == RESERVED_CHAN)
    {
        out << "[CH *," << CSCEventTypeUtils::getEventTypeName(m_eventType) << "]";
    }
    else
    {
        out << "[CH " << m_channel << "," << CSCEventTypeUtils::getEventTypeName(m_eventType) << "]";
    }
}

ostream& operator << (ostream& out, const CSCEvent& c)
{
    c.print(out);
    return out;
}

bool CSCEvent::operator()(const CSCEvent& c1, const CSCEvent& c2) const
{
    if (c1.getChannel() < c2.getChannel())
    {
        return true;
    }
    else
    {
        if (c1.getChannel() == c2.getChannel() &&
            c1.getEventType() < c2.getEventType())
        {
            return true;
        }
    }
    return false;
}




