/*******************************************************************************************
*  
*  QFVI Calibration and Verification Program
*
********************************************************************************************/
// 20110614 - SPR 135775 Lew Mullen
//    Add WaitForPulseReady() in current test to prevent self-shutdown after GateOn()
// 20110527 - SPR 135176 Armen Khachatryan
//     Samples number inserted in comment
// 20110527 - SPR 135355 vkurkchi
//    Qfvi test_method to testscape conversion
// 20110520 - SPR 134812 Armen Khachatryan
//    Qfvi convert from DiagCriteria to tester->DLog
// 20081205 - SPR 123618 Lew Mullen
//    Leaves Qfvi K1 closed at all times.
//    Avoids ground loops (does not close SSBA K14 in parallel with Qfvi K1).
// 20081003 - SPR 122851 Lew Mullen
//    Changed calibration points on the 5A range from +-1A to +-700mA.
//    Changed verify range from +-1A to +-750mA.
//    Now uses the 500mA range instead of the 5A range during safety tests.
//    Reduced safety check current from 1A to 500mA.
//    Increased safety check tests from 2 to 6 (3 voltages, 3 currents).
////////////////////////////////////////////////////////////
#ifdef WIN32
	#include "StdAfx.h"
#endif

//QFVIx SmartMatrix support
#include "XDB/Phoenix/derived/registers/QFVI.h"
#include "XDB/Phoenix/derived/registers/PHX_FPVI.h"
#include "testerbus/resource/ResourceMemory.h"
#include "config/phx_qfvi/QFVI_MatrixDefines.h"
#include "config/phx_fpvi/FPVI_MatrixDefines.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "instrument_generic/generic/InstrumentBusSM.h"

#include "Qfvi/QfviIDriver.h"   //For QfviGetMVRangeValue(), etc
#include "InitTester.h"                 // For GetIDriverPointer()
#include "DcvPmu.h"
#include "DcvMeter.h"
#include "XDB/Phoenix/derived/registers/THCTL.h"
#include "PhxXAdapterUtils.h"
#include "XDB/Phoenix/derived/registers/SDU.h"
#include "XDB/Phoenix/derived/registers/PHX_FPVI.h"
#include "../testscape/Source/IDrivers/Sequencer.h"

#ifndef WIN32
#include "GnuPlot.h"          //For interactive plots
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdio.h>
#endif

#include "LbSupport.h"                  // For DcvLoadboardInterface
#include "UDSDiagSupport.h"

////////////////////////////////////////////////////////////
// Prevent regression of SPR 120936:
// snprintf avoids buffer overruns
//#define sprintf use_snprintf_instead_of_sprintf

#undef  EVt_CONNECTED_TO_TESTER
#define EVt_CONNECTED_TO_TESTER (!tester->IsEmulating())

#undef  RESET_PUSHED
#define RESET_PUSHED false

using namespace LTXC;
using namespace UTL;

extern bool g_sysPhx;

static UINT g_pmuChan1 = VI_CHAN1;
static UINT g_slot = 0;
////////////////////////////////////////////////////////////
// Samples can optionally be datalogged for analysis
// When datalogging samples, the pass/fail limits are stretched
// by multiplying the tolerances by g_DatalogSamplesLimit
// Both ends are very loose to avoids false fails.
// Another approach would be to delete the limits,
// but that isn't supported in diagCriteria
//
// The g_DatalogSamplesLimit global is set by TestTool;
// See method GetUserSelections()

double g_DatalogSamplesLimit = 10.0;

////////////////////////////////////////////////////////////
// Set this when debugging to interactively generate plots.
// Caveat: Plots are generated for each pin, use TestTool
// parameters to select the testID, slot and channel.
#ifndef WIN32
int g_GnuplotSamplesTestID = 0; // 0 == no plots
#endif
////////////////////////////////////////////////////////////
// Variance is datalogged as both plain (standard deviation)
// and standard deviation as a percent of the desired sigma.
//
// Both are primarily datalogged for statistics.
//
// The desired sigma is set by g_DatalogVarianceLimit
// which is applied to the verify limits, to compute
// the desired variance.
//
// Setting g_DatalogVarianceLimit = 6.0 sets variance limits
// to 6 times spec, which is very loose.
// A good set of samples will have a Cp value of 2.0 or higher,
// in which case the datalogged variance will be 16% or lower.
//
// Noisy channels are very likely to pass this test;
// they can have variance up to 600%
// 600% = (100 * g_DatalogVarianceLimit)
// and will still pass the variance test.
// 
// Oscillating channels may or may not be detected;
// depending on the magnitude of the oscillation.
//
// In examinator, the Cpk of the variance test should be the same
// as the Cp of the samples.
//
// The percent graph will have both + and - limits,
// even though it is impossible for sigma to be negative.
// Examinator uses the fake lower limit when computing Cpk,
// but the upper limit overrides its effect.
// This also centers the graph around zero.
// Zero variance = perfect hardware = impossible.
// Good hardware produces a gaussian distribution,
// i.e. a non-zero variance
// (Note the term "variance" is intentionally misused,
// the value datalogged is actually the standard deviation.
//
//  low              0               spec               high
// limit             | tgt             |                limit
//   |               |  |              |    limit is      |    
//   |<--impossible--|  |  |  |  |  |  | .. way loose ... |
//   |               |  |            
//                   |  |<-- 1 sigma should be <=16.6% of spec
//
// By definition, Cpk 2.0 means that sigma is less than 1/6
// of the spec. (the limits are +-6 sigmas from zero error)
// By default, the variance limit is the spec times the value below,
// which is "way loose" (see above).
// View the results as graphs, e.g. in Examinator, for analysis.
// The limit can also be adjusted in testTool (e.g. set to 0.166667).
double  g_DatalogVarianceLimit = 6.0;

////////////////////////////////////////////////////////////
// For characterization:
////////////////////////////////////////////////////////////
// g_UseDVMforImeasOffset
//   Enable or disable this in TestTool to study measurement
//   noise (you must also enable datalogVariance).
//   Specifically, it is intended to characterize and compare
//   measurement differences between external DVM v.s. open relay,
//   expecially on the 5ua range.
//   true = use DVM and shunt, false = open relays

bool g_UseDVMforImeasOffset = true;

////////////////////////////////////////////////////////////
// For characterization:
////////////////////////////////////////////////////////////
// g_CharacterizeIMeas
// g_CharacterizeVMeas
//   Set TRUE in testTool to enable I or V characterization
//   (I = current, V = voltage)
//   This allows us to take lots of Qfvi measurement samples,
//   to detect noise.
//
//   When enabled:
//     1) Uses 1025 verify points, instead of the default 10.
//     2) Skips the DVM measurement, for speed.  This is
//        because the DVM take only a few samples per second.
//        The code assumes the DVM measurement would have been
//        perfect, i.e. the Force side is perfectly calibrated.
//        (the DVM filters out noise, so is not interesting anyway).
//   Note: this feature is only implemented in Verify.

bool g_CharacterizeIMeas = false;
bool g_CharacterizeVMeas = false;

////////////////////////////////////////////////////////////
// For characterization:
////////////////////////////////////////////////////////////
// g_UserSelected_Range
//   Allows quick running of 1 range, for debug

int g_UserSelected_Range = -1; // -1 == all ranges

#define RELAY_CLOSE_TIME                    4 /* mS */
#define RELAY_OPEN_TIME                     2 /* mS */
#define RAIL_SETTLING_TIME                 50 /* mS */
#define OUTPUT_SETTLING_TIME               50 /* mS */

#define QFVI_AMP_METER_COMP_ON TRUE
#define QFVI_AMP_METER_COMP_OFF FALSE

#define QFVI_VMEAS_SAMPLE_COUNT    100 // All voltage ranges
#define QFVI_IMEAS_SAMPLE_COUNT    100 // All current ranges
#define QFVI_RAIL_SAMPLE_COUNT    1000 // SPR 125093 Noise problem
#define DMM_VMEAS_SAMPLE_COUNT       1
#define DMM_IMEAS_SAMPLE_COUNT       1

#define RAIL_CAL_VOLTAGE_TOLERANCE_BALANCED    3.0 // Volts
#define RAIL_VRF_VOLTAGE_TOLERANCE_BALANCED    1.5 // Volts - SPR 125093
#define RAIL_VRF_VOLTAGE_TOLERANCE_STACKED     3.2 // Volts - SPR 125093
#define RAIL_CAL_GAIN_TOLERANCE       0.25    // 0.75 to 1.25
#define RAIL_CAL_OFFSET_TOLERANCE     RAIL_CAL_VOLTAGE_TOLERANCE_BALANCED

#define QFVI_RAIL_NOMINAL_HIGH        36.0
#define QFVI_RAIL_NOMINAL_LOW         11.0
#define QFVI_RAIL_HW_MAX              37.1
// HW_MIN is the nominal Value for DAC code 4095 = 45.9 - 37.7*(4095/4096)
#define QFVI_RAIL_HW_MIN               8.218408

//SPR127081
#define	QFVI_FULL_RANGE_CHK_ID			5000000
#define QFVI_AUTO_INCREMENT_ID			-1000

// From RailTest.cxx:
int RAIL_TIME = 30;
int rail_setup = 100;
// SPR 125093 ... long settling time for RailVoltage()
int rails_stable = 250;

// Comments for each enum value are in setLogger::TargetAndBounds()
typedef enum {
	SELF_TEST,
	SYSTEM_DMM_TEST,
	MEAS_ERROR_TEST,
	FORCE_CALFACTOR_TEST,
	MEAS_CALFACTOR_TEST,
  FORCE_GAIN_TEST,
  MEAS_GAIN_TEST,
  RAIL_BALANCED_TEST,
  RAIL_STACKED_TEST,
  RAIL_GAIN_TEST,
  RAIL_OFFSET_TEST,
  RAIL_CALFACTOR_TEST,
	QFVI_CALVER_TEST_TYPE_LAST
} QFVI_CALVER_TEST_TYPE;

typedef enum {
	QFVI_CALVER_SSBA_SHUNT_NONE =      0,
	QFVI_CALVER_SSBA_SHUNT_20K  =  20000,	
	QFVI_CALVER_SSBA_SHUNT_200K = 200000,	
	QFVI_CALVER_SSBA_SHUNT_LAST	
} QFVI_CALVER_SSBA_SHUNT_TYPE;

// #define BREAK_AT_SAMPLE 352
// #define OVERRIDE_CAL_FAIL 1

#define DEFAULT_NUMBER_OF_VERIFY_POINTS       6
#define DEFAULT_NUMBER_OF_VERIFY_POINTS_60V  10
#define DEFAULT_NUMBER_OF_VERIFY_POINTS_5A   10
#define CHAR_NUMBER_OF_VERIFY_POINTS     1025 // Odd to includes both ends and zero
double defaultVerifyPoints[]    = { -1.0, -0.5, -0.1, 0.1, 0.5, 1.0 };
double defaultVerifyPoints60V[] = { -1.0, -0.8, -0.4, -0.2, -0.1, 0.1, 0.2, 0.4, 0.8, 1.0 };
double defaultVerifyPoints5A[]  = { -1.0, -0.8, -0.4, -0.2, -0.1, 0.1, 0.2, 0.4, 0.8, 1.0 };
ULONG  numVerifyPointsIMeas = DEFAULT_NUMBER_OF_VERIFY_POINTS;
ULONG numVerifyPointsIMeas5A  = DEFAULT_NUMBER_OF_VERIFY_POINTS_5A;
ULONG  numVerifyPointsVMeas = DEFAULT_NUMBER_OF_VERIFY_POINTS;
ULONG numVerifyPointsVMeas60V = DEFAULT_NUMBER_OF_VERIFY_POINTS_60V;

double verifyPointsIMeas[1025];
double verifyPointsIMeas5A[1025];
double verifyPointsVMeas[1025];
double verifyPointsVMeas60V[1025];

double pulsedVerifyValueFactors[] = { -0.4, 0.4, -0.6, 0.6, -0.8, 0.8, -1.0, 1.0 };
double transientDetectVerifyFactors[] = { 0.0, 0.1, 0.2, 0.4, 0.8, 1.0 };
double transientDetectVerifyFactorsCurrent[] = { 0.8, 0.0, 0.5, 1.0 }; // first cal point is for calibration, 2,3,4 - for verify
double transientDetectVerifyFactors_5A[] = {0.14, 0.07, 0.14 }; // first cal point is for calibration, 2,3,4 - for verify
double railVerifyFactors[] = { 0.2, 0.4, 0.6, 0.8, 1.0 };
double railVerifyFactorsPos[] = { 1.0, 0.8, 0.6, 0.4, 0.2 };
double railVerifyFactorsNeg[] = { -1.0, -0.8, -0.6, -0.4, -0.2 };

#define NUMBER_OF_PULSED_VERIFY_VALUE_FACTORS    (sizeof(pulsedVerifyValueFactors)/sizeof(pulsedVerifyValueFactors[0]))
#define NUMBER_OF_TRANSIENT_DETECT_VERIFY_FACTORS    (sizeof(transientDetectVerifyFactors)/sizeof(transientDetectVerifyFactors[0]))
#define NUMBER_OF_TRANSIENT_DETECT_VERIFY_FACTORS_CURRENT    (sizeof(transientDetectVerifyFactorsCurrent)/sizeof(transientDetectVerifyFactorsCurrent[0]))
#define NUMBER_OF_TRANSIENT_DETECT_VERIFY_FACTORS_5A (sizeof(transientDetectVerifyFactors_5A)/sizeof(transientDetectVerifyFactors_5A[0]))
#define NUMBER_OF_RAIL_VERIFY_VOLTAGES           (sizeof(railVerifyFactors)/sizeof(railVerifyFactors[0]))
#define NUMBER_OF_RAIL_VERIFY_POS_VOLTAGES       (sizeof(railVerifyFactorsPos)/sizeof(railVerifyFactorsPos[0]))
#define NUMBER_OF_RAIL_VERIFY_NEG_VOLTAGES       (sizeof(railVerifyFactorsNeg)/sizeof(railVerifyFactorsNeg[0]))

////////////////////////////////////////
// Global variables


UINT sbaSlot;
bool TraceEnvisionEntryPoints = false;
QFVI_CALVER_SSBA_SHUNT_TYPE g_ssbaShuntConnection = QFVI_CALVER_SSBA_SHUNT_NONE;
bool g_factoryMode;
bool g_doingCalibration;  // cal and vrf are mutually exclusive
bool g_doingVerify;

// These arrays store the offset value for each range,
// between the offset test and the gain test.
// Note - array element [0][*] is not used
double g_forceOffset[9][QFVI_RANGE_AUTO];
double g_measureOffset[9][QFVI_RANGE_AUTO];

// Datalog options:
bool g_DatalogVariance               = false;
bool g_DatalogDmmCurrentSamples      = false;
bool g_DatalogDmmVoltageSamples      = false;
bool g_DatalogQfviCurrentSamples     = false;
bool g_DatalogQfviVoltageSamples     = false;

// Skip tests (for debugging)
bool g_Enable_CurrentForceAndMeasureOffset  = false;
bool g_Enable_CurrentForceAndMeasure 		= false;
bool g_Enable_VoltageForceAndMeasureOffset  = false;
bool g_Enable_VoltageForceAndMeasure 		= false;
bool g_Enable_PulsedHighCurrent 			= false;
bool g_Enable_RailVoltage 					= false;
bool g_Enable_TransientDetectVoltage 		= false;
bool g_Enable_TransientDetectOverShoot 		= false;
//bool g_Enable_TransientDetectAC 			= false;
//bool g_Enable_TransientDetectVoltageOverrange = false;
//bool g_Enable_TransientDetectCurrentOverrange = false;
bool g_Enable_TransientDetectCurrent 		= false;
bool g_Enable_Current2P5_ForceAndMeasure 	= false;
bool g_Enable_AllTests                     = true;

// First and Last channel tested (after user overrides, if any)
int g_firstChannelTested = 1;
int g_lastChannelTested  = 4;

const char *rangeNames[] = {
/* QFVI_RANGE_60V       */"60V range",
/* QFVI_RANGE_25V       */"25V range",
/* QFVI_RANGE_10V       */"10V range",
/* QFVI_RANGE_5V        */"5V range",
/* QFVI_RANGE_2P5V      */"2.5V range",
/* QFVI_RANGE_1V        */"1V range",
/* QFVI_RANGE_5A        */"5A range",
/* QFVI_RANGE_500MA     */"500mA range",
/* QFVI_RANGE_50MA      */"50mA range",
/* QFVI_RANGE_5MA       */"5mA range",
/* QFVI_RANGE_500UA     */"500uA range",
/* QFVI_RANGE_50UA      */"50uA range",
/* QFVI_RANGE_5UA       */"5uA range",
/* QFVI_RANGE_AUTO      */"auto range",
/* QFVI_RANGE_NO_CHANGE */"nochange" };

// Tolerance as a fraction of the value:

double value_ErrorSpec[] = {
/* QFVI_RANGE_60V       */0.001,
/* QFVI_RANGE_25V       */0.001,
/* QFVI_RANGE_10V       */0.001,
/* QFVI_RANGE_5V        */0.001,
/* QFVI_RANGE_2P5V      */0.001,
/* QFVI_RANGE_1V        */0.001,
/* QFVI_RANGE_5A        */0.0015,
/* QFVI_RANGE_500MA     */0.0015,
/* QFVI_RANGE_50MA      */0.001,
/* QFVI_RANGE_5MA       */0.001,
/* QFVI_RANGE_500UA     */0.003,
/* QFVI_RANGE_50UA      */0.003,
/* QFVI_RANGE_5UA       */0.003,
/* QFVI_RANGE_AUTO      */0.000,
/* QFVI_RANGE_NO_CHANGE */0.000 };

STI_UNITS datalogUnit[] = {
/* QFVI_RANGE_60V       */U_V,
/* QFVI_RANGE_25V       */U_V,
/* QFVI_RANGE_10V       */U_V,
/* QFVI_RANGE_5V        */U_V,
/* QFVI_RANGE_2P5V      */U_V,
/* QFVI_RANGE_1V        */U_V,
/* QFVI_RANGE_5A        */U_A,
/* QFVI_RANGE_500MA     */U_A,
/* QFVI_RANGE_50MA      */U_A,
/* QFVI_RANGE_5MA       */U_A,
/* QFVI_RANGE_500UA     */U_A,
/* QFVI_RANGE_50UA      */U_A,
/* QFVI_RANGE_5UA       */U_A,
/* QFVI_RANGE_AUTO      */U_NULL,
/* QFVI_RANGE_NO_CHANGE */U_NULL };

const char *g_statusDescriptor[] = { "STATUS_OK", "STATUS_WARNING",
		"STATUS_ERROR" };

// The TEST_NUM enum is used to calculate testIDs
// for datalogging.
//
typedef enum {
  QFVI_CALVER_TESTNUM_CALPOINT_DMM,
  QFVI_CALVER_TESTNUM_CALPOINT_MEAS,
  QFVI_CALVER_TESTNUM_CALPOINT_ERR,

  QFVI_CALVER_TESTNUM_FORCE_GAIN,
  QFVI_CALVER_TESTNUM_FORCE_OFFSET,
  QFVI_CALVER_TESTNUM_FORCE_CALFACTOR,

  QFVI_CALVER_TESTNUM_MEAS_GAIN,
  QFVI_CALVER_TESTNUM_MEAS_OFFSET,
  QFVI_CALVER_TESTNUM_MEAS_CALFACTOR,

  QFVI_CALVER_TESTNUM_LAST
} TESTNUM_SELECT;

// The TEST_NUM enum is used to calculate testIDs
// for datalogging sample-related output.
//
typedef enum {
	DLOG_MEAN = 0, DLOG_ALL_SAMPLES = 1, DLOG_VARIANCE = 2
} SAMPLE_SELECT;

////////////////////////////////////////
// Global Function declarations
// (Includes some former members of qfvi_cal_tests class)

typedef enum {
	HiResolution = 1, // For all cal/verify meaurements
	LoResolution = 2
// Used only to change the meter range quickly
} HiLoResolution;

typedef enum
{
	CURRENT_OFFSET_MEASURE,
	CURRENT_MEASURE,
	CURRENT_TRANSIENT_MEASURE,
} CurrentMeasTest;

typedef enum
{
	VOLTAGE_OFFSET_MEASURE,
	VOLTAGE_MEASURE,
	VOLTAGE_TRANSIENT_MEASURE,
} VoltageMeasTest;
// SPR 123069
// ComputeDmmIRange() packages the DVM current range calculation
// and offers Low resolution which is used for fast range changing.
void ComputeDmmIRange(double QfviRange, HiLoResolution HiLo, double *dvmRange,
		double *dvmResolution, CurrentMeasTest measTest);

// ComputeDmmVRange() packages the DVM voltage range calculation
void
ComputeDmmVRange(double QfviRange, double *dvmRange, double *dvmResolution, VoltageMeasTest measTest);

// SPR 123069
// SetDmmCurrentRange() is used to avoid changing DVM ranges
// (hot switching) while the Qfvi is forcing non-zero current.
void SetDmmCurrentRange(double qfviRange,CurrentMeasTest measTest);

bool        HasUserRequestedReset();
bool        GetOpVarBool(const char* opVarName, bool defaultVal);
int         GetOpVarInt(const char* opVarName, int defaultVal);

void        ConnectDvmAmmeter(QFVI_CALVER_SSBA_SHUNT_TYPE which_shunt);

double DmmMeasCurrent(double simulatedValue, QFVI_CALVER_SSBA_SHUNT_TYPE shunt);
void configAmmeter(double dmmIRange, QFVI_CALVER_SSBA_SHUNT_TYPE shunt, CurrentMeasTest measTest);

double DmmMeasVoltage(double simulatedValue);
void configVoltmeter(double dmmRange, VoltageMeasTest measTest);

// CheckStatus checks the return value from driver functions, and logs fails-only.
// No failures should ever occur, so this will not interfere with test ID's.
static bool CheckStatus(UINT slot, int channel, const char *statusString,
		STISTATUS functionStatus);

// Here are the file-global 'parameters' to the TestMethod.  The TestMethod
// programmer should use these.
static bool    m_doingCalibration = false;
static bool    UseTestTool = false;
static int     UserSelected_FirstChannelTested = 1;
static int     UserSelected_LastChannelTested = 4;
static int UserSelected_LastChannelTestedQFVIx = 8;
static int     UserSelected_Range = -1;
static bool    UserSelected_Enable_AllTests = false;
static bool    UserSelected_Enable_CurrentForceAndMeasureOffset = false;
static bool    UserSelected_Enable_CurrentForceAndMeasure = false;
static bool    UserSelected_Enable_VoltageForceAndMeasureOffset = false;
static bool    UserSelected_Enable_VoltageForceAndMeasure = false;
static bool UserSelected_Enable_Current2P5_ForceAndMeasure = false;
static bool    UserSelected_Enable_PulsedHighCurrent = false;
static bool    UserSelected_Enable_RailVoltage = false;
static bool    UserSelected_UseDVMforCurrentOffset = false;
static bool UserSelected_Enable_TransientDetectVoltage = false;
static bool UserSelected_Enable_TransientDetectCurrent = false;
static bool UserSelected_Enable_TransientDetectOverShoot 	 = false;
//static bool UserSelected_Enable_TransientDetectAC 	 = false;
//static bool UserSelected_Enable_TransientDetectVoltageOverrange = false;
//static bool UserSelected_Enable_TransientDetectCurrentOverrange = false;
static bool    DatalogVariance = true;
static double  DatalogVarianceLimit = 6.0;
static double  DatalogSamplesLimit = 10.0;
static int     GnuPlotTestID = 0;
static bool    DatalogDmmCurrentSamples = false;
static bool    DatalogDmmVoltageSamples = false;
static bool    DatalogQfviCurrentSamples = false;
static bool    DatalogQfviVoltageSamples = false;
static bool    EnableIMeasCharacterization = false;
static bool    EnableVMeasCharacterization = false;
// FPVI and FPVIx use the same diags code. But different while data sequencer(DSQ) is recording.
// For FPVI, write the segBus register directly when DSQ is recording.
static bool    IsFPVI = false;

// A hardware-synchronized delay utility.
// Args:
//   dly - requested delay, in microseconds
void hdwDelay(unsigned dly)
{
	using namespace LTXC;
	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
	Core::HwStatus::TagPtr tag = reg.getTag(dly);
	reg.waitForTag(tag);
}

void loadQfviCalTestsParameters(void) 
{
	if (tester->GParmExists("m_doingCalibration")) {
		m_doingCalibration = tester->GetGParmBool("m_doingCalibration");
	}
	if (tester->GParmExists("UseTestTool")) {
		UseTestTool = tester->GetGParmBool("UseTestTool");
	}
	if (tester->GParmExists("UserSelected_FirstChannelTested")) {
		UserSelected_FirstChannelTested = tester->GetGParmInt(
				"UserSelected_FirstChannelTested");
	}
	if (!g_sysPhx)
	{
		if (tester->GParmExists("UserSelected_LastChannelTested")) {
			UserSelected_LastChannelTested = tester->GetGParmInt(
					"UserSelected_LastChannelTested");
		}
	}
	else
	{
		if (tester->GParmExists("UserSelected_LastChannelTestedQFVIx")) {
			UserSelected_LastChannelTested = tester->GetGParmInt(
					"UserSelected_LastChannelTestedQFVIx");
		}
		else
			UserSelected_LastChannelTested = UserSelected_LastChannelTestedQFVIx;
	}
	if (tester->GParmExists("UserSelected_Range")) {
		UserSelected_Range = tester->GetGParmInt("UserSelected_Range");
	}
	if (tester->GParmExists("UserSelected_Enable_AllTests")) {
		UserSelected_Enable_AllTests = tester->GetGParmBool(
				"UserSelected_Enable_AllTests");
	}
	if (tester->GParmExists("UserSelected_Enable_CurrentForceAndMeasureOffset")) {
		UserSelected_Enable_CurrentForceAndMeasureOffset
				= tester->GetGParmBool(
						"UserSelected_Enable_CurrentForceAndMeasureOffset");
	}
	if (tester->GParmExists("UserSelected_Enable_CurrentForceAndMeasure")) {
		UserSelected_Enable_CurrentForceAndMeasure = tester->GetGParmBool(
				"UserSelected_Enable_CurrentForceAndMeasure");
	}
	if (tester->GParmExists("UserSelected_Enable_VoltageForceAndMeasureOffset")) {
		UserSelected_Enable_VoltageForceAndMeasureOffset
				= tester->GetGParmBool(
						"UserSelected_Enable_VoltageForceAndMeasureOffset");
	}
	if (tester->GParmExists("UserSelected_Enable_VoltageForceAndMeasure")) {
		UserSelected_Enable_VoltageForceAndMeasure = tester->GetGParmBool(
				"UserSelected_Enable_VoltageForceAndMeasure");
	}
	if (g_sysPhx && tester->GParmExists("UserSelected_Enable_Current2P5_ForceAndMeasure")) {
		UserSelected_Enable_Current2P5_ForceAndMeasure = tester->GetGParmBool(
				"UserSelected_Enable_Current2P5_ForceAndMeasure");
	}
	if (tester->GParmExists("UserSelected_Enable_PulsedHighCurrent")) {
		UserSelected_Enable_PulsedHighCurrent = tester->GetGParmBool(
				"UserSelected_Enable_PulsedHighCurrent");
	}
	if (tester->GParmExists("UserSelected_Enable_RailVoltage")) {
		UserSelected_Enable_RailVoltage = tester->GetGParmBool(
				"UserSelected_Enable_RailVoltage");
	}
	if (tester->GParmExists("UserSelected_UseDVMforCurrentOffset")) {
		UserSelected_UseDVMforCurrentOffset = tester->GetGParmBool(
				"UserSelected_UseDVMforCurrentOffset");
	}
	if (tester->GParmExists("UserSelected_Enable_TransientDetectVoltage")) {
		UserSelected_Enable_TransientDetectVoltage = tester->GetGParmBool(
				"UserSelected_Enable_TransientDetectVoltage");
	}
	if (tester->GParmExists("UserSelected_Enable_TransientDetectCurrent")) {
		UserSelected_Enable_TransientDetectCurrent = tester->GetGParmBool(
				"UserSelected_Enable_TransientDetectCurrent");
	}
	if (tester->GParmExists("UserSelected_Enable_TransientDetectOverShoot")) {
		UserSelected_Enable_TransientDetectOverShoot = tester->GetGParmBool(
				"UserSelected_Enable_TransientDetectOverShoot");
	}
//	if (tester->GParmExists("UserSelected_Enable_TransientDetectAC")) {
//		UserSelected_Enable_TransientDetectAC = tester->GetGParmBool(
//				"UserSelected_Enable_TransientDetectAC");
//	}
//	if (tester->GParmExists("UserSelected_Enable_TransientDetectVoltageOverrange")) {
//		UserSelected_Enable_TransientDetectVoltageOverrange = tester->GetGParmBool(
//				"UserSelected_Enable_TransientDetectVoltageOverrange");
//	}
//	if (tester->GParmExists("UserSelected_Enable_TransientDetectCurrentOverrange")) {
//		UserSelected_Enable_TransientDetectCurrentOverrange = tester->GetGParmBool(
//				"UserSelected_Enable_TransientDetectCurrentOverrange");
//	}
	if (tester->GParmExists("DatalogVariance")) {
		DatalogVariance = tester->GetGParmBool("DatalogVariance");
	}
	if (tester->GParmExists("DatalogVarianceLimit")) {
		DatalogVarianceLimit = tester->GetGParmFloat("DatalogVarianceLimit");
	}
	if (tester->GParmExists("DatalogSamplesLimit")) {
		DatalogSamplesLimit = tester->GetGParmFloat("DatalogSamplesLimit");
	}
	if (tester->GParmExists("GnuPlotTestID")) {
		GnuPlotTestID = tester->GetGParmInt("GnuPlotTestID");
	}
	if (tester->GParmExists("DatalogDmmCurrentSamples")) {
		DatalogDmmCurrentSamples = tester->GetGParmBool(
				"DatalogDmmCurrentSamples");
	}
	if (tester->GParmExists("DatalogDmmVoltageSamples")) {
		DatalogDmmVoltageSamples = tester->GetGParmBool(
				"DatalogDmmVoltageSamples");
	}
	if (tester->GParmExists("DatalogQfviCurrentSamples")) {
		DatalogQfviCurrentSamples = tester->GetGParmBool(
				"DatalogQfviCurrentSamples");
	}
	if (tester->GParmExists("DatalogQfviVoltageSamples")) {
		DatalogQfviVoltageSamples = tester->GetGParmBool(
				"DatalogQfviVoltageSamples");
	}
	if (tester->GParmExists("EnableIMeasCharacterization")) {
		EnableIMeasCharacterization = tester->GetGParmBool(
				"EnableIMeasCharacterization");
	}
	if (tester->GParmExists("EnableVMeasCharacterization")) {
		EnableVMeasCharacterization = tester->GetGParmBool(
				"EnableVMeasCharacterization");
	}
	if (tester->GParmExists("IsFPVI")) {
		IsFPVI = tester->GetGParmBool("IsFPVI");
	}
}

// Utility functions moved from qfvi_cal_tests.hxx header file
bool GetUserSelections				  		(UINT slot);
bool PreTestTesterConfigurationChecks 		(UINT slot);
bool PreTestConfigurationChecks		  		(UINT slot);
bool PreTestSafetyChecks			  		(UINT slot);
bool CurrentForceAndMeasureOffset	  		(UINT slot);
bool CurrentMeasureOffset			  		(UINT slot);
bool CurrentForceAndMeasure			  		(UINT slot);
bool VoltageForceAndMeasureOffset	  		(UINT slot);
bool VoltageForceAndMeasure			  		(UINT slot);
bool PulsedHighCurrentForceAndSelfMeasure	(UINT slot, int channel);
bool RailVoltage			 		  		(UINT slot);
bool TransientDetectVoltage	 		 	 	(UINT slot);
bool TransientDetectCurrent	 		  		(UINT slot);
bool TransientDetectOverShoot		 	 	(UINT slot);
bool CalibratePulseGenerator                (UINT slot);
bool VerifyForceRelaysResistance			(UINT slot);
bool VerifyResistance						(UINT slot);
bool VerifyTransientDetectAC				(UINT slot);
bool VerifyTransientDetectVoltageOverrange 	(UINT slot);
bool VerifyTransientDetectCurrentOverrange 	(UINT slot);
bool Current2P5_ForceAndMeasure				(UINT slot);

////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////
// setLogger
//   Maintains the datalogger test ID and Upper/Lower bounds
//
//   Specifically designed to allow SampleType()
//   to be changed without passing-in all the other parameters.
//
class setLogger {
	QFVI_CALVER_TEST_TYPE m_testType;

	// for bounds
	QFVI_RANGES           m_forceRange;
	QFVI_RANGES           m_measRange;
	double                m_expectedVal;

	// for testID
	int                   m_testIdRange; // Starting point
	int                   m_calpointIdx;
	TESTNUM_SELECT        m_testNumSelect;

	// for variancePercent;
	double                m_hundredPercentVal;

	int                   m_testID;      // ID for this measurement
	double                m_lowerLimit;
	double                m_upperLimit;
	STI_UNITS             m_unit;
public:
	void TargetAndBounds(QFVI_CALVER_TEST_TYPE testType,
			QFVI_RANGES forceRange, QFVI_RANGES measRange,
			double expectedValue, SAMPLE_SELECT sampleType = DLOG_MEAN);

	// Overloaded version to accept the default (forceRange == measRange)

	// Compute and set the datalog target and limits
	void TargetAndBounds(QFVI_CALVER_TEST_TYPE testType, QFVI_RANGES range,
			double expectedValue, SAMPLE_SELECT sampleType = DLOG_MEAN);

	// Compute and set the TestID
	void TestID(int testIdRange, int calpointIdx, TESTNUM_SELECT testNumSelect,
		SAMPLE_SELECT              sampleType = DLOG_MEAN);

	// Retrieve the TestID offset and limits for the current measurement.
	// Note this is not the actual testID,
	// this is the offset added to the registry value.
	void getTestID_Limits_Unit(int &testID, double& loLimit, double&hiLimit,
			STI_UNITS& unit);

	int getTestID() {
		return m_testID;
	}
	// Recompute and re-set the TestID, datalog target and limits
	void SampleType(SAMPLE_SELECT sampleType);

}; // end class setLogger

// We only need one of these:
setLogger SetLogger;

#ifndef WIN32
GnuPlot   gnuPlot;
#endif

////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////
// 
// class MeasurementSamples - Definition
//   Collects, stores, and datalogs measurements for one channel
//   Parent class to QfviMeasSamples and DmmCurrentSamples
//
//   Options are controlled int the constructors.
//
// Methods:
//    MeasurementSamples // (i.e. the constructor)
//      * optionally enables datalog of all samples
//      * optionally enables datalog of variance (for examinator)
//      * sets the value to be used as the simulated measurement
//      * sets the number of samples to be collected
//
//    CollectSamples(double interval) ... pure virtual
//      * Make N measurements at the requested
//        sampling interval, and store them
//
//    Datalog();
//      * if enabled in the constructor
//          Datalogs all samples
//      * Datalogs the average of all samples (normal)
//      * if enabled in the constructor
//          Datalogs 2 extra values for examinator:
//          mean + sigma, mean - sigma
//          where sigma is the standard deviation.
//
class MeasurementSamples {
private:
  double           m_average;
  double           m_sigma;

  // Datalog options:
  bool             m_datalogVariance;
  bool             m_datalogSamples;

protected:
  UINT             m_slot;
  int              m_channel;

  UINT             m_numSamples;
  double           m_interval;
  double          *m_samples;
  bool             m_haveSamples;

  double           m_simValue;
  bool             m_averageValid;
  bool             m_sigmaValid;

private:

  void    ComputeSigma();
  bool    DatalogSamples(const char *logString);
  bool    DatalogVariance(const char *logString);

public:

  // Constructor
	MeasurementSamples(UINT slot, int channel, double simvalue,
			int num_samples, double interval, bool datalog_all_samples,
			bool datalog_variance);

  // Destructor
  virtual ~MeasurementSamples();

  // Methods: (descriptions above)
  bool Datalog(const char *logString);

  // Get the average (to store as gain and offset cal factors)
  double  ComputeAverage();

  // Methods to be implemented in the child classes:
  virtual void CollectSamples() = 0;

}; // end class MeasurementSamples


////////////////////////////////////////////////////////////
// class MeasurementSamples - Common Implementation
////////////////////////////////////////////////////////////

// Constructor
MeasurementSamples::MeasurementSamples(UINT slot, int channel, double simvalue,
		int num_samples, double interval, bool datalog_all_samples,
		bool datalog_variance) :
	m_average(0.0), m_sigma(0.0), m_datalogVariance(datalog_variance),
			m_datalogSamples(datalog_all_samples), m_slot(slot), m_channel(
					channel), m_numSamples(num_samples), m_interval(interval),
			m_haveSamples(false), m_simValue(simvalue), m_averageValid(false),
			m_sigmaValid(false) {
  m_samples = new double[m_numSamples];
}
;

// Destructor
MeasurementSamples::~MeasurementSamples() {
	if (m_samples)
		delete[] m_samples;
  m_samples = NULL;
}

bool MeasurementSamples::DatalogSamples(const char *logString) {
	if (!m_haveSamples || m_numSamples < 1) {
    return false;
  }

  if (m_numSamples == 1)
    return true; // Redundant to datalog "the sample", it is also the average

  int        testID;
	double loLimit, hiLimit;
  STI_UNITS  unit;

  char sampleString[512];

	// Apply an offset to the testID and loosen the limits

	SetLogger.SampleType(DLOG_ALL_SAMPLES);

	bool test_passed = true;
	SetLogger.getTestID_Limits_Unit(testID, loLimit, hiLimit, unit);

	for (UINT x = 0; x < m_numSamples; x++) {
		snprintf(sampleString, sizeof(sampleString), "%s, sample %d of %d",
				logString, x + 1, m_numSamples);
		
		test_passed &= tester->DLog(testID, sampleString, m_samples[x],
				loLimit, hiLimit, unit, "", m_slot, m_channel);
	}

	return test_passed;

} // end MeasurementSamples::DatalogSamples()

// Updates class member "m_average"
double MeasurementSamples::ComputeAverage() {
  m_averageValid = false;
  m_sigmaValid = false;
  if (!m_haveSamples)
    return 0.0;

  m_average = 0.0;
	for (UINT x = 0; x < m_numSamples; x++) {
    m_average += m_samples[x];
  }
	m_average /= m_numSamples;
  m_averageValid = true;
  return m_average;
}

bool MeasurementSamples::Datalog(const char *logString) {
	if (!m_haveSamples || m_numSamples < 1) {
    tester->DLogFailMessage(m_slot, m_channel, -1,
		"Error, No measurements collected", logString);
    return false;
  }

  int        testID;
	double loLimit, hiLimit;
  STI_UNITS  unit;
 
  if (!m_averageValid)
    ComputeAverage();

  SetLogger.SampleType(DLOG_MEAN);
  SetLogger.getTestID_Limits_Unit(testID, loLimit, hiLimit, unit);

	bool testPassed = tester->DLog(testID, logString, m_average, loLimit,
			hiLimit, unit, "", m_slot, m_channel);

  bool variancePassed = true;
	if (m_datalogVariance) {
    variancePassed = DatalogVariance(logString);
    testPassed &= variancePassed;
  }

  if (m_datalogSamples || !variancePassed)
    testPassed &= DatalogSamples(logString);

  return testPassed;

} // end MeasurementSamples::Datalog()


// Updates class member "m_sigma"
// Sigma == Standard Deviation
void MeasurementSamples::ComputeSigma() {
  if (!m_averageValid)
    ComputeAverage();

  m_sigma = 0.0;
  if (!m_haveSamples)
    return;
	if (m_numSamples > 1) {
    double sumSquareDeviation = 0.0;
		for (UINT x = 0; x < m_numSamples; x++) {
      double deviation = m_samples[x] - m_average;
      sumSquareDeviation += (deviation * deviation);
    }
		sumSquareDeviation /= (m_numSamples - 1);
    m_sigma = sqrt(sumSquareDeviation);
  }

  m_sigmaValid = true;

} // end MeasurementSamples::ComputeSigma()

bool MeasurementSamples::DatalogVariance(const char *logString) {
	bool testPassed = true;
	int testID;
	double loLimit, hiLimit;
	STI_UNITS unit;

	if (!m_haveSamples || m_numSamples < 1) {
		return false;
	}
	if (!m_averageValid)
		ComputeAverage();
	if (!m_sigmaValid)
		ComputeSigma();

	if (m_numSamples == 1)
		return true; // No need to datalog sigma(=zero) for one sample

#ifndef WIN32
	SetLogger.getTestID_Limits_Unit(testID, loLimit, hiLimit, unit);
	if (testID == g_GnuplotSamplesTestID) {
		char dataFileName[100];
		char dataTitle[100];
		char sampleString[100];
		snprintf(sampleString, sizeof(sampleString),
				"Samples @%guS, total=%gmS", m_interval * 1000000.0, m_interval
						* m_numSamples * 1000.0);
		snprintf(dataTitle, sizeof(dataTitle), "Qfvi_TestID_%d_slot%03d_Ch%d",
				testID, m_slot, m_channel);
		snprintf(dataFileName, sizeof(dataFileName), "/tmp/%s", dataTitle);
		gnuPlot.SaveData(dataFileName, m_samples, m_numSamples);
		double plotTarget = (hiLimit + loLimit) / 2.0;
		double plotRange  = (hiLimit - loLimit) / 4.0;
		double loPlot = plotTarget - plotRange;
		double hiPlot = plotTarget + plotRange;
		gnuPlot.PlotData(
		/* bool        enablePlot   */true,
		/* const char* dataFileName */dataFileName,
		/* const char* graphTitle   */logString,
		/* const char* xLabel       */sampleString,
		/* double      xMin         */1.0,
		/* double      xMax         */(double) m_numSamples,
		/* bool        xlogscale    */false,
		/* const char* yLabel       */"Value",
		/* double      yMin         */loPlot,
		/* double      yMax         */hiPlot,
		/* bool        ylogscale    */false,
		/* const char* dataTitle    */dataTitle,
		/* bool        withlines    */true,
		/* bool        withpoints   */false,
		/* int         xticNum      */0,
		/* double      xticMin      */0.0,
		/* double      xticMax      */0.0);
	}
#endif

	// Datalog the variance (standard deviation) in volts

	// Apply an offset to the testID and loosen the limits
	SetLogger.SampleType(DLOG_VARIANCE);
	char sigmaString[256 + 32];
	snprintf(sigmaString, sizeof(sigmaString), "%s variance in %s", logString,
			(unit == U_A) ? "Amps" : "Volts");
	SetLogger.getTestID_Limits_Unit(testID, loLimit, hiLimit, unit);
	testPassed &= tester->DLog(testID, sigmaString, m_sigma, loLimit, hiLimit,
							   unit, "", m_slot, m_channel);
	return testPassed;

} // end MeasurementSamples::DatalogVariance()


////////////////////////////////////////////////////////////
// 
// class QfviMeasSamples - Definition
//   Child class of MeasurementSamples, which
//   Collects, stores, and datalogs measurements for one channel
//
//   Specialized for Qfvi self-measurements (voltage or current)
//
// Methods:
//    QfviMeasSamples // (i.e. the constructor)
//      * optionally enables datalog of all samples
//      * optionally enables datalog of variance (for examinator)
//      * sets the value to be used as the simulated measurement
//      * sets the number of samples to be collected
//
//    CollectSamples(double interval);
//      * Makes N measurements at the requested sampling interval
//        (0 = as fast as possible), and stores them
//
//    GetFifoSamples();
//      * Calls the driver function to get the values
//        from hardware, after running a sequence.
//
class QfviMeasSamples: public MeasurementSamples {
public:

	// Constructor
	QfviMeasSamples(UINT slot, int channel, double simvalue, int num_samples,
			double interval, bool datalog_all_samples, bool datalog_variance);

  // Destructor
  ~QfviMeasSamples();

  // Methods: (descriptions above)
  virtual void   CollectSamples();
  virtual void   GetFifoSamples();
	double MeasureAverage();

}; // end class QfviMeasSamples

////////////////////////////////////////////////////////////
// class QfviMeasSamples - Implementation
////////////////////////////////////////////////////////////

// Constructor
QfviMeasSamples::QfviMeasSamples(UINT slot, int channel, double simvalue,
		int num_samples, double interval, bool datalog_all_samples,
		bool datalog_variance) :
	MeasurementSamples(
	/* UINT slot                */slot,
	/* int channel              */channel,
	/* double simvalue          */simvalue,
	/* int num_samples          */num_samples,
	/* double interval          */interval,
	/* bool datalog_all_samples */datalog_all_samples,
	/* bool datalog_variance    */datalog_variance) {
}
;

// Destructor
QfviMeasSamples::~QfviMeasSamples() {
}

// Makes N measurements and stores the results
void QfviMeasSamples::CollectSamples() {
	if (EVt_CONNECTED_TO_TESTER) {
    qfvi->Measure(m_slot, m_channel, m_samples, m_numSamples, m_interval);
	} else /* (!EVt_CONNECTED_TO_TESTER) */
	{
		for (UINT x = 0; x < m_numSamples; x++) {
			m_samples[x] = m_simValue;
		}
	}
	m_haveSamples = true;
	m_averageValid = false;
	m_sigmaValid = false;

	return;

} // end QfviMeasSamples::CollectSamples()

// Makes N measurements and returns the average
double QfviMeasSamples::MeasureAverage() {
	double average;
	if (EVt_CONNECTED_TO_TESTER) {
		average = qfvi->MeasureAverage(m_slot, m_channel, m_numSamples, m_interval);
	} else /* (!EVt_CONNECTED_TO_TESTER) */
	{
		average = m_simValue;
	}
	m_haveSamples = false;
	m_averageValid = true;
	m_sigmaValid = false;

	return average;

} // end QfviMeasSamples::CollectSamples()


// Retrieves the results which were generated by a sequencer
void QfviMeasSamples::GetFifoSamples() {
	if (EVt_CONNECTED_TO_TESTER) {
    qfvi->ReadMeasured(m_slot, m_channel, m_samples, m_numSamples);
	} else /* (!EVt_CONNECTED_TO_TESTER) */
	{
		for (UINT x = 0; x < m_numSamples; x++) {
			m_samples[x] = m_simValue;
		}
	}
	m_haveSamples = true;
	m_averageValid = false;
	m_sigmaValid = false;
}
;

////////////////////////////////////////////////////////////
// end class QfviMeasSamples
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
// class QfviVMeasSamples - Definition
// class QfviIMeasSamples - Definition
//   Specializations of QfviMeasSamples for voltage or current 
//
// Methods:
//    Constructors only - sets datalog enable
//

class QfviVMeasSamples: public QfviMeasSamples {
public:

	// Constructor
	QfviVMeasSamples(UINT slot, int channel, double simvalue, int num_samples,
		double interval);

}; // end class QfviVMeasSamples

class QfviIMeasSamples: public QfviMeasSamples {
public:

	// Constructor
	QfviIMeasSamples(UINT slot, int channel, double simvalue, int num_samples,
		double interval);

}; // end class QfviIMeasSamples

////////////////////////////////////////////////////////////
// classes QfviVMeasSamples, QfviIMeasSamples - Implementation
////////////////////////////////////////////////////////////

// Constructor
QfviVMeasSamples::QfviVMeasSamples(UINT slot, int channel, double simvalue,
		int num_samples, double interval) :
	QfviMeasSamples(
	/* UINT slot                */slot,
	/* int channel              */channel,
	/* double simvalue          */simvalue,
	/* int num_samples          */num_samples,
	/* double interval          */interval,
	/* bool datalog_all_samples */g_DatalogQfviVoltageSamples,
	/* bool datalog_variance    */g_DatalogVariance) {
}
;

// Constructor
QfviIMeasSamples::QfviIMeasSamples(UINT slot, int channel, double simvalue,
		int num_samples, double interval) :
	QfviMeasSamples(
	/* UINT slot                */slot,
	/* int channel              */channel,
	/* double simvalue          */simvalue,
	/* int num_samples          */num_samples,
	/* double interval          */interval,
	/* bool datalog_all_samples */g_DatalogQfviCurrentSamples,
	/* bool datalog_variance    */g_DatalogVariance) {
}
;

////////////////////////////////////////////////////////////
// end classes QfviVMeasSamples, QfviIMeasSamples
////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
// 
// class DmmSamples - Definition
//   Child class of MeasurementSamples, which
//   Collects, stores, and datalogs measurements for one channel
//
// Parent class for:
//   DmmVoltageSamples - Specialized for DVM Voltage measurements
//   DmmCurrentSamples - Specialized for DVM Current measurements
//
// Methods:
//    DmmSamples // (i.e. the constructor)
//      * optionally enables datalog of all samples
//      * optionally enables datalog of variance (for examinator)
//      * sets the value to be used as the simulated measurement
//      * sets the expected value, which controls the DVM range
//      * sets the number of samples to be collected
//
//    CollectSamples(double settlingTimeInMs);
//      * Makes N measurements, and stores them.
//
//    Sample(double interval)
//      * Makes one measurement
//      * pure virtual
//         child classes must implement for current or voltage
//
////////////////////////////////////////////////////////////

class DmmSamples: public MeasurementSamples {
protected:
  double m_dmmRangeValue; // Selects the DMM range

public:

  // Constructor
	DmmSamples(UINT slot, int channel, double simvalue, double dvmRange,
			int num_samples, double interval, bool datalog_all_samples,
    bool             datalog_variance);

  // Methods: (descriptions above)
  virtual void   CollectSamples();

  virtual double Sample() = 0;

}; // end class DmmSamples

class DmmCurrentSamples: public DmmSamples {
	QFVI_CALVER_SSBA_SHUNT_TYPE m_shunt;
	CurrentMeasTest m_measTest;

public:

  // Constructor
	DmmCurrentSamples(UINT slot, int channel, double simvalue, double dvmRange,
			QFVI_CALVER_SSBA_SHUNT_TYPE shunt, int num_samples, CurrentMeasTest measTest);

  // Methods: (descriptions above)
  virtual double Sample();

}; // end class DmmCurrentSamples

class DmmVoltageSamples: public DmmSamples {
	QFVI_CALVER_SSBA_SHUNT_TYPE m_shunt;
	VoltageMeasTest m_measTest;

public:

  // Constructor
	DmmVoltageSamples(UINT slot, int channel, double simvalue, double dvmRange, VoltageMeasTest measTest);

  // Methods: (descriptions above)
  virtual double Sample();

}; // end class DmmVoltageSamples

////////////////////////////////////////////////////////////
// class DmmSamples - Implementation
////////////////////////////////////////////////////////////

// Constructor
DmmSamples::DmmSamples(UINT slot, int channel, double simvalue,
		double dvmRange, int num_samples, double interval,
		bool datalog_all_samples, bool datalog_variance) :
	MeasurementSamples(
	/* UINT slot                */slot,
	/* int channel              */channel,
	/* double simvalue          */simvalue,
	/* int num_samples          */num_samples,
	/* double interval          */interval,
	/* bool datalog_all_samples */datalog_all_samples,
	/* bool datalog_variance    */datalog_variance), m_dmmRangeValue(dvmRange) {
}
;

////////////////////////////////////////////////////////////
// class DmmCurrentSamples - Implementation
////////////////////////////////////////////////////////////

// Constructor
DmmCurrentSamples::DmmCurrentSamples(UINT slot, int channel, double simvalue,
		double dvmRange, QFVI_CALVER_SSBA_SHUNT_TYPE shunt, int num_samples, CurrentMeasTest measTest) :
	DmmSamples(
	/* UINT slot                */slot,
	/* int channel              */channel,
	/* double simvalue          */simvalue,
	/* double dvmRange          */dvmRange,
	/* int num_samples          */num_samples,
	/* double interval          */0.0,
	/* bool datalog_all_samples */g_DatalogDmmCurrentSamples,
	/* bool datalog_variance    */g_DatalogVariance), m_shunt(shunt), m_measTest(measTest) {
}
;

// Constructor
DmmVoltageSamples::DmmVoltageSamples(UINT slot, int channel, double simvalue,
		double dvmRange, VoltageMeasTest measTest) :
	DmmSamples(
	/* UINT slot                */slot,
	/* int channel              */channel,
	/* double simvalue          */simvalue,
	/* double dvmRange          */dvmRange,
	/* int num_samples          */DMM_VMEAS_SAMPLE_COUNT,
	/* double interval          */0.0,
	/* bool datalog_all_samples */g_DatalogDmmVoltageSamples,
	/* bool datalog_variance    */g_DatalogVariance), m_measTest(measTest) {
}
;

// Makes one voltage measurement and returns the result
// The Gate is assumed to already be on
double DmmVoltageSamples::Sample() {
	double retVal;
	int interval_ms = (int) (0.5 + (m_interval / 1000.0));
	if (EVt_CONNECTED_TO_TESTER) {
		StiIDriver::WaitmSec(interval_ms);
		retVal = DmmMeasVoltage(m_simValue);
	} else {
    retVal = m_simValue;
  }
	return retVal;

} // end DmmVoltageSamples::Sample()

// Makes one current measurement and returns the result
// The Gate is turned off and on before the measurement
double DmmCurrentSamples::Sample() {
	double retVal;
	int interval_ms = (int) (0.5 + (m_interval / 1000.0));
	if (EVt_CONNECTED_TO_TESTER) {
		StiIDriver::WaitmSec(interval_ms);
		retVal = DmmMeasCurrent(m_simValue, m_shunt);
	} else {
		retVal = m_simValue;
	}
	return retVal;

} // end DmmCurrentSamples::Sample()


// Makes N measurements and stores the results
// The Gate is assumed to already be on
void DmmSamples::CollectSamples() {
	for (UINT x = 0; x < m_numSamples; x++) {
		m_samples[x] = Sample();
	}
	m_haveSamples = true;
	m_averageValid = false;
	m_sigmaValid = false;
	return;

} // end DmmSamples::CollectSamples()

////////////////////////////////////////////////////////////
// end class DvmSamples
////////////////////////////////////////////////////////////

CCV_STATE QfviCalTests(UINT slot) {
	int lastChannel = (g_sysPhx) ? 8 : 4;
	g_lastChannelTested = lastChannel;
	DcvLoadboardInterface::Initialize();

  g_doingCalibration = (m_doingCalibration == 1);
  g_doingVerify      = !g_doingCalibration; // cal/vrf are mutually exclusive
	if (g_doingCalibration) {
    tester->DLogTestMessage(1, "QFVI Calibration Program");
	} else {
    tester->DLogTestMessage(1, "QFVI Verification Program");
  }

  bool okToSaveCalfile = GetUserSelections(slot);

	if (g_CharacterizeIMeas) {
	// Characterizing ... use lots of verify points 
    numVerifyPointsIMeas = CHAR_NUMBER_OF_VERIFY_POINTS;
		numVerifyPointsIMeas5A = CHAR_NUMBER_OF_VERIFY_POINTS;
		int center = CHAR_NUMBER_OF_VERIFY_POINTS / 2;
		for (int i = 0; i <= center; i++) {
      double percent = (100.0 * i) / center;
      verifyPointsIMeas[center + i] = 0.0 + percent / 100.0;
      verifyPointsIMeas[center - i] = 0.0 - percent / 100.0;
			verifyPointsIMeas5A[center + i] = 0.0 + percent / 100.0;
			verifyPointsIMeas5A[center - i] = 0.0 - percent / 100.0;
		}
	} else {
	// Verify ... use the default number of verify points 
    numVerifyPointsIMeas = DEFAULT_NUMBER_OF_VERIFY_POINTS;
		for (UINT i = 0; i < numVerifyPointsIMeas; i++) {
      verifyPointsIMeas[i] = defaultVerifyPoints[i];
    }
		numVerifyPointsIMeas5A = DEFAULT_NUMBER_OF_VERIFY_POINTS_5A;
		for (UINT i = 0; i < numVerifyPointsIMeas5A; i++) {
			verifyPointsIMeas5A[i] = defaultVerifyPoints5A[i];
		}
	}

	if (g_CharacterizeVMeas) {
    numVerifyPointsVMeas = CHAR_NUMBER_OF_VERIFY_POINTS;
		numVerifyPointsVMeas60V = CHAR_NUMBER_OF_VERIFY_POINTS;
		int center = CHAR_NUMBER_OF_VERIFY_POINTS / 2;
		for (int i = 0; i <= center; i++) {
      double percent = (100.0 * i) / center;
      verifyPointsVMeas[center + i] = 0.0 + percent / 100.0;
      verifyPointsVMeas[center - i] = 0.0 - percent / 100.0;
			verifyPointsVMeas60V[center + i] = 0.0 + percent / 100.0;
			verifyPointsVMeas60V[center - i] = 0.0 - percent / 100.0;
		}
	} else {
    numVerifyPointsVMeas = DEFAULT_NUMBER_OF_VERIFY_POINTS;
		for (UINT i = 0; i < numVerifyPointsVMeas; i++) {
      verifyPointsVMeas[i] = defaultVerifyPoints[i];
    }
		numVerifyPointsVMeas60V = DEFAULT_NUMBER_OF_VERIFY_POINTS_60V;
		for (UINT i = 0; i < numVerifyPointsVMeas60V; i++) {
			verifyPointsVMeas60V[i] = defaultVerifyPoints60V[i];
		}
  }

	DcvLoadboardList lbList;
#ifdef WIN32
	// On ASLx, we want to allow the UILB, UCLB, or no loadboard and exclude all others.
	lbList.push_back( LB_ASLX_UILB ); // 974-1275
	lbList.push_back( LB_ASLX_UCLB ); // 974-1276
#endif /* WIN32 */

	// On DX, we want to allow the UILB or no loadboard and exclude all others.
	SYS_TYPE thisSystem = GetSysType();
	if (thisSystem != SYS_DX){ // Don't check or force a failure on DX x-series systems if there is a loadBoard fault. 
	if (!g_sysPhx)
	{
		lbList.push_back(LB_NONE);
		bool lbOK = DcvLoadboardInterface::CheckLoadboardCompatibility(lbList);
		if (!lbOK) {
			tester->DLogFailMessage(slot, 0, 0, "Loadboard Compatibility", "Failed");
			return CCV_ABORTED;
		}
	}
	}//	if (thisSystem != SYS_DX){ // Don't force a failure on DX if there is a loadBoard fault. 


  // Initialize globals
  qfvi = (StiQfvi *) GetIDriverPointer(TH_SLOT_QFVI);

	sbaSlot = SbaSlotForCageSlot(slot);
	if (!g_sysPhx) {
		sba = (StiSba*) GetIDriverPointer(TH_SLOT_SBA);
		// Initialize SBA board
		sba->BoardInit(sbaSlot);
	}// else
	g_slot = sbaSlot;

	for (int rng = QFVI_RANGE_60V; rng <= QFVI_RANGE_5UA; rng++) {
		for (int channel = 1; channel <= 8; channel++) {
			g_forceOffset[channel][rng]   = 0.0;
			g_measureOffset[channel][rng] = 0.0;
		}
	}

	bool slot_result = true;
	// 'for' statement modified to preserve old logic (breaks and continues)
	// There is no need to iterate over all slots in this place.
	for (int i = 0; i < 1; i++)  
	{
		if (HasUserRequestedReset())
			break;

		if (StiIDriver::GetBoardType(slot) != TH_SLOT_QFVI)
			continue; 

		StiQfviBoard *qfviBoard = qfvi->GetBoard(slot);

		if (PreTestTesterConfigurationChecks(slot) != true ) 
		{
			// Meter error; abort early
			return CCV_FAILED;
		}
    
		qfvi->BoardInit(slot);
		qfvi->WaitWithSlotWrite(1000 * 25, slot);

		CCV_STATE old_calibrationState = CCV_NOT_RUN;
		if (g_doingCalibration) {
			old_calibrationState = qfviBoard->GetCalibrated();
		  qfviBoard->SetCalibrated(CCV_NOT_RUN);
    }

		if (PreTestConfigurationChecks(slot) != true) {
		slot_result = false;
		continue; // To next slot
	}

		if (HasUserRequestedReset())
			break;

		if (PreTestSafetyChecks(slot) != true) {
			// Something is seriously wrong with the hardware;
			// shut down and discontinue testing for this slot

			qfvi->BoardInit(slot);
			qfvi->WaitWithSlotWrite(1000 * 25, slot);

			tester->DLogTestMessage(1,
					"Slot %d failed the safety test and has been shut down"
             " to avoid damage.\nPlease run qfvi_ck.", slot);
      slot_result = false;
      continue; // To next slot
    }

		if (HasUserRequestedReset())
			break;

		if (!g_sysPhx) {
		// Connect the shield for the DVM cable
			sba->SetDVMRelay(sbaSlot, SSBA_RELAY_HIGUARD_DVM, SBA_RELAY_CLOSE); // SSBA K35
		sba->SetCalBusRelay(sbaSlot, SBA_RELAY_GUARD_GND,    SBA_RELAY_CLOSE); // SSBA K7

		// Disconnect SSBA 200K and 20K resistors
			sba->SetPmuCalRelay(sbaSlot, SBA_RELAY_PMU_HI, SBA_RELAY_OPEN); // SSBA K21
			sba->SetPmuCalRelay(sbaSlot, SBA_RELAY_PMU_LO, SBA_RELAY_OPEN); // SSBA K22
		} else {
			// Disconnect THCTL 200K and 20K resistors
			g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 0x90000); // BHF_200K K25
			g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 0x70000); // BHF_20K K24
		}
		// including the ones used as load channels.

		for (int railChan = 1; railChan <= lastChannel; railChan++) {
			qfvi->SetPowerRails(slot, railChan, -QFVI_CAL_RAIL_VOLTAGE_MAX,
					QFVI_CAL_RAIL_VOLTAGE_MAX);
		}
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
		for (int railChan = 1; railChan <= lastChannel; railChan++) {
			qfvi->WaitForRailsReady(slot, railChan);
		}
		qfvi->WaitWithSlotWrite(1000 * rail_setup, slot);

		if (g_Enable_VoltageForceAndMeasureOffset) {
			slot_result &= VoltageForceAndMeasureOffset(slot);

			if (HasUserRequestedReset())
				break;
		}
		
		if (g_Enable_VoltageForceAndMeasure) {
			slot_result &= VoltageForceAndMeasure(slot);

			if (HasUserRequestedReset())
				break;
		}

		if (!g_sysPhx)
			qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_METER); // QFVI K6,K7
		else
			PhxXAdapterUtils::controlXAdapterCalRelays(slot, false);
		// disconnect all channels on the slot
		for (int channel = 1; channel <= lastChannel; channel++) {
			qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN,
					QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
			qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN,
					QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc
		}
		qfvi->WaitWithSlotWrite(1000 * 5, slot);

		////////////////////////////////////////////////////////
		// Non-pulsed force current

		if (HasUserRequestedReset())
			break;

		// This loop sets (or restores) the rails for all channels, in balanced mode
		// including the ones that are not being tested.

		for (int railChan = 1; railChan <= lastChannel; railChan++) {
			qfvi->SetPowerRails(slot, railChan, -QFVI_CAL_RAIL_VOLTAGE_MAX,
					QFVI_CAL_RAIL_VOLTAGE_MAX);
		}
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
		for (int railChan = 1; railChan <= lastChannel; railChan++) {
			qfvi->WaitForRailsReady(slot, railChan);
		}
		qfvi->WaitWithSlotWrite(1000 * rail_setup, slot);

		if (g_Enable_CurrentForceAndMeasureOffset) {
			if (!g_UseDVMforImeasOffset) {
				slot_result &= CurrentMeasureOffset(slot);
			} else {
				slot_result &= CurrentForceAndMeasureOffset(slot);
			}

			if (HasUserRequestedReset())
				break;
		}

		if (g_Enable_CurrentForceAndMeasure) {
			slot_result &= CurrentForceAndMeasure(slot);
		}

		if (!g_sysPhx) {
		// Disconnect SSBA 200K and 20K resistors
		sba->SetPmuCalRelay(sbaSlot, SBA_RELAY_PMU_HI,       SBA_RELAY_OPEN); // SSBA K21
		sba->SetPmuCalRelay(sbaSlot, SBA_RELAY_PMU_LO,       SBA_RELAY_OPEN); // SSBA K22
		} else {
			// Disconnect THCTL 200K and 20K resistors
			g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 0x90000); // BHF_200K K25
			g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 0x70000); // BHF_20K K24
		}

		// disconnect all Qfvi channels

		if (!g_sysPhx)
			qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_METER); // QFVI K6,K7
		else
			PhxXAdapterUtils::controlXAdapterCalRelays(slot, false);

		for (int channel = 1; channel <= lastChannel; channel++) {
			qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN,
					QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
			qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN,
					QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc
		}
		qfvi->WaitWithSlotWrite(1000 * 5, slot);

    // disconnect System DVM from the CAL bus

		if (!g_sysPhx) {
			sba->SetDVMRelay(sbaSlot, SSBA_RELAY_HIGUARD_DVM, SBA_RELAY_OPEN); // SSBA K35
		sba->SetCalBusRelay(sbaSlot, SBA_RELAY_GUARD_GND,    SBA_RELAY_OPEN); // SSBA K7
			//			sba->DisconnectDVM(); // SSBA K3,K4,K17,K18,K19,K20
		}
		g_dcv_meter->DisconnectDVM(slot);
		qfvi->WaitWithSlotWrite(1000 * 5, slot);

		// If doing verify

		if (g_doingVerify && g_Enable_PulsedHighCurrent) {
			if ((g_UserSelected_Range != -1) && (g_UserSelected_Range
					!= QFVI_RANGE_5A)) {
				continue;
			}

			tester->DLogTestTitle(
					"qfvi: Pulsed High Current Force and Self Measure");

			// Channel loop for pulsed current 5A range verify

			for (int channel = g_firstChannelTested; channel <= g_lastChannelTested; channel++) 
			{
				if (HasUserRequestedReset())
					break;

				slot_result &= PulsedHighCurrentForceAndSelfMeasure(slot, channel);
			} // End channel loop for pulsed current 5A range verify
		} // End if (g_doingVerify && g_Enable_PulsedHighCurrent)

		if (g_sysPhx && g_doingVerify && g_Enable_Current2P5_ForceAndMeasure) {
			slot_result &= Current2P5_ForceAndMeasure(slot);

			if (HasUserRequestedReset())
				break;
		}

		// Transient Detect Voltage and Current
		if (g_sysPhx && g_Enable_TransientDetectVoltage)
		{
			slot_result &= TransientDetectVoltage(slot);
		}

		if (g_sysPhx && g_Enable_TransientDetectCurrent)
		{
			slot_result &= TransientDetectCurrent(slot);
		}

		if ( ! m_doingCalibration && g_sysPhx && g_Enable_TransientDetectOverShoot)
		{
			slot_result &= TransientDetectOverShoot(slot);
		}

//		if ( g_factoryMode && !m_doingCalibration && g_sysPhx)
//		{
//			if (CalibratePulseGenerator(slot))
//			{
//				if (g_Enable_TransientDetectAC)
//					slot_result &= TransientDetectAC(slot);
//				if (g_Enable_TransientDetectVoltageOverrange)
//					slot_result &= TransientDetectVoltageOverrange(slot);
//				if (g_Enable_TransientDetectCurrentOverrange)
//					slot_result &= TransientDetectCurrentOverrange(slot);
//			}
//		}
		// Channel loop for rail calibration and verify

		if (g_Enable_RailVoltage && !HasUserRequestedReset()) {
			slot_result &= RailVoltage(slot);
		}

		qfvi->BoardInit(slot);

		if (g_doingCalibration) {
			//const char *result_message = "Program error";
			bool store_cal_file = false;
			// SPR 121666 - get the result for this slot only.
			if (slot_result != true) {
#ifndef   OVERRIDE_CAL_FAIL
				//result_message = "Calibration failed";
#else  /* OVERRIDE_CAL_FAIL */
				//result_message = "Overriding Calibration failure";
				store_cal_file = true;
#endif /* OVERRIDE_CAL_FAIL */
			} else if (HasUserRequestedReset()) {
				//result_message = "<RESET>";
				store_cal_file = false;
			} else if (!okToSaveCalfile) {
				//result_message = "Calibration incomplete";
				store_cal_file = false;
			} else {
				//result_message = "Calibration passed";
				store_cal_file = true;
			}
#ifdef    WIN32
			tester->DLogTestMessage(1, "Slot %d: Cal files%s saved - %s",
				slot, store_cal_file ? "" : " not", result_message);
#endif /* WIN32 */

			// SPR 121666, SPR 128110
			// The update vs. preserve decision is on a slot-by-slot basis.
			if (store_cal_file) {
#ifndef   WIN32
				// The Cal file is saved by the dispatcher
#else  /* WIN32 */
				// For passing slots, the cal file is updated, and the cal state
				// is set to pass for that slot, even if previous slot(s) failed.
				qfviBoard->SetCalibrated(CCV_PASSED);
				qfviBoard->SetLastCalTime();
				qfviBoard->SetLastCalTemperature(IDriver::ReadTemperature(slot));
				StiDeviceTestObject tmp;
				tmp.UpdateCalibration(slot);
#endif /* WIN32 */
				
			} else {
				// For aborted, incomplete, or failing slots, the old cal files
				// and cal state are restored.
				// After unloading a program, Envision currently does an inventory update,
				// which also re-reads the cal files, making this "Restore" redundant.
				// It is done here anyway to avoid an Envision-specific dependency.
				qfviBoard->SetCalibrated(old_calibrationState);
			}

		} // end if (g_doingCalibration)
	} // End slot loop

	if (HasUserRequestedReset()) {
		tester->DLogTestMessage(1, "<RESET>");
		qfvi->BoardInit(slot);
		qfvi->WaitWithSlotWrite(1000 * 25, slot);
		return CCV_ABORTED;
	}

	return slot_result ? CCV_PASSED : CCV_FAILED;

} // end QfviCalTests()

bool PreTestTesterConfigurationChecks(UINT slot) {
  tester->DLogTestTitle("qfvi: Pre-test Tester Configuration Checks");
  bool overall_result = true;

  bool success = g_dcv_meter->meter_reset();
    g_dcv_meter->displayOff(true,"Display Off");
	overall_result &= tester->DLog(0, "DVM Initialization Check", success,
			true, true, U_BOOL, "", slot, 0);
	if (!overall_result) {
    tester->DLogTestMessage(1, "System DMM (34401A) failed to initialize\n"
		"Connect or fix the DMM and rerun");
    return false;
  }
  
  bool rearTerminalsConnected = true;
	if (EVt_CONNECTED_TO_TESTER) {
    rearTerminalsConnected = g_dcv_meter->rear_terminals_connected();
  }

  overall_result &= tester->DLog(1000, "DVM Terminals Switch Check",
    rearTerminalsConnected, true, true, U_BOOL, "", slot, 0);
	if (!overall_result) {
		tester->DLogTestMessage(1,
				"System DMM (34401A) is not configured for rear terminal input\n"
		"Push in the DMM's 'Terminals' button and rerun");
    return false;
  }

  return overall_result;

} // end PreTestTesterConfigurationChecks()

bool PreTestConfigurationChecks(UINT slot) {
  tester->DLogTestTitle("qfvi: Pre-test DUT Configuration checks");
  bool testPassed = true;

  StiFlashHeader eeprom;
  if (EVt_CONNECTED_TO_TESTER) {
	    if (!g_sysPhx) //x-series
    qfvi->ReadEEPromHeader(slot, eeprom);
	    else //phx system
	    {
	 		const Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
			const Core::InstrumentId &instrId(instr->getId());

			eeprom.SetPartNumber   (instrId.partNum().c_str());
			eeprom.SetBoardVersion (instrId.variationId().c_str());
			eeprom.SetBoardRevision(instrId.revisionId().c_str());
			eeprom.SetSerialNumber (instrId.serialNum().c_str());
	    }
  }
  LbLogHeader(slot, "QFVI", eeprom);
  const char *versionString = eeprom.GetBoardVersion();

  int boardVersionIntegerValue = strtol(versionString, NULL, 10);
  testPassed &= tester->DLog(0, "QFVI board version",
			(double) boardVersionIntegerValue, 0.0, 99.0, U_NULL,
			versionString, slot, 0);

  return testPassed;
}

////////////////////////////////////////////////////////////
// testConnection()
//
// static function used by PreTestSafetyChecks()
// to test the backplane (calbus) relays
//
// Force 50mA into an closed circuit,
// measure current on the 500mA range,
// expect 50mA +- 10mA
// Datalog against the specified channel (channel 0 = backplane failure)
//
static bool testConnection(int slot, int channel, int dlogIdx, const char *path) {
	double forceI    = 0.050; //  50mA
	double iRange    = 0.500; // 500mA
	double expectVal = 0.050; //  50mA
	double tolerance = 0.010; //  10mA

	qfvi->WaitWithSlotWrite(1000 * 10, slot);

	qfvi->SetVClamps(slot, channel, 5.0, -5.0, 60.0);
	qfvi->SetMeasure(slot, channel, QFVI_MODE_CURRENT,
			static_cast<float> (iRange));

	qfvi->SetCurrent(slot, channel, forceI, iRange, QFVI_AMP_METER_COMP_OFF);

	char bpmsg[256];
	snprintf(bpmsg, sizeof(bpmsg), "Slot %d Chan %d "
		"Test path: %s", slot, channel, path);

	qfvi->GateOn(slot, channel);
	qfvi->WaitWithSlotWrite(1000 * 2, slot);

	double qfviMeasuredValue = forceI;
	if (EVt_CONNECTED_TO_TESTER) {
		qfviMeasuredValue = qfvi->Measure(slot, channel);
	}

	qfvi->GateOff(slot, channel);
	qfvi->WaitWithSlotWrite(1000 * 10, slot);

	// Gate is off ... leisurely do some datalogging

	SetLogger.TestID(QFVI_RANGE_500MA, dlogIdx,
			QFVI_CALVER_TESTNUM_CALPOINT_MEAS);

	char loggerString[256];
	snprintf(loggerString, sizeof(loggerString), "Connection: %s", path);
	int testID = SetLogger.getTestID();
	bool passed = tester->DLog(testID, loggerString, qfviMeasuredValue,
			expectVal - tolerance, expectVal + tolerance, U_A, "", slot,
			channel);
	return passed;

} // end testConnection


////////////////////////////////////////////////////////////
// testShorted()
//
// static function used by PreTestSafetyChecks()
// to test the backplane (calbus) relays
//
// Force 50mA into an open circuit,
// measure current on the 500mA range,
// expect 0mA +- 10mA
// Datalog against the specified channel (channel 0 = backplane failure)
//
static bool testShorted(int slot, int channel, int dlogIdx,
		const char *shortedWhat) {
	double forceI    = 0.050; //  50mA
	double iRange    = 0.500; // 500mA
	double expectVal = 0.000; //   0mA
	double tolerance = 0.010; //  10mA

	qfvi->WaitWithSlotWrite(1000 * 10, slot);

	qfvi->SetVClamps(slot, channel, 5.0, -5.0, 60.0);
	qfvi->SetMeasure(slot, channel, QFVI_MODE_CURRENT,
			static_cast<float> (iRange));

	qfvi->SetCurrent(slot, channel, forceI, iRange, QFVI_AMP_METER_COMP_OFF);

	char bpmsg[256];
	snprintf(bpmsg, sizeof(bpmsg), "Slot %d Chan %d "
		"Test for shorted %s", slot, channel, shortedWhat);

	qfvi->GateOn(slot, channel);
	qfvi->WaitWithSlotWrite(1000 * 2, slot);

	// No averaging here.  Keep it fast to protect hardware.
	double qfviMeasuredValue = forceI / 1000.0;
	if (EVt_CONNECTED_TO_TESTER) {
		qfviMeasuredValue = qfvi->Measure(slot, channel);
	}

	qfvi->GateOff(slot, channel);
	qfvi->WaitWithSlotWrite(1000 * 10, slot);

	// Gate is off ... leisurely do some datalogging

	SetLogger.TestID(QFVI_RANGE_500MA, dlogIdx,
			QFVI_CALVER_TESTNUM_CALPOINT_MEAS);

	char loggerString[256];
	snprintf(loggerString, sizeof(loggerString), "Test for shorted %s",
			shortedWhat);
	int testID = SetLogger.getTestID();
	bool passed = tester->DLog(testID, loggerString, qfviMeasuredValue,
			expectVal - tolerance, expectVal + tolerance, U_A, "", slot,
			channel);

	return passed;

} // end testShorted


bool PreTestSafetyChecks(UINT slot) 
{
  // Please do not use this test to debug hardware failures.
  // (detect=yes, debug=no). If this test fails, run the checker.
  //
  // This function is intended to protect the hardware,
  // (i.e. the Qfvi as well as the rest of the tester)
  // by measuring two short pulses on each channel
  // before starting cal or verify for that board.
  //
	// The first test forces 0V, 1V, and -1V, and measures Volts.
  // It should be trivial to pass unless the instrument is on fire.
  //
	// The second test forces 500mA from the test channel
  // into a load channel which is forcing 0 Volts.
	// If a problem exists and the current goes over 500mA,
  // it can quickly overheat the power amps.
  //
  // The pulse is only applied for a few milliseconds,
  // to prevent a defective instrument from overheating,
  // which can reduce the board's life expectancy.

  int channel;
	int lastChannel = (g_sysPhx) ? 8 : 4;

  tester->DLogTestTitle("qfvi: Pre-test QFVI safety checks");
  bool overall_result = true;

  // This loop sets the rails for all channels,
  // including the ones which will be used as load channels.
  // The rails voltages are intentionally kept low to avoid damage.

	// SPR 122851 - do both safety checks on the same range, same rail values
	double iClamp = 0.010; // 10mA clamp
	double iRange = 0.500; // 500mA range
	double vRails = 5.0;   // 5V rails
	double qfviMeasuredValue;

	if (g_sysPhx)
	{
		PhxXAdapterUtils::controlXAdapterCalRelays(slot, false);
	qfvi->WaitWithSlotWrite(1000 * 10, slot);
	}

	// The driver needs to know the current range to properly set the Rail DACs.
    // Note: The driver imposes a minimum rail value, based on Irange.
	for (channel = 1; channel <= lastChannel; channel++) {
		qfvi->SetIClamps(slot, channel, iClamp, -iClamp, iRange);
	}
	for (channel = 1; channel <= lastChannel; channel++) {
		qfvi->SetPowerRails(slot, channel, -vRails, vRails);
	}
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
	for (channel = 1; channel <= lastChannel; channel++) {
		qfvi->WaitForRailsReady(slot, channel);
	}
	qfvi->WaitWithSlotWrite(1000 * rail_setup, slot);

  //////////////////////////////////////////////////////////

	tester->DLogTestSubtitle("Onboard Shorts Test");

	// SPR 122851 - Always do the safety checks on all 4 channels
	for (channel = 1; channel <= lastChannel; channel++) {
    qfvi->WaitForPulseReady(slot, channel);

    // Voltage output shorts test
    // Force 0V, Measure 0V

		qfvi->SetIClamps(slot, channel, iClamp, -iClamp, iRange);
		qfvi->SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, 2.5);

		// SPR 122851 - Additional safety check voltages

		double safetyVolts[3] = { 0.0, 1.0, -1.0 };
		for (int v = 0; v <= 2; v++) {
			double forceV = safetyVolts[v];
			qfvi->SetVoltage(slot, channel, forceV, 2.5,
					QFVI_AMP_METER_COMP_OFF);
			qfvi->GateOn(slot, channel);
			// The "on" time is intentionally kept short to protect hardware.
			qfvi->WaitWithSlotWrite(1000 * 2, slot);

			// No averaging here (takes extra time)
			if (EVt_CONNECTED_TO_TESTER) {
				qfviMeasuredValue = qfvi->Measure(slot, channel);
			} else {
				qfviMeasuredValue = forceV;
			}
			qfvi->GateOff(slot, channel);
			qfvi->WaitWithSlotWrite(1000 * 3, slot);

			// Gate is off ... leisurely do some datalogging

			SetLogger.TestID(QFVI_RANGE_2P5V, v,
					QFVI_CALVER_TESTNUM_CALPOINT_MEAS);

			char loggerString[256];
			snprintf(loggerString, sizeof(loggerString), "Force %3gV", forceV);
			int testID = SetLogger.getTestID();
			bool passed = tester->DLog(testID, loggerString, qfviMeasuredValue,
									   forceV - 0.1,  // 0.1V tolerance
					forceV + 0.1, U_V, "", slot, channel);
			if (!passed) {
				// Something is seriously wrong with the hardware;
				// shut down and discontinue testing for this slot

				return false;
			}
		} // end for (v)
	} // end for(channel)

  //////////////////////////////////////////////////////////

	tester->DLogTestSubtitle("Onboard Adjacent Channel Continuity Test");

	for (int relayChan = 1; relayChan <= lastChannel; relayChan++) {
		qfvi->SetRelays(slot, relayChan, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc
		qfvi->SetRelays(slot, relayChan, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
	}

	for (channel = 1; channel <= lastChannel; channel++) {
		// Current output shorts test
		// Connect the channel to the loadChannel using the QFVI internal cal bus

		int loadChan = ((channel % 4) + 1); // 1,2,3,4,5,6,7,8 => 2,3,4,1,6,7,8,5
		if (channel > 4)
			loadChan += 4;

		qfvi->SetRelays(slot, channel,  QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc
		qfvi->SetRelays(slot, channel,  QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
		qfvi->SetRelays(slot, loadChan, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc
		qfvi->SetRelays(slot, loadChan, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
		qfvi->WaitWithSlotWrite(1000 * 20, slot);

		qfvi-> SetBandWidth(slot, channel,  5000.0, 0.0); // Set BW to 5K, CC to 0
		qfvi-> SetBandWidth(slot, loadChan, 5000.0, 0.0); // Set BW to 5K, CC to 0

        // Set VClamps
        qfvi-> SetVClamps(slot, channel,  3.5, -3.5, 25.0);

        // Set the Rail supply voltage to +/-13.5V
        qfvi-> SetPowerRails(slot, channel,  -3.5, 3.5);
        qfvi-> SetPowerRails(slot, loadChan, -3.5, 3.5);
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
        qfvi -> WaitForRailsReady(slot, channel);
        qfvi -> WaitForRailsReady(slot, loadChan);
		// The test and load channel rails are already set (above)

		// LoadChannel : Force 0V on 2.5V range, 700mA clamp (5A range)
		// Channel     : Force +-500mA on 500mA range, 5V clamp,
		//               measure both current and voltage

		// These delays are intentionally kept short to protect hardware.

        qfvi-> SetIClamps(slot, loadChan, iRange, -iRange, iRange);

        qfvi-> SetMeasure(slot, loadChan, QFVI_MODE_CURRENT, iRange);
        qfvi-> SetMeasure(slot, channel,  QFVI_MODE_CURRENT, iRange);

		// SPR 177851 - Should not go over 700mA
		double safetyCurrent[3] = { 0.0, 0.500, -0.500 };
		for (int i = 0; i <= 2; i++) {
			double forceI = safetyCurrent[i];
	        qfvi-> SetVoltage(slot, loadChan, 0.0, 5.0, QFVI_AMP_METER_COMP_OFF);
			qfvi-> SetCurrent(slot, channel, forceI, iRange, QFVI_AMP_METER_COMP_OFF);

            qfvi-> WaitForPulseReady(slot, channel);
            qfvi-> WaitForPulseReady(slot, loadChan);

            qfvi->GateOn(slot, channel);
            qfvi->GateOn(slot, loadChan);

			qfvi->WaitWithSlotWrite(1000 * 5, slot);

			// No averaging here.  Keep it fast to protect hardware.
			if (EVt_CONNECTED_TO_TESTER) {
				qfviMeasuredValue = qfvi->Measure(slot, channel);
			} else {
				qfviMeasuredValue = forceI;
			}

			qfvi->SetCurrent(slot, channel, 0.0, iRange, QFVI_AMP_METER_COMP_OFF);
			qfvi->WaitWithSlotWrite(1000 * 2, slot);

			qfvi-> GateOff(slot, channel,  QFVI_GATEOFF_HIGH_Z);
			qfvi-> GateOff(slot, loadChan, QFVI_GATEOFF_LOW_Z);

            qfvi-> WaitForPulseReady(slot, channel);
            qfvi-> WaitForPulseReady(slot, loadChan);

			double tolerance = 0.05 * iRange;
			SetLogger.TestID(QFVI_RANGE_500MA, i,
					QFVI_CALVER_TESTNUM_CALPOINT_MEAS);

			char loggerString[256];
			snprintf(loggerString, sizeof(loggerString),
					"Force %4gmA into channel %d", forceI * 1000.0, loadChan);
			int testID = SetLogger.getTestID();
			bool passed = tester->DLog(testID, loggerString, qfviMeasuredValue,
					forceI - tolerance, forceI + tolerance, U_A, "", slot,
					channel);
			if (!passed) {
				overall_result = false;
				break; // exit on first failure
			}

		} // end for (i)

		// Allow 2 mS for the test channel to turn off
		// before turning off the load channel
        qfvi-> SetIClamps(slot, loadChan, 0.01, -0.01, iRange);
		qfvi->WaitWithSlotWrite(1000 * 2, slot);
		qfvi->GateOff(slot, loadChan);
		qfvi->WaitWithSlotWrite(1000 * 2, slot);

		qfvi->SetRelays(slot, channel,  QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc
		qfvi->SetRelays(slot, channel,  QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
		qfvi->SetRelays(slot, loadChan, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc
		qfvi->SetRelays(slot, loadChan, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
		qfvi->WaitWithSlotWrite(1000 * 20, slot);
		// Everything has been turned off but the rails.
		// There is no need to turn them off (takes time to do that)

		if (overall_result == false)
			break; // exit on first board failure

	} // end for(channel)

	for (channel = 1; channel <= lastChannel; channel++) {
			qfvi-> GateOff(slot, channel, QFVI_GATEOFF_LOW_Z);
    }
	qfvi->WaitWithSlotWrite(1000 * 10, slot);

	for (int relayChan = 1; relayChan <= lastChannel; relayChan++) {
		qfvi->SetRelays(slot, relayChan, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc
		qfvi->SetRelays(slot, relayChan, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
	}
	qfvi->WaitWithSlotWrite(1000 * 3, slot);

	if (overall_result == false) {
		return false;
	}

  //////////////////////////////////////////////////////////

	int testIdx;
	const char *qfviCalHF[5] = { "", "K15", "K19", "K23", "K27" };
	const char *qfviCalLF[5] = { "", "K17", "K21", "K25", "K29" };
	const char *qfvixCalHF[9] = { "", "K1006", "K2006", "K3006", "K4006", "K5003", "K6003", "K7003", "K8003" };
	const char *qfvixCalLF[9] = { "", "K1007", "K2007", "K3007", "K4007", "K1007", "K2007", "K3007", "K4007" };
	char msg[128];

	tester->DLogTestSubtitle("Relay Continuity - Stuck Open Test");

	// If the relay test fails, continue testing the rest of the relays,
	// on all 4 channels, but don't run the actual cal/vrf.
	bool relaysPassed = true;

	for (channel = 1; channel <= lastChannel; channel++) {
		testIdx = 10;

		// Short the Qfvi HF to LF from Qfvi HF to calbus HF,
		// through backplane calbus HF to SSBA
		// through the SSBA to calbus LF,
		// calbuf LF back to Qfvi LF

		if (g_sysPhx) {
//			g_pmu->close_relay_analog_bus_lo(slot, g_pmuChan1, 1); //LO_FORCE_ANA1  K39
//			g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 1); //HI_FORCE_ANA1  K34
			g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x6000); //R_BHF_BLF  K23
		} else {
			sba->SetCalBusRelay(sbaSlot, SBA_RELAY_HI_FORCE_CAL,
					SBA_RELAY_CLOSE); // SSBA K4
			sba->SetCalBusRelay(sbaSlot, SBA_RELAY_HI_FORCE_ANA1,
					SBA_RELAY_CLOSE); // SSBA K10
			sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_ANA1,
					SBA_RELAY_CLOSE); // SSBA K8
			sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_CAL,
					SBA_RELAY_CLOSE); // SSBA K3
		}

		if (!g_sysPhx)
			qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_METER); // QFVI K6,K7
		else
			PhxXAdapterUtils::controlXAdapterCalRelays(slot,
					true, // force_hi
					false, // sense_hi
					true, // force_low
					false, // sense_low
					false // guard_hi
			);
		qfvi->WaitWithSlotWrite(1000 * 5, slot);
		qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
		qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc

		//////////////////////////////////////////////////////////
		// Test shorting HF to LF with ground connection at K1 only
		// OVI KDAB1, and SSBA K14 are all open

		if (!g_sysPhx)
		snprintf(msg, sizeof(msg), 
			"Qfvi %s,K6 to Ssba K4,K10,K8,K3  to Qfvi K7,%s",
			qfviCalHF[channel], qfviCalLF[channel]);
		else
			snprintf(msg, sizeof(msg),
					"Qfvi %s to THCTL K39,K34 to Qfvi %s",
					qfvixCalHF[channel], qfvixCalLF[channel]);

		relaysPassed &= testConnection(slot, channel, testIdx++, msg);

		//////////////////////////////////////////////////////////
		// Test relays with current through chassis ground
		// SSBA K14 grounds the high side
		// Qfvi K1 grounds the low side

		if (g_sysPhx) {
//			g_pmu->close_relay_analog_bus_lo(slot, g_pmuChan1, 1); //LO_FORCE_ANA1  K39
//			g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 1); //HI_FORCE_ANA1  K34
//			g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x6000); //R_BHF_BLF  K23
			qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
			qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc
			qfvi->WaitWithSlotWrite(1000 * 5, slot);
			PhxXAdapterUtils::controlXAdapterCalRelays(slot,
					true, // force_hi
					false, // sense_hi
					false, // force_low
					false, // sense_low
					false // guard_hi
			);
		qfvi->WaitWithSlotWrite(1000 * 5, slot);
			qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
			qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc
			g_pmu->close_relay_analog_bus_lo(slot, g_pmuChan1, 0x20000); // BLF_GND  K27
		} else {
			sba->SetCalBusRelay(sbaSlot, SBA_RELAY_HI_FORCE_CAL,
					SBA_RELAY_CLOSE); // SSBA K4
			sba->SetCalBusRelay(sbaSlot, SBA_RELAY_HI_FORCE_ANA1,
					SBA_RELAY_CLOSE); // SSBA K10
			sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_ANA1,
					SBA_RELAY_CLOSE); // SSBA K8
			sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_OPEN); // SSBA K3
			sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_GND,
					SBA_RELAY_CLOSE); // SSBA K14
			qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_METER); // QFVI K6,K7
		}

//		qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
//		qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc

		if (!g_sysPhx)
			snprintf(msg, sizeof(msg),
					"Qfvi %s,K6 to Ssba K4,K10,K8,K14 to Qfvi K1,%s",
					qfviCalHF[channel], qfviCalLF[channel]);
		else
			snprintf(msg, sizeof(msg),
					"Qfvi %s to THCTL K39,K34,K27 to Qfvi %s",
					qfvixCalHF[channel], qfvixCalLF[channel]);

		relaysPassed &= testConnection(slot, channel, testIdx++, msg);

		//////////////////////////////////////////////////////////

		qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc
		qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
		if (!g_sysPhx) {
			sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_OPEN); // SSBA K14
		} else {
			g_pmu->open_relay_analog_bus_lo(slot, g_pmuChan1, 0x20000); // BLF_GND  K27
		}
		qfvi->WaitWithSlotWrite(1000 * 3, slot);

	} // for (channel)

	if (!g_sysPhx) {
		qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_METER); // QFVI K6,K7
	} else {
		g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 0x6000); //R_BHF_BLF  K23
		PhxXAdapterUtils::controlXAdapterCalRelays(slot, false);
	}
	qfvi->WaitWithSlotWrite(1000 * 3, slot);

	if (!relaysPassed) {
		// No sense in running the stuck-closed test if the path is open
		return false;
	}

	tester->DLogTestSubtitle("Relay Continuity - Stuck Closed Test");

	if (g_sysPhx) {
//		g_pmu->close_relay_analog_bus_lo(slot, g_pmuChan1, 1); //LO_FORCE_ANA1  K39
//		g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 1); //HI_FORCE_ANA1  K34
		g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x6000); //R_BHF_BLF  K23
	} else {
		sba->SetCalBusRelay(sbaSlot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_CLOSE); // SSBA K4
		sba->SetCalBusRelay(sbaSlot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_CLOSE); // SSBA K10
		sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_CLOSE); // SSBA K8
	}

	for (channel = 1; channel <= lastChannel; channel++) {
		testIdx = 20;
		// Short the Qfvi HF to LF from Qfvi HF to calbus HF,
		// through backplane calbus HF to SSBA
		// through the SSBA to calbus LF,
		// calbuf LF back to Qfvi LF

		if (g_sysPhx) {
			PhxXAdapterUtils::controlXAdapterCalRelays(slot,
					true, // force_hi
					false, // sense_hi
					true, // force_low
					false, // sense_low
					false // guard_hi
			);
		qfvi->WaitWithSlotWrite(1000 * 10, slot);
//			g_pmu->close_relay_analog_bus_lo(slot, g_pmuChan1, 1); //LO_FORCE_ANA1  K39
//			g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 1); //HI_FORCE_ANA1  K34
			g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x6000); //R_BHF_BLF  K23
		} else {
			qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_METER); // QFVI K6,K7
			sba->SetCalBusRelay(sbaSlot, SBA_RELAY_HI_FORCE_CAL,
					SBA_RELAY_CLOSE); // SSBA K4
			sba->SetCalBusRelay(sbaSlot, SBA_RELAY_HI_FORCE_ANA1,
					SBA_RELAY_CLOSE); // SSBA K10
			sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_ANA1,
					SBA_RELAY_CLOSE); // SSBA K8
			sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_CAL,
					SBA_RELAY_CLOSE); // SSBA K3
		}

		qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
		qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc

		if (!g_sysPhx)
			snprintf(msg, sizeof(msg),
					"Qfvi %s,K6 to Ssba K4,K10,K8,K3  to Qfvi K7,%s",
					qfviCalHF[channel], qfviCalLF[channel]);
		else
			snprintf(msg, sizeof(msg),
					"Qfvi %s to THCTL K39,K34 to Qfvi %s",
					qfvixCalHF[channel], qfvixCalLF[channel]);

		relaysPassed &= testConnection(slot, channel, testIdx++, msg);

		//////////////////////////////////////////////////////////
		// AND THEN ...
		// Open one relay at a time to check for shorted relays

		char thisHF[32];
		char thisLF[32];
		snprintf(thisHF, sizeof(thisHF), "QFVI %s", g_sysPhx ? qfvixCalHF[channel] : qfviCalHF[channel]);
		snprintf(thisLF, sizeof(thisLF), "QFVI %s", g_sysPhx ? qfvixCalLF[channel] : qfviCalLF[channel]);

		qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN,  QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc
		relaysPassed &= testShorted(slot, channel, testIdx++, thisHF);
		qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc

		if (!g_sysPhx) {
			sba->SetCalBusRelay(sbaSlot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_OPEN); // SSBA K4
		relaysPassed &= testShorted(slot, channel, testIdx++, "SSBA K4");
			sba->SetCalBusRelay(sbaSlot, SBA_RELAY_HI_FORCE_CAL,
					SBA_RELAY_CLOSE); // SSBA K4

			sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_ANA1,
					SBA_RELAY_OPEN); // SSBA K8
		relaysPassed &= testShorted(slot, channel, testIdx++, "SSBA K8");
			sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_ANA1,
					SBA_RELAY_CLOSE); // SSBA K8

			sba->SetCalBusRelay(sbaSlot, SBA_RELAY_HI_FORCE_ANA1,
					SBA_RELAY_OPEN); // SSBA K10
		relaysPassed &= testShorted(slot, channel, testIdx++, "SSBA K10");
			sba->SetCalBusRelay(sbaSlot, SBA_RELAY_HI_FORCE_ANA1,
					SBA_RELAY_CLOSE); // SSBA K10

			sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_OPEN); // SSBA K3
		relaysPassed &= testShorted(slot, channel, testIdx++, "SSBA K3");
			sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_CAL,
					SBA_RELAY_CLOSE); // SSBA K3
		} else {
			qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
			qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc
			qfvi->WaitWithSlotWrite(1000 * 5, slot);
			PhxXAdapterUtils::controlXAdapterCalRelays(slot,
					false, // force_hi
					false, // sense_hi
					true, // force_low
					false, // sense_low
					false // guard_hi
			);
			qfvi->WaitWithSlotWrite(1000 * 5, slot);
			qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
			qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc
			qfvi->WaitWithSlotWrite(1000 * 20, slot);
			relaysPassed &= testShorted(slot, channel, testIdx++, "QFVI KB3");
			qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
			qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc
			qfvi->WaitWithSlotWrite(1000 * 5, slot);
			PhxXAdapterUtils::controlXAdapterCalRelays(slot,
					true, // force_hi
					false, // sense_hi
					true, // force_low
					false, // sense_low
					false // guard_hi
			);
			qfvi->WaitWithSlotWrite(1000 * 5, slot);
			qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
			qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc

//			g_pmu->open_relay_analog_bus_lo(slot, g_pmuChan1, 1); //LO_FORCE_ANA1  K39
//			relaysPassed &= testShorted(slot, channel, testIdx++, "THCTL K39");
//			g_pmu->close_relay_analog_bus_lo(slot, g_pmuChan1, 1); //LO_FORCE_ANA1  K39
//
//			g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 1); //HI_FORCE_ANA1  K34
//			relaysPassed &= testShorted(slot, channel, testIdx++, "THCTL K34");
//			g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 1); //HI_FORCE_ANA1  K34
			g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 0x6000); //R_BHF_BLF  K23
			qfvi->WaitWithSlotWrite(1000 * 10, slot);
			relaysPassed &= testShorted(slot, channel, testIdx++, "THCTL K23");
			g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x6000); //R_BHF_BLF  K23

			qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
			qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc
			qfvi->WaitWithSlotWrite(1000 * 5, slot);
			PhxXAdapterUtils::controlXAdapterCalRelays(slot,
					true, // force_hi
					false, // sense_hi
					false, // force_low
					false, // sense_low
					false // guard_hi
			);
			qfvi->WaitWithSlotWrite(1000 * 5, slot);
			qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
			qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc
			qfvi->WaitWithSlotWrite(1000 * 20, slot);
			relaysPassed &= testShorted(slot, channel, testIdx++, "QFVI KB4");
//			PhxXAdapterUtils::controlXAdapterCalRelays(slot,
//					true, // force_hi
//					false, // sense_hi
//					true, // force_low
//					false, // sense_low
//					false // guard_hi
//			);
		}

		// Not testing K7 (can't open K7 without opening K6).

		//////////////////////////////////////////////////////////
		// SSBA K14 grounds the high side
		// Qfvi K1 grounds the low side
		//////////////////////////////////////////////////////////

		if (!g_sysPhx) {
			sba->SetCalBusRelay(sbaSlot, SBA_RELAY_HI_FORCE_CAL,
					SBA_RELAY_CLOSE); // SSBA K4
			sba->SetCalBusRelay(sbaSlot, SBA_RELAY_HI_FORCE_ANA1,
					SBA_RELAY_CLOSE); // SSBA K10
			sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_ANA1,
					SBA_RELAY_CLOSE); // SSBA K8
			sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_OPEN); // SSBA K3
			sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_GND,
					SBA_RELAY_CLOSE); // SSBA K14
		} else {
//			g_pmu->close_relay_analog_bus_lo(slot, g_pmuChan1, 1); // LO_FORCE_ANA1  K39
//			g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 1); // HI_FORCE_ANA1  K34
//			g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x6000); //R_BHF_BLF  K23
			g_pmu->close_relay_analog_bus_lo(slot, g_pmuChan1, 0x20000); // BLF_GND        K27
		}

//		qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
//		qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc
		if (!g_sysPhx)
			qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_METER); // QFVI K6,K7
//		else
//			PhxXAdapterUtils::controlXAdapterCalRelays(slot,
//					true, // force_hi
//					false, // sense_hi
//					false, // force_low
//					false, // sense_low
//					false // guard_hi
//			);

			qfvi->WaitWithSlotWrite(1000 * 10, slot);

		if (!g_sysPhx)
		snprintf(msg, sizeof(msg),
				"Qfvi %s,K6 to Ssba K4,K10,K8,K14 to Qfvi K1,%s",
				qfviCalHF[channel], qfviCalLF[channel]);
		else
			snprintf(msg, sizeof(msg),
					"Qfvi %s to THCTL K39,K34,K27 to Qfvi %s",
					qfvixCalHF[channel], qfvixCalLF[channel]);

		relaysPassed &= testConnection(slot, channel, testIdx++, msg);

		if (!g_sysPhx)
		{
			sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_GND, SBA_RELAY_OPEN); // SSBA K14
		relaysPassed &= testShorted(slot, channel, testIdx++, "SSBA K14");
		}
		else
		{
			g_pmu->open_relay_analog_bus_lo(slot, g_pmuChan1, 0x20000); // BLF_GND        K27
			qfvi->WaitWithSlotWrite(1000 * 10, slot);
			relaysPassed &= testShorted(slot, channel, testIdx++, "THCTL K27");
		}

		qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
		qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc
		qfvi->WaitWithSlotWrite(1000 * 5, slot);

	}

	//////////////////////////////////////////////////////////

	if (!g_sysPhx) {
		qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_METER); // QFVI K6,K7
		sba->SetCalBusRelay(sbaSlot, SBA_RELAY_HI_FORCE_CAL, SBA_RELAY_OPEN); // SSBA K4
		sba->SetCalBusRelay(sbaSlot, SBA_RELAY_HI_FORCE_ANA1, SBA_RELAY_OPEN); // SSBA K10
		sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_ANA1, SBA_RELAY_OPEN); // SSBA K8
		sba->SetCalBusRelay(sbaSlot, SBA_RELAY_LO_FORCE_CAL, SBA_RELAY_OPEN); // SSBA K3
	} else {
//		g_pmu->open_relay_analog_bus_lo(slot, g_pmuChan1, 1); // LO_FORCE_ANA1  K39
//		g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 1); // HI_FORCE_ANA1  K34
		PhxXAdapterUtils::controlXAdapterCalRelays(slot, false);
		g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 0x6000); // R_BHF_BLF K23
	}
	qfvi->WaitWithSlotWrite(1000 * 3, slot);

	// Everything has been turned off but the rails.
	// There is no need to turn them off (takes time to do that)

	overall_result &= relaysPassed;

	return overall_result;

} // end PreTestSafetyChecks()

bool VoltageForceAndMeasureOffset(UINT slot) 
{
	char loggerString[256];
	char statusString[256];
	int        testID;
	double loLimit, hiLimit;
	STI_UNITS  unit;
	bool overall_result = true;

	// Connect all tested channels to internal ground, the backplane (LO side only)
	// the SSBA, and the DMM (LO side only)

	for (int channel = g_firstChannelTested; channel <= g_lastChannelTested; channel++) {
		qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc
		qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
	}
	if (!g_sysPhx)
		qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_METER); // QFVI K6,K7
	else
		PhxXAdapterUtils::controlXAdapterCalRelays(slot,
				true, // force_hi
				false, // sense_hi
				true, // force_low
				false, // sense_low
				false // guard_hi
		);
	qfvi->WaitWithSlotWrite(1000 * 10, slot);

	// connect System DVM (Voltage mode) to the CAL bus with reference to GND.
	//	sba->ConnectDVMVoltage(sbaSlot);                          // SSBA K3,K4,K17,K18 (K20 open)
	g_dcv_meter->ConnectDVMVoltage(slot);
	qfvi->WaitWithSlotWrite(1000 * 10, slot);

	for (int rng = QFVI_RANGE_1V; rng >= QFVI_RANGE_60V; rng--) {
		if (HasUserRequestedReset())
			break;

		QFVI_RANGES measVoltageRange = static_cast<QFVI_RANGES> (rng);
		if ((g_UserSelected_Range != -1) && (g_UserSelected_Range
				!= measVoltageRange)) {
			continue;
		}

		QFVI_RANGES forceVoltageRange =
				(measVoltageRange == QFVI_RANGE_1V) ? QFVI_RANGE_2P5V
						: measVoltageRange;
		double forceRangeMax = qfvi->RangeMaximum(forceVoltageRange);
		double measRangeMax = (measVoltageRange == QFVI_RANGE_1V) ? 1.0
				: forceRangeMax;
		const char *forceRangeName = rangeNames[forceVoltageRange];
		const char *measRangeName = rangeNames[measVoltageRange];

		char title[256];
		snprintf(title, sizeof(title),
				"qfvi: Voltage Force and Measure %s Offset", measRangeName);
		tester->DLogTestTitle(title);

		configVoltmeter(forceRangeMax, VOLTAGE_OFFSET_MEASURE);
		for (int channel = g_firstChannelTested; channel <= g_lastChannelTested; channel++) {
			qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc
			qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
			qfvi->WaitWithSlotWrite(1000 * 5, slot);

			double simVal = 0.0;
			DmmVoltageSamples dmmSamples(slot, channel,
			/* simvalue    */simVal,
			/* dvmRange    */forceRangeMax,
			                 VOLTAGE_OFFSET_MEASURE);
			QfviVMeasSamples qfviMeasSamples(slot, channel,
			/* simvalue    */simVal,
			/* numSamples  */QFVI_VMEAS_SAMPLE_COUNT,
			/* interval    */6e-6);

			// Force 0.0 Volts

			qfvi->SetIClamps(slot, channel, 0.010, -0.010, 0.050);
			qfvi->SetMeasure(slot, channel, QFVI_MODE_VOLTAGE,
					static_cast<float> (measRangeMax));
			qfvi->SetVoltage(slot, channel, 0.0, forceRangeMax,
					QFVI_AMP_METER_COMP_OFF);
			qfvi->GateOn(slot, channel);
			qfvi->WaitWithSlotWrite(1000 * 2, slot);

			dmmSamples.CollectSamples();
			qfviMeasSamples.CollectSamples();
			qfvi->GateOff(slot, channel);

			// Test Voltage force and measure offset.
			// If doing Cal, this is for Cpk analysis; limits are loose

			SetLogger.TargetAndBounds(SYSTEM_DMM_TEST, forceVoltageRange, 0.0);

			SetLogger.TestID(measVoltageRange, 0/*calpointIdx*/,
					QFVI_CALVER_TESTNUM_CALPOINT_DMM);
			snprintf(loggerString, sizeof(loggerString),
					"Force Voltage %s Offset", forceRangeName);
			double systemDmmMeasuredVoltage = dmmSamples.ComputeAverage();
			bool channelPassed = dmmSamples.Datalog(loggerString);

			// Special overload to compute limits when 2 different ranges are being used.

			SetLogger.TargetAndBounds(SELF_TEST, forceVoltageRange,
					measVoltageRange, 0.0);
			// Datalog mean (always), samples (if enabled), and variance (if enabled)

			snprintf(loggerString, sizeof(loggerString),
					"Measure Voltage %s Offset", measRangeName);
			SetLogger.TestID(measVoltageRange, 0/*calpointIdx*/,
					QFVI_CALVER_TESTNUM_CALPOINT_MEAS);
			double qfviMeasuredValue = qfviMeasSamples.ComputeAverage();
			channelPassed &= qfviMeasSamples.Datalog(loggerString);
			overall_result &= channelPassed;

			if (g_doingVerify) {
				SetLogger.TargetAndBounds(MEAS_ERROR_TEST, measVoltageRange,
						0.0);
				SetLogger.TestID(measVoltageRange, 0/*calpointIdx*/,
						QFVI_CALVER_TESTNUM_CALPOINT_ERR);
				snprintf(loggerString, sizeof(loggerString),
						"Measure Voltage %s Offset error ", measRangeName);
				SetLogger.getTestID_Limits_Unit(testID, loLimit, hiLimit, unit);
				overall_result &= tester->DLog(testID, loggerString,
						(qfviMeasuredValue - systemDmmMeasuredVoltage),
						loLimit, hiLimit, unit, "", slot, channel);
			}

			if (g_doingCalibration) {
				// If doing cal, determine and store Voltage force and measure offset cal factors
				if (!channelPassed) {
					systemDmmMeasuredVoltage = 0.0;
					qfviMeasuredValue = 0.0;
				}

				if (measVoltageRange != QFVI_RANGE_1V) {
					g_forceOffset[channel][measVoltageRange]
							= systemDmmMeasuredVoltage;

					// Datalog the calfactors for Cpk analysis

					SetLogger.TargetAndBounds(SYSTEM_DMM_TEST,
							forceVoltageRange, 0.0);
					SetLogger.TestID(forceVoltageRange, 0/*calpointIdx*/,
							QFVI_CALVER_TESTNUM_FORCE_OFFSET);
					snprintf(loggerString, sizeof(loggerString),
							"Force Voltage %s Offset Calfactor", forceRangeName);
					SetLogger.getTestID_Limits_Unit(testID, loLimit, hiLimit,
							unit);
					overall_result &= tester->DLog(testID, loggerString,
							systemDmmMeasuredVoltage, loLimit, hiLimit, unit,
							"", slot, channel);

					// Store the Voltage force offset cal factors

					snprintf(
							statusString,
							sizeof(statusString),
							"qfvi->SetForceOffset function, Force Voltage %s Offset",
							forceRangeName);
					overall_result
							&= CheckStatus(slot, channel, statusString,
									qfvi->SetForceOffset(slot, channel,
											forceVoltageRange,
											systemDmmMeasuredVoltage));
				}

				double measureOffset = qfviMeasuredValue
						- systemDmmMeasuredVoltage;
				g_measureOffset[channel][measVoltageRange] = measureOffset;

				// Datalog the offset calfactors for Cpk analysis

				SetLogger.TargetAndBounds(SYSTEM_DMM_TEST, measVoltageRange,
						0.0);
				SetLogger.TestID(measVoltageRange, 0/*calpointIdx*/,
						QFVI_CALVER_TESTNUM_MEAS_OFFSET);
				snprintf(loggerString, sizeof(loggerString),
						"Measure Voltage %s Offset Calfactor", measRangeName);
				SetLogger.getTestID_Limits_Unit(testID, loLimit, hiLimit, unit);
				overall_result &= tester->DLog(testID, loggerString,
						measureOffset, loLimit, hiLimit, unit, "", slot,
						channel);

				// Store the Voltage measure offset cal factors

				snprintf(
						statusString,
						sizeof(statusString),
						"qfvi->SetMeasureOffset function, Measure Voltage %s Offset",
						measRangeName);
				overall_result &= CheckStatus(slot, channel, statusString,
						qfvi->SetMeasureOffset(slot, channel, measVoltageRange,
								measureOffset));
			} // end if (g_doingCalibration)

			qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc
			qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
			// No "Wait" needed here
			qfvi->WaitWithSlotWrite(1000 * 5, slot);

		} // end for (channel)
	} // end for (rng)
	qfvi->WaitWithSlotWrite(1000 * 10, slot);

	g_dcv_meter->DisconnectDVM(slot);
	qfvi->WaitWithSlotWrite(1000 * 10, slot);
//	for (int channel = 1; channel <= g_lastChannelTested; channel++)
//		qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc

	if (!g_sysPhx)
		qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_METER); // QFVI K6,K7
	else
		PhxXAdapterUtils::controlXAdapterCalRelays(slot, false);
	qfvi->WaitWithSlotWrite(1000 * 5, slot);

	return overall_result;

} // end VoltageForceAndMeasureOffset()

//---------------------------------------------------------------------------------------------------------------------
// GetMeterRangeI
//---------------------------------------------------------------------------------------------------------------------
static DcvMeter::Measure_Range GetMeterRangeI(double range)
{
  DcvMeter::Measure_Range range_current;
	if (range <= 0.0000001) {
		range_current = DcvMeter::DCVM_100_NANO_I;
	} else if (range <= 0.000001) {
		range_current = DcvMeter::DCVM_1_MICRO_I;
	} else if (range <= 0.00001) {
		range_current = DcvMeter::DCVM_10_MICRO_I;
	} else if (range <= 0.0001) {
		range_current = DcvMeter::DCVM_100_MICRO_I;
	} else if (range <= 0.001) {
		range_current = DcvMeter::DCVM_1_MILLI_I;
	} else if (range <= 0.01) {
      range_current = DcvMeter::DCVM_10_MILLI_I;
	} else if (range <= 0.1) {
      range_current = DcvMeter::DCVM_100_MILLI_I;
	} else if (range <= 1.0) {
      range_current = DcvMeter::DCVM_1_I;
	} else {
      range_current = DcvMeter::DCVM_3_I;
  }
  return range_current;
}
;

void SetDmmCurrentRange(double qfviRange, CurrentMeasTest measTest) {
	// SPR 123069
	// Take one measurement to put the DVM on the desired range.
	// This avoids DVM range-changing while the power is on.
	// Changing the DVM range changes the load on the Qfvi
	// from 5 ohms to 0.1 ohms, which causes a current spike.
	// This is a LoResolution (4.5 digit) measurement for speed.
	double dvmRange;
	double dvmResolution;
	ComputeDmmIRange(qfviRange, LoResolution, &dvmRange, &dvmResolution, measTest);
	if (g_CharacterizeIMeas) {
		return;
	}
	double current;
	g_dcv_meter->set_meter_config(DcvMeter::DCVM_CURRENT_DC, GetMeterRangeI(
			dvmRange), DcvMeter::DCVM_FAST_RATE, dvmResolution);
	tester->WaitmSec(10);
	g_dcv_meter->make_meter_measurement(current);

} // end SetDmmCurrentRange()

void ConnectDvmAmmeter(QFVI_CALVER_SSBA_SHUNT_TYPE which_shunt) {

	switch (which_shunt) {

    case QFVI_CALVER_SSBA_SHUNT_200K:

      // disconnect the 20K resistor and connect the 200K resistor

		if (!g_sysPhx) {
			sba->SetPmuCalRelay(sbaSlot, SBA_RELAY_PMU_LO, SBA_RELAY_OPEN);  // SSBA K22
			sba->SetPmuCalRelay(sbaSlot, SBA_RELAY_PMU_HI, SBA_RELAY_CLOSE); // SSBA K21
		} else {
			g_pmu->close_relay_analog_bus_hi(g_slot, g_pmuChan1, 0x90000); // BHF_200K K25
			g_pmu->open_relay_analog_bus_hi(g_slot, g_pmuChan1, 0x70000); // BHF_20K K24
		}

		// connect System DVM (Voltage mode) to the CAL bus

		// ConnectDVMCurrent() does a disconnect internally
		g_dcv_meter->ConnectDVMVoltage(g_slot);
      StiIDriver::WaitmSec(5);
      break;

    case QFVI_CALVER_SSBA_SHUNT_20K:

      // disconnect the 200K resistor and connect the 20K resistor
		if (!g_sysPhx) {
			sba->SetPmuCalRelay(sbaSlot, SBA_RELAY_PMU_HI, SBA_RELAY_OPEN);  // SSBA K21
			sba->SetPmuCalRelay(sbaSlot, SBA_RELAY_PMU_LO, SBA_RELAY_CLOSE); // SSBA K22
		} else {
			g_pmu->open_relay_analog_bus_hi(g_slot, g_pmuChan1, 0x90000); // BHF_200K K25
			g_pmu->close_relay_analog_bus_hi(g_slot, g_pmuChan1, 0x70000); // BHF_20K K24
		}

		// connect System DVM (Voltage mode) to the CAL bus

		// ConnectDVMCurrent() does a disconnect internally
		g_dcv_meter->ConnectDVMVoltage(g_slot);
      StiIDriver::WaitmSec(5);
      break;

    default:

      // disconnect the 200k and 20K resistors
		if (!g_sysPhx) {
			sba->SetPmuCalRelay(sbaSlot, SBA_RELAY_PMU_LO, SBA_RELAY_OPEN); // SSBA K22
			sba->SetPmuCalRelay(sbaSlot, SBA_RELAY_PMU_HI, SBA_RELAY_OPEN); // SSBA K21
		} else {
			g_pmu->open_relay_analog_bus_hi(g_slot, g_pmuChan1, 0x90000); // BHF_200K K25
			g_pmu->open_relay_analog_bus_hi(g_slot, g_pmuChan1, 0x70000); // BHF_20K K24
		}

      // connect System DVM (current mode) to the CAL bus

      // ConnectDVMCurrent() does a disconnect internally
		g_dcv_meter->ConnectDVMCurrent(g_slot);
      StiIDriver::WaitmSec(5);
      break;

  } // end switch (which_shunt)

  g_ssbaShuntConnection = which_shunt;

} // end ConnectDvmAmmeter()


bool CurrentForceAndMeasureOffset(UINT slot) 
{

    using namespace LTXC::THCTL::SEG2::THC;

    char loggerString[256];
	char statusString[256];
	int testID;
	double loLimit, hiLimit;
	STI_UNITS unit;
	bool overall_result = true;
	int lastChannel = (g_sysPhx) ? 8 : 4;

	// This test uses the SSBA relays, shunt resistors, and DMM
	// Connect the Qfvi to the backplane
	// The Qfvi is grounded using the local calbus K1 relay.
	// Not connecting SSBA K14 to avoid cage-to-cage ground offset

	for (int channel = 1; channel <= lastChannel; channel++) {
		qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN,  QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
		qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN,  QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc
	}

	for (int rng = QFVI_RANGE_5A; rng <= QFVI_RANGE_5UA; rng++) {
		if (HasUserRequestedReset())
			break;

		QFVI_RANGES currentRange = static_cast<QFVI_RANGES> (rng);
		if ((g_UserSelected_Range != -1) && (g_UserSelected_Range
				!= currentRange)) {
			continue;
		}

		const char *rangeName = rangeNames[currentRange];
		char title[256];
		snprintf(title, sizeof(title),
				"qfvi: Current Force and Measure %s Offset", rangeName);
		tester->DLogTestTitle(title);

		double irangeMax = qfvi->RangeMaximum(currentRange);

		// SPR 122851 - Cal should not exceed max current (750mA continuous)
		double dmmRange = irangeMax / 10;
		if (dmmRange > 0.750) {
			dmmRange = 0.750;
		}

		// Configure the current-sensing shunt resistors

		QFVI_CALVER_SSBA_SHUNT_TYPE selected_shunt;
		switch (currentRange) {
		case QFVI_RANGE_5UA: // DVM measure V across 200K shunt
			selected_shunt = QFVI_CALVER_SSBA_SHUNT_200K;
			ConnectDvmAmmeter(selected_shunt); // SSBA K3,K4,K17,K18,K21 (K20,K22 open)
			if (g_sysPhx)
			{
				// open THCTL R_BHF_DHI and close O_BHF_DHF - SPR 154857
				PhxXAdapterUtils::PhxWriteReg(TH_DC_DMM, slot < 32? 30 : 62, 2, TH_DC_DMM_R_BHF_DHI_WE | TH_DC_DMM_O_BHF_DHF_WE | TH_DC_DMM_O_BHF_DHF);
				// open THCTL O_MHF_BHF - SPR 154857
				PhxXAdapterUtils::PhxWriteReg(TH_DC_VMTR, slot < 32? 30 : 62, 2, TH_DC_VMTR_O_MHF_BHF_WE);
			}
			qfvi->WaitWithSlotWrite(1000 * 5, slot);
			break;

		case QFVI_RANGE_50UA: // DVM measure V across 20K shunt
			selected_shunt = QFVI_CALVER_SSBA_SHUNT_20K;
			ConnectDvmAmmeter(selected_shunt); // SSBA K3,K4,K17,K18,K22 (K20,K21 open)
			if (g_sysPhx)
			{
				// open THCTL R_BHF_DHI and close O_BHF_DHF - SPR 154857
				PhxXAdapterUtils::PhxWriteReg(TH_DC_DMM, slot < 32? 30 : 62, 2, TH_DC_DMM_R_BHF_DHI_WE | TH_DC_DMM_O_BHF_DHF_WE | TH_DC_DMM_O_BHF_DHF);
				// open THCTL O_MHF_BHF - SPR 154857
				PhxXAdapterUtils::PhxWriteReg(TH_DC_VMTR, slot < 32? 30 : 62, 2, TH_DC_VMTR_O_MHF_BHF_WE);
			}
			qfvi->WaitWithSlotWrite(1000 * 5, slot);
			break;

		default: // DVM measure I (low-impedance DMM)
			selected_shunt = QFVI_CALVER_SSBA_SHUNT_NONE;
			ConnectDvmAmmeter(selected_shunt); // SSBA K3,K4,K17,K20 (K18,K21,K22 open)

			// SPR 132069 - Change DVM range now to avoid hot switching
			SetDmmCurrentRange(dmmRange, CURRENT_OFFSET_MEASURE);
			if (g_sysPhx)
			{
				// open THCTL O_BHF_DHF - SPR 154857
				PhxXAdapterUtils::PhxWriteReg(TH_DC_DMM, slot < 32? 30 : 62, 2, TH_DC_DMM_O_BHF_DHF_WE);
				// open THCTL O_MHF_BHF - SPR 154857
				PhxXAdapterUtils::PhxWriteReg(TH_DC_VMTR, slot < 32? 30 : 62, 2, TH_DC_VMTR_O_MHF_BHF_WE);
			}
			qfvi->WaitWithSlotWrite(1000 * 5, slot);
			break;
		}
		qfvi->WaitWithSlotWrite(1000 * 10, slot);

		if (!g_sysPhx)
			qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_METER); // QFVI K6,K7
		else
			PhxXAdapterUtils::controlXAdapterCalRelays(slot,
					true, // force_hi
					false, // sense_hi
					true, // force_low
					false, // sense_low
					false // guard_hi
			);
		qfvi->WaitWithSlotWrite(1000 * 10, slot);

		configAmmeter(dmmRange, selected_shunt, CURRENT_OFFSET_MEASURE);
		for (int channel = g_firstChannelTested; channel <= g_lastChannelTested; channel++) {
			qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
			qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc
			qfvi->WaitWithSlotWrite(1000 * 5, slot);

			// Force 0.0 Amps on the selected range

			qfvi->SetVClamps(slot, channel, 25.0, -25.0, 60.0);
			qfvi->SetMeasure(slot, channel, QFVI_MODE_CURRENT,
					static_cast<float> (irangeMax));

			// Initialize the structures which will store the samples

			double simVal = 0.0;
			DmmCurrentSamples  dmmSamples(slot, channel,
			/* simvalue      */simVal,
			/* dvmRange      */dmmRange,
			/* shunt         */g_ssbaShuntConnection,
			/* num_samples   */DMM_IMEAS_SAMPLE_COUNT,
			                   CURRENT_OFFSET_MEASURE);
			QfviIMeasSamples qfviMeasSamples(slot, channel,
			/* simvalue      */simVal,
			/* num_samples   */QFVI_IMEAS_SAMPLE_COUNT,
			/* interval      */6.0e-6);

			qfvi->SetCurrent(slot, channel, 0.0, irangeMax,
					QFVI_AMP_METER_COMP_OFF);
			qfvi->GateOn(slot, channel);
			qfvi->WaitWithSlotWrite(1000 * 2, slot);

			// Measure zero with the QFVI's current meter.
			// These samples are only used for statistics, since
			// the Qfvi measure offset was already calibrated.

			qfviMeasSamples.CollectSamples();

			// Measure the test current with the system DMM

			dmmSamples.CollectSamples();
			qfvi->GateOff(slot, channel);

			// Datalog current force offset for Cpk analysis

			SetLogger.TargetAndBounds(SYSTEM_DMM_TEST, currentRange, 0.0);
			SetLogger.TestID(currentRange, 0/*calpointIdx*/,
					QFVI_CALVER_TESTNUM_FORCE_OFFSET);
			snprintf(loggerString, sizeof(loggerString),
					"Force Current %s Offset", rangeName);

			double systemDmmMeasuredCurrent = dmmSamples.ComputeAverage();
			bool channelPassed = dmmSamples.Datalog(loggerString);

			if (g_doingCalibration) {
				// Store current force offset cal factor

				if (!channelPassed)
					systemDmmMeasuredCurrent = 0.0;

				g_forceOffset[channel][currentRange] = systemDmmMeasuredCurrent;
				snprintf(
						statusString,
						sizeof(statusString),
						"qfvi->SetForceOffset function, Force Current %s Offset",
						rangeName);
				overall_result &= CheckStatus(slot, channel, statusString,
						qfvi->SetForceOffset(slot, channel, currentRange,
								systemDmmMeasuredCurrent));

			}

			if (g_UseDVMforImeasOffset) {
				// This section computes the Current Measure offset
				// by subtracting the DMM value from the Qfvi-measured value.
				// Both are already available

				// Test and/or datalog Current Measure Offset (Cal is datalogged for Cpk analysis)

				SetLogger.TargetAndBounds(SELF_TEST, currentRange, 0.0);
				SetLogger.TestID(currentRange, 0/*calpointIdx*/,
						QFVI_CALVER_TESTNUM_MEAS_OFFSET);
				snprintf(loggerString, sizeof(loggerString),
						"Current Measure %s Offset", rangeName);
				double qfviMeasuredValue = qfviMeasSamples.ComputeAverage();
				channelPassed &= qfviMeasSamples.Datalog(loggerString);

				if (g_doingVerify) {
					SetLogger.TargetAndBounds(MEAS_ERROR_TEST, currentRange,
							0.0);
					SetLogger.TestID(currentRange, 0/*calpointIdx*/,
							QFVI_CALVER_TESTNUM_CALPOINT_ERR);
					snprintf(loggerString, sizeof(loggerString),
							"Measure Current %s Offset error", rangeName);
					SetLogger.getTestID_Limits_Unit(testID, loLimit, hiLimit,
							unit);
					overall_result &= tester->DLog(testID, loggerString,
							(qfviMeasuredValue - systemDmmMeasuredCurrent),
							loLimit, hiLimit, unit, "", slot, channel);
				}

				if (g_doingCalibration) {
					if (!channelPassed)
						qfviMeasuredValue = 0.0;

					double measureOffset = qfviMeasuredValue
							- systemDmmMeasuredCurrent;
					g_measureOffset[channel][currentRange] = measureOffset;
					snprintf(
							statusString,
							sizeof(statusString),
							"qfvi->SetMeasureOffset function, Current Measure %s Offset",
							rangeName);
					overall_result &= CheckStatus(slot, channel, statusString,
							qfvi->SetMeasureOffset(slot, channel, currentRange,
									measureOffset));
				}
			} // end if (g_UseDVMforImeasOffset)

			qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN,  QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
			qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN,  QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc
			qfvi->WaitWithSlotWrite(1000 * 10, slot);

		} // end for (channel)

		g_dcv_meter->DisconnectDVM(slot);
		qfvi->WaitWithSlotWrite(1000 * 10, slot);

		// open O_BHF_DHF - SPR 154857
		if (g_sysPhx)
			PhxXAdapterUtils::PhxWriteReg(TH_DC_DMM, slot < 32? 30 : 62, 2, TH_DC_DMM_O_BHF_DHF_WE);

		if (!g_sysPhx)
			qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_METER); // QFVI K6,K7
		else
			PhxXAdapterUtils::controlXAdapterCalRelays(slot, false);
		qfvi->WaitWithSlotWrite(1000 * 10, slot);

	} // end for (currentRange)

	return overall_result;

} // end CurrentForceAndMeasureOffset()


bool CurrentMeasureOffset(UINT slot) 
{
	char loggerString[256];
	char statusString[256];
	bool overall_result = true;
	int lastChannel = (g_sysPhx) ? 8 : 4;

  // The SSBA relays, shunt resistors, and DMM are not used here.
  // Disconnect the Qfvi from the backplane,
  // but keep the internal ground connection.
  // This is to avoid DVM, backplane, and SSBA leakage.

	for (int channel = 1; channel <= lastChannel; channel++) {
		qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
		qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc
	}
	if (!g_sysPhx)
		qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_METER); // QFVI K6,K7
	else
		PhxXAdapterUtils::controlXAdapterCalRelays(slot, false);
	qfvi->WaitWithSlotWrite(1000 * 10, slot);

	for (int rng = QFVI_RANGE_5A; rng <= QFVI_RANGE_5UA; rng++) {
		if (HasUserRequestedReset())
			break;

		QFVI_RANGES currentRange = static_cast<QFVI_RANGES> (rng);
		if ((g_UserSelected_Range != -1) && (g_UserSelected_Range
				!= currentRange)) {
			continue;
		}

		const char *rangeName = rangeNames[currentRange];
		char title[256];
		snprintf(title, sizeof(title), "qfvi: Current Force and Measure %s",
				rangeName);
		tester->DLogTestTitle(title);

		// Force 0.0 Volts on 2.5V range
		// Set clamps at +-20% of range.

		double irangeMax = qfvi->RangeMaximum(currentRange);
		for (int channel = g_firstChannelTested; channel <= g_lastChannelTested; channel++) {
			qfvi->SetIClamps(slot, channel, 0.2 * irangeMax, -0.2 * irangeMax,
					irangeMax);
			qfvi->SetMeasure(slot, channel, QFVI_MODE_CURRENT,
					static_cast<float> (irangeMax));
			qfvi->SetVoltage(slot, channel, 0.0, 2.5, QFVI_AMP_METER_COMP_OFF);
			qfvi->GateOn(slot, channel);
		}
		qfvi->WaitWithSlotWrite(1000 * 20, slot);
		for (int channel = g_firstChannelTested; channel <= g_lastChannelTested; channel++) {

			double simVal = 0.0;
			int numImeasSamples = QFVI_IMEAS_SAMPLE_COUNT;
			QfviIMeasSamples qfviMeasSamples(slot, channel,
			/* simvalue      */simVal,
			/* num_samples   */numImeasSamples,
			/* interval      */6.0e-6);
			qfviMeasSamples.CollectSamples();

			// Test and/or datalog Current Measure Offset (Cal is datalogged for Cpk analysis)

			snprintf(loggerString, sizeof(loggerString),
					"Current Measure %s Offset", rangeName);
			// Compute the limits as if this was a force and DMM measurement,
			// i.e. do not double the tolerance as is done for self test.
			SetLogger.TargetAndBounds(SYSTEM_DMM_TEST, currentRange, 0.0);
			SetLogger.TestID(currentRange, 0/*calpointIdx*/,
					QFVI_CALVER_TESTNUM_MEAS_OFFSET);

			double qfviMeasuredValue = qfviMeasSamples.ComputeAverage();
			bool channelPassed = qfviMeasSamples.Datalog(loggerString);

			if (g_doingCalibration) {
				// Store Current Measure Offset cal factor

				if (!channelPassed)
					qfviMeasuredValue = 0.0;

				double measureOffset = qfviMeasuredValue;
				g_measureOffset[channel][currentRange] = measureOffset;

				snprintf(
						statusString,
						sizeof(statusString),
						"qfvi->SetMeasureOffset function, Current Measure %s Offset",
						rangeName);
				overall_result &= CheckStatus(slot, channel, statusString,
						qfvi->SetMeasureOffset(slot, channel, currentRange,
								measureOffset));
			} // end if(g_doingCalibration)

		} // end for (channel)
	} // end for (currentRange)

	for (int channel = 1; channel <= lastChannel; channel++) {
		qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN,  QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
	}
	qfvi->WaitWithSlotWrite(1000 * 5, slot);

	return overall_result;

} // end CurrentMeasureOffset()


bool VoltageForceAndMeasure(UINT slot) 
{
	char loggerString[256];
	char statusString[256];
	int        testID;
	double loLimit, hiLimit;
	STI_UNITS  unit;
	bool overall_result = true;
//	int lastChannel = (g_sysPhx) ? 8 : 4;

	// Connect all tested channels to internal ground, the backplane (LO side only)
	// the SSBA, and the DMM (LO side only)

	for (int channel = g_firstChannelTested; channel <= g_lastChannelTested; channel++) {
		qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc
		qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
	}
	if (!g_sysPhx)
		qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_METER); // QFVI K6,K7
	else
		PhxXAdapterUtils::controlXAdapterCalRelays(slot,
				true, // force_hi
				false, // sense_hi
				true, // force_low
				false, // sense_low
				false // guard_hi
		);
	qfvi->WaitWithSlotWrite(1000 * 10, slot);

	// connect System DVM (Voltage mode) to the CAL bus with reference to GND.
	//	sba->ConnectDVMVoltage(sbaSlot);                          // SSBA K3,K4,K17,K18 (K20 open)
	g_dcv_meter->ConnectDVMVoltage(slot);
	qfvi->WaitWithSlotWrite(1000 * 10, slot);

	for (int rng = QFVI_RANGE_1V; rng >= QFVI_RANGE_60V; rng--) {
		if (HasUserRequestedReset())
			break;

		QFVI_RANGES measVoltageRange = static_cast<QFVI_RANGES> (rng);
		if ((g_UserSelected_Range != -1) && (g_UserSelected_Range
				!= measVoltageRange)) {
			continue;
		}

		QFVI_RANGES forceVoltageRange =
				(measVoltageRange == QFVI_RANGE_1V) ? QFVI_RANGE_2P5V
						: measVoltageRange;
		double forceRangeMax = qfvi->RangeMaximum(forceVoltageRange);
		double measRangeMax = QfviGetMVRangeValue(measVoltageRange);
		double measRangeHwMax = QfviGetFullScaleMVRangeValue(measVoltageRange);
  double systemDmmMeasuredVoltage;
		const char *forceRangeName = rangeNames[forceVoltageRange];
		const char *measRangeName = rangeNames[measVoltageRange];

		ULONG numVerifyPoints = (measVoltageRange == QFVI_RANGE_60V) ? numVerifyPointsVMeas60V : numVerifyPointsVMeas;
		double *verifyPoints  = (measVoltageRange == QFVI_RANGE_60V) ? verifyPointsVMeas60V : verifyPointsVMeas;

		char title[256];
		snprintf(title, sizeof(title), "qfvi: Voltage Force and Measure %s",
				measRangeName);
		tester->DLogTestTitle(title);

		for (int channel = g_firstChannelTested; channel <= g_lastChannelTested; channel++) {
			qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc
			qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
			qfvi->WaitWithSlotWrite(1000 * 5, slot);

			configVoltmeter(forceRangeMax, VOLTAGE_MEASURE);
			if (g_doingVerify) {
				// If doing Verify, test Voltage force and measure at each verify point

				int prevPolarity = -1; // -1 = unknown
				for (UINT verifyValueIndex = 0; verifyValueIndex
						< numVerifyPoints; verifyValueIndex++) {
					if (HasUserRequestedReset())
						break;

					double vrfpointVolts = measRangeMax
							* verifyPoints[verifyValueIndex];

					double simVal = vrfpointVolts;
					DmmVoltageSamples dmmSamples(slot, channel,
					/* simvalue    */simVal,
					/* dvmRange    */forceRangeMax,
					                 VOLTAGE_MEASURE);
					QfviVMeasSamples qfviMeasSamples(slot, channel,
					/* simvalue    */simVal,
					/* num_samples */QFVI_VMEAS_SAMPLE_COUNT,
					/* interval    */6.0e-6);

					// set rail voltage

					int useNegPolarity = (vrfpointVolts < 0.0); // 1 = negative, 0 = positive
					if ((measVoltageRange == QFVI_RANGE_60V) && (prevPolarity
							!= useNegPolarity)) {
						if (useNegPolarity) {
							qfvi->SetPowerRails(slot, channel, -QFVI_VERIFY_RAIL_VOLTAGE_MAX, 1.0);
						} else {
							qfvi->SetPowerRails(slot, channel, -1.0, QFVI_VERIFY_RAIL_VOLTAGE_MAX);
						}
						qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
						qfvi->WaitForRailsReady(slot, channel);
						prevPolarity = useNegPolarity;
					}

					qfvi->SetIClamps(slot, channel, 0.010, -0.010, 0.050);
					qfvi->SetMeasure(slot, channel, QFVI_MODE_VOLTAGE,
							static_cast<float> (measRangeMax));
					qfvi->SetVoltage(slot, channel, vrfpointVolts,
							forceRangeMax, QFVI_AMP_METER_COMP_OFF);
					qfvi->GateOn(slot, channel);
					qfvi->WaitWithSlotWrite(1000 * 20, slot);

					qfviMeasSamples.CollectSamples();
					if (!g_CharacterizeIMeas) {
						dmmSamples.CollectSamples();
					}

					qfvi->SetVoltage(slot, channel, 0.0, forceRangeMax, QFVI_AMP_METER_COMP_OFF);
					qfvi->GateOff(slot, channel);
					qfvi->WaitWithSlotWrite(1000 * 1, slot);

					// Verify the force voltage

					SetLogger.TargetAndBounds(SYSTEM_DMM_TEST,
																	 forceVoltageRange, vrfpointVolts);
					SetLogger.TestID(measVoltageRange, verifyValueIndex,
					QFVI_CALVER_TESTNUM_CALPOINT_DMM);
					snprintf(loggerString, sizeof(loggerString),
							"Force Voltage %s vrfpoint %d", forceRangeName,
							verifyValueIndex);
					if (g_CharacterizeIMeas) {
						// Assume Force V (DVM measurement) is perfect
						systemDmmMeasuredVoltage = vrfpointVolts;
					} else {
						systemDmmMeasuredVoltage = dmmSamples.ComputeAverage();
						dmmSamples.Datalog(loggerString);
					}

					// Verify the measure voltage

					SetLogger.TargetAndBounds(SELF_TEST, forceVoltageRange,
																	 measVoltageRange, vrfpointVolts);
					SetLogger.TestID(measVoltageRange, verifyValueIndex,
													QFVI_CALVER_TESTNUM_CALPOINT_MEAS);
					snprintf(loggerString, sizeof(loggerString),
							"Measure Voltage %s vrfpoint %d", measRangeName,
							verifyValueIndex);
					double qfviMeasuredValue = qfviMeasSamples.ComputeAverage();
					qfviMeasSamples.Datalog(loggerString);

					// Verify the Measure Voltage Error

					SetLogger.TargetAndBounds(MEAS_ERROR_TEST,
							measVoltageRange, vrfpointVolts);
					SetLogger.TestID(measVoltageRange, verifyValueIndex,
							QFVI_CALVER_TESTNUM_CALPOINT_ERR);
					snprintf(loggerString, sizeof(loggerString),
							"Measure Voltage %s vrfpoint %d error",
							measRangeName, verifyValueIndex);
					SetLogger.getTestID_Limits_Unit(testID, loLimit, hiLimit,
							unit);
					overall_result &= tester->DLog(testID, loggerString,
							(qfviMeasuredValue - systemDmmMeasuredVoltage),
							loLimit, hiLimit, unit, "", slot, channel);
				}

				// Put the rails back in balanced mode (-25V,+25V)
				if (measVoltageRange == QFVI_RANGE_60V) {
					qfvi->SetPowerRails(slot, channel, -QFVI_CAL_RAIL_VOLTAGE_MAX, QFVI_CAL_RAIL_VOLTAGE_MAX);
					qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
					qfvi->WaitForRailsReady(slot, channel);
				}
			} // End doingVerify

			if (g_doingCalibration) {
				double calpointVolts;
				int calpointIndex = 1; // 0 = offset, 1 = positive, 2 = negative
				
				// Determine force and measure Voltage gain cal factors.

				// Positive calpoint

				if (measVoltageRange == QFVI_RANGE_60V)
					calpointVolts = 25.0;

				else
					calpointVolts = (measRangeMax * 0.8);

				double simVal = calpointVolts;
				DmmVoltageSamples PosDmmSamples(slot, channel,
				/* simvalue    */simVal,
				/* dvmRange    */forceRangeMax,
				                 VOLTAGE_MEASURE);
				QfviVMeasSamples PosQfviMeasSamples(slot, channel,
				/* simvalue    */simVal,
				/* num_samples */QFVI_VMEAS_SAMPLE_COUNT,
				/* interval    */6.0e-6);

				qfvi->WaitForPulseReady(slot, channel);

				qfvi->SetIClamps(slot, channel, 0.010, -0.010, 0.050);
				qfvi->SetMeasure(slot, channel, QFVI_MODE_VOLTAGE,
						static_cast<float> (measRangeMax));
				qfvi->SetVoltage(slot, channel, calpointVolts, forceRangeMax,
						QFVI_AMP_METER_COMP_OFF);
				qfvi->GateOn(slot, channel);
				qfvi->WaitWithSlotWrite(1000 * 20, slot);
				PosDmmSamples.CollectSamples();
				PosQfviMeasSamples.CollectSamples();
				qfvi->SetVoltage(slot, channel, 0.0, forceRangeMax,
						QFVI_AMP_METER_COMP_OFF);
				qfvi->WaitWithSlotWrite(1000 * 2, slot);
				qfvi->GateOff(slot, channel);

				// Datalog the Positive Force Voltage calpoint

				SetLogger.TargetAndBounds(SYSTEM_DMM_TEST, forceVoltageRange,
																 calpointVolts);
				SetLogger.TestID(measVoltageRange, calpointIndex,
												QFVI_CALVER_TESTNUM_CALPOINT_DMM);
				snprintf(loggerString, sizeof(loggerString),
						"Force Voltage %s calpoint %d", forceRangeName,
						calpointIndex);
				double systemDmmMeasuredPositiveVoltage =
						PosDmmSamples.ComputeAverage();
				bool channelPassed = PosDmmSamples.Datalog(loggerString);

				// Datalog the Positive Measure Voltage calpoint

				SetLogger.TargetAndBounds(SELF_TEST, forceVoltageRange,
																 measVoltageRange, calpointVolts);
				SetLogger.TestID(measVoltageRange, calpointIndex,
												QFVI_CALVER_TESTNUM_CALPOINT_MEAS);
				snprintf(loggerString, sizeof(loggerString),
						"Measure Voltage %s calpoint %d", measRangeName,
						calpointIndex);
				double qfviMeasuredPositiveValue =
						PosQfviMeasSamples.ComputeAverage();
				channelPassed &= PosQfviMeasSamples.Datalog(loggerString);

				// Negative calpoint

				calpointIndex = 2; // 0 = offset, 1 = positive, 2 = negative

				if (measVoltageRange == QFVI_RANGE_60V)
					calpointVolts = -25.0;

				else
					calpointVolts = -(measRangeMax * 0.8);

				simVal = calpointVolts;
				DmmVoltageSamples NegDmmSamples(slot, channel,
				/* simvalue    */simVal,
				/* dvmRange    */forceRangeMax,
				                 VOLTAGE_MEASURE);
				QfviVMeasSamples NegQfviMeasSamples(slot, channel,
				/* simvalue    */simVal,
				/* num_samples */QFVI_VMEAS_SAMPLE_COUNT,
				/* interval    */6.0e-6);

				qfvi->SetVoltage(slot, channel, calpointVolts, forceRangeMax,
						QFVI_AMP_METER_COMP_OFF);
				qfvi->GateOn(slot, channel);
				qfvi->WaitWithSlotWrite(1000 * 20, slot);
				NegDmmSamples.CollectSamples();
				NegQfviMeasSamples.CollectSamples();
				qfvi->SetVoltage(slot, channel, 0.0, forceRangeMax,
						QFVI_AMP_METER_COMP_OFF);
				qfvi->WaitWithSlotWrite(1000 * 2, slot);
				qfvi->GateOff(slot, channel);

				// Datalog the Negative Force Voltage calpoint

				SetLogger.TargetAndBounds(SYSTEM_DMM_TEST, forceVoltageRange,
						calpointVolts);
				SetLogger.TestID(measVoltageRange, calpointIndex,
												QFVI_CALVER_TESTNUM_CALPOINT_DMM);
				snprintf(loggerString, sizeof(loggerString),
						"Force Voltage %s calpoint %d", forceRangeName,
						calpointIndex);
				double systemDmmMeasuredNegativeVoltage =
						NegDmmSamples.ComputeAverage();
				channelPassed &= NegDmmSamples.Datalog(loggerString);

				// Datalog the Negative Measure Voltage calpoint

				SetLogger.TargetAndBounds(SELF_TEST, forceVoltageRange,
																 measVoltageRange, calpointVolts);
				SetLogger.TestID(measVoltageRange, calpointIndex,
												QFVI_CALVER_TESTNUM_CALPOINT_MEAS);
				snprintf(loggerString, sizeof(loggerString),
						"Measure Voltage %s calpoint %d", measRangeName,
						calpointIndex);
				double qfviMeasuredNegativeValue =
						NegQfviMeasSamples.ComputeAverage();
				channelPassed &= NegQfviMeasSamples.Datalog(loggerString);

				double forceGain;
				if (measVoltageRange == QFVI_RANGE_60V)
					forceGain = (50.0 / (systemDmmMeasuredPositiveVoltage
							- systemDmmMeasuredNegativeVoltage));

				else
					forceGain = ((measRangeMax * 1.6)
							/ (systemDmmMeasuredPositiveVoltage
									- systemDmmMeasuredNegativeVoltage));

				// Datalog Voltage Force Gain

				if (measVoltageRange != QFVI_RANGE_1V) {
					SetLogger.TargetAndBounds(FORCE_GAIN_TEST,
																	 forceVoltageRange, 1.0);
					SetLogger.TestID(measVoltageRange, calpointIndex,
													QFVI_CALVER_TESTNUM_FORCE_GAIN);
					snprintf(loggerString, sizeof(loggerString),
							"Force Voltage %s Gain", forceRangeName);
					SetLogger.getTestID_Limits_Unit(testID, loLimit, hiLimit,
							unit);
					;
					channelPassed &= tester->DLog(testID, loggerString,
							forceGain, loLimit, hiLimit, unit, "", slot,
							channel);
				}

				double measureGain;
				measureGain = ((systemDmmMeasuredPositiveVoltage
						- systemDmmMeasuredNegativeVoltage)
						/ (qfviMeasuredPositiveValue
								- qfviMeasuredNegativeValue));

				// Datalog Voltage Measure Gain

				SetLogger.TargetAndBounds(MEAS_GAIN_TEST, measVoltageRange, 1.0);
				SetLogger.TestID(measVoltageRange, calpointIndex,
												QFVI_CALVER_TESTNUM_MEAS_GAIN);
				snprintf(loggerString, sizeof(loggerString),
						"Measure Voltage %s Gain", measRangeName);
				SetLogger.getTestID_Limits_Unit(testID, loLimit, hiLimit, unit);
				channelPassed &= tester->DLog(testID, loggerString,
						measureGain, loLimit, hiLimit, unit, "", slot, channel);

				// Test the range's force cal factors at +RangeMaximum

				if (measVoltageRange != QFVI_RANGE_1V) {
					// Originally the full range checking  was available only when the
					// FactoryTestMode was enabled. It is all time required now.
					if (1) // SPR127081
					{
						double forceOffset =
								g_forceOffset[channel][measVoltageRange];
						double forceRangeHwMax = QfviGetFullScaleRangeValue(
								(QFVI_RANGES) rng);
						double resolution = ((forceRangeHwMax * 2.0)
								/ (double) 0xFFFF);
						double value = (forceRangeMax - forceOffset)
								* forceGain;
						int count = (int) (value / resolution);
						int dac_count = count + 32768;

						channelPassed &= tester->DLog(QFVI_FULL_RANGE_CHK_ID
								+ rng * 100000, "DAC value for range maximum",
								dac_count, 0, 65535, U_NULL, rangeNames[rng],
								slot, channel);

						value		= (-forceRangeMax - forceOffset) * forceGain;
						count = (int) (value / resolution);
						dac_count	= count + 32768;
					
						channelPassed &= tester->DLog(QFVI_AUTO_INCREMENT_ID,
								"DAC value for range minimum", dac_count, 0,
								65535, U_NULL, rangeNames[rng], slot, channel);
					}

					double forceOffset =
							g_forceOffset[channel][measVoltageRange];
					double calibrationAdjustedValue = ((forceRangeMax)
							- forceOffset) * forceGain;
					SetLogger.TargetAndBounds(FORCE_CALFACTOR_TEST,
							forceVoltageRange, forceRangeMax);
					SetLogger.TestID(forceVoltageRange, 1 /*1=positive*/,
													QFVI_CALVER_TESTNUM_FORCE_CALFACTOR);
					snprintf(loggerString, sizeof(loggerString),
							"Full Scale Force Voltage %s Cal Factor Test",
							forceRangeName);
					SetLogger.getTestID_Limits_Unit(testID, loLimit, hiLimit,
							unit);
					channelPassed &= tester->DLog(testID, loggerString,
							calibrationAdjustedValue, loLimit, hiLimit, unit,
							"", slot, channel);

					// Make sure the maximum converter code will not be exceeded at RangeMaximum
					// Test the range's force cal factors at -RangeMaximum

					calibrationAdjustedValue = ((-forceRangeMax) - forceOffset)
							* forceGain;
					SetLogger.TargetAndBounds(FORCE_CALFACTOR_TEST,
							forceVoltageRange, (-forceRangeMax));
					SetLogger.TestID(forceVoltageRange, 2 /*2=negative*/,
													QFVI_CALVER_TESTNUM_FORCE_CALFACTOR);
					snprintf(loggerString, sizeof(loggerString),
							"Full Scale Force Voltage %s Cal Factor Test",
							forceRangeName);
					SetLogger.getTestID_Limits_Unit(testID, loLimit, hiLimit,
							unit);
					channelPassed &= tester->DLog(testID, loggerString,
							calibrationAdjustedValue, loLimit, hiLimit, unit,
							"", slot, channel);
				}

				// Make sure the minimum converter code will not be exceeded at -RangeMaximum
				// Test the range's measure cal factors at +RangeMaximum

    			// Originally the full range checking  was available only when the
				// FactoryTestMode was enabled. It is all time required now.
				if (1)	// SPR127081
				{
					double measureOffset =
							g_measureOffset[channel][measVoltageRange];
					double measRangeHwMax = QfviGetFullScaleMVRangeValue(
							(QFVI_RANGES) rng);
					double measRangeMax =
							QfviGetMVRangeValue((QFVI_RANGES) rng);
					double resolution = ((measRangeHwMax * 2.0)
							/ (double) 0xFFFF);
					double	value			= (measRangeMax / measureGain) + measureOffset;
					int dac_count = (int) ((value + measRangeHwMax)
							/ resolution);

					channelPassed &= tester->DLog(QFVI_FULL_RANGE_CHK_ID + rng
							* 100000 + 1000 * 3, "ADC value for range maximum",
							dac_count, 1, 65534, U_NULL, rangeNames[rng], slot,
							channel);
					value		= (-measRangeMax / measureGain) + measureOffset;
					dac_count	= int((value + measRangeHwMax) / resolution);

					channelPassed &= tester->DLog(QFVI_AUTO_INCREMENT_ID,
							"ADC value for range minimum", dac_count, 1, 65534,
							U_NULL, rangeNames[rng], slot, channel);
				}
				double measureOffset =
						g_measureOffset[channel][measVoltageRange];
				double calibrationAdjustedValue = ((measRangeHwMax)
						- measureOffset) * measureGain;
				SetLogger.TargetAndBounds(MEAS_CALFACTOR_TEST,
																 measVoltageRange, measRangeHwMax);
				SetLogger.TestID(measVoltageRange, 1 /*1=positive*/,
												QFVI_CALVER_TESTNUM_MEAS_CALFACTOR);
				snprintf(loggerString, sizeof(loggerString),
						"Full Scale Measure Voltage %s Cal Factor Test",
						measRangeName);
				SetLogger.getTestID_Limits_Unit(testID, loLimit, hiLimit, unit);
				channelPassed &= tester->DLog(testID, loggerString,
						calibrationAdjustedValue, loLimit, hiLimit, unit, "",
						slot, channel);

				// Make sure the maximum converter code will not be exceeded at RangeMaximum
				// Test the range's measure cal factors at -RangeMaximum

				calibrationAdjustedValue = ((-measRangeHwMax) - measureOffset)
						* measureGain;
				SetLogger.TargetAndBounds(MEAS_CALFACTOR_TEST,
																 measVoltageRange, -measRangeHwMax);
				SetLogger.TestID(measVoltageRange, 2 /*2=negative*/,
												QFVI_CALVER_TESTNUM_MEAS_CALFACTOR);
				snprintf(loggerString, sizeof(loggerString),
						"Full Scale Measure Voltage %s Cal Factor Test",
						measRangeName);
				SetLogger.getTestID_Limits_Unit(testID, loLimit, hiLimit, unit);
				channelPassed &= tester->DLog(testID, loggerString,
						calibrationAdjustedValue, loLimit, hiLimit, unit, "",
						slot, channel);

				////////////////////////////////////////////////////////
				// Store force and measure Voltage gain cal factors.
				overall_result &= channelPassed;

				if (!channelPassed) {
					forceGain = 1.0;
					measureGain = 1.0;
				}

				if (measVoltageRange != QFVI_RANGE_1V) {
					snprintf(
							statusString,
							sizeof(statusString),
							"qfvi->SetForceGain function, Force Voltage %s Gain",
							forceRangeName);
					overall_result &= CheckStatus(slot, channel, statusString,
							qfvi->SetForceGain(slot, channel,
									forceVoltageRange, forceGain));
				}

				snprintf(
						statusString,
						sizeof(statusString),
						"qfvi->SetMeasureGain function, Measure Voltage %s Gain",
						measRangeName);
				overall_result &= CheckStatus(slot, channel, statusString,
						qfvi->SetMeasureGain(slot, channel, measVoltageRange,
								measureGain));

			} // End g_doingCalibration

			qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc
			qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
			// No "Wait" needed here
			qfvi->WaitWithSlotWrite(1000 * 5, slot);

		} // end for (channel)
	} // end for (rng)
	qfvi->WaitWithSlotWrite(1000 * 10, slot);

	g_dcv_meter->DisconnectDVM(slot);
	qfvi->WaitWithSlotWrite(1000 * 10, slot);

//	for (int channel = 1; channel <= lastChannel; channel++) {
//		qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
//	}
	if (!g_sysPhx)
		qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_METER); // QFVI K6,K7
	else
		PhxXAdapterUtils::controlXAdapterCalRelays(slot, false);
	qfvi->WaitWithSlotWrite(1000 * 10, slot);

	return overall_result;
} // end VoltageForceAndMeasure()

bool CurrentForceAndMeasure(UINT slot) 
{

    using namespace LTXC::THCTL::SEG2::THC;

	char loggerString[256];
	char statusString[256];
	int testID;
	double loLimit, hiLimit;
	STI_UNITS unit;
	bool overall_result = true;
	int lastChannel = (g_sysPhx) ? 8 : 4;

	// The Qfvi is grounded using the local calbus K1 relay.
	// Not connecting SSBA K14 to avoid cage-to-cage ground offset

	for (int channel = 1; channel <= lastChannel; channel++) {
		qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
		qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc
	}
	for (int rng = QFVI_RANGE_5A; rng <= QFVI_RANGE_5UA; rng++) {
		if (HasUserRequestedReset())
			break;

		QFVI_RANGES currentRange = static_cast<QFVI_RANGES> (rng);
		if ((g_UserSelected_Range != -1) && (g_UserSelected_Range
				!= currentRange)) {
			continue;
		}

		const char *rangeName = rangeNames[currentRange];
		char title[128];
		snprintf(title, sizeof(title), "qfvi: Current Force and Measure %s",
				rangeName);
		tester->DLogTestTitle(title);

		// Determine maximum range current.  The 5A range is a special case.
		// 5A cannot be used on the tester backplane (1A max)
		// Calibration of the 5A range is performed at +/- 700mA.
		// Verify      of the 5A range is performed at +/- 750mA.
		// A separate verify routine, using one channel to load another, 
		// self-tests the higher current values without using the tester backplane or the system DMM.

		double maximumRangeCurrent = QfviGetRangeValue(currentRange);
		double measRangeHwMax = QfviGetFullScaleRangeValue(currentRange);

		// SPR 122851 - Verify should not exceed max current (750mA continuous)
		double dmmRange = maximumRangeCurrent;
		if (dmmRange > 0.750) {
			dmmRange = 0.750;
		}

		// Configure the current-sensing shunt resistors

		QFVI_CALVER_SSBA_SHUNT_TYPE selected_shunt;
		switch (currentRange) {
		case QFVI_RANGE_5UA: // DVM measure V across 200K shunt
			selected_shunt = QFVI_CALVER_SSBA_SHUNT_200K;
			ConnectDvmAmmeter(selected_shunt); // SSBA K3,K4,K17,K18,K21 (K20,K22 open)
			if (g_sysPhx)
			{
				// open THCTL R_BHF_DHI and close O_BHF_DHF - SPR 154857
				PhxXAdapterUtils::PhxWriteReg(TH_DC_DMM, slot < 32? 30 : 62, 2, TH_DC_DMM_R_BHF_DHI_WE | TH_DC_DMM_O_BHF_DHF_WE | TH_DC_DMM_O_BHF_DHF);
				// open THCTL O_MHF_BHF - SPR 154857
				PhxXAdapterUtils::PhxWriteReg(TH_DC_VMTR, slot < 32? 30 : 62, 2, TH_DC_VMTR_O_MHF_BHF_WE);
			}
			qfvi->WaitWithSlotWrite(1000 * 5, slot);
			break;

		case QFVI_RANGE_50UA: // DVM measure V across 20K shunt
			selected_shunt = QFVI_CALVER_SSBA_SHUNT_20K;
			ConnectDvmAmmeter(selected_shunt); // SSBA K3,K4,K17,K18,K22 (K20,K21 open)
			if (g_sysPhx)
			{
				// open THCTL R_BHF_DHI and close O_BHF_DHF - SPR 154857
				PhxXAdapterUtils::PhxWriteReg(TH_DC_DMM, slot < 32? 30 : 62, 2, TH_DC_DMM_R_BHF_DHI_WE | TH_DC_DMM_O_BHF_DHF_WE | TH_DC_DMM_O_BHF_DHF);
				// open THCTL O_MHF_BHF - SPR 154857
				PhxXAdapterUtils::PhxWriteReg(TH_DC_VMTR, slot < 32? 30 : 62, 2, TH_DC_VMTR_O_MHF_BHF_WE);
			}
			qfvi->WaitWithSlotWrite(1000 * 5, slot);
			break;

		default: // DVM measure I (low-impedance DMM)
			selected_shunt = QFVI_CALVER_SSBA_SHUNT_NONE;
			ConnectDvmAmmeter(selected_shunt); // SSBA K3,K4,K17,K20 (K18,K21,K22 open)

			// SPR 132069 - Change DVM range now to avoid hot switching
			SetDmmCurrentRange(dmmRange, CURRENT_MEASURE);
			if (g_sysPhx)
			{
				// open THCTL O_BHF_DHF - SPR 154857
				PhxXAdapterUtils::PhxWriteReg(TH_DC_DMM, slot < 32? 30 : 62, 2, TH_DC_DMM_O_BHF_DHF_WE);
				// open THCTL O_MHF_BHF - SPR 154857
				PhxXAdapterUtils::PhxWriteReg(TH_DC_VMTR, slot < 32? 30 : 62, 2, TH_DC_VMTR_O_MHF_BHF_WE);
			}
			qfvi->WaitWithSlotWrite(1000 * 5, slot);
			break;
		}
		qfvi->WaitWithSlotWrite(1000 * 10, slot);

		if (!g_sysPhx)
			qfvi->SetRelays(slot, 1, QFVI_RELAY_CLOSE, QFVI_RELAY_METER); // QFVI K6,K7
		else
			PhxXAdapterUtils::controlXAdapterCalRelays(slot,
					true, // force_hi
					false, // sense_hi
					true, // force_low
					false, // sense_low
					false // guard_hi
			);
		qfvi->WaitWithSlotWrite(1000 * 10, slot);

		// Tell the driver what values we are about to use.
		// Note: The driver applies ~9V offset to each DAC (ask for +-10V, get +-19V)

		// Meter has 0.1 Ohm internal shunt on 1A range,
		// and 5.0 Ohm internal shunt on 100mA range
		// backplane and DVM wiring adds 2.9 ohms or more.

		// SPR 123547 - Now using 10V range, 8.25V rails and Vclamp,
		// computed based on 3 to 11 ohms total resistance, as follows:
		//
		// At 3 ohms, worst case is 250mA (= low end of continuous zone),
		// which limits the rail setting to 8.25V:
		//   outputV = 250mA*3 = 0.75V
		//   maximum deltaV = 7.5V
		//   rails = (outputV + deltaV) = (0.75 + 7.5) = 8.25V
		// Worst case (high resistance backplane) occurs when deltaV = 0,
		//   outputV = railV = 8.25V
		//   8.25V/750mA = 11 ohms
		// Full scale on 5A range:
		//   outputV=750mA*3 = 2.25V, deltaV = 6V
		//   outputV=750mA*11 = 8.25V, deltaV = 0V

		QFVI_RANGES voltageRange = QFVI_RANGE_10V;
		double voltageRangeMax = qfvi->RangeMaximum(voltageRange);
		double voltageClamp    = 8.25; // Volts
		double voltageRails    = 8.25; // Volts

		ULONG numVerifyPoints = (currentRange == QFVI_RANGE_5A) ? numVerifyPointsIMeas5A : numVerifyPointsIMeas;
		double *verifyPoints  = (currentRange == QFVI_RANGE_5A) ? verifyPointsIMeas5A : verifyPointsIMeas;

		// This loop sets the rails for all channels, in balanced mode
		// including the ones that are not being tested.

		configAmmeter(dmmRange, selected_shunt, CURRENT_MEASURE);
		for (int railChan = 1; railChan <= lastChannel; railChan++) {
			qfvi->GateOff(slot, railChan);
			qfvi->SetVClamps(slot, railChan, voltageClamp, -voltageRangeMax,
					voltageRangeMax);
			qfvi->SetCurrent(slot, railChan, 0.0, maximumRangeCurrent,
					QFVI_AMP_METER_COMP_OFF);
			qfvi->SetPowerRails(slot, railChan, -voltageRails, voltageRails);
		}
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
		for (int railChan = 1; railChan <= lastChannel; railChan++) {
			qfvi->WaitForRailsReady(slot, railChan);
		}
		qfvi->WaitWithSlotWrite(1000 * rail_setup, slot);

		for (int channel = g_firstChannelTested; channel <= g_lastChannelTested; channel++) {

			qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE,
					QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
			qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE,
					QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc
			qfvi->WaitWithSlotWrite(1000 * 5, slot);

			if (g_doingVerify) {

				// If doing Verify, test current force and measure at non-0 values.

				// SPR 122851 - Verify should not exceed max current (750mA continuous)
				double verifyRangeMax = maximumRangeCurrent;
				double maxAcceptableCurrent = g_sysPhx ? 0.5 : 0.75;
				if (verifyRangeMax > maxAcceptableCurrent) {
					verifyRangeMax = maxAcceptableCurrent;
				}

				for (UINT verifyValueIndex = 0; verifyValueIndex
						< numVerifyPoints; verifyValueIndex++) {
					if (HasUserRequestedReset())
						break;

					double calPointCurrent = verifyRangeMax
							* verifyPoints[verifyValueIndex];

					double simVal = calPointCurrent;
					DmmCurrentSamples dmmSamples(slot, channel,
					/* simvalue      */calPointCurrent,
					/* dvmRange      */dmmRange,
					/* shunt         */g_ssbaShuntConnection,
					/* num_samples   */DMM_IMEAS_SAMPLE_COUNT,
	                                   CURRENT_MEASURE);
					int numQfviSamples = QFVI_IMEAS_SAMPLE_COUNT;
					QfviIMeasSamples qfviMeasSamples(slot, channel,
					/* simvalue      */simVal,
					/* num_samples   */numQfviSamples,
					/* interval      */6.0e-6);

					// Force the test current

					qfvi->SetMeasure(slot, channel, QFVI_MODE_CURRENT,
							static_cast<float> (maximumRangeCurrent));
					qfvi->SetCurrent(slot, channel, calPointCurrent,
							maximumRangeCurrent, QFVI_AMP_METER_COMP_OFF);
					qfvi->WaitForPulseReady(slot, channel); // SPR 149411
					qfvi->GateOn(slot, channel);
					qfvi->WaitWithSlotWrite(1000 * 10, slot);

					// Measure the test current with the QFVI's current meter

					qfviMeasSamples.CollectSamples();

					// Measure the test current with the system DMM

#ifndef   SKIP_COLLECTING_DVM_SAMPLES
					// Lew debug: skips Force side measurement at verify (too slow)
					dmmSamples.CollectSamples();
#endif /* SKIP_COLLECTING_DVM_SAMPLES */

		#ifdef BREAK_AT_SAMPLE
					// Lew debug: breakpoint to check for noise
					if (BREAK_AT_SAMPLE == verifyValueIndex)
					{
						char tmpmsg[512];
						snprintf(tmpmsg, sizeof(tmpmsg), "Breakpoint: qfvi channel %d forcing %g on the %s",
							channel, calPointCurrent, rangeName);
						//BreakInTest::create()->now(tmpmsg);
						DCV::GenericDlog::Breakpoint(tmpmsg);
					}
		#endif

					qfvi->GateOff(slot, channel);
					qfvi->WaitWithSlotWrite(100, slot);

					// Test the forced current value

					SetLogger.TargetAndBounds(SYSTEM_DMM_TEST, currentRange,
							calPointCurrent);
					SetLogger.TestID(currentRange, verifyValueIndex,
							QFVI_CALVER_TESTNUM_CALPOINT_DMM);
					snprintf(loggerString, sizeof(loggerString),
							"Force Current %s vrfpoint %d", rangeName,
							verifyValueIndex);

					double systemDmmMeasuredCurrent;
					if (g_CharacterizeIMeas) {
						// Assume Force I (DVM measurement) is perfect
						systemDmmMeasuredCurrent = calPointCurrent;
					} else {
						systemDmmMeasuredCurrent = dmmSamples.ComputeAverage();
						dmmSamples.Datalog(loggerString);
					}

					// Test the absolute QFVI-measured current value

					SetLogger.TargetAndBounds(SELF_TEST, currentRange,
							calPointCurrent);
					SetLogger.TestID(currentRange, verifyValueIndex,
							QFVI_CALVER_TESTNUM_CALPOINT_MEAS);
					snprintf(loggerString, sizeof(loggerString),
							"Measure Current %s vrfpoint %d", rangeName,
							verifyValueIndex);
					double qfviMeasuredValue = qfviMeasSamples.ComputeAverage();
					overall_result &= qfviMeasSamples.Datalog(loggerString);

					// Test the difference between the QFVI-measured current value and the system DMM-measured current value

					SetLogger.TargetAndBounds(MEAS_ERROR_TEST, currentRange,
							calPointCurrent);
					SetLogger.TestID(currentRange, verifyValueIndex,
							QFVI_CALVER_TESTNUM_CALPOINT_ERR);
					snprintf(loggerString, sizeof(loggerString),
							"Measure Current %s vrfpoint %d error", rangeName,
							verifyValueIndex);
					SetLogger.getTestID_Limits_Unit(testID, loLimit, hiLimit,
							unit);
					overall_result &= tester->DLog(testID, loggerString,
							(qfviMeasuredValue - systemDmmMeasuredCurrent),
							loLimit, hiLimit, unit, "", slot, channel);

				} // End for(int verifyValueIndex ...
			} // End doingVerify

			if (g_doingCalibration) {
				// If doing Calibration, determine force and measure current gain cal factors.
				// Force 80% of maximum range current

				// SPR 122851 - Cal is limited to 700mA max
				double calPointCurrent = maximumRangeCurrent * 0.8;
				double maxAcceptableCurrent = g_sysPhx ? 0.5 : 0.7;
				if (calPointCurrent > maxAcceptableCurrent) {
					calPointCurrent = maxAcceptableCurrent;
				}

				double simVal = calPointCurrent;
				DmmCurrentSamples  PosDmmSamples(slot, channel,
				/* simvalue      */simVal,
				/* dmmRangeValue */dmmRange,
				/* shunt         */g_ssbaShuntConnection,
				/* num_samples   */DMM_IMEAS_SAMPLE_COUNT,
                                   CURRENT_MEASURE);
				int numQfviSamples = QFVI_IMEAS_SAMPLE_COUNT;
				QfviIMeasSamples PosQfviMeasSamples(slot, channel,
				/* simvalue      */simVal,
				/* num_samples   */numQfviSamples,
				/* interval      */6.0e-6);

				qfvi->SetMeasure(slot, channel, QFVI_MODE_CURRENT,
						static_cast<float> (maximumRangeCurrent));
				qfvi->SetCurrent(slot, channel, calPointCurrent,
						maximumRangeCurrent, QFVI_AMP_METER_COMP_OFF);
				qfvi->WaitForPulseReady(slot, channel);
				qfvi->GateOn(slot, channel);
				qfvi->WaitWithSlotWrite(1000 * 15, slot);

				// Measure the positive test current with the QFVI's current meter

				PosQfviMeasSamples.CollectSamples();

				// Measure the positive test current with the system DMM

				PosDmmSamples.CollectSamples();
				qfvi->GateOff(slot, channel);
				qfvi->WaitWithSlotWrite(1000 * 1, slot);

				simVal = -calPointCurrent;
				DmmCurrentSamples  NegDmmSamples(slot, channel,
				/* simvalue      */simVal,
				/* dmmRangeValue */dmmRange,
				/* shunt         */g_ssbaShuntConnection,
				/* num_samples   */DMM_IMEAS_SAMPLE_COUNT,
                                   CURRENT_MEASURE);
				QfviIMeasSamples NegQfviMeasSamples(slot, channel,
				/* simvalue      */simVal,
				/* num_samples   */numQfviSamples,
				/* interval      */6.0e-6);

				// Force -80% of maximum range current

				qfvi->SetCurrent(slot, channel, -calPointCurrent,
						maximumRangeCurrent, QFVI_AMP_METER_COMP_OFF);
				// SPR 135775 - Add WaitForPulseReady() to prevent self-shutdown after GateOn()
				qfvi->WaitForPulseReady(slot, channel);
				qfvi->GateOn(slot, channel);
				qfvi->WaitWithSlotWrite(1000 * 15, slot);

				// Measure the negative test current with the QFVI's current meter

				NegQfviMeasSamples.CollectSamples();

				// Measure the negative test current with the system DMM

				NegDmmSamples.CollectSamples();
				qfvi->GateOff(slot, channel);
				qfvi->WaitWithSlotWrite(1000 * 1, slot);

				qfvi->SetCurrent(slot, channel, 0.0, maximumRangeCurrent, QFVI_AMP_METER_COMP_OFF);

				// Datalog Force Current positive cal point

				SetLogger.TargetAndBounds(SYSTEM_DMM_TEST, currentRange,
						calPointCurrent);
				SetLogger.TestID(currentRange, 1 /*1=positive*/,
						QFVI_CALVER_TESTNUM_CALPOINT_DMM);
				snprintf(loggerString, sizeof(loggerString),
						"Force Current %s calpoint %d", rangeName, 1);
				double systemDmmMeasuredPositiveCurrent =
						PosDmmSamples.ComputeAverage();
				bool channelPassed = PosDmmSamples.Datalog(loggerString);

				// Datalog Measure Current positive cal point

				SetLogger.TargetAndBounds(SELF_TEST, currentRange,
						calPointCurrent);
				SetLogger.TestID(currentRange, 1 /*1=positive*/,
						QFVI_CALVER_TESTNUM_CALPOINT_MEAS);
				snprintf(loggerString, sizeof(loggerString),
						"Measure Current %s calpoint %d", rangeName, 1);
				double qfviMeasuredPositiveValue =
						PosQfviMeasSamples.ComputeAverage();
				channelPassed &= PosQfviMeasSamples.Datalog(loggerString);

				// Datalog Force Current negative cal point

				SetLogger.TargetAndBounds(SYSTEM_DMM_TEST, currentRange,
						-calPointCurrent);
				SetLogger.TestID(currentRange, 2 /*2=negative*/,
						QFVI_CALVER_TESTNUM_CALPOINT_DMM);
				snprintf(loggerString, sizeof(loggerString),
						"Force Current %s calpoint %d", rangeName, 2);
				double systemDmmMeasuredNegativeCurrent =
						NegDmmSamples.ComputeAverage();
				channelPassed &= NegDmmSamples.Datalog(loggerString);

				// Datalog Measure Current negative cal point

				SetLogger.TargetAndBounds(SELF_TEST, currentRange,
						-calPointCurrent);
				SetLogger.TestID(currentRange, 2 /*2=negative*/,
						QFVI_CALVER_TESTNUM_CALPOINT_MEAS);
				snprintf(loggerString, sizeof(loggerString),
						"Measure Current %s calpoint %d", rangeName, 2);
				double qfviMeasuredNegativeValue =
						NegQfviMeasSamples.ComputeAverage();
				channelPassed &= NegQfviMeasSamples.Datalog(loggerString);

				// Compute the force and measure Current gains

				double forceGain;
				forceGain = ((2.0 * calPointCurrent)
						/ (systemDmmMeasuredPositiveCurrent
								- systemDmmMeasuredNegativeCurrent));
				double measureGain;
				measureGain = ((systemDmmMeasuredPositiveCurrent
						- systemDmmMeasuredNegativeCurrent)
						/ (qfviMeasuredPositiveValue
								- qfviMeasuredNegativeValue));

				// Datalog the Force gain

				SetLogger.TargetAndBounds(FORCE_GAIN_TEST, currentRange, 1.0);
				SetLogger.TestID(currentRange, 0,
						QFVI_CALVER_TESTNUM_FORCE_GAIN);
				snprintf(loggerString, sizeof(loggerString),
						"Force Current %s Gain", rangeName);
				SetLogger.getTestID_Limits_Unit(testID, loLimit, hiLimit, unit);
				channelPassed &= tester->DLog(testID, loggerString, forceGain,
						loLimit, hiLimit, unit, "", slot, channel);

				// Datalog the Measure Gain

				SetLogger.TargetAndBounds(MEAS_GAIN_TEST, currentRange, 1.0);
				SetLogger.TestID(currentRange, 0, QFVI_CALVER_TESTNUM_MEAS_GAIN);
				snprintf(loggerString, sizeof(loggerString),
						"Measure Current %s Gain", rangeName);
				SetLogger.getTestID_Limits_Unit(testID, loLimit, hiLimit, unit);
				channelPassed &= tester->DLog(testID, loggerString,
						measureGain, loLimit, hiLimit, unit, "", slot, channel);

				// Test the range's force cal factors at +RangeMaximum

    			// Originally the full range checking  was available only when the
				// FactoryTestMode was enabled. It is all time required now.
				if (1)	// SPR127081
				{
					double	maxCurrent		= QfviGetRangeValue(currentRange);
					double	forceOffset		= g_forceOffset[channel][currentRange];
					double forceRangeHwMax = QfviGetFullScaleRangeValue(
							(QFVI_RANGES) rng);
					double resolution = ((forceRangeHwMax * 2.0)
							/ (double) 0xFFFF);
					double	value			= (maxCurrent - forceOffset) * forceGain;
					int count = (int) (value / resolution);
					int		dac_count		= count + 32768;
					
					channelPassed &= tester->DLog(QFVI_FULL_RANGE_CHK_ID + rng
							* 100000, "DAC value for range maximum", dac_count,
							0, 65535, U_NULL, rangeNames[rng], slot, channel);

					value		= (-maxCurrent - forceOffset) * forceGain;
					count = (int) (value / resolution);
					dac_count	= count + 32768;
					
					channelPassed &= tester->DLog(QFVI_AUTO_INCREMENT_ID,
							"DAC value for range minimum", dac_count, 0, 65535,
							U_NULL, rangeNames[rng], slot, channel);
				
					double measureOffset =
							g_measureOffset[channel][currentRange];

					value = -(maxCurrent / measureGain + measureOffset)
							+ forceRangeHwMax;
					dac_count = (int) (value / resolution);

					channelPassed &= tester->DLog(QFVI_AUTO_INCREMENT_ID,
							"ADC value for range maximum", dac_count, 1, 65534,
							U_NULL, rangeNames[rng], slot, channel);

					value = -(-maxCurrent / measureGain + measureOffset)
							+ forceRangeHwMax;
					dac_count = (int) (value / resolution);

					channelPassed &= tester->DLog(QFVI_AUTO_INCREMENT_ID,
							"ADC value for range minimum", dac_count, 1, 65534,
							U_NULL, rangeNames[rng], slot, channel);
				}

				double forceOffset = g_forceOffset[channel][currentRange];
				double calibrationAdjustedValue = ((maximumRangeCurrent)
						- forceOffset) * forceGain;
				SetLogger.TargetAndBounds(FORCE_CALFACTOR_TEST, currentRange,
						maximumRangeCurrent);
				SetLogger.TestID(currentRange, 1 /*1=positive*/,
						QFVI_CALVER_TESTNUM_FORCE_CALFACTOR);
				snprintf(loggerString, sizeof(loggerString),
						"Full Scale Force Current %s Cal Factor Test",
						rangeName);
				SetLogger.getTestID_Limits_Unit(testID, loLimit, hiLimit, unit);
				channelPassed &= tester->DLog(testID, loggerString,
						calibrationAdjustedValue, loLimit, hiLimit, unit, "",
						slot, channel);

				// Test the range's force cal factors at -RangeMaximum

				calibrationAdjustedValue = ((-maximumRangeCurrent)
						- forceOffset) * forceGain;
				SetLogger.TargetAndBounds(FORCE_CALFACTOR_TEST, currentRange,
						-maximumRangeCurrent);
				SetLogger.TestID(currentRange, 2 /*2=negative*/,
						QFVI_CALVER_TESTNUM_FORCE_CALFACTOR);
				snprintf(loggerString, sizeof(loggerString),
						"Full Scale Force Current %s Cal Factor Test",
						rangeName);
				SetLogger.getTestID_Limits_Unit(testID, loLimit, hiLimit, unit);
				channelPassed &= tester->DLog(testID, loggerString,
						calibrationAdjustedValue, loLimit, hiLimit, unit, "",
						slot, channel);

				// Test the range's measure cal factors at +Hardware full scale

				double measureOffset = g_measureOffset[channel][currentRange];
				calibrationAdjustedValue = ((measRangeHwMax) - measureOffset)
						* measureGain;
				SetLogger.TargetAndBounds(MEAS_CALFACTOR_TEST, currentRange,
						measRangeHwMax);
				SetLogger.TestID(currentRange, 1 /*1=positive*/,
						QFVI_CALVER_TESTNUM_MEAS_CALFACTOR);
				snprintf(loggerString, sizeof(loggerString),
						"Full Scale Measure Current %s Cal Factor Test",
						rangeName);
				SetLogger.getTestID_Limits_Unit(testID, loLimit, hiLimit, unit);
				channelPassed &= tester->DLog(testID, loggerString,
						calibrationAdjustedValue, loLimit, hiLimit, unit, "",
						slot, channel);

				// Test the range's measure cal factors at -Hardware full scale

				calibrationAdjustedValue = ((-measRangeHwMax) - measureOffset)
						* measureGain;
				SetLogger.TargetAndBounds(MEAS_CALFACTOR_TEST, currentRange,
						-measRangeHwMax);
				SetLogger.TestID(currentRange, 2 /*2=negative*/,
						QFVI_CALVER_TESTNUM_MEAS_CALFACTOR);
				snprintf(loggerString, sizeof(loggerString),
						"Full Scale Measure Current %s Cal Factor Test",
						rangeName);
				SetLogger.getTestID_Limits_Unit(testID, loLimit, hiLimit, unit);
				channelPassed &= tester->DLog(testID, loggerString,
						calibrationAdjustedValue, loLimit, hiLimit, unit, "",
						slot, channel);

				overall_result &= channelPassed;
				// Store force and measure Current gain cal factors.
				if (!channelPassed) {
					forceGain = measureGain = 1.0;
				}

				snprintf(statusString, sizeof(statusString),
						"qfvi->SetForceGain function, Current Force %s Gain",
						rangeName);
				overall_result &= CheckStatus(slot, channel, statusString,
						qfvi->SetForceGain(slot, channel, currentRange,
								forceGain));
				snprintf(
						statusString,
						sizeof(statusString),
						"qfvi->SetMeasureGain function, Current Measure %s Gain",
						rangeName);
				overall_result &= CheckStatus(slot, channel, statusString,
						qfvi->SetMeasureGain(slot, channel, currentRange,
								measureGain));

			} // End g_doingCalibration

			qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN,
					QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
			qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN,
					QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc
			qfvi->WaitWithSlotWrite(1000 * 10, slot);

		} // end for (channel)

		// open THCTL O_BHF_DHF - SPR 154857
		if (g_sysPhx)
			PhxXAdapterUtils::PhxWriteReg(TH_DC_DMM, slot < 32? 30 : 62, 2, TH_DC_DMM_O_BHF_DHF_WE);

		g_dcv_meter->DisconnectDVM(slot);
		qfvi->WaitWithSlotWrite(1000 * 10, slot);

		if (!g_sysPhx)
			qfvi->SetRelays(slot, 1, QFVI_RELAY_OPEN, QFVI_RELAY_METER); // QFVI K6,K7
		else
			PhxXAdapterUtils::controlXAdapterCalRelays(slot, false);
		qfvi->WaitWithSlotWrite(1000 * 10, slot);

	} // end for (currentRange)

	return overall_result;

} // end CurrentForceAndMeasure()

bool Current2P5_ForceAndMeasure(UINT slot)
{
	int test_channel;
	int load_channelA, load_channelB, load_channelC, load_channelD;

	char loggerString[256];

	double vforce = 1.0;
	double vrange = 10.0;
	double iforce = 0.0;
	double irange = 5.0;
	double iforceExp = 0;

	int soak_time = 1000;
	int samples = 100;
	double vrfPoints[] = { 2.5, -2.5, 3.0, -3.0 };

	bool overall_result = true;

	tester->DLogTestTitle("qfvi: 2.5A Continuous Current Force and Measure");

	StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

	// Initialize board
	qfvi-> BoardInit(slot);
	for (int i = 1 ; i <= 8 ; i++)
	{
		qfvi->SetRelays(slot, i, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);
		qfvi->SetRelays(slot, i, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L);
		qfvi-> SetBandWidth(slot, i, 5000.0, 0.0); // Set BW to 5K, CC to 0
	    qfvi-> SetCurrent(slot, i, 0.0, irange, QFVI_AMP_METER_COMP_OFF);
	}
	qfvi->WaitWithSlotWrite( 5 * 1000, slot );

	for (test_channel = g_firstChannelTested; test_channel <= g_lastChannelTested; test_channel++)
	{
		if (HasUserRequestedReset())
			break;

		if (test_channel == 1 || test_channel == 2 || test_channel == 5 || test_channel == 6)
		{
			load_channelA = 3;
			load_channelB = 4;
			load_channelC = 7;
			load_channelD = 8;
		}
		else if (test_channel == 3 || test_channel == 4 || test_channel == 7 || test_channel == 8)
		{
			load_channelA = 1;
			load_channelB = 2;
			load_channelC = 5;
			load_channelD = 6;
		}

		/* Connect the Test channel and the load channels together */
		qfvi->SetRelays(slot, test_channel,  QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
		qfvi->SetRelays(slot, test_channel,  QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->SetRelays(slot, load_channelA, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
		qfvi->SetRelays(slot, load_channelA, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->SetRelays(slot, load_channelB, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
		qfvi->SetRelays(slot, load_channelB, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->SetRelays(slot, load_channelC, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
		qfvi->SetRelays(slot, load_channelC, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->SetRelays(slot, load_channelD, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
		qfvi->SetRelays(slot, load_channelD, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->WaitWithSlotWrite( 5 * 1000, slot );

		// gate off all channels
		qfvi-> GateOff(slot, test_channel, QFVI_GATEOFF_LOW_Z);
		qfvi-> GateOff(slot, load_channelA, QFVI_GATEOFF_HIGH_Z);
		qfvi-> GateOff(slot, load_channelB, QFVI_GATEOFF_HIGH_Z);
		qfvi-> GateOff(slot, load_channelC, QFVI_GATEOFF_HIGH_Z);
		qfvi-> GateOff(slot, load_channelD, QFVI_GATEOFF_HIGH_Z);
		qfvi->WaitWithSlotWrite( 15 * 1000, slot );

		//*******************************************************************//
		//*                                                                 *//
		//* Test FV = 0V at +/- 2.5A continuous mode and wait 1S after      *//
		//* GateOn to ensure it's in continuous mode.                       *//
		//*                                                                 *//
		//*******************************************************************//

		for (int ptIdx = 0; ptIdx <= 1; ptIdx++)
		{
			iforceExp = vrfPoints[ptIdx];
			iforce = -iforceExp/4;
			vforce = iforceExp > 0 ? 1.0 : -1.0;

			qfvi-> SetVoltage(slot, test_channel, vforce, vrange, QFVI_AMP_METER_COMP_OFF, TRUE);
			qfvi-> SetCurrent(slot, load_channelA, iforce, irange, QFVI_AMP_METER_COMP_OFF);
			qfvi-> SetCurrent(slot, load_channelB, iforce, irange, QFVI_AMP_METER_COMP_OFF);
			qfvi-> SetCurrent(slot, load_channelC, iforce, irange, QFVI_AMP_METER_COMP_OFF);
			qfvi-> SetCurrent(slot, load_channelD, iforce, irange, QFVI_AMP_METER_COMP_OFF);

			qfvi-> SetIClamps(slot, test_channel, irange, -irange, irange);
			qfvi-> SetVClamps(slot, load_channelA, 6.0, -6.0, vrange);
			qfvi-> SetVClamps(slot, load_channelB, 6.0, -6.0, vrange);
			qfvi-> SetVClamps(slot, load_channelC, 6.0, -6.0, vrange);
			qfvi-> SetVClamps(slot, load_channelD, 6.0, -6.0, vrange);
			qfvi-> WaitForRailsReady(slot, test_channel);
			qfvi-> WaitForRailsReady(slot, load_channelA);
			qfvi-> WaitForRailsReady(slot, load_channelB);
			qfvi-> WaitForRailsReady(slot, load_channelC);
			qfvi-> WaitForRailsReady(slot, load_channelD);

			qfvi->WaitForPulseReady(slot, test_channel);
			qfvi->WaitForPulseReady(slot, load_channelA);
			qfvi->WaitForPulseReady(slot, load_channelB);
			qfvi->WaitForPulseReady(slot, load_channelC);
			qfvi->WaitForPulseReady(slot, load_channelD);

			qfvi-> GateOn(slot, test_channel);
			qfvi-> GateOn(slot, load_channelA);
			qfvi-> GateOn(slot, load_channelB);
			qfvi-> GateOn(slot, load_channelC);
			qfvi-> GateOn(slot, load_channelD);
			hdwDelay(soak_time * 1000);

			//**** Set test channel to measure voltage
			qfvi-> SetMeasure(slot, test_channel, QFVI_MODE_VOLTAGE, vrange);
			hdwDelay(100);

			double simVal = vforce;
			QfviVMeasSamples qfviVMeasSamples(slot, test_channel,
					/* simvalue      */simVal,
					/* num_samples   */samples,
					/* interval      */6.0e-6);

			// Measure the test voltage with the QFVI's voltmeter

			qfviVMeasSamples.CollectSamples();

			SetLogger.TargetAndBounds(SELF_TEST, QFVI_RANGE_10V, vforce);
			SetLogger.TestID(0, ptIdx, QFVI_CALVER_TESTNUM_CALPOINT_MEAS);
			snprintf(loggerString, sizeof(loggerString),
					"Measure Voltage at %3.1fV", vforce);
			overall_result &= qfviVMeasSamples.Datalog(loggerString);

			//**** Set test channel to measure current
			qfvi-> SetMeasure(slot, test_channel, QFVI_MODE_CURRENT, irange);

			simVal = iforceExp;
			QfviIMeasSamples qfviIMeasSamples(slot, test_channel,
					/* simvalue      */simVal,
					/* num_samples   */samples,
					/* interval      */6.0e-6);

			// Measure the test current with the QFVI's current meter

			qfviIMeasSamples.CollectSamples();

			// Test the absolute QFVI-measured current value

			SetLogger.TargetAndBounds(SELF_TEST, QFVI_RANGE_5A, iforceExp);
			SetLogger.TestID(0, ptIdx + sizeof(vrfPoints)/sizeof(double), QFVI_CALVER_TESTNUM_CALPOINT_MEAS);
			snprintf(loggerString, sizeof(loggerString),
					"Measure Current at %3.1fA", iforceExp);
			overall_result &= qfviIMeasSamples.Datalog(loggerString);

			qfvi-> GateOff(slot, load_channelA, QFVI_GATEOFF_HIGH_Z);
			qfvi-> GateOff(slot, load_channelB, QFVI_GATEOFF_HIGH_Z);
			qfvi-> GateOff(slot, load_channelC, QFVI_GATEOFF_HIGH_Z);
			qfvi-> GateOff(slot, load_channelD, QFVI_GATEOFF_HIGH_Z);
			qfvi-> GateOff(slot, test_channel, QFVI_GATEOFF_LOW_Z);
			qfvi->WaitWithSlotWrite( 15 * 1000, slot );
		}

		/* disconnect the channel from the CAL bus and let it float. */
		qfvi->SetRelays(slot, test_channel,  QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
		qfvi->SetRelays(slot, test_channel,  QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->SetRelays(slot, load_channelA, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
		qfvi->SetRelays(slot, load_channelA, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->SetRelays(slot, load_channelB, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
		qfvi->SetRelays(slot, load_channelB, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->SetRelays(slot, load_channelC, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
		qfvi->SetRelays(slot, load_channelC, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->SetRelays(slot, load_channelD, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
		qfvi->SetRelays(slot, load_channelD, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->WaitWithSlotWrite( 5 * 1000, slot );

		qfvi-> GateOff(slot, load_channelA, QFVI_GATEOFF_LOW_Z);
		qfvi-> GateOff(slot, load_channelB, QFVI_GATEOFF_LOW_Z);
		qfvi-> GateOff(slot, load_channelC, QFVI_GATEOFF_LOW_Z);
		qfvi-> GateOff(slot, load_channelD, QFVI_GATEOFF_LOW_Z);
		qfvi->WaitWithSlotWrite( 15 * 1000, slot );
	}//channel

	for (test_channel = g_firstChannelTested; test_channel <= g_lastChannelTested; test_channel+=2)
	{
		int testID;
		double loLimit, hiLimit;
		STI_UNITS unit;
		if (HasUserRequestedReset())
			break;

		if (test_channel == 1 || test_channel == 5)
		{
			load_channelA = 3;
			load_channelB = 4;
			load_channelC = 7;
			load_channelD = 8;
		}
		else
		{
			load_channelA = 1;
			load_channelB = 2;
			load_channelC = 5;
			load_channelD = 6;
		}

		/* Connect the Test channel and the load channels together */
		qfvi->SetRelays(slot, test_channel,  QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
		qfvi->SetRelays(slot, test_channel,  QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->SetRelays(slot, test_channel+1,  QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
		qfvi->SetRelays(slot, test_channel+1,  QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->SetRelays(slot, load_channelA, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
		qfvi->SetRelays(slot, load_channelA, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->SetRelays(slot, load_channelB, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
		qfvi->SetRelays(slot, load_channelB, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->SetRelays(slot, load_channelC, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
		qfvi->SetRelays(slot, load_channelC, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->SetRelays(slot, load_channelD, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
		qfvi->SetRelays(slot, load_channelD, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->WaitWithSlotWrite( 5 * 1000, slot );

		//*******************************************************************//
		//*                                                                 *//
		//* Test FV = 0V at +/- 3A continuous mode and wait 1S after           *//
		//* GateOn to ensure it's in continuous mode.                       *//
		//*
		//*******************************************************************//

		for (int ptIdx = 2; ptIdx <= 3; ptIdx++)
		{
			qfvi->SetInterconnectMode(slot, test_channel, 1.0, 4.0, true);
			// gate off all channels
			qfvi-> GateOff(slot, test_channel, QFVI_GATEOFF_LOW_Z);
			qfvi-> GateOff(slot, load_channelA, QFVI_GATEOFF_HIGH_Z);
			qfvi-> GateOff(slot, load_channelB, QFVI_GATEOFF_HIGH_Z);
			qfvi-> GateOff(slot, load_channelC, QFVI_GATEOFF_HIGH_Z);
			qfvi-> GateOff(slot, load_channelD, QFVI_GATEOFF_HIGH_Z);
			qfvi->WaitWithSlotWrite( 15 * 1000, slot ); // Wait for Gate off

			iforceExp = vrfPoints[ptIdx];
			iforce = -iforceExp/4;
			vforce = iforceExp > 0 ? 1.0 : -1.0;
			irange = 10.0;

			qfvi-> SetVoltage(slot, test_channel, vforce, vrange, QFVI_AMP_METER_COMP_OFF, TRUE);
			qfvi-> SetCurrent(slot, load_channelA, iforce, irange, QFVI_AMP_METER_COMP_OFF);
			qfvi-> SetCurrent(slot, load_channelB, iforce, irange, QFVI_AMP_METER_COMP_OFF);
			qfvi-> SetCurrent(slot, load_channelC, iforce, irange, QFVI_AMP_METER_COMP_OFF);
			qfvi-> SetCurrent(slot, load_channelD, iforce, irange, QFVI_AMP_METER_COMP_OFF);

			qfvi-> SetIClamps(slot, test_channel, irange, -irange, irange);
			qfvi-> SetVClamps(slot, load_channelA, 6.0, -6.0, vrange);
			qfvi-> SetVClamps(slot, load_channelB, 6.0, -6.0, vrange);
			qfvi-> SetVClamps(slot, load_channelC, 6.0, -6.0, vrange);
			qfvi-> SetVClamps(slot, load_channelD, 6.0, -6.0, vrange);
			qfvi-> WaitForRailsReady(slot, test_channel);
			qfvi-> WaitForRailsReady(slot, load_channelA);
			qfvi-> WaitForRailsReady(slot, load_channelB);
			qfvi-> WaitForRailsReady(slot, load_channelC);
			qfvi-> WaitForRailsReady(slot, load_channelD);

			qfvi->WaitForPulseReady(slot, test_channel);
			qfvi->WaitForPulseReady(slot, load_channelA);
			qfvi->WaitForPulseReady(slot, load_channelB);
			qfvi->WaitForPulseReady(slot, load_channelC);
			qfvi->WaitForPulseReady(slot, load_channelD);

			qfvi-> GateOn(slot, test_channel);
			qfvi-> GateOn(slot, load_channelA);
			qfvi-> GateOn(slot, load_channelB);
			qfvi-> GateOn(slot, load_channelC);
			qfvi-> GateOn(slot, load_channelD);
			qfvi->WaitWithSlotWrite( soak_time * 1000, slot );

			//**** Set test channel to measure voltage
			qfvi-> SetMeasure(slot, test_channel, QFVI_MODE_VOLTAGE, vrange);
			hdwDelay(100); 

			double simVal = vforce;

			QfviVMeasSamples qfviVMeasSamples(slot, test_channel,
					/* simvalue      */simVal,
					/* num_samples   */samples,
					/* interval      */6.0e-6);

			// Measure the test voltage with the QFVI's voltmeter
			double qfviVMeasuredValue  = qfviVMeasSamples.MeasureAverage();

			SetLogger.TargetAndBounds(MEAS_ERROR_TEST, QFVI_RANGE_10V, vforce);
			SetLogger.TestID(0, ptIdx, QFVI_CALVER_TESTNUM_CALPOINT_MEAS);
			SetLogger.getTestID_Limits_Unit(testID, loLimit, hiLimit, unit);
			snprintf(loggerString, sizeof(loggerString),
					"Measure Voltage at %3.1fV for ganged by 2 channel", vforce);
			overall_result &= tester->DLog(testID, loggerString,
					qfviVMeasuredValue,
					vforce + loLimit, vforce + hiLimit, unit, "", slot, test_channel);

			//**** Set test channel to measure current
			qfvi-> SetMeasure(slot, test_channel, QFVI_MODE_CURRENT, irange);

			simVal = iforceExp;

			QfviIMeasSamples qfviIMeasSamples(slot, test_channel,
					/* simvalue      */simVal,
					/* num_samples   */samples,
					/* interval      */6.0e-6);

			// Measure the test current with the QFVI's current meter
			double qfviIMeasuredValue  = qfviIMeasSamples.MeasureAverage();
			
			testID += 5000; //SPR168158: fixes duplicate testIDs
			snprintf(loggerString, sizeof(loggerString),
					"Measure Current at %3.1fA for ganged by 2 channel", iforceExp);

			// low and high current limits calculated as required in SPR166307
			// 0.15%VAL + 0.1% RNG (Measure I Spec) + 0.15%VAL + 0.1% RNG (Force I Spec)
			// Measure: 0.15% * (3A Value) + 0.1% * (10A Range) = 0.0145 A
			// Force: 0.15% * (3A Value) + 0.1% * (20A Range) = 0.0245A
			// Calculated Limits = 3A +/- 0.039, 3.039A Upper, 2.961A Lower
			double measTolerance = fabs(iforceExp) * 0.0015 + 10.0 * 0.001;
			double forceTolerance = fabs(iforceExp) * 0.0015 + 20.0 * 0.001;
			double tolerance = measTolerance + forceTolerance;
			overall_result &= tester->DLog(testID, loggerString,
					qfviIMeasuredValue,
					iforceExp - tolerance, iforceExp + tolerance, U_A, "", slot, test_channel);

			qfvi-> GateOff(slot, load_channelA, QFVI_GATEOFF_HIGH_Z);
			qfvi-> GateOff(slot, load_channelB, QFVI_GATEOFF_HIGH_Z);
			qfvi-> GateOff(slot, load_channelC, QFVI_GATEOFF_HIGH_Z);
			qfvi-> GateOff(slot, load_channelD, QFVI_GATEOFF_HIGH_Z);
			qfvi-> GateOff(slot, test_channel, QFVI_GATEOFF_LOW_Z);
			qfvi->WaitWithSlotWrite( 15 * 1000, slot );

			qfvi->SetInterconnectMode(slot, test_channel, 1.0, 2.5, false);
			qfvi->SetInterconnectMode(slot, test_channel+1, 1.0, 2.5, false);
		}

		/* disconnect the channel from the CAL bus and let it float. */
		qfvi->SetRelays(slot, test_channel,  QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
		qfvi->SetRelays(slot, test_channel,  QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->SetRelays(slot, test_channel+1,  QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
		qfvi->SetRelays(slot, test_channel+1,  QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->SetRelays(slot, load_channelA, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
		qfvi->SetRelays(slot, load_channelA, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->SetRelays(slot, load_channelB, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
		qfvi->SetRelays(slot, load_channelB, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->SetRelays(slot, load_channelC, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
		qfvi->SetRelays(slot, load_channelC, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->SetRelays(slot, load_channelD, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);//K15, K19, K23, or K27
		qfvi->SetRelays(slot, load_channelD, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); //K17, K21, K25, or K29
		qfvi->WaitWithSlotWrite( 5 * 1000, slot );

		qfvi-> GateOff(slot, load_channelA, QFVI_GATEOFF_LOW_Z);
		qfvi-> GateOff(slot, load_channelB, QFVI_GATEOFF_LOW_Z);
		qfvi-> GateOff(slot, load_channelC, QFVI_GATEOFF_LOW_Z);
		qfvi-> GateOff(slot, load_channelD, QFVI_GATEOFF_LOW_Z);
		qfvi->WaitWithSlotWrite( 15 * 1000, slot );
	}//channel

	// Initialize board
	qfvi-> BoardInit(slot);
	qfvi->WaitWithSlotWrite( RAIL_TIME * 1000, slot ); // Let Power supply rails settle

	return overall_result;
}
// FPVI and FPVIx use the same diags code. But different while data sequencer(DSQ) is recording.
// For FPVI, write the segBus register directly when DSQ is recording.
using namespace LTXC::PHX_FPVI::SEG1;
namespace FPVIVRF {
    unsigned int seg1 = 1;
    // For a single resource, add a shift value to include resource information to register's address
    unsigned int RsrcShft = 13;

    void GateOn(UINT slot, UINT pin) {
        // Set FPVI::MEAS_GATE. MEAS_GATE::GATE_ON_MODE 0x - CPU register gate on
        unsigned int addr = ((pin-1) << RsrcShft) | FPVI::MEAS_GATE;
        PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, FPVI::MEAS_GATE_GATE_ON_MODE_WE);
        // Set FPVI::GATE_ON
        addr = ((pin-1) << RsrcShft) | FPVI::GATE_ON;
        PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, FPVI::GATE_ON_GATE_ON_WE | FPVI::GATE_ON_GATE_ON);
    }

    void MeasureSetup(UINT slot, UINT pin, UINT samples) {
        // Set FPVI::CH_CSR1. CH_CSR1_SAMPLE_ST-1 pulse clear, CH_CSR1_MEAS_ERR 1-pulse clear measure error
        unsigned int addr = ((pin-1) << RsrcShft) | FPVI::CH_CSR1;
        PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, (FPVI::CH_CSR1_SAMPLE_ST | (FPVI::CH_CSR1_MEAS_ERR & 0x1000)));
        // Set FPVI::CH_CSR. CH_CSR_FIFO_RST-1
        addr = ((pin-1) << RsrcShft) | FPVI::CH_CSR;
        PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, FPVI::CH_CSR_FIFO_RST);
        
        // Set FPVI::CH_MMODE CH_MMODE_MEAS_MODE-0x CPU trigger
        addr = ((pin-1) << RsrcShft) | FPVI::CH_MMODE;
        PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, FPVI::CH_MMODE_MEAS_MODE_WE);
        
        // Set FPVI::CH_MDLY
        addr = ((pin-1) << RsrcShft) | FPVI::CH_MDLY;
        PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, (FPVI::CH_MDLY_INTERVAL & 0x38));

        // Set FPVI::CH_MSMPL
        addr = ((pin-1) << RsrcShft) | FPVI::CH_MSMPL;
        PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, (FPVI::CH_MSMPL_VAL & samples));

        // For QFVI_CH_CSR_x. Set FPVI::MSMPL_REQ
        unsigned int segBusRegValue(0);
        addr = ((pin-1) << RsrcShft) | FPVI::MSMPL_REQ;
        segBusRegValue |= FPVI::MSMPL_REQ_ARM_WE | FPVI::MSMPL_REQ_ARM;
        segBusRegValue |= FPVI::MSMPL_REQ_TRG;
        PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, segBusRegValue); 
    }
    
    void SetCurrent0A(UINT slot, UINT pin) {
        // Set FPVI::CH_FDAC
        unsigned int addr = ((pin-1) << RsrcShft) | FPVI::CH_FDAC;
        PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, (FPVI::CH_FDAC_F_DATA & 0x8000));
        // Set FPVI::CH_FMODE, CH_FMODE_I_RANGE-5A, CH_FMODE_F_RANGE-FI mode
        addr = ((pin-1) << RsrcShft) | FPVI::CH_FMODE;
        PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1,
            (FPVI::CH_FMODE_LD | FPVI::CH_FMODE_AC_WE | FPVI::CH_FMODE_I_RANGE_WE |
            (FPVI::CH_FMODE_I_RANGE & 0x600) | FPVI::CH_FMODE_F_RANGE_WE | (FPVI::CH_FMODE_F_RANGE & 0x6)));
    }
    
    void GateOff(UINT slot, UINT pin, QFVI_GATEOFF_MODE mode) {
        // Set FPVI::CH_GDAC
        unsigned int addr = ((pin-1) << RsrcShft) | FPVI::CH_GDAC;
        PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, (FPVI::CH_GDAC_G_DATA & 0x8000));
        // Set FPVI::CH_GATE_OFF
        addr = ((pin-1) << RsrcShft) | FPVI::CH_GATE_OFF;
        if (mode != QFVI_GATEOFF_DEFAULT) {
            // FPVI::CH_GATE_OFF_G_OFF_MODE 0x-low Z gate off ; 1x-high X gate off
            if (mode == QFVI_GATEOFF_LOW_Z) {
                PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, FPVI::CH_GATE_OFF_G_OFF_MODE_WE);
            }
            else {
                PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, 
                    FPVI::CH_GATE_OFF_G_OFF_MODE_WE | (FPVI::CH_GATE_OFF_G_OFF_MODE & 0x4000));
            }
        }
        // Set FPVI::GATE_ON. GATE_ON_GATE_ON 0-gate off
        addr = ((pin-1) << RsrcShft) | FPVI::GATE_ON;
        PhxXAdapterUtils::PhxWriteReg(addr, slot, seg1, FPVI::GATE_ON_GATE_ON_WE);
    }
}

// PulsedHighCurrentForceAndSelfMeasure()
//   This function is "Verify only" (not used during calibration)

bool PulsedHighCurrentForceAndSelfMeasure(UINT slot, int channel)
{
	const char *rangeName = rangeNames[QFVI_RANGE_5A];
	int loadChan = ((channel % 4) + 1); // 1,2,3,4,5,6,7,8 => 2,3,4,1,6,7,8,5
	if (channel > 4)
		loadChan += 4;
  bool overall_result = true;
  char loggerString[256];

  // Connect the channel under test to the QFVI internal cal bus

	qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc
	qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc

  // Connect the next channel (the load) to the QFVI internal cal bus

	qfvi->SetRelays(slot, loadChan, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc
	qfvi->SetRelays(slot, loadChan, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
	qfvi->WaitWithSlotWrite(1000 * 5, slot);

  // Tell the driver what values we are about to use.
  // Note: The driver applies ~9V offset to each DAC (ask for +-5V, get +-14V)

	// driver needs to know the range to set the rails
	qfvi->SetIClamps(slot, loadChan, 5.0, -5.0, qfvi->RangeMaximum(
			QFVI_RANGE_5A));
	qfvi->SetVClamps(slot, channel, 5.0, -5.0, qfvi->RangeMaximum(
			QFVI_RANGE_60V));

	qfvi->SetPowerRails(slot, channel, -5.0, 5.0);
	qfvi->SetPowerRails(slot, loadChan, -5.0, 5.0);
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
	qfvi->WaitForRailsReady(slot, channel);
	qfvi->WaitForRailsReady(slot, loadChan);
	qfvi->WaitWithSlotWrite(1000 * rail_setup, slot);

  // LoadChannel: Force 0V, 60V range, 5A clamp

  double IrangeMax = qfvi->RangeMaximum(QFVI_RANGE_5A);

	qfvi->SetIClamps(slot, loadChan, 5.0, -5.0, qfvi->RangeMaximum(
			QFVI_RANGE_5A));
	qfvi->SetVoltage(slot, loadChan, 0.0, qfvi->RangeMaximum(QFVI_RANGE_60V),
			QFVI_AMP_METER_COMP_OFF);
	qfvi->GateOn(slot, loadChan);

	qfvi->SetVClamps(slot, channel, 5.0, -5.0, qfvi->RangeMaximum(
			QFVI_RANGE_60V));
	qfvi->SetMeasure(slot, channel, QFVI_MODE_CURRENT, 5.0);

	for (UINT pulsedVerifyValueIndex = 0; pulsedVerifyValueIndex
			< NUMBER_OF_PULSED_VERIFY_VALUE_FACTORS; pulsedVerifyValueIndex++) {
		qfvi->WaitForPulseReady(slot, channel);
		qfvi->WaitForPulseReady(slot, loadChan); // SPR 149411

    // Channel: Force verifyCurrent on 5A range, 5V clamp, measure I

		double verifyCurrent = IrangeMax
				* pulsedVerifyValueFactors[pulsedVerifyValueIndex];
		double simVal = verifyCurrent;
		QfviIMeasSamples qfviMeasSamples(slot, channel,
		/* simvalue      */simVal,
		/* num_samples   */QFVI_IMEAS_SAMPLE_COUNT,
		/* interval      */6.0e-6);

		qfvi->SetCurrent(slot, channel, verifyCurrent, IrangeMax,
				QFVI_AMP_METER_COMP_OFF);

    // Record sequence that gates on the QFVI, waits 5 ms,
    // makes 100 current measurements (6us apart),
    // and gates it off
		
		StiIDriver::ClearSequencer();
    StiIDriver::StartSequenceRecording("pulseAndMeasureCurrent");
		if (IsFPVI) {
			FPVIVRF::GateOn(slot, channel);
			StiIDriver::SequenceWait(5.0e-3);
			FPVIVRF::MeasureSetup(slot, channel, 100);
			SeqMakeMeasureTag (slot, ((channel-1) << 20) + (QFVI_MODE_CURRENT << 17) + (QFVI_RANGE_5A  << 12) + 100);
			StiIDriver::SequenceWait(2.0e-3);
			FPVIVRF::GateOff(slot, channel, QFVI_GATEOFF_DEFAULT);
			StiIDriver::SequenceWait(1.0e-3);
		}
		else {
			qfvi->GateOn(slot, channel);
			StiIDriver::SequenceWait(5.0e-3);
			qfvi->MeasureSetup(slot, channel, QFVI_INTERNAL, 100, 6e-6, SYNCBUS_LINE_DISABLED, true);
			StiIDriver::SequenceWait(2.0e-3);
			qfvi->GateOff(slot, channel);
			StiIDriver::SequenceWait(1.0e-3);
		}

		StiIDriver::EndSequenceRecording();

		StiIDriver::StartSequence("pulseAndMeasureCurrent");
		StiIDriver::WaitForSequencer();

    qfvi->SetCurrent(slot, channel, 0.0, IrangeMax, QFVI_AMP_METER_COMP_OFF);

    // Read the samples that were taken during the sequencer.

    qfviMeasSamples.GetFifoSamples();
        StiIDriver::AbortSequence();

    SetLogger.TargetAndBounds(SELF_TEST, QFVI_RANGE_5A, verifyCurrent);
		SetLogger.TestID(QFVI_RANGE_5A, pulsedVerifyValueIndex,
				QFVI_CALVER_TESTNUM_CALPOINT_MEAS);
		snprintf(loggerString, sizeof(loggerString),
				"Pulsed High Current %s Force And Self Measure", rangeName);
    overall_result &= qfviMeasSamples.Datalog(loggerString);
		
    // Wait until the QFVI is ready to output another pulse

    qfvi->WaitForPulseReady(slot, loadChan);
		qfvi->WaitForPulseReady(slot, channel);
    //qfvi->ClearGateAlarms(slot, loadChan);
	}

  qfvi->GateOff(slot, loadChan);
	qfvi->SetRelays(slot, loadChan, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H); // QFVI K15,etc
	qfvi->SetRelays(slot, loadChan, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
	qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);  // QFVI K15,etc
	qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L);  // QFVI K17,etc
	qfvi->WaitWithSlotWrite(1000 * 5, slot);

	return overall_result;

} // end PulsedHighCurrentForceAndSelfMeasure()

bool RailVoltage(UINT slot)
{
	double qfviForcedPositiveRailLowMagnitudeValue;
	double qfviForcedPositiveRailHighMagnitudeValue;
	double qfviForcedNegativeRailLowMagnitudeValue;
	double qfviForcedNegativeRailHighMagnitudeValue;
	unsigned int railVerifyFactorIndex;
	// railSamplePeriod = time between samples.
	// Times 1000 samples = 16.667ms = 1 power line period at 60 Hz
	double railSamplePeriod = 1.0 / (60.0 * 1000.0);
	int channel;
	char logString[128];
	double railPos;
	double railNeg; // Absolute value
	int    rails_stable = 250; // SPR 125093 ... long settling time
	int        testID;
	double loLimit, hiLimit;
	STI_UNITS  unit;
	bool overall_result = true;
	int lastChannel = (g_sysPhx) ? 8 : 4;

	tester->DLogTestTitle("qfvi: Rail Voltage");

	qfvi->BoardInit(slot);
	qfvi->WaitWithSlotWrite(1000 * rail_setup, slot);

	// Put the rails for all channels in balanced mode (-25V,+25V)
	// Set Current range for all channels to 500mA range,
	// Rails can't be programmed below 20V if clamps are less than 500mA

	for (channel = lastChannel; channel >= 1; channel--) {
		qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
		qfvi->SetIClamps(slot, channel, 0.5, -0.5, qfvi->RangeMaximum(
				QFVI_RANGE_500MA));
		qfvi->SetVClamps(slot, channel, 25.0, -25.0, qfvi->RangeMaximum(
				QFVI_RANGE_25V));
		qfvi->SetCurrent(slot, channel,  0.0,   0.5, QFVI_AMP_METER_COMP_OFF);
	}
	qfvi->WaitWithSlotWrite(1000 * 5, slot);

	for (channel = lastChannel; channel >= 1; channel--) {
		qfvi->SetPowerRails(slot, channel, -QFVI_CAL_RAIL_VOLTAGE_MAX, QFVI_CAL_RAIL_VOLTAGE_MAX);
	}
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
	for (channel = lastChannel; channel >= 1; channel--) {
		qfvi->WaitForRailsReady(slot, channel);
		qfvi->GateOn(slot, channel);
	}
	qfvi->WaitWithSlotWrite(1000 * rail_setup, slot);

	if (g_doingCalibration) {
		char comment[128];

		// SPR 125093 ... Was calibrating rails at full-scale max (36V)
		// which is not a stable measurement point.
		// The high end of the range is 36V (hardware limit)
		// The low end of the range is limited by the driver to ??

		double desiredCalpointLow = 17.0;
		double desiredCalpointHigh = 34.0;
		double requestLow  = desiredCalpointLow  - 15.0;
		double requestHigh = desiredCalpointHigh - 15.0;

		////////////////////////////////////////////////////////////////////
		// Low calpoint
		// Positive Rail Balanced Voltage
		// Parallel setup, serial measurement
		//
		// Set both Positive and Negative rails for low calpoint
		// Set Measure to the positive rail

		double qfviMeasuredPositiveRailLowMagnitudeValue[9]; // element[0] not used
		double qfviMeasuredPositiveRailHighMagnitudeValue[9];
		double qfviMeasuredNegativeRailLowMagnitudeValue[9];
		double qfviMeasuredNegativeRailHighMagnitudeValue[9];

		for (channel = lastChannel; channel >= 1; channel--) {
			qfvi->SetPowerRails(slot, channel, -requestLow, requestLow);
			qfvi->SetMeasure(slot, channel, QFVI_MODE_POS_RAIL,
					static_cast<float> (requestLow), TRUE);
		}
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
		for (channel = lastChannel; channel >= 1; channel--) {
			// Get the actual rail value from the driver (after the ~9V offset)
			railPos = qfvi->GetPowerSupplyProgrammedVoltage(slot, channel,
					QFVI_RAIL_POS);
			railNeg = qfvi->GetPowerSupplyProgrammedVoltage(slot, channel,
					QFVI_RAIL_NEG);
			qfvi->SetMeasure(slot, channel, QFVI_MODE_POS_RAIL,
					static_cast<float> (railPos), TRUE);
			qfvi->WaitForRailsReady(slot, channel);
		}
		qfvi->WaitWithSlotWrite(1000 * rails_stable, slot);

		////////////////////////////////////////////////////////////////////////
		// Positive rail Low calpoint

		SetLogger.TargetAndBounds(RAIL_BALANCED_TEST, (QFVI_RANGES) 0, railPos);
		SetLogger.TestID(QFVI_MODE_POS_RAIL, 1 /* 1 = low calpoint */,
			QFVI_CALVER_TESTNUM_CALPOINT_MEAS);

		qfviForcedPositiveRailLowMagnitudeValue = railPos;
		snprintf(comment, sizeof(comment), "Positive rail low calpoint: %gV",
				railPos);
		for (channel = g_firstChannelTested; channel <= g_lastChannelTested; channel++) {
			double simVal = railPos;
			QfviVMeasSamples posMeasLow(slot, channel,
			/* simvalue    */simVal,
			/* num_samples */QFVI_RAIL_SAMPLE_COUNT,
			/* interval    */railSamplePeriod);
			posMeasLow.CollectSamples();

			qfviMeasuredPositiveRailLowMagnitudeValue[channel]
					= posMeasLow.ComputeAverage();
			overall_result &= posMeasLow.Datalog(comment);
		}

		////////////////////////////////////////////////////////////////////////
		// Negative rail Low calpoint

		for (channel = lastChannel; channel >= 1; channel--) {
			qfvi->SetMeasure(slot, channel, QFVI_MODE_NEG_RAIL,
					static_cast<float> (-railNeg), TRUE);
			qfvi->WaitForRailsReady(slot, channel);
		}
		qfvi->WaitWithSlotWrite(1000 * rails_stable, slot);

		SetLogger.TargetAndBounds(RAIL_BALANCED_TEST, (QFVI_RANGES) 0, -railNeg);
		SetLogger.TestID(QFVI_MODE_NEG_RAIL, 1 /* 1 = low calpoint */,
			QFVI_CALVER_TESTNUM_CALPOINT_MEAS);

		qfviForcedNegativeRailLowMagnitudeValue = -railNeg;
		snprintf(comment, sizeof(comment), "Negative rail low calpoint: %gV",
				-railNeg);
		for (channel = g_firstChannelTested; channel <= g_lastChannelTested; channel++) {
			double simVal = -railNeg;
			QfviVMeasSamples negMeasLow(slot, channel,
			/* simvalue    */simVal,
			/* num_samples */QFVI_RAIL_SAMPLE_COUNT,
			/* interval    */railSamplePeriod);
			negMeasLow.CollectSamples();

			qfviMeasuredNegativeRailLowMagnitudeValue[channel]
					= negMeasLow.ComputeAverage();
			overall_result &= negMeasLow.Datalog(comment);
		}

		////////////////////////////////////////////////////////////////////
		// High calpoint
		// Positive Rail Balanced Voltage
		// Parallel setup, serial measurement
		//
		// Set both Positive and Negative rails for High calpoint
		// Set Measure to the positive rail

		for (channel = lastChannel; channel >= 1; channel--) {
			qfvi->SetPowerRails(slot, channel, -requestHigh, requestHigh);
			qfvi->SetMeasure(slot, channel, QFVI_MODE_POS_RAIL,
					static_cast<float> (requestHigh), TRUE);
		}
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
		for (channel = lastChannel; channel >= 1; channel--) {
			// Get the actual rail value from the driver (after the ~9V offset)
			railPos = qfvi->GetPowerSupplyProgrammedVoltage(slot, channel,
					QFVI_RAIL_POS);
			qfvi->SetMeasure(slot, channel, QFVI_MODE_POS_RAIL,
					static_cast<float> (railPos), TRUE);
			qfvi->WaitForRailsReady(slot, channel);
		}
		qfvi->WaitWithSlotWrite(1000 * rails_stable, slot);

		////////////////////////////////////////////////////////////////////////
		// Positive rail High calpoint

		SetLogger.TargetAndBounds(RAIL_BALANCED_TEST, (QFVI_RANGES) 0, railPos);
		SetLogger.TestID(QFVI_MODE_POS_RAIL, 0 /* 0 = High calpoint */,
			QFVI_CALVER_TESTNUM_CALPOINT_MEAS);

		qfviForcedPositiveRailHighMagnitudeValue = railPos;
		snprintf(comment, sizeof(comment), "Positive rail High calpoint: %gV",
				railPos);
		for (channel = g_firstChannelTested; channel <= g_lastChannelTested; channel++) {
			double simVal = railPos;
			QfviVMeasSamples posMeasHigh(slot, channel,
			/* simvalue    */simVal,
			/* num_samples */QFVI_RAIL_SAMPLE_COUNT,
			/* interval    */railSamplePeriod);
			posMeasHigh.CollectSamples();

			qfviMeasuredPositiveRailHighMagnitudeValue[channel]
					= posMeasHigh.ComputeAverage();
			overall_result &= posMeasHigh.Datalog(comment);

		}

		////////////////////////////////////////////////////////////////////////
		// Negative rail High calpoint

		for (channel = lastChannel; channel >= 1; channel--) {
			railNeg = qfvi->GetPowerSupplyProgrammedVoltage(slot, channel,
					QFVI_RAIL_NEG);
			qfvi->SetMeasure(slot, channel, QFVI_MODE_NEG_RAIL,
					static_cast<float> (-railNeg), TRUE);
		}
		qfvi->WaitWithSlotWrite(1000 * rails_stable, slot);

		SetLogger.TargetAndBounds(RAIL_BALANCED_TEST, (QFVI_RANGES) 0, -railNeg);
		SetLogger.TestID(QFVI_MODE_NEG_RAIL, 0 /* 0 = High calpoint */,
			QFVI_CALVER_TESTNUM_CALPOINT_MEAS);

		qfviForcedNegativeRailHighMagnitudeValue = -railNeg;
		snprintf(comment, sizeof(comment), "Negative rail High calpoint: %gV",
				-railNeg);
		for (channel = g_firstChannelTested; channel <= g_lastChannelTested; channel++) {
			double simVal = -railNeg;
			QfviVMeasSamples negMeasHigh(slot, channel,
			/* simvalue    */simVal,
			/* num_samples */QFVI_RAIL_SAMPLE_COUNT,
			/* interval    */railSamplePeriod);
			negMeasHigh.CollectSamples();

			qfviMeasuredNegativeRailHighMagnitudeValue[channel]
					= negMeasHigh.ComputeAverage();
			overall_result &= negMeasHigh.Datalog(comment);
		}

		// Compute the Positive rail gain factor (datalog is for Cpk analysis)

		SetLogger.TargetAndBounds(RAIL_GAIN_TEST, (QFVI_RANGES) 0, 1.0);
		SetLogger.TestID(QFVI_MODE_POS_RAIL, 2 /* 2 = rail gain */,
			QFVI_CALVER_TESTNUM_FORCE_GAIN);

		// Compute the Positive rail gain factor (datalog is for Cpk analysis)

		double forcePosDelta   = qfviForcedPositiveRailHighMagnitudeValue
		/* */- qfviForcedPositiveRailLowMagnitudeValue;
		double qfviPositiveRailGain[9];
		SetLogger.getTestID_Limits_Unit(testID, loLimit, hiLimit, unit);

		for (channel = g_firstChannelTested; channel <= g_lastChannelTested; channel++) {
			double measureDelta =
					qfviMeasuredPositiveRailHighMagnitudeValue[channel]
					/* */- qfviMeasuredPositiveRailLowMagnitudeValue[channel];
			qfviPositiveRailGain[channel] = forcePosDelta / measureDelta;

			overall_result &= tester->DLog(testID, "Positive rail gain",
					qfviPositiveRailGain[channel], loLimit, hiLimit, unit, "",
					slot, channel);
		}

		// Compute the Negative rail gain factor (datalog is for Cpk analysis)

		SetLogger.TestID(QFVI_MODE_NEG_RAIL, 2 /* 2 = rail gain */,
			QFVI_CALVER_TESTNUM_FORCE_GAIN);

		double forceNegDelta   = qfviForcedNegativeRailHighMagnitudeValue
		/* */- qfviForcedNegativeRailLowMagnitudeValue;
		double qfviNegativeRailGain[9];

		SetLogger.getTestID_Limits_Unit(testID, loLimit, hiLimit, unit);
		for (channel = g_firstChannelTested; channel <= g_lastChannelTested; channel++) {
			double measureDelta =
					qfviMeasuredNegativeRailHighMagnitudeValue[channel]
					/* */- qfviMeasuredNegativeRailLowMagnitudeValue[channel];
			qfviNegativeRailGain[channel] = forceNegDelta / measureDelta;

			overall_result &= tester->DLog(testID, "Negative rail gain",
					qfviNegativeRailGain[channel], loLimit, hiLimit, unit, "",
					slot, channel);
		}

		////////////////////////////////////////////////////////////////////////
		// Calculate and datalog the Positive offset cal factor

		SetLogger.TargetAndBounds(RAIL_OFFSET_TEST, (QFVI_RANGES) 0, 0.0);
		SetLogger.TestID(QFVI_MODE_POS_RAIL, 3 /* 3 = rail offset */,
			QFVI_CALVER_TESTNUM_FORCE_OFFSET);
		SetLogger.getTestID_Limits_Unit(testID, loLimit, hiLimit, unit);

		double qfviPositiveRailOffset[9];
		for (channel = g_firstChannelTested; channel <= g_lastChannelTested; channel++) {
			qfviPositiveRailOffset[channel]
					= qfviMeasuredPositiveRailLowMagnitudeValue[channel]
							- (qfviForcedPositiveRailLowMagnitudeValue
									/ qfviPositiveRailGain[channel]);

			overall_result &= tester->DLog(testID, "Positive rail offset",
					qfviPositiveRailOffset[channel], loLimit, hiLimit, unit,
					"", slot, channel);

		}

		////////////////////////////////////////////////////////////////////////
		// Calculate and datalog the Negative offset cal factor

		SetLogger.TargetAndBounds(RAIL_OFFSET_TEST, (QFVI_RANGES) 0, 0.0);
		SetLogger.TestID(QFVI_MODE_NEG_RAIL, 3 /* 3 = rail offset */,
			QFVI_CALVER_TESTNUM_FORCE_OFFSET);
		SetLogger.getTestID_Limits_Unit(testID, loLimit, hiLimit, unit);

		double qfviNegativeRailOffset[9];
		for (channel = g_firstChannelTested; channel <= g_lastChannelTested; channel++) {
			qfviNegativeRailOffset[channel]
					= (qfviForcedNegativeRailLowMagnitudeValue
							/ qfviNegativeRailGain[channel])
							- qfviMeasuredNegativeRailLowMagnitudeValue[channel];

			overall_result &= tester->DLog(testID,  "Negative rail offset",
					qfviNegativeRailOffset[channel], loLimit, hiLimit, unit,
					"", slot, channel);
		}

		////////////////////////////////////////////////////////////////////////
		// Store the cal factors

		for (channel = g_firstChannelTested; channel <= g_lastChannelTested; channel++) {
			qfvi->SetPowerSupplyGain(slot, channel, QFVI_RAIL_POS,
					qfviPositiveRailGain[channel]);
			qfvi->SetPowerSupplyGain(slot, channel, QFVI_RAIL_NEG,
					qfviNegativeRailGain[channel]);
			qfvi->SetPowerSupplyOffset(slot, channel, QFVI_RAIL_POS,
					qfviPositiveRailOffset[channel]);
			qfvi->SetPowerSupplyOffset(slot, channel, QFVI_RAIL_NEG,
					qfviNegativeRailOffset[channel]);
		}

		// Test the positive rail's cal factors at 36 Volts

		SetLogger.TargetAndBounds(RAIL_CALFACTOR_TEST, (QFVI_RANGES) 0,
			QFVI_RAIL_NOMINAL_HIGH);
		SetLogger.TestID(QFVI_MODE_POS_RAIL, 0 /* 0 = high calpoint */,
			QFVI_CALVER_TESTNUM_FORCE_CALFACTOR);
		SetLogger.getTestID_Limits_Unit(testID, loLimit, hiLimit, unit);

		snprintf(comment, sizeof(comment),
				"Positive rail Cal Factor Test High: %gV",
				QFVI_RAIL_NOMINAL_HIGH);
		for (channel = g_firstChannelTested; channel <= g_lastChannelTested; channel++) {
			double calibrationAdjustedValue =
					qfviPositiveRailGain[channel] * (QFVI_RAIL_NOMINAL_HIGH
							- qfviPositiveRailOffset[channel]);

			overall_result &= tester->DLog(testID, comment,
					calibrationAdjustedValue, loLimit, hiLimit, unit, "", slot,
					channel);
		}

		// Test the positive rail's cal factors at 11V (QFVI_RAIL_NOMINAL_LOW)

		SetLogger.TargetAndBounds(RAIL_CALFACTOR_TEST, (QFVI_RANGES) 0,
			QFVI_RAIL_NOMINAL_LOW);
		SetLogger.TestID(QFVI_MODE_POS_RAIL, 1 /* 1 = low calpoint */,
			QFVI_CALVER_TESTNUM_FORCE_CALFACTOR);
		SetLogger.getTestID_Limits_Unit(testID, loLimit, hiLimit, unit);
		testID += 1; // ID change due to target and limit change

		snprintf(comment, sizeof(comment),
				"Positive rail Cal Factor Test Low : %gV",
				QFVI_RAIL_NOMINAL_LOW);
		for (channel = g_firstChannelTested; channel <= g_lastChannelTested; channel++) {

			double calibrationAdjustedValue = qfviPositiveRailGain[channel]
					* (QFVI_RAIL_NOMINAL_LOW - qfviPositiveRailOffset[channel]);

			overall_result &= tester->DLog(testID, comment,
					calibrationAdjustedValue, loLimit, hiLimit, unit, "", slot,
					channel);
		}

		// Test the negative rail's cal factors at -36 Volts

		SetLogger.TargetAndBounds(RAIL_CALFACTOR_TEST, (QFVI_RANGES) 0,
			-QFVI_RAIL_NOMINAL_HIGH);
		SetLogger.TestID(QFVI_MODE_NEG_RAIL, 0 /* 0 = high calpoint */,
			QFVI_CALVER_TESTNUM_FORCE_CALFACTOR);
		SetLogger.getTestID_Limits_Unit(testID, loLimit, hiLimit, unit);

		snprintf(comment, sizeof(comment),
				"Negative rail Cal Factor Test High: %gV",
				-QFVI_RAIL_NOMINAL_HIGH);
		for (channel = g_firstChannelTested; channel <= g_lastChannelTested; channel++) {
			double adjustedNeg = qfviNegativeRailGain[channel]
					* (-QFVI_RAIL_NOMINAL_HIGH
							- qfviNegativeRailOffset[channel]);

			overall_result &= tester->DLog(testID, comment, adjustedNeg,
					loLimit, hiLimit, unit, "", slot, channel);
		}

		// Test the negative rail's cal factors at -11V (QFVI_RAIL_NOMINAL_LOW)

		SetLogger.TargetAndBounds(RAIL_CALFACTOR_TEST, (QFVI_RANGES) 0,
			-QFVI_RAIL_NOMINAL_LOW);
		SetLogger.TestID(QFVI_MODE_NEG_RAIL, 1 /* 1 = low calpoint */,
			 QFVI_CALVER_TESTNUM_FORCE_CALFACTOR);
		SetLogger.getTestID_Limits_Unit(testID, loLimit, hiLimit, unit);
		testID += 1; // ID change due to target and limit change

		snprintf(comment, sizeof(comment),
				"Negative rail Cal Factor Test Low : %gV",
				-QFVI_RAIL_NOMINAL_LOW);
		for (channel = g_firstChannelTested; channel <= g_lastChannelTested; channel++) {
			double adjustedNeg =
					qfviNegativeRailGain[channel] * (-QFVI_RAIL_NOMINAL_LOW
							- qfviNegativeRailOffset[channel]);

			overall_result &= tester->DLog(testID, comment, adjustedNeg,
					loLimit, hiLimit, unit, "", slot, channel);
		}

	} // end if (g_doingCalibration)

	if (g_doingVerify) {
		////////////////////////////////////////////////////////////////////
		// Rail Balanced Verify
		////////////////////////////////////////////////////////////////////

		for (railVerifyFactorIndex = 0; railVerifyFactorIndex
				< NUMBER_OF_RAIL_VERIFY_VOLTAGES; railVerifyFactorIndex++) {
			if (HasUserRequestedReset())
				break;

			////////////////////////////////////////////////////////////////////
			// Positive Rail Balanced Voltage
			// Parallel setup, serial measurement
			//
			// Set both Positive and Negative rails
			// Set Measure to the positive rail

			double vrfpointVolts = QFVI_CAL_RAIL_VOLTAGE_MAX
					* railVerifyFactors[railVerifyFactorIndex];

			for (channel = lastChannel; channel >= 1; channel--) {
				qfvi->SetPowerRails(slot, channel, -vrfpointVolts, vrfpointVolts);
				qfvi->SetMeasure(slot, channel, QFVI_MODE_POS_RAIL,
						static_cast<float> (vrfpointVolts), TRUE);
			}
			qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
			for (channel = lastChannel; channel >= 1; channel--) {
				// Get the actual rail value from the driver (after the ~9V offset)
				railPos = qfvi->GetPowerSupplyProgrammedVoltage(slot, channel,
						QFVI_RAIL_POS);
				qfvi->SetMeasure(slot, channel, QFVI_MODE_POS_RAIL,
						static_cast<float> (railPos), TRUE);
				qfvi->WaitForRailsReady(slot, channel);
			}
			qfvi->WaitWithSlotWrite(1000 * rails_stable, slot);

			// Measure and datalog the positive rail Balanced Voltage

			SetLogger.TargetAndBounds(RAIL_BALANCED_TEST, (QFVI_RANGES) 0,
					railPos);
			SetLogger.TestID(QFVI_MODE_POS_RAIL, railVerifyFactorIndex,
					QFVI_CALVER_TESTNUM_CALPOINT_MEAS);

			snprintf(logString, sizeof(logString),
					"Positive balanced rail: %gV", railPos);
			for (channel = g_firstChannelTested; channel <= g_lastChannelTested; channel++) {
				double simVal = railPos;
				QfviVMeasSamples PosQfviMeasSamples(slot, channel,
				/* simvalue    */simVal,
				/* num_samples */QFVI_RAIL_SAMPLE_COUNT,
				/* interval    */railSamplePeriod);
				PosQfviMeasSamples.CollectSamples();

				overall_result &= PosQfviMeasSamples.Datalog(logString);
			}

		} // end for (railVerifyFactorIndex)

		for (railVerifyFactorIndex = 0; railVerifyFactorIndex
				< NUMBER_OF_RAIL_VERIFY_VOLTAGES; railVerifyFactorIndex++) {
			if (HasUserRequestedReset())
				break;

			////////////////////////////////////////////////////////////////////
			// Negative Rail Balanced Voltage
			// Parallel setup, serial measurement
			//
			// Set both Positive and Negative rails
			// Set Measure to the negative rail

			double vrfpointVolts = QFVI_CAL_RAIL_VOLTAGE_MAX
					* railVerifyFactors[railVerifyFactorIndex];

			for (channel = lastChannel; channel >= 1; channel--) {
				qfvi->SetPowerRails(slot, channel, -vrfpointVolts, vrfpointVolts);
				qfvi->SetMeasure(slot, channel, QFVI_MODE_NEG_RAIL,
						static_cast<float> (-vrfpointVolts), TRUE);
			}
			qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
			for (channel = lastChannel; channel >= 1; channel--) {
				// Get the actual rail value from the driver (after the ~9V offset)
				railNeg = qfvi->GetPowerSupplyProgrammedVoltage(slot, channel,
						QFVI_RAIL_NEG);
				qfvi->SetMeasure(slot, channel, QFVI_MODE_NEG_RAIL,
						static_cast<float> (-railNeg), TRUE);
				qfvi->WaitForRailsReady(slot, channel);
			}
			qfvi->WaitWithSlotWrite(1000 * rails_stable, slot);

			////////////////////////////////////////////////////////////////////
			// Serial (by Channel)
			// Measure and datalog the Negative rail Balanced Voltage

			SetLogger.TargetAndBounds(RAIL_BALANCED_TEST, (QFVI_RANGES) 0,
					-railNeg);
			SetLogger.TestID(QFVI_MODE_NEG_RAIL, railVerifyFactorIndex,
					QFVI_CALVER_TESTNUM_CALPOINT_MEAS);

			snprintf(logString, sizeof(logString),
					"Negative balanced rail: %gV", -railNeg);
			for (channel = g_firstChannelTested; channel <= g_lastChannelTested; channel++) {
				double simVal = -railNeg;
				QfviVMeasSamples NegQfviMeasSamples(slot, channel,
				/* simvalue    */simVal,
				/* num_samples */QFVI_RAIL_SAMPLE_COUNT,
				/* interval    */railSamplePeriod);
				NegQfviMeasSamples.CollectSamples();

				overall_result &= NegQfviMeasSamples.Datalog(logString);
			}

		} // end for (railVerifyFactorIndex)

		////////////////////////////////////////////////////////////////////
		// Rail Positive Stacked Verify
		////////////////////////////////////////////////////////////////////

		// Put the rails in positive stacked mode (-1V,+60V)

		for (channel = lastChannel; channel >= 1; channel--) {
			qfvi->SetPowerRails(slot, channel, -1.0, QFVI_VERIFY_RAIL_VOLTAGE_MAX);
			qfvi->SetMeasure(slot, channel, QFVI_MODE_POS_RAIL, QFVI_VERIFY_RAIL_VOLTAGE_MAX, TRUE);
		}
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
		for (channel = lastChannel; channel >= 1; channel--) {
			qfvi->WaitForRailsReady(slot, channel);
		}

		for (railVerifyFactorIndex = 0; railVerifyFactorIndex
				< NUMBER_OF_RAIL_VERIFY_POS_VOLTAGES; railVerifyFactorIndex++) {
			if (HasUserRequestedReset())
				break;

			double vrfpointVolts = (QFVI_VERIFY_RAIL_VOLTAGE_MAX
					* railVerifyFactorsPos[railVerifyFactorIndex]);

			for (channel = lastChannel; channel >= 1; channel--) {
				qfvi->SetPowerRails(slot, channel, -1.0, vrfpointVolts);
				qfvi->SetMeasure(slot, channel, QFVI_MODE_POS_RAIL,
						static_cast<float> (vrfpointVolts), TRUE);
			}
			qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
			for (channel = lastChannel; channel >= 1; channel--) {
				railPos = qfvi->GetPowerSupplyProgrammedVoltage(slot, channel,
						QFVI_RAIL_POS);
				railNeg = qfvi->GetPowerSupplyProgrammedVoltage(slot, channel,
						QFVI_RAIL_NEG);
				railPos += railNeg;
				qfvi->SetMeasure(slot, channel, QFVI_MODE_POS_RAIL,
						static_cast<float> (railPos), TRUE);
				qfvi->WaitForRailsReady(slot, channel);
			}
			qfvi->WaitWithSlotWrite(1000 * rails_stable, slot);

			SetLogger.TargetAndBounds(RAIL_STACKED_TEST, (QFVI_RANGES) 0,
					railPos);
			SetLogger.TestID(QFVI_MODE_POS_RAIL + 2, /* Stacked Positive rail */
				railVerifyFactorIndex, QFVI_CALVER_TESTNUM_CALPOINT_MEAS);

			double simVal = railPos;
			snprintf(logString, sizeof(logString),
					"Positive stacked rails: %gV", railPos);
			for (channel = g_firstChannelTested; channel <= g_lastChannelTested; channel++) {
				QfviVMeasSamples PosQfviMeasSamples(slot, channel,
				/* simvalue    */simVal,
				/* num_samples */QFVI_RAIL_SAMPLE_COUNT,
				/* interval    */railSamplePeriod);
				PosQfviMeasSamples.CollectSamples();

				overall_result &= PosQfviMeasSamples.Datalog(logString);
			}

		} // end for (railVerifyFactorIndex)

		////////////////////////////////////////////////////////////////////
		// Rail Negative Stacked Verify
		////////////////////////////////////////////////////////////////////

		// Put the rails in negative stacked mode (-60V,+1V)

		for (channel = lastChannel; channel >= 1; channel--) {
			qfvi->SetPowerRails(slot, channel, -QFVI_VERIFY_RAIL_VOLTAGE_MAX, 1.0);
			qfvi->SetMeasure(slot, channel, QFVI_MODE_NEG_RAIL,
					-QFVI_VERIFY_RAIL_VOLTAGE_MAX, TRUE);
		}
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
		for (channel = lastChannel; channel >= 1; channel--) {
			qfvi->WaitForRailsReady(slot, channel);
		}
		qfvi->WaitWithSlotWrite(1000 * rails_stable, slot);

		for (railVerifyFactorIndex = 0; railVerifyFactorIndex
				< NUMBER_OF_RAIL_VERIFY_NEG_VOLTAGES; railVerifyFactorIndex++) {
			if (HasUserRequestedReset())
				break;

			double vrfpointVolts = (QFVI_VERIFY_RAIL_VOLTAGE_MAX
					* railVerifyFactorsNeg[railVerifyFactorIndex]);

			for (channel = lastChannel; channel >= 1; channel--) {
				qfvi->SetPowerRails(slot, channel, vrfpointVolts, 1.0);
				qfvi->SetMeasure(slot, channel, QFVI_MODE_NEG_RAIL,
						static_cast<float> (vrfpointVolts), TRUE);
			}
			qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
			for (channel = lastChannel; channel >= 1; channel--) {
				railPos = qfvi->GetPowerSupplyProgrammedVoltage(slot, channel,
						QFVI_RAIL_POS);
				railNeg = qfvi->GetPowerSupplyProgrammedVoltage(slot, channel,
						QFVI_RAIL_NEG);
				railNeg += railPos;
				qfvi->SetMeasure(slot, channel, QFVI_MODE_NEG_RAIL,
						static_cast<float> (-railNeg), TRUE);
				qfvi->WaitForRailsReady(slot, channel);
			}
			qfvi->WaitWithSlotWrite(1000 * rails_stable, slot);

			SetLogger.TargetAndBounds(RAIL_STACKED_TEST, (QFVI_RANGES) 0,
					-railNeg);
			SetLogger.TestID(QFVI_MODE_NEG_RAIL + 2, /* Stacked Negative rail */
				railVerifyFactorIndex, QFVI_CALVER_TESTNUM_CALPOINT_MEAS);

			double simVal = -railNeg;
			snprintf(logString, sizeof(logString),
					"Negative stacked rails: %gV", -railNeg);
			for (channel = g_firstChannelTested; channel <= g_lastChannelTested; channel++) {
				QfviVMeasSamples NegQfviMeasSamples(slot, channel,
				/* simvalue    */simVal,
				/* num_samples */QFVI_RAIL_SAMPLE_COUNT,
				/* interval    */railSamplePeriod);
				NegQfviMeasSamples.CollectSamples();

				overall_result &= NegQfviMeasSamples.Datalog(logString);
			}

		} // end for (railVerifyFactorIndex)

	} // end if (g_doingVerify)

	////////////////////////////////////////////////////////////////////
	// Parallel shutdown
	//
	// Set both Positive and Negative rails to minimums
	// Set Measure to the negative rail

	for (channel = lastChannel; channel >= 1; channel--) {
		qfvi->SetPowerRails(slot, channel, -1.0, 1.0);
		qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN,  QFVI_RELAY_FORCE_CAL_L); // QFVI K17,etc
	}
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
	for (channel = lastChannel; channel >= 1; channel--) {
		qfvi->WaitForRailsReady(slot, channel);
	}
	qfvi->WaitWithSlotWrite(1000 * rail_setup, slot);

	qfvi->BoardInit(slot);

	return overall_result;
} // end RailVoltage()

static double GetThreshouldPoint(UINT slot, UINT channel, QFVI_RANGES range, bool neg, bool isTdHigh)
{
	QFVI_CHANNEL_MODE 		viMode 		= range < QFVI_RANGE_5A ? QFVI_MODE_VOLTAGE : QFVI_MODE_CURRENT;
	QFVI_TRANSIENT_STATUS 	trdStatus 	= isTdHigh ? QFVI_TRANSIENT_TRIP_HIGH : QFVI_TRANSIENT_TRIP_LOW;
	double 					step 		= range < QFVI_RANGE_5A ? 62.0 : qfvi->RangeMaximum(range);
	double 					threshould 	= step / 2;
	if ( neg )
	{
		threshould = -step / 2;
	}
	for (int i=0; i<16; i++)
	{
#if 0
		printf( "\t ##############  SetTransientDetect( sl %4d, chan %4d, viMode %3d, trdStatus %2d, threshould %10.6f\n",
				slot, channel, viMode, trdStatus, threshould, threshould);
#endif

		qfvi->SetTransientDetect(slot, channel, viMode, trdStatus, threshould, threshould);
		WaitWithSlotWrite(200, slot);
		step /= 2;
		qfvi->ClearTransientDetectAlarms (slot, channel);
		if (trdStatus == QFVI_TRANSIENT_TRIP_HIGH)
		{
			if (qfvi->TransientDetectAlarms( slot, channel) == QFVI_ALARM_TRANSIENT_HIGHLIMIT)
				threshould += step;
			else
				threshould -= step;
		}
		else if (trdStatus == QFVI_TRANSIENT_TRIP_LOW)
		{
			if (qfvi->TransientDetectAlarms( slot, channel) == QFVI_ALARM_TRANSIENT_LOWLIMIT)
				threshould -= step;
			else
				threshould += step;
		}
	}
#if 0
	printf( "   ###################   Threshold = %12.8f\n", threshould );
	printf( "\n" );
	printf( "\n" );
#endif
	return threshould;
}

//------------------------------------------------------------------------------
bool TransientDetectVoltage(UINT slot)
{
	bool overall_result = true;

	// disconnect all channels from calibration bus
	for (int channel = g_firstChannelTested; channel <= g_lastChannelTested; channel++)
	{
		qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H); // QFVI K1006, K2006, K3006 etc...
		qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); // QFVI K1007, K2007, K3007 etc...
	}

	PhxXAdapterUtils::controlXAdapterCalRelays(slot,
			true, // force_hi
			false, // sense_hi
			true, // force_low
			false, // sense_low
			false // guard_hi
	);
	qfvi->WaitWithSlotWrite(1000 * 10, slot);

	// connect System DVM (Voltage mode) to the CAL bus with reference to GND.
	g_dcv_meter->ConnectDVMVoltage(slot);
	qfvi->WaitWithSlotWrite(1000 * 10, slot);

	QFVI_RANGES vRange = QFVI_RANGE_60V;
	double rangeMax = qfvi->RangeMaximum(vRange);
//	double measRangeHwMax = QfviGetFullScaleMVRangeValue(vRange);

	char title[256];
	snprintf(title, sizeof(title), "qfvi: Transient Detect Voltage");
	tester->DLogTestTitle(title);

	configVoltmeter(rangeMax, VOLTAGE_TRANSIENT_MEASURE);
	for (int channel = g_firstChannelTested; channel <= g_lastChannelTested; channel++)
	{
		qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H); // QFVI K1006, K2006, K3006 etc...
		qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); // QFVI K1007, K2007, K3007 etc...
		qfvi->WaitWithSlotWrite(1000 * 5, slot);

		int startCalPointIndex = g_doingCalibration ? 4 : 0; // if doing calibration set calibration point to 80% of range
		int endCalPointIndex   = g_doingCalibration ? 4 : NUMBER_OF_TRANSIENT_DETECT_VERIFY_FACTORS - 1;

		std::vector< double > calPoints;
		std::vector< double > posDmmV;
		std::vector< double > posVHigh;
		std::vector< double > posVLow;
		std::vector< double > negDmmV;
		std::vector< double > negVHigh;
		std::vector< double > negVLow;

		// Put the rails in positive mode
		qfvi->SetPowerRails(slot, channel, -1.0, QFVI_VERIFY_RAIL_VOLTAGE_MAX);
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
		qfvi->WaitForRailsReady(slot, channel);
		qfvi->SetIClamps(slot, channel, 0.010, -0.010, 0.050);
		qfvi->SetMeasure(slot, channel, QFVI_MODE_VOLTAGE,	static_cast<float> (rangeMax));
		for (int indexCalPoint = startCalPointIndex; indexCalPoint <= endCalPointIndex; indexCalPoint++)
		{
			// Force Positive voltage and
			// get transient detect value for High and Low comparators
			double calpointVolts = rangeMax * transientDetectVerifyFactors[indexCalPoint];
			double simVal = calpointVolts;
			DmmVoltageSamples PosDmmSamples(slot, channel,
					simVal, // simvalue
					rangeMax, // dvmRange
					VOLTAGE_TRANSIENT_MEASURE);

			qfvi->SetVoltage(slot, channel, calpointVolts, rangeMax, QFVI_AMP_METER_COMP_OFF);
			qfvi->GateOn(slot, channel);
			qfvi->WaitWithSlotWrite(1000 * 2, slot);
			PosDmmSamples.CollectSamples();
			double dmmMeasVPos = PosDmmSamples.ComputeAverage();
			// High comparator positive value
			double highPosVal = GetThreshouldPoint(slot, channel, vRange, false, true);
			// Low comparator positive value
			double lowPosVal  = GetThreshouldPoint(slot, channel, vRange, false, false);

			qfvi->SetVoltage(slot, channel, 0.0, rangeMax, QFVI_AMP_METER_COMP_OFF);
			qfvi->GateOff	(slot, channel);
			qfvi->WaitWithSlotWrite(1000 * 2, slot);

			posDmmV .push_back( dmmMeasVPos );
			posVHigh.push_back( highPosVal );
			posVLow .push_back( lowPosVal );
			calPoints.push_back( calpointVolts );
		}

		// Put the rails in negative mode
		qfvi->SetPowerRails(slot, channel, -QFVI_VERIFY_RAIL_VOLTAGE_MAX, 1.0);
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
		qfvi->WaitForRailsReady(slot, channel);
		qfvi->SetIClamps(slot, channel, 0.010, -0.010, 0.050);
		qfvi->SetMeasure(slot, channel, QFVI_MODE_VOLTAGE,	static_cast<float> (rangeMax));
		for (int indexCalPoint = startCalPointIndex; indexCalPoint <= endCalPointIndex; indexCalPoint++)
		{
			// Force Negative voltage and
			// get transient detect value for High and Low comparators
			double calpointVolts = -rangeMax * transientDetectVerifyFactors[indexCalPoint];
			if (fabs(calpointVolts) < rangeMax * 0.001) // minimal calpointVolts value is equal to (rangeMax * 0.1)
			{
				negDmmV .push_back( 0.0 );
				negVHigh.push_back( 0.0 );
				negVLow .push_back( 0.0 );
				continue;
			}
			double simVal = calpointVolts;

			DmmVoltageSamples NegDmmSamples(slot, channel,
					simVal, // simvalue
					rangeMax, // dvmRange
					VOLTAGE_TRANSIENT_MEASURE);

			qfvi->SetVoltage(slot, channel, calpointVolts, rangeMax, QFVI_AMP_METER_COMP_OFF);
			qfvi->GateOn(slot, channel);
			qfvi->WaitWithSlotWrite(1000 * 2, slot);
			NegDmmSamples.CollectSamples();
			double dmmMeasVNeg = NegDmmSamples.ComputeAverage();
			// High comparator negative value
			double highNegVal = GetThreshouldPoint(slot, channel, vRange, true, true);
			// Low comparator negative value
			double lowNegVal  = GetThreshouldPoint(slot, channel, vRange, true, false);

			qfvi->SetVoltage(slot, channel, 0.0, rangeMax, QFVI_AMP_METER_COMP_OFF);
			qfvi->GateOff(slot, channel);
			qfvi->WaitWithSlotWrite(1000 * 2, slot);

			negDmmV .push_back( dmmMeasVNeg );
			negVHigh.push_back( highNegVal );
			negVLow .push_back( lowNegVal );
		}

		for (int indexCalPoint = startCalPointIndex, idx = 0; indexCalPoint <= endCalPointIndex; indexCalPoint++, idx++)
		{
			double calpointVolts = rangeMax * transientDetectVerifyFactors[indexCalPoint];

			double tolerance = g_doingCalibration ? (fabs(calpointVolts) * 0.05) : (fabs(calpointVolts) * 0.001 + 0.1); // DC accuracy = (0.1% + 100mV)
			double lowLimit  = -tolerance;
			double highLimit =  tolerance;

			double	highPosVal	= posVHigh[ idx ];
			double	lowPosVal	= posVLow [ idx ];
			double	dmmMeasVPos	= posDmmV [ idx ];
			double	highNegVal	= negVHigh[ idx ];
			double	lowNegVal	= negVLow [ idx ];
			double	dmmMeasVNeg	= negDmmV [ idx ];

			calpointVolts = fabs(calpointVolts);
			char loggerString[256];
			snprintf(loggerString, sizeof(loggerString), "Transient Detect High Comparator Positive Voltage Error, CalPoint %10.6f V, channel %d", calpointVolts, channel);
			bool channelPassed = tester->DLog( (indexCalPoint * 100000) /*testID*/, loggerString, highPosVal - dmmMeasVPos, lowLimit, highLimit, U_V, "", slot, channel);

			bool isCalPointZero = calpointVolts < rangeMax * 0.001;
			if (!isCalPointZero)
			{
				snprintf(loggerString, sizeof(loggerString), "Transient Detect High Comparator Negative Voltage Error, CalPoint %10.6f V, channel %d", -calpointVolts, channel);
				channelPassed &= tester->DLog(-1000 /*testID*/, loggerString, highNegVal - dmmMeasVNeg, lowLimit, highLimit, U_V, "", slot, channel);
			}

			snprintf(loggerString, sizeof(loggerString), "Transient Detect Low  Comparator Positive Voltage Error, CalPoint %10.6f V, channel %d", calpointVolts, channel);
			channelPassed &= tester->DLog(-1000 /*testID*/, loggerString, lowPosVal - dmmMeasVPos, lowLimit, highLimit, U_V, "", slot, channel);

			if (!isCalPointZero)
			{
				snprintf(loggerString, sizeof(loggerString), "Transient Detect Low  Comparator Negative Voltage Error, CalPoint %10.6f V, channel %d", -calpointVolts, channel);
				channelPassed &= tester->DLog(-1000 /*testID*/, loggerString, lowNegVal - dmmMeasVNeg, lowLimit, highLimit, U_V, "", slot, channel);
			}

			if (g_doingCalibration) {
				// Store Transient Detect Voltage cal factors
				if (channelPassed)
				{
					double tdOffsetHigh = ((dmmMeasVPos + dmmMeasVNeg) - (highPosVal + highNegVal)) / 2;
					double tdGainHigh   = (highPosVal - highNegVal) / (dmmMeasVPos - dmmMeasVNeg);
					double tdOffsetLow  = ((dmmMeasVPos + dmmMeasVNeg) - (lowPosVal + lowNegVal)) / 2;
					double tdGainLow    = (lowPosVal - lowNegVal) / (dmmMeasVPos - dmmMeasVNeg);

					char statusString[256];
					snprintf(statusString, sizeof(statusString), "qfvi->SetTransientDetectHighOffset function, Transient Detect Voltage Offset");
					overall_result &= CheckStatus(slot, channel, statusString, qfvi->SetTransientDetectHighOffset(slot, channel, QFVI_RANGE_60V, tdOffsetHigh));

					snprintf( statusString, sizeof(statusString), "qfvi->SetTransientDetectHighGain function, Transient Detect Voltage Gain");
					overall_result &= CheckStatus(slot, channel, statusString, qfvi->SetTransientDetectHighGain(slot, channel, QFVI_RANGE_60V, tdGainHigh));

					snprintf(statusString, sizeof(statusString), "qfvi->SetTransientDetectLowOffset function, Transient Detect Voltage Offset");
					overall_result &= CheckStatus(slot, channel, statusString, qfvi->SetTransientDetectLowOffset(slot, channel, QFVI_RANGE_60V, tdOffsetLow));

					snprintf( statusString, sizeof(statusString), "qfvi->SetTransientDetectLowGain function, Transient Detect Voltage Gain");
					overall_result &= CheckStatus(slot, channel, statusString, qfvi->SetTransientDetectLowGain(slot, channel, QFVI_RANGE_60V, tdGainLow));
				}
			}
		}

		qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H); // QFVI K1006, K2006, K3006 etc...
		qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); // QFVI K1007, K2007, K3007 etc...
		qfvi->WaitWithSlotWrite(1000 * 5, slot);
	} // channel
	qfvi->WaitWithSlotWrite(1000 * 10, slot);

	g_dcv_meter->DisconnectDVM(slot);
	qfvi->WaitWithSlotWrite(1000 * 10, slot);

	PhxXAdapterUtils::controlXAdapterCalRelays(slot, false);
	qfvi->WaitWithSlotWrite(1000 * 10, slot);

	return overall_result;
}

//------------------------------------------------------------------------------
bool TransientDetectCurrent(UINT slot)
{
    using namespace LTXC::THCTL::SEG2::THC;

	bool overall_result = true;

	for (int channel = g_firstChannelTested; channel <= g_lastChannelTested; channel++)
	{
		qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H); // QFVI K1006, K2006, K3006 etc...
		qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); // QFVI K1007, K2007, K3007 etc...
	}

	QFVI_RANGES voltageRange = QFVI_RANGE_10V;
	double voltageRangeMax = qfvi->RangeMaximum(voltageRange);
	double voltageClamp = 8.25; // Volts
	double voltageRails = 8.25; // Volts

	// This loop sets the rails for all channels, in balanced mode
	// including the ones that are not being tested.

	for (int railChan = 1; railChan <= 8; railChan++) {
		qfvi->GateOff(slot, railChan);
		qfvi->SetVClamps(slot, railChan, voltageClamp, -voltageRangeMax, voltageRangeMax);
		qfvi->SetPowerRails(slot, railChan, -voltageRails, voltageRails);
		}
	qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
	for (int railChan = 1; railChan <= 8; railChan++) 
	{
		qfvi->WaitForRailsReady(slot, railChan);
	}
#if 0
	qfvi->WaitWithSlotWrite(1000 * rail_setup, slot);
#endif

	for (int rng = QFVI_RANGE_5A; rng <= QFVI_RANGE_5UA; rng++)
	{
		if (HasUserRequestedReset())
			break;

		QFVI_RANGES currentRange = static_cast<QFVI_RANGES> (rng);
		if ((g_UserSelected_Range != -1) && (g_UserSelected_Range != currentRange))
			continue;

		const char *rangeName = rangeNames[currentRange];
		char title[128];
		snprintf(title, sizeof(title), "qfvi: Transient Detect Current %s",
				rangeName);
		tester->DLogTestTitle(title);

		double rangeMax = QfviGetRangeValue(currentRange);

		double dmmRange = rangeMax;
		if (dmmRange > 0.8)
			dmmRange = 0.8;

		// Configure the current-sensing shunt resistors

		QFVI_CALVER_SSBA_SHUNT_TYPE selected_shunt;
		switch (currentRange) {
		case QFVI_RANGE_5UA: // DVM measure V across 200K shunt
			selected_shunt = QFVI_CALVER_SSBA_SHUNT_200K;
			ConnectDvmAmmeter(selected_shunt); // SSBA K3,K4,K17,K18,K21 (K20,K22 open)
			// open THCTL R_BHF_DHI and close O_BHF_DHF - SPR 154857
			PhxXAdapterUtils::PhxWriteReg(TH_DC_DMM, slot < 32? 30 : 62, 2, TH_DC_DMM_R_BHF_DHI_WE | TH_DC_DMM_O_BHF_DHF_WE | TH_DC_DMM_O_BHF_DHF);
			// open THCTL O_MHF_BHF - SPR 154857
			PhxXAdapterUtils::PhxWriteReg(TH_DC_VMTR, slot < 32? 30 : 62, 2, TH_DC_VMTR_O_MHF_BHF_WE);
			break;

		case QFVI_RANGE_50UA: // DVM measure V across 20K shunt
			selected_shunt = QFVI_CALVER_SSBA_SHUNT_20K;
			ConnectDvmAmmeter(selected_shunt); // SSBA K3,K4,K17,K18,K22 (K20,K21 open)
			// open THCTL R_BHF_DHI and close O_BHF_DHF - SPR 154857
			PhxXAdapterUtils::PhxWriteReg(TH_DC_DMM, slot < 32? 30 : 62, 2, TH_DC_DMM_R_BHF_DHI_WE | TH_DC_DMM_O_BHF_DHF_WE | TH_DC_DMM_O_BHF_DHF);
			// open THCTL O_MHF_BHF - SPR 154857
			PhxXAdapterUtils::PhxWriteReg(TH_DC_VMTR, slot < 32? 30 : 62, 2, TH_DC_VMTR_O_MHF_BHF_WE);
			break;

		default: // DVM measure I (low-impedance DMM)
			selected_shunt = QFVI_CALVER_SSBA_SHUNT_NONE;
			ConnectDvmAmmeter(selected_shunt); // SSBA K3,K4,K17,K20 (K18,K21,K22 open)

			// SPR 132069 - Change DVM range now to avoid hot switching
			SetDmmCurrentRange(dmmRange, CURRENT_TRANSIENT_MEASURE);
			// open THCTL O_BHF_DHF - SPR 154857
			PhxXAdapterUtils::PhxWriteReg(TH_DC_DMM, slot < 32? 30 : 62, 2, TH_DC_DMM_O_BHF_DHF_WE);
			// open THCTL O_MHF_BHF - SPR 154857
			PhxXAdapterUtils::PhxWriteReg(TH_DC_VMTR, slot < 32? 30 : 62, 2, TH_DC_VMTR_O_MHF_BHF_WE);
			break;
		}
		qfvi->WaitWithSlotWrite(1000 * 5, slot);

		PhxXAdapterUtils::controlXAdapterCalRelays(slot,
				true, // force_hi
				false, // sense_hi
				true, // force_low
				false, // sense_low
				false // guard_hi
		);
		qfvi->WaitWithSlotWrite(1000 * 2, slot);

		for (int railChan = 1; railChan <= 8; railChan++) {
			qfvi->GateOff(slot, railChan);
			qfvi->SetCurrent(slot, railChan, 0.0, rangeMax, QFVI_AMP_METER_COMP_OFF);
		}
		qfvi->WaitWithSlotWrite(1000 * 2, slot);

		for (int channel = g_firstChannelTested; channel <= g_lastChannelTested; channel++)
		{
			qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H); // QFVI K1006, K2006, K3006 etc...
			qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L); // QFVI K1007, K2007, K3007 etc...
			qfvi->WaitWithSlotWrite(1000 * 5, slot);

			int startCalPointIndex = g_doingCalibration ? 0 : 1; // if doing calibration set calibration point to 80% of range
			int endCalPointIndex = (rng == QFVI_RANGE_5A) ? NUMBER_OF_TRANSIENT_DETECT_VERIFY_FACTORS_5A - 1 : NUMBER_OF_TRANSIENT_DETECT_VERIFY_FACTORS_CURRENT - 1;
			if (g_doingCalibration)
				endCalPointIndex = 0;

			configAmmeter(dmmRange, selected_shunt, CURRENT_TRANSIENT_MEASURE);
			for (int indexCalPoint = startCalPointIndex; indexCalPoint <= endCalPointIndex; indexCalPoint++)
			{
				// Force Positive voltage and
				// get transient detect value for High and Low comparators
				double calPointCurrent = (rng == QFVI_RANGE_5A) ? rangeMax * transientDetectVerifyFactors_5A[indexCalPoint]
				                                                : rangeMax * transientDetectVerifyFactorsCurrent[indexCalPoint];
				bool isCalPointZero = (calPointCurrent < rangeMax * 0.001); // minimal calPointCurrent value is equal to (rangeMax * 0.07)
				DmmCurrentSamples PosDmmSamples(slot, channel,
						calPointCurrent,         // simvalue
						dmmRange,                // dvmRange
						g_ssbaShuntConnection,   // shunt
						DMM_IMEAS_SAMPLE_COUNT, // num_samples
						CURRENT_TRANSIENT_MEASURE);

				// Force the test current
				qfvi->SetMeasure(slot, channel, QFVI_MODE_CURRENT, static_cast<float> (rangeMax));
				qfvi->SetCurrent(slot, channel, calPointCurrent, rangeMax, QFVI_AMP_METER_COMP_OFF);
#if 0
				qfvi->WaitForPulseReady(slot, channel);
#endif
				qfvi->GateOn(slot, channel);
				qfvi->WaitWithSlotWrite(1000 * 2, slot);

				PosDmmSamples.CollectSamples();
				double dmmMeasIPos = PosDmmSamples.ComputeAverage();
				// High comparator positive value
				double highPosVal = GetThreshouldPoint(slot, channel, static_cast<QFVI_RANGES> (rng), false, true);
				// Low comparator positive value
				double lowPosVal  = GetThreshouldPoint(slot, channel, static_cast<QFVI_RANGES> (rng), false, false);

				qfvi->SetCurrent(slot, channel, 0.0, rangeMax, QFVI_AMP_METER_COMP_OFF);
#if 0
				qfvi->WaitForPulseReady(slot, channel);
#endif
				qfvi->GateOff(slot, channel);
				qfvi->WaitWithSlotWrite(1000 * 2, slot);

				// Force Negative voltage and
				// get transient detect value for High and Low comparators
				double dmmMeasINeg = 0.0;
				double highNegVal  = 0.0;
				double lowNegVal   = 0.0;
				calPointCurrent = -calPointCurrent;
				DmmCurrentSamples NegDmmSamples(slot, channel,
						calPointCurrent,         // simvalue
						dmmRange,                // dvmRange
						g_ssbaShuntConnection,   // shunt
						DMM_IMEAS_SAMPLE_COUNT, // num_samples
						CURRENT_TRANSIENT_MEASURE);

				if (!isCalPointZero)
				{
					// Force the test current
					qfvi->SetCurrent(slot, channel, calPointCurrent, rangeMax, QFVI_AMP_METER_COMP_OFF);
#if 0
					qfvi->WaitForPulseReady(slot, channel);
#endif
					qfvi->GateOn(slot, channel);
					qfvi->WaitWithSlotWrite(1000 * 2, slot);

					NegDmmSamples.CollectSamples();
					dmmMeasINeg = NegDmmSamples.ComputeAverage();
					// High comparator positive value
					highNegVal = GetThreshouldPoint(slot, channel, static_cast<QFVI_RANGES> (rng), true, true);
					// Low comparator positive value
					lowNegVal  = GetThreshouldPoint(slot, channel, static_cast<QFVI_RANGES> (rng), true, false);

					qfvi->SetCurrent(slot, channel, 0.0, rangeMax, QFVI_AMP_METER_COMP_OFF);
#if 0
					qfvi->WaitForPulseReady(slot, channel);
#endif
					qfvi->GateOff(slot, channel);
					qfvi->WaitWithSlotWrite(1000 * 2, slot);
				}

				double acc = 0.05; // DC accuracy = 5% of range
				if (g_doingVerify && ((rng == QFVI_RANGE_50UA) || (rng == QFVI_RANGE_5UA)) )
					acc = 0.1;
				double tolerance = g_doingCalibration ? (rangeMax * 0.1) : (rangeMax * acc); // DC accuracy = 5% of range
				double lowLimit  = -tolerance;
				double highLimit =  tolerance;

				calPointCurrent = fabs(calPointCurrent);
				char loggerString[256];
				snprintf(loggerString, sizeof(loggerString), "Transient Detect High Comparator Positive Current Error, Current Range %9.6f A, CalPoint %10.7f A, channel %d",
						rangeMax, calPointCurrent, channel);
				bool channelPassed = tester->DLog( (((rng -QFVI_RANGE_5A) * 100000) + (indexCalPoint * 10000)) /*testID*/, loggerString, highPosVal - dmmMeasIPos,
						lowLimit, highLimit, U_A, "", slot, channel);

				if (!isCalPointZero)
				{
					snprintf(loggerString, sizeof(loggerString), "Transient Detect High Comparator Negative Current Error, Current Range %9.6f A, CalPoint %10.7f A, channel %d",
							rangeMax, -calPointCurrent, channel);
					channelPassed &= tester->DLog(-1000 /*testID*/, loggerString, highNegVal - dmmMeasINeg,
							lowLimit, highLimit, U_A, "", slot, channel);
				}

				snprintf(loggerString, sizeof(loggerString), "Transient Detect Low  Comparator Positive Current Error, Current Range %9.6f A, CalPoint %10.7f A, channel %d",
						rangeMax, calPointCurrent, channel);
				channelPassed &= tester->DLog(-1000 /*testID*/, loggerString, lowPosVal - dmmMeasIPos,
						lowLimit, highLimit, U_A, "", slot, channel);

				if (!isCalPointZero)
				{
					snprintf(loggerString, sizeof(loggerString), "Transient Detect Low  Comparator Negative Current Error, Current Range %9.6f A, CalPoint %10.7f A, channel %d",
							rangeMax, -calPointCurrent, channel);
					channelPassed &= tester->DLog(-1000 /*testID*/, loggerString, lowNegVal - dmmMeasINeg,
							lowLimit, highLimit, U_A, "", slot, channel);
				}

				if (g_doingCalibration)
				{
					// Store Transient Detect Voltage cal factors
					if (channelPassed)
					{
						double tdOffsetHigh = ((dmmMeasIPos + dmmMeasINeg) - (highPosVal + highNegVal)) / 2;
						double tdGainHigh   = (highPosVal - highNegVal) / (dmmMeasIPos - dmmMeasINeg);
						double tdOffsetLow  = ((dmmMeasIPos + dmmMeasINeg) - (lowPosVal + lowNegVal)) / 2;
						double tdGainLow    = (lowPosVal - lowNegVal) / (dmmMeasIPos - dmmMeasINeg);

						char statusString[256];
						snprintf(statusString, sizeof(statusString),
								"qfvi->SetTransientDetectHighOffset function, Transient Detect Current Offset");
						overall_result &= CheckStatus(slot, channel, statusString,
								qfvi->SetTransientDetectHighOffset(slot, channel, static_cast<QFVI_RANGES> (rng), tdOffsetHigh));

						snprintf(
								statusString, sizeof(statusString),
								"qfvi->SetTransientDetectHighGain function, Transient Detect Current Gain");
						overall_result &= CheckStatus(slot, channel, statusString,
								qfvi->SetTransientDetectHighGain(slot, channel, static_cast<QFVI_RANGES> (rng), tdGainHigh));

						snprintf(statusString, sizeof(statusString),
								"qfvi->SetTransientDetectLowOffset function, Transient Detect Current Offset");
						overall_result &= CheckStatus(slot, channel, statusString,
								qfvi->SetTransientDetectLowOffset(slot, channel, static_cast<QFVI_RANGES> (rng), tdOffsetLow));

						snprintf(
								statusString, sizeof(statusString),
								"qfvi->SetTransientDetectLowGain function, Transient Detect Current Gain");
						overall_result &= CheckStatus(slot, channel, statusString,
								qfvi->SetTransientDetectLowGain(slot, channel, static_cast<QFVI_RANGES> (rng), tdGainLow));
					}
				}
			}

			qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H); // QFVI K1006, K2006, K3006 etc...
			qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L); // QFVI K1007, K2007, K3007 etc...
			qfvi->WaitWithSlotWrite(1000 * 5, slot);
		} // channel
		PhxXAdapterUtils::PhxWriteReg(TH_DC_DMM, slot < 32? 30 : 62, 2, TH_DC_DMM_O_BHF_DHF_WE);
		g_dcv_meter->DisconnectDVM(slot);
		qfvi->WaitWithSlotWrite(1000 * 10, slot);

		PhxXAdapterUtils::controlXAdapterCalRelays(slot, false);
		qfvi->WaitWithSlotWrite(1000 * 10, slot);
	} // range

	return overall_result;
}

//------------------------------------------------------------------------------
bool	 TransientDetectOverShoot( UINT slot )
{
	char 	msg[256];
	bool 	overall_result 	= true;
	int 	channel 		= 0;
	int 	alarmState 		= 0;
	int		relay_time 		= 2000;	//	usec
	int 	setup_time 		= 2000;

	int 	StartChannel = g_firstChannelTested;
	int 	EndChannel 	 = g_lastChannelTested;

	if (!g_sysPhx)
	{
		return CCV_PASSED;
	}

	enum	THCTL_RESISTORS
	{
		REF_R80K = 0,
		REF_R10K,
		REF_R1K,
		REF_R100,
		REF_R10,
		REF_HIZ
	};

	char title[128];
	snprintf(title, sizeof(title), "qfvi: Voltage Transient Fast Load Impedance Change" );
	tester->DLogTestTitle(title);

	StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

	// Initialize board
	qfvi-> BoardInit(slot);
	qfvi-> UseCalibrationBus(slot);
	qfvi->WaitWithSlotWrite(RAIL_TIME * 1000, slot);

	/* Connect the QFVI to the CAL bus */
	PhxXAdapterUtils::controlXAdapterCalRelays(slot,
		true,  	// force_hi,
		true, 	// sense_hi,
		true,  	// force_low,
		true, 	// sense_low,
		false  	// guard_hi
	);
	qfvi->WaitWithSlotWrite(relay_time, slot);

	//////////////////////////////////////////////////////////////////////////////
	//
	//		4.1.5.1.	Fast Load Impedance Change - Voltage Transient
	//
	//////////////////////////////////////////////////////////////////////////////
	//
	for (channel = StartChannel ; channel <= EndChannel ; channel++)
	{
		if (RESET_PUSHED)
			break;

		double 	vmax 	 	= 20.0;
		double 	vLimHigh 	= 0.600;
		double 	vLimLow  	= -vLimHigh;
		double 	forceV 	 	= 0.450;
		int		fifo_count 	= 0;
		double	iMeas 		= -1.0;

		// Connect Channel LF to GND
		qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);
		qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L);
		qfvi->WaitWithSlotWrite(relay_time, slot);

		qfvi->Connect( slot, channel, QFVI_LOCAL );

		//	RHF_BHF and RLF_BHF  ( K20 and K21 )
		g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x30000);
		g_pmu->close_relay_analog_bus_lo(slot, g_pmuChan1, 0x30000);

		// Set the Rail supply voltage to -1/60V
		qfvi-> SetPowerRails(slot, channel, -vmax, vmax);
		qfvi->WaitWithSlotWrite(RAIL_TIME * 1000, slot);

		qfvi -> WaitForRailsReady(slot, channel);

		// Set Band Width (BW) and Cap Compensation (CC) gain
		qfvi-> SetBandWidth(slot, channel, 160000.0, 0.0); // Set BW to 160K, CC to 0

		// Set Clamps
		qfvi-> SetIClamps(slot, channel, 50.0e-3, -50.0e-3, 50.0e-3);
		qfvi-> SetVClamps(slot, channel, 20.0, -20.0, vmax);

//	#define	MARGINNING
#ifdef	MARGINNING
	for ( int idx = 0; idx <= 100; idx++ )
	{
#endif
		qfvi-> SetVoltage(slot, channel, 0.0, vmax, QFVI_AMP_METER_COMP_OFF);
		qfvi->WaitWithSlotWrite(setup_time, slot);

		g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x20000 | REF_R10 );		//	connect 10 Ohm
		qfvi->WaitWithSlotWrite(relay_time, slot);

		/* Test +Voltage Alarm in FV mode */
		qfvi-> SetVoltage(slot, channel, forceV, vmax, QFVI_AMP_METER_COMP_OFF);
		qfvi-> GateOn(slot, channel);
		qfvi->WaitWithSlotWrite( 1000, slot);		//	1 msec

		qfvi->SetMeasure( slot, channel, QFVI_MODE_CURRENT, 50.0e-3 );
		qfvi->MeasureSetup( slot, channel, QFVI_INTERNAL, 4, 4.0e-6, SYNCBUS_LINE_1, TRUE );
		qfvi->WaitWithSlotWrite( 100, slot);		//	100 usec
		fifo_count = qfvi->ReadSampleCount( slot, channel );
		iMeas = -1.0;
		if ( fifo_count > 0 )
		{
			iMeas = qfvi->ReadMeasuredAverage( slot, channel, fifo_count );
		}
		vLimHigh =  forceV + fabs(iMeas) * 10.08 - 0.15;
#ifdef	MARGINNING
		vLimHigh *= idx / 50.0; 
#endif
		vLimLow  = -vLimHigh;

		qfvi->SetTransientDetect(slot, channel, QFVI_MODE_VOLTAGE, QFVI_TRANSIENT_TRIP_BOTH, vLimHigh, vLimLow);
		qfvi->WaitWithSlotWrite( 100, slot);		//	100 usec
		qfvi->ClearTransientDetectAlarms( slot, channel);
		qfvi->WaitWithSlotWrite( 100, slot);		//	100 usec
		if (EVt_CONNECTED_TO_TESTER)
		{
			alarmState = qfvi->TransientDetectAlarms( slot, channel);
		}
		else
		{
			alarmState = QFVI_TRANSIENT_ALARM_NONE;
		}
		// TestID's start over on each channel
		snprintf(msg, sizeof(msg), "Positive Voltage Fast Load Impedance : Clear Detector");
		overall_result &= tester->DLog(1000, msg, alarmState, QFVI_TRANSIENT_ALARM_NONE, QFVI_TRANSIENT_ALARM_NONE, U_INT, "", slot, channel);

#ifdef	MARGINNING
		if ( idx == 0 )
		{
			printf ( " ++++++++++  slot %3d channel %3d : iMeas %9.6f : vLimHigh %7.4f  vLimLow %7.4f\n", 
				slot, channel, iMeas, vLimHigh, vLimLow );
		}
		else
		{
			printf ( "                                  : iMeas %9.6f : vLimHigh %7.4f  vLimLow %7.4f\n", 
				iMeas, vLimHigh, vLimLow );
		}
#endif

		g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x20000 | REF_R80K);		//	connect 80 kOhm
		qfvi->WaitWithSlotWrite( 100, slot);		//	100 usec
		if (EVt_CONNECTED_TO_TESTER)
		{
			alarmState = qfvi->TransientDetectAlarms( slot, channel);
		}
		else
		{
			alarmState = QFVI_ALARM_TRANSIENT_HIGHLIMIT;
		}
		qfvi->GateOff( slot, channel);
		qfvi->WaitWithSlotWrite( 1000, slot);		//	1 msec

		// TestID's start over on each channel
		snprintf(msg, sizeof(msg), "Positive Voltage Fast Load Impedance : Set High Limit");
		overall_result &= tester->DLog(1001, msg, alarmState, QFVI_ALARM_TRANSIENT_HIGHLIMIT, QFVI_ALARM_TRANSIENT_HIGHLIMIT, U_INT, "", slot, channel);

		///////////////////////////////////////////////////////////////

		g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x20000 | REF_R10);	//	re-connect 10 ohm
		qfvi-> SetVoltage(slot, channel, -forceV, vmax, QFVI_AMP_METER_COMP_OFF);
		qfvi-> GateOn(slot, channel);
		qfvi->WaitWithSlotWrite( 1000, slot);		//	1 msec

		qfvi->MeasureSetup( slot, channel, QFVI_INTERNAL, 4, 4.0e-6, SYNCBUS_LINE_1, TRUE );
		qfvi->WaitWithSlotWrite( 100, slot);		//	100 usec
		fifo_count = qfvi->ReadSampleCount( slot, channel );
		iMeas = -1.0;
		if ( fifo_count > 0 )
		{
			iMeas = qfvi->ReadMeasuredAverage( slot, channel, fifo_count );
		}
		vLimHigh =  forceV + fabs(iMeas) * 10.08 - 0.15;
#ifdef	MARGINNING
		vLimHigh *= idx / 50.0; 
#endif
		vLimLow  = -vLimHigh;

		qfvi->SetTransientDetect(slot, channel, QFVI_MODE_VOLTAGE, QFVI_TRANSIENT_TRIP_BOTH, vLimHigh, vLimLow);
		qfvi->WaitWithSlotWrite( 100, slot);		//	100 usec
		qfvi->ClearTransientDetectAlarms( slot, channel);
		qfvi->WaitWithSlotWrite( 100, slot);		//	100 usec
		if (EVt_CONNECTED_TO_TESTER)
		{
			alarmState = qfvi->TransientDetectAlarms( slot, channel);
		}
		else
		{
			alarmState = QFVI_TRANSIENT_ALARM_NONE;
		}
		// TestID's start over on each channel
		snprintf(msg, sizeof(msg), "Negative Voltage Fast Load Impedance : Clear Detector");
		overall_result &= tester->DLog(2000, msg, alarmState, QFVI_TRANSIENT_ALARM_NONE, QFVI_TRANSIENT_ALARM_NONE, U_INT, "", slot, channel);

#ifdef	MARGINNING
		if ( idx == 0 )
		{
			printf ( " ----------  slot %3d channel %3d : iMeas %9.6f : vLimHigh %7.4f  vLimLow %7.4f\n", 
				slot, channel, iMeas, vLimHigh, vLimLow );
		}
		else
		{
			printf ( "                                  : iMeas %9.6f : vLimHigh %7.4f  vLimLow %7.4f\n", 
				iMeas, vLimHigh, vLimLow );
		}
#endif

		g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x20000 | REF_R80K);		//	connect 80 kOhm
		qfvi->WaitWithSlotWrite( 100, slot);			//	100 usec
		if (EVt_CONNECTED_TO_TESTER)
		{
			alarmState = qfvi->TransientDetectAlarms( slot, channel);
		}
		else
		{
			alarmState = QFVI_ALARM_TRANSIENT_LOWLIMIT;
		}
		qfvi->GateOff( slot, channel);
		qfvi->WaitWithSlotWrite( 1000, slot);		//	1 msec
		g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x20000 | REF_R10);	//	re-connect 10 ohm

		// TestID's start over on each channel
		snprintf(msg, sizeof(msg), "Negative Voltage Fast Load Impedance : Set Low Limit");
		overall_result &= tester->DLog(2001, msg, alarmState, QFVI_ALARM_TRANSIENT_LOWLIMIT, QFVI_ALARM_TRANSIENT_LOWLIMIT, U_INT, "", slot, channel);

		///////////////////////////////////////////////////////////////

		qfvi-> SetVoltage(slot, channel, 0.0, vmax, QFVI_AMP_METER_COMP_OFF);
#ifdef	MARGINNING
	}
#endif

		//	RHF_BHF and RLF_BLF  ( K20 and K21 )
		g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 0x30000);
		g_pmu->open_relay_analog_bus_lo(slot, g_pmuChan1, 0x30000);

		qfvi->Disconnect( slot, channel );
		qfvi->WaitWithSlotWrite(relay_time, slot);

		//	BLF_GND
		g_pmu->open_local_ground_sense(slot);

	}

	g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 0x20000);			//	disconnect reference resistors (HiZ)


	//////////////////////////////////////////////////////////////////////////////
	//
	//		4.1.5.1.	Fast Load Impedance Change - Current Transient
	//
	//////////////////////////////////////////////////////////////////////////////
	//

	snprintf(title, sizeof(title), "qfvi: Current Transient Fast Load Impedance Change" );
	tester->DLogTestTitle(title);

	for (channel = StartChannel ; channel <= EndChannel ; channel++)
	{
		if (RESET_PUSHED)
			break;

		double 	vrmax 	 	= 25.0;
		double 	vmax 	 	= 10.0;
		double 	imax 	 	= 50.0e-3;
		double 	iLimHigh 	= 25.0e-3;
		double 	iLimLow  	= -iLimHigh;
		double 	forceI5	 	=  5.0e-3;
		double 	forceI50 	= 50.0e-3;
		int		fifo_count 	= 0;
		double	vMeas5 		= -1.0;
		double	vMeas50 		= -1.0;
		double	R100		= 0.0;
		double	R10			= 0.0;

		// Connect Channel LF to GND
		qfvi-> SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);
		qfvi-> SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L);
		qfvi-> WaitWithSlotWrite(relay_time, slot);

		qfvi-> Connect( slot, channel, QFVI_LOCAL );

		//	RHF_BHF and RLF_BLF  ( K20 and K21 )
		g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x30000);
		g_pmu->close_relay_analog_bus_lo(slot, g_pmuChan1, 0x30000);

		// Set the Rail supply voltage to -1/60V
		qfvi-> SetPowerRails(slot, channel, -vrmax, vrmax);
		qfvi-> WaitWithSlotWrite(RAIL_TIME * 1000, slot);

		qfvi -> WaitForRailsReady(slot, channel);

		// Set Band Width (BW) and Cap Compensation (CC) gain
		qfvi-> SetBandWidth(slot, channel, 160000.0, 0.0); // Set BW to 160K, CC to 0

		// Set Clamps
		qfvi-> SetIClamps(slot, channel, imax, -imax, imax );
		qfvi-> SetVClamps(slot, channel, vmax, -vmax, vmax);

//	#define	MARGINNING
#ifdef	MARGINNING
#if 0
	for ( int idx = 0; idx <= 100; idx++ )
#else
	double	iVal = 4.0e-3;
	for ( int idx = 0; iVal <= 30.0e-3; idx++, iVal += 0.1e-3 )
#endif
	{
#endif
		qfvi-> SetCurrent(slot, channel, 0.0, imax, QFVI_AMP_METER_COMP_OFF);
		qfvi-> WaitWithSlotWrite(setup_time, slot);

		g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x20000 | REF_R100 );	//	connect 100 Ohm
		qfvi-> WaitWithSlotWrite(relay_time, slot);

		/* Test +Current Alarm in FI mode */
		qfvi-> SetCurrent(slot, channel, forceI5, imax, QFVI_AMP_METER_COMP_OFF);
		qfvi-> GateOn(slot, channel);
		qfvi-> WaitWithSlotWrite( 1000, slot);					//	1 msec

		qfvi-> SetMeasure( slot, channel, QFVI_MODE_VOLTAGE, 50.0e-3 );
		qfvi-> MeasureSetup( slot, channel, QFVI_INTERNAL, 4, 4.0e-6, SYNCBUS_LINE_1, TRUE );
		qfvi-> WaitWithSlotWrite( 100, slot);		//	100 usec
		fifo_count = qfvi-> ReadSampleCount( slot, channel );
		vMeas5 = -1.0;
		if ( fifo_count > 0 )
		{
			vMeas5 = qfvi-> ReadMeasuredAverage( slot, channel, fifo_count );
		}
		R100 = vMeas5 / forceI5;

		qfvi-> GateOff(slot, channel);
		qfvi-> WaitWithSlotWrite( 1000, slot);					//	1 msec
		g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x20000 | REF_R10);		//	connect 10 Ohm

		qfvi-> SetCurrent(slot, channel, forceI50, imax, QFVI_AMP_METER_COMP_OFF);
		qfvi-> GateOn(slot, channel);
		qfvi-> WaitWithSlotWrite( 1000, slot);					//	1 msec

		qfvi-> SetMeasure( slot, channel, QFVI_MODE_VOLTAGE, 50.0e-3 );
		qfvi-> MeasureSetup( slot, channel, QFVI_INTERNAL, 4, 4.0e-6, SYNCBUS_LINE_1, TRUE );
		qfvi-> WaitWithSlotWrite( 100, slot);		//	100 usec
		fifo_count = qfvi-> ReadSampleCount( slot, channel );
		vMeas50 = -1.0;
		if ( fifo_count > 0 )
		{
			vMeas50 = qfvi-> ReadMeasuredAverage( slot, channel, fifo_count );
		}
		R10 = vMeas50 / forceI50;

		qfvi-> GateOff(slot, channel);
		qfvi-> WaitWithSlotWrite( 1000, slot);					//	1 msec

		g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x20000 | REF_R100);		//	connect 100 Ohm
		qfvi-> WaitWithSlotWrite( 100, slot);		//	100 usec

		qfvi-> SetCurrent(slot, channel, forceI5, imax, QFVI_AMP_METER_COMP_OFF);

		iLimHigh =  ((((R100 + 10.01) * forceI5 * 10.01) / (10.01 + R10)) / 10.0) - 0.003;
#ifdef	MARGINNING
#if 1
		iLimHigh *= idx / 50.0;
#else
		iLimHigh = iVal;
#endif
#endif
		iLimLow  = -iLimHigh;

		qfvi->SetTransientDetect(slot, channel, QFVI_MODE_CURRENT, QFVI_TRANSIENT_TRIP_BOTH, iLimHigh, iLimLow);
		qfvi-> GateOn(slot, channel);
		qfvi-> WaitWithSlotWrite( 1000, slot);					//	1 msec

		qfvi->ClearTransientDetectAlarms( slot, channel);
		qfvi->WaitWithSlotWrite( 100, slot);					//	100 usec
		if (EVt_CONNECTED_TO_TESTER)
		{
			alarmState = qfvi->TransientDetectAlarms( slot, channel);
		}
		else
		{
			alarmState = QFVI_TRANSIENT_ALARM_NONE;
		}
		// TestID's start over on each channel
		snprintf(msg, sizeof(msg), "Positive Current Fast Load Impedance : Clear Detector");
		overall_result &= tester->DLog(1000, msg, alarmState, QFVI_TRANSIENT_ALARM_NONE, QFVI_TRANSIENT_ALARM_NONE, U_INT, "", slot, channel);

#ifdef	MARGINNING
		if ( idx == 0 )
		{
			printf ( " ++++++++++  slot %3d channel %3d : vMeas5 %9.5f  vMeas50 %9.5f :: R100 %9.5f  R10 %9.5f : iLimHigh %9.5f  iLimLow %9.5f\n", 
				slot, channel, vMeas5, vMeas50, R100, R10, iLimHigh, iLimLow );
		}
		else
		{
			printf ( "                                  : vMeas5 %9.5f  vMeas50 %9.5f :: R100 %9.5f  R10 %9.5f : iLimHigh %9.5f  iLimLow %9.5f\n", 
				vMeas5, vMeas50, R100, R10, iLimHigh, iLimLow );
		}
#endif

		g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x20000 | REF_R10);		//	connect 10 Ohm
		qfvi->WaitWithSlotWrite( 100, slot);										//	100 usec
		if (EVt_CONNECTED_TO_TESTER)
		{
			alarmState = qfvi->TransientDetectAlarms( slot, channel);
		}
		else
		{
			alarmState = QFVI_ALARM_TRANSIENT_HIGHLIMIT;
		}
		qfvi->GateOff( slot, channel);
		qfvi->WaitWithSlotWrite( 1000, slot);		//	1 msec

		// TestID's start over on each channel
		snprintf(msg, sizeof(msg), "Positive Current Fast Load Impedance : Set High Limit");
		overall_result &= tester->DLog(1001, msg, alarmState, QFVI_ALARM_TRANSIENT_HIGHLIMIT, QFVI_ALARM_TRANSIENT_HIGHLIMIT, U_INT, "", slot, channel);

		///////////////////////////////////////////////////////////////

		g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x20000 | REF_R100);	//	re-connect 100 ohm
		qfvi-> SetCurrent(slot, channel, -forceI5, imax, QFVI_AMP_METER_COMP_OFF);
		qfvi-> GateOn(slot, channel);
		qfvi->WaitWithSlotWrite( 1000, slot);		//	1 msec

		qfvi->ClearTransientDetectAlarms( slot, channel);
		qfvi->WaitWithSlotWrite( 100, slot);		//	100 usec
		if (EVt_CONNECTED_TO_TESTER)
		{
			alarmState = qfvi->TransientDetectAlarms( slot, channel);
		}
		else
		{
			alarmState = QFVI_TRANSIENT_ALARM_NONE;
		}
		// TestID's start over on each channel
		snprintf(msg, sizeof(msg), "Negative Current Fast Load Impedance : Clear Detector");
		overall_result &= tester->DLog(2000, msg, alarmState, QFVI_TRANSIENT_ALARM_NONE, QFVI_TRANSIENT_ALARM_NONE, U_INT, "", slot, channel);

		g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x20000 | REF_R10);		//	connect 10 Ohm
		qfvi->WaitWithSlotWrite( 100, slot);			//	100 usec
		if (EVt_CONNECTED_TO_TESTER)
		{
			alarmState = qfvi->TransientDetectAlarms( slot, channel);
		}
		else
		{
			alarmState = QFVI_ALARM_TRANSIENT_LOWLIMIT;
		}
		qfvi->GateOff( slot, channel);
		qfvi->WaitWithSlotWrite( 1000, slot);		//	1 msec
		g_pmu->close_relay_analog_bus_hi(slot, g_pmuChan1, 0x20000 | REF_R100);	//	re-connect 100 ohm

		// TestID's start over on each channel
		snprintf(msg, sizeof(msg), "Negative Current Fast Load Impedance : Set Low Limit");
		overall_result &= tester->DLog(2001, msg, alarmState, QFVI_ALARM_TRANSIENT_LOWLIMIT, QFVI_ALARM_TRANSIENT_LOWLIMIT, U_INT, "", slot, channel);

		///////////////////////////////////////////////////////////////

		qfvi-> SetCurrent(slot, channel, 0.0, imax, QFVI_AMP_METER_COMP_OFF);
#ifdef	MARGINNING
	}
#endif

		//	RHF_BHF and RLF_BLF  ( K20 and K21 )
		g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 0x30000);
		g_pmu->open_relay_analog_bus_lo(slot, g_pmuChan1, 0x30000);

		qfvi->Disconnect( slot, channel );
		qfvi->WaitWithSlotWrite(relay_time, slot);

		//	BLF_GND
		g_pmu->open_local_ground_sense(slot);
	}

	g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 0x20000);			//	disconnect reference resistors (HiZ)

	//////////////////////////////////////////////////////////////////////////////
	//
	//		4.1.5.2.	Current Range Change with Current Flowing
	//
	//////////////////////////////////////////////////////////////////////////////
	//

#if 0
	//BHF_BLF
	g_pmu->close_relay_analog_bus_hi( slot, g_pmuChan1, 0x6000 );

	for (channel = StartChannel ; channel <= EndChannel ; channel++)
	{
		if (RESET_PUSHED)
			break;

		double 	vmax 	 = 15.0;
		double 	imax 	 = 0.050;
		double 	vLimHigh = 0.050;
		double 	vLimLow  = -vLimHigh;
		double 	forceI 	 = 0.040;

		/* Connect the channel to the CAL bus*/
		qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);
		qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L);
		qfvi->WaitWithSlotWrite(relay_time, slot);

		qfvi->Connect( slot, channel, QFVI_LOCAL );
		qfvi->WaitWithSlotWrite(relay_time, slot);

		//	BLF_GND
		g_pmu->close_local_ground_sense(slot);

		// Connect Channel LF to GND
		qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L);
		qfvi->WaitWithSlotWrite(relay_time, slot);

		// Set the Rail supply voltage to -1/60V
		qfvi-> SetPowerRails(slot, channel, -vmax, vmax);
		qfvi->WaitWithSlotWrite(RAIL_TIME * 1000, slot);

		qfvi -> WaitForRailsReady(slot, channel);

		// Set Band Width (BW) and Cap Compensation (CC) gain
		qfvi-> SetBandWidth(slot, channel, 640000.0, 0.0); // Set BW to 640K, CC to 0

		// Set Clamps
		qfvi-> SetIClamps(slot, channel, 100.0e-3, -100.0e-3, 100.0e-3);
		qfvi-> SetVClamps(slot, channel, 10.0, -10.0, vmax);
		qfvi-> SetCurrent(slot, channel, 0.0, imax, QFVI_AMP_METER_COMP_OFF);
		qfvi->WaitWithSlotWrite(setup_time, slot);

		/* Test +Voltage Alarm in FV mode */
		qfvi->SetTransientDetect(slot, channel, QFVI_MODE_CURRENT, QFVI_TRANSIENT_TRIP_BOTH, vLimHigh, vLimLow);
		qfvi-> SetCurrent(slot, channel, forceI, imax, QFVI_AMP_METER_COMP_OFF);
		qfvi-> GateOn(slot, channel);
		qfvi->WaitWithSlotWrite(setup_time, slot);

		qfvi->ClearTransientDetectAlarms( slot, channel);
		qfvi-> SetCurrentRangeDCV(slot, channel, imax * 10 );		//	use 10 times the range
		//	qfvi->WaitWithSlotWrite(relay_time, slot);

		if (EVt_CONNECTED_TO_TESTER)
		{
			alarmState = qfvi->TransientDetectAlarms( slot, channel);
		}
		else
		{
			alarmState = QFVI_ALARM_TRANSIENT_HIGHLIMIT;
		}
		qfvi-> SetCurrent(slot, channel, 0.0, imax, QFVI_AMP_METER_COMP_OFF);
		qfvi->GateOff( slot, channel);
		qfvi->WaitWithSlotWrite(setup_time, slot);

		// TestID's start over on each channel
		snprintf(msg, sizeof(msg), "Positive Current Range Change with Current Flowing, Current Range 50mA -> 500mA" );
		overall_result &= tester->DLog(3000, msg, alarmState, QFVI_ALARM_TRANSIENT_HIGHLIMIT, QFVI_ALARM_TRANSIENT_HIGHLIMIT, U_INT, "", slot, channel);
		qfvi-> SetCurrent(slot, channel, -forceI, imax, QFVI_AMP_METER_COMP_OFF);
		qfvi-> GateOn(slot, channel);
		qfvi->WaitWithSlotWrite(setup_time, slot);

		qfvi->ClearTransientDetectAlarms( slot, channel);
		qfvi-> SetCurrentRangeDCV(slot, channel, imax * 10 );		//	use 10 times the range
		//	qfvi->WaitWithSlotWrite(relay_time, slot);

		if (EVt_CONNECTED_TO_TESTER)
		{
			alarmState = qfvi->TransientDetectAlarms( slot, channel);
		}
		else
		{
			alarmState = QFVI_ALARM_TRANSIENT_LOWLIMIT;
		}
		qfvi-> SetCurrent(slot, channel, 0.0, imax, QFVI_AMP_METER_COMP_OFF);
		qfvi->GateOff( slot, channel);
		qfvi->WaitWithSlotWrite(setup_time, slot);

		// TestID's start over on each channel
		snprintf(msg, sizeof(msg), "Negative Current Range Change with Current Flowing, Current Range 50mA -> 500mA" );
		overall_result &= tester->DLog(AUTONUM, msg, alarmState, QFVI_ALARM_TRANSIENT_LOWLIMIT, QFVI_ALARM_TRANSIENT_LOWLIMIT, U_INT, "", slot, channel);
		qfvi->Disconnect( slot, channel );
		qfvi->WaitWithSlotWrite(relay_time, slot);

		//	BLF_GND
		g_pmu->open_local_ground_sense(slot);

		/* Connect the channel to the CAL bus*/
		qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);
		qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L);
		qfvi->WaitWithSlotWrite(relay_time, slot);

	}
#endif

	/* disconnect the QFVI from the CAL bus and let it float. */
	PhxXAdapterUtils::controlXAdapterCalRelays(slot, false);

	/* Disconnect Qfvi channel HF from LF via the THCTL CalBus*/
	g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 0x6000); //R_BHF_BLF  K23
	qfvi->WaitWithSlotWrite(RAIL_TIME * 1000, slot); // Let Power supply rails settle

	//	RLF_BLF	( K21 )
	g_pmu->open_relay_analog_bus_lo(slot, g_pmuChan1, 0x30000);

	//	RHF_BHF, RHS_BHS and RLS_BLS  ( K20, K18 and K51 )
	g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 0x30000);

	//	RHS_BHS	 ( K18 )
	g_pmu->open_relay_analog_bus_hi(slot, g_pmuChan1, 0x20000);		//	connect 10 Ohm
	qfvi->WaitWithSlotWrite(relay_time, slot);

	return overall_result ? CCV_PASSED : CCV_FAILED;
}

using namespace LTXC::SDU::SEG1::SDU;

static signed int wrData = 0x3d004e30; // PCA9501 out data
static double vPosPulseDiff = 0.0;
static double vNegPulseDiff = 0.0;

static const int32 I2C_CTL_BITS = I2C_WR_RD_RST | I2C_WR_START | I2C_WR_STOP | I2C_WR_MODE | (1 << I2C_WR_SHFT_CNT_OFFSET); //0x3d000000

//Base address of GPIO is 0x30
// fixed bit A5 A4 A3 A2 A1 A0 R/W
//     0     0  1  1  0  0  0  0
static signed int I2C_WR_Base = I2C_CTL_BITS | 0x30;

static const int32 I2C_CTL_MASK = 0x3fffffff;

enum PCA_OUT
{
	LED       = 0x0100,
	V_TRIG    = 0x0200,
	V_CTRL    = 0x0400,
	SPI_CS    = 0x0800,
	SPI_DIN   = 0x1000,
	SPI_SCLK  = 0x2000,
	SPI_DOUT  = 0x4000,
	SPI_RESET = 0x8000
};

void TDFingerCardSetup(int InsSlot)
{
	  unsigned int seg1 = 1;

	  int masterSDU= (InsSlot < 32 ) ? 0 : 32; // this is temporary until the function to get the master SDU slot num is available.

	  //configure I2C operation, selecting bit speed and port:
	  //400KHz default speed, port1(User) selected, 24ns delay
	  static const unsigned int I2C_CSR_NACKBITS = I2C_CSR_COL_ERR | I2C_CSR_NAK_ERR | I2C_CSR_NSI_ERR | I2C_CSR_RD_ERR | I2C_CSR_WR_ERR;
	  static const unsigned int I2C_CSR_SETUP_USR = I2C_CSR_SDA_DLY_WE | I2C_CSR_PORT_WE | 0x10 | I2C_CSR_SPEED_WE;
	  static const int32 I2C_INIT_USR = I2C_CSR_NACKBITS | I2C_CSR_SETUP_USR;  //Select user I2C bus.

	  PhxXAdapterUtils::PhxWriteReg(I2C_CSR, masterSDU, seg1, I2C_INIT_USR);
	  WaitWithSlotWrite(100, InsSlot);

	  //Select finger board I2C bus on MainStreet
      //Reset I2C MUX on MainStreet
	  PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, I2C_CTL_BITS | 0xE0); //Clear bank 0
	  WaitWithSlotWrite(100, InsSlot);
	  PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, I2C_CTL_BITS | 0xE2); //Clear bank 1
	  WaitWithSlotWrite(100, InsSlot);
	  PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, I2C_CTL_BITS | 0xE4); //Clear bank 2
	  WaitWithSlotWrite(100, InsSlot);

      //Create bits for selecting testSlot
      signed int byte0 = 0xE0 | (int((InsSlot & 0x1F) / 8) << 1);        //Which MUX - 0xE0, 0xE2, 0xE4
      signed int byte1 = (1 << (InsSlot & 0x7)) << I2C_WR_BYTE1_OFFSET;  //Shift slot into byte1
      unsigned int selectBits = I2C_CTL_BITS | byte1 | byte0;

      //Set up I2C MUX on MainStreet to talk to instrument slot
      PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, selectBits);
      WaitWithSlotWrite(100, InsSlot);
	  //////////////////////////////////////////////////////////////////////////////////

	  wrData = 0x4e << I2C_WR_BYTE1_OFFSET;

	  //write data where
	  // 0x3d004e30
	  //   3d       = setup for i2c
	  //     00     = byte 2 unused
	  //       4e   = byte 1 WR data - bit0 = 0 LED
	  //                               bit1 = 1 V_TRIG
	  //                               bit2 = 1 V_CTRL
	  //                               bit3 = 1 SPI_CS
	  //                               bit4 = 0 SPI_DIN
	  //                               bit5 = 0 SPI_SCLK
	  //                               bit6 = 1 SPI_DOUT
	  //                               bit7 = 0 SPI_RESET
	  //         30 = byte 0 WR address - A0-A2 and A5 are grounded
	  PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
	  WaitWithSlotWrite(5000, InsSlot);
	  wrData = 0xce << I2C_WR_BYTE1_OFFSET; // end of SPI_RESET pulse
	  WaitWithSlotWrite(5000, InsSlot);
}

// Connect SmartMatrix force relays
void QfviX_SM_Connect(const Core::Resource& sm_rsrcs)
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
	Core::HWContext::ResourcePusher rPusher(hwc, sm_rsrcs);

	// In DCV:
	//  Each instrument(slot) runs individually.
	//  Parent (calling) method manages delay for legacy instrument relays.
	//  One SegBus for the SmartMatrix, no need for segment loop.
	Core::Register &reg(hwc.getRegister());
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr)
	{
		int slot = rItr.getSlotId();
		using namespace Core;
		Instrument *instr = TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
		if(instr) {
			InstrumentBusSM &name(instr->getBus());
			if(name.getName() == "CPInx") { // CPInx
				int insRelId(rItr.getInstrRelativeId());
				int mtxHwId(PHX_FPVI::FPVI_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());

				// Program relay data directly from the given adapterboard ChannelID reference.
				const Core::ResourceItem &mtxRItem(rMgr.getResourceItem(mtxHwId));
				int rlyData (PHX_FPVI::FPVI_MatrixDefines::calcRlyData(insRelId));
				reg.setResource(mtxRItem);
				reg.write(PHX_FPVI::SPIBUS::SMTX::RLY, rlyData);
			}
			else { //CPIx
				int insRelId(rItr.getInstrRelativeId());
				int mtxHwId(Phoenix::QFVI_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());

				// Program relay data directly from the given adapterboard ChannelID reference.
				const Core::ResourceItem &mtxRItem(rMgr.getResourceItem(mtxHwId));
				int rlyData (Phoenix::QFVI_MatrixDefines::calcRlyData(insRelId));
				reg.setResource(mtxRItem);
				reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, rlyData);
			}
		}
	}
	// Use regTag/MatrixBusy assure we wait for the data transmission and affected relay delays.
	Core::HwStatus::TagPtr tag(reg.getTag(0)); // Wait for HW Busy with a 8ms timeout
	tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
	hwc.usDelay() |= tag.get();
    hwc.usDelay().wait();
}

// Disconnect SmartMatrix force relays
void QfviX_SM_Disconnect(const Core::Resource& sm_rsrcs)
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
	Core::HWContext::ResourcePusher rPusher(hwc, sm_rsrcs);

	Core::Register &reg(hwc.getRegister());
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr)
	{
		int slot = rItr.getSlotId();
		using namespace Core;
		Instrument *instr = TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
		if(instr) {
			InstrumentBusSM &name(instr->getBus());
			if(name.getName() == "CPInx") { // CPInx
				int insRelId(rItr.getInstrRelativeId());
				int mtxHwId(PHX_FPVI::FPVI_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());

				const Core::ResourceItem &mtxRItem(rMgr.getResourceItem(mtxHwId));
				int rlyData (PHX_FPVI::FPVI_MatrixDefines::calcRlyData(insRelId));
				reg.setResource(mtxRItem);
				rlyData &= 0xff00; //to open the relay
				reg.write(PHX_FPVI::SPIBUS::SMTX::RLY, rlyData);
			}
			else { //CPIx
				int insRelId(rItr.getInstrRelativeId());
				int mtxHwId(Phoenix::QFVI_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());

				const Core::ResourceItem &mtxRItem(rMgr.getResourceItem(mtxHwId));
				int rlyData (Phoenix::QFVI_MatrixDefines::calcRlyData(insRelId));
				reg.setResource(mtxRItem);
				rlyData &= 0xff00; //to open the relay
				reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, rlyData);
			}
		}
	}
	Core::HwStatus::TagPtr tag(reg.getTag(0));
	tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
	hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
	hwc.usDelay().wait();
}

// Connect SmartMatrix sense relays
void QfviX_SM_Connect_Sense(const Core::Resource& sm_rsrcs)
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
	Core::HWContext::ResourcePusher rPusher(hwc, sm_rsrcs);

	Core::Register &reg(hwc.getRegister());
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr)
	{
		int slot = rItr.getSlotId();
		using namespace Core;
		Instrument *instr = TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
		if(instr) {
			InstrumentBusSM &name(instr->getBus());
			if(name.getName() == "CPInx") { // CPInx
				int insRelId(rItr.getInstrRelativeId());
				int mtxHwId(PHX_FPVI::FPVI_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());

				const Core::ResourceItem &snsRItem(rMgr.getResourceItem(mtxHwId + PHX_FPVI::FPVI_MatrixDefines::FSRsrcOffs));
				int rlyData (PHX_FPVI::FPVI_MatrixDefines::calcRlyData(insRelId));
				reg.setResource(snsRItem);
				reg.write(PHX_FPVI::SPIBUS::SMTX::RLY, rlyData);
			}
			else { //CPIx
				int insRelId(rItr.getInstrRelativeId());
				int mtxHwId(Phoenix::QFVI_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());

				const Core::ResourceItem &snsRItem(rMgr.getResourceItem(mtxHwId + Phoenix::QFVI_MatrixDefines::FSRsrcOffs));
				int rlyData (Phoenix::QFVI_MatrixDefines::calcRlyData(insRelId));
				reg.setResource(snsRItem);
				reg.setResource(snsRItem);
				reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, rlyData);
			}
		}
	}
	// Use regTag/MatrixBusy assure we wait for the data transmission and affected relay delays.
	Core::HwStatus::TagPtr tag(reg.getTag(0)); // Wait for HW Busy with a 8ms timeout
	tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
	hwc.usDelay() |= tag.get();
    hwc.usDelay().wait();
}

static void WriteSPI(UINT slot, ULONG data)
{
	unsigned int seg1 = 1;
	int spi_delay = 10;
	int masterSDU= (slot < 32 ) ? 0 : 32;

	wrData |= SPI_CS | SPI_DOUT | SPI_RESET;
	PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
	WaitWithSlotWrite(spi_delay, slot);

	// clear SPI_SCLK
	wrData &= SPI_SCLK ^ I2C_CTL_MASK;
	PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
	WaitWithSlotWrite(spi_delay, slot);

	wrData &= SPI_CS ^ I2C_CTL_MASK; // When CS is low, data at DIN is clocked into the shift register
	PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
	WaitWithSlotWrite(spi_delay, slot);

	// load data into the shift register
	for (int i=0; i<32; i++)
	{
		// set SPI_DIN
		if (data & 0x80000000) // test MSB
			wrData |= SPI_DIN;
		else
			wrData &= SPI_DIN ^ I2C_CTL_MASK;
		PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
		WaitWithSlotWrite(spi_delay, slot);

		// set SPI_SCLK
		wrData |= SPI_SCLK;
		PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
		WaitWithSlotWrite(spi_delay, slot);

		// clear SPI_SCLK
		wrData &= SPI_SCLK ^ I2C_CTL_MASK;
		PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
		WaitWithSlotWrite(spi_delay, slot);

		data <<= 1;
	}
	wrData |= SPI_CS; // Driving CS from low to high latches the data in the shift register to the output control register
	PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
	WaitWithSlotWrite(spi_delay, slot);

}

// Disconnect SmartMatrix sense relays
void QfviX_SM_Disconnect_Sense(const Core::Resource& sm_rsrcs)
{
	Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext()); // Get HWContext and push active Rsrcs into it.
	Core::HWContext::ResourcePusher rPusher(hwc, sm_rsrcs);

	Core::Register &reg(hwc.getRegister());
	Core::ResourceManager &rMgr(Core::ResourceManager::Reference());
	for(Core::RsrcItemIter rItr(hwc.getResource()); !rItr.atEnd(); ++rItr)
	{
		int slot = rItr.getSlotId();
		using namespace Core;
		Instrument *instr = TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot);
		if(instr) {
			InstrumentBusSM &name(instr->getBus());
			if(name.getName() == "CPInx") { // CPInx
				int insRelId(rItr.getInstrRelativeId());
				int mtxHwId(PHX_FPVI::FPVI_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());

				const Core::ResourceItem &snsRItem(rMgr.getResourceItem(mtxHwId + PHX_FPVI::FPVI_MatrixDefines::FSRsrcOffs));
				int rlyData (PHX_FPVI::FPVI_MatrixDefines::calcRlyData(insRelId));
				reg.setResource(snsRItem);
				rlyData &= 0xff00; //to open the relay
				reg.write(PHX_FPVI::SPIBUS::SMTX::RLY, rlyData);
			}
			else { //CPIx
				int insRelId(rItr.getInstrRelativeId());
				int mtxHwId(Phoenix::QFVI_MatrixDefines::calcMatrixId(insRelId) + rItr.getInstrInfo().getBaseRsrc());

				const Core::ResourceItem &snsRItem(rMgr.getResourceItem(mtxHwId + Phoenix::QFVI_MatrixDefines::FSRsrcOffs));
				int rlyData (Phoenix::QFVI_MatrixDefines::calcRlyData(insRelId));
				reg.setResource(snsRItem);
				rlyData &= 0xff00; //to open the relay
				reg.write(PHX_QFVI::SPIBUS::SMTX::RLY, rlyData);
			}
		}
	}
	Core::HwStatus::TagPtr tag(reg.getTag(0));
	tag->append(Core::HwStatus::Event(reg.getStatusItem("MtxBusyDly"), Core::HwStatus::IsClear), 8000);
	hwc.usDelay() |= tag.get(); // Append HW RelayDelay tag for each SmartMatrix programmed, using a 8ms timeout.
	hwc.usDelay().wait();
}

const char *sm_port_names[] = { "A",
		                        "B",
		                        "C",
		                        "D",
		                        "AltA",
		                        "AltB" };

double 	hsLocal_lsRemote [9][6];
double 	hsRemote_lsLocal [9][6];
double 	hsRemote_lsRemote[9][6];
bool 	isSkipped = true;
double	iForce = 1.0;

void ResetSMUX(UINT slot)
{
	const int relay_time = 7000;
	std::ostringstream sName;
	sName << "Slot" << slot << "." ;
	string slotName = sName.str();

	for (UINT channel = 1; channel <= 8; channel++)
	{
		for (int i=0; i<6; i++)
		{
			std::ostringstream sm_hf;
			sm_hf << slotName << "VI_" << channel << "_" << sm_port_names[i] << "_HF" ;
			std::ostringstream sm_lf;
			sm_lf << slotName << "VI_" << channel << "_" << sm_port_names[i] << "_LF" ;

			const Core::Resource sm_hf_rsrc(sm_hf.str());
			Core::Resource rsrc(sm_hf_rsrc);
			const Core::Resource sm_lf_rsrc(sm_lf.str());
			rsrc += sm_lf_rsrc;

			//open SmartMatrix High force and Low force relays
			QfviX_SM_Disconnect(rsrc);
			qfvi->WaitWithSlotWrite(relay_time, slot);

			//open SmartMatrix High and Low sense relays
			QfviX_SM_Disconnect_Sense(rsrc);
			qfvi->WaitWithSlotWrite(relay_time, slot);
		}
	}
}

void ConnectSMuxAll(UINT slot, UINT channel, bool isHigh)
{
	const int relay_time = 7000;
	std::ostringstream sName;
	sName << "Slot" << slot << "." ;
	string slotName = sName.str();

	Core::Resource rsrc;
	for (int i=0; i<6; i++)
	{
		std::ostringstream sm_f;
		sm_f << slotName << "VI_" << channel << "_" << sm_port_names[i] << (isHigh ? "_HF" : "_LF") ;

		const Core::Resource sm_f_rsrc(sm_f.str());
		rsrc += sm_f_rsrc;
	}
	//close SmartMatrix sense relays (using force resource name)
	QfviX_SM_Connect_Sense(rsrc);
	qfvi->WaitWithSlotWrite(relay_time, slot);

	//close SmartMatrix force relays
	QfviX_SM_Connect(rsrc);
	qfvi->WaitWithSlotWrite(relay_time, slot);
}

void DisconnectSMuxAll(UINT slot, UINT channel, bool isHigh)
{
	const int relay_time = 7000;
	std::ostringstream sName;
	sName << "Slot" << slot << "." ;
	string slotName = sName.str();

	Core::Resource rsrc;
	for (int i=0; i<6; i++)
	{
		std::ostringstream sm_f;
		sm_f << slotName << "VI_" << channel << "_" << sm_port_names[i] << (isHigh ? "_HF" : "_LF") ;

		const Core::Resource sm_f_rsrc(sm_f.str());
		rsrc += sm_f_rsrc;
	}
	//open SmartMatrix force relays
	QfviX_SM_Disconnect(rsrc);
	qfvi->WaitWithSlotWrite(relay_time, slot);

	//open SmartMatrix sense relays
	QfviX_SM_Disconnect_Sense(rsrc);
	qfvi->WaitWithSlotWrite(relay_time, slot);
}

bool VerifyResistance(UINT slot)
{
	tester->DLogTestTitle("qfvi: Resistance");

	if (isSkipped)
	{
		tester->DLogFailMessage(slot,0,0, "  Skipping Resistance test", " Contact Resistance Test is skipped");
		return false;
	}
	isSkipped = true;

	bool 	rtnBool = true;
	char 	comment[256];
	char 	genComment[256];

	double	relayPathHF = 0.0;
	double	relayPathLF = 0.0;
	double	pogoPath	= 0.0;

	double 	hi_limit = 0.25;
	double 	low_limit = -0.25;
	double	pogo_low_limit = -0.2;
	double	pogo_hi_limit = 0.2;

	sprintf(genComment,"SMUX High/Low Force(forcing %.1f A)", iForce);
	for (int channel = 1 ; channel <= 8 ; ++channel)
	{
		for (int test_num = 0; test_num < 6; ++test_num)
		{
//			relayPathHF = (hsLocal_lsRemote[channel][test_num] - hsRemote_lsRemote[channel][test_num]) * 1.33 / iForce;
			relayPathHF = (hsLocal_lsRemote[channel][test_num] - hsRemote_lsRemote[channel][test_num]) * ((test_num == 0) ? 2.0 : 1.0) / iForce;
			sprintf(comment," SmartMatrix closed relay resistance: HF_%s channel %d", sm_port_names[test_num], channel);
			rtnBool &= tester->DLog(0, genComment, relayPathHF, low_limit, hi_limit, U_Ohms, comment, slot, channel);

//			relayPathLF = (hsRemote_lsLocal[channel][test_num] - hsRemote_lsRemote[channel][test_num]) * 1.33 / iForce;
			relayPathLF = (hsRemote_lsLocal[channel][test_num] - hsRemote_lsRemote[channel][test_num]) * ((test_num == 0) ? 2.0 : 1.0) / iForce;
			sprintf(comment," SmartMatrix closed relay resistance: LF_%s channel %d", sm_port_names[test_num], channel);
			rtnBool &= tester->DLog(QFVI_AUTO_INCREMENT_ID, genComment, relayPathLF, low_limit, hi_limit, U_Ohms, comment, slot, channel);

//			pogoPath = (hsRemote_lsRemote[channel][test_num] / iForce) - ( (relayPathHF + relayPathLF) * 33.0/133.0);
			pogoPath = (hsRemote_lsRemote[channel][test_num] / iForce) - ( (relayPathHF + relayPathLF) * ((test_num == 0) ? (100.0/200.0) : 0.0));
			sprintf(comment," SmartMatrix closed relay resistance: Pogo_%s channel %d", sm_port_names[test_num], channel);
			rtnBool &= tester->DLog(QFVI_AUTO_INCREMENT_ID, genComment, pogoPath, pogo_low_limit, pogo_hi_limit, U_Ohms, comment, slot, channel);
		}
	}

	return rtnBool;
}

bool VerifyForceRelaysResistance(UINT slot)
{
	tester->DLogTestTitle("qfvi: Contact Resistance");

	bool rtnBool = true;
	char comment[256];
    double measured;
    double vmax;
    double imax;

	int relay_time = 7;
    int setup_time = 15;
    int rail_time = 30;

	std::ostringstream sName;
	sName << "Slot" << slot << "." ;
	string slotName = sName.str();

	if (!isFingerBoardOK(slot, "LTXC_PHX_FPVIx_HPVIx"))
	{
		tester->DLogFailMessage(slot,0,0, "Fingerboard Compatibility", " Failed");
		return false;
	}

    // Initialize Board
    qfvi->BoardInit(slot);
	TDFingerCardSetup(slot);
    qfvi->UseCalibrationBus(slot);
	qfvi->WaitWithSlotWrite(1000 * rail_time, slot);
	isSkipped = false;

	for (int channel = 1 ; channel <= 8 ; ++channel)
	{
		////Test-1 High Force and Low Force Relay Contact Resistance Test 1////
		tester->DLogTestSubtitle("High Force and Low Force Relay Contact Resistance Test 1");

		//Set Clamps
		vmax = qfvi->RangeMaximum(QFVI_RANGE_2P5V);
		imax = qfvi->RangeMaximum(QFVI_RANGE_5A);
		qfvi->SetIClamps(slot, channel, 1.0, -1.0, imax);
		qfvi->SetVClamps(slot, channel, 2.5, -2.5, vmax);

	    //Set Rail
	    qfvi->SetPowerRails(slot, channel, -10.0, 10.0);
		qfvi->WaitWithSlotWrite(1000 * rail_time, slot);

		//setup the connections
		qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_LOCAL_HS);
		qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_H);
		qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN,  QFVI_RELAY_LOCAL_LS);
		qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_LS);
		qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L);
		qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_L);
		qfvi->WaitWithSlotWrite(1000 * relay_time, slot);

		qfvi->SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, vmax);
		qfvi->SetCurrent(slot, channel, iForce, imax, QFVI_AMP_METER_COMP_OFF);
		qfvi->WaitForPulseReady(slot,channel);

		double hi_limit = 2.0;
		double low_limit = -2.0;

		ResetSMUX(slot);
		for (int test_num = 0; test_num < 6; ++test_num)
		{
			std::ostringstream sm_hf;
			sm_hf << slotName << "VI_" << channel << "_" << sm_port_names[test_num] << "_HF" ;
			std::ostringstream sm_lf;
			sm_lf << slotName << "VI_" << channel << "_" << sm_port_names[test_num] << "_LF" ;

			const Core::Resource sm_hf_rsrc(sm_hf.str());
			Core::Resource rsrc(sm_hf_rsrc);
			const Core::Resource sm_lf_rsrc(sm_lf.str());
			rsrc += sm_lf_rsrc;

			//close SmartMatrix Low sense relay (using low force resource name)
			QfviX_SM_Connect_Sense(sm_lf_rsrc);
			qfvi->WaitWithSlotWrite(1000 * relay_time, slot);

			//close SmartMatrix High force and Low force relays
			QfviX_SM_Connect(rsrc);
			qfvi->WaitWithSlotWrite(1000 * relay_time, slot);

			qfvi->GateOn(slot, channel);
			qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

			sprintf(comment," SmartMatrix closed relays: HF_%s and LF_%s channel %d", sm_port_names[test_num], sm_port_names[test_num], channel);
			measured = qfvi->MeasureAverage(slot, channel, 100, 10e-6);
			hsLocal_lsRemote[channel][test_num] = measured;
			char 	genComment[256];
			sprintf(genComment,"SMUX High/Low Force(forcing %.1f A) Contact Resistance Test 1", iForce );
			rtnBool &= tester->DLog(0, genComment, measured, low_limit, hi_limit, U_V, comment, slot, channel);
			qfvi->GateOff(slot, channel);

			//open SmartMatrix High force and Low force relays
			QfviX_SM_Disconnect(rsrc);
			qfvi->WaitWithSlotWrite(1000 * relay_time, slot);

			//open SmartMatrix Low sense relay
			QfviX_SM_Disconnect_Sense(sm_lf_rsrc);
			qfvi->WaitWithSlotWrite(1000 * relay_time, slot);
		}

		qfvi->SetCurrent(slot, channel, 0.0, imax, QFVI_AMP_METER_COMP_OFF);
		qfvi->WaitForPulseReady(slot,channel);
		////////////////////////////////////////////////////////////////////////////////////////////////////////

		////Test-2 High Force and Low Force Relay Contact Resistance Test 2////
		tester->DLogTestSubtitle("High Force and Low Force Relay Contact Resistance Test 2");

		//setup the connections
		qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_LOCAL_HS);
		qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_LOCAL_LS);
		qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_LS);
		qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_HS);
		qfvi->WaitWithSlotWrite(1000 * relay_time, slot);

		qfvi->SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, vmax);
		qfvi->SetCurrent(slot, channel, iForce, imax, QFVI_AMP_METER_COMP_OFF);
		qfvi->WaitForPulseReady(slot,channel);

		for (int test_num = 0; test_num < 6; ++test_num)
		{
			std::ostringstream sm_hf;
			sm_hf << slotName << "VI_" << channel << "_" << sm_port_names[test_num] << "_HF" ;
			std::ostringstream sm_lf;
			sm_lf << slotName << "VI_" << channel << "_" << sm_port_names[test_num] << "_LF" ;

			const Core::Resource sm_hf_rsrc(sm_hf.str());
			Core::Resource rsrc(sm_hf_rsrc);
			const Core::Resource sm_lf_rsrc(sm_lf.str());
			rsrc += sm_lf_rsrc;

			//close SmartMatrix High sense relay (using high force resource name)
			QfviX_SM_Connect_Sense(sm_hf_rsrc);
			qfvi->WaitWithSlotWrite(1000 * relay_time, slot);

			//close SmartMatrix High force and Low force relays
			QfviX_SM_Connect(rsrc);
			qfvi->WaitWithSlotWrite(1000 * relay_time, slot);

			qfvi->GateOn(slot, channel);
			qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

			sprintf(comment," SmartMatrix closed relays: HF_%s and LF_%s channel %d", sm_port_names[test_num], sm_port_names[test_num], channel);
			measured = qfvi->MeasureAverage(slot, channel, 100, 10e-6);
			hsRemote_lsLocal[channel][test_num] = measured;
			char 	genComment[256];
			sprintf(genComment,"SMUX High/Low Force(forcing %.1f A) Contact Resistance Test 2", iForce );
			rtnBool &= tester->DLog(abs(QFVI_AUTO_INCREMENT_ID), genComment, measured, low_limit, hi_limit, U_V, comment, slot, channel);
			qfvi->GateOff(slot, channel);

			//open SmartMatrix High force and Low force relays
			QfviX_SM_Disconnect(rsrc);
			qfvi->WaitWithSlotWrite(1000 * relay_time, slot);

			//open SmartMatrix High sense relay
			QfviX_SM_Disconnect_Sense(sm_hf_rsrc);
			qfvi->WaitWithSlotWrite(1000 * relay_time, slot);
		}

		qfvi->SetCurrent(slot, channel, 0.0, imax, QFVI_AMP_METER_COMP_OFF);
		qfvi->WaitForPulseReady(slot,channel);
		////////////////////////////////////////////////////////////////////////////////////////////////////////

		////Test-3 High Force and Low Force Relay Contact Resistance Test 3////
		tester->DLogTestSubtitle("High Force and Low Force Relay Contact Resistance Test 3");

		//setup the connections
		qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_LOCAL_LS);
		qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_LS);
		qfvi->WaitWithSlotWrite(1000 * relay_time, slot);

		qfvi->SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, vmax);
		qfvi->SetCurrent(slot, channel, iForce, imax, QFVI_AMP_METER_COMP_OFF);
		qfvi->WaitForPulseReady(slot,channel);

		for (int test_num = 0; test_num < 6; ++test_num)
		{
			std::ostringstream sm_hf;
			sm_hf << slotName << "VI_" << channel << "_" << sm_port_names[test_num] << "_HF" ;
			std::ostringstream sm_lf;
			sm_lf << slotName << "VI_" << channel << "_" << sm_port_names[test_num] << "_LF" ;

			const Core::Resource sm_hf_rsrc(sm_hf.str());
			Core::Resource rsrc(sm_hf_rsrc);
			const Core::Resource sm_lf_rsrc(sm_lf.str());
			rsrc += sm_lf_rsrc;

			//close SmartMatrix High and Low sense relays (using high force and low force resource names)
			QfviX_SM_Connect_Sense(rsrc);
			qfvi->WaitWithSlotWrite(1000 * relay_time, slot);

			//close SmartMatrix High force and Low force relays
			QfviX_SM_Connect(rsrc);
			qfvi->WaitWithSlotWrite(1000 * relay_time, slot);

			qfvi->GateOn(slot, channel);
			qfvi->WaitWithSlotWrite(1000 * setup_time, slot);

			sprintf(comment," SmartMatrix closed relays: HF_%s and LF_%s channel %d", sm_port_names[test_num], sm_port_names[test_num], channel);
			measured = qfvi->MeasureAverage(slot, channel, 100, 10e-6);
			hsRemote_lsRemote[channel][test_num] = measured;
			char 	genComment[256];
			sprintf(genComment,"SMUX High/Low Force(forcing %.1f A) Contact Resistance Test 3", iForce );
			rtnBool &= tester->DLog(abs(QFVI_AUTO_INCREMENT_ID) * 2, genComment, measured, low_limit, hi_limit, U_V, comment, slot, channel);
			qfvi->GateOff(slot, channel);

			//open SmartMatrix High force and Low force relays
			QfviX_SM_Disconnect(rsrc);
			qfvi->WaitWithSlotWrite(1000 * relay_time, slot);

			//open SmartMatrix High and Low sense relays
			QfviX_SM_Disconnect_Sense(rsrc);
			qfvi->WaitWithSlotWrite(1000 * relay_time, slot);
		}

		qfvi->SetCurrent(slot, channel, 0.0, imax, QFVI_AMP_METER_COMP_OFF);
		qfvi->WaitForPulseReady(slot,channel);
	////////////////////////////////////////////////////////////////////////////////////////////////////////
	}

	qfvi->BoardInit(slot);

	rtnBool &= VerifyResistance(slot);

	return rtnBool;
}

//------------------------------------------------------------------------------
bool CalibratePulseGenerator(UINT slot)
{
	bool overall_result = true;
	const int  channel 	= 1;

	const int relay_time = 7000;
	const unsigned int seg1 = 1;
	const int spi_delay         = 10;
	int masterSDU= (slot < 32 ) ? 0 : 32;
	double vPosPulse = 1.0;
	double vNegPulse = -1.0;
	bool isFPVI_CalPulseGen = false;
	if (tester->GParmExists("IsFPVI"))
		isFPVI_CalPulseGen = tester->GetGParmBool("IsFPVI");

	tester->DLogTestMessage(1, "Transient Detect Finger Board Calibration");

	if (!isFingerBoardOK(slot, "LTXC_PHX_FPVIx_HPVIx"))
	{
		tester->DLogFailMessage(slot,0,0, "Fingerboard Compatibility", " Failed");
		return false;
	}

	StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

	// Initialize board
	qfvi-> BoardInit(slot);

	TDFingerCardSetup(slot);

	std::ostringstream sName;
	sName << "Slot" << slot << "." ;
	string slotName = sName.str();

	double 	vmax = 20.0;

	// Set the Rail supply voltage to -20/20V
	qfvi->SetPowerRails(slot, channel, -vmax, vmax);
	qfvi->WaitWithSlotWrite(RAIL_TIME * 1000, slot);

	qfvi->WaitForRailsReady(slot, channel);

	qfvi->SetBandWidth(slot, channel,  5000.0, 0.0); // Set BW to 5K, CC to 0

	// Set Clamps
	qfvi->SetIClamps(slot, channel, 5.0e-6, -5.0e-6, 5.0e-6);
	qfvi->SetVClamps(slot, channel, 10.0, -10.0, vmax);
	qfvi->SetCurrent(slot, channel, 0.0, 5.0e-6, QFVI_AMP_METER_COMP_OFF);
	qfvi->SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, 2.5);

	qfvi->Connect( slot, channel, QFVI_REMOTE );
	qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L);
//	PhxXAdapterUtils::controlXAdapterCalRelays(slot,
//			false, // force_hi
//			false, // sense_hi
//			true, // force_low
//			false, // sense_low
//			false // guard_hi
//	);
//	g_pmu->close_relay_analog_bus_lo(slot, g_pmuChan1, 0x20000); // BLF_GND  K27

	ResetSMUX(slot);
	std::ostringstream sm_hf;
	sm_hf << slotName << "VI_" << channel << "_A_HF" ;
	std::ostringstream sm_lf;
	sm_lf << slotName << "VI_" << channel << "_A_LF" ;

	const Core::Resource sm_hf_rsrc(sm_hf.str());
	Core::Resource rsrc(sm_hf_rsrc);
	const Core::Resource sm_lf_rsrc(sm_lf.str());
	rsrc += sm_lf_rsrc;

	// close SmartMatrix High and Low sense relays (using high force and low force resource names)
	QfviX_SM_Connect_Sense(rsrc);
	qfvi->WaitWithSlotWrite(relay_time, slot);

	//close SmartMatrix High and Low force relays
	QfviX_SM_Connect(rsrc);
	qfvi->WaitWithSlotWrite(relay_time, slot);

	// initialize SPI and pulse circuit control inputs for positive pulse generation
	wrData = V_TRIG | V_CTRL | SPI_CS | SPI_DOUT | SPI_RESET;
	PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
	WaitWithSlotWrite(spi_delay, slot);

	// Connect the Pulse Generator output to FPVIx first channel HS (U38) (CTRL_K1 = 1)
	// Connect the Pulse Generator floating GND to FPVIx first channel LF (U63) (CTRL_25 = 1)
	// set pulse time 33mS (P_WIDTH_CONTROL_N = 0)
	UINT data = 0x1000001;
	WriteSPI(slot, data);

	int samples = 20;   // samples in a pulse
	int measCount = 10; // number of measured pulses

	// Record sequence that triggers pulse circuit,
	// and makes 20 voltage measurements (1ms apart),
	StiIDriver::ClearSequencer();
	StiIDriver::StartSequenceRecording("33mS_PulseAndMeasure");
	if (isFPVI_CalPulseGen)
	{
		FPVIVRF::GateOn(slot, channel);
		StiIDriver::SequenceWait(2.0e-3);
		// clear V_TRIG to generate pulse
		wrData &= V_TRIG ^ I2C_CTL_MASK;
		PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
		StiIDriver::SequenceWait(10.0e-6);
		// set V_TRIG
		wrData |= V_TRIG;
		PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
		StiIDriver::SequenceWait(20.0e-3);
		// measure samples
		FPVIVRF::MeasureSetup(slot, channel, samples);
		SeqMakeMeasureTag (slot, ((channel-1) << 20) + (QFVI_MODE_VOLTAGE << 17) + (QFVI_RANGE_2P5V  << 12) + samples);
		StiIDriver::SequenceWait(1.0e-3 * (samples + 1));
		FPVIVRF::GateOff(slot, channel, QFVI_GATEOFF_DEFAULT);
		StiIDriver::SequenceWait(20.0e-3);
	}
	else {
		qfvi->GateOn(slot, channel);
		StiIDriver::SequenceWait(2.0e-3);
		// clear V_TRIG to generate pulse
		wrData &= V_TRIG ^ I2C_CTL_MASK;
		PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
		StiIDriver::SequenceWait(10.0e-6);
		// set V_TRIG
		wrData |= V_TRIG;
		PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
		StiIDriver::SequenceWait(20.0e-3);
		// measure samples
		qfvi->MeasureSetup(slot, channel, QFVI_INTERNAL, samples, 1.0e-3, SYNCBUS_LINE_DISABLED, true);
		StiIDriver::SequenceWait(1.0e-3 * (samples + 1));
		qfvi->GateOff(slot, channel);
		StiIDriver::SequenceWait(20.0e-3);
	}
	StiIDriver::EndSequenceRecording();

	// measure positive pulse amplitude
	if (EVt_CONNECTED_TO_TESTER)
	{
	  int jLim = 1;
	  for (int j=0; j<jLim; j++)
	  {
		vPosPulse = 0;
		for (int i=0; i<measCount; i++)
		{
			StiIDriver::StartSequence("33mS_PulseAndMeasure");
			StiIDriver::WaitForSequencer();
			vPosPulse += qfvi->ReadMeasuredAverage(slot, channel, samples);
	        StiIDriver::AbortSequence();
		}
		vPosPulse /= measCount;
	  }
	}
	vPosPulseDiff = 1 - vPosPulse;

	// set negative polarity for Pulse generator output (V_CTRL = 0)
	wrData &= V_CTRL ^ I2C_CTL_MASK;
	PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
	qfvi->WaitWithSlotWrite(spi_delay, slot);

	// Record sequence that triggers pulse circuit,
	// and makes 20 voltage measurements (1ms apart),
	StiIDriver::ClearSequencer();
	StiIDriver::StartSequenceRecording("33mS_PulseAndMeasure_Neg");
	if (isFPVI_CalPulseGen) {
		FPVIVRF::GateOn(slot, channel);
		StiIDriver::SequenceWait(2.0e-3);
		// clear V_TRIG to generate pulse
		wrData &= V_TRIG ^ I2C_CTL_MASK;
		PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
		StiIDriver::SequenceWait(10.0e-6);
		// set V_TRIG
		wrData |= V_TRIG;
		PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
		StiIDriver::SequenceWait(20.0e-3);
		// measure samples
		FPVIVRF::MeasureSetup(slot, channel, samples);
		SeqMakeMeasureTag (slot, ((channel-1) << 20) + (QFVI_MODE_VOLTAGE << 17) + (QFVI_RANGE_2P5V  << 12) + samples);
		StiIDriver::SequenceWait(1.0e-3 * (samples + 1));
		FPVIVRF::GateOff(slot, channel, QFVI_GATEOFF_DEFAULT);
		StiIDriver::SequenceWait(20.0e-3);
	}
	else {
		qfvi->GateOn(slot, channel);
		StiIDriver::SequenceWait(2.0e-3);
		// clear V_TRIG to generate pulse
		wrData &= V_TRIG ^ I2C_CTL_MASK;
		PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
		StiIDriver::SequenceWait(10.0e-6);
		// set V_TRIG
		wrData |= V_TRIG;
		PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
		StiIDriver::SequenceWait(20.0e-3);
		// measure samples
		qfvi->MeasureSetup(slot, channel, QFVI_INTERNAL, samples, 1.0e-3, SYNCBUS_LINE_DISABLED, true);
		StiIDriver::SequenceWait(1.0e-3 * (samples + 1));
		qfvi->GateOff(slot, channel);
		StiIDriver::SequenceWait(20.0e-3);
	}
	StiIDriver::EndSequenceRecording();

	// measure negative pulse amplitude
	if (EVt_CONNECTED_TO_TESTER)
	{
	  int jLim = 1;
	  for (int j=0; j<jLim; j++)
	  {
		vNegPulse = 0;
		for (int i=0; i<measCount; i++)
		{
			StiIDriver::StartSequence("33mS_PulseAndMeasure_Neg");
			StiIDriver::WaitForSequencer();
			vNegPulse += qfvi->ReadMeasuredAverage(slot, channel, samples);
	        StiIDriver::AbortSequence();
		}
		vNegPulse /= measCount;
	  }
	}
	vNegPulseDiff = -1 - vNegPulse;

	// Disconnect the Pulse Generator
	data = 0x0; // data = 0
	WriteSPI(slot, data);
	qfvi->WaitWithSlotWrite(spi_delay, slot);

	//open SmartMatrix High force and Low force relays
	QfviX_SM_Disconnect(rsrc);
	qfvi->WaitWithSlotWrite(relay_time, slot);

	//open SmartMatrix High and Low sense relays
	QfviX_SM_Disconnect_Sense(rsrc);
	qfvi->WaitWithSlotWrite(relay_time, slot);

//	g_pmu->open_relay_analog_bus_lo(slot, g_pmuChan1, 0x20000); // BLF_GND  K27
//	PhxXAdapterUtils::controlXAdapterCalRelays(slot, false);
	qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L);
	qfvi->Disconnect( slot, channel );

	overall_result &= tester->DLog(0, "Measure V Pulse Positive", vPosPulse,  0.9,  1.1, U_V, "", slot, 0);
	overall_result &= tester->DLog(-1000, "Measure V Pulse Negative", vNegPulse, -1.1, -0.9, U_V, "", slot, 0);

	return overall_result;
}

//------------------------------------------------------------------------------
bool VerifyTransientDetectAC(UINT slot)
{
	enum {SENSE_HIGH, SENSE_LOW};

	char 	msg[256];
	bool overall_result  = true;
	const int relay_time = 7000;
	QFVI_TRANSIENT_ALARM_STATE alarmState = QFVI_TRANSIENT_ALARM_NONE;
	const unsigned int seg1 = 1;
	const int spi_delay         = 10;
	int masterSDU= (slot < 32 ) ? 0 : 32;

	GetUserSelections(slot);
	int StartChannel    = g_firstChannelTested;
	int EndChannel 	    = g_lastChannelTested;

	char title[128];
	snprintf(title, sizeof(title), "qfvi: Voltage Transient Detect AC" );
	tester->DLogTestTitle(title);

	if (!isFingerBoardOK(slot, "LTXC_PHX_FPVIx_HPVIx"))
	{
		tester->DLogFailMessage(slot,0,0, "Fingerboard Compatibility", " Failed");
		return false;
	}

	StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

	// Initialize board
	qfvi-> BoardInit(slot);

	TDFingerCardSetup(slot);

	if (!CalibratePulseGenerator(slot))
		return false;

	std::ostringstream sName;
	sName << "Slot" << slot << "." ;
	string slotName = sName.str();

	for (int channel = StartChannel ; channel <= EndChannel ; channel++)
	{
		if (RESET_PUSHED)
			break;

		double 	vmax = 20.0;

		// Set the Rail supply voltage to -20/20V
		qfvi->SetPowerRails(slot, channel, -vmax, vmax);
		qfvi->WaitWithSlotWrite(RAIL_TIME * 1000, slot);

		qfvi->WaitForRailsReady(slot, channel);

		qfvi->SetBandWidth(slot, channel,  5000.0, 0.0); // Set BW to 5K, CC to 0

		// Set Clamps
		qfvi->SetIClamps(slot, channel, 5.0e-6, -5.0e-6, 5.0e-6);
		qfvi->SetVClamps(slot, channel, 10.0, -10.0, vmax);
		qfvi->SetCurrent(slot, channel, 0.0, 5.0e-6, QFVI_AMP_METER_COMP_OFF);
		qfvi->SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, 2.5);

		qfvi->Connect( slot, channel, QFVI_REMOTE );
		qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L);

//		for (int senseInput = SENSE_HIGH; senseInput <= SENSE_LOW; senseInput++)
		{
			int senseInput = SENSE_HIGH;

			std::ostringstream sm_hf;
			sm_hf << slotName << "VI_" << channel << "_A_HF" ;

			const Core::Resource sm_hf_rsrc(sm_hf.str());

			//close SmartMatrix High sense relay (using high force resource name)
			QfviX_SM_Connect_Sense(sm_hf_rsrc);
			qfvi->WaitWithSlotWrite(relay_time, slot);

			//close SmartMatrix High force relay
			QfviX_SM_Connect(sm_hf_rsrc);
			qfvi->WaitWithSlotWrite(relay_time, slot);

			// close all low force and low sense relays
			ConnectSMuxAll(slot, channel, false);

			// ***************** test 1/3. High/Low Sense Upper Comparator **************************
			// Connect the Pulse Generator output to FPVIx channel HS (U38) (CTRL_K(channel))
			// Connect the Pulse Generator floating GND to FPVIx channel LF (U63) (CTRL_25 = 1)
			// set pulse time 1uS (P_WIDTH_CONTROL_N = 1)
			UINT data = (senseInput == SENSE_HIGH) ? 1 << (channel - 1) : 0x100 << (channel - 1);
			data |= 0x81000000;
			WriteSPI(slot, data);

			// initialize SPI and pulse circuit control inputs for positive pulse generation
			wrData = V_TRIG | V_CTRL | SPI_CS | SPI_DOUT | SPI_RESET;
			PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
			WaitWithSlotWrite(spi_delay, masterSDU);

			// Gate: ON
			qfvi-> GateOn(slot, channel);

			double vLevel = 1.15 - vPosPulseDiff;
			const int measSamples = 20;
			const double step = 0.002; // 2mV

			// Prepare GPIO for positive pulse (V_CTRL = 1)
			//     0xce   = byte 1 WR data - bit0 = 0 LED
			//                               bit1 = 1 V_TRIG
			//                               bit2 = 1 V_CTRL 1 - positive polarity pulse
			//                               bit3 = 1 SPI_CS
			//                               bit4 = 0 SPI_DIN
			//                               bit5 = 0 SPI_SCLK
			//                               bit6 = 1 SPI_DOUT
			//                               bit7 = 1 SPI_RESET
			wrData = V_TRIG | V_CTRL | SPI_CS | SPI_DOUT | SPI_RESET;
			PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
			WaitWithSlotWrite(spi_delay, masterSDU);

			while (vLevel > 0.85 - vPosPulseDiff)
			{
				qfvi->SetTransientDetect(slot, channel, QFVI_MODE_VOLTAGE, QFVI_TRANSIENT_TRIP_HIGH, vLevel, vLevel);
				qfvi->WaitWithSlotWrite( 100, slot);		//	100 usec
				int count = 0;
				for (int i=0; i<measSamples; i++)
				{
					qfvi->ClearTransientDetectAlarms( slot, channel);
					qfvi->WaitWithSlotWrite( 100, slot);	//	100 usec

					// Generate pulse
					wrData &= V_TRIG ^ I2C_CTL_MASK;
					PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
					WaitWithSlotWrite(spi_delay, masterSDU);

					wrData |= V_TRIG;
					PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
					WaitWithSlotWrite(spi_delay, masterSDU);

					if (EVt_CONNECTED_TO_TESTER)
					{
						alarmState = qfvi->TransientDetectAlarms( slot, channel);
					}
					else
					{
						alarmState = QFVI_TRANSIENT_ALARM_NONE;
					}

					if (alarmState == QFVI_ALARM_TRANSIENT_HIGHLIMIT)
						count ++;
				}
				if (count > measSamples/2)
					break;
				vLevel -= step;
			}
			vLevel += vPosPulseDiff;

			// TestID's start over on each channel
			snprintf(msg, sizeof(msg), "%s Sense Upper Comparator", (senseInput == SENSE_HIGH) ? "High" : "Low");
			overall_result &= tester->DLog(2000 * (senseInput + 1), msg, vLevel, 0.9, 1.1, U_V, "", slot, channel);

			// ****************** test 2/4. High/Low Sense Lower Comparator **********************

			// set negative polarity for Pulse generator output (V_CTRL = 0)
			wrData &= V_CTRL ^ I2C_CTL_MASK;
			PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
			qfvi->WaitWithSlotWrite(spi_delay, masterSDU);

			vLevel = -1.15 - vNegPulseDiff; // ~ -1.2V
			while (vLevel < -0.85 - vNegPulseDiff)
			{
				qfvi->SetTransientDetect(slot, channel, QFVI_MODE_VOLTAGE, QFVI_TRANSIENT_TRIP_LOW, vLevel, vLevel);
				qfvi->WaitWithSlotWrite( 100, slot);		//	100 usec
				int count = 0;
				for (int i=0; i<measSamples; i++)
				{
					qfvi->ClearTransientDetectAlarms( slot, channel);
					qfvi->WaitWithSlotWrite( 100, slot);	//	100 usec

					// Generate pulse
					wrData &= V_TRIG ^ I2C_CTL_MASK;
					PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
					WaitWithSlotWrite(spi_delay, masterSDU);

					wrData |= V_TRIG;
					PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
					WaitWithSlotWrite(spi_delay, masterSDU);



					if (EVt_CONNECTED_TO_TESTER)
					{
						alarmState = qfvi->TransientDetectAlarms( slot, channel);
					}
					else
					{
						alarmState = QFVI_TRANSIENT_ALARM_NONE;
					}

					if (alarmState == QFVI_ALARM_TRANSIENT_LOWLIMIT)
						count ++;
				}
				if (count > measSamples/2)
					break;
				vLevel += step;
			}

			vLevel += vNegPulseDiff;
			snprintf(msg, sizeof(msg), "%s Sense Lower Comparator", (senseInput == SENSE_HIGH) ? "High" : "Low");
			overall_result &= tester->DLog(-1000, msg, vLevel, -1.1, -0.9, U_V, "", slot, channel);

			// Gate: OFF
			qfvi-> GateOff(slot, channel);

			// Disconnect the Pulse Generator
			data = 0x0; // data = 0
			WriteSPI(slot, data);
			qfvi->WaitWithSlotWrite(spi_delay, slot);

			// open all low force and low sense relays
			DisconnectSMuxAll(slot, channel, false);

			//open SmartMatrix High force relay
			QfviX_SM_Disconnect(sm_hf_rsrc);
			qfvi->WaitWithSlotWrite(relay_time, slot);

			//open SmartMatrix High sense relay
			QfviX_SM_Disconnect_Sense(sm_hf_rsrc);
			qfvi->WaitWithSlotWrite(relay_time, slot);
		}

		{
			int senseInput = SENSE_LOW;

			std::ostringstream sm_lf;
			sm_lf << slotName << "VI_" << channel << "_A_LF" ;

			const Core::Resource sm_lf_rsrc(sm_lf.str());

			//close SmartMatrix Low sense relay (using high force resource name)
			QfviX_SM_Connect_Sense(sm_lf_rsrc);
			qfvi->WaitWithSlotWrite(relay_time, slot);

			//close SmartMatrix Low force relay
			QfviX_SM_Connect(sm_lf_rsrc);
			qfvi->WaitWithSlotWrite(relay_time, slot);

			// close all high force and high sense relays
			ConnectSMuxAll(slot, channel, true);

			// ***************** test 1/3. High/Low Sense Upper Comparator **************************
			// Connect the Pulse Generator output to FPVIx channel LS (U39) (CTRL_K(channel))
			// Connect the Pulse Generator floating GND to FPVIx channel LF (U63) (CTRL_25 = 1)
			// set pulse time 1uS (P_WIDTH_CONTROL_N = 1)
			UINT data = (senseInput == SENSE_HIGH) ? 1 << (channel - 1) : 0x100 << (channel - 1);
			data |= 0x81000000;
			WriteSPI(slot, data);

			// initialize SPI and pulse circuit control inputs for positive pulse generation
			wrData = V_TRIG | V_CTRL | SPI_CS | SPI_DOUT | SPI_RESET;
			PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
			WaitWithSlotWrite(spi_delay, masterSDU);

			// Gate: ON
			qfvi-> GateOn(slot, channel);

			double vLevel = 1.15 - vPosPulseDiff;
			const int measSamples = 20;
			const double step = 0.002; // 2mV

			// Prepare GPIO for positive pulse (V_CTRL = 1)
			//     0xce   = byte 1 WR data - bit0 = 0 LED
			//                               bit1 = 1 V_TRIG
			//                               bit2 = 1 V_CTRL 1 - positive polarity pulse
			//                               bit3 = 1 SPI_CS
			//                               bit4 = 0 SPI_DIN
			//                               bit5 = 0 SPI_SCLK
			//                               bit6 = 1 SPI_DOUT
			//                               bit7 = 1 SPI_RESET
			wrData = V_TRIG | V_CTRL | SPI_CS | SPI_DOUT | SPI_RESET;
			PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
			WaitWithSlotWrite(spi_delay, masterSDU);

			while (vLevel > 0.85 - vPosPulseDiff)
			{
				qfvi->SetTransientDetect(slot, channel, QFVI_MODE_VOLTAGE, QFVI_TRANSIENT_TRIP_LOW, -vLevel, -vLevel);
				qfvi->WaitWithSlotWrite( 100, slot);		//	100 usec
				int count = 0;
				for (int i=0; i<measSamples; i++)
				{
					qfvi->ClearTransientDetectAlarms( slot, channel);
					qfvi->WaitWithSlotWrite( 100, slot);	//	100 usec

					// Generate pulse
					wrData &= V_TRIG ^ I2C_CTL_MASK;
					PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
					WaitWithSlotWrite(spi_delay, masterSDU);

					wrData |= V_TRIG;
					PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
					WaitWithSlotWrite(spi_delay, masterSDU);

					if (EVt_CONNECTED_TO_TESTER)
					{
						alarmState = qfvi->TransientDetectAlarms( slot, channel);
					}
					else
					{
						alarmState = QFVI_TRANSIENT_ALARM_NONE;
					}

					if (alarmState == QFVI_ALARM_TRANSIENT_LOWLIMIT)
						count ++;
				}
				if (count > measSamples/2)
					break;
				vLevel -= step;
			}

			vLevel += vPosPulseDiff;
			// TestID's start over on each channel
			snprintf(msg, sizeof(msg), "%s Sense Upper Comparator", (senseInput == SENSE_HIGH) ? "High" : "Low");
			overall_result &= tester->DLog(2000 * (senseInput + 1), msg, vLevel, 0.9, 1.1, U_V, "", slot, channel);

			// ****************** test 2/4. High/Low Sense Lower Comparator **********************

			// set negative polarity for Pulse generator output (V_CTRL = 0)
			wrData &= V_CTRL ^ I2C_CTL_MASK;
			PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
			qfvi->WaitWithSlotWrite(spi_delay, masterSDU);

			vLevel = -1.15 - vNegPulseDiff; // ~ -1.2V
			while (vLevel < -0.85 - vNegPulseDiff)
			{
				qfvi->SetTransientDetect(slot, channel, QFVI_MODE_VOLTAGE, QFVI_TRANSIENT_TRIP_HIGH, -vLevel, -vLevel);
				qfvi->WaitWithSlotWrite( 100, slot);		//	100 usec
				int count = 0;
				for (int i=0; i<measSamples; i++)
				{
					qfvi->ClearTransientDetectAlarms( slot, channel);
					qfvi->WaitWithSlotWrite( 100, slot);	//	100 usec

					// Generate pulse
					wrData &= V_TRIG ^ I2C_CTL_MASK;
					PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
					WaitWithSlotWrite(spi_delay, masterSDU);

					wrData |= V_TRIG;
					PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
					WaitWithSlotWrite(spi_delay, masterSDU);



					if (EVt_CONNECTED_TO_TESTER)
					{
						alarmState = qfvi->TransientDetectAlarms( slot, channel);
					}
					else
					{
						alarmState = QFVI_TRANSIENT_ALARM_NONE;
					}

					if (alarmState == QFVI_ALARM_TRANSIENT_HIGHLIMIT)
						count ++;
				}
				if (count > measSamples/2)
					break;
				vLevel += step;
			}

			vLevel += vNegPulseDiff;
			snprintf(msg, sizeof(msg), "%s Sense Lower Comparator", (senseInput == SENSE_HIGH) ? "High" : "Low");
			overall_result &= tester->DLog(-1000, msg, vLevel, -1.1, -0.9, U_V, "", slot, channel);

			// Gate: OFF
			qfvi-> GateOff(slot, channel);

			// Disconnect the Pulse Generator
			data = 0x0; // data = 0
			WriteSPI(slot, data);
			qfvi->WaitWithSlotWrite(spi_delay, slot);

			// open all high force and high sense relays
			DisconnectSMuxAll(slot, channel, true);

			//open SmartMatrix Low force relay
			QfviX_SM_Disconnect(sm_lf_rsrc);
			qfvi->WaitWithSlotWrite(relay_time, slot);

			//open SmartMatrix Low sense relay
			QfviX_SM_Disconnect_Sense(sm_lf_rsrc);
			qfvi->WaitWithSlotWrite(relay_time, slot);
		}
		qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L);
		qfvi->Disconnect( slot, channel );
	}
	return overall_result;
}

//------------------------------------------------------------------------------
bool VerifyTransientDetectVoltageOverrange(UINT slot)
{
	bool 	overall_result 	= true;

	const int relay_time = 7000;
	const unsigned int seg1 = 1;
	const int spi_delay         = 10;
	int masterSDU= (slot < 32 ) ? 0 : 32;

	GetUserSelections(slot);
	int StartChannel    = g_firstChannelTested;
	int EndChannel 	    = g_lastChannelTested;

	QFVI_TRANSIENT_ALARM_STATE alarmState = QFVI_TRANSIENT_ALARM_NONE;

	char title[128];
	snprintf(title, sizeof(title), "qfvi: Transient Detect Voltage Overrange" );
	tester->DLogTestTitle(title);

	if (!isFingerBoardOK(slot, "LTXC_PHX_FPVIx_HPVIx"))
	{
		tester->DLogFailMessage(slot,0,0, "Fingerboard Compatibility", " Failed");
		return false;
	}

	StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

	// Initialize board
	qfvi-> BoardInit(slot);

	TDFingerCardSetup(slot);

	std::ostringstream sName;
	sName << "Slot" << slot << "." ;
	string slotName = sName.str();

	for (int channel = StartChannel ; channel <= EndChannel ; channel++)
	{
		int load_channel;
		if (channel % 4 == 1)
			load_channel = 2;
		else
			load_channel = 1;
		if (channel > 4)
			load_channel += 4;

		qfvi->Connect( slot, channel, QFVI_REMOTE );
		qfvi->Connect( slot, load_channel, QFVI_REMOTE );

	    qfvi->SetRelays(slot, load_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_LOCAL_LS);
	    qfvi->SetRelays(slot, load_channel, QFVI_RELAY_OPEN, QFVI_RELAY_LS);
	    qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_LOCAL_LS);
	    qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_LS);
		// Connect the Test channel and the load channels together
		qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L);
		qfvi->SetRelays(slot, load_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L);
		qfvi->WaitWithSlotWrite(20000, slot);

		// Set Band Width (BW) and Cap Compensation (CC) gain
		qfvi-> SetBandWidth(slot, channel, 5000.0, 0.0); // Set BW to 5K, CC to 0
		qfvi-> SetBandWidth(slot, load_channel, 5000.0, 0.0); // Set BW to 5K, CC to 0

        // Set the Rail supply voltage to +60.0V
        qfvi-> SetPowerRails(slot, channel, -1.0, 60.0);
        qfvi-> SetPowerRails(slot, load_channel, -1.0, 60.0);
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
        qfvi -> WaitForRailsReady(slot, channel);
        qfvi -> WaitForRailsReady(slot, load_channel);

        // Set VClamps
        qfvi-> SetVClamps(slot, channel, 60.0, -1.0, 60.0);
        qfvi-> SetIClamps(slot, load_channel, 0.1, -0.1, 0.5);
		qfvi->SetMeasure(slot, channel, QFVI_MODE_VOLTAGE, 60.0);
		qfvi->SetMeasure(slot, load_channel, QFVI_MODE_VOLTAGE, 60.0);

		std::ostringstream sm_hf;
		sm_hf << slotName << "VI_" << channel << "_A_HF" ;
		const Core::Resource rsrc(sm_hf.str());
		//close SmartMatrix High sense relay
		QfviX_SM_Connect_Sense(rsrc);
		qfvi->WaitWithSlotWrite(relay_time, slot);
		//close SmartMatrix High force relay
		QfviX_SM_Connect(rsrc);
		qfvi->WaitWithSlotWrite(relay_time, slot);

		std::ostringstream load_sm_hf;
		load_sm_hf << slotName << "VI_" << load_channel << "_A_HF" ;
		const Core::Resource load_rsrc(load_sm_hf.str());
		//close SmartMatrix High sense relay
		QfviX_SM_Connect_Sense(load_rsrc);
		qfvi->WaitWithSlotWrite(relay_time, slot);
		//close SmartMatrix High force relay
		QfviX_SM_Connect(load_rsrc);
		qfvi->WaitWithSlotWrite(relay_time, slot);

		// Connect the Pulse Generator output to FPVIx channel HS (U38) (CTRL_K(channel))
		// Connect the Pulse Generator floating GND to FPVIx channel LF (U63) (CTRL_25 = 1)
		// set pulse time 1uS (P_WIDTH_CONTROL_N = 1)
		UINT data = 1 << (channel - 1);
		data |= 0x81000000;
		WriteSPI(slot, data);

		// initialize SPI and pulse circuit control inputs for positive pulse generation
		wrData = V_TRIG | V_CTRL | SPI_CS | SPI_DOUT | SPI_RESET;
		PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
		WaitWithSlotWrite(spi_delay, slot);

		qfvi->SetCurrent(slot, channel, 0.0, 5.0e-6, QFVI_AMP_METER_COMP_OFF);
		qfvi->SetVoltage(slot, load_channel, 60.0, 60.0, QFVI_AMP_METER_COMP_OFF);

        // set the transient detect high threshold voltage to 60.5
		qfvi->SetTransientDetect(slot, channel, QFVI_MODE_VOLTAGE, QFVI_TRANSIENT_TRIP_HIGH, 60.5, 60.5);
		qfvi->WaitWithSlotWrite( 100, slot);		//	100 usec

		qfvi-> GateOn(slot, channel);
		qfvi-> GateOn(slot, load_channel);
		qfvi->WaitWithSlotWrite( 15000, slot);	//	2 msec

		qfvi->ClearTransientDetectAlarms( slot, channel);
		qfvi->WaitWithSlotWrite( 1000, slot);	//	1 msec

		if (EVt_CONNECTED_TO_TESTER)
		{
			alarmState = qfvi->TransientDetectAlarms( slot, channel);
		}
		else
		{
			alarmState = QFVI_TRANSIENT_ALARM_NONE;
		}

//		bool success = (alarmState == QFVI_ALARM_TRANSIENT_HIGHLIMIT);
		overall_result &= tester->DLog(0, "Check for High Transient Alarm is not detected", alarmState, 0, 0, U_INT, "", slot, channel);
//		printf("alarmState = %d\n", alarmState);

//		double measured = qfvi->MeasureAverage(slot, channel, 10, 1e-3);
//		printf("Test Channel Voltage = %f\n", measured);
//		measured = qfvi->MeasureAverage(slot, load_channel, 10, 1e-3);
//		printf("Load channel Voltage = %f\n", measured);

		qfvi->ClearTransientDetectAlarms( slot, channel);
		qfvi->WaitWithSlotWrite( 1000, slot);	//	100 usec

		// Generate pulse
		wrData &= V_TRIG ^ I2C_CTL_MASK;
		PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
		WaitWithSlotWrite(spi_delay, slot);

		wrData |= V_TRIG;
		PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
		WaitWithSlotWrite(1000, slot);

		if (EVt_CONNECTED_TO_TESTER)
		{
			alarmState = qfvi->TransientDetectAlarms( slot, channel);
		}
		else
		{
			alarmState = QFVI_TRANSIENT_ALARM_NONE;
		}

//		bool success = (alarmState == QFVI_ALARM_TRANSIENT_HIGHLIMIT);
		overall_result &= tester->DLog(QFVI_AUTO_INCREMENT_ID, "Check for High Transient Alarm is detected", alarmState, 1, 1, U_INT, "", slot, channel);
//		printf("alarmState = %d\n", alarmState);

		qfvi->SetVoltage(slot, load_channel, 0.0, 60.0, QFVI_AMP_METER_COMP_OFF);
		qfvi-> GateOff(slot, channel);
		qfvi-> GateOff(slot, load_channel);
		qfvi->WaitWithSlotWrite( 15000, slot);	//	2 msec





		// set negative polarity for Pulse generator output (V_CTRL = 0)
		wrData &= V_CTRL ^ I2C_CTL_MASK;
		PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
		qfvi->WaitWithSlotWrite(spi_delay, slot);

        // Set the Rail supply voltage to +60.0V
        qfvi-> SetPowerRails(slot, channel, -60.0, 1.0);
        qfvi-> SetPowerRails(slot, load_channel, -60.0, 1.0);
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
        qfvi -> WaitForRailsReady(slot, channel);
        qfvi -> WaitForRailsReady(slot, load_channel);

        // Set VClamps
        qfvi-> SetVClamps(slot, channel, 1.0, -60.0, 60.0);

        qfvi->SetVoltage(slot, load_channel, -60.0, 60.0, QFVI_AMP_METER_COMP_OFF);

        // set the transient detect high threshold voltage to 60.5
		qfvi->SetTransientDetect(slot, channel, QFVI_MODE_VOLTAGE, QFVI_TRANSIENT_TRIP_LOW, -60.5, -60.5);
		qfvi->WaitWithSlotWrite( 100, slot);		//	100 usec

		qfvi-> GateOn(slot, channel);
		qfvi-> GateOn(slot, load_channel);
		qfvi->WaitWithSlotWrite( 15000, slot);	//	2 msec

		qfvi->ClearTransientDetectAlarms( slot, channel);
		qfvi->WaitWithSlotWrite( 1000, slot);	//	1 msec

		if (EVt_CONNECTED_TO_TESTER)
		{
			alarmState = qfvi->TransientDetectAlarms( slot, channel);
		}
		else
		{
			alarmState = QFVI_TRANSIENT_ALARM_NONE;
		}

		overall_result &= tester->DLog(QFVI_AUTO_INCREMENT_ID, "Check for Low Transient Alarm is not detected", alarmState, 0, 0, U_INT, "", slot, channel);

		qfvi->ClearTransientDetectAlarms( slot, channel);
		qfvi->WaitWithSlotWrite( 1000, slot);	//	100 usec

		// Generate pulse
		wrData &= V_TRIG ^ I2C_CTL_MASK;
		PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
		WaitWithSlotWrite(spi_delay, slot);

		wrData |= V_TRIG;
		PhxXAdapterUtils::PhxWriteReg(I2C_WR, masterSDU, seg1, wrData | I2C_WR_Base);
		WaitWithSlotWrite(1000, slot);

		if (EVt_CONNECTED_TO_TESTER)
		{
			alarmState = qfvi->TransientDetectAlarms( slot, channel);
		}
		else
		{
			alarmState = QFVI_TRANSIENT_ALARM_NONE;
		}

		overall_result &= tester->DLog(QFVI_AUTO_INCREMENT_ID, "Check for Low Transient Alarm is detected", alarmState, 2, 2, U_INT, "", slot, channel);

		qfvi->SetVoltage(slot, load_channel, 0.0, 60.0, QFVI_AMP_METER_COMP_OFF);
		qfvi-> GateOff(slot, channel);
		qfvi-> GateOff(slot, load_channel);
		qfvi->WaitWithSlotWrite( 15000, slot);	//	2 msec




		// Disconnect the Pulse Generator
		data = 0x0; // data = 0
		WriteSPI(slot, data);
		qfvi->WaitWithSlotWrite(spi_delay, slot);

		//open SmartMatrix High force relay
		QfviX_SM_Disconnect(rsrc);
		qfvi->WaitWithSlotWrite(relay_time, slot);
		//open SmartMatrix High sense relay
		QfviX_SM_Disconnect_Sense(rsrc);
		qfvi->WaitWithSlotWrite(relay_time, slot);
		//open SmartMatrix High force relay
		QfviX_SM_Disconnect(load_rsrc);
		qfvi->WaitWithSlotWrite(relay_time, slot);
		//open SmartMatrix High sense relay
		QfviX_SM_Disconnect_Sense(load_rsrc);
		qfvi->WaitWithSlotWrite(relay_time, slot);

		qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L);
		qfvi->SetRelays(slot, load_channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L);
	    qfvi->SetRelays(slot, load_channel, QFVI_RELAY_OPEN, QFVI_RELAY_LOCAL_LS);
	    qfvi->SetRelays(slot, load_channel, QFVI_RELAY_OPEN, QFVI_RELAY_LS);
	    qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_LOCAL_LS);
	    qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_LS);
		qfvi->WaitWithSlotWrite(20000, slot);
		qfvi->Disconnect( slot, channel );
		qfvi->Disconnect( slot, load_channel );
	}

	return overall_result;
}

//------------------------------------------------------------------------------
bool VerifyTransientDetectCurrentOverrange(UINT slot)
{
	bool overall_result = true;

	const int relay_time = 20000;
	QFVI_TRANSIENT_ALARM_STATE alarmState = QFVI_TRANSIENT_ALARM_NONE;

	GetUserSelections(slot);
	int StartChannel    = g_firstChannelTested;
	int EndChannel 	    = g_lastChannelTested;

	char title[128];
	snprintf(title, sizeof(title), "qfvi: Transient Detect Current Overrange" );
	tester->DLogTestTitle(title);

	if (!isFingerBoardOK(slot, "LTXC_PHX_FPVIx_HPVIx"))
	{
		tester->DLogFailMessage(slot,0,0, "Fingerboard Compatibility", " Failed");
		return false;
	}

	StiQfvi *qfvi = (StiQfvi*) GetIDriverPointer(TH_SLOT_QFVI);

	// Initialize board
	qfvi-> BoardInit(slot);

	TDFingerCardSetup(slot);

	std::ostringstream sName;
	sName << "Slot" << slot << "." ;
	string slotName = sName.str();

	for (int channel = StartChannel ; channel <= EndChannel ; channel++)
	{
		int load_channel;
		if (channel % 4 == 1)
			load_channel = 2;
		else
			load_channel = 1;
		if (channel > 4)
			load_channel += 4;

		qfvi->Connect( slot, channel, QFVI_REMOTE );
		qfvi->Connect( slot, load_channel, QFVI_REMOTE );

		// Connect the Test channel and the load channels together
		qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);
		qfvi->SetRelays(slot, channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L);
		qfvi->SetRelays(slot, load_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_H);
		qfvi->SetRelays(slot, load_channel, QFVI_RELAY_CLOSE, QFVI_RELAY_FORCE_CAL_L);
		qfvi->WaitWithSlotWrite(relay_time, slot);

		// Set Band Width (BW) and Cap Compensation (CC) gain
		qfvi-> SetBandWidth(slot, channel, 5000.0, 0.0); // Set BW to 5K, CC to 0
		qfvi-> SetBandWidth(slot, load_channel, 5000.0, 0.0); // Set BW to 5K, CC to 0

		qfvi-> GateOff(slot, channel);
		qfvi-> GateOff(slot, load_channel);

        // Set the Rail supply voltage to +/-15.0V
        qfvi-> SetPowerRails(slot, channel, -15.0, 15.0);
        qfvi-> SetPowerRails(slot, load_channel, -15.0, 15.0);
		qfvi->WaitWithSlotWrite(1000 * RAIL_TIME, slot);
        qfvi -> WaitForRailsReady(slot, channel);
        qfvi -> WaitForRailsReady(slot, load_channel);

        // Set VClamps
        qfvi-> SetVClamps(slot, channel, 1.0, -1.0, 5.0);
        qfvi-> SetVClamps(slot, load_channel, 10.0, -10.0, 10.0);

		qfvi->SetMeasure(slot, channel, QFVI_MODE_CURRENT, 0.5);
		// Program load channel to F:I -575mA, Vclamp +/-10V
        qfvi-> SetCurrent(slot, load_channel, -0.575, 5.0, QFVI_AMP_METER_COMP_OFF);
        // Program test channel to F:I 500mA on the 500mA current range. Vclamp +/-1V
        qfvi-> SetCurrent(slot, channel, 0.5, 0.5, QFVI_AMP_METER_COMP_OFF);

        // set the transient detect high threshold current to 550mA
		qfvi->SetTransientDetect(slot, channel, QFVI_MODE_CURRENT, QFVI_TRANSIENT_TRIP_HIGH, 0.45, 0.45);
		qfvi->WaitWithSlotWrite( 100, slot);		//	100 usec

		qfvi-> GateOn(slot, channel);
		qfvi-> GateOn(slot, load_channel);
		qfvi->WaitWithSlotWrite( 2000, slot);	//	2 msec

		qfvi->ClearTransientDetectAlarms( slot, channel);
		qfvi->WaitWithSlotWrite( 100, slot);	//	100 usec

		if (EVt_CONNECTED_TO_TESTER)
		{
			alarmState = qfvi->TransientDetectAlarms( slot, channel);
		}
		else
		{
			alarmState = QFVI_TRANSIENT_ALARM_NONE;
		}

		bool success = (alarmState == QFVI_ALARM_TRANSIENT_HIGHLIMIT);
		overall_result &= tester->DLog(0, "Check for High Transient Alarm is true", success, true, true, U_BOOL, "", slot, channel);
		printf("alarmState = %d\n", alarmState);

		// Program load channel to F:I -525mA
        qfvi-> SetCurrent(slot, load_channel, -0.525, 5.0, QFVI_AMP_METER_COMP_OFF);

		qfvi->ClearTransientDetectAlarms( slot, channel);
		qfvi->WaitWithSlotWrite( 100, slot);	//	100 usec

		if (EVt_CONNECTED_TO_TESTER)
		{
			alarmState = qfvi->TransientDetectAlarms( slot, channel);
		}
		else
		{
			alarmState = QFVI_TRANSIENT_ALARM_NONE;
		}

		success = (alarmState == QFVI_ALARM_TRANSIENT_HIGHLIMIT);
		overall_result &= tester->DLog(0, "Check for High Transient Alarm is false", success, true, true, U_BOOL, "", slot, channel);
		printf("alarmState = %d\n", alarmState);

		qfvi-> GateOff(slot, channel);
		qfvi-> GateOff(slot, load_channel);
		qfvi->WaitWithSlotWrite( 2000, slot);	//	2 msec

		// Program load channel to F:I 575mA, Vclamp +/-10V
        qfvi-> SetCurrent(slot, load_channel, 0.575, 5.0, QFVI_AMP_METER_COMP_OFF);
        // Program test channel to F:I -500mA on the 500mA current range. Vclamp +/-1V
        qfvi-> SetCurrent(slot, channel, -0.5, 0.5, QFVI_AMP_METER_COMP_OFF);

        // set the transient detect low threshold current to -550mA
		qfvi->SetTransientDetect(slot, channel, QFVI_MODE_CURRENT, QFVI_TRANSIENT_TRIP_LOW, -0.55, -0.55);
		qfvi->WaitWithSlotWrite( 100, slot);		//	100 usec

		qfvi-> GateOn(slot, channel);
		qfvi-> GateOn(slot, load_channel);
		qfvi->WaitWithSlotWrite( 2000, slot);	//	2 msec

		qfvi->ClearTransientDetectAlarms( slot, channel);
		qfvi->WaitWithSlotWrite( 100, slot);	//	100 usec

		if (EVt_CONNECTED_TO_TESTER)
		{
			alarmState = qfvi->TransientDetectAlarms( slot, channel);
		}
		else
		{
			alarmState = QFVI_TRANSIENT_ALARM_NONE;
		}

		success = (alarmState == QFVI_ALARM_TRANSIENT_LOWLIMIT);
		overall_result &= tester->DLog(0, "Check for Low Transient Alarm is true", success, true, true, U_BOOL, "", slot, channel);
		printf("alarmState = %d\n", alarmState);

		// Program load channel to F:I 525mA
        qfvi-> SetCurrent(slot, load_channel, 0.525, 5.0, QFVI_AMP_METER_COMP_OFF);

		qfvi->ClearTransientDetectAlarms( slot, channel);
		qfvi->WaitWithSlotWrite( 100, slot);	//	100 usec

		if (EVt_CONNECTED_TO_TESTER)
		{
			alarmState = qfvi->TransientDetectAlarms( slot, channel);
		}
		else
		{
			alarmState = QFVI_TRANSIENT_ALARM_NONE;
		}

		success = (alarmState == QFVI_ALARM_TRANSIENT_LOWLIMIT);
		overall_result &= tester->DLog(0, "Check for High Transient Alarm is false", success, false, false, U_BOOL, "", slot, channel);
		printf("alarmState = %d\n", alarmState);

		qfvi-> GateOff(slot, channel);
		qfvi-> GateOff(slot, load_channel);
		qfvi->WaitWithSlotWrite( 2000, slot);	//	2 msec

		qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);
		qfvi->SetRelays(slot, channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L);
		qfvi->SetRelays(slot, load_channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_H);
		qfvi->SetRelays(slot, load_channel, QFVI_RELAY_OPEN, QFVI_RELAY_FORCE_CAL_L);
		qfvi->WaitWithSlotWrite(relay_time, slot);
		qfvi->Disconnect( slot, channel );
		qfvi->Disconnect( slot, load_channel );
	}

	return overall_result;
}

bool CheckStatus(UINT slot, int channel, const char *statusString,
		STISTATUS functionStatus) 
{
	char completeStatusString[384];

	if (functionStatus != STISTATUS_OK) {
		snprintf(completeStatusString, sizeof(completeStatusString),
			"%s returned status: %i: %s", statusString, functionStatus,
			g_statusDescriptor[functionStatus]);

		tester->DLogFailMessage(slot, channel, -1, "", completeStatusString);
		return false;
	}

	return true;
} // end CheckStatus()

void setLogger::getTestID_Limits_Unit(int &testID, double& loLimit,
		double&hiLimit, STI_UNITS& unit) 
{
	testID = m_testID;
	loLimit = m_lowerLimit;
	hiLimit = m_upperLimit;
	unit = m_unit;
}

void setLogger::TargetAndBounds(QFVI_CALVER_TEST_TYPE testType,
		QFVI_RANGES forceRange, QFVI_RANGES measRange, double expectedValue,
	SAMPLE_SELECT         sampleType)
{
  // testTypes:
	//
  //SELF_TEST:
  // The QFVI measures a signal that it also forces;
  // tolerance = force tolerance + measure tolerance
  //SYSTEM_DMM_TEST:
  // The system DMM measures a signal that the QFVI forces (or measures)
  // tolerance = the force (or measure) tolerance
  //MEAS_ERROR_TEST:
  // The QFVI forces a signal.
  // (QFVI measured value - DMM measured value) is tested for 0.0 +/- measure tolerance
  //FORCE_GAIN_TEST/MEAS_GAIN_TEST:
  // The computed gain is compared against limits (cal only)

	// Store the parameters to allow sampleType to be modified independently

	m_testType    = testType;
	m_forceRange  = forceRange;
	m_measRange   = measRange;
	m_expectedVal = expectedValue;

  double negativeNumber = (expectedValue < 0.0) ? -1.0 : 1.0;
  // Smaller values of guardBandMultiplier produce tighter limits
  double guardBandMultiplier = g_factoryMode ? 0.95 : 1.00;

  // Force and measure tolerances are dependent on their respective ranges

	bool isVoltageRange = false;
  double forceRangeMax;
  double forceRangeHwMax;
	switch (forceRange) {
	  case QFVI_RANGE_60V:
	  case QFVI_RANGE_25V:
	  case QFVI_RANGE_10V:
	  case QFVI_RANGE_5V:
	  case QFVI_RANGE_2P5V:
			forceRangeMax = QfviGetRangeValue(forceRange);
			forceRangeHwMax = QfviGetFullScaleRangeValue(forceRange);
			isVoltageRange = true;
			break;
	  case QFVI_RANGE_1V:
      forceRangeMax = QfviGetMVRangeValue(forceRange);
  		forceRangeHwMax = QfviGetFullScaleMVRangeValue(forceRange);
		  isVoltageRange = true;
		  break;
		default:
			// All current ranges
      forceRangeMax = QfviGetRangeValue(forceRange);
  		forceRangeHwMax = QfviGetFullScaleRangeValue(forceRange);
		  isVoltageRange = false;
		  break;
	}

	double measRangeMax;
	double measRangeHwMax;
	if (isVoltageRange) {
		measRangeMax = QfviGetMVRangeValue(measRange);
		measRangeHwMax = QfviGetFullScaleMVRangeValue(measRange);
	} else { // All current ranges
		measRangeMax = QfviGetRangeValue(measRange);
		measRangeHwMax = QfviGetFullScaleRangeValue(measRange);
	}

  double target = expectedValue;
  double total_tolerance;
  double guard_tolerance;
  double upper_multiplier = 1.0; // Upper for positive values, Lower for negative
  double lower_multiplier = 1.0; // Lower for positive values, Upper for negative

	// Always use the verify tolerances when datalogging variance,
	// since the spread must be equally tight for both cal and verify.
	bool useVerifyTolerance = g_doingVerify;
	switch (sampleType) {
		case DLOG_VARIANCE:
			useVerifyTolerance = true;
			break;

		default:
			break;
	}

  // Both limits (upper and lower) are always specified to allow Cpk analysis.
  // Cpk analysis does not use the target value (not stored in STDF file).

	if (testType == FORCE_GAIN_TEST) {
    total_tolerance = (forceRangeHwMax - forceRangeMax) / forceRangeMax;

    // For force gain, the high limit is the important one.
    // Values above the high limit indicate that the DAC does not
    // have enough range to achieve the RangeMaximum (e.g. 60.0 V)
    //
    // Values below the low limit are functional, but resolution
    // is higher(=worse) than intended, or too much offset.
    //
    // The low limit is set loose for the initial development,
    // it can be adjusted later based on production trends.
    // (note the limits are intentionally not symmetrical)

    // Allow more room on minLimit (multipliers are swapped for negative values)
    upper_multiplier =  1.0;
    lower_multiplier =  3.0;
    m_unit = U_NULL;
  }

	else if (testType == MEAS_GAIN_TEST) {
    total_tolerance = (measRangeHwMax - measRangeMax) / measRangeHwMax;

    // For measure gain, the important limit is opposite of the force-gain.
    // Values below the low limit indicate that the DAC does not
    // have enough range to measure the RangeMaximum (e.g. 60.0 V)

    // Allow more room on maxLimit (multipliers are swapped for negative values)
    upper_multiplier =  3.0;
    lower_multiplier =  1.0;

    m_unit = U_NULL;
  }

	else if (testType == FORCE_CALFACTOR_TEST) {
    // The FORCE full-scale cal factor test computes the scaled DAC value
    // necessary to produce a nominal full-scale  (e.g. 60V) output.
    // The high limit is the hardware full-scale value (e.g. 61.44V)
    // The high limit is the full-scale hardware value (e.g. 61.44V)

    // Values above the high limit indicate that the DAC does not
    // have enough range to achieve the RangeMaximum (e.g. 60.0 V)
    //
    // The low limit is set loose for the initial development,
    // it can be adjusted later based on production trends.
    // (note the limits are intentionally not symmetrical)

    // e.g. 61.44 - 60.0
    total_tolerance = forceRangeHwMax - forceRangeMax;

    target = forceRangeMax * negativeNumber;
    upper_multiplier = 1.0;
    lower_multiplier = 3.0; // Allow more room on minLimit (for positive values)
    m_unit = datalogUnit[forceRange];

  }

	else if (testType == MEAS_CALFACTOR_TEST) {
    // The MEAS full-scale cal factor test computes the actual value
    // (after cal) represented by a full-scale measurement DAC (e.g. 61.44V)
    // The low limit is the nominal Full-scale value (e.g. 60V)

    // Values below the low limit indicate that the DAC does not
    // have enough range to measure a full-scale force value.

    // e.g. total_tolerace = 61.44 - 60.0 = 1.44V
    total_tolerance = measRangeHwMax - measRangeMax;

    target = measRangeHwMax * negativeNumber;
    upper_multiplier = 3.0;
    lower_multiplier = 1.0;
    m_unit = datalogUnit[measRange];
  }

	else if (testType == RAIL_BALANCED_TEST) {
		if (useVerifyTolerance) {
			total_tolerance = RAIL_VRF_VOLTAGE_TOLERANCE_BALANCED;
		} else {
			total_tolerance = RAIL_CAL_VOLTAGE_TOLERANCE_BALANCED;
		}
		m_unit = U_V;
	}

	else if (testType == RAIL_STACKED_TEST) {
		if (useVerifyTolerance) {
			total_tolerance = RAIL_VRF_VOLTAGE_TOLERANCE_STACKED;
		} else {
			total_tolerance = 0.0; // Stacked rails are not calibrated
		}
		m_unit = U_V;
	}

	else if (testType == RAIL_GAIN_TEST) {
		// RAIL_GAIN_TEST is not performed at verify
		// Limits are for examinator only (very loose)

		total_tolerance = RAIL_CAL_GAIN_TOLERANCE;
		m_unit = U_NULL;
	}

	else if (testType == RAIL_OFFSET_TEST) {
		// RAIL_OFFSET_TEST is not performed at verify
		// Limits are for examinator only (very loose)

		total_tolerance = RAIL_CAL_OFFSET_TOLERANCE;
		m_unit = U_V;
	}

	else if (testType == RAIL_CALFACTOR_TEST) {
		// The rails nominal range is approximately 11 to 36V,
		// the hardware range is approximately 8.2V to 37.5V
		//
		// The RAIL cal factor test computes the scaled DAC values
		// necessary to produce each end of the range, and tests both
		// of those values (i.e. calls this function twice).
		//
		// For both ends the limits are the same:
		// The high limit is the hardware full-scale value (approx 37.1V)
		// The low limit is the hardware zero-scale value (approx 8.2V)
		//
		// Values outside the hardware limits indicate that the
		// hardware (DAC) does not have enough range to achieve
		// the full nominal range after applying the cal factors.
		//
		// Since the test is essentially a single-limit test,
		// the opposite limit (the one at the other end of the DAC)
		// could never fail; the limit is only there for examinator.
		// (and the limits are intentionally not symmetrical)
		//
		// RAIL_CALFACTOR_TEST is not performed at verify

		double railHwMax = QFVI_RAIL_HW_MAX;
		double railHwMin = QFVI_RAIL_HW_MIN;
		if (expectedValue < 0.0) {
		  railHwMax = -(QFVI_RAIL_HW_MIN);
		  railHwMin = -(QFVI_RAIL_HW_MAX);
		}

    double hi_tolerance = railHwMax - expectedValue;
    double lo_tolerance = expectedValue - railHwMin;

		m_upperLimit = target + (hi_tolerance * guardBandMultiplier);
		m_lowerLimit = target - (lo_tolerance * guardBandMultiplier);

		target = expectedValue;

		m_unit = U_V;

		return;
	}

	else {
		// SYSTEM_DMM_TEST or SELF_TEST or MEAS_ERROR_TEST

    // Tolerance as a fraction of the range:
    double range_ErrorSpec = 0.001;
    double meas_tolerance;
    double force_tolerance;

    m_unit = datalogUnit[measRange];

    upper_multiplier = 1.0;
    lower_multiplier = 1.0;

		if (useVerifyTolerance) {
      // Tolerance values are always positive values:
      double measRange_tolerance  = measRangeMax  * range_ErrorSpec;
			double measValue_tolerance = fabs(expectedValue)
					* value_ErrorSpec[measRange];
      double forceRange_tolerance = forceRangeMax * range_ErrorSpec;
			double forceValue_tolerance = fabs(expectedValue)
					* value_ErrorSpec[forceRange];

      meas_tolerance  = measRange_tolerance  + measValue_tolerance;
      force_tolerance = forceRange_tolerance + forceValue_tolerance;

    }

    else /* get Calibration tolerance */
    {
      // During calibration, raw calpoint values are datalogged;
      // the limits are for Cpk analysis purposes only.
      //
      // Limits allow any value within the adjustment range,
      // and are further loosened by a factor of fullscale/calpoint,
      // i.e. 5.0/1.0 for the 5A range, and 1.0/0.8 for all other ranges.
      //
      // It is theoretically possible for the limits to fail,
      // if the gain and offset are both unusually high,
      // but if that happens, the hardware is defective,
      // and the checker will also fail.

      meas_tolerance = (measRangeHwMax - measRangeMax);
      force_tolerance = (forceRangeHwMax - forceRangeMax);
    }

    if (testType == SELF_TEST)
      total_tolerance = meas_tolerance + force_tolerance;

    else if (testType == SYSTEM_DMM_TEST)
      total_tolerance = force_tolerance;

		else
			// MEAS_ERROR_TEST
      total_tolerance = meas_tolerance;

    target = (testType == MEAS_ERROR_TEST) ? 0.0 : expectedValue;

	} // SYSTEM_DMM_TEST or SELF_TEST or MEAS_ERROR_TEST

	double TargetCpk = 2.0;
	switch (sampleType) {
		case DLOG_MEAN:
			break;
		case DLOG_ALL_SAMPLES:
			upper_multiplier *= g_DatalogSamplesLimit;
			lower_multiplier *= g_DatalogSamplesLimit;
			break;

		case DLOG_VARIANCE:
			// Target is the spec / (desired # of sigmas)
			target              = total_tolerance / (3.0 * TargetCpk);
			{
				double varianceLim  = total_tolerance * g_DatalogVarianceLimit;
			upper_multiplier = (varianceLim / target) - 1.0;
			lower_multiplier = (varianceLim / target) + 1.0;
			}
			expectedValue       = target;
			total_tolerance     = target;
			break;
	}

	if (expectedValue < 0.0) {
    // Swap the upper and lower multipliers
    double swap_temp = upper_multiplier;
    upper_multiplier = lower_multiplier;
    lower_multiplier = swap_temp;
  }

  guard_tolerance = total_tolerance * guardBandMultiplier;
  m_upperLimit = target + (upper_multiplier * guard_tolerance);
  m_lowerLimit = target - (lower_multiplier * guard_tolerance);

  return;

} // end setLogger::TargetAndBounds()


// Overloaded version when (forceRange == measRange)
void setLogger::TargetAndBounds(QFVI_CALVER_TEST_TYPE testType,
		QFVI_RANGES range, double expectedValue, SAMPLE_SELECT sampleType) 
{
	TargetAndBounds(testType, /*force*/range, /*meas*/range, expectedValue,
			sampleType);
}

////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////

void setLogger::SampleType(SAMPLE_SELECT sampleType)
{
	TargetAndBounds(m_testType, m_forceRange, m_measRange, m_expectedVal,
			sampleType);
	TestID(m_testIdRange, m_calpointIdx, m_testNumSelect, sampleType);
}
;

//---------------------------------------------------------------------------------------------------------------------
// GetMeterRangeV
//---------------------------------------------------------------------------------------------------------------------
static DcvMeter::Measure_Range GetMeterRangeV(double range)
{
  DcvMeter::Measure_Range range_volt;
	if (range <= 0.1) {
      range_volt = DcvMeter::DCVM_100_MILLI_V;
	} else if (range <= 1.0) {
      range_volt = DcvMeter::DCVM_1_V;
	} else if (range <= 10.0) {
      range_volt = DcvMeter::DCVM_10_V;
	} else {
      range_volt = DcvMeter::DCVM_100_V;
  }
  return range_volt;
}
;

struct VoltageResolutionXlate
{
	double range;
	double resolution;
	double nplc;
};

enum
{
	RANGE_100_MILLI_V,
	RANGE_1_V,
	RANGE_10_V,
	RANGE_100_V,
	RANGE_1000_V,
	VOLTAGERESLIST_SIZE
};

static VoltageResolutionXlate voltageOffsetResList[VOLTAGERESLIST_SIZE] =
{
	{   0.1,       0.0000001,      1.0},
	{   1.0,       0.000001,       1.0},
	{  10.0,       0.00001,        1.0},
	{ 100.0,       0.001,          -1.0},
	{1000.0,       0.001,          -1.0}
};

static VoltageResolutionXlate voltageResList[VOLTAGERESLIST_SIZE] =
{
	{   0.1,       0.0000001,      1.0},
	{   1.0,       0.000001,       1.0},
	{  10.0,       0.00001,        1.0},
	{ 100.0,       0.001,          -1.0},
	{1000.0,       0.001,          -1.0}
};

static VoltageResolutionXlate voltageTransientResList[VOLTAGERESLIST_SIZE] =
{
	{   0.1,       0.0000001,      1.0},
	{   1.0,       0.000001,       1.0},
	{  10.0,       0.00001,        1.0},
	{ 100.0,       0.001,          -1.0},
	{1000.0,       0.001,          -1.0}
};

void configVoltmeter(double dmmRange, VoltageMeasTest measTest)
{
	if (!EVt_CONNECTED_TO_TESTER)
		return;

	double dvmHwRange;
	double dvmHwResolution;
	ComputeDmmVRange(dmmRange, &dvmHwRange, &dvmHwResolution, measTest);
	g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, GetMeterRangeV(
			dvmHwRange), DcvMeter::DCVM_FAST_RATE, dvmHwResolution);

	VoltageResolutionXlate *resList;
	if (measTest == VOLTAGE_OFFSET_MEASURE)
		resList = voltageOffsetResList;
	else if (measTest == VOLTAGE_MEASURE)
		resList = voltageResList;
	else
		resList = voltageTransientResList;

	int rangeIndex = 0;

	double rangeSelection = fabs(dmmRange);
	if (rangeSelection <= 0.105) // ### 0V to 105mV
		rangeIndex = RANGE_100_MILLI_V;
	else if (rangeSelection <= 1.05) // ### 105mV to 1.05V
		rangeIndex = RANGE_1_V;
	else if (rangeSelection <= 10.5)
		rangeIndex = RANGE_10_V;
	else
		rangeIndex = RANGE_100_V;

	double nplc = resList[rangeIndex].nplc;
	if (nplc > 0)
		g_dcv_meter->setNPLC(nplc);
	tester->WaitmSec(10);
}

double DmmMeasVoltage(double simulatedValue)
{
	// 34401A voltages ranges
	// 100mV, 1V, 10V, 100V and 1000V (+20% built-in overrange)

	if (!EVt_CONNECTED_TO_TESTER)
		return simulatedValue;

	double voltage;
	g_dcv_meter->make_meter_measurement(voltage);
	return voltage;

} // end DmmMeasVoltage()

void ComputeDmmVRange(double QfviRange, double *dvmRange, double *dvmResolution, VoltageMeasTest measTest)
{
	// 34401A voltages ranges
	// 100mV, 1V, 10V, 100V and 1000V (+20% built-in overrange)

	// Use 5% out of the meter's built-in 20% overrange capability

	VoltageResolutionXlate *resList;
	if (measTest == VOLTAGE_OFFSET_MEASURE)
		resList = voltageOffsetResList;
	else if (measTest == VOLTAGE_MEASURE)
		resList = voltageResList;
	else
		resList = voltageTransientResList;

	int rangeIndex = 0;

	double rangeSelection = fabs(QfviRange);
	if (rangeSelection <= 0.105)     // ### 0V to 105mV
		rangeIndex = RANGE_100_MILLI_V;
	else if (rangeSelection <= 1.05) // ### 105mV to 1.05V
		rangeIndex = RANGE_1_V;
	else if (rangeSelection <= 10.5)
		rangeIndex = RANGE_10_V;
	else
		rangeIndex = RANGE_100_V;

	*dvmRange = resList[rangeIndex].range; // 100V Range
	*dvmResolution = resList[rangeIndex].resolution; //  1mV Resolution (6.5 digits)

} // end ComputeDmmVRange()

struct CurrentResolutionXlate
{
	double range;
	double hiResolution;
	double loResolution;
	double nplc;
};

enum
{
	RANGE_100_NANO_I,
	RANGE_1_MICRO_I,
	RANGE_10_MICRO_I,
	RANGE_100_MICRO_I,
	RANGE_1_MILLI_I,
	RANGE_10_MILLI_I,
	RANGE_100_MILLI_I,
	RANGE_1_I,
	RANGE_3_I,
	CURRENTRESLIST_SIZE
};

static CurrentResolutionXlate currentOffsetResList[CURRENTRESLIST_SIZE] =
{
	{0.0000001, 0.000000000001, 0.0000000001, -1.0},
	{0.000001,  0.000000000001, 0.0000000001, -1.0},
	{0.00001,   0.000000000001, 0.0000000001, -1.0},
	{0.0001,    0.00000000001,  0.000000001,  -1.0},
	{0.001,     0.0000000001,   0.00000001,   -1.0},
	{0.01,      0.0000001,      0.000001,     -1.0},
	{0.1,       0.0000001,      0.00001,      -1.0},
	{1.0,       0.000001,       0.0001,       -1.0},
	{3.0,       0.0001,         0.0001,       -1.0}
};

static CurrentResolutionXlate currentResList[CURRENTRESLIST_SIZE] =
{
	{0.0000001, 0.000000000001, 0.0000000001, -1.0},
	{0.000001,  0.000000000001, 0.0000000001, -1.0},
	{0.00001,   0.000000000001, 0.0000000001, -1.0},
	{0.0001,    0.00000000001,  0.000000001,  -1.0},
	{0.001,     0.0000000001,   0.00000001,   -1.0},
	{0.01,      0.0000001,      0.00001,      -1.0},
	{0.1,       0.0000001,      0.00001,      -1.0},
	{1.0,       0.000001,       0.0001,       -1.0},
	{3.0,       0.0001,         0.0001,       -1.0}
};

static CurrentResolutionXlate currentTransientResList[CURRENTRESLIST_SIZE] =
{
	{0.0000001, 0.000000000001, 0.0000000001, -1.0},
	{0.000001,  0.000000000001, 0.0000000001, -1.0},
	{0.00001,   0.000000000001, 0.0000000001, -1.0},
	{0.0001,    0.00000000001,  0.000000001,  -1.0},
	{0.001,     0.0000000001,   0.00000001,   -1.0},
	{0.01,      0.0000001,      0.00001,      -1.0},
	{0.1,       0.0000001,      0.00001,      -1.0},
	{1.0,       0.000001,       0.0001,       -1.0},
	{3.0,       0.0001,         0.0001,       -1.0}
};

void ComputeDmmIRange(double QfviRange, HiLoResolution hiLo, double *dvmRange,
		double *dvmResolution, CurrentMeasTest measTest)
{
	UTL::PinM PinDmm = PinML("ALL_DMM3458A")[0];
	bool isDmm3458A = PinDmm.Valid();

	CurrentResolutionXlate *resList;
	if (measTest == CURRENT_OFFSET_MEASURE)
		resList = currentOffsetResList;
	else if (measTest == CURRENT_MEASURE)
		resList = currentResList;
	else
		resList = currentTransientResList;

	int rangeIndex = 0;

	if (isDmm3458A)
	{
		if (QfviRange <= 100.5e-9) // ### 0 A to 105.5 nA ###
			rangeIndex = RANGE_100_NANO_I;
		else if (QfviRange <= 1.05e-6) // ### 0 A to 1.05 uA ###
			rangeIndex = RANGE_1_MICRO_I;
		else if (QfviRange <= 10.5e-6) // ### 0 A to 10.5 uA ###
			rangeIndex = RANGE_10_MICRO_I;
		else if (QfviRange <= 105e-6) // ### 0 A to 105 uA ###
			rangeIndex = RANGE_100_MICRO_I;
		else if (QfviRange <= 1.05e-3) // ### 0 A to 1.05 mA ###
			rangeIndex = RANGE_1_MILLI_I;
		else if (QfviRange <= 10.5e-3) // ### 0 A to 10.5 mA ###
			rangeIndex = RANGE_10_MILLI_I;
		else if (QfviRange <= 105e-3) // ### 10.5 mA to 105 mA ###
			rangeIndex = RANGE_100_MILLI_I;
		else // Dmm HP34401A
			rangeIndex = RANGE_1_I;
	}
	else // Dmm HP34401A
{
	if (QfviRange <= 10.5e-3)     // ### 0 A to 10.5 mA ###
			rangeIndex = RANGE_10_MILLI_I;
		else if (QfviRange <= 105e-3) // ### 10.5 mA to 105 mA ###
			rangeIndex = RANGE_100_MILLI_I;
	else if (QfviRange <= 1.05)   // ### 105 mA to 1.05 A ###
			rangeIndex = RANGE_1_I;
	else                               // ### over 1.05 A ###
			rangeIndex = RANGE_3_I;	// Not used; max on calbus is 1A
	}
	*dvmRange = resList[rangeIndex].range; // 100nA Range
	if (hiLo == HiResolution) {
		*dvmResolution = resList[rangeIndex].hiResolution; // 0.1pA Resolution (6.5 digits)
	} else {
		*dvmResolution = resList[rangeIndex].loResolution; //  0.01nA Resolution (4.5 digits)
	}
} // end ComputeDmmIRange()

void configAmmeter(double dmmIRange, QFVI_CALVER_SSBA_SHUNT_TYPE shunt, CurrentMeasTest measTest)
{
  // 34401A voltage ranges: 100mV, 1V, 10V, 100V and 1000V
  // 34401A current ranges: 10mA, 100mA, 1A and 3A

  double shuntRes;
  double current = 0.0;
 
  if (!EVt_CONNECTED_TO_TESTER)
		return;

  double dvmRange;
  double dvmResolution;

	double rangeSelection = fabs(dmmIRange);

	UTL::PinM PinDmm = PinML("ALL_DMM3458A")[0];
	bool isDmm3458A = PinDmm.Valid();
	int rangeIndex = 0;
	CurrentResolutionXlate *resList;

	switch (shunt) {
	case QFVI_CALVER_SSBA_SHUNT_NONE:

		ComputeDmmIRange(rangeSelection, LoResolution, &dvmRange,
				&dvmResolution, measTest);
		g_dcv_meter->set_meter_config(DcvMeter::DCVM_CURRENT_DC,
				GetMeterRangeI(dvmRange), DcvMeter::DCVM_SLOW_RATE,
				dvmResolution);

		if (measTest == CURRENT_OFFSET_MEASURE)
			resList = currentOffsetResList;
		else if (measTest == CURRENT_MEASURE)
			resList = currentResList;
		else
			resList = currentTransientResList;

		if (isDmm3458A)
		{
			if (rangeSelection <= 100.5e-9) // ### 0 A to 105.5 nA ###
				rangeIndex = RANGE_100_NANO_I;
			else if (rangeSelection <= 1.05e-6) // ### 0 A to 1.05 uA ###
				rangeIndex = RANGE_1_MICRO_I;
			else if (rangeSelection <= 10.5e-6) // ### 0 A to 10.5 uA ###
				rangeIndex = RANGE_10_MICRO_I;
			else if (rangeSelection <= 105e-6) // ### 0 A to 105 uA ###
				rangeIndex = RANGE_100_MICRO_I;
			else if (rangeSelection <= 1.05e-3) // ### 0 A to 1.05 mA ###
				rangeIndex = RANGE_1_MILLI_I;
			else if (rangeSelection <= 10.5e-3) // ### 0 A to 10.5 mA ###
				rangeIndex = RANGE_10_MILLI_I;
			else if (rangeSelection <= 105e-3) // ### 10.5 mA to 105 mA ###
				rangeIndex = RANGE_100_MILLI_I;
			else // Dmm HP34401A
				rangeIndex = RANGE_1_I;

			double nplc = resList[rangeIndex].nplc;
			if (nplc > 0)
				g_dcv_meter->setNPLC(nplc);
		}
//		else // Dmm HP34401A
//		{
//			if (rangeSelection <= 10.5e-3) // ### 0 A to 10.5 mA ###
//				rangeIndex = RANGE_10_MILLI_I;
//			else if (rangeSelection <= 105e-3) // ### 10.5 mA to 105 mA ###
//				rangeIndex = RANGE_100_MILLI_I;
//			else if (QfviRange <= 1.05) // ### 105 mA to 1.05 A ###
//				rangeIndex = RANGE_1_I;
//			else // ### over 1.05 A ###
//				rangeIndex = RANGE_3_I;	// Not used; max on calbus is 1A
//		}

		tester->WaitmSec(10);
		g_dcv_meter->make_meter_measurement(current);
		return;

	case QFVI_CALVER_SSBA_SHUNT_20K:

		// got better measurement results using 20K instead of
		// using the measured resistance with associated error,
		// DT - 08/23/07
		// 19960.08 = 1/(1/20K + 1/10M), where 10M is 34401A input impedance

		// 50uA range: 5uA,  10uA, 20uA, (cal 40uA), 50uA

		shuntRes = 19960.08;
		break;

	case QFVI_CALVER_SSBA_SHUNT_200K:

		// 196078.4 = 1/(1/200K + 1/10M), where 10M is 34401A input impedance

		// 5uA range: (offset 0A), 500nA, 1uA, 2uA, (cal 4uA), 5uA

		shuntRes = 196078.4;
		break;

	default:
		return;
	}

	// Computing current by measuring voltage across a shunt resistor.

	// Voltage drops across 20k/200k resistor:
	// 50uA expected:   0V,  100mV, 200mV, 400mV, (cal 800mV),  1V
	// 5uA  expected:   0V,  100mV, 200mV, 400mV, (cal 800mV),  1V
	// DVM  expected: 100mV, 100mV,   1V,    1V,  (cal   1V ),  1V
	// DVM  maximums: 120mV, 120mV,  1.2V,  1.2V, (cal  1.2V), 1.2V

	double dvmVrange = shuntRes * rangeSelection;
	configVoltmeter(dvmVrange, VOLTAGE_MEASURE);
}

double DmmMeasCurrent(double simulatedCurrent, QFVI_CALVER_SSBA_SHUNT_TYPE shunt)
{
	// 34401A voltage ranges: 100mV, 1V, 10V, 100V and 1000V
	// 34401A current ranges: 10mA, 100mA, 1A and 3A

	double shuntRes;
	double current = 0.0;

	if (!EVt_CONNECTED_TO_TESTER)
		return simulatedCurrent;

	switch (shunt) {
	case QFVI_CALVER_SSBA_SHUNT_NONE:
		g_dcv_meter->make_meter_measurement(current);
		return current;

	case QFVI_CALVER_SSBA_SHUNT_20K:

		// got better measurement results using 20K instead of
		// using the measured resistance with associated error,
		// DT - 08/23/07
		// 19960.08 = 1/(1/20K + 1/10M), where 10M is 34401A input impedance

		// 50uA range: 5uA,  10uA, 20uA, (cal 40uA), 50uA

		shuntRes = 19960.08;
		break;

	case QFVI_CALVER_SSBA_SHUNT_200K:

		// 196078.4 = 1/(1/200K + 1/10M), where 10M is 34401A input impedance

		// 5uA range: (offset 0A), 500nA, 1uA, 2uA, (cal 4uA), 5uA

		shuntRes = 196078.4;
		break;

	default:
		return 1.0e99;
	}

	// Computing current by measuring voltage across a shunt resistor.

	// Voltage drops across 20k/200k resistor:
	// 50uA expected:   0V,  100mV, 200mV, 400mV, (cal 800mV),  1V
	// 5uA  expected:   0V,  100mV, 200mV, 400mV, (cal 800mV),  1V
	// DVM  expected: 100mV, 100mV,   1V,    1V,  (cal   1V ),  1V
	// DVM  maximums: 120mV, 120mV,  1.2V,  1.2V, (cal  1.2V), 1.2V

	double simulatedVoltage = shuntRes * simulatedCurrent;
	double voltage = DmmMeasVoltage(simulatedVoltage);
	current = voltage / shuntRes;

	// Max computed currents by measurement point:
	// 5uA  range:
	//  (offset 0A), 500nA, 1uA,  2uA,  (cal 4uA),  5uA
	//    600nA,     600nA, 6uA,  6uA,  (cal 6uA),  6uA

	// 50uA range:
	//  (offset 0A), 5uA,  10uA, 20uA, (cal 40uA), 50uA
	//      6uA,     6uA,  60uA, 60uA, (cal 60uA), 60uA

	return (current);

} // end DmmMeasCurrent()

//------------------------------------------------------------------------------
// Method:			GetUserSelections
// Description:		Initializing global options
// Preconditions:	OpVars to Property Variables
//                       - UseTestTool ( True=override the defaults with TestTool values)
// Return: 			true if it is Ok to save the calfile
//------------------------------------------------------------------------------

bool GetUserSelections(UINT slot)
{
	bool calfileOK = true;

  const int g_ChannelRangeMin = 1;
  const int g_ChannelRangeMax = (g_sysPhx) ? 8 : 4;
  
	// Initialize to default values

	g_Enable_AllTests               = GetOpVarBool("EnableAllTests", true);
	g_firstChannelTested = g_ChannelRangeMin;
	g_lastChannelTested = g_ChannelRangeMax;
	g_DatalogSamplesLimit           = 10.0;

#ifndef WIN32
	g_GnuplotSamplesTestID          = 0;
#endif

	g_UserSelected_Range            = -1; // == all ranges

	g_factoryMode                   = GetOpVarBool("FactoryTestMode", false);

	if (UseTestTool) {
		g_Enable_AllTests    = UserSelected_Enable_AllTests;
		g_UserSelected_Range = UserSelected_Range;

		if ((slot != 0) && (StiIDriver::GetBoardType(slot) != TH_SLOT_QFVI)) {
			tester->DLogTestMessage(
					1,
					"Error: Invalid UserSelected_SlotNum(%d) - instrument is not a QFVI",
				slot);
			return false;
		}

		if ((UserSelected_FirstChannelTested < g_ChannelRangeMin)
				|| (UserSelected_FirstChannelTested > g_ChannelRangeMax)) {
			tester->DLogTestMessage(1,
					"Invalid UserSelected_FirstChannelTested(%d) - ignored",
				UserSelected_FirstChannelTested);
		} else {
			g_firstChannelTested = UserSelected_FirstChannelTested;
		}

		if ((UserSelected_LastChannelTested < g_firstChannelTested)
				|| (UserSelected_LastChannelTested > g_ChannelRangeMax)) {
			tester->DLogTestMessage(1,
					"Invalid UserSelected_LastChannelTested(%d) - ignored",
				UserSelected_LastChannelTested);
		} else {
			g_lastChannelTested = UserSelected_LastChannelTested;
		}

#ifndef WIN32
		g_GnuplotSamplesTestID = GnuPlotTestID;
#endif

		if (g_UseDVMforImeasOffset)
			tester->DLogTestMessage(1,
					"Note: Will force 0.0A into DVM to compute Current Measure Offset");
		else
			tester->DLogTestMessage(1,
					"Note: Will use open relay for Current Measure Offset");

	} // end if( UseTestTool )

	if ((UserSelected_UseDVMforCurrentOffset > 0)
			&& (UserSelected_UseDVMforCurrentOffset != TR_NO_FLOAT)) {
		g_UseDVMforImeasOffset = UserSelected_UseDVMforCurrentOffset;
	}

	g_Enable_CurrentForceAndMeasureOffset = g_Enable_AllTests
			|| UserSelected_Enable_CurrentForceAndMeasureOffset;
	g_Enable_CurrentForceAndMeasure = g_Enable_AllTests
			|| UserSelected_Enable_CurrentForceAndMeasure;
	g_Enable_VoltageForceAndMeasureOffset = g_Enable_AllTests
			|| UserSelected_Enable_VoltageForceAndMeasureOffset;
	g_Enable_VoltageForceAndMeasure = g_Enable_AllTests
			|| UserSelected_Enable_VoltageForceAndMeasure;
	g_Enable_Current2P5_ForceAndMeasure = g_Enable_AllTests
			|| UserSelected_Enable_Current2P5_ForceAndMeasure;
	g_Enable_PulsedHighCurrent = g_Enable_AllTests
			|| UserSelected_Enable_PulsedHighCurrent;
	g_Enable_RailVoltage = g_Enable_AllTests || UserSelected_Enable_RailVoltage;
	g_Enable_TransientDetectVoltage = g_sysPhx && (g_Enable_AllTests
			|| UserSelected_Enable_TransientDetectVoltage);
	g_Enable_TransientDetectCurrent = g_sysPhx && (g_Enable_AllTests
			|| UserSelected_Enable_TransientDetectCurrent);
	g_Enable_TransientDetectOverShoot = g_sysPhx && UseTestTool && (g_Enable_AllTests 
			|| UserSelected_Enable_TransientDetectOverShoot);
//	g_Enable_TransientDetectAC = g_sysPhx && UseTestTool && (g_Enable_AllTests
//			|| UserSelected_Enable_TransientDetectAC);
//	g_Enable_TransientDetectVoltageOverrange = g_sysPhx && UseTestTool && (g_Enable_AllTests
//			|| UserSelected_Enable_TransientDetectVoltageOverrange);
//	g_Enable_TransientDetectCurrentOverrange = g_sysPhx && UseTestTool && (g_Enable_AllTests
//			|| UserSelected_Enable_TransientDetectCurrentOverrange);

	g_DatalogVariance               = DatalogVariance;
	g_DatalogVarianceLimit          = DatalogVarianceLimit;
	g_DatalogDmmCurrentSamples      = DatalogDmmCurrentSamples;
	g_DatalogDmmVoltageSamples      = DatalogDmmVoltageSamples;
	g_DatalogQfviCurrentSamples     = DatalogQfviCurrentSamples;
	g_DatalogQfviVoltageSamples     = DatalogQfviVoltageSamples;
	g_DatalogSamplesLimit           = DatalogSamplesLimit;
    g_CharacterizeIMeas             = EnableIMeasCharacterization && g_doingVerify;
    g_CharacterizeVMeas             = EnableVMeasCharacterization && g_doingVerify;

	if (g_factoryMode)
		tester->DLogTestMessage(1, "WARNING: Factory mode is enabled.");

	if ((g_firstChannelTested != g_ChannelRangeMin) || (g_lastChannelTested != g_ChannelRangeMax)) {
		calfileOK = false;
		if (g_firstChannelTested == g_lastChannelTested)
			tester->DLogTestMessage(1,
					"WARNING: Only channel %d will be tested",
				g_firstChannelTested);
		else
			tester->DLogTestMessage(1,
					"WARNING: Only channels %d to %d will be tested",
				g_firstChannelTested, g_lastChannelTested);
	}

	if (!g_Enable_VoltageForceAndMeasureOffset) {
		calfileOK = false;
		tester->DLogTestMessage(1,
				"Warning: VoltageForceAndMeasureOffset is disabled");
	}
	if (!g_Enable_VoltageForceAndMeasure) {
		calfileOK = false;
		tester->DLogTestMessage(1,
				"Warning: VoltageForceAndMeasure is disabled");
	}

	if (!g_Enable_CurrentForceAndMeasureOffset) {
		calfileOK = false;
		tester->DLogTestMessage(1,
				"Warning: CurrentForceAndMeasureOffset is disabled");
	}
	if (!g_Enable_CurrentForceAndMeasure) {
		calfileOK = false;
		tester->DLogTestMessage(1,
				"Warning: CurrentForceAndMeasure is disabled");
	}

	if (g_doingVerify && !g_Enable_Current2P5_ForceAndMeasure) {
		tester->DLogTestMessage(1, "Warning: Current2P5_ForceAndMeasure is disabled");
	}

	if (g_doingVerify && !g_Enable_PulsedHighCurrent) {
		tester->DLogTestMessage(1, "Warning: PulsedHighCurrent is disabled");
	}

	if (!g_Enable_RailVoltage) {
		calfileOK = false;
		tester->DLogTestMessage(1, "Warning: RailVoltage is disabled");
	}

	if (g_UserSelected_Range != -1) {
		calfileOK = false;
		bool validRange = (g_UserSelected_Range >= 0) && (g_UserSelected_Range
				<= QFVI_RANGE_5UA);
		tester->DLogTestMessage(1, "Warning: UserSelected_Range = %d (%s)",
				g_UserSelected_Range,
				validRange ? rangeNames[g_UserSelected_Range] : "invalid");
		if (validRange) {
			tester->DLogTestMessage(1,
					"... Only the %s (range %d) will be tested",
					rangeNames[g_UserSelected_Range], g_UserSelected_Range);
		} else {
			tester->DLogTestMessage(1, "  Valid ranges are:");
			for (int rng = 0; rng <= QFVI_RANGE_5UA; rng++) {
				tester->DLogTestMessage(1, "    Range %2d = %s", rng,
						rangeNames[rng]);
			}
			tester->DLogTestMessage(1,
					"... No ranges will be tested (rails only)");
		}
	}
	if (g_CharacterizeIMeas) {
		tester->DLogTestMessage(1,
				"  Warning: Current Measure Characterization is enabled");
		tester->DLogTestMessage(1,
				"  (and Current Force verify is disabled for speed)");
	}

	if (g_CharacterizeVMeas) {
		tester->DLogTestMessage(1,
				"  Warning: Voltage Measure Characterization is enabled");
		tester->DLogTestMessage(1,
				"  (and Voltage Force verify is disabled for speed)");
	}

	return calfileOK;
} // GetUserSelections() */


//------------------------------------------------------------------------------
// Method: 			GetOpVarBool
// Description:		Returns the opVarName value as bool
// Preconditions:	
// Inputs:			Operator Variable Name
// Return:			true = TRUE bool value
// 					false =  FALSE bool value(default)
// Notes: 
//------------------------------------------------------------------------------

bool GetOpVarBool(const char* opVarName, bool defaultVal)
{
	bool opVarBool = defaultVal;

	bool VSteps = DiagSupportLib::GetFactoryMode();

	if (VSteps)
		return VSteps;

	if (tester->GParmExists(opVarName)) {
			opVarBool = tester->GetGParmBool(opVarName);
	}

	return (opVarBool);
} // GetOpVarBool()


//------------------------------------------------------------------------------
// Method: 			HasUserRequestedReset
// Description:		Determines if the user has pressed reset button
// Preconditions:
// Inputs:
// Return:			true= reset has been pressed
// 					false= reset has not been pressed
// Notes:
//------------------------------------------------------------------------------

bool HasUserRequestedReset()
{
	return (RESET_PUSHED);

} // HasUserRequestedReset() */

//------------------------------------------------------------------------------

void setLogger::TestID(int testIdRange, int calpointIdx,
		TESTNUM_SELECT testNumSelect, SAMPLE_SELECT sampleType) 
{
	m_calpointIdx   = calpointIdx;
	m_testIdRange   = testIdRange;
	m_testNumSelect = testNumSelect;

  // 1000 test ID increments are reserved for DiagCriteria's
  // optional slot/channel offset (for Jabil). Actually
  // only 768 are needed (5+1) channels * 128 slots
  //                                             min added   max added
	m_testID = (1000 * calpointIdx // 0..9  =    1000 ..     9000
		+   10000 * testNumSelect     // 0..8  =   10000 ..    80000
		+  100000 * m_testIdRange     // 0..12 =  100000 ..  1200000
		+ 2000000 * (int) sampleType);// 0..2  = 2000000 .. 40000000

} // end SetLogger.TestID()

