////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2006 by LTX,                 //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX reserves all rights, title and interest with respect to copying,        //
//    modification or the distribution of such software programs and associated   //
//    documentation.                                                              //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Module:  dcvPinFilters.hxx
//
// Purpose: External functions for general dcv use
//
// History:
//          080207 -nbg- Rev. 1.0  Created.
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(DCVPINFILTER_HXX)
#define DCVPINFILTER_HXX

#include <tm_globals.hxx>
#include "include/etic/EVe_TestPins.hxx"
#include "include/etic/EVe_VoltagePs.hxx"
#include "include/etic/EVe_WriteFloat.hxx"
#include "include/gpib.hxx"
#include "include/etic/EVe_VXControl.hxx"
#include "include/hp34401a.hxx"
#include "include/etic/EVe_WriteInt.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"


static const int32 dcv_PINS_PER_PE_HD = 32;

//******************************************************************************************************************************
//  Pin Filters used in Diags
//******************************************************************************************************************************
class dcv_PinFilter
{
 private:
   EV_Pgid filtered_pins;

 public:
   dcv_PinFilter(void);
   ~dcv_PinFilter(void);

   int32 GetCageForPin(int32 pinTC); // given a tester channel, returns the cage # it resides in (0-3)
   EV_Pgid GetFilteredPins(EV_Pgid pins, evC_board_types_t board_type);
   EV_Pgid GetCagePins(EV_Pgid pins, int32 cage); // cage 0 - 3

   EV_Pgid GetChannelPins(EV_Pgid pins, int32 channel); //channel 0 - 31

   EV_Pgid GetFxPins(EV_Pgid pins) { return(GetFilteredPins(pins, EVb_PECFX)); }
   EV_Pgid GetHvPins(EV_Pgid pins) { return(GetFilteredPins(pins, EVb_PECFXHV)); }
   EV_Pgid GetHsPins(EV_Pgid pins) { return(GetFilteredPins(pins, EVb_PECHS)); }
   EV_Pgid GetHdPins(EV_Pgid pins) { return(GetFilteredPins(pins, EVb_PECFX2)); }
};

//******************************************************************************************************************************
//******************************************************************************************************************************
#endif
