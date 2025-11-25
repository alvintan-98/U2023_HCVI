#pragma once
#if !defined(_CSCMCSCANDIAG_H_)
#define  _CSCMCSCANDIAG_H_

#include <string>
#include <sstream>
#include <vector>
#include <iostream>
#include "DPIN96CardImp.h"
#include <set>
#include <map>
#include "dcTaskBase.h"
#include "DiagCommonValues.h"

#define SUPPORT_32_SCAN_CHAIN           1

#if (SUPPORT_32_SCAN_CHAIN)
#define MAX_BUS_WIDTH_PER_SIDE          16
#else
#define MAX_BUS_WIDTH_PER_SIDE          8
#endif

class CSCScanDiag  {

public:

 static const unsigned int HISTORY_RAM_DEPTH = S_PG_HST_RAM_ALL;

 //***********************************************************************
 //* default xtor
 //***********************************************************************
 CSCScanDiag(void) {} ;

 //***********************************************************************
 //* SPE controller official xtor
 //***********************************************************************
 CSCScanDiag(int slot, CTaskBase *DCInterface);

 virtual ~CSCScanDiag() ;

 //***********************************************************************
 //* Reset the memory controller, and init DRAM.
 //* Gerald says we need to do this once per process,
 //* or perhaps once per power-up.
 //***********************************************************************
 void scan_init(csc::UINT32 pageData);

 //***********************************************************************
 //* Check to see if a pattern is running in Omni.
 //* This checks a single omni only!
 //***********************************************************************
 int check_pg_busy(unsigned int pageData, unsigned int timeout);

 //***********************************************************************
 //* Check the status of the main DPIN96 instruction FIFO.
 //* It is 512 words (instructions) deep, but here we will
 //* pause if the (current) depth exceeds 8 words.
 //***********************************************************************
 int check_bi_fifo_busy(unsigned int timeout);

 //***********************************************************************
 //* Parse / interpret environment variables pertaining to MC diags.
 //***********************************************************************
 void UpdateCharParams(void);

 //***********************************************************************
 //*
 //***********************************************************************
 static const int MAX_BOARDS                    = 40;
 static const int NUM_EDGE_SET                  = 2;

 //***********************************************************************
 //* Global variables / flags corresponding to environment variables.
 //***********************************************************************
 enum teDatalogLevel {
        keDatalogNone,
        keDatalogFail,
        keDatalogPass,
        keDatalogAll,
 };

private:

 std::stringstream  sout;

	std::string m_s_datalog_level;
	std::string m_s_stress_test_weight;
	std::string m_s_para_prescan;
	std::string m_s_para_postscan;
	std::string m_s_scan_bus_width;
	std::string m_s_scan_chan_map;
	std::string m_s_num_vectors;
	std::string m_s_start_addr;
	std::string m_s_scan_offset;
	std::string m_s_addr_inc;
	std::string m_s_mc_init;
	std::string m_s_period;
	std::string m_s_period_decr;

	char m_speBuf[256];

 int                m_histCycCnt[64];  // same size as history RAM

 //***********************************************************************
 //* Since capture memory can be up to 16 million records deep,
 //* the STILtag array is allocated dynamically.
 //***********************************************************************
 int *              m_capMemSTILtag;
 static const int   MAX_CAPTURE_MEMORY_DEPTH = 16*1024*1024;

 unsigned int       m_slot;

 teDatalogLevel     m_datalog_level;
 unsigned int       m_num_vectors_functional;
 unsigned int       m_scan_bus_chan_map[MAX_BUS_WIDTH_PER_SIDE];
 unsigned int       m_start_address;
 unsigned int       m_start_scan_addr;
 unsigned int       m_offset_scan_addr;
 unsigned int       m_scan_bus_width;
 unsigned int       m_stress_test_weight;
 unsigned int       m_stress_total_cycles;
 unsigned int       m_address_increment;
 unsigned int       m_max_fail;
 bool               m_enable_init;
 unsigned int       m_period;
 unsigned int       m_period_decr;
 unsigned int       m_sleep_interval;
 unsigned int       m_boardOffset;

