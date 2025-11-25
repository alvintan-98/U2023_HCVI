//
//**************************************************************
//
//  $Workfile:   CSCDpsDiagMemTest.cpp $
//
//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2005
//
//  Version:    1.0
//
//  Author:     Belayneh Zawde
//
//  Description:
//
//
//--------------------------------------------------------------


#include "CSCDpsDiagMemTest.h"

#include "instrument_generic/generic/Instrument.h"       // LTXC::Core::Resource::Instrument
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"       // for Core::ThreadInfo

using namespace csc;
using namespace std;
using namespace dps16;
using namespace CSC::Diag::Dps16;
using namespace LTXC;

 CSCDpsDiagMemTest:: CSCDpsDiagMemTest(  const std::string &configuration,
					 int                slot,
					 CTaskBase         *dcInterface )
  : CSCDpsDiagBaseClass( dcInterface )
{
  init(slot, configuration);

}

CSCDpsDiagMemTest::~CSCDpsDiagMemTest()
{

}

/**************************************************************
 *
 *
 */
void CSCDpsDiagMemTest::readMemory ( csc::UINT32   startAdrs,
				     csc::UINT32*  data,
				     int           numberOfInts)
{
    Core::InstrumentInfo const * instInfo = m_MsgIF->getInstInfoObj(m_currentSlot);
    Core::RegisterBus & dmdBus(instInfo->getInstr().getBus().getRegisterBus("DmdBus"));
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus( dmdBus );

    short int* dataPtr = (short int*)data;
    int count = numberOfInts * 2;
    for ( int i = 0 ; i < count ; ++i, dataPtr++ )
	*dataPtr = reg.read(startAdrs + (i * 4)) & 0xFFFF;
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagMemTest::readSiteMemory ( UINT32* siteTable )
{

    readMemory ( dps16::dpsWRStaticMemSiteMem, siteTable, MAXNUMBER_OF_SITES );
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagMemTest::writeSiteMemory ( UINT32* siteTable )
{
    bool loadSysInternalSectionOk = true;
    m_DPS16CardImp->setSiteMap( 0, SITE_TABLE_SIZE, siteTable,
				loadSysInternalSectionOk );
}


/**************************************************************
 *
 *
 */
void CSCDpsDiagMemTest::readGroupMemory ( UINT32* groupTable )
{
    readMemory ( dps16::dpsWRStaticMemGrpMem, groupTable, MAXNUMBER_OF_GROUPS );
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagMemTest::writeGroupMemory ( UINT32* groupTable )
{
    bool loadSysInternalSectionOk = true;
    m_DPS16CardImp->setSigGrpMap( 0, GROUP_TABLE_SIZE, groupTable,
				  loadSysInternalSectionOk );
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagMemTest::checkData ( UINT32*       expectedData,
				    UINT32*       readData,
				    int           size,
				    teDiagResult& testStatus,
				    UINT32        startAdrs )
{
    UINT32* endMark = readData + size ;
    unsigned int adrs = startAdrs;

    for ( ; readData != endMark; ++readData, ++expectedData, adrs++ ) {
	if ( keCalDiagFail == displayOneCompareResultOSI ( *expectedData, *readData, adrs ) ) {
	    testStatus = keCalDiagFail;
	}

        m_curTestID.incr();
    }
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagMemTest::fillWithWalkingOne ( UINT32* table,
					     int size )
{
    for ( int i = 0 ; i < size; ++i ) {
	table[ i ] = 1 << ( i % 32 );
    }
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagMemTest::fillWithWalkingZero ( UINT32* table,
					     int size )
{
    for ( int i = 0 ; i < size; ++i ) {
	table[ i ] = ~(1 << ( i % 32 ));
    }
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagMemTest::fillWithPattern ( UINT32* table,
				   UINT32  val1,
				   UINT32  val2,
				   int     size )
{
    for ( int i = 0 ; i < size; i += 2, table += 2  ) {
	*table     = val1;
	table[ 1 ] = val2;
    }
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagMemTest::fillWithAddress ( csc::UINT32* table,
					  int          memSize,
					  csc::UINT32  startOfAddress )
{
    UINT32 endAddress = startOfAddress + memSize;
    for ( UINT32 adrs = startOfAddress ; adrs < endAddress; ++adrs, ++table ) {
	*table = adrs;
    }
}


/**************************************************************
 *
 *
 */
void CSCDpsDiagMemTest::checkMemory ( teDiagResult& testStatus,
				      int           memSize,
				      MemWriteFunc  mWrite,
				      MemReadFunc   mRead,
				      csc::UINT32   startAdrs  )
{
    UINT32 patterns[ ] = {
	0x00000000, 0xFFFFFFFF,
	0xAAAAAAAA, 0x55555555,
	0xCCCCCCCC, 0x33333333,
	0xF0F0F0F0, 0x0F0F0F0F,
	0xFF00FF00, 0x00FF00FF,
	0xFFFF0000, 0x0000FFFF
    };

    UINT32* expectedData = new UINT32[ memSize ];
    UINT32* readData    = new UINT32[ memSize ];

    m_hdrDisplayedFlag = 0;

    fillWithWalkingOne ( expectedData, memSize );
    (this->*mWrite) ( expectedData );
    (this->*mRead) ( readData );
    checkData ( expectedData, readData, memSize, testStatus, startAdrs );

    fillWithWalkingZero ( expectedData, memSize );
    (this->*mWrite) ( expectedData );
    (this->*mRead) ( readData );
    checkData ( expectedData, readData, memSize, testStatus, startAdrs );

    int numberOfPatterns = sizeof ( patterns ) / sizeof ( UINT32 );
    assert ( (numberOfPatterns % 2) == 0 );

    for ( int patNum = 0 ; patNum < numberOfPatterns; patNum += 2) {

	UINT32 pat1 = patterns[ patNum ];
	UINT32 pat2 = patterns[ patNum + 1 ];

	fillWithPattern ( expectedData,  pat1, pat2, memSize );
	(this->*mWrite) ( expectedData );
	(this->*mRead) ( readData );
	checkData ( expectedData, readData, memSize, testStatus, startAdrs );

	fillWithPattern ( expectedData, pat2, pat1, memSize );
	(this->*mWrite) ( expectedData );
	(this->*mRead) ( readData );
	checkData ( expectedData, readData, memSize, testStatus, startAdrs );
    }

    fillWithAddress ( expectedData, memSize, startAdrs );
    (this->*mWrite) ( expectedData );
    (this->*mRead) ( readData );
    checkData ( expectedData, readData, memSize, testStatus, startAdrs );
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagMemTest::checkGroupMemory ( teDiagResult& testStatus )
{
    setDlogComment( "Group memory" );
    MemWriteFunc mWrite = &CSCDpsDiagMemTest::writeGroupMemory;
    MemReadFunc  mRead = &CSCDpsDiagMemTest::readGroupMemory;

    checkMemory ( testStatus, MAXNUMBER_OF_GROUPS, mWrite,
		  mRead, dps16::dpsWRStaticMemGrpMem );
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagMemTest::checkSiteMemory ( teDiagResult& testStatus )
{
    setDlogComment( "Site memory" );
    MemWriteFunc mWrite = &CSCDpsDiagMemTest::writeSiteMemory;
    MemReadFunc  mRead = &CSCDpsDiagMemTest::readSiteMemory;

    checkMemory ( testStatus, MAXNUMBER_OF_SITES, mWrite,
		  mRead, dps16::dpsWRStaticMemSiteMem );
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagMemTest::initDisplayParam ( DisplayStruct& display,
					CSCDiagControl& control )
{
    CSCDpsDiagBaseClass::initDisplayParam ( display, control, 0.001, 3.0e-3 );

    // for now, hardCode the testDetail
    display.m_TestDetail = STANDARD;
    switch ( display.m_TestDetail ) {
    case EXHAUSTIVE : m_incrementSize = 0.05; m_curTestID.setIncr( 1 ); break;
    case STANDARD   : m_incrementSize = 0.25; m_curTestID.setIncr( 5 ); break;
    case QUICK      : m_incrementSize = 1.0;  m_curTestID.setIncr( 20 ); break;
    default         : m_incrementSize = 0.05; m_curTestID.setIncr( 1 ); break;
    }
}

/**************************************************************
 *
 *
 */
void CSCDpsDiagMemTest::initForAtestRun ( DpsMeasureParameter& dpsMsrParam,
					   DisplayStruct& display,
					   CSCDiagControl& control )
{
    CSCDpsDiagBaseClass::initForAtestRun ( CSC::Diag::Dps16::TwoAmpMode );

    initDisplayParam ( display, control );
}


/**************************************************************
 *
 *
 */
void CSCDpsDiagMemTest::cleanup ( )
{

}

/**************************************************************
 *
 *
 */
CSC::Diag::teDiagResult  CSCDpsDiagMemTest::runTest()
{
#if 0
    m_strStrm << endl << endl <<"DPS16 Memory Test"<< endl;
    m_diagDisplayUtil->logOutPut ( m_strStrm );

    m_strStrm << "\t " << setfill ('-') << setw ( 102 ) << ('-') << setfill (' ') << endl
	      << "\t CSCDpsDiagMemTest::runTest " << endl
	      << "\t Slot " << m_currentSlot << endl
	      << "\t " << setfill ('-') << setw ( 102 ) << ('-') << setfill (' ') << endl;

    m_diagDisplayUtil->logOutPut ( m_strStrm );
#endif
    teDiagResult testStatus = keCalDiagPass;

    try {
	DpsMeasureParameter imsrParam;

	DisplayStruct display;

	CSCDiagControl control;

	initForAtestRun ( imsrParam, display, control );

	//	checkCaptureMemory ( testStatus );

	checkGroupMemory ( testStatus );

	checkSiteMemory ( testStatus );

	// checkSeqMemory ( testStatus );


    } catch ( CSC::Diag::MaxFailAbortTestException e ) {
	;
    } catch ( CSC::Diag::AbortTestException e ) {
	cleanup ( );
	return keCalDiagAborted;
    } catch ( ... ) {
	cleanup ( );
	return keCalDiagAborted;
    }


    cleanup ( );

    return testStatus;
}

