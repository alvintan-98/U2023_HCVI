//
//******************************************************************************
//
//  $workfile:   CSCDiagSigGroup.cpp $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2005
//
//  Version:    1.0
//
//  Author:     Belayneh Zawde
//
//  Description:
//
//
//--------------------------------------------------------------

#include <cstring>
#include <stdlib.h>
#include <iostream>                          //    cout, cin, cerr
#include <vector>
#include <algorithm>

#include <fstream>                           //    file stream
#include <unistd.h>                          //    for usleep()
#include "CSCRM_ResMap.h"


#include "CSCDiagSigGroup.h"

using namespace std;

using namespace CSC::DMD;
using namespace CSC::Diag;
using namespace CSC::Services::Dibu;

/*------------------------------------------------------------------------------
 *
 */
CSCDiagSigGroup*  CSCDiagSigGroup::m_diagSigGroup = 0;

/*------------------------------------------------------------------------------
 *
 */
CSCDiagSigGroup::CSCDiagSigGroup(csc::Slot slot,
				  csc::teInstrumentType instrumentTypeDesired,
				  unsigned int          numberOfSites,
				  unsigned int          numberOfSgGroupPerInst,
				  void*                 arg )
{
    InstrumentTypesVector instrumentTypes;
    instrumentTypes.push_back ( instrumentTypeDesired );

    init(instrumentTypes, slot, numberOfSites, numberOfSgGroupPerInst, arg);
}

/*------------------------------------------------------------------------------
 *
 *
 */
CSCDiagSigGroup::CSCDiagSigGroup( const InstrumentTypesVector& instrumentTypes,
				  csc::Slot slot,
				  unsigned int                 numberOfSites,
				  unsigned int                 numberOfSgGroupPerInst,
				  void*                        arg )
{
    init(instrumentTypes, slot, numberOfSites, numberOfSgGroupPerInst, arg);
}

/*------------------------------------------------------------------------------
 *
 *
 */
void
CSCDiagSigGroup::loadResource ( )
{
    m_IManager->loadResource();

    std::vector<int> validSites;
    validSites.push_back ( 0 );

    for ( unsigned int i = 0; i < m_numSite; ++i ) {
	validSites.push_back ( i );
    }

    setQualifiedSite ( validSites );
}

/*------------------------------------------------------------------------------
 *
 *
 */
void CSCDiagSigGroup::init (  const InstrumentTypesVector& instrumentTypes,
			      csc::Slot slot,
			      unsigned int                 numberOfSites,
			      unsigned int                 numberOfSgGroupPerInst,
			      void*                        arg )
{
    m_THConfig     = CSCTHConfigMap::getInstance();
    m_IManager     = CSCInstrumentManager::getIMInstance();
    m_ResMapIfImpl = CSCRM_ServicesResMapInterfaceImpl::getInterface();

    m_MsgIF        = CSCMessageDriverInterface::getInstance();
    m_DPS16Type    = 0;

    m_freeSigGroupNumber = 0;

    getDesiredInstrumentsInSystem(instrumentTypes, m_slots);

    m_numOfInstruments = m_slots.size ( );

    m_numSgrp = m_numOfInstruments * numberOfSgGroupPerInst;

    m_numSite = numberOfSites;

    createResource(instrumentTypes, slot, arg);
}

/*------------------------------------------------------------------------------
 *
 *
 */
void CSCDiagSigGroup::createResource ( const InstrumentTypesVector& instrumentTypes,
					csc::Slot slot,
					void*                        arg )
{
    if (c_allSlots != slot) {
	m_slots.clear();
	m_slots.push_back(slot);
    }

    // Resource = how many different boards
    csc::UINT32 res_count = m_slots.size();
    csc::UINT32 module_count = 4;
    csc::Slot slot_count = csc::KMAX_SLOT; //  Max of Slot

    m_ResMapIfImpl->init(res_count, m_numSite, module_count, slot_count);

    createSignalIds(m_slots, arg);

    m_IManager = CSCInstrumentManager::getIMInstance();

    m_ResMapIfImpl->getResMapInterface()->setQualifiedSite(0, true);

    //  introduce Resource Map to Instrument Manager
    vector<csc::UINT32> failSlotVec;
    vector<csc::UINT32> failInstVec;
    m_IManager->initResourceMap(m_ResMapIfImpl, failSlotVec, failInstVec);

    m_ResMapIfImpl->generateTables();
}

/*------------------------------------------------------------------------------
 *
 *
 */
