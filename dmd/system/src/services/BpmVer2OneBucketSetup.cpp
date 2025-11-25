//
//*******************************************************************
//
//	BpmVer2OneBucketSetup.cpp
//
//-------------------------------------------------------------------
//
// Copyright (C) 2006 Credence Systems Corporation
//
//
//-------------------------------------------------------------------
//

#include <sstream>
#include "BpmVer2OneBucketSetup.h"
#include "testerbus/manager/TesterBusIf.h"

//---------------------------------------------------------
//
using namespace CSC::Services::Dibu;
using namespace CSC::Services;

//---------------------------------------------------------
//

//---------------------------------------------------------
//

BpmVer2OneBucketSetup::BpmVer2OneBucketSetup ( CSCRM_ResMapInterface* pRsMap,
					 CSCInstrumentType*     pDibu )
{
    assert ( pDibu->getInstrumentTypeId ( ) == csc::keInstrumentType_DIBU );

    m_pRsMap   = pRsMap;
    m_dibuType = static_cast<DIBUType*>( pDibu );
}

/*
 * This routine retrives the dibucardimp for the given module and slot
 */
DIBUCardImp* 
BpmVer2OneBucketSetup::getDibuCardImp ( unsigned int module, unsigned slot ) {
  LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
  int slotDibu(translator.physicalCageSlot2systemSlot(module, slot));
  if (!m_dibuType->isDibuPresent(slotDibu)) {
    // get first module
    int module;
    translator.systemSlot2physicalCageSlot(CSCTHConfigMap::getInstance()->getConfigTable().begin()->first, module);
    slotDibu = translator.physicalCageSlot2systemSlot(module, slot);
    assert(m_dibuType->isDibuPresent(slotDibu));
  }
  return m_dibuType->getDibuCardImpBySlot(slotDibu);
}


/*
 * This routine retrives the bpm interface that can access the given
 * module and slot
 */
BPMSpiInterfaceImp*
BpmVer2OneBucketSetup::getBpmInterface ( unsigned int module, unsigned slot )
{
    DIBUCardImp* dibuCardImp = getDibuCardImp ( module, slot );

    BPMInterface* pbmInterface = dibuCardImp->getBpmInterface ( );

    assert ( pbmInterface->getBpmType ( ) == ebpmVer2 );

    BPMSpiInterfaceImp* bpm = static_cast<BPMSpiInterfaceImp*>(pbmInterface);

    return bpm;
}

/*
 * This routine
 */
bool
BpmVer2OneBucketSetup::setupForTestRuns ( unsigned int masterModule, 
					  unsigned int masterSlot )
{
    clearAllEventConnections ( );

    connectActiveEvents ( );

    if ( getenv("DMD_DISPLAY_BPM") != 0 ) display ( );

    return true;
}

/*
 * This routine
 */
bool
BpmVer2OneBucketSetup::setupAllForTestRuns ( unsigned int masterModule, 
					  unsigned int masterSlot )
{

  //This is a stub
    return true;
}  

/*
 * This routine
 */
bool
BpmVer2OneBucketSetup::testingIsDone ( )
{
    clearAllEventConnections ( );

    SetOfSlots slotsSet;
    for ( unsigned int slot = 0; slot < 3; ++slot ) {
	slotsSet.insert ( slot );
    }

    // get first module
    int module;
    LTXC::Core::TesterBusIf().getUserSystemTranslator().systemSlot2physicalCageSlot(CSCTHConfigMap::getInstance()->getConfigTable().begin()->first, module);
    bool moreThanOneModuleActive = false;
    setupOneModuleEvents ( module, slotsSet, moreThanOneModuleActive );

    if ( getenv("DMD_DISPLAY_BPM") != 0 ) display ( );

    return true;
}

void
BpmVer2OneBucketSetup:: display ( )
{
    
    SetOfModules allModules;
    getAllModules ( allModules );

    SetOfModules::iterator itor = allModules.begin ( );
    for ( ; itor != allModules.end ( ); ++itor ) {

	BPMSpiInterfaceImp* bpm = getBpmInterface ( *itor, 9 );
    
	for ( unsigned int event = 0; event < 10; ++event ) {
	    BpmLogicalEvent bpmLogicalEvent ( event, true);
	    bpm->getLogicalEvent ( *itor, bpmLogicalEvent );
	    bpmLogicalEvent.display ( );
	}
    }

    cout << endl;

    itor = allModules.begin ( );
    for ( ; itor != allModules.end ( ); ++itor ) {

	BPMSpiInterfaceImp* bpm = getBpmInterface ( *itor, 9 );

	cout << endl << "Module " << *itor << " events setup " << endl;
	std::stringstream strStrm;
	bpm->displayEventsSetup ( strStrm, *itor );
	cout << strStrm.str ( );
    }
}

/*
 * This routine 
 * 1) ores event 0 from all acitve slots together 
 *    ores event 1 from all acitve slots together etc.
 * 2) connects the inputs of each active slots events to 
 *    the logically orred events.
 */
