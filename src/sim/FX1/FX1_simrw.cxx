/**************************************************************************/
/*	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: FX1_simrw.cxx   

	Created: Rajshri

	Purpose: This file contains all read and write routines defined 
                 in the regsim.h file.  Each routine describes the operation
                 for one register.  If several registors have the same
                 operation, then they can share one such routine.

                 The routines in this file are called internally by siminterface
                 .cxx file.  A user will not directly interface with these 
                 routines.

	History:
                 2010/03/12  -mpb- SPR 128468 - Add more simulated exceptions for HSIO.
       
       ***************************************************************************/

#include <stdio.h>
#include <simreg.hxx>
#include <FX1_extreg.h>
#include "SimRAMManager.hxx"

#include <unistd.h>

using namespace std;


#define SIM_PIN_BID_READ_STATE 0x1

extern simreg_class registerbuf;
extern int32 PEREL_rev_codes[];
extern int32 PEREL_template[];

static int32 all_pin_write = 0;
static int32 bibb_transfer_mode = 0;
static int32 cpm_ptr = 0;
static int32 pin_flags[PINS_PER_TPA];
static boolean ExecBitOn = FALSE;
static int32 dpm_rpt_ptr = 0;
static int32 cpm_tsper_ptr = 0;
static int32 dpm_tsper_ptr = 0;
static int32 cpm_trignt_ptr = 0; 
static int32 cpm_vec_pt = 0;
static int32 dpm_vec_pt = 0;
static int32 dlog_mode = 0;
static int32 failpat8 = 0;
static int32 failpatd8 = 0;
static int32 fails8 = 0;
static int32 failsd8 = 0;
static int32 fails16 = 0;
static int32 failsd16 = 0;
static int32 plog4 = 0;
static int32 plogd4 = 0;
static int32 plog16 = 0;
static int32 plogd16 = 0;


#ifdef FX1_SIMRW_DEBUG
#include <iostream>
static std::ofstream debugOut_G( "hsioSimDebug.txt" );
#endif//#ifdef FX1_SIMRW_DEBUG

int32 reset_sim_pin_flags()
{
  int32 ii;

  for (ii = 0; ii < PINS_PER_TPA; ii++)
    pin_flags[ii] = 0;
  return(0);
}

int32 get_wp_mask(int32 reg_name, int32 data)
{
  unsigned32 not_mask_bits,active_bits,wp_mask;
  int32 ii;

  not_mask_bits = ~(simreg[reg_name].mask_bits);	/* invert mask bits */
  if (simreg[reg_name].write_mask > simreg[reg_name].mask_bits)
    active_bits = (simreg[reg_name].mask_bits & data) | (0x80000000 & ~simreg[reg_name].mask_bits);	/* get active bits */
  else
    active_bits = (simreg[reg_name].mask_bits & data);	/* get active bits */
  wp_mask = 0;
  for (ii = 0; (active_bits = ((active_bits >> 1) & not_mask_bits)); ii++)	/* while still active bits */
    wp_mask |= active_bits;		/* OR in the next right shifted active mask */
  int read_only_bit_mask = ~simreg[reg_name].write_mask & simreg[reg_name].read_mask;  //read_only bits
  return(wp_mask & ~read_only_bit_mask);   // Remove read only bits
}

int32 read_std(int32 reg_name,int32 reg_off)
{
    return(registerbuf.read( reg_name, reg_off));    
}

int32 write_std(int32 reg_name, int32 reg_off, int32 data)
{

  if (simreg[reg_name].mask_bits) {				/* write protect bits */
      unsigned32 wp_mask = get_wp_mask(reg_name, data);		/* get write protect mask */
      if (all_pin_write) {
        for (int ii = 0; ii < simreg[reg_name].max_items; ii++)
          registerbuf.write(reg_name, ii << simreg[reg_name].addr_shift, ((data & wp_mask) | (registerbuf.read(reg_name, ii << simreg[reg_name].addr_shift) & ~wp_mask)));
      }
      else
        registerbuf.write(reg_name, reg_off, ((data & wp_mask) | (registerbuf.read(reg_name, reg_off) & ~wp_mask)));
  }
  else {
      if (all_pin_write) {
        for (int ii = 0; ii < simreg[reg_name].max_items; ii++)
          registerbuf.write(reg_name, ii << simreg[reg_name].addr_shift, data);
      }
      else
        registerbuf.write(reg_name, reg_off, data);	
  }
  return(0);
}

int32 write_sim(int32 reg_name, int32 reg_off, int32 data)
{
    EV_RAMManager& ramManagerInstance = EV_RAMManager::getRAMManager();
     
    if( false == ramManagerInstance.write( reg_name, reg_off, data ) )
    {
        //assert
        std::cerr << "ASSERT: write_sim has failed(reg_name=" << reg_name << " reg_off=" << reg_off << " data=0x" << std::hex << (unsigned int)data << std::dec << ")" <<std::endl;        
    }
    
    //always return 0 to be consistent with write_std interface
    return 0;
}

int32 read_sim( int32 reg_name, int32 reg_off )
{
    int returnValue = 0;    
    EV_RAMManager& ramManagerInstance = EV_RAMManager::getRAMManager();
    
    if( false == ramManagerInstance.read( reg_name, reg_off, returnValue ) )
    {        
        //assert
        std::cerr << "ASSERT: read_sim has failed(reg_name=" << reg_name << " reg_off=" << reg_off << " data=0x" << std::hex << (unsigned int)returnValue << std::dec << ")" <<std::endl;             
    }   
    
    return returnValue; 
}

/* ***************************************************************************** */
/* VX6 write routines */
/* ***************************************************************************** */

#define EVs_MK_MASK	(TOTAL_WAVEFORM_SETS - 1)
#define EVs_PER_MASK	(TOTAL_GLOBAL_PERIODS - 1)
#define EVs_VEC_MASK	(EV_SIM_MAX_VECTORS - 1)
#define EVs_LOG_MASK	(EV_SIM_MAX_LOG_SIZE - 1)
#define EVs_CPM_VEC_MASK (EV_SIM_CPM_MAX_VECTORS - 1)

/* ***************************************************************************** */

int32 write_CBALL(int32 reg_name, int32 reg_off, int32 data)
{
  if (reg_off == 0) {

      // handle the "auto-increment" selection
      if (data & EVr_EXEC_WP)
          ExecBitOn = (boolean) (data & EVr_EXEC_BIT);

      // handle the "all-pin-write" selection
      if (data & 0x2)
          all_pin_write = (data & 0x1); /* set all pin write bit */

      registerbuf.write(reg_name, 0, data & (EVr_EXEC_BIT | 0x1));
    }
  return(0);
}



const int32 PERLY_PE_BIT          = BIT_0;            // PE (DUT) Relay
const int32 PERLY_PE_W_BIT        = BIT_1;            // Write Control for PE (DUT) Relay
const int32 PERLY_ME_BIT          = BIT_2;            // ME (Measure) Relay
const int32 PERLY_ME_W_BIT        = BIT_3;            // Write Control for ME (Measure) Relay
const int32 PERLY_BS_BIT          = BIT_4;            // BUS (Cal) Relay
const int32 PERLY_BS_W_BIT        = BIT_5;            // Write Control for BUS (CAL) Relay
const int32 PERLY_PP_BIT          = BIT_6;            // PPMU relay
const int32 PERLY_PP_W_BIT        = BIT_7;            // Write Control for PPMU relay.

/* ***************************************************************************** */
// This is necessary to mimic the behavior of the FX2/FXHS BIBB which is behaving as closely as possible to the FX1 BIBB.
// The change is necessitated by going from separate PPMU and DCL relays on the FX1 to a combined PPMU/DCL relay on the FX2/FXHS.
// The DCL relay bit also enables/disables the DCL node.
int32 write_PERLY(int32 reg_name, int32 reg_off, int32 data)
{ 
  int32 newData = data;
  int32 instance = reg_off;
  int32 PR_BIT  = 0;            // Always off for instruments other than PECHD and PECHS (PECHV handled in read_PERLY)
  int32 READBACK_BIT_MASK = 0;  // Always off for instruments other than PECHD and PECHS (PECHV handled in read_PERLY)
  int32 ReadBackBits = 0;       // Always off for instruments other than PECHD and PECHS (PECHV handled in read_PERLY)
  int32 OrigRegState = 0;       // Original state of PERLY register
  evTestChAttr* tchAttr = ev_conf.GetTesterChannelAttr(reg_off);

  if ((tchAttr->IsAttrFlagSet(evAttr_PECHS)) || (tchAttr->IsAttrFlagSet(evAttr_PECHD))) {
      PR_BIT = BIT_24; // Readback of PE relay control bit for PECHS and PECHD
      READBACK_BIT_MASK = PR_BIT;
      OrigRegState = read_std(PERLY, reg_off);              // Get original settings of register
      ReadBackBits = OrigRegState & READBACK_BIT_MASK;  // Load with original state of Readback bits only

      if (data & PERLY_PE_W_BIT) { // the PE (DCL) relay is being written
          if (data & PERLY_PE_BIT) { // turning on the PE (DCL) relay and enabling the digital node, so also set PR_BIT to 1
              ReadBackBits |= PR_BIT;  // Turn on the PR_BIT
          }
          else { // turning off the PE (DCL) so set PR_BIT to 0
              ReadBackBits &= ~PR_BIT; // Turn off PR_BIT
              if ( OrigRegState & PERLY_ME_BIT ) { // if the Meas relay is on, the PE (DCL) relay needs to stay on even though it was written off
                  newData |= ( PERLY_PE_BIT | PERLY_PE_W_BIT );  // turn on the write protect also since we are going to write_std
              }
          }
      }

      if (data & PERLY_ME_W_BIT) { // the MEAS relay is being written
          if (data & PERLY_ME_BIT) { // turning on MEAS relay so also turn on the PE (DCL) relay (don't touch PR_BIT)
              newData |= ( PERLY_PE_BIT | PERLY_PE_W_BIT );
          }
          else { // turning off the MEAS relay
              if ( (OrigRegState | ReadBackBits ) & PR_BIT ) { // the PE (DCL) relay node is active, so make sure the PE (DCL) relay is on
                  newData |= ( PERLY_PE_BIT | PERLY_PE_W_BIT );
              }
              else {
                  newData &= ~PERLY_PE_BIT; // the DCL node is supposed to be inactive, so it is correct to open the PE (DCL) relay
                  newData |= PERLY_PE_W_BIT;
              }
          }
      }
  }

  int RetVal = write_std(reg_name, reg_off, newData); // let the write_std method take care of the write protect bits

  if ((tchAttr->IsAttrFlagSet(evAttr_PECHS)) || (tchAttr->IsAttrFlagSet(evAttr_PECHD))) {
      int regBufVal = read_std(reg_name, reg_off);

      if (READBACK_BIT_MASK) { // PECHD and PECHS only -- PECHV is handled in read due to complexities

          regBufVal = (regBufVal & ~READBACK_BIT_MASK) | ReadBackBits;
          registerbuf.write(reg_name, reg_off, regBufVal); // since PE Relay Readback is read only, it needs to be put directly into the register buffer
      }
  }

  return(RetVal);
}


//******************************************************************************
// GPERLY simulator register is simply a pass through to the PERLY register.
//******************************************************************************
int32 write_GPERLY(int32 reg_name, int32 reg_off, int32 data)
{ 
  return write_PERLY(reg_name, reg_off, data); // SHN - 7/21/11 - don't know what to do differently with this, but don't think it is used, however the linker insists on having it.
}


const int32 DCLCR_AT_BIT           = BIT_28;           // Attenuator Select (0 - Bypassed / 1 - Enabled)

const int32 PPMUCR_FORCE_MODE      = BIT_14;           // Force Mode Select
const int32 PPMUCR_25mA_RANGE_MSK  = (BIT_8 | BIT_10); // 25mA Current Range Mask
const int32 PPMUCR_PPMU_ENABLE_BIT = BIT_14;

//*********************************************************************************
// This is necessary to mimic the behavior of the PECHV BIBB which is behaving as
// closely as possible to the FX1 BIBB. The change is necessitated by going from a
// separate PPMU and DCL relays on the FX1 to a combined PPMU/DCL relay on the PECHV.
//*********************************************************************************
int32 read_PERLY(int32 reg_name, int32 reg_off)
{
  evTestChAttr* tchAttr = ev_conf.GetTesterChannelAttr(reg_off);
  int32 data = read_std(reg_name, reg_off);

  if (tchAttr->IsAttrFlagSet(evAttr_PECHV)) {
      const int32 PR_BIT = BIT_16; // Readback of PE relay control bit for PECHV
      const int32 BR_BIT = BIT_17; // Readback of BUS relay control bit for PECHV
      const int32 AT_BIT = BIT_18; // Readback of Attenuator relay control for PECHV
      const int32 BP_BIT = BIT_19; // Readback of Attenuator By-Pass relay control for PECHV
      const int32 DT_BIT = BIT_20; // Readback of DUT relay control bit for PECHV
      const int32 READBACK_BIT_MASK = PR_BIT | BR_BIT | AT_BIT | BP_BIT | DT_BIT;
      int32 ReadBackBits = 0;      // Readback Bit Settings

      int32 dclcr_data = read_std(DCLCR, reg_off);
      int32 ppmucr_data = read_std(PPMUCR, reg_off);

      if ((data & PERLY_PE_BIT) || ((data & PERLY_PP_BIT) && (data & PERLY_ME_BIT)) || ((data & PERLY_BS_BIT) && (data & PERLY_ME_BIT))) {
          ReadBackBits |= DT_BIT;
      }

      if (((data & PERLY_BS_BIT) && (data & PERLY_ME_BIT)) || ((data & PERLY_BS_BIT) && (data & PERLY_PP_BIT))) {
          ReadBackBits |= BR_BIT;
      }


      data = (data & ~READBACK_BIT_MASK) | ReadBackBits; // Add proper readback bit settings to the data
      registerbuf.write(reg_name, reg_off, data); // Put it directly into register, since ReadBackBits are read only.
  }

  return(data); // data
}


//******************************************************************************
// GPERLY simulator register is simply a pass through to the PERLY register.
//******************************************************************************
int32 read_GPERLY(int32 reg_name, int32 reg_off) {
   return read_PERLY(reg_name, reg_off);
}

const int32 PPBUG_SBUSY_BIT = BIT_0;

/* *****************************************************************************
 * Just calls read_std() until issues with SBUSY bit are resolved.
 * *****************************************************************************/
int32 read_PPBUG(int32 reg_name, int32 reg_off)
{
  int32 data = read_std(reg_name, reg_off);
/*
  if (data & PPBUG_SBUSY_BIT) { // SBUSY Bit is set
      registerbuf.write(reg_name, reg_off, data & ~PPBUG_SBUSY_BIT); // Write SBUSY Bit to 0 using SBUSY write enable.
  }
*/
  return(data); // Return the orignal data
}


/* ***************************************************************************** */

int32 write_IGINS(int32 reg_name, int32 reg_off, int32 data)
{
  // Since this is global register - write to data storage arrays for each PATI type
  // It is not necessary to write to format 16 and AC since all registers on
  // PECVX are the same
  // Store and reset exec bit so autoincrement will not happen with each write
  write__IGINS4 (reg_name, reg_off, data);
  return(0);
}

/* ***************************************************************************** */

int32 write__IGINS4(int32 , int32 reg_off, int32 data)
{
  // Assume that all registers on a PECVX are the same
  int32 addr = cpm_ptr & EVs_CPM_VEC_MASK;
  if (all_pin_write) {
      if (bibb_transfer_mode) {
	  // Transfer data from the BIBB holding register ignoring input data
	  for (int ii = 0; ii < PINS_PER_TPA/DNT_PINS_PER_PEC; ii ++) {
	      registerbuf.get_tester_mem()->cpm_inst[ii][addr] =
		registerbuf.get_tester_mem()->bibb_holding4[ii*(DNT_PINS_PER_PEC/DNT_PINS_PER_PATI)];
	  }
      }
      else {
	  for (int ii = 0; ii < PINS_PER_TPA/DNT_PINS_PER_PEC; ii ++) {
	    registerbuf.get_tester_mem()->cpm_inst[ii][addr] = data;
	  }
      }
  }
  else
      registerbuf.get_tester_mem()->cpm_inst[reg_off/DNT_PINS_PER_PEC][addr] = data;

  if (ExecBitOn)
      cpm_ptr++;
  return(0);
}

/* ***************************************************************************** */

int32 write__IGINS16(int32 , int32 reg_off, int32 data)
{
  int32 addr = cpm_ptr & EVs_CPM_VEC_MASK;
  if (all_pin_write) {
      if (bibb_transfer_mode) {
	  // Transfer data from the BIBB holding register ignoring input data
	  for (int ii = 0; ii < PINS_PER_TPA/DNT_PINS_PER_PEC; ii ++) {
	      registerbuf.get_tester_mem()->cpm_inst[ii][addr] =
		registerbuf.get_tester_mem()->bibb_holding16[ii];
	  }
      }
      else {
	  for (int ii = 0; ii < PINS_PER_TPA/DNT_PINS_PER_PEC; ii ++) {
	      registerbuf.get_tester_mem()->cpm_inst[ii][addr] = data;
	  }
      }
  }
  else   // write individual instance of register
      registerbuf.get_tester_mem()->cpm_inst[reg_off/DNT_PINS_PER_PEC][addr] = data;

  if (ExecBitOn)
      cpm_ptr++;

  return(0);
}

