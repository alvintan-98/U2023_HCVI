//**********************************************************************************************************************
//
//  Module : QTMU_Calibration.cxx
//  Purpose: Source file for QTMU_Calibration
//
//History
//   17 May 2011 vkurkchi      SPR 135014
//                            test_method to testscape conversion.
//
//   13 Apr 2011 Armen Khacha. SPR 133560
//                            Converted from DiagCriteria to tester->DLog().
//**********************************************************************************************************************

// IMPORT LIBRARIES ****************************************************************************************************

#include "QtmuCalVrf.h"                 // for 
#include "Qtmu/QtmuIDriver.h"           // for QTMU_TRIGGER1
#include "Chicklet.h"                   // for Chicklet
#include "InitTester.h"                 // for GetIDriverPointer()
#include "LbSupport.h"                  // for DcvLoadboardInterface::
#ifndef   WIN32
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/TesterBusIf.h"        // for TesterBusIf::
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/ThreadInfo.h"
#endif /* WIN32 */

#include "DcvPmu.h"
#include "PhxXAdapterUtils.h"

#define Range_Count 4

static bool ShmooOnFailFlag;
static bool GenerateCSVFlag;
static bool run_compensation_cal_vrf;

using namespace LTXC;

// Chicklet controls: (values are already inverted; use & to enable multiple bits)
#define BUFFER_FETS   ((unsigned char) ~0x21)
#define BUFFER_OE     ((unsigned char) ~0x41)
#define OVI_FETS      ((unsigned char) ~0x81)
#define CHICKLET_OFF  ((unsigned char) ~0x00)

UINT g_pmuChan1;
UINT g_pmuChan2;
bool g_sysPhx = false;


bool DebugOutput;
enum
{
   Comp_Start,
   Comp_Stop,
   Comp_Count
};

//
// Dlog test IDs are these assigned values plus the range index. The different ranges have
// different limits so they need discrete test IDs.  Raw values also have different limits.
// Search fails (xxx_PF) can occur at either of the 2 invert settings.
//
// Offsets are computed using the TESTID macro, as follows:
// slot/chan mode   0 to       999
//    base          0 to     70000 by     1000
//  4 ranges        0 to    300000 by   100000
//  2 comparators   0 vs    500000
//  3 filters       0 to   3000000 by  1000000
//  2 inverts       0 vs   4000000             (used for fails and raw cal values)
//  9 calpoint_idx  0 to  90000000 by  10000000 (used for fails and raw cal/vrf values)
//  5 hyst_point    0 to 400000000 by 100000000 (used for fails and raw cal/vrf values)
//
// Example: int testID = TESTID(CHAR_PF, range, filter, comparator, calpoint_idx, invert, hyst);
//
#define TESTID(base, range, filter, comparator, calpoint_idx,   \
                  invert, hyst_point) \
            (       1000*(base)          \
             +    100000*(range)         \
             +    500000*(comparator)    \
             +   1000000*(filter)        \
             +   4000000*(invert)        \
             +  10000000*(calpoint_idx)  \
             + 100000000*(hyst_point))   \

enum DlogTestIDs
{
   HYST_PF=0,
   HYST_CALPOINT=3,           // raw data point for hysteresis cal
   HYST_GAIN=5,
   HYST_OFFSET=10,
   LEVEL_PF=15,
   LEVEL_CALPOINT=18,         // raw data point for level cal
   LEVEL_GAIN=20,
   LEVEL_OFFSET=25,
   CHAR_PF=30,
   CHARPOINT=33,              // raw data point for verify / characterize
   CHAR_LEVEL=35,
   CHAR_HYST=40,
   TRIM_PF=45,
   TRIM_SETTING=50,
   TRIM_OVERSHOOT=55,
   TRIM_CHAR_PF=60,
   TRIM_CHAR_OVERSHOOT=65,
   PART_SERIAL_NUM=70
};

// These arrays map trigger channels to their corresponding signal inputs and
// vice versa.
const int signalMap[QTMU_TOTAL_INPUTS_PER_BOARD+1] = { 0,
   QTMU_SIGNAL1_A,   QTMU_SIGNAL1_B,   QTMU_SIGNAL2_A,   QTMU_SIGNAL2_B,
   QTMU_SIGNAL3_A,   QTMU_SIGNAL3_B,   QTMU_SIGNAL4_A,   QTMU_SIGNAL4_B,
   QTMU_SIGNAL1_A,   QTMU_SIGNAL2_A,   QTMU_SIGNAL3_A,   QTMU_SIGNAL4_A };

const int triggerMap[QTMU_TOTAL_INPUTS_PER_BOARD+1] = { 0,
   QTMU_TRIGGER1,   QTMU_TRIGGER1,   QTMU_TRIGGER2,   QTMU_TRIGGER2,
   QTMU_TRIGGER3,   QTMU_TRIGGER3,   QTMU_TRIGGER4,   QTMU_TRIGGER4,
   QTMU_TRIGGER1,   QTMU_TRIGGER2,   QTMU_TRIGGER3,   QTMU_TRIGGER4 };

// This array maps inputs to their QTMU channels
static const int channelMap[QTMU_TOTAL_INPUTS_PER_BOARD+1] = { 0, 0, 0, 1, 1, 2, 2, 3, 3, 0, 1, 2, 3};
static const int Filter_Count = 5; // Filter100KHz, Filter1MHz, Filter10MHz, FilterOpen, FilterNotSpecified
// Text strings used for generating output messages
static const char *filterNames[Filter_Count] = { "Filt100KHz", "Filt1MHz", "Filt10MHz", "", ""};
static const char *invertNames[2] = { "invert", "non-invert" };
static const char *comparatorNames[Comp_Count] = { "CompStart", "CompStop" };
static const char *rangeNames[Range_Count] = { "Direct", "Indirect", "-5,+25", "-15,+100" };
static const char *inputNames[QTMU_TOTAL_INPUTS_PER_BOARD+1] = { "",
   "Signal1_A", "Signal1_B", 
   "Signal2_A", "Signal2_B", 
   "Signal3_A", "Signal3_B", 
   "Signal4_A", "Signal4_B", 
   "Trigger1", "Trigger2", "Trigger3", "Trigger4" };

// constants used for datalog limits
const double hysteresis_gain_min = .5;
const double hysteresis_gain_max = 2.0;
const double hysteresis_offset_min[Range_Count] = { -.2, -.2, -2, -8 };
const double hysteresis_offset_max[Range_Count] = { .2, .2, 2, 8 };
const double level_gain_min = .5;
const double level_gain_max = 2.0;
const double level_offset_min[Range_Count] = { -.5, -.5, -5, -20 };
const double level_offset_max[Range_Count] = { .5, .5, 5, 20};
const double trimpot_setting_min = 1;
const double trimpot_setting_max = 254;
const double characterize_min[Range_Count] = { -.05, -.05, -.3, -1 };
const double characterize_max[Range_Count] = { .05, .05, .3, 1 };
const double characterize_hyst_min[Range_Count] = { -.02, -.02, -.2, -.8 };
const double characterize_hyst_max[Range_Count] = { .02, .02, .2, .8 };
const double hyst_max[Range_Count] = { .1, .1, 0.5, 2.0 }; // max possible hysteresis settings in each range
// This number is 1% of the self test pulse being measured in AC Compensation cal. 
// The design goal was less than 1% overshoot / undershoot
const double trimpot_overshoot_max[Range_Count] = { 0, 0, .14, .50 };  
const double trimpot_overshoot_min[Range_Count] = { 0, 0, -.14, -.50 };

// Pulse widths used in AC Compensation cal / vrf.
// Make the pulse width an integer multiple of 30 nsec (the self-test
// generator's hardware LSB).
 // SPR 129541:  change short pulse from 2 usec to 10 usec:  the 2 usec pulse
 // is slightly faster than the capabilities of the self-test opamp to
 // produce.  10 usec is still undistorted compared with the 50 usec pulse.
 // See scope photos on QTMU project page (AC Compensation Signal
 // Relationships).
 const double pulse_widths[2] = { 9.99e-6, 50.1e-6 };

// Min and max boundaries of the search range,
// It takes into account both the limits of the
// Qtmu hardware and also the OVI being used as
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
    QTMU_MIN_BUFFERED_PATH_25V_VOLTAGE, QTMU_MIN_BUFFERED_PATH_100V_VOLTAGE };

// Target values for the datalogger
const double target_LevelGain  [Range_Count] = { .90, .90,  0.97, 0.97};
const double target_HystGain   [Range_Count] = { .91, .91,  0.97, 0.97};
const double target_LevelOffset[Range_Count] = { .00, .00,  0.00, 0.0 };
const double target_HystOffset [Range_Count] = { .05, .05,  0.00, 0.0 };

// Debuging purpose only
static bool debug_bit0 = false;
static bool debug_bit1 = false;

// variables moved from QTMU_Calibration.hxx
static int  StartChannel = 1;
static int  EndChannel = 12;
static bool ShmooOnFail = false;
static bool VerifyMode = false;
static bool GenerateCSV = false;
static bool Enable_Compensation_CalVrf = true;

static const double calResistance[] = {TR_NO_FLOAT, 2.0603, 1.9804, 1.9591, 1.8249, 1.7015, 1.6320, 1.5443, 1.4618, 1.3493, 1.2599, 1.1764, 1.0844};
static const double dutResistance[] = {TR_NO_FLOAT, 1.7276, 1.7140, 1.6755, 1.5150, 1.5360, 1.5054, 1.3918, 1.3785, 1.5518, 1.5438, 1.5277, 1.4086};
static double totalCalResistance[] = {TR_NO_FLOAT, 52.0, 52.0, 52.0, 52.0, 52.0, 52.0, 52.0, 52.0, 52.0, 52.0, 52.0, 52.0};

void loadQtmuCalibrationParameters()
{
	if(tester->GParmExists("StartChannel")){
		StartChannel = tester->GetGParmInt("StartChannel");
	}
	if(tester->GParmExists("EndChannel")){
		EndChannel = tester->GetGParmInt("EndChannel");
	}
    if (tester->GParmExists("ShmooOnFail")) {
        ShmooOnFail = tester->GetGParmBool("ShmooOnFail");
    }
    if (tester->GParmExists("VerifyMode")) {
        VerifyMode = tester->GetGParmBool("VerifyMode");
    }
    if (tester->GParmExists("GenerateCSV")) {
        GenerateCSV = tester->GetGParmBool("GenerateCSV");
    }
    if (tester->GParmExists("Enable_Compensation_CalVrf")) {
        Enable_Compensation_CalVrf = tester->GetGParmBool("Enable_Compensation_CalVrf");
    }
}

static bool isQtmpxBoardVersion0(int slot)
{
	if (g_sysPhx)
	{
		const Core::InstrumentId &instrId(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot)->getId());
		int version = atoi(instrId.variationId().c_str());
		if (version == 0)
			return true;
	}
	return false;

}

static void LevelShmoo (int slot, int input, bool useSelfTest, int comparator, double min, double max, double increment, const char *seqName, int range, int rising);

static bool isQtmuTriggerInput(int input) { 
   return (input == QTMU_TRIGGER1 || input == QTMU_TRIGGER2 || 
	   input == QTMU_TRIGGER3 || input == QTMU_TRIGGER4);
};

static bool isQtmuAInput(int input) { 
   return (input == QTMU_SIGNAL1_A || input == QTMU_SIGNAL2_A || 
	   input == QTMU_SIGNAL3_A || input == QTMU_SIGNAL4_A);
}

static bool isQtmuBInput(int input) { 
   return (input == QTMU_SIGNAL1_B || input == QTMU_SIGNAL2_B || 
	   input == QTMU_SIGNAL3_B || input == QTMU_SIGNAL4_B);
}

// isLoadboardOK()
// returns true if UILB is installed.

static bool isLoadboardOK()
{
	DcvLoadboardList lbList;
	lbList.push_back( LB_EX_UILBII  ); // 974-1164
	lbList.push_back( LB_EX_UILB    ); // 974-0296
	lbList.push_back( LB_CX_UILB    ); // 974-1064
	lbList.push_back( LB_DX_DC_UILB ); // 974-0076
	lbList.push_back( LB_ASLX_UILB  ); // 974-1275

	// Asks for the loadboard, if not already installed.
	// Filters the list; does not ask for round boards on square heads.
	return DcvLoadboardInterface::AskForLoadboard(lbList);

} // end isLoadboardOK()

