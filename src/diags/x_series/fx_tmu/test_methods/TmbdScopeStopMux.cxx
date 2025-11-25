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
// Module:  TmbdScopeStopMux.cxx
//
// Purpose: TestMethod file for TMBDFX checker
//
// History:
//          051213 -mpb- Rev. 1.0  Created
//          060131 -mpb- Rev. 1.1  Changed datalogger to global object.
//
////////////////////////////////////////////////////////////////////////////////////

#include "TmbdScopeStopMux.hxx"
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
#include "TmbdScopeStopMux.mid"

#include "tmuDatalog.h"
#include "ScopeControl.h"

using namespace DCV;
using namespace XS_DIAGS;

//------------------------------------------------------------------------------


static boolean TmbdScopeStopMux_Test()
{
   boolean testStatus = TRUE;
   bool checkerStatus = TRUE;
   int GpibAdr = 25;
   int num = 0;
   int32 fmt128 = 0;
   int32 regWrite32;
   int32 regMass32 = 0x3e0;
   int32 clkWrite32;
   int32 clkMass32 = 0x1F;
   float Actual_Freq = 0.0;
   float Actual_Period = 0.0;
   float Actual_Pulse = 0.0;
   float Actual_RiseTime = 0.0;
   //float Actual_FallTime = 0.0;
   float Freq_standar = 0.0;
   float Period_standar = 0.0;
   float Pulse_standar = 0.0;
   float RiseTime_standar = 0.0;
   //float FallTime_standar = 0.0;

   float Freq_Presc[4] =   {25.0e6,   12.5e6,  6.25e6, 3.12e6};
   float Period_Presc[4] = {40.0e-9,  80.0e-9, 160.0e-9, 320.0e-9};

   tr_write_int(TMINSTRIG1, ~fmt128, 0x220, 0); //Initial state for TMU Trigger

   // TODO:  should call EVm_SetTMUClkDiv() instead.
   tr_write_int(CDIVCNTL, ~fmt128, 0x10, 0); //Initial state for Prescalar to pass through
   EVc_Init_Osci(GpibAdr);
   EVc_Trigger_Channel (GpibAdr);

 //Using loop back from (J8):  Muxing P_TMBD_IN (page 45) and measure at TMU_(START, STOP, TRIGGER)_EXT
 //                            Muxing P_CLK and measure at TMU_(START, STOP, TRIGGER)_EXT
 //J8  Ref_clk_0_P  connect to  TMU_(START,STOP,TRIGGER)_IN_P
 //J8  Ref_clk_0_N  connect to  TMU_(START,STOP,TRIGGER)_IN_N
      /*   9    8   7   6   5
           1    0   0   1   1   =   0x260   TMBD_IN_P0
           1    0   1   0   1   =   0x2a0            1
           1    0   1   1   1   =   0x2e0            2
           1    1   0   0   1   =   0x320            3
           1    1   0   1   1   =   0x360   TMU_BUS_IN  (SKIP NOT TEST)
           1    1   1   0   1   =   0X3a0   P_CLK0_IN
           1    1   1   1   1   =   0x3e0   P_CLK1_IN*/

    //  printf ("Test 1: Checking TMU BLOCK GlobClk = 50MHz\n");

      for (int z = 0x260; z < 0x420; z++) 
          {
          regWrite32 = z & regMass32;
          z = z + 0x3f;
          if (regWrite32 == 0x360 || regWrite32 == 0x3e0)
              {
              }
          else
              {
              tr_write_int(TMSTART, ~fmt128, regWrite32, 0);
              tr_write_int(TMSTOP, ~fmt128, regWrite32, 0);
              tr_write_int(TMINSTRIG1, ~fmt128, regWrite32, 0);
              tr_write_int(TMMUXSEL, ~fmt128, 0xc00,0);

               Actual_Freq = 0.0; Actual_Period = 0.0; Actual_Pulse = 0.0; Actual_RiseTime =0.0; //Actual_FallTime = 0.0;
               Freq_standar = 50.0e6; Period_standar = 20.0e-9; Pulse_standar = 10.0e-9; RiseTime_standar = 1.20e-9; //FallTime_standar = 1.20e-9;
               printf("\nTMU MUX BLOCK STOP --> P_TMBD_IN %d\n", num);

               Actual_Freq = EVc_Ch2_Freq_Osc (GpibAdr);
               testStatus = EVc_DataLog_Freq (Actual_Freq,  Freq_standar);
               Actual_Period = EVc_Ch2_Period_Osc (GpibAdr);
               testStatus = EVc_DataLog_Period (Actual_Period, Period_standar);
               Actual_Pulse = EVc_Ch2_PosWidth_Osc (GpibAdr);
               testStatus = EVc_DataLog_Pulse (Actual_Pulse, Pulse_standar);
               Actual_RiseTime = EVc_Ch2_RiseTime_Osc (GpibAdr);
               testStatus = EVc_DataLog_RiseTime (Actual_RiseTime, RiseTime_standar);

               if (!testStatus)
               {
#if 0
                 BreakOnFail::create()->now ("Break After Test", "Break After Test");
#endif
               }
               else BreakInTest::create()->now ("Break After Test", "Break After Test");
               //    Actual_FallTime = EVc_Ch2_FallTime_Osc (GpibAdr);
           //    testStatus = EVc_DataLog_FallTime (Actual_FallTime, FallTime_standar);
               checkerStatus &= testStatus;
                }
          num++;

          } //for(z) loop

      int prec = 0;
       for (int p = 0x260; p < 0x2a0; p++)
        {
         regWrite32 = p & regMass32;
         p = p + 0x3f;

         //initialize Tmbdfx 
         tr_write_int(TMSTART, ~fmt128, regWrite32, 0);
         tr_write_int(TMSTOP, ~fmt128, regWrite32, 0);
         tr_write_int(TMINSTRIG1, ~fmt128, regWrite32, 0);
         tr_write_int(TMMUXSEL, ~fmt128, 0xc00,0);

         printf("\nTMU MUX BLOCK STOP: PRESCALE --> P_TMBD_IN %d\n", prec++);
            for (int dividedclock = 0x1C; dividedclock <= 0x1F ; dividedclock++) 
            {
              clkWrite32 = dividedclock & clkMass32; 

			   // TODO:  should call EVm_SetTMUClkDiv() instead.
              tr_write_int(CDIVCNTL, ~fmt128, clkWrite32, 0);
                
              Actual_Freq = 0.0; Actual_Period = 0.0;
              Actual_Freq = EVc_Ch2_Freq_Prescale (GpibAdr);
              testStatus = EVc_DataLog_Freq (Actual_Freq,  Freq_Presc[clkWrite32-0x1c]);
              Actual_Period = EVc_Ch2_Period_Prescale (GpibAdr);
              testStatus = EVc_DataLog_Period (Actual_Period, Period_Presc[clkWrite32-0x1c]);
              if (!testStatus)
              {
#if 0
            	  BreakOnFail::create()->now ("Break After Test", "Break After Test");
#endif
              }
               else BreakInTest::create()->now ("Break After Test", "Break After Test");
              checkerStatus &= testStatus;
             }
           prec++;
         }
          

	   // TODO:  should call EVm_SetTMUClkDiv() instead.
      tr_write_int(CDIVCNTL, ~fmt128, 0x10, 0); //Initial state for Prescalar to pass through
   return(checkerStatus);
} // Board_id_test



