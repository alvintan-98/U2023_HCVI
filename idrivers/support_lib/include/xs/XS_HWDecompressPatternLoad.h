#ifndef XS_HW_DECOMPRESS_PATTERN_LOAD_H
#define XS_HW_DECOMPRESS_PATTERN_LOAD_H

//
// Copyright (C) LTX-Credence 2010
//               ALL RIGHTS RESERVED
//
// Module: XS_HWDecompressPatternLoad.h
// Created: Oct 28, 2010
// Description:
//

#pragma once

#include <dev/UTLCommonPatTypes.h>
#include <dev/UTLPatternSupport.h>
#include "include/dev/UTL_BaseWrapper.h"
#include <pattern_load.h>
#include <XS_TimesetLookup.h>


// maximum number of vectors in the fifo is EPF_BLOCK_MULT*EV_VECTOR_BLOCK_SIZE
// If we are in flex/cpg mode, block size is EV_VECTOR_BLOCK_SIZE. if
// we are in EPF mode, block size is EPF_BLOCK_MULT*EV_VECTOR_BLOCK_SIZE.

const int DPM_COMPRESS_DATA_BUFFER_SIZE = EV_VECTOR_BLOCK_SIZE*EPF_BLOCK_MULT; // buffer size is a power of 2
// const DPM_COMPRESS_DATA_BUFFER_MOD = DPM_COMPRESS_DATA_BUFFER_SIZE - 1;     // data buffer index mask used for buffer wrap
const int DPM_COMPRESS_ERROR_BUFFER_SIZE = 100;                        // error data buffer per pattern block
const int DPM_COMPRESS_ARRAY_SIZE = 4;                                 // number of DataBuffer and LookupBuffer arrays
const int DPM_COMPRESS_ARRAY_MOD = DPM_COMPRESS_ARRAY_SIZE - 1;	   // array buffer index mask used for array wrap


// 2 bits are needed for each vector expansion count.
// So 8 vectors expansion count can fit in a 32 bit word (only 16 bits used).
// Max of 8K vectors per block.
const int DPM_EXPANSION_BUFFER_SIZE = DPM_COMPRESS_DATA_BUFFER_SIZE / 8;

struct eve_dpm_compress_pat_err {
    int channel;   // tester channel
    int addr;      // physical address
    int actual;    // actual memory data
    int expected;  // expected memory data
};



    //---------------------------------------------------------------------
    // Used for SVM pattern load
    //---------------------------------------------------------------------
class XS_HWDecompressPatternLoad  {
 public:
    
    XS_HWDecompressPatternLoad(bool super,
			       int pid,
			       int physical_addr,
			       int vec_offset,
                               std::vector<int> pinlist,
                               std::vector<int> signalHeaderPinlist,
			       int num_vecs,
			       UTLPatternNamespaceSupport& pg_ptr,
			       int segment_id,
			       const char* file,
			       unsigned32 line);

    //---------------------------------------------------------------------
    // Used for X2 pattern load
    //---------------------------------------------------------------------
    XS_HWDecompressPatternLoad(bool super,
			       int pid,
			       int physical_addr,
			       int vec_offset,
                               std::vector<int> pinlist,
                               std::vector<int> signalHeaderPinlist,
			       int num_vecs,
			       UTLPatternNamespaceSupport& pg_ptr,
			       int segment_id);

    //---------------------------------------------------------------------
    // Used for HFM pattern load
    //---------------------------------------------------------------------
    XS_HWDecompressPatternLoad(bool super,
			       int pid,
			       int physical_addr,
			       int vec_offset,
                               std::vector<int> pinlist,
                               std::vector<int> signalHeaderPinlist,
			       int num_vecs,
			       EVP_ExecutionMode exec_mode,
			       UTLPatternNamespaceSupport& pg_ptr,
			       int segment_id);


    ~XS_HWDecompressPatternLoad();

    //-------------------------------------------------------------------------------------
    // This etic only loads patterns from the .epf file.
    // To load from workspace use EVe_DPM_PatternLoad etic.
    //-------------------------------------------------------------------------------------

    void  GetLastPinIndex(UTLPatternNamespaceSupport& pg_ptr);
    void  LoadCompressedEpf(int addr_index, UTLInstrPatVarSupport& patlv, UTLPatternNamespaceSupport& pg_ptr, boolean doHWInit);
    
    void  LoadCompressedEpf_HFM(int addr_index, UTLInstrPatVarSupport& patlv, UTLPatternNamespaceSupport& pg_ptr, unsigned32* aliasToTS, int* NumAlias, int MaxAlias, unsigned32 *SourceSyncModes, unsigned32* XORModes, boolean doHWInit);
    
    void  PackExpansionData(int *ExpansionData);
    void WritePinVectorData(int pin_index, int pin_pgid, XS_TimeSetLookup *lookup);
    
private:
    void WriteSWDecompress (int num_sw_pins, int start_addr, int new_start_addr_mod);  // Write the s/w decompressed channels.
    void WriteSourceSyncSWDecompress (int num_ss_sw_pins, int start_addr, int new_start_addr_mod, bool IsDMM, bool IsQMM);  // Write the s/w decompressed channels.
    void WriteSourceSyncHWDecompress (int32 segment_id, int num_ss_hw_pins, int start_addr, int new_start_addr_mod, bool IsDMM, bool IsQMM, bool print_debug);  // write chaced h/w decomp channels.
    void PrepDataForSourceSyncHardware (int32 segment_id, int t_pin, int start_addr, int new_start_addr_mod, int num_vec_words, unsigned32 alias_to_ts, int * CompressedData, bool IsDMM, bool IsQMM, bool write_ss_decomp_addr_reg, bool print_debug);

