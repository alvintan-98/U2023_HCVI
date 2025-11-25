////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2009 by LTX-Credence,        //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX-Credence reserves all rights, title and interest with respect to        //
//    copying, modification or the distribution of such software programs and     //
//    associated documentation.                                                   //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
//
// Module: PpmuVoltageCal.cxx
//
// Purpose: Source file for Ppmu Voltage Calibration.
//
// History:
//          2009/11/12 NBG  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#include "PpmuVoltageCal.hxx"
#include "diags/x_series/hsio/hsioCal/test_methods/HsioDCVcalData.hxx"
#include <dcv_SerdesMeasureAdc.hxx>
#include <HsioSupport.h>
#include "ppmuCalSupportFuncs.hxx"

////////////////////////////////////////////////
//                                            //
//            PPMU Force Voltage              //
//                                            //
// force voltage with ppmu, measure with adc  //
//                                            //
////////////////////////////////////////////////

void PpmuFVCal::setup()
{
}
void PpmuFVCal::cleanup()
{
}
DcvStatus PpmuFVCal::Test()
{
	return PpmuVoltageForceCal(TestOpt);
}

DcvStatus PpmuVoltageForceCal(Opt_struct Opt)
{
   DcvStatus         Tst_result          = DcvNotDone;
   boolean           save_cal_factors    = TRUE;
   float             addGain             = 1.0;
   char              datastr[1024];
   char              testattr[64];
   char              brkstr[64];
   
   EV_Pgid         pin, channelPins;
   
   EVc_TestResults pin_result;
   UTL_RESOURCE_MANAGER *utl = UTL_RESOURCE_MANAGER::instance();
   
   HsioPinGroupFilter AllPins(Opt.test_pins, 0);
   EV_Pgid      test_pins = AllPins.DlogGroup();
   evPinIterator pinInfoByPin(test_pins);

   float expect[NUM_VCAL_POINTS][MAX_TESTER_PINS_ARRAYSIZE_HSIO]; //value programmed to ppmu force voltage
   double adc_meas[MAX_SYS_HSIO_QTY];   //one per card           
   float actual_meas[NUM_VCAL_POINTS][MAX_TESTER_PINS_ARRAYSIZE_HSIO]; //value measured by ADC
   
   int          brdIndex = 0;
   int32        pinTC = 0;
   int32        thloop = ev_ts->UserConfig.test_head, loop = 0;   
   
   float        voltageForce = 0.0;
   float        gainFactor = 0.0;
   float        max_limit  = 0.0;
   float        min_limit  = 0.0;
   float        dac_offset = 0.0;
  
   
   // don't run if no pins are configured
   if (test_pins.NumPins() > 0){
	 
// **************************** Calibration Structure Initialization *****************************     
      InitCalData(EVc_PpmuFV_Cal, Opt, pin_result); //initialize and load calfactors
	 
//// ********************************
////  PPMU VF CALIBRATION
//// ********************************      
      float PPMUVFpt[NUM_VCAL_POINTS] = {Opt.FV_low_pt, Opt.FV_high_pt};
      sprintf(datastr, "Calibrate PPMU Voltage Force");
      tester->DLogTestSubtitle(datastr);
      int32 slot = 0, channel = 0, dlog_channel = 0;
      int32 testIncr = 0;
      double i_range = 8.0e-3;

      for ( loop = 0; loop < NUM_VCAL_POINTS; loop++ ) {//loop through cal points
	 testIncr++;
	 pinInfoByPin.Start();
	 for ( pin = pinInfoByPin.Next(); !pinInfoByPin.Done(); pin = pinInfoByPin.Next() ) {
	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return DcvNotDone; }

	    pinTC = pin.GetTCResource();
	    brdIndex = HSIOSupport::ConvertResourceToBoardIndex(pinTC, FALSE);
	    utl->GetSlotAndChannel(pinTC, slot, dlog_channel); 
      dlog_channel++; // the pins should be 1 based
      
 	    channel = getChanNum(pinTC);
	    
	    sprintf(datastr, "  PPMU FV Cal");
	    if (fabs(PPMUVFpt[loop]) < 1.0)
	       sprintf(testattr, "FV @ %6.3f mV", PPMUVFpt[loop] * 1000);
	    else
	       sprintf(testattr, "FV @ %6.3f V", PPMUVFpt[loop]);
	    
	    max_limit = PPMUVFpt[loop] + GetPpmuForceAcc(PPMUVFpt[loop], Opt.Guardband, Opt.ExecutionMode);
	    min_limit = PPMUVFpt[loop] - GetPpmuForceAcc(PPMUVFpt[loop], Opt.Guardband, Opt.ExecutionMode);
	    
	    serdes_voltage_ppmu(pin,//pgid
				PPMUVFpt[loop],//value
				PPMUVFpt[loop],//v_range
				i_range,  //i_range
				TR_NO_FLOAT, //clamp_lo
				TR_NO_FLOAT,  //clamp_hi
				APPLY,//ev_RTLS_on_off_state 
				3.0e-3);//delay

	    write_int(BPMUFSCOMP, pin, 0x7D);//set Con_ES-S and Con_ES-F bit and Con_EF-F bit
	    write_int(BPMUCFG,    pin, 0x3008);//disable sense and set voltage measure so ADC measurement uses voltage conversion 
// 	    write_int(BPMUDRVCFG, pin, 0x80);//clear sel_RT_en bit 
	    waitForBpestBusy(pin, (ANY_BUSY|FIFO_NOT_EMPTY));
	    
	    dcv_ConnectADC(pin, POS_CAL_HF, NEG_INSTR_DZ);
	    
	    dcv_MeasureADC(pin, adc_meas, 1000, 5.0e-3);
	    
	       
	    if ( EVt_CONNECTED_TO_TESTER == FALSE )
	       actual_meas[loop][channel] = PPMUVFpt[loop];
	    else
	       actual_meas[loop][channel] = adc_meas[brdIndex];
	    
	    expect[loop][channel] = PPMUVFpt[loop];
	    	       
	    if(!tester->DLog (testIncr,               //int testINumber, 
			      datastr,                 //const char * testName, 
			      actual_meas[loop][channel],//double value, 
			      min_limit,               //double minVal, 
			      max_limit,               //double maxVal, 
			      U_V,                     //STI_UNITS units, 
			      testattr,                //const char * comment, 
			      slot,                    //int slot, 
			      dlog_channel) ){              //int pin, 
	      
	       pin_result[loop][channel].ppmufv = DcvFail;
	       Tst_result  = DcvFail;
	    } else if ( Tst_result != DcvFail )
	       Tst_result = DcvPass;
	    snprintf(brkstr, sizeof(brkstr), "\nPPMU Voltage Force/ADC Measure\npin = %d\nforced value   = %6.4f V\nmeasured value = %6.4f V", dlog_channel, PPMUVFpt[loop], actual_meas[loop][channel] );
	    BreakPoint_Levels(!(boolean)pin_result[loop][channel].ppmufv, brkstr);
	    
	    dcv_DisconnectADC(pin, POS_DISCONNECT_ALL, NEG_DISCONNECT_ALL);
	 
	    write_int(BPMUCFG,    pin, 0x20A0);//clear bits 
	    write_int(BPMUFSCOMP, pin, 0x54);//clear bits 
// 	    write_int(BPMUDRVCFG, pin, 0xCC0);//restore sel_RT bits 
	    waitForBpestBusy(pin, (ANY_BUSY|FIFO_NOT_EMPTY));

	    serdes_voltage_ppmu(pin,//pgid
				TR_NO_FLOAT,//value
				TR_NO_FLOAT,//v_range
				TR_NO_FLOAT,//i_range
				TR_NO_FLOAT,//clamp_lo
				TR_NO_FLOAT,//clamp_hi
				REMOVE,//ev_RTLS_on_off_state 
				3.0e-3);//delay
	    
	 }//for(pin)
      }//cal point loop
       
      // Calculate  calibration factors        
      HsioDCVcalData cal;
      HsioBoardCalData::ppmuFV FV;//calfactors  (FV.m_go.m_gain, FV.m_go.m_offset)
          
      pinInfoByPin.Start();
      for ( pin = pinInfoByPin.Next(); !pinInfoByPin.Done(); pin = pinInfoByPin.Next() ) {
	 if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return DcvNotDone; }
	 pinTC = pin.GetTCResource();
// 	 channel = getPinNumberOnCard(pinTC);	    
	 channel = getChanNum(pinTC);

	       
	 if ( (pin_result[LOW_PT][channel].ppmufv == DcvPass) && (pin_result[HIGH_PT][channel].ppmufv == DcvPass) ) {
	    gainFactor = (expect[LOW_PT][channel] - expect[HIGH_PT][channel])/(actual_meas[LOW_PT][channel] - actual_meas[HIGH_PT][channel]);
//  	    cout<<"channel = "<<channel<<"  gain = "<<gainFactor<<endl;
	    if ( Opt.resetCalFactors ) {
	       if ( EVt_CONNECTED_TO_TESTER == FALSE ){
		  FV.m_go.m_gain = 1.01 + (channel/1000.0);
		  FV.m_go.m_offset = 0.01 + channel/1000.0;
	       }else{
		  FV.m_go.m_gain = gainFactor;
		  FV.m_go.m_offset = expect[LOW_PT][channel] - (FV.m_go.m_gain * actual_meas[LOW_PT][channel]);
// 		  cout<<"channel = "<<channel<<"  offset = "<<FV.m_go.m_offset<<endl;
	       }
	    } else {
	       addGain = gainFactor;
	       FV.m_go.m_gain *= gainFactor;
	       FV.m_go.m_offset += expect[LOW_PT][channel] - (addGain * actual_meas[LOW_PT][channel]);
	    }
	    FV.SetHardware(pinTC); // write hardware
	    cal.SetXML(pin, FV );
	 }
      }//pin_index
   }  //if (test_pins.NumPins() > 0)
   return(Tst_result);   
}  //PpmuVoltageForceCal

