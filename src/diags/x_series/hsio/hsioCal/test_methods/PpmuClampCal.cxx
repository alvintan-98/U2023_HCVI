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
// Module: PpmuClampCal.cxx
//
// Purpose: Source file for Ppmu Clamp Calibration.
//
// History:
//          2009/12/16 NBG  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#include "PpmuClampCal.hxx"
#include "ppmuCalSupportFuncs.hxx"
#include <dcv_SerdesMeasureAdc.hxx>
#include <HsioSupport.h>

void PpmuVoltageClampCal::setup()
{
}
void PpmuVoltageClampCal::cleanup()
{
}
DcvStatus PpmuVoltageClampCal::Test()
{
	return PpmuVoltageClampCalibration(TestOpt);
}


DcvStatus PpmuVoltageClampCalibration(Opt_struct Opt)
{
   DcvStatus         Tst_result          = DcvNotDone;
   boolean           save_cal_factors    = TRUE;
   float             addGain = 1.0;
   int               pins;
   int               avgs = 10;
   char              datastr[1024];
   char              tmpStr[1024];
   char              testattr[64];
   char              brkstr[1024];
   float             max_limit = 0.0;
   float             min_limit = 0.0;


//    DCV_PlotFile *results = new DCV_PlotFile(Opt.GeneratePlotData);
   UTL_RESOURCE_MANAGER *utl = UTL_RESOURCE_MANAGER::instance();
   
   EV_Pgid      pin;
   
   HsioPinGroupFilter AllPins(Opt.test_pins, 0);
   EV_Pgid      test_pins = AllPins.DlogGroup();
   evPinIterator pinInfoByPin(test_pins);
   
   int32        pinTC  = 0;
   int32        thloop = ev_ts->UserConfig.test_head, loop = 0;   
   int32        channel = 0, brdIndex = 0;
   int32        testIncr = 0;
   
   if ( test_pins.NumPins() > 0 ) {//if (pins>0)      
      
      float   i_range = 6e-3;
      float   i_force = 5e-6;
      
      double adc_meas[MAX_SYS_HSIO_QTY];   //one per card           
      
      float  measValue[2][NUM_CAL_POINTS_ARRAYSIZE][MAX_TESTER_PINS_ARRAYSIZE_HSIO];
      float  expectValue[2][NUM_CAL_POINTS_ARRAYSIZE][MAX_TESTER_PINS_ARRAYSIZE_HSIO];         
      
      EVc_TestResults pin_result;
    
      double  VclampPt[NUM_VCAL_POINTS];
     
      double  Vch_clampPt[NUM_VCAL_POINTS] = {Opt.Vch_low_pt, Opt.Vch_high_pt};
      double  Vcl_clampPt[NUM_VCAL_POINTS] = {Opt.Vcl_low_pt, Opt.Vcl_high_pt};
      
      InitCalData(EVc_PpmuVClamp_Cal, Opt, pin_result);   //initialize and load calfactors
      
      int32 slot = 0, dlog_channel = 0;
      float vch = 0.0, vcl = 0.0;
      
      if ( tr_sp->reset_flag != EVs_RUN_MODE ){  return DcvNotDone; }

      for( int vclamp_hilo = 0; vclamp_hilo < 2; vclamp_hilo++ ){
	 if(vclamp_hilo == 0){ //PPMU Voltage Clamp High
	    sprintf(datastr, "Calibrate PPMU Voltage High Clamp");
	    i_force = 1.0e-3;
	 }else{                //PPMU Voltage Clamp Low
	    sprintf(datastr, "Calibrate PPMU Voltage Low Clamp");
	    i_force = -1.0e-3;
	 }
	 tester->DLogTestSubtitle(datastr);
	 for ( loop = 0; loop < NUM_VCAL_POINTS;  loop++ ) { // Hi/Lo points
	    testIncr++;
	    if(vclamp_hilo == 0){ //PPMU Voltage Clamp High
	       vcl = reg_limits[BPMUVCL].min_limit;
	       vch = VclampPt[loop] = Vch_clampPt[loop];
	       sprintf(datastr, "VClamp High Cal");
	       sprintf(testattr, "VClampHi @ %5.2fV", VclampPt[loop] );
	    }else{                //PPMU Voltage Clamp Low
	       vcl = VclampPt[loop] = Vcl_clampPt[loop];
	       vch = reg_limits[BPMUVCH].max_limit;
	       sprintf(datastr, "VClamp Low Cal");
	       sprintf(testattr, "VClampLo @ %5.2fV", VclampPt[loop] );
	    }
	    

	    pinInfoByPin.Start();
	    for ( pin = pinInfoByPin.Next(); !pinInfoByPin.Done(); pin = pinInfoByPin.Next() ) {
	       if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return DcvNotDone; }
	       
	       pinTC = pin.GetTCResource();
	       utl->GetSlotAndChannel(pinTC, slot, dlog_channel);
	       dlog_channel++;

	       brdIndex = HSIOSupport::ConvertResourceToBoardIndex(pinTC, FALSE);
	       channel = getChanNum(pinTC);
	       	       
	       serdes_current_ppmu(pin,         //pin_def
				   i_force,              //value
				   i_range,              //i_range
				   TR_NO_FLOAT,          //v_range
				   vcl,          //v_lim_lo
				   vch,          //v_lim_hi
				   APPLY,                //ev_RTLS_on_off state
				   10e-3);               //delay		  
	       
 	       write_int(BPMUFSCOMP, pin, 0x5);//set Con_EF-F bit
	       //measure resultant clamped voltage
	       dcv_ConnectADC(pin, POS_CAL_HF, NEG_INSTR_DZ);
	       waitForBpestBusy(pin, (ANY_BUSY|FIFO_NOT_EMPTY));
	       dcv_MeasureADC(pin, adc_meas, 1000, 3e-3);	       
	       
	       expectValue[vclamp_hilo][loop][channel] = VclampPt[loop];	       
	       
	       max_limit =  expectValue[vclamp_hilo][loop][channel] + GetPpmuVClampAcc(expectValue[vclamp_hilo][loop][channel], Opt.Guardband, Opt.ExecutionMode);
	       min_limit =  expectValue[vclamp_hilo][loop][channel] - GetPpmuVClampAcc(expectValue[vclamp_hilo][loop][channel], Opt.Guardband, Opt.ExecutionMode);
	       
	       
	       if ( EVt_CONNECTED_TO_TESTER == FALSE )
		  measValue[vclamp_hilo][loop][channel] = expectValue[vclamp_hilo][loop][channel];// + (channel/100.0);
	       else
		  measValue[vclamp_hilo][loop][channel] = adc_meas[brdIndex];
		
  	       if(vclamp_hilo == 0){ //PPMU Voltage Clamp High
		  sprintf(brkstr, "%s\nPPMU Voltage Clamp High\nslot = %3d  channel = %d\nclamp set value = %6.4f V\nmeasured value  = %6.4f V", testattr, slot, dlog_channel, expectValue[vclamp_hilo][loop][channel], measValue[vclamp_hilo][loop][channel] );
	       }else{                 //PPMU Voltage Clamp Low
		  sprintf(brkstr, "%s\nPPMU Voltage Clamp Low\nslot = %3d  channel = %d\nclamp set value = %6.4f V\nmeasured value  = %6.4f V", testattr, slot, dlog_channel, expectValue[vclamp_hilo][loop][channel], measValue[vclamp_hilo][loop][channel] );
 	       }

	       if(!tester->DLog (testIncr,             //int testINumber, 
				datastr,                 //const char * testName, 
				measValue[vclamp_hilo][loop][channel],  //double value, 
				min_limit,               //double minVal, 
				max_limit,               //double maxVal, 
				U_V,                     //STI_UNITS units, 
				testattr,                //const char * comment, 
				slot,                    //int slot, 
				dlog_channel) ){              //int pin, 

		  if(vclamp_hilo == 0) //PPMU Voltage Clamp High
		     pin_result[loop][channel].ppmuvch = DcvFail;
		  else                 //PPMU Voltage Clamp Low
		     pin_result[loop][channel].ppmuvcl = DcvFail;
		  Tst_result  = DcvFail;
		  } else if ( Tst_result != DcvFail )
		  Tst_result = DcvPass;
	       
// 	       if(vclamp_hilo == 0){ //PPMU Voltage Clamp High
// 		  sprintf(brkstr, "\nPPMU Voltage Clamp High\nchannel = %d\nclamp set value = %6.4f V\nmeasured value  = %6.4f V", dlog_channel, expectValue[vclamp_hilo][loop][channel], measValue[vclamp_hilo][loop][channel] );
// 		  BreakPoint_Levels(!(boolean)pin_result[loop][channel].ppmuvch, brkstr);
// 	       }else{                 //PPMU Voltage Clamp Low
// 		  sprintf(brkstr, "\nPPMU Voltage Clamp Low\nchannel = %d\nclamp set value = %6.4f V\nmeasured value  = %6.4f V", dlog_channel, expectValue[vclamp_hilo][loop][channel], measValue[vclamp_hilo][loop][channel] );
// 		  BreakPoint_Levels(!(boolean)pin_result[loop][channel].ppmuvcl, brkstr);
// 	       }

 	       write_int(BPMUFSCOMP, pin, 0x4);//clear Con_EF-F bit

	       dcv_DisconnectADC(pin, POS_DISCONNECT_ALL, NEG_DISCONNECT_ALL);
 	       write_int(BPMUCFG, pin, 0x800);//disable voltage clamp
	       serdes_current_ppmu(pin, //pin_def
				   TR_NO_FLOAT,  //value
				   TR_NO_FLOAT,  //i_range
				   TR_NO_FLOAT,  //v_range
				   TR_NO_FLOAT,  //v_lim_lo
				   TR_NO_FLOAT,  //v_lim_hi
				   REMOVE,       //ev_RTLS_on_off state
				   10e-3);       //delay		
	    }//pin loop  
	 }//cal point loop
      }//clamp hilo loop

      //---------------------------------------------	    
      // Calculate and load the calibration factors    
      //---------------------------------------------      
      if( Opt.SaveCalfile ){	 

	 max_limit = GetMaxGain();
	 min_limit = GetMinGain();
	 
	 boolean pt_result = FALSE;
	 double gainFactor = 0.0;
	 
	 HsioDCVcalData cal;
	 HsioBoardCalData::ppmuVclamp Vclamps;//calfactors  (Vcl.m_hi.m_gain, Vcl.m_hi.m_offset, Vcl.m_lo.m_gain, Vcl.m_lo.m_offset)

	 pinInfoByPin.Start();
	 for ( pin = pinInfoByPin.Next(); !pinInfoByPin.Done(); pin = pinInfoByPin.Next() ) {
	    for( int vclamp_hilo = 0; vclamp_hilo < 2; vclamp_hilo++ ){
	       if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return DcvNotDone; }
	       
	       pinTC = pin.GetTCResource();
	       channel = getChanNum(pinTC);
	       
	       if(vclamp_hilo == 0) //PPMU Voltage Clamp High
		  pt_result = ( (pin_result[HIGH_PT][channel].ppmuvch == DcvPass) && (pin_result[LOW_PT][channel].ppmuvch == DcvPass) );
	       else                //PPMU Voltage Clamp Low
		  pt_result = ( (pin_result[HIGH_PT][channel].ppmuvcl == DcvPass) && (pin_result[LOW_PT][channel].ppmuvcl == DcvPass) );
	       
	       if ( pt_result ) {
		  if ( EVt_CONNECTED_TO_TESTER == FALSE )
		     gainFactor = 1.1+(channel/100.0);
		  else       	   
		     gainFactor = (expectValue[vclamp_hilo][HIGH_PT][channel] - expectValue[vclamp_hilo][LOW_PT][channel]) / (measValue[vclamp_hilo][HIGH_PT][channel] - measValue[vclamp_hilo][LOW_PT][channel]);
		  
		  if ( Opt.resetCalFactors ) {
		     if ( EVt_CONNECTED_TO_TESTER == FALSE ){
			Vclamps.m_hi.m_gain   = Vclamps.m_lo.m_gain   = 1.01 + (channel/1000.0);
			Vclamps.m_hi.m_offset = Vclamps.m_lo.m_offset = 0.01 + (channel/1000.0);
		     }else{
			if(vclamp_hilo == 0){ //PPMU Voltage Clamp High
			   Vclamps.m_hi.m_gain = gainFactor;
			   Vclamps.m_hi.m_offset = (expectValue[vclamp_hilo][HIGH_PT][channel] - (gainFactor * measValue[vclamp_hilo][HIGH_PT][channel]) );
			} else {              //PPMU Voltage Clamp Low
			   Vclamps.m_lo.m_gain = gainFactor;
			   Vclamps.m_lo.m_offset = (expectValue[vclamp_hilo][HIGH_PT][channel] - (gainFactor * measValue[vclamp_hilo][HIGH_PT][channel]) );    
			}
		     }
		  } else {
		     addGain = gainFactor;
		     if(vclamp_hilo == 0){ //PPMU Voltage Clamp High
			Vclamps.m_hi.m_gain *= addGain;
			Vclamps.m_hi.m_offset += (expectValue[vclamp_hilo][HIGH_PT][channel] - (addGain * measValue[vclamp_hilo][HIGH_PT][channel]) );
		     } else {              //PPMU Voltage Clamp Low
			Vclamps.m_lo.m_gain *= addGain;
			Vclamps.m_hi.m_offset += (expectValue[vclamp_hilo][HIGH_PT][channel] - (addGain * measValue[vclamp_hilo][HIGH_PT][channel]) );
		     }
		  }
	       }
	    }//hilo loop
	    Vclamps.SetHardware(pinTC); // write hardware
	    cal.SetXML(pin, Vclamps);
	 }//pin loop
      }//save calfactors
   }//if (pins>0)  
