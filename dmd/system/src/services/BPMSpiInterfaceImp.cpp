//
//*******************************************************************
//
//	$Workfile: BPMSpiInterfaceImp.cpp $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2003 Credence Systems Corporation
//
// Version: 1.0
// 
//
//-------------------------------------------------------------------
//

#include <vector>
#include "CSCMessageDriverInterface.h"
#include "UtilImpl.h"
#include "DMCRegDef.h"
#include "BPMSpiInterfaceImp.h"
#include "CInstrumentException.h"

#include "instrument_generic/generic/Instrument.h"       // LTXC::Core::Resource::Instrument
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"       // for Core::ThreadInfo

#include <cassert>


//-----------------------------------------------------------------------------
//
using namespace csc;
using namespace std;
using namespace CSC::Services;
using namespace CSC::Services::DMC;
using namespace LTXC;

#if (!NEW_CODE_FOR_BPM_1_9_3)
//-----------------------------------------------------------------------------
//
namespace CSC {
    namespace Services {
	unsigned int c_MultiBucketConfig      = 0x0001;
	unsigned int c_BucketPositionMask     = 0x0006;
	unsigned int c_BucketPositionStart    = 0x0001;
	bool versionDependentVarSet           = false;
    } // namespace Services
} // namespace CSC
#endif

//-----------------------------------------------------------------------------
//

eThmbPresentType  BPMSpiInterfaceImp::s_thmbPresent = eThmbPresentUnIntialized;

eDmcPresentType  BPMSpiInterfaceImp::s_dmcPresent = eDmcPresentUnIntialized;



std::map<unsigned int, unsigned int>
BPMSpiInterfaceImp::s_moduleSpiStartAdrs;

//static BPMSpiRegCache m_bmpSpiCache[CSC::Services::Dibu::c_BpmThmbModuleNumber+1];

unsigned int
BPMSpiInterfaceImp::m_eventAndEnableStartAdrs[ c_NumberOfLogicalEvents ] =  {
    c_BpmEventLogicAndEn0Adrs,
    c_BpmEventLogicAndEn1Adrs,
    c_BpmEventLogicAndEn2Adrs,
    c_BpmEventLogicAndEn3Adrs,
    c_BpmEventLogicAndEn4Adrs,
    c_BpmEventLogicAndEn5Adrs,
    c_BpmEventLogicAndEn6Adrs,
    c_BpmEventLogicAndEn7Adrs,
    c_BpmEventLogicAndEn8Adrs,
    c_BpmEventLogicAndEn9Adrs,
    c_BpmEventLogicAndEn10Adrs,
    c_BpmEventLogicAndEn11Adrs,
    c_BpmEventLogicAndEn12Adrs,
    c_BpmEventLogicAndEn13Adrs,
    c_BpmEventLogicAndEn14Adrs,
    c_BpmEventLogicAndEn15Adrs,
};

unsigned int
BPMSpiInterfaceImp::m_eventOrEnableStartAdrs[ c_NumberOfLogicalEvents ] =  {
    c_BpmEventLogicOrEn0Adrs,
    c_BpmEventLogicOrEn1Adrs,
    c_BpmEventLogicOrEn2Adrs,
    c_BpmEventLogicOrEn3Adrs,
    c_BpmEventLogicOrEn4Adrs,
    c_BpmEventLogicOrEn5Adrs,
    c_BpmEventLogicOrEn6Adrs,
    c_BpmEventLogicOrEn7Adrs,
    c_BpmEventLogicOrEn8Adrs,
    c_BpmEventLogicOrEn9Adrs,
    c_BpmEventLogicOrEn10Adrs,
    c_BpmEventLogicOrEn11Adrs,
    c_BpmEventLogicOrEn12Adrs,
    c_BpmEventLogicOrEn13Adrs,
    c_BpmEventLogicOrEn14Adrs,
    c_BpmEventLogicOrEn15Adrs,
};

BPMSpiInterfaceImp::BPMSpiInterfaceImp ( Core::InstrumentInfo const * instInfo,
					 csc::UINT32       module,
					 csc::UINT32       slot ) :
    m_dmdBus(instInfo->getInstr().getBus().getRegisterBus("DmdBus"))
{
    m_pInstInfo  = instInfo;
    m_module     = module;
    m_slot       = slot;

    m_regCacheEnabled = false;	// B.Heibler 14.11.07
    setupAdrsMap ( );	// setup of adresse map has to be done before any 
                        // register operation otherwise it will refuse to setup the maps

    m_bpmAccessAble = getVersionInfo ( m_module, m_versionInfo );

    setupVersionDependentVariables ( );

    using namespace CSC::Services::Dibu;
    m_bmpSpiCache[c_BpmBucketAMobuleNumber].setCacheInfo(m_pInstInfo, c_BpmBucketAMobuleNumber, CSC::Services::Dibu::c_BpmSpiBucket_A_BaseAdrs);
    m_bmpSpiCache[c_BpmBucketBMobuleNumber].setCacheInfo(m_pInstInfo, c_BpmBucketBMobuleNumber, CSC::Services::Dibu::c_BpmSpiBucket_B_BaseAdrs);
    m_bmpSpiCache[c_BpmBucketCMobuleNumber].setCacheInfo(m_pInstInfo, c_BpmBucketCMobuleNumber, CSC::Services::Dibu::c_BpmSpiBucket_C_BaseAdrs);
    m_bmpSpiCache[c_BpmBucketDMobuleNumber].setCacheInfo(m_pInstInfo, c_BpmBucketDMobuleNumber, CSC::Services::Dibu::c_BpmSpiBucket_D_BaseAdrs);
    m_bmpSpiCache[c_BpmThmbModuleNumber].setCacheInfo(m_pInstInfo, c_BpmBucketDMobuleNumber, CSC::Services::Dibu::c_BpmSpiThmbBaseAdrs);
}


/*
 * This routine
 */
BPMSpiInterfaceImp::~BPMSpiInterfaceImp ( )
{

}


/*
 * This routine is a static routine
 */
bool 
BPMSpiInterfaceImp::isThmbPresent ( bool spiInterfaceAvailable )
{

    if ( false == spiInterfaceAvailable ) {
	s_thmbPresent = eThmbNotPresent;
    } else if ( eThmbPresentUnIntialized == s_thmbPresent  ) {
	
	setupAdrsMap ( );

	setupVersionDependentVariables ( );

	s_thmbPresent = eThmbPresentUnknown;

	// read from module 0 slot 9
	unsigned int module = 0 ;
	unsigned slot = 9 ;
	using namespace CSC::Services::Dibu;
	unsigned int adrs =  s_moduleSpiStartAdrs[ c_BpmBucketAMobuleNumber ] + c_BpmGeneralCsrAdrs;

	CSCMessageDriverInterface* msgDriver = CSCMessageDriverInterface::getInstance ( );
	csc::UINT32 data ( msgDriver->readData( module, slot, adrs ) );
	s_thmbPresent = (data & c_MultiBucketConfig) ? eThmbPresent : eThmbNotPresent;
	}
    return eThmbPresent == s_thmbPresent;
}

bool 
BPMSpiInterfaceImp::isThmbPresent ( )
{
    return isThmbPresent ( true );
}

/*
 * This routine
 */
#if (!NEW_CODE_FOR_BPM_1_9_3) // This is the code for BPM firmware before 1.9.3
void
BPMSpiInterfaceImp::setupVersionDependentVariables ( )
{
    if ( versionDependentVarSet  ) return ;

    setupAdrsMap ( );

    unsigned int module = 0 ;
    unsigned slot = 9 ;

    using namespace CSC::Services::Dibu;

    unsigned int adrs =  s_moduleSpiStartAdrs[ c_BpmBucketAMobuleNumber ] + c_BpmVersionAdrs;

    CSCMessageDriverInterface* msgDriver = CSCMessageDriverInterface::getInstance ( );

	if (msgDriver->getSlotConfig(module, slot).doesExist()) {
		csc::UINT32 versionData ( msgDriver->readData( module, slot, adrs ) );

	CSCSFWVersion currentFirmwVersion ( "BPM", 
					    (versionData >> 12 ) & 0xF,  // rev
					    (versionData >> 4 ) & 0xFF, // ver
					    versionData & 0xF ); // build

	CSCSFWVersion minFirmwVersion ( "BPM", 1, 8, 3 );

	if ( currentFirmwVersion >= minFirmwVersion ) {
	    c_MultiBucketConfig      = c_MultiBucketConfig_1_8_3;
	    c_BucketPositionMask     = c_BucketPositionMask_1_8_3;
	    c_BucketPositionStart    = c_BucketPositionStart_1_8_3;
	} else {
	    c_MultiBucketConfig      = c_MultiBucketConfig_;
	    c_BucketPositionMask     = c_BucketPositionMask_;
	    c_BucketPositionStart    = c_BucketPositionStart_;
	}

	versionDependentVarSet = true;
    }
}
#else  // !NEW_CODE_FOR_BPM_1_9_3
// Set this function as dummy function, it should be removed later once the
// change of the code is completely confirmed.
void	
BPMSpiInterfaceImp::setupVersionDependentVariables ( )
{

}
#endif  // !NEW_CODE_FOR_BPM_1_9_3

