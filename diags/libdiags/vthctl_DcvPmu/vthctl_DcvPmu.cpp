////////////////////////////////////////////////////////////////////////////////
// File:        vthctl_DcvPmu.cpp
//
// Detailed comments on DcvPmu functions appear in the base class
// (DcvPmu.cpp).  The comments in this file are mainly limited to pointing out
// implementation details, and differences from the generic behavior.
//
////////////////////////////////////////////////////////////////////////////////

#include "vthctl_DcvPmu.h"                            // Class definition must be the first #include
#include "XDB/Phoenix/derived/registers/THCTL.h"	 // THCTL register definitions
#include "libdiags/phx_DcvUtil/phx_thctl.h"

#include <iostream>
#include <string.h>
#include <fstream>
#include <math.h>
#include <vector>

using namespace std;
using namespace UTL;

namespace{

  unsigned int _segment=2;


}

// In VTAP, The Pmu is always in slot 31 or 63 which has the Reference Card. 
// For slot number assignments, see
// http://appswiki.ltx.com/twiki/bin/view/Drivers/PhoenixSlotNumbering
unsigned int vthctl_dcvpmu::get_thc_index_for_slot(int slot)
{
  if ((slot == 208) || (slot <= 31))
      return 0;
  else if ( ((32 <= slot) && (slot <= 63)) || (slot == 210) )
      return 1;

   if (slot > 63) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "vthctl_dcvpmu::get_thc_index_for_slot:  illegal slot number.", NO_SITES, IntS(slot), __FILE__, __LINE__);
      return 0;
   }

   return 0;
}

// In VTAP, The Pmu is always in slot 31 or 63.
// Convert a slot number to the first THC slot number which has the Reference Card.
unsigned int vthctl_dcvpmu::get_thc_for_slot(int slot)
{
  if ((slot == 208) || (slot <= 31))
      return 31;
  else if ( ((32 <= slot) && (slot <= 63)) || (slot == 210) )
      return 63;

   if (slot > 63) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "vthctl_dcvpmu::get_thc_for_slot:  illegal slot number.", NO_SITES, IntS(slot), __FILE__, __LINE__);
      return 0;
   }
   return 31;
}

// ************************************************************************

//busNum: is the Analog bus line we are trying to connect the HIGH to. valid bus number 1-4
// We need a way to connect BHS_BHF which connects High sense to High Force. For this I am 
// introducing a bus number 0x10000. If bus number is 0x10000 then the codes will only close BHS_BHF
// and exit.
bool vthctl_dcvpmu::close_relay_analog_bus_hi(int slot, unsigned short channel, int busNum)
{

   using namespace LTXC::THCTL::SEG2::THC;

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
	

        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "vthctl_dcvpmu:close_relay_analog_bus  invalid Bus Number parameter", NO_SITES, StringS("Analog bus is not supported in Vtap"), __FILE__, __LINE__);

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
bool vthctl_dcvpmu::close_relay_analog_bus_lo(int slot, unsigned short channel, int busNum)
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
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "vthctl_dcvpmu:close_relay_analog_bus  invalid Bus Number parameter", NO_SITES, StringS("Analog bus is not supported in Vtap"), __FILE__, __LINE__);
		return(false);
	}
	
	// TODO: SYS.Connect is the preferred way to close the analog bus relays,
	// but it's not implemented yet.  Using SYS.Connect helps ensure that the
	// cached state in the driver is always in sync with the hardware.
	
	if (busNum==1){
    std::cout <<"\n &&&&&&& Can't close R_BHF_BAB1" <<std::endl;

    ///	systemThctl::SetRelay(thc_slot, "R_BLF_BAB1", true); // Low Force Bus1
      ///sdw[thc_idx].sdw_blf_bab1 = true;
	}
	else if (busNum==2){
    std::cout <<"\n &&&&&&& Can't close R_BHF_BAB2" <<std::endl;
    ///	systemThctl::SetRelay(thc_slot, "R_BLS_BAB2", true);// Low Sense Bus2
      ///	sdw[thc_idx].sdw_bls_bab2 = true;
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
bool vthctl_dcvpmu::open_relay_analog_bus_hi(int slot, unsigned short channel, int busNum){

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
	return(true);
}

//busNum: is the Analog bus line we are trying to disconnect the LOW  to. valid bus number 1 or 2
// We need a way to disConnect BLS_BLF which connects Low sense to Low Force. For this I am 
// introducing a bus number 0x10000. If bus number is 0x10000 then the codes will only Open BLS_BLF
// and exit.
// We also need a way to disconnect ForceLow and Sense Low from GND. Therefore the following codes are introduced:
// if busNum is 0x20000 then Force Low will be disconnected from GND(BLF_GND). If busNum is 0x40000 then disconnect 
// Sense Low from GND(BLS_GND).
bool vthctl_dcvpmu::open_relay_analog_bus_lo(int slot, unsigned short channel, int busNum){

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

	return(true);
}

using namespace LTXC::THCTL::SEG2::THC;

void  vthctl_dcvpmu::writeReg_S0CSR( unsigned  int slot, unsigned int data){

  unsigned int configData =  (data << TH_DC_S0CSR_CFGREQ_OFFSET) | TH_DC_S0CSR_CFGREQ_WE;
  systemThctl::WriteRegister(TH_DC_S0CSR, slot, _segment, configData);

}
void  vthctl_dcvpmu::writeReg_S1CSR( unsigned  int slot, unsigned int data){

  unsigned int configData =  (data << TH_DC_S1CSR_CFGREQ_OFFSET) | TH_DC_S1CSR_CFGREQ_WE;
  systemThctl::WriteRegister(TH_DC_S1CSR, slot, _segment, configData);

}

void  vthctl_dcvpmu::writeReg_S2CSR( unsigned  int slot, unsigned int data){

  unsigned int configData =  (data << TH_DC_S2CSR_CFGREQ_OFFSET) | TH_DC_S2CSR_CFGREQ_WE;
  systemThctl::WriteRegister(TH_DC_S2CSR, slot, _segment, configData);

}
void  vthctl_dcvpmu::writeReg_S3CSR( unsigned  int slot, unsigned int data){

  unsigned int configData =  (data << TH_DC_S3CSR_CFGREQ_OFFSET) | TH_DC_S3CSR_CFGREQ_WE;
  systemThctl::WriteRegister(TH_DC_S3CSR, slot, _segment, configData);

}
void  vthctl_dcvpmu::writeReg_VSRC( unsigned  int slot, unsigned int data){

  unsigned int configData =  (data << TH_DC_VSRC_S_VPOLARITY_OFFSET) | TH_DC_VSRC_S_VPOLARITY_WE;
  systemThctl::WriteRegister(TH_DC_VSRC, slot, _segment, configData);

}
