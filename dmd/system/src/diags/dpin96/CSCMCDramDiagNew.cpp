/**********************************************************************
 * Module:  CSCMCDramDiagNew.cpp
 *
 * Author:  Cheng-Wei Lee
 *          Copyright 2007, Credence Systems Corporation
 *
 * Purpose: Diagnostic for vector DRAM integrity
 *
 * Notes: This diag works for 32M DPIN96 only.
 *
 **********************************************************************/
#include "algorithm"
#include "sstream"
#include "fstream"

#include "CSCAbortTestException.h"


#include <set>
#include <vector>
#include <map>
#include "climits"


#include "CSCMCDramDiagNew.h"
#include <string>
///<SPR_128061>	- redefinition problem
#ifdef H
#undef H
#endif
///</SPR_128061>


#define DISP_TOTAL_ELAPSED_TIME_ENABLE  0
#define DISP_STAGE_ELAPSED_TIME_ENABLE  0
#define FAULT_INJECTION_ENABLE          0

using namespace std;
using namespace dpin96;
using namespace CSC::Diag;
using LTXC::Cosmos::MicroSecDelay;

//**************************************************************
//* Constructor
//**************************************************************
CSCMCDramDiagNew::CSCMCDramDiagNew(int slot, CTaskBase *dcInterface)
    : CSCDpin96FpgaMemTestBaseClass(slot, dcInterface)
{
    m_slot        = slot;
    m_DCInterface = dcInterface;

}

//**************************************************************
//* Destructor
//**************************************************************
CSCMCDramDiagNew::~CSCMCDramDiagNew ( )
{
}

//**************************************************************
//* All pure virtual functions
//**************************************************************
void
CSCMCDramDiagNew::writeAVmmVector (unsigned int icPage, unsigned int address,
		 std::vector<unsigned int>& data) {;}

void
CSCMCDramDiagNew::testFillMemory (bool& overAllTestPassed,
                unsigned int icPage ) {;}

void
CSCMCDramDiagNew::testVmmMemoryUsingFpga (bool& overAllTestPassed,
                unsigned int icPage ) {;}

void
CSCMCDramDiagNew::incrementVmcVectorAddress (unsigned int icPage ) {;}

void
CSCMCDramDiagNew::testFillAndShiftMemory (bool& overAllTestPassed,
                unsigned int icPage ) {;}

void
CSCMCDramDiagNew::readAVmmVector (unsigned int icPage,
                vector<unsigned int>& data) {;}
void CSCMCDramDiagNew::readAVmmVector (unsigned int icPage,
                unsigned int          address, vector<unsigned int>& data) {;}

//**************************************************************************
//* Set up the VMM registers (Data, Mask or Expect)
//**************************************************************************
void
CSCMCDramDiagNew::setVmcVmmDataRegisters (
    unsigned int                icPage,
    unsigned int                address,
    vector<unsigned int>&       data
)
{

    assert ( data.size ( ) == VMC_VLC_CACHE_SIZE );

    vector<unsigned int>::const_iterator itor = data.begin ( );

    for ( ; itor != data.end ( ); ++itor , address += ADRS_INC ) {
	m_dpin96CardImp->writePageDPIN96Reg( icPage, address, *itor );
    }

}  // end CSCMCDramDiagNew::setVmcVmmDataRegisters

//**************************************************************************
//* Set up the VMC_VMM_EXP registers
//**************************************************************************
void
CSCMCDramDiagNew::setVmcVmmExpectData (
    unsigned int          icPage,
    vector<unsigned int>& data
)
{

    setVmcVmmDataRegisters ( icPage, VMC_VMM_EXPECT_DATA_0_ADRS, data );

} // end CSCMCDramDiagNew::setVmcVmmExpectData

//**************************************************************************
//* Set up the VMC_VMM_MSK registers
//**************************************************************************
void
CSCMCDramDiagNew::setVmcVmmMaskData (
    unsigned int          icPage,
    vector<unsigned int>& data
)
{

    setVmcVmmDataRegisters ( icPage, VMC_VMM_MASK_DATA_0_ADRS, data );

}  // end CSCMCDramDiagNew::setVmcVmmMaskData

//**************************************************************************
//* Set up the VMC_VMM_DA registers
//**************************************************************************
void
CSCMCDramDiagNew::setVmcVmmTestData (
    unsigned int          icPage,
    vector<unsigned int>& data
)
{

    setVmcVmmDataRegisters ( icPage, VMC_VMM_TEST_DATA_0_ADRS, data );

} // end CSCMCDramDiagNew::setVmcVmmTestData

