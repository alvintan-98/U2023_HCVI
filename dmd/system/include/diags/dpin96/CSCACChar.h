#pragma once
#if !defined(_CSCACCHAR_H_)
#define  _CSCACCHAR_H_

#include <string>
#include <sstream>
#include <vector>
#include <iostream>
#include "DPIN96CardImp.h"
#include <set>
#include <map>
#include "dcTaskBase.h"
#include "DiagCommonValues.h"

//##ModelId=41FA8A210082

class CSCACChar  {

public:

// default xtor
//##ModelId=41FA8A25039F
CSCACChar(void) {} ;

// SPE controller official xtor
CSCACChar(unsigned int slot, CTaskBase *DCInterface);

   //##ModelId=41FA8A2503B4
virtual ~CSCACChar() {} ;


// Reset the memory controller, and init DRAM.
// Gerald says we need to do this once per process,
// or perhaps once per power-up.
//##ModelId=41FA8A2503B6
void mc_init(csc::UINT32 pageData);

// This function will wait until MC_DM_STAT (the Dram
// busy flag) goes low, or until the specified number
// of loop iterations has timed out.  This routine
// assumes that MC_DM_STAT is already high (1) upon
// entry.  If you don't want to blindly assume that,
// then call wait_for_dram_busy().
//##ModelId=41FA8A2503BE
int check_dram_busy(unsigned int pageData, unsigned int timeout);

// Wait for the DM_STAT bit to go high (to 1).
// This is especially important in simulation, where the Diamond
// tester CPU is much faster than the simulation.  We must make
// sure the busy condition has started, before waiting for busy
// to go low again.
//##ModelId=41FA8A2503C8
int wait_for_dram_busy(unsigned int pageData, unsigned int timeout);

// Check to see if a pattern is running in Omni.
// This checks a single omni only!
//##ModelId=41FA8A2503D3
int check_pg_busy(unsigned int pageData, unsigned int timeout);

// Check the status of the main DPIN96 instruction FIFO.
// It is 512 words (instructions) deep, but here we will
// pause if the (current) depth exceeds 8 words.
//##ModelId=41FA8A2503DD
int check_bi_fifo_busy(unsigned int timeout);

// Parse / interpret the command-line arguments and set the
// appropriate flags.
// Flags:  a bitwise hot-one encoding of which diags to run.
// Loops:  number of times to loop each diag.
//##ModelId=41FA8A2503E6
void getArgs(int argc, char *argv[], csc::UINT32 &flags, csc::UINT32 &loops);

// Parse / interpret environment variables pertaining to MC diags.
//##ModelId=41FA8A260012
void UpdateCharParams(void);


   //##ModelId=41FA8A250287
static const int MAX_BOARDS = 40;
   //##ModelId=41FA8A250288
static const int NUM_EDGE_SET = 2;

   //##ModelId=41FA8A250291
static const int MC_DRAM_MACRO_SABC    = 0x0;
   //##ModelId=41FA8A250292
static const int MC_VEC_WIDTH_3BIT     = 0x0;
   //##ModelId=41FA8A25029B
static const int MC_VEC_WIDTH_4BIT     = 0x1;
   //##ModelId=41FA8A25029C
static const int MC_VEC_XOR_OFF        = 0x0;
   //##ModelId=41FA8A2502A5
static const int SELECT_SRAM_0         = 0;
   //##ModelId=41FA8A2502A6
static const int SELECT_SRAM_1         = 1;
   //##ModelId=41FA8A2502AF
static const int RAM_DATA_SHIFT        = 16;

   //##ModelId=41FA8A2502B0
static const int MC_NO_DIAGS  = 0x0;
   //##ModelId=41FA8A2502B9
static const int DRAM_RW_TEST = 0x1;
   //##ModelId=41FA8A2502C3
static const int DRAM_BURST_TEST = 0x2;
   //##ModelId=41FA8A2502C4
static const int SRAM_RW_TEST = 0x4;
   //##ModelId=41FA8A2502CD
static const int DMA_TRANSFER_TEST = 0x8;
   //##ModelId=41FA8A2502CE
static const int PRIME_SRAM_TEST = 0x10;
   //##ModelId=41FA8A2502D7
static const int PATTERN_BURST_TEST = 0x20;
   //##ModelId=41FA8A2502D8
static const int PATTERN_BURST_TEST_8K = 0x40;
   //##ModelId=41FA8A2502E1
static const int REPEAT_TEST = 0x80;
   //##ModelId=41FA8A2502E2
static const int MULT_REPEAT_TEST = 0x100;
   //##ModelId=41FA8A2502EB
static const int MC_ALL_DIAGS = 0xFFFFFFFF;


private:

std::stringstream sout;

	std::string m_s_num_vectors;
	std::string m_s_start_addr;
	std::string m_s_addr_inc;
	std::string m_s_max_fail;
	std::string m_s_mc_init;
	std::string m_s_period;
	std::string m_s_period_decr;
	std::string m_s_reload_count;
	std::string m_s_t2;
	std::string m_s_t3;
	std::string m_s_t4;
	std::string m_s_incr;
	std::string m_s_loop;

	char m_speBuf[256];

   //##ModelId=41FA8A2502EC
int m_histCycCnt[64];  // same size as history RAM
   //##ModelId=41FA8A2502FF
unsigned int m_slot;

