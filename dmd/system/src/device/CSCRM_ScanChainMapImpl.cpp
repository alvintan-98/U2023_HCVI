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

#include "CSCRM_ScanChainMapImpl.h"

//amargary (14 March, 2008) - no XML serialization to
//avoid dependencies on libxerces-c.so for CMI
#ifndef NO_XML_SERIALIZATION
#endif

//amargary (14 March, 2008)
#include "CSCGenericException.h"
#include "serialization.h"

using namespace csc;
using namespace std;

CSCRM_ScanChainMapImpl::CSCRM_ScanChainMapImpl() : CSCRM_ScanChainMap()
{
    m_scanBuf = 0;
}

CSCRM_ScanChainMapImpl::~CSCRM_ScanChainMapImpl()
{
    clear();
}

void CSCRM_ScanChainMapImpl::clear()
{
    m_mapChanToScanBus.clear();
    m_listScanBusToChain0.clear();
    m_listScanBusToChain1.clear();
    if (m_scanBuf)
    {
        delete[] m_scanBuf;
        m_scanBuf = 0;
    }
}

bool CSCRM_ScanChainMapImpl::isEmpty()
{
    return (m_mapChanToScanBus.empty() && 
        m_listScanBusToChain0.empty() && 
        m_listScanBusToChain1.empty());
}

vector<UINT32>* CSCRM_ScanChainMapImpl::getScanBusToChainList(UINT uiVMC)
{
    if (uiVMC == 0)
    {
        return &m_listScanBusToChain0;
    }
    else
    {
        return &m_listScanBusToChain1;
    }
}

bool CSCRM_ScanChainMapImpl::findScanChain(vector<UINT32>& listScanChain, UINT32 uiScanChain, UINT32& uiScanBus)
{
    vector<UINT32>::iterator iter = listScanChain.begin();
    uiScanBus = 0;
    while (iter != listScanChain.end() && *iter != uiScanChain)
    {
        ++uiScanBus;
        ++iter;
    }
    return (iter != listScanChain.end());
}

void CSCRM_ScanChainMapImpl::addScanChannel(Channel channel, bool scanIn, bool scanOut, 
    UINT32 uiScanChain, UINT32& uiScanBusUsed)
{
    vector<UINT32>* pListScanBusToChain = getScanBusToChainList(channel / 48);
    uiScanBusUsed = pListScanBusToChain->size();
    map<Channel, UINT32>::iterator iter = m_mapChanToScanBus.find(channel);
    if (iter == m_mapChanToScanBus.end())
    {
        UINT32 uiScanBus;
        if (!findScanChain(*pListScanBusToChain, uiScanChain, uiScanBus))
        {
            uiScanBus = pListScanBusToChain->size();
            pListScanBusToChain->push_back(uiScanChain);
            uiScanBusUsed++;
        }
        //TB
        uiScanBus = ((uiScanBus & 0x8) << 2) | (uiScanBus & 0x7);

        // Include dsp routing bits for new 32M/64M firmware.  The DPIN96Type layer masks out either the new or
        // legacy bits before loading data into the hardware.  That way, the ScanIn and ScanOut bits in the
        // cache can still be used to determine if a pin is scanIn or scanOut ( see isScanChannel() ).
        if (scanIn)
        {
            uiScanBus |= 0x08;
            uiScanBus |= 0x01000;               // scan routing for new 32M/64M firmware; masked out later if using legacy routing
        }
        if (scanOut)
        {
            uiScanBus |= 0x10;
            uiScanBus |= 0x23000;               // scan routing for new 32M/64M firmware; masked out later if using legacy routing
        }
        m_mapChanToScanBus[channel] = uiScanBus;
//cout << "Channel " << channel << " = scan bus " << uiScanBus << " = scan chain " << uiScanChain << endl;
    }
    else
    {        
        if (scanIn)
        {
            iter->second |= 0x08;
            iter->second |= 0x01000;            // scan routing for new 32M/64M firmware; masked out later if using legacy routing
        }
        if (scanOut)
        {
            iter->second |= 0x10;
            iter->second |= 0x23000;            // scan routing for new 32M/64M firmware; masked out later if using legacy routing
        }
//cout << "Channel " << channel << " = scan bus " << iter->second << endl;
    }
}

