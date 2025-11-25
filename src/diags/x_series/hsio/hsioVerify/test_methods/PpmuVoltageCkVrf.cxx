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
// Module: PpmuVoltageCkVrf.cxx
//
// Purpose: Source file for Ppmu Voltage Checker/Verify.
//
// History:
//          2010/03/10 NBG  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#include "PpmuVoltageCkVrf.hxx"
#include <dcv_SerdesMeasureAdc.hxx>
#include <HsioSupport.h>

////////////////////////////////////////////////
//                                            //
//            PPMU Force Voltage              //
//                                            //
// force voltage with ppmu, measure with adc  //
//                                            //
////////////////////////////////////////////////

void PpmuFVCkVrf::setup()
{
}
void PpmuFVCkVrf::cleanup()
{
}
DcvStatus PpmuFVCkVrf::Test()
{
	return PpmuVoltageForceCkVrf(TestOpt);
}

DcvStatus PpmuVoltageForceCkVrf(Opt_struct Opt)
{
   DcvStatus         Tst_result          = DcvNotDone;
   DcvStatus         pin_result          = DcvNotDone;

   float             addGain             = 1.0;
   char              datastr[1024];
   char              testattr[64];
   char              brkstr[1024];
   
   EV_Pgid      pin;//pin under test
      
   HsioPinGroupFilter AllPins(Opt.test_pins, 0);
   EV_Pgid       test_pins = AllPins.DlogGroup();
   evPinIterator pinInfoByPin(test_pins);
   
   float   expect; //value programmed to ppmu force voltage
   double  adc_meas[MAX_SYS_HSIO_QTY];   //one per card           
   float   actual_meas; //value measured by ADC
   
   int          pin_index = 0;
   int          brdIndex = 0;
   int32        pinTC = 0;
   int32        thloop = ev_ts->UserConfig.test_head, loop = 0;   
   
   float        voltageForce = 0.0;
   float        gainFactor = 0.0;
   float        max_limit  = 0.0;
   float        min_limit  = 0.0;
   float        dac_offset = 0.0;
   
   
//    const char *STIMSG[] = { "OK", "WARNING", "ERROR"};
   UTL_RESOURCE_MANAGER *utl = UTL_RESOURCE_MANAGER::instance();
   
   // don't run if no pins are configured
   if (test_pins.NumPins() > 0){
	 
	 
//// ********************************
////  PPMU VF Check/Verify
//// ********************************      
//       sprintf(datastr, "PPMU Voltage Force");
      sprintf(datastr, "PPMU FV Test");
      tester->DLogTestSubtitle(datastr);
      int32 slot = 0, dlog_channel = 0;
      int32 testIncr = 0;
      
      double  i_range = 40.0e-3;
      double  fvStart = Opt.FV_low_pt;
      double  fvStop  = Opt.FV_high_pt;
      double  setVal = 0.0, step = 0.0;
      int32   numPts = Opt.FV_num_pts;

      if ( numPts > 1 )
	 step = ((fvStop - fvStart) / (numPts - 1));
      else step   = 0; 
	 
      for ( loop = 0; loop < numPts;  loop++ ) {
	 testIncr++;

	 setVal = fvStart + step * loop;

	 pinInfoByPin.Start();
	 for ( pin = pinInfoByPin.Next(); !pinInfoByPin.Done(); pin = pinInfoByPin.Next() ) {
	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return DcvNotDone; }
	    pin_result = DcvPass;

	    pinTC = pin.GetTCResource();
	    brdIndex = HSIOSupport::ConvertResourceToBoardIndex(pinTC, FALSE);
	    utl->GetSlotAndChannel(pinTC, slot, dlog_channel);  
      dlog_channel++; // the pins should be 1 based
	    
	    sprintf(datastr, "PPMU FV Test");
	    if (fabs(setVal) < 1.0)
	       sprintf(testattr, "FV @ %6.3f mV", setVal * 1000);
	    else
	       sprintf(testattr, "FV @ %6.3f V", setVal);
	    
	    max_limit = setVal + GetPpmuForceAcc(setVal, Opt.Guardband, Opt.ExecutionMode);
	    min_limit = setVal - GetPpmuForceAcc(setVal, Opt.Guardband, Opt.ExecutionMode);
	    
	    serdes_voltage_ppmu(pin,//pgid
				setVal,//value
				setVal,//v_range
				32e-3,//i_range
				TR_NO_FLOAT, //clamp_lo
				TR_NO_FLOAT,  //clamp_hi
				APPLY,//ev_RTLS_on_off_state 
				3.0e-3);//delay


	    write_int(BPMUFSCOMP, pin, 0x5);//set Con_EF-F bit
	    write_int(BPMUCHDIAG, pin, 0x1800);//set Con-FS bit 
	    write_int(BPMUCFG,    pin, 0x3008);//disable sense and set voltage measure so ADC measurement uses voltage conversion 
	    waitForBpestBusy(pin, (ANY_BUSY|FIFO_NOT_EMPTY));
	    dcv_ConnectADC(pin, POS_CAL_HF, NEG_INSTR_DZ);


	    dcv_MeasureADC(pin, adc_meas, 1000, 3.0e-3);

// 	    //dump ADC raw data
// 	    int ii=0;
// 	    int32 dataAdc = 0;
 
// 	    waitForBpestBusy(pin, (ANY_BUSY|FIFO_NOT_EMPTY));
// 	    cout<<"start ADC RAM dump"<<endl;
// 	    write_int(BADCMIND, pin, 0x0);//set index to 0
// 	    for(ii = 0;ii<1000;ii++){
// 	    dataAdc = read_int(BADCMDATA, pin);//get raw data value
// 	    cout<<hex<<dataAdc<<endl;
// 	    }
// 	    waitForBpestBusy(pin, (ANY_BUSY|FIFO_NOT_EMPTY));
// 	    //end dump ADC raw data


	    if ( EVt_CONNECTED_TO_TESTER == FALSE )
	       actual_meas = setVal;
	    else
	       actual_meas = adc_meas[brdIndex];
	    
	    expect = setVal;
	    sprintf(brkstr, "%s\nPPMU Voltage Force/ADC Measure\nslot = %3d  channel = %d\nforced value   = %6.4f V\nmeasured value = %6.4f V", testattr, slot, dlog_channel, setVal, actual_meas );
	    	       
	    if(!tester->DLog(testIncr,                //int testINumber, 
			     datastr,                 //const char * testName, 
			     actual_meas,             //double value, 
			     min_limit,               //double minVal, 
			     max_limit,               //double maxVal, 
			     U_V,                     //STI_UNITS units, 
			     brkstr,                //const char * comment, 
			     slot,                    //int slot, 
			     dlog_channel) ){              //int pin, 
	      
	       pin_result = DcvFail;
	       Tst_result  = DcvFail;
	    } else if ( Tst_result != DcvFail )
	       Tst_result = DcvPass;
	    
	    dcv_DisconnectADC(pin, POS_DISCONNECT_ALL, NEG_DISCONNECT_ALL);
	    write_int(BPMUCFG,    pin, 0x2000);//clear bit 
	    write_int(BPMUFSCOMP, pin, 0x4);//clear bit 
	    write_int(BPMUCHDIAG, pin, 0x1000);//clear Con-FS bit 
	 
	    serdes_voltage_ppmu(pin,//pgid
				TR_NO_FLOAT,//value
				TR_NO_FLOAT,//v_range
				TR_NO_FLOAT,//i_range
				TR_NO_FLOAT,//clamp_lo
				TR_NO_FLOAT,//clamp_hi
				REMOVE,//ev_RTLS_on_off_state 
				1.0e-3);//delay
	    
	 }//for(pin_index)
      }//test point loop
   }  //if (test_pins.NumPins() > 0)
   return(Tst_result);   
}  //PpmuVoltageForceCkVrf

