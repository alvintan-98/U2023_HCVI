#include <iostream>
#include <stdlib.h>

#include <vector>
#include <utility>
#include <stdint.h> // uint64_t
#include <limits.h> 


#include "CardImpCreator.h"
#include <set>
#include <map>
#include "DibuTriggerRouter.h"
#include "CSCDibuDiagVerify.h"
#include <string>
#include "testerbus/manager/TesterBusIf.h"

using namespace LTXC;
using namespace std;
using namespace CSC::Services;
using namespace CSC::Services::Dibu;
using namespace CSC::Services::THMB;
using namespace CSC::Diag::Dibu;
using namespace CSC::DMD;
using LTXC::Cosmos::MicroSecDelay;

#define	EVENT_CROSS_CHECK_WITHIN_MODULE	1

namespace CSC {
    namespace Diag {
	namespace Dibu {
	    const char* powerSupplyNames [ ] = { "DIBU Power Supply Positive  5V",
					   "DIBU Power Supply Negative  5V",
					   "DIBU Power Supply Rrelay    5V",
					   "DIBU Power Supply Positive 12V",
					   "DIBU Power Supply Positive 24V",
	    };
	}
    }
}

/**************************************************************
 *
 *
 */
CSCDibuDiagVerify::CSCDibuDiagVerify(int slot, CTaskBase *dcInterface)
    : CSCDibuDiagBaseClass( dcInterface )
{
    Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
    translator.systemSlot2physicalCageSlot(slot, m_currentModule);
    init(slot);

    m_dcInterface  = dcInterface;

    m_displayEventsSetup =  getenv("BPM_DISPLAY_EVENTS") ? true : false;

    m_testsToRun =  testUtilPowerSupply | testBPPowerSupply |
	testCalRelay | testUserPowerSupply | testCbits | testTriggering ;

    m_numberOfTriggers = m_DIBUCardImp->maxTriggerNumber ( ) + 1;

    m_DIBUCardImp->getTheNonSerialEventNumbers ( m_events );

    getListOfDibuCards ( );
}


CSCDibuDiagVerify::~CSCDibuDiagVerify()
{
    std::vector<DIBUCardImp*>::iterator itor = m_listOfDibuCardImp.begin ( );
    for ( ; itor != m_listOfDibuCardImp.end ( ) ; ++itor ) {
	DIBUCardImp* dibuCardImp = *itor;
	delete dibuCardImp;
    }

    m_listOfDibuCardImp.clear ( );
}

/**************************************************************
 *
 *
 */
void
CSCDibuDiagVerify::getListOfDibuCards ( )
{
    DIBUCardImp *dibuCardImp = CardImpCreator::getNewDibuCard(m_currentSlot);
    if ( 0 != dibuCardImp ) {
	dibuCardImp->init ( );
	m_listOfDibuCardImp.push_back ( dibuCardImp );
    }

#if (EVENT_CROSS_CHECK_WITHIN_MODULE)
    //**********************************************************************
    //* Search DIBU cards from the current bucket.
    //* This list is used to test the connectivity of event lines among
    //* the instruments within the bucket.
    //**********************************************************************
    Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
    CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
    CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(pTHConfig->getConfigTable());
    for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
        CSCTHConfigMap::SlotConfigMap const &entry(itr->second);
        int module;
        translator.systemSlot2physicalCageSlot(entry.get_m_slot(), module);
        if (entry.get_m_instrumentType() == csc::keInstrumentType_DIBU &&
            module == m_currentModule) {
            dibuCardImp = CardImpCreator::getNewDibuCard(entry.get_m_slot());
            dibuCardImp->init();
            m_listOfDibuCardImp.push_back(dibuCardImp);
        }
    }
#endif // EVENT_CROSS_CHECK_WITHIN_MODULE
}

/**************************************************************
 *
 *
 */
bool
CSCDibuDiagVerify::canRunTriggerTest ( unsigned int slot )
{
    return true;
}


/**************************************************************
 *
 *
 */
static bool sendEndl = true;
void CSCDibuDiagVerify::reportTestStatus ( const std::string& testName,
					   bool oneTestPassed,
					   bool& overAllTestPassed )
{
    m_strStrm << "  " << testName << (oneTestPassed ? " pass" : " fail");
    if ( sendEndl ) m_strStrm << endl;

    if ( false == oneTestPassed ) overAllTestPassed = false;

    m_diagDisplayUtil->logOutPut ( m_strStrm, oneTestPassed ? keDCLOG_PASS : keDCLOG_FAIL );

    reportAtestResult ( oneTestPassed );
}

/**************************************************************
 *
 *
 */
void CSCDibuDiagVerify::verifyCalRelay ( bool& overAllTestPassed )
{
//  m_diagDisplayUtil->traceMsg ( "\nVerify Cal Relay \n",
//				   diagTRACE_VERBOSE );

    //bool oneTestPassed = true;


//  m_diagDisplayUtil->traceMsg ( "  Connect Cal Bus \n", diagTRACE_VERBOSE );

    csc::SignalID sigId = signalIdFor ( DIBU_FIRST_CAL_BUS );
    m_DIBUType->connect ( sigId );

    CSCConnectStatus connectStat = m_DIBUType->getConnectStatus ( sigId );
//  m_strStrm << "    Cal Bus Relay is"
//	      << ( connectStat == CONNECT ? "" : " Dis")
//	      << "Connected " << endl;
//  m_diagDisplayUtil->traceMsg ( m_strStrm, diagTRACE_VERBOSE );

    //oneTestPassed = connectStat == CONNECT;

	m_dcInterface->m_dlog->DLog(0, m_currentSlot, 0, connectStat, 1, 1, 1,
							DLOG_SCALE_NONE, DLOG_UNIT_INT, "Connect Cal Bus", 0);

//  m_diagDisplayUtil->traceMsg ( "  Disconnect Cal Bus \n", diagTRACE_VERBOSE );

    m_DIBUType->disconnect ( sigId );

    connectStat = m_DIBUType->getConnectStatus ( sigId );
//  m_strStrm << "    Cal Bus Relay is"
//	      << ( connectStat == DISCONNECT ? " Dis" : "")
//	      << "Connected " << endl;
//  m_diagDisplayUtil->traceMsg ( m_strStrm, diagTRACE_VERBOSE );

    //if ( connectStat != DISCONNECT ) oneTestPassed = false;

	m_dcInterface->m_dlog->DLog(10, m_currentSlot, 0, connectStat, 0, 0, 0,
							DLOG_SCALE_NONE, DLOG_UNIT_INT, "Disconnect Cal Bus", 0);

//  reportTestStatus ( "Cal Relay ", oneTestPassed,
//		       overAllTestPassed );
}

/**************************************************************
 *
 *
 */
