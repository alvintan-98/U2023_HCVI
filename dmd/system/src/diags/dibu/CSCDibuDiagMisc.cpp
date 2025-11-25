/*----------------------------------------------------------------------------
 *
 *
 *
 *
 *
 *----------------------------------------------------------------------------
 */
#include <vector>
#include <string>

#include <stdint.h> // uint64_t
#include <limits.h> 
#include <utility>


#include "CSCDibuDiagMisc.h"


//-----------------------------------------------------------------------------
//
using namespace std;
using namespace csc;
using namespace CSC::DMD;

using namespace CSC::Services;
using namespace CSC::Services::Dibu;
using namespace CSC ::Services::THMB;

using namespace CSC::Diag;
using namespace CSC::Diag::Dibu;

using LTXC::Cosmos::MicroSecDelay;

#define	NEW_FIRMWARE	1

/*----------------------------------------------------------------------------
 *
 *
 */

//----------------------------------------------------------------------------
//
CSCDibuDiagMisc::CSCDibuDiagMisc(unsigned int slot, CTaskBase *dcInterface) 
    : CSCDibuDiagBaseClass( dcInterface )
{
    init(slot);
}

CSCDibuDiagMisc::~CSCDibuDiagMisc ( )
{

}

//-----------------------------------------------------------------------------
//
void
CSCDibuDiagMisc::turnOnPowerSupplies() 
{
    // this is for testing with out the load board.
    m_slot9Dibu->setForceUtilPowerSupplyEnable ( );

    m_slot9Dibu->turnOnSupply ( DibuPowerSupplyP5V,  CSC::DMD::AUTO_OFF );
    m_slot9Dibu->turnOnSupply ( DibuPowerSupplyR5V, CSC::DMD::AUTO_OFF );

    m_DIBUCardImp->turnOnSupply ( DibuPowerSupplyR5V, CSC::DMD::AUTO_OFF );

    // wait until the power turns on and settles
    MicroSecDelay::wait ( 50000 );
}

//-----------------------------------------------------------------------------
//
void
CSCDibuDiagMisc::turnOffPowerSupplies() 
{
    m_slot9Dibu->turnOffSupply ( DibuPowerSupplyP5V );
    m_slot9Dibu->turnOffSupply ( DibuPowerSupplyR5V );

    m_DIBUCardImp->turnOffSupply ( DibuPowerSupplyR5V );
}

//-----------------------------------------------------------------------------
//
void
CSCDibuDiagMisc::cleanup() 
{
    turnOffPowerSupplies ( );
}

//-----------------------------------------------------------------------------
//
void
CSCDibuDiagMisc::setupForAtestRun( ) 
{
    m_diagDisplayUtil->setDisplayAddress( false );

    m_diagDisplayUtil->setDisplayDataName( true );

    m_hdrDisplayedFlag = 0;

    turnOnPowerSupplies ( );
}

//-----------------------------------------------------------------------------
//
void
CSCDibuDiagMisc::setupResultDisplay ( )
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

}

//-----------------------------------------------------------------------------
//
int
CSCDibuDiagMisc::compareAndDisplayOneResult ( unsigned int  expectedValue,
					      unsigned int  readValue,
					      unsigned int  mask )
{
    unsigned int adrs = 0;

    int result = m_diagDisplayUtil->compareAndDisplayExpectData ( expectedValue,
								  readValue,
								  adrs,
								  mask,
								  m_hdrDisplayedFlag );

    reportAtestResult ( CSC::Diag::keCalDiagPass == result );

    return result;
}

//-----------------------------------------------------------------------------
//
void
CSCDibuDiagMisc::compareAndDisplayOneResult ( unsigned int  expectedValue,
					      unsigned int  readValue,
					      unsigned int  mask,
					      bool&         testPassed )
{
    if ( compareAndDisplayOneResult ( expectedValue, readValue, mask )
	 == keCalDiagFail ) testPassed = false;
}