void CSCDiagSigGroup::getDesiredInstrumentsInSystem(InstrumentTypesVector const &instrumentTypes, SlotList &slots)
{
  CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(m_THConfig->getConfigTable());
  for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
    CSCTHConfigMap::SlotConfigMap const &entry(itr->second);
    csc::teInstrumentType instType = entry.get_m_instrumentType();
    if (std::find(instrumentTypes.begin(), instrumentTypes.end(), instType) !=  instrumentTypes.end()) {
	    slots.push_back(entry.get_m_slot());
    }
  }
}

/*------------------------------------------------------------------------------
 *
 *
 */
void CSCDiagSigGroup::createSignalIds(SlotList slots, void *arg)
{

    bool bDPS16SetFlag     = false;
    bool bDPIN96SetFlag    = false;
    bool bDibuSetFlag      = false;
    bool bVis16SetFlag     = false;

    csc::UINT32 numOfBrdsRegistered = 0;
    m_freeSigGroupNumber            = 0;

    for ( unsigned int index = 0; index < slots.size ( ); ++index ) {

	csc::InstrumentTypeID instrumentType_ID = getInstrumentTypeID(slots[index]);

	csc::teInstrumentType currentInstrumentType = getInstrumentType( instrumentType_ID );

	csc::Slot slot = slots[index];

	unsigned int site = 0;

	unsigned int userSigGroupStart = 0;
	switch( currentInstrumentType ) {

	case csc::keInstrumentType_DPin96:
	    if( false == bDPIN96SetFlag ) {
		userSigGroupStart = dpin96::IC_VPM_User_StartGrp;
		unsigned int numOfUserSigGroup = 0x2000 - userSigGroupStart;
		addInstrumentToSystem (  bDPIN96SetFlag, instrumentType_ID, userSigGroupStart,
					 numOfUserSigGroup,
					 dpin96::NUM_OF_CHNLS_PER_BRD);
		m_freeSigGroupNumber = userSigGroupStart;
		userSigGroupStart = 0;
	    }

	    createDpin96SignalGroups(slots, site, numOfBrdsRegistered);
	    index = 0;

	    break;

	case csc::keInstrumentType_DPS16:
	    if ( false == bDPS16SetFlag ) {
		const unsigned int dps16ChannelCount = 30;
		addInstrumentToSystem (  bDPS16SetFlag, instrumentType_ID, userSigGroupStart,
					 m_numSgrp, dps16ChannelCount );
		m_freeSigGroupNumber = userSigGroupStart;
	    }

	    createDps16SignalGroups(instrumentType_ID, site, numOfBrdsRegistered, slot);

	    ++numOfBrdsRegistered;
	    break;

	case csc::keInstrumentType_DIBU:
	    if ( false == bDibuSetFlag ) {
		const unsigned int dibuChannelCount = 256;
		addInstrumentToSystem (  bDibuSetFlag, instrumentType_ID, userSigGroupStart,
					 dibuChannelCount, dibuChannelCount );
		m_freeSigGroupNumber = userSigGroupStart;
	    }

	    createDibuSignalGroups(instrumentType_ID, site, numOfBrdsRegistered, slot);

	    ++numOfBrdsRegistered;
	    break;


	case csc::keInstrumentType_VIS16:
	    if ( false == bVis16SetFlag ) {
		const unsigned int vis16ChannelCount = 24;
		addInstrumentToSystem ( bVis16SetFlag, instrumentType_ID, userSigGroupStart,
					vis16ChannelCount, vis16ChannelCount);
		m_freeSigGroupNumber = userSigGroupStart;
	    }

	    createDVis16SignalGroups(instrumentType_ID, site, numOfBrdsRegistered, slot);

	default :
	    break;

	}//end of switch
    }// end of config loop
}

/*------------------------------------------------------------------------------
 *
 *
 */
csc::teInstrumentType CSCDiagSigGroup::getInstrumentTypeFor(csc::Slot slot)
{
    csc::InstrumentTypeID instrumentType_ID = getInstrumentTypeID(slot);
    return getInstrumentType(instrumentType_ID);
}


/*------------------------------------------------------------------------------
 *
 *
 */
csc::InstrumentTypeID
CSCDiagSigGroup::getInstrumentTypeID(csc::Slot slot)
{
    CSCTHConfigMap::SlotConfigMap &entry = getSlotConfigMap(slot);
    return createInstrumentTypeID(entry.get_m_instrumentType(), 0);
}

/*------------------------------------------------------------------------------
 *
 *
 */
CSCTHConfigMap::SlotConfigMap &CSCDiagSigGroup::getSlotConfigMap(csc::Slot slot)
{
    return CSCTHConfigMap::getInstance()->getConfigMapBySlot(slot);
}

