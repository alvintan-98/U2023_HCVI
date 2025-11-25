/*-----------------------------------------------------------------------------
 *
 *
 *
 *
 *
 *-----------------------------------------------------------------------------
 */
#include <math.h>

#include <CSCDibuCalBusTest.h>

// New include file ++++++++++++++++++


// ++++++++++++++++++++++++++++


#include <vector>
#include <utility>
// #include "CSCTHConfigMap.h"

#include <iostream>
#include <string>
#include <sstream>


#include "CSCDibuDiagVerify.h"
#include "testerbus/manager/TesterBusIf.h"

//-----------------------------------------------------------------------------
//
using namespace LTXC;
using namespace std;
using namespace csc;
using namespace CSC::DMD;

using namespace CSC::Diag;
using namespace CSC::Services::Dibu;
using namespace CSC::Diag::Dibu;
using LTXC::Cosmos::MicroSecDelay;

/*-----------------------------------------------------------------------------
 *
 *
 */

// Constructor
CSCDibuDiagCalbuschks::CSCDibuDiagCalbuschks(int slot, CTaskBase * dcInterface)
    : CSCDibuDiagBaseClass( dcInterface )
{
    init(slot);
    
    m_hdrDisplayedFlag = 0;

    if ( m_slot9Dibu != 0 && m_slot9Dibu->getDIBStatus ( ) == DIB_PRESENT) {
	createDmmObject ( );
    }
}



/*-----------------------------------------------------------------------------
 *
 *
 */
// Destructor
CSCDibuDiagCalbuschks::~CSCDibuDiagCalbuschks ( )
{

}

//-----------------------------------------------------------------------------
// 
//
void 
CSCDibuDiagCalbuschks::createSlotSigName(std::string &name, const std::string &sigName)
{
    std::ostringstream  strStream;
    strStream  << m_currentSlot << setw  (8) << sigName;
    name = strStream.str ( );
}

//-----------------------------------------------------------------------------
// 
//
bool
CSCDibuDiagCalbuschks::displayOneResMeasureResult ( double expectedValue,
						    double actualValue )
{
    std::string name;
    createSlotSigName(name, "Force");

    return displayOneCompareResult(  name, "Ohm",
				     m_displayStruct,
				     expectedValue,
				     actualValue,
				     m_hdrDisplayedFlag,
				     DISP_LOWLIMIT_FLAG | 
				     DISP_HILIMIT_FLAG );
};

//-----------------------------------------------------------------------------
//
void
CSCDibuDiagCalbuschks::setupResultDisplay ( )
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
    m_diagDisplayUtil->setDataName ( "Cal Bus Force/Sense Connect" );

    //  inform the display manager 
    // to use alternative header
    m_diagDisplayUtil->setCompareIData3HdrFunc ( 1 );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
 
//-----------------------------------------------------------------------------
//
double
CSCDibuDiagCalbuschks::measureResistance ( unsigned int long long  cBitValue,
					   unsigned int            cbitsStartPos,
					   unsigned int            numberOfCbits,
					   unsigned int long long& actualCbitValue)
{
    // turn off all the cbits first
    turnOffCbits ( );

   //*******************************************************************  
   
   //  use Dibu Slot 9 to connect the appropriate relay on the load board
    
   //*******************************************************************
   
    m_slot9Dibu->setCBits ( cBitValue, cbitsStartPos, numberOfCbits );
 
    actualCbitValue = m_slot9Dibu->getCBits ( cbitsStartPos, numberOfCbits );

    //***********************************************************  
   
    /*  Setup Current slot Dibu Calbus Force lines to BP Calbus */ 
    
    //***********************************************************
   
    m_DIBUCardImp->connectCalBusRly();	
    
    // need to wait until the relays settel
    MicroSecDelay::wait ( 1000 );

    return  m_dvm->measRes( );
}
					   
/* ++++++++++++++++++++++   Force Lines Check  ++++++++++++++++++  */


 // Verify Force Lines connection using two wires configuration
 // Should see 900 ohm resistance.
 
 
