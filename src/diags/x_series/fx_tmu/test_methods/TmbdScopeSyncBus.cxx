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
// Module:  TmbdScopeSyncBus.cxx
//
// Purpose: TestMethod file for TMBDFX checker
//
// History:
//          051213 -mpb- Rev. 1.0  Created
//          060131 -mpb- Rev. 1.1  Changed datalogger to global object.
//
////////////////////////////////////////////////////////////////////////////////////

#include "TmbdScopeSyncBus.hxx"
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
#include "TmbdScopeSyncBus.mid"

#include "tmuDatalog.h"
#include "include/testScape_obj.hxx"
#include "ScopeControl.h"

#include "InitTester.h"            // For GetIDriverPointer()
#include "Chicklet.h"

const UCHAR TMUCK_DUTIO_CHICKLET_OVI_TO_CBITS = (UCHAR)0x76;//LED(0xFE) & K3_K4(0x77)
const UCHAR TMUCK_DUTIO_CHICKLET_DISCONNECT = (UCHAR)0xFF;
const double TMU_CBIT_DRIVE_FORCEV = 5.0;
const double TMU_CBIT_VOL_SETTLETIME = 0.02;

using namespace DCV;
using namespace XS_DIAGS;

static bool run_33MHz_Internal_FPGA_Clk = false;
static bool run_Sync_Bus_Clk = false;
static bool run_Trigger_Bus_Clk = false;
static bool run_33MHz_Sync_Trigger = false;

//------------------------------------------------------------------------------


