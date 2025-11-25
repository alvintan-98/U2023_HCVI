#pragma once
//
//*******************************************************************
//
//	CSCMCDramDiagNew.h
//
//-------------------------------------------------------------------
//
// Copyright (C) 2007 Credence Systems Corporation
//
//_____________________________________________________________________________
//

#if !defined( __CSC_MC_DRAM_DIAG_NEW_H__ )
#define __CSC_MC_DRAM_DIAG_NEW_H__




#include "CSCDpin96FpgaMemTestBaseClass.h"

//------------------------------------------------------------------------------
//

class CTaskBase;

class CSCMCDramDiagNew : public CSCDpin96FpgaMemTestBaseClass {

 public:
    CSCMCDramDiagNew(int slot, CTaskBase *dcInterface);

    ~CSCMCDramDiagNew ( );

    virtual void testFillAndShiftMemory (bool& overAllTestPassed,
                        unsigned int icPage);

    teTaskResult dramReadWriteTest (void);

 private:
    CSCMCDramDiagNew ( );
    CSCMCDramDiagNew( CSCMCDramDiagNew& rhs );

    //**************************************************************
    //* All pure virtual functions
    //**************************************************************
    void writeAVmmVector (unsigned int icPage, unsigned int address,
		        std::vector<unsigned int>& data);

    void testFillMemory (bool& overAllTestPassed, unsigned int  icPage );

    void testVmmMemoryUsingFpga (bool& overAllTestPassed, unsigned int icPage );

    void incrementVmcVectorAddress (unsigned int icPage );


    CSCDPIN96CardImp* createDpin96Instrument(int slot);

    bool checkVmmMemoryTestRegs (unsigned int icPage, csc::UINT32 pattern1,
                                 csc::UINT32 pattern2, int testID);

    void readAVmmVector ( unsigned int               icPage,
			  std::vector<unsigned int>& data );

    void readAVmmVector ( unsigned int               icPage,
			  unsigned int               address,
			  std::vector<unsigned int>& data);

    void setVmmVectorStartAddress ( unsigned int icPage,
				    unsigned int startAddress );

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
			       unsigned int numberOfVectors );

    void cleanup ( );

 private:
    int                 m_slot;
    CTaskBase *         m_DCInterface;

    std::stringstream   sout;
};

#endif  // __CSC_MC_DRAM_DIAG_NEW_H__
