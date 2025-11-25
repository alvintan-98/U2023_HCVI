#ifndef XS_HFM_DPM_PATTERN_LOAD_H
#define XS_HFM_DPM_PATTERN_LOAD_H

//
// Copyright (C) LTX-Credence 2010
//               ALL RIGHTS RESERVED
//
// Module: XS_HfmDpmPatternLoad.h
// Created: Oct 28, 2010
// Description:
//



#ifndef UTL_COMMON_PAT_TYPES_h
#include <dev/UTLCommonPatTypes.h>
#endif

#ifndef UTL_PATTERNLV_SUPPORT_H
#include <dev/UTL_PatternLVSupport.h>
#endif


#ifndef PATTERN_LOAD_H
#include <pattern_load.h>
#endif


// maximum number of vectors in the fifo is EPF_BLOCK_MULT*EV_VECTOR_BLOCK_SIZE
// If we are in flex/cpg mode, block size is EV_VECTOR_BLOCK_SIZE. if
// we are in EPF mode, block size is EPF_BLOCK_MULT*EV_VECTOR_BLOCK_SIZE.

const int DPM_HFM_DATA_BUFFER_SIZE = EV_VECTOR_BLOCK_SIZE*EPF_BLOCK_MULT;    // buffer size is a power of 2
const int DPM_HFM_ARRAY_SIZE = 4;
const int DPM_HFM_ARRAY_MOD = DPM_HFM_ARRAY_SIZE - 1;     // data buffer index mask used for buffer wrap
const int DPM_HFM_ERROR_BUFFER_SIZE = 100;                        // error data buffer per pattern block

struct eve_dpm_hfm_pat_err {
    int channel;   // tester channel
    int addr;      // physical address
    int actual;    // actual memory data
    int expected;  // expected memory data
};


class XS_HfmDpmPatternLoad {
public:

  XS_HfmDpmPatternLoad(boolean super,
		       int pid,
		       int physical_addr,
		       int vec_offset,
		       int num_pins,
		       int num_vecs,
		       EVP_ExecutionMode exec_mode,
		       int segment_id);

  ~XS_HfmDpmPatternLoad();


  void  LoadFlex_HFM(int addr_index, EVf_FlexVToc* vtoc, UTLPatternLV& patlv, UTLPatternGroup& pg_ptr, int *pin_list, unsigned32* aliasToTS, unsigned32* SourceSyncModes, unsigned32* XORModes);


  //-----------------------------------------------------------------------------------------
  // Load a pattern block from the works space to the tester.
  //-----------------------------------------------------------------------------------------
  void  LoadWS_HFM(VirtVPtrArray& levels_vda, UTLPatternLV& patlv, UTLPatternGroup& pg_ptr, int *pin_list, unsigned32* aliasToTS, unsigned32* SourceSyncModes, unsigned32* XORModes);

  
  void  ReloadFlexPin_HFM(int addr_index, EVf_FlexVToc *vtoc,  UTLPatternLV& patlv, UTLPatternGroup& pg_ptr,
			  int block_index, int* pin_list, int pin, unsigned32* aliasToTS, unsigned32* SourceSyncModes, unsigned32* XORModes);
  
  void  DisplayPattError();

private:

  // read back and verify a previously loaded pattern
  void  PatternDataVerify(int pin_index, ev_pattern_load_t *pl, int start_addr, reg_names dest_reg, reg_names pntr_reg);
  void VerifyPatternData (reg_names data_reg, int t_pin, unsigned32 data_addr, unsigned32 expected_data, boolean QmmMate, boolean IsDMM, boolean IsQMM, boolean ss_chan, boolean xor_chan, unsigned32 mask = 0);
  void WritePinVectorData(int pin_index);

private:
    bool                     UseSuper;         // used to determine where to get pin info from.
    int                      Pid;          // pattern ID
    int                      MemAddr;      // allocated hardware physical memory start address
    int                      Offset;       // vector offset in pattern to start load
    int                      NumVecsPerWd; // number of vectors per pattern data word
    int                      NumVecs;      // number of vectors being loaded
    int                      NumPins;      // number of pin records
    int                      NumVecWds;    // size of pin vector data in words after positioning
    int                      StartAddrMod; // load start address modulo vectors per memory word
    int                      EndAddrMod;   // end load address modulo vectors per memory word
    int                      VecDataMask1; // first vector word mask for read-modify-write
    int                      VecDataMask2; // last vector word mask for read-modify-write
    bool                     DataVerDone;  // TPA finished verifying pattern data
    int                      SegmentId;    // Currently DomainId - Should be changed to (int)UTLDigitalSlice if per slice loading is needed
    EVP_ExecutionMode        ExecMode;     // Exec Mode for this pattern.

    int16                    DataBuffer[DPM_HFM_DATA_BUFFER_SIZE];  // FIFO for pattern data download
    int                      DataBufferSize;  // holds number of vectors
    unsigned32               AliasToTSMap;  // holds aliasTOTS for this pin
    int                      DataError;     // Pattern verify error count
    bool                     VerifyStatus;  // TRUE if PatternVerify has errors.
    bool                     abort_load; 
    bool                     tpa_abort;

    struct eve_dpm_hfm_pat_err ErrorData[DPM_HFM_ERROR_BUFFER_SIZE];  // Pattern verify error data
    int16                    SourceSyncModes[DPM_HFM_DATA_BUFFER_SIZE];
    int                      SourceSyncModesSize;
    int16                    XORModes[DPM_HFM_DATA_BUFFER_SIZE];
    int16                    PinPairs[DPM_HFM_DATA_BUFFER_SIZE];
};


void
load_flex_dpm_hfm_pattern_block(int pid,
				int phys_addr,
				int vec_offset,
				int *pin_list,
				int num_pins,
				int num_vecs,
				int addr_index,
				EVf_FlexVToc* vtoc,
				UTLPatternLV& patlv,
				UTLPatternGroup& pg_ptr,
				unsigned32* aliasToTS,
				unsigned32* SourceSyncModes,
				unsigned32* XORModes,
				EVP_ExecutionMode exec_mode,
				int segment_id,
				const char * = __FILE__,
				unsigned32  = __LINE__);

void
load_ws_dpm_hfm_pattern_block(int pid,
			      int phys_addr,
			      int vec_offset,
			      int num_pins,
			      int num_vecs,
			      UTLPatternLV& patlv,
			      VirtVPtrArray& levels_vda,
			      UTLPatternGroup& pg_ptr,
			      int* pin_list,
			      unsigned32* aliasToTS,
			      unsigned32* SourceSyncModes,
			      unsigned32* XORModes,
			      EVP_ExecutionMode exec_mode,
			      int segment_id,
			      const char * = __FILE__,
			      unsigned32  = __LINE__);

void
load_dpm_hfm_pin_from_flex(int pid,
			   int phys_addr,
			   int vec_offset,
			   int num_pins,
			   int num_vecs,
			   int addr_index,
			   EVf_FlexVToc* vtoc,
			   UTLPatternLV& patlv,
			   UTLPatternGroup& pg_ptr,
			   int block_index,
			   int* pin_list,
			   int pin,
			   unsigned32* aliasToTS,
			   unsigned32* SourceSyncModes,
			   unsigned32* XORModes,
			   EVP_ExecutionMode exec_mode,  
			   int segment_id,
			   const char * = __FILE__,
			   unsigned32  = __LINE__);

#endif