 CSCDPIN96CardImp * pDPIN96;
 CSCKalosRT *       pRT;

 CTaskBase *        m_DCInterface;

#if (SUPPORT_32_SCAN_CHAIN)
 unsigned int       m_max_bus_width;
#endif

public:

 enum teFirmwareLevel {
       keDpin96_unknown,
       keDpin96_Rev_C,
       keDpin96_VMC,
 };

private:
 //***********************************************************************
 //* Is hardware running with VMC firmware or not?
 //***********************************************************************
 teFirmwareLevel    m_firmwareLevel;
#if (SUPPORT_32_SCAN_CHAIN)
 void               findMaxBusWidth(void);
#endif

public:

 void               setPeriod(unsigned int p);
 unsigned int       getPeriod(unsigned int& p);
 double             getPeriod(double& p);

 int                ScanDiag_init(unsigned int slot, unsigned int slice);
 void               ScanDiag_cleanup(void);

 void               increment_VLC_addr(csc::UINT32 pageData,csc::UINT32 offset);

 bool               check_VLD_busy(unsigned int page,
                                          unsigned int csr_timeout=100);
 //***********************************************************************
 //* Set up the minimum necessities in history RAM for purposes
 //* of running the MC to OMNI transfer test:
 //*     - Clear history RAM
 //*     - Log all vectors / cycles
 //***********************************************************************
 void setup_history_ram(csc::UINT32 pageData, int brdOffset);

 //***********************************************************************
 //* Program Omni timeset ram (TG_TS_RAM) -- this version uses
 //* RTlib functions
 //***********************************************************************
 void setup_tset(csc::UINT32 pageData, csc_rt::UINT *vplist);

 //***********************************************************************
 //* Program PATE V100 pin electronics
 //***********************************************************************
 void setup_pe(csc::UINT32 pageData, csc::UINT32 channels);

 //***********************************************************************
 //* Program Omni format ram (TG_FS_RAM) -- this version uses
 //* RTlib functions
 //***********************************************************************
 void setup_fset(csc::UINT32 pageData, csc_rt::UINT *vplist);

 void setup_period_ram(csc::UINT32 pageData);

 //***********************************************************************
 //* Utility functions for reading / writing DRAM.
 //* They work with either rev C or VMC firmware.
 //***********************************************************************
 void setVectorAddress(unsigned int pageData, unsigned int startAddr);
 void writeDramWord(unsigned int pageData, unsigned int wordOffset,
      unsigned int data);

 void flushVLCtoDram(unsigned int pageData);

 //***********************************************************************
 //* Load the URAM program for diags -- using RT lib functions.
 //* Set up the minimum necessities in URAM for purposes
 //* of running the MC to OMNI transfer test:
 //*     - DRAM or SRAM start address
 //*     - LVM Cycle Count
 //***********************************************************************
 void setup_uram(csc::UINT32 pageData, int startAddr,
                 csc::UINT32 cycCount, csc::UINT32 stopAddr,
                 bool ecr_en = false );

 //***********************************************************************
 //* This function loads a binary test pattern (i.e. vector data)
 //* into DRAM in the specified DPIN96 board and memory controller.
 //* It uses a very low-level approach.
 //* This func always uses DRAM macro 0 (SABC) and 3-bit vector
 //* width mode.
 //* Count must be an integer multiple of 6.
 //***********************************************************************
 void load_test_pattern(csc::UINT32 pageData, csc::UINT32 addr,
                        csc::UINT32 count );

 void load_test_pattern_basic(csc::UINT32 pageData, csc::UINT32 start_addr,
                        csc::UINT32 count, csc::UINT32 bus_width,
                        unsigned int *expectFailCount, csc::UINT32 *expectLFSR,
                        bool load_dram );

 void load_test_pattern_streaming(csc::UINT32 pageData, csc::UINT32 start_addr,
                        csc::UINT32 count, csc::UINT32 bus_width,
                        unsigned int *expectFailCount, csc::UINT32 *expectLFSR,
                        bool load_dram );

