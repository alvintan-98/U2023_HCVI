#ifndef CSCEVENT_H_HEADER_INCLUDED
#define CSCEVENT_H_HEADER_INCLUDED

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
//  $Workfile:   CSCEvent.h $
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

#include "CscDmdApi.h"
#include "CSCBasicTypes.h"

//##Documentation
//## Event path class.
class CSCEvent
{
public:
    //##Documentation
    //## Constructor.
    CSCEvent();

    //##Documentation
    //## Constructor.
    CSCEvent(csc::Channel channel, CSC::DMD::CSCEventType eventType);

    //##Documentation
    //## Copy constructor.
    CSCEvent(const CSCEvent& path);

    //##Documentation
    //## Destructor.
    virtual ~CSCEvent() {}

    //##Documentation
    //## Set channel and event type.
    void set(const csc::Channel channel, const CSC::DMD::CSCEventType eventType);

    //##Documentation
    //## Return channel.
    csc::Channel getChannel() const { return m_channel; }

    //##Documentation
    //## Return event type.
    CSC::DMD::CSCEventType getEventType() const { return m_eventType; }

    //##Documentation
    //## Printout function.
    virtual void print(std::ostream& out) const;

    //##Documentation
    //## Printout operation.
    friend std::ostream& operator << (std::ostream& out, const CSCEvent& c);

    //##Documentation
    //## Comparison operator.
    bool operator()(const CSCEvent& c1, const CSCEvent& c2) const;

private:
    //##Documentation
    //## Channel.
    csc::Channel m_channel;

    //##Documentation
    //## Event type.
    CSC::DMD::CSCEventType m_eventType;
};

#endif /* CSCEVENT_H_HEADER_INCLUDED */

