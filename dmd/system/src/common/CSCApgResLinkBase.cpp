//**************************************************************
//
//  Revision Information:
//
//  $Revision: 19 $
//  $Date:  08/04/03 2:15p $
//  $Author:    sbaghdas $
//
//**************************************************************
//
//  $Workfile:   CSCApgResLinkBase.cpp $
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
//  Description:    Signal to APG resource assocuation
//
//--------------------------------------------------------------

#include <sstream>
#include "CSCApgResLinkBase.h"
#include "serialization.h"
using namespace std;
using namespace csc;

CSCApgResLinkBase::CSCApgResLinkBase()
{
    m_sSignalName = "";
    m_sigID = 0;
    m_mainType = m_altType = CSC::DMD::APGSIGTYPE_EMPTY;
    m_mainRes = m_altRes = CSC::DMD::X0;
}

CSCApgResLinkBase::CSCApgResLinkBase(CSCApgResLinkBase* pObj)
{
    m_sSignalName = pObj->getSignalName();
    m_sigID = pObj->getSignalID();
    m_mainType = pObj->getMainType();
    m_altType = pObj->getAltType();
    m_mainRes = pObj->getMainRes();
    m_altRes = pObj->getAltRes();
}

CSCApgResLinkBase::~CSCApgResLinkBase()
{
}


void CSCApgResLinkBase::serialize(fbigstream& stream, bool bSave, void* pParam)
{
    if (bSave)
    {
        writeStream(stream, m_sSignalName);
        writeStream(stream, m_sigID);
        writeStream(stream, (UINT32)m_mainType);
        writeStream(stream, (UINT32)m_altType);
        writeStream(stream, (UINT32)m_mainRes);
        writeStream(stream, (UINT32)m_altRes);
    }
    else
    {
        readStream(stream, m_sSignalName);
        readStream(stream, m_sigID);
        UINT32 uiValue;
        readStream(stream, uiValue);
        m_mainType = (CSC::DMD::CSCAPGSignalType)uiValue;
        readStream(stream, uiValue);
        m_altType = (CSC::DMD::CSCAPGSignalType)uiValue;
        readStream(stream, uiValue);
        m_mainRes = (CSC::DMD::CSCAPGResourceID)uiValue;
        readStream(stream, uiValue);
        m_altRes = (CSC::DMD::CSCAPGResourceID)uiValue;
    }
}

//amargary (14 March, 2008) - no XML serialization to
//avoid dependencies on libxerces-c.so for CMI
#ifndef NO_XML_SERIALIZATION

void CSCApgResLinkBase::marshal(DOMDocument* doc, DOMElement* parent, void* pParam)
{
    XMLSerializer::setAttr(parent, "name", m_sSignalName);
    XMLSerializer::setAttr(parent, "sigID", m_sigID);
    XMLSerializer::setAttr(parent, "mainType", (UINT32)m_mainType);
    XMLSerializer::setAttr(parent, "altType", (UINT32)m_altType);
    XMLSerializer::setAttr(parent, "mainRes", (UINT32)m_mainRes);
    XMLSerializer::setAttr(parent, "altRes", (UINT32)m_altRes);
}

void CSCApgResLinkBase::unmarshal(DOMElement* parent, float fileVer, void* pParam)
{
    XMLSerializer::getAttr(parent, "name", m_sSignalName);
    XMLSerializer::getAttr(parent, "sigID", m_sigID);
    UINT32 uiValue;
    XMLSerializer::getAttr(parent, "mainType", uiValue);
    m_mainType = (CSC::DMD::CSCAPGSignalType)uiValue;
    XMLSerializer::getAttr(parent, "altType", uiValue);
    m_altType = (CSC::DMD::CSCAPGSignalType)uiValue;
    XMLSerializer::getAttr(parent, "mainRes", uiValue);
    m_mainRes = (CSC::DMD::CSCAPGResourceID)uiValue;
    XMLSerializer::getAttr(parent, "altRes", uiValue);
    m_altRes = (CSC::DMD::CSCAPGResourceID)uiValue;
}

#endif

std::string CSCApgResLinkBase::getSignalName() const
{
  return m_sSignalName;
}
