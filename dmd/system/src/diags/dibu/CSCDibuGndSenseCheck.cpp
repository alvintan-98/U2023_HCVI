/*------------------------------------------------------------------------------
 *   
 *	Test Module:  CSCDibuGndSenseCheck.cpp
 *
 *	Date Created: 12/03/2007
 *
 *	Test Description: 
 *          This test verifies that the Device Interface Load Board (DIB) ground is  
 *          properly connected to Diamond system common ground through the existing 
 *          circuitry on the under test DIBU. A measured value of close to zero volt 
 *          is expected here. The DIB ground sense connection is opened if the measured 
 *          voltage is higher than zero volts.
 *
 *     Test Requirement:
 *
 *          1) DIBU is plugged in at the selected test slot.
 *       
 *          2) DIBUDUT load board is latched on DUT interface side of the tested slot
 *             DIBU.
 *
 *	    3) DIBU instrument is plugged in at BP slot #9.
 *
 *------------------------------------------------------------------------------
 */
#include <cmath>

#include "CSCDibuGndSenseCheck.h"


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
CSCDibuDiagGndSensechks::CSCDibuDiagGndSensechks(int slot, CTaskBase *dcInterface)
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
CSCDibuDiagGndSensechks::~CSCDibuDiagGndSensechks ( )
{

}

//-------------------------------------------------------------------------------------
// 
//
void 
CSCDibuDiagGndSensechks::createSlotSigName(std::string &name, const std::string &sigName)
{
    std::ostringstream  strStream;
    strStream  << m_currentSlot << setw(8) << sigName;
    name = strStream.str ( );
}

//-------------------------------------------------------------------------------------
// 
//
bool
CSCDibuDiagGndSensechks::displayOneVoltageMeasureResult ( double expectedValue,
							  double actualValue )
{
    std::string name;
    createSlotSigName(name, "Force");

    return displayOneCompareResult(  name, "V ",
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
CSCDibuDiagGndSensechks::setupResultDisplay ( )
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
    m_diagDisplayUtil->setDataName ( "Device interface load loard ground sense check" );

    //  inform the display manager 
    // to use alternative header
    m_diagDisplayUtil->setCompareIData3HdrFunc ( 1 );
}

/*------------------------------------------------------------------------------
 *
 *
 */
 
//------------------------------------------------------------------------------


double
CSCDibuDiagGndSensechks::measureVoltage (  unsigned int long long  cBitValue,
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
 
    actualCbitValue = m_slot9Dibu->getCBits ( cbitsStartPos, numberOfCbits );

    //***********************************************************  
   
    /*  Setup Current slot Dibu Cal bus to Star BP Cal bus*/ 
    
    //***********************************************************
   
    m_DIBUCardImp->connectCalBusRly();	
    
    // need to wait until the relays settel
    MicroSecDelay::wait ( 10000 );

    double voltMeasVal = m_dvm->measVoltFH( );

    return voltMeasVal;
}
					   

/* ++++++++++++++++++++++   DIB Ground Sense Line Check  ++++++++++++++++++  */

// Verify ground sense line connection with external DMM. Expect measured 
// voltage around zero volt.

//------------------------------------------------------------------------------
//
int
CSCDibuDiagGndSensechks::checkGndSenseConnect ( )
{
   unsigned long long cBitValue     = 0x0; // 0 closess the relay
   unsigned int  numberOfCBits = 0x1; // turn on only one Cbit line
   unsigned int  cBitsStartPos = 0x2; // Cbit at position 2

   m_diagDisplayUtil->displaySubTitle( "Check Dib Ground Sense Line Connection" );
     
    //***********************************************************  
   
    /*  Setup external DMM for 4Wire Resistance Measurement Mode */ 
    
    //***********************************************************	
   
   // setup DMM for Voltage measurement
   setup_DMM_voltMeasMode( defaultVolt, 1);
			        
   //*******************************************************************  
   
   /*  do the resistance measurement                                   */ 
    
   //*******************************************************************
   
   unsigned long long readcBits;

   // enable Cbit# 2 on DIBU slot#9
					   
   double voltMeasValue = measureVoltage ( cBitValue, cBitsStartPos, numberOfCBits,
					   readcBits);

    m_hdrDisplayedFlag = 0;

    bool oneTestPassed = displayOneCompareResult ( cBitValue, readcBits );

    m_hdrFlag = 0;

    oneTestPassed = displayOneVoltageMeasureResult( m_senseLineXpectedRes, voltMeasValue );

   return ( oneTestPassed) ? 
	keTR_PASSED : keTR_FAILED;
	

}

/* ++++++++++++++++++++++  End Sense Lines Check  ++++++++++++++++++  */

void
CSCDibuDiagGndSensechks::turnOnPowerSupplies( ) 
{
    // this is for testing with out the load board.
    m_slot9Dibu->setForceUtilPowerSupplyEnable ( );

    m_slot9Dibu->turnOnSupply ( DibuPowerSupplyP5V,  CSC::DMD::AUTO_OFF );
    m_slot9Dibu->turnOnSupply ( DibuPowerSupplyR5V, CSC::DMD::AUTO_OFF );

    // wait until the power turns on and settles
    MicroSecDelay::wait ( 50000 );
}

void
CSCDibuDiagGndSensechks::turnOffPowerSupplies( ) 
{
    m_slot9Dibu->turnOffSupply ( DibuPowerSupplyP5V );
    m_slot9Dibu->turnOffSupply ( DibuPowerSupplyR5V );

    m_DIBUCardImp->turnOffSupply ( DibuPowerSupplyR5V );
}

//------------------------------------------------------------------------------
//
void
CSCDibuDiagGndSensechks::setupForAtestRun() 
{

    m_D40_Test_System =  isThmbPresent();
    
    // Currently sets expected voltage measurement at 100milliVolt.
    m_senseLineXpectedRes = 10e-3;

    m_displayStruct.m_highGB    = 10000 ;
    m_displayStruct.m_lowGB     = 1000 ;
    m_displayStruct.m_offsetAdj =  0 ;
    m_displayStruct.m_rngError  =  1 ;
    m_displayStruct.m_fail_cntr =  0 ;

    setupResultDisplay ( );

    // enable cbits at DIBU Slot 9
    m_slot9Dibu->enableCbits();

    turnOnPowerSupplies( );
}

//------------------------------------------------------------------------------
//
void 
CSCDibuDiagGndSensechks::turnOffCbits ( )
{
   unsigned long long  numberOfCbits = 0x64;
   unsigned long long  cbitsStartPos = 0x0;
   m_slot9Dibu->setCBits ( ~0, cbitsStartPos, numberOfCbits );
}

//------------------------------------------------------------------------------
//
int CSCDibuDiagGndSensechks::cleanup() 
{
    // turn off all the cbits first
    turnOffCbits ( );

    m_slot9Dibu->disableCbits();

    m_DIBUCardImp->disconnectCalBusRly();	

    turnOffPowerSupplies( );

    return 1;
}  // end cleanup()


//------------------------------------------------------------------------------
//
int
CSCDibuDiagGndSensechks::runTest( )
{
    int taskResult = keTR_ABORTED;
    
    m_strStrm << "\t ---------------------------------------------------------------" << endl;
    m_strStrm << "\t     Verify Dib Sense Line Connection to System Ground " << endl;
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
	
	//  Ground Sense line checking
	taskResult = checkGndSenseConnect (  );
	
    } catch ( CSC::Diag::MaxFailAbortTestException e ) {
	;
    } catch ( CSC::Diag::AbortTestException e ) {
	taskResult =  keCalDiagAborted;
    } catch ( ... ) {
	taskResult = keCalDiagAborted;
    }

    cleanup ( );

    return taskResult;
}



