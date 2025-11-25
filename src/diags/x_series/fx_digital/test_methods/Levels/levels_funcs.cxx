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
// Module:  levels_funcs.cxx
//
// Purpose: External functions for levels cal/ck/ver
//
// History:
//          061130 -mpb- Rev. 1.0  Created.
//
////////////////////////////////////////////////////////////////////////////////////

#include "levels_funcs.hxx"
#include "PinToSlot.h"  //for PinToTestHeadSlot
#include "Sba/Sba.h"
#include <InitTester.h>  //For GetIDriverPointer

// Put Unison header files after legacy Envision header files.  The Envision
// headers to not respect namespaces.
#include "dev/DcvApiDiagSupport.h"
#include "xs/XS_Utilities.h"  // For XS_VerifyPinGroup

using namespace LTXC;
using namespace DCV;
using namespace DCVAPI;

namespace
{
};

//Functions for Drive/Comp/Load/Clamp Ck/Cal/Vrf
float GetMaxGain(int board_type)
{
   switch( board_type ){

   case Pec_HV:
      return(2.0);
      break;
   case Pec_HD:
   case Pec_HS:
   case Pec_FX:
   if ( ev_ts->TesterHWConfig.GetBaseline() == 0 )
      return(2.0);
   else
      return(1.5);
   break;
   }

   return(1.0);
}

float GetMinGain(int board_type)
{
   switch( board_type ){

   case Pec_HV:
      return(0.1);
      break;
   case Pec_HD:
   case Pec_HS:
   case Pec_FX:
   if ( ev_ts->TesterHWConfig.GetBaseline() == 0 )
      return(0.0);
   else
      return(0.5);
   break;
   }

   return(1.0);
}

float GetDriveAcc(float expected, int Guardband, dcv_BoardType board_type, dcv_TM_Exec_Mode Execution_Mode)
{
   switch( board_type ){

   case Pec_HV:
   if ( Execution_Mode == Verification )
       return (((fabs(expected) * 0.002) + 35.0e-3) * (float)Guardband/100 );//updated 20081113
   else
      return( ((fabs(expected) * 0.040) + 1800.0e-3) * (float)Guardband/100 );
   break;
   case Pec_HD:
   case Pec_HS:
   if ( Execution_Mode == Verification )
      return( ((fabs(expected) * 0.0030) + 23.0e-3) * (float)Guardband/100 );//updated 20081209
   else
      return( 0.5 * (float)Guardband/100 );
      break;
   case Pec_FX:
   if ( Execution_Mode == Verification )
      if ( (expected < 0.0) || (expected > 4.5) )  return( ((fabs(expected) * 0.0040) + 39.0e-3) * (float)Guardband/100 );
      else                                         return( ((fabs(expected) * 0.0040) + 29.0e-3) * (float)Guardband/100 );
   else
      return( 0.5 * (float)Guardband/100 );
   break;
   }
   return 0.0;
}

float GetCompAcc(float expected, int Guardband, dcv_BoardType board_type, dcv_TM_Exec_Mode Execution_Mode)
{
   switch( board_type ){

   case Pec_HV:
   if ( Execution_Mode == Verification )
      return( ((fabs(expected) * 0.004) + 39.0e-3) * (float)Guardband/100 );//updated 20080923
   else
      return( (1.0) * (float)Guardband/100 );
   break;
   case Pec_HD:
   case Pec_HS:
   if ( Execution_Mode == Verification )
      return( ((fabs(expected) * 0.00) + 20.0e-3) * (float)Guardband/100 );//updated 20090625 per WC
   else
      return( 0.75 * (float)Guardband/100 );
      break;
   case Pec_FX:
   if ( Execution_Mode == Verification )
      if ( (expected < 0.0) || (expected > 4.5) )  return( ((fabs(expected) * 0.0027) + 27.0e-3) * (float)Guardband/100 );
      else                                         return( ((fabs(expected) * 0.0027) + 23.0e-3) * (float)Guardband/100 );
   else
      return( 0.5 * (float)Guardband/100 );
   break;
   }
   return 0.0;
}

float GetVrefAcc(float expected, int Guardband, dcv_BoardType board_type, dcv_TM_Exec_Mode Execution_Mode)
{
   switch( board_type ){

   case Pec_HV:
   if ( Execution_Mode == Verification )
      return (((fabs(expected) * 0.0040) + 39.0e-3) * (float)Guardband/100 );//updated 20080923
   else
      return( (600.0e-3) * (float)Guardband/100 );
   break;
   case Pec_HD:
   case Pec_HS:
   if ( Execution_Mode == Verification )
      return( ((fabs(expected) * 0.002) + 24.0e-3) * (float)Guardband/100 );//updated 20081209
   else
      return( 1.0 * (float)Guardband/100 );
   break;
   case Pec_FX:
   if ( Execution_Mode == Verification )
      return( ((fabs(expected) * 0.003) + 30.0e-3) * (float)Guardband/100 );
   else
      return( 0.5 * (float)Guardband/100 );
   break;
   }
   return 0.0;
}

float GetVtrmAcc(float expected, int Guardband, dcv_BoardType board_type, dcv_TM_Exec_Mode Execution_Mode)
{
   switch( board_type ){

   case Pec_HV:
   if ( Execution_Mode == Verification )
      return (((fabs(expected) * 0.0040) + 39.0e-3) * (float)Guardband/100 );
   else
      return( ((fabs(expected) * 0.040) + 600.0e-3) * (float)Guardband/100 );
   break;
   case Pec_HD:
   case Pec_HS:
   if ( Execution_Mode == Verification )
      return( ((fabs(expected) * 0.003) + 23.0e-3) * (float)Guardband/100 );
   else
      return( 1.0 * (float)Guardband/100 );
   break;
   case Pec_FX:
   if ( Execution_Mode == Verification )
      if ( (expected < 0.0) || (expected > 4.5) )  return( ((fabs(expected) * 0.0040) + 39.0e-3) * (float)Guardband/100 );
      else                                         return( ((fabs(expected) * 0.0040) + 29.0e-3) * (float)Guardband/100 );
   else
      return( 0.5 * (float)Guardband/100 );
   break;
   }
   return 0.0;
}

float GetHVtrmAcc(float expected, int Guardband, dcv_TM_Exec_Mode Execution_Mode)
{
   if ( Execution_Mode == Verification )
      return( ((fabs(expected) * 0.003) + 25.0e-3) * (float)Guardband/100 );//updated 20090122
   else
      return( 1.0 * (float)Guardband/100 );
}

float GetPGLAcc(float expected, int Guardband, dcv_BoardType board_type, dcv_TM_Exec_Mode Execution_Mode)
{
   switch( board_type ){

   case Pec_HV:
   if ( Execution_Mode == Verification )
      // Updated 20141007 per SPR 153299 Headline: PECHV replacement PE is having ISINK issues at 15mA
      return(((float)Guardband/100 * (fabs(expected) * 0.002 + 800.0e-6)) ); //updated 20080220
   else
   {
      // 2007/04/10 -mpb
      //ISRC currently measures around    18mA when programmed to 20mA
      //ISNK currently measures around -23.5mA when programmed to -20mA
      //hence the large limit
      if (expected > 5e-3)
         return( 8.0e-3 * (float)Guardband/100 );
      else
         return( 3.0e-3 * (float)Guardband/100 );
   }

   break;
   case Pec_HS:
   case Pec_HD:
   if ( Execution_Mode == Verification )
      return((float)Guardband/100 * (fabs(expected) * 0.005 + 200.0e-6));//updated 20081209
   else
   {
      // 2007/04/10 -mpb-
      //ISRC / ISNK currently measure around    11mA when programmed to 10mA
      if (expected > 3e-3)
         return( 5.8e-3 * (float)Guardband/100 );
      else
         return( 1.9e-3 * (float)Guardband/100 );
   }
   break;
   case Pec_FX:
   if ( Execution_Mode == Verification )
      return((float)Guardband/100 * (fabs(expected) * 0.001 + 250.0e-6));
   else
      return( 1.5e-3 * (float)Guardband/100 );
   break;
   }
   return 0.0;
}

