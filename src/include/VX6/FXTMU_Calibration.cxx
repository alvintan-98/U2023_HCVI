//**********************************************************************************************************************
//
//  Module : FXTMU_Calibration.cxx
//  Purpose: Source file for FXTMU_Calibration
//
//**********************************************************************************************************************

// IMPORT LIBRARIES ****************************************************************************************************


#if !defined(TIMECAL_HXX)
#endif

#if !defined(TIMECAL_TMU_HXX)
#include "TMU_CalValues.hxx"
#include "msd/etic/EVm_TMU.h"
#include "string.h"
#include "stdlib.h"
#include "stdio.h"
#include "timecal_Defs.hxx"
#include "VFile.hxx"
#include "diagCriteria.hxx"
#include "breakInTest.hxx"
#include "include/RunTimeData.hxx"
#include "breakOnFail.hxx"
#include "tm_globals.h"
#include "include/rtts_stubs.h"
#endif

#if !defined(TIMECAL_DATA_HXX)
#endif

#if !defined(VFILE_HXX)
#endif

#if !defined(EVM_TMU_HXX)
#endif

#ifndef verilogSim_hxx
#include <verilogSim.hxx>
#endif

#ifndef DIAGUTIL_HXX
#endif


#if !defined(_FXTMU_CALIBRATION_HXX_)
#include "FXTMU_Calibration.hxx"   // located at /vobs/src/include/FX1
#endif

#if !defined(_DCV_INITIALIZATION_HXX_)
#include "DcvInitialization.hxx"   // located at /vobs/src/include/{FX1,DNT,VX4}
#endif

#ifndef EVM_ITERATOR_H
#include "EVm_Iterator.h"
#endif

//#include "Pca9501.h"
//#include "Pca9501.cpp"
#include "Pca9501.h"
//#include "Chicklet.cpp"
#include "InitTester.h"
#include "evIterator.hxx"

    // Delete when IDrivers.h correctly includes these
#include "Ovi/OviIDriver.h"

#if !defined(_TMUUTIL_HXX_)
#include "TmuUtil.hxx"
#endif
#include "support_lib/include/xs/XS_Utilities.h" // For XS_VerifyPinGroup
#include "UnisonDiag.h"

using namespace DCV;

// copied from tmuChecker.h
//#define GETTMUCRATE(tmpPin) ((tmpPin.GetTCNum() - 1)/FXTMU_TOTAL_INPUTS_PER_BOARD)
//#define GETTMUSLOT(tmpPin)  (17 + 32*GETTMUCRATE(tmpPin))
#define GETOVISLOT(tmpPin)  ( 2 + 32*GETTMUCRATE(tmpPin))

// Return crate for a given pin.  0 <= crate <= 3
static int GETTMUCRATE(EV_Pgid const pgid)
{
	// diags are single-site
	utl_PinSRec srec = UTL_GetPinRecFromPgid(pgid, SITE_1);
	int const slot = srec.GetBoardSlot();
	int const crate = slot / 32 ;
	return crate;
}

// Return tester slot for a given pin.  0 <= slot <= 128
static int GETTMUSLOT(EV_Pgid const pgid)
{
	// diags are single-site
	utl_PinSRec srec = UTL_GetPinRecFromPgid(pgid, SITE_1);
	int const slot = srec.GetBoardSlot();
	return slot;
}

//#define PARALLEL_CAL   (1)
#undef PARALLEL_CAL

static bool ShmooOnFailFlag;
static bool GenerateCSVFlag;
DiagCriteriaFlt *criteriaFloat;
DiagCriteriaInt *criteriaInt;
bool DebugOutput;
static unsigned int averaging;
static double g_ovi_level;
static unsigned int g_crate;

////////////////////////////////////////////////////////////
// Globals set in wrapper function, to control debug output
unsigned int g_debug_retry_invert            = 0; // 0 = no retries
unsigned int g_debug_retry_calpoint          = 0; // 0 = no retries
bool         g_debug_enable_ovi_measure      = false;
bool         g_debug_enable_regDump          = false;
bool         g_debug_enable_levelSearchDump  = false;
////////////////////////////////////////////////////////////

const unsigned int STD_DELAY = 3;   // milliseconds

enum
{
   Comp_Start,
   Comp_Stop,
   Comp_Count
};

//
// Datalog test IDs are these assigned values plus the range index. The
// different ranges have different limits so they need discrete test IDs.
// We have also reserved 2048 low-order values (11 LSBs) for the datalogger
// to insert slot & channel data when the "unique test ID" feature is enabled.
// This should be sufficient for either FXTMU or QTMU in a 4-crate system:
// 128 slots * 12 channels (inputs) per slot.
// Any changes here also updates to /vobs/src/diags/reporting/diagRegistry.hxx.
//
// Example:
// When datalogging "characterize level" (aka verify level), the base test id
// == 120,000,000 decimal, plus an offset for range, filter, comparator,
// etc:  4000 <= offset <= 17,972,000.  This leaves the low-order bits always
// available for use by the datalogger, and the largest test ID will never
// exceed 32 bits.
//
// Feature Usage:
// setenv UniqueTestIDMode <value>
// where value is a number from 1 to 4:
//    1:  add offset = (slot-1) * channelsPerSlot) + channel
//    2:  no slot / channel offset (legacy behavior)
//    3:  add offset = channel
//    4:  add offset = slot

enum DlogTestIDs
{
   _TIMING_CAL         =   40000000, // reserved for TMU timing cal, not
                                     // used by direct path DC cal.
   CHARPOINT           = 100000000, // Verify cal point
   CHAR_LEVEL          = 120000000, // Verify level value
   CHAR_HYST           = 140000000, // Verify hysteresis value
   TRIM_SETTING        = 180000000, // Trimpot
   TRIM_OVERSHOOT      = 200000000, //
   TRIM_CHAR_OVERSHOOT = 220000000, // Verify trimpot overshoot
   LEVEL_CALPOINT      = 260000000, // Calibration level cal point
   LEVEL_GAIN          = 280000000, // Calibration level gain
   LEVEL_OFFSET        = 300000000, // Calibration level offset
   HYST_CALPOINT       = 340000000, // Calibration hyst calpoint
   HYST_GAIN           = 360000000, // Calibration hyst gain
   HYST_OFFSET         = 380000000, // Calibration hyst offset
   OVI_CAL_TEST        = 390000000  // OVI cal check
};

static void SetTestID(int baseID, int comparator, int range, int filter,
   int hyst, int calpoint_idx, int invert
)
{
  // There are 2 possible inverts, 2 comparators, 5 hyst points (for
  // characterize), 4 ranges, 4 filters, and 5 calpoints (for characterize).
  // In decimal, this results in offsets ranging from 0 to 17,972,000 ,
  // after reserving 11 bits for the datalogger, and including some "gaps" in
  // the sequence to improve readability.
  int ID = baseID
         +       4000 * invert          // 1 bit   (0..1)
         +       8000 * comparator      // 1 bit   (0..1)
         +      20000 * filter          // 2 bits  (0..3)
         +     100000 * range           // 2 bits  (0..3)
         +     400000 * calpoint_idx    // 3 bits  (0..4)
         +    4000000 * hyst ;          // 3 bits  (0..4)

  criteriaFloat->setTestID(ID);

} // end SetTestID()


//
// These arrays map trigger channels to their corresponding signal inputs and vice versa
   // The signal names are defined in
   // /vobs/ltx_mtp/evx_include/tester_resource.h.  Note that the ordering of
   // input enum's is _not_ the same as for QTMU.
   // Signals are always mapped to the same signal (identity relationship).
   // Triggers are mapped to their corresponding (same TMU chan) signal(s).
   //            BJW, 2007-04-25.
//static const int signalMap[FXTMU_TOTAL_INPUTS_PER_TESTER] = {
   // index:  FXTMU1_A, FXTMU1_B, FXTMU1_TRIG,
   //         FXTMU2_A, FXTMU2_B, FXTMU2_TRIG,
   //         FXTMU3_A, FXTMU3_B, FXTMU3_TRIG,
   //         FXTMU4_A, FXTMU4_B, FXTMU4_TRIG,
   // map:
   //         FXTMU1_A,   FXTMU1_B, FXTMU1_A,
   //         FXTMU2_A,   FXTMU2_B, FXTMU2_A,
   //         FXTMU3_A,   FXTMU3_B, FXTMU3_A,
   //         FXTMU4_A,   FXTMU4_B, FXTMU4_A
   //};
static EV_Pgid pgidSignalMap[FXTMU_TOTAL_INPUTS_PER_TESTER];

   // Triggers are always mapped to the same trigger (identity relationship).
   // Signals are mapped to their corresponding (same TMU chan) trigger.
   //            BJW, 2007-04-25.
//static const int triggerMap[FXTMU_TOTAL_INPUTS_PER_TESTER] = {
   // index:  FXTMU1_A,    FXTMU1_B,    FXTMU1_TRIG,
   //         FXTMU2_A,    FXTMU2_B,    FXTMU2_TRIG,
   //         FXTMU3_A,    FXTMU3_B,    FXTMU3_TRIG,
   //         FXTMU4_A,    FXTMU4_B,    FXTMU4_TRIG,
   // map:
   //         FXTMU1_TRIG, FXTMU1_TRIG, FXTMU1_TRIG,
   //         FXTMU2_TRIG, FXTMU2_TRIG, FXTMU2_TRIG,
   //         FXTMU3_TRIG, FXTMU3_TRIG, FXTMU3_TRIG,
   //         FXTMU4_TRIG, FXTMU4_TRIG, FXTMU4_TRIG
   //};
static EV_Pgid pgidTriggerMap[FXTMU_TOTAL_INPUTS_PER_TESTER];

// Pulse widths used in AC Compensation cal / vrf.
// To get a square wave, make the pulse width an integer multiple of 60 nsec
// (2 * the self-test generator's hardware LSB).
const double pulse_widths[2] = { 6e-6, 50.04e-6 };

static const int Range_Count = 4;  // Direct Path, Indirect Path, 25V range, 100v range
static const int Filter_Count = 5; // FilterNone, Filter100KHz, Filter1MHz, Filter10MHz, FilterOpen, FilterNotSpecified
// Text strings used for generating output messages
static const char *filterNames[Filter_Count] = { "No Filt", "Filt100KHz", "Filt1MHz", "Filt10MHz", ""};
static const char *invertNames[2] = { "invert", "non-invert" };
static const char *comparatorNames[Comp_Count] = { "CompStart", "CompStop" };
static const char *rangeNames[Range_Count] = { "Direct", "Indirect", "-5,+25", "-15,+100" };

// max possible Vol/Voh/Vtrig settings in each range
const double range_max[Range_Count] = {2.8, 2.8,
   FXTMU_MAX_BUFFERED_PATH_25V_VOLTAGE, FXTMU_MAX_BUFFERED_PATH_100V_VOLTAGE};
const double range_min[Range_Count] = {-2.8, -2.8,
   FXTMU_MIN_BUFFERED_PATH_25V_VOLTAGE, FXTMU_MIN_BUFFERED_PATH_100V_VOLTAGE};

// This array maps inputs to their FXTMU channels (each channel has 3 inputs:
// start, stop, trigger).  I don't know why we need the "null" first array
// element, so I removed it.   BJW.
static const char *inputNames[FXTMU_TOTAL_INPUTS_PER_TESTER] = {
   "FXTMU1_A", "FXTMU1_B", "FXTMU1_TRIG",
   "FXTMU2_A", "FXTMU2_B", "FXTMU2_TRIG",
   "FXTMU3_A", "FXTMU3_B", "FXTMU3_TRIG",
   "FXTMU4_A", "FXTMU4_B", "FXTMU4_TRIG"
};

// constants used for datalog limits
//
// I took it upon myself to tighten the limits for calibration only (not
// verify) on 2007-06-26.
// SPR 121553:  loosen limits to improve Cpk
const double hysteresis_gain_min = 0.30;
const double hysteresis_gain_max = 1.5;
const double hysteresis_offset_min[Range_Count] = { -.2, -.2, -2, -8 };
const double hysteresis_offset_max[Range_Count] = { .2, .2, 2, 8 };
const double level_gain_min = .75;
const double level_gain_max = 1.5;
const double level_offset_min[Range_Count] = { -.25, -.25, -2.5, -10 };
const double level_offset_max[Range_Count] = { .25, .25, 2.5, 10};
const double trimpot_setting_min = 1;
const double trimpot_setting_max = 254;

// max possible hysteresis settings in each range
const double hyst_max[Range_Count] = { 0.1, 0.1, 0.5, 2.0 };

// Use 50% of range as the default hysteresis setting.
const double defaultHyst[Range_Count] = { .05, .05, 0.25, 1.0 };

// Target values for the datalogger
const double target_LevelGain  [Range_Count] = { .90, .90,  0.97, 0.97};
const double target_HystGain   [Range_Count] = { .91, .91,  0.97, 0.97};
const double target_LevelOffset[Range_Count] = { .00, .00,  0.00, 0.0 };
const double target_HystOffset [Range_Count] = { .05, .05,  0.00, 0.0 };

// Relax the pass/fail limits, per instructions from Kevin Dowty, 2007-06-25.
const double characterize_min[Range_Count] = { -.06, -.06, -.5, -2 };
const double characterize_max[Range_Count] = { .06, .06, .5, 2 };
const double characterize_hyst_min[Range_Count] = { -.025, -.025, -.2, -.8 };
const double characterize_hyst_max[Range_Count] = { .025, .025, .2, .8 };
// This number is 1% of the self test pulse being measured in AC Compensation cal.
// The design goal was less than 1% overshoot / undershoot
const double trimpot_overshoot_max[Range_Count] = { 0, 0, .14, .36 };
const double trimpot_overshoot_min[Range_Count] = { 0, 0, -.14, -.36 };
const int OVI_CHAN = 2;

// Min and max boundaries of the search range,
// It takes into account both the limits of the
// tmu hardware and also the OVI being used as
// the voltage reference.
static const double OVI_MIN = -16;
static const double OVI_MAX = 16;
static const double CHICKLET_MIN_VOLTAGE = 0;
static const double CHICKLET_MAX_VOLTAGE = 2.8;
static const double signal_search_max[Range_Count] = {
    CHICKLET_MAX_VOLTAGE, CHICKLET_MAX_VOLTAGE,
    OVI_MAX, OVI_MAX };
static const double signal_search_min[Range_Count] = {
    CHICKLET_MIN_VOLTAGE, CHICKLET_MIN_VOLTAGE,
    FXTMU_MIN_BUFFERED_PATH_25V_VOLTAGE, FXTMU_MIN_BUFFERED_PATH_100V_VOLTAGE };

static void LevelShmoo (int slot, const EV_Pgid& pgid, bool useSelfTest, int comparator, double min, double max, double increment);

BreakOnFail *FXTMUbreakOnFail;
BreakInTest *FXTMUbreakInTest;

static const EV_Pgid *TestPins;	// Test pins group pointer

// FXTMU Driver Stub functions.   BJW, 2007-mar-16
// -------------------------------------------------------------------


// -------------------------------------------------------------------

inline bool isTriggerInput(int input) {
// return (input == FXTMU1_TRIG || input == FXTMU2_TRIG ||
//         input == FXTMU3_TRIG || input == FXTMU4_TRIG);
   return (input == 3 || input == 6 || input == 9 || input == 12);
};

inline bool isAInput(int input) {
// return (input == FXTMU1_A || input == FXTMU2_A ||
//         input == FXTMU3_A || input == FXTMU4_A);
   return (input == 1 || input == 4 || input == 7 || input == 10);
}

inline bool isBInput(int input) {
// return (input == FXTMU1_B || input == FXTMU2_B ||
//         input == FXTMU3_B || input == FXTMU4_B);
   return (input == 2 || input == 5 || input == 8 || input == 11);
}

// convert a tester-wide TMU input number into a board-relative, one-based
// input number for datalogging purposes.
//       0 <= zbInput <= 11
//       1 <= return value <= 3
inline int boardChan(unsigned int zbInput)
{
   MYASSERT(FXTMU_TOTAL_INPUTS_PER_CHANNEL == 3 );
   int retval = (((zbInput) % FXTMU_TOTAL_INPUTS_PER_CHANNEL) + 1);
   return retval;
}

// Utility function to convert an input in seconds to an integer number of
// ticks for the TMU self-test waveform clock.  1 tick = 30 nsec.
// Rounds to a multiple of 30nSec
static inline unsigned int sec2tix(double seconds)
{
   return( static_cast<unsigned int>((seconds / 30.0E-09) + 0.5));
}

//----------------------------------------------------------
//   getChickletSlot()
//----------------------------------------------------------
// Maps the backplane instSlot to a loadboard chickletSlot.
// Mapping is 1:1 on a CX, LX, MX, or EX.
// MX20c mapping is different because it uses the CX loadboard
// Map comes from the Mx20c section of EX_hardware.pdf,
// e.g. the first 2 columns in table 5.1.
//----------------------------------------------------------
static int mx20c_chicklet_slots[22] = {
  /* [    0 ] */  0,             // 0 is not a legal instrument slot
  /* [ 1..3 ] */  1,  2,  3,
  /* [ 4..6 ] */  6,  7,  8,
  /* [ 7..9 ] */ 14, 15, 16,
  /* [10..12] */ 19, 20, 21,
  /* [13..15] */  4,  5,  9,
  /* [16..18] */ 10, 11, 12,
  /* [19..21] */ 13, 17, 18
};

unsigned int getChickletSlot(unsigned int instSlot)
{
  unsigned int chickletSlot = instSlot;

  SYS_TYPE sysType = StiIDriver::GetSysType();
  if ((sysType == SYS_MX20C) && (instSlot <= 21)) {
     chickletSlot = mx20c_chicklet_slots[instSlot];
  }

  return(chickletSlot);

} // end getChickletSlot()


//
// return true if universal loadboard is properly installed with the
// connect check chicklet. Also close relays to connect ovi to qtmu.
static bool chickletPresent(int instSlot)
{
   DcvInitialization  DcvInit;

   int rval = 0;
   bool bStatus;
   const char *FXTMP_CHICKLET_PART_NUMBER_STRING="956-1122-xx";
   const char *SUPPORTED_LB[] = {
      "974-1164-xx", /* EX, MX, LX - UILBII */
      "974-0296-xx", /* EX, MX, LX */
      "974-1015-01",
      "974-1016-01",
      "974-0076-xx", /* DX */
      "974-1064-xx", /* CX, MX20C */
      NULL
   };
   unsigned char chickletCmd = 0x3F; // control lines for connecting force and sense from the analog bus
                                     // are bits 6 & 7. Logic is inverted, so 0 turns on those connections.
   const int LB_SLOT = 0;            // slot number for chicklet class that refers to the loadboard itself
   StiFlashHeader chickletHeader, lbHeader;
   char loadboardID[80], chickletID[80];
   int idx;

   // Read loadboard ID
   char     partnum[64];
   UINT     uiVersion; // not used
   bStatus = DcvInit.Dcv_Loadboard_ReadId(partnum, uiVersion);
   if (bStatus == false) {
      printf ("Error: Could not read loadboard EEPROM\n");
      return false;
   }
   snprintf (loadboardID, sizeof(loadboardID), "%s", partnum);
   if (DebugOutput)
     printf ("loadboardID = %s\n", loadboardID);
   for (idx = 0; SUPPORTED_LB[idx]  != NULL; idx++)
      if (!strncmp (SUPPORTED_LB[idx], loadboardID, 9))
         break;

   // Check to see that loadboard ID is legal
   if (!SUPPORTED_LB[idx])
   {
      printf ("Error: Loadboard %s is not supported for this application\n", loadboardID);
      return false;
   }

   UINT chickletSlot = getChickletSlot(instSlot);
   if (DebugOutput)
     printf ("chickletSlot= %d\n", chickletSlot);

   int  iVersion;
   bool isTmuChicklet;
   bStatus = DcvInit.Dcv_Chicklet_ReadId(
         chickletSlot, partnum, iVersion, isTmuChicklet);
   snprintf (chickletID, sizeof(chickletID), "%s-%d", partnum, iVersion);
   if (DebugOutput)
     printf ("chickletID  = %s\n", chickletID);
   if (!getenv("ev_TMUcalUseAnyChicklet")) {
      if (strncmp (chickletID, FXTMP_CHICKLET_PART_NUMBER_STRING, 9)) { // Check chicklet ID to see that it is legal
         printf ("Error: Correct chicklet not found in universal loadboard slot %d. Expected %s, read %s\n",
                 chickletSlot, FXTMP_CHICKLET_PART_NUMBER_STRING, chickletID);
         return false;
      }
   }

   // Set (close) relays for this chickletSlot
   // 0x6E = bits A4 and A2 low on PCA9501
   //DcvChicklet::SetPort(chickletSlot, 0x6F & ~(1<<IO_BIT_4));
   DcvChicklet::SetPort(chickletSlot, 0x6E );

   // Open relays for all other slots (each slot on the Universal loadboard has
   // a chicklet).
   for (int slotIdx = 0; slotIdx < 128; slotIdx++)
   {
#if 0
     if (chickletSlot != slotIdx) continue; // TBD Make this work
      unsigned char dummy;
      //Chicklet chicklet(chickletSlot);
      //chicklet.SetWorkingSlot(LB_SLOT);
      //chicklet.ReadPort(&dummy);         // dummy ready to work around a bug in the chicklet class
      //chicklet.WritePort(IO_BIT_4, OFF); // connect ovi force and sense from loadboard to cShicklet
      DcvChicklet::SetPort(chickletSlot, 0xFE & ~(1<<IO_BIT_4));
      //chicklet.SetWorkingSlot(slotIdx);
      chicklet.WritePort((chickletSlot == slotIdx) ? chickletCmd : (unsigned char)0xFF);

      StiIDriver::WaitmSec(1);
#endif
   }
   StiIDriver::WaitmSec(1);

   return true;
}