/*------------------------------------------------------------------------------
 *
 *
 */
void CSCDiagSigGroup::addInstrumentToSystem ( bool&	            instrumentAdded,
					      csc::InstrumentTypeID instrumentType_ID,
					      unsigned int          userGroupStart,
					      unsigned int          numOfUserSigGroup,
					      unsigned int          channCount )
{
    m_numberOfSignalsPerInstrument = channCount;
    m_ResMapIfImpl->getResMap()->addInstrumentType( getInstrumentType(instrumentType_ID),
						    numOfUserSigGroup, userGroupStart, channCount ) ;
    instrumentAdded = true;
}


/*------------------------------------------------------------------------------
 *
 *
 */
void CSCDiagSigGroup::createDpin96SignalGroups(SlotList &slots,
						 unsigned int             site,
						 csc::UINT32&             numOfBrdsRegistered )
{
    csc::UINT32 uiSignalIdAll     = 0;
    csc::UINT32 uiSignalIdEven    = 0;
    csc::UINT32 uiSignalIdOdd     = 0;
    csc::UINT32 uiSignalIdUtil1   = 0;
    csc::UINT32 uiSignalIdUtil2   = 0;
    csc::UINT32 uiSignalIdUtil3   = 0;
    csc::UINT32 uiSignalIdUtil4   = 0;
    csc::UINT32 uiSignalIdUtilAll = 0;

    for (SlotList::iterator itr(slots.begin()), iEnd(slots.end()) ; itr != iEnd; ++itr) {
	csc::Slot slot = *itr;
	csc::InstrumentTypeID instrumentType_ID = getInstrumentTypeID(slot);

	if ( getInstrumentType ( instrumentType_ID ) != csc::keInstrumentType_DPin96 ) {
	    continue;
	}

	if ( 0 == uiSignalIdAll ) {

	    createDpin96signalIds ( instrumentType_ID,
				    uiSignalIdAll,     uiSignalIdEven,  uiSignalIdOdd,
				    uiSignalIdUtilAll, uiSignalIdUtil1, uiSignalIdUtil2,
				    uiSignalIdUtil3,   uiSignalIdUtil4 );

	}


	createDpin96SignalGroups ( instrumentType_ID, site, numOfBrdsRegistered,
				   slot,
				   uiSignalIdAll,     uiSignalIdEven,  uiSignalIdOdd,
				   uiSignalIdUtilAll, uiSignalIdUtil1, uiSignalIdUtil2,
				   uiSignalIdUtil3,   uiSignalIdUtil4);

	++numOfBrdsRegistered;

    }
    slots.clear();
}

/*------------------------------------------------------------------------------
 *
 *
 */
void CSCDiagSigGroup::createDpin96signalIds ( csc::InstrumentTypeID instrumentType_ID,
					      csc::UINT32&          uiSignalIdAll,
					      csc::UINT32&          uiSignalIdEven,
					      csc::UINT32&          uiSignalIdOdd,
					      csc::UINT32&          uiSignalIdUtilAll,
					      csc::UINT32&          uiSignalIdUtil1,
					      csc::UINT32&          uiSignalIdUtil2,
					      csc::UINT32&          uiSignalIdUtil3,
					      csc::UINT32&          uiSignalIdUtil4)

{
    uiSignalIdAll = createSignalID ( instrumentType_ID, nextFreeSigGroupNumber ( ) );
    addToSignalMap ( uiSignalIdAll, CSC::Diag::SigAllChannel, 0);

    uiSignalIdEven = createSignalID ( instrumentType_ID, nextFreeSigGroupNumber ( ) );
    addToSignalMap ( uiSignalIdEven, CSC::Diag::SigEvenChnls, 0);

    uiSignalIdOdd = createSignalID ( instrumentType_ID, nextFreeSigGroupNumber ( ) );
    addToSignalMap ( uiSignalIdOdd, CSC::Diag::SigOddChnls, 0);

    uiSignalIdUtil1 = createSignalID ( instrumentType_ID, nextFreeSigGroupNumber ( ) );
    addToSignalMap ( uiSignalIdUtil1, CSC::Diag::SigUtil_0, 0);

    uiSignalIdUtil2 = createSignalID ( instrumentType_ID, nextFreeSigGroupNumber ( ) );
    addToSignalMap ( uiSignalIdUtil2, CSC::Diag::SigUtil_1, 0);

    uiSignalIdUtil3 = createSignalID ( instrumentType_ID, nextFreeSigGroupNumber ( ) );
    addToSignalMap ( uiSignalIdUtil3, CSC::Diag::SigUtil_2, 0);

    uiSignalIdUtil4 = createSignalID ( instrumentType_ID, nextFreeSigGroupNumber ( ) );
    addToSignalMap ( uiSignalIdUtil4, CSC::Diag::SigUtil_3, 0);

    uiSignalIdUtilAll = createSignalID ( instrumentType_ID, nextFreeSigGroupNumber ( ) );
    addToSignalMap ( uiSignalIdUtilAll, CSC::Diag::SigUtil_All, 0);
}