// isChickletOK()
// returns true if Qtmu chicklet is installed.
// Also closes relays to connect ovi to qtmu via chicklet.

static bool isChickletOK(int InstSlot)
{
	// Qtmu Cal/verify uses the same chicklet as the Qtmu DUT IO Test;
	// use the same chicklet compatibility check function.
	// IsChickletCompatible() prints incompatibility messages.

	bool chickletOK = DcvLoadboardInterface::IsChickletCompatible(InstSlot);
	if (!chickletOK) {
		return false;
	}

   return true;

} // end isChickletOK(InstSlot)


static inline eQtmuLevelDAC GetDAC (int input, int comparator)
{
  if (isQtmuAInput(input))
    return ((comparator == Comp_Start) ? InputA_Start: InputA_Stop);
  else if (isQtmuBInput(input))
    return ((comparator == Comp_Start) ? InputB_Start: InputB_Stop);
  else
    return Trigger; 
}
static inline eQtmuLevelDAC GetHystDAC (int input, int comparator)
{
  if (isQtmuAInput(input))
    return ((comparator == Comp_Start) ? InputA_StartHyst : InputA_StopHyst); 
  else if (isQtmuBInput(input))
    return ((comparator == Comp_Start) ? InputB_StartHyst : InputB_StopHyst); 
  else
    return TriggerHyst; 
}

//
// Setup the connections and measurement parameters needed to take a measurement
static bool
connectPath (int slot, int input, int comparator, int range, eQtmuFilter filter)
{
   bool rval = 0;
   const double range_max[Range_Count] = {2.8, 2.8, 
					  QTMU_MAX_BUFFERED_PATH_25V_VOLTAGE, QTMU_MAX_BUFFERED_PATH_100V_VOLTAGE};
   const double range_min[Range_Count] = {-2.8, -2.8, 
					  QTMU_MIN_BUFFERED_PATH_25V_VOLTAGE, QTMU_MIN_BUFFERED_PATH_100V_VOLTAGE};

   QtmuArmParameters ArmImmediateParm, ArmTriggerParm;
   QtmuRiseParameters RiseParameters;
   //
   // Set arm parameters
   ArmImmediateParm.ArmingMode = ArmImmediate;
   ArmImmediateParm.TimeDelay  = 0.0;
   ArmImmediateParm.EventDelay = 0;
   ArmTriggerParm.ArmingMode = ArmTriggerPath; // Set arm parameters
   //ArmTriggerParm.ArmingParameters.ArmTriggerParameters.ArmWindowMode = ArmWindowNotSelected;
   ArmTriggerParm.TimeDelay  = 0.0;
   ArmTriggerParm.EventDelay = 0;
   //
   // We don't actually take a rising measurement, but it's necessary to set one up to get the driver
   // to program the DACs and set the input mux.
   QtmuSetRiseMeasurementMode (slot, signalMap[input], &RiseParameters);
   //
   // Use ArmTrigger for Trigger Input Calibration
   if (isQtmuTriggerInput(input)) {
      ArmTriggerParm.ArmingParameters.ArmTriggerParameters.ArmingEdge = RisingEdge;
      ArmTriggerParm.ArmingParameters.ArmTriggerParameters.TriggerChannel = triggerMap[input];
      QtmuSetArmMode (slot, signalMap[input], &ArmTriggerParm); 
   }
   //
   // Use ArmImmediate for Signal Input Calibration. This probably isn't required, since we aren't
   // actually taking a measurement
   else
   {
      QtmuSetArmMode (slot, signalMap[input], &ArmImmediateParm);
   } 
   //
   // Why do direct and indirect paths have different API functions anyway? They could have been combined.
   if (range == DirectPath || range == IndirectPath)
   {
      rval |= (QtmuConnectDirectPath(slot, signalMap[input], filter, range_min[range], range_max[range]) 
	       != STISTATUS_OK);
      if (isQtmuTriggerInput(input))
	 rval |= (QtmuConnectDirectPath(slot, triggerMap[input], filter, range_min[range], range_max[range]) 
		  != STISTATUS_OK);
   }
   else
   {
      rval |= (QtmuConnectBufferedPath(slot, signalMap[input], filter, range_min[range], range_max[range]) 
	       != STISTATUS_OK);
      if (isQtmuTriggerInput(input))
	 rval |= (QtmuConnectBufferedPath(slot, triggerMap[input], filter, range_min[range], range_max[range]) 
		  != STISTATUS_OK);
   }
   QtmuSetVoh (slot, signalMap[input], 0); // avoid vol > voh error from the driver
   QtmuSetVol (slot, signalMap[input], 0);
   rval |= ((QtmuStart(slot, signalMap[input])) != STISTATUS_OK); // Assert conditions, switch relays, etc.
	qtmu->WaitWithSlotWrite(1000 * 1, slot);
   if (rval)
      printDriverFail ("connectPath", slot, input);

   return rval;
}

//
// These are duplicates of functions in TimeCalDefs.hxx. 
// I really must move them somewhere more general someday
static inline double EVc_Min(double a, double b)
{
   if (a == TR_NO_FLOAT) return b;
   if (b == TR_NO_FLOAT) return a;
   return ((a < b) ? a : b);
}
static inline double EVc_Max(double a, double b)
{
   if (a == TR_NO_FLOAT) return b;
   if (b == TR_NO_FLOAT) return a;
   return ((a > b) ? a : b);
};

// Print failure codes coming from the driver. These should only happen on
// coding errors, so hopefully a user will never see it.
void printDriverFail (const char *functionName,
                      int slot,
                      int channel)
{  
   char msg[512];
   snprintf(msg, sizeof(msg),"%s: driver call failed: failure code = %d", functionName,
     QtmuErrorCode());
   tester->DLogFailMessage(slot, channel, 0, "", msg);
}

// Get the current state of the comparators. Note that which comparator
// you are actually looking at will be determined by the input mux. Take care
// how it is set up.
bool getComparatorStatus (int slot, int input, int comparator)
{
   UINT state;
   bool rval = 0;
   rval |= (QtmuReadComparatorState(slot, signalMap[input], &state) != STISTATUS_OK);
   if (rval) {
     tester->DLogFailMessage(slot, input /*channel*/, 
                             0, "", "getComparatorStatus:  failed calling QtmuReadComparatorState");
   }

   // state should have the value of TUCH0STAT or TUCH1STAT bits 4...6, i.e.
   // the un-latched real-time comparator outputs, already shifted right 4
   // bits.
   if (isQtmuTriggerInput(input))
     return ((state     ) & 0x1);
   if (comparator == COMP_VOL) // aka Comp_Start
     return ((state >> 1) & 0x1);
   if (comparator == COMP_VOH) // aka Comp_Stop
     return ((state >> 2) & 0x1);
   return 0;
}


// A hardware-synchronized delay utility.
// Args:
//   usec - requested delay, in microseconds
void hdwDelay(unsigned usec)
{
	using namespace LTXC;
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
	Core::HwStatus::TagPtr tag = reg.getTag(usec);
	reg.waitForTag(tag);
}

// Set the OVI to Max (or Min for a falling edge), then set the OVI to the
// reference level.  We do this to be sure to reset the hysteresis level.
// For use with the hysteresis test.
void 
setupOVISequence(int slot, const char *seqName, int range, double
   level, bool rising, int pulse_count)
{
   // 4 ranges:  2.8V direct, 2.8V filtered, 25V, 100V
   double max_ovi[Range_Count] = {3.1, 3.1, 16,  16}; // Range of the OVI is +/-16V, but we don't want to send
   double min_ovi[Range_Count] = {-.3, -.3, -6, -16}; // 16V into the direct path.
   const int wait = 200;   // micro-seconds
   double reset_level = (!rising) ? max_ovi[range] : min_ovi[range];

   // Select the lowest Voltage range which can handle
   // both voltages without range switching
   // (as opposed to 2 separate autorange decisions).
   double maxVoltage = fabs(level);
   if (fabs(reset_level) > maxVoltage)
     maxVoltage = fabs(reset_level);
   // double vRangeValue = ViGetRangeValue(vRange);
   // printf("Selected vRange = %gV for %gV to %gV swing\n", 
   //   vRangeValue, reset_level, level);

   //
   // Record OVI sequenceXS
   StiIDriver::ClearSequencer();
   StiIDriver::StartSequenceRecording(seqName);
   for (int counter = 0; counter < pulse_count; counter++)
   {
      g_pmu->force(slot, g_pmuChan2, reset_level, maxVoltage, 50e-3, 50e-3, DcvPmu::ForceVoltage);
	  tester->SequenceWait( wait * 1.0e-6 );
      g_pmu->force(slot, g_pmuChan2, level, maxVoltage, 50e-3, 50e-3, DcvPmu::ForceVoltage);
	  tester->SequenceWait( wait * 1.0e-6 );
   }
   StiIDriver::EndSequenceRecording();
}

void
setupTHCTL(int slot, int range, double level, bool rising, int input)
{
    // Try increasing this value to 250 or 300 usec.   bw
    const int wait = 200;   // micro-seconds
	if (range == BufferedPath_25V || range == BufferedPath_100V)
	{
		// 4 ranges:  2.8V direct, 2.8V filtered, 25V, 100V
		double max_ovi[Range_Count] = {3.1, 3.1, 16,  16}; // Range of the OVI is +/-16V, but we don't want to send
		double min_ovi[Range_Count] = {-.3, -.3, -6, -16}; // 16V into the direct path.
		double reset_level = 0;
		double forceRange = 0;

		if (level >= 0)
		{
			forceRange = max_ovi[range];
			if (rising)
				reset_level = -5.0;
			else
				reset_level = max_ovi[range];
		}
		else
		{
			forceRange = -max_ovi[range];
			if (rising)
				reset_level = min_ovi[range];
			else
				reset_level = 5.0;
		}

		double zeroForce = (level >= 0) ? 0.01 : -0.01;
		g_pmu->force(slot, g_pmuChan2, zeroForce, forceRange, 50e-3, 50e-3, DcvPmu::ForceVoltage);
        hdwDelay(wait);

		g_pmu->force(slot, g_pmuChan2, reset_level,	forceRange, 50e-3, 50e-3, DcvPmu::ForceVoltage);
        hdwDelay(wait);
		g_pmu->force(slot, g_pmuChan2, level, forceRange, 50e-3, 50e-3, DcvPmu::ForceVoltage);
        hdwDelay(wait);
	}
	else
	{
		double calRes = 49.9 + calResistance[input];
		double max_ovi = (level >= 0) ? (level * 1.5 + 0.1)   : (level/2 + 0.1);
		double min_ovi = (level >= 0) ? (level/2 - 0.1)       : (level * 1.5 - 0.1);
		if (max_ovi > 3.1)
			max_ovi = 3.1;
		if (min_ovi < -3.1)
			min_ovi = -3.1;
		max_ovi = max_ovi / calRes;
		min_ovi = min_ovi / calRes;
//		if ((max_ovi > 0 && min_ovi < 0) || (max_ovi < 0 && min_ovi > 0))
//			printf("******** max_ovi = %f min_ovi = %f\n", max_ovi, min_ovi);
		// Moved to outer scope:  const int wait = 200;   // micro-seconds
		double reset_level = (rising) ? max_ovi : min_ovi;
		double current_level = level / calRes;

		// Select the lowest Voltage range which can handle
		// both voltages without range switching
		// (as opposed to 2 separate autorange decisions).
		double forceRange = (fabs(reset_level) > fabs(current_level)) ? reset_level : current_level;

		g_pmu->force(slot, g_pmuChan2, 5.0, 10.0, reset_level, forceRange, DcvPmu::ForceCurrent);
        hdwDelay(wait);
		g_pmu->force(slot, g_pmuChan2, 5.0, 10.0, current_level, forceRange, DcvPmu::ForceCurrent);
        hdwDelay(wait);
	}
}

