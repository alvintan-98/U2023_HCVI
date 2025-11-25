/*------------------------------------------------------------------------------
 *
 *  Test Module:  CSCDibuCalBusLeakagTest.cpp
 *  Date Created: 12/03/2007
 *  
 *  Description:  This test measures the impedance of Diamond system calibration  
 *                bus using external DMM in 4-wire mode. The leakage test will be 
 *                performed in the selected slot using DIBU instrument to connect
 *                system Cal bus to the test device interface board (DIB) which  
 *                houses 10KOhms test resistor. The Cal bus measured resistance
 *                is verified to be within the specified tolerance.
 *
 * Test Requirement: 1) DIBU instrument installed at slot under test.
 *
 *                   2) Test load board DIBUDUT (p/n 901-7731-00).
 *
 *------------------------------------------------------------------------------
 */
 
#include <math.h>

#include <CSCDibuCalBusLeakageTest.h>

// New include file ++++++++++++++++++


// ++++++++++++++++++++++++++++


#include <vector>
#include <utility>

#include <iostream>
#include <string>
#include <sstream>


#include "CSCDibuDiagVerify.h"
#include "testerbus/manager/TesterBusIf.h"

//------------------------------------------------------------------------------
//
using namespace LTXC;
using namespace std;
using namespace csc;
using namespace CSC::DMD;

using namespace CSC::Diag;
using namespace CSC::Services::Dibu;
using namespace CSC::Diag::Dibu;
using LTXC::Cosmos::MicroSecDelay;

/*------------------------------------------------------------------------------
 *
 *
 */

// Constructor
CSCDibuDiagCalbusLeakagechks::CSCDibuDiagCalbusLeakagechks(int slot, CTaskBase *dcInterface) 
    : CSCDibuDiagBaseClass( dcInterface )
{
    init(slot);
    
    m_hdrFlag = 0;

    if ( m_slot9Dibu != 0 && m_slot9Dibu->getDIBStatus ( ) == DIB_PRESENT) {
	createDmmObject ( );
    }
}

/*------------------------------------------------------------------------------
 *
 *
 */
// Destructor
CSCDibuDiagCalbusLeakagechks::~CSCDibuDiagCalbusLeakagechks ( )
{

}

//-------------------------------------------------------------------------------------
// 
//
void 
CSCDibuDiagCalbusLeakagechks::createSlotSigName(std::string &name, const std::string &sigName)
{
    std::ostringstream  strStream;
    strStream  << m_currentSlot << setw(8) << sigName;
    name = strStream.str ( );
}

//-------------------------------------------------------------------------------------
// 
//
bool
CSCDibuDiagCalbusLeakagechks::displayOneResMeasureResult ( double expectedValue,
						    double actualValue )
{
    std::string name;
    createSlotSigName( name, "Force");

    return displayOneCompareResult(  name, "Ohm",
				     m_displayStruct,
				     expectedValue,
				     actualValue,
				     m_hdrFlag,
				     DISP_LOWLIMIT_FLAG | 
				     DISP_HILIMIT_FLAG );
};

//------------------------------------------------------------------------------
//
void
CSCDibuDiagCalbusLeakagechks::setupResultDisplay ( )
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
    m_diagDisplayUtil->setDataName ( "Cal Bus Line Leakage Test" );

    //  inform the display manager 
    // to use alternative header
    m_diagDisplayUtil->setCompareIData3HdrFunc ( 1 );
}

/*------------------------------------------------------------------------------
 *
 *
 */
 
