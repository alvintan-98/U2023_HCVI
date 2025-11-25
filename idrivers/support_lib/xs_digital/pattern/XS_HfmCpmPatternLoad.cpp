#if 0

//
// Copyright (C) LTX-Credence 2010
//               ALL RIGHTS RESERVED
//
// Module: XS_HfmCpmPatternLoad.cpp
// Created: Oct 28, 2010
// Description:
//

#include "tester_config.h"
#include "FX1_stage_dependencies.h"

#include <XS_HfmCpmPatternLoad.h>
#include <XS_TimesetLookup.h>
#include "XS_ResourceAllocator.h"
// #include <XS_GenericToSplit.h>
#include <EV_FlexFile.h>

// UPDATE UOX/UOX currently using enVision pattern load include files
// need to change to get typedefs from new file or re-write pattern loading.
#include <tpa_context.h>
#include <HWT_Primitives.hxx>
#include <tpa_bus.h>
#include <RunTimeData.hxx>
#include <tpa_stage3.h>

#define EVP_MaxCellId 4096



static unsigned int EVe_RMW_Masks_250[] = {
	0x00000000,
	0xC7000000,
	0xFF000000,
	0xFFC70000,
	0xFFFF0000,
	0xFFFFC700,
	0xFFFFFF00,
	0xFFFFFFC7
};

static unsigned int EVe_RMW_Masks_VX4[] = {
	0x00000000,
	0xFF000000,
	0xFFFF0000,
	0xFFFFFF00,
};


XS_HfmCpmPatternLoad::
XS_HfmCpmPatternLoad(boolean super,
		     int pid,
		     int physical_addr,
		     int vec_offset,
		     int num_pins,
		     int num_vecs,
		     EVP_ExecutionMode exec_mode,
		     int segment_id):
  UseSuper(super),
  Pid(pid),
  MemAddr(physical_addr),
  Offset(vec_offset),
  NumPins(num_pins),
  NumVecs(num_vecs),
  ExecMode(exec_mode),
  SegmentId (segment_id),
  VerifyStatus(0),
  abort_load(FALSE),
  tpa_abort(FALSE)
 
{

  int start_addr = MemAddr + vec_offset;
  
  // VX6 hardware uses vector data at 4 vectors per word in X2 mode
  NumVecsPerWd = 4;
  
  StartAddrMod = start_addr % 4; // set the load start address modulo 4 offset
  EndAddrMod = (start_addr + NumVecs) % 4;  // set the end load address modulo 4 offset
  
  int bytes_per_pin_offset = NumVecs + StartAddrMod;   // vector byte count + start addr offset
  NumVecWds = bytes_per_pin_offset / NumVecsPerWd;
  if (bytes_per_pin_offset % 4 != 0) NumVecWds += 1;  // if vectors exist in last word add it on
  
  // Establish the first and last vector word masks for read-modify-write operations
  // These will be the same for all pins in the pattern block
  
  VecDataMask1 = EVe_RMW_Masks_VX4[StartAddrMod & 0x3];
  VecDataMask2 = ~EVe_RMW_Masks_VX4[EndAddrMod & 0x3];
  VerifyAction = evH_PatVerifyAction;
} 


XS_HfmCpmPatternLoad::
~XS_HfmCpmPatternLoad()
{
}


void  XS_HfmCpmPatternLoad::
LoadFlex_HFM(int addr_index, EVf_FlexVToc* vtoc, UTLPatternLV& patlv, UTLPatternGroup& pg_ptr, int *pin_list, unsigned32* aliasToTS, unsigned32* source_sync_modes, unsigned32* xor_modes)
{
  // For each pin an aliasToTS map needs to be downloaded. Along with the map, 
  // an array that holds the decompressed data(index into the lookup table) 
  // is also downloaded per pin.  The lookup table is generated in the tpa 
  // using the aliasToTS map.
  

  // Get the Toc which contains the Vector data sections, TRUE -> block is
  // the index of the address not, not the actual address.
  EVf_FlexToc* pin_toc = vtoc->RetrieveSubToc(addr_index, TRUE);
  if (pin_toc == NULL)
    {
      // abort the pattern load the epf file is corrupt.
      abort_load = TRUE;
      patlv.DisplayCorruptFileError();
      return;
    }
  
  // get these values only once from the TC-TPA FIFO (too costly in time otherwise)
  int total_pin_count = NumPins; 
  int total_vector_count = NumVecs;
  int total_word_count = NumVecWds;
  
  // epf files have one pin per section
  int num_pin_blocks = total_pin_count; 
  int max_pins_per_block =  1;
  
  
  // Send initialization data down to the TPA
  int init_word = 0;
  
  // Send down if this is the first block of the pattern.
  // BIT_0: 1st block of pattern.  1 = 1st block. 0 = other blocks of same pattern
  // BIT_1: Incrmental change.  1 = Incrmental change. 0 = normal load.
  // BIT_2: TRUE if Ev_exec is getting channel pair data.
  if (Offset == 0) {
    init_word |= BIT_0;
    
    // Send down Init data on First Block of Pattern
    // send down SourceSyncModes .
    int source_sync_size = (NumPins + 31) >> 5;
    SourceSyncModes[0] = NumPins;  // push down num_pins so incrementals work.
    memcpy ((int16 *)(&SourceSyncModes[1]), source_sync_modes, source_sync_size * sizeof (int));
    SourceSyncModesSize = init_word;
    
    //send down XORModes
    int xor_size = (NumPins + 31) >> 5;
    XORModes[0] = NumPins;  // push down num_pins so incrementals work.
    memcpy ((int16 *)(&XORModes[1]), xor_modes, xor_size * sizeof (int));  
    // Done sending Initialization data
  } // done with First Block Data
  else {  // Not the first block of data
    SourceSyncModesSize = init_word;
  }
  
  
  // Read the pin block data, a pin block contains up to WS_LEVELS_PINS_PER_BLOCK pins of data each
  // of which have NumVecs vectors of data.
  for (int pin_index = 0; pin_index < num_pin_blocks; pin_index++) 
    {
      
      EVf_Section* header = pin_toc->ReadPinDataHeader(pin_index, EVf_ltxzipCompressed);
      if (header == NULL)
	{
	  // abort the pattern load the epf file is corrupt.
	  abort_load = TRUE;
	  patlv.DisplayCorruptFileError();
	  return;
	}

      int word_size = sizeof (int);  // number of bytes per word to send to the tpa.
      
      int vector_data_size = 0;   // size of vector data for a pin (in bytes)
      vector_data_size = header->GetValue2();
      
      // start sending data to the tpa
      AliasToTSMap = aliasToTS[pin_index];	  
      DataBufferSize = vector_data_size;
	  
      // read pin section vector data (16 bit local cell ID per vector)
      tr_assert (vector_data_size <= CPM_HFM_DATA_BUFFER_SIZE);
      int bytes_read = header->FLreadInt16Array_Native((int16 *)&DataBuffer, vector_data_size);
      if (bytes_read == -1 || bytes_read != vector_data_size * sizeof(int16))
	{
	  // abort the pattern load the epf file is corrupt.
	  patlv.DisplayCorruptFileError();
	  abort_load = TRUE;
	  return;
	}

	  
      WritePinVectorData(pin_index);
      header->FLFinshSectionRead();
      delete header;

    }

  if (VerifyAction !=  EVr_PT_NO_VERIFICATION) {
    // process any errors
    if (DataError) DisplayPattError();
    if(VerifyStatus == TRUE)
      evH_PatVerifyStatus = VerifyStatus;
  }
}  