// Print failure codes coming from the driver. These should only happen on coding errors, so hopefully
// a user will never see it.
inline void printDriverFail (const char *functionName) {
   // According to K. Graham,there's no stored failure code in the EVm_*
   // drivers, so I can't display it here.  You have to check the MSD_STATUS
   // value after each driver call.
   //                                      -- BJW, 2007-03-20
   printf ("%s: driver call failed. \n", functionName );
}

static inline MSD_TMU_LEVEL_DAC GetDAC (int input, int comparator)
{
  if (isAInput(input))
    return ((comparator == Comp_Start) ? MSD_TMU_INPUT_A_START : MSD_TMU_INPUT_A_STOP);
  else if (isBInput(input))
    return ((comparator == Comp_Start) ? MSD_TMU_INPUT_B_START : MSD_TMU_INPUT_B_STOP);
  else if (isTriggerInput(input))
    return MSD_TMU_TRIGGER;
  else {
    MYASSERT(0);
    return (MSD_TMU_INVALID_DAC);
  }
}
static inline MSD_TMU_LEVEL_DAC GetHystDAC (int input, int comparator)
{
  if (isAInput(input))
    return ((comparator == Comp_Start) ? MSD_TMU_INPUT_A_START_HYST : MSD_TMU_INPUT_A_STOP_HYST);
  else if (isBInput(input))
    return ((comparator == Comp_Start) ? MSD_TMU_INPUT_B_START_HYST : MSD_TMU_INPUT_B_STOP_HYST);
  else if (isTriggerInput(input))
    return MSD_TMU_TRIGGER_HYST;
  else {
    MYASSERT(0);
    return (MSD_TMU_INVALID_DAC);
  }
}

// Make multiple samples of an OVI Current measurement and return the average.
// The caller should force voltage and gate on first.
static double OviMeasureCurrent(UINT oviSlot)
{
  const unsigned int Num_OVI_Samples = 5;
  StiVi *pOvi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
  unsigned int relay_state = 0;

  StiIDriver::WaituSec(1000);
  double measI = pOvi->MeasureAverageCurrent(oviSlot,
    OVI_CHAN, Num_OVI_Samples);

  return measI;

} // end OviMeasureCurrent()


static void regDump(unsigned int crate)
// This version is compiled for FX1-specific (e.g. as a test method)
{
   // Dump some TMBD and TMU register values for debugging purposes.
   unsigned int rdval;
   int32 errval = 0;

   if (g_debug_enable_ovi_measure)
     printf("OVI Imeas = %g\n", OviMeasureCurrent((crate*32) + 2));

   // Assume these are all "fmt128" registers:
   int fmt128 = ~(128 * crate);
   rdval = tr_read_int(TPA_0, TMINARCTL, fmt128, &errval) ;
   MYASSERT(errval == 0);
   printf("TMINARCTL = 0x%x\n", rdval);
   rdval = tr_read_int(TPA_0, TMDUTATHD, fmt128, &errval) ;
   MYASSERT(errval == 0);
   printf("TMDUTATHD = 0x%x\n", rdval);
   rdval = tr_read_int(TPA_0, TMDUTAHYA, fmt128, &errval) ;
   MYASSERT(errval == 0);
   printf("TMDUTAHYA = 0x%x\n", rdval);
   rdval = tr_read_int(TPA_0, TMDUTAHYB, fmt128, &errval) ;
   MYASSERT(errval == 0);
   printf("TMDUTAHYB = 0x%x\n", rdval);

   rdval = tr_read_int(TPA_0, TMINBRCTL, fmt128, &errval) ;
   MYASSERT(errval == 0);
   printf("TMINBRCTL = 0x%x\n", rdval);
   rdval = tr_read_int(TPA_0, TMDUTBTHD, fmt128, &errval) ;
   MYASSERT(errval == 0);
   printf("TMDUTBTHD = 0x%x\n", rdval);
   rdval = tr_read_int(TPA_0, TMDUTBHYA, fmt128, &errval) ;
   MYASSERT(errval == 0);
   printf("TMDUTBHYA = 0x%x\n", rdval);
   rdval = tr_read_int(TPA_0, TMDUTBHYB, fmt128, &errval) ;
   MYASSERT(errval == 0);
   printf("TMDUTBHYB = 0x%x\n", rdval);

   rdval = tr_read_int(TPA_0, TMTRIGRCTL, fmt128, &errval) ;
   MYASSERT(errval == 0);
   printf("TMTRIGRCTL = 0x%x\n", rdval);
   rdval = tr_read_int(TPA_0, TMDUTTRTHD, fmt128, &errval) ;
   MYASSERT(errval == 0);
   printf("TMDUTTRTHD = 0x%x\n", rdval);
   rdval = tr_read_int(TPA_0, TMDUTTRHYS, fmt128, &errval) ;
   MYASSERT(errval == 0);
   printf("TMDUTTRHYS = 0x%x\n", rdval);


   rdval = tr_read_int(TPA_0, TMMISCRCTL, fmt128, &errval) ;
   MYASSERT(errval == 0);
   printf("TMMISCRCTL = 0x%x\n", rdval);

   rdval = tr_read_int(TPA_0, TMSTSEL, fmt128, &errval) ;
   MYASSERT(errval == 0);
   printf("TMSTSEL = 0x%x\n", rdval);

   rdval = tr_read_int(TPA_0, TMSTART, fmt128, &errval) ;
   MYASSERT(errval == 0);
   printf("TMSTART = 0x%x\n", rdval);
   rdval = tr_read_int(TPA_0, TMSTOP, fmt128, &errval) ;
   MYASSERT(errval == 0);
   printf("TMSTOP = 0x%x\n", rdval);
   rdval = tr_read_int(TPA_0, TMINSTRIG1, fmt128, &errval) ;
   MYASSERT(errval == 0);
   printf("TMINSTRIG1 = 0x%x\n", rdval);

   rdval = tr_read_int(TPA_0, TMRCHADIAG, fmt128, &errval) ;
   MYASSERT(errval == 0);
   printf("TMRCHADIAG = 0x%x\n", rdval);
   rdval = tr_read_int(TPA_0, TMRCHBDIAG, fmt128, &errval) ;
   MYASSERT(errval == 0);
   printf("TMRCHBDIAG = 0x%x\n", rdval);

   rdval = tr_read_int(TPA_0, TUCH0STAT, fmt128, &errval) ;
   MYASSERT(errval == 0);
   printf("TUCH0STAT = 0x%x\n", rdval);

   rdval = tr_read_int(TPA_0, TUCH0CTRL, fmt128, &errval) ;
   MYASSERT(errval == 0);
   printf("TUCH0CTRL = 0x%x\n", rdval);

}

//
// Setup the connections and measurement parameters needed to take a measurement
static bool
connectPath (const EV_Pgid& pgid, int range, MSD_TMU_FILTER filter)
{
   unsigned int input = pgid.GetTCNum();
   // convert to zero-based input ID.
   unsigned int zbInput = input - 1;
   MYASSERT (input   <= FXTMU_TOTAL_INPUTS_PER_TESTER);
   MYASSERT (zbInput < 12);
   MYASSERT (pgid.Valid());

   bool rval = 0;

   //
   // We don't actually take a rising measurement, but it's necessary to set
   // one up to get the driver to program the DACs and set the input mux.

   unsigned int ulSamples = 1;
   // EVm_SetTMURiseTimeMeasure(const EV_Pgid& pins, const unsigned samples)
   EVm_SetTMURiseTimeMeasure(pgidSignalMap[zbInput], ulSamples);

   //
   // Use ArmTrigger for Trigger Input Calibration
   if (isTriggerInput(input)) {

      EVm_SetTMUArm(MSD_TMU_ARM_ON_DIRECT_TRIGGER,
             false,           // window_mode
             MSD_TMU_RISING_EDGE, pgidTriggerMap[zbInput],
             0.0,             // time_delay
             0);              // event_delay
   }
   //
   // Use ArmImmediate for Signal Input Calibration. This probably isn't
   // required, since we aren't actually taking a measurement
   else
   {
      EVm_SetTMUArm(MSD_TMU_ARM_IMMEDIATELY,
             false,                 // window_mode
             MSD_TMU_RISING_EDGE,   // this arg is probably a don't-care
             pgidSignalMap[zbInput],      // this arg is probably a don't-care
             0.0,                   // time_delay
             0);                    // event_delay
   }
   //
   // Why do direct and indirect paths have different API functions anyway?
   // They could have been combined.
   if (range == MSD_TMU_DIRECT_PATH || range == MSD_TMU_INDIRECT_PATH)
   {
      // Should there be an 'if' stmt before this code?
      // E.g.  if (! isTriggerInput(input)) ...

      rval |= (EVm_ConnectTMUDirectPath(pgidSignalMap[zbInput],
            filter, range_min[range], range_max[range]) != MSD_OK);
      if (isTriggerInput(input))
         rval |= (EVm_ConnectTMUDirectPath(pgidTriggerMap[zbInput],
               filter, range_min[range], range_max[range]) != MSD_OK);
   }
   else
   {
      // Should there be an 'if' stmt before this code?
      // E.g.  if (! isTriggerInput(input)) ...

      rval |= (EVm_ConnectTMUBufferedPath(pgidSignalMap[zbInput],
         filter, range_min[range], range_max[range]) != MSD_OK);
      if (isTriggerInput(input))
         rval |= (EVm_ConnectTMUBufferedPath(pgidTriggerMap[zbInput],
            filter, range_min[range], range_max[range]) != MSD_OK);
   }

   EVm_SetTMUVtrig(pgidTriggerMap[zbInput], 0.0);
   EVm_SetTMUVtrigHyst(pgidTriggerMap[zbInput], defaultHyst[range]);

   EVm_SetTMUVoh(pgidSignalMap[zbInput], 0.0);
   EVm_SetTMUVol(pgidSignalMap[zbInput], 0.0);
   EVm_SetTMUVohHyst(pgidSignalMap[zbInput], defaultHyst[range]);
   EVm_SetTMUVolHyst(pgidSignalMap[zbInput], defaultHyst[range]);

   // we should not need to call EVm_ApplyTMUSignalLevels here,
   // theortically not needed when doing EVm_TMUStart
   if (isTriggerInput(input))
      EVm_ApplyTMUTriggerLevels(pgidTriggerMap[zbInput]);
   else
      EVm_ApplyTMUSignalLevels(pgidSignalMap[zbInput]);

   StiIDriver::WaitmSec(STD_DELAY);
   // MSD_STATUS EVm_TMUStart(void)
   rval |= ((EVm_TMUStart()) != MSD_OK); // Assert conditions, switch relays, etc.
   StiIDriver::WaitmSec(STD_DELAY);

   if (rval)
      printDriverFail ("connectPath");

   return rval;
}

// SPR 124995:  Connect all tmu inputs to the cal bus to create an extra load,
// which minimizes overshoot from the self test generator.  As currently
// written, this connects all TMU pins in the tester, not just on a single
// board.
static bool
connectAllInputsToSelfTest(int range, MSD_TMU_FILTER filter)
{

   bool rval = 0;
   EV_Pgid         AllConfiguredPins((TestPins == NULL) ? (EV_Pgid::NameToPin("ALL_FXTMU")) : *TestPins);
   XS_VerifyPinGroup(AllConfiguredPins);
   evPinIterator   pinLoop(AllConfiguredPins);
   pinLoop.Start();
   for (EV_Pgid pgid = pinLoop.Next(); pinLoop.Done() == false; pgid = pinLoop.Next())
   {
      myassert (pgid.Valid());
      rval |= connectPath (pgid, range, filter);
   }  // for pgid

   if (rval) {
      printDriverFail ("connectAllInputsToSelfTest");
   }

   return rval;
}

// SPR 124995:  set all "neighboring" inputs to out of the way levels, so the
// comparators do not switch while the channel under test is being calibrated.
static bool setQuietLevels(double level, double hyst)
{

   bool rval = 0;
   EV_Pgid         AllConfiguredPins((TestPins == NULL) ? (EV_Pgid::NameToPin("ALL_FXTMU")) : *TestPins);
   XS_VerifyPinGroup(AllConfiguredPins);
   evPinIterator   pinLoop(AllConfiguredPins);
   pinLoop.Start();
   for (EV_Pgid pgid = pinLoop.Next(); pinLoop.Done() == false; pgid = pinLoop.Next())
   {
      myassert (pgid.Valid());
      unsigned int input = pgid.GetTCNum();

      // program test level into comparator
      if (isTriggerInput(input)) {
         EVm_SetTMUVtrig (pgid, level);
         EVm_SetTMUVtrigHyst (pgid, hyst);
         EVm_ApplyTMUTriggerLevels(pgid);
      }
      else
      {
         EVm_SetTMUVoh (pgid, level);
         EVm_SetTMUVol (pgid, level);
         EVm_SetTMUVohHyst (pgid, hyst);
         EVm_SetTMUVolHyst (pgid, hyst);
         EVm_ApplyTMUSignalLevels(pgid);
      }
      StiIDriver::WaitmSec(STD_DELAY);

   }  // for pgid

   if (rval) {
      printDriverFail ("setQuietLevels");
   }

   return rval;
}



//
// Get the current state of the comparators. Note that which comparator
// you are actually looking at will be determined by the input mux. Take care
// how it is set up.
static bool getComparatorStatus (int input, int comparator)
{

   ev_multi_int32 state;
   int iState;
   bool rval = false;
   ev_SiteInfo sites( MSDGetSiteInfo(MSD_ACTIVE_SITES) );
   ev_SiteIterator sIter (sites );

   // convert to zero-based input ID.
   unsigned int zbInput = input - 1;
   MYASSERT (input   <= FXTMU_TOTAL_INPUTS_PER_TESTER);
   MYASSERT (zbInput < 12);

   // The input arg should be simply pgid, not a re-mapped pgid.  However, it
   // doesn't really matter, because EVm_ReadTMUComparatorState() returns the
   // state of all three comparators for the selected TMU.
   rval |= (EVm_ReadTMUComparatorState(pgidSignalMap[zbInput], state) != MSD_OK);
   // always single-site for diags
   int site = sIter.Start();
   {
      iState = state.GetValue(site);   // site number
      iState = iState >> 4;
      if (getenv("ev_TMUinvertComp") != 0) {
         iState = ~iState;   // Temporary -- due to missing ECO rework
      }

   }

   if (rval)
      printDriverFail ("getComparatorStatus");

   if (isTriggerInput(input)) {
      return (iState & 0x1);
   }
   if (comparator == Comp_Start) {
      return (iState & 0x2);
   }
   if (comparator == Comp_Stop) {
      return (iState & 0x4);
   }
   return rval;
}

//
// Set the OVI to Max (or Min for a falling edge), then set the OVI to the reference level.
// We do this to be sure to reset the hysteresis level.
static void
setupOVISequence(int slot, const char *name, int range, double level, int rising, int pulse_count = 1)
{
   double max_ovi[Range_Count] = {3.1, 3.1, 16,  16}; // Range of the OVI is +/-16V, but we don't want to send
   double min_ovi[Range_Count] = {-.3, -.3, -6, -16}; // 16V into the direct path.
   int oviSlot = OviSlotForCageSlot(slot);            // Find the OVI in the same cage as the QTMU
   // Increase wait time, because slower rise times were observed (deduced) on FXTMP, as
   // compared to QTMU.
   const int wait = 200;
   double reset_level = (!rising) ? max_ovi[range] : min_ovi[range];

#if PARALLEL_CAL
   // 150 mA -- because there are 2 termination resistors in the circuit
   double Ilimit = 150.0e-3;
#else
   double Ilimit = 100.0e-3;   // 100 mA
#endif

   // Select the lowest Voltage range which can handle
   // both voltages without range switching
   // (as opposed to 2 separate autorange decisions).
   double maxVoltage = fabs(level);
   if (fabs(reset_level) > maxVoltage)
     maxVoltage = fabs(reset_level);
   VI_RANGES vRange = ViFindVRangeEnum(oviSlot, maxVoltage);
   // double vRangeValue = ViGetRangeValue(vRange);
   // printf("Selected vRange = %gV for %gV to %gV swing\n",
   //   vRangeValue, reset_level, level);

   //
   // Record OVI sequenceXS
   StiIDriver::ClearSequencer();
   StiIDriver::StartSequenceRecording(name);
   for (int counter = 0; counter < pulse_count; counter++)
   {
       // Increase Ilimit, because current limiting was observed on FXTMP in
       // the 25V and 100V ranges.   BJW, 2007-06-11.
      ViSetVoltage(oviSlot, OVI_CHAN, reset_level,
        Ilimit, -1*Ilimit, VI_RANGE_16V, VI_RANGE_AUTO, VI_BAND_DEFAULT);
      StiIDriver::WaituSec(wait);
      ViSetVoltage(oviSlot, OVI_CHAN, level,
        Ilimit, -1*Ilimit, VI_RANGE_16V, VI_RANGE_AUTO, VI_BAND_DEFAULT);
      StiIDriver::WaituSec(wait);
   }

   g_ovi_level = level;

   StiIDriver::EndSequenceRecording();
}
//
// run an OVI sequence to trip the compare hysteresis from the right
// direction, then read the comparator output.
static int
getCompStatus(int input, int comparator)
{
   bool rval = false;
   // convert to zero-based input ID.
   unsigned int zbInput = input - 1;
   MYASSERT (input   <= FXTMU_TOTAL_INPUTS_PER_TESTER);
   MYASSERT (zbInput < 12);

   // SPR 132308:  Force all bus writes to flush before starting the SBI
   // sequencer.  This ensures that the TMU measurement starts before the OVI
   // sequence starts, and also avoids bus access violations.
   int error_code;
   int *errptr = &error_code;
   int dummy_rd = tr_read_int(TPA_0, TSTCA, ~0, errptr);

   StiIDriver::StartSequence("TMU_Pulse");
   StiIDriver::WaitForSequencer();
   StiIDriver::AbortSequence();
#if 0
   double Vmeas = OviMeasureVoltage((g_crate*32 + 2));
   if ((fabs(Vmeas) > fabs(g_ovi_level*1.02)) ||
       (fabs(Vmeas) < fabs(g_ovi_level*0.98)))
   {
      printf("Warning:  OVI Voltage out of range!  Is %g, expect = %g\n",
            Vmeas, g_ovi_level);
   }
#endif

   return (getComparatorStatus (input, comparator) ? 1 : 0);
}

// Initialize the dynamic signal map and trigger map.  They have the same
// mappings as the static maps (e.g. see signalMap[]), but since they are of
// type EV_Pgid, they must be initialized at run time.
static void initSignalMap(void)
{
   // A and B pins are signal inputs.  T pins are trigger inputs.
   // Configured pins refer to pins installed in the testhead (or sim).
   // Otherwise, without "configured," it refers to all possible pins (a
   // maximum configuration).
   EV_Pgid         AllPins(EV_Pgid::NameToPin("ALL_FXTMU"));
   XS_VerifyPinGroup(AllPins);

   evPinIterator   pinLoop(AllPins);
   EV_Pgid         pin;
   EV_Pgid         previous_A_pin;
   unsigned int    i, input, zbInput;

   // Initialize the "previous" pin cache.
   previous_A_pin = pinLoop.Next();

   // Fill the signal and trigger maps
   pinLoop.Start();
   for (i = 0, pin = pinLoop.Next(); pinLoop.Done() == false;
       pin = pinLoop.Next(), i++) {
       input = pin.GetTCNum();
       zbInput = input - 1;
       MYASSERT( i < FXTMU_TOTAL_INPUTS_PER_TESTER );
       MYASSERT( zbInput < FXTMU_TOTAL_INPUTS_PER_TESTER );
	   if (isTriggerInput(input)) {
           pgidSignalMap[zbInput] = previous_A_pin;
           pgidTriggerMap[zbInput-2] = pin;
           pgidTriggerMap[zbInput-1] = pin;
           pgidTriggerMap[zbInput] = pin;
	   }
	   else {
           pgidSignalMap[zbInput] = pin;
		   if (isAInput(input))
			   previous_A_pin = pin;
       }
   }

   // Print out the maps for debugging purposes.
   if (DebugOutput) {
      printf("Signal Map:  ");
      for (i=0; i<FXTMU_TOTAL_INPUTS_PER_TESTER; i++) {
         printf("%s  ", EV_Pgid::PgidToName(pgidSignalMap[i]) );
      }
      printf("\n");
      printf("Trigger Map:  ");
      for (i=0; i<FXTMU_TOTAL_INPUTS_PER_TESTER; i++) {
         printf("%s  ", EV_Pgid::PgidToName(pgidTriggerMap[i]) );
      }
      printf("\n");
   }

}