float GetClampAcc(float expected, int Guardband, dcv_BoardType board_type, dcv_TM_Exec_Mode Execution_Mode)
{
   switch( board_type ){

   case Pec_HV:
   if ( Execution_Mode == Verification )
      return((float)Guardband/100 * (fabs(expected) * 0.004 + 50.0e-3));//updated 20080923
   else
      return( 2.0 * (float)Guardband/100 );
   break;
   case Pec_HD:
   case Pec_HS:
   if ( Execution_Mode == Verification )
      return((float)Guardband/100 * (fabs(expected) * 0.005 + 30.0e-3));//updated 20081209
   else
      return( 1.0  * (float)Guardband/100);
   break;
   case Pec_FX:
   if ( Execution_Mode == Verification )
      return((float)Guardband/100 * (fabs(expected) * 0.0045 + 36.0e-3));
   else
      return( 0.5 * (float)Guardband/100 );
   break;
   }
   return 0.0;
}
//End functions for Drive/Comp/Load/Clamp Ck/Cal/Vrf

// ==================================================================================
float GetResistorAcc(ppmuCalRes resistor, dcv_BoardType board_type, int ppmu_guardband){
   float rslt = 0.0;
   switch( board_type ){

   case Pec_HD:
   case Pec_HV:
   case Pec_HS:
   case Pec_FX:
      switch ( resistor ) {  //0.1% tolerance resistors
      case calRes_RngE:
         //  1M Ohm for PECFX - not present on PECVH
         //750K Ohm for PECHS / PECFX2
         rslt = ((float)ppmu_guardband/100 * (200000.0));
      break;
      case calRes_RngD:
         //100K Ohm for PECFX / PECVH
         // 75K Ohm for PECHS / PECFX2
         rslt = ((float)ppmu_guardband/100 * (20000.0));
      break;
      case calRes_RngC:
         // 10K Ohm for PECFX / PECVH
         //7.5K Ohm for PECHS / PECFX2
         rslt = ((float)ppmu_guardband/100 * (2000.0));
      break;
      case calRes_RngB:
         // 1K Ohm for PECFX / PECVH
         //750 Ohm for PECHS / PECFX2
         rslt = ((float)ppmu_guardband/100 * (20.0));
      break;
      case calRes_RngA:
         //80.6 Ohm for PECFX / PECVH
         //53.6 Ohm for PECHS / PECFX2
         rslt = ((float)ppmu_guardband/100 * (4.0));
      break;
      default:
      rslt = 0.0;
      break;
      }
   break;
   }
   return(rslt);

}



float GetPpmuCMRRAcc(float expected, evR_PEPPMUFI_enum range, int ppmu_guardband)
{
   float result = 0;
   switch ( range ) {
   case  EV_PE_RANGE_A:
   case  EV_PE_RANGE_F:
   case  EV_PE_RANGE_J:
      result = (expected + ((float)ppmu_guardband/100 * (fabs(expected * 0.01))) + 0.25e-3);
      break;
   case  EV_PE_RANGE_B:
   case  EV_PE_RANGE_G:
   case  EV_PE_RANGE_K:
      result = (expected + ((float)ppmu_guardband/100 * (fabs(expected * 0.01))) + 0.02e-3);
      break;
   case  EV_PE_RANGE_C:
   case  EV_PE_RANGE_H:
   case  EV_PE_RANGE_L:
      result = (expected + ((float)ppmu_guardband/100 * (fabs(expected * 0.01))) + 2e-6);
      break;
   case  EV_PE_RANGE_D:
   case  EV_PE_RANGE_I:
   case  EV_PE_RANGE_M:
      result = (expected + ((float)ppmu_guardband/100 * (fabs(expected * 0.01))) + 0.2e-6);
      break;
   case  EV_PE_RANGE_E:
   case  EV_PE_RANGE_N:
      result = (expected + ((float)ppmu_guardband/100 * (fabs(expected * 0.01))) + 0.02e-6);
      break;
   }
   return(result);

}

//PPMU Meaure Voltage and Current spec
float GetPpmuMeasureAcc(float expected, evR_PEPMEM_enum range, int ppmu_guardband, float res_val /*= 1.0*/, float res_tol /*= 0.0*/, dcv_TM_Exec_Mode Execution_Mode)
{
   float result = 0; 

   switch ( range ) {
   case EV_PE_VOL_HV:
   if (Execution_Mode == Verification)
      return (((float)(ppmu_guardband)/100) * (fabs(expected * 0.002) + 20.0e-3));//This is actually the published spec  20090827
   else
      return((float)ppmu_guardband/100 * (0.5+0.3));
   break;
   case EV_PE_VOLTAGE:
    if (Execution_Mode == Verification)
       return ((float)(ppmu_guardband)/100 * (fabs(expected * 0.0015) + 14.0e-3));
   else
	   return((float)ppmu_guardband/100 * 0.5);
   break;
   case EV_PE_VOL_HS: //HS //FX2
   if (Execution_Mode == Verification)
      return ((float)(ppmu_guardband)/100 * (fabs(expected * 0.001) + 6.0e-3));//updated 20090828
   else
      return((float)ppmu_guardband/100 * 0.5);
   break;

   case EV_PE_R25mA:
      if ( Execution_Mode == Verification )
            result = 2.0*((float)(ppmu_guardband)/100 * (fabs(expected * 0.0125) + 384.0e-6));
      else
         result = 2.0*(float)ppmu_guardband/100 * 0.0025;
      break;
   case EV_PE_R25mA_HV:
      if ( Execution_Mode == Verification )
         result = ((float)(ppmu_guardband)/100 * (fabs(expected * 0.005) + 600.0e-6));//updated 20090914pm
      else
         result = (float)ppmu_guardband/100 * (0.01);
      break;
   case EV_PE_R32mA_HS://HS //FX2
      if ( Execution_Mode == Verification )
         result = ((float)(ppmu_guardband)/100 * (fabs(expected * 0.005) + 50.0e-6));//updated 20081210
      else
		  result = (float)ppmu_guardband/100 * (0.01);
      break;

   case EV_PE_R2mA:
      if ( Execution_Mode == Verification )
            result = 2.0*((float)(ppmu_guardband)/100 * (fabs(expected * 0.0105) + 28.0e-6));
      else
         result = 2.0*(float)ppmu_guardband/100 * 0.0002;
      break;
   case EV_PE_R2mA_HV:
      if ( Execution_Mode == Verification )
         result = ((float)(ppmu_guardband)/100 * (fabs(expected * 0.005) + 50.0e-6));//updated 20090914pm
      else
         result = (float)ppmu_guardband/100 * 0.0008;
      break;

   case EV_PE_R2mA_HS://HS //FX2
      if ( Execution_Mode == Verification )
         result = ((float)(ppmu_guardband)/100 * (fabs(expected * 0.005) + 8.0e-6));//updated 20081210
      else
         result = (float)ppmu_guardband/100 * 0.0008;
      break;

   case EV_PE_R200uA:
      if ( Execution_Mode == Verification )
            result = 2.0*((float)(ppmu_guardband)/100 * (fabs(expected * 0.0105) + 2.8e-6));
      else
         result = 2.0*(float)ppmu_guardband/100 * 20.0e-6;
      break;
   case EV_PE_R200uA_HV:
      if ( Execution_Mode == Verification )
         result = ((float)(ppmu_guardband)/100 * (fabs(expected * 0.005) + 5.0e-6));//updated 20090914pm
      else
         result = (float)ppmu_guardband/100 * 80.0e-6;
      break;
   case EV_PE_R200uA_HS://HS //FX2
      if ( Execution_Mode == Verification )
         result = ((float)(ppmu_guardband)/100 * (fabs(expected * 0.005) + 2.0e-6));//updated 20081210
      else
         result = (float)ppmu_guardband/100 * 80.0e-6;
      break;

   case EV_PE_R20uA:
      if ( Execution_Mode == Verification )
            result = 2.0*((float)(ppmu_guardband)/100 * (fabs(expected * 0.0110) + 280.0e-9));
      else
         result = 2.0*(float)ppmu_guardband/100 * 2.0e-6;
      break;
   case EV_PE_R20uA_HV:
      if ( Execution_Mode == Verification )
         result = ((float)(ppmu_guardband)/100 * (fabs(expected * 0.005) + 600.0e-9));//updated 2009831
      else
         result = (float)ppmu_guardband/100 * 8.0e-6;
      break;
   case EV_PE_R20uA_HS://HS //FX2
      if ( Execution_Mode == Verification )
         result = ((float)(ppmu_guardband)/100 * (fabs(expected * 0.005) + 400.0e-9));//updated 20081210
      else
         result = (float)ppmu_guardband/100 * 8.0e-6;
      break;

   case EV_PE_R2uA:
      if ( Execution_Mode == Verification )
            result = 2.0*((float)(ppmu_guardband)/100 * (fabs(expected * 0.0155) + 34.0e-9));
      else
         result = 2.0*(float)ppmu_guardband/100 * 0.2e-6;
      break;
   case EV_PE_R2uA_HS://HS //FX2
      if ( Execution_Mode == Verification )
         result = ((float)(ppmu_guardband)/100 * (fabs(expected * 0.005) + 100.0e-9));//updated 20081210
      else
         result = (float)ppmu_guardband/100 * 0.8e-6;
      break;
   default:
      result = 0.0;
      break;
   }  //switch ( range )
   return(result);
}