//-----------------------------------------------------------------------------------------
// Load a pattern block from the works space to the tester.
//-----------------------------------------------------------------------------------------
void  XS_HfmCpmPatternLoad::
LoadWS_HFM(VirtVPtrArray& vec_data, UTLPatternLV& patlv, UTLPatternGroup& pg_ptr, int *pin_list, unsigned32* aliasToTS, unsigned32* source_sync_modes, unsigned32* xor_modes)
{
  // For each pin an aliasToTS map needs to be downloaded. Along with the map, 
  // an array that holds the decompressed data(index into the lookup table) 
  // is also downloaded per pin.  The lookup table is generated in the tpa 
  // using the aliasToTS map.
  
  // get these values only once from the TC-TPA FIFO (too costly in time otherwise)
  int total_pin_count = NumPins; 
  int total_vector_count = NumVecs;
  int total_word_count = NumVecWds;
  
  int start_index = StartAddrMod;  // proper first vector output position index based on memory start address
  int end_index = EndAddrMod;      // number of unused vectors in last 32 bit output word
  
  // The pin_list that is passed down is the list of pins that are being reloaded.
  // Also need the list of pins in the pattern.
  int total_pins_size = 0;
  int total_pins = 0;
  int *total_pin_list = patlv.GetPatternPins(total_pins_size, total_pins);

  
  // Send initialization data down to the TPA
  int init_word = 0;
  
  // Send down if this is the first block of the pattern.
  // BIT_0: 1st block of pattern.  1 = 1st block. 0 = other blocks of same pattern
  // BIT_1: Incrmental change.  1 = Incrmental change. 0 = normal load.
  // BIT_2: TRUE if Ev_exec is getting channel pair data.
  // always send this is first blocks so it won't use the cache lookup table.
  init_word |= (BIT_0 | BIT_1 | BIT_2);
  
  // Send down Init data on First Block of Pattern
  
  // send down SourceSyncModes.
  // Send down the channel pair buffer
  ev_LoadPinPairBits (total_pin_list, total_pins_size, PinPairs, CPM_HFM_DATA_BUFFER_SIZE, ExecMode);
  SourceSyncModesSize = init_word;
	  
  // Send down the SourceSync mode buffer
  ev_LoadSourceSyncPairBits (total_pin_list, total_pins_size, source_sync_modes, SourceSyncModes, CPM_HFM_DATA_BUFFER_SIZE, ExecMode);

  // Send down the XORModes
  ev_LoadXORPairBits (total_pin_list, total_pins_size, xor_modes, XORModes, CPM_HFM_DATA_BUFFER_SIZE, ExecMode);


  // Done sending Initialization data
  
  for (int pin_index = 0; pin_index < total_pin_count; pin_index++) {

    int pin_pgid = pin_list[pin_index];
    int16 *pin_data = (int16 *)vec_data[pin_pgid].dref();

    AliasToTSMap = aliasToTS[pin_index];	  
    DataBufferSize = total_vector_count;
    
    // Get the pin pattern data
    tr_assert (total_vector_count <= CPM_HFM_DATA_BUFFER_SIZE);
    memcpy ((void *)&DataBuffer[0], pin_data, total_vector_count * sizeof (int16));

    WritePinVectorData(pin_index);
  }

  if (VerifyAction !=  EVr_PT_NO_VERIFICATION) {
    // process any errors
    if (DataError) DisplayPattError();
    if(VerifyStatus == TRUE)
      evH_PatVerifyStatus = VerifyStatus;
  }
}  


void  XS_HfmCpmPatternLoad::
ReloadFlexPin_HFM(int addr_index, EVf_FlexVToc *vtoc,  UTLPatternLV& patlv, UTLPatternGroup& pg_ptr,
		  int pin_index, int* pin_list, int pin, unsigned32* aliasToTS, unsigned32* source_sync_modes, unsigned32* xor_modes)
{
  // For each pin an aliasToTS map needs to be downloaded. Along with the map, 
  // an array that holds the decompressed data(index into the lookup table) 
  // is also downloaded per pin.  The lookup table is generated in the tpa 
  // using the aliasToTS map.

  // Get the Toc which contains the Vector data sections, TRUE -> block is
  // the index of the address not the actual address.
  EVf_FlexToc* pin_toc = vtoc->RetrieveSubToc(addr_index, TRUE);
  if (pin_toc == NULL)
    {
      // abort the pattern load the epf file is corrupt.
      abort_load = TRUE;
      patlv.DisplayCorruptFileError();
      return;
    }

  // get these values only once from the TC-TPA FIFO (too costly in time otherwise)
  int total_pin_count = NumPins; 
  int total_vector_count = NumVecs;
  int total_word_count = NumVecWds;
  //  int vecs_per_wd = NumVecsPerWd;

  int16 *pin_vec_buf = new int16[total_vector_count * sizeof(int16)];  // allocate a buffer for one pin's vector data
  int16 *pin_vec_ptr = pin_vec_buf;

  int start_index = StartAddrMod;  // proper first vector output position index based on memory start address
  int end_index = EndAddrMod;      // number of unused vectors in last 32 bit output word
  
  
  // read the header for the block of pins containing the target pin
  EVf_Section* header = pin_toc->ReadSectionHeader(pin_toc->GetSectionID (pin_index), pin_index, EVf_ltxzipCompressed);
  if (header == NULL)
    {
      // abort the pattern load the epf file is corrupt.
      abort_load = TRUE;
      patlv.DisplayCorruptFileError();
      return;
    }
  
  int vector_data_size = 0;   // size of vector data for a pin (in bytes)
  vector_data_size = header->GetValue2();
  
  // epf files have one pin per section
  int num_pin_blocks = total_pin_count;
  int max_pins_per_block =  1;

  // The pin_list that is passed down is the list of pins that are being reloaded.
  // Also need the list of pins in the pattern.
  int total_pins_size = 0;
  int total_pins = 0;
  int *total_pin_list = patlv.GetPatternPins(total_pins_size, total_pins);
  
  
  // Send initialization data down to the TPA
  int init_word = 0;
    
  // Send down if this is the first block of the pattern.
  // BIT_0: 1st block of pattern.  1 = 1st block. 0 = other blocks of same pattern
  // BIT_1: Incrmental change.  1 = Incrmental change. 0 = normal load.
  // BIT_2: TRUE if Ev_exec is getting channel pair data.
  // always send this is first block so it won't use the cache lookup table.
  init_word |= (BIT_0 | BIT_1 | BIT_2);


  ev_LoadPinPairBits (total_pin_list, total_pins_size, PinPairs, CPM_HFM_DATA_BUFFER_SIZE, ExecMode);
  SourceSyncModesSize = init_word;
	  
  // Send down the SourceSync mode buffer
  ev_LoadSourceSyncPairBits (total_pin_list, total_pins_size, source_sync_modes, SourceSyncModes, CPM_HFM_DATA_BUFFER_SIZE, ExecMode);

  // Send down the XORModes
  ev_LoadXORPairBits (total_pin_list, total_pins_size, xor_modes, XORModes, CPM_HFM_DATA_BUFFER_SIZE, ExecMode);

  // Done sending Initialization data
  
    
  pin_vec_ptr = pin_vec_buf;  // start of pin vector data
  int vector_index = start_index;       // counter for vectors in a 32 bit word
  
  // read pin section vector data (16 bit local cell ID per vector)
  int bytes_read = header->FLreadInt16Array_Native(pin_vec_buf, vector_data_size);
  if (bytes_read == -1 || bytes_read != vector_data_size * sizeof(int16))
    {
      // abort the pattern load the epf file is corrupt.
      patlv.DisplayCorruptFileError();
      abort_load = TRUE;
      return;
    }
    
  
  AliasToTSMap = aliasToTS[pin_index];	  
  DataBufferSize = vector_data_size;
  
  // Get the pin pattern data
  tr_assert (vector_data_size <= CPM_HFM_DATA_BUFFER_SIZE);
  memcpy  ((void *)&DataBuffer, pin_vec_buf, vector_data_size * sizeof (int16));
	    
  WritePinVectorData(pin_index);
  header->FLFinshSectionRead();
  delete header;
  delete [] pin_vec_buf;

  if (VerifyAction !=  EVr_PT_NO_VERIFICATION) {
    // process any errors
    if (DataError) DisplayPattError();
    if(VerifyStatus == TRUE)
      evH_PatVerifyStatus = VerifyStatus;
  }
}		  

void  XS_HfmCpmPatternLoad::
DisplayPattError()
  