void
BpmVer2OneBucketSetup::connectActiveEvents ( )
{
    MapOfModuleSlots mapOfModuleSlots;

    getActiveSlots ( mapOfModuleSlots, m_pRsMap, m_dibuType );
    
    bool moreThanOneModuleActive =   mapOfModuleSlots.size ( ) > 1;

    // connect the events one module at a time
    MapOfModuleSlots::iterator itor = mapOfModuleSlots.begin ( );

    for ( ; itor != mapOfModuleSlots.end ( ); ++itor ) {

	unsigned int module = itor->first;
	SetOfSlots& slots   = itor->second;

	setupOneModuleEvents ( module, slots, moreThanOneModuleActive );

    }
    
}

/*
 * This routine manages the oring and connecting of events in
 * one module
 * 
 */
void
BpmVer2OneBucketSetup::setupOneModuleEvents ( unsigned int      module,
					      const SetOfSlots& slots,
					      bool              moreThanOneModule )
{
    vector<unsigned int> events;
    getDibuCardImp(module, 9)->getTheNonSerialEventNumbers ( events );

    orActiveSlotsEvents ( events, module, slots, moreThanOneModule );

    routeEvents ( events, module, slots, moreThanOneModule );

    setEventsSyncMode ( module, slots );
}
    
/*
 * This routine
 * 1) ores event 0 from all acitve slots together 
 *    ores event 1 from all acitve slots together etc.
 */
void
BpmVer2OneBucketSetup::orActiveSlotsEvents ( const vector<unsigned int>& events,
					     unsigned int                module,
					     const SetOfSlots&           slots,
					     bool                        moreThanOneModule)
{
    if ( slots.size ( ) == 0 ) return;

    BPMSpiInterfaceImp* bpm = getBpmInterface ( module, 9 );

    unsigned int logicalEvent = 0;
    vector<unsigned int>::const_iterator evtItor = events.begin ( );
    for ( ; evtItor != events.end ( ); ++evtItor, ++logicalEvent ) {

	bool eventIsSynchronous = *evtItor != PfailEvent;
	BpmLogicalEvent bpmLogicalEvent ( logicalEvent, eventIsSynchronous );

	// deicde what slots contribute to this event 
	// and or them together
	SetOfSlots::iterator itor = slots.begin ( );
	for ( ; itor != slots.end ( ) ; ++itor ) {
	    unsigned slot = *itor;
	    bpmLogicalEvent.addOrEventFromInst ( slot, *evtItor );
	}

	// set the logical oring in the hardware
	bpm->setLogicalEvent ( module, bpmLogicalEvent );
    }
}

/*
 * This routine connects the inputs of each active slots events to 
 *    the logically orred events.
 */
void
BpmVer2OneBucketSetup::routeEvents ( const vector<unsigned int>&  events,
				  unsigned int        module,
				  const SetOfSlots&   slots,
				  bool                moreThanOneModule )
{
    if ( slots.size ( ) == 0 ) return;

    OneInstEventRouting oneInstEventRouting ( 0, 0 );

    unsigned int logicalEvent = 0;
    vector<unsigned int>::const_iterator evtItor = events.begin ( );
    for ( ; evtItor != events.end ( ); ++evtItor, ++logicalEvent ) {
	oneInstEventRouting.addEvent ( *evtItor, c_LogicalEventSrcInstrument,
				       logicalEvent );
    }


    BPMSpiInterfaceImp* bpm = getBpmInterface ( module, 9 );

    SetOfSlots::iterator slotItor = slots.begin ( );
    for ( ; slotItor != slots.end ( ) ; ++slotItor ) {
	unsigned slot = *slotItor;
	oneInstEventRouting.setInstrumentNumber ( 0, slot );
	bpm->routeOneInstrumentsEvents ( module, slot, oneInstEventRouting );
    }

}

void
BpmVer2OneBucketSetup::setEventsSyncMode (  unsigned int      module,
					 const SetOfSlots& slots )
{
    vector<unsigned int> eventsVec;
    getDibuCardImp(module, 9)->getTheNonSerialEventNumbers ( eventsVec );

    EventsSyncModeMap  instrumnetInEventSyncModeMap;

    vector<unsigned int>::iterator evtItor = eventsVec.begin ( );
    for ( ; evtItor != eventsVec.end ( ); ++evtItor ) {
	unsigned int  event = *evtItor;
	bool eventIsSynchronous = ( event != PfailEvent ) ;
	instrumnetInEventSyncModeMap [ event ] = eventIsSynchronous;
    }

    std::map<unsigned int /* slot */, EventsSyncModeMap /* syncmode */> perSlotSyncMode;

    SetOfSlots::iterator itor = slots.begin ( );

    for ( ; itor != slots.end ( ) ; ++itor ) {
	unsigned slot = *itor;
	perSlotSyncMode[ slot ] = instrumnetInEventSyncModeMap;
    }

    BPMSpiInterfaceImp* bpm = getBpmInterface ( module, 9 );
    bpm->setEventsSynchronusMode( module, perSlotSyncMode );
}


/*
 * This routine
 */
void
BpmVer2OneBucketSetup::clearAllEventConnections ( )
{
    SetOfModules allModules;
    getAllModules ( allModules );

    SetOfModules::iterator itor = allModules.begin ( ) ;

    for ( ; itor != allModules.end ( ); ++itor ) {
	BPMSpiInterfaceImp* bpm = getBpmInterface ( *itor, 9 );
	bpm->clearAllEventsSetup( *itor );
    }
}
