//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: DIBUType.cpp $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2005 Credence Systems Corporation
//
// Version: 1.0
// 
//
//-------------------------------------------------------------------

#include <sstream>

#include "DIBUType.h"
#include "CSCRM_SigSiteMapImpl.h"
#include "CSCTracer.h"
#include "idTranslations.h"
#include "CSCEventTypeUtils.h"
#include "testerbus/manager/TesterBusIf.h"

using namespace csc;
using namespace CSC::Services;
using namespace CSC::Services::Dibu;
using namespace CSC::DMD;
using namespace LTXC;

//##ModelId=3F28460E0248
DIBUType::DIBUType()
{
    init  ( );
}

DIBUType::DIBUType( CSCRM_ResMapInterface* pRsMap )
{
    m_pRsMap = pRsMap;

    init ( );
}


DIBUType::~DIBUType()
{
    clearDibuCardImpMap ( );

    clearSigIdDescriptorMap ( );
}

teInstrumentType
DIBUType::getInstrumentTypeId ( ) 
{
    return keInstrumentType_DIBU;
}

bool 
DIBUType::isDibuPresent(unsigned int slot)
{
    return  m_DibuCardImpMap.find(slot) != m_DibuCardImpMap.end();
}


void DIBUType::init ( ) 
{
    m_MsgDrv = CSCMessageDriverInterface::getInstance();

    SigIdDescriptor::createResourceTypeOfChannels ( );
}


bool DIBUType::enrollDriver(csc::UINT32 slot, Core::InstrumentInfo const *instInfo)
{
  if (m_DibuCardImpMap.find(slot) != m_DibuCardImpMap.end() || !m_DibuCardImpMap[slot])
    m_DibuCardImpMap[slot] = new DIBUCardImp(instInfo, slot, "");
  return true;
}


void DIBUType::initInstruments()
{
    SlotDibuCardImpMap::iterator itor = m_DibuCardImpMap.begin ( );
    for( ; itor !=  m_DibuCardImpMap.end( ) ; ++itor ) {
	itor->second->init ( );
    }
}    


bool DIBUType::loadResource(csc::UINT32 slot, CSCRM_SigSiteMap* pSigSiteMap)
{
    // nothing to load to the hardware
    return true;
}

bool DIBUType::updateHWPinGrp(csc::UINT32 slot, csc::UINT32 grpID, CSCRM_SigSiteMap *pSigSiteMap)
{
    // nothing to load to the hardware
    return true;
}

bool DIBUType::generateTables(csc::UINT32 sigGroupCount,
			      csc::UINT32 siteCount, 
			      csc::UINT32 channelCount,
			      CSCRM_SigSiteMap* pSigSiteMap)
{

    return true;
}


bool DIBUType::setTableInfo( csc::SignalID sigGroupID, 
			     csc::Site site,
			     csc::Channel channel,
			     CSCRM_SigSiteMap *pSigSiteMap, 
			     bool bGroup, 
			     CSCSignalType sigType )
{
    return true;
}


bool  DIBUType::getQualifySite( int &siteCount, 
				csc::UINT32 *qualifiedSiteBits )
{
    return true;
}


/*
 * This routine gets called to set the qualified sites. 
 * Since the hardware does not have any idea of sites it is
 * all done in software. What we do in this routine is clear
 * our notion of what channels are associated with the signal
 * groups the user is using. The table that maps signal group
 * to channels as a signal goup Id is used.
 */
bool  DIBUType::setQualifySite( int siteCount, 
			        csc::UINT32 *qualifiedSiteBits )
{
    clearSigIdDescriptorMap ( );
    return true;
}

bool  DIBUType::updateQualifySite( int siteCount, int wordOffset, int wordCount, 
			        csc::UINT32 *qualifiedSiteBits )
{
    clearSigIdDescriptorMap ( );
    return true;
}


/*
 * This routine is called at start of a test. It informs all the
 * dibu cards it knows of it is start of test.
 */
void DIBUType::sot() 
{
    SlotDibuCardImpMap::iterator itor = m_DibuCardImpMap.begin ( );
    for( ; itor !=  m_DibuCardImpMap.end( ) ; ++itor ) {
	itor->second->sot();
    }
}

/*
 * This routine is called at end of a test. It informs all the
 * dibu cards it knows of it is end of test
 */
void DIBUType::eot() 
{
    SlotDibuCardImpMap::iterator itor = m_DibuCardImpMap.begin ( );
    for( ; itor !=  m_DibuCardImpMap.end( ) ; ++itor ) {
	itor->second->eot();
    }
}

/*
 * This routine is called when the user loads his test porgram.
 *  It informs all the dibu cards it knows of that a test program is
 *  being laoded.
 */
void DIBUType::loadInit() 
{
    SlotDibuCardImpMap::iterator itor = m_DibuCardImpMap.begin ( );
    for( ; itor !=  m_DibuCardImpMap.end( ) ; ++itor ) {
	itor->second->loadInit();
    }
}


/*
 * This routine is called when the user unloads his test porgram.
 *  It informs all the dibu cards it knows of that a test program is
 *  being unlaoded.
 */
void DIBUType::unload() 
{
    SlotDibuCardImpMap::iterator itor = m_DibuCardImpMap.begin ( );
    for( ; itor !=  m_DibuCardImpMap.end( ) ; ++itor ) {
	itor->second->unload();
    }
}


/*
 * This routine set the id prom on the user dut interface board.
 * it has not been tested or used.
 */
void DIBUType::setIDPromStr ( csc::SignalID                    sigGroupID, 
			      const std::vector<std::string>&  promId )
{
    SlotVector brdList;
    getBrdListBySigID ( sigGroupID, brdList );

    SlotVector::const_iterator itor = brdList.begin ( );

    for ( int i = 0; itor != brdList.end( ) ; ++itor, ++i ) {
	m_DibuCardImpMap [ *itor ]->setIDPromStr ( promId [ i ] );
    }
}

/*
 * This routine gets the id prom on the user dut interface board.
 * it has not been tested or used.
 */
void DIBUType::getIDPromStr ( csc::SignalID              sigGroupID, 
			      std::vector<std::string>&  promId )
{
    SlotVector brdList;
    getBrdListBySigID ( sigGroupID, brdList );

    SlotVector::const_iterator itor = brdList.begin ( );

    promId.clear ( );
    for ( ; itor != brdList.end( ) ; ++itor ) {
	std::string id;
	m_DibuCardImpMap [ *itor ]->getIDPromStr ( id );
	promId.push_back ( id );
    }
}

/*
 * This routine 
 */
bool
DIBUType::isBpmAccessable ( unsigned int module )
{
    bool backPlaneIsAccessable = false;

    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int slotDibu = translator.physicalCageSlot2systemSlot(module, 9);
    if (m_DibuCardImpMap.find(slotDibu) != m_DibuCardImpMap.end()) {
	backPlaneIsAccessable = m_DibuCardImpMap[slotDibu]->isBpmAccessable(module);
    }

    return backPlaneIsAccessable;
}

/*
 * This routine 
 */
bool
DIBUType::setBpmInstrumentFailMask ( unsigned int module,
				     unsigned int slot,
				     bool         instrumentMaskState )
{
    bool didSetInstrumentFailMask = false;

    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int slotDibu = translator.physicalCageSlot2systemSlot(module, 9);
    if (m_DibuCardImpMap.find(slotDibu) != m_DibuCardImpMap.end()) {
	didSetInstrumentFailMask = m_DibuCardImpMap[slotDibu]->setBpmInstrumentFailMask(module, slot, instrumentMaskState);
    }

    return didSetInstrumentFailMask;
}

/*
 * This routine 
 */
bool
DIBUType::setBpmInstrumentFailMask ( unsigned int                     module,
				     const std::vector<unsigned int>& vSlot,
				     bool                             instrumentMaskState)
{
    bool didSetInstrumentFailMask = false;

    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int slotDibu = translator.physicalCageSlot2systemSlot(module, 9);
    if (m_DibuCardImpMap.find(slotDibu) != m_DibuCardImpMap.end()) {
	didSetInstrumentFailMask = m_DibuCardImpMap[slotDibu]->setBpmInstrumentFailMask(module, vSlot, instrumentMaskState);
    }

    return didSetInstrumentFailMask;
}

/*
 * This routine 
 */
