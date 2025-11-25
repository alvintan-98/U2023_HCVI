#ifndef CSCRM_SIGCHANNELPAIRSIMPL_H_HEADER_INCLUDED
#define CSCRM_SIGCHANNELPAIRSIMPL_H_HEADER_INCLUDED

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
//  $Workfile:   CSCRM_SigChannelPairsImpl.h $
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
#include "CSCRM_SigChannelPairs.h"           //    CSCRM_SigChannelPairs class
#include "CSCRM_SigChannelPairImpl.h"        //    CSCRM_SigChannelPairImpl class
#include <vector>                            //    STL vector class
#include <map>                               //    STL vector class
#include "CException.h"                      //    CSCException class

//amargary (14 March, 2008) - no XML serialization to
//avoid dependencies on libxerces-c.so for CMI
#ifndef NO_XML_SERIALIZATION
	#include "XMLSerializer.h"
#endif

//##ModelId=3EF8B3240112
//##Documentation
//## Information for each Site/Resource.
class CSCRM_SigChannelPairsImpl : public CSCRM_SigChannelPairs
{
public:
    //##ModelId=3EF8B3260152
    //##Documentation
    //## Constructor.
    CSCRM_SigChannelPairsImpl();

    //##ModelId=3EF8B3260153
    //##Documentation
    //## Destructor.
    virtual ~CSCRM_SigChannelPairsImpl();

    //##ModelId=3EF8B326015C
    //##Documentation
    //## Add information.
    void    addInfo(csc::SignalID uiSignalID, csc::Channel uiChannel);

    void deleteSigInfo(csc::SignalID uiSignalID);

    //##ModelId=3EF8B3260167
    //##Documentation
    //## Returns Channels by Signal.
    //## Do not delete the returned vector!
    virtual std::vector<csc::Channel>* getChannel(csc::SignalID uiSignalID);

    //##ModelId=3EF8B326017A
    //##Documentation
    //## Returns Signals by Channel.
    //## Do not delete the returned vector!
    virtual std::vector<csc::SignalID>* getSignal(csc::Channel uiChannel);

    //##ModelId=3EF8B326018E
    //##Documentation
    //## Returns Signal/Channel pair count.
    virtual csc::UINT32 getCount();

    //##ModelId=3EF8B3260198
    //##Documentation
    //## Returns Signal/Channel pair by index.
    virtual bool getPair(csc::UINT32 uiIndex, csc::SignalID& uiSignalID, 
                         csc::Channel& uiChannel);

    //##ModelId=3F006B6B038C
    //##Documentation
    //## Serializes the object into a stream.
    virtual void serialize(std::iostream& stream, bool bSave, void* pParam);

//amargary (14 March, 2008) - no XML serialization to
//avoid dependencies on libxerces-c.so for CMI
#ifndef NO_XML_SERIALIZATION

    //##Documentation
    //## Serializes the object into XML document.
    virtual void marshal(DOMDocument* doc, DOMElement* parent, void* pParam);

    //##Documentation
    //## Serializes the object from XML document.
    virtual void unmarshal(DOMElement* parent, float fileVer, void* pParam);

#endif

private:
    //##ModelId=3EF8B3260120
    //##Documentation
    //## Signal to Channel map.
    std::map<csc::SignalID, std::vector<csc::Channel>*> m_mapSigToCh;

    //##ModelId=3EF8B3260133
    //##Documentation
    //## Channel to Signal map.
    std::map<csc::Channel, std::vector<csc::SignalID>*> m_mapChToSig;

    //##ModelId=3EF8B326013D
    //##Documentation
    //## List of signals.
    std::vector<CSCRM_SigChannelPairImpl*> m_arrSignals;

    //##ModelId=3EF8B32601AC
    //##Documentation
    //## Clear the content.
    void clear();
};


#endif    /*    CSCRM_SIGCHANNELPAIRSIMPL_H_HEADER_INCLUDED    */

