#pragma once
#if !defined(_CSCACDIAG_H_)
#define  _CSCACDIAG_H_

#include <string>
#include <sstream>
#include <vector>
#include <iostream>
#include "DPIN96CardImp.h"
#include <set>
#include <map>
#include "dcTaskBase.h"
#include "DiagCommonValues.h"

#define DPIN96_REV_C  1

//##ModelId=41FA8A210231

// Gerald has redefined this register.  It now controls the number
// of times that SRAM reload (aka background reload) will be performed.
// Priming SRAM counts as two reload operations.
#define A_MC_RELOAD_COUNT  (A_MC_RLD_CNT)
#define M_MC_RELOAD_COUNT  (M_MC_RLD_CNT)
#define S_MC_RELOAD_COUNT  (S_MC_RLD_CNT)


class CSCACDiag  {

public:

// default xtor
//##ModelId=41FA8A2602EC
CSCACDiag(void) {} ;

// SPE controller official xtor
CSCACDiag(unsigned int slot, CTaskBase *DCInterface);

   //##ModelId=41FA8A260300
virtual ~CSCACDiag() ;

   //##ModelId=41FA8A260302
CSC::Diag::teDiagResult dram_low_level_test(csc::UINT32 section);

   //##ModelId=41FA8A26030A
void dram_burst_test(csc::UINT32 section);

   //##ModelId=41FA8A26030C
CSC::Diag::teDiagResult sram_low_level_test(csc::UINT32 section, csc::UINT32 macro);
   //##ModelId=41FA8A260316
void dma_transfer_test(csc::UINT32 section);
// load_dram argument indicates whether to load the pattern data into DRAM,
// or simply run the transfer test repeatedly.
//##ModelId=41FA8A26031F
CSC::Diag::teDiagResult
prime_sram_test(csc::UINT32 section, bool load_dram);

// Reset the memory controller, and init DRAM.
// Gerald says we need to do this once per process,
// or perhaps once per power-up.
//##ModelId=41FA8A260329
void mc_init(csc::UINT32 pageData);

// This function will wait until MC_DM_STAT (the Dram
// busy flag) goes low, or until the specified number
// of loop iterations has timed out.  This routine
// assumes that MC_DM_STAT is already high (1) upon
// entry.  If you don't want to blindly assume that,
// then call wait_for_dram_busy().
//##ModelId=41FA8A260332
int check_dram_busy(unsigned int pageData, unsigned int timeout);

// Check to see if a pattern is running in Omni.
// This checks a single omni only!
//##ModelId=41FA8A260347
int check_pg_busy(unsigned int pageData, unsigned int timeout);

// Check the status of the main DPIN96 instruction FIFO.
// It is 512 words (instructions) deep, but here we will
// pause if the (current) depth exceeds 8 words.
//##ModelId=41FA8A260351
int check_bi_fifo_busy(unsigned int timeout);

// Parse / interpret the command-line arguments and set the
// appropriate flags.
// Flags:  a bitwise hot-one encoding of which diags to run.
// Loops:  number of times to loop each diag.
//##ModelId=41FA8A26035A
void getArgs(int argc, char *argv[], csc::UINT32 &flags, csc::UINT32 &loops);

// Parse / interpret environment variables pertaining to MC diags.
//##ModelId=41FA8A26036E
void UpdateCharParams(void);

void checkFirmware(void);
bool getFirmwareRev( csc::UINT32 mc_num,
      csc::UINT32 &major, csc::UINT32 &minor, csc::UINT32 &build );

   //##ModelId=41FA8A2601DE
static const int MAX_BOARDS = 40;
   //##ModelId=41FA8A2601DF
static const int NUM_EDGE_SET = 2;

#if defined(DPIN96_REV_B)
static const int MC_DRAM_MACRO_SABC    = 0x0;
#endif
#if defined(DPIN96_REV_C)
static const int MC_DRAM_MACRO_SOURCE_DATA   = 0x0;
static const int MC_DRAM_MACRO_CAPTURE_DATA  = 0x1;
#endif


   //##ModelId=41FA8A2601E9
static const int MC_VEC_WIDTH_3BIT     = 0x0;
   //##ModelId=41FA8A2601F2
static const int MC_VEC_WIDTH_4BIT     = 0x1;
   //##ModelId=41FA8A2601F3
static const int MC_VEC_XOR_OFF        = 0x0;
   //##ModelId=41FA8A2601FC
static const int SELECT_SRAM_0         = 0;
   //##ModelId=41FA8A2601FD
static const int SELECT_SRAM_1         = 1;
   //##ModelId=41FA8A260206
static const int RAM_DATA_SHIFT        = 16;