/*
 * This routine
 */
void
BPMSpiInterfaceImp::setupAdrsMap ( )
{
    if ( s_moduleSpiStartAdrs.size ( ) != 0 ) return;

    using namespace CSC::Services::Dibu;

    s_moduleSpiStartAdrs[ c_BpmBucketAMobuleNumber ] = CSC::Services::Dibu::c_BpmSpiBucket_A_BaseAdrs;
    s_moduleSpiStartAdrs[ c_BpmBucketBMobuleNumber ] = CSC::Services::Dibu::c_BpmSpiBucket_B_BaseAdrs;
    s_moduleSpiStartAdrs[ c_BpmBucketCMobuleNumber ] = CSC::Services::Dibu::c_BpmSpiBucket_C_BaseAdrs;
    s_moduleSpiStartAdrs[ c_BpmBucketDMobuleNumber ] = CSC::Services::Dibu::c_BpmSpiBucket_D_BaseAdrs;
    s_moduleSpiStartAdrs[ c_BpmThmbModuleNumber ]    = CSC::Services::Dibu::c_BpmSpiThmbBaseAdrs;
    s_moduleSpiStartAdrs[ c_BpmClockModuleNumber ]   = CSC::Services::Dibu::c_BpmSpiDMCBaseAdrs;
    s_moduleSpiStartAdrs[ c_BpmStatusModuleNumber ]  = CSC::Services::Dibu::c_BpmSpiSysStatusBaseAdrs;
}

/*
 * This routine
 */
void
BPMSpiInterfaceImp::init ( unsigned int module,
			   unsigned int )
{
    // do this twice because the spi bus has a problem
    // with the first time it is written to
    writeReg ( module, c_BpmResetAdrs, c_BPM_RESET );
    writeReg ( module, c_BpmResetAdrs, c_BPM_RESET );

    // enable the util power
    writeReg ( module, c_BpmUtilPowerEnableAdrs, c_BPM_ENABLE_UTIL_POWER );

    // inform the clock module what module it is serving;
    
    if (!isThmbPresent ()) // on our d40 this will cause complete screw up of spi bus
      writeReg ( CSC::Services::Dibu::c_BpmClockModuleNumber, 0x0EC, module  );
    if ( module != 0 && isThmbPresent ( ) ) return;

    clearAllEventsSetup ( module );

    // make the back plane look like the old back plane
    // the old back plane was configured with three instruments
    // in slots 0 1 and 2
    vector<unsigned int> vectorOfSlots;
    for ( unsigned int slot = 0 ; slot < 3; ++slot ) {
	vectorOfSlots.push_back ( slot );
    }

    makeCompatableToOldBackPlane ( module, vectorOfSlots );
}

/*
 * This routine returns true if we can talk to the bpm 
 */
bool 
BPMSpiInterfaceImp::isBpmAccessable ( unsigned int module )
{
    // inform the clock module what module it is serving;
    return m_bpmAccessAble;
}


/*
 * This routine 
 */
bool 
BPMSpiInterfaceImp::getVersionInfo (  unsigned int  module,
				      unsigned int& versionInfo )
{
    bool gotVersionInfo = true;
    
    readReg( module, c_BpmVersionAdrs, versionInfo );
    if (versionInfo == 0) {
       gotVersionInfo = false;
    }

    return gotVersionInfo;
}

/*
 * This routine gets the event numbers available in
 * the system. Events 0 - 5 are general events
 *             Events 6 and 7 are the serial events
 *             Event  8 is the sfail event
 *             Event  9 is the pfail event
 */
void
BPMSpiInterfaceImp::getTheNonSerialEventNumbers ( std::vector<unsigned int>& eventsVector )
{
    for ( unsigned int event = 0 ; event < 10; ++event ) {
	// envent 6 and 7 are the serial events they are special
	// skip them
	if ( 6 == event || 7 == event ) continue;
	eventsVector.push_back ( event );
    }
}

/*------------------------------------------------------------------------------
 * This routine sets the delay for the events coming out of the bpm
 */
void
BPMSpiInterfaceImp::setEventsOutDelay ( unsigned int module, 
					unsigned int line, 
					unsigned int delayCount )
{
    assert ( delayCount >= 0 && delayCount <= c_MaxEventDelayCount );
    setPageRegister ( module, 1 );
    delayCount &= 0x000F;
    delayCount |= c_BPM_ENABLE_EVENT_DELAY_WRITE; 
    writeReg ( module, c_BpmEventDelayAdrs + (line * 4), delayCount );
    setPageRegister ( module, 0 );
}

void 
BPMSpiInterfaceImp::setEventsOutDelay(unsigned int module, 
				      unsigned int instrument, 
				      unsigned int event, 
				      unsigned int delayCount)
{
    setEventsOutDelay ( module, instrument * 10 + event, delayCount );
}


/*------------------------------------------------------------------------------
 * This routine gets the delay for the given module
 */
void
BPMSpiInterfaceImp::getEventsOutDelay ( unsigned int   module, 
					unsigned int line, 
					unsigned int& delayCount )
{
    setPageRegister ( module, 1 );
    unsigned int uiDelay;
    readReg ( module, c_BpmEventDelayAdrs + (line * 4), uiDelay );
    delayCount = uiDelay & 0xF;
    setPageRegister ( module, 0 );

}

void 
BPMSpiInterfaceImp::getEventsOutDelay(unsigned int  module, 
				      unsigned int  instrument, 
				      unsigned int  event, 
				      unsigned int& delayCount)
{
    getEventsOutDelay ( module, instrument * 10 + event, delayCount );
}

/*------------------------------------------------------------------------------
 *  General note on events and logical events
 *
 * Event From Instruments
 *      Each instrument in a bucket has 10 out going events. There are 
 *      10 insturments in the system. Thus 100 events are generated in a 
 *      module. All of the 100 events are routed to the BPM in that module.
 *
 * Events from THMB
 *      If the system is a multi bucket system and it has a THMB, the THMB
 *      will contribute additional 15 events that go to the BPM.
 * 
 * Events Coming into the BPM
 *      From the above note we see that there are 100 events if there is no 
 *      THMB or 115 events if there is A THMB that go into the BPM.
 *
 * Logical Events.
 *      At the BPM any of the 100 ( 115 ) events  can be ored and anded 
 *      together to create the output of one logical event.
 *      There are 16 logical events. 
 *
 * Events Going to Instruments
 *      Each instrument in a bucket can receive 10 events. These events 
 *      come from the BPM routing.
 *
 * Events to the THMB
 *      The THMB can receive 15 events from each bucket. These events
 *      come from the BPM routing.
 *
 * Event Routing
 *      Each instrumnets/ THMBs input events can be connected to any of 
 *      the 100 (115) events that come into the BPM or any of the 16 logical
 *      events that are generated in the BPM.
 *      In the BPM any of the incoming and logical events can be routed to 
 *      any of the outgoing events.
 *
 * Logical Events
 *      16 logical events are generated in the BPM by selectively combining 
 *      any of the events that come into the BPM. 
 *      Each logical event is generated by selectively oring and anding the 
 *      100 ( 115 ) events that come into the BPM.
 *      Each logical event has a 115 bits wide bit field in the hardware to 
 *      indecate which of the 100 (115) events are used in the and logic 
 *      and another 115 bits wide bit field in the hardware to indecate 
 *      which of the 115 events are used int the or logic.
 * 
 * Organisation of the bit fields.
 *      Each of The 115 bits are in a 16 bit register bank. Each register 
 *      bank has 8 registers. 
 *      bit  0 of register 0 masks event 0 from slot 0
 *      bit  1 of register 0 masks event 1 from slot 0
 *      .....    .....  ........    .....
 *      .....    .....  ........    .....
 *      bit  9 of register 0 masks event 9 from slot 0
 *      bit 10 of register 0 masks event 0 from slot 1
 *      bit 11 of register 0 masks event 1 from slot 1
 *      .....    .....  ........    .....
 *      .....    .....  ........    .....
 *      bit 14 of register 0 masks event 4 from slot 1
 *      bit 15 of register 0 masks event 5 from slot 1
 *      bit  0 of register 1 masks event 6 from slot 1
 *      bit  1 of register 1 masks event 7 from slot 1
 *      bit  2 of register 1 masks event 8 from slot 1
 *      bit  3 of register 1 masks event 9 from slot 1
 *      bit  4 of register 1 masks event 0 from slot 2
 *      bit  5 of register 1 masks event 1 from slot 2
 *      bit  6 of register 1 masks event 1 from slot 2
 *      .....    .....  ........    .....
 *      .....    .....  ........    .....
 *      bit  0 of register 7 masks event  12 from slot THMB
 *      bit  1 of register 7 masks event  13 from slot THMB
 *      bit  2 of register 7 masks event  14 from slot THMB
 *
 */
 
