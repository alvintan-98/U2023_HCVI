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
// Module: PpmuCurrentCkVrf.cxx
//
// Purpose: Source file for Ppmu Current Checker and Verify.
//
// History:
//          2010/03/08 NBG  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#include "PpmuCurrentCkVrf.hxx"
#include <dcv_SerdesMeasureAdc.hxx>
#include <HsioSupport.h>


//////////////////////////////////////////////
//                                          //
//            PPMU Force Current            //
//                                          //
//////////////////////////////////////////////

void PpmuFICkVrf::setup()
{
}
void PpmuFICkVrf::cleanup()
{
}
DcvStatus PpmuFICkVrf::Test()
{
   return PpmuCurrentForceCkVrf(TestOpt);
}


DcvStatus PpmuCurrentForceCkVrf(Opt_struct Opt)
{
   DcvStatus      Tst_result          = DcvNotDone;
   DcvStatus      pin_result          = DcvNotDone;
   int            pins;
   int            avgs           = 10;
   char           datastr[1024];
   char           tmpStr[1024];
   char           brkstr[1024];
   char           testattr[64];
   float          max_limit      = 0.0;
   float          min_limit      = 0.0;

   UTL_RESOURCE_MANAGER *utl = UTL_RESOURCE_MANAGER::instance();

   EV_Pgid      pin;
   EV_Pgid      test_pins = Opt.test_pins;
   evPinIterator pinInfoByPin(test_pins);
   
   int32        testIncr = 0;
   int32        pinTC  = 0;
   int32        thloop = ev_ts->UserConfig.test_head, loop = 0;   

   int          pin_index      = 0;
   int          board_index    = 0;
   int          bpmuif_index = 0;
   int          bpmuif_start = 0;
   int          bpmuif_stop  = 0;
   
   
   if ( test_pins.NumPins() > 0 ) {//if (pins>0)      
      int32  slot = 0, brdIndex = 0, dlog_channel = 0;



      double BPMUIF_pt;//[EV_BP_MAX_INDEX][NUM_ICAL_POINTS];
      
      double ppmu_resistor = 1.0;
      double ppmu_res_nom  = 1.0;
      double voltageForce  = 0.0;
      
      double   i_range[EV_BP_MAX_INDEX];
      char     i_range_str[EV_BP_MAX_INDEX][1024];
      
      double adc_meas[MAX_SYS_HSIO_QTY];   //one per card           

      double  measValue;//[EV_BP_MAX_INDEX][NUM_ICAL_POINTS][MAX_TESTER_PINS_ARRAYSIZE_HSIO];
      double  expectValue;//[EV_BP_MAX_INDEX][NUM_ICAL_POINTS][MAX_TESTER_PINS_ARRAYSIZE_HSIO];      
      
      
      if(Opt.Enable_ForceCurrent_RngA)  bpmuif_start = EV_BP_IR7;
      else  bpmuif_start = EV_BP_IR6;
      if(Opt.Enable_ForceCurrent_RngB)  bpmuif_stop = EV_BP_IR6;
      else  bpmuif_stop  = EV_BP_IR7;

      
      sprintf(i_range_str[EV_BP_IR7], "Range A");
      sprintf(i_range_str[EV_BP_IR6], "Range B");
            
      double  start_pt = 0.0;
      double  stop_pt  = 0.0;
      double  setVal = 0.0, step = 0.0;
      int32   numPts = 0;
      
      for ( bpmuif_index = bpmuif_start; bpmuif_index <= bpmuif_stop; bpmuif_index++ )
	 i_range[bpmuif_index] = reg_limits[BPMUIF+bpmuif_index].max_limit * 0.45;

            
      for ( bpmuif_index = bpmuif_start; bpmuif_index <= bpmuif_stop; bpmuif_index++ ) {
	 snprintf(datastr, sizeof(datastr), "PPMU Current Force %s", i_range_str[bpmuif_index]);
	 tester->DLogTestSubtitle(datastr);
	 
	 if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return DcvNotDone; }	 	 
		  if( bpmuif_index == EV_BP_IR7){
		     start_pt = Opt.FI_rangeA_high_pt;
		     stop_pt  = Opt.FI_rangeA_low_pt;
		     numPts   = Opt.FI_rangeA_num_pts;
		  }else if( bpmuif_index == EV_BP_IR6){
		     start_pt = Opt.FI_rangeB_high_pt;
		     stop_pt  = Opt.FI_rangeB_low_pt;
		     numPts   = Opt.FI_rangeB_num_pts;
		  }	 
	 for ( loop = 0; loop < numPts;  loop++ ) {
	    testIncr++;
	    pinInfoByPin.Start();
	    for ( pin = pinInfoByPin.Next(); !pinInfoByPin.Done(); pin = pinInfoByPin.Next() ) {
	       if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return DcvNotDone; }
	       pin_result = DcvPass;
		     
 	       pinTC = pin.GetTCResource();
	       utl->GetSlotAndChannel(pinTC, slot, dlog_channel);
         dlog_channel++; // the pins should be 1 based
	       brdIndex = HSIOSupport::ConvertResourceToBoardIndex(pinTC, FALSE);
	       if ( numPts > 1 )
		  step = ((stop_pt - start_pt) / (numPts - 1));
	       else step   = 0; 
	       
	       setVal = start_pt + step * loop;


	       sprintf(datastr, "FI");
	       if(fabs(setVal) < 1.0e-3)
		  sprintf(testattr, "FI @ %6.2fuA ", (setVal*1.0e6));
	       else
		  sprintf(testattr, "FI @ %6.2fmA", (setVal*1.0e3));	       	       
		  

	       ///////////////detemine if expected value is positive or negative to use proper method/////////////	       

	       if( setVal < 0.0 ){//Neg Current - connect res_neg to 2.5V ref; measure V on each side of the resistor with adc; calculate actual I
		  if( bpmuif_index == EV_BP_IR7){
		     write_int(BCALRLYCTL, pin, ((0x63<<9) | 0x30));//F3 S3, VREF25
		     ppmu_res_nom = DCV_R7_RES;
		     ppmu_resistor = Opt.r32ma_cal_res[brdIndex];  //calibrated Rng A resistor;
		  }else if( bpmuif_index == EV_BP_IR6){
		     write_int(BCALRLYCTL, pin, ((0xA5<<8) | 0x30));//F8 S8, VREF25
		     ppmu_res_nom = DCV_R6_RES;
		     ppmu_resistor = Opt.r8ma_cal_res[brdIndex];  //calibrated Rng B resistor;
		  }
	       }else{ //Pos Current - connect res_neg to GND
		  if( bpmuif_index == EV_BP_IR7){
		     write_int(BCALRLYCTL, pin, ((0x63<<9) | 0x20));//F3 S3, GND
		     ppmu_res_nom = DCV_R7_RES;
		     ppmu_resistor = Opt.r32ma_cal_res[brdIndex];  //calibrated Rng A resistor;
		  }else if( bpmuif_index == EV_BP_IR6){
		     write_int(BCALRLYCTL, pin, ((0xA5<<8) | 0x20));//F8 S8, GND
		     ppmu_res_nom = DCV_R6_RES;
		     ppmu_resistor = Opt.r8ma_cal_res[brdIndex];  //calibrated Rng B resistor;
		  }
 	       }
	       
	       serdes_current_ppmu(pin,                           //pin_def
				   setVal + 1 / 6.02e23,          //value avoiding voltmeter mode
				   i_range[bpmuif_index],         //i_range
				   TR_NO_FLOAT,                   //v_range
				   TR_NO_FLOAT,                   //v_lim_lo
				   TR_NO_FLOAT,                   //v_lim_hi
				   APPLY,                         //ev_RTLS_on_off state
				   10e-3);                        //delay		  
	       
	       write_int(BPMUCFG,    pin, (0x2 << 2) | (0x2 << 10));//set MV for ADC disable voltage clamps
	       write_int(BPMUFSCOMP, pin, 0x5);//set Con_EF_F bits
	       waitForBpestBusy(pin, (ANY_BUSY|FIFO_NOT_EMPTY));

	       //measure voltage across load resistor
	       dcv_ConnectADC(pin, POS_CAL_HS, NEG_CAL_LS);
	       dcv_MeasureADC(pin, adc_meas, 1000, 3.0e-3);//measure voltage on high-side of resistor
	       sprintf(brkstr, "%s\nPPMU Current Force\nMeasure voltage on high-side of resistor with ADC\nslot = %3d  channel = %d\nforced current   = %6.4f A\nmeasured voltage = %6.4f V", testattr, slot, dlog_channel, setVal, adc_meas[brdIndex] );
	       BreakPoint_Levels(TRUE, brkstr);

	       measValue = adc_meas[brdIndex];

	       if(bpmuif_index == EV_BP_IR7){ 
		  write_int(BCALRLYCTL, pin, (0x5<<8));}//F3 S8
	       else if(bpmuif_index == EV_BP_IR6){ write_int(BCALRLYCTL, pin, (0x6<<8)); }//F8 S3
	       waitForBpestBusy(pin, (ANY_BUSY|FIFO_NOT_EMPTY));
	       dcv_MeasureADC(pin, adc_meas, 1000, 3.0e-3);//measure voltage on low-side of resistor
	       sprintf(brkstr, "%s\nPPMU Current Force\nMeasure voltage on low-side of resistor with ADC\nslot = %3d  channel = %d\nforced current   = %6.4f A\nmeasured voltage = %6.4f V", testattr, slot, dlog_channel, setVal, adc_meas[brdIndex] );
	       BreakPoint_Levels(TRUE, brkstr);
	       
	       measValue -= adc_meas[brdIndex];
		  		       
	       max_limit =  setVal + GetPpmuForceAcc(setVal, (evR_BPMUIF_enum)(bpmuif_index), Opt.Guardband, Opt.ExecutionMode);
	       min_limit =  setVal - GetPpmuForceAcc(setVal, (evR_BPMUIF_enum)(bpmuif_index), Opt.Guardband, Opt.ExecutionMode);
		     
		     
	       if ( EVt_CONNECTED_TO_TESTER == FALSE )
		  measValue = setVal;
	       else
		  measValue = measValue / ppmu_resistor; 
 	       sprintf(brkstr, "%s\nPPMU Current Force\nslot = %3d  channel = %d\nforced value   = %6.4f A\nmeasured value = %6.4f A", testattr, slot, dlog_channel, setVal, measValue );
		     
	       if(!tester->DLog (testIncr,     //int testINumber, 
				 datastr,      //const char * testName, 
				 measValue,    //double value, 
				 min_limit,    //double minVal, 
				 max_limit,    //double maxVal, 
				 U_A,          //STI_UNITS units, 
				 brkstr,     //const char * comment, 
				 slot,         //int slot, 
				 dlog_channel) ){   //int pin, 
		  
		  pin_result = DcvFail;
		  Tst_result  = DcvFail;
	       } else if ( Tst_result != DcvFail )
		  Tst_result = DcvPass;
	       
	       dcv_DisconnectADC(pin, POS_DISCONNECT_ALL, NEG_DISCONNECT_ALL);
	       serdes_current_ppmu(pin,          //pin_def
				   TR_NO_FLOAT,  //value
				   TR_NO_FLOAT,  //i_range
				   TR_NO_FLOAT,  //v_range
				   TR_NO_FLOAT,  //v_lim_lo
				   TR_NO_FLOAT,  //v_lim_hi
				   REMOVE,       //ev_RTLS_on_off state
				   10e-3);       //delay		
	       
	       write_int(BCALRLYCTL, pin, 0x8420);//disconnect cal resistors		  
	       write_int(BPMUFSCOMP, pin, 0x54);//clear bits 
	       write_int(BPMUCFG,    pin, 0x20AA);//clear bits 
	    }//pin loop
	 }  //cal point loop
      } //for(bpmuif_index)
   }//end PPMU FI 
   return(Tst_result);   
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////
//                                          //
//            PPMU Measure Current          //
//                                          //
//////////////////////////////////////////////