//// *****************end VF CAL************************************************************


//////////////////////////////////////////////
//                                          //
//            PPMU Measure Voltage          //
//                                          //
//////////////////////////////////////////////
void PpmuMVCal::setup()
{
}

void PpmuMVCal::cleanup()
{
}

DcvStatus PpmuMVCal::Test()
{
	return PpmuVoltageMeasCal(TestOpt);
}

DcvStatus PpmuVoltageMeasCal(Opt_struct Opt)
{
   EVc_TestResults   pin_result;
   DcvStatus         Tst_result          = DcvNotDone;
   boolean           save_cal_factors    = TRUE;
   float             addGain             = 1.0;
   int               pins;
   char              datastr[1024];
   char              testattr[64];
   char              brkstr[1024];

   EV_Pgid      pin, adc_pins;
   EV_Pgid      test_pins = Opt.test_pins;
   int          avgs = 1000;
   int          channel = 0;
   int          cage_index = 0;
   int32        pinTC = 0;
   int32        thloop = ev_ts->UserConfig.test_head, loop = 0;   
   int32        testIncr = 0;


   float        forceVoltage = 0.0;
   float        voltageForce = 0.0;
   //float        ppmu_meas_range;

   float        actual_meas[NUM_VCAL_POINTS][MAX_TESTER_PINS_ARRAYSIZE_HSIO]; //storage for channel measurements at each test point
   float        expect[NUM_VCAL_POINTS][MAX_TESTER_PINS_ARRAYSIZE_HSIO]; //expected value of channel at each test point
   ev_multi_float  ppmu_meas;   
   double       adc_meas[MAX_SYS_HSIO_QTY];          
   double       adjVal = 0.0;
   
   float        gainFactor = 0.0;
   float        max_limit  = 0.0;
   float        min_limit  = 0.0;
   float        dac_offset = 0.0;

   float PPMUVMpt[NUM_VCAL_POINTS] = {Opt.MV_low_pt, Opt.MV_high_pt};		  
   UTL_RESOURCE_MANAGER *utl = UTL_RESOURCE_MANAGER::instance();
      
   if ( test_pins.NumPins() > 0 ) {// don't run if no pins are configured
      InitCalData(EVc_PpmuMV_Cal, Opt, pin_result); //initialize and load calfactors
      //ppmu_meas_range = reg_limits[PEPMEM].max_limit;
	    
//// ***********************               
////  PPMU VM CALIBRATION
//// ***********************

//PPMU FV with first channel to cal bus
//measure voltage with ADC(expected)
//measure voltage with PPMU(actual)
//calculate cal factors
      DcvStatus         adc_result[MAX_SYS_HSIO_QTY];          
      for( int ii = 0; ii < MAX_SYS_HSIO_QTY; ii++ )
	 adc_result[ii] = DcvNotDone;
      float m_delay = 5e-3, f_delay = 3e-3;
//       double start_time = ev_GetTime();
      sprintf(datastr, "Calibrate PPMU Voltage Measure");
      tester->DLogTestSubtitle(datastr);

      int brdIndex = 0;
      int32 slot = 0, channel = 0, dlog_channel = 0;
      double i_range = 8.0e-3;

      evPinIterator pinInfoByPin(test_pins);     
      HsioPinGroupFilter OnePerSlot(test_pins, 5);
      adc_pins = OnePerSlot.DlogGroup();//contains first pin on each hsio board
      evPinIterator  pinInfoAdcPins(adc_pins);
//       EV_Pgid fpin = adc_pins.GetPgid(0);
	 
      for ( loop = 0; loop < NUM_VCAL_POINTS; loop++ ) {
	 testIncr++;
	 if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return DcvNotDone; }

	 sprintf(datastr, "  PPMU MV Cal");
	 if (fabs(PPMUVMpt[loop]) < 1.0)
	    sprintf(testattr, "MV @ %6.3f mV", PPMUVMpt[loop] * 1000);
	 else
	    sprintf(testattr, "MV @ %6.3f V", PPMUVMpt[loop]);
	             
	 //force voltage with one channel onto the cal bus
	 serdes_voltage_ppmu(adc_pins,   //pgid
			     PPMUVMpt[loop], //value
			     PPMUVMpt[loop], //v_range
			     i_range,  //i_range
			     TR_NO_FLOAT, //clamp_lo
			     TR_NO_FLOAT,  //clamp_hi
			     APPLY,    //ev_RTLS_on_off_state 
			     f_delay); //delay
	 
 	 write_int(BPMUFSCOMP, adc_pins, 0x7D);//set Con_ES-S bit/Con_ES-F bit/Con_EF-F bit 
   	 write_int(BPMUCFG,    adc_pins, 0x30F8);//disable sense/set loop bit/set local_sense bit/MV mode for adc 
//    	 write_int(BPMUDRVCFG, adc_pins, 0xA00);//set CPMU_PPMU_Con bit 	 

	 //get ADC measurement
	 pinInfoAdcPins.Start();
	 for ( pin = pinInfoAdcPins.Next(); !pinInfoAdcPins.Done(); pin = pinInfoAdcPins.Next() ) {
	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return DcvNotDone; }
	 
	    pinTC = pin.GetTCResource();
	    sprintf(datastr, "PPMU MV ADC");
	    utl->GetSlotAndChannel(pinTC, slot, dlog_channel);
      dlog_channel++; // the pins should be 1 based

	    channel = getChanNum(pinTC);
	    brdIndex = HSIOSupport::ConvertResourceToBoardIndex(pinTC, FALSE);
	    	 
 	    dcv_ConnectADC(pin, POS_CAL_HF, NEG_INSTR_DZ);
	    waitForBpestBusy(pin, (ANY_BUSY|FIFO_NOT_EMPTY));

	    dcv_MeasureADC(pin, adc_meas, 1000, m_delay);
	 
	    if ( EVt_CONNECTED_TO_TESTER == FALSE )
	       adc_meas[brdIndex] = PPMUVMpt[loop];

	       expect[loop][channel] = adc_meas[brdIndex];
	    
	       max_limit = PPMUVMpt[loop] + GetPpmuMeasureAcc(PPMUVMpt[loop], Opt.Guardband, Opt.ExecutionMode);
	       min_limit = PPMUVMpt[loop] - GetPpmuMeasureAcc(PPMUVMpt[loop], Opt.Guardband, Opt.ExecutionMode);

	    //check adc measurement once per card
	    if(adc_result[brdIndex] == DcvNotDone){
	       if(!tester->DLog (testIncr+100,             //int testINumber, 
				 datastr,                 //const char * testName, 
				 expect[loop][channel],   //double value, 
				 min_limit,               //double minVal, 
				 max_limit,               //double maxVal, 
				 U_V,                     //STI_UNITS units, 
				 testattr,                //const char * comment, 
				 slot,                    //int slot, 
				 dlog_channel) ){              //int pin, 

		  adc_result[brdIndex] = DcvFail;
		  pin_result[loop][channel].ppmumv = DcvFail;
		  Tst_result = DcvFail;
	       } else {
		  adc_result[brdIndex] = DcvPass;
		  if( Tst_result != DcvFail )  Tst_result = DcvPass; 
	       }
	    
	       sprintf( brkstr, "\nMeasuring reference voltage with ADC\npin = %d\nforced value   = %6.4f V\nmeasured value = %6.4f V", dlog_channel, PPMUVMpt[loop], expect[loop][channel] );
	       BreakPoint_Levels(!(boolean)pin_result[loop][channel].ppmumv, brkstr);
	    }
	    dcv_DisconnectADC(pin, POS_DISCONNECT_ALL, NEG_DISCONNECT_ALL);
	 }

	 int32 slot = 0;
	 pinInfoByPin.Start();
	 for ( pin = pinInfoByPin.Next(); !pinInfoByPin.Done(); pin = pinInfoByPin.Next() ) {
	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return DcvNotDone; }
	    
	    pinTC = pin.GetTCResource();
	    utl->GetSlotAndChannel(pinTC, slot, dlog_channel);
      dlog_channel++; // the pins should be 1 based

	    channel = getChanNum(pinTC);
	    brdIndex = HSIOSupport::ConvertResourceToBoardIndex(pinTC, FALSE);
	    
	    expect[loop][channel] = adc_meas[brdIndex];

	    if(adc_result[brdIndex] == DcvPass){	 
	       sprintf(datastr, "PPMU MV");
	       write_int(BPMUCFG, pin, 0x3000);//disable sense 
	       write_int(BPMUFSCOMP, pin, 0x60);//con_ES-S 
	       ppmu_meas = measure_serdes_voltage_ppmu(pin,
						       PPMUVMpt[loop],//v_range
						       avgs,//averages
						       OO_NC,
						       m_delay);

	       max_limit = PPMUVMpt[loop] + GetPpmuMeasureAcc(PPMUVMpt[loop], Opt.Guardband, Opt.ExecutionMode);
	       min_limit = PPMUVMpt[loop] - GetPpmuMeasureAcc(PPMUVMpt[loop], Opt.Guardband, Opt.ExecutionMode);
	       //check ppmu measurement
	       adjVal = adc_meas[brdIndex] - PPMUVMpt[loop] ; //need to shift values to allow consistent logging
	       
	       if ( EVt_CONNECTED_TO_TESTER == FALSE )
		  actual_meas[loop][channel] = PPMUVMpt[loop];
	       else
		  actual_meas[loop][channel] = (double)ppmu_meas;
	       
	       if(!tester->DLog (testIncr,               //int testINumber, 
				 datastr,                 //const char * testName, 
				 actual_meas[loop][channel]+adjVal, //double value, 
				 min_limit,               //double minVal, 
				 max_limit,               //double maxVal, 
				 U_V,                     //STI_UNITS units, 
				 testattr,                //const char * comment, 
				 slot,                    //int slot, 
				 dlog_channel) ){              //int pin, 
		  pin_result[loop][channel].ppmumv = DcvFail;
		  Tst_result = DcvFail;
	       } else if ( Tst_result != DcvFail )
		  Tst_result = DcvPass;
	       sprintf( brkstr, "\nMeasuring reference voltage with PPMU\npin = %d\nforced value   = %6.4f V\nmeasured value = %6.4f V", dlog_channel, expect[loop][channel], actual_meas[loop][channel] );
	       BreakPoint_Levels(!(boolean)pin_result[loop][channel].ppmumv, brkstr);
	    }
	 }//for(pin_index)
      }  //test point loop
      //cleanup
      serdes_voltage_ppmu(adc_pins,  //pgid
			  TR_NO_FLOAT,//value
			  TR_NO_FLOAT,//v_range
			  TR_NO_FLOAT,//i_range
			  TR_NO_FLOAT,//clamp_lo
			  TR_NO_FLOAT,//clamp_hi
			  REMOVE,//ev_RTLS_on_off_state 
			  f_delay);//delay

