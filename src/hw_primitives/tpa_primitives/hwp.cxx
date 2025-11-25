/***************************************************************************
	/tmp_mnt/net/ausp3/bl8/sar/hw_primitives/tpa_primitives/s.hwp.cxx

	Copyright (C) Trillium A Division of LTX 1988. Allrights reserved.

	HWP - Hardware Primitives

	Created: Don Organ, November 29, 1988

	Purpose: Provide the software to tester interface. These
		routines send data to, and retrieve data from, the
		tester registers.

	Example:

	Performance:

	Bugs:	None known.

	Limitations & Side effects:

	Coding and Maintenance Information:
		It is intended for these routines to be implemented on
		both the TC and the TPA (the TC version will be RPCs to
		the TPA version).

		At the time of this initial coding, the TPA does not exist
		(it has not been desigend or even been formally specified
		at the functional level). Therefore, this version is to
		provide the anticipated functionality of these routines
		to the RTLS routines, so development may proceed with
		the RTLSs.

		It is intended that, in the future, that these routines
		be implemented (probably as macros) on the TPA, and that
		much of the functionality of each RTLS routine will also
		be moved to the TPA, providing a significant performance
		improvement. This implementation is intended to perform
		at tolerable speeds (we should feel comfortable giving
		customer) while fully supporting the debugging and analysis
		tools required during the NGM development. As these routines
		are recoded as macros (for speed reasons), a hook should be
		left in these macros where, at run-time, a Trillium engineer
		can select these instrumented routines be executed instead
		of the speed optimized macros (of course their will be
		a throughput penalty).

		These routines use the rtls log facility, which is enabled
		by the tr_trace_flags[] (see primitive/rtls_log.c, and
		include/shmem_struct.h).
		

	History:
	  1-24-90 .MED. Removed tr_xxx_b_nc routines as they are not needed.
                        Also moved tr_write and tr_read over here from
			tpa_lib/rpc/tpa_hwp_rw.c. Rewrote routines to add
			calls to calibration routines and calls to catch
			memory system and exception routines. Added two
			calibration routines for ideal calibration values.
	  1-29-90 .MED. Moved test code from here to hwp.ttc to allow use of 
			new make system. Also added ANSI C ifdefs so ANSI calls
			will be used on the TPA.
	  2-23-90 .MMS. Added features to support pin mapping and pin group 
                        expansion of non-linear pin lists.
         04-19-93 .JNN. Modified DS and MM conditional compilation so
                        that the tester specific stuff is local to the
                        function.
         09/16/93 .Neela Modified to run under C++
          4/12/95  vas  Revised to use EV_ALLPIN_WRITE macro
         12/11/96  vas  Removed short register data primitives for Delta Series (SPR LTXtr08407)
	 06-17-97  vas  Revised for improved register R/W handling (SPR LTXtr11584) **
	 02-16-99  vas  Revised for Fusion HF 1024 pins (SPR LTXun02576)
	 02-17-99  vas  Revised tr_write_2TP() to handle instances above 512 (SPR LTXun02576)
	 11-30-04 niraj Moved #define EV_HWP_PIN_LOOP to $ms/include/hwp.h (SPR : 95686)
      
 ***************************************************************************/

#include <stdio.h>
#include <assert.h>
#include <tpa_stage3.h>
#include <tpa_context.h>
#include <ev_stored_state.h>
#include <sys/types.h>
#include <unistd.h>

/* The following are externs used fo dma stuff */
extern int PVME_DMA32_driver; // from RegHandler.cxx
extern int PVME_DMA64_driver; // from RegHandler.cxx

/* The following externs are used for VX4 decompression */
#define EV_DPM_PATTERN_LOAD_BLOCK_SIZE	0xC000	/* 8 pins * 8192 bytes * 4 / 3 / 2  (8 pins for FX2HD)*/
int32 ev_DPMPatLoadAddr = -1;
int32 ev_DPMPatLoadInc  = -1;

/* *****************************************************************************
   Routine: tr_write_b (binary write - primitive front end)
   Purpose: Do pin expansion and call register write routine.
   ***************************************************************************** */

void tr_write_b (reg_names reg_name, int32 pins, int32 value)
{

  RTTS_TRACE3(TR_WRITE_B,"        tr_write_b (%-12s, unit = %-4d, 0x%08X)", reg_info[reg_name].name, pins, value);

  evWrite(reg_name, pins, value);

}				       /* tr_write_b */

/* *****************************************************************************
   Routine: tr_write_f (floating point write - primitive front end)
   Purpose: Pin expansion on calibration / FP to binary call and call of write routine.
   ***************************************************************************** */

void tr_write_f (reg_names reg_name, int32 pins, tr_float_t value, int32 range)
{

  RTTS_TRACE3(TR_WRITE_F,"        tr_write_f (%-12s, unit = %-4d, %g)", reg_info[reg_name].name, pins, value);

  evWrite(reg_name, pins, value, range);
}				       /* tr_write_f */


/* *****************************************************************************
   Routine: ev_write_marker (floating point write of marker - primitive front end)
   Purpose: Pin expansion on calibration / FP to binary call and call of write routine.
   ***************************************************************************** */
