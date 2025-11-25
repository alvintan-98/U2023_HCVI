////////////////////////////////////////////////////////////////////////////////
// File:        thc_DcvPmu.cpp
//
// Detailed comments on DcvPmu functions appear in the base class
// (DcvPmu.cpp).  The comments in this file are mainly limited to pointing out
// implementation details, and differences from the generic behavior.
// 2016- Feb 02 Moved the version from /vobs/diags/libdiags/thctl_DcvPmu/thctl_DcvPmu.cpp to 
//               /vobs/diags/libdiags/thc_DcvPmu/thc_DcvPmu.cpp
//
////////////////////////////////////////////////////////////////////////////////

#include "thc_DcvPmu.h"                            // Class definition must be the first #include
#include "XDB/Phoenix/derived/registers/THCTL.h"	 // THCTL register definitions
#include "libdiags/phx_DcvUtil/phx_thctl.h"

#include <iostream>
#include <string.h>
#include <fstream>
#include <math.h>
#include <vector>

using namespace std;
using namespace UTL;




//const char* convert_range_enum_to_string (VI_RANGES range_enum);
static UTL_DELAY_MANAGER* DelayManager = UTL_DELAY_MANAGER::GetDelayManager();
// ************************************************************************

thc_dcvpmu::thc_dcvpmu()
{
   for (unsigned int t=0; t<MAX_NUM_THC; t++) {
      cage_no[t] = t;
      slot_no[t] = 30 + (t*32);  // see http://appswiki.ltx.com/twiki/bin/view/Drivers/PhoenixSlotNumbering
      m_voltage_range[t] = 0.0;
      m_current_range[t] = THCTL_I_RANGE_UNKNOWN;
   }

	dcvpmu_object_init();
   // Install error handler for Unison driver errors
   // This is disabled until examples are available.
   //ERR.InstallErrorHandler(pmuErrorHandler);
}

// ************************************************************************

thc_dcvpmu::thc_dcvpmu(unsigned int cage, int slot)
{
   // TODO:  Need to figure out how to properly initialize the other
   // (unspecified) cage and slot.
	cage_no[0] = cage;
	slot_no[0] = slot;
   cout << "DcvPmu::DcvPmu:  Warning:  call to incomplete class xtor." << endl;

	dcvpmu_object_init();
   // Install error handler for Unison driver errors
   // Disabled until examples are available.
   // ERR.InstallErrorHandler(pmuErrorHandler);
}

// ************************************************************************

thc_dcvpmu::~thc_dcvpmu()
{
	// Nothing to do here.
   // Disabled until examples are available.
   // ERR.UninstallErrorHandler();
}

// ************************************************************************
	
bool thc_dcvpmu::dcvpmu_object_init()
{
	// The intent of this method is it initialize member variables that
   // will be left constant for the life of the object.  Hardware init is done
   // elsewhere.

	max_positive_voltage = 16.0;
	max_negative_voltage = -(max_positive_voltage);

	max_positive_current = 0.1;
	max_negative_current = -(max_positive_current);

   // this is the only measure mode supported by THC.
   for (unsigned int t=0; t<MAX_NUM_THC; t++) {
      meas_mode[t] = MEASURE_VOLTAGE_MODE;
   }

	first_channel = 1;
	last_channel  = 1;

	//thc_dcvpmu::init();

	// Fill in pmu info structure for the THC
	pmu_info.pmu_type = PHX_THCTL;
	pmu_info.num_channels = 1;
	pmu_info.first_channel_num = first_channel;

	return(true);
}

// Convert backplane slot number (e.g. 30, 62, etc.), as specified by the
// client, to THC number (0 or 1).  Clients request generic PMU resources by
// slot and channel, but the class internal shadow memory is indexed by crate
// (thc) number.
// For slot number assignments, see
// http://appswiki.ltx.com/twiki/bin/view/Drivers/PhoenixSlotNumbering
unsigned int thc_dcvpmu::get_thc_index_for_slot(int slot)
{
   if(slot == 208)
	   return 0;
   if (slot > 63) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DcvPmu::get_thc_index_for_slot:  illegal slot number.", NO_SITES, IntS(slot), __FILE__, __LINE__);
      return 0;
   }
   unsigned int crate = slot / 32;
   slot = slot % 32;

   return crate;
}

// Convert a slot number (i.e. 5, 19, etc.) to a THC slot number.
unsigned int thc_dcvpmu::get_thc_for_slot(int slot)
{
   if(slot == 208)
	  return THC_UTL_SLOT_NUM;
   if (slot > 63) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DcvPmu::get_thc_for_slot:  illegal slot number.", NO_SITES, IntS(slot), __FILE__, __LINE__);
      return 0;
   }

   unsigned int slotNum = (slot < 32) ? 30 : 62;

   return slotNum;
}

// ************************************************************************

bool thc_dcvpmu::init(int slot)
{
   bool status = true;
   unsigned int t = get_thc_index_for_slot(slot);

   // Initialize shadow memory to show all switches open.
   {
	// initialize the PMU
      systemThctl::InitDCSubSystem(slot_no[t]);
      force_mode[t] = ForceNone;
      m_vsrc_polarity[t] = 0;   // 0 == positive polarity; Isrc polarity is opposite of Vsrc polarity in hdwr
      m_force_voltage[t] = 0.0;
      // SPR 134102:  set voltage / current ranges to "unknown", to force
      // clearing of the thc_dcvpmu internal cache.  When recording /
      // running generic PMU with the data sequencer, it's important to start
      // from a known state.
      m_voltage_range[t] = 0.0;
      m_current_range[t] = THCTL_I_RANGE_UNKNOWN;
      m_gate_state[t] = gateOff;  // false == gate off, true == gate on

      sdw[t].sdw_mlf_blf = false;
      sdw[t].sdw_mhf_bhf = false;
      sdw[t].sdw_vhs_bhs = false;
      sdw[t].sdw_vhf_bhf = false;
      sdw[t].sdw_vls_bls = false;
      sdw[t].sdw_vlf_blf = false;
      sdw[t].sdw_vlf_gnd = false;
      sdw[t].sdw_ihf_bhf = false;
      sdw[t].sdw_ihg_bhg = false;
      sdw[t].sdw_blf_bab1 = false;
      sdw[t].sdw_bls_bab2 = false;
      sdw[t].sdw_bhf_bab3 = false;
      sdw[t].sdw_bhs_bab4 = false;
      sdw[t].sdw_bhf_bab1 = false;
      sdw[t].sdw_bhs_bab2 = false;
      sdw[t].sdw_bhs_bhf = false;
      sdw[t].sdw_bls_blf = false;
      sdw[t].sdw_bls_gnd = false;
      sdw[t].sdw_blf_gnd = false;
      sdw[t].sdw_mlf_gnd = false;
      sdw[t].sdw_bhf_200k = false;
      sdw[t].sdw_bhf_20k = false;
      sdw[t].sdw_o_bhf_blf = false;
      sdw[t].sdw_r_bhf_blf = false;
      sdw[t].sdw_o_bhf_dhf = false;
      sdw[t].sdw_r_bhf_dhf = false;
   // Initialize pending switch changes to false (no changes pending).
   // The concept of 'pending' is explained further in the class declaration.
      sdw[t].pending_vforce = false;
      sdw[t].pending_iforce = false;

      sdw[t].pending_force_voltage = 0.0;
      sdw[t].pending_force_current = 0.0;
      sdw[t].pending_current_range = THCTL_I_RANGE_10_uA;
      sdw[t].pending_force_mode = ForceNone;  // The Pmu will be used as a measure only.
   }

	return(status);
}

// ************************************************************************

bool thc_dcvpmu::connect_channel(int slot, unsigned short channel)
{
	
	// verify that the channel number is within range of the instrument
	if (!valid_channel(channel, "DcvPmu::connect_channel"))
		return(false);
  
  return(close_relay_analog_bus_hi(slot,  channel, 1 ));
}

// ************************************************************************

bool thc_dcvpmu::disconnect_channel(int slot, unsigned short channel)
{
	// verify that the channel number is within range of the instrument
	if (!valid_channel(channel, "DcvPmu::disconnect_channel"))
		return(false);

	open_relay_analog_bus_lo(slot, channel, 1); // open force lo Ana1
	open_relay_analog_bus_lo(slot, channel, 2); // open sense lo Ana1
	open_relay_analog_bus_hi(slot, channel, 1); // open force hi Ana1
	open_relay_analog_bus_hi(slot, channel, 2); // open force hi Ana1
	open_relay_analog_bus_hi(slot, channel, 3); // open force hi Ana2
	open_relay_analog_bus_hi(slot, channel, 4); // open force hi Ana2

	open_relay_cal_bus( slot, channel);// open the relays depending on the mode we are in.

	return(false);
}