// Start a measurement and test to see if it completed
int 
getTMUMeasured(unsigned int slot, unsigned int input, int wait_count)
{
   bool done = 0;
   int counter = 0;
   bool rval = 0;

   rval |= ((QtmuStart(slot, signalMap[input])) != STISTATUS_OK); // Start TMU Measurement

#ifndef   WIN32
	if (Core::TesterBusIf().isSimMode()) {
		return 1;
	}
#endif /* WIN32 */

	// Read TMU Result
	while (!done && counter++ < wait_count)
	{
		if (isQtmuTriggerInput(input)) {
			rval |= (QtmuTriggerStatus (slot, signalMap[input], &done) != STISTATUS_OK);
		} else {
			rval |= (QtmuMeasurementStatus (slot, input, &done) != STISTATUS_OK);
		}
		StiIDriver::WaitWithSlotWrite(1, slot);
	}
	if (rval) {
		printDriverFail ("getTMUMeasured", slot, input);
	}

   return ((done) ? 1 : 0); // return pass / failed result
}

// run an OVI sequence to trip the compare hysteresis from the right
// direction, then read the comparator output.
int
getCompStatus(int slot, int input, int comparator, const char *seqName)
{
   StiIDriver::StartSequence(seqName);
   StiIDriver::WaitForSequencer();
   StiIDriver::AbortSequence();
   int state = getComparatorStatus(slot, input, comparator);
   return (state);
}

void
calculateCalResistor(int slot, double level, double *calRes)
{
	const int wait = 200;   // micro-seconds

	double current_level = level / (*calRes);
	double forceRange = current_level * 1.5;
	if (forceRange >= 0)
		forceRange += 0.1;
	else
		forceRange -= 0.1;
	if (forceRange > 0.1)
		forceRange = 0.1;
	if (forceRange < -0.1)
		forceRange = -0.1;

	g_pmu->force(slot, g_pmuChan2, 5.0, 5.0, current_level,	forceRange, DcvPmu::ForceCurrent);
	StiIDriver::WaitWithSlotWrite(wait, slot);

	g_pmu->set_measure_mode_voltage(slot, g_pmuChan2,10.0);
	g_pmu->gate_on(slot, g_pmuChan2);
	qtmu->WaitWithSlotWrite(1000 * 5, slot);

	// Measure the voltage
	double measV;
	g_pmu->measure_average(slot, g_pmuChan2,10, 0.1e-3, &measV);
	*calRes = measV / current_level;
}

int
getCompStatusPhx(int slot, int input, int comparator, double level, int range, int rising, double calRes)
{
	// try increasing this to 250 or 300.   bw
	const int wait = 200;   // micro-seconds
	if (range == BufferedPath_25V || range == BufferedPath_100V)
	{
		// 4 ranges:  2.8V direct, 2.8V filtered, 25V, 100V
		double max_ovi[Range_Count] = {3.1, 3.1, 16,  16}; // Range of the OVI is +/-16V, but we don't want to send
		double min_ovi[Range_Count] = {-.3, -.3, -6, -16}; // 16V into the direct path.
		double reset_level = 0;
		double forceRange = 0;

		if (level >= 0)
		{
			forceRange = max_ovi[range];
			if (!rising)
				reset_level = -5.0;
			else
				reset_level = max_ovi[range];
		}
		else
		{
			forceRange = -max_ovi[range];
			if (!rising)
				reset_level = min_ovi[range];
			else
				reset_level = 5.0;
		}

		g_pmu->force(slot, g_pmuChan2, reset_level,	forceRange, 50e-3, 50e-3, DcvPmu::ForceVoltage);
		hdwDelay(wait);
		g_pmu->force(slot, g_pmuChan2, level, forceRange, 50e-3, 50e-3, DcvPmu::ForceVoltage);
		hdwDelay(wait);
	}
	else
	{
		double max_ovi = (level >= 0) ? (level * 1.5 + 0.1)   : (level/2 + 0.1);
		double min_ovi = (level >= 0) ? (level/2 - 0.1)       : (level * 1.5 - 0.1);
		if (max_ovi > 3.1)
			max_ovi = 3.1;
		if (min_ovi < -3.1)
			min_ovi = -3.1;
		max_ovi = max_ovi / calRes;
		min_ovi = min_ovi / calRes;
//		if ((max_ovi > 0 && min_ovi < 0) || (max_ovi < 0 && min_ovi > 0))
//			printf("******** max_ovi = %f min_ovi = %f\n", max_ovi, min_ovi);
		// moved to outer scope:   const int wait = 200;   // micro-seconds
		double reset_level = (rising) ? max_ovi : min_ovi;
		double current_level = level / calRes;

		// Select the lowest Voltage range which can handle
		// both voltages without range switching
		// (as opposed to 2 separate autorange decisions).
		double forceRange = (fabs(reset_level) > fabs(current_level)) ? reset_level : current_level;

		g_pmu->force(slot, g_pmuChan2, 5.0, 10.0, reset_level, forceRange, DcvPmu::ForceCurrent);
		hdwDelay(wait);
		g_pmu->force(slot, g_pmuChan2, 5.0, 10.0, current_level, forceRange, DcvPmu::ForceCurrent);
		hdwDelay(wait);
	}

	int state = getComparatorStatus(slot, input, comparator);
	return (state);
}


double recalculateVoltageToCalInput(double dutVoltage, int input)
{
	double calVoltage = dutVoltage / (1 - (calResistance[input] - dutResistance[input])/totalCalResistance[input]);

	return calVoltage;
}

// Binary search a comparator to find the transition between successful
// measurements and failed measurements.  This should be the level to which we
// have programmed the OVI pulse, so the comparator level ends up the same as
// the OVI reference level.
bool
level_search (int slot, int input, int comparator, int range, int invert,
   double ref_level, bool useSelfTest, double high_limit, double low_limit,
   double &midpoint, const char *seqName, int wait_count)
{
   const double ConvergeLimit = 1e-3;
   double high = high_limit, low = low_limit;
   int rval = 0;

   double calRes = 49.9 + calResistance[input];

   if (g_sysPhx && (range == DirectPath || range == IndirectPath))
   {
	   calculateCalResistor(slot, ref_level, &calRes);
	   totalCalResistance[input] = calRes;
	   if (isQtmpxBoardVersion0(slot))
		   ref_level = recalculateVoltageToCalInput(ref_level, input);
   }

   while (fabs (high - low) > ConvergeLimit)  
   {
      midpoint = (high + low) / 2.0;                                // test level for this iteration of search
      //
      // program test level into comparator

      if (isQtmuTriggerInput(input))
	 QtmuSetVtrig (slot, input, midpoint);
      else
      {
	 QtmuSetVoh (slot, input, midpoint);
	 QtmuSetVol (slot, input, midpoint);
      }
      // Do the measurement. We don't care about the results, only if a
      // measurement was successfully taken. A successful measurement
      // indicates the comparator was in the passing range.  The
      // success/failure of the measurement is the basis of binary search.

      // This asserts Voh/Vol levels.
      rval |= (QtmuStart(slot, signalMap[input]) != STISTATUS_OK);
      hdwDelay(1500);  // allow level DACs to settle.

      int counter = 0;
      int averaging = 5; // How many times to repeat the sample. For enhanced accuracy
      if (!VerifyMode && (range == BufferedPath_100V) && !useSelfTest)
    	  averaging = 21;
      for (int averaging_idx = 0; averaging_idx < averaging; averaging_idx++)
      {
         if (useSelfTest)
	    counter += getTMUMeasured(slot, input, wait_count);
	 else
	 {
		 if (!g_sysPhx)
			 counter += getCompStatus(slot, input, comparator, seqName);
		 else
			 counter += getCompStatusPhx(slot, input, comparator, ref_level, range, invert, calRes);
	 }

      }
      bool failed_measurement = (counter > averaging/2);
#ifndef   WIN32
		if (Core::TesterBusIf().isSimMode()) {
			failed_measurement = ((midpoint < (high_limit + low_limit)/2) ^ (comparator == COMP_VOL));
		}
#endif /* WIN32 */

      if (failed_measurement)
	 low = midpoint;
      else
	 high = midpoint;
   } // while binary search

   bool passed = fabs (midpoint - low_limit) > 2*ConvergeLimit && fabs (midpoint - high_limit) > 2*ConvergeLimit;
   if (rval)
      printDriverFail("level_search", slot, input);

   return (passed && !rval);
}