//PPMU Force Voltage spec
float GetPpmuForceAcc(float expected, int ppmu_guardband, dcv_BoardType board_type, dcv_TM_Exec_Mode Execution_Mode)
{
   switch( board_type )
   {
      case Pec_HV:
      if ( Execution_Mode == Verification )
         return(((float)(ppmu_guardband) / 100) * (fabs(expected * 0.002) + 25.0e-3) );//Update to 25mV per HW Eng. 20090828
      else
	 return( (float)ppmu_guardband/100 * 1.0 );
      break;
      case Pec_HD:
      case Pec_HS:
      if ( Execution_Mode == Verification )
         return( (float)(ppmu_guardband)/100 * (fabs(expected * 0.003) + 10.0e-3) );//updated 20090828
      else
	 return((float)ppmu_guardband/100 * 1.0);  //2007.06.26  -mpb- Up limits for PECHS/HD
      break;
      case Pec_FX:
      if ( Execution_Mode == Verification )
         return( (float)(ppmu_guardband)/100 * (fabs(expected * 0.0015) + 24.0e-3) );
      else
	 return((float)ppmu_guardband/100 * 0.5);
      default: return(0.0);
   }
}

//PPMU Force Current spec
float GetPpmuForceAcc(float expected, evR_PEPPMUFI_enum range, int ppmu_guardband, float res_val, float res_tol, dcv_TM_Exec_Mode Execution_Mode)
{
   float result = 0; float res_error = 0.006/((1.0-res_tol)*res_val);

   switch ( range ) {
   case  EV_PE_RANGE_A://FX
      if ( Execution_Mode == Verification )
         result = ((float)(ppmu_guardband)/100 * (fabs(expected * 0.0095) + 236.0e-6 + res_error));         
      else
         result = (float)(ppmu_guardband)/100 * 2.5e-3;
      break;
   case  EV_PE_RANGE_F://HV
      if ( Execution_Mode == Verification )
         result = ((float)(ppmu_guardband)/100 * (fabs(expected * 0.005) + 75.0e-6 /*+ res_error*/));//updated 20081031         
      else
         result = 6.25e-3 * (float)(ppmu_guardband);
      break;
   case  EV_PE_RANGE_J://FX2
      if ( Execution_Mode == Verification )
         result = ((float)(ppmu_guardband)/100 * (fabs(expected * 0.005) + 75.0e-6));//updated 20081210         
      else
         result = 10.0e-3 * (float)(ppmu_guardband);
      break;

   case  EV_PE_RANGE_B://FX
      if ( Execution_Mode == Verification )
         result = ((float)(ppmu_guardband)/100 * (fabs(expected * 0.0075) + 19.0e-6 + res_error));         
      else
         result = 200.0e-6 * ((float)(ppmu_guardband) / 100);
      break;
   case  EV_PE_RANGE_G://HV
      if ( Execution_Mode == Verification )
         result = ((float)(ppmu_guardband)/100 * (fabs(expected * 0.005) + 5.0e-6 /*+ res_error*/));//updated 20081031         
      else
         result = 500.0e-6 * ((float)(ppmu_guardband) / 100);
      break;
   case  EV_PE_RANGE_K://FX2
      if ( Execution_Mode == Verification )
         result = ((float)(ppmu_guardband)/100 * (fabs(expected * 0.005) + 5.0e-6)); //updated 20081210        
      else
         result = 500.0e-6 * ((float)(ppmu_guardband) / 100);
      break;

   case  EV_PE_RANGE_C://FX
      if ( Execution_Mode == Verification )
         result = ((float)(ppmu_guardband)/100 * (fabs(expected * 0.0075) + 1.9e-6 + res_error));
      else
         result = 20.0e-6 * ((float)(ppmu_guardband) / 100);
      break;
   case  EV_PE_RANGE_H://HV
      if ( Execution_Mode == Verification )
         result = ((float)(ppmu_guardband)/100 * (fabs(expected * 0.005) + 1.0e-6 /*+ res_error*/));//updated 20081031
      else
         result = 50.0e-6 * ((float)(ppmu_guardband) / 100);
      break;
   case  EV_PE_RANGE_L://FX2
      if ( Execution_Mode == Verification )
         result = ((float)(ppmu_guardband)/100 * (fabs(expected * 0.005) + 1.0e-6));//updated 20081210
      else
         result = 50.0e-6 * ((float)(ppmu_guardband) / 100);
      break;

   case  EV_PE_RANGE_D://FX
      if ( Execution_Mode == Verification )
         result = ((float)(ppmu_guardband)/100 * (fabs(expected * 0.008) + 190.0e-9 + res_error));
      else
         result = 2.0e-6 * ((float)(ppmu_guardband) / 100);
      break;
   case  EV_PE_RANGE_I://HV
      if ( Execution_Mode == Verification )
         result = ((float)(ppmu_guardband)/100 * (fabs(expected * 0.005) + 150.0e-9 /*+ res_error*/));//updated 20081031
      else
         result = 5.0e-6 * ((float)(ppmu_guardband) / 100);
      break;
   case  EV_PE_RANGE_M://FX2
      if ( Execution_Mode == Verification )
         result = ((float)(ppmu_guardband)/100 * (fabs(expected * 0.005) + 150.0e-9));//updated 20081210
      else
         result = 5.0e-6 * ((float)(ppmu_guardband) / 100);
      break;

   case  EV_PE_RANGE_E://FX
      if ( Execution_Mode == Verification )
        result = ((float)(ppmu_guardband)/100 * (fabs(expected * 0.0125) + 24.0e-9 + res_error));
      else
         result = 200.0e-9 * ((float)(ppmu_guardband) / 100);
      break;
   case  EV_PE_RANGE_N://FX2
      if ( Execution_Mode == Verification )
        result = ((float)(ppmu_guardband)/100 * (fabs(expected * 0.005) + 100.0e-9));//updated 20081210
      else
         result = 500.0e-9 * ((float)(ppmu_guardband) / 100);
      break;

   }     
   if ( ev_ts->TesterHWConfig.GetBaseline() == 0 )
      return(result*2.0);
   else
      return(result);
}

float GetPpmuClampAcc(float expected, int ppmu_guardband, dcv_BoardType board_type, dcv_TM_Exec_Mode Execution_Mode)
{
   float result = 0;
   switch( board_type )
   {
      case Pec_HV:
	 if ( Execution_Mode == Verification )
	    result = ((float)ppmu_guardband/100 * (fabs(expected * 0.004) + 50.0e-3));//updated 20081209
	 else
	    result = (float)ppmu_guardband/100 * 2.0;
	 break;
      case Pec_HD:
      case Pec_HS:
	 if ( Execution_Mode == Verification )
	    result = ((float)ppmu_guardband/100 * (fabs(expected * 0.00) + 30.0e-3));//updated 20081209
	 else
	    result = (float)ppmu_guardband/100 * 2.0;
	 break;
      case Pec_FX:
      default:
	 if ( Execution_Mode == Verification )
	    result = ((float)ppmu_guardband/100 * (fabs(expected * 0.003) + 15e-3));
	 else
		 result = (float)ppmu_guardband/100 * 2.0;
	 break;
   }
   return(result);
}


void TestCompState(const EV_Pgid& test_pins,  boolean highComp, int32 *boolResults)
{
    int compareBit   = highComp ? 0x8000 : 0x4000;
    int pinIndex = 0;  //, pinTC = 0;
    int32 compResult;
    EV_Pgid pin;

    for (pinIndex = 0; pinIndex < test_pins.NumPins(); pinIndex++ ) 	
    {
       if (tr_sp->reset_flag != EVs_RUN_MODE) return;

       pin = test_pins.GetPgid(pinIndex);
       compResult = read_int(FAFMTMD, pin) & compareBit;
       boolResults[pinIndex] = (compResult != 0) ? 1 : 0;
    }
}

