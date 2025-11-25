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
//  $Workfile:   CSCRM_ResMap.h $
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
//  Description:    A class representing Resource Map. 
//
//--------------------------------------------------------------

#include "CSCRM_ResMap.h"                    //    CSCRM_ResMap class
#include "CSCGenericException.h"             //    generic exceptions
#include "serialization.h"                   //    stream serialization operations
#include "idTranslations.h"                  //    ID translations
using namespace csc;
using namespace std;
using namespace CSC::DMD;


//##ModelId=3F4A836401B2
CSCRM_ResMap    CSCRM_ResMap::m_Instance;

//##ModelId=3F133C2A0167
CSCRM_ResMap*  CSCRM_ResMap::getInterface() 
{
    return &m_Instance;
}

//##ModelId=3EF8B32403D0
CSCRM_ResMap::CSCRM_ResMap()
{
    m_uiResourceCount = 0;
    m_uiSiteCount = 0;
    m_uiChassisCount = 0;
    m_uiSlotCount = 0;
    m_arrResources = 0;
    m_arrSiteResMap = 0;
    m_arrLocations = 0;
    m_arrQualifiedSites = 0;
    m_uiScanMode = 0;
    m_uiScanChain = 0;
}

//##ModelId=3F0362F703BE
CSCRM_ResMap::~CSCRM_ResMap()
{
    clear();
}

//##ModelId=3F171FEF01AD
void    CSCRM_ResMap::init(UINT32 uiResourceCount, UINT32 uiSiteCount, 
                           UINT32 uiChassisCount, UINT32 uiSlotCount)
{
    if (uiResourceCount > 0 && uiSiteCount > 0 && 
        uiChassisCount > 0 && uiSlotCount > 0)
    {
#if 0
		printf( "\t#### CSCRM_ResMap::init ( res count %4d : site %4d : chassis count %3d : slot count %3d\n", 
				(int)uiResourceCount, (int)uiSiteCount, (int)uiChassisCount, (int)uiSlotCount );
#endif

        clear();
        m_uiResourceCount = uiResourceCount;
        m_uiSiteCount = uiSiteCount;
        m_uiChassisCount = uiChassisCount;
        m_uiSlotCount = uiSlotCount;
        //  create m_arrResources table
        m_arrResources = new CSCRM_ResourceInfoImpl*[m_uiResourceCount * uiChassisCount];
        memset(m_arrResources, 0, m_uiResourceCount * uiChassisCount * sizeof(CSCRM_ResourceInfoImpl*));
        //  create m_arrSiteResMap table
        m_arrSiteResMap = new CSCRM_SigChannelPairsImpl*[m_uiSiteCount * m_uiResourceCount];
        memset(m_arrSiteResMap, 0, m_uiSiteCount * m_uiResourceCount *
                                    sizeof(CSCRM_SigChannelPairsImpl*));
        //  create m_arrLocations table
        m_arrLocations = new CSCRM_ResourceInfoImpl*[m_uiChassisCount * m_uiSlotCount];
        memset(m_arrLocations, 0, m_uiChassisCount * m_uiSlotCount *
                                    sizeof(CSCRM_ResourceInfoImpl*));
        //  create m_arrQulifiedSites array
        m_arrQualifiedSites = new char[m_uiSiteCount];
        memset(m_arrQualifiedSites, 0, m_uiSiteCount);
    }
    else
    {
        CSCErrorInvalidParam e("Invalid parameter (init)");
        if (uiResourceCount == 0)
        {
            e.setFormattedMessage(e.getFormat(), "Resource count can't be zero");
        }
        else
        if (uiSiteCount == 0)
        {
            e.setFormattedMessage(e.getFormat(), "Site count can't be zero");
        }
        else
        if (uiChassisCount == 0)
        {
            e.setFormattedMessage(e.getFormat(), "Chassis count can't be zero");
        }
        else
        if (uiSlotCount == 0)
        {
            e.setFormattedMessage(e.getFormat(), "Slot count can't be zero");
        }        
        THROW_FORMAT(e);
    }
}

//##ModelId=3EF8B3250008
void CSCRM_ResMap::clear()
{
    m_setJobInstrTypes.clear();
    m_listQualifiedSites.clear();
    if (m_arrQualifiedSites)
    {
        delete[] m_arrQualifiedSites;
        m_arrQualifiedSites = 0;
    }
    //  clear m_arrResources table
    if (m_arrResources)
    {
        CSCRM_ResourceInfoImpl** ppResourceInfo = m_arrResources;
        UINT32 uiCount = m_uiResourceCount;
        while (uiCount)
        {
            delete (*ppResourceInfo);
            ++ppResourceInfo;
            --uiCount;
        }
        delete[] m_arrResources;
        m_arrResources = 0;
    }
    //  clear m_mapInstrumentTypes map
    vector<CSCRM_InstrumentTypeInfoImpl*>::iterator iter;
    for (iter = m_arrInstrumentTypes.begin(); iter != m_arrInstrumentTypes.end(); ++iter)
    {
        delete (*iter);
    }
    m_arrInstrumentTypes.clear();
    m_mapInstrumentTypes.clear();
    //  clear m_arrSiteResMap table
    if (m_arrSiteResMap)
    {
        CSCRM_SigChannelPairsImpl**  ppSiteResInfo = m_arrSiteResMap;
        UINT32 uiCount = m_uiSiteCount * m_uiResourceCount;
        while (uiCount)
        {
            if (*ppSiteResInfo)
            {
                delete (*ppSiteResInfo);
            }
            ++ppSiteResInfo;
            --uiCount;
        }
        delete[] m_arrSiteResMap;
        m_arrSiteResMap = 0;
    }
    //  clear m_arrLocations table
    if (m_arrLocations)
    {
        delete[] m_arrLocations;
        m_arrLocations = 0;
    }
    m_uiResourceCount = 0;
    m_uiSiteCount = 0;
    m_uiChassisCount = 0;
    m_uiSlotCount = 0;
    m_uiScanMode = 0;
    m_uiScanChain = 0;
}