//
// The hysteresis calibration
static bool 
calibrate_hysteresis (int slot, int input, int comparator, int range, int filter, double &gain, double &offset)
{
   char buffer[256];

   // Symbolic array indices for hystpoint_measurement[]
   const int num_hystpoints = 2;
   const unsigned int Vfalling  = 0;
   const unsigned int Vrising   = 1;
   const unsigned int hystSmall = 0;
   const unsigned int hystLarge = 1;
   double hystpoint_measurement[num_hystpoints][2];

   double actual_hyst[num_hystpoints], expected_hyst[num_hystpoints];
   double hyst_calpoints [Range_Count][num_hystpoints] = {
       { .04, .1 },
       { .04, .1 },
       { .2, .5 },
       { .8, 2 }
   };   
   // Min and Max raw measurement values are based on a cal level (comparator
   // threshold) of 1.5V, but they are highly sensitive to AC compensation cal
   // value on the 25V and 100V ranges, so we must use very wide limits here
   // to allow for passing raw measurements when the buffered inputs are
   // un-compensated.
   double min_raw_meas [Range_Count][num_hystpoints] = {
       { 0.75,  0.75 },
       { 0.75,  0.75 },
       { 0.75,  0.75 },
       {-2.00, -2.00 }
   };   
   double max_raw_meas [Range_Count][num_hystpoints] = {
       { 1.80, 1.80 },
       { 1.80, 1.80 },
       { 3.00, 3.00 },
       { 8.00, 8.00 }
   };   

   double search_min = signal_search_min[range], search_max = signal_search_max[range];
   bool any_failed = FALSE;
   bool passed;
   int rval = 0;
   double cal_level = 0.0;

   // Even though they don't affect trigger input measurements, 
   // set signal input comparators to 0 to avoid driver errors
   if (isQtmuTriggerInput(input)) 
   {
      QtmuSetVoh (slot, signalMap[input], 0);
      QtmuSetVol (slot, signalMap[input], 0);
   }
   //
   // Comparator hysteresis calibration
   for (int hyst = 0; hyst < num_hystpoints; hyst++)
   {
      expected_hyst[hyst] = hyst_calpoints[range][hyst];

      if (isQtmuTriggerInput(input))
	 QtmuSetTrigHyst (slot, input, expected_hyst[hyst]);
      else
      {
	 QtmuSetVohHyst (slot, input, expected_hyst[hyst]); 
	 QtmuSetVolHyst (slot, input, expected_hyst[hyst]); 
      }
      for (int invert = 0; invert < 2; invert++)
      {  
   		  cal_level = 1.5;
    	  const char *seqName = "TMU_Pulse";
    	  if (!g_sysPhx)
    		  setupOVISequence(slot, seqName, range, cal_level, !invert);
    	  else
    		  setupTHCTL(slot, range, cal_level, !invert, input);

	 //
	 // Binary Search comparator to match OVI
	 double midpoint;
	 if (!(passed = level_search (slot, input,comparator, range, invert,
				      cal_level, FALSE, search_max, search_min, midpoint, seqName)))
	    any_failed = TRUE;

	 hystpoint_measurement[hyst][invert] = (passed) ? midpoint : TR_NO_FLOAT; // save results of binary search

         sprintf (buffer, "%s %s %s %s Hyst:%lf %s", 
                  inputNames[input], comparatorNames[comparator], rangeNames[range], filterNames[filter], 
		  expected_hyst[hyst], invertNames[invert]);
	 //
	 // Datalog results of search
         // SPR 116970:  no conditional datalogging.  Use dlog_printf instead.
	 if (!passed) 
	 {
	    tester->DLogTestMessage(0, "%s FAIL", buffer);
	 }
	 //
	 // Optionally search the comparator through the whole search 
	 // range to test the passing/failing region.
	 // This can be handy for figuring out why it failed.
	 if (ShmooOnFailFlag && !passed)
	 {
	    tester->DLogTestMessage(0, "%s FAIL", buffer);
	    LevelShmoo (slot, input, FALSE, comparator, search_min, search_max, .1, seqName, range, invert);
	 }

      } // for (int invert...	  
      if (hystpoint_measurement[hyst][Vrising] != TR_NO_FLOAT && hystpoint_measurement[hyst][Vfalling] != TR_NO_FLOAT)
         actual_hyst[hyst] = (hystpoint_measurement[hyst][Vrising] - hystpoint_measurement[hyst][Vfalling]);
      else
	 actual_hyst[hyst] = TR_NO_FLOAT;
      if (DebugOutput)
	 // debugging message, print result of binary search
         tester->DLogTestMessage(0, "%s %s %s %s Hyst:%lf Spread:%lf", 
                 inputNames[input], comparatorNames[comparator], rangeNames[range], filterNames[filter],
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
	 tester->DLogTestMessage(0, "calculated hysteresis gain %f, offset = %lf", hyst_gain, hyst_offset); // debug message
      gain = hyst_gain;
      offset = hyst_offset;

      for (unsigned int h=hystSmall; h<=hystLarge; h++) {
         for (unsigned int rf=Vfalling; rf<=Vrising; rf++) {
            // Datalog raw measurements
            snprintf(buffer, sizeof(buffer),
				"%s %s %s %s Hyst Calpoint %d %s",
               inputNames[input], comparatorNames[comparator],
			   rangeNames[range], filterNames[filter],
               h,
			   (rf==0) ? "falling" : "rising");
            int testID = TESTID(HYST_CALPOINT,
               range, filter, comparator, /* calpoint_idx */ h, (!rf),
               h);
            bool r = tester->DLog(testID, buffer, hystpoint_measurement[h][rf],
                                  min_raw_meas[range][h],
                                  max_raw_meas[range][h],
                                  U_NULL, "", slot, input /*channel*/);
            if (r != true) {
               any_failed = TRUE;
            }
         }
      }


      // Datalog gain and offest
      sprintf (buffer, "%s %s %s %s hyst gain", 
               inputNames[input], comparatorNames[comparator], rangeNames[range], filterNames[filter]);
      int testID = TESTID(HYST_GAIN, range, filter, comparator, 0,0,0);
      bool r = tester->DLog(testID, buffer, hyst_gain,
                            hysteresis_gain_min,
                            hysteresis_gain_max,
                            U_NULL, "", slot, input /*channel*/);
      if (r != true) {
         any_failed = TRUE;
      }
      sprintf (buffer, "%s %s %s %s hyst offset", 
               inputNames[input], comparatorNames[comparator], rangeNames[range], filterNames[filter]);
      testID = TESTID(HYST_OFFSET, range, filter, comparator, 0,0,0);
      r = tester->DLog(testID, buffer, hyst_offset,
                       hysteresis_offset_min[range],
                       hysteresis_offset_max[range],
                       U_NULL, "", slot, input /*channel*/);
      if (r != true) {
         any_failed = TRUE;
      }
      //
      // leave hysteresis set to the offset for the level calibration
      // This should be the setting for no hysteresis
      if (isQtmuTriggerInput(input))
	 QtmuSetTrigHyst (slot, input, hyst_offset);
      else
      {
	 QtmuSetVohHyst (slot, input, hyst_offset); 
	 QtmuSetVolHyst (slot, input, hyst_offset); 
      }
   }
   else
   {
      gain = 1;
      offset = 0;
   }
   if (rval) printDriverFail ("calibrate_hysteresis", slot, input);

   return !any_failed;
}

//
// The level calibration
static bool 
calibrate_level (int slot, int input, int comparator, int range, int filter, double &gain, double &offset)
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
      {   0.110,  1.500},    // direct
      {   0.110,  1.500},    // filtered
      {  -6.500,  5.000},    // -5,+25V
      { -15.000,  5.000}     // -15,+100V
   };
   double max_raw_meas[Range_Count][num_calpoints] = {
      {  0.450, 3.750 },     // direct
      {  0.450, 3.750 },     // filtered
      {  2.000, 17.000},     // -5,+25V
      {  5.000, 19.000}      // -15,+100V
   };

   bool passed, any_failed = FALSE;
   double actual_level[num_calpoints], expected_level[num_calpoints];
   double search_min = signal_search_min[range], search_max = signal_search_max[range];
   int rval = 0;

   // Even though they don't affect trigger input measurements, 
   // set signal input comparators to 0 to avoid driver errors
   if (isQtmuTriggerInput(input))
   {
      QtmuSetVoh (slot, signalMap[input], 0);
      QtmuSetVol (slot, signalMap[input], 0);
   }
   //
   // Comparator level calibration
   for (int calpoint_idx = 0; calpoint_idx < num_calpoints; calpoint_idx++)
   { 
      double measurement[2];
      for (int invert = 0; invert < 2; invert++)
      {  
	 expected_level[calpoint_idx] = level_calpoints[range][calpoint_idx];
         const char *seqName = "TMU_Pulse";
     if (!g_sysPhx)
    	 setupOVISequence(slot, seqName, range, expected_level[calpoint_idx], !invert);
     else
    	 setupTHCTL(slot, range, expected_level[calpoint_idx], !invert, input);
     //
     // Binary Search comparator to match OVI
     double midpoint;
     const int REPEATABILITY_COUNT = 1;
     double repeat_min = TR_NO_FLOAT, repeat_max = TR_NO_FLOAT;
     double repeat_accum = 0;
     int repeat_count = 0;
	 for (int repeatability = 0; repeatability < REPEATABILITY_COUNT; repeatability++)
	 {
	    if (!(passed = level_search (slot, input, comparator, range, invert, 
					 expected_level[calpoint_idx], FALSE, search_max, search_min, midpoint, seqName)))
	       any_failed = TRUE;

	    repeat_accum += midpoint;
	    repeat_count++;
	    repeat_min = EVc_Min (repeat_min, midpoint);
	    repeat_max = EVc_Max (repeat_max, midpoint);
	 }
	 if (REPEATABILITY_COUNT > 1)
	    tester->DLogTestMessage(0, "repeatability spread=%f", (repeat_max - repeat_min));
 
	 measurement[invert] = (passed) ? midpoint : TR_NO_FLOAT; // save results of binary search
         sprintf (buffer, "%s %s %s %s %s Calpoint:%lf", 
                  inputNames[input], comparatorNames[comparator], rangeNames[range], 
		  filterNames[filter], invertNames[invert], expected_level[calpoint_idx]);
	 //
	 //
	 // Datalog results of search
	 if (!passed)
	 {
            // SPR 116970:  no conditional datalogging.  Use dlog_printf instead.
            tester->DLogTestMessage(0, "%s FAIL", buffer);
	 }
	 //
	 // Optionally search the comparator through the whole search 
	 // range to test the passing/failing region.
	 // This can be handy for figuring out why it failed.
	 if (ShmooOnFailFlag && !passed)
	 {
	    tester->DLogTestMessage(0, "%s FAIL", buffer);
	    LevelShmoo (slot, input, FALSE, comparator, search_min, search_max, .1, seqName, range, invert);
	 }

      } // for (int invert....

      if (measurement[0] != TR_NO_FLOAT && measurement[1] != TR_NO_FLOAT)
      {
	 actual_level[calpoint_idx] = (measurement[0] + measurement[1]) / 2;
	 double spread = (measurement[1] - measurement[0]); // rising / falling spread is the hysteresis
	 if (DebugOutput)
	    // debugging message, print result of binary search
            tester->DLogTestMessage(0, "%s %s %s %s Calpoint:%f Actual:%lf Hyst:%lf", 
                    inputNames[input], comparatorNames[comparator], rangeNames[range], filterNames[filter],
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
	 tester->DLogTestMessage(0, "level_gain=%f level_offset=%f", level_gain, level_offset);

      gain = level_gain;
      offset = level_offset;

      // Datalog raw measurements
      sprintf(buffer, "%s %s %s %s Level Calpoint 0",
		   inputNames[input], comparatorNames[comparator], rangeNames[range], filterNames[filter]);
      int testID = TESTID(LEVEL_CALPOINT,
         range, filter, comparator, /* calpoint_idx */ 0, /* invert */ 0,
         /*hyst_point*/ 0);

      bool r = tester->DLog(testID, buffer, actual_level[0],
                            min_raw_meas[range][0],
                            max_raw_meas[range][0],
                            U_NULL, "", slot, input /*channel*/);
      if (r != true) {
         any_failed = TRUE;
      }

      sprintf(buffer, "%s %s %s %s Level Calpoint 1",
		   inputNames[input], comparatorNames[comparator], rangeNames[range], filterNames[filter]);
      testID = TESTID(LEVEL_CALPOINT,
         range, filter, comparator, /* calpoint_idx */ 1, /* invert */ 0,
         /*hyst_point*/ 0);
      r = tester->DLog(testID, buffer, actual_level[1],
                       min_raw_meas[range][1],
                       max_raw_meas[range][1],
                       U_NULL, "", slot, input /*channel*/);
      if (r != true) {
         any_failed = TRUE;
      }

      // Datalog gain and offest
      sprintf (buffer, "%s %s %s %s level gain", 
               inputNames[input], comparatorNames[comparator], rangeNames[range], filterNames[filter]);
      testID = TESTID(LEVEL_GAIN, range, filter, comparator, 0,0,
         /*hyst_point*/ 0);
      r = tester->DLog(testID, buffer, gain,
                       level_gain_min,
                       level_gain_max,
                       U_NULL, "", slot, input /*channel*/);
      if (r != true) {
         any_failed = TRUE;
      }
      sprintf (buffer, "%s %s %s %s level offset", 
               inputNames[input], comparatorNames[comparator], rangeNames[range], filterNames[filter]);
      testID = TESTID(LEVEL_OFFSET, range, filter, comparator, 0,0,
         /*hyst_point*/ 0);
      r = tester->DLog(testID, buffer, offset,
                       level_offset_min[range],
                       level_offset_max[range],
                       U_NULL, "", slot, input /*channel*/);
      if (r != true) {
         any_failed = TRUE;
      }
   }
   else
   {
      gain = 1;
      offset = 0;
   }
   if (rval)
      printDriverFail ("calibrate_level", slot, input);

   return !any_failed;
}


//
// Level and hysteresis characterization (aka verify mode).
static bool 
characterize (int slot, int input, int comparator, int range, int filter)
{
   char buffer[512];
   const int num_calpoints = 5;
   const int num_hystpoints = 5;
   double actual_level[num_hystpoints][num_calpoints], actual_hyst[num_hystpoints][num_calpoints];
   double search_min = signal_search_min[range], search_max = signal_search_max[range];
   int rval = 0;
   bool all_verify_passed = true;

   // Even though they don't affect trigger input measurements, 
   // set signal input comparators to 0 to avoid driver errors
   if (isQtmuTriggerInput(input))
   {
      QtmuSetVoh (slot, signalMap[input], 0);
      QtmuSetVol (slot, signalMap[input], 0);
   }
   // Start hyst checking halfway through the range, because the lower end is non-linear (noisy)
   // and will fail anyway
   for (int hyst = 2; hyst < num_hystpoints; hyst++)
   {
      double hyst_level = hyst_max[range] / (num_hystpoints-1) * hyst;
      bool passed;
      double level;

      if (isQtmuTriggerInput(input))
	 QtmuSetTrigHyst (slot, input, hyst_level);
      else
      {
	 QtmuSetVohHyst (slot, input, hyst_level); 
	 QtmuSetVolHyst (slot, input, hyst_level); 
      }
      //
      // Comparator level calibration
      for (int calpoint_idx = 0; calpoint_idx < num_calpoints; calpoint_idx++)
      { 
	 double measurement[2];
	 level = search_min + ((search_max- search_min) / 
			       (num_calpoints + 1) * (calpoint_idx + 1));
	 for (int invert = 0; invert < 2; invert++)
	 {  
            const char *seqName = "TMU_Pulse";
	     if (!g_sysPhx)
	    	 setupOVISequence(slot, seqName, range, level, !invert);
	     else
	    	 setupTHCTL(slot, range, level, !invert, input);
	    //
	    // Binary Search comparator to match OVI
	    double midpoint;

	    if (!(passed = level_search (slot, input, comparator, range, invert, 
					 level, FALSE, search_max, search_min, midpoint, seqName)))
            ;

	    measurement[invert] = (passed) ? midpoint : TR_NO_FLOAT; // save results of binary search
            sprintf (buffer, "%s %s %s %s %s Hyst:%lf Calpoint:%lf",
                     inputNames[input], comparatorNames[comparator], rangeNames[range],
		     filterNames[filter], invertNames[invert], hyst_level, level);
            all_verify_passed &= passed;
	    if (!passed) 
	    {
               // SPR 116970:  no conditional datalogging.  Use dlog_printf instead.
               // 
               // SPR 133560: 'all_verify_passed' depends on 'passed' and no DLog used to
               // represent 'passed'
	       char msg[512];
	       snprintf(msg, sizeof(msg), "%s FAIL", buffer);
	       tester->DLogFailMessage(slot, input /*channel*/, 0, "", msg);
	    }

            //
            // Datalog raw measurements
            sprintf (buffer, "char raw invert %d calpoint %d",
                  invert, calpoint_idx);
            int testID = TESTID(CHARPOINT, 
               range, filter, comparator, calpoint_idx, invert, hyst);

            double loLimit = level + characterize_min[range] - (hyst_level*0.6);
            double hiLimit = level + characterize_max[range] - (hyst_level*0.6);
            if (invert != 0) {
               loLimit = level + characterize_min[range] + (hyst_level*0.6);
               hiLimit = level + characterize_max[range] + (hyst_level*0.6);
            }

            all_verify_passed &= tester->DLog(testID, buffer, measurement[invert],
                                              loLimit,
                                              hiLimit,
                                              U_NULL, "", slot, input /*channel*/);

	    //
	    // Optionally search the comparator through the whole search 
	    // range to test the passing/failing region.
	    // This can be handy for figuring out why it failed.
	    if (ShmooOnFailFlag && !passed)
	    {
	       char msg[512];
	       snprintf(msg, sizeof(msg), "%s FAIL", buffer);
	       LevelShmoo (slot, input, FALSE, comparator, search_min, search_max, .1, seqName, range, invert);
	    }
	 }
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

	 //
	 // Datalog results
         sprintf (buffer, "%s %s %s %s char level @ %f", 
                  inputNames[input], comparatorNames[comparator], 
		  rangeNames[range], filterNames[filter], level);
	 int testID = TESTID(CHAR_LEVEL, range, filter, comparator, calpoint_idx, 0, 0);
	 all_verify_passed &= tester->DLog(testID, buffer, actual_level[hyst][calpoint_idx] - level,
                                           characterize_min[range],
                                           characterize_max[range],
                                           U_NULL, "", slot, input /*channel*/);
         sprintf (buffer, "%s %s %s %s char hyst @ %f", 
                  inputNames[input], comparatorNames[comparator], 
		  rangeNames[range], filterNames[filter], hyst_level);
	 testID = TESTID(CHAR_HYST, range, filter, comparator, calpoint_idx, 0, 0);
	 all_verify_passed &= tester->DLog(testID, buffer, actual_hyst[hyst][calpoint_idx] - hyst_level,
                                           characterize_hyst_min[range],
                                           characterize_hyst_max[range],
                                           U_NULL, "", slot, input /*channel*/);

      } // for calpoint_idx
      //
      // CSV output for loading into a spreadsheet.
      if (GenerateCSVFlag)
      {
	 tester->DLogTestMessage(0, "CSV,LEVEL:SLOT:%d,CH:%d,%s,%s,%s", 
		 slot, input, comparatorNames[comparator], rangeNames[range], filterNames[filter]);
	 for (int calpoint_idx = 0; calpoint_idx < num_calpoints; calpoint_idx++)
	    if (actual_level[hyst][calpoint_idx] == TR_NO_FLOAT)
	       tester->DLogTestMessage(0 , " FAIL");
	    else
	       tester->DLogTestMessage(0, " %7.3f", actual_level[hyst][calpoint_idx]);

	 //
	 // CSV output for loading into a spreadsheet.
// 	 printf ("CSV,HYST:SLOT:%d,CH:%d,%s,%s,%s,Hyst:%lf", 
// 		 slot, input, comparatorNames[comparator], rangeNames[range], filterNames[filter],hyst_level);
// 	 for (int calpoint_idx = 0; calpoint_idx < num_calpoints; calpoint_idx++)
// 	    if (actual_hyst[hyst][calpoint_idx] == TR_NO_FLOAT)
// 	       printf (" FAIL");
// 	    else
// 	       printf (" %7.3f", actual_hyst[hyst][calpoint_idx]);
// 	 printf ("\n");
      }
   } // for hyst
   if (GenerateCSVFlag)
   {
      for (int calpoint_idx = 0; calpoint_idx < num_calpoints; calpoint_idx++)
      {
	 double level = search_min + ((search_max- search_min) / 
			       (num_calpoints + 1) * (calpoint_idx + 1));
	 tester->DLogTestMessage(0, "CSV,HYST:SLOT:%d,CH:%d,%s,%s,%s,Level:%lf", 
		 slot, input, comparatorNames[comparator], rangeNames[range], filterNames[filter], level);
	 for (int hyst = 2; hyst < num_hystpoints; hyst++)
	    if (actual_hyst[hyst][calpoint_idx] == TR_NO_FLOAT)
	       tester->DLogTestMessage(0, "FAIL");
	    else
	       tester->DLogTestMessage(0, " %7.3f", actual_hyst[hyst][calpoint_idx]);
      }
   }
   if (rval)
      printDriverFail ("characterize", slot, input);

   return (rval == 0) && all_verify_passed;

}

//
// AC Compensation calibration:
// The purpose of AC Compensation calibration is the match the impedance of the trimpot to the impedance of
// the capacitance on the input of the attenuated paths. An impedance mismatch will be seen as
// overshoot or undershoot on waveforms coming out of the attenuated path.
// To measure the undershoot / overshoot, we compare the amplitude of a short pulse (2uS determined empirically)
// to the amplitude of a long pulse (50uS, also determined empirically).
// The short pulse does not give the input waveform time to settle. The amplitude of this pulse will be
// the amplitude of an input waveform right after a transition. The long pulse does give the input waveform
// time to settle. The amplitude of this pulse will be the steady state level of the input waveform.
// To calibrate the AC Compensation, we adjust the trimpot (using a binary search) until the amplitude of the
// short, 2uS pulse matches the amplitude of the long, 50uS pulse.
// This also has some effect on the attenuation level of the path, so it's imporant to do this calibration
// before you calibrate the levels of the input path.
static bool
accompensation_calibration (int slot, int input, int path, int &calValue)
{
   QtmuTEDParameters TEDParameters;
   QtmuSelfTestWaveformParameters selfTestWaveformParameters = {
	   SelfTestPulse,        // source
	   SelfTestLowVoltage,   // 5V, 15V or 2.5V hi-current
	   1,                    // period
	   0,                    // PW
	   0,                    // # pulses
	   SelfTestFreeRunning   // free running
   };

   eQtmuCalpotRegister wiper = (path ==  BufferedPath_25V) ? wiperA : wiperB;
   double high_search_min, high_search_max;
   double low_search_min, low_search_max;
   double midpoint[2];
   double overshoot = TR_NO_FLOAT;
   bool rval = 0;
   bool failed = 0;
   char buffer[256];
   double min_diff = TR_NO_FLOAT;
   int min_trimpot_setting;
   bool thisInputResult = true;

   if (path == BufferedPath_25V)
   {
      selfTestWaveformParameters.DC_Mode = SelfTestLowVoltage;
      high_search_min = 3;  // the level of the LowVoltage setting is around 7V
      high_search_max = 10;
      low_search_min = -2;  // the level of the LowVoltage setting is around 7V
      low_search_max = 3;
   }
   else
   {
       selfTestWaveformParameters.DC_Mode = SelfTestHighVoltage;
       high_search_min = 12; // the level of the HighVoltage setting is around 15V
       high_search_max = 35;
       low_search_min = -5; // the level of the HighVoltage setting is around 15V
       low_search_max = 12;
   }

   // SPR 129541:  Use the 100KHz filter to eliminate hi-freq noise on the
   // waveform.  We only want to see distortion caused by incorrect
   // compensation.
   if (!g_sysPhx) // SPR 156606: Use the 100KHz filter only for X-series QFVI
	              // for others - use 1Mhz filter
	   connectPath (slot, input, Comp_Stop, path, Filter100KHz);
   else
	   connectPath (slot, input, Comp_Stop, path, Filter1MHz);


   // We are using TED mode measurements for this test. We don't really care about
   // the result of the measurement, only whether it succeeded (saw a transition).
   // TED is simpler because it involves only a single comparator
   TEDParameters.Events = 2;
   TEDParameters.TimeFormat = TimeAbsolute; // or TimeRelative
   TEDParameters.SynchronousMode = FALSE;
   TEDParameters.MuxMode = FALSE;
   TEDParameters.StartEdge = RisingEdge;
   TEDParameters.Threshold = Voh;
   QtmuSetTEDMode (slot, signalMap[input], &TEDParameters);

   // SPR 124967:  Set comparator values for other channels out of the way,
   // so they do not switch while this channel is being tested.
   for (int otherInput=QTMU_SIGNAL1_A; otherInput<=QTMU_TRIGGER4; otherInput++) 
   {
	  if (otherInput == input) {
	     continue;
	  }
	  if (isQtmuTriggerInput(otherInput)) {
		 QtmuSetTrigHyst (slot, otherInput, hyst_max[path]);
		 // TODO:  Uncomment the following line, AFTER testing it on hardware.
		 //QtmuSetVtrig (slot, otherInput, low_search_min);
		 QtmuApplyTriggerLevels(slot, triggerMap[otherInput]);
	  }
	  else {
		 QtmuSetVohHyst (slot, otherInput, hyst_max[path]); 
		 QtmuSetVolHyst (slot, otherInput, hyst_max[path]); 
		 QtmuSetVoh (slot, otherInput, low_search_min);
		 QtmuSetVol (slot, otherInput, low_search_min);
		 QtmuApplySignalLevels(slot, signalMap[otherInput]);
	  }
	  if (g_sysPhx && !(input >= QTMU_TRIGGER1 && otherInput == signalMap[input]))
	  {
		  // SPR 156606: for QFVIx boards disconnect other inputs
		  // to eliminate an extra load which minimizes overshoot from the self test generator
		  QtmuDisconnectPath(slot, otherInput);
		  StiIDriver::WaitmSec(15);
	  }
   }
	qtmu->WaitWithSlotWrite(1000 * 1, slot);

   int trimpot_increments[3] = { 25, 5, 1 };
   int trimpot_min = 0;
   int trimpot_max = 256;
   for (int trimpot_increments_idx = 0; trimpot_increments_idx < 3; trimpot_increments_idx++)
   {
      int trimpot_inc = trimpot_increments[trimpot_increments_idx];
      min_diff = TR_NO_FLOAT;
   //
   // Binary search the trimpot value
      for (int trimpot_mid = trimpot_min; trimpot_mid < trimpot_max; trimpot_mid += trimpot_inc)
   {
      rval |= (QtmuSetCalpot(slot, input, wiper, trimpot_mid) != STISTATUS_OK);
     StiIDriver::WaitWithSlotWrite(500, slot);  // Allow settling time for DAC.
     
      //
      // Loop over two pulse widths
      for (int pulse_width_idx = 0; pulse_width_idx < 2; pulse_width_idx++)
      {
	 //
	 // Start the self test circuit, which we are using to generate the input waveform
	 selfTestWaveformParameters.PulseWidth = pulse_widths[pulse_width_idx];
	 selfTestWaveformParameters.Period = pulse_widths[pulse_width_idx]*2.0;
	 rval |= (QtmuSetSelfTestWaveform (slot, &selfTestWaveformParameters) != STISTATUS_OK);
	 rval |= (QtmuStartSelfTestWaveform (slot) != STISTATUS_OK);
	 StiIDriver::WaitWithSlotWrite(1000, slot); // settling time for calpot

	    int wait_count = (int)(pulse_widths[pulse_width_idx] / 1e-6) * 2;

	    double high_result, low_result;
            // OVI sequence name is don't-care when using the self-test
            // generator in a level search.
	    bool high_passed = level_search (slot, input, Comp_Stop, path, FALSE, 0, TRUE,
					     high_search_max, high_search_min, high_result, "SeqName_NA", wait_count);

	    bool low_passed = level_search (slot, input, Comp_Stop, path, FALSE, 0, TRUE,
					    low_search_min, low_search_max, low_result, "SeqName_NA", wait_count);

	    midpoint[pulse_width_idx] = high_result - low_result;
         sprintf (buffer, "%s %s pulse width=%.0lfuS AC Compensation search @ %d", 
                  inputNames[input], rangeNames[path], pulse_widths[pulse_width_idx]*1e6, trimpot_mid);

	 if (DebugOutput) 
	 {
	       if (low_passed && high_passed)
		  tester->DLogTestMessage(0, "%s  low=%lf, high=%lf, pk-pk=%lf", buffer, low_result, high_result, midpoint[pulse_width_idx]);
	       else
	          tester->DLogTestMessage(0, "%s=level search FAIL", buffer);
	 }
	    if (!low_passed || !high_passed)
	    midpoint[pulse_width_idx] = TR_NO_FLOAT;

	 rval |= (QtmuStopSelfTestWaveform (slot) != STISTATUS_OK);
      }  // for pulse_width_idx
      double difference;
      if (midpoint[1] != TR_NO_FLOAT && midpoint[0] != TR_NO_FLOAT)
      {
	 difference = midpoint[1] - midpoint[0];
	 if (DebugOutput)
	    tester->DLogTestMessage(0, "pulse width level difference at AC Compensation setting %d = %lf", trimpot_mid, difference);
      }
	 else // measurement failed
	 {
	    if (DebugOutput)
	       tester->DLogTestMessage(0, "measurement failure at AC Compensation setting %d", trimpot_mid);
	 }
	 if (fabs(difference) <= min_diff)
	 {
	    min_trimpot_setting = trimpot_mid;
	    min_diff = fabs(difference);
	 }
      } // for trimpot_mid
      trimpot_min = min_trimpot_setting - trimpot_inc;
      trimpot_max = min_trimpot_setting + trimpot_inc;
      if (trimpot_min < 0)	 trimpot_min = 0;
      if (trimpot_max > 256)	 trimpot_max = 256;
   }   // for trimpot_increments_idx
   overshoot = min_diff; // the final different between the amplitude of the two pulses, should be tested
   //
   // Datalog results
   // Log the trimpot setting as an integer, with limits corresponding to the
   // DAC range.  Then log it again as a float, with wide limits for good Cpk.
   // By doing this, we 1) have a reasonable pass/fail test for the
   // compensation cal, and 2) the cal values will appear in the STDF, but not
   // cause low-Cpk alarms.

   sprintf (buffer, "%s %s AC Compensation setting",
            inputNames[input], rangeNames[path]);
   int testID = TESTID(TRIM_SETTING, path, Filter10MHz, 0,0,0,0);
   thisInputResult &= tester->DLog(testID, buffer, min_trimpot_setting,
                                  static_cast<int>(trimpot_setting_min),
                                  static_cast<int>(trimpot_setting_max),
                                  U_NULL, "", slot, input /*channel*/);
   sprintf (buffer, "%s %s AC Comp DAC Value Analysis", 
            inputNames[input], rangeNames[path]);
   testID = TESTID(TRIM_SETTING, path, Filter10MHz, 0,0,0,0);
   thisInputResult &= tester->DLog(testID, buffer, static_cast<double>(min_trimpot_setting),
                                   trimpot_setting_min,
                                   trimpot_setting_max,
                                   U_NULL, "", slot, input /*channel*/);
   if (DebugOutput)
     tester->DLogTestMessage(0, "%s %d", buffer, min_trimpot_setting);

   sprintf (buffer, "%s %s AC Compensation overshoot", 
            inputNames[input], rangeNames[path]);
   testID = TESTID(TRIM_OVERSHOOT, path, Filter10MHz, 0,0,0,0);
   thisInputResult &= tester->DLog(testID, buffer, overshoot,
                                   trimpot_overshoot_min[path],
                                   trimpot_overshoot_max[path],
                                   U_NULL, "", slot, input /*channel*/);

   if (!(rval || failed))
   {
      calValue = min_trimpot_setting;
   }
   else
   {
      calValue = (path == BufferedPath_25V) ? QTMU_BUFFERED_PATH_25V_NOM_TRIM : QTMU_BUFFERED_PATH_100V_NOM_TRIM;
   }
      rval |= (QtmuSetCalpot(slot, input, wiper, calValue) != STISTATUS_OK);
	qtmu->WaitWithSlotWrite(1000 * 5, slot);

   if (rval)
      printDriverFail ("AC Compensation", slot, input);

   return (thisInputResult);
}

// Put the self-test generator in a known state (output low), by running a
// single pulse.
static bool
ClearSelfTestGen (int slot, int path)
{
   QtmuSelfTestWaveformParameters selfTestWaveformParameters = {
	   SelfTestPulse,        // source
	   SelfTestLowVoltage,   // 5V, 15V or 2.5V hi-current
	   1,                    // period
	   0,                    // PW
	   1,                    // # pulses
	   SelfTestLimited       // free running
   };
   bool rval = 0;

   if (path == BufferedPath_25V)
   {
      selfTestWaveformParameters.DC_Mode = SelfTestLowVoltage;
   }
   else
   {
      selfTestWaveformParameters.DC_Mode = SelfTestHighVoltage;
   }

   rval |= QtmuStopSelfTestWaveform(slot);
   // Wait for pulse in progress to complete.
	qtmu->WaitWithSlotWrite(1000 * 1, slot);


   double pulse_width = 30.0E-9;    // 30 nsec, minimum pulse width
   selfTestWaveformParameters.PulseWidth = pulse_width;
   selfTestWaveformParameters.Period = pulse_width*2.0;
   rval |= (QtmuSetSelfTestWaveform (slot, &selfTestWaveformParameters) != STISTATUS_OK);
   rval |= (QtmuStartSelfTestWaveform (slot) != STISTATUS_OK);
   // Wait for the single pulse to complete.
   StiIDriver::WaitWithSlotWrite(1, slot);

   if (rval)
      printDriverFail ("ClearSelfTestGen", slot);

   return (rval);
}

//
// AC Compensation characterization (aka verify mode)
static bool
accompensation_characterize (int slot, int input, int path)
{
   QtmuTEDParameters TEDParameters;
   QtmuSelfTestWaveformParameters selfTestWaveformParameters = {
	   SelfTestPulse,        // source
	   SelfTestLowVoltage,   // 5V, 15V or 2.5V hi-current
	   1,                    // period
	   0,                    // PW
	   0,                    // # pulses
	   SelfTestFreeRunning   // free running
   };
   double high_search_min, high_search_max;
   double low_search_min, low_search_max;
   const int pulse_width_count = 2;
   double midpoint[pulse_width_count];
   bool rval = 0;
   bool failed = 0;
   char buffer[256];

   if (path == BufferedPath_25V)
   {
      selfTestWaveformParameters.DC_Mode = SelfTestLowVoltage;
      high_search_min = 3;  // the level of the LowVoltage setting is around 7V
      high_search_max = 10;
      low_search_min = -2;  // the level of the LowVoltage setting is around 7V
      low_search_max = 3;
   }
   else
   {
      selfTestWaveformParameters.DC_Mode = SelfTestHighVoltage;
      high_search_min = 12; // the level of the HighVoltage setting is around 15V
      high_search_max = 35;
      low_search_min = -5; // the level of the HighVoltage setting is around 15V
      low_search_max = 12;
   }
   connectPath (slot, input, Comp_Stop, path, Filter10MHz);

   TEDParameters.Events = 2;
   TEDParameters.TimeFormat = TimeAbsolute; // or TimeRelative
   TEDParameters.SynchronousMode = FALSE;
   TEDParameters.MuxMode = FALSE;
   //
   //

   rval |= ClearSelfTestGen(slot, path);
	qtmu->WaitWithSlotWrite(1000 * 1, slot);

   TEDParameters.StartEdge = RisingEdge;
   TEDParameters.Threshold = Voh;
   QtmuSetTEDMode (slot, signalMap[input], &TEDParameters);
   // Do we still need 2 QtmuStart's after setting TED mode?


   // SPR 124967:  Set comparator values for other channels out of the way,
   // so they do not switch while this channel is being tested.
   for (int otherInput=QTMU_SIGNAL1_A; otherInput<=QTMU_TRIGGER4; otherInput++) 
   {
	  if (otherInput == input) {
	     continue;
	  }
	  if (isQtmuTriggerInput(otherInput)) {
		 QtmuSetTrigHyst (slot, otherInput, hyst_max[path]);
		 QtmuSetVtrig (slot, otherInput, low_search_min);
		 QtmuApplyTriggerLevels(slot, triggerMap[otherInput]);
	  }
	  else {
		 QtmuSetVohHyst (slot, otherInput, hyst_max[path]); 
		 QtmuSetVolHyst (slot, otherInput, hyst_max[path]); 
		 QtmuSetVoh (slot, otherInput, low_search_min);
		 QtmuSetVol (slot, otherInput, low_search_min);
		 QtmuApplySignalLevels(slot, signalMap[otherInput]);
	  }
   }
	qtmu->WaitWithSlotWrite(1000 * 1, slot);

   rval |= ((QtmuStart(slot, signalMap[input])) != STISTATUS_OK);
	qtmu->WaitWithSlotWrite(1000 * 1, slot);

   double min_level = TR_NO_FLOAT, max_level = TR_NO_FLOAT;
   for (int pulse_width_idx = 0; pulse_width_idx < pulse_width_count; pulse_width_idx ++)
   {
      double pulse_width = pulse_widths[pulse_width_idx];
      selfTestWaveformParameters.PulseWidth = pulse_width;
      selfTestWaveformParameters.Period = pulse_width*2.0;
      rval |= (QtmuSetSelfTestWaveform (slot, &selfTestWaveformParameters) != STISTATUS_OK);
      rval |= (QtmuStartSelfTestWaveform (slot) != STISTATUS_OK);
	qtmu->WaitWithSlotWrite(1000 * 1, slot);
      int wait_count = (int)(pulse_width / 1e-6) * 4;

      double high_result, low_result;
      // OVI sequence name is don't-care when using the self-test
      // generator in a level search.
      bool high_passed = level_search (slot, input, Comp_Stop, path, FALSE, 0, TRUE,
				       high_search_max, high_search_min, high_result, "SeqName_NA", wait_count);

      bool low_passed = level_search (slot, input, Comp_Stop, path, FALSE, 0, TRUE,
				      low_search_min, low_search_max, low_result, "SeqName_NA", wait_count);

      midpoint[pulse_width_idx] = high_result - low_result;
      sprintf (buffer, "%s %s pulse width=%.0lfuS AC Compensation search", 
               inputNames[input], rangeNames[path], pulse_width*1e6);

      if (DebugOutput)
	{
	 if (low_passed && high_passed)
	    tester->DLogTestMessage (0, "%s  low=%lf, high=%lf, pk-pk=%lf", buffer, low_result, high_result, midpoint[pulse_width_idx]);
	 else
	    tester->DLogTestMessage(0, "%s=FAIL", buffer);
	}
      rval |= (QtmuStopSelfTestWaveform (slot) != STISTATUS_OK);

      sprintf (buffer, "slot:%d chan:%d %s PulseWidth:%lf %s =", 
	       slot, input, rangeNames[path], pulse_width, comparatorNames[Comp_Stop]);

      if (!low_passed || !high_passed)
      {
	 midpoint[pulse_width_idx] = TR_NO_FLOAT;
	 failed |= TRUE;
         // SPR 116970:  no conditional datalogging.  Use dlog_printf instead.
         //
         // SPR 133560: 'failed' depends on 'high_passed' and 'low_passed' and no DLog used to
         // represent them
         char msg[512];
         snprintf(msg, sizeof(msg), "%s FAIL", buffer);
         tester->DLogFailMessage(slot, input /*channel*/, AUTONUM, "", msg);
      }
      else if (DebugOutput)
	 tester->DLogTestMessage(0, "%s %lf", buffer, midpoint[pulse_width_idx]);

      min_level = EVc_Min (min_level, midpoint[pulse_width_idx]);
      max_level = EVc_Max (max_level, midpoint[pulse_width_idx]);
   }

   //
   // Datalog results
   sprintf (buffer, "%s %s AC Compensation characterize", 
            inputNames[input], rangeNames[path]);
   int testID = TESTID(TRIM_CHAR_OVERSHOOT, path, Filter10MHz, 0,0,0,0);
   bool r = tester->DLog(testID, buffer, max_level - min_level,
                         trimpot_overshoot_min[path],
                         trimpot_overshoot_max[path],
                         U_NULL, "", slot, input /*channel*/);
   if (r == false) {
      failed = TRUE;
   }

   if (GenerateCSVFlag)
   {
      tester->DLogTestMessage(0, "CSV,AC_COMP:SLOT:%d,CH:%d,%s:", slot, input, rangeNames[path]);
      for (int pulse_width_idx = 0; pulse_width_idx < pulse_width_count; pulse_width_idx ++)
         tester->DLogTestMessage(0, " %7.3f", midpoint[pulse_width_idx]);
   }

   if (rval)
      printDriverFail ("AC Compensation", slot, input);

   return (!(rval || failed));
}

// Write TMU board serial number to the STDF file (i.e. as a double)
static void logSerialNumber(
   unsigned int  slot,
   const char   *brdType,
   const char   *serialNumString)
{

   // These are printed for info only (no pass/fail limits).
   char msg[256];

   int iBoardSerialNum = atoi(serialNumString);
   double boardSerialNum = static_cast<double>(iBoardSerialNum); 

   int testID = TESTID(PART_SERIAL_NUM,0,0,0,0,0,0);

   // bounds of +/- infinite should result in the 'between' call always
   // passing

   sprintf(msg, "%s serial number: %s", brdType, serialNumString);

   tester->DLog(testID, msg, boardSerialNum,
                boardSerialNum,
                boardSerialNum,
                U_NULL, "", slot, TR_NO_INT);
}

// Check to see if the PMU is calibrated.  Cal valid status is stored on a
// per-tester basis, not per board, so if one OVI is un-calibrated, all PMU's
// are effectively un-calibrated, and will fail this test.
bool OviTest(unsigned int slot)
{
  if ( !g_pmu->is_pmu_calibrated(slot)  ) {
    char msg[512];
    snprintf(msg, sizeof(msg), "PMU for slot %d is not calibrated.  Exiting!",
              slot);
    tester->DLogTestMessage(1, msg);
    return(false);
 }

  return (true);
}  // OviTest()

//------------------------------------------------------------------------------
CCV_STATE QtmuCalibration(unsigned int slot)
{
	bool rval = 0;
	Chicklet *p_Ilbtm = NULL;
	DebugOutput = FALSE;
	QtmuSetDebugFlag(0);

	CCV_STATE overallResult = CCV_PASSED;
	char    titleString[1024];

	loadQtmuCalibrationParameters();
	ShmooOnFailFlag = ShmooOnFail;
	GenerateCSVFlag = GenerateCSV;

	// Magic incantation to generate voluminous output
	if (debug_bit0)
		DebugOutput = TRUE;


	// Copy the test-enable setting from the test method member data to a
	// file-global var used by the non-member cal functions.
	run_compensation_cal_vrf = Enable_Compensation_CalVrf;

	// Setup
	//-------------------------------------------------------------
	if (VerifyMode) {
		sprintf(titleString, "QTMU DC Verify");
	} else {
		sprintf(titleString, "QTMU DC Calibration");
	}
	tester->DLogTestTitle(titleString);

	// Check for existence of UILB loadboard
	bool loadboardOK = false;
	bool forceInternalPath = false;
	if (debug_bit1) {
		forceInternalPath = true;
		DcvLoadboardInterface::HwInactivate(); // Open loadboard relays
		tester->DLogTestMessage(1, "Warning, Calibration is using internal paths which reduces voltage accuracy on the direct and indirect inputs");
	}
	else // !forceInternalPath
	{
		// Read the loadboard ID and print messages about it.
		loadboardOK = isLoadboardOK();
	}

	// Abort if the OVI is un-calibrated.
	if (! OviTest(slot)) {
		return CCV_ABORTED;
	}

	Qtmu *qtmu = (Qtmu*) GetIDriverPointer(TH_SLOT_QTMU);
	QtmuBoard* qtmuBoard = QtmuGetBoard(slot);
	qtmu->BoardInit(slot);

	//
	// Check for minimal required revision level
	const char *qtmu_partNumber = "974-1045-00";
	const char *qtmu_reqRevision = "GA";
	const char *qtmp_partNumber = "974-1111-00";
	const char *qtmp_reqRevision = "AA";
	const char *qtmpx_partNumber = "979-1568";
	const int qtmu_reqVersion = 1;
	const int qtmp_reqVersion = 0;
	bool isQtmu = false;
	bool isQtmp = false;

	const DcvPmu::PmuInfo *pmu_info;

	if (g_pmu != NULL)
	{
		if (g_pmu->init(slot) == false)
		{
			tester->DLogTestMessage(0,"QTMU Calibration: Failure to Initalize PMU");
			return CCV_FAILED;
		}
		pmu_info = g_pmu->get_pmu_info();
		g_sysPhx = (pmu_info->pmu_type == DcvPmu::PHX_THCTL) ? true : false;
		g_pmuChan1 = pmu_info->first_channel_num;
		g_pmuChan2 = g_pmuChan1+1;
		if (g_sysPhx) {
			g_pmuChan2 = g_pmuChan1; // for Phoenix system there is only one Channel.
		}
	}
	else
	{
		tester->DLogTestMessage(0,"QTMU Calibration: PMU not Detected");
		return CCV_FAILED;
	}

	StiFlashHeader  eeProm;
	if (!g_sysPhx)
	{
		qtmu->ReadEEPromHeader(slot, eeProm);
	}
	else
	{
		const Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
		const Core::InstrumentId &instrId(instr->getId());

		eeProm.SetPartNumber   (instrId.partNum().c_str());
		eeProm.SetBoardVersion (instrId.variationId().c_str());
		eeProm.SetBoardRevision(instrId.revisionId().c_str());
		eeProm.SetSerialNumber (instrId.serialNum().c_str());
	}
	const char *partNumString = eeProm.GetPartNumber();
	if (strncmp(qtmu_partNumber, partNumString, 8) == 0) {
		isQtmu = true;
	}
	else if (strncmp(qtmp_partNumber, partNumString, 8) == 0) {
		isQtmp = true;
	}
	else if (strcmp(qtmpx_partNumber, partNumString) == 0) {
		isQtmp = true;
	}

	const char *eeString = eeProm.GetBoardVersion();
	int version = atoi(eeString);

	const char *revisionString = eeProm.GetBoardRevision();

	bool isRequiredVersion = true;
	char buff[256];
	if (isQtmu) {
		LbLogHeader(slot, "Qtmu", eeProm);
		if ((version < qtmu_reqVersion) ||
				((version == qtmu_reqVersion) && (strncmp (revisionString, qtmu_reqRevision, 2) < 0)))
		{
			isRequiredVersion = false;
			sprintf (buff, "Slot %d is not of the required revision. QTMU Calibration requires board version %d revsion %s or higher.\n This board is version %d revision %s", slot, qtmu_reqVersion, qtmu_reqRevision, version, revisionString);
		}
	}
	else if (isQtmp) {
		LbLogHeader(slot, "Qtmp", eeProm);
		if ((version < qtmp_reqVersion) ||
				((version == qtmp_reqVersion) && (strncmp (revisionString, qtmp_reqRevision, 2) < 0)))
		{
			isRequiredVersion = false;
			sprintf (buff, "Slot %d is not of the required revision. QTMP Calibration requires board version %d revision %s or higher.\n This board is version %d revision %s", slot, qtmp_reqVersion, qtmp_reqRevision, version, revisionString);
		}
	}

	const char *serialNumString = eeProm.GetSerialNumber();
	logSerialNumber(slot, (isQtmp ? "Qtmp" : "Qtmu"), serialNumString);

	if (isRequiredVersion == false) {
		tester->DLogFailMessage(slot, 0, 0, buff, "");
		return CCV_FAILED;
	}

	bool useExternalLB = !forceInternalPath;
	if (useExternalLB)
	{
		// Check for existence of chicklet, set chicklet relays,
		// and complain if the chicklet is wrong or missing.
		bool chickletPresent = loadboardOK && isChickletOK(slot);
		if (!chickletPresent || !loadboardOK)
		{
			tester->DLogFailMessage(slot, 0, 0, "Incorrect Loadboard/Chicklet", "");
			return CCV_FAILED;
		}
		// Connect the OVI (Force and Sense) to all 12 DutIO signals on the Chicklet 
		UINT chickletSlot  = instrumentSlotToLbSlot(slot);
		p_Ilbtm = new Chicklet(chickletSlot);
		p_Ilbtm->WritePort(OVI_FETS);
	}

	if (!VerifyMode) {
		// Calibration loads nominal cal values, and temporarily sets the cal state to CCV_PASSED
		// so that the cal values from previous cal steps are applied during subsequent steps
		// (e.g. AC compensation values are used during levels cal,
		// and levels cal values are used during hysteresis)
		QtmuLoadNominalCalFactors(slot);  // Loads nominal cal factors into the cal table
		qtmuBoard->SetCalibrated(CCV_PASSED);  // Tells the driver to use the cal table
	}

	rval |= (QtmuInitialize(slot) != STISTATUS_OK);                 // Init board

	// Iterate over 12 inputs per board
	for (int input = StartChannel; input <= EndChannel; input++)
	{
			if (g_pmu->init(slot) == false)
			{
				tester->DLogTestMessage(0,"QTMU Calibration: Failure to Initalize PMU");
				if (p_Ilbtm) delete p_Ilbtm;
				return CCV_FAILED;
			}

		PhxXAdapterUtils::controlXAdapterCalRelays(slot, true);
		int pin = channelMap[input];
		QtmuCalFactors* CalFactors = qtmuBoard->CalFactors();

		sprintf(titleString, "Slot %d %s", slot, inputNames[input]);
		tester->DLogTestSubtitle(titleString);

		//
		// Iterate over voltage ranges
		for (eQtmuPath range = DirectPath; range <= BufferedPath_100V; range++)
		{
			eQtmuFilter connect_filt = Filter100KHz;
			if (range == DirectPath)
				connect_filt = FilterNotSpecified;

			if (range == DirectPath || range == IndirectPath)
			{
				if (g_sysPhx)
				{
					g_pmu->disconnect_channel (slot, g_pmuChan2);
					g_pmu->force(slot, g_pmuChan2, 0.0,	16.0, 0.001e-3, 1e-3, DcvPmu::ForceCurrent);
					g_pmu->close_relay_cal_bus(slot, g_pmuChan2);  // Connect OVI channel to backplane
					g_pmu->gate_on(slot, g_pmuChan2);
					rval |= (QtmuDisconnectPath(slot, input) != STISTATUS_OK);    // Disconnect connected QTMU path
					// Close relays now while OVI is at 0V
					rval |= connectPath(slot, input, Comp_Stop, range, connect_filt);
					rval |= (QtmuConnectCalBusPath(slot, input) != STISTATUS_OK); // Connect input to cal bus
					rval |= (QtmuConnectCalbusToBackplane(slot) != STISTATUS_OK);  // Connect QTMU calbus to backplane calbus
				}
				else if (useExternalLB)
				{    // Use LOADBOARD path (Ovi connected to Dut IO input via Chicklet)
					g_pmu->disconnect_channel (slot, g_pmuChan2);
					g_pmu->force(slot, g_pmuChan2, 0.0,	16.0, 200e-3, 200e-3, DcvPmu::ForceVoltage);
					g_pmu->connect_channel(slot, g_pmuChan2); // connect pmu to loadboard
					g_pmu->close_local_ground_sense(slot);
					g_pmu->gate_on(slot, g_pmuChan2);
					rval |= (QtmuDisconnectCalbusFromBackplane(slot) != STISTATUS_OK);
					rval |= (QtmuDisconnectPath(slot, input) != STISTATUS_OK);        // Disconnect connected QTMU path
					// Connect Ovi 2 on Chicklet (ANLGF2/ANLGS2) to all 12 DutIO signals
					p_Ilbtm->WritePort(OVI_FETS);
					// Close relays now while OVI is at 0V
					rval |= connectPath(slot, input, Comp_Stop, range, connect_filt);
					rval |= (QtmuConnectDutPath(slot, input) != STISTATUS_OK);        // Connect input to DUT
				}
			}
			else
			{  // Use INTERNAL path (Ovi connected to Qtmu via backplane Calbus)
				g_pmu->disconnect_channel (slot, g_pmuChan2);
				g_pmu->force(slot, g_pmuChan2, 0.0,	16.0, 200e-3, 200e-3, DcvPmu::ForceVoltage);
				g_pmu->close_relay_cal_bus(slot, g_pmuChan2);  // Connect OVI channel to backplane
				g_pmu->close_local_ground_sense(slot);
				g_pmu->gate_on(slot, g_pmuChan2);
				rval |= (QtmuDisconnectPath(slot, input) != STISTATUS_OK);    // Disconnect connected QTMU path
				if (p_Ilbtm) {
					p_Ilbtm->WritePort(CHICKLET_OFF);
				}
				// Close relays now while OVI is at 0V
				rval |= connectPath(slot, input, Comp_Stop, range, connect_filt);
				rval |= (QtmuConnectCalBusPath(slot, input) != STISTATUS_OK); // Connect input to cal bus
				rval |= (QtmuConnectCalbusToBackplane(slot) != STISTATUS_OK);  // Connect QTMU calbus to backplane calbus
			}
			qtmu->WaitWithSlotWrite(1000 * 1, slot);
			//
			// trimpot calibration for 25V and 100V range. Must be run before calibrating levels and hysteresis
			if (range == BufferedPath_25V || range == BufferedPath_100V)
			{
				// We are calibrating the 25 or 100V range, so we are using internal paths
				rval |= (QtmuDisconnectCalbusFromBackplane(slot) != STISTATUS_OK);
				qtmu->WaitWithSlotWrite(1000 * 1, slot);

				// Connect all 12 inputs to the cal bus to create an extra load which minimizes
				// overshoot from the self test generator
				for (int inputIdx = QTMU_SIGNAL1_A; inputIdx <= QTMU_TRIGGER4; inputIdx++)
				{
					// Always use the 10MHz filter, the others will round off the waveform and we
					// will not see the over/undershoot we are trying to eliminate.
					// SPR 116763: Put all the channels on the same range and filter
					rval |= connectPath(slot, inputIdx, Comp_Stop, range, Filter10MHz);
					//#define INSERT_BUG 0   // SPR 116763
#undef INSERT_BUG
#ifdef INSERT_BUG
#if INSERT_BUG != 0
					// Insert bug to see if this is the problem
					if (inputIdx != input)
						rval |= connectPath(slot, inputIdx, Comp_Stop, IndirectPath, Filter10MHz);
#endif /* INSERT_BUG != 0 */
#endif /* INSERT_BUG */
					rval |= (QtmuConnectCalBusPath(slot, inputIdx) != STISTATUS_OK);
				}
				qtmu->WaitWithSlotWrite(1000 * 5, slot);

				int ACCompensationCalValue;
				if (VerifyMode) {
					if (run_compensation_cal_vrf) {
						// SPR 124967:  run AC compensation verify only if that
						// test is enabled .  We've had some intermittent fails,
						// and need a way to disable the test.
						bool r = accompensation_characterize (slot, input,
								range);
						if (r != true) {
							overallResult = CCV_FAILED;
						}
					}
				}
				else
				{
					if (range == BufferedPath_25V) {
						ACCompensationCalValue = QTMU_BUFFERED_PATH_25V_NOM_TRIM;
					}
					else {
						ACCompensationCalValue = QTMU_BUFFERED_PATH_100V_NOM_TRIM;
					}
					bool r;
					r = accompensation_calibration (slot, input, range, ACCompensationCalValue);

					if (r != true) {
						overallResult = CCV_FAILED;
					}
					if (range == BufferedPath_25V) {
						CalFactors->SetTrimpot25VCal(input-1, ACCompensationCalValue);
					}
					else
					{
						CalFactors->SetTrimpot100VCal(input-1, ACCompensationCalValue);
					}
				}

				// Disconnect the other 11 inputs (i.e. disconnect from the cal bus)
				for (int inputIdx = QTMU_SIGNAL1_A; inputIdx <= QTMU_TRIGGER4; inputIdx++)
				{
					if (inputIdx != input) {
						rval |= (QtmuDisconnectPath(slot, inputIdx) != STISTATUS_OK);
					}
				}
				qtmu->WaitWithSlotWrite(1000 * 5, slot);

				// We are calibrating the 25 or 100V range, so we are using internal paths
				rval |= (QtmuConnectCalbusToBackplane(slot) != STISTATUS_OK);
				qtmu->WaitWithSlotWrite(1000 * 1, slot);
			}
			for (int comparator = Comp_Start; comparator <= Comp_Stop; comparator++)
			{
				// Trigger inputs have only one comparator
				if (isQtmuTriggerInput(input) && comparator == Comp_Start) continue;

				for (int filter = Filter100KHz; filter < InvalidFilter; filter++)   // Iterate over filters
				{
					// Not all combinations of filter and range are viable, skip the ones that aren't
					if (filter == FilterOpen) continue;
					if (filter == FilterNotSpecified && range != DirectPath) continue;
					if (filter != FilterNotSpecified && range == DirectPath) continue;

					// Setup QTMU parameters for measurements
					if (connectPath (slot, input, comparator, range, (eQtmuFilter)filter))
					{
						if (p_Ilbtm) delete p_Ilbtm;
						return CCV_FAILED;
					}

					bool passed;

					if (VerifyMode)
					{
						passed = characterize (slot, input, comparator, range, filter);
						if (passed != true) {
							overallResult = CCV_FAILED;
						}
					}
					else
					{
						double level_gain_calc = TR_NO_FLOAT, level_offset_calc = TR_NO_FLOAT;

						passed = calibrate_level (slot, input, comparator, range, filter,
								level_gain_calc, level_offset_calc);

						if (passed != true) {
							overallResult = CCV_FAILED;
						}
						//
						// set level gain/offset so we do hysteresis with calibrated levels
						eQtmuLevelDAC dac = GetDAC(input, comparator);
						CalFactors->SetLevelGain (pin, (eQtmuPath)range, (eQtmuFilter)filter, dac, level_gain_calc);
						CalFactors->SetLevelOffset (pin, (eQtmuPath)range, (eQtmuFilter)filter, dac, level_offset_calc);

						double hyst_gain = TR_NO_FLOAT, hyst_offset = TR_NO_FLOAT;
						passed = calibrate_hysteresis (slot, input, comparator, range, filter, hyst_gain, hyst_offset);

						if (passed != true) {
							overallResult = CCV_FAILED;
						}
						eQtmuLevelDAC hystDac = GetHystDAC(input, comparator);
						CalFactors->SetLevelGain (pin, (eQtmuPath)range, (eQtmuFilter)filter, hystDac, hyst_gain);
						CalFactors->SetLevelOffset (pin, (eQtmuPath)range, (eQtmuFilter)filter, hystDac, hyst_offset);
					}
				} // for filter
			} // for comparator

			// SPR 124967:  Set comparator values to 0.0, to prevent driver errors
			// when switching from high-voltage ranges back to low voltage
			// ranges.
			for (int otherInput=QTMU_SIGNAL1_A; otherInput<=QTMU_TRIGGER4; otherInput++)
			{
				if (otherInput == input) {
					continue;
				}
				if (isQtmuTriggerInput(otherInput)) {
					QtmuSetTrigHyst (slot, otherInput, hyst_max[0]);
					QtmuSetVtrig (slot, otherInput, 0.0);
				}
				else {
					QtmuSetVohHyst (slot, otherInput, hyst_max[0]);
					QtmuSetVolHyst (slot, otherInput, hyst_max[0]);
					QtmuSetVoh (slot, otherInput, 0.0);
					QtmuSetVol (slot, otherInput, 0.0);
				}
			}
			qtmu->WaitWithSlotWrite(1000 * 1, slot);

		} // for range

		g_pmu->disconnect_channel(slot, g_pmuChan2);
		g_pmu->open_local_ground_sense(slot);
		// Set PMU to 0V before switching relays
		g_pmu->force(slot, g_pmuChan2, 0.0,
				16.0, 200e-3, 200e-3, DcvPmu::ForceVoltage);
		g_pmu->close_relay_cal_bus(slot, g_pmuChan2);  // Connect OVI channel to backplane
		qtmu->WaitWithSlotWrite(1000 * 5, slot);
		g_pmu->gate_off(slot, g_pmuChan2);
		g_pmu->disconnect_channel(slot, g_pmuChan2);

		StiIDriver::WaitWithSlotWrite(1000 * 200, slot);

		// Disconnect the input from the calbus or DUT
		rval |= (QtmuDisconnectPath(slot, input) != STISTATUS_OK);
		PhxXAdapterUtils::controlXAdapterCalRelays(slot, false);
	} // for (int input...

	QtmuDisconnectCalbusFromBackplane(slot);	//  Disconnect QTMU from the backplane cal bus

	g_pmu->disconnect_channel(slot, g_pmuChan2);
	// Open the chicklet path
	p_Ilbtm->WritePort(CHICKLET_OFF);

	if (p_Ilbtm) {
		p_Ilbtm->WritePort(CHICKLET_OFF);
		delete(p_Ilbtm);
	}

	return overallResult;
} //QtmuCalibration(unsigned int slot) */


//
// this assumes that the OVI sequence is set up already
static void
LevelShmoo (int slot, int input, bool useSelfTest, int comparator, double min, double max, double increment, const char *seqName, int range, int rising)
{
   bool first = TRUE;
   bool old_status;

   tester->DLogTestMessage(0, "BEGIN LevelShmoo comp %d levels %g to %g by %g",
         comparator, min, max, increment);
   for (double level = min; level < max; level += .1)
   {
      if (isQtmuTriggerInput(input))
	  QtmuSetVtrig (slot, input, level);
      else
      {
	 QtmuSetVoh (slot, input, level);  // set high compare to midpoint
	 QtmuSetVol (slot, input, level);  // set high compare to midpoint
      }
      bool failed_measurement;
      if (useSelfTest)
    	  failed_measurement = !getTMUMeasured(slot, input, 50);
      else
      {
    	  if (!g_sysPhx)
    		  failed_measurement = !getCompStatus(slot, input, comparator, seqName);
    	  else
    		  failed_measurement = !getCompStatusPhx(slot, input, comparator, level, range, rising, totalCalResistance[input]);
      }

      if (first)
      {
         tester->DLogTestMessage(0, "%s %s test point:%lf result=%s", 
                 inputNames[input], comparatorNames[comparator], level, failed_measurement ? "FAIL":"PASS");
	 first = FALSE;
	 old_status = failed_measurement;
      }
      else
      {
	 if (failed_measurement != old_status)
            tester->DLogTestMessage(0, "%s %s test point:%lf %s->%s", 
                    inputNames[input], comparatorNames[comparator], level, old_status ? "FAIL":"PASS", 
		    failed_measurement ? "FAIL":"PASS");
	 old_status = failed_measurement;
      }
   }
   tester->DLogTestMessage(0, "END LevelShmoo");
}