/* ***************************************************************************** */

int32 write_IGDAT(int32 reg_name, int32 reg_off, int32 data)
{
  // Since this is global register - write to data storage arrays for each PATI type
  write__IGDAT4 (reg_name, reg_off, data);
  return(0);
}

/* ***************************************************************************** */

int32 write__IGDAT4(int32 reg_name, int32 reg_off, int32 data)
{
  // Assume that all registers on a PECVX are the same
  int32 addr = cpm_ptr & EVs_CPM_VEC_MASK;
  if (all_pin_write) {
      if (bibb_transfer_mode) {
	  // Transfer data from the BIBB holding register ignoring input data
	  for (int ii = 0; ii < PINS_PER_TPA/DNT_PINS_PER_PEC; ii ++) {
	      registerbuf.get_tester_mem()->cpm_data[ii][addr] =
		registerbuf.get_tester_mem()->bibb_holding4[ii*(DNT_PINS_PER_PEC/DNT_PINS_PER_PATI)];
	  }
      }
      else {
	  for (int ii = 0; ii < PINS_PER_TPA/DNT_PINS_PER_PEC; ii ++) {
	    registerbuf.get_tester_mem()->cpm_data[ii][addr] = data & simreg[reg_name].write_mask;
	  }
      }
  }
  else
      registerbuf.get_tester_mem()->cpm_data[reg_off/DNT_PINS_PER_PEC][addr] = data & simreg[reg_name].write_mask;

  if (ExecBitOn)
      cpm_ptr++;
  return(0);
}

/* ***************************************************************************** */

int32 write__IGDAT16(int32 reg_name, int32 reg_off, int32 data)
{
  int32 addr = cpm_ptr & EVs_CPM_VEC_MASK;
  if (all_pin_write) {
      if (bibb_transfer_mode) {
	  // Transfer data from the BIBB holding register ignoring input data
	  for (int ii = 0; ii < PINS_PER_TPA/DNT_PINS_PER_PEC; ii ++) {
	      registerbuf.get_tester_mem()->cpm_data[ii][addr] =
		registerbuf.get_tester_mem()->bibb_holding16[ii];
	  }
      }
      else {
	  for (int ii = 0; ii < PINS_PER_TPA/DNT_PINS_PER_PEC; ii ++) {
	      registerbuf.get_tester_mem()->cpm_data[ii][addr] = data & simreg[reg_name].write_mask;
	  }
      }
  }
  else   // write individual instance of register
      registerbuf.get_tester_mem()->cpm_data[reg_off/DNT_PINS_PER_PEC][addr] = data & simreg[reg_name].write_mask;

  if (ExecBitOn)
      cpm_ptr++;

  return(0);
}

/* ***************************************************************************** */

int32 write_DPACM(int32 reg_name, int32 reg_off, int32 data)
{
  // Since this is global register - write to data storage arrays for each PATI type
  write__DPACM16 (reg_name, reg_off, data);
  return(0);
}

/* ***************************************************************************** */

int32 write__DPACM16(int32 reg_name, int32 reg_off, int32 data)
{
  int32 addr = cpm_vec_pt & EVs_CPM_VEC_MASK;
  if (all_pin_write) {
      if (bibb_transfer_mode) {
	  // Transfer data from the BIBB holding register ignoring input data
	  for (int ii = 0; ii < PINS_PER_TPA/DNT_PINS_PER_PEC; ii ++) {
	      registerbuf.get_tester_mem()->dpm_inst[ii][addr] =
		registerbuf.get_tester_mem()->bibb_holding16[ii];
	  }
      }
      else {
	  for (int ii = 0; ii < PINS_PER_TPA/DNT_PINS_PER_PEC; ii ++) {
	      registerbuf.get_tester_mem()->dpm_inst[ii][addr] = data & simreg[reg_name].write_mask;
	  }
      }
  }
  else   // write individual instance of register
      registerbuf.get_tester_mem()->dpm_inst[reg_off/DNT_PINS_PER_PEC][addr] = data & simreg[reg_name].write_mask;

  if (ExecBitOn)
      cpm_vec_pt++;

  return(0);
}

/* ***************************************************************************** */

int32 write_DPAIM0(int32 reg_name, int32 , int32 data)
{
  registerbuf.get_tester_mem()->dpm_rpts0[(dpm_vec_pt & EVs_VEC_MASK)/DNT_VECTS_PER_REG] = data & simreg[reg_name].write_mask;
  if (ExecBitOn)
      dpm_vec_pt += DNT_VECTS_PER_REG;
  return(0);
}

/* ***************************************************************************** */

int32 write__DPAIM016(int32 reg_name, int32 reg_off, int32 data)
{
  write_DPAIM0 (reg_name, reg_off, data);
  return(0);
}

/* ***************************************************************************** */

int32 write_DPAIM1(int32 reg_name, int32 , int32 data)
{
  registerbuf.get_tester_mem()->dpm_rpts1[(dpm_vec_pt & EVs_VEC_MASK)/DNT_VECTS_PER_REG] = data & simreg[reg_name].write_mask;
  if (ExecBitOn)
      dpm_vec_pt += DNT_VECTS_PER_REG;
  return(0);
}

/* ***************************************************************************** */

int32 write__DPAIM116(int32 reg_name, int32 reg_off, int32 data)
{
  write_DPAIM1 (reg_name, reg_off, data);
  return(0);
}

/* ***************************************************************************** */

int32 write_FADPM(int32 reg_name, int32 reg_off, int32 data)
{
    if (all_pin_write)
        for (int ii = 0; ii < PINS_PER_TPA; ii++) { 
	    registerbuf.get_tester_mem()->dpm_vec[ii][(dpm_vec_pt & EVs_VEC_MASK)/DNT_VECTS_PER_REG] = data & simreg[reg_name].write_mask;	    
        }
    else 
        registerbuf.get_tester_mem()->dpm_vec[reg_off][(dpm_vec_pt & EVs_VEC_MASK)/ DNT_VECTS_PER_REG] = data & simreg[reg_name].write_mask;
    if (ExecBitOn) {
        dpm_vec_pt += DNT_VECTS_PER_REG;
	// 32ch mode pins are accessed 8 vectors at a time
	evTestChAttr* tchAttr = ev_conf.GetTesterChannelAttr(reg_off);
	if (tchAttr->IsAttrFlagSet(evAttr_MD32CH))
	    dpm_vec_pt += DNT_VECTS_PER_REG;
    }
    return(0);
}

/* **************************************************************************** */

int32 write_FACPM(int32 reg_name, int32 reg_off, int32 data)
{
    int32 addr = (cpm_vec_pt & EVs_CPM_VEC_MASK)/DNT_CPM_VECTS_PER_REG;
    if (all_pin_write) {
        if (bibb_transfer_mode) {
	    // Transfer data from the BIBB holding register ignoring input data
            for (int ii = 0; ii < PINS_PER_TPA; ii += DNT_PINS_PER_PATI) {
	        registerbuf.get_tester_mem()->cpm_vec[ii + (reg_off & 0x3)][addr] = 
		    registerbuf.get_tester_mem()->bibb_holding4[ii/DNT_PINS_PER_PATI] & simreg[reg_name].write_mask;
	    }
	}
	else {
            for (int ii = 0; ii < PINS_PER_TPA; ii++) {
	        registerbuf.get_tester_mem()->cpm_vec[ii][addr] = data & simreg[reg_name].write_mask;
	    }
	}
    }
    else
	registerbuf.get_tester_mem()->cpm_vec[reg_off][addr] = data & simreg[reg_name].write_mask;
    if (ExecBitOn)
        cpm_vec_pt += DNT_CPM_VECTS_PTR_INCR;

    return(0);
}

/* **************************************************************************** */

int32 write_PEBIBBMD(int32 reg_name, int32 , int32 data)
{
  // handle flag for parallel data transfers using BIBB holding register
  if (data & simreg[reg_name].mask_bits) {
      bibb_transfer_mode = (data & 0x1);	/* get bibb transfer bit */
      registerbuf.write(reg_name, 0, data);
    }
  return(0);
}

/* **************************************************************************** */

int32 write_IGSTART(int32 reg_name, int32 reg_off, int32 data)
{
  cpm_ptr = data & 0xFFF;
  write_std(reg_name, reg_off, data);
  return(0);
}

/* ***************************************************************************** */

int32 write__IGSTART4(int32 reg_name, int32 reg_off, int32 data)
{
  write_IGSTART (reg_name, reg_off, data);
  return(0);
}

/* ***************************************************************************** */

int32 write__IGSTART16(int32 reg_name, int32 reg_off, int32 data)
{
  write_IGSTART (reg_name, reg_off, data);
  return(0);
}

/* ***************************************************************************** */

int32 write_FAFMTMD(int32 , int32 reg_off, int32 data)
{
  write_std(FAFMTMD, reg_off, data);
  return 0;
}

/* ***************************************************************************** */

int32 write_FATG1(int32 /* reg_name */, int32 reg_off, int32 data)
{
    write_TGD1(TGD1, reg_off, data);
    write_TGR1(TGR1, reg_off, data);
    return(0);
}

/* ***************************************************************************** */

int32 write_FATG2(int32 /* reg_name */, int32 reg_off, int32 data)
{
    write_TGD2(TGD2, reg_off, data);
    write_TGR2(TGR2, reg_off, data);
    return(0);
}

/* ***************************************************************************** */

int32 write_FATG3(int32 /* reg_name */, int32 reg_off, int32 data)
{
    write_TGD3(TGD3, reg_off, data);
    write_TGR3(TGR3, reg_off, data);
    return(0);
}

/* ***************************************************************************** */

int32 write_FATG4(int32 /* reg_name */, int32 reg_off, int32 data)
{
    write_TGD4(TGD4, reg_off, data);
    write_TGR4(TGR4, reg_off, data);
    return(0);
}

/* ***************************************************************************** */

int32 write_FATG12EV(int32 /* reg_name */, int32 reg_off, int32 data)
{
    write_TGD12EV(TGD12EV, reg_off, data);
    write_TGR12EV(TGR12EV, reg_off, data);
    return(0);
}

/* **************************************************************************** */

int32 write_FATSPTR(int32 reg_name, int32 reg_off, int32 data)
{
  write_std(reg_name, reg_off, data);
  return(0);
}

/* **************************************************************************** */

int32 write_FATSPTR_MSD(int32 /*reg_name*/, int32 reg_off, int32 data)
{
  int32	 data_msd = ((data & 0xFFFFFFCF) | ((data << 1) & 0x20) | ((data >> 1) & 0x10));
  write_std(FATSPTR, reg_off, data_msd);
  return(0);
}

/* **************************************************************************** */

int32 write_FASCPER(int32 reg_name, int32 reg_off, int32 data)
{
  int ltsa = read_std (TSPLTSA, reg_off) & EVs_PER_MASK;
  unsigned32 wp_mask = get_wp_mask (reg_name, data);
  unsigned32 old_data = (registerbuf.get_tester_mem()->fascper[(reg_off / NUM_PINS_SHARING_SYNC_PER) & (NUM_SYNC_PER_INSTANCES - 1)][ltsa]) & ~wp_mask;
  registerbuf.get_tester_mem()->fascper[(reg_off / NUM_PINS_SHARING_SYNC_PER) & (NUM_SYNC_PER_INSTANCES - 1)][ltsa] = old_data | (data & wp_mask & simreg[reg_name].write_mask);
  return(0);
}

/* ***************************************************************************** */

int32 write_TSPER(int32, int32 , int32 data)
{
  ev_sim_mem_t *ptr = registerbuf.get_tester_mem();
  for (int seg = 0; seg < EV_FX_NUM_SEGS; seg++) {
    if (ptr -> segen & (1 << seg)) {
      unsigned32 segbds = ptr -> segboards[seg];
      if (segbds != 0) {
        for (int bd = 0; bd < 32; bd++) {
          if (segbds & (1 << bd)) {
            ptr -> tsper[bd][ptr -> tsper_ptr[bd] & EVs_PER_MASK] = data;
            if (ExecBitOn)
              ptr -> tsper_ptr[bd]++;
          }
        }
      }
    }
  }
  return(0);
}

/* ***************************************************************************** */

int32 write__TSPER4(int32, int32 reg_off, int32 data)
{
//  write_TSPER (0, reg_off, data);
  return(0);
}

/* ***************************************************************************** */

int32 write__TSPER16(int32, int32 reg_off, int32 data)
{
//  write_TSPER (0, reg_off, data);
  return(0);
}

/* ***************************************************************************** */

int32 write_TSSMODE(int32 reg_name, int32 reg_off, int32 data)
{
  write_std(reg_name, reg_off, data & 0xFFFFFFFE);
  return(0);
}

/* ***************************************************************************** */

int32 write__TSSMODE4(int32 reg_name, int32 reg_off, int32 data)
{
  write_TSSMODE (reg_name, reg_off, data);
  return(0);
}

/* ***************************************************************************** */

int32 write__TSSMODE16(int32 reg_name, int32 reg_off, int32 data)
{
  write_TSSMODE (reg_name, reg_off, data);
  return(0);
}

/* ***************************************************************************** */

int32 write_CPMPTR (int32 , int32 , int32 data)
{
  cpm_vec_pt = data;
  return(0);
}

/* **************************************************************************** */

int32 write__CPMPTR4 (int32 reg_name, int32 reg_off, int32 data)
{
  write_CPMPTR (reg_name, reg_off, data);
  return(0);
}

/* **************************************************************************** */

int32 write__CPMPTR16 (int32 reg_name, int32 reg_off, int32 data)
{
  write_CPMPTR (reg_name, reg_off, data);
  return(0);
}

/* **************************************************************************** */

int32 write_CPMPTR_D2 (int32 , int32 , int32 data)
{
  cpm_vec_pt = data;
  return(0);
}

/* **************************************************************************** */

int32 write_CPMPTR_APG (int32 , int32 , int32 data)
{
  cpm_vec_pt = data;
  return(0);
}

/* **************************************************************************** */

int32 write_DPASTR(int32 , int32 , int32 data)
{
  dpm_vec_pt = data;
  return(0);
}

/* **************************************************************************** */

int32 write__DPASTR4(int32 reg_name, int32 reg_off, int32 data)
{
  write_DPASTR (reg_name, reg_off, data);
  return(0);
}

/* **************************************************************************** */

int32 write__DPASTR16(int32 reg_name, int32 reg_off, int32 data)
{
  write_DPASTR (reg_name, reg_off, data);
  return(0);
}

/* **************************************************************************** */

int32 write_DPASTRS(int32 reg_name, int32 reg_off, int32 data)
{
  write_DPASTR (reg_name, reg_off, data);
  return(0);
}

/* **************************************************************************** */

int32 write_TSPLTSA(int32 reg_name, int32 reg_off, int32 data)
{
  ev_sim_mem_t *ptr = registerbuf.get_tester_mem();
  for (int seg = 0; seg < EV_FX_NUM_SEGS; seg++) {
    if (ptr -> segen & (1 << seg)) {
      unsigned32 segbds = ptr -> segboards[seg];
      if (segbds != 0) {
        for (int bd = 0; bd < 32; bd++) {
          if (segbds & (1 << bd)) {
            ptr -> tsper_ptr[bd] = data;
            write_std(reg_name, reg_off, data);
          }
        }
      }
    }
  }
  return(0);
}

/* **************************************************************************** */

int32 write__TSPLTSA4(int32 reg_name, int32 reg_off, int32 data)
{
//  write_TSPLTSA (reg_name, reg_off, data);
  return(0);
}

/* **************************************************************************** */

int32 write__TSPLTSA16(int32 reg_name, int32 reg_off, int32 data)
{
//  write_TSPLTSA (reg_name, reg_off, data);
  return(0);
}

/* **************************************************************************** */

int32 write_TSCLTSA(int32 reg_name, int32 reg_off, int32 data)
{
  // Since this is global register - write to data storage arrays for each PATI type
  write__TSCLTSA16 (reg_name, reg_off, data);
  return(0);
}

/* **************************************************************************** */

int32 write__TSCLTSA16(int32 , int32 reg_off, int32 data)
{
  int32 addr = (cpm_vec_pt & EVs_CPM_VEC_MASK)/DNT_CPM_VECTS_PER_REG;
  if (all_pin_write) {
      if (bibb_transfer_mode) {
	  // Transfer data from the BIBB holding register ignoring input data
	  for (int ii = 0; ii < PINS_PER_TPA/DNT_PINS_PER_PEC; ii ++) {
	      registerbuf.get_tester_mem()->cpm_tsper[ii][addr] =
		registerbuf.get_tester_mem()->bibb_holding16[ii];
	  }
      }
      else {
	  for (int ii = 0; ii < PINS_PER_TPA/DNT_PINS_PER_PEC; ii ++) {
	      registerbuf.get_tester_mem()->cpm_tsper[ii][addr] = data;
	  }
      }
  }
  else   // write individual instance of register
      registerbuf.get_tester_mem()->cpm_tsper[reg_off/DNT_PINS_PER_PEC][addr] = data;

  if (ExecBitOn)
      cpm_vec_pt += DNT_CPM_VECTS_PTR_INCR;

  return(0);
}

/* **************************************************************************** */