//-----------------------------------------------------------------------------
//
teTaskResult 
CSCDibuDiagMisc::check400MhzClock ( )
{
    teTaskResult testResult = keTR_PASSED;

    m_diagDisplayUtil->setDataName( "400Mhz Clock" );

    // enable the 400MHz clock to the dut board
    m_DIBUCardImp->writeReg( DibuRefClockStatAdrs, 0x3 );

    csc::UINT32 clock400StatReg;

    m_DIBUCardImp->readReg( DibuIcClock400StatAdrs, clock400StatReg );

    m_diagDisplayUtil->traceMsg("\n-------------- Check CLK400 LED Is On ----------------\n", 
				keDCTRACE_ALL);

    MicroSecDelay::wait ( 5000000 );

    // until the dibu fpga is fixed set the mask to 0
    unsigned int mask = 0; // DibuIcClock400Present;
    if ( compareAndDisplayOneResult( DibuIcClock400Present,
				     clock400StatReg,
				     mask ) == keCalDiagFail) {
	testResult = keTR_FAILED;
    }

    return testResult;
}

//-----------------------------------------------------------------------------
//
teTaskResult 
CSCDibuDiagMisc::check10MhzClock ( )
{
    teTaskResult testResult = keTR_PASSED;

    m_diagDisplayUtil->setDataName( "10Mhz Clock" );

    // enable the 10MHz clock to the dut board
    m_DIBUCardImp->writeReg( DibuRefClockStatAdrs, 0x618 );

    csc::UINT32 clock10StatReg;

    m_DIBUCardImp->readReg( DibuRefClockStatAdrs, clock10StatReg );

    int clock10Present = (clock10StatReg & DibuIcClock10Present) >> 11;

    m_diagDisplayUtil->traceMsg("\n-------------- Check CLK10 LED Is On ----------------\n", 
				keDCTRACE_ALL);

    MicroSecDelay::wait ( 5000000 );

    if ( compareAndDisplayOneResult( 1, clock10Present, 
				     0x1 ) == keCalDiagFail ) {
	testResult = keTR_FAILED;
    }

    // disable the 10Mhz to the DUT board
    m_DIBUCardImp->writeReg( DibuRefClockStatAdrs, 0x410 );

    return testResult;
}