//##ModelId=
void  CSCRM_ResMap::clearScanConfig()
{
    m_uiScanMode = 0;
    m_uiScanChain = 0;
    m_mapSigToScanChain.clear();
    m_mapSigOutToScanChain.clear();

    //  clear scan chain map for all the entries in m_arrResources table
    if (m_arrResources)
    {
        CSCRM_ResourceInfoImpl** ppResourceInfo = m_arrResources;
        UINT32 uiCount = m_uiResourceCount;
        while (uiCount)
        {
            (*ppResourceInfo)->getScanChainTable()->clear();
            ++ppResourceInfo;
            --uiCount;
        }
    }
}

//##ModelId=3EF8B3250011
UINT32 CSCRM_ResMap::getResourceCount()
{
    return m_uiResourceCount;
}

//##ModelId=3EF8B325001C
UINT32 CSCRM_ResMap::getSiteCount()
{
    return m_uiSiteCount;
}

//##ModelId=3F006B6A03C6
UINT32 CSCRM_ResMap::getChassisCount()
{
    return m_uiChassisCount;
}

//##ModelId=3F006B6A03E4
UINT32 CSCRM_ResMap::getSlotCount()
{
    return m_uiSlotCount;
}

//##ModelId=3F12E11E005A
void CSCRM_ResMap::setQualifiedSite(Site uiSite, bool bQualified)
{
    if (uiSite < m_uiSiteCount)
    {
        if (m_arrQualifiedSites[uiSite] != bQualified)
        {
            m_arrQualifiedSites[uiSite] = bQualified;
            if (bQualified)
            {
                m_listQualifiedSites.push_back(uiSite);
            }
            else
            {
                vector<Site>::iterator iter = m_listQualifiedSites.begin();
                while (iter != m_listQualifiedSites.end() && (*iter) != uiSite)
                {
                    ++iter;
                }
                if (iter != m_listQualifiedSites.end())
                {
                    m_listQualifiedSites.erase(iter);
                }
            }
        }
    }
    else
    {
        CSCErrorSiteOutOfRangeException e("Site number is out of bounds");
        e.setFormattedMessage(e.getFormat(), uiSite, 0, m_uiSiteCount - 1);
        THROW_FORMAT(e);
    }
}

//##ModelId=3F12E11E028B
bool CSCRM_ResMap::isQualifiedSite(Site uiSite)
{
    if (uiSite < m_uiSiteCount)
    {
        return m_arrQualifiedSites[uiSite];
    }
    else
    {
        CSCErrorSiteOutOfRangeException e("Site number is out of bounds");
        e.setFormattedMessage(e.getFormat(), uiSite, 0, m_uiSiteCount - 1);
        THROW_FORMAT(e);
    }
}

//##ModelId=3F171FEF02CF
vector<Site>* CSCRM_ResMap::getQualifiedSites()
{
    return &m_listQualifiedSites;
}

//##ModelId=3EF8B3250025
void CSCRM_ResMap::addInstrumentType(teInstrumentType type, 
                                  UINT32 uiSigGroupCount, UINT32 uiUserSigMapStart,
                                  UINT32 uiChannelCount)

{
    if (m_mapInstrumentTypes.find(type) == m_mapInstrumentTypes.end())
    {
        CSCRM_InstrumentTypeInfoImpl* pInstrType = new CSCRM_InstrumentTypeInfoImpl(uiUserSigMapStart, uiUserSigMapStart + uiSigGroupCount, m_uiSiteCount);
        pInstrType->setType(type);
        pInstrType->setChannelCount(uiChannelCount);
        m_arrInstrumentTypes.push_back(pInstrType);
        m_mapInstrumentTypes[type] = pInstrType;
    }
/*    else
    {
        CSCErrorDuplicateInstrumentID e("Duplicate instrument type ID");
        e.setFormattedMessage(e.getFormat(), type);
        THROW_FORMAT(e);
    }*/
}

//##ModelId=3EF8B325004C
void CSCRM_ResMap::addResource(ResID uiResID, teInstrumentType type, Slot uiSlot)
{
    if (uiSlot < m_uiChassisCount * m_uiSlotCount)
    {
        //  delete resource ID upper word (instrument type id)
        UINT32 uiBoardNo = (uiResID & 0xFF);

#if 0
		printf( "\t#### addResource ( resid %8x : instr %4x : slot %3d : BdNum %2d\n", 
				(int)uiResID, (int)type, (int)uiSlot, (int)uiBoardNo );
#endif

        if (m_arrResources[uiBoardNo] == 0)
        {
            map<teInstrumentType, CSCRM_InstrumentTypeInfoImpl*>::iterator iter;
            iter = m_mapInstrumentTypes.find(type);
            if (iter != m_mapInstrumentTypes.end())
            {
                //  add resource ID to CSCRM_InstrumentTypeInfoImpl object
                iter->second->addResourceID(uiResID);
                //  add resource info m_arrResources
                CSCRM_ResourceInfoImpl* pResourceInfo = new CSCRM_ResourceInfoImpl();
                pResourceInfo->setID(uiResID);
                pResourceInfo->setInstrumentType(type);
                pResourceInfo->setSlot(uiSlot);
                m_arrResources[uiBoardNo] = pResourceInfo;
                //  add pointer to the resource in m_arrLocations
                m_arrLocations[uiSlot] = pResourceInfo;
                if (m_setJobInstrTypes.find(type) == m_setJobInstrTypes.end())
                {
                    m_setJobInstrTypes.insert(type);
                }
            }
            else
            {
                CSCErrorUnknownInstrumentType e("Unknown instrument type");
                e.setFormattedMessage(e.getFormat(), type);
                THROW_FORMAT(e);
            }
        }
        else
        {
            CSCErrorDuplicateResourceID e("Duplicate resource ID");
            e.setFormattedMessage(e.getFormat(), m_arrResources[uiBoardNo]->getID());
            THROW_FORMAT(e);
        }
    }
    else
    {
        CSCErrorInvalidLocation e("Invalid location");
        e.setFormattedMessage(e.getFormat(), uiSlot);
        THROW_FORMAT(e);
    }
}

