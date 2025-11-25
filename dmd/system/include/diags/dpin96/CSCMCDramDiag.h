#pragma once
#if !defined(_CSCMCDRAMDIAG_H_)
#define  _CSCMCDRAMDIAG_H_

//##ModelId=4194F3F400F4
#include <string>
#include <sstream>
#include <vector>
#include <iostream>
#include "DPIN96CardImp.h"
#include <set>
#include <map>
#include "DiagDisplayUtil.h"
#include<iostream>

#define DPIN96_REV_C                    1

#define STREAM_LOADING_TEST_ENABLE      1

// Gerald has redefined this register.  It now controls the number
// of times that SRAM reload (aka background reload) will be performed.
// Priming SRAM counts as two reload operations.
#define A_MC_RELOAD_COUNT  (A_MC_RLD_CNT)
#define M_MC_RELOAD_COUNT  (M_MC_RLD_CNT)
#define S_MC_RELOAD_COUNT  (S_MC_RLD_CNT)

#define RT_TG_PER_EXP_LSB 76.293945312500e-15 //0.07629e-12

#define PIN_FAIL_FLAG_ENABLE    1

class CSCMCDramDiag  {

public:

   static const unsigned int  HISTORY_RAM_DEPTH = S_PG_HST_RAM_ALL;

// default xtor
//##ModelId=4194F3F802F8
CSCMCDramDiag(void) {m_failCount = 0, m_maxFailCount = 20; } ;

// SPE controller official xtor
CSCMCDramDiag(int slot, CTaskBase *DCInterface);

   //##ModelId=4194F3F8030C
virtual ~CSCMCDramDiag() ;

   //##ModelId=4194F3F80316
CSC::Diag::teDiagResult dram_low_level_test(csc::UINT32 section, int testID);
CSC::Diag::teDiagResult dram_walk1_test(csc::UINT32 section, int testID);
CSC::Diag::teDiagResult dram_walk1_test_capture(csc::UINT32 section, int testID);

CSC::Diag::teDiagResult dram_stress_test(csc::UINT32 section, int testID);

CSC::Diag::teDiagResult dram_stress_test_capture(csc::UINT32 section, int testID);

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
int check_pg_busy(unsigned int pageData, csc::UINT64 timeout);

// Check the status of the main DPIN96 instruction FIFO.
// It is 512 words (instructions) deep, but here we will
// pause if the (current) depth exceeds 8 words.
//##ModelId=4194F3F8037B
int check_bi_fifo_busy(unsigned int timeout);

// Parse / interpret environment variables pertaining to MC diags.
//##ModelId=4194F3F80398
void UpdateCharParams(void);

bool isNewDramMapping ( csc::UINT32 pageData );

void checkFirmware(void);
bool getFirmwareRev( csc::UINT32 mc_num,
      csc::UINT32 &major, csc::UINT32 &minor, csc::UINT32 &build );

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

// Vector memory control bits
static const unsigned DC_START = 0x0008;
static const unsigned DC_STOP  = 0x0010;
static const unsigned FC_START = 0x0020;
static const unsigned FC_STOP  = 0x0040;

// Global variables / flags corresponding to environment variables.
//##ModelId=4194F3F4016C
enum teDatalogLevel {
   keDatalogNone,
   keDatalogFail,
   keDatalogPass,
   keDatalogAll,
};

private:

std::stringstream sout;
std::string m_s_datalog_level;
std::string m_s_dram_start_addr;
std::string m_s_dram_num_vectors;
std::string m_s_num_vectors_stat;
std::string m_s_num_vectors_func;
std::string m_s_max_addr_bit;
std::string m_s_start_addr;
std::string m_s_addr_inc;
std::string m_s_max_fail;
std::string m_s_mc_init;
std::string m_s_period;
std::string m_s_period_decr;
std::string m_s_reload_count;
std::string m_s_num_loops;
std::vector<std::string> m_s_pattern_basic;
std::vector<std::string> m_s_pattern_stress;
std::string m_s_lastRepeat;
std::string m_s_quick;

std::string m_strTemp;

#if (PIN_FAIL_FLAG_ENABLE)
int m_pinFailFlag;      // If 1, there is one pin fail at least.
#endif