static boolean TmbdScopeSyncBus_Test()
{
   boolean testStatus = TRUE;
   bool checkerStatus = TRUE;
   int GpibAdr = 25;
   int num = 0;
   int32 fmt128 = 0;
   int32 regWrite32;

   // For TMSTART, TMSTOP, and TMINSTRIG1 registers, this mask
   // Selects Test Mux Input and write-enables CSEL bits.
   int32 regMask32 = 0x3e0;

   const unsigned int tmbdSlot = 17;   // crate 0
   const int boardnum = 0;
   const unsigned int SsbaSlot = 1;
   float Actual_Freq = 0.0;
   //float Actual_Period = 0.0;
   float Actual_Pulse = 0.0;
   float Actual_RiseTime = 0.0;
   float Freq_standard = 50.0E+6;
   float Period_standard = 20.0e-9;
   float Pulse_standard = 10.0e-9;
   float RiseTime_standard = 1.20e-9;
   float FPGA_Frequency_standard = 33.30E+6;
   float FPGA_Period_standard = 30.0e-9;
   float FPGA_Pulse_standard = 15.0e-9;
   float FPGA_RiseTime_standard = 1.20e-9;
   float FPGA_Trig_Frequency_standard = 25.0E+6;
   float FPGA_Trig_Period_standard = 30.0e-9;
   float FPGA_Trig_Pulse_standard = 15.0e-9;
   float FPGA_Trig_RiseTime_standard = 1.20e-9;
   float FPGA_Frequency_50standard = 50.0E+6;
   float FPGA_Period_50standard = 30.0e-9;
   float FPGA_Pulse_50standard = 15.0e-9;
   float FPGA_RiseTime_50standard = 1.20e-9;
   float FPGA_33MHzTrig_Pulse_standard = 30.0e-9;

   const unsigned int SSBA_SYNCBUS_EN        = 0x040;
   const unsigned int  TMBD_SYNCBUS_EN       = 0X010;
   // These 2 registers select which PEC card drives the 8 sync clk lines.
   const unsigned int  TMBD_SYNCBUS_CLK_PEC_SEL  = 0X012;
   const unsigned int  TMBD_SYNCBUS_CLK_PEC_SEL2 = 0X013;
   // These 2 registers select which PEC card drives the 8 sync trig lines.
   const unsigned int  TMBD_SYNCBUS_TRIG_PEC_SEL  = 0X014;
   const unsigned int  TMBD_SYNCBUS_TRIG_PEC_SEL2 = 0X015;

   const unsigned int  TMBD_SYNCBUS_POLARITY = 0X016;
   const unsigned int  TMBD_SYNCBUS_DUT_SYNC = 0X017;
   const unsigned int  TMBD_SYNCBUS_TRIG_PULSE_MUX = 0X018;
   const unsigned int  TMBD_SYNCBUS_TRIG_ARM = 0X019;
   const unsigned int  TMBD_SYNCBUS_LINE_IF_RESET = 0X01A;

   // pec1 indexing from 0 to 3 and pec2 indexing from 4 to 7
   unsigned int clk_pec[8] = { 0x1, 0x10, 0x100, 0x1000, 0x1, 0x10, 0x100, 0x1000};
   unsigned int Cbit_Walk[8] = {0x1ff, 0x1fe, 0x1fd, 0x1fc, 0x1fb, 0x1fa, 0x1f9, 0x1f8};
   unsigned int ClkWalk_SyncBus_En [8] = {0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80};

   unsigned int PulseMux_Walk[8] = {0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80};
   unsigned int Cbit_TrigWalk[8] = {0x13F, 0x137, 0x12F, 0x127, 0x11F, 0x117, 0x10F, 0x107};
   
   // Select trigger from local quadrant PEC channels, and PEC 0.
   tr_write_int(TMINSTRIG1, ~fmt128, 0x220, 0); //Initial state for TMU Trigger
   EVc_Init_Osci(GpibAdr);
   EVc_Trigger_Channel (GpibAdr);

   UINT oviSlot = 2;
   StiVi *ovi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
   ovi->GateOff(oviSlot, TMUCK_OVI_CHAN);
   ovi->Disconnect(oviSlot, TMUCK_OVI_CHAN);

   ovi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
   ovi->GateOff(oviSlot, TMUCK_OVI_CHAN);
   ovi->Connect(oviSlot, TMUCK_OVI_CHAN, VI_REMOTE);
   EVt_delay(TMUCK_OVI_RELAY_DELAY,
       "OVI Relay delay", __FILE__,__LINE__);
 
   unsigned int cage = tmbdSlot/32;
   UINT ChickletSlot = 17;

   // Connect the OVI to the Chicklet Cbit resistors
   Chicklet Ilbtm(ChickletSlot);
   Ilbtm.WritePort(TMUCK_DUTIO_CHICKLET_OVI_TO_CBITS);

//   int32 fmt128 = cage * 128;
   tr_write_int(TMCBITS, ~fmt128, 0x1FF, 0);  // all Cbits ON

    ovi->SetVoltage(oviSlot, TMUCK_OVI_CHAN,
     TMU_CBIT_DRIVE_FORCEV,
     0.10,
    -0.10,
     VI_RANGE_1A, VI_RANGE_16V);
   // TMU_CBIT_DRIVE_IRANGE, VI_RANGE_16V);
   ovi->GateOn(oviSlot, TMUCK_OVI_CHAN);
   EVt_delay(TMU_CBIT_VOL_SETTLETIME,
     "Cbit Vol Settling time", __FILE__,__LINE__);
 
   //checking 33MHz internal Clock
    EVc_Ch4_Set_Up(GpibAdr);

    TS_Objs.writeRegister(SsbaSlot, SSBA_SYNCBUS_EN,  0x0000);  //Disable SSBA Driver
    TS_Objs.writeRegister(tmbdSlot, TMBD_SYNCBUS_LINE_IF_RESET,  0xff);  //Sync Bus Line Reset
    TS_Objs.writeRegister(tmbdSlot, TMBD_SYNCBUS_POLARITY,  0x0000);  //Sync Bus Line Reset

    if (run_33MHz_Internal_FPGA_Clk) {
    for (int clkcheck = 0; clkcheck < 8; clkcheck++ ) 
        {
        printf("\n 33MHz Internal FPGA Clk line %d \n", clkcheck);

            tr_write_int(TMCBITS, ~fmt128, Cbit_Walk[clkcheck], 0);   //CBIT control
            EVt_delay(0.02,
                      "TMU Cbit Setting time", __FILE__,__LINE__);
            TS_Objs.writeRegister(tmbdSlot, TMBD_SYNCBUS_EN, ClkWalk_SyncBus_En[clkcheck]);    //Drive enable sync bus lines
            if (clkcheck < 0x4) 
                TS_Objs.writeRegister(tmbdSlot, TMBD_SYNCBUS_CLK_PEC_SEL, clk_pec[clkcheck]);    //SyncBus Clk pin card select
            if (clkcheck > 0x3) 
                TS_Objs.writeRegister(tmbdSlot, TMBD_SYNCBUS_CLK_PEC_SEL2, clk_pec[clkcheck]);    //SyncBus Clk pin card select
            TS_Objs.writeRegister(tmbdSlot, TMBD_SYNCBUS_DUT_SYNC, ClkWalk_SyncBus_En[clkcheck]);    //Enable 33MHz clock 
         
            Actual_Freq = EVc_Ch4_Freq_Osc (GpibAdr);
            testStatus = EVc_DataLog_Freq (Actual_Freq,  FPGA_Frequency_standard);
            Actual_RiseTime = EVc_Ch4_RiseTime_Osc (GpibAdr);
            testStatus = EVc_DataLog_RiseTime (Actual_RiseTime, FPGA_RiseTime_standard);
            BreakInTest::create()->now ("Break After Test", "Break After Test");
#if 0
            BreakOnFail::create()->now ("Break After Test", "Break After Test");
#endif
            //    Actual_Period = EVc_Ch4_Period_Osc (GpibAdr);
            //     testStatus = EVc_DataLog_Period (Actual_Period, FPGA_Period_standard);
            //     Actual_Pulse = EVc_Ch4_PosWidth_Osc (GpibAdr);
            //      testStatus = EVc_DataLog_Pulse (Actual_Pulse, FPGA_Pulse_standard);
            checkerStatus &= testStatus;
        }

    TS_Objs.writeRegister(tmbdSlot, TMBD_SYNCBUS_LINE_IF_RESET,  0xFF);  //Sync Bus Line Reset
    tr_write_int(TMCBITS, ~fmt128, Cbit_Walk[0], 0);   // Reset CBIT control
            EVt_delay(0.02,
                      "TMU Cbit Setting time", __FILE__,__LINE__);                                       
    TS_Objs.writeRegister(tmbdSlot, TMBD_SYNCBUS_EN, 0x0);    //Reset Drive enable sync bus line  buffer
    }  // if (run_33MHz_Internal_FPGA_Clk)


     Actual_Freq = 0.0;
     //Actual_Period = 0.0;
     Actual_Pulse = 0.0;
     Actual_RiseTime = 0.0;

    if (run_Sync_Bus_Clk) {
    printf("\nChecking SYNC BUS Clock = 50MHz\n");

    for (int clkcheck = 0; clkcheck < 8; clkcheck++ ) 
        {
        printf("\n 50MHz Clk  TMU_STOP_PEC %d \n", clkcheck);

            tr_write_int(TMCBITS, ~fmt128, Cbit_Walk[clkcheck], 0);   //CBIT control
            EVt_delay(0.02,
                      "TMU Cbit Setting time", __FILE__,__LINE__);
            TS_Objs.writeRegister(tmbdSlot, TMBD_SYNCBUS_EN, ClkWalk_SyncBus_En[clkcheck]);    //Drive enable sync bus lines
            if (clkcheck < 0x4) 
                TS_Objs.writeRegister(tmbdSlot, TMBD_SYNCBUS_CLK_PEC_SEL, clk_pec[clkcheck]);    //SyncBus Clk pin card select
            if (clkcheck > 0x3) 
                TS_Objs.writeRegister(tmbdSlot, TMBD_SYNCBUS_CLK_PEC_SEL2, clk_pec[clkcheck]);    //SyncBus Clk pin card select
            TS_Objs.writeRegister(tmbdSlot, TMBD_SYNCBUS_DUT_SYNC, 0x0000);    //Enable 50MHz clock 
         
            Actual_Freq = EVc_Ch4_Freq_Osc (GpibAdr);
            testStatus = EVc_DataLog_Freq (Actual_Freq,  FPGA_Frequency_50standard);
            Actual_RiseTime = EVc_Ch4_RiseTime_Osc (GpibAdr);
            testStatus = EVc_DataLog_RiseTime (Actual_RiseTime, FPGA_RiseTime_50standard);
            BreakInTest::create()->now ("Break After Test", "Break After Test");
#if 0
            BreakOnFail::create()->now ("Break After Test", "Break After Test");
#endif
            //    Actual_Period = EVc_Ch4_Period_Osc (GpibAdr);
            //     testStatus = EVc_DataLog_Period (Actual_Period, FPGA_Period_standard);
            //     Actual_Pulse = EVc_Ch4_PosWidth_Osc (GpibAdr);
            //      testStatus = EVc_DataLog_Pulse (Actual_Pulse, FPGA_Pulse_standard);
            checkerStatus &= testStatus;
        }
    } //  if (run_Sync_Bus_Clk)


    TS_Objs.writeRegister(tmbdSlot, TMBD_SYNCBUS_LINE_IF_RESET,  0xFF);  //Sync Bus Line Reset
    tr_write_int(TMCBITS, ~fmt128, Cbit_Walk[0], 0);   // Reset CBIT control
            EVt_delay(0.02,
                      "TMU Cbit Setting time", __FILE__,__LINE__);                                       
    TS_Objs.writeRegister(tmbdSlot, TMBD_SYNCBUS_EN, 0x0);    //Reset Drive enable sync bus line  buffer

    
        Actual_Freq = 0.0;
        //Actual_Period = 0.0;
        Actual_Pulse = 0.0;
        Actual_RiseTime = 0.0;
        
    if (run_Trigger_Bus_Clk) {
        printf("\n TRIGGER BUS Clock = 25MHz\n");
        
        for (int clkcheck = 0; clkcheck < 8; clkcheck++ ) 
            {
            printf("\n 25MHz TMU_TRIG_PEC %d \n", clkcheck);
                EVc_Ch4_25MHzScale_Osc (GpibAdr);
                tr_write_int(TMCBITS, ~fmt128, Cbit_TrigWalk[clkcheck], 0);   //CBIT control
                EVt_delay(0.02,
                          "TMU Cbit Setting time", __FILE__,__LINE__);
                TS_Objs.writeRegister(tmbdSlot, TMBD_SYNCBUS_EN, ClkWalk_SyncBus_En[clkcheck]);    //Drive enable sync bus lines
                if (clkcheck < 0x4) 
                    TS_Objs.writeRegister(tmbdSlot, TMBD_SYNCBUS_TRIG_PEC_SEL, clk_pec[clkcheck]);    //SyncBus Clk pin card select
                if (clkcheck > 0x3) 
                    TS_Objs.writeRegister(tmbdSlot, TMBD_SYNCBUS_TRIG_PEC_SEL2, clk_pec[clkcheck]);    //SyncBus Clk pin card select
                TS_Objs.writeRegister(tmbdSlot, TMBD_SYNCBUS_DUT_SYNC, 0x0000);    //Enable 25MHz clock 

                Actual_Freq = EVc_Ch4_Freq_Osc (GpibAdr);
                testStatus = EVc_DataLog_Freq (Actual_Freq,  FPGA_Trig_Frequency_standard);
                Actual_RiseTime = EVc_Ch4_RiseTime_Osc (GpibAdr);
                testStatus = EVc_DataLog_RiseTime (Actual_RiseTime, FPGA_Trig_RiseTime_standard);
                BreakInTest::create()->now ("Break After Test", "Break After Test");
#if 0
                BreakOnFail::create()->now ("Break After Test", "Break After Test");
#endif
                checkerStatus &= testStatus;
                //    Actual_Period = EVc_Ch4_Period_Osc (GpibAdr);
                //     testStatus = EVc_DataLog_Period (Actual_Period, FPGA_Period_standard);
                //     Actual_Pulse = EVc_Ch4_PosWidth_Osc (GpibAdr);
                //      testStatus = EVc_DataLog_Pulse (Actual_Pulse, FPGA_Pulse_standard);
            }
    }   // if (run_Trigger_Bus_Clk)

    TS_Objs.writeRegister(tmbdSlot, TMBD_SYNCBUS_LINE_IF_RESET,  0xFF);  //Sync Bus Line Reset
    tr_write_int(TMCBITS, ~fmt128, Cbit_Walk[0], 0);   // Reset CBIT control
            EVt_delay(0.02,
                      "TMU Cbit Setting time", __FILE__,__LINE__);                                       
    TS_Objs.writeRegister(tmbdSlot, TMBD_SYNCBUS_EN, 0x0);    //Reset Drive enable sync bus line  buffer


     Actual_Freq = 0.0;
     //Actual_Period = 0.0;
     Actual_Pulse = 0.0;
     Actual_RiseTime = 0.0;
        
    if (run_33MHz_Sync_Trigger) {
        printf("\n Internal 33MHz SynchTrigger\n");
        
        for (int clkcheck = 0; clkcheck < 8; clkcheck++ ) 
            {
            printf("\n 33MHzSynchTrigger TMU_TRIG_PEC %d \n", clkcheck);
                EVc_Ch4_25MHzScale_Osc (GpibAdr);
                tr_write_int(TMCBITS, ~fmt128, Cbit_TrigWalk[clkcheck], 0);   //CBIT control
                EVt_delay(0.02,
                          "TMU Cbit Setting time", __FILE__,__LINE__);
                TS_Objs.writeRegister(tmbdSlot, TMBD_SYNCBUS_EN, ClkWalk_SyncBus_En[clkcheck]);    //Drive enable sync bus lines
                if (clkcheck < 0x4) 
                    TS_Objs.writeRegister(tmbdSlot, TMBD_SYNCBUS_TRIG_PEC_SEL, clk_pec[clkcheck]);    //SyncBus Clk pin card select
                if (clkcheck > 0x3) 
                    TS_Objs.writeRegister(tmbdSlot, TMBD_SYNCBUS_TRIG_PEC_SEL2, clk_pec[clkcheck]);    //SyncBus Clk pin card select
                TS_Objs.writeRegister(tmbdSlot, TMBD_SYNCBUS_DUT_SYNC, PulseMux_Walk[clkcheck]);    //Enable 25MHz clock 
                TS_Objs.writeRegister(tmbdSlot, TMBD_SYNCBUS_TRIG_PULSE_MUX, 0x000);    
             //   TS_Objs.writeRegister(tmbdSlot, TMBD_SYNCBUS_TRIG_ARM, PulseMux_Walk[clkcheck]);
                   EVt_delay(0.1,
                          "TMU Cbit Setting time", __FILE__,__LINE__);
                Actual_Pulse = EVc_Ch4_PosWidth_Osc (GpibAdr);
                testStatus = EVc_DataLog_Pulse (Actual_Pulse, FPGA_33MHzTrig_Pulse_standard);
                BreakInTest::create()->now ("Break After Test", "Break After Test");
#if 0
                BreakOnFail::create()->now ("Break After Test", "Break After Test");
#endif
                checkerStatus &= testStatus;
            }
    }   // if (run_33MHz_Sync_Trigger)

    TS_Objs.writeRegister(tmbdSlot, TMBD_SYNCBUS_LINE_IF_RESET,  0xFF);  //Sync Bus Line Reset
    tr_write_int(TMCBITS, ~fmt128, Cbit_Walk[0], 0);   // Reset CBIT control
            EVt_delay(0.02,
                      "TMU Cbit Setting time", __FILE__,__LINE__);                                       
    TS_Objs.writeRegister(tmbdSlot, TMBD_SYNCBUS_EN, 0x0);    //Reset Drive enable sync bus line  buffer


    
//-------------------------------------------------------------------
   // Disconnect everything, and turn off the LED
   //-------------------------------------------------------------------
 
   // Disconnect OVI from LB
   ovi->GateOff(oviSlot, TMUCK_OVI_CHAN);
   ovi->Disconnect(oviSlot, TMUCK_OVI_CHAN);
   EVt_delay(TMUCK_OVI_RELAY_DELAY,
     "OVI Relay delay", __FILE__,__LINE__);
 
   // Disconnect the chicklet FETs and buffers and turn off the LED
   Ilbtm.WritePort(TMUCK_DUTIO_CHICKLET_DISCONNECT);
 
   return(checkerStatus);

} // end TmbdScopeSyncBus_Test()