    int  LastPinIndex;
    bool UseSuper;  // use super or sub pattern load structure
    int  Pid;          // pattern ID
    int  MemAddr;      // allocated hardware physical memory start address
    int  Offset;       // vector offset in pattern to start load
    int  NumVecs;      // number of vectors being loaded
    std::vector<int> pinlist;               // list of pins to be loaded
    std::vector<int> signalHeaderPinlist; // list of pins in the signal header
    int  NumVecWds;    // size of pin vector data in words after positioning
    int  StartAddrMod; // load start address modulo 4
    int  EndAddrMod;   // end load address modulo 4
    bool SourceSyncHwDecompression;  //Use Source Sync hardware or use software decompression.
    int  VecDataMask1; // first vector word mask for read-modify-write
    int  VecDataMask2; // last vector word mask for read-modify-write
    EVP_ExecutionMode ExecMode;  // Needed for HFM modes.
    int  DataBuffer[DPM_COMPRESS_DATA_BUFFER_SIZE];  // FIFO for pattern data download

    int  LookupBuffer [EV_PIN_PEC_MODE_MAX][DPM_COMPRESS_DATA_BUFFER_SIZE]; 
    int  LookupBufferSize;
       
    int  ExpansionBuffer[DPM_EXPANSION_BUFFER_SIZE];  // FIFO for Expansion data.
    int  DataBufferSize;                              // holds number of vectors
    int  ExpansionBufferSize; // holds expansion data size
    int  EventData;   // holds enum of event that occured.
    bool abort_load;
    bool tpa_abort;
    int  SourceSyncModes[DPM_COMPRESS_DATA_BUFFER_SIZE];
    int  XORModes[DPM_COMPRESS_DATA_BUFFER_SIZE];
    
    int SegmentId;    // Currently DomainId - Should be changed to (int)UTLDigitalSlice if per slice loading is needed
    struct eve_dpm_compress_pat_err ErrorData[DPM_COMPRESS_ERROR_BUFFER_SIZE];  // Pattern verify error data
    
    // These variables are used in WritePinVectorData
    int evh_NumNormDecomp;         // Number of normal decomp channels that are loaded.
    int evh_NumSourceSyncDecomp;   // Number of source sync decomp channels that are loaded.
    int evh_NumSWPins;  	     // Number of pins that need s/w decomp loading.
    int evh_NumSourceSyncSWPins;  // Number of pins that need s/w decomp for source sync.
    int evh_NumSourceSyncHWPins;  // Number of pins that need BIBB h/w decomp.

    // Flag to determine when to write decompression address register due to VX4
    bool write_decomp_addr_reg;
    bool write_ss_decomp_addr_reg;

    bool evh_HFMMode;
    bool evh_StartOddCycle;
    bool evh_Expand5Bug;

    bool evh_QMM_Normal_ok;
    int evh_MaxAlias;		
    int num_source_sync_pins;
    int num_xor_pins;





    enum EV_DPM_EVENT_DATA {
	EV_DPM_NO_EVENT	     = 0x000000,
	EV_DPM_SVM_MODE	     = 0x000001,
	EV_DPM_DVM_MODE          = 0x000002,
	EV_DPM_START_PATTERN     = 0x000004,
	EV_DPM_START_BLOCK       = 0x000008,
	EV_DVM_EXPANSION_BUG     = 0x000010,
	EV_DPM_HFM_MODE	     = 0x000020
    };
    
    bool m_debugPrint;
    
};



void
load_flex_dpm_compress_pattern_block(int pid,
				     int phys_addr,
				     int vec_offset,
                                     std::vector<int> pinlist,
                                     std::vector<int> signalHeaderPinlist,
				     int num_vecs,
				     int addr_index,
				     UTLInstrPatVarSupport& patlv,
				     UTLPatternNamespaceSupport& pg_ptr,
				     int segment_id,
                                     boolean needInitHWDecompress,
				     const char *source_file = __FILE__,
				     unsigned32 line_num = __LINE__);

void
load_flex_dpm_hfm_compress_pattern_block(int pid,
					 int phys_addr,
					 int vec_offset,
                                         std::vector<int> pinlist,
                                         std::vector<int> signalHeaderPinlist,
					 int num_vecs,
					 int addr_index,
					 UTLInstrPatVarSupport& patlv,
					 UTLPatternNamespaceSupport& pg_ptr,
					 unsigned32 *aliasToTS,
					 int* NumAlias,
					 int MaxAlias,
					 unsigned32* SourceSyncModes,
					 unsigned32* XORModes,
					 EVP_ExecutionMode exec_mode,
					 int segment_id,
                                         boolean needInitHWDecompress,
					 const char * = __FILE__,
					 unsigned32  = __LINE__);




#endif
