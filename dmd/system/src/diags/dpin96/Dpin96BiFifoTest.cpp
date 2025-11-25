#include <iostream>
#include <stdlib.h>

#include "CSCTracer.h"
#include <cstdio>
#include <stdexcept>

#include <time.h>
#include <unistd.h>
#include <vector>
#include <sys/time.h>
#include <iostream>                          //    cout, cin, cerr
#include <map>
#include <cstring>
#include <string>
#include <sstream>


#include <set>

#include "Dpin96BiFifoTest.h"
#include "CardImpCreator.h"
///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>

#include "TestIDRegistry_chk.h"


//*****************************************************************
//* Added more register writes to test not only BI FIFO but also
//* IC FIFO. The IC FIFO is the new feature under 2.1. According
//* to firmware group's request, this test is used to test the
//* register writing processes, the test does not point out actual
//* fail point.
//*****************************************************************
#define	BZ_ORIGINAL_CODE_ENABLE		0

#define IC_FIFO_ENABLE			1

//------------------------------------------------------------------------------
//
using namespace std;
using namespace CSC::Services;
using namespace CSC::DMD;
using namespace CSC::Diag;
using LTXC::Cosmos::MicroSecDelay;

//------------------------------------------------------------------------------
//
unsigned int Dpin96BiFiFoTest::s_gainOffsetAdress [ ] = {
    A_PE_OFS_DVH, A_PE_OFS_DVL, A_PE_OFS_VTT,
    A_PE_OFS_CVA, A_PE_OFS_CVB, A_PE_OFS_CVA_PPMU, A_PE_OFS_CVB_PPMU,
    A_PE_OFS_V_FV, A_PE_OFS_V_FI, A_PE_OFS_V_CL_HI, A_PE_OFS_V_CL_LO,

    A_PE_GN_DVH, A_PE_GN_DVL, A_PE_GN_VTT,
    A_PE_GN_CVA, A_PE_GN_CVB, A_PE_GN_CVA_PPMU, A_PE_GN_CVB_PPMU,
    A_PE_GN_V_FV, A_PE_GN_V_FI, A_PE_GN_V_CL_HI, A_PE_GN_V_CL_LO,

#   if (!BZ_ORIGINAL_CODE_ENABLE)
    A_PE_LVL_CVA, A_PE_LVL_CVA_PPMU, A_PE_LVL_CVB, A_PE_LVL_CVB_PPMU,
    A_PE_LVL_DVH, A_PE_LVL_DVL, A_PE_LVL_V_CL_HI, A_PE_LVL_V_CL_LO,
    A_PE_LVL_V_FI, A_PE_LVL_V_FV, A_PE_LVL_VTT,

    A_PE_GN_DAC_CFG0, A_PE_OFS_DAC_CFG0, A_PE_LVL_DAC_CFG0,
#   endif  // !BZ_ORIGINAL_CODE_ENABLE
};


/*-----------------------------------------------------------------------------
 *
 *
 */
Dpin96BiFiFoTest::Dpin96BiFiFoTest(int slot, CTaskBase *dcInterface)
    : m_slot(slot),
      m_dcInterface ( dcInterface ),
      m_initialSpaceInFifo ( 0 ),
      m_diagDisplayUtil ( 0 ),
      m_slowTest ( false ),
      m_useDelay ( false ),
      m_brdOffset ( 0 )
{
    createCardImp ( );

    m_dpin96CardImp->init ( m_brdOffset );

    m_diagDisplayUtil = new DiagDisplayUtil ( dcInterface );

    m_numOfAddress = sizeof ( s_gainOffsetAdress ) / sizeof ( unsigned int );

    m_totalNumberOfWrites = m_numOfAddress * dpin96::IC_VPM_IO_CHAN_NUM;
}