void CSCDibuDiagVerify::verifyBackPlanePowerSupplies ( bool& overAllTestPassed )
{
    m_diagDisplayUtil->traceMsg ( "\nVerify Back Plane Power Supplies \n",
				   diagTRACE_VERBOSE );


    bool oneTestPassed = true;

    m_diagDisplayUtil->traceMsg ( "\t Close Back Plane Power Relay  \n", diagTRACE_VERBOSE );

    m_DIBUCardImp->closeBackPlanePwrRly ( );

    m_DIBUCardImp->openBackPlanePwrRly ( );

    reportTestStatus ( "Back Plane Power Supply ", oneTestPassed,
		       overAllTestPassed );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
unsigned int
CSCDibuDiagVerify::trigCmdStackBaseAdrs ( DIBUCardImp* dibu,
					  int          triggerNumber )
{
    // Note each trigger has 20 locations to store addresses
    // and the increment for an address is 4
    return 0x0800 + (triggerNumber * 0x20 * 4);
}

/**************************************************************
 *
 *
 */
unsigned int
CSCDibuDiagVerify::trigCmdStackDataBaseAdrs ( DIBUCardImp* dibu,
						 int          triggerNumber )
{
    unsigned int trigDataAdrs = (dibu->getBiVersion ( ) >= 0x10501)
	? 0x1000 : 0x0400;

    return trigDataAdrs + (triggerNumber * 0x20 * 4);
}

/**************************************************************
 *
 *
 */
static unsigned int g_ledCtrl[ ] = { 0x1, 0x4, 0x5, 0x2, 0x3, 0x7, 0x8,
				     0x9, 0xC, 0xD, 0xA, 0xB, 0xF, 0x0};
static unsigned int g_trgCmdTargetAddress = CSC::Services::Dibu::DibuLedArs;

/**************************************************************
 *
 * This routine setsup the trigger command and data stacks.
 * The command sets the register that controls the led lights on
 * the dibu board.
 * Each event/trigger will turn on a different set of leds.
 */
void
CSCDibuDiagVerify::setupTriggerCmds ( DIBUCardImp* dibu )
{
    unsigned int targetAdrs = g_trgCmdTargetAddress >> 2;

    assert ( (unsigned int)m_numberOfTriggers <=
	     ( sizeof ( g_ledCtrl ) / sizeof ( unsigned int ) ) );

    for ( unsigned int trigNumber = 0 ; trigNumber < m_numberOfTriggers; ++trigNumber ) {

	dibu->writeReg ( trigCmdStackBaseAdrs ( dibu, trigNumber ),
			 targetAdrs | 0x40000000 );

	dibu->writeReg ( trigCmdStackDataBaseAdrs( dibu, trigNumber ),
			 g_ledCtrl [ trigNumber ]);

    }

}

/**************************************************************
 *
 *
 */
void CSCDibuDiagVerify::verifyTriggerInterconnect (
   bool&        	overAllTestPassed,
   DIBUCardImp* 	sourceDibu,
   DIBUCardImp* 	destDibu
)
{
    setupTriggerCmds ( destDibu );

    bool sleep = (getenv( "DIBU_SLEEP" ) != 0 ) ? true : false;

    bool verbose = false;

    for ( unsigned int armNumber = 0 ; armNumber < m_numberOfTriggers;
	  ++armNumber ) {

#	if (0)
	std::stringstream strStrm;
	if ( sourceDibu != destDibu ) {
	    strStrm << "Trigger source dibu in slot " << sourceDibu->getSlot ( )
		    << " Trigger destination dibu in slot "
		    << destDibu->getSlot ( )
		    << endl << " ";
	}
	m_diagDisplayUtil->displaySubTitle ( strStrm.str( ) );
#	endif
	m_dcInterface->m_dlog->DLogTestMessage(1, "Listen on trigger %d", armNumber);

	for ( unsigned int triggerNumber = 0 ;
              triggerNumber < m_numberOfTriggers; ++triggerNumber ) {

		char buff[128];
	    bool oneTestPassed = true;

	    sourceDibu->connectDibuTrigger ( triggerNumber );

	    // clear the trigger target register
	    destDibu->writeReg ( g_trgCmdTargetAddress, 0 );

	    destDibu->armDibu ( armNumber, DibuArmOnAnyTrigger );

	    bool dibuArmed = destDibu->getDibuArmState ( armNumber );

	    if ( false == dibuArmed  ) {
			oneTestPassed = false;
			continue;
	    }

	    sourceDibu->sendDibuTrigger ( triggerNumber );

	    // wait until the command is executed
	    MicroSecDelay::wait ( 50 );

	    dibuArmed = destDibu->getDibuArmState ( armNumber );

	    if ( armNumber != triggerNumber ) {
			if ( false == dibuArmed )
			{
				oneTestPassed = false;
			}
	    } else {

			if ( true == dibuArmed )
			{
				oneTestPassed = false;
			}

			// make sure the trigger happened and the command
			// was executed.
			csc::UINT32 data;
			destDibu->readReg ( g_trgCmdTargetAddress, data );
			if ( data != g_ledCtrl [ triggerNumber ] )
			{
				oneTestPassed = false;
			}

			if ( sleep )
			{
				MicroSecDelay::wait ( 1000000 );
			}
	    }

	    destDibu->disarmDibu ( armNumber );
	    sourceDibu->disConnectDibuTrigger ( );

		snprintf(buff, 128, "Send trigger on line %d", triggerNumber);
		if (triggerNumber == armNumber)
		{
			m_dcInterface->m_dlog->DLog(50000 + armNumber * 20 + triggerNumber * 2, m_currentSlot, 0, oneTestPassed? 1:0,
							1, 1, 1, DLOG_SCALE_NONE, DLOG_UNIT_INT, buff, 0);
		}
		else
		{
			m_dcInterface->m_dlog->DLog(50000 + armNumber * 20 + triggerNumber * 2, m_currentSlot, 0, oneTestPassed? 0:1,
							0, 0, 0, DLOG_SCALE_NONE, DLOG_UNIT_INT, buff, 0);
		}
#		if (0)
	    std::stringstream oStream;
	    oStream <<  "   Send trigger on trigger line " << triggerNumber
		    << ( verbose ? " (destination instrument" : "" )
		    << ( verbose ? (dibuArmed ? " did not trigger) " : " did     trigger) " ) : "" );

	    reportTestStatus (   oStream.str( ), oneTestPassed,
				 overAllTestPassed );
#		endif
	}

    }

    // clear the trigger target register
    destDibu->writeReg ( g_trgCmdTargetAddress, 0 );
}

void
CSCDibuDiagVerify::displayEvent ( BPMSpiInterfaceImp* bpm ,
				  int                 slotNum )
{
    if ( false == m_displayEventsSetup ) return;

    std::stringstream strStrm;

    for ( int eventNumber = 0 ; eventNumber < 10 ; ++eventNumber ) {
	std::vector<unsigned int> eventEnables;
	bpm->getAlogicalEventsOrSources ( 0, eventNumber, eventEnables);
	strStrm << "Or  Event " << eventNumber << " :- \t" ;
	for ( size_t i = 0 ; i < eventEnables.size ( ); ++i ) {
	    strStrm << std::showbase << std::hex
		    << std::setw ( 8 ) << eventEnables[ i ]
		    << std::dec << std::noshowbase ;
	}
	strStrm << endl;
	m_diagDisplayUtil->traceMsg ( strStrm, diagTRACE_VERBOSE );

	bpm->getAlogicalEventsAndSources ( 0, eventNumber, eventEnables);
	strStrm  << "And Event " << eventNumber << " :- \t" ;
	for ( size_t i = 0 ; i < eventEnables.size ( ); ++i ) {
	    strStrm << std::showbase << std::hex
		    << std::setw ( 8 ) << eventEnables[ i ]
		    << std::dec << std::noshowbase ;
	}
	strStrm << std::endl;
	m_diagDisplayUtil->traceMsg ( strStrm, diagTRACE_VERBOSE );
    }

    strStrm << endl;
    m_diagDisplayUtil->traceMsg ( strStrm, diagTRACE_VERBOSE );

    strStrm << "The mux setting for instrument  " << slotNum << " : ";
    m_diagDisplayUtil->traceMsg ( strStrm, diagTRACE_VERBOSE );

    vector<unsigned int> oneInstEventsMuxSetting;
    bpm->getAnInstrumentsRoutingMuxSetting ( 0, slotNum, oneInstEventsMuxSetting );

    vector<unsigned int>::const_iterator muxItor = oneInstEventsMuxSetting.begin ( );
    for ( ; muxItor != oneInstEventsMuxSetting.end ( ); ++muxItor ) {
	strStrm << showbase << setw( 6 ) << hex << *muxItor << dec << noshowbase;
	m_diagDisplayUtil->traceMsg ( strStrm, diagTRACE_VERBOSE );
    }

    strStrm << endl << endl;
    m_diagDisplayUtil->traceMsg ( strStrm, diagTRACE_VERBOSE );
}

DIBUCardImp*
CSCDibuDiagVerify::getTriggerDestDibu (  unsigned int cardNumber )
{
    DIBUCardImp* dibuCardImp = 0;

    if ( cardNumber < m_listOfDibuCardImp.size ( )  ) {
	 dibuCardImp = m_listOfDibuCardImp[ cardNumber ] ;
    } else {
	dibuCardImp = m_DIBUCardImp;
    }

    return dibuCardImp;
}

BPMSpiInterfaceImp*
CSCDibuDiagVerify::bpmSpiInterface ( )
{
    BPMSpiInterfaceImp* bpmInterfce = 0;

    if ( m_slot9Dibu != 0 ) {

	bpmInterfce = m_slot9Dibu->getSpiInterfaceImp ( );
    }

    return bpmInterfce;
}

void
CSCDibuDiagVerify::clearAllEventsSetup ( )
{

    if ( BPMSpiInterfaceImp* bpm = bpmSpiInterface ( ) ) {
	bpm->clearAllEventsSetup( m_currentModule );
    }
}

void getArmRegValue ( std::stringstream& strStream,
		      DIBUCardImp*       destDibu,
		      const std::string& msg,
		      int                space,
		      unsigned int       mask = 0xFFF)
{
    strStream << setw( space ) << " " << msg;

    int numberOfEvents = destDibu->maxTriggerNumber ( ) + 1;

    csc::UINT32 data;
    for ( int armReg = 0 ; armReg < numberOfEvents ; ++armReg ) {
	if ( 0 == ( mask & ( 1 << armReg ) ) ) continue;
	destDibu->readReg( DibuBiTrigArmAdrs + ( armReg * 4 ), data );
	strStream << showbase << hex << setw( 5 ) << data;
    }
}

void getTriggerConnectValue ( std::stringstream& strStream,
			      DIBUCardImp* destDibu )
{
    csc::UINT32 data;
    destDibu->readReg( DibuBiTrigBackPlaneAdrs, data );
    strStream << showbase << "   Trig Reg 0x148"
	      << hex << setw ( 7 ) << data << " ";
}

/**************************************************************
 *
 *
 */

void
CSCDibuDiagVerify::verifytriggerInterconnect ( bool&        testPassed,
					       unsigned int dibuCardNumber )
{

    DIBUCardImp* destDdibu = getTriggerDestDibu ( dibuCardNumber );
    int destSlotNum = destDdibu->getSlot ( ) ;

    if ( destDdibu != m_DIBUCardImp ) {
		char buff[128];
		snprintf(buff, 128, "Verify triggering from slot %d to slot %d", m_currentSlot, destSlotNum);
 		// m_dcInterface->m_dlog->displaySubTitle(buff);
		m_diagDisplayUtil->displaySubTitle ( buff );
    }

    clearAllEventsSetup ( );

    //***********************************************************************
    //* If we only want to prove the trigger is actually driven by the
    //* software, we may not use the path through THMB. -- CWLEE
    //***********************************************************************
#   if (0)
    DibuTriggerRouter::routeOneInstTrigger(m_currentSlot, destSlotNum, isThmbPresent());
#   else
    DibuTriggerRouter::routeOneInstTrigger(m_currentSlot, destSlotNum, false);
#   endif

    verifyTriggerInterconnect ( testPassed, m_DIBUCardImp, destDdibu );

    if ( destDdibu->getSlot ( ) != m_DIBUCardImp->getSlot ( ) ) {

		std::stringstream strStrm;

		strStrm << "Verify triggering from slot (" << destSlotNum << ") to slot (" << m_currentSlot << ")";
		// m_diagDisplayUtil->displaySubTitle ( strStrm.str( ) );
		m_diagDisplayUtil->displaySubTitle ( strStrm.str() );

		if ( m_diagDisplayUtil->isTraceLevelSet ( diagTRACE_VERBOSE ) ) {
	    	m_diagDisplayUtil->displaySubTitle (  );
		}

		clearAllEventsSetup ( );

    	//***********************************************************************
    	//* If we only want to prove the trigger is actually driven by the
    	//* software, we may not use the path through THMB. -- CWLEE
    	//***********************************************************************
#       if (0)
        DibuTriggerRouter::routeOneInstTrigger(destSlotNum, m_currentSlot, isThmbPresent());
#       else
        DibuTriggerRouter::routeOneInstTrigger(destSlotNum, m_currentSlot, false);
#       endif

		verifyTriggerInterconnect ( testPassed, destDdibu, m_DIBUCardImp  );
    }

}

/**************************************************************
 *
 *
 */
void
CSCDibuDiagVerify::verifyOneEventOnOneTriggerToListen ( bool&               overAllTestPassed,
							DIBUCardImp*        sourceDibu,
							DIBUCardImp*        destDibu,
							BPMSpiInterfaceImp* bpm,
							int                 numberOfEvents,
							int                 logicalEvent ,
							int                 enabledTrigger,
							int                 triggerToListenOn )
{
    enum TriggerState { eStartingState,
			eArmed,
			eDisArmed,
			eTriggered };

    long int lastSrcTrg = numberOfEvents;
    char* p = getenv ( "SRC" );
    if ( p ) lastSrcTrg = strtol ( p, 0, 10 );

    bool verbose = false;

    for ( long int srcTrig = 0; srcTrig <  lastSrcTrg; ++srcTrig ) {

	bool mustTrigger = triggerToListenOn == logicalEvent && enabledTrigger == srcTrig;

	destDibu->armDibu ( triggerToListenOn, DibuArmOnAnyTrigger );

	bool dibuArmed = destDibu->getDibuArmState ( triggerToListenOn );

	stringstream armRegValue;
	stringstream afterTrigArmValue;

	TriggerState trigState = eStartingState;

	getArmRegValue ( armRegValue, destDibu, "Before trig arm reg ", 2 );

	if ( false == dibuArmed  ) {
	    trigState = eDisArmed;
	} else {

	    sourceDibu->sendDibuTrigger ( srcTrig );

	    getTriggerConnectValue ( armRegValue, destDibu ) ;

	    getArmRegValue ( afterTrigArmValue, destDibu,  "After  trig arm reg ", 28 );

	    dibuArmed = destDibu->getDibuArmState ( triggerToListenOn );

	    trigState = eTriggered;
	    if ( true == dibuArmed ) {
		trigState = eArmed;
		destDibu->disarmDibu ( triggerToListenOn );
	    }
	}

	static std::string badDisarm           = " (Disarmed Before Seeing Trigger         ) ";
	static std::string expectedArmedString = " (Expected to Stay Armed and Stayed Armed) ";
	static std::string expectedTrigger     = " (Triggered when expected to trigger     ) ";
	static std::string badTrigger          = " (Triggered when expected not to trigger ) ";
	static std::string badArmedString      = " (Expected to Trigger But Did not Trigger) ";

	int	data = 1;
	std::string msg;
	//bool oneTestPassed = true;
	switch ( trigState ) {
	case eStartingState : /*oneTestPassed = false;*/ assert ( 0 ); break;
	case eDisArmed      : msg = badDisarm; data = 0; /*oneTestPassed = false;*/ break;
	case eArmed         :
	    msg = expectedArmedString;
	    if ( mustTrigger ) {
		msg = badArmedString;
		data = 0;
		//oneTestPassed = false;
	    }
	    break;
	case eTriggered     :
	    msg = expectedTrigger;
	    if ( !mustTrigger ) {
		msg = badTrigger;
		data = 0;
		//oneTestPassed = false;
	    }
	    break;
	}

#	if (0)
	std::stringstream oStream;
	oStream << "Trigger source " << srcTrig << (verbose ? msg : " ");
	sendEndl = false == m_displayEventsSetup ;
	reportTestStatus ( oStream.str( ), oneTestPassed, overAllTestPassed );
	sendEndl = true;

	if ( m_displayEventsSetup ) {
	    std::stringstream oStream;
	    oStream << armRegValue.str( ) << endl;
	    m_diagDisplayUtil->traceMsg ( oStream, diagTRACE_VERBOSE );

	    std::stringstream oStream2;
	    oStream << afterTrigArmValue.str( ) << endl;
	    m_diagDisplayUtil->traceMsg ( oStream, diagTRACE_VERBOSE );

	    std::stringstream oStream4;
	    oStream << " " << endl;
	    m_diagDisplayUtil->traceMsg ( oStream4, diagTRACE_VERBOSE );
	}
#	else
	std::stringstream oStream;
	oStream << "Trigger source " << srcTrig << msg;
	m_dcInterface->m_dlog->DLog(numberOfEvents * 10000 + logicalEvent * 1000  + enabledTrigger * 100 + triggerToListenOn *10
						+ srcTrig, m_currentSlot, 0, data, 1, 1, 1, DLOG_SCALE_NONE, DLOG_UNIT_INT, oStream.str().c_str(), 0);
#	endif
    }
}

/**************************************************************
 *
 *
 */
void
CSCDibuDiagVerify::verifyOneEventEnabelingOneTrigger ( bool&               overAllTestPassed,
						       DIBUCardImp*        sourceDibu,
						       DIBUCardImp*        destDibu,
						       BPMSpiInterfaceImp* bpm,
						       int                 numberOfEvents,
						       int                 logicalEvent )
{
    unsigned int module = 0;
    unsigned int sourceSlot  = sourceDibu->getSlot( );
    for ( int enabledTrigger = 0 ; enabledTrigger < numberOfEvents; ++enabledTrigger ) {

	bpm->clearAllLogicalEventsSource ( module );

	BpmLogicalEvent bpmLogicalEvent ( logicalEvent, true );
	bpmLogicalEvent.addAndEventFromInst ( sourceSlot, enabledTrigger );
	bpmLogicalEvent.addOrEventFromInst ( sourceSlot, enabledTrigger );
	bpm->setLogicalEvent ( module, bpmLogicalEvent );

 	m_strStrm << " On event " << logicalEvent << " Only trigger " << enabledTrigger << " enabled";
//	m_diagDisplayUtil->traceMsg ( m_strStrm, diagTRACE_VERBOSE );
	// m_dcInterface->m_dlog->displaySubTitle(m_strStrm.str().c_str());
	m_diagDisplayUtil->displaySubTitle ( m_strStrm.str().c_str());

	displayEvent ( bpm, m_currentSlot );

	for ( int triggerToListenOn = 0 ; triggerToListenOn < numberOfEvents /* 2 */; ++triggerToListenOn ) {

	    m_strStrm << "Checking listening on trigger " << triggerToListenOn;
	    // m_diagDisplayUtil->traceMsg ( m_strStrm, diagTRACE_VERBOSE );
		m_dcInterface->m_dlog->DLogTestMessage(1, m_strStrm.str().c_str());

	    verifyOneEventOnOneTriggerToListen ( overAllTestPassed, sourceDibu,
						 destDibu, bpm, numberOfEvents, logicalEvent,
						 enabledTrigger, triggerToListenOn );

	}
    }
}


/**************************************************************
 *
 *
 */
void
CSCDibuDiagVerify::verifyLogicalEvents ( bool&        overAllTestPassed,
					 unsigned int dibuCardNumber )
{
    Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
    int module, moduleFirst;
    int slotByModule(translator.systemSlot2physicalCageSlot(m_currentSlot, module));
    translator.systemSlot2physicalCageSlot(CSCTHConfigMap::getInstance()->getConfigTable().begin()->first, moduleFirst);
    if ( ( DIBUCardImp::bpTriggerLinesAreStar ( ) == false)
	 || (moduleFirst != m_currentModule ) || ( 9 != slotByModule ) ) return;

    DIBUCardImp* srcDibu = getTriggerDestDibu ( dibuCardNumber );

    clearAllEventsSetup ( );

    unsigned int numberOfEvents = m_numberOfTriggers - 1;

    if ( BPMSpiInterfaceImp* bpm = bpmSpiInterface ( ) ) {

	std::vector<unsigned int> eventsToClear;
	for ( unsigned int event = 0 ; event < numberOfEvents; ++event ) {
	    eventsToClear.push_back ( event );
	}

	unsigned int destSlotEventNum = 0;

	for ( unsigned int logicalEventNum = 0 ; logicalEventNum < numberOfEvents;
	      ++logicalEventNum, ++destSlotEventNum ) {

	    bpm->clearConnectionToAnInstrumentsInEvents(m_currentModule, slotByModule, eventsToClear);

	    OneInstEventRouting oneInstEventRouting(m_currentModule, slotByModule);

	    oneInstEventRouting.addEvent ( logicalEventNum, c_LogicalEventSrcInstrument,
					   destSlotEventNum );

	    bpm->routeOneInstrumentsEvents(m_currentModule, slotByModule, oneInstEventRouting );

	    verifyOneEventEnabelingOneTrigger ( overAllTestPassed, srcDibu, m_DIBUCardImp,
						bpm, numberOfEvents, logicalEventNum );
	}
    }
}

//****************************************************************************
//* Verify the event line connectivity between THMB and the bucket
//****************************************************************************
bool
CSCDibuDiagVerify::verifyInterbucketInterconnect(bool& testPassed)
{

    int		        ret;
    BPMSpiInterfaceImp* bpm;
    bool		dibu_armed;
    bool		status1[2][4];
    bool		status2[2][4];
    unsigned int 	route_code;
    unsigned int 	expect1;
    unsigned int 	expect2;
    unsigned int	temp1;
    unsigned int	temp2;
    unsigned int	version;
    unsigned int	line;
    unsigned int	arm_number;
    unsigned int	test_thmb_event;
    unsigned int	bpm_test;
    unsigned int	bpm_access[4];
    unsigned int	thmb_routing_sel = THMB_EVENT_ROUTING_SEL_Adrs-0x2000;

    Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
    int module;
    translator.systemSlot2physicalCageSlot(CSCTHConfigMap::getInstance()->getConfigTable().begin()->first, module);
    if (translator.physicalCageSlot2systemSlot(module, 9) != m_currentSlot) {
       m_strStrm << endl
		 << "**** This test is valid for the DIBU on bucket "<< module <<" slot 9"
		 << " only, test abort. ****" << endl;
       m_diagDisplayUtil->traceMsg ( m_strStrm, diagTRACE_VERBOSE );
       return false;
    }

    bpm = bpmSpiInterface();
    if (bpm == 0) {
       m_strStrm << endl << "**** Star BPM interface is required, bye. ****"
                 << endl;
       m_diagDisplayUtil->traceMsg ( m_strStrm, diagTRACE_VERBOSE );
       return false;
    }

    if (bpm->isThmbPresent(true) == false) {
       m_strStrm << endl << "**** There is no THMB exist, bye. ****" << endl;
       m_diagDisplayUtil->traceMsg ( m_strStrm, diagTRACE_VERBOSE );
       return false;
    }

    bpm_test = 0;

    // Clean up all the events for all buckets
    for (module = 0; module < 4; module++) {
        if (bpm->getVersionInfo(module, version)) {
	   bpm_test           = 1;
	   bpm_access[module] = 1;
	   bpm->clearAllEventsSetup( module );
	}
	else {
	   bpm_access[module] = 0;
	}
    }
    if (bpm_test == 0) {
       m_strStrm << endl << "**** There is no BPM accessable, bye. ****"
		 << endl;
       m_diagDisplayUtil->traceMsg ( m_strStrm, diagTRACE_VERBOSE );
       return false;
    }
    if (bpm_access[0] == 0) {
       m_strStrm << endl << "**** The bucket 0 BPM must be accessable, bye."
		 << " ****" << endl;
       m_diagDisplayUtil->traceMsg ( m_strStrm, diagTRACE_VERBOSE );
       return false;
    }

    arm_number = 0;

    //*********************************************************************
    //* Verify the trigger line cables between THMB and BPM
    //*********************************************************************
    m_strStrm << endl << "Event Line Cable Connectivity Test" << endl << endl;
    m_strStrm << " Event Cable   Expected Value  Measured Value  Status" <<endl;
    m_strStrm << "=============  ==============  ==============  ======" <<endl;
    m_diagDisplayUtil->traceMsg ( m_strStrm, diagTRACE_VERBOSE );

    // Initialize the status variables
    for (module = 0; module < 4; module++) {
        status1[0][module] = status1[1][module] = status2[0][module]
			   = status2[1][module] = true;
    }
    for (unsigned int low = 0; low <= 1; low++) {
       if (low == 0) {
          route_code = 254;
          expect1    = 0xFFF0;
          expect2    = 0x07;
       }
       else {
          route_code = 255;
          expect1    = 0;
          expect2    = 0;
       }

       for (line = 0; line < 60; line++) {
	   bpm->writeReg(4, thmb_routing_sel + 4 * line, 0x100 | route_code);
       }
       for (module = 0; module < 4; module++) {
   	   if (bpm_access[module] == 0) {
	      continue;
	   }

           bpm->readReg (module, c_BpmEventInRbAdrs + 0x18, temp1);
           bpm->readReg (module, c_BpmEventInRbAdrs + 0x1C, temp2);
    	   m_strStrm << "THMB ==> BPM" << module << "  0x" << setfill('0')
		     << setw(4) << hex << expect1 << " 0x"
		     << setw(4) << hex << expect2 << "   0x"
                     << setw(4) << hex << temp1 << " 0x"
		     << setw(4) << hex << temp2;
           if (((temp1 & 0xFFF0) != expect1) || ((temp2 & 0x07) != expect2)) {
    	      m_strStrm << "    FAIL" << endl;
              status1[low][module] = false;
	      ret = m_dcInterface->ReportMsrmntResult(keTR_FAILED);
              if (ret == keCMD_STOP) {
	          throw keTR_ABORTED;
	      }
           }
           else {
    	      m_strStrm << "    PASS" << endl;
           }
           m_diagDisplayUtil->traceMsg ( m_strStrm, diagTRACE_VERBOSE );
       }
    }

    for (unsigned int low = 0; low <= 1; low++) {
       if (low == 0) {
          route_code = 254;
          expect1    = 0x7FFF;
       }
       else {
          route_code = 255;
          expect1    = 0;
       }

       for (module = 0; module < 4; module++) {
          for (line = 0; line < 15; line++) {
	     bpm->writeReg(module, c_BpmEventRoutingSelectAdrs + (100 + line)*4,
	   			0x100 | route_code);
	  }
       }

       for (module = 0; module < 4; module++) {
   	   if (bpm_access[module] == 0) {
	      continue;
	   }
           bpm->readReg (4, THMB_EVENT_IN_RB_Adrs - 0x2000 + 4 * module, temp1);
    	   m_strStrm << "BPM" << module << " ==> THMB  0x" << setfill('0')
		     << setw(4) << hex << expect1
		     << "          0x"  << setw(4) << hex << temp1 << "   ";
           if ((temp1 & 0x7FFF) != expect1) {
    	      m_strStrm << "        FAIL" << endl;
              status2[low][module] = false;
	      ret = m_dcInterface->ReportMsrmntResult(keTR_FAILED);
              if (ret == keCMD_STOP) {
	          throw keTR_ABORTED;
	      }
           }
           else {
    	      m_strStrm << "        PASS" << endl;
           }
           m_diagDisplayUtil->traceMsg ( m_strStrm, diagTRACE_VERBOSE );
       }
    }

    for (module = 0; module < 4; module++) {
        if ((status1[0][module] == false) || (status1[1][module] == false) ||
            (status2[0][module] == false) || (status2[1][module] == false) ) {
   	   bpm_access[module] = 0;
	   testPassed         = false;
	}
    }

    if (bpm_access[0] == 0) {
       return true;
    }

    //*********************************************************************
    //* Verify the connections between bucket 0 and THMB
    //*********************************************************************
    m_strStrm << endl << "Event line Connectivity Test: Bucket 0 <==> THMB";
    m_strStrm << endl << "================================================"
              << endl << endl;
    m_diagDisplayUtil->traceMsg ( m_strStrm, diagTRACE_VERBOSE );

    for (test_thmb_event = 0; test_thmb_event < 15; test_thmb_event++) {

	 //****************************************************************
	 //* Setup DIBU card for event 0 armed on all event lines
	 //****************************************************************
         m_DIBUCardImp->armDibu (arm_number, DibuArmOnAnyTrigger );

         dibu_armed = m_DIBUCardImp->getDibuArmState ( arm_number );
         if ( false == dibu_armed  ) {
    	     m_strStrm << "Event line " << setw(2) << test_thmb_event
		       << "          ARM  FAIL" << endl ;
             m_diagDisplayUtil->traceMsg ( m_strStrm, diagTRACE_VERBOSE );
	     testPassed = false;
	     ret = m_dcInterface->ReportMsrmntResult(keTR_FAILED);
             if (ret == keCMD_STOP) {
	         throw keTR_ABORTED;
	     }
	     continue;
         }

	 //****************************************************************
         //* Setup BPM and THMB switches
	 //****************************************************************
	 // Setup connection DIBU ==> BPM 0 ==> THMB
	 bpm->writeReg(0, c_BpmEventRoutingSelectAdrs + 4*(100+test_thmb_event),
    	               c_eventRutingSelectWriteEn 		|
		       c_eventIntoBpmSyncModeSelectWriteEn 	|
		       c_eventOutOfBpmSyncModeSelectWriteEn 	|
		       144 + arm_number );

	 // Setup connection BPM 0 ==> THMB ==>BPM 0
	 bpm->writeReg(4, thmb_routing_sel + 4 * test_thmb_event,
		       0x1000 | 0x400 | 0x100 | test_thmb_event);

	 //Setup connection THMB ==> BPM 0 ==> DIBU
	 bpm->writeReg(0, c_BpmEventRoutingSelectAdrs + 4 * (90 + arm_number),
    	               c_eventRutingSelectWriteEn 		|
		       c_eventIntoBpmSyncModeSelectWriteEn 	|
		       c_eventOutOfBpmSyncModeSelectWriteEn 	|
		       (160 + test_thmb_event) );

         // Send trigger
	 m_DIBUCardImp->sendDibuTrigger ( arm_number );
         MicroSecDelay::wait ( 100 );
         dibu_armed = m_DIBUCardImp->getDibuArmState ( arm_number );
	 if (dibu_armed) {
    	     m_strStrm << "Event line " << setw(2) << test_thmb_event
		       << "          TEST FAIL" << endl ;
	     testPassed = false;
	     ret = m_dcInterface->ReportMsrmntResult(keTR_FAILED);
             if (ret == keCMD_STOP) {
	         throw keTR_ABORTED;
	     }
	 }
	 else {
    	     m_strStrm << "Event line " << setw(2) << test_thmb_event
		       << "          TEST PASS" << endl ;
	     ret = m_dcInterface->ReportMsrmntResult(keTR_PASSED);
             if (ret == keCMD_STOP) {
	         throw keTR_ABORTED;
	     }
	 }
         m_diagDisplayUtil->traceMsg ( m_strStrm, diagTRACE_VERBOSE );

         bpm->clearConnectionToAllInstrumentsInEvents( 0 );
         bpm->clearConnectionToAllInstrumentsInEvents( 4 );
    }

    //*********************************************************************
    //* Verify the connection between THMB and bucket N
    //* Where N = 1, 2, 3
    //*********************************************************************
    for (module = 1; module < 4; module++) {
	if (bpm_access[module] == 0) {
	    continue;
	}
        m_strStrm << endl << "Test Connections Bucket "<< module
		  << " <==> THMB" << endl;
        m_strStrm << "===================================" << endl << endl;
        m_diagDisplayUtil->traceMsg ( m_strStrm, diagTRACE_VERBOSE );
        for (test_thmb_event = 0; test_thmb_event < 15; test_thmb_event++) {
	    //****************************************************************
	    //* Setup DIBU card for event 0 armed on all event lines
	    //****************************************************************
            m_DIBUCardImp->armDibu (arm_number, DibuArmOnAnyTrigger );

            dibu_armed = m_DIBUCardImp->getDibuArmState ( arm_number );
            if ( false == dibu_armed  ) {

    	        m_strStrm << "Event line " << setw(2) << test_thmb_event
		          << "          ARM  FAIL" << endl ;
                m_diagDisplayUtil->traceMsg ( m_strStrm, diagTRACE_VERBOSE );
	        testPassed = false;
	        ret = m_dcInterface->ReportMsrmntResult(keTR_FAILED);
                if (ret == keCMD_STOP) {
	            throw keTR_ABORTED;
	        }
	        continue;
            }

	    //****************************************************************
            //* Setup BPM and THMB switches
	    //****************************************************************
   	    // Setup connection DIBU ==> BPM 0 ==> THMB
	    bpm->writeReg(0,
		       c_BpmEventRoutingSelectAdrs + 4*(100+test_thmb_event),
    	               c_eventRutingSelectWriteEn 		|
		       c_eventIntoBpmSyncModeSelectWriteEn 	|
		       c_eventOutOfBpmSyncModeSelectWriteEn 	|
		       144 + arm_number );

	    // Setup connection BPM 0 ==> THMB ==> BPM N
	    bpm->writeReg(4,
		       thmb_routing_sel + 4 * (15 * module + test_thmb_event),
		       0x1000 | 0x400 | 0x100 | test_thmb_event);

	    //Setup connection THMB ==> BPM N ==> THMB
	    bpm->writeReg(module,
		       c_BpmEventRoutingSelectAdrs + 4 *(100 + test_thmb_event),
    	               c_eventRutingSelectWriteEn 		|
		       c_eventIntoBpmSyncModeSelectWriteEn 	|
		       c_eventOutOfBpmSyncModeSelectWriteEn 	|
		       (160 + test_thmb_event) );

	    //Setup connection BPM N ==> THMB ==>BPM 0
	    bpm->writeReg(4,
		       thmb_routing_sel + 4 * test_thmb_event,
		       0x1000 | 0x400 | 0x100 | (test_thmb_event + 32*module));

	    //Setup connection THMB ==> BPM 0 ==> DIBU
 	    bpm->writeReg(0,
		       c_BpmEventRoutingSelectAdrs + 4 *(90 + arm_number),
    	               c_eventRutingSelectWriteEn 		|
		       c_eventIntoBpmSyncModeSelectWriteEn 	|
		       c_eventOutOfBpmSyncModeSelectWriteEn 	|
		       (160 + test_thmb_event) );
            // Send trigger
	    m_DIBUCardImp->sendDibuTrigger ( arm_number );
            MicroSecDelay::wait ( 100 );
            dibu_armed = m_DIBUCardImp->getDibuArmState ( arm_number );
	    if (dibu_armed) {
    	        m_strStrm << "Event line " << setw(2) << test_thmb_event
		          << "          TEST FAIL" << endl ;
	        testPassed = false;
	        ret = m_dcInterface->ReportMsrmntResult(keTR_FAILED);
                if (ret == keCMD_STOP) {
	            throw keTR_ABORTED;
	        }
	    }
	    else {
    	        m_strStrm << "Event line " << setw(2) << test_thmb_event
		          << "          TEST PASS" << endl ;
	        ret = m_dcInterface->ReportMsrmntResult(keTR_PASSED);
                if (ret == keCMD_STOP) {
	            throw keTR_ABORTED;
	        }
	    }
            m_diagDisplayUtil->traceMsg ( m_strStrm, diagTRACE_VERBOSE );

            bpm->clearConnectionToAllInstrumentsInEvents( 0 );
            bpm->clearConnectionToAllInstrumentsInEvents( 4 );
            bpm->clearConnectionToAllInstrumentsInEvents( module );
        }
    }

    return true;

}  // end CSCDibuDiagVerify::verifyInterbucketInterconnect

/**************************************************************
 *
 *
 */
void
CSCDibuDiagVerify::verifyLogicalEventsAndTriggerInterconnect ( bool& testPassed )
{

	csc::UINT32					biTrgRate[10] = {0,0,0,0,0,0,0,0,0,0};			// 0x0F8
	csc::UINT32					biTrgBkpl[10] = {0,0,0,0,0,0,0,0,0,0};			// 0x148
	csc::UINT32					biTrgAddr[10] = {0,0,0,0,0,0,0,0,0,0};			// 0x800
    CSCDPIN96CardImp* 			dpin96CardImp 	= 0;
    int module;

	// Find how many DPIN96 installed on the system
    Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
    CSCTHConfigMap *pTHConfig = CSCTHConfigMap::getInstance();
    CSCTHConfigMap::SlotConfigTable const &slotConfigMaps(pTHConfig->getConfigTable());
    for (CSCTHConfigMap::SlotConfigTable::const_iterator itr(slotConfigMaps.begin()), iEnd(slotConfigMaps.end()); itr != iEnd; ++itr) {
        CSCTHConfigMap::SlotConfigMap const &entry(itr->second);
        translator.systemSlot2physicalCageSlot(entry.get_m_slot(), module);
        if (entry.get_m_instrumentType() == csc::keInstrumentType_DPin96 &&
            module == m_currentModule) {
          	dpin96CardImp = CardImpCreator::getNewDpin96Card(entry.get_m_slot());
	        m_listOfDpinCardImp.push_back ( dpin96CardImp );
       }
    }

	// Save related trigger resiter contents for all the DPIN96 boards installed on the system,
	// and set trigger lines to floating state
	for (int i = 0; i < m_listOfDpinCardImp.size(); i++)
	{
    	m_listOfDpinCardImp[i]->readDPIN96Reg ( 0x0F8uL, biTrgRate[i]);
    	m_listOfDpinCardImp[i]->readDPIN96Reg ( 0x148uL, biTrgBkpl[i]);
    	m_listOfDpinCardImp[i]->readDPIN96Reg ( 0x800uL, biTrgAddr[i]);
	  	// dpin96CardImp->init (i);
    	m_listOfDpinCardImp[i]->writeDPIN96Reg( 0x0F8uL, 0x09uL);
    	m_listOfDpinCardImp[i]->writeDPIN96Reg( 0x148uL, 0x00900220uL);
    	m_listOfDpinCardImp[i]->writeDPIN96Reg( 0x800uL, 0x0uL);
	}

    void readDPIN96Reg( csc::UINT32 address, csc::UINT32 &data);
    for ( unsigned int cardNumber = 0;
	  cardNumber < m_listOfDibuCardImp.size ( ) ; ++cardNumber ) {
		if (9 == translator.systemSlot2physicalCageSlot(m_DIBUCardImp->getSlot(), module)) {
	    	verifyLogicalEvents ( testPassed, cardNumber );
		}
		verifytriggerInterconnect ( testPassed, cardNumber );
    }

	// Restore all modified DPIN96 trigger related registers back to their original states
	for (int i = 0; i < m_listOfDpinCardImp.size(); i++)
	{
    	m_listOfDpinCardImp[i]->writeDPIN96Reg( 0x0F8uL, biTrgRate[i]);
    	m_listOfDpinCardImp[i]->writeDPIN96Reg( 0x148uL, biTrgBkpl[i] | 0x00800220uL);
    	m_listOfDpinCardImp[i]->writeDPIN96Reg( 0x800uL, biTrgAddr[i]);
	}

}

/**************************************************************
 *
 *
 */
void CSCDibuDiagVerify::getUserPowerSuppliesStatus ( std::vector<CSCSupplyStatus>& pwrSupplyStatus )
{
    pwrSupplyStatus.clear ( );

    int lastPowerSupply = DIBU_LAST_POWER_SUPPLY - DIBU_FIRST_POWER_SUPPLY;
    for ( int pwrSupply = 0 ; pwrSupply <= lastPowerSupply; ++ pwrSupply ) {
	csc::SignalID sigId = signalIdFor ( DIBU_FIRST_POWER_SUPPLY + pwrSupply );
	CSCSupplyStatus supplyStatus = m_DIBUType->getSupplyStatus ( sigId );
	pwrSupplyStatus.push_back ( supplyStatus );
    }
}

/**************************************************************
 *
 *
 */
void CSCDibuDiagVerify::checkPowerSupplyStatus ( bool&           overAllTestPassed,
						CSCSupplyStatus expectedstatus)
{

    int		test_id;
	char	buff[128];

    std::vector<CSCSupplyStatus> pwrSupplyStatus;
    getUserPowerSuppliesStatus ( pwrSupplyStatus );

    int lastPowerSupply = DIBU_LAST_POWER_SUPPLY - DIBU_FIRST_POWER_SUPPLY;

    if (expectedstatus == SUPPLY_ON) 	test_id = 0;
	else								test_id = 100;

    for ( int pwrSupply = 0 ; pwrSupply <= lastPowerSupply; ++ pwrSupply ) {

		CSCSupplyStatus supplyStatus = pwrSupplyStatus[ pwrSupply ];

    	if (expectedstatus == SUPPLY_ON)
		{
			snprintf(buff, 128, "Turn on %s", powerSupplyNames[pwrSupply]);
		}
		else
		{
			snprintf(buff, 128, "Turn off %s", powerSupplyNames[pwrSupply]);
		}
//		stringstream strStrm;

//		strStrm << "  "
//			  	<<powerSupplyNames [ pwrSupply ] << " "
//		  		<< setw ( 12 ) << (SUPPLY_OFF == supplyStatus  ? "Off " :
//				     (SUPPLY_ON == supplyStatus ?  "On " : "Power Fault"));

//		reportTestStatus ( strStrm.str ( ), ( expectedstatus == supplyStatus),
//			   overAllTestPassed );

		m_dcInterface->m_dlog->DLog(test_id + pwrSupply * 10, m_currentSlot, 0, supplyStatus,
							expectedstatus, expectedstatus, expectedstatus,
							DLOG_SCALE_NONE, DLOG_UNIT_INT, buff, 0);
    }
}


/**************************************************************
 *
 *
 */
void CSCDibuDiagVerify::turnOnPowerSupplies ( CSCSupplyMode supplyMode )
{
    int lastPowerSupply = DIBU_LAST_POWER_SUPPLY - DIBU_FIRST_POWER_SUPPLY;

    // turn on all the power supplies
    for ( int pwrSupply = 0 ; pwrSupply <= lastPowerSupply; ++ pwrSupply ) {
	csc::SignalID sigId = signalIdFor ( DIBU_FIRST_POWER_SUPPLY + pwrSupply );
	m_DIBUType->turnOnSupply ( sigId, supplyMode );
    }

    // wait until the power turns on and settles
    MicroSecDelay::wait ( 50000 );
}

/**************************************************************
 *
 *
 */
void CSCDibuDiagVerify::turnOffPowerSupplies ( )
{
    int lastPowerSupply = DIBU_LAST_POWER_SUPPLY - DIBU_FIRST_POWER_SUPPLY;

    // turn on all the power supplies
    for ( int pwrSupply = 0 ; pwrSupply <= lastPowerSupply; ++ pwrSupply ) {
	csc::SignalID sigId = signalIdFor ( DIBU_FIRST_POWER_SUPPLY + pwrSupply );
	m_DIBUType->turnOffSupply ( sigId );
    }
}


/**************************************************************
 *
 *
 */
void CSCDibuDiagVerify::verifyUserPowerSuppliesTurnOn ( bool& overAllTestPassed )
{

//  m_diagDisplayUtil->displaySubTitle ( "Verify Turn On User Power Supplies" );

    turnOnPowerSupplies ( AUTO_OFF );

//  displayAlarmReg ( );

    // make sure they are all turned on
    checkPowerSupplyStatus ( overAllTestPassed, SUPPLY_ON );
}


/**************************************************************
 *
 *
 */
void CSCDibuDiagVerify::verifyUserPowerSuppliesTurnOff ( bool& overAllTestPassed )
{
//  m_diagDisplayUtil->displaySubTitle ( "Verify Turn Off User Power Supplies" );

    turnOffPowerSupplies ( );

    // make sure they are all turned off
    checkPowerSupplyStatus ( overAllTestPassed, SUPPLY_OFF );
}

/**************************************************************
 *
 *
 */
void CSCDibuDiagVerify::verifyUserPowerSupplies ( bool& overAllTestPassed )
{
    verifyUserPowerSuppliesTurnOn ( overAllTestPassed );
    verifyUserPowerSuppliesTurnOff ( overAllTestPassed );
}


/**************************************************************
 *
 *
 */
void CSCDibuDiagVerify::verifyReadCbits ( bool& overAllTestPassed )
{
	int		test_id = 1800;
	// m_dcInterface->m_dlog->displaySubTitle("Verify Read Cbits" );
	m_diagDisplayUtil->displaySubTitle ( "Verify Read Cbits" );

    //bool oneTestPassed               = true;
    unsigned long long one           = 1;
    unsigned long long expectedCbits = ~0LL;

//  m_diagDisplayUtil->displayExpectDataHeader ( );

    // turn off all the cbits first
    m_DIBUCardImp->setCBits ( ~1LL, ~1LL);

    csc::SignalID sigId = signalIdFor ( DIBU_POWER_SUPPLY_P12V );
    m_DIBUType->turnOnSupply ( sigId, AUTO_OFF );
    MicroSecDelay::wait ( 1000 * 1000);

    unsigned long long cBits = m_DIBUCardImp->getCBits ( );
    //if ( expectedCbits != cBits ) oneTestPassed = false;

    expectedCbits &= ~1;
    for ( int cbit = 0 ; cbit < 64;  ++cbit ) {
		unsigned int	upper;
		unsigned int	lower;
		unsigned int	expect_hi;
		unsigned int	expect_lo;

		csc::SignalID sigId = signalIdFor ( cbit );
		m_DIBUType->turnOnCBits ( sigId );

		cBits = m_DIBUCardImp->readCBits ( );

		expectedCbits &= ~(one << cbit );

		lower = cBits & 0xFFFFFFFF;
		upper = cBits >> 32;
		expect_lo = expectedCbits & 0xFFFFFFFF;
		expect_hi = expectedCbits >> 32;

		m_dcInterface->m_dlog->DLog(test_id, m_currentSlot, 0, upper, expect_hi, expect_hi, expect_hi,
							DLOG_SCALE_NONE, DLOG_UNIT_HEX32, "Upper 32 bits", 0);
		test_id++;
		m_dcInterface->m_dlog->DLog(test_id, m_currentSlot, 0, lower, expect_lo, expect_lo, expect_lo,
							DLOG_SCALE_NONE, DLOG_UNIT_HEX32, "Lower 32 bits", 0);
		test_id++;

//		if ( false == displayOneCompareResult ( expectedCbits, cBits ) ) {
//	    	oneTestPassed = false;
//		}
    }

//  reportTestStatus ( "Read Cbits", oneTestPassed,
//		       overAllTestPassed );

}

/**************************************************************
 *
 *
 */
void CSCDibuDiagVerify::verifyTurnOnCbits ( bool& overAllTestPassed )
{
	int		test_id = 600;
	// m_dcInterface->m_dlog->displaySubTitle("Verify Turn On Cbits");
	m_diagDisplayUtil->displaySubTitle ( "Verify Turn On Cbits");

    //bool oneTestPassed               = true;
    unsigned long long one           = 1;
    unsigned long long expectedCbits = ~0LL;

//  m_diagDisplayUtil->displayExpectDataHeader ( );

    // turn off all the cbits first
    m_DIBUCardImp->setCBits ( ~1, ~1);

    unsigned long long cBits = m_DIBUCardImp->getCBits ( );
    //if ( expectedCbits != cBits ) oneTestPassed = false;

    expectedCbits &= ~1;
    for ( int cbit = 0 ; cbit < 64;  ++cbit ) {
		unsigned int	upper;
		unsigned int	lower;
		unsigned int	expect_hi;
		unsigned int	expect_lo;

		csc::SignalID sigId = signalIdFor ( cbit );
		m_DIBUType->turnOnCBits ( sigId );

		cBits = m_DIBUCardImp->getCBits ( );

		expectedCbits &= ~(one << cbit );

		lower = cBits & 0xFFFFFFFF;
		upper = cBits >> 32;
		expect_lo = expectedCbits & 0xFFFFFFFF;
		expect_hi = expectedCbits >> 32;

		m_dcInterface->m_dlog->DLog(test_id, m_currentSlot, 0, upper, expect_hi, expect_hi, expect_hi,
							DLOG_SCALE_NONE, DLOG_UNIT_HEX32, "Upper 32 bits", 0);
		test_id++;
		m_dcInterface->m_dlog->DLog(test_id, m_currentSlot, 0, lower, expect_lo, expect_lo, expect_lo,
							DLOG_SCALE_NONE, DLOG_UNIT_HEX32, "Lower 32 bits", 0);
		test_id++;

//		if ( false == displayOneCompareResult ( expectedCbits, cBits ) ) {
//	    	oneTestPassed = false;
//		}
    }

//  reportTestStatus ( "Turn on Cbits", oneTestPassed,
//		       overAllTestPassed );

}

/**************************************************************
 *
 *
 */
void CSCDibuDiagVerify::verifyTurnOffCbits ( bool& overAllTestPassed )
{
	int		test_id = 1200;
	// m_dcInterface->m_dlog->displaySubTitle("Verify Turn Off Cbits");
	m_diagDisplayUtil->displaySubTitle ( "Verify Turn Off Cbits");

    //bool oneTestPassed               = true;
    unsigned long long one           = 1;
    unsigned long long expectedCbits = 0LL;

//  m_diagDisplayUtil->displayExpectDataHeader ( );

    // turn on all the cbits first
    m_DIBUCardImp->setCBits ( ~1, 0);

    unsigned long long cBits = m_DIBUCardImp->getCBits ( );
    //if ( expectedCbits != cBits ) oneTestPassed = false;

    expectedCbits &= ~1;
    for ( int cbit = 0 ; cbit < 64;  ++cbit ) {
		unsigned int	upper;
		unsigned int	lower;
		unsigned int	expect_hi;
		unsigned int	expect_lo;

		csc::SignalID sigId = signalIdFor ( cbit );
		m_DIBUType->turnOffCBits ( sigId );

		cBits = m_DIBUCardImp->getCBits ( );
		expectedCbits |= (one << cbit );

		lower = cBits & 0xFFFFFFFF;
		upper = cBits >> 32;
		expect_lo = expectedCbits & 0xFFFFFFFF;
		expect_hi = expectedCbits >> 32;

		m_dcInterface->m_dlog->DLog(test_id, m_currentSlot, 0, upper, expect_hi, expect_hi, expect_hi,
							DLOG_SCALE_NONE, DLOG_UNIT_HEX32, "Upper 32 bits", 0);
		test_id++;
		m_dcInterface->m_dlog->DLog(test_id, m_currentSlot, 0, lower, expect_lo, expect_lo, expect_lo,
							DLOG_SCALE_NONE, DLOG_UNIT_HEX32, "Lower 32 bits", 0);
		test_id++;

//		if ( false == displayOneCompareResult ( expectedCbits, cBits ) ) {
//	    	oneTestPassed = false;
//		}
    }

//  reportTestStatus ( "Turn off Cbits", oneTestPassed,
//		       overAllTestPassed );
}

/**************************************************************
 *
 *
 */
void CSCDibuDiagVerify::verifySetCbits ( bool& overAllTestPassed )
{

	int		test_id = 0;

	// m_dcInterface->m_dlog->displaySubTitle("Verify Set Cbits");
	m_diagDisplayUtil->displaySubTitle ( "Verify Set Cbits");

    //bool oneTestPassed               = true;
    unsigned long long one           = 1;
    unsigned long long expectedCbits = ~0LL;

//  m_diagDisplayUtil->displayExpectDataHeader (  );

    unsigned long long cBits = m_DIBUCardImp->getCBits ( );
    //if ( expectedCbits != cBits ) oneTestPassed = false;

    for ( int i = 0 ; i <= 1; i++ ) {
	for ( int cbit = 0 ; cbit < 64;  ++cbit ) {
		unsigned int	upper;
		unsigned int	lower;
		unsigned int	expect_hi;
		unsigned int	expect_lo;

	    csc::SignalID sigId = signalIdFor ( cbit );
	    m_DIBUType->setCBits ( sigId, i == 0 ? 0 : 1 );

	    cBits = m_DIBUCardImp->getCBits ( );

	    if ( i == 0 ) expectedCbits &= ~(one << cbit );
	    else expectedCbits |= (one << cbit );

		lower = cBits & 0xFFFFFFFF;
		upper = cBits >> 32;
		expect_lo = expectedCbits & 0xFFFFFFFF;
		expect_hi = expectedCbits >> 32;

		m_dcInterface->m_dlog->DLog(test_id, m_currentSlot, 0, upper, expect_hi, expect_hi, expect_hi,
							DLOG_SCALE_NONE, DLOG_UNIT_HEX32, "Upper 32 bits", 0);
		test_id++;
		m_dcInterface->m_dlog->DLog(test_id, m_currentSlot, 0, lower, expect_lo, expect_lo, expect_lo,
							DLOG_SCALE_NONE, DLOG_UNIT_HEX32, "Lower 32 bits", 0);
		test_id++;

//	    if ( false == displayOneCompareResult ( expectedCbits, cBits ) ) {
//		oneTestPassed = false;
//	    }

	}

    }

//  reportTestStatus ( "Set Cbits", oneTestPassed,
//		       overAllTestPassed );

}

/**************************************************************
 *
 *
 */
void CSCDibuDiagVerify::verifyCbits ( bool& overAllTestPassed )
{
    // if the load board for testing the dibu is installed turn the power
    // supplies on because the cbits are used to control relay and other
    // stuff on the load board. If the power is not turned on it will pull
    // the cbits low always.
    Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
    int module;
    int slotByModule(translator.systemSlot2physicalCageSlot(m_currentSlot, module));
    if (9 == slotByModule && m_DIBUCardImp->getDIBStatus() == DIB_PRESENT) {
	m_DIBUCardImp->setForceUtilPowerSupplyEnable ( );
	m_DIBUCardImp->turnOnSupply ( DibuPowerSupplyP5V,  CSC::DMD::AUTO_OFF );
	m_DIBUCardImp->turnOnSupply ( DibuPowerSupplyR5V, CSC::DMD::AUTO_OFF );
    }

    verifySetCbits ( overAllTestPassed );
    verifyTurnOnCbits ( overAllTestPassed );
    verifyTurnOffCbits ( overAllTestPassed );
    verifyReadCbits ( overAllTestPassed );

    if (9 == slotByModule) {
	m_DIBUCardImp->setForceUtilPowerSupplyEnable ( );
	m_DIBUCardImp->turnOffSupply ( DibuPowerSupplyP5V );
	m_DIBUCardImp->turnOffSupply ( DibuPowerSupplyR5V );
    }
}

/**************************************************************
 *
 *
 */
void CSCDibuDiagVerify::initForAtestRun ( )
{
    m_DIBUType->initInstruments ( );
    m_diagDisplayUtil->setDisplayAddress ( false );

    // enable power supply fault flag.
    m_DIBUCardImp->writeReg ( DibuBiAlarmAdrs, ( 1 << 13 ) );

}


/**************************************************************
 *
 *
 */
void CSCDibuDiagVerify::cleanup ( )
{
    m_DIBUType->initInstruments ( );

    m_DIBUCardImp->writeReg ( DibuBiAlarmAdrs, 0 );
}

/**************************************************************
 *
 *
 */
void CSCDibuDiagVerify::setTestToRun ( unsigned int testsToRun )
{
    m_testsToRun = testsToRun;
}

/**************************************************************
 *
 *
 */
int
CSCDibuDiagVerify::runTest( )
{
    int 	taskResult       = keTR_NONE;
    bool	interbucket_test = true;

//  m_strStrm << "\t ---------------------------------------------------------------" << endl;
//  m_strStrm << "\t     Verify the operation of the dibu in " << endl;
//  m_strStrm << "\t     Slot " << m_currentSlot << endl;
//  m_strStrm << "\t ---------------------------------------------------------------" << endl;


    try {
	m_diagDisplayUtil->traceMsg ( m_strStrm, diagTRACE_VERBOSE );

        bool testPassed = true;

	initForAtestRun ( );

	csc::SignalID sigId = signalIdFor ( DIBU_FIRST_CBIT + 1 );
	m_DIBUType->setForceUtilPowerSupplyEnable ( sigId, true );

	if ( m_testsToRun & testInterBucketEvents) {
            interbucket_test = verifyInterbucketInterconnect(testPassed);
        }

	if ( m_testsToRun & testTriggering )  {
	    verifyLogicalEventsAndTriggerInterconnect ( testPassed );
	}

	// getResourceTypeTest ( testPassed );

	if ( m_testsToRun & testBPPowerSupply ) verifyBackPlanePowerSupplies ( testPassed );

	if ( m_testsToRun & testCalRelay ) verifyCalRelay ( testPassed );

	if ( m_testsToRun & testUserPowerSupply ) verifyUserPowerSupplies ( testPassed );

	if ( m_testsToRun & testCbits ) verifyCbits ( testPassed );

	m_DIBUType->setForceUtilPowerSupplyEnable ( sigId, false );

	taskResult = testPassed ? keTR_PASSED : keTR_FAILED;

	if (interbucket_test == false) {
	    taskResult = keTR_NONE;
	}

    } catch ( CSC::Diag::MaxFailAbortTestException e ) {
	;
    } catch ( CSC::Diag::AbortTestException e ) {
	taskResult = keTR_ABORTED;
    } catch ( ... ) {
	taskResult = keTR_ABORTED;
    }

    cleanup ( );

    return taskResult;
}
