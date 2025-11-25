/* *****************************************************************************
    Copyright (C) LTX 1990.  All rights reserved.

    File:

    Created:  Mark Deome,  Date 11-26-90

    Purpose: Routine to load pattern data organized on word boundaries.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
            1-26-95  vas  Revised to use EV_ALLPIN_WRITE macro
       06-17-97  vas  Revised for improved register R/W handling (SPR LTXtr11584)
       07-14-98  vas  Fixed upper 256 pin memory load (SPR LTXsj21968)
       07-15-98  vas  Revised to use EVr_PT_ALL_REG_WRITE to write upper 256 pins (SPR LTXsj21968)
                      Removed MM/D100 code
       05-15-00  vas  Revised call of ev_PT_flat_words() for VX500 (SPR LTXun1606)
       05-19-00  vas  Revised ev_assert() check (SPR LTXun1606)
       05-24-00  vas  Corrected for VX500 CPM (SPR LTXun1606)
       06-06-00  vas  More corrections for VX500 CPM (SPR LTXun1606)
       06-07-00  vas  CPM TSCLTA hardware correction for VX500 CPM (SPR LTXun1606)
       11-17-00  vas  Added APG memory load for TSI500 registers (SPR LTXun14439).
       05-15-01  jcp  Added tr_all_reg_write in place of EVr_PT_ALL_REG_WRITE.

   ***************************************************************************** */
#include "reg_exceptions.h"
#include "tpa_bus.h"

#define EVr_FAST_WRITE(reg, t_pin, val) (evReg.Write (reg, t_pin, (val)))
#define EVr_FAST_READ(reg, t_pin) (evReg.Read (reg, t_pin))

/* Used to keep old vector information */
static unsigned32 ev_dpm_begin_vec_old_data_mask[4] = 	{ 0x0,		0xFF000000, 	0xFFFF0000, 	0xFFFFFF00 };
static unsigned32 ev_dpm_begin_vec_new_data_mask[4] = 	{ 0xFFFFFFFF, 	0xFFFFFF, 	0xFFFF, 	0xFF };
static unsigned32 ev_dpm_end_vec_old_data_mask[4] = 	{ 0x00FFFFFF, 	0x0000FFFF, 	0x000000FF, 	0x0 };
static unsigned32 ev_dpm_end_vec_new_data_mask[4] = 	{ 0xFF000000, 	0xFFFF0000, 	0xFFFFFF00, 	0xFFFFFFFF };


// The following masks are for masking the CPM LSTA information that is going to be written
// to the TSCLTSA register. The C0 part of the mask, is used to retain the source select
// part of the old vector.
static unsigned32 ev_cpm_begin_vec_old_data_mask[4] = 	{ 0xC0C0C0C0,	0xFFC0C0C0, 	0xFFFFC0C0, 	0xFFFFFFC0 };
static unsigned32 ev_cpm_begin_vec_new_data_mask[4] = 	{ 0x3F3F3F3F, 	0x003F3F3F, 	0x00003F3F, 	0x0000003F };
static unsigned32 ev_cpm_end_vec_old_data_mask[4] = 	{ 0xC0FFFFFF, 	0xC0C0FFFF, 	0xC0C0C0FF, 	0xC0C0C0C0 };
static unsigned32 ev_cpm_end_vec_new_data_mask[4] = 	{ 0x3F000000, 	0x3F3F0000, 	0x3F3F3F00, 	0x3F3F3F3F };

const unsigned32 ev_cpm_source_select_mask_old_data = 0xC0C0C0C0;
const unsigned32 ev_cpm_source_select_mask_new_data = 0x3F3F3F3F;




void 
ev_PT_flat_words (int32 pid, 
		  int32 mem_type, 
		  int32 offset, 
		  int32 num_vectors, 
		  void *words, 
		  int32 data_size, 
		  int32 exec_mode,
		  int32 super,
		  boolean write_local_regs)

