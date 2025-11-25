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
// Module:  Fxtmu_pw_sshot.cxx
//
// Purpose: TestMethod file for TMBDFX checker
//
// History:
//
////////////////////////////////////////////////////////////////////////////////////

#include "Fxtmu_pw_sshot.hxx"
#include "Fxtmu_pw_sshot.mid"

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


static boolean pwtest(const EV_Pgid& TestPins,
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
   triggerMode         trig_mode;
   MSD_TMU_EDGE        measure_edge;
   DiagNormalRun       ExecPatt(PreExecMicroFlow, PostExecMicroFlow);
   double              expect;
   const unsigned int  NUM_SUBTESTS = 2;
   const unsigned int  NUM_PERIODS  = 25;
   const char                *subtest_names[NUM_SUBTESTS] = {
                        "Positive Pulse", "Negative Pulse" };
   evC_board_types_t   *BoardChanMap = &(ev_ts->UserConfig.FX_BoardChan_Map[0]);   // SPR 118057

   DiagCriteriaFlt Logger;
   Logger.setDisplayType(SlotChanDisplay);
   Logger.setTestIDIncrement(0);
   Logger.setErrorPresent();
   Logger.set(EngNotFormat);          // log actuals in engr notation
   Logger.setUnit("S");               // seconds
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
// tmu_pw_sshot  test.
///////////////////////////////////////////////////////////////////////////////

   msd_status = EVm_InitTMU();
   if (msd_status != MSD_OK) {
       printf("EVm_InitTMU returned %d\n", msd_status);
       testStatus = FALSE;
   }

   levels(TestPins, vil, vih, vol, voh, iol, iolrange, ioh, iohrange, vref, 
          tcl, tch, minor, __FILE__, __LINE__ );

   const unsigned int NUM_VECTORS = 19;    // From the .pat file
   const char *sequence_table_names[NUM_SUBTESTS] = {
         "tmu_pw_sshot_pos", "tmu_pw_sshot_neg"
         };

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

   for (unsigned int subtest = 0; subtest < NUM_SUBTESTS; subtest++) {

      switch (subtest) {
      case 0:
         trig_mode = trigMode_onPinFalling;
         break;
      case 1:
      default:
         trig_mode = trigMode_onPinRising;
         break;
      };

      // The pattern files are located in /vobs/diags_FX_I/patterns/Tmp, or
      // $CUSTOMER_DIR/test_programs/diags/Patterns/FX1.
      loadFile(PatFile, TmgFile, sequence_table_names[subtest],
            pinInfo, TRUE);

      for (unsigned int trigger_index = 0; trigger_index < 4; trigger_index++) {

#if 1
         // Skip pattern trigger until we figure out the problem.
         if (trigger_index == 2) {
            continue;
         }
#endif

         // Set all digital pins to static low and then enable one at a time:
         set_driver_static_state(TestPins,
            driveEnableState_on, driveDataState_low);

         pinLoop.Start();
         for (pin = pinLoop.Next(); !pinLoop.Done(); pin = pinLoop.Next())
         {
            const double pattern_period = 100.0e-9;  // defined in the .tmg file
            char tst_name[256];

            i_diagpin = pin.GetTCNum();
            if (subtest == 0) {
               expect = pattern_period * ((i_diagpin % 16) + 1);
               measure_edge = MSD_TMU_RISING_EDGE;
               strcpy(tst_name, "PW Sshot Pos");
            }
            else {
               // for the 2nd test, the pulse width decreases from 1st channel
               // to last.
               expect = pattern_period * ((16 - (i_diagpin % 16)));
               measure_edge = MSD_TMU_FALLING_EDGE;
               strcpy(tst_name, "PW Sshot Neg");
            }
            // SPR 120475:  datalog the "normalized" measurement, and use
            // constant limits for all measurements with the same test ID, so
            // Cpk analysis can be done on the data.
            double datalog_target = 0.0;
            double hilimit = datalog_target + 10.0e-9;
            double lolimit = datalog_target - 10.0e-9;

            set_trigger(pin, trig_mode, trigger_index, tp_channel);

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
            
            // TODO:
            // set digital pattern jsri register to label "pw_ss_pos"      
            msd_status = EVm_SetTMUPulseWidthMeasure(pin,
                  measure_edge, 1  /* samples */,
                  MSD_TMU_CMPHI_INPUT, MSD_TMU_CMPHI_INPUT );

            if (msd_status != MSD_OK) {
                printf("EVm_SetTMUPulseWidthMeasure returned %d\n", msd_status);
                testStatus = FALSE;
            }


#if 0
            ExecPatt.start(0x3000);
            //ExecPatt.start(5);
            //ExecPatt.startContinuous();
            EVt_delay(1.0e-3, NULL, __FILE__, __LINE__);
#endif

            msd_status = EVm_TMUStart();
            if (msd_status != MSD_OK) {
                printf("EVm_TMUStart returned %d\n", msd_status);
                testStatus = FALSE;
            }

            // For TMU trigger on digital pattern, the pattern must be running
            // before starting the TMU.
#if 0
            check_driver_pin_state(pin);
            check_driver_pin_state(TCH(tp_channel));
#endif

#if 1
            ExecPatt.start(0x3000);
            //ExecPatt.startContinuous();
#endif

            // EVm_TMUWait takes arg in seconds
            msd_status = EVm_TMUWait(expect*NUM_VECTORS*2);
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

            double result = TR_NO_FLOAT;
            MSD_STATUS timeout_status;

            get_result(pin, trigger_index, subtest, expect,
                  result, timeout_status, Logger) ;

            // SPR 120475:  datalog the "normalized" measurement, and use
            // constant limits for all measurements with the same test ID, so
            // Cpk analysis can be done on the data.
            result = result - expect;

            // Don't include slot or channel number in the test ID; the
            // datalogger will do that automatically, if required.
            unsigned int test_number;
            test_number = base_test_id + (10000 * trigger_index) +
                  100000 * subtest;

            status = static_cast<boolean>(report_result(
                  test_number, tst_name, pin, result, hilimit, lolimit,
                  datalog_target, trigger_index, timeout_status, Logger, "S"));
            if (status == false) {
               testStatus = FALSE;
            }
            
            // abort pattern execution
            ExecPatt.stopPatternContinuous();
            //wait for pattern stop timeout 100ms status into timeout_status
           
            if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

         }  // for pinLoop
         EVt_delay(1.0e-3, NULL, __FILE__, __LINE__);
      }  // for trigger_index 
   }  // for subtest

   disconnect_pins(TestPins, DCL, 0.002 /*delay*/, __FILE__, __LINE__,
         FALSE /* param check*/);


    return(testStatus);

}