//
// Start a measurement and test to see if it completed
static int
getTMUMeasured(unsigned int input, int wait_count)
{
   ev_multi_int32 done = 0;
   int iDone = 0;
   int counter = 0;
   bool rval = 0;
   ev_SiteInfo sites( MSDGetSiteInfo(MSD_ACTIVE_SITES) );
   ev_SiteIterator sIter (sites );

   // convert to zero-based input ID.
   unsigned int zbInput = input - 1;
   MYASSERT (input   <= FXTMU_TOTAL_INPUTS_PER_TESTER);
   MYASSERT (zbInput < 12);

   if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE; // detect reset

   // Do the TMU measurement. We don't care about the results, only if a
   // measurement was successfully taken. A successful measurement
   // indicates the comparator was in the passing range.  The
   // success/failure of the measurement is the basis of binary search.
   // And, since no levels / muxes have changed, no post-start delay is
   // necessary.  The only purpose here is to clear the "done" flag for
   // multiple votes.
   rval |= ((EVm_TMUStart()) != MSD_OK);
   //StiIDriver::WaitmSec(STD_DELAY);
   FXTMUbreakInTest->now("Break before getting TMU Measurement");

   // Read TMU Result
   while (!iDone && counter++ < wait_count)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return false;
      if (diagUseHW()) {
         if (isTriggerInput(input)) {
            // functions EVm_ConnectTMUBufferedPath and
            // EVm_TMUMeasurementStatus are not available yet, AND also not in
            // Son Tran's initial spec document.
            rval |= (EVm_TMUTriggerStatus (pgidSignalMap[zbInput], done) != MSD_OK);
            // always single-site for diags
            int site = sIter.Start();
            {
               iDone = done.GetValue(site);   // site number
            }

         }
         else {   // is not a trigger input
            float timeout = 0.00001;   // seconds??
            MSD_STATUS sts = EVm_TMUWait(timeout);
            switch (sts) {
            case MSD_OK:
               iDone = 1;
               break;
            case MSD_TIMEOUT:
               break;
            default:
               rval |= sts;
               break;
            }
         }
      }
      else {
         // simulation
         iDone = 1;
      }
      StiIDriver::WaituSec(1);
   }
   if (rval)
      printDriverFail ("getTMUMeasured");

   return ((iDone) ? 1 : 0); // return pass / failed result
}


// A file global array used to record & dump level search results upon request.
// 64 is many more entries than needed for a binary search.
typedef struct search_record_t_type {
   static const unsigned int max_recs = 64;
   unsigned int vote_record[max_recs];
   double       value_record[max_recs];
   unsigned int search_length;
} search_record_t;

// The "first" search is for the older data; second is for the newer data.
static search_record_t  first_search;
static search_record_t  second_search;

// These are for use with the parallel (two-input) level search.
static search_record_t  Afirst_search;
static search_record_t  Bfirst_search;
static search_record_t  Asecond_search;
static search_record_t  Bsecond_search;

static void dumpLevelSearch(void)
{
   printf("First level search record:  \n");
   MYASSERT(first_search.search_length <= first_search.max_recs);
   for (unsigned int j=0; j<first_search.search_length; j++) {
      printf("%8d ", first_search.vote_record[j]);
   }
   printf("\n");
   for (unsigned int j=0; j<first_search.search_length; j++) {
      printf("%8g ", first_search.value_record[j]);
   }
   printf("\n");

   printf("Second level search record:  \n");
   MYASSERT(second_search.search_length <= second_search.max_recs);
   for (unsigned int j=0; j<second_search.search_length; j++) {
      printf("%8d ", second_search.vote_record[j]);
   }
   printf("\n");
   for (unsigned int j=0; j<second_search.search_length; j++) {
      printf("%8g ", second_search.value_record[j]);
   }
   printf("\n");

}


// Level search convergence limits appropriate for each voltage range.
static const double convergeLimits[Range_Count] = {
     342E-6,  // direct   (+/- 2.8V)    1/4 LSB
     342E-6,  // indirect  (+/- 2.8V)   1/4 LSB
    1.83E-3,  //  -5 ...  +25V   1/4 LSB
    7.00E-3,  // -15 ... +100V   1/4 LSB

};

//
// Binary search a comparator to find the transition between successful measurements and failed measurements.
// This will be the level to which we have programmed out OVI pulse, so the comparator level ends up the
// same as the OVI reference level.
// TODO:  enhance this to work in simulation.
static bool
level_search (const EV_Pgid& pgid, int comparator, int range, int invert, double ref_level,
              bool useSelfTest, double high_limit, double low_limit, double &midpoint, int wait_count = 10)
{
   const double ConvergeLimit = convergeLimits[range];
   double high = high_limit, low = low_limit;
   int rval = 0;
   //const int averaging = 5; // This is now assigned in ::Execute
   // SPR148340: No need to always collect 5 votes.
   // Stop voting when somebody wins
   // (e.g. for averaging=5, 3 votes is always enough to win)
   int pass_votes(0);
   int fail_votes(0);
   int votes_needed_to_win = (averaging+1)/2;

   unsigned int input = pgid.GetTCNum();
   MYASSERT (input   <= FXTMU_TOTAL_INPUTS_PER_TESTER);
   MYASSERT (pgid.Valid());
   MYASSERT (range < Range_Count);
   MYASSERT (comparator < Comp_Count);
   //TODO:  make this assert work with both hi & lo level search in AC compensation cal.
   //assert (low_limit < high_limit);

   // Copy the more recent search record into the first_search (older) record.
   memcpy(&first_search, &second_search, sizeof (first_search));

   second_search.search_length = 0;   // search loop iteration count

   while (fabs (high - low) > ConvergeLimit)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return FALSE; // detect reset

      midpoint = (high + low) / 2.0;                                // test level for this iteration of search
      //TODO: make these asserts work with both hi & lo level search in AC compensation cal.
      //MYASSERT (midpoint < high_limit);
      //MYASSERT (midpoint > low_limit);

      //
      // program test level into comparator
      if (isTriggerInput(input)) {
         EVm_SetTMUVtrig (pgid, midpoint);
         EVm_ApplyTMUTriggerLevels(pgid);
      }
      else
      {
         EVm_SetTMUVoh (pgid, midpoint);
         EVm_SetTMUVol (pgid, midpoint);
         EVm_ApplyTMUSignalLevels(pgid);
      }
      StiIDriver::WaitmSec(STD_DELAY);

      // Do the TMU measurement. We don't care about the results, only if a
      // measurement was successfully taken. A successful measurement
      // indicates the comparator was in the passing range.  The
      // success/failure of the measurement is the basis of binary search.
      rval |= ((EVm_TMUStart()) != MSD_OK); // Asserts Voh/Vol levels
      //StiIDriver::WaitmSec(STD_DELAY);

      fail_votes = 0;
      bool failed_measurement(false);
      for (int total_votes = 1; true; total_votes++)
      {
         if (useSelfTest) {
            fail_votes += getTMUMeasured(input, wait_count);
         }
         else {
            fail_votes += getCompStatus(input, comparator);
         }
         pass_votes = total_votes - fail_votes;
         failed_measurement = (fail_votes >= votes_needed_to_win);
         if (failed_measurement) {
            break;
         }
         if (pass_votes >= votes_needed_to_win) {
            break;
         }
      }
      if (!diagUseHW())                                         // Simulation mode results
         failed_measurement = ((midpoint < (high_limit + low_limit)/2) ^ (comparator == Comp_Start));

      if (failed_measurement)
         low = midpoint;
      else
         high = midpoint;

      MYASSERT(second_search.search_length <= second_search.max_recs);
      second_search.vote_record[second_search.search_length]    = fail_votes;
      second_search.value_record[second_search.search_length++] = midpoint;
   } // while binary search

   bool passed = fabs (midpoint - low_limit) > 2*ConvergeLimit && fabs (midpoint - high_limit) > 2*ConvergeLimit;
   if (rval)
      printDriverFail ("level_search");

   if ((passed == false) && (DebugOutput)) {
      printf("level_search failed:  result, high, low = %g %g %g\n",
         midpoint, high_limit, low_limit);
   }
   if ((passed == false)) {
      if (g_debug_enable_levelSearchDump) {
         dumpLevelSearch();
      }
   }

   if (DebugOutput) {
      printf ("level_search result = %g, comp %d rng %d inv %d ref %g votes %d:%d\n",
              midpoint, comparator, range, invert, ref_level, fail_votes, pass_votes);
   }

   return (passed && !rval);
}

//
// The hysteresis calibration
static bool
calibrate_hysteresis (int slot, const EV_Pgid& pgid, int comparator, int range, int filter, double &gain, double &offset)
{
   char buffer[256];
   const int num_hystpoints = 2;

   // Symbolic array indices for hystpoint_measurement[]
   const unsigned int Vfalling  = 0;
   const unsigned int Vrising   = 1;
   const unsigned int hystSmall = 0;
   const unsigned int hystLarge = 1;
   double hystpoint_measurement[num_hystpoints][2];

   double actual_hyst[num_hystpoints], expected_hyst[num_hystpoints];
   double hyst_calpoints [Range_Count][num_hystpoints] = {
      { 0.040, 0.100 },
      { 0.040, 0.100 },
      { 0.200, 0.500 },
      { 0.800, 2.000 }
   };
   // Min and Max raw measurement values are based on a cal level (comparator
   // threshold) of 1.5V, but they are highly sensitive to AC compensation cal
   // value on the 25V and 100V ranges, so we must use very wide limits here
   // to allow for passing raw measurements when the buffered inputs are
   // un-compensated.
   double min_raw_meas [Range_Count][num_hystpoints] = {
       0.75,  0.75,
       0.75,  0.75,
       0.75,  0.75,
      -2.00, -2.00
   };
   double max_raw_meas [Range_Count][num_hystpoints] = {
       1.80, 1.80,
       1.80, 1.80,
       3.00, 3.00,
       8.00, 8.00
   };
   double search_min = signal_search_min[range], search_max = signal_search_max[range];
   bool any_failed = FALSE;
   bool passed;
   int rval = 0;
   double cal_level;
   bool dlogPassed = true;

   unsigned int input = pgid.GetTCNum();
   // convert to zero-based input ID.
   unsigned int zbInput = input - 1;
   MYASSERT (input   <= FXTMU_TOTAL_INPUTS_PER_TESTER);
   MYASSERT (zbInput < 12);
   MYASSERT (pgid.Valid());
   MYASSERT (range < Range_Count);
   MYASSERT (filter < Filter_Count);
   MYASSERT (comparator < Comp_Count);

   // Even though they don't affect trigger input measurements,
   // set signal input comparators to 0 to avoid driver errors
   if (isTriggerInput(input))
   {
      EVm_SetTMUVoh    (pgidSignalMap[zbInput], 0.0);
      EVm_SetTMUVol    (pgidSignalMap[zbInput], 0.0);
      EVm_SetTMUVohHyst(pgidSignalMap[zbInput], defaultHyst[range]);
      EVm_SetTMUVolHyst(pgidSignalMap[zbInput], defaultHyst[range]);
   }
   //
   // Comparator hysteresis calibration
   for (int hyst = 0; hyst < num_hystpoints; hyst++)
   {
      expected_hyst[hyst] = hyst_calpoints[range][hyst];

      if (isTriggerInput(input))
      {
         EVm_SetTMUVtrig          (pgid, 0.0);
         EVm_SetTMUVtrigHyst      (pgid, expected_hyst[hyst]);
         EVm_ApplyTMUTriggerLevels(pgid);
      }
      else
      {
         EVm_SetTMUVoh           (pgid, 0.0);
         EVm_SetTMUVol           (pgid, 0.0);
         EVm_SetTMUVohHyst       (pgid, expected_hyst[hyst]);
         EVm_SetTMUVolHyst       (pgid, expected_hyst[hyst]);
         EVm_ApplyTMUSignalLevels(pgid);
      }
      for (int invert = 0; invert < 2; invert++)
      {
         cal_level = 1.5;
         setupOVISequence(slot, "TMU_Pulse", range, cal_level, !invert);

         //
         // Binary Search comparator to match OVI
         double midpoint;

         const int REPEATABILITY_COUNT = 1;
         double /*repeat_data[REPEATABILITY_COUNT],*/ repeat_min = TR_NO_FLOAT, repeat_max = TR_NO_FLOAT;
         double repeat_accum = 0;
         int repeat_count = 0;
         for (int repeatability = 0; repeatability < REPEATABILITY_COUNT; repeatability++)
         {
         if (!(passed = level_search (pgid,comparator, range, invert,
                                      cal_level, FALSE, search_max, search_min, midpoint)))
            any_failed = TRUE;
         if (tr_sp->reset_flag != EVs_RUN_MODE) return (tm_rslt)0; // detect reset

            //repeat_data[repeatability] = midpoint;
            repeat_accum += midpoint;
            repeat_count++;
            repeat_min = EVc_Min (repeat_min, midpoint);
            repeat_max = EVc_Max (repeat_max, midpoint);
         }
         if (REPEATABILITY_COUNT > 1)
            printf ("repeatability spread=%f\n", (repeat_max - repeat_min));

         hystpoint_measurement[hyst][invert] = (passed) ? midpoint : TR_NO_FLOAT; // save results of binary search

         MYASSERT(filter < Filter_Count);
         MYASSERT(comparator < Comp_Count);
         MYASSERT(range < Range_Count);
         MYASSERT(hyst < num_hystpoints);
         MYASSERT(invert < 2);

         //
         // Datalog results of search
         // SPR 115539:  no conditional datalogging.  Use printf instead.
         snprintf (buffer, sizeof(buffer), "Slot:%d %s %s %s %s Hyst:%lf %s\n",
            slot, inputNames[zbInput], comparatorNames[comparator], rangeNames[range], filterNames[filter],
            expected_hyst[hyst], invertNames[invert]);
         if (!passed)
         {
            criteriaFloat->dlog_printf (buffer);
         }
         //
         // Optionally search the comparator through the whole search
         // range to test the passing/failing region.
         // This can be handy for figuring out why it failed.
         if (ShmooOnFailFlag && !passed)
         {
            printf ("%s FAIL\n", buffer);
            LevelShmoo (slot, pgid, FALSE, comparator, search_min, search_max, .1);
         }

      } // for (int invert...
      if (hystpoint_measurement[hyst][Vrising] != TR_NO_FLOAT && hystpoint_measurement[hyst][Vfalling] != TR_NO_FLOAT) {
         actual_hyst[hyst] = (hystpoint_measurement[hyst][Vrising] - hystpoint_measurement[hyst][Vfalling]);
      }
      else {
         actual_hyst[hyst] = TR_NO_FLOAT;
      }
      if (DebugOutput)
         // debugging message, print result of binary search
         printf ("Slot:%d %s %s %s %s Hyst:%lf Spread:%lf\n",
                 slot, inputNames[zbInput], comparatorNames[comparator], rangeNames[range], filterNames[filter],
                 expected_hyst[hyst],  actual_hyst[hyst]);
   } // for (int hyst...

   //
   // Cal factor equations:
   // The formula for applying cal factors is:
   // HW Value = Gain Calfactor * ( Offset Calfactor + Programmed Value )
   //   or in the parlance expressed in this code:
   // Expected = hyst_gain * ( Actual + hyst_offset )
   // hyst_gain = delta Expected / delta Actual;
   // hyst_gain = (expected[1] - expected[0]) / (actual[1] - actual[0])
   // To get hyst offest...
   // ( Actual + hyst_offset ) = Expected / hyst_gain
   // hyst_offset = Expected / hyst_gain - Actual
   // hyst_offset = expected[0] / hyst_gain - actual[0]
   if (actual_hyst[0] != TR_NO_FLOAT && actual_hyst[num_hystpoints-1] != TR_NO_FLOAT)
   {
      double hyst_gain = TR_NO_FLOAT, hyst_offset = TR_NO_FLOAT;
      hyst_gain =  ((expected_hyst[num_hystpoints-1] - expected_hyst[0]) /
                    (actual_hyst[num_hystpoints-1] - actual_hyst[0]));
      if (hyst_gain != 0)
         hyst_offset = expected_hyst[num_hystpoints-1] / hyst_gain - actual_hyst[num_hystpoints-1];

      if (DebugOutput)
         printf ("calculated hysteresis gain %f, offset = %lf\n", hyst_gain, hyst_offset); // debug message
      gain = hyst_gain;
      offset = hyst_offset;

      for (unsigned int h=hystSmall; h<=hystLarge; h++) {
         for (unsigned int slope=Vfalling; slope<=Vrising; slope++) {
            // Datalog raw measurements
            snprintf(buffer, sizeof(buffer), "Hyst Calpoint %d %s", h,
               (slope==0) ? "falling" : "rising");
            SetTestID(HYST_CALPOINT,
               comparator, range, filter, h, /* calpoint_idx */ 0, (!slope));
            criteriaFloat->setBounds (min_raw_meas[range][h], max_raw_meas[range][h]);
            criteriaFloat->setTarget (cal_level * target_LevelGain[range]
                                                    - hyst_calpoints[range][h]/2);
            dlogPassed &=
            criteriaFloat->between (DCV::SlotChannel{slot, boardChan(zbInput)},
               hystpoint_measurement[h][slope], buffer);
         }
      }

      //
      // Datalog gain and offest
      snprintf (buffer, sizeof(buffer), "%s %s %s hysteresis gain",
               comparatorNames[comparator], rangeNames[range], filterNames[filter]);
      SetTestID(HYST_GAIN,
         comparator, range, filter, 0, /* calpoint_idx */ 0, /* invert */ 0);
      criteriaFloat->setBounds(hysteresis_gain_min, hysteresis_gain_max);
      criteriaFloat->setTarget(target_HystGain[range]);
      dlogPassed &=
      criteriaFloat->between (DCV::SlotChannel{slot, boardChan(zbInput)}, hyst_gain, buffer);
      snprintf (buffer, sizeof(buffer), "%s %s %s hysteresis offset",
               comparatorNames[comparator], rangeNames[range], filterNames[filter]);
      SetTestID(HYST_OFFSET,
         comparator, range, filter, 0, /* calpoint_idx */ 0, /* invert */ 0);
      criteriaFloat->setBounds(hysteresis_offset_min[range], hysteresis_offset_max[range]);
      criteriaFloat->setTarget(target_LevelOffset[range]);
      dlogPassed &=
      criteriaFloat->between (DCV::SlotChannel{slot, boardChan(zbInput)}, hyst_offset, buffer);

      if (dlogPassed == false) {
		 BreakOnFail::create()->now("hysteresis cal");
         if (g_debug_enable_regDump)
            regDump(GETTMUCRATE(pgid));
      }

      //
      // leave hysteresis set to the offset for the level calibration
      // This should be the setting for no hysteresis
      if (isTriggerInput(input))
      {
         EVm_SetTMUVtrigHyst      (pgid, hyst_offset);
         EVm_ApplyTMUTriggerLevels(pgid);
      }
      else
      {
         EVm_SetTMUVohHyst       (pgid, hyst_offset);
         EVm_SetTMUVolHyst       (pgid, hyst_offset);
         EVm_ApplyTMUSignalLevels(pgid);
      }
   }
   else
   {
      gain = 1;
      offset = 0;
   }
   if (rval) printDriverFail ("calibrate_hysteresis");

   return !any_failed;
}


