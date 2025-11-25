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
//  $Workfile:   CSCRM_ResourceInfoImpl.cpp $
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
//  Description:    A class representing Resource Information in Resource Map. 
//
//--------------------------------------------------------------

#include "CSCRM_ResourceInfoImpl.h"          //    CSCRM_ResourceInfoImpl class
#include "CSCRM_InstrumentTypeInfoImpl.h"    //    CSCRM_InstrumentTypeInfoImpl class
#include "serialization.h"                   //    stream serialization operations
using namespace csc;
using namespace std;
using namespace LTXC;

//##ModelId=3EF8B3260043
CSCRM_ResourceInfoImpl::CSCRM_ResourceInfoImpl() :
  m_uiResID(0), m_uiSlot(0),
  m_type(keInstrumentType_Unknown), m_pInstInfo(0)
{
}

//##ModelId=3EF8B326004D
CSCRM_ResourceInfoImpl::~CSCRM_ResourceInfoImpl()
{
    clear();
}

void CSCRM_ResourceInfoImpl::clear()
{
    m_uiResID = 0;
    m_uiSlot = 0;
    m_type = keInstrumentType_Unknown;
    m_Maps.clear();
    m_ScanChainMaps.clear();
}

//##ModelId=3F006B6B027E
ResID CSCRM_ResourceInfoImpl::getID()
{
    return m_uiResID;
}

//##ModelId=3F006B6B0292
void CSCRM_ResourceInfoImpl::setID(ResID uiResID)
{
    m_uiResID = uiResID;
}

//##ModelId=3EF8B3260061
Slot CSCRM_ResourceInfoImpl::getSlot()
{
    return m_uiSlot;
}

//##ModelId=3EF8B326006C
void CSCRM_ResourceInfoImpl::setSlot(Slot uiSlot)
{
    m_uiSlot = uiSlot;
}

//##ModelId=3EF8B3260075
teInstrumentType CSCRM_ResourceInfoImpl::getInstrumentType()
{
    return m_type;
}

//##ModelId=3EF8B326007F
void CSCRM_ResourceInfoImpl::setInstrumentType(teInstrumentType type)
{
    m_type = type;
}

//##ModelId=3EF8B32600A8
CSCRM_SigSiteMap* CSCRM_ResourceInfoImpl::getTables()
{
    return &m_Maps;
}

//##ModelId=3EF8B32600B2
CSCRM_SigSiteMapImpl* CSCRM_ResourceInfoImpl::getTablesEx()
{
    return &m_Maps;
}

CSCRM_ScanChainMap* CSCRM_ResourceInfoImpl::getScanChainTable()
{
    return &m_ScanChainMaps;
}

//##ModelId=3EF8B32600BB
Core::InstrumentInfo const * CSCRM_ResourceInfoImpl::getInstrumentInfo()
{
    return m_pInstInfo;
}

//##ModelId=3EF8B32600BD
void CSCRM_ResourceInfoImpl::setInstrumentInfo(Core::InstrumentInfo const * instInfo)
{
    m_pInstInfo = instInfo;
}

void CSCRM_ResourceInfoImpl::addScanChannel(Channel channel, bool scanIn, bool scanOut, 
    UINT32 uiScanChain, UINT32& uiScanBusUsed)
{
    m_ScanChainMaps.addScanChannel(channel, scanIn, scanOut, uiScanChain, uiScanBusUsed);
}

bool CSCRM_ResourceInfoImpl::isScanChannel(Channel channel, bool scanIn)
{
    return m_ScanChainMaps.isScanChannel(channel, scanIn);
}

//##ModelId=3F006B6B02BA
void CSCRM_ResourceInfoImpl::serialize(iostream& stream, bool bSave, void* pParam)
{
    if (bSave)
    {
        writeStream(stream, m_uiResID);
        writeStream(stream, m_uiSlot);
        writeStream(stream, (UINT32)m_type);
    }
    else
    {
        readStream(stream, m_uiResID);
        readStream(stream, m_uiSlot);
        UINT32 uiType;
        readStream(stream, uiType);
        m_type = (teInstrumentType)uiType;
    }
    m_Maps.serialize(stream, bSave, pParam);
    m_ScanChainMaps.serialize(stream, bSave, pParam);
}

//amargary (14 March, 2008) - no XML serialization to
//avoid dependencies on libxerces-c.so for CMI
#ifndef NO_XML_SERIALIZATION

void CSCRM_ResourceInfoImpl::marshal(DOMDocument* doc, DOMElement* parent, void* pParam)
{
    XMLSerializer::setAttr(parent, "resId", m_uiResID);
    XMLSerializer::setAttr(parent, "slot", m_uiSlot);
    XMLSerializer::setAttr(parent, "type", (UINT32)m_type);
    m_Maps.marshal(doc, parent, pParam);
    m_ScanChainMaps.marshal(doc, parent, pParam);
}

void CSCRM_ResourceInfoImpl::unmarshal(DOMElement* parent, float fileVer, void* pParam)
{
    clear();
    XMLSerializer::getAttr(parent, "resId", m_uiResID);
    XMLSerializer::getAttr(parent, "slot", m_uiSlot);
    UINT32 uiType;
    XMLSerializer::getAttr(parent, "type", uiType);
    m_type = (teInstrumentType)uiType;
    m_Maps.unmarshal(parent, fileVer, pParam);
    m_ScanChainMaps.unmarshal(parent, fileVer, pParam);
}

#endif

void CSCRM_ResourceInfoImpl::print(std::ostream& stream)
{
    stream << "\t\tID = \"" << m_uiResID << "\";" << endl;
    stream << "\t\tSlot = \"" << m_uiSlot << "\";" << endl;
    stream << "\t\tType = \"" << (UINT32)m_type << "\";" << endl;
    stream << "\t\tMaps {" << endl;
    m_Maps.print(stream);
    m_ScanChainMaps.print(stream);
    stream << "\t\t}" << endl;
}