int32 write_TSDLTSA(int32 , int32 , int32 data)
{
  registerbuf.get_tester_mem()->dpm_tsper[(dpm_vec_pt & EVs_VEC_MASK)/DNT_VECTS_PER_REG] = data;
  if (ExecBitOn)
      dpm_vec_pt += DNT_VECTS_PER_REG;
  return(0);
}

/* **************************************************************************** */

int32 write__TSDLTSA16(int32 reg_name, int32 reg_off, int32 data)
{
  write_TSDLTSA (reg_name, reg_off, data);
  return(0);
}

/* **************************************************************************** */

int32 write_SDDPDAC( int32 , int32 , int32  )
{
   return(0);
}

/* ***************************************************************************** */

int32 read_SDDPDAC(int32, int32 )
{
  return(-1);
}
 
/* **************************************************************************** */
 
 
int32 write_CTCCON (int32 , int32 reg_off, int32 data)
{
  registerbuf.get_tester_mem()->cpm_apg_rec[reg_off/DNT_PINS_PER_PATI][(cpm_vec_pt & EVs_CPM_VEC_MASK)/DNT_CPM_VECTS_PER_REG] = data;
  if (ExecBitOn)
      cpm_vec_pt += DNT_VECTS_PER_REG;
  return(0);
}
 
/* **************************************************************************** */
 
int32 write_DPREC (int32 , int32 , int32 data)
{
  registerbuf.get_tester_mem()->dpm_rec[(dpm_vec_pt & EVs_VEC_MASK)/DNT_VECTS_PER_REG] = data;
  if (ExecBitOn)
      dpm_vec_pt += DNT_VECTS_PER_REG;
  return(0);
}

/* **************************************************************************** */
 
int32 write_APGINS (int32 reg_name, int32 reg_off, int32 data)
{
  write__APGINS4(reg_name, reg_off, data);
  return(0);
}
 
/* **************************************************************************** */
 
int32 write__APGINS4 (int32 , int32 reg_off, int32 data)
{
  // Assume that all registers on a PECVX are the same
  int32 addr = (cpm_vec_pt & EVs_CPM_VEC_MASK)/APG_VECTS_PER_REG;
  if (all_pin_write) {
      if (bibb_transfer_mode) {
	  // Transfer data from the BIBB holding register ignoring input data
	  for (int ii = 0; ii < PINS_PER_TPA/DNT_PINS_PER_PEC; ii ++) {
	      registerbuf.get_tester_mem()->cpm_apg_ins[ii][addr] =
		registerbuf.get_tester_mem()->bibb_holding4[ii*(DNT_PINS_PER_PEC/DNT_PINS_PER_PATI)];
	  }
      }
      else {
	  for (int ii = 0; ii < PINS_PER_TPA/DNT_PINS_PER_PEC; ii ++) {
	    registerbuf.get_tester_mem()->cpm_apg_ins[ii][addr] = data;
	  }
      }
  }
  else
      registerbuf.get_tester_mem()->cpm_apg_ins[reg_off/DNT_PINS_PER_PATI][addr] = data;

  if (ExecBitOn)
      cpm_vec_pt += APG_VECTS_PTR_INCR;
  return(0);
}

/* **************************************************************************** */
int32 write_PMDG (int32 reg_name, int32 reg_off, int32 data)
{
  dlog_mode = data & DNT_DLOG_MODE_MASK; 
  write_std(reg_name, reg_off, data);
  return(0);
}
 
/* ***************************************************************************** */

int32 write__PMDG4 (int32 reg_name, int32 reg_off, int32 data)
{
  write_PMDG (reg_name, reg_off, data);
  return(0);
}
 
/* ***************************************************************************** */

int32 write__PMDG16 (int32 reg_name, int32 reg_off, int32 data)
{
  write_PMDG (reg_name, reg_off, data);
  return(0);
}
 
/* ***************************************************************************** */ 

int32 write_LGPTR (int32 reg_name, int32 reg_off, int32 data)
{
  registerbuf.get_tester_mem()->dlog_ptr = data & DNT_DLOG_PTR_MASK; 
  write_std(reg_name, reg_off, data);
  return(0);
}
 
/* ***************************************************************************** */

int32 write__LGPTR4 (int32 reg_name, int32 reg_off, int32 data)
{
  write_LGPTR (reg_name, reg_off, data);
  return(0);
}
 
/* ***************************************************************************** */

int32 write__LGPTR16 (int32 reg_name, int32 reg_off, int32 data)
{
  write_LGPTR (reg_name, reg_off, data);
  return(0);
}
 
/* ***************************************************************************** */
 
int32 write__FAILS16 (int32 , int32 reg_off, int32 data)
{
  if ((dlog_mode == EVr_DNT_DLOGB) || (dlog_mode == EVr_DNT_DLOGC)) //DLOGB or DLOGC
  {
     registerbuf.get_tester_mem()->f16_dlog[reg_off/EV_DLOG16_PER_LOGLOC][registerbuf.get_tester_mem()->dlog_ptr] = data;
     fails16 = data;
  }
  return(0);
}
/* **************************************************************************** */

int32 write__FAILS8 (int32 , int32 reg_off, int32 data)
{
  if ((dlog_mode == EVr_DNT_DLOGA) || (dlog_mode == EVr_DNT_DLOGB) || (dlog_mode == EVr_DNT_DLOGC)) //DLOGA or DLOGB or DLOGC
  {
      registerbuf.get_tester_mem()->f_dlog[reg_off/EV_DLOG_PER_LOGLOC][registerbuf.get_tester_mem()->dlog_ptr] = data;
      fails8 = data;
  }
  return(0);
}

void internal_write_FAILSD8(int reg_off, int start, int end, int data)
{
    if ((reg_off >= 0) && (reg_off < 1024) && (start <= end)) {
        for (int ii = start; ii <= end; ii++)
            registerbuf.get_tester_mem()->f_dlog[reg_off/EV_DLOG_PER_LOGLOC][ii] = data;
    }
}

/* **************************************************************************** */

int32 write__PLOG16 (int32 , int32 reg_off, int32 data)
{
  if ((dlog_mode == EVr_DNT_DLOGB) || (dlog_mode == EVr_DNT_DLOGC)) //DLOGB or DLOGC
  {
      registerbuf.get_tester_mem()->p16_dlog[reg_off/EV_DLOG16_PER_LOGLOC][registerbuf.get_tester_mem()->dlog_ptr] = data;
      plog16 = data;
  }
  return(0);
}

/* **************************************************************************** */

int32 write__PLOG4 (int32 , int32 reg_off, int32 data)
{
  if ((dlog_mode == EVr_DNT_DLOGB) || (dlog_mode == EVr_DNT_DLOGC)) //DLOGB or DLOGC
  {
      registerbuf.get_tester_mem()->p4_dlog[reg_off/EV_DLOG4_PER_LOGLOC][registerbuf.get_tester_mem()->dlog_ptr] = data;
      plog4 = data;
  }
  return(0);
}

/* **************************************************************************** */

int32 write_SQCN(int32 reg_name, int32 reg_off, int32 data)
{
    // Since this is global register - write to data storage arrays for each PATI type
    // Store and reset exec bit so autoincrement will not happen with each write
    boolean original_ExecBitOn = ExecBitOn;
    ExecBitOn = FALSE;
    write__SQCN4(reg_name, reg_off, data);
    // reset exec bit to original value and autoincrement if applicable
    ExecBitOn = original_ExecBitOn;
    write__SQCN16(reg_name, reg_off, data);
    return(0);
}

/* **************************************************************************** */

int32 write__SQCN4(int32 , int32 reg_off, int32 data)
{
    int32 addr = (dpm_vec_pt & EVs_VEC_MASK)/DNT_VECTS_PER_REG;
    if (all_pin_write) {
        if (bibb_transfer_mode) {
	    // Transfer data from the BIBB holding register ignoring input data
	    for (int ii = 0; ii < PINS_PER_TPA; ii += DNT_PINS_PER_PATI) {
	        registerbuf.get_tester_mem()->dpm_vec[ii + 2][addr] =
		  registerbuf.get_tester_mem()->bibb_holding4[ii/DNT_PINS_PER_PATI];
	    }
	}
	else {
	    for (int ii = 0; ii < PINS_PER_TPA; ii += DNT_PINS_PER_PATI) {
	        registerbuf.get_tester_mem()->dpm_vec[ii + 2][addr] = data;
	    }
	}
	// also write this array for any all_pin writes
	registerbuf.get_tester_mem()->sqcn_data[addr] = data;
    }
    else
        registerbuf.get_tester_mem()->dpm_vec[(reg_off & 0xFFFC) + 2][addr] = data;

    if (ExecBitOn)
        dpm_vec_pt += DNT_VECTS_PER_REG;
    return(0);
}

/* **************************************************************************** */

int32 write__SQCN16(int32 , int32 reg_off, int32 data)
{
    int32 addr = (dpm_vec_pt & EVs_VEC_MASK)/DNT_VECTS_PER_REG;
    if (all_pin_write) {
        if (bibb_transfer_mode) {
	    // Transfer data from the BIBB holding register ignoring input data
	    for (int ii = 0; ii < PINS_PER_TPA/DNT_PINS_PER_PEC; ii++) {
	        registerbuf.get_tester_mem()->sqcn_control[ii][addr] =
		  registerbuf.get_tester_mem()->bibb_holding16[ii];
	    }
	}
	else {
	    for (int ii = 0; ii < PINS_PER_TPA/DNT_PINS_PER_PEC; ii++) {
	        registerbuf.get_tester_mem()->sqcn_control[ii][addr] = data;
	    }
	}
    }
    else {
        // write individual instance of register
        registerbuf.get_tester_mem()->sqcn_control[reg_off/DNT_PINS_PER_PEC][addr] = data;
    }

    if (ExecBitOn)
        dpm_vec_pt += DNT_VECTS_PER_REG;
    return(0);
}

/* **************************************************************************** */

int32 write_SQSA(int32 reg_name, int32 reg_off, int32 data)
{
    // Since this is global register - write to data storage arrays for each PATI type
    // Store and reset exec bit so autoincrement will not happen with each write
    boolean original_ExecBitOn = ExecBitOn;
    ExecBitOn = FALSE;
    write__SQSA4(reg_name, reg_off, data);
    // reset exec bit to original value and autoincrement if applicable
    ExecBitOn = original_ExecBitOn;
    write__SQSA16(reg_name, reg_off, data);
    return(0);
}

/* **************************************************************************** */

int32 write__SQSA4(int32 , int32 reg_off, int32 data)
{
    int32 addr = (dpm_vec_pt & EVs_VEC_MASK)/DNT_VECTS_PER_REG;
    if (all_pin_write) {
        if (bibb_transfer_mode) {
	    // Transfer data from the BIBB holding register ignoring input data
	    for (int ii = 0; ii < PINS_PER_TPA; ii += DNT_PINS_PER_PATI) {
	        registerbuf.get_tester_mem()->dpm_vec[ii][addr] =
		  registerbuf.get_tester_mem()->bibb_holding4[ii/DNT_PINS_PER_PATI];
	    }
	}
	else {
	    for (int ii = 0; ii < PINS_PER_TPA; ii += DNT_PINS_PER_PATI) {
	        registerbuf.get_tester_mem()->dpm_vec[ii][addr] = data;
	    }
	}
	// also write this array for any all_pin writes
	registerbuf.get_tester_mem()->sqsa_data[addr] = data;
    }
    else
        registerbuf.get_tester_mem()->dpm_vec[(reg_off & 0xFFFC)][addr] = data;

    if (ExecBitOn)
        dpm_vec_pt += DNT_VECTS_PER_REG;
    return(0);
}

/* **************************************************************************** */

int32 write__SQSA16(int32 , int32 reg_off, int32 data)
{
    int32 addr = (dpm_vec_pt & EVs_VEC_MASK)/DNT_VECTS_PER_REG;
    if (all_pin_write) {
        if (bibb_transfer_mode) {
	    // Transfer data from the BIBB holding register ignoring input data
	    for (int ii = 0; ii < PINS_PER_TPA/DNT_PINS_PER_PEC; ii++) {
	        registerbuf.get_tester_mem()->sqsa_control[ii][addr] =
		  registerbuf.get_tester_mem()->bibb_holding16[ii];
	    }
	}
	else {
	    for (int ii = 0; ii < PINS_PER_TPA/DNT_PINS_PER_PEC; ii++) {
	        registerbuf.get_tester_mem()->sqsa_control[ii][addr] = data;
	    }
	}
    }
    else {
        // write individual instance of register
        registerbuf.get_tester_mem()->sqsa_control[reg_off/DNT_PINS_PER_PEC][addr] = data;
    }

    if (ExecBitOn)
        dpm_vec_pt += DNT_VECTS_PER_REG;
    return(0);
}

/* **************************************************************************** */

int32 write_SQSO(int32 reg_name, int32 reg_off, int32 data)
{
    // Since this is global register - write to data storage arrays for each PATI type
    // Store and reset exec bit so autoincrement will not happen with each write
    boolean original_ExecBitOn = ExecBitOn;
    ExecBitOn = FALSE;
    write__SQSO4(reg_name, reg_off, data);
    // reset exec bit to original value and autoincrement if applicable
    ExecBitOn = original_ExecBitOn;
    write__SQSO16(reg_name, reg_off, data);
    return(0);
}

/* **************************************************************************** */

int32 write__SQSO4(int32 , int32 reg_off, int32 data)
{
    int32 addr = (dpm_vec_pt & EVs_VEC_MASK)/DNT_VECTS_PER_REG;
    if (all_pin_write) {
        if (bibb_transfer_mode) {
	    // Transfer data from the BIBB holding register ignoring input data
	    for (int ii = 0; ii < PINS_PER_TPA; ii += DNT_PINS_PER_PATI) {
	        registerbuf.get_tester_mem()->dpm_vec[ii + 1][addr] =
		  registerbuf.get_tester_mem()->bibb_holding4[ii/DNT_PINS_PER_PATI];
	    }
	}
	else {
	    for (int ii = 0; ii < PINS_PER_TPA; ii += DNT_PINS_PER_PATI) {
	        registerbuf.get_tester_mem()->dpm_vec[ii + 1][addr] = data;
	    }
	}
	// also write this array for any all_pin writes
	registerbuf.get_tester_mem()->sqso_data[addr] = data;
    }
    else
        registerbuf.get_tester_mem()->dpm_vec[(reg_off & 0xFFFC) + 1][addr] = data;

    if (ExecBitOn)
        dpm_vec_pt += DNT_VECTS_PER_REG;
    return(0);
}

/* **************************************************************************** */

int32 write__SQSO16(int32 , int32 reg_off, int32 data)
{
    int32 addr = (dpm_vec_pt & EVs_VEC_MASK)/DNT_VECTS_PER_REG;
    if (all_pin_write) {
        if (bibb_transfer_mode) {
	    // Transfer data from the BIBB holding register ignoring input data
	    for (int ii = 0; ii < PINS_PER_TPA/DNT_PINS_PER_PEC; ii++) {
	        registerbuf.get_tester_mem()->sqso_control[ii][addr] =
		  registerbuf.get_tester_mem()->bibb_holding16[ii];
	    }
	}
	else {
	    for (int ii = 0; ii < PINS_PER_TPA/DNT_PINS_PER_PEC; ii++) {
	        registerbuf.get_tester_mem()->sqso_control[ii][addr] = data;
	    }
	}
    }
    else {
        // write individual instance of register
        registerbuf.get_tester_mem()->sqso_control[reg_off/DNT_PINS_PER_PEC][addr] = data;
    }

    if (ExecBitOn)
        dpm_vec_pt += DNT_VECTS_PER_REG;
    return(0);
}

/*********************************************************************************/

int32 write_SEGEN (int32 , int32 reg_off, int32 data)
{
  if (data & 0x10000)
      registerbuf.get_tester_mem()->segen = data & 0xFFFF;
  write_std(_FCSEGEN, reg_off, data);
  return (0);
}

/*********************************************************************************/

int32 write_SEGID (int32, int32 reg_off, int32 data)
{
    int seg = data & 0xF;
    if (all_pin_write) {
        for (int bd = 0; bd < 32; bd++)
            registerbuf.write(SEGID, bd << 4, data);
        if (data & 0x10) {
            for (int ii = 0; ii < EV_FX_NUM_SEGS; ii++)
                registerbuf.get_tester_mem()->segboards[ii] = 0;
            registerbuf.get_tester_mem()->segboards[seg] = 0xFFFFFFFF;
        }
        return 0;
    }
    if (data & 0x10) {
        int board = (reg_off >> 4) & 0x1F;
        int orig_seg = registerbuf.read(SEGID, reg_off & 0x1FF) & 0xF;
        if (seg != orig_seg)
            registerbuf.get_tester_mem()->segboards[orig_seg] &= ~(1 << board);
        registerbuf.get_tester_mem()->segboards[seg] |= (1 << board);
    }
    registerbuf.write(SEGID, reg_off & 0x1FF, data);
    return 0;
}

int32 read_SEGID(int32, int32 reg_off)
{
    return registerbuf.read(SEGID, reg_off & 0x1FF);
}


/* ***************************************************************************** */
/* VX6 read routines */
/* ***************************************************************************** */

/* ***************************************************************************** */

