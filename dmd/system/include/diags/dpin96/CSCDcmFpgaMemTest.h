#pragma once
//
//*******************************************************************
//
//	CSCDcmFpgaMemTest.h
//
//-------------------------------------------------------------------
//
// Copyright (C) 2006 Credence Systems Corporation
//
//_____________________________________________________________________________
//

#if !defined( __CSC_DCM_FPGA_MEM_TEST_H__ )
#define __CSC_DCM_FPGA_MEM_TEST_H__

#include <vector>
#include <string>



#include "CSCDpin96FpgaMemTestBaseClass.h"

//------------------------------------------------------------------------------
//

class CTaskBase;

class CSCDcmFpgaMemTest : public CSCDpin96FpgaMemTestBaseClass {

 public:

    enum eTestFlag {
	eTestFill,
	eTestShiftAdnFill,
	eTestUsingFpga,
	eTestAll,
    };

 public:
    CSCDcmFpgaMemTest(int slot, CTaskBase *dcInterface);

    ~CSCDcmFpgaMemTest ( );

    void setTestFlag ( eTestFlag eWhatToTest );

    teTaskResult runTest ( );

 private:
    CSCDcmFpgaMemTest ( );
    CSCDcmFpgaMemTest( CSCDcmFpgaMemTest& rhs );


    CSCDPIN96CardImp *createDpin96Instrument(int slot);

    void testFillCommon ( bool&                      overAllTestPassed ,
			  unsigned int               icPage,
			  std::vector<unsigned int>& data,
			  unsigned int               startAddress,
			  unsigned int               numberOfVector,
			  bool                       shiftData,
			  UnaryOperator&             unaryOperator,
              const char *               comment);

    void testFillMemory ( bool&        overAllTestPassed,
			  unsigned int icPage);

    void testFillAndShiftMemory ( bool&        overAllTestPassed,
				  unsigned int icPage);

    void checkVmmMemoryTestRegs ( bool&        overAllTestPassed,
				  unsigned int icPage,
				  unsigned int expectedFailFlags,
				  unsigned int expectedNumOfFail,
				  unsigned int expectedFailAdrs,
				  int		   testID);

    void testVmmMemoryUsingFpga ( bool&        overAllTestPassed,
				  unsigned int icPage);


    void writeAVmmVector ( unsigned int               icPage,
			   std::vector<unsigned int>& data);

    void writeAVmmVector ( unsigned int               icPage,
			   unsigned int               address,
			   std::vector<unsigned int>& data);

    void readAVmmVector ( unsigned int               icPage,
			  std::vector<unsigned int>& data );

    void readAVmmVector ( unsigned int               icPage,
			  unsigned int               address,
			  std::vector<unsigned int>& data);

    void setVmmVectorStartAddress ( unsigned int icPage,
				    unsigned int startAddress );

    void incrementVmcVectorAddress ( unsigned int icPage );

    void flushVLCtoDram( unsigned int icPage );


    void waitForVmcBusyDone ( unsigned int icPage );

    void vmcVmmfillMemory ( unsigned int               icPage,
			    unsigned int               fillStartaddress,
			    unsigned int               fillEndaddress,
			    bool                       shiftData,
			    std::vector<unsigned int>& fillData);

    void vmcVmmfillAndCompareMemory ( unsigned int               icPage,
				      unsigned int               fillStartaddress,
				      unsigned int               fillEndaddress,
				      bool                       shiftData,
				      std::vector<unsigned int>& fillData,
				      std::vector<unsigned int>& compareData);

    void setVmcVmmTestData ( unsigned int               icPage,
			     std::vector<unsigned int>& data );

    void setVmcVmmMaskData ( unsigned int               icPage,
			     std::vector<unsigned int>& data );

    void setVmcVmmExpectData ( unsigned int               icPage,
			       std::vector<unsigned int>& data );

    void setVmcVmmDataRegisters ( unsigned int               icPage,
				  unsigned int               address,
				  std::vector<unsigned int>& data );

    void cleanup ( );

 private:

    unsigned int     m_testFlag;
};

#endif  // __CSC_DCM_FPGA_MEM_TEST_H__