//------------------------------------------------------------------------------
tm_rslt TmbdScopeSyncBus::Execute( void )
{
  DiagCriteriaFlt Logger;
  Logger.displayTestTitle("tmu_ck: Scope TMBD_IN BLOCK: Sync Bus Test");
  validateTmuSlot(Test_pins);
  Logger.set(FloatFormat);

  // copy Method class variables to local variables.
  run_33MHz_Internal_FPGA_Clk = false;
  run_Sync_Bus_Clk = false;
  run_Trigger_Bus_Clk = false;
  run_33MHz_Sync_Trigger = false;
  if (Subtest_33MHz_Internal_FPGA_Clk) {
     run_33MHz_Internal_FPGA_Clk = true;
  }
  if (Subtest_Sync_Bus_Clk) {
     run_Sync_Bus_Clk = true;
  }
  if (Subtest_Trigger_Bus_Clk) {
     run_Trigger_Bus_Clk = true;
  }
  if (Subtest_33MHz_Sync_Trigger) {
     run_33MHz_Sync_Trigger = true;
  }

  if (Tmbd_ScopeSyncBus_Test)
  {
    TmbdScopeSyncBus_Test();
  }

#if 0
  Logger.displayTestSummary();
#endif
  return Logger.getTestResult();

} // TmbdScopeSyncBus::Execute */