   //##ModelId=41FA8A260207
static const int MC_NO_DIAGS  = 0x0;
   //##ModelId=41FA8A260210
static const int DRAM_RW_TEST = 0x1;
   //##ModelId=41FA8A260211
static const int DRAM_BURST_TEST = 0x2;
   //##ModelId=41FA8A26021A
static const int SRAM_RW_TEST = 0x4;
   //##ModelId=41FA8A260224
static const int DMA_TRANSFER_TEST = 0x8;
   //##ModelId=41FA8A260225
static const int PRIME_SRAM_TEST = 0x10;
   //##ModelId=41FA8A26022E
static const int PATTERN_BURST_TEST = 0x20;
   //##ModelId=41FA8A26022F
static const int PATTERN_BURST_TEST_8K = 0x40;
   //##ModelId=41FA8A260238
static const int REPEAT_TEST = 0x80;
   //##ModelId=41FA8A260239
static const int MULT_REPEAT_TEST = 0x100;
   //##ModelId=41FA8A260242
static const int MC_ALL_DIAGS = 0xFFFFFFFF;

private:
   //##ModelId=41FA8A260243
int m_histCycCnt[64];  // same size as history RAM
   //##ModelId=41FA8A260256
unsigned int m_slot;

   //##ModelId=41FA8A260258
CSC::Diag::teDatalogLevel m_datalog_level;
   //##ModelId=41FA8A260274
unsigned int   m_num_vectors;
   //##ModelId=41FA8A260275
unsigned int   m_start_address;
   //##ModelId=41FA8A26027E
unsigned int   m_address_increment;
   //##ModelId=41FA8A260288
unsigned int   m_max_fail;
   //##ModelId=41FA8A260289
bool           m_enable_init;
   //##ModelId=41FA8A260292
unsigned int   m_period;
   //##ModelId=41FA8A26029C
unsigned int   m_period_decr;
   //##ModelId=41FA8A2602A6
unsigned int   m_reload_count;
   //##ModelId=41FA8A2602A7
unsigned int   m_sleep_interval;
   //##ModelId=41FA8A2602B0
unsigned int   m_boardOffset;
   //##ModelId=41FA8A2602BA
unsigned int   m_t2;
   //##ModelId=41FA8A2602BB
unsigned int   m_t3;
   //##ModelId=41FA8A2602C4
unsigned int   m_t4;

unsigned int   m_dbl_pulse_period;

unsigned int   m_dbl_pulse_t1;

unsigned int   m_dbl_pulse_t2;

unsigned int   m_dbl_pulse_t3;

unsigned int   m_dbl_pulse_t4;

unsigned int   m_dbl_pulse_strobe_off;


unsigned int   m_slew_rate_pulse_period;

unsigned int   m_slew_rate_pulse_t1;

unsigned int   m_slew_rate_pulse_t2;

double m_slew_rate_vih;

double m_slew_rate_vil;

double m_slew_rate_voh_incid;

double m_slew_rate_vol_incid;

double m_slew_rate_voh_refl;

double m_slew_rate_vol_refl;

double m_slew_rate_time;


unsigned int* m_pMiniCal;

std::stringstream  sout;

   //##ModelId=41FA8A2602CF
CSCDPIN96CardImp  *pDPIN96;
   //##ModelId=41FA8A2602DA
CSCKalosRT        *pRT;

CTaskBase         *m_DCInterface;

public:

    enum teFirmwareLevel {
       keDpin96_unknown,
       keDpin96_Rev_C,
       keDpin96_VMC,
    };

    enum teChannelSel {
        keEvenChnl,
        keOddChnl,
        keAllChnl
    };

    void setFirmwareLevel(teFirmwareLevel isVmc);
    teFirmwareLevel getFirmwareLevel(void);

private:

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
	std::string m_s_dbl_pulse_period;
	std::string m_s_dbl_pulse_t1;
	std::string m_s_dbl_pulse_t2;
	std::string m_s_dbl_pulse_t3;
	std::string m_s_dbl_pulse_t4;
	std::string m_s_dbl_pulse_strobe_off;
	std::string m_s_slew_rate_period;
	std::string m_s_slew_rate_t1;
	std::string m_s_slew_rate_t2;
	std::string m_s_slew_rate_vih;
	std::string m_s_slew_rate_vil;
	std::string m_s_slew_rate_voh_incid;
	std::string m_s_slew_rate_vol_incid;
	std::string m_s_slew_rate_voh_refl;
	std::string m_s_slew_rate_vol_refl;
	std::string m_s_slew_rate_time;