/*------------------------------------------------------------------------------
 *
 *
 */
void CSCDiagSigGroup::createDpin96SignalGroups ( csc::InstrumentTypeID instrumentType_ID,
						 unsigned int          SITE,
						 unsigned int          brdNum,
						 csc::Slot slot,
						 csc::UINT32           uiSignalIdAll,
						 csc::UINT32&          uiSignalIdEven,
						 csc::UINT32&          uiSignalIdOdd,
						 csc::UINT32&          uiSignalIdUtilAll,
						 csc::UINT32&          uiSignalIdUtil1,
						 csc::UINT32&          uiSignalIdUtil2,
						 csc::UINT32&          uiSignalIdUtil3,
						 csc::UINT32&          uiSignalIdUtil4)
{
    csc::UINT32 resource_ID = createResourceId(instrumentType_ID, slot, brdNum);

    CSCRM_ResMap* resMap = m_ResMapIfImpl->getResMap();

    //  add resource with ID=RESOURCE_ID, Type=INSTRUMENTTYPE_ID at (RES_MODILE, RES_SLOT) location
    resMap->addResource(resource_ID, getInstrumentType(instrumentType_ID), slot);

    //  create diagonal signal map
    csc::UINT32 uiChannel = 0;
    for ( ; uiChannel < dpin96::NUM_OF_CHNLS_PER_BRD; ++uiChannel ) {

	csc::UINT32 uiSignalID = createSignalID ( instrumentType_ID, nextFreeSigGroupNumber () );
	resMap->addSignal(uiSignalID, SIGTYPE_INOUT, SITE, resource_ID, uiChannel);

	addToSignalMap(uiSignalID, uiChannel + (brdNum * dpin96::NUM_OF_CHNLS_PER_BRD), slot);

	//  add it to ALL signal group
	resMap->addSignalGroup( uiSignalIdAll, SITE, resource_ID, uiChannel);

	if ( uiChannel & 1 ) resMap->addSignalGroup( uiSignalIdOdd, SITE, resource_ID, uiChannel);
	else resMap->addSignalGroup( uiSignalIdEven, SITE, resource_ID, uiChannel);
    }

    resMap->addSignalGroup( uiSignalIdUtil1, SITE, resource_ID, 0);
    resMap->addSignalGroup( uiSignalIdUtil2, SITE, resource_ID, 0);
    resMap->addSignalGroup( uiSignalIdUtil3, SITE, resource_ID, 0);
    resMap->addSignalGroup( uiSignalIdUtil4, SITE, resource_ID, 0);
    resMap->addSignalGroup( uiSignalIdUtilAll, SITE, resource_ID, 0);
}

/*------------------------------------------------------------------------------
 *
 *
 */
void CSCDiagSigGroup::createDibuSignalGroups ( csc::InstrumentTypeID instrumentType_ID,
					       unsigned int          site,
					       unsigned int          numOfBrdsRegistered,
					       csc::Slot slot)
{

    csc::UINT32 resource_ID = createResourceId(instrumentType_ID, slot, numOfBrdsRegistered);

    CSCRM_ResMap* resMap = m_ResMapIfImpl->getResMap();

    //  add resource with ID=RESOURCE_ID,
    resMap->addResource(resource_ID, getInstrumentType(instrumentType_ID), slot);

    createSignalIdForDibuCbit(resource_ID, instrumentType_ID, site, slot);

    createSignalIdForDibuPowerSupply(resource_ID, instrumentType_ID, site, slot);

    createSignalIdForDibuDibSense(resource_ID, instrumentType_ID, site, slot);

    createSignalIdForDibuCalBus(resource_ID, instrumentType_ID, site, slot);

    createSignalIdForDibuGpio(resource_ID, instrumentType_ID, site, slot);

    createSignalIdForDibuIdProm(resource_ID, instrumentType_ID, site, slot);

    createSignalIdForDibuUserI2C(resource_ID, instrumentType_ID, site, slot);

    createSignalIdForDibuSpi(resource_ID, instrumentType_ID, site, slot);

}