inline void EVh_WritePointer (int actual_ts, int pins, int channel_offset = 0) { 
    int32 pin;
    TPAPinIterator Loop (pins);
    while ((pin = Loop.Next()) != TR_NULL_PIN) {
        int32 channel;
        TPASinglePinIterator SLoop(pin);
        while ((channel = SLoop.Next()) != TR_NULL_PIN) {
	    evReg.Write (FATSPTR, channel + channel_offset, EVr_FATSPTR_WP | actual_ts);
	}
    }
}

void ev_write_dr_marker (reg_names reg_name, int32 pins, tr_float_t value, int32 actual_ts)
{

    if (value == TR_NO_FLOAT)
	return;
    TR_DEBUG4 (OINT, BIT_16, 0, "ev_write_dr_marker (%-15s, pins %4d, %g, 0x%X",
	       reg_info[reg_name].name, pins, value, actual_ts);

    int32 binary_value;
    reg_names spare_tg_reg_name = FIRST_REG;
    void (*spare_tg_routine)(reg_names, int32, int32) = NULL;
    int32 (*spare_tg_cal_routine)(reg_names, int32, tr_float_t, int32) = NULL;
    // Only if upper 4 bits have other TG, process it. The 2nd condition is to ensure
    // the Timeset value is valid (between : 0 to 127 and not above that)
    if ((actual_ts & 0xF0000000) && ((actual_ts & 0x0FFFFF80) == 0)) {
	boolean lValidOnHiLow = FALSE;	// Used to be sure that we Split only OnLow/OnHigh and not any other reg_names
	// Map curent OnHigh/OnLow to respective TGs High/Low
	switch (reg_name) {
	    case FATG1_ON_L: reg_name = FATG1_L; lValidOnHiLow = TRUE; break;
	    case FATG2_ON_L: reg_name = FATG2_L; lValidOnHiLow = TRUE; break;
	    case FATG3_ON_L: reg_name = FATG3_L; lValidOnHiLow = TRUE; break;
	    case FATG4_ON_L: reg_name = FATG4_L; lValidOnHiLow = TRUE; break;
	    case FATG1_ON_H: reg_name = FATG1_H; lValidOnHiLow = TRUE; break;
	    case FATG2_ON_H: reg_name = FATG2_H; lValidOnHiLow = TRUE; break;
	    case FATG3_ON_H: reg_name = FATG3_H; lValidOnHiLow = TRUE; break;
	    case FATG4_ON_H: reg_name = FATG4_H; lValidOnHiLow = TRUE; break;
	}
	if (lValidOnHiLow == TRUE) {
	    // Takeout the spare TG number and set ON event on it
	    switch ((actual_ts & 0xF0000000) >> 28) {
		case 1: spare_tg_reg_name = FATG1_ON; break;
		case 2: spare_tg_reg_name = FATG2_ON; break;
		case 3: spare_tg_reg_name = FATG3_ON; break;
		case 4: spare_tg_reg_name = FATG4_ON; break;
	    }
	}
	// Get back original Timeset by masking the upper 4 bits
	actual_ts &= 0x0FFFFFFF;
	// Only if spare TG number was valid, get's its calibration, write routine pointers
	if (spare_tg_reg_name != FIRST_REG) {
	    spare_tg_routine = evReg.GetWritePtr(spare_tg_reg_name);
	    spare_tg_cal_routine = reg_info[spare_tg_reg_name].write_cal;
	}
    }

    int channel_offset = 0;
    // Only if upper BIT27-BIT24 have any bit set, process HS channel mapping.
    // The 2nd condition is to ensure the Timeset value is valid (between : 0 to 127 and not above that)
    if (((actual_ts & 0x0F000000) != 0) && ((actual_ts & 0x00FFFF80) == 0)) {
	switch (actual_ts & 0x0F000000) {
	    case 0x01000000: channel_offset =  2; break;
	    case 0x02000000: channel_offset =  1; break;
	    case 0x04000000: channel_offset =  0; break;
	    case 0x08000000: channel_offset = -1; break;
	} // switch (actual_ts & 0x0F000000)
	// Get back original Timeset by masking the upper 4 bits
	actual_ts &= 0xF0FFFFFF;
    } // if ((actual_ts & 0x0F000000) && ...)

  if (tr_sp->hwp_to_hw) {

    if ((Current_SS_Open != NULL) && (evInStoredState() == TRUE)) { // In a stored state
 
	int t_pin = 0;
	int last_pin = 0;
 
	TPAChannelIterator ch_iter (pins);
 
	int pin_count = 0;
	while ((last_pin = ch_iter.Next ()) != TR_NULL_PIN && pin_count < 2) {
	    pin_count++;
	    t_pin = last_pin;
	}
 
	if (pin_count == 1 ) {
	    t_pin += channel_offset;	// actual tester channel to write is (t_pin + channel_offset)
	    TR_DEBUG4 (OINT, BIT_16, 0, "ev_write_dr_marker SAVE (%-15s, pins %4d, %g, 0x%X",
		       reg_info[reg_name].name, t_pin, value, actual_ts);
	    if ((t_pin >= 0) && (t_pin < PINS_PER_TPA)) {
		evReg.Write (FATSPTR, t_pin, EVr_FATSPTR_WP | actual_ts);
		void (*routine)(reg_names, int32, int32) = evReg.GetWritePtr(reg_name);
		int32 (*cal_routine)(reg_names, int32, tr_float_t, int32) = reg_info[reg_name].write_cal;
		binary_value = cal_routine (reg_name, t_pin, value, actual_ts);
		routine (reg_name, t_pin, binary_value);
		if (spare_tg_reg_name != FIRST_REG) {
		    binary_value = spare_tg_cal_routine (spare_tg_reg_name, t_pin, value, actual_ts);
		    spare_tg_routine (spare_tg_reg_name, t_pin, binary_value);
		}
	    }
	} else {
	    EVh_WritePointer (actual_ts, pins, channel_offset);

	    void (*routine)(reg_names, int32, int32) = evReg.GetWritePtr(reg_name);
	    int32 (*cal_routine)(reg_names, int32, tr_float_t, int32) = reg_info[reg_name].write_cal;
	    EV_HWP_PIN_LOOP ( pins, site, channel, TRUE,
			      {
				  channel += channel_offset;	// actual tester channel to write is (t_pin + channel_offset)
				  binary_value = cal_routine (reg_name, channel, value, actual_ts);
				  routine (reg_name, channel, binary_value);
				  if (spare_tg_reg_name != FIRST_REG) {
				      binary_value = spare_tg_cal_routine (spare_tg_reg_name, channel, value, actual_ts);
				      spare_tg_routine (spare_tg_reg_name, channel, binary_value);
				  }
			      }
			      );
	}
    } else {
	EVh_WritePointer (actual_ts, pins, channel_offset);

	void (*routine)(reg_names, int32, int32) = evReg.GetWritePtr(reg_name);
	int32 (*cal_routine)(reg_names, int32, tr_float_t, int32) = reg_info[reg_name].write_cal;
	EV_HWP_PIN_LOOP ( pins, site, channel, TRUE, 
			  {
			      channel += channel_offset;	// actual tester channel to write is (t_pin + channel_offset)
			      binary_value = cal_routine (reg_name, channel, value, actual_ts);
			      routine (reg_name, channel, binary_value);
			      if (spare_tg_reg_name != FIRST_REG) {
				  binary_value = spare_tg_cal_routine (spare_tg_reg_name, channel, value, actual_ts);
				  spare_tg_routine (spare_tg_reg_name, channel, binary_value);
			      }
			  }
			  );
    }

  } else {
    EVh_WritePointer (actual_ts, pins, channel_offset);

    void (*routine)(reg_names, int32, int32) = evReg.GetWritePtr(reg_name);
    int32 (*cal_routine)(reg_names, int32, tr_float_t, int32) = reg_info[reg_name].write_cal;
    EV_HWP_PIN_LOOP ( pins, site, channel, TRUE, 
		      {
			  channel += channel_offset;	// actual tester channel to write is (t_pin + channel_offset)
			  binary_value = cal_routine (reg_name, channel, value, actual_ts);
			  routine (reg_name, channel, binary_value);
			  if (spare_tg_reg_name != FIRST_REG) {
			      binary_value = spare_tg_cal_routine (spare_tg_reg_name, channel, value, actual_ts);
			      spare_tg_routine (spare_tg_reg_name, channel, binary_value);
			  }
		      }
		      );
  }
}				       /* ev_write_dr_marker */