// ************************************************************************

bool thc_dcvpmu::connect_force(int slot, unsigned short channel)
{
	// verify that the channel number is within range of the instrument
	if (!valid_channel(channel, "DcvPmu::connect_force"))
		return(false);

  return(close_relay_analog_bus_hi( slot,  channel, 1 ));

}

// ************************************************************************

bool thc_dcvpmu::disconnect_force(int slot, unsigned short channel)
{
	// verify that the channel number is within range of the instrument
	if (!valid_channel(channel, "DcvPmu::disconnect_force"))
		return(false);

  return(open_relay_analog_bus_hi( slot,  channel, 1 ));
}

// ************************************************************************

bool thc_dcvpmu::connect_sense(int slot, unsigned short channel)
{
	// verify that the channel number is within range of the instrument
	if (!valid_channel(channel, "DcvPmu::connect_sense"))
		return(false);

   UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "connect_sense() is N/A for Diamondx.", NO_SITES, StringS(""), __FILE__, __LINE__);
	return(false);
}

// ************************************************************************

bool thc_dcvpmu::disconnect_sense(int slot, unsigned short channel)
{
	// verify that the channel number is within range of the instrument
	if (!valid_channel(channel, "DcvPmu::disconnect_sense"))
		return(false);

   UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "disconnect_sense() is N/A for Diamondx.", NO_SITES, StringS(""), __FILE__, __LINE__);
	return(false);
}

// ************************************************************************

//busNum: is the Analog bus line we are trying to connect the HIGH to. valid bus number 1-4
// We need a way to connect BHS_BHF which connects High sense to High Force. For this I am 
// introducing a bus number 0x10000. If bus number is 0x10000 then the codes will only close BHS_BHF
// and exit.
bool thc_dcvpmu::close_relay_analog_bus_hi(int slot, unsigned short channel, int busNum)
{

	// verify that the channel number is within range of the instrument.
	if (!valid_channel(channel, "DcvPmu::close_relay_analog_bus"))
		return(false);
	
	unsigned int thc_slot = get_thc_for_slot(slot);
	unsigned int thc_idx = get_thc_index_for_slot(slot);

	// Connect the Res Voltmeter which basically connnects the meter to Hi and low sense (close RES_VMTR K51 K18).
  // also make sure the relays K 6,8,47,5,7,34 are open. Also disconnect the reference resistors.
	if (busNum==0xA0000){ 
		systemThctl::SetRelay(thc_slot, "S_RES_VMTR_N", true); // close RES_VMTR
    systemThctl::SetRelay(thc_slot, "O_RLS_BLS_N", true);  // close RLS_BLS; K51
    systemThctl::SetRelay(thc_slot, "O_RHS_BHS_N", true);  // close RHS_BHS; K18
		systemThctl::SetRelay(thc_slot, "O_MLF_GND_N", false);// Open MLF_GND; K8
    systemThctl::SetRelay(thc_slot, "O_MLF_BLF_N", false);// Open MLF_BLF; K47
    systemThctl::SetRelay(thc_slot, "O_MHF_BHF_N", false);// Open MHF_BHF; K5
    systemThctl::SetRelay(thc_slot, "O_MHF_BHG_N", false);// Open MHF_BHF; K5
    ///systemThctl::SetRelay(thc_slot, "R_BHF_BAB1", false); // Open BHF_BAB1; k34
    systemThctl::SetReferenceResistorMux(thc_slot, REF_RESISTOR_HIZ); // Disconnect the reference resistors.

		return(true);
  }

	// Connect the 200k Ohm resistor accross High and Low Force.
	if (busNum==0x90000){ 
		systemThctl::SetRelay(thc_slot, "R_BHF_200K", true);
		sdw[thc_idx].sdw_bhf_200k = true;
		return(true);
  }

	// Connect the 20k Ohm resistor accross High and Low Force.
	if (busNum==0x70000){ 
		systemThctl::SetRelay(thc_slot, "R_BHF_20K", true);
		sdw[thc_idx].sdw_bhf_20k = true;
		return(true);
  }

	// Connect the voltage source to remote sense and return.
	// connecting sense HI and sense Lo to calbus and disconnecting the ground
	if (busNum==0x80000){ 
		systemThctl::SetRelay(thc_slot, "VHS_BHS_N", true);
		systemThctl::SetRelay(thc_slot, "O_VLS_BLS_N", true);
		systemThctl::SetRelay(thc_slot, "R_VLF_GND", false);
		systemThctl::SetRelay(thc_slot, "R_VLF_BLF", false);
		systemThctl::SetRelay(thc_slot, "O_VLS_VLF_N", false);
		systemThctl::SetRelay(thc_slot, "VHS_VHF_N", false);

		sdw[thc_idx].sdw_vhs_bhs = true;
		sdw[thc_idx].sdw_vls_bls = true;
		sdw[thc_idx].sdw_vlf_gnd = false;
		sdw[thc_idx].sdw_vlf_blf = false; 
		return(true);	
	}	

	// for crossOver connection of backplane force to sense Hi and lo.
	if (busNum==0x100000){ 
		systemThctl::SetRelay(thc_slot, "O_BLS_DLF_N", true);
		systemThctl::SetRelay(thc_slot, "O_BHS_DHF_N", true);
		return(true);	
	}	

	// for special connection to support special case for thctl.
	if (busNum==0x200000){ 
		systemThctl::SetRelay(thc_slot, "O_MLF_GND_N", false);// Open MLF_GND
		sdw[thc_idx].sdw_mlf_gnd = false;
		return(true);
	}	

	// Connect K20 
	if (busNum==0x30000){
		systemThctl::SetRelay(thc_slot, "R_RHF_BHF", true);	//	K20
		return(true);	
	}	

	// Connect a reference resistor
	switch( busNum )
	{
		case	0x20000 | REF_RESISTOR_80_KOHM :
			systemThctl::SetReferenceResistorMux(thc_slot, REF_RESISTOR_80_KOHM); // Connect the 80 kOhm resistor.
			return(true);	
		case	0x20000 | REF_RESISTOR_10_KOHM :
			systemThctl::SetReferenceResistorMux(thc_slot, REF_RESISTOR_10_KOHM); // Connect the 10 kOhm resistor.
			return(true);	
		case	0x20000 | REF_RESISTOR_1_KOHM :
			systemThctl::SetReferenceResistorMux(thc_slot, REF_RESISTOR_1_KOHM); 	// Connect the 1 kOhm resistor.
			return(true);	
		case	0x20000 | REF_RESISTOR_100_OHM :
			systemThctl::SetReferenceResistorMux(thc_slot, REF_RESISTOR_100_OHM); // Connect the 100 ohm resistor.
			return(true);	
		case	0x20000 | REF_RESISTOR_10_OHM :
			systemThctl::SetReferenceResistorMux(thc_slot, REF_RESISTOR_10_OHM); 	// Connect the 10 ohm resistor.
			return(true);	
		default :
			break;		//	falling through
	}

	// Connect ForceHi to Sense Hi and return.
	if (busNum==0x10000){ // connecting ForceHI to senseHI
		systemThctl::SetRelay(thc_slot, "R_BHS_BHF", true);
		sdw[thc_idx].sdw_bhs_bhf = true;
		return(true);	
	}	

	// Connect Force Hi to Force Low via Opto-FET (5000) or relay (6000).
	if (busNum==0x5000) {
		systemThctl::SetRelay(thc_slot, "O_BHF_BLF_N", true);
		sdw[thc_idx].sdw_o_bhf_blf = true;
		return(true);	
	}	
	if (busNum==0x6000) {
		systemThctl::SetRelay(thc_slot, "R_BHF_BLF", true);
		sdw[thc_idx].sdw_r_bhf_blf = true;
		return(true);	
	}	

	// Connect DMM Force Hi to Backplane Force Hi via Opto-FET (7000) or relay (8000).
	if (busNum==0x7000) {
		systemThctl::SetRelay(thc_slot, "O_BHF_DHF_N", true);
		sdw[thc_idx].sdw_o_bhf_dhf = true;
		return(true);	
	}	
	if (busNum==0x8000) {
		systemThctl::SetRelay(thc_slot, "R_BHF_DHF", true);
		sdw[thc_idx].sdw_r_bhf_dhf = true;
		return(true);	
	}	
	
	// TODO: SYS.Connect is the preferred way to close the analog bus relays,
	// but it's not implemented yet.  Using SYS.Connect helps ensure that the
	// cached state in the driver is always in sync with the hardware.
	
	switch (busNum){
	case 1:
		systemThctl::SetRelay(thc_slot, "R_BHF_BAB1", true); // High Force Bus1
		// Update shadow memory to show analog bus switches closed.
		// If SetRelay fails, then the shadow memory should not be updated.  No
		// driver error handler is in place yet, however
		sdw[thc_idx].sdw_bhf_bab1 = true;
		break;
	case 2:
		systemThctl::SetRelay(thc_slot, "R_BHS_BAB2", true);// High Sense Bus2
		sdw[thc_idx].sdw_bhs_bab2 = true;
		break;
	case 3:
		systemThctl::SetRelay(thc_slot, "R_BHF_BAB3", true); // High Force Bus3
		sdw[thc_idx].sdw_bhf_bab3 = true;
		break;
	case 4:
		systemThctl::SetRelay(thc_slot, "R_BHS_BAB4", true);// High Sense Bus4
		sdw[thc_idx].sdw_bhs_bab4 = true;
		break;
	default:
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "thc_dcvpmu:close_relay_analog_bus  invalid Bus Number parameter", NO_SITES, StringS("The number should be 1 to 4"), __FILE__, __LINE__);
		return(false);
	}

	close_relay_cal_bus( slot,channel); // Close the relays depending on the force mode
  // Connect to use local ground sense. 
  systemThctl::SetRelay(thc_slot, "O_MLF_BLF_N", false);// Open MLF_BLF
  sdw[thc_idx].sdw_mlf_blf = false;
  systemThctl::SetRelay(thc_slot, "O_MLF_GND_N", true);// Close MLF_GND
  sdw[thc_idx].sdw_mlf_gnd = true;
	
	return(true);
}


