
////////////////////////////////////////////////////////////////////////////
//                                                                        //
//      Confidential and Proprietary.  Copyright 2007 by LTX,             //
//                     San Jose, California.                              //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                     All Rights Reserved.                               //
//                                                                        //
//LTX reserves all rights, title and interest with respect to copying,    //
// modification or the distribution of such software programs and associated//
// documentation.                                                         //
//                                                                        //
////////////////////////////////////////////////////////////////////////////
//
// Module:  Fxtmu_util.cxx
//
// Purpose: Utility and datalog functions for use with the tmu checker, in
// particular, the Fxtmu_*.cxx test methods.
//
// History:
//
////////////////////////////////////////////////////////////////////////////


#ifndef __FXTMU_UTIL_H_
#define __FXTMU_UTIL_H_

#include "EVm_Include.h"

//#include "Fxtmu_util.hxx"
//#include "Fxtmu_util.mid"

// #include "tmuChecker.h"
// #include "tmuDatalog.h"
#include "diagPinInfo.hxx"
#include "stdint.h"
#include "climits"
#include "diagNotation.h"

const unsigned int MAX_NUM_TMUS = 4;

//---------------------------------------------------------------------

// In the state names below, "static" means the state remains until the next
// CPU command that changes it.  "preset" means the state remains until the TG
// or Patgen changes it.
enum driveEnableState {
   driveEnableState_normal,   // enable determined by pattern and/or TG
   driveEnableState_off,
   driveEnableState_on

};

enum driveDataState {
   driveDataState_normal,   // data determined by pattern and/or TG
   driveDataState_low,
   driveDataState_high
};

// The driver static state, when enabled, is programmed by the CPU, and cannot
// be overriden by digital pattern data.  Static state can be programmed for
// driver enable, drive data, or both.  Because of the single write-enable
// bits in the FPGA, we must program both data and enable static states at the
// same time.
bool set_driver_static_state(const EV_Pgid& pin,
      driveEnableState enable, driveDataState data);

// To decode these bit patterns, see rdbu/dcatabase/PECFX, reg FAFMTMD
const unsigned pinState_drive_data_preset_normal   = 0x0;
const unsigned pinState_drive_data_preset_low      = (0x0 << 8);
const unsigned pinState_drive_data_preset_high     = (0x1 << 8);
const unsigned pinState_drive_enable_preset_normal = 0x0;
const unsigned pinState_drive_enable_preset_off    = (0x0 << 10);
const unsigned pinState_drive_enable_preset_on     = (0x1 << 10);

// The driver preset state, is programmed by the CPU, and is subject to change
// when digital pattern data arrives at the formatter.  Preset state can be
// programmed for driver enable, drive data, or both.  Unlike the static data,
// preset state can be programmed independently for driver enable or drive
// data.
bool set_driver_data_preset_state(const EV_Pgid& pin,
      driveDataState data);

// See comments for set_driver_data_preset_state()
bool set_driver_enable_preset_state(const EV_Pgid& pin,
      driveEnableState enable);

// Read the driver pin (channel) state, and make sure it makes sense in this
// diag context:  driver s/b enabled (hard or soft), and driving a preset low,
// not a static low, so the pattern can change the driver output.
bool check_driver_pin_state(const EV_Pgid& pin);

enum triggerMode {
   trigMode_onPinRising,
   trigMode_onPinFalling,
   trigMode_onPattern,
   trigMode_immediate,
   trigMode_all
};

// This string array of trigger names is coupled with the enum above.  The
// string names are declared in Fxtmu_util.cxx.
extern const char *tmuckTriggerNames[] ;

enum delayType {
   delay_RiseToRise,
   delay_RiseToFall,
   delay_FallToRise,
   delay_FallToFall,
   delay_all
};

// This string array of delay names is coupled with the enum above.  The
// string names are declared in Fxtmu_util.cxx.
extern const char *tmuckDelayNames[] ;

// Program the digital channel trigger source and the TMU trigger mode, based
// on the specified test pin and trigger mode.  Return the trigger channel as
// an output arg.
bool set_trigger(const EV_Pgid& DiagPin, triggerMode trigger_mode,
      unsigned int trigger_index, unsigned int& tp_channel);

// result and timeout_status are output args.
bool get_result(const EV_Pgid& DiagPin,
      unsigned int trigger_index, unsigned int period_index,
      const double sim_value,
      double& result, MSD_STATUS& timeout_status, DCV::DiagCriteriaFlt& Logger);


bool report_result(int tst_number, const char *tst_name,
      const EV_Pgid& DiagPin, double result, double hilimit, double lolimit,
      double expect,
      unsigned int trigger_index,
      bool timeout_status, DCV::DiagCriteriaFlt& Logger, const char *units);

int loadFile(const char* PatFile, const char* TmgFile, const char* Sequence, DiagPinInfo& pinInfo, boolean noMker);

void dumpTMUstatus(unsigned int crate, unsigned int channel);

bool BoardHwAvailable(dcv_Boardtype BoardType);


#endif         // __FXTMU_UTIL_H_

