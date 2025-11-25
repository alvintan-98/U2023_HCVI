#pragma once
#if !defined(_CSCMCDRAMDIAG2_H_)
#define  _CSCMCDRAMDIAG2_H_

//##ModelId=4194F3F400F4
#include <string>
#include <sstream>
#include <vector>
#include <iostream>
#include "DPIN96CardImp.h"
#include <set>
#include <map>
#include "DiagCommonValues.h"
#include "dcTaskBase.h"

#define DPIN96_REV_C  1

// Gerald has redefined this register.  It now controls the number
// of times that SRAM reload (aka background reload) will be performed.
// Priming SRAM counts as two reload operations.
#define A_MC_RELOAD_COUNT  (A_MC_RLD_CNT)
#define M_MC_RELOAD_COUNT  (M_MC_RLD_CNT)
#define S_MC_RELOAD_COUNT  (S_MC_RLD_CNT)


class CSCMCDramDiag2 : public CTaskBase  {

public:

// default xtor
//##ModelId=4194F3F802F8
CSCMCDramDiag2(void) ;

// SPE controller official xtor
//##ModelId=4194F3F80302
CSCMCDramDiag2(std::string config, int slot);

   //##ModelId=4194F3F8030C
virtual ~CSCMCDramDiag2() ;

// Not currently used:
   virtual void registerTask();
   virtual int  runTask();

// Reset the memory controller, and init DRAM.
// Gerald says we need to do this once per process,
// or perhaps once per power-up.
//##ModelId=4194F3F8033F
void mc_init(csc::UINT32 pageData);

// This function will wait until MC_DM_STAT (the Dram
// busy flag) goes low, or until the specified number
// of loop iterations has timed out.  This routine
// assumes that MC_DM_STAT is already high (1) upon
// entry.  If you don't want to blindly assume that,
// then call wait_for_dram_busy().
//##ModelId=4194F3F80348
int check_dram_busy(unsigned int pageData, unsigned int timeout);


// Check to see if a pattern is running in Omni.
// This checks a single omni only!
//##ModelId=4194F3F8035D
int check_pg_busy(unsigned int pageData, unsigned int timeout);

// Check the status of the main DPIN96 instruction FIFO.
// It is 512 words (instructions) deep, but here we will
// pause if the (current) depth exceeds 8 words.
//##ModelId=4194F3F8037B
int check_bi_fifo_busy(unsigned int timeout);

// Parse / interpret environment variables pertaining to MC diags.
//##ModelId=4194F3F80398
void getEnvir(void);


   //##ModelId=4194F3F80209
static const int MAX_BOARDS = 40;
   //##ModelId=4194F3F80212
static const int NUM_EDGE_SET = 2;

#if defined(DPIN96_REV_B)
   //##ModelId=4194F3F80213
static const int MC_DRAM_MACRO_SABC    = 0x0;
#endif
#if defined(DPIN96_REV_C)
static const int MC_DRAM_MACRO_SOURCE_DATA   = 0x0;
static const int MC_DRAM_MACRO_CAPTURE_DATA  = 0x1;
#endif

   //##ModelId=4194F3F8021C
static const unsigned int MC_VEC_WIDTH_3BIT     = 0x0;
   //##ModelId=4194F3F8021D
static const unsigned int MC_VEC_WIDTH_4BIT     = 0x1;
   //##ModelId=4194F3F80226
static const int MC_VEC_XOR_OFF        = 0x0;
   //##ModelId=4194F3F80227
static const unsigned int SELECT_SRAM_0         = 0;
   //##ModelId=4194F3F80230
static const unsigned int SELECT_SRAM_1         = 1;
   //##ModelId=4194F3F80231
static const int RAM_DATA_SHIFT        = 16;

   //##ModelId=4194F3F8023A
static const int MC_NO_DIAGS  = 0x0;
   //##ModelId=4194F3F8023B
static const int DRAM_RW_TEST = 0x1;
   //##ModelId=4194F3F80244
static const int DRAM_BURST_TEST = 0x2;
   //##ModelId=4194F3F80245
static const int SRAM_RW_TEST = 0x4;
   //##ModelId=4194F3F8024E
static const int DMA_TRANSFER_TEST = 0x8;
   //##ModelId=4194F3F80258
static const int PRIME_SRAM_TEST = 0x10;
   //##ModelId=4194F3F80259
static const int PATTERN_BURST_TEST = 0x20;
   //##ModelId=4194F3F80262
static const int PATTERN_BURST_TEST_8K = 0x40;
   //##ModelId=4194F3F80263
static const int REPEAT_TEST = 0x80;
   //##ModelId=4194F3F8026C
static const int MULT_REPEAT_TEST = 0x100;
   //##ModelId=4194F3F8026D
static const int MC_ALL_DIAGS = 0xFFFFFFFF;

private:

std::stringstream sout;

   //##ModelId=4194F3F80276
int m_histCycCnt[64];  // same size as history RAM