//------------------------------------------------------------------------------
void TmbdScopeSyncBus::MakeReady( EVt_MethodStages  )
{
} // TmbdScopeSyncBus::MakeReady */

//------------------------------------------------------------------------------
void TmbdScopeSyncBus::StartUp( void )
{
} // TmbdScopeSyncBus::StartUp */

//------------------------------------------------------------------------------
boolean TmbdScopeSyncBus::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // TmbdScopeSyncBus::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue TmbdScopeSyncBus::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // TmbdScopeSyncBus::RTParamCheck */

//------------------------------------------------------------------------------
void TmbdScopeSyncBus::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // TmbdScopeSyncBus::Reset */

//------------------------------------------------------------------------------
void TmbdScopeSyncBus::Release( void )
{
} // TmbdScopeSyncBus::Release */

//------------------------------------------------------------------------------
void TmbdScopeSyncBus::Help( void )
{
} // TmbdScopeSyncBus::Help */

//------------------------------------------------------------------------------
void TmbdScopeSyncBus::ProgramLoad( void )
{
} // TmbdScopeSyncBus::ProgramLoad */

//------------------------------------------------------------------------------
void TmbdScopeSyncBus::ProgramUnLoad( void )
{
} // TmbdScopeSyncBus::ProgramUnLoad */

//------------------------------------------------------------------------------
void TmbdScopeSyncBus::ProcessStart( void )
{
} // TmbdScopeSyncBus::ProcessStart */

//------------------------------------------------------------------------------
void TmbdScopeSyncBus::ProcessEnd( void )
{
} // TmbdScopeSyncBus::ProcessEnd */

//------------------------------------------------------------------------------
void TmbdScopeSyncBus::ResetRecover( void )
{
} // TmbdScopeSyncBus::ResetRecover */

//------------------------------------------------------------------------------
const char* TmbdScopeSyncBus::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // TmbdScopeSyncBus::CompileDate */