void CSCRM_ScanChainMapImpl::addDspScanChannel(Channel channel, UINT32 uiScanBit, UINT32 uiScanChain, UINT32& uiScanBusUsed)
{
    vector<UINT32>* pListScanBusToChain = getScanBusToChainList(channel / 48);
    if (!findScanChain(*pListScanBusToChain, uiScanChain, uiScanBusUsed))
    {
        uiScanBusUsed = pListScanBusToChain->size();
        pListScanBusToChain->push_back(uiScanChain);
    }
    UINT32 scanId = ((uiScanBusUsed & 0x8) << 2) | (uiScanBusUsed & 0x7) | ((uiScanBit + 1) << 8);

    // Add dsp routing for new 32M/64M firmware.  The DPIN96Type layer masks out either the new or legacy routing
    // bits before loading data into the hardware.
    switch (uiScanBit) {
        case 0: scanId |= 0x01000; break;
        case 1: scanId |= 0x02000; break;
        case 2: scanId |= 0x03000; break;
        default: break;
    }
    m_mapChanToScanBus[channel] = scanId;
}

bool CSCRM_ScanChainMapImpl::isScanChannel(Channel channel, bool scanIn)
{
    map<Channel, UINT32>::iterator iter = m_mapChanToScanBus.find(channel);
    if (iter != m_mapChanToScanBus.end())
    {
        if (scanIn)
        {
            return (iter->second & 0x08);
        }
        else
        {
            return (iter->second & 0x10);
        }
    }
    return false;
}

UINT32 CSCRM_ScanChainMapImpl::getScanBusCount(UINT32 uiVMC)
{
    vector<UINT32>* pListScanBusToChain = getScanBusToChainList(uiVMC);
    return pListScanBusToChain->size();
}

UINT32 CSCRM_ScanChainMapImpl::getScanChain(UINT32 uiVMC, UINT32 uiScanBus)
{
    vector<UINT32>* pListScanBusToChain = getScanBusToChainList(uiVMC);
    if (uiScanBus < pListScanBusToChain->size())
    {
        return (*pListScanBusToChain)[uiScanBus];
    }
    else
    {
        CSCErrorInvalidParam e("Invalid parameter");
        e.setFormattedMessage(e.getFormat(), "Pattern number is invalid");
        THROW_FORMAT(e);
    }
}

bool CSCRM_ScanChainMapImpl::getChannelScanBus(Channel channel, UINT32& uiBus, 
    bool& bScanIn, bool& bScanOut)
{
    map<Channel, UINT32>::const_iterator iter;
    iter = m_mapChanToScanBus.find(channel);
    if (iter != m_mapChanToScanBus.end())
    {
        bScanIn = (iter->second & 0x08);
        bScanOut = (iter->second & 0x10);
        //TB
        uiBus = ((iter->second & 0x20) >> 2) | (iter->second & 0x07);
        return true;
    }
    return false;
}

bool CSCRM_ScanChainMapImpl::getChannelScanId(Channel channel, UINT32& uiScanId)
{
    map<Channel, UINT32>::const_iterator iter;
    iter = m_mapChanToScanBus.find(channel);
    if (iter != m_mapChanToScanBus.end())
    {
      uiScanId = iter->second;
      return true;
    }
    return false;
}


UINT32* CSCRM_ScanChainMapImpl::createScanBuf(UINT32 scanBufSize)
{
    if (m_scanBuf)
    {
        delete[] m_scanBuf;
    }
    m_scanBuf = new UINT32[scanBufSize];
    return m_scanBuf;
}

UINT32* CSCRM_ScanChainMapImpl::getScanBuf()
{
    return m_scanBuf;
}

