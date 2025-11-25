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
// Module:  TmbdGlobalClk.cxx
//
// Purpose: TestMethod file for TMBDFX checker
//
// History:
//          051213 -mpb- Rev. 1.0  Created
//          060131 -mpb- Rev. 1.1  Changed datalogger to global object.
//
////////////////////////////////////////////////////////////////////////////////////

#include "TmbdGlobalClk.hxx"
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
#include "TmbdGlobalClk.mid"

#include "tmuDatalog.h"

#include "ScopeControl.h"

using namespace DCV;

//------------------------------------------------------------------------------

static boolean TmbdGlobalClk_Test()
{
   DiagCriteriaFlt Logger;
   Logger.setDisplayType(SlotChanDisplay);
   Logger.setChansPerSlot(TMUCK_DLOG_CHANS_PER_SLOT);
   Logger.setTestIDIncrement(0);
   Logger.setErrorPresent();
   Logger.set(EngNotFormat);
   Logger.setAttributeColumnWidth(0);

   boolean testStatus = TRUE;
   int GpibAdr = 25;
   int num = 0;
   int select [8] = {7, 5, 3, 1, 2, 4, 6, 8};
   int32 regWrite32, select_channel;
   int32 regMass32 = 0x3e0;
   int32 PecMass32 = 0x22f;
   int fmt128 = 0; // Only one global clk per system

   float Actual_Freq = 0.0,  Actual_Period = 0.0,  Actual_Pulse = 0.0, Actual_RiseTime = 0.0, Actual_FallTime = 0.0;
   float Freq_standar = 0.0, Period_standar = 0.0, Pulse_standar = 0.0, RiseTime_standar = 0.0, FallTime_standar = 0.0;

   // TS_Objs.writeRegister(17,0xe,1);
   if (EV_CURTP->GetDlogFilter() == EV_FILTER_ON)
   printf ("Checking Tmbdfx GlobClk\n");
   tr_write_int(TMINSTRIG1, ~fmt128, 0x220, 0); //Initial state for TMU Trigger
   EVc_Init_Osci(GpibAdr);
   EVc_Trigger_Channel (GpibAdr);
   EVt_delay(1.0,"Wait for Gpib", __FILE__, __LINE__);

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

   printf ("Test 1: Checking TMU BLOCK GlobClk = 50MHz\n");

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

         Actual_Freq = 0.0; Actual_Period = 0.0; Actual_Pulse = 0.0; Actual_RiseTime =0.0; Actual_FallTime = 0.0;
         Freq_standar = 50.0e6; Period_standar = 20.0e-9; Pulse_standar = 10.0e-9; RiseTime_standar = 1.20e-9; FallTime_standar = 1.20e-9;

         printf("\nTMU MUX BLOCK START With --> P_TMBD_IN %d\n", num);
         Actual_Freq = EVc_Ch1_Freq_Osc (GpibAdr);
         EVc_DataLog_Freq (Actual_Freq,  Freq_standar);
         Actual_Period = EVc_Ch1_Period_Osc (GpibAdr);
         EVc_DataLog_Period (Actual_Period, Period_standar);
         Actual_Pulse = EVc_Ch1_PosWidth_Osc (GpibAdr);
         EVc_DataLog_Pulse (Actual_Pulse, Pulse_standar);
         Actual_RiseTime = EVc_Ch1_RiseTime_Osc (GpibAdr);
         EVc_DataLog_RiseTime (Actual_RiseTime, RiseTime_standar);
         Actual_FallTime = EVc_Ch1_FallTime_Osc (GpibAdr);
         EVc_DataLog_FallTime (Actual_FallTime, FallTime_standar);

         Actual_Freq = 0.0; Actual_Period = 0.0; Actual_Pulse = 0.0; Actual_RiseTime =0.0; Actual_FallTime = 0.0;
         printf("\nTMU MUX BLOCK STOP With --> P_TMBD_IN %d\n", num);
         Actual_Freq = EVc_Ch2_Freq_Osc (GpibAdr);
         EVc_DataLog_Freq (Actual_Freq,  Freq_standar);
         Actual_Period = EVc_Ch2_Period_Osc (GpibAdr);
         EVc_DataLog_Period (Actual_Period, Period_standar);
         Actual_Pulse = EVc_Ch2_PosWidth_Osc (GpibAdr);
         EVc_DataLog_Pulse (Actual_Pulse, Pulse_standar);
         Actual_RiseTime = EVc_Ch2_RiseTime_Osc (GpibAdr);
         EVc_DataLog_RiseTime (Actual_RiseTime, RiseTime_standar);
         Actual_FallTime = EVc_Ch2_FallTime_Osc (GpibAdr);
         EVc_DataLog_FallTime (Actual_FallTime, FallTime_standar);

         Actual_Freq = 0.0; Actual_Period = 0.0; Actual_Pulse = 0.0; Actual_RiseTime = 0.0; Actual_FallTime = 0.0;

         if (regWrite32 == 0x260)
         {
            Freq_standar = 25.0e6;
            Period_standar = 40.0e-9;
            Pulse_standar = 20.0e-9;
            RiseTime_standar = 1.20e-9;
            FallTime_standar = 1.20e-9;
            printf("\nTMU MUX BLOCK TRIGGER With --> P_TMBD_IN %d\n", num);
            Actual_Freq = EVc_Ch3_Freq_Osc (GpibAdr);
            EVc_DataLog_Freq (Actual_Freq,  Freq_standar);
            Actual_Period = EVc_Ch3_Period_Osc (GpibAdr);
            EVc_DataLog_Period (Actual_Period, Period_standar);
            Actual_Pulse = EVc_Ch3_PosWidth_Osc (GpibAdr);
            EVc_DataLog_Pulse (Actual_Pulse, Pulse_standar);
            Actual_RiseTime = EVc_Ch3_RiseTime_Osc (GpibAdr);
            EVc_DataLog_RiseTime (Actual_RiseTime, RiseTime_standar);
            Actual_FallTime = EVc_Ch3_FallTime_Osc (GpibAdr);
            EVc_DataLog_FallTime (Actual_FallTime, FallTime_standar);
         }
         else
         {
            printf("\nTMU MUX BLOCK TRIGGER With --> P_TMBD_IN %d\n", num);
            Actual_Freq = EVc_Ch3_Freq_Osc (GpibAdr);
            EVc_DataLog_Freq (Actual_Freq,  Freq_standar);
            Actual_Period = EVc_Ch3_Period_Osc (GpibAdr);
            EVc_DataLog_Period (Actual_Period, Period_standar);
            Actual_Pulse = EVc_Ch3_PosWidth_Osc (GpibAdr);
            EVc_DataLog_Pulse (Actual_Pulse, Pulse_standar);
            Actual_RiseTime = EVc_Ch3_RiseTime_Osc (GpibAdr);
            EVc_DataLog_RiseTime (Actual_RiseTime, RiseTime_standar);
            Actual_FallTime = EVc_Ch3_FallTime_Osc (GpibAdr);
            EVc_DataLog_FallTime (Actual_FallTime, FallTime_standar);
         }
      }
      num++;
   } //for(z) loop

   ////////////////////////////////////////////////////////////
   // Test 2:
   // Using loop back from J7 and J8
   ////////////////////////////////////////////////////////////
   printf ("Test 2: Checking PEC_IN BLOCK GlobClk = 50MHz\n");
   tr_write_int(TMMUXSEL, ~fmt128, 0x2aaa,0);  //Set Refclk to 0