   //##ModelId=4194F3F80276
int m_histCycCnt[64];  // same size as history RAM

    // Since capture memory can be up to 16 million records deep,
    // the STILtag and other capture memory exect data arrays are allocated
    // dynamically.
unsigned short  *m_capMemSTILtag;
unsigned short  *m_capMemSTILoffset;
unsigned char   *m_capMemtypePassFail;
unsigned char   *m_capMemtypeDUTdata;
csc::UINT64     *m_capMemChanData;

static const int MAX_CAPTURE_MEMORY_DEPTH = 16*1024*1024;

   //##ModelId=4194F3F80281
unsigned int m_slot;

   //##ModelId=4194F3F8028B
teDatalogLevel m_datalog_level;
unsigned int   m_num_vectors_static;
unsigned int   m_num_vectors_functional;
    // highest valid address bit for DRAM (vector memory).
unsigned int   m_max_addr_bit;

unsigned int   m_dram_test_start_addr;

unsigned int   m_dram_test_num_vectors;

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

unsigned int   m_num_loops;

   //##ModelId=4194F3F802DC
CSCDPIN96CardImp  *pDPIN96;
   //##ModelId=4194F3F802EF
CSCKalosRT        *pRT;

CTaskBase  *m_DCInterface;

public:


    enum teFirmwareLevel {
       keDpin96_unknown,
       keDpin96_Rev_C,
       keDpin96_VMC,
    };
    void setFirmwareLevel(teFirmwareLevel isVmc);
    teFirmwareLevel getFirmwareLevel(void);

private:
   int             m_newDramMapping[2]; // Flags for new vector DRAM mapping
   teFirmwareLevel m_firmwareLevel;  // Is hardware running with VMC firmware or not?
   CSC::Diag::DiagDisplayUtil*    m_diagDisplayUtil;

public:

    void setPeriod(unsigned int p);
    void setPeriod(double p);
    unsigned int getPeriod(unsigned int& p);
    double getPeriod(double& p);
    double getPeriodExp(double& p);

int MCDramDiag_init(unsigned int slot, unsigned int slice);
void MCDramDiag_cleanup(void);


   //##ModelId=4194F3F803CC
bool write_dram_data(csc::UINT32 pageData, csc::UINT32 addr,
      csc::UINT32 pattern, csc::UINT32 count, csc::UINT32 macro,
      csc::UINT32 vecWidth);

bool write_walk1_data(csc::UINT32 pageData, csc::UINT32 addr,
      csc::UINT32 pattern, csc::UINT32 count, csc::UINT32 macro,
      csc::UINT32 vecWidth);

bool write_dram_stress_data(csc::UINT32 pageData, csc::UINT32 addr,
      csc::UINT32 *pattern, csc::UINT32 count,
      csc::UINT32 vecWidth);

bool write_capture_ram_stress_data(csc::UINT32 pageData,
      csc::UINT32 addr,
      csc::UINT32 *pattern, csc::UINT32 count,
      csc::UINT32 vecWidth);

bool write_capture_ram_walk1_data(csc::UINT32 pageData,
      csc::UINT32 addr,
      csc::UINT32 pattern, csc::UINT32 count);

void increment_VLC_addr(csc::UINT32 pageData, csc::UINT32 offset);

void increment_CLC_addr(csc::UINT32 pageData, csc::UINT32 offset);

bool check_VLD_busy(unsigned int page,
      unsigned int csr_timeout=100);
bool check_CLC_busy(unsigned int page,
      unsigned int csr_timeout=100);

void print_dram_data_headers(csc::UINT32 pageData);

int compare_dram_data(csc::UINT32 pageData,
      csc::UINT32  expect,
      csc::UINT32  actual,
      csc::UINT32& addr,
      csc::UINT32  vectorWidth,
      csc::UINT32  start_addr=0);

int compare_capture_mem_data(csc::UINT32 pageData,
      csc::UINT32  expect,
      csc::UINT32  actual,
      csc::UINT32& addr,
      csc::UINT32  vectorWidth,
      csc::UINT32  start_addr=0);