/**********************************************************************************************/
/*  The HWP read routines.							              */
/**********************************************************************************************/
/**********************************************************************************************/


/* *****************************************************************************
   Routine: tr_read_b
   Purpose: Binary read from tester or CATCH.
   ***************************************************************************** */

int32 tr_read_b (reg_names reg_name, int32 pins)
{
    int32 result = 0;

    result = evReg.Read(reg_name, pins);

    RTTS_TRACE3(TR_READ_B,"        tr_read_b (%-12s, unit = %-4d) = 0x%08X", reg_info[reg_name].name, pins, result);
    return (result);
}				       /* tr_read_b */

/* *****************************************************************************
   Routine: tr_read_f
   Purpose: Calibrated floating point read from tester or CATCH.
   ***************************************************************************** */

tr_float_t tr_read_f (reg_names reg_name, int32 pins, int32 range)
{

    RTTS_TRACE3(TR_READ_F,"        tr_read_f (%-12s, unit = %-4d) range = %d", reg_info[reg_name].name, pins, range);

    tr_float_t result = 0.0;
    evRead(reg_name, evTestCh(pins), result, range);

    RTTS_TRACE3(TR_READ_F,"        tr_read_f (%-12s, unit = %-4d) = %g", reg_info[reg_name].name, pins, result);
    return (result);
}				       /* tr_read_f */





/* *****************************************************************************
   Routine: tr_all_reg_write
   Purpose: Write the same register in all crates.
  

   With the TLBD2 we can write a single register and the TLBD2 will write
   that register in all crates.  With the TPAT, software had to write all crates.
   This function makes a runtime check to see what type of hardware is installed
   and makes the correct call.
    ***************************************************************************** */

void tr_all_reg_write(reg_names reg_name, int32 instance, int32 num_vectors, int32 *data)
{
  int32 dest_addr = 0;
  EVr_PT_CALC_ADDR(dest_addr, reg_name, instance);

  if (tr_sp->hwp_to_hw) {
  // check to see what hardware is installed

    evReg.Write(CBALL, 0, 0x3);		// turn on ALL PIN WRITE
    for(int ii=0; ii<num_vectors; ii++) {
      EVr_PT_WRITE(reg_name, instance, dest_addr, (int)*data++);
    }
    evReg.Write(CBALL, 0, 0x2);		// turn off ALL PIN WRITE  

 } else {
    for(int ii=0; ii<num_vectors; ii++) {
     // let sw interate thru crates
      EVr_PT_ALL_REG_WRITE(reg_name, instance, dest_addr,(int)*data++ ); 
    }
  }
} 