bool
DIBUType::getBpmInstrumentFailMask ( unsigned int module,
				     unsigned int slot,
				     bool&        instrumentMaskState )
{
    bool gotInstrumentFailMask = false;

    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int slotDibu = translator.physicalCageSlot2systemSlot(module, 9);
    if (m_DibuCardImpMap.find(slotDibu) != m_DibuCardImpMap.end()) {
	gotInstrumentFailMask = m_DibuCardImpMap[slotDibu]->getBpmInstrumentFailMask(module, slot, instrumentMaskState);
    }

    return gotInstrumentFailMask;
}


/*
 * This routine 
 */
bool
DIBUType::setInterModuleTriggerMask ( unsigned int module,
				      bool         allowInterModuleTrigger )
{
    bool didSetInterModuleTriggerMask = false;

    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int slotDibu = translator.physicalCageSlot2systemSlot(module, 9);
    if (m_DibuCardImpMap.find(slotDibu) != m_DibuCardImpMap.end()) {
	 didSetInterModuleTriggerMask = m_DibuCardImpMap[slotDibu]->setInterModuleTriggerMask(module, allowInterModuleTrigger);
    }

    return didSetInterModuleTriggerMask;
}


/*
 * This routine 
 */
bool
DIBUType::setBpmInstrumentFailGroup ( unsigned int module,
				      unsigned int slot, 
				      unsigned int failGroup )
{
    bool didSetInstrumentFailGroup = false;

    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int slotDibu = translator.physicalCageSlot2systemSlot(module, 9);
    if (m_DibuCardImpMap.find(slotDibu) != m_DibuCardImpMap.end()) {
	didSetInstrumentFailGroup = m_DibuCardImpMap[slotDibu]->setBpmInstrumentFailGroup(module, slot, failGroup);
    }

    return didSetInstrumentFailGroup;
}

/*
 * This routine 
 */
bool
DIBUType::setBpmInstrumentFailGroup ( unsigned int                      module,
				      const std::vector<unsigned int>&  vSlot,
				      unsigned int                      failGroup )
{
    bool didSetInstrumentFailGroup = false;

    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int slotDibu = translator.physicalCageSlot2systemSlot(module, 9);
    if (m_DibuCardImpMap.find(slotDibu) != m_DibuCardImpMap.end()) {
	didSetInstrumentFailGroup = m_DibuCardImpMap[slotDibu]->setBpmInstrumentFailGroup(module, vSlot, failGroup);
    }

    return didSetInstrumentFailGroup;
}

/*
 * This routine 
 */
bool
DIBUType::getBpmInstrumentFailGroup ( unsigned int module,
				      unsigned int slot, 
				      unsigned int& groupNumber )
{
    bool gotInstrumentFailGroup = false;

    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int slotDibu = translator.physicalCageSlot2systemSlot(module, 9);
    if (m_DibuCardImpMap.find(slotDibu) != m_DibuCardImpMap.end()) {
	gotInstrumentFailGroup = m_DibuCardImpMap[slotDibu]->getBpmInstrumentFailGroup(module, slot, groupNumber);
    }

    return gotInstrumentFailGroup;
}


/*
 * This routine 
 */
bool
DIBUType::getBpmVersionInfo ( unsigned int  module,
			      unsigned int& versionInfo )
{
    bool gotVersionInfo = false;

    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int slotDibu = translator.physicalCageSlot2systemSlot(module, 9);
    if (m_DibuCardImpMap.find(slotDibu) != m_DibuCardImpMap.end()) {
	gotVersionInfo = m_DibuCardImpMap[slotDibu]->getBpmVersionInfo(module, versionInfo);
    }

    return gotVersionInfo;
}

/*
 * This routine 
 */
bool
DIBUType::setBpmGlobalFailTestMask ( unsigned int module,
				     bool         failTestMask )
{
    bool didSetGlobalFailTestMask = false;

    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int slotDibu = translator.physicalCageSlot2systemSlot(module, 9);
    if (m_DibuCardImpMap.find(slotDibu) != m_DibuCardImpMap.end()) {
	didSetGlobalFailTestMask = m_DibuCardImpMap[slotDibu]->setBpmGlobalFailTestMask(module, failTestMask);
    }

    return didSetGlobalFailTestMask;
}

CSC::DMD::CSCDIBUChannelType
DIBUType::getResourceTypeOfSignal ( csc::SignalID sigGroupID,
				    csc::Site     site)
{
    CSC::DMD::CSCDIBUChannelType signalType = DIBU_HAS_NO_RESOURCE;

    std::vector<CSCRM_ResChannelPair*>* rsrcChnlList = 
	m_pRsMap->getResChannel( sigGroupID, site);
    
    if ( rsrcChnlList != 0 ) {

	std::vector<CSCRM_ResChannelPair*>::iterator itor;
	for ( itor = rsrcChnlList->begin ( ); 
	      itor != rsrcChnlList->end( ); ++itor ) {

	    // make sure this is a resource in a dibu instrument
	    csc::ResID resID = (*itor)->getResource ( );
	    if ( csc::keInstrumentType_DIBU != 
		 getInstrumentType ( getInstrumentIDByResID( resID )) ) {
		continue ;
	    }

	    csc::Channel chnl = (*itor)->getChannel ( );
	    CSC::DMD::CSCDIBUChannelType oneChnlType = 
		SigIdDescriptor::getResourceTypeOfChannel ( chnl );
	    if ( signalType == DIBU_HAS_NO_RESOURCE ) {
		signalType = oneChnlType;
	    } else if ( signalType != oneChnlType ) {
		signalType = CSC::DMD::DIBU_MIXED_RESOURCE;
	    }

	}
    }

    return signalType;
}

/*
 * This routine checks if the dut interface board is present on 
 * all the instruments associated with the signal group sigGroupID.
 * If the dut interface board is not present on any one of the
 * instruments it will return not present.
 */
CSCDIBStatus DIBUType::getDIBStatus ( csc::SignalID sigGroupID )
    
{
    CSCDIBStatus dibStatus = DIB_ABSENT;

    SlotVector brdList;
    getBrdListBySigID ( sigGroupID, brdList );

    // assume it is present
    if ( brdList.size ( ) > 0 ) dibStatus = DIB_PRESENT;

    SlotVector::const_iterator itor = brdList.begin ( );
   
    // make sure it is present on the dib boards.
    for ( ; itor != brdList.end( ) ; ++itor ) {
	if ( m_DibuCardImpMap [ *itor ]->getDIBStatus ( ) 
	     == DIB_ABSENT ) dibStatus = DIB_ABSENT;
    }

    return dibStatus;
}

void DIBUType::armDibu( csc::SignalID sigGroupID, 
			int blockNumber,
			int triggerNumber )
{
    SlotVector brdList;
    getBrdListBySigID ( sigGroupID, brdList );

    SlotVector::const_iterator itor = brdList.begin ( );
   
    for ( ; itor != brdList.end( ) ; ++itor ) {
	m_DibuCardImpMap [ *itor ]->armDibu ( blockNumber,
					      triggerNumber );
    }
}

int DIBUType::getDibuArmTriggerNumber( csc::SignalID sigGroupID,
				       int blockNumber )
{
    int triggerNumber = -1;

    SlotVector brdList;
    getBrdListBySigID ( sigGroupID, brdList );

    SlotVector::const_iterator itor = brdList.begin ( );
   
    for ( ; itor != brdList.end( ) ; ++itor ) {
	triggerNumber = m_DibuCardImpMap [ *itor ]->
	    getDibuArmTriggerNumber ( blockNumber );
    }

    return triggerNumber;
}

bool DIBUType::getDibuArmState( csc::SignalID sigGroupID,
				int blockNumber)
{
    bool armed = false;

    SlotVector brdList;
    getBrdListBySigID ( sigGroupID, brdList );

    SlotVector::const_iterator itor = brdList.begin ( );
   
    for ( ; itor != brdList.end( ) ; ++itor ) {
	armed = m_DibuCardImpMap [ *itor ]->getDibuArmState ( blockNumber );
    }
    
    return armed;
}

void DIBUType::disarmDibu( csc::SignalID sigGroupID,
			   int blockNumber )
{
    SlotVector brdList;
    getBrdListBySigID ( sigGroupID, brdList );

    SlotVector::const_iterator itor = brdList.begin ( );
   
    for ( ; itor != brdList.end( ) ; ++itor ) {
	m_DibuCardImpMap [ *itor ]->disarmDibu ( blockNumber );
    }
}

