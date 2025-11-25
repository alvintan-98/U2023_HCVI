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
// Module:  Fxtmu_multi_tmu.cxx
//
// Purpose: TestMethod file for TMBDFX checker
//
// History:
//
////////////////////////////////////////////////////////////////////////////////////

#include "Fxtmu_multi_tmu.hxx"
#include "Fxtmu_multi_tmu.mid"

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
#include "TmuUtil.hxx"

#include <stdio.h>
#include "include/VX6/diagRunPattern.hxx"
#include "include/VX6/diagFindFile.hxx"

using namespace DCV;

enum multi_tmu_subtests {
   stopInputLowComparator,
   stopInputHighComparator,
   startInputLowComparator,
   startInputHighComparator   // start & trigger inputs
};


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


// This routine tests FX digital pin start, stop and trigger path continuity
// to all TMUs.  Each FX digital pin comparator output is routed to the start
// and stop inputs of each TMU it has access to. Each high comparator output
// is routed to the trigger input of each TMU it has access to. The test makes
// a rising edge to rising edge delay measurement between the pin under test
// and reference pins from cages that have TMUs that the pin under test can be
// connected to.  

// This test is split up into four parts:
// Stop/Low Comparator
// Stop/High Comparator
// Start/Low Comparator
// Start/Trigger/High Comparator

// FX digital pin low comparator output paths are tested first.  High
// comparator output is disabled by setting thresholds higher than pin levels.
// High comparator output paths are then tested with low comparator outputs
// disabled in the same manner.  

// For low comparator testing, the high comparator outputs are disabled.  Only
// high comparator outputs are used by the driver as trigger signals, so the
// trigger pin cannot be the same as the start pin or the stop pin.  Also,
// start and trigger outputs for each PATGEN are shorted.  Therefore the
// trigger pin cannot be on the same PATGEN as the start pin either.
// get_delay_trigger is used to return a trigger pin that is on the same PEC
// as the pin under test but does not use the same PATGEN as the reference 
// or the pin under test(should they be on the same PEC).

