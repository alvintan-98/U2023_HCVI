////////////////////////////////////////////////////////////////////////////////
// File:        phx_DcvMeter.cpp
//
// Detailed comments on DcvMeter functions appear in the base class
// (DcvMeter.cpp).  The comments in this file are mainly limited to pointing
// out implementation details, and differences from the generic behavior.
//
////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <string.h>
#include <fstream>


//#include "CSCHP34401AMeter.h"         // for CSCHP34401AMeter
#include "hpmeter/CSCHP34401AMeter.h"         // for CSCHP34401AMeter
#include "libdiags/phx_DcvUtil/phx_thctl.h"
#include "core/testerbus/manager/TesterBusIf.h"

using namespace std;
using namespace LTXC;
using namespace UTL;

#include "phx_DcvMeter.h"

// Convert backplane slot number , as specified by the client, to cage number
// (0 or 1).  Clients request generic PMU resources by slot and channel, but
// the class internal shadow memory is indexed by crate (cage) number.
// For slot number assignments, see
// http://appswiki.ltx.com/twiki/bin/view/Drivers/PhoenixSlotNumbering
unsigned int phx_DcvMeter::get_cage_for_slot(int slot)
{
   if (slot > 63) {
      cout << "DcvMeter::get_cage_for_slot:  illegal slot number." << endl;
      return 0;
   }
   unsigned int crate = slot / 32;
   slot = slot % 32;

   return crate;
}

// Convert a thctl number (as returned by get_cage_for_slot) to the correct
// thctl slot number, as expected by the Unison system drivers.  For instance,
// cage 0 has thctl in slot 30, cage 1 has thctl in slot 30, cage 1, and there
// is no cage 2 in a valid SIMA configuration!!
unsigned int phx_DcvMeter::get_thctl_slot_for_cage(int thctl)
{
   unsigned int slot = 0;

   if (Core::TesterBusIf().getSystemTypeName() == "VTAP")
     {
        switch (thctl){
          case 0:
             slot = 31; break;
          case 1:
             slot = 63; break;
          default:
            return 31;
        }
     }

   switch (thctl) {
   case 0:
       slot = 30; break;
   case 1:
       slot = 62; break;
   default:
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "phx_DcvMeter::ConnectDVMVoltage:  illegal slot number.", NO_SITES, IntS(slot), __FILE__, __LINE__);
      return slot;
   };


   return slot;
}

// ************************************************************************
phx_DcvMeter::phx_DcvMeter()
{

}
// ************************************************************************

phx_DcvMeter::~phx_DcvMeter()
{
	// There's nothing to do here.
}

// ************************************************************************

// ************************************************************************
// ************************************************************************
// ************************************************************************
// ************************************************************************
// ************************************************************************
// ************************************************************************
// ************************************************************************
// ************************************************************************

// Functions ConnectDVMCurrent() and ConnectDVMVoltage() connect the external
// meter to the backplane cal bus.  The function names were chosen for
// compatibility with legacy X series functions.
//
//     slot:      any legal slot # in the current cage selects the DMM to
//                backplane relays for that cage.
//     viaRelay:  if true, connect using relays, else using photomos switch. 
//
// The relay connect option is used when low resistance is required.  The
// switch option is used when low offset voltage is required.  Both require
// some settling time, see section 4 of the generic PMU implementation spec
// for THCTL for details.
//
// There are also 2 switches available for "crossing" force and sense wires.
// The generic meter does not support those connections.  Use Unison System
// driver calls for that.
//
// The caller must allow for proper settling delay.

bool phx_DcvMeter::ConnectDVMCurrent(int slot)
{
   // The caller is allowed to specify any slot number between 1 and 32 to
   // indicate the DVM is to be connected to the first cage.  Any slot number
   // from 33 to 64 indicates the second cage, etc.  This code will convert
   // the caller's slot number to a THCTL slot number.
   unsigned int thctl = get_cage_for_slot(slot);
   slot = get_thctl_slot_for_cage(thctl);

   // TODO:  We should also set the meter to the proper current range.  That
   // requires adding a new argument, so the caller can specify the expected
   // current.  Auto-ranging current measurements poses a risk to the meter
   // inputs.

   // Connect all relays at the same time.  As far as I know, order of
   // relay closure is not important.
   // Sense lines are provided with photomos switches only (no current
   // flows, so resistance is not an issue).
   systemThctl::SetRelay(slot, "R_BLF_DLF", true);     // low force
   systemThctl::SetRelay(slot, "R_BHF_DHI", true);     // high current
   systemThctl::SetRelay(slot, "R_BHG_DHG", true);     // high guard

	return(true);
}