//-----------------------------------------------------------------------------
//
CSC::Diag::teDiagResult
CSCDibuDiagCalbuschks::checkCalbusForceConnect ( )
{
   bool    oneTestPassed = true;
   
   unsigned long long  cBitValue     = 0x0; // 0 closess the relay
   unsigned long long  numberOfCBits = 0x1;
   unsigned long long  cBitsStartPos = 0x0;
    			     
   m_diagDisplayUtil->displaySubTitle( "Check Calibration Bus Force Lines" );

    //***********************************************************  
   
    /*  Setup external DMM for 2Wire Resistance Measurement Mode */ 
    
    //***********************************************************	
    
   setup_DMM_resMeasMode( two_Wire, oneKOhm, 1);

   //*******************************************************************  
   
   /*  do the resistance measurement                                   */ 
    
   //*******************************************************************
			        
   unsigned long long readcBits;

   double resMeasVal = measureResistance ( cBitValue, cBitsStartPos, 
					   numberOfCBits, readcBits );

   m_hdrDisplayedFlag = 0;

   oneTestPassed = displayOneCompareResult ( cBitValue, readcBits );
	
    
   m_hdrDisplayedFlag = 0;

   oneTestPassed = displayOneResMeasureResult( m_forceLineXpectedRes, 
					       resMeasVal );

    return ( oneTestPassed) ? 
	keCalDiagPass : keCalDiagFail;
	
}

/* ++++++++++++++++++++++   End Force Lines Checking  ++++++++++++++++++  */



/* ++++++++++++++++++++++   Sense Lines Check  ++++++++++++++++++  */

// Verify sense line connection using 4 wire configuration. Should 
// expect measured resistace around 301 ohms.

//-----------------------------------------------------------------------------
//
CSC::Diag::teDiagResult
CSCDibuDiagCalbuschks::checkCalbusSenseConnect ( )
{
   bool    oneTestPassed = true;
   
   unsigned long long  cBitValue     = 0x0; // 0 closess the relay
   unsigned long long  numberOfCBits = 0x2;
   unsigned long long  cBitsStartPos = 0x0;

   m_diagDisplayUtil->displaySubTitle( "Check Calibration Bus Sense Lines" );
     
    //***********************************************************  
   
    /*  Setup external DMM for 4Wire Resistance Measurement Mode */ 
    
    //***********************************************************	
    
   setup_DMM_resMeasMode( four_Wire, oneKOhm, 1);		     
			        
   //*******************************************************************  
   
   /*  do the resistance measurement                                   */ 
    
   //*******************************************************************
   
   unsigned long long readcBits;

   double resMeasVal = measureResistance ( cBitValue, cBitsStartPos, 
					   numberOfCBits, readcBits );

    m_hdrDisplayedFlag = 0;

   oneTestPassed = displayOneCompareResult ( cBitValue, readcBits );

   m_hdrDisplayedFlag = 0;

   oneTestPassed = displayOneResMeasureResult( m_senseLineXpectedRes, 
					       resMeasVal );

   return ( oneTestPassed) ? 
	keCalDiagPass : keCalDiagFail;
	

}
	


/* ++++++++++++++++++++++  End Sense Lines Check  ++++++++++++++++++  */

//-----------------------------------------------------------------------------
//
void
CSCDibuDiagCalbuschks::turnOnPowerSupplies() 
{
    // this is for testing with out the load board.
    m_slot9Dibu->setForceUtilPowerSupplyEnable ( );

    m_slot9Dibu->turnOnSupply ( DibuPowerSupplyP5V,  CSC::DMD::AUTO_OFF );
    m_slot9Dibu->turnOnSupply ( DibuPowerSupplyR5V, CSC::DMD::AUTO_OFF );

    m_DIBUCardImp->turnOnSupply ( DibuPowerSupplyR5V, CSC::DMD::AUTO_OFF );

    // wait until the power turns on and settles
    MicroSecDelay::wait ( 50000 );
}

void
CSCDibuDiagCalbuschks::turnOffPowerSupplies() 
{
    m_slot9Dibu->turnOffSupply ( DibuPowerSupplyP5V );
    m_slot9Dibu->turnOffSupply ( DibuPowerSupplyR5V );

    m_DIBUCardImp->turnOffSupply ( DibuPowerSupplyR5V );
}

//-----------------------------------------------------------------------------
//
void
CSCDibuDiagCalbuschks::setupForAtestRun() 
{

    m_D40_Test_System =  isThmbPresent();
    
    m_forceLineXpectedRes = 900;

    m_senseLineXpectedRes = m_forceLineXpectedRes / 3;

    m_displayStruct.m_highGB    = 10 ;
    m_displayStruct.m_lowGB     = 10 ;
    m_displayStruct.m_offsetAdj =  0 ;
    m_displayStruct.m_rngError  =  1 ;
    m_displayStruct.m_fail_cntr =  0 ;

    setupResultDisplay ( );

    // enable cbits at DIBU Slot 9
    m_slot9Dibu->enableCbits();

    turnOnPowerSupplies ( );

    Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
    int module;
    translator.systemSlot2physicalCageSlot(m_currentSlot, module);
    m_dvm->connectToBucket(module);

}

