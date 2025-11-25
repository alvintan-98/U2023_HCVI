//
//*******************************************************************
//
//	BpmVer2NoThmbSetup.cpp
//
//-------------------------------------------------------------------
//
// Copyright (C) 2006 Credence Systems Corporation
//
//
//-------------------------------------------------------------------
//

#include <sstream>
#include "BpmVer2NoThmbSetup.h"
#include "testerbus/manager/TesterBusIf.h"

//---------------------------------------------------------
//
using namespace CSC::Services::Dibu;
using namespace CSC::Services;

//---------------------------------------------------------
//

//---------------------------------------------------------
//

BpmVer2NoThmbSetup::BpmVer2NoThmbSetup ( CSCRM_ResMapInterface* pRsMap,
					 CSCInstrumentType*     pDibu )
{
    assert ( pDibu->getInstrumentTypeId ( ) == csc::keInstrumentType_DIBU );

    m_pRsMap   = pRsMap;
    m_dibuType = static_cast<DIBUType*>( pDibu );

    assert ( getBpmInterface( 0, 9 )->getBpmType ( ) == ebpmVer2 );

}

/*
 * This routine retrives the dibucardimp for the given module and slot
 */
DIBUCardImp* 
BpmVer2NoThmbSetup::getDibuCardImp ( unsigned int module, 
				     unsigned int slot )
{
  LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
  int slotDibu(translator.physicalCageSlot2systemSlot(module, slot));
  if (!m_dibuType->isDibuPresent(slotDibu)) {
    slotDibu = translator.physicalCageSlot2systemSlot(0, slot);
    assert(m_dibuType->isDibuPresent(slotDibu));
  }
  return m_dibuType->getDibuCardImpBySlot(slotDibu);
}


/*
 * This routine retrives the bpm interface that can access the given
 * module and slot
 */
