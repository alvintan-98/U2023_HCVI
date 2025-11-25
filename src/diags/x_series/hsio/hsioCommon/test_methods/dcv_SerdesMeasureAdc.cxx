///////////////////////////////////////////////////////////////////////////////////////////////
// dcv_SerdesMeasureAdc.cxx
// Nat Greco
// December 9, 2009
// 
// Purpose:
// Code to take measurements using the ADC for use in checker, verify, and calibration methods
///////////////////////////////////////////////////////////////////////////////////////////////

#include "dcv_SerdesMeasureAdc.hxx"
#include "diags/x_series/hsio/hsioCommon/test_methods/HsioDcvLibrary.hxx"
#include "stdlib.h"
#include "stdio.h"
#include "string.h"
#include "tm_globals.hxx"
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
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include "stdarg.h"
#include <HsioSupport.h>


void 
dcv_MeasureADC(EV_Pgid test_pins, double* adc_meas, int num_avgs, float userDelay) //not optimized for parallel measurements yet.
{
   evPinIterator pinInfoByPin(test_pins);
   pinInfoByPin.Start();
   boolean  card_done[MAX_SYS_HSIO_QTY];
   int pinTC = 0, brdIndex = 0;
   EV_Pgid  pin;

   for(int brdIndex = 0; brdIndex < MAX_SYS_HSIO_QTY; brdIndex++) //initialize
      card_done[brdIndex] = FALSE;
	
   for ( pin = pinInfoByPin.Next(); !pinInfoByPin.Done(); pin = pinInfoByPin.Next() ) {
      pinTC = pin.GetTCResource(); 
      brdIndex = HSIOSupport::ConvertResourceToBoardIndex(pinTC, FALSE);
      if( card_done[brdIndex] == FALSE ){
	 card_done[brdIndex] = TRUE; 

//need to poll FIFO empty and ANY_BUSY to insure all previous writes have been processed
	 waitForBpestBusy(pin, (ANY_BUSY|FIFO_NOT_EMPTY));
	 
	 //wait user delay
	 EVt_delay(userDelay, "user specified delay", __FILE__, __LINE__);
	 adc_meas[brdIndex] = HsioAdcInputVoltage (pin, num_avgs);
      }
   }  
}


void   
dcv_ConnectADC(EV_Pgid test_pins, AdcRelayPos p_conn, AdcRelayNeg n_conn){
   evPinIterator pinInfoByPin(test_pins);
   pinInfoByPin.Start();
   boolean  card_done[MAX_SYS_HSIO_QTY];
   int pinTC = 0, brdIndex = 0;
   EV_Pgid  pin;


   for(int brdIndex = 0; brdIndex < MAX_SYS_HSIO_QTY; brdIndex++) //initialize
      card_done[brdIndex] = FALSE;
	
   for ( pin = pinInfoByPin.Next(); !pinInfoByPin.Done(); pin = pinInfoByPin.Next() ) {
      pinTC = pin.GetTCResource(); 
      brdIndex = HSIOSupport::ConvertResourceToBoardIndex(pinTC, FALSE);
      if( card_done[brdIndex] == FALSE ){
	 card_done[brdIndex] = TRUE;

	 if(p_conn != -1) 
	    write_int(BADCMUXHI, pin, p_conn);  
	 if(n_conn != -1) 
	    write_int(BADCMUXLO, pin, n_conn); 
 
//need to poll FIFO busy to insure all previous writes have been processed
	 waitForBpestBusy(pin, FIFO_NOT_EMPTY);
      }
   }
   EVt_delay(20.0e-6, "delay for relay settling", __FILE__, __LINE__); 
}


void   
dcv_DisconnectADC(EV_Pgid test_pins, AdcRelayPos p_conn, AdcRelayNeg n_conn){
   evPinIterator pinInfoByPin(test_pins);
   pinInfoByPin.Start();
   boolean  card_done[MAX_SYS_HSIO_QTY];
   int pinTC = 0, brdIndex = 0;
   EV_Pgid  pin;


   for(int brdIndex = 0; brdIndex < MAX_SYS_HSIO_QTY; brdIndex++) //initialize
      card_done[brdIndex] = FALSE;
	
   for ( pin = pinInfoByPin.Next(); !pinInfoByPin.Done(); pin = pinInfoByPin.Next() ) {
      pinTC = pin.GetTCResource(); 
      brdIndex = HSIOSupport::ConvertResourceToBoardIndex(pinTC, FALSE);
      if( card_done[brdIndex] == FALSE ){
	 card_done[brdIndex] = TRUE;

	 if(p_conn != -1)
	    write_int(BADCMUXHI, pin, p_conn);  
	 if(n_conn != -1)
	    write_int(BADCMUXLO, pin, n_conn);  

	 //need to poll FIFO busy to insure all previous writes have been processed
	 waitForBpestBusy(pin, FIFO_NOT_EMPTY);
      }
      EVt_delay(20.0e-6, "delay for relay settling", __FILE__, __LINE__); 
   }
}