void DIBUType::sendDibuTrigger( csc::SignalID sigGroupID,
				int triggerNumber )
{
    SlotVector brdList;
    getBrdListBySigID ( sigGroupID, brdList );

    SlotVector::const_iterator itor = brdList.begin ( );
   
    for ( ; itor != brdList.end( ) ; ++itor ) {
	m_DibuCardImpMap [ *itor ]->sendDibuTrigger ( triggerNumber );
    }
}

void DIBUType::disConnectDibuTrigger( csc::SignalID sigGroupID )
{
    SlotVector brdList;
    getBrdListBySigID ( sigGroupID, brdList );

    SlotVector::const_iterator itor = brdList.begin ( );
   
    for ( ; itor != brdList.end( ) ; ++itor ) {
	m_DibuCardImpMap [ *itor ]->disConnectDibuTrigger (  );
    }
}

void DIBUType::connectDibuTrigger( csc::SignalID sigGroupID, 
				   int triggerNumber )
{
    SlotVector brdList;
    getBrdListBySigID ( sigGroupID, brdList );

    SlotVector::const_iterator itor = brdList.begin ( );
   
    for ( ; itor != brdList.end( ) ; ++itor ) {
	m_DibuCardImpMap [ *itor ]->connectDibuTrigger ( triggerNumber );
    }
}

void DIBUType::generateTrigger(SignalID sigGroupID, CSCEventType trigType)
{
    int triggerNumber;
    switch (trigType)
    {
    case (EVTTYPE_SYS_TRIG_SRC0):
        triggerNumber = 0;
        break;
    case (EVTTYPE_SYS_TRIG_SRC1):
        triggerNumber = 1;
        break;
    case (EVTTYPE_SYS_TRIG_SRC2):
        triggerNumber = 2;
        break;
    case (EVTTYPE_SYS_TRIG_SRC3):
        triggerNumber = 3;
        break;
    case (EVTTYPE_SYS_TRIG_SRC4):
        triggerNumber = 4;
        break;
    case (EVTTYPE_SYS_TRIG_SRC5):
        triggerNumber = 5;
        break;
    case (EVTTYPE_SYS_TRIG_SRC6):
        triggerNumber = 6;
        break;
    case (EVTTYPE_SYS_TRIG_SRC7):
        triggerNumber = 7;
        break;
    case (EVTTYPE_SYS_TRIG_SRC8):
        triggerNumber = 8;
        break;
    case (EVTTYPE_SYS_TRIG_SRC9):
        triggerNumber = 9;
        break;
    default:
        CSCErrorInvalidSystemEventType e("Non-system event type is used for soft triggering");
        e.setFormattedMessage(e.getFormat(), CSCEventTypeUtils::getEventTypeName(trigType));
        THROW_FORMAT(e);
    }
    // DIBUCardImp::sendDibuTrigger connects Dibu trigger, so no need to call it beforehand
    //connectDibuTrigger(sigGroupID, triggerNumber);
    sendDibuTrigger(sigGroupID, triggerNumber);
    disConnectDibuTrigger(sigGroupID);
}

void DIBUType::resetTriggerMonitor(SignalID sigGroupID, CSCEventType trigType)
{
    int triggerNumber;
    switch (trigType)
    {
    case (EVTTYPE_SYS_TRIG_MON0):
        triggerNumber = 0;
        break;
    case (EVTTYPE_SYS_TRIG_MON1):
        triggerNumber = 1;
        break;
    case (EVTTYPE_SYS_TRIG_MON2):
        triggerNumber = 2;
        break;
    case (EVTTYPE_SYS_TRIG_MON3):
        triggerNumber = 3;
        break;
    case (EVTTYPE_SYS_TRIG_MON4):
        triggerNumber = 4;
        break;
    case (EVTTYPE_SYS_TRIG_MON5):
        triggerNumber = 5;
        break;
    case (EVTTYPE_SYS_TRIG_MON6):
        triggerNumber = 6;
        break;
    case (EVTTYPE_SYS_TRIG_MON7):
        triggerNumber = 7;
        break;
    case (EVTTYPE_SYS_TRIG_MON8):
        triggerNumber = 8;
        break;
    case (EVTTYPE_SYS_TRIG_MON9):
        triggerNumber = 9;
        break;
    default:
        CSCErrorInvalidSystemEventType e("Non-system event type is used for trigger monitoring");
        e.setFormattedMessage(e.getFormat(), CSCEventTypeUtils::getEventTypeName(trigType));
        THROW_FORMAT(e);
    }
    //  clear trigger
    disarmDibu(sigGroupID, triggerNumber);
    //  rearm trigger
    armDibu(sigGroupID, triggerNumber, triggerNumber);
}

bool DIBUType::isTriggered(SignalID sigGroupID, CSCEventType trigType)
{
    int triggerNumber;
    switch (trigType)
    {
    case (EVTTYPE_SYS_TRIG_MON0):
        triggerNumber = 0;
        break;
    case (EVTTYPE_SYS_TRIG_MON1):
        triggerNumber = 1;
        break;
    case (EVTTYPE_SYS_TRIG_MON2):
        triggerNumber = 2;
        break;
    case (EVTTYPE_SYS_TRIG_MON3):
        triggerNumber = 3;
        break;
    case (EVTTYPE_SYS_TRIG_MON4):
        triggerNumber = 4;
        break;
    case (EVTTYPE_SYS_TRIG_MON5):
        triggerNumber = 5;
        break;
    case (EVTTYPE_SYS_TRIG_MON6):
        triggerNumber = 6;
        break;
    case (EVTTYPE_SYS_TRIG_MON7):
        triggerNumber = 7;
        break;
    case (EVTTYPE_SYS_TRIG_MON8):
        triggerNumber = 8;
        break;
    case (EVTTYPE_SYS_TRIG_MON9):
        triggerNumber = 9;
        break;
    default:
        CSCErrorInvalidSystemEventType e("Non-system event type is used for trigger monitoring");
        e.setFormattedMessage(e.getFormat(), CSCEventTypeUtils::getEventTypeName(trigType));
        THROW_FORMAT(e);
    }
    return getDibuArmState(sigGroupID, triggerNumber);
}

/*
 * This routine sets the cbits associated with the signal sigGroupID.
 * The cbits are set to the value that is passed in. The value is
 * distributed to the cbits in the order that the cbits are defined
 * in the sigGroupId by the user. For example if a user defines
 * CBITSA as being made up of the cbits 20 0 1 in that order and he 
 * passes in a value of 2 then 
 *   cbit  0 will be set to 1
 *   cbit  1 will be set to 0
 *   cbit 20 will be set to 0
 */
void DIBUType::setCBits ( csc::SignalID sigGroupID,
			  const unsigned long long cBitValue)
    
{
    std::vector<unsigned long long> cBitValues;
    cBitValues.push_back ( cBitValue );
    setCBits ( sigGroupID, cBitValues );
}

/*
 * This routine sets the cbits associated with the signal sigGroupID.
 * The cbits are set to the values that are passed in. The value is
 * distributed to the cbits in the order that the cbits are defined
 * in the sigGroupId by the user. For example if a user defines
 * CBITSA as being made up of the cbits 20 0 1 in that order and he 
 * passes in a value of 2 (ie. binary 010) then 
 *   cbit  0 will be set to 1
 *   cbit  1 will be set to 0
 *   cbit 20 will be set to 0
 */
void DIBUType::setCBits ( csc::SignalID sigGroupID,
			  const std::vector<unsigned long long>& cBitValues)
    
{
    assertSigGroupisValidResType ( sigGroupID, CSC::DMD::DIBU_CBIT,
				   "DIBUType::setCBits" );
    SigIdDescriptor* sigIdDesc = sigIdDescriptorFor( sigGroupID );

    if ( sigIdDesc->resourceType() == DIBU_HAS_NO_RESOURCE ) {
        return;
    }

    std::map<unsigned int, long long> slotCbitValue;
    std::map<unsigned int, long long> slotCbitMask;

    distributeCbits ( sigGroupID, cBitValues, slotCbitValue, slotCbitMask );
    
    std::map<unsigned int, long long>::const_iterator valueItor = slotCbitValue.begin ( );
    for ( ; valueItor != slotCbitValue.end( ) ; ++valueItor ) {
 	m_DibuCardImpMap[valueItor->first]->setCBits(slotCbitMask[valueItor->first], valueItor->second);
    }

}


