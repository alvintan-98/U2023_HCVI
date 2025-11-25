#pragma once
//*******************************************************************
//
// Revision Information:
//
//*******************************************************************
//
//	$Workfile: CSCDcmDeserDiag.h $
//
//-------------------------------------------------------------------
//
// Copyright (C) 2008 Credence Systems Corporation
//
// Version: 2.0
// 
// Date:	
// Author:  Cheng-Wei Lee 
//
// Description: This file is the header file for the diagnostic software
//		for DCM deserializer. 
//             
//
// 09/15/08 CWL: Created
//

#if !defined(_CSCDCMDESERIALIZEDIAG_H_)
#define  _CSCDCMDESERIALIZEDIAG_H_

//##ModelId=4194F3F400F4
#include "CSCKalosRT.h"
#include "DiagDisplayUtil.h"

#define min(a,b)  (((a) < (b)) ? (a) : (b))

class CSCDcmDeserializeDiag {

private:

  std::stringstream sout;

	char m_speBuf[256];

  unsigned short *m_capMemSTILtag;
  unsigned short *m_capMemSTILoffset;
  unsigned int	m_slot;
  unsigned int  m_boardOffset;
  unsigned int	m_MemDepth;
  unsigned int	m_period;
  unsigned int	m_start_address;
  unsigned int	m_num_vectors_functional;
  unsigned int m_maxFailCount;

  int 		m_histCycCnt[64];  // same size as history RAM
  CTaskBase *	m_DCInterface;

public:
  static const int NUM_EDGE_SET = 2;

  CSCDcmDeserializeDiag(int slot, CTaskBase *DCInterface);
  ~CSCDcmDeserializeDiag();

  unsigned int getBoardOffset(void);
  int init(unsigned int slot, unsigned int slice);

  CSC::Diag::teDiagResult runTest(csc::UINT32 section, int brdOffset);


private:
  void prime_from_dram(csc::UINT32 pageData, csc::UINT32 addr,
					csc::UINT32 count );
  int check_pg_busy(unsigned int pageData, csc::UINT64 timeout);
  int dumpHistoryRAM(csc::UINT32 omniPage, int brdOffset, unsigned int& testID);
  int displayFailSignature(csc::UINT32 page, int brdOffset, int	expectCycCount,
		 unsigned int *expectFailCount, unsigned int *expectLFSR, unsigned int& testID);
  void initDpin96Board(int brdOffset);
  void setup_uram(csc::UINT32 pageData, int startAddr, csc::UINT32 cycCount,
		csc::UINT32 stopAddr, bool ecr_en = false);
  void setOmniLoopback(RtTgErrLoop mode);
  void setup_history_ram(csc::UINT32 pageData, int brdOffset);
  void setup_period_ram(csc::UINT32 pageData);
  void setup_tset(csc::UINT32 pageData, csc_rt::UINT *vplist,
		unsigned int* 	pMiniCal);
  void setup_fset(csc::UINT32 pageData, csc_rt::UINT *vplist);
  void setup_pe(csc::UINT32 pageData, csc::UINT32 channels);
  void setup_deep_capture(csc::UINT32 pageData, csc::UINT32 addr,
		csc::UINT32 count);
  int  check_bi_fifo_busy(unsigned int timeout);

  void setPeriod(unsigned int p);

  void mc_init(csc::UINT32 pageData);

  void setup_dcm_deser_size(csc::UINT32 pageData, unsigned int size);
  void setup_deser_chan_mode(csc::UINT32 pageData, unsigned int deser_chan,
	    unsigned int data_chan, unsigned int ctrl_chan, unsigned int mode);
  void clear_deser_chan_mode(csc::UINT32 pageData, unsigned int des_chan);
  void setup_dcm_deser_endian(csc::UINT32 pageData, unsigned int big_endian);
  void dcm_deser_flush(csc::UINT32 pageData);
  void dcm_deser_reset(csc::UINT32 pageData);

  unsigned int 	getPeriod(unsigned int& per);
  double 	getPeriod(double& per);

  void cleanDcm(csc::UINT32 pageData);

  bool check_VLD_busy(unsigned int page, unsigned int csr_timeout=100);

  void set_vector_tag(csc::UINT32 pageData, csc::UINT32 start_addr,
		csc::UINT32 count, csc::UINT32 type, csc::UINT32 start);

  void inject_fail_data(csc::UINT32 pageData, csc::UINT32 start_addr,
		csc::UINT32 count, csc::UINT32 start_chan,
		csc::UINT32 chan_gap, csc::UINT32 first_fault_cycle,
		csc::UINT32 fault_gap, unsigned int *expectFailCount,
		unsigned int *expectLFSR, unsigned int des_chan_count);

  void load_simple_pattern(csc::UINT32 pageData, csc::UINT32 start_addr);

  void load_test_pattern(csc::UINT32 pageData,
	csc::UINT32 start_addr, csc::UINT32 count,
	unsigned int *expectFailCount, unsigned int *expectLFSR,
	unsigned int des_chan_count, unsigned int des_gap_index);


  bool CompareSimpleResult(csc::UINT32	pageData, unsigned int& testID, const char * comment);

  bool CompareDcmResult(csc::UINT32 pageData, csc::UINT32 start_addr,
	csc::UINT32 count, csc::UINT32 start_chan, csc::UINT32 chan_gap,
	csc::UINT32 first_fault_cycle, csc::UINT32 fault_gap,
	csc::UINT32 width, bool big_endian, unsigned int des_chan,
    unsigned int& testID, const char * comment);

}; // class CSCDcmDeserializeDiag

#endif  // _CSCDCMDESERIALIZEDIAG_H_