int32 read_IGINS(int32, int32 reg_off)
{
  // Store and reset exec bit so autoincrement will not happen with each read
  boolean original_ExecBitOn = ExecBitOn;
  ExecBitOn = FALSE;
  int32 value = read__IGINS4(0, reg_off);
  // reset exec bit to original value and autoincrement if applicable
  ExecBitOn = original_ExecBitOn;
  read__IGINS16(0, reg_off);
  return(value);
}

/* ***************************************************************************** */

int32 read__IGINS4(int32, int32 reg_off)
{
  // Assume that all registers on a PECVX are the same
  int32 addr = cpm_ptr & EVs_CPM_VEC_MASK;
  int32 value;
  if (all_pin_write) {
      if (bibb_transfer_mode) {
	  // Transfer data from the BIBB holding register ignoring input data
	  int32 index = 0;
	  for (int ii = 0; ii < PINS_PER_TPA/DNT_PINS_PER_PEC; ii ++) {
	      for (int jj = 0; jj < DNT_PINS_PER_PEC/DNT_PINS_PER_PATI; jj++) {
		  registerbuf.get_tester_mem()->bibb_holding4[index] =
		    registerbuf.get_tester_mem()->cpm_inst[ii][addr];
		  index++;
	      }
	  }
      }
      value = registerbuf.get_tester_mem()->cpm_inst[0][addr];
  }
  else
      value = registerbuf.get_tester_mem()->cpm_inst[reg_off/DNT_PINS_PER_PEC][addr];

  if (ExecBitOn)
      cpm_ptr++;
  return value;
}

/* ***************************************************************************** */

int32 read__IGINS16(int32, int32 reg_off)
{
  int32 addr = cpm_ptr & EVs_CPM_VEC_MASK;
  int32 value;
  if (all_pin_write) {
      if (bibb_transfer_mode) {
	  // Transfer data from the BIBB holding register ignoring input data
	  for (int ii = 0; ii < PINS_PER_TPA/DNT_PINS_PER_PEC; ii ++) {
	      registerbuf.get_tester_mem()->bibb_holding16[ii] =
		registerbuf.get_tester_mem()->cpm_inst[ii][addr];
	  }
      }
      value = registerbuf.get_tester_mem()->cpm_inst[0][addr];
  }
  else // read individual instance of register
      value = registerbuf.get_tester_mem()->cpm_inst[reg_off/DNT_PINS_PER_PEC][addr];

  if (ExecBitOn)
      cpm_ptr++;
  return value;
}

/* ***************************************************************************** */

int32 read_IGDAT(int32, int32 reg_off)
{
  // Store and reset exec bit so autoincrement will not happen with each read
  boolean original_ExecBitOn = ExecBitOn;
  ExecBitOn = FALSE;
  int32 value = read__IGDAT4(0, reg_off);
  // reset exec bit to original value and autoincrement if applicable
  ExecBitOn = original_ExecBitOn;
  read__IGDAT16(0, reg_off);
  return(value);
}

/* ***************************************************************************** */

int32 read__IGDAT4(int32, int32 reg_off)
{
  // Assume that all registers on a PECVX are the same
  int32 addr = cpm_ptr & EVs_CPM_VEC_MASK;
  int32 value;
  if (all_pin_write) {
      if (bibb_transfer_mode) {
	  // Transfer data from the BIBB holding register ignoring input data
	  int32 index = 0;
	  for (int ii = 0; ii < PINS_PER_TPA/DNT_PINS_PER_PEC; ii ++) {
	      for (int jj = 0; jj < DNT_PINS_PER_PEC/DNT_PINS_PER_PATI; jj++) {
		  registerbuf.get_tester_mem()->bibb_holding4[index] =
		    registerbuf.get_tester_mem()->cpm_data[ii][addr];
		  index++;
	      }
	  }
      }
      value = registerbuf.get_tester_mem()->cpm_data[0][addr];
  }
  else
      value = registerbuf.get_tester_mem()->cpm_data[reg_off/DNT_PINS_PER_PEC][addr];

  if (ExecBitOn)
      cpm_ptr++;
  return value;
}

/* ***************************************************************************** */

int32 read__IGDAT16(int32, int32 reg_off)
{
  int32 addr = cpm_ptr & EVs_CPM_VEC_MASK;
  int32 value;
  if (all_pin_write) {
      if (bibb_transfer_mode) {
	  // Transfer data from the BIBB holding register ignoring input data
	  for (int ii = 0; ii < PINS_PER_TPA/DNT_PINS_PER_PEC; ii ++) {
	      registerbuf.get_tester_mem()->bibb_holding16[ii] =
		registerbuf.get_tester_mem()->cpm_data[ii][addr];
	  }
      }
      value = registerbuf.get_tester_mem()->cpm_data[0][addr];
  }
  else // read individual instance of register
      value = registerbuf.get_tester_mem()->cpm_data[reg_off/DNT_PINS_PER_PEC][addr];

  if (ExecBitOn)
      cpm_ptr++;
  return value;
}

/* ***************************************************************************** */

int32 read_DPACM(int32, int32 reg_off)
{
  int32 value = read__DPACM16(0, reg_off);
  return(value);
}

/* ***************************************************************************** */

int32 read__DPACM16(int32, int32 reg_off)
{
  int32 addr = cpm_vec_pt & EVs_CPM_VEC_MASK;
  int32 value;
  if (all_pin_write) {
      if (bibb_transfer_mode) {
	  // Transfer data from the BIBB holding register ignoring input data
	  for (int ii = 0; ii < PINS_PER_TPA/DNT_PINS_PER_PEC; ii ++) {
	      registerbuf.get_tester_mem()->bibb_holding16[ii] =
		registerbuf.get_tester_mem()->dpm_inst[ii][addr];
	  }
      }
      value = registerbuf.get_tester_mem()->dpm_inst[0][addr];
  }
  else // read individual instance of register
      value = registerbuf.get_tester_mem()->dpm_inst[reg_off/DNT_PINS_PER_PEC][addr];

  if (ExecBitOn)
      cpm_vec_pt++;
  return value;
}

/* ***************************************************************************** */

int32 read_DPAIM0(int32, int32)
{
  int32 value = (registerbuf.get_tester_mem()->dpm_rpts0[(dpm_vec_pt & EVs_VEC_MASK)/DNT_VECTS_PER_REG]);
  if (ExecBitOn)
      dpm_vec_pt += DNT_VECTS_PER_REG;
  return(value);
}

/* ***************************************************************************** */

int32 read__DPAIM016(int32, int32)
{
  return(read_DPAIM0 (0, 0));
}

/* ***************************************************************************** */

int32 read_DPAIM1(int32, int32)
{
  int32 value = (registerbuf.get_tester_mem()->dpm_rpts1[(dpm_vec_pt & EVs_VEC_MASK)/DNT_VECTS_PER_REG]);
  if (ExecBitOn)
      dpm_vec_pt += DNT_VECTS_PER_REG;
  return(value);
}

/* ***************************************************************************** */

int32 read__DPAIM116(int32, int32)
{
  return(read_DPAIM1 (0, 0));
}

/* ***************************************************************************** */

int32 read_FADPM (int32, int32 reg_off)
{
  int32 value = registerbuf.get_tester_mem()->dpm_vec[reg_off]
		[(dpm_vec_pt & EVs_VEC_MASK)/DNT_VECTS_PER_REG];
  if (ExecBitOn) {
      dpm_vec_pt += DNT_VECTS_PER_REG;
      // 32ch mode pins are accessed 8 vectors at a time
      evTestChAttr* tchAttr = ev_conf.GetTesterChannelAttr(reg_off);
      if (tchAttr->IsAttrFlagSet(evAttr_MD32CH))
	  dpm_vec_pt += DNT_VECTS_PER_REG;
  }
  return(value);
}

/* ***************************************************************************** */

int32 read_FACPM (int32, int32 reg_off)
{
  int32 addr = (cpm_vec_pt & EVs_CPM_VEC_MASK)/DNT_CPM_VECTS_PER_REG;
  int32 value = registerbuf.get_tester_mem()->cpm_vec[reg_off][addr];

  if (all_pin_write && bibb_transfer_mode) {
      // Transfer data to the BIBB holding register
      for (int ii = 0; ii < PINS_PER_TPA; ii += DNT_PINS_PER_PATI) {
	  registerbuf.get_tester_mem()->bibb_holding4[ii/DNT_PINS_PER_PATI] =
	      registerbuf.get_tester_mem()->cpm_vec[ii + (reg_off & 0x3)][addr];
      }
  }

  if (ExecBitOn)
      cpm_vec_pt += DNT_CPM_VECTS_PTR_INCR;
  return(value);
}

/* ***************************************************************************** */

int32 read_FATG1(int32, int32 reg_off)
{
  int ltsa = read_std (FATSPTR, reg_off) & EVs_MK_MASK;
  int32 value = (registerbuf.get_tester_mem()->tg1[reg_off][ltsa]);
  return(value);
}

/* ***************************************************************************** */

int32 read_FATG2(int32, int32 reg_off)
{
  int ltsa = read_std (FATSPTR, reg_off) & EVs_MK_MASK;
  int32 value = (registerbuf.get_tester_mem()->tg2[reg_off][ltsa]);
  return(value);
}

/* ***************************************************************************** */

int32 read_FATG3(int32, int32 reg_off)
{
  int ltsa = read_std (FATSPTR, reg_off) & EVs_MK_MASK;
  int32 value = (registerbuf.get_tester_mem()->tg3[reg_off][ltsa]);
  return(value);
}

/* ***************************************************************************** */

int32 read_FATG4(int32, int32 reg_off)
{
  int ltsa = read_std (FATSPTR, reg_off) & EVs_MK_MASK;
  int32 value = (registerbuf.get_tester_mem()->tg4[reg_off][ltsa]);
  return(value);
}

/* ***************************************************************************** */

int32 read_FATG12EV (int32, int32 reg_off)
{
  int ltsa = read_std (FATSPTR, reg_off) & EVs_MK_MASK;
  int32 value = (registerbuf.get_tester_mem()->tg12ev[reg_off][ltsa]);
  return(value);
}

/* ***************************************************************************** */

int32 read_FATSPTR(int32 reg_name, int32 reg_off)
{
  return (read_std(reg_name, reg_off));  
}

/* ***************************************************************************** */

int32 read_FATSPTR_MSD(int32 /*reg_name*/, int32 reg_off)
{
  int32 data_msd = read_std(FATSPTR, reg_off);
  int32 data = ((data_msd & 0xFFFFFFCF) | ((data_msd << 1) & 0x20) | ((data_msd >> 1) & 0x10));
  return  data;
}

/* ***************************************************************************** */

int32 read_FASCPER(int32, int32 reg_off)
{
  int ltsa = read_std (TSPLTSA, reg_off) & EVs_PER_MASK;
  int32 value = (registerbuf.get_tester_mem()->fascper[(reg_off / NUM_PINS_SHARING_SYNC_PER)][ltsa]);
  return(value);
}

/* ***************************************************************************** */

int32 read_TSPER(int32, int32)
{
  ev_sim_mem_t *ptr = registerbuf.get_tester_mem();
  for (int seg = 0; seg < EV_FX_NUM_SEGS; seg++) {
    if ((ptr -> segen & (1 << seg)) && (ptr -> segboards[seg] != 0)) {
      for (int bd = 0; bd < 32; bd++)
        if (ptr -> segboards[seg] & (1 << bd))
          return (ptr -> tsper[bd][ptr -> tsper_ptr[bd] & EVs_PER_MASK]);
    }
  }
  return 0;
}

/* ***************************************************************************** */

int32 read__TSPER4(int32, int32)
{
  return(read_TSPER (0, 0));
}

/* ***************************************************************************** */

int32 read__TSPER16(int32, int32)
{
  return(read_TSPER (0, 0));
}

/* ***************************************************************************** */

int32 read_TSPLTSA (int32, int32 )
{
  return(registerbuf.get_tester_mem()->tsper_ptr[0]);
}

/* ***************************************************************************** */

int32 read__TSPLTSA4 (int32, int32 reg_off)
{
  return(read_TSPLTSA (0, reg_off));
}

/* ***************************************************************************** */

int32 read__TSPLTSA16 (int32, int32 reg_off)
{
  return(read_TSPLTSA (0, reg_off));
}

/* ***************************************************************************** */

int32 read_CPMPTR (int32, int32 )
{
  return(cpm_vec_pt);
}

/* ***************************************************************************** */

int32 read__CPMPTR4 (int32, int32 reg_off)
{
  return(read_CPMPTR (0, reg_off));
}

/* ***************************************************************************** */
int32 read__CPMPTR16 (int32, int32 reg_off)
{
  return(read_CPMPTR (0, reg_off));
}

/* ***************************************************************************** */

int32 read_CPMPTR_APG (int32, int32 )
{
  return(cpm_vec_pt);
}

/* ***************************************************************************** */

int32 read_CPMPTR_D2 (int32, int32 )
{
  return(cpm_vec_pt);
}

/* ***************************************************************************** */

int32 read_DPASTR(int32, int32 )
{
  return(dpm_vec_pt);
}

/* ***************************************************************************** */

int32 read__DPASTR4(int32, int32 reg_off)
{
  return(read_DPASTR (0, reg_off));
}

/* ***************************************************************************** */

int32 read__DPASTR16(int32, int32 reg_off)
{
  return(read_DPASTR (0, reg_off));
}

/* ***************************************************************************** */

int32 read_DPASTRS(int32, int32 reg_off)
{
  return(read_DPASTR (0, reg_off));
}

/* ***************************************************************************** */

int32 read_TSCLTSA(int32, int32 reg_off)
{
  int32 value = read__TSCLTSA16(0, reg_off);  
  return value;
}

/* ***************************************************************************** */

int32 read__TSCLTSA16(int32, int32 reg_off)
{
  int32 addr = (cpm_vec_pt & EVs_CPM_VEC_MASK)/DNT_CPM_VECTS_PER_REG;
  int32 value;
  if (all_pin_write) {
      if (bibb_transfer_mode) {
	  // Transfer data from the BIBB holding register ignoring input data
	  for (int ii = 0; ii < PINS_PER_TPA/DNT_PINS_PER_PEC; ii ++) {
	      registerbuf.get_tester_mem()->bibb_holding16[ii] =
		registerbuf.get_tester_mem()->cpm_tsper[ii][addr];
	  }
      }
      value = registerbuf.get_tester_mem()->cpm_tsper[0][addr];
  }
  else // read individual instance of register
      value = registerbuf.get_tester_mem()->cpm_tsper[reg_off/DNT_PINS_PER_PEC][addr];

  if (ExecBitOn)
      cpm_vec_pt += DNT_CPM_VECTS_PTR_INCR;
  return value;
}

/* ***************************************************************************** */

int32 read_TSDLTSA(int32, int32 )
{
  int32 value = registerbuf.get_tester_mem()->dpm_tsper[(dpm_vec_pt & EVs_VEC_MASK)/DNT_VECTS_PER_REG];
  if (ExecBitOn)
      dpm_vec_pt += DNT_VECTS_PER_REG;
  return value;
}

/* ***************************************************************************** */

int32 read__TSDLTSA16(int32, int32 reg_off)
{
  return(read_TSDLTSA (0, reg_off));
}

/* ***************************************************************************** */

int32 read_PEBIBBMD(int32, int32)
{
  return(bibb_transfer_mode);
}

/* ***************************************************************************** */

int32 read_IGSTART(int32, int32)
{
    return(cpm_ptr);
}

/* ***************************************************************************** */

int32 read__IGSTART4(int32, int32)
{
    return(read_IGSTART (0, 0));
}

/* ***************************************************************************** */

int32 read__IGSTART16(int32, int32)
{
    return(read_IGSTART (0, 0));
}
 
/* ***************************************************************************** */
 
int32 read_CTCCON (int32, int32 reg_off)
{
  int32 value = registerbuf.get_tester_mem()->cpm_apg_rec[reg_off/DNT_PINS_PER_PATI][(cpm_vec_pt & EVs_CPM_VEC_MASK)/DNT_CPM_VECTS_PER_REG];
  if (ExecBitOn)
      cpm_vec_pt += DNT_VECTS_PER_REG;
  return value;
}
 
/* ***************************************************************************** */
 
int32 read_DPREC (int32, int32 )
{
  int32 value = registerbuf.get_tester_mem()->dpm_rec[(dpm_vec_pt & EVs_VEC_MASK)/DNT_VECTS_PER_REG];
  if (ExecBitOn)
      dpm_vec_pt += DNT_VECTS_PER_REG;
  return value;
}
 
/* ***************************************************************************** */

int32 read_APGINS (int32, int32 reg_off)
{
  return ( read__APGINS4(0, reg_off) );
}
 
/* ***************************************************************************** */

int32 read__APGINS4 (int32, int32 reg_off)
{
  // Assume that all registers on a PECVX are the same
  int32 addr = (cpm_vec_pt & EVs_CPM_VEC_MASK)/APG_VECTS_PER_REG;
  int32 value;
  if (all_pin_write) {
      if (bibb_transfer_mode) {
	  // Transfer data from the BIBB holding register ignoring input data
	  int32 index = 0;
	  for (int ii = 0; ii < PINS_PER_TPA/DNT_PINS_PER_PEC; ii ++) {
	      for (int jj = 0; jj < DNT_PINS_PER_PEC/DNT_PINS_PER_PATI; jj++) {
		  registerbuf.get_tester_mem()->bibb_holding4[index] =
		    registerbuf.get_tester_mem()->cpm_apg_ins[ii][addr];
		  index++;
	      }
	  }
      }
      value = registerbuf.get_tester_mem()->cpm_apg_ins[0][addr];
  }
  else
      value = registerbuf.get_tester_mem()->cpm_apg_ins[reg_off/DNT_PINS_PER_PATI][addr];

  if (ExecBitOn)
      cpm_vec_pt += APG_VECTS_PTR_INCR;
  return value;
}