//// *****************end VF Test************************************************************


//////////////////////////////////////////////
//                                          //
//            PPMU Measure Voltage          //
//                                          //
//////////////////////////////////////////////
void PpmuMVCkVrf::setup()
{
}

void PpmuMVCkVrf::cleanup()
{
}

DcvStatus PpmuMVCkVrf::Test()
{
   return PpmuVoltageMeasCkVrf(TestOpt);
}

DcvStatus PpmuVoltageMeasCkVrf(Opt_struct Opt)
{
   DcvStatus         Tst_result          = DcvNotDone;
   DcvStatus         pin_result          = DcvNotDone;
   DcvStatus         adc_result[MAX_SYS_HSIO_QTY];          
   float             addGain             = 1.0;
   int               pins;
   char              datastr[1024];
   char              testattr[64];
   char              brkstr[1024];

   

   EV_Pgid      pin, adc_pins;
   EV_Pgid      test_pins = Opt.test_pins;
   int          avgs = 1000;
   int          pin_index = 0;
   int          brdIndex = 0;
   int          cage_index = 0;
   int32        pinTC = 0;
   int32        thloop = ev_ts->UserConfig.test_head, loop = 0;   
   int32        testIncr = 0;


   float        forceVoltage = 0.0;
   float        voltageForce = 0.0;
   float        ppmu_meas_range;

   float        actual_meas; //storage for channel measurements at each test point
   float        expect; //expected value of channel at each test point
   double       adc_meas[MAX_SYS_HSIO_QTY];          
   ev_multi_float  ppmu_meas;   
   float        gainFactor = 0.0;
   float        max_limit     = 0.0;
   float        min_limit     = 0.0;
   float        dac_offset = 0.0;

   UTL_RESOURCE_MANAGER *utl = UTL_RESOURCE_MANAGER::instance();
		  
      
   if ( test_pins.NumPins() > 0 ) {// don't run if no pins are configured


	    
//// ***********************               
////  PPMU VM Check/Verify
//// ***********************

//PPMU FV with first channel on each card under test connected to cal bus
//measure voltage with PPMU(actual)
//measure voltage with ADC(expected)

      float m_delay = 3.0e-3, f_delay = 1.0e-3;
      double start_time = ev_GetTime();
      
      sprintf(datastr, "PPMU MV Test");
      tester->DLogTestSubtitle(datastr);

      int32 slot = 0, dlog_channel = 0;
     
      evPinIterator  pinInfoByPin(test_pins);
      HsioPinGroupFilter OnePerSlot(test_pins, 5);
      adc_pins = OnePerSlot.DlogGroup();//contains first pin on each hsio board
      evPinIterator  pinInfoAdcPins(adc_pins);
	 
      double  i_range = 40.0e-3;
      double  mvStart = Opt.MV_low_pt;
      double  mvStop  = Opt.MV_high_pt;
      double  setVal  = 0.0, step = 0.0;
      double  adjVal = 0.0;
      int32   numPts  = Opt.MV_num_pts;

      if ( numPts > 1 )
	 step = ((mvStop - mvStart) / (numPts - 1));
      else step   = 0; 
	 
      for ( loop = 0; loop < numPts;  loop++ ) {
	 testIncr++;

	 for( int ii = 0; ii < MAX_SYS_HSIO_QTY; ii++ )
	    adc_result[ii] = DcvNotDone;

	 setVal = mvStart + step * loop; 

	 if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return DcvNotDone; }

	 if (fabs(setVal) < 1.0)
	    sprintf(testattr, "MV @ %6.3f mV", setVal * 1000);
	 else
	    sprintf(testattr, "MV @ %6.3f V", setVal);
	             
	 max_limit = setVal + GetPpmuMeasureAcc(setVal, Opt.Guardband, Opt.ExecutionMode);
	 min_limit = setVal - GetPpmuMeasureAcc(setVal, Opt.Guardband, Opt.ExecutionMode);


	 //force voltage with one channel onto the cal_bus
	 serdes_voltage_ppmu(adc_pins,//pgid
			     setVal,//value
			     setVal,//v_range
			     32e-3,//i_range
			     TR_NO_FLOAT, //clamp_lo
			     TR_NO_FLOAT,  //clamp_hi
			     APPLY,//ev_RTLS_on_off_state 
			     f_delay);//delay
    

 	 write_int(BPMUFSCOMP, adc_pins, 0x7D);//set Con_ES-S bit/Con_ES-F bit/Con_EF-F bit 
   	 write_int(BPMUCFG,    adc_pins, 0x30F8);//disable sense/set loop bit/set local_sense bit/MV mode for adc 

	 //get ADC measurement
	 pinInfoAdcPins.Start();
	 for ( pin = pinInfoAdcPins.Next(); !pinInfoAdcPins.Done(); pin = pinInfoAdcPins.Next() ) {
	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return DcvNotDone; }
 	    pin_result = DcvPass;
	 
	    pinTC = pin.GetTCResource();
	    brdIndex = HSIOSupport::ConvertResourceToBoardIndex(pinTC, FALSE);
 	    sprintf(datastr, "PPMU MV ADC");
	   
	    utl->GetSlotAndChannel(pinTC, slot, dlog_channel);
      dlog_channel++; // the pins should be 1 based
	    	 
 	    dcv_ConnectADC(pin, POS_CAL_HF, NEG_INSTR_DZ);
	    waitForBpestBusy(pin, (ANY_BUSY|FIFO_NOT_EMPTY));

	    dcv_MeasureADC(pin, adc_meas, 1000, m_delay);
	 
	    if ( EVt_CONNECTED_TO_TESTER == FALSE )
	       adc_meas[brdIndex] = setVal;
	    
	    sprintf( brkstr, "%s\nMeasuring reference voltage with ADC\nslot = %3d  channel = %d\nforced value   = %6.4f V\nmeasured value = %6.4f V", testattr, slot, dlog_channel, setVal, adc_meas[getHsioCardNum(pinTC)] );
	    //check adc measurement once per card
	    if(adc_result[brdIndex] == DcvNotDone){
	       if(!tester->DLog (testIncr+100,            //int testINumber, 
				 datastr,                 //const char * testName, 
				 adc_meas[brdIndex],             //double value, 
				 min_limit,               //double minVal, 
				 max_limit,               //double maxVal, 
				 U_V,                     //STI_UNITS units, 
				 brkstr,                //const char * comment, 
				 slot,                    //int slot, 
				 dlog_channel) ){         //int pin, 
		  adc_result[brdIndex] = DcvFail;
		  pin_result = DcvFail;
		  Tst_result = DcvFail;
	       } else {
		  adc_result[brdIndex] = DcvPass;
		  if ( Tst_result != DcvFail )  Tst_result = DcvPass; 
	       }
	    
	    }
	    dcv_DisconnectADC(pin, POS_DISCONNECT_ALL, NEG_DISCONNECT_ALL);
	 }

	 int32 slot = 0;
	 pinInfoByPin.Start();
	 for ( pin = pinInfoByPin.Next(); !pinInfoByPin.Done(); pin = pinInfoByPin.Next() ) {
	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return DcvNotDone; }
	    pin_result = DcvPass;
	    
	    pinTC = pin.GetTCResource();
	    brdIndex = HSIOSupport::ConvertResourceToBoardIndex(pinTC, FALSE);
	    utl->GetSlotAndChannel(pinTC, slot, dlog_channel);
      dlog_channel++; // the pins should be 1 based

	    if(adc_result[brdIndex] == DcvPass){	 
	       sprintf(datastr, "PPMU MV");
	       write_int(BPMUFSCOMP, pin, 0x60);//con_ES-S 
	       write_int(BPMUCFG, pin, 0x3000);//disable sense 
	       ppmu_meas = measure_serdes_voltage_ppmu(pin,
						       setVal,//v_range
						       avgs,//averages
						       OO_NC,
						       m_delay);

	       //check ppmu measurement
	       adjVal = adc_meas[brdIndex] - setVal; //need to shift values to allow consistent logging
	       
	       if ( EVt_CONNECTED_TO_TESTER == FALSE )
		  actual_meas = setVal;
	       else
		  actual_meas = (double)ppmu_meas - adjVal;
	       
	       sprintf( brkstr, "%s\nMeasuring reference voltage with PPMU\nslot = %2d  channel = %d\nforced value   = %6.4f V\nmeasured value = %6.4f V", testattr, slot, dlog_channel, adc_meas[getHsioCardNum(pinTC)], actual_meas );
	       if(!tester->DLog (testIncr,               //int testINumber, 
				 datastr,                 //const char * testName, 
				 actual_meas,             //double value, 
				 min_limit,               //double minVal, 
				 max_limit,               //double maxVal, 
				 U_V,                     //STI_UNITS units, 
				 brkstr,                //const char * comment, 
				 slot,                    //int slot, 
				 dlog_channel) ){              //int pin, 
		  pin_result = DcvFail;
		  Tst_result = DcvFail;
	       } else if ( Tst_result != DcvFail )
		  Tst_result = DcvPass;
	             
	    }//for(pin_index)
	 }
      }  //test point loop
      //cleanup
      serdes_voltage_ppmu(adc_pins,  //pgid
			  TR_NO_FLOAT,//value
			  TR_NO_FLOAT,//v_range
			  TR_NO_FLOAT,//i_range
			  TR_NO_FLOAT,//clamp_lo
			  TR_NO_FLOAT,//clamp_hi
			  REMOVE,//ev_RTLS_on_off_state 
			  1.0e-3);//delay

