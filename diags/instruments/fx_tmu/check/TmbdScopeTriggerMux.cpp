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
// Module:  TmbdScopeTriggerMux.cxx
//
// Purpose: TestMethod file for TMBDFX checker
//
// History:
//          051213 -mpb- Rev. 1.0  Created
//          060131 -mpb- Rev. 1.1  Changed datalogger to global object.
//
////////////////////////////////////////////////////////////////////////////////////

#include "TmbdScopeTriggerMux.hxx"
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
#include "TmbdScopeTriggerMux.mid"

#include "tmuDatalog.h"
#include "ScopeControl.h"

using namespace DCV;
using namespace XS_DIAGS;

//------------------------------------------------------------------------------


static boolean TmbdScopeTriggerMux_Test()
{
   boolean testStatus = TRUE;
   bool checkerStatus = TRUE;
   int GpibAdr = 25;
   int num = 0;
   int32 fmt128 = 0;
   int32 regWrite32;
   int32 regMass32 = 0x3e0;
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

   tr_write_int(TMINSTRIG1, ~fmt128, 0x220, 0); //Initial state for TMU Trigger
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

                  if (regWrite32 == 0x260)
               {
               Actual_Freq = 0.0; Actual_Period = 0.0; Actual_Pulse = 0.0; Actual_RiseTime =0.0; //Actual_FallTime = 0.0;
                Freq_standar = 25.0e6; Period_standar = 40.0e-9; Pulse_standar = 20.0e-9; RiseTime_standar = 1.20e-9; //FallTime_standar = 1.20e-9;
               printf("\nTMU MUX BLOCK TRIGGER With --> P_TMBD_IN %d\n", num);
               Actual_Freq = EVc_Ch3_Freq_Osc (GpibAdr);
               EVc_DataLog_Freq (Actual_Freq,  Freq_standar);
               Actual_Period = EVc_Ch3_Period_Osc (GpibAdr);
               EVc_DataLog_Period (Actual_Period, Period_standar);
               Actual_Pulse = EVc_Ch3_PosWidth_Osc (GpibAdr);
               EVc_DataLog_Pulse (Actual_Pulse, Pulse_standar);
               Actual_RiseTime = EVc_Ch3_RiseTime_Osc (GpibAdr);
               EVc_DataLog_RiseTime (Actual_RiseTime, RiseTime_standar);
               BreakInTest::create()->now ("Break After Test", "Break After Test");
#if 0
               BreakOnFail::create()->now ("Break After Test", "Break After Test");
#endif
               //       Actual_FallTime = EVc_Ch3_FallTime_Osc (GpibAdr);
        //       EVc_DataLog_FallTime (Actual_FallTime, FallTime_standar);
               }

               else
               {
               Actual_Freq = 0.0; Actual_Period = 0.0; Actual_Pulse = 0.0; Actual_RiseTime =0.0; //Actual_FallTime = 0.0;
               printf("\nTMU MUX BLOCK TRIGGER With --> P_TMBD_IN %d\n", num);
               Actual_Freq = EVc_Ch3_Freq_Osc (GpibAdr);
               EVc_DataLog_Freq (Actual_Freq,  Freq_standar);
               Actual_Period = EVc_Ch3_Period_Osc (GpibAdr);
               EVc_DataLog_Period (Actual_Period, Period_standar);
               Actual_Pulse = EVc_Ch3_PosWidth_Osc (GpibAdr);
               EVc_DataLog_Pulse (Actual_Pulse, Pulse_standar);
               Actual_RiseTime = EVc_Ch3_RiseTime_Osc (GpibAdr);
               EVc_DataLog_RiseTime (Actual_RiseTime, RiseTime_standar);
               BreakInTest::create()->now ("Break After Test", "Break After Test");
#if 0
               BreakOnFail::create()->now ("Break After Test", "Break After Test");
#endif
        //       Actual_FallTime = EVc_Ch3_FallTime_Osc (GpibAdr);
         //      EVc_DataLog_FallTime (Actual_FallTime, FallTime_standar);
                }
                }
          num++;

          } //for(z) loop

   return(checkerStatus);
} // Board_id_test



//------------------------------------------------------------------------------
tm_rslt TmbdScopeTriggerMux::Execute( void )
{
  DiagCriteriaFlt Logger;
  Logger.displayTestTitle("tmu_ck: Scope TMBD_IN BLOCK: Trigger Mux Test");
  validateTmuSlot(Test_pins);
  Logger.set(FloatFormat);

  if (Tmbd_ScopeTriggerMux_Test)
  {
    TmbdScopeTriggerMux_Test();
  }

  Logger.displayTestSummary();
  return Logger.getTestResult();

} // TmbdScopeTriggerMux::Execute */

//------------------------------------------------------------------------------
void TmbdScopeTriggerMux::MakeReady( EVt_MethodStages  )
{
} // TmbdScopeTriggerMux::MakeReady */

//------------------------------------------------------------------------------
void TmbdScopeTriggerMux::StartUp( void )
{
} // TmbdScopeTriggerMux::StartUp */

//------------------------------------------------------------------------------
boolean TmbdScopeTriggerMux::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // TmbdScopeTriggerMux::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue TmbdScopeTriggerMux::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // TmbdScopeTriggerMux::RTParamCheck */

//------------------------------------------------------------------------------
void TmbdScopeTriggerMux::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // TmbdScopeTriggerMux::Reset */

//------------------------------------------------------------------------------
void TmbdScopeTriggerMux::Release( void )
{
} // TmbdScopeTriggerMux::Release */

//------------------------------------------------------------------------------
void TmbdScopeTriggerMux::Help( void )
{
} // TmbdScopeTriggerMux::Help */

//------------------------------------------------------------------------------
void TmbdScopeTriggerMux::ProgramLoad( void )
{
} // TmbdScopeTriggerMux::ProgramLoad */

//------------------------------------------------------------------------------
void TmbdScopeTriggerMux::ProgramUnLoad( void )
{
} // TmbdScopeTriggerMux::ProgramUnLoad */

//------------------------------------------------------------------------------
void TmbdScopeTriggerMux::ProcessStart( void )
{
} // TmbdScopeTriggerMux::ProcessStart */

//------------------------------------------------------------------------------
void TmbdScopeTriggerMux::ProcessEnd( void )
{
} // TmbdScopeTriggerMux::ProcessEnd */

//------------------------------------------------------------------------------
void TmbdScopeTriggerMux::ResetRecover( void )
{
} // TmbdScopeTriggerMux::ResetRecover */

//------------------------------------------------------------------------------
const char* TmbdScopeTriggerMux::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TmbdScopeTriggerMux::CompileDate */