//------------------------------------------------------------------------------
tm_rslt TmbdScopeStopMux::Execute( void )
{
  DiagCriteriaFlt Logger;
  Logger.displayTestTitle("tmu_ck: Scope TMBD_IN BLOCK: Stop Mux Test");
  validateTmuSlot(Test_pins);
  Logger.set(FloatFormat);

  if (Tmbd_ScopeStopMux_Test)
  {
    TmbdScopeStopMux_Test();
  }

#if 0
  Logger.displayTestSummary();
#endif
  return Logger.getTestResult();

} // TmbdScopeStopMux::Execute */

//------------------------------------------------------------------------------
void TmbdScopeStopMux::MakeReady( EVt_MethodStages  )
{
} // TmbdScopeStopMux::MakeReady */

//------------------------------------------------------------------------------
void TmbdScopeStopMux::StartUp( void )
{
} // TmbdScopeStopMux::StartUp */

//------------------------------------------------------------------------------
boolean TmbdScopeStopMux::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // TmbdScopeStopMux::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue TmbdScopeStopMux::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // TmbdScopeStopMux::RTParamCheck */

//------------------------------------------------------------------------------
void TmbdScopeStopMux::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // TmbdScopeStopMux::Reset */

//------------------------------------------------------------------------------
void TmbdScopeStopMux::Release( void )
{
} // TmbdScopeStopMux::Release */

//------------------------------------------------------------------------------
void TmbdScopeStopMux::Help( void )
{
} // TmbdScopeStopMux::Help */

//------------------------------------------------------------------------------
void TmbdScopeStopMux::ProgramLoad( void )
{
} // TmbdScopeStopMux::ProgramLoad */

//------------------------------------------------------------------------------
void TmbdScopeStopMux::ProgramUnLoad( void )
{
} // TmbdScopeStopMux::ProgramUnLoad */

//------------------------------------------------------------------------------
void TmbdScopeStopMux::ProcessStart( void )
{
} // TmbdScopeStopMux::ProcessStart */

//------------------------------------------------------------------------------
void TmbdScopeStopMux::ProcessEnd( void )
{
} // TmbdScopeStopMux::ProcessEnd */

//------------------------------------------------------------------------------
void TmbdScopeStopMux::ResetRecover( void )
{
} // TmbdScopeStopMux::ResetRecover */

//------------------------------------------------------------------------------
const char* TmbdScopeStopMux::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TmbdScopeStopMux::CompileDate */