void CSCDiagSigGroup::createSignalIdForDibuCbit ( csc::UINT32           resource_ID,
						  csc::InstrumentTypeID instrumentType_ID,
						  unsigned int          site,
						  csc::Slot slot)
{
    createSignalIdForDibuCommon(resource_ID, instrumentType_ID, site, slot, DIBU_FIRST_CBIT, DIBU_LAST_CBIT);

    createTwoSiteSignalIdForDibuCbit(resource_ID, instrumentType_ID, site, slot);
}

void CSCDiagSigGroup::createTwoSiteSignalIdForDibuCbit ( csc::UINT32           resource_ID,
							 csc::InstrumentTypeID instrumentType_ID,
							 unsigned int          site,
							 csc::Slot slot)

{
    CSCRM_ResMap* resMap = m_ResMapIfImpl->getResMap();

    const static unsigned int NUM_OF_CBITS = DIBU_LAST_CBIT - DIBU_FIRST_CBIT + 1;
    unsigned int cbitArray[ NUM_OF_CBITS ];

    unsigned int index = 0;
    for ( unsigned int cbitNum = DIBU_LAST_CBIT; index < NUM_OF_CBITS; cbitNum -= 1, index++ ) {
	cbitArray[ index ] = cbitNum;
    }

    csc::UINT32 uiSignalID = createSignalID( instrumentType_ID , nextFreeSigGroupNumber ( ) );

    for (unsigned int site = 1; site < 3; ++site) {
	for ( index  = site - 1; index < NUM_OF_CBITS; index += 2 ) {
	    resMap->addSignalGroup( uiSignalID, site, resource_ID, cbitArray [ index ] );
	}
    }

    addToSignalMap(uiSignalID, TwoSiteDibuSigId, slot);

}

void CSCDiagSigGroup::createSignalIdForDibuPowerSupply ( csc::UINT32           resource_ID,
							 csc::InstrumentTypeID instrumentType_ID,
							 unsigned int          site,
							 csc::Slot slot)
{
    createSignalIdForDibuCommon ( resource_ID, instrumentType_ID,
				  site, slot, DIBU_FIRST_POWER_SUPPLY, DIBU_LAST_POWER_SUPPLY);
}

void CSCDiagSigGroup::createSignalIdForDibuDibSense ( csc::UINT32           resource_ID,
						      csc::InstrumentTypeID instrumentType_ID,
						      unsigned int          site,
						      csc::Slot slot)
{
    createSignalIdForDibuCommon ( resource_ID, instrumentType_ID,
				  site, slot, DIBU_FIRST_DIB_SENSE, DIBU_LAST_DIB_SENSE);
}

void CSCDiagSigGroup::createSignalIdForDibuCalBus ( csc::UINT32           resource_ID,
						    csc::InstrumentTypeID instrumentType_ID,
						    unsigned int          site,
						    csc::Slot slot)
{
    createSignalIdForDibuCommon ( resource_ID, instrumentType_ID,
				  site, slot, DIBU_FIRST_CAL_BUS, DIBU_LAST_CAL_BUS);
}


void CSCDiagSigGroup::createSignalIdForDibuGpio ( csc::UINT32           resource_ID,
						  csc::InstrumentTypeID instrumentType_ID,
						  unsigned int          site,
						  csc::Slot slot)
{
    createSignalIdForDibuCommon ( resource_ID, instrumentType_ID,
				  site, slot, DIBU_FIRST_GPIO, DIBU_LAST_GPIO);

}


void CSCDiagSigGroup::createSignalIdForDibuIdProm ( csc::UINT32           resource_ID,
						    csc::InstrumentTypeID instrumentType_ID,
						    unsigned int          site,
						    csc::Slot slot)
{
    createSignalIdForDibuCommon ( resource_ID, instrumentType_ID,
				  site, slot, DIBU_FIRST_IDPROM_I2C, DIBU_LAST_IDPROM_I2C);
}


void CSCDiagSigGroup::createSignalIdForDibuUserI2C ( csc::UINT32           resource_ID,
						     csc::InstrumentTypeID instrumentType_ID,
						     unsigned int          site,
						     csc::Slot slot)
{
    createSignalIdForDibuCommon ( resource_ID, instrumentType_ID,
				  site, slot, DIBU_FIRST_USER_I2C, DIBU_LAST_USER_I2C);

}


void CSCDiagSigGroup::createSignalIdForDibuSpi ( csc::UINT32           resource_ID,
						 csc::InstrumentTypeID instrumentType_ID,
						 unsigned int          site,
						 csc::Slot slot)
{
    createSignalIdForDibuCommon ( resource_ID, instrumentType_ID,
				  site, slot, DIBU_FIRST_SPI, DIBU_LAST_SPI);

}

