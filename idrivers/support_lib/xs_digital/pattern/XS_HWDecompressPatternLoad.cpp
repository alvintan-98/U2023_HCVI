//
// Copyright (C) LTX-Credence 2010
//               ALL RIGHTS RESERVED
//
// Created: Oct 28, 2010
// Description:
//
#include <XS_HWDecompressPatternLoad.h>
#include "vector"
#include "map"
#include "set"
#include "XS_Pattern.h"
#include <tpa_context.h>
#include <algorithm>

    //---------------------------------------------------------------------
    // Used for SVM pattern load
    //---------------------------------------------------------------------

XS_HWDecompressPatternLoad::
XS_HWDecompressPatternLoad(bool super,
			   int pid,
			   int physical_addr,
			   int vec_offset,
                           std::vector<int> pinlist_arg,
                           std::vector<int> signalHeaderPinlist_arg,
			   int num_vecs,
			   UTLPatternNamespaceSupport& pg_ptr,
			   int segment_id,
			   const char* file,
			   unsigned32 line ) : 
   UseSuper(super),
   Pid(pid),
   MemAddr(physical_addr),
   Offset(vec_offset),
   NumVecs(num_vecs),
   abort_load(FALSE),
   tpa_abort(FALSE),
   SegmentId(segment_id),
   pinlist(pinlist_arg),
   signalHeaderPinlist(signalHeaderPinlist_arg),
   evh_NumNormDecomp(0),
   write_decomp_addr_reg(true)
{ 
  m_debugPrint = (getenv("XS_PAT_LOAD_DEBUG") != NULL);
  ExecMode = EVP_ExecuteNormal;
  
  // Setup the transfer to the TPA:
  //    The data to transfer are grouped by pin with each pin group containing an int number of words
  //    of vector data (at 4 vectors per word) shifted into position according to the memory start
  //    address and pattern offset. First and last words of vector data are padded with zero vector data.
  
  int start_addr = MemAddr + Offset;
  
  //  VX6 esters use vector data at 4 vectors per word in normal mode
  
  StartAddrMod = start_addr % 4; // set the load start address modulo 4 offset
  EndAddrMod = (start_addr + NumVecs) % 4;  // set the end load address modulo 4 offset
  
  int bytes_per_pin_offset = NumVecs + StartAddrMod;   // vector byte count + start addr offset
  NumVecWds = bytes_per_pin_offset / sizeof(int);
  if (bytes_per_pin_offset % 4 != 0) NumVecWds += 1;  // if vectors exist in last word add it on
  
  SourceSyncHwDecompression = FALSE;
  GetLastPinIndex(pg_ptr);
}

XS_HWDecompressPatternLoad::
~XS_HWDecompressPatternLoad()
  
{
}

void XS_HWDecompressPatternLoad::
GetLastPinIndex(UTLPatternNamespaceSupport& pg_ptr)
{
    // get the last valid pin index
    LastPinIndex = -1;
    XS_TimeSetLookup *timeset_lookup = XS_TSLookupManager::Instance()->GetTimeSetLookup(pg_ptr.GetID());


    for (vector<int>::iterator pinlistIter = pinlist.begin(); pinlistIter != pinlist.end(); pinlistIter++)
    {
        if (timeset_lookup -> IsValid(*pinlistIter) == false)
            continue;  // this pin is not available on the tester, move to the next pin
        LastPinIndex = pinlistIter - pinlist.begin();
    }
}