//
// The level calibration
static bool
calibrate_level (int slot, const EV_Pgid& pgid, int comparator, int range, int filter, double &gain, double &offset)
{
   char buffer[256];
   const int num_calpoints = 2;
   double level_calpoints [Range_Count][num_calpoints] = {
      {  .3, 2.5},
      {  .3, 2.5},
      { -3, 10},
      { -10, 10}
    };
   double min_raw_meas[Range_Count][num_calpoints] = {
      {   0.150,  1.875},
      {   0.150,  1.875},
      {  -4.500,  5.000},
      { -15.000,  5.000}
   };
   double max_raw_meas[Range_Count][num_calpoints] = {
      {  0.450, 3.750},
      {  0.450, 3.750},
      { -1.000, 15.000},   // SPR 121553:  mean = ~~ -2.12, sigma = .138
      { -3.000, 15.000}
   };
   bool any_failed = FALSE;
   double actual_level[num_calpoints], expected_level[num_calpoints];
   double search_min = signal_search_min[range], search_max = signal_search_max[range];
   int rval = 0;
   bool dlogPassed = true;

   unsigned int input = pgid.GetTCNum();
   // convert to zero-based input ID.
   unsigned int zbInput = input - 1;
   MYASSERT (input   <= FXTMU_TOTAL_INPUTS_PER_TESTER);
   MYASSERT (zbInput < 12);
   MYASSERT (pgid.Valid());
   MYASSERT (range < Range_Count);
   MYASSERT (filter < Filter_Count);
   MYASSERT (comparator < Comp_Count);

   // Even though they don't affect trigger input measurements,
   // set signal input comparators to 0 to avoid driver errors
   if (isTriggerInput(input))
   {
      EVm_SetTMUVoh    (pgidSignalMap[zbInput], 0.0);
      EVm_SetTMUVol    (pgidSignalMap[zbInput], 0.0);
      EVm_SetTMUVohHyst(pgidSignalMap[zbInput], defaultHyst[range]);
      EVm_SetTMUVolHyst(pgidSignalMap[zbInput], defaultHyst[range]);
      EVm_ApplyTMUSignalLevels(pgidSignalMap[zbInput]);
   }

   //
   // Comparator level calibration
   for (int calpoint_idx = 0; calpoint_idx < num_calpoints; calpoint_idx++)
   {
      //bool calpoint_passed = true;
      double measurement[2];
      for (int invert = 0; invert < 2; invert++)
      {
         bool invert_passed = true;
         expected_level[calpoint_idx] = level_calpoints[range][calpoint_idx];
         setupOVISequence(slot, "TMU_Pulse", range, expected_level[calpoint_idx], !invert);
         //
         // Binary Search comparator to match OVI
         double midpoint;
         const int REPEATABILITY_COUNT = 1;
         //double repeat_data[REPEATABILITY_COUNT];
         double repeat_min = TR_NO_FLOAT, repeat_max = TR_NO_FLOAT;
         double repeat_accum = 0;
         int repeat_count = 0;
         for (int repeatability = 0; repeatability < REPEATABILITY_COUNT; repeatability++)
         {
            invert_passed = level_search (pgid, comparator, range, invert,
                                         expected_level[calpoint_idx], FALSE, search_max, search_min, midpoint);
            if (!invert_passed) {
               any_failed = true;
               //calpoint_passed = false;
            }
            //repeat_data[repeatability] = midpoint;
            repeat_accum += midpoint;
            repeat_count++;
            repeat_min = EVc_Min (repeat_min, midpoint);
            repeat_max = EVc_Max (repeat_max, midpoint);
         }
         if (REPEATABILITY_COUNT > 1)
            printf ("repeatability spread=%f\n", (repeat_max - repeat_min));

         if (tr_sp->reset_flag != EVs_RUN_MODE) return (tm_rslt)0; // detect reset

         measurement[invert] = (invert_passed) ? midpoint : TR_NO_FLOAT; // save results of binary search

         ///////////////////////////////////////////////////
         // Datalog results of search
         snprintf (buffer, sizeof(buffer), "Slot:%d %s %s %s %s %s Calpoint:%lf \n",
            slot, inputNames[zbInput], comparatorNames[comparator],
            rangeNames[range], filterNames[filter], invertNames[invert],
            expected_level[calpoint_idx]);
         if (!invert_passed)
         {
            criteriaFloat->dlog_printf(buffer);
         }
         //
         // Optionally search the comparator through the whole search
         // range to test the passing/failing region.
         // This can be handy for figuring out why it failed.
         if (ShmooOnFailFlag && !invert_passed)
         {
            printf ("%s FAIL\n", buffer);
            LevelShmoo (slot, pgid, FALSE, comparator, search_min, search_max, .1);
         }

      } // for (int invert....

      if (measurement[0] != TR_NO_FLOAT && measurement[1] != TR_NO_FLOAT)
      {
         actual_level[calpoint_idx] = (measurement[0] + measurement[1]) / 2;
         double spread = (measurement[1] - measurement[0]); // rising / falling spread is the hysteresis
         if (DebugOutput)
            // debugging message, print result of binary search
            printf ("Slot:%d %s %s %s %s Calpoint:%f Actual:%lf Hyst:%lf\n",
                    slot, inputNames[zbInput], comparatorNames[comparator], rangeNames[range], filterNames[filter],
                    expected_level[calpoint_idx], actual_level[calpoint_idx], spread);
      }
      else
      {
         actual_level[calpoint_idx] = TR_NO_FLOAT;
      }
   } // for calpoint_idx

   //
   // Cal factor equations:
   // The formula for applying cal factors is:
   // HW Value = Gain Calfactor * ( Offset Calfactor + Programmed Value )
   //   or in the parlance expressed in this code:
   // Actual = level_gain * ( Expected + level_offset )
   // level_gain = delta Actual / delta Expected;
   // level_gain = (actual[1] - actual[0]) / (expected[1] - expected[0])
   // To get level offest...
   // ( Expected + level_offset ) = Actual / level_gain
   // level_offset = Actual / level_gain - Expected
   // level_offset = actual[0] / level_gain - expected[0]
   if (actual_level[0] != TR_NO_FLOAT && actual_level[num_calpoints-1] != TR_NO_FLOAT)
   {
      double level_gain = TR_NO_FLOAT, level_offset = TR_NO_FLOAT;
      level_gain =  ((actual_level[num_calpoints-1] - actual_level[0]) /
                     (expected_level[num_calpoints-1] - expected_level[0]));
      if (level_gain != 0)
         level_offset = actual_level[num_calpoints-1] / level_gain - expected_level[num_calpoints-1];
      if (DebugOutput)
         printf ("level_gain=%f level_offset=%f\n", level_gain, level_offset);

      gain = level_gain;
      offset = level_offset;

      // Datalog raw measurements
      snprintf(buffer, sizeof(buffer), "Level Calpoint 0");
      SetTestID(LEVEL_CALPOINT,
         comparator, range, filter, 0, /* calpoint_idx */ 0, /* invert */ 0);
      criteriaFloat->setBounds (min_raw_meas[range][0],
                                max_raw_meas[range][0]);
      criteriaFloat->setTarget (level_calpoints[range][0] * target_LevelGain[range]);
      dlogPassed &=
      criteriaFloat->between (DCV::SlotChannel{slot, boardChan(zbInput)},
         actual_level[0], buffer);

      snprintf(buffer, sizeof(buffer), "Level Calpoint 1");
      SetTestID(LEVEL_CALPOINT,
         comparator, range, filter, 0, /* calpoint_idx */ 1, /* invert */ 0);
      criteriaFloat->setBounds (min_raw_meas[range][1], max_raw_meas[range][1]);
      criteriaFloat->setTarget (level_calpoints[range][1] * target_LevelGain[range]);
      dlogPassed &=
      criteriaFloat->between (DCV::SlotChannel{slot, boardChan(zbInput)},
         actual_level[1], buffer);

      //
      // Datalog gain and offest
      snprintf (buffer, sizeof(buffer), "%s %s %s level gain",
               comparatorNames[comparator], rangeNames[range], filterNames[filter]);
      SetTestID(LEVEL_GAIN,
         comparator, range, filter, 0, /* calpoint_idx */ 0, /* invert */ 0);
      criteriaFloat->setBounds (level_gain_min, level_gain_max);
      criteriaFloat->setTarget (target_LevelGain[range]);
      dlogPassed &=
      criteriaFloat->between (DCV::SlotChannel{slot, boardChan(zbInput)}, gain, buffer);
      snprintf (buffer, sizeof(buffer), "%s %s %s level offset",
               comparatorNames[comparator], rangeNames[range], filterNames[filter]);
      SetTestID(LEVEL_OFFSET,
         comparator, range, filter, 0, /* calpoint_idx */ 0, /* invert */ 0);
      criteriaFloat->setBounds (level_offset_min[range], level_offset_max[range]);
      criteriaFloat->setTarget (target_LevelOffset[range]);
      dlogPassed &=
      criteriaFloat->between (DCV::SlotChannel{slot, boardChan(zbInput)}, offset, buffer);

      if (dlogPassed == false) {
		 BreakOnFail::create()->now("level cal");
         if (g_debug_enable_regDump)
            regDump(GETTMUCRATE(pgid));
      }
   }
   else
   {
      gain = 1;
      offset = 0;
   }
   if (rval)
      printDriverFail ("calibrate_level");

   return !any_failed;
}


//
// Level and hysteresis characterization (aka verify mode).
static bool
characterize (int slot, const EV_Pgid& pgid,
int comparator, int range, int filter)
{
   char buffer[512];
   const int num_calpoints = 5;
   const int num_hystpoints = 5;
   double actual_level[num_hystpoints][num_calpoints], actual_hyst[num_hystpoints][num_calpoints];
   double search_min = signal_search_min[range], search_max = signal_search_max[range];
   int rval = 0;
   bool all_passed = true;

   // Min and Max raw measurement values are based on a cal level (comparator
   // threshold) of 1.5V, but they are highly sensitive to AC compensation cal
   // value on the 25V and 100V ranges, so we must use very wide limits here
   // to allow for passing raw measurements when the buffered inputs are
   // un-compensated.
   double min_raw_meas [Range_Count][num_hystpoints] = {
       1.20,  1.00,
       1.20,  1.00,
       1.00,  1.00,
      -2.00, -2.00
   };
   double max_raw_meas [Range_Count][num_hystpoints] = {
       1.60, 1.70,
       1.60, 1.70,
       2.70, 2.70,
       6.00, 6.00
   };

   unsigned int input = pgid.GetTCNum();
   // convert to zero-based input ID.
   unsigned int zbInput = input - 1;
   MYASSERT (input   <= FXTMU_TOTAL_INPUTS_PER_TESTER);
   MYASSERT (zbInput < 12);
   MYASSERT (pgid.Valid());
   MYASSERT (range < Range_Count);
   MYASSERT (filter < Filter_Count);
   MYASSERT (comparator < Comp_Count);

   // Even though they don't affect trigger input measurements,
   // set signal input comparators to 0 to avoid driver errors
   if (isTriggerInput(input))
   {
      EVm_SetTMUVoh           (pgidSignalMap[zbInput], 0.0);
      EVm_SetTMUVol           (pgidSignalMap[zbInput], 0.0);
      EVm_SetTMUVohHyst       (pgidSignalMap[zbInput], defaultHyst[range]);
      EVm_SetTMUVolHyst       (pgidSignalMap[zbInput], defaultHyst[range]);
      EVm_ApplyTMUSignalLevels(pgidSignalMap[zbInput]);
   }
   // Start hyst checking halfway through the range, because the lower end is non-linear (noisy)
   // and will fail anyway
   for (int hyst = 2; hyst < num_hystpoints; hyst++)
   {
      double hyst_level = hyst_max[range] / (num_hystpoints-1) * hyst;
      double level;

      if (isTriggerInput(input))
      {
         EVm_SetTMUVtrigHyst (pgid, hyst_level);
         EVm_ApplyTMUTriggerLevels(pgid);
      }
      else
      {
         EVm_SetTMUVohHyst (pgid, hyst_level);
         EVm_SetTMUVolHyst (pgid, hyst_level);
         EVm_ApplyTMUSignalLevels(pgid);
      }

      unsigned int debug_repeat = 0;
      //
      // Comparator level calibration
      for (int calpoint_idx = 0; calpoint_idx < num_calpoints; calpoint_idx++)
      {
         bool calpoint_passed = true;
         double measurement[2];
         level = search_min + ((search_max- search_min) /
                               (num_calpoints + 1) * (calpoint_idx + 1));
         for (int calpoint_try = 0; calpoint_try < g_debug_retry_calpoint+1; calpoint_try++)
         {

         if (calpoint_try > 0)
         {
           printf("Calpoint Retry # %d for calpoint %d\n", calpoint_try, calpoint_idx);
         }

         for (int invert = 0; invert < 2; invert++)
         {
            bool invert_passed = TRUE;
            setupOVISequence(slot, "TMU_Pulse", range, level, !invert);

            ////////////////////////////////////////////////
            // Binary Search comparator to match OVI
            double midpoint;

            // Debug loop without reprogramming the OVI sequence
            for (int invert_try = 0; invert_try < g_debug_retry_invert+1; invert_try++)
            {

            if (invert_try > 0)
            {
              printf("Invert Retry # %d for calpoint %d invert %d\n",
                invert_try+1, calpoint_idx, invert);
            }

            bool search_passed = level_search (pgid, comparator, range, invert,
                                      level, FALSE, search_max, search_min, midpoint);

            // save results of binary search
            measurement[invert] = (search_passed) ? midpoint : TR_NO_FLOAT;

            ////////////////////////////////////////////////
            // Datalog level_search failure
            snprintf (buffer, sizeof(buffer), "%s %s %s %s %s Hyst:%lf Calpoint:%lf \n",
               inputNames[zbInput],
               comparatorNames[comparator], rangeNames[range],
               filterNames[filter], invertNames[invert], hyst_level, level);
            if (!search_passed)
            {
               criteriaFloat->dlog_printf(buffer);
            }

            ////////////////////////////////////////////////
            // Datalog raw measurements
            snprintf (buffer, sizeof(buffer), "Char raw invert %d calpoint %d", invert, calpoint_idx);
            SetTestID(CHARPOINT,
               comparator, range, filter, hyst, calpoint_idx, invert);
            if (invert == 0) {
               criteriaFloat->setBounds(
                  level + characterize_min[range] - (hyst_level*0.6),
                  level + characterize_max[range] - (hyst_level*0.6));
               criteriaFloat->setTarget ( level-(hyst_level*0.5) );
            }
            else {
               criteriaFloat->setBounds(
                  level + characterize_min[range] + (hyst_level*0.6),
                  level + characterize_max[range] + (hyst_level*0.6));
               criteriaFloat->setTarget ( level + (hyst_level*0.5) );
            }

            invert_passed &= search_passed;
            invert_passed &= criteriaFloat->between (DCV::SlotChannel{slot, boardChan(zbInput)},
               measurement[invert], buffer);
            calpoint_passed &= invert_passed;
			if (! invert_passed) {
				BreakOnFail::create()->now("level cal");
			}

            if (tr_sp->reset_flag != EVs_RUN_MODE) return (tm_rslt)0; // detect reset

            ////////////////////////////////////////////////
            // Optionally search the comparator through the whole search
            // range to test the passing/failing region.
            // This can be handy for figuring out why it failed.
            if (ShmooOnFailFlag && !invert_passed)
            {
               snprintf (buffer, sizeof(buffer), "%s %s %s %s %s Hyst:%lf Calpoint:%lf",
                  inputNames[zbInput],
                  comparatorNames[comparator], rangeNames[range],
                  filterNames[filter], invertNames[invert], hyst_level, level);
               printf ("%s FAIL\n", buffer);
               LevelShmoo (slot, pgid, FALSE, comparator, search_min, search_max, .1);
            }

            ////////////////////////////////////////////////

            if (invert_passed)
               break; // out of invert_try loop

            // failed the first time; repeat N times (pass or fail)

            // This invert step failed the first time.
            // Try again N times without reprogramming the OVI sequence
            // (Note the result is still fail, repeats datalog only)
            if (g_debug_enable_regDump) regDump(GETTMUCRATE(pgid));
            if (g_debug_enable_levelSearchDump) {
               dumpLevelSearch();
            }

            } // end for (invert_try)
            calpoint_passed &= invert_passed;
         } // end for (invert)

         if (measurement[0] != TR_NO_FLOAT && measurement[1] != TR_NO_FLOAT)
         {  // rising/falling average is the level, rising/falling spread is the hysteresis
            actual_level[hyst][calpoint_idx] = (measurement[0] + measurement[1]) / 2;
            actual_hyst[hyst][calpoint_idx] = (measurement[1] - measurement[0]);
         }
         else
         {
            actual_level[hyst][calpoint_idx] = TR_NO_FLOAT;
            actual_hyst[hyst][calpoint_idx] = TR_NO_FLOAT;
         }

         ///////////////////////////////////////////////////
         // Datalog calpoint level result
         snprintf (buffer, sizeof(buffer), "%s %s %s char level @ %f",
                  comparatorNames[comparator],
                  rangeNames[range], filterNames[filter], level);
         SetTestID(CHAR_LEVEL,
            comparator, range, filter, hyst, calpoint_idx, 0);
         criteriaFloat->setBounds (
            level + characterize_min[range],
            level + characterize_max[range]);
         criteriaFloat->setTarget(level);
         calpoint_passed &=
         criteriaFloat->between (DCV::SlotChannel{slot, boardChan(zbInput)},
            actual_level[hyst][calpoint_idx], buffer);
         ///////////////////////////////////////////////////
         // Datalog calpoint hyst results
         snprintf (buffer, sizeof(buffer), "%s %s %s char hyst @ %f",
                  comparatorNames[comparator],
                  rangeNames[range], filterNames[filter], hyst_level);
         SetTestID(CHAR_HYST,
            comparator, range, filter, hyst, calpoint_idx, 0);
         criteriaFloat->setBounds (
            hyst_level + characterize_hyst_min[range],
            hyst_level + characterize_hyst_max[range]);
         criteriaFloat->setTarget(hyst_level);
         calpoint_passed &=
         criteriaFloat->between (DCV::SlotChannel{slot, boardChan(zbInput)},
            actual_hyst[hyst][calpoint_idx], buffer);
		 if (! calpoint_passed) {
			BreakOnFail::create()->now("level/hyst char");
		 }
         ///////////////////////////////////////////////////

         if ( calpoint_passed )
            break; // out of calpoint_try loop

         // failed the first time; repeat N times (pass or fail)

         // This invert step failed the first time.
         // Try again N times (reprograms the OVI sequence)
         // (Note the result is still fail, repeats datalog only)
         if (g_debug_enable_regDump)
        regDump(GETTMUCRATE(pgid));
         if (g_debug_enable_levelSearchDump) {
            dumpLevelSearch();
         }

         } // end for (calpoint_try)
         all_passed &= calpoint_passed;
      } // for calpoint_idx

      //////////////////////////////////////////////////////
      // CSV output for loading into a spreadsheet.
      if (GenerateCSVFlag)
      {
         printf ("CSV,LEVEL:SLOT:%d,CH:%d,%s,%s,%s",
                 slot, input, comparatorNames[comparator], rangeNames[range], filterNames[filter]);
         for (int calpoint_idx = 0; calpoint_idx < num_calpoints; calpoint_idx++)
            if (actual_level[hyst][calpoint_idx] == TR_NO_FLOAT)
               printf (" FAIL");
            else
               printf (" %7.3f", actual_level[hyst][calpoint_idx]);
         printf ("\n");
      }
   } // for hyst
   if (GenerateCSVFlag)
   {
      for (int calpoint_idx = 0; calpoint_idx < num_calpoints; calpoint_idx++)
      {
         double level = search_min + ((search_max- search_min) /
                               (num_calpoints + 1) * (calpoint_idx + 1));
         printf ("CSV,HYST:SLOT:%d,CH:%d,%s,%s,%s,Level:%lf",
                 slot, input, comparatorNames[comparator], rangeNames[range], filterNames[filter], level);
         for (int hyst = 2; hyst < num_hystpoints; hyst++)
            if (actual_hyst[hyst][calpoint_idx] == TR_NO_FLOAT)
               printf (" FAIL");
            else
               printf (" %7.3f", actual_hyst[hyst][calpoint_idx]);
         printf ("\n");
      }
   }
   if (rval)
      printDriverFail ("characterize");

   return (rval == 0) && all_passed;

} // end characterize()