//##ModelId=3EF8B3250074
void CSCRM_ResMap::addSignal(SignalID uiSignalID, 
               CSCSignalType sigType, Site uiSite, 
               ResID uiResID, Channel uiChannel)
{
    addSignalElement(uiSignalID, false, sigType, uiSite, uiResID, uiChannel);
}

//##ModelId=4068BE6D018A
void CSCRM_ResMap::addSignalGroup(SignalID uiSignalID, 
               Site uiSite, ResID uiResID, Channel uiChannel)
{
    addSignalElement(uiSignalID, true, SIGTYPE_INOUT, uiSite, uiResID, uiChannel);
}

//##ModelId=4068BE6D0307
void CSCRM_ResMap::addSignalElement(SignalID uiSignalID, bool bGroup, 
               CSCSignalType sigType, Site uiSite, 
               ResID uiResID, Channel uiChannel)
{
    // this is for NIL signal holder. No channel need assigned.
    if ( uiChannel == NIL_CHANNELID) return;
    //  use first byte to get Board number
    UINT32 uiBoardNo = (uiResID & 0xFF);
    //  use first 16 bits of uiSignalID (trim Instrument type info) to get Signal Group ID
    UINT32 uiSigGroupID = getGroupIDBySignal(uiSignalID);
    CSCRM_ResourceInfoImpl* pResource = m_arrResources[uiBoardNo];
    if (!pResource)
    {
        CSCErrorUnknownResourceID e("Unknown resource ID");
        e.setFormattedMessage(e.getFormat(), uiResID);
        THROW_FORMAT(e);
    }
    CSCRM_InstrumentTypeInfoImpl* pInstrumentType = getInstrumentTypeByTypeEx(getInstrumentTypeForSignal(uiSignalID));
    if (uiSigGroupID >= pInstrumentType->getFirstSigGroup() &&
        uiSigGroupID < pInstrumentType->getLastSigGroup() &&
        uiSite < m_uiSiteCount &&
        (uiChannel < pInstrumentType->getChannelCount()))
    {
        pInstrumentType->addSignal(uiSigGroupID, bGroup, sigType, uiSite, uiResID, uiChannel);
        //  add Channel/Signal pair into m_arrSiteResMap
        CSCRM_SigChannelPairsImpl* pSiteResInfo = m_arrSiteResMap[uiSite * m_uiResourceCount + uiBoardNo];
        if (!pSiteResInfo)
        {
            pSiteResInfo = new CSCRM_SigChannelPairsImpl();
            m_arrSiteResMap[uiSite * m_uiResourceCount + uiBoardNo] = pSiteResInfo;
        }
        pSiteResInfo->addInfo(uiSignalID, uiChannel);
    }
    else
    {
        CSCErrorInvalidParam e("Invalid parameter (addSignal)");
        if (uiSigGroupID < pInstrumentType->getFirstSigGroup() ||
            uiSigGroupID >= pInstrumentType->getLastSigGroup())
        {
            char buf[256];
            sprintf(buf, "Signal group ID %u is out of bounds (valid values are from %u to %u)", 
                uiSigGroupID, pInstrumentType->getFirstSigGroup(), pInstrumentType->getLastSigGroup() - 1);
            e.setFormattedMessage(e.getFormat(), buf);
        }
        else
        if (uiSite >= m_uiSiteCount)
        {
            char buf[256];
            sprintf(buf, "Site number %d is out of bounds (valid values are from %d to %d)", 
                uiSite, 0, m_uiSiteCount - 1);
            e.setFormattedMessage(e.getFormat(), buf);
        }
        else
        if (uiChannel >= pInstrumentType->getChannelCount())
        {
            char buf[256];
            sprintf(buf, "Channel number %d is out of bounds (valid values are from %d to %d)", 
                uiChannel, 0, pInstrumentType->getChannelCount() - 1);
            e.setFormattedMessage(e.getFormat(), buf);
        }
        THROW_FORMAT(e);
    }
       
}

//##ModelId=3EF8B32500A6
std::vector<CSCRM_ResChannelPair*>* CSCRM_ResMap::getResChannel(SignalID uiSignalID, Site uiSite)
{
    CSCRM_InstrumentTypeInfoImpl* pInstrumentType = getInstrumentTypeByTypeEx(getInstrumentTypeForSignal(uiSignalID));
    if (!pInstrumentType)
    {
        CSCErrorUnknownInstrumentType e("Unknown instrument type");
        e.setFormattedMessage(e.getFormat(), getInstrumentTypeForSignal(uiSignalID));
        THROW_FORMAT(e);
    }
    //  use first 16 bits of uiSignalID (trim Instrument type info) to get Signal Group ID
    return pInstrumentType->getResChannel(getGroupIDBySignal(uiSignalID), uiSite);
}