	char m_speBuf[256];

   teFirmwareLevel m_firmwareLevel;  // Is hardware running with VMC firmware or not?
public:

int ACDiag_init(unsigned int slot, unsigned int slice);
void ACDiag_cleanup(void);

   //##ModelId=41FA8A26038E
void registerTask(void);

void increment_VLC_addr(csc::UINT32 pageData, csc::UINT32 offset);


bool check_VLD_busy(unsigned int page,
      unsigned int csr_timeout=100);

   //##ModelId=41FA8A260398
void burst_write_dram_data(csc::UINT32 section, csc::UINT32 addr,
      csc::UINT32 pattern, csc::UINT32 count, csc::UINT32 macro,
      csc::UINT32 vecWidth);

   //##ModelId=41FA8A2603AD
void write_dram_data(csc::UINT32 pageData, csc::UINT32 addr,
      csc::UINT32 pattern, csc::UINT32 count, csc::UINT32 macro,
      csc::UINT32 vecWidth);


   //##ModelId=41FA8A2603C9
csc::UINT32 burst_read_dram_data(csc::UINT32 section, csc::UINT32 addr,
      csc::UINT32 pattern, csc::UINT32 count, csc::UINT32 macro,
      csc::UINT32 vecWidth);

   //##ModelId=41FA8A2603DE
csc::UINT32 read_dram_data(csc::UINT32 pageData, csc::UINT32 addr,
      csc::UINT32 pattern, csc::UINT32 count, csc::UINT32 macro,
      csc::UINT32 vecWidth);





   //##ModelId=41FA8A27001F
void write_sram_data(csc::UINT32 pageData, csc::UINT32 addr,
      csc::UINT32 dram_addr, csc::UINT32 pattern,
      csc::UINT32 count, csc::UINT32 macro);

   //##ModelId=41FA8A27003C
csc::UINT32 read_sram_data(csc::UINT32 pageData, csc::UINT32 addr,
      csc::UINT32 dram_addr, csc::UINT32 pattern, csc::UINT32 count,
      csc::UINT32 macro);


   //##ModelId=41FA8A270051
void check_sram_transfer_data(csc::UINT32 pageData, csc::UINT32 addr,
      csc::UINT32 dram_addr, csc::UINT32 pattern,
      csc::UINT32 count, csc::UINT32 macro, csc::UINT32 vecWidth);

// Similar to check_sram_transfer_data, but it checks both SRAM's.
//##ModelId=41FA8A27006E
csc::UINT32
check_sram_priming_data(csc::UINT32 pageData,
      csc::UINT32 addr, csc::UINT32 block_addr,
      csc::UINT32 pattern, csc::UINT32 count, csc::UINT32 vecWidth);


// Set up the minimum necessities in history RAM for purposes
// of running the MC to OMNI transfer test:
//     - Clear history RAM
//     - Log all vectors / cycles
//##ModelId=41FA8A2700A1
void setup_history_ram(csc::UINT32 pageData, int brdOffset);


// Program Omni timeset ram (TG_TS_RAM) -- this version uses RTlib functions
//##ModelId=41FA8A2700AB
void setup_tset(csc::UINT32 pageData, csc_rt::UINT *vplist);

//startChnl 0 - even, 1 - odd channels
void setup_double_pulse_tset(csc::UINT32 pageData, csc_rt::UINT *vplist, int startChnl);

//startChnl 0 - even, 1 - odd channels
void setup_slew_rate_tset(csc::UINT32 pageData, csc_rt::UINT *vplist, int startChnl, int edgeInc);


//startChnl
void setup_mini_cal_tset();

void setup_vernier_func_tset(int iTs);

// Program PATE V100 pin electronics
//##ModelId=41FA8A2700BD
void setup_pe(csc::UINT32 pageData, csc::UINT32 channels);

//startChnl 0 - even, 1 - odd channels
void setup_double_pulse_pe(csc::UINT32 pageData, csc::UINT32 channels, int startChnl);

void setup_slew_rate_pe(csc::UINT32 pageData, csc::UINT32 channels, double vo, int startChnl);

// Program Omni format ram (TG_FS_RAM) -- this version uses RTlib functions
//##ModelId=41FA8A2700C7
void setup_fset(csc::UINT32 pageData, csc_rt::UINT *vplist);

//startChnl 0 - even, 1 - odd channels
void setup_double_pulse_fset(csc::UINT32 pageData, csc_rt::UINT *vplist, int startChnl);

//startChnl 0 - even, 1 - odd channels
void setup_slew_rate_fset(csc::UINT32 pageData, csc_rt::UINT *vplist, int startChnl);

void setup_mini_cal_fset(csc::UINT32 pageData, csc_rt::UINT *vplist, int exp);

void setup_vernier_func_fset(csc::UINT32 pageData, csc_rt::UINT *vplist, int iFs);

//##ModelId=41FA8A2700D2
void setup_period_ram(csc::UINT32 pageData);

// Utility functions for reading / writing DRAM.
// They work with either rev C or VMC firmware.
void setVectorAddress(unsigned int pageData, unsigned int startAddr);
void writeDramWord(unsigned int pageData, unsigned int wordOffset,
      unsigned int data);
void flushVLCtoDram(unsigned int pageData);



// Load the URAM program for diags -- using RT lib functions.
// Set up the minimum necessities in URAM for purposes
// of running the MC to OMNI transfer test:
//     - DRAM or SRAM start address
//     - LVM Cycle Count
//##ModelId=41FA8A2700DB
void setup_uram(csc::UINT32 pageData, int startAddr,
      csc::UINT32 cycCount, csc::UINT32 stopAddr );



// This function loads a binary test pattern (i.e. vector data)
// into DRAM in the specified DPIN96 board and memory controller.
// It uses a very low-level approach.
// This func always uses DRAM macro 0 (SABC) and 3-bit vector
// width mode.
// Count must be an integer multiple of 6.
//##ModelId=41FA8A2700F9
void load_test_pattern(csc::UINT32 pageData, csc::UINT32 addr,
      csc::UINT32 *pattern, csc::UINT32 count );