//-----------------------------------------------------------------------------
//
int 
CSCDibuDiagMisc::runClockTest( )
{
    int taskResult = keTR_NONE;
 
    if ( 9 != m_currentSlot ) {
	m_diagDisplayUtil->traceMsg("This Test Runs On A Dibu In Slot 9 Only!!!!!!!!!  \n");
	return  keTR_NONE;
    }

    setupForAtestRun ( );
     
    try {

	
	m_diagDisplayUtil->displaySubTitle ( "Tester 400Mhz And 10Mz Checker");

	teTaskResult testResult1 = check400MhzClock ( );

	teTaskResult testResult2 = check10MhzClock ( );

	taskResult = testResult1 == keTR_PASSED ? testResult2 : testResult1;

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

//-----------------------------------------------------------------------------
//
int 
CSCDibuDiagMisc::runCalGaurdTest( )
{
    int taskResult = keTR_NONE;
 
    if ( 9 != m_currentSlot ) {
	m_diagDisplayUtil->traceMsg("This Test Runs On A Dibu In Slot 9 Only!!!!!!!!!  \n");
	return  keTR_NONE;
    }

    if ( m_slot9Dibu->getDIBStatus ( ) == DIB_ABSENT) {
	m_diagDisplayUtil->traceMsg("You Need To Install The DIBLoad Board To Run This Test.!!!");
	return  keTR_NONE;
    }

    m_DIBUCardImp->connectCalBusRly();	

    m_diagDisplayUtil->traceMsg("\n-------------- Check Continuity between"
				"TP GRD_H to Cal Bus Molex Connector Pin 4 ----------------\n", 
				keDCTRACE_ALL);

    m_diagDisplayUtil->traceMsg("\n-------------- Check Continuity between" 
				"TP GRD_L to Cal Bus Molex Connector Pin 2 ----------------\n", 
				keDCTRACE_ALL);

    MicroSecDelay::wait ( 30000000 );
    
    m_DIBUCardImp->disconnectCalBusRly( );

    return taskResult;
}


//-----------------------------------------------------------------------------
//
struct  BpmThmbRegs { 
    std::string regName; 
    unsigned int wrModule; unsigned int wrAdrs; unsigned int wrData; unsigned int clearData;
    unsigned int rdModule; unsigned int rdAdrs; unsigned int expectedData;
    unsigned int mask;
};

const unsigned int c_ThmbBuckFaultAdrs     = THMB_BKT_FAULTS_Adrs  - 0x2000;
const unsigned int c_ThmbBuckUtilPwrEnAdrs = THMB_UTIL_PWR_EN_Adrs - 0x2000;
const unsigned int c_ThmbSysCsrAdrs        = THMB_SYS_CSR_Adrs     - 0x2000;

const unsigned int c_BpmFaultCsrAdrs   = 0x002C;
const unsigned int c_BpmGenCsrAdrs     = 0x000C;
const unsigned int c_BpmUtilPwrEnAdrs  = 0x0028;

#if (!NEW_FIRMWARE)
BpmThmbRegs bpmThmbRegs[4 ][5 ] = {
#else   // !NEW_FIRMWARE
BpmThmbRegs bpmThmbRegs[4 ][4 ] = {
#endif  //!NEW_FIRMWARE
  // module 0
  {
    // Bucket fault flag will be detect for bucket 0 only
    { "Bucket Fault",
      c_BpmThmbModuleNumber,    c_ThmbBuckFaultAdrs, 0xC00, 0x800,
      c_BpmBucketAMobuleNumber, c_BpmFaultCsrAdrs,   0x004, 0x004
    },
    { "Bucket Spare Pin",
      c_BpmThmbModuleNumber,    c_ThmbSysCsrAdrs,    0x8C40, 0x8C00,
      c_BpmBucketAMobuleNumber, c_BpmGenCsrAdrs,     0x0100, 0x0100 
    },
#   if (!NEW_FIRMWARE)
    { "Bucket Util Power Enable",
      c_BpmThmbModuleNumber,    c_ThmbBuckUtilPwrEnAdrs, 0x011, 0x10,
      c_BpmBucketAMobuleNumber, c_BpmUtilPwrEnAdrs,      0x20,  0x20 
    },
#   endif  // NEW_FIRMWARE
    // Buck power good test has zero information at this time.
    { "Bucket Temp Fault", 
      c_BpmBucketAMobuleNumber, c_BpmFaultCsrAdrs,   0xC00,      0x800,
      c_BpmThmbModuleNumber,    c_ThmbBuckFaultAdrs, 0x20 << 0 , 0x20 << 0
    },
    { "Bucket Power Fault",
      c_BpmBucketAMobuleNumber, c_BpmFaultCsrAdrs,   0x300,     0x200,
      c_BpmThmbModuleNumber,    c_ThmbBuckFaultAdrs, 0x2 << 0 , 0x2 << 0 
    },
  },

  // module 1
  {
    // Bucket fault flag will be detect for bucket 0 only, dummy record
    { "Bucket Fault",
      c_BpmInvalidModuleNumber, c_ThmbBuckFaultAdrs, 0xC00, 0x800,
      c_BpmBucketAMobuleNumber, c_BpmFaultCsrAdrs,   0x004, 0x004
    },
    { "Bucket Spare Pin",
      c_BpmThmbModuleNumber,      c_ThmbSysCsrAdrs,  0x9480, 0x9400,
      c_BpmBucketAMobuleNumber+1, c_BpmGenCsrAdrs,   0x0100,  0x0100 
    },
#   if (!NEW_FIRMWARE)
    { "Bucket Util Power Enable",
      c_BpmThmbModuleNumber,      c_ThmbBuckUtilPwrEnAdrs, 0x012, 0x10,
      c_BpmBucketAMobuleNumber+1, c_BpmUtilPwrEnAdrs,      0x20,  0x20
    },
#   endif  // NEW_FIRMWARE
    { "Bucket Temp Fault", 
      c_BpmBucketAMobuleNumber+1, c_BpmFaultCsrAdrs,   0xC00,     0x800,
      c_BpmThmbModuleNumber,      c_ThmbBuckFaultAdrs, 0x20 << 1, 0x20 << 1
    },
    { "Bucket Power Fault", 
      c_BpmBucketAMobuleNumber+1, c_BpmFaultCsrAdrs,   0x300,    0x200,
      c_BpmThmbModuleNumber,      c_ThmbBuckFaultAdrs, 0x2 << 1, 0x2 << 1
    },
  },

  // module 2
  {
    // Bucket fault flag will be detect for bucket 0 only, dummy record
    { "Bucket Fault",
      c_BpmInvalidModuleNumber, c_ThmbBuckFaultAdrs, 0xC00, 0x800,
      c_BpmBucketAMobuleNumber, c_BpmFaultCsrAdrs,   0x004, 0x004
    },
    { "Bucket Spare Pin",
      c_BpmThmbModuleNumber,      c_ThmbSysCsrAdrs,  0xA500, 0xA400,
      c_BpmBucketAMobuleNumber+2, c_BpmGenCsrAdrs,   0x0100,  0x0100 
    },
#   if (!NEW_FIRMWARE)
    { "Bucket Util Power Enable",
      c_BpmThmbModuleNumber,      c_ThmbBuckUtilPwrEnAdrs, 0x014, 0x10,
      c_BpmBucketAMobuleNumber+2, c_BpmUtilPwrEnAdrs,      0x20,  0x20 
    },
#   endif  // NEW_FIRMWARE
    { "Bucket Temp Fault", 
      c_BpmBucketAMobuleNumber+2, c_BpmFaultCsrAdrs,   0xC00,      0x800,
      c_BpmThmbModuleNumber,      c_ThmbBuckFaultAdrs, 0x20 << 2 , 0x20 << 2
    },
    { "Bucket Power Fault", 
      c_BpmBucketAMobuleNumber+2, c_BpmFaultCsrAdrs,   0x300,    0x200,
      c_BpmThmbModuleNumber,      c_ThmbBuckFaultAdrs, 0x2 << 2, 0x2 << 2
    },
  },

  // module 3
  {
    // Bucket fault flag will be detect for bucket 0 only, dummy record
    { "Bucket Fault",
      c_BpmInvalidModuleNumber, c_ThmbBuckFaultAdrs, 0xC00, 0x800,
      c_BpmBucketAMobuleNumber, c_BpmFaultCsrAdrs,   0x004, 0x004
    },
    { "Bucket Spare Pin",
      c_BpmThmbModuleNumber,      c_ThmbSysCsrAdrs,  0xC600, 0xC400,
      c_BpmBucketAMobuleNumber+3, c_BpmGenCsrAdrs,   0x0100, 0x0100
    },
#   if (!NEW_FIRMWARE)
    { "Bucket Util Power Enable",
      c_BpmThmbModuleNumber,      c_ThmbBuckUtilPwrEnAdrs, 0x018, 0x10,
      c_BpmBucketAMobuleNumber+3, c_BpmUtilPwrEnAdrs,      0x20,  0x20 
    },
#   endif  // NEW_FIRMWARE
    { "Bucket Temp Fault", 
      c_BpmBucketAMobuleNumber+3, c_BpmFaultCsrAdrs,   0xC00,     0x800,
      c_BpmThmbModuleNumber,      c_ThmbBuckFaultAdrs, 0x20 << 3, 0x20 << 3 
    },
    { "Bucket Power Fault", 
      c_BpmBucketAMobuleNumber+3, c_BpmFaultCsrAdrs,   0x300,    0x200,
      c_BpmThmbModuleNumber,      c_ThmbBuckFaultAdrs, 0x2 << 3, 0x2 << 3
    },
  },
};


//-----------------------------------------------------------------------------
//
void
CSCDibuDiagMisc::testOneModuleBpmThmbConnection ( bool&        testPassed,
						  unsigned int moduleNum)
{

    unsigned int versionInfo;

    unsigned int numOfEntry = sizeof (bpmThmbRegs[ moduleNum ]) / sizeof ( BpmThmbRegs ); 

    std::vector<BpmThmbRegs> bpmdThmbRegVec ( &bpmThmbRegs[moduleNum][ 0 ],
					      &bpmThmbRegs[moduleNum][ numOfEntry ] );

    CSC::Services::BPMSpiInterfaceImp* bpmSpi = m_DIBUCardImp->getSpiInterfaceImp ( );


    if (bpmSpi->getVersionInfo (moduleNum, versionInfo ) == false) {
       return;
    }

    std::vector<BpmThmbRegs>::iterator itor = bpmdThmbRegVec.begin ( );

    for (  ; itor != bpmdThmbRegVec.end ( ) ; itor++ ) {
	    
        if (itor->wrModule == c_BpmInvalidModuleNumber) {
           continue;
        }

	stringstream regName;
	    
	regName << "M:" << moduleNum << " " << itor->regName;

	// inform the display manager 
	// what the name of the data is
	m_diagDisplayUtil->setDataName ( regName.str ( ) );

        // There is extra write locking system for temperature fault forcing.
        if (itor->regName == "Bucket Temp Fault") {
	   unsigned int	version_info;
           m_DIBUCardImp->getBpmVersionInfo(itor->wrModule, version_info);
           if (version_info <= 0x0192) continue;
           bpmSpi->writeReg(itor->wrModule,c_BpmSyncAdrs,c_BPM_SYNC_TEMP_FAULT);
        }
	bpmSpi->writeReg( itor->wrModule, itor->wrAdrs, itor->wrData );

	unsigned int readData;

	bpmSpi->readReg( itor->rdModule, itor->rdAdrs, readData );

	compareAndDisplayOneResult( itor->expectedData, readData, 
				    itor->mask, testPassed ) ;

        // There is extra write locking system for temperature fault forcing.
        if (itor->regName == "Bucket Temp Fault") {
           bpmSpi->writeReg(itor->wrModule,c_BpmSyncAdrs,c_BPM_SYNC_TEMP_FAULT);
        }
	bpmSpi->writeReg( itor->wrModule, itor->wrAdrs, itor->clearData );

	bpmSpi->readReg( itor->rdModule, itor->rdAdrs, readData );

	compareAndDisplayOneResult( ~itor->expectedData, readData, 
				    itor->mask, testPassed ) ;
    }
}

//-----------------------------------------------------------------------------
//
teTaskResult
CSCDibuDiagMisc::testBpmThmbConnection ( )
{
    bool testPassed = true;

    setupResultDisplay ( );

	unsigned int moduleNum = 0;	// Only module 0 for now on hardware.
	testOneModuleBpmThmbConnection ( testPassed, moduleNum);

    return  testPassed ? keTR_PASSED : keTR_FAILED;
}

//-----------------------------------------------------------------------------
//
int
CSCDibuDiagMisc::runBpmThmbCommunication( )
{
    int taskResult = keTR_NONE;
 
    if ( 9 != m_currentSlot ) {
	m_diagDisplayUtil->traceMsg("This Test Runs On A Dibu In Slot 9 Only!!!!!!!!!  \n");
	return  keTR_NONE;
    }

    if ( false == isThmbPresent( ) ) {
	m_diagDisplayUtil->traceMsg("This Test Runs On A D40 With a THMB Only!!!!!!!!!  \n");
	return  keTR_NONE;
    }

    m_strStrm << "\t ---------------------------------------------------------------" << endl;
    m_strStrm << "\t     Verify the Connection Between The BPM and THMB " << endl;
    m_strStrm << "\t ---------------------------------------------------------------" << endl << endl;

    try {

	m_diagDisplayUtil->traceMsg ( m_strStrm, diagTRACE_VERBOSE );

	taskResult = testBpmThmbConnection ( );

    } catch ( CSC::Diag::MaxFailAbortTestException e ) {
	;
    } catch ( CSC::Diag::AbortTestException e ) {
	taskResult = keTR_ABORTED;
    } catch ( ... ) {
	taskResult = keTR_ABORTED;
    }

    return taskResult;
}

/*-----------------------------------------------------------------------------
 *
 *
 */

//-----------------------------------------------------------------------------
//
void
CSCDibuDiagMiscWrapper::registerTask()
{
    Register("400Mhz and 10Mhz Clock Test",
	     keTSKTYPE_DIAGNOSTICS,
	     ((std::string(__FILE__) + std::string(__func__)).c_str()),
	     "REV000",
	     // description:
	     "This diag checks if the 10Mz And 400MHZ Clocks are present");

    DeclareTargetType(csc::keInstrumentType_DIBU);

}

//-----------------------------------------------------------------------------
//
int 
CSCDibuDiagMiscWrapper::runTask()
{
    int taskResult = keTR_NONE;

    // Get Slot of the board being tested  
    int iSlot(0);
    if(!GetTargetLocation(&iSlot))
	{
	    Trace("No slot information provided.\n", keDCTRACE_ALL);
	    return keTR_ABORTED;
	}

    try {
    	
	CSCDibuDiagMisc miscDiag(iSlot, this);

	taskResult =  miscDiag.runClockTest ( );

    } catch (CSCErrorException  &e)  {
	cerr << e.getMessage().c_str();
	cerr << e.getInternalMessage().c_str();
    } catch (exception  &e)  {
	cerr << e.what() << endl;
    }
    
    return taskResult;

}

/*-----------------------------------------------------------------------------
 *
 *
 */

//-----------------------------------------------------------------------------
//
void
CSCDibuDiagCalBusGardTestWrapper::registerTask()
{
    Register("Cal Bus Guard Continuity Test",
	     keTSKTYPE_DIAGNOSTICS,
	     ((std::string(__FILE__) + std::string(__func__)).c_str()),
	     "REV000",
	     // description:
	     "Check The Continuity of The Cal Bus Guard.");

    DeclareTargetType(csc::keInstrumentType_DIBU);

}

//-----------------------------------------------------------------------------
//
int 
CSCDibuDiagCalBusGardTestWrapper::runTask()
{
    int taskResult = keTR_NONE;

    // Get Slot of the board being tested  
    int iSlot(0);
    if(!GetTargetLocation(&iSlot))
	{
	    Trace("No module/slot information provided.\n", keDCTRACE_ALL);
	    return keTR_ABORTED;
	}

    try {
    	
	CSCDibuDiagMisc miscDiag(iSlot, this);

	taskResult =  miscDiag.runCalGaurdTest ( );

    } catch (CSCErrorException  &e)  {
	cerr << e.getMessage().c_str();
	cerr << e.getInternalMessage().c_str();
    } catch (exception  &e)  {
	cerr << e.what() << endl;
    }
    
    return taskResult;

}


/*-----------------------------------------------------------------------------
 *
 *
 */


//-----------------------------------------------------------------------------
//
void
CSCDibuDiagBpmThmbCommunicationWrapper::registerTask()
{
    Register("Test BPM And THMB Communication",
	     keTSKTYPE_DIAGNOSTICS,
	     ((std::string(__FILE__) + std::string(__func__)).c_str()),
	     "REV000",
	     // description:
	     "Check The Commnunication between the BPM and THMB");

    DeclareTargetType(csc::keInstrumentType_DIBU);

}

//-----------------------------------------------------------------------------
//
int 
CSCDibuDiagBpmThmbCommunicationWrapper::runTask()
{
    int taskResult = keTR_NONE;

    // Get Slot of the board being tested  
    int iSlot(0);
    if(!GetTargetLocation(&iSlot))
	{
	    Trace("No module/slot information provided.\n", keDCTRACE_ALL);
	    return keTR_ABORTED;
	}

    try {
    	
	CSCDibuDiagMisc miscDiag(iSlot, this);

	taskResult =  miscDiag.runBpmThmbCommunication ( );

    } catch (CSCErrorException  &e)  {
	cerr << e.getMessage().c_str();
	cerr << e.getInternalMessage().c_str();
    } catch (exception  &e)  {
	cerr << e.what() << endl;
    }
    
    return taskResult;

}