{
  // UPDATE UOX
  //    fprintf (stderr, "\nError(s) in pattern %s  (Error count is limited to %d per pattern block)\n",
  //	     ev_RunTime.GetPatternString (Pid, Offset, (int) TRUE), CPM_HFM_ERROR_BUFFER_SIZE);

    for (int count = 0; count < DataError; count++) {
        fprintf (stderr, "  Channel %d, Physical Addr %d, Actual 0x%08x, Expected 0x%08x\n",
	     ErrorData[count].channel, ErrorData[count].addr, ErrorData[count].actual, ErrorData[count].expected);
    }
}



// Create cache for s/w decompression to hold gwids
extern unsigned8 EVP_CacheLookupTable[PINS_PER_TPA][EVP_MAX_LOOKUP_TABLE_SIZE];  // Found in ev_hfm_support.cxx

// Create cache for Source Sync and HFM data.
extern unsigned32 EVP_PinPairBuff[EVP_PIN_BUFF_SIZE];  // Found in hwp.cxx
extern unsigned32 EVP_SourceSyncModeBuff[EVP_SOURCE_SYNC_BUFF_SIZE];  // Found in ev_hfm_support.cxx
extern unsigned32 EVP_XORModeBuff[EVP_XOR_BUFF_SIZE];  // Found in ev_hfm_support.cxx
extern unsigned32 EVP_SourceSyncCache[EVP_SOURCE_SYNC_MAX_PAIRS][EVP_MAX_PAT_LOAD_SIZE];  // Found in ev_hfm_support.cxx
extern unsigned32 EVP_PatSelectCache[EVP_SOURCE_SYNC_MAX_PAIRS][EVP_MAX_PAT_LOAD_SIZE];  // Found in ev_hfm_support.cxx
extern unsigned32 EVP_SourceSyncChanUsed[EVP_SOURCE_SYNC_BUFF_SIZE];  // Found in ev_hfm_support.cxx