//
// AC Compensation calibration:
// The purpose of AC Compensation calibration is the match the impedance of the trimpot to the impedance of
// the capacitance on the input of the attenuated paths. An impedance mismatch will be seen as
// overshoot or undershoot on waveforms coming out of the attenuated path.
// To measure the undershoot / overshoot, we compare the amplitude of a short pulse (6uS determined empirically)
// to the amplitude of a long pulse (50uS, also determined empirically).
// The short pulse does not give the input waveform time to settle. The amplitude of this pulse will be
// the amplitude of an input waveform right after a transition. The long pulse does give the input waveform
// time to settle. The amplitude of this pulse will be the steady state level of the input waveform.
// To calibrate the AC Compensation, we adjust the trimpot (using a coarse/medium/fine linear search)
// until the amplitude of the short, 6uS pulse matches the amplitude of the long, 50uS pulse.
// This also has a significant effect on the attenuation level of the path,
// so it's important to do this calibration before you calibrate the levels of the input path.
static bool
accompensation_calibration (int slot, const EV_Pgid& pgid, int path, int &calValue)
{
   MSD_TMU_CAL_POT_REG wiper = (path ==  MSD_TMU_BUFFERED_PATH_25V) ?
      MSD_TMU_WIPER_A : MSD_TMU_WIPER_B;
   double high_search_min, high_search_max;
   double low_search_min, low_search_max;
   const unsigned int last_pulse_idx = 2;
   double midpoint[last_pulse_idx];
   double overshoot = TR_NO_FLOAT;
   bool rval = 0;
   bool failed = 0;
   char buffer[256];
   double min_diff = TR_NO_FLOAT;
   int min_trimpot_setting(0);
   MSD_TMU_CAL_AC_TEST_RANGE testRange;

   // convert to zero-based input ID.
   unsigned int input = pgid.GetTCNum();
   unsigned int zbInput = pgid.GetTCNum() - 1;
   MYASSERT (zbInput < 12);
   MYASSERT (pgid.Valid());
   MYASSERT (path < Range_Count);

   const EV_Pgid signal_pgid = pgidSignalMap[zbInput];

   //initalize midpoint
   for(int i = 0 ; i < last_pulse_idx ; ++i)
	   midpoint[i] = 0.0;
   
   
   if (path == MSD_TMU_BUFFERED_PATH_25V)
   {
      testRange = MSD_TMU_TEST_LOW_VOLTAGE;
      // The SelfTest signal is approx 5.5V peak-to-peak
      // the calpot moves the high peak from around +7V to +4V, optimal around +5.75
      // the calpot moves the low  peak from around +1V to -1V, optimal around +0.25
      high_search_min = 3;
      high_search_max = 10;
      low_search_min = -2;
      low_search_max = 3;
   }
   else
   {
      testRange = MSD_TMU_TEST_HIGH_VOLTAGE;
      // SPR148340 Changed boundary between the min and max search ranges from 12V to 11V
      // The SelfTest signal is approx 14V peak-to-peak
      // the calpot moves the high peak from around 22V to 12V, optimal around +17V
      // the calpot moves the low  peak from around  9V to -2V, optimal around +3V
      // The low search range is not wide enough at the min end of the calpot,
      // and the high search range is not wide enough at max end of the calpot,
      // The searches fail, and those calpot settings are removed from consideration.
      // This is not a problem because the signal is too distorted to be usable.
      high_search_min = 11;
      high_search_max = 35;
      low_search_min = -5;
      low_search_max = 11;
   }

   setQuietLevels(low_search_min, hyst_max[path]);

   // always use the 10MHz filter, the others will round off the waveform and we
   // will not see the over/undershoot we are trying to eliminate.
   // Or is the correct 2nd parameter signal_pgid?
   connectPath (pgid, path, MSD_TMU_FILTER_10MHZ);
   MSD_STATUS rrrrval = EVm_DisconnectTMUCalbusFromBackplane(pgid) ;

   // TODO:  Maybe can delete this after fixing connectPath call, above.
   //
   // Use ArmTrigger for Trigger Input Calibration
   if (isTriggerInput(input)) {
      EVm_SetTMUArm(MSD_TMU_ARM_ON_DIRECT_TRIGGER,
             false,           // window_mode
             MSD_TMU_RISING_EDGE, pgid,
             0.0,             // time_delay
             0);              // event_delay
   }
   else {
      EVm_SetTMUArm(MSD_TMU_ARM_IMMEDIATELY,
             false,           // window_mode
             MSD_TMU_RISING_EDGE, pgid,
             0.0,             // time_delay
             0);              // event_delay
   }

   // We are using TED mode measurements for this test. We don't really care about
   // the result of the measurement, only whether it succeeded (saw a transition).
   // TED is simpler because it involves only a single comparator
   EVm_SetTMUDigitizedMeasure (signal_pgid, MSD_TMU_RISING_EDGE,
      2,    // # of events
      MSD_TMU_ABSOLUTE);

   int trimpot_increments[3] = { 25, 5, 1 };
   int trimpot_min = 0;
   int trimpot_max = 256;
   int first_incr_idx = 0;  // where to start in trimpot_increments[]

   bool linearSearch = false;
   // To do fine search only (with debug output): shmem +C31 bits timing_cal 9
   if (TR_DEBUG_PROD(TIMING_CAL, BIT_3, FALSE)) {
      first_incr_idx = 2;  // Start with fine search
      linearSearch = true;
   }

   printf("Begin AC Compensation cal %s, %s path\n",
      inputNames[zbInput], rangeNames[path]);
   // Do a coarse, medium, then a fine search.
   min_diff = TR_NO_FLOAT; // SPR148340 - Don't discard the min from the coarse + medium search
   for (int trimpot_increments_idx = first_incr_idx; trimpot_increments_idx < 3; trimpot_increments_idx++)
   {
      int trimpot_inc = trimpot_increments[trimpot_increments_idx];
      if (DebugOutput) {
         printf("Binary Search %d:  Searching trim pot %d to %d\n",
               trimpot_increments_idx, trimpot_min, trimpot_max);
      }
   //
   // Binary search the trimpot value
      for (unsigned int trimpot_mid = trimpot_min; trimpot_mid < trimpot_max; trimpot_mid += trimpot_inc)
   {
      unsigned char trimpot_value = static_cast<unsigned char>(trimpot_mid);

      rval |= (EVm_SetTMUCalpot (pgid, wiper, trimpot_value) != MSD_OK);
      //
      // Loop over two pulse widths
      for (int pulse_width_idx = 0; pulse_width_idx < last_pulse_idx; pulse_width_idx++)
      {
         if (tr_sp->reset_flag != EVs_RUN_MODE) break; // Open the SelfTest relay before exit

         //
         // Start the self test circuit, which we are using to generate the input waveform
         // Args:  Signal ID, Vrange, period, pulse width, and pulse count.
         // Count == 0 means run until stopped by CPU (free-running clk).
         // Period must = pulse width * 2 for the cal algorithm to work.
         // The first iteration of the loop closes the SelfTest output relay.
         rval |=  (EVm_StartTMUSelfTestWaveform(pgid, testRange,
            sec2tix(pulse_widths[pulse_width_idx]*2.0),
            sec2tix(pulse_widths[pulse_width_idx]), 0) != MSD_OK);
            //StiIDriver::WaitmSec(STD_DELAY); // settling time for calpot / relays

            int wait_count = (int)(pulse_widths[pulse_width_idx] / 1e-6) * 2;

            double high_result, low_result;
            bool high_passed = level_search (pgid, Comp_Stop, path, FALSE, 0, TRUE,
                                             high_search_max, high_search_min, high_result, wait_count);

            // Reverse the min/max levels if searching for the low level of
            // the self-test pulse.
            bool low_passed  = level_search (pgid, Comp_Stop, path, FALSE, 0, TRUE,
                                            low_search_min, low_search_max, low_result, wait_count);

        midpoint[pulse_width_idx] = high_result - low_result;
        snprintf (buffer, sizeof(buffer), "%s pulse width=%.0lfuS AC Compensation search @ %d",
           rangeNames[path], pulse_widths[pulse_width_idx]*1e6, trimpot_mid);

         if (ShmooOnFailFlag && (!high_passed || !low_passed))
         {
            printf ("%s FAIL\n", buffer);
            LevelShmoo (slot, pgid, TRUE, Comp_Stop, low_search_min, high_search_max, .2);
         }

         if (DebugOutput) {
            if (low_passed && high_passed) {
               printf ("%s  low=%lf, high=%lf, pk-pk=%lf\n", buffer, low_result, high_result, midpoint[pulse_width_idx]);
               }
               else {
                  printf ("%s=FAIL\n", buffer);
               }
         }

         if (!low_passed || !high_passed) {
            midpoint[pulse_width_idx] = TR_NO_FLOAT;
			BreakOnFail::create()->now("Level Search Failed");
         }

         // SPR 148340 - Move the Stop completely out of the AC compensation loop,
         // rval |= (EVm_StopTMUSelfTestWaveform (pgid) != MSD_OK);
         //StiIDriver::WaitmSec(STD_DELAY); // settling time for calpot / relays

      } // end for (pulse_width_idx)

      if (tr_sp->reset_flag != EVs_RUN_MODE) break; // Cleanup and return

	  // 'difference' represents the difference in pulse amplitudes for the
	  // short pulse vs. the wide pulse.  Init difference to a very large
	  // number, and it will be updated as actual measurements are made.
         double difference = 999.9;
         bool validMeasurement(false);
         if (midpoint[1] != TR_NO_FLOAT && midpoint[0] != TR_NO_FLOAT)
         {
            validMeasurement = true;
            difference = midpoint[1] - midpoint[0];
         }
         bool found_a_new_low = (fabs(difference) < min_diff);
         if (found_a_new_low)
         {
            min_trimpot_setting = trimpot_mid;
            min_diff = fabs(difference);
         }
         if (DebugOutput) {
            if (validMeasurement) {
               printf ("pulse width level difference at AC Compensation setting %d = %lf%s\n",
                  trimpot_mid, difference, found_a_new_low ? " : new low" : "");
            } else {
               printf ("measurement failure at AC Compensation setting %d\n", trimpot_mid);
            }
         }
		if ((min_diff == 0) && !linearSearch) {
		   break; // SPR148340: min_diff can't get any lower than zero
		}
      } // for.
      if (linearSearch) {
         // Fine search only, for debug purposes.
         trimpot_min++;
         trimpot_max++;
      }
      else {
         // Normal coarse/medium/fine search
         if (min_diff == 0) {
            break; // SPR148340: min_diff can't get any lower than zero
         }
         trimpot_min = min_trimpot_setting - trimpot_inc;
         trimpot_max = min_trimpot_setting + trimpot_inc;
      }
      if (trimpot_min < 0)	 trimpot_min = 0;
      if (trimpot_max > 256)	 trimpot_max = 256;
   }
   overshoot = min_diff; // the final different between the amplitude of the two pulses, should be tested

   // SPR 148340 - Move the Stop completely out of the AC compensation loop.
   // to avoid opening the relays and immediately closing them again.
   // Now the relays stay closed for the duration of the loop.
   // This must be before testing EVs_RUN_MODE.
   rval |= (EVm_StopTMUSelfTestWaveform (pgid) != MSD_OK);

   //
   // Datalog results

   if (tr_sp->reset_flag != EVs_RUN_MODE) return false;

   snprintf (buffer, sizeof(buffer), "%s AC Compensation setting", rangeNames[path]);
   SetTestID(TRIM_SETTING, /* comparator */ 0, path, /* filter */ 0,
          /* hyst */ 0, /* calpoint_idx */ 0, /* invert */ 0);
   criteriaInt->setBounds (static_cast<int>(trimpot_setting_min), static_cast<int>(trimpot_setting_max));
   criteriaInt->setTarget (
      (path == MSD_TMU_BUFFERED_PATH_25V) ? FXTMU_BUFFERED_PATH_25V_NOM_TRIM :
            FXTMU_BUFFERED_PATH_100V_NOM_TRIM);
   criteriaInt->between (DCV::SlotChannel{slot, boardChan(zbInput)},
            min_trimpot_setting, buffer);
   snprintf (buffer, sizeof(buffer), "%s AC Comp DAC Value Analysis", rangeNames[path]);
   SetTestID(TRIM_SETTING, /* comparator */ 0, path, /* filter */ 0,
          /* hyst */ 0, /* calpoint_idx */ 0, /* invert */ 0);
   criteriaFloat->setBounds (-500.0, 500.0);
   criteriaFloat->setTarget (
      (path == MSD_TMU_BUFFERED_PATH_25V) ? FXTMU_BUFFERED_PATH_25V_NOM_TRIM :
            FXTMU_BUFFERED_PATH_100V_NOM_TRIM);
   criteriaFloat->between (DCV::SlotChannel{slot, boardChan(zbInput)},
            min_trimpot_setting, buffer);

   if (DebugOutput)
      printf ("%s %d\n", buffer, min_trimpot_setting);

   snprintf (buffer, sizeof(buffer), "%s AC Compensation overshoot", rangeNames[path]);
   SetTestID(TRIM_OVERSHOOT, /* comparator */ 0, path, /* filter */ 0,
          /* hyst */ 0, /* calpoint_idx */ 0, /* invert */ 0);
   criteriaFloat->setBounds (trimpot_overshoot_min[path], trimpot_overshoot_max[path]);
   criteriaFloat->setTarget ( 0.0 );
   criteriaFloat->between (DCV::SlotChannel{slot, boardChan(zbInput)},
            overshoot, buffer);

   if (!(rval || failed))
   {
      calValue = min_trimpot_setting;
   }
   else
   {
      calValue = (path == MSD_TMU_BUFFERED_PATH_25V) ? FXTMU_BUFFERED_PATH_25V_NOM_TRIM : FXTMU_BUFFERED_PATH_100V_NOM_TRIM;
	  BreakOnFail::create()->now("AC comp cal");
   }
      rval |= (EVm_SetTMUCalpot (pgid, wiper,
            static_cast<unsigned char>(calValue)) != MSD_OK);
      StiIDriver::WaitmSec(STD_DELAY); // settling time for calpot

   if (rval)
      printDriverFail ("AC Compensation");

   return rval || failed;
}

//
// AC Compensation characterization (aka verify mode)
static bool
accompensation_characterize (int slot, const EV_Pgid& pgid, int path)
{
   unsigned int registerMap[FXTMU_TOTAL_INPUTS_PER_BOARD][Range_Count] = {
      // The first 2 ranges (direct, indirect) do not have any associated
      // trimpot registers.
      0, 0, TMINAPT25, TMINAPT100,
      0, 0, TMINBPT25, TMINBPT100,
      0, 0, TMTRGPT25, TMTRGPT100,
   };

   double high_search_min, high_search_max;
   double low_search_min, low_search_max;
   const int pulse_width_count = 2;
   double midpoint[pulse_width_count];
   bool rval = 0;
   bool failed = 0;
   char buffer[256];
   MSD_TMU_CAL_AC_TEST_RANGE testRange;

   unsigned int input = pgid.GetTCNum();
   // convert to zero-based input ID.
   unsigned int zbInput = input - 1;
   MYASSERT (input   <= FXTMU_TOTAL_INPUTS_PER_TESTER);
   MYASSERT (zbInput < FXTMU_TOTAL_INPUTS_PER_TESTER);
   MYASSERT (pgid.Valid());
   MYASSERT (path < Range_Count);

   //const EV_Pgid signal_pgid = pgidSignalMap[zbInput];

   if (path == MSD_TMU_BUFFERED_PATH_25V)
   {
      testRange = MSD_TMU_TEST_LOW_VOLTAGE;
      // The SelfTest signal is approx 5.5V peak-to-peak
      // the calpot moves the high peak from around +7V to +4V, optimal around +5.75
      // the calpot moves the low  peak from around +1V to -1V, optimal around +0.25
      high_search_min = 3;
      high_search_max = 10;
      low_search_min = -2;
      low_search_max = 3;
   }
   else
   {
      testRange = MSD_TMU_TEST_HIGH_VOLTAGE;
      // SPR148340 Changed boundary between the min and max search ranges from 12V to 11V
      // The SelfTest signal is approx 14V peak-to-peak
      // the calpot moves the high peak from around 22V to 12V, optimal around +17V
      // the calpot moves the low  peak from around  9V to -2V, optimal around +3V
      // The low search range is not wide enough at the min end of the calpot,
      // and the high search range is not wide enough at max end of the calpot,
      // The searches fail, and those calpot settings are removed from consideration.
      // This is not a problem because the signal is too distorted to be usable.
      high_search_min = 11;
      high_search_max = 35;
      low_search_min = -5;
      low_search_max = 11;
   }
   //TODO:  Or, should the 2nd arg be signal_pgid?
   connectPath (pgid, path, MSD_TMU_FILTER_10MHZ);

   EVm_SetTMUDigitizedMeasure(pgidSignalMap[zbInput],
      MSD_TMU_RISING_EDGE,
      2,          // # of events
      MSD_TMU_ABSOLUTE );
   rval |= ((EVm_TMUStart()) != MSD_OK);
   // Do we still need 2 tmuStart's after setting TED mode?
   rval |= ((EVm_TMUStart()) != MSD_OK);
   StiIDriver::WaitmSec(STD_DELAY);

   double min_level = TR_NO_FLOAT, max_level = TR_NO_FLOAT;
   for (int pulse_width_idx = 0; pulse_width_idx < pulse_width_count; pulse_width_idx ++)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return false;

      double pulse_width = pulse_widths[pulse_width_idx];
      // Args:  Signal ID, Vrange, period, pulse width, and pulse count.
      // Count == 0 means run until stopped by CPU (free-running clk).
      rval |= (EVm_StartTMUSelfTestWaveform(pgid, testRange,
            sec2tix(pulse_width*2.0), sec2tix(pulse_width), 0) != MSD_OK);
      // TODO: We can probably use smaller delays for verify, since a properly
      // compensated self-test waveform is much more stable.  See email from
      // Chris Hannaford, 2007-06-14.
      //StiIDriver::WaitmSec(STD_DELAY);
      int wait_count = (int)(pulse_width / 1e-6) * 4;

      double high_result, low_result;
      bool high_passed = level_search (pgid, Comp_Stop, path, FALSE, 0, TRUE,
                                       high_search_max, high_search_min, high_result, wait_count);

      bool low_passed = level_search (pgid, Comp_Stop, path, FALSE, 0, TRUE,
                                      low_search_min, low_search_max, low_result, wait_count);

      midpoint[pulse_width_idx] = high_result - low_result;
      snprintf (buffer, sizeof(buffer), "Slot:%d %s %s pulse width=%.0lfuS AC Compensation search",
               slot, inputNames[zbInput], rangeNames[path], pulse_width*1e6);

      if (DebugOutput)
         if (low_passed && high_passed)
            printf ("%s  low=%lf, high=%lf, pk-pk=%lf\n", buffer, low_result, high_result, midpoint[pulse_width_idx]);
         else
            printf ("%s=FAIL\n", buffer);

      // SPR 148340 - Move the Stop out of the AC compensation loop,
      // rval |= (EVm_StopTMUSelfTestWaveform (pgid) != MSD_OK);
      // TODO: We can probably use smaller delays for verify, since a properly
      // compensated self-test waveform is much more stable.  See email from
      // Chris Hannaford, 2007-06-14.
      //StiIDriver::WaitmSec(STD_DELAY);

      snprintf (buffer, sizeof(buffer), "slot:%d chan:%d %s PulseWidth:%lf %s = \n",
         slot, zbInput, rangeNames[path], pulse_width, comparatorNames[Comp_Stop]);

      if (!low_passed || !high_passed)
      {
         midpoint[pulse_width_idx] = TR_NO_FLOAT;
         failed |= TRUE;
         criteriaFloat->dlog_printf (buffer);
		 BreakOnFail::create()->now("ac comp char");
      }

      min_level = EVc_Min (min_level, midpoint[pulse_width_idx]);
      max_level = EVc_Max (max_level, midpoint[pulse_width_idx]);
   }

   // SPR 148340 - Move the Stop out of the AC compensation loop,
   // so the relays stay closed for the duration of the loop
   rval |= (EVm_StopTMUSelfTestWaveform (pgid) != MSD_OK);

   // Datalog the hardware trimpot value
   int fmt128 = ~(128 * GETTMUCRATE(pgid) );
   unsigned int regAddr = registerMap[(zbInput % 3)][path];
   unsigned int rdval;
   int32 errval;
   rdval = tr_read_int(TPA_0, regAddr, fmt128, &errval) ;
   MYASSERT(errval == 0);
   snprintf (buffer, sizeof(buffer), "%s AC Compensation char trimpot val",
            rangeNames[path]);
   SetTestID(TRIM_SETTING, /* comparator */ 0, path, /* filter */ 0,
          /* hyst */ 0, /* calpoint_idx */ 0, /* invert */ 0);
   criteriaFloat->setBounds (0.0, 255.0);
   criteriaFloat->setTarget (
      (path == MSD_TMU_BUFFERED_PATH_25V) ? FXTMU_BUFFERED_PATH_25V_NOM_TRIM :
            FXTMU_BUFFERED_PATH_100V_NOM_TRIM);
   criteriaFloat->between (DCV::SlotChannel{slot, boardChan(zbInput)},
            static_cast<double>(rdval), buffer);

   //
   // Datalog results
   snprintf (buffer, sizeof(buffer), "%s AC Compensation char", rangeNames[path]);
   SetTestID(TRIM_CHAR_OVERSHOOT, /* comparator */ 0, path, /* filter */ 0,
          /* hyst */ 0, /* calpoint_idx */ 0, /* invert */ 0);
   criteriaFloat->setBounds (trimpot_overshoot_min[path], trimpot_overshoot_max[path]);
   criteriaFloat->setTarget ( 0.0 );
   criteriaFloat->between (DCV::SlotChannel{slot, boardChan(zbInput)},
            max_level - min_level, buffer);

   if (GenerateCSVFlag)
   {
      printf ("CSV,AC_COMP:SLOT:%d,CH:%d,%s:", slot, input, rangeNames[path]);
      for (int pulse_width_idx = 0; pulse_width_idx < pulse_width_count; pulse_width_idx ++)
         printf (" %7.3f", midpoint[pulse_width_idx]);
      printf ("\n");
   }
   if (rval)
      printDriverFail ("AC Compensation");

   return rval || failed;
}

static bool check_TMU_version(unsigned int TMU_board,
      TMU_CalValues &calValues)
{

      //
      // Check for minimal required revision level
      const char *reqRevision = "AA";
      const int reqVersion = 0;
      StiFlashHeader  eeProm;
      char revisionString[10];
      int version;

      int status = EVm_InitTMU();
      if (status ==  MSD_UNSUPPORTED_HW)  {  // TMU not found
         return false;
      }

	  // SPR 124182 -- check for legal TMU configuration
	  get_tmu_config(calValues.installedTMU);
	  if (! check_tmu_config(calValues.installedTMU))
	  {
		printf ("\nFXTMU Calibration: Illegal TMU configuration.\n\n");
		return false;
	  }

      if (diagUseHW() || (TR_DEBUG(TIMING_CAL, BIT_21, FALSE)))
      {
         // Read board info for all 4 TMU boards, if present.
         EVm_ReadBoardInfo(calValues.board_SN, calValues.board_rev, calValues.board_partNum, calValues.board_version);
         version = atoi(calValues.board_version[TMU_board]);
         snprintf (revisionString, sizeof(revisionString), "%s", calValues.board_rev[TMU_board]);
         if (EVt_CONNECTED_TO_TESTER)  {
            if ((version < reqVersion) ||
                ((version == reqVersion) && (strncmp (revisionString, reqRevision, 2) < 0)))
            {
               printf ("FXTMU is not of the required revision. FXTMU Calibration requires board version %d revsion %s or higher.\n This board is version %d revision %s\n", reqVersion, reqRevision, version, revisionString);
               return false;
            }
         }
      }
      else   // simulation
      {
         for (unsigned int i=0; i<4; i++) {
            snprintf (calValues.board_SN[i], sizeof(calValues.board_SN[i]), "DEADBEEF");
         }
      }

      return true;
}

static bool check_LB_and_chicklet(unsigned int instSlot,
      bool &useExternalLB)
{
   bool forceInternalPath = false;

   if (TR_DEBUG_PROD(TIMING_CAL, BIT_1, FALSE))
      forceInternalPath = TRUE;

   //
   // Check for existence of external loadboard with chicklet and set relays on the chicklet
   useExternalLB = chickletPresent(instSlot);
   if (EVt_CONNECTED_TO_TESTER)  {
      if (!useExternalLB && !forceInternalPath)
      {
         UINT chickletSlot = getChickletSlot(instSlot);
         printf ("Error: Universal loadboard not found or FXTMU Chicklet not present in slot %d. \n", chickletSlot);
         return false;
      }
   }
   if (forceInternalPath) {
      printf ("Warning, Calibration will proceed using internal paths which will lower voltage accuracy on the direct and indirect paths\n");
      return true;
   }

   return true;
}

// Check to see if the OVI is calibrated.  Cal valid status is stored on a
// per-tester basis, not per board, so if one OVI is un-calibrated, all OVI's
// are effectively un-calibrated, and will fail this test.
static bool OviTest(const EV_Pgid& pinGroup)
{
  StiViBoard      *oviBoard;
  StiVi           *pOvi = (StiVi*) GetIDriverPointer(TH_SLOT_OVI);
  bool test_passed = true;
  const char      *testDescrip = "OVI Calibration Status";

  evPinIterator   pinLoop(pinGroup);
  pinLoop.Start();
  EV_Pgid pin = pinLoop.Next();
  const int oviSlot = GETOVISLOT(pin);

  oviBoard = (StiViBoard*) pOvi->GetBoard(oviSlot);
  CCV_STATE  calStatus = oviBoard->GetCalibrated();

  if (tr_sp->reset_flag != EVs_RUN_MODE) return(false);

  {
     if ( !EVt_CONNECTED_TO_TESTER) {
       calStatus = CCV_PASSED;
     }

	 if (calStatus != CCV_PASSED) {
	    printf("\nERROR:  OVI in slot %d is not calibrated.  Exiting!\n",
			oviSlot);
		test_passed = false;
      BreakOnFail::create()->now(testDescrip);
      return(false);
	 }
  }

  BreakInTest::create()->now(testDescrip);

  return (test_passed);

}  // OviTest()