/* ***************************************************************************** */
/*  RTTS */
/* ***************************************************************************** */
{
    int32 ii, start_vec, dest_addr;
    int32 vec_offset; // number of vectors from the start_pattern_load location where this block is to be loaded
    int32 *longs;
    int16 *shorts;
    //char *bytes;
    reg_names dest_reg;
    EVP_ExecutionMode pat_mode = (EVP_ExecutionMode) exec_mode;

    // Contains the number of vector addresses that are required to write the
    // vector/period data to the registers. This number is the number of vectors
    // for all testers but VX500 in CPM X2 mode. In X2 Mode for CPM the their is
    // only one address per A/B vector pair.
    int32 num_vector_adresses = num_vectors;

    RTTS_TRACE7 (EV_PT_LOAD_FLAT, "ev_PT_flat_words(%d, %d, %d, %d, 0x%X, %d, %d)",
		 pid, mem_type, offset, num_vectors, words, data_size, exec_mode);

    struct ev_pattern_load_t *pl = NULL;
    if (super)
      pl = &ev_super;
    else
      pl = &ev_sub;

    if (mem_type == EVr_APG) {
	int num_shorts = data_size / sizeof (int16);
	int toffset = 0;
	int t_pin = offset;
	int start_addr = 0;
	EVr_SET_START_ADDR2 (cxt, pid, toffset, start_addr);

	if ((t_pin >= 0) && (t_pin < PINS_PER_TPA)) {
	    int start = start_addr;
	    int nvecs = num_vectors;

	    if (start & 3) {		/* Non modulo 4 start address */
	    	evReg.Write (FACPMA, t_pin, start);
	    	int rem = start & 3;
	    	int data = evReg.Read (FACPM, t_pin) & ev_dpm_begin_vec_old_data_mask[rem];
	    	evReg.Write (FACPM, t_pin, data);
	    	start += rem;
	    	nvecs -= rem;
	    }

	    if (nvecs & 3) {
	    	evReg.Write (FACPMA, t_pin, start + nvecs);
	    	int rem = nvecs & 3;
	    	int data = evReg.Read (FACPM, t_pin) & ev_dpm_begin_vec_new_data_mask[rem];
	    	evReg.Write (FACPM, t_pin, data);
	    	nvecs -= rem;
	    }
	    evReg.Write (FACPMA, t_pin, start);
	    ev_tpa_t_set_exec (TRUE);
	    for (ii = 0; ii < nvecs; ii += 4)
	    	evReg.Write (FACPM, t_pin, 0);
	    ev_tpa_t_set_exec (FALSE);

	    unsigned short *Info = (unsigned short *) words;
	    for (ii = 0; ii < num_shorts; ii += 2) {

		int vec = (pat_mode >= EVP_ExecuteDVM) ? ((Info[ii] << 1) + start_addr) : (Info[ii] + start_addr);
		evReg.Write (FACPMA, t_pin, vec);
		int data = evReg.Read (FACPM, t_pin) | (0x1000000 >> ((vec & 3) * 8));
		evReg.Write (FACPM, t_pin, data);
	    }
	}
	unsigned short *Info = (unsigned short *) words;

//  DEBUG CODE ONLY - SHOULD NOT BE UNCONDITIONAL
//	boolean regcapok = tpa_cf->baseline >= 3;
	boolean regcapok = 1;

	for (ii = 0; ii < num_shorts; ii += 2) {

	    // IGSTART is at half the address of vector data for DVM
	    int vec = (pat_mode >= EVP_ExecuteDVM) ? (((Info[ii] << 1) + start_addr) >> 1) : (Info[ii] + start_addr); 
	    int dat = Info[ii + 1];
	    evReg.Write (IGSTART, 0, vec);
	    evReg.Write (IGDAT, 0, dat);
	}

	if(regcapok) {
	  // Turn on write all for CTCCON
	  int  cball = evReg.Read(CBALL, 0);	// save state
	  evReg.Write(CBALL, 0, 0x3);
	  //	  evReg.Write(PMDP, 0, 0x700);
	  for (ii = 0; ii < num_shorts; ii += 2) {
	    int vec = (pat_mode >= EVP_ExecuteDVM) ? ((Info[ii] << 1) + start_addr) : (Info[ii] + start_addr); 
	    // Write memalg flag and ID to DPACM
	    int dat = Info[ii + 1];
	    dat |= 0x0b000000;
	    evReg.Write (CPMPTR, 0, vec);
	    evReg.Write (DPACM, 0, dat);
	    // Write the memalg flag to IGINS

	    int igvec = (pat_mode >= EVP_ExecuteDVM) ? (((Info[ii] << 1) + start_addr) >> 1) : (Info[ii] + start_addr); 
	    evReg.Write (IGSTART, 0, igvec);
	    int igins = evReg.Read (IGINS, 0);
	    igins |= 0x60;
	    evReg.Write (IGSTART, 0, igvec);
	    evReg.Write (IGINS, 0, igins);
	    // Write memalg to CTCCON
	    int vecmod = vec % 4;
	    evReg.Write (CPMPTR, 0, (vec - vecmod));
	    int ctccon = evReg.Read (CTCCON, 0);
	    int lctccon = ctccon | (0x03000000 >> (8 * vecmod));
	    evReg.Write(CTCCON, 0, lctccon);
	  }
	  // 0x2 turns off write all
	  evReg.Write(CBALL, 0, 0x2 | cball);		// restore state
	}
	
	
	if ((EVr_VALID_PID (pid)) && (cxt -> GpidArray [pid] != 0)) {
	    GpidObject::CacheOidForPostProcess (start_addr, num_vectors, pid);
	}
	return;
    }

    EVr_SET_START_ADDR2 (cxt, pid, offset, start_vec);
    if (start_vec < 0) {
        TR_DEBUG2 (EV_PT_LOAD_FLAT, BIT_1, FALSE,
                        "Pid %d does not exist on tpa %d, no action taken in ev_PT_flat_words().",
                        pid, physical_tpa_number);
        return;
    }

    // --------------------------------------------------------------------------------
    // The following memory load code does not use the evReg.Write macro,
    // but instead loops on TPATs
    // --------------------------------------------------------------------------------
    //int32 t_pin_max;
    //if (second_tpat) t_pin_max = PINS_PER_TPAT * 2; else t_pin_max = PINS_PER_TPAT;

    /* program execute bit to 1 */
    ev_tpa_t_set_exec (TRUE);
    switch (mem_type) {

    case EVr_CPM_WID:		       /* CPM WID pointers */
    case EVr_APG_PERIOD:	       /* Period LTSA APG vector data */
    case EVr_CPM_SSYNC:            /* CPM Sync pointers */
      {
	  
	if ((EVr_VALID_PID (pid)) && (cxt -> GpidArray [pid] != 0)) {
	  /* its CPM pattern (need to check, since it could be Base pattern too!!) */
	  GpidObject::CacheOidForPostProcess (start_vec, num_vector_adresses, pid);
	}
	if (mem_type == EVr_CPM_SSYNC) {
	  dest_reg = CTCCON;
	}
	else {
	  if (write_local_regs == FALSE)
	    dest_reg = TSCLTSA;
	  else
	    // write to the local registers directly
	    dest_reg = _TSCLTSA16;
	}
	
	longs = (int32 *) words;
	EV_ASSERT2 ((num_vectors <= data_size),
		    "Data size (%d) and vector count (%d) don't match in ev_PT_flat_words()",
		    data_size, num_vectors);
	
	int32 start_loc = start_vec / 4;                        // Since auto increment is on, the hardware adjusts
	int32 stop_addr = start_vec + num_vectors - 1;            // the pointer on a mod 4 boundary per increment.
	int32 stop_loc = stop_addr / 4;
	int32 mod_4_num_vecs = stop_loc - start_loc + 1;        // Each register read/write handles 4 vectors at a time.
	int32 old_start_data = 0;				// Read the old data in the start address area.
	int32 old_end_data = 0;					// Read the old data in the end address area.

	int num_pins = 1;
	int byte_size = mod_4_num_vecs * sizeof(int32);
	if (write_local_regs == TRUE)  {

	  char* vecs = (char*)words;
	  num_pins = PINS_PER_TPA;
	  /* calculate vector start points */
	  for (ii = 0; ii < pl -> pin_count; ii++) {
	    pl -> sigs[ii].vecs = vecs;
	    vecs += byte_size;
	  }	      
	}

	    
	int32* write_buff = NULL;
	for (int t_pin = 0; t_pin < num_pins; t_pin++) {
	  
	  if (write_local_regs) {
	    if (tr_sp->reset_flag != EVs_RUN_MODE) break;
	    
	    if ((pl -> pga[t_pin] != NULL) && (pl -> pga[t_pin] -> vecs != NULL)) 
	      write_buff = (int32*) pl -> pga[t_pin] -> vecs;
	    else
	      continue;
	  }
	  else {
	    write_buff = longs;
	  }

		
	  SWAP_4_BYTES_ARRAY(write_buff, mod_4_num_vecs);
	  if (mod_4_num_vecs != 1) {
	    evReg.Write (TSCPMA, t_pin, start_vec);		// Setup memory pointer to start address.
           							// Read the old data in the start address area.

	    old_start_data = evReg.Read (dest_reg, t_pin) & ev_cpm_begin_vec_old_data_mask[start_vec & 0x3]; 

	    // Merges in new data at the proper starting address.
	    write_buff[0] = (write_buff[0] & ev_cpm_begin_vec_new_data_mask[start_vec & 0x3]) | old_start_data;
	    
	    evReg.Write (TSCPMA, t_pin, stop_addr);			// Setup memory pointer to end address.
	    // Read the old data in the end address area.
	    old_end_data = evReg.Read (dest_reg, t_pin) & ev_cpm_end_vec_old_data_mask[stop_addr & 0x3]; 
	    write_buff[mod_4_num_vecs - 1] =  
	      (write_buff[mod_4_num_vecs - 1] & ev_cpm_end_vec_new_data_mask[stop_addr & 0x3]) | old_end_data;
	    
	    // read the old source select bits and or them into the new data. The TSCLSTA register
	    // does not have any write protect bits, and thus the source select data will be lost
	    // of the new data is directly written to the register.
	    evReg.Write (TSCPMA, t_pin, start_vec+4);			// Reset memory pointer.
	    for (int index = 1; index < mod_4_num_vecs -1; index++) {
	      int32 old_data = evReg.Read (dest_reg, t_pin) & ev_cpm_source_select_mask_old_data;
	      write_buff[index] = (write_buff[index] & ev_cpm_source_select_mask_new_data) | old_data;
	    }
	    
	  } else {
	    evReg.Write (TSCPMA, t_pin, start_vec);			// Setup memory pointer to start address.
	    old_start_data = evReg.Read (dest_reg, t_pin) & ev_cpm_begin_vec_old_data_mask[start_vec & 0x3]; 
	    // Merges in new data at the proper starting address.
	    write_buff[0] = (write_buff[0] & ev_cpm_begin_vec_new_data_mask[start_vec & 0x3]) | old_start_data;
	  }

	  evReg.Write (TSCPMA, t_pin, start_vec);			// Reset memory pointer.
	      
	  tr_all_reg_write(dest_reg, t_pin, mod_4_num_vecs, write_buff); // write all TSCLTSA regs
	  
	}
      }

    case EVr_APG_SYNC:		       /* Scope Sync APG vector data */
      {

	// add code to here
      }

	break;
    
    case EVr_CPM_DATA:		       /* CPM micro instruction data */
	EV_ASSERT2 (((num_vectors * 2) == data_size),
		    "Data size (%d) and vector count (%d) don't match in ev_PT_flat_words()",
		    data_size, num_vectors);
	shorts = (int16 *) words;

	if (pat_mode >= EVP_ExecuteDVM) start_vec = start_vec / 2; //due to hardware constraint divide the start_vec by 2 in DVM
	evReg.Write (IGSTART, 0, start_vec);
	tr_all_reg_write(IGDAT, 0, num_vectors, (int32*)shorts);  // write all IGDAT registers
	break;

    case EVr_CPM_INST:		       /* CPM micro instructions */
	EV_ASSERT2 (((num_vectors * 4) == data_size),
		    "Data size (%d) and vector count (%d) don't match in ev_PT_flat_words()",
		    data_size, num_vectors);
	longs = (int32 *) words;

	if(pat_mode >= EVP_ExecuteDVM)  start_vec = start_vec / 2; //due to hardware constraint divide the start_vec by 2 in DVM
	evReg.Write (IGSTART, 0, start_vec);
	tr_all_reg_write(IGINS, 0, num_vectors, longs);
	break;

    case EVr_DPM_WID:		       /* DPM WID pointers */
    case EVr_DPM_SSYNC:		       /* DPM Sync pointers */
      {

	longs = (int32 *) words;
	EV_ASSERT2 ((num_vectors <= data_size),
		    "Data size (%d) and vector count (%d) don't match in ev_PT_flat_words()",
		    data_size, num_vectors);
	if (mem_type == EVr_DPM_SSYNC) {
	    dest_reg = DPREC;
	}
	else {
	  if (write_local_regs == FALSE)
	    dest_reg = TSDLTSA;
	  else
	    dest_reg = _TSDLTSA16;
	}
	int32 start_loc = start_vec / 4;                        // Since auto increment is on, the hardware adjusts
	int32 stop_addr = start_vec + num_vectors - 1;            // the pointer on a mod 4 boundary per increment.
	int32 stop_loc = stop_addr / 4;
	int32 mod_4_num_vecs = stop_loc - start_loc + 1;        // Each register read/write handles 4 vectors at a time.
	char *vecs = (char *) words;
        int32 old_start_data = 0;				// Read the old data in the start address area.
 	int32 old_end_data = 0;					// Read the old data in the end address area.

	int num_pins = 1;
	int byte_size = mod_4_num_vecs * sizeof(int32);
	if (write_local_regs == TRUE)  {
	  char* lvecs = (char*)words;
	  num_pins = PINS_PER_TPA;
	  /* calculate vector start points */
	  for (ii = 0; ii < pl -> pin_count; ii++) {
	    pl -> sigs[ii].vecs = lvecs;
	    lvecs += byte_size;
	  }	      
	}

	    
	int32* write_buff = NULL;
	for (int t_pin = 0; t_pin < num_pins; t_pin++) {
	  
	  if (write_local_regs) {
	    if (tr_sp->reset_flag != EVs_RUN_MODE) break;
	    
	    if ((pl -> pga[t_pin] != NULL) && (pl -> pga[t_pin] -> vecs != NULL))
	      write_buff = (int32*) pl -> pga[t_pin] -> vecs;
	    else
	      continue;
	  }
	  else {
	    write_buff = (int32*)vecs;
	  }


	  if (mod_4_num_vecs != 1) {
	    SWAP_4_BYTES_ARRAY(write_buff, mod_4_num_vecs);
	    evReg.Write (TSDPSTR, t_pin, start_vec);			// Setup memory pointer to start address.
	    // Read the old data in the start address area.
	    old_start_data = evReg.Read (dest_reg, t_pin) & ev_dpm_begin_vec_old_data_mask[start_vec & 0x3]; 
	    // Merges in new data at the proper starting address.
	    write_buff[0] = (write_buff[0] & ev_dpm_begin_vec_new_data_mask[start_vec & 0x3]) | old_start_data;
	    
	    evReg.Write (TSDPSTR, t_pin, stop_addr);			// Setup memory pointer to end address.
	    // Read the old data in the end address area.
	    old_end_data = evReg.Read (dest_reg, t_pin) & ev_dpm_end_vec_old_data_mask[stop_addr & 0x3]; 
	    write_buff[mod_4_num_vecs - 1] = (write_buff[mod_4_num_vecs - 1] & 
					      ev_dpm_end_vec_new_data_mask[stop_addr & 0x3]) |  old_end_data;
	  } 
	  else {
	    evReg.Write (TSDPSTR, t_pin, start_vec);			// Setup memory pointer to start address.
	    old_start_data = evReg.Read (dest_reg, t_pin); 		// Read the old data in the start address area.
	    SWAP_4_BYTES(old_start_data);			// Swap the TSDLTSA data before using it, so as Vector 0 is at location 0 for int8 interface
	    char *old_data = (char *) &old_start_data;
	    int32 new_data_idx = start_vec % 4;
	    for (ii = 0; ii < num_vectors; ii++) {		// Replace old data with new data.
              old_data[new_data_idx] = vecs[new_data_idx];
              new_data_idx++;
	    }	
	    SWAP_4_BYTES(old_start_data);			// Swap the TSDLTSA back before writing						
	    write_buff = &old_start_data;
	  }
        
	  evReg.Write (TSDPSTR, t_pin, start_vec);			// Reset memory pointer.

	  tr_block_reg_write(dest_reg, t_pin, mod_4_num_vecs, write_buff); // write all TSDLTSA registers without All-Pin-Write
	}
      }
      break;
    
    case EVr_DPM_INST:
       EV_ASSERT2 ((num_vectors == data_size),
                   "Data size (%d) and vector count (%d) don't match in ev_PT_flat_words()",
                   data_size, num_vectors);
       //bytes = (char *) words;
       break;
    case EVr_DIAG_REGSEND:
       { 
          EV_ASSERT2 ((num_vectors == data_size),
                      "Data size (%d) and vector count (%d) don't match in ev_PT_flat_words()",
                      data_size, num_vectors);
          int32 start_loc = start_vec;                        // Since auto increment is on, the hardware adjusts
          int32 stop_addr = start_vec + num_vectors - 1;            // the pointer on a mod 4 boundary per increment.
          int32 stop_loc = stop_addr / 4;
          int32 mod_4_num_vecs = stop_loc - start_loc + 1;        // Each register read/write handles 4 vectors at a time.
          char *vecs = (char *) words;
          int32 old_start_data = 0;				// Read the old data in the start address area.
          int32 old_end_data = 0;					// Read the old data in the end address area.
          int32 num_words = (((start_vec % 4) + num_vectors - 1) / 4) + 1;
          //bytes = (char *) words;
          dest_reg = REGDATA;
          evReg.Write (REGADDR, 0, start_vec);			// Setup memory pointer to start address.
          
       }
       break;
    default:
          EV_ASSERT1 (FALSE, "Unsupported memory type (%d) passed to ev_PT_flat_words()", mem_type);
          break;
    }
    /* program execute bit to 0 */
    ev_tpa_t_set_exec (FALSE);

    RTTS_TRACE0 (EV_PT_LOAD_FLAT, "ev_PT_flat_words complete");
    
    //remove compiler warning
    vec_offset = vec_offset;
    dest_addr = dest_addr;

}









