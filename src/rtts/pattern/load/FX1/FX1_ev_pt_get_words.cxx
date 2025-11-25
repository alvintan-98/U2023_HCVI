/* *****************************************************************************
    Copyright (C) LTX 1990.  All rights reserved.

    File:

    Created:  Mark Deome,  Date 11-26-90

    Purpose: Routine to load pattern data organized on word boundries.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
      12-03-96  vas  Revised to use long instead of short read/write for Delta Series (SPR LTXtr08407)
      06-17-97  vas  Revised for improved register R/W handling (SPR LTXtr11584)
      03-03-99  vas  Added Scope Sync memories (SPR LTXun02199)
      05-22-00  vas  Revised call of ev_PT_get_words() for VX500 (SPR LTXun1606)
      05-24-00  vas  Revised Scope Sync memory for VX500 (SPR LTXun1606)
      06-12-00  vas  Revised CPM X1 to get upper half word for VX500 (SPR LTXun1606)
      12-01-00  jcp  Added tsint_num to ev_PT_get_words (LTXun14655).
      04-04-01  eyy  Added pattern type EVr_CPM_ACTION for the Action Bus (SPR LTXun15808)

   ***************************************************************************** */
#include "reg_exceptions.h"
#include "tpa_bus.h"
#include <byteswap.h>
void 
ev_PT_get_words (int32 pid, int32 mem_type, int32 offset, int32 vec_count, void *words, int32 buffer_size, int32 exec_mode, int32 vsegid)
{
    int32 ii, start_vec;
    int32 *longs;
    int16 *shorts;
    int save_ptr = 0;

    RTTS_TRACE8 (EV_PT_GET_FLAT, "ev_PT_get_words(%d, %d, %d, %d, 0x%X, %d, %d)",
		 pid, mem_type, offset, vec_count, words, buffer_size, exec_mode, vsegid);

    RTTS_TRACE0 (EV_PT_GET_FLAT, "Before get_start_addr");
    
    // The CPM instructions are at half the vector location in DVM mode.
    int cur_exec_mode = evReg.Read (EXECMODE, 0);
    if ((cur_exec_mode) && (pid > -1) && 
	((mem_type == EVr_CPM_INST) || (mem_type == EVr_CPM_DATA) || 
	 (mem_type == EVr_CPM_ACTION) || (mem_type == EVr_DPACM))){
      EVr_SET_START_ADDR2 (cxt, pid, 0, start_vec);
      if (start_vec < 0) {
        TR_DEBUG2 (EV_PT_GET_FLAT, BIT_1, FALSE, "Pid %d does not exist on tpa %d, no action taken in ev_PT_get_words().", pid, physical_tpa_number);
        words = NULL;
        return;
      }  
      // Instruction start address is at half the pattern address + the offset.
      start_vec /= 2;
      start_vec += offset;
    }
    else {
      EVr_SET_START_ADDR2 (cxt, pid, offset, start_vec);
      if (start_vec < 0) {
        TR_DEBUG2 (EV_PT_GET_FLAT, BIT_1, FALSE, "Pid %d does not exist on tpa %d, no action taken in ev_PT_get_words().", pid, physical_tpa_number);
        words = NULL;
        return;
      }  
    }

    RTTS_TRACE0 (EV_PT_GET_FLAT, "Before ev_tpa_t_set_exec");
    /* program execute bit to 1 */
    ev_tpa_t_set_exec (TRUE);
    reg_names dest_reg;
    reg_names pntr_reg;
    int fmt0_pin = 0;

    switch (mem_type) {

    case EVr_DPM_WID:
      {
      dest_reg = TSDLTSA;
      pntr_reg = TSDPSTR;
      EV_ASSERT2 ((vec_count <= buffer_size),
                  "Data size (%d) and vector count (%d) don't match in ev_PT_get_words()",
                  buffer_size, vec_count);
      save_ptr = evReg.Read (pntr_reg, 0); 
      evReg.Write (pntr_reg, 0, start_vec);

      EV_ASSERT0 ((EVr_MAX_PATT_SECTOR == 1024), "EVr_MAX_PATT_SECTOR is not 1024 in ev_PT_get_words()");

      int count;
      int32 buff[(EVr_MAX_PATT_SECTOR/4) + 1]; 
      count = (vec_count + 3 + (start_vec & 3)) / 4;	// Each register reads back 4 vectors

      for (ii = 0; ii < count; ii++) {
	  int reg_data = evReg.Read (dest_reg, fmt0_pin); 
	buff[ii] = reg_data;
      }
      if (TR_DEBUG (EV_PT_GET_FLAT, BIT_14, 0)) {
	for (ii = 0; ii< count; ii++) buff[ii] = ((ii+5) << 16) | ii;  // debug code
      }
      char * char_ptr = (char *)buff;
      char_ptr += (start_vec & 0x3); // update the start pointer to the proper vector
      longs = (int32 *) words;    // ** update longs once for each vector, repeat for each pin
      SWAP_4_BYTES_ARRAY((int32 *)buff,count);
      
      memcpy ((char *)longs,char_ptr,vec_count);   

      evReg.Write (pntr_reg, 0, save_ptr);  	// restore
    }
    break;
    case EVr_DPM_SYNC:
    case EVr_DPM_VXTRIG:
      {
      dest_reg = DPREC;	  
      pntr_reg = TSDPSTR;

      int32 trig_resource = -1;
      ev_SegmentTrigObj *seg_trig = cxt -> GetSegmentTrigObj (vsegid);  // only the default vsegid
      
      if (seg_trig != NULL) {
	if (mem_type == EVr_DPM_SYNC) trig_resource = seg_trig -> GetTrigChan (EVST_TRTrigBrd);
	else trig_resource = seg_trig -> GetTrigChan (EVST_VxTrigBrd);// mem_type == EVr_DPM_VXTRIG
      }
      
      save_ptr = evReg.Read (pntr_reg, 0); 
      evReg.Write (pntr_reg, 0, start_vec);

      EV_ASSERT0 ((EVr_MAX_PATT_SECTOR == 1024), "EVr_MAX_PATT_SECTOR is not 1024 in ev_PT_get_words()");

      int count;

      EV_ASSERT2 ((vec_count <= buffer_size),
                  "Data size (%d) and vector count (%d) don't match in ev_PT_get_words()",
                  buffer_size, vec_count);
      int32 buff[(EVr_MAX_PATT_SECTOR/4) + 1]; 
      count = (vec_count + 3 + (start_vec & 3)) / 4;	// Each register reads back 4 vectors

      for (ii = 0; ii < count; ii++) {
	int reg_data = 0;
	if (trig_resource >= 0) reg_data = evReg.Read (dest_reg, trig_resource); 
	buff[ii] = reg_data;
      }
      if (TR_DEBUG (EV_PT_GET_FLAT, BIT_14, 0)) {
	for (ii = 0; ii< count; ii++) buff[ii] = ((ii+5) << 16) | ii;  // debug code
      }
      char * char_ptr = (char *)buff;
      char_ptr += (start_vec & 0x3); // update the start pointer to the proper vector
      longs = (int32 *) words;    // ** update longs once for each vector, repeat for each pin
      SWAP_4_BYTES_ARRAY((int32 *)buff,count);
      
      memcpy ((char *)longs,char_ptr,vec_count);   

      evReg.Write (pntr_reg, 0, save_ptr);  	// restore
    }
    break;
    case EVr_CPM_WID:
      {
	dest_reg = TSCLTSA;
	pntr_reg = TSCPMA;

      save_ptr = evReg.Read (pntr_reg, 0);
      evReg.Write (pntr_reg, 0, start_vec);

      EV_ASSERT0 ((EVr_MAX_PATT_SECTOR == 1024), "EVr_MAX_PATT_SECTOR is not 1024 in ev_PT_get_words()");

      int count;
      int data_byte_count = vec_count;  // default value based on 4 vectors per 32 bit word

      EV_ASSERT2 ((vec_count <= buffer_size),
		  "Data size (%d) and vector count (%d) don't match in ev_PT_get_words()", buffer_size, vec_count);
      int32 buff[(EVr_MAX_PATT_SECTOR/4) + 1]; 
      count = (vec_count + 3 + (start_vec & 3)) / 4;	// Each register reads back 4 vectors

      for (ii = 0; ii < count; ii++) {
	  int reg_data = evReg.Read (dest_reg, fmt0_pin); 
	buff[ii] = reg_data;
      }

      if (TR_DEBUG (EV_PT_GET_FLAT, BIT_14, 0)) {
	for (ii = 0; ii< count; ii++) buff[ii] = ((ii+5) << 16) | ii;  // debug code
      }

      char * char_ptr = (char *)buff;
      char_ptr += (start_vec & 0x3); // update the start pointer to the proper vector
      longs = (int32 *) words;    // ** update longs once for each vector, repeat for each pin
      SWAP_4_BYTES_ARRAY((int32 *)buff,count);
      
      memcpy ((char *)longs, char_ptr, data_byte_count);

      evReg.Write (pntr_reg, 0, save_ptr);  	// restore
      }
    break;
    case EVr_CPM_SYNC:
    case EVr_CPM_VXTRIG:  
      {
	dest_reg = CTCCON;
	pntr_reg = CPMPTR;
	int32 trig_resource = -1;
	
	ev_SegmentTrigObj *seg_trig = cxt -> GetSegmentTrigObj (vsegid);  // only the default vsegid
	
	if (seg_trig != NULL) {
	  if (mem_type == EVr_CPM_SYNC) trig_resource = seg_trig -> GetTrigChan (EVST_TRTrigBrd);
	  else trig_resource = seg_trig -> GetTrigChan (EVST_VxTrigBrd);// mem_type == EVr_CPM_VXTRIG
	}
	  save_ptr = evReg.Read (pntr_reg, 0);
	  evReg.Write (pntr_reg, 0, start_vec);

	  EV_ASSERT0 ((EVr_MAX_PATT_SECTOR == 1024), "EVr_MAX_PATT_SECTOR is not 1024 in ev_PT_get_words()");

	  int count;
	  int data_byte_count = vec_count;  // default value based on 4 vectors per 32 bit word

	  EV_ASSERT2 ((vec_count <= buffer_size),
		  "Data size (%d) and vector count (%d) don't match in ev_PT_get_words()", buffer_size, vec_count);
	  int32 buff[(EVr_MAX_PATT_SECTOR/4) + 1]; 
	  count = (vec_count + 3 + (start_vec & 3)) / 4;	// Each register reads back 4 vectors

	  for (ii = 0; ii < count; ii++) {
	    int reg_data = 0;
	    if (trig_resource >= 0) reg_data = evReg.Read (dest_reg, trig_resource); 
	    buff[ii] = reg_data;
	  }

	  if (TR_DEBUG (EV_PT_GET_FLAT, BIT_14, 0)) {
	    for (ii = 0; ii< count; ii++) buff[ii] = ((ii+5) << 16) | ii;  // debug code
	  }
	  
	  char * char_ptr = (char *)buff;
	  char_ptr += (start_vec & 0x3); // update the start pointer to the proper vector
	  longs = (int32 *) words;    // ** update longs once for each vector, repeat for each pin
	  SWAP_4_BYTES_ARRAY((int32 *)buff,count);
      
	  memcpy ((char *)longs, char_ptr, data_byte_count);

	  evReg.Write (pntr_reg, 0, save_ptr);  	// restore	
      }
    break;
    case EVr_CPM_DATA:		       /* CPM micro instruction data*/ 
	EV_ASSERT2 (((vec_count * 2) <= buffer_size),
		    "Data size (%d) and vector count (%d) don't match in ev_PT_get_words()",
		    buffer_size, vec_count);
	shorts = (int16 *) words;

	evReg.Write (IGSTART, 0, start_vec);
	for (ii = 0; ii < vec_count; ii++) {
	    *shorts++ = (int16) (evReg.Read (IGDAT, fmt0_pin) & 0xFFFF);
	}
	break;
    case EVr_CPM_INST:		       /* CPM micro instructions */
	EV_ASSERT2 (((vec_count * 4) <= buffer_size),
		    "Data size (%d) and vector count (%d) don't match in ev_PT_get_words()",
		    buffer_size, vec_count);
	longs = (int32 *) words;
	evReg.Write (IGSTART, 0, start_vec);
	for (ii = 0; ii < vec_count; ii++) {
	    *longs++ = evReg.Read (IGINS, fmt0_pin);
	}
	break;

    case EVr_CPM_ACTION:{	//Action Bus Data
	EV_ASSERT2 (((vec_count * 4) <= buffer_size),
		    "Data size (%d) and vector count (%d) don't match in ev_PT_get_words()",
		    buffer_size, vec_count);
	longs = (int32 *) words;
	ev_tpa_t_set_exec (FALSE);     // auto increment does not work for this memory

	int32 act01_resource = -1;
	int32 act02_resource = -1;
	int32 act03_resource = -1;
	// action bus not supported in multi segment programs yet so use the default vsegid to get the segtrig object.
	ev_SegmentTrigObj *seg_trig = cxt -> GetSegmentTrigObj (vsegid);  // only the default vsegid
	if (seg_trig != NULL) {
	    act01_resource = seg_trig -> GetTrigChan (EVST_Act01TrigBrd);
	    act02_resource = seg_trig -> GetTrigChan (EVST_Act02TrigBrd);
	    act03_resource = seg_trig -> GetTrigChan (EVST_Act03TrigBrd);
	}
	
	for (ii = 0; ii < vec_count; ii++) {
	    // each word has 4 vectors in it. 
	    int32 vec_loc = (start_vec + ii)  & 0x3;
	    int32 shift_offset = 8 * (3 - vec_loc);
	    evReg.Write (CPMPTR, 0, start_vec+ii);

	    int32 a = 0;
	    int32 b = 0;
	    int32 c = 0;	
	    if (act01_resource >= 0) a = ((evReg.Read (CTCCON, act01_resource) >> shift_offset)  & 0xFF);
	    if (act02_resource >= 0) b = (((evReg.Read (CTCCON, act02_resource) >> shift_offset) << 8)  & 0xFF00);
	    if (act03_resource >= 0) c = (((evReg.Read (CTCCON, act03_resource) >> shift_offset)  << 16)& 0xFF0000);
	    *longs++ = (a | b) | c ;    
	}
    }
    break;
    case EVr_DPACM:		       /* CPM micro instructions DPACM data */
	EV_ASSERT2 (((vec_count * 4) <= buffer_size),
		    "Data size (%d) and vector count (%d) don't match in ev_PT_get_words()",
		    buffer_size, vec_count);
	longs = (int32 *) words;
	ev_tpa_t_set_exec (FALSE);     // auto increment does not work for this memory
	for (ii = 0; ii < vec_count; ii++) {
	  evReg.Write (CPMPTR, 0, start_vec+ii);
	  *longs++ = evReg.Read (DPACM, fmt0_pin);
	}
	break;
    case EVr_DPM_INST:
	{
	EV_ASSERT2 ((vec_count <= buffer_size),
		    "Data size (%d) and vector count (%d) don't match in ev_PT_get_words()",
		    buffer_size, vec_count);
      save_ptr = evReg.Read (DPASTR, 0);    	// Save for restore 

      int32 buff0[(EVr_MAX_PATT_SECTOR/4)+2]; 
      int32 buff1[(EVr_MAX_PATT_SECTOR/4)+2]; 
      int count = (vec_count + 3 + (start_vec & 3)) / 4;	// Each register reads back 4 vectors
      evReg.Write (DPASTR, 0, start_vec);
      for (ii = 0; ii < count; ii++) buff0[ii] = evReg.Read (DPAIM0, fmt0_pin);
      evReg.Write (DPASTR, 0, start_vec);
      for (ii = 0; ii < count; ii++) buff1[ii] = evReg.Read (DPAIM1, fmt0_pin);
      
      SWAP_4_BYTES_ARRAY(buff0, count);  // swap data in the buffer for endian issue
      SWAP_4_BYTES_ARRAY(buff1, count);  // swap data in the buffer for endian issue
      
      char * char_ptr0 = (char *)buff0;
      char * char_ptr1 = (char *)buff1;
      char_ptr0 += (start_vec & 0x3); // update the start pointer to the proper vector
      char_ptr1 += (start_vec & 0x3); // update the start pointer to the proper vector
	  shorts = (int16 *) words;
	  for (ii = 0; ii < vec_count; ii++)
	    *shorts++ = ((int) *char_ptr0++ ) | ((((int) *char_ptr1++) <<6) & 0xFC0);
	  
      evReg.Write (DPASTR, 0, save_ptr);  	// restore
	}
	break;
    case EVr_CPM_LOG:	       /* CPM  address log */ //Is this being used anywhere?
          EV_ASSERT2 (((vec_count * 8) <= buffer_size),
		    "Data size (%d) and vector count (%d) don't match in ev_PT_get_words()",
		    buffer_size, vec_count);
	  longs = (int32 *) words;
      ev_tpa_t_set_exec(FALSE);
	  for (ii = 0; ii < vec_count; ii++) {
	    evReg.Write (CPAALP, 0, start_vec);

     // add code here

        start_vec++;
	  }
	  break;
    case EVr_DPM_LOG:		       /* DPM address log */
	EV_ASSERT2 (((vec_count * 4) <= buffer_size),
		    "Data size (%d) and vector count (%d) don't match in ev_PT_get_words()",
		    buffer_size, vec_count);
	longs = (int32 *) words;
	evReg.Write (LGPTR, 0, start_vec);
	*longs++ = start_vec;
	for (ii = 0; ii < vec_count; ii++)
	    *longs++ = evReg.Read (DPMALD, fmt0_pin);
	break;
	
    case EVr_FAIL_COUNT:   /* DS TSEQ fail count memory */
        EV_ASSERT2 (((vec_count * 4) <= buffer_size),
		    "Data size (%d) and vector count (%d) don't match in ev_PT_get_words()",
		    buffer_size, vec_count);
	longs = (int32 *) words;
	ev_tpa_t_set_exec (FALSE);
	for (ii = 0; ii < vec_count; ii++) {
	  evReg.Write (LGPTR, 0, start_vec);
	  *longs++ = evReg.Read (FCNTLD, fmt0_pin);
	  start_vec++;
	}
	break;

    case EVr_WFSRC_SEL:
    {
	/*
	 * buffer_size is the number of bytes in the words array. This reads back the global period source
	 * for the vectors in question. It is used by EVe_ScopeTrigger etic for setting up the
	 * pattern selection of the TSINT scope sync channel. VX250 reads back 4 vectors per word and
	 * VX500 reads back 2 vectors per word.
	 */

        EV_ASSERT2 ((vec_count <= buffer_size),
            "Data size (%d) and vector count (%d) don't match in ev_PT_get_words()",
            buffer_size, vec_count);
	longs = (int32 *) words;
	evReg.Write (TSCPMA, 0, start_vec);
	vec_count = (vec_count + 3) / 4;	/* Each register reads back 4 vectors */
	for (ii = 0; ii < vec_count; ii++) {
            *longs++ = evReg.Read (TSCLTSA, fmt0_pin) & 0xC0C0C0C0;
	}
	
	// Note: No swapping needed for Linux/Solaris since the consumer of this routine accesses the buffer as int32
	break;
    }

    default:
	EV_ASSERT1 (FALSE, "Unsupported memory type (%d) passed to ev_PT_get_words()", mem_type);
	break;
    }
    /* program execute bit to 0 */
    ev_tpa_t_set_exec (FALSE);

    RTTS_TRACE0 (EV_PT_GET_FLAT, "ev_PT_get_words complete");

}

