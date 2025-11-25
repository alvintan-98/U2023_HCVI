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
// Module: PpmuClampCkVrf.cxx
//
// Purpose: Source file for Ppmu Clamp Check and Verify.
//
// History:
//          2010/03/08 NBG  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#include "PpmuClampCkVrf.hxx"
#include <dcv_SerdesMeasureAdc.hxx>
#include <HsioSupport.h>


void PpmuVClampCkVrf::setup()
{
}
void PpmuVClampCkVrf::cleanup()
{
}
DcvStatus PpmuVClampCkVrf::Test()
{
	return PpmuVoltageClampCkVrf(TestOpt);
}


DcvStatus PpmuVoltageClampCkVrf(Opt_struct Opt)
{
   DcvStatus         Tst_result        = DcvNotDone;
   DcvStatus         pin_result        = DcvNotDone;

   int               pins;
   int               brdIndex;
   int               avgs = 10;
   char              datastr[1024];
   char              tmpStr[1024];
   char              testattr[64];
   char              brkstr[1024];
   float             max_limit = 0.0;
   float             min_limit = 0.0;


   UTL_RESOURCE_MANAGER *utl = UTL_RESOURCE_MANAGER::instance();
   
   EV_Pgid      pin;
   
   HsioPinGroupFilter AllPins(Opt.test_pins, 0);
   EV_Pgid      test_pins = AllPins.DlogGroup();
   evPinIterator pinInfoByPin(test_pins);
  
   int32        pinTC  = 0;
   int32        thloop = ev_ts->UserConfig.test_head, loop = 0;   
   int32        pin_index = 0;
   int32        testIncr = 0;
   
   if ( test_pins.NumPins() > 0 ) {//if (pins>0)      
      
      float   i_range = 6.0e-3;
      float   i_force = 1.0e-3;
     
      double adc_meas[MAX_SYS_HSIO_QTY];   //one per card           
      
      double measValue;//[NUM_CAL_POINTS_ARRAYSIZE][MAX_TESTER_PINS_ARRAYSIZE_HSIO];
      double expectValue;//[NUM_CAL_POINTS_ARRAYSIZE][MAX_TESTER_PINS_ARRAYSIZE_HSIO];         
          
      double  VclampPt;//[NUM_VCAL_POINTS];
            
      int32 testInc = 0;
      int32 slot = 0, dlog_channel = 0;

      
      if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return DcvNotDone; }
      double  vclampStart = 0.0;
      double  vclampStop  = 0.0;
      double  setVal = 0.0, step = 0.0;
      int32   numPts = 0;

      for( int vclamp_hilo = 0; vclamp_hilo < 2; vclamp_hilo++ ){
	 if(vclamp_hilo == 0){ //PPMU Voltage Clamp High
	    sprintf(datastr, "PPMU Voltage High Clamp Test");
	    numPts = Opt.Vch_num_pts;
	    vclampStop  = Opt.Vch_high_pt;
	    vclampStart = Opt.Vch_low_pt;
	    if( Opt.ExecutionMode == Checker )  i_force = 1.0e-3;
	    else                                i_force = 1.0e-3;
	 }else{                //PPMU Voltage Clamp Low
	    sprintf(datastr, "PPMU Voltage Low Clamp Test");
	    numPts = Opt.Vcl_num_pts;
	    vclampStop  = Opt.Vcl_high_pt;
	    vclampStart = Opt.Vcl_low_pt;
	    if( Opt.ExecutionMode == Checker )  i_force = -1.0e-3;
	    else                                i_force = -1.0e-3;
	 }

	 tester->DLogTestSubtitle(datastr);
	 float vch = 0.0, vcl = 0.0;

	 if ( numPts > 1 )
	    step = ((vclampStop - vclampStart) / (numPts - 1));
	 else step   = 0; 
	 
	 for ( loop = 0; loop < numPts;  loop++ ) {
	    testIncr++;

	    setVal = vclampStart + step * loop;

	    if(vclamp_hilo == 0){ //PPMU Voltage Clamp High
	       sprintf(datastr, "  VClamp High Test");
	       sprintf(testattr, "VClampHi @ %5.2fV", setVal);
	       vcl = reg_limits[BPMUVCL].min_limit;
	       vch = setVal;
	    }else{                //PPMU Voltage Clamp Low
	       sprintf(datastr, "  VClamp Low Test");
	       sprintf(testattr, "VClampLo @ %5.2fV", setVal);
	       vcl = setVal;
	       vch = reg_limits[BPMUVCH].max_limit;
	    }
	    
	    pinInfoByPin.Start();
	    for ( pin = pinInfoByPin.Next(); !pinInfoByPin.Done(); pin = pinInfoByPin.Next() ) {
	       if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return DcvNotDone; }
	       
	       pinTC = pin.GetTCResource();
	       brdIndex = HSIOSupport::ConvertResourceToBoardIndex(pinTC, FALSE);
	       utl->GetSlotAndChannel(pinTC, slot, dlog_channel);
         dlog_channel++; // the pins should be 1 based
	       
	       
	       serdes_current_ppmu(pin,          //pin_def
				   i_force,      //value
				   i_range,      //i_range
				   TR_NO_FLOAT,  //v_range
				   vcl,      //v_lim_lo
				   vch,       //v_lim_hi
				   APPLY,        //ev_RTLS_on_off state
				   10e-3);       //delay		  

 	       write_int(BPMUFSCOMP, pin, 0x5);//set Con_EF-F bit
	       waitForBpestBusy(pin, (ANY_BUSY|FIFO_NOT_EMPTY));
	       
	       //measure resultant clamped voltage
	       dcv_ConnectADC(pin, POS_CAL_HF, NEG_INSTR_DZ);
	       dcv_MeasureADC(pin, adc_meas, 1000, 3e-3);
	       
	       
	       expectValue = setVal;	       
	       
	       max_limit =  setVal + GetPpmuVClampAcc(setVal, Opt.Guardband, Opt.ExecutionMode);
	       min_limit =  setVal - GetPpmuVClampAcc(setVal, Opt.Guardband, Opt.ExecutionMode);
	       
	       
	       if ( EVt_CONNECTED_TO_TESTER == FALSE )
		  measValue = setVal;
	       else
		  measValue = adc_meas[brdIndex];
	       
	       pin_result = DcvPass;
	       if(!tester->DLog (testIncr,      //int testINumber, 
				datastr,        //const char * testName, 
				measValue,      //double value, 
				min_limit,      //double minVal, 
				max_limit,      //double maxVal, 
				U_V,            //STI_UNITS units, 
				testattr,       //const char * comment, 
				slot,           //int slot, 
				dlog_channel) ){     //int pin, 
 		  pin_result  = DcvFail;
		  Tst_result  = DcvFail;
		  } else if ( Tst_result != DcvFail )
		  Tst_result = DcvPass;

	       if(vclamp_hilo == 0){ //PPMU Voltage Clamp High
		  sprintf(brkstr, "\nPPMU Voltage CLamp High\npin = %d\nclamp set value = %6.4f V\nmeasured value  = %6.4f V", dlog_channel, setVal, measValue );
		  BreakPoint_Levels(!(boolean)pin_result, brkstr);
	       }else{                 //PPMU Voltage Clamp Low
		  sprintf(brkstr, "\nPPMU Voltage Clamp Low\npin = %d\nclamp set value = %6.4f V\nmeasured value  = %6.4f V", dlog_channel, setVal, measValue );
		  BreakPoint_Levels(!(boolean)pin_result, brkstr);
	       }
	       dcv_DisconnectADC(pin, POS_DISCONNECT_ALL, NEG_DISCONNECT_ALL);
	       serdes_current_ppmu(pin,          //pin_def
				   TR_NO_FLOAT,  //value
				   TR_NO_FLOAT,  //i_range
				   TR_NO_FLOAT,  //v_range
				   TR_NO_FLOAT,  //v_lim_lo
				   TR_NO_FLOAT,  //v_lim_hi
				   REMOVE,       //ev_RTLS_on_off state
				   10e-3);       //delay		
	       write_int(BPMUCFG, pin, 0x800);//disable voltage clamp 
	       write_int(BPMUFSCOMP, pin, 0x4);//clear bit 
	       waitForBpestBusy(pin, (ANY_BUSY|FIFO_NOT_EMPTY));	       
	    }//pin_index
	 }//test point loop
      }//hilo loop
   }//if (pins>0)   
   return(Tst_result);   
}//end PPMU Voltage Clamp CkVrf