//------------------------------------------------------------------------------
#if defined(FXTMU_TEST_METHOD)
tm_rslt FXTMP_Calibration::Execute( const EV_Pgid *pins )
{
   TestPins = pins;
   bool useExternalLB = false;
   bool rval = 0;
   DebugOutput = FALSE;
   EVm_SetTMUDebugFlag(false);
   FXTMUbreakOnFail = FXTMUbreakOnFail->create();
   FXTMUbreakInTest = FXTMUbreakInTest->create();
   criteriaFloat = new DiagCriteriaFlt;
   criteriaInt   = new DiagCriteriaInt;
   unsigned int    slot = 0; // Instrument slot
   bool oviStatus = true;


   // #include TMU_CalValues.hxx
   TMU_CalValues calFactors;

   ShmooOnFailFlag = ShmooOnFail;
   GenerateCSVFlag = GenerateCSV;

   initSignalMap();

   // Magic incantation to generate voluminous output: shmem +C31 bits timing_cal 1
   if (TR_DEBUG_PROD(TIMING_CAL, BIT_0, FALSE))
      DebugOutput = TRUE;

   // Setup
   //-------------------------------------------------------------
   Ovi* pOvi    = (Ovi*)GetIDriverPointer(TH_SLOT_OVI);
   StiSba* pSba = (StiSba*) GetIDriverPointer(TH_SLOT_SBA);

   // Use more averaging for calibration, to get enhanced accuracy.  Use less
   // in verify mode, to improve run time.  Also, customer programs
   // are typically "single shot," so we want verify to use as few samples
   // as possible, to give results more indicative of what the end user
   // will see.
   if (VerifyMode) {
#if defined(FXTMU_TEST_METHOD)
      criteriaFloat->displayTestTitle("tmu_vrf: FXTMU DC Cal Verify - TM");
#else
      criteriaFloat->displayTestTitle("tmu_vrf: FXTMU DC Cal Verify");
#endif
      averaging = 5;
   }
   else {
#if defined(FXTMU_TEST_METHOD)
      criteriaFloat->displayTestTitle("tmu_cal: FXTMU DC Cal - TM");
#else
      criteriaFloat->displayTestTitle("tmu_cal: FXTMU DC Cal");
#endif
      averaging = 5;
   }

   criteriaFloat->setDisplayType(SlotChanDisplay);
   criteriaInt->setDisplayType(SlotChanDisplay);
   // 3 actual TMU hardware inputs, plus 1 "extra" for logging board-level
   // errors.
   criteriaFloat->setChansPerSlot(4);
   criteriaInt->setChansPerSlot(4);
   criteriaFloat->setErrorPresent();


   {
      if (!VerifyMode) {
         EVm_SetTMUNominalCalFactors();
      }
      // Init all TMU boards in the testhead.
      rval |= (EVm_InitTMU() != MSD_OK);

	  get_tmu_config(calFactors.installedTMU);
	  if (! check_tmu_config(calFactors.installedTMU))
	  {
		printf ("\nFXTMP Calibration: Illegal TMU configuration.\n\n");
		return(FAIL);
	  }

      // Iterate over all configuired (i.e. all present) direct path input
      // channels in all testhead crates (12 in a maximum configuration)
      EV_Pgid         TmuAllPins((TestPins == NULL) ? (EV_Pgid::NameToPin("ALL_FXTMU")) : *TestPins);
      XS_VerifyPinGroup(TmuAllPins);
      evPinIterator   pinLoop(TmuAllPins);
      pinLoop.Start();
      for (EV_Pgid pgid = pinLoop.Next(); pinLoop.Done() == false; pgid = pinLoop.Next())
      {
         // input, pgid, pin, and zbInput are all different ways of referring
         // to the same resource.  Unfortunately, this is necessary because we
         // need to be compatible with different library function interfaces.
         unsigned int input = pgid.GetTCNum();

         // Convert TMU input ID to zero-based input:  subtract off the ~~5088
         // offset before using input as an array index.
         unsigned int zbInput = input - 1;
         MYASSERT (input   <= FXTMU_TOTAL_INPUTS_PER_TESTER);
         MYASSERT (zbInput < 12);
         MYASSERT (pgid.Valid());

         slot = GETTMUSLOT(pgid);
         // Only do the OVI cal check once per crate.
         if ((zbInput % 3) == 0)  {
            if ((oviStatus = OviTest(pgid)) == false) {
               criteriaFloat->fail(slot,0);
               return FAIL;
            }
         }

         if (check_TMU_version(GETTMUCRATE(pgid), calFactors) == false) {
            continue;
         }

         // According to the "correctable conditions" policy:  If the UILB
         // and/or chicklet are not detected, prompt the user and allow
         // him/her to correct the condition.  Keep testing and prompting
         // until the condition is corrected, or the user aborts (selects
         // "no").
         bool chickletOK = false;
         while (chickletOK == false) {
            char message[256];
            chickletOK = check_LB_and_chicklet(slot, useExternalLB);
            if (chickletOK == false) {
               snprintf(message, sizeof(message), "\nLoadboard and/or chicklet not found.\nDo you wish to try again?");
               bool calcont = (bool) (tr_error_handler (ERR_YES_NO, TIMING_CAL, ERR_TR, "!ERROR_1_STR", 0, NULL, -1, (message)));
               // A "yes" reply from the user returns true.  "No" returns false.
               // "Yes to all" and "No to all" return true, and false,
               // respectively.
               if (calcont == false) {
                  criteriaFloat->fail(slot,0);
                  return(FAIL);
               }
            }
         }

         int oviSlot = GETOVISLOT(pgid);
         pOvi->BoardInit(oviSlot);

         UINT chickletSlot = getChickletSlot(slot);

         if (tr_sp->reset_flag != EVs_RUN_MODE) {
            continue;
         }
         if (calFactors.installedTMU[GETTMUCRATE(pgid)] == false) {
            // Set cal values to zero, and skip to next loop if there's no TMU
            // installed for this input.
            calFactors.SetTrimpot25VCal(zbInput, 0);
            calFactors.SetTrimpot100VCal(zbInput, 0);
            for (int range = MSD_TMU_DIRECT_PATH;
               range <= MSD_TMU_BUFFERED_PATH_100V; range++) {
               for (int filter = MSD_TMU_FILTER_NONE;
                  filter < MSD_TMU_FILTER_NOT_SPECIFIED; filter++) {
                  // This should take care of the regular DAC's as well as the
                  // hysteresis DAC's.
                  for (int dac = MSD_TMU_INPUT_A_START;
                     dac < MSD_TMU_INVALID_DAC; dac++) {
                     calFactors.SetLevelGain (zbInput,
                        static_cast<MSD_TMU_PATH>(range),
                        static_cast<MSD_TMU_FILTER>(filter),
                        static_cast<MSD_TMU_LEVEL_DAC>(dac), 1.0);
                     calFactors.SetLevelOffset (zbInput,
                        static_cast<MSD_TMU_PATH>(range),
                        static_cast<MSD_TMU_FILTER>(filter),
                        static_cast<MSD_TMU_LEVEL_DAC>(dac), 0.0);
                     calFactors.SetHystGain (zbInput,
                        static_cast<MSD_TMU_PATH>(range),
                        static_cast<MSD_TMU_FILTER>(filter),
                        static_cast<MSD_TMU_LEVEL_DAC>(dac), 1.0);
                     calFactors.SetHystOffset (zbInput,
                        static_cast<MSD_TMU_PATH>(range),
                        static_cast<MSD_TMU_FILTER>(filter),
                        static_cast<MSD_TMU_LEVEL_DAC>(dac), 0.0);
                  }   // for dac
               }   // for filter
            }   // for range
            continue;
         }   // if installed
        g_crate = GETTMUCRATE(pgid);

#if PARALLEL_CAL
         // These objects / variables are for use with the experimental
         // parallel input calibration.  Calibrate or verify a "B" input
         // whenever an "A" input is encountered.
         unsigned int Binput, BzbInput;
         EV_Pgid Bpgid = 0;
         if (isAInput(input)) {
            Bpgid = pinLoop.Next();
            Binput   = input+1;
            BzbInput = zbInput+1;
            MYASSERT (Bpgid.Valid());
            MYASSERT (Binput   <= FXTMU_TOTAL_INPUTS_PER_TESTER);
            MYASSERT (BzbInput < 12);
           printf("Parallel input %d\n", BzbInput);
         }
#endif


         printf ("Slot %d %s\n", slot, inputNames[zbInput]); // Progress indicator

         //
         // Iterate over voltage ranges
         for (int range = MSD_TMU_DIRECT_PATH; range <= MSD_TMU_BUFFERED_PATH_100V; range++)
         //int range = MSD_TMU_DIRECT_PATH;
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) continue;

            ViSetVoltage(oviSlot, OVI_CHAN, 0.0,
              50e-3, -50e-3, VI_RANGE_16V, VI_RANGE_AUTO, VI_BAND_DEFAULT);
            pOvi->GateOn(oviSlot, OVI_CHAN);

            pOvi->Disconnect (oviSlot, OVI_CHAN);
            StiIDriver::WaitmSec(STD_DELAY);

            pOvi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
            StiIDriver::WaitmSec(STD_DELAY);

            rval |= (EVm_DisconnectTMUPath (pgid) != MSD_OK);
            StiIDriver::WaitmSec(STD_DELAY);
#if PARALLEL_CAL
            if (isAInput(input)) {
               rval |= (EVm_DisconnectTMUPath (Bpgid) != MSD_OK);
               StiIDriver::WaitmSec(STD_DELAY);
            }
#endif

            MSD_TMU_FILTER connect_filter = MSD_TMU_FILTER_100KHZ;
            if (range == MSD_TMU_DIRECT_PATH)
              connect_filter = MSD_TMU_FILTER_NONE;
            if (useExternalLB && (range == MSD_TMU_DIRECT_PATH || range == MSD_TMU_INDIRECT_PATH))
            {  // Use LOADBOARD path
               // Here's the general idea.  Close relays / switches in the
               // following locations:
               //    -> OVI
               //    -> SSBA  (backplane to pogo interface brd)
               //    -> Universal Loadboard interconnect relay
               //    -> Chicklet FET switch and indicator LED
               //    -> TMU per-channel connections via connectPath()
               //    -> TMU DUT Path switch
               //Sorry, but I didn't feel like typing a schematic in the
               //source code.

               rval |= (EVm_DisconnectTMUCalbusFromBackplane(pgid) != MSD_OK);
               StiIDriver::WaitmSec(STD_DELAY);
#if 0
               printf("LB Path OVI Imeas = %g\n", OviFVMeasureCurrent(slot, 9.0));
#endif

#if PARALLEL_CAL
               if (isTriggerInput(input)) {
                  if (connectPath (pgid, range, connect_filter))
                     return (tm_rslt)Fail;
               }
               else {
                  if (connectParallelPath (pgid, Bpgid, range, connect_filter))
                     return (tm_rslt)Fail;
               }
#else
               if (connectPath (pgid, range, connect_filter))
                  return (tm_rslt)Fail;
#endif

               // 0x6E = bits A4 and A2 low on PCA9501, closes FETs to Analog 3/4
               //DcvChicklet::SetPort(slot, 0xFE & ~(1<<IO_BIT_4));
               DcvChicklet::SetPort(slot, 0x6E);
               StiIDriver::WaitmSec(STD_DELAY);

               pOvi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
               pOvi->ConnectAnalog(oviSlot, OVI_CHAN, VI_REMOTE, VI_GATE_SWITCH);
               StiIDriver::WaitmSec(STD_DELAY);

               pOvi->GateOn(oviSlot, OVI_CHAN);
               StiIDriver::WaitmSec(STD_DELAY);

               // Connect Backplane Analog3/4 to Dut_Analog3/4
               unsigned int sbaSlot = SbaSlotForCageSlot(slot);
               pSba->SetAnalogBusRelay(sbaSlot, SBA_RELAY_DUT_ANALOGOUT3, SBA_RELAY_CLOSE);
               pSba->SetAnalogBusRelay(sbaSlot, SBA_RELAY_DUT_ANALOGOUT4, SBA_RELAY_CLOSE);

               // Connect the Loadboard Analog relays (Analog_3/4 to chicklet TP8/9)
               DcvLoadboard::ConnectAnalog3(GETTMUCRATE(pgid));

               // Must call connectPath b4 calling this, because connecPath
               // opens this switch.
               rval |= (EVm_ConnectTMUDutPath (pgid) != MSD_OK);
               StiIDriver::WaitmSec(STD_DELAY);
#if PARALLEL_CAL
               if (isAInput(input)) {
                  rval |= (EVm_ConnectTMUDutPath (Bpgid) != MSD_OK);
                  StiIDriver::WaitmSec(STD_DELAY);
               }
#endif

#if 0
               printf("LB Path OVI Imeas = %g\n", OviFVMeasureCurrent(slot, 9.0));
#endif
            }
            else
            {  // Use INTERNAL path
#if 0
               printf("Internal Path OVI Imeas = %g\n", OviFVMeasureCurrent(slot, 9.0));
#endif


#if PARALLEL_CAL
               if (isTriggerInput(input)) {
                  if (connectPath (pgid, range, connect_filter))
                     return (tm_rslt)Fail;
               }
               else {
                  if (connectParallelPath (pgid, Bpgid, range, connect_filter))
                     return (tm_rslt)Fail;
               }
#else
               if (connectPath (pgid, range, connect_filter))
                  return (tm_rslt)Fail;
#endif

               // Disconnect Backplane Analog3/4 from Dut_Analog3/4
               unsigned int sbaSlot = SbaSlotForCageSlot(slot);
               pSba->SetAnalogBusRelay(sbaSlot, SBA_RELAY_DUT_ANALOGOUT3, SBA_RELAY_OPEN);
               pSba->SetAnalogBusRelay(sbaSlot, SBA_RELAY_DUT_ANALOGOUT4, SBA_RELAY_OPEN);

               rval |= (EVm_ConnectTMUCalBusPath(pgid) != MSD_OK);
               StiIDriver::WaitmSec(STD_DELAY);
#if PARALLEL_CAL
               if (isAInput(input)) {
                  rval |= (EVm_ConnectTMUCalBusPath(Bpgid) != MSD_OK);
                  StiIDriver::WaitmSec(STD_DELAY);
               }
#endif

               DcvChicklet::SetPort(chickletSlot, 0xFF);
               StiIDriver::WaitmSec(STD_DELAY);

               pOvi->SetRelays(oviSlot, OVI_CHAN,
                  OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
               StiIDriver::WaitmSec(STD_DELAY);

               pOvi->GateOn(oviSlot, OVI_CHAN);
               StiIDriver::WaitmSec(STD_DELAY);

               // Open the Loadboard Analog relays to avoid interference
               DcvLoadboard::DisconnectAnalog3();

               rval |= (EVm_ConnectTMUCalbusToBackplane(pgid) != MSD_OK);
               StiIDriver::WaitmSec(STD_DELAY);
#if 0
               printf("Internal Path OVI Imeas = %g\n", OviFVMeasureCurrent(slot, 9.0));
#endif

            }

            //
            // trimpot calibration for 25V and 100V range. Must be run before calibrating levels and hysteresis
            if (range == MSD_TMU_BUFFERED_PATH_25V || range == MSD_TMU_BUFFERED_PATH_100V)
            {
              // We are calibrating the 25 or 100V range, so we are using internal paths
              rval |= (EVm_DisconnectTMUCalbusFromBackplane(pgid) != MSD_OK);
              StiIDriver::WaitmSec(STD_DELAY);
#if PARALLEL_CAL
               // Nothing extra needed for the "B" input, I think.
#endif

               // Connect all tmu inputs to the cal bus to create an extra load,
               // which minimizes overshoot from the self test generator.
               connectAllInputsToSelfTest(range, MSD_TMU_FILTER_10MHZ);

               int ACCompensationCalValue;
               int ACCompensationCalValueB;
               if (VerifyMode) {
                  accompensation_characterize (slot, pgid, range);
#if PARALLEL_CAL
                  if (isAInput(input)) {
                     // do AC compensation cal / verify serially.
                     accompensation_characterize (slot, Bpgid, range);
                  }
#endif
               }
               else
               {
                  if (TR_DEBUG_PROD(TIMING_CAL, BIT_2, FALSE)) {
                     printf("Warning:  using nominal AC Compensation Cal Values!\n");
                  }
                  else {
                     // This allows us to skip AC comp cal and use nominal
                     // values, for debugging purposes.
                     accompensation_calibration (slot, pgid, range, ACCompensationCalValue);
#if PARALLEL_CAL
                     // do AC compensation cal / verify serially.
                     if (isAInput(input)) {
                        // do AC compensation cal / verify serially.
                        accompensation_calibration (slot, Bpgid, range, ACCompensationCalValueB);
                     }
#endif
                  }
                  if (range == MSD_TMU_BUFFERED_PATH_25V) {
                     if (TR_DEBUG_PROD(TIMING_CAL, BIT_2, FALSE)) {
                        ACCompensationCalValue  = FXTMU_BUFFERED_PATH_25V_NOM_TRIM;
                        ACCompensationCalValueB = FXTMU_BUFFERED_PATH_25V_NOM_TRIM;
                     }
                     calFactors.SetTrimpot25VCal(zbInput, ACCompensationCalValue);
#if PARALLEL_CAL
                     calFactors.SetTrimpot25VCal(BzbInput, ACCompensationCalValueB);
#endif
                  }
                  else
                  {
                     if (TR_DEBUG_PROD(TIMING_CAL, BIT_2, FALSE)) {
                        ACCompensationCalValue  = FXTMU_BUFFERED_PATH_100V_NOM_TRIM;
                        ACCompensationCalValueB = FXTMU_BUFFERED_PATH_100V_NOM_TRIM;
                     }
                     calFactors.SetTrimpot100VCal(zbInput, ACCompensationCalValue);
#if PARALLEL_CAL
                     calFactors.SetTrimpot100VCal(BzbInput, ACCompensationCalValueB);
#endif
                  }
               }
               // We are calibrating the 25 or 100V range, so we are using internal paths
               rval |= (EVm_ConnectTMUCalbusToBackplane(pgid) != MSD_OK);
               StiIDriver::WaitmSec(STD_DELAY);
#if PARALLEL_CAL
               // Nothing extra needed for the "B" input, I think.
#endif
            }

            for (int comparator = Comp_Start; comparator <= Comp_Stop; comparator++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) continue;

               // Trigger inputs have only one comparator
               if (isTriggerInput(input) && comparator == Comp_Start) continue;

               // Note:  end condition used to be filter < InvalidFilter;
               // We now effectively have one less loop iteration for FXTMU.
               // We're not doing "FilterOpen" and "FilterNotSpecified",
               // although MSD_TMU_FILTER_NONE is probably the same thing as
               // qtmu::FilterOpen.
               //     BJW, 2007-APR-20
               for (int filter = MSD_TMU_FILTER_NONE;
                  filter < MSD_TMU_FILTER_NOT_SPECIFIED; filter++)   // Iterate over filters
               //int filter = MSD_TMU_FILTER_NONE;
               {
                  if (tr_sp->reset_flag != EVs_RUN_MODE) continue;
                  //
                  // Not all combinations of filter and range are viable, skip the ones that aren't
                  if (filter == MSD_TMU_FILTER_NONE && range != MSD_TMU_DIRECT_PATH) {
                     continue;
                  }
                  if (filter != MSD_TMU_FILTER_NONE && range == MSD_TMU_DIRECT_PATH) {
                     continue;
                  }

                  // switch relays at zero volts
                  ViSetVoltage(oviSlot, OVI_CHAN, 0.0,
                    50e-3, -50e-3, VI_RANGE_16V, VI_RANGE_AUTO, VI_BAND_DEFAULT);
                  pOvi->GateOn(oviSlot, OVI_CHAN);

#if PARALLEL_CAL
                  if (isTriggerInput(input)) {
                     if (connectPath (pgid, range, static_cast<MSD_TMU_FILTER>(filter))) {
                       return (tm_rslt)Fail;
                     }
                  }
                  else {
                     if (connectParallelPath (pgid, Bpgid, range, static_cast<MSD_TMU_FILTER>(filter))) {
                       return (tm_rslt)Fail;
                     }
                  }
#else
                  if (connectPath (pgid, range, static_cast<MSD_TMU_FILTER>(filter))) {
                    return (tm_rslt)Fail;
                  }
#endif

                  if (useExternalLB && (range == MSD_TMU_DIRECT_PATH ||
                        range == MSD_TMU_INDIRECT_PATH))
                  { // Use LOADBOARD path

                    rval |= (EVm_ConnectTMUDutPath(pgid) != MSD_OK);
                    StiIDriver::WaitmSec(STD_DELAY);
#if PARALLEL_CAL
                    if (isAInput(input)) {
                       rval |= (EVm_ConnectTMUDutPath(Bpgid) != MSD_OK);
                       StiIDriver::WaitmSec(STD_DELAY);
                    }
#endif
                  }
                  else
                  { // Use INTERNAL path

                    rval |= (EVm_ConnectTMUCalbusToBackplane(pgid) != MSD_OK);
                    StiIDriver::WaitmSec(STD_DELAY);
#if PARALLEL_CAL
                    // Nothing extra needed for the "B" input, I think.
#endif
                  }

                  if (! VerifyMode)
                  {
                     double level_gain_calc = TR_NO_FLOAT, level_offset_calc = TR_NO_FLOAT;

                     if (tr_sp->reset_flag != EVs_RUN_MODE) continue;

#if 0
                       (void) noise_char (slot, pgid, comparator,
                             range, filter);
#endif

                     bool passedlevels = false;
#if PARALLEL_CAL
                     if (isAInput(input)) {
                        passedlevels = calibrate_level_parallel (slot,
                              pgid, Bpgid, comparator, range, filter,
                              Alevel_gain_calc, Alevel_offset_calc,
                              Blevel_gain_calc, Blevel_offset_calc);
                     }
                     else {
                        passedlevels = calibrate_level (slot, pgid,
                              comparator, range, filter,
                              level_gain_calc, level_offset_calc);
                     }
#else
                     passedlevels = calibrate_level (slot, pgid,
                           comparator, range, filter,
                           level_gain_calc, level_offset_calc);
#endif

                     if (passedlevels) {
                       // set level gain/offset so we do hysteresis with calibrated levels
                       MSD_TMU_LEVEL_DAC dac = GetDAC(input, comparator);
                       calFactors.SetLevelGain (zbInput, static_cast<MSD_TMU_PATH>(range),
                          static_cast<MSD_TMU_FILTER>(filter), dac, level_gain_calc);
                       calFactors.SetLevelOffset (zbInput, static_cast<MSD_TMU_PATH>(range),
                          static_cast<MSD_TMU_FILTER>(filter), dac, level_offset_calc);
                     }

                     double hyst_gain = TR_NO_FLOAT, hyst_offset = TR_NO_FLOAT;
                     if (tr_sp->reset_flag != EVs_RUN_MODE) continue;

                     bool passedhyst = false;
#if PARALLEL_CAL
                     if (isAInput(input)) {
                        passedhyst = calibrate_hysteresis_parallel (slot,
                              pgid, Bpgid, comparator, range, filter,
                              Ahyst_gain, Ahyst_offset, Bhyst_gain, Bhyst_offset );
                     }
                     else {
                        passedhyst = calibrate_hysteresis (slot, pgid,
                              comparator, range, filter, hyst_gain, hyst_offset);
                     }
#else
                     passedhyst = calibrate_hysteresis (slot, pgid,
                           comparator, range, filter, hyst_gain, hyst_offset);
#endif

                     if (passedhyst) {
                       MSD_TMU_LEVEL_DAC hystDac = GetHystDAC(input, comparator);
                       calFactors.SetHystGain (zbInput, static_cast<MSD_TMU_PATH>(range),
                          static_cast<MSD_TMU_FILTER>(filter), hystDac, hyst_gain);
                       calFactors.SetHystOffset (zbInput, static_cast<MSD_TMU_PATH>(range),
                          static_cast<MSD_TMU_FILTER>(filter), hystDac, hyst_offset);
                     }
                  }

                  // Verify immediately after cal, regardless of 'VerifyMode'.
                  // This approach (load cal data, verify one item, unload cal
                  // data) is rather inefficient, but it should do the job.
                  // BJW, 2007-06-20
                  else    // VerifyMode == true
                  {
#if 0
                     // Load latest cal values into the TMU driver library.
                     // Only need to do this when running verify immediately
                     // after each calibration measurement.
                     (void) EVm_LoadTMUCalFactors(&calFactors);
#endif

#if PARALLEL_CAL
                     if (isAInput(input)) {
                        bool passed =
                           characterizeParallel (slot, pgid, Bpgid,
                              comparator, range, filter);
                     }
                     else {
                        bool passed =
                           characterize (slot, pgid, comparator, range, filter);
                     }
#else
                     bool passed =
                        characterize (slot, pgid, comparator, range, filter);
#endif

                     // Restore nominal cal values before proceeding to the
                     // next calibration item.
                     if (!VerifyMode) {
                        EVm_SetTMUNominalCalFactors();
                     }
                  }
               } // for filter
            } // for comparator
         } // for range

         // switch relays at zero volts
         ViSetVoltage(oviSlot, OVI_CHAN, 0.0,
           50e-3, -50e-3, VI_RANGE_16V, VI_RANGE_AUTO, VI_BAND_DEFAULT);
         pOvi->GateOn(oviSlot, OVI_CHAN);
         StiIDriver::WaitmSec(STD_DELAY);

         // Disconnect the input from the calbus or DUT
         rval |= (EVm_DisconnectTMUPath(pgid) != MSD_OK);
         StiIDriver::WaitmSec(STD_DELAY);
#if PARALLEL_CAL
         if (isAInput(input)) {
            rval |= (EVm_DisconnectTMUPath(Bpgid) != MSD_OK);
            StiIDriver::WaitmSec(STD_DELAY);
         }
#endif

         EVm_DisconnectTMUCalbusFromBackplane(pgid);
#if PARALLEL_CAL
         // Nothing extra needed for the "B" input, I think.
#endif

         pOvi->Disconnect(oviSlot, OVI_CHAN);
         StiIDriver::WaitmSec(STD_DELAY);

         pOvi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
         StiIDriver::WaitmSec(STD_DELAY);

         // Disconnect the Loadboard Analog relays (Analog_3/4 to chicklet
         // TP8/9)
         DcvChicklet::SetPort(chickletSlot, 0xFF);
         DcvLoadboard::DisconnectAnalog3();
         StiIDriver::WaitmSec(STD_DELAY);

         // Disconnect Backplane Analog3/4 from Dut_Analog3/4
         unsigned int sbaSlot = SbaSlotForCageSlot(slot);
         pSba->SetAnalogBusRelay(sbaSlot, SBA_RELAY_DUT_ANALOGOUT3, SBA_RELAY_OPEN);
         pSba->SetAnalogBusRelay(sbaSlot, SBA_RELAY_DUT_ANALOGOUT4, SBA_RELAY_OPEN);

      } // for (int input...


      // Don't save cal file if the user clicked "reset".
      if ((! VerifyMode) && (tr_sp->reset_flag == EVs_RUN_MODE))
      {
         VFile  cal(512, "TimeCal::CTMU_Calibration", TRUE);

         // Save cal factors (or put them in table, etc, whatever)
         // I probably need to integrate this with the cal file writing in
         // timecal_TMU.cxx.   BJW, 2007-APR-24.

         // Read in existing cal data from disk, and preserve the timing cal
         // data (i.e. all data not generated by this cal program).  In other
         // words, we need to merge the timing cal data with the DC cal data,
         // before saving the new cal file.
         {
         TMU_CalValues previousCalValues;
            if (cal.fileopen("CTMU", m_testHeadNum, "r")) {
                previousCalValues.ascii_read(cal.file);
                cal.fileclose();
            }
            memcpy(&calFactors.digital_input,
               &previousCalValues.digital_input,
               sizeof(calFactors.digital_input));
            memcpy(&calFactors.sys_cal_timestamp,
               &previousCalValues.sys_cal_timestamp,
               sizeof(calFactors.sys_cal_timestamp));
            memcpy(&calFactors.TED_offset,
               &previousCalValues.TED_offset,
               sizeof(calFactors.TED_offset));
            memcpy(&calFactors.TED160_offset,
               &previousCalValues.TED160_offset,
               sizeof(calFactors.TED160_offset));
         }

         criteriaFloat->printf("Writing new CTMU cal factors to disk\n");

         if (cal.fileopen("CTMU", m_testHeadNum, "w")) {
            criteriaFloat->printf("Saving to file %s\n", cal.path);
            calFactors.ascii_write(cal.file);
            cal.fileclose();
         }
#if 0   // TEST_FILE_IO
         {
         TMU_CalValues testCalValues;
          if (cal.fileopen("CTMU", m_testHeadNum, "r")) {
             printf("Reading data from cal file\n");
             testCalValues.ascii_read(cal.file);
             printf("Dumping data from cal file to stdout\n");
             testCalValues.ascii_write(stdout);
             cal.fileclose();
          }
         }
#endif
      }


      //
      // Trigger StepTech/Testscape infrastructure to save the cal file
      // possible choices for calState:  CCV_FAILED, CCV_PASSED, CCV_ABORTED, CCV_NOT_RUN, CCV_INCOMPLETE, CCV_NONE <- this assumes there is no cal
      //selection, it assumes there is no cal
      CCV_STATE calState = CCV_NOT_RUN;
      if ((tr_sp->reset_flag != EVs_RUN_MODE))
      {
         calState = CCV_ABORTED;
      }
      else
      {
         switch (criteriaFloat->getTestResult()) // not ideal because datalog result is cumulative across boards
         {
            case PASS: calState = CCV_PASSED; break;
            case FAIL: calState = CCV_FAILED; break;
            case NO_TEST: calState = CCV_NOT_RUN; break;
            default: calState = CCV_NOT_RUN;
         }
      }