/*
 * This routine is a helper to setCbits. It distributes the values that
 *  are passed in the vector cBitValues to the channnels in sigGroupId.
 *  bit 0 of of the cBitvalues[0] is allocated the right most channel of 
 *  sigGroupID when the user defined the signla group etc..
 *  Each qualified site will be assigend the value from the same cBitValues.
 *  For example assume the following signal group is defined
 *          site 0        site 1
 *  CBITA   20 0 1        40 8 9
 * and cBitValues[ 0 ] = 2 (ie. binary 010)
 *  Then the cbit channels will be assigned as follows
 * channel  value        channel  value
 *   0       0            8        0
 *   1       1            9        1
 *  20       0           40        0
 */
void DIBUType::distributeCbits ( csc::SignalID sigGroupID,
				 const std::vector<unsigned long long>& cBitValues,
				 std::map<unsigned int, long long>&     slotCbitValue, 
				 std::map<unsigned int, long long>&     slotCbitMask )
{
    const vector<csc::Site>* qualifiedSites         = m_pRsMap->getQualifiedSites();
    std::vector<csc::Site>::const_iterator siteItor = qualifiedSites->begin ( );
    const unsigned long long one  = 1;

    std::map<unsigned long long, unsigned long long> assignedValuesMap;

    // assign the cBitValues to each site
    for ( ; siteItor != qualifiedSites->end ( ); ++siteItor ) {

	SlotChannelList siteChannels;
	getAsigGroupChannelsForAsite ( sigGroupID, *siteItor, siteChannels );

	SlotChannelList::const_reverse_iterator chnlItor = siteChannels.rbegin ( );
	SlotChannelList::const_reverse_iterator chnlItorEnd = siteChannels.rend ( );

	for ( int chnlIndex = 0; chnlItor != chnlItorEnd; ++chnlItor, ++chnlIndex ) {
	    
	    int chanelNumber = ( chnlItor->channelNum ( ) - DIBU_FIRST_CBIT );
	    int slot   = chnlItor->slot();

	    unsigned long long  value = ( cBitValues[ chnlIndex >> 6 ] 
					      & (one << (chnlIndex & 0x3F ))) != 0;

	    // if we have assigned this channel on this slot 
	    // a value previously make sure that the new value is the 
	    // same as the previous one.
	    unsigned long long  slotChnl = (slot << 16 ) | ( chanelNumber );
	    if ( assignedValuesMap.find ( slotChnl ) != assignedValuesMap.end ( ) ) {
		if ( assignedValuesMap[ slotChnl ] != value ) {
		    CSCErrorServicesConflictingBitAssignment e( "DIBU Set cbits" );
		    e.setFormattedMessage(e.getFormat(), "Cbit", chanelNumber );
		    THROW_FORMAT(e);   
		}
	    } else {
		assignedValuesMap[slotChnl] = value;
	    }
	    
	    slotCbitMask[slot]  |= one << chanelNumber;
	    slotCbitValue[slot] |=  value << chanelNumber;
		
	}
    }

}

/*
 * This routine is a helper to getCbits and readCbits.
 *  Given the raw map of cbits read from the Dibu hardware
 *  and a signal group, it extracts the values for the cbits in the signal
 *  group from the raw cbit data. 
 *  The raw cbits data is in a map. The map is indexd by the slot number
 *  of the dibu instrument.
 *  For example assume the following signal group is defined
 *  CBITA   20 0 1
 *  and slotCbitValue[ 9 ] = 1 ( ie binary 001 )
 *  the the value for the cbits for sigGroupId is 0x2.
 *  Because the lsb of the data is assigned to the right most cbit channel
 *  in the signal group etc.
 */
void DIBUType::gatherCbits ( csc::SignalID sigGroupID,
			     std::vector<unsigned long long>&    cBitValues,
			     std::map<unsigned int, long long>&  slotCbitValue)
{
    const vector<csc::Site>* qualifiedSites         = m_pRsMap->getQualifiedSites();
    std::vector<csc::Site>::const_iterator siteItor = qualifiedSites->begin ( );
    const unsigned long long one  = 1;

    // we get the value for the first site only
    //    for ( ; siteItor != qualifiedSites->end ( ); ++siteItor ) {

    SlotChannelList siteChannels;
    getAsigGroupChannelsForAsite ( sigGroupID, *siteItor, siteChannels );

    SlotChannelList::const_reverse_iterator chnlItor = siteChannels.rbegin ( );
    SlotChannelList::const_reverse_iterator chnlItorEnd = siteChannels.rend ( );

    for ( unsigned int chnlIndex = 0; chnlItor != chnlItorEnd; ++chnlItor, ++chnlIndex ) {
	unsigned int long long  mask = one << ( chnlItor->channelNum ( ) - DIBU_FIRST_CBIT );
	unsigned int long long bitValue = (slotCbitValue[ chnlItor->slot ( ) ] & mask) != 0;

	while ( cBitValues.size ( ) < ((chnlIndex >> 6) + 1) ) {
	    cBitValues.push_back ( 0 );
	}

	cBitValues[ chnlIndex >> 6 ] |= bitValue << ( chnlIndex & 0x3F );
    }
    //   } // for siteItor
}

/*
 * This routine gets the cbits that are  associated
 * with the signal group sigGroupID. This is the
 * value the software wrote. see the not on gatherCbits.
 */
unsigned long long DIBUType::getCBits ( csc::SignalID sigGroupID,
					std::vector<unsigned long long>& cBitValues)
    
{
    assertSigGroupisValidResType ( sigGroupID, CSC::DMD::DIBU_CBIT,
				   "DIBUType::getCBits" );

    SlotVector brdList;
    getBrdListBySigID ( sigGroupID, brdList );


    std::map<unsigned int, long long>  slotCbitValue;

    SlotVector::const_iterator msItor = brdList.begin ( );
    for ( ; msItor != brdList.end( ) ; ++msItor ) {
	slotCbitValue [ *msItor ] = m_DibuCardImpMap [ *msItor ]->getCBits ( );
    }

    gatherCbits ( sigGroupID, cBitValues, slotCbitValue );

    return cBitValues.size ( ) > 0 ? cBitValues[ 0 ] : 0;
}

/*
 * This routine gets the cbits an the first DIBU instrument
 * that is associated with the signal group sigGroupID. This 
 * is the value value the software wrote.
 */
unsigned long long DIBUType::getCBits ( csc::SignalID sigGroupID )
    
{
    assertSigGroupisValidResType ( sigGroupID, CSC::DMD::DIBU_CBIT,
				   "DIBUType::getCBits" );

    std::vector<unsigned long long>    cBitValues;
    getCBits ( sigGroupID, cBitValues );

    return cBitValues.size ( ) > 0 ? cBitValues[ 0 ] : 0ll;
}


/*
 * This routine gets the cbits that are  associated
 * with the signal group sigGroupID. This is the
 * value that is actuall at the cbit hardware external pins.
 */
unsigned long long DIBUType::readCBits ( csc::SignalID sigGroupID,
					 std::vector<unsigned long long>& cBitValues)
    
{
    assertSigGroupisValidResType ( sigGroupID, CSC::DMD::DIBU_CBIT,
				   "DIBUType::getCBits" );

    SlotVector brdList;
    getBrdListBySigID ( sigGroupID, brdList );


    std::map<unsigned int, long long>  slotCbitValue;

    SlotVector::const_iterator msItor = brdList.begin ( );
    for ( ; msItor != brdList.end( ) ; ++msItor ) {
	slotCbitValue [ *msItor ] = m_DibuCardImpMap [ *msItor ]->readCBits ( );
    }

    gatherCbits(sigGroupID, cBitValues, slotCbitValue);

    return cBitValues.size ( ) > 0 ? cBitValues[ 0 ] : 0ll;
}

/*
 * This routine reads the cbits in the first active site 
 * that is associated with the signal group sigGroupID. This 
 * is the value that is at the actuall cbit hardware pins.
 */
unsigned long long DIBUType::readCBits ( csc::SignalID sigGroupID )
    
{
    assertSigGroupisValidResType ( sigGroupID, CSC::DMD::DIBU_CBIT,
				   "DIBUType::readCBits" );

    std::vector<unsigned long long>    cBitValues;

    readCBits ( sigGroupID, cBitValues );

    return cBitValues.size ( ) > 0 ? cBitValues[ 0 ] : 0ll;
}

/*
 * This routine sets to one the cbits on each cbit pin
 * that is associated with the signal group sigGroupID.
 */
void DIBUType::turnOffCBits ( csc::SignalID sigGroupID )
    