void   XS_HfmCpmPatternLoad::
WritePinVectorData(int pin_index)
{

  //  Region_Timer rt( "EVe_HfmCPMPatternLoad::Execute", __FILE__, __LINE__, this );

  boolean store_cache_lookup = FALSE;
  boolean IsQMM = ev_IsQMMPattern (ExecMode);
  boolean IsDMM = ev_IsDMMPattern (ExecMode);
  boolean IsIncremental = FALSE;
  EVP_ExecutionMode exec_mode = ExecMode;

  struct ev_pattern_load_t *pl;  // pattern load structure to use
  reg_names dest_reg, pntr_reg;  // hardware registers for CPM
  int32 dest_addr = 0;           // hardware register address for load

  //    EV_ASSERT1 (EVr_VALID_PID (Pid), "Invalid PID (%d) input to EVe_CPMPatternLoad::Execute()", Pid);
  int phys_addr = PatternManagement::GetPidAddr (Pid);
  
  int start_addr = phys_addr + Offset;
  
  dest_reg = FACPM;
  pntr_reg = FACPMA;

  if (UseSuper)      // select the pattern load structure to use
    pl = &ev_super;
  else
    pl = &ev_sub;


  if (pin_index == 0)
    // clear global caches that need clearing per block
    memset (EVP_SourceSyncChanUsed, char (0), sizeof (EVP_SourceSyncChanUsed));
  
  // Check to see if this is the first block of the pattern or not.
  // BIT_0: 1st block of pattern.  1 = 1st block. 0 = other blocks of same pattern
  // BIT_1: Incrmental change.  1 = Incrmental change. 0 = normal load.
  // BIT_2: TRUE if Ev_exec is getting channel pair data.
  int InitData = SourceSyncModesSize;
  if ((InitData & BIT_0) == BIT_0) {
    // First block of Pattern
    store_cache_lookup = TRUE;

    // Get data out of the FIFO

    // get SourceSyncModes
    if ((InitData & BIT_2) == BIT_2) { // Ev_exec has pair data
      // Get Channel Pair data
      ev_SetupPinPairs (PinPairs, EVP_PinPairBuff, CPM_HFM_DATA_BUFFER_SIZE, EVP_PIN_BUFF_SIZE, exec_mode);
  	
      ev_SetupSourceSyncPinPairs (SourceSyncModes, EVP_SourceSyncModeBuff, CPM_HFM_DATA_BUFFER_SIZE, EVP_SOURCE_SYNC_BUFF_SIZE, exec_mode);

      // Now get XOR pins data
      ev_SetupXORPinPairs (XORModes, EVP_XORModeBuff, CPM_HFM_DATA_BUFFER_SIZE, EVP_XOR_BUFF_SIZE, exec_mode);
	
    } // Ev_exec has pair data
    else { // tpa needs to do pair data 
	int num_pins_ss = SourceSyncModes[0]; // so incrementals work.
	int source_sync_size = (num_pins_ss + 31) >> 5;
	int *source_sync_modes = new int[source_sync_size];
	memcpy (source_sync_modes, (int16 *)(&SourceSyncModes[1]), source_sync_size * sizeof (int));
    
	// For HFM go thru ev_PT_pins and SourceSyncMode and
	// expand SourceSyncMode to all channel pairs
	ev_ExpandSourceSyncMode (pl, EVP_SourceSyncModeBuff, EVP_SOURCE_SYNC_BUFF_SIZE, EVP_PinPairBuff, EVP_PIN_BUFF_SIZE, num_pins_ss, source_sync_modes, ExecMode);
    
	if (source_sync_modes != NULL) {
	    delete []source_sync_modes;
	    source_sync_modes = NULL;
	} 

	// Now expand XOR pins into XOR Channels
	int num_pins_xor = XORModes[0]; // so incrementals work.
	int xor_size = (num_pins_xor + 31) >> 5;
	int *xor_modes = new int[xor_size];
	memcpy (xor_modes, (int16 *)(&XORModes[1]), xor_size * sizeof (int));
    
	// For HFM go thru ev_PT_pins and XORMode and
	// expand XORMode to all channel pairs
	ev_ExpandXORMode (pl, EVP_XORModeBuff, EVP_XOR_BUFF_SIZE, num_pins_xor, xor_modes, ExecMode);
	
	if (xor_modes != NULL) {
	    delete []xor_modes;
	    xor_modes = NULL;
	} 
    }   
  } // Done with first block of pattern

  // Check if this is an incremental change
  if ((InitData & BIT_1) == BIT_1)
      IsIncremental = TRUE;

  
  if (VerifyAction !=  EVr_PT_NO_VERIFICATION) {  // read back previously loaded data and verify correctness
    PatternDataVerify(pin_index, pl, start_addr, dest_reg, pntr_reg);

    return;
  }

  // program 'execute' bit to 1

  evReg.Write (TTMODE, 0, TPA_AM_EXEC | TPA_A_EXEC);

  // Receive pattern data from the TC:
  // The vectors are positioned according to the start address to account for the 1, 2, 4 or 8 vectors per write to the
  // hardware memory and if the first set of vectors do not start on a modulo n address, a read/modify/write
  // operation is performed for the set. If the last set of vectors do not end on a modulo n address, a
  // read/modify/write operation is performed for the set.

  int num_pins = NumPins;
  int num_vecs = NumVecs;
  int num_vec_words = NumVecWds;
  int num_vecs_m_1 = num_vec_words - 1;

  int vecs_per_word = NumVecsPerWd;
  // Mark the OverlayIds for the current block dirty. To be cached after load under PostProcessing
  GpidObject::CacheOidForPostProcess (start_addr, num_vecs, Pid, SegmentId);

#if (defined (DEBUG_LOAD))
  TR_DEBUG2 (EV_PT_LOAD_VECTORS, BIT_1, 0, "Writing Pattern block to tester, UseSuper = %d", UseSuper);
#endif   

#if (defined (DEBUG_LOAD))
  TR_DEBUG2 (EV_PT_LOAD_VECTORS, BIT_1, 0, "Num Pins = %d, NumVecWds = %d", num_pins, num_vec_words);
  // dump number of pins and NumVecWds for this loop
  if (TR_DEBUG(EV_PT_LOAD_VECTORS, BIT_24, 0))
    {
    }
#endif   

    
  // Get the data from the fifo
  unsigned32 alias_to_ts = AliasToTSMap;
  int data_size = DataBufferSize;
  int16 *DataPtr = (int16*)DataBuffer;

  // The pattern select bits are bits 16 thru 31 of alias_to_ts.
  unsigned16 pat_select_bits = ((alias_to_ts & 0xFFFF0000) >> 16);

  // Define a pointer for the cellid to ltsa lookup table
  // allocate it on per pin basis in case it needs to change.
  unsigned8 *CellidToLtsa = NULL;
  EVP_HFM_ALIAS_TABLE_STATUS alias_status = EVP_NO_ALIAS_TABLE;
	  
  if (store_cache_lookup == TRUE) {
    
    // Create the lookup table for lcellid_to_ltsa.
    // Do this per chan because some of the keys might translate to 
    // a static lookup table in which case the table is already created.
    // Define a pointer for the cellid to ltsa lookup table
    // allocate it on per chan basis in case it needs to change.
    boolean odd_pin = FALSE; // call below needs the varaible.
    if (alias_status == EVP_NO_ALIAS_TABLE) {
      // Need to create lookup table
      if (IsQMM) {
	alias_status = ev_create_8bit_hfm_lookup_table (CellidToLtsa, alias_to_ts, exec_mode);
      }
      else {
	alias_status = ev_create_hfm_lookup_table (CellidToLtsa, alias_to_ts, odd_pin, exec_mode);
      }
    }
	       
    if (alias_status == EVP_NO_ALIAS_TABLE) {
      // could not create alias table so return with an error
      int *err_tpin_ptr = pl->sigs[pin_index].tchan;
      int err_tpin = *err_tpin_ptr;
      EVt_DPR_NAME->TpaToTc = EV_HFM_DPM_ALIAS_TABLE_ERROR;
      EVt_DPR_NAME->TpaPatPid = Pid;
      EVt_DPR_NAME->TpaPatChan = err_tpin;
      fprintf(stderr, "ERROR HfmCPMPatternLoad: NO AliasTable exec_mode=%d pin=%d t_pin=%d start_addr=%d\n", 
	      exec_mode, pin_index, err_tpin, start_addr);
      tpa_abort = TRUE;
      return;	// break from pin for loop
    }
    // cache the lookup table
    int table_size = ev_GetHfmLookupTableSize (exec_mode) * sizeof (unsigned8);
    tr_assert (table_size <= EVP_MAX_LOOKUP_TABLE_SIZE);
    memcpy (EVP_CacheLookupTable[pin_index], CellidToLtsa, table_size);
  }
  else {
    // use previously stored lookup table
    CellidToLtsa = EVP_CacheLookupTable[pin_index];
    alias_status = EVP_STATIC_ALIAS_TABLE;
  }

    // The data are now available in the FIFO, write the vector data
    // to all the channels mapped to this pin.
    int *tpin_ptr = pl->sigs[pin_index].tchan;
    int t_pin;
    int old_vec_data = 0;
    
    while (((t_pin = *tpin_ptr++) != TR_NULL_PIN) && (cxt -> IsDCRefPinUsed (t_pin) == FALSE)) {

#if (defined (DEBUG_LOAD))
      TR_DEBUG3 (EV_PT_LOAD_VECTORS, BIT_2, 0, "start_addr = %d, PinIndex = %d, Tester Pin = %d",
		 start_addr, pin, t_pin);
#endif   
      
      // if tpa error then break from loading more channels.
      // want to return from this etic without doing more loading
      if (tpa_abort == TRUE)
	break;	// break from t_pin while loop
      
      // Decide now the channel usage.  If this is a Source Sync channel 
      // Then use the Source Sync Load Method.  Else use the normal method.
      // ALL QMM patterns go the source sync method.
      // If this is XOR then use the Source Sync Load Method.
      
      boolean ss_chan = ev_IsSourceSyncChan (t_pin, EVP_SourceSyncModeBuff, EVP_SOURCE_SYNC_BUFF_SIZE);
      boolean pair_used = ev_IsPinPairUsed (t_pin, EVP_PinPairBuff, EVP_PIN_BUFF_SIZE);

      boolean xor_chan = ev_IsXORChan (t_pin, EVP_XORModeBuff, EVP_XOR_BUFF_SIZE);
      
      if ((ss_chan == FALSE) && (IsQMM == FALSE) && (xor_chan == FALSE)) { // use normal decompression
	
	tr_write_hfm_data (pntr_reg, dest_reg, t_pin, start_addr, StartAddrMod, EndAddrMod, NumVecWds, CellidToLtsa, DataPtr, VecDataMask1, VecDataMask2, pat_select_bits);
	
      } // Normal HFM Decompression
      else { // Source Sync decompression and QMM decompression
	
	if (IsIncremental == FALSE) { // Normal Load
	  
	  // Check if this channel needs to be cached until it's mate is found
	  // or if the mate is already cached or if the channel doesn't nedd a mate.
	  boolean write_now = FALSE;
	  if (pair_used == FALSE)
	    write_now = TRUE;
	  else { // check if mating pin is already used
	    int index = t_pin  >> 6; // Per pair of channels
	    int chan_used = 1 << ((t_pin >> 1) & 0x1F);
	    if ((EVP_SourceSyncChanUsed[index] & chan_used) == chan_used) {
	      // mating channel already cached
	      write_now = TRUE;
	    }
	  }
	  
	  // write the pattern data
	  if (write_now == FALSE) { // cache this channel's data
	    tr_write_cache_source_sync_data (t_pin, DataPtr, CellidToLtsa, NumVecWds, StartAddrMod, EndAddrMod, EVP_SourceSyncCache[t_pin >> 1], EVP_PatSelectCache[t_pin >> 1], pat_select_bits);
	    int index = t_pin >> 6;
	    EVP_SourceSyncChanUsed[index] |= 1 << ((t_pin >> 1) & 0x1F);
	  }
	  else { // write this channel and mating channel to hardware
	    EVP_HFM_SS_LOAD_MODE ss_mode = EVP_LOAD_QMM_NORMAL;
	    boolean ss_mode2 = ev_IsSourceSyncChan (t_pin, EVP_SourceSyncModeBuff, EVP_SOURCE_SYNC_BUFF_SIZE);
	    if (IsDMM && ss_mode2) 
	      ss_mode = EVP_LOAD_DMM_SS;
	    else  if (ss_mode2)
	      ss_mode = EVP_LOAD_QMM_SS;			
	    else if (IsQMM && xor_chan)
	      ss_mode = EVP_LOAD_XOR_QMM;
	    else if (xor_chan)
	      ss_mode = EVP_LOAD_XOR_TMM;
	    
	    tr_write_source_sync_data (pntr_reg, dest_reg, pair_used, t_pin, DataPtr, CellidToLtsa, NumVecWds, start_addr, StartAddrMod, EndAddrMod, EVP_SourceSyncCache[t_pin >> 1], EVP_PatSelectCache[t_pin >> 1], ss_mode, pat_select_bits);
	  }
	} // Normal Load
	   else { // Source Sync Channel Incremental Load
		  // For Source Sync Channel Incremental load we need to do 
		  // read-modify-write for the number of vector words for
		  // both the even and odd channel.
		  // Once the reads are done then we can add the changed data
		  // and write the data back out.
	     
		  // Don't want Normal QMM incrementals going thru special handling
	     if (IsQMM && (ss_chan == FALSE) && (xor_chan == FALSE)) { // Use QMM Normal Loading
	       
	       // Only one pin is sent down. So load the pin.
	       // Don't need to worry about mating pin for Normal QMM,
	       // Only the pin that is sent down is changed.
	       // QMM has 8-bit Lookup
	       tr_write_normal_qmm_incremental (pntr_reg, dest_reg, pair_used, t_pin, DataPtr, CellidToLtsa, NumVecWds, start_addr, StartAddrMod, EndAddrMod, pat_select_bits);
	     }
	     else { // Use SS incremental loading	
	       EVP_HFM_SS_LOAD_MODE ss_mode = EVP_LOAD_QMM_NORMAL;
	       boolean ss_mode2 = ev_IsSourceSyncChan (t_pin, EVP_SourceSyncModeBuff, EVP_SOURCE_SYNC_BUFF_SIZE);
	       if (IsDMM && ss_mode2) 
		 ss_mode = EVP_LOAD_DMM_SS;
	       else if (ss_mode2)
		 ss_mode = EVP_LOAD_QMM_SS;
	       else if (IsQMM && xor_chan)
		 ss_mode = EVP_LOAD_XOR_QMM;
	       else if (xor_chan)
		 ss_mode = EVP_LOAD_XOR_TMM;
	       
	       if (IsDMM && (ss_chan == TRUE) && (pair_used == FALSE) && (xor_chan == FALSE)) { // Use DMM Normal loading
		 // write this channel and mating channel to hardware
		 tr_write_source_sync_data (pntr_reg, dest_reg, pair_used, t_pin, DataPtr, CellidToLtsa, NumVecWds, start_addr, StartAddrMod, EndAddrMod, EVP_SourceSyncCache[t_pin >> 1], EVP_PatSelectCache[t_pin >> 1], ss_mode, pat_select_bits);
	       }
	       else {
		 tr_write_source_sync_incremental (pntr_reg, dest_reg, t_pin, start_addr, StartAddrMod, EndAddrMod, NumVecWds, CellidToLtsa, DataPtr, ss_mode, pat_select_bits);
	       }
	     }
	     
	   } // Source Sync Incremental load
	
      } // Done with Source Sync Decompression    
    }  // Done with tester channel
    
    // delete lookup tables
    if (alias_status == EVP_DYNAMIC_ALIAS_TABLE)
      delete []CellidToLtsa;

    CellidToLtsa = NULL;
    alias_status = EVP_NO_ALIAS_TABLE;
    
    // turn off 'execute' bit
    evReg.Write (TTMODE, 0, TPA_AM_EXEC);
    
    //  RTTS_TRACE0(EV_PATTERN_LOAD,"EVe_CPMPatternLoad::Execute complete");
}


