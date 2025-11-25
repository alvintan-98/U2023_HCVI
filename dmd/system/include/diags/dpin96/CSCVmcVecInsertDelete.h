#pragma once
//
//*******************************************************************
//
//	CSCVmcVecInsertDelete.h
//
//-------------------------------------------------------------------
//
// Copyright (C) 2006 Credence Systems Corporation
//
//_____________________________________________________________________________
//

#if !defined( __CSC_VMC_VEC_INSERT_DELETE_H__ )
#define __CSC_VMC_VEC_INSERT_DELETE_H__

#include <vector>
#include <string>



#include "CSCDpin96FpgaMemTestBaseClass.h"

//------------------------------------------------------------------------------
//

class CTaskBase;

class CSCVmcVecInsertDelete : public CSCDpin96FpgaMemTestBaseClass {

 public:

    enum eTestFlag {
	eTestFill,
	eTestShiftAdnFill,
	eTestUsingFpga,
	eTestInsert,
	eTestDelete,
	eTestAll,
    };

 public:
    CSCVmcVecInsertDelete(int slot, CTaskBase *dcInterface);

    ~CSCVmcVecInsertDelete ( );

    void setTestFlag ( eTestFlag eWhatToTest );

    teTaskResult runTest ( );

 private:
    CSCVmcVecInsertDelete ( );
    CSCVmcVecInsertDelete( CSCVmcVecInsertDelete& rhs );


    CSCDPIN96CardImp *createDpin96Instrument(int slot);

    void testFillCommon ( bool&                      overAllTestPassed ,
			  unsigned int               icPage,
			  std::vector<unsigned int>& data,
			  unsigned int               startAddress,
			  unsigned int               numberOfVector,
			  bool                       shiftData,
			  UnaryOperator&             unaryOperator,
              const char*                comment);

    void testFillMemory ( bool&        overAllTestPassed,
			  unsigned int icPage);

    void testFillAndShiftMemory ( bool&        overAllTestPassed,
				  unsigned int icPage);

    void testDeleteVector ( bool&        overAllTestPassed,
			    unsigned int icPage);

    void testInsertVector ( bool&        overAllTestPassed,
			    unsigned int icPage);

    void checkVmmMemoryTestRegs ( bool&        overAllTestPassed,
				  unsigned int icPage,
				  unsigned int expectedFailFlags,
				  unsigned int expectedNumOfFail,
				  unsigned int expectedFailAdrs,
				  int		   testID);

    void testVmmMemoryUsingFpga ( bool&        overAllTestPassed,
				  unsigned int icPage);


    void clearDram ( unsigned int icPage,
		     unsigned int startAddress,
		     unsigned int numberOfVectors,
		     bool         useFpga);


    void writeDramData ( unsigned int                icPage,
			 unsigned int                startAddress,
			 std::vector<unsigned int>&  data,
			 unsigned int                numberOfVectorsToWrite,
			 UnaryOperator&              unaryOperator );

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

    void checkForClearedData ( bool&        overAllTestPassed,
			       unsigned int icPage,
			       unsigned int startAddress,
			       unsigned int numberOfVectors,
				   int			testID);

    void vmcVmmInsertAvector ( unsigned int  icPage,
			      unsigned int  insertStartaddress,
			      unsigned int  nsertEndaddress );

    void vmcVmmDeleteAvector ( unsigned int  icPage,
			      unsigned int  deletStartaddress,
			      unsigned int  deletEndaddress );

    void cleanup ( );

 private:

    eTestFlag     m_testFlag;

};

#endif  // __CSC_VMC_VEC_INSERT_DELETE_H__