   //##ModelId=4194F3F9001E
csc::UINT32 read_dram_data(csc::UINT32 pageData, csc::UINT32 addr,
      csc::UINT32 pattern, csc::UINT32 count, csc::UINT32 macro,
      csc::UINT32 vecWidth, int testID, const char* comment);

csc::UINT32 read_walk1_data(csc::UINT32 pageData, csc::UINT32 addr,
      csc::UINT32 pattern, csc::UINT32 count, csc::UINT32 macro,
      csc::UINT32 vecWidth, int testID, const char* comment);

csc::UINT32 read_dram_stress_data(csc::UINT32 pageData, csc::UINT32 addr,
      csc::UINT32 *pattern, csc::UINT32 count,
      csc::UINT32 vecWidth, int testID, const char* comment);

csc::UINT32 read_capture_ram_stress_data(csc::UINT32 pageData,
      csc::UINT32 addr, csc::UINT32 *pattern, csc::UINT32 count,
      csc::UINT32 vecWidth, int testID, const char *comment);

csc::UINT32 read_capture_ram_walk1_data(csc::UINT32 pageData,
      csc::UINT32 addr,csc::UINT32 pattern, csc::UINT32 count,
      int testID, const char *comment);



   //##ModelId=4194F3F900AD
void incrementPtr(int& ptr, int upperLimit, int lowerLimit);
   //##ModelId=4194F3F900BF
void decrementPtr(int& ptr, int upperLimit, int lowerLimit);


// Set up the minimum necessities in history RAM for purposes
// of running the MC to OMNI transfer test:
//     - Clear history RAM
//     - Log all vectors / cycles
//##ModelId=4194F3F900CA
void setup_history_ram(csc::UINT32 pageData, int brdOffset);

void setupFailCaptureMem(csc::UINT32 pageData, csc::UINT32 brdOffset);


// Program Omni timeset ram (TG_TS_RAM) -- this version uses RTlib functions
//##ModelId=4194F3F900D5
void setup_tset(csc::UINT32 pageData, csc_rt::UINT *vplist, unsigned int* pMiniCal=NULL);


// Program PATE V100 pin electronics
//##ModelId=4194F3F900DF
void setup_pe(csc::UINT32 pageData, csc::UINT32 channels);


// Program Omni format ram (TG_FS_RAM) -- this version uses RTlib functions
//##ModelId=4194F3F900F1
void setup_fset(csc::UINT32 pageData, csc_rt::UINT *vplist);

void setup_fset_lvm(csc::UINT32 pageData, csc_rt::UINT *vplist);