// read back and verify a previously loaded pattern
void  XS_HfmCpmPatternLoad::
PatternDataVerify(int pin_index, ev_pattern_load_t *pl, int start_addr, reg_names dest_reg, reg_names pntr_reg)
{
  //    Region_Timer rt( "EVe_CPMPatternLoad::PatternDataVerify", __FILE__, __LINE__, this );

  union {           // holds 4 CPM vectors for write to TPA
    int word;
    int8 vec[4];
  } vec_word;


  int32 dest_addr = 0;           // hardware register address for load
  char p_type = PatternManagement::GetPidType (Pid);  // set pattern type for error display

  // program 'execute' bit to 1
  
  evReg.Write (TTMODE, 0, TPA_AM_EXEC | TPA_A_EXEC);
  
  // Receive pattern data from the TC:
  // The vectors are positioned according to the start address to account for the 1, 2, 4 or 8 vectors per write to the
  // hardware memory and if the first set of vectors do not start on a modulo n address, a read/modify/write
  // operation is performed for the set. If the last set of vectors do not end on a modulo n address, a
  // read/modify/write operation is performed for the set.
  
  int num_pins = NumPins;
  int num_vecs = NumVecs;
  int num_vec_words = NumVecWds;
  int num_vecs_m_1 = num_vec_words - 1;
  EVP_ExecutionMode exec_mode = ExecMode;
  
  boolean IsQMM = ev_IsQMMPattern (ExecMode);
  boolean IsDMM = ev_IsDMMPattern (ExecMode);
  const int storage_size = PINS_PER_TPA + 1; 
  int storage[storage_size];   
  
  int vecs_per_word = NumVecsPerWd;
  // Mark the OverlayIds for the current block dirty. To be cached after load under PostProcessing
  GpidObject::CacheOidForPostProcess (start_addr, num_vecs, Pid, SegmentId);

#if (defined (DEBUG_LOAD))
  TR_DEBUG2 (EV_PT_LOAD_VECTORS, BIT_1, 0, "Writing Pattern block to tester, UseSuper = %d", UseSuper);
#endif   

#if (defined (DEBUG_LOAD))
  TR_DEBUG2 (EV_PT_LOAD_VECTORS, BIT_1, 0, "Num Pins = %d, NumVecWds = %d", num_pins, num_vec_words);
  // dump number of pins and NumVecWds for this loop
  if (TR_DEBUG(EV_PT_LOAD_VECTORS, BIT_24, 0))
    {
    }
#endif   

  fprintf (stderr, "EVe_HfmCPMPatternLoad::PatternDataVerify: start addr %d\n", start_addr);

    
  // Get the data from the fifo
  unsigned32 alias_to_ts = AliasToTSMap;
  int data_size = DataBufferSize;
  int16 *DataPtr = (int16*)DataBuffer;
  
  // Define a pointer for the cellid to ltsa lookup table
  // allocate it on per pin basis in case it needs to change.
  unsigned8 *CellidToLtsa = NULL;
  EVP_HFM_ALIAS_TABLE_STATUS alias_status = EVP_NO_ALIAS_TABLE;

  boolean prev_odd_pin = FALSE;

  // The pattern select bits are bits 16 and 31 of alias_to_ts.
  unsigned16 pat_select_bits = ((alias_to_ts & 0xFFFF0000) >> 16);
	  
  // The data are now available in the FIFO, write the vector data
  // to all the channels mapped to this pin.
  int *tpin_ptr = pl->sigs[pin_index].tchan;
  int t_pin;
  int old_vec_data = 0;

  if (IsQMM) {
    // Add mating channels if they are missing from tpin_ptr.
    tpin_ptr = ev_FluffQMMPatVerifyPinPairs (tpin_ptr, storage, storage_size);
  }
	  
  while (((t_pin = *tpin_ptr++) != TR_NULL_PIN) && (cxt -> IsDCRefPinUsed (t_pin) == FALSE)) {
    
    // if tpa error then break from loading more channels.
    // want to return from this etic without doing more loading
    if (tpa_abort == TRUE)
      break;	// break from t_pin while loop.
    
    // If QMM check for the mate flag in the pin.
    boolean QmmMate = FALSE;
    if (IsQMM) {
      QmmMate = (boolean) ((t_pin & EvQMMPatVerifyMateFlag) == EvQMMPatVerifyMateFlag);
      t_pin &= 0xFFFFF; // only get the pin value and get rid of the mate bit.
    }
    
    // Determine if this is a source sync channel.
    boolean ss_chan = ev_IsSourceSyncChan (t_pin, EVP_SourceSyncModeBuff, EVP_SOURCE_SYNC_BUFF_SIZE);
    boolean xor_chan = ev_IsXORChan (t_pin, EVP_XORModeBuff, EVP_XOR_BUFF_SIZE);  // Temp until figure out how to do this.
    
#if (defined (DEBUG_LOAD))
    TR_DEBUG3 (EV_PT_LOAD_VECTORS, BIT_2, 0, "start_addr = %d, PinIndex = %d, Tester Pin = %d",
	       start_addr, pin, t_pin);
#endif   
    
    // Calculate CPM Register Address for faster access. 
    EVr_PT_CALC_ADDR (dest_addr, dest_reg, t_pin);	    
    evReg.Write (pntr_reg, t_pin, start_addr);	// setup memory pointer
    
    // Check to see if we have a lookup table that we need to delete from the previous t_pin
    // If in QMM and odd_pin is same as prev_pin then we want to keep the table
    boolean odd_pin = (boolean) (t_pin & 1);
    if ((alias_status != EVP_NO_ALIAS_TABLE) && 
	((odd_pin != prev_odd_pin) && (exec_mode == EVP_Execute_evX8))) {
      // Need to delete the table because in QMM and current pin is different than prev_pin
      if (alias_status == EVP_DYNAMIC_ALIAS_TABLE) {
	delete []CellidToLtsa;
      }
      CellidToLtsa = NULL;
      alias_status = EVP_NO_ALIAS_TABLE;
    }
    
    // Create the lookup table for lcellid_to_ltsa.
    // Do this per pin because some of the keys might translate to 
    // a static lookup table in which case the table is already created.
    // Define a pointer for the cellid to ltsa lookup table
    // allocate it on per pin basis in case it needs to change.
    
    if (alias_status == EVP_NO_ALIAS_TABLE) {
      // Need to create lookup table
      alias_status = ev_create_hfm_lookup_table (CellidToLtsa, alias_to_ts, odd_pin, exec_mode);
    }
    prev_odd_pin = odd_pin;
    
    if (alias_status == EVP_NO_ALIAS_TABLE) {
      // could not create alias table so return with an error
      EVt_DPR_NAME->TpaToTc = EV_HFM_CPM_ALIAS_TABLE_ERROR;
      EVt_DPR_NAME->TpaPatPid = Pid;
      EVt_DPR_NAME->TpaPatChan = t_pin;
      fprintf(stderr, "ERROR HfmCPMPatternLoad: NO AliasTable exec_mode=%d t_pin=%d start_addr=%d\n", 
	      exec_mode, t_pin, start_addr);
      tpa_abort = TRUE;
      break;	// break from t_pin while loop.
    }
    
    int vec_count = 0;	// number of vectors processed
    int word_count = 0;       // number of vector words written to hardware.
    int vec_byte_index = 0;
    
    
    // if more than two words of vector data, check for read/modify/write on 
    // first vector, write block of vectors, check for read/modify/write on
    // last vector.
    if (num_vec_words > 2) 
      {  
	// perform a read/modify/write for the first vector of the pattern block
	if (StartAddrMod != 0) 
	  {
	    // generate first word to load in hardware
	    vec_word.word = 0;
	    for (vec_byte_index = StartAddrMod; vec_byte_index < vecs_per_word; vec_byte_index++) {
	      // move select bits to bit6 and bit7
	      unsigned8 select_mask = DataPtr[vec_count] & 0x7;
	      unsigned8 select_bits = ((pat_select_bits >> (select_mask * 2)) & 0x3) << 6;  
	      vec_word.vec[vec_byte_index] = select_bits | CellidToLtsa[DataPtr[vec_count++]];
	    }
	    
#if (defined (DEBUG_LOAD))
	    TR_DEBUG5 (EV_PT_LOAD_VECTORS, BIT_2, 0,
		       "WRITING START BLOCK DATA PinIndex = %d, Tester Pin = %d, Vec = %d, LTSA = %8X",
		       pin, t_pin, vec_count, 
		       vec_word.word);
#endif   
	    
	    VerifyPatternData (dest_reg, t_pin, dest_addr, vec_word.word, QmmMate, IsDMM, IsQMM, ss_chan, xor_chan, VecDataMask1);
	    word_count++;
	  }
	
	
	// write all vectors expect the last vector to the hardware
	for (; word_count < num_vecs_m_1; word_count++) 
	  { 
	    // generate the vector word to write to hardware.
	    for (vec_byte_index = 0; vec_byte_index < vecs_per_word; vec_byte_index++) {
	      // move select bits to bit6 and bit7
	      unsigned8 select_mask = DataPtr[vec_count] & 0x7;
	      unsigned8 select_bits = ((pat_select_bits >> (select_mask * 2)) & 0x3) << 6;  
	      vec_word.vec[vec_byte_index] = select_bits | CellidToLtsa[DataPtr[vec_count++]];
	    }
	    
#if (defined (DEBUG_LOAD))
	    TR_DEBUG4 (EV_PT_LOAD_VECTORS, BIT_1, 0, "PinIndex = %d, Tester Pin = %d, Vec = %d, LTSA = %8X", 
		       pin, t_pin, vec_count, vec_word.word);
#endif   
	    
	    VerifyPatternData (dest_reg, t_pin, dest_addr, vec_word.word, QmmMate, IsDMM, IsQMM, ss_chan, xor_chan);
	  }
	
	// check if last word needs read-modify-write (this last word will only
	// be true if we are on the last loop also).
	if (EndAddrMod != 0)  
	  {
	    // generate the vector word to write to hardware
	    vec_word.word = 0;
	    for (vec_byte_index = 0; vec_byte_index < EndAddrMod; vec_byte_index++) {
	      // move select bits to bit6 and bit7
	      unsigned8 select_mask = DataPtr[vec_count] & 0x7;
	      unsigned8 select_bits = ((pat_select_bits >> (select_mask * 2)) & 0x3) << 6;  
	      vec_word.vec[vec_byte_index] = select_bits | CellidToLtsa[DataPtr[vec_count++]];
	    }
	    
	    
#if (defined (DEBUG_LOAD))
	    TR_DEBUG4 (EV_PT_LOAD_VECTORS, BIT_2, 0,
		       "WRITING END_BLOCK DATA, Tester Pin = %d, Vec = %d, LTSA = %8X, tpin, NumVecWds = %d",
		       t_pin, vec_count, vec_word.word | (old_vec_data & VecDataMask2));
#endif   
	    VerifyPatternData (dest_reg, t_pin, dest_addr, vec_word.word, QmmMate, IsDMM, IsQMM, ss_chan, xor_chan, VecDataMask2);
	  }
	else {
	  // generate the vector word to write to hardware
	  for (vec_byte_index = 0; vec_byte_index < vecs_per_word; vec_byte_index++) {
	    // move select bits to bit6 and bit7
	    unsigned8 select_mask = DataPtr[vec_count] & 0x7;
	    unsigned8 select_bits = ((pat_select_bits >> (select_mask * 2)) & 0x3) << 6;  
	    vec_word.vec[vec_byte_index] = select_bits | CellidToLtsa[DataPtr[vec_count++]];
	  }
	  
#if (defined (DEBUG_LOAD))
	  TR_DEBUG4 (EV_PT_LOAD_VECTORS, BIT_1, 0, "PinIndex = %d, Tester Pin = %d, Vec = %d, LTSA = %8X",
		     pin, t_pin, vec_count, vec_word.word);
#endif   
	  
	  VerifyPatternData (dest_reg, t_pin, dest_addr, vec_word.word, QmmMate, IsDMM, IsQMM, ss_chan, xor_chan);
	}
      }
    else 
      if (num_vec_words == 2) 
	{  
	  
	  // check to see if the first word needs Read/Modify/Write
	  if (StartAddrMod != 0) 
	    {
	      // generate the vector word to write to hardware
	      vec_word.word = 0;
	      for (vec_byte_index = StartAddrMod; vec_byte_index < vecs_per_word; vec_byte_index++) {
		// move select bits to bit6 and bit7
		unsigned8 select_mask = DataPtr[vec_count] & 0x7;
		unsigned8 select_bits = ((pat_select_bits >> (select_mask * 2)) & 0x3) << 6;  
		vec_word.vec[vec_byte_index] = select_bits | CellidToLtsa[DataPtr[vec_count++]];
	      }
	      
#if (defined (DEBUG_LOAD))
	      TR_DEBUG4 (EV_PT_LOAD_VECTORS, BIT_1, 0, "NumVecWords=2: PinIndex=%d, Tester Pin=%d, Word=%d, LTSA=%8X", 
			 pin, t_pin, word_count, vec_word.word);
#endif   
	      
	      VerifyPatternData (dest_reg, t_pin, dest_addr, vec_word.word, QmmMate, IsDMM, IsQMM, ss_chan, xor_chan, VecDataMask1);
	    }
	  else {
	    // generate the vector word to write to hardware
	    for (vec_byte_index = 0; vec_byte_index < vecs_per_word; vec_byte_index++) {
	      // move select bits to bit6 and bit7
	      unsigned8 select_mask = DataPtr[vec_count] & 0x7;
	      unsigned8 select_bits = ((pat_select_bits >> (select_mask * 2)) & 0x3) << 6;  
	      vec_word.vec[vec_byte_index] = select_bits | CellidToLtsa[DataPtr[vec_count++]];
	    }
	    
#if (defined (DEBUG_LOAD))
	    TR_DEBUG4 (EV_PT_LOAD_VECTORS, BIT_1, 0, "NumVecWords=2: PinIndex=%d, Tester Pin=%d, Word=%d, LTSA=%8X", 
		       pin, t_pin, word_count, vec_word.word);
#endif   
	    
	    VerifyPatternData (dest_reg, t_pin, dest_addr, vec_word.word, QmmMate, IsDMM, IsQMM, ss_chan, xor_chan);
	  }
	  
	  // check if last word needs read-modify-write
	  if (EndAddrMod != 0)
	    {
	      // generate the vector word to write to hardware
	      vec_word.word = 0;
	      for (vec_byte_index = 0; vec_byte_index < EndAddrMod; vec_byte_index++) {
		// move select bits to bit6 and bit7
		unsigned8 select_mask = DataPtr[vec_count] & 0x7;
		unsigned8 select_bits = ((pat_select_bits >> (select_mask * 2)) & 0x3) << 6;  
		vec_word.vec[vec_byte_index] = select_bits | CellidToLtsa[DataPtr[vec_count++]];	
	      }	
	      
#if (defined (DEBUG_LOAD))
	      TR_DEBUG4 (EV_PT_LOAD_VECTORS, BIT_1, 0, "NumVecWords=2: PinIndex=%d, Tester Pin=%d, Word=%d, LTSA=%8X", 
			 pin, t_pin, word_count, vec_word.word);
#endif   
	      
	      VerifyPatternData (dest_reg, t_pin, dest_addr, vec_word.word, QmmMate, IsDMM, IsQMM, ss_chan, xor_chan, VecDataMask2);
	    }
	  else { // normal full CPM vector word
	    // generate the vector word to write to hardware
	    for (vec_byte_index = 0; vec_byte_index < vecs_per_word; vec_byte_index++) {
	      // move select bits to bit6 and bit7
	      unsigned8 select_mask = DataPtr[vec_count] & 0x7;
	      unsigned8 select_bits = ((pat_select_bits >> (select_mask * 2)) & 0x3) << 6;  
	      vec_word.vec[vec_byte_index] = select_bits | CellidToLtsa[DataPtr[vec_count++]];
	    }
	    
#if (defined (DEBUG_LOAD))
	    TR_DEBUG4 (EV_PT_LOAD_VECTORS, BIT_1, 0, "NumVecWords=2: PinIndex=%d, Tester Pin=%d, Word=%d, LTSA=%8X", 
		       pin, t_pin, word_count, vec_word.word);
#endif   
	    
	    VerifyPatternData (dest_reg, t_pin, dest_addr, vec_word.word, QmmMate, IsDMM, IsQMM, ss_chan, xor_chan);
	  }
	  
	}
      else {  // single word of vector data (1 to 4 vectors)
	
	if (StartAddrMod != 0 || EndAddrMod != 0)
	  {
	    // generate the vector word to write to hardware
	    vec_word.word = 0;
	    for (vec_byte_index = StartAddrMod; vec_byte_index < EndAddrMod; vec_byte_index++) {
	      // move select bits to bit6 and bit7
	      unsigned8 select_mask = DataPtr[vec_count] & 0x7;
	      unsigned8 select_bits = ((pat_select_bits >> (select_mask * 2)) & 0x3) << 6;  
	      vec_word.vec[vec_byte_index] = select_bits | CellidToLtsa[DataPtr[vec_count++]];
	    }
	    
	    int Mask = 0;
	    if (StartAddrMod != 0)
	      Mask |= VecDataMask1;
	    
	    if (EndAddrMod != 0)
	      Mask |= VecDataMask2;
	    
#if (defined (DEBUG_LOAD))
	    TR_DEBUG4 (EV_PT_LOAD_VECTORS, BIT_1, 0, "NumVecWords=1: PinIndex=%d, Tester Pin=%d, Word=%d, LTSA=%8X", 
		       pin, t_pin, word_count, vec_word.word);
#endif   
	    
	    VerifyPatternData (dest_reg, t_pin, dest_addr, vec_word.word, QmmMate, IsDMM, IsQMM, ss_chan, xor_chan);
	  }
	else {
	  // generate the vector word to write to hardware
	  for (vec_byte_index = 0; vec_byte_index < vecs_per_word; vec_byte_index++) {
	    // move select bits to bit6 and bit7
	    unsigned8 select_mask = DataPtr[vec_count] & 0x7;
	    unsigned8 select_bits = ((pat_select_bits >> (select_mask * 2)) & 0x3) << 6;  
	    vec_word.vec[vec_byte_index] = select_bits | CellidToLtsa[DataPtr[vec_count++]];
	  }
	  
#if (defined (DEBUG_LOAD))
	  TR_DEBUG4 (EV_PT_LOAD_VECTORS, BIT_1, 0, "NumVecWords=1: PinIndex=%d, Tester Pin=%d, Word=%d, LTSA=%8X", 
		     pin, t_pin, word_count, vec_word.word);
#endif   
	  
	  VerifyPatternData (dest_reg, t_pin, dest_addr, vec_word.word, QmmMate, IsDMM, IsQMM, ss_chan, xor_chan);
	}
      }
  }
  // delete lookup tables
  if (alias_status == EVP_DYNAMIC_ALIAS_TABLE)
    delete []CellidToLtsa;
  
  CellidToLtsa = NULL;
  alias_status = EVP_NO_ALIAS_TABLE;
  
    
  // turn off 'execute' bit
  evReg.Write (TTMODE, 0, TPA_AM_EXEC);
  
  RTTS_TRACE0(EV_PATTERN_LOAD,"EVe_CPMPatternLoad::PatternDataVerify complete");
}  

