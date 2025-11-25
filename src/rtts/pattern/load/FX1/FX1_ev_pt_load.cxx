/* *****************************************************************************
    Copyright (C) LTX 1990.  All rights reserved.

    File:

    Created:  Mark Deome,  Date 11-26-90

    Purpose: RTTS routine for ev_PT_load_vectors.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
       06-17-97  vas  Revised for improved register R/W handling (SPR LTXtr11584)
       11-06-97  vas  Revised for Delta NT (SPR LTXtr13916)
       07-14-98  vas  Fixed upper 256 pin memory load (SPR LTXsj21968)
       07-15-98  vas  Revised to use EVr_PT_ALL_REG_WRITE to write upper 256 pins (SPR LTXsj21968)
       10-19-98  niro Resolving the Diag problem, which resulted because of this
                      file got merged-in, and not DNT_PatternExec.cxx.


      03-15-2000 GLT  Added code to dump micro-instruction register data. This code
                      is only enabled when the file is compiled with the -DDUMP_UINST
                      flag.
       05-22-00  vas  Revised call of ev_PT_get_words() for VX500 (SPR LTXun1606)
       05-26-00  vas  Revised Scope Sync memory for VX500 (SPR LTXun1606)
       06-14-00  vas  Revised CPM X1 to load upper half word for VX500 (SPR LTXun1606)
       12-01-00  jcp  Added tsint_num to ev_PT_get_words (SPR LTXun14655).
       05-15-01  jcp  Added tr_all_reg_write in place of EVr_PT_ALL_REG_WRITE.
       10-31-01  jcp  Add VX4 stuff.  Type 9 instructions as well as some other instructions
       		      are not used or have been removed from the parser.  The code to execute
		      those instructions remain.  For VX4 the type 9 was not carried over.

   ***************************************************************************** */
#include "reg_exceptions.h"
#include "tpa_bus.h"
#include <byteswap.h>
//#include <etic/EVe_Utilities.hxx>
#include <ApgPins.hxx>
#include <set>
#include <alloca.h>
#include <PinSupport.h>

#define EVr_FAST_WRITE(reg, inst, val)		(evReg.Write (reg, inst, val))
#define EVr_DPM_PTR	DPASTR
using namespace UTL;

/* ***************************************************************************** */


// Include EV_Attr.hxx for enumeration EVP_ExecutionMode.



void 
ev_PT_load_VX6_APG_uinst(int32 start_addr, struct ev_pattern_levels_rpc *ptr, reg_names dest_reg, int16* x_inst, int16* y_inst, int16* z_inst, int16* d_inst, int32* write_buff, int num_words)
{
  // For VX6 the APGINS (dest_reg) register takes X, Y, Z, and D data for 2 vectors per register.
  // This function concatonates the data together and then writes it to the register.
  // APGINS is a global register.  Write it once and it goes to all instances.

  // Some of the micor instructins are not implemented.  GTV and the HLx commands are not.
  // The micro instructions that take data are not implemented.
  int ii = 0;
  int local_num_vecs = 0;
  int32 dest_addr = 0;
  int16 *buff =(int16 *) write_buff;
  // memset (buff,  0, num_words);

  // setup CPM Address and caluclate data address
  evReg.Write(CPMPTR_APG, 0, start_addr);
  EVr_PT_CALC_ADDR (dest_addr, dest_reg, 0);

  // Modify the data of local buffer from the instr buffer passed in
  // check exec_mode and then choose how to iterate through instructions.
  // This is cheaper than checking mode for each instruction which is why 
  // the for loop is duplicated in the if exec_mode instead of the 
  // if exec_mode inside the for loop.

  // Check if the start is modulo 2.
  int start_mod = start_addr % 2;

  // if we start non mod 2 then do a read modify write
  // otherwise just pack the data into data words
  if(start_mod) {
    // do read_modify_write of the data
    // want the upper 16 bits of the data for vector0
    evReg.Write(CPMPTR_APG, 0, start_addr);
    buff[local_num_vecs++] = (EVr_PT_READ(dest_reg, 0, dest_addr) >> 16); 
  }

  if (ptr -> exec_mode >= EVP_ExecuteDVM) {
    // X2 mode (2 vectors per register)
    // The data is packed 2 instructions per 16 bits
    for (ii = 0; (ii < ptr -> num_vecs); ii++) { 
      unsigned16 x0_inst_local = 0;
      unsigned16 y0_inst_local = 0;
      unsigned16 z0_inst_local = 0;
      unsigned16 d0_inst_local = 0;
      unsigned16 x1_inst_local = 0;
      unsigned16 y1_inst_local = 0;
      unsigned16 z1_inst_local = 0;
      unsigned16 d1_inst_local = 0;

      // move the upper 8 bits of the instruction to 1_inst_local
      // and the lower 8 bits of the instruction to 0_inst_local
      if(x_inst != NULL) {
	x1_inst_local = (char)(x_inst[ii] >> 8);
	x1_inst_local &= 0xF;
	x0_inst_local = (char)x_inst[ii];
	x0_inst_local &= 0xF;
      }
      if(y_inst != NULL) {
	y1_inst_local = (char)(y_inst[ii] >> 8);
	y1_inst_local &= 0xF;
	y0_inst_local = (char)y_inst[ii];
	y0_inst_local &= 0xF;
      }
      if(z_inst != NULL) {
	z1_inst_local = (char)(z_inst[ii] >> 8);
	z1_inst_local &= 0xF;
	z0_inst_local = (char)z_inst[ii];
	z0_inst_local &= 0xF;
      }
      if(d_inst != NULL) {
	d1_inst_local = (char)(d_inst[ii] >> 8);
	d1_inst_local &= 0xF;
	d0_inst_local = (char)d_inst[ii];
	d0_inst_local &= 0xF;
      }

      // concatonate the instructions into 1 word
      buff[local_num_vecs] =  (x0_inst_local << 12);
      buff[local_num_vecs] |= (y0_inst_local << 8);
      buff[local_num_vecs] |= (z0_inst_local << 4);
      buff[local_num_vecs] |= (d0_inst_local);
      local_num_vecs ++;
      buff[local_num_vecs] =  (x1_inst_local << 12);
      buff[local_num_vecs] |= (y1_inst_local << 8);
      buff[local_num_vecs] |= (z1_inst_local << 4);
      buff[local_num_vecs] |= (d1_inst_local);
      local_num_vecs ++;
    }
  }
  else {
    // normal mode
    // The data is packed 1 instruction per 16 bits
    for (ii = 0; (ii < ptr -> num_vecs); ii++) { 
      unsigned16 x0_inst_local = 0;
      unsigned16 y0_inst_local = 0;
      unsigned16 z0_inst_local = 0;
      unsigned16 d0_inst_local = 0;

      // move the instruction to 0_inst_local
      if(x_inst != NULL) {
	x0_inst_local = (char)x_inst[ii];
	x0_inst_local &= 0xF;
      }
      if(y_inst != NULL) {
	y0_inst_local = (char)y_inst[ii];
	y0_inst_local &= 0xF;
      }
      if(z_inst != NULL) {
	z0_inst_local = (char)z_inst[ii];
	z0_inst_local &= 0xF;
      }
      if(d_inst != NULL) {
	d0_inst_local = (char)d_inst[ii];
	d0_inst_local &= 0xF;
      }

      // concatonate the instructions into 1 word
      buff[local_num_vecs] =  (x0_inst_local << 12);
      buff[local_num_vecs] |= (y0_inst_local << 8);
      buff[local_num_vecs] |= (z0_inst_local << 4);
      buff[local_num_vecs] |= (d0_inst_local);
      local_num_vecs ++;
    }    
  }

  // if we end on non mod 2 then we need to read_modify_write 
  // the last part of the APG data of the last word
  // if start_addr is odd, the end_addr should comes from num_words
  // not from local_num_vecs
  int end_addr = start_addr + num_words;
  if(end_addr % 2) {
    evReg.Write(CPMPTR_APG, 0, end_addr);
    buff[local_num_vecs++] = EVr_PT_READ(dest_reg, 0, dest_addr);
  }
  
  int total_apg_words = local_num_vecs / 2;  // get the number of words to write to the hardware

  TR_DEBUG4(APG_SELECT, BIT_5, 0, "ptr->num_vecs=%d num_words=%d local_num_vecs=%d total_apg_words=%d\n", ptr->num_vecs, num_words, local_num_vecs, total_apg_words);  //jp

  evReg.Write (TTMODE, 0, TPA_AM_EXEC | TPA_A_EXEC);      // Auto Incr On

  // write the data from local buf to APGINS
  evReg.Write(CPMPTR_APG, 0, start_addr);
  TR_DEBUG2(APG_SELECT, BIT_5, 0, "Write APGINS: CPMPTR_APG = 0x%08X, dest_addr = 0x%08X", start_addr, dest_addr);
  for(ii = 0; ii < total_apg_words; ii++) {
    // Calculate CPMPTR_APG data for TR_DEBUG message
    unsigned32 CPMPTR_APG_DATA = (start_addr + (ii * 2)) & ~1;
    SWAP_2_SHORTS(*write_buff);

    TR_DEBUG3 (APG_SELECT, BIT_5, 0, "Write APGINS: address=0x%08X, write_buff[%d] = 0x%08X", CPMPTR_APG_DATA, ii, *write_buff);
    EVr_PT_WRITE (dest_reg, 0, dest_addr, *write_buff++);
  }

  evReg.Write (TTMODE, 0, TPA_AM_EXEC);       // Auto Incr Off
      
}

