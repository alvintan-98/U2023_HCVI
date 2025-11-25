#ifndef CSCRM_RESCHANNELPAIRIMPL_H_HEADER_INCLUDED
#define CSCRM_RESCHANNELPAIRIMPL_H_HEADER_INCLUDED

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
//  $Workfile:   CSCRM_ResChannelPairImpl.h $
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
//  Description:    A class representing Resource/Channel pair in the Resource Map. 
//
//--------------------------------------------------------------

#include "CSCRM_ResChannelPair.h"            //    CSCRM_ResChannelPair class

//amargary (14 March, 2008) - no XML serialization to
//avoid dependencies on libxerces-c.so for CMI
#ifndef NO_XML_SERIALIZATION
#include "XMLSerializer.h"
#endif

//##ModelId=3F12E1180144
//##Documentation
//## Resource Channel pair
class CSCRM_ResChannelPairImpl : public CSCRM_ResChannelPair
{
  public:
      virtual ~CSCRM_ResChannelPairImpl() {}

   //##ModelId=3F12E11D02E4
    //##Documentation
    //## Constructor.
    CSCRM_ResChannelPairImpl();

   //##ModelId=3F12E11D02EE
    //##Documentation
    //## Returns Resource ID.
    virtual csc::ResID getResource() const;

   //##ModelId=3F12E11D02F0
    //##Documentation
    //## Returns Channel number.
    virtual csc::Channel getChannel() const;

   //##ModelId=3F12E11D02F9
    //##Documentation
    //## Sets Resource ID.
    void setResourceID(csc::ResID uiResID);

   //##ModelId=3F12E11D0302
    //##Documentation
    //## Sets Channel number.
    void setChannel(csc::Channel uiChannel);

   //##ModelId=3F12E11D030C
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
   //##ModelId=3F1C2B6902B5
    //##Documentation
    //## Resource ID.
    csc::ResID m_uiResID;

   //##ModelId=3F1C2B6902C9
    //##Documentation
    //## Channel number.
    csc::Channel m_uiChannel;
};

#endif    /*    CSCRM_RESCHANNELPAIRIMPL_H_HEADER_INCLUDED    */