// Trigger testing is done at the same time as start testing for the High
// Comparators.  There are no conflicts with this since the start and trigger
// outputs are shorted for each PATGEN.   
static boolean multi_tmu(const EV_Pgid& TestPins,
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
   bool                b_crate_ref[4];
   unsigned int        crate_ref[4];
   bool                installed_tmu[4];
   bool                tmp_result;
   unsigned int        ref_pins_array[MAX_TESTER_PINS][4];
   unsigned int        stop_pins_array[MAX_TESTER_PINS][4];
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

//    msd_status = EVm_SetTMUNominalCalFactors();
//    if (msd_status != MSD_OK) {
//       printf("EVm_SetTMUNominalCalFactors returned %d\n", msd_status);
//       testStatus = FALSE;
//    }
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
// multi_tmu_path test.
///////////////////////////////////////////////////////////////////////////////

   msd_status = EVm_InitTMU();
   if (msd_status != MSD_OK) {
       printf("EVm_InitTMU returned %d\n", msd_status);
       testStatus = FALSE;
   }

   levels(TestPins, vil, vih, vol, voh, iol, iolrange, ioh, iohrange, vref, 
          tcl, tch, minor, __FILE__, __LINE__ );

    // Adil says disconnect pins from all relays.
    // SPR 117344:  PEC-HV must have attenuator bypass relay connected.
    // disconnect_pins(TestPins, DCL, 0.002 /*delay*/, __FILE__, __LINE__,
    //      FALSE /* param check*/);

   get_tmu_config(installed_tmu);

   // This test uses the same digital patterns as the delay_sshot test.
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
   // Load the pattern subroutine once.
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

    // Find the first pin in each crate.  This pin will be used as a reference
    // pin in the delay measurement to direct the measurement to the TMU in
    // its crate.
   for (unsigned int i=0; i<4; i++) {
      b_crate_ref[i] = false;
   }
   pinLoop.Start();
   for (pin = pinLoop.Next(); !pinLoop.Done(); pin = pinLoop.Next()) {
      unsigned int pin_index = pin.GetTCNum();
      if ((pin_index < 128 || (pin_index > 511 && pin_index < 640)) && (! b_crate_ref[0])) {
         crate_ref[0] = (int)pin;//pin
         b_crate_ref[0] = true;
      }
      if (((pin_index >127 && pin_index < 256) || (pin_index > 639 && pin_index < 768)) && (! b_crate_ref[1])) {
         crate_ref[1] = (int)pin;
         b_crate_ref[1] = true;
      }
      if (((pin_index > 255 && pin_index < 384) || (pin_index > 767 && pin_index < 896)) && (! b_crate_ref[2])) {
         crate_ref[2] = (int)pin;
         b_crate_ref[2] = true;
      }
      if (((pin_index > 383 && pin_index < 512) || pin_index > 895) && (! b_crate_ref[3])) {
             crate_ref[3] = (int)pin;
             b_crate_ref[3] = true;
      }
   }

   // Fill in ref_pins_array, an  n x 4 array (n=number of pins)
   //
   // Column 0 = stop pin number Column 1 = local crate reference pin Column 2
   // = crate 0 reference pin (if applicable) Column 3 = crate 2 reference pin
   // (if applicable)
   //
   // Pins in crate 0 will only be checked with crate 0 reference pin, since
   // they cannot be connected to any other TMU, columns 2 and 3 for these
   // pins will contain the pin number itself and the test will not execute a
   // delay measurement using the same pin for both reference and stop
   // parameters.
   //
   // Pins in crate 1 will be checked with crate 1 and crate 0 reference pins
   // Pins in crate 2 will be checked with crate 2 and crate 0 reference pins
   // Pins in crate 3 will be checked with crate 3, crate 2 and crate 0
   // reference pins
   //
   // It is first checked that a TMU is in a cage.  If there is no TMU then
   // the pin number itself will be used and the test will not execute a delay
   // measurement using the same pin for both reference and stop parameters.

   const unsigned int STOP_PIN    = 0;
   const unsigned int LOCAL_REF   = 1;
   const unsigned int CRATE_0_REF = 2;
   const unsigned int CRATE_2_REF = 3;

   pinLoop.Start();
   for (pin = pinLoop.Next(); !pinLoop.Done(); pin = pinLoop.Next()) {
      unsigned int pin_index = pin.GetTCNum();
      stop_pins_array[pin_index][STOP_PIN] = pin_index;
      ref_pins_array[pin_index][STOP_PIN] = (int)pin;//pin
      if (pin_index < 128 || (pin_index > 511 && pin_index < 640)) {          //crate 0
         if (installed_tmu[0]) {
             //pins in crate 0 can only connect to crate 0 TMU
             ref_pins_array[pin_index][LOCAL_REF] = crate_ref[0];
         }
         else {
              ref_pins_array[pin_index][LOCAL_REF] = (int)pin;
         }
         ref_pins_array[pin_index][CRATE_0_REF] = (int)pin;
         ref_pins_array[pin_index][CRATE_2_REF] = (int)pin;
      }
      else if (pin_index < 256 || (pin_index > 639 && pin_index < 768)) {                  //crate 1
         if (installed_tmu[1]) {
             //pins in crate 1 can only connect to crate 1 TMU and crate 0 TMU
             ref_pins_array[pin_index][LOCAL_REF] = crate_ref[1];
         }
         else {
             ref_pins_array[pin_index][LOCAL_REF] = (int)pin;
         }
         if (installed_tmu[0]) {
             ref_pins_array[pin_index][CRATE_0_REF] = crate_ref[0];
         }
         else {
             ref_pins_array[pin_index][CRATE_0_REF] = (int)pin;
         }
         ref_pins_array[pin_index][CRATE_2_REF] = (int)pin;
      }
      else if (pin_index < 384 || (pin_index > 767 && pin_index < 896)) {                  //crate 2
         if (installed_tmu[2]) {
             //pins in crate 2 can only connect to crate 2 TMU and crate 0 TMU
             ref_pins_array[pin_index][LOCAL_REF] = crate_ref[2];
         }
         else {
             ref_pins_array[pin_index][LOCAL_REF] = (int)pin;
         }
         if (installed_tmu[0]) {
             ref_pins_array[pin_index][CRATE_0_REF] = crate_ref[0];
         }
         else {
             ref_pins_array[pin_index][CRATE_0_REF] = (int)pin;
         }
         ref_pins_array[pin_index][CRATE_2_REF] = (int)pin;
      }
      else {   // pin_index >= 384
         if (installed_tmu[3]) {        //crate 3
             ref_pins_array[pin_index][LOCAL_REF] = crate_ref[3];
         }
         else {
             ref_pins_array[pin_index][LOCAL_REF] = (int)pin;
         }
         if (installed_tmu[0]) {
             //pins in crate 3 can connect to crate 3 TMU, crate 2 TMU, and
             //crate 0 TMU
             ref_pins_array[pin_index][CRATE_0_REF] = crate_ref[0];
         }
         else {
             ref_pins_array[pin_index][LOCAL_REF] = (int)pin;
         }
         if (installed_tmu[2]) {
             ref_pins_array[pin_index][CRATE_2_REF] = crate_ref[2];
         }
         else {
             ref_pins_array[pin_index][LOCAL_REF] = (int)pin;
             ref_pins_array[pin_index][CRATE_2_REF] = (int)pin;
         }
      }   // else >= 384
    }  // for pinLoop


///////////////////////////////////////////////////////////////////////////////
// Per-channel looping, measurement, and datalogging
///////////////////////////////////////////////////////////////////////////////

   for (unsigned int subtest = stopInputLowComparator;
         subtest <= startInputHighComparator; subtest++ ) {

   switch (subtest) {
   case stopInputLowComparator:
      printf("Pin Low Comparator to TMU Stop Input Paths\n");
      break;
   case stopInputHighComparator:
      printf("Pin High Comparator to TMU Stop Input Paths\n");
      break;
   case startInputLowComparator:
      printf("Pin Low Comparator to TMU Start Input Paths\n");
      break;
   case startInputHighComparator:
      printf("Pin High Comparator to TMU Start & Trigger Input Paths\n");
      break;
   default:
      printf("Unknown subtest!! %s, %d\n", __FILE__, __LINE__);
      break;
   }
//bool startinputhigh =false;
   // Skip the first (0th) column of ref_pins_array.
   for (unsigned int ref_index = 1; ref_index < 4; ref_index++ ) {
      pinLoop.Start();
      for (pin = pinLoop.Next(); !pinLoop.Done(); pin = pinLoop.Next()) {
         unsigned int pin_index = pin.GetTCNum();
        
         // Set all digital pins to static low 
         set_driver_static_state(TestPins,
            driveEnableState_on, driveDataState_low);

         EV_Pgid      refPin    = ref_pins_array[pin_index][ref_index];
         unsigned int i_refpin  = refPin.GetTCNum();
         unsigned int i_testpin = pin.GetTCNum();
          //ref_pins_array[x,x] is a word, convert to a proper pin
         //EV_Pgid reference_pin = TCH(i_refpin);

         //only run test if pins are different
         if (i_refpin != i_testpin) {

            //get appropriate trigger pin
            switch (subtest) {
            case stopInputLowComparator:
            case stopInputHighComparator:
            case startInputLowComparator:
               get_delay_trigger(refPin, pin, triggerPin, triggerRes);
               break;
            case startInputHighComparator:
               // use stop pin as trigger pin
                triggerPin = pin;
                triggerRes = pin;
                //startinputhigh = true;
               break;
            default:
               printf("Unknown subtest!! %s, %d\n", __FILE__, __LINE__);
               break;
            }

             unsigned int i_trigpin = triggerPin.GetTCNum();

             //set trigger
			 // SPR 125325:  TMBD-I / FX-TMU does not support programmable
			 // FPGA trigger time delay, so trigger on falling edge to achieve
			 // a 100nsec trigger delay.  The trigger delay parameter in
			 // TestTool is now obsolete.
			 // SPR 124107:  delay the trigger to avoid failures when PEC-HV
			 // is the start channel, and other FX digital is the stop /
			 // trigger channel.  The actual delay value can be specified from
			 // TestTool.
             msd_status = EVm_SetTMUArm(MSD_TMU_ARM_ON_DIGITAL_CHANNEL,
                   FALSE, MSD_TMU_FALLING_EDGE, triggerRes,
				   0.0 /*time dly*/, 0 /*event dly*/);
             if (msd_status != MSD_OK) {
                 printf("EVm_SetTMUArm returned %d\n", msd_status);
                 testStatus = FALSE;
             }

             //enable trigger pin
             set_driver_static_state(triggerPin,
                driveEnableState_on, driveDataState_normal);
             set_driver_enable_preset_state(triggerPin, driveEnableState_on);
             set_driver_data_preset_state(triggerPin, driveDataState_low);

             // SPR 118057:  Close Attenuator Bypass relay on PEC-HV
             // channels, to complete the driver-to-comparator path.
             // Also set the "diag" bit to allow individudal relay control.
             if (triggerPin != EV_Pgid::NIL) {
                if ((BoardChanMap[i_trigpin] == EVb_PECFXHV)) {
                   tr_write_int(PERLY, ~i_trigpin, 0x3000BBA2, 0);
                }
             }
    
             // Set pattern execution to start at the trigger pin rising edge
             // vector.  Set the pattern to jump to the reference pin rising
             // edge vector when JSRI opcode is encountered.
             unsigned int start_channel = 0;
             switch (subtest) {
             case stopInputLowComparator:
             case stopInputHighComparator:
                start_channel = i_refpin % 16;
                break;
             case startInputLowComparator:
             case startInputHighComparator:
            	 start_channel = stop_pins_array[pin_index][STOP_PIN] % 16;
            	 break;
             default:
                printf("Unknown subtest!! %s, %d\n", __FILE__, __LINE__);
                break;
             }

             // IGJSRI FMT000-070, subroutine indirect jump address.
             tr_write_int(IGJSRI, ~0,
                   SUBROUTINE_CPM_START_ADDR + (start_channel*2), 0);
   
             //  These level settings must be done within this "for" loop.
             //  Both comparators are turned back on at end of loop so that
             //  when a start or stop pin is used as a trigger pin in another
             //  measurement, the high or low comparator, respectively,
             //  switches and there is a signal on the trigger line.

             switch (subtest) {
             case stopInputLowComparator:
             case startInputLowComparator:
                // 0 to 3V signal on pin.
                // High comparator threshold set to 5V, high comparator should
                // not switch.
                levels(pin, 0.0, 3.0, 1.5, 5.0,
                   iol, iolrange, ioh, iohrange, vref, 
                   tcl, tch, minor, __FILE__, __LINE__ );
                levels(refPin, 0.0, 3.0, 1.5, 5.0,
                   iol, iolrange, ioh, iohrange, vref,
                   tcl, tch, minor, __FILE__, __LINE__ );
                break;
             case stopInputHighComparator:
             case startInputHighComparator:
                levels(pin, 1.5, 5.0, 0.0, 2.5,
                   iol, iolrange, ioh, iohrange, vref,
                   tcl, tch, minor, __FILE__, __LINE__ );
                levels(refPin, 1.5, 5.0, 0.0, 2.5,
                   iol, iolrange, ioh, iohrange, vref,
                   tcl, tch, minor, __FILE__, __LINE__ );
                break;
             default:
                printf("Unknown subtest!! %s, %d\n", __FILE__, __LINE__);
                break;
             }

              // Enable the digital pins:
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
              if ((BoardChanMap[i_testpin] == EVb_PECFXHV)) {
                 tr_write_int(PERLY, ~i_testpin, 0x3000BBA2, 0);
              }
              if ((BoardChanMap[i_refpin] == EVb_PECFXHV)) {
                 tr_write_int(PERLY, ~i_refpin,  0x3000BBA2, 0);
              }

              switch (subtest) {
              case stopInputLowComparator:
                 msd_status = EVm_SetTMUDelayMeasure(pin, refPin,
                            MSD_TMU_RISING_EDGE, MSD_TMU_RISING_EDGE,
                            1 /*samples*/,
                            MSD_TMU_CMPLO_INPUT, MSD_TMU_CMPLO_INPUT);
                 break;
              case stopInputHighComparator:
                 msd_status = EVm_SetTMUDelayMeasure(pin, refPin,
                            MSD_TMU_RISING_EDGE, MSD_TMU_RISING_EDGE,
                            1 /*samples*/,
                            MSD_TMU_CMPHI_INPUT, MSD_TMU_CMPHI_INPUT);
                 break;
              case startInputLowComparator:
                 msd_status = EVm_SetTMUDelayMeasure(refPin, pin,
                            MSD_TMU_RISING_EDGE, MSD_TMU_RISING_EDGE,
                            1 /*samples*/,
                            MSD_TMU_CMPLO_INPUT, MSD_TMU_CMPLO_INPUT);
                 break;
              case startInputHighComparator:
                 msd_status = EVm_SetTMUDelayMeasure(refPin, pin,
                            MSD_TMU_RISING_EDGE, MSD_TMU_RISING_EDGE,
                            1 /*samples*/,
                            MSD_TMU_CMPHI_INPUT, MSD_TMU_CMPHI_INPUT);
                 break;
              default:
                 printf("Unknown subtest!! %s, %d\n", __FILE__, __LINE__);
                 break;
              }

              if (msd_status != MSD_OK) {
                  printf("EVm_SetTMUDelayMeasure returned %d\n", msd_status);
                  testStatus = FALSE;
              }
              expect_offset = 0.0;

              if (triggerPin == EV_Pgid::NIL) {
                 // Load the "blank" trigger pattern
                 loadFile(PatFile, TmgFile,
                       sequence_table_names[16], pinInfo, TRUE);
              }
              else {
                 loadFile(PatFile, TmgFile,
                       sequence_table_names[i_trigpin%16], pinInfo, TRUE);
              }

              msd_status = EVm_TMUStart();
              if (msd_status != MSD_OK) {
                  printf("EVm_TMUStart returned %d\n", msd_status);
                  testStatus = FALSE;
              }

#if 1
             check_driver_pin_state(pin);
             check_driver_pin_state(refPin);
             check_driver_pin_state(triggerPin);
#endif

             //execute pattern starting at the trigger pin rising edge vector
             EVt_delay(1.0e-3, NULL, __FILE__, __LINE__);
             ExecPatt.start(0x3000);

             // EVm_TMUWait takes arg in seconds
             msd_status = EVm_TMUWait(1.0e-3);
             if (msd_status != MSD_OK) {
                 printf("EVm_TMUWait returned %d\n", msd_status);
                 testStatus = FALSE;
             }

             // abort pattern execution
             ExecPatt.stopPatternContinuous();
             //wait for pattern stop timeout 100ms status into timeout_status
             if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;


             unsigned int calc_index_start;
             unsigned int calc_index_stop;
             //calculate expected reading based on start & stop pin numbers.
             switch (subtest) {
             case stopInputLowComparator:
             case stopInputHighComparator:
                calc_index_start = i_refpin % 16;
                calc_index_stop  = stop_pins_array[pin_index][STOP_PIN] % 16;
                break;
             case startInputLowComparator:
             case startInputHighComparator:
            	calc_index_start = (stop_pins_array[pin_index][STOP_PIN]) % 16;
                calc_index_stop  = i_refpin % 16;
                break;
             default:
                printf("Unknown subtest!! %s, %d\n", __FILE__, __LINE__);
                break;
             }

             //if start channel mod 16 is greater than stop channel mod 16  
             if  (calc_index_start > calc_index_stop) {
                expect = (16.0 - calc_index_start + calc_index_stop) * PATTERN_PERIOD * 2.0 + expect_offset;
             }
             else {
                expect = (calc_index_stop - calc_index_start) * PATTERN_PERIOD * 2.0 + expect_offset;
             }

             // SPR 120475:  datalog the "normalized" measurement, and use
             // constant limits for all measurements with the same test ID, so
             // Cpk analysis can be done on the data.
             double datalog_target = 0.0;
             // SPR 121553:  loosen limits to improve Cpk
             lolimit   = datalog_target - 30.0e-9;
             hilimit   = datalog_target + 30.0e-9;
             sim_value = datalog_target;

             //get measurement
              char tst_name[256];
             switch (subtest) {
             case stopInputLowComparator:
                sprintf(tst_name, "Path Low Comp. Ref Pin = %d", i_refpin);
                break;
             case stopInputHighComparator:
                sprintf(tst_name, "Path High Comp. Ref Pin = %d", i_refpin);
                break;
             case startInputLowComparator:
                sprintf(tst_name, "Path Low Comp. Ref Pin = %d",
                		i_refpin);

                break;
             case startInputHighComparator:
            	  sprintf(tst_name, "Path High Comp. Ref Pin = %d",
            			  i_refpin);
                break;
             default:
                printf("Unknown subtest!! %s, %d\n", __FILE__, __LINE__);
                break;
             }

             unsigned int test_number = base_test_id + 10000 * ref_index +
                   100000 * subtest;
             double result = TR_NO_FLOAT;
             MSD_STATUS timeout_status;
             get_result(pin, ref_index, subtest, sim_value,
                   result, timeout_status, Logger);

             result = result - expect;
              
             // abort pattern execution
             ExecPatt.stopPatternContinuous();
             //wait for pattern stop timeout 100ms status into timeout_status
             if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE;
              
             unsigned int crate = 0;
             //dumpTMUstatus(crate, i_diagpin);

             status = static_cast<boolean>(report_result(
                   test_number, tst_name, pin, result, hilimit, lolimit,
                   datalog_target, 0 /*trigger_index*/, timeout_status, Logger, "S"));
             if (status == false) {
                testStatus = FALSE;
             }
               
             // Reset pin levels back to "normal".
             levels(pin, 0.0, 5.0, 2.5, 2.5,
                iol, iolrange, ioh, iohrange, vref, 
                tcl, tch, minor, __FILE__, __LINE__ );
             levels(refPin, 0.0, 5.0, 2.5, 2.5,
                iol, iolrange, ioh, iohrange, vref, 
                tcl, tch, minor, __FILE__, __LINE__ );

             // Open all relays (for PEC-HV only).   SPR 118057.
             if ((BoardChanMap[i_testpin] == EVb_PECFXHV)) {
                tr_write_int(PERLY, ~i_testpin, 0x2000AAA2, 0);
             }
             if ((BoardChanMap[i_refpin] == EVb_PECFXHV)) {
                tr_write_int(PERLY, ~i_refpin,  0x2000AAA2, 0);
             }
             if (triggerPin != EV_Pgid::NIL) {
                if ((BoardChanMap[i_trigpin] == EVb_PECFXHV)) {
                   tr_write_int(PERLY, ~i_trigpin, 0x2000AAA2, 0);
                }
             }

           }   // if (i_refpin )
         }  // for pinLoop
     }  // for refindex

     }  // for subtest



   disconnect_pins(TestPins, DCL, 0.002 /*delay*/, __FILE__, __LINE__,
         FALSE /* param check*/);

    return(testStatus);
}