/*
 * This routine adds events from a given instrument to the and logic
 *      of a logical event. The events to be added are in the argument
 *      EventList.
 */
void
BPMSpiInterfaceImp::
addAndEventsFromAnInstToAlogicalEvent ( unsigned int      module,
					unsigned  int     logicalEventNumber,
					unsigned  int     eventSrcInstrument,
					const EventList&  eventsToBeAnded )
{
    addEventsFromAnInstToAlogicalEvent ( module, eAndLogic, logicalEventNumber, 
					 eventSrcInstrument, eventsToBeAnded );
}

/*
 * This routine adds events from a given instrument to the or logic
 *      of a logical event. The events to be added are in the argument
 *      EventList
 */
void
BPMSpiInterfaceImp::
addOrEventsFromAnInstToAlgicalEvent ( unsigned int      module,
				      unsigned int      logicalEventNumber,
				      unsigned int      eventSrcInstrument,
				      const EventList&  eventsToBeOred )
{
    addEventsFromAnInstToAlogicalEvent ( module, eOrLogic, logicalEventNumber, 
					 eventSrcInstrument, eventsToBeOred );
}

/*
 * This routine adds events from a given instrument to the or logic
 *      or and logic of a logical event. The argument eLogicType indecates
 *      if we are adding to the or logic or and logic.
 *      The events to be added are in the argument EventList
 */
void
BPMSpiInterfaceImp::
addEventsFromAnInstToAlogicalEvent ( unsigned int      module,
				     eLogicType        logicType,
				     unsigned int      logicalEventNumber,
				     unsigned int      srcInstrument,
				     const EventList&  eventsFromAnInstrument )
{
    // create the event enables for the instrument
    unsigned int eventEnable = 0;
    EventList::const_iterator evtItor = eventsFromAnInstrument.begin ( );
    for ( ; evtItor != eventsFromAnInstrument.end ( ); ++evtItor ) {

	assert ( BpmLogicalEvent::isValidInstrumentEvent ( srcInstrument, 
							   *evtItor ) );
	eventEnable |= ( 1 << *evtItor );

    }

    setOneInstrumentsContributionToAlogicalEvent ( module, srcInstrument,
						   logicType,
						   logicalEventNumber,
						   eventEnable );
}

/*------------------------------------------------------------------------------
 * This routine sets up the sources of the 'or' and 'and' logic of a logical
 *      event. The argument BpmLogicalEvent contains which logical event is being
 *      setup and what instruments and which events from these instruments are used
 *      to generate the logical event.
 */
void
BPMSpiInterfaceImp::setLogicalEvent ( unsigned int      module,
				      BpmLogicalEvent&  bpmLogicalEvent )
{
    for ( unsigned int instrument = 0 ; instrument < 11 ; ++instrument ) {

	addEventsFromAnInstToAlogicalEvent ( module, eAndLogic, 
					     bpmLogicalEvent.eventNumber ( ), instrument,
					     bpmLogicalEvent.getAndEventsFromInst ( instrument ));

	addEventsFromAnInstToAlogicalEvent ( module, eOrLogic, 
					     bpmLogicalEvent.eventNumber ( ), instrument,
					     bpmLogicalEvent.getOrEventsFromInst ( instrument ));
    }
}

/*------------------------------------------------------------------------------
 * This routine gets the sources of the 'or' and 'and' logic of a logical
 *      event. The argument BpmLogicalEvent will contain 
 *      what instruments and which events from these instruments are used
 *      to generate the logical event when the routine returns.
 *
 */
void
BPMSpiInterfaceImp::getLogicalEvent ( unsigned int      module,
				      BpmLogicalEvent&  bpmLogicalEvent )
{
    std::vector<unsigned int> andEventEnables;
    getAlogicalEventsAndSources ( module, bpmLogicalEvent.eventNumber ( ), 
				  andEventEnables );

    std::vector<unsigned int> orEventEnables;
    getAlogicalEventsOrSources ( module, bpmLogicalEvent.eventNumber ( ), 
				 orEventEnables );

    for ( unsigned int instrument = 0 ; instrument < andEventEnables.size ( );
	  ++instrument ) {

	EventList& oneInstOrEvents = 
	    const_cast<EventList&>(bpmLogicalEvent.getOrEventsFromInst ( instrument ));

	oneInstOrEvents.clear ( );

	EventList& oneInstAndEvents = 
	    const_cast<EventList&>( bpmLogicalEvent.getAndEventsFromInst ( instrument ));

	oneInstAndEvents.clear ( );

	for ( unsigned int i = 0 ; i < 16; i++ ) {
	  if ( andEventEnables[ instrument ] & ( 1 << i ) ) {
	    oneInstAndEvents.push_back ( i );
	  }

	  if ( orEventEnables[ instrument ] & ( 1 << i ) ) {
	    oneInstOrEvents.push_back ( i );
	  }
	}
    }
}

/*------------------------------------------------------------------------------
 * This routine clears or all these. 
 *      1) all the incoming events ( incoming to the instrument are grounded )
 *      2) all of the logical events sources are cleared.
 *      3) all the events are set to synchronous mode
 */
void
BPMSpiInterfaceImp::clearAllEventsSetup ( unsigned int module )
{
    // connect the incoming events of all the instruments to 
    // ground
    clearConnectionToAllInstrumentsInEvents( module );
    
    // clear all the source of the logical events.
    clearAllLogicalEventsSource ( module );

    // make all the events synchronous
    clearSyncMode ( module );
}

/*------------------------------------------------------------------------------
 * This routine clears all the inputs to all the logical events.
 */
void
BPMSpiInterfaceImp::clearAllLogicalEventsSource ( unsigned int module ) 
{
    for ( unsigned int event = 0 ; event < c_NumberOfLogicalEvents; ++event ) {
	clearAllLogicalEventsOrSource ( module, event );
	clearAllLogicalEventsAndSource ( module, event );
    }
}

/*------------------------------------------------------------------------------
 * This routine clears the source of the or logic for a given logical event.
 */
void
BPMSpiInterfaceImp::clearAllLogicalEventsOrSource ( unsigned int  module,
						    unsigned int logicalEventNumber )
{
    clearAlogicalEventsSource ( module, eOrLogic , logicalEventNumber );
}

/*------------------------------------------------------------------------------
 * This routine clears the source of the and logic for a given logical event.
 */
void
BPMSpiInterfaceImp::clearAllLogicalEventsAndSource ( unsigned int  module,
						     unsigned int  logicalEventNumber )
{
    return clearAlogicalEventsSource ( module, eAndLogic , logicalEventNumber );
}

/*------------------------------------------------------------------------------
 *
 * This routine clears all the event source of a particular logic type
 *     for a given logical event.
 */
void
BPMSpiInterfaceImp::clearAlogicalEventsSource ( unsigned int module,
						eLogicType   logicType,
						unsigned int logicalEventNumber )
{
    assert ( logicalEventNumber >= 0 && 
	     logicalEventNumber < c_NumberOfLogicalEvents );

    for ( unsigned int srcInstrument = 0 ; srcInstrument <= 10; ++ srcInstrument ) {

	setOneInstrumentsContributionToAlogicalEvent ( module,
						       srcInstrument,
					               logicType,
						       logicalEventNumber,
						       0 );
    }
}

/*------------------------------------------------------------------------------
 * This routine sets all the events to synchronous mode
 */
