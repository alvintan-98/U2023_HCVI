#include <iostream>


#include <vector>
#include <utility>

#include "CSCDibuDiagBpmVerify.h"
#include <string>
#include "testerbus/manager/TesterBusIf.h"

using namespace LTXC;
using namespace std;
using namespace CSC::Services::Dibu;
using namespace CSC::Diag::Dibu;
using namespace CSC::DMD;
 

/**************************************************************
 *
 *
 */
CSCDibuDiagBpmVerify::CSCDibuDiagBpmVerify(int slot, CTaskBase *dcInterface)
    : CSCDibuDiagBaseClass( dcInterface )

{
    Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
    translator.systemSlot2physicalCageSlot(slot, m_currentModule);
    init(slot);

    m_testsToRun =  testVersionInfo | testFailMask | testFailGroup;
	m_dcInterface = dcInterface;
}


/**************************************************************
 *
 *
 */
CSCDibuDiagBpmVerify::~CSCDibuDiagBpmVerify()
{
  
}

/**************************************************************
 *
 *
 */
bool
CSCDibuDiagBpmVerify::canRunFailMaskTest ( unsigned int slot )
{
    Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
    int module;
    if (translator.systemSlot2physicalCageSlot(slot, module) != 9) return false;

    DIBUCardImp *dibuCardImp = m_DIBUType->getDibuCardImpBySlot(m_currentSlot);
    return dibuCardImp->getBpmType ( ) == CSC::Services::ebpmVer1;
}

/**************************************************************
 *
 *
 */
bool
CSCDibuDiagBpmVerify::canRunFailGroupTest ( unsigned int slot )
{
    Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
    int module;
    if (translator.systemSlot2physicalCageSlot(slot, module) != 9) return false;

    DIBUCardImp *dibuCardImp = m_DIBUType->getDibuCardImpBySlot(m_currentSlot);
    return dibuCardImp->getBpmType ( ) == CSC::Services::ebpmVer1;
}

/**************************************************************
 *
 *
 */
void CSCDibuDiagBpmVerify::reportTestStatus ( const std::string& testName,
					      bool               oneTestPassed,
					      bool&              overAllTestPassed )
{
    m_strStrm << "  " << testName << (oneTestPassed ? " passed" : " failed") << endl;

    if (  false == oneTestPassed ) overAllTestPassed = false;

    m_diagDisplayUtil->traceMsg ( m_strStrm, diagTRACE_TERSE );
}

/**************************************************************
 *
 *
 */
void CSCDibuDiagBpmVerify::verifyVersionInfo ( bool& overAllTestPassed )
{
    m_diagDisplayUtil->traceMsg ( "\nBack Plain Mezzanine Version ", diagTRACE_VERBOSE );

     unsigned int versionInfo;

     m_DIBUType->getBpmVersionInfo ( m_currentModule, versionInfo );

     m_strStrm << endl 
	       << "Revision = " << ( (versionInfo >> 12 ) & 0x0F ) << endl
	       << "Version  = " << ( (versionInfo >>  4 ) & 0xFF ) << endl
	       << "Build    = " << ( (versionInfo >>  0 ) & 0x0F ) << endl;
    
     reportTestStatus ( "Version Info", true, overAllTestPassed );
}

/**************************************************************
 *
 *
 */
void CSCDibuDiagBpmVerify::getAllFailMask ( unsigned int& failMask )
{
    failMask = 0;
    unsigned int slotFailMask = 1;
    for ( int slot = 0 ; slot <=9 ; ++slot , slotFailMask <<= 1 ) {
	bool failMaskSet = false;
	m_DIBUType->getBpmInstrumentFailMask( m_currentModule, slot,
					      failMaskSet );

	if ( failMaskSet ) failMask |= slotFailMask;
    }
	
}

/**************************************************************
 *
 *
 */
