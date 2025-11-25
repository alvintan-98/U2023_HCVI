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
// Module:  Fxtmu_util.cxx
//
// Purpose: Utility and datalog functions for use with the tmu checker, in
// particular, the Fxtmu_*.cxx test methods.
//
// History:
//
////////////////////////////////////////////////////////////////////////////////////

#include "Fxtmu_util.hxx"
#include "Fxtmu_util.mid"

#include "msd/etic/EVm_TMU.h"
#include "Fxtmu_util.h"
#include "breakOnFail.hxx"
#include "include/RunTimeData.hxx"
#include "breakInTest.hxx"
#include "DCVDatalog/diagCriteria.hxx"
#include "include/VX6/diagLoaders.hxx"

//#include "tmuChecker.h"
//#include "tmuDatalog.h"

using namespace DCV;

//---------------------------------------------------------------------

// In the state names below, "static" means the state remains until the next
// CPU command that changes it.  "preset" means the state remains until the TG
// or Patgen changes it.

// The driver static state, when enabled, is programmed by the CPU, and cannot
// be overriden by digital pattern data.  Static state can be programmed for
// driver enable, drive data, or both.  Because of the single write-enable
// bits in the FPGA, we must program both data and enable static states at the
// same time.
bool set_driver_static_state(const EV_Pgid& pin,
      driveEnableState enable, driveDataState data)
{
   // To decode these bit patterns, see rdbu/dcatabase/PECFX, reg FAFMTMD
   const unsigned pinState_drive_enable_static_normal = 0x0;
   const unsigned pinState_drive_enable_static_off    = 0x2;
   const unsigned pinState_drive_enable_static_on     = 0x3;
   const unsigned pinState_drive_data_static_normal   = 0x0;
   const unsigned pinState_drive_data_static_low      = (0x2 << 2);
   const unsigned pinState_drive_data_static_high     = (0x3 << 2);
   const unsigned int WR_ENABLE = 0x000020;   // D5
   unsigned int state = 0;
   unsigned int chan = pin.GetTCNum();

   switch (enable) {
   case driveEnableState_off:
      state |= pinState_drive_enable_static_off;
      break;
   case driveEnableState_on:
      state |= pinState_drive_enable_static_on;
      break;
   case driveEnableState_normal:
      state |= pinState_drive_enable_static_normal;
      break;
   default:
      printf("Illegal enable value %d in file %s, line %d.\n",
            enable, __FILE__, __LINE__);
      break;
   }

   switch (data) {
   case driveDataState_low:
      state |= pinState_drive_data_static_low;
      break;
   case driveDataState_high:
      state |= pinState_drive_data_static_high;
      break;
   case driveDataState_normal:
      state |= pinState_drive_data_static_normal;
      break;
   default:
      printf("Illegal data value %d in file %s, line %d.\n",
            data, __FILE__, __LINE__);
      break;
   }

   // FAFMTMD FMT001-074
   // tr_write_int and tr_read_int take integer channel as input arg, NOT
   // EV_Pgid, and it should be ones-complemented, per conversation with Nat
   // Greco, 2007-10-04.
   tr_write_int(FAFMTMD, ~chan, (WR_ENABLE | state), 0);

   return(true);
}


// The driver preset state, is programmed by the CPU, and is subject to change
// when digital pattern data arrives at the formatter.  Preset state can be
// programmed for driver enable, drive data, or both.  Unlike the static data,
// preset state can be programmed independently for driver enable or drive
// data.
bool set_driver_data_preset_state(const EV_Pgid& pin,
      driveDataState data)
{

   const unsigned int WR_ENABLE_HILO = 0x000200;   // D9
   unsigned int state = 0;
   unsigned int chan = pin.GetTCNum();

   switch (data) {
   case driveDataState_low:
      state |= pinState_drive_data_preset_low;
      break;
   case driveDataState_high:
      state |= pinState_drive_data_preset_high;
      break;
   case driveDataState_normal:
      state |= pinState_drive_data_preset_normal;
      break;
   default:
      printf("Illegal data value %d in file %s, line %d.\n",
            data, __FILE__, __LINE__);
      break;
   }

   // FAFMTMD FMT001-074
   tr_write_int(FAFMTMD, ~chan, (WR_ENABLE_HILO | state), 0);

   return(true);
}