{
    assertSigGroupisValidResType ( sigGroupID, CSC::DMD::DIBU_CBIT,
				   "DIBUType::turnOnCBits" );

    unsigned long long value = ~0ll;
    turnOnOffCBitsCommon ( sigGroupID, value );
}

/*
 * This routine sets to zero the cbits on each cbit pin
 * that is associated with the signal group sigGroupID.
 */
void DIBUType::turnOnCBits ( csc::SignalID sigGroupID )
    
{
    assertSigGroupisValidResType ( sigGroupID, CSC::DMD::DIBU_CBIT,
				   "DIBUType::turnOffCBits" );

    unsigned long long value = 0ll;
    turnOnOffCBitsCommon ( sigGroupID, value );
}


/*
 * This routine is a helper function to turnOnOffCBitsCommon.
 * It returns a long long that has the bits that correspond 
 * to the signals that are associated with signalGroup set to 1.
 * For example if sigGroupID has cbits
 *    0 2 and 63 in it it will return a value
 *    0x80000005LL.
 */
long long DIBUType::createCBitsamsk ( csc::SignalID sigGroupID,
				       unsigned int instrument )
{
    unsigned long long cBitMask  = 0;
    const unsigned long long one = 1;

    // get all the cbits on the current instrument that are
    // in the signal group.
    const VectorOfChannels chnls = getSigGroupChannelsOnAnInstrument ( sigGroupID, instrument );

    // create the mask. A one in the mask that corresponds to the cbit 
    // location will enable writting that cbit. There are 64 cbits.
    VectorOfChannels::const_iterator chnlItor = chnls.begin ( );

    for ( ; chnlItor != chnls.end ( ); ++chnlItor ) {
	cBitMask  |= one << (*chnlItor - DIBU_FIRST_CBIT );
    }

    return cBitMask;
}

/*
 * This is a helper routine, to turnOnCBits and turnOffCbits,
 * It sets the cbits on each cbit pin that is in the
 * signal group sigGroupID to the value given by cBitValue.
 */
void DIBUType::turnOnOffCBitsCommon ( csc::SignalID sigGroupID,
				      unsigned long long cBitValue)
    
{
    SlotVector brdList;
    getBrdListBySigID ( sigGroupID, brdList );

    SlotVector::const_iterator msItor = brdList.begin ( );

    for ( ; msItor != brdList.end( ) ; ++msItor ) {
	// enable only the cbits that are in the signal group
	// to be written to.
	unsigned long long cBitMask  = createCBitsamsk ( sigGroupID, *msItor );

	m_DibuCardImpMap [ *msItor ]->setCBits ( cBitMask, cBitValue );
    }
}

/*
 * This routine connects the cal bus relays associated with
 * the signal sigGroupID.
 */
void DIBUType::connect ( csc::SignalID sigGroupID )
    
{
    assertSigGroupisValidResType ( sigGroupID, DIBU_CALBUS,
    				   "DIBUType::connect" );

    SlotVector brdList;
    getBrdListBySigID ( sigGroupID, brdList );

    SlotVector::const_iterator itor = brdList.begin ( );

    for ( ; itor != brdList.end( ) ; ++itor ) {
	m_DibuCardImpMap [ *itor ]->connectCalBusRly ( );
    }

}

/*
 * This routine disconnects the cal bus relays associated with
 * the signal sigGroupID.
 */
void DIBUType::disconnect ( csc::SignalID sigGroupID )
    
{
    assertSigGroupisValidResType ( sigGroupID, CSC::DMD::DIBU_CALBUS,
 				   "DIBUType::disconnect" );

    SlotVector brdList;
    getBrdListBySigID ( sigGroupID, brdList );

    SlotVector::const_iterator itor = brdList.begin ( );

    for ( ; itor != brdList.end( ) ; ++itor ) {
	m_DibuCardImpMap [ *itor ]->disconnectCalBusRly ( );
    }

}

/*
 * This routine returns the state of the cal bus relays associated
 * with the signals in sigGroupID. If any of the cal realys assiciated
 * with the signal group is not connected it will return DISCONNECT
 */
CSCConnectStatus DIBUType::getConnectStatus ( csc::SignalID sigGroupID )
    
{
    assertSigGroupisValidResType ( sigGroupID, CSC::DMD::DIBU_CALBUS,
 				   "DIBUType::getConnectStatus" );

    CSCConnectStatus connectStatus = DISCONNECT;

    SlotVector brdList;
    getBrdListBySigID ( sigGroupID, brdList );

    // assume all the relays are connected
    if ( brdList.size ( ) > 0 ) connectStatus = CONNECT;

    SlotVector::const_iterator itor = brdList.begin ( );

    for ( ; itor != brdList.end( ) ; ++itor ) {
	if ( m_DibuCardImpMap [ *itor ]->getCalBusRlyConnectStatus ( ) 
	     == DISCONNECT ) connectStatus = DISCONNECT;
    }

    return connectStatus;
}

/*
 * This routine turns on the power supplies that are associated
 * with the signals in sigGroupID. 
 */
void DIBUType::turnOnSupply ( csc::SignalID sigGroupID, CSCSupplyMode supplyMode )
    
{
    assertSigGroupisValidResType ( sigGroupID, CSC::DMD::DIBU_SUPPLY,
				   "DIBUType::turnOnSupply" );

    SlotVector brdList;
    getBrdListBySigID ( sigGroupID, brdList );

    SlotVector::const_iterator itor = brdList.begin ( );

    for ( ; itor != brdList.end( ) ; ++itor ) {
	// get all the power supplies on the current instrument that are
	// in the signal group.
	DibuPowerSupplyVector powerSupplyVector;

	getDibPowerSupplyVector ( sigGroupID, *itor, powerSupplyVector );

	m_DibuCardImpMap [ *itor ]->turnOnSupply ( powerSupplyVector, supplyMode );
    }

}

/*
 * This routine turns off the power supplies that are associated
 * with the signals in sigGroupID. 
 */
void DIBUType::turnOffSupply ( csc::SignalID sigGroupID )
    
{
    assertSigGroupisValidResType ( sigGroupID, CSC::DMD::DIBU_SUPPLY,
				   "DIBUType::turnOffSupply" );

    SlotVector brdList;
    getBrdListBySigID ( sigGroupID, brdList );

    SlotVector::const_iterator itor = brdList.begin ( );

   for ( ; itor != brdList.end( ) ; ++itor ) {
	// get all the power supplies on the current instrument that are
	// in the signal group.
	DibuPowerSupplyVector powerSupplyVector;

	getDibPowerSupplyVector ( sigGroupID, *itor, powerSupplyVector );

	m_DibuCardImpMap [ *itor ]->turnOffSupply ( powerSupplyVector );
    }
}

/*
 * This routine gets the power supplies status of the signals 
 * that are associated with the signals in sigGroupID. 
 */
CSCSupplyStatus DIBUType::getSupplyStatus ( csc::SignalID sigGroupID )
    
{
    assertSigGroupisValidResType ( sigGroupID, CSC::DMD::DIBU_SUPPLY,
				   "DIBUType::getSupplyStatus" );

    CSCSupplyStatus supplyStatus = SUPPLY_OFF;

    SlotVector brdList;
    getBrdListBySigID ( sigGroupID, brdList );

    SlotVector::const_iterator itor = brdList.begin ( );

    for ( ; itor != brdList.end( ) ; ++itor ) {
	// get all the power supplies on the current instrument that are
	// in the signal group.
	DibuPowerSupplyVector powerSupplyVector;

	getDibPowerSupplyVector ( sigGroupID, *itor, powerSupplyVector );

	supplyStatus = m_DibuCardImpMap [ *itor ]->getSupplyStatus ( powerSupplyVector );
    }

    return supplyStatus;
}

/*
 * This routine gets the power supplies that are 
 * associated with the signals in sigGroupID in a particular
 * instrument.
 */
