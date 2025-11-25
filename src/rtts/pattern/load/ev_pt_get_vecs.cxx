/* *****************************************************************************
    Copyright (C) LTX 1990.  All rights reserved.

    File:

    Created:  Mark Deome,  Date 11-26-90

    Purpose: RTTS routine for ev_PT_get_vecs.

    Example:

    Performance:

    Bugs:

    Limitations and Side Effects:

    Coding and Maintenance Information:

    History:
        4-14-95  vas  Revised to use EV_ALLPIN_WRITE macro
       06-17-97  vas  Revised for improved register R/W handling (SPR LTXtr11584)
       05-23-00  vas  Revised call of ev_PT_get_VX500_cpm_vecs() for VX500 (SPR LTXun1606)
       06-12-00  vas  Revised CPM X1 to get upper half word for VX500 (SPR LTXun1606)

   ***************************************************************************** */
#include "reg_exceptions.h"
#include "tpa_bus.h"
#include <byteswap.h>

// Lookup Table for APG commands to enum
// The left side is for address APG cmds.
// The right side is for data APG cmds.
// See pattern_load.h for enums.

const char ev_APG_Lookup_Table[16][2] = {
  {EVr_APG_NOP, EVr_APG_NOP},
  {EVr_APG_BGD, EVr_APG_BGD},
  {EVr_APG_INV, EVr_APG_INV},
  {EVr_APG_PUT, EVr_APG_PUT},
  {EVr_APG_LOAD, EVr_APG_LOAD},
  {EVr_APG_INC, EVr_APG_LSH1},
  {EVr_APG_DEC, EVr_APG_LSH0},
  {EVr_APG_SWAP, EVr_APG_SWAP},
  {EVr_APG_NOP, EVr_APG_FLOG},
  {EVr_APG_NOP, EVr_APG_NOP},
  {EVr_APG_LD, EVr_APG_LD},
  {EVr_APG_LDV, EVr_APG_LDV},
  {EVr_APG_ADV, EVr_APG_LROT},
  {EVr_APG_NOP, EVr_APG_NOP},
  {EVr_APG_NOP, EVr_APG_NOP},
  {EVr_APG_NOP, EVr_APG_NOP}
};


// apg mask array for vector0 and vector1
const unsigned32 ev_APG_Command_Mask[4][2] = {
  {0xF0000000, 0xF000},	// X register
  {0x0F000000, 0x0F00}, // Y register
  {0x00F00000, 0x00F0}, // Z register
  {0x000F0000, 0x000F}	// D register
};
const int MAX_LOG_DMODE = 32;
const unsigned int plogd4_mask[MAX_LOG_DMODE] = {0, 0x8F8F8F8F, 0xFFFFFFFF, 0x03030303, 0,0,0,0, 0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0};
const unsigned int plogd4_HSmask[MAX_LOG_DMODE] = {0, 0x8F8F8F8F, 0xFFFFFFFF, 0x8F8F8F8F, 0,0,0,0, 0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0};
const unsigned int plogd4_MD8mask[MAX_LOG_DMODE] = {0, 0x87878787, 0xC7C7C7C7, 0x07070707, 0,0,0,0, 0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0};
const unsigned int failsd4_HSmask[MAX_LOG_DMODE] = {0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0, 0,0,0,0, 0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0};
const unsigned int failsd4_MD8mask[MAX_LOG_DMODE] = {0x33333333, 0x33333333, 0x33333333, 0x33333333, 0, 0,0,0,0, 0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0};
const unsigned int failsd4_mask[MAX_LOG_DMODE] = {0xFFFFFFFF, 0x33333333, 0x33333333, 0xFFFFFFFF, 0, 0,0,0,0, 0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0,0, 0,0,0,0,0,0,0};
  