//-------------------------------------------------------------------------------
// CompMeas
//-------------------------------------------------------------------------------
// Use binary search to find lowest voltage that satisfy voltage >= VOH,
// or highest voltage that satisfy voltage <= VOL. Search algoritm based on splitting
// voltage interval by 2 each cycle and picking test voltage following the rule.
// When testing VOH, we expect that success means V>=VOH, each cycle we decrease V
// choosing lower half of interval. Otherwise we try increasing V choosing upper half.
// When testing VOL, we expect that success means V<=VOL, each cycle we increase V
// choosing upper half of interval. Otherwise we try decreasing V choosing lower half.
//
// 2007/09/06 -mpb-  This function looks like it was initially slated to do parallel
// searching of all pins in 'test_pins'  but it was never quite made to work that way.
// I've taken out the writing to the search voltage on all pins through each iteration
// of the deltaV while loop.  I also changed the pin being passed to TestCompState from
// all pins to just the pin of interest.
//
void CompMeas(boolean isHighComp,
              float testPoint, float maxMeasure, float minMeasure, float *measure,
              int *failInfo, Opt_struct &Opt)
{//isHighComp = CVH or CVL, voltVOH = calpoint, voltVOL = calpoint, maxMeasure = max search value, minMeasure = min search value, measure = results, failInfo = results
// all channels
   EV_Pgid test_pins = Opt.test_pins;
   XS_VerifyPinGroup(test_pins);
//   int index  = -1;
//   float testVoltage = 0.0;
   // Set desired voltage on VOH, VOL
   if( isHighComp )
      levels(test_pins, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, testPoint, TR_NO_FLOAT,
             TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT);
   else
      levels(test_pins, TR_NO_FLOAT, TR_NO_FLOAT, testPoint, TR_NO_FLOAT, TR_NO_FLOAT,
             TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT);
      
   // Check VOH: set DUT Voltage >> VOH. Expect 0x8000 in register
   // Check VOL: set DUT Voltage >> VOL. Expect 0x4000 in register
//   testVoltage = maxMeasure;

   // Start Comparator test
   int numPins = test_pins.NumPins();
   
   int32 *comparatorMemory = new int32[numPins];
   
   float* minVoltages      = new float[numPins];
   float* maxVoltages      = new float[numPins];
   int* globalPinFailCount = new int[numPins];
   int* globalPinNumMeas   = new int[numPins];
   
   int ii;
   //int pinNum = 0;
   int pinIndex = 0;
   
   int percentFail  = 50;     //FIFTY_PERSENT_FAIL;  //50
   double deltaVmin = 0.001;  //MIN_COMPARATOR_V;  //0.001;
   float voltage    = 0.0;
   double deltaV    = 0.0;
   int counter      = 0;
   int failCount    = 0;
   int bit;

   // Verify pins are healthy
//   boolean boolBit;
   boolean isTestOk = !isHighComp;
//   int testBit = (isHighComp) ? 15 : 14;
   
   EV_Pgid pin;
   
   boolean clamp_on = FALSE; 

   for (pinIndex = 0; pinIndex < numPins; pinIndex++ ) 	
   {
      //NOTE: This was 'return' - changed to 'break' so we hit
      //the cleanup code at the end to free up the arrays.
      if (tr_sp->reset_flag != EVs_RUN_MODE)  break;  //return;

      ii = pinIndex;
      pin = test_pins.GetPin(pinIndex);
      //pinNum= pin.GetTCNum();

      clamp_on = FALSE;
      if (Opt.boardType == Pec_HV) //if transmission clamp is enabled then vref cannot be used for search
	 clamp_on = !(read_int(DCLCR, pin) & 0x4000000);

//       cout<<"clamp_on = "<<hex<<!(read_int(DCLCR, pin) & 0x4000000)<<endl; 

//      // Pin is bad, no reason start comp test. Go to the next pin.
//      if( *(failInfo + pinIndex) != 0 )
//         continue;
//        cout<<"PERLY = "<<hex<<read_int(PERLY, pin)<<endl; 
//        cout<<"PEMODE = "<<hex<<read_int(PEMODE, pin)<<endl; 
     
// == initialize parameters ==
// Voltage compared to VOH or VOL. Expecting that voltage >= VOH or voltage <= VOL
// voltage = (maxMeasure + minMeasure)/2;
//
// Step in voltage
// deltaV = maxMeasure - minMeasure;
//
// Voltage boundaries
// minV = minMeasure;
// maxV = maxMeasure;

      minVoltages[pinIndex] = minMeasure;
      maxVoltages[pinIndex] = maxMeasure;
      voltage = (minVoltages[pinIndex] + maxVoltages[pinIndex]) / 2;
      deltaV = maxVoltages[pinIndex] - minVoltages[pinIndex];
      counter = 50;

      // while loop to step through deltaV values starting with the inital difference
      // between the two input values maxVoltage and minVoltage.
      // 
//printf("Channel %d start of while loop - voltage = %fV, deltaV = %fV, minVoltage = %fV, maxVoltage = %fV\n",
//       pinNum, voltage, deltaV, minVoltages[pinIndex], maxVoltages[pinIndex]);
      while(deltaV > deltaVmin && counter > 0)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) break;  //return;

         // number of measurements
         failCount = 10; //MAX_FAIL_NUM_FAST; //MAX_FAIL_NUM_FAST = 10
         // number of pin failures
         // pinFailCount = MAX_FAIL_NUM;
//         for( ii = 0; ii < numPins; ii++ ) 
         {
            globalPinFailCount[ii] = 10; //MAX_FAIL_NUM_FAST;//10
            globalPinNumMeas[ii] = 10;   //MAX_FAIL_NUM_FAST;//10
         }

         if ((Opt.boardType == Pec_HV) && clamp_on) //need to use drivers(dvh/l) for search
	 {
	     if ((voltage + Opt.dvh_dvl_diff) < 0.0)
	     {
		 // SPR 123939:  use Vref if voltage is less than the allowed min for Vih
		 tr_write_float(PEVREF, pin, voltage, 0);
	     }
	     else if (voltage < reg_limits[R01PEDVH].min_limit)  //use dvl if voltage is lower than dvh minimum
	     {
	       //	       tr_write_int(PEMODE, pin, 0x65A, 0);
		 pin_mode(pin, EV_DRIVER_NC, EV_STROBE_NC, DRIVE_LOW_NO_LOAD, __FILE__, __LINE__, FALSE );
		 set_pins(pin, LS_LOW, "", __FILE__, __LINE__ );
		 levels(pin, voltage, voltage + Opt.dvh_dvl_diff, TR_NO_FLOAT, TR_NO_FLOAT,
			TR_NO_FLOAT,TR_NO_FLOAT,TR_NO_FLOAT,TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT);
	     }
	     else  //use dvh
	     {
		 //When our target voltage is -1V the levels statement below programs DVL to -2V to keep the
		 //required 1V DVH->DVL seperation.  Unfortunately this is outside its specified normal
		 //operating range so the levels statement generates an exception during the parameter check.
		 //The DCV_SuppressParamCheck object will temporarily disable param check and its destructor
		 //re-enables it when the object goes out of scope.
		 DCV_SuppressParamCheck suppressParamCheck;

	       //	       tr_write_int(PEMODE, pin, 0x65B, 0);
		 pin_mode(pin, EV_DRIVER_NC, EV_STROBE_NC, DRIVE_HIGH_NO_LOAD, __FILE__, __LINE__, FALSE );
		 set_pins(pin, LS_HIGH, "", __FILE__, __LINE__ );
		 levels(pin, voltage - Opt.dvh_dvl_diff, voltage, TR_NO_FLOAT, TR_NO_FLOAT,
			TR_NO_FLOAT,TR_NO_FLOAT,TR_NO_FLOAT,TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT, TR_NO_FLOAT);
	     }
	 }
	 else
	 {
	    if (!Opt.useSerialMeas)
// Set V to a pin with PPMU
	       voltage_ppmu(pin, voltage, 5.0e-3, APPLY, 3e-3, ev_MinorId::NIL, __FILE__, __LINE__);
	    else
	       tr_write_float(PEVREF, pin, voltage, 0);
         }
	    
         // Accumulate statistics: make MAX_FAIL_NUM measurements
         while(failCount)
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) return;

            EVt_delay(1e-3, NULL,  __FILE__, __LINE__ );  //Delay between samples

            //Read comparator memory and test results
            TestCompState(pin, isHighComp, comparatorMemory);