void CSCDibuDiagBpmVerify::verifySetFailMaskTrue ( int test_id, bool& overAllTestPassed )
{
    std::vector<unsigned int> vSlots;
    for ( int slot = 0 ; slot <= 9; ++slot ) vSlots.push_back ( slot );

    // clear all the masks
    m_DIBUType->setBpmInstrumentFailMask( m_currentModule, vSlots, false );

    unsigned int failMask     = 0;
    unsigned int expectedMask = 0;

    for ( int slot = -1 ; slot <= 9 ; ++slot ) {

	if ( slot >= 0 ) {
	    m_DIBUType->setBpmInstrumentFailMask( m_currentModule, slot, true );
	    expectedMask |= ( 1 << slot);
	}

	getAllFailMask ( failMask );

	if ( false == displayOneCompareResultOSI ( test_id, m_currentSlot, 0, "Fail Mask True", expectedMask, failMask))
	{
	    overAllTestPassed = false;
	}

	test_id += 10;

    }
}

/**************************************************************
 *
 *
 */
void CSCDibuDiagBpmVerify::verifySetFailMaskFalse ( int test_id, bool& overAllTestPassed )
{
    std::vector<unsigned int> vSlots;
    for ( int slot = 0 ; slot <= 9; ++slot ) vSlots.push_back ( slot );

    // clear all the masks
    m_DIBUType->setBpmInstrumentFailMask( m_currentModule, vSlots, true );

    unsigned int failMask     = 0x000;
    unsigned int expectedMask = 0x3FF;

    for ( int slot = 10 ; slot >= 0 ; --slot ) {

		if ( slot <= 9 ) m_DIBUType->setBpmInstrumentFailMask( m_currentModule, 
							       static_cast<unsigned int>(slot), false );

		getAllFailMask ( failMask );

		expectedMask &= ~( 1 << slot);

		if ( false == displayOneCompareResultOSI ( test_id, m_currentSlot, 0, "Fail Mask False", expectedMask, failMask))
		{
	    	overAllTestPassed = false;
		}
		test_id += 10;

    }
}

/**************************************************************
 *
 *
 */
void CSCDibuDiagBpmVerify::verifyFailMask ( bool& overAllTestPassed )
{
    bool oneTestPassed = true;

    verifySetFailMaskFalse ( 0, oneTestPassed );
    verifySetFailMaskTrue (  300, oneTestPassed );
	
    reportTestStatus ( "BPM fail mask ", oneTestPassed,
		       overAllTestPassed );
}


/**************************************************************
 *
 *
 */
void CSCDibuDiagBpmVerify::getAllFailGroup ( std::vector<unsigned int>& failGroup )
{
    for ( unsigned int slot = 0 ; slot <= 9; ++slot ) {

	unsigned int oneSlotFailGroup = 0xFFFF;

	m_DIBUType->getBpmInstrumentFailGroup( m_currentModule, slot,
					       oneSlotFailGroup );

	failGroup.push_back ( oneSlotFailGroup );

    }
}

/**************************************************************
 *
 *
 */
void CSCDibuDiagBpmVerify:: verifyWalkFailGroup ( int  test_id, bool& overAllTestPassed )
{
    std::vector<unsigned int> vSlots;
    std::vector<unsigned int> expectedFailGroup;

    for ( unsigned int slot = 0 ; slot <= 9; ++slot ) {
	vSlots.push_back ( slot );
	expectedFailGroup.push_back( 0 );
    }

    // set all the slots in fail group 0
    m_DIBUType->setBpmInstrumentFailGroup( m_currentModule, vSlots, 0 );

    for ( int slot = 10 ; slot >= 0 ; --slot ) {

	if ( slot != 10 ) {
	    m_DIBUType->setBpmInstrumentFailGroup( m_currentModule, slot, 
						   static_cast<unsigned int>(slot + 1));
	    expectedFailGroup[ slot ] = slot + 1;
	}

	std::vector<unsigned int> actualFailGroup;
	getAllFailGroup ( actualFailGroup );

	assert ( actualFailGroup.size ( ) == expectedFailGroup.size ( ) );

	std::vector<unsigned int>::iterator actualItor = actualFailGroup.begin ( );
	std::vector<unsigned int>::iterator expectItor = expectedFailGroup.begin ( );

	for (  ; actualItor != actualFailGroup.end ( ); ++actualItor, ++expectItor ) {
		if ( false == displayOneCompareResultOSI ( test_id, m_currentSlot, 0, "Walk Fail Group", *expectItor, *actualItor))
		{
			overAllTestPassed = false;
	    }
		test_id += 2;
	}

    }

}