/* *****************************************************************************
   Routine: tr_block_reg_write
   Purpose: Write the same register in all crates.
  
   VX4 does not need to turn on CBALL register ALL-PIN-WRITE BIT.
    ***************************************************************************** */

void tr_block_reg_write(reg_names reg_name, int32 instance, int32 num_vectors, int32 *data)
{
  int32 dest_addr = 0;
  EVr_PT_CALC_ADDR(dest_addr, reg_name, instance);

  for(int ii=0; ii<num_vectors; ii++) {
    EVr_PT_WRITE(reg_name, instance, dest_addr, (int)*data++);
  }
} 


/* *****************************************************************************
   Routine: tr_all_reg_write_same_data
   Purpose: Write the same register in all crates the same data.
  

   With the TLBD2 we can write a single register and the TLBD2 will write
   that register in all crates.  With the TPAT, software had to write all crates.
   This function makes a runtime check to see what type of hardware is installed
   and makes the correct call.
    ***************************************************************************** */

void tr_all_reg_write_same_data(reg_names reg_name, int32 instance, int32 num_vectors, int32 data)
{
  int32 dest_addr = 0;
  EVr_PT_CALC_ADDR(dest_addr, reg_name, instance);
    
  if (tr_sp->hwp_to_hw) {
  // check to see what hardware is installed

    evReg.Write(CBALL, 0, 0x3);		// turn on ALL PIN WRITE
    for(int ii=0; ii<num_vectors; ii++) {
      EVr_PT_WRITE(reg_name, instance, dest_addr, data);
    }
    evReg.Write(CBALL, 0, 0x2);		// turn off ALL PIN WRITE  

  } else {
    for(int ii=0; ii<num_vectors; ii++) {
    // let sw interate thru crates
      EVr_PT_ALL_REG_WRITE(reg_name, instance, dest_addr, data ); 
    }
  }
}

/* *****************************************************************************
   Routine: tr_block_reg_write_same_data
   Purpose: Write the same register in all crates the same data.

   VX4 does not need to turn on CBALL register ALL-PIN-WRITE BIT.
    ***************************************************************************** */

void tr_block_reg_write_same_data(reg_names reg_name, int32 instance, int32 num_vectors, int32 data)
{
  int32 dest_addr = 0;
  EVr_PT_CALC_ADDR(dest_addr, reg_name, instance);
    
  for(int ii=0; ii<num_vectors; ii++) {
    EVr_PT_WRITE(reg_name, instance, dest_addr, data);
  }
} 





// Use by tr_write_decompression to check for status errors
boolean tr_check_for_CBSTAT_error(unsigned32 sts_word)
{

  if((sts_word & EV_DPM_CRC8_CH0_ERROR) || (sts_word & EV_DPM_CRC32_CH0_ERROR) ||
     (sts_word & EV_DPM_CRC8_CH1_ERROR) || (sts_word & EV_DPM_CRC32_CH1_ERROR) ||
     (sts_word & EV_DPM_CRC8_CH2_ERROR) || (sts_word & EV_DPM_CRC32_CH2_ERROR) ||
     (sts_word & EV_DPM_CRC8_CH3_ERROR) || (sts_word & EV_DPM_CRC32_CH3_ERROR) ) {
    return TRUE;
  }
  return FALSE;
}

static int slots[] = {16,  18,  15,  19,  14,  20,  13,  21, 
                      48,  50,  47,  51,  46,  52,  45,  53, 
                      80,  82,  79,  83,  78,  84,  77,  85, 
                      112, 114, 111, 115, 110, 116, 109, 117};
// used by tr_write_decomrepssion to find the pin that didn't decompress
// returns channel that didn't decompress.

unsigned32 tr_find_decomp_error_pin ()
{
    // search all _DCMPSTS4 and _DCMPSTS16 for a fail.
    // stop the search on the first pin that failed.
    int ii = 0;
    volatile unsigned32 sts_word = 0;

    for (ii = 0; ii < PINS_PER_TPA; ii += PINS_PER_PATI) {
	sts_word = evReg.Read (_DCMPSTS4, ii);
	if (tr_check_for_CBSTAT_error(sts_word) == TRUE) {
	    // Found a PEC that didn't decompress
	    // Now find the channel on the PEC
	    int jj = 0;
	    for (jj = 0; jj < PINS_PER_PATI; jj ++) {
		int offset = (sts_word & (0x3 << (jj * 2)));
		if (offset != 0) {
		    unsigned32 chan = EV_DCMPSTS4_BIT | ii | jj;
                    int slot_index = chan / 16;
                    int pin_num = chan % 16;
		    fprintf (stdout, " ERROR1 tr_find_decomp_error_pin: sts_word=0x%08X slot=%d pin=%d\n", sts_word, slots[slot_index], pin_num);
		    return (chan);  // this is the channel number that failed.
		}
	    } 
	}
	// Check _DCMPSTS16
	if ((ii % PINS_PER_PE) == 0) {
	    sts_word = evReg.Read (_DCMPSTS16, ii);
	    if (tr_check_for_CBSTAT_error(sts_word) == TRUE) {
		int slot_index = ii / 16;
		int pin_num = ii % 16;
		fprintf (stdout, " ERROR2 tr_find_decomp_error_pin: sts_word=0x%08X slot=%d pin=%d\n", sts_word, slots[slot_index], pin_num);		    
		unsigned32 chan = EV_DCMPSTS16_BIT | ii;
		return (chan); // return channel and _DCMPSTS16 bit
	    }
	}
    }


    return EV_DCMPSTS_NO_CHAN;  // couldn't find the pin

}