extern unsigned8 EVP_REVXORLU[];  // defined in ev_hfm_support.cxx

void XS_HfmCpmPatternLoad::
VerifyPatternData (reg_names data_reg, int t_pin, unsigned32 data_addr, unsigned32 expected_data, boolean QmmMate, boolean IsDMM, boolean IsQMM, boolean ss_chan, boolean xor_chan, unsigned32 mask)
  
{
  reg_names pntr_reg = _CPMPTR4;

  // If ss_chan is TRUE then need to check both odd and even channel
  // to verify data in memory is correct (2 times per data, once per channel).
  
  // If ss_chan is FALSE and this is a QMM pattern then if pair_used is FALSE, need
  // to compare the mating channel as well.
  
  boolean check_mating_pin = FALSE;
  unsigned32 orig_exec_mode = 0;
  unsigned32 QmmMask = 0xFFFFFFFF; // only want bit 4 and 5 of QMM mating pin.
  unsigned32  ModeMask = 0xFFFFFFFF;
  unsigned32 ModeMateMask = 0xFFFFFFFF;
  unsigned32 expected = 0;
  unsigned32 actual  = 0;
  
  if (xor_chan == FALSE) {
    if (ss_chan == TRUE) {
      // if t_pin is even pin then want to compare TG1 TG3
      // if t_pin is odd pin the want to compare TG2 TG4
      // If QmmMate is set and this is the even pin then look at bit5,4,2,0.
      // If QmmMate is set and this is the odd pin then look at bit2,0.
      // Because QMM is fluffed to always have mates then only need to check mating pin for DMM.
      if (IsQMM) {
	ModeMask = ((t_pin & 0x1) == 0) ? ((QmmMate == TRUE) ? 0xF5F5F5F5 : 0xCACACACA) : ((QmmMate == TRUE) ? 0xC5C5C5C5 : 0xFAFAFAFA);
      }
      if (IsDMM) {
	ModeMask = ((t_pin & 0x1) == 0) ? 0xE4E4E4E4 : 0xE4E4E4E4;
	ModeMateMask = ((t_pin & 0x1) == 0) ? 0xDBDBDBDB : 0xDBDBDBDB;	    
	
	// Turn OFF EXEC so we can check mating pin as well
	check_mating_pin = TRUE;
	orig_exec_mode = evReg.Read(TTMODE, 0) & TPA_A_EXEC;
	evReg.Write (TTMODE, 0, TPA_AM_EXEC);  // turn off EXEC
      }
    }   
    else { // not a source sync channel
      if (QmmMate == TRUE)
	QmmMask = 0x30303030;  // only want bit 4 and 5 of QMM mating pin.
    }
    
    expected = (expected_data & (~mask) & QmmMask & ModeMask);
    actual = (EVr_PT_READ(data_reg, t_pin, data_addr) & (~mask) & QmmMask & ModeMask);
  }
  else { // xor channel
    if (QmmMate == FALSE) { // Don't check the fluff channels for XOR (both channels are used).
      
      // need to read both even and odd channel and do reverse xor lookup on the data.
      // substitue the data for the for actual.
      
      // turn EXEC OFF
      unsigned32 orig3_exec_mode = evReg.Read(TTMODE, 0) & TPA_A_EXEC;
      evReg.Write (TTMODE, 0, TPA_AM_EXEC);
      
      int even_chan = t_pin & (~0x1);
      int odd_chan = t_pin | 0x1;
      unsigned32 even_data = (EVr_PT_READ(data_reg, even_chan, data_addr) & (~mask));
      // turn on EXEC and then read odd pin so pointer increments after read
      evReg.Write (TTMODE, 0, TPA_AM_EXEC | orig3_exec_mode);
      unsigned32 odd_data = (EVr_PT_READ(data_reg, odd_chan, data_addr) & (~mask));
      unsigned32 rev_xor_even_data = 0;
      unsigned32 rev_xor_odd_data = 0;
      int NUM_VECS = 4;  // 4 vectors in 32 bit word.
      
      if (IsQMM == TRUE) { // QMM xor chan
	for (int jj = 0; jj < NUM_VECS; jj++) {
	  unsigned8 orig_vec = ((((even_data & (0xF << (jj * 8))) >> (jj * 8)) << 4) | ((odd_data & (0xF << (jj * 8))) >> (jj * 8)));
	  unsigned8 rev_xor_vec = EVP_REVXORLU[orig_vec];
	  
	  // Put the bits back into rev_xor_data.
	  // Don't care about source select bits here.  They're still in even_data and odd_data..
	  // bit3 thru bit0 come from rev_xor_vec.
	  rev_xor_even_data |= (((rev_xor_vec & 0xF0) >> 4) << (jj * 8));
	  rev_xor_odd_data |= ((rev_xor_vec & 0x0F) << (jj * 8));
	}
	
	// Now switch in the new data in place of the data that was read out of memory.
	if (t_pin == even_chan) 
	  actual |= (((even_data & 0xF0F0F0F0) | (rev_xor_even_data & 0x0F0F0F0F)) & ~mask);
	else
	  actual |= (((odd_data & 0xF0F0F0F0) | (rev_xor_odd_data & 0x0F0F0F0F)) & ~mask);			   
      }
      else { // TMM xor chan
	for (int jj = 0; jj < NUM_VECS; jj++) {
	  unsigned8 orig_vec = ((((even_data & (0x7 << (jj * 8))) >> (jj * 8)) << 4) | ((odd_data & (0x7 << (jj * 8))) >> (jj * 8)));
	  unsigned8 rev_xor_vec = EVP_REVXORLU[orig_vec];
	  
	  // Put the bits back into rev_xor_data.
	  // Don't care about source select bits  or the I/O bits here.  
	  // They're still in even_data and odd_data..
	  // bit2 thru bit0 come from rev_xor_vec.
	  rev_xor_even_data |= (((rev_xor_vec & 0x70) >> 4) << (jj * 8));
	  rev_xor_odd_data |= ((rev_xor_vec & 0x07) << (jj * 8));
	}
	// Now switch in the new data in place of the data that was read out of memory.
	if (t_pin == even_chan) 
	  actual |= (((even_data & 0xF8F8F8F8) | (rev_xor_even_data & 0x07070707)) & ~mask);
	else
	  actual |= (((odd_data & 0xF8F8F8F8) | (rev_xor_odd_data & 0x07070707)) & ~mask);			   
      }
      
      expected =  (expected_data & (~mask));
    }
  }
  
  if(actual != expected) { // error occured so report it
    if(VerifyAction == EVr_PT_VERIFY_PRINT_FAILS){
      
      // turn off EXEC
      unsigned32 orig2_exec_mode = evReg.Read(TTMODE, 0) & TPA_A_EXEC;
      evReg.Write (TTMODE, 0, TPA_AM_EXEC);
      if (DataError < CPM_HFM_ERROR_BUFFER_SIZE) {     // limit number of errors to the error data buffer size
	ErrorData[DataError].channel = t_pin;
	int subtract_addr = (orig2_exec_mode) ? 4 : 0;
	ErrorData[DataError].addr = (evReg.Read(pntr_reg, t_pin) - subtract_addr) & 0xFFFFFC; // read back memory pointer to get the data address
	ErrorData[DataError].actual = actual;
	ErrorData[DataError].expected = expected;
	DataError++;
      }
      // turn on EXEC
      evReg.Write (TTMODE, 0, TPA_AM_EXEC | orig2_exec_mode);
    }
    VerifyStatus = TRUE;
  }
  
  if (check_mating_pin == TRUE) {
    // Restore EXEC MODE
    evReg.Write (TTMODE, 0, TPA_AM_EXEC | orig_exec_mode);
    
    int mate_pin = ((t_pin & 0x1) == 0) ? t_pin + 1 : t_pin - 1;
    expected = (expected_data & (~mask) & QmmMask & ModeMateMask);
    actual = (evReg.Read(data_reg, mate_pin) & (~mask) & QmmMask & ModeMateMask);
    
    if(actual != expected) { // error occured so report it
      if(VerifyAction == EVr_PT_VERIFY_PRINT_FAILS){
	
	// turn off EXEC
	unsigned32 orig2_exec_mode = evReg.Read(TTMODE, 0) & TPA_A_EXEC;
	evReg.Write (TTMODE, 0, TPA_AM_EXEC);
	if (DataError < CPM_HFM_ERROR_BUFFER_SIZE) {     // limit number of errors to the error data buffer size
	  ErrorData[DataError].channel = mate_pin;
	  int subtract_addr = (orig2_exec_mode) ? 4 : 0;
	  ErrorData[DataError].addr = (evReg.Read(pntr_reg, mate_pin) - subtract_addr) & 0xFFFFFC; // read back memory pointer to get the data address
	  ErrorData[DataError].actual = actual;
	  ErrorData[DataError].expected = expected;
	  DataError++;
	}
	// turn on EXEC
	evReg.Write (TTMODE, 0, TPA_AM_EXEC | orig2_exec_mode);
      }
      VerifyStatus = TRUE;
    }
  }
  //Remove compiler warning
  data_addr = data_addr;
}


