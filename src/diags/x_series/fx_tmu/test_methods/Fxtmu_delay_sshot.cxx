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
// Module:  Fxtmu_delay_sshot.cxx
//
// Purpose: TestMethod file for TMBDFX checker
//
// History:
//
////////////////////////////////////////////////////////////////////////////////////

#include "Fxtmu_delay_sshot.hxx"
#include "Fxtmu_delay_sshot.mid"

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

#include "myassert.h"
#include <stdio.h>
#include "include/VX6/diagRunPattern.hxx"
#include "include/VX6/diagFindFile.hxx"

using namespace DCV;

//---------------------------------------------------------------------

static void get_delay_trigger(const EV_Pgid& p_ref_pin,
      const EV_Pgid& p_diag_pin, EV_Pgid& tp_pin, EV_Pgid& triggerRes)
{
// in pin: p_ref_pin, p_diag_pin   (single pins)
// out pin list: tp_pin
    int      ref_pat_gen, diag_pat_gen, i, tp_pat_gen/*, i_pin*/;
    int      i_ref_pin, i_diag_pin;
    bool     b_pat_gen[4];

    // Init the array to all false.
    for (i = 0; i < 4; i++) {
       b_pat_gen[i] = false;
       b_pat_gen[i] = false;
    }
    
    // Determine the patgen that controls the reference pin and the diag pin.
    // There are 4 channels per patgen.
    i_ref_pin  = p_ref_pin.GetTCNum();
    i_diag_pin = p_diag_pin.GetTCNum();
    ref_pat_gen  = ((i_ref_pin)  % 16) / 4;
    diag_pat_gen = ((i_diag_pin) % 16) / 4;
    b_pat_gen[ref_pat_gen]  = true;
    b_pat_gen[diag_pat_gen] = true;

    // Choose a patgen for the trigger channel that is NOT already used by
    // either the ref chan or the diag chan.  Since there are 4 patgen per
    // board, this should always be possible.
    for (i = 0; i < 4; i++) {
        if (b_pat_gen[i] == false)  {
            tp_pat_gen = i;
        }
    }
    //i_pin = ((i_ref_pin/16)*16) + ((tp_pat_gen) * 4);

    unsigned int tp_channel = (i_ref_pin + 4) % 16 + ((i_ref_pin)/16)*16;
    triggerRes = (int)p_ref_pin + (tp_channel - i_ref_pin) * tp_pat_gen;
    tp_pin = triggerRes;
    //tp_pin = TCH(i_pin);

}