// Use by tr_write_decompression to record status errors
void tr_record_CBSTAT_error(unsigned32 sts_word, int pat_pid, unsigned32 chan)
{
  if (TR_DEBUG (EV_PT_LOAD_VECTORS, BIT_18, FALSE)) {
      // stop here to debug pattern load error
      fprintf (stdout, "tr_record_CBSTAT_error: tpa in while loop.\n");
      int done = 0;
      while (!done) {
	  sleep (5);
	  if (TR_DEBUG (EV_PT_LOAD_VECTORS, BIT_19, FALSE)) {
	      done = 1;
	  }
      }
      fprintf (stdout, "tr_record_CBSTAT_error: tpa to continue on.\n");
  }

  chan = chan;  // compile error;
  unsigned32 error_word = 0;

  if(sts_word & EV_DPM_CRC8_CH0_ERROR)
    error_word |= EV_DPM_CRC8_CH0_ERROR;
  if(sts_word & EV_DPM_CRC32_CH0_ERROR)
    error_word |= EV_DPM_CRC32_CH0_ERROR;
  if(sts_word & EV_DPM_CRC8_CH1_ERROR)
    error_word |= EV_DPM_CRC8_CH1_ERROR;
  if(sts_word & EV_DPM_CRC32_CH1_ERROR)
    error_word |= EV_DPM_CRC32_CH1_ERROR;
  if(sts_word & EV_DPM_CRC8_CH2_ERROR)
    error_word |= EV_DPM_CRC8_CH2_ERROR;
  if(sts_word & EV_DPM_CRC32_CH2_ERROR)
    error_word |= EV_DPM_CRC32_CH2_ERROR;
  if(sts_word & EV_DPM_CRC8_CH3_ERROR)
    error_word |= EV_DPM_CRC8_CH3_ERROR;
  if(sts_word & EV_DPM_CRC32_CH3_ERROR)
    error_word |= EV_DPM_CRC32_CH3_ERROR;  
  EVt_DPR_NAME->TpaToTc = error_word;
  EVt_DPR_NAME->TpaPatPid = pat_pid;
  EVt_DPR_NAME->TpaPatChan = chan;
}

// static variables used by tr_write_decompression
static int cache_lookup_table[PINS_PER_TPA][2048]; // max size cache copy of lookup table
static int cache_lookup_table_size[PINS_PER_TPA];  // holds size of each pins lookup table in 32 bit words.

// static variables used by tr_write_serial_decompression
static int scan_cache_lookup_table[PINS_PER_TPA][64];  // max size cache copy of lookup table (scan words contain 6bits, thus only 64 lookups)
static int scan_cache_lookup_table_size[PINS_PER_TPA]; // holds size of each pins lookup table in 32 bit words.
 

/* *****************************************************************************
   Routine: tr_write_decompression
   Purpose: Write the compressed dpm data to hardware to be decompressed

   t_pin - Tester Channel the data is for.
   start_addr - start address that dpm is written to.
   start_addr_mod - which of 4 vector locations to start the write
   lookupBuffer - buffer that holds the lookup table for this pin.  Is NULL if 
   		  use_cache_lookup_table is TRUE.
   dataBuffer - buffer that holds the compressed data.
   store_cache_lookup_table - boolean to save lookup table here for next block.
   use_cache_lookup_table - boolean that determines whether to use the cache or
   			    use what is downloaded.
   print_debug - used to print out the data being sent to the hardware. It's passed in 
   	         so it only needs to be checked once per block instead of per pin.
  
    ***************************************************************************** */
