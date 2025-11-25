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
//  $Workfile:   CSCRM_ServicesResMapInterfaceImpl.h $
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
//  Description:    Resource Map interface implementation for Services. 
//
//--------------------------------------------------------------

#include "CSCRM_ServicesResMapInterfaceImpl.h" //    CSCRM_ServicesResMapInterfaceImpl class
#include "CSCRM_ResMap.h"                    //    CSCRM_ResMap class
#include "CInstrumentManager.h"              //    CSCInstrumentManager class
#include "CSCRtomResources.h"

using namespace std;
using namespace csc;
using namespace CSC::DMD;

//##ModelId=3F33F49401FB
CSCRM_ServicesResMapInterfaceImpl    CSCRM_ServicesResMapInterfaceImpl::m_Instance;

//##ModelId=3F1342290391
CSCRM_ServicesResMapInterfaceImpl*  CSCRM_ServicesResMapInterfaceImpl::getInterface()
{
    return &m_Instance;
}

//##ModelId=3F13422A0003
CSCRM_ServicesResMapInterfaceImpl::CSCRM_ServicesResMapInterfaceImpl()
{
	m_applicationMode = false;
    m_pResMap = CSCRM_ResMap::getInterface();    
}

//##ModelId=3F13422A0022
CSCRM_ServicesResMapInterfaceImpl::~CSCRM_ServicesResMapInterfaceImpl()
{
}

//##ModelId=3F17209E007B
void    CSCRM_ServicesResMapInterfaceImpl::init(UINT32 uiResourceCount, UINT32 uiSiteCount, 
                                        UINT32 uiChassisCount, UINT32 uiSlotCount)
{
	m_applicationMode = false;
    m_pResMap->init(uiResourceCount, uiSiteCount, uiChassisCount, uiSlotCount);
}

//##ModelId=3F13422903BB
CSCRM_ResMapInterface*  CSCRM_ServicesResMapInterfaceImpl::getResMapInterface()
{
    return m_pResMap;
}

//##ModelId=3F17209E00F4
CSCRM_ResMap*  CSCRM_ServicesResMapInterfaceImpl::getResMap()
{
    return m_pResMap;
}

//##ModelId=3F13422903C4
CSCInstrumentType* CSCRM_ServicesResMapInterfaceImpl::getInstrumentTypePtr(teInstrumentType type)
{
    map<teInstrumentType, CSCInstrumentType*>::iterator iter;
    iter = m_mapInstrumentTypeToPtr.find(type);
    if (iter != m_mapInstrumentTypeToPtr.end())
    {
        return iter->second;
    }
    return 0;
}

//##ModelId=3F25725601C3
CSCInstrumentType* CSCRM_ServicesResMapInterfaceImpl::getInstrumentType(SignalID uiSignalID)
{
    return getInstrumentTypePtr(m_pResMap->getInstrumentTypeForSignal(uiSignalID));
}


//##ModelId=3F13422903CE
void CSCRM_ServicesResMapInterfaceImpl::setInstrumentTypePtr(teInstrumentType type, CSCInstrumentType* pInstrumentType)
{
    m_mapInstrumentTypeToPtr[type] = pInstrumentType;
}

//##ModelId=3F17209E00FE
void CSCRM_ServicesResMapInterfaceImpl::generateTables()
{
    CSCRM_InstrumentTypeInfo*   pInstrType;
    CSCRM_ResourceInfoImpl*     pResource;
    CSCInstrumentType*          pInstrumentTypeObj;

    CSCRM_SigChannelPairsImpl*  pPairs;
    SignalID                    uiSignalID;
    SignalID                    uiSigGroupID;
    Channel                     uiChannel;

    if (!m_pResMap) return;

    for (UINT32 uiResource = 0; uiResource < m_pResMap->getResourceCount(); ++uiResource)
    {
        pResource = m_pResMap->getResourceInfoEx(uiResource);
        pInstrType = pResource ? m_pResMap->getInstrumentTypeByType(pResource->getInstrumentType()) : NULL;
        if (pInstrType)
        {
            pInstrumentTypeObj = getInstrumentTypePtr(pResource->getInstrumentType());
            if (pInstrumentTypeObj)
            {
                UINT32  uiSigGroupCount = (pInstrType->getLastSigGroup() - pInstrType->getFirstSigGroup());
                UINT32  uiSiteCount = m_pResMap->getSiteCount();
                UINT32  uiChannelCount = pInstrType->getChannelCount();
                pInstrumentTypeObj->generateTables(uiSigGroupCount, uiSiteCount, uiChannelCount, pResource->getTablesEx());
                for (UINT32 uiSite = 0; uiSite < uiSiteCount; ++uiSite)
                {
                    pPairs = m_pResMap->getSignalChannelEx(pResource->getID(), uiSite);
                    if (pPairs)
                    {
                        for (UINT32 uiPair = 0; uiPair < pPairs->getCount(); ++uiPair)
                        {
                            pPairs->getPair(uiPair, uiSignalID, uiChannel);
                            //  use first 16 bits of uiSignalID (trim Instrument type info) to get Signal Group ID
                            uiSigGroupID = m_pResMap->getGroupIDBySignal(uiSignalID); //(uiSignalID & 0xFFFF);
                            pInstrumentTypeObj->setTableInfo(uiSigGroupID - pInstrType->getFirstSigGroup(), 
                                uiSite, uiChannel, pResource->getTablesEx(), 
                                pInstrType->isGroup(uiSigGroupID), pInstrType->getSigType(uiSigGroupID));
                        }
                    }
                }
            }
        }
    }
}