void
ev_PT_load_FX1_flog(int32 start_addr, struct ev_pattern_levels_rpc *ptr, int16 * flog_buff, int32 num_words)
{

  boolean dvm = (ptr->exec_mode >= EVP_ExecuteDVM);
  int dvm_offset = (dvm) ? 2 : 1;
  

  unsigned16 local_start_addr = (start_addr / 4) * 4;  // local_start_addr at % 4 address boundary
  unsigned16 local_num_words  = num_words * dvm_offset; // So we can adjust if needed.
  unsigned16 buffidx          = 0;                     // Index into flog_buff
  unsigned32 lctccon;                                  // CTCCON register
  int16      local_flog_buff[4] = {0,0,0,0};           // Used only when num_words < num_rmw
  int16 *    flog_buff_ptr = flog_buff;                // Point to flog_buff or local_flog_buff

  if(0 == num_words) return;  // Nothing to do

  int  cball = evReg.Read(CBALL, 0);	// save state
  // Turn on write all so we write to all CTCCON registers
  evReg.Write(CBALL, 0, 0x3);


  int vindex = 0;
  if(start_addr % 4) {                                 // start_addr not on % 4 boundary
    unsigned16 num_rmw = 4 - (start_addr % 4);         // number of ctccon segs to write to
    unsigned16 actual_wr = num_rmw;                    // We may adjust this based on num_words

    // Get the first CTCCON value which we need to rmw (read modify write)
    evReg.Write(CPMPTR, 0, local_start_addr);
    lctccon = evReg.Read(CTCCON, 0);

    //  Process the special case where the number of writes requested is less than the number
    // of remaining writes in a ctccon word
    if(num_words < num_rmw) {
      actual_wr = num_words;                           // Don't write more than we have in flog_buff
      
      // Prepare local_flog_buff 
      memcpy(local_flog_buff, flog_buff, (num_words * sizeof(int16)));
      flog_buff_ptr = local_flog_buff;
    }

    // We want to write to RCV_3 (and potentially 2 & 1) of the CTCCON register based on start address
    // +--+--------+--+--------+--+--------+--+--------+--+--------+--+--------+--+--------+--+--------+
    // |R0| SND_0  |S0| RCV_0  |R1| SND_1  |S1| RCV_1  |R2| SND_2  |S2| RCV_2  |R3| SND_3  |S3| RCV_3  |
    // +-----------+-----------+-----------+-----------+-----------+-----------+-----------+-----------+

    int16 flog;
    switch(num_rmw) {
      // The lack of breaks between cases is intentional
    case 3:
      lctccon &= ~0x00070000;
      flog = (flog_buff_ptr[buffidx]) & 0x7;
      lctccon |= flog << 16;

      // in dvm mode each entry in flog_buff contains flog for even and odd vector
      if (dvm == FALSE || vindex%2== 1)	buffidx++;
      vindex++;
    case 2:
      lctccon &= ~0x00000700;
      if (dvm == FALSE)
	flog = flog_buff_ptr[buffidx];
      else
	{
	  // In DVM mode the flog for even vectors comes from bits 0, and the flog for the odd vector comes from bit 8
	  flog = (vindex %2 == 0) ? (flog_buff_ptr[buffidx] & 0x7) : ((flog_buff_ptr[buffidx] >>8) & 0x7);
	}
      lctccon |= (flog << 8);
      
      if (dvm == FALSE || vindex%2== 1) buffidx++;
      vindex++;
    case 1:
      lctccon &= ~0x00000007;
      if (dvm == FALSE)
	flog = flog_buff_ptr[buffidx];
      else
	{
	  // In DVM mode the flog for even vectors comes from bits 0, and the flog for the odd vector comes from bit 8
	  flog = (vindex %2 == 0) ? (flog_buff_ptr[buffidx] & 0x7) : ((flog_buff_ptr[buffidx] >>8) & 0x7);
	}

      if (dvm == FALSE || vindex%2== 1) buffidx++;
      vindex++;

      lctccon |= flog;
      break;
    }
    evReg.Write(CPMPTR, 0, local_start_addr);
    evReg.Write(CTCCON, 0, lctccon);             // Write back the modified ctccon value
    // Advance local_start_addr to the first full write location
    local_start_addr += 4;
    local_num_words -= actual_wr;
    if (dvm == FALSE) buffidx++;
    vindex++;
  }

  // Now program all the full ctccon words
  for(; local_num_words >= 4; local_start_addr += 4, local_num_words -= 4) {
    lctccon = 0;

    if (dvm == FALSE) {
      lctccon |= (flog_buff[buffidx++] & 0x7) << 24;     // RCV_1
      lctccon |= (flog_buff[buffidx++] & 0x7) << 16;     // RCV_1
      lctccon |= (flog_buff[buffidx++] & 0x7) <<  8;     // RCV_2
      lctccon |= (flog_buff[buffidx++] & 0x7);           // RCV_3
    }
    else {

	// In DVM mode the flog for even vectors comes from bits 0, and the flog for the odd vector comes from bit 8
      int16 flog = 0;
      flog = (vindex %2 == 0) ? (flog_buff_ptr[buffidx] & 0x7) : ((flog_buff_ptr[buffidx] >>8) & 0x7);
      lctccon |= (flog << 24);     // RCV_0
      if (vindex%2== 1) buffidx++;
      vindex++;

      flog = (vindex %2 == 0) ? (flog_buff_ptr[buffidx] & 0x7) : ((flog_buff_ptr[buffidx] >>8) & 0x7);
      lctccon |= (flog << 16);     // RCV_1
      if (vindex%2== 1) buffidx++;
      vindex++;
      
      flog = (vindex %2 == 0) ? (flog_buff_ptr[buffidx] & 0x7) : ((flog_buff_ptr[buffidx] >>8) & 0x7);
      lctccon |= (flog << 8);     // RCV_2
      if (vindex%2== 1) buffidx++;
      vindex++;


      flog = (vindex %2 == 0) ? (flog_buff_ptr[buffidx] & 0x7) : ((flog_buff_ptr[buffidx] >>8) & 0x7);
      lctccon |= flog;     // RCV_3
      if (vindex%2== 1) buffidx++;
      vindex++;
    }


    evReg.Write(CPMPTR, 0, local_start_addr);
    evReg.Write(CTCCON, 0, lctccon);
  }

  // Now handle any partial writes caused by a non % 4 end address
  if(0 < local_num_words) {
    lctccon = 0;

    if (dvm == FALSE) {
      lctccon |= (flog_buff[buffidx] & 0x7) << 24;                            // RCV_0
      if(1 < local_num_words) lctccon |= (flog_buff[buffidx] & 0x7) << 16;   // RCV_1
      if(2 < local_num_words) lctccon |= (flog_buff[buffidx] & 0x7) <<  8;   // RCV_2
    }
    else {
      // In DVM mode the flog for even vectors comes from bits 0, and the flog for the odd vector comes from bit 8
      int16 flog = 0;
      flog = (vindex %2 == 0) ? (flog_buff_ptr[buffidx] & 0x7) : ((flog_buff_ptr[buffidx] >>8) & 0x7);
      lctccon |= (flog << 24);     // RCV_0
      if (vindex%2== 1) buffidx++;
      vindex++;

      if (1 < local_num_words) {
	flog = (vindex %2 == 0) ? (flog_buff_ptr[buffidx] & 0x7) : ((flog_buff_ptr[buffidx] >>8) & 0x7);
	lctccon |= (flog << 16);     // RCV_1
	if (vindex%2== 1) buffidx++;
	vindex++;
      }
      
      if (2 < local_num_words) {
	flog = (vindex %2 == 0) ? (flog_buff_ptr[buffidx] & 0x7) : ((flog_buff_ptr[buffidx] >>8) & 0x7);
	lctccon |= (flog << 8);     // RCV_2
	if (vindex%2== 1) buffidx++;
	vindex++;
      }

    }

    evReg.Write(CPMPTR, 0, local_start_addr);
    evReg.Write(CTCCON, 0, lctccon);
  }

  // 0x2 turns off write all
  evReg.Write(CBALL, 0, 0x2 | cball);		// restore state
}

/* ***************************************************************************** */
#define PGID_MASK(pgid) (pgid & 0x0fffffff)
#define CTRL_REF_ID_TYPE(type) ((type & 0xf0000000) >> 28)
// Need a better way of defining these, these are enumerated values in DspControlRefId.hxx
#define CTRL_REF_ID_TYPE_DSP_SEND      (0)
#define CTRL_REF_ID_TYPE_REGISTER_SEND (1)
#define CTRL_REF_ID_TYPE_CAPTURE       (2)
#define CTRL_REF_ID_TYPE_DIGRF3G       (3)