/* ***************************************************************************** */
  
int32 read_LGPTR (int32 , int )
{
  return (registerbuf.get_tester_mem()->dlog_ptr); 
}
 
/* ***************************************************************************** */

int32 read__LGPTR4 (int32 , int reg_off)
{
  return(read_LGPTR (0, reg_off));
}
 
/* ***************************************************************************** */

int32 read__LGPTR16 (int32 , int reg_off)
{
  return(read_LGPTR (0, reg_off));
}
 
/* ***************************************************************************** */

int32 read__FAILS16 (int32 , int32 )
{
  if ((dlog_mode == EVr_DNT_DLOGB) || (dlog_mode == EVr_DNT_DLOGC))
     return(fails16);
  else
     return(0); 
}
/* **************************************************************************** */
 
int32 read_FAILSD16 (int32 , int32 reg_off)
{
  if ((dlog_mode == EVr_DNT_DLOGB) || (dlog_mode == EVr_DNT_DLOGC))
  { 
     failsd16 = registerbuf.get_tester_mem()->f16_dlog[reg_off/EV_DLOG16_PER_LOGLOC][registerbuf.get_tester_mem()->dlog_ptr];
     fails16 = failsd16;
     if (ExecBitOn)
        registerbuf.get_tester_mem()->dlog_ptr += DNT_DLOG_PTR_INCR;
     return(failsd16);
  }
  else
     return(0);
}
/* ****************************************************************************
*/

int32 read__FAILS8 (int32 , int32 )
{
  if ((dlog_mode == EVr_DNT_DLOGA) || (dlog_mode == EVr_DNT_DLOGB) || (dlog_mode == EVr_DNT_DLOGC)) 
     return(fails8);
  else
     return(0);
}
 
/* ***************************************************************************** */

int32 read_FAILSD8 (int32 , int32 reg_off)
{
  if ((dlog_mode == EVr_DNT_DLOGA) || (dlog_mode == EVr_DNT_DLOGB) || (dlog_mode == EVr_DNT_DLOGC))
  {
     failsd8 = registerbuf.get_tester_mem()->f_dlog[reg_off/EV_DLOG_PER_LOGLOC][registerbuf.get_tester_mem()->dlog_ptr];
     fails8 = failsd8;
 //    failpat8 = registerbuf.get_tester_mem()->pf_dlog[reg_off/EV_DLOG_PER_LOGLOC][registerbuf.get_tester_mem()->dlog_ptr];
     if (ExecBitOn)
         registerbuf.get_tester_mem()->dlog_ptr += DNT_DLOG_PTR_INCR;
     return (failsd8);
  }
  else
     return (0);
}

/* ***************************************************************************** */

int32 read__PLOG16 (int32 , int32 )
{
   if ((dlog_mode == EVr_DNT_DLOGB) || (dlog_mode == EVr_DNT_DLOGC))
      return(plog16);
   else 
      return(0);
}

/* ***************************************************************************** */

int32 read_PLOGD16 (int32 , int reg_off)
{
   if ((dlog_mode == EVr_DNT_DLOGB) || (dlog_mode == EVr_DNT_DLOGC)) 
   {
      plogd16 = registerbuf.get_tester_mem()->p16_dlog[reg_off/EV_DLOG16_PER_LOGLOC][registerbuf.get_tester_mem()->dlog_ptr];
      plog16 = plogd16;
      if (ExecBitOn) 
          registerbuf.get_tester_mem()->dlog_ptr += DNT_DLOG_PTR_INCR;
      return (plogd16);
   }
   else
      return (0);
}

/* ***************************************************************************** */

int32 read__PLOG4 (int32 , int32 )
{
   if ((dlog_mode == EVr_DNT_DLOGB) || (dlog_mode == EVr_DNT_DLOGC))
      return(plog4);
   else 
      return(0);
}

/* ***************************************************************************** */

int32 read_PLOGD4 (int32 , int reg_off)
{
   if ((dlog_mode == EVr_DNT_DLOGB) || (dlog_mode == EVr_DNT_DLOGC)) 
   {
      plogd4 = registerbuf.get_tester_mem()->p4_dlog[reg_off/EV_DLOG4_PER_LOGLOC][registerbuf.get_tester_mem()->dlog_ptr];
      plog4 = plogd4;
      if (ExecBitOn) 
          registerbuf.get_tester_mem()->dlog_ptr += DNT_DLOG_PTR_INCR;
      return (plogd4);
   }
   else
      return (0);
}

/* **************************************************************************** */

int32 read_SQCN(int32, int32 reg_off)
{
    // Store and reset exec bit so autoincrement will not happen with each read
    boolean original_ExecBitOn = ExecBitOn;
    ExecBitOn = FALSE;
    int32 value = read__SQCN4(0, reg_off);
    // reset exec bit to original value and autoincrement if applicable
    ExecBitOn = original_ExecBitOn;
    read__SQCN16(0, reg_off);
    return(value);
}

/* **************************************************************************** */

int32 read__SQCN4(int32, int32 reg_off)
{
    int32 value;
    int32 addr = (dpm_vec_pt & EVs_VEC_MASK)/DNT_VECTS_PER_REG;
    if (all_pin_write) {
        if (bibb_transfer_mode) {
	    // Transfer data to the BIBB holding register
	    for (int ii = 0; ii < PINS_PER_TPA; ii += DNT_PINS_PER_PATI) {
	        registerbuf.get_tester_mem()->bibb_holding4[ii/DNT_PINS_PER_PATI] =
		  registerbuf.get_tester_mem()->dpm_vec[ii + 2][addr];
	    }
	}
	value = registerbuf.get_tester_mem()->sqcn_data[addr];
    }
    else
	value = registerbuf.get_tester_mem()->dpm_vec[(reg_off & 0xFFFC) + 2][addr];

    if (ExecBitOn)
        dpm_vec_pt += DNT_VECTS_PER_REG;
    return(value);
}

/* **************************************************************************** */

int32 read__SQCN16(int32, int32 reg_off)
{
    int32 value;
    int32 addr = (dpm_vec_pt & EVs_VEC_MASK)/DNT_VECTS_PER_REG;
    if (all_pin_write) {
        if (bibb_transfer_mode) {
	    // Transfer data to the BIBB holding register ignoring output data
	    for (int ii = 0; ii < PINS_PER_TPA/DNT_PINS_PER_PEC; ii++) {
	        registerbuf.get_tester_mem()->bibb_holding16[ii] =
		  registerbuf.get_tester_mem()->sqcn_control[ii][addr];
	    }
	}
	value = registerbuf.get_tester_mem()->sqcn_control[0][addr];
    }
    else // read individual instance of register
	value = registerbuf.get_tester_mem()->sqcn_control[reg_off/DNT_PINS_PER_PEC][addr];

    if (ExecBitOn)
        dpm_vec_pt += DNT_VECTS_PER_REG;
    return(value);
}

/* **************************************************************************** */

int32 read_SQSA(int32, int32 reg_off)
{
    // Store and reset exec bit so autoincrement will not happen with each read
    boolean original_ExecBitOn = ExecBitOn;
    ExecBitOn = FALSE;
    int32 value = read__SQSA4(0, reg_off);
    // reset exec bit to original value and autoincrement if applicable
    ExecBitOn = original_ExecBitOn;
    read__SQSA16(0, reg_off);
    return(value);
}

/* **************************************************************************** */

int32 read__SQSA4(int32, int32 reg_off)
{
    int32 value;
    int32 addr = (dpm_vec_pt & EVs_VEC_MASK)/DNT_VECTS_PER_REG;
    if (all_pin_write) {
        if (bibb_transfer_mode) {
	    // Transfer data to the BIBB holding register
	    for (int ii = 0; ii < PINS_PER_TPA; ii += DNT_PINS_PER_PATI) {
	        registerbuf.get_tester_mem()->bibb_holding4[ii/DNT_PINS_PER_PATI] =
		  registerbuf.get_tester_mem()->dpm_vec[ii][addr];
	    }
	}
	value = registerbuf.get_tester_mem()->sqsa_data[addr];
    }
    else
	value = registerbuf.get_tester_mem()->dpm_vec[(reg_off & 0xFFFC)][addr];

    if (ExecBitOn)
        dpm_vec_pt += DNT_VECTS_PER_REG;
    return(value);
}

/* **************************************************************************** */

int32 read__SQSA16(int32, int32 reg_off)
{
    int32 value;
    int32 addr = (dpm_vec_pt & EVs_VEC_MASK)/DNT_VECTS_PER_REG;
    if (all_pin_write) {
        if (bibb_transfer_mode) {
	    // Transfer data to the BIBB holding register ignoring output data
	    for (int ii = 0; ii < PINS_PER_TPA/DNT_PINS_PER_PEC; ii++) {
	        registerbuf.get_tester_mem()->bibb_holding16[ii] =
		  registerbuf.get_tester_mem()->sqsa_control[ii][addr];
	    }
	}
	value = registerbuf.get_tester_mem()->sqsa_control[0][addr];
    }
    else // read individual instance of register
	value = registerbuf.get_tester_mem()->sqsa_control[reg_off/DNT_PINS_PER_PEC][addr];

    if (ExecBitOn)
        dpm_vec_pt += DNT_VECTS_PER_REG;
    return(value);
}

/* **************************************************************************** */

int32 read_SQSO(int32, int32 reg_off)
{
    // Store and reset exec bit so autoincrement will not happen with each read
    boolean original_ExecBitOn = ExecBitOn;
    ExecBitOn = FALSE;
    int32 value = read__SQSO4(0, reg_off);
    // reset exec bit to original value and autoincrement if applicable
    ExecBitOn = original_ExecBitOn;
    read__SQSO16(0, reg_off);
    return(value);
}

/* **************************************************************************** */

int32 read__SQSO4(int32, int32 reg_off)
{
    int32 value;
    int32 addr = (dpm_vec_pt & EVs_VEC_MASK)/DNT_VECTS_PER_REG;
    if (all_pin_write) {
        if (bibb_transfer_mode) {
	    // Transfer data to the BIBB holding register
	    for (int ii = 0; ii < PINS_PER_TPA; ii += DNT_PINS_PER_PATI) {
	        registerbuf.get_tester_mem()->bibb_holding4[ii/DNT_PINS_PER_PATI] =
		  registerbuf.get_tester_mem()->dpm_vec[ii + 1][addr];
	    }
	}
	value = registerbuf.get_tester_mem()->sqso_data[addr];
    }
    else
	value = registerbuf.get_tester_mem()->dpm_vec[(reg_off & 0xFFFC) + 1][addr];

    if (ExecBitOn)
        dpm_vec_pt += DNT_VECTS_PER_REG;
    return(value);
}

/* **************************************************************************** */

int32 read__SQSO16(int32, int32 reg_off)
{
    int32 value;
    int32 addr = (dpm_vec_pt & EVs_VEC_MASK)/DNT_VECTS_PER_REG;
    if (all_pin_write) {
        if (bibb_transfer_mode) {
	    // Transfer data to the BIBB holding register ignoring output data
	    for (int ii = 0; ii < PINS_PER_TPA/DNT_PINS_PER_PEC; ii++) {
	        registerbuf.get_tester_mem()->bibb_holding16[ii] =
		  registerbuf.get_tester_mem()->sqso_control[ii][addr];
	    }
	}
	value = registerbuf.get_tester_mem()->sqso_control[0][addr];
    }
    else // read individual instance of register
	value = registerbuf.get_tester_mem()->sqso_control[reg_off/DNT_PINS_PER_PEC][addr];

    if (ExecBitOn)
        dpm_vec_pt += DNT_VECTS_PER_REG;
    return(value);
}

/* ***************************************************************************** */
int32 write_TGR1(int32 reg_name, int32 reg_off, int32 data)
{
  int ltsa = read_std (FATSPTR, reg_off) & EVs_MK_MASK;
  if (all_pin_write)
      for (int ii = 0; ii < PINS_PER_TPA; ii++) { 
	  registerbuf.get_tester_mem()->tgr1[ii][ltsa] = data & simreg[reg_name].write_mask;
      }
  else 
      registerbuf.get_tester_mem()->tgr1[reg_off][ltsa] = data & simreg[reg_name].write_mask;
  return(0);  
}

/* ***************************************************************************** */

