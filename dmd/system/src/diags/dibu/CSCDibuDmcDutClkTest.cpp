/*------------------------------------------------------------------------------
 *
 *   Test Module: CSCDibuDmcDutClkTest.cpp
 *
 *   Test Description:
 *           This test monitors the present of 10Mhz external DUT clock on DMC
 *           (Diamond Master Clock) module.
 *
 *           10MHZ signal from DIBUDUT load board will be routed to DMC DUT clock
 *           input. The test will go through the following steps:
 *
 *		1. Read the status register to confirm the present of DMC DUT clk.
 *                 Report test result.
 *
 *              2. Then disconnect DibuDut load board clock by writing a zero to
 *                 slot#9 Dibu Cbit# 3. This will cause the clock disconnect to DMC.
 *
 *		3. Verify this is true by reading status register. Bits# 0 and #5
 *                 are reset.
 *
 *
 *   Test Requirement:
 *           1) Dibu at BP slot#9.
 *           2) Dibu at DUT slot.
 *           3) DibuDUT load board.
 *
 *------------------------------------------------------------------------------
 */

#include <CSCDibuDmcDutClkTest.h>
#include <vector>
#include <utility>

#include <iostream>
#include <string>
#include <sstream>


#include <stdint.h> // uint64_t
#include <limits.h> 

#include "CSCDibuDiagVerify.h"
#include "testerbus/manager/TesterBusIf.h"

//------------------------------------------------------------------------------
//
using namespace LTXC;
using namespace std;
using namespace csc;
using namespace CSC::DMD;

using namespace CSC::Diag;
using namespace CSC::Services;
using namespace CSC::Services::THMB;
using namespace CSC::Services::Dibu;
using namespace CSC::Diag::Dibu;
using LTXC::Cosmos::MicroSecDelay;

/*------------------------------------------------------------------------------
 *
 *
 */

CSCDibuDiagDmcDutClkTest::CSCDibuDiagDmcDutClkTest(int slot, CTaskBase *dcInterface)
    : CSCDibuDiagBaseClass( dcInterface )
{
    init(slot);
    // enable cbits at DIBU Slot 9
    m_slot9Dibu->enableCbits();
    m_hdrFlag = 0;
}



/*------------------------------------------------------------------------------
 *
 *
 */
CSCDibuDiagDmcDutClkTest::~CSCDibuDiagDmcDutClkTest ( )
{

}

/*------------------------------------------------------------------------------
 *
 *
 */

void
CSCDibuDiagDmcDutClkTest::setupResultDisplay ( )
{
    // inform the display manager that the title has has
    // not been displayed
    m_hdrDisplayedFlag = 0;

    // inform the display manager
    // when displaying the result we do not want to
    // display the address
    m_diagDisplayUtil->setDisplayAddress ( false );

    // inform the display manager
    // when displaying the result we want to
    // show the name
    m_diagDisplayUtil->setDisplayDataName ( true );

    // inform the display manager
    // what the name of the data is
    m_diagDisplayUtil->setDataName ( "DMC Dut Clock Check" );

}

/*------------------------------------------------------------------------------
 *
 *
 */

int
CSCDibuDiagDmcDutClkTest::display_debug_message ( unsigned int dmcClockStatusRegData )
{

    unsigned int dutClk_present_bit_msk = 1 << 0;
    unsigned int dutClk_ok_rng_bit_msk   = 1 << 4;
    unsigned int refClk_status_bit_msk   = 1 << 8;


    m_strStrm << "\t ---------------------- Dut Clock Diagnostic Message --------------------------" << endl;

    if ( dmcClockStatusRegData & dutClk_present_bit_msk )  {

    	m_strStrm  << "\t     Dut Clock is present on DMC " << endl;

    } else  {

        m_strStrm  << "\t     Dut Clock is not present on DMC " << endl;

    }

    if (  dmcClockStatusRegData & dutClk_ok_rng_bit_msk )   {

    	m_strStrm << "\t     Dut Clock frequency is within expected range on DMC " << endl;

    } else   {

    	m_strStrm << "\t     Dut Clock frequency is outside of the expected range " << endl;

    }

    if ( dmcClockStatusRegData & refClk_status_bit_msk )  {

    	m_strStrm << "\t     !!!! There is error in reference clock setup !!! " << endl;

    }

    m_strStrm << "\t ---------------------------------------------------------------" << endl << endl;

    m_diagDisplayUtil->traceMsg ( m_strStrm, diagTRACE_VERBOSE );  // m_diagDisplayUtil

    return 1;
}



/*------------------------------------------------------------------------------
 *
 *
 */

