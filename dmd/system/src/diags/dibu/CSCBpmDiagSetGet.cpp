//
//*******************************************************************
//
//	CSCBpmDiagSetGet.cpp
//
//-------------------------------------------------------------------
//
// Copyright (C) 2006 Credence Systems Corporation
//
//-------------------------------------------------------------------
//
#include <iostream>
#include <algorithm>
#include <functional>
#include <iomanip>
#include <vector>

//------------------------------------------------------------------------------
//


#include "DiagCommonValues.h"
#include "CSCBpmDiagSetGet.h"

#include "testerbus/manager/TesterBusIf.h"

//------------------------------------------------------------------------------
//
using namespace LTXC;
using namespace std;
using namespace CSC::Services::Dibu;
using namespace CSC::Diag::Dibu;
using namespace LTXC;

//------------------------------------------------------------------------------
// static functions

/*------------------------------------------------------------------------------
 *
 *
 */
bool
CSCBpmDiagSetGet::isBackPlaneStarBackPlane ( )
{
    return DIBUCardImp::bpTriggerLinesAreStar ( );
}

/*------------------------------------------------------------------------------
 *
 *
 */
bool
CSCBpmDiagSetGet::isThmbPresent ( )
{
    return DIBUCardImp::isThmbPresent ( );
}


//------------------------------------------------------------------------------
// memmber functions

/*------------------------------------------------------------------------------
 *
 *
 */
CSCBpmDiagSetGet::CSCBpmDiagSetGet(unsigned int slot)
    : m_dibuCardImp ( 0 ),
      m_slot ( slot ),
      m_bpmI2cInterface ( 0 ),
      m_bpmSpiInterface ( 0 )
{
    CSCMessageDriverInterface* msgIF = CSCMessageDriverInterface::getInstance();

    bool starTrigger= isBackPlaneStarBackPlane();
	  Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
	  int dibuModule;
	  translator.systemSlot2physicalCageSlot(m_slot, dibuModule);
	  int dibuSlot(translator.physicalCageSlot2systemSlot(dibuModule, 9));

    Core::InstrumentInfo const *instInfo = msgIF->getInstInfoObj(dibuSlot);

    m_dibuCardImp = new DIBUCardImp(instInfo, dibuSlot, "");

    m_bpmInterface                   = m_dibuCardImp->getBpmInterface ( );

    if ( starTrigger ) {
	m_bpmSpiInterface = static_cast<CSC::Services::BPMSpiInterfaceImp*>(m_bpmInterface);
    } else {
	m_bpmI2cInterface = static_cast<BPMI2cInterfaceImp*>(m_bpmInterface);
    }
}

/*------------------------------------------------------------------------------
 *
 *
 */
CSCBpmDiagSetGet::~CSCBpmDiagSetGet( )
{
    delete m_dibuCardImp;
}


/*------------------------------------------------------------------------------
 *
 *
 */
bool
CSCBpmDiagSetGet::setAlogicalEnventsAndSources( unsigned int module,
						unsigned int targetLogicalEvent,
						unsigned int srcInstrument,
						unsigned int oneIstrumentsEventEnables )
{

    if ( 0 == m_bpmSpiInterface ) return false;

    if ( targetLogicalEvent < 0 || targetLogicalEvent > 15 ) return false;

    CSC::Services::EventList  eventsFromAnInstrument;

    for ( unsigned int i = 0 ; i < 10; ++i ) {
	if ( (oneIstrumentsEventEnables & ( ( 1 << i ) )) != 0 ) {
	    eventsFromAnInstrument.push_back ( i );
	}
    }

    m_bpmSpiInterface->addAndEventsFromAnInstToAlogicalEvent ( module,
							       targetLogicalEvent,
							       srcInstrument,
							       eventsFromAnInstrument);

    return true;
}

/*------------------------------------------------------------------------------
 *
 *
 */
bool
CSCBpmDiagSetGet::getAlogicalEnventsAndSources( unsigned int module,
						unsigned int  logicalEventNumber,
						unsigned int  srcInstrument,
						unsigned int& oneIstrumentsEventEnables)
{
    if ( 0 == m_bpmSpiInterface ) return false;

    if ( logicalEventNumber < 0 || logicalEventNumber > 15 ) return false;

    std::vector<unsigned int> eventEnables;

    m_bpmSpiInterface->getAlogicalEventsAndSources ( module, logicalEventNumber, eventEnables);

    assert ( srcInstrument >=0 && srcInstrument <= 10 );
    assert ( eventEnables.size ( ) > srcInstrument );

     oneIstrumentsEventEnables = eventEnables[ srcInstrument ] & 0xFFF;

    return true;
}

/*------------------------------------------------------------------------------
 *
 *
 */