//busNum: is the Analog bus line we are trying to connect the LOW  to. valid bus number 1 or 2
// We need a way to Connect BLS_BLF which connects Low sense to Low Force. For this I am 
// introducing a bus number 0x10000. If bus number is 0x10000 then the codes will only close BLS_BLF
// and exit.
// We also need a way to connect ForceLow to Sense Low to GND. Therefore the following codes are introduced:
// if busNum is 0x20000 then Force Low will be connected to GND(BLF_GND). If busNum is 0x40000 then connect 
// Sense Low to GND(BLS_GND).
bool thc_dcvpmu::close_relay_analog_bus_lo(int slot, unsigned short channel, int busNum)
{
	// verify that the channel number is within range of the instrument
	if (!valid_channel(channel, "DcvPmu::close_relay_analog_bus"))
		return(false);

	unsigned int thc_slot = get_thc_for_slot(slot);
	unsigned int thc_idx = get_thc_index_for_slot(slot);

	// connect ForceLow to SenseLow and return.
	if (busNum==0x10000){ // connecting ForceLow  senseLow
		systemThctl::SetRelay(thc_slot, "R_BLS_BLF", true);
		sdw[thc_idx].sdw_bls_blf = true;
		return(true);	
	}	
	// connect ForceLow to GND and return.
	if (busNum==0x20000){ // connecting ForceLow to GND
		systemThctl::SetRelay(thc_slot, "R_BLF_GND", true);
		sdw[thc_idx].sdw_blf_gnd = true;
		return(true);	
	}	
	// connect K21
	if (busNum==0x30000){
		systemThctl::SetRelay(thc_slot, "R_RLF_BLF", true);	//	K21
		return(true);	
	}	
	
	// connect SenseLow to GND and return.
	if (busNum==0x40000){ // connecting SenseLow to GND
		systemThctl::SetRelay(thc_slot, "R_BLS_GND", true);
		sdw[thc_idx].sdw_bls_gnd = true;
		return(true);	
	}	
	
	if ((busNum<1) ||  (busNum>2)){ // should be a number 1-2.
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "thc_dcvpmu:close_relay_analog_bus  invalid Bus Number parameter", NO_SITES, StringS("The number should be 1 or 2"), __FILE__, __LINE__);
		return(false);
	}
	
	// TODO: SYS.Connect is the preferred way to close the analog bus relays,
	// but it's not implemented yet.  Using SYS.Connect helps ensure that the
	// cached state in the driver is always in sync with the hardware.
	
	if (busNum==1){
		systemThctl::SetRelay(thc_slot, "R_BLF_BAB1", true); // Low Force Bus1
		sdw[thc_idx].sdw_blf_bab1 = true;
	}
	else if (busNum==2){
		systemThctl::SetRelay(thc_slot, "R_BLS_BAB2", true);// Low Sense Bus2
		sdw[thc_idx].sdw_bls_bab2 = true;
	}

	close_relay_cal_bus( slot,channel); // Close the relays depending on the force mode
  // Connect to use local ground sense. 
  systemThctl::SetRelay(thc_slot, "O_MLF_BLF_N", false);// Open MLF_BLF
  sdw[thc_idx].sdw_mlf_blf = false;
  systemThctl::SetRelay(thc_slot, "O_MLF_GND_N", true);// Close MLF_GND
  sdw[thc_idx].sdw_mlf_gnd = true;

	return(true);
}
	
// ************************************************************************

