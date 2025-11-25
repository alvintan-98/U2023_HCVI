#pragma once
#ifndef CSCRM_RESOURCEINFOIMPL_H_HEADER_INCLUDED
#define CSCRM_RESOURCEINFOIMPL_H_HEADER_INCLUDED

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
//  $Workfile:   CSCRM_ResourceInfoImpl.h $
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

#include "CSCBasicTypes.h"
#include "CSCInstrumentTypes.h"
#include "CSCRM_ResourceInfo.h"              //    CSCRM_ResourceInfo class
#include "CSCRM_SigSiteMapImpl.h"            //    CSCRM_SigSiteMapImpl class
#include "CSCRM_ScanChainMapImpl.h"
#include "CException.h"                      //    CSCException class
#include "testerbus/instrument/InstrumentInfo.h"

//amargary (14 March, 2008) - no XML serialization to
//avoid dependencies on libxerces-c.so for CMI
#ifndef NO_XML_SERIALIZATION
#include "XMLSerializer.h"
#endif

class CSCRM_ResMap;

//##ModelId=3EF8B32400E0
//##Documentation
//## Resource information.
class CSCRM_ResourceInfoImpl : public CSCRM_ResourceInfo
{
public:
    //##ModelId=3EF8B3260043
    //##Documentation
    //## Constructor.
    CSCRM_ResourceInfoImpl();

    //##ModelId=3EF8B326004D
    //##Documentation
    //## Destructor.
    virtual ~CSCRM_ResourceInfoImpl();

    //##Documentation
    //## Clear the content.
    void clear();

    //##ModelId=3F006B6B027E
    //##Documentation
    //## Returns Resource ID.
    virtual csc::ResID getID();

    //##ModelId=3F006B6B0292
    //##Documentation
    //## Sets Resource ID.
    void setID(csc::ResID uiResID);

    //##ModelId=3EF8B3260061
    //##Documentation
    //## Returns Slot number.
    virtual csc::Slot getSlot();

    //##ModelId=3EF8B326006C
    //##Documentation
    //## Sets Slot number.
    void setSlot(csc::Slot uiSlot);

    //##ModelId=3EF8B3260075
    //##Documentation
    //## Returns Instrument Type constant.
    virtual csc::teInstrumentType getInstrumentType();

    //##ModelId=3EF8B326007F
    //##Documentation
    //## Sets Instrument Type constant.
    void setInstrumentType(csc::teInstrumentType type);

    //##ModelId=3EF8B32600A8
    //##Documentation
    //## Returns Signal/Site map tables.
    virtual CSCRM_SigSiteMap* getTables();

    //##ModelId=3EF8B32600B2
    //##Documentation
    //## Returns Signal/Site map tables.
    CSCRM_SigSiteMapImpl* getTablesEx();

    //##ModelId=3EF8B32600BB
    //##Documentation
    //## Returns InstrumentInfo pointer.
    virtual LTXC::Core::InstrumentInfo const * getInstrumentInfo();

    //##ModelId=3EF8B32600BD
    //##Documentation
    //## Sets InstrumentInfo pointer.
    virtual void setInstrumentInfo(LTXC::Core::InstrumentInfo const * instInfo);

    //##Documentation
    //## Sets scan channel and returns scan chain number used for channel.
    virtual void addScanChannel(csc::Channel channel, bool scanIn, bool scanOut, 
        csc::UINT32 uiScanChain, csc::UINT32& uiScanBusUsed);

    //##Documentation
    //## Returns wheather channel is scan
    virtual bool isScanChannel(csc::Channel channel, bool scanIn);

    //##Documentation
    //## Returns Scan Chain table.
    virtual CSCRM_ScanChainMap* getScanChainTable();

    //##ModelId=3F006B6B02BA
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

    //##Documentation
    //## Prints the contents of the object into a stream.
    virtual void print(std::ostream& stream);

private:
    //##ModelId=3F1C2B6B01DC
    //##Documentation
    //## Resource ID.
    csc::ResID m_uiResID;

   //##ModelId=3F1C2B6B0222
    //##Documentation
    //## Slot number.
    csc::Slot m_uiSlot;

   //##ModelId=3F1C2B6B024A
    //##Documentation
    //## Instrument Type constant.
    csc::teInstrumentType m_type;

   //##ModelId=3F4A8364035E
    //##Documentation
    //## Signal/Site Maps.
    CSCRM_SigSiteMapImpl   m_Maps;

    //##Documentation
    //## Scan chain map.
    CSCRM_ScanChainMapImpl m_ScanChainMaps;

    //##ModelId=3EF8B326002F
    //##Documentation
    //## InstrumentInfo pointer.
    LTXC::Core::InstrumentInfo const * m_pInstInfo;
};

#endif    /*    CSCRM_RESOURCEINFOIMPL_H_HEADER_INCLUDED    */