bool
CSCBpmDiagSetGet::setAlogicalEnventsOrSources( unsigned int module,
					       unsigned int targetLogicalEvent,
					       unsigned int srcInstrument,
					       unsigned int oneIstrumentsEventEnables )
{
    if ( 0 == m_bpmSpiInterface ) return false;

    if ( targetLogicalEvent < 0 || targetLogicalEvent > 15 ) return false;

    CSC::Services::EventList  eventsFromAnInstrument;

    unsigned int maxEvents = srcInstrument == CSC::Services::c_thmbInstrumentNumber ? 15 : 10;

    for ( unsigned int i = 0 ; i < maxEvents; ++i ) {
	if ( (oneIstrumentsEventEnables & ( ( 1 << i ) )) != 0 ) {
	    eventsFromAnInstrument.push_back ( i );
	}
    }

    m_bpmSpiInterface->addOrEventsFromAnInstToAlgicalEvent ( module,
							     targetLogicalEvent,
							     srcInstrument,
							     eventsFromAnInstrument);

    return true;
}

/*------------------------------------------------------------------------------
 *
 *
 */
bool
CSCBpmDiagSetGet::getAlogicalEnventsOrSources( unsigned int  module,
					       unsigned int  logicalEventNumber,
					       unsigned int  srcInstrument,
					       unsigned int& oneIstrumentsEventEnables)
{
    if ( 0 == m_bpmSpiInterface ) return false;

    if ( logicalEventNumber < 0 || logicalEventNumber > 15 ) return false;

    std::vector<unsigned int> eventEnables;

    m_bpmSpiInterface->getAlogicalEventsOrSources ( module, logicalEventNumber, eventEnables);

    assert ( srcInstrument >=0 && srcInstrument <= 10 );
    assert ( eventEnables.size ( ) > srcInstrument );

    unsigned int mask = srcInstrument == CSC::Services::c_thmbInstrumentNumber ? 0x7FFF : 0x3FF;

    oneIstrumentsEventEnables = eventEnables[ srcInstrument ] & mask;

    return true;
}



/*------------------------------------------------------------------------------
 *
 *
 */
bool
CSCBpmDiagSetGet::setOneEventsRouting( unsigned int  module,
				       unsigned int  targetInst,
				       unsigned int  targetEvent,
				       unsigned int  sourceInst,
				       unsigned int  sourceEvent )
{

    if ( 0 == m_bpmSpiInterface ) return false;

    if ( targetEvent < 0 || targetEvent > 15 ) return false;

    m_bpmSpiInterface->routeOneEvent ( module,
				       sourceInst,
				       sourceEvent,
				       targetInst,
				       targetEvent );

    return true;
}

/*------------------------------------------------------------------------------
 *
 *
 */
bool
CSCBpmDiagSetGet::getOneEventsRouting( unsigned int   module,
				       unsigned int   targetInst,
				       unsigned int   targetEvent,
				       unsigned int&  sourceInst,
				       unsigned int&  sourceEvent )
{

    if ( 0 == m_bpmSpiInterface ) return false;


    m_bpmSpiInterface->getOneEventsSource ( module,
					    targetInst,
					    targetEvent,
					    sourceInst,
					    sourceEvent);

     return true;
}


/*------------------------------------------------------------------------------
 *
 *
 */
bool
CSCBpmDiagSetGet::setOneEventsDelay( unsigned int   module,
				     unsigned int   instrumet,
				     unsigned int   event,
				     unsigned int   delayCount )
{
    if ( 0 == m_bpmSpiInterface ) return false;


    m_bpmSpiInterface->setEventsOutDelay ( module, instrumet, event, delayCount );

    return true;
}

/*------------------------------------------------------------------------------
 *
 *
 */
bool
CSCBpmDiagSetGet::getOneEventsDelay( unsigned int   module,
				     unsigned int   instrumet,
				     unsigned int   event,
				     unsigned int&  delayCount )
{
    if ( 0 == m_bpmSpiInterface ) return false;


    m_bpmSpiInterface->getEventsOutDelay ( module, instrumet, event, delayCount );

    return true;
}

/*------------------------------------------------------------------------------
 *
 * Set the sync mode of the event going to the instrument
 */
bool
CSCBpmDiagSetGet::setSyncModeOfAnEventGoingToAnInstruemnt( unsigned int   module,
							   unsigned int   instrumet,
							   unsigned int   event,
							   bool           synchronous )
{
    if ( 0 == m_bpmSpiInterface ) return false;



    return true;
}

/*------------------------------------------------------------------------------
 *
 *
 */
bool
CSCBpmDiagSetGet::getSyncModeOfAnEventGoingToAnInstruemnt( unsigned int   module,
							   unsigned int   instrumet,
							   unsigned int   event,
							   bool&          delayCount )
{
    if ( 0 == m_bpmSpiInterface ) return false;



    return true;
}

