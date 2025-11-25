/* *****************************************************************************
    Copyright (C) LTX 1990.  All rights reserved.

    File:

    Created:  Mark Deome,  Date 11-26-90

    Purpose: RTTS routine for ev_PT_flat_vecs.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
      4/14/95  -vas-  Revised to use EV_ALLPIN_WRITE macro
     06-17-97  vas  Revised for improved register R/W handling (SPR LTXtr11584)
     05-05-00  vas  Revised for VX500 (SPR LTXun1606)
     05-11-00  vas  Additional mods for VX500 (SPR LTXun1606)
     05-15-00  vas  Additional mods for VX500 (SPR LTXun1606)
     05-19-00  vas  Revised CPM X1/X2 modes VX500 (SPR LTXun1606)
     06-12-00  vas  Revised CPM X1 to load upper half word for VX500 (SPR LTXun1606)
     10-29-01  vas  Added CPM/DPM all-pin-write (SPR LTXun18941).

   ***************************************************************************** */
#include "reg_exceptions.h"
#include "tpa_bus.h"
// Include EV_Attr.hxx for enumeration EVP_ExecutionMode.


// FX1 normal mode has 4 vectors for CPM and DPM per word

/* Used to keep old vector information */

static unsigned32 ev_begin_vec_old_data_mask[4] = 	{ 0x0,		0xFF000000, 	0xFFFF0000, 	0xFFFFFF00 };
static unsigned32 ev_begin_vec_new_data_mask[4] = 	{ 0xFFFFFFFF, 	0x00FFFFFF, 	0x0000FFFF, 	0x000000FF };
static unsigned32 ev_end_vec_old_data_mask[4] = 	{ 0x00FFFFFF, 	0x0000FFFF, 	0x000000FF, 	0x00000000 };
static unsigned32 ev_end_vec_new_data_mask[4] = 	{ 0xFF000000, 	0xFFFF0000, 	0xFFFFFF00, 	0xFFFFFFFF };

static unsigned32 ev_hd_begin_vec_old_data_mask[8] = 	{ 0x0,		0xF0000000,     0xFF000000,     0xFFF00000,  0xFFFF0000, 0xFFFFF000, 0xFFFFFF00, 0xFFFFFFF0 };
static unsigned32 ev_hd_begin_vec_new_data_mask[8] = 	{ 0xFFFFFFFF, 	0x0FFFFFFF,     0x00FFFFFF, 	0x000FFFFF,  0x0000FFFF, 0x00000FFF, 0x000000FF, 0x0000000F };
static unsigned32 ev_hd_end_vec_old_data_mask[8] = 	{ 0x0FFFFFFF,   0x00FFFFFF, 	0x000FFFFF,     0x0000FFFF,  0x00000FFF, 0x000000FF, 0x0000000F, 0x00000000 };
static unsigned32 ev_hd_end_vec_new_data_mask[8] = 	{ 0xF0000000,   0xFF000000, 	0xFFF00000,     0xFFFF0000,  0xFFFFF000, 0xFFFFFF00, 0xFFFFFFF0, 0xFFFFFFFF };