//##ModelId=3F2570D8039B
void CSCRM_ResMap::getResources(SignalID uiSignalID, bool bQualifiedSitesOnly, 
                                vector<ResID>& arrResources)
{
    teInstrumentType type = getInstrumentTypeForSignal(uiSignalID);
    CSCRM_InstrumentTypeInfo* pInstrType = getInstrumentTypeByType(type);
    if (pInstrType)
    {
        vector<ResID>* pResources = pInstrType->getResourceIDs();
        if (pResources && pResources->size() > 0)
        {
            UINT32 uiBoardNo;
            arrResources.clear();
            char* arrIncludedRes = new char[m_uiChassisCount * m_uiSlotCount];
            memset(arrIncludedRes, 0, m_uiChassisCount * m_uiSlotCount);

            vector<ResID>::iterator iter;
            CSCRM_SigChannelPairs* pPairs;
            if (bQualifiedSitesOnly)
            {
                vector<Site>::iterator siteIter;
                for (siteIter = m_listQualifiedSites.begin(); siteIter != m_listQualifiedSites.end(); ++siteIter)
                {
                    for (iter = pResources->begin(); iter != pResources->end(); ++iter)
                    {
                        uiBoardNo = (*iter & 0xFF);
                        pPairs = getSignalChannel(*iter, *siteIter);
                        if (pPairs && !arrIncludedRes[uiBoardNo] && pPairs->getChannel(uiSignalID))
                        {
                            arrResources.push_back(*iter);
                            arrIncludedRes[uiBoardNo] = 1;
                        }
                    }
                }
            }
            else
            {
                for (Site uiSite = 0; uiSite < m_uiSiteCount; ++uiSite)
                {
                    for (iter = pResources->begin(); iter != pResources->end(); ++iter)
                    {
                        uiBoardNo = (*iter & 0xFF);
                        pPairs = getSignalChannel(*iter, uiSite);
                        if (pPairs && !arrIncludedRes[uiBoardNo] && pPairs->getChannel(uiSignalID))
                        {
                            arrResources.push_back(*iter);
                            arrIncludedRes[uiBoardNo] = 1;
                        }
                    }
                }
            }
            delete[] arrIncludedRes;
        }
    }
}

//##ModelId=3EF8B32500CE
vector<SignalID>*    CSCRM_ResMap::getSignals(ResID uiResID, Channel uiChannel, Site uiSite)
{
    UINT32 uiBoardNo = (uiResID & 0xFF);
    CSCRM_SigChannelPairsImpl* pPairs = m_arrSiteResMap[uiSite * m_uiResourceCount + uiBoardNo];
    if (pPairs)
    {
        return pPairs->getSignal(uiChannel);
    }
    else
    {
        return 0;
    }
}

//##ModelId=3EF8B3250100
vector<Channel>*    CSCRM_ResMap::getChannels(ResID uiResID, SignalID uiSignalID, Site uiSite)
{
    UINT32 uiBoardNo = (uiResID & 0xFF);
    CSCRM_SigChannelPairsImpl* pPairs = m_arrSiteResMap[uiSite * m_uiResourceCount + uiBoardNo];
    if (pPairs)
    {
        return pPairs->getChannel(uiSignalID);
    }
    else
    {
        return 0;
    }
}

//##ModelId=3EF8B3250132
CSCRM_SigChannelPairs*    CSCRM_ResMap::getSignalChannel(ResID uiResID, Site uiSite)
{
    return getSignalChannelEx(uiResID, uiSite);
}

//##ModelId=3F1C2B6A00FE
void CSCRM_ResMap::getSignalSite(ResID uiResID, Channel uiChannel, 
                    vector<SignalID>& arrSignals, vector<Site>& arrSites, 
                    bool bOnlyElementalSignals)
{
    vector<SignalID>*           pSignals;
    vector<SignalID>::iterator  sigIter;
    vector<Site>*               pSites = getQualifiedSites();
    vector<Site>::iterator      siteIter;
    arrSignals.clear();
    arrSites.clear();
    for (siteIter = pSites->begin(); siteIter != pSites->end(); ++siteIter)
    {
        pSignals = getSignals(uiResID, uiChannel, *siteIter);
        if (pSignals)
        {
            for (sigIter = pSignals->begin(); sigIter != pSignals->end(); ++sigIter)
            {
                if (!bOnlyElementalSignals || !isGroup(*sigIter))
                {
                    arrSignals.push_back(*sigIter);
                    arrSites.push_back(*siteIter);
                }
            }
        }
    }
}

//##ModelId=3EF8B32501A0
CSCRM_SigChannelPairsImpl*    CSCRM_ResMap::getSignalChannelEx(ResID uiResID, Site uiSite)
{
    UINT32 uiBoardNo = (uiResID & 0xFF);
    return m_arrSiteResMap[uiSite * m_uiResourceCount + uiBoardNo];
}

//##ModelId=3EF8B3250150
CSCRM_ResourceInfo* CSCRM_ResMap::getResourceInfoByID(ResID uiResID)
{
    return getResourceInfoByIDEx(uiResID);
}

//##ModelId=3EF8B32501B4
CSCRM_ResourceInfoImpl* CSCRM_ResMap::getResourceInfoByIDEx(ResID uiResID)
{
    UINT32 uiBoardNo = (uiResID & 0xFF);
    return m_arrResources[uiBoardNo];
}

//##ModelId=3F12E11F02B4
CSCRM_ResourceInfo* CSCRM_ResMap::getResourceInfo(UINT32 uiIndex)
{
    return getResourceInfoEx(uiIndex);
}

//##ModelId=3F12E1200099
CSCRM_ResourceInfoImpl* CSCRM_ResMap::getResourceInfoEx(UINT32 uiIndex)
{
    return m_arrResources[uiIndex];
}

//##ModelId=3F006B6B001A
CSCRM_ResourceInfo* CSCRM_ResMap::getResourceInfoAtLoc(Slot uiSlot)
{
    return getResourceInfoAtLocEx(uiSlot);
}

//##ModelId=3F006B6B0093
CSCRM_ResourceInfoImpl* CSCRM_ResMap::getResourceInfoAtLocEx(Slot uiSlot)
{
    return m_arrLocations[uiSlot];
}