//       write_int(BCALRLYCTL, adc_pins,  0xA); //disconnect ppmus from cal bus
      write_int(BPMUCFG,    test_pins, 0x20A0);//clear bits 
      write_int(BPMUFSCOMP, test_pins, 0x54);//clear bits 
//       write_int(BPMUDRVCFG, test_pins, 0xCC0);//restore sel_RT bits 
   } //if(channelPins>0)
   return(Tst_result);   
}  //PpmuVoltageMeasCkVrf

//// ***** end VM Test ************************************************                  	 



////////////////////////////////////////////////
//                                            //
//            PPMU Vcom Voltage               //
//                                            //
// force voltage with Vcom, measure with adc  //
//                                            //
////////////////////////////////////////////////

void PpmuVcomCkVrf::setup()
{
}
void PpmuVcomCkVrf::cleanup()
{
}
DcvStatus PpmuVcomCkVrf::Test()
{
	return PpmuVcomVoltageCkVrf(TestOpt);
}

DcvStatus PpmuVcomVoltageCkVrf(Opt_struct Opt)
{
   DcvStatus         Tst_result          = DcvNotDone;
   DcvStatus         pin_result          = DcvNotDone;

   float             addGain             = 1.0;
   char              datastr[1024];
   char              testattr[64];
   char              brkstr[1024];
   
   EV_Pgid      pin;//pin under test
      
   HsioPinGroupFilter AllPins(Opt.test_pins, 0);
   EV_Pgid       test_pins = AllPins.DlogGroup();
   evPinIterator pinInfoByPin(test_pins);
   
   float   expect; //value programmed to ppmu force voltage
   double  adc_meas[MAX_SYS_HSIO_QTY];   //one per card           
   float   actual_meas; //value measured by ADC
   
   int          pin_index = 0;
   int32        pinTC = 0;
   int32        thloop = ev_ts->UserConfig.test_head, loop = 0;   
   
   float        voltageForce = 0.0;
   float        gainFactor = 0.0;
   float        max_limit  = 0.0;
   float        min_limit  = 0.0;
   float        dac_offset = 0.0;
   
   
   UTL_RESOURCE_MANAGER *utl = UTL_RESOURCE_MANAGER::instance();
   
   // don't run if no pins are configured
   if (test_pins.NumPins() > 0){
	 
	 
//// ********************************
////  Vcom Check/Verify
//// ********************************      
      sprintf(datastr, "PPMU Vcom Test");
      tester->DLogTestSubtitle(datastr);
      int32 slot = 0, dlog_channel = 0;
      int32 testIncr = 0;
      int   brdIndex = 0;
      
      double  i_range = 40.0e-3;
      double  vcomStart = Opt.Vcom_low_pt;
      double  vcomStop  = Opt.Vcom_high_pt;
      double  setVal = 0.0, step = 0.0;
      int32   numPts = Opt.Vcom_num_pts;

      if ( numPts > 1 )
	 step = ((vcomStop - vcomStart) / (numPts - 1));
      else step   = 0;
 
      
      serdes_levels(	test_pins,//const EV_Pgid &pin_def,
			1.0,// tr_float_t vil,
			1.4,// tr_float_t vih,
			0.0,// tr_float_t vob	,
			1.2,// tr_float_t vcom,
			TR_NO_FLOAT,// tr_float_t emphasis,
			TR_NO_FLOAT,// tr_float_t vod,
			TR_NO_FLOAT,// tr_float_t vref,
			TR_NO_FLOAT// tr_float_t equalization,
			);

      serdes_connect_pins( 	test_pins, 
  			      	EV_SERDES_DCL,
  			      	3.0e-3);

      serdes_pin_mode(		test_pins,//  const EV_Pgid& pin_def,
	                        EV_SERDES_NO_DM,//  drive_mode,
				EV_SERDES_NO_CM,//ev_RTLS_serdes_cmp_mode compare_mode,
				EV_SERDES_NO_LM,//ev_RTLS_serdes_load_mode load_mode,
				EV_SERDES_VCOM_ON,
				EV_SERDES_NO_JM);//ev_RTLS_serdes_jitter_mode jitter_mode,

      for ( loop = 0; loop < numPts;  loop++ ) {
	 testIncr++;

	 setVal = vcomStart + step * loop;

	 serdes_levels(	test_pins,//const EV_Pgid &pin_def,
			TR_NO_FLOAT,// tr_float_t vil,
			TR_NO_FLOAT,// tr_float_t vih,
			TR_NO_FLOAT,// tr_float_t vob	,
			setVal,// tr_float_t vcom,
			TR_NO_FLOAT,// tr_float_t emphasis,
			TR_NO_FLOAT,// tr_float_t vod,
			TR_NO_FLOAT,// tr_float_t vref,
			TR_NO_FLOAT// tr_float_t equalization,
			);
	 
	 write_int(BDUTRLYCTL, test_pins, 0x2);//set AC coupled mode
	 
	 pinInfoByPin.Start();
	 for ( pin = pinInfoByPin.Next(); !pinInfoByPin.Done(); pin = pinInfoByPin.Next() ) {
	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return DcvNotDone; }
	    pin_result = DcvPass;

	    pinTC = pin.GetTCResource();
	    utl->GetSlotAndChannel(pinTC, slot, dlog_channel);    
	    brdIndex = HSIOSupport::ConvertResourceToBoardIndex(pinTC, FALSE);
	    ++dlog_channel; // the pins should be 1 based
        
	    sprintf(datastr, "PPMU Vcom Test");
	    if (fabs(setVal) < 1.0)
	       sprintf(testattr, "Vcom @ %6.3f mV", setVal * 1000);
	    else
	       sprintf(testattr, "Vcom @ %6.3f V", setVal);
	    
	    sprintf(brkstr, "%s\nPPMU Vcom Voltage/ADC Measure\nslot = %2d  channel = %d\nVcom value   = %6.4f V\nmeasured value = %6.4f V", testattr, slot, dlog_channel, setVal, actual_meas );
	    //same spec as PPMU FV mode
	    max_limit = setVal + GetPpmuForceAcc(setVal, Opt.Guardband, Opt.ExecutionMode);
	    min_limit = setVal - GetPpmuForceAcc(setVal, Opt.Guardband, Opt.ExecutionMode);
	    	    
 	    write_int(BPMUFSCOMP, pin, 0x5);//set Con_EF-F bit
// 	    write_int(BPMUCHDIAG, pin, 0x1800);//set Con-FS bit 
	    write_int(BPMUCFG,    pin, 0x8);//set voltage measure so ADC measurement uses voltage conversion 

	    waitForBpestBusy(pin, (ANY_BUSY|FIFO_NOT_EMPTY));
	    dcv_ConnectADC(pin, POS_CAL_HF, NEG_INSTR_DZ);

	    dcv_MeasureADC(pin, adc_meas, 1000, 3.0e-3);

	    if ( EVt_CONNECTED_TO_TESTER == FALSE )
	       actual_meas = setVal;
	    else
	       actual_meas = adc_meas[brdIndex];
	    
	    expect = setVal;
	    	       
	    if(!tester->DLog(testIncr,                //int testINumber, 
			     datastr,                 //const char * testName, 
			     actual_meas,             //double value, 
			     min_limit,               //double minVal, 
			     max_limit,               //double maxVal, 
			     U_V,                     //STI_UNITS units, 
			     brkstr,                //const char * comment, 
			     slot,                    //int slot, 
			     dlog_channel) ){              //int pin, 
	      
	       pin_result = DcvFail;
	       Tst_result  = DcvFail;
	    } else if ( Tst_result != DcvFail )
	       Tst_result = DcvPass;
	    
	    dcv_DisconnectADC(pin, POS_DISCONNECT_ALL, NEG_DISCONNECT_ALL);
//  	    write_int(BPMUCFG,    pin, 0x2000);//clear bit 
 	    write_int(BPMUFSCOMP, pin, 0x4);//clear EF-F bit 
// 	    write_int(BPMUCHDIAG, pin, 0x1000);//clear Con-FS bit 	    
// 	    write_int(BPMUFSCOMP, pin, 0x10);//clear Con_ES-F bit
	 }//for(pin_index)
	 write_int(BDUTRLYCTL, test_pins, 0x3);//set DC coupled mode
      }//test point loop
      serdes_pin_mode(		test_pins,//  const EV_Pgid& pin_def,
	                        EV_SERDES_NO_DM,//  drive_mode,
				EV_SERDES_NO_CM,//ev_RTLS_serdes_cmp_mode compare_mode,
				EV_SERDES_NO_LM,//ev_RTLS_serdes_load_mode load_mode,
				EV_SERDES_VCOM_OFF,
				EV_SERDES_NO_JM);//ev_RTLS_serdes_jitter_mode jitter_mode,
   }  //if (test_pins.NumPins() > 0)
   return(Tst_result);   
}  //PpmuVoltageForceCkVrf

//// *****************end Vcom Test************************************************************