void PpmuMICkVrf::setup()
{
}
void PpmuMICkVrf::cleanup()
{
}
DcvStatus PpmuMICkVrf::Test()
{
   return PpmuCurrentMeasureCkVrf(TestOpt);  
}


DcvStatus PpmuCurrentMeasureCkVrf(Opt_struct Opt)
{
   DcvStatus    Tst_result          = DcvNotDone;
   DcvStatus    pin_result          = DcvNotDone;

   char         datastr[1024];
   char         brkstr[1024];
   char         tmpStr[1024];
   char         testattr[64];

   float        max_limit = 0.0;
   float        min_limit = 0.0;

   EV_Pgid      pin;
   EV_Pgid      test_pins = Opt.test_pins;// AllPins.DlogGroup();
   evPinIterator pinInfoByPin(Opt.test_pins);

   int32        testIncr = 0;
   int32        pinTC  = 0;
   int32        thloop = ev_ts->UserConfig.test_head, loop = 0;   

   int          pins      = 0;
   int          pin_index = 0;
   int          avgs      = 1000;

   int          bpmuadc_index   = 0;
   int          bpmuadc_start   = 0;
   int          bpmuadc_stop    = 0;

   double       forceVoltage   = 0.0;


   if ( test_pins.NumPins() > 0 ) {//if (pins>0)      
            
      float ppmu_resistor = 1.0;
      float ppmu_res_nom  = 1.0;
      float res_tol       = 0.0;
      float voltageForce  = 0.0;

      float   i_range[EV_BPMUADC_MAX_INDEX];
      char    i_range_str[EV_BPMUADC_MAX_INDEX][1024];
      
      ev_multi_float  ppmu_meas;
      double  adc_meas[MAX_SYS_HSIO_QTY];   //one per card           
      
      float  measValue;
      float  expectValue;      
      
       if(Opt.Enable_MeasureCurrent_RngA)  bpmuadc_start = EV_BP_ADCIM7;
       else  bpmuadc_start = EV_BP_ADCIM6;
       if(Opt.Enable_MeasureCurrent_RngB)  bpmuadc_stop = EV_BP_ADCIM6;
       else  bpmuadc_stop = EV_BP_ADCIM7;
       if(Opt.Enable_MeasureCurrent_RngC) {
          bpmuadc_start = EV_BP_ADCIM1;
          bpmuadc_stop = EV_BP_ADCIM1;
       }

      sprintf(i_range_str[EV_BP_ADCIM7], "Range A");
      sprintf(i_range_str[EV_BP_ADCIM6], "Range B");
      sprintf(i_range_str[EV_BP_ADCIM1], "Range C");

      for ( bpmuadc_index = bpmuadc_start; bpmuadc_index <= bpmuadc_stop; bpmuadc_index++ )
	 i_range[bpmuadc_index] = reg_limits[BPMUIF+bpmuadc_index-1].max_limit * 0.95;
            
      double  start_pt = 0.0;
      double  stop_pt  = 0.0;
      double  setVal = 0.0, step = 0.0;
      int32   numPts = 0;
     
      UTL_RESOURCE_MANAGER *utl = UTL_RESOURCE_MANAGER::instance();
     
//**************************************************************************************************************************************************************************          
	   
//// ***********************
////  PPMU IM CK/VRF	   
//// ***********************

      double shift_val = 0.0;
	 
      for ( bpmuadc_index = bpmuadc_start; bpmuadc_index <= bpmuadc_stop; bpmuadc_index++ ) { //range loop
	 snprintf(datastr, sizeof(datastr), "PPMU Current Measure %s", i_range_str[bpmuadc_index]);
	 tester->DLogTestSubtitle(datastr);
	 
	 int32 slot = 0, dlog_channel = 0, brdIndex = 0;
	 float fvDelay  = 10.0e-3;

	 if( bpmuadc_index == EV_BP_ADCIM7){
	    start_pt = Opt.MI_rangeA_high_pt;
	    stop_pt  = Opt.MI_rangeA_low_pt;
	    numPts   = Opt.MI_rangeA_num_pts;
	 }else if( bpmuadc_index == EV_BP_ADCIM6){
	    start_pt = Opt.MI_rangeB_high_pt;
	    stop_pt  = Opt.MI_rangeB_low_pt;
	    numPts   = Opt.MI_rangeB_num_pts;
	 }else if( bpmuadc_index == EV_BP_ADCIM1){
	    start_pt = Opt.MI_rangeC_high_pt;
	    stop_pt  = Opt.MI_rangeC_low_pt;
	    numPts   = Opt.MI_rangeC_num_pts;
	 }
 	 
	 for ( loop = 0; loop < numPts;  loop++ ) { 
	    testIncr++;
	    pinInfoByPin.Start();
	    for ( pin = pinInfoByPin.Next(); !pinInfoByPin.Done(); pin = pinInfoByPin.Next() ) {
	       pin_result = DcvPass;
	       pinTC = pin.GetTCResource();
	       utl->GetSlotAndChannel(pinTC, slot, dlog_channel);
         dlog_channel++; // the pins should be 1 based

	       brdIndex = HSIOSupport::ConvertResourceToBoardIndex(pinTC, FALSE);      

	       if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return DcvNotDone; }
	       
	       if ( numPts > 1 )
		  step = ((stop_pt - start_pt) / (numPts - 1));
	       else step   = 0; 
	       
	       setVal = start_pt + step * loop;

	       //This dummy set FI is needed for MI diags to be able to do a stand alone run.
	       serdes_current_ppmu(pin,                           //pin_def
				   0.0,          //value avoiding voltmeter mode
				   i_range[bpmuadc_index],         //i_range
				   TR_NO_FLOAT,                   //v_range
				   TR_NO_FLOAT,                   //v_lim_lo
				   TR_NO_FLOAT,                   //v_lim_hi
				   APPLY,                         //ev_RTLS_on_off state
				   1e-3);                        //delay		  
	       
	       ///////////////detemine if expected value is positive or negative to use proper method/////////////	       
	       //Neg Current - connect res_neg to 2.5V ref; measure V on each side of the resistor with adc; calculate actual I
	       //Pos Current - connect res_neg to GND

		  //connect force path to resistors		  
	       if( setVal < 0.0 ){
		  if( bpmuadc_index == EV_BP_ADCIM7){
		     write_int(BCALRLYCTL, pin, ((0x60<<9) | 0x30));//F3 S3, VREF25
		     ppmu_res_nom = DCV_R7_RES+40.0;//add 20 ohm relay in path;
		     ppmu_resistor = Opt.r32ma_cal_res[brdIndex];  //calibrated Rng A resistor;
		  }else if( bpmuadc_index == EV_BP_ADCIM6){
		     write_int(BCALRLYCTL, pin, ((0xA0<<8) | 0x30));//F8 S8, VREF25
		     ppmu_res_nom = DCV_R6_RES+40.0;//add 20 ohm relay in path;
		     ppmu_resistor = Opt.r8ma_cal_res[brdIndex];  //calibrated Rng B resistor;
		  }else if( bpmuadc_index == EV_BP_ADCIM1){
		     write_int(BCALRLYCTL, pin, ((0x88<<8) | 0x30));//F5 VREF25
		     ppmu_res_nom = DCV_R4_RES+40.0+62500.0;//add 20 ohm relay in path + MI internal sense resistor
		     ppmu_resistor = Opt.r500ua_cal_res[brdIndex];  //calibrated Rng C resistor;
		     fvDelay  = 100.0e-3; //settling delay due to low current and capacitors on the path
		  }
		  voltageForce = (setVal * ppmu_res_nom) + 2.5;
	       }else{ 
		  if( bpmuadc_index == EV_BP_ADCIM7){
		     write_int(BCALRLYCTL, pin, ((0x60<<9) | 0x20));//F3 S3, GND
		     ppmu_res_nom = DCV_R7_RES+40.0;//add 20 ohm relay in path
		     ppmu_resistor = Opt.r32ma_cal_res[brdIndex];  //calibrated Rng A resistor;
		  }else if( bpmuadc_index == EV_BP_ADCIM6){
		     write_int(BCALRLYCTL, pin, ((0xA0<<8) | 0x20));//F8 S8, GND
		     ppmu_res_nom = DCV_R6_RES+40.0;//add 20 ohm relay in path
		     ppmu_resistor = Opt.r8ma_cal_res[brdIndex];  //calibrated Rng B resistor;
		  }else if( bpmuadc_index == EV_BP_ADCIM1){
		     write_int(BCALRLYCTL, pin, ((0x88<<8) | 0x20));//F5 GND
		     ppmu_res_nom = DCV_R4_RES+40.0+62500.0;//add 20 ohm relay in path + MI internal sense resistor
		     ppmu_resistor = Opt.r500ua_cal_res[brdIndex];  //calibrated Rng C resistor;
		     fvDelay  = 100.0e-3; //settling delay due to low current and capacitors on the path
		  }
		  voltageForce = (setVal * ppmu_res_nom);
	       }

// 	       if(Opt.ExecutionMode == Verification) 
//  cout<<"voltage force = "<<voltageForce<<endl;

	       //need to make sure the voltage sense is local to the ppmu and not connected to the cal bus sense line 
	       //because adc will be removing it for one of its measurements and ADC current measure low point reference is to cal_hs
	       serdes_voltage_ppmu(pin,  //pgid
				   voltageForce,  //value
				   voltageForce,  //v_range
				   i_range[bpmuadc_index],  //i_range
				   TR_NO_FLOAT,  //high_limit
				   TR_NO_FLOAT,  //low_limit
				   APPLY,  //ev_RTLS_on_off_state 
				   fvDelay);  //delay

 	       write_int(BPMUFSCOMP, pin, 0x5);//set Con_EF_F
 	       write_int(BPMUCHDIAG, pin, 0x1800);//set Con_FS bit
 	       write_int(BPMUCFG,    pin, 0x3000);//disable sense bit 
	       waitForBpestBusy(pin, (ANY_BUSY|FIFO_NOT_EMPTY));
		  
	       sprintf(datastr, "IM");
	       if (fabs(setVal) < 1e-3)
		  sprintf(testattr, "IM @ %6.2f uA ", (setVal*1.0e6));
	       else
		  sprintf(testattr, "IM @ %6.2f mA ", (setVal*1.0e3));
	       
	       ppmu_meas = measure_serdes_current_ppmu (pin,//pgid
							i_range[bpmuadc_index],//i_range
							avgs,//averages
							OO_NC,//ev_RTLS_on_off_state
							PARALLEL,//ev_RTLS_meas_method method
							3e-3);//delay
	       
	       //measure voltage across load resistor
	       write_int(BPMUCFG, pin, 0x8);//set MV for ADC 
	       write_int(BPMUMON, pin, 0x4 << 6); // disconnect external sens from ground KB 7/26/2010
	       if(bpmuadc_index == EV_BP_ADCIM6){ write_int(BCALRLYCTL, pin, (0x5<<8)); }//S8
	       else if(bpmuadc_index == EV_BP_ADCIM7){ write_int(BCALRLYCTL, pin, (0x6<<8)); }//S3
	       else if(bpmuadc_index == EV_BP_ADCIM1){ write_int(BCALRLYCTL, pin, ((0x1 << 10) | (0x1 << 6))); }//S5
	       waitForBpestBusy(pin, (ANY_BUSY|FIFO_NOT_EMPTY));
	       dcv_ConnectADC(pin, POS_CAL_HS, NEG_CAL_LS);
	       dcv_MeasureADC(pin, adc_meas, 1000, 3.0e-3);//measure voltage on high-side of resistor
	       sprintf(brkstr, "%s\nPPMU Current Measure\nMeasure voltage on high-side of resistor with ADC\nslot = %3d  channel = %d\nforced voltage   = %6.4f V\nmeasured voltage = %6.4f V", testattr, slot, dlog_channel, voltageForce, adc_meas[brdIndex] );
	       BreakPoint_Levels(TRUE, brkstr);
	       
	       expectValue = adc_meas[brdIndex];

	       if(bpmuadc_index == EV_BP_ADCIM7){ write_int(BCALRLYCTL, pin, (0x5<<8)); }//S8
	       else { write_int(BCALRLYCTL, pin, (0x6<<8)); }//S3
	       waitForBpestBusy(pin, (ANY_BUSY|FIFO_NOT_EMPTY));
	       dcv_MeasureADC(pin, adc_meas, 1000, 3.0e-3);//measure voltage on low-side of resistor

	       sprintf(brkstr, "%s\nPPMU Current Measure\nMeasure voltage on low-side of resistor with ADC\nslot = %3d  channel = %d\nforced voltage   = %6.4f V\nmeasured voltage = %6.4f V", testattr, slot, dlog_channel, voltageForce, adc_meas[brdIndex] );
	       BreakPoint_Levels(TRUE, brkstr);
	       
		  expectValue -= adc_meas[brdIndex];	       
	       
		  if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return DcvNotDone; }
	       
	       expectValue = expectValue / (ppmu_resistor);

	       if ( EVt_CONNECTED_TO_TESTER == FALSE )
		  expectValue = setVal;
	       
	       shift_val = setVal - expectValue;


	       max_limit =  setVal + GetPpmuMeasureAcc(setVal, (evR_BPMUADC_enum)bpmuadc_index, Opt.Guardband, Opt.ExecutionMode);
	       min_limit =  setVal - GetPpmuMeasureAcc(setVal, (evR_BPMUADC_enum)bpmuadc_index, Opt.Guardband, Opt.ExecutionMode);
	       
	       if ( EVt_CONNECTED_TO_TESTER == FALSE )
		  measValue = setVal;
	       else
		  measValue = (double)ppmu_meas + shift_val;
		  
	       sprintf(brkstr, "%s\nPPMU Current Measure\nslot = %3d  channel = %d\nforced value   = %6.4f A\nmeasured value = %6.4f A", testattr, slot, dlog_channel, setVal, measValue );
	       //	       cout<<"testID = "<<DiagCriteria::getTestID()<<endl;
	       pin_result = DcvPass; 
	       if(!tester->DLog (testIncr,                            //int testINumber, 
				 datastr,                             //const char * testName, 
				 measValue,                           //double value, 
				 min_limit,                           //double minVal, 
				 max_limit,                           //double maxVal, 
				 U_A,                                 //STI_UNITS units, 
				 brkstr,                            //const char * comment, 
				 slot,                                //int slot, 
				 dlog_channel) ){                     //int pin, 
		  
		  pin_result = DcvFail;
		  Tst_result  = DcvFail;
	       } else if ( Tst_result != DcvFail )
		  Tst_result = DcvPass;
	       
	       dcv_DisconnectADC(pin, POS_DISCONNECT_ALL, NEG_DISCONNECT_ALL);
	       
	       serdes_voltage_ppmu(pin,        //pgid
				   TR_NO_FLOAT,//value
				   TR_NO_FLOAT,//v_range
				   TR_NO_FLOAT,//i_range
				   TR_NO_FLOAT,//high_limit
				   TR_NO_FLOAT,//low_limit
				   REMOVE,     //ev_RTLS_on_off_state 
				   3.0e-3);    //delay

	       write_int(BCALRLYCTL, pin, 0x8420);//disconnect cal resistors		  
	       write_int(BPMUCFG,    pin, 0x20AA);//clear bits 
 	       write_int(BPMUFSCOMP, pin, 0x54);//clear bits 
	       write_int(BPMUCHDIAG, pin, 0x1000);//clear Con_FS bit
	    }//pin loop
	 }  //point loop
      } //for(bpmuadc_index)
   }//if(pins>0)
   return(Tst_result);   
}
//// ***********************
//// END PPMU IM Ck/Vrf
//// ***********************

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////
//                                          //
//     PPMU Force Current Corner Test       //
//            IF vs Vload                   //
//                                          //
//////////////////////////////////////////////