// See comments for set_driver_data_preset_state()
bool set_driver_enable_preset_state(const EV_Pgid& pin,
      driveEnableState enable)
{

   const unsigned int WR_ENABLE_DRON = 0x000800;   // D11
   unsigned int state = 0;
   unsigned int chan = pin.GetTCNum();

   switch (enable) {
   case driveEnableState_off:
      state |= pinState_drive_enable_preset_off;
      break;
   case driveEnableState_on:
      state |= pinState_drive_enable_preset_on;
      break;
   case driveEnableState_normal:
      state |= pinState_drive_enable_preset_normal;
      break;
   default:
      printf("Illegal enable value %d in file %s, line %d.\n",
            enable, __FILE__, __LINE__);
      break;
   }

   // FAFMTMD FMT001-074
   tr_write_int(FAFMTMD, ~chan, (WR_ENABLE_DRON | state), 0);

   return(true);
}

// Read the driver pin (channel) state, and make sure it makes sense in this
// diag context:  driver s/b enabled (hard or soft), and driving a preset low,
// not a static low, so the pattern can change the driver output.
bool check_driver_pin_state(const EV_Pgid& pin)
{
   bool   result = true;   // true == driver state is OK
   int32  rd_val = 0;
   int32  errval, *errptr = &errval;
   unsigned int chan = pin.GetTCNum();

   // FAFMTMD FMT001-074
   rd_val = tr_read_int(TPA_0, FAFMTMD, ~chan, errptr);

   if (errval != 0) {
      printf("check_driver_pin_state: tr_read_int failed, err code = %d\n", errval);
   }
   
   // See FAFMTMD RDBU definitions for more info.
   unsigned int io     = (rd_val >> 13) & 0x01;
   unsigned int hl     = (rd_val >> 12) & 0x01;
   unsigned int frcdat = (rd_val >>  2) & 0x03;
   unsigned int frcdrv = (rd_val      ) & 0x03;

   if (io != 1) {
      printf("warning:  ch %d Driver enable is soft-preset to %d\n",
            chan, io);
   }
   if (hl != 0) {
      printf("warning:  ch %d Driver data is soft-preset to %d\n",
            chan, hl);
   }
   if (frcdat != 0) {
      printf("warning:  ch %d Driver data is hard-preset to %d\n",
            chan, frcdat);
   }
   if (frcdrv == 2) {
      printf("warning:  ch %d Driver enable is hard-preset to %d\n",
            chan, frcdrv);
   }

   return(result);
}

// Please keep these names in sync with enum triggerMode in Fxtmu_util.h !
const char *tmuckTriggerNames[] = {
   "trig on pin rising",
   "trig on pin falling",
   "trig on pattern",
   "trig immediate",
   "trig all types"  // not an actual hardware trigger type
};

// Please keep these names in sync with enum delayType in Fxtmu_util.h !
const char *tmuckDelayNames[] = {
   "rise to rise",
   "rise to fall",
   "fall to rise",
   "fall to fall",
   "delay all"  // not an actual hardware delay type
};