#if  0 // temporarily commented out
   for (int i = 0x220; i < 0x228; i++)
   {
      select_channel = i & 0xf;
      regWrite32 = i & PecMass32;
      tr_write_int(TMSTART, ~fmt128, regWrite32, 0);
      tr_write_int(TMSTOP, ~fmt128, regWrite32, 0);
      tr_write_int(TMINSTRIG1, ~fmt128, regWrite32, 0);

      Actual_Freq = 0.0; Actual_Period = 0.0; Actual_Pulse = 0.0; Actual_RiseTime =0.0; Actual_FallTime = 0.0;
      Freq_standar = 50.0e6; Period_standar = 20.0e-9; Pulse_standar = 10.0e-9; RiseTime_standar = 1.20e-9; FallTime_standar = 1.20e-9;

      printf("\n Checking P_PEC_IN 0..7: Start At Channel: %d  START ", select[select_channel]);
      Actual_Freq = EVc_Ch1_Freq_Osc (GpibAdr);
      EVc_DataLog_Freq (Actual_Freq,  Freq_standar);
      Actual_Period = EVc_Ch1_Period_Osc (GpibAdr);
      EVc_DataLog_Period (Actual_Period, Period_standar);
      Actual_Pulse = EVc_Ch1_PosWidth_Osc (GpibAdr);
      EVc_DataLog_Pulse (Actual_Pulse, Pulse_standar);
      Actual_RiseTime = EVc_Ch1_RiseTime_Osc (GpibAdr);
      EVc_DataLog_RiseTime (Actual_RiseTime, RiseTime_standar);
      Actual_FallTime = EVc_Ch1_FallTime_Osc (GpibAdr);
      EVc_DataLog_FallTime (Actual_FallTime, FallTime_standar);

      Actual_Freq = 0.0; Actual_Period = 0.0; Actual_Pulse = 0.0; Actual_RiseTime =0.0; Actual_FallTime = 0.0;
      printf("\n Checking P_PEC_IN 0..7: Start At Channel: %d  STOP ", select[select_channel]);
      Actual_Freq = EVc_Ch2_Freq_Osc (GpibAdr);
      EVc_DataLog_Freq (Actual_Freq,  Freq_standar);
      Actual_Period = EVc_Ch2_Period_Osc (GpibAdr);
      EVc_DataLog_Period (Actual_Period, Period_standar);
      Actual_Pulse = EVc_Ch2_PosWidth_Osc (GpibAdr);
      EVc_DataLog_Pulse (Actual_Pulse, Pulse_standar);
      Actual_RiseTime = EVc_Ch2_RiseTime_Osc (GpibAdr);
      EVc_DataLog_RiseTime (Actual_RiseTime, RiseTime_standar);
      Actual_FallTime = EVc_Ch2_FallTime_Osc (GpibAdr);
      EVc_DataLog_FallTime (Actual_FallTime, FallTime_standar);

      Actual_Freq = 0.0; Actual_Period = 0.0; Actual_Pulse = 0.0; Actual_RiseTime =0.0; Actual_FallTime = 0.0;
      printf(" Checking P_PEC_IN 0..7: Start At Channel: %d  TRIGGER ", select[select_channel]);
      Actual_Freq = EVc_Ch3_Freq_Osc (GpibAdr);
      EVc_DataLog_Freq (Actual_Freq,  Freq_standar);
      Actual_Period = EVc_Ch3_Period_Osc (GpibAdr);
      EVc_DataLog_Period (Actual_Period, Period_standar);
      Actual_Pulse = EVc_Ch3_PosWidth_Osc (GpibAdr);
      EVc_DataLog_Pulse (Actual_Pulse, Pulse_standar);
      Actual_RiseTime = EVc_Ch3_RiseTime_Osc (GpibAdr);
      EVc_DataLog_RiseTime (Actual_RiseTime, RiseTime_standar);
      Actual_FallTime = EVc_Ch3_FallTime_Osc (GpibAdr);
      EVc_DataLog_FallTime (Actual_FallTime, FallTime_standar);

   } // end for (i)