void 
ev_PT_get_vecs (boolean super, int32 pid, int32 mem_type, int32 offset, int32 vec_count, char *vectors, int32 v_size)
/* ***************************************************************************** */
/* VX250 RTTS */
/* ***************************************************************************** */
{
    int32 ii, byte_size, t_pin, start_addr;
    reg_names dest_reg, pntr_reg;

    const int pt_buff_size = (EVr_MAX_PATT_SECTOR/4)+2;

    int32 pt_buff[pt_buff_size];

    struct ev_pattern_load_t *pl;
    char *vecs = vectors;
    int32 *ho_vecs = (int32 *) & pt_buff;

    RTTS_TRACE6 (EV_PT_GET_FLAT, "ev_PT_get_vecs(%d, %d, %d %d, 0x%X, %d)",
		 super, pid, offset, vec_count, vectors, v_size);

    EVr_SET_START_ADDR2 (cxt, pid, offset, start_addr);
    if (start_addr < 0) {
	TR_DEBUG2 (EV_PT_GET_FLAT, BIT_1, FALSE, "Pid %d does not exist on tpa %d, no action taken in ev_PT_get_vecs().", pid, physical_tpa_number);
	vectors = NULL;
	return;
    }

    if (super)
	pl = &ev_super;
    else
	pl = &ev_sub;

    byte_size = vec_count;  // for DNT, 1 byte per vector data

    EV_ASSERT4 (((byte_size * pl -> pin_count) <= v_size), "ev_PT_get_vecs() - bad sizes! pins = %d - byte_size = %d - bytes = %d - expect bytes to equal %d", pl -> pin_count, byte_size, v_size, pl -> pin_count * byte_size);

    for (int iii = 0; iii < v_size; iii++) vecs[iii] = 0x0; //clear buffer
    ev_tpa_t_set_exec (TRUE);
    /* calculate vector start points */
    vecs = vectors;
    for (ii = 0; ii < pl -> pin_count; ii++) {
	pl -> sigs[ii].vecs = vecs;
	vecs += byte_size;
    }


    int num_reg_vectors = 0;     // number of ergister reads to get the vectors
    unsigned int pin_mask = 0xFFFFFFFF;	 // used to modify and shift pins out for multiple pin outputs
    int pin_spacing = 32; 	 // used to modify and shift pins out for multiple pin outputs
    boolean IsLog = FALSE;	 // Is this a log a memory?
    boolean IsMD8DPM = FALSE;       // Is this a DPM a memory?
    char * char_ptr = NULL;      // ptr to register data in 8 bit chunks
    unsigned int data_mask = 0xFFFFFFFF;  // Mask off unused bits in the data
    unsigned int data_read = 0xFFFFFFFF;  // Mask off unused bits in the data

    switch (mem_type) {	         /* calculate destination registers */
    case EVr_DPM:
      dest_reg = FADPM;
      pntr_reg = FADPST;
      IsMD8DPM = TRUE;
      num_reg_vectors = (vec_count+3+(start_addr & 3))/4;  // 4 locs per word
      break;
    case EVr_CPM:
      dest_reg = FACPM;
      pntr_reg = FACPMA;
      num_reg_vectors = (vec_count+3+(start_addr & 3))/4;  // 4 locs per word
      break;
    case EVr_FLOG:
      data_read = ((evReg.Read(PMDG,0))>>8) & 0x1F;
      dest_reg = FAILSD8;
      pntr_reg = LGPTR;
      num_reg_vectors = vec_count;
      pin_mask = 7;
      pin_spacing = 4;
      IsLog = TRUE;
      break;
    case EVr_PLOG:
      data_read = ((evReg.Read(PMDG,0))>>8) & 0x1F;
      dest_reg = PLOGD4;
      pntr_reg = LGPTR;
      num_reg_vectors = vec_count;
      pin_mask = 3;
      pin_spacing = 8;
      IsLog = TRUE;
      break;

    default:
      EV_ASSERT1 (FALSE, "Unsupported pattern type (%d) used in ev_PT_get_vecs()", mem_type);
      break;
    }

    vecs = vectors;
    for (t_pin = 0; t_pin < PINS_PER_TPA; t_pin++) 	/* calculate board usage */
      if ((pl -> pga[t_pin] != NULL) && (pl -> pga[t_pin] -> vecs != NULL)) {
	vecs = pl -> pga[t_pin] -> vecs;
        evReg.Write (pntr_reg, t_pin, start_addr);
	char_ptr = (char *)ho_vecs;
    	if (IsLog) {
	}
	else if (IsMD8DPM) {
	    evTestChAttr *tchannel = ev_conf.GetTesterChannelAttr (t_pin);	  
	    if ( (tchannel != NULL) && (tchannel->IsAttrFlagSet(evAttr_MD32CH) == true) ) {	  
	        char_ptr += (start_addr & 0x7); // update the start pointer to the proper vector
		num_reg_vectors = ((vec_count+7+(start_addr & 7))/8)*2;  // 8 locs per word
	    }
	    else {
	        char_ptr += (start_addr & 0x3);
	    }
	}
	else char_ptr += (start_addr & 0x3);

    int log_shift = (t_pin & pin_mask) * pin_spacing;
    char *log_bytes = (char *)ho_vecs;

	  if (mem_type == EVr_PLOG) {
	      evTestChAttr *tchannel = ev_conf.GetTesterChannelAttr (t_pin);
	      if ( tchannel != NULL) {
		  if ( tchannel->IsAttrFlagSet(evAttr_MD32CH) == true)
		      data_mask = plogd4_MD8mask[data_read];
		  else if ( (tchannel->IsAttrFlagSet(evAttr_PECHS) == true) || (tchannel->IsAttrFlagSet(evAttr_PECHD) == true) )
		      data_mask = plogd4_HSmask[data_read];
		  else
		      data_mask = plogd4_mask[data_read];
	      }
	  }
	  if (mem_type == EVr_FLOG) {
	      evTestChAttr *tchannel = ev_conf.GetTesterChannelAttr (t_pin);
	      if (tchannel != NULL) {
		  if ( tchannel->IsAttrFlagSet(evAttr_MD32CH) == true)
		      data_mask = failsd4_MD8mask[data_read];
		  else if ( (tchannel->IsAttrFlagSet(evAttr_PECHS) == true) || (tchannel->IsAttrFlagSet(evAttr_PECHD) == true) )
	              data_mask = failsd4_HSmask[data_read];
		  else
                      data_mask = failsd4_mask[data_read];
	      }
	  }
	for (ii = 0; ii < num_reg_vectors; ii++){     
	    int32 FALOGD_data = (evReg.Read (dest_reg, t_pin)) & data_mask;
	 
	    if (IsLog) {
		log_bytes[ii] = (FALOGD_data >> log_shift) & 0xFF;
		TR_DEBUG2 (EV_PT_GET_FLAT, BIT_2, FALSE, "log_bytes[ii] = %X, t_pin = %d",log_bytes[ii], t_pin);
	    }
	    else if (IsMD8DPM) {
	        evTestChAttr *tchannel = ev_conf.GetTesterChannelAttr (t_pin);	  
		if ( (tchannel != NULL) && (tchannel->IsAttrFlagSet(evAttr_MD32CH) == true) ) {
		    ho_vecs[ii] = ((FALOGD_data >> 16) & 0x7) | ((FALOGD_data >> 12) & 0x700) | ((FALOGD_data >> 8) & 0x70000) | ((FALOGD_data >>  4) & 0x7000000);
		    ho_vecs[ii+1]  = (FALOGD_data & 0x7)      | ((FALOGD_data << 4) & 0x700)  | ((FALOGD_data << 8) & 0x70000) | ((FALOGD_data << 12) & 0x7000000);
		    TR_DEBUG2 (EV_PT_GET_FLAT, BIT_1, FALSE, "ho_vecs[ii] = %X, t_pin = %d",ho_vecs[ii], t_pin);
		    ii++;
		}
		else  {
		    ho_vecs[ii] = FALOGD_data;
		}
	    }
	    else {
	        ho_vecs[ii] = FALOGD_data;
	    }
    	  TR_DEBUG2 (EV_PT_GET_FLAT, BIT_1, FALSE, "ho_vecs[ii] = %X, t_pin = %d",ho_vecs[ii], t_pin);
	}

	if (!IsLog) SWAP_4_BYTES_ARRAY(ho_vecs, num_reg_vectors);  // swap data in the buffer for endian issue
    	memcpy (vecs,char_ptr,vec_count);   
	TR_DEBUG1 (EV_PT_GET_FLAT, BIT_1, FALSE, "vecs = %X",vecs);
      }

    if ((pl -> HasAnalogPins) && (TR_DEBUG (EV_PT_GET_FLAT, BIT_16, 0) == 0)) {
    }

    /* program tpa execute bit to 0 */
    ev_tpa_t_set_exec (FALSE);

    RTTS_TRACE0 (EV_PT_GET_FLAT, "ev_PT_get_vecs complete");
}