int
CSCDibuDiagDmcDutClkTest::checkDmcDutClk_present ( )
{

    unsigned int expectedData = ( 1 << 0 ) | ( 1 << 4 );
    unsigned int mskData      = ( 1 << 0 ) | ( 1 << 4 ) | (1 << 8 );

    m_diagDisplayUtil->displaySubTitle( "Check Dut Clock Present" );

    // clear any error that might exist
    clearDmcError ( );

    turnOnDutClock ( );

    enableDutClockToDmc ( );

    // see if the dut clock is present
    unsigned int regData = read_Dmc_status_reg( );

    display_debug_message (  regData );

    m_diagDisplayUtil->traceMsg("\n-------------- Check DUT_CLK10 LED Is On ----------------\n",
				keDCTRACE_ALL);

    MicroSecDelay::wait ( 5000000 );

    m_hdrDisplayedFlag = 0;

    bool test_pass = displayOneCompareResult ( expectedData, regData & mskData );

    if ( test_pass ) {

	switchTesterToDutClock ( );

	regData = read_Dmc_status_reg( );

	test_pass = displayOneCompareResult ( expectedData, regData & mskData );

	switchTesterToInternalClk ( );
    }

    disableDutClockToDmc ( );

    return ( test_pass ) ? keTR_PASSED : keTR_FAILED;
}


/*------------------------------------------------------------------------------
 *
 *
 */

int
CSCDibuDiagDmcDutClkTest::checkDmcDutClk_non_present ( )
{

    unsigned int expectedData = 0x00;	// expected status
    unsigned int mskData      = ( 1 << 0 ) | ( 1 << 4 ) | (1 << 8 );


    m_diagDisplayUtil->displaySubTitle( "Check for no Dut Clock" );

    // clear any error that might exist
    clearDmcError ( );

    turnOffDutClock ( );

    disableDutClockToDmc ( );

    unsigned int regData = read_Dmc_status_reg( );

    display_debug_message ( regData );

    m_diagDisplayUtil->traceMsg("\n-------------- Check DUT_CLK10 LED Is Off ----------------\n",
				keDCTRACE_ALL);

    MicroSecDelay::wait ( 5000000 );

    m_hdrDisplayedFlag = 0;

    bool test_pass = displayOneCompareResult ( expectedData, regData & mskData );

    switchTesterToDutClock ( );

    if ( test_pass ) {

	regData = read_Dmc_status_reg( );

	test_pass = displayOneCompareResult ( expectedData | 1 << 8,
					      regData & mskData );
    }

    // For the unknown reason, the trunOnDutClock has to be call first, than
    // switchTesterToInternalClk. Otherwise the "Verify Event Triggering" test
    // will be affect. See CR 161081
    turnOnDutClock ( );

    switchTesterToInternalClk ( );

    return ( test_pass ) ? keTR_PASSED : keTR_FAILED;
}

//------------------------------------------------------------------------------
//
unsigned int
CSCDibuDiagDmcDutClkTest::read_Dmc_reg ( unsigned int adrs,
					 unsigned int page )
{

    CSC::Services::BPMSpiInterfaceImp* spiInterface = m_slot9Dibu->getSpiInterfaceImp ( );

    assert ( spiInterface != 0 );

    unsigned int  regData    = 0x0;

    spiInterface->readReg( c_BpmClockModuleNumber, adrs, regData );

    return regData;
}

//------------------------------------------------------------------------------
//
void
CSCDibuDiagDmcDutClkTest::write_Dmc_reg ( unsigned int adrs,
					  unsigned int data,
					  unsigned int page )
{
    CSC::Services::BPMSpiInterfaceImp* spiInterface = m_slot9Dibu->getSpiInterfaceImp ( );

    assert ( spiInterface != 0 );

    spiInterface->writeReg( c_BpmClockModuleNumber, adrs, data );
}

//------------------------------------------------------------------------------
//
unsigned int
CSCDibuDiagDmcDutClkTest::read_Dmc_status_reg ( )
{
    unsigned int  dmc_status_reg = 0x20;

    return read_Dmc_reg( dmc_status_reg );
}

//------------------------------------------------------------------------------
//
void
CSCDibuDiagDmcDutClkTest::clearDmcError ( )
{
    unsigned int  dmc_status_reg = 0x20;

    write_Dmc_reg ( dmc_status_reg, 1 << 8 );
}

//------------------------------------------------------------------------------
//
int
CSCDibuDiagDmcDutClkTest::reset_Dmc_to_default_state ( )
{
    switchTesterToInternalClk ( );

    clearDmcError ( );

    return 1;
}

//------------------------------------------------------------------------------
//
void
CSCDibuDiagDmcDutClkTest::switchTesterToDutClock ( )
{
    unsigned int  dmcRefClkSlct = 0x10 * 4;

    write_Dmc_reg( dmcRefClkSlct, 1 );

    // give it time to lock
    MicroSecDelay::wait ( 1000 );
}