    // Since capture memory can be up to 16 million records deep,
    // the STILtag array is allocated dynamically.
int *m_capMemSTILtag;
static const int MAX_CAPTURE_MEMORY_DEPTH = 16*1024*1024;

   //##ModelId=4194F3F80281
unsigned int m_slot;

   //##ModelId=4194F3F8028B
CSC::Diag::teDatalogLevel m_datalog_level;
unsigned int   m_num_vectors_static;
unsigned int   m_num_vectors_functional;

   //##ModelId=4194F3F8029E
unsigned int   m_start_address;
   //##ModelId=4194F3F802A8
unsigned int   m_address_increment;
   //##ModelId=4194F3F802B2
unsigned int   m_max_fail;
   //##ModelId=4194F3F802B3
bool           m_enable_init;
   //##ModelId=4194F3F802BC
unsigned int   m_period;
   //##ModelId=4194F3F802C6
unsigned int   m_period_decr;
   //##ModelId=4194F3F802C7
unsigned int   m_reload_count;
   //##ModelId=4194F3F802D0
unsigned int   m_sleep_interval;
   //##ModelId=4194F3F802DA
unsigned int   m_boardOffset;

   //##ModelId=4194F3F802DC
CSCDPIN96CardImp  *pDPIN96;
   //##ModelId=4194F3F802EF
CSCKalosRT        *pRT;


public:


    void setPeriod(unsigned int p);
    unsigned int getPeriod(unsigned int& p);
    double getPeriod(double& p);

int MCDramDiag_init(unsigned int slot, unsigned int slice);
void MCDramDiag_cleanup(void);



// Set up the minimum necessities in history RAM for purposes
// of running the MC to OMNI transfer test:
//     - Clear history RAM
//     - Log all vectors / cycles
//##ModelId=4194F3F900CA
void setup_history_ram(csc::UINT32 pageData, int brdOffset);


// Program Omni timeset ram (TG_TS_RAM) -- this version uses RTlib functions
//##ModelId=4194F3F900D5
void setup_tset(csc::UINT32 pageData, csc_rt::UINT *vplist);


// Program Omni format ram (TG_FS_RAM) -- this version uses RTlib functions
//##ModelId=4194F3F900F1
void setup_fset(csc::UINT32 pageData, csc_rt::UINT *vplist);


   //##ModelId=4194F3F900FB
void setup_period_ram(csc::UINT32 pageData);


// Load the URAM program for diags -- using RT lib functions.
// Set up the minimum necessities in URAM for purposes
// of running the MC to OMNI transfer test:
//     - DRAM or SRAM start address
//     - LVM Cycle Count
//##ModelId=4194F3F900FD
void setup_uram(csc::UINT32 pageData, int startAddr,
      csc::UINT32 cycCount, csc::UINT32 stopAddr );

void setup_capture_ram(unsigned int mcSection);



// This function loads a binary test pattern (i.e. vector data)
// into DRAM in the specified DPIN96 board and memory controller.
// It uses a very low-level approach.
// This func always uses DRAM macro 0 (SABC) and 3-bit vector
// width mode.
// Count must be an integer multiple of 6.
//##ModelId=4194F3F9011A
void load_test_pattern(csc::UINT32 pageData, csc::UINT32 addr,
       csc::UINT32 count );


void load_test_pattern_fail_cap_mem(csc::UINT32 pageData,
      csc::UINT32 start_addr,
      csc::UINT32 vecDepth, csc::UINT32& expectFailCount,
      csc::UINT32& expectLFSR, csc::UINT32& cycleCount, bool load_dram );


// This function is used to manually prime the SRAM.
// This is necessary to make sure vector data is present in SRAM 0
// when a pattern burst starts.
//##ModelId=4194F3F9023C
void transfer_dram_to_sram(csc::UINT32 pageData,
      csc::UINT32 addr, csc::UINT32 count );

   //##ModelId=4194F3F90247
int dumpHistoryRAM(csc::UINT32 omniPage, int brdOffset);
int dumpHistoryRAM(csc::UINT32 omniPage, int brdOffset, unsigned int &startTestID);

csc::UINT32
dumpFailCaptureMem(csc::UINT32 pageData, csc::UINT32 addr,
      csc::UINT32 numRecords, unsigned int & testID);


int displayFailSignature(csc::UINT32 page, int brdOffset,
      int expectCycCount, unsigned int expectFailCount,
      unsigned int expectLFSR, unsigned int &startTestID);

   //##ModelId=4194F3F9028B
void initDpin96Board(int brdOffset);

   //##ModelId=4194F3F9028D
void setOmniLoopback(RtTgErrLoop mode);


CSC::Diag::teDiagResult
mc_deep_capture_tagged_test(csc::UINT32 section, int brdOffset, bool load_dram);

   //##ModelId=4194F3F902F0
void setBoardOffset(unsigned int offset);

   //##ModelId=4194F3F902F9
unsigned int getBoardOffset(void);


};  // end class

#endif   // _CSCMCDRAMDIAG2_H_
