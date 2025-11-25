//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Jeff Danda
// Module: TestHeadSetup.cxx
// Created: May 11, 1995
// Description:
//
//  05/15/95  -jmd-  Added SetupTestHead( )
//  07/17/95  -jmd-  Added ResetPins( )
//   9-21-99   vas   Provide for diagnostic two headed execution (SPR LTXun06519)
//  2002/06/16 -mpb- Add new DSCM ID number to EVc_DSCMInstalled function (LTXun21339).
//  2009/02/25 -mpb- SPR 124792 - Fix bug for HFi in PinToTestHeadSlot function.


#include "stdlib.h"
#include "stdio.h"
#include "string.h"
#include "tm_globals.hxx"
#include "stdarg.h"
#ifndef WIN32 //added for porting to ASLX




int32
SetupTestHead( evc_Pgid Pins, int32 TestHead )
{

    int32 num_pins = 0;

    switch( TestHead ) {
      case 1:
	    if ( Pins.NumPins() > 0 )
	    {
		ev_ts->UserConfig.test_head = 0;
		tr_tpa_cxt_set (EV_CURTP -> GetProgNumber ());     // set TPA contexts
                if (Pins.IsGroup())
		    num_pins  = Pins.NumPins();
		else num_pins = 1;
	    }
	    else num_pins = 0;
	    break;
      default:
	num_pins = -1;      // flag a TestHead number error
    }  // switch( TestHead )

    return( num_pins );          // return the number of pins in the pin group
}  // SetupTestHead( )
boolean
ResetPins(evc_Pgid Pins)
{
   if (Pins.Valid())
   {
      if (ev_ts->TesterHWConfig.tester_config.GetTesterType()== EVX_VX5)
	 pin_mode(Pins, EV_DRIVER_NC, EV_STROBE_NC, LOAD_VTT, __FILE__, __LINE__, FALSE);
      else
	 pin_mode(Pins, EV_DRIVER_NC, EV_STROBE_NC, NO_TERMINATION, __FILE__, __LINE__, FALSE);
      disconnect_pins(Pins, (ev_RTLS_relays)(DCL | PMU | PPMU | ADC | MEAS_RELAY));
      return(TRUE);
   }
   else return(FALSE);
}

#else
#include <limits.h>
#endif // WIN32 //added for porting to ASLX


// This very cryptic equation turns pin number into a slot number.
// Test head slot order is as so...
// Slot 0 - VX5 TH Digital BackPlane
// Slot 1 - Channels 0-15
// Slot 2 - Channels 512-527
// Slot 3 - Channels 256-271
// Slot 4 - Channels 768-783
// Slot 5 - Channels 16-31
// Slot 6 - Channels 528-543
// Slot 7 - Channels 272-287
// Slot 8 - Channels 784-799
// the pattern continues...
//
// For FX1, the pattern is:
// Crate 0:
// Slot 16 - Channels 0-15
// Slot 18 - Channels 16-31
// Slot 15 - Channels 32-47
// Slot 19 - Channels 48-63
// Slot 14 - Channels 64-79
// Slot 20 - Channels 80-95
// Slot 13 - Channels 96-111
// Slot 21 - Channels 112-127
// Crate 1:
// Slot 48 - Channels 128-143
// ...
// Crates 1, 2 and 3 are 32, 64 and 96 higher than
// the equivalent board slots from crate 0
int32
PinToTestHeadSlot (int32 pin)
{
   int32 slot;
#ifndef WIN32 //added for porting to ASLX
   int32 tester_type = ev_ts -> UserConfig.GetTesterType();
   if (tester_type == EVX_FX1)
   {
      const int32 PINS_PER_CRATE = 128;
      const int32 PINS_PER_BOARD = 16;
      int32 board;
      int32 FX1_crate_order[] =  { 16, 18, 15, 19, 14, 20, 13, 21 };  // for FX1   slot mapping
      int32 MX20C_crate_order[]= { 16, 18, 15, 19, 20, 14, 21, 13 };  // for MX20C slot mapping
      if (ev_ts->TesterHWConfig.tester_config.test_head_type == EVX_MX20C_HEAD)
	  board = MX20C_crate_order[(pin % PINS_PER_CRATE) / PINS_PER_BOARD];
      else
          board = FX1_crate_order[(pin % PINS_PER_CRATE) / PINS_PER_BOARD]; // board slot within the crate.
      int32 crate = pin / PINS_PER_CRATE;
      slot = ((crate * 32) + board) % 128;
   }
   else
#endif // WIN32 //added for porting to ASLX
   {
      //This array represents how many slots we need to
      //offset the count on a mod 256 pin basis.
      //                         0  512 256 768
      int HFi_board_offset[] = { 0,  2,  1,  3 };
      int32 board = pin / 16;

      int32 offset = HFi_board_offset[pin / 256];
      slot = ((board % 16) * 4) + offset;
   }
   return (slot);
}

int32 pinToChan (int32 pin)
{
#ifdef WIN32
   bool sixteen_per_slot = true;
#else  /* WIN32 */
   //for VX4 and VX5
   bool sixteen_per_slot = ((ev_ts->UserConfigBds[pin / 16].bd_type == EVb_PECVX)
                         || (ev_ts->UserConfigBds[pin / 16].bd_type == EVb_JPEC));
#endif /* WIN32 */
   if (sixteen_per_slot)
      return (pin % 16);
   else
      return (pin<512 ? pin % 16 : pin %16 + 16);
}

