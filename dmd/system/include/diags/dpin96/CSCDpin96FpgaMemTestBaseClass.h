#pragma once
//
//*******************************************************************
//
//	CSCDpin96FpgaMemTestBaseClass.h
//
//-------------------------------------------------------------------
//
// Copyright (C) 2007 Credence Systems Corporation
//
//_____________________________________________________________________________
//

#if !defined( __CSC_DPIN96_FPGA_MEM_TEST_BASE_CLASS_H__ )
#define __CSC_DPIN96_FPGA_MEM_TEST_BASE_CLASS_H__ 

#include <vector>
#include <string>

#include "time.h"

#include "DPIN96CardImp.h"

#include "DiagDisplayUtil.h"

#define NEW_FIRMWARE_ADDRESS    1

#if (!NEW_FIRMWARE_ADDRESS)
//---------------------------------------------------------------
// Address for vector memoy controll
static const unsigned int VMC_VMM_TEST_DATA_0_ADRS         = 0x80A000;
static const unsigned int VMC_VMM_MASK_DATA_0_ADRS         = 0x80A01C;
static const unsigned int VMC_VMM_EXPECT_DATA_0_ADRS       = 0x80A038;

static const unsigned int VMC_VMM_START_PTR_ADRS           = 0x80A054;
static const unsigned int VMC_VMM_END_PTR_ADRS             = 0x80A058;
static const unsigned int VMC_VMM_CSR_ADRS                 = 0x80A05C;

static const unsigned int VMC_VMM_ERROR_COUNT_ADRS         = 0x80A060;
static const unsigned int VMC_VMM_ERROR_ADRS_ADRS          = 0x80A064;

//----------------------------------------------------------------
// Address for capture memory controll
static const unsigned int VMC_DCM_TEST_DATA_0_ADRS         = 0x80A080;
static const unsigned int VMC_DCM_MASK_DATA_0_ADRS         = 0x80A08C;
static const unsigned int VMC_DCM_EXPECT_DATA_0_ADRS       = 0x80A098;

static const unsigned int VMC_DCM_START_PTR_ADRS           = 0x80A0A4;
static const unsigned int VMC_DCM_END_PTR_ADRS             = 0x80A0A8;
static const unsigned int VMC_DCM_CSR_ADRS                 = 0x80A0AC;

static const unsigned int VMC_DCM_ERROR_COUNT_ADRS         = 0x80A0B0;
static const unsigned int VMC_DCM_ERROR_ADRS_ADRS          = 0x80A0B4;
#else  // NEW_FIRMWARE_ADDRESS
//---------------------------------------------------------------
// Address for vector memoy controll
static const unsigned int VMC_VMM_TEST_DATA_0_ADRS         = 0x804F00;
static const unsigned int VMC_VMM_MASK_DATA_0_ADRS         = 0x804F1C;
static const unsigned int VMC_VMM_EXPECT_DATA_0_ADRS       = 0x804F38;

static const unsigned int VMC_VMM_START_PTR_ADRS           = 0x804F54;
static const unsigned int VMC_VMM_END_PTR_ADRS             = 0x804F58;
static const unsigned int VMC_VMM_CSR_ADRS                 = 0x804F5C;

static const unsigned int VMC_VMM_ERROR_COUNT_ADRS         = 0x804F60;
static const unsigned int VMC_VMM_ERROR_ADRS_ADRS          = 0x804F64;

static const unsigned int VMC_VLC_CSR_ADRS                 = 0x804080;

//----------------------------------------------------------------
// Address for capture memory controll
static const unsigned int VMC_DCM_TEST_DATA_0_ADRS         = 0x805F80;
static const unsigned int VMC_DCM_MASK_DATA_0_ADRS         = 0x805F8C;
static const unsigned int VMC_DCM_EXPECT_DATA_0_ADRS       = 0x805F98;

static const unsigned int VMC_DCM_START_PTR_ADRS           = 0x805FA4;
static const unsigned int VMC_DCM_END_PTR_ADRS             = 0x805FA8;
static const unsigned int VMC_DCM_CSR_ADRS                 = 0x805FAC;

static const unsigned int VMC_DCM_ERROR_COUNT_ADRS         = 0x805FB0;
static const unsigned int VMC_DCM_ERROR_ADRS_ADRS          = 0x805FB4;
#endif // NEW_FIRMWARE_ADDRESS

static const unsigned int VMC_CLC_CSR_ADRS                 = 0x805020;
static const unsigned int VMC_CLC_PTR_ADRS                 = 0x805000;