void CSCDiagSigGroup::createSignalIdForDibuCommon ( csc::UINT32           resource_ID,
						    csc::InstrumentTypeID instrumentType_ID,
						    unsigned int          site,
						    csc::Slot slot,
						    unsigned int          startRsrcNum,
						    unsigned int          endRsrcNum )
{

    CSCRM_ResMap* resMap = m_ResMapIfImpl->getResMap();

    for ( unsigned int rsrc = startRsrcNum; rsrc <= endRsrcNum; ++rsrc ) {

	csc::UINT32 uiSignalID = createSignalID( instrumentType_ID , nextFreeSigGroupNumber ( ) );

	addToSignalMap(uiSignalID, rsrc, slot);

	resMap->addSignal( uiSignalID, SIGTYPE_INOUT, site, resource_ID, rsrc );
    }
}


/*------------------------------------------------------------------------------
 *
 *
 */
void CSCDiagSigGroup::createDVis16SignalGroups ( csc::InstrumentTypeID instrumentType_ID,
						 unsigned int          SITE,
						 unsigned int          numOfBrdsRegistered,
						 csc::Slot slot)
{

    csc::UINT32 resource_ID = createResourceId(instrumentType_ID, slot, numOfBrdsRegistered);

    CSCRM_ResMap* resMap = m_ResMapIfImpl->getResMap();

    //  add resource with ID=RESOURCE_ID, Type=INSTRUMENTTYPE_ID at (RES_MODILE, RES_SLOT) location
    resMap->addResource(resource_ID, getInstrumentType(instrumentType_ID), slot);

    //  create diagonal signal map
    const csc::UINT32 VIS16CHANNEL_COUNT = 16;
    csc::UINT32 uiChannel = 0;
    for ( uiChannel = 0; uiChannel < VIS16CHANNEL_COUNT; ++uiChannel) {
	csc::UINT32 uiSignalID = createSignalID ( instrumentType_ID, uiChannel );
	resMap->addSignal(uiSignalID, SIGTYPE_INOUT, SITE, resource_ID, uiChannel);
    }

    //  add ALL signal group
    csc::UINT32 uiSignalID = createSignalID ( instrumentType_ID, VIS16CHANNEL_COUNT );
    for ( uiChannel = 0; uiChannel < VIS16CHANNEL_COUNT; ++uiChannel) {
	resMap->addSignalGroup( uiSignalID, SITE, resource_ID, uiChannel);
    }
}

/*------------------------------------------------------------------------------
 *
 *
 */
void CSCDiagSigGroup::createDps16SignalGroups ( csc::InstrumentTypeID instrumentType_ID,
						unsigned int          site,
						unsigned int          numOfBrdsRegistered,
						csc::Slot slot)
{

    csc::UINT32 resource_ID = createResourceId(instrumentType_ID, slot, numOfBrdsRegistered);

    CSCRM_ResMap* resMap = m_ResMapIfImpl->getResMap();

    //  add resource with ID=RESOURCE_ID,
    resMap->addResource(resource_ID, getInstrumentType(instrumentType_ID), slot);

    // Adding sigID0 -- 1sigID for all boards
    createSignalIdForEachDpsOnAnInstrument(resource_ID, instrumentType_ID, site, slot);

    createSignalIdForAllDpsOnAnInstrument(resource_ID, instrumentType_ID, site, slot);

    createSignalIdForAll4AmpDps(resource_ID, instrumentType_ID, site, slot);

    createSignalIdForEach4AmpDps(resource_ID, instrumentType_ID, site, slot);

    createSignalIdForAll8AmpDps(resource_ID, instrumentType_ID, site, slot);

    createSignalIdForEach8AmpDps(resource_ID, instrumentType_ID, site, slot);

    createSignalIdForAll16AmpDps(resource_ID, instrumentType_ID, site, slot);

    createSignalIdForEach16AmpDps(resource_ID, instrumentType_ID, site, slot);

    createTwoMoreDps16Sites(resource_ID, instrumentType_ID, slot);
}


/*------------------------------------------------------------------------------
 *
 *
 */
csc::UINT32 CSCDiagSigGroup::createResourceId ( csc::InstrumentTypeID instrumentType_ID,
						csc::Slot slot,
						csc::UINT32           numOfBrdsRegistered )
{
    csc::ResID resID = 0;

    setInstrumentIDInResID(resID, instrumentType_ID);
    setSlotInResID(resID, slot);
    setBoardNoInResID( resID, numOfBrdsRegistered);

    return resID;
}

/*------------------------------------------------------------------------------
 *
 *
 */