void
CSCRM_ServicesResMapInterfaceImpl::updateTables(const std::map<csc::ResID, set<csc::SignalID> > &sigIDs, const std::map<csc::SignalID, bool> isNewSigGrp)
{
    map<csc::ResID, set<csc::SignalID> >::const_iterator iter;
    CSCRM_InstrumentTypeInfo*   pInstrType;
    CSCRM_ResourceInfoImpl*     pResource;
    CSCInstrumentType*          pInstrumentTypeObj;

    SignalID                    uiSigGroupID;
    vector<csc::Channel>        *channels;

    for ( iter = sigIDs.begin(); iter != sigIDs.end(); ++iter) {
        pResource = m_pResMap->getResourceInfoByIDEx(iter->first);
				CSCRM_SigSiteMap* pSigSiteMap = pResource->getTablesEx();
        const set<csc::SignalID> & sigIds = iter->second;
        set<csc::SignalID>::const_iterator sigIter;
        for ( sigIter = sigIds.begin(); sigIter != sigIds.end(); ++sigIter) {
            pInstrType = m_pResMap->getInstrumentTypeByTypeEx(m_pResMap->getInstrumentTypeForSignal(*sigIter));
        //  use first 16 bits of uiSignalID (trim
        //  Instrument type info) to get Signal Group ID
            uiSigGroupID = m_pResMap->getGroupIDBySignal(*sigIter); //(uiSignalID & 0xFFFF);
            std::map<csc::SignalID, bool>::const_iterator pos;
            if ( (pos = isNewSigGrp.find(*sigIter)) != isNewSigGrp.end() ) {
                if ( pos->second != true ) {
                    pSigSiteMap->clearSigMapBit(uiSigGroupID-pInstrType->getFirstSigGroup());
                }
            }
        }
				// allocate the memory for the new groups, make sure all same type
				// instruments have same number of signal group. 
				// Multiwave has different hardware types and have different signal
				// IDs assigned. each board may have different number of signals,  but the
				// signal id is applied to all same type boards. 
				pSigSiteMap->addGroup(pInstrType->getLastSigGroup() - pInstrType->getFirstSigGroup() - pSigSiteMap->getSigMapSize());
    }
    for ( iter = sigIDs.begin(); iter != sigIDs.end(); ++iter) { 
        pResource = m_pResMap->getResourceInfoByIDEx(iter->first);

        const set<csc::SignalID> & sigIds = iter->second;
        set<csc::SignalID>::const_iterator sigIter;
        for ( sigIter = sigIds.begin(); sigIter != sigIds.end(); ++sigIter) {
            pInstrType =m_pResMap->getInstrumentTypeByTypeEx(m_pResMap->getInstrumentTypeForSignal(*sigIter));
        //  use first 16 bits of uiSignalID (trim
        //  Instrument type info) to get Signal Group ID
            uiSigGroupID = m_pResMap->getGroupIDBySignal(*sigIter); //(uiSignalID & 0xFFFF);
            CSCRM_SigSiteMap* pSigSiteMap = pResource->getTablesEx();
            if (pInstrType) {
                pInstrumentTypeObj = getInstrumentTypePtr(pResource->getInstrumentType());
                if (pInstrumentTypeObj) {
                    UINT32  uiSiteCount = m_pResMap->getSiteCount();
                    for (UINT32 uiSite = 0; uiSite < uiSiteCount; ++uiSite) {
                        channels = m_pResMap->getChannels(iter->first,*sigIter, uiSite);
                        if ( !channels ) {
                            continue;
                        }
                        vector<csc::Channel>::iterator pos;
                        for (pos = channels->begin(); pos != channels->end(); ++pos) {
                            pInstrumentTypeObj->setTableInfo(uiSigGroupID - pInstrType->getFirstSigGroup(),
                            uiSite, *pos, pSigSiteMap,
                            pInstrType->isGroup(uiSigGroupID), pInstrType->getSigType(uiSigGroupID));
                        }
                    }
                }
            }
        }
    }
}



//##ModelId=3F17209E0112
void CSCRM_ServicesResMapInterfaceImpl::serialize(iostream& stream, bool bSave, void* pParam)
{
    m_pResMap->serialize(stream, bSave, pParam);
}

//amargary (14 March, 2008) - no XML serialization to
//avoid dependencies on libxerces-c.so for CMI
#ifndef NO_XML_SERIALIZATION

void CSCRM_ServicesResMapInterfaceImpl::marshal(DOMDocument* doc, DOMElement* parent, void* pParam)
{
    DOMElement* item = doc->createElement(X("resmap"));
    parent->appendChild(item);    
    m_pResMap->marshal(doc, item, pParam);
}

void CSCRM_ServicesResMapInterfaceImpl::unmarshal(DOMElement* parent, float fileVer, void* pParam)
{
    m_pResMap->clear();
    DOMElement* item = XMLSerializer::getChild(parent, "resmap", 0);
    if (item)
    {
        m_pResMap->unmarshal(item, fileVer, pParam);
    }
}

#endif

void CSCRM_ServicesResMapInterfaceImpl::print(ostream& stream)
{
    m_pResMap->print(stream);
}