//busNum: is the Analog bus line we are trying to disconnect the HIGH to. valid bus number 1-4
// We need a way to disConnect BHS_BHF which connects High sense to High Force. For this I am 
// introducing a bus number 0x10000. If bus number is 0x10000 then the codes will only Open BHS_BHF
// and exit.
bool thc_dcvpmu::open_relay_analog_bus_hi(int slot, unsigned short channel, int busNum){

	// verify that the channel number is within range of the instrument
	if (!valid_channel(channel, "DcvPmu::open_relay_analog_bus"))
		return(false);

	unsigned int thc_idx = get_thc_index_for_slot(slot);
	unsigned int thc_slot = get_thc_for_slot(slot);

	// DisConnect the Res Voltmeter which basically Disconnnects the meter from the cal bus
	if (busNum==0xA0000){ 
		systemThctl::SetRelay(thc_slot, "S_RES_VMTR_N", false); // Open RES_VMTR
    systemThctl::SetRelay(thc_slot, "O_RLS_BLS_N", false);  // Open RLS_BLS; K51
    systemThctl::SetRelay(thc_slot, "O_RHS_BHS_N", false);  // Open RHS_BHS; K18
		systemThctl::SetRelay(thc_slot, "O_MLF_GND_N", false);// Open MLF_GND; K8
    systemThctl::SetRelay(thc_slot, "O_MLF_BLF_N", false);// Open MLF_BLF; K47
    systemThctl::SetRelay(thc_slot, "O_MHF_BHF_N", false);// Open MHF_BHF; K5
    systemThctl::SetRelay(thc_slot, "O_MHF_BHG_N", false);// Open MHF_BHF; K5
   	systemThctl::SetRelay(thc_slot, "R_BHF_BAB1", false); // Open BHF_BAB1; k34
		return(true);
  }

	// DisConnect the 200k Ohm resistor accross High and Low Force.
	if (busNum==0x90000){ 
		systemThctl::SetRelay(thc_slot, "R_BHF_200K", false);
		sdw[thc_idx].sdw_bhf_200k = false;
    return(true);
  }

	// DisConnect the 20k Ohm resistor accross High and Low Force.
	if (busNum==0x70000){ 
		systemThctl::SetRelay(thc_slot, "R_BHF_20K", false);
		sdw[thc_idx].sdw_bhf_20k = false;
    return(true);
  }

	// disconnecting sense HI/Lo from calbus 
	if (busNum==0x80000){ 
		systemThctl::SetRelay(thc_slot, "VHS_BHS_N", false);
		systemThctl::SetRelay(thc_slot, "O_VLS_BLS_N", false);
		sdw[thc_idx].sdw_vhs_bhs = false;
		sdw[thc_idx].sdw_vls_bls = false;
		sdw[thc_idx].sdw_vlf_gnd = false;
		return(true);	
	}	

	// for crossOver connection of backplane force to sense Hi and lo.
	if (busNum==0x100000){ 
		systemThctl::SetRelay(thc_slot, "O_BLS_DLF_N", false);
		systemThctl::SetRelay(thc_slot, "O_BHS_DHF_N", false);
		return(true);	
	}		

	// disconnect K20
	if (busNum==0x30000){
		systemThctl::SetRelay(thc_slot, "R_RHF_BHF",   false);	//	K20
		return(true);	
	}	

	// disconnect reference resistors
	if (busNum==0x20000){
		systemThctl::SetReferenceResistorMux(thc_slot, REF_RESISTOR_HIZ); // disconnect reference resistors
		return(true);	
	}		

	// disconnect ForceHi from Sense Hi and return.
	if (busNum==0x10000){ // disconnecting ForceHI from senseHI
		systemThctl::SetRelay(thc_slot, "R_BHS_BHF", false);
		sdw[thc_idx].sdw_bhs_bhf = false;
		return(true);	
	}	

	// Disconnect Force Hi from Force Low via Opto-FET (5000) or relay (6000).
	if (busNum==0x5000) {
		systemThctl::SetRelay(thc_slot, "O_BHF_BLF_N", false);
		sdw[thc_idx].sdw_o_bhf_blf = false;
		return(true);	
	}	
	if (busNum==0x6000) {
		systemThctl::SetRelay(thc_slot, "R_BHF_BLF", false);
		sdw[thc_idx].sdw_r_bhf_blf = false;
		return(true);	
	}	
	
	// Disconnect DMM Force Hi from Backplane Force Hi via Opto-FET (7000) or relay (8000).
	if (busNum==0x7000) {
		systemThctl::SetRelay(thc_slot, "O_BHF_DHF_N", false);
		sdw[thc_idx].sdw_o_bhf_dhf = false;
		return(true);	
	}	
	if (busNum==0x8000) {
		systemThctl::SetRelay(thc_slot, "R_BHF_DHF", false);
		sdw[thc_idx].sdw_r_bhf_dhf = false;
		return(true);	
	}	
	
		
	// TODO: SYS.Connect is the preferred way to close the analog bus relays,
	// but it's not implemented yet.  Using SYS.Connect helps ensure that the
	// cached state in the driver is always in sync with the hardware.
	
	switch (busNum){
	case  1:
		systemThctl::SetRelay(thc_slot, "R_BHF_BAB1", false); // High Force Bus1
		// Update shadow memory to show analog bus switches closed.
		// If SetRelay fails, then the shadow memory should not be updated.  No
		// driver error handler is in place yet, however
		sdw[thc_idx].sdw_bhf_bab1 = false;
		break;
	case  2:
		systemThctl::SetRelay(thc_slot, "R_BHS_BAB2", false);// High Sense Bus2
		sdw[thc_idx].sdw_bhs_bab2 = false;
		break;
	case  3:
		systemThctl::SetRelay(thc_slot, "R_BHF_BAB3", false); // High Force Bus3
		sdw[thc_idx].sdw_bhf_bab3 = false;
		break;
	case  4:
		systemThctl::SetRelay(thc_slot, "R_BHS_BAB4", false);// High Sense Bus4
		sdw[thc_idx].sdw_bhs_bab4 = false;
		break;
	default:
         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "thc_dcvpmu:open_relay_analog_bus  invalid Bus Number parameter", NO_SITES, StringS("The number should be 1 to 4"), __FILE__, __LINE__);
		return(false);
	}

return(true);
}

//busNum: is the Analog bus line we are trying to disconnect the LOW  to. valid bus number 1 or 2
// We need a way to disConnect BLS_BLF which connects Low sense to Low Force. For this I am 
// introducing a bus number 0x10000. If bus number is 0x10000 then the codes will only Open BLS_BLF
// and exit.
// We also need a way to disconnect ForceLow and Sense Low from GND. Therefore the following codes are introduced:
// if busNum is 0x20000 then Force Low will be disconnected from GND(BLF_GND). If busNum is 0x40000 then disconnect 
// Sense Low from GND(BLS_GND).
bool thc_dcvpmu::open_relay_analog_bus_lo(int slot, unsigned short channel, int busNum){

	// verify that the channel number is within range of the instrument
	if (!valid_channel(channel, "DcvPmu::open_relay_analog_bus"))
		return(false);

	unsigned int thc_idx = get_thc_index_for_slot(slot);
	unsigned int thc_slot = get_thc_for_slot(slot);

	// disconnect ForceLow from SenseLow and return.
	if (busNum==0x10000){ // disconnecting ForceLow from senseLow
		systemThctl::SetRelay(thc_slot, "R_BLS_BLF", false);
		sdw[thc_idx].sdw_bls_blf = false;
		return(true);	
	}	
	// disconnect ForceLow from GND and return.
	if (busNum==0x20000){ // disconnecting ForceLow from GND
		systemThctl::SetRelay(thc_slot, "R_BLF_GND", false);
		sdw[thc_idx].sdw_blf_gnd = false;
		return(true);	
	}	
	// disconnect SenseLow from GND and return.
	if (busNum==0x40000){ // disconnecting SenseLow from GND
		systemThctl::SetRelay(thc_slot, "R_BLS_GND", false);
		sdw[thc_idx].sdw_bls_gnd = false;
		return(true);	
	}	
	// disconnect K21
	if (busNum==0x30000){
		systemThctl::SetRelay(thc_slot, "R_RLF_BLF", false);	//	K21
		return(true);	
	}	
	
	if ((busNum<1) ||  (busNum>2)){ // should be a number 1-2.
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "thc_dcvpmu:open_relay_analog_bus  invalid Bus Number parameter", NO_SITES, StringS("The number should be 1 or 2"), __FILE__, __LINE__);
		return(false);
	}
		
	// TODO: SYS.Connect is the preferred way to close the analog bus relays,
	// but it's not implemented yet.  Using SYS.Connect helps ensure that the
	// cached state in the driver is always in sync with the hardware.
	
	if (busNum==1){
		systemThctl::SetRelay(thc_slot, "R_BLF_BAB1", false); // Low Force Bus1
		sdw[thc_idx].sdw_blf_bab1 = false;
	}
	else if (busNum==2){
		systemThctl::SetRelay(thc_slot, "R_BLS_BAB2", false);// Low Sense Bus2
		sdw[thc_idx].sdw_bls_bab2 = false;
	}

	return(true);
}

// ************************************************************************

bool thc_dcvpmu::close_relay_cal_bus(int slot, unsigned short channel)
{
   const unsigned int segment = 2;  // THC FPGA is in bus seg 2

   if (!valid_channel(channel, "DcvPmu::close_relay_cal_bus"))
      return(false);

   unsigned int thc_idx = get_thc_index_for_slot(slot);
   unsigned int thc_slot = get_thc_for_slot(slot);
   enum { S1CSR_ForceCurrent = 4, S1CSR_ForceVoltage = 0, };

   // Which relays to close depends on force mode.  See the generic PMU spec
   // for details.
   // When the force mode is ForceNone then the Pmu is used as a measure only.

   if (force_mode[thc_idx] == ForceVoltage) {
      // Set relays, switches & switch sequences for force voltage config.
      systemThctl::SetVoltageForceRelays(thc_slot, true);
      sdw[thc_idx].sdw_vhs_bhs = true;
      sdw[thc_idx].sdw_vhf_bhf = true;
      sdw[thc_idx].sdw_vls_bls = true;
      sdw[thc_idx].sdw_vlf_blf = true;
   }
   else if (force_mode[thc_idx] == ForceCurrent) {
      // Set relays & switches for force current config.  Don't close BLF_GND
      // or IHG_BHG; they are not needed for the most common use cases.
      systemThctl::SetCurrentForceRelays(thc_slot, true);
      sdw[thc_idx].sdw_ihf_bhf = true;
   }
   //In force "none" mode, both voltage and current sources are disconnected from the cal bus.
   else if (force_mode[thc_idx] == ForceNone) {
     // open relays, switches & switch sequences for force voltage config.
      systemThctl::SetVoltageForceRelays(thc_slot, false);
      sdw[thc_idx].sdw_vhs_bhs = false;
      sdw[thc_idx].sdw_vhf_bhf = false;
      sdw[thc_idx].sdw_vls_bls = false;
      sdw[thc_idx].sdw_vlf_blf = false; 

      // open force current, then set hdw force mode = "not force current."
      // We mustn't force current into an open circuit.
      writeReg_S1CSR( thc_slot, S1CSR_ForceVoltage);
      force_mode[thc_idx] = ForceNone;
      // open relays & switches for force current config.
      systemThctl::SetCurrentForceRelays(thc_slot, false);
      sdw[thc_idx].sdw_ihf_bhf = false;
   }

   // no "else if" here.  Vmeasure is independent of force mode.
   if (meas_mode[thc_idx] == MEASURE_VOLTAGE_MODE) {
      // Set relays & switches for measure voltage config.
      systemThctl::SetVoltageMeasureRelays(thc_slot, true);
      sdw[thc_idx].sdw_mhf_bhf = true;
      sdw[thc_idx].sdw_mlf_blf = true;
   }

	return(true);
}

