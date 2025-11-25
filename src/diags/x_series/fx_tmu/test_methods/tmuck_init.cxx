//******************************************************************************
//
//  Module : tmuck_init.cxx
//  Purpose: Set up the diag registry pointer (aka Dlog pointer) for tmu cal,
//  verify, or checker.
//
//  Created:  2008-04-03   B. White
//
//******************************************************************************

// IMPORT LIBRARIES ************************************************************

#include "tmuck_init.hxx"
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
#include "tmuck_init.mid"

#include "LbSupport.h"          // For DcvLoadboardInterface
#include "SetDcvDlog.h"       // Code for setDcvDlogPntrs()

DiagRegistry localRegistry[]
= {
//////////////////////////////////////////////////////////////////////////
// Description                                         First  Last+1
// ------------------------------------------          -----  ------

   // FXTMU Cal and Verify
   // Reserve a wide range here; TestID's are computed in the program
   { "tmu_cal: Timing Cal",                             0,  50000000 },
   { "tmu_vrf: Timing Verify",                          0,  50000000 },
   { "tmu_cal: FXTMU DC Cal",                           0, 430000000 },
   { "tmu_vrf: FXTMU DC Cal Verify",                    0, 430000000 },
   { "TimeCal Compare Cal Factor Check",        500000000, 600000000 },
      // End FXTMU Cal and Verify

// TMU checker (tmu_ck)
   { "tmu_ck: Result of TMU Digital Tests",                          1000000, 1010000 },
   { "tmu_ck: EEPROM Test",                                          1010000, 1020000 },
   { "tmu_ck: Board Id Test",                                        1020000, 1030000 },
   { "tmu_ck: Temperature Test",                                     1030000, 1040000 },

   { "tmu_ck: DataBus Test",                                         1040000, 1041000 },
   { "tmu_ck: Tmbdfx DataBus Test",                                  1041000, 1042000 },
   { "tmu_ck: Facfx DataBus Test",                                   1042000, 1043000 },
   { "tmu_ck: RefClkfx DataBus Test",                                1043000, 1044000 },
   { "tmu_ck: Tmu DataBus Test",                                     1044000, 1050000 },

   { "tmu_ck: Register Test",                                        1050000, 1051000 },
   { "tmu_ck: Tmbdfx Register Test",                                 1051000, 1052000 },
   { "tmu_ck: Tmu Register Test",                                    1052000, 1053000 },
   { "tmu_ck: Fac Register Test",                                    1053000, 1054000 },
   { "tmu_ck: Refclk Register Test",                                 1054000, 1055000 },
   { "tmu_ck: OVI Cal Test",                                         1055000, 2000000 },

   { "tmu_ck: Impedance Test",                                       2000000, 3000000 },
   { "tmu_ck: Open Circuit Termination Test",                        3000000, 4000000 },
   { "tmu_ck: Protection Diode Test",                                4000000, 5000000 },
   { "tmu_ck: Refclk Frequency Test",                                5000000, 6000000 },
   { "tmu_ck: VCO Cal Chk",                                          6000000, 7000000 },

   // Offset for MuxMode and range (Direct,Indirect,25V,100V) is internal
   // (in tmk_ck) for all functionality tests.
   // functionality tests:
   { "tmu_ck: Path Function Test",                                 100000000, 110000000 },
   { "tmu_ck: Direct Path Function Test",                          110000000, 120000000 },
   { "tmu_ck: Indirect Path Function Test",                        120000000, 130000000 },
   { "tmu_ck: 25V Path Function Test",                             130000000, 140000000 },
   { "tmu_ck: 25V Path Low Voltage Function Test",                 140000000, 150000000 },
   { "tmu_ck: 100V Path Function Test",                            150000000, 160000000 },

   { "tmu_ck: Trigger Function Test",                              160000000, 170000000 },
   { "tmu_ck: Direct Trigger Path Function Test",                  170000000, 180000000 },
   { "tmu_ck: Indirect Trigger Path Function Test",                180000000, 190000000 },
   { "tmu_ck: 25V Trigger Path Function Test",                     190000000, 200000000 },
   { "tmu_ck: 25V Trigger Path Low Voltage Function Test",         200000000, 210000000 },
   { "tmu_ck: 100V Trigger Path Function Test",                    210000000, 220000000 },

   { "tmu_ck: Frequency Test",                                      12000000, 13000000 },
   { "tmu_ck: Period Test",                                         13000000, 14000000 },
   { "tmu_ck: DutyCycle Test",                                      14000000, 15000000 },
   { "tmu_ck: Streaming Data Test",                                 15000000, 16000000 },
   { "tmu_ck: RiseTimeFallTime Test",                               16000000, 17000000 },
   { "tmu_ck: PulseWidth Test",                                     17000000, 18000000 },
   { "tmu_ck: Auto Retrigger Test",                                 18000000, 19000000 },
   { "tmu_ck: Event Skip Test",                                     19000000, 20000000 },
   { "tmu_ck: Hysteresis Test",                                     20000000, 21000000 },
   { "tmu_ck: Burst Read Test",                                     21000000, 22000000 },
   // end of functionality tests

   { "TmbdFx DUT IO Test",                                          90000000, 90600000 },
   { "TmbdFx DUT IO Cbit Test",                                     90000000, 90600000 },

   // from TmbdPecStopMux.cxx
   { "tmu_ck: PecStopMux Block Test",                               40000000, 42000000 },
   { "tmu_ck: PecStopMux Block: Frequency Test",                    42000000, 43000000 },
   { "tmu_ck: PecStopMux Block: Period Test",                       43000000, 44000000 },
   { "tmu_ck: PecStopMux Block: DutyCycle Test",                    44000000, 46000000 },
   { "tmu_ck: PecStopMux Block: RiseTime Test",                     46000000, 50000000 },

    // from TmbdPecTrigMux.cxx
   { "tmu_ck: PEC Trigger Mux Block Test",                          50000000, 51000000 },

   // from TmbdScopePecStartMux.cxx
   { "tmu_ck: Scope PEC_IN BLOCK: Start Mux Test",                  51000000, 52000000 },

   // from ?
   { "tmu_ck: Scope PEC_IN BLOCK: Stop Mux Test",                   52000000, 53000000 },
   { "tmu_ck: Scope PEC_IN BLOCK: Trigger Mux Test",                53000000, 54000000 },

   { "tmu_ck: TMU Stop Mux Block Test",                             54000000, 55000000 },
   { "tmu_ck: Stop Mux Block: Frequency Test",                      55000000, 56000000 },
   { "tmu_ck: Stop Mux Block: Period Test",                         56000000, 57000000 },
   { "tmu_ck: Stop Mux Block: DutyCycle Test",                      57000000, 58000000 },
   { "tmu_ck: Stop Mux Block: RiseTime Test",                       58000000, 59000000 },
   { "tmu_ck: TMU Trigger Mux Block Test",                          59000000, 60000000 },

   // Digital path tests
   { "tmu_ck: Fxtmu Period Test",                                   60000000, 61000000 },
   { "tmu_ck: Fxtmu Frequency Test",                                61000000, 62000000 },
   { "tmu_ck: Fxtmu PW Refclk Test",                                62000000, 63000000 },
   { "tmu_ck: Fxtmu ID Test",                                       63000000, 64000000 },
   { "tmu_ck: Fxtmu PW Single-shot Test",                           64000000, 65000000 },
   { "tmu_ck: Fxtmu Delay Single-shot Test",                        65000000, 66000000 },
   { "tmu_ck: Fxtmu Multi-TMU Path Test",                           66000000, 67000000 },
   { "tmu_ck: Fxtmu Duty Cycle Test",                               67000000, 68000000 },

   // Bench tests
   { "tmu_ck: Scope TMBD_IN BLOCK: Trigger Mux Test",               70000000, 71000000 },
   { "tmu_ck: Scope TMBD_IN BLOCK: Sync Bus Test",                  71000000, 72000000 },
   { "tmu_ck: Scope TMBD_IN BLOCK: Start Mux Test",                 72000000, 73000000 },
   { "tmu_ck: Scope TMBD_IN BLOCK: Stop Mux Test",                  73000000, 74000000 },

   // Engineering tests
   { "tmu_ck: SyncBus Test",                                        80000000, 81000000 },
   { "tmu_ck: TmbdGlobalClk Test",                                  81000000, 82000000 },

// FXTMU/TMP checker

//////////////////////////////////////////////////////////////////////////
{ "", 0, 0 } // Array terminator
};