   //##ModelId=4194F3F900FB
void setup_period_ram(csc::UINT32 pageData);

void setup_period_exp_ram(csc::UINT32 pageData);

// Utility functions for reading / writing DRAM.
// They work with either rev C or VMC firmware.
bool setVectorAddress(unsigned int pageData, unsigned int startAddr);
bool setCaptureAddress(unsigned int pageData, unsigned int startAddr);
void writeDramWord(unsigned int pageData, unsigned int wordOffset,
      unsigned int data);
void writeCaptureWord(unsigned int pageData,
      unsigned int wordOffset, unsigned int data);
void readDramWord(unsigned int pageData,
      unsigned int wordOffset, csc::UINT32& data);
void readCaptureWord(unsigned int pageData,
      unsigned int wordOffset, csc::UINT32& data);
void flushVLCtoDram(unsigned int pageData);
void flushCLCtoDram(unsigned int pageData);
void swapDramOpcodes(unsigned int page, unsigned int addr1, unsigned int addr2);


// Load the URAM program for diags -- using RT lib functions.
// Set up the minimum necessities in URAM for purposes
// of running the MC to OMNI transfer test:
//     - DRAM or SRAM start address
//     - LVM Cycle Count
//##ModelId=4194F3F900FD
void setup_uram(csc::UINT32 pageData, int startAddr,
      csc::UINT32 cycCount, csc::UINT32 stopAddr, bool ecr_en = false );

void setup_uram2(csc::UINT32 pageData, int startAddr,
      csc::UINT64 cycCount, csc::UINT32 stopAddr, bool ecr_en = false );

void setup_uram_alternate(csc::UINT32 pageData, int startAddr,
      csc::UINT32 cycCount, csc::UINT32 stopAddr, bool ecr_en = false );


void setup_uram_vmc(csc::UINT32 pageData, int startAddr,
      csc::UINT32 cycCount, csc::UINT32 stopAddr, bool ecr_en );


// This function loads a binary test pattern (i.e. vector data)
// into DRAM in the specified DPIN96 board and memory controller.
// It uses a very low-level approach.
// This func always uses DRAM macro 0 (SABC) and 3-bit vector
// width mode.
// Count must be an integer multiple of 6.
//##ModelId=4194F3F9011A
void load_test_pattern(csc::UINT32 pageData, csc::UINT32 addr,
       csc::UINT32 count );

#if (STREAM_LOADING_TEST_ENABLE)
void load_test_pattern_thru_loader(csc::UINT32 pageData,
   csc::UINT32 start_addr, csc::UINT32 count, unsigned int &expectFailCount,
   csc::UINT32 &expectLFSR, bool load_dram);
#endif  // STREAM_LOADING_TEST_ENABLE

   //##ModelId=4194F3F9012E
void load_test_pattern_basic(csc::UINT32 pageData, csc::UINT32 start_addr,
      csc::UINT32 count, unsigned int& expectFailCount,
      csc::UINT32& expectLFSR, bool load_dram );

unsigned int guessNoOpCount(unsigned int period);

void load_test_pattern_vmc_seq(csc::UINT32 pageData,
      csc::UINT32 start_addr,
      csc::UINT32 count, unsigned int& expectFailCount,
      csc::UINT32& expectLFSR, bool load_dram );

void load_test_pattern_ce(csc::UINT32 pageData, csc::UINT32 start_addr,
      csc::UINT32 count, unsigned int& expectFailCount,
      csc::UINT32& expectLFSR, bool load_dram );

void load_test_pattern_bit_walk(csc::UINT32 pageData, csc::UINT32 start_addr,
      csc::UINT32 count, unsigned int *expectFailCount,
      csc::UINT32 *expectLFSR, UINT *vplist, bool load_dram );

void load_test_pattern_quiescent(csc::UINT32 pageData, csc::UINT32 start_addr,
      csc::UINT32 count, unsigned int *expectFailCount,
      csc::UINT32 *expectLFSR, UINT *vplist, bool load_dram );

void load_test_pattern_fail_last_vec(csc::UINT32 pageData,
      csc::UINT32 start_addr,
      csc::UINT32 count, unsigned int& expectFailCount,
      csc::UINT32& expectLFSR, bool load_dram );

void load_test_pattern_fail_per_channel
(csc::UINT32 pageData, csc::UINT32 start_addr,
      csc::UINT32 count, unsigned int *expectFailCount,
      csc::UINT32 *expectLFSR, int brdOffset, bool load_dram );

void clear_dram(csc::UINT32 pageData,
   csc::UINT32 start_addr, csc::UINT32 count);

void clear_capture_memory(csc::UINT32 pageData,
   csc::UINT32 start_addr, csc::UINT32 count);

void load_test_pattern_loop1(csc::UINT32 pageData,
      csc::UINT32 start_addr,
      csc::UINT32 vecDepth, csc::UINT32& expectFailCount,
      csc::UINT32& expectLFSR, csc::UINT32& cycleCount, bool load_dram );

void load_test_pattern_loop2(csc::UINT32 pageData,
      csc::UINT32 start_addr,
      csc::UINT32 vecDepth, unsigned int loopSize,
      unsigned int loopCount, csc::UINT64& cycleCount, bool load_dram );

void load_test_pattern_loop_boundary(csc::UINT32 pageData,
      csc::UINT32 start_addr,
      csc::UINT32 vecDepth, csc::UINT32& expectFailCount,
      csc::UINT32& expectLFSR, csc::UINT32& cycleCount, bool load_dram );

void load_test_pattern_fail_cap_mem(
      csc::UINT32 pageData, csc::UINT32 start_addr,
      csc::UINT32 count, unsigned int& expectFailCount,
      csc::UINT32& expectLFSR, bool load_dram );

// Repeat test pattern
//##ModelId=4194F3F9014B
void load_test_pattern3(csc::UINT32 pageData, csc::UINT32 start_addr,
      csc::UINT32 count, unsigned int& expectCycCount,
      unsigned int& expectFailCount, csc::UINT32& expectLFSR );