void CSCDiagSigGroup::createSignalIdForAllDpsOnAnInstrument ( csc::UINT32           resource_ID,
							      csc::InstrumentTypeID instrumentType_ID,
							      unsigned int          site,
							      csc::Slot slot)
{
    CSCRM_ResMap* resMap = m_ResMapIfImpl->getResMap();

    csc::UINT32 uiSignalID = createSignalID( instrumentType_ID, nextFreeSigGroupNumber ( ) );

    addToSignalMap(uiSignalID, CSC::Diag::SigAllChannel, slot);

    for ( csc::UINT32 uiChannel = 0; uiChannel < 30; ++uiChannel) {
	resMap->addSignalGroup(uiSignalID, site, resource_ID, uiChannel);
    }

}

/*------------------------------------------------------------------------------
 *
 *
 */
void CSCDiagSigGroup::createSignalIdForEachDpsOnAnInstrument ( csc::UINT32           resource_ID,
							       csc::InstrumentTypeID instrumentType_ID,
							       unsigned int          site,
							       csc::Slot slot)
{

    CSCRM_ResMap* resMap = m_ResMapIfImpl->getResMap();

    for ( unsigned int uiChannel = 0; uiChannel < static_cast<unsigned int>(dps16::numPhysicalDPS); ++uiChannel) {

	csc::UINT32 uiSignalID = createSignalID( instrumentType_ID , nextFreeSigGroupNumber ( ) );

	addToSignalMap(uiSignalID, uiChannel, slot);

	resMap->addSignal( uiSignalID, SIGTYPE_INOUT, site, resource_ID, uiChannel);
    }

}

/*------------------------------------------------------------------------------
 *
 *
 */
void CSCDiagSigGroup::createSignalIdForAll4AmpDps( csc::UINT32           resource_ID,
						   csc::InstrumentTypeID instrumentType_ID,
						   unsigned int          site,
						   csc::Slot slot)
{
    CSCRM_ResMap* resMap = m_ResMapIfImpl->getResMap();

    // create signal id for all 4 amp elements
    csc::UINT32 uiSignalID = createSignalID (instrumentType_ID, nextFreeSigGroupNumber ( ) );

    addToSignalMap(uiSignalID, CSC::Diag::SigAll4Amp, slot);

    for ( csc::UINT32 uiChannel = 16; uiChannel < 24; ++uiChannel)  {
	resMap->addSignalGroup(uiSignalID, site, resource_ID, uiChannel);
    }

}

/*------------------------------------------------------------------------------
 *
 *
 */
void CSCDiagSigGroup::createSignalIdForEach4AmpDps ( csc::UINT32           resource_ID,
						     csc::InstrumentTypeID instrumentType_ID,
						     unsigned int          site,
						     csc::Slot slot)
{
    CSCRM_ResMap* resMap = m_ResMapIfImpl->getResMap();

    //gang of 2 elements
    for ( csc::UINT32 uiChannel = 16; uiChannel < 24; ++uiChannel )  {

	csc::UINT32 uiSignalID = createSignalID (instrumentType_ID, nextFreeSigGroupNumber ( ) );

	addToSignalMap(uiSignalID, uiChannel, slot);

	resMap->addSignal( uiSignalID, SIGTYPE_INOUT, site, resource_ID, uiChannel );
    }
}

/*------------------------------------------------------------------------------
 *
 *
 */
void CSCDiagSigGroup::createSignalIdForAll8AmpDps( csc::UINT32           resource_ID,
						   csc::InstrumentTypeID instrumentType_ID,
						   unsigned int          site,
						   csc::Slot slot)
{
    CSCRM_ResMap* resMap = m_ResMapIfImpl->getResMap();

    // create signal id for all 8 amp elements
    csc::UINT32 uiSignalID = createSignalID ( instrumentType_ID, nextFreeSigGroupNumber ( ) );

    addToSignalMap(uiSignalID, CSC::Diag::SigAll8Amp, slot);

    for ( csc::UINT32 uiChannel = 24; uiChannel < 28; ++uiChannel)  {
	resMap->addSignalGroup(uiSignalID, site, resource_ID, uiChannel);
    }
}

/*------------------------------------------------------------------------------
 *
 *
 */
void CSCDiagSigGroup::createSignalIdForEach8AmpDps ( csc::UINT32           resource_ID,
						     csc::InstrumentTypeID instrumentType_ID,
						     unsigned int          site,
						     csc::Slot slot)
{
    CSCRM_ResMap* resMap = m_ResMapIfImpl->getResMap();

    //gang of 4 elements
    for ( csc::UINT32 uiChannel = 24; uiChannel < 28; ++uiChannel )  {

	csc::UINT32 uiSignalID = createSignalID ( instrumentType_ID , nextFreeSigGroupNumber ( ) );

	addToSignalMap(uiSignalID, uiChannel, slot);

	resMap->addSignal( uiSignalID, SIGTYPE_INOUT, site, resource_ID, uiChannel );
    }
}

