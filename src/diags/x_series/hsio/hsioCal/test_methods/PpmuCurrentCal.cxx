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
// Module: PpmuCurrentCal.cxx
//
// Purpose: Source file for Ppmu Current Calibration.
//
// History:
//          2009/12/16 NBG  Rev. 1.0  Created 
//
////////////////////////////////////////////////////////////////////////////////////

#include "PpmuCurrentCal.hxx"
#include <dcv_SerdesMeasureAdc.hxx>
#include <HsioSupport.h>



//////////////////////////////////////////////
//                                          //
//            PPMU Force Current            //
//                                          //
//////////////////////////////////////////////

void PpmuFICal::setup()
{
}
void PpmuFICal::cleanup()
{
}
DcvStatus PpmuFICal::Test()
{
   return PpmuCurrentForceCal(TestOpt);
}


DcvStatus PpmuCurrentForceCal(Opt_struct Opt)
{
   DcvStatus      Tst_result          = DcvNotDone;
   boolean        save_cal_factors    = TRUE;
   boolean        bibbLegacyMode[MAX_SYS_HSIO_QTY];
   float          addGain        = 1.0;
   int            pins;
   int            avgs           = 10;
   char           datastr[1024];
   char           tmpStr[1024];
   char           testattr[64];
   char           brkstr[1024];
   float          max_limit      = 0.0;
   float          min_limit      = 0.0;



//    DCV_PlotFile *results = new DCV_PlotFile(Opt.GeneratePlotData);
   UTL_RESOURCE_MANAGER *utl = UTL_RESOURCE_MANAGER::instance();

   EV_Pgid      pin;
   EV_Pgid      test_pins = Opt.test_pins;
   evPinIterator pinInfoByPin(test_pins);
   
   int32        testIncr = 0;
   int32        pinTC  = 0;
   int32        thloop = ev_ts->UserConfig.test_head, loop = 0;   

   //   int          board_index    = 0;
   int          bpmuif_index = 0;
   int          bpmuif_start = 0;
   int          bpmuif_stop  = 0;
   
   if ( test_pins.NumPins() > 0 ) {//if (pins>0)      
      int32  slot = 0, brdIndex = 0, dlog_channel = 0, channel = 0;
      double BPMUIF_pt[EV_BP_MAX_INDEX][NUM_FICAL_POINTS];
      
      float ppmu_resistor = 1.0;
      double voltageForce  = 0.0;
      
      double   i_range[EV_BP_MAX_INDEX];
      char     i_range_str[EV_BP_MAX_INDEX][1024];
      
      double   adc_meas[MAX_SYS_HSIO_QTY];   //one per card           

      double  measValue[EV_BP_MAX_INDEX][NUM_FICAL_POINTS][MAX_TESTER_PINS_ARRAYSIZE_HSIO];
      //double  expectValue[EV_BP_MAX_INDEX][NUM_FICAL_POINTS][MAX_TESTER_PINS_ARRAYSIZE_HSIO];      
      
      
      if(Opt.Enable_ForceCurrent_RngA)  bpmuif_start = EV_BP_IR7;
      else  bpmuif_start = EV_BP_IR6;
      if(Opt.Enable_ForceCurrent_RngB)  bpmuif_stop = EV_BP_IR6;
      else  bpmuif_stop  = EV_BP_IR7;
      
      sprintf(i_range_str[EV_BP_IR7], "Range A");
      sprintf(i_range_str[EV_BP_IR6], "Range B");
      
      
      EVc_TestResults pin_result;

      /// Check BIBB Firmware Mode - in LegacyMode the PPMU FI internal gain is set to 1.0, otherwise it's 1.125.
      boolean boardChecked[MAX_SYS_HSIO_QTY];
      for(int jj=0;jj<MAX_SYS_HSIO_QTY;jj++){
	 bibbLegacyMode[jj] = FALSE;
	 boardChecked[jj] = FALSE;
      }
      
      int32 bibbRev = 0;
      int32 majorRev = 0;
      int32 minorRev = 0;

      pinInfoByPin.Start();
      for ( pin = pinInfoByPin.Next(); !pinInfoByPin.Done(); pin = pinInfoByPin.Next() ) {//check firmware mode
	 pinTC = pin.GetTCResource();
	 brdIndex = HSIOSupport::ConvertResourceToBoardIndex(pinTC, FALSE);
	 if(boardChecked[brdIndex] != TRUE){
	    bibbRev = read_int(BREVHS, pin);
	    majorRev = bibbRev & 0xFF;
	    minorRev = bibbRev & 0xFF00;
	    bibbRev = (majorRev<<8) | (minorRev>>8);
	    if(bibbRev < 0x0406)  bibbLegacyMode[brdIndex] = TRUE;

	    //if( !bibbLegacyMode ) bibbLegacyMode[brdIndex] =  !(BIT_0 & (read_int(BSWMODE, pin)));//check bibb  mode
	    boardChecked[brdIndex] = TRUE;
	 }
      }
      ///End Check Firmware Cal Mode

      for ( bpmuif_index = bpmuif_start; bpmuif_index <= bpmuif_stop; bpmuif_index++ )
    	 i_range[bpmuif_index] = reg_limits[BPMUIF+bpmuif_index].max_limit * 0.95;
      
      BPMUIF_pt[EV_BP_IR7][HIGH_PT] = Opt.FI_rangeA_high_pt;
      BPMUIF_pt[EV_BP_IR7][LOW_PT]  = Opt.FI_rangeA_low_pt;
      BPMUIF_pt[EV_BP_IR7][FZERO_HI_PT]  =  1.6e-19;// 	       }//channel
      BPMUIF_pt[EV_BP_IR7][FZERO_LO_PT]  = -1.6e-19;// 	       }//channel

      BPMUIF_pt[EV_BP_IR6][HIGH_PT] = Opt.FI_rangeB_high_pt;
      BPMUIF_pt[EV_BP_IR6][LOW_PT]  = Opt.FI_rangeB_low_pt;
      BPMUIF_pt[EV_BP_IR6][FZERO_HI_PT]  =  1.6e-19;
      BPMUIF_pt[EV_BP_IR6][FZERO_LO_PT]  = -1.6e-19;
      
      InitCalData(EVc_PpmuFI_Cal, Opt, pin_result);   //initialize and load calfactors
      
      for ( bpmuif_index = bpmuif_start; bpmuif_index <= bpmuif_stop; bpmuif_index++ ) {
	 snprintf(datastr, sizeof(datastr), "Calibrate PPMU Current Force %s", i_range_str[bpmuif_index]);
	 tester->DLogTestSubtitle(datastr);
	 
	 if ( tr_sp->reset_flag != EVs_RUN_MODE )  { return DcvNotDone; }	 	 
	 
	 for ( loop = 0; loop < NUM_FICAL_POINTS;  loop++ ) { // Hi/Lo/Zero points for each range
	    testIncr++;
	    pinInfoByPin.Start();
	    for ( pin = pinInfoByPin.Next(); !pinInfoByPin.Done(); pin = pinInfoByPin.Next() ) {
	       if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return DcvNotDone; }
		     
 	       pinTC = pin.GetTCResource();
	       utl->GetSlotAndChannel(pinTC, slot, dlog_channel);
	       dlog_channel++; // the pins should be 1 based

	       brdIndex = HSIOSupport::ConvertResourceToBoardIndex(pinTC, FALSE);
	       channel = getChanNum(pinTC);

	       //expectValue[bpmuif_index][loop][channel] = BPMUIF_pt[bpmuif_index][loop];	       
	       sprintf(datastr, "  FI Cal");
	       if(fabs(BPMUIF_pt[bpmuif_index][loop]) < 1.0e-3)
		  sprintf(testattr, "FI @ %6.2fuA ", (BPMUIF_pt[bpmuif_index][loop]*1.0e6));
	       else
		  sprintf(testattr, "FI @ %6.2fmA", (BPMUIF_pt[bpmuif_index][loop]*1.0e3));	       	       
		  if( BPMUIF_pt[bpmuif_index][loop] < 0.0 )
              write_int (BCALRLYCTL, pin, 0x3 << 4); // Vref25
          else
              write_int (BCALRLYCTL, pin, 0x2 << 4); // Ground
          
	  switch (bpmuif_index)
          {
          case EV_BP_IR7:
              write_int (BCALRLYCTL, pin, (0x18 << 11 ) | (0x18 << 6 )); // F3 S3
              ppmu_resistor = Opt.r32ma_cal_res[brdIndex];  //calibrated Rng A resistor;
              break;
          case EV_BP_IR6:
              write_int (BCALRLYCTL, pin, (0x14 << 11 ) | (0x14 << 6 )); // F8 S8
              ppmu_resistor = Opt.r8ma_cal_res[brdIndex];  //calibrated Rng B resistor;
              break;
          }
	       	       
	       serdes_current_ppmu(pin,                           //pin_def
				   BPMUIF_pt[bpmuif_index][loop], //value.
				   i_range[bpmuif_index],         //i_range
				   TR_NO_FLOAT,                   //v_range
				   TR_NO_FLOAT,                   //v_lim_lo
				   TR_NO_FLOAT,                   //v_lim_hi
				   APPLY,                         //ev_RTLS_on_off state
				   10e-3);                        //delay		  
	       
	       write_int(BPMUFSCOMP, pin, 0x5);//set Con_EF_F bits
	       write_int(BPMUCFG,    pin, (0x2 << 2) | (0x2 << 10));//set MV for ADC disable voltaage clamps
	       //nbg 	       write_int(BPMUDRVCFG, pin, 0x80);//clear sel_RT_En bit 
	       waitForBpestBusy(pin, (ANY_BUSY|FIFO_NOT_EMPTY));

	       //measure voltage across load resistor
	       dcv_ConnectADC(pin, POS_CAL_HS, NEG_CAL_LS);
	       dcv_MeasureADC(pin, adc_meas, 1000, 3.0e-3);//measure voltage on high-side of resistor

	       sprintf(brkstr, "\nPPMU Current Force\nMeasure voltage on high-side of resistor with ADC\npin = %d\nforced current   = %6.4f A\nmeasured voltage = %6.4f V", dlog_channel, BPMUIF_pt[bpmuif_index][loop], adc_meas[brdIndex] );
	       BreakPoint_Levels(TRUE, brkstr);

	       measValue[bpmuif_index][loop][channel] = adc_meas[brdIndex];
	       
	       if(bpmuif_index == EV_BP_IR7){ 
		  write_int(BCALRLYCTL, pin, (0xC5<<8));}//F3 S8
	       else if(bpmuif_index == EV_BP_IR6){ 
		  write_int(BCALRLYCTL, pin, (0xA6<<8)); }//F8 S3

	       dcv_MeasureADC(pin, adc_meas, 1000, 3.0e-3);//measure voltage on low-side of resistor
	       
	       sprintf(brkstr, "\nPPMU Current Force\nMeasure voltage on low-side of resistor with ADC\npin = %d\nforced current   = %6.4f A\nmeasured voltage = %6.4f V", dlog_channel, BPMUIF_pt[bpmuif_index][loop], adc_meas[brdIndex] );
	       BreakPoint_Levels(TRUE, brkstr);

	       measValue[bpmuif_index][loop][channel] -= adc_meas[brdIndex];
// 	       }				      
	       max_limit =  BPMUIF_pt[bpmuif_index][loop] + GetPpmuForceAcc(BPMUIF_pt[bpmuif_index][loop], (evR_BPMUIF_enum)(bpmuif_index), Opt.Guardband, Opt.ExecutionMode);
	       min_limit =  BPMUIF_pt[bpmuif_index][loop] - GetPpmuForceAcc(BPMUIF_pt[bpmuif_index][loop], (evR_BPMUIF_enum)(bpmuif_index), Opt.Guardband, Opt.ExecutionMode);
		     
	       if ( EVt_CONNECTED_TO_TESTER == FALSE )
    		  measValue[bpmuif_index][loop][channel] = BPMUIF_pt[bpmuif_index][loop];
	       else
    		  measValue[bpmuif_index][loop][channel] = measValue[bpmuif_index][loop][channel]/ppmu_resistor; 
		     
	       if(!tester->DLog (testIncr,                                //int testINumber, 
				datastr,                                  //const char * testName, 
				measValue[bpmuif_index][loop][channel], //double value, 
				min_limit,                                //double minVal, 
				max_limit,                                //double maxVal, 
				U_A,                                      //STI_UNITS units, 
				testattr,                                 //const char * comment, 
				slot,                                     //int slot, 
				dlog_channel) ){                               //int pin, 
		  
    		  pin_result[loop][channel].ppmufi[bpmuif_index] = DcvFail;
    		  Tst_result  = DcvFail;
	       } 
	       else if ( Tst_result != DcvFail )
    		  Tst_result = DcvPass;
	       
	       sprintf(brkstr, "\nPPMU Current Force\npin = %d\nforced value   = %6.4f A\nmeasured value = %6.4f A", dlog_channel, BPMUIF_pt[bpmuif_index][loop], measValue[bpmuif_index][loop][channel] );
	       BreakPoint_Levels(!(boolean)pin_result[loop][channel].ppmufi[bpmuif_index], brkstr);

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
	       write_int(BPMUCFG,    pin, 0x20AA);//clear bits 
	       write_int(BPMUFSCOMP, pin, 0x54);//clear bits 
// 	       write_int(BPMUDRVCFG, pin, 0xCC0);//restore sel_RT bits 		  
	    }//pin loop
	 }  //cal point loop
      } //for(bpmuif_index)


      //---------------------------------------------	    
      // Calculate and load the calibration factors    
      //---------------------------------------------      
      if( Opt.SaveCalfile ){
	 HsioDCVcalData cal;
	 HsioBoardCalData::ppmuFI FI;//calfactors

	 pinInfoByPin.Start();
	 for ( pin = pinInfoByPin.Next(); !pinInfoByPin.Done(); pin = pinInfoByPin.Next() ) {
	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return DcvNotDone; }
	    
	    pinTC = pin.GetTCResource();	
	    channel = getChanNum(pinTC);
	    brdIndex = HSIOSupport::ConvertResourceToBoardIndex(pinTC, FALSE);
	    cal.GetXML(pin, FI );
	    
	    for ( bpmuif_index = bpmuif_start; bpmuif_index <= bpmuif_stop; bpmuif_index++ ) {
            bool savem = Opt.resetCalFactors;
            HsioBoardCalData::ppmuFI::gainOff gof;

            for (int j = 0; j <  NUM_FICAL_POINTS; ++j)
                if (pin_result[HIGH_PT][channel].ppmufi[bpmuif_index] != DcvPass)
                    savem = false;
	       if (savem ) {
    		     if ( EVt_CONNECTED_TO_TESTER == FALSE ){
        			gof.m_gain    = 1.01 + (channel/1000.0);
        			gof.m_offset  = 0.00001 + channel/100000.0;
    		     }
                 else{

                     gof.m_gain = (BPMUIF_pt[bpmuif_index][HIGH_PT] - BPMUIF_pt[bpmuif_index][LOW_PT]) 
                            / (measValue[bpmuif_index][HIGH_PT][channel] - measValue[bpmuif_index][LOW_PT][channel]);

		     if(bibbLegacyMode[brdIndex]){
			gof.m_offset = -(gof.m_gain*1.125) * (measValue[bpmuif_index][FZERO_LO_PT][channel] + measValue[bpmuif_index][FZERO_HI_PT][channel]) / 2;
		     }else{
			gof.m_offset = -gof.m_gain * (measValue[bpmuif_index][FZERO_LO_PT][channel] + measValue[bpmuif_index][FZERO_HI_PT][channel]) / 2;
		     }
		 }
		     if(bibbLegacyMode[brdIndex]){
 			gof.m_offset =gof.m_offset/1.125;
		     }else{
 			gof.m_offset =gof.m_offset;
		     }
		     if(bpmuif_index == EV_BP_IR7)
			FI.m_32ma.m_neg = FI.m_32ma.m_pos = gof;
		     else
			FI.m_8ma.m_neg = FI.m_8ma.m_pos = gof;
	       }
	    } //for(bpmuif_index)
	    FI.SetHardware(pinTC);
	    cal.SetXML(pin, FI );
	 }//channel
      }
      //-------------------------------------------------	    
      // End - Calculate and load the calibration factors    
      //-------------------------------------------------      
      
   }//end PPMU FI Calibration