// ************************************************************************

// To avoid hot switching, and / or forcing current into an open circuit, call
// gate_off() before calling open_relay_cal_bus().
bool thc_dcvpmu::open_relay_cal_bus(int slot, unsigned short channel)
{
   const unsigned int segment = 2;  // THC FPGA is in bus seg 2
   enum { S1CSR_ForceCurrent = 4, S1CSR_ForceVoltage = 0, };

	// verify that the channel number is within range of the instrument
	if (!valid_channel(channel, "DcvPmu::open_relay_cal_bus"))
		return(false);
   unsigned int thc_idx = get_thc_index_for_slot(slot);
   unsigned int thc_slot = get_thc_for_slot(slot);

   // Which relays to open depends on force mode.  See the generic PMU spec
   // for details.

   if (force_mode[thc_idx] == ForceVoltage) {
      // open relays, switches & switch sequences for force voltage config.
      systemThctl::SetVoltageForceRelays(thc_slot, false);
      sdw[thc_idx].sdw_vhs_bhs = false;
      sdw[thc_idx].sdw_vhf_bhf = false;
      sdw[thc_idx].sdw_vls_bls = false;
      sdw[thc_idx].sdw_vlf_blf = false;
   }
   else if (force_mode[thc_idx] == ForceCurrent) {
      // If force mode == force current, then set hdw force mode = "not force current."
      // We mustn't force current into an open circuit.
      writeReg_S1CSR( thc_slot, S1CSR_ForceVoltage);
      force_mode[thc_idx] = ForceNone;

      // open relays & switches for force current config.
      systemThctl::SetCurrentForceRelays(thc_slot, false);
      sdw[thc_idx].sdw_ihf_bhf = false;
   }
 //In force "none" mode, both voltage and current sources are disconnected from the cal bus.
   else if (force_mode[thc_idx] == ForceNone) {
     // open relays, switches & switch sequences for force voltage config.
      systemThctl::SetVoltageForceRelays(thc_slot, false);
      sdw[thc_idx].sdw_vhs_bhs = false;
      sdw[thc_idx].sdw_vhf_bhf = false;
      sdw[thc_idx].sdw_vls_bls = false;
      sdw[thc_idx].sdw_vlf_blf = false; 

      // open force current, then set hdw force mode = "not force current."
      // We mustn't force current into an open circuit.
      writeReg_S1CSR( thc_slot, S1CSR_ForceVoltage);
      force_mode[thc_idx] = ForceNone; // the default now is force none.
      // open relays & switches for force current config.
      systemThctl::SetCurrentForceRelays(thc_slot, false);
      sdw[thc_idx].sdw_ihf_bhf = false;
   }

   // no "else if" here.  Vmeasure is independent of force mode.
   if (meas_mode[thc_idx] == MEASURE_VOLTAGE_MODE) {
      // open relays & switches for measure voltage config.
      systemThctl::SetVoltageMeasureRelays(thc_slot, false);
      sdw[thc_idx].sdw_mhf_bhf = false;
      sdw[thc_idx].sdw_mlf_blf = false;
   }

	return(true);
}
// ************************************************************************
// close ForceL_Cal to ground.
bool thc_dcvpmu::close_local_ground_sense(int slot)
{
	unsigned int thc_slot = get_thc_for_slot(slot);
	unsigned int thc_idx = get_thc_index_for_slot(slot);
  
	// Connect Force Cal Lo to GND and return.
  systemThctl::SetRelay(thc_slot, "R_BLF_GND", true);
  sdw[thc_idx].sdw_blf_gnd = true;
  return(true);	
	
}

// ************************************************************************
//Open GS to Ground and also open Low side of CalBus to Ground.
bool thc_dcvpmu::open_local_ground_sense(int slot)
{
	unsigned int thc_slot = get_thc_for_slot(slot);
	unsigned int thc_idx = get_thc_index_for_slot(slot);
  
	systemThctl::SetRelay(thc_slot, "R_BLF_GND", false);
  sdw[thc_idx].sdw_blf_gnd = false;
  return(true);
}

// ************************************************************************
// Check all THC DC-related busy flags.
// Return true for busy / timeout condition, false for normal (not busy)
// condition.
bool thc_dcvpmu::check_thc_busy(int slot, std::string function)
{
     const unsigned int segment=2;
     bool busy = systemThctl::CheckStatus("THC::DC_BSY", slot, segment, false /*sim value*/);
     return busy;
}


// Here are structs, enums, and helper functions for dealing with current
// ranges.

struct RangeXlate
{
    double maxValue;
    THCTL_I_RANGES rangeEnum;
};

static RangeXlate rangeList [] = 
{   // THCTL current ranges
    0.000010, THCTL_I_RANGE_10_uA,
    0.000100, THCTL_I_RANGE_100_uA,
    0.001,    THCTL_I_RANGE_1_mA,
    0.010,    THCTL_I_RANGE_10_mA,
    0.100,    THCTL_I_RANGE_100_mA
};
const unsigned int RANGELIST_SIZE  = sizeof(rangeList) / sizeof(rangeList[0]);

// Convert the user-requested floating point current range to one of 5 actual
// THCTL hardware-supported current ranges.
THCTL_I_RANGES thc_dcvpmu::findIRangeEnum(int slot, const double irange)
{
   unsigned int i;
   THCTL_I_RANGES rangeEnum = THCTL_I_RANGE_10_uA;
   double range = fabs(irange);
   
   // Correct for floating-point quantization error:  round magnitude of
   // requested I range to next smaller representable value.   This idea came
   // from the OVI driver for X series.
   range -= (range * 0.000001);

   for (i = 1 ; i <= 4 ; i++) {
      if ((range <= rangeList[i].maxValue) &&
          (range > rangeList[i - 1].maxValue)) {
         rangeEnum = rangeList[i].rangeEnum;
      }
   }
   return rangeEnum;
}