//            for (ii = 0; ii < numPins; ii++) 
            {
               bit = comparatorMemory[0];  //[ii];
               //if CVH isTestOk = 0, i.e. if bit == 0 we're below CVH
               //if CVL isTestOk = 1, i.e. if bit == 1 we're below CVL
               if (bit == isTestOk)
                  globalPinFailCount[ii]--;
            }
            failCount--;
         }  // while(failCount)

         //i.PinIndex()
         boolean moreMeasurements = FALSE;

//         for (ii = 0; (ii < numPins && moreMeasurements == FALSE); ii++)
         //if our globalPinFailCount is between 3 and 7 then we need moreMeasurements
            if (
               (globalPinFailCount[ii] > 2) && //FAST_PRECISION=2
               (globalPinFailCount[ii] < ((10) - (2))) &&  //MAX_FAIL_NUM_FAST10 -FAST_PRECISION2
               (minVoltages[ii] < voltage) && (voltage < maxVoltages[ii])
               )
               moreMeasurements = TRUE;

         if (moreMeasurements)
         {
            // More measurements are required
//            for (ii = 0; ii < numPins; ii++) 
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) break;  //return;

               globalPinFailCount[ii] += ((50)-(10)); //MAX_FAIL_NUM50 - MAX_FAIL_NUM_FAST10
               globalPinNumMeas[ii]   += ((50)-(10)); //MAX_FAIL_NUM50 - MAX_FAIL_NUM_FAST10
            }

            failCount = ((50)-(10));  //MAX_FAIL_NUM50 - MAX_FAIL_NUM_FAST10
            while(failCount)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) break;  //return;

               EVt_delay(1e-3, NULL,  __FILE__, __LINE__ );

               //Read comparator memory and test results
               TestCompState(pin, isHighComp, comparatorMemory);
//               for (ii = 0; ii < numPins; ii++) 
               {
                  bit = comparatorMemory[0];  //ii];
                  if (bit == isTestOk)
                     globalPinFailCount[ii]--;
               }
               failCount--;
            }	// while(failCount)						
         }
         
//         for (ii = 0; ii < numPins; ii++) 
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) break;  //return;

            // If number of fails is satisfactory, V <= VOH
            if ((globalPinFailCount[ii] * 100 / globalPinNumMeas[ii]) < percentFail)
            {
               // Decrease voltage interval by raising lower boundary to the
               // initial voltage test point.
               if (minVoltages[ii] < voltage) 
               {
                  minVoltages[ii] = voltage;
               }
            }
            // if number of fails is too high, V>=VOH
            else
            {
               // Decrease voltage interval by lowering upper boundary to the
               // initial voltage test point.
               if (maxVoltages[ii] > voltage) 
               {
                  maxVoltages[ii] = voltage;
               }
            }
         }
         
         // recalculate test voltage and step
         voltage = (minVoltages[pinIndex] + maxVoltages[pinIndex]) / 2;
         deltaV  = maxVoltages[pinIndex] - minVoltages[pinIndex];

//printf("Channel %d counter = %d, voltage = %fV, deltaV = %fV\n", pinNum, counter, voltage, deltaV);
         
         counter--;
        

      }	// while(deltaV > deltaVmin)
//printf("Channel %d counter after while loop = %d\n", pinNum, counter);
      
      // Store voltage and fail info for the pin
      if (!Opt.useSerialMeas)
      {
         if (Opt.boardType == Pec_HV)
            *(measure + pinIndex) = measure_voltage_ppmu(pin, 25.0, 100, 1e-3);  //voltage;
         else
            *(measure + pinIndex) = measure_voltage_ppmu(pin, 8.0, 100, 1e-3);  //voltage;
      }
      else
      {
	 tr_write_int(PERLY, pin, 0xF, 0);//close MEAS and PE relays

         switch(Opt.measInstr)
         {
            case MeasUsingPMU:
            if (Opt.boardType == Pec_HV)
                *(measure + pinIndex) = MeasureVoltageAdc(pin, 6.5, 1.0e-3, -2.0, OVI_MAX_VOLTAGE);
            else
            {
                *(measure + pinIndex) = MeasureVoltageAdc(pin, 6.5, 1.0e-3, -2.5, 7.0);
            }
            break;
            case MeasUsingDmm:
               *(measure + pinIndex) = MeasureVoltageDmm(pin, 25.0, DMM_MAX_RESOLUTION_100V);
            break;
         }

          if (Opt.boardType == Pec_HV)
	     tr_write_int(PERLY, pin, 0xA, 0);//open MEAS and PE relays
	  else
	     disconnect_pins(pin, DCL, 0.005, __FILE__, __LINE__, FALSE );
      }  //Opt.useSerialMeas

      if ((Opt.boardType) == Pec_HV && clamp_on){//put in normal mode
	    tr_write_int(PEMODE, pin, 0x448, 0);
	    pin_mode(pin, EV_DRIVER_ANRZ, EV_STROBE_NC, PM_NC, __FILE__, __LINE__, FALSE );
 	    set_pins(pin, LS_OFF, "", __FILE__, __LINE__ );
      }

      if (counter>0) 
         *(failInfo + pinIndex) = 0;
      else
         *(failInfo + pinIndex) = 1;

   }  // while a pin left

   delete[] comparatorMemory;
   delete[] minVoltages;
   delete[] maxVoltages;
   delete[] globalPinFailCount;
   delete[] globalPinNumMeas;

}  //CompMeas

float MeasureVoltageAdc (int pin, float vrange, float delay, float Min_TCL, float Max_TCH)
{
   current_pmu (pin, 0.0, 2e-3, vrange,Min_TCL-1.5, Max_TCH, APPLY, 5e-3, ev_MinorId::NIL, __FILE__, __LINE__);

   float value = measure_voltage_pmu (pin, vrange, 100, delay, ev_MinorId::NIL, __FILE__, __LINE__);

   current_pmu (pin, 0.0, 2e-3, vrange, -1.6, 1.6, REMOVE, 1e-3, ev_MinorId::NIL, __FILE__, __LINE__);

   return value; 
}   

#if !defined(LTXDIAGS_HXX)
#endif

#if !defined(FX_H)
#endif

float MeasureVoltageDmm (EV_Pgid pin, float vrange, float resolution)
{
   double v_meas;

   int slot = 1;
   //   LtxFx *fx1; // = (StiFx *)GetIDriverPointer(TH_SLOT_TMBDFX);
   int pec = PinToTestHeadSlot(pin.GetTCNum());
	    
   if ((97 <= pec) && (pec <= 128))
      {slot = 97;}
   else if ((65 <= pec) && (pec < 97))
      {slot = 65;}
   else if ((33 <= pec ) && (pec < 65))
      {slot = 33;}
   else if(( 0 <= pec) && (pec < 33))
      {slot = 1;} 
//   printf("Measuring from slot %d (TChan %d)\n", slot, pin.GetTCNum());

//   StiMeterMan* meterMan = (StiMeterMan*)GetIDriverPointer(BOX_METERMAN);
   StiSba* sba = (StiSba*)GetIDriverPointer(TH_SLOT_SBA);
   //STISTATUS result;
   
//   result =  meterMan->BoxInit(MeterManGpib);
   int32 pecal_data = (read_int(PECAL, pin) & 0x50);
   int32 perly_data = (read_int(PERLY, pin) & 0x10);

   write_int(PECAL, pin, 0xF0); //close CAL_BUS relays
   write_int(PERLY, pin, 0x30); //close BUS relays
   /*result =*/ sba->ConnectDVMVoltage(slot);//close SSBA relays
   v_meas = g_dcv_meter->MeasureVoltageDC34401A(vrange, resolution);
//    write_int(PECAL, pin, 0xA0); //open CAL_BUS relays
//    write_int(PERLY, pin, 0x20); //open BUS relays
   //restore relay settings
   write_int( PECAL, pin, (pecal_data | 0xA0) );
   write_int( PERLY, pin, (perly_data | 0x20) );
   sba->DisconnectDVM();//open SSBA relays

   return(v_meas);
}   