Dpin96BiFiFoTest::~Dpin96BiFiFoTest ( )
{
    delete m_dpin96CardImp ;
    m_dpin96CardImp = 0;
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96BiFiFoTest::createCardImp ( )
{
    m_dpin96CardImp = CardImpCreator::getNewDpin96Card(m_slot);

    CSCTHConfigMap  *config = CSCTHConfigMap::getInstance();
    CSCTHConfigMap::SlotConfigMap& entry = config->getConfigMapBySlot(m_slot);

    m_brdOffset = entry.get_m_sequence() ;
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96BiFiFoTest::setInitialSpaceInFifo ( unsigned int initialSpaceInFifo )
{
    m_initialSpaceInFifo = initialSpaceInFifo;
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96BiFiFoTest::setSlowTest ( )
{
    m_slowTest = true;
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96BiFiFoTest::setUseDelay ( )
{
    m_useDelay = true;
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96BiFiFoTest::initRegsWithData ( CSCDPIN96PlanetATE * pate,
				     vector<csc::UINT32>& initialData,
				     vector<csc::UINT32>& writtenData )
{
    csc::UINT32 data = 1;

    unsigned int dataIndex = 0;
    for (csc::UINT32 chnl = 0; chnl < dpin96::IC_VPM_IO_CHAN_NUM ; ++chnl ) {
	for ( unsigned int index = 0 ; index < m_numOfAddress ; ++index , ++data, ++dataIndex ) {
	    initialData[ dataIndex ] = data;
	    writtenData[ dataIndex ] = data | 0x1000;
	    pate->loadPateDataByPin(chnl, s_gainOffsetAdress[ index ], initialData[ dataIndex ] );
	}
    }
}


/*-----------------------------------------------------------------------------
 *
 *
 */
#if (BZ_ORIGINAL_CODE_ENABLE)
void
Dpin96BiFiFoTest::fastWriteToRegs ( CSCDPIN96PlanetATE*             pate,
				    vector<csc::UINT32>&            writtenData,
				    vector<unsigned long long int>& startTime,
				    vector<unsigned long long int>& endTime )
{

    unsigned int dataIndex = 0;
    unsigned int numberOfWrites = 0;

    unsigned int spaceInFifo = (m_initialSpaceInFifo != 0 ) ? m_initialSpaceInFifo : pate->pateBusy();

    for (csc::UINT32 chnl = 0; chnl < dpin96::IC_VPM_IO_CHAN_NUM ; ++chnl ) {

	csc::UINT32 grpID = pate->pinGroupId ( chnl );
	pate->writeToHW(A_IC_CH_REG, grpID);

	for ( unsigned int index = 0 ; index < m_numOfAddress ; ++index , ++dataIndex, ++numberOfWrites ) {

 	    if ( spaceInFifo < 10 ) {
		if ( m_useDelay ) {
		    MicroSecDelay::wait ( 1000 );
		}
		spaceInFifo = pate->pateBusy();
 	    } else {
		spaceInFifo--;
	    }


	    unsigned long long int oneStartTime;
	    CSC_GET_CPUCNT( oneStartTime );
 	    startTime[ numberOfWrites ] = oneStartTime;

	    pate->writeToHW( s_gainOffsetAdress[ index ] , writtenData[ dataIndex ] );

	    unsigned long long int oneEndTime;
	    CSC_GET_CPUCNT( oneEndTime );
 	    endTime[ numberOfWrites ] = oneEndTime;

	}

    }

    assert ( numberOfWrites == m_totalNumberOfWrites );

}
#else  // BZ_ORIGINAL_CODE_ENABLE
//**********************************************************************
//* The new test changes the way to time stamp the writing activities.
//* The total time of register writing is roughly equal to the total
//* writing time plus first reading time.
//**********************************************************************
void
Dpin96BiFiFoTest::fastWriteToRegs ( CSCDPIN96PlanetATE*             pate,
				    vector<csc::UINT32>&            writtenData,
				    vector<unsigned long long int>& startTime,
				    vector<unsigned long long int>& endTime )
{

    unsigned int 		dataIndex      = 0;
    unsigned int 		numberOfWrites = 0;
    //unsigned long long int 	oneStartTime;
    //unsigned long long int 	oneEndTime;
    //unsigned long long int 	readFirstTime;
    //unsigned long long int 	readSecondTime;
    csc::UINT32 		readData;
    //double 			clk;
    //double 			TimeDiff1;
    //double 			TimeDiff2;
    //double 			TimeDiff3;

    //clk = CSCTracer::GetTscClkRate();

    unsigned int spaceInFifo = (m_initialSpaceInFifo != 0 ) ?
				m_initialSpaceInFifo : pate->pateBusy();

#   if (IC_FIFO_ENABLE)
    pate->writeToHW(A_IC_FIFO_STATUS, 0xC000);
#   endif

    //CSC_GET_CPUCNT( oneStartTime );
    for (csc::UINT32 chnl = 0; chnl < dpin96::IC_VPM_IO_CHAN_NUM; ++chnl ) {

	csc::UINT32 grpID = pate->pinGroupId ( chnl );
	pate->writeToHW(A_IC_CH_REG, grpID);

	for ( unsigned int index = 0 ; index < m_numOfAddress ;
				++index , ++dataIndex, ++numberOfWrites ) {

 	    if ( spaceInFifo < 10 ) {
		if ( m_useDelay ) {
		    MicroSecDelay::wait ( 1000 );
		}
		spaceInFifo = pate->pateBusy();
 	    } else {
		spaceInFifo--;
	    }

	    pate->writeToHW( s_gainOffsetAdress[index], writtenData[dataIndex]);

	}

    }

    //*******************************************************
    //* This waiting call is for debugging only
    //*******************************************************
    //CSCUtilImpl::DMD_wait(1.0E-03);

    //CSC_GET_CPUCNT( oneEndTime );

#   if (IC_FIFO_ENABLE)
    pate->writeToHW(A_IC_FIFO_STATUS, 0x8000);
#   endif

    pate->readFromHW( s_gainOffsetAdress[0], readData );
    //CSC_GET_CPUCNT( readFirstTime );
    pate->readFromHW( s_gainOffsetAdress[1], readData );
    //CSC_GET_CPUCNT( readSecondTime );

    //TimeDiff1 = ( oneEndTime - oneStartTime ) / clk;
    //TimeDiff2 = ( readFirstTime - oneEndTime) / clk;
    //TimeDiff3 = ( readSecondTime - readFirstTime) / clk;

    /*m_strStrm << "FIFO Test for BI and IC: " << endl;
    m_strStrm << "Total time for writing:    "
	      << CSC::CSCFormatNumber ( TimeDiff1 , "S", 9 ) << endl
              << "First read after writing:  "
	      << CSC::CSCFormatNumber ( TimeDiff2 , "S", 9 ) << endl
	      << "Second read after writing: "
	      << CSC::CSCFormatNumber ( TimeDiff3 , "S", 9 ) << endl
	      << endl;
    m_diagDisplayUtil->traceMsg ( m_strStrm, diagTRACE_VERBOSE );*/

//    assert ( numberOfWrites == m_totalNumberOfWrites );

}
#endif  // BZ_ORIGINAL_CODE_ENABLE

/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96BiFiFoTest::slowWriteToRegs ( CSCDPIN96PlanetATE*             pate,
				    vector<csc::UINT32>&            writtenData,
				    vector<unsigned long long int>& startTime,
				    vector<unsigned long long int>& endTime )
{

    unsigned int dataIndex = 0;
    unsigned int numberOfWrites = 0;

    for (csc::UINT32 chnl = 0; chnl < dpin96::IC_VPM_IO_CHAN_NUM ; ++chnl ) {

	for ( unsigned int index = 0 ; index < m_numOfAddress ; ++index , ++dataIndex, ++numberOfWrites ) {

	    unsigned long long int oneStartTime;
	    CSC_GET_CPUCNT( oneStartTime );
 	    startTime[ numberOfWrites ] = oneStartTime;

	    pate->loadPateDataByPin(chnl, s_gainOffsetAdress[ index ] , writtenData[ dataIndex ] );

	    unsigned long long int oneEndTime;
	    CSC_GET_CPUCNT( oneEndTime );
 	    endTime[ numberOfWrites ] = oneEndTime;

	}

    }

    assert ( numberOfWrites == m_totalNumberOfWrites );

}

/*-----------------------------------------------------------------------------
 *
 *
 */
void csctracerSetClkrate ( )
{
    double cpuMhz;
    FILE *f;

    char buffer[1024],*c;

    char cpuInfoFile[] = "/proc/cpuinfo";

    if (! ( f = fopen( cpuInfoFile,"r") ) ) {
       printf("\nERROR: cannot open file %s\n", cpuInfoFile );
    }

    while ( !feof( f ) ) {

       c = fgets(buffer,1024,f);

       if (strncmp(buffer,"cpu MHz",7) == 0) {

           while (*c != ':') c++;

           while (!isdigit(*c)) c++;

           cpuMhz = atof(c);

           if (cpuMhz < 1) {
              printf("\nERROR: cannot determine cpu frequency\n");
           } else {
              CSCTracer::TscClkRate(cpuMhz);
	   }
           break;
       }
    }

    fclose(f);
}

/*-----------------------------------------------------------------------------
 *
 *
 */
//void
//Dpin96BiFiFoTest::getAndResetIcFifoStat ( )
//{
//    m_dpin96CardImp->readPageDPIN96Reg( IC0, A_IC_FIFO_DEPTH, m_depth);
//
//    m_dpin96CardImp->readPageDPIN96Reg( IC0, A_IC_FIFO_STATUS, m_status);
//
//    m_dpin96CardImp->writePageDPIN96Reg( IC0, A_IC_FIFO_STATUS, 0x400);
//
//    displayIcFifoStat ( );
//}


/*-----------------------------------------------------------------------------
 *
 *
 */
#if (BZ_ORIGINAL_CODE_ENABLE)
int
Dpin96BiFiFoTest::checkResult ( const vector<csc::UINT32>&            initialData,
				const vector<csc::UINT32>&            writtenData,
				const vector<csc::UINT32>&            readDataVector,
				const vector<unsigned long long int>& startTime,
				const vector<unsigned long long int>& endTime )
{
    int testResult = keTR_PASSED;

    double clk = CSCTracer::GetTscClkRate();

    unsigned int dataIndex = 0;
    /*m_strStrm << setw ( 5 ) << " " << setw (5) << "Chnl"
	      << setw ( 6 ) << "Index"
	      << setw ( 8 ) << "Time"
	      << setw ( 12 ) << "initial"
	      << setw ( 10 ) << "wrote"
	      << setw ( 9 ) << "read"
	      << endl;


    m_diagDisplayUtil->traceMsg ( m_strStrm, diagTRACE_VERBOSE );*/

    for (csc::UINT32 chnl = 0; chnl < dpin96::IC_VPM_IO_CHAN_NUM ; ++chnl ) {

	for ( unsigned int index = 0 ; index < m_numOfAddress; ++index , ++dataIndex ) {

	    double timediff = (endTime[ dataIndex ] - startTime[ dataIndex ] ) / clk;
	    int precision = 9;
		char buff[60] = CSC::CSCFormatNumber ( timediff , "S", precision );

	    /*m_strStrm << setw ( 4 ) << dataIndex
		      << setw (4) << chnl
		      << setw(5) << index
		      << setw( 13 ) << CSC::CSCFormatNumber ( timediff , "S", precision )
		      << hex << showbase
		      << setw(8) << initialData[ dataIndex ]
		      << setw(12) << writtenData[ dataIndex ]
		      << setw(10) << readDataVector[ dataIndex ]
		      << dec << noshowbase ;

	    bool oneTestPassed = true;
	    if ( readDataVector[ dataIndex ] !=  writtenData[ dataIndex ] ) {
		m_strStrm << " ***** FAIL" ;
		if ( readDataVector[ dataIndex ] !=  initialData[ dataIndex ] ) {
			m_strStrm << " <---- " ;
		}
		testResult = keTR_FAILED;
		oneTestPassed = false;
	    }

	    m_strStrm << endl;

	    m_diagDisplayUtil->traceMsg ( m_strStrm, diagTRACE_VERBOSE );*/
		bool oneTestPassed = m_dcInterface->m_dlog->DLog(
			dataIndex * 10,
			buff,
			readDataVector[ dataIndex ],
			writtenData[ dataIndex ],
			writtenData[ dataIndex ],
			U_HEX32,
			"",
			DiagSupportLib::GetSlotNumber(),
			chnl);

	    m_diagDisplayUtil->reportMeasurementResultToSpeCtrler ( oneTestPassed );
	}
    }

    return testResult;
}
#else  // BZ_ORIGINAL_CODE_ENABLE
int
Dpin96BiFiFoTest::checkResult (
	const vector<csc::UINT32>&            initialData,
	const vector<csc::UINT32>&            writtenData,
	const vector<csc::UINT32>&            readDataVector,
	const vector<unsigned long long int>& startTime,
	const vector<unsigned long long int>& endTime
)
{
    int testResult = keTR_PASSED;

    unsigned int dataIndex = 0;
    /*m_strStrm << setw ( 5 ) << " " << setw (5) << "Chnl"
	      << setw ( 6 ) << "Index"
	      << setw ( 8 ) << "initial"
	      << setw ( 10 ) << "wrote"
	      << setw ( 9 ) << "read"
	      << endl;


    m_diagDisplayUtil->traceMsg ( m_strStrm, diagTRACE_VERBOSE );*/

    for (csc::UINT32 chnl = 0; chnl < dpin96::IC_VPM_IO_CHAN_NUM ; ++chnl ) {

	for ( unsigned int index = 0 ; index < m_numOfAddress; ++index , ++dataIndex ) {
		bool oneTestPassed = m_dcInterface->m_dlog->DLog(
			dataIndex * 10,
			"",
			readDataVector[ dataIndex ],
			writtenData[ dataIndex ],
			writtenData[ dataIndex ],
			U_HEX32,
			"",
			DiagSupportLib::GetSlotNumber(),
			chnl);

	    m_diagDisplayUtil->reportMeasurementResultToSpeCtrler(oneTestPassed);
	}
    }

    return testResult;
}
#endif  // BZ_ORIGINAL_CODE_ENABLE

//void
//Dpin96BiFiFoTest::waitTailFifoEmpty ( CSCDPIN96PlanetATE*  pate )
//{
//    int spaceInFifo = 0;
//    do {
//	spaceInFifo = pate->pateBusy();
//    } while ( spaceInFifo != 256 );
//}

/*-----------------------------------------------------------------------------
 *
 *
 */
int
Dpin96BiFiFoTest::testFifo ( )
{
    using namespace pate;

    int testResult = keTR_PASSED;

    CSCDPIN96PlanetATE * pate = m_dpin96CardImp->getpPate( );

    vector<csc::UINT32> initialData( m_totalNumberOfWrites );
    vector<csc::UINT32> writtenData( m_totalNumberOfWrites );
    vector<csc::UINT32> readDataVector( m_totalNumberOfWrites, 0);

    initRegsWithData ( pate, initialData, writtenData );

    csctracerSetClkrate ( );
    //    CSCTRACER_SETCLKRATE_EXT;

    //    usleep ( 1000000 );

    //unsigned long long int startTimeX;
    //CSC_GET_CPUCNT( startTimeX );

    vector<unsigned long long int> startTime( m_totalNumberOfWrites );
    vector<unsigned long long int> endTime( m_totalNumberOfWrites );

    if ( m_slowTest ) {
	slowWriteToRegs ( pate, writtenData,
			  startTime, endTime );
    } else {

#       if (!BZ_ORIGINAL_CODE_ENABLE) // CWLEE
   	csc::UINT32	   	rev;
   	csc::UINT32	   	ver;
   	csc::UINT32	   	build;

        m_dpin96CardImp->getIC_FW_Rev(rev, ver, build);
        if (m_dpin96CardImp->getFeature()->getVectorMemoryDepth() == VMEM_DEPTH_16MILLION) {
           if ((rev * 10000 + ver * 100 + build) < (3 * 10000 + 7 * 100 + 15)) {
              m_strStrm
                   << endl
	           << "******************************************************"
		   << "********" << endl
	           << "* Warning: The firmware version of IC must be 3.7.15"
		   << " and up. " << endl
	           << "*          The current IC version is " << rev << "."
	           << ver << "." << build << endl
	           << "******************************************************"
		   << "********"
	           << endl << endl;
	      m_diagDisplayUtil->traceMsg ( m_strStrm, diagTRACE_VERBOSE );

	      //**********************************************************
	      //* According to Mike Amy's inputs, the test should continue
	      //* though the firmware is not correct.
	      //**********************************************************
              // return keTR_FAILED;
	   }
        }
        else {
           if ((rev * 10000 + ver * 100 + build) < (4 * 10000 + 3 * 100 + 9)) {
              m_strStrm
		   << endl
	           << "******************************************************"
		   << "********" << endl
	           << "* Warning: The firmware version of IC must be 4.3.9"
		   << " and up. " << endl
	           << "*          The current IC version is " << rev << "."
	           << ver << "." << build << endl
	           << "******************************************************"
		   << "********"
	           << endl << endl;
	      m_diagDisplayUtil->traceMsg ( m_strStrm, diagTRACE_VERBOSE );

	      //**********************************************************
	      //* According to Mike Amy's inputs, the test should continue
	      //* though the firmware is not correct.
	      //**********************************************************
              // return keTR_FAILED;
	   }
        }
#       endif  // BZ_ORIGINAL_CODE_ENABLE
	fastWriteToRegs ( pate, writtenData,
			  startTime, endTime );
	//	waitTailFifoEmpty ( pate );
   }

    //unsigned long long int endTimeX = 0;
    //CSC_GET_CPUCNT( endTimeX );

    m_strStrm << endl << "The total number of writtes is " << m_totalNumberOfWrites << endl;

#   if (BZ_ORIGINAL_CODE_ENABLE)
    double clk = CSCTracer::GetTscClkRate();
    double newTimeDiff = ( endTimeX - startTimeX ) / clk;
    int precision = 9;
    m_strStrm << "The total time to write is "
	      << CSC::CSCFormatNumber ( newTimeDiff , "S", precision )
	      << " average write time is "
	      << CSC::CSCFormatNumber ( newTimeDiff / m_totalNumberOfWrites , "S", precision )
	      << endl << endl;
#   endif  // BZ_ORIGINAL_CODE_ENABLE


    unsigned int numOfReadData = 0;

    //    usleep(1000);

    //	  getAndResetIcFifoStat ( );

    for (csc::UINT32 chnl = 0; chnl < dpin96::IC_VPM_IO_CHAN_NUM ; ++chnl ) {

	csc::UINT32 grpID = pate->pinGroupId ( chnl );
	pate->writeToHW(A_IC_CH_REG, grpID);

	for ( unsigned int index = 0 ; index < m_numOfAddress ; ++index , ++numOfReadData ) {
	    csc::UINT32 readData = 0;
	    pate->readFromHW( s_gainOffsetAdress[ index ], readData );
	    pate->readFromHW( s_gainOffsetAdress[ index ], readData );
	    readDataVector[ numOfReadData ] = readData;
	}
    }

    testResult = checkResult ( initialData, writtenData, readDataVector,
			       startTime, endTime );

    // displayIcFifoStat ( );

    return testResult;
}

/*-----------------------------------------------------------------------------
 *
 *
 */
int
Dpin96BiFiFoTest::serialDeviceStatus ( )
{
    using namespace pate;

    int testResult = keTR_PASSED;

    CSCDPIN96PlanetATE * pate = m_dpin96CardImp->getpPate( );

    pate->writeToHW( A_PE_OFS_DVH, 0x11 );

    unsigned int numOfReads = 32;

    /// empty the fifo by reading anything from the ic.
    csc::UINT32 serialDevWriteStatus[ numOfReads ];

    m_dpin96CardImp->readPageDPIN96Reg(dpin96::Page_IC_0, A_IC_SRDS_BSY,
				   serialDevWriteStatus [ 0 ]);

    unsigned int numOfWrites = 100;
    for ( unsigned int i = 0 ; i < numOfWrites ; ++i ) {
	pate->writeToHW( A_PE_OFS_DVH, 0x11 );
    }


    for ( unsigned int i = 0; i < numOfReads ; ++i ) {
	m_dpin96CardImp->readPageDPIN96Reg(dpin96::Page_IC_0, A_IC_SRDS_BSY,
				       serialDevWriteStatus [ i ] );
    }

    for ( unsigned int i = 0 ; i < numOfReads ; ++i ) {
	m_strStrm << setw ( 5 ) << setw (8) << "Status "
		  << hex << showbase
		  << setw ( 10 ) << serialDevWriteStatus [ i ]
		  << dec << noshowbase
		  << endl;

    }

    m_diagDisplayUtil->traceMsg ( m_strStrm, diagTRACE_VERBOSE );

    return testResult;
}

/*-----------------------------------------------------------------------------
 *
 *
 */
Dpin96FastBiFiFoTestWrapper::Dpin96FastBiFiFoTestWrapper ( )
{
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96FastBiFiFoTestWrapper::registerTask()
{
    // Register("BI Fast Fifo Write Test", // task name
          // keTSKTYPE_DIAGNOSTICS,        // task type
          // "SN11111",                    // task serial #
          // "REV001",                     // task revision #
          // // description:
	     // "This diag tests the BI fifo. It Initalizes the cal registers in venues to known values with a slow write. It then writes know data to the same registers with out delay. It then reads the data and compares the read data with the written data.");

    // DeclareTargetType(csc::keInstrumentType_DPin96);
}

/*-----------------------------------------------------------------------------
 *
 *
 */
int
Dpin96FastBiFiFoTestWrapper::runTask()
{
   int result = keTR_PASSED;
   int resultPass = 0;
   int resultFail = 0;

   std::vector<int> vSlot;

   // Get Slot of the board being tested
   int iSlot;
   DiagSupportLib::GetTargetLocation(vSlot);

   if(vSlot.size() < 1)
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   m_dlog->useRegistry(localRegistry);
   const char* taskName = "BI Fast Fifo Write Test";
   m_dlog->DLogTestTitle(taskName);

   // TODO: this onliy visits the first slot. Need to iterate over all
   // user-selected slots.
   for (int i = 0; i < vSlot.size(); ++ i) {
	   iSlot = vSlot[i];
	   DiagSupportLib::SetSlotNumber(iSlot);

	   try  {
		   Dpin96BiFiFoTest dpin96FifoTest(iSlot, this);

		   dpin96FifoTest.setInitialSpaceInFifo ( 0xFFFFFFFF );

		   result = dpin96FifoTest.testFifo ( );

		   if (result == keTR_PASSED)
			   ++resultPass;
		   else
			   ++resultFail;

	   } catch (...)  {
		   throw;
	   }
   }
   if ((resultFail + resultPass) != vSlot.size())
	   return keTR_ABORTED;
   if (resultFail)
	   return keTR_FAILED;
   else
	   return keTR_PASSED;
}

/*-----------------------------------------------------------------------------
 *
 *
 */
Dpin96SlowBiFiFoTestWrapper::Dpin96SlowBiFiFoTestWrapper ( )
{
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96SlowBiFiFoTestWrapper::registerTask()
{
    // Register("BI Slow Fifo Write Test", // task name
          // keTSKTYPE_DIAGNOSTICS,        // task type
          // "SN11111",                    // task serial #
          // "REV001",                     // task revision #
          // // description:
	     // "This diag tests the BI fifo. It Initalizes the cal registers in venues to known values with a slow write. It then writes know data to the same registers with slow writes. It then reads the data and compares the read data with the written data.");

    // DeclareTargetType(csc::keInstrumentType_DPin96);
}

/*-----------------------------------------------------------------------------
 *
 *
 */
int
Dpin96SlowBiFiFoTestWrapper::runTask()
{
   int result = keTR_PASSED;

   // Get Slot of the board being tested
   int iSlot(0);

   if(!GetTargetLocation(&iSlot))
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   const char* taskName = "BI Slow Fifo Write Test";
   m_dlog->DLogTestTitle(taskName);

   try  {
       Dpin96BiFiFoTest dpin96FifoTest(iSlot, this);

       dpin96FifoTest.setSlowTest (  );

       result = dpin96FifoTest.testFifo ( );

   } catch (...)  {
	   throw;
   }

    return result;
}

/*-----------------------------------------------------------------------------
 *
 *
 */
Dpin96BiFiFoCreditBasedTestWrapper::Dpin96BiFiFoCreditBasedTestWrapper( )
{
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96BiFiFoCreditBasedTestWrapper::registerTask()
{
    // Register("BI Credit Based Fifo Write Test",        // task name
          // keTSKTYPE_DIAGNOSTICS,    // task type
          // "SN11111",                // task serial #
          // "REV001",                 // task revision #
          // // description:
	     // "This diag tests the BI fifo. It Initalizes the cal registers in venues to known values with a slow write. It then writes know data to the same registers with out delay. It then reads the data and compares the read data with the written data.");

    // DeclareTargetType(csc::keInstrumentType_DPin96);
}

/*-----------------------------------------------------------------------------
 *
 *
 */
int
Dpin96BiFiFoCreditBasedTestWrapper::runTask()
{
   int result = keTR_PASSED;

   // Get Slot of the board being tested
   int iSlot(0);

   if(!GetTargetLocation(&iSlot))
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   const char* taskName = "BI CreditBased Fifo Write Test";
   m_dlog->DLogTestTitle(taskName);

   try  {
       Dpin96BiFiFoTest dpin96FifoTest(iSlot, this);

       result = dpin96FifoTest.testFifo ( );

   } catch (...)  {
	   throw;
   }

    return result;
}


/*-----------------------------------------------------------------------------
 *
 *
 */
Dpin96BiFiFoCredetBasedWithDelayTestWrapper::Dpin96BiFiFoCredetBasedWithDelayTestWrapper( )
{
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96BiFiFoCredetBasedWithDelayTestWrapper::registerTask()
{
    // Register("BI Credit Based Fifo Write Test With Delay",        // task name
          // keTSKTYPE_DIAGNOSTICS,    // task type
          // "SN11111",                // task serial #
          // "REV001",                 // task revision #
          // // description:
	     // "This diag tests the BI fifo. It Initalizes the cal registers in venues to known values with a slow write. It then writes know data to the same registers with out delay. It then reads the data and compares the read data with the written data.");

    // DeclareTargetType(csc::keInstrumentType_DPin96);
}

/*-----------------------------------------------------------------------------
 *
 *
 */
int
Dpin96BiFiFoCredetBasedWithDelayTestWrapper::runTask()
{
   int result = keTR_PASSED;

   // Get Slot of the board being tested
   int iSlot(0);

   if(!GetTargetLocation(&iSlot))
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   const char* taskName = "BI Credit Based Fifo Write Test With Delay";
   m_dlog->DLogTestTitle(taskName);

   try  {
       Dpin96BiFiFoTest dpin96FifoTest(iSlot, this);

       dpin96FifoTest.setUseDelay ( );

       result = dpin96FifoTest.testFifo ( );

   } catch (...)  {
	   throw;
   }

    return result;
}

/*-----------------------------------------------------------------------------
 *
 *
 */
Dpin96SerialDeviceStatTest::Dpin96SerialDeviceStatTest ( )
{
}

/*-----------------------------------------------------------------------------
 *
 *
 */
void
Dpin96SerialDeviceStatTest::registerTask()
{
    // Register("Test Serial Device Busy Bits", // task name
          // keTSKTYPE_DIAGNOSTICS,             // task type
          // "SN11111",                         // task serial #
          // "REV001",                          // task revision #
          // // description:
	     // "This diag tests the serial device busy bits.");

    // DeclareTargetType(csc::keInstrumentType_DPin96);
}

/*-----------------------------------------------------------------------------
 *
 *
 */
int
Dpin96SerialDeviceStatTest::runTask()
{
   int result = keTR_PASSED;

   // Get Slot of the board being tested
   int iSlot(0);

   if(!GetTargetLocation(&iSlot))
   {
       // React on missing slot information (theoretically, this cannot happen)
       m_dlog->DLogTestTitle("Parameter Check");// See diagRegistry.hxx
       m_dlog->DLogFailMessage(TR_NO_INT, TR_NO_INT, 0, DiagSupportLib::GetExternalName(), "No slot information provided.");
       return keTR_ABORTED;
   }

   const char* taskName = "Test Serial Device Busy Bits";
   m_dlog->DLogTestTitle(taskName);

   try  {
       Dpin96BiFiFoTest dpin96FifoTest(iSlot, this);

       dpin96FifoTest.setSlowTest (  );

       result = dpin96FifoTest.serialDeviceStatus ( );

   } catch (...)  {

   }

    return result;
}

// vodi dumpPlateData ( unsigned int chnl )
// {
//     assert ( chnl < dpin96::IC_VPM_IO_CHAN_NUM );


//    // select the chanl we are talking to
//	csc::UINT32 grpID = pate->pinGroupId ( chnl );
//
//    writeToHW(A_IC_CH_REG, grpID);

//    using namespace pate;
// // Channel 0/1 Comparator Register Address
//    CompConfig_Chann0
//        Comp_A_Deskew_Chann0
//        Comp_A_FFEA_Chann0
//        Comp_B_Deskew_Chann0
//        Comp_B_FFEA_Chann0
//        CompDiag_Chann0

//        CompConfig_Chann1
//        Comp_A_Deskew_Chann1
//        Comp_A_FFEA_Chann1
//        Comp_B_Deskew_Chann1
//        Comp_B_FFEA_Chann1
//        CompDiag_Chann1


// // Channel 0/1 PPMU Register Address
//        PPMUConfig_Chann0
//        PPMUIRanges_Chann0
//        PPMUExtForceSense_Chann0
//        PPMUDiag_Chann0
//        PPMUDCLevelRanges_Chann0

//        PPMUConfig_Chann1
//        PPMUIRanges_Chann1
//        PPMUExtForceSense_Chann1
//        PPMUDiag_Chann1
//        PPMUDCLevelRanges_Chann1

// // Central Registers
//        PateMonitor
//        PateCPUForce
//        PatePLL

// // Memory map address for channel 0/1 DC Levels
//        Pate_DVH_0
//    Pate_DVL_0
//    Pate_VTT_0
//    Pate_CVA_0
//    Pate_CVB_0

//    Pate_DVH_1
//    Pate_DVL_1
//    Pate_VTT_1
//    Pate_CVA_1
//    Pate_CVB_1

//    LevelDVH_0
//    LevelDVL_0
//    LevelVTT_0
//    LevelCVA_0
//    LevelCVB_0
//    LevelCVA_PPMU_0
//    LevelCVB_PPMU_0
//    LevelV_FV_0
//    LevelV_FI_0
//    LevelV_CL_Hi_0
//    LevelV_CL_Lo_0

//    LevelDVH_1
//    LevelDVL_1
//    LevelVTT_1
//    LevelCVA_1
//    LevelCVB_1
//    LevelCVA_PPMU_1
//    LevelCVB_PPMU_1
//    LevelV_FV_1
//    LevelV_FI_1
//    LevelV_CL_Hi_1
//    LevelV_CL_Lo_1

//    OffsetDVH_0
//    OffsetDVL_0
//    OffsetVTT_0
//    OffsetCVA_0
//    OffsetCVB_0
//    OffsetCVA_PPMU_0
//    OffsetCVB_PPMU_0
//    OffsetV_FV_0
//    OffsetV_FI_0
//    OffsetV_CL_Hi_0
//    OffsetV_CL_Lo_0

//    OffsetDVH_1
//    OffsetDVL_1
//    OffsetVTT_1
//    OffsetCVA_1
//    OffsetCVB_1
//    OffsetCVA_PPMU_1
//    OffsetCVB_PPMU_1
//    OffsetV_FV_1
//    OffsetV_FI_1
//    OffsetV_CL_Hi_1
//    OffsetV_CL_Lo_1

//    GainDVH_0
//    GainDVL_0
//    GainVTT_0
//    GainCVA_0
//    GainCVB_0
//    GainCVA_PPMU_0
//    GainCVB_PPMU_0
//    GainV_FV_0
//    GainV_FI_0
//    GainV_CL_Hi_0
//    GainV_CL_Lo_0

//    GainDVH_1
//    GainDVL_1
//    GainVTT_1
//    GainCVA_1
//    GainCVB_1
//    GainCVA_PPMU_1
//    GainCVB_PPMU_1
//    GainV_FV_1
//    GainV_FI_1
//    GainV_CL_Hi_1
//    GainV_CL_Lo_1

//    DataDeskew_0
//    DataFallEdge_0


// }