void
ev_PT_load_DSP_Ctrl(int32 start_addr, 
		    int32* next_buff, 
		    int, // next_buff_size, 
		    int32* hold_buff, 
		    int, // hold_buff_size, 
		    int32* start_buff,
		    int, // start_buff_size,
		    int32* begin_buff,
		    int, // begin_buff_size,
		    int32* end_buff,
		    int, // end_buff_size,
		    int32 * ctrl_ref_buff, 
		    int ctrl_ref_size,
		    int num_vecs)
{

  // Note: the data in the next_buff, hold_buff, start_buff, and end_buff arrays can contain any number of
  //       dsp control refrences. If the vector contains 30 or less local dsp control refs the
  //       buffer element will contain 30 bit elements where set bits represent the local dsp
  //       controlref id value. This value is used to index the ctrl_ref_buff to get the pgid.
  //       If the vector contains more than 30 local dsp control refs, the bit 31 will be set
  //       which means there is extended data, bits 0 to 29  will contain the number of 32 bits
  //       words that are needed to represent the largest local control refid. The following
  //       words contain the bits for all the elements required. For example if a vector had
  //       a local control refid of 44, the first word in the buffer for that vector would 
  //       contain  0x80000002 (extended, 2 elements), the next two words would be 0x0 (bits 0-31)
  //       and (bits 32-63) 0x00001000.

  // start_addr    - The first vector address of the pattern
  // next_buff     - A array of  32-bit masks (possibly more than one per vector) set bits represent indexes into ctrl_ref_buff
  // next_buff_size- The number of elements in the next buff array (not always one elemnt per vector)
  // hold_buff     - A array of  32-bit masks (possibly more than one per vector) set bits represent indexes into ctrl_ref_buff
  // hold_buff_size- The number of elements in the hold buff array (not always one elemnt per vector)
  // start_buff     - A array of  32-bit masks (possibly more than one per vector) set bits represent indexes into ctrl_ref_buff
  // start_buff_size- The number of elements in the hold buff array (not always one elemnt per vector)
  // begin_buff     - A array of  32-bit masks (possibly more than one per vector) set bits represent indexes into ctrl_ref_buff
  // begin_buff_size- The number of elements in the hold buff array (not always one elemnt per vector)
  // end_buff     - A array of  32-bit masks (possibly more than one per vector) set bits represent indexes into ctrl_ref_buff
  // end_buff_size- The number of elements in the hold buff array (not always one elemnt per vector)
  // ctrl_ref_buff - An array of pgids + control info in the upper 4 bits
  // ctrl_ref_size - The number of elements in the ctrl_ref_buff array (num local control refs).

  int CtrlRefIdx;

  unsigned32 apgins_value = 0;
  unsigned32 ctccon_value = 0;

  int next_index = 0;
  int hold_index = 0;
  int start_index = 0;
  int begin_index = 0;
  int end_index = 0;

  VBitArray* nextused = NULL;
  VBitArray* holdused = NULL;
  VBitArray* startused = NULL;
  VBitArray* beginused = NULL;
  VBitArray* endused = NULL;

  for(int cur_vec = 0; cur_vec < num_vecs; ++cur_vec) {

    int   nextused1  = next_buff[next_index];
    int32 holdused1  = hold_buff[hold_index];
    int32 startused1 = start_buff[start_index];
    int32 beginused1   = begin_buff[begin_index];
    int32 endused1   = end_buff[end_index];

    // If this vector contains no next, hold, start, or end instructions, continue
    if((0 == nextused1) && (0 == holdused1) && (0 == startused1) && (0 == beginused1) && (0 == endused1)) {
	next_index++;
	hold_index++;
	start_index++;
	begin_index++;
	end_index++;
	continue;
    }


    // create VBitArray for each of the next buffers data.
    if (nextused1 & EVP_EXTEND_BIT)
      {
	nextused = new VBitArray(&next_buff[next_index+1], (nextused1&EVP_NUM_ELEMENTS_MASK));
	next_index += (nextused1&EVP_NUM_ELEMENTS_MASK) +1;  // point to the next vectors data
      }
    else
      {
	nextused = new VBitArray(&nextused1, 1);
	next_index++; // point to the next vectors data
      }


    // create VBitArray for each of the hold buffers data.
    if (holdused1 & EVP_EXTEND_BIT)
      {
	holdused = new VBitArray(&hold_buff[hold_index+1], (holdused1&EVP_NUM_ELEMENTS_MASK));
	hold_index += (holdused1&EVP_NUM_ELEMENTS_MASK) +1;  // point to the hold vectors data
      }
    else
      {
	holdused = new VBitArray(&holdused1, 1);
	hold_index++; // point to the hold vectors data
      }

    // create VBitArray for each of the start buffers data.
    if (startused1 & EVP_EXTEND_BIT)
      {
	startused = new VBitArray(&start_buff[start_index+1], (startused1&EVP_NUM_ELEMENTS_MASK));
	start_index += (startused1&EVP_NUM_ELEMENTS_MASK) +1;  // point to the start vectors data
      }
    else
      {
	startused = new VBitArray(&startused1, 1);
	start_index++; // point to the start vectors data
      }


    // create VBitArray for each of the end buffers data.
    if (beginused1 & EVP_EXTEND_BIT)
      {
	beginused = new VBitArray(&begin_buff[begin_index+1], (beginused1&EVP_NUM_ELEMENTS_MASK));
	begin_index += (beginused1&EVP_NUM_ELEMENTS_MASK) +1;  // point to the begin vectors data
      }
    else
      {
	beginused = new VBitArray(&beginused1, 1);
	begin_index++; // point to the end vectors data
      }

    // create VBitArray for each of the end buffers data.
    if (endused1 & EVP_EXTEND_BIT)
      {
	endused = new VBitArray(&end_buff[end_index+1], (endused1&EVP_NUM_ELEMENTS_MASK));
	end_index += (endused1&EVP_NUM_ELEMENTS_MASK) +1;  // point to the start vectors data
      }
    else
      {
	endused = new VBitArray(&endused1, 1);
	end_index++; // point to the end vectors data
      }



    for(CtrlRefIdx = 0; CtrlRefIdx < ctrl_ref_size; ++CtrlRefIdx) {
      int CtrlRefIdxMask = 0x1 << CtrlRefIdx;

      EV_Pgid pgroup(PGID_MASK(ctrl_ref_buff[CtrlRefIdx]));
      PinML pinMLPins = UTL_GetPinMLFromPgid(pgroup);
      utl_IPinML ipins = UTL_GetInternalPinML(pinMLPins);

      // This section is for DSP Send
      // The FX2 PatGen in 32 pin mode supports DSP send uInstructions through LLAINC, not APGINS. But APGINS is not
      // there for the FX1 PatGen. APGINS works fine for FX2 in 16 pin mode though so it can be handled either way.
      if(CTRL_REF_ID_TYPE(ctrl_ref_buff[CtrlRefIdx]) == CTRL_REF_ID_TYPE_DSP_SEND) {
	if (nextused->GetBit(CtrlRefIdx)) {    // The current vector uses the current CtrlRefId for Next instructions

	  evReg.Write (CPMPTR, 0, start_addr + cur_vec);


	  for ( SiteIter si = LoadedSites.Begin(); !si.End(); ++si ) {
	      for ( utl_IPinMLIter pinItr = ipins.Begin(*si); !pinItr.End(); pinItr++ ) {
		  const utl_PinSRec& pinRec = (*pinItr);
		  unsigned int t_pin = pinRec.GetInstance();
		  
		  if ((t_pin >= 0) && (t_pin < PINS_PER_TPA)) {
		      bool In8PinMode = (ev_conf.FXSlot32ModeChanMap[(t_pin/PINS_PER_PE) & FX1_32PEC_MASK]);
		      apgins_value = (In8PinMode) ? evReg.Read (_LLAINC4, t_pin & ~0x3) : evReg.Read (_APGINS4, (t_pin & ~0x3));

		      // set increment bit for channel 0
		      unsigned32 v0_inc_bit = 0x00010000;
		      if ((t_pin & 0x2) > 0)
			  // set increment bit for channel 2
			  v0_inc_bit = 0x00020000;
		      
		      apgins_value |= (v0_inc_bit >> ((cur_vec & 0x1) << 4));
		      // Write the modified vale back to hardware
		      if (In8PinMode) 
			  evReg.Write (_LLAINC4, t_pin & ~0x3, apgins_value);
		      else
			  evReg.Write (_APGINS4, (t_pin & ~0x3), apgins_value);
		  }
	      }
	  }
	}

	if (holdused->GetBit(CtrlRefIdx)) {    // The current vector uses the current CtrlRefId for Hold instructions

	  evReg.Write (CPMPTR, 0, start_addr + cur_vec);

	  for ( SiteIter si = LoadedSites.Begin(); !si.End(); ++si ) {
	      for ( utl_IPinMLIter pinItr = ipins.Begin(*si); !pinItr.End(); pinItr++ ) {
		  const utl_PinSRec& pinRec = (*pinItr);
		  unsigned int t_pin = pinRec.GetInstance();
		  
		  if ((t_pin >= 0) && (t_pin < PINS_PER_TPA)) {
		      bool In8PinMode = (ev_conf.FXSlot32ModeChanMap[(t_pin/PINS_PER_PE) & FX1_32PEC_MASK]);
		      apgins_value = (In8PinMode) ? evReg.Read (_LLAINC4, t_pin & ~0x3) : evReg.Read (_APGINS4, (t_pin & ~0x3));
		      
		      // set increment bit for channel 0
		      unsigned32 v0_inc_bit = 0x00010000;
		      if ((t_pin & 0x2) > 0)
			  // set increment bit for channel 2
			  v0_inc_bit = 0x00020000;
		      
		      apgins_value &= ~(v0_inc_bit >> ((cur_vec & 0x1) << 4));
		      // Write the modified vale back to hardware
		      if (In8PinMode) 
			  evReg.Write (_LLAINC4, t_pin & ~0x3, apgins_value);
		      else
			  evReg.Write (_APGINS4, (t_pin & ~0x3), apgins_value);
		  }
	      }
	  }
	}
      }

      // This section is for register send and capture, both program different nibbles in ctccon.
      // At this time only CPM memory regsend and capture are supported.  In the future we may also 
      // add support for DPM.
      if(CTRL_REF_ID_TYPE(ctrl_ref_buff[CtrlRefIdx]) == CTRL_REF_ID_TYPE_CAPTURE || CTRL_REF_ID_TYPE(ctrl_ref_buff[CtrlRefIdx]) == CTRL_REF_ID_TYPE_DIGRF3G) {

	// Only continue if one of the refs matches the ctrl ref mask
	if((nextused->GetBit(CtrlRefIdx) == FALSE) && (holdused->GetBit(CtrlRefIdx) == FALSE) && (startused->GetBit(CtrlRefIdx) == FALSE) &&
	   (beginused->GetBit(CtrlRefIdx) == FALSE) && (endused->GetBit(CtrlRefIdx) == FALSE)) {
	  continue;
	}
	const int32 ctccon_mask_vals[4]  = { 0x07000000, 0x00070000, 0x00000700, 0x00000007 };
	const int32 ctccon_next_vals[4]  = { 0x01000000, 0x00010000, 0x00000100, 0x00000001 };
	const int32 ctccon_hold_vals[4]  = { 0x00000000, 0x00000000, 0x00000000, 0x00000000 };
	const int32 ctccon_start_vals[4] = { 0x02000000, 0x00020000, 0x00000200, 0x00000002 };
	const int32 ctccon_end_vals[4]  =  { 0x03000000, 0x00030000, 0x00000300, 0x00000003 };

	int32 ctccon_mask = ctccon_mask_vals[((start_addr + cur_vec) % 4)];
	int32 ctccon_bits = 0;

	int xxxx = EV_MAX_CPM_SIZE;

	for ( SiteIter si = LoadedSites.Begin(); !si.End(); ++si ) {
	    for ( utl_IPinMLIter pinItr = ipins.Begin(*si); !pinItr.End(); pinItr++ ) {
		const utl_PinSRec& pinRec = (*pinItr);
		unsigned int t_pin = pinRec.GetInstance();
		
		if((t_pin >= 0) && (t_pin < PINS_PER_TPA)) {
		    evReg.Write (CPMPTR, 0, ((start_addr + cur_vec) & 0x1ffc));
		    ctccon_value = evReg.Read(CTCCON, t_pin);
		    
		    if(nextused->GetBit(CtrlRefIdx)) {    // The current vector uses the current CtrlRefId for Next instructions
			ctccon_bits = ctccon_next_vals[((start_addr + cur_vec) % 4)];
		    }
		    if(holdused->GetBit(CtrlRefIdx)) {    // The current vector uses the current CtrlRefId for Hold instructions
			ctccon_bits = ctccon_hold_vals[((start_addr + cur_vec) % 4)];
		    }
		    if(startused->GetBit(CtrlRefIdx)) {    // The current vector uses the current CtrlRefId for Start instructions
			ctccon_bits = ctccon_start_vals[((start_addr + cur_vec) % 4)];
		    }
		    
		    if(beginused->GetBit(CtrlRefIdx)) {    
			// The current vector uses the current CtrlRefId for Start instructions 
			// Begin is programed the same as Start
			ctccon_bits = ctccon_start_vals[((start_addr + cur_vec) % 4)];
		    }
		    
		    if(endused->GetBit(CtrlRefIdx)) {    // The current vector uses the current CtrlRefId for End instructions
			ctccon_bits = ctccon_end_vals[((start_addr + cur_vec) % 4)];
		    }
		    
		    ctccon_value &= ~ctccon_mask;
		    ctccon_value |= ctccon_bits;
		    evReg.Write(CTCCON, t_pin, ctccon_value);
		}
	    }
	}
      } //  End Capture

      if(CTRL_REF_ID_TYPE(ctrl_ref_buff[CtrlRefIdx]) == CTRL_REF_ID_TYPE_REGISTER_SEND) {

	// Only continue if one of the refs matches the ctrl ref mask
	if((nextused->GetBit(CtrlRefIdx) == FALSE) && (holdused->GetBit(CtrlRefIdx) == FALSE) && (startused->GetBit(CtrlRefIdx) == FALSE)) {
	  continue;
	}
	const int32 ctccon_mask_vals[4]  = { 0x70000000, 0x00700000, 0x00007000, 0x00000070 };
	const int32 ctccon_next_vals[4]  = { 0x10000000, 0x00100000, 0x00001000, 0x00000010 };
	const int32 ctccon_hold_vals[4]  = { 0x00000000, 0x00000000, 0x00000000, 0x00000000 };
	const int32 ctccon_start_vals[4] = { 0x20000000, 0x00200000, 0x00002000, 0x00000020 };
	int32 ctccon_mask = ctccon_mask_vals[((start_addr + cur_vec) % 4)];
	int32 ctccon_bits = 0;

	int xxxx = EV_MAX_CPM_SIZE;

	for ( SiteIter si = LoadedSites.Begin(); !si.End(); ++si ) {
	    for ( utl_IPinMLIter pinItr = ipins.Begin(*si); !pinItr.End(); pinItr++ ) {
		const utl_PinSRec& pinRec = (*pinItr);
		unsigned int t_pin = pinRec.GetInstance();
		
		if((t_pin >= 0) && (t_pin < PINS_PER_TPA)) {
		    evReg.Write (CPMPTR, 0, ((start_addr + cur_vec) & 0x1ffc));
		    ctccon_value = evReg.Read(CTCCON, t_pin);
		    
		    if(nextused->GetBit(CtrlRefIdx)) {    // The current vector uses the current CtrlRefId for Next instructions
			ctccon_bits = ctccon_next_vals[((start_addr + cur_vec) % 4)];
		    }
		    if(holdused->GetBit(CtrlRefIdx)) {    // The current vector uses the current CtrlRefId for Hold instructions
			ctccon_bits = ctccon_hold_vals[((start_addr + cur_vec) % 4)];
		    }
		    if(startused->GetBit(CtrlRefIdx)) {    // The current vector uses the current CtrlRefId for Start instructions
			ctccon_bits = ctccon_start_vals[((start_addr + cur_vec) % 4)];
		    }
		    
		    ctccon_value &= ~ctccon_mask;
		    ctccon_value |= ctccon_bits;
		    evReg.Write(CTCCON, t_pin, ctccon_value);
		}
	    }
	}
      } // End Register Send
    }


    delete nextused;
    delete holdused;
    delete startused;
    delete beginused;
    delete endused;
  }
}

