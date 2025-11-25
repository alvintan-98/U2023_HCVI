#pragma once
//
//*******************************************************************
//
//	CSCMCDcmDiagNew.h
//
//-------------------------------------------------------------------
//
// Copyright (C) 2008 Credence Systems Corporation
//
//_____________________________________________________________________________
//

#if !defined( __CSC_MC_DCM_DIAG_NEW_H__ )
#define __CSC_MC_DCM_DIAG_NEW_H__




#include "CSCDpin96FpgaMemTestBaseClass.h"

//------------------------------------------------------------------------------
//

class CTaskBase;

class CSCMCDcmDiagNew : public CSCDpin96FpgaMemTestBaseClass {

 public:
    CSCMCDcmDiagNew(int slot, CTaskBase *dcInterface);

    ~CSCMCDcmDiagNew ( );

    virtual void testFillAndShiftMemory (bool& overAllTestPassed,
                        unsigned int icPage);

    teTaskResult dramReadWriteTest (void);

    //***********************************************************************
    //* Load All one data to the DCM
    //* Input:
    //*       fillStartAddress  : Vector address for pattern starts.
    //*       count             : Number of the patterns repeated
    //***********************************************************************
    void vmcDcmFillMemoryAllOne ( unsigned int            icPage,
                                  unsigned int            fillStartAddress,
                                  unsigned int            count = 1);

    //***********************************************************************
    //* Load walking-one pattern to DCM
    //* Input:
    //*       fillStartAddress  : Vector address for pattern starts.
    //*       count             : Number of the patterns repeated
    //***********************************************************************
    void vmcDcmFillMemoryWalkingOne ( unsigned int        icPage,
                                      unsigned int        fillStartAddress,
                                      unsigned int        repeatCount = 1);

 private:
    CSCMCDcmDiagNew ( );
    CSCMCDcmDiagNew( CSCMCDcmDiagNew& rhs );

    //**************************************************************
    //* All pure virtual functions
    //**************************************************************
    void writeAVmmVector (unsigned int icPage, unsigned int address,
		        std::vector<unsigned int>& data);

    void testFillMemory (bool& overAllTestPassed, unsigned int  icPage );

    void testVmmMemoryUsingFpga (bool& overAllTestPassed, unsigned int icPage );

    void incrementVmcVectorAddress (unsigned int icPage );


    CSCDPIN96CardImp* createDpin96Instrument(int slot);

    bool checkDcmMemoryTestRegs (unsigned int icPage, csc::UINT32 pattern1,
                                 csc::UINT32 pattern2, int testID);

    void readAVmmVector ( unsigned int               icPage,
			  std::vector<unsigned int>& data );

    void readAVmmVector ( unsigned int               icPage,
			  unsigned int               address,
			  std::vector<unsigned int>& data);

    void setVmmVectorStartAddress ( unsigned int icPage,
				    unsigned int startAddress );

    void waitForVmcBusyDone ( unsigned int icPage );

    void vmcDcmFillMemory ( unsigned int               icPage,
			    unsigned int               fillStartaddress,
			    unsigned int               fillEndaddress,
			    bool                       shiftData,
			    std::vector<unsigned int>& fillData);

    void vmcDcmFillAndCompareMemory(unsigned int               icPage,
				    unsigned int               fillStartaddress,
				    unsigned int               fillEndaddress,
				    bool                       shiftData,
				    std::vector<unsigned int>& fillData,
				    std::vector<unsigned int>& compareData);

    void setVmcDcmTestData ( unsigned int               icPage,
			     std::vector<unsigned int>& data );

    void setVmcDcmMaskData ( unsigned int               icPage,
			     std::vector<unsigned int>& data );

    void setVmcDcmExpectData ( unsigned int               icPage,
			       std::vector<unsigned int>& data );

    void setVmcDcmDataRegisters ( unsigned int               icPage,
				  unsigned int               address,
				  std::vector<unsigned int>& data );

    void setVmcDcmDirectDataRegisters ( unsigned int               icPage,
				        unsigned int               address,
				        unsigned int *             data);

    void checkForClearedData ( bool&        overAllTestPassed,
			       unsigned int icPage,
			       unsigned int startAddress,
			       unsigned int numberOfVectors );

    void cleanup ( );

 private:
    int                 m_slot;
    bool                m_dpin32M;
    unsigned int        m_maxAddress;
    CTaskBase *         m_DCInterface;

    std::stringstream   sout;
};

#endif  // __CSC_MC_DCM_DIAG_NEW_H__