 void load_test_pattern_stress(csc::UINT32 pageData, csc::UINT32 start_addr,
                        csc::UINT32 bus_width, unsigned int * expectFailCount,
                        csc::UINT32 *expectLFSR, bool load_dram);

 void setup_deep_capture(csc::UINT32 pageData, csc::UINT32 addr,
                        csc::UINT32 count);

 //***********************************************************************
 //* This function is used to manually prime the vectors into the memory
 //* controller.  This is necessary to make sure vector data is present
 //* when a pattern burst starts.
 //***********************************************************************
 void prime_from_dram(csc::UINT32 pageData, csc::UINT32 addr,
                        csc::UINT32 count );

 int dumpHistoryRAM(csc::UINT32 omniPage, int brdOffset, int startTestID);

 //***********************************************************************
 //* Display the fail signature from LFSR.
 //* Display for just a few channels, not all 48, for now.
 // Warning : You have to increment startTestID because you
 // pass expectLSFR and expectFailCount as arrays, which elements may not be equal!
 //***********************************************************************
 int displayFailSignature(csc::UINT32 page, int brdOffset, int expectCycCount,
                        unsigned int *expectFailCount, csc::UINT32 *expectLFSR, int startTestID);

 void initDpin96Board(int brdOffset);

 void setOmniLoopback(RtTgErrLoop mode);

 //***********************************************************************
 //* Run a pattern burst of at least 8K vectors, to test out
 //* background reload of SRAM, as well as DRAM refresh.
 //* load_dram argument indicates whether to load the pattern data into DRAM,
 //* or simply run the pattern burst repeatedly, allowing us to check the
 //* data retention capability of DRAM.
 //***********************************************************************
 CSC::Diag::teDiagResult mc_basic_pattern_burst(csc::UINT32 section,
						int brdOffset, bool load_dram);

 CSC::Diag::teDiagResult mc_scan_streaming_verify(csc::UINT32 section,
						int brdOffset, bool load_dram);

 CSC::Diag::teDiagResult scan_stress_burst(csc::UINT32 section,
                                                int brdOffset, bool load_dram);

 void form_start_scan_vector(csc::UINT32 pageData,
                                                unsigned int num_cycle);

 void mc_pattern_preparation1( csc::UINT32 pageData,
                 csc::UINT32 start_address, csc::UINT32 pre_count,
                 csc::UINT32 post_count,    csc::UINT32 scan_count,
#if (SUPPORT_32_SCAN_CHAIN)
                csc::UINT32 scan_offset,   csc::UINT32 bus_width);
#else
                csc::UINT32 bus_width);
#endif

 void mc_pattern_preparation2( csc::UINT32 pageData,
                 csc::UINT32 start_address, csc::UINT32 pre_count,
                 csc::UINT32 post_count,    csc::UINT32 bus_width);

 void mc_scan_form_vectors(csc::UINT32 pageData,
                        csc::UINT32 address, csc::UINT32 bus_width,
                        csc::UINT32 count);

 void mc_scan_cleanup_scan_id(void);

 void mc_scan_setup_csr(csc::UINT32 mode);

 void mc_scan_setup_chan_id(csc::UINT32 channel,
                        csc::UINT32 bus_id, int scan_in_out);

 void mc_scan_setup_address(csc::UINT32 run_ptr,
                                        csc::UINT32 offset);

 void setBoardOffset(unsigned int offset);

 unsigned int getBoardOffset(void);

 void scan_channel_data_restore(csc::UINT32 pageData,
                                             csc::UINT32 bus_width,
                                             unsigned int *expectFailCount);

 void scan_inject_faults_basic(csc::UINT32 pageData,
                csc::UINT32 count, csc::UINT32 bus_width,
                csc::UINT32 *expectLFSR, unsigned int *expectFailCount,
                unsigned int gap);

 void scan_inject_faults_stress(csc::UINT32 pageData,
                csc::UINT32 bus_width, csc::UINT32 *expectLFSR,
                unsigned int *expectFailCount);

 static std::string m_boardVers;
 static std::string m_buildFlavor;

};  // end class CSCScanDiag

#endif   // _CSCMCSCANDIAG_H_
