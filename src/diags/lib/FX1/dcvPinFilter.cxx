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
// Module:  dcvPinFilters.cxx
//
// Purpose: External functions for general dcv use
//
// History:
//          080207 -nbg- Rev. 1.0  Created.
//
////////////////////////////////////////////////////////////////////////////////////

#include <dcvPinFilter.hxx>

// static const int32 dcv_PINS_PER_PE_HD = 32;

//******************************************************************************************************************************
//  Pin Filters used in Diags
//******************************************************************************************************************************
dcv_PinFilter::dcv_PinFilter(void){ filtered_pins = ev_PG_Allocate(BASE_SHMINFO); }

dcv_PinFilter::~dcv_PinFilter(void){ ev_PG_Deallocate((int) filtered_pins); }

int32
dcv_PinFilter::GetCageForPin(int32 pinTC){
   int32 cage = 0;

   if( (pinTC<=127) | ((pinTC>=512)&(pinTC<=639)) )
      cage = 0;
   else if( ((pinTC>=128)&(pinTC<=255)) | ((pinTC>=640)&(pinTC<=767)) )
      cage = 1;
   else if( ((pinTC>=256)&(pinTC<=383)) | ((pinTC>=768)&(pinTC<=895)) )
      cage = 2;
   else if( ((pinTC>=384)&(pinTC<=511)) | ((pinTC>=896)&(pinTC<=1023)) )
      cage = 3;

   return( cage );
}
EV_Pgid
dcv_PinFilter::GetFilteredPins(EV_Pgid pins, evC_board_types_t board_type){
   EV_Pgid pin;
   int32 pin_index;
   int32 pinTC = 0;

   filtered_pins.Clear();

   for (pin_index = 0; pin_index < pins.NumPins(); pin_index ++){
      pin   = pins.GetPgid(pin_index);
      pinTC = pin.GetTCNum();

      if( pinTC > -1 ) //if invalid pin skip rest of check
      {
	 if( board_type == ev_ts->UserConfig.FX_BoardChan_Map[pinTC] )
	    filtered_pins.UnionEquals(pin);
      }
   }//for(pin_index...)
   EVe_VerifyPinGroup(filtered_pins); //loads pingroup to hardware
   return(filtered_pins);
}

EV_Pgid
dcv_PinFilter::GetCagePins(EV_Pgid pins, int32 cage){
   EV_Pgid pin;
   int32 pin_index;
   int32 pinTC = 0;

   filtered_pins.Clear();

   for (pin_index = 0; pin_index < pins.NumPins(); pin_index ++){
      pin   = pins.GetPgid(pin_index);
      pinTC = pin.GetTCNum();

      if( pinTC > -1 ) //if invalid pin skip rest of check
      {
	 if( GetCageForPin(pinTC) == cage )
	    filtered_pins.UnionEquals(pin);
      }
   }//for(pin_index...)
   EVe_VerifyPinGroup(filtered_pins); //loads pingroup to hardware
   return(filtered_pins);
}

EV_Pgid
dcv_PinFilter::GetChannelPins(EV_Pgid pins, int32 channel){
   EV_Pgid pin;
   int32 pinTC = 0;
   int32 pin_index = 0;
   int32 pinChannel = 0;

   filtered_pins.Clear();

   for (pin_index = 0; pin_index < pins.NumPins(); pin_index ++){
      pin   = pins.GetPgid(pin_index);
      pinTC = pin.GetTCNum();

      if( pinTC > -1 ) //if invalid pin skip rest of check
      {
	 if( pinTC > 511 )
	    pinChannel = (((pinTC - 512)%PINS_PER_PE)+PINS_PER_PE);
	 else
	    pinChannel = pinTC%PINS_PER_PE;

	 if( pinChannel == channel )
	    filtered_pins.UnionEquals(pin);
      }
   }//for(pin_index...)
   EVe_VerifyPinGroup(filtered_pins); //loads pingroup to hardware
   return(filtered_pins);
}