void PpmuCornerVrf::setup()
{
}
void PpmuCornerVrf::cleanup()
{
}
DcvStatus PpmuCornerVrf::Test()
{
   return PpmuCornerVerify(TestOpt);
}


DcvStatus PpmuCornerVerify(Opt_struct Opt)
{
   DcvStatus      Tst_result          = DcvNotDone;
   DcvStatus      pin_result          = DcvNotDone;

   int            pins;
   int            avgs           = 10;
   char           datastr[1024];
   char           tmpStr[1024];
   char           testattr[64];
   char           brkstr[1024];
   float          max_limit      = 0.0;
   float          min_limit      = 0.0;

   UTL_RESOURCE_MANAGER *utl = UTL_RESOURCE_MANAGER::instance();

   EV_Pgid      pin;
  
   int32        testIncr = 100 * Opt.column_number;
   int32        pinTC  = 0;
   int32        thloop = ev_ts->UserConfig.test_head;   

   int          pin_index    = 0;
   int          channel      = 0;
   int          board_index  = 0;
   int          bpmuif_index = 0;
   int          bpmuif_start = 0;
   int          bpmuif_stop  = 0;
   
   EV_Pgid RXPins(EV_Pgid::NameToPin("ALL_HSIO_RX")) ;
   EV_Pgid TXPins(EV_Pgid::NameToPin("ALL_HSIO_TX")) ;

   HsioPinGroupFilter rxPins(RXPins, 0);
   HsioPinGroupFilter txPins(TXPins, 0);

   int32  slot = 0, brdIndex = 0, dlog_channel = 0, put_dlog_channel = 0;

      
   double   i_range[EV_BP_MAX_INDEX];
   char     i_range_str[EV_BP_MAX_INDEX][1024];
            
   if(Opt.EnableCornerRngATest)  bpmuif_start = EV_BP_IR7;
   else  bpmuif_start = EV_BP_IR6;
   if(Opt.EnableCornerRngBTest)  bpmuif_stop = EV_BP_IR6;
   else  bpmuif_stop  = EV_BP_IR7;
      
   sprintf(i_range_str[EV_BP_IR7], "Range A");
   sprintf(i_range_str[EV_BP_IR6], "Range B");
      
            
   double  v_start_pt = 0.0;
   double  v_stop_pt  = 0.0;
   double  i_start_pt = 0.0;
   double  i_stop_pt  = 0.0;
   double  i_setVal = 0.0, v_setVal = 0.0, i_step = 0.0, v_step = 0.0;
   int   i_numPts = 0;
   int   v_numPts = 0;

         
   for ( bpmuif_index = bpmuif_start; bpmuif_index <= bpmuif_stop; bpmuif_index++ ) {
      snprintf(datastr, sizeof(datastr), "PPMU Corner - Current Force %s", i_range_str[bpmuif_index]);
      tester->DLogTestSubtitle(datastr);
      i_range[bpmuif_index] = reg_limits[BPMUIF+bpmuif_index].max_limit * 0.45;
      
      if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return DcvNotDone; }	 	 
      
      if( bpmuif_index == EV_BP_IR7){
	 i_start_pt = Opt.Corner_i_rngA_start_pt;
	 i_stop_pt  = Opt.Corner_i_rngA_stop_pt;
	 i_numPts   = Opt.Corner_i_num_pts;
	 v_numPts   = Opt.Corner_v_num_pts;
	 Opt.results.SetFileName("PpmuCornerVerifyIrngA");
      }else if( bpmuif_index == EV_BP_IR6){
	 i_start_pt = Opt.Corner_i_rngB_start_pt;
	 i_stop_pt  = Opt.Corner_i_rngB_stop_pt;
	 i_numPts   = Opt.Corner_i_num_pts;
	 v_numPts   = Opt.Corner_v_num_pts;
	 Opt.results.SetFileName("PpmuCornerVerifyIrngB");
      }	 
      v_start_pt = Opt.Corner_v_start_pt;
      v_stop_pt  = Opt.Corner_v_stop_pt;

      Opt.results.SetNumPts(Opt.Corner_i_num_pts*Opt.Corner_v_num_pts);

      if ( i_numPts > 1 )
	 i_step = ((i_stop_pt - i_start_pt) / (i_numPts - 1));
      else i_step   = 0;      

      if ( v_numPts > 1 )
	 v_step = ((v_stop_pt - v_start_pt) / (v_numPts - 1));
      else v_step   = 0; 
      
      for ( int i_loop = 0; i_loop < i_numPts;  i_loop++ ) {
	 
	 i_setVal = i_start_pt + i_step * i_loop;	 

	 for ( int v_loop = 0; v_loop < v_numPts;  v_loop++ ) {		  
	    v_setVal = v_start_pt + v_step * v_loop;
	    testIncr+=(100+(v_setVal*10)) + (1000 +(i_stop_pt*1000));
	    Opt.results.addData[v_loop+(i_loop*v_numPts)][0]  = v_setVal;	    
	    Opt.results.expected[v_loop+(i_loop*v_numPts)][0] = i_setVal;	    

	    sprintf(datastr, "FI");
	    if(fabs(v_setVal) < 1000.0e-3)
	       sprintf(testattr, "Vload @ %6.2fmV ", (v_setVal*1.0e3));
	    else
	       sprintf(testattr, "Vload @ %6.2fV", (v_setVal));	       	       

	    EV_Pgid  LoadPins, SourcePins;

	    for( int pintypeLoop = 0; pintypeLoop < 2; pintypeLoop++ ){//first loop TX-source/RX-load; second loop RX-source/TX-load
	       LoadPins = ((pintypeLoop == 0) ? rxPins.DlogGroup() : txPins.DlogGroup());
	       SourcePins = ((pintypeLoop == 0) ? txPins.DlogGroup() : rxPins.DlogGroup());
	       LoadPins   *= Opt.test_pins;
	       SourcePins *= Opt.test_pins;


	       evPinIterator load_pins(LoadPins);
	       evPinIterator source_pins(SourcePins);
	  	  


	       hsio_voltage_ppmu(LoadPins,//pgid
				   v_setVal,//value
				   v_setVal,//v_range
				   32e-3,//i_range
				   TR_NO_FLOAT, //clamp_lo
				   TR_NO_FLOAT,  //clamp_hi
				   APPLY,//ev_RTLS_on_off_state 
				   1.0e-3);//delay

	       
	       serdes_current_ppmu(SourcePins,                           //pin_def
				   i_setVal,                        //value
				   i_range[bpmuif_index],         //i_range
				   TR_NO_FLOAT,                   //v_range
				   TR_NO_FLOAT,                   //v_lim_lo
				   TR_NO_FLOAT,                   //v_lim_hi
				   APPLY,                         //ev_RTLS_on_off state
				   3e-3);                        //delay		  
	       

	    load_pins.Start();
	    for ( pin = load_pins.Next(); !load_pins.Done(); pin = load_pins.Next() ) {
	       if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return DcvNotDone; }
	       pin_result = DcvPass;
	       
	       pinTC = pin.GetTCResource();
	       utl->GetSlotAndChannel(pinTC, slot, dlog_channel);
         dlog_channel++; // the pins should be 1 based

	       channel = getChanNum(pinTC);

	       
	       if(pintypeLoop == 0) //testing TX pins
		  put_dlog_channel = (dlog_channel < 17 ) ? (dlog_channel + 14) : (dlog_channel - 18);
	       else
		  put_dlog_channel = (dlog_channel < 17 ) ? (dlog_channel + 18) : (dlog_channel - 14);
	  
		     

	       Opt.results.data[(v_loop+(i_loop*v_numPts))][channel] = -measure_serdes_current_ppmu (pin,//pgid
													 i_range[bpmuif_index],//i_range
													 avgs,//averages
													 OO_NC,//ev_RTLS_on_off_state
													 PARALLEL,//ev_RTLS_meas_method method
													 10e-3);//delay			      
		  		       
	       max_limit =  i_setVal + GetPpmuForceAcc(i_setVal, (evR_BPMUIF_enum)(bpmuif_index), Opt.Guardband, Opt.ExecutionMode) + GetPpmuMeasureAcc(i_setVal, (evR_BPMUADC_enum)(bpmuif_index+1), Opt.Guardband, Opt.ExecutionMode);
	       min_limit =  i_setVal - GetPpmuForceAcc(i_setVal, (evR_BPMUIF_enum)(bpmuif_index), Opt.Guardband, Opt.ExecutionMode) - GetPpmuMeasureAcc(i_setVal, (evR_BPMUADC_enum)(bpmuif_index+1), Opt.Guardband, Opt.ExecutionMode);
		     
		     
 	       if ( EVt_CONNECTED_TO_TESTER == FALSE )
 		  Opt.results.data[(v_loop+(i_loop*v_numPts))][channel] = i_setVal;

		     
	       sprintf(brkstr, "%s\nPPMU Current Corner Test\nslot = %3d  channel under test = %d  load channel = %d\nforced value   = %6.4f A\nmeasured value = %6.4f A", testattr, slot, put_dlog_channel, dlog_channel, i_setVal,  Opt.results.data[(v_loop+(i_loop*v_numPts))][channel]);

	       Opt.results.pin_passed[channel] = TRUE;
	       if(!tester->DLog (testIncr,     //int testINumber, 
				 datastr,      //const char * testName, 
				 Opt.results.data[(v_loop+(i_loop*v_numPts))][channel],
				 min_limit,    //double minVal, 
				 max_limit,    //double maxVal, 
				 U_A,          //STI_UNITS units, 
				 brkstr,     //const char * comment, 
				 slot,         //int slot, 
				 put_dlog_channel) ){   //int pin, 
		  
		  pin_result = DcvFail;
		  Tst_result  = DcvFail;
		  Opt.results.pin_passed[channel] = TRUE;

	       } else if ( Tst_result != DcvFail )
		  Tst_result = DcvPass;
	    }//pin loop
	    
	    serdes_current_ppmu(SourcePins,          //pin_def
				TR_NO_FLOAT,  //value
				TR_NO_FLOAT,  //i_range
				TR_NO_FLOAT,  //v_range
				TR_NO_FLOAT,  //v_lim_lo
				TR_NO_FLOAT,  //v_lim_hi
				REMOVE,       //ev_RTLS_on_off state
				1e-3);       //delay		
	    
	    hsio_voltage_ppmu(LoadPins,//pgid
				TR_NO_FLOAT,//value
				TR_NO_FLOAT,//v_range
				TR_NO_FLOAT,//i_range
				TR_NO_FLOAT,//clamp_lo
				TR_NO_FLOAT,//clamp_hi
				REMOVE,//ev_RTLS_on_off_state 
				2.0e-3);//delay	       
	    }//source/load loop
	 }//end v_loop
      }//end i_loop

      if ( Opt.GeneratePlotData != NO_FILE )
	 Opt.results.GenerateCornersDataFile();
   } //for(bpmuif_index) 
   return(Tst_result);   
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


