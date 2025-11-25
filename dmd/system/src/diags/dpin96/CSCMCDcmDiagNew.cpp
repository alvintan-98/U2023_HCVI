/**********************************************************************
 * Module:  CSCMCDcmDiagNew.cpp
 *
 * Author:  Cheng-Wei Lee
 *          Copyright 2008, Credence Systems Corporation
 *
 * Purpose: Diagnostic for Data Capture RAM integrity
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


#include "CSCMCDcmDiagNew.h"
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

typedef     vector<unsigned int>    pattern;

static unsigned int McPage[2] = { dpin96::Page_MemCtrl_0,
                                   dpin96::Page_MemCtrl_1
                                };

//**************************************************************
//* Constructor
//**************************************************************
CSCMCDcmDiagNew::CSCMCDcmDiagNew(int slot, CTaskBase *dcInterface)
    : CSCDpin96FpgaMemTestBaseClass(slot, dcInterface)
{
    m_slot        = slot;
    m_DCInterface = dcInterface;

    m_dpin32M     = true;
    m_maxAddress  = 0x1FFFFFF;

    if ( fpgaSupportsInsertDelet ( ) == false ) {
       m_dpin32M = false;
       m_maxAddress = 0x000FFFFFF;
    }

}

//**************************************************************
//* Destructor
//**************************************************************
CSCMCDcmDiagNew::~CSCMCDcmDiagNew ( )
{
}

//**************************************************************
//* All pure virtual functions
//**************************************************************
void
CSCMCDcmDiagNew::writeAVmmVector (unsigned int icPage, unsigned int address,
		 std::vector<unsigned int>& data) {;}

void
CSCMCDcmDiagNew::testFillMemory (bool& overAllTestPassed,
                unsigned int icPage ) {;}

void
CSCMCDcmDiagNew::testVmmMemoryUsingFpga (bool& overAllTestPassed,
                unsigned int icPage ) {;}

void
CSCMCDcmDiagNew::incrementVmcVectorAddress (unsigned int icPage ) {;}

void
CSCMCDcmDiagNew::testFillAndShiftMemory (bool& overAllTestPassed,
                unsigned int icPage ) {;}

void
CSCMCDcmDiagNew::readAVmmVector (unsigned int icPage,
                vector<unsigned int>& data) {;}
void
CSCMCDcmDiagNew::readAVmmVector (unsigned int icPage,
                unsigned int address, vector<unsigned int>& data) {;}

//**************************************************************************
//* Set up the DCM registers (Data, Mask or Expect)
//**************************************************************************
void
CSCMCDcmDiagNew::setVmcDcmDataRegisters (
    unsigned int                icPage,
    unsigned int                address,
    vector<unsigned int>&       data
)
{

    assert ( data.size ( ) == VMC_CLC_CACHE_SIZE );

    vector<unsigned int>::const_iterator itor = data.begin ( );

    for ( ; itor != data.end ( ); ++itor , address += ADRS_INC ) {
	m_dpin96CardImp->writePageDPIN96Reg( icPage, address, *itor );
    }

}  // end CSCMCDramDiagNew::setVmcDcmDataRegisters

//**************************************************************************
//* Set up the DCM direct access registers
//**************************************************************************
void
CSCMCDcmDiagNew::setVmcDcmDirectDataRegisters (
    unsigned int                icPage,
    unsigned int                address,
    unsigned int *              data
)
{

    unsigned int        i;

    for ( i = 0; i < 3; i++ , address += 8 ) {
	m_dpin96CardImp->writePageDPIN96Reg( icPage, address, *(data + i) );
    }

}  // end CSCMCDramDiagNew::setVmcDcmDirectDataRegisters

//**************************************************************************
//* Set up the VMC_DCM_EXP registers
//**************************************************************************
void
CSCMCDcmDiagNew::setVmcDcmExpectData (
    unsigned int          icPage,
    vector<unsigned int>& data
)
{

    setVmcDcmDataRegisters ( icPage, VMC_DCM_EXPECT_DATA_0_ADRS, data );

} // end CSCMCDramDiagNew::setVmcDcmExpectData

//**************************************************************************
//* Set up the VMC_DCM_MSK registers
//**************************************************************************
void
CSCMCDcmDiagNew::setVmcDcmMaskData (
    unsigned int          icPage,
    vector<unsigned int>& data
)
{

    setVmcDcmDataRegisters ( icPage, VMC_DCM_MASK_DATA_0_ADRS, data );

}  // end CSCMCDcmDiagNew::setVmcDcmMaskData

//**************************************************************************
//* Set up the VMC_DCM_DA registers
//**************************************************************************
void
CSCMCDcmDiagNew::setVmcDcmTestData (
    unsigned int          icPage,
    vector<unsigned int>& data
)
{

    setVmcDcmDataRegisters ( icPage, VMC_DCM_TEST_DATA_0_ADRS, data );

} // end CSCMCDcmDiagNew::setVmcDcmTestData

//**************************************************************************
//* Fill up specified memory space with all-one pattern
//**************************************************************************
void
CSCMCDcmDiagNew::vmcDcmFillMemoryAllOne (
    unsigned int               icPage,
    unsigned int               fillStartAddress,
    unsigned int               count
)
{

    csc::UINT32       endAddress;
    pattern             data ( VMC_CLC_CACHE_SIZE, 0xFFFFFFFF );
    pattern             zero ( VMC_CLC_CACHE_SIZE, 0x00000000 );

    endAddress = fillStartAddress + count;
    if (endAddress > m_maxAddress) {
       endAddress = m_maxAddress;
    }
    vmcDcmFillMemory ( icPage, fillStartAddress, endAddress, false, zero);
    vmcDcmFillMemory ( icPage, fillStartAddress, endAddress, true, data);

}  // end CSCMCDcmDiagNew::vmcDcmFillMemoryAllOne

//**************************************************************************
//* Fill up specified memory space with walking-one pattern
//**************************************************************************
void
CSCMCDcmDiagNew::vmcDcmFillMemoryWalkingOne (
    unsigned int               icPage,
    unsigned int               fillStartAddress,
    unsigned int               repeatCount
)
{

    if ( m_dpin32M == true ) {
       unsigned int        endAddress;
       pattern             mask ( VMC_CLC_CACHE_SIZE, 0x00000000 );
       pattern             data ( VMC_CLC_CACHE_SIZE, 0x00000001 );
       pattern             zero ( VMC_CLC_CACHE_SIZE, 0x00000000 );

       unsigned int start;
       unsigned int fillCmd = (VMC_DCM_FILL_MEMORY_CMD | VMC_VMM_SHIFT_DATA);

       endAddress = fillStartAddress + 96 * repeatCount;
       if (endAddress > m_maxAddress) {
          endAddress = m_maxAddress;
       }

       vmcDcmFillMemory (icPage, fillStartAddress, endAddress, false, zero);

       setVmcDcmMaskData ( icPage, mask );
       setVmcDcmTestData ( icPage, data );

       start = fillStartAddress;
       for (unsigned int n = 0; n < repeatCount; n++) {
          for (unsigned int i = 0; i < 3; i++) {
             m_dpin96CardImp->writePageDPIN96Reg(icPage,
                   VMC_DCM_MASK_DATA_0_ADRS + i * 4, 0xFFFFFFFF );

             vmcVmmExecuteCmd (icPage, VMC_DCM_CSR_ADRS,
	   	       VMC_DCM_START_PTR_ADRS, VMC_DCM_END_PTR_ADRS,
		       fillCmd, start, start + 32 - 1);

             m_dpin96CardImp->writePageDPIN96Reg(icPage,
                   VMC_DCM_MASK_DATA_0_ADRS + i * 4, 0x00000000 );

             start += 32;
          }
       }
    }
    else {
       unsigned int     data[3];

       data[0] = 0x00000001;
       data[1] = 0x00000000;
       data[2] = 0x00000000;

       // Reset CLC
       m_dpin96CardImp->writePageDPIN96Reg(icPage, A_VMC_CLC_CSR, 0x8000);
       // set auto-fetch & flush
       m_dpin96CardImp->writePageDPIN96Reg(icPage, A_VMC_CLC_CSR, 0x0083);
       m_dpin96CardImp->writePageDPIN96Reg(icPage, A_VMC_CSC_CSR, 0x0083);
       // set vector start addr
       m_dpin96CardImp->writePageDPIN96Reg(icPage, A_VMC_CLC_PTR, fillStartAddress);
       // Set Auto increment
       m_dpin96CardImp->writePageDPIN96Reg(icPage, A_VMC_CLC_AUTO_INC, 0x04);

       for (unsigned int n = 0; n < repeatCount * 96; n++) {
          setVmcDcmDirectDataRegisters (icPage, A_VMC_CLC_DIRECT_ACCESS_0,
                                                data);
          if (data[0] & 0x80000000) {
              data[1] = 0x00000001;
              data[0] = 0;
              data[2] = 0;
          }
          else
          if (data[1] & 0x80000000) {
              data[2] = 0x00000001;
              data[0] = 0;
              data[1] = 0;
          }
          else
          if (data[2] & 0x80000000) {
              data[0] = 0x00000001;
              data[1] = 0;
              data[2] = 0;
          }
          else {
             if (data[0]) {
                data[0] <<= 1;
             }
             else
             if (data[1]) {
                data[1] <<= 1;
             }
             else
             if (data[2]) {
                data[2] <<= 1;
             }
          }
      }

      // Flush data
      m_dpin96CardImp->writePageDPIN96Reg(icPage, A_VMC_CSC_CSR, 0x0200);
      m_dpin96CardImp->writePageDPIN96Reg(icPage, A_VMC_CLC_CSR, 0x0200);
    }

} // end CSCMCDcmDiagNew::vmcDcmFillMemoryWalkingOne

//**************************************************************************
//* Fill up specified memory space with designated data pattern
//**************************************************************************
void
CSCMCDcmDiagNew::vmcDcmFillMemory (
    unsigned int               icPage,
    unsigned int               fillStartAddress,
    unsigned int               fillEndAddress,
    bool                       shiftData,
    std::vector<unsigned int>& fillData
)
{

    if ( m_dpin32M == true ) {
       vector<unsigned int> mask ( VMC_CLC_CACHE_SIZE, 0xFFFFFFFF );

       setVmcDcmMaskData ( icPage, mask );

       setVmcDcmTestData ( icPage, fillData );

       unsigned int fillCmd = (VMC_DCM_FILL_MEMORY_CMD) |
                           (shiftData ? VMC_VMM_SHIFT_DATA : 0 );

#      if (DISP_STAGE_ELAPSED_TIME_ENABLE)
       struct timespec tm_start, tm_end;
       sout << "Fill memory from " << fillStartAddress << " to "
            << fillEndAddress << ":";
		m_DCInterface->LogMessage(1,sout);
       clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&tm_start);
#      endif  // DISP_STAGE_ELAPSED_TIME_ENABLE

       vmcVmmExecuteCmd ( icPage, VMC_DCM_CSR_ADRS,
  		       VMC_DCM_START_PTR_ADRS, VMC_DCM_END_PTR_ADRS,
		       fillCmd, fillStartAddress, fillEndAddress );

#      if (DISP_STAGE_ELAPSED_TIME_ENABLE)
       clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&tm_end);
       displayTime( tm_start, tm_end );
#      endif  // DISP_STAGE_ELAPSED_TIME_ENABLE
   }
   else {
      unsigned int      i;
      unsigned int      data[3] = {0,0,0};
      vector<unsigned int>::const_iterator itor = fillData.begin ( );

      // Reset CLC
      m_dpin96CardImp->writePageDPIN96Reg(icPage, A_VMC_CLC_CSR, 0x8000);
      // set auto-fetch & flush
      m_dpin96CardImp->writePageDPIN96Reg(icPage, A_VMC_CLC_CSR, 0x0083);
      m_dpin96CardImp->writePageDPIN96Reg(icPage, A_VMC_CSC_CSR, 0x0083);
      // set vector start addr
      m_dpin96CardImp->writePageDPIN96Reg(icPage, A_VMC_CLC_PTR, fillStartAddress);
      // Set Auto increment
      m_dpin96CardImp->writePageDPIN96Reg(icPage, A_VMC_CLC_AUTO_INC, 0x04);


      for ( i = 0; itor != fillData.end ( ); ++itor, i++) {
	 data[i] = *itor ;
      }

      for (unsigned int j = 0; j < (fillEndAddress - fillStartAddress); j++) {
         setVmcDcmDirectDataRegisters (icPage, A_VMC_CLC_DIRECT_ACCESS_0,
                                                data);
         if (shiftData) {
            for (i = 0; i < 3; i++) {
                if (data[i] & 0x80000000) {
                    data[i] = (data[i] << 1) | 0x01;
                }
                else {
                    data[i] = data[i] << 1;
                }
            }
         }
      }

      // Flush data
      m_dpin96CardImp->writePageDPIN96Reg(icPage, A_VMC_CSC_CSR, 0x0200);
      m_dpin96CardImp->writePageDPIN96Reg(icPage, A_VMC_CLC_CSR, 0x0200);
   }

} // end CSCMCDcmDiagNew::vmcDcmFillMemory

//**************************************************************************
//* Fill up specified memory space with designated data pattern and read
//* data back from memory to verify its content.
//**************************************************************************
void
CSCMCDcmDiagNew::vmcDcmFillAndCompareMemory (
    unsigned int               icPage,
    unsigned int               fillStartAddress,
    unsigned int               fillEndAddress,
    bool                       shiftData,
    std::vector<unsigned int>& fillData,
    std::vector<unsigned int>& compareData
)
{


    vector<unsigned int> mask ( VMC_CLC_CACHE_SIZE, 0xFFFFFFFF );

    setVmcDcmMaskData   ( icPage, mask );
    setVmcDcmTestData   ( icPage, fillData );
    setVmcDcmExpectData ( icPage, compareData );

    unsigned int fillCmd = VMC_DCM_FILL_AND_COMPARE_MEMORY_CMD
	| ( shiftData ? VMC_DCM_SHIFT_DATA : 0 );

#   if (DISP_STAGE_ELAPSED_TIME_ENABLE)
    struct timespec tm_start, tm_end;
    clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&tm_start);
#   endif  // DISP_STAGE_ELAPSED_TIME_ENABLE

    vmcVmmExecuteCmd ( icPage, VMC_DCM_CSR_ADRS,
		       VMC_DCM_START_PTR_ADRS, VMC_DCM_END_PTR_ADRS,
		       fillCmd, fillStartAddress, fillEndAddress, false );

#   if (DISP_STAGE_ELAPSED_TIME_ENABLE)
    clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&tm_end);
    sout << "Read modify write memory from " << fillStartAddress << " to "
         << fillEndAddress << ":";
	m_DCInterface->LogMessage(1,sout);
    displayTime( tm_start, tm_end );
#   endif  // DISP_STAGE_ELAPSED_TIME_ENABLE

} // end CSCMCDcmDiagNew::vmcDcmFillAndCompareMemory

//**************************************************************************
//* Wait for VMC busy state
//**************************************************************************
void
CSCMCDcmDiagNew::waitForVmcBusyDone ( unsigned int icPage )
{

    int               timeout = 100;
    csc::UINT32 dcmCsr;

    do {
	m_dpin96CardImp->readPageDPIN96Reg( icPage, VMC_CLC_CSR_ADRS, dcmCsr);
	MicroSecDelay::wait ( 50 );
    } while (( (dcmCsr & 0x3000000) != 0) && ( --timeout > 0));

    if ( timeout <= 0 ) {
	sout << " CSCMCDcmDiagNew::waitForVmcBusyDone timed out " << endl;
        m_DCInterface->LogMessage(1,sout);
	initVmc ( );
    }

} // end CSCMCDcmDiagNew::waitForVmcBusyDone

//******************************************************************
//* Assign start address for vector loading
//******************************************************************
void
CSCMCDcmDiagNew::setVmmVectorStartAddress (
    unsigned int icPage,
    unsigned int startAddress
)
{

    m_dpin96CardImp->writePageDPIN96Reg( icPage, VMC_CLC_CSR_ADRS,
                                                VMC_AUTO_FETCH_N_FLUSH);
    m_dpin96CardImp->writePageDPIN96Reg( icPage, VMC_CLC_PTR_ADRS, startAddress);

    waitForVmcBusyDone ( icPage );

} // end CSCMCDcmDiagNew::setDcmVectorStartAddress

//**********************************************************************
//* Cleanup before test exit
//**********************************************************************
void
CSCMCDcmDiagNew::cleanup ( )
{

}  // end CSCMCDcmDiagNew::cleanup

//**********************************************************************
//* Check fail registers and display messages
//**********************************************************************
bool
CSCMCDcmDiagNew::checkDcmMemoryTestRegs (
    unsigned int        ic,
    csc::UINT32       pattern1,
    csc::UINT32       pattern2,
    int                 testID
)
{

    bool                ret_val         = true;
    csc::UINT32       readData1;
    csc::UINT32       readData2;
    csc::UINT32       failChip;
    unsigned int        mcpage;

    mcpage = McPage[ic];

    m_dpin96CardImp->readPageDPIN96Reg( mcpage, VMC_DCM_CSR_ADRS, readData1 );
    failChip = readData1 & VMC_DCM_FAIL_BIT_MASK;

    ret_val = m_DCInterface->m_dlog->DLog(
        testID,
        "Fail Chip",
        failChip,
        0,
        0,
        U_HEX32,
        "",
        DiagSupportLib::GetSlotNumber(),
        TR_NO_INT);

    if (!ret_val) {
        sout << "VMC" << ic << ": Read-Compare-Write patterns 0x" << hex
	     << pattern1 << " and 0x" << hex << pattern2 << endl;
        sout << " Error SDRAM list:";
        if (failChip & 0x00080000) {
	        sout << " [U70/U143]";
        }
        if (failChip & 0x00040000) {
	        sout << " [U71/U144]";
        }
        if (failChip & 0x00020000) {
	        sout << " [U72/U145]";
        }
        sout << endl;

        m_dpin96CardImp->readPageDPIN96Reg( mcpage, VMC_DCM_ERROR_ADRS_ADRS,
                                                        readData1 );
        m_dpin96CardImp->readPageDPIN96Reg( mcpage, VMC_DCM_ERROR_COUNT_ADRS,
                                                        readData2 );
        sout << " First error locates at address " << readData1 << ", Total "
             << readData2 << " errors." << endl;

        //m_DCInterface->LogFail(DiagSupportLib::GetSlotNumber(), 0, 0, DiagSupportLib::GetExternalName(), sout);
         m_DCInterface->LogMessage(1,sout);

        //ret_val = false;
    }

    return(ret_val);

} // end CSCMCDcmDiagNew::checkDcmMemoryTestRegs

//*********************************************************************
//* Entry point of the test
//*********************************************************************
teTaskResult
CSCMCDcmDiagNew::dramReadWriteTest (void )
{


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
    pattern             data0 ( VMC_CLC_CACHE_SIZE, 0x55555555 );
    pattern             data1 ( VMC_CLC_CACHE_SIZE, 0xAAAAAAAA );
    pattern             data2 ( VMC_CLC_CACHE_SIZE, 0xCCCCCCCC );
    pattern             data3 ( VMC_CLC_CACHE_SIZE, 0x33333333 );
    pattern             data4 ( VMC_CLC_CACHE_SIZE, 0x0F0F0F0F );
    pattern             data5 ( VMC_CLC_CACHE_SIZE, 0xF0F0F0F0 );
    pattern             data6 ( VMC_CLC_CACHE_SIZE, 0xFF00FF00 );
    pattern             data7 ( VMC_CLC_CACHE_SIZE, 0x00FF00FF );
    pattern             data8 ( VMC_CLC_CACHE_SIZE, 0xFFFF0000 );
    pattern             data9 ( VMC_CLC_CACHE_SIZE, 0x0000FFFF );

#   if (FAULT_INJECTION_ENABLE)
    pattern             dataX ( VMC_CLC_CACHE_SIZE, 0xFFFFFFFF );
#   endif

    pattern::const_iterator itor1;
    pattern::const_iterator itor2;

    const unsigned int  start_addr = 0;
    const unsigned int  end_addr   = 0x1FFFFFF;
    pattern             data[10]   = {data0, data1, data2, data3, data4,
                                      data5, data6, data7, data8, data9};
    bool                testPassed = true;
    bool                result     = true;

    try {

	if ( 0 == m_dpin96CardImp ) return keTR_NONE;

#       if (0) // CWLEE
           {
            unsigned int icPage = dpin96::Page_MemCtrl_1;
            printf("Counter Continue");
            getchar();
            vmcDcmFillMemoryCounterPattern (icPage, start_addr, 16, 2);
            printf("Checker Continue");
            getchar();
            vmcDcmFillMemoryCheckerPattern (icPage, start_addr, 3);
            printf("All One Continue");
            getchar();
            vmcDcmFillMemoryAllOne (icPage, start_addr, 3);
            printf("Walking One Continue");
            getchar();
            vmcDcmFillMemoryWalkingOne ( icPage, start_addr, 2);
            printf("Fill Continue");
            getchar();
            vmcDcmFillMemory ( icPage, 0, 0x1000, true, data2);
            printf("Done Continue");
            getchar();
            return keTR_NONE;
           }
#       endif // CWLEE

        //****************************************************************
        //* The MC firmware version has to be 5.2.0 and above.
        //****************************************************************
	if ( m_dpin32M == false ) {
	    sout << "This diag supports 32M DPIN96 only, bye." << endl;
            m_DCInterface->LogMessage(1,sout);
            return keTR_NONE;
        }

	initVmc ( ) ;

//	unsigned int icPage[2] = { dpin96::Page_MemCtrl_0,
//                                   dpin96::Page_MemCtrl_1
//                                 };

#       if (DISP_TOTAL_ELAPSED_TIME_ENABLE)
        struct timespec tm_start, tm_end;
        clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&tm_start);
#       endif  // DISP_TOTAL_ELAPSED_TIME_ENABLE


        for (int ic = 0; ic < 2; ic++) {
           vmcDcmFillMemory (McPage[ic], start_addr, end_addr, false, data[0]);
           for (int i = 0; i < 10; i++) {
#             if (FAULT_INJECTION_ENABLE)
              vmcDcmFillMemory (McPage[ic], 100*(i + 1), 100*(i + 1)+1, false,
                                dataX);
#             endif
              vmcDcmFillAndCompareMemory (McPage[ic], start_addr, end_addr,
                                        false, data[(i + 1) % 10], data[i]);

              itor1  = data[i].begin();
              itor2  = data[(i+1)%10].begin();
              result = checkDcmMemoryTestRegs (ic, *itor1, *itor2, ic*100 + i*10);
              if (result == false) {
                  testPassed = result;
	      }
              vmcVmmDoneAndClear(McPage[ic], VMC_DCM_CSR_ADRS);
/*	      ret = m_DCInterface->ReportMsrmntResult(
                        (result == true) ? keTR_PASSED : keTR_FAILED);
              if (ret == keCMD_STOP) {
	         throw keTR_ABORTED;
              }
*/
				bool reset_pushed = DiagSupportLib::DiagUserReset();   // see 5.1.2
				if (reset_pushed)
				{
					///<SPR_128061> In the original source (see above) "throw" statement is used
					return keTR_ABORTED;
					///</SPR_128061>
				}
           }
        }

#       if (DISP_TOTAL_ELAPSED_TIME_ENABLE)
        clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&tm_end);
        sout << "The Vector DRAM Integrity Test";
		m_DCInterface->LogMessage(1,sout);
        displayTime( tm_start, tm_end );
#       endif  // DISP_TOTAL_ELAPSED_TIME_ENABLE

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

}  // end CSCMCDcmDiagNew::dramReadWriteTest
