#ifndef CSCRM_SCANCHAINMAP_H_HEADER_INCLUDED
#define CSCRM_SCANCHAINMAP_H_HEADER_INCLUDED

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
//  $Workfile:   CSCRM_ScanChainMap.h $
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
//  Description:    A class representing Scan Chain mapping table. 
//
//--------------------------------------------------------------

#include <iostream>
#include "CSCBasicTypes.h"

//##Documentation
//## Scan Chain mapping table.
class CSCRM_ScanChainMap
{
public:
    //##Documentation
    //## Destructor.
    virtual ~CSCRM_ScanChainMap() {}

    //##Documentation
    //## Clear the content.
    virtual void clear() = 0;

    //##Documentation
    //## Returns wheather the map is empty.
    virtual bool isEmpty() = 0;

    //##Documentation
    //## Sets scan channel and returns scan chain number used for channel.
    virtual void addScanChannel(csc::Channel channel, bool scanIn, bool scanOut, 
        csc::UINT32 uiScanChain, csc::UINT32& uiScanBusUsed) = 0;

    //##Documentation
    //## Returns wheather channel is scan
    virtual bool isScanChannel(csc::Channel channel, bool scanIn) = 0;

    //##Documentation
    //## Returns number of scan buses.
    virtual csc::UINT32 getScanBusCount(csc::UINT32 uiVMC) = 0;

    //##Documentation
    //## Returns scan chain number using scan bus.
    virtual csc::UINT32 getScanChain(csc::UINT32 uiVMC, csc::UINT32 uiScanBus) = 0;

    //##Documentation
    //## Returns bus, scan in/scan out flags for specified channel if channel is a 
    //## scan channel, otherwise returns false.
    virtual bool getChannelScanBus(csc::Channel channel, csc::UINT32& uiBus, 
        bool& bScanIn, bool& bScanOut) = 0;

    virtual bool getChannelScanId(csc::Channel channel, csc::UINT32& uiScanId) = 0;

    //##Documentation
    //## Creates scan buffer.
    virtual csc::UINT32* createScanBuf(csc::UINT32 scanBufSize) = 0;

    //##Documentation
    //## Returns scan buffer.
    virtual csc::UINT32* getScanBuf() = 0;

    //##Documentation
    //## Prints the contents of the object into a stream.
    virtual void print(std::ostream& stream) = 0;
};

#endif    /*    CSCRM_SCANCHAINMAP_H_HEADER_INCLUDED    */