//------------------------------------------------------------------------------
//
void
CSCDibuDiagDmcDutClkTest::switchTesterToInternalClk ( )
{
    unsigned int  dmcRefClkSlct = 0x10 * 4;

    write_Dmc_reg( dmcRefClkSlct, 6 );

    // give it time to lock
    MicroSecDelay::wait ( 1000 );

}

//------------------------------------------------------------------------------
//
int
CSCDibuDiagDmcDutClkTest::setSlot9Cbits ( unsigned int long long  cBitValue,
					  unsigned int            cbitsStartPos,
					  unsigned int            numberOfCbits,
					  unsigned int long long & actualCbitValue)
{
    // turn off all the cbits first
    turnOffCbits ( );

    //*******************************************************************

    //  use Dibu Slot 9 to connect the appropriate relay on the load board

    //*******************************************************************

    m_slot9Dibu->setCBits ( cBitValue, cbitsStartPos, numberOfCbits );

    actualCbitValue = m_slot9Dibu->getCBits ( );


    return 1;
}

//------------------------------------------------------------------------------
//
void
CSCDibuDiagDmcDutClkTest::turnOffCbits ( )
{
    unsigned long long  numberOfCbits = 0x64;
    unsigned long long  cbitsStartPos = 0x0;
    m_slot9Dibu->setCBits ( ~0, cbitsStartPos, numberOfCbits );
}


//------------------------------------------------------------------------------
//
void
CSCDibuDiagDmcDutClkTest::turnOffDutClock ( )
{
    // setting cbit 3 to 0 turns off the 10 mhz dut clock
    unsigned long long  cBitValue     = 0x0;
    unsigned long long  numberOfCBits = 0x1;
    unsigned long long  cBitsStartPos = 0x3;

    unsigned long long readcBits;

    setSlot9Cbits( cBitValue, cBitsStartPos, numberOfCBits, readcBits );

}

//------------------------------------------------------------------------------
//
void
CSCDibuDiagDmcDutClkTest::turnOnDutClock ( )
{
    // setting cbit 3 to 1 turns on the 10 mhz dut clock
    unsigned long long  cBitValue     = 0x1;
    unsigned long long  numberOfCBits = 0x1;
    unsigned long long  cBitsStartPos = 0x3;

    unsigned long long readcBits;

    setSlot9Cbits( cBitValue, cBitsStartPos, numberOfCBits, readcBits );

    static unsigned int delayTime = 1000000;

    MicroSecDelay::wait ( delayTime );

}

//------------------------------------------------------------------------------
//
void
CSCDibuDiagDmcDutClkTest::enableDutClockToDmc ( )
{
    unsigned int dutClkPwerEnable = (1 << 7) | (1 << 6);

    m_slot9Dibu->writeReg ( DibuRefClockStatAdrs, dutClkPwerEnable );

    MicroSecDelay::wait ( 1000 );
}

//------------------------------------------------------------------------------
//
void
CSCDibuDiagDmcDutClkTest::disableDutClockToDmc ( )
{
    unsigned int dutClkPwerDisable = (1 << 7) | (0 << 6);

    m_slot9Dibu->writeReg ( DibuRefClockStatAdrs, dutClkPwerDisable );

    MicroSecDelay::wait ( 1000 );
}

//------------------------------------------------------------------------------
//
void
CSCDibuDiagDmcDutClkTest::turnOnPowerSupplies()
{
    // this is for testing with out the load board.
    m_slot9Dibu->setForceUtilPowerSupplyEnable ( );

    m_slot9Dibu->turnOnSupply ( DibuPowerSupplyP5V,  CSC::DMD::AUTO_OFF );
    m_slot9Dibu->turnOnSupply ( DibuPowerSupplyR5V, CSC::DMD::AUTO_OFF );

    m_DIBUCardImp->turnOnSupply ( DibuPowerSupplyR5V, CSC::DMD::AUTO_OFF );

    // wait until the power turns on and settles
    MicroSecDelay::wait ( 50000 );
}

//------------------------------------------------------------------------------
//
void
CSCDibuDiagDmcDutClkTest::turnOffPowerSupplies()
{
    m_slot9Dibu->turnOffSupply ( DibuPowerSupplyP5V );
    m_slot9Dibu->turnOffSupply ( DibuPowerSupplyR5V );

    m_DIBUCardImp->turnOffSupply ( DibuPowerSupplyR5V );
}