//##ModelId=3F4CDC500274
void CSCRM_ResMap::getResourcesBySite(const UINT32 uiSite, vector<ResID>& listResources)
{
    if (uiSite < m_uiSiteCount)
    {
        for (UINT32 uiBoardNo = 0; uiBoardNo < m_uiResourceCount; ++uiBoardNo)
        {
            if (m_arrSiteResMap[uiSite * m_uiResourceCount + uiBoardNo])
            {
                listResources.push_back(m_arrResources[uiBoardNo]->getID());
            }
        }
    }
    else
    {
        CSCErrorSiteOutOfRangeException e("Site number is out of bounds");
        e.setFormattedMessage(e.getFormat(), uiSite, 0, m_uiSiteCount - 1);
        THROW_FORMAT(e);
    }
}

//##ModelId=3EF8B325016E
CSCRM_InstrumentTypeInfo* CSCRM_ResMap::getInstrumentTypeByType(teInstrumentType type)
{
    return getInstrumentTypeByTypeEx(type);
}

//##ModelId=3F0362F703DC
CSCRM_InstrumentTypeInfoImpl* CSCRM_ResMap::getInstrumentTypeByTypeEx(teInstrumentType type)
{
    map<teInstrumentType, CSCRM_InstrumentTypeInfoImpl*>::iterator iter = m_mapInstrumentTypes.find(type);
    if (iter != m_mapInstrumentTypes.end())
    {
        return iter->second;
    }
    else
    {
        CSCErrorUnknownInstrumentType e("Unknown instrument type");
        e.setFormattedMessage(e.getFormat(), type);
        THROW_FORMAT(e);
    }
}

//##ModelId=3EF8B3250164
UINT32 CSCRM_ResMap::getInstrumentTypeCount()
{
    return m_arrInstrumentTypes.size();
}

//##ModelId=3EF8B3250178
CSCRM_InstrumentTypeInfo*  CSCRM_ResMap::getInstrumentTypeInfo(UINT32 uiIndex)
{
    return getInstrumentTypeInfoEx(uiIndex);
}

//##ModelId=3EF8B32501DC
CSCRM_InstrumentTypeInfoImpl*  CSCRM_ResMap::getInstrumentTypeInfoEx(UINT32 uiIndex)
{
    if (uiIndex < m_arrInstrumentTypes.size())
    {
        return m_arrInstrumentTypes[uiIndex];
    }
    return 0;
}

//##ModelId=3EF8B325018C
teInstrumentType CSCRM_ResMap::getInstrumentTypeForSignal(SignalID uiSignalID)
{
    //  Instrument type ID is encoded in 16 bits (16-32)
    return getInstrumentType(getInstrumentIDBySigID(uiSignalID));
}

//##ModelId=3F2570D900AD
UINT32 CSCRM_ResMap::getGroupIDBySignal(SignalID uiSignalID) 
{
    return getSignalGroup(uiSignalID);
}

//##ModelId=3F1C2B6A032F
bool CSCRM_ResMap::isGroup(SignalID uiSignalID)
{
    CSCRM_InstrumentTypeInfoImpl* pInstrumentType = getInstrumentTypeByTypeEx(getInstrumentTypeForSignal(uiSignalID));
    //  use first 12 bits of uiSignalID (trim Instrument type info) to get Signal Group ID
    UINT32 uiSigGroupID = getGroupIDBySignal(uiSignalID);
    return pInstrumentType->isGroup(uiSigGroupID);
}

void CSCRM_ResMap::addScanChannel(ResID resID, Channel channel, 
    UINT32 uiSignal, bool scanIn, UINT32& uiScanBusUsed)
{
    UINT32 uiScanChain;
    map<UINT32, UINT32>::const_iterator iter = m_mapSigToScanChain.find(uiSignal);
    if (iter == m_mapSigToScanChain.end())
    {
        if (m_uiScanChain < 256)
        {
            uiScanChain = m_uiScanChain;
            m_uiScanChain++;
            m_mapSigToScanChain[uiSignal] = uiScanChain;
        }
        else
        {
            //  more than 256 scan chains are used
            CSCErrorScanChainLimitExceeded e("");
            e.setFormattedMessage(e.getFormat(), 256);
            THROW_FORMAT(e);
        }
    }
    else
    {
        uiScanChain = iter->second;
    }
    CSCRM_ResourceInfo* pRes = getResourceInfoByID(resID);
    if (scanIn)
	pRes->addScanChannel(channel, true, false, uiScanChain, uiScanBusUsed);
    else
	pRes->addScanChannel(channel, false, true, uiScanChain, uiScanBusUsed);
}

void CSCRM_ResMap::addScanChannels(ResID resID, Channel channelIn, UINT32 uiSignalIn, 
    Channel channelOut, UINT32 uiSignalOut, UINT32& uiScanBusUsed)
{
    UINT32 uiScanChain;
    map<UINT32, UINT32>::const_iterator iter = m_mapSigToScanChain.find(uiSignalIn);
    if (iter == m_mapSigToScanChain.end())
    {
        if (m_uiScanChain < 256)
        {
            uiScanChain = m_uiScanChain;
            m_uiScanChain++;
	    if (channelIn >= 0)
	        m_mapSigToScanChain[uiSignalIn] = uiScanChain;
	    if (channelOut >= 0)
	        m_mapSigOutToScanChain[uiSignalOut] = uiScanChain;
        }
        else
        {
            //  more than 256 scan chains are used
            CSCErrorScanChainLimitExceeded e("");
            e.setFormattedMessage(e.getFormat(), 256);
            THROW_FORMAT(e);
        }
    }
    else
    {
        uiScanChain = iter->second;
    }
    CSCRM_ResourceInfo* pRes = getResourceInfoByID(resID);
    if (channelIn != 0xFFFFFFFF)
        pRes->addScanChannel(channelIn, true, false, uiScanChain, uiScanBusUsed);
    if (channelOut != 0xFFFFFFFF)
        pRes->addScanChannel(channelOut, false, true, uiScanChain, uiScanBusUsed);
}

