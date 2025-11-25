//**************************************************************
//
//  File: CSCAPGVarLocation.cpp
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2006
//
//  Version:     1.0
//
//  Date:        04/10/06
//
//  Author:      Tigran Babayan
//
//  Description: Implementation of CSCAPGVarLocation
//
//--------------------------------------------------------------
#include "serialization.h"
#include "CSCAPGVarLocation.h"




using namespace std;
using namespace csc;

void APGVarLocation::serialize(fbigstream& stream, bool bSave, void* pParam)
{
    if (bSave)
    {
        writeStream(stream, (unsigned int)m_loc);
        writeStream(stream, m_params);
    }
    else
    {
        //clear();
        unsigned int tmp;
        readStream(stream, tmp);
        m_loc = (APGLocation)tmp;
        readStream(stream, m_params);
     }
}

void APGVarLocation::marshal(DOMDocument* doc, DOMElement* parent, void* pParam)
{
     XMLSerializer::setAttr(parent, "location", (UINT32)m_loc);
     XMLSerializer::setAttr(parent, "params", (UINT32)m_params);
}

void APGVarLocation::unmarshal(DOMElement* parent, float fileVer, void* pParam)
{
     unsigned int uiLoc;
     XMLSerializer::getAttr(parent, "location", uiLoc);
     m_loc = (APGLocation)uiLoc;
     XMLSerializer::getAttr(parent, "params", m_params);
}