static boolean delay_sshot(const EV_Pgid& TestPins,
   const int  base_test_id, EV_String PatternFile, EV_String TimingFile,
   EV_String SequenceTableName, BaseSymbol* PreExecMicroFlow, BaseSymbol*
   PostExecMicroFlow, DiagCriteriaFlt& Logger)
{
   bool     status;
   boolean  testStatus = TRUE;
   int32 errval, *errptr = &errval;
   int j;
   int index;
   char dlogStr[128];
   EV_Pgid         pin;
   EV_Pgid         refPin;
   EV_Pgid         triggerPin;
   EV_Pgid         triggerRes;
   unsigned int    tp_channel;
   evPinIterator   pinLoop(TestPins);
   EV_Pgid         refPins;
   MSD_STATUS      msd_status = MSD_OK;
   // TODO:  Eventually, we should specify the trigger & delay type(s) in test tool.
   triggerMode         trig_mode = trigMode_all;
   delayType           delay_type = delay_all;
   MSD_TMU_EDGE        measure_edge;
   DiagNormalRun       ExecPatt(PreExecMicroFlow, PostExecMicroFlow);
   double              expect, expect_offset;
   double              sim_value;
   double              lolimit, hilimit;
   const unsigned int  NUM_DELAY_TYPES = 4;
   const unsigned int  NUM_SEQUENCE_TABLES = 18;
   const unsigned int  NUM_PERIODS  = 25;
   const double        PATTERN_PERIOD  = 100.0E-09;
   const unsigned int  SUBROUTINE_CPM_START_ADDR = 268;
   char                subtst_name[255];
   evC_board_types_t   *BoardChanMap = &(ev_ts->UserConfig.FX_BoardChan_Map[0]);   // SPR 118057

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

    disconnect_pins(TestPins, DCL, 0.002 /*delay*/, __FILE__, __LINE__,
         FALSE /* param check*/);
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
// tmu_delay_sshot  test.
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

   // Sequence table names 0 ... 15 correspond to trigger channel names, for
   // easy indexing.  array[16] == the blank trigger sequence table, and
   // array[17] == the shared subroutine.
   const char *sequence_table_names[NUM_SEQUENCE_TABLES] = {
         "tmu_delay_sshot_trig_00", "tmu_delay_sshot_trig_01", 
         "tmu_delay_sshot_trig_02", "tmu_delay_sshot_trig_03", 
         "tmu_delay_sshot_trig_04", "tmu_delay_sshot_trig_05", 
         "tmu_delay_sshot_trig_06", "tmu_delay_sshot_trig_07", 
         "tmu_delay_sshot_trig_08", "tmu_delay_sshot_trig_09", 
         "tmu_delay_sshot_trig_10", "tmu_delay_sshot_trig_11", 
         "tmu_delay_sshot_trig_12", "tmu_delay_sshot_trig_13", 
         "tmu_delay_sshot_trig_14", "tmu_delay_sshot_trig_15", 
         "tmu_delay_sshot_blank",   "tmu_delay_sshot_sub"
         };

   // The pattern files are located in /vobs/diags_FX_I/patterns/Tmp, or
   // $CUSTOMER_DIR/test_programs/diags/Patterns/FX1.
   // Load the subroutine once.
   loadFile(PatFile, TmgFile, sequence_table_names[NUM_SEQUENCE_TABLES-1],
         pinInfo, TRUE);

   if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

   // Input select should always say "PIN".  BACKPLANE not
   // implemented at this time.
   msd_status = EVm_SelectTMUInput(MSD_TMU_PIN_INPUT);
   if (msd_status != MSD_OK) {
       printf("EVm_SelectTMUInput returned %d\n", msd_status);
       testStatus = FALSE;
   }

   // The reference pin will normally be the first configured digital pin, but
   // the refPin list can be changed to test with multiple reference pins.
   pinLoop.Start();
   pin = pinLoop.Next(); 
   refPins = pin;
   evPinIterator   refPinLoop(refPins);

///////////////////////////////////////////////////////////////////////////////
// Per-channel looping, measurement, and datalogging
///////////////////////////////////////////////////////////////////////////////

   for (unsigned int delay_idx = 0; delay_idx < NUM_DELAY_TYPES; delay_idx++) {

      for (unsigned int trigger_index = 0; trigger_index < 4; trigger_index++) {

#if 1
         // Skip pattern trigger until we figure out the problem.
         if (trigger_index == 2) {
            continue;
         }
#endif

         refPinLoop.Start();
         for (refPin = refPinLoop.Next(); !refPinLoop.Done(); refPin = refPinLoop.Next()) {
            pinLoop.Start();
            bool first_pin = false;  // suppress verbose messages for now.
            for (pin = pinLoop.Next(); !pinLoop.Done(); pin = pinLoop.Next()) {

               unsigned int i_diagpin = pin.GetTCNum();
               unsigned int i_refpin  = refPin.GetTCNum();
               unsigned int i_triggerPin;
               char tst_name[256];

            myassert(i_diagpin >= 0);
            myassert(i_refpin  >= 0);
            myassert(i_diagpin < PINS_PER_TPA);
            myassert(i_refpin  < PINS_PER_TPA);

               // Check one channel from every pin card, and make it a different 
               // channel on each card.
	       // Fixed CR 124504: Test every 15 channel to avoid skipping
	       // a slot.
               if ((i_diagpin != 1) && ((i_diagpin % 15) != 0)) {
                  continue;
               }

               // Set all digital pins to static low and then enable one at a time:
               set_driver_static_state(TestPins,
                  driveEnableState_on, driveDataState_low);
               set_driver_static_state(refPins,
                  driveEnableState_on, driveDataState_low);

               // Try setting measurement type before arming TMU.  BJW,
               // 2007-10-26.

               // i_triggerPin is unused here.  get_delay_trigger() returns
               // the trigger pin.
               //set_trigger(pin, trig_mode, trigger_index, i_triggerPin);

               if ((trig_mode == trigMode_onPinRising) ||
                   ((trig_mode == trigMode_all) && (trigger_index == 0))) {
                   get_delay_trigger(refPin, pin, triggerPin, triggerRes);
                   msd_status = EVm_SetTMUArm(MSD_TMU_ARM_ON_DIGITAL_CHANNEL,
                         FALSE, MSD_TMU_RISING_EDGE, triggerRes,
                         static_cast<float>(0.0), 0u);
                   if (msd_status != MSD_OK) {
                       printf("EVm_SetTMUArm returned %d\n", msd_status);
                       testStatus = FALSE;
                   }

                   // Enable the trigger pin: set pin state to driver preset
                   // low.
                   set_driver_static_state(triggerPin,
                      driveEnableState_on, driveDataState_normal);
                   set_driver_enable_preset_state(triggerPin, driveEnableState_on);
                   set_driver_data_preset_state(triggerPin, driveDataState_low);

                   // SPR 118057:  Close Attenuator Bypass relay on PEC-HV
                   // channels, to complete the driver-to-comparator path.
                   // Also set the "diag" bit to allow individudal relay control.
                   i_triggerPin = triggerPin.GetTCNum();
                   if ((BoardChanMap[i_triggerPin] == EVb_PECFXHV)) {
                      tr_write_int(PERLY, ~i_triggerPin, 0x3000BBA2, 0);
                   }
               }
               else if ((trig_mode == trigMode_onPinFalling) ||
                   ((trig_mode == trigMode_all) && (trigger_index == 1))) {
                   get_delay_trigger(refPin, pin, triggerPin, triggerRes);
                   msd_status = EVm_SetTMUArm(MSD_TMU_ARM_ON_DIGITAL_CHANNEL,
                         FALSE, MSD_TMU_FALLING_EDGE, triggerRes,
                         static_cast<float>(0.0), 0u);
                   if (msd_status != MSD_OK) {
                       printf("EVm_SetTMUArm returned %d\n", msd_status);
                       testStatus = FALSE;
                   }

                   // Enable the trigger pin: set pin state to driver preset
                   // low.
                   set_driver_static_state(triggerPin,
                      driveEnableState_on, driveDataState_normal);
                   set_driver_enable_preset_state(triggerPin, driveEnableState_on);
                   set_driver_data_preset_state(triggerPin, driveDataState_low);

                   // SPR 118057:  Close Attenuator Bypass relay on PEC-HV
                   // channels, to complete the driver-to-comparator path.
                   // Also set the "diag" bit to allow individudal relay control.
                   i_triggerPin = triggerPin.GetTCNum();
                   if ((BoardChanMap[i_triggerPin] == EVb_PECFXHV)) {
                      tr_write_int(PERLY, ~i_triggerPin, 0x3000BBA2, 0);
                   }
               }
               else if ((trig_mode == trigMode_immediate) ||
                   ((trig_mode == trigMode_all) && (trigger_index == 3))) {
                   get_delay_trigger(refPin, pin, triggerPin, triggerRes);
                   triggerPin = EV_Pgid::NIL;
                   msd_status = EVm_SetTMUArm(MSD_TMU_ARM_IMMEDIATELY, FALSE);
                   if (msd_status != MSD_OK) {
                       printf("EVm_SetTMUArm returned %d\n", msd_status);
                       testStatus = FALSE;
                   }
               }
               else {   // trig_mode == on pattern 
                   triggerPin = EV_Pgid::NIL;
               }
               i_triggerPin = triggerPin.GetTCNum();
            if (trigger_index < 2) {
            myassert(i_triggerPin >= 0);
            myassert(i_triggerPin < PINS_PER_TPA);
            }
 
               if (triggerPin == EV_Pgid::NIL) {
                  // Load the "blank" trigger pattern
                  loadFile(PatFile, TmgFile,
                        sequence_table_names[16], pinInfo, TRUE);
               }
               else {
                  loadFile(PatFile, TmgFile,
                        sequence_table_names[i_triggerPin%16], pinInfo, TRUE);
               }

               // Enable the reference pin and diag (test) pin:  set pin state
               // to driver preset low.
               set_driver_static_state(pin,
                  driveEnableState_on, driveDataState_normal);
               set_driver_enable_preset_state(pin, driveEnableState_on);
               set_driver_data_preset_state(pin, driveDataState_low);
               set_driver_static_state(refPin,
                  driveEnableState_on, driveDataState_normal);
               set_driver_enable_preset_state(refPin, driveEnableState_on);
               set_driver_data_preset_state(refPin, driveDataState_low);

               // SPR 118057:  Close Attenuator Bypass relay on PEC-HV
               // channels, to complete the driver-to-comparator path.
               // Also set the "diag" bit to allow individudal relay control.
               if ((BoardChanMap[i_diagpin] == EVb_PECFXHV)) {
                  tr_write_int(PERLY, ~i_diagpin, 0x3000BBA2, 0);
               }
               if ((BoardChanMap[i_refpin]  == EVb_PECFXHV)) {
                  tr_write_int(PERLY, ~i_refpin,  0x3000BBA2, 0);
               }

#if 1
               if ((delay_type == delay_RiseToRise) ||
                  ((delay_type == delay_all) && (delay_idx==0))) {
                  msd_status = EVm_SetTMUDelayMeasure(pin, refPin,
                               MSD_TMU_RISING_EDGE, MSD_TMU_RISING_EDGE,
                               1 /*samples*/,
                               MSD_TMU_CMPHI_INPUT, MSD_TMU_CMPHI_INPUT,
                               MSD_TMU_DIGITAL_RECEIVE, MSD_TMU_DIGITAL_RECEIVE);

                  expect_offset = 0.0;
               }
               if ((delay_type == delay_RiseToFall) ||
                  ((delay_type == delay_all) && (delay_idx==1))) {
                  msd_status = EVm_SetTMUDelayMeasure(pin, refPin,
                               MSD_TMU_RISING_EDGE, MSD_TMU_FALLING_EDGE,
                               1 /*samples*/,
                               MSD_TMU_CMPHI_INPUT, MSD_TMU_CMPHI_INPUT,
                               MSD_TMU_DIGITAL_RECEIVE, MSD_TMU_DIGITAL_RECEIVE);

                  expect_offset = 100.0E-09;
               }
               if ((delay_type == delay_FallToRise) ||
                  ((delay_type == delay_all) && (delay_idx==2))) {
                  msd_status = EVm_SetTMUDelayMeasure(pin, refPin,
                               MSD_TMU_FALLING_EDGE, MSD_TMU_RISING_EDGE,
                               1 /*samples*/,
                               MSD_TMU_CMPHI_INPUT, MSD_TMU_CMPHI_INPUT,
                               MSD_TMU_DIGITAL_RECEIVE, MSD_TMU_DIGITAL_RECEIVE);

                  expect_offset = -100.0E-09;
               }
               if ((delay_type == delay_FallToFall) ||
                  ((delay_type == delay_all) && (delay_idx==3))) {
                  msd_status = EVm_SetTMUDelayMeasure(pin, refPin,
                               MSD_TMU_FALLING_EDGE, MSD_TMU_FALLING_EDGE ,
                               1 /*samples*/,
                               MSD_TMU_CMPHI_INPUT, MSD_TMU_CMPHI_INPUT,
                               MSD_TMU_DIGITAL_RECEIVE, MSD_TMU_DIGITAL_RECEIVE);

                  expect_offset =  0.0;
               }

               if (msd_status != MSD_OK) {
                   printf("EVm_SetTMUDelayMeasure returned %d\n", msd_status);
                   testStatus = FALSE;
               }
               strcpy(subtst_name , tmuckDelayNames[delay_idx]);
#endif

               // Set pattern execution to start at the trigger pin rising edge vector.
               // Set the pattern to jump to the reference pin rising edge
               // vector when JSRI opcode is encountered.
               unsigned int start_channel = i_refpin % 16;
               // IGJSRI FMT000-070, subroutine indirect jump address.
               tr_write_int(IGJSRI, ~0, SUBROUTINE_CPM_START_ADDR + (start_channel*2), 0);

#if 1
               check_driver_pin_state(pin);
               check_driver_pin_state(refPin);
            if (trigger_index < 2) {
               check_driver_pin_state(triggerPin);
            }
#endif

#if 0
               {
               unsigned int crate = 0;
               dumpTMUstatus(crate);
               }
#endif

               // Start the TMU, then start the pattern.
               msd_status = EVm_TMUStart();
               if (msd_status != MSD_OK) {
                   printf("EVm_TMUStart returned %d\n", msd_status);
                   testStatus = FALSE;
               }
#if 0
            // Force trigger, start, stop ECL delay to 0.
            tr_write_int(TUCH0TRDLY, ~0 /*TMU cage 0*/, 0x400, 0);
            tr_write_int(TUCH0STDLY, ~0 /*TMU cage 0*/, 0x400, 0);
            tr_write_int(TUCH0SPDLY, ~0 /*TMU cage 0*/, 0x400, 0);
#endif
               EVt_delay(1.0e-3, NULL, __FILE__, __LINE__);
               ExecPatt.start(0x3000);
               //ExecPatt.startContinuous();

               // EVm_TMUWait takes arg in seconds
               msd_status = EVm_TMUWait(10.0e-3);
               if (msd_status != MSD_OK) {
                   printf("EVm_TMUWait returned %d\n", msd_status);
                   testStatus = FALSE;
               }

               // abort pattern execution
               ExecPatt.stopPatternContinuous();
               //wait for pattern stop timeout 100ms status into timeout_status
               if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;
              
               unsigned int crate = 0;
               //dumpTMUstatus(crate, i_diagpin);

               unsigned int calc_index_0 = i_refpin  % 16;
               unsigned int calc_index_1 = i_diagpin % 16;
               if (calc_index_0 > calc_index_1) {
                  expect = (16.0 - (calc_index_0) + (calc_index_1)) * PATTERN_PERIOD * 2.0 + expect_offset;
               }
               else {
                  expect = ((calc_index_1) - (calc_index_0)) * PATTERN_PERIOD * 2.0 + expect_offset;
               }

               // SPR 120475:  datalog the "normalized" measurement, and use
               // constant limits for all measurements with the same test ID, so
               // Cpk analysis can be done on the data.
               // SPR 121553:  loosen limits to improve Cpk
               double datalog_target = 0.0;
               lolimit   = datalog_target - 30.0e-9;
               hilimit   = datalog_target + 30.0e-9;
               sim_value = datalog_target;
       
               if (first_pin == true) {
                  printf("\n%s\n", subtst_name);
                  printf("Delay from reference pin %d to pins:\n", i_refpin);
               }

               snprintf(tst_name, sizeof(tst_name), "Pin %3d to %3d trig %3d %s",
                     i_refpin, i_diagpin, i_triggerPin, subtst_name);
               // Don't include slot or channel number in the test ID; the
               // DCV datalogger will do that automatically, if required.
               unsigned int test_number;
               test_number = base_test_id + 
                  (trigger_index * 10000) + (delay_idx * 100000);
               //get_reading(test_number, DiagPins[index_1], tst_name, subtst_name, sim_value, hilimit, lolimit, trigger_mode, trigger_index, tmp_result) 
               double result = TR_NO_FLOAT;
               MSD_STATUS timeout_status;
               get_result(pin, trigger_index, delay_idx, sim_value,
                     result, timeout_status, Logger);

               result = result - expect;


               status = static_cast<boolean>(report_result(
                     test_number, tst_name, pin, result, hilimit, lolimit,
                     datalog_target, trigger_index, timeout_status, Logger, "S"));
               if (status == false) {
                  testStatus = FALSE;
               }
               
               // Disable the digital pin and the trigger pin:
               set_driver_enable_preset_state(pin, driveEnableState_off);
               set_driver_data_preset_state(pin, driveDataState_low);
               set_driver_enable_preset_state(refPin, driveEnableState_off);
               set_driver_data_preset_state(refPin, driveDataState_low);
               set_driver_enable_preset_state(triggerPin, driveEnableState_off);
               set_driver_data_preset_state(triggerPin, driveDataState_low);

               // Open all relays (for PEC-HV only).   SPR 118057.
               if ((BoardChanMap[i_diagpin] == EVb_PECFXHV)) {
                  tr_write_int(PERLY, ~i_diagpin, 0x2000AAA2, 0);
               }
               if ((BoardChanMap[i_refpin]  == EVb_PECFXHV)) {
                  tr_write_int(PERLY, ~i_refpin,  0x2000AAA2, 0);
               }
               if ((triggerPin != EV_Pgid::NIL) &&
                  (i_triggerPin > 0) && (i_triggerPin < PINS_PER_TPA)) {
                  if ((BoardChanMap[i_triggerPin]  == EVb_PECFXHV)) {
                     tr_write_int(PERLY, ~i_triggerPin,  0x2000AAA2, 0);
                  }
               }

               // Set all digital pins to static low and then enable one at a time:
               if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;

               first_pin = false;
            }  // for pinLoop
         }  // reference pin loop
         EVt_delay(1.0e-3, NULL, __FILE__, __LINE__);
      }  // for trigger_index 
   }  // for delay_type_idx

   disconnect_pins(TestPins, DCL, 0.002 /*delay*/, __FILE__, __LINE__,
         FALSE /* param check*/);


    return(testStatus);

}