//----------------------------------------------------------------
// status register bits of vector memory
static const unsigned int VMC_VMM_FILL_AND_COMPARE_MEMORY_CMD= 0x0001;
static const unsigned int VMC_VMM_FILL_MEMORY_CMD            = 0x0002;
static const unsigned int VMC_VMM_INSERT_VECTOR_CMD          = 0x0003;
static const unsigned int VMC_VMM_DELET_VECTOR_CMD           = 0x0004;
// static const unsigned int VMC_VMM_STOP_ON_ERROR           = 0x0010;
static const unsigned int VMC_VMM_SHIFT_DATA                 = 0x0020;
static const unsigned int VMC_VMM_START                      = 0x8040;
static const unsigned int VMC_VMM_RESET                      = 0x8080;
static const unsigned int VMC_VMM_RESET_CLEAR                = 0x8000;
static const unsigned int VMC_VMM_DONE                       = 0x8000;
//----------------------------------------------------------------
// status register bits of capture memory
static const unsigned int VMC_DCM_FILL_AND_COMPARE_MEMORY_CMD= 0x0001;
static const unsigned int VMC_DCM_FILL_MEMORY_CMD            = 0x0002;
// static const unsigned int CMC_DCM_STOP_ON_ERROR           = 0x0010;
static const unsigned int VMC_DCM_SHIFT_DATA                 = 0x0020;
static const unsigned int VMC_DCM_START                      = 0x8040;
static const unsigned int VMC_DCM_RESET                      = 0x8080;
static const unsigned int VMC_DCM_RESET_CLEAR                = 0x8000;
static const unsigned int VMC_DCM_DONE                       = 0x8000;

static const unsigned int VMC_DCM_FAIL_BIT_MASK              = 0xE0000;

static const unsigned int VMC_FAIL_BIT_MASK                  = 0xFE0000;
static const unsigned int VMC_FAIL_MEM_START_BITS            = 17;

static const unsigned int VMC_VMM_BUSY                       = 0x10000;
static const unsigned int VMC_DCM_BUSY                       = 0x10000;

//------------------------------------------------------------------------------
//

// bits definitions of VMC_VLC_CSR register
static const unsigned int VMC_VLC_CSR_RAM_TYPE               = 0x80000000;
static const unsigned int VMC_VLC_CSR_64M_VEC                = 0x40000000;
static const unsigned int VMC_VLC_CSR_VEC_DEPTH              = 0x20000000; // Software setting, 1:64M 0:32M

static const unsigned int ADRS_INC                         = 4;

static const unsigned int c_VMM_MemSize                    = 0x4000000;
static const unsigned int c_DCM_MemSize                    = 0x2000000;

//------------------------------------------------------------------------------
//

enum vecMemDepth
{
	VEC_DEPTH_32M,
	VEC_DEPTH_64M
};

class UnaryOperator {
 public:
    virtual void operator( ) ( unsigned int& data ) = 0;
    virtual ~UnaryOperator() {}
};

class OperatorNoOp : public UnaryOperator {
 public:
    void operator( ) ( unsigned int& data ) { }
};

class ShiftByOneOperator : public UnaryOperator {
 public:
    void operator( ) ( unsigned int& data ) {
	unsigned int msb = (data & 0x80000000 ) != 0 ;
	data = (data << 1) | msb;
	if ( data == 0 ) data = ~1;
    }
};

class Increment : public UnaryOperator {
 public:
    void operator( ) ( unsigned int& data ) {
	data += 1;
    }
};

class Decrement : public UnaryOperator {
 public:
    void operator( ) ( unsigned int& data ) {
	data -= 1;
    }
};

class Increment16Bits : public UnaryOperator {
 public:
    void operator( ) ( unsigned int& data ) {
	unsigned short int* shortInt = (unsigned short int*)(&data);
	shortInt[ 0 ] += 1;
	shortInt[ 1 ] += 1;
    }
};

class UnaryOperatorWrapper {
 public:
    UnaryOperatorWrapper ( UnaryOperator*  unaryOperator ) : m_operator ( unaryOperator ) {}

    void operator ( )( unsigned int& data ) { 
	(*m_operator)( data );
    }

 private:
    UnaryOperator* m_operator;
};

//------------------------------------------------------------------------------
//

class CSCDpin96FpgaMemTestBaseClass {
 public:
    typedef void (CSCDpin96FpgaMemTestBaseClass::*TestFuncPtr)( bool&,
								unsigned int );



    CSCDpin96FpgaMemTestBaseClass(int slot, CTaskBase *dcInterface);

    virtual ~CSCDpin96FpgaMemTestBaseClass ( );

    bool fpgaSupportsInsertDelet ( );

 protected:
	
    void readArgs ( );

    void getArg ( const std::string& argName,
		  unsigned int&      argValue );

    void setArg ( const std::string& argName,
		  unsigned int       argValue );

    void setupParams ( unsigned int& startAddress, 
		       unsigned int& numberOfVector );

    void operateOnData ( std::vector<unsigned int>& data,
			 UnaryOperator&             unaryOperator,
			 unsigned int                numOfTimes );
    void vmcVmmDone ( unsigned int icPage,
		      unsigned int cmdStatusRegister);

    void vmcVmmClearCmds ( unsigned int icPage,
			   unsigned int cmdStatusRegister);

    void vmcVmmStart ( unsigned int icPage,
		       unsigned int cmdStatusRegister);

	vecMemDepth checkVectorDepth ( );

    void setVmcVmmStartEndAddress ( unsigned int icPage,
				    unsigned int startAdrsRegister,
				    unsigned int endAdrsRegister,
				    unsigned int startAddress,
				    unsigned int endAddress );