// Program the digital channel trigger source and the TMU trigger mode, based
// on the specified test pin and trigger mode.  Return the trigger channel as
// an output arg.
bool set_trigger(const EV_Pgid& DiagPin, triggerMode trigger_mode,
      unsigned int trigger_index, unsigned int& tp_channel)
{
   // local
   unsigned int          i_diagpin, i_zeros;
   EV_Pgid               trigger_pin;
   char                  s_pin[16];
   MSD_STATUS            msd_status;
   bool                  status = true;
   evC_board_types_t     *BoardChanMap = &(ev_ts->UserConfig.FX_BoardChan_Map[0]);   // SPR 118057

   // body
   i_diagpin = DiagPin.GetTCNum();

   if (trigger_mode != trigMode_all) {
      trigger_index=4;
   }

   //the following line sets the trigger source to the next digital pin
   //that is on a different patgen but the same PEC.  
   // START/STOP PIN  0  1  2  3  4  5  6   7   8   9   10  11  12  13  14  15
   // TRIGGER PIN     4  5  6  7  8  9  10  11  12  13  14  15   0   1   2   3
   tp_channel = (i_diagpin + 4) % 16 + ((i_diagpin)/16)*16;

   //get the resource of trigger pin to be stored
   unsigned int tp_res = (int)DiagPin + tp_channel - i_diagpin;

   trigger_pin = TCH(tp_channel);

   if ((trigger_mode == trigMode_onPinRising) ||
       ((trigger_mode == trigMode_all) && (trigger_index==0))) {

      // time delay and event delay are allowed to default.
      msd_status = EVm_SetTMUArm(MSD_TMU_ARM_ON_DIGITAL_CHANNEL, FALSE,
          MSD_TMU_RISING_EDGE, tp_res);
      if (msd_status != MSD_OK) {
         printf("EVm_SetTMUArm returned %d\n", msd_status);
         return(false);
      }

      // Enable the driver, and precondition the output to low (VIL).  Pattern
      // data will cause a rising edge when the pattern runs.
      set_driver_static_state(trigger_pin,
         driveEnableState_on, driveDataState_normal);
      set_driver_enable_preset_state(trigger_pin, driveEnableState_on);
      set_driver_data_preset_state(trigger_pin, driveDataState_low);

      // SPR 118057:  Close Attenuator Bypass relay on PEC-HV
      // channels, to complete the driver-to-comparator path.
      // Also set the "diag" bit to allow individudal relay control.
      if ((BoardChanMap[tp_channel] == EVb_PECFXHV)) {
         tr_write_int(PERLY, ~tp_channel, 0x3000BBA2, 0);
      }
   }

    if ((trigger_mode == trigMode_onPinFalling) ||
        ((trigger_mode == trigMode_all) && (trigger_index==1))) {

       msd_status = EVm_SetTMUArm(MSD_TMU_ARM_ON_DIGITAL_CHANNEL, FALSE,
             MSD_TMU_FALLING_EDGE, tp_res);
       if (msd_status != MSD_OK) {
         printf("EVm_SetTMUArm returned %d\n", msd_status);
         return(false);
       }

       // Enable the driver, and precondition the output to high (VIH).  Pattern
       // data will cause a falling edge when the pattern runs.
       set_driver_static_state(trigger_pin,
          driveEnableState_on, driveDataState_normal);
       set_driver_enable_preset_state(trigger_pin, driveEnableState_on);
       set_driver_data_preset_state(trigger_pin, driveDataState_high);
       if ((BoardChanMap[tp_channel] == EVb_PECFXHV)) {
          tr_write_int(PERLY, ~tp_channel, 0x3000BBA2, 0);
       }
    }
    

   if ((trigger_mode == trigMode_onPattern) ||
       ((trigger_mode == trigMode_all) and (trigger_index==2))) {

       // I believe edge polarity and trigger pin are "don't care" in the
       // case of a pattern trigger.
       msd_status = EVm_SetTMUArm(MSD_TMU_ARM_ON_PATTERN_TRIGGER, FALSE,
             MSD_TMU_RISING_EDGE, tp_res);
       if (msd_status != MSD_OK) {
          printf("EVm_SetTMUArm returned %d\n", msd_status);
          return(false);
       }

       // Enable the driver, and precondition the output to low (VIL).  Pattern
       // data will cause a rising edge when the pattern runs.
       set_driver_static_state(trigger_pin,
          driveEnableState_on, driveDataState_normal);
       set_driver_enable_preset_state(trigger_pin, driveEnableState_on);
       set_driver_data_preset_state(trigger_pin, driveDataState_low);
       if ((BoardChanMap[tp_channel] == EVb_PECFXHV)) {
          tr_write_int(PERLY, ~tp_channel, 0x3000BBA2, 0);
       }
   }

   if ((trigger_mode == trigMode_immediate) or
       ((trigger_mode == trigMode_all) and (trigger_index==3))) {

       // Edge polarity and trigger pin are definitely "don't care" in the
       // case of immediate trigger mode.
       msd_status = EVm_SetTMUArm(MSD_TMU_ARM_IMMEDIATELY, FALSE);
       if (msd_status != MSD_OK) {
          printf("EVm_SetTMUArm returned %d\n", msd_status);
          return(false);
       }

   }

   return(status);
}

