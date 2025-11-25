#include <vector>

#include <fstream> // For printf, scanf definitions, many files are dependent on
#include "CSCRM_ServicesResMapInterfaceImpl.h"
#include <map>                               //    STL map class
#include "CSCRM_ResMap.h"

#include "idTranslations.h"                  //    ID translations

// lc-comp/core/testerbus


using namespace std;

/*
 * This routine gets the channels for a given signal id in a given site.
 */
void ResourceMapUtil::getAsigGroupChannelsForAsite ( csc::SignalID          sigGroupID,
						     int                    siteNum, 
						     SlotChannelList& siteChannels )
{
    CSCRM_ResMapInterface* pRsMap = CSCRM_ServicesResMapInterfaceImpl::getInterface()->getResMapInterface ( );

    std::vector<CSCRM_ResChannelPair*>* pPairList;

    pPairList = pRsMap->getResChannel(sigGroupID, siteNum);

    if( 0 == pPairList )  return;

    std::vector<CSCRM_ResChannelPair*>::const_iterator  pairListItor = pPairList->begin ( );
    for ( ; pairListItor != pPairList->end ( ); ++pairListItor ) {

	csc::ResID resID             = (*pairListItor)->getResource();
	CSCRM_ResourceInfo *pResInfo = pRsMap->getResourceInfoByID(resID);
	csc::Slot slotNum       = pResInfo->getSlot();
	csc::Channel channelNum = (*pairListItor)->getChannel();
	siteChannels.push_back(SlotChannel(slotNum, channelNum));
    }
}

/*
 * This routine gets all the channels in the active sites associated with a given signal id.
 */
void ResourceMapUtil::getChannelsOfSigGroupfromResMap ( csc::SignalID          sigGroupID,
							SlotChannelsMap& slotChannelsMap )
{
    CSCRM_ResMapInterface* pRsMap = CSCRM_ServicesResMapInterfaceImpl::getInterface()->getResMapInterface ( );

    std::vector<csc::ResID> resIDs;
    bool                    qualifiedSitesOnly = true;
    pRsMap->getResources ( sigGroupID, qualifiedSitesOnly, resIDs );

    std::vector<csc::ResID>::iterator resIdItor = resIDs.begin ( );
    for( ; resIdItor != resIDs.end(); ++resIdItor){

	CSCRM_ResourceInfo* pResInfo    = pRsMap->getResourceInfoByID( *resIdItor );
	csc::Slot           slot        = pResInfo->getSlot();

	VectorOfChannels     vecOfChnls;
	slotChannelsMap[slot] = vecOfChnls;

	getChannelsOfSigGroupOnAnInstrument(sigGroupID, *resIdItor, slotChannelsMap[slot]);

    }
}

/*
 * This routine gets the channels in the active sites associated with a signal group on a 
 * given instrument described by the ResID
 */
void ResourceMapUtil::getChannelsOfSigGroupOnAnInstrument ( csc::SignalID     sigGroupID,
							    csc::ResID        resID, 
							    VectorOfChannels& vecOfChnls )
{
    CSCRM_ResMapInterface* pRsMap = CSCRM_ServicesResMapInterfaceImpl::getInterface()->getResMapInterface ( );

    const vector<csc::Site>* qualifiedSites   = pRsMap->getQualifiedSites();

    vector<csc::Site>::const_iterator siteItor = qualifiedSites->begin ( );
    for ( ; siteItor != qualifiedSites->end ( ); ++siteItor ) {
	const vector<csc::Channel>* pChannels = pRsMap->getChannels( resID, sigGroupID, *siteItor);
	if ( 0 == pChannels  ) continue;

	vecOfChnls.insert( vecOfChnls.end ( ), pChannels->begin ( ), pChannels->end ( ));
    }
}

void ResourceMapUtil::getChannelsOfGroupOnAnInstrument ( csc::UINT32       grpID,
							 csc::ResID        resID, 
							 VectorOfChannels& vecOfChnls )
{
    csc::SignalID  sigId = createSignalID( getInstrumentIDByResID( resID), grpID );
    getChannelsOfSigGroupOnAnInstrument ( sigId, resID, vecOfChnls );
}
 
csc::UINT32 ResourceMapUtil::getResourceId(csc::InstrumentTypeID instrumentType_ID, csc::UINT32 slot)
{
  // assuming TesterBusIf::probeBus() completed
  csc::ResID resID = 0;
  if (CSCRM_ResMap::getInterface()->getResourceCount() > 0) {
    CSCRM_ResourceInfoImpl *resMap = CSCRM_ResMap::getInterface()->getResourceInfoAtLocEx(slot);
    if (resMap) resID = resMap->getID();
  }
  return resID;
}