void DIBUType::getDibPowerSupplyVector ( csc::SignalID sigGroupID, 
					 unsigned int slot,
					 DibuPowerSupplyVector& supplyVector )
{
    // get all the power supplies on the instrument slot
    // that belong to the signal group. sigGroupID
    const VectorOfChannels powerSupplies = getSigGroupChannelsOnAnInstrument ( sigGroupID, slot );

    VectorOfChannels::const_iterator psItor = powerSupplies.begin ( );

    for ( ; psItor != powerSupplies.end ( ); ++psItor ) {

	eDibuPowerSupply powerSupply;

	switch (*psItor) {
	case DIBU_POWER_SUPPLY_P5V:  powerSupply = DibuPowerSupplyP5V; break;
	case DIBU_POWER_SUPPLY_N5V:  powerSupply = DibuPowerSupplyN5V; break;
	case DIBU_POWER_SUPPLY_R5V:  powerSupply = DibuPowerSupplyR5V; break;
	case DIBU_POWER_SUPPLY_P12V: powerSupply = DibuPowerSupplyP12V; break;
	case DIBU_POWER_SUPPLY_P24V: powerSupply = DibuPowerSupplyF24V; break;
	default:
	    break;
	}
	    
	supplyVector.push_back( powerSupply );
    }

}

/*
 * This routine allows acces to a control bit in the dibu to turn
 * the power supplies on with oout a load board
 */
void
DIBUType::setForceUtilPowerSupplyEnable ( csc::SignalID sigGroupID,
					  bool          forceOn)
    
{
    SlotVector brdList;
    getBrdListBySigID ( sigGroupID, brdList );

    SlotVector::const_iterator itor = brdList.begin ( );
   
    for ( ; itor != brdList.end( ) ; ++itor ) {
	if ( forceOn ) {
	    m_DibuCardImpMap [ *itor ]->setForceUtilPowerSupplyEnable ( ) ;
	} else {
	    m_DibuCardImpMap [ *itor ]->clearForceUtilPowerSupplyEnable ( ) ;
	}
    }

}


/*
 * This routine returns the DIBUCardImp associated with the
 * the signal group
 */
DIBUCardImp* DIBUType::getDibuCardImp(csc::SignalID sigGroupID )
{

    SlotVector brdList;
    getBrdListBySigID ( sigGroupID, brdList );
    unsigned int slot = brdList [ 0 ];
    return m_DibuCardImpMap[ slot ];
}


DIBUCardImp* DIBUType::getDibuCardImpBySlot(csc::UINT32 slot)
{
  // safeguard for SPR171668: if found slot, return else return first entry or 0 if no entry
  if (m_DibuCardImpMap.empty())
    return 0;
  SlotDibuCardImpMap::const_iterator ctr(m_DibuCardImpMap.find(slot));
  return (ctr == m_DibuCardImpMap.end()) ? m_DibuCardImpMap.begin()->second : ctr->second;
}

/*
 * This routine gets 
 */
void DIBUType::writeReg(csc::UINT32 slot, csc::UINT32 address, csc::UINT32 data, double time)
{
    m_DibuCardImpMap[slot]->writeReg(address, data, time);
}

/*
 * This routine gets 
 */
void DIBUType::readReg(csc::UINT32 slot, csc::UINT32 address, csc::UINT32 &data, double time)
{
    m_DibuCardImpMap[slot]->readReg(address, data, time);
}


/*
 * This routine gets the signals that are associated with 
 * the signal sigGroupID on the given instrument
 */
const VectorOfChannels&
DIBUType::getSigGroupChannelsOnAnInstrument ( csc::SignalID sigGroupID, 
					      unsigned int slot )
{
    SigIdDescriptor* sigIdDesc = sigIdDescriptorFor( sigGroupID );

    return sigIdDesc->getChannelsInAnInstrument ( slot );
}

/*
 * This routine gets all the instruments that are associated
 * with the signal sigGroupID
 */
const DIBUType::SlotVector&
DIBUType::getBrdListBySigID ( csc::SignalID sigGroupID,
			      SlotVector& brdList)
{
    SigIdDescriptor* sigIdDesc = sigIdDescriptorFor( sigGroupID );

    if ( sigIdDesc->resourceType() != DIBU_HAS_NO_RESOURCE ) {
        sigIdDesc->getSlotVec ( brdList );
    }

    return brdList;
}

/*
 * This routine checks if all the signals that are associated 
 * with the signal group signalGroupId are of the same resource 
 * type as is expectedResType.
 */
void DIBUType::assertSigGroupisValidResType( csc::SignalID      sigGroupID, 
					     CSC::DMD::CSCDIBUChannelType   expectedResType,
					     const std::string& msg )
	
{

    SigIdDescriptor* sigIdDesc = sigIdDescriptorFor ( sigGroupID );
    CSC::DMD::CSCDIBUChannelType resourceType = sigIdDesc->resourceType ( );

    if ( expectedResType != resourceType && DIBU_HAS_NO_RESOURCE != resourceType ) {
        CSCErrorServicesInvalidResTypeException e( msg );
	e.setFormattedMessage(e.getFormat());
        THROW_FORMAT(e);   
    }
}


/*
 * This routine creates a new signal id descriptor class. 
 * The signal id descriptor contains the resource type and 
 * a list all the instruments and signals associated with
 * the signal group sigGroupId. A new sig id descriptor is
 * created when a signal id is used the first time. All the 
 * descriptors are destroyed whenever the qualified sites are 
 * set. This is because the channels in a signal group can 
 * change whenever the active sites change.
 */
DIBUType::SigIdDescriptor* DIBUType::makeNewSigIdDescriptor ( csc::SignalID sigGroupID )
{
    SigIdDescriptor* sigIdDesc = new SigIdDescriptor ( this, sigGroupID );

    m_sigIdDescriptorMap[ sigGroupID ] = sigIdDesc;

    return sigIdDesc;
}


// SPI control
void DIBUType::setSPITransferLength(SignalID sigGroupID, Site site, const csc::UINT32 length)
{
    vector<CSCRM_ResChannelPair*>* pResChanList = m_pRsMap->getResChannel(sigGroupID, site);
    if (pResChanList)
    {
        vector<CSCRM_ResChannelPair*>::iterator iter;
        for (iter = pResChanList->begin(); iter != pResChanList->end(); ++iter)
        {
            Slot slot = ::getSlot((*iter)->getResource());
            SlotDibuCardImpMap::iterator iterCard = m_DibuCardImpMap.find(slot);
            if (iterCard != m_DibuCardImpMap.end() && iterCard->second != NULL)
            {
                if (SigIdDescriptor::getResourceTypeOfChannel((*iter)->getChannel()) == DIBU_SPI)
                {
                    iterCard->second->setSPITransferLength((*iter)->getChannel(), length);
                }
                else
                {
                    CSCErrorServicesInvalidResTypeException e("DIBUType::setSPITransferLength");
                    e.setFormattedMessage(e.getFormat());
                    THROW_FORMAT(e);   
                }
            }
        }
    }
}

csc::UINT32 DIBUType::getSPITransferLength(SignalID sigGroupID, Site site)
{
    vector<CSCRM_ResChannelPair*>* pResChanList = m_pRsMap->getResChannel(sigGroupID, site);
    if (pResChanList)
    {
        vector<CSCRM_ResChannelPair*>::iterator iter = pResChanList->begin();
        if (iter != pResChanList->end())
        {
            Slot slot = ::getSlot((*iter)->getResource());
            SlotDibuCardImpMap::iterator iterCard = m_DibuCardImpMap.find(slot);
            if (iterCard != m_DibuCardImpMap.end() && iterCard->second != NULL)
            {
                return iterCard->second->getSPITransferLength((*iter)->getChannel());
            }
        }
    }
    CSCErrorServicesInvalidResTypeException e("DIBUType::getSPITransferLength");
    e.setFormattedMessage(e.getFormat());
    THROW_FORMAT(e);   
}

void DIBUType::setSPIClockRate(SignalID sigGroupID, Site site, const double frequency)
{
    //  calculate the divider
    csc::UINT32 divider = 0;
    while ((50000000.0 / ((divider + 1) * 2)) > frequency)
    {
        divider++;
    }
    //  setup the clock frequency using divider
    vector<CSCRM_ResChannelPair*>* pResChanList = m_pRsMap->getResChannel(sigGroupID, site);
    if (pResChanList)
    {
        vector<CSCRM_ResChannelPair*>::iterator iter;
        for (iter = pResChanList->begin(); iter != pResChanList->end(); ++iter)
        {
            Slot slot = ::getSlot((*iter)->getResource());
            SlotDibuCardImpMap::iterator iterCard = m_DibuCardImpMap.find(slot);
            if (iterCard != m_DibuCardImpMap.end() && iterCard->second != NULL)
            {
                if (SigIdDescriptor::getResourceTypeOfChannel((*iter)->getChannel()) == DIBU_SPI)
                {
                    iterCard->second->setSPIClockRate((*iter)->getChannel(), frequency, divider);
                }
                else
                {
                    CSCErrorServicesInvalidResTypeException e("DIBUType::setSPIClockRate");
                    e.setFormattedMessage(e.getFormat());
                    THROW_FORMAT(e);   
                }
            }
        }
    }
}