/* ***************************************************************************** */

void
ev_PT_load_uinst (int32 start_addr, struct ev_pattern_levels_rpc *ptr, unsigned char *Data)
{

#if defined (DUMP_UINST)
  printf ("Start of pattern micro instruction load\n");
#endif
    int32 current_vsegid = EVr_PT_INVALID_VSEGID;

    if ((EVr_VALID_PID (ptr -> pid)) && (cxt -> GpidArray [ptr -> pid] != 0)) {
	/* its CPM pattern */
	GpidObject::CacheOidForPostProcess (start_addr, ptr -> num_vecs, ptr -> pid, current_vsegid);
    }
    int ii;
    boolean CPM_inst = FALSE;
    boolean DPM_inst = FALSE;
    //boolean APG_inst = FALSE;
    int32   p_type;
    int32 fpin = cxt -> FLMYRes;
    
    if (ptr -> pid == -1)
       p_type = ptr -> p_type;
    else
       p_type = PatternManagement::GetPidType (ptr -> pid);
    
    switch (p_type) {	/* calculate destination registers */
    case EVr_DPM:
    case EVr_EFM:
	DPM_inst = TRUE;
	break;
    case EVr_APG:
	//APG_inst = TRUE;
	break;
    case EVr_CPM:
        CPM_inst = true;
	break;
    default:
	EV_ASSERT1 (FALSE, "Unsupported pattern type (%d) used in ev_PT_load_vectors()",
		    p_type);
	break;
    }

    boolean scan_block = (boolean)((ptr->flags & evP_ScanBlock) == evP_ScanBlock);
    boolean in_scan_chain = (boolean)((ptr->flags & evP_InScanChain) == evP_InScanChain);

    //int32 dest_addr = 0;
    if (DPM_inst) {		       /* process DPM uinst */


#define DPAIM0_MASK 	0x3F
#define DPAIM1_MASK 	0xFC0
#define DPAIM1_SHIFT 	0x6

	int16 *inst = (int16 *)Data;
        int16 *ins_data = (int16 *)inst;


	/*
	 * 1) The SHD or RPT counts are broken up into two register (DPAIM0 and DPAIM1).
	 * 2) We need to perform read-modify-write on the starting and ending addresses. This is because each
	 *    register read and write touches 4 vectors and there are no write protect bits available.
	 * 3) Intermediate buffers for data manipulations are declared and casted to char arrays for convinience
	 *    in indexing. Since each vector resides in byte boundary within DPAIM0 and DPAIM1 registers.
	 * Note: Another (maybe better due to the computing power on TC) approach is to align up the vectors up 
	 * in the TC before sending down to the TPA. However, it means that the TC needs to know the place where 
	 * the pattern is loaded in order to properly align the data into the correct mod 4 vector position.
	 */
        int32 start_loc = start_addr / 4;                       // Since auto increment is on, the hardware adjusts
                                                                // the pointer on a mod 4 boundary per increment.
        int32 end_addr = start_addr + (ptr -> num_vecs * ((ptr->exec_mode >= EVP_ExecuteDVM) ? 2 : 1)) - 1;
        int32 stop_loc = end_addr / 4;
        int32 mod_4_num_vecs = stop_loc - start_loc + 1;

	// Clear DPMOS support for this block of vectors
	Global_DpmosArray.RemoveBkgndVectorAddress (ptr->pid, start_addr, end_addr);
	Global_DpmosArray. RemoveScanChainData (ptr->pid, start_addr, end_addr);

	// Clear DPREC register for non DPRO patterns 
	// unless loading a HFM (High Frequency Mode) KAP (Keep Alive Pattern).  
	// The DPRO patterns are loaded thru the DigitalReceive etic.
	// This part just clears the DPREC memory for DPM Patterns.

	boolean hfm_kap = (boolean)((ptr->flags & evP_InHfmKap) == evP_InHfmKap);
	if (!hfm_kap) {
	    evReg.Write (DPASTR, 0, start_addr);
	    tr_all_reg_write_same_data (DPREC, 0, mod_4_num_vecs, 0);
	}


	// Setup memory pointer to end address.

#if defined (DUMP_UINST)
	printf ("DPASTR %d\n", start_addr);			// Setup memory pointer to start address.
#endif	
	evReg.Write (DPASTR, 0, start_addr);			// Setup memory pointer to start address.
 	int32 old_start_data = evReg.Read (DPAIM0, 0);		// Read the old data in the start address area.
	SWAP_4_BYTES( old_start_data );
	evReg.Write (DPASTR, 0, end_addr);			// Setup memory pointer to end address.
 	int32 old_end_data = evReg.Read (DPAIM0, 0);		// Read the old data in the end address area.
	SWAP_4_BYTES( old_end_data );
	int32 num_words = mod_4_num_vecs;

        int32 *write_buff = new int[num_words];
	char *buff = (char *)write_buff;
	memset (buff, (char) 0, num_words * sizeof(int32));
	int32 buff_idx = 0;
	char *old_data = (char *) &old_start_data;
	int32 num_old_data = (start_addr % 4);			// Number of old data to preserve.
	for (ii = 0; ii < num_old_data; ii++) {			// Need to preserve old data right before the start address
	    buff[buff_idx] = old_data[ii];
	    buff_idx++;						// that are on the mod 4 boundary. 
	}							// Note that vector 0 starts from LSBs.

	// Keep track of cycles for this block
	int cycle_cnt = Global_DpmosArray.GetScanBlockStartCount (ptr->pid, start_addr);
	if (in_scan_chain)
	  // remove the entry that was used to get the cycle count, the last vector in the block
	  // is stored so the cycle count can be determined in the next block. If we are still in
	  // a scan chain we don't want the vec addr and count of the last vector in the previous
	  // block to stop this scan chain we only want to use it to get the count and then remove
	  // it from the list.
	  Global_DpmosArray. RemoveLastScanChainData (ptr->pid, start_addr-1);
	  
	boolean scan_chain = in_scan_chain;
	for (ii = 0; ii < ptr -> num_vecs; ii++) {		// Copy in new repeat or shift counts.

	    // DPMOS Calculations for BKGND vector and cycle count
	    if (inst[ii] == EVp_DPMOS_INSTR) {				// Background vector for DPMOS
		Global_DpmosArray.StuffBkgndVectorAddress (ptr->pid, start_addr + ii);
		inst[ii] = 2047;  // Put in the instruction for DPMOS BKGND vector.
	    }
	    else if (inst[ii] & (DPAIM0_MASK | DPAIM1_MASK)) {
		// RPT or SHD count
		cycle_cnt++;
		int32 add_count = Global_DpmosArray.GetUsrRepeatCount (inst[ii] & 0x7FF);
		if ((inst[ii] >> 10) & 0x20) {
		    // SHD so add the count after sending down beginning of scan
		    if (scan_chain == FALSE) {
			Global_DpmosArray.StuffScanChainData (ptr->pid, start_addr + ii, cycle_cnt);
			scan_chain = TRUE;
		    }
		}
		else { // not a scan chain
		    scan_chain = FALSE;
		}
		cycle_cnt += add_count;
	    }
	    else {  // normal vector no RPT or SHD
		cycle_cnt++;
		scan_chain = FALSE;
	    }
	    
	    // store count for last vector of the block so we can get the count for the
	    // first vector of the next block
	    if ((ii == (ptr -> num_vecs) -1)) { //  Store the last vector of the block as well
	      Global_DpmosArray.StuffScanChainData (ptr->pid, start_addr + ii, cycle_cnt);
	    }		
	    
	    // Done with DPMOS calculating information		
		
	    buff[buff_idx] = inst[ii] & DPAIM0_MASK;
	    buff_idx++;
	    if (ptr->exec_mode >= EVP_ExecuteDVM) {
		// Put the same repeat value for the 2nd vector (B-Cycle)
		buff[buff_idx] = inst[ii] & DPAIM0_MASK;
		buff_idx++;
	    }
	}
	if (((end_addr + 1) % 4) != 0) {
	    old_data = (char *) &old_end_data;
	    for (ii = (end_addr + 1) % 4; ii < 4; ii++) {
		buff[buff_idx] = old_data[ii];
		buff_idx++;					// Preserve old data right after the end address that
	    }							// are on the mod 4 boundary.
	}
	tr_assert (buff_idx <= (num_words * 4));
	
	int32 *write_idx = write_buff;
	evReg.Write (DPASTR, 0, start_addr);			// Reset memory pointer.

	SWAP_4_BYTES_ARRAY(write_buff, mod_4_num_vecs);
	tr_block_reg_write(DPAIM0, 0, mod_4_num_vecs, write_idx); // write all DPAIM0 regs
        
#if defined (DUMP_UINST)
	printf ("\n");			// Setup memory pointer to start address.
	printf ("DPASTR %d\n", start_addr);			// Setup memory pointer to start address.
#endif
	evReg.Write (DPASTR, 0, start_addr);			// Setup memory pointer to start address.
 	old_start_data = evReg.Read (DPAIM1, 0);		// Read the old data in the start address area.
	SWAP_4_BYTES( old_start_data );
	evReg.Write (DPASTR, 0, end_addr);			// Setup memory pointer to end address.
 	old_end_data = evReg.Read (DPAIM1, 0);			// Read the old data in the end address area.
	SWAP_4_BYTES( old_end_data );
	memset (buff, (char) 0, num_words * sizeof(int32));
	buff_idx = 0;
	old_data = (char *) &old_start_data;
	num_old_data = (start_addr % 4);			// Number of old data to preserve.
	for (ii = 0; ii < num_old_data; ii++) {		// Need to preserve old data right before the start address
	    buff[buff_idx] = old_data[ii];			
	    buff_idx++;						// that are on the mod 4 boundary. 
	}							// Note that vector 0 starts from LSBs.
	for (ii = 0; ii < ptr -> num_vecs; ii++) {		// Copy in new repeat or shift counts.
	    buff[buff_idx] = ((inst[ii] & DPAIM1_MASK) >> DPAIM1_SHIFT)
		| ((inst[ii] >> 10) & 0x20);    // Instruction bit. Either RPT or SHD. Bit position defined
                                                // in DNT_DPM_MicroInstr::Load.
	    buff_idx++;
	    if (ptr->exec_mode >= EVP_ExecuteDVM) {
		// Put the same repeat value & SHD flag for the 2nd vector (B-Cycle)
		buff[buff_idx] = ((inst[ii] & DPAIM1_MASK) >> DPAIM1_SHIFT)
		    | ((inst[ii] >> 10) & 0x20);    // Instruction bit. Either RPT or SHD. Bit position defined
                                                    // in DNT_DPM_MicroInstr::Load.
		buff_idx++;
	    }
	}
	if (((end_addr + 1) % 4) != 0) {
	    old_data = (char *) &old_end_data;
	    for (ii =  ((end_addr + 1) % 4); ii < 4; ii++) {
		buff[buff_idx] = old_data[ii];			
		    buff_idx++;					// Preserve old data right after the end address that
	    }							// are on the mod 4 boundary.
	}
	tr_assert (buff_idx <= (num_words * 4));
	
	write_idx = write_buff;
	evReg.Write (DPASTR, 0, start_addr);			// Reset memory pointer.

	SWAP_4_BYTES_ARRAY(write_buff, mod_4_num_vecs);
	tr_block_reg_write(DPAIM1, 0, mod_4_num_vecs, write_idx); // write all DAPIM1 regs

	/*
	 * The following set up the DPM memory of the TSINT scope sync channel. It is done here since we need
	 * to react to the TR micro instruction for setting up the scope trigger. The scope sync channel is
	 * loaded with data 0 except for the vectors with the TR instruction where a 1 is loaded.
	 */
	/*
	 * For VX500/VX4/VX6 DPM Period LTSA Memory is 4 vectors per word.  
	 * TR can run at full rate.  The instruction is cpatured with DVM and SVM in the same byte.
	 * Need to get all old vector data and OR in sync data.
	 */

	int local_num_vecs = (ptr->exec_mode >= EVP_ExecuteDVM) ? (ptr -> num_vecs) * 2 : (ptr -> num_vecs);

	char *trig_inst = (char *) (Data + (ptr -> num_vecs * sizeof (int16)));

	// check if TR commands can be supported with this tester configuration and test program
	// Only if TR commands commands can be supported then load the hardware.
	int32 tr_resource = -1;
	if (ptr->tr_resource >= 0) {
	    tr_resource = ptr -> tr_resource;
	}
	
	int pin_resource = tr_resource;
	if (hfm_kap) { // SPR128247 "HFM FOM Regcap fails after keep alive pattern"
	    pin_resource = 0;
	    int physical_segment_id = cxt -> GetPhysicalSegmentId(current_vsegid);
	    if (physical_segment_id != -1) {
		pin_resource = cxt -> GetSegmentMasterPin(physical_segment_id);
	    }
	}
	
	if (pin_resource >= 0) {
#if defined (DUMP_UINST)
	    printf ("\n");			// Setup memory pointer to start address.
	    printf ("TSDPSTR %d\n", start_addr);			// Setup memory pointer to start address.
#endif
	    evReg.Write (DPASTR, 0, start_addr);			// Setup memory pointer to start address.
	    old_start_data = evReg.Read (DPREC, pin_resource);		// Read the old data in the start address area.
	    SWAP_4_BYTES( old_start_data );
	    evReg.Write (DPASTR, 0, end_addr);			// Setup memory pointer to end address.
	    old_end_data = evReg.Read (DPREC, pin_resource);			// Read the old data in the end address area.
	    SWAP_4_BYTES( old_end_data );

	    memset (buff, (char) 0, num_words * sizeof(int32));
	    buff_idx = 0;
	    old_data = (char *) &old_start_data;
	    num_old_data = (start_addr % 4);			// Number of old data to preserve.
	    for (ii = 0; ii < num_old_data; ii++) {		// Need to preserve old data right before the start address
		buff[buff_idx] = old_data[ii];
		buff_idx++;						// that are on the mod 4 boundary. 
	    }							// Note that vector 0 starts from LSBs.
	    
	    // For FX1 DVM can only have TR on even vectors.
	    for (ii = 0; ii < local_num_vecs; ii++) {		// Copy in TR instruction.
		if (ptr->exec_mode >= EVP_ExecuteDVM) {
		    if (hfm_kap) {
			buff[buff_idx] = 0x8;
			buff_idx++;
			ii++;
			buff[buff_idx] = 0x8;
			buff_idx++;
		    }
		    else {
			buff[buff_idx] = ((trig_inst[ii >> 1] & 0x11) > 0) ? 0x20 : 0; // Program BIT_5 for TR bit if either vector has TR
			buff_idx++;
			ii++;
			buff[buff_idx] = 0; // program the odd vector to 0
			buff_idx++;
		    }
		}
		else { // SVM Mode
		    buff[buff_idx] = ((trig_inst[ii] & 0x1) == 0x1) ? 0x20 : 0x0;  // Program BIT_5 for TR bit.
		    buff_idx++;
		}
	    }
	    if (((end_addr + 1) % 4) != 0) {
		old_data = (char *) &old_end_data;
		for (ii = ((end_addr + 1) % 4); ii < 4; ii++) {
		    buff[buff_idx] = old_data[ii];
		    buff_idx++;						// Preserve old data right after the end address that
		}
	    }							// are on the mod 4 boundary.
	    tr_assert (buff_idx <= (num_words * 4));
	
	    write_idx = write_buff;

	    evReg.Write (DPASTR, 0, start_addr);			// Reset memory pointer.
	    SWAP_4_BYTES_ARRAY(write_buff, mod_4_num_vecs);
	    if (hfm_kap) {
		evReg.Write (CBALL, 0, 3);
	    }
	    tr_block_reg_write(DPREC, pin_resource, mod_4_num_vecs, write_idx); // write all TSDSCSN regs
	    if (hfm_kap) {
		evReg.Write (CBALL, 0, 2);
	    }
	} // if (pin_resource >= 0)


  	if (fpin >= 0) {
	    evReg.Write (EVr_DPM_PTR, fpin, start_addr);		// Reset memory pointer.
 	    old_start_data = evReg.Read (FADPM, fpin);			// Read the old data in the start area.
	    SWAP_4_BYTES( old_start_data );
	    evReg.Write (EVr_DPM_PTR, fpin, end_addr);			// Reset memory pointer.
 	    old_end_data = evReg.Read (FADPM, fpin);			// Read the old data in the end area.
	    SWAP_4_BYTES( old_end_data );
	    memset (buff, (char) 0, num_words * sizeof(int32));
	    buff_idx = 0;
	    old_data = (char *) &old_start_data;
	    num_old_data = (start_addr % 4);			// Number of old data to preserve.
	    
	    if (scan_block == FALSE) {
		for (ii = 0; ii < num_old_data; ii++) {		// Need to preserve old data right before the start address
		    buff[buff_idx] = old_data[ii];
		    buff_idx++;						// that are on the mod 4 boundary. 
		}							// Note that vector 0 starts from LSBs.
		for (ii = 0; ii < ptr -> num_vecs; ii++) {		// Copy in new repeat or shift counts.
		    buff[buff_idx] = (trig_inst[ii] & 8) ? 1 : 0;
		    buff_idx++;
		    if (ptr->exec_mode >= EVP_ExecuteDVM) {
			// Put the same trigger event in the 2nd vector (B-Cycle)
			buff[buff_idx] = (trig_inst[ii] & 0x80) ? 1 : 0;
			buff_idx++;
		    }
		}
		if (((end_addr + 1) % 4) != 0) {
		    old_data = (char *) &old_end_data;
		    for (ii = ((end_addr + 1) % 4); ii < 4; ii++) {
			buff[buff_idx] = old_data[ii];
			buff_idx++;						// Preserve old data right after the end address that
		    }
		}
	    }							// are on the mod 4 boundary.
	
	    else {
		// scan block so read all of DPM
		// if there's an SHD uinst then preserve DPM
		int jj = 0;
		ii = 0;
		for (jj = 0; jj < num_old_data; jj++) {		// Need to preserve old data right before the start address
		    buff[buff_idx] = old_data[jj];
		    buff_idx++;					// that are on the mod 4 boundary. 
		}							// Note that vector 0 starts from LSBs.
		for (jj = num_old_data; jj < 4; jj++) {
		    // Now fill in new data based on SHD instruction
		    if ((inst[ii] & 0x8000) == 0x8000) {	// SHD Instruction
			buff[buff_idx] = old_data[jj];
		    }
		    else {
			buff[buff_idx] = ((trig_inst[ii] & 8) ? 1 : 0) | ((trig_inst[ii] & 0x80) ? 8 : 0); 
		    }
		    ii++;
		    buff_idx ++;
		}

		// Now for 4 vectors at a time
		jj = 0;
		int next_addr = start_addr + 4 - num_old_data;
		evReg.Write (EVr_DPM_PTR, fpin, next_addr);	// Setup memory pointer to start address.
		for (; ii < ptr -> num_vecs; ii++) {		// Copy in new repeat or shift counts.
		    if ((jj & 0x3) == 0) {
			old_start_data = evReg.Read(FADPM, fpin);
			SWAP_4_BYTES( old_start_data );
			old_data = (char *)&old_start_data;
		    }
		    if ((inst[ii] & 0x8000) == 0x8000) {	// SHD Instruction
			buff[buff_idx] = old_data[jj & 0x3];
		    }
		    else {
			buff[buff_idx] = ((trig_inst[ii] & 8) ? 1 : 0) | ((trig_inst[ii] & 0x80) ? 8 : 0);
		    }
		    buff_idx++;
		    jj++;
		}

		// finish the last word
		if (((start_addr + ptr -> num_vecs) % 4) != 0) {
		    old_data = (char *) &old_end_data;
		    for (ii = ((start_addr + ptr -> num_vecs) % 4); ii < 4; ii++) {
			buff[buff_idx] = old_data[ii];
			buff_idx++;						// Preserve old data right after the end address that
		    }
		}
	    }

	    write_idx = write_buff;
	    evReg.Write (EVr_DPM_PTR, fpin, start_addr);	// Reset memory pointer.

	    SWAP_4_BYTES_ARRAY(write_buff, mod_4_num_vecs);
	    evReg.Write (TTMODE, 0, TPA_AM_EXEC | TPA_A_EXEC);          // auto increment on
	    tr_block_reg_write(FADPM, fpin, mod_4_num_vecs, write_idx); // write memlog pin dpm data
	    evReg.Write (TTMODE, 0, TPA_AM_EXEC);                       // auto increment off
	}

	delete[] write_buff;

    }

    if (CPM_inst) {
	
      int *inst = (int *)Data;
      inst += ptr->num_vecs;  // skip ingins values
      int16* igdat_values = (int16*)inst;
      int16* inst_data = igdat_values;
      inst_data +=  ptr->num_vecs;  // skip indat values
      if (( (size_t)inst_data % 4) != 0)                        // 32_to_64_porting
	inst_data++; // adjust pointer for padding
      inst = (int *)inst_data;
      inst += ptr->num_vecs;  // skip Type3 data values


      // ev_PT_load_FX1_flog loads the hardware FLMY flog data into CTCCON memory.
      // FLOG micro instruction needs to be loaded into all CTCCON memory first.
      // Then Scope Trigger Data is loaded into the selected PEC Board's CTCCON memory.
      // That's why the below block is moved to here from APG block.
      
      int16 *partial_load_data = (int16 *)inst + ptr ->num_vecs;
      if (( (size_t)partial_load_data % 4) != 0)                        // 32_to_64_porting
	partial_load_data++; // adjust pointer for padding
      int partial_load = *(int*)partial_load_data;
      int32 *tr_boardids = NULL;
      int16 *t5_inst = NULL;
      int16 *t5b_inst = NULL;
      int16 *t6_inst = NULL;
      int16 *t7_inst = NULL;
      int16 *t7b_inst = NULL;
      int16 *t8_inst = NULL;
      int16 *t8b_inst = NULL;
      int16 *t9_inst = NULL;
      int16 *t5_inst_data = NULL;
      int16 *t6_inst_data = NULL;
      int16 *type9_enable = NULL;
      int16 *flog_buff = NULL;
      int32 *dsp_next_buff = NULL;
      int dvm_mult = (ptr->exec_mode >= EVP_ExecuteDVM) ? 2 : 1;
      
      int num_tr_boardids = 0;
      int next_buff_size  = 0;
      int32 *dsp_hold_buff = NULL;
      int hold_buff_size = 0;
      int32 *dsp_start_buff = NULL; 
      int32 *dsp_begin_buff = NULL;
      int32 *dsp_end_buff = NULL;
      int start_buff_size = 0;
      int begin_buff_size = 0;
      int end_buff_size = 0;
      int dsp_ctrl_ref_size = 0; 
      int32 *dsp_ctrl_ref_buff = NULL;
      
      
      if (partial_load == FALSE)
	{
	  tr_boardids = ((int32*)partial_load_data) +1;
	  num_tr_boardids = *tr_boardids;
	  tr_boardids++; // point to the begining of the tr_boardids
	  
	  int32* t5_start = tr_boardids + num_tr_boardids;
	  t5_inst = (int16 *)t5_start;
	  t5b_inst = (int16 *)t5_inst + ptr -> num_vecs;
	  t6_inst = (int16 *)t5b_inst + ptr -> num_vecs;
	  t7_inst = (int16 *)t6_inst + ptr -> num_vecs;
	  t7b_inst = (int16 *)t7_inst + ptr -> num_vecs;
	  t8_inst = (int16 *)t7b_inst + ptr -> num_vecs;
	  t8b_inst = (int16 *)t8_inst + ptr -> num_vecs;
	  t9_inst = (int16 *)t8b_inst + ptr -> num_vecs;
	  t5_inst_data = (int16 *)t9_inst + ptr -> num_vecs;
	  t6_inst_data = (int16 *)t5_inst_data + ptr -> num_vecs;
	  type9_enable = (int16 *)t6_inst_data + ptr ->num_vecs;
	  flog_buff = (int16 *)type9_enable + 1;
	  //int pad = (0 != (int)flog_buff / 4) ? 2 : 0;
	  dsp_next_buff = (int32 *)((int16 *) flog_buff + ptr ->num_vecs);
	  
	  if(0 != ((size_t)dsp_next_buff % 4)) dsp_next_buff = (int32 *) (((int16 *)dsp_next_buff) + 1);   // 32_to_64_porting
	  next_buff_size  = *dsp_next_buff;
	  dsp_next_buff++; // point to the begining of the dsp_next_buffer;
	  
	  dsp_hold_buff = (int32 *)dsp_next_buff +  next_buff_size;
	  hold_buff_size = *dsp_hold_buff;
	  dsp_hold_buff++; // point to the begining of the dsp_hold_buff
	  
	  dsp_start_buff = (int32 *)dsp_hold_buff + hold_buff_size;
	  start_buff_size = *dsp_start_buff;
	  if (start_buff_size > 0)
	    // leave start_buff pointing at 0, if zero elements in it.
	    dsp_start_buff++;  // point to the begining of the dsp_start_buff
	  
	  dsp_begin_buff = (int32 *)dsp_start_buff + ((start_buff_size > 0 ) ? start_buff_size : 1);
	  begin_buff_size = *dsp_begin_buff;
	  if (begin_buff_size > 0)
	    // leave start_buff pointing at 0, if zero elements in it.
	    dsp_begin_buff++;  // point to the begining of the dsp_end_buff
	  
	  dsp_end_buff = (int32 *)dsp_begin_buff + ((begin_buff_size > 0 ) ? begin_buff_size : 1);
	  end_buff_size = *dsp_end_buff;
	  if (end_buff_size > 0)
	    // leave start_buff pointing at 0, if zero elements in it.
	    dsp_end_buff++;  // point to the begining of the dsp_end_buff
	  
	  
	  dsp_ctrl_ref_buff = (int32 *)dsp_end_buff +  ((end_buff_size > 0 ) ? end_buff_size : 1);
	  dsp_ctrl_ref_size = *dsp_ctrl_ref_buff;
	  dsp_ctrl_ref_buff++; // point to the begining of the dsp_ctrl_ref buffer
	  
	}

        //dest_addr = 0;

      /* Load type 1 & type 2 instructions, see DNT_MicroInstr.h for a list of type 1 and type 2 instructions */
      //--------------------------------------------------------------------------------

#if defined (DUMP_UINST)
	printf ("\n");			// Setup memory pointer to start address.
	printf ("IGSTART %d\n", start_addr);			// Setup memory pointer to start address.
#endif

	int32 orig_start_addr = start_addr;
	if (ptr->exec_mode >= EVP_ExecuteDVM) start_addr = start_addr >> 1; // because of Hardware constraints, divide the start address by 2 in DVM
	boolean hfm_exec_mode = (ptr->exec_mode > EVP_ExecuteDVM && ptr->exec_mode <= EVP_ExecuteDVM4) || (ptr->exec_mode > EVP_Execute_evX2 && ptr->exec_mode <= EVP_Execute_evX8);

	evReg.Write (IGSTART, 0, start_addr);
	
        inst = (int *)Data;
            
	enum {Mask = 0x7fff};

	TR_DEBUG1 (APG_SELECT, BIT_6, 0, "IGINS, start_addr %d", start_addr);

	for (ii = 0; ii < ptr -> num_vecs; ii++) {

	    TR_DEBUG1 (APG_SELECT, BIT_6, 0, "IGINS, *inst & Mask = %x", *inst & Mask);

            #if defined (DUMP_UINST)
              printf ("IGINS 0x%X\n", (*inst & Mask));  // Setup memory pointer to start address.
            #endif

	      // if hfm pattern and Mode ifail micro-instruction add Flog data (ilpf or next)
	      if (hfm_exec_mode && ((*inst & 0x40) != 0) && ((igdat_values[ii] & 0x200) != 0)) {
		
		// instruction is IFAIL on or off, translate IFAIL OFF -> next, and IFAIL ON -> ilpf
		int16 flog_inst = 0;;
		if ((igdat_values[ii] & 0x100) != 0) {
		  // IFAIL ON
		  flog_inst = 0x3;  // ctccon ilpf
		}
		else
		  flog_inst = 0x1; // ctccon next inst
		
		if (flog_buff == NULL) {
		  flog_buff = (int16*) alloca(ptr->num_vecs*sizeof(int16));
		  memset(flog_buff, 0, sizeof(int16)*ptr->num_vecs);
		}

		flog_buff[ii] = flog_inst;
	      }
    

            evReg.Write (IGINS, 0, *inst++ & Mask);
	}

	/* Load the data for the type 1 & type 2 instructions */
	//--------------------------------------------------------------------------------
#if defined (DUMP_UINST)
	printf ("\n");			// Setup memory pointer to start address.
	printf ("IGSTART %d\n", start_addr);			// Setup memory pointer to start address.
#endif
	evReg.Write (IGSTART, 0, start_addr);
	
        int16 *ins_data = (int16 *)inst;
	
	for (ii = 0; ii < ptr -> num_vecs; ii++) {
	    TR_DEBUG1 (APG_SELECT, BIT_6, 0, "IGDAT, *ins_data = %x", *ins_data);
#if defined (DUMP_UINST)
	    printf ("IGDAT 0x%X\n", (int) *ins_data);
#endif
	    evReg.Write (IGDAT, 0, (int) *ins_data++);
	}

	/* Load type 3 instructions, see DNT_MicroInstr.h for a list of type 3 instructions */
	//--------------------------------------------------------------------------------
#if defined (DUMP_UINST)
	printf ("\n");			// Setup memory pointer to start address.
	printf ("IGSTART %d\n", start_addr);			// Setup memory pointer to start address.
#endif

	start_addr = orig_start_addr; // reset the start_addr to the original start address
	evReg.Write (CPMPTR, 0, start_addr);
	if (( (size_t)ins_data % 4) != 0)  			 // 32_to_64_porting
	    ins_data++; // adjust pointer for padding
	inst = (int *)ins_data;
	for (ii = 0; ii < ptr -> num_vecs; ii++) {
#if defined (DUMP_UINST)
	    printf ("DPACM 0x%X\n", *inst);
#endif
	    // If loading DVM DPACM uinst must load twice as many locations
	    if (ptr->exec_mode >= EVP_ExecuteDVM)
		evReg.Write (DPACM, 0, *inst);

	    evReg.Write (DPACM, 0, *inst++);
	}

	// not actually an uinst but initialization needs to get done for this register
	int  cball = evReg.Read(CBALL, 0);	// save state
	evReg.Write(CBALL, 0, 0x3);		// make sure all pecs involved, not a global register
	evReg.Write (CPMPTR, 0, start_addr);
	int num_ctccon_words = ptr -> num_vecs * ((ptr->exec_mode >= EVP_ExecuteDVM) ? 2 : 1);
	for (ii = 0; ii < num_ctccon_words; ii += 4) {
	    // clear out the capture events
	    evReg.Write ( CTCCON, 0, 0 );
	}
	evReg.Write(CBALL, 0, 0x2 | cball);		// restore state

	// Process the SWCCPM and SWCDPM micro-instructions.
	// VX6 has 4 vectors per word.
	//--------------------------------------------------------------------------------
	char *swc_inst = (char *)inst + ptr -> num_vecs;    // set swc_inst to point to the beginning of the SWC data
	int32 shift_val = 0;
	if (ptr->exec_mode >= EVP_ExecuteDVM)
	    shift_val = 1;
	int32 num_words = (((start_addr % 4) + (ptr->num_vecs << shift_val) - 1) / 4) + 1; 
	int32 *ltsa_buff = new int[num_words];              // will contain the merged data (2 bits source select, 6 bits ltsa) 4 vectors wide

	ByteOrderLongs buff_8( ltsa_buff );                   // character pointer which will be used to operate on the data 1byte at a time
	
	// read the existing data
#if defined (DUMP_UINST)
	printf ("\n");			// Setup memory pointer to start address.
	printf ("TSCPMA %d\n", start_addr);			// Setup memory pointer to start address.
#endif

	evReg.Write (TSCPMA, 0, start_addr);
	evReg.Write (TTMODE, 0, TPA_AM_EXEC | TPA_A_EXEC);  // auto increment on
	if (second_tpat) evReg.Write (TTMODE, 1, TPA_AM_EXEC | TPA_A_EXEC);
	for (ii=0; ii<num_words; ii++) {
	    ltsa_buff[ii] = evReg.Read (TSCLTSA, 0);
	}

	// merge the source select bits with the ltsa bits
	int32 buff_idx = start_addr % 4;
	for (ii=0; ii<ptr->num_vecs; ii++) {
	    buff_8[buff_idx] = (buff_8[buff_idx] & 0x3F) | (swc_inst[ii] & 0xC0);
	    buff_idx++;
	    if (ptr->exec_mode >= EVP_ExecuteDVM) {
		buff_8[buff_idx] = (buff_8[buff_idx] & 0x3F) | (swc_inst[ii] & 0xC0);
		buff_idx++;
	    }
	}

	// write the merged data to the hw
	evReg.Write (TSCPMA, 0, start_addr);
	for (ii=0; ii<num_words; ii++) {
#if defined (DUMP_UINST)
	    printf ("TSCLTSA 0x%X\n", ltsa_buff[ii]);
#endif
	    evReg.Write (TSCLTSA, 0, ltsa_buff[ii]);
	}
	evReg.Write (TTMODE, 0, TPA_AM_EXEC);               // auto increment off
	delete[] ltsa_buff;

	if (flog_buff != NULL)
	  ev_PT_load_FX1_flog(start_addr, ptr, flog_buff, ptr -> num_vecs);


	char *trig_inst = (char *)inst;

#if defined (DUMP_UINST)
	printf ("\n");			// Setup memory pointer to start address.
	printf ("TSCPMA %d\n", start_addr);			// Setup memory pointer to start address.
#endif
	/*
	 * The following set up the CPM memory of the TSINT scope sync channel. It is done here since we need
	 * to react to the TR micro instruction for setting up the scope trigger. The scope sync channel is
	 * loaded with data 0 except for the vectors with the TR instruction where a 1 is loaded.
	 *
	 * Read back the waveform source select so that we can set up the pattern select bits
	 * properly in the TSINT CPM scope sync memory.
	 */
	//--------------------------------------------------------------------------------

	// VX4/VX6 CPM Period LTSA Memory is 4 vectors per word
	// TR can occur at full rate.  The instruction is captured with DVM and SVM in the same byte.
	// The upper 4 bytes is DVM and the lower 4 bytes is SVM.
	// Need to get all old vector data and OR in sync data.

	int local_num_vecs = (ptr->exec_mode >= EVP_ExecuteDVM) ? (ptr -> num_vecs) * 2 : (ptr -> num_vecs);
	num_words = (((start_addr % 4) + local_num_vecs) / 4) + 1;
	int32 tsint_num = 0;  //default value;
	int32 old_start_data = 0;
	int32 old_end_data = 0;
	int32 *write_buff = new int[num_words];
	int32 *write_idx = NULL;
	memset( write_buff, 0, ( sizeof(int32) * num_words ));
	char *buff = (char *)write_buff;
	// int32 buff_idx = 0;
	char *old_data = (char *) &old_start_data;
	int32 num_old_data = (start_addr % 4);			// Number of old data to preserve.
	int32 start_loc = start_addr / 4;                       // Since auto increment is on, the hardware adjusts
	int32 stop_loc = (start_addr + local_num_vecs - 1) / 4;// the pointer on a mod 4 boundary per increment.
	int32 mod_4_num_vecs = stop_loc - start_loc + 1;
	
	
	// check if TR commands can be supported with this tester configuration and test program
	// Only if TR commands commands can be supported then load the hardware.
	int32 tr_resource = -1;
	if (ptr->tr_resource >= 0) {
	    tr_resource = ptr -> tr_resource;
	}
	
	if (num_tr_boardids > 0) {
	  // write CTCCON for all the tr_boardids
	  for (int tr_board_index = 0; tr_board_index < num_tr_boardids; tr_board_index++)
	    {
	      tr_resource = tr_boardids[tr_board_index];
	      evReg.Write (CPMPTR, 0, start_addr);
	      old_start_data = evReg.Read (CTCCON, tr_resource);		// Read the old data in the start address area.
	      SWAP_4_BYTES( old_start_data );
	      evReg.Write (TSCPMA, 0, start_addr + local_num_vecs - 1);// Setup memory pointer to end address.
	      old_end_data = evReg.Read (CTCCON, tr_resource);		// Read the old data in the end address area.
	      SWAP_4_BYTES( old_end_data );
	
	      ev_PT_get_words (ptr -> pid, EVr_WFSRC_SEL, ptr -> offset, local_num_vecs, (void *)buff, (num_words * 4), (int)ptr->exec_mode, tsint_num);

	      /* program execute bit to 1 */
	      EVr_FAST_WRITE (TTMODE, 0, TPA_AM_EXEC | TPA_A_EXEC); //turn the execute bit back on after resetting by ev_PT_get_words
	      if (second_tpat)
		EVr_FAST_WRITE (TTMODE, 1, TPA_AM_EXEC | TPA_A_EXEC);
	      
	      buff_idx = 0;
	      old_data = (char *) &old_start_data;
	      num_old_data = (start_addr % 4);		// Number of old data to preserve.
	      for (ii = 0; ii < num_old_data; ii++) {		// Need to preserve old data right before the start address
		buff[buff_idx] = old_data[ii];
		buff_idx++;						// that are on the mod 4 boundary. 
	      }							// Note that vector 0 starts from LSBs.
	    
	      // For FX1 DVM can only have TR on even vectors.
	      for (ii = 0; ii < local_num_vecs; ii++) {		// Copy in TR instruction.
		if (ptr->exec_mode >= EVP_ExecuteDVM) {
		  buff[buff_idx] = ((trig_inst[ii >> 1] & 0x11) > 0) ? 0x8 : 0; // Program BIT_3 for TR bit if either vector has TR
		  buff_idx++;
		  ii++;
		  buff[buff_idx] = 0; // program the odd vector to 0
		  buff_idx++;
		}
		else { // SVM Mode
		  buff[buff_idx] |= ((trig_inst[ii] & 0x1) == 0x1) ? 0x8 : 0x0;  // Program BIT_3 for TR bit.
		  buff_idx++;
		}
	      }
	      if (((start_addr + local_num_vecs) % 4) != 0) {
		old_data = (char *) &old_end_data;
		for (ii = ((start_addr + local_num_vecs) % 4); ii < 4; ii++) {
		  buff[buff_idx] = old_data[ii];
		  buff_idx++;				// Preserve old data right after the end address that
		}						// are on the mod 4 boundary.
	      }
	      
	      tr_assert (buff_idx <= (num_words * 4));
	      
	      write_idx = write_buff;
	      
	      evReg.Write (CPMPTR, 0, start_addr);			// Reset memory pointer.
	      // Load the tester. Auto-increment bit should be ON.
	      SWAP_4_BYTES_ARRAY(write_buff, mod_4_num_vecs);
	      for (ii = 0; ii < mod_4_num_vecs; ii++) {
#if defined (DUMP_UINST)
		printf ("TSCSCSN 0x%X\n", (int)*write_idx);
#endif
		evReg.Write (CTCCON, tr_resource, (int)*write_idx++);
	      }
	    }
	}  // if (tr_resource >= 0)

  	if (fpin >= 0) {
	    int32 end_addr = start_addr + (ptr -> num_vecs * ((ptr->exec_mode >= EVP_ExecuteDVM) ? 2 : 1)) - 1;
	    evReg.Write (FACPMA, fpin, start_addr);		// Reset memory pointer.
 	    old_start_data = evReg.Read (FACPM, fpin);		// Read the old data in the start area.
	    SWAP_4_BYTES( old_start_data );
	    evReg.Write (FACPMA, fpin, end_addr);		// Reset memory pointer.
 	    old_end_data = evReg.Read (FACPM, fpin);		// Read the old data in the end area.
	    SWAP_4_BYTES( old_end_data );
	    memset (buff, (char) 0, num_words * sizeof(int32));
	    buff_idx = 0;
	    old_data = (char *) &old_start_data;
	    num_old_data = (start_addr % 4);			// Number of old data to preserve.
	    for (ii = 0; ii < num_old_data; ii++) {		// Need to preserve old data right before the start address
	        buff[buff_idx] = old_data[ii];
	        buff_idx++;						// that are on the mod 4 boundary. 
	    }							// Note that vector 0 starts from LSBs.
	    for (ii = 0; ii < ptr -> num_vecs; ii++) {		// Copy in new repeat or shift counts.
	        buff[buff_idx] = (trig_inst[ii] & 8) ? 1 : 0;
	        buff_idx++;
	        if (ptr->exec_mode >= EVP_ExecuteDVM) {
		// Put the same trigger event in the 2nd vector (B-Cycle)
		    buff[buff_idx] = (trig_inst[ii] & 0x80) ? 1 : 0;
		    buff_idx++;
	        }
	    }
            if (((end_addr + 1) % 4) != 0) {
               old_data = (char *) &old_end_data;
               for (ii = ((end_addr + 1) % 4); ii < 4; ii++) {
                  buff[buff_idx] = old_data[ii];
                  buff_idx++;					// Preserve old data right after the end address that
               }
            }							// are on the mod 4 boundary.
	
	    write_idx = write_buff;
	    evReg.Write (FACPMA, fpin, start_addr);		// Reset memory pointer.

	    SWAP_4_BYTES_ARRAY(write_buff, mod_4_num_vecs);
	    evReg.Write (TTMODE, 0, TPA_AM_EXEC | TPA_A_EXEC);          // auto increment on
	    tr_block_reg_write(FACPM, fpin, mod_4_num_vecs, write_idx); // write memlog pin cpm data
	    evReg.Write (TTMODE, 0, TPA_AM_EXEC);                       // auto increment off
	}

	delete[] write_buff;


	if (partial_load == FALSE)
	  {
	    // Load APG micro-instructions
	    //--------------------------------------------------------------------------------------
	    
	    // for VX500 hardware there is 1 to 1 mapping of vectors and words for APG
	    num_words = ptr -> num_vecs;
	    int16*  endData = (int16*) (Data + ptr->size);
	    
	    // when apg start_addr is odd, one extra size is required
	    write_buff = new int32[num_words + 1]; 
	    
	    // For VX6 send all instructions down at once for the data field with the most pins.
	    // Read-modify-write for any additional data fields.
	    // Don't pass down instruction data.  This isn't supported for VX6 and not coded.
	    int16* x_inst_ptr = NULL;
	    int16* y_inst_ptr = NULL;
	    int16* z_inst_ptr = NULL;

	    if(t5_inst  < endData) x_inst_ptr = t5_inst;
	    if(t5b_inst < endData) z_inst_ptr = t5b_inst;
	    if(t6_inst  < endData) y_inst_ptr = t6_inst;  
	    
	    // Determine if there is a mix of APG data fields { D,E,F,G } 
	    // and which has the largest number of pins.
	    vector<ApgPins> apgPins;
	    apgPins.reserve(4);
	    apgPins.push_back( ApgPins('D', ptr->d_Pgid, (t7_inst  < endData) ? t7_inst  : NULL) );
	    apgPins.push_back( ApgPins('E', ptr->e_Pgid, (t8_inst  < endData) ? t8_inst  : NULL) );
	    apgPins.push_back( ApgPins('F', ptr->f_Pgid, (t7b_inst < endData) ? t7b_inst : NULL) );
	    apgPins.push_back( ApgPins('G', ptr->g_Pgid, (t8b_inst < endData) ? t8b_inst : NULL) );

	    // Sort the vector so that the one with the most pins is first
	    sort( apgPins.begin(), apgPins.end(), ApgPinsReverseCompare );

	    // Load the x y z and the data field with the most pins to allpins
	    vector<ApgPins>::iterator itr = apgPins.begin();
	    TR_DEBUG1(APG_SELECT, BIT_5, 0, "Calling ev_PT_load_VX6_APG_uinst for x, y, z, and %c uinst", itr->GetField() );
	    ev_PT_load_VX6_APG_uinst(start_addr, ptr, APGINS, x_inst_ptr, y_inst_ptr, z_inst_ptr, itr->GetInst(), write_buff, num_words);


	    delete[] write_buff;
	    
	    // We only call the loader if the control refs are used
	    if(dsp_ctrl_ref_size > 0) {
	      int num_locations = ptr ->num_vecs * ((ptr->exec_mode >= EVP_ExecuteDVM) ? 2 : 1);
	      ev_PT_load_DSP_Ctrl(start_addr, 
				  dsp_next_buff, 
				  next_buff_size, 
				  dsp_hold_buff, 
				  hold_buff_size, 
				  dsp_start_buff, 
				  start_buff_size, 
				  dsp_begin_buff,
				  begin_buff_size,
				  dsp_end_buff,
				  end_buff_size,
				  dsp_ctrl_ref_buff, 
				  dsp_ctrl_ref_size,
				  num_locations);
	    }
	  }
    }

#if defined (DUMP_UINST)
  printf ("End of pattern micro instruction load\n");
#endif
}

