#ifndef CSCRM_RESCHANNELPAIR_H_HEADER_INCLUDED
#define CSCRM_RESCHANNELPAIR_H_HEADER_INCLUDED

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
//  $Workfile:   CSCRM_ResChannelPair.h $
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

#include "CSCBasicTypes.h"
//#include "XMLSerializer.h"

//##ModelId=3EF8B3240054
//##Documentation
//## Resource Channel pair
class CSCRM_ResChannelPair
{
  public:
      virtual ~CSCRM_ResChannelPair() {}

   //##ModelId=3F12E11C0314
    //##Documentation
    //## Returns Resource ID.
    virtual csc::ResID getResource()  const = 0;

   //##ModelId=3F12E11C0378
    //##Documentation
    //## Returns Channel number.
    virtual csc::Channel getChannel() const = 0;

   //##ModelId=3F12E11C03D3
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

#endif    /*    CSCRM_RESCHANNELPAIR_H_HEADER_INCLUDED    */