double MeasureCurrentDmm (EV_Pgid pin, float irange, float resolution)
{
   //Accuracy Specifications ﾱ (% of reading + % of range)
   //Function    Range        Frequency,              24 Hour      90 Day       1 Year       Temperature Coefficient etc. 23ﾰC ﾱ1ﾰC 23ﾰC ﾱ5ﾰC 23ﾰC ﾱ5ﾰC 0ﾰC to -18ﾰC 28ﾰC to -55ﾰC
   //DC current  10.00000 mA  < 0.1 V Burden Voltage  0.005+0.010  0.030+0.020  0.050+0.020  0.0020+0.0020
   //            100.0000 mA  < 0.6 V                 0.010+0.004  0.030+0.005  0.050+0.005  0.0020+0.0005
   //            1.000000  A  < 1.0 V                 0.050+0.006  0.080+0.010  0.100+0.010  0.0050+0.0010
   //            3.000000  A  < 2.0 V                 0.100+0.020  0.120+0.020  0.120+0.020  0.0050+0.0020

   double i_meas;
   int slot = 1;

   int pec = PinToTestHeadSlot(pin.GetTCNum());
	    
   if ((97 <= pec) && (pec <= 128))
      {slot = 97;}
   else if ((65 <= pec) && (pec < 97))
      {slot = 65;}
   else if ((33 <= pec ) && (pec < 65))
      {slot = 33;}
   else if(( 0 <= pec) && (pec < 33))
      {slot = 1;} 
//   printf("Measuring from slot %d (TChan %d)\n", slot, pin.GetTCNum());

   StiSba* sba = (StiSba*)GetIDriverPointer(TH_SLOT_SBA);
   //STISTATUS result;
   
   int32 pecal_data = (read_int(PECAL, pin) & 0x50);
   int32 perly_data = (read_int(PERLY, pin) & 0x10);

   write_int(PECAL, pin, 0xF0); //close CAL_BUS relays
   write_int(PERLY, pin, 0x30); //close BUS relays
   /*result =*/ sba->ConnectDVMCurrent(slot);//close SSBA relays
   EVt_delay(3e-3, NULL,  __FILE__, __LINE__ );  //Delay between samples
   i_meas = g_dcv_meter->MeasureCurrentDC34401A(irange, resolution);

   //restore relay settings
   write_int( PECAL, pin, (pecal_data | 0xA0) );
   write_int( PERLY, pin, (perly_data | 0x20) );
   sba->DisconnectDVM();//open SSBA relays

   return(i_meas);
}   