// result and timeout_status are output args.
bool get_result(const EV_Pgid& DiagPin,
      unsigned int trigger_index, unsigned int period_index, const double sim_value,
      double& result, MSD_STATUS& timeout_status, DiagCriteriaFlt& Logger)
{
// local
   ev_multi_int                 itimeout_status;
   ev_multi_float               reading =  TR_NO_FLOAT ;
   bool                         status = true;
   MSD_STATUS                   msd_status;

// body
   if (! EVt_CONNECTED_TO_TESTER) {
      timeout_status = MSD_OK;
   }
   else {
      timeout_status = EVm_TMUWait(200.0E-03);    // units = seconds
      if (timeout_status != MSD_OK) {
         printf("EVm_TMUWait returned %d\n", timeout_status);
         return(FALSE);
      }
   }

   if (timeout_status == MSD_TIMEOUT) {
      //test_value itimeout_status lo 0 hi 0 pins DiagPin comment tst_name+", "+subtst_name+", Timeout"+", PECFX "+string(chan_list[1]/16)+", CH "+string(chan_list[1] mod 16) fail_bin "Fail"             
      unsigned int pin       = DiagPin.GetTCNum();
      unsigned int slot      = pin / 16;
      unsigned int boardChan = pin % 16;
      Logger.dlog_printf("TMU timeout pin %d, %d:%d, PECFX %d, %d FAIL\n", 
           pin, trigger_index, period_index, slot, boardChan );
      reading = -1.0;
   }  // if timeout
   else {
      if (! EVt_CONNECTED_TO_TESTER) {
         reading = sim_value;
      } else  {
         msd_status = EVm_GetTMUMeasurements(DiagPin, &reading);
         if (msd_status != MSD_OK) {
            printf("EVm_GetTMUMeasurements returned %d\n", msd_status);
            reading = TR_NO_FLOAT;
         }
      }
   }  // no timeout

   result = reading;
   return(status);
}




bool report_result(int tst_number, const char *tst_name,
      const EV_Pgid& DiagPin, double result, double hilimit, double lolimit,
      double expect,
      unsigned int trigger_index,
      bool timeout_status, DiagCriteriaFlt& Logger, const char *units)
{

   //local       
   ev_multi_float              reading, hi_limit, lo_limit;
   char                        comment[256];
   char                        periodStr[64];

   //body

   Logger.setLower(lolimit);
   Logger.setTarget((lolimit+hilimit)/2.0);
   Logger.setUpper(hilimit);
   Logger.setTestID(tst_number);

   strcpy(comment, "");
   strcat(comment, tst_name);
   strcat(comment, " ");
   int chan = DiagPin.GetTCNum();

   if ((trigger_index >= 0) && (trigger_index < trigMode_all)) {
      strcat(comment, tmuckTriggerNames[trigger_index]);
   }
   else {
      printf("Unknown trigger mode %d in file %s, line %d.\n",
         trigger_index, __FILE__, __LINE__);
   }

   sprintf(periodStr, " %g%s ", expect, units);
   strcat(comment, periodStr);

   if (timeout_status == true) {
      strcat(comment, " -TIMEOUT- ");
   }

   unsigned int pin       = DiagPin.GetTCNum();
   bool testStatus = Logger.between(pin, result, comment);

   if (!testStatus) {
      BreakOnFail::create()->now(comment);
   }
   else {
      BreakInTest::create()->now(comment);
   }

   return (testStatus);
}

