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
// Module:  Fxtmu_duty.cxx
//
// Purpose: TestMethod file for TMBDFX checker
//
// History:
//
////////////////////////////////////////////////////////////////////////////////////

#include "Fxtmu_duty.hxx"
#include "Fxtmu_duty.mid"

#include "FX1_reg_diagnostic.h"
#include "RunTimeData.hxx"
#include "EVm_TMU.h"
#include "evIterator.hxx"
#include "IDrivers.h"
#include "diagCriteria.hxx"
#include "include/etic/EVe_Levels.hxx"
#include "include/etic/EVe_PinMode.hxx"
#include "include/etic/EVe_Connect.hxx"
#include "Fxtmu_util.h"
#include "include/VX6/diagRunPattern.hxx"
#include "include/VX6/diagFindFile.hxx"

using namespace DCV;

//---------------------------------------------------------------------


static boolean Fxtmu_dutyTest(const EV_Pgid& TestPins,
   const int  base_test_id, EV_String PatternFile, EV_String TimingFile,
   EV_String SequenceTableName, BaseSymbol* PreExecMicroFlow, BaseSymbol*
   PostExecMicroFlow)
{
   bool     status;
   boolean  testStatus = TRUE;
   int32 errval, *errptr = &errval;
   int j;
   int index;
   char dlogStr[128];
   EV_Pgid         pin;
   unsigned int    tp_channel;
   unsigned int    i_diagpin;
   evPinIterator   pinLoop(TestPins);
   MSD_STATUS      msd_status = MSD_OK;
   // TODO:  Eventually, we should specify the trigger mode in test tool.
   const triggerMode trig_mode = trigMode_all;
   DiagNormalRun       ExecPatt(PreExecMicroFlow, PostExecMicroFlow);
   const unsigned int  NUM_PERIODS = 100;
   evC_board_types_t   *BoardChanMap = &(ev_ts->UserConfig.FX_BoardChan_Map[0]);   // SPR 118057

   DiagCriteriaFlt Logger;
   Logger.setDisplayType(SlotChanDisplay);
   Logger.setTestIDIncrement(0);
   Logger.setErrorPresent();
   Logger.set(EngNotFormat);          // log actuals in engr notation
   Logger.setUnit('%');               // seconds
   Logger.setAttributeColumnWidth(0);
   Logger.dlog_printf("\n");


///////////////////////////////////////////////////////////////////////////////
// Stuff from the Cadence on_init
///////////////////////////////////////////////////////////////////////////////

    msd_status = EVm_SetTMUNominalCalFactors();
    if (msd_status != MSD_OK) {
       printf("EVm_SetTMUNominalCalFactors returned %d\n", msd_status);
       testStatus = FALSE;
    }
    msd_status = EVm_InitTMU();
    if (msd_status != MSD_OK) {
       printf("EVm_InitTMU returned %d\n", msd_status);
       testStatus = FALSE;
    }
 
    NewString     PatFile;
    NewString     TmgFile;
    NewString     SeqTbleName;
    DiagPinInfo   pinInfo(0 /*Head*/, (evc_Pgid) TestPins);
    // Remove the single-quotes that were inserted by TestTool.
    removeQuotes(PatternFile, PatFile);
    removeQuotes(TimingFile, TmgFile);
    removeQuotes(SequenceTableName, SeqTbleName);

    // Disconnect DUT relays to prevent reflections and interference from load
    // board(s) on the tester.  SPR 118057
    disconnect_pins(TestPins, DCL, 0.002 /*delay*/, __FILE__, __LINE__,
         FALSE /* param check*/);
    pin_mode(TestPins, EV_DRIVER_DRON, EV_STROBE_MASK, LOAD_OFF_PIN,
         __FILE__, __LINE__, FALSE /* param check*/);

   double vil = 0.0;
   double vih = 5.0;
   double vol = 2.5;
   double voh = 2.5;
   double iol = 0.0;
   double iolrange = 0.0;
   double ioh = 0.0;
   double iohrange = 0.0;
   double vref = 0.0;
   double tcl = ev_ts->DynamicConfig.LimPETCL_Lo;
   double tch = ev_ts->DynamicConfig.LimPETCH_Hi;
   ev_MinorId minor = ev_MinorId::NIL;

   levels(TestPins, vil, vih, vol, voh, iol, iolrange, ioh, iohrange, vref, 
          tcl, tch, minor, __FILE__, __LINE__ );

   if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

///////////////////////////////////////////////////////////////////////////////
// Pattern loading, levels, and other board-wide setups, from the Cadence
// test.
///////////////////////////////////////////////////////////////////////////////

   msd_status = EVm_InitTMU();
   if (msd_status != MSD_OK) {
       printf("EVm_InitTMU returned %d\n", msd_status);
       testStatus = FALSE;
   }
   levels(TestPins, vil, vih, vol, voh, iol, iolrange, ioh, iohrange, vref, 
          tcl, tch, minor, __FILE__, __LINE__ );

   // Use the same digital patterns as the period test.
   const double periods[]     = {300.0E-9, 1200.0E-9};
   const double expect        = 33.3;   // expected duty cycle measurement
   const char *sequence_table_names[] = {"tmu_duty_seq1", "tmu_duty_seq2"};

   if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

   // Input select should always say "PIN".  BACKPLANE not
   // implemented at this time.
   msd_status = EVm_SelectTMUInput(MSD_TMU_PIN_INPUT);
   if (msd_status != MSD_OK) {
       printf("EVm_SelectTMUInput returned %d\n", msd_status);
       testStatus = FALSE;
   }

///////////////////////////////////////////////////////////////////////////////
// Per-channel looping, measurement, and datalogging
///////////////////////////////////////////////////////////////////////////////

   for (unsigned int period_index = 0; period_index < 2; period_index++) {
	  // Expected duty cycle is 33%, allow +/- 2 tolerance.
      double hilimit = expect + 4.0;
      double lolimit = expect - 4.0;

       // The pattern files are located in /vobs/diags_FX_I/patterns/Tmp, or
       // $CUSTOMER_DIR/test_programs/diags/Patterns/FX1.
       loadFile(PatFile, TmgFile, sequence_table_names[period_index],
             pinInfo, TRUE);

      for (unsigned int trigger_index = 0;  trigger_index < 4; trigger_index++) {
#if 1
   if (trigger_index == 2) {
      // skip trigger on pattern until we get it working.
      continue;
   }
#endif

         // Set all digital pins to static low and then enable one at a time:
         set_driver_static_state(TestPins,
            driveEnableState_on, driveDataState_low);

         pinLoop.Start();
         for (pin = pinLoop.Next(); !pinLoop.Done(); pin = pinLoop.Next())
         {
            i_diagpin = pin.GetTCNum();

            // Enable the digital pin under test: set pin state to driver
            // preset low.
            set_driver_static_state(pin,
               driveEnableState_on, driveDataState_normal);
            set_driver_enable_preset_state(pin, driveEnableState_on);
            set_driver_data_preset_state(pin, driveDataState_low);
            
            // SPR 118057:  Close Attenuator Bypass relay on PEC-HV
            // channels, to complete the driver-to-comparator path.
            // Also set the "diag" bit to allow individudal relay control.
            if ((BoardChanMap[i_diagpin] == EVb_PECFXHV)) {
               tr_write_int(PERLY, ~i_diagpin, 0x3000BBA2, 0);
            }

			msd_status = EVm_SetTMUClkDiv(1);
            if (msd_status != MSD_OK) {
                printf("EVm_SetTMUClkDiv returned %d\n", msd_status);
                testStatus = FALSE;
            }
			EVt_delay(0.005, "", __FILE__, __LINE__);

            set_trigger(pin, trig_mode, trigger_index, tp_channel);

#if 0
            if ((trigger_index == 1) || (trig_mode == trigMode_onPinFalling)) {
               // I don't know why, but it seems that you can't measure period
               // on rising-to-rising edge when you're triggering on a falling
               // edge, even though this test runs a continuous pattern burst.
               // So, we make an exception, and measure on falling edge for
               // trigger mode == Falling.
               msd_status = EVm_SetTMUPeriodMeasure(pin,
                     MSD_TMU_FALLING_EDGE, NUM_PERIODS);
            }
            else
#endif
            {
               // periods = # pulses expected, not the # of digital pattern
			   // cycles.
               msd_status = EVm_SetTMUDutyCycleMeasure(pin,
                     MSD_TMU_RISING_EDGE, NUM_PERIODS);
            }
            if (msd_status != MSD_OK) {
                printf("EVm_SetTMUDutyCycleMeasure returned %d\n", msd_status);
                testStatus = FALSE;
            }


            msd_status = EVm_TMUStart();
            if (msd_status != MSD_OK) {
                printf("EVm_TMUStart returned %d\n", msd_status);
                testStatus = FALSE;
            }

#if 1
            // For TMU trigger on digital pattern, the pattern must be running
            // before starting the TMU.
            //check_driver_pin_state(pin);
            //check_driver_pin_state(TCH(tp_channel));

            ExecPatt.start(0x3000);
#endif
			//EVt_delay(10.0e-3, NULL, __FILE__, __LINE__);

            msd_status = EVm_TMUWait(periods[period_index]*NUM_PERIODS*2);    // units = seconds
            if (msd_status != MSD_OK) {
                printf("EVm_TMUWait returned %d\n", msd_status);
                testStatus = FALSE;
            }
    
            // Disable the digital pin and the trigger pin:
            set_driver_enable_preset_state(pin, driveEnableState_off);
            set_driver_data_preset_state(pin, driveDataState_low);
            set_driver_enable_preset_state(TCH(tp_channel), driveEnableState_off);
            set_driver_data_preset_state(TCH(tp_channel), driveDataState_low);

            // Open all relays (for PEC-HV only).   SPR 118057.
            if ((BoardChanMap[i_diagpin] == EVb_PECFXHV)) {
               tr_write_int(PERLY, ~i_diagpin, 0x2000AAA2, 0);
            }
            if (TCH(tp_channel) != EV_Pgid::NIL) {
               if ((BoardChanMap[tp_channel] == EVb_PECFXHV)) {
                  tr_write_int(PERLY, ~tp_channel, 0x2000AAA2, 0);
               }
            }

            char tst_name[256];
			snprintf(tst_name, sizeof(tst_name),
				"DutyCycle Per = %g", periods[period_index]);
            double result = TR_NO_FLOAT;
            MSD_STATUS timeout_status;

            get_result(pin, trigger_index, period_index, expect,
                  result, timeout_status, Logger) ;

            // TODO:  use test ID numbers from diagRegistry.hxx.
            // Don't include slot or channel number in the test ID; the
            // datalogger will do that automatically, if required.
            unsigned int test_number;
            test_number = base_test_id + (10000 * trigger_index) +
                  100000 * period_index;
            status = static_cast<boolean>(report_result(
                  test_number, tst_name, pin, result, hilimit, lolimit,
                  expect, trigger_index, timeout_status,
                  Logger, "%"));
            if (status == false) {
               testStatus = FALSE;
            }
            
            // abort pattern execution
            ExecPatt.stopPatternContinuous();
           
            if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

         }  // for pinLoop
         EVt_delay(1.0e-3, NULL, __FILE__, __LINE__);
      }  // for trigger_index 
   }  // for period_index

   disconnect_pins(TestPins, DCL, 0.002 /*delay*/, __FILE__, __LINE__,
         FALSE /* param check*/);


    return(testStatus);

} // end Fxtmu_duty_RegisterTest