   //##ModelId=41FA8A250301
CSC::Diag::teDatalogLevel m_datalog_level;
   //##ModelId=41FA8A250313
unsigned int   m_num_vectors;
   //##ModelId=41FA8A250314
unsigned int   m_start_address;
   //##ModelId=41FA8A25031D
unsigned int   m_address_increment;
   //##ModelId=41FA8A250327
unsigned int   m_max_fail;
   //##ModelId=41FA8A250331
bool           m_enable_init;
   //##ModelId=41FA8A250332
unsigned int   m_period;
   //##ModelId=41FA8A25033B
unsigned int   m_period_decr;
   //##ModelId=41FA8A250345
unsigned int   m_reload_count;
   //##ModelId=41FA8A25034F
unsigned int   m_sleep_interval;
   //##ModelId=41FA8A250350
unsigned int   m_boardOffset;
   //##ModelId=41FA8A250359
unsigned int   m_t2;
   //##ModelId=41FA8A250363
unsigned int   m_t3;
   //##ModelId=41FA8A250364
unsigned int   m_t4;
   //##ModelId=41FA8A25036D
unsigned int   m_strobe;
   //##ModelId=41FA8A250377
unsigned int   m_increment;
   //##ModelId=41FA8A250381
unsigned int   m_numBursts;

   //##ModelId=41FA8A250383
CSCDPIN96CardImp  *pDPIN96;
   //##ModelId=41FA8A250396
CSCKalosRT        *pRT;
CTaskBase         *m_DCInterface;


public:

int ACChar_init(unsigned int slot, unsigned int slice);
void ACChar_cleanup(void);

   //##ModelId=41FA8A26002F
void registerTask(void);


// Set up the minimum necessities in history RAM for purposes
// of running the MC to OMNI transfer test:
//     - Clear history RAM
//     - Log all vectors / cycles
//##ModelId=41FA8A26004D
void setup_history_ram(csc::UINT32 pageData, int brdOffset);


// Program Omni timeset ram (TG_TS_RAM) -- this version uses RTlib functions
//##ModelId=41FA8A260058
void setup_tset(csc::UINT32 pageData, csc_rt::UINT *vplist);

// Increment the strobe edge on each channel (E4) by a specified amount.
// This is used to sweep the strobe with multiple PG bursts.
//##ModelId=41FA8A260062
void increment_strobe(csc::UINT32 pageData, csc_rt::UINT *vplist,
      csc::UINT32 incr);

// Program PATE V100 pin electronics
//##ModelId=41FA8A260075
void setup_pe(csc::UINT32 pageData, csc::UINT32 channels);


// Program Omni format ram (TG_FS_RAM) -- this version uses RTlib functions
//##ModelId=41FA8A26007F
void setup_fset(csc::UINT32 pageData, csc_rt::UINT *vplist);


   //##ModelId=41FA8A260089
void setup_period_ram(csc::UINT32 pageData);


// Load the URAM program for diags -- using RT lib functions.
// Set up the minimum necessities in URAM for purposes
// of running the MC to OMNI transfer test:
//     - DRAM or SRAM start address
//     - LVM Cycle Count
//##ModelId=41FA8A26008B
void setup_uram(csc::UINT32 pageData, int startAddr,
      csc::UINT32 cycCount, csc::UINT32 stopAddr );


// This function loads a binary test pattern (i.e. vector data)
// into DRAM in the specified DPIN96 board and memory controller.
// It uses a very low-level approach.
// This func always uses DRAM macro 0 (SABC) and 3-bit vector
// width mode.
// Count must be an integer multiple of 6.
//##ModelId=41FA8A2600A9
void load_test_pattern2(csc::UINT32 pageData, csc::UINT32 start_addr,
      csc::UINT32 *pattern, csc::UINT32 count, unsigned int& expectFailCount,
      csc::UINT32& expectLFSR );


// This function is used to manually prime the SRAM.
// This is necessary to make sure vector data is present in SRAM 0
// when a pattern burst starts.
//##ModelId=41FA8A2600C6
void transfer_dram_to_sram(csc::UINT32 pageData,
      csc::UINT32 addr, csc::UINT32 count );

   //##ModelId=41FA8A2600DA
int dumpHistoryRAM(csc::UINT32 omniPage, int brdOffset, int startTestID);


// Display the fail signature from LFSR.
// Display for just a few channels, not all 48, for now.
// Warning: You don't need to increment startTestID if
// you not going to change expectLFSR or expectFailCount values!
//##ModelId=41FA8A2600E5
int displayFailSignature(csc::UINT32 page, int brdOffset,
      int expectCycCount, int expectFailCount, unsigned int expectLFSR, int startTestID);

   //##ModelId=41FA8A26012A
void initDpin96Board(int brdOffset);


// Run a pattern burst of at least 8K vectors, to test out
// background reload of SRAM, as well as DRAM refresh.
// load_dram argument indicates whether to load the pattern data into DRAM,
// or simply run the pattern burst repeatedly, allowing us to check the
// data retention capability of DRAM.
//##ModelId=41FA8A26013E
CSC::Diag::teDiagResult
ac_pattern_burst_basic(csc::UINT32 section, int brdOffset, bool load_dram);


   //##ModelId=41FA8A260149
void setBoardOffset(unsigned int offset);

   //##ModelId=41FA8A260152
unsigned int getBoardOffset(void);


};  // end class

#endif   // _CSCACCHAR_H_