bool CSCRM_ResMap::isScanChannel(ResID resID, Channel channel, bool scanIn)
{
    CSCRM_ResourceInfo* pRes = getResourceInfoByID(resID);
    return pRes->isScanChannel(channel, scanIn);
}

bool CSCRM_ResMap::getScanChain(UINT32 uiSignal, UINT32& uiScanChain)
{
    map<UINT32, UINT32>::const_iterator iter = m_mapSigToScanChain.find(uiSignal);
    if (iter != m_mapSigToScanChain.end())
    {
        uiScanChain = iter->second;
        return true;
    }
    else
    {
        iter = m_mapSigOutToScanChain.find(uiSignal);
        if (iter != m_mapSigOutToScanChain.end())
        {
            uiScanChain = iter->second;
            return true;
        }
    }
    return false;
}

UINT32 CSCRM_ResMap::getScanChainCount()
{
    return m_mapSigToScanChain.size();
}

std::map<csc::UINT32, csc::UINT32>* CSCRM_ResMap::getScanChains()
{
	return &m_mapSigToScanChain;
}

std::map<csc::UINT32, csc::UINT32>* CSCRM_ResMap::getScanOutChains()
{
    return &m_mapSigOutToScanChain;
}

void CSCRM_ResMap::getAllScanSignals(std::map<csc::UINT32, csc::UINT32>& mapScans)
{
    mapScans.clear();
    map<csc::UINT32, csc::UINT32>::iterator iter;
    for (iter = m_mapSigToScanChain.begin(); iter != m_mapSigToScanChain.end(); ++iter)
    {
        mapScans[iter->first] = iter->second;
    }
    for (iter = m_mapSigOutToScanChain.begin(); iter != m_mapSigOutToScanChain.end(); ++iter)
    {
        mapScans[iter->first] = iter->second;
    }    
}

void CSCRM_ResMap::setScanMode(UINT32 scanMode)
{
    m_uiScanMode = scanMode;
}

UINT32 CSCRM_ResMap::getScanMode()
{
    return m_uiScanMode;
}

//##ModelId=3F006B6B0115
void CSCRM_ResMap::serialize(iostream& stream, bool bSave, void* pParam)
{
    if (bSave)
    {
        writeStream(stream, m_uiResourceCount);
        writeStream(stream, m_uiSiteCount);
        writeStream(stream, m_uiChassisCount);
        writeStream(stream, m_uiSlotCount);
        //  write m_arrInstrumentTypes
        writeStream(stream, (int)m_arrInstrumentTypes.size());
        vector<CSCRM_InstrumentTypeInfoImpl*>::iterator    iter;
        for (iter = m_arrInstrumentTypes.begin(); iter != m_arrInstrumentTypes.end(); ++iter)
        {
            writeStream(stream, (*iter)->getFirstSigGroup());
            writeStream(stream, (*iter)->getLastSigGroup());
            (*iter)->serialize(stream, true, pParam);
        }
        //  write m_arrResources
        for (UINT32 i = 0; i < m_uiResourceCount; ++i)
        {
            m_arrResources[i]->serialize(stream, bSave, pParam);
        }
        //  write m_arrSiteResMap
        CSCRM_SigChannelPairsImpl**  ppSiteResInfo = m_arrSiteResMap;
        UINT32 uiCount = m_uiSiteCount * m_uiResourceCount;
        UINT32 uiItemCount = 0;
        for (UINT32 i = 0; i < uiCount; ++i)
        {
            if (*ppSiteResInfo)
            {
                ++uiItemCount;
            }
            ++ppSiteResInfo;
        }
        writeStream(stream, uiItemCount);
        ppSiteResInfo = m_arrSiteResMap;
        for (UINT32 i = 0; (i < uiCount) && (uiItemCount > 0); ++i)
        {
            if (*ppSiteResInfo)
            {
                writeStream(stream, i);
                (*ppSiteResInfo)->serialize(stream, bSave, pParam);
                --uiItemCount;
            }
            ++ppSiteResInfo;
        }
        setIO<teInstrumentType>::writeValue(stream, m_setJobInstrTypes);
/*        //  write m_arrQualifiedSites
        writeStream(stream, m_arrQualifiedSites, m_uiSiteCount);
*/
        writeStream(stream, m_uiScanMode);
        mapIO<UINT32, UINT32>::writeValueToValue(stream, m_mapSigToScanChain);
        mapIO<UINT32, UINT32>::writeValueToValue(stream, m_mapSigOutToScanChain);        
    }
    else
    {
        clear();
        readStream(stream, m_uiResourceCount);
        readStream(stream, m_uiSiteCount);
        readStream(stream, m_uiChassisCount);
        readStream(stream, m_uiSlotCount);
        //  read m_arrInstrumentTypes
        int     iSize;
        UINT32  uiFirstSigGroup, uiLastSigGroup;
        readStream(stream, iSize);
        m_arrInstrumentTypes.reserve(iSize);
        CSCRM_InstrumentTypeInfoImpl* pInstrumentType;
        for (int i = 0; i < iSize; ++i)
        {
            readStream(stream, uiFirstSigGroup);
            readStream(stream, uiLastSigGroup);
            pInstrumentType = new CSCRM_InstrumentTypeInfoImpl(uiFirstSigGroup, uiLastSigGroup, m_uiSiteCount);
            pInstrumentType->serialize(stream, false, pParam);
            m_arrInstrumentTypes.push_back(pInstrumentType);
        }
        vector<CSCRM_InstrumentTypeInfoImpl*>::iterator iter;
        for (iter = m_arrInstrumentTypes.begin(); iter != m_arrInstrumentTypes.end(); ++iter)
        {
            m_mapInstrumentTypes[(*iter)->getType()] = *iter;
        }
        //  read m_arrResources
        m_arrResources = new CSCRM_ResourceInfoImpl*[m_uiResourceCount];
        memset(m_arrResources, 0, m_uiResourceCount * sizeof(CSCRM_ResourceInfoImpl*));
        m_arrLocations = new CSCRM_ResourceInfoImpl*[m_uiChassisCount * m_uiSlotCount];
        memset(m_arrLocations, 0, m_uiChassisCount * m_uiSlotCount * sizeof(CSCRM_ResourceInfoImpl*));
        CSCRM_ResourceInfoImpl* pResourceInfo;
        UINT32 uiBoardNo;
        for (UINT32 i = 0; i < m_uiResourceCount; ++i)
        {
            pResourceInfo = new CSCRM_ResourceInfoImpl();
            pResourceInfo->serialize(stream, bSave, pParam);
            uiBoardNo = (pResourceInfo->getID() & 0xFF);
            m_arrResources[uiBoardNo] = pResourceInfo;
            m_arrLocations[pResourceInfo->getSlot()] = pResourceInfo;
        }
        //  read m_arrSiteResMap
        m_arrSiteResMap = new CSCRM_SigChannelPairsImpl*[m_uiSiteCount * m_uiResourceCount];
        memset(m_arrSiteResMap, 0, m_uiSiteCount * m_uiResourceCount *
                                    sizeof(CSCRM_SigChannelPairsImpl*));
        UINT32  uiItemCount;
        UINT32  uiPos;
        readStream(stream, uiItemCount);
        CSCRM_SigChannelPairsImpl*  pSiteResInfo;
        for (UINT32 i = 0; i < uiItemCount; ++i)
        {
            readStream(stream, uiPos);
            pSiteResInfo = new CSCRM_SigChannelPairsImpl();
            pSiteResInfo->serialize(stream, bSave, pParam);
            m_arrSiteResMap[uiPos] = pSiteResInfo;
        }

        m_arrQualifiedSites = new char[m_uiSiteCount];
        memset(m_arrQualifiedSites, 0, m_uiSiteCount);
        setIO<teInstrumentType>::readValue(stream, m_setJobInstrTypes);
/*        //  read m_arrQualifiedSites
        m_arrQualifiedSites = new char[m_uiSiteCount];
        readStream(stream, m_arrQualifiedSites, m_uiSiteCount);
        for (Site uiSite = 0; uiSite < m_uiSiteCount; ++uiSite)
        {
            if (m_arrQualifiedSites[uiSite])
            {
                m_listQualifiedSites.push_back(uiSite);
            }
        }
*/
        readStream(stream, m_uiScanMode);
        mapIO<UINT32, UINT32>::readValueToValue(stream, m_mapSigToScanChain);
        mapIO<UINT32, UINT32>::readValueToValue(stream, m_mapSigOutToScanChain);        
    }
}