//------------------------------------------------------------------------------
tm_rslt Fxtmu_pw_sshot::Execute( void )
{
  DiagCriteriaFlt Logger;
  Logger.dlog_printf("\n");
  // Title string should match the string in diagRegistry.hxx exactly.
  Logger.displayTestTitle("tmu_ck: Fxtmu PW Single-shot Test");
  if (Fxtmu_pw_sshot_test)
  {
    pwtest(TestPins, base_test_id, PatternFile, TimingFile,
          SequenceTableName, PreExecMicroFlow, PostExecMicroFlow);
  }

  Logger.displayTestSummary();
  return Logger.getTestResult();

} // Fxtmu_pw_sshot::Execute */

//------------------------------------------------------------------------------
void Fxtmu_pw_sshot::MakeReady( EVt_MethodStages  )
{
} // Fxtmu_pw_sshot::MakeReady */

//------------------------------------------------------------------------------
void Fxtmu_pw_sshot::StartUp( void )
{
} // Fxtmu_pw_sshot::StartUp */

//------------------------------------------------------------------------------
boolean Fxtmu_pw_sshot::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // Fxtmu_pw_sshot::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue Fxtmu_pw_sshot::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // Fxtmu_pw_sshot::RTParamCheck */

//------------------------------------------------------------------------------
void Fxtmu_pw_sshot::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // Fxtmu_pw_sshot::Reset */

//------------------------------------------------------------------------------
void Fxtmu_pw_sshot::Release( void )
{
} // Fxtmu_pw_sshot::Release */

//------------------------------------------------------------------------------
void Fxtmu_pw_sshot::Help( void )
{
} // Fxtmu_pw_sshot::Help */

//------------------------------------------------------------------------------
void Fxtmu_pw_sshot::ProgramLoad( void )
{
} // Fxtmu_pw_sshot::ProgramLoad */

//------------------------------------------------------------------------------
void Fxtmu_pw_sshot::ProgramUnLoad( void )
{
} // Fxtmu_pw_sshot::ProgramUnLoad */

//------------------------------------------------------------------------------
void Fxtmu_pw_sshot::ProcessStart( void )
{
} // Fxtmu_pw_sshot::ProcessStart */

//------------------------------------------------------------------------------
void Fxtmu_pw_sshot::ProcessEnd( void )
{
} // Fxtmu_pw_sshot::ProcessEnd */

//------------------------------------------------------------------------------
void Fxtmu_pw_sshot::ResetRecover( void )
{
} // Fxtmu_pw_sshot::ResetRecover */

//------------------------------------------------------------------------------
const char* Fxtmu_pw_sshot::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // Fxtmu_pw_sshot::CompileDate */