//**************************************************************************
//* Fill up specified memory space with designated data pattern
//**************************************************************************
void
CSCMCDramDiagNew::vmcVmmfillMemory (
    unsigned int               icPage,
    unsigned int               fillStartAddress,
    unsigned int               fillEndAddress,
    bool                       shiftData,
    std::vector<unsigned int>& fillData
)
{

    vector<unsigned int> mask ( 7, 0xFFFFFFFF );

    setVmcVmmMaskData ( icPage, mask );

    setVmcVmmTestData ( icPage, fillData );

    unsigned int fillCmd = (VMC_VMM_FILL_MEMORY_CMD) |
                           (shiftData ? VMC_VMM_SHIFT_DATA : 0 );

#   if (DISP_STAGE_ELAPSED_TIME_ENABLE)
    struct timespec tm_start, tm_end;
    sout << "Fill memory from " << fillStartAddress << " to "
         << fillEndAddress << ":";
	m_DCInterface->LogMessage(1,sout);
    clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&tm_start);
#   endif  // DISP_STAGE_ELAPSED_TIME_ENABLE

    vmcVmmExecuteCmd ( icPage, VMC_VMM_CSR_ADRS,
		       VMC_VMM_START_PTR_ADRS, VMC_VMM_END_PTR_ADRS,
		       fillCmd, fillStartAddress, fillEndAddress );

#   if (DISP_STAGE_ELAPSED_TIME_ENABLE)
    clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&tm_end);
    displayTime( tm_start, tm_end );
#   endif  // DISP_STAGE_ELAPSED_TIME_ENABLE

} // end CSCMCDramDiagNew::vmcVmmfillMemory

//**************************************************************************
//* Fill up specified memory space with designated data pattern and read
//* data back from memory to verify its content.
//**************************************************************************
void
CSCMCDramDiagNew::vmcVmmfillAndCompareMemory (
    unsigned int               icPage,
    unsigned int               fillStartAddress,
    unsigned int               fillEndAddress,
    bool                       shiftData,
    std::vector<unsigned int>& fillData,
    std::vector<unsigned int>& compareData
)
{

    vector<unsigned int> mask ( 7, 0xFFFFFFFF );

    setVmcVmmMaskData ( icPage, mask );
    setVmcVmmTestData ( icPage, fillData );
    setVmcVmmExpectData ( icPage, compareData );

    unsigned int fillCmd = VMC_VMM_FILL_AND_COMPARE_MEMORY_CMD
	| ( shiftData ? VMC_VMM_SHIFT_DATA : 0 );

#   if (DISP_STAGE_ELAPSED_TIME_ENABLE)
    struct timespec tm_start, tm_end;
    clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&tm_start);
#   endif  // DISP_STAGE_ELAPSED_TIME_ENABLE

    vmcVmmExecuteCmd ( icPage, VMC_VMM_CSR_ADRS,
		       VMC_VMM_START_PTR_ADRS, VMC_VMM_END_PTR_ADRS,
		       fillCmd, fillStartAddress, fillEndAddress, false );

#   if (DISP_STAGE_ELAPSED_TIME_ENABLE)
    clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&tm_end);
    sout << "Read modify write memory from " << fillStartAddress << " to "
         << fillEndAddress << ":";
	m_DCInterface->LogMessage(1,sout);
    displayTime( tm_start, tm_end );
#   endif  // DISP_STAGE_ELAPSED_TIME_ENABLE

} // end CSCMCDramDiagNew::vmcVmmfillAndCompareMemory

//**************************************************************************
//* Wait for VMC busy state
//**************************************************************************
void
CSCMCDramDiagNew::waitForVmcBusyDone ( unsigned int icPage )
{

    int               timeout = 100;
    csc::UINT32       dcmCsr;

    do {
	m_dpin96CardImp->readPageDPIN96Reg( icPage, A_VMC_VLC_CSR, dcmCsr);
	MicroSecDelay::wait ( 50 );
    } while (( (dcmCsr & 0x3000000) != 0) && ( --timeout > 0));

    if ( timeout <= 0 ) {
	sout << " CSCMCDramDiagNew::waitForVmcBusyDone timed out " << endl;
		m_DCInterface->LogMessage(1,sout);
	initVmc ( );
    }

} // end CSCMCDramDiagNew::waitForVmcBusyDone

