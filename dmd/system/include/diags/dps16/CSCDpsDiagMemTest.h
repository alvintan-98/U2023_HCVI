#pragma once
//*******************************************************************************************
//
//    $Workfile:   CSCDpsDiagMemTest.h $
//
//--------------------------------------------------------------------------------------------------------------
//
//    Copyright(c) Credence Systems Inc., 2003
//
//    Version:    1.0
//
//    Author:
//
//    Description:
//
//--------------------------------------------------------------------------------------------------------------

#ifndef  __CSCDPS_DIAG_MEM_TEST_H__
#define  __CSCDPS_DIAG_MEM_TEST_H__


#include "CSCDpsDiagBaseClass.h"
#include "system/include/diags/common/CSCAbortTestException.h"

namespace CSC {
    namespace Diag {
	namespace Dps16 {

	    const int CAPTURE_MEMORY_SIZE = 0x20000;  // 128k
	    const int MAXNUMBER_OF_SITES  = 256;
	    const int MAXNUMBER_OF_GROUPS = 1024;
	    const int SEQ_MEMORY_SIZE     = 65536 / 2; // 64K

	    class CSCDpsDiagMemTest;

	    typedef void (CSCDpsDiagMemTest::*MemWriteFunc)(csc::UINT32*);
	    typedef void (CSCDpsDiagMemTest::*MemReadFunc)(csc::UINT32*);

	    class CSCDpsDiagMemTest : public CSC::Diag::Dps16::CSCDpsDiagBaseClass
		{
		public:

		    CSCDpsDiagMemTest(  const std::string &configuration,
					int                slot,
					CTaskBase         *dcInterface = 0 );


		    ~CSCDpsDiagMemTest();

		    teDiagResult  runTest();

		private:

		    void cleanup ( );

		    void initForAtestRun ( DpsMeasureParameter& dpsMsrParam,
					   DisplayStruct& display,
					   CSCDiagControl& control );

		    void initDisplayParam ( DisplayStruct& display,
					    CSCDiagControl& control );

		    void checkGroupMemory ( teDiagResult& testStatus );

		    void checkSiteMemory ( teDiagResult& testStatus );

		    void checkMemory ( teDiagResult& testStatus,
				       int memSize,
				       MemWriteFunc mWrite,
				       MemReadFunc  mRead,
				       csc::UINT32  startAddress  );

		    void fillWithPattern ( csc::UINT32* table,
					   csc::UINT32  val1,
					   csc::UINT32  val2,
					   int          size );

		    void fillWithAddress ( csc::UINT32* table,
					   int          memSize,
					   csc::UINT32  startOfAddress );


		    void fillWithWalkingOne ( csc::UINT32* table,
					      int          size );

		    void fillWithWalkingZero ( csc::UINT32* table,
					       int          size );

		    void readGroupMemory ( csc::UINT32* groupTable );

		    void writeGroupMemory ( csc::UINT32* groupTable );

		    void readSiteMemory ( csc::UINT32* groupTable );

		    void writeSiteMemory ( csc::UINT32* groupTable );
		    void readMemory ( csc::UINT32   startAdrs,
				      csc::UINT32*  data,
				      int           numberOfInts);

		    void checkData ( csc::UINT32*  expectedData,
				     csc::UINT32*  readData,
				     int           size,
				     teDiagResult& testStatus,
				     csc::UINT32   startAdrs );
		private:

		}; // class


	} // name space Dps
    } // name space Diag
} // namespace CSC



#endif // __CSCDPS_DIAG_SITE_MASK_H__