//------------------------------------------------------------------------------
tm_rslt Fxtmu_duty::Execute( void )
{
  DiagCriteriaFlt Logger;
  Logger.dlog_printf("\n");
  // Title string should match the string in diagRegistry.hxx exactly.
  Logger.displayTestTitle("tmu_ck: Fxtmu Duty Cycle Test");
  if (Fxtmu_duty_test)
  {
    Fxtmu_dutyTest(TestPins, base_test_id, PatternFile, TimingFile,
    SequenceTableName, PreExecMicroFlow, PostExecMicroFlow);
  }

  Logger.displayTestSummary();
  return Logger.getTestResult();

} // Fxtmu_duty::Execute */

//------------------------------------------------------------------------------
void Fxtmu_duty::MakeReady( EVt_MethodStages  )
{
} // Fxtmu_duty::MakeReady */

//------------------------------------------------------------------------------
void Fxtmu_duty::StartUp( void )
{
} // Fxtmu_duty::StartUp */

//------------------------------------------------------------------------------
boolean Fxtmu_duty::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // Fxtmu_duty::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue Fxtmu_duty::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // Fxtmu_duty::RTParamCheck */

//------------------------------------------------------------------------------
void Fxtmu_duty::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // Fxtmu_duty::Reset */

//------------------------------------------------------------------------------
void Fxtmu_duty::Release( void )
{
} // Fxtmu_duty::Release */

//------------------------------------------------------------------------------
void Fxtmu_duty::Help( void )
{
} // Fxtmu_duty::Help */

//------------------------------------------------------------------------------
void Fxtmu_duty::ProgramLoad( void )
{
} // Fxtmu_duty::ProgramLoad */

//------------------------------------------------------------------------------
void Fxtmu_duty::ProgramUnLoad( void )
{
} // Fxtmu_duty::ProgramUnLoad */

//------------------------------------------------------------------------------
void Fxtmu_duty::ProcessStart( void )
{
} // Fxtmu_duty::ProcessStart */

//------------------------------------------------------------------------------
void Fxtmu_duty::ProcessEnd( void )
{
} // Fxtmu_duty::ProcessEnd */

//------------------------------------------------------------------------------
void Fxtmu_duty::ResetRecover( void )
{
} // Fxtmu_duty::ResetRecover */

//------------------------------------------------------------------------------
const char* Fxtmu_duty::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // Fxtmu_duty::CompileDate */

