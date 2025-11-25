//****************************************************************************************************
//
// Copyright (C) Trillium A Division of LTX 2005
//               ALL RIGHTS RESERVED
//
// Author: Harrison T. Chu
// Module: diagOverLay.cxx
// Created: April 1st, 2005
// Description:  This module contains the overlay mechanism.
//
//****************************************************************************************************


#include "diagOverLay.hxx"

/* ***************************************************************************** */
/* Local variables                                                               */
/* ***************************************************************************** */

#define ACTUAL_STORAGE_WORDS 38
#define OVERLAY_STORAGE_RECS ((ACTUAL_STORAGE_WORDS - 1)/3 + 1)
#define OVERLAY_STORAGE (OVERLAY_STORAGE_RECS*4)

enum  overlay_data {
  CpmInstructionMemoryInstruction,
  CpmInstructionMemoryData,
  DpmControlMemory,
  CpmLtsaMemoryData,
  CpmAPGInstruction,
  CpmVectorData,
  CpmAPGXAddress,
  ScopeSyncMemory,
  ActionBusLSBMemory,
  ActionBusMidSBMemory,
  ActionBusMSBMemory,
  OverlayDataLast
};


/* ***************************************************************************** */
/* Defination of class : DiagOverlayDataBlock                                        */
/* ***************************************************************************** */

DiagOverlayDataBlock::
DiagOverlayDataBlock(int start_addr, int Dpm_load_addr, int dvm_mode) :
    LoadAddress (start_addr),
    DpmLoadAddress (Dpm_load_addr),
    dvm_flag(dvm_mode)
{};

/* ***************************************************************************** */

DiagOverlayDataBlock::
~DiagOverlayDataBlock()
{
    LoadAddress = DpmLoadAddress = -1;
}           
/* ***************************************************************************** */
//

void DiagOverlayDataBlock::
UpdateAllCache (boolean lSetAutoIncr)
{
	int32 original_igstart;
    int32 Err;
	if (lSetAutoIncr == TRUE) {
	    // auto increment on
	    tr_write_int (CBALL, ~0, 0xC, 0);
	    // save the original igstart register
	    original_igstart = tr_read_int(TPA_0,  IGSTART, ~0, &Err);
	}

    int numpins, numreg;
	int pati_changed;
	int global_done = FALSE;
	int end_of_global_ireg, end_of_global_irec;
	reg_names cpm_addr_reg, cpm_reg;
	reg_names dpm_reg[3];
	int ireg = 0;
	int irec = 0;
	
	int32 cpm_load_address = LoadAddress;
	int32 dpm_load_address = DpmLoadAddress; 
    // need to save the SQST register since it is incremented when autoincrementing
	int32 saved_sqst = tr_read_int(TPA_0, SQST, ~0, &Err);
	tr_write_int (CBALL, ~0, 3, 0);     // set all pin mode
	tr_write_int (PEBIBBMD, ~0, 3, 0);  // set transfer mode
	tr_write_int (FCBIBBMD, ~0, 3, 0);  // set transfer mode
    
	for (int idata = 0; idata < OverlayDataLast; idata++)
	{
	    OverlayDataParams(idata, numpins, numreg, pati_changed,
			      cpm_addr_reg, cpm_reg, dpm_reg);

	    if (pati_changed) { // start at correct register
	      if (!global_done) {
	     	if (idata != 0) {   // save pointers at end of global registers
	          end_of_global_ireg = ireg;
	          end_of_global_irec = irec;
	          global_done = TRUE;
	        }
	      }
	      else {  // reset pointers to end of global data for new PATI
		ireg = end_of_global_ireg;
		irec = end_of_global_irec;
		if (irec != 0)  // reset DPM pointer if necessary
		    tr_write_int (DPASTR, ~0, dpm_load_address + irec*4, 0);
	      }
	    }
	    // Temporary fix to generate correct microinstruction addresses for PATI error
	    if (dvm_flag && (cpm_reg == IGDAT || cpm_reg == IGINS)) {
	      cpm_load_address = LoadAddress >> 1;
	      numreg >>= 1;
	    }
	    else
	      cpm_load_address = LoadAddress;
	    // end of temporary fix
	    
	    for (int t_pin = 0; t_pin < numpins; t_pin++)
	    {
	        tr_write_int (cpm_addr_reg, ~0, cpm_load_address, 0);	// set CPM pointer
            for (int jj = 0; jj < numreg; jj++)
            {
                // Temporary fix to handle incorrect autoincrement for APGINS
                if (cpm_reg == APGINS)
                    tr_write_int (cpm_addr_reg, ~0, cpm_load_address + jj*2, 0);	// set CPM pointer
                // end of temporary fix

                int data = tr_read_int(TPA_0, cpm_reg, ~t_pin, &Err);
            
                if (irec == 0)
                    tr_write_int (DPASTR, ~0, dpm_load_address, 0);    // set DPM pointer
                tr_write_int (dpm_reg[ireg], ~0, 0, 0);
                irec++;
                if (irec == OVERLAY_STORAGE_RECS) {
                    irec = 0;
                    ireg++;
                }
            } // end loop on reg/vectors
	    } // end loop on pins
	} // end loop on data sections
	tr_write_int (PEBIBBMD, ~0, 2, 0);  // reset transfer mode
	tr_write_int (FCBIBBMD, ~0, 2, 0);  // reset transfer mode
	tr_write_int (CBALL, ~0, 2, 0);     // reset all pin mode
	// restore SQST register with saved value;
	tr_write_int (SQST, ~0, saved_sqst, 0);
	// Restore back the current segment enable setting
    //	tr_write_int (SEGEN, ~0, cached_SEGEN | SEGEN_WRITE_BIT, 0);     deal with this later

	if (lSetAutoIncr == TRUE) {
	    // auto increment off
	    tr_write_int (CBALL, ~0, 0x8, 0);
	    // restore the original igstart register
	    tr_write_int (IGSTART, ~0, original_igstart, 0);
	}
}