//Initialize cal data (if Opt.resetCalFactors is set), init measurement results,
//and load cal structure.
void InitCalData(EVc_CalSelect cal_select,
                 Opt_struct &Opt,
                 EVc_SearchResults &results)
{
//   tm_rslt Tst_result = NO_TEST;
   EV_Pgid test_pins = Opt.test_pins;
   EV_Pgid pin;
   int32 pin_index = 0, pinTC = 0;
   int loop, peppmufi_index = 0, ppmucm_index= 0, pepmem_index = 0, index_offset = 0;

   double       R1_res         = 0.0;
   double       R2_res         = 0.0;
   double       R3_res         = 0.0;
   double       R4_res         = 0.0;
   double       R5_res         = 0.0;

   switch(Opt.boardType)
   {
      case Pec_FX:
	 index_offset = 1;
	 R1_res = DCV_R1_PPMU_RES_FX; //80.6 ohm
	 R2_res = DCV_R2_PPMU_RES_FX;
	 R3_res = DCV_R3_PPMU_RES_FX;
	 R4_res = DCV_R4_PPMU_RES_FX;
	 R5_res = DCV_R5_PPMU_RES_FX;
	 break;
      case Pec_HV:
	 index_offset = 1;
	 R1_res = DCV_R1_PPMU_RES_HV;//this range does not exist on PECHV
	 R2_res = DCV_R2_PPMU_RES_HV;
	 R3_res = DCV_R3_PPMU_RES_HV;
	 R4_res = DCV_R4_PPMU_RES_HV;
	 R5_res = DCV_R5_PPMU_RES_HV;
	 break;
      case Pec_HS:
	 index_offset = 1;
	 R1_res = DCV_R1_PPMU_RES_HS;
	 R2_res = DCV_R2_PPMU_RES_HS;
	 R3_res = DCV_R3_PPMU_RES_HS;
	 R4_res = DCV_R4_PPMU_RES_HS;
	 R5_res = DCV_R5_PPMU_RES_HS;
	 break;
      case Pec_HD:
	 index_offset = 1;
	 R1_res = DCV_R1_PPMU_RES_HS;
	 R2_res = DCV_R2_PPMU_RES_HS;
	 R3_res = DCV_R3_PPMU_RES_HS;
	 R4_res = DCV_R4_PPMU_RES_HS;
	 R5_res = DCV_R5_PPMU_RES_HS;
	 break;
   } 
   int peppmufi_start = 0;
   int peppmufi_stop  = PEPPMUFI_range[Opt.boardType].stop - PEPPMUFI_range[Opt.boardType].start;
   int pepmem_start   = index_offset;
   int pepmem_stop    = PEPMEM_range[Opt.boardType].stop - PEPMEM_range[Opt.boardType].start;
//   int ppmucm_start   = 0;
//   int ppmucm_stop    = PEPPMUFI_range[Opt.boardType].stop - PEPPMUFI_range[Opt.boardType].start;


   // **************************** Calibration Structure Initialization *****************************     

   for (pin_index = 0; pin_index < test_pins.NumPins(); pin_index++)
   {
      if ( tr_sp->reset_flag != EVs_RUN_MODE ) return;

      pin   = test_pins.GetPgid(pin_index); 
      pinTC = pin.GetTCNum();

      if (Opt.resetCalFactors)
      {
         Opt.OldCalptr[pinTC].Valid       = Opt.CResultsptr[pinTC].Valid;
         Opt.CResultsptr[pinTC].Valid     = 1;// 0=bad cal; 1=good cal
      }

      switch(cal_select)
      {
         case EVc_DriverCal:
         if (Opt.resetCalFactors)
         {
            Opt.OldCalptr[pinTC].dvh.gain    = (Opt.NoRealCalValue ? 1.0 : Opt.CResultsptr[pinTC].dvh.gain);
            Opt.OldCalptr[pinTC].dvh.offset  = (Opt.NoRealCalValue ? 0.0 : Opt.CResultsptr[pinTC].dvh.offset);
            Opt.OldCalptr[pinTC].dvl.gain    = (Opt.NoRealCalValue ? 1.0 : Opt.CResultsptr[pinTC].dvl.gain);
            Opt.OldCalptr[pinTC].dvl.offset  = (Opt.NoRealCalValue ? 0.0 : Opt.CResultsptr[pinTC].dvl.offset);

            Opt.CResultsptr[pinTC].dvh.offset  = 0.0;
            Opt.CResultsptr[pinTC].dvh.gain    = 1.0;
            Opt.CResultsptr[pinTC].dvl.offset  = 0.0;
            Opt.CResultsptr[pinTC].dvl.gain    = 1.0;
         }

         for ( loop = LOW; loop <= HIGH; loop++ )
         {
            results[loop][pinTC].dvh = PASS;
            results[loop][pinTC].dvl = PASS;
         }
         break;
         case EVc_Comp_Cal:
         if (Opt.resetCalFactors)
         {
            Opt.OldCalptr[pinTC].cvh.gain      = (Opt.NoRealCalValue ? 1.0 : Opt.CResultsptr[pinTC].cvh.gain);
            Opt.OldCalptr[pinTC].cvh.offset    = (Opt.NoRealCalValue ? 0.0 :Opt.CResultsptr[pinTC].cvh.offset);
            Opt.OldCalptr[pinTC].cvl.gain      = (Opt.NoRealCalValue ? 1.0 : Opt.CResultsptr[pinTC].cvl.gain);
            Opt.OldCalptr[pinTC].cvl.offset    = (Opt.NoRealCalValue ? 0.0 :Opt.CResultsptr[pinTC].cvl.offset);

            Opt.CResultsptr[pinTC].cvh.offset  = 0.0;
            Opt.CResultsptr[pinTC].cvh.gain    = 1.0;
            Opt.CResultsptr[pinTC].cvl.offset  = 0.0;
            Opt.CResultsptr[pinTC].cvl.gain    = 1.0;
         }

         for ( loop = LOW; loop <= HIGH; loop++ )
         {
            results[loop][pinTC].cvh = PASS;
            results[loop][pinTC].cvl = PASS;
         }
         break;
         case EVc_IsrcIsnk_Cal:
         if (Opt.resetCalFactors)
         {
	    Opt.OldCalptr[pinTC].isrc.gain     = (Opt.NoRealCalValue ? 1.0 :Opt.CResultsptr[pinTC].isrc.gain);
	    Opt.OldCalptr[pinTC].isrc.offset   = (Opt.NoRealCalValue ? 0.0 :Opt.CResultsptr[pinTC].isrc.offset);
	    Opt.OldCalptr[pinTC].isnk.gain     = (Opt.NoRealCalValue ? 1.0 :Opt.CResultsptr[pinTC].isnk.gain);
	    Opt.OldCalptr[pinTC].isnk.offset   = (Opt.NoRealCalValue ? 0.0 :Opt.CResultsptr[pinTC].isnk.offset);
	    Opt.CResultsptr[pinTC].isrc.offset = 0.0;//-600e-6;
	    Opt.CResultsptr[pinTC].isrc.gain   = 1.0;//1.6;
	    Opt.CResultsptr[pinTC].isnk.offset = 0.0; //400e-6;
	    Opt.CResultsptr[pinTC].isnk.gain   = 1.0; //1.6;
         }

         for (loop = LOW; loop <= HIGH; loop++)
         {
	    results[loop][pinTC].isrc = PASS;
	    results[loop][pinTC].isnk = PASS;
         }
         break;
         case EVc_VrefVtrm_Cal:
         if (Opt.resetCalFactors)
         {
            if (Opt.vtrm)
            {
               Opt.OldCalptr[pinTC].vtrm.gain      = (Opt.NoRealCalValue ? 1.0 :Opt.CResultsptr[pinTC].vtrm.gain);
               Opt.OldCalptr[pinTC].vtrm.offset    = (Opt.NoRealCalValue ? 0.0 :Opt.CResultsptr[pinTC].vtrm.offset);
               Opt.CResultsptr[pinTC].vtrm.offset  = 0.0;
               Opt.CResultsptr[pinTC].vtrm.gain    = 1.0;
            }
            else
            {
 	       if( Opt.boardType == Pec_HV ){
 		  Opt.OldCalptr[pinTC].vrefH.gain      = (Opt.NoRealCalValue ? 1.0 :Opt.CResultsptr[pinTC].vrefH.gain);
 		  Opt.OldCalptr[pinTC].vrefH.offset    = (Opt.NoRealCalValue ? 0.0 :Opt.CResultsptr[pinTC].vrefH.offset);
 		  Opt.CResultsptr[pinTC].vrefH.offset  = 0.0;
 		  Opt.CResultsptr[pinTC].vrefH.gain    = 1.0;
 		  Opt.OldCalptr[pinTC].vrefL.gain      = (Opt.NoRealCalValue ? 1.0 :Opt.CResultsptr[pinTC].vrefL.gain);
 		  Opt.OldCalptr[pinTC].vrefL.offset    = (Opt.NoRealCalValue ? 0.0 :Opt.CResultsptr[pinTC].vrefL.offset);
 		  Opt.CResultsptr[pinTC].vrefL.offset  = 0.0;
 		  Opt.CResultsptr[pinTC].vrefL.gain    = 1.0;
                } else {
		  Opt.OldCalptr[pinTC].vref.gain      = (Opt.NoRealCalValue ? 1.0 :Opt.CResultsptr[pinTC].vref.gain);
		  Opt.OldCalptr[pinTC].vref.offset    = (Opt.NoRealCalValue ? 0.0 :Opt.CResultsptr[pinTC].vref.offset);
		  Opt.CResultsptr[pinTC].vref.offset  = 0.0;
		  Opt.CResultsptr[pinTC].vref.gain    = 1.0;
 	       }
	    }
         }

         for (loop = LOW; loop <= HIGH; loop++)
         {
            if (Opt.vtrm)
               results[loop][pinTC].vtrm = PASS;
            else{
               results[loop][pinTC].vref = PASS;
               results[loop][pinTC].vref_l = PASS;
               results[loop][pinTC].vref_h = PASS;
	    }
	 }
         break;
         case EVc_HVtrm_Cal:
         if (Opt.resetCalFactors)
         {
	    Opt.OldCalptr[pinTC].vtrmHV.gain      = (Opt.NoRealCalValue ? 1.0 :Opt.CResultsptr[pinTC].vtrmHV.gain);
	    Opt.OldCalptr[pinTC].vtrmHV.offset    = (Opt.NoRealCalValue ? 0.0 :Opt.CResultsptr[pinTC].vtrmHV.offset);
	    Opt.CResultsptr[pinTC].vtrmHV.offset  = 0.0;
	    Opt.CResultsptr[pinTC].vtrmHV.gain    = 1.0;
	 }

         for (loop = LOW; loop <= HIGH; loop++)
	    results[loop][pinTC].hvtrm = PASS;
         break;

         case EVc_SigGuard_Cal:
         if (Opt.resetCalFactors)
         {
            Opt.OldCalptr[pinTC].tch.gain      = (Opt.NoRealCalValue ? 1.0 :Opt.CResultsptr[pinTC].tch.gain);
            Opt.OldCalptr[pinTC].tch.offset    = (Opt.NoRealCalValue ? 0.0 :Opt.CResultsptr[pinTC].tch.offset);
            Opt.OldCalptr[pinTC].tcl.gain      = (Opt.NoRealCalValue ? 1.0 :Opt.CResultsptr[pinTC].tcl.gain);
            Opt.OldCalptr[pinTC].tcl.offset    = (Opt.NoRealCalValue ? 0.0 :Opt.CResultsptr[pinTC].tcl.offset);
            Opt.CResultsptr[pinTC].tch.offset  = 0.0;
            Opt.CResultsptr[pinTC].tch.gain    = 1.0;
            Opt.CResultsptr[pinTC].tcl.offset  = 0.0;
            Opt.CResultsptr[pinTC].tcl.gain    = 1.0;
         }

         for (loop = LOW; loop <= HIGH; loop++)
         {
            results[loop][pinTC].tch = PASS;
            results[loop][pinTC].tcl = PASS;
         }
         break;
         case EVc_DAC_Cal:
         if (Opt.resetCalFactors)
         {
            for (loop = 0; loop < evR_MAX_DAC_SEGMENTS; loop++)
            {
               Opt.OldCalptr[pinTC].GainDAC[loop].gain     = (Opt.NoRealCalValue ? 1.0 :Opt.CResultsptr[pinTC].GainDAC[loop].gain);
               Opt.OldCalptr[pinTC].GainDAC[loop].offset   = (Opt.NoRealCalValue ? 0.0 :Opt.CResultsptr[pinTC].GainDAC[loop].offset);
               Opt.OldCalptr[pinTC].OffsDAC[loop].gain     = (Opt.NoRealCalValue ? 1.0 :Opt.CResultsptr[pinTC].OffsDAC[loop].gain);
               Opt.OldCalptr[pinTC].OffsDAC[loop].offset   = (Opt.NoRealCalValue ? 0.0 :Opt.CResultsptr[pinTC].OffsDAC[loop].offset);
               Opt.CResultsptr[pinTC].GainDAC[loop].gain   = 1.0;
               Opt.CResultsptr[pinTC].GainDAC[loop].offset = 0.0;
               Opt.CResultsptr[pinTC].OffsDAC[loop].gain   = 1.0;
               Opt.CResultsptr[pinTC].OffsDAC[loop].offset = 0.0;
            }
         }
         Opt.CResultsptr[pinTC].DAC_Bits = 0x0;
         break;
         
         case EVc_PpmuMV_Cal:
	 if ( Opt.resetCalFactors )
	 {
	    pepmem_index = 0;
	    Opt.OldCalptr[pinTC].ppmum[pepmem_index].gain      = (Opt.NoRealCalValue ? 1.0 :Opt.CResultsptr[pinTC].ppmum[pepmem_index].gain);
	    Opt.OldCalptr[pinTC].ppmum[pepmem_index].offset    = (Opt.NoRealCalValue ? 0.0 :Opt.CResultsptr[pinTC].ppmum[pepmem_index].offset);
	    
	    Opt.CResultsptr[pinTC].ppmum[pepmem_index].gain    = 1.0;
	    Opt.CResultsptr[pinTC].ppmum[pepmem_index].offset  = 0.0;
	 }
	 for ( loop = 0; loop < NUM_CAL_POINTS; loop++ )
	    results[loop][pinTC].ppmumv  = PASS;
	 break;
         
         case EVc_PpmuFV_Cal:
         if ( Opt.resetCalFactors )
         {
           Opt.OldCalptr[pinTC].ppmufv.gain      = (Opt.NoRealCalValue ? 1.0 : Opt.CResultsptr[pinTC].ppmufv.gain);
            Opt.OldCalptr[pinTC].ppmufv.offset    = (Opt.NoRealCalValue ? 0.0 : Opt.CResultsptr[pinTC].ppmufv.offset);

            Opt.CResultsptr[pinTC].ppmufv.gain    = 1.0;
            Opt.CResultsptr[pinTC].ppmufv.offset  = 0.0;
	 }	    
	 for ( loop = 0; loop < NUM_CAL_POINTS; loop++ )
	    results[loop][pinTC].ppmufv  = PASS;
         break;
         
	 case EVc_PpmuMI_Cal:
 	 if ( Opt.resetCalFactors ) {
	    for ( pepmem_index = pepmem_start; pepmem_index < pepmem_stop; pepmem_index++ ) {
	       Opt.OldCalptr[pinTC].ppmum[pepmem_index].gain      = (Opt.NoRealCalValue ? 1.0 :Opt.CResultsptr[pinTC].ppmum[pepmem_index].gain);
	       Opt.OldCalptr[pinTC].ppmum[pepmem_index].offset    = (Opt.NoRealCalValue ? 0.0 :Opt.CResultsptr[pinTC].ppmum[pepmem_index].offset);
	       Opt.CResultsptr[pinTC].ppmum[pepmem_index].gain    = 1.0;
	       Opt.CResultsptr[pinTC].ppmum[pepmem_index].offset  = 0.0;
	    }
	 }
	 for ( loop = 0; loop < NUM_CAL_POINTS; loop++ ) {
	    for ( pepmem_index = pepmem_start; pepmem_index < pepmem_stop; pepmem_index++ )
	       results[loop][pinTC].ppmumi[pepmem_index]  = PASS;   
	 }      
	 break;

         case EVc_PpmuFI_Cal:	
 	 if ( Opt.resetCalFactors ) {
	    for ( peppmufi_index = peppmufi_start; peppmufi_index < peppmufi_stop; peppmufi_index++ ) {
	       Opt.OldCalptr[pinTC].ppmufi[peppmufi_index].gain      = (Opt.NoRealCalValue ? 1.0 :Opt.CResultsptr[pinTC].ppmufi[peppmufi_index].gain);
	       Opt.OldCalptr[pinTC].ppmufi[peppmufi_index].offset    = (Opt.NoRealCalValue ? 0.0 :Opt.CResultsptr[pinTC].ppmufi[peppmufi_index].offset);
	       Opt.CResultsptr[pinTC].ppmufi[peppmufi_index].gain    = 1.0;
	       Opt.CResultsptr[pinTC].ppmufi[peppmufi_index].offset  = 0.0;
	    }
	 }
	 for ( loop = 0; loop < NUM_CAL_POINTS; loop++ ) {
	    for ( peppmufi_index = peppmufi_start; peppmufi_index < peppmufi_stop; peppmufi_index++ )
	       results[loop][pinTC].ppmufi[peppmufi_index]  = PASS;
	 }       
	 break;

         case EVc_PpmuResistor_Cal:
 	 if ( Opt.resetCalFactors ) {
	    Opt.OldCalptr[pinTC].calR1.offset  = (Opt.NoRealCalValue ? R5_res : Opt.CResultsptr[pinTC].calR1.offset);
	    Opt.OldCalptr[pinTC].calR2.offset  = (Opt.NoRealCalValue ? R4_res : Opt.CResultsptr[pinTC].calR2.offset);
	    Opt.OldCalptr[pinTC].calR3.offset  = (Opt.NoRealCalValue ? R3_res : Opt.CResultsptr[pinTC].calR3.offset);
	    Opt.OldCalptr[pinTC].calR4.offset  = (Opt.NoRealCalValue ? R2_res : Opt.CResultsptr[pinTC].calR4.offset);
	    Opt.OldCalptr[pinTC].calR5.offset  = (Opt.NoRealCalValue ? R1_res : Opt.CResultsptr[pinTC].calR5.offset);

 
	    Opt.CResultsptr[pinTC].calR1.offset  = R5_res;
	    Opt.CResultsptr[pinTC].calR2.offset  = R4_res;
	    Opt.CResultsptr[pinTC].calR3.offset  = R3_res;
	    Opt.CResultsptr[pinTC].calR4.offset  = R2_res;
	    Opt.CResultsptr[pinTC].calR5.offset  = R1_res;
	 }
	 for ( loop = 0; loop < NUM_CAL_POINTS; loop++ )
	    results[loop][pinTC].resmeas      = PASS;
         break;

         case EVc_PpmuCMRR_Cal:
 	 if ( Opt.resetCalFactors ) {
	    for ( ppmucm_index = peppmufi_start; ppmucm_index < peppmufi_stop; ppmucm_index++ ) {
	       Opt.OldCalptr[pinTC].ppmucm[ppmucm_index].offset    = (Opt.NoRealCalValue ? 0.0 :Opt.CResultsptr[pinTC].ppmucm[ppmucm_index].offset);
	       Opt.CResultsptr[pinTC].ppmucm[ppmucm_index].offset  = 0.0;
	    }
	 }
	 for ( loop = 0; loop < NUM_CAL_POINTS; loop++ ) {
	    for ( ppmucm_index = peppmufi_start; ppmucm_index < peppmufi_stop; ppmucm_index++ )
	       results[loop][pinTC].ppmucm[ppmucm_index]  = PASS;  
	 } 
	 break;

	 case EVc_PpmuClamp_Cal:
 	 if ( Opt.resetCalFactors ) {
	    Opt.OldCalptr[pinTC].ppch.gain      = (Opt.NoRealCalValue ? 1.0 :Opt.CResultsptr[pinTC].ppch.gain);
	    Opt.OldCalptr[pinTC].ppcl.gain      = (Opt.NoRealCalValue ? 1.0 :Opt.CResultsptr[pinTC].ppcl.gain);
	    Opt.OldCalptr[pinTC].ppch.offset    = (Opt.NoRealCalValue ? 0.0 :Opt.CResultsptr[pinTC].ppch.offset);
	    Opt.OldCalptr[pinTC].ppcl.offset    = (Opt.NoRealCalValue ? 0.0 :Opt.CResultsptr[pinTC].ppcl.offset);
	    
	    Opt.CResultsptr[pinTC].ppch.offset  = 0.0;
	    Opt.CResultsptr[pinTC].ppcl.offset  = 0.0;
	    Opt.CResultsptr[pinTC].ppch.gain    = 1.0;
	    Opt.CResultsptr[pinTC].ppcl.gain    = 1.0;
	 }
	 
	 for ( loop = 0; loop < NUM_CAL_POINTS; loop++ ) {
	    results[loop][pinTC].ppch     = PASS;
	    results[loop][pinTC].ppcl     = PASS;
	 }
	 break;
      }  //switch(cal_select)
   }  //pin loop

   //Download cal factors to TPA
   evK_load_caltable(EVk_LEVELS_KEY, Opt.CResultsptr,  sizeof(Opt.CResultsptr[0]), ev_GetMaxTesterPin(), ev_ts->UserConfig.test_head);

   if (TR_DEBUG(LEVELS, BIT_2, FALSE))
      EV_BreakPoint("before cal - default cal factors loaded");
   // **************************** END Calibration Structure Initialization *****************************     
}  //InitCalData


void BreakPoint_Levels(boolean TestRslt, const char *brk_str) {
   if (!(  ((int) EV_CURTP->GetBreakFilter () == 2 ) ||                           // Trigger
           (((int) EV_CURTP->GetBreakFilter () == 1 ) && (!TestRslt)) )) return;  // Fail
   EV_BreakPoint(brk_str);
}



int32 getTestID_Off(dcv_BoardType brdType)
{
   switch (brdType)
   {
      case Pec_FX:  return(0);
      case Pec_HV:  return(10000);
      case Pec_HS:  return(20000);
      case Pec_HD:  return(30000);
   }
   return 0;
}

DCV_SuppressParamCheck::DCV_SuppressParamCheck() : DoRestore(false)
{
    if (EVe_BaseEtic::GetParamCheckFlag() == TRUE)
    {
        EVe_BaseEtic::SetParamCheckFlag(FALSE);
	DoRestore = true;
    }
}

DCV_SuppressParamCheck::~DCV_SuppressParamCheck()
{
    if (DoRestore)
        EVe_BaseEtic::SetParamCheckFlag(TRUE);
}