//    if (results != NULL) delete results;
   return(Tst_result);   
}//end PPMU Voltage Clamp Calibration

//
// the original plan was to leave the Current Clamps with default calibration.  When we tried it there were 20%
// errors.  Estimating the gain from measurements from FI and MI should improve on that enough to verify withing 20%
// test limits.
// 
void  EstimateIClamps (EV_Pgid pgrp)
{
    HsioPinGroupFilter filt(pgrp, 0);
    EV_Pgid pin;
    evPinIterator pinInfo(filt.DlogGroup());

    for (pin = pinInfo.Next(); !pinInfo.Done(); pin = pinInfo.Next()) 
    {
        HsioDCVcalData cal;
        HsioBoardCalData::ppmuIclamp  Icl;
        HsioBoardCalData::ppmuFI      FI ;
        HsioBoardCalData::ppmuMI      MI ;

        cal.GetXML(pin, FI);
        cal.GetXML(pin, MI);
        Icl.m_32ma.m_hi.m_gain 
            = (FI.m_32ma.m_neg.m_gain + FI.m_8ma.m_neg.m_gain + FI.m_32ma.m_pos.m_gain + FI.m_8ma.m_pos.m_gain)
            / (MI.m_32ma.m_neg.m_gain + MI.m_8ma.m_neg.m_gain + MI.m_32ma.m_pos.m_gain + MI.m_8ma.m_pos.m_gain);
        Icl.m_32ma.m_lo = Icl.m_32ma.m_hi;
        Icl.m_8ma = Icl.m_32ma;
        cal.SetXML(pin, Icl);
    }
}