void 
ev_PT_flat_vecs (boolean super, int32 pid, int32 mem_type, int32 offset, int32 vec_count, char *vectors, int32 v_size, int32 exec_mode, boolean HDcard)
{

    int32 ii, byte_size, t_pin, start_addr, stop_addr;
    reg_names dest_reg, pntr_reg;
#if !defined(PHASE_TPA_SIM)
    int32 dest_addr;
#endif
    boolean board_used = FALSE;
    struct ev_pattern_load_t *pl;
    char *vecs = vectors;
    EVP_ExecutionMode pat_mode = (EVP_ExecutionMode) exec_mode;
    int cpm_vec_start_addr = 0;
    int cpm_vec_stop_addr = 0;
    boolean apw_mode = FALSE;

    RTTS_TRACE7 (EV_PT_LOAD_FLAT, "ev_PT_flat_vecs(%d, %d, %d %d, 0x%X, %d, %d)",
		 super, pid, offset, vec_count, vectors, v_size, pat_mode);

    int loc_offset = offset;

    if (mem_type == EVr_CPM_APW) {  /* setup all-pin-write mode for CPM */
        apw_mode = TRUE;
	mem_type = EVr_CPM;
    }

    if (mem_type == EVr_DPM_APW) {  /* setup all-pin-write mode for DPM */
        apw_mode = TRUE;
	mem_type = EVr_DPM;
    }


    EVr_SET_START_ADDR2 (cxt, pid, loc_offset, start_addr);
    if (start_addr < 0) {
	TR_DEBUG2 (EV_PT_LOAD_FLAT, BIT_1, FALSE, 
			"Pid %d does not exist on tpa %d, no action taken in ev_PT_flat_vecs().", 
			pid, physical_tpa_number);
	return;
    }

    // set last vector address

    stop_addr = start_addr + vec_count - 1;
    if (super) {
	pl = &ev_super;
    } else {
	pl = &ev_sub;
    }

/*
 * There are two rtts functions for loading pattern, namely, ev_PT_mod_flat () and ev_PT_load_flat ().
 * Inputs to both functions (vectors argument) can be an array of char or int.  Either case, each vector information 
 * is expected to reside within byte boundaries. The size (v_size argument) of the array is the number of bytes. 
 *
 * FX1  CPM/DPM data for normal mode are are packed 4 vectors per int32 word and aligned to match the hardware register.
 * FX1  CPM/DPM HD data are packed 8 vectors per int32 word and are aligned to match the hardware register.
 *
 * Multiple pin can be loaded by one call to either functions.  It is expected that vectors are oriented such that
 * all vectors for one pin are processed before the next pin starts. And the start vector for the next pin
 * is on a word boundary.
 * 
 * As usual, before any calls to either function, it is expected that ev_PT_pin () is called to set up
 * the tester channels to be loaded.
 */
    switch (mem_type) {					/* calculate destination registers */
	case EVr_DPM:
	    dest_reg = FADPM;
	    pntr_reg = FADPST;
	    break;
	case EVr_CPM:
	    dest_reg = FACPM;
	    pntr_reg = FACPMA;
	    break;
	default:
	    EV_ASSERT1 (FALSE, "Unsupported pattern type (%d) used in ev_PT_flat_vecs()", mem_type);
	    break;
    }

    // Since auto increment will be on, the hardware adjusts
    // the memory pointer on a mod 2 or 4 boundary per increment.
    int addr_modulo = 4;  // default to 4 vectors per memory write/read
    if (HDcard)
      addr_modulo = 8;


    // calculate the size (in bytes) of the input vector data block per pin
    int32 start_loc = start_addr / addr_modulo;
    int32 stop_loc = stop_addr / addr_modulo;
    int32 mod_num_vecs = stop_loc - start_loc + 1;  // number of memory writes to perform for all of the data


    byte_size = mod_num_vecs * sizeof(int32);


    EV_ASSERT4 (((byte_size * pl -> pin_count) <= v_size), "ev_PT_flat_vecs() - bad sizes! pins = %d - byte_size = %d - bytes = %d - expect bytes to equal %d", pl -> pin_count, byte_size, v_size, pl -> pin_count * byte_size);

    /* calculate vector start points */
    for (ii = 0; ii < pl -> pin_count; ii++) {
	pl -> sigs[ii].vecs = vecs;
	vecs += byte_size;
    }

    /* program tpa execute bit to 1 */
    ev_tpa_t_set_exec (TRUE);

    int pin_index = -1;
    int vec_offset = 0;
    for (t_pin = 0; t_pin < PINS_PER_TPA; t_pin++) {

       if (tr_sp->reset_flag != EVs_RUN_MODE) break;

       if ((pl -> pga[t_pin] != NULL) && (pl -> pga[t_pin] -> vecs != NULL)) {
           vecs = pl -> pga[t_pin] -> vecs;
	   int32 old_start_data = 0;
           int32 new_data(0);
	   pin_index++;
	   vec_offset = pin_index * vec_count;
	   
	   int32 *write_buff = (int32 *)vecs;  // initialize pointer to vector data
	   int32 last_vectors_word = 0;
	   if (mod_num_vecs != 1)
           {
		evReg.Write (pntr_reg, t_pin, start_addr);		// Setup memory pointer to start address.
		
		if (HDcard == FALSE)
		  {
		    SWAP_4_BYTES_ARRAY( write_buff, mod_num_vecs );

		    // Read the old data in the start address area and mask it for re-write with new data
		    // Merges in new data at the proper starting address.
		    old_start_data = evReg.Read (dest_reg, t_pin) & ev_begin_vec_old_data_mask[start_addr & 0x3];	
		    write_buff[0] = (write_buff[0] & ev_begin_vec_new_data_mask[start_addr & 0x3]) | old_start_data;
		    evReg.Write (pntr_reg, t_pin, stop_addr);		// Setup memory pointer to end address.
		    
		    // Read the old data in the end address area and merge in the new data.
		    int32 old_end_data = evReg.Read (dest_reg, t_pin) & ev_end_vec_old_data_mask[stop_addr & 0x3];
		    write_buff[mod_num_vecs - 1] = (write_buff[mod_num_vecs - 1] & 
						    ev_end_vec_new_data_mask[stop_addr & 0x3]) | old_end_data;
		  }
		else
		  {
		    // Read the old data in the start address area and mask it for re-write with new data
		    // Merges in new data at the proper starting address.
		    old_start_data = evReg.Read (dest_reg, t_pin) & ev_hd_begin_vec_old_data_mask[start_addr & 0x7];	
		    int32 user_vecs = 0;
		    int  vec =0;

		    // convert the vector byte into 3 bits 
		    for (vec = 0; vec < 8; vec++)  user_vecs |= ((vectors[vec+vec_offset]&0x7) << ((7 - vec) <<2));

		    write_buff[0] = (user_vecs & ev_hd_begin_vec_new_data_mask[start_addr & 0x7]) | old_start_data;
		    evReg.Write (pntr_reg, t_pin, stop_addr);		// Setup memory pointer to end address.
		    
		    // Read the old data in the end address area and merge in the new data.
		    int32 old_end_data = evReg.Read (dest_reg, t_pin) & ev_hd_end_vec_old_data_mask[stop_addr & 0x7];

		    int last_word = mod_num_vecs -1;
		    vec = last_word << 3;

		    // convert the vector byte into 3 bits 
		    user_vecs = 0;
		    for (; vec < vec_count; vec++)  user_vecs |= ((vectors[vec + vec_offset]&0x7) << ((7-(vec&0x7)) <<2));
		    
		    last_vectors_word  = (user_vecs & ev_hd_end_vec_new_data_mask[stop_addr & 0x7]) | old_end_data;
		  }
	   }
           else
           {  // only a single register write is needed for all of the vector data (1 to 4 vectors)

		evReg.Write (pntr_reg, t_pin, start_addr);	// Setup memory pointer to start address.
 		old_start_data = evReg.Read (dest_reg, t_pin);  // Read the old data in the start address area.
                SWAP_4_BYTES( old_start_data );

		if (HDcard == FALSE)
		  {
		    char *old_data = (char *) &old_start_data;
		    int32 new_data_idx = start_addr % 4;
		    int32 new_data_bytes = vec_count;
		    
		    for ( ii = 0; ii < new_data_bytes; ii++) {		// Replace old data with new data.
		      old_data[new_data_idx] = vecs[new_data_idx];
		      new_data_idx++;
		    }		

		    write_buff = &old_start_data;
		    SWAP_4_BYTES_ARRAY( write_buff, mod_num_vecs );
		  }
		else
		  {


		    // mask of vectors that are to be written 
		    int32 old_data_mask = ev_hd_begin_vec_old_data_mask[start_addr & 0x7] | ev_hd_end_vec_old_data_mask[stop_addr & 0x7];
		    int32 new_data_mask = ev_hd_begin_vec_new_data_mask[start_addr & 0x7] & ev_hd_end_vec_new_data_mask[stop_addr & 0x7];

		    // convert the vector byte into 3 bits 
		    int user_vecs = 0;
		    for (int vec = 0;  vec < vec_count; vec++)  user_vecs |= ((vectors[vec+vec_offset]&0x7) << ((7-vec) <<2));
		    new_data = (old_start_data & old_data_mask) | (user_vecs & new_data_mask);
		    write_buff = &new_data;
		  }

	    }

	   
	   if (mod_num_vecs != 1 && HDcard)
	     {
	       // convert the bytes for all the other veectors in to 3bits.
	       for (int word_index = 1; word_index < mod_num_vecs-1; word_index++)
		 {
		   
		   int32 user_vecs = 0;
		   int start_vec = vec_offset + (word_index <<3);
		   for (int svec_offset = 0; svec_offset < 8; svec_offset++)  
		     user_vecs |= ((vectors[start_vec+svec_offset]&0x7) << ((7-svec_offset) <<2));
		   write_buff[word_index] = user_vecs;
		       
		 }
	       // write the data for the last word
	       write_buff[mod_num_vecs - 1] = last_vectors_word;
	     }


	    if (apw_mode) evReg.Write (CBALL, 0, 3);  // set all-pin-write, if specified

	    evReg.Write (pntr_reg, t_pin, start_addr);		// Reset memory pointer

	    EVr_PT_CALC_ADDR (dest_addr, dest_reg, t_pin);		// Load the tester.
	    for (ii = 0; ii < mod_num_vecs; ii++) {
		EVr_PT_WRITE (dest_reg, t_pin, dest_addr, *write_buff++);
	    }


	    if (apw_mode) evReg.Write (CBALL, 0, 2);

       }  // end if (pl->pga{t_pin]...)
    }  // end for (t_pin = 0;...)

    /* program tpa execute bit to 0 */
    ev_tpa_t_set_exec (FALSE);

    RTTS_TRACE0 (EV_PT_LOAD_FLAT, "ev_PT_flat_vecs complete");
}







