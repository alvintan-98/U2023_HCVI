#ifndef CSCRM_SIGCHANNELPAIRS_H_HEADER_INCLUDED
#define CSCRM_SIGCHANNELPAIRS_H_HEADER_INCLUDED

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
//  $Workfile:   CSCRM_SigChannelPairs.h $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2003
//
//  Version:    1.0
//
//  Date:       06/02/03
//
//  Author:     Suren Baghdasaryan
//
//  Description:    A class representing Signal to Channel and Channel to Signal mapping. 
//
//--------------------------------------------------------------

#include "CSCBasicTypes.h"
#if defined(_MSC_VER)
#pragma warning(disable:4786)                //    disable STL warnings in map.h
#endif
#include <vector>                            //    STL vector class
#include <map>                               //    STL vector class
#include "CException.h"                      //    CSCException class
//#include "XMLSerializer.h"

//##ModelId=3EF8B32400F4
//##Documentation
//## Information for each Site/Resource.
class CSCRM_SigChannelPairs
{
public:
    virtual ~CSCRM_SigChannelPairs() {}

    //##ModelId=3EF8B32600CF
    //##Documentation
    //## Returns Channels by Signal.
    //## Do not delete the returned vector!
    virtual std::vector<csc::Channel>* getChannel(csc::SignalID uiSignalID) = 0;

    //##ModelId=3EF8B32600E3
    //##Documentation
    //## Returns Signals by Channel.
    //## Do not delete the returned vector!
    virtual std::vector<csc::SignalID>* getSignal(csc::Channel uiChannel) = 0;

    //##ModelId=3EF8B32600F7
    //##Documentation
    //## Returns Signal/Channel pair count.
    virtual csc::UINT32 getCount() = 0;

    //##ModelId=3EF8B32600F9
    //##Documentation
    //## Returns Signal/Channel pair by index.
    virtual bool getPair(csc::UINT32 uiIndex, csc::SignalID& uiSignalID, 
                        csc::Channel& uiChannel) = 0;

    //##ModelId=3F006B6B0328
    //##Documentation
    //## Serializes the object into a stream.
    //virtual void serialize(std::iostream& stream, bool bSave, void* pParam) = 0;

    //##Documentation
    //## Serializes the object into XML document.
    //virtual void marshal(DOMDocument* doc, DOMElement* parent, void* pParam) = 0;

    //##Documentation
    //## Serializes the object from XML document.
    //virtual void unmarshal(DOMElement* parent, float fileVer, void* pParam) = 0;
};

#endif    /*    CSCRM_SIGCHANNELPAIRS_H_HEADER_INCLUDED    */