//-------------------------------------------------------------------------------------
// This etic only loads patterns from the .epf file.
// To load from workspace use EVe_DPM_PatternLoad etic.
//-------------------------------------------------------------------------------------
void  XS_HWDecompressPatternLoad::
LoadCompressedEpf(int block, UTLInstrPatVarSupport& patlv, UTLPatternNamespaceSupport& pg_ptr, boolean doHWInit)
{
  // This function is only called in hardware mode and only if
  // the 4x pattern speedup hardware is present.
  
  // For each pin a CellId to TS lookup table needs to be downloaded.
  // Along with the lookup table, an array that holds the compressed data
  // (index into the lookup table) is also downloaded per pin.
  
  
  union {           // holds 4 vectors for write to TPA
    int word;
    int8 vec[4];
  } vec_word;
  
  static uint32_t evc_VecMask[] = {	0xFFFFFFFF, 0x000000FF, 0x0000FFFF, 0x00FFFFFF };

  
  bool force_seek =true;;
  UTLSrcPatVarSupport src_patlv = patlv.GetSourcePatLV();

  // Read the pin block data, a pin block contains up to WS_LEVELS_PINS_PER_BLOCK pins of data each
  // of which have NumVecs vectors of data.

  int prev_pin_index = -1;
  
  for (vector<int>::iterator pinlistIter = pinlist.begin(); pinlistIter != pinlist.end(); pinlistIter++)
    {

	// epf files have one pin per section
	int word_size = sizeof(int); // number of bytes per word to send to tpa
	
	// get the pin_pgid 
	int pin_pgid = *pinlistIter;
        vector<int>::iterator signalHeaderPinlistIter = std::find (signalHeaderPinlist.begin(), signalHeaderPinlist.end(), pin_pgid);

        if (signalHeaderPinlistIter == signalHeaderPinlist.end())
            continue; // should not happen

        // pin_index is the offset into the signal header pin list of this pin's pgid
        int sh_pin_index = signalHeaderPinlistIter - signalHeaderPinlist.begin();
        int pin_index = pinlistIter - pinlist.begin();
      
        bool isFirstPin = (pinlistIter == pinlist.begin());
	// Use the first pin_block to do things for the beginning of the pattern
	// or beginning of the block.
	if(isFirstPin) {
	    // Send a SVM event
	    int event_data = EV_DPM_SVM_MODE;
	    if ((Offset == 0) || doHWInit) // start of new pattern
		event_data |= EV_DPM_START_PATTERN;
	    else
		event_data |= EV_DPM_START_BLOCK;
	    EventData = event_data;
        }
      
      
	XS_TimeSetLookup* timeset_lookup = XS_TSLookupManager::Instance()->GetTimeSetLookup(pg_ptr.GetID());
        if ((timeset_lookup == NULL) || (timeset_lookup -> IsValid(pin_pgid) == false))
            {
		force_seek = TRUE;
		continue;  // this pin is not available on the tester, move to the next pin
	    }
      
      
	// If this is the first block of the pattern to be loaded from the file then download the lookup table
	// The first block of pattern is when Offset equals 0.  (Other blocks may have been loaded from workspace
	// prior to this block load.
	if((Offset == 0) || doHWInit) {

	    int num_lcells = 0;
	    std::vector<int> LtoGCellids = src_patlv.GetLCellIdToCellIdLookup(pin_pgid);
	    num_lcells = LtoGCellids.size();
	    int* lcell_to_cell = LtoGCellids.data();
	    
	    // calcualte the number of words needed.
	    int num_lcell_words = ((num_lcells / word_size) + (num_lcells % word_size ? 1: 0));
	
	    // send the number of words for the lookup table first
	    // send the word as bits 2 thru bits 31 as being the number of words.
	    // bit 0 and bit 1 is used for the MOD 4 count.
	    unsigned32 lookup_length_word = ((num_lcell_words << 2) | ((num_lcells % word_size) & 0x3));
	    LookupBufferSize = lookup_length_word;
	    
	    
	    // generate and store lookup data for each pec mode (4ch & 8ch) for this pin. Creaet data
	    // needed to write the lookup array (4 lookups per word), and a lookup per pec mode.
	    for (int imode = 0; imode < EV_PIN_PEC_MODE_MAX; imode++) {
                const XS_PinLUData &lookup_data = timeset_lookup -> GetLTSAddress(pin_pgid, EV_PIN_PEC_MODE_DATA(imode));
                if (lookup_data.LU.empty())
                    continue;
                int num_lts = lookup_data.LU.size();
		// get pointer for cell ID to LTSA array
                const unsigned8 *lts_addr_array = &lookup_data.LU[0];

		int vec_byte_index = 0;    // counter for vectors in a 32 bit word
		int local_lookup_index = 0;
		
		// check if lcell_to_cell is NULL to determine how many Lookup words are needed
		if(lcell_to_cell != NULL) {
		    for (int lcellid = 0; lcellid < num_lcells; lcellid++) {
			vec_word.vec[vec_byte_index++] = lts_addr_array[lcell_to_cell[lcellid]];
			
			if(vec_byte_index == word_size) {
			    vec_byte_index = 0;
			    
			    // write the cellid to ltsa lookup word to the TPA
			    LookupBuffer[imode][local_lookup_index++] = vec_word.word;
			}
		    }
		}
		else {
		    // only need to fill one LookupBuffer word
		    LookupBuffer[imode][0] = lts_addr_array[0];
		}
		
		// Now see if there's some part of the last word that needs to be written to the buffer
		if(vec_byte_index != 0) {
		    for( ; vec_byte_index < word_size; vec_byte_index++) {
			// fill the remaining part of the word with 0
			vec_word.vec[vec_byte_index] = 0;
		    }
		    LookupBuffer[imode][local_lookup_index++] = vec_word.word;
		}
		
	    } // loop on pec modes
	}
	
	// read the compressed data
	if (sh_pin_index != prev_pin_index+1)
	    force_seek = true;

	int vector_data_len = patlv.GetTSBlockData(block, XSPatWS::XS_WS_PIN_DATA+sh_pin_index, DataBuffer, DPM_COMPRESS_DATA_BUFFER_SIZE*4, true, true, force_seek);
	force_seek = FALSE;
	prev_pin_index = sh_pin_index;

	// calcualte the number of data words needed.
	int num_vec_words = ((vector_data_len / word_size) + (vector_data_len % word_size ? 1: 0));
	tr_assert (num_vec_words <= DPM_COMPRESS_DATA_BUFFER_SIZE);
	
	// zero the unused bytes in the last word of the DataBuffer
	int data_size_mod = vector_data_len % word_size;
	if (data_size_mod > 0)
	    DataBuffer[num_vec_words-1] = (DataBuffer[num_vec_words-1] & evc_VecMask[data_size_mod]);

	// send the number of words for the data buffer first
	// send the word as bits 4 thru bits 31 as being the number of words.
	// bit 0 thru bit 3 is used to send the difference between num_vec_words / 4 and vector_data_len.
	int vec_data_diff = (num_vec_words << 2) - vector_data_len;
	unsigned32 data_length_word = ((num_vec_words << 4) | (vec_data_diff & 0xF));
	//fprintf(stdout, "pin_pgid=%d, vector_data_len=%d, num_vec_words=%d\n", 
	// pin_pgid, vector_data_len, num_vec_words); //jp
	DataBufferSize = data_length_word;
	
	WritePinVectorData(pin_index, pin_pgid, timeset_lookup);	
    }
    if (m_debugPrint) {
       cout << "Load Pattern: " << patlv.GetName() <<  " Compressed Epf" << std::endl;
    }
}  


