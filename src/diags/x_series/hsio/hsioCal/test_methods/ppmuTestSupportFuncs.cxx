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
// Module:  ppmuTestSupportFuncs.cxx
//
// Purpose: External functions for HSIO ppmu cal/ck/ver
//
// History:
//          20091117 -nbg- Rev. 1.0  Created.
//
////////////////////////////////////////////////////////////////////////////////////

#if !defined(STD_CAL_H)
#endif

#if !defined(PPMUTESTSUPPORTFUNCS_HXX)
#include "ppmuTestSupportFuncs.hxx"
#endif



float GetMaxGain(void)
{
      return(1.5);
}

float GetMinGain(void)
{
      return(0.5);
}


float GetPpmuCMRRAcc(float expected, evR_BPMUADC_enum range, int ppmu_guardband)
{
   float result = 0.0;
   switch ( range ) {
   case  EV_BP_ADCIM7:
      result = (expected + ((float)ppmu_guardband/100.0 * (fabs(expected * 0.01))) + 0.5e-3);//does this need update?
      break;
   case    EV_BP_ADCIM6:
      result = (expected + ((float)ppmu_guardband/100.0 * (fabs(expected * 0.01))) + 0.2e-3);//does this need update?
      break;
   case    EV_BP_ADCIM1:
      result = (expected + ((float)ppmu_guardband/100.0 * (fabs(expected * 0.01))) + 0.2e-6);
      break;
   default:
      result = 0.0;
      break;
   }
   return(result);

}
// Measure Voltage
float GetPpmuMeasureAcc(float expected, int ppmu_guardband, dcv_TM_Exec_Mode Execution_Mode)
{
   if (Execution_Mode == Verification)
      return ((float)(ppmu_guardband)/100.0 * 10.0e-3); //updated 6/3/10
   else
      return((float)ppmu_guardband/100.0 * 0.5);
}

// Measure Current
float GetPpmuMeasureAcc(float expected, evR_BPMUADC_enum range, int ppmu_guardband, dcv_TM_Exec_Mode Execution_Mode)
{
   float result = 0; 

   switch ( range ) {
   case EV_BP_ADCIM7:
      if ( Execution_Mode == Verification )
 	 result = (((float)ppmu_guardband/100.0) * (fabs(expected * 0.005) + (0.0025*0.032) )); //updated 3/4/10
      else
         result = (float)ppmu_guardband/100.0 * 12.0e-3; // NG 20120321
      break;

   case EV_BP_ADCIM6:
      if ( Execution_Mode == Verification )
	 result = (((float)ppmu_guardband/100.0) * (fabs(expected * 0.005) + (0.0025*0.008) )); //updated 3/4/10
      else
         result = (float)ppmu_guardband/100.0 * 3.0e-3; // NG 20120321
      break;

   case EV_BP_ADCIM1:
      if ( Execution_Mode == Verification )
	 result = (((float)ppmu_guardband/100.0) * (fabs(expected * 0.025) + 200.0e-9 ));
      else
         result = (float)ppmu_guardband/100.0 * 3.0e-6;
      break;

   default:
      result = 0.0;
      break;
   }  //switch ( range )
   return(result);
}

// Force Voltage
float GetPpmuForceAcc(float expected, int ppmu_guardband, dcv_TM_Exec_Mode Execution_Mode)
{
   if ( Execution_Mode == Verification )
      return ((float)(ppmu_guardband)/100 * 10.0e-3); //updated 6/3/10
   else
      return((float)ppmu_guardband/100 * 0.5);
}