int loadFile(const char* PatFile, const char* TmgFile, const char* Sequence, DiagPinInfo& pinInfo, boolean noMker)
{
   DiagLoaders load;
   int32 Err;
   boolean  loaded = FALSE; 
   int32 sequenceloadaddress = 0;
   int32 stpcnt = 0, stopCount = 0;
   int i = 0;

  // **********************************************************************
  // *  Load the Pattern, Timing and sequence table Objects
  // **********************************************************************

   loaded = load.both(PatFile, &pinInfo, TmgFile, noMker);
   if (loaded == FALSE) {
      printf("Error loading pattern %s, timing file %s\n", PatFile, TmgFile);
   }
  
  if (loaded && *Sequence)
  {
     loaded = load.setSequence(Sequence);
     if (loaded == FALSE) {
        printf("Error setting sequence table %s\n", Sequence);
     }

     sequenceloadaddress = tr_read_int(TPA_0, SQST, ~0, &Err);
       
     tr_write_int(DPASTR,  ~0, sequenceloadaddress, 0);
  }    
  return loaded ;
}


void dumpTMUstatus(unsigned int crate, unsigned int chan)
{
   const char *MeasType[] = {
         "Pulse Width", "Rise", "Fall", "Delay",
         "Period", "Duty Cycle", "Frequency", "Single Source Streaming",
         "Multi Source Streaming", "undefined", "undefined", "undefined", 
         "undefined", "undefined", "undefined", "Idle"
         };
   const char *TriggerMux[] = {
         "TMU dig", "DUT T", "CPU", "CH0 start",
         "CH0 stop", "undef", "undef", "undef"
         };
   const char *StartMux[] = {
         "TMU dig", "DUT A", "DUT B", "undef"
         };
   const char *QuadSel[] = {
         "Local PEC", "Quad 1", "Quad 2", "Quad 3", "Quad 4", "AFE Cmp",
         "RefClk 0", "RefClk 1"
         };
   const char *SelfTestPath[] = {
         "None", "None", "Self-test only", "Self-test & HV"
         };

   unsigned int tminstrig1 = tr_read_int(TPA_0, TMINSTRIG1, ~crate, 0);
   printf("TMINSTRIG1 :  Quad Sel %s, Virtual Pec %d \n",
      QuadSel[((tminstrig1 >> 6) & 0x3)], ((tminstrig1 ) & 0x3) );

   unsigned int tmstart = tr_read_int(TPA_0, TMSTART, ~crate, 0);
   printf("TMSTART :  Quad Sel %s, Virtual Pec %d \n",
      QuadSel[((tmstart >> 6) & 0x3)], ((tmstart ) & 0x3) );

   unsigned int tmstop = tr_read_int(TPA_0, TMSTOP, ~crate, 0);
   printf("TMSTOP :  Quad Sel %s, Virtual Pec %d \n",
      QuadSel[((tmstop >> 6) & 0x3)], ((tmstop ) & 0x3) );

   unsigned int tmmiscrctl = tr_read_int(TPA_0, TMMISCRCTL, ~crate, 0);
   printf("TMMISCRCTL :  DZ to GND %s, Self-test path %s , S/T rly %s , DUT test rly %s\n",
      ((tmmiscrctl >> 12) & 0x1) ? "Closed" : "Open",
      SelfTestPath[((tmmiscrctl >>  8) & 0x3)],
      ((tmmiscrctl >>  6) & 0x1) ? "Closed" : "Open",
      ((tmmiscrctl >>  4) & 0x1) ? "Closed" : "Open");
   printf("TMMISCRCTL :  Calbus HI rly %s, Calbus LOW rly %s \n",
      ((tmmiscrctl >> 1) & 0x1) ? "Closed" : "Open",
      ((tmmiscrctl     ) & 0x1) ? "Closed" : "Open" );

   unsigned int tuch0meas = tr_read_int(TPA_0, TUCH0MEAS, ~crate, 0);
   printf("TMU Meas setup:  Fast mode = %d , Time Skip = %d , Event Skip = %d\n", 
      (tuch0meas >> 19) & 0x1,
      (tuch0meas >> 11) & 0x1,
      (tuch0meas >>  9) & 0x1
      );
   printf("TMU Meas setup:  Window mode = %d , Auto retrigger = %d , Meas type = %s\n", 
      (tuch0meas >>  7) & 0x1,
      (tuch0meas >>  5) & 0x1,
      MeasType[(tuch0meas) & 0xF]
      );
   unsigned int tuch0stat = tr_read_int(TPA_0, TUCH0STAT, ~crate, 0);
   printf("TMU status (Start/Stop/Trig):  %d / %d / %d\n", 
      (tuch0stat >> 1) & 0x1, 
      (tuch0stat >> 2) & 0x1, 
      (tuch0stat     ) & 0x1 );

   unsigned int tuch0ssavg = tr_read_int(TPA_0, TUCH0SSAVG, ~crate, 0);
   printf("Number of samples to average:  %d \n", tuch0ssavg);
   unsigned int tuch0evcnt = tr_read_int(TPA_0, TUCH0EVCNT, ~crate, 0);
   printf("# events happened so far:  %d \n", tuch0evcnt);
   unsigned int tuch0tdctl = tr_read_int(TPA_0, TUCH0TDCTL, ~crate, 0);
   printf("TED Ctrl (s/b == 0) :  %d \n", tuch0tdctl);

   unsigned int tuch0ctrl = tr_read_int(TPA_0, TUCH0CTRL, ~crate, 0);
   printf("TUCH0CTRL :  Delay %s , Trig Speed %s , St/Sp speed %s\n", 
      ((tuch0ctrl >> 22) & 0x1) ? "FPGA" : "ECL",
      ((tuch0ctrl >> 20) & 0x1) ? "40MHz" : "160MHz",
      ((tuch0ctrl >> 18) & 0x1) ? "40MHz" : "160MHz"
      );
   printf("       :  Trigger slope %s , Start slope %s , Stop slope %s\n", 
      ((tuch0ctrl >> 16) & 0x1) ? "-" : "+",
      ((tuch0ctrl >> 12) & 0x1) ? "-" : "+",
      ((tuch0ctrl >> 14) & 0x1) ? "-" : "+");
   printf("       :  Trigger mux %s , Start mux %s , Stop mux %s\n", 
      TriggerMux[((tuch0ctrl >>  8) & 0x7)] ,
      StartMux  [((tuch0ctrl >>  2) & 0x3)] ,
      StartMux  [((tuch0ctrl >>  5) & 0x3)] );
   printf("       :  Meas Mode %s \n", 
      ((tuch0ctrl ) & 0x1) ? "TED" : "S-shot");

   unsigned int pstmux = tr_read_int(TPA_0, PSTMUX, ~(chan/4), 0);
   printf("PSTMUX.%d :  TMUST/trig = %d, %s\n",
      (chan/4), (pstmux ) & 0xF,
      ((pstmux >>  4) & 0x1) ? "Enabled" : "Disabled"  ); 
   printf("PSTMUX.%d :  TMUSP = %d, %s\n",
      (chan/4), (pstmux >> 8) & 0xF,
      ((pstmux >> 12) & 0x1) ? "Enabled" : "Disabled"  ); 

   unsigned int tmusel = tr_read_int(TPA_0, TMUSEL, ~(chan/16), 0);
   printf("TMUSEL.%d :  Stop sel = Patgen %d, Start sel = Patgen %d\n",
      (chan/16), (tmusel ) & 0x3, (tmusel >> 3) & 0x3);
   printf("          :  Trig sel = Patgen %d, Trig Type = %s\n",
      (tmusel >> 6) & 0x3,
      (tmusel >> 9) & 0x1 ? "TMUST" : "Ctrl Patgen");
}