double DIBUType::getSPIClockRate(SignalID sigGroupID, Site site)
{
    vector<CSCRM_ResChannelPair*>* pResChanList = m_pRsMap->getResChannel(sigGroupID, site);
    if (pResChanList)
    {
        vector<CSCRM_ResChannelPair*>::iterator iter = pResChanList->begin();
        if (iter != pResChanList->end())
        {
            Slot slot = ::getSlot((*iter)->getResource());
            SlotDibuCardImpMap::iterator iterCard = m_DibuCardImpMap.find(slot);
            if (iterCard != m_DibuCardImpMap.end() && iterCard->second != NULL)
            {
                csc::UINT32 divider = iterCard->second->getSPIClockRate((*iter)->getChannel());
                return (50000000.0 / ((divider + 1) * 2));
            }
        }
    }
    CSCErrorServicesInvalidResTypeException e("DIBUType::getSPIClockRate");
    e.setFormattedMessage(e.getFormat());
    THROW_FORMAT(e);   
}

void DIBUType::setSPITransferOrder(SignalID sigGroupID, Site site, const CSCSPITransferOrder transferOrder)
{
    vector<CSCRM_ResChannelPair*>* pResChanList = m_pRsMap->getResChannel(sigGroupID, site);
    if (pResChanList)
    {
        vector<CSCRM_ResChannelPair*>::iterator iter;
        for (iter = pResChanList->begin(); iter != pResChanList->end(); ++iter)
        {
            Slot slot = ::getSlot((*iter)->getResource());
            SlotDibuCardImpMap::iterator iterCard = m_DibuCardImpMap.find(slot);
            if (iterCard != m_DibuCardImpMap.end() && iterCard->second != NULL)
            {
                if (SigIdDescriptor::getResourceTypeOfChannel((*iter)->getChannel()) == DIBU_SPI)
                {
                    iterCard->second->setSPITransferOrder((*iter)->getChannel(), transferOrder);
                }
                else
                {
                    CSCErrorServicesInvalidResTypeException e("DIBUType::setSPITransferOrder");
                    e.setFormattedMessage(e.getFormat());
                    THROW_FORMAT(e);   
                }
            }
        }
    }
}

CSCSPITransferOrder DIBUType::getSPITransferOrder(SignalID sigGroupID, Site site)
{
    vector<CSCRM_ResChannelPair*>* pResChanList = m_pRsMap->getResChannel(sigGroupID, site);
    if (pResChanList)
    {
        vector<CSCRM_ResChannelPair*>::iterator iter = pResChanList->begin();
        if (iter != pResChanList->end())
        {
            Slot slot = ::getSlot((*iter)->getResource());
            SlotDibuCardImpMap::iterator iterCard = m_DibuCardImpMap.find(slot);
            if (iterCard != m_DibuCardImpMap.end() && iterCard->second != NULL)
            {
                return iterCard->second->getSPITransferOrder((*iter)->getChannel());
            }
        }
    }
    CSCErrorServicesInvalidResTypeException e("DIBUType::getSPITransferOrder");
    e.setFormattedMessage(e.getFormat());
    THROW_FORMAT(e);   
}

void DIBUType::writeSPI(SignalID sigGroupID, Site site, const csc::UINT32 data)
{
    vector<CSCRM_ResChannelPair*>* pResChanList = m_pRsMap->getResChannel(sigGroupID, site);
    if (pResChanList)
    {
        vector<CSCRM_ResChannelPair*>::iterator iter;
        for (iter = pResChanList->begin(); iter != pResChanList->end(); ++iter)
        {
            Slot slot = ::getSlot((*iter)->getResource());
            SlotDibuCardImpMap::iterator iterCard = m_DibuCardImpMap.find(slot);
            if (iterCard != m_DibuCardImpMap.end() && iterCard->second != NULL)
            {
                if (SigIdDescriptor::getResourceTypeOfChannel((*iter)->getChannel()) == DIBU_SPI)
                {
                    iterCard->second->writeSPI((*iter)->getChannel(), data);
                }
                else
                {
                    CSCErrorServicesInvalidResTypeException e("DIBUType::writeSPI");
                    e.setFormattedMessage(e.getFormat());
                    THROW_FORMAT(e);   
                }
            }
        }
    }
}

csc::UINT32 DIBUType::readSPI(SignalID sigGroupID, Site site)
{
    vector<CSCRM_ResChannelPair*>* pResChanList = m_pRsMap->getResChannel(sigGroupID, site);
    if (pResChanList)
    {
        vector<CSCRM_ResChannelPair*>::iterator iter = pResChanList->begin();
        if (iter != pResChanList->end())
        {
            Slot slot = ::getSlot((*iter)->getResource());
            SlotDibuCardImpMap::iterator iterCard = m_DibuCardImpMap.find(slot);
            if (iterCard != m_DibuCardImpMap.end() && iterCard->second != NULL)
            {
                return iterCard->second->readSPI((*iter)->getChannel());
            }
        }
    }
    CSCErrorServicesInvalidResTypeException e("DIBUType::readSPI");
    e.setFormattedMessage(e.getFormat());
    THROW_FORMAT(e);   
}

void DIBUType::enableSPI(SignalID sigGroupID, Site site, bool enable)
{
    vector<CSCRM_ResChannelPair*>* pResChanList = m_pRsMap->getResChannel(sigGroupID, site);
    if (pResChanList)
    {
        vector<CSCRM_ResChannelPair*>::iterator iter;
        for (iter = pResChanList->begin(); iter != pResChanList->end(); ++iter)
        {
            Slot slot = ::getSlot((*iter)->getResource());
            SlotDibuCardImpMap::iterator iterCard = m_DibuCardImpMap.find(slot);
            if (iterCard != m_DibuCardImpMap.end() && iterCard->second != NULL)
            {
                if (SigIdDescriptor::getResourceTypeOfChannel((*iter)->getChannel()) == DIBU_SPI)
                {
                    iterCard->second->enableSPI((*iter)->getChannel(), enable);
                }
                else
                {
                    CSCErrorServicesInvalidResTypeException e("DIBUType::enableSPI");
                    e.setFormattedMessage(e.getFormat());
                    THROW_FORMAT(e);   
                }
            }
        }
    }
}

bool DIBUType::isSPIEnabled(SignalID sigGroupID, Site site)
{
    vector<CSCRM_ResChannelPair*>* pResChanList = m_pRsMap->getResChannel(sigGroupID, site);
    if (pResChanList)
    {
        vector<CSCRM_ResChannelPair*>::iterator iter = pResChanList->begin();
        if (iter != pResChanList->end())
        {
            Slot slot = ::getSlot((*iter)->getResource());
            SlotDibuCardImpMap::iterator iterCard = m_DibuCardImpMap.find(slot);
            if (iterCard != m_DibuCardImpMap.end() && iterCard->second != NULL)
            {
                return iterCard->second->isSPIEnabled((*iter)->getChannel());
            }
        }
    }
    CSCErrorServicesInvalidResTypeException e("DIBUType::isSPIEnabled");
    e.setFormattedMessage(e.getFormat());
    THROW_FORMAT(e);   
}

void DIBUType::setSPITimeout(SignalID sigGroupID, Site site, const double timeout)
{
    vector<CSCRM_ResChannelPair*>* pResChanList = m_pRsMap->getResChannel(sigGroupID, site);
    if (pResChanList)
    {
        vector<CSCRM_ResChannelPair*>::iterator iter;
        for (iter = pResChanList->begin(); iter != pResChanList->end(); ++iter)
        {
            Slot slot = ::getSlot((*iter)->getResource());
            SlotDibuCardImpMap::iterator iterCard = m_DibuCardImpMap.find(slot);
            if (iterCard != m_DibuCardImpMap.end() && iterCard->second != NULL)
            {
                if (SigIdDescriptor::getResourceTypeOfChannel((*iter)->getChannel()) == DIBU_SPI)
                {
                    iterCard->second->setSPITimeout((*iter)->getChannel(), timeout);
                }
                else
                {
                    CSCErrorServicesInvalidResTypeException e("DIBUType::setSPITimeout");
                    e.setFormattedMessage(e.getFormat());
                    THROW_FORMAT(e);   
                }
            }
        }
    }
}