#if 0
      // TODO:  I need to provide this ...

      // I'm not providing FXTMU equivalent code for this.  I think
      // timecal_TMU.cxx should handle updating of the calibrated flag.
      qtmu->SetCalibrated(calState);
      qtmu->SetLastCalTime();
      qtmu->SetLastCalTemperature(IDriver::ReadTemperature(slot));
      StiDeviceTestObject::UpdateCalibration(slot);
#endif
   } //

   tm_rslt result = criteriaFloat->getTestResult();
   criteriaFloat->displayTestSummary();
   delete criteriaFloat;

   return result;

} // FXTMU_Calibration::Execute */
#else
tm_rslt FXTMU_Calibration::Execute( const EV_Pgid *pins )
{
   TestPins = pins;
   bool useExternalLB = false;
   bool rval = 0;
   DebugOutput = FALSE;
   EVm_SetTMUDebugFlag(false);
   FXTMUbreakOnFail = FXTMUbreakOnFail->create();
   FXTMUbreakInTest = FXTMUbreakInTest->create();
   criteriaFloat = new DiagCriteriaFlt;
   criteriaInt   = new DiagCriteriaInt;
   int    slot = 0; // Instrument slot
   bool oviStatus = true;


   // #include TMU_CalValues.hxx
   TMU_CalValues calFactors;

   ShmooOnFailFlag = ShmooOnFail;
   GenerateCSVFlag = GenerateCSV;

   initSignalMap();

   // Magic incantation to generate voluminous output: shmem +C31 bits timing_cal 1
   if (TR_DEBUG_PROD(TIMING_CAL, BIT_0, FALSE))
      DebugOutput = TRUE;

   // Setup
   //-------------------------------------------------------------
   Ovi* pOvi    = (Ovi*)GetIDriverPointer(TH_SLOT_OVI);
   StiSba* pSba = (StiSba*) GetIDriverPointer(TH_SLOT_SBA);

   // Use more averaging for calibration, to get enhanced accuracy.  Use less
   // in verify mode, to improve run time.  Also, customer programs
   // are typically "single shot," so we want verify to use as few samples
   // as possible, to give results more indicative of what the end user
   // will see.
   if (VerifyMode) {
#if defined(FXTMU_TEST_METHOD)
      criteriaFloat->displayTestTitle("tmu_vrf: FXTMU DC Cal Verify - TM");
#else
      criteriaFloat->displayTestTitle("tmu_vrf: FXTMU DC Cal Verify");
#endif
      averaging = 5;
   }
   else {
#if defined(FXTMU_TEST_METHOD)
      criteriaFloat->displayTestTitle("tmu_cal: FXTMU DC Cal - TM");
#else
      criteriaFloat->displayTestTitle("tmu_cal: FXTMU DC Cal");
#endif
      averaging = 5;
   }

   criteriaFloat->setDisplayType(SlotChanDisplay);
   criteriaInt->setDisplayType(SlotChanDisplay);
   // 3 actual TMU hardware inputs, plus 1 "extra" for logging board-level
   // errors.
   criteriaFloat->setChansPerSlot(4);
   criteriaInt->setChansPerSlot(4);
   criteriaFloat->setErrorPresent();


   {
      if (!VerifyMode) {
         EVm_SetTMUNominalCalFactors();
      }
      // Init all TMU boards in the testhead.
      rval |= (EVm_InitTMU() != MSD_OK);

	  get_tmu_config(calFactors.installedTMU);
	  if (! check_tmu_config(calFactors.installedTMU))
	  {
		printf ("\nFXTMP Calibration: Illegal TMU configuration.\n\n");
		return(FAIL);
	  }

      // Iterate over all configuired (i.e. all present) direct path input
      // channels in all testhead crates (12 in a maximum configuration)
      EV_Pgid         TmuAllPins((TestPins == NULL) ? (EV_Pgid::NameToPin("ALL_FXTMU")) : *TestPins);
      XS_VerifyPinGroup(TmuAllPins);
      evPinIterator   pinLoop(TmuAllPins);
      pinLoop.Start();
      for (EV_Pgid pgid = pinLoop.Next(); pinLoop.Done() == false; pgid = pinLoop.Next())
      {
         // input, pgid, pin, and zbInput are all different ways of referring
         // to the same resource.  Unfortunately, this is necessary because we
         // need to be compatible with different library function interfaces.
         unsigned int input = pgid.GetTCNum();

         // Convert TMU input ID to zero-based input:  subtract off the ~~5088
         // offset before using input as an array index.
         unsigned int zbInput = input - 1;
         MYASSERT (input   <= FXTMU_TOTAL_INPUTS_PER_TESTER);
         MYASSERT (zbInput < 12);
         MYASSERT (pgid.Valid());

         slot = GETTMUSLOT(pgid);
         // Only do the OVI cal check once per crate.
         if ((zbInput % 3) == 0)  {
            if ((oviStatus = OviTest(pgid)) == false) {
               criteriaFloat->fail(DCV::SlotChannel{slot,0});
               return FAIL;
            }
         }

         if (check_TMU_version(GETTMUCRATE(pgid), calFactors) == false) {
            continue;
         }

         // According to the "correctable conditions" policy:  If the UILB
         // and/or chicklet are not detected, prompt the user and allow
         // him/her to correct the condition.  Keep testing and prompting
         // until the condition is corrected, or the user aborts (selects
         // "no").
         bool chickletOK = false;
         while (chickletOK == false) {
            char message[256];
            chickletOK = check_LB_and_chicklet(slot, useExternalLB);
            if (chickletOK == false) {
               snprintf(message, sizeof(message), "\nLoadboard and/or chicklet not found.\nDo you wish to try again?");
               bool calcont = (bool) (tr_error_handler (ERR_YES_NO, TIMING_CAL, ERR_TR, "!ERROR_1_STR", 0, NULL, -1, (message)));
               // A "yes" reply from the user returns true.  "No" returns false.
               // "Yes to all" and "No to all" return true, and false,
               // respectively.
               if (calcont == false) {
                  criteriaFloat->fail(DCV::SlotChannel{slot,0});
                  return(FAIL);
               }
            }
         }

         int oviSlot = GETOVISLOT(pgid);
         pOvi->BoardInit(oviSlot);

         UINT chickletSlot = getChickletSlot(slot);

         if (tr_sp->reset_flag != EVs_RUN_MODE) {
            continue;
         }
         if (calFactors.installedTMU[GETTMUCRATE(pgid)] == false) {
            // Set cal values to zero, and skip to next loop if there's no TMU
            // installed for this input.
            calFactors.SetTrimpot25VCal(zbInput, 0);
            calFactors.SetTrimpot100VCal(zbInput, 0);
            for (int range = MSD_TMU_DIRECT_PATH;
               range <= MSD_TMU_BUFFERED_PATH_100V; range++) {
               for (int filter = MSD_TMU_FILTER_NONE;
                  filter < MSD_TMU_FILTER_NOT_SPECIFIED; filter++) {
                  // This should take care of the regular DAC's as well as the
                  // hysteresis DAC's.
                  for (int dac = MSD_TMU_INPUT_A_START;
                     dac < MSD_TMU_INVALID_DAC; dac++) {
                     calFactors.SetLevelGain (zbInput,
                        static_cast<MSD_TMU_PATH>(range),
                        static_cast<MSD_TMU_FILTER>(filter),
                        static_cast<MSD_TMU_LEVEL_DAC>(dac), 1.0);
                     calFactors.SetLevelOffset (zbInput,
                        static_cast<MSD_TMU_PATH>(range),
                        static_cast<MSD_TMU_FILTER>(filter),
                        static_cast<MSD_TMU_LEVEL_DAC>(dac), 0.0);
                     calFactors.SetHystGain (zbInput,
                        static_cast<MSD_TMU_PATH>(range),
                        static_cast<MSD_TMU_FILTER>(filter),
                        static_cast<MSD_TMU_LEVEL_DAC>(dac), 1.0);
                     calFactors.SetHystOffset (zbInput,
                        static_cast<MSD_TMU_PATH>(range),
                        static_cast<MSD_TMU_FILTER>(filter),
                        static_cast<MSD_TMU_LEVEL_DAC>(dac), 0.0);
                  }   // for dac
               }   // for filter
            }   // for range
            continue;
         }   // if installed
        g_crate = GETTMUCRATE(pgid);

#if PARALLEL_CAL
         // These objects / variables are for use with the experimental
         // parallel input calibration.  Calibrate or verify a "B" input
         // whenever an "A" input is encountered.
         unsigned int Binput, BzbInput;
         EV_Pgid Bpgid = 0;
         if (isAInput(input)) {
            Bpgid = pinLoop.Next();
            Binput   = input+1;
            BzbInput = zbInput+1;
            MYASSERT (Bpgid.Valid());
            MYASSERT (Binput   <= FXTMU_TOTAL_INPUTS_PER_TESTER);
            MYASSERT (BzbInput < 12);
           printf("Parallel input %d\n", BzbInput);
         }
#endif


         printf ("Slot %d %s\n", slot, inputNames[zbInput]); // Progress indicator

         //
         // Iterate over voltage ranges
         for (int range = MSD_TMU_DIRECT_PATH; range <= MSD_TMU_BUFFERED_PATH_100V; range++)
         //int range = MSD_TMU_DIRECT_PATH;
         {
            if (tr_sp->reset_flag != EVs_RUN_MODE) continue;

            ViSetVoltage(oviSlot, OVI_CHAN, 0.0,
              50e-3, -50e-3, VI_RANGE_16V, VI_RANGE_AUTO, VI_BAND_DEFAULT);
            pOvi->GateOn(oviSlot, OVI_CHAN);

            pOvi->Disconnect (oviSlot, OVI_CHAN);
            StiIDriver::WaitmSec(STD_DELAY);

            pOvi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
            StiIDriver::WaitmSec(STD_DELAY);

            rval |= (EVm_DisconnectTMUPath (pgid) != MSD_OK);
            StiIDriver::WaitmSec(STD_DELAY);
#if PARALLEL_CAL
            if (isAInput(input)) {
               rval |= (EVm_DisconnectTMUPath (Bpgid) != MSD_OK);
               StiIDriver::WaitmSec(STD_DELAY);
            }
#endif

            MSD_TMU_FILTER connect_filter = MSD_TMU_FILTER_100KHZ;
            if (range == MSD_TMU_DIRECT_PATH)
              connect_filter = MSD_TMU_FILTER_NONE;
            if (useExternalLB && (range == MSD_TMU_DIRECT_PATH || range == MSD_TMU_INDIRECT_PATH))
            {  // Use LOADBOARD path
               // Here's the general idea.  Close relays / switches in the
               // following locations:
               //    -> OVI
               //    -> SSBA  (backplane to pogo interface brd)
               //    -> Universal Loadboard interconnect relay
               //    -> Chicklet FET switch and indicator LED
               //    -> TMU per-channel connections via connectPath()
               //    -> TMU DUT Path switch
               //Sorry, but I didn't feel like typing a schematic in the
               //source code.

               rval |= (EVm_DisconnectTMUCalbusFromBackplane(pgid) != MSD_OK);
               StiIDriver::WaitmSec(STD_DELAY);
#if 0
               printf("LB Path OVI Imeas = %g\n", OviFVMeasureCurrent(slot, 9.0));
#endif

#if PARALLEL_CAL
               if (isTriggerInput(input)) {
                  if (connectPath (pgid, range, connect_filter))
                     return (tm_rslt)Fail;
               }
               else {
                  if (connectParallelPath (pgid, Bpgid, range, connect_filter))
                     return (tm_rslt)Fail;
               }
#else
               if (connectPath (pgid, range, connect_filter))
                  return (tm_rslt)Fail;
#endif

               // 0x6E = bits A4 and A2 low on PCA9501, closes FETs to Analog 3/4
               //DcvChicklet::SetPort(slot, 0xFE & ~(1<<IO_BIT_4));
               DcvChicklet::SetPort(slot, 0x6E);
               StiIDriver::WaitmSec(STD_DELAY);

               pOvi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
               pOvi->ConnectAnalog(oviSlot, OVI_CHAN, VI_REMOTE, VI_GATE_SWITCH);
               StiIDriver::WaitmSec(STD_DELAY);

               pOvi->GateOn(oviSlot, OVI_CHAN);
               StiIDriver::WaitmSec(STD_DELAY);

               // Connect Backplane Analog3/4 to Dut_Analog3/4
               unsigned int sbaSlot = SbaSlotForCageSlot(slot);
               pSba->SetAnalogBusRelay(sbaSlot, SBA_RELAY_DUT_ANALOGOUT3, SBA_RELAY_CLOSE);
               pSba->SetAnalogBusRelay(sbaSlot, SBA_RELAY_DUT_ANALOGOUT4, SBA_RELAY_CLOSE);

               // Connect the Loadboard Analog relays (Analog_3/4 to chicklet TP8/9)
               DcvLoadboard::ConnectAnalog3(GETTMUCRATE(pgid));

               // Must call connectPath b4 calling this, because connecPath
               // opens this switch.
               rval |= (EVm_ConnectTMUDutPath (pgid) != MSD_OK);
               StiIDriver::WaitmSec(STD_DELAY);
#if PARALLEL_CAL
               if (isAInput(input)) {
                  rval |= (EVm_ConnectTMUDutPath (Bpgid) != MSD_OK);
                  StiIDriver::WaitmSec(STD_DELAY);
               }
#endif

#if 0
               printf("LB Path OVI Imeas = %g\n", OviFVMeasureCurrent(slot, 9.0));
#endif
            }
            else
            {  // Use INTERNAL path
#if 0
               printf("Internal Path OVI Imeas = %g\n", OviFVMeasureCurrent(slot, 9.0));
#endif


#if PARALLEL_CAL
               if (isTriggerInput(input)) {
                  if (connectPath (pgid, range, connect_filter))
                     return (tm_rslt)Fail;
               }
               else {
                  if (connectParallelPath (pgid, Bpgid, range, connect_filter))
                     return (tm_rslt)Fail;
               }
#else
               if (connectPath (pgid, range, connect_filter))
                  return (tm_rslt)Fail;
#endif

               // Disconnect Backplane Analog3/4 from Dut_Analog3/4
               unsigned int sbaSlot = SbaSlotForCageSlot(slot);
               pSba->SetAnalogBusRelay(sbaSlot, SBA_RELAY_DUT_ANALOGOUT3, SBA_RELAY_OPEN);
               pSba->SetAnalogBusRelay(sbaSlot, SBA_RELAY_DUT_ANALOGOUT4, SBA_RELAY_OPEN);

               rval |= (EVm_ConnectTMUCalBusPath(pgid) != MSD_OK);
               StiIDriver::WaitmSec(STD_DELAY);
#if PARALLEL_CAL
               if (isAInput(input)) {
                  rval |= (EVm_ConnectTMUCalBusPath(Bpgid) != MSD_OK);
                  StiIDriver::WaitmSec(STD_DELAY);
               }
#endif

               DcvChicklet::SetPort(chickletSlot, 0xFF);
               StiIDriver::WaitmSec(STD_DELAY);

               pOvi->SetRelays(oviSlot, OVI_CHAN,
                  OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);
               StiIDriver::WaitmSec(STD_DELAY);

               pOvi->GateOn(oviSlot, OVI_CHAN);
               StiIDriver::WaitmSec(STD_DELAY);

               // Open the Loadboard Analog relays to avoid interference
               DcvLoadboard::DisconnectAnalog3();

               rval |= (EVm_ConnectTMUCalbusToBackplane(pgid) != MSD_OK);
               StiIDriver::WaitmSec(STD_DELAY);
#if 0
               printf("Internal Path OVI Imeas = %g\n", OviFVMeasureCurrent(slot, 9.0));
#endif

            }

            //
            // trimpot calibration for 25V and 100V range. Must be run before calibrating levels and hysteresis
            if (range == MSD_TMU_BUFFERED_PATH_25V || range == MSD_TMU_BUFFERED_PATH_100V)
            {
              // We are calibrating the 25 or 100V range, so we are using internal paths
              rval |= (EVm_DisconnectTMUCalbusFromBackplane(pgid) != MSD_OK);
              StiIDriver::WaitmSec(STD_DELAY);
#if PARALLEL_CAL
               // Nothing extra needed for the "B" input, I think.
#endif

               // Connect all tmu inputs to the cal bus to create an extra load,
               // which minimizes overshoot from the self test generator.
               connectAllInputsToSelfTest(range, MSD_TMU_FILTER_10MHZ);

               int ACCompensationCalValue;
#if PARALLEL_CAL
               int ACCompensationCalValueB;
#endif
               if (VerifyMode) {
                  accompensation_characterize (slot, pgid, range);
#if PARALLEL_CAL
                  if (isAInput(input)) {
                     // do AC compensation cal / verify serially.
                     accompensation_characterize (slot, Bpgid, range);
                  }
#endif
               }
               else
               {
                  if (TR_DEBUG_PROD(TIMING_CAL, BIT_2, FALSE)) {
                     printf("Warning:  using nominal AC Compensation Cal Values!\n");
                  }
                  else {
                     // This allows us to skip AC comp cal and use nominal
                     // values, for debugging purposes.
                     accompensation_calibration (slot, pgid, range, ACCompensationCalValue);
#if PARALLEL_CAL
                     // do AC compensation cal / verify serially.
                     if (isAInput(input)) {
                        // do AC compensation cal / verify serially.
                        accompensation_calibration (slot, Bpgid, range, ACCompensationCalValueB);
                     }
#endif
                  }
                  if (range == MSD_TMU_BUFFERED_PATH_25V) {
                     if (TR_DEBUG_PROD(TIMING_CAL, BIT_2, FALSE)) {
                        ACCompensationCalValue  = FXTMU_BUFFERED_PATH_25V_NOM_TRIM;
#if PARALLEL_CAL
                        ACCompensationCalValueB = FXTMU_BUFFERED_PATH_25V_NOM_TRIM;
#endif
                     }
                     calFactors.SetTrimpot25VCal(zbInput, ACCompensationCalValue);
#if PARALLEL_CAL
                     calFactors.SetTrimpot25VCal(BzbInput, ACCompensationCalValueB);
#endif
                  }
                  else
                  {
                     if (TR_DEBUG_PROD(TIMING_CAL, BIT_2, FALSE)) {
                        ACCompensationCalValue  = FXTMU_BUFFERED_PATH_100V_NOM_TRIM;
#if PARALLEL_CAL
                        ACCompensationCalValueB = FXTMU_BUFFERED_PATH_100V_NOM_TRIM;
#endif
                     }
                     calFactors.SetTrimpot100VCal(zbInput, ACCompensationCalValue);
#if PARALLEL_CAL
                     calFactors.SetTrimpot100VCal(BzbInput, ACCompensationCalValueB);
#endif
                  }
               }
               // We are calibrating the 25 or 100V range, so we are using internal paths
               rval |= (EVm_ConnectTMUCalbusToBackplane(pgid) != MSD_OK);
               StiIDriver::WaitmSec(STD_DELAY);
#if PARALLEL_CAL
               // Nothing extra needed for the "B" input, I think.
#endif
            }

            for (int comparator = Comp_Start; comparator <= Comp_Stop; comparator++)
            {
               if (tr_sp->reset_flag != EVs_RUN_MODE) continue;

               // Trigger inputs have only one comparator
               if (isTriggerInput(input) && comparator == Comp_Start) continue;

               // Note:  end condition used to be filter < InvalidFilter;
               // We now effectively have one less loop iteration for FXTMU.
               // We're not doing "FilterOpen" and "FilterNotSpecified",
               // although MSD_TMU_FILTER_NONE is probably the same thing as
               // qtmu::FilterOpen.
               //     BJW, 2007-APR-20
               for (int filter = MSD_TMU_FILTER_NONE;
                  filter < MSD_TMU_FILTER_NOT_SPECIFIED; filter++)   // Iterate over filters
               //int filter = MSD_TMU_FILTER_NONE;
               {
                  if (tr_sp->reset_flag != EVs_RUN_MODE) continue;
                  //
                  // Not all combinations of filter and range are viable, skip the ones that aren't
                  if (filter == MSD_TMU_FILTER_NONE && range != MSD_TMU_DIRECT_PATH) {
                     continue;
                  }
                  if (filter != MSD_TMU_FILTER_NONE && range == MSD_TMU_DIRECT_PATH) {
                     continue;
                  }

                  // switch relays at zero volts
                  ViSetVoltage(oviSlot, OVI_CHAN, 0.0,
                    50e-3, -50e-3, VI_RANGE_16V, VI_RANGE_AUTO, VI_BAND_DEFAULT);
                  pOvi->GateOn(oviSlot, OVI_CHAN);

#if PARALLEL_CAL
                  if (isTriggerInput(input)) {
                     if (connectPath (pgid, range, static_cast<MSD_TMU_FILTER>(filter))) {
                       return (tm_rslt)Fail;
                     }
                  }
                  else {
                     if (connectParallelPath (pgid, Bpgid, range, static_cast<MSD_TMU_FILTER>(filter))) {
                       return (tm_rslt)Fail;
                     }
                  }
#else
                  if (connectPath (pgid, range, static_cast<MSD_TMU_FILTER>(filter))) {
                    return (tm_rslt)Fail;
                  }
#endif

                  if (useExternalLB && (range == MSD_TMU_DIRECT_PATH ||
                        range == MSD_TMU_INDIRECT_PATH))
                  { // Use LOADBOARD path

                    rval |= (EVm_ConnectTMUDutPath(pgid) != MSD_OK);
                    StiIDriver::WaitmSec(STD_DELAY);
#if PARALLEL_CAL
                    if (isAInput(input)) {
                       rval |= (EVm_ConnectTMUDutPath(Bpgid) != MSD_OK);
                       StiIDriver::WaitmSec(STD_DELAY);
                    }
#endif
                  }
                  else
                  { // Use INTERNAL path

                    rval |= (EVm_ConnectTMUCalbusToBackplane(pgid) != MSD_OK);
                    StiIDriver::WaitmSec(STD_DELAY);
#if PARALLEL_CAL
                    // Nothing extra needed for the "B" input, I think.
#endif
                  }

                  if (! VerifyMode)
                  {
                     double level_gain_calc = TR_NO_FLOAT, level_offset_calc = TR_NO_FLOAT;

                     if (tr_sp->reset_flag != EVs_RUN_MODE) continue;

#if 0
                       (void) noise_char (slot, pgid, comparator,
                             range, filter);
#endif

                     bool passedlevels = false;
#if PARALLEL_CAL
                     if (isAInput(input)) {
                        passedlevels = calibrate_level_parallel (slot,
                              pgid, Bpgid, comparator, range, filter,
                              Alevel_gain_calc, Alevel_offset_calc,
                              Blevel_gain_calc, Blevel_offset_calc);
                     }
                     else {
                        passedlevels = calibrate_level (slot, pgid,
                              comparator, range, filter,
                              level_gain_calc, level_offset_calc);
                     }
#else
                     passedlevels = calibrate_level (slot, pgid,
                           comparator, range, filter,
                           level_gain_calc, level_offset_calc);
#endif

                     if (passedlevels) {
                       // set level gain/offset so we do hysteresis with calibrated levels
                       MSD_TMU_LEVEL_DAC dac = GetDAC(input, comparator);
                       calFactors.SetLevelGain (zbInput, static_cast<MSD_TMU_PATH>(range),
                          static_cast<MSD_TMU_FILTER>(filter), dac, level_gain_calc);
                       calFactors.SetLevelOffset (zbInput, static_cast<MSD_TMU_PATH>(range),
                          static_cast<MSD_TMU_FILTER>(filter), dac, level_offset_calc);
                     }

                     double hyst_gain = TR_NO_FLOAT, hyst_offset = TR_NO_FLOAT;
                     if (tr_sp->reset_flag != EVs_RUN_MODE) continue;

                     bool passedhyst = false;
#if PARALLEL_CAL
                     if (isAInput(input)) {
                        passedhyst = calibrate_hysteresis_parallel (slot,
                              pgid, Bpgid, comparator, range, filter,
                              Ahyst_gain, Ahyst_offset, Bhyst_gain, Bhyst_offset );
                     }
                     else {
                        passedhyst = calibrate_hysteresis (slot, pgid,
                              comparator, range, filter, hyst_gain, hyst_offset);
                     }
#else
                     passedhyst = calibrate_hysteresis (slot, pgid,
                           comparator, range, filter, hyst_gain, hyst_offset);
#endif

                     if (passedhyst) {
                       MSD_TMU_LEVEL_DAC hystDac = GetHystDAC(input, comparator);
                       calFactors.SetHystGain (zbInput, static_cast<MSD_TMU_PATH>(range),
                          static_cast<MSD_TMU_FILTER>(filter), hystDac, hyst_gain);
                       calFactors.SetHystOffset (zbInput, static_cast<MSD_TMU_PATH>(range),
                          static_cast<MSD_TMU_FILTER>(filter), hystDac, hyst_offset);
                     }
                  }

                  // Verify immediately after cal, regardless of 'VerifyMode'.
                  // This approach (load cal data, verify one item, unload cal
                  // data) is rather inefficient, but it should do the job.
                  // BJW, 2007-06-20
                  else    // VerifyMode == true
                  {
#if 0
                     // Load latest cal values into the TMU driver library.
                     // Only need to do this when running verify immediately
                     // after each calibration measurement.
                     (void) EVm_LoadTMUCalFactors(&calFactors);
#endif

#if PARALLEL_CAL
                     if (isAInput(input)) {
                        bool passed =
                           characterizeParallel (slot, pgid, Bpgid,
                              comparator, range, filter);
                     }
                     else {
                        bool passed =
                           characterize (slot, pgid, comparator, range, filter);
                     }
#else
                     bool passed =
                        characterize (slot, pgid, comparator, range, filter);
#endif

                     // Restore nominal cal values before proceeding to the
                     // next calibration item.
                     if (!VerifyMode) {
                        EVm_SetTMUNominalCalFactors();
                     }
                  }
               } // for filter
            } // for comparator
         } // for range

         // switch relays at zero volts
         ViSetVoltage(oviSlot, OVI_CHAN, 0.0,
           50e-3, -50e-3, VI_RANGE_16V, VI_RANGE_AUTO, VI_BAND_DEFAULT);
         pOvi->GateOn(oviSlot, OVI_CHAN);
         StiIDriver::WaitmSec(STD_DELAY);

         // Disconnect the input from the calbus or DUT
         rval |= (EVm_DisconnectTMUPath(pgid) != MSD_OK);
         StiIDriver::WaitmSec(STD_DELAY);
#if PARALLEL_CAL
         if (isAInput(input)) {
            rval |= (EVm_DisconnectTMUPath(Bpgid) != MSD_OK);
            StiIDriver::WaitmSec(STD_DELAY);
         }
#endif

         EVm_DisconnectTMUCalbusFromBackplane(pgid);
#if PARALLEL_CAL
         // Nothing extra needed for the "B" input, I think.
#endif

         pOvi->Disconnect(oviSlot, OVI_CHAN);
         StiIDriver::WaitmSec(STD_DELAY);

         pOvi->ConnectLocalGroundSense(oviSlot, VI_RELAY_CLOSE);
         StiIDriver::WaitmSec(STD_DELAY);

         // Disconnect the Loadboard Analog relays (Analog_3/4 to chicklet
         // TP8/9)
         DcvChicklet::SetPort(chickletSlot, 0xFF);
         DcvLoadboard::DisconnectAnalog3();
         StiIDriver::WaitmSec(STD_DELAY);

         // Disconnect Backplane Analog3/4 from Dut_Analog3/4
         unsigned int sbaSlot = SbaSlotForCageSlot(slot);
         pSba->SetAnalogBusRelay(sbaSlot, SBA_RELAY_DUT_ANALOGOUT3, SBA_RELAY_OPEN);
         pSba->SetAnalogBusRelay(sbaSlot, SBA_RELAY_DUT_ANALOGOUT4, SBA_RELAY_OPEN);

      } // for (int input...


      // Don't save cal file if the user clicked "reset".
      if ((! VerifyMode) && (tr_sp->reset_flag == EVs_RUN_MODE))
      {
         VFile  cal(512, "TimeCal::CTMU_Calibration", TRUE);

         // Save cal factors (or put them in table, etc, whatever)
         // I probably need to integrate this with the cal file writing in
         // timecal_TMU.cxx.   BJW, 2007-APR-24.

         // Read in existing cal data from disk, and preserve the timing cal
         // data (i.e. all data not generated by this cal program).  In other
         // words, we need to merge the timing cal data with the DC cal data,
         // before saving the new cal file.
         {
         TMU_CalValues previousCalValues;
            if (cal.fileopen("CTMU", m_testHeadNum, "r")) {
                previousCalValues.ascii_read(cal.file);
                cal.fileclose();
            }
            memcpy(&calFactors.digital_input,
               &previousCalValues.digital_input,
               sizeof(calFactors.digital_input));
            memcpy(&calFactors.sys_cal_timestamp,
               &previousCalValues.sys_cal_timestamp,
               sizeof(calFactors.sys_cal_timestamp));
            memcpy(&calFactors.TED_offset,
               &previousCalValues.TED_offset,
               sizeof(calFactors.TED_offset));
            memcpy(&calFactors.TED160_offset,
               &previousCalValues.TED160_offset,
               sizeof(calFactors.TED160_offset));
         }

         criteriaFloat->printf("Writing new CTMU cal factors to disk\n");

         if (cal.fileopen("CTMU", m_testHeadNum, "w")) {
            criteriaFloat->printf("Saving to file %s\n", cal.path);
            calFactors.ascii_write(cal.file);
            cal.fileclose();
         }
#if 0   // TEST_FILE_IO
         {
         TMU_CalValues testCalValues;
          if (cal.fileopen("CTMU", m_testHeadNum, "r")) {
             printf("Reading data from cal file\n");
             testCalValues.ascii_read(cal.file);
             printf("Dumping data from cal file to stdout\n");
             testCalValues.ascii_write(stdout);
             cal.fileclose();
          }
         }
#endif
      }


      //
      // Trigger StepTech/Testscape infrastructure to save the cal file
      // possible choices for calState:  CCV_FAILED, CCV_PASSED, CCV_ABORTED, CCV_NOT_RUN, CCV_INCOMPLETE, CCV_NONE <- this assumes there is no cal
      //selection, it assumes there is no cal
      /*CCV_STATE calState = CCV_NOT_RUN;
      if ((tr_sp->reset_flag != EVs_RUN_MODE))
      {
         calState = CCV_ABORTED;
      }
      else
      {
         switch (criteriaFloat->getTestResult()) // not ideal because datalog result is cumulative across boards
         {
            case PASS: calState = CCV_PASSED; break;
            case FAIL: calState = CCV_FAILED; break;
            case NO_TEST: calState = CCV_NOT_RUN; break;
            default: calState = CCV_NOT_RUN;
         }
      }*/
#if 0
      // TODO:  I need to provide this ...

      // I'm not providing FXTMU equivalent code for this.  I think
      // timecal_TMU.cxx should handle updating of the calibrated flag.
      qtmu->SetCalibrated(calState);
      qtmu->SetLastCalTime();
      qtmu->SetLastCalTemperature(IDriver::ReadTemperature(slot));
      StiDeviceTestObject::UpdateCalibration(slot);
#endif
   } //

   tm_rslt result = criteriaFloat->getTestResult();
   criteriaFloat->displayTestSummary();
   delete criteriaFloat;

   return result;

} // FXTMU_Calibration::Execute */
#endif