void
BPMSpiInterfaceImp::clearSyncMode ( unsigned int module )
{
    EventsSyncModeMap eventsSyncModeMap;

    bool synchronousS = true;
    for (  unsigned int event = 0 ; event < 10; ++event ) {
	eventsSyncModeMap [ event ] = synchronousS;
    }

    for ( unsigned int instrument = 0 ;  instrument < c_thmbInstrumentNumber; ++instrument ) {
	setEventsComingIntoBpmSynchronousState ( module, instrument, eventsSyncModeMap );
	setEventsGoingOutOfBpmSynchronousState ( module, instrument, eventsSyncModeMap );
    }


    // clear the thmb events sync mode
    for (  unsigned int event = 0 ; event < c_NumberOfThmbEvents; ++event ) {
	eventsSyncModeMap [ event ] = synchronousS;
    }

    setEventsComingIntoBpmSynchronousState ( module, c_thmbInstrumentNumber, eventsSyncModeMap );
    setEventsGoingOutOfBpmSynchronousState ( module, c_thmbInstrumentNumber, eventsSyncModeMap );

    // clear the logical events sync mode
    for ( unsigned int event = 0 ; event < c_NumberOfLogicalEvents; ++event ) {
	eventsSyncModeMap [ event ] = synchronousS;
    }

    setLogicalBlockSynchronousState ( module, eventsSyncModeMap );
}

/*------------------------------------------------------------------------------
 *
 * This routine gets the events that are ored together to create 
 *      a given logical event. The output is in a vector.
 *      each entry in the vector corresponds to an instrument. Thus 
 *      EventEnables[ 0 ] is a bit field that indecates which of the 10 events 
 *                        from the instrument in slot 0 are used to create the 
 *                        logical event.
 */
void
BPMSpiInterfaceImp::
getAlogicalEventsOrSources ( unsigned int               module,
			     unsigned int               eventNumber,
			     std::vector<unsigned int>& eventEnables)
{
    getAlogicalEventsSources ( module, eOrLogic, eventNumber, eventEnables);
}

/*
 * This routine gets the events that are anded together to create 
 *      a given logical event. The output is in a vector.
 *      each entry in the vector corresponds to an instrument. Thus 
 *      EventEnables[ 0 ] is a bit field that indecates which of the 10 events 
 *                        from the instrument in slot 0 are used to create the 
 *                        logical event.
 */
void
BPMSpiInterfaceImp::
getAlogicalEventsAndSources ( unsigned int               module,
			      unsigned int               eventNumber,
			      std::vector<unsigned int>& eventEnables)
{
    getAlogicalEventsSources ( module, eAndLogic, eventNumber, eventEnables);
}

/*------------------------------------------------------------------------------
 *
 * This routine gets the events that are ored or anded together to create 
 *      a given logical event. The output is in a vector.
 *      each entry in the vector corresponds to an instrument. Thus 
 *      EventEnables[ 0 ] is a bit field that indecates which of the 10 events 
 *                        from the instrument in slot 0 are used to create the 
 *                        logical event.
 */
void
BPMSpiInterfaceImp::
getAlogicalEventsSources ( unsigned int               module,
			   eLogicType                 logicType,
			   unsigned int               logicalEventNumber,
			   std::vector<unsigned int>& eventEnables )
{
    eventEnables.clear ( );

    // the src instrument are from 0 to 10 because the THMB also contributes to 
    // the event logic setup. The thmb is treated as intrument 10
    for ( unsigned int srcInstrument = 0 ; srcInstrument <= 10; ++srcInstrument ) {
	
	unsigned int oneInstrumentsContribution = 
	    getOneInstrumentsContributionToAlogicalEvent ( module, 
							   srcInstrument,
							   logicType,
							   logicalEventNumber );

	eventEnables.push_back ( oneInstrumentsContribution );
    }

}

// FIX move to header file
unsigned int 
BPMSpiInterfaceImp::
instrumentsEventMask ( unsigned int intrumentNumber ) 
{
  static unsigned int thmbMask = (1 << c_NumberOfThmbEvents) - 1;
  static unsigned int otherInstMask = (1 << c_NumberOfEventsPerInstrument) - 1;

  return (intrumentNumber == c_thmbInstrumentNumber) ? thmbMask : otherInstMask;
}

/*------------------------------------------------------------------------------
 *
 * A logical event has two 115 bits of bit field. One for each logical type.
 *      The bit field is used to mask which incoming events are used to generate
 *      the logical event. see the general not on events. 
 *      This routine extracts the mask for a given instrument from the bit fileld
 *      and right justifies it.
 */
unsigned int
BPMSpiInterfaceImp::
getOneInstrumentsContributionToAlogicalEvent ( unsigned int      module,
					       unsigned int      srcInstrument,
					       eLogicType        logicType,
					       unsigned int      logicalEventNumber )
{
    assert ( srcInstrument >= 0 && srcInstrument <= 10 );

    unsigned int instrumentEventStartBitNumber =
	c_NumberOfEventsPerInstrument * srcInstrument;

    unsigned int eventEnableIndex              = instrumentEventStartBitNumber / 16;
    unsigned int eventEnableOffsetStart        = instrumentEventStartBitNumber % 16;

    unsigned int oneIstrumentsEventEnable = 
	getTwoEventEnableRegValues ( module, logicType,
				     logicalEventNumber,
				     eventEnableIndex );

    oneIstrumentsEventEnable  >>=  eventEnableOffsetStart;
    oneIstrumentsEventEnable &= instrumentsEventMask ( srcInstrument );

    return oneIstrumentsEventEnable;
}

/*------------------------------------------------------------------------------
 *
 * A logical event has two 115 bits of bit field. One for each logical type.
 *      The bit field is used to mask which incoming events are used to generate
 *      the logical event. see the general not on events. 
 *      This routine places the given mask for the logical event at the 
 *      appropriate place and writes it out.
 */
void
BPMSpiInterfaceImp::
setOneInstrumentsContributionToAlogicalEvent ( unsigned int      module,
					       unsigned int      srcInstrument,
					       eLogicType        logicType,
					       unsigned int      logicalEventNumber,
					       unsigned int      oneIstrumentsEventEnable )
{
    assert ( srcInstrument >= 0 && srcInstrument <= 10 );

    unsigned int instrumentEventStartBitNumber =
      c_NumberOfEventsPerInstrument * srcInstrument;

    unsigned int eventEnableIndex              = instrumentEventStartBitNumber / 16;
    unsigned int eventEnableOffsetStart        = instrumentEventStartBitNumber % 16;
    
    unsigned int twoRegValue = getTwoEventEnableRegValues ( module, logicType,
							    logicalEventNumber,
							    eventEnableIndex );


    unsigned mask = instrumentsEventMask ( srcInstrument ) << eventEnableOffsetStart;
    oneIstrumentsEventEnable  <<=  eventEnableOffsetStart;

    twoRegValue = ( twoRegValue & ~mask ) | ( oneIstrumentsEventEnable & mask );

    if ( eAndLogic == logicType && c_thmbInstrumentNumber == srcInstrument ) {
	twoRegValue |= (c_evnts112To114WriteEn << 16); // or to the upper word
    } 

    setTwoEventEnableRegValues ( module, logicType, logicalEventNumber,
				 eventEnableIndex, twoRegValue );

}


/*------------------------------------------------------------------------------
 *
 * This routine connects all the events going into all the instruments and THMB
 * to ground. This effectively disconnects the events going to the instruments
 */
void
BPMSpiInterfaceImp::clearConnectionToAllInstrumentsInEvents( unsigned int module )
{
    std::vector<unsigned int> eventsToClear;
    for ( unsigned int event = 0 ; event < c_NumberOfEventsPerInstrument; ++event ) {
	eventsToClear.push_back ( event );
    }

    for ( unsigned int instrument = 0 ; instrument < 10; ++instrument ) {
	clearConnectionToAnInstrumentsInEvents(  module, instrument, 
						 eventsToClear );
    }

    // clear the THMB events
    eventsToClear.clear ( );
    for ( unsigned int event = 0 ; event < c_NumberOfThmbEvents; ++event ) {
	eventsToClear.push_back ( event );
    }

    clearConnectionToAnInstrumentsInEvents(  module, c_thmbInstrumentNumber, eventsToClear );
}

/*------------------------------------------------------------------------------
 *
 * This routine connects the events that go to the given instrument/THMB to
 *       ground. Thus effectively disconnecting the events. 
 */