/* ***************************************************************************** */

int32 ev_PT_load_vectors (void *parameter_ptr, fifo_ptr)
{
    struct ev_pattern_levels_rpc *ptr = (struct ev_pattern_levels_rpc *) parameter_ptr;
    unsigned char *Data = ((unsigned char *) ptr) + sizeof (struct ev_pattern_levels_rpc);

    RTTS_TRACE7 (EV_PT_LOAD_VECTORS, "ev_PT_load_vectors(%d, %d, %d, %d, %d, %d, %d)", ptr -> data_type, 
				ptr -> pid, ptr -> offset, ptr -> num_vecs, ptr -> size, ptr -> num_pins, ptr -> VSegmentId);

    int start_addr;
    int32 pid = ptr -> pid;
    int32 offset = ptr -> offset;
    
    EVr_SET_START_ADDR2 (cxt, pid, offset, start_addr);

    /* program execute bit to 1 */
    EVr_FAST_WRITE (TTMODE, 0, TPA_AM_EXEC | TPA_A_EXEC);

    switch (ptr -> data_type) {
	case evP_UINST_DATA_PACKET:
	    if ((ev_conf.GetSysType() == EVs_DM) && (PatternManagement::GetPidType (ptr -> pid) == EVr_EFM))
		start_addr = (PatternManagement::GetPidAddr (ptr -> pid) / 2) + ptr -> offset;
    	    ev_PT_load_uinst (start_addr, ptr, Data);
	    break;
    }

    /* turn off execute bit */
    EVr_FAST_WRITE (TTMODE, 0, TPA_AM_EXEC);

    RTTS_TRACE0 (EV_PT_LOAD_VECTORS, "ev_PT_load_vectors complete");
    return (EV_RPC_ASYNC_FLAG);	       /* return async value */
}