void DiagOverlayDataBlock::
RestoreAllMemory (boolean lSetAutoIncr)
{
	int32 original_igstart;
    int32 Err;
	if (lSetAutoIncr == TRUE) {
	    // auto increment on
	    tr_write_int (CBALL, ~0, 0xC, 0);
	    // save the original igstart register
	    original_igstart = tr_read_int(TPA_0, IGSTART, ~0, &Err);
	}

	// Save the current segment enable setting
	int numpins, numreg;
	int pati_changed;
	int global_done = FALSE;
	reg_names cpm_addr_reg, cpm_reg;
	reg_names dpm_reg[3];
	int end_of_global_ireg, end_of_global_irec;
	int ireg = 0;
	int irec = 0;
	
	int32 cpm_load_address = LoadAddress;
	int32 dpm_load_address = DpmLoadAddress;  
    // need to save the SQST register since it is incremented when autoincrementing
	int32 saved_sqst = tr_read_int(TPA_0, SQST, ~0, &Err);
	tr_write_int (CBALL, ~0, 3, 0);     // set all pin mode
	tr_write_int (PEBIBBMD, ~0, 3, 0);  // set transfer mode
	tr_write_int (FCBIBBMD, ~0, 3, 0);  // set transfer mode
    
	for (int idata = 0; idata < OverlayDataLast; idata++)
	{
	    OverlayDataParams(idata, numpins, numreg, pati_changed,
			      cpm_addr_reg, cpm_reg, dpm_reg);

	    if (pati_changed) { // start at correct register
	      if (!global_done) {
              if (idata != 0) {   // save pointers at end of global registers
                  end_of_global_ireg = ireg;
                  end_of_global_irec = irec;
                  global_done = TRUE;
              }
	      }
	      else {  // reset pointers to end of global data for new PATI
                ireg = end_of_global_ireg;
                irec = end_of_global_irec;
                if (irec != 0)  // reset DPM pointer if necessary
                    tr_write_int (DPASTR, ~0, dpm_load_address + irec*4, 0);
	      }
	    }
	    // Temporary fix to generate correct microinstruction addresses for PATI error
	    if (dvm_flag && (cpm_reg == IGDAT || cpm_reg == IGINS)) {
	      cpm_load_address = LoadAddress >> 1;
	      numreg >>= 1;
	    }
	    else
	      cpm_load_address = LoadAddress;
	    // end of temporary fix
	    
	    for (int t_pin = 0; t_pin < numpins; t_pin++)
	    {
	        tr_write_int (cpm_addr_reg, ~0, cpm_load_address, 0);	// set CPM pointer
		for (int jj = 0; jj < numreg; jj++)
		{
		    // Temporary fix to handle incorrect autoincrement for APGINS
		    if (cpm_reg == APGINS)
		      tr_write_int (cpm_addr_reg, ~0, cpm_load_address + jj*2, 0);	// set CPM pointer
		    // end of temporary fix

		    if (irec == 0)
		        tr_write_int (DPASTR, ~0, dpm_load_address, 0);    // set DPM pointer
		    int data = tr_read_int(TPA_0,  dpm_reg[ireg], ~0, &Err);
		    tr_write_int (cpm_reg, ~t_pin, 0, 0);
		    irec++;
		    if (irec == OVERLAY_STORAGE_RECS) {
		        irec = 0;
			ireg++;
		    }
		} // end loop on reg/vectors
	    } // end loop on pins
	} // end loop on data sections
	tr_write_int (PEBIBBMD, ~0, 2, 0);  // reset transfer mode
	tr_write_int (FCBIBBMD, ~0, 2, 0);  // reset transfer mode
	tr_write_int (CBALL, ~0, 2, 0);     // reset all pin mode
	// restore SQST register with saved value;
	tr_write_int (SQST, ~0, saved_sqst, 0);

	if (lSetAutoIncr == TRUE) {
	    // auto increment off
	    tr_write_int (CBALL, ~0, 0x8, 0);
	    // restore the original igstart register
	    tr_write_int (IGSTART, ~0, original_igstart, 0);
	}
}

