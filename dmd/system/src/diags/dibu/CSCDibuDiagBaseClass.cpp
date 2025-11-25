/**************************************************************
 *
 *
 */

#include <algorithm>
#include <functional>

/**************************************************************
 */
#include "CSCDibuDiagBaseClass.h"
#include <fstream>                           //    file stream
#include <sstream>
#include <time.h>
#include <stdlib.h>
#include <iostream>                          //    cout, cin, cerr
#include <cstring>
#include <unistd.h>
#include <vector>
#include <sys/time.h>
#include <map>
#include "CardImpCreator.h"
#include <set>
#include "testerbus/manager/TesterBusIf.h"

/**************************************************************
 */
using namespace csc;
using namespace std;
using namespace CSC::Diag::Dibu;

/**************************************************************
 *
 *
 */
CSCDibuDiagBaseClass::CSCDibuDiagBaseClass ( CTaskBase* dcInterface ) :
    m_DIBUType ( 0 ), m_DIBUCardImp ( 0 ), m_slot9Dibu ( 0 ), m_dvm ( 0),
    m_diagDisplayUtil ( 0 ), m_IManager ( 0 ), m_cscSigGroup ( 0 )
{
    m_diagDisplayUtil = new DiagDisplayUtil ( dcInterface );

    m_THConfig     = CSCTHConfigMap::getInstance();
    m_IManager     = CSCInstrumentManager::getIMInstance();
    m_ResMapIfImpl = CSCRM_ServicesResMapInterfaceImpl::getInterface();
    m_MsgIF        = CSCMessageDriverInterface::getInstance();
}

CSCDibuDiagBaseClass::~CSCDibuDiagBaseClass ( )
{
    if ( 0 == m_DIBUType ) return;

    initDibu( );

    delete m_cscSigGroup;

    delete m_diagDisplayUtil;

    delete m_slot9Dibu;

    delete m_dvm;
}

/**************************************************************
 *
 *
 */
void CSCDibuDiagBaseClass::init(int slot)
{
    m_currentSlot   = slot;

    // this has to be done before requesting for the instrument
    m_cscSigGroup = new CSCDiagSigGroup(m_currentSlot, keInstrumentType_DIBU);

    CSCInstrumentType *InstrumentType = m_ResMapIfImpl->getInstrumentTypePtr( keInstrumentType_DIBU );

    m_DIBUType  = (CSC::Services::Dibu::DIBUType *) InstrumentType;

    if ( 0 == m_DIBUType  ) {
	m_strStrm << "No DIBU board available" << endl;
	m_diagDisplayUtil->logOutPut ( m_strStrm );
	return;
    }

    m_DIBUType->initInstruments ( );

    // this has to be done after initializing the instrument.
    m_cscSigGroup->loadResource ( );

    csc::UINT32 signalId = signalIdFor ( 0 );

    m_DIBUCardImp =  m_DIBUType->getDibuCardImp ( signalId );

    LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
    int module;
    translator.systemSlot2physicalCageSlot(m_currentSlot, module);
    m_slot9Dibu = CardImpCreator::getNewDibuCard(translator.physicalCageSlot2systemSlot(module, 9));
}

/**************************************************************
 *
 *
 */
void CSCDibuDiagBaseClass::initDibu( )
{
    m_DIBUType->initInstruments ( );
}

/**************************************************************
 *
 *
 */
bool CSCDibuDiagBaseClass::createDmmObject ( )
{
    const static int imax = 100;
    char idBuf[imax];
    const char *idHp = "HEWLETT-PACKARD";

    m_dvm = new CSCHP34401AMeter();

    // check if we have an hp meter attached
    m_dvm->getMeterID( idBuf, imax );
    if (strncmp ( idHp, idBuf, strlen ( idHp ) != 0 ) ) {
	delete m_dvm;
	m_dvm = 0;
	return false;
    }

    if ( m_dvm->dmdInit() == false ) {
	delete m_dvm;
	m_dvm = 0;
	return false;
    }

    return true;
}

/**************************************************************
 *
 *
 */
teDcState CSCDibuDiagBaseClass::reportAtestResult ( bool testPassed )
{
     m_userResponse = m_diagDisplayUtil->reportMeasurementResultToSpeCtrler ( testPassed );

    if ( keCMD_STOP == m_userResponse ) {
	CSC::Diag::AbortTestException abortExcep ( "User requested to stop" );
	throw abortExcep;
    } else if ( keCMD_MAX_FAIL == m_userResponse ) {
	CSC::Diag::MaxFailAbortTestException abortExcep( "Maximum allowed error count reached");
	throw abortExcep;
    }

    return m_userResponse;
}

/**************************************************************
 *
 *
 */
bool CSCDibuDiagBaseClass::displayOneCompareResult ( unsigned long long  expectedValue,
						     unsigned long long  readValue,
						     UINT32              adrs,
						     bool                reportResult,
						     unsigned long long  mask )
{
    int result = m_diagDisplayUtil->compareAndDisplayExpectData ( expectedValue,
								  readValue,
								  adrs,
								  mask,
								  m_hdrDisplayedFlag);

    if ( reportResult ) m_userResponse = reportAtestResult ( keCalDiagPass == result );

    return keCalDiagPass == result;
}

 /**************************************************************
 *
 *
 */
bool CSCDibuDiagBaseClass::displayOneCompareResultOSI (
							 int				 test_id,
							 int				 slot,
							 int				 chan,
                             const string& 		 comm,
							 unsigned long long  expectedValue,
						     unsigned long long  readValue,
						     UINT32              adrs,
						     unsigned long long  mask )
{

    int result = m_diagDisplayUtil->compareAndDisplayExpectDataOSI ( test_id,
                                                  					 slot,
                                                  					 chan,
                                                  					 comm,
                        											 expectedValue,
                                                  					 readValue,
                                                  					 adrs,
                                                  				 	 mask );

    return keCalDiagPass == result;
}

/**************************************************************
 *
 *
 */
void
CSCDibuDiagBaseClass::displayOneCompareResult ( bool&              compareOk,
						const std::string& dataName,
						unsigned int       expectedValue,
						unsigned int       readValue,
						unsigned int       adrs,
						unsigned int       mask,
						bool               reportResult )

{
    m_diagDisplayUtil->setDataName ( dataName );

    compareOk = displayOneCompareResult ( expectedValue, readValue,
					  adrs, reportResult, mask );
}

/**************************************************************
 *
 *
 */
bool
CSCDibuDiagBaseClass::displayOneCompareResult(  const std::string& regName,
						const std::string& unit,
						DisplayStruct&     displayStruct,
						double             expectData,
						double             actualData,
						int&               hdrflag,
						int                limitFlag )
{
    int result = m_diagDisplayUtil->compareIData3 ( regName, unit,
						    expectData, actualData,
						    displayStruct.m_highGB, displayStruct.m_lowGB,
						    displayStruct.m_offsetAdj, displayStruct.m_rngError,
						    hdrflag, limitFlag);

    m_userResponse = reportAtestResult ( keCalDiagPass == result );

    return keCalDiagPass == result;
}