bool thc_dcvpmu::gate_on(int slot, unsigned short channel)
{
   // 'using namespace' goes out of scope at the next closing curly brace,
   // which is the intent here:  different driver functions will be poking
   // into different bus segments.
   // See http://www.cprogramming.com/tutorial/namespaces.html
   const unsigned int segment = 2;  // THC FPGA is in bus seg 2
   unsigned int thc_idx = get_thc_index_for_slot(slot);
   unsigned int thc_slot = get_thc_for_slot(slot);
   enum { S1CSR_ForceCurrent = 4, S1CSR_ForceVoltage = 0, };

	// verify that the channel number is within range of the instrument
	if (!valid_channel(channel, "DcvPmu::gate_on"))
		return(false);
   // Check for illegal switch combinations.  This is checking the DCV PMU
   // program logic; the diag code cannot request illegal states explicitly.
   if ((sdw[thc_idx].pending_vforce) && (sdw[thc_idx].pending_iforce)) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "gate_on:  cannot force V and force I simultaneously.", NO_SITES, StringS(""), __FILE__, __LINE__);
      return(false);
   }

   // Relays / switches have been closed by now (that's the caller's
   // reponsibility).  If there has been a request to force current or force
   // voltage, then go through the logic to write the force value to the
   // appropriate DAC. If the user calls for ForceNone then don't do anything just save the mode.

   if (sdw[thc_idx].pending_force_mode == ForceVoltage) {

      // Determine output voltage polarity.
      int pending_polarity;
      if (sdw[thc_idx].pending_force_voltage < 0.0) {
         pending_polarity = -1;
      }
      else {
         pending_polarity =  1;
      }
      
      if ((pending_polarity != m_vsrc_polarity[thc_idx]) &&
         (fabs(sdw[thc_idx].pending_force_voltage) > fabs(m_force_voltage[thc_idx]))) {
         // If polarity has changed, and magnitude of the new Vforce is
         // greater than the old Vforce, set polarity first, then set the
         // DAC value.  This prevents excursions beyond the requested
         // voltage.
         // Example:  Previous Vforce = 3.0V, new Vforce = -4.0V.
         // Changing polarity will drive the output to -3.0V, then
         // programming the DAC will drive the output to -4.0V.
         systemThctl::SetVoltagePolarity(thc_slot, sdw[thc_idx].pending_force_voltage);
         m_vsrc_polarity[thc_idx] = pending_polarity;

         systemThctl::ForceVoltageDAC(thc_slot,
            (sdw[thc_idx].pending_force_voltage), sdw[thc_idx].pending_voltage_range);
         m_force_voltage[thc_idx] = sdw[thc_idx].pending_force_voltage;
         // m_voltage_range is set during the call to force().
      }
      else if ((pending_polarity != m_vsrc_polarity[thc_idx]) &&
         (fabs(sdw[thc_idx].pending_force_voltage) <= fabs(m_force_voltage[thc_idx]))) {
         // If polarity has changed, and magnitude of the new Vforce is
         // less than or equal to the old Vforce, change the DAC value
         // first, then change polarity.  Example:  Previous Vforce =
         // +5.0V, new Vforce = -2.0V.
         // Changing the DAC value will will drive the output to +2.0V, then
         // changing polarity will drive the output to -2.0V.
         systemThctl::ForceVoltageDAC(thc_slot,
            (sdw[thc_idx].pending_force_voltage), sdw[thc_idx].pending_voltage_range);
         m_force_voltage[thc_idx] = sdw[thc_idx].pending_force_voltage;
         // m_voltage_range is set during the call to force().

         systemThctl::SetVoltagePolarity(thc_slot, sdw[thc_idx].pending_force_voltage);
         m_vsrc_polarity[thc_idx] = pending_polarity;
      }
      else  {
         // no polarity change, just program the DAC voltage.
         systemThctl::ForceVoltageDAC(thc_slot,
            (sdw[thc_idx].pending_force_voltage), sdw[thc_idx].pending_voltage_range);
         m_force_voltage[thc_idx] = sdw[thc_idx].pending_force_voltage;
         // m_voltage_range is set during the call to force().
      }

      // Set the Hardware state to match the pending state.
      // For ForceVoltage, this step is superfluous.  They should already
      // match by the time force() has completed.
      force_mode[thc_idx] = ForceVoltage;
   }
   else if (sdw[thc_idx].pending_force_mode == ForceCurrent) {
      // If either range or polarity has changed, this requires a complete
      // re-do of all the Force Current setups, which is done in ::force().

      // Now that ISRC is connected to the cal bus, put the hardware into
      // Force Current mode.
       writeReg_S1CSR( thc_slot, S1CSR_ForceCurrent);
      // Set the Hardware state variable to match the pending state.
      force_mode[thc_idx] = ForceCurrent;

      // Write the requested current value into the DAC.
      systemThctl::ForceCurrentDAC(thc_slot, (sdw[thc_idx].pending_force_current),
         rangeList[sdw[thc_idx].pending_current_range].maxValue);

   }
   else if (sdw[thc_idx].pending_force_mode == ForceNone) { 
     // do nothing here just save the mode. It means that the Pmu is used in a measure only mode.
     force_mode[thc_idx] = ForceNone;
   }
   else {
      cout << "DcvPmu::gate_on:  illegal force mode value " << sdw[thc_idx].pending_force_mode << endl;
      return(false);
   }

   // Nothing to do here for measure voltage.
   m_gate_state[thc_idx] = gateOn;

	return(true);
}

// ************************************************************************

bool thc_dcvpmu::gate_off(int slot, unsigned short channel)
{
   unsigned int thc_idx = get_thc_index_for_slot(slot);
   unsigned int thc_slot = get_thc_for_slot(slot);

	// verify that the channel number is within range of the instrument
	if (!valid_channel(channel, "DcvPmu::gate_off"))
		return(false);

   // gate_off() is somewhat simpler than gate_on(), but the basic idea is to
   // force zero volts (or near-zero current) onto the cal bus.  There is no
   // single "gate" point on the THCTL, and opening the relays is the job of
   // open_relay_cal_bus().  gate_off() will set the Force DAC to zero, while
   // maintaining the current mode and switch configurations.  This
   // implementation does rely on the shadow memory reflecting the correct and
   // current hardware state.

   if (force_mode[thc_idx] == ForceVoltage) {
      systemThctl::ForceVoltageDAC(thc_slot,
         0.0, m_voltage_range[thc_idx]);
   }
   else if (force_mode[thc_idx] == ForceCurrent) {
      double iRange = rangeList[m_current_range[thc_idx]].maxValue;
      systemThctl::ForceCurrentDAC(thc_slot, 0.001 * iRange, iRange);
   }
   else if (force_mode[thc_idx] != ForceNone) {
      cout << "DcvPmu::gate_off:  illegal force mode value " << force_mode[thc_idx] << endl;
      return(false);
   }

   // Nothing to do here for measure voltage.

   m_gate_state[thc_idx] = gateOff;
   // Poll until related circuits are not busy.
   bool timeout = check_thc_busy(thc_slot, "gate_off");
   if (timeout) {
      return(false);
   }

	return(true);
}
	
// ************************************************************************


// thc_dcvpmu::force()
// Force voltage or current, according to 'mode'.
//
// When forcing voltage, 'vrange' may be any value from -16.0 to +16.0.  Since
// there are two overlapping hardware ranges (-16 to +6 and -6 to +16), when
// there is ambiguity, the software chooses the voltage range based on the
// 'voltage' value:  if v >= 0, then the use the -6 to +16V range, otherwise
// use the -16 to +6V range.  
// 
// When forcing current, there is no overlap in ranges.  There are 5 hardware
// current ranges, and the hardware range is selected as the smallest range
// that is >= 'irange'.