    void  vmcVmmExecuteCmd ( unsigned int icPage,
			     unsigned int cmdStatusRegister,
			     unsigned int startAdrsRegister,
			     unsigned int endAdrsRegister,
			     unsigned int cmd,
			     unsigned int startAddress,
			     unsigned int endAddress,
			     bool         clear = true);

    void vmcVmmDoneAndClear ( unsigned int icPage, 
                              unsigned int cmdStatusRegister);

    void injectError (unsigned int icPage,
		      unsigned int adrs,
		      unsigned int memFlags);


    void reportAtestResult ( bool testPassed );

    void checkRegisterValue ( bool&              overAllTestPassed,
			      unsigned int       address,
			      unsigned int       expectedValue,
			      unsigned int       actualValue,
			      unsigned int       mask,
				  int 				 testID,
			      const std::string& dataName = "");

    void waitForBusyDone ( unsigned int icPage,
			   unsigned int statusRegister );

    void initVmc ( );

    virtual void readAVmmVector ( unsigned int               icPage,
				  std::vector<unsigned int>& data ) = 0;

    virtual void readAVmmVector ( unsigned int               icPage,
				  unsigned int               address,
				  std::vector<unsigned int>& data) = 0;

    virtual void writeAVmmVector ( unsigned int               icPage,
				   unsigned int               address,
				   std::vector<unsigned int>& data) = 0;


    virtual void testFillMemory ( bool&         overAllTestPassed,
				  unsigned int  icPage ) = 0;

    virtual void testVmmMemoryUsingFpga ( bool&         overAllTestPassed,
					  unsigned int  icPage ) = 0;

    virtual void setVmmVectorStartAddress ( unsigned int icPage,
					    unsigned int startAddress ) = 0;

    virtual void incrementVmcVectorAddress ( unsigned int icPage ) = 0;

    // This function calls GenericDlog::getTestID(), so be shure that you called 
    // GenericDlog::setTestID(...) before calling this function
    void  verifyDramData ( bool&         overAllTestPassed,
			  unsigned int               icPage,
			  std::vector<unsigned int>& dataArg,
			  UnaryOperator&             unaryOperator,
			  unsigned int               startAddress,
			  unsigned int               numberOfVectorsToVerify,
              const char*                comment,
			  bool                       updateDataArg = true);

    void runAtest ( bool& overAllTestPassed,
		    unsigned int          icPage,
		    TestFuncPtr           testFunc);

    void displaySubTitle ( const std::string& subtitle,
			   unsigned int       startAddress,
			   unsigned int       numberOfVectors );
    
    /* 
    * if for datalogging memories which are over 32 bits wide.
    * It is called inside the memory-address loop
    * Returns true if the memory address passed, false = fail.
    * (the caller uses the return value to count fails).
    *
    * The caller is expected to restrict the number of fails logged.
    * See the Wiki page http://ca-wiki.ltx.com/twiki/bin/view/DCV/TestID
    * After the memory loop, the caller also logs the total number of failures,
    * which sets the task results and updates the datalog summary.
    *
    * When reporting a failure, the full-width expected value is printed
    * preceded by its address, followed by the full-width actual value.
    * For vector memory, full-width is represented as seven, 32-bit hex values.
    * Messages are formatted into an ostringstream,
    * and then printed using GenericDlog->DLogTestMessage().
    */
    
    bool compareAndDisplay (
        unsigned int          address,
        std::vector<unsigned int>& expectedData,
        std::vector<unsigned int>& actualData );
    
    // Use this function to set pass, fail and total counters 
    // (m_passCount, m_failCount and m_totalCount) to zero
    // and to set max fail count (m_maxFailCount).
    // The maxFail argument used to set max fail count
    void initCounter(int maxFail = 20);

 //Khang changed from protected to public to pass compilation
 public:
    virtual void testFillAndShiftMemory ( bool&         overAllTestPassed,
					  unsigned int  icPage ) = 0;

    virtual void testInsertVector ( bool&         overAllTestPassed,
				    unsigned int  icPage ) {  ; }

    virtual void testDeleteVector ( bool&         overAllTestPassed,
				    unsigned int  icPage ) { ; }

 private:

    CSCDPIN96CardImp* createDpin96Instrument(int slot);

 protected:
    int                          m_slot;

    CSCDPIN96CardImp*            m_dpin96CardImp;

    CSC::Diag::DiagDisplayUtil*  m_diagDisplayUtil;
    
    CTaskBase*                   m_DCInterface;

    unsigned int            m_vmcVmmCsr;

    int                          m_hdrFlag;

    int                          m_timeout;

    int                          m_numberOfTimeTestIsToBeRun;

    int                          m_numberOfTimesTestIsRun;

    double                       m_lastPercentage;

    std::map<std::string, unsigned int > m_userArgs;

    int                          m_totalCount;

    int                          m_maxFailCount;

    int                          m_failCount;
    
    int                          m_passCount;

 private:

};

#endif // _CSC_DPIN96_FPGA_MEM_TEST_BASE_CLASS_H__
