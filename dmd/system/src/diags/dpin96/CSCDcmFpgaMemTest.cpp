//
//*******************************************************************
//
//	CSCDcmFpgaMemTest.cpp
//
//-------------------------------------------------------------------
//
// Copyright (C) 2006 Credence Systems Corporation
//
//_____________________________________________________________________________
//
#include "algorithm"
#include "sstream"
#include "fstream"

#include "CSCAbortTestException.h"




#include "CSCDcmFpgaMemTest.h"

//------------------------------------------------------------------------------
//
using namespace std;
using namespace dpin96;
using namespace CSC::Diag;
using LTXC::Cosmos::MicroSecDelay;

/*-----------------------------------------------------------------------------
 *
 *
 */
CSCDcmFpgaMemTest::CSCDcmFpgaMemTest(int slot, CTaskBase *dcInterface)
    : CSCDpin96FpgaMemTestBaseClass(slot, dcInterface)
{
    m_testFlag = eTestAll;
}

/*-----------------------------------------------------------------------------
 *
 *
 */
CSCDcmFpgaMemTest::~CSCDcmFpgaMemTest ( )
{
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCDcmFpgaMemTest::setTestFlag ( eTestFlag eWhatToTest )
{
    assert ( eWhatToTest >= 0 && eWhatToTest <= eTestAll );

    m_testFlag = eWhatToTest;
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCDcmFpgaMemTest::setVmcVmmDataRegisters ( unsigned int         icPage,
					    unsigned int         address,
					    vector<unsigned int>& data )
{
    assert ( data.size ( ) == VMC_CLC_CACHE_SIZE );

    vector<unsigned int>::const_iterator itor = data.begin ( );

    for ( ; itor != data.end ( ); ++itor , address += ADRS_INC ) {
	m_dpin96CardImp->writePageDPIN96Reg ( icPage, address, *itor );
    }

}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCDcmFpgaMemTest::setVmcVmmExpectData ( unsigned int          icPage,
					 vector<unsigned int>& data )
{
    setVmcVmmDataRegisters ( icPage, VMC_DCM_EXPECT_DATA_0_ADRS, data );
}


/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCDcmFpgaMemTest::setVmcVmmMaskData ( unsigned int          icPage,
				       vector<unsigned int>& data )
{
    setVmcVmmDataRegisters ( icPage, VMC_DCM_MASK_DATA_0_ADRS, data );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCDcmFpgaMemTest::setVmcVmmTestData ( unsigned int          icPage,
				       vector<unsigned int>& data )
{
    setVmcVmmDataRegisters ( icPage, VMC_DCM_TEST_DATA_0_ADRS, data );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCDcmFpgaMemTest::vmcVmmfillMemory ( unsigned int               icPage,
				      unsigned int               fillStartAddress,
				      unsigned int               fillEndAddress,
				      bool                       shiftData,
				      std::vector<unsigned int>& fillData)
{
    vector<unsigned int> mask ( 3, 0xFFFFFFFF );

    setVmcVmmMaskData ( icPage, mask );

    setVmcVmmTestData ( icPage, fillData );

    unsigned int fillCmd = VMC_VMM_FILL_MEMORY_CMD | ( shiftData ? VMC_VMM_SHIFT_DATA : 0 );

    vmcVmmExecuteCmd ( icPage, VMC_DCM_CSR_ADRS,
		       VMC_DCM_START_PTR_ADRS, VMC_DCM_END_PTR_ADRS,
		       fillCmd, fillStartAddress, fillEndAddress );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCDcmFpgaMemTest::vmcVmmfillAndCompareMemory ( unsigned int               icPage,
						unsigned int               fillStartAddress,
						unsigned int               fillEndAddress,
						bool                       shiftData,
						std::vector<unsigned int>& fillData,
						std::vector<unsigned int>& compareData)
{
    setVmcVmmTestData ( icPage, fillData );
    setVmcVmmExpectData ( icPage, compareData );

    unsigned int fillCmd = VMC_VMM_FILL_AND_COMPARE_MEMORY_CMD
	| ( shiftData ? VMC_VMM_SHIFT_DATA : 0 );

    vmcVmmExecuteCmd ( icPage, VMC_DCM_CSR_ADRS,
		       VMC_DCM_START_PTR_ADRS, VMC_DCM_END_PTR_ADRS,
		       fillCmd, fillStartAddress, fillEndAddress );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCDcmFpgaMemTest::waitForVmcBusyDone ( unsigned int icPage )
{
    int timeout = 100;
    csc::UINT32 dcmCsr;
    do {
	m_dpin96CardImp->readPageDPIN96Reg( icPage, A_VMC_CLC_CSR, dcmCsr);
	MicroSecDelay::wait ( 50 );
    } while (( (dcmCsr & 0x3000000) != 0) && ( --timeout > 0));

    if ( timeout <= 0 ) {
	m_DCInterface->m_dlog->DLogTestMessage(0, " CSCDcmFpgaMemTest::waitForVmcBusyDone timed out " );
	initVmc ( );
    }
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCDcmFpgaMemTest::flushVLCtoDram( unsigned int icPage )
{
    m_dpin96CardImp->writePageDPIN96Reg( icPage, A_VMC_CLC_CSR, VMC_FLUSH_NOW_VAL );
    waitForVmcBusyDone ( icPage );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCDcmFpgaMemTest::incrementVmcVectorAddress ( unsigned int icPage )
{
    m_dpin96CardImp->writePageDPIN96Reg( icPage, A_VMC_CLC_CSR, VMC_INC_PTR_VAL);
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCDcmFpgaMemTest::setVmmVectorStartAddress ( unsigned int icPage,
					      unsigned int startAddress )
{
    m_dpin96CardImp->writePageDPIN96Reg( icPage, A_VMC_CLC_CSR, VMC_AUTO_FETCH_N_FLUSH);
    m_dpin96CardImp->writePageDPIN96Reg( icPage, A_VMC_CLC_PTR, startAddress);

    waitForVmcBusyDone ( icPage );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCDcmFpgaMemTest::writeAVmmVector ( unsigned int          icPage,
				     vector<unsigned int>& data)
{
    unsigned vmcVecCacheAdrs = A_VMC_CLC_DIRECT_ACCESS_0;
    unsigned adrsInc         = A_VMC_CLC_DIRECT_ACCESS_1 - A_VMC_CLC_DIRECT_ACCESS_0;

    assert ( data.size ( ) == VMC_CLC_CACHE_SIZE );

    vector<unsigned int>::iterator itor = data.begin ( );

    for (  ; itor != data.end ( ); ++itor, vmcVecCacheAdrs += adrsInc) {
	m_dpin96CardImp->writePageDPIN96Reg ( icPage, vmcVecCacheAdrs, *itor );
    }
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCDcmFpgaMemTest::writeAVmmVector ( unsigned int          icPage,
				     unsigned int          address,
				     vector<unsigned int>& data)
{
    setVmmVectorStartAddress ( icPage, address );

    writeAVmmVector ( icPage, data );

    flushVLCtoDram( icPage );
}


/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCDcmFpgaMemTest::readAVmmVector ( unsigned int          icPage,
				    vector<unsigned int>& data )
{
    unsigned vmcVecCacheAdrs = A_VMC_CLC_DIRECT_ACCESS_0;
    unsigned adrsInc         = A_VMC_CLC_DIRECT_ACCESS_1 - A_VMC_CLC_DIRECT_ACCESS_0;

    for ( unsigned int i = 0; i < VMC_CLC_CACHE_SIZE; ++i, vmcVecCacheAdrs += adrsInc) {
	csc::UINT32 readData = 0;
	m_dpin96CardImp->readPageDPIN96Reg ( icPage, vmcVecCacheAdrs, readData );
	data.push_back ( readData );
    }
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCDcmFpgaMemTest::readAVmmVector ( unsigned int          icPage,
				    unsigned int          address,
				    vector<unsigned int>& data)
{
    setVmmVectorStartAddress ( icPage, address );
    readAVmmVector ( icPage, data );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCDcmFpgaMemTest::cleanup ( )
{

}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCDcmFpgaMemTest::checkVmmMemoryTestRegs ( bool&        overAllTestPassed,
					    unsigned int icPage,
					    unsigned int expectedFailFlags,
					    unsigned int expectedNumOfFail,
					    unsigned int expectedFailAdrs,
						int			 testID)
{
    checkRegisterValue ( overAllTestPassed, VMC_DCM_CSR_ADRS,
			 expectedFailFlags,
			 m_vmcVmmCsr >> VMC_FAIL_MEM_START_BITS,
			 VMC_DCM_FAIL_BIT_MASK >> VMC_FAIL_MEM_START_BITS,
			 testID,
			 "Vmm Memory Fail Bits Flag");


    csc::UINT32 numOfErrors;
    m_dpin96CardImp->readPageDPIN96Reg( icPage, VMC_DCM_ERROR_COUNT_ADRS, numOfErrors);

    checkRegisterValue ( overAllTestPassed, VMC_DCM_ERROR_COUNT_ADRS,
			 expectedNumOfFail, numOfErrors, 0xFFFFFFFF,
			 testID + 10,
			 "Vmm Error Count");

    csc::UINT32 errorAddress;
    m_dpin96CardImp->readPageDPIN96Reg( icPage, VMC_DCM_ERROR_ADRS_ADRS, errorAddress);

    checkRegisterValue ( overAllTestPassed, VMC_DCM_ERROR_ADRS_ADRS,
			 expectedFailAdrs, errorAddress, 0xFFFFFFFF,
			 testID + 20,
			 "Vmm Error Address");
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCDcmFpgaMemTest::testVmmMemoryUsingFpga ( bool&        overAllTestPassed,
					    unsigned int icPage)
{
    unsigned int fillData1[ ] = { 0x04, 0x02, 0x01 };
    unsigned int fillData2[ ] = { 0x10, 0x20, 0x40 };
    vector<unsigned int> data1 ( &fillData1[0], &fillData1[3]  );
    vector<unsigned int> data2 ( &fillData2[0], &fillData2[3]  );

    unsigned int startAddress   = 0;
    unsigned int numberOfVectors = 1000;
    setupParams ( startAddress, numberOfVectors );
    int testID = 100;

    if ( numberOfVectors < 2 ) return;

    displaySubTitle ( "Test Dcm Memory Using the FPGA", startAddress, numberOfVectors );

    bool shiftData = true;
    vmcVmmfillMemory ( icPage, startAddress,
		       startAddress + numberOfVectors, shiftData,
		       data1 );

    vmcVmmfillAndCompareMemory ( icPage, startAddress,
				 startAddress + numberOfVectors,
				 shiftData,
				 data2, data1);

    m_hdrFlag = 0;

	m_DCInterface->m_dlog->setTestID(0);
    checkVmmMemoryTestRegs ( overAllTestPassed, icPage, 0, 0, 0, testID );
    testID += 100;


    // force a fail
    unsigned int failAddress         = 0;
    unsigned int expectedFailMemFlag = 0x1 | (0x1 << 4);
    unsigned int adrsInc             = numberOfVectors / 2;

    for ( int i = 0 ; i < 3; ++i, failAddress +=  adrsInc ) {
	injectError ( icPage, failAddress, expectedFailMemFlag );

	vmcVmmfillAndCompareMemory ( icPage, startAddress,
				     startAddress + numberOfVectors,
				     shiftData,
				     ((i & 1) == 0 ) ? data1 : data2,
				     ((i & 1) == 0 ) ? data2 : data1);

	checkVmmMemoryTestRegs ( overAllTestPassed, icPage,
				 expectedFailMemFlag, 1, failAddress, testID );
    testID += 100;
    }

    unsigned int numOfErrors = 4;
    adrsInc = numberOfVectors / numOfErrors;

    if ( 0 == adrsInc ) return;

    expectedFailMemFlag = 1 | ( 1 << 7 ) | 1 << 5;
    unsigned int firstFailAdrs = startAddress + adrsInc;

    for ( unsigned int i = 0 ; i < numOfErrors; ++i ) {
	expectedFailMemFlag   |= ( 1 << i * 2);
	injectError ( icPage, firstFailAdrs + (i * adrsInc),
		      expectedFailMemFlag );
    }

    vmcVmmfillAndCompareMemory ( icPage, startAddress,
				 startAddress + numberOfVectors,
				 shiftData,
				 data2, data1 );

    checkVmmMemoryTestRegs ( overAllTestPassed, icPage,
			     expectedFailMemFlag, numOfErrors, firstFailAdrs, testID);
}


/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCDcmFpgaMemTest::testFillCommon ( bool&                 overAllTestPassed ,
				    unsigned int          icPage,
				    vector<unsigned int>& data,
				    unsigned int          startAddress,
				    unsigned int          numberOfVectors,
				    bool                  shiftData,
				    UnaryOperator&        unaryOperator,
                    const char *          comment)
{
    unsigned int endAddress = startAddress + numberOfVectors - 1;

    vmcVmmfillMemory ( icPage, startAddress, endAddress, shiftData, data );

    verifyDramData( overAllTestPassed, icPage, data, unaryOperator,
		    startAddress, numberOfVectors, comment );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCDcmFpgaMemTest::testFillAndShiftMemory ( bool&         overAllTestPassed,
					    unsigned int  icPage )
{
    unsigned int fillData[ ] = { 0x01, 0x02, 0x04 };
    vector<unsigned int> data ( &fillData[0], &fillData[3]  );

    unsigned int startAddress    = 0;
    unsigned int numberOfVectors = 1000;
    setupParams ( startAddress, numberOfVectors );

    if ( numberOfVectors < 2 ) return;

    displaySubTitle ( "Test Fill Dcm Memory With Shifting", startAddress, numberOfVectors );

    bool shiftData = true;

    ShiftByOneOperator shiftByOne;

    testFillCommon ( overAllTestPassed , icPage, data,
		     startAddress, numberOfVectors,
		     shiftData, shiftByOne, "Fill and Shift Memory");
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCDcmFpgaMemTest::testFillMemory ( bool&         overAllTestPassed,
				    unsigned int  icPage)
{
    unsigned int fillData[ ] = { 0x33333333, 0x55555555, 0xAAAAAAAA };

    vector<unsigned int> data ( &fillData[0], &fillData[3]  );

    unsigned int startAddress    = 0;
    unsigned int numberOfVectors = 1000;
    setupParams ( startAddress, numberOfVectors );

    displaySubTitle ( "Test Dcm Fill Memory", startAddress, numberOfVectors );

    bool shiftData = false;

    OperatorNoOp noOpOperator;

    testFillCommon ( overAllTestPassed, icPage, data,
		     startAddress, numberOfVectors,
		     shiftData, noOpOperator, "Fill Memory");

}

/*-----------------------------------------------------------------------------
 *
 *
 */
teTaskResult
CSCDcmFpgaMemTest::runTest ( )
{
    bool testPassed = true;
    char testName [256] = "";

    m_lastPercentage = -3;
    readArgs ( );
    try {

    if ( 0 == m_dpin96CardImp ) {
        m_DCInterface->m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 1, "", "m_dpin96CardImp == 0");
        return keTR_NONE;
    }

    if ( fpgaSupportsInsertDelet ( ) == false ){
        m_DCInterface->m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 2, "", "fpgaSupportsInsertDelet() == false");
        return keTR_NONE;
    }

    m_DCInterface->m_dlog->setTestID(10);
	initVmc ( ) ;

	unsigned int icPage = dpin96::Page_MemCtrl_0;

	if ( eTestAll == m_testFlag || 	eTestFill == m_testFlag ) {
        strcpy(testName," Dcm Fill Memory");
	    testFillMemory ( testPassed, icPage );
	}

	if ( eTestAll == m_testFlag || 	eTestShiftAdnFill == m_testFlag ) {
        strcpy(testName," Fill Dcm Memory With Shifting");
	    testFillAndShiftMemory ( testPassed, icPage );
	    runAtest( testPassed, icPage, &CSCDpin96FpgaMemTestBaseClass::testFillAndShiftMemory );
	}

	if ( eTestAll == m_testFlag || 	eTestUsingFpga == m_testFlag ) {
        strcpy(testName," Dcm Memory Using the FPGA");
	    testVmmMemoryUsingFpga ( testPassed, icPage );
	}

    } catch ( CSC::Diag::MaxFailAbortTestException e ) {
	;
    } catch ( CSC::Diag::AbortTestException e ) {
	cleanup ( );
	return keTR_ABORTED;
    } catch ( HwFailedAbortTestException e) {
	testPassed = false;
    } catch ( ... ) {
	cleanup ( );
	return keTR_ABORTED;
    }

    cleanup ( );

    return testPassed ? keTR_PASSED : keTR_FAILED;

}