// This connection is appropriate for DMM voltage measurements.
// viaRelay:  Most applications will connect the meter to the cal bus using
//            electromechanical relays (viaRelay = true).  If offset voltage
//            is an issue, then opto-FETs can be used to connect the force
//            wires (viaRelay = false).
bool phx_DcvMeter::ConnectDVMVoltage(int slot, bool viaRelay)
{
   // The caller is allowed to specify any slot number between 1 and 32 to
   // indicate the DVM is to be connected to the first cage.  Any slot number
   // from 33 to 64 indicates the second cage, etc.  This code will convert
   // the caller's slot number to a THCTL slot number.
   unsigned int thctl = get_cage_for_slot(slot);
   slot = get_thctl_slot_for_cage(thctl);

   if (viaRelay) {
      // Connect all relays at the same time.  As far as I know, order of
      // relay closure is not important.
      // Sense lines are provided with photomos switches only (no current
      // flows, so resistance is not an issue).
      systemThctl::SetRelay(slot, "R_BHF_DHF", true);     // high force
      systemThctl::SetRelay(slot, "R_BLF_DLF", true);     // low force
   }
   else {
      // Connect using the photomos switches for the force wires.
      systemThctl::SetRelay(slot, "O_BHF_DHF_N", true);
      systemThctl::SetRelay(slot, "O_BLF_DLF_N", true);
   }

	return(true);
}

bool phx_DcvMeter::ConnectDVMVoltage(int slot)
{
   // Wrapper function that calls the "real" ConnectDVMVoltage, with viaRelay
   // == true:  in other words, the default behavior is to connect the DVM
   // using relays, not opto-FETs.
   return( ConnectDVMVoltage(slot, true) );
}

// This connection is appropriate for 2-wire or 4-wire resistance
// measurements.
// fourwire:  true  = make a 4-wire ohmmeter connection.
//            false = make a 2-wire ohmmeter connection.
bool phx_DcvMeter::ConnectDVMResistance(int slot, bool fourWire)
{
   // The caller is allowed to specify any slot number between 1 and 32 to
   // indicate the DVM is to be connected to the first cage.  Any slot number
   // from 33 to 64 indicates the second cage, etc.  This code will convert
   // the caller's slot number to a THCTL slot number.
   unsigned int thctl = get_cage_for_slot(slot);
   slot = get_thctl_slot_for_cage(thctl);

   // Connect all relays at the same time.  As far as I know, order of
   // relay closure is not important.
   systemThctl::SetRelay(slot, "R_BHF_DHF", true);     // high force
   systemThctl::SetRelay(slot, "R_BLF_DLF", true);     // low force
   if (fourWire) {
      systemThctl::SetRelay(slot, "O_BHS_DHS_N", true);   // high sense
      systemThctl::SetRelay(slot, "O_BLS_DLS_N", true);   // low sense
   }

	return(true);
}

// Disconnect the external DMM from the backplane cal bus.
//     slot:      any legal slot # in the current cage selects the DMM to
//                backplane relays for that cage.
//
// No 'viaRelay' arg is required, since all relays / switches are opened
// unconditionally.  This function will open the relays / switches, even if
// they were closed via means other than connect_meter_to_cal_bus().
//
// There are also 2 switches available for "crossing" force and sense wires.
// The generic meter does not support those connections.  Use Unison System
// driver calls for that.
//
// The caller must allow for proper settling delay.
bool phx_DcvMeter::DisconnectDVM(int slot)
{
   // The caller is allowed to specify any slot number between 1 and 32 to
   // indicate the DVM is to be connected to the first cage.  Any slot number
   // from 33 to 64 indicates the second cage, etc.  This code will convert
   // the caller's slot number to a THCTL slot number.
   unsigned int thctl = get_cage_for_slot(slot);
   slot = get_thctl_slot_for_cage(thctl);

      // Open all switches at the same time.  As far as I know, order of
      // switches opening is not important.
      systemThctl::SetRelay(slot, "R_BHF_DHF", false);
      systemThctl::SetRelay(slot, "O_BHS_DHS_N", false);
      systemThctl::SetRelay(slot, "R_BLF_DLF", false);
      systemThctl::SetRelay(slot, "O_BLS_DLS_N", false);
      systemThctl::SetRelay(slot, "R_BHG_DHG", false);
      systemThctl::SetRelay(slot, "O_BHF_DHF_N", false);
      systemThctl::SetRelay(slot, "O_BLF_DLF_N", false);
      systemThctl::SetRelay(slot, "R_BHF_DHI", false);

      // Also open the "crossover" switches.
      systemThctl::SetRelay(slot, "O_BLS_DLF_N", false);
      systemThctl::SetRelay(slot, "O_BHS_DHF_N", false);

	return(true);
}