//------------------------------------------------------------------------------
tm_rslt Fxtmu_delay_sshot::Execute( void )
{
  DiagCriteriaFlt Logger;
  Logger.dlog_printf("\n");
  // Title string should match the string in diagRegistry.hxx exactly.
  Logger.displayTestTitle("tmu_ck: Fxtmu Delay Single-shot Test");
  if (Fxtmu_delay_sshot_test)
  {
    delay_sshot(TestPins, base_test_id, PatternFile, TimingFile,
          SequenceTableName, PreExecMicroFlow, PostExecMicroFlow, Logger);
  }

  Logger.displayTestSummary();
  return Logger.getTestResult();

} // Fxtmu_delay_sshot::Execute */

//------------------------------------------------------------------------------
void Fxtmu_delay_sshot::MakeReady( EVt_MethodStages  )
{
} // Fxtmu_delay_sshot::MakeReady */

//------------------------------------------------------------------------------
void Fxtmu_delay_sshot::StartUp( void )
{
} // Fxtmu_delay_sshot::StartUp */

//------------------------------------------------------------------------------
boolean Fxtmu_delay_sshot::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // Fxtmu_delay_sshot::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue Fxtmu_delay_sshot::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // Fxtmu_delay_sshot::RTParamCheck */

//------------------------------------------------------------------------------
void Fxtmu_delay_sshot::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // Fxtmu_delay_sshot::Reset */

//------------------------------------------------------------------------------
void Fxtmu_delay_sshot::Release( void )
{
} // Fxtmu_delay_sshot::Release */

//------------------------------------------------------------------------------
void Fxtmu_delay_sshot::Help( void )
{
} // Fxtmu_delay_sshot::Help */

//------------------------------------------------------------------------------
void Fxtmu_delay_sshot::ProgramLoad( void )
{
} // Fxtmu_delay_sshot::ProgramLoad */

//------------------------------------------------------------------------------
void Fxtmu_delay_sshot::ProgramUnLoad( void )
{
} // Fxtmu_delay_sshot::ProgramUnLoad */

//------------------------------------------------------------------------------
void Fxtmu_delay_sshot::ProcessStart( void )
{
} // Fxtmu_delay_sshot::ProcessStart */

//------------------------------------------------------------------------------
void Fxtmu_delay_sshot::ProcessEnd( void )
{
} // Fxtmu_delay_sshot::ProcessEnd */

//------------------------------------------------------------------------------
void Fxtmu_delay_sshot::ResetRecover( void )
{
} // Fxtmu_delay_sshot::ResetRecover */

//------------------------------------------------------------------------------
const char* Fxtmu_delay_sshot::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // Fxtmu_delay_sshot::CompileDate */

