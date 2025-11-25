#ifndef CSCEVENTTYPEUTILS_H_HEADER_INCLUDED
#define CSCEVENTTYPEUTILS_H_HEADER_INCLUDED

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
//  $Workfile:   CSCEventTypeUtils.h $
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
//  Description:    Event type utility functions
//
//--------------------------------------------------------------

#include "CscDmdApi.h"
#include <string>
#include <vector>

#define RESERVED_CHAN   0xFFFFFFFF

//##Documentation
//## Event type utility functions.
class CSCEventTypeUtils
{
public:
    //##Documentation
    //## Return name of event type.
    static const char* getEventTypeName(const CSC::DMD::CSCEventType eventType);

    //##Documentation
    //## Return whether event type is source or destination.
    static bool isSrcEventType(const CSC::DMD::CSCEventType eventType);

    //##Documentation
    //## Return whether event type denotes channel-based or board-based resource.
    static bool isChanAssocEventType(const CSC::DMD::CSCEventType eventType);
};

#endif /* CSCEVENTTYPEUTILS_H_HEADER_INCLUDED */