   //##ModelId=41FA8A270105
void load_test_pattern2(csc::UINT32 pageData, csc::UINT32 start_addr,
      csc::UINT32 count, unsigned int& expectFailCount,
      csc::UINT32& expectLFSR );

// Repeat test pattern
//##ModelId=41FA8A270121
void load_test_pattern3(csc::UINT32 pageData, csc::UINT32 start_addr,
      csc::UINT32 *pattern, csc::UINT32 count, unsigned int& expectCycCount,
      unsigned int& expectFailCount, csc::UINT32& expectLFSR );


   //##ModelId=41FA8A27013F
void insertRepeatVector(int pageData, int repeatCount, int startAddr,
      int num_vectors, int& cycleCount, unsigned int& expectFailCount,
      csc_rt::RT_BIT *bitStream, int& histRamPtr, bool FailVector);

   //##ModelId=41FA8A27015F
void insertBranchVector(int pageData, int uramAddr,
      int dramAddr, int branchTo, int& cycleCount, int repeatCount,
      unsigned int& expectFailCount,
      csc_rt::RT_BIT *bitStream, int& histRamPtr);

   //##ModelId=41FA8A270185
void insertContinueVector(int mcPage, int uramAddr,
      int dramAddr, int branchTo, int& cycleCount, int numVectors,
      unsigned int& expectFailCount,
      csc_rt::RT_BIT *bitStream, int& histRamPtr);

   //##ModelId=41FA8A2701A5
void load_test_pattern4(csc::UINT32 pageData, csc::UINT32 start_addr,
      csc::UINT32 *pattern, csc::UINT32 num_vectors, unsigned int& expectCycCount,
      unsigned int& expectFailCount, csc::UINT32& expectLFSR );

   //##ModelId=41FA8A2701C2
void load_test_pattern5(csc::UINT32 pageData, csc::UINT32 start_addr,
      csc::UINT32 num_vectors, unsigned int& expectCycCount,
      unsigned int& expectFailCount, csc::UINT32& expectLFSR );

   //##ModelId=41FA8A2701DF
void load_test_pattern6(csc::UINT32 pageData, csc::UINT32 start_addr,
      csc::UINT32 *pattern, csc::UINT32 num_vectors,
      unsigned int& expectCycCount,
      unsigned int& expectFailCount, csc::UINT32& expectLFSR );

