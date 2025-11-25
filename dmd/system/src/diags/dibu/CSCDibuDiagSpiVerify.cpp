/*-----------------------------------------------------------------------------
 *
 *
 *
 *
 *-----------------------------------------------------------------------------
 */

#include <iostream>
#include <sstream>



#include <vector>
#include <utility>

#include "CSCDibuDiagSpiVerify.h"
#include <string>
#include <cmath>
#include "testerbus/manager/TesterBusIf.h"

using namespace LTXC;
using namespace std;
using namespace CSC::DMD;
using namespace CSC::Services;
using namespace CSC::Services::Dibu;

using namespace CSC::Diag;
using namespace CSC::Diag::Dibu;
 
//-----------------------------------------------------------------------------
static RegDescriptorWithDefault bpm_registers [ ] = {
    //                                               
    RegDescriptorWithDefault( "BpmEventDelay", c_BpmEventDelayAdrs,   
			      //  mask, size, default, startBit, writeEnable, 
			      // numberOfElements, pageRegister
			      0,  4, 0, 0, 0x10, 15, 1), 
    RegDescriptorWithDefault( "BpmEventLogicAndEn0Adrs", c_BpmEventLogicAndEn0Adrs,
			      0, 16, 0, 0, 0, 3, c_NoPageReg ),
};

const size_t c_numberOfBpmRegisters = sizeof ( bpm_registers ) / sizeof ( RegDescriptorWithDefault );


static RegDescriptorWithDefault thmb_registers [ ] = {
                                                  
			      //  mask, size default, startBit, writeEnable, 
			      // numberOfElements, pageRegister
    RegDescriptorWithDefault( "ThmbEventLogicAndEn0Adrs", c_BpmEventLogicAndEn0Adrs,
			      0, 16, 0, 0, 0, 3, c_NoPageReg ),
};

const size_t c_numberOfThmbRegisters = sizeof ( thmb_registers ) / sizeof ( RegDescriptorWithDefault );

/**************************************************************
 *
 *
 */
class PageRegisterSetter {
public:
    PageRegisterSetter ( );

    ~PageRegisterSetter ( );
    
    void setPage ( BPMSpiInterfaceImp* spiInterface,
		   unsigned int        module,
		   unsigned int        pageAdrs,
		   unsigned int        newPageRegister);

private:
    BPMSpiInterfaceImp* m_spiInterface;
    unsigned int        m_module;
    unsigned int        m_oldPage;
    unsigned int        m_newPage;
    unsigned int        m_pageRegAdrs;
};

PageRegisterSetter::PageRegisterSetter ( )
    : m_spiInterface ( 0 ),
      m_module ( 0 ),
      m_newPage ( 0 ),
      m_pageRegAdrs ( 0 )
{
}

void
PageRegisterSetter::setPage ( BPMSpiInterfaceImp* spiInterface,
			      unsigned int        module,
			      unsigned int        pageAdrs,
			      unsigned int        newPageRegister)
{
    m_spiInterface = spiInterface;
    m_module      = module ;
    m_newPage     = newPageRegister;
    m_pageRegAdrs = pageAdrs;

    m_spiInterface->readReg( module, m_pageRegAdrs, m_oldPage );
    m_spiInterface->writeReg( module, m_pageRegAdrs, m_newPage );
}

PageRegisterSetter::~PageRegisterSetter ( )
{
    if ( 0 != m_spiInterface ) {
	m_spiInterface->writeReg( m_module, m_pageRegAdrs, m_oldPage );
    }
}

/**************************************************************
 *
 *
 */
CSCDibuDiagSpiVerify::CSCDibuDiagSpiVerify(int slot, CTaskBase *dcInterface)
    : CSCDibuDiagBaseClass( dcInterface )

{
    init(slot);

    setupRegisterMasks ( );

    m_spiInterface = bpmSpiInterface ( );

}

/**************************************************************
 *
 *
 */
CSCDibuDiagSpiVerify::~CSCDibuDiagSpiVerify()
{
  
}

/**************************************************************
 *
 *
 */
