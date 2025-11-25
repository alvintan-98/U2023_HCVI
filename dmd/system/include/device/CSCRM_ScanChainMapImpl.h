#ifndef CSCRM_ScanChainMapImplIMPL_H_HEADER_INCLUDED
#define CSCRM_ScanChainMapImplIMPL_H_HEADER_INCLUDED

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
//  $Workfile:   CSCRM_ScanChainMapImpl.h $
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

//amargary (14 March, 2008)

#include "CSCRM_ScanChainMap.h"

//amargary (14 March, 2008) - no XML serialization to
//avoid dependencies on libxerces-c.so for CMI
#ifndef NO_XML_SERIALIZATION
	#include "XMLSerializer.h"
#endif

//amargary (14 March, 2008), vector is unfedined if "XMLSerializer.h" is not included

#include "fbigstream.h"

//##Documentation
//## Scan Chain mapping table.
class CSCRM_ScanChainMapImpl : public CSCRM_ScanChainMap
{
public:
    //##Documentation
    //## Constructor.
    CSCRM_ScanChainMapImpl();

    //##Documentation
    //## Destructor.
    virtual ~CSCRM_ScanChainMapImpl();

    //##Documentation
    //## Clear the content.
    virtual void clear();

    //##Documentation
    //## Returns wheather the map is empty.
    virtual bool isEmpty();

    //##Documentation
    //## Sets scan channel and returns scan chain number used for channel.
    virtual void addScanChannel(csc::Channel channel, bool scanIn, bool scanOut, 
        csc::UINT32 uiScanChain, csc::UINT32& uiScanBusUsed);

    // Sets scan channel and returns scan bus used used for channel.
    // Applies only to 3-bit scan bus allocation for parallel DSPSend
    virtual void addDspScanChannel(csc::Channel channel, csc::UINT32 uiScanBit, csc::UINT32 uiScanChain, csc::UINT32& uiScanBusUsed);

    //##Documentation
    //## Returns wheather channel is scan.
    virtual bool isScanChannel(csc::Channel channel, bool scanIn);

    //##Documentation
    //## Returns number of scan buses.
    virtual csc::UINT32 getScanBusCount(csc::UINT32 uiVMC);

    //##Documentation
    //## Returns scan chain number using scan bus.
    virtual csc::UINT32 getScanChain(csc::UINT32 uiVMC, csc::UINT32 uiScanBus);

    //##Documentation
    //## Returns bus, scan in/scan out flags for specified channel if channel is a 
    //## scan channel, otherwise returns false.
    virtual bool getChannelScanBus(csc::Channel channel, csc::UINT32& uiBus, 
        bool& bScanIn, bool& bScanOut);

    virtual bool getChannelScanId(csc::Channel channel, csc::UINT32& uiScanId);

    //##Documentation
    //## Creates scan buffer.
    virtual csc::UINT32* createScanBuf(csc::UINT32 scanBufSize);

    //##Documentation
    //## Returns scan buffer.
    virtual csc::UINT32* getScanBuf();

    //##Documentation
    //## Serializes the object into a stream.
    virtual void serialize(std::iostream& stream, bool bSave, void* pParam);

    //##Documentation
    //## Serializes the object into a stream.
    virtual void serialize(fbigstream& stream, bool bSave, void* pParam);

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
    //##Documentation
    //## Returns list of scan chains for specifed VMC.
    std::vector<csc::UINT32>* getScanBusToChainList(csc::UINT uiVMC);

    //##Documentation
    //## Channel to scan bus map.
    std::map<csc::Channel, csc::UINT32> m_mapChanToScanBus;

    //##Documentation
    //## List of scan chain used for VMC0.
    std::vector<csc::UINT32> m_listScanBusToChain0;

    //##Documentation
    //## List of scan chain used for VMC1.
    std::vector<csc::UINT32> m_listScanBusToChain1;

    //##Documentation
    //## Scan buffer.
    csc::UINT32* m_scanBuf;

    //##Documentation
    //## Searches for scan chain.
    bool findScanChain(std::vector<csc::UINT32>& listScanChain, 
        csc::UINT32 uiScanChain, csc::UINT32& uiScanBus);

};

#endif    /*    CSCRM_ScanChainMapImplIMPL_H_HEADER_INCLUDED    */