//******************************************************************
//* Assign start address for vector loading
//******************************************************************
void
CSCMCDramDiagNew::setVmmVectorStartAddress (
    unsigned int icPage,
    unsigned int startAddress
)
{

    m_dpin96CardImp->writePageDPIN96Reg( icPage, A_VMC_VLC_CSR,
                                                VMC_AUTO_FETCH_N_FLUSH);
    m_dpin96CardImp->writePageDPIN96Reg( icPage, A_VMC_VLD_PTR, startAddress);

    waitForVmcBusyDone ( icPage );

} // end CSCMCDramDiagNew::setVmmVectorStartAddress

//**********************************************************************
//* Cleanup before test exit
//**********************************************************************
void
CSCMCDramDiagNew::cleanup ( )
{

}  // end CSCMCDramDiagNew::cleanup

//**********************************************************************
//* Check fail registers and display messages
//**********************************************************************
bool
CSCMCDramDiagNew::checkVmmMemoryTestRegs (
    unsigned int        icPage,
    csc::UINT32       pattern1,
    csc::UINT32       pattern2,
    int                 testID
)
{

    bool                ret_val         = true;
    csc::UINT32       readData1;
    csc::UINT32       readData2;
    csc::UINT32       readData3;
    csc::UINT32       failChip;
	char				buffer[128];

	if (icPage == dpin96::Page_MemCtrl_0)
	{
		sprintf(buffer, "VMC0");
	}
	else
	{
		sprintf(buffer, "VMC1");
	}

    m_dpin96CardImp->readPageDPIN96Reg( icPage, VMC_VMM_CSR_ADRS,         readData1 );
    m_dpin96CardImp->readPageDPIN96Reg( icPage, VMC_VMM_ERROR_COUNT_ADRS, readData2);
    m_dpin96CardImp->readPageDPIN96Reg( icPage, VMC_VMM_ERROR_ADRS_ADRS,  readData3);

    failChip = readData1 & VMC_FAIL_BIT_MASK;

    ret_val = m_DCInterface->m_dlog->DLog( testID, "Fail Chip",
			failChip, 0, 0, U_HEX32, buffer, DiagSupportLib::GetSlotNumber(), TR_NO_INT);
    ret_val = m_DCInterface->m_dlog->DLog( testID+1, "Error Count",
			readData2, 0, 0, U_HEX32, buffer, DiagSupportLib::GetSlotNumber(), TR_NO_INT);
    ret_val = m_DCInterface->m_dlog->DLog( testID+2, "Fail Address",
			readData3, 0, 0, U_HEX32, buffer, DiagSupportLib::GetSlotNumber(), TR_NO_INT);

    if (!ret_val) {
        sout << "Read-Compare-Write patterns 0x" << hex << pattern1
             << " and 0x" << hex << pattern2 << endl;
        sout << " Error SDRAM list:";
        if (failChip & 0x00800000) {
	        sout << " [U24/U111]";
        }
        if (failChip & 0x00400000) {
	        sout << " [U15/U102]";
        }
        if (failChip & 0x00200000) {
	        sout << " [U31/U113]";
        }
        if (failChip & 0x00100000) {
	        sout << " [U41/U120]";
        }
        if (failChip & 0x00080000) {
	        sout << " [U50/U131]";
        }
        if (failChip & 0x00040000) {
	        sout << " [U56/U133]";
        }
        if (failChip & 0x00020000) {
	        sout << " [U76/U147]";
        }
        sout << endl;

        m_dpin96CardImp->readPageDPIN96Reg( icPage, VMC_VMM_ERROR_ADRS_ADRS,
                                                        readData1 );
        m_dpin96CardImp->readPageDPIN96Reg( icPage, VMC_VMM_ERROR_COUNT_ADRS,
                                                        readData2 );
        sout << " First error locates at address " << readData1 << ", Total "
             << readData2 << " errors." << endl;

		m_DCInterface->LogMessage(1,sout);
        //ret_val = false;
    }

    return(ret_val);

} // end CSCMCDramDiagNew::checkVmmMemoryTestRegs

