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
//  $Workfile:   CSCRM_SigChannelPairImpl.cpp $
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

#include "CSCRM_SigChannelPairImpl.h"        //    CSCRM_SigChannelPairImpl class
#include "serialization.h"                   //    stream serialization operations
using namespace csc;
using namespace std;


//##ModelId=3F12E12002BF
CSCRM_SigChannelPairImpl::CSCRM_SigChannelPairImpl()
{
    clear();
}

void CSCRM_SigChannelPairImpl::clear()
{
    m_uiSignalID = 0;
    m_uiChannel = 0;
}

//##ModelId=3F12E12002C9
SignalID CSCRM_SigChannelPairImpl::getSignalID()
{
    return m_uiSignalID;
}

//##ModelId=3F12E12002CB
Channel CSCRM_SigChannelPairImpl::getChannel()
{
    return m_uiChannel;
}

//##ModelId=3F12E12002D4
void CSCRM_SigChannelPairImpl::setSignalID(SignalID uiSignalID)
{
    m_uiSignalID = uiSignalID;
}

//##ModelId=3F12E12002DE
void CSCRM_SigChannelPairImpl::setChannel(Channel uiChannel)
{
    m_uiChannel = uiChannel;
}

//##ModelId=3F12E12002E8
void CSCRM_SigChannelPairImpl::serialize(iostream& stream, bool bSave, void* pParam)
{
    if (bSave)
    {
        writeStream(stream, m_uiSignalID);
        writeStream(stream, m_uiChannel);
    }
    else
    {
        readStream(stream, m_uiSignalID);
        readStream(stream, m_uiChannel);
    }
}

//amargary (14 March, 2008) - no XML serialization to
//avoid dependencies on libxerces-c.so for CMI
#ifndef NO_XML_SERIALIZATION

void CSCRM_SigChannelPairImpl::marshal(DOMDocument* doc, DOMElement* parent, void* pParam)
{
    XMLSerializer::setAttr(parent, "sigId", m_uiSignalID);
    XMLSerializer::setAttr(parent, "channel", m_uiChannel);
}

void CSCRM_SigChannelPairImpl::unmarshal(DOMElement* parent, float fileVer, void* pParam)
{
    //clear();
    XMLSerializer::getAttr(parent, "sigId", m_uiSignalID);
    XMLSerializer::getAttr(parent, "channel", m_uiChannel);
}

#endif