/* ***************************************************************************** */


void DiagOverlayDataBlock::
OverlayDataParams (int idata, int &numpins, int &numreg, int &pati_changed,
		   reg_names &reg_addr, reg_names &reg_data, reg_names *dpm_reg)
{
    int pati_index;
    static int pati_last = -1;
    numpins = 1;
    reg_addr = CPMPTR;
    pati_changed = FALSE;
    switch(idata)
    {
        case CpmInstructionMemoryInstruction:
	  numreg = OVERLAY_BLOCK_SIZE;
	  reg_addr = IGSTART;
	  reg_data = IGINS;
	  pati_last = -1;  // reset to make certain dpm_reg is reloaded
	  pati_index = 0;
	  break;
        case CpmInstructionMemoryData:
	  numreg = OVERLAY_BLOCK_SIZE;
	  reg_addr = IGSTART;
	  reg_data = IGDAT;
	  pati_index = 0;
	  break;
        case DpmControlMemory:
	  numreg = OVERLAY_BLOCK_SIZE;
	  reg_data = DPACM;
	  pati_index = 0;
	  break;
        case CpmLtsaMemoryData:
	  numreg = OVERLAY_BLOCK_SIZE / 4;
	  reg_data = TSCLTSA;
	  pati_index = 0;
	  reg_addr = CPMPTR_D2;  // fix register due to error in PATI
	  break;
        case CpmAPGInstruction:
	  numreg = OVERLAY_BLOCK_SIZE / 2;
	  reg_data = APGINS;
	  pati_index = 0;
	  reg_addr = CPMPTR_APG;  // fix register due to error in PATI
	  break;

        case CpmVectorData:
	  numpins = 4;
	  numreg = OVERLAY_BLOCK_SIZE / 4;
	  reg_data = FACPM;
	  pati_index = 1;
	  reg_addr = CPMPTR_D2;  // fix register due to error in PATI
	  break;

        case CpmAPGXAddress:
	  numreg = OVERLAY_BLOCK_SIZE / 2;
	  reg_data = CTCCON;
	  pati_index = 2;
	  break;

        case ScopeSyncMemory:
	  numreg = OVERLAY_BLOCK_SIZE / 4;
	  reg_data = CPSYNC;
	  pati_index = 3;
	  reg_addr = CPMPTR_D2;  // fix register due to error in PATI
	  break;
        case ActionBusLSBMemory:
	  numreg = OVERLAY_BLOCK_SIZE / 4;
	  reg_data = CPACBS0;
	  pati_index = 3;
	  reg_addr = CPMPTR_D2;  // fix register due to error in PATI
	  break;
        case ActionBusMidSBMemory:
	  numreg = OVERLAY_BLOCK_SIZE / 4;
	  reg_data = CPACBS1;
	  pati_index = 3;
	  reg_addr = CPMPTR_D2;  // fix register due to error in PATI
	  break;
        case ActionBusMSBMemory:
	  numreg = OVERLAY_BLOCK_SIZE / 4;
	  reg_data = CPACBS2;
	  pati_index = 3;
	  reg_addr = CPMPTR_D2;  // fix register due to error in PATI
	  break;

        default:
	  break;
    } // end switch

    if (pati_index != pati_last) {
        switch (pati_index)
	{
	  case 0:
	    dpm_reg[0] = SQSA;
	    dpm_reg[1] = SQSO;
	    dpm_reg[2] = SQCN;
	    break;
	  case 1:
	    dpm_reg[0] = _SQSA4;
	    dpm_reg[1] = _SQSO4;
	    dpm_reg[2] = _SQCN4;
	    break;
	  case 2:
	    dpm_reg[0] = _SQSA16;
	    dpm_reg[1] = _SQSO16;
	    dpm_reg[2] = _SQCN16;
	    break;
	  case 3:
	    dpm_reg[0] = _SQSAAB;
	    dpm_reg[1] = _SQSOAB;
	    dpm_reg[2] = _SQCNAB;
	    break;
	}
	pati_last = pati_index;
	pati_changed = TRUE;
    }
}

/* ***************************************************************************** */

void DiagOverlayDataBlock::
UpdateLoadAddress (int32 diff, int32 diffdpm, boolean reset)
{
    if (reset) {
        LoadAddress = diff;
        DpmLoadAddress = diffdpm;
    }
    else
    {   
        LoadAddress += diff;	// Diff could be either +ve or -ve
        DpmLoadAddress += diffdpm;	// Diff could be either +ve or -ve
    }
}

/* ***************************************************************************** */