int32 write_TGR1CTA(int32 , int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_TGR1CTB(int32 , int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_TGR1CTC(int32 , int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */
int32 write_TGR1CTD(int32 , int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_TGR2(int32 reg_name, int32 reg_off, int32 data)
{
  int ltsa = read_std (FATSPTR, reg_off) & EVs_MK_MASK;
  if (all_pin_write)
      for (int ii = 0; ii < PINS_PER_TPA; ii++) { 
	  registerbuf.get_tester_mem()->tgr2[ii][ltsa] = data & simreg[reg_name].write_mask;
      }
  else 
      registerbuf.get_tester_mem()->tgr2[reg_off][ltsa] = data & simreg[reg_name].write_mask;
  return(0);
}

/* ***************************************************************************** */

int32 write_TGR2CTA(int32 , int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_TGR2CTB(int32 , int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_TGR2CTC(int32 , int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_TGR2CTD(int32 /*reg_name*/, int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_TGR3(int32 reg_name, int32 reg_off, int32 data)
{
  int ltsa = read_std (FATSPTR, reg_off) & EVs_MK_MASK;
  if (all_pin_write)
      for (int ii = 0; ii < PINS_PER_TPA; ii++) { 
	  registerbuf.get_tester_mem()->tgr3[ii][ltsa] = data & simreg[reg_name].write_mask;
      }
  else 
      registerbuf.get_tester_mem()->tgr3[reg_off][ltsa] = data & simreg[reg_name].write_mask;
  return(0); 
}

/* ***************************************************************************** */

int32 write_TGR3CTA(int32 /*reg_name*/, int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_TGR3CTB(int32 /*reg_name*/, int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_TGR3CTC(int32 /*reg_name*/, int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_TGR3CTD(int32 /*reg_name*/, int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_TGR4(int32 reg_name, int32 reg_off, int32 data)
{
  int ltsa = read_std (FATSPTR, reg_off) & EVs_MK_MASK;
  if (all_pin_write)
      for (int ii = 0; ii < PINS_PER_TPA; ii++) { 
	  registerbuf.get_tester_mem()->tgr4[ii][ltsa] = data & simreg[reg_name].write_mask;
      }
  else 
      registerbuf.get_tester_mem()->tgr4[reg_off][ltsa] = data & simreg[reg_name].write_mask;
  return(0); 
}

/* ***************************************************************************** */

int32 write_TGR4CTA(int32 /*reg_name*/, int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_TGR4CTB(int32 /*reg_name*/, int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_TGR4CTC(int32 /*reg_name*/, int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_TGR4CTD(int32 /*reg_name*/, int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 read_TGR1(int32, int32 reg_off)
{
  int ltsa = read_std (FATSPTR, reg_off) & EVs_MK_MASK;
  int32 value = (registerbuf.get_tester_mem()->tgr1[reg_off][ltsa]);
  //  fprintf (stdout, "\nread_TGR1: Pin: %d, ltsa: %d, value: 0x%x", reg_off, ltsa, value);
  return(value); 
}

/* ***************************************************************************** */

int32 read_TGR1CTA(int32, int32 /*reg_off*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 read_TGR1CTB(int32, int32 /*reg_off*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 read_TGR1CTC(int32, int32 /*reg_off*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 read_TGR1CTD(int32, int32 /*reg_off*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 read_TGR2(int32, int32 reg_off)
{
  int ltsa = read_std (FATSPTR, reg_off) & EVs_MK_MASK;
  int32 value = (registerbuf.get_tester_mem()->tgr2[reg_off][ltsa]);
  //  fprintf (stdout, "\nread_TGR2: Pin: %d, ltsa: %d, value: 0x%x", reg_off, ltsa, value);
  return(value);  
}

/* ***************************************************************************** */

int32 read_TGR2CTA(int32, int32 /*reg_off*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 read_TGR2CTB(int32, int32 /*reg_off*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 read_TGR2CTC(int32, int32 /*reg_off*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 read_TGR2CTD(int32, int32 /*reg_off*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 read_TGR3(int32, int32 reg_off)
{
  int ltsa = read_std (FATSPTR, reg_off) & EVs_MK_MASK;
  int32 value = (registerbuf.get_tester_mem()->tgr3[reg_off][ltsa]);
  //  fprintf (stdout, "\nread_TGR3: Pin: %d, ltsa: %d, value: 0x%x", reg_off, ltsa, value);
  return(value); 
}

/* ***************************************************************************** */

int32 read_TGR3CTA(int32, int32 /*reg_off*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 read_TGR3CTB(int32, int32 /*reg_off*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 read_TGR3CTC(int32, int32 /*reg_off*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 read_TGR3CTD(int32, int32 /*reg_off*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 read_TGR4(int32, int32 reg_off)
{
  int ltsa = read_std (FATSPTR, reg_off) & EVs_MK_MASK;
  int32 value = (registerbuf.get_tester_mem()->tgr4[reg_off][ltsa]);
  //  fprintf (stdout, "\nread_TGR1: Pin: %d, ltsa: %d, value: 0x%x", reg_off, ltsa, value);
  return(value); 
}

/* ***************************************************************************** */

int32 read_TGR4CTA(int32, int32 /*reg_off*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 read_TGR4CTB(int32, int32 /*reg_off*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 read_TGR4CTC(int32, int32 /*reg_off*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 read_TGR4CTD(int32, int32 /*reg_off*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_TGD1(int32 reg_name, int32 reg_off, int32 data)
{
  int ltsa = read_std (FATSPTR, reg_off) & EVs_MK_MASK;
  if (all_pin_write)
      for (int ii = 0; ii < PINS_PER_TPA; ii++) { 
	  registerbuf.get_tester_mem()->tg1[ii][ltsa] = data & simreg[reg_name].write_mask;
      }
  else 
      registerbuf.get_tester_mem()->tg1[reg_off][ltsa] = data & simreg[reg_name].write_mask;
  return(0);
}

/* ***************************************************************************** */

int32 write_TGD1CTA(int32 /*reg_name*/, int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_TGD1CTB(int32 /*reg_name*/, int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_TGD1CTC(int32 /*reg_name*/, int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */
int32 write_TGD1CTD(int32 /*reg_name*/, int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_TGD2(int32 reg_name, int32 reg_off, int32 data)
{
  int ltsa = read_std (FATSPTR, reg_off) & EVs_MK_MASK;
  if (all_pin_write)
      for (int ii = 0; ii < PINS_PER_TPA; ii++) { 
	  registerbuf.get_tester_mem()->tg2[ii][ltsa] = data & simreg[reg_name].write_mask;
      }
  else 
      registerbuf.get_tester_mem()->tg2[reg_off][ltsa] = data & simreg[reg_name].write_mask;
  return(0);
}

/* ***************************************************************************** */

int32 write_TGD2CTA(int32 /*reg_name*/, int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_TGD2CTB(int32 /*reg_name*/, int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_TGD2CTC(int32 /*reg_name*/, int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_TGD2CTD(int32 /*reg_name*/, int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_TGD3(int32 reg_name, int32 reg_off, int32 data)
{
  int ltsa = read_std (FATSPTR, reg_off) & EVs_MK_MASK;
  if (all_pin_write)
      for (int ii = 0; ii < PINS_PER_TPA; ii++) { 
	  registerbuf.get_tester_mem()->tg3[ii][ltsa] = data & simreg[reg_name].write_mask;
      }
  else 
      registerbuf.get_tester_mem()->tg3[reg_off][ltsa] = data & simreg[reg_name].write_mask;
  return(0);
}

/* ***************************************************************************** */

int32 write_TGD3CTA(int32 /*reg_name*/, int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_TGD3CTB(int32 /*reg_name*/, int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_TGD3CTC(int32 /*reg_name*/, int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_TGD3CTD(int32 /*reg_name*/, int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_TGD4(int32 reg_name, int32 reg_off, int32 data)
{
  int ltsa = read_std (FATSPTR, reg_off) & EVs_MK_MASK;
  if (all_pin_write)
      for (int ii = 0; ii < PINS_PER_TPA; ii++) { 
	  registerbuf.get_tester_mem()->tg4[ii][ltsa] = data & simreg[reg_name].write_mask;
      }
  else 
      registerbuf.get_tester_mem()->tg4[reg_off][ltsa] = data & simreg[reg_name].write_mask;
  return(0);
}

/* ***************************************************************************** */

int32 write_TGD4CTA(int32 /*reg_name*/, int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_TGD4CTB(int32 /*reg_name*/, int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_TGD4CTC(int32 /*reg_name*/, int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_TGD4CTD(int32 /*reg_name*/, int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 read_TGD1(int32, int32 reg_off)
{
  int ltsa = read_std (FATSPTR, reg_off) & EVs_MK_MASK;
  int32 value = (registerbuf.get_tester_mem()->tg1[reg_off][ltsa]);
  //  fprintf (stdout, "\nread_TGD1: Pin: %d, ltsa: %d, value: 0x%x", reg_off, ltsa, value);
  return(value);
}

/* ***************************************************************************** */

int32 read_TGD1CTA(int32, int32 /*reg_off*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 read_TGD1CTB(int32, int32 /*reg_off*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 read_TGD1CTC(int32, int32 /*reg_off*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 read_TGD1CTD(int32, int32 /*reg_off*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 read_TGD2(int32, int32 reg_off)
{
  int ltsa = read_std (FATSPTR, reg_off) & EVs_MK_MASK;
  int32 value = (registerbuf.get_tester_mem()->tg2[reg_off][ltsa]);
  //  fprintf (stdout, "\nread_TGD2: Pin: %d, ltsa: %d, value: 0x%x", reg_off, ltsa, value);
  return(value); 
}

/* ***************************************************************************** */

int32 read_TGD2CTA(int32, int32 /*reg_off*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 read_TGD2CTB(int32, int32 /*reg_off*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 read_TGD2CTC(int32, int32 /*reg_off*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 read_TGD2CTD(int32, int32 /*reg_off*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 read_TGD3(int32, int32 reg_off)
{
  int ltsa = read_std (FATSPTR, reg_off) & EVs_MK_MASK;
  int32 value = (registerbuf.get_tester_mem()->tg3[reg_off][ltsa]);
  //  fprintf (stdout, "\nread_TGD3: Pin: %d, ltsa: %d, value: 0x%x", reg_off, ltsa, value);
  return(value);
}

/* ***************************************************************************** */

int32 read_TGD3CTA(int32, int32 /*reg_off*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 read_TGD3CTB(int32, int32 /*reg_off*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 read_TGD3CTC(int32, int32 /*reg_off*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 read_TGD3CTD(int32, int32 /*reg_off*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 read_TGD4(int32, int32 reg_off)
{
  int ltsa = read_std (FATSPTR, reg_off) & EVs_MK_MASK;
  int32 value = (registerbuf.get_tester_mem()->tg4[reg_off][ltsa]);
  //  fprintf (stdout, "\nread_TGD4: Pin: %d, ltsa: %d, value: 0x%x", reg_off, ltsa, value);
  return(value);
}

/* ***************************************************************************** */

int32 read_TGD4CTA(int32, int32 /*reg_off*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 read_TGD4CTB(int32, int32 /*reg_off*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 read_TGD4CTC(int32, int32 /*reg_off*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 read_TGD4CTD(int32, int32 /*reg_off*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_DIALGA(int32 /*reg_name*/, int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_DIALGB(int32 /*reg_name*/, int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_DIALGC(int32 /*reg_name*/, int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_DIALGD(int32 /*reg_name*/, int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 read_DIALGA(int32 reg_name, int32 reg_off)
{
  return (read_std(reg_name, reg_off));  
}

/* ***************************************************************************** */

int32 read_DIALGB(int32 reg_name, int32 reg_off)
{
  return (read_std(reg_name, reg_off));  
}

/* ***************************************************************************** */

int32 read_DIALGC(int32 reg_name, int32 reg_off)
{
  return (read_std(reg_name, reg_off));  
}

/* ***************************************************************************** */

int32 read_DIALGD(int32 reg_name, int32 reg_off)
{
  return (read_std(reg_name, reg_off));  
}

/* ***************************************************************************** */

int32 write_DIALRA(int32 /*reg_name*/, int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_DIALRB(int32 /*reg_name*/, int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_DIALRC(int32 /*reg_name*/, int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_DIALRD(int32 /*reg_name*/, int32 /*reg_off*/, int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 read_DIALRA(int32 reg_name, int32 reg_off)
{
  return (read_std(reg_name, reg_off));  
}

/* ***************************************************************************** */

int32 read_DIALRB(int32 reg_name, int32 reg_off)
{
  return (read_std(reg_name, reg_off));  
}

/* ***************************************************************************** */

int32 read_DIALRC(int32 reg_name, int32 reg_off)
{
  return (read_std(reg_name, reg_off));  
}

/* ***************************************************************************** */

int32 read_DIALRD(int32 reg_name, int32 reg_off)
{
  return (read_std(reg_name, reg_off));  
}

/* ***************************************************************************** */

int32 write_DIALMA(int32 /*reg_name*/, int32 , int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_DIALMB(int32 /*reg_name*/, int32 , int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_DIALMC(int32 /*reg_name*/, int32 , int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_DIALMD(int32 /*reg_name*/, int32 , int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 read_DIALMA(int32 reg_name, int32 reg_off)
{
  return (read_std(reg_name, reg_off));  
}

/* ***************************************************************************** */

int32 read_DIALMB(int32 reg_name, int32 reg_off)
{
  return (read_std(reg_name, reg_off));  
}

/* ***************************************************************************** */

int32 read_DIALMC(int32 reg_name, int32 reg_off)
{
  return (read_std(reg_name, reg_off));  
}

/* ***************************************************************************** */

int32 read_DIALMD(int32 reg_name, int32 reg_off)
{
  return (read_std(reg_name, reg_off));
}

/* ***************************************************************************** */

int32 write_FAFMTMDCTA(int32 /*reg_name*/, int32 , int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_FAFMTMDCTB(int32 /*reg_name*/, int32 , int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_FAFMTMDCTC(int32 /*reg_name*/, int32 , int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_FAFMTMDCTD(int32 /*reg_name*/, int32 , int32 /*data*/)
{
  return(0);
}

/* ***************************************************************************** */

int32 write_TGD12EV(int32 reg_name, int32 reg_off, int32 data)
{
  unsigned wp_mask = get_wp_mask(reg_name,data);		/* get write protect mask */
  int ltsa = read_std (FATSPTR, reg_off) & EVs_MK_MASK;
  if (all_pin_write)
      for (int ii = 0; ii < PINS_PER_TPA; ii++) { 
	  registerbuf.get_tester_mem()->tg12ev[ii][ltsa] = 
	      ((data & simreg[reg_name].write_mask) | 
	       (registerbuf.get_tester_mem()->tg12ev[ii][ltsa] & ~wp_mask));
      }
  else 
      registerbuf.get_tester_mem()->tg12ev[reg_off][ltsa] = 
	  ((data & simreg[reg_name].write_mask) | 
	   (registerbuf.get_tester_mem()->tg12ev[reg_off][ltsa] & ~wp_mask));
  return(0);
}

/* ***************************************************************************** */

int32 write_TGD34EV(int32 reg_name, int32 reg_off, int32 data)
{
  unsigned wp_mask = get_wp_mask(reg_name,data);		/* get write protect mask */
  int ltsa = read_std (FATSPTR, reg_off) & EVs_MK_MASK;
  if (all_pin_write)
      for (int ii = 0; ii < PINS_PER_TPA; ii++) { 
	  registerbuf.get_tester_mem()->tg34ev[ii][ltsa] = 
	      ((data & simreg[reg_name].write_mask) | 
	       (registerbuf.get_tester_mem()->tg34ev[ii][ltsa] & ~wp_mask));
      }
  else 
      registerbuf.get_tester_mem()->tg34ev[reg_off][ltsa] = 
	  ((data & simreg[reg_name].write_mask) | 
	   (registerbuf.get_tester_mem()->tg34ev[reg_off][ltsa] & ~wp_mask));
  return(0);
}


/* ***************************************************************************** */

int32 read_TGD12EV(int32, int32 reg_off)
{
  int ltsa = read_std (FATSPTR, reg_off) & EVs_MK_MASK;
  int32 value = (registerbuf.get_tester_mem()->tg12ev[reg_off][ltsa]);
  //  fprintf (stdout, "\nread_TGD12EV: Pin: %d, ltsa: %d, value: 0x%x (Address: 0x%x)", reg_off, ltsa, value, &(registerbuf.get_tester_mem()->tg12ev[reg_off][ltsa]));
  return(value);
}

/* ***************************************************************************** */

int32 read_TGD34EV(int32, int32 reg_off)
{
  int ltsa = read_std (FATSPTR, reg_off) & EVs_MK_MASK;
  int32 value = (registerbuf.get_tester_mem()->tg34ev[reg_off][ltsa]);
  //  fprintf (stdout, "\nread_TGD34EV: Pin: %d, ltsa: %d, value: 0x%x (Address: 0x%x)", reg_off, ltsa, value, &(registerbuf.get_tester_mem()->tg34ev[reg_off][ltsa]));
  return(value);
}

/* ***************************************************************************** */

int32 write_TGR12EV(int32 reg_name, int32 reg_off, int32 data)
{
  unsigned wp_mask = get_wp_mask(reg_name,data);		/* get write protect mask */
  int ltsa = read_std (FATSPTR, reg_off) & EVs_MK_MASK;
  if (all_pin_write)
      for (int ii = 0; ii < PINS_PER_TPA; ii++) { 
	  registerbuf.get_tester_mem()->tgr12ev[ii][ltsa] = 
	      ((data & simreg[reg_name].write_mask) | 
	       (registerbuf.get_tester_mem()->tgr12ev[ii][ltsa] & ~wp_mask));
      }
  else 
      registerbuf.get_tester_mem()->tgr12ev[reg_off][ltsa] = 
	  ((data & simreg[reg_name].write_mask) | 
	   (registerbuf.get_tester_mem()->tgr12ev[reg_off][ltsa] & ~wp_mask));
  return(0);
}

/* ***************************************************************************** */

int32 write_TGR34EV(int32 reg_name, int32 reg_off, int32 data)
{
  unsigned wp_mask = get_wp_mask(reg_name,data);		/* get write protect mask */
  int ltsa = read_std (FATSPTR, reg_off) & EVs_MK_MASK;
  if (all_pin_write)
      for (int ii = 0; ii < PINS_PER_TPA; ii++) { 
	  registerbuf.get_tester_mem()->tgr34ev[ii][ltsa] = 
	      ((data & simreg[reg_name].write_mask) | 
	       (registerbuf.get_tester_mem()->tgr34ev[ii][ltsa] & ~wp_mask));
      }
  else 
      registerbuf.get_tester_mem()->tgr34ev[reg_off][ltsa] = 
	  ((data & simreg[reg_name].write_mask) | 
	   (registerbuf.get_tester_mem()->tgr34ev[reg_off][ltsa] & ~wp_mask));
  return(0);
}


/* ***************************************************************************** */

int32 read_TGR12EV(int32, int32 reg_off)
{
  int ltsa = read_std (FATSPTR, reg_off) & EVs_MK_MASK;
  int32 value = (registerbuf.get_tester_mem()->tgr12ev[reg_off][ltsa]);
  //  fprintf (stdout, "\nread_TGR12EV: Pin: %d, ltsa: %d, value: 0x%x (Address: 0x%x)", reg_off, ltsa, value, &(registerbuf.get_tester_mem()->tgr12ev[reg_off][ltsa]));
  return(value);
}

/* ***************************************************************************** */

int32 read_TGR34EV(int32, int32 reg_off)
{
  int ltsa = read_std (FATSPTR, reg_off) & EVs_MK_MASK;
  int32 value = (registerbuf.get_tester_mem()->tgr34ev[reg_off][ltsa]);
  //  fprintf (stdout, "\nread_TGR34EV: Pin: %d, ltsa: %d, value: 0x%x (Address: 0x%x)", reg_off, ltsa, value, &(registerbuf.get_tester_mem()->tgr34ev[reg_off][ltsa]));
  return(value);
}

/* ***************************************************************************** */
int32 read_TGD12EVCTA (int32 , int32 )
{
    return (0);
}

/* ***************************************************************************** */
int32 write_TGD12EVCTA (int32 , int32 , int32 )
{
    return (0);
}
    
/* ***************************************************************************** */
int32 read_TGD12EVCTB (int32 , int32 ) 
{
    return (0);
}

/* ***************************************************************************** */
int32 write_TGD12EVCTB (int32 , int32 , int32 ) 
{
    return (0);
}

/* ***************************************************************************** */
int32 read_TGD12EVCTC (int32 , int32 ) 
{
    return (0);
}

/* ***************************************************************************** */
int32 write_TGD12EVCTC (int32 , int32 , int32 ) 
{
    return (0);
}

/* ***************************************************************************** */
int32 read_TGD12EVCTD (int32 , int32 ) 
{
    return (0);
}

/* ***************************************************************************** */
int32 write_TGD12EVCTD (int32 , int32 , int32 ) 
{
    return (0);
}

/* ***************************************************************************** */
int32 read_TGR12EVCTA (int32 , int32 ) 
{
    return (0);
}

/* ***************************************************************************** */
int32 write_TGR12EVCTA (int32 , int32 , int32 ) 
{
    return (0);
}

/* ***************************************************************************** */
int32 read_TGR12EVCTB (int32 , int32 ) 
{
    return (0);
}

/* ***************************************************************************** */
int32 write_TGR12EVCTB (int32 , int32 , int32 ) 
{
    return (0);
}

/* ***************************************************************************** */
int32 read_TGR12EVCTC (int32 , int32 ) 
{
    return (0);
}

/* ***************************************************************************** */
int32 write_TGR12EVCTC (int32 , int32 , int32 ) 
{
    return (0);
}

/* ***************************************************************************** */
int32 read_TGR12EVCTD (int32 , int32 ) 
{
    return (0);
}

/* ***************************************************************************** */
int32 write_TGR12EVCTD (int32 , int32 , int32 ) 
{
    return (0);
}

/* ***************************************************************************** */
int32 read_TGR34EVCTA (int32 , int32 ) 
{
    return (0);
}

/* ***************************************************************************** */
int32 write_TGR34EVCTA (int32 , int32 , int32 ) 
{
    return (0);
}

/* ***************************************************************************** */
int32 read_TGR34EVCTB (int32 , int32 ) 
{
    return (0);
}

/* ***************************************************************************** */
int32 write_TGR34EVCTB (int32 , int32 , int32 ) 
{
    return (0);
}

/* ***************************************************************************** */
int32 read_TGR34EVCTC (int32 , int32 ) 
{
    return (0);
}

/* ***************************************************************************** */
int32 write_TGR34EVCTC (int32 , int32 , int32 ) 
{
    return (0);
}

/* ***************************************************************************** */
int32 read_TGR34EVCTD (int32 , int32 ) 
{
    return (0);
}

/* ***************************************************************************** */
int32 write_TGR34EVCTD (int32 , int32 , int32 ) 
{
    return (0);
}

/* ***************************************************************************** */
int32 read_PEMODE (int32 , int32 ) 
{
  
    return (0);
}

/* ***************************************************************************** */
int32 write_PEMODE (int32 , int32 , int32 ) 
{
    return (0);
}

/* ***************************************************************************** */
int32 write_GFAFMTMD(int32 , int32 /*reg_off*/, int32 /*data*/)
{
  // HELP : How should the group register be configured?
  return 0;
}


/* ***************************************************************************** */
/* ***************************************************************************** */
/* ***************************************************************************** */

//#if __IMPLEMENT_NEW_SIM_DEFAULT__

//>>Simulator interface implementation
//The interface is defined in SimRAMManager.hxx 
EV_RAMManager EV_RAMManager::m_instance;

//>>>>>>
EV_TableParams::EV_TableParams(
    HSIO_RAM_TYPE tableRegType
    , int32 format
    , int32 entryCount
)
: m_tableRegType( tableRegType )
, m_format( format )
, m_maxEntryCount( entryCount )
, m_maxEntrySize( 0 )
, m_autoIncrReg( -1 )
, m_autoIncrRegField( -1 )  
{    
}
   
EV_TableParams::EV_TableParams( const EV_TableParams& params )
: m_tableRegType( params.m_tableRegType )
, m_format( params.m_format )
, m_maxEntryCount( params.m_maxEntryCount )
, m_maxEntrySize( params.m_maxEntrySize )
, m_autoIncrReg( params.m_autoIncrReg )
, m_autoIncrRegField( params.m_autoIncrRegField )
{
    m_entryFields.reserve( params.m_entryFields.size() );
    
    std::vector< int32 >::const_iterator iter;
    for(    iter = params.m_entryFields.begin();
            iter != params.m_entryFields.end();
            ++iter
    )
    {
        m_entryFields.push_back( *iter );    
    } 
}

void EV_TableParams::addEntryField( 
    int32 regName
    , RAM_REG_TYPE regType
)
{                
    switch( regType )
    {
    case RAM_REG_TYPE_DATA:
        {
            m_entryFields.push_back( regName );
            ++m_maxEntrySize;
        }
        break;
    case RAM_REG_TYPE_AUTOINCR_DATA:
        {
            if( -1 != m_autoIncrRegField )
            {
                throw "EV_TableParams::addEntryField() Designeing issue: m_autoIncrRegField is set";
            }
            
            m_autoIncrRegField = regName;
            ++m_maxEntrySize;            
        }
        break;        
    case RAM_REG_TYPE_IND:
        {
            if( -1 != m_autoIncrReg )
            {
                throw "EV_TableParams::addEntryField() Designeing issue: m_autoIncrReg is set";
            }            
            
            m_autoIncrReg = regName;            
            
            //>>save the index-register params
            EV_RAMManager::getRAMManager().addIndexRegParams( regName, m_maxEntryCount );
            //<<
        }
        break;        
    default:
        throw "EV_TableParams::addEntryField() Unknown RAM_REG_TYPE";
    }    
}

std::vector< int32 > EV_TableParams::getAllEntryFields()const
{
    std::vector< int32 > allEntryFields( m_entryFields.begin(), m_entryFields.end() );
    allEntryFields.push_back( m_autoIncrRegField );

    return allEntryFields    ;
}

int32 EV_TableParams::getMaxInstanceCount()const
{
    return ( HSIO_MAX_PIN_COUNT / m_format ); 
}

int32 EV_TableParams::getINT32MemorySpace()const
{
    if( m_maxEntryCount <= 0 )
    {
        throw "TableParams::getINT32MemorySpace(): Designing issue.";
    }
    
    return ( m_maxEntryCount * m_maxEntrySize );
}
//<<EV_TableParams class methods


//>>>>>>EV_TableRegister class methods
EV_TableRegister::EV_TableRegister(      
    const EV_TableParams& param,
    int32 instanceNum//number of instance
)
: m_params( param )
, m_instanceNum( instanceNum )
, m_pMemory( 0 )
{
    //>>calculate entry size(of int32 values)
    int32 int32MemorySize = m_params.getINT32MemorySpace();
    //<<
    
    //>>allocate memory
    m_pMemory = new int32[ int32MemorySize ];
    //<<
    
    //>>Initialize/zeroize allocated memory
    memset( m_pMemory, REG_INITIAL_VALUE, int32MemorySize * SIZE_INT32 );
    //<<
}  

EV_TableRegister::EV_TableRegister( const EV_TableRegister& tblReg )
    :m_params( tblReg.m_params ),
    m_instanceNum( tblReg.m_instanceNum )
    //m_pMemory( tblReg.m_pMemory )
{
    //spr:161388 - Klocwork (CL.SHALLOW.COPY)
    m_pMemory = new int(*tblReg.m_pMemory);
}
    
int32 EV_TableRegister::getInstanceOffest( int32 offset )const
{
    return ( offset / m_params.m_format ); 
}

EV_TableRegister::~EV_TableRegister()
{
    if( 0 != m_pMemory )
    {
        delete[] m_pMemory;
        m_pMemory = 0;
    }        
}
    
int32 EV_TableRegister::getEntryFieldOffset( int32 regName )const
{        
    //>>the auto-increment filed is located at left most offset
    if( m_params.m_autoIncrRegField == regName )
    {
        return 0;
    }
    //<<
        
    int32 orderOffset = 1;
    std::vector< int32 >::const_iterator iter;
    
#ifdef FX1_SIMRW_DEBUG
   bool isFound = false;
#endif//#ifdef FX1_SIMRW_DEBUG

    for(    iter = m_params.m_entryFields.begin();
            iter != m_params.m_entryFields.end();
            iter++, ++orderOffset
    )
    {
        if( *iter == regName )
        {   
#ifdef FX1_SIMRW_DEBUG        
            isFound = true;
#endif//#ifdef FX1_SIMRW_DEBUG            
            break;
        }
    }
    
#ifdef FX1_SIMRW_DEBUG
   if( false == isFound )
   {
        std::cout << "ASSERT: failed to get "<< regName << " register." << std::endl;
        throw "Design issue: EV_TableRegister::getEntryFieldOffset()";
   }
#endif//#ifdef FX1_SIMRW_DEBUG
       
    return orderOffset;
}
 
void EV_TableRegister::incrementRamIndex( 
    int32 regName
    , int32 offset
    , int32 indexValue 
)const
{
    if( m_params.m_autoIncrRegField != regName )
    {
        //This is actually an assert case.
        return;
    }
         
    //>>get old value; baybass scale processing using read_std
    //indexValue = read_std( m_params.m_autoIncrReg, offset );
    //indexValue = registerbuf.read( m_params.m_autoIncrReg, offset );
    //<<
    
    //>>increment value
    ++indexValue;
    //<<
    
    //>>check if RAM overflow occure, reset the index pointer
    if( indexValue >= m_params.m_maxEntryCount )
    {
        EV_RAMManager& ramManagerInstance = EV_RAMManager::getRAMManager();
        if( false == ramManagerInstance.m_indexRegToParams[ regName ].m_isOverflow )    
        {
            ramManagerInstance.m_indexRegToParams[ regName ].m_isOverflow = true;  
              
            if( TR_DEBUG( REG_SIM, BIT_3, 0 ) )
            {
#if 1// The code is only for HSIO support(under Linux only)             
                ios::fmtflags oldFlags = std::cout.flags();                                                             
#endif//#if !defined ( sun4 )// The code is only for HSIO support(under Linux only) 
                
                std::cout << "WARNING: exceed max-value; trying to write auto-increment value "<< indexValue <<" (register="<< regName << " has MaxValue=" << ( m_params.m_maxEntryCount - 1 ) <<"). The value is set to 0 for channel=" << offset << std::endl;

#if 1// The code is only for HSIO support(under Linux only)                                 
                std::cout.flags( oldFlags );   
#endif//#if !defined ( sun4 )// The code is only for HSIO support(under Linux only)                 
            } 
                     
        }
        
        //0-ize the index value
        indexValue %= m_params.m_maxEntryCount;
    }
    //<<
    
    //>>save new value; baybass scale processing using write_std
    write_std( m_params.m_autoIncrReg, offset, indexValue );
    //<<
}
    
int32* EV_TableRegister::getMemoryPtr(
    int32 regName//entryFieldId,
    , int32 offset//this is pin/channel number
    , int32& ramIndex
)const
{
    //>>get register memory pointer: the memory is addressed by pin/channel offset, current RAM entry index and entry field
    //>>get RAM index value    
    ramIndex = read_std( m_params.m_autoIncrReg, offset );
    //<<
        
    //>>get order number of entry filed 
    int32 entryFieldOffset = getEntryFieldOffset( regName );
    //<<get register memory pointer  
    
    int32 memOffset;
    //>>calculate memory offset inside RAM
    memOffset = ramIndex * m_params.m_maxEntrySize + entryFieldOffset;
    
    return ( m_pMemory + memOffset );
    //<<  
}

bool EV_TableRegister::write(
    int32 regName,//entryFieldId,
    int32 offset,//this is pin/channel number
    int32 value
)
{
    int32* pMemory = 0;
    int32 ramIndex;
    
    //>>get register memory pointer    
    pMemory = getMemoryPtr( regName, offset, ramIndex );
    //<<
    
    int32 data = value;

    //>>process write-enable bit protected data
    if ( 0 != simreg[ regName ].mask_bits )
    {      
        //get write protect mask
        int32 wpMask = get_wp_mask( regName, data );
        
        //>>read old value
        int32 oldValue = *pMemory;
        
        //mask read data
        registerbuf.mask_for_reading( regName, oldValue );
        //<<
        
        //change the input data acording to the wp-mask
        data = ( (data & wpMask) | ( oldValue & ~wpMask) );
    }
    //<<process write-enable bit protected data
        
    //>>mask to be written data    
    registerbuf.mask_for_writing( regName, data );
    //<<
   
    //>>write data into RAM
    *pMemory = data;
    
    //>>if regName is auto-increment field, increment entry index; return if the memory overflow has occured
    incrementRamIndex( regName, offset, ramIndex );
    //<<
            
    //return False if an overflow has occured, otherwise return True
    return true;
}  
  
bool EV_TableRegister::read(
    int32 regName,//entryFieldId,
    int32 offset,//this is pin/channel number
    int32& value
)const
{
    int32* pMemory = 0;
    int32 ramIndex;
    
    //>>get register memory pointer    
    pMemory = getMemoryPtr( regName, offset, ramIndex );
    //<<
    
    //>>read data from RAM
    value = *pMemory;
    //<<
    
    //>>mask read data
    registerbuf.mask_for_reading( regName, value );
    //<<
    
    //>>if regName is auto-increment field, increment entry index; return if the memory overflow has occured
    incrementRamIndex( regName, offset, ramIndex );
    //<<
    
    return true;       
} 
//<<<<<<

//>>>>>>
EV_RAMManager& EV_RAMManager::getRAMManager()
{
    return m_instance;
}

void EV_RAMManager::addIndexRegParams( 
    int32 regName
    , unsigned32 maxValue 
)
{    
    m_indexRegToParams[ regName ].m_maxValue = maxValue;
}

const unsigned int MAX_DATA_FIELD_COUNT = 10;

struct EV_RAMSimDesc
{
    HSIO_RAM_TYPE id;
    unsigned int format;
    unsigned int entryCount;   
    unsigned int idxReg;       
    //the last reg in the array causes autoincrement if Index reg
    unsigned int dataRegs[ MAX_DATA_FIELD_COUNT ];  
};
 
//>>The array of HSIO RAM simulation paramteres; 
//this table should be altered in order to change simulation params    
EV_RAMSimDesc hsioRAMs[] = { 
                       
        { TX_SEG_ORDER_HSIO_RAM       
            , FPGA_SPECIFIC
            , SIZE_1K 
            , STXSOIX 
            , { STXSODA }            
        }

        , { RX_SEG_ORDER_HSIO_RAM       
            , LANE_SPECIFIC
            , SIZE_1K
            , SRXSOIX
            , { SRXSODA }             
        }                                

       , { TX_SEG_POINTER_HSIO_RAM       
            , LANE_SPECIFIC
            , SIZE_1K
            , STXSPIX
            , { STXSPDA }             
        }                         
        
       , { RX_SEG_POINTER_HSIO_RAM       
            , LANE_SPECIFIC
            , SIZE_1K
            , SRXSPIX
            , { SRXSPDA }              
        }        
       
         
      , { TX_SEG_LENGTH_HSIO_RAM       
            , FPGA_SPECIFIC
            , SIZE_1K
            , STXSLIX
            , { STXSLDA }          
        }
        
      , { RX_SEG_LENGTH_HSIO_RAM       
            , LANE_SPECIFIC
            , SIZE_1K
            , SRXSLIX
            , { SRXSLDA }             
        }        
                                
     , { TX_SEG_ATTRIB_HSIO_RAM       
            , FPGA_SPECIFIC
            , SIZE_1K
            , STXSAIX
            , { STXSADA }             
        }

     , { RX_SEG_ATTRIB_HSIO_RAM       
            , FPGA_SPECIFIC
            , SIZE_1K
            , SRXSAIX
            , { SRXSADA }             
        }        
         
    , { TX_PATTERN_LOG_HSIO_RAM       
            , LANE_SPECIFIC
            , 64
            , SPLOGIX
            , { SPLOGDA0, SPLOGDA1, SPLOGDA2 }
        }

    , { RX_DLOG_HSIO_RAM       
            , LANE_SPECIFIC
            , 64
            , SDLOGIX
            , { SDLOGDA0, SDLOGDA1, SDLOGDA2, SDLOGDA3, SDLOGDA4 }
        }
                  
    , { TX_HSIO_BRAM       
            , LANE_SPECIFIC
            , SIZE_1K
            , STXBRIX
            , { STXBRD }
        }

    , { RX_HSIO_BRAM       
            , LANE_SPECIFIC
            , SIZE_1K
            , SRXBRIX
            , { SRXBRD }
        }
                                                                                                                                
     , { SD_HSIO_RAM
            , LANE_SPECIFIC
            , SIZE_1K
            , SSDRIX
            , { SSDRDA }
        }

     , { JITTER_HSIO_RAM
            , FPGA_SPECIFIC
            , 512
            , SJITTERIX
            , { SJITTERDA }
        }
                                     
     , { MATCH_FOUND_DATA_HSIO_RAM
            , LANE_SPECIFIC
            , 32
            , SMCHFNDCTL
            , { SMCHFNDD0, SMCHFNDD1, SMCHFNDD2 }
        }

     , { EYE_MASK_FAIL_COUNT_DATA_HSIO_RAM
            , LANE_SPECIFIC
            , 12
            , SEMFLCIX
            , { SEMFLCDA }
        }
                      
     , { TX_DATA_SOURCE_HSIO_RAM
            , LANE_SPECIFIC
            , SIZE_1K
            , STXDSRCIX
            , { STXDSRCDA }
        }                
};
//<<The array of HSIO RAM simulation paramteres

EV_RAMManager::EV_RAMManager()
{   
    //>>For debugging the tpa_server process
    //sleep(90);      
    //<<       
    
    //>>initialise with NONE_TYPE the m_regNameToRamType
    for(    unsigned int currReg = 0;
            currReg < sizeof( m_regNameToRamType )/sizeof( m_regNameToRamType[0] );
            ++currReg
    )
    {
        m_regNameToRamType[ currReg ] = NONE_HSIO_RAM_TYPE;
    }
    //<<
              
    //>>
    for(    unsigned int currIndexReg = 0;
            currIndexReg < sizeof( m_indexRegToParams )/sizeof( m_indexRegToParams[0] );
            ++currIndexReg
    ) 
    {
        m_indexRegToParams[ currIndexReg ].m_maxValue = MAX_INT_VALUE;
        m_indexRegToParams[ currIndexReg ].m_isOverflow = false;
    }  
    //<< 
      
    //>>reserve space
    m_RamTableRegisters.reserve( NONE_HSIO_RAM_TYPE );
    //<<
    
    unsigned int descCount = sizeof( hsioRAMs ) / sizeof( hsioRAMs[0] );
    
    for(    unsigned int descIndex = 0;
            descIndex < descCount;
            ++descIndex
    )
    {
        int32 entryCount = hsioRAMs[ descIndex ].entryCount;

        
        std::vector<EV_TableRegister*> tableRegs;
        EV_TableParams tableParams( 
                                hsioRAMs[ descIndex ].id
                                , hsioRAMs[ descIndex ].format
                                , entryCount
                            );
        
                       
        //>>add index register
        tableParams.addEntryField( 
                hsioRAMs[ descIndex ].idxReg
                , RAM_REG_TYPE_IND
            );  
        //<<
            
        
        //iterate on data registers    
        for(    unsigned int dataRegIndex = 0;
                dataRegIndex < MAX_DATA_FIELD_COUNT;
                ++dataRegIndex
        )
        {
            //If the current register is the last one, then it is Autoincrement data-reg
            if( 0 == hsioRAMs[ descIndex ].dataRegs[ dataRegIndex + 1 ] )            
            {
                tableParams.addEntryField( 
                        hsioRAMs[ descIndex ].dataRegs[ dataRegIndex ]
                        , RAM_REG_TYPE_AUTOINCR_DATA 
                    );  
                    
                //the last reg in the list
                break;
            }
            
            //otherwise it is an ordinary data-reg
            tableParams.addEntryField( 
                    hsioRAMs[ descIndex ].dataRegs[ dataRegIndex ]
                    , RAM_REG_TYPE_DATA 
                );                 
        }
        
        int32 instanceIndex;
        int32 maxInstance = tableParams.getMaxInstanceCount();
            
        for(    instanceIndex = 0; 
                instanceIndex < maxInstance; 
                ++instanceIndex 
        )
        {
            EV_TableRegister* pTableRegister = 0;
            
            pTableRegister = new EV_TableRegister( tableParams, instanceIndex );
            tableRegs.push_back( pTableRegister );
        }
        
        addTableRegisterList( hsioRAMs[ descIndex ].id, tableRegs );
 
#ifdef FILL_SIM_RAMS
//>>This block is only for testing purposes to fill RAMs in simulation mode with 0xFFFFFFFF 
        {                       
            fprintf( stdout, "EV_RAMManager::EV_RAMManager() initilizing RAM=%d ...\n", hsioRAMs[ descIndex ].id );
            
            int32 currVector;
            int32 inst;
            int32 perSiteInst;
            int32 maxInstance = tableParams.getMaxInstanceCount();
            int32 value;
            int32 indexReg;
            int32 reg;
            unsigned maxSiteCount = 4;
            unsigned curSite;

            //>>be sure that all indises are set to the beginning of ram - to 0
            indexReg = hsioRAMs[ descIndex ].idxReg;
            
            //Init Site1 only!
            //maxInstance *= hsioRAMs[ descIndex ].format; //commented to initialise only Site1 data
            maxInstance = 64;
            
            unsigned int data0xFFFFFFFF= 0xFFFFFFFF;
            for(    currVector = 0;
                    currVector < entryCount;
                    ++currVector )       
            {                                        
                for(    inst = 0; 
                        inst < maxInstance; 
                        inst += hsioRAMs[ descIndex ].format
                ) 
                {
                    write( indexReg, inst, currVector );

                                                            
                    for(    unsigned int dataRegIndex = 0;
                            dataRegIndex < MAX_DATA_FIELD_COUNT;
                            ++dataRegIndex
                    )
                    {
                        reg = hsioRAMs[ descIndex ].dataRegs[ dataRegIndex ];                    
                        
                        if( 0 == reg )            
                        {
                            break;
                        } 
                        
                        int idx;
                        read( indexReg, inst, idx ); 
                                                                                     
                        //>>write to data register  
                        write( 
                                reg
                                , inst
                                , data0xFFFFFFFF
                            );  
                        //<<                          
                        
                        
                        fprintf( stdout, "written 0x%X (vector=%d(index=%d) register=%d instance=%d)\n"
                                , data0xFFFFFFFF
                                , currVector
                                , idx
                                , reg
                                , inst 
                            );                        
                    }
                    
                    fprintf( stdout, "\n\n" );  
                }          
            }
            
            //>>set Index registers to the beginning of ram - to 0
            for(    inst = 0; 
                    inst < maxInstance; 
                    ++inst
            )            
            {
                write( indexReg, inst, 0 );  
            }
            //<<          
            
            //>>readback
            fprintf( stdout, "//>>readback\n" );
            for(    currVector = 0;
                        currVector < entryCount;
                        ++currVector )  
            {
                for(    inst = 0; 
                        inst < maxInstance; 
                        ++inst
                )            
                {
                    write( indexReg, inst, currVector );
                                        
                    for(    unsigned int dataRegIndex = 0;
                            dataRegIndex < MAX_DATA_FIELD_COUNT;
                            ++dataRegIndex
                    )
                    {
                        reg = hsioRAMs[ descIndex ].dataRegs[ dataRegIndex ];                    
                        
                        if( 0 == reg )            
                        {
                            break;
                        } 
                            
                        int idx;
                        read( indexReg, inst, idx );                                    
                        //>>read to data register  
                        if( false == read( reg, inst, value )
                            | value != data0xFFFFFFFF 
                        )   
                        {
                            fprintf( stdout, "0x%X != 0x%X (vector=%d(index=%d) register=%d instance=%d)\n"
                                    , data0xFFFFFFFF
                                    , value
                                    , idx
                                    , currVector
                                    , reg
                                    , inst 
                                ); 
                        }                      
                    }
                } 
            }
            fprintf( stdout, "//<<readback\n" );
            //<<readback
            
            for(    inst = 0; 
                        inst < maxInstance; 
                        ++inst
            )            
            {
                write( indexReg, inst, 0 );  
            }              
        } 
//<<This block is only for testing purposes to fill RAMs in simulation mode with 0xFFFFFFFF                                
#endif//#ifdef FILL_SIM_RAMS     
    }  
} 

EV_RAMManager::~EV_RAMManager()
{
#ifdef FX1_SIMRW_DEBUG
    {        
        try
        {
            debugOut_G << "The m_RamTableRegisters.size() = " << m_RamTableRegisters.size() <<std::endl;
           
            for(    unsigned int currRamType = FIRST_HSIO_RAM;
                    currRamType < NONE_HSIO_RAM_TYPE;
                    ++currRamType
            )
            {
                debugOut_G << "Current ramType = " << currRamType <<std::endl;
                std::vector< EV_TableRegister* >& ramTableRegsVector = m_RamTableRegisters.at( currRamType );
            }                
        }
        catch(...)
        {
            debugOut_G << "Exception is thrown by vector::at() !" <<std::endl;
        } 
        
        debugOut_G.close();
    }
#endif//#ifdef FX1_SIMRW_DEBUG
    
    for(    unsigned int currRamType = FIRST_HSIO_RAM;
            currRamType < NONE_HSIO_RAM_TYPE;
            ++currRamType
    )
    {
        //I use vector::at operator instead of vector::[] to throw exception 
        //if the m_RamTableRegisters does not contain an entry at currRamType position
        std::vector< EV_TableRegister* >& ramTableRegsVector = m_RamTableRegisters.at( currRamType );
        std::vector< EV_TableRegister* >::iterator iterVector;
        
        for(    iterVector = ramTableRegsVector.begin();
                iterVector != ramTableRegsVector.end();
                ++iterVector
        ) 
        {
            delete (*iterVector);
        }
    }   
}
      
void EV_RAMManager::addTableRegisterList( 
    HSIO_RAM_TYPE ramType, 
    const std::vector< EV_TableRegister*>& tableRegList 
)
{
    //>>check if any of the table registers are not in the m_regNameToRamName map, add them to map
    const std::vector< int32 >& entryFields = tableRegList[0]->m_params.getAllEntryFields();
    std::vector< int32 >::const_iterator iterEntryField;
    
    for(    iterEntryField = entryFields.begin();
            iterEntryField != entryFields.end();
            ++iterEntryField
    )
    {
        int32 regName = ( *iterEntryField );
        /*
        //if not found in map
        if( m_regNameToRamType.end() == m_regNameToRamType.find( regName ) )
        {
            //add to map
            m_regNameToRamType[ regName ] = ramType;            
        } 
        */
        m_regNameToRamType[ regName ] = ramType;
    }
    //<<
    
    //add the list to m_RamTableRegisters    
    //WARNIGN: The "m_RamTableRegisters.begin() + ramType" works only for random access/vector iterators
    //The m_RamTableRegisters is std::vector
    m_RamTableRegisters.insert( m_RamTableRegisters.begin() + ramType, tableRegList );
#ifdef FX1_SIMRW_DEBUG
    debugOut_G << "The ramType=" << ramType << " is added to the m_RamTableRegisters; m_RamTableRegisters.size() = " << m_RamTableRegisters.size() << std::endl;
#endif//#ifdef FX1_SIMRW_DEBUG   
}

EV_TableRegister* EV_RAMManager::getTableRegister( 
    int32 regName, 
    int32 offset 
)const
{
    //>>check, if the regName is a entry-field register and included into any RAMm continue, 
    //otherwise(if the register is Index-type) return NULL     
    HSIO_RAM_TYPE ramType = m_regNameToRamType[ regName ];
    if( NONE_HSIO_RAM_TYPE == ramType )
    {
        return 0;
    }
    //<<   
    
    const std::vector< EV_TableRegister* >& ramTableRegsVector = m_RamTableRegisters[ ramType ];
    int32 instanceOffset = ramTableRegsVector[0]->getInstanceOffest( offset );
    return ( ramTableRegsVector[ instanceOffset ] );
}
  
bool EV_RAMManager::write(
    int32 regName, 
    int32 offset, //this is pin/channel number
    int32 value
)
{   
    //>>get EV_TableRegister by name and instance number
    EV_TableRegister* pTableReg = getTableRegister( regName, offset );
    if( 0 == pTableReg )
    {   
        unsigned32 maxValue = m_indexRegToParams[ regName ].m_maxValue;
        //>>truncate the value to 0 if it exceeds the maximal value(m_indexRegToParams[ regName ]) 
        if( value >= maxValue )
        {
            if( false == m_indexRegToParams[ regName ].m_isOverflow )    
            {
                m_indexRegToParams[ regName ].m_isOverflow = true;
                
                if( TR_DEBUG( REG_SIM, BIT_3, 0 ) )
                {
#if 1// The code is only for HSIO support(under Linux only)   
                    ios::fmtflags oldFlags = std::cout.flags();
#endif//#if !defined ( sun4 )// The code is only for HSIO support(under Linux only)   
                    
                    std::cout << "WARNING: exceed max-value; trying to write "<< value <<" (register="<< regName << " has MaxValue=" << (maxValue - 1) <<"). The value is set to " << (value % maxValue) <<  " for channel=" << (unsigned int)offset << std::endl;

#if 1// The code is only for HSIO support(under Linux only)                                         
                    std::cout.flags( oldFlags );
#endif//#if !defined ( sun4 )// The code is only for HSIO support(under Linux only)                     
                }
            }
                        
            value %= maxValue;
        }       
        //<<
        
        write_std( regName, offset, value );
        return true;
    }
    //<<

    //>>write data into EV_TableRegister by regName/entryField and pin/channel number
    return pTableReg->write( regName, offset, value ); 
    //<<       
}

bool EV_RAMManager::read(
    int32 regName, 
    int32 offset, 
    int32& value
)const
{   
    //>>get EV_TableRegister by name and instance number
    EV_TableRegister* pTableReg = getTableRegister( regName, offset );
    if( 0 == pTableReg )
    {
        //read value
        value = read_std( regName, offset );                      
        //<<         
        
        return true;        
    }
    //<<
    
    //>>read data from EV_TableRegister by regName
    return pTableReg->read( regName, offset, value ); 
    //<<
}

//<<Simulator interface implementation
/* ***************************************************************************** */

//>>HSIO register-exseption callbacks
int32 write_STXSOIX(int32 regName, int32 regOffset, int32 inValue)
{
    //write data into simulator
    return write_sim( regName, regOffset, inValue );
}

int32 read_STXSOIX(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 write_STXSODA(int32 regName, int32 regOffset, int32 inValue)
{
    //write data into simulator
    return write_sim( regName, regOffset, inValue );
}

int32 read_STXSODA(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 write_SRXSOIX(int32 regName, int32 regOffset, int32 inValue)
{
    //write data into simulator
    return write_sim( regName, regOffset, inValue );
}

int32 read_SRXSOIX(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 write_SRXSODA(int32 regName, int32 regOffset, int32 inValue)
{
    //write data into simulator
    return write_sim( regName, regOffset, inValue );
}

int32 read_SRXSODA(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 write_STXSLIX(int32 regName, int32 regOffset, int32 inValue)
{
    //write data into simulator
    return write_sim( regName, regOffset, inValue );
}

int32 read_STXSLIX(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 write_STXSLDA(int32 regName, int32 regOffset, int32 inValue)
{
    //write data into simulator
    return write_sim( regName, regOffset, inValue );
}

int32 read_STXSLDA(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 write_SRXSLIX(int32 regName, int32 regOffset, int32 inValue)
{
    //write data into simulator
    return write_sim( regName, regOffset, inValue );
}

int32 read_SRXSLIX(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 write_SRXSLDA(int32 regName, int32 regOffset, int32 inValue)
{
    //write data into simulator
    return write_sim( regName, regOffset, inValue );
}

int32 read_SRXSLDA(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 write_STXSPIX(int32 regName, int32 regOffset, int32 inValue)
{
    //write data into simulator
    return write_sim( regName, regOffset, inValue );
}

int32 read_STXSPIX(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 write_STXSPDA(int32 regName, int32 regOffset, int32 inValue)
{
    //write data into simulator
    return write_sim( regName, regOffset, inValue );
}

int32 read_STXSPDA(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 write_SRXSPIX(int32 regName, int32 regOffset, int32 inValue)
{
    //write data into simulator
    return write_sim( regName, regOffset, inValue );
}

int32 read_SRXSPIX(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 write_SRXSPDA(int32 regName, int32 regOffset, int32 inValue)
{
    //write data into simulator
    return write_sim( regName, regOffset, inValue );
}

int32 read_SRXSPDA(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 write_STXSAIX(int32 regName, int32 regOffset, int32 inValue)
{
    //write data into simulator
    return write_sim( regName, regOffset, inValue );
}

int32 read_STXSAIX(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 write_STXSADA(int32 regName, int32 regOffset, int32 inValue)
{
    //write data into simulator
    return write_sim( regName, regOffset, inValue );
}

int32 read_STXSADA(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 write_SRXSAIX(int32 regName, int32 regOffset, int32 inValue)
{
    //write data into simulator
    return write_sim( regName, regOffset, inValue );
}

int32 read_SRXSAIX(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 write_SRXSADA(int32 regName, int32 regOffset, int32 inValue)
{
    //write data into simulator
    return write_sim( regName, regOffset, inValue );
}

int32 read_SRXSADA(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 write_STXBRIX(int32 regName, int32 regOffset, int32 inValue)
{
    //write data into simulator
    return write_sim( regName, regOffset, inValue );
}

int32 read_STXBRIX(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 write_STXBRD(int32 regName, int32 regOffset, int32 inValue)
{
    //write data into simulator
    return write_sim( regName, regOffset, inValue );
}

int32 read_STXBRD(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 write_SRXBRIX(int32 regName, int32 regOffset, int32 inValue)
{
    //write data into simulator
    return write_sim( regName, regOffset, inValue );
}

int32 read_SRXBRIX(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 write_SRXBRD(int32 regName, int32 regOffset, int32 inValue)
{
    //write data into simulator
    return write_sim( regName, regOffset, inValue );
}

int32 read_SRXBRD(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 read_SPLOGIX(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 read_SPLOGDA0(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 read_SPLOGDA1(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 read_SPLOGDA2(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 read_SDLOGIX(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 read_SDLOGDA0(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 read_SDLOGDA1(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 read_SDLOGDA2(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 read_SDLOGDA3(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 read_SDLOGDA4(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 write_SJITTERIX(int32 regName, int32 regOffset, int32 inValue)
{
    //write data into simulator
    return write_sim( regName, regOffset, inValue );
}

int32 read_SJITTERIX(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 write_SJITTERDA(int32 regName, int32 regOffset, int32 inValue)
{
    //write data into simulator
    return write_sim( regName, regOffset, inValue );
}

int32 read_SJITTERDA(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 read_SMCHFNDCTL(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 read_SMCHFNDD0(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 read_SMCHFNDD1(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 read_SMCHFNDD2(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 read_SEMFLCIX(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 read_SEMFLCDA(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 write_SSDRIX(int32 regName, int32 regOffset, int32 inValue)
{
    //write data into simulator
    return write_sim( regName, regOffset, inValue );
}

int32 read_SSDRIX(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 write_SSDRDA(int32 regName, int32 regOffset, int32 inValue)
{
    //write data into simulator
    return write_sim( regName, regOffset, inValue );
}

int32 read_SSDRDA(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 write_STXDSRCIX(int32 regName, int32 regOffset, int32 inValue)
{
    //write data into simulator
    return write_sim( regName, regOffset, inValue );
}

int32 read_STXDSRCIX(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

int32 write_STXDSRCDA(int32 regName, int32 regOffset, int32 inValue)
{
    //write data into simulator
    return write_sim( regName, regOffset, inValue );
}

int32 read_STXDSRCDA(int32 regName, int32 regOffset)
{  
  //read data from simulator
  return read_sim( regName, regOffset );
}

// *****************************************************************************

//<<HSIO register-exseption callbacks

//#endif         