boolean tr_write_decompression(int32 vsegid, unsigned32 t_pin, unsigned32 start_addr, int start_addr_mod, int lookup_table_size, int num_vec_words, int *LookupBuffer, int *DataBuffer, boolean write_decomp_addr_reg, boolean /*store_cache_lookup_table*/, boolean use_cache_lookup_table, int /*pat_pid*/, boolean print_debug)
{
  //unsigned32 dpm_dest_addr = 0;
  unsigned32 new_addr = 0;
  boolean result = FALSE;

  // PATI hardware

  // If Decompress memory is not allocated, allocate the same
  if ((ev_DPMPatLoadInc == -1) && (ev_DPMPatLoadAddr == -1)) {
    int PloadPid = ev_PT_alloc_internal (vsegid, EVr_DPM, EV_DPM_PATTERN_LOAD_BLOCK_SIZE, TRUE, 4, EVr_LOAD_NONE, EVP_ExecuteNormal);
    if (EVr_VALID_PID (PloadPid)) {
      ev_DPMPatLoadInc = EV_DPM_PATTERN_LOAD_BLOCK_SIZE / 8;
      ev_DPMPatLoadAddr = PatternManagement::GetPidAddr (PloadPid);
    }
  }

   // use EVr_PT_WRITE because it's faster.
  //EVr_PT_CALC_ADDR (dpm_dest_addr, DPCMP, t_pin);

  // Download DPM start address and starting vector to hardware
  unsigned32 cbdpst_word = ((start_addr & 0x1FFFFFFC) | start_addr_mod);

  // Turn EXEC OFF
   if (print_debug) {
     EVr_PT_CALC_ADDR (new_addr, CBALL, 0);
     fprintf(stdout, "0x%08X 0x%08X 0x%08X\n", new_addr, 0, 0x8);
   }
   evReg.Write(CBALL, 0, 0x8); // turn EXEC OFF

  // For VX4 only write the address register once per block.
  if (write_decomp_addr_reg) {
    if (print_debug) {
      EVr_PT_CALC_ADDR (new_addr, DPCAST, 0);
      fprintf(stdout, "0x%08X 0x%08X 0x%08X\n", new_addr, 0, cbdpst_word);
    }
    evReg.Write (DPCAST, 0, cbdpst_word); 
  }
      
  // Download the Lookup Table to hardware.
      
  // write to the GWID Address Register to tell it what location
  // to start downloading the table into
  // 512 locations per pin, 4 pins per pati.
  const int MAX_GWID_SIZE = 1024;  // number of bytes per pin for gwid.
  int gwid_addr_value = (t_pin & (PINS_PER_PATI -1)) * MAX_GWID_SIZE;
  
  if(use_cache_lookup_table == FALSE) {
    // write the LookupBuffer to hardware
    // For VX4 need to write even gwids to FACPM pin2 memory
    // and write odd gwids to FACPM pin3 memory.
    // This needs to be done with EXEC only on when writing pin3

    // More fun...
    // Gwid data comes down in 32 bit words in the following form:
    // D0D1D2D3
    // D4D5D6D7
    // The Gwid data written to FACPM pin2 is:
    // D0D1D4D5
    // The Gwid data written to FACPM pin3 is:
    // D2D3D6D7

    // So the LookupTwizzle and NewLookupBuffer is used to change
    // the order of the Gwid to match what needs to be downloaded.

    static const int MAX_NUM_TWIZZLE = 8;  // need to swizzle every 8 gwids.
    
    static const int LookupTwizzle[MAX_NUM_TWIZZLE] = { 
      0, 1, 4, 5, 2, 3, 6, 7
    };

    tr_assert(lookup_table_size <= MAX_GWID_SIZE);  // make sure buffer is big enough.
    int NewLookupBuffer[MAX_GWID_SIZE];
    int num_lookup_chars = lookup_table_size * 4;  // 4 gwids per 32 bit word
    
    char *LookupBufferPtr = (char *) LookupBuffer;
    char *NewLookupBufferPtr = (char *) NewLookupBuffer;
    
    // Create a new lookup table with the gwids in the correct order
    for(int new_index = 0; new_index < num_lookup_chars; new_index++)
      NewLookupBufferPtr[(new_index & ~(MAX_NUM_TWIZZLE - 1)) + LookupTwizzle[new_index & (MAX_NUM_TWIZZLE - 1)]] = LookupBufferPtr[new_index];

    // swap the bytes for linux machines 
    SWAP_4_BYTES_ARRAY(NewLookupBuffer, lookup_table_size+1);
        
    int new_lookup_table_size = lookup_table_size + (lookup_table_size & 1);  // need to download even number of words.

    // download the gwids
    if (new_lookup_table_size > 2) {
	// Write Chan 2 of gwids and then write channel 3 gwids.
	// This way is more code but for larger table sizes (HFM) this way is faster
	// since I'm not writing the pointer for every set of CPM writes.
	if (print_debug) {
	    EVr_PT_CALC_ADDR (new_addr, CBALL, 0);
	    fprintf(stdout, "0x%08X 0x%08X 0x%08X\n", new_addr, 0, 0xC);
	}
	evReg.Write (CBALL, 0, 0xC);  // Turn EXEC ON.

	if (print_debug) {
	    EVr_PT_CALC_ADDR (new_addr, CPMPTR, 0);
	    fprintf(stdout, "0x%08X 0x%08X 0x%08X\n", new_addr, 0, gwid_addr_value);
	}
	evReg.Write (CPMPTR, 0, gwid_addr_value);

	int lookup_index = 0;
	for(lookup_index = 0; lookup_index < new_lookup_table_size; lookup_index += 2) {
	    if (print_debug) {
		if (lookup_index == 0)
		    EVr_PT_CALC_ADDR (new_addr, FACPM, 0);
		fprintf(stdout, "0x%08X 0x%08X 0x%08X\n", new_addr, (t_pin & ~(PINS_PER_PATI - 1)) + 2, NewLookupBuffer[lookup_index]);
	    }
	    evReg.Write(FACPM, (t_pin & ~(PINS_PER_PATI - 1)) + 2, NewLookupBuffer[lookup_index]); // write even gwid      	
	}

	if (print_debug) {
	    EVr_PT_CALC_ADDR (new_addr, CPMPTR, 0);
	    fprintf(stdout, "0x%08X 0x%08X 0x%08X\n", new_addr, 0, gwid_addr_value);
	}
	evReg.Write (CPMPTR, 0, gwid_addr_value);

	for(lookup_index = 0; lookup_index < new_lookup_table_size; lookup_index += 2) {
	    if (print_debug) {
		if (lookup_index == 0)
		    EVr_PT_CALC_ADDR (new_addr, FACPM, 0);
		fprintf(stdout, "0x%08X 0x%08X 0x%08X\n", new_addr, (t_pin & ~(PINS_PER_PATI - 1)) + 3, NewLookupBuffer[lookup_index + 1]);
	    }
	    evReg.Write(FACPM, (t_pin & ~(PINS_PER_PATI - 1)) + 3, NewLookupBuffer[lookup_index + 1]); // write odd gwid
	}

	if (print_debug) {
	    EVr_PT_CALC_ADDR (new_addr, CBALL, 0);
	    fprintf(stdout, "0x%08X 0x%08X 0x%08X\n", new_addr, 0, 0x8);
	}
	evReg.Write (CBALL, 0, 0x8);  // Turn EXEC OFF.
    }
    else {
	// only 3 tester writes to fill in all the gwids.
	// This way is now special case and has limited use.
	for(int lookup_index = 0; lookup_index < new_lookup_table_size; lookup_index += 2) {
	    evReg.Write (CPMPTR_D2, 0, gwid_addr_value + (lookup_index * 2));
	    evReg.Write(FACPM, (t_pin & ~(PINS_PER_PATI - 1)) + 2, NewLookupBuffer[lookup_index]); // write even gwid
	    evReg.Write(FACPM, (t_pin & ~(PINS_PER_PATI - 1)) + 3, NewLookupBuffer[lookup_index + 1]); // write odd gwid
	}

	if (print_debug) {
	    unsigned32 new_addr1 = 0;
	    unsigned32 new_addr2 = 0;
	    EVr_PT_CALC_ADDR (new_addr1, CPMPTR, 0);
	    EVr_PT_CALC_ADDR (new_addr2, FACPM, 0);
	    for(int lookup_index = 0; lookup_index < new_lookup_table_size; lookup_index += 2) {
		fprintf(stdout, "0x%08X 0x%08X 0x%08X\n", new_addr1, 0, (gwid_addr_value + (lookup_index * 2)));
		fprintf(stdout, "0x%08X 0x%08X 0x%08X\n", new_addr2, (t_pin & ~(PINS_PER_PATI - 1)) + 2, NewLookupBuffer[lookup_index]);
		fprintf(stdout, "0x%08X 0x%08X 0x%08X\n", new_addr2, (t_pin & ~(PINS_PER_PATI - 1)) + 3, NewLookupBuffer[lookup_index + 1]);
	    }
	}
    }
  }

	    
  // need to allocate DPM memory to store DPM comrpessed data.
  // The starting address of the memory is passed to CDPTR
  int32 dpm_load_section = (t_pin & (PINS_PER_PATI - 1));
  if (t_pin >= 512)
      dpm_load_section += PINS_PER_PATI; //use upper 4 sections
  if (print_debug) {
    EVr_PT_CALC_ADDR (new_addr, CDPTR, 0);
    fprintf(stdout, "0x%08X 0x%08X 0x%08X\n", new_addr, t_pin, ev_DPMPatLoadAddr + (dpm_load_section * ev_DPMPatLoadInc));
  }
  evReg.Write(CDPTR, t_pin, ev_DPMPatLoadAddr + (dpm_load_section * ev_DPMPatLoadInc));
 
  // write compressed data to the hardware
  // The compression FIFO is 16Kx32 so an 8k pattern should all fit


  // new PATIQT hardware
    
  for(int vec_count = 0; vec_count < num_vec_words; vec_count++) {
      unsigned32 data_val = DataBuffer[vec_count];
      SWAP_4_BYTES (data_val);
      if (print_debug) {
	  EVr_PT_CALC_ADDR (new_addr, DPCMP, 0);
	  fprintf(stdout, "0x%08X 0x%08X 0x%08X\n", new_addr, t_pin, data_val);
      }
      evReg.Write(DPCMP, t_pin, data_val);
  }
  if (print_debug) {
      EVr_PT_CALC_ADDR (new_addr, _DCMPSTS4, 0);
      fprintf(stdout, "0x%08X 0x%08X 0x%08X\n", new_addr, (t_pin & ~(PINS_PER_PATI - 1)), 0x6000000);
  }
  evReg.Write(_DCMPSTS4, (t_pin & ~(PINS_PER_PATI - 1)), 0x6000000);  // flush cache for patgen

  // Turn EXEC back on 
  if (print_debug) {
    EVr_PT_CALC_ADDR (new_addr, CBALL, 0);
    fprintf(stdout, "0x%08X 0x%08X 0x%08X\n", new_addr, 0, 0xC);
  }
  evReg.Write(CBALL, 0, 0xC); // turn EXEC ON

  return result;
}