//------------------------------------------------------------------------------
//
double
CSCDibuDiagCalbusLeakagechks::measureResistance ( unsigned int long long  cBitValue,
						  unsigned int            cbitsStartPos,
						  unsigned int            numberOfCbits,
						  unsigned int long long& actualCbitValue)
{
    // turn off all the cbits first
    turnOffCbits ( );

    //***********************************************************  
   
    /*  Setup Current slot Dibu Calbus Force lines to BP Calbus */ 
    
    //***********************************************************
   
    m_slot9Dibu->setCBits ( cBitValue, cbitsStartPos, numberOfCbits );

    actualCbitValue = m_slot9Dibu->getCBits ( cbitsStartPos, numberOfCbits );

    m_DIBUCardImp->connectCalBusRly();	
    
    // need to wait until the relays settel
    MicroSecDelay::wait ( 200 );

    double resMeasVal     =  m_dvm->measRes( );

    return resMeasVal;
}


					   
/* ++++++++++++++++++++++   Cal Bus Line Leakage Check  ++++++++++++++++++  */
//------------------------------------------------------------------------------
//
int
CSCDibuDiagCalbusLeakagechks::checkCalbusLeakage( )
{
   bool    oneTestPassed = true;

/*   Notes: DIBU slot#9 is not needed here. */

   unsigned long long  cBitValue     = 0x0; // 0 closess the relay
   unsigned long long  numberOfCBits = 0x1;
   unsigned long long  cBitsStartPos = 0x4;
   

    			     
   m_diagDisplayUtil->displaySubTitle( "Check Calibration Bus Leakage" );

    //***********************************************************  
   
    /*  Setup external DMM for 4Wire Resistance Measurement Mode */ 
    
    //***********************************************************	
    
   setup_DMM_resMeasMode( four_Wire, tenMOhm, 5);

   //*******************************************************************  
   
   /*  do the resistance measurement                                   */ 
    
   //*******************************************************************
			        
   unsigned long long readcBits;

   double resMeasVal = measureResistance ( cBitValue, cBitsStartPos, numberOfCBits,
					   readcBits );

    m_hdrDisplayedFlag = 0;

    oneTestPassed = displayOneCompareResult ( cBitValue, readcBits );
	
    
   m_hdrFlag = 0;

   oneTestPassed = displayOneResMeasureResult( m_forceLineXpectedRes, resMeasVal );

    return ( oneTestPassed) ? 
	keTR_PASSED : keTR_FAILED;
	
}

/* ++++++++++++++++++++++  End Cal bus Leakage Check  ++++++++++++++++++  */


void
CSCDibuDiagCalbusLeakagechks::turnOnPowerSupplies( ) 
{
    // this is for testing with out the load board.
    m_slot9Dibu->setForceUtilPowerSupplyEnable ( );

    m_slot9Dibu->turnOnSupply ( DibuPowerSupplyP5V,  CSC::DMD::AUTO_OFF );
    m_slot9Dibu->turnOnSupply ( DibuPowerSupplyR5V, CSC::DMD::AUTO_OFF );

    // wait until the power turns on and settles
    MicroSecDelay::wait ( 50000 );
}

void
CSCDibuDiagCalbusLeakagechks::turnOffPowerSupplies( ) 
{
    m_slot9Dibu->turnOffSupply ( DibuPowerSupplyP5V );
    m_slot9Dibu->turnOffSupply ( DibuPowerSupplyR5V );

    m_DIBUCardImp->turnOffSupply ( DibuPowerSupplyR5V );
}


//------------------------------------------------------------------------------
//
void
CSCDibuDiagCalbusLeakagechks::setupForAtestRun( ) 
{

    m_D40_Test_System =  isThmbPresent();
    
    m_forceLineXpectedRes = 10e6;

    m_displayStruct.m_highGB    = 10 ;
    m_displayStruct.m_lowGB     = 10 ;
    m_displayStruct.m_offsetAdj =  0 ;
    m_displayStruct.m_rngError  =  1 ;
    m_displayStruct.m_fail_cntr =  0 ;

    setupResultDisplay ( );

    // enable cbits at DIBU Slot 9
    m_slot9Dibu->enableCbits();

    turnOnPowerSupplies( ) ;

    Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
    int module;
    translator.systemSlot2physicalCageSlot(m_currentSlot, module);
    m_dvm->connectToBucket(module);

}

//------------------------------------------------------------------------------
//
void 
CSCDibuDiagCalbusLeakagechks::turnOffCbits ( )
{
   unsigned long long  numberOfCbits = 0x64;
   unsigned long long  cbitsStartPos = 0x0;
   m_slot9Dibu->setCBits ( ~0, cbitsStartPos, numberOfCbits );
}

//------------------------------------------------------------------------------
//
int CSCDibuDiagCalbusLeakagechks::cleanup() 
{
    // turn off all the cbits first
    turnOffCbits ( );

    m_DIBUCardImp->disconnectCalBusRly();	

    // enable cbits at DIBU Slot 9
    m_slot9Dibu->disableCbits();

    turnOffPowerSupplies( ) ;

    return 1;
}  // end cleanup()