//amargary (14 March, 2008) - no XML serialization to
//avoid dependencies on libxerces-c.so for CMI
#ifndef NO_XML_SERIALIZATION

void CSCRM_ResMap::marshal(DOMDocument* doc, DOMElement* parent, void* pParam)
{
    XMLSerializer::setAttr(parent, "resCount", m_uiResourceCount);
    XMLSerializer::setAttr(parent, "siteCount", m_uiSiteCount);
    XMLSerializer::setAttr(parent, "modCount", m_uiChassisCount);
    XMLSerializer::setAttr(parent, "slotCount", m_uiSlotCount);
    XMLSerializer::setAttr(parent, "scanMode", m_uiScanMode);
    //  write m_arrInstrumentTypes
    DOMElement* item = doc->createElement(X("instruments"));
    parent->appendChild(item);
    vector<CSCRM_InstrumentTypeInfoImpl*>::iterator iter;
    for (iter = m_arrInstrumentTypes.begin(); iter != m_arrInstrumentTypes.end(); ++iter)
    {
        DOMElement* subitem = doc->createElement(X("instrument"));
        item->appendChild(subitem);
        XMLSerializer::setAttr(subitem, "_firstSig", (*iter)->getFirstSigGroup());
        XMLSerializer::setAttr(subitem, "_lastSig", (*iter)->getLastSigGroup());
        (*iter)->marshal(doc, subitem, pParam);
    }
    //  write m_arrResources
    arrayXmlIO<CSCRM_ResourceInfoImpl>::writeRef(doc, parent, "resources", 
        m_arrResources, m_uiResourceCount, pParam);
    //  write m_arrSiteResMap
    arrayXmlIO<CSCRM_SigChannelPairsImpl>::writeRef(doc, parent, "siteResMap", 
        m_arrSiteResMap, m_uiSiteCount * m_uiResourceCount, pParam);
    setXmlIO<teInstrumentType, int>::writeValue(doc, parent, "jobInstruments", m_setJobInstrTypes);
    mapXmlIO<UINT32, UINT32>::writeValueToValue(doc, parent, "mapSigToScanChain", m_mapSigToScanChain);
    mapXmlIO<UINT32, UINT32>::writeValueToValue(doc, parent, "mapSigOutToScanChain", m_mapSigOutToScanChain);    
/*
    map<UINT32, UINT32>::iterator iterStd;
    for (iterStd = m_mapSigToScanChain.begin(); iterStd != m_mapSigToScanChain.end(); ++iterStd)
    {
cout << "*****in: " << iterStd->first << "=" << iterStd->second << endl;
    }
    for (iterStd = m_mapSigOutToScanChain.begin(); iterStd != m_mapSigOutToScanChain.end(); ++iterStd)
    {
cout << "*****out: " << iterStd->first << "=" << iterStd->second << endl;
    }
*/
}