bool thc_dcvpmu::force(int slot, unsigned short channel,
   double voltage, double vrange, double current, double irange, ForceMode mode)
{
	// The intent of this method is to set up the pmu to force either a 
	// current or a voltage.

   const unsigned int segment = 2;  // THC FPGA is in bus seg 2
   unsigned int thc_idx = get_thc_index_for_slot(slot);
   unsigned int thc_slot = get_thc_for_slot(slot);

   enum { S1CSR_ForceCurrent = 4, S1CSR_ForceVoltage = 0, };

	// Let's first verify the input parameters.

	// verify that the channel number is within range of the instrument
	if (!valid_channel(channel, "DcvPmu::force()"))
		return(false);

   // If force mode is changing, cal bus relays must be open.  Check shadow
   // memory for both VHF to cal bus and IHF to cal bus relays.  If either is
   // closed that indicates the cal bus is still connected to VSRC or ISRC.
   if (mode != force_mode[thc_idx]) {
      if ((sdw[thc_idx].sdw_vhf_bhf == true) ||
          (sdw[thc_idx].sdw_ihf_bhf == true)) {
         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Attempt to change force mode while connected to cal bus.", NO_SITES, StringS(""), __FILE__, __LINE__);
         return(false);
      }
   }

   if (mode == ForceVoltage) {
      // THCTL-specific voltage validation:
      // Verify values for voltage and voltage range.
      // There are two overlapping hardware voltage ranges:
      //     -6 to +16V, and -16 to +6V

      if ((vrange > 16.0) || (vrange < -16.0))
      {
         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid requested voltage range of ", NO_SITES, FloatS(vrange), __FILE__, __LINE__);
         return(false);
      }
      if ((vrange >= -6.0) && (voltage < -6.0)) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Requested voltage out of range -6 to +16V", NO_SITES, StringS(""), __FILE__, __LINE__);
            return(false);
      }
      if ((vrange <=  6.0) && (voltage >  6.0)) {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Requested voltage out of range -16 to +6V", NO_SITES, StringS(""), __FILE__, __LINE__);
            return(false);
      }

      // Remember user's range selection as either +16, or -16V, since that's
      // what the Unison system_phx driver is expecting.  The user can choose
      // any range value from -16 to +16, which will be converted to -16.0 or
      // +16.0 before calling the system driver.  The generic PMU for thctl
      // also remembers the range selection from previous calls to ::force(),
      // to avoid unnecessary range switching in the overlap area.
      if (vrange >= 0) {
         vrange =  16.0;
      }
      else {
         vrange = -16.0;
      }

   }
   else if (mode == ForceCurrent) {   // ForceCurrent
     // thctl does not support force 0 current
     if (current==0.0)
       return false;
      // THCTL-specific current validation.  First validate range, then
      // current value.  There are 5 hardware current ranges.  They are
      // symmetric, and non-overlapping.
      bool validRange = false;
      unsigned r = 0;
      for (r = 0; r < RANGELIST_SIZE; r++) {
         // Iterate to find the lowest hardware current range matching the
         // user's requested current range.
         if ((fabs(irange)) <= (rangeList[r].maxValue)) {
            validRange = true;
            break;
         }
      }
      if (! validRange) {
         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Requested current range is not valid", NO_SITES, FloatS(irange), __FILE__, __LINE__);
         return(false);
      }

      if (fabs(current) > rangeList[r].maxValue) {
         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Requested current is out of range", NO_SITES, FloatS(current), __FILE__, __LINE__);
         return(false);
      }
   }
   else if (mode != ForceNone) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "illegal force mode value", NO_SITES, StringS(""), __FILE__, __LINE__);
      return(false);
   }

	// If we've made it this far, than all of the input parameters are valid.


   // Set the appropriate 'pending' flags here, and set the hardware
   // configuration(s), but do not close cal bus relays.  The caller is
   // responsible for calling force(), then close_relay_cal_bus(), then
   // gate_on().
	if (mode == ForceVoltage)
	{
      // Determine output voltage polarity.  This also handles the special
      // case of forcing "negative zero," where the DAC is programmed to zero,
      // and polarity is negative.
      /*int pending_polarity;
      if (voltage < 0.0) {
         pending_polarity = -1;
      }
      else {
         pending_polarity =  1;
      }*/
      
      // If previous force mode is not force voltage, or there has been a
      // range change, start by setting the DAC to 0V.
      if ((force_mode[thc_idx] != ForceVoltage) || (vrange != m_voltage_range[thc_idx])) {
         // Set DAC to 0V.
         systemThctl::ForceVoltageDAC(thc_slot, 0.0, m_voltage_range[thc_idx]);

         // Set force mode = "not force current."
         systemThctl::SetVoltageForceConfig(thc_slot, 0.0, vrange);

         // Having two force mode variables here seems redundant, but when
         // forcing current, they can be in different states!
         force_mode[thc_idx] = ForceVoltage;
         sdw[thc_idx].pending_force_mode = ForceVoltage;

         // Set VSRC internal switch and range configuration here.
         // VSRC polarity will be set when gate_on() is called.
         // 0 == -10 to +20V compliance, -6 to +16V range
         // 1 == -10 to +10V compliance, -6 to +6V range (not used)
         // 2 == -20 to +10V compliance, -16 to +6V range
         // 3 == illegal
         systemThctl::SetVoltageRange(thc_slot, vrange);
         m_voltage_range[thc_idx] = vrange;

         // Poll until DAC and related circuits are not busy.
         bool timeout = check_thc_busy(thc_slot, "force:vforce:TH_DC_S0CSR");
         if (timeout) {
            return(false);
         }
      }  // if force_mode

      sdw[thc_idx].pending_voltage_range = vrange;
      sdw[thc_idx].pending_force_voltage = voltage;
      if (m_gate_state[thc_idx] == gateOn) {
          // if gate is already on (from a previous call to gate_on), then
          // call gate_on here, to force the new DAC value to be written.
          gate_on(slot, channel);
      }

	}
	else if (mode == ForceCurrent)
	{
      // THCTL has 5 hardware current ranges.  Convert caller's floating point
      // current to a discrete range.
      THCTL_I_RANGES Irange = findIRangeEnum(thc_slot, irange);

      // Determine output current polarity.
      int current_polarity;
      int voltage_polarity;
      if (current < 0.0) {
         current_polarity = 1;
         voltage_polarity = 0;
      }
      else {
         current_polarity = 0;
         voltage_polarity = 1;
      }

      // If previous force mode is not force current, or there has been a
      // range change, or a polarity change, start by setting the DAC to zero
      // current.  Actually, set it to the lowest stable current value.
      if ((force_mode[thc_idx] != ForceCurrent) ||
         (Irange != m_current_range[thc_idx])
          || (voltage_polarity != m_vsrc_polarity[thc_idx])
          )
         {
         // Set DAC to zero (actually, 0.1% FS)
         systemThctl::ForceCurrentDAC(thc_slot, 0.001 * irange, irange);

         // Set force mode = "not force current."  Current must not be forced
         // when changing relay / switch states.  We will set the mode back to
         // "force current" later, during gate_on().
         writeReg_S1CSR( thc_slot, S1CSR_ForceVoltage);

         // The two mode var's here indicate that the hardware is temporarily
         // in ForceVoltage mode ("not forcing current"), but the shadow mem
         // is set to ForceCurrent, so gate_on() will know what to do.
         force_mode[thc_idx] = ForceVoltage;
         sdw[thc_idx].pending_force_mode = ForceCurrent;
         unsigned int  configData =0;
#if 1
         if (current_polarity != (! m_vsrc_polarity[thc_idx]))
#endif
         {
            // Set VSRC internal range configuration.  The VSRC DAC drives the
            // Iforce circuits.  VSRC polarity must be opposite of the current
            // polarity.
            configData =  (current_polarity == 0 ? 2 : 0);
            writeReg_S0CSR( thc_slot, configData);
            // Poll until DAC and related circuits are not busy.
            bool timeout = check_thc_busy(thc_slot, "force:iforce:TH_DC_S0CSR");
            if (timeout) {
               return(false);
            }
            // Program DAC to 0.  Iforce = 0 is normally, not allowed, but
            // is needed here to minimize saturation during the next step,
            // since execution time is fast.
            systemThctl::ForceCurrentDAC(thc_slot, 0.0, irange);

            // Set the voltage source polarity
            writeReg_VSRC( thc_slot, voltage_polarity);

            m_vsrc_polarity[thc_idx] = voltage_polarity;

            // Set current source power supply polarity.
            configData =  (current_polarity == 0 ? 0 : 4);
            writeReg_S2CSR( thc_slot, configData);
            // Poll until DAC and related circuits are not busy.
            timeout = check_thc_busy(thc_slot, "force:iforce:TH_DC_S2CSR");
            if (timeout) {
               return(false);
            }

            // Program DAC again to a stable Iforce value, 0.1% of range.
            // It will stay here until gate_on() is called.
            systemThctl::ForceCurrentDAC(thc_slot, 0.001 * irange, irange);
         }   // if (current_polarity != (! m_vsrc_polarity[thc_idx]))

         if (Irange != m_current_range[thc_idx])
         {
            // Set ISRC internal range configuration.
            // 0: 10uA Range (default Power-up State)
            // 1: 100uA Range
            // 2: 1mA Range
            // 3:  10mA Range
            // 4:  100mA Range
            // 5-7:  illegal value
            writeReg_S3CSR( thc_slot, (Irange & 0x7));

            // Poll until DAC and related circuits are not busy.
            bool timeout = check_thc_busy(thc_slot, "force:iforce:TH_DC_S3CSR");
            if (timeout) {
               return(false);
            }
            m_current_range[thc_idx] = Irange;
            sdw[thc_idx].pending_current_range = Irange;
         }  // if irange
      }  // if (force_mode || current_polarity || irange)


      // Wait for relays / switches to settle.  Settling times are specified
      // in section 4 of Generic PMU for THCTL implementation doc:
      // http://pdeng.ltxc.com/projects/Phoenix/Phase_3_-_Design./
      //    Engineering/DCV/DCV_Generic_PMU_API_Specification.doc
      DelayManager->QueueSystemDelay(500.0E-6);
      DelayManager->WaitForSystem();

      force_mode[thc_idx] = ForceCurrent;
      sdw[thc_idx].pending_force_current = current;
      sdw[thc_idx].pending_current_range = Irange;
      if (m_gate_state[thc_idx] == gateOn) {
          // if gate is already on (from a previous call to gate_on), then
          // call gate_on here, to force the new DAC value to be written.
          gate_on(slot, channel);
      }

	}  // if (mode == ForceCurrent)
   else if (mode == ForceNone){
     // do nothing here just save the mode. It means that the Pmu is used in a measure only mode.
     sdw[thc_idx].pending_force_mode = ForceNone;
     force_mode[thc_idx] = ForceNone;
   }
   else {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "illegal force mode value", NO_SITES, StringS(""), __FILE__, __LINE__);
      return(false);
   }

	//cout << "Force Voltage Range = " << convert_range_enum_to_string(Vrange) << endl;
	//cout << "Force Current Range = " << convert_range_enum_to_string(Irange) << endl;

	return(true);
}

