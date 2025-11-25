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
// Module:  TmbdScopePecTriggerMux.cxx
//
// Purpose: TestMethod file for TMBDFX checker
//
// History:
//          051213 -mpb- Rev. 1.0  Created
//          060131 -mpb- Rev. 1.1  Changed datalogger to global object.
//
////////////////////////////////////////////////////////////////////////////////////

#include "TmbdScopePecTriggerMux.hxx"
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
#include "TmbdScopePecTriggerMux.mid"

#include "tmuDatalog.h"
#include "ScopeControl.h"

using namespace DCV;
using namespace XS_DIAGS;

//------------------------------------------------------------------------------


static boolean TmbdScopePecTriggerMux_Test()
{
   boolean testStatus = TRUE;
   boolean checkerStatus = TRUE;
   int GpibAdr = 25;
   int num = 0;
   int select [8] = {7, 5, 3, 1, 2, 4, 6, 8};
   int32 fmt128 = 0;
   int32 regWrite32, select_channel;
   int32 regMass32 = 0x3e0;
   int32 PecMass32 = 0x22f;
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

//////////////////////////////////////////////////////////////////////////////////////
//Test 2:
// Using loop back from J7 and J8
/////////////////////////////////////////////////////////////////////////////////////
      tr_write_int(TMMUXSEL, ~fmt128, 0x2aaa,0);  //Set Refclk to 0

      for (int i = 0x220; i < 0x228; i++)
          {
          select_channel = i & 0xf;
          regWrite32 = i & PecMass32;
          tr_write_int(TMSTART, ~fmt128, regWrite32, 0);
          tr_write_int(TMSTOP, ~fmt128, regWrite32, 0);
          tr_write_int(TMINSTRIG1, ~fmt128, regWrite32, 0);

          Actual_Freq = 0.0; Actual_Period = 0.0; Actual_Pulse = 0.0; Actual_RiseTime =0.0; //Actual_FallTime = 0.0;
          Freq_standar = 25.0e6; Period_standar = 40.0e-9; Pulse_standar = 20.0e-9; RiseTime_standar = 1.20e-9; //FallTime_standar = 1.20e-9;

          printf("\n Checking P_PEC_IN 0..7: Start At Channel: %d  TRIGGER \n", select[select_channel]);
          Actual_Freq = EVc_Ch3_Freq_Osc (GpibAdr);
          testStatus = EVc_DataLog_Freq (Actual_Freq,  Freq_standar);
          Actual_Period = EVc_Ch3_Period_Osc (GpibAdr);
          testStatus = EVc_DataLog_Period (Actual_Period, Period_standar);
          Actual_Pulse = EVc_Ch3_PosWidth_Osc (GpibAdr);
          testStatus = EVc_DataLog_Pulse (Actual_Pulse, Pulse_standar);
          Actual_RiseTime = EVc_Ch3_RiseTime_Osc (GpibAdr);
          testStatus = EVc_DataLog_RiseTime (Actual_RiseTime, RiseTime_standar);
          BreakInTest::create()->now ("Break After Test", "Break After Test");
#if 0
          BreakOnFail::create()->now ("Break After Test", "Break After Test");
#endif
          //      Actual_FallTime = EVc_Ch3_FallTime_Osc (GpibAdr);
          //      testStatus = EVc_DataLog_FallTime (Actual_FallTime, FallTime_standar);
          checkerStatus &= testStatus;
          }// for loop

   return(checkerStatus);
} // Board_id_test



//------------------------------------------------------------------------------
tm_rslt TmbdScopePecTriggerMux::Execute( void )
{
  DiagCriteriaFlt Logger;
  Logger.displayTestTitle("tmu_ck: Scope PEC_IN BLOCK: Trigger Mux Test");
 validateTmuSlot(Test_pins);
  Logger.set(FloatFormat);

  if (Tmbd_PecTriggerMux_Test)
  {
    TmbdScopePecTriggerMux_Test();
  }

#if 0
  Logger.displayTestSummary();
#endif
  return Logger.getTestResult();

} // TmbdScopePecTriggerMux::Execute */

//------------------------------------------------------------------------------
void TmbdScopePecTriggerMux::MakeReady( EVt_MethodStages  )
{
} // TmbdScopePecTriggerMux::MakeReady */

//------------------------------------------------------------------------------
void TmbdScopePecTriggerMux::StartUp( void )
{
} // TmbdScopePecTriggerMux::StartUp */

//------------------------------------------------------------------------------
boolean TmbdScopePecTriggerMux::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // TmbdScopePecTriggerMux::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue TmbdScopePecTriggerMux::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // TmbdScopePecTriggerMux::RTParamCheck */

//------------------------------------------------------------------------------
void TmbdScopePecTriggerMux::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // TmbdScopePecTriggerMux::Reset */

//------------------------------------------------------------------------------
void TmbdScopePecTriggerMux::Release( void )
{
} // TmbdScopePecTriggerMux::Release */

//------------------------------------------------------------------------------
void TmbdScopePecTriggerMux::Help( void )
{
} // TmbdScopePecTriggerMux::Help */

//------------------------------------------------------------------------------
void TmbdScopePecTriggerMux::ProgramLoad( void )
{
} // TmbdScopePecTriggerMux::ProgramLoad */

//------------------------------------------------------------------------------
void TmbdScopePecTriggerMux::ProgramUnLoad( void )
{
} // TmbdScopePecTriggerMux::ProgramUnLoad */

//------------------------------------------------------------------------------
void TmbdScopePecTriggerMux::ProcessStart( void )
{
} // TmbdScopePecTriggerMux::ProcessStart */

//------------------------------------------------------------------------------
void TmbdScopePecTriggerMux::ProcessEnd( void )
{
} // TmbdScopePecTriggerMux::ProcessEnd */

//------------------------------------------------------------------------------
void TmbdScopePecTriggerMux::ResetRecover( void )
{
} // TmbdScopePecTriggerMux::ResetRecover */

//------------------------------------------------------------------------------
const char* TmbdScopePecTriggerMux::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TmbdScopePecTriggerMux::CompileDate */


