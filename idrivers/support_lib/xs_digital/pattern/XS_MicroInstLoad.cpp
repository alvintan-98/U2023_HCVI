/* *****************************************************************************
    Copyright (C) LTX 2015.  All rights reserved.
   ***************************************************************************** */
#include "reg_exceptions.h"
#include "tpa_bus.h"
#include <byteswap.h>
#include <ApgPins.hxx>
#include <set>
#include <alloca.h>
#include <PinSupport.h>

#define EVr_FAST_WRITE(reg, inst, val)		(evReg.Write (reg, inst, val))
#define EVr_DPM_PTR	DPASTR
using namespace UTL;

/* ***************************************************************************** */


// Include EV_Attr.hxx for enumeration EVP_ExecutionMode.



/* ***************************************************************************** */
#define PGID_MASK(pgid) (pgid & 0x0fffffff)
#define CTRL_REF_ID_TYPE(type) ((type & 0xf0000000) >> 28)
// Need a better way of defining these, these are enumerated values in DspControlRefId.hxx
#define CTRL_REF_ID_TYPE_DSP_SEND      (0)
#define CTRL_REF_ID_TYPE_REGISTER_SEND (1)
#define CTRL_REF_ID_TYPE_CAPTURE       (2)
#define CTRL_REF_ID_TYPE_DIGRF3G       (3)



/* ***************************************************************************** */

void
XS_load_uinst (int32 start_addr, struct ev_pattern_levels_rpc *ptr, unsigned char *Data)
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
	break;
    default:
	EV_ASSERT1 (FALSE, "Unsupported pattern type (%d) used in XS_load_vectors()",
		    p_type);
	break;
    }

    int32 dest_addr = 0;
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
	memset (buff, (char) 0, num_words * sizeof(int));
	int32 buff_idx = 0;
	char *old_data = (char *) &old_start_data;
	int32 num_old_data = (start_addr % 4);			// Number of old data to preserve.
	for (ii = 0; ii < num_old_data; ii++) {			// Need to preserve old data right before the start address
	    buff[buff_idx] = old_data[ii];
	    buff_idx++;						// that are on the mod 4 boundary. 
	}							// Note that vector 0 starts from LSBs.

	for (ii = 0; ii < ptr -> num_vecs; ii++) {		// Copy in new repeat or shift counts.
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

	evReg.Write (DPASTR, 0, start_addr);			// Setup memory pointer to start address.
 	old_start_data = evReg.Read (DPAIM1, 0);		// Read the old data in the start address area.
	SWAP_4_BYTES( old_start_data );
	evReg.Write (DPASTR, 0, end_addr);			// Setup memory pointer to end address.
 	old_end_data = evReg.Read (DPAIM1, 0);			// Read the old data in the end address area.
	SWAP_4_BYTES( old_end_data );
	memset (buff, (char) 0, num_words * sizeof(int));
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

#if 0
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

	    memset (buff, (char) 0, num_words * sizeif(int));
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
#endif

  	if (fpin >= 0) {
	    evReg.Write (EVr_DPM_PTR, fpin, start_addr);		// Reset memory pointer.
 	    old_start_data = evReg.Read (FADPM, fpin);			// Read the old data in the start area.
	    SWAP_4_BYTES( old_start_data );
	    evReg.Write (EVr_DPM_PTR, fpin, end_addr);			// Reset memory pointer.
 	    old_end_data = evReg.Read (FADPM, fpin);			// Read the old data in the end area.
	    SWAP_4_BYTES( old_end_data );
	    memset (buff, (char) 0, num_words * sizeof(int));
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
			buff_idx++;						// Preserve old data right after the end address that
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
}

/* ***************************************************************************** */

int32 XS_load_vectors (void *parameter_ptr, fifo_ptr)
{
    struct ev_pattern_levels_rpc *ptr = (struct ev_pattern_levels_rpc *) parameter_ptr;
    unsigned char *Data = ((unsigned char *) ptr) + sizeof (struct ev_pattern_levels_rpc);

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
    	    XS_load_uinst (start_addr, ptr, Data);
	    break;
    }

    /* turn off execute bit */
    EVr_FAST_WRITE (TTMODE, 0, TPA_AM_EXEC);

    return (EV_RPC_ASYNC_FLAG);	       /* return async value */
}