//*********************************************************************
//* Entry point of the test
//*********************************************************************
teTaskResult
CSCMCDramDiagNew::dramReadWriteTest (void )
{

    typedef     vector<unsigned int>    pattern;

    //**********************************************************************
    //* Read-Compare-Modify-Write sequence is good to used to locate all the
    //* address bus wires short within one pass. But it can only address
    //* limited problems of memory cells and data bus within one pass.
    //* In order to make full coverage, ten passes with ten different data
    //* patterns are used to Guarantee this diag to reach the goal.
    //*
    //* 1. The pattern change from 0x55555555 to 0xAAAAAAAA => Adjancent
    //*    data bus wires short.
    //* 2. The pattern change from 0xCCCCCCCC to 0x33333333 => Short of
    //*    evry other data bus wires short.
    //* 3. The pattern change from 0x0F0F0F0F to 0xF0F0F0F0 => Short of
    //*    evry four data bus wires short.
    //* and so on.
    //**********************************************************************
    pattern             data0 ( 7, 0x00000000 );
    pattern             data1 ( 7, 0xAAAA5555 );
    pattern             data2 ( 7, 0x5555AAAA );
    pattern             data3 ( 7, 0x3333CCCC );
    pattern             data4 ( 7, 0xCCCC3333 );
    pattern             data5 ( 7, 0xF0F00F0F );
    pattern             data6 ( 7, 0x0F0FF0F0 );
    pattern             data7 ( 7, 0x00FFFF00 );
    pattern             data8 ( 7, 0xFF0000FF );
    pattern             data9 ( 7, 0xFFFFFFFF );

#   if (FAULT_INJECTION_ENABLE)
    pattern             dataX ( 7, 0xFFFFFFFF );
#   endif

    pattern::const_iterator itor1;
    pattern::const_iterator itor2;

    const unsigned int  start_addr  = 0;
    unsigned int  end_addr          = 0x1FFFFFF;
    bool                testPassed  = true;
    bool                result0     = true;
    bool                result1     = true;
    pattern             data[10]    = {data0, data1, data2, data3, data4,
                                      data5, data6, data7, data8, data9};

    try {

	if ( 0 == m_dpin96CardImp ) return keTR_NONE;

        //****************************************************************
        //* The MC firmware version has to be 5.2.0 and above.
        //****************************************************************
	if ( fpgaSupportsInsertDelet ( ) == false ) {
	    sout << "This diag supports DPIN96 with 32M and above vector RAM only, bye." << endl;
			m_DCInterface->LogMessage(1,sout);
            return keTR_NONE;
        }

	// Check whether the DPIN96 is 64M instrument
	if (checkVectorDepth() == VEC_DEPTH_64M)
	{
    	end_addr   = 0x3FFFFFF;
	}

	initVmc ( ) ;

	unsigned int icPage = dpin96::Page_MemCtrl_All;

#	if (DISP_TOTAL_ELAPSED_TIME_ENABLE)
	struct timespec tm_start, tm_end;
	clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&tm_start);
#	endif  // DISP_TOTAL_ELAPSED_TIME_ENABLE

	vmcVmmfillMemory (icPage, start_addr, end_addr, false, data[0]);

	for (int i = 0; i < 10; i++) {
#		if (FAULT_INJECTION_ENABLE)
		vmcVmmfillMemory (icPage, 100*(i + 1), 100*(i + 1)+1, false, dataX);
#		endif
		vmcVmmfillAndCompareMemory (icPage, start_addr, end_addr, false,
                                           data[(i + 1) % 10], data[i]);

		itor1 = data[i].begin();
		itor2 = data[(i+1)%10].begin();
		result0 = checkVmmMemoryTestRegs (dpin96::Page_MemCtrl_0, *itor1, *itor2, i*10);
		result1 = checkVmmMemoryTestRegs (dpin96::Page_MemCtrl_1, *itor1, *itor2, i*20);
		if ((result0 == false) || (result1 == false)) {
			testPassed = false;
		}
		else
		{
			testPassed = true;
		}
		vmcVmmDoneAndClear(icPage, VMC_VMM_CSR_ADRS);
	}
#	if (DISP_TOTAL_ELAPSED_TIME_ENABLE)
	clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&tm_end);
	sout << "The Vector DRAM Integrity Test";
	m_DCInterface->LogMessage(1,sout);
	displayTime( tm_start, tm_end );
#	endif  // DISP_TOTAL_ELAPSED_TIME_ENABLE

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

}  // end CSCMCDramDiagNew::dramReadWriteTest