// Provide a xtor and dtor.
#if defined(FXTMU_TEST_METHOD)
FXTMP_Calibration::FXTMP_Calibration( int32 th, boolean ver ) :
#else
FXTMU_Calibration::FXTMU_Calibration( int32 th, boolean ver ) :
#endif
      m_testHeadNum(th), VerifyMode(ver), GenerateCSV(false),
      ShmooOnFail(false)
{
}

#if defined(FXTMU_TEST_METHOD)
FXTMP_Calibration::~FXTMP_Calibration( void )
#else
FXTMU_Calibration::~FXTMU_Calibration( void )
#endif
{}



//
// this assumes that the OVI sequence is set up already
static void
LevelShmoo (int slot, const EV_Pgid& pgid, bool useSelfTest, int comparator, double min, double max, double increment)
{
   bool first = TRUE;
   bool old_status;

   unsigned int input = pgid.GetTCNum();
   // convert to zero-based input ID.
   unsigned int zbInput = input - 1;
   MYASSERT (input   <= FXTMU_TOTAL_INPUTS_PER_TESTER);
   MYASSERT (zbInput < 12);
   MYASSERT (pgid.Valid());
   MYASSERT (comparator < Comp_Count);

   printf("Begin level shmoo %g to %g by %g\n",
      min, max, increment);
   for (double level = min; level < max; level += .1)
   {
      if (tr_sp->reset_flag != EVs_RUN_MODE) return; // detect reset
      if (isTriggerInput(input)) {
         EVm_SetTMUVtrig (pgid, level);
         EVm_ApplyTMUTriggerLevels(pgid);
      }
      else
      {
         EVm_SetTMUVoh (pgid, level);
         EVm_SetTMUVol (pgid, level);
         EVm_ApplyTMUSignalLevels(pgid);
      }


      bool failed_measurement;
      if (useSelfTest)
         failed_measurement = !getTMUMeasured(input, 100);
      else
         failed_measurement = !getCompStatus(input, comparator);

      if (first)
      {
         printf ("Slot:%d %s %s test point:%lf result=%s\n",
                 slot, inputNames[zbInput], comparatorNames[comparator], level, failed_measurement ? "FAIL":"PASS");
         first = FALSE;
         old_status = failed_measurement;
      }
      else
      {
         if (failed_measurement != old_status)
            printf ("Slot:%d %s %s test point:%lf %s->%s\n",
                    slot, inputNames[zbInput], comparatorNames[comparator], level, old_status ? "FAIL":"PASS",
                    failed_measurement ? "FAIL":"PASS");
         old_status = failed_measurement;
      }
   }
   printf("End level shmoo\n");
}




