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
//  $Workfile:   CSCRM_ResChannelPairImpl.cpp $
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

#include "CSCRM_ResChannelPairImpl.h"        //    CSCRM_ResChannelPairImpl class
#include "serialization.h"                   //    stream serialization operations
using namespace csc;
using namespace std;

//##ModelId=3F12E11D02E4
CSCRM_ResChannelPairImpl::CSCRM_ResChannelPairImpl()
{
    m_uiResID = 0;
    m_uiChannel = 0;
}

//##ModelId=3F12E11D02EE
ResID CSCRM_ResChannelPairImpl::getResource() const
{
    return m_uiResID;
}

//##ModelId=3F12E11D02F0
Channel CSCRM_ResChannelPairImpl::getChannel() const
{
    return m_uiChannel;
}

//##ModelId=3F12E11D02F9
void CSCRM_ResChannelPairImpl::setResourceID(ResID uiResID)
{
    m_uiResID = uiResID;
}

//##ModelId=3F12E11D0302
void CSCRM_ResChannelPairImpl::setChannel(Channel uiChannel)
{
    m_uiChannel = uiChannel;
}

//##ModelId=3F12E11D030C
void CSCRM_ResChannelPairImpl::serialize(iostream& stream, bool bSave, void* pParam)
{
    if (bSave)
    {
        writeStream(stream, m_uiResID);
        writeStream(stream, m_uiChannel);
    }
    else
    {
        readStream(stream, m_uiResID);
        readStream(stream, m_uiChannel);
    }
}

//amargary (14 March, 2008) - no XML serialization to
//avoid dependencies on libxerces-c.so for CMI
#ifndef NO_XML_SERIALIZATION

void CSCRM_ResChannelPairImpl::marshal(DOMDocument* doc, DOMElement* parent, void* pParam)
{
    XMLSerializer::setAttr(parent, "resId", m_uiResID);
    XMLSerializer::setAttr(parent, "channel", m_uiChannel);
}

void CSCRM_ResChannelPairImpl::unmarshal(DOMElement* parent, float fileVer, void* pParam)
{
    XMLSerializer::getAttr(parent, "resId", m_uiResID);
    XMLSerializer::getAttr(parent, "channel", m_uiChannel);
}

#endif