//**************************************************************************************************************************************************************************          
/////////////////////////////////////////////////////////////////////////////////

void PpmuCurrentClampCal::setup()
{
}
void PpmuCurrentClampCal::cleanup()
{
}
DcvStatus PpmuCurrentClampCal::Test()
{
   return PpmuCurrentClampCalibration(TestOpt);
}
double iclamp_volts (double current)
{
    return current < 0.0 ? -1.2 : 3.5;
}
double iclamp_range (double current)
{
    return fabs (current) / 1.5;
}
void drive_iclamp_pin (EV_Pgid pin, double current)
{
    double 
        voltage = iclamp_volts (current);

    serdes_voltage_ppmu(pin,           //pgid
                        voltage,  //value
                        voltage,  //v_range
                        iclamp_range (current),        //i_range
                        TR_NO_FLOAT,   //high_limit
                        TR_NO_FLOAT,   //low_limit
                        APPLY,         //ev_RTLS_on_off_state 
                        3.0e-3);       //delay
    write_int(BPMUCFG, pin, 0x20);  //Kelvin before the current sense resistor
    waitForBpestBusy(pin, (ANY_BUSY|FIFO_NOT_EMPTY));
}
void float_iclamp_pin (EV_Pgid pin)
{
    serdes_voltage_ppmu(pin,     //pgid
                     TR_NO_FLOAT,   //value
                     TR_NO_FLOAT,   //v_range
                     TR_NO_FLOAT,   //i_range
                     TR_NO_FLOAT,   //high_limit
                     TR_NO_FLOAT,   //low_limit
                     REMOVE,        //ev_RTLS_on_off_state 
                     3.0e-3);       //delay
    waitForBpestBusy(pin, (ANY_BUSY|FIFO_NOT_EMPTY));
}
void pin_current(EV_Pgid tpin_s, double expectValue, double tolerance, DcvStatus &Tst_result, int32 testIncr, const char *datastr, const char *testattr, DCV_PlotFile &results)
{
    double tpin_voltage = iclamp_volts (expectValue);
    const int avgs = 1000;
    char brkstr[1024];

    write_int(BPMUCFG, tpin_s, 0xC000);//enable iclamp
    drive_iclamp_pin(tpin_s, expectValue);
    waitForBpestBusy(tpin_s, (ANY_BUSY|FIFO_NOT_EMPTY));

    double measValue = measure_serdes_current_ppmuV2 (tpin_s,//pgid
                                             iclamp_range (expectValue),    //i_range
                                             avgs,    //averages
                                             OO_NC,   //ev_RTLS_on_off_state
                                             PARALLEL,   //ev_RTLS_meas_method method
                                             10.0e-3);  //delay

    if ( EVt_CONNECTED_TO_TESTER == FALSE )
       measValue = expectValue;

    int32 slot, dlog_channel, pinTC, channel;
    UTL_RESOURCE_MANAGER *utl = UTL_RESOURCE_MANAGER::instance();

    pinTC = tpin_s.GetTCResource();
    utl->GetSlotAndChannel(pinTC, slot, dlog_channel);
    ++dlog_channel; // the pins should be 1 based
    channel = getChanNum(pinTC);

    results.data[(expectValue > 0.0)?0:1][channel] = measValue;
    results.expected[(expectValue > 0.0)?0:1][(fabs(expectValue)>20.0e-3)?0:1] = expectValue;
    results.pin_passed[channel] = TRUE;

    sprintf(brkstr, "%s\nPPMU Current Clamp\nslot = %3d  channel = %d\nClamp Set value = %6.4f A\nmeasured value  = %6.4f A", testattr, slot, dlog_channel, expectValue, measValue );

    BOOL good = tester->DLog (testIncr,        //int testINumber, 
                      datastr,                 //const char * testName, 
                      measValue,               //double value, 
                      expectValue - tolerance, //double minVal, 
                      expectValue + tolerance, //double maxVal, 
                      U_A,                     //STI_UNITS units, 
                      brkstr,                //const char * comment, 
                      slot,                    //int slot, 
                      dlog_channel);
    if (!good){
       Tst_result  = DcvFail;
       results.pin_passed[channel] = FALSE;
    }
    drive_iclamp_pin(tpin_s, -expectValue);
    // float_iclamp_pin (tpin_s);
    write_int(BPMUCFG, tpin_s, 0x8000); //disable iclamp
    waitForBpestBusy(tpin_s, (ANY_BUSY|FIFO_NOT_EMPTY));
}	   
//**************************************************************************************************************************************************************************          
//// ***********************
////  PPMU I Clamp Cal	   
//// ***********************
DcvStatus PpmuCurrentClampCalibration(Opt_struct Opt)
{

   HsioPinGroupFilter AllPins(Opt.test_pins, 0);
   EV_Pgid   test_pins      = AllPins.DlogGroup();
   DcvStatus Tst_result     = DcvPass;
   char      datastr[1024];
   char      tmpStr[1024];
   char      testattr[64];
   int32     testIncr       = 0;
   int32     pinTC          = 0;
   int32     iclamp_hilo    = 0;
   int       bpmuadc_index  = 0;
   int       bpmuadc_start  = EV_BP_ADCIM7;
   int       bpmuadc_stop   = EV_BP_ADCIM6;
   
   if(Opt.Enable_Current_Clamp_RngA)  bpmuadc_start = EV_BP_ADCIM7;
   else  bpmuadc_start = EV_BP_ADCIM6;
   if(Opt.Enable_Current_Clamp_RngB)  bpmuadc_stop = EV_BP_ADCIM6;
   else  bpmuadc_stop = EV_BP_ADCIM7;

   if ( test_pins.NumPins() > 1 ) {//if (pins>1)      
      

      char        i_range_str[EV_BPMUADC_MAX_INDEX][1024];
       
      sprintf(i_range_str[EV_BP_ADCIM7-EV_BP_ADCIM7], "RangeA");
      sprintf(i_range_str[EV_BP_ADCIM6-EV_BP_ADCIM7], "RangeB");
      
      double  setVal = 0.0;
      double  measValue[2][EV_BPMUADC_MAX_INDEX-EV_BP_ADCIM7][MAX_TESTER_PINS_ARRAYSIZE_HSIO];
      double  expectValue[2][EV_BPMUADC_MAX_INDEX-EV_BP_ADCIM7];     
      EVc_TestResults pin_result;

      UTL_RESOURCE_MANAGER *utl = UTL_RESOURCE_MANAGER::instance();
      
      EV_Pgid fpins, tpins, fpin_s, tpin_s;
      //boolean fpin_tested[MAX_SYS_HSIO_QTY];
      HsioPinGroupFilter OnePerSlot(test_pins, 5);
      
      fpins = OnePerSlot.DlogGroup();//contains first pin on each hsio board

//       DCV_PlotFile *results = new DCV_PlotFile(Opt.GeneratePlotData);
      
      InitCalData(EVc_PpmuIClamp_Cal, Opt, pin_result);   //initialize and default calfactors

      evPinIterator pinInfo_fpins(fpins);
      evPinIterator pinInfo_tpins(test_pins);


   
      for ( bpmuadc_index = bpmuadc_start; bpmuadc_index <= bpmuadc_stop; bpmuadc_index++ ) { // i range loop
	 int range_idx = bpmuadc_index - EV_BP_ADCIM7;//0(high range) or 1(low range)

// 	 results->SetFileName(i_range_str[bpmuadc_index]);

	 //	    Current clamps are to be a fixed value(not user programmable)
	 for ( iclamp_hilo = 0; iclamp_hilo < 2;  iclamp_hilo++ ) { //hi or low clamp
	    testIncr++;

// 	    DCV_PlotFile *results = new DCV_PlotFile(Opt.GeneratePlotData);

	    /*for( int ii = 0; ii < MAX_SYS_HSIO_QTY; ii++ )//initialize status
	       fpin_tested[ii] = FALSE;*/
	    if( iclamp_hilo == 0 )  snprintf(datastr, sizeof(datastr), "PPMU Current Clamp High %s", i_range_str[range_idx]);
	    else	     snprintf(datastr, sizeof(datastr), "PPMU Current Clamp Low %s", i_range_str[range_idx]);
	    tester->DLogTestSubtitle(datastr);	    
	    Opt.results.SetFileName(i_range_str[range_idx]);
	    
	    //   part 1:
	    //   PPMU FV with first channel on each card under test connected to cal bus.
	    //   PPMU FV with !first channels(one at a time), measure current with first channels.
	    
	    //   part 2:
	    //   PPMU FV with !first channel on each card under test connected to cal bus.
	    //   PPMU FV with first channel, measure current with !first channel. 
	    
	    //double irange = 0.0;
	    
	    if( bpmuadc_index == EV_BP_ADCIM7){
	       //irange = 20.0e-3;
	       if( iclamp_hilo == 0 )  setVal =  40.0e-3;
	       else             setVal = -40.0e-3;
	    }
	    else if( bpmuadc_index == EV_BP_ADCIM6){
	       //irange = 5.0e-3;
	       if( iclamp_hilo == 0 )  setVal =  10.0e-3;
	       else                    setVal = -10.0e-3;
	    }
	  
	    double fpin_voltage = iclamp_volts (-setVal);
	    double tpin_voltage = iclamp_volts ( setVal);
	    
	    double tolerance = GetPpmuIClampAcc(setVal, (evR_BPMUADC_enum)bpmuadc_index, Opt.Guardband, Opt.ExecutionMode);
	    
	    sprintf(datastr, "IClamp");
	    if (fabs(setVal) < 1.0e-3)
	       sprintf(testattr, "IClamp @ %6.2f uA ", (setVal*1.0e6));
	    else
	       sprintf(testattr, "IClamp @ %6.2f mA ", (setVal*1.0e3));
	    
	    
	    pinInfo_fpins.Start();
	    for ( fpin_s = pinInfo_fpins.Next(); !pinInfo_fpins.Done(); fpin_s = pinInfo_fpins.Next() ) {
	       
	       int32 bslot, pslot, dlog_channel = 0, got = 0;
	       EV_Pgid prev, cur, next;
	       
	       drive_iclamp_pin(test_pins, -setVal);
	       
	       // (loop through tpins, measuring with fpins)
	       write_int(BPMUFSCOMP, fpin_s, 0x5);//connect to EXT_FORCE
	       utl->GetSlotAndChannel(fpin_s.GetTCResource(), bslot, dlog_channel);
	       pinInfo_tpins.Start();
	       for ( tpin_s = pinInfo_tpins.Next(); !pinInfo_tpins.Done(); tpin_s = pinInfo_tpins.Next() ) {
		  pinTC = tpin_s.GetTCResource();
		  utl->GetSlotAndChannel(pinTC, pslot, dlog_channel);
//  		  channel = getChanNum(pinTC);

		  if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return DcvNotDone; }
		  if(bslot == pslot) {
		     switch (++got){
		     case 1:
			prev = tpin_s;
			break;
		     case 2:
			cur = tpin_s;
		      break;
		     case 3:
			next = tpin_s;
			write_int(BPMUFSCOMP, prev, 0x5); //connect to EXT_FORCE
			write_int(BPMUFSCOMP, cur,  0x5);
			write_int(BPMUFSCOMP, next, 0x5);
			pin_current(prev, setVal, tolerance, Tst_result, testIncr, datastr, testattr, Opt.results);
			pin_current(cur, setVal, tolerance, Tst_result, testIncr, datastr, testattr, Opt.results);
			break;
		     case 4:
			--got;
			write_int(BPMUFSCOMP, prev, 0x4); //disconnect from EXT_FORCE
			write_int(BPMUFSCOMP, tpin_s, 0x5); // connect
			prev = cur;
			cur = next;
			next = tpin_s;
			pin_current(cur, setVal, tolerance, Tst_result, testIncr, datastr, testattr, Opt.results);
			break;
		     }
		}
		  
	       }//tpin loop
	       if (3 == got){
		  pin_current(next, setVal, tolerance, Tst_result, testIncr, datastr, testattr, Opt.results);
		  write_int(BPMUFSCOMP, prev, 0x4); // disconnect from EXT_FORCE
		  write_int(BPMUFSCOMP, cur,  0x4);      
		  write_int(BPMUFSCOMP, next, 0x4);
	       }
	       else if (DcvPass == Tst_result)
		  Tst_result = DcvNotDone;
	       // write_int(BPMUFSCOMP, fpin_s, 0x4);//disconnect from EXT_FORCE

	    }//fpin loop  

	    int pslot = 0, dlog_channel = 0, channel = 0;
	    pinInfo_tpins.Start();
	    
	    expectValue[iclamp_hilo][range_idx] = setVal;
	    
	    for ( tpin_s = pinInfo_tpins.Next(); !pinInfo_tpins.Done(); tpin_s = pinInfo_tpins.Next() ) {
	       pinTC = tpin_s.GetTCResource();
	       utl->GetSlotAndChannel(pinTC, pslot, dlog_channel);
	       channel = getChanNum(pinTC);

	       if(iclamp_hilo == 0) //PPMU Voltage Clamp High
		  pin_result[range_idx][channel].ppmuich[iclamp_hilo] = (Opt.results.pin_passed[channel] == TRUE) ? DcvPass : DcvFail;
	       else                 //PPMU Voltage Clamp Low
		  pin_result[range_idx][channel].ppmuicl[iclamp_hilo] = (Opt.results.pin_passed[channel] == TRUE) ? DcvPass : DcvFail;
	       
	       measValue[iclamp_hilo][range_idx][channel] = Opt.results.data[iclamp_hilo][channel];
	    }

	    float_iclamp_pin(test_pins);
	    
	 }  //high/low clamp loop
      } // i range loop


      //---------------------------------------------	    
      // Calculate and load the calibration factors    
      //---------------------------------------------      

      if( Opt.SaveCalfile ){	 
	 double gainFactor = 0.0;
	 
	 boolean pt_result = FALSE;
	 int channel = 0;
	 
	 HsioDCVcalData cal;
	 HsioBoardCalData::ppmuIclamp Iclamps;//calfactors  (Iclamps.m_32ma.m_hi.m_offset, Iclamps.m_32ma.m_lo.m_offset)
	 //                                                 (Iclamps.m_8ma.m_hi.m_offset,  Iclamps.m_8ma.m_lo.m_offset)
	 pinInfo_tpins.Start();
	 for ( tpin_s = pinInfo_tpins.Next(); !pinInfo_tpins.Done(); tpin_s = pinInfo_tpins.Next() ) {
	    cal.GetXML(tpin_s, Iclamps );
	    for( int iclamp_hilo = 0; iclamp_hilo < 2; iclamp_hilo++ ){
	       if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return DcvNotDone; }
	       
	       pinTC = tpin_s.GetTCResource();
 	       channel = getChanNum(pinTC);
	       float mult = 3.4;//multiplier due to incorrect rdbu bit weights.
	       for ( bpmuadc_index = bpmuadc_start; bpmuadc_index <= bpmuadc_stop; bpmuadc_index++ ) { // i range loop
		  int range_idx = bpmuadc_index - EV_BP_ADCIM7;//0(high range) or 1(low range)
		  if(iclamp_hilo == 0) //PPMU Voltage Clamp High
		     pt_result = (pin_result[range_idx][channel].ppmuich[iclamp_hilo] == DcvPass);// && (pin_result[range_idx][iclamp_hilo][pinTC].ppmuich[iclamp_hilo] == DcvPass) );
		  else                //PPMU Voltage Clamp Low
		     pt_result = (pin_result[range_idx][channel].ppmuicl[iclamp_hilo] == DcvPass);// && (pin_result[range_idx][iclamp_hilo][pinTC].ppmuicl[iclamp_hilo] == DcvPass) );
		     
		  if ( pt_result ) {
		     if ( EVt_CONNECTED_TO_TESTER == FALSE ){
			
			if( bpmuadc_index == EV_BP_ADCIM7)
			   Iclamps.m_32ma.m_hi.m_offset = Iclamps.m_32ma.m_lo.m_offset = 0.01 + (channel/1000.0);
			else
			   Iclamps.m_8ma.m_hi.m_offset  = Iclamps.m_8ma.m_lo.m_offset  = 0.01 + (channel/1000.0);
		     }else{
			if(iclamp_hilo == 0){ //PPMU Voltage Clamp High
			   if( bpmuadc_index == EV_BP_ADCIM7)
			      Iclamps.m_32ma.m_hi.m_offset = (expectValue[iclamp_hilo][range_idx] -  measValue[iclamp_hilo][range_idx][channel] )/mult;
			   else
			      Iclamps.m_8ma.m_hi.m_offset  = (expectValue[iclamp_hilo][range_idx] -  measValue[iclamp_hilo][range_idx][channel] )/mult;
			} else {              //PPMU Voltage Clamp Low
			   if( bpmuadc_index == EV_BP_ADCIM7)
			      Iclamps.m_32ma.m_lo.m_offset = (expectValue[iclamp_hilo][range_idx] -  measValue[iclamp_hilo][range_idx][channel] )/mult;    
			   else
			      Iclamps.m_8ma.m_lo.m_offset  = (expectValue[iclamp_hilo][range_idx] -  measValue[iclamp_hilo][range_idx][channel] )/mult;    
			}
		     }
		  }
	       }//range loop
	    }//hilo loop
	    Iclamps.SetHardware(pinTC); // write hardware
	    cal.SetXML(tpin_s, Iclamps);
	 }//pin loop
      }//save calfactors
  
//       if (results != NULL) delete results;
   }//if(no pins selected)
   return(Tst_result);   
}