BPMSpiInterfaceImp*
BpmVer2NoThmbSetup::getBpmInterface ( unsigned int module, 
				      unsigned int slot )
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
BpmVer2NoThmbSetup::setupForTestRuns ( unsigned int masterModule, 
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
BpmVer2NoThmbSetup::setupAllForTestRuns ( unsigned int masterModule, 
					  unsigned int masterSlot )
{

  //This is a stub
  return true;
}

/*
 * This routine
 */
bool
BpmVer2NoThmbSetup::testingIsDone ( )
{
    clearAllEventConnections ( );

    SetOfSlots slotsSet;
    for ( unsigned int slot = 0; slot < 3; ++slot ) {
	slotsSet.insert ( slot );
    }

    unsigned int module          = 0;
    setupOneModuleEvents ( module, slotsSet );

    module = 1;
    setupOneModuleEvents ( module, slotsSet );

    if ( getenv("DMD_DISPLAY_BPM") != 0 ) display ( );

    return true;
}

void
BpmVer2NoThmbSetup:: display ( )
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
BpmVer2NoThmbSetup::connectActiveEvents ( )
{
    MapOfModuleSlots mapOfModuleSlots;

    getActiveSlots ( mapOfModuleSlots, m_pRsMap, m_dibuType );
    

    // connect the events one module at a time
    MapOfModuleSlots::iterator itor = mapOfModuleSlots.begin ( );

    for ( ; itor != mapOfModuleSlots.end ( ); ++itor ) {

	unsigned int module = itor->first;
	SetOfSlots& slots   = itor->second;

	setupOneModuleEvents ( module, slots );

    }
    
}

/*
 * This routine manages the oring and connecting of events in
 * one module
 * 
 */
void
BpmVer2NoThmbSetup::setupOneModuleEvents ( unsigned int      module,
					   const SetOfSlots& slots)
{
    vector<unsigned int> events;
    getDibuCardImp( 0, 9)->getTheNonSerialEventNumbers ( events );

    orActiveSlotsEvents ( events, module, slots );

    routeEvents ( events, module, slots );

    setEventsSyncMode ( module, slots );
}
    
/*
 * This routine
 * 1) ores event 0 from all active slots together 
 *    ores event 1 from all active slots together etc.
 */
void
BpmVer2NoThmbSetup::orActiveSlotsEvents ( const vector<unsigned int>& events,
					  unsigned int       module,
					  const SetOfSlots&  slots)
{
    if ( slots.size ( ) == 0 ) return;

    BPMSpiInterfaceImp* bpm = getBpmInterface ( module, 9 );

    assert ( events.size ( ) <= 8 );

    unsigned int secondHalfLogicalEvents = events.size ( );

    unsigned int logicalEvent = 0;
    vector<unsigned int>::const_iterator evtItor = events.begin ( );
    for ( ; evtItor != events.end ( ); ++evtItor, 
	      ++logicalEvent, ++secondHalfLogicalEvents ) {

	bool eventIsSynchronous = *evtItor != PfailEvent;
	BpmLogicalEvent logicTableA ( logicalEvent, eventIsSynchronous );

	BpmLogicalEvent logicTableB (secondHalfLogicalEvents, eventIsSynchronous );

	// deicde what slots contribute to this event 
	// and or them together
	SetOfSlots::iterator itor = slots.begin ( );
	for ( ; itor != slots.end ( ) ; ++itor ) {
	    unsigned slot = *itor;
	    logicTableA.addOrEventFromInst ( slot, *evtItor );
	    logicTableB.addOrEventFromInst ( slot, *evtItor );
	}

	// add the event from the other bucket
	if ( secondHalfLogicalEvents < c_NumberOfThmbEvents ) {
	    logicTableA.addOrEventFromInst ( c_thmbInstrumentNumber, secondHalfLogicalEvents);
	}

	// set the logical oring in the hardware
	bpm->setLogicalEvent ( module, logicTableA );
	bpm->setLogicalEvent ( module, logicTableB );
    }
}

/*
 * This routine connects the inputs of each active slots events to 
 *    the logically orred events.
 */
void
BpmVer2NoThmbSetup::routeEvents ( const vector<unsigned int>&  events,
				  unsigned int                 module,
				  const SetOfSlots&            slots )
{
    if ( slots.size ( ) == 0 ) return;

    OneInstEventRouting inBucketEventRouting ( 0, 0 );

    unsigned int logicalEvent = 0;
    vector<unsigned int>::const_iterator evtItor = events.begin ( );
    for ( ; evtItor != events.end ( ); ++evtItor, ++logicalEvent ) {
	inBucketEventRouting.addEvent ( *evtItor, c_LogicalEventSrcInstrument,
				       logicalEvent );
    }

    BPMSpiInterfaceImp* bpm = getBpmInterface ( module, 9 );

    SetOfSlots::iterator slotItor = slots.begin ( );
    for ( ; slotItor != slots.end ( ) ; ++slotItor ) {
	unsigned slot = *slotItor;
	inBucketEventRouting.setInstrumentNumber ( module, slot );
	bpm->routeOneInstrumentsEvents ( module, slot, inBucketEventRouting );
    }

    OneInstEventRouting outOfBucketEventRouting ( 0, 0 );

    for ( unsigned int outBucketEvent = 8; outBucketEvent < 15; ++outBucketEvent, 
	      ++logicalEvent ) {

	outOfBucketEventRouting.addEvent ( outBucketEvent, c_LogicalEventSrcInstrument,
				       logicalEvent );
    }

    outOfBucketEventRouting.setInstrumentNumber ( 0, c_thmbInstrumentNumber );
    bpm->routeOneInstrumentsEvents ( module, c_thmbInstrumentNumber, outOfBucketEventRouting );

}

void
BpmVer2NoThmbSetup::setEventsSyncMode (  unsigned int      module,
					 const SetOfSlots& slots )
{
    vector<unsigned int> eventsVec;
    getDibuCardImp( 0, 9)->getTheNonSerialEventNumbers ( eventsVec );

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
BpmVer2NoThmbSetup::clearAllEventConnections ( )
{
    SetOfModules allModules;
    getAllModules ( allModules );

    SetOfModules::iterator itor = allModules.begin ( ) ;

    for ( ; itor != allModules.end ( ); ++itor ) {
	BPMSpiInterfaceImp* bpm = getBpmInterface ( *itor, 9 );
	bpm->clearAllEventsSetup( *itor );
    }
}