double DIBUType::getSPITimeout(SignalID sigGroupID, Site site)
{
    vector<CSCRM_ResChannelPair*>* pResChanList = m_pRsMap->getResChannel(sigGroupID, site);
    if (pResChanList)
    {
        vector<CSCRM_ResChannelPair*>::iterator iter = pResChanList->begin();
        if (iter != pResChanList->end())
        {
            Slot slot = ::getSlot((*iter)->getResource());
            SlotDibuCardImpMap::iterator iterCard = m_DibuCardImpMap.find(slot);
            if (iterCard != m_DibuCardImpMap.end() && iterCard->second != NULL)
            {
                return iterCard->second->getSPITimeout((*iter)->getChannel());
            }
        }
    }
    CSCErrorServicesInvalidResTypeException e("DIBUType::getSPITimeout");
    e.setFormattedMessage(e.getFormat());
    THROW_FORMAT(e);   
}

/*
 * This routine gets 
 */
void DIBUType::clearDibuCardImpMap ( )
{
    SlotDibuCardImpMap::iterator itor = m_DibuCardImpMap.begin ( );
    for( ; itor !=  m_DibuCardImpMap.end( ) ; ++itor ) delete itor->second;
    m_DibuCardImpMap.clear( );
}

/*
 * This routine called when a DIBUType is destroyed or when setQualifySite
 * is called . It destroyes all the signal id descriptors.
 */
void DIBUType::clearSigIdDescriptorMap ( )
{
    SigIdDescriptorMap::iterator  itor = m_sigIdDescriptorMap.begin  ();

    for( ; itor !=  m_sigIdDescriptorMap.end( ) ; ++itor ) {

	SigIdDescriptor* sigIdDesc = itor->second;

	delete sigIdDesc;
    }
    
    m_sigIdDescriptorMap.clear ( );
}

//================================================================================
//
//

DIBUType::ChannelToResTypeMap   DIBUType::SigIdDescriptor::m_channelToResTypeMap;

/*
 * 
 */
DIBUType::SigIdDescriptor::SigIdDescriptor ( DIBUType* dibuType, csc::SignalID sigGroupID )  
    : m_sigID ( sigGroupID), m_resourceType( CSC::DMD::DIBU_RES_UNKNOWN )
{
    dibuType->getChannelsOfSigGroupfromResMap ( sigGroupID, m_slotChannelsMap );

    setTheResourceTypeOfTheChannels ( );
}

DIBUType::SigIdDescriptor::~SigIdDescriptor ( )
{
    clearSlotChannelsMap ( );
}

/*
 * This routine is called when SigIdDescriptor is destroyed. It destroyes
 * all the signal channels assoicated with the group.
 */
void DIBUType::SigIdDescriptor::clearSlotChannelsMap ( )
{
    m_slotChannelsMap.clear ( );
}

/*
 * This routine returns all the instruments associated with the signal descriptor.
 */
void DIBUType::SigIdDescriptor::getSlotVec ( SlotVector& slotVec )  
{
    slotVec.clear ( );
    slotVec.reserve ( m_slotChannelsMap.size ( ) );

    SlotChannelsMap::iterator itor = m_slotChannelsMap.begin ( );
    for ( ; itor != m_slotChannelsMap.end ( ); ++itor ) {
	slotVec.push_back ( itor->first );
    }
}

/*
 * This routine returns the channels that are on the given instrument 
 * in the signal descriptor
 */
const VectorOfChannels& 
DIBUType::SigIdDescriptor::getChannelsInAnInstrument ( unsigned int slot )
{
    static VectorOfChannels a;
    VectorOfChannels* pVecOfChnls;

    if ( m_slotChannelsMap.find ( slot ) != m_slotChannelsMap.end ( )) {
	pVecOfChnls = &(m_slotChannelsMap[ slot ]);
    }

    return 0 != pVecOfChnls ? *pVecOfChnls : a;
}


/*
 * This routine gets 
 */
void DIBUType::SigIdDescriptor::setTheResourceTypeOfTheChannels ( )
{
    CSC::DMD::CSCDIBUChannelType resourceType = CSC::DMD::DIBU_HAS_NO_RESOURCE;

    SlotChannelsMap::iterator itor = m_slotChannelsMap.begin ( );
    for ( ; itor != m_slotChannelsMap.end ( ); ++itor) {
	CSC::DMD::CSCDIBUChannelType oneResourceType = getResourceTypeOfChannels ( itor->second );
	if ( CSC::DMD::DIBU_HAS_NO_RESOURCE == resourceType ) {
	    resourceType = oneResourceType ;
	} else if ( resourceType != oneResourceType ) {
	    resourceType = CSC::DMD::DIBU_MIXED_RESOURCE;
	    break;
	}
    }

    setResourceType ( resourceType );
}

/*
 * This routine gets 
 */
CSC::DMD::CSCDIBUChannelType 
DIBUType::SigIdDescriptor::getResourceTypeOfChannels ( const VectorOfChannels& channels )
{
    CSC::DMD::CSCDIBUChannelType allChnlsRsrcType = CSC::DMD::DIBU_HAS_NO_RESOURCE;

    if ( channels.size ( ) == 0 ) return CSC::DMD::DIBU_HAS_NO_RESOURCE;
    
    allChnlsRsrcType = getResourceTypeOfChannel ( channels[ 0 ] );

    VectorOfChannels::const_iterator itor = channels.begin ( );
    for ( ; itor != channels.end ( ); ++itor ) {
	if ( getResourceTypeOfChannel ( *itor ) != allChnlsRsrcType ) {
	    return CSC::DMD::DIBU_MIXED_RESOURCE;
	}
    }

    return allChnlsRsrcType;
}


void DIBUType::SigIdDescriptor::createResourceTypeOfChannels ( csc::Channel startChnl,
							       csc::Channel endChnl,
							       CSC::DMD::CSCDIBUChannelType resourceType )
{
    for ( csc::Channel chnlNum = startChnl; chnlNum <= endChnl ; ++chnlNum ) {
       m_channelToResTypeMap [ chnlNum ] =  resourceType;
    }
}

/*
 * This routine
 */
void  DIBUType::SigIdDescriptor::createResourceTypeOfChannels (  )
{
    createResourceTypeOfChannels ( DIBU_FIRST_CBIT,         DIBU_LAST_CBIT,         CSC::DMD::DIBU_CBIT );
    createResourceTypeOfChannels ( DIBU_FIRST_POWER_SUPPLY, DIBU_LAST_POWER_SUPPLY, CSC::DMD::DIBU_SUPPLY );
    createResourceTypeOfChannels ( DIBU_FIRST_DIB_SENSE,    DIBU_LAST_DIB_SENSE,    CSC::DMD::DIBU_DIBSENSE );
    createResourceTypeOfChannels ( DIBU_FIRST_CAL_BUS,      DIBU_LAST_CAL_BUS,      CSC::DMD::DIBU_CALBUS );
    createResourceTypeOfChannels ( DIBU_FIRST_GPIO,         DIBU_LAST_GPIO,         CSC::DMD::DIBU_GPIO );
    createResourceTypeOfChannels ( DIBU_FIRST_IDPROM_I2C,   DIBU_LAST_IDPROM_I2C,   CSC::DMD::DIBU_IDPROM_I2C );
    createResourceTypeOfChannels ( DIBU_FIRST_USER_I2C,     DIBU_LAST_USER_I2C,     CSC::DMD::DIBU_USER_I2C );
    createResourceTypeOfChannels ( DIBU_FIRST_SPI,          DIBU_LAST_SPI,          CSC::DMD::DIBU_SPI );
}

void DIBUType::routeEvents(const Slot slot, 
    const map<const CSCEvent, RouteID, CSCEvent>& mapEvents,
    const set<UINT32>& setEventLines, multimap<UINT32, const CSCEvent*>& mapConnections)
{
    SlotDibuCardImpMap::iterator iter = m_DibuCardImpMap.find(slot);
    if (iter != m_DibuCardImpMap.end())
    {
        iter->second->routeEvents(mapEvents, setEventLines, mapConnections);
    }
    else
    {
        // throw exception?
    }
}

void DIBUType::clearRoutes(const Slot slot)
{
    SlotDibuCardImpMap::iterator iter = m_DibuCardImpMap.find(slot);
    if (iter != m_DibuCardImpMap.end())
    {
        iter->second->clearRoutes();
    }
    else
    {
        // throw exception?
    }
}