   //##ModelId=4194F3F90169
void insertRepeatVector(int pageData, int repeatCount, int startAddr,
      int num_vectors, int& cycleCount, unsigned int& expectFailCount,
      csc_rt::RT_BIT *bitStream, int& histRamPtr, bool FailVector);

void insertLoop(csc::UINT32 pageData,
      csc::UINT32 loopStart, csc::UINT32 loopEnd, csc::UINT32 loopCount,
      csc::UINT32 loopLevel, csc::UINT32& cycleCount,
      csc::UINT32& expectFailCount, csc_rt::RT_BIT *bitStream,
      size_t bitStreamSize,
      csc::UINT32& histRamPtr);

void insertLoop2(csc::UINT32 pageData,
      csc::UINT32 loopStart, csc::UINT32 loopEnd, csc::UINT32 loopCount);


   //##ModelId=4194F3F901CE
void load_test_pattern4(csc::UINT32 pageData, csc::UINT32 start_addr,
       csc::UINT32 num_vectors, unsigned int& expectCycCount,
      unsigned int& expectFailCount, csc::UINT32& expectLFSR );


void load_test_pattern_progressive_rpt(csc::UINT32 pageData,
      csc::UINT32 start_addr,
      csc::UINT32 num_vectors,
      unsigned int& expectCycCount,
      unsigned int& expectFailCount, csc::UINT32& expectLFSR );

void setup_deep_capture(csc::UINT32 pageData,
      csc::UINT32 addr, csc::UINT32 count);

// This function is used to manually prime the vectors into the memory
// controller.  This is necessary to make sure vector data is present when a
// pattern burst starts.
void prime_from_dram(csc::UINT32 pageData,
      csc::UINT32 addr, csc::UINT32 count );

bool setDC_startVector(csc::UINT32 pageData, csc::UINT32 addr);
bool setDC_stopVector(csc::UINT32 pageData, csc::UINT32 addr);
bool setFC_startVector(csc::UINT32 pageData, csc::UINT32 addr);
bool setFC_stopVector(csc::UINT32 pageData, csc::UINT32 addr);