//------------------------------------------------------------------------------
tm_rslt Fxtmu_multi_tmu::Execute( void )
{
  DiagCriteriaFlt Logger;
  Logger.dlog_printf("\n");
  // Title string should match the string in diagRegistry.hxx exactly.
  Logger.displayTestTitle("tmu_ck: Fxtmu Multi-TMU Path Test");
  if (Fxtmu_multi_tmu_test)
  {
    multi_tmu(TestPins, base_test_id, PatternFile, TimingFile,
          SequenceTableName, PreExecMicroFlow, PostExecMicroFlow, Logger);
  }

  Logger.displayTestSummary();
  return Logger.getTestResult();

} // Fxtmu_multi_tmu::Execute */

//------------------------------------------------------------------------------
void Fxtmu_multi_tmu::MakeReady( EVt_MethodStages  )
{
} // Fxtmu_multi_tmu::MakeReady */

//------------------------------------------------------------------------------
void Fxtmu_multi_tmu::StartUp( void )
{
} // Fxtmu_multi_tmu::StartUp */

//------------------------------------------------------------------------------
boolean Fxtmu_multi_tmu::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // Fxtmu_multi_tmu::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue Fxtmu_multi_tmu::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // Fxtmu_multi_tmu::RTParamCheck */

//------------------------------------------------------------------------------
void Fxtmu_multi_tmu::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // Fxtmu_multi_tmu::Reset */

//------------------------------------------------------------------------------
void Fxtmu_multi_tmu::Release( void )
{
} // Fxtmu_multi_tmu::Release */

//------------------------------------------------------------------------------
void Fxtmu_multi_tmu::Help( void )
{
} // Fxtmu_multi_tmu::Help */

//------------------------------------------------------------------------------
void Fxtmu_multi_tmu::ProgramLoad( void )
{
} // Fxtmu_multi_tmu::ProgramLoad */

//------------------------------------------------------------------------------
void Fxtmu_multi_tmu::ProgramUnLoad( void )
{
} // Fxtmu_multi_tmu::ProgramUnLoad */

//------------------------------------------------------------------------------
void Fxtmu_multi_tmu::ProcessStart( void )
{
} // Fxtmu_multi_tmu::ProcessStart */

//------------------------------------------------------------------------------
void Fxtmu_multi_tmu::ProcessEnd( void )
{
} // Fxtmu_multi_tmu::ProcessEnd */

//------------------------------------------------------------------------------
void Fxtmu_multi_tmu::ResetRecover( void )
{
} // Fxtmu_multi_tmu::ResetRecover */

//------------------------------------------------------------------------------
const char* Fxtmu_multi_tmu::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // Fxtmu_multi_tmu::CompileDate */