void CSCDibuDiagSpiVerify::setupRegisterMasks ( )
{
    for ( size_t regIndex = 0 ; regIndex < c_numberOfBpmRegisters; ++regIndex ) {
	RegDescriptorWithDefault& reg = bpm_registers[ regIndex ];
	if ( 0 != reg.m_mask ) continue;
 	reg.m_mask = static_cast<unsigned int>( pow( 2.0, static_cast<double>(reg.m_size) ) - 1);
    }

    for ( size_t regIndex = 0 ; regIndex < c_numberOfThmbRegisters; ++regIndex ) {
	RegDescriptorWithDefault& reg = thmb_registers[ regIndex ];
	if ( 0 != reg.m_mask ) continue;
 	reg.m_mask = static_cast<unsigned int>( pow( 2.0, static_cast<double>(reg.m_size) ) - 1);
    }
}

/**************************************************************
 *
 *
 */
BPMSpiInterfaceImp*
CSCDibuDiagSpiVerify::bpmSpiInterface ( )
{
    BPMSpiInterfaceImp* bpmInterfce = 0;
    
    if ( DIBUCardImp::bpTriggerLinesAreStar ( ) && 0 != m_slot9Dibu ) {
	
	bpmInterfce = static_cast<BPMSpiInterfaceImp*>( m_slot9Dibu->getBpmInterface ( ));
    }

    return bpmInterfce;
}

/**************************************************************
 *
 *
 */
void CSCDibuDiagSpiVerify::checkRegisterWalkOneZero ( bool&                     testPassed,
						      unsigned int              module,
						      unsigned int              address,
						      RegDescriptorWithDefault& reg )
{
    if ( 0 == m_spiInterface ) return;

    unsigned int data = 1;
    for ( unsigned int i = 0 ; i < reg.m_size; ++i, data <<= 1 ) {
	m_spiInterface->writeReg( module, address, 
				(data << reg.m_startBit) | reg.m_writeEnable);

	unsigned int readData = 1;
	m_spiInterface->readReg( module, address, readData );

	readData >>= reg.m_startBit;

	displayOneCompareResult ( testPassed, reg.m_name,
				  data, readData, 
				  address, reg.m_mask );


	unsigned int invertData = ~data & reg.m_mask;
	m_spiInterface->writeReg( module, address, 
				( invertData << reg.m_startBit) | reg.m_writeEnable);

	m_spiInterface->readReg( module, address, readData );

	displayOneCompareResult ( testPassed, reg.m_name,
				  invertData, readData, 
				  address, reg.m_mask );

	readData >>= reg.m_startBit;
    }
}


/**************************************************************
 *
 *
 */
void CSCDibuDiagSpiVerify::checkRegister ( bool&                    testPassed,
					   unsigned int             module,
					   RegDescriptorWithDefault& reg )
{

    if ( 0 == m_spiInterface ) return;

    PageRegisterSetter pageRegister;

    if ( c_NoPageReg != reg.m_pageRegister) {
	pageRegister.setPage ( m_spiInterface, module, c_BpmPageAdrs, reg.m_pageRegister );
    }

    unsigned int adrs         = reg.m_adr;

    for ( unsigned int i = 0 ; i < reg.m_numberOfElements; ++i, adrs += 4 ) {

	checkRegisterWalkOneZero( testPassed, module, adrs, reg );

    }
}
					   
/**************************************************************
 *
 *
 */
void CSCDibuDiagSpiVerify::checkBpmRegisters ( bool& testPassed )
{
    for ( size_t regIndex = 0 ; regIndex < c_numberOfBpmRegisters; ++regIndex ) {
	RegDescriptorWithDefault& reg = bpm_registers[ regIndex ];
	checkRegister ( testPassed, c_BpmBucketAMobuleNumber, reg );
    }
}

/**************************************************************
 *
 *
 */
void CSCDibuDiagSpiVerify::checkDmcRegisters ( bool& testPassed )
{
    
#   if (0)
    // Original code
    if ( DIBUCardImp::isDmcPresent ( ) == false ) return;
#   else
    // If the SPI bus exists, those register become accessible. -- CWLEE
    if (m_spiInterface == 0) return;
#   endif

    unsigned int readOriginalData;
    unsigned int adrs = 0x40; // clock mux select address

    m_spiInterface->readReg( c_BpmClockModuleNumber, adrs, readOriginalData );

    unsigned int readData;
    unsigned int auxClkSlct = 3;
    m_spiInterface->writeReg( c_BpmClockModuleNumber, adrs, auxClkSlct );

    m_spiInterface->readReg( c_BpmClockModuleNumber, adrs, readData );

    // restor the regiter value
    m_spiInterface->writeReg( c_BpmClockModuleNumber, adrs, readOriginalData );

    displayOneCompareResult ( testPassed, "DMC Clock Select",
			      0x3, readData, adrs, 0x7 );

    
    unsigned int dmcResetAdrs = 0x4;
    m_spiInterface->writeReg( c_BpmClockModuleNumber, dmcResetAdrs, 0x1 );

}