void
BPMSpiInterfaceImp::
clearConnectionToAnInstrumentsInEvents( unsigned int               module,
					unsigned int               instrument,
					std::vector<unsigned int>& eventsToClear)
{
    assert ( instrument <= c_thmbInstrumentNumber );

    std::vector<unsigned int>::iterator evtItor = eventsToClear.begin ( );
    for (  ; evtItor < eventsToClear.end(); ++evtItor ) {

	assert ( BpmLogicalEvent::isValidInstrumentEvent ( instrument, 
							   *evtItor ) );
	unsigned int adrs = instrumentsInEventRoutingAdrs ( module, instrument, *evtItor );

	writeReg ( module, adrs, 0x005FF );
    }
}

/*------------------------------------------------------------------------------
 *
 * This routine  routs the events that come into the BPM
 *      to the events that go to a given instrument. The argument
 *      OneInstEventRouting contains how the events that are going 
 *      to an instrument should be routed. It indecats which incoming 
 *      events of a given instrument should be connected to which
 *      instruments outgoing event.
 */
void
BPMSpiInterfaceImp::
routeOneInstrumentsEvents ( unsigned int                module,
			    unsigned int                trgtInstrument,
			    const OneInstEventRouting&  targetInstEventRouting )
{


    for ( unsigned int routeNum = 0 ; routeNum < targetInstEventRouting.numberOfRouting ( ); 
	  ++routeNum ) {

	unsigned int targetEvent     = targetInstEventRouting.targetEvent ( routeNum );
	unsigned int srcInstrument = targetInstEventRouting.sourceInst ( routeNum );
	unsigned int srcEvent        = targetInstEventRouting.sourceEvent ( routeNum );

	routeOneEvent ( module, srcInstrument, srcEvent, trgtInstrument, targetEvent );
    }	

}

/*------------------------------------------------------------------------------
 *
 * This routine routs one output event from one instrument to the 
 *               input event of another instrument both insturments are in the
 *               same module
 */
void
BPMSpiInterfaceImp:: routeOneEvent ( unsigned int module,
				     unsigned int srcInstrument,
				     unsigned int srcEvent,
				     unsigned int trgtInstrument,
				     unsigned int targetEvent,
				     bool         inSync, 
				     bool         outSync)
{
    static unsigned int writeEnables = c_eventRutingSelectWriteEn | 
	c_eventIntoBpmSyncModeSelectWriteEn | c_eventOutOfBpmSyncModeSelectWriteEn;

    unsigned int routingSelectStart;

    switch ( srcInstrument ) {
    case c_GroundSrcInstrument: routingSelectStart = 0xF0; srcEvent = 0xF; break;
    case c_LogicalEventSrcInstrument: routingSelectStart = c_eventRoutingSelectLogicalEventsStart; break;
    default: 
	routingSelectStart = (( CSC::Services::Dibu::c_BpmThmbModuleNumber == module ) ? 32 : 16 ) 
	    * srcInstrument; break;
    }

    unsigned int adrs = instrumentsInEventRoutingAdrs ( module, trgtInstrument, targetEvent );

    unsigned int data = writeEnables | ( routingSelectStart + srcEvent )
	| ( inSync ? c_eventsIntoBpmSynchronous : c_eventsIntoBpmAsynchronous )  
	| ( outSync ? c_eventsOutOfBpmSynchronous : c_eventsOutOfBpmAsynchronous ) ;
    
    writeReg ( module, adrs, data );

}

unsigned int 
BPMSpiInterfaceImp::instrumentsInEventRoutingAdrs ( unsigned int module,
						    unsigned int instrument,
						    unsigned int eventNumber )
 {
     unsigned int maxEvent = maxInstrumentEvents( module ); 
     unsigned int adrs = c_BpmEventRoutingSelectAdrs + 
	 4 * ( (instrument * maxEvent) + eventNumber );
     return adrs;
 }

/*------------------------------------------------------------------------------
 *
 * This routine gets the source of on outgoing event. The source on an outgoing
 *      event can be any one of the events from any of the insturments, from the
 *      thmb or one of the logical events
 */
void
BPMSpiInterfaceImp::getOneEventsSource ( unsigned int  module,
					 unsigned int  targetInst,
					 unsigned int  targetEvent,
					 unsigned int& sourceInst,
					 unsigned int& sourceEvent)
{
    unsigned int muxSetting;
    unsigned int adrs = instrumentsInEventRoutingAdrs ( module, targetInst, targetEvent );
    readReg ( module, adrs, muxSetting );

    unsigned int sourceEventOnly = muxSetting & 0xFF;

    switch  (sourceEventOnly & 0xF0 ) {
    case c_eventRoutingSelectLogicalEventsStart : sourceInst = c_LogicalEventSrcInstrument; break;
    case c_eventRoutingSelectGrnd               : sourceInst = c_GroundSrcInstrument; break;
    default:  sourceInst  = sourceEventOnly / 16; break;
    }

    sourceEvent = sourceEventOnly % 16;
}

/*------------------------------------------------------------------------------
 * This routine gets the mux setting for all the events of a given instrument.
 *    The mux setting selects what events are routed to the given instrument.
 */
void
BPMSpiInterfaceImp::getAnInstrumentsRoutingMuxSetting ( unsigned int          module,
							unsigned int          instrument,
							vector<unsigned int>& oneInstEventsMuxSetting )
{
    unsigned int numOfEvents = (instrument == c_thmbInstrumentNumber ? 15 : 10);

    for ( unsigned int event = 0 ;  event < numOfEvents ; ++event ) {
	unsigned int muxSetting;
	unsigned int adrs = instrumentsInEventRoutingAdrs ( module, instrument, event );
	readReg ( module, adrs, muxSetting );
	oneInstEventsMuxSetting.push_back( muxSetting );
    }	

}



/*------------------------------------------------------------------------------
 * Each logical event is formed from oring and anding 115 events.
 *      Which events are ored or anded together is controled by a 115 bits wide
 *      bit field.
 * This routine reads two consective registers in the bit field.
 *      
 */
unsigned int 
BPMSpiInterfaceImp::getTwoEventEnableRegValues ( unsigned int module,
						 eLogicType   logicType,
						 unsigned int eventNumber,
						 unsigned int startIndex )
{
    unsigned int adrs = 
      logicalEventEnableAdrs ( logicType, eventNumber, startIndex );

    unsigned int data1;
    unsigned int data2;
    readReg ( module, adrs, data1 );
    readReg ( module, nextEnableAdrs ( adrs ), data2 );

    return data1  | ( data2 << 16);
}

/*------------------------------------------------------------------------------
 * Each logical event is formed from oring and anding 115 events.
 *      Which events are ored or anded together is controled by a 115 bits wide
 *      bit field.
 * This routine sets two consective registers in this bit field
 */
void
BPMSpiInterfaceImp::setTwoEventEnableRegValues ( unsigned int module,
						 eLogicType   logicType,
						 unsigned int eventNumber,
						 unsigned int startIndex,
						 unsigned int evntEnableValue)
{
    unsigned int adrs =
      logicalEventEnableAdrs ( logicType, eventNumber, startIndex );

    writeReg ( module, adrs, evntEnableValue & 0xFFFF);

    writeReg ( module, nextEnableAdrs ( adrs ), 
	       (evntEnableValue >> 16 ) & 0xFFFF );

}

/*------------------------------------------------------------------------------
 * This routine sets the mode of the events given in the argument
 *       to synchronous or asynchronous.
 *       The argument perSlotSyncMode is a map of a slot number
 *       to  EventsSyncModeMap. And EventsSyncModeMap is a map of
 *       an event and its sync mode. 
 *
 *       Thus perSlotSyncMode is
 *       std::map< slot, std::map< event, sync mode > 
 *
 *      It does its job by calling helper functions to set the sync mode for the
 *      events of a slot
 */
void
BPMSpiInterfaceImp::setEventsSynchronusMode ( unsigned int                                module,
					      const map<unsigned int, EventsSyncModeMap>& perSlotSyncMode )
{
    
    map<unsigned int, EventsSyncModeMap>::const_iterator perSlotItor = 
	perSlotSyncMode.begin ( );

    for ( ; perSlotItor != perSlotSyncMode.end ( ); ++perSlotItor ) {

	unsigned int instrument = perSlotItor->first;
	const EventsSyncModeMap& evntSyncModeMap = perSlotItor->second;

	setOneInstrumentsEventsSynchronusMode ( module, instrument, evntSyncModeMap );

    }

}
					      
