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
// Module:  ppmuCalSupportFuncs.cxx
//
// Purpose: External functions for HSIO ppmu cal
//
// History:
//          20100310 -nbg- Rev. 1.0  Created.
//
////////////////////////////////////////////////////////////////////////////////////
#include "ppmuCalSupportFuncs.hxx"
#include "diags/x_series/hsio/hsioCal/test_methods/HsioDCVcalData.hxx"


void InitCalData(EVc_CalSelect cal_select,
                 Opt_struct &Opt,
                 EVc_TestResults &results)
{
   DcvStatus Tst_result = DcvNotDone;
   EV_Pgid test_pins = Opt.test_pins;
   EV_Pgid pin;
   int32 pinTC = 0;
   int   channel = 0;
   int loop, bpmuif_index = 0, ppmucm_index= 0, bpmuadc_index = 0;// index_offset = 0;

//    double       R6_res         = 0.0;
//    double       R7_res         = 0.0;


//    index_offset = 1;
//    R7_res = DCV_HSIO_PPMU_RES_RNGA;
//    R6_res = DCV_HSIO_PPMU_RES_RNGB;

   int bpmuif_start  = EV_BP_IR7;
   int bpmuif_stop   = EV_BP_MAX_INDEX;
   int bpmuadc_start = EV_BP_ADCIM7;
   int bpmuadc_stop  = EV_BPMUADC_MAX_INDEX;
   int ppmucm_start  = EV_BP_ADCIM7;
   int ppmucm_stop   = EV_BPMUADC_MAX_INDEX;


   // **************************** Calibration Structure Initialization *****************************     
   HsioBoardCalData::ppmuMV MV; // constructor sets values to default
   HsioBoardCalData::ppmuFV FV; // constructor sets values to default
   HsioBoardCalData::ppmuMI MI; // constructor sets values to default
   HsioBoardCalData::ppmuFI FI; // constructor sets values to default
   HsioBoardCalData::ppmuVclamp Vcl; // constructor sets values to default
   HsioBoardCalData::ppmuIclamp Icl; // constructor sets values to default


   HsioDCVcalData cal;
   evPinIterator pinInfoByPin(test_pins);

   pinInfoByPin.Start();

   for ( pin = pinInfoByPin.Next(); !pinInfoByPin.Done(); pin = pinInfoByPin.Next() ) {
      if ( tr_sp->reset_flag != EVs_RUN_MODE ) return;
      
      pinTC = pin.GetTCResource();
      channel = getChanNum(pinTC);	    

      switch(cal_select){	    
         case EVc_PpmuMV_Cal:
	    for ( loop = 0; loop < NUM_VCAL_POINTS; loop++ )
	       results[loop][channel].ppmumv  = DcvPass;
 	 MV.SetHardware(pinTC); // calls OnSetHardware() to do the writes
	    break;
         
         case EVc_PpmuFV_Cal:
	    for ( loop = 0; loop < NUM_VCAL_POINTS; loop++ )
	       results[loop][channel].ppmufv  = DcvPass;
 	 FV.SetHardware(pinTC); // calls OnSetHardware() to do the writes
	    break;
         
	 case EVc_PpmuMI_Cal:
	    for ( loop = 0; loop < NUM_MICAL_POINTS; loop++ ) {
	       for ( bpmuadc_index = bpmuadc_start; bpmuadc_index < bpmuadc_stop; bpmuadc_index++ )
		  results[loop][channel].ppmumi[bpmuadc_index]  = DcvPass;   
	    }      
	    cal.GetXML(pin, MI );
	    if(Opt.Enable_MeasureCurrent_RngA){
	       MI.m_32ma.m_neg.m_gain = MI.m_32ma.m_pos.m_gain = 1.0;
	       MI.m_32ma.m_neg.m_offset = MI.m_32ma.m_pos.m_offset = 0.0;
	    }
	    if(Opt.Enable_MeasureCurrent_RngB){
	       MI.m_8ma.m_neg.m_gain   = MI.m_8ma.m_pos.m_gain = 1.0;
	       MI.m_8ma.m_neg.m_offset = MI.m_8ma.m_pos.m_offset = 0.0;
	    }
	    if(Opt.Enable_MeasureCurrent_RngC){
	       MI.m_8ua.m_neg.m_gain   = MI.m_8ua.m_pos.m_gain = 1.0;
	       MI.m_8ua.m_neg.m_offset = MI.m_8ua.m_pos.m_offset = 0.0;
	    }
	    cal.SetXML(pin, MI );
	    MI.SetHardware(pin); // write hardware
	    break;

         case EVc_PpmuFI_Cal:	
	    for ( loop = 0; loop < NUM_FICAL_POINTS; loop++ ) {
	       for ( bpmuif_index = bpmuif_start; bpmuif_index < bpmuif_stop; bpmuif_index++ )
		  results[loop][channel].ppmufi[bpmuif_index]  = DcvPass;
	    }       
	    cal.GetXML(pin, FI );
	    if(Opt.Enable_ForceCurrent_RngA){
	       FI.m_32ma.m_neg.m_gain = FI.m_32ma.m_pos.m_gain = 1.0;
	       FI.m_32ma.m_neg.m_offset = FI.m_32ma.m_pos.m_offset = 0.0;
	    }
	    if(Opt.Enable_ForceCurrent_RngB){
	       FI.m_8ma.m_neg.m_gain   = FI.m_8ma.m_pos.m_gain = 1.0;
	       FI.m_8ma.m_neg.m_offset = FI.m_8ma.m_pos.m_offset = 0.0;
	    }
	    cal.SetXML(pin, FI );
	 FI.SetHardware(pinTC); // calls OnSetHardware() to do the writes
	    break;

         case EVc_PpmuCMRR_Cal:
	    cal.GetXML(pin, MI );
	    if(Opt.Enable_MeasureCurrent_RngA){
	       MI.m_32ma.m_cmrr.m_offset = MI.m_32ma.m_cmrr.m_gain = 0.0;
	       MI.m_32ma.m_neg.m_gain = MI.m_32ma.m_pos.m_gain = 1.0;
	       MI.m_32ma.m_neg.m_offset = MI.m_32ma.m_pos.m_offset = 0.0;
	    }
	    if(Opt.Enable_MeasureCurrent_RngB){
	       MI.m_8ma.m_cmrr.m_offset = MI.m_8ma.m_cmrr.m_gain = 0.0;
	       MI.m_8ma.m_neg.m_gain   = MI.m_8ma.m_pos.m_gain = 1.0;
	       MI.m_8ma.m_neg.m_offset = MI.m_8ma.m_pos.m_offset = 0.0;
	    }
	    if(Opt.Enable_MeasureCurrent_RngC){
	       MI.m_8ua.m_cmrr.m_offset = MI.m_8ua.m_cmrr.m_gain = 0.0;
	       MI.m_8ua.m_neg.m_gain   = MI.m_8ua.m_pos.m_gain = 1.0;
	       MI.m_8ua.m_neg.m_offset = MI.m_8ua.m_pos.m_offset = 0.0;
	    }
	    for ( loop = 0; loop < NUM_MICAL_POINTS; loop++ ) {
	       for ( ppmucm_index = bpmuadc_start; ppmucm_index < bpmuadc_stop; ppmucm_index++ ){
		  results[loop][channel].ppmucm[ppmucm_index]  = DcvPass;  
		  results[loop][channel].ppmumi[ppmucm_index]  = DcvPass;   
	       } 
	    }
 	    cal.SetXML(pin, MI );
	 MI.SetHardware(pinTC); // calls OnSetHardware() to do the writes
	    break;

	 case EVc_PpmuVClamp_Cal://need to update
	    for ( loop = 0; loop < NUM_VCAL_POINTS; loop++ ) {
	       results[loop][channel].ppmuvch = DcvPass;
	       results[loop][channel].ppmuvcl = DcvPass;
	    }
 	 Vcl.SetHardware(pinTC); // calls OnSetHardware() to do the writes
	    break;   
 	 case EVc_PpmuIClamp_Cal:
	    int range_idx = 0, iclamp_hilo = 0;
 
	    for ( bpmuadc_index = bpmuadc_start; bpmuadc_index < bpmuadc_stop; bpmuadc_index++ )
	    {
	       range_idx = bpmuadc_index - EV_BP_ADCIM7;//0(high range) or 1(low range) 
	       for ( iclamp_hilo = 0; iclamp_hilo < 2; iclamp_hilo++ ) {
		  results[range_idx][channel].ppmuich[iclamp_hilo] = DcvPass;
		  results[range_idx][channel].ppmuicl[iclamp_hilo] = DcvPass;
	       }
	    }
	    cal.GetXML(pin, Icl );
	    if(Opt.Enable_Current_Clamp_RngA){
	       Icl.m_32ma.m_hi.m_gain   = Icl.m_32ma.m_lo.m_gain = 1.0;
	       Icl.m_32ma.m_hi.m_offset = Icl.m_32ma.m_lo.m_offset = 0.0;
	    }
	    if(Opt.Enable_Current_Clamp_RngB){
	       Icl.m_8ma.m_hi.m_gain   = Icl.m_8ma.m_lo.m_gain = 1.0;
	       Icl.m_8ma.m_hi.m_offset = Icl.m_8ma.m_lo.m_offset = 0.0;
	    }
	    cal.SetXML(pin, Icl );
	 Icl.SetHardware(pinTC); // calls OnSetHardware() to do the writes
            break;
	    
      }  //switch(cal_select)
   }  //pin loop

   if (TR_DEBUG(LEVELS, BIT_2, FALSE))
      EV_BreakPoint("before cal - default cal factors loaded");
   // **************************** END Calibration Structure Initialization *****************************     
}  //InitCalData