// Implements both "HwAvailable" and "BoardAvailable"
// Copied from DiagController.cxx
bool BoardHwAvailable(dcv_Boardtype BoardType)
{

   // index a.k.a. slot
   for (int index = 0 ; index < MAX_BOARDS_PER_SYS; index++)
   {
      int digitaltype = 974;
      if ((ev_ts->UserConfigBds[index].status == INSTALLED) &&
          (ev_ts->UserConfigBds[index].prefix == digitaltype))
      {
         int PartNumber = ev_ts->UserConfigBds[index].base;
         switch (BoardType) {

            case dcv_FXTMBD3: // Includes TMBD 2 and 3, not TMBD 1

               switch ( PartNumber) {
                  case 1107: // TMBDFX_DIR
                  case 1108: // TMBDFX_DIR_TMP
                  case 1109: // TMBDFX_DIR_REFCLK
                  case 1110: // TMBDFX_DIR_TMP_REFCLK
                  return true;
               }
               break;

            case dcv_FXTMP:

               switch ( PartNumber){
                  case 1108: // TMBDFX_DIR_TMP
                  case 1110: // TMBDFX_DIR_TMP_REFCLK
                  return true;
               }
               break;

            case dcv_FXTMU:

               switch ( PartNumber){
                  case 1011: // TMBDFX_TMU
                  case  500: // TMBDFX_TMU_REFCLK
                  case 1108: // TMBDFX_DIR_TMP
                  case 1110: // TMBDFX_DIR_TMP_REFCLK
                  return true;
               }
               break;

            case dcv_PECFX:
               if (ev_ts->UserConfigBds[index].bd_type == EVb_PECFX)
                  return true;
               break;

            case dcv_PECFXHV:
               if (ev_ts->UserConfigBds[index].bd_type == EVb_PECFXHV)
                  return true;
               break;

            case dcv_PECHS:
               if (ev_ts->UserConfigBds[index].bd_type == EVb_PECHS)
                  return true;
               break;

            case dcv_PECFX2:
               if (ev_ts->UserConfigBds[index].bd_type == EVb_PECFX2)
                  return true;
               break;

         } // end switch (BoardType)
      } // end if (INSTALLED && digital)
   } // end for (index)

   return false;

} // end BoardHwAvailable()