   //##ModelId=41FA8A2701FD
void load_test_pattern6_2(csc::UINT32 pageData, csc::UINT32 start_addr,
      csc::UINT32 *pattern, csc::UINT32 num_vectors,
      unsigned int& expectCycCount,
      unsigned int& expectFailCount, csc::UINT32& expectLFSR );

void load_slew_rate_test_pattern(csc::UINT32 pageData, csc::UINT32 start_addr,
      csc::UINT32 count, unsigned int& expectFailCount,
      csc::UINT32& expectLFSR );


void load_mini_cal_pattern(csc::UINT32 pageData, csc::UINT32 start_addr,
      csc::UINT32 count, bool bExp);

void load_vernier_func_pattern(csc::UINT32 pageData, csc::UINT32 start_addr,
      csc::UINT32 count);

// This function is used to manually prime the SRAM.
// This is necessary to make sure vector data is present in SRAM 0
// when a pattern burst starts.
//##ModelId=41FA8A270213
void prime_from_dram(csc::UINT32 pageData,
      csc::UINT32 addr, csc::UINT32 count );

   //##ModelId=41FA8A270225
int dumpHistoryRAM(csc::UINT32 omniPage, int brdOffset, int startTestID);


void SlewRateHistoryRAM(csc::UINT32 omniPage, int brdOffset, csc::UINT32* pChnlThreshCycl, teChannelSel startChnl);


// startChnl 0 - even, 1 - odd channels
int dumpTgHistoryRAM(csc::UINT32 omniPage, int brdOffset, csc::UINT32 expectFail, teChannelSel startChnl, int startTestID);

// Display the fail signature from LFSR.
// Display for just a few channels, not all 48, for now.
// Warning: You don't need to increment startTestID if
// you not going to change expectLFSR or expectFailCount values!
// startChnl 0 - even, 1 - odd channels
//##ModelId=41FA8A27022F
int displayFailSignature(csc::UINT32 page, int brdOffset,
						 int expectCycCount, int expectFailCount, unsigned int expectLFSR, int startTestID, unsigned int uiInc=1, int startChnl=0);


   //##ModelId=41FA8A27026C
void initDpin96Board(int brdOffset);

   //##ModelId=41FA8A27026E
void setOmniLoopback(RtTgErrLoop mode);


// Run a pattern burst of at least 8K vectors, to test out
// background reload of SRAM, as well as DRAM refresh.
// load_dram argument indicates whether to load the pattern data into DRAM,
// or simply run the pattern burst repeatedly, allowing us to check the
// data retention capability of DRAM.
//##ModelId=41FA8A270277
CSC::Diag::teDiagResult
ac_pattern_burst_8K(csc::UINT32 section, int brdOffset, bool load_dram);

CSC::Diag::teDiagResult
ac_double_pulse(csc::UINT32 section, int brdOffset, bool load_dram);


void setup_deep_capture(csc::UINT32 pageData,
      csc::UINT32 addr, csc::UINT32 count);

CSC::Diag::teDiagResult
ac_slew_rate(csc::UINT32 section, int brdOffset, bool load_dram);


CSC::Diag::teDiagResult
ac_mini_cal(csc::UINT32 section, int brdOffset, bool load_dram);

CSC::Diag::teDiagResult
ac_vernier_func_verify(csc::UINT32 section, int brdOffset, bool load_dram);


int dumpVernierFuncData(csc::UINT32 omniPage, int brdOffset, int gr, int startTestID);

// The "basic" repeat test.
//##ModelId=41FA8A270282
CSC::Diag::teDiagResult
mc_repeat_test(csc::UINT32 section, int brdOffset, bool load_dram);


// Test multiple repeats.
//##ModelId=41FA8A270295
CSC::Diag::teDiagResult
mc_mult_repeat_test(csc::UINT32 section, int brdOffset, bool load_dram);

   //##ModelId=41FA8A2702A8
CSC::Diag::teDiagResult
mc_progressive_repeat(csc::UINT32 section, int brdOffset,
      bool load_dram);

   //##ModelId=41FA8A2702B3
CSC::Diag::teDiagResult
mc_progressive2(csc::UINT32 section, int brdOffset,
      bool load_dram);

// Test branching
//##ModelId=41FA8A2702BE
CSC::Diag::teDiagResult
mc_branch_test(csc::UINT32 section, int brdOffset, bool load_dram);


   //##ModelId=41FA8A2702D1
void setBoardOffset(unsigned int offset);

   //##ModelId=41FA8A2702DA
unsigned int getBoardOffset(void);

void getMiniCalValues(unsigned int* pMiniCalValues);

};  // end class

#endif   // _CSCACDIAG_H_