/*------------------------------------------------------------------------------
 * This routine sets the sync mode of the events of a given instrument 
 *       to synchronous or asynchronous.
 *       The argument EventsSyncModeMap  is a map of an event and its sync mode. 
 *
 *      Three things have to be setup to set the sync mode of an event.
 *      1) The sync mode of the event as it is going out of the event mux.
 *      2) The sync mode of the events that are comming into the BPM and are
 *         routed to the input the instrument.
 *      3) The sync mode of the logical events output that are routed to the input
 *         of the instrument. And the events that come into the BPM that 
 *         contribute to the logical event.
 */
void
BPMSpiInterfaceImp::
setOneInstrumentsEventsSynchronusMode ( unsigned int             module,
					unsigned int             instrument,
					const EventsSyncModeMap& evntSyncModeMap )
{

    // first set the sync mode of the event going out of the bpm
    setEventsGoingOutOfBpmSynchronousState ( module, instrument, evntSyncModeMap );

    // now look at each event and what is routed to that event and set
    // the sync mode of the source events

    // get the source events that are routed to the input events of the 
    // given instrumnet 
    vector<EventsSyncModeMap> perSlotEventsSourcesAndSyncModeMap( 11 );
    EventsSyncModeMap         logicalEventsSyncMode;

    getAnInstrumentsInEventsSources ( module, instrument, evntSyncModeMap, 
				      perSlotEventsSourcesAndSyncModeMap,
				      logicalEventsSyncMode );


    // now set the sync mode of the events comming into the bpm
    for ( size_t srcInst = 0; srcInst < perSlotEventsSourcesAndSyncModeMap.size ( ); ++srcInst ) {
	setEventsComingIntoBpmSynchronousState ( module, srcInst, 
						 perSlotEventsSourcesAndSyncModeMap [ srcInst ] );
    }

    // set the logical events output sync mode
    setLogicalBlockSynchronousState ( module, logicalEventsSyncMode );
}

/*------------------------------------------------------------------------------
 * This routine
 *
 */
void
BPMSpiInterfaceImp::
getAnInstrumentsInEventsSources ( unsigned int               module,
				  unsigned int               instrument, 
				  EventsSyncModeMap          evntSyncModeMap, 
				  vector<EventsSyncModeMap>& perSlotEventsSourcesAndSyncModeMap, 
				  EventsSyncModeMap          logicalEventsSyncMode )
{
    while ( perSlotEventsSourcesAndSyncModeMap.size ( ) < 11 ) {
	perSlotEventsSourcesAndSyncModeMap.push_back ( EventsSyncModeMap ( ) );
    }

    EventsSyncModeMap::const_iterator evtSyncMapItor =  evntSyncModeMap.begin ( );
    for ( ; evtSyncMapItor != evntSyncModeMap.end ( ); ++evtSyncMapItor ) {
	unsigned int event         = evtSyncMapItor->first;
	bool         isSynchronous = evtSyncMapItor->second;

	unsigned int muxSetting;
	unsigned int adrs = instrumentsInEventRoutingAdrs ( module, instrument, event );
	readReg ( module, adrs, muxSetting );

	muxSetting &= 0xFF;
	
	if ( 0xFF == muxSetting ) continue;

	if ( isMuxSettingForAlogicalEvent ( muxSetting ) ) {
	    unsigned int logicalEventNumber = muxSetting - c_eventRoutingSelectLogicalEventsStart;
	    addLogicalEventSourceToPerSlotSyncModeMap ( module, logicalEventNumber,
							isSynchronous,
							perSlotEventsSourcesAndSyncModeMap );
	    logicalEventsSyncMode[ logicalEventNumber ] = isSynchronous;
	} else {
	    unsigned int sourceInst    = muxSetting / 16;
	    unsigned int eventFromInst = muxSetting % 16;
	    assert ( sourceInst < perSlotEventsSourcesAndSyncModeMap.size ( ) );
	    perSlotEventsSourcesAndSyncModeMap[ sourceInst ][ eventFromInst ] = isSynchronous;
	}
    }

}

/*------------------------------------------------------------------------------
 * This routine
 *
 */
void
BPMSpiInterfaceImp::
addLogicalEventSourceToPerSlotSyncModeMap ( unsigned int              module,
					    unsigned int              logicalEventNumber,
					    bool                      isSynchronous,
					    vector<EventsSyncModeMap>& perSlotEventsSourcesAndSyncModeMap )
{
    BpmLogicalEvent bpmLogicalEvent( logicalEventNumber, isSynchronous );

    getLogicalEvent ( module, bpmLogicalEvent );

    for ( unsigned int instrument = 0 ; instrument < 11 ; ++instrument ) {

	while ( instrument >= perSlotEventsSourcesAndSyncModeMap.size () ) {
	    perSlotEventsSourcesAndSyncModeMap.push_back ( EventsSyncModeMap ( ) );
	}

	const EventList& oneInstAndEvents = bpmLogicalEvent.getAndEventsFromInst ( instrument );

	EventList::const_iterator eventItor = oneInstAndEvents.begin ( );
	for ( ; eventItor != oneInstAndEvents.end ( ); ++eventItor ) {
	    unsigned int event = *eventItor;
	    perSlotEventsSourcesAndSyncModeMap[ instrument ][ event ] = isSynchronous;
	}

	const EventList& oneInstOrEvents = bpmLogicalEvent.getOrEventsFromInst ( instrument );

	eventItor = oneInstOrEvents.begin ( );
	for ( ; eventItor != oneInstOrEvents.end ( ); ++eventItor ) {
	    unsigned int event = *eventItor;
	    perSlotEventsSourcesAndSyncModeMap[ instrument ][ event ] = isSynchronous;
	}

    }
}

/*------------------------------------------------------------------------------
 * This routine sets the mode of the output of the logical event combinatorial
 *       logic as synchronous or asynchronous 
 */
void
BPMSpiInterfaceImp::setLogicalBlockSynchronousState ( unsigned int              module,
						      const EventsSyncModeMap& logicalEventsSyncMode )
{
    EventsSyncModeMap::const_iterator mapItor = 
	logicalEventsSyncMode.begin ( );

    for ( ; mapItor != logicalEventsSyncMode.end ( ); ++mapItor ) {

	unsigned int logicalEvent = mapItor->first;
	bool         synchronous = mapItor->second;

	unsigned int adrs = 
	  logicalEventEnableAdrs ( eAndLogic, logicalEvent, 
				   c_logicalBlockOutSyncModeSlctOffset );

	unsigned int hwBit = 
	    synchronous ? c_logicalBlockOutSynchronous : c_logicalBlockOutAsynchronous;

	writeReg ( module, adrs, 
		   c_logicalBlockOutSyncModeSelectWriteEn | hwBit );
    }
}

/*------------------------------------------------------------------------------
 * This routine sets the mode of the events going into the BPM and out of the
 *      instruments. It sets it as synchronous or asynchronous 
 */
void
BPMSpiInterfaceImp::setEventsComingIntoBpmSynchronousState ( unsigned int              module,
							     unsigned int              instrument,
							     const EventsSyncModeMap& inputToBpmEventSyncStateMap )
{
    EventsSyncModeMap::const_iterator mapItor = inputToBpmEventSyncStateMap.begin ( );

    for ( ; mapItor != inputToBpmEventSyncStateMap.end ( ); ++mapItor ) {
	unsigned int inputToBpmEvent = mapItor->first;
	bool         synchronous   = mapItor->second;

	unsigned int hwBit = synchronous ? 
	  c_eventsIntoBpmSynchronous : c_eventsIntoBpmAsynchronous ;

	unsigned int adrs = instrumentsInEventRoutingAdrs ( module, instrument, inputToBpmEvent );

	writeReg ( module, adrs, c_eventIntoBpmSyncModeSelectWriteEn | hwBit );

    }
}

/*------------------------------------------------------------------------------
 * This routine sets the mode of the event going out of the BPM and to the
 *      instruments. It sets it as synchronous or asynchronous 
 */
void
BPMSpiInterfaceImp::setEventsGoingOutOfBpmSynchronousState ( unsigned int              module,
							     unsigned int              instrument,
							     const EventsSyncModeMap& eventOutToSyncStateMap )
{
    EventsSyncModeMap::const_iterator mapItor = 
      eventOutToSyncStateMap.begin ( );

    for ( ; mapItor != eventOutToSyncStateMap.end ( ); ++mapItor ) {

	unsigned int  outputFromBpmEvent = mapItor->first;
	bool synchronous        = mapItor->second;

	unsigned int hwBit = synchronous ? 
	  c_eventsOutOfBpmSynchronous : c_eventsOutOfBpmAsynchronous ;

	unsigned int adrs = instrumentsInEventRoutingAdrs ( module, instrument, outputFromBpmEvent );

	writeReg ( module, adrs, c_eventOutOfBpmSyncModeSelectWriteEn | hwBit );
    }
}

