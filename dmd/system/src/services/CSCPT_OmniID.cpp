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
//  $Workfile:   CSCPT_OmniID.cpp $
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
//  Description:    Structure representing DPIN96 Omni identificator.
//
//--------------------------------------------------------------

#include "CSCPT_OmniID.h"
#include "serialization.h"
using namespace std;
using namespace csc;

void CSCPT_OmniID::serialize(fbigstream& stream, bool bSave, void* pParam)
{
    if (bSave)
    {
        writeStream(stream, m_resID);
        writeStream(stream, m_uiOmni);
    }
    else
    {
        clear();
        readStream(stream, m_resID);
        readStream(stream, m_uiOmni);
    }
}

void CSCPT_OmniID::marshal(DOMDocument* doc, DOMElement* parent, void* pParam)
{
    XMLSerializer::setAttr(parent, "resID", m_resID);    
    XMLSerializer::setAttr(parent, "Omni", m_uiOmni);    
}

void CSCPT_OmniID::unmarshal(DOMElement* parent, float fileVer, void* pParam)
{
    clear();
    XMLSerializer::getAttr(parent, "resID", m_resID);    
    XMLSerializer::getAttr(parent, "Omni", m_uiOmni);    
}