//------------------------------------------------------------------------------
//
int
CSCDibuDiagCalbusLeakagechks::runTest( )
{
    int taskResult = keTR_NONE;
    
    m_strStrm << "\t ---------------------------------------------------------------" << endl;
    m_strStrm << "\t     Verify Star BP Cal Bus lines Leakage of dibu in " << endl;
    m_strStrm << "\t     Slot " << m_currentSlot << endl; 
    m_strStrm << "\t ---------------------------------------------------------------" << endl << endl; 


    if ( 0 == m_slot9Dibu ) {
	m_diagDisplayUtil->traceMsg("You need a Dibu Card In Slot 9 to Run This Test!!!!!!!!!  \n");
	return  keTR_NONE ;
    }

    if (! isStarBP()) {
	m_diagDisplayUtil->traceMsg("This is not a Star Back plane. Test is not run !!!!!!!!!  \n");
	return  keTR_NONE ;
    }

    if ( m_slot9Dibu->getDIBStatus ( ) == DIB_ABSENT ) {
	m_diagDisplayUtil->traceMsg("You Need To Install The DIBLoad Board To Run This Test.!!!");
	return  keTR_NONE;
    }

    if ( 0 == m_dvm ) {
	m_strStrm << endl
		  <<" An external HP digital multi meter was not found." << endl
		  << " You need to connect an HP digital multi meter"
		  << " to the calibration bus." << endl <<endl;
	m_diagDisplayUtil->logOutPut ( m_strStrm, diagTRACE_VERBOSE );
	return  keTR_NONE ;
    }

    setupForAtestRun ( );

    try {
	m_diagDisplayUtil->traceMsg ( m_strStrm, diagTRACE_VERBOSE );
	
	// Cal bus Leakage checking
	taskResult = checkCalbusLeakage(  );

    } catch ( CSC::Diag::MaxFailAbortTestException e ) {
	;
    } catch ( CSC::Diag::AbortTestException e ) {
	taskResult  =  keTR_ABORTED;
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
int
CSCDibuDiagCalbusLeakagechks::setup_DMM_resMeasMode(eWire wrMode, eRrng resRng, int sample) {
 
    m_dvm->confResRng(resRng, sample);

    // this needs to be done after the confResRng. confResRng put it in
    // 4 wire mode.
    m_dvm->setWireMode(wrMode);

    return 1;
}


//------------------------------------------------------------------------------
//
void
CSCDibuDiagCalbusLeakagechksWrapper::registerTask()
{
    Register("Star BP Cal Bus Leakage Test",
	     keTSKTYPE_DIAGNOSTICS,
	     ((std::string(__FILE__) + std::string(__func__)).c_str()),
	     "REV000",
	     // description:
	     "Verify system Cal Bus line leakage\n(1) Dibu instrument in each slot, \n(2) a DIBUDUT load board P/N 901-7731-00. ");

    DeclareTargetType(csc::keInstrumentType_DIBU);

}

/*------------------------------------------------------------------------------
 *
 *
 */
 
//------------------------------------------------------------------------------
//
int 
CSCDibuDiagCalbusLeakagechksWrapper::runTask()
{
    int taskResult = keTR_ABORTED;

    // Check if the Tester equipped with StarBP. The test below is sufficient to
    // help with decision making whether the test proceeds with its execution on Diamond 10.
    // On Diamond40, test for THMB present must also included before proceed with this test execution.

    // Get Slot of the board being tested  
    int iSlot(0);
    if(!GetTargetLocation(&iSlot))
	{
	    Trace("No slot information provided.\n", keDCTRACE_ALL);
	    return keTR_ABORTED;
	}

    try {
    	
        // instantiate CSCDibuDiagsCalbusLeakagechks class
	CSCDibuDiagCalbusLeakagechks mo_CalbusLeakage(iSlot, this);

	taskResult = mo_CalbusLeakage.runTest ( );

    } catch (CSCErrorException  &e)  {
	cerr << e.getMessage().c_str();
	cerr << e.getInternalMessage().c_str();
    } catch (exception  &e)  {
	cerr << e.what() << endl;
    }
    
    return taskResult;

}