//    if (results != NULL) delete results;
   return(Tst_result);   
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


//////////////////////////////////////////////
//                                          //
//            PPMU Measure Current          //
//                                          //
//////////////////////////////////////////////

void PpmuMICal::setup()
{
}
void PpmuMICal::cleanup()
{
}
DcvStatus PpmuMICal::Test()
{
   return PpmuCurrentMeasureCal(TestOpt);   
}


DcvStatus PpmuCurrentMeasureCal(Opt_struct Opt)
{
   DcvStatus         Tst_result          = DcvNotDone;
   boolean           save_cal_factors    = TRUE;
   float             addGain = 1.0;
   int               pins;
   char              datastr[1024];
   char              tmpStr[1024];
   char              brkstr[1024];
   char              testattr[64];
   float             max_limit = 0.0;
   float             min_limit = 0.0;

//    DCV_PlotFile *results = new DCV_PlotFile(Opt.GeneratePlotData);

   EV_Pgid      pin;
   EV_Pgid      test_pins = Opt.test_pins;// AllPins.DlogGroup();
   evPinIterator pinInfoByPin(Opt.test_pins);

   int32        testIncr = 0;
   int32        pinTC  = 0;
   int32        thloop = ev_ts->UserConfig.test_head, loop = 0;   

   int          channel      = 0;
   int          avgs = 1000;

   int          bpmuadc_index   = 0;
   int          bpmuadc_start   = 0;
   int          bpmuadc_stop    = 0;
   int          ppmucm_index   = 0;
   int          ppmucm_start   = 0;
   int          ppmucm_stop    = 0;
   double       forceVoltage   = 0.0;
   double       R7_res         = 0.0;
   double       R6_res         = 0.0;


   if ( test_pins.NumPins() > 0 ) {//if (pins>0)      
      float        PPMUCM_pt[NUM_MICAL_POINTS] = {-1.0, 3.0, 0.0};
      
      float        BPMUADC_pt[EV_BPMUADC_MAX_INDEX][NUM_MICAL_POINTS];
	 
      float ppmu_resistor = 1.0;
      float ppmu_res_nom  = 1.0;
      float res_tol       = 0.0;
      float voltageForce  = 0.0;
      float fvDelay  = 10.0e-3;

      float   i_range[EV_BPMUADC_MAX_INDEX];
      char    i_range_str[EV_BPMUADC_MAX_INDEX][1024];
      
      ev_multi_float ppmu_meas;
      double   adc_meas[MAX_SYS_HSIO_QTY];   //one per card           
      
      float  measValue[EV_BPMUADC_MAX_INDEX][NUM_MICAL_POINTS][MAX_TESTER_PINS_ARRAYSIZE_HSIO];
      float  expectValue[EV_BPMUADC_MAX_INDEX][NUM_MICAL_POINTS][MAX_TESTER_PINS_ARRAYSIZE_HSIO];      
      
      if(Opt.Enable_MeasureCurrent_RngA)  bpmuadc_start = ppmucm_start = EV_BP_ADCIM7;
      else  bpmuadc_start = ppmucm_start = EV_BP_ADCIM6;
      if(Opt.Enable_MeasureCurrent_RngB)  bpmuadc_stop = ppmucm_stop = EV_BP_ADCIM6;
      else  bpmuadc_stop = ppmucm_stop = EV_BP_ADCIM7;
      if(Opt.Enable_MeasureCurrent_RngC) {
         bpmuadc_start = ppmucm_start = EV_BP_ADCIM1;
         bpmuadc_stop = ppmucm_stop = EV_BP_ADCIM1;
         fvDelay  = 100.0e-3;//settling delay due to low current and capacitors on the path
      }
      
      sprintf(i_range_str[EV_BP_ADCIM7], "Range A");
      sprintf(i_range_str[EV_BP_ADCIM6], "Range B");
      sprintf(i_range_str[EV_BP_ADCIM1], "Range C");

      double cmrr_val[EV_BPMUADC_MAX_INDEX][MAX_TESTER_PINS_ARRAYSIZE_HSIO];
      
      for ( bpmuadc_index = bpmuadc_start; bpmuadc_index <= bpmuadc_stop; bpmuadc_index++ ){
	 i_range[bpmuadc_index] = reg_limits[BPMUADC+bpmuadc_index].max_limit * 0.45;  // A/D current ranges are twice what the etic knows about KB 8/6/2010
	 for(int ii=0; ii<MAX_TESTER_PINS_ARRAYSIZE_HSIO;ii++)
	    cmrr_val[bpmuadc_index][ii] = 0.0;
      }

      EVc_TestResults pin_result;
      UTL_RESOURCE_MANAGER *utl = UTL_RESOURCE_MANAGER::instance();
      
      
      BPMUADC_pt[EV_BP_ADCIM7][HIGH_PT] = Opt.MI_rangeA_high_pt;
      BPMUADC_pt[EV_BP_ADCIM7][LOW_PT]  = Opt.MI_rangeA_low_pt;
      BPMUADC_pt[EV_BP_ADCIM7][MZERO_PT]  = 0.0;
      BPMUADC_pt[EV_BP_ADCIM6][HIGH_PT] = Opt.MI_rangeB_high_pt;
      BPMUADC_pt[EV_BP_ADCIM6][LOW_PT]  = Opt.MI_rangeB_low_pt;
      BPMUADC_pt[EV_BP_ADCIM6][MZERO_PT]  = 0.0;
      BPMUADC_pt[EV_BP_ADCIM1][HIGH_PT] = Opt.MI_rangeC_high_pt;
      BPMUADC_pt[EV_BP_ADCIM1][LOW_PT]  = Opt.MI_rangeC_low_pt;
      BPMUADC_pt[EV_BP_ADCIM1][MZERO_PT]  = 0.0;
      
      // **************************** Calibration Structure Initialization *****************************     
      if ( Opt.Enable_CMRR_Cal )  InitCalData(EVc_PpmuCMRR_Cal, Opt, pin_result); //initialize and load calfactors
      else InitCalData(EVc_PpmuMI_Cal, Opt, pin_result);   //initialize and load calfactors      

 
      
      //// ***********************
      ////  PPMU CMRR CALIBRATION
      //// ***********************
	 if ( Opt.Enable_CMRR_Cal ) {
	    sprintf(datastr, "Calibrate PPMU CMRR");
	    tester->DLogTestSubtitle(datastr);

// 	    int32 testInc = PPMU_TEST_INC;//Logger.getTestID();
	    int32 slot = 0, dlog_channel = 0, channel = 0;
	    
	    for ( bpmuadc_index = bpmuadc_start; bpmuadc_index <= bpmuadc_stop; bpmuadc_index++ ) {
		  snprintf(datastr, sizeof(datastr), "  CMRR Cal (%s)",  i_range_str[bpmuadc_index]);
	       for ( loop = 0; loop < NUM_VCAL_POINTS;  loop++ ) { // Hi/Lo points for each range
		  sprintf(testattr, "CMRR @ %6.3fV", PPMUCM_pt[loop]);
		  testIncr++;		  
		  max_limit = GetPpmuMeasureAcc(0.0, (evR_BPMUADC_enum)(bpmuadc_index), Opt.Guardband, Opt.ExecutionMode);
		  min_limit = -GetPpmuMeasureAcc(0.0, (evR_BPMUADC_enum)(bpmuadc_index), Opt.Guardband, Opt.ExecutionMode);
		  
		  pinInfoByPin.Start();
		  for ( pin = pinInfoByPin.Next(); !pinInfoByPin.Done(); pin = pinInfoByPin.Next() ) {
		     pinTC = pin.GetTCResource();
		     utl->GetSlotAndChannel(pinTC, slot, dlog_channel);
	       dlog_channel++; // the pins should be 1 based
		 //     slot = getDigitalSlotNum(pinTC);
// 		     card_channel = getPinNumberOnCard(pinTC);
		     channel = getChanNum(pinTC);

		     //This dummy set FI is needed for MI diags to be able to do a stand alone run.
		     serdes_current_ppmu(pin,                           //pin_def
					 0.0,          //value avoiding voltmeter mode
					 i_range[bpmuadc_index],         //i_range
					 TR_NO_FLOAT,                   //v_range
					 TR_NO_FLOAT,                   //v_lim_lo
					 TR_NO_FLOAT,                   //v_lim_hi
					 APPLY,                         //ev_RTLS_on_off state
					 1e-3);                        //delay		

		     serdes_voltage_ppmu(pin,//pgid
					 PPMUCM_pt[loop],//value
					 PPMUCM_pt[loop],//v_range
					 i_range[bpmuadc_index],//i_range
					 TR_NO_FLOAT,//clamp_lo
					 TR_NO_FLOAT,//clamp_hi
					 APPLY,//ev_RTLS_on_off_state 
					 fvDelay);//delay
		     
		     
		     ppmu_meas = measure_serdes_current_ppmu (pin,//pgid
							      i_range[bpmuadc_index],//i_range
							      avgs,//averages
							      OO_NC,//ev_RTLS_on_off_state
							      PARALLEL,//ev_RTLS_meas_method method
							      10e-3);//delay
		     		     
		     if ( EVt_CONNECTED_TO_TESTER == FALSE )
			measValue[bpmuadc_index][loop][channel] = loop * 1.0e-12 * channel * bpmuadc_index;
		     else
			measValue[bpmuadc_index][loop][channel] = ppmu_meas;
		     
		     if(!tester->DLog (testIncr,                                //int testINumber, 
				      datastr,                                  //const char * testName, 
				      measValue[bpmuadc_index][loop][channel],//double value, 
				      min_limit,                                //double minVal, 
				      max_limit,                                //double maxVal, 
				      U_A,                                      //STI_UNITS units, 
				      testattr,                                 //const char * comment, 
				      slot,                                     //int slot, 
				      dlog_channel) ){                               //int pin 
			pin_result[loop][channel].ppmucm[bpmuadc_index] = DcvFail;
			Tst_result  = DcvFail;
		     } else if ( Tst_result != DcvFail )
			Tst_result = DcvPass;
		     BreakPoint_Levels(!(boolean)pin_result[loop][channel].ppmucm[bpmuadc_index], "PPMU CMRR Cal");
		     
		     serdes_voltage_ppmu(pin,   //pgid
					 TR_NO_FLOAT, //value
					 TR_NO_FLOAT, //v_range
					 TR_NO_FLOAT, //i_range
					 TR_NO_FLOAT, //clamp_lo
					 TR_NO_FLOAT, //clamp_hi
					 REMOVE,      //ev_RTLS_on_off_state 
					 3.0e-3);     //delay
		  }		  
	       }//for(loop)
	    } //for(bpmuadc_index)
// 	    double cmrr_val = 0.0;

// 	    for ( bpmuadc_index = bpmuadc_start; bpmuadc_index <= bpmuadc_stop; bpmuadc_index++ ) {
// 	       testIncr++;
// 	       sprintf(datastr, " CMRR Cal (%s)",  i_range_str[bpmuadc_index]);
// 	       sprintf(testattr, " CMRR Cal (%s)",  i_range_str[bpmuadc_index]);

//calculate and write cal to hardware
	    HsioDCVcalData cal;
	    HsioBoardCalData::ppmuMI MI;//calfactors
            int32 tid_save = testIncr;

	    pinInfoByPin.Start();
	    for ( pin = pinInfoByPin.Next(); !pinInfoByPin.Done(); pin = pinInfoByPin.Next() ) {
	       if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return DcvNotDone; }
	       pinTC = pin.GetTCResource();
	       utl->GetSlotAndChannel(pinTC, slot, dlog_channel);
	       dlog_channel++; // the pins should be 1 based

	       channel = getChanNum(pinTC);
               testIncr = tid_save; // set to the correct value at the begining of each pass thru the channel loop
	       cal.GetXML(pin, MI );
	    
	       for ( bpmuadc_index = bpmuadc_start; bpmuadc_index <= bpmuadc_stop; bpmuadc_index++ ) {
		  testIncr++;
		  snprintf(datastr, sizeof(datastr), " CMRR Cal (%s)",  i_range_str[bpmuadc_index]);
		  snprintf(testattr, sizeof(testattr), " CMRR Cal (%s)",  i_range_str[bpmuadc_index]);

		  if ( (pin_result[HIGH_PT][channel].ppmucm[bpmuadc_index] == DcvPass) && (pin_result[LOW_PT][channel].ppmucm[bpmuadc_index] == DcvPass) ) {
		     cmrr_val[bpmuadc_index][channel] = -(measValue[bpmuadc_index][HIGH_PT][channel] - measValue[bpmuadc_index][LOW_PT][channel])/(PPMUCM_pt[1]-PPMUCM_pt[0]);

		  
		     max_limit = GetPpmuCMRRAcc(0.0, (evR_BPMUADC_enum)bpmuadc_index, Opt.Guardband);
		     min_limit = -GetPpmuCMRRAcc(0.0, (evR_BPMUADC_enum)bpmuadc_index, Opt.Guardband);
		     if(!tester->DLog (testIncr,       //int testINumber, 
				       datastr,         //const char * testName, 
				       cmrr_val[bpmuadc_index][channel],        //double value, 
				       min_limit,       //double minVal, 
				       max_limit,       //double maxVal, 
				       U_A,             //STI_UNITS units, 
				       testattr,        //const char * comment, 
				       slot,            //int slot, 
				       dlog_channel) ){      //int pin 
			pin_result[HIGH_PT][channel].ppmucm[bpmuadc_index] = pin_result[LOW_PT][channel].ppmucm[bpmuadc_index] = DcvFail;
			Tst_result  = DcvFail;
		     } else if ( Tst_result != DcvFail )
			Tst_result = DcvPass;
		     
		     if( bpmuadc_index == EV_BP_ADCIM7)  MI.m_32ma.m_cmrr.m_offset = MI.m_32ma.m_cmrr.m_gain = cmrr_val[bpmuadc_index][channel];
		     else if( bpmuadc_index == EV_BP_ADCIM1)  MI.m_8ua.m_cmrr.m_offset = MI.m_8ua.m_cmrr.m_gain = cmrr_val[bpmuadc_index][channel];
		     else  MI.m_8ma.m_cmrr.m_offset = MI.m_8ma.m_cmrr.m_gain = cmrr_val[bpmuadc_index][channel];

		   //   if(Tst_result == DcvPass){
// 			MI.SetHardware(pinTC); // write hardware
//  			cal.SetXML(pin, MI );
// 		     }		   
		  }else{//failed - don't write hardware
		     cmrr_val[bpmuadc_index][channel] = 0.0;
		  }//pin_result
	       } //for(bpmuadc_index)
	       if(Tst_result == DcvPass){
		  MI.SetHardware(pinTC); // write hardware
		  cal.SetXML(pin, MI );
	       } 
	    }//channel loop
	 }//end CMRR
      
      
//**************************************************************************************************************************************************************************          
	   
//// ***********************
////  PPMU IM CALIBRATION
	   
////  positive and negative side calfactors will be done with a common point of 0A. Therefore 3 points will be measured and 2 sets of calfactors generated.
	   
//// ***********************
     double shift_val[EV_BPMUADC_MAX_INDEX][NUM_MICAL_POINTS];
	 
      //       if ( Opt.Enable_PPMU_IM_Cal && Opt.resetCalFactors) {	    	    
      for ( bpmuadc_index = bpmuadc_start; bpmuadc_index <= bpmuadc_stop; bpmuadc_index++ ) { //range loop
	 snprintf(datastr, sizeof(datastr), "Calibrate PPMU Current Measure %s", i_range_str[bpmuadc_index]);
	 tester->DLogTestSubtitle(datastr);
	 
	 int32 slot = 0, dlog_channel = 0, brdIndex = 0;
	 
	 for ( loop = 0; loop < NUM_MICAL_POINTS;  loop++ ) { // Hi/Lo/zero points for each range
	    testIncr++;
	    pinInfoByPin.Start();
	    for ( pin = pinInfoByPin.Next(); !pinInfoByPin.Done(); pin = pinInfoByPin.Next() ) {
	       if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return DcvNotDone; }
	       pinTC = pin.GetTCResource();
	       utl->GetSlotAndChannel(pinTC, slot, dlog_channel);
	       dlog_channel++; // the pins should be 1 based

	       brdIndex = HSIOSupport::ConvertResourceToBoardIndex(pinTC, FALSE);
	       channel = getChanNum(pinTC);
	       
	       if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return DcvNotDone; }

	       //This dummy set FI is needed for MI diags to be able to do a stand alone run.
	       serdes_current_ppmu(pin,                           //pin_def
				   0.0,          //value avoiding voltmeter mode
				   i_range[bpmuadc_index],         //i_range
				   TR_NO_FLOAT,                   //v_range
				   TR_NO_FLOAT,                   //v_lim_lo
				   TR_NO_FLOAT,                   //v_lim_hi
				   APPLY,                         //ev_RTLS_on_off state
				   1e-3);                        //delay		 

	       if(loop == MZERO_PT){
		  write_int(BCALRLYCTL, pin, 0x8422);//open relays and set DPDT switch to default position
		  voltageForce = 0.0; // at cal point 3 we should have VF = 0.0V, no resistor connected
		  voltageForce = BPMUADC_pt[bpmuadc_index][loop] = 0.0;
		  ppmu_resistor = 1.0;		     
	       }else{
		  if( BPMUADC_pt[bpmuadc_index][loop] < 0.0 ){//NEG current
		     if( bpmuadc_index == EV_BP_ADCIM7){
			write_int(BCALRLYCTL, pin, ((0x60<<9) | 0x30));//F3 S3, VREF25
			ppmu_res_nom = DCV_R7_RES+40.0;//add 20 ohm relay in path + other
			ppmu_resistor = Opt.r32ma_cal_res[brdIndex];  //calibrated Rng A resistor;
		     }else if( bpmuadc_index == EV_BP_ADCIM6){
			write_int(BCALRLYCTL, pin, ((0xA0<<8) | 0x30));//F8 S8, VREF25
			ppmu_res_nom = DCV_R6_RES+40.0;//add 20 ohm relay in path + other
			ppmu_resistor = Opt.r8ma_cal_res[brdIndex];  //calibrated Rng B resistor;
		     }else if( bpmuadc_index == EV_BP_ADCIM1){
		     write_int(BCALRLYCTL, pin, ((0x88<<8) | 0x30));//F5 VREF25
		     ppmu_res_nom = DCV_R4_RES+40.0+62500.0;//add 20 ohm relay in path + MI internal sense resistor
		     ppmu_resistor = Opt.r500ua_cal_res[brdIndex];  //calibrated Rng C resistor;
		  }
		     voltageForce = (BPMUADC_pt[bpmuadc_index][loop] * ppmu_res_nom) + 2.5;
		  }else{ //POS current
		     if( bpmuadc_index == EV_BP_ADCIM7){
			write_int(BCALRLYCTL, pin, ((0x60<<9) | 0x20));//F3 S3, GND
			ppmu_res_nom = DCV_R7_RES+40.0;//add 20 ohm relay in path + other
			ppmu_resistor = Opt.r32ma_cal_res[brdIndex];  //calibrated Rng A resistor;
		     }else if( bpmuadc_index == EV_BP_ADCIM6){
			write_int(BCALRLYCTL, pin, ((0xA0<<8) | 0x20));//F8 S8, GND
			ppmu_res_nom = DCV_R6_RES+40.0;//add 20 ohm relay in path + other
			ppmu_resistor = Opt.r8ma_cal_res[brdIndex];  //calibrated Rng B resistor;
		     }else if( bpmuadc_index == EV_BP_ADCIM1){
		     write_int(BCALRLYCTL, pin, ((0x88<<8) | 0x20));//F5 GND
		     ppmu_res_nom = DCV_R4_RES+40.0+62500.0;//add 20 ohm relay in path + MI internal sense resistor
		     ppmu_resistor = Opt.r500ua_cal_res[brdIndex];  //calibrated Rng C resistor;
		  }
		     voltageForce = (BPMUADC_pt[bpmuadc_index][loop] * ppmu_res_nom);
		  }
	       }
	       
	       //need to make sure the voltage sense is local to the ppmu and not connected to the cal bus sense line 
	       //because adc will be removing it for one of its measurements
	       serdes_voltage_ppmu(pin,//pgid
				   voltageForce,//value
				   voltageForce,//v_range
				   i_range[bpmuadc_index],//i_range
				   TR_NO_FLOAT,//clamp_lo
				   TR_NO_FLOAT,//clamp_hi
				   APPLY,//ev_RTLS_on_off_state 
				   fvDelay);//delay
	       
	       write_int(BPMUCFG,    pin, 0x3000);//disable sense bit 
	       //nbg	       write_int(BPMUDRVCFG, pin, 0x80);//clear sel_RT_En bit 
	       write_int(BPMUFSCOMP, pin, 0x5);//set Con_EF_F
	       write_int(BPMUCHDIAG, pin, 0x1800);//set Con_FS bit
	       waitForBpestBusy(pin, (ANY_BUSY|FIFO_NOT_EMPTY));
	       
	       sprintf(datastr, "  IM Cal");
	       if (fabs(BPMUADC_pt[bpmuadc_index][loop]) < 1e-3)
		  sprintf(testattr, "IM Cal @ %6.2f uA", (BPMUADC_pt[bpmuadc_index][loop]*1.0e6));
	       else
		  sprintf(testattr, "IM Cal @ %6.2f mA", (BPMUADC_pt[bpmuadc_index][loop]*1.0e3));
	       
	       ppmu_meas = measure_serdes_current_ppmu (pin,//pgid
							i_range[bpmuadc_index],//i_range
							avgs,//averages
							OO_NC,//ev_RTLS_on_off_state
							PARALLEL,//ev_RTLS_meas_method method
							10e-3);//delay
	       
	       //measure voltage across load resistor
	       if(loop == MZERO_PT)
		  expectValue[bpmuadc_index][loop][channel] = adc_meas[brdIndex] = 0.0;
	       else{
		  write_int(BPMUCFG, pin, 0x8);//set MV for ADC 
		  write_int(BPMUMON, pin, 0x4 << 6); // disconnect external sens from ground KB 7/26/2010
		  if(bpmuadc_index == EV_BP_ADCIM6){ write_int(BCALRLYCTL, pin, (0x5<<8)); }//S8
		  else if(bpmuadc_index == EV_BP_ADCIM7){ write_int(BCALRLYCTL, pin, (0x6<<8)); }//S3
		  else if(bpmuadc_index == EV_BP_ADCIM1){ write_int(BCALRLYCTL, pin, ((0x1 << 10) | (0x1 << 6))); }//S5

		  dcv_ConnectADC(pin, POS_CAL_HS, NEG_CAL_LS);
		  dcv_MeasureADC(pin, adc_meas, 1000, 3.0e-3);//measure voltage on high-side of resistor
		  
		  sprintf(brkstr, "\nPPMU Current Measure\nMeasure voltage on high-side of resistor with ADC\npin = %d\nforced voltage   = %6.4f V\nmeasured voltage = %6.4f V", dlog_channel, voltageForce, adc_meas[brdIndex] );
		  BreakPoint_Levels(TRUE, brkstr);
		  
		  expectValue[bpmuadc_index][loop][channel] = adc_meas[brdIndex];
		  
// 		  if(BPMUADC_pt[bpmuadc_index][loop] < 0.0 ){//Neg Current 
		     if(bpmuadc_index == EV_BP_ADCIM7){ write_int(BCALRLYCTL, pin, (0x5<<8)); }//S8
		     else { write_int(BCALRLYCTL, pin, (0x6<<8)); }//S3
		     dcv_MeasureADC(pin, adc_meas, 1000, 3.0e-3);//measure voltage on low-side of resistor
		     sprintf(brkstr, "\nPPMU Current Measure\nMeasure voltage on low-side of resistor with ADC\npin = %d\nforced voltage   = %6.4f V\nmeasured voltage = %6.4f V", dlog_channel, voltageForce, adc_meas[brdIndex] );
		     BreakPoint_Levels(TRUE, brkstr);
		     
		     expectValue[bpmuadc_index][loop][channel] -= adc_meas[brdIndex];
// 		  }
	       }
	       
	       if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return DcvNotDone; }
	       
	       if(loop != MZERO_PT)
		  expectValue[bpmuadc_index][loop][channel] = expectValue[bpmuadc_index][loop][channel] / ppmu_resistor;		     
	       
	       if ( EVt_CONNECTED_TO_TESTER == FALSE )
		  expectValue[bpmuadc_index][loop][channel] = BPMUADC_pt[bpmuadc_index][loop];
	       
	       shift_val[bpmuadc_index][loop] = expectValue[bpmuadc_index][loop][channel] - BPMUADC_pt[bpmuadc_index][loop];
	       
	       max_limit =  BPMUADC_pt[bpmuadc_index][loop] + GetPpmuMeasureAcc(BPMUADC_pt[bpmuadc_index][loop], (evR_BPMUADC_enum)bpmuadc_index, Opt.Guardband, Opt.ExecutionMode);
	       min_limit =  BPMUADC_pt[bpmuadc_index][loop] - GetPpmuMeasureAcc(BPMUADC_pt[bpmuadc_index][loop], (evR_BPMUADC_enum)bpmuadc_index, Opt.Guardband, Opt.ExecutionMode);
	       
	       if ( EVt_CONNECTED_TO_TESTER == FALSE )
		  measValue[bpmuadc_index][loop][channel] = BPMUADC_pt[bpmuadc_index][loop];
	       else
		  measValue[bpmuadc_index][loop][channel] = (double)ppmu_meas;
	       
	       if(!tester->DLog (testIncr,                            //int testINumber, 
				 datastr,                              //const char * testName, 
				 measValue[bpmuadc_index][loop][channel] - shift_val[bpmuadc_index][loop],//double value, 
				 min_limit,                            //double minVal, 
				 max_limit,                            //double maxVal, 
				 U_A,                                  //STI_UNITS units, 
				 testattr,                             //const char * comment, 
				 slot,                                 //int slot, 
				 dlog_channel) ){                           //int pin, 
		  
		  pin_result[loop][channel].ppmumi[bpmuadc_index] = DcvFail;
		  Tst_result  = DcvFail;
	       } else if ( Tst_result != DcvFail )
		  Tst_result = DcvPass;

	       sprintf(brkstr, "\nPPMU Current Measure\npin = %d\nforced value   = %6.4f A\nmeasured value = %6.4f A", dlog_channel, expectValue[bpmuadc_index][loop][channel], measValue[bpmuadc_index][loop][channel] + shift_val[bpmuadc_index][loop] );
	       BreakPoint_Levels(!(boolean)pin_result[loop][channel].ppmumi[bpmuadc_index], brkstr);
	       
	       dcv_DisconnectADC(pin, POS_DISCONNECT_ALL, NEG_DISCONNECT_ALL);
	       serdes_voltage_ppmu(pin,        //pgid
				   TR_NO_FLOAT,//value
				   TR_NO_FLOAT,//v_range
				   TR_NO_FLOAT,//i_range
				   TR_NO_FLOAT,//clamp_lo
				   TR_NO_FLOAT,//clamp_hi
				   REMOVE,     //ev_RTLS_on_off_state 
				   3.0e-3);    //delay
	       
	       write_int(BCALRLYCTL, pin, 0x8420);//disconnect cal resistors		  
	       write_int(BPMUCFG,    pin, 0x20AA);//clear bits 
	       write_int(BPMUFSCOMP, pin, 0x54);//clear bits 
// 	       write_int(BPMUDRVCFG, pin, 0xCC0);//restore sel_RT bits 
	       write_int(BPMUCHDIAG, pin, 0x1000);//clear Con_FS bit
	    }//pin loop
	 }  //cal point loop
      } //for(bpmuadc_index)
	 
      //---------------------------------------------	    
      // Calculate and load the calibration factors    
      //---------------------------------------------      
      if( Opt.SaveCalfile ){
	 HsioDCVcalData cal;
	 HsioBoardCalData::ppmuMI MI;//calfactors
	 boolean write_cal_factors = TRUE;
	 
	 pinInfoByPin.Start();
	 for ( pin = pinInfoByPin.Next(); !pinInfoByPin.Done(); pin = pinInfoByPin.Next() ) {
	    if ( tr_sp->reset_flag != EVs_RUN_MODE ){ return DcvNotDone; }
	    pinTC = pin.GetTCResource();
	    channel = getChanNum(pinTC);
	    cal.GetXML(pin, MI );

	    write_cal_factors = TRUE;	    
	    for ( bpmuadc_index = bpmuadc_start; bpmuadc_index <= bpmuadc_stop; bpmuadc_index++ ) { //range loop
	       
	       if( (pin_result[HIGH_PT][channel].ppmumi[bpmuadc_index] == DcvPass) && (pin_result[LOW_PT][channel].ppmumi[bpmuadc_index] == DcvPass) && (pin_result[HIGH_PT][channel].ppmucm[bpmuadc_index] == DcvPass) && (pin_result[LOW_PT][channel].ppmucm[bpmuadc_index] == DcvPass) ) {
		  if( write_cal_factors != FALSE )  write_cal_factors = TRUE;
		  if ( EVt_CONNECTED_TO_TESTER == FALSE ){
		     MI.m_32ma.m_neg.m_gain    = MI.m_32ma.m_pos.m_gain   = MI.m_8ma.m_neg.m_gain   = MI.m_8ma.m_pos.m_gain   = 1.01 + (channel/1000.0);
		     MI.m_32ma.m_neg.m_offset  = MI.m_32ma.m_pos.m_offset = MI.m_8ma.m_neg.m_offset = MI.m_8ma.m_pos.m_offset = 0.00001 + channel/100000.0;
		     MI.m_8ua.m_neg.m_gain   = MI.m_8ua.m_pos.m_gain   = 1.01 + (channel/1000.0);
		     MI.m_8ua.m_neg.m_offset = MI.m_8ua.m_pos.m_offset = 0.00001 + channel/100000.0;
		     MI.m_32ma.m_cmrr.m_offset = MI.m_32ma.m_cmrr.m_gain  = 0.001 + (channel/1000.0);
		     MI.m_8ma.m_cmrr.m_offset  = MI.m_8ma.m_cmrr.m_gain   = 0.001 + (channel/1000.0);
		     MI.m_8ua.m_cmrr.m_offset  = MI.m_8ua.m_cmrr.m_gain   = 0.001 + (channel/1000.0);

		  }else{
		     if( bpmuadc_index == EV_BP_ADCIM7){
			MI.m_32ma.m_pos.m_gain = MI.m_32ma.m_neg.m_gain = (expectValue[bpmuadc_index][HIGH_PT][channel] - expectValue[bpmuadc_index][LOW_PT][channel])/(measValue[bpmuadc_index][HIGH_PT][channel] - measValue[bpmuadc_index][LOW_PT][channel]);
			MI.m_32ma.m_pos.m_offset = MI.m_32ma.m_neg.m_offset = -measValue[bpmuadc_index][MZERO_PT][channel] * MI.m_32ma.m_pos.m_gain;
			if ( Opt.Enable_CMRR_Cal )  MI.m_32ma.m_cmrr.m_offset = MI.m_32ma.m_cmrr.m_gain = cmrr_val[bpmuadc_index][channel];
		     }else if( bpmuadc_index == EV_BP_ADCIM1){
			MI.m_8ua.m_pos.m_gain = MI.m_8ua.m_neg.m_gain = (expectValue[bpmuadc_index][HIGH_PT][channel] - expectValue[bpmuadc_index][LOW_PT][channel])/(measValue[bpmuadc_index][HIGH_PT][channel] - measValue[bpmuadc_index][LOW_PT][channel]);
			MI.m_8ua.m_pos.m_offset = MI.m_8ua.m_neg.m_offset = -measValue[bpmuadc_index][MZERO_PT][channel] * MI.m_8ua.m_pos.m_gain;
			if ( Opt.Enable_CMRR_Cal )  MI.m_8ua.m_cmrr.m_offset = MI.m_8ua.m_cmrr.m_gain = cmrr_val[bpmuadc_index][channel];
		     }else {
			MI.m_8ma.m_pos.m_gain = MI.m_8ma.m_neg.m_gain = (expectValue[bpmuadc_index][HIGH_PT][channel] - expectValue[bpmuadc_index][LOW_PT][channel])/(measValue[bpmuadc_index][HIGH_PT][channel] - measValue[bpmuadc_index][LOW_PT][channel]);
			MI.m_8ma.m_pos.m_offset = MI.m_8ma.m_neg.m_offset = -measValue[bpmuadc_index][MZERO_PT][channel] * MI.m_8ma.m_pos.m_gain;
			if ( Opt.Enable_CMRR_Cal )  MI.m_8ma.m_cmrr.m_offset = MI.m_8ma.m_cmrr.m_gain = cmrr_val[bpmuadc_index][channel];
		     }
		  }
	       }else{write_cal_factors = FALSE;}//pin_result loop
	    } //for(bpmuadc_index)
	    if( write_cal_factors == TRUE ){
	       MI.SetHardware(pinTC); // write hardware
	       cal.SetXML(pin, MI );
	    }
	 }//channel
      } //save calfile
      //-------------------------------------------------	    
      // End - Calculate and load the calibration factors    
      //-------------------------------------------------      
   }//if(pins>0)
//    if (results != NULL) delete results;
   return(Tst_result);   
}

//// ***********************
//// END PPMU IM CALIBRATION
//// ***********************