void load_flex_cpm_hfm_pattern_block(int pid,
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
				     const char*,
				     unsigned32)
{
  XS_HfmCpmPatternLoad pattern_load = XS_HfmCpmPatternLoad(true, pid, phys_addr, vec_offset, num_pins, num_vecs, exec_mode, segment_id);
  pattern_load.LoadFlex_HFM(addr_index, vtoc, patlv, pg_ptr, pin_list, aliasToTS, SourceSyncModes, XORModes);  // process and send the pattern data

}

void load_ws_cpm_hfm_pattern_block(int pid,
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
				   const char*,
				   unsigned32)
{
  boolean complete_load = (num_pins > 1) ? true : false;
  XS_HfmCpmPatternLoad pattern_load = XS_HfmCpmPatternLoad(complete_load, pid, phys_addr, vec_offset, num_pins, num_vecs, exec_mode, segment_id);
  pattern_load.LoadWS_HFM(levels_vda, patlv, pg_ptr, pin_list, aliasToTS, SourceSyncModes, XORModes);  // process and send the pattern data
}

void load_cpm_hfm_pin_from_flex(int pid,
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
				const char*,
				unsigned32)
{
  XS_HfmCpmPatternLoad pattern_load = XS_HfmCpmPatternLoad(true, pid, phys_addr, vec_offset, num_pins, num_vecs, exec_mode, segment_id);
  pattern_load.ReloadFlexPin_HFM(addr_index, vtoc, patlv, pg_ptr, block_index, pin_list, pin, aliasToTS, SourceSyncModes, XORModes);
}
#endif