//------------------------------------------------------------------------------
//
void
CSCDibuDiagDmcDutClkTest::setupForAtestRun()
{

    m_D40_Test_System =  isThmbPresent();

    reset_Dmc_to_default_state ( );

    turnOffCbits ( );

    setupResultDisplay ( );

    turnOnPowerSupplies ( );

#   if (0)
    //*****************************************************************
    //* We may have to connect cal bus here, but it is still not
    //* so sure at this time.  -- CWLEE
    //*****************************************************************
    if (m_D40_Test_System) {
        if (m_slot9Dibu->isBpmInterfaceSpi()) {
           BPMSpiInterfaceImp * pBpmSpiInterface;
	   unsigned int	thmbCalRelay = THMB_CAL_RLY0_Adrs - 0x2000;

           pBpmSpiInterface =
             static_cast<BPMSpiInterfaceImp*>(m_slot9Dibu->getBpmInterface ( ));
           pBpmSpiInterface->writeReg(4, thmbCalRelay,     0x00);
           pBpmSpiInterface->writeReg(4, thmbCalRelay + 4, 0x00);
           Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
           int module;
           translator.systemSlot2physicalCageSlot(m_currentSlot, module);
           switch (module) {
	      default:
	      case 0 : pBpmSpiInterface->writeReg(4, thmbCalRelay,   0x003F);
		       break;
	      case 1 : pBpmSpiInterface->writeReg(4, thmbCalRelay,   0x3F00);
		       break;
	      case 2 : pBpmSpiInterface->writeReg(4, thmbCalRelay+4, 0x003F);
		       break;
	      case 3 : pBpmSpiInterface->writeReg(4, thmbCalRelay+4, 0x3F00);
		       break;
	   }
	}
    }
#   endif

}

//------------------------------------------------------------------------------
//
int CSCDibuDiagDmcDutClkTest::cleanup()
{

    // turn off all the cbits first
    turnOffCbits ( );

    // return Dmc to default state
    reset_Dmc_to_default_state ( );

    turnOnDutClock ( );

    disableDutClockToDmc ( );

    turnOffPowerSupplies ( );

    return 1;
}  // end cleanup()


/*------------------------------------------------------------------------------
 *
 *
 */

int
CSCDibuDiagDmcDutClkTest::runTest( )
{
    int taskResult = keTR_NONE;

    m_strStrm << "\t ---------------------------------------------------------------" << endl;
    m_strStrm << "\t     Monitor Dut Clock Connection on DMC through Dibu in " << endl;
    m_strStrm << "\t     Slot " << m_currentSlot << endl;
    m_strStrm << "\t ---------------------------------------------------------------" << endl << endl;


    Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
    int module;
    if (9 != translator.systemSlot2physicalCageSlot(m_currentSlot, module)) {
	m_diagDisplayUtil->traceMsg("This Test Runs On A Dibu In Slot 9 Only!!!!!!!!!  \n");
	return  keTR_NONE;
    }

    if (! isStarBP()) {
	m_diagDisplayUtil->traceMsg("This Test Runs On A Star Back Plane Only!!!!!!!!!  \n");
	return  keTR_NONE;
    }

    if ( m_slot9Dibu->getDIBStatus ( ) == DIB_ABSENT) {
	m_diagDisplayUtil->traceMsg("You Need To Install The DIBLoad Board To Run This Test.!!!");
	return  keTR_NONE;
    }

    setupForAtestRun ( );

    try {
	m_diagDisplayUtil->traceMsg ( m_strStrm, diagTRACE_VERBOSE );

	int testResult1 = checkDmcDutClk_present (  );

        MicroSecDelay::wait(500);

	int testResult2 = checkDmcDutClk_non_present (  );

        if ( testResult1 == keTR_FAILED || testResult2 == keTR_FAILED ) {
            taskResult = keTR_FAILED;
        } else {
            taskResult = keTR_PASSED;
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


/*------------------------------------------------------------------------------
 *
 *
 */

void
CSCDibuDiagDmcDutClkTestWrapper::registerTask()
{
    Register("Dmc Dut Clock Test",
	     keTSKTYPE_DIAGNOSTICS,
	     ((std::string(__FILE__) + std::string(__func__)).c_str()),
	     "REV000",
	     // description:
	     "This test monitors the Dut clock signal connection to Diamond Master Clock module through status register on DMC FPGA. ");

    DeclareTargetType(csc::keInstrumentType_DIBU);

}

/*------------------------------------------------------------------------------
 *
 *
 */
int
CSCDibuDiagDmcDutClkTestWrapper::runTask()
{
    int taskResult = keTR_ABORTED;

    // Get Slot of the board being tested
    int iSlot(0);
    if(!GetTargetLocation(&iSlot))
	{
	    Trace("No slot information provided.\n", keDCTRACE_ALL);
	    return keTR_ABORTED;
	}

    try {

	CSCDibuDiagDmcDutClkTest mo_DmcDutClk(iSlot, this);

	taskResult = mo_DmcDutClk.runTest ( );

    } catch (CSCErrorException  &e)  {
	cerr << e.getMessage().c_str();
	cerr << e.getInternalMessage().c_str();
    } catch (exception  &e)  {
	cerr << e.what() << endl;
    }

    return taskResult;

}