/*
 * This routine makes the new back plane look like the old back plane
 */
void
BPMSpiInterfaceImp::makeCompatableToOldBackPlane ( unsigned int               module,
						   std::vector<unsigned int>& slotsUsed,
						   int                        numberOfTriggers)
{
    clearAllEventsSetup (  module );

    vector<unsigned int> eventsVec;
    if ( -1 == numberOfTriggers ) {
	getTheNonSerialEventNumbers ( eventsVec );
    } else {
	assert ( numberOfTriggers <= 10 );
	for ( int i = 0 ; i < numberOfTriggers; ++i ) {
	    eventsVec.push_back ( i );
	}
    }

    // setup the events to look like the old triggers.
    // events 0 - 7 correspond to the old triggers 0 - 7
    for ( unsigned int logicalEvent = 0 ; logicalEvent < eventsVec.size ( ); ++logicalEvent ) {

	unsigned int eventNumber = eventsVec[ logicalEvent ];

	BpmLogicalEvent bpmLogicalEvent ( logicalEvent, true );

	std::vector<unsigned int>::iterator instItor = slotsUsed.begin ( );
	for ( ; instItor != slotsUsed.end ( ); ++instItor ) {
	    bpmLogicalEvent.addOrEventFromInst ( *instItor, eventNumber );
	}

	setLogicalEvent ( module, bpmLogicalEvent );
    }

    // connect the proper logical events to the output events
    // input event 0 is connected to logical event 0
    // input event 1 is connected to logical event 1 etc

    OneInstEventRouting oneInstEventRouting ( 0, 0 );

    EventsSyncModeMap eventsSyncModeMap;

    unsigned int logicalEvent = 0;
    vector<unsigned int>::iterator evtItor = eventsVec.begin ( );
    for (  ; evtItor != eventsVec.end ( )  ; ++evtItor, ++logicalEvent ) {

	eventsSyncModeMap [ *evtItor ] = ( *evtItor != PfailEvent );

	oneInstEventRouting.addEvent ( *evtItor, c_LogicalEventSrcInstrument,
       			       logicalEvent );
    }

    std::vector<unsigned int>::iterator instItor = slotsUsed.begin ( );
    for ( ; instItor != slotsUsed.end ( ); ++instItor ) {
	oneInstEventRouting.setInstrumentNumber( module, *instItor );
	routeOneInstrumentsEvents ( module, *instItor, oneInstEventRouting );

	setOneInstrumentsEventsSynchronusMode ( module, *instItor,
						eventsSyncModeMap );
    }
}

			     
/*
 * This routine
 */
void 
BPMSpiInterfaceImp::displayEventsSetup ( std::stringstream& strStrm,
					 unsigned int       module )
{
    displayLogicalTableSetup ( strStrm, module );
    displayInputEventsSetup ( strStrm, module );
}

/*
 * This routine
 */
void 
BPMSpiInterfaceImp::displayLogicalTableSetup ( std::stringstream& strStrm,
					       unsigned int       module )
{

    strStrm << setw ( 29 ) << " ";
    for ( int slot = 0 ; slot < 10; ++slot ) {
	strStrm << setw ( 5 ) << "slot" << setw ( 2 ) << slot << " ";
    }
    strStrm << setw ( 5 ) << "THMB" ;
    strStrm << endl << setw ( 29 ) << " ";
    for ( int slot = 0 ; slot < 11; ++slot ) {
	strStrm << setw ( 8 ) << "events ";
    }
    strStrm << endl ;

    for ( unsigned int eventNumber = 0 ; eventNumber < c_NumberOfLogicalEvents ; ++eventNumber ) {
	std::vector<unsigned int> eventEnables;
	getAlogicalEventsOrSources ( module, eventNumber, eventEnables);
	strStrm << setw ( 15 ) << "Logical Event" 
		<< setw ( 3 ) << eventNumber 
		<< setw ( 8 ) << " :- or  " ;
	for ( size_t i = 0 ; i < eventEnables.size ( ); ++i ) {
	    strStrm << std::showbase << std::hex 
		    << std::setw ( 8 ) << eventEnables[ i ] 
		    << std::dec << std::noshowbase ;
	}
	strStrm << endl;

	getAlogicalEventsAndSources ( module, eventNumber, eventEnables);
	strStrm  << setw ( 18 ) << " " 
		 << setw ( 8 ) << " :- and " ;
	for ( size_t i = 0 ; i < eventEnables.size ( ); ++i ) {
	    strStrm << std::showbase << std::hex 
		    << std::setw ( 8 ) << eventEnables[ i ] 
		    << std::dec << std::noshowbase ;
	}
	strStrm << std::endl;
    }

    strStrm << endl;
}

/*
 * This routine
 */
void 
BPMSpiInterfaceImp::displayInputEventsSetup ( std::stringstream& strStrm,
					      unsigned int       module )
{
    strStrm << "The input mux setting for the events on each instrument" << endl
	    << "Instrument ";

    for ( unsigned int event = 0 ; event < 11; ++event ) {
	strStrm << setw ( 7 ) << event;
    }

    strStrm << endl;

    for ( unsigned int slotNum = 0 ; slotNum < 11; ++slotNum ) {

	if ( slotNum < 10 ) 
	    strStrm << setw( 5 ) << " " << setw ( 2) << slotNum 
		    << setw ( 5 ) << " ";
	else 
	    strStrm << setw( 7 ) << "THMB" << setw ( 5 ) << " ";

	vector<unsigned int> oneInstEventsMuxSetting;
	getAnInstrumentsRoutingMuxSetting ( module, slotNum, 
					    oneInstEventsMuxSetting ); 

	vector<unsigned int>::const_iterator 
	    muxItor = oneInstEventsMuxSetting.begin ( );

	for ( ; muxItor != oneInstEventsMuxSetting.end ( ); ++muxItor ) {
	    strStrm << showbase << setw( 7 ) << hex << *muxItor
		    << dec << noshowbase;
	}

	strStrm << endl;
    }
}

/*
 * This routine reads a register and returns the value 
 * in the argument data.
 */
void 
BPMSpiInterfaceImp::readReg ( unsigned int  module,
			      unsigned int  address,
			      unsigned int& data,
			      double        time )
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );

    unsigned int spiAdrs;

    if ( 0 == m_module || isThmbPresent() ) {
	    spiAdrs = s_moduleSpiStartAdrs[ module ] + address;
    } else {
	    spiAdrs = s_moduleSpiStartAdrs[ 0 ] + address;
    }

    data = reg.read(spiAdrs) & 0xFFFF;

    // if time is 0, no wait
    if (time > 0) {
        CSCUtilImpl::DMD_wait( time * 1.0e-6 );
    } else if (time < 0){
        CSCUtilImpl::DMD_wait( defaultDelay * 1.0e-6);
    }
}


/*
 * This routine
 */
void
BPMSpiInterfaceImp::setPageRegister ( unsigned int module,
				      unsigned int pageNumber )
{
    assert ( pageNumber >= 0 && pageNumber <= 1 );
    writeReg ( module, c_BpmPageAdrs, pageNumber );
}


/*
 *  This routine is used to set register BPM_FAN_CTRL
 */
void
BPMSpiInterfaceImp::setFanCtrlRegister ( unsigned int module,
				         unsigned int fan_speed )
{

    fan_speed = fan_speed | c_FAN_CTRL_WRT_ENABLE;
    writeReg ( module, c_BpmSyncAdrs, c_BPM_SYNC_FAN_RATE);
    writeReg ( module, c_BpmFanCtrlAdrs, fan_speed );
    writeReg ( module, c_BpmSyncAdrs, 0);
}

/*
 *  This routine is used to set register BPM_FAN_CTRL
 */
void
BPMSpiInterfaceImp::getFanCtrlRegister ( unsigned int module,
				         unsigned int &fan_speed )
{

    readReg ( module, c_BpmFanCtrlAdrs, fan_speed );
}

/*
 * This routine is used to read register BPM_FAN_RATE
 */
