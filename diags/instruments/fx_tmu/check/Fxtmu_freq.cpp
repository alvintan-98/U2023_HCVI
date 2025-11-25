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
// Module:  Fxtmu_freq.cxx
//
// Purpose: TestMethod file for TMBDFX checker
//
// History:
//
////////////////////////////////////////////////////////////////////////////////////

#include "Fxtmu_freq.hxx"
#include "Fxtmu_freq.mid"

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
#include <time.h>
#include "include/VX6/diagRunPattern.hxx"
#include "include/VX6/diagFindFile.hxx"

using namespace DCV;

//---------------------------------------------------------------------


static boolean Fxtmu_freqTest(const EV_Pgid& TestPins,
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
   evPinIterator   pinLoop(TestPins);
   MSD_STATUS      msd_status = MSD_OK;
   // TODO:  Eventually, we should specify the trigger mode in test tool.
   const triggerMode trig_mode = trigMode_all;
   DiagNormalRun       ExecPatt(PreExecMicroFlow, PostExecMicroFlow);
   const unsigned int  NUM_PERIODS = 10;
   evC_board_types_t   *BoardChanMap = &(ev_ts->UserConfig.FX_BoardChan_Map[0]);   // SPR 118057

   DiagCriteriaFlt Logger;
   Logger.setDisplayType(SlotChanDisplay);
   Logger.setTestIDIncrement(0);
   Logger.setErrorPresent();
   Logger.set(EngNotFormat);          // log actuals in engr notation
   Logger.setUnit("Hz");              // seconds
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

    connect_pins(TestPins, DCL, 0 /*delay*/, __FILE__, __LINE__,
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
// tmu_frequency_test.
///////////////////////////////////////////////////////////////////////////////

   msd_status = EVm_InitTMU();
   if (msd_status != MSD_OK) {
       printf("EVm_InitTMU returned %d\n", msd_status);
       testStatus = FALSE;
   }

   // SPR 118057:  Open DCL relays on all channels to avoid reflections and
   // interference with possible load boards.  However, for PEC-HV cards,
   // close the attenuator bypass relay, to complete the driver-to-comparator
   // path.  Defer closing of the Att Byp relay until we are inside the pin
   // iterator loop.
   disconnect_pins(TestPins, DCL, 0.002 /*delay*/, __FILE__, __LINE__,
         FALSE /* param check*/);

   levels(TestPins, vil, vih, vol, voh, iol, iolrange, ioh, iohrange, vref, 
          tcl, tch, minor, __FILE__, __LINE__ );

   // FPGA does not support > 22 MHz?
   const unsigned int NUM_FREQS = 7;
   const char *frequency_label[NUM_FREQS] = {
         "rep_50MHz_st", "rep_40MHz_st", "rep_1MHz_st",
         "rep_10MHz_st", "rep_10kHz_st", "rep_20MHz_st", "rep_1kHz_st" };
   const double expect[NUM_FREQS] = {
         50.0E+6, 40.0E+6, 1.0E+6, 10.0E+6, 10.0E+3, 20.0E+6, 1.0E+3 };
   const char *sequence_table_names[NUM_FREQS] = {
         "tmu_freq_seq50MHz", "tmu_freq_seq40MHz", "tmu_freq_seq1MHz",
         "tmu_freq_seq10MHz", "tmu_freq_seq10kHz", "tmu_freq_seq20MHz",
		 "tmu_freq_seq1kHz"  };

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

   // Use the pre-scaler (clk divider) to test higher frequency patterns, if
   // the pre-scaler feature is available (TMBD-I does not have it).
   unsigned int start_index;
   if (BoardHwAvailable(dcv_FXTMP)) {
	   start_index = 0;
   }
   else {
	   // Frequencies above 20 MHz don't work reliably on the TMU rider card,
	   // because of bandwidth limitations.
	   start_index = 2;
   }

   for (unsigned int freq_index = start_index; freq_index < NUM_FREQS; freq_index++) {
      double hilimit = expect[freq_index] + 200000;
      double lolimit = expect[freq_index] - 200000;
      Logger.setScale(DLOG_SCALE_MEGA);

      if (freq_index == 3) {
         continue;   // skip superfluous freq
      }
      if (freq_index == 4) {
         hilimit = expect[freq_index] + 200;
         lolimit = expect[freq_index] - 200;
         Logger.setScale(DLOG_SCALE_KILO);
      }
      else if (freq_index == 6) {
         hilimit = expect[freq_index] + 20;
         lolimit = expect[freq_index] - 20;
         Logger.setScale(DLOG_SCALE_KILO);
      }
	  Logger.dlog_printf("\ntest frequency = %g Hz\n", expect[freq_index]);

      // The pattern files are located in /vobs/diags_FX_I/patterns/Tmp, or
      // $CUSTOMER_DIR/test_programs/diags/Patterns/FX1.
      loadFile(PatFile, TmgFile, sequence_table_names[freq_index],
            pinInfo, TRUE);

      for (unsigned int trigger_index = 0; trigger_index < 4; trigger_index++) {

         // Skip pattern trigger until we figure out the problem.
         if (trigger_index == 2) {
            continue;
         }

         // Set all digital pins to static low and then enable one at a time:
         set_driver_static_state(TestPins,
            driveEnableState_on, driveDataState_low);

         pinLoop.Start();
         for (pin = pinLoop.Next(); !pinLoop.Done(); pin = pinLoop.Next())
         {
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
            unsigned int i_diagpin = pin.GetTCNum();
						//EV_Pgid trgPin = TCH(tp_channel);
            if ((BoardChanMap[i_diagpin] == EVb_PECFXHV)) {
               tr_write_int(PERLY, ~i_diagpin, 0x3000BBA2, 0);
            }
            if ((BoardChanMap[tp_channel] == EVb_PECFXHV)) {
               tr_write_int(PERLY, ~tp_channel, 0x3000BBA2, 0);
            }

            msd_status = EVm_SetTMUFrequencyMeasure(pin,
                  MSD_TMU_RISING_EDGE, NUM_PERIODS);
            if (msd_status != MSD_OK) {
                printf("EVm_SetTMUPeriodMeasure returned %d\n", msd_status);
                testStatus = FALSE;
            }

			// For high frequencies, use the clock divider (pre-scaler).
			if (expect[freq_index] > 20.0E+6) {
				msd_status = EVm_SetTMUClkDiv(8);
			}
			else {
				msd_status = EVm_SetTMUClkDiv(1);
			}
			if (msd_status != MSD_OK) {
				printf("EVm_SetTMUClkDiv returned %d\n", msd_status);
				testStatus = FALSE;
			}


            msd_status = EVm_TMUStart();
            /*int dummy =*/ tr_read_int(TPA_0, PERLY, ~i_diagpin, 0);
            EVt_delay(100.0e-6, "TMU Start", __FILE__, __LINE__);
            if (msd_status != MSD_OK) {
                printf("EVm_TMUStart returned %d\n", msd_status);
                testStatus = FALSE;
            }

            //ExecPatt.start(0x3000);
            ExecPatt.startContinuous();
            /*dummy =*/ tr_read_int(TPA_0, PERLY, ~i_diagpin, 0);
            EVt_delay(10.0e-6, "Patt Start", __FILE__, __LINE__);

#if 1
			// SPR 125181:  An extra delay is needed for low frequencies,
			// because EVm_TMUWait() is apparently returning before the
			// measurement is actually complete.
			if ((freq_index == 4) || (freq_index == 6)) {
				float delay = ((1.0 / expect[freq_index])*(NUM_PERIODS+4)*2);
				EVt_delay(delay, "Pattern Start", __FILE__, __LINE__);
			}
#endif

            // EVm_TMUWait takes arg in seconds
			// SPR 125181:  I've tried delays here of up to 1.0 sec, and that
			// wasn't enough to prevent incorrect measurements and occasional
			// timeouts.
            float delay = ((1.0 / expect[freq_index])*(NUM_PERIODS+4)*2);
            msd_status = EVm_TMUWait(delay);
            if (msd_status != MSD_OK) {
                printf("EVm_TMUWait returned %d\n", msd_status);
                testStatus = FALSE;
            }
    
            // Disable the digital pin and the trigger pin:
            set_driver_enable_preset_state(pin, driveEnableState_off);
            set_driver_data_preset_state(pin, driveDataState_low);
            set_driver_enable_preset_state(TCH(tp_channel), driveEnableState_off);
            set_driver_data_preset_state(TCH(tp_channel), driveDataState_low);

            // Open Attenuator Bypass relay (for PEC-HV only).   SPR 118057.
            if ((BoardChanMap[i_diagpin] == EVb_PECFXHV)) {
               tr_write_int(PERLY, ~i_diagpin, 0x2000AAA2, 0);
            }
            if ((BoardChanMap[tp_channel] == EVb_PECFXHV)) {
               tr_write_int(PERLY, ~tp_channel, 0x2000AAA2, 0);
            }

            const char *tst_name = "Freq";
            double result = TR_NO_FLOAT;
            MSD_STATUS timeout_status;

            get_result(pin, trigger_index, freq_index, expect[freq_index],
                  result, timeout_status, Logger) ;

            // Don't include slot or channel number in the test ID; the
            // datalogger will do that automatically, if required.
            unsigned int test_number;
            test_number = base_test_id + (10000 * trigger_index) +
                  100000 * freq_index;
            status = static_cast<boolean>(report_result(
                  test_number, tst_name, pin, result, hilimit, lolimit,
                  expect[freq_index], trigger_index, timeout_status,
                  Logger, "Hz"));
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
   }  // for freq_index

   disconnect_pins(TestPins, DCL, 0.002 /*delay*/, __FILE__, __LINE__,
         FALSE /* param check*/);


    return(testStatus);

} // end Fxtmu_freq_RegisterTest



//------------------------------------------------------------------------------
tm_rslt Fxtmu_freq::Execute( void )
{
  DiagCriteriaFlt Logger;
  Logger.dlog_printf("\n");
  // Title string should match the string in diagRegistry.hxx exactly.
  Logger.displayTestTitle("tmu_ck: Fxtmu Frequency Test");
  if (Fxtmu_freq_test)
  {
    Fxtmu_freqTest(TestPins, base_test_id, PatternFile, TimingFile,
    SequenceTableName, PreExecMicroFlow, PostExecMicroFlow);
  }

  Logger.displayTestSummary();
  return Logger.getTestResult();

} // Fxtmu_freq::Execute */

//------------------------------------------------------------------------------
void Fxtmu_freq::MakeReady( EVt_MethodStages  )
{
} // Fxtmu_freq::MakeReady */

//------------------------------------------------------------------------------
void Fxtmu_freq::StartUp( void )
{
} // Fxtmu_freq::StartUp */

//------------------------------------------------------------------------------
boolean Fxtmu_freq::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // Fxtmu_freq::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue Fxtmu_freq::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // Fxtmu_freq::RTParamCheck */

//------------------------------------------------------------------------------
void Fxtmu_freq::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // Fxtmu_freq::Reset */

//------------------------------------------------------------------------------
void Fxtmu_freq::Release( void )
{
} // Fxtmu_freq::Release */

//------------------------------------------------------------------------------
void Fxtmu_freq::Help( void )
{
} // Fxtmu_freq::Help */

//------------------------------------------------------------------------------
void Fxtmu_freq::ProgramLoad( void )
{
} // Fxtmu_freq::ProgramLoad */

//------------------------------------------------------------------------------
void Fxtmu_freq::ProgramUnLoad( void )
{
} // Fxtmu_freq::ProgramUnLoad */

//------------------------------------------------------------------------------
void Fxtmu_freq::ProcessStart( void )
{
} // Fxtmu_freq::ProcessStart */

//------------------------------------------------------------------------------
void Fxtmu_freq::ProcessEnd( void )
{
} // Fxtmu_freq::ProcessEnd */

//------------------------------------------------------------------------------
void Fxtmu_freq::ResetRecover( void )
{
} // Fxtmu_freq::ResetRecover */

//------------------------------------------------------------------------------
const char* Fxtmu_freq::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // Fxtmu_freq::CompileDate */