   //##ModelId=4194F3F90247
int dumpHistoryRAM(csc::UINT32 omniPage, int brdOffset, unsigned int &startTestID);

csc::UINT32
dumpDataCaptureMem(csc::UINT32 pageData, csc::UINT32 addr,
      csc::UINT32 numRecords, csc::UINT32 expectCycleCount, unsigned int &startTestID);

// Display the fail signature from LFSR.
// Display for just a few channels, not all 48, for now.
//##ModelId=4194F3F90259
int displayFailSignature(csc::UINT32 page, int brdOffset,
      int expectCycCount, unsigned int expectFailCount,
      unsigned int expectLFSR, unsigned int startTestID);

int displayFailSignaturePerChannel(csc::UINT32 page, int brdOffset,
      int expectCycCount, unsigned int *expectFailCount,
      csc::UINT32 *expectLFSR, unsigned int &startTestID);

   //##ModelId=4194F3F9028B
void initDpin96Board(int brdOffset);

   //##ModelId=4194F3F9028D
void setOmniLoopback(RtTgErrLoop mode);


// Run a pattern burst of at least 8K vectors, to test out
// background reload of SRAM, as well as DRAM refresh.
// load_dram argument indicates whether to load the pattern data into DRAM,
// or simply run the pattern burst repeatedly, allowing us to check the
// data retention capability of DRAM.

#if (STREAM_LOADING_TEST_ENABLE)
CSC::Diag::teDiagResult
mc_basic_pattern_burst(csc::UINT32 section, int brdOffset, bool load_dram, int &startTestID, unsigned int loading_type=0, unsigned int* pMiniCal=NULL);
#else  // STREAM_LOADING_TEST_ENABLE
CSC::Diag::teDiagResult
mc_basic_pattern_burst(csc::UINT32 section, int brdOffset, bool load_dram, unsigned int* pMiniCal=NULL);
#endif // STREAM_LOADING_TEST_ENABLE

CSC::Diag::teDiagResult
vmc_sequencer_basic(csc::UINT32 section, int brdOffset, bool load_dram);

CSC::Diag::teDiagResult
mc_ce(csc::UINT32 section, int brdOffset, bool load_dram);

CSC::Diag::teDiagResult
mc_bit_walk_test(csc::UINT32 section, int brdOffset, bool load_dram);

CSC::Diag::teDiagResult
mc_period_test(csc::UINT32 section, int brdOffset);

CSC::Diag::teDiagResult
mc_period_exp_test(csc::UINT32 section, int brdOffset);

double
exp_period_loop(csc::UINT32 section, int brdOffset, bool load_dram);

CSC::Diag::teDiagResult
mc_loop_test(csc::UINT32 section, int brdOffset, bool load_dram);

CSC::Diag::teDiagResult
mc_loop_boundary_test(csc::UINT32 section, int brdOffset, bool load_dram);

CSC::Diag::teDiagResult
mc_fail_capture_test(csc::UINT32 section, int brdOffset, bool load_dram);

// The "basic" repeat test.
//##ModelId=4194F3F902A9
CSC::Diag::teDiagResult
mc_repeat_test(csc::UINT32 section, int brdOffset, bool load_dram);


// Test multiple repeats.
//##ModelId=4194F3F902B4
CSC::Diag::teDiagResult
mc_mult_repeat_test(csc::UINT32 section, int brdOffset, bool load_dram);

   //##ModelId=4194F3F902C7
CSC::Diag::teDiagResult
mc_progressive_repeat(csc::UINT32 section, int brdOffset,
      bool load_dram);


CSC::Diag::teDiagResult
mc_fail_last_vec(csc::UINT32 section, int brdOffset, bool load_dram);

CSC::Diag::teDiagResult
mc_fail_per_channel(csc::UINT32 section, int brdOffset, bool load_dram);

   //##ModelId=4194F3F902F0
void setBoardOffset(unsigned int offset);

   //##ModelId=4194F3F902F9
unsigned int getBoardOffset(void);

void initCounter(int maxFail = 20);

static std::string m_boardVers;
static std::string m_buildFlavor;

int m_failCount;
int m_passCount;
//int m_totalCount;
int m_maxFailCount;


};  // end class

#endif   // _CSCMCDRAMDIAG_H_