//-----------------------------------------------------------------------------
//
void 
CSCDibuDiagCalbuschks::turnOffCbits ( )
{
   unsigned long long  numberOfCbits = 0x64;
   unsigned long long  cbitsStartPos = 0x0;

   m_slot9Dibu->setCBits ( ~0, cbitsStartPos, numberOfCbits );
}

//-----------------------------------------------------------------------------
//
int CSCDibuDiagCalbuschks::cleanup() 
{
    // turn off all the cbits first
    turnOffCbits ( );

    m_slot9Dibu->disableCbits();

    m_DIBUCardImp->disconnectCalBusRly();	

    turnOffPowerSupplies() ;

    return 1;
}  // end cleanup()


//-----------------------------------------------------------------------------
//
int
CSCDibuDiagCalbuschks::runTest( )
{
    int taskResult = keTR_NONE;
 
    CSC::Diag::teDiagResult testResult1 = keCalDiagPass;
    CSC::Diag::teDiagResult testResult2 = keCalDiagPass;

    m_strStrm << "\t ---------------------------------------------------------------" << endl;
    m_strStrm << "\t     Verify Star BP Cal Bus Sense/Force lines of dibu in " << endl;
    m_strStrm << "\t     Slot " << m_currentSlot << endl; 
    m_strStrm << "\t ---------------------------------------------------------------" << endl << endl; 

    if ( 0 == m_slot9Dibu ) {
	m_diagDisplayUtil->traceMsg("You need a Dibu Card In Slot 9 to Run This Test!!!!!!!!!  \n");
	return  keTR_NONE ;
    }

    if (! isStarBP()) {
	m_diagDisplayUtil->traceMsg("This Test Runs On A Star Back Plane Only!!!!!!!!!  \n");
	return  keTR_NONE ;
    }

    if ( m_slot9Dibu->getDIBStatus ( ) == DIB_ABSENT) {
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
	
	// 1) Force line checking
	testResult1 = checkCalbusForceConnect (  );

	MicroSecDelay::wait(500);
	
	// 2) Sense line checking	
	testResult2 = checkCalbusSenseConnect (  );
	
	if ( testResult1 == keCalDiagFail || testResult2 == keCalDiagFail) {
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

/*-----------------------------------------------------------------------------
 *
 *
 */
int
CSCDibuDiagCalbuschks::setup_DMM_resMeasMode(eWire wrMode, eRrng resRng, int sample) {
 
    m_dvm->confResRng(resRng, sample);

    // this needs to be done after the confResRng. confResRng put it in
    // 4 wire mode.
    m_dvm->setWireMode(wrMode);

    return 1;
}


//-----------------------------------------------------------------------------
//
void
CSCDibuDiagCalbuschksWrapper::registerTask()
{
    Register("Star BP Cal Bus Test",
	     keTSKTYPE_DIAGNOSTICS,
	     ((std::string(__FILE__) + std::string(__func__)).c_str()),
	     "REV000",
	     // description:
	     "Verify proper connection of Star BP Cal bus SENSE/FORCE lines for each back plane slot using \n(1) Dibu instrument in each slot,\n(2) a DIBUDUT load board P/N 901-7731-00, and\n(3) a Dibu instrument in slot 9 ");

    DeclareTargetType(csc::keInstrumentType_DIBU);

}

/*-----------------------------------------------------------------------------
 *
 *
 */
//-----------------------------------------------------------------------------
//
int 
CSCDibuDiagCalbuschksWrapper::runTask()
{
    int taskResult = keTR_NONE;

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
    	
        // instantiate CSCDibuDiagsCalbuschks class
	CSCDibuDiagCalbuschks mo_CalBus(iSlot, this);

	taskResult =  mo_CalBus.runTest ( );

    } catch (CSCErrorException  &e)  {
	cerr << e.getMessage().c_str();
	cerr << e.getInternalMessage().c_str();
    } catch (exception  &e)  {
	cerr << e.what() << endl;
    }
    
    return taskResult;

}






