//
//*******************************************************************
//
//	CSCVmcVecInsertDelete.cpp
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
#include <sys/time.h>

#include "time.h"

#include "CSCAbortTestException.h"




#include "CSCVmcVecInsertDelete.h"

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
CSCVmcVecInsertDelete::CSCVmcVecInsertDelete(int slot, CTaskBase *dcInterface)
    : CSCDpin96FpgaMemTestBaseClass(slot, dcInterface)
{
    m_testFlag = eTestAll;
}

/*-----------------------------------------------------------------------------
 *
 *
 */
CSCVmcVecInsertDelete::~CSCVmcVecInsertDelete ( )
{
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCVmcVecInsertDelete::setTestFlag ( eTestFlag eWhatToTest )
{
    assert ( eWhatToTest >= 0 && eWhatToTest <= eTestAll );

    m_testFlag = eWhatToTest;
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCVmcVecInsertDelete::setVmcVmmDataRegisters ( unsigned int         icPage,
						unsigned int         address,
						vector<unsigned int>& data )
{
    assert ( data.size ( ) == 7 );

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
CSCVmcVecInsertDelete::setVmcVmmExpectData ( unsigned int          icPage,
					     vector<unsigned int>& data )
{
    setVmcVmmDataRegisters ( icPage, VMC_VMM_EXPECT_DATA_0_ADRS, data );
}


/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCVmcVecInsertDelete::setVmcVmmMaskData ( unsigned int          icPage,
					   vector<unsigned int>& data )
{
    setVmcVmmDataRegisters ( icPage, VMC_VMM_MASK_DATA_0_ADRS, data );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCVmcVecInsertDelete::setVmcVmmTestData ( unsigned int          icPage,
					   vector<unsigned int>& data )
{
    setVmcVmmDataRegisters ( icPage, VMC_VMM_TEST_DATA_0_ADRS, data );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCVmcVecInsertDelete::vmcVmmfillMemory ( unsigned int               icPage,
					  unsigned int               fillStartAddress,
					  unsigned int               fillEndAddress,
					  bool                       shiftData,
					  std::vector<unsigned int>& fillData)
{
    vector<unsigned int> mask ( 7, 0xFFFFFFFF );

    setVmcVmmMaskData ( icPage, mask );

    setVmcVmmTestData ( icPage, fillData );

    unsigned int fillCmd = VMC_VMM_FILL_MEMORY_CMD | ( shiftData ? VMC_VMM_SHIFT_DATA : 0 );

    vmcVmmExecuteCmd ( icPage, VMC_VMM_CSR_ADRS,
		       VMC_VMM_START_PTR_ADRS, VMC_VMM_END_PTR_ADRS,
		       fillCmd, fillStartAddress, fillEndAddress );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCVmcVecInsertDelete::vmcVmmfillAndCompareMemory ( unsigned int               icPage,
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

    vmcVmmExecuteCmd ( icPage, VMC_VMM_CSR_ADRS,
		       VMC_VMM_START_PTR_ADRS, VMC_VMM_END_PTR_ADRS,
		       fillCmd, fillStartAddress, fillEndAddress );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCVmcVecInsertDelete::vmcVmmInsertAvector ( unsigned int  icPage,
					     unsigned int  insertStartaddress,
					     unsigned int  insertEndAddress )
{
    vmcVmmExecuteCmd ( icPage, VMC_VMM_CSR_ADRS,
		       VMC_VMM_START_PTR_ADRS, VMC_VMM_END_PTR_ADRS,
		       VMC_VMM_INSERT_VECTOR_CMD, insertStartaddress,
		       insertEndAddress );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCVmcVecInsertDelete::vmcVmmDeleteAvector ( unsigned int  icPage,
					     unsigned int  deleteStartaddress,
					     unsigned int  deleteEndaddress )
{

    vmcVmmExecuteCmd ( icPage, VMC_VMM_CSR_ADRS,
		       VMC_VMM_START_PTR_ADRS, VMC_VMM_END_PTR_ADRS,
		       VMC_VMM_DELET_VECTOR_CMD, deleteStartaddress,
		       deleteEndaddress );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCVmcVecInsertDelete::waitForVmcBusyDone ( unsigned int icPage )
{
    int timeout = 100;
    csc::UINT32 vmcCsr;
    do {
	m_dpin96CardImp->readPageDPIN96Reg( icPage, A_VMC_VLC_CSR, vmcCsr);
	MicroSecDelay::wait ( 50 );
    } while (( (vmcCsr & 0x3000000) != 0) && ( --timeout > 0));

    if ( timeout <= 0 ) {
	m_DCInterface->m_dlog->DLogTestMessage(0, " CSCVmcVecInsertDelete::waitForVmcBusyDone timed out " );
	initVmc ( );
    }
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCVmcVecInsertDelete::flushVLCtoDram( unsigned int icPage )
{
    m_dpin96CardImp->writePageDPIN96Reg( icPage, A_VMC_VLC_CSR, VMC_FLUSH_NOW_VAL );
    waitForVmcBusyDone ( icPage );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCVmcVecInsertDelete::incrementVmcVectorAddress ( unsigned int icPage )
{
    m_dpin96CardImp->writePageDPIN96Reg( icPage, A_VMC_VLC_CSR, VMC_INC_PTR_VAL);
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCVmcVecInsertDelete::setVmmVectorStartAddress ( unsigned int icPage,
						  unsigned int startAddress )
{
    m_dpin96CardImp->writePageDPIN96Reg( icPage, A_VMC_VLC_CSR, VMC_AUTO_FETCH_N_FLUSH);
    m_dpin96CardImp->writePageDPIN96Reg( icPage, A_VMC_VLD_PTR, startAddress );

    waitForVmcBusyDone ( icPage );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCVmcVecInsertDelete::writeAVmmVector ( unsigned int          icPage,
					 vector<unsigned int>& data)
{
    unsigned vmcVecCacheAdrs = A_VMC_VLC_DIRECT_ACCESS_0;
    unsigned adrsInc         = A_VMC_VLC_DIRECT_ACCESS_1 - A_VMC_VLC_DIRECT_ACCESS_0;

    assert ( data.size ( ) == VMC_VLC_CACHE_SIZE );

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
CSCVmcVecInsertDelete::writeAVmmVector ( unsigned int          icPage,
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
CSCVmcVecInsertDelete::writeDramData ( unsigned int          icPage,
				       unsigned int          startAddress,
				       vector<unsigned int>& data,
				       unsigned int          numberOfVectorsToWrite,
				       UnaryOperator&        unaryOperator )
{
    UnaryOperatorWrapper unaryOperatorWrapper ( &unaryOperator );

    setVmmVectorStartAddress ( icPage, startAddress );

    vector<unsigned int> localData ( data );

    for ( unsigned int i = 0 ; i < numberOfVectorsToWrite; ++i ) {
	writeAVmmVector ( icPage, localData );
	incrementVmcVectorAddress ( icPage );
	for_each ( localData.begin ( ), localData.end ( ), unaryOperatorWrapper );
    }

    flushVLCtoDram( icPage );
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCVmcVecInsertDelete::clearDram ( unsigned int icPage,
				   unsigned int startAddress,
				   unsigned int numberOfVectors,
				   bool         useFpga)
{
    vector<unsigned int> data ( 7, 0 );

    OperatorNoOp unaryOperatorNoOp;

    if ( !useFpga ) {
	writeDramData ( icPage, startAddress, data, numberOfVectors, unaryOperatorNoOp );
    } else {
	bool shiftData = false;
	vmcVmmfillMemory ( icPage, startAddress,
			   startAddress + numberOfVectors - 1, shiftData,
			   data );
    }
}


/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCVmcVecInsertDelete::readAVmmVector ( unsigned int          icPage,
					vector<unsigned int>& data )
{
    unsigned vmcVecCacheAdrs = A_VMC_VLC_DIRECT_ACCESS_0;
    unsigned adrsInc         = A_VMC_VLC_DIRECT_ACCESS_1 - A_VMC_VLC_DIRECT_ACCESS_0;

    for ( unsigned int i = 0; i < VMC_VLC_CACHE_SIZE; ++i, vmcVecCacheAdrs += adrsInc) {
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
CSCVmcVecInsertDelete::readAVmmVector ( unsigned int          icPage,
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
class DataPrinter {
public:
    DataPrinter ( ostream& stream ) : m_stream ( stream ) { ; }
    void operator() (unsigned int data ) {
	m_stream << "  0x" << hex << setw(8) << data << dec ;
    }

    ostream& stream ( ) { return m_stream; }

private:
    ostream& m_stream;
};

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCVmcVecInsertDelete::cleanup ( )
{

}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCVmcVecInsertDelete::checkVmmMemoryTestRegs ( bool&        overAllTestPassed,
						unsigned int icPage,
						unsigned int expectedFailFlags,
						unsigned int expectedNumOfFail,
						unsigned int expectedFailAdrs,
						int			 testID)
{
    checkRegisterValue ( overAllTestPassed, VMC_VMM_CSR_ADRS,
			 expectedFailFlags,
			 m_vmcVmmCsr >> VMC_FAIL_MEM_START_BITS,
			 VMC_FAIL_BIT_MASK >> VMC_FAIL_MEM_START_BITS,
			 testID,
			 "Vmm Memory Fail Bits Flag");


    csc::UINT32 numOfErrors;
    m_dpin96CardImp->readPageDPIN96Reg( icPage, VMC_VMM_ERROR_COUNT_ADRS, numOfErrors);

    checkRegisterValue ( overAllTestPassed, VMC_VMM_ERROR_COUNT_ADRS,
			 expectedNumOfFail, numOfErrors, 0xFFFFFFFF,
			 testID + 10,
			 "Vmm Error Count");

    csc::UINT32 errorAddress;
    m_dpin96CardImp->readPageDPIN96Reg( icPage, VMC_VMM_ERROR_ADRS_ADRS, errorAddress);

    checkRegisterValue ( overAllTestPassed, VMC_VMM_ERROR_ADRS_ADRS,
			 expectedFailAdrs, errorAddress, 0xFFFFFFFF,
			 testID + 20,
			 "Vmm Error Address");
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCVmcVecInsertDelete::testVmmMemoryUsingFpga ( bool&        overAllTestPassed,
						unsigned int icPage)
{
    unsigned int fillData1[ ] = { 0x40, 0x20, 0x10, 0x08, 0x04, 0x02, 0x01 };
    unsigned int fillData2[ ] = { 0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40 };
    vector<unsigned int> data1 ( &fillData1[0], &fillData1[7]  );
    vector<unsigned int> data2 ( &fillData2[0], &fillData2[7]  );

    unsigned int startAddress   = 0;
    unsigned int numberOfVectors = 1000;
    setupParams ( startAddress, numberOfVectors );

    if ( numberOfVectors < 2 ) return;

    displaySubTitle ( "Test Vector Memory Using the FPGA", startAddress, numberOfVectors );

    bool shiftData = true;
    vmcVmmfillMemory ( icPage, startAddress,
		       startAddress + numberOfVectors, shiftData,
		       data1 );

    vmcVmmfillAndCompareMemory ( icPage, startAddress,
				 startAddress + numberOfVectors,
				 shiftData,
				 data2, data1);

    m_hdrFlag = 0;
    int testID = m_DCInterface->m_dlog->getTestID();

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
                expectedFailMemFlag, 1, failAddress, testID);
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
    testID += 100;
}


/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCVmcVecInsertDelete::checkForClearedData ( bool&        overAllTestPassed,
					     unsigned int icPage,
					     unsigned int startAddress,
					     unsigned int numberOfVectors,
						 int		  testID)
{
    vector<unsigned int> clearData ( 7, 0 );
    bool shiftData = 0;
    if ( startAddress != 0 ) {
	vmcVmmfillAndCompareMemory ( icPage, 0, startAddress - 1,
				     shiftData, clearData, clearData);

	checkVmmMemoryTestRegs ( overAllTestPassed, icPage, 0, 0, 0, testID );
    }

    unsigned int lastAddress = startAddress + numberOfVectors;
    if ( lastAddress < (c_VMM_MemSize - 1 ) ) {
	//	sout << "lastAddress =" << lastAddress << " 0x2000000 - lastAddress, = "
	// << (c_VMM_MemSize - lastAddress) << endl;
	// m_DCInterface->LogMessage(1,sout);

	vmcVmmfillAndCompareMemory ( icPage, lastAddress, c_VMM_MemSize - lastAddress,
				     shiftData, clearData, clearData);

	checkVmmMemoryTestRegs ( overAllTestPassed, icPage, 0, 0, 0, testID);
    }
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCVmcVecInsertDelete::testDeleteVector ( bool&        overAllTestPassed,
					  unsigned int icPage)
{
    unsigned int fillData[ ] = { 0x40, 0x20, 0x10, 0x08, 0x04, 0x02, 0x01 };
    vector<unsigned int> data ( &fillData[0], &fillData[7]  );

    unsigned int startAddress    = 0;
    unsigned int numberOfVectors = 1000;
    setupParams ( startAddress, numberOfVectors );

    if ( numberOfVectors < 2 ) return;

    displaySubTitle ( "Test Vector Memory DeleteVector", startAddress, numberOfVectors );

    unsigned int lastAddress     = startAddress + numberOfVectors - 1;

    unsigned int numberOfVectorsBeforeDeleteLoc  = numberOfVectors / 2;
    unsigned int deleteStartAddress              = startAddress + numberOfVectorsBeforeDeleteLoc;
    unsigned int numberOfVectorsMovedAfterDelete = numberOfVectors / 4;

    if ( 0 == numberOfVectorsMovedAfterDelete && lastAddress > deleteStartAddress ) {
	numberOfVectorsMovedAfterDelete = 1;
    }

    unsigned int deleteEndAddress  = deleteStartAddress + numberOfVectorsMovedAfterDelete;

    if ( 0 == m_numberOfTimesTestIsRun ) clearDram ( icPage, 0, c_VMM_MemSize, true);

    Increment   incrementOperator;

    writeDramData ( icPage, startAddress, data, numberOfVectors, incrementOperator );

    vmcVmmDeleteAvector ( icPage, deleteStartAddress, deleteEndAddress );

    bool updateDataArg = true;

    int testID = m_DCInterface->m_dlog->getTestID();

    m_DCInterface->m_dlog->setTestID(testID);
    verifyDramData( overAllTestPassed, icPage,
		    data, incrementOperator,
		    startAddress, numberOfVectorsBeforeDeleteLoc, "Vector Memory DeleteVector 1",
		    updateDataArg );


    operateOnData ( data, incrementOperator, 1 );

    if ( 0 != numberOfVectorsMovedAfterDelete ) {
    m_DCInterface->m_dlog->setTestID(testID + 10);
	verifyDramData( overAllTestPassed, icPage,
			data, incrementOperator,
			deleteStartAddress, numberOfVectorsMovedAfterDelete,"Vector Memory DeleteVector 2",
			updateDataArg );
	Decrement   deccrement;
	operateOnData ( data, deccrement, 1 );
    }

    updateDataArg = true;
    vector<unsigned int> data0 ( 7, 0  );
    m_DCInterface->m_dlog->setTestID(testID + 20);
    verifyDramData( overAllTestPassed, icPage,
		    (deleteEndAddress == lastAddress && 0 == numberOfVectorsMovedAfterDelete
		     ? data0 : data),
		    incrementOperator,
		    deleteEndAddress, lastAddress - deleteEndAddress + 1, "Vector Memory DeleteVector 3",
		    updateDataArg );

    checkForClearedData ( overAllTestPassed, icPage, startAddress, numberOfVectors, testID + 30 );

    if ( 1 != m_numberOfTimeTestIsToBeRun ) clearDram ( icPage, startAddress, numberOfVectors, true);
}


/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCVmcVecInsertDelete::testInsertVector ( bool&        overAllTestPassed,
					  unsigned int icPage)
{
    unsigned int fillData[ ] = { 0x40, 0x20, 0x10, 0x08, 0x04, 0x02, 0x01 };
    vector<unsigned int> data ( &fillData[0], &fillData[7]  );


    unsigned int startAddress    = 0;
    unsigned int numberOfVectors = 1000;
    setupParams ( startAddress, numberOfVectors );

    if ( numberOfVectors < 2 ) return;

    displaySubTitle ( "Test Vector Memory InsertVector", startAddress, numberOfVectors );

    unsigned int lastAddress     = startAddress + numberOfVectors - 1;

    unsigned int numberOfVectorsBeforeInsertLoc = numberOfVectors / 2;
    unsigned int insertStartAddress             = startAddress + numberOfVectorsBeforeInsertLoc;
    unsigned int numberOfVectorsAfterInsertLoc  = numberOfVectors / 4;
    unsigned int insertEndAddress               = insertStartAddress + numberOfVectorsAfterInsertLoc;

    m_hdrFlag = 0;

    if ( 0 == m_numberOfTimesTestIsRun ) clearDram ( icPage, 0, c_VMM_MemSize, true);

    Increment   incrementOperator;

    writeDramData ( icPage, startAddress, data, numberOfVectors, incrementOperator );

    vmcVmmInsertAvector ( icPage, insertStartAddress, insertEndAddress );

    bool updateDataArg = true;

    int testID = m_DCInterface->m_dlog->getTestID();

    m_DCInterface->m_dlog->setTestID(testID);
    verifyDramData( overAllTestPassed, icPage,
		    data, incrementOperator,
		    startAddress, numberOfVectorsBeforeInsertLoc, "Vector Memory InsertVector 1",
		    updateDataArg );


    updateDataArg = false;
    m_DCInterface->m_dlog->setTestID(testID + 10);
    verifyDramData( overAllTestPassed, icPage,
		    data, incrementOperator,
		    insertStartAddress, 1, "Vector Memory InsertVector 2",
		    updateDataArg );

    updateDataArg = true;
    m_DCInterface->m_dlog->setTestID(testID + 20);
    verifyDramData( overAllTestPassed, icPage,
		    data, incrementOperator,
		    insertStartAddress + 1, numberOfVectorsAfterInsertLoc, "Vector Memory InsertVector 3",
		    updateDataArg );

    operateOnData ( data, incrementOperator, 1 );
    m_DCInterface->m_dlog->setTestID(testID + 30);
    verifyDramData( overAllTestPassed, icPage,
		    data, incrementOperator,
		    insertEndAddress + 1, (lastAddress - insertEndAddress), "Vector Memory InsertVector 4",
		    updateDataArg );

    checkForClearedData ( overAllTestPassed, icPage, startAddress, numberOfVectors, testID + 40 );

    if ( 1 != m_numberOfTimeTestIsToBeRun ) clearDram ( icPage, startAddress, numberOfVectors, true);
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCVmcVecInsertDelete::testFillCommon ( bool&                 overAllTestPassed ,
					unsigned int          icPage,
					vector<unsigned int>& data,
					unsigned int          startAddress,
					unsigned int          numberOfVectors,
					bool                  shiftData,
					UnaryOperator&        unaryOperator,
                    const char*           comment)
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
CSCVmcVecInsertDelete::testFillAndShiftMemory ( bool&         overAllTestPassed,
						unsigned int  icPage )
{
    unsigned int fillData[ ] = { 0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40 };
    vector<unsigned int> data ( &fillData[0], &fillData[7]  );

    unsigned int startAddress    = 0;
    unsigned int numberOfVectors = 1000;
    setupParams ( startAddress, numberOfVectors );

    if ( numberOfVectors < 2 ) return;

   displaySubTitle ( "Test Vector Memory Fill Memory With Shifting", startAddress, numberOfVectors );

    bool shiftData = true;

    ShiftByOneOperator shiftByOne;

    int testID = m_DCInterface->m_dlog->getTestID();
    m_DCInterface->m_dlog->setTestID(testID);
    testFillCommon ( overAllTestPassed , icPage, data,
		     startAddress, numberOfVectors,
		     shiftData, shiftByOne, "Fill and Shift");
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
CSCVmcVecInsertDelete::testFillMemory ( bool&         overAllTestPassed,
					unsigned int  icPage)
{
    unsigned int fillData[ ] = { 0x78787878, 0x0F0F0F0F, 0xF0F0F0F0,
				 0xCCCCCCCC, 0x33333333, 0x55555555,
				 0xAAAAAAAA };

    vector<unsigned int> data ( &fillData[0], &fillData[7]  );

    unsigned int startAddress    = 0;
    unsigned int numberOfVectors = 1000;

    setupParams ( startAddress, numberOfVectors );

    displaySubTitle ( "Test Vector Memory Fill Memory", startAddress, numberOfVectors );

    bool shiftData = false;

    OperatorNoOp noOpOperator;

    int testID = m_DCInterface->m_dlog->getTestID();
    m_DCInterface->m_dlog->setTestID(testID);
    testFillCommon ( overAllTestPassed, icPage, data,
		     startAddress, numberOfVectors,
		     shiftData, noOpOperator, "Fill Memory");

}

/*-----------------------------------------------------------------------------
 *
 *
 */
teTaskResult
CSCVmcVecInsertDelete::runTest ( )
{
    bool testPassed = true;

    readArgs ( );
    unsigned int argValue = 0;
    getArg ( "exhaustive", argValue );
    bool exhastive = argValue != 0;
    char testName [256] = "";

    teTaskResult taskResult = keTR_NONE;

    try {

    if ( 0 == m_dpin96CardImp ) {
        m_DCInterface->m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 1, "", "m_dpin96CardImp == 0");
        return keTR_NONE;
    }

	if ( fpgaSupportsInsertDelet ( ) == false ){
        m_DCInterface->m_dlog->DLogFailMessage(DiagSupportLib::GetSlotNumber(), 0, 2, "", "fpgaSupportsInsertDelet() == false");
        return keTR_NONE;
    }

	initVmc ( ) ;

	unsigned int icPage = dpin96::Page_MemCtrl_0;

	if ( eTestAll == m_testFlag || 	eTestFill == m_testFlag ) {
        m_DCInterface->m_dlog->setTestID(1000);
	    testFillMemory ( testPassed, icPage );
	}

	if ( eTestAll == m_testFlag || 	eTestShiftAdnFill == m_testFlag ) {
        m_DCInterface->m_dlog->setTestID(2000);
	    testFillAndShiftMemory ( testPassed, icPage );
	    if ( exhastive ) runAtest( testPassed, icPage, &CSCDpin96FpgaMemTestBaseClass::testFillAndShiftMemory );
	}

	if ( eTestAll == m_testFlag || 	eTestUsingFpga == m_testFlag ) {
        m_DCInterface->m_dlog->setTestID(3000);
	    testVmmMemoryUsingFpga ( testPassed, icPage );
	}

	if ( eTestAll == m_testFlag || 	eTestInsert == m_testFlag ) {
        m_DCInterface->m_dlog->setTestID(4000);
	    testInsertVector ( testPassed, icPage );
	    if ( exhastive ) runAtest( testPassed, icPage, &CSCDpin96FpgaMemTestBaseClass::testInsertVector );
	}

	if ( eTestAll == m_testFlag || eTestDelete == m_testFlag ) {
        m_DCInterface->m_dlog->setTestID(5000);
	    testDeleteVector ( testPassed, icPage );
	    if ( exhastive ) runAtest( testPassed, icPage, &CSCDpin96FpgaMemTestBaseClass::testDeleteVector );
	}

    if ( eTestAll == m_testFlag ){
        strcpy(testName," All Tests");
    }

	taskResult = testPassed ? keTR_PASSED : keTR_FAILED;

    } catch ( CSC::Diag::MaxFailAbortTestException e ) {
	;
    } catch ( CSC::Diag::AbortTestException e ) {
	taskResult =  keTR_ABORTED;
    } catch ( HwFailedAbortTestException e) {
	taskResult =  keTR_ABORTED;
    } catch ( ... ) {
	taskResult =  keTR_ABORTED;
    }

    cleanup ( );

    return taskResult;

}