void CSCRM_ResMap::unmarshal(DOMElement* parent, float fileVer, void* pParam)
{
    clear();
    XMLSerializer::getAttr(parent, "resCount", m_uiResourceCount);
    XMLSerializer::getAttr(parent, "siteCount", m_uiSiteCount);
    XMLSerializer::getAttr(parent, "modCount", m_uiChassisCount);
    XMLSerializer::getAttr(parent, "slotCount", m_uiSlotCount);
    XMLSerializer::getAttr(parent, "scanMode", m_uiScanMode);
    //  read m_arrInstrumentTypes
    DOMElement* item = XMLSerializer::getChild(parent, "instruments", 0);
    if (item)
    {
        DOMNode* child;
        char* tmp;
        UINT32 uiFirstSigGroup, uiLastSigGroup;
        for (child = item->getFirstChild(); child != 0; child = child->getNextSibling())
        {
            if (child->getNodeType() == DOMNode::ELEMENT_NODE)
            {
                tmp = XMLString::transcode(((DOMElement*)child)->getTagName());
                if (strcmp(tmp, "instrument") == 0)
                {
                    XMLString::release(&tmp);
                    XMLSerializer::getAttr((DOMElement*)child, "_firstSig", uiFirstSigGroup);
                    XMLSerializer::getAttr((DOMElement*)child, "_lastSig", uiLastSigGroup);
                    CSCRM_InstrumentTypeInfoImpl* pInstrumentType = 
                        new CSCRM_InstrumentTypeInfoImpl(uiFirstSigGroup, uiLastSigGroup, m_uiSiteCount);
                    pInstrumentType->unmarshal((DOMElement*)child, fileVer, pParam);
                    m_arrInstrumentTypes.push_back(pInstrumentType);
                    m_mapInstrumentTypes[pInstrumentType->getType()] = pInstrumentType;
                }
                else
                {
                    XMLString::release(&tmp);
                }
            }
        }
    }
    //  read m_arrResources
    CSCRM_ResourceInfoImpl* pResourceInfo;
    arrayXmlIO<CSCRM_ResourceInfoImpl>::readRef(parent, "resources", m_arrResources, fileVer, pParam);
    m_arrLocations = new CSCRM_ResourceInfoImpl*[m_uiChassisCount * m_uiSlotCount];
    memset(m_arrLocations, 0, m_uiChassisCount * m_uiSlotCount * sizeof(CSCRM_ResourceInfoImpl*));
    for (UINT32 i = 0; i < m_uiResourceCount; ++i)
    {
        if (m_arrResources[i])
        {
            pResourceInfo = m_arrResources[i];
            m_arrLocations[pResourceInfo->getSlot()] = pResourceInfo;
        }
    }
    //  read m_arrSiteResMap
    arrayXmlIO<CSCRM_SigChannelPairsImpl>::readRef(parent, "siteResMap", m_arrSiteResMap, fileVer, pParam);
    m_arrQualifiedSites = new char[m_uiSiteCount];
    memset(m_arrQualifiedSites, 0, m_uiSiteCount);
    setXmlIO<teInstrumentType, int>::readValue(parent, "jobInstruments", m_setJobInstrTypes);
    mapXmlIO<UINT32, UINT32>::readValueToValue(parent, "mapSigToScanChain", m_mapSigToScanChain);
    mapXmlIO<UINT32, UINT32>::readValueToValue(parent, "mapSigOutToScanChain", m_mapSigOutToScanChain);
/*
    map<UINT32, UINT32>::iterator iterStd;
    for (iterStd = m_mapSigToScanChain.begin(); iterStd != m_mapSigToScanChain.end(); ++iterStd)
    {
cout << "*****in: " << iterStd->first << "=" << iterStd->second << endl;
    }
    for (iterStd = m_mapSigOutToScanChain.begin(); iterStd != m_mapSigOutToScanChain.end(); ++iterStd)
    {
cout << "*****out: " << iterStd->first << "=" << iterStd->second << endl;
    }
*/
}

#endif

void CSCRM_ResMap::print(ostream& stream)
{
    stream << "Resource Map {" << endl;
    stream << "\tResource count \"" << m_uiResourceCount << "\";" << endl;
    stream << "\tSite count \"" << m_uiSiteCount << "\";" << endl;
    stream << "\tModule count \"" << m_uiChassisCount << "\";" << endl;
    stream << "\tSlot count \"" << m_uiSlotCount << "\";" << endl;
    stream << "\tScan mode \"" << m_uiScanMode << "\";" << endl;
    
    stream << "\tInstruments {" << endl;
    vector<CSCRM_InstrumentTypeInfoImpl*>::iterator iter;
    for (iter = m_arrInstrumentTypes.begin(); iter != m_arrInstrumentTypes.end(); ++iter)
    {
        (*iter)->print(stream);
    }
    stream << "\t}" << endl << endl;

    stream << "\tResources {" << endl;
    for (UINT32 i = 0; i < m_uiResourceCount; ++i)
    {
        m_arrResources[i]->print(stream);
    }
    stream << "\t}" << endl << endl;
/*
    stream << "\tSiteResMap {" << endl;
    for (UINT32 i = 0; i < m_uiSiteCount * m_uiResourceCount; ++i)
    {
        m_arrSiteResMap[i]->print(stream);
    }
    stream << "\t}" << endl << endl;
*/
    stream << "\tJob Instruments {" << endl;
    set<csc::teInstrumentType>::iterator iterType;
    for (iterType = m_setJobInstrTypes.begin(); iterType != m_setJobInstrTypes.end(); ++iterType)
    {
        stream << "\t\t" << getInstrumentName(*iterType) << ";" << endl;
        
    }
    stream << "\t}" << endl << endl;
    stream << "}" << endl << endl;
}



