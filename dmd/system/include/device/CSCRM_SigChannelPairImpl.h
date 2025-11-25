#ifndef CSCRM_SIGCHANNELPAIRIMPL_H_HEADER_INCLUDED
#define CSCRM_SIGCHANNELPAIRIMPL_H_HEADER_INCLUDED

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
//  $Workfile:   CSCRM_SigChannelPairImpl.h $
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
//  Description:    A class representing Signal/Channel pair implementation.
//
//--------------------------------------------------------------

#include "CSCRM_SigChannelPair.h"            //    CSCRM_SigChannelPair class

//amargary (14 March, 2008) - no XML serialization to
//avoid dependencies on libxerces-c.so for CMI
#ifndef NO_XML_SERIALIZATION
	#include "XMLSerializer.h"
#endif


//##ModelId=3F12E11801D9
//##Documentation
//## Signal/Channel pair implementation.
class CSCRM_SigChannelPairImpl : public CSCRM_SigChannelPair
{
  public:
      virtual ~CSCRM_SigChannelPairImpl() {}

   //##ModelId=3F12E12002BF
    //##Documentation
    //## Constructor.
    CSCRM_SigChannelPairImpl();

    //##Documentation
    //## Clear the content.
    void clear();

   //##ModelId=3F12E12002C9
    //##Documentation
    //## Returns Signal by Channel.
    virtual csc::SignalID getSignalID();

   //##ModelId=3F12E12002CB
    //##Documentation
    //## Returns Channel by Signal.
    virtual csc::Channel getChannel();

   //##ModelId=3F12E12002D4
    //##Documentation
    //## Sets Resource ID.
    void setSignalID(csc::SignalID uiSignalID);

   //##ModelId=3F12E12002DE
    //##Documentation
    //## Sets Channel number.
    void setChannel(csc::Channel uiChannel);

   //##ModelId=3F12E12002E8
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
   //##ModelId=3F4A83640391
    //##Documentation
    //## Signal ID.
    csc::SignalID m_uiSignalID;

   //##ModelId=3F1C2B6B02CC
    //##Documentation
    //## Channel number.
    csc::Channel m_uiChannel;
};

#endif    /*    CSCRM_SIGCHANNELPAIRIMPL_H_HEADER_INCLUDED    */