// ************************************************************************

bool thc_dcvpmu::set_measure_mode_voltage(int slot, unsigned short channel, double vrange)
{
	// verify that the channel number is within range of the instrument
	if (!valid_channel(channel, "DcvPmu::set_measure_mode_voltage()"))
		return(false);

   unsigned int thc_idx = get_thc_index_for_slot(slot);

	meas_mode[thc_idx] = MEASURE_VOLTAGE_MODE;

   return(true);
}

// ************************************************************************

bool thc_dcvpmu::set_measure_mode_current(int slot, unsigned short channel, double irange)
{
   UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "THC does not support current measure mode.", NO_SITES, StringS(""), __FILE__, __LINE__);
   return(false);
}

// ************************************************************************

bool thc_dcvpmu::measure(int slot, unsigned short channel, double *result)
{

   unsigned int thc_slot = get_thc_for_slot(slot);

   // TODO:  This implementation does not use cal values.  That neeeds to be
	// verify that the channel number is within range of the instrument

	if (!valid_channel(channel, "DcvPmu::measure()"))
		return(false);
	if (result == 0) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "thc_dcvpmu::measure:  Pointer to return value = 0", NO_SITES, StringS(""), __FILE__, __LINE__);
		return(false);
   }

   // Pre-requisite:  voltage measure switches / relays must be closed by a
   // previous call to set_measure_mode_voltage() and gate_on().
   FloatS VmeasS = systemThctl::MeasureVoltage(thc_slot);
   // Cast FloatS to double.
   *result = VmeasS;

	return(true);
}

// ************************************************************************

bool thc_dcvpmu::measure_average(int slot, unsigned short channel, int num_samples, double sample_period, double *average, double *stdev)
{
   const unsigned int MAX_SAMPLES = 600;

	// verify that the channel number is within range of the instrument
	if (!valid_channel(channel, "DcvPmu::measure_average()"))
		return(false);
	if (average == 0) {
      // stdev may be a null pointer, but average must not be.
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "thc_dcvpmu::measure_average:  Pointer to return value = 0", NO_SITES, StringS(""), __FILE__, __LINE__);
		return(false);
   }
	if (num_samples > MAX_SAMPLES) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "thc_dcvpmu::measure_average:  Sample count exceeds hardware limit", NO_SITES, IntS(MAX_SAMPLES), __FILE__, __LINE__);
		return(false);
   }
	if (num_samples < 1) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "thc_dcvpmu::measure_average:  Sample count must be >= 1", NO_SITES, IntS(MAX_SAMPLES), __FILE__, __LINE__);
		return(false);
   }

   // This implementation uses software (CPU) averaging.
   // TODO:  Use CPIn data sequencer to collect real-time samples.
   double vmeas;
   double sum    = 0.0;
   double sum_sq = 0.0;
   bool status = true;
   for (unsigned int i=0; i<num_samples; i++) {
      status &= measure(slot, channel, &vmeas);
      sum    += vmeas;
      sum_sq += (vmeas*vmeas);
   }
   if (status == false) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "thc_dcvpmu::measure_average:  measurement failed", NO_SITES, StringS(""), __FILE__, __LINE__);
      return(false);
   }

   *average = sum / num_samples;
   if (stdev) {
      *stdev = sqrt( (sum_sq / num_samples) - (*average)*(*average) );
   }

	return(true);
}

namespace {
  // Max samples available for THCTL / CPI data sequencer.
  const unsigned int MAX_SAMPLES = 600;
}

// SPR 134102:  new method to support multiple sampling with the data sequencer.
// Return value:  true  = success
//                false = data sequencer not available, or too many samples
// slot        :  instrument slot (or PMU slot)
// channel     :  PMU channel (always 1 for THCTL)
// instance    :  specifies which measure setup, when doing multiple measurements
//                (not used at this time).
// num_samples :  how many samples to take (limited to MAX_SAMPLES for THCTL / CPId)
// sample_period : sampling period (min period = 500 nsec for THCTL / CPId)
// must_use_hw   : cause measure_setup to return false if hardware-assisted
//                 real-time sampling is not available.
bool thc_dcvpmu::measure_setup(int slot, unsigned short channel, int instance,
               int num_samples, double sample_period, bool must_use_hw)
{

    // Parameter validation.
    if (!valid_channel(channel, "DcvPmu::measure_setup()")) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "thc_dcvpmu::measure_setup:  Invalid channel specified.", NO_SITES, StringS(""), __FILE__, __LINE__);
        return false;
    }
    if ((num_samples > MAX_SAMPLES) || (num_samples < 2)) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "thc_dcvpmu::measure_setup:  Invalid number of samples; max = 600  ", NO_SITES, IntS(num_samples), __FILE__, __LINE__);
        return false;
    }
    if ((sample_period < 500E-9)) {
        // Actual min period is greater than 500 nsec, because it takes
        // several sequencer u-instructions to capture one sample.
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "thc_dcvpmu::measure_setup:  sample_period must be <= 500E-9  ", NO_SITES, FloatS(sample_period), __FILE__, __LINE__);
        return false;
    }

    // Setup, and begin making measurements
    // Pre-requisite:  voltage measure switches / relays must be closed by
    // a previous call to set_measure_mode_voltage() and gate_on().
    unsigned int thc_slot = get_thc_for_slot(slot);
    systemThctl::MeasureSetup(thc_slot, instance,
            num_samples, sample_period, must_use_hw);

    return true;
}

// SPR 134102:  new method to support multiple sampling with the data sequencer.
// The result vector will be cleared before it is stuffed with data.
// Return value:  true  = success
//                false = other failure
// For further comments, see measure_setup().
bool thc_dcvpmu::read_measured(int slot, unsigned short channel, int instance,
               int num_samples, std::vector<double> &result)
{
    FloatS1D  svResult(num_samples);
    FloatS1D  simValue(num_samples, 0.0);

    // Parameter validation.
    if (!valid_channel(channel, "DcvPmu::read_measured()")) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "thc_dcvpmu::read_measured:  Invalid channel specified.", NO_SITES, StringS(""), __FILE__, __LINE__);
        return false;
    }
    if ((num_samples > MAX_SAMPLES) || (num_samples < 2)) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "thc_dcvpmu::read_measured:  Invalid number of samples; max = 600  ", NO_SITES, IntS(num_samples), __FILE__, __LINE__);
        return false;
    }

    // Setup, and begin making measurements
    unsigned int thc_slot = get_thc_for_slot(slot);
    systemThctl::ReadMeasured(thc_slot, instance,
            num_samples, svResult, simValue);
    // Iterate through the structured var result, and copy it into the vector
    // expected by the caller.
    result.clear();
    unsigned int max_loops = (num_samples <= svResult.GetSize()) ? num_samples
        : svResult.GetSize();
    for (unsigned int i=0; i<max_loops; i++) {
      result.push_back(svResult[i]);
    }

    return true;
}

// ************************************************************************

bool thc_dcvpmu::valid_channel(unsigned short channel, const char *calling_func)
{
	// The intent of this method is to verify that the channel number
	// is valid.  For THCTL, there is only one channel.

	if ((channel < first_channel) || (channel > last_channel))
	{
		if (calling_func != NULL)
		{
         UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "thc_dcvpmu:  invalid channel number", NO_SITES, StringS(calling_func), __FILE__, __LINE__);
		}
		return(false);
	}
	else
		return(true);
}

// ************************************************************************

bool thc_dcvpmu::is_pmu_calibrated(int slot)
{
   unsigned int thc_slot = get_thc_for_slot(slot);
   bool calibrated = systemThctl::IsCalibrated(thc_slot);
   
   if ( ! calibrated)
     cout << "thc_dcvpmu: Thctl slot " << thc_slot << " is not calibrated. Please run Thctl Cal " << endl;

   return calibrated;
}