/*------------------------------------------------------------------------------
 *
 *
 */
void CSCDiagSigGroup::createSignalIdForAll16AmpDps( csc::UINT32           resource_ID,
						    csc::InstrumentTypeID instrumentType_ID,
						    unsigned int          site,
						    csc::Slot slot)
{
    CSCRM_ResMap* resMap = m_ResMapIfImpl->getResMap();

    // create signal id for all 16 amp elements
    csc::UINT32 uiSignalID = createSignalID ( instrumentType_ID, nextFreeSigGroupNumber ( ) );

    addToSignalMap(uiSignalID, CSC::Diag::SigAll16Amp, slot);

    for ( csc::UINT32 uiChannel = 28; uiChannel < 30; ++uiChannel)  {
	resMap->addSignalGroup(uiSignalID, site, resource_ID, uiChannel);
    }
}

/*------------------------------------------------------------------------------
 *
 *
 */
void CSCDiagSigGroup::createSignalIdForEach16AmpDps ( csc::UINT32           resource_ID,
						      csc::InstrumentTypeID instrumentType_ID,
						      unsigned int          site,
						      csc::Slot slot)
{
    CSCRM_ResMap* resMap = m_ResMapIfImpl->getResMap();

    //gang of 4 elements
    for ( csc::UINT32 uiChannel = 28; uiChannel < 30; ++uiChannel )  {

	csc::UINT32 uiSignalID = createSignalID ( instrumentType_ID, nextFreeSigGroupNumber ( ) );

	addToSignalMap(uiSignalID, uiChannel, slot);

	resMap->addSignal( uiSignalID, SIGTYPE_INOUT, site, resource_ID, uiChannel );
    }
}

/*------------------------------------------------------------------------------
 *
 *
 */
void CSCDiagSigGroup::createTwoMoreDps16Sites ( csc::UINT             resource_ID,
						csc::InstrumentTypeID instrumentType_ID,
						csc::Slot slot)
{
    CSCRM_ResMap* resMap = m_ResMapIfImpl->getResMap();

    csc::UINT32 uiSignalID = createSignalID ( instrumentType_ID, nextFreeSigGroupNumber ( ) );
    for (unsigned int site = 1; site < 3; ++site) {
	for ( unsigned int dpsNum = site % 2; dpsNum < 30; dpsNum += 2) {
	    resMap->addSignalGroup( uiSignalID, site, resource_ID, dpsNum );
	}
    }
    addToSignalMap(uiSignalID, TwoSiteSigId, slot);
}


/*------------------------------------------------------------------------------
 *
 *
 */
void CSCDiagSigGroup::addToSignalMap(csc::UINT32 signalId, unsigned int signal, csc::Slot slot)
{
    m_signalIdMap[ signal ] = signalId;
}

/*------------------------------------------------------------------------------
 *
 *
 */
csc::UINT32 CSCDiagSigGroup::signalIdFor ( unsigned int signal )
{
    csc::UINT32 signalId = 0xFFFFFFFF;


    if ( m_signalIdMap.find ( signal ) != m_signalIdMap.end ( ) ) {
	signalId = m_signalIdMap[ signal ];
    }


    return signalId;
}

/*------------------------------------------------------------------------------
 *
 *
 */
csc::UINT32 CSCDiagSigGroup::signalIdFor(unsigned int signal, csc::Slot slot)
{
    return signalIdFor ( signal );
}

/*------------------------------------------------------------------------------
 *
 *
 */
void CSCDiagSigGroup::setQualifiedSite ( const std::vector<int>& validSites )
{
    csc::UINT32 qualSiteBits[8];

    memset ( qualSiteBits, 0, sizeof ( qualSiteBits ) );

    int numOfSites = -1;

    for ( std::vector<int>::const_iterator itor = validSites.begin ( );
	  itor != validSites.end ( ); ++itor ) {
	assert ( *itor >= 0 );
	int index  = *itor / 32;
	int offset = *itor % 32;
	qualSiteBits[ index ] |= 1 << offset;
	if ( *itor >= numOfSites ) numOfSites = *itor + 1;
    }

    m_IManager->setQualifySite( ((numOfSites != -1 ) || (static_cast<unsigned int>(numOfSites) > m_numSite))
				? numOfSites : m_numSite, qualSiteBits);
}