void CSCRM_ScanChainMapImpl::serialize(iostream& stream, bool bSave, void* pParam)
{
    if (bSave)
    {
        vectorIO<UINT32>::writeValue(stream, m_listScanBusToChain0);
        vectorIO<UINT32>::writeValue(stream, m_listScanBusToChain1);
        mapIO<Channel, UINT32>::writeValueToValue(stream, m_mapChanToScanBus);
    }
    else
    {
        clear();
        vectorIO<UINT32>::readValue(stream, m_listScanBusToChain0);
        vectorIO<UINT32>::readValue(stream, m_listScanBusToChain1);
        mapIO<Channel, UINT32>::readValueToValue(stream, m_mapChanToScanBus);
    }
}

void CSCRM_ScanChainMapImpl::serialize(fbigstream& stream, bool bSave, void* pParam)
{
    if (bSave)
    {
        vectorIO<UINT32>::writeValue(stream, m_listScanBusToChain0);
        vectorIO<UINT32>::writeValue(stream, m_listScanBusToChain1);
        mapIO<Channel, UINT32>::writeValueToValue(stream, m_mapChanToScanBus);
    }
    else
    {
        clear();
        vectorIO<UINT32>::readValue(stream, m_listScanBusToChain0);
        vectorIO<UINT32>::readValue(stream, m_listScanBusToChain1);
        mapIO<Channel, UINT32>::readValueToValue(stream, m_mapChanToScanBus);
    }
}

//amargary (14 March, 2008) - no XML serialization to
//avoid dependencies on libxerces-c.so for CMI
#ifndef NO_XML_SERIALIZATION

void CSCRM_ScanChainMapImpl::marshal(DOMDocument* doc, DOMElement* parent, void* pParam)
{
    vectorXmlIO<UINT32>::writeValue(doc, parent, "busToChain0", m_listScanBusToChain0);
    vectorXmlIO<UINT32>::writeValue(doc, parent, "busToChain1", m_listScanBusToChain1);
    mapXmlIO<Channel, UINT32>::writeValueToValue(doc, parent, "chanToBus", m_mapChanToScanBus);
}

void CSCRM_ScanChainMapImpl::unmarshal(DOMElement* parent, float fileVer, void* pParam)
{
    clear();
    vectorXmlIO<UINT32>::readValue(parent, "busToChain0", m_listScanBusToChain0);
    vectorXmlIO<UINT32>::readValue(parent, "busToChain1", m_listScanBusToChain1);
    mapXmlIO<Channel, UINT32>::readValueToValue(parent, "chanToBus", m_mapChanToScanBus);
}
#endif
void CSCRM_ScanChainMapImpl::print(ostream& stream)
{
    stream << "\t\t\tChannel to scan bus {" << endl;
    map<Channel, UINT32>::iterator iterCh;
    for (iterCh = m_mapChanToScanBus.begin(); iterCh != m_mapChanToScanBus.end(); ++iterCh)
    {
        stream << "\t\t\t\tChannel " << iterCh->first << " = scan bus " << iterCh->second << endl;
    }
    stream << "\t\t\t}" << endl;

    stream << "\t\t\tBus to scan chain {" << endl;
    vector<UINT32>::iterator iterBus;
    UINT32 uiIndex;
    for (uiIndex = 0, iterBus = m_listScanBusToChain0.begin(); iterBus != m_listScanBusToChain0.end(); ++iterBus)
    {
        stream << "\t\t\t\tVMC0, Scan bus " << uiIndex << " = scan chain " << *iterBus << endl;
        ++uiIndex;
    }
    for (uiIndex = 0, iterBus = m_listScanBusToChain1.begin(); iterBus != m_listScanBusToChain1.end(); ++iterBus)
    {
        stream << "\t\t\t\tVMC1, Scan bus " << uiIndex << " = scan chain " << *iterBus << endl;
        ++uiIndex;
    }
    stream << "\t\t\t}" << endl;
}