#endif //
   return(testStatus);

} // Board_id_test



//------------------------------------------------------------------------------
tm_rslt TmbdGlobalClk::Execute( void )
{
  DiagCriteriaFlt Logger;
  Logger.displayTestTitle("tmu_ck: TmbdGlobalClk Test");

  int32 tmbdnum = 0;

  if (Tmbd_GlobalClk_Test)
  {
    if ((boolean)(ev_ts->GetUserBdStatus(TMBBID, ~0, tmbdnum) == INSTALLED))
    {
      TmbdGlobalClk_Test();
    }
  }

//Logger.displayTestSummary();
  return Logger.getTestResult();

} // TmbdGlobalClk::Execute */

//------------------------------------------------------------------------------
void TmbdGlobalClk::MakeReady( EVt_MethodStages  )
{
} // TmbdGlobalClk::MakeReady */

//------------------------------------------------------------------------------
void TmbdGlobalClk::StartUp( void )
{
} // TmbdGlobalClk::StartUp */

//------------------------------------------------------------------------------
boolean TmbdGlobalClk::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // TmbdGlobalClk::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue TmbdGlobalClk::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // TmbdGlobalClk::RTParamCheck */

//------------------------------------------------------------------------------
void TmbdGlobalClk::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // TmbdGlobalClk::Reset */

//------------------------------------------------------------------------------
void TmbdGlobalClk::Release( void )
{
} // TmbdGlobalClk::Release */

//------------------------------------------------------------------------------
void TmbdGlobalClk::Help( void )
{
} // TmbdGlobalClk::Help */

//------------------------------------------------------------------------------
void TmbdGlobalClk::ProgramLoad( void )
{
} // TmbdGlobalClk::ProgramLoad */

//------------------------------------------------------------------------------
void TmbdGlobalClk::ProgramUnLoad( void )
{
} // TmbdGlobalClk::ProgramUnLoad */

//------------------------------------------------------------------------------
void TmbdGlobalClk::ProcessStart( void )
{
} // TmbdGlobalClk::ProcessStart */

//------------------------------------------------------------------------------
void TmbdGlobalClk::ProcessEnd( void )
{
} // TmbdGlobalClk::ProcessEnd */

//------------------------------------------------------------------------------
void TmbdGlobalClk::ResetRecover( void )
{
} // TmbdGlobalClk::ResetRecover */

//------------------------------------------------------------------------------
const char* TmbdGlobalClk::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TmbdGlobalClk::CompileDate */