/* *****************************************************************************
   Routine: tr_init_cbif_fifo
   Purpose: Clear the CBIF status register and reset the decompression engine.
            This is to be used at the beginning of each pattern block.
  
    ***************************************************************************** */

boolean tr_init_decompression(int pat_pid, boolean print_debug)
{
  //pat_pid;
  boolean result = FALSE;

  // reset DCMPSTS register to clear previous errors.
  unsigned32 new_addr = 0;
  unsigned32 val = 0x1C00;
  if (print_debug) {
      EVr_PT_CALC_ADDR (new_addr, DCMPSTS, 0);
      fprintf(stdout, "0x%08X 0x%08X 0x%08X\n", new_addr, 0, val);
  }
  evReg.Write(DCMPSTS, 0, val);
  
  return result;
}


/* *****************************************************************************
   Routine: tr_decompression_complete
   Purpose: Wait for the decompression engine to complete and the fifo to empty
            This is used at the end of each pattern block.
  
    ***************************************************************************** */

boolean tr_wait_decompression_complete(boolean print_debug, unsigned32 start_addr, int pat_pid)
{

  static const tr_float_t time_to_wait = 100e-6;  // wait 100 us  

  boolean result = FALSE;

  // after all pins have been loaded then start decompression.
  // stay here until all decompression has finished
  
  unsigned32 new_addr = 0;

  // Turn OFF EXEC
  evReg.Write (CBALL, 0, 0x8);

  // write CPMPTR to 0 so expansion starts at 0.
  if (print_debug) {
    EVr_PT_CALC_ADDR (new_addr, CPMPTR, 0);
    fprintf(stdout, "0x%08X 0x%08X 0x%08X\n", new_addr, 0, 0);
  }
  evReg.Write(CPMPTR, 0, 0);

  // write sts to start decompression
  if (print_debug) {
    EVr_PT_CALC_ADDR (new_addr, DCMPSTS, 0);
    fprintf(stdout, "0x%08X 0x%08X 0x%08X\n", new_addr, 0, 0x500);
  }
  evReg.Write(DCMPSTS, 0, 0x500);
    
  // wait 10us before checking if done
  ev_delay(time_to_wait);
  volatile unsigned32 sts_word = evReg.Read(DCMPSTS, 0);
  if (tr_sp->hwp_to_hw == 0)
    sts_word = 0;	// let sim work
  while((sts_word & EV_DPM_DECOMP_IN_PROGRESS) == EV_DPM_DECOMP_IN_PROGRESS) {
    // wait for decompression to finish
    if(tr_check_for_CBSTAT_error(sts_word)) {
      // error occurred
      unsigned32 chan = tr_find_decomp_error_pin();
      int slot_index = chan / 16;
      int pin_num = chan % 16;
      fprintf(stdout, "ERROR1 tr_decompression_complete: sts_word=0x%08X start_addr=%d slot=%d pin=%d\n", sts_word, start_addr, slots[slot_index], pin_num);
      tr_record_CBSTAT_error(sts_word, pat_pid, chan);
      result = TRUE;
      break;
    }
    ev_delay(time_to_wait);
    sts_word = evReg.Read(DCMPSTS, 0);
  }

  // check status one more time for errors
  if ((result == FALSE) && (tr_check_for_CBSTAT_error(sts_word))) {
    // error occurred
    unsigned32 chan = tr_find_decomp_error_pin();
    int slot_index = chan / 16;
    int pin_num = chan % 16;
    fprintf(stdout, "ERROR2 tr_decompression_complete: sts_word=0x%08X start_addr=%d slot=%d pin=%d\n", sts_word, start_addr, slots[slot_index], pin_num);
    tr_record_CBSTAT_error(sts_word, pat_pid, chan);
    result = TRUE;
  }
  
  // Turn EXEC ON
  evReg.Write (CBALL, 0, 0xC);

  return result;
}