/////////////////////////////////////////////////////////////////////////////////

void PpmuIClampCkVrf::setup()
{
}
void PpmuIClampCkVrf::cleanup()
{
}
DcvStatus PpmuIClampCkVrf::Test()
{
   return PpmuCurrentClampCkVrf(TestOpt);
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
void pin_current(EV_Pgid tpin_s, double expectValue, double tolerance, DcvStatus &Tst_result, int32 testIncr, const char *datastr, const char *testattr)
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

    int32 slot, dlog_channel;
    UTL_RESOURCE_MANAGER *utl = UTL_RESOURCE_MANAGER::instance();

    utl->GetSlotAndChannel(tpin_s.GetTCResource(), slot, dlog_channel);
    dlog_channel++; // the pins should be 1 based

    BOOL good = tester->DLog (testIncr,        //int testINumber, 
                      datastr,                 //const char * testName, 
                      measValue,               //double value, 
                      expectValue - tolerance, //double minVal, 
                      expectValue + tolerance, //double maxVal, 
                      U_A,                     //STI_UNITS units, 
                      testattr,                //const char * comment, 
                      slot,                    //int slot, 
                      dlog_channel);
    if (!good)
       Tst_result  = DcvFail;
    sprintf(brkstr, "\nPPMU Current Clamp\npin = %d\nClamp Set value = %6.4f A\nmeasured value  = %6.4f A", dlog_channel, expectValue, measValue );
    BreakPoint_Levels(good, brkstr);
    drive_iclamp_pin(tpin_s, -expectValue);
    // float_iclamp_pin (tpin_s);
    write_int(BPMUCFG, tpin_s, 0x8000); //disable iclamp
    waitForBpestBusy(tpin_s, (ANY_BUSY|FIFO_NOT_EMPTY));
}
DcvStatus PpmuCurrentClampCkVrf(Opt_struct Opt)
{
    HsioPinGroupFilter AllPins(Opt.test_pins, 0);
    EV_Pgid   test_pins      = AllPins.DlogGroup();
    DcvStatus Tst_result     = DcvPass;
    char      datastr[1024];
    char      tmpStr[1024];
    char      testattr[64];
    int32     testIncr       = 0;
    int32     pinTC          = 0;
    int32     loop           = 0;
    int       bpmuadc_index  = 0;
    int       bpmuadc_start  = EV_BP_ADCIM7;
    int       bpmuadc_stop   = EV_BP_ADCIM6;
 
   if(Opt.Enable_Current_Clamp_RngA)  bpmuadc_start = EV_BP_ADCIM7;
   else  bpmuadc_start = EV_BP_ADCIM6;
   if(Opt.Enable_Current_Clamp_RngB)  bpmuadc_stop = EV_BP_ADCIM6;
   else  bpmuadc_stop = EV_BP_ADCIM7;

   if ( test_pins.NumPins() > 1 ) {//if (pins>1)      
      
    char        i_range_str[EV_BPMUADC_MAX_INDEX][1024];
       
    sprintf(i_range_str[EV_BP_ADCIM7], "Range A");
    sprintf(i_range_str[EV_BP_ADCIM6], "Range B");
        
    double  setVal = 0.0; //, step = 0.0;
    UTL_RESOURCE_MANAGER *utl = UTL_RESOURCE_MANAGER::instance();
     
      
//**************************************************************************************************************************************************************************          
	   
//// ***********************
////  PPMU I Clamp CK/VRF	   
//// ***********************
      EV_Pgid fpins, tpins, fpin_s, tpin_s;
      boolean fpin_tested[MAX_SYS_HSIO_QTY];
      HsioPinGroupFilter OnePerSlot(test_pins, 5);

      fpins = OnePerSlot.DlogGroup();//contains first pin on each hsio board
      XS_N_EVe_VerifyPinGroup(tpins); //loads pingroup to hardware

      evPinIterator pinInfo_fpins(fpins);
      evPinIterator pinInfo_tpins(test_pins);
	 
      for ( bpmuadc_index = bpmuadc_start; bpmuadc_index <= bpmuadc_stop; bpmuadc_index++ ) { // i range loop
	  	 
//	    Current clamps are to be a fixed value(not user programmable)
	 for ( loop = 0; loop < 2;  loop++ ) { //hi or low clamp
	    testIncr++;
	    for( int ii = 0; ii < MAX_SYS_HSIO_QTY; ii++ )//initialize status
	       fpin_tested[ii] = FALSE;
	    if( loop == 0 )  snprintf(datastr, sizeof(datastr), "PPMU Current Clamp High %s", i_range_str[bpmuadc_index]);
	    else	     snprintf(datastr, sizeof(datastr), "PPMU Current Clamp Low %s", i_range_str[bpmuadc_index]);
	    tester->DLogTestSubtitle(datastr);	    
	    	       
	    double irange = 0.0;

	    if( bpmuadc_index == EV_BP_ADCIM7){
	       irange = 20.0e-3;
	       if( loop == 0 )  setVal =  40.0e-3;
	       else             setVal = -40.0e-3;
	    }
	    else if( bpmuadc_index == EV_BP_ADCIM6){
	       irange = 5.0e-3;
	       if( loop == 0 )  setVal =  10.0e-3;
	       else             setVal = -10.0e-3;
	    }

            double fpin_voltage = iclamp_volts (-setVal);
	    double tpin_voltage = iclamp_volts ( setVal);

            double tolerance = GetPpmuIClampAcc(setVal, (evR_BPMUADC_enum)bpmuadc_index, Opt.Guardband, Opt.ExecutionMode);
            unsigned int  irangeReg = 0; 
	    
	    sprintf(datastr, "  IClamp");
	    if (fabs(setVal) < 1.0e-3) {
	       sprintf(testattr, "IClamp @ %6.2f uA ", (setVal*1.0e6));
	       irangeReg = 0x140;
	    }
	    else {
	       sprintf(testattr, "IClamp @ %6.2f mA ", (setVal*1.0e3));
	       irangeReg = 0x180;
	    } 
	    
	    pinInfo_fpins.Start();
	    for ( fpin_s = pinInfo_fpins.Next(); !pinInfo_fpins.Done(); fpin_s = pinInfo_fpins.Next() ) {//do one slot at a time

	       int32 bslot, pslot, ch, got = 0;
	       EV_Pgid prev, cur, next;

	       drive_iclamp_pin(test_pins, -setVal);  //drive voltage on all pins

               utl->GetSlotAndChannel(fpin_s.GetTCResource(), bslot, ch);
               ch++; // the pins should be 1 based

	       pinInfo_tpins.Start();
	       for ( tpin_s = pinInfo_tpins.Next(); !pinInfo_tpins.Done(); tpin_s = pinInfo_tpins.Next() ) 
               {
		  utl->GetSlotAndChannel(tpin_s.GetTCResource(), pslot, ch);
		  ch++; // the pins should be 1 based

 		  if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return DcvNotDone; }
		  if(bslot == pslot) 
                  {
		     switch (++got)//two pins are driving the pin under test in all cases
		     {
		     case 1:
			prev = tpin_s; //load first pin into prev
			break;
		     case 2:
			cur = tpin_s; //load second pin into cur
			break;
		     case 3:
			next = tpin_s; //load third pin into next
			write_int(BPMUFSCOMP, prev, 0x5); //connect to EXT_FORCE.  
			write_int(BPMUFSCOMP, cur,  0x5);
			write_int(BPMUFSCOMP, next, 0x5);
			pin_current(prev, setVal, tolerance, Tst_result, testIncr, datastr, testattr);//enable clamp, drive current inducing voltage on testpin prev, measure, then restore voltage on pin 
			pin_current(cur, setVal, tolerance, Tst_result, testIncr, datastr, testattr);//enable clamp, drive current inducing voltage on testpin cur, measure, then restore voltage on pin
			break;
		     case 4: //for pins 4-31 - last one handled below
			--got;
			write_int(BPMUFSCOMP, prev, 0x4); //disconnect from EXT_FORCE
			write_int(BPMUFSCOMP, tpin_s, 0x5); // connect
			prev = cur;//shift pins - active/connected pins are next and cur. prev was disconnected above leaving us with 3 pins connected to EXT_FORCE
			cur = next;
			next = tpin_s;
			pin_current(cur, setVal, tolerance, Tst_result, testIncr, datastr, testattr);
			break;
		     }
			  write_int(BPMUIRANGE, cur, irangeReg); //??? Set to 32mA range, otherwise prev pin measurement is low 
                  }
	       
	       }//tpin loop
               if (3 == got) //test the final pin and then disconnect
               {
                   pin_current(next, setVal, tolerance, Tst_result, testIncr, datastr, testattr);
                   write_int(BPMUFSCOMP, prev, 0x4); // disconnect from EXT_FORCE
                   write_int(BPMUFSCOMP, cur,  0x4);
                   write_int(BPMUFSCOMP, next, 0x4);
               }
               else if (DcvPass == Tst_result)
                   Tst_result = DcvNotDone;
	    }//fpin loop  
            float_iclamp_pin(test_pins);
	 }  //high/low clamp loop
      } // i range loop
      ev_PG_Deallocate((int) tpins);    
   }//if(no pins selected)
   return(Tst_result);   
}