//       write_int(BCALRLYCTL, adc_pins,  0xA); //disconnect ppmus from cal bus
      write_int(BPMUCFG,    test_pins, 0x20A0);//clear bits 
      write_int(BPMUFSCOMP, test_pins, 0x54);//clear bits 
//       write_int(BPMUDRVCFG, test_pins, 0xCC0);//restore sel_RT bits 

// Calculate calibration factors        
      HsioDCVcalData cal;//contains all pins worth of calfactors
      HsioBoardCalData::ppmuMV  MV;//calfactors for one pin  (FV.m_go.m_gain, FV.m_go.m_offset)
        
      pinInfoByPin.Start();
      for ( pin = pinInfoByPin.Next(); !pinInfoByPin.Done(); pin = pinInfoByPin.Next() ) {
         if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return DcvNotDone; }
	 
 	 pinTC = pin.GetTCResource();
	 channel = getChanNum(pinTC);
	 
 	 if ( (pin_result[HIGH_PT][channel].ppmumv == DcvPass) && (pin_result[LOW_PT][channel].ppmumv == DcvPass) ) {  
	    gainFactor = ( (expect[HIGH_PT][channel] - expect[LOW_PT][channel]) / (actual_meas[HIGH_PT][channel] - actual_meas[LOW_PT][channel]) );
//  	    cout<<"channel = "<<channel<<"  gain = "<<gainFactor<<endl;
	    
 	    if ( Opt.resetCalFactors ) {
	       if ( EVt_CONNECTED_TO_TESTER == FALSE ){
		  MV.m_go.m_gain = 1.01 + (channel/1000.0);
		  MV.m_go.m_offset = 0.01 + channel/1000.0;
	       }else{
		  MV.m_go.m_gain = gainFactor;
		  MV.m_go.m_offset = expect[LOW_PT][channel] - MV.m_go.m_gain * actual_meas[LOW_PT][channel];
// 		  cout<<"channel = "<<channel<<"  offset = "<<MV.m_go.m_offset<<endl;
	       }		  
 	    } else {
 	       addGain = gainFactor; 
 	       MV.m_go.m_gain *= addGain;
 	       MV.m_go.m_offset += expect[LOW_PT][channel] - addGain * actual_meas[LOW_PT][channel];
 	    }
	    MV.SetHardware(pinTC); // write hardware
	    cal.SetXML(pin, MV );
	 }
      }  //pin loop	 
   } //if(channelPins>0)
   return(Tst_result);   
}  //PpmuVoltageMeasCal

//// ***** end VM Cal ************************************************                  	 