/**************************************************************
 *
 *
 */
void CSCDibuDiagSpiVerify::checkThmbRegisters ( bool& testPassed )
{
    if ( false == CSCTHConfigMap::getInstance( )->isThmbPresent() ) {
	return;
    }

    for ( size_t regIndex = 0 ; regIndex < c_numberOfThmbRegisters; ++regIndex ) {
	RegDescriptorWithDefault& reg = thmb_registers[ regIndex ];
	checkRegister ( testPassed, c_BpmThmbModuleNumber, reg );
    }
}

/**************************************************************
 *
 *
 */
void CSCDibuDiagSpiVerify::initForAtestRun ( )
{
    m_DIBUType->initInstruments ( );

    m_diagDisplayUtil->setDisplayAddress ( false );

    m_diagDisplayUtil->setDisplayAddress ( true );

    m_diagDisplayUtil->setDisplayDataName ( true );

    m_hdrDisplayedFlag = 0;
}


/**************************************************************
 *
 *
 */
void CSCDibuDiagSpiVerify::cleanup ( )
{
    m_DIBUType->initInstruments ( );
}

/**************************************************************
 *
 *
 */
int
CSCDibuDiagSpiVerify::runTest( )
{
    int taskResult = keTR_NONE;

    CSCTHConfigMap *thCfg(CSCTHConfigMap::getInstance());
    std::stringstream msg;
    if (!thCfg->isStarBPM()) {
	msg << "********** This Test Runs On a Star BackPlane Only. **********\n\n";
	m_diagDisplayUtil->logOutPut( msg );
	return  taskResult;
    }

    Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
    int module;
    translator.systemSlot2physicalCageSlot(thCfg->getConfigTable().begin()->first, module);
    if (translator.physicalCageSlot2systemSlot(module, 9) != m_currentSlot) {
	msg << "********** This test runs only on a Dibu card In module "<< module <<" slot 9 **********\n\n";
	m_diagDisplayUtil->logOutPut( msg );
	return  taskResult;
    }

    try {

	bool testPassed = keTR_NONE;

	initForAtestRun ( );

	checkBpmRegisters ( testPassed );

	checkDmcRegisters ( testPassed );

	checkThmbRegisters ( testPassed );

	taskResult = testPassed ? keTR_PASSED : keTR_FAILED;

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

//------------------------------------------------------------------------------
//
CSCDibuDiagSpiVerifyWrapper::CSCDibuDiagSpiVerifyWrapper ( ) {; }
CSCDibuDiagSpiVerifyWrapper::~CSCDibuDiagSpiVerifyWrapper ( ) {; }

void
CSCDibuDiagSpiVerifyWrapper::registerTask()
{
    Register("Verify Back Plane Spi Connections",   // task name
	     keTSKTYPE_VERIFICATION,  // task type
	     "SN0000",               // task serial #
	     "REV001",               // task revision # 
	     // description:
	     "Verify DIBU can communicate with BPM, THMB and DMC through SPI bus.");

    DeclareTargetType(csc::keInstrumentType_DIBU);
}

int CSCDibuDiagSpiVerifyWrapper::runTask()
{
    int taskResult = keTR_NONE;

    int iSlot(0);

    // Get Module and Slot of the board being tested
    if (!GetTargetLocation(&iSlot))
	{
	    Trace("No slot information provided.\n", keDCTRACE_ALL);
	    return keTR_ABORTED;
	}

    try  {

        CSC::Diag::Dibu::CSCDibuDiagSpiVerify dibuSpiVerify(iSlot, this);

	taskResult = dibuSpiVerify.runTest();

    } catch (CSCErrorException  &e)  {
	cerr << e.getMessage().c_str();
	cerr << e.getInternalMessage().c_str();
    } catch (exception  &e)  {
	cerr << e.what() << endl;
    }

    return taskResult;
}