// Force Current
float GetPpmuForceAcc(float expected, evR_BPMUIF_enum range, int ppmu_guardband, dcv_TM_Exec_Mode Execution_Mode)
{
   float result = 0;

   switch ( range ) {
   case EV_BP_IR7:
      if ( Execution_Mode == Verification )
 	 result = (((float)ppmu_guardband/100.0) * (0.0075*0.032) ); //updated 9/15/10
      else
         result = (float)ppmu_guardband/100.0 * 8.0e-3; // KB 9/9/10
      break;

   case EV_BP_IR6:
      if ( Execution_Mode == Verification )
 	 result = (((float)ppmu_guardband/100.0) * ((0.0075*0.008) )); //updated 8/31/10
      else
         result = (float)ppmu_guardband/100.0 * 2.0e-3;
      break;
   }
      return(result);
}

float GetPpmuVClampAcc(float expected, int ppmu_guardband, dcv_TM_Exec_Mode Execution_Mode)
{
   float result = 0;
 
   if ( Execution_Mode == Verification )
      result = ((float)ppmu_guardband/100 * (fabs(expected * 0.000) + 50.0e-3));//updated 7/15/2010
   else
      result = (float)ppmu_guardband/100 * 1.5;
   return(result);
}
float GetPpmuIClampAcc(float expected, evR_BPMUADC_enum range, int ppmu_guardband, dcv_TM_Exec_Mode Execution_Mode)
{
   float result = 0.0;
 
   if ( Execution_Mode == Verification ){
      switch ( range ) {
      case EV_BP_ADCIM7:
	 result = (float)ppmu_guardband/100 * 6.0e-3; //spec 38-42mA   //updated 3/10/10
	 break;
      case EV_BP_ADCIM6:
	 result = (float)ppmu_guardband/100 * 1.5e-3; //spec 9.5-10.5mA   //updated 3/10/10
	 break;
      }
   }else if( Execution_Mode == Calibration ){
      switch ( range ) {
      case EV_BP_ADCIM7:
	 result = (float)ppmu_guardband/100 * 15.0e-3; //cal spec  //updated 1/5/11
	 break;
      case EV_BP_ADCIM6:
	 result = (float)ppmu_guardband/100 * 5.0e-3; //cal spec   //updated 1/5/11
	 break;
      }
   }else{
      switch ( range ) {
      case EV_BP_ADCIM7:
	 result = (float)ppmu_guardband/100 * 8.0e-3; //checker spec 32-48mA   //updated 12/14/10
	 break;
      case EV_BP_ADCIM6:
	 result = (float)ppmu_guardband/100 * 2.0e-3; //checker spec 8-12mA   //updated 12/14/10
	 break;
      }
   }
   return(result);
}

void BreakPoint_Levels(boolean TestRslt, const char *brk_str) {
   if (!(  ((int) EV_CURTP->GetBreakFilter () == 2 ) ||                           // Trigger
           (((int) EV_CURTP->GetBreakFilter () == 1 ) && (!TestRslt)) )) return;  // Fail
   EV_BreakPoint(brk_str);
}


void PreTestCleanup(EV_Pgid pins){
   serdes_disconnect_pins(pins, EV_SERDES_DCL, 0.001); //to protect from others
   write_int(STXBSTCTL,   pins,  0x5000); //disable bist mode - normal operation
   write_int(CMNCTL0,     pins,  0x2A);   //Holds qclk dividers in reset and Holds logic running on refclk in reset.
   write_int(BPMUCHDIAG,  pins,  0x1450); 
   write_int(BPMUMON,     pins,  0x9F28); 
   write_int(BPMUCFG,     pins,  0x880B); 
}

void hsio_voltage_ppmu(const EV_Pgid &pin_def, const ev_multi_float &value, float v_range, float i_range, float clamp_lo, float clamp_hi, ev_RTLS_on_off state, float delay)
{
   serdes_voltage_ppmu( pin_def, value, v_range, i_range, clamp_lo, clamp_hi, state, delay );
   if(state == REMOVE)
      write_int(BPMUVRANGE,  pin_def,  0xC00); //put ppmu driver into HiZ mode
   else if(state == APPLY)
      write_int(BPMUVRANGE,  pin_def,  0x800); //take ppmu driver out of HiZ mode
}