void
BPMSpiInterfaceImp::getFanRateRegister ( unsigned int module,
				         unsigned int &fan_speed )
{
    readReg ( module, c_BpmFanRateAdrs, fan_speed );
}

/*
 * This routine is used to set register BPM_JTAG_CSR
 */

/*
 * This routine writes the given data to the given register.
 */
void BPMSpiInterfaceImp::writeReg( unsigned int module,
				   unsigned int address,
				   unsigned int data,
				   double       time )
{
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( m_dmdBus );

    unsigned int spiAdrs;
    
    // module 0 can tall to all bpms in the back plane.
    // in the d10 by 2 system there are 2 modules and
    // each module talks to its bpm as if it was module 0
    if ( 0 == m_module || isThmbPresent() ) 
    {
        spiAdrs = s_moduleSpiStartAdrs[ module ] + address;
        if(module <= CSC::Services::Dibu::c_BpmThmbModuleNumber)
        {
            if(address == c_BpmPageAdrs)
                m_bmpSpiCache[module].setActivePage(data);
            else
                m_bmpSpiCache[module].writeToCache(m_regCacheEnabled, address, data);
            if(m_regCacheEnabled)           // if cache enabled don't write the register right now we do this later
                return;
        }
    } 
    else {
        spiAdrs = s_moduleSpiStartAdrs[ 0 ] + address;
    }

    //printf("BPMSpiInterfaceImp::writeReg %lx %lx\n", spiAdrs, data);

    reg.write(spiAdrs, data);

    // if time is 0, no wait
    if (time > 0) {
        CSCUtilImpl::DMD_wait( time * 1.0e-6);   
    } else if (time < 0){
        CSCUtilImpl::DMD_wait(defaultDelay * 1.0e-6);   
    }
}



//------------------------------------------------------------------------------
//
BpmLogicalEvent::BpmLogicalEvent ( unsigned int logicalEventNumber,
				   bool isSynchronous )
{
    m_logicalEventNumber = logicalEventNumber;
    m_synchronous        = isSynchronous;
}

BpmLogicalEvent::~BpmLogicalEvent ( )
{
    std::map<unsigned int, EventList*>::iterator itor = m_andInstrumentEvents.begin ( );
    for ( ; itor != m_andInstrumentEvents.end ( ); ++itor ) {
	delete itor->second;
        itor->second = 0;
    }

    itor = m_orInstrumentEvents.begin ( );
    for ( ; itor != m_orInstrumentEvents.end ( ); ++itor ) {
	delete itor->second;
        itor->second = 0;
    }
}

/*
 * This routine
 */
void
BpmLogicalEvent::displayAnEventList ( const EventList* eventList ) const
{
    EventList::const_iterator eventItor   = eventList->begin ( );
    EventList::const_iterator eventItorEnd = eventList->end ( );

    for ( ; eventItor < eventItorEnd; ++eventItor ) {
	std::cout << std::showbase << std::hex << std::setw ( 8 ) << *eventItor
		  << std::noshowbase << std::dec;
    }
    std::cout << std::endl;
}

/*
 * This routine
 */
void
BpmLogicalEvent::display ( ) const
{
    std::cout << "Event " << m_logicalEventNumber << std::endl;

    std::cout << "\t and events " << m_logicalEventNumber << std::endl << '\t';

    std::map<unsigned int, EventList*>::const_iterator itor = m_andInstrumentEvents.begin ( );

    for ( ; itor != m_andInstrumentEvents.end ( ); ++itor ) {
	std::cout << " Instrumet " << itor->first << std::endl << '\t' ;
	displayAnEventList ( itor->second );
    }

    std::cout << "\t or events " << m_logicalEventNumber << std::endl << '\t';

    itor = m_orInstrumentEvents.begin ( );
    for ( ; itor != m_orInstrumentEvents.end ( ); ++itor ) {
	std::cout << " Instrumet " << itor->first << std::endl << '\t' ;
	displayAnEventList ( itor->second );
    }
}

/*
 * This routine
 */
bool
BpmLogicalEvent::isValidInstrumentEvent ( unsigned int instrumentNum, 
					  unsigned int eventNum )
{
    if (! ( eventNum >= 0 && instrumentNum >= 0 
	     && ( ( instrumentNum < 10 && eventNum <= 9 ) || 
		  ( instrumentNum == c_thmbInstrumentNumber && 
		    eventNum < c_NumberOfThmbEvents ) ) ) ) {
	cout << " isValidInstrumentEvent " << instrumentNum << " " << eventNum << endl;
	assert ( 0 );

	return false;
    }

    return true;
}

/*
 * This routine
 */
void 
BpmLogicalEvent::addAndEventFromInst ( unsigned int instrumentNum, 
				       unsigned int eventNum )
{
    assert ( isValidInstrumentEvent ( instrumentNum, eventNum ) );

    EventList& andEvents = 
      const_cast<EventList&>(getAndEventsFromInst ( instrumentNum ));

    andEvents.push_back( eventNum );
}

/*
 * This routine
 */
const EventList& 
BpmLogicalEvent::getAndEventsFromInst ( unsigned int instrumentNum )
{
    if ( m_andInstrumentEvents.find ( instrumentNum ) 
	 == m_andInstrumentEvents.end ( ) ) {
	m_andInstrumentEvents[ instrumentNum ] = new EventList ( );
    }

    return *m_andInstrumentEvents[ instrumentNum ];
}

/*
 * This routine
 */
void 
BpmLogicalEvent::addOrEventFromInst ( unsigned int instrumentNum,
				      unsigned int eventNum )
{
    assert ( isValidInstrumentEvent ( instrumentNum, eventNum ) );

    EventList& orEvents = 
      const_cast<EventList&>(getOrEventsFromInst ( instrumentNum ) );

    orEvents.push_back( eventNum );
}

/*
 * This routine
 */
const EventList& 
BpmLogicalEvent::getOrEventsFromInst ( unsigned int instrumentNum )
{
    if ( m_orInstrumentEvents.find ( instrumentNum ) 
	 == m_orInstrumentEvents.end ( ) ) {
	m_orInstrumentEvents[ instrumentNum ] = new EventList ( );
    }

    return *m_orInstrumentEvents[ instrumentNum ];
}

/*
 * This routine
 */
OneInstEventRouting::OneInstEventRouting ( unsigned int module,
					   unsigned int instrumentNumber ) 
{
    m_module           = module;
    m_instrumentNumber = instrumentNumber;
}

/*
 * This routine
 */
void
OneInstEventRouting::setInstrumentNumber ( unsigned int module,
					   unsigned int instrumentNumber )
{
    m_module           = module;
    m_instrumentNumber = instrumentNumber;
}

/*
 * This routine
 */

/*
 * This routine
 */
void 
OneInstEventRouting::addEvent ( unsigned int targetEvent,
				unsigned int sourceInst, 
				unsigned int sourceEvent )
{
    OneEventRouting oneEventRouting ( targetEvent, sourceInst, sourceEvent );
    m_eventRoutings.push_back ( oneEventRouting );
}

/*
 * This routine
 */
unsigned int 
OneInstEventRouting::numberOfRouting ( ) const
{
    return m_eventRoutings.size ( );
}

/*
 * This routine
 */
unsigned int
OneInstEventRouting::targetEvent ( unsigned int eventRoutNumber ) const
{
    assert ( eventRoutNumber < m_eventRoutings.size ( ) );

    const OneEventRouting& oneEventRouting = m_eventRoutings[ eventRoutNumber ];

    return  oneEventRouting.targetEvent ( );
}

/*
 * This routine
 */
unsigned int
OneInstEventRouting::sourceInst ( unsigned int eventRoutNumber ) const
{
    assert ( eventRoutNumber < m_eventRoutings.size ( ) );

    const OneEventRouting& oneEventRouting = m_eventRoutings[ eventRoutNumber ];

    return oneEventRouting.sourceInst ( );
}

/*
 * This routine
 */
unsigned int
OneInstEventRouting::sourceEvent ( unsigned int eventRoutNumber ) const
{
    assert (eventRoutNumber < m_eventRoutings.size ( ) );

    const OneEventRouting& oneEventRouting = m_eventRoutings[ eventRoutNumber ];

    return oneEventRouting.sourceEvent ( );
}



/*
 * This routine
 */
OneEventRouting::OneEventRouting ( unsigned int targetEvent,
				   unsigned int sourceInst, 
				   unsigned int sourceEvent )
{
    m_targetEvent = targetEvent;
    m_sourceInst  = sourceInst;
    m_sourceEvent = sourceEvent;
}