//------------------------------------------------------------------------------
tm_rslt Fxtmu_util::Execute( void )
{
  // This is a utility function class / method.
  // ::Execute should never be called.
  DiagCriteriaFlt Logger;

  return FAIL;

} // Fxtmu_util::Execute */


// The remaining test method functions should never be called.

//------------------------------------------------------------------------------
void Fxtmu_util::MakeReady( EVt_MethodStages  )
{
} // Fxtmu_util::MakeReady */

//------------------------------------------------------------------------------
void Fxtmu_util::StartUp( void )
{
} // Fxtmu_util::StartUp */

//------------------------------------------------------------------------------
boolean Fxtmu_util::ParamCheck( void )
{
   return(( boolean )TRUE );  // default return; need to be replaced by programmer
} // Fxtmu_util::ParamCheck */

//------------------------------------------------------------------------------
evm_ReturnValue Fxtmu_util::RTParamCheck( boolean &result )
{
   result = (( boolean )TRUE );  // default result; need to be replaced by programmer
   return ( 0 );  // default return; need to be replaced by programmer
} // Fxtmu_util::RTParamCheck */

//------------------------------------------------------------------------------
void Fxtmu_util::Reset( void )
{
   // Make sure correct bus is enabled
   tr_write_int(TMBUSENB, ~0, 0x2, 0);
} // Fxtmu_util::Reset */

//------------------------------------------------------------------------------
void Fxtmu_util::Release( void )
{
} // Fxtmu_util::Release */

//------------------------------------------------------------------------------
void Fxtmu_util::Help( void )
{
} // Fxtmu_util::Help */

//------------------------------------------------------------------------------
void Fxtmu_util::ProgramLoad( void )
{
} // Fxtmu_util::ProgramLoad */

//------------------------------------------------------------------------------
void Fxtmu_util::ProgramUnLoad( void )
{
} // Fxtmu_util::ProgramUnLoad */

//------------------------------------------------------------------------------
void Fxtmu_util::ProcessStart( void )
{
} // Fxtmu_util::ProcessStart */

//------------------------------------------------------------------------------
void Fxtmu_util::ProcessEnd( void )
{
} // Fxtmu_util::ProcessEnd */

//------------------------------------------------------------------------------
void Fxtmu_util::ResetRecover( void )
{
} // Fxtmu_util::ResetRecover */

//------------------------------------------------------------------------------
const char* Fxtmu_util::CompileDate( void )
{
   return( __DATE__ " " __TIME__ );
} // Fxtmu_util::CompileDate */