/**************************************************************
 *
 *
 */
void CSCDibuDiagBpmVerify:: verifyAllFailGroup ( int test_id, bool& overAllTestPassed )
{

    std::vector<unsigned int> vSlots;

    for ( int slot = 0 ; slot <= 9; ++slot ) {
	vSlots.push_back ( slot );
    }

    for ( int failGroup = 0 ; failGroup <= 15 ; ++failGroup ) {

	m_DIBUType->setBpmInstrumentFailGroup( m_currentModule, vSlots,
					       failGroup);

	std::vector<unsigned int> actualFailGroup;
	getAllFailGroup ( actualFailGroup );

	std::vector<unsigned int>::iterator actualItor = actualFailGroup.begin ( );

	for ( ; actualItor != actualFailGroup.end ( ) ; ++actualItor ) {
		if ( false == displayOneCompareResultOSI ( test_id, m_currentSlot, 0, "All Fail Group", failGroup, *actualItor))
		{
		overAllTestPassed = false;
	    }
		test_id += 2;
	}
    }

}

/**************************************************************
 *
 *
 */
void CSCDibuDiagBpmVerify::verifyFailGroup ( bool& overAllTestPassed )
{
//    m_diagDisplayUtil->traceMsg ( "\nVerify Back Plain Mezannine Fail Group \n\n", 
//				   diagTRACE_VERBOSE );

//    m_diagDisplayUtil->displayExpectDataHeader ( );

    bool oneTestPassed = true;

    verifyAllFailGroup ( 0, oneTestPassed );
    verifyWalkFailGroup ( 300, oneTestPassed );

//  reportTestStatus ( "BPM fail group ", oneTestPassed,
//		       overAllTestPassed );
}

/**************************************************************
 *
 *
 */
void CSCDibuDiagBpmVerify::initForAtestRun ( )
{
    m_DIBUType->initInstruments ( );
    m_diagDisplayUtil->setDisplayAddress ( false );
}


/**************************************************************
 *
 *
 */
void CSCDibuDiagBpmVerify::cleanup ( )
{
    m_DIBUType->initInstruments ( );
}

/**************************************************************
 *
 *
 */
void CSCDibuDiagBpmVerify::setTestToRun ( unsigned int testsToRun )
{
    m_testsToRun = testsToRun;
}

/**************************************************************
 *
 *
 */
int
CSCDibuDiagBpmVerify::runTest( )
{
    int taskResult = keTR_NONE;

    if ( m_DIBUType->isBpmAccessable ( m_currentModule ) == false ) {
	m_strStrm << endl << "The Back Plane Mezannine is not accessable " << endl << endl;
	m_diagDisplayUtil->traceMsg ( m_strStrm, diagTRACE_TERSE );
	return keTR_NONE;
    }

    try {

	bool testPassed = true;

	initForAtestRun ( );

	if ( m_testsToRun & testVersionInfo ) verifyVersionInfo ( testPassed );

	if ( m_testsToRun & testFailMask ) {
	    if (  false == canRunFailGroupTest ( m_currentSlot ) ) {
			m_dcInterface->m_dlog->DLogTestMessage(1, "For Bused backplane only and DIBU must be on slot 9.");
	       return keTR_NONE;
	    }
	    verifyFailMask ( testPassed );
	}

	if ( m_testsToRun & testFailGroup ) {
	    if (  false == canRunFailMaskTest ( m_currentSlot ) ) {
			m_dcInterface->m_dlog->DLogTestMessage(1, "For Bused backplane only and DIBU must be on slot 9.");
			return keTR_NONE;
	    }
	    verifyFailGroup ( testPassed );
	}

//	if( testPassed  ) m_strStrm << "\t VERIFY DIBU DIAG BPM  = \t PASS ";
//	else  m_strStrm << "\t VERIFY DIBU DIAG  BPM = \t FAIL ";
    
//	m_strStrm << endl << endl;
//	m_diagDisplayUtil->logOutPut ( m_strStrm );

	taskResult = testPassed;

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