//--------------------------------------------------------------------------------------------------------------------------------------------

static int32 pin_cards_used;
static int32 scan_pin_card_used;



 static int8 translated_gwid[8] = { 0, 1, 4, 5, 0x10, 0x11, 0x14, 0x15 };

extern unsigned8 EVP_REVXORLU[];  // defined in ev_hfm_support.cxx
extern unsigned8 EVP_XORLU[];  // defined in ev_hfm_support.cxx

#if defined(TPA)

void ev_MSD_SSId::
DebugDump (FILE *fp, int indent)
{
    if (fp == NULL) {
	fp = stderr;
    }
    if (fp != NULL) {
	fprintf (fp, "%sDebugDump of ev_MSD_SSId:\n", ev_Indent (indent));
	int NumMsdIds = MSD_SSId_Array.LargestDefined () + 1;
	fprintf (fp, "%sTotal number of ev_MSD_SSId = %d (Format : MsdId : #, [SiteNr #] = ss_id #)\n", ev_Indent (indent + 1), NumMsdIds);
	VIntArray **array = MSD_SSId_Array.GetArray ();
	if (array != NULL) {
	    for (int ii = 0; ii < NumMsdIds; ii++) {
		if (array[ii] != NULL) {
		    int* ssid_array = array[ii]->GetArray ();
		    if (ssid_array != NULL) {
			int NumSSIds = array[ii]->LargestDefined () + 1;
			fprintf (fp, "%sMsdId : %d", ev_Indent (indent + 2), ii);
			for (int jj = 0; jj < NumSSIds; jj++) {
			    fprintf (fp, ", [%2d] = %3d", jj + 1, ssid_array[jj]);
			}
			fprintf (fp, "\n");
		    }
		}
	    }
	}
    }
}

#endif
