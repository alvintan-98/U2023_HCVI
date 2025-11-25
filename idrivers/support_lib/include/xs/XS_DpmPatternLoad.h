#ifndef XS_DPM_PATTERN_LOAD_H
#define XS_DPM_PATTERN_LOAD_H

//
// Copyright (C) LTX-Credence 2010
//               ALL RIGHTS RESERVED
//
// Module: XS_DpmPatternLoad.h
// Created: Oct 28, 2010
// Description:
//

#pragma once

#include <dev/UTLCommonPatTypes.h>
#include <dev/UTLPatternSupport.h>
#include "include/dev/UTL_BaseWrapper.h"
#include <pattern_load.h>
#include <XS_TimesetLookup.h>

struct eve_dpm_pat_err {
    int channel;   // tester channel
    int addr;      // physical address
    int actual;    // actual memory data
    int expected;  // expected memory data
};

class TSPatternAddrXref;
const int DPM_DATA_BUFFER_SIZE = 1024*EPF_BLOCK_MULT * MAX_X2_EXPANSION +2;    // buffer size is a power of 2
const int DPM_DATA_BUFFER_MOD = DPM_DATA_BUFFER_SIZE - 1;     // data buffer index mask used for buffer wrap
const int DPM_ERROR_BUFFER_SIZE = 100;                        // error data buffer per pattern block

class XS_DpmPatternLoad {
 public:

    //----------------------------------------------------------------------------
    // Constructor for SVM patterns
    //----------------------------------------------------------------------------
    XS_DpmPatternLoad(bool super,
		      int pid,
		      int physical_addr,
		      int vec_offset,
                      const vector<int> &pinlist,
                      const vector<int> &signalHeaderPinlist,
		      int num_vecs,
                      const TSPatternAddrXref *loadXRef,
		      int addr_index,
		      int segment_id,
		      const char* file,
		      unsigned32 line);


    //----------------------------------------------------------------------------
    // Constructor for DVM patterns
    //----------------------------------------------------------------------------
    XS_DpmPatternLoad(bool super,
		      int pid,
		      int physical_addr,
		      int vec_offset,
                      const vector<int> &pinlist,
                      const vector<int> &signalHeaderPinlist,
		      int num_vecs,
                      const TSPatternAddrXref *loadXRef,
		      int segment_id,
		      const char* file,
		      unsigned32 line);

    ~XS_DpmPatternLoad();


    void  WriteVectorData(int pin_pgid, vector<int16>& pin_data, UTLInstrPatVarSupport& patlv, UTLPatternNamespaceSupport& pg_ptr, bool flex_data = true, bool dpmos_flag = false);

    void  Load(std::map<int, vector<int16> > &vec_data, UTLInstrPatVarSupport& patlv, UTLPatternNamespaceSupport& pg_ptr, bool dpmos_flag);
 
private:

  // read back and verify a previously loaded pattern

 private:
    bool                     UseSuper;         // used to determine where to get pin info from.
    int                      Pid;          // pattern ID
    int                      MemAddr;      // allocated hardware physical memory start address
    int                      Offset;       // vector offset in pattern to start load
    int                      NumVecsPerWd; // number of vectors per pattern data word
    int                      NumVecs;      // number of vectors being loaded
    std::vector<int> pinlist;               // list of pins to be loaded
    std::vector<int> signalHeaderPinlist; // list of pins in the signal header
    int                      NumVecWds[EV_PIN_PEC_MODE_MAX];    // size of pin vector data in words after positioning
    int                      StartAddrMod[EV_PIN_PEC_MODE_MAX]; // load start address modulo vectors per memory word
    int                      EndAddrMod[EV_PIN_PEC_MODE_MAX];   // end load address modulo vectors per memory word
    int                      VecDataMask1[EV_PIN_PEC_MODE_MAX]; // first vector word mask for read-modify-write
    int                      VecDataMask2[EV_PIN_PEC_MODE_MAX]; // last vector word mask for read-modify-write
    bool                     DataVerDone;  // TPA finished verifying pattern data
    int                      DataError;    // Pattern verify error count
    bool                     VerifyStatus; // TRUE if PatternVerify has errors.
    int                      SegmentId;    // Currently DomainId - Should be changed to (int)UTLDigitalSlice if per slice loading is needed

    bool                     abort_load;
    struct eve_dpm_pat_err   ErrorData[DPM_ERROR_BUFFER_SIZE];  // Pattern verify error data
    bool                     DpmosFlag;
    bool                     m_debugPrint; 
    const TSPatternAddrXref *m_loadXRef;

};



void load_dpm_pattern_block(int pid,
			    int phys_addr,
			    int vec_offset,
                            const vector<int> &pinlist,
                            const vector<int> &signalHeaderPinlist,
			    int num_vecs,
                            std::map<int, vector<int16> > &vec_data,
			    UTLInstrPatVarSupport& patlv,
			    UTLPatternNamespaceSupport& pg_ptr,
			    int segment_id,
			    bool dpmos_flag,
                            const TSPatternAddrXref *loadXRef,
			    const char *source_file = __FILE__,
			    unsigned32 line_num = __LINE__);


#endif
