#ifndef XS_CPM_PATTERN_LOAD_H
#define XS_CPM_PATTERN_LOAD_H

//
// Copyright (C) LTX-Credence 2010
//               ALL RIGHTS RESERVED
//
// Module: XS_CpmPatternLoad.h
// Created: Oct 28, 2010
// Description:
//

#pragma once

#include <dev/UTLCommonPatTypes.h>
#include <dev/UTLPatternSupport.h>
#include "include/dev/UTL_BaseWrapper.h"
#include <pattern_load.h>

struct eve_cpm_pat_err {
    int channel;   // tester channel
    int addr;      // physical address
    int actual;    // actual memory data
    int expected;  // expected memory data
};


const int CPM_DATA_BUFFER_SIZE = 1024*EPF_BLOCK_MULT * MAX_X2_EXPANSION;    // buffer size is a power of 2
const int CPM_DATA_BUFFER_MOD = CPM_DATA_BUFFER_SIZE - 1;     // data buffer index mask used for buffer wrap
const int CPM_ERROR_BUFFER_SIZE = 100;                        // error data buffer per pattern block

class XS_CpmPatternLoad {
 public:

    //----------------------------------------------------------------------------
    // Constructor for SVM patterns
    //----------------------------------------------------------------------------
    XS_CpmPatternLoad(bool super,
		      int pid,
		      int physical_addr,
		      int vec_offset,
                      const vector<int> &pinlist,
                      const vector<int> &signalHeaderPinlist,
		      int num_vecs,
		      int addr_index,
		      int segment_id,
		      const char* file,
		      unsigned32 line);


    //----------------------------------------------------------------------------
    // Constructor for DVM patterns
    //----------------------------------------------------------------------------
    XS_CpmPatternLoad(bool super,
		      int pid,
		      int physical_addr,
		      int vec_offset,
                      const vector<int> &pinlist,
                      const vector<int> &signalHeaderPinlist,
		      int num_vecs,
		      int segment_id,
		      const char* file,
		      unsigned32 line);

    ~XS_CpmPatternLoad();


    void  FillBufferWithPinData(int pin_index, int16 *pin_vec_buf, UTLInstrPatVarSupport& patlv, UTLPatternNamespaceSupport& pg_ptr, bool flex_data = true);

    void  Load(std::map<int, vector<int16> > &vec_data, UTLInstrPatVarSupport& patlv, UTLPatternNamespaceSupport& pg_ptr);
 
    void WritePinVectorData(int pin_index, const std::set<int> &sites);

    //-----------------------------------------------------------------------------------------
    // Load a pattern block from the works space to the tester.
    //-----------------------------------------------------------------------------------------

    void  PatternDataVerify(int pin_index, ev_pattern_load_t *pl, int start_addr, reg_names dest_reg, reg_names pntr_reg, const std::set<int> &sites);
    void VerifyPatternData (reg_names data_reg, int t_pin, bool dspSendMode, unsigned32 data_addr, unsigned32 expected_data, unsigned32 mask = 0);
    void  DisplayPattError();

private:

  // read back and verify a previously loaded pattern


    bool IsDspSendMode (int t_pin);

 private:
    bool                     UseSuper;         // used to determine where to get pin info from.
    int                      Pid;          // pattern ID
    int                      MemAddr;      // allocated hardware physical memory start address
    int                      Offset;       // vector offset in pattern to start load
    int                      NumVecsPerWd; // number of vectors per pattern data word
    int                      NumVecs;      // number of vectors being loaded
    std::vector<int> pinlist;               // list of pins to be loaded
    std::vector<int> signalHeaderPinlist; // list of pins in the signal header
    int                      NumVecWds;    // size of pin vector data in words after positioning
    int                      StartAddrMod; // load start address modulo vectors per memory word
    int                      EndAddrMod;   // end load address modulo vectors per memory word
    int                      VecDataMask1; // first vector word mask for read-modify-write
    int                      VecDataMask2; // last vector word mask for read-modify-write
    bool                     DataVerDone;  // TPA finished verifying pattern data
    int                      DataError;    // Pattern verify error count
    bool                     VerifyStatus; // TRUE if PatternVerify has errors.
    int                      SegmentId;    // Currently DomainId - Should be changed to (int)UTLDigitalSlice if per slice loading is needed

    int  DataBuffer[CPM_DATA_BUFFER_SIZE];  // FIFO for pattern data download
    bool                     abort_load;
    struct eve_cpm_pat_err   ErrorData[CPM_ERROR_BUFFER_SIZE];  // Pattern verify error data
    bool                     m_debugPrint;

};





void load_cpm_pattern_block(int pid,
			    int phys_addr,
			    int vec_offset,
                            bool useSuper,
                            const vector<int> &pinlist,
                            const vector<int> &signalHeaderPinlist,
			    int num_vecs,
                            std::map<int, vector<int16> > &vec_data,
			    UTLInstrPatVarSupport& patlv,
			    UTLPatternNamespaceSupport& pg_ptr,
			    int segment_id,
			    const char *source_file = __FILE__,
			    unsigned32 line_num = __LINE__);
#endif
