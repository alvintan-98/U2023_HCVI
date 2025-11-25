#pragma once
/**************************************************************************************
*
*	Test Module Name: CSCScramblerFuncTest.h
*
*	Data: 2/26/2008
*
*	Description:
*
*
*
*
*
***************************************************************************************/

#ifndef _CSC_DPIN96_DCM_SCRAMBLER_FUNCTIONAL_TEST_H_
#define _CSC_DPIN96_DCM_SCRAMBLER_FUNCTIONAL_TEST_H_

#include <vector>
#include <string>
#include <set>
#include <map>
#include<iostream>
#include <sstream>
#include "CSCMCDcmDiagNew.h"
#include "CSCDpin96DCMXferDiag.h"


using namespace std;
// using namespace csc;
using namespace CSC;
using namespace CSC::Diag;


   class CTaskBase;

   class CSCScramblerFuncTest
   {

    public:

     CSCScramblerFuncTest(int slot, CTaskBase *DCInterface);

     ~CSCScramblerFuncTest();

     bool 		init();

     teTaskResult 	runTest ( );

     void 		setVerbose( unsigned char level );

     bool 		fpgaRevCheck ( int memSize );
     int 		dpin96MemDepthCheck ( );
     bool               address_range_check(csc::UINT32 startAdd,csc::UINT32 vecCnt);

     // display contents of SCRAM map memory
     void
     displayScrambleMapMemoryData( csc::UINT32* pData);

     // generate expect data to compare test result
     void
     generateExpectTestData (int testMode, int vecCnt, csc::UINT32 mask2, csc::UINT32 mask1,
                                                       csc::UINT32 *pData, csc::UINT32 *pExpect);

     // overload function with only pattern and vector number
     void
     generateExpectTestData (int testMode, int vecCnt, csc::UINT32 tePatmask, csc::UINT32 tePat, csc::UINT32 *pExpect);

     // generate test patterns:  0 = walking 0, 1 = walking one, 2 =  incremental
     void
     create_DCMpattern( csc::UINT32 *patPtr, csc::UINT32 patMode, csc::UINT32 vecCnt );

     // move Dcm data block into data array
     void
     moveDcmtoDataArry( 	unsigned int 	icPage,
				csc::UINT32 	addr,
      				csc::UINT32 	count,
				csc::UINT32    *arrPtr  );

     // write test data to file
     bool
     writeTestDatToFile ( 	csc::UINT32 	*usrspcPtr,
				csc::UINT32 	*dcmArry,
				int 		buffSizeBlk,
				int		slot   );

     bool
     runDcmXfer (		const csc::UINT32 	startAddr_in,
				const csc::UINT32 	userVecCount_in,
				csc::UINT32 		*pData,
				csc::UINT32 		&mc_num,
				const CSC::Services::DCMFilterMode filterMode,
				const CSC::Services::DCMRecordSize recSize
					);

     void cleanup ( );

     int display_TestMessage;

     bool
     scramInputWordWidth(int m_slot,
			 	csc::UINT32 	vecCnt,
				csc::UINT32 	startAdd,
				int             testID);

     // check output enable bits are either on or off
     bool
     scramOutEnable(int m_slot,
			 	csc::UINT32 	vecCnt,
				csc::UINT32 	startAdd,
				int             testID);

     // check output enable bits turned on/off individually
     bool
     scramOutEnable1(int m_slot,
			 	csc::UINT32 	vecCnt,
				csc::UINT32 	startAdd,
				int             testID );

     // check map to cover all scram1 64 input bits [63:0]  and 48 scram2 input bits [95:48]
     bool
     scramOutMap1(int m_slot,
			 	csc::UINT32 	vecCnt,
				csc::UINT32 	startAdd,
				int         testID);

     // map walking one of all scram1 output bits to all 64 input bits [63:0] and
     // similarly all scram2 output bits to 48 input bits [95:48]
     bool
     scramOutMap2(int m_slot,
			 	csc::UINT32 	vecCnt,
				csc::UINT32 	startAdd,
				int         testID);

     // test large block of Dcm with only limited select test vectors scattered throughout the block
     bool
     memBoundaryTest(int m_slot,
			 	csc::UINT32 	vecCnt,
				csc::UINT32 	startAdd  );

     bool
     fillDcmtestData ( int            sourceVMC     = 0,
                      csc::UINT32  startDcm_Addr = 0,
                      int            dataWrdLength = 512,
                      const char     *testPattern  = "Walking one",
                      int            filterType    = 1            );


    protected:

     CSCMessageDriverInterface     *m_MsgIf ;
     csc::UINT32                    m_slot;
     std::stringstream    	    sout;
     csc::teOnlineMode 	            m_testerMode;
     CSCDPIN96DCMScramble 	   *m_pDCMScramble;
     CSCDPIN96VecBlkTrnsp_RevC     *m_pVecBlkTrnsp;
     CSCMCDcmDiagNew               *m_dcmMemPtr;
     CSCTHConfigMap                *pTHConfig;
     unsigned char 	           verboseLvl;

     CSC::Diag::Dpin96::CSCDpin96DCMXferDiag          *m_TestXfer;

     // compare vector by vector received data against expected data
     bool
     compareTestResult(int vecCnt, csc::UINT32 *recvPt, csc::UINT32 *exPt, int startTestID, const char * comment);

     // overload function compare received data with passed-in data words
     bool
     compareTestResult(int vecCnt, int testNum, csc::UINT32 dataWrdhi, csc::UINT32 beginAthi, csc::UINT32 cnthi,
                                                csc::UINT32 dataWrdlo, csc::UINT32 beginAtlo, csc::UINT32 cntlo,
                                                csc::UINT32 *exPt, int startTestID, const char * comment) ;


     /* The read/write SCRAM2 map memory and enable functions are provided
        here since the service layer does not support this psb at the present
     */

     bool
     writeDCMScrambleMemory2 ( 	int 	startIndex,
     				int 	endIndex,
			       csc::UINT32 	*pData   );


    bool
    writeDCM_SCRAM_PSB_ENABLE2( csc::UINT32 value);


     CSCDPIN96CardImp              *m_dpin96CardImp;

    private:

      CTaskBase                    *m_DCInterface;



   };


#endif  // _CSC_DPIN96_DCM_SCRAMBLER_FUNCTIONAL_TEST_H_