//------------------------------------------------------------------------------
tm_rslt tmuck_init::Execute( void )
{
   tm_rslt result = PASS;
   
   setDcvDlogPntrs(localRegistry);
   if (EnableLoadboardInit) {
      DcvLoadboardInterface::Initialize();
   }

   return result;
} // tmuck_init::Execute */

//------------------------------------------------------------------------------
void tmuck_init::MakeReady( EVt_MethodStages  )
{
} // tmuck_init::MakeReady */

//------------------------------------------------------------------------------
void tmuck_init::StartUp( void )
{
} // tmuck_init::StartUp */

//------------------------------------------------------------------------------
boolean tmuck_init::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // tmuck_init::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue tmuck_init::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // tmuck_init::RTParamCheck */

//------------------------------------------------------------------------------
void tmuck_init::Reset( void )
{
} // tmuck_init::Reset */

//------------------------------------------------------------------------------
void tmuck_init::Release( void )
{
} // tmuck_init::Release */

//------------------------------------------------------------------------------
void tmuck_init::Help( void )
{
} // tmuck_init::Help */

//------------------------------------------------------------------------------
void tmuck_init::ProgramLoad( void )
{
} // tmuck_init::ProgramLoad */

//------------------------------------------------------------------------------
void tmuck_init::ProgramUnLoad( void )
{
} // tmuck_init::ProgramUnLoad */

//------------------------------------------------------------------------------
void tmuck_init::ProcessStart( void )
{
} // tmuck_init::ProcessStart */

//------------------------------------------------------------------------------
void tmuck_init::ProcessEnd( void )
{
} // tmuck_init::ProcessEnd */

//------------------------------------------------------------------------------
void tmuck_init::ResetRecover( void )
{
} // tmuck_init::ResetRecover */

//------------------------------------------------------------------------------
const char* tmuck_init::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // tmuck_init::CompileDate */