// static variables used only by the TPA
static boolean use_cache_lookup_table = FALSE;  // Flag in TPA to use lookup cache
static boolean store_cache_lookup_table = FALSE; // Flag in TPA to store lookup table in cache


/*
This function is used to send compressed data to the hardware to decompress
the data.

For each pin the following is downloaded to the hardware:
Download the Cellid to TS lookup table.
Download the start address and start vector offset.
Download the pin addresses that the decompressed data is for.
Download the compressed data.
Check status to make sure the fifo does not overflow and for error.

Eventually need to send RPT array down to hardware.
This is so DVM will work when vectors get expanded due to repeats
in DVM.  This needs to be added up above as well in
LoadCompressedEpf and LoadCompressedEpf_X2.

*******************************************************************************/

#define EVh_DVM_DIVISOR		1
#define EV_VECS_PER_WORD        4
#define EV_VECS_SHIFT           2       /* represents EV_VECS_PER_WORD of 4 */
#define EV_VECS_MASK            (EV_VECS_PER_WORD - 1)

static uint32_t evH_VecMask[] = {	0xFF000000, 0x00FF0000, 0x0000FF00, 0x000000FF };

void XS_HWDecompressPatternLoad::
WritePinVectorData(int pin_index, int pin_pgid, XS_TimeSetLookup *timeset_lookup)
{
  // The following are static because they are set once per block and this
  // method loads a single pin. They are reinitialied on the first pin of each block

  int new_start_addr_mod = 0;
  
  // The following are static because they are set once per pattern
  // and used for all blocks of the pattern.

  struct ev_pattern_load_t *pl;  // pattern load structure to use
 
  int phys_addr = MemAddr; // PatternManagement::GetPidAddr (Pid);

  unsigned32 start_addr = phys_addr + Offset;

  boolean print_norm_debug = FALSE;
  boolean print_ss_debug = FALSE;

  if (UseSuper)      // select the pattern load structure to use
    pl = &ev_super;
  else
    pl = &ev_sub;

  
  if (pin_index == 0)
    // force reloading of cpm data after decompression and cache existing data
    PatternManagement::ForceCpmReload();
  
  // program EXEC to 1
  evReg.Write(CBALL, 0, 0xC);

  // Receive compress data from the TC:
  // Write the starting vector address and the starting vector position to the hardware.
  
  int num_pins = pinlist.size();
  EVP_ExecutionMode exec_mode = ExecMode;

  if (pin_index == 0) {
    // clear global caches that need clearing per block
    
    // Check for CBIF status errors and then clear the CBIF status register.
    tpa_abort = tr_init_decompression(Pid, print_norm_debug);
  }
  if (tpa_abort == FALSE) {
      
    // Use the first pin to do things for the beginning of the pattern
    // or the beginning of the block
    if(pin_index == 0) {
      // check to see what events occured
      int event_data = EventData;
      // get the event that happened
      if((event_data & EV_DPM_SVM_MODE) == EV_DPM_SVM_MODE) {
	if((event_data & EV_DPM_START_PATTERN) == EV_DPM_START_PATTERN) {
	  // turn expansion OFF in hardware
	  
	  // write zeros for expansion
	  evReg.Write(CPMPTR, 0, 0);  // start at address 0
	  tr_block_reg_write_same_data(APGINS, 0, DPM_EXPANSION_BUFFER_SIZE, 0x0);
	  // new pattern so cache the lookup table
	  use_cache_lookup_table = FALSE;
	  store_cache_lookup_table = TRUE;
	}
	else { // new block of same pattern
	  // Set the flag to use cache data.
	  use_cache_lookup_table = TRUE;
	  store_cache_lookup_table = FALSE;
	}
      }
      if((event_data & EV_DPM_DVM_MODE) == EV_DPM_DVM_MODE) {
	if((event_data & EV_DPM_START_PATTERN) == EV_DPM_START_PATTERN) {
	  // turn expansion ON in hardware
	  use_cache_lookup_table = FALSE;
	  store_cache_lookup_table = TRUE;
	}
	else { // new block of same pattern
	  // Set the flag to use cache data.
	  use_cache_lookup_table = TRUE;
	  store_cache_lookup_table = FALSE;
	}
	
	// load expansion table to hardware
	int num_expansion_words = ExpansionBufferSize;
	
	evReg.Write(CPMPTR, 0, 0);  // start at address 0
	tr_block_reg_write(APGINS, 0, num_expansion_words, (int *)&ExpansionBuffer);
      }
    }

      int lookup_table_size = 0;
      int* LookupPtr = NULL;
    
      if(use_cache_lookup_table == FALSE) {
	// Get the length of the Lookup Table
	lookup_table_size = LookupBufferSize >> 2;  // get number of lookup words
      }
      // Get the length of data     
      unsigned32 data_length_word = DataBufferSize; // get number of vector words
      int num_vec_words = data_length_word >> 4;
      int vec_data_diff = data_length_word & 0xF;  // first 4 bits is the difference in vector len
      // fprintf(stdout, "get data buffer:data_length_word=0x%08x, num_vec_words=%d, vec_data_diff=%d\n", 
      //      data_length_word, num_vec_words, vec_data_diff); //jp
  
      int new_start_addr = start_addr;
      new_start_addr_mod = StartAddrMod;

      // The data is now available in the FIFO, write the vector data
      // to all the channels mapped to this pin.
      int *tpin_ptr = pl->sigs[pin_index].tchan;
      int8 *site_ptr = &(pl->site_list[0]);  // list of sites that were loaded
      int t_pin;
      int old_vec_data = 0;
      int site_num = 0;
      
      while (((t_pin = *tpin_ptr++) != TR_NULL_PIN) && (cxt -> IsDCRefPinUsed (t_pin) == FALSE)) {
        int site = *site_ptr++;
	int imode = (timeset_lookup != NULL) ? timeset_lookup -> GetIMode(pin_pgid, site) : EV_PIN_PEC_MODE_MAX;
        if (imode >= EV_PIN_PEC_MODE_MAX)
            continue;
#if (defined (DEBUG_LOAD))
	TR_DEBUG3 (EV_PT_LOAD_VECTORS, BIT_2, 0, "PinIndex = %d, Tester Pin = %d, Pec Mode = %d",
		   pin, t_pin, imode);
#endif  
	// if tpa error then break from loading more channels.
	// want to return from this etic without doing more loading
	if (tpa_abort == TRUE)
	  break;
	
	if(use_cache_lookup_table == FALSE) {
	  // Get pointer to correct lookup table for pec mode
	  LookupPtr = (int *)&LookupBuffer[imode][0];
	}
	if (imode == EV_PIN_PEC_MODE_FX2_8CH) {
	  // in 8ch mode, change addr and mod to mod8 address from 
	  new_start_addr = start_addr & 0x1FFFFFF8;
	  new_start_addr_mod = start_addr & 0x7;
	}
	else {
	  new_start_addr = start_addr;
	  new_start_addr_mod = StartAddrMod;
	}
	// Send data to the decompression engine
	tpa_abort = tr_write_decompression(SegmentId, t_pin, new_start_addr, new_start_addr_mod, lookup_table_size, num_vec_words, LookupPtr, (int *)&DataBuffer, write_decomp_addr_reg, store_cache_lookup_table, use_cache_lookup_table, Pid, print_norm_debug);
	
	write_decomp_addr_reg = FALSE;
	evh_NumNormDecomp ++;
	
      }  // done with this tester channel

  } // tpa_abort == FALSE

  if (pin_index == LastPinIndex) {
    // this is the last pin now wait for the decompression to complete

    // wait for decompression to finish.
    // This is so nothing else overflows the cbif
    // read all cbifs to make sure all are done before moving on.
    if ((evh_NumNormDecomp > 0) && (tpa_abort == FALSE)) {
      tpa_abort = tr_wait_decompression_complete(print_norm_debug, start_addr, Pid);
    }

    // turn off 'execute' bit
    evReg.Write (CBALL, 0, 0x8);
  }
  RTTS_TRACE0(EV_PATTERN_LOAD,"EVe_HWDecompressPatternLoad::Execute complete");
}

void load_flex_dpm_compress_pattern_block(int pid,
					  int phys_addr,
					  int vec_offset,
					  vector<int> pinlist,
                                          vector<int> signalHeaderPinlist,
					  int num_vecs,
					  int addr_index,
					  UTLInstrPatVarSupport& patlv,
					  UTLPatternNamespaceSupport& pg_ptr,
					  int segment_id,
                                          boolean needInitHWDecompress,
					  const char *source_file,
					  unsigned32 line_num)
{
  XS_HWDecompressPatternLoad  pattern_load(true, pid, phys_addr, vec_offset, pinlist, signalHeaderPinlist, num_vecs, pg_ptr, segment_id, source_file, line_num);
  pattern_load.LoadCompressedEpf(addr_index, patlv,  pg_ptr, needInitHWDecompress);  // process and send the pattern data
}





