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
//  $Workfile:   CSCApgSteeringBase.cpp $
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
//  Description:    STIL pattern APGSteering definition
//
//--------------------------------------------------------------

#include "CSCApgSteeringBase.h"
#include "serialization.h"
using namespace std;
using namespace csc;

CSCApgSteeringBase::CSCApgSteeringBase()
{
    m_sName = "";
}

CSCApgSteeringBase::CSCApgSteeringBase(CSCApgSteeringBase* pObj)
{
    m_sName = pObj->getName();
    vector<CSCApgResLinkBase*>* pResLink = pObj->getResLinks();
    vector<CSCApgResLinkBase*>::iterator iter;
    for (iter = pResLink->begin(); iter != pResLink->end(); ++iter)
    {
        m_listResLink.push_back(new CSCApgResLinkBase(*iter));
    }
}

CSCApgSteeringBase::~CSCApgSteeringBase()
{
    clear();
}

void CSCApgSteeringBase::clear()
{
    vector<CSCApgResLinkBase*>::iterator iter;
    for (iter = m_listResLink.begin(); iter != m_listResLink.end(); ++iter)
    {
        delete (*iter);
    }
    m_listResLink.clear();
}


void CSCApgSteeringBase::serialize(fbigstream& stream, bool bSave, void* pParam)
{
    if (bSave)
    {
        writeStream(stream, m_sName);
        vectorIO<CSCApgResLinkBase>::writeRef(stream, m_listResLink, pParam);
    }
    else
    {
        clear();
        readStream(stream, m_sName);
        vectorIO<CSCApgResLinkBase>::readRef(stream, m_listResLink, pParam);
    }
}

//amargary (14 March, 2008) - no XML serialization to
//avoid dependencies on libxerces-c.so for CMI
#ifndef NO_XML_SERIALIZATION

void CSCApgSteeringBase::marshal(DOMDocument* doc, DOMElement* parent, void* pParam)
{
    XMLSerializer::setAttr(parent, "name", m_sName);
    vectorXmlIO<CSCApgResLinkBase>::writeRef(doc, parent, "listResLink", m_listResLink, pParam);
}

void CSCApgSteeringBase::unmarshal(DOMElement* parent, float fileVer, void* pParam)
{
    clear();
    XMLSerializer::getAttr(parent, "name", m_sName);
    vectorXmlIO<CSCApgResLinkBase>::readRef(parent, "listResLink", m_listResLink, fileVer, pParam);
}

#endif
