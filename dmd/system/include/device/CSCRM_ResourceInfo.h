#pragma once
#ifndef CSCRM_RESOURCEINFO_H_HEADER_INCLUDED
#define CSCRM_RESOURCEINFO_H_HEADER_INCLUDED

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
//  $Workfile:   CSCRM_ResourceInfo.h $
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

#include "CSCInstrumentTypes.h"
#include "CSCRM_SigSiteMap.h"                //    CSCRM_SigSiteMap class
#include "CSCRM_ScanChainMap.h"
#include "testerbus/instrument/InstrumentInfo.h"

//##ModelId=3EF8B32400CC
//##Documentation
//## Resource information.
class CSCRM_ResourceInfo
{
public:
    virtual ~CSCRM_ResourceInfo() {}

    //##ModelId=3F006B6B01C9
    //##Documentation
    //## Returns Resource ID.
    virtual csc::ResID getID() = 0;

    //##ModelId=3EF8B3250396
    //##Documentation
    //## Returns Slot number.
    virtual csc::Slot getSlot() = 0;

    //##ModelId=3EF8B325039F
    //##Documentation
    //## Returns Instrument Type constant.
    virtual csc::teInstrumentType getInstrumentType() = 0;

    //##ModelId=3EF8B32503A1
    //##Documentation
    //## Returns Signal/Site map tables.
    virtual CSCRM_SigSiteMap* getTables() = 0;

    //##ModelId=3EF8B32503AA
    //##Documentation
    //## Returns InstrumentInfo pointer.
    virtual LTXC::Core::InstrumentInfo const * getInstrumentInfo() = 0;

    //##ModelId=3EF8B32503AC
    //##Documentation
    //## Sets InstrumentInfo pointer.
    virtual void setInstrumentInfo(LTXC::Core::InstrumentInfo const *instInfo) = 0;

    //##Documentation
    //## Sets scan channel and returns scan chain number used for channel.
    virtual void addScanChannel(csc::Channel channel, bool scanIn, bool scanOut, 
        csc::UINT32 uiScanChain, csc::UINT32& uiScanBusUsed) = 0;

    //##Documentation
    //## Returns wheather channel is scan
    virtual bool isScanChannel(csc::Channel channel, bool scanIn) = 0;

    //##Documentation
    //## Returns Scan Chain table.
    virtual CSCRM_ScanChainMap* getScanChainTable() = 0;

    //##ModelId=3F006B6B01DD
    //##Documentation
    //## Serializes the object into a stream.
    //virtual void serialize(std::iostream& stream, bool bSave, void* pParam) = 0;
};

#endif    /*    CSCRM_RESOURCEINFO_H_HEADER_INCLUDED    */