/*------------------------------------------------------------------------------
 *
 *   Config DMM for Voltage measurement
 */

int
CSCDibuDiagGndSensechks::setup_DMM_voltMeasMode(eVrng vrng, int sample) 
{
 
    m_dvm->confVoltRng(vrng, sample);

    return 1;
}

//------------------------------------------------------------------------------
//
void
CSCDibuDiagGndSensechksWrapper::registerTask()
{
    Register("Star BP DIB LB GND Sense Test",
	     keTSKTYPE_DIAGNOSTICS,
	     ((std::string(__FILE__) + std::string(__func__)).c_str()),
	     "REV000",
	     // description:
	     "Verify proper connection of Star BP Dib Ground Sense lines. for each back plane slot using\n(1) Dibu instrument in each slot,\n(2) a DIBUDUT load board P/N 901-7731-00, and\n(3) a Dibu instrument in slot 9 ");

    DeclareTargetType(csc::keInstrumentType_DIBU);

}

/*------------------------------------------------------------------------------
 *
 *
 */
 
//------------------------------------------------------------------------------
//
int 
CSCDibuDiagGndSensechksWrapper::runTask()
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
    	
        // instantiate CSCDibuDiagsGndSensechks class
	CSCDibuDiagGndSensechks mo_GndSense(iSlot, this);

	taskResult = mo_GndSense.runTest ( );

    } catch (CSCErrorException  &e)  {
	cerr << e.getMessage().c_str();
	cerr << e.getInternalMessage().c_str();
    } catch (exception  &e)  {
	cerr << e.what() << endl;
    }
    
    return taskResult;

}






