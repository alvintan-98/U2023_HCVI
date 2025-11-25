/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */


#include "math.h"
#include "sys/time.h"

#include "../IDriversRes.h"
#include "../Sequencer.h"
#include "HvviIDriver.h"
#include "../Sba/Dtt.h"
#include "../Sba/SbaIDriver.h"
#include "manager/TesterBusIf.h" //~~~

#include "TraceMessage.h"
#include "PhxXAdapterUtils.h"

static bool is_PHX_Tester = false; // is tester type Phoenix ?
static bool is_sim = false; // is simulation //~~~
static void ResetTransientDetect(UINT slot); // reset all Transient Detect registers and programming DACs
STISTATUS DisableTransientDetectLimits(UINT slot, UINT pin);
STISTATUS EnableTransientDetectLimits (UINT slot, UINT pin);

//	per channel ADC support
//
//		define some values for the PAR_CSR registers (PAR_MEAS_ACQ_CTRL_x)
//
const	short	parMeasClr		= 	0x8000;		//	clear the FIFO

const	short	capStateMask	=	0x7000;		//	CAPT State Mask
const	short	rdCaptIdle		=	0x0000;		//	In CAPT Idle
const	short	rdCaptMode1		=	0x1000;		//	In CAPT Mode 1
const	short	rdCaptMode2		=	0x2000;		//	In CAPT Mode 2
const	short	rdCaptMode3		=	0x3000;		//	In CAPT Mode 3
const	short	rdCapture		=	0x6000;		//	In CAPTURE
const	short	rdCaptDone		=	0x7000;		//	In DONE and FIFO not empty

const	short	wrCaptMode1		=	0x1000;		//	Generate trigger for Mode 1
const	short	wrCaptMode2		=	0x2000;		//	Generate trigger for Mode 2
const	short	wrCaptMode3		=	0x3000;		//	Generate trigger for Mode 3
const	short	wrCaptStart		=	0x6000;		//	Start the measurement
const	short	wrCaptTerm		=	0x7000;		//	Terminate the measurement (leave FIFO alone)

const	short	weCaptMode		=	0x0800;		//	write enable for CAPT_MODE

const	short	captModeMask	=	0x0600;		//	CAPT Mode Mask
const	short	captMode0		=	0x0000; 	//	CAPT Mode 0 : Normal mode capture
const	short	captMode1		=	0x0200;		//	CAPT Mode 1 : CPU Trigger Start
const	short	captMode2		=	0x0400;		//	CAPT Mode 2 : Sync Trigger Start
const	short	captMode3		=	0x0600;		//	CAPT Mode 3 : Sync Trigger Sync

const	short	weMRange		=	0x0100;		//	write enable for MRANGE

const	short	mRangeMask		=	0x00F0;		//	MRange Mask
const	short	measCurr		=	0x0000;		//	0xxx	Measure current
const	short	meas10V			=	0x0080;		//	1000	Measure 10V range
const	short	meas5V			=	0x0090;		//	1001	Measure 5V range
const	short	meas2P5V		=	0x00A0;		//	1010	Measure 2.5V range
const	short	meas100V		=	0x00C0;		//	1100	Measure 100V range
const	short	meas50V			=	0x00D0;		//	1101	Measure 50V range
const	short	meas25V			=	0x00E0;		//	1110	Measure 25V range

const	short	weSyncSel		=	0x0008;		//	write enable for MRANGE
const	short	mSyncMask		=	0x0007;		//	Sync Sel Mask
const	short	SyncSel[]		= { 0x0000,		//	Sync sel line 1
                   					0x0001,		//	Sync sel line 2
                        			0x0002,		//	Sync sel line 3
                        			0x0003,		//	Sync sel line 4
                        			0x0004,		//	Sync sel line 5
                        			0x0005,		//	Sync sel line 6
                        			0x0006,		//	Sync sel line 7
                        			0x0007 };	//	Sync sel line 8

//		define some values for the PAR_MEAS_FIFO_MTAG registers (PAR_MEAS_FIFO_MTAG_x)
//
const	short	firstPoint		=	0x0080;		//	First point of capture
const	short	syncTrigger		=	0x0040;		//	Point result of a sync trigger (step or start)
const	short	lastPoint		=	0x0020;		//	Last point of capture
const	short	rptSample		=	0x0010;		//	Repeated sample (CPU or Sync Trigger rate too fast)

const	short	mRangeRsltMask	=	0x000F;		//	Mask of MRANGE results
const	short	result5uA		=	0x0000;		//	Current : 5 uA 
const	short	result50uA		=	0x0001;		//	Current : 50 uA 
const	short	result500uA		=	0x0002;		//	Current : 500 uA 
const	short	result5mA		=	0x0003;		//	Current : 5 mA 
const	short	result50mA		=	0x0004;		//	Current : 50 mA 
const	short	result500mA		=	0x0005;		//	Current : 500 mA 

const	short	result10V		=	0x0008;		//	Voltage : 10.0V
const	short	result5V		=	0x0009;		//	Voltage :  5.0V
const	short	result2P5V		=	0x000A;		//	Voltage :  2.5V

const	short	result100V		=	0x000C;		//	Voltage : 100.0V
const	short	result50V		=	0x000D;		//	Voltage :  50.0V
const	short	result25V		=	0x000E;		//	Voltage :  25.0V

// Parallel Measurement ranges ADC full scale values (for HVVIx)
//===============================================================
#define HVVI_MRANGE_5UA		5.1e-6		// Current: 5 uA
#define HVVI_MRANGE_50UA	51.0e-6		// Current: 50 uA
#define HVVI_MRANGE_500UA	510.0e-6	// Current: 500 uA
#define HVVI_MRANGE_5MA		5.1e-3		// Current: 5 mA
#define HVVI_MRANGE_50MA	51.0e-3		// Current: 50 mA
#define HVVI_MRANGE_500MA	510.0e-3	// Current: 500 mA

#define HVVI_MRANGE_2P5V	2.55		// Voltage: 2.5 V
#define HVVI_MRANGE_5V		5.10		// Voltage: 5 V
#define HVVI_MRANGE_10V		10.20		// Voltage: 10 V
#define HVVI_MRANGE_25V		25.50		// Voltage: 25 V
#define HVVI_MRANGE_50V		51.0		// Voltage: 50 V
#define HVVI_MRANGE_100V	102.0		// Voltage: 100 V

// Clamps Offsets
//================
// Note: The clamp offset (voltage or current) is equal to the clamp accuracy. This offset is added to the clamp value
//       for reason that the actual clamp value was not less than the specified clamp value.
//       In the result, the actual clamp value is in the range:
//						(clamp value) .. (clamp value) + 2 * (clamp accuracy)
//       instead of:
//						(clamp value) - (clamp accuracy) .. (clamp value) + (clamp accuracy).
//---------------------------------------------------------------------------------------------
#define HVVI_VCLAMP_OFFSET_VALUE		0.016	// (voltage clamp offset in percents of value) / 100
#define HVVI_VCLAMP_OFFSET_RANGE		0.007	// (voltage clamp offset in percents of range) / 100
#define HVVI_ICLAMP_OFFSET_VALUE		0.08	// (current clamp offset in percents of value) / 100
#define HVVI_ICLAMP_OFFSET_RANGE		0.015	// (current clamp offset in percents of range) / 100
#define	HVVI_ICLAMP_MAX_VALUE_RANGE		1.06	// (current clamp max value in percents of range) / 100
#define	HVVI_ICLAMP_MAX_VALUE_RANGE500 	1.04	// (current clamp max value in percents of range for 500 ma range) / 100

// Ranges Full Scale List for all DAC and ADC
//============================================
static const double RangesFullScaleList [2][HVVI_FULL_SCALE_MAX][HVVI_RANGE_MAX] =
{//	100V	X50P   X50N   X5P    X5N	50V		25V		10V		5V		2.5V	500MA	50MA	 5MA	  500UA	  50UA     5UA        < Range
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ HVVI (Xseries)
  {{100.0,	100.0, 100.0, 100.0, 100.0, 50.0,	25.0,	10.0,	5.0,	2.5,	500e-3,	50e-3,	 5e-3,	  500e-6, 50e-6,   5e-6},	 // Force
   {100.0,	100.0, 100.0, 100.0, 100.0, 50.0,	25.0,	10.0,	5.0,	2.5,	500e-3,	50e-3,   5e-3,    500e-6, 50e-6,   5e-6},    // Clamp
   {100.0,	100.0, 100.0, 100.0, 100.0, 50.0,	25.0,	10.0,	5.0,	2.5,	500e-3,	50e-3,	 5e-3,	  500e-6, 50e-6,   5e-6},	 // Main measure
   {0,		0,     0,     0,     0,		0,		0,		0,		0,		0,		0,		0,		 0,		  0,	  0,	   0}},		 // Parallel measure
//~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ HVVIx (DMDx)
  {{102.0,	102.0, 102.0, 102.0, 102.0, 51.0,	25.5,	10.2,	5.1,	2.55,	568e-3,	56.8e-3, 5.68e-3, 568e-6, 56.8e-6, 5.68e-6}, // Force
   {102.375,102.4, 102.4, 102.4, 102.4, 51.2,	25.6,	10.24,	5.12,	2.56,	549e-3,	54.9e-3, 5.49e-3, 549e-6, 54.9e-6, 5.49e-6}, // Clamp
   {106.8,	106.8, 106.8, 106.8, 106.8, 53.4,	26.7,	10.7,	5.3,	2.67,	510e-3,	51e-3,	 5.1e-3,  510e-6, 51e-6,   5.1e-6},  // Main measure
   {HVVI_MRANGE_100V, HVVI_MRANGE_100V, HVVI_MRANGE_100V, HVVI_MRANGE_100V, HVVI_MRANGE_100V,										 // Parallel measure
    HVVI_MRANGE_50V, HVVI_MRANGE_25V, HVVI_MRANGE_10V, HVVI_MRANGE_5V, HVVI_MRANGE_2P5V,
    HVVI_MRANGE_500MA, HVVI_MRANGE_50MA, HVVI_MRANGE_5MA, HVVI_MRANGE_500UA, HVVI_MRANGE_50UA, HVVI_MRANGE_5UA}}
};

// Ranges Maximum values
//============================================
static const double RangesMax [HVVI_RANGE_MAX] =
	{100.0,	100.0, 100.0, 100.0, 100.0, 50.0,	25.0,	10.0,	5.0,	2.5,	500e-3,	50e-3,	 5e-3,	  500e-6, 50e-6,   5e-6};

//-----------------------------------------------------------------------------
// Hvvi primitive level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

static  const STEPREG bit4Mask = 0x01 << 4;
static void ClearBit4SyncBusControl(UINT slot)
{
    STEPREG syncBusControl = 0x00;
    ReadRegister( slot, HVVI_SYNCBUS_CONTROL, &syncBusControl );
    WriteRegister( slot, HVVI_SYNCBUS_CONTROL, syncBusControl & ~bit4Mask );
}

static void TraceDriver (const char * messageText)
{
#ifdef WIN32
    TraceIDriver(messageText, TH_SLOT_HVVI);
#else
	StiTraceForEnvision ( messageText, STITRACE_DRIVER_GENERAL, STITRACE_STATUS_ERROR );
#endif
}

StiHvviBoard* HvviGetTestHeadBoard (UINT slot)
{
    return (StiHvviBoard*) GetTestHeadBoard (slot, TH_SLOT_HVVI);
}
	
static int ValidHvviSlot (int slot)
{
    if (! HvviGetTestHeadBoard (slot))
    {
        char message[512];
        sprintf (message, LoadIDriverString (IDS_DRIVER_TRACE21), slot, "Hvvi");
        TraceDriver (message);
        slot = INVALIDSLOT;
    }

    return slot;
}

static int ValidHvviPin (int slot, int pin)
{
    if (ValidHvviSlot(slot) == INVALIDSLOT)
        return INVALIDPIN;
    
    if (pin <= 0 || pin > HVVI_PINS)
    {
        char message[512];
        sprintf (message, LoadIDriverString (IDS_OVIDRIVER_TRACE5), pin);
        TraceDriver (message);
        return INVALIDPIN;
    }
    return pin - 1;
}

static void ShadowRange (UINT slot, UINT pin, HVVI_RANGES range, HVVI_CHANNEL_MODE mode)
{
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowRange (pin, range, mode);
}

static void ShadowVClamps (UINT slot, UINT pin, double vClampHi, double vClampLo, HVVI_RANGES vClampRange)
{
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowVClamps (pin, vClampHi, vClampLo, vClampRange);
}

static void ShadowIClamps (UINT slot, UINT pin, double iClampHi, double iClampLo, HVVI_RANGES iClampRange)
{
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowIClamps (pin, iClampHi, iClampLo, iClampRange);
}

static void ReShadowIClamps (UINT slot, UINT pin, HVVI_RANGES range)
{   // Used when setting current range changes the clamp range.
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    if (testHeadBoard)
        if (range != testHeadBoard->GetShadow().GetIClampRange(pin))
        {
//            double multiplier = HvviGetRangeValue(range) / HvviGetRangeValue(testHeadBoard->GetShadow().GetIClampRange(pin));
            const StiHvviShadow& shadow = testHeadBoard->GetShadow();
            double iClampHi = shadow.GetIClampHi(pin)/* * multiplier*/;
            double iClampLo = shadow.GetIClampLo(pin)/* * multiplier*/;
            testHeadBoard->ShadowIClamps (pin, iClampHi, iClampLo, range);
        }
}

static void ReShadowIRange (UINT slot, UINT pin, HVVI_RANGES range)
{   // Used when setting clamp range changes the current range.
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    if (testHeadBoard)
        if (range != testHeadBoard->GetShadow().GetRange(pin) 
			&& testHeadBoard->GetShadow().GetMode(pin) == HVVI_MODE_CURRENT)
        {
            double multiplier = HvviGetRangeValue(range) / HvviGetRangeValue(testHeadBoard->GetShadow().GetRange(pin));
            const StiHvviShadow& shadow = testHeadBoard->GetShadow();
            double iForce = shadow.GetForce(pin) * multiplier;
            testHeadBoard->ShadowForce (pin, iForce);
            testHeadBoard->ShadowRange (pin, range, HVVI_MODE_CURRENT);
        }
}

static BOOL IsStateChanged (UINT slot, UINT pin, HVVI_CHANNEL_MODE mode, HVVI_RANGES fRange, double bandWidth, BOOL ampMeterCompensation)
{
    BOOL changed = TRUE;
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    if (testHeadBoard)
        changed = testHeadBoard->IsStateChanged (pin, mode, fRange, bandWidth, ampMeterCompensation);
    return changed;
}

static void ShadowForce (UINT slot, UINT pin, double force)
{
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowForce (pin, force);
}

static void ShadowBandWidth (UINT slot, UINT pin, double bandWidth)
{
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowBandWidth (pin, bandWidth);
}

static void ShadowMeasure (UINT slot, UINT pin, double measureValue, HVVI_RANGES range, HVVI_CHANNEL_MODE mode, int average)
{
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    if (testHeadBoard)
    {
        testHeadBoard->ShadowMeasureSetup(pin, average, INVALID_FLOAT, HVVI_INTERNAL, SYNCBUS_LINE_1);  // Turn off
        testHeadBoard->ShadowMeasure (pin, measureValue, range, mode, average);
    }
}

static void ShadowSetMeasure (UINT slot, UINT pin, HVVI_CHANNEL_MODE measureMode, HVVI_RANGES measureRange)
{
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowSetMeasure (pin, measureMode, measureRange);
}

static int GetPinNumber (UINT slot, UINT pin)
{
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    if (testHeadBoard)
        return testHeadBoard->GetShadow().GetPinNumber(pin);
    return 0;
}

static char* measureMode[HVVI_SYNC + 1] = 
{
    "None",
    "Trigger",
    "Sampled"
};

static void SyncBusConnection (UINT slot, UINT pin, HVVI_MEASURE_MODE mode, SYNCBUS_LINE line)
{
    int pinNumber = GetPinNumber (slot, pin);
    SyncBusConnectionState connection;
    connection.channel = pin + 1;
    connection.slot    = slot;
    connection.channelType = TH_SLOT_HVVI;
    connection.master = FALSE;
    connection.slave  = TRUE;
    connection.usageMode = mode;

    if (pinNumber > 0)
        snprintf (connection.pinName, PIN_NAME_LENGTH, "HVVI%d, %s", pinNumber, measureMode[mode]);
    else
        connection.pinName[0] = '\0';

    if (mode == HVVI_INTERNAL)
        SbaRemoveSyncBusConnection (slot, line, connection);
    else
        SbaAddSyncBusConnection    (slot, line, connection);
}

static void ShadowMeasureSetup (UINT slot, UINT pin, int numberSamples, double period, HVVI_MEASURE_MODE mode, SYNCBUS_LINE line)
{
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowMeasureSetup (pin, numberSamples, period, mode, line);
    SyncBusConnection (slot, pin, mode, line);
}

static void ShadowGSRelays (UINT slot, HVVI_RELAY_COMMAND command)
{
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    if (testHeadBoard)
    {
        testHeadBoard->ShadowGSRelay (HVVI_RELAY_GS_GND,  command);
        testHeadBoard->ShadowGSRelay (HVVI_RELAY_CAL_GND, command);
    }
}

static void ShadowModRelay (UINT slot, HVVI_MOD_RELAY relay, HVVI_RELAY_COMMAND command)
{
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowModRelay (relay, command);
}

static void ShadowRelay (UINT slot, UINT pin, HVVI_RELAY_SET set, HVVI_RELAY_COMMAND command)
{
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowRelay (pin, set, command);
}

static void ShadowGateControl (UINT slot, HVVI_GATE_SOURCE source, HVVI_GATE_TRIG_MODE mode, SYNCBUS_LINE line)
{
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowGateControl (source, mode, line);
}

static void ShadowGateTime (UINT slot, double onTime)
{
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowGateTime (onTime);
}

static void ShadowGateOffMode (UINT slot, UINT pin, HVVI_GATEOFF_MODE mode)
{
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowGateOffMode (pin, mode);
}

static void ShadowConnection (UINT slot, UINT pin, HVVI_CONNECTION_MODE connection, HVVI_SWITCH_MODE switchMode)
{
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowConnection (pin, connection, switchMode);
}

static void ShadowSwitchMode (UINT slot, UINT pin, HVVI_SWITCH_MODE switchMode)
{
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowSwitchMode (pin, switchMode);
}

static void ShadowModulation (UINT slot, UINT pin, HVVI_MODULATION_SOURCE source, HVVI_MODULATION mode)
{
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowModulation (pin, source, mode);
}

static void ShadowAmpMeterCompensation (UINT slot, UINT pin, BOOL comp)
{
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowAmpMeterComp (pin, comp);
}

static void ShadowClampAlarms (UINT slot, UINT pin, HVVI_CLAMP_ALARM_STATE alarm)
{
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowClampAlarms (pin, alarm);
}

static void ShadowGateAlarms (UINT slot, UINT pin, HVVI_GATE_ALARM_STATE alarm)
{
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowGateAlarms (pin, alarm);
}

static void ShadowIncrementReadCount (UINT slot)
{
    StiHvviBoard* board = HvviGetTestHeadBoard(slot);
    if (board)
        board->ShadowIncrementReadCount();
}


static StiHvviCalibration* GetCalibration (UINT slot)
{
    StiHvviCalibration* calibration = NULL;
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    if (testHeadBoard)
        calibration = testHeadBoard->GetCalibration ();
    return calibration;
}

double HvviGetRangeFullScale (HVVI_RANGES range, HvviFullScaleType type)
{
	if (range < HVVI_RANGE_MAX && type < HVVI_FULL_SCALE_MAX)
		return RangesFullScaleList [(int)is_PHX_Tester][type][range];
	TraceDriver("HvviGetRangeFullScale: the parameter out of range.");
    return 0.001;
}

static double HvviGetRangeMax (HVVI_RANGES range)
{
	if (range < HVVI_RANGE_MAX)
		return RangesMax [range];
	TraceDriver("HvviGetRangeMax: wrong range.");
    return 0.001;
}

struct BandWidthXlate
{
    double  maxValue;           // Hz
    STEPREG bandWidthValue;     // register bits
};

#define BANDWIDTHLIST_SIZE 8
#define VMODE_MAX_BANDWIDTH 169300.0
static BandWidthXlate bandWidthList [BANDWIDTHLIST_SIZE] = 
{   //  BW        bits 
      5300.0,   0x0000,
     10400.0,   0x0001,
     20900.0,   0x0002,
     42000.0,   0x0003,
     84200.0,   0x0004,
    169300.0,   0x0005,
    338600.0,   0x0006,
    678600.0,   0x0007,
};

static UINT connectDelays [8][2][6] = 
{   //  500mA, 50mA,  5mA, 500uA, 50uA, 5uA
    {   // 5300.0 Hz 
        {12000, 12000, 12000, 12000, 12000, 12000},   // High Z
        {12000, 12000, 12000, 12000, 12000, 12000}    // Low Z
    },
    {   // 10400.0 Hz
        {6000, 6000, 6000, 6000, 6000, 6000},   // High Z
        {6000, 6000, 6000, 6000, 6000, 6000}    // Low Z
    },
    {   // 20900.0 Hz
        {3000, 3000, 3000, 3000, 3000, 3000},   // High Z
        {3000, 3000, 3000, 3000, 3000, 3000}    // Low Z
    },
    {   // 42000.0 Hz
        {1500, 1500, 1500, 1500, 1500, 1500},   // High Z
        {1500, 1500, 1500, 1500, 1500, 1500}    // Low Z
    },
    {   // 84200.0 Hz
        {950, 950, 950, 950, 950, 950},   // High Z
        {1000, 1000, 1000, 1000, 1100, 1200}    // Low Z
    },
    {   // 169300.0 Hz
        {900, 900, 900, 900, 900, 900},   // High Z
        {900, 900, 900, 900, 900, 900}    // Low Z
    },
    {   // 338600.0 Hz
        {800, 800, 800, 800, 800, 800},   // High Z
        {800, 800, 800, 800, 800, 800}    // Low Z
    },
    {   // 678600.0 Hz
        {700, 700, 700, 700, 700, 700},   // High Z
        {700, 700, 700, 700, 700, 700}    // Low Z
    }
};

static int FindBandWidthIndex (double bandWidth)
{
    for (int i = 0 ; i < BANDWIDTHLIST_SIZE ; i++)
        if (bandWidth <= bandWidthList[i].maxValue)
            return i;
    return -1;
}

static UINT GetHotSwitchDelay (UINT slot, UINT pin)
{
    UINT delay = 1500;
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard(slot);
    if (testHeadBoard)
    {
        const StiHvviShadow& shadow = testHeadBoard->GetShadow();
        double bandWidth = shadow.GetBandWidth(pin);
        HVVI_RANGES range = shadow.GetIClampRange(pin);
		if (shadow.GetMode(pin) == HVVI_MODE_CURRENT)
	        range = shadow.GetRange (pin);
        HVVI_GATEOFF_MODE gateOffMode = shadow.GetGateOffMode(pin);
        int index = FindBandWidthIndex(bandWidth);
        delay = connectDelays[index][gateOffMode][range - HVVI_RANGE_500MA];
    }
    return delay;
}

UINT HvviGetSwitchDelay (UINT slot, UINT pin) // get the delay in microseconds
{
	pin = ValidHvviPin (slot, pin);
	if (pin != INVALIDPIN)
		return GetHotSwitchDelay (slot, pin);
	return 1500;
}

struct RangeXlate
{
    double maxValue;
    HVVI_RANGES rangeEnum;
    UINT   registerMask;
};

#define RANGELIST_SIZE 16
static RangeXlate rangeList [RANGELIST_SIZE] = 
{
    0.000005, HVVI_RANGE_5UA,           0x0007,
    0.00005,  HVVI_RANGE_50UA,          0x0107,
    0.0005,   HVVI_RANGE_500UA,         0x0207,
    0.005,    HVVI_RANGE_5MA,           0x0307,
    0.05,     HVVI_RANGE_50MA,          0x0407,
    0.5,      HVVI_RANGE_500MA,         0x0507,
    2.5,      HVVI_RANGE_2P5V,          0x0001,
    5.0,      HVVI_RANGE_5V,            0x0002,
    10.0,     HVVI_RANGE_10V,           0x0003,
    25.0,     HVVI_RANGE_25V,           0x0004,
    50.0,     HVVI_RANGE_50V,           0x0005,
    100.0,    HVVI_RANGE_100V,          0x0006,
    100.0,    HVVI_RANGE_X50_MOD_POS,   0x000B,
    100.0,    HVVI_RANGE_X50_MOD_NEG,   0x000C,
    100.0,    HVVI_RANGE_X5_MOD_POS,    0x000D,
    100.0,    HVVI_RANGE_X5_MOD_NEG,    0x000E,
};

struct MeasureRangeXlate
{
    double maxValue;
    HVVI_RANGES rangeEnum;
    UINT   singleRegisterMask1;
    UINT   singleRegisterMask2;
    UINT   diffRegisterMask1;
    UINT   diffRegisterMask2;
};

#define VMEAS_RANGELIST_SIZE  6
static MeasureRangeXlate measureVRangeList [VMEAS_RANGELIST_SIZE] = 
{
    2.5,      HVVI_RANGE_2P5V,  0x8810, 0x0800,     // 10X0 1ccc XXX1 x000  XXXX 1000 XXXX Xccc
                                0x9710, 0x0000,     // 10X1 x111 XXX1 x000  XXXX 0ccc XXXX Xccc
    5.0,      HVVI_RANGE_5V,    0x4810, 0x0800,     // 01X0 1ccc XXX1 x000  XXXX 1000 XXXX Xccc
                                0x5710, 0x0000,     // 01X1 x111 XXX1 x000  XXXX 0ccc XXXX Xccc
    10.0,     HVVI_RANGE_10V,   0x0810, 0x0800,     // 00X0 1ccc XXX1 x000  XXXX 1000 XXXX Xccc
                                0x1710, 0x0000,     // 00X1 x111 XXX1 x000  XXXX 0ccc XXXX Xccc
    25.0,     HVVI_RANGE_25V,   0x8800, 0x0000,     // 10X0 1ccc XXX0 0ccc
                                0x8000, 0x0000,     // 10X0 0ccc XXX0 0ccc
    50.0,     HVVI_RANGE_50V,   0x4800, 0x0000,     // 01X0 1ccc XXX0 0ccc
                                0x4000, 0x0000,     // 01X0 0ccc XXX0 0ccc
    100.0,    HVVI_RANGE_100V,  0x0800, 0x0000,     // 00X0 1ccc XXX0 0ccc
                                0x0000, 0x0000,     // 00X0 0ccc XXX0 0ccc
};

double HvviGetRangeValue (HVVI_RANGES range)
{
	int i;

    for (i = 0 ; i < RANGELIST_SIZE ; i++)
        if (range == rangeList[i].rangeEnum)
            return rangeList[i].maxValue;
    return 0.0;
}

double HvviGetMVRangeValue (HVVI_RANGES range)
{
	int i;

    for (i = 0 ; i < VMEAS_RANGELIST_SIZE ; i++)
        if (range == measureVRangeList[i].rangeEnum)
            return measureVRangeList[i].maxValue;
    return 0.0;
}

static int FindRangeEnumIndex (HVVI_RANGES range)
{
	int i;

    for (i = 0 ; i < RANGELIST_SIZE ; i++)
        if (range == rangeList[i].rangeEnum)
            return i;

    return -1;
}

HVVI_RANGES HvviFindIRangeEnum (double range)
{   // Current ranges only, HVVI_RANGE_AUTO indicated not found.
	int i;
    HVVI_RANGES rangeEnum = HVVI_RANGE_AUTO;
    range = fabs(range);
    if (range <= rangeList[0].maxValue)
        rangeEnum = HVVI_RANGE_5UA;
    else
        for (i = 1 ; i < 6 ; i++)
            if (range <= rangeList[i].maxValue && range > rangeList[i - 1].maxValue)
                rangeEnum = rangeList[i].rangeEnum;
    return rangeEnum;
}

HVVI_RANGES HvviFindVRangeEnum (double range)
{   // Voltage ranges only, HVVI_RANGE_AUTO indicated not found.
	int i;
    HVVI_RANGES rangeEnum = HVVI_RANGE_AUTO;

    range = fabs(range);
    if (range <= rangeList[6].maxValue)
        rangeEnum = HVVI_RANGE_2P5V;
    else
        for (i = 7 ; i < RANGELIST_SIZE ; i++)
            if (range <= rangeList[i].maxValue && range > rangeList[i - 1].maxValue)
                rangeEnum = rangeList[i].rangeEnum;
    return rangeEnum;
}

HVVI_RANGES HvviFindMVRangeEnum (double range)
{   // Voltage ranges only, HVVI_RANGE_AUTO indicated not found.
	int i;
    HVVI_RANGES rangeEnum = HVVI_RANGE_AUTO;

    range = fabs(range);
    if (range <= measureVRangeList[0].maxValue)
        rangeEnum = HVVI_RANGE_2P5V;
    else
        for (i = 1 ; i < VMEAS_RANGELIST_SIZE ; i++)
            if (range <= measureVRangeList[i].maxValue && range > measureVRangeList[i - 1].maxValue)
                rangeEnum = measureVRangeList[i].rangeEnum;
    return rangeEnum;
}


BOOL HvviIsHvvi (UINT slot)
{
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    if (testHeadBoard)
        return TRUE;
    return FALSE;
}


static BOOL CheckIClamps (double clampHi, double clampLo)
{   // Clamps as percentage of range.
    BOOL valid = TRUE;
    if (clampHi < 0.0)
        clampHi = - clampHi;
    if (clampLo > 0.0)
        clampLo = - clampLo;
    double clampDiff = clampHi - clampLo;
    double minimumClampDiff = 100.0 * 0.04;
    if (clampDiff < minimumClampDiff)
    {
        char message[512];
        sprintf (message, LoadIDriverString (IDS_OVIDRIVER_TRACE20), clampLo, clampHi, 100,0);
        TraceDriver (message);
        valid = FALSE;
    }
    return valid;
}

static BOOL CheckMagnitude (double magnitude, double range)
{
//--------------------------------------------------------------------------------
// Ensure that the value does not exceed the range.
//--------------------------------------------------------------------------------
    BOOL valid = TRUE;
    if ((fabs (magnitude) > range))
    {
        char message[512];
        sprintf (message, LoadIDriverString (IDS_OVIDRIVER_TRACE25), magnitude, range);
        TraceDriver (message);
        valid = FALSE;
    }
    return valid;
}


static double AdjustICurrentClamp (double clamp)
{
//--------------------------------------------------------------------------------
// Ensure that the clamps on a force voltage are 4% above or below zero.
//--------------------------------------------------------------------------------
    BOOL negative = FALSE;
    if (clamp < 0.0)
    {
        clamp = - clamp;
        negative = TRUE;
    }
    double minimumClampDiff = 100.0 * 0.04;
    if (clamp < minimumClampDiff)
        clamp = minimumClampDiff;
    if (negative)
        clamp = - clamp;
    return clamp;
}

BOOL HvviIsIRangeValid (UINT slot, HVVI_RANGES range)
{   // Force Current range.
    BOOL validRange = HvviIsHvvi(slot);
    if (validRange)
        if (range < HVVI_RANGE_500MA || range >= HVVI_RANGE_AUTO)
            validRange = FALSE;
    return validRange;
}

BOOL HvviIsVRangeValid (UINT slot, HVVI_RANGES range)
{   // Force Voltage Range.
    BOOL validRange = HvviIsHvvi(slot);
    if (validRange)
    {
        if (range > HVVI_RANGE_2P5V)
            validRange = FALSE;
    }
    return validRange;
}

BOOL HvviIsVRangeValidNoMod (UINT slot, HVVI_RANGES range)
{   // Force Voltage Range without Modulation.
    BOOL validRange = HvviIsHvvi(slot);
    if (validRange)
    {
        if (range > HVVI_RANGE_2P5V)
            validRange = FALSE;
        if (range >= HVVI_RANGE_X50_MOD_POS && range <= HVVI_RANGE_X5_MOD_NEG)
            validRange = FALSE;
    }
    return validRange;
}

BOOL HvviIsCVRangeValid (UINT slot, HVVI_RANGES range)
{   // Clamp voltage range.
    BOOL rangeValid = FALSE;
    if (range == HVVI_RANGE_100V)
        rangeValid = TRUE;
    if (! HvviIsHvvi(slot))
        rangeValid = FALSE;
    return rangeValid;
}

BOOL HvviIsCIRangeValid (UINT slot, HVVI_RANGES range)
{   // Clamp current range.
    return HvviIsIRangeValid (slot, range);
}

int FindMVRangeIndex (UINT slot, HVVI_RANGES range)
{   // Measure Voltage range.
    if (HvviIsHvvi(slot))
    {
        for (int j = 0 ; j < VMEAS_RANGELIST_SIZE ; j++)
            if (range == measureVRangeList[j].rangeEnum)
                return j;
        return -1;
    }
    return -1;
}

BOOL HvviIsMVRangeValid (UINT slot, HVVI_RANGES range)
{   // Measure Voltage range.
    return FindMVRangeIndex(slot, range) != -1;
}


static HVVI_RANGES GetCurrentMeasureRange (UINT slot, UINT pin)
{
//--------------------------------------------------------------------------------
// Get range from the shared memory hardware status data shadow.
// If the hardware status shadow is not set up, then use the register shadow.
//--------------------------------------------------------------------------------
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    HVVI_RANGES range = HVVI_RANGE_AUTO;
    if (testHeadBoard)
	{
		const StiHvviShadow& shadow = testHeadBoard->GetShadow();
		if (shadow.GetMode(pin) == HVVI_MODE_CURRENT)
	        range = shadow.GetRange (pin);
		else
			range = shadow.GetIClampRange (pin);
	}
    else
    {
        range = HVVI_RANGE_500MA;
//        range = BitsToRangeEnum (controlRegister);
    }
    return range;
}

static void SetClamp(STEPREG clampValue, UINT slot, UINT pin, double value, HVVI_RANGES range,  bool is_voltage, bool is_percent)
{
	if (range < HVVI_RANGE_MAX)
	{
		if (value < 0.0)
			value = - value;
		if (is_percent)
			value *= HvviGetRangeMax(range) * 0.01;
        if (is_PHX_Tester) // is HVVIx ?
		{
        	// add the offset
        	if (is_voltage)
    			value += value * HVVI_VCLAMP_OFFSET_VALUE + 100.0 * HVVI_VCLAMP_OFFSET_RANGE;
        	else
        	{
				value += value * HVVI_ICLAMP_OFFSET_VALUE + HvviGetRangeMax(range) * HVVI_ICLAMP_OFFSET_RANGE;
				double max_value = HvviGetRangeMax(range) *
								   ((range == HVVI_RANGE_500MA) ? HVVI_ICLAMP_MAX_VALUE_RANGE500 : HVVI_ICLAMP_MAX_VALUE_RANGE);
				if (value > max_value)
					value = max_value;
			}
		}
		STEPREG clampDAC = (STEPREG)(value * (double)(0xFFF) / RangesFullScaleList [(int)is_PHX_Tester][HVVI_FULL_SCALE_CLAMP][range]);
		if (clampDAC > 4095)
			clampDAC = 4095;
		clampValue |= clampDAC;
		WriteRegister (slot, CLAMP_DAC_BASE + pin / 2, clampValue);
		WaitWithSlotWrite(5, slot);
	}
	else
		TraceDriver("Hvvi: SetClamp: wrong range.");
}

static void ForceVClampPos(UINT slot, UINT pin, double value, HVVI_RANGES range)
{
	STEPREG clampValue = (((pin % 2) << 2) + 3) << 12;
	SetClamp(clampValue, slot, pin, value, range, true, false);
}
  
static void ForceVClampNeg(UINT slot, UINT pin, double value, HVVI_RANGES range)
{
	STEPREG clampValue = (((pin % 2) << 2) + 2) << 12;
	SetClamp(clampValue, slot, pin, value, range, true, false);
}

static void ForceIClampPos(UINT slot, UINT pin, double value, HVVI_RANGES range, bool is_percent = true)
{
	STEPREG clampValue = (((pin % 2) << 2) + 1) << 12;
	SetClamp(clampValue, slot, pin, value, range, false, is_percent);
}
  
static void ForceIClampNeg(UINT slot, UINT pin, double value, HVVI_RANGES range, bool is_percent = true)
{
	STEPREG clampValue = (pin % 2) << 14;
	SetClamp(clampValue, slot, pin, value, range, false, is_percent);
}

static void ForceDac(UINT slot, UINT pin, double value, HVVI_RANGES range)
{
    StiHvviCalibration* calibration = GetCalibration(slot);
    if (calibration)
    {
        StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
        if (testHeadBoard->GetCalibrated() == CCV_PASSED)
        {
            double gain, offset;
            if ( is_PHX_Tester ) // is HVVIx ?
            {
				HVVI_POWER_RAIL rail = testHeadBoard->GetRails(pin);
				gain   = calibration->GetForceGain(pin, range, rail);
				offset = calibration->GetForceOffset(pin, range, rail);
            }
            else
            {
                gain   = calibration->GetForceGain(pin, range);
                offset = calibration->GetForceOffset(pin, range);
            }
            value -= offset;
            value *= gain;
        }
    }

	double unitsPerBit = ((HvviGetRangeFullScale(range, HVVI_FULL_SCALE_FORCE) * 2.0) / (double)0xFFFF);
    int dacIntValue = (int) (value / unitsPerBit);
    if (dacIntValue >  32767)
	{
        dacIntValue =  32767;
		TraceDriver("Dac value over range corrected to maximum. Please re-calibrate HVVI.");
	}
    if (dacIntValue < -32768)
	{
        dacIntValue = -32768;
		TraceDriver("Dac value under range corrected to minimum. Please re-calibrate HVVI.");
	}
    STEPREG dacValue = (STEPREG)(dacIntValue + 32768);
    dacValue = - dacValue;
    dacValue--;
    UINT pinAddress = PP_FORCE_DAC_BASE + (pin * 2);
    WriteRegister (slot, pinAddress, dacValue);
}

static STISTATUS ForceBandWidth(UINT slot, UINT pin, double bandWidth)
{
    if (bandWidth != HVVI_BAND_NOCHANGE)
    {
        STEPREG bandWidthReg = bandWidthList[0].bandWidthValue;
        double  actualBandWidth = bandWidthList[0].maxValue;
        bandWidth = fabs(bandWidth);
        int bandWidthIndex = FindBandWidthIndex(fabs(bandWidth));
        if (bandWidthIndex >= 0)
        {
            bandWidthReg = bandWidthList[bandWidthIndex].bandWidthValue;
            actualBandWidth = bandWidthList[bandWidthIndex].maxValue;
        }
        else
        {
            TraceDriver ("Invalid bandwidth setting.");
            return STISTATUS_ERROR;
        }
        WriteRegister (slot, BANDWIDTH_BASE + pin, bandWidthReg);
        ShadowBandWidth (slot, pin, actualBandWidth);
    }
    return STISTATUS_OK;
}

static void SetCMRDac (UINT slot, UINT pin)
{   // Use register value from calibration.
    STEPREG cmrDac = 0x8000;
    StiHvviCalibration* calibration = GetCalibration(slot);
    if (calibration)
        if (HvviGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
	        cmrDac = calibration->GetCMRDac(pin);
    WriteRegister(slot, CMR_DAC_BASE + pin, cmrDac);
}
  
//static void SetAnalogCMRDac (UINT slot, UINT pinHi, UINT pinLo)
//{   // Use register value from calibration.
//    STEPREG cmrDac = 0x8000;
//    StiHvviCalibration* calibration = GetCalibration(slot);
//    if (calibration)
//        if (HvviGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
//	        cmrDac = calibration->GetAnalogCMRDac(pinHi, pinLo);
//    WriteRegister(slot, ANALOG_CMR_DAC, cmrDac);
//}
  
//static void SetAnalogSpareDac (UINT slot)
//{   // Use register value from calibration.
//    STEPREG cmrDac = 0x8000;
//    StiHvviCalibration* calibration = GetCalibration(slot);
//    if (calibration)
//        if (HvviGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
//	        cmrDac = calibration->GetAnalogSpareDac();
//    WriteRegister(slot, ANALOG_SPARE_DAC, cmrDac);
//}
  
STISTATUS HvviSetCMR (UINT slot, UINT pin, STEPREG value)
{   // Use register value from calibration.
    pin  = ValidHvviPin  (slot, pin);
    STISTATUS status = STISTATUS_ERROR;
    if (pin != INVALIDPIN)
    {
        StiHvviCalibration* calibration = GetCalibration(slot);
        if (calibration)
        {
	        calibration->SetCMRDac(pin, value);
            status = STISTATUS_OK;
        }
    }
    return status;
}
  
STISTATUS HvviSetAnalogCMR (UINT slot, UINT pinHi, UINT pinLo, STEPREG value)
{   // Use register value from calibration.
    slot = ValidHvviSlot  (slot);
    STISTATUS status = STISTATUS_ERROR;
    if (slot != INVALIDSLOT)
    {
        StiHvviCalibration* calibration = GetCalibration(slot);
        if (calibration)
        {
	        calibration->SetAnalogCMRDac(pinHi, pinLo, value);
            status = STISTATUS_OK;
        }
    }
    return status;
}
  
STISTATUS HvviBoardInit (UINT slot)
{
  	STISTATUS status = STISTATUS_OK;
	int idx;
    slot = ValidHvviSlot (slot);
    if (slot != INVALIDSLOT)
    {
        for (idx = 0 ; idx < HVVI_PINS / 2 ; idx++)
        {
    		WriteRegister(slot, CLAMP_DAC_BASE + idx, 0x800E);
            WaitWithSlotWrite(5, slot);
    		WriteRegister(slot, CLAMP_DAC_BASE + idx, 0x900F);
            WaitWithSlotWrite(5, slot);
    		WriteRegister(slot, CLAMP_DAC_BASE + idx, 0xA200);
            WaitWithSlotWrite(5, slot);
        }
        StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard(slot);
		if (testHeadBoard)
		{
			is_PHX_Tester = testHeadBoard->isPHXTester();
		    is_sim = LTXC::Core::TesterBusIf().isSimMode(); // is simulation //~~~
#if 0
			StiHvviCalibration* calibration = GetCalibration(slot);
			if (calibration)
			{
				if (testHeadBoard->GetCalibrated() == CCV_PASSED)
				{
					printf( "\n" );
					for ( int chan = 0; chan < HVVI_PINS; chan++ )
					{
						for ( int range = 0; range < HVVI_MEASURE_RANGE_MAX; range++ )
						{
							double	gain 	= calibration->GetMeasureGain  (chan, range);
							double	offset 	= calibration->GetMeasureOffset(chan, range);

							printf( "\t ######  slot %3d : chan %2d : range %3d  :: offset %12.6f   gain %12.6f\n", 
									slot, chan, range, offset, gain ); 
						}
						printf( "\n" );
					}
				}
			}
#endif
		}

        if ( is_PHX_Tester ) // is HVVIx ?
        {
			WriteRegister(slot, RAILS_CONTROL, 0xFF00);
            WaitWithSlotWrite(5, slot);

			// reset and init Intelligent Power Metering registers
			WriteRegister(slot, IPM_MODE_TIME, 0x64CC); // reset power metering start and continuous mode flags
            WaitWithSlotWrite(9, slot);
        	WriteRegister(slot, IPM_FIFO_CONTROL_DATA, 0x8010); // reset all FIFO and enable ADC direct control
            WaitWithSlotWrite(9, slot);
			WriteRegister(slot, IPM_ADC_CONTROL_DATA, 0xff90); // restore ADC mode for power metering
            WaitWithSlotWrite(9, slot);
        	WriteRegister(slot, IPM_FIFO_CONTROL_DATA, 0); // disable ADC direct control
            WaitWithSlotWrite(5, slot);
			WriteRegister(slot, IPM_POWER_THRESHOLD, 0x0623); // set power threshold default value
            WaitWithSlotWrite(5, slot);
			WriteRegister(slot, IPM_VOLTAGE_ZERO_CODE, 0x07FF); // set zero voltage default value
            WaitWithSlotWrite(5, slot);
			WriteRegister(slot, IPM_CURRENT_ZERO_CODE, 0x07FF); // set zero current default value
            WaitWithSlotWrite(5, slot);
			WriteRegister(slot, IPM_COOLING_CONSTANT, 0x0400); // set cooling constant default value
            WaitWithSlotWrite(9, slot);
			WriteRegister(slot, IPM_MODE_TIME, 0x64CD); // set continuous mode flag
            WaitWithSlotWrite(5, slot);

			ResetTransientDetect(slot);	// reset all Transient Detect registers and programming DACs
			PhxXAdapterUtils::controlXAdapterCalRelays(slot, false); // open all Cal bus relays
			PhxXAdapterUtils::controlXAdapterAbusRelays(slot, false, false, false, false); // open all Analog bus relays

			if ( ! is_sim )
			{
				STEPREG regVal;
				UINT	sampleRate = (UINT)( 4.0e-6 / 160.0e-9 );			//	default is 0x019	parallel ADC sample rate
				ReadRegister (slot, PAR_MEAS_SAMPLE_RATE, &regVal);
				if ( regVal != sampleRate )
				{
					WriteRegister(slot, PAR_MEAS_SAMPLE_RATE, sampleRate );
				}

				ReadRegister (slot, PAR_MEAS_ADC_CONTROL, &regVal);			//	don't touch if it is already set
				if ( regVal != 0x0284 )
				{
					WriteRegister(slot, PAR_MEAS_ADC_CONTROL, 0x0014 );			//	ADCCR	:	configure ADC MAX11046
					WriteRegister(slot, PAR_MEAS_ADC_CONTROL, 0x0080 );			//	STRT	:	SW trigger of the measurement

#if 0
					printf( "\n\t\t ####### PAR_MEAS_ADC_CONTROL read %05X\n", regVal );
					ReadRegister (slot, PAR_MEAS_ADC_CONTROL, &regVal);
					printf( "\t\t ####### Reset PAR_MEAS_SAMPLE_RATE : %05X\n", sampleRate );
					ReadRegister (slot, PAR_MEAS_ADC_CONTROL, &regVal);
					printf( "\t\t #######   Set PAR_MEAS_ADC_CONTROL : %05X\n", regVal );
#endif
				}
			}
        }

        for (idx = 0 ; idx < HVVI_PINS ; idx++)
        {
            HvviGateOff (slot, idx + 1, HVVI_GATEOFF_LOW_Z, FALSE);

            WriteRegister (slot, RANGE_BASE + idx, 0x0003);
			WaitWithSlotWrite(5, slot);										//	needs min 1.8 us to complete
            ShadowAmpMeterCompensation(slot, idx, FALSE);
            ShadowRange   (slot, idx, HVVI_RANGE_10V, HVVI_MODE_VOLTAGE);
            ShadowSetMeasure(slot, idx, HVVI_MODE_VOLTAGE, HVVI_RANGE_10V);

            if ( is_PHX_Tester ) // is HVVIx ?
			{
				testHeadBoard->SetRails(idx, HVVI_RAIL_POSITIVE);
			}

            ForceDac      (slot, idx, 0.0, HVVI_RANGE_10V);
            ShadowForce   (slot, idx, 0.0);

            ForceIClampNeg  (slot, idx, -0.0000005,   HVVI_RANGE_5UA, false);
            ShadowIClamps   (slot, idx,  10.0, -10.0, HVVI_RANGE_5UA);
            ForceIClampPos  (slot, idx,  0.0000005,   HVVI_RANGE_5UA, false);

            ForceVClampNeg  (slot, idx, -10.0,        HVVI_RANGE_100V);
            ShadowVClamps   (slot, idx,  10.0, -10.0, HVVI_RANGE_100V);
            ForceVClampPos  (slot, idx,  10.0,        HVVI_RANGE_100V);

            ShadowConnection(slot, idx, HVVI_DISCONNECTED, HVVI_GATE_SWITCH);

            for (int j = 0 ; j < HVVI_RELAY_OUTPUT; j++)
                ShadowRelay(slot, idx, (HVVI_RELAY_SET)j, HVVI_RELAY_OPEN);

            WriteRegister(slot, BANDWIDTH_BASE + idx, 0x0000);
            ShadowBandWidth(slot, idx , 5300.0);
            SetCMRDac (slot, idx);   // Uses Cal factor.

            if ( is_PHX_Tester ) // is HVVIx ?
			{
				WriteRegister (slot, PAR_MEAS_NUM_SAMPLES + idx, 1);
				WriteRegister (slot, PAR_MEAS_SKIP_COUNT  + idx, 0);

				//	abort any measurement and flush out the fifo
				//	set to measuere 10V
				//	sel sync line 1
				//
				STEPREG regVal;
				regVal = parMeasClr | wrCaptTerm | weCaptMode | captMode0 | weMRange | meas10V | weSyncSel | SyncSel[ 0 ];
				WriteRegister( slot, PAR_MEAS_ACQ_CTRL + idx, regVal );
				WaitWithSlotWrite(5, slot);
				regVal = captMode0 | meas10V | SyncSel[ 0 ];
				WriteRegister( slot, PAR_MEAS_ACQ_CTRL + idx, regVal );

				/////////////////////////////////////////////////////
				//
				//	for debug - remove later
				//
				ReadRegister (slot, PAR_MEAS_NUM_SAMPLES + idx, &regVal);
				ReadRegister (slot, PAR_MEAS_SKIP_COUNT  + idx, &regVal);
				ReadRegister (slot, PAR_MEAS_ACQ_CTRL    + idx, &regVal);
				if ( (regVal & capStateMask) != rdCaptIdle )
				{
					WriteRegister( slot, PAR_MEAS_ACQ_CTRL + idx, parMeasClr | wrCaptTerm );
#if 0
					printf( "\t            Acq control    set to %5d  <%04X> : sl %4d ch %2d\n", regVal, regVal, slot, idx );
					ReadRegister (slot, PAR_MEAS_ACQ_CTRL    + idx, &regVal);
					printf( "\t            Acq control  reset to %5d  <%04X>\n", regVal, regVal );
					ReadRegister (slot, PAR_MEAS_FIFO_SAMPLES + idx, &regVal);
					printf( "\t            FIFO samples   set to %5d  <%04X>\n", regVal, regVal );
					ReadRegister (slot, PAR_MEAS_FIFO_MTAG + idx, &regVal);
					printf( "\t            FIFO mtag      set to %5d  <%04X>\n", regVal, regVal );
#endif
				}
				//
				/////////////////////////////////////////////////////

			}
        }

        WriteRegister (slot, GATE_CONTROL, 0x0008);
        ShadowGateControl(slot, HVVI_CPU, HVVI_LEVEL, SYNCBUS_LINE_1);
        WriteRegister (slot, GATE_TIME,     0x0000);
        WriteRegister (slot, GATE_TIME + 1, 0x0000);
        ShadowGateTime(slot, 0.0);

        WriteRegister (slot, WATCHDOG_RESET,    0x00FF);
        WriteRegister (slot, RELAY_FORCE_SENSE, 0xFFFF);
        WriteRegister (slot, RELAY_CAL_MOD,     0xFFFF);

// pwr up problem
    	WriteRegister (slot, HVVI_SYNCBUS_CONTROL,  0x0011);
    	WriteRegister (slot, HVVI_SYNCBUS_CONTROL,  0x0000);

        for (idx = 0 ; idx <= HVVI_RELAY_MOD_ANA4 ; idx++)
            ShadowModRelay(slot, (HVVI_MOD_RELAY)idx, HVVI_RELAY_OPEN);
        WriteRegister (slot, MUX_CONTROL_REGISTER1, 0x0000);
        WriteRegister (slot, MUX_CONTROL_REGISTER2, 0x0000);

		//	maybe redundant but added for clarity
        HvviConnectLocalGroundSense(slot, HVVI_RELAY_OPEN);

        WriteRegister (slot, HVVI_CONTROL_STATUS,   0x0007); // Relay, alarm, and ExtReset enable.
//        SetAnalogCMRDac   (slot);   // Uses Cal factor.
//        SetAnalogSpareDac (slot);   // Uses Cal factor.
        HvviSyncShadow  (slot);
    }
    else
        status = STISTATUS_ERROR;
    return status;
}

STISTATUS HvviChannelInit (UINT* slots, UINT* pins, UINT pinCount)
{
  	STISTATUS status = STISTATUS_OK;
	UINT idx;
    for (idx = 0 ; idx < pinCount ; idx++)
    {
        UINT slot = slots[idx];
        UINT pin  = pins [idx];
        slot = ValidHvviSlot (slot);
        if (slot != INVALIDSLOT)
        {
            HvviSetVoltage (slot, pin, 0.0, HVVI_RANGE_10V, 5300.0, FALSE);
            HvviGateOff    (slot, pin, HVVI_GATEOFF_LOW_Z, FALSE);
            HvviSetVClamps (slot, pin, 10.0, -10.0, HVVI_RANGE_100V);
            HvviSetIClamps (slot, pin, 10.0, -10.0, HVVI_RANGE_5UA);
            HvviDisconnect (slot, pin);
            HvviConnectLocalGroundSense(slot, HVVI_RELAY_OPEN);
            HvviSetRelays  (slot, pin, HVVI_RELAY_OPEN, HVVI_RELAY_CALIBRATION);
            HvviSetMeasure (slot, pin, HVVI_MODE_VOLTAGE, HVVI_RANGE_10V);
            if (is_PHX_Tester) // is HVVIx ?
			{
		        HvviSetPowerRails (slot, idx, HVVI_RAIL_POSITIVE);

				WriteRegister (slot, PAR_MEAS_NUM_SAMPLES + pin, 0);
				WriteRegister (slot, PAR_MEAS_SKIP_COUNT  + pin, 0);

				//	abort any measurement and flush out the fifo
				//	set to measuere 100V
				//	sel sync line 1
				//
				WriteRegister( slot, PAR_MEAS_ACQ_CTRL + idx, 
						parMeasClr | wrCaptTerm | weCaptMode | captMode0 | weMRange | meas10V | weSyncSel | SyncSel[ 0 ] );
				WaitWithSlotWrite(5, slot);
				WriteRegister( slot, PAR_MEAS_ACQ_CTRL + pin, captMode0 | meas100V | SyncSel[ 0 ] );
			}
        }
        else
            status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS HvviClearChannelFIFO( UINT slot, UINT pin )
{
  	STISTATUS status = STISTATUS_OK;
    slot = ValidHvviSlot (slot);
    if (slot == INVALIDSLOT)
      return STISTATUS_ERROR;

    int	chan  = ValidHvviPin( slot, pin );
    if (chan == INVALIDPIN)
      return STISTATUS_ERROR;

    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    testHeadBoard->ResetMeasureTags();
    testHeadBoard->ResetFifoQueue();
    BOOL testHeadPresent = ! IsHWEmulating ();
    if (testHeadPresent)
      WriteRegister( slot, PAR_MEAS_ACQ_CTRL + chan, parMeasClr );	//	clear the channel's FIFO
    return status;
}

static void ShadowBoardTemperature (UINT slot, int thermometer, double temperature)
{
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowBoardTemperature (thermometer - 1, temperature);
}

static int ShadowFIFOCount (UINT slot, int countRegister)
{   // also converts register count value to unread samples.
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    int unreadSamples = countRegister;
    if (testHeadBoard)
    {
        testHeadBoard->ShadowFIFOCount (countRegister);
        unreadSamples = testHeadBoard->GetShadow().GetFIFOCount(0);
    }
    return unreadSamples;
}

static BOOL MeasureFIFOEmpty (UINT slot)
{
    StiHvviBoard* board = HvviGetTestHeadBoard (slot);
    if (board)
        if (board->GetShadow().IsAnyMeasureSetupOnBoard())
            return FALSE;
    return TRUE;
}

int HvviFIFOCount (UINT slot) // SPR114552_DROTH
{ 
    slot = ValidHvviSlot (slot);
    if (slot == INVALIDSLOT)
		return -1;
	
    int count = -1;
    STEPREG regCount;
    ReadRegister (slot, SAMPLE_COUNT, &regCount);
    count = regCount;
    return ShadowFIFOCount (slot, count);
}

int HvviPinFIFOCount (UINT slot, UINT pin)
{ 
    slot = ValidHvviSlot (slot);
    StiHvviBoard* board = HvviGetTestHeadBoard (slot);
    if (slot == INVALIDSLOT)
      return -1;
	
    UINT	chan = ValidHvviPin ( slot, pin );
    if (chan == INVALIDPIN)
      return -1;

    STEPREG regCount = board->GetSetupSampleCount();
    BOOL testHeadPresent = ! IsHWEmulating ();
    if (testHeadPresent)
      ReadRegister (slot, PAR_MEAS_FIFO_SAMPLES + chan, &regCount);

    return regCount;
}

/* SPR114552_DROTH 
static int HvviFIFOCount (UINT slot)
{   // Could be API.
    int count = -1;
    slot = ValidHvviSlot (slot);
    if (slot != INVALIDSLOT)
    {
        STEPREG regCount;
        ReadRegister (slot, SAMPLE_COUNT, &regCount);
        count = regCount;
        ShadowFIFOCount (slot, count);
    }
    return count;
}
*/

BOOL HvviSyncShadow (UINT slot)
{
    BOOL done = FALSE;
    if (! IsSeqRecording() && ! IsSeqRunning()) 
    {
        HvviClearClampAlarms(slot);
        for (int i = 1 ; i <= HVVI_PINS ; i++)
        {
            HvviClampAlarms(slot, i);
            HvviGateAlarms (slot, i);
        }
        if (! IsHWEmulating())
        {
            double boardTemperature = SbaReadTemperature (slot, 1, 1);
            ShadowBoardTemperature (slot, 1, boardTemperature);
            boardTemperature = SbaReadTemperature (slot, 2, 1);
            ShadowBoardTemperature (slot, 2, boardTemperature);
            boardTemperature = SbaReadTemperature (slot, 3, 1);
            ShadowBoardTemperature (slot, 3, boardTemperature);
            HvviFIFOCount (slot);
        }
        if (MeasureFIFOEmpty(slot))
            HvviIsHighPowerOn(slot);
        done = TRUE;
    }
    return done;
}


static STEPREG GetIRangeReg (UINT slot, UINT pin)
{
    STEPREG rangeReg = 0x0000;
    StiHvviBoard* board = HvviGetTestHeadBoard(slot);
    if (board)
    {
        int iRangeIndex = FindRangeEnumIndex(board->GetShadow().GetIClampRange(pin));
        rangeReg = rangeList[iRangeIndex].registerMask & 0xFF00;
    }
    else
    {
        rangeReg = GetShadowedRegister(slot, RANGE_BASE + pin);
        rangeReg &= 0x0700;
    }
    return rangeReg;
}

static STISTATUS HvviSetVoltageRange(UINT slot, UINT pin, HVVI_RANGES vRange, double bandWidth, BOOL ampMeterCompensation)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHvviPin  (slot, pin);

    if (pin != INVALIDPIN && HvviIsVRangeValid (slot, vRange) && bandWidth <= VMODE_MAX_BANDWIDTH)
    {
        int vRangeIndex = FindRangeEnumIndex(vRange);
        if (vRangeIndex >= 0)
        {
            STEPREG rangeReg = GetIRangeReg(slot, pin);
            rangeReg |= rangeList[vRangeIndex].registerMask;
            if (ampMeterCompensation)
                rangeReg |= 0x8000;
            WriteRegister (slot, RANGE_BASE + pin, rangeReg);
			WaitWithSlotWrite(5, slot);										//	needs min 1.8 us to complete
            ShadowRange (slot, pin, vRange, HVVI_MODE_VOLTAGE);
            ShadowAmpMeterCompensation(slot, pin, ampMeterCompensation);
            status = ForceBandWidth(slot, pin, bandWidth);
        }
        else
        {   // Trace range error.
            TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE23));
            status = STISTATUS_ERROR;
        }

    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE6));
        status = STISTATUS_ERROR;
    }
    return status;
}

static STISTATUS HvviSetCurrentRange(UINT slot, UINT pin, HVVI_RANGES iRange, double bandWidth, BOOL ampMeterCompensation)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHvviPin  (slot, pin);

    if (pin != INVALIDPIN && HvviIsIRangeValid (slot, iRange))
    {
        int rangeIndex = FindRangeEnumIndex(iRange);
        if (rangeIndex != -1)
        {
            int bandWidthIndex = FindBandWidthIndex(fabs(bandWidth));
            if (bandWidth == HVVI_BAND_NOCHANGE)
            {
                StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
	        	if (testHeadBoard)
                    bandWidthIndex = FindBandWidthIndex(fabs(testHeadBoard->GetShadow().GetBandWidth(pin)));
            }
            STEPREG rangeReg = rangeList[rangeIndex].registerMask;
            if (ampMeterCompensation)
                rangeReg |= 0x8000;
            WriteRegister (slot, RANGE_BASE + pin, rangeReg);
			WaitWithSlotWrite(5, slot);										//	needs min 1.8 us to complete
            ShadowRange (slot, pin, rangeList[rangeIndex].rangeEnum, HVVI_MODE_CURRENT);
            ShadowAmpMeterCompensation(slot, pin, ampMeterCompensation);
            ReShadowIClamps (slot, pin, rangeList[rangeIndex].rangeEnum);
            status = ForceBandWidth(slot, pin, bandWidth);
        }
        else
        {   // Trace range error.
            TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE23));
            status = STISTATUS_ERROR;
        }
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE7));
        status = STISTATUS_ERROR;
    }

    return status;
}

STISTATUS HvviSetVClamps (UINT   slot, 
                          UINT   pin, 
                          double vClampHi,
                          double vClampLo,
                          HVVI_RANGES vClampRange)
{
//--------------------------------------------------------------------------------
// Set the voltage clamps.  There is only one voltage clamp range.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHvviPin  (slot, pin);
    vClampRange = HVVI_RANGE_100V;  // Override with only real choice.
    BOOL validClamps = (vClampRange == HVVI_RANGE_100V);

    if (validClamps && pin != INVALIDPIN)
    {
        ForceVClampPos(slot, pin, vClampHi, HVVI_RANGE_100V);
        ForceVClampNeg(slot, pin, vClampLo, HVVI_RANGE_100V);
        ShadowVClamps (slot, pin, vClampHi, vClampLo, vClampRange);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE8));
        status = STISTATUS_ERROR;
    }

    return status;
}

STISTATUS HvviSetIClamps (UINT   slot, 
                          UINT   pin, 
                          double iClampHi,
                          double iClampLo,
                          HVVI_RANGES iClampRange)
{
//--------------------------------------------------------------------------------
// Set the clamps by percentage of range, and change range.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHvviPin  (slot, pin);
    HVVI_RANGES iClampRange2 = iClampRange;
    BOOL validClamps = CheckIClamps (iClampHi, iClampLo);
    iClampHi = AdjustICurrentClamp (iClampHi);
    iClampLo = AdjustICurrentClamp (iClampLo);
    if (iClampRange == HVVI_RANGE_AUTO || iClampRange == HVVI_RANGE_NO_CHANGE)
    {
        iClampRange = HVVI_RANGE_NO_CHANGE;
        iClampRange2 = HVVI_RANGE_50MA;
    }
    else if (validClamps)
        validClamps = HvviIsIRangeValid (slot, iClampRange);

    if (validClamps && pin != INVALIDPIN)
    {
    	HVVI_RANGES oldIClampRange = GetCurrentMeasureRange(slot, pin);
//    	if (oldIClampRange == HVVI_RANGE_500MA && iClampRange != HVVI_RANGE_500MA)
    	if (HvviGetRangeValue(oldIClampRange) > HvviGetRangeValue(iClampRange))
    	{
            if (HvviIsIRangeValid(slot, iClampRange))
            {
                STEPREG rangeReg = GetShadowedRegister(slot, RANGE_BASE + pin);
                rangeReg &= 0x00FF;
                int iRangeIndex = FindRangeEnumIndex(iClampRange);
                rangeReg |= (rangeList[iRangeIndex].registerMask & 0xFF00);
    	    	WriteRegister(slot, RANGE_BASE + pin, rangeReg);
    			WaitWithSlotWrite(5, slot);										//	needs min 1.8 us to complete
                ReShadowIRange(slot, pin, rangeList[iRangeIndex].rangeEnum);
            }
            ForceIClampPos(slot, pin, iClampHi, iClampRange2);
            ForceIClampNeg(slot, pin, iClampLo, iClampRange2);
            ShadowIClamps (slot, pin, iClampHi, iClampLo, iClampRange);
    	}
    	else
    	{
    		ForceIClampPos(slot, pin, iClampHi, iClampRange2);
    		ForceIClampNeg(slot, pin, iClampLo, iClampRange2);
    		ShadowIClamps (slot, pin, iClampHi, iClampLo, iClampRange);
    		if (HvviIsIRangeValid(slot, iClampRange))
    		{
    			STEPREG rangeReg = GetShadowedRegister(slot, RANGE_BASE + pin);
    			rangeReg &= 0x00FF;
    			int iRangeIndex = FindRangeEnumIndex(iClampRange);
    			rangeReg |= (rangeList[iRangeIndex].registerMask & 0xFF00);
    			WriteRegister(slot, RANGE_BASE + pin, rangeReg);
    			WaitWithSlotWrite(5, slot);										//	needs min 1.8 us to complete
    			ReShadowIRange(slot, pin, rangeList[iRangeIndex].rangeEnum);
    		}
    	}
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE8));
        status = STISTATUS_ERROR;
    }

    return status;
}

STISTATUS HvviSetVoltage (UINT   slot, 
                          UINT   pin, 
                          double forceVoltage,
                          HVVI_RANGES vRange,
                          double bandWidth, 
                          BOOL ampMeterCompensation)
{
//--------------------------------------------------------------------------------
// Set range to the best choice, and then set the force Dac.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHvviPin  (slot, pin);
    if (vRange == HVVI_RANGE_AUTO)  // AutoRange
        vRange = HvviFindVRangeEnum (forceVoltage);
    double vRangeValue = HvviGetRangeValue (vRange);
    BOOL validMag = CheckMagnitude (forceVoltage, vRangeValue);

    if (validMag && pin != INVALIDPIN && bandWidth <= VMODE_MAX_BANDWIDTH)
    {
        BOOL slowSet = TRUE;
        BOOL record = FALSE;
        BOOL sb2Queue = FALSE;
        if (! IsSeqRecording())
            slowSet = IsStateChanged (slot, pin, HVVI_MODE_VOLTAGE, vRange, bandWidth, ampMeterCompensation);
//      if (slowSet)
        if (slowSet && !is_sim) //~~~
            record = ! IsSeqRecording();
        if (record)
        {
            if (RealTimeQueueAvailable())
            {
                record = FALSE;
                sb2Queue = TRUE;
                HoldStepBusQueue (TRUE);
            }
            else
                SeqStartRecording(NULL);
        }
        if (slowSet)
            status = HvviSetVoltageRange (slot, pin + 1, vRange, bandWidth, ampMeterCompensation);
        ForceDac(slot, pin, forceVoltage, vRange);
        if (sb2Queue)
            HoldStepBusQueue (FALSE);
        UINT handle(0);
        if (record) {
            handle = SeqEndRecording();
            SeqStartHandle(handle);
        }
        ShadowForce(slot, pin, forceVoltage);
        if (record) {
            SeqFastWaitFor(0.02);
            SeqDeleteHandle(handle);
        }
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE8));
        status = STISTATUS_ERROR;
    }

    return status;
}

STISTATUS HvviSetCurrent (UINT   slot, 
                          UINT   pin, 
                          double forceCurrent,
                          HVVI_RANGES iRange,
                          double bandWidth, 
                          BOOL ampMeterCompensation)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHvviPin  (slot, pin);
    if (iRange == HVVI_RANGE_AUTO)  // AutoRange
        iRange = HvviFindIRangeEnum (fabs (forceCurrent));

//--------------------------------------------------------------------------------
//  If TD enabled then DisableTransientDetectLimits
//--------------------------------------------------------------------------------
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    if (!testHeadBoard)
       return STISTATUS_ERROR;

    BOOL tdena = false;
    const StiHvviShadow& shadow = testHeadBoard->GetShadow();
    HVVI_RANGES old_range = GetCurrentMeasureRange(slot, pin);
    HVVI_TRANSIENT_STATUS limMode = shadow.GetTransientLimMode (pin);
    if ( shadow.GetTransientEnable (pin) &&
    	 (old_range != iRange) )
    {
    	if (limMode == HVVI_TRANSIENT_TRIP_HIGH ||
    		limMode == HVVI_TRANSIENT_TRIP_LOW  ||
    		limMode == HVVI_TRANSIENT_TRIP_BOTH )
    	{
    		DisableTransientDetectLimits(slot, pin);
    		tdena = true;
    	}
    }

//--------------------------------------------------------------------------------
// Set range to the best choice, and then set the force Dac.
//--------------------------------------------------------------------------------
//    if (iRange == HVVI_RANGE_AUTO)  // AutoRange
//        iRange = HvviFindIRangeEnum (fabs (forceCurrent));
    double iRangeValue = HvviGetRangeValue (iRange);
    BOOL validMag    = CheckMagnitude (forceCurrent, iRangeValue);

    if (validMag && pin != INVALIDPIN)
    {
        BOOL slowSet = TRUE;
        BOOL record = FALSE;
        BOOL sb2Queue = FALSE;
        if (! IsSeqRecording())
            slowSet = IsStateChanged (slot, pin, HVVI_MODE_CURRENT, iRange, bandWidth, ampMeterCompensation);
//      if (slowSet)
        if (slowSet && !is_sim) //~~~
            record = ! IsSeqRecording();
        if (record)
        {
            if (RealTimeQueueAvailable())
            {
                record = FALSE;
                sb2Queue = TRUE;
                HoldStepBusQueue (TRUE);
            }
            else
                SeqStartRecording(NULL);
        }
        if (slowSet)
            status = HvviSetCurrentRange (slot, pin + 1, iRange, bandWidth, ampMeterCompensation);
        else
            ShadowRange (slot, pin, iRange, HVVI_MODE_CURRENT);
        ForceDac(slot, pin, forceCurrent, iRange);
        if (sb2Queue)
            HoldStepBusQueue (FALSE);
        UINT handle(0);
        if (record) {
            handle = SeqEndRecording();
            SeqStartHandle(handle);
        }
        ShadowForce(slot, pin, forceCurrent);
        if (record) {
            SeqFastWaitFor(0.02);
            SeqDeleteHandle(handle);
        }
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE9));
        status = STISTATUS_ERROR;
    }

    // If TD were disabled then EnableTransientDetectLimits
    if (tdena)
       status = EnableTransientDetectLimits(slot, pin);

    return status;
}

STISTATUS HvviSetBandWidth (UINT   slot, 
                            UINT   pin, 
                            double bandWidth)
{
//--------------------------------------------------------------------------------
// Set only bandwidth.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHvviPin  (slot, pin);
    if (pin != INVALIDPIN)
    {
        HVVI_CHANNEL_MODE mode = HVVI_MODE_VOLTAGE;
        StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
        if (testHeadBoard)
            mode = testHeadBoard->GetShadow().GetMode(pin);
        if (mode == HVVI_MODE_VOLTAGE && bandWidth > VMODE_MAX_BANDWIDTH)
        {
            TraceDriver ("Parameter error on SetBandwidth() call.");
            status = STISTATUS_ERROR;
        }
        else
            status = ForceBandWidth(slot, pin, bandWidth);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE9));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS HvviGetBandWidth (UINT slot, UINT pin, double & bandWidth)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHvviPin (slot, pin);
    if (pin != INVALIDPIN)
    {
        StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
        if (testHeadBoard) {
            bandWidth = testHeadBoard->GetShadow().GetBandWidth(pin); 
        } else {
            status = STISTATUS_ERROR;
        }
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE9));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS HvviSetMeasure (UINT   slot, 
                          UINT   pin, 
                          HVVI_CHANNEL_MODE measureMode, 
                          HVVI_RANGES measureRange)
{
//--------------------------------------------------------------------------------
// Setup the shadow to remember the type for measurement that will be made later.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHvviPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        if (measureMode == HVVI_MODE_VOLTAGE || measureMode == HVVI_MODE_DIFFERENTIAL)
            if (FindMVRangeIndex(slot, measureRange) == -1)
                TraceDriver ("SetMeasure: Invalid measure range specifed.");
        ShadowSetMeasure(slot, pin, measureMode, measureRange);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE9));
        status = STISTATUS_ERROR;
    }
    return status;
}

static int LoadFromQueue (UINT slot, STEPREG* results, int samples)
{
    int i = 0;
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    if (testHeadBoard)
        for (i = 0 ; i < samples && testHeadBoard->GetFifoQueueCount() ; i++)
        {
            results[i] = testHeadBoard->GetNextFifoValue();
            ShadowIncrementReadCount (slot);
        }
    return i;
}

STISTATUS HvviWaitForFifoCount (UINT slot, int unreadWaitTillCount, double timeout)
{
#if 0
	printf( "\t\t ###### HvviWaitForFifoCount( slot %3d, tmo %10.6f )\n", slot, timeout );
#endif
    if (! IsHWEmulating ())
    {
        STEPREG fifoCount;
        int unreadActualCount;
        double timeoutTime = 0.0;
        double timeoutWarningTime = 0.0;
        struct timeval tvalue;
        double elpTime 	= 0.0;
        double curTime 	= 0.0;
        if (gettimeofday(&tvalue, NULL) == 0)
        	elpTime = ((double) tvalue.tv_sec + ((double) tvalue.tv_usec * 1e-6));
        double time1 = elpTime;

        ReadRegister (slot, SAMPLE_COUNT, &fifoCount);
        unreadActualCount = ShadowFIFOCount (slot, fifoCount);
        while (unreadActualCount < unreadWaitTillCount && BusNotDead (fifoCount) && timeoutTime < timeout)
        {
            ReadRegister (slot, SAMPLE_COUNT, &fifoCount);
            unreadActualCount = ShadowFIFOCount (slot, fifoCount);
            if (gettimeofday(&tvalue, NULL) == 0)
            {
            	curTime 	= ((double) tvalue.tv_sec + ((double) tvalue.tv_usec * 1e-6));
            	timeoutTime = curTime - elpTime;
            	timeoutWarningTime += curTime - time1;
            	time1 		= curTime;
            }
            else
            {
            	timeoutTime += VI_READ_TIMEOUT_TIME_INC;
            	timeoutWarningTime += VI_READ_TIMEOUT_TIME_INC;
            }
            if (timeoutWarningTime >= VI_READ_TIME_WARNING)
            {
                timeoutWarningTime = 0.0;
                TraceDriver ("Waiting for FIFO count (5 secs).");
            }
        }
        if (BusIsDead (fifoCount))
        {
            TraceDriver ("Bus fault detected while reading data FIFO.");
            return STISTATUS_ERROR;
        }
        else if (timeoutTime >= timeout)
        {

	    ///////////////////////////////////////////////////////////////////
	    // SPR144142: to prevent ovi lock-up after missing trigger
	    // if timedout while in 'trigger mode'
	    // reset syncbus control register
	    if (GetShadowedRegister(slot, HVVI_SYNCBUS_CONTROL) != 0x0000)
	    {
		// this sequence is how SyncBus is initialized
		WriteRegister (slot, HVVI_SYNCBUS_CONTROL, 0x0011);
		WaitWithSlotWrite(5, slot);
		WriteRegister (slot, HVVI_SYNCBUS_CONTROL, 0x0000);
		WaitWithSlotWrite(5, slot);
	    }
	    ///////////////////////////////////////////////////////////////////

            char message[512];
            sprintf (message, "Timeout while waiting for FIFO count (%d samples, %lf secs).", unreadWaitTillCount, timeout);
            TraceDriver (message);
            return STISTATUS_ERROR;
        }
        HvviWaitForMeasure (slot, timeout);   // Have to wait for the standard ready bit, which lags the FIFO count by the sample interval.
    }
    return STISTATUS_OK;
}

STISTATUS HvviWaitForPinFifoCount (UINT slot, UINT pin, int numSamples, double timeout)
{
#if 0
	printf( "\n\t\t ###### HvviWaitForPinFifoCount( slot %3d, pin %3d, samples %5d, tmo %10.6f )\n", slot, pin, numSamples, timeout );
#endif
    if (! IsHWEmulating ())
    {
        STEPREG fifoCount;
        double timeoutTime 			= 0.0;
        double timeoutWarningTime 	= 0.0;
        double elpTime 				= 0.0;
        double curTime 				= 0.0;
        struct timeval tvalue;
        if (gettimeofday(&tvalue, NULL) == 0)
		{
        	elpTime = ((double) tvalue.tv_sec + ((double) tvalue.tv_usec * 1e-6));
		}
        double time1 = elpTime;
    	UINT chan	= ValidHvviPin  (slot, pin);
        ReadRegister (slot, PAR_MEAS_FIFO_SAMPLES + chan, &fifoCount);
        while ( (fifoCount < numSamples) && BusNotDead (fifoCount) && (timeoutTime < timeout) )
        {
            ReadRegister (slot, PAR_MEAS_FIFO_SAMPLES + chan, &fifoCount);
            if (gettimeofday(&tvalue, NULL) == 0)
            {
            	curTime 			= ((double) tvalue.tv_sec + ((double) tvalue.tv_usec * 1e-6));
            	timeoutTime 		= curTime - elpTime;
            	timeoutWarningTime += curTime - time1;
            	time1 				= curTime;
            }
            else
            {
            	timeoutTime 		+= VI_READ_TIMEOUT_TIME_INC;
            	timeoutWarningTime 	+= VI_READ_TIMEOUT_TIME_INC;
            }
            if (timeoutWarningTime >= VI_READ_TIME_WARNING)
            {
				char  buff[ 256 ];
                timeoutWarningTime = 0.0;
                sprintf ( buff, "Waiting for FIFO count (%3.1f secs).", VI_READ_TIME_WARNING);
                TraceDriver ( buff );
            }
        }
        if (BusIsDead (fifoCount))
        {
            TraceDriver ("Bus fault detected while reading data FIFO.");
            return STISTATUS_ERROR;
        }
        else if (timeoutTime >= timeout)
        {

			///////////////////////////////////////////////////////////////////
			// SPR144142: to prevent ovi lock-up after missing trigger
			// if timedout while in 'trigger mode'
			// reset syncbus control register
			if (GetShadowedRegister(slot, HVVI_SYNCBUS_CONTROL) != 0x0000)
			{
				// this sequence is how SyncBus is initialized
				WriteRegister (slot, HVVI_SYNCBUS_CONTROL, 0x0011);
				WaitWithSlotWrite(5, slot);
				WriteRegister (slot, HVVI_SYNCBUS_CONTROL, 0x0000);
				WaitWithSlotWrite(5, slot);
			}
			///////////////////////////////////////////////////////////////////

            char message[512];
            sprintf (message, "Timeout while waiting for FIFO count (%d samples, %lf secs) : waited %10.6f :: count %d", 
					numSamples, timeout, timeoutTime, fifoCount );
            TraceDriver (message);
            return STISTATUS_ERROR;
        }
        HvviWaitForPinMeasure (slot, pin, timeout);   // Have to wait for the standard ready bit, which lags the FIFO count by the sample interval.
    }
    return STISTATUS_OK;
}

STISTATUS HvviWaitForMeasure (UINT slot, double timeout)
{
#if 0
	printf( "\t\t ###### HvviWaitForMeasure( slot %3d, tmo %10.6f )\n", slot, timeout );
#endif
    if (! IsHWEmulating ())
    {	// This will hang when SBI board is present and test head is powered off.
        STEPREG readStatus;
        double timeoutTime = 0.0;
        double timeoutWarningTime = 0.0;
        struct timeval tvalue;
        double elpTime 	= 0.0;
        double curTime 	= 0.0;
        if (gettimeofday(&tvalue, NULL) == 0)
        	elpTime = ((double) tvalue.tv_sec + ((double) tvalue.tv_usec * 1e-6));
        double time1 = elpTime;

        ReadRegister (slot, HVVI_CONTROL_STATUS, &readStatus);

		//	0x0400 is Meas Busy
		//
        while ( (readStatus & 0x0400) && BusNotDead (readStatus) && timeoutTime < timeout)
        {
            ReadRegister (slot, HVVI_CONTROL_STATUS, &readStatus);
            if (gettimeofday(&tvalue, NULL) == 0)
            {
            	curTime 	= ((double) tvalue.tv_sec + ((double) tvalue.tv_usec * 1e-6));
            	timeoutTime = curTime - elpTime;
            	timeoutWarningTime += curTime - time1;
            	time1 		= curTime;
            }
            else
            {
            	timeoutTime += VI_READ_TIMEOUT_TIME_INC;
            	timeoutWarningTime += VI_READ_TIMEOUT_TIME_INC;
            }
            if (timeoutWarningTime >= VI_READ_TIME_WARNING)
            {
                timeoutWarningTime = 0.0;
                TraceDriver ("Waiting for FIFO ready (5 secs).");
            }
        }
        if (BusIsDead (readStatus))
        {
            TraceDriver ("Bus fault detected while reading data FIFO.");
            return STISTATUS_ERROR;
        }
        else if ( (timeout > 0.0) && (timeoutTime >= timeout) )
        {
            char message[512];
            sprintf (message, "Timeout while waiting for FIFO ready (%lf secs).", timeout);
            TraceDriver (message);
            return STISTATUS_ERROR;
        }	
    }
    return STISTATUS_OK;
}

STISTATUS HvviWaitForPinMeasure (UINT slot, UINT pin, double timeout)
{
#if 0
	printf( "\n\t\t ###### HvviWaitForPinMeasure( slot %3d, pin %3d, tmo %10.6f )\n", slot, pin, timeout );
#endif
    if (! IsHWEmulating ())
    {	// This will hang when SBI board is present and test head is powered off.

    	UINT 	chan				= ValidHvviPin  (slot, pin);
        double	timeoutTime 		= 0.0;
        double	timeoutWarningTime 	= 0.0;
        struct 	timeval tvalue;
        double 	elpTime 			= 0.0;
        double 	curTime				= 0.0;
        if (gettimeofday(&tvalue, NULL) == 0)
		{
        	elpTime = ((double) tvalue.tv_sec + ((double) tvalue.tv_usec * 1e-6));
		}
        double 	time1 = elpTime;


        STEPREG readStatus;
        ReadRegister (slot, PAR_MEAS_ACQ_CTRL + chan, &readStatus);

		//	0x07000 is Meas Done
		//
        while ( ((readStatus & capStateMask) != rdCaptDone) && BusNotDead(readStatus) && (timeoutTime < timeout) )
        {
            ReadRegister (slot, PAR_MEAS_ACQ_CTRL + chan, &readStatus);
            if (gettimeofday(&tvalue, NULL) == 0)
            {
            	curTime 			= ((double) tvalue.tv_sec + ((double) tvalue.tv_usec * 1e-6));
            	timeoutTime 		= curTime - elpTime;
            	timeoutWarningTime += curTime - time1;
            	time1 				= curTime;
            }
            else
            {
            	timeoutTime += VI_READ_TIMEOUT_TIME_INC;
            	timeoutWarningTime += VI_READ_TIMEOUT_TIME_INC;
            }
            if (timeoutWarningTime >= VI_READ_TIME_WARNING)
            {
                timeoutWarningTime = 0.0;
                TraceDriver ("Waiting for FIFO ready (5 secs).");
            }
        }
        if (BusIsDead (readStatus))
        {
            TraceDriver ("Bus fault detected while reading data FIFO.");
            return STISTATUS_ERROR;
        }
        else if ( (timeout > 0.0) && (timeoutTime >= timeout) )
        {
            char message[512];
            sprintf (message, "Timeout while waiting for FIFO ready (%lf secs). : waited %10.6f :: status %05X", 
					timeout, timeoutTime, readStatus );
            TraceDriver (message);
            return STISTATUS_ERROR;
        }	
    }
    return STISTATUS_OK;
}

static STISTATUS HvviReadMeasuredData (UINT slot, STEPREG* results, int samples)
{
    STEPREG readStatus;
	BOOL testHeadPresent = ! IsHWEmulating ();
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    int setupSamples = samples;
    if (testHeadBoard)
        setupSamples = testHeadBoard->GetSetupSampleCount();

    ClearBit4SyncBusControl(slot);    

    int samplesFromQueue = LoadFromQueue (slot, results, samples);
    if (samples == samplesFromQueue)
        return STISTATUS_OK;

    if (HvviWaitForMeasure (slot, VI_READ_TIMEOUT_TIME) == STISTATUS_ERROR)
    {
        if (testHeadBoard)
        {
            testHeadBoard->ResetMeasureTags();
            testHeadBoard->ResetFifoQueue  ();
        }
        return STISTATUS_ERROR;
    }
    
    if (testHeadPresent)
        if (GetDiagnosticFlags() & DIAGS_IDRIVER)
        {
        // FIFO should be loaded, check
            ReadRegister (slot, SAMPLE_COUNT, &readStatus);
            if (samples > readStatus)
            {
                char message[512];
                sprintf (message, LoadIDriverString(IDS_OVIDRIVER_TRACES), readStatus, samples);
                TraceDriver (message);
            }
        }

    // Read the data
    STEPREG rawData;
	int i;
    ClearPipeLine(slot, HV_DATAFIFO);
    for (i = samplesFromQueue ; i < setupSamples ; i++)
    {
        ReadRegister (slot, HV_DATAFIFO, &rawData, FALSE);
        if (i < samples)
        {
            results[i] = rawData;
            ShadowIncrementReadCount (slot);
        }
        else
        {
            if (testHeadBoard)
                testHeadBoard->SaveFifoValue(rawData);
        }
    }

	if (testHeadPresent)
        if (GetDiagnosticFlags() & DIAGS_IDRIVER)
        {   // Check that FIFO had all values.
            ReadRegister (slot, HVVI_CONTROL_STATUS, &readStatus);
            if (! (readStatus & 0x2000))
            {
                char message[512];
                sprintf (message, LoadIDriverString(IDS_OVIDRIVER_TRACE2), samples);
                TraceDriver (message);
            }
        }
    
    return STISTATUS_OK;
}


static void MakeSampleError (int samples, int assumed)
{
    char message[256];
    sprintf (message, "Invalid number of samples specified (%d), %d assumed.", samples, assumed);
    TraceDriver (message);
}

static int ValidSamples (int samples)
{
    if (samples < 0)
    {
        MakeSampleError (samples, 0);
        samples = 0;
    }
    if (samples > HVVI_FIFO_SIZE)
    {
        MakeSampleError (samples, HVVI_FIFO_SIZE);
        samples = HVVI_FIFO_SIZE;
    }
    return samples;
}

static void MakePeriodError (double period, double assumed)
{
    char message[256];
    sprintf (message, "Invalid sampling period specified (%lf ms), %lf ms assumed.", period * 1000, assumed * 1000);
    TraceDriver (message);
}

static double ValidPeriod (int samples, double period)
{
	//	SAMPLE_PERIOD_RESOLUTION = 120 ns
	//	SAMPLE_PERIOD_MINIMUM 	 = SAMPLE_PERIOD_RESOLUTION * 42 	= 5.0400 us
	//	SAMPLE_PERIOD_MAXIMUM 	 = SAMPLE_PERIOD_RESOLUTION * 65535 = 7.8642 ms

	double	minimumPeriod = SAMPLE_PERIOD_MINIMUM;
	double	maximumPeriod = SAMPLE_PERIOD_MAXIMUM;

	if ( is_PHX_Tester )
	{
		minimumPeriod = 4.0e-6;
		maximumPeriod = 0.005;
	}

    if (samples <= 1)
        period = minimumPeriod;
    if (period < minimumPeriod)
    {
        MakePeriodError (period, minimumPeriod);
        period = minimumPeriod;
    }
    if (period > maximumPeriod)
    {
        MakePeriodError (period, maximumPeriod);
        period = maximumPeriod;
    }
    return period;
}

STISTATUS HvviMeasureIntoFifo(UINT slot)
{    // Enable mode 1 measure from last setup.
    STISTATUS status = STISTATUS_OK;
    slot  = ValidHvviSlot  (slot);
    if (slot != INVALIDSLOT)
    {
        WriteRegister (slot, HVVI_CONTROL_STATUS, 0x0403);
        if (IsSeqRecording())
        {
            SeqIncrementMeasureTag (slot);
        }
        else
        {
            StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
            if (testHeadBoard)
                testHeadBoard->DuplicateMeasureTag();
        }
    }
    else
        status = STISTATUS_ERROR;
    return status;
}

STISTATUS HvviPinMeasureIntoFifo(UINT slot )
{    // Enable mode 1 measure from last setup.
    slot = ValidHvviSlot (slot);
    if (slot != INVALIDSLOT)
    {
		WriteRegister( slot, HVVI_CONTROL_STATUS, 0x0203 ); 	// Enable mode 1 measure.		(parallel ADC)
		WaitWithSlotWrite(70, slot);
#if 0
		printf( "\t\t\t ========>>>>>>>>>> HvviPinMeasureIntoFifo : slot %3d - Trigger parallel measurement\n", slot );
#endif
		return STISTATUS_OK;
	}
	return STISTATUS_ERROR;
}

STISTATUS HvviClearSampleMemory (UINT slot, UINT pin)
{
  slot = ValidHvviSlot (slot);
  pin  = ValidHvviPin (slot, pin);
  
  if (pin == INVALIDPIN)
    return STISTATUS_ERROR;

  StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
  
  if (!testHeadBoard)
    return STISTATUS_ERROR;

  testHeadBoard->ResetMeasureTags();
  testHeadBoard->ResetFifoQueue  ();
  testHeadBoard->ShadowClearReadCount ();
  
  WriteRegister (slot, HVVI_CONTROL_STATUS, 0x3003); // Reset FIFO.

  return STISTATUS_OK;
}

STISTATUS HvviMeasureSetup(UINT slot, UINT pin, UINT pinDiff, HVVI_MEASURE_MODE measureMode, 
                           int samples, double period, SYNCBUS_LINE line, BOOL resetFifo, bool waitEnable)
{
	STEPREG cmrDac = 0x8000;
    STISTATUS status = STISTATUS_OK;
    pin = ValidHvviPin (slot, pin);
    if (pin != INVALIDPIN)
    {
        BOOL startMode1 = TRUE;
        if (samples == 0)
            startMode1 = FALSE;
        samples = ValidSamples (samples);
        period  = ValidPeriod  (samples, period);
        StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
        
#if 0
        if (resetFifo && testHeadBoard)
        {
            testHeadBoard->ResetMeasureTags();
            testHeadBoard->ResetFifoQueue  ();
            testHeadBoard->ShadowClearReadCount ();
        }
#endif

        HVVI_CHANNEL_MODE mode = HVVI_MODE_VOLTAGE;
        HVVI_RANGES measureRange = HVVI_RANGE_100V;

//	#define MEAS_SETUP
#ifdef	MEAS_SETUP
		printf( "\t\t #### HvviMeasureSetup : slot %d pin %d : ", slot, pin );
#endif

        if (testHeadBoard)
        {
            mode         = testHeadBoard->GetShadow().GetMeasureMode(pin);
            measureRange = testHeadBoard->GetShadow().GetMeasureRange(pin);
        }

		if ( (false == is_PHX_Tester) || (mode != HVVI_MODE_VOLTAGE) || (mode != HVVI_MODE_CURRENT) ) 
		{
			if (resetFifo && testHeadBoard)
			{
				testHeadBoard->ResetMeasureTags();
				testHeadBoard->ResetFifoQueue  ();
				testHeadBoard->ShadowClearReadCount ();
			}
            if (samples + testHeadBoard->GetSetupSampleCount() > HVVI_FIFO_SIZE)
            {   // Make sure the total FIFO size has not been exceeded.
                MakeSampleError(samples, HVVI_FIFO_SIZE - testHeadBoard->GetSetupSampleCount());
                samples = HVVI_FIFO_SIZE - testHeadBoard->GetSetupSampleCount();
            }
		}

        if (mode == HVVI_MODE_DIFFERENTIAL)
        {
			if ( -1 != pinDiff )
			{
            pinDiff = ValidHvviPin  (slot, pinDiff);
            if (pinDiff == INVALIDPIN)
                return STISTATUS_ERROR;
        }
        }

        STEPREG mux1 = 0x0000;
        STEPREG mux2 = 0x0000;
        STEPREG parAdcCsr = 0x0000;
        if (mode == HVVI_MODE_CURRENT)
        {
            mux1  = 0x5708 + pin;
            measureRange = GetCurrentMeasureRange (slot, pin);

			// for parAdcCsr measure current field [7:4] : 0xxx  so no bits need to be set here
			parAdcCsr = weMRange;

#ifdef	MEAS_SETUP
			printf( " Current  :: range %2d :  mode %d :: ", measureRange, mode );
#endif

        }
        else if (mode == HVVI_MODE_POS_RAIL)
        {
            mux1 = 0x1714;
            mux2 = GetShadowedRegister(slot, MUX_CONTROL_REGISTER2);
            measureRange = HVVI_RANGE_10V;

			if ( period < SAMPLE_PERIOD_MINIMUM)
			{
				period = SAMPLE_PERIOD_MINIMUM;		//	central ADC goes slower
			}

#ifdef	MEAS_SETUP
			printf( " POS Rail :: range %2d :  mode %d :: ", measureRange, mode );
#endif

        }
        else if (mode == HVVI_MODE_NEG_RAIL)
        {
            mux1 = 0x1715;
            mux2 = GetShadowedRegister(slot, MUX_CONTROL_REGISTER2);
            measureRange = HVVI_RANGE_10V;

			if ( period < SAMPLE_PERIOD_MINIMUM)
			{
				period = SAMPLE_PERIOD_MINIMUM;		//	central ADC goes slower
			}

#ifdef	MEAS_SETUP
			printf( " NEG Rail :: range %2d :  mode %d :: ", measureRange, mode );
#endif

        }
        else if ( (mode == HVVI_MODE_VOLTAGE) || ((-1 == pinDiff) && (mode == HVVI_MODE_DIFFERENTIAL)) )
        {
            int rangeIndex = FindMVRangeIndex(slot, measureRange);
            mux1 = measureVRangeList[rangeIndex].singleRegisterMask1;
            mux2 = measureVRangeList[rangeIndex].singleRegisterMask2;
            if (measureRange < HVVI_RANGE_10V)
            {
                mux1 |= pin << 8;
                mux1 |= pin;
            }
            else
            {
                mux1 |= pin << 8;
                mux2 |= pin;
            }

			//	per channel ADC support
			//
			switch ( measureRange )
			{
				case	HVVI_RANGE_100V : parAdcCsr = weMRange | meas100V;  break;
				case	HVVI_RANGE_50V 	: parAdcCsr = weMRange | meas50V;   break;
				case	HVVI_RANGE_25V 	: parAdcCsr = weMRange | meas25V;   break;
				case	HVVI_RANGE_10V 	: parAdcCsr = weMRange | meas10V; 	break;
				case	HVVI_RANGE_5V 	: parAdcCsr = weMRange | meas5V;    break;
				case	HVVI_RANGE_2P5V : parAdcCsr = weMRange | meas2P5V;  break;
			}
#ifdef	MEAS_SETUP
			printf( " Voltage  :: range %2d :  mode %d :: ", measureRange, mode );
#endif
        }
        else if (mode == HVVI_MODE_DIFFERENTIAL)
        {
            int rangeIndex = FindMVRangeIndex(slot, measureRange);
            mux1 = measureVRangeList[rangeIndex].diffRegisterMask1;
            mux2 = measureVRangeList[rangeIndex].diffRegisterMask2;
            if (measureRange < HVVI_RANGE_10V)
            {   // 12.5 - 100 V
                mux1 |= pinDiff << 8;
                mux1 |= pin;
            }
            else
            {   // 1.25 - 10 V
                mux2 |= pinDiff << 8;
                mux2 |= pin;
            }

			if ( period < SAMPLE_PERIOD_MINIMUM)
			{
				period = SAMPLE_PERIOD_MINIMUM;		//	central ADC goes slower
			}

#ifdef	MEAS_SETUP
			printf( " V-Diff   :: range %2d :  mode %d :: ", measureRange, mode );
#endif
				// ???
			StiHvviCalibration* calibration = GetCalibration(slot);
			if (calibration)
			{
				if (HvviGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
				{
			cmrDac = calibration->GetAnalogCMRDac(pin, pinDiff);
				// ???
        }
			}
        }
        STEPREG shadowedMux1 = GetShadowedRegister(slot, MUX_CONTROL_REGISTER1);
        STEPREG shadowedMux2 = GetShadowedRegister(slot, MUX_CONTROL_REGISTER2);

		if (measureMode == HVVI_ASYNC_TRIGGER)
		{
			parAdcCsr |= weSyncSel | SyncSel[ line ] | weCaptMode | captMode2;
		}
		if (measureMode == HVVI_SYNC)
		{
			parAdcCsr |= weSyncSel | SyncSel[ line ] | weCaptMode | captMode3;
		}
        if (measureMode == HVVI_INTERNAL && startMode1)
		{
			parAdcCsr |= weSyncSel | SyncSel[ line ] | weCaptMode | captMode1;
		}
        if (IsSeqRecording())
        {
			WriteRegister(slot, ANALOG_CMR_DAC, cmrDac); // ??? get Kens blessing
            WriteRegister (slot, MUX_CONTROL_REGISTER1, mux1);
            WriteRegister (slot, MUX_CONTROL_REGISTER2, mux2);
            SeqWait(0.000005);
            SeqMakeMeasureTag (slot, (pin << 20) + (mode << 17) + (measureRange << 12) + samples);
        }
        else
        {
            if (shadowedMux1 != mux1 || shadowedMux2 != mux2)
            {
				WriteRegister(slot, ANALOG_CMR_DAC, cmrDac);  // ??? get Kens blessing
                WriteRegister (slot, MUX_CONTROL_REGISTER1, mux1);
                WriteRegister (slot, MUX_CONTROL_REGISTER2, mux2);
                WaitWithSlotWrite(5, slot);
            }
			if ( (false == is_PHX_Tester) || (mode != HVVI_MODE_VOLTAGE) || (mode != HVVI_MODE_CURRENT) ) 
			{
            if (testHeadBoard)
			{
                testHeadBoard->AddMeasureTag(pin, pinDiff, mode, measureRange, samples);
        }
        }
        }

        int aSamples = samples;
        if (aSamples == 0)
            aSamples = 1;
		UINT skipCount = (UINT)( (period > 4.0e-6) ? ( (period / 4.0e-6) - 1 ) : 0 );
		if (measureMode == HVVI_SYNC)
		{  // fix Mode 3 FPGA lockup
			WriteRegister (slot, AVERAGE_NUMBER, 0);
			WriteRegister (slot, AVERAGE_DELAY, 0);
		} 
		else 
		{
			WriteRegister (slot, AVERAGE_NUMBER, aSamples);

			UINT delay = (UINT) (period / SAMPLE_PERIOD_RESOLUTION);
			WriteRegister (slot, AVERAGE_DELAY, delay);
		}
		if ( is_PHX_Tester && ((mode == HVVI_MODE_VOLTAGE) || (mode == HVVI_MODE_CURRENT)) ) // is HVVIx ?
		{
			WriteRegister( slot, PAR_MEAS_NUM_SAMPLES + pin, aSamples );
			WriteRegister (slot, PAR_MEAS_SKIP_COUNT  + pin, skipCount );

			WriteRegister( slot, PAR_MEAS_ACQ_CTRL    + pin, parAdcCsr );
      if ( waitEnable ) {
            WaitWithSlotWrite(20, slot);
      }
		}

		mux1 = 0x0000;
		if (measureMode == HVVI_ASYNC_TRIGGER)
			mux1 = 0x0010 + line;
		if (measureMode == HVVI_SYNC)
			mux1 = 0x0018 + line;
        shadowedMux1 = GetShadowedRegister(slot, HVVI_SYNCBUS_CONTROL);
        if (shadowedMux1 != mux1 || IsSeqRecording())
		{
            WriteRegister (slot, HVVI_SYNCBUS_CONTROL, mux1);
            WaitWithSlotWrite(5, slot);
		}
        if (resetFifo)
		{
            WriteRegister (slot, HVVI_CONTROL_STATUS, 0x3003); // Reset FIFO.
		}
            
#ifdef	MEAS_SETUP
		printf( " :: period %-8.5f usec   measMode %2d <%-8s>  startMode %d  line %d  range %2d  : skip %5d  parAdcCsr %#06X -> %#06X\n", 
				period * 1.0e6, measureMode,
				(measureMode == 0) ? "INTERNAL" :  
					(measureMode == 1) ? "ASYNC" :  
					(measureMode == 2) ? "SYNC" : "UNKNOWN",  
				startMode1, line, measureRange, skipCount, parAdcCsr, parAdcCsr & ~( weMRange | weCaptMode | weSyncSel ) );
#endif
#undef	MEAS_SETUP

        if ( is_PHX_Tester && ((mode == HVVI_MODE_VOLTAGE) || (mode == HVVI_MODE_CURRENT)) ) // is HVVIx ?
        {
        if ( waitEnable ) {
			WaitWithSlotWrite(20, slot);
        } else {
			WaitWithSlotWrite(10, slot);
        }
			WriteRegister( slot, PAR_MEAS_ACQ_CTRL + pin, wrCaptStart );
		}
        if (measureMode == HVVI_INTERNAL && startMode1)					//	HvviPinMeasureIntoFifo() is used for parallel ADC
        {   // Set up the Mode 1 FIFO.    
			if ( is_PHX_Tester && ((mode == HVVI_MODE_VOLTAGE) || (mode == HVVI_MODE_CURRENT)) ) // is HVVIx ?
			{
					//	this is to be a parallel trigger
			}
			else
			{
				STEPREG regVal = 0x403;
				WriteRegister( slot, HVVI_CONTROL_STATUS, regVal ); 	// Enable mode 1 measure.		(legacy)
			}
        }
        ShadowMeasureSetup(slot, pin, samples, period, measureMode, line);
    }
    else
        status = STISTATUS_ERROR;

    return status;
}
#undef	MEAS_SETUP

STISTATUS HvviMeasureStart(UINT slot, HVVI_CHANNEL_MODE measureMode )
{
	if ( is_PHX_Tester && ((measureMode == HVVI_MODE_VOLTAGE) || (measureMode == HVVI_MODE_CURRENT)) ) // is HVVIx ?
	{
		WriteRegister( slot, HVVI_CONTROL_STATUS,  0x0203 ); 		// Enable mode 1 measure.		(parallel ADC)	CPU trigger
	}
	return STISTATUS_OK;
}

STISTATUS HvviMeasureCurrent(UINT slot, UINT pin, double* results, int samples, double period)
{
#if 0
	printf( "\t\t ###### HvviMeasureCurrent( slot %3d, pin %3d )\n", slot, pin );
#endif
    HvviSetMeasure(slot, pin, HVVI_MODE_CURRENT, HVVI_RANGE_10V);
    STISTATUS status = HvviMeasureSetup(slot, pin, 0, HVVI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
    if (status == STISTATUS_OK)
	{
		if (is_PHX_Tester) // is HVVIx ?
		{
			status = HvviPinMeasureIntoFifo( slot );
			if (status == STISTATUS_OK)
			{
				status = HvviWaitForPinFifoCount (slot, pin, samples, 1.0);
				if (status == STISTATUS_OK)
				{
					status = HvviReadPinMeasured (slot, pin, results, samples);
				}
			}
		}
		else
		{
			status = HvviReadMeasured (slot, results, samples);
		}
	}
    return status;
}

double    HvviMeasureAverageCurrent(UINT slot, UINT pin, int samples, double period)
{
#if 0
	printf( "\t\t ###### HvviMeasureAverageCurrent( slot %3d, pin %3d )\n", slot, pin );
#endif
    double result = 0.0;
    HvviSetMeasure(slot, pin, HVVI_MODE_CURRENT, HVVI_RANGE_10V);
    STISTATUS status = HvviMeasureSetup(slot, pin, 0, HVVI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
    if (status == STISTATUS_OK)
	{
		if (is_PHX_Tester) // is HVVIx ?
		{
			status = HvviPinMeasureIntoFifo( slot );
			if (status == STISTATUS_OK)
			{
				status = HvviWaitForPinFifoCount (slot, pin, samples, 1.0);
				if (status == STISTATUS_OK)
				{
					result = HvviReadPinMeasuredAverage (slot, pin, samples);
				}
			}
		}
		else
		{
			result = HvviReadMeasuredAverage (slot, samples);
		}
	}
    return result;
}

STISTATUS HvviMeasureVoltage(UINT slot, UINT pin, double* results, HVVI_RANGES measureRange, int samples, double period)
{
#if 0
	printf( "\t\t ###### HvviMeasureVoltage( slot %3d, pin %3d )\n", slot, pin );
#endif
    HvviSetMeasure(slot, pin, HVVI_MODE_VOLTAGE, measureRange);
    STISTATUS status = HvviMeasureSetup(slot, pin, 0, HVVI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
    if (status == STISTATUS_OK)
	{
		if (is_PHX_Tester) // is HVVIx ?
		{
			status = HvviPinMeasureIntoFifo( slot );
			if (status == STISTATUS_OK)
			{
				status = HvviWaitForPinFifoCount (slot, pin, samples, 1.0);
				if (status == STISTATUS_OK)
				{
					status = HvviReadPinMeasured (slot, pin, results, samples);
				}
			}
		}
		else
		{
			status = HvviReadMeasured (slot, results, samples);
		}
	}
    return status;
}

double    HvviMeasureAverageVoltage(UINT slot, UINT pin, HVVI_RANGES measureRange, int samples, double period)
{
#if 0
	printf( "\t\t ###### HvviMeasureAverageVoltage( slot %3d, pin %3d )\n", slot, pin );
#endif
    double result = 0.0;
    HvviSetMeasure(slot, pin, HVVI_MODE_VOLTAGE, measureRange);
    STISTATUS status = HvviMeasureSetup(slot, pin, 0, HVVI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
    if (status == STISTATUS_OK)
	{
		if (is_PHX_Tester) // is HVVIx ?
		{
			status = HvviPinMeasureIntoFifo( slot );
			if (status == STISTATUS_OK)
			{
				status = HvviWaitForPinFifoCount (slot, pin, samples, 1.0);
				if (status == STISTATUS_OK)
				{
					result = HvviReadPinMeasuredAverage (slot, pin, samples);
				}
			}
		}
		else
		{
			result = HvviReadMeasuredAverage (slot, samples);
		}
	}
    return result;
}


STISTATUS HvviMeasureDifferential(UINT slot, UINT pinHi, UINT pinLo, double* results, HVVI_RANGES measureRange, int samples, double period)
{
    HvviSetMeasure(slot, pinHi, HVVI_MODE_DIFFERENTIAL, measureRange);
    STISTATUS status = HvviMeasureSetup(slot, pinHi, pinLo, HVVI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
    if (status == STISTATUS_OK)
	{
		status = HvviReadMeasured (slot, results, samples);
	}
    return status;
}

double HvviMeasureAverageDifferential(UINT slot, UINT pinHi, UINT pinLo, HVVI_RANGES measureRange, int samples, double period)
{
    double result = 0.0;
    HvviSetMeasure(slot, pinHi, HVVI_MODE_DIFFERENTIAL, measureRange);
    STISTATUS status = HvviMeasureSetup(slot, pinHi, pinLo, HVVI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
    if (status == STISTATUS_OK)
	{
		result = HvviReadMeasuredAverage (slot, samples);
	}
    return result;
}

double HvviMeasureRail (UINT slot, UINT pin, HVVI_CHANNEL_MODE meterMode, int samples, double period)
{   // Average
    double result = 0.0;
    HvviSetMeasure(slot, pin, meterMode, HVVI_RANGE_10V);
    STISTATUS status = HvviMeasureSetup(slot, pin, 0, HVVI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
    if (status == STISTATUS_OK)
	{
		result = HvviReadMeasuredAverage (slot, samples);
	}
    return result;
}

static UINT TagToPin (HVVI_MEASURE_TAG tag)
{
//---------------------------------------------------------------------------
// Measure Tag Format:  XDDDXPPP MMMRRRRR
// X = spare, P = pin, D = diff pin, M = measure mode, R = measure range.
//---------------------------------------------------------------------------
    return (tag & 0x0700) >> 8;
}

static UINT TagToPinDiff (HVVI_MEASURE_TAG tag)
{
    return (tag & 0x7000) >> 12;
}

static HVVI_CHANNEL_MODE TagToMode (HVVI_MEASURE_TAG tag)
{
    return (HVVI_CHANNEL_MODE) ((tag & 0x00E0) >> 5);
}

static HVVI_RANGES TagToRange (HVVI_MEASURE_TAG tag)
{
    return (HVVI_RANGES) (tag & 0x001F);
}

static double ScaleVoltageFifoValue (UINT slot, UINT pin, HVVI_RANGES range, STEPREG fifoValue)
{
    double result = INVALID_FLOAT;
        double gain = 1.0;
    double offset = 0.0;
    StiHvviCalibration* calibration = GetCalibration(slot);
    if (calibration)
	{
        if (HvviGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
        {
	        gain = calibration->GetMeasureGain(pin, range);
		    offset = calibration->GetMeasureOffset(pin, range);
        }
	}

#if 0
	printf( "\t #######  ScaleVoltageFifoValue : sl %4d  ch %3d  :: offset %8.6f  gain %7.4f\n",
			slot, pin, offset, gain );
#endif

    // Scale the data
    double unitsPerBit = ((HvviGetRangeFullScale(range, HVVI_FULL_SCALE_MAIN_MEASURE) * 2.0) / (double)0xFFFF);
    result = (short) fifoValue * unitsPerBit  * (-1.0); // ???
    result -= offset;
    result *= gain;
    return result;
}

static double ScaleCurrentFifoValue (UINT slot, UINT pin, HVVI_RANGES range, STEPREG fifoValue)
{
    double result = INVALID_FLOAT;
    double gain = 1.0;
    double offset = 0.0;
    StiHvviCalibration* calibration = GetCalibration(slot);
    if (calibration)
	{
        if (HvviGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
	    {
	        gain = calibration->GetMeasureGain(pin, range);
    		offset = calibration->GetMeasureOffset(pin, range);
	    }
	}

#if 0
	printf( "\t #######  ScaleCurrentFifoValue : sl %4d  ch %3d  :: offset %8.6f  gain %7.4f\n",
			slot, pin, offset, gain );
#endif

    // Scale the data
    double unitsPerBit = ((HvviGetRangeFullScale(range, HVVI_FULL_SCALE_MAIN_MEASURE) * 2.0) / (double)0xFFFF);
    result = (short) fifoValue * unitsPerBit * (-1.0); 
    result -= offset; // ????
    result *= gain;
    return result;
}

static double ScaleDifferentialFifoValue (UINT slot, UINT pinHi, UINT pinLo, HVVI_RANGES range, STEPREG fifoValue)
{
    double result = INVALID_FLOAT;
    double gainHi = 1.0;
    double offsetHi = 0.0;
    double gainLo = 1.0;
    double offsetLo = 0.0;
    StiHvviCalibration* calibration = GetCalibration(slot);
    if (calibration)
	{
        if (HvviGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
        {
	        gainHi   = calibration->GetMeasureGain  (pinHi, range);
		    offsetHi = calibration->GetMeasureOffset(pinHi, range);
	        gainLo   = calibration->GetMeasureGain  (pinLo, range);
		    offsetLo = calibration->GetMeasureOffset(pinLo, range);
	    }
	}

#if 0
	printf( "\t #######  ScaleDifferentialFifoValue : sl %4d  pinHi %3d  pinLo %3d  :: offsetHi %8.6f  gainHi %7.4f :: offsetLo %8.6f  gainLo %7.4f\n",
			slot, pinHi, pinLo, offsetHi, gainHi, offsetLo, gainLo );
#endif

    // Scale the data
    double unitsPerBit = ((HvviGetRangeFullScale(range, HVVI_FULL_SCALE_MAIN_MEASURE) * 2.0) / (double)0xFFFF);
    result = (short) fifoValue * unitsPerBit * (-1.0);  // ???
    result -= offsetHi;
	// result += offsetLo;
    result *= (gainHi + gainLo) / 2;
    return result;
}


static double ScaleRailFifoValue (UINT slot, UINT pin, HVVI_RANGES range, STEPREG fifoValue)
{
    // Scale the data
    double fullScale;
	if (is_PHX_Tester) // is HVVIx ?
		fullScale = 140.243;
	else // X-series
		fullScale = 141.0;
    double unitsPerBit = ((fullScale * 2.0) / (double)0xFFFF);
    double result = (short) fifoValue * unitsPerBit;
    return result;
}

static double ScaleFifoValue (UINT slot, UINT pin, UINT pinDiff, HVVI_CHANNEL_MODE mode, HVVI_RANGES range, STEPREG fifoValue)
{
    double result = INVALID_FLOAT;
    if (mode == HVVI_MODE_VOLTAGE)
        result = ScaleVoltageFifoValue (slot, pin, range, fifoValue);
    else if (mode == HVVI_MODE_CURRENT)
        result = ScaleCurrentFifoValue (slot, pin, range, fifoValue);
    else if (mode == HVVI_MODE_DIFFERENTIAL)
        result = ScaleDifferentialFifoValue (slot, pin, pinDiff, range, fifoValue);
    else if (mode == HVVI_MODE_POS_RAIL || mode == HVVI_MODE_NEG_RAIL)
        result = ScaleRailFifoValue (slot, pin, range, fifoValue);
    return result;
}

STISTATUS HvviReadMeasured(UINT slot, double* results, int samples)
{
#if 0
	printf( "\t\t ###### HvviReadMeasured( slot %3d )\n", slot );
#endif
    int idx;
    STISTATUS status = STISTATUS_ERROR;
    slot  = ValidHvviSlot  (slot);
    if (slot != INVALIDSLOT)
    {
        StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
        samples = ValidSamples (samples);
        if (testHeadBoard && samples == 0)
            samples = testHeadBoard->GetSetupSampleCount();
        STEPREG* rawResults = new STEPREG [samples];
        HvviReadMeasuredData (slot, rawResults, samples);
        if (testHeadBoard)
            for (idx = 0 ; idx < samples ; idx++)
            {
                HVVI_MEASURE_TAG tag = testHeadBoard->GetNextMeasureTag();
                if (tag != HVVI_INVALID_MEASURE_TAG)
                {
                    UINT pin = TagToPin (tag);
                    UINT pinDiff = TagToPinDiff (tag);
                    HVVI_CHANNEL_MODE mode = TagToMode (tag);
                    HVVI_RANGES range = TagToRange (tag);
                    results[idx] = ScaleFifoValue (slot, pin, pinDiff, mode, range, rawResults[idx]);
                    status = STISTATUS_OK;
                    ShadowMeasure(slot, pin, results[idx], range, mode, samples);
                }
                else
                {
                    TraceDriver ("Hvvi Measure Tag Error. (Reading empty FIFO ?)");
                }
            }
        delete [] rawResults;
    }
    return status;
}

STISTATUS HvviReadPinMeasured(UINT slot, UINT pin, double* results, int &samples) 
{
#if 0
	printf( "\t\t ####### HvviReadPinMeasured( slot %3d, pin %3d ) : requested %4d samples\n", slot, pin, samples );
#endif
    STISTATUS 	status = STISTATUS_ERROR;
    			slot  = ValidHvviSlot  (slot);
    UINT		chan  	= ValidHvviPin  (slot, pin);

    if ( (slot != INVALIDSLOT) && (chan != INVALIDPIN) )
    {
        samples = ValidSamples (samples);

		StiHvviCalibration *calibration = GetCalibration(slot);
		bool	calibrationOK = false;
		if (calibration)
		{
			if (HvviGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
			{
				calibrationOK = true;
			}
		}

		bool	firstData	= false;
		bool	syncData	= false;
		bool	lastData	= false;
		bool	rptSample	= false;
		int		validPoints	= 0;

		STEPREG	fifoSamples = 0;
		STEPREG	fifoMTag	= 0;
		STEPREG	fifoValue	= 0;

		HVVI_CHANNEL_MODE 	mode;
		HVVI_RANGES			range;

		ReadRegister (slot, PAR_MEAS_FIFO_SAMPLES + chan, &fifoSamples);
#if 0
		//	if ( fifoSamples != samples )
		{
			printf( "\t\t #######   Requested %4d samples : found %4d\n", samples, fifoSamples );
		}
#endif
		int idx;
		double 	gain   	  =    1.0;
		double 	offset 	  =    0.0;
		double 	fullScale = -102.0;
		int		prevMode  = 	0;
		for ( idx = 0; (idx < fifoSamples) && ! lastData; idx++ )
		{
			ReadRegister (slot, PAR_MEAS_FIFO_MTAG    + chan, &fifoMTag);
			firstData 	= ( fifoMTag & firstPoint );
			syncData 	= ( fifoMTag & syncTrigger );
			lastData 	= ( fifoMTag & lastPoint );
			rptSample 	= ( fifoMTag & rptSample );
			mode		= ( fifoMTag & mRangeRsltMask ) >= result10V ? HVVI_MODE_VOLTAGE : HVVI_MODE_CURRENT ;

#if 0
			if ( (validPoints == 0) && ! firstData )
			{
				printf( "\t\t ####### First data point in FIFO but not marked as firstData : %d %d\n", validPoints, firstData );
			}
#endif
			ReadRegister (slot, PAR_MEAS_FIFO_RESULT  + chan, &fifoValue);
			validPoints++;

			if ( (mode != prevMode) || (idx == 0) )
			{
			switch( fifoMTag & mRangeRsltMask )
			{
				case	result5uA	:	range = HVVI_RANGE_5UA;		fullScale	= -HVVI_MRANGE_5UA;		break;
				case	result50uA	:	range = HVVI_RANGE_50UA;	fullScale	= -HVVI_MRANGE_50UA;	break;
				case	result500uA	:	range = HVVI_RANGE_500UA;	fullScale	= -HVVI_MRANGE_500UA;	break;
				case	result5mA	:	range = HVVI_RANGE_5MA;		fullScale	= -HVVI_MRANGE_5MA;		break;
				case	result50mA	:	range = HVVI_RANGE_50MA;	fullScale	= -HVVI_MRANGE_50MA;	break;
				case	result500mA	:	range = HVVI_RANGE_500MA;	fullScale	= -HVVI_MRANGE_500MA;	break;

				case	result100V	:	range = HVVI_RANGE_100V;	fullScale 	= -HVVI_MRANGE_100V;	break;
				case	result50V	:	range = HVVI_RANGE_50V;		fullScale 	= -HVVI_MRANGE_50V;		break;
				case	result25V	:	range = HVVI_RANGE_25V;		fullScale 	= -HVVI_MRANGE_25V;		break;

				case	result10V	:	range = HVVI_RANGE_10V;		fullScale 	=  HVVI_MRANGE_10V;		break;
				case	result5V	:	range = HVVI_RANGE_5V;		fullScale 	=  HVVI_MRANGE_5V;		break;
				case	result2P5V	:	range = HVVI_RANGE_2P5V;	fullScale 	=  HVVI_MRANGE_2P5V;	break;

				default :	
                        TraceDriver ("Hvvi Average Measure Tag Error. (Bad tag found ?)");
						continue;		//	invalid tag found so on to next data point
			}

				if (calibrationOK)
				{
					if (mode == HVVI_MODE_VOLTAGE)
					{
						gain 	= calibration->GetMeasureGain  (chan, (int)( range + HVVI_RANGE_AUTO ) );
						offset 	= calibration->GetMeasureOffset(chan, (int)( range + HVVI_RANGE_AUTO ) );
					}
					else if (mode == HVVI_MODE_CURRENT)
					{
						gain 	= calibration->GetMeasureGain  (chan, range);
						offset 	= calibration->GetMeasureOffset(chan, range);
					}
				}
				prevMode = mode;
			}

			double unitsPerBit = fullScale * 2.0 / (double)0x0FFFF;
			results[ idx ] = ((((short)fifoValue) * unitsPerBit) - offset) * gain;

#if 0
						printf( "\t ######  slot %3d : chan %2d : range %3d  :: offset %12.6f   gain %12.6f\n", slot, chan, range, offset, gain ); 
#endif
//	#define	SHOW_DATA
#ifdef	SHOW_DATA
				printf( "\t\t\t #####  Point %4d :: Voltage : slot %3d pin %3d range %3d FS %4.1f :: fifo %09X <%05hX>  :: first %d last %d sync %d :: mTag %05X :: gain %12.8f  offset %12.8f :: value %8.6g V\n", 
						validPoints, slot, pin, range, fabs( fullScale ), (short)fifoValue, fifoValue, firstData, lastData, syncData, fifoMTag & mRangeRsltMask, gain, offset, ((short)fifoValue) * unitsPerBit );
#endif
#ifdef	SHOW_DATA
			printf( "\t\t\t #####  Point %4d :: Current : slot %3d pin %3d range %3d FS %4.1f :: fifo %09X <%05hX>  :: first %d last %d sync %d :: mTag %05X :: gain %12.8f  offset %12.8f :: value %8.6g uA\n", 
							validPoints, slot, pin, range, fabs( fullScale ) * 1.0e6, (short)fifoValue, fifoValue, firstData, lastData, syncData, fifoMTag & mRangeRsltMask, gain, offset, ((short)fifoValue) * unitsPerBit * 1.0e6 );
#endif
		}
#if 0
		if ( lastData && (validPoints != samples) )
		{
			printf( "\t\t ####### Found last data point in FIFO but valid points not equal to samples : %d / %d\n", validPoints, samples );
		}
#endif
		samples = validPoints;
	}
#ifdef	SHOW_DATA
	printf( "\n" );
#endif
    return status;
}

double HvviReadMeasuredAverage(UINT slot, int samples)
{
#if 0
	printf( "\t\t ###### HvviReadMeasuredAverage( slot %3d )\n", slot );
#endif
    int i;
    double value = INVALID_FLOAT;
    slot  = ValidHvviSlot  (slot);
    if (slot != INVALIDSLOT)
    {
        StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
        samples = ValidSamples (samples);
        if (testHeadBoard && samples == 0)
            samples = testHeadBoard->GetSetupSampleCount();
        STEPREG* rawResults = new STEPREG [samples];
        HvviReadMeasuredData (slot, rawResults, samples);
        if (testHeadBoard)
        {
            HVVI_MEASURE_TAG tag = testHeadBoard->GetNextMeasureTag();
            if (tag != HVVI_INVALID_MEASURE_TAG)
            {
                UINT pin = TagToPin (tag);
                UINT pinDiff = TagToPinDiff (tag);
                HVVI_CHANNEL_MODE mode = TagToMode (tag);
                HVVI_RANGES range = TagToRange (tag);
                int rawSum = 0;
                for (i = 0 ; i < samples ; i++)
                    rawSum += (short) rawResults[i];
                rawSum /= samples;
                value = ScaleFifoValue (slot, pin, pinDiff, mode, range, rawSum);
                ShadowMeasure(slot, pin, value, range, mode, samples);
                for (i = 1 ; i < samples ; i++)
                {
                    HVVI_MEASURE_TAG aTag = testHeadBoard->GetNextMeasureTag();
                    if (tag != aTag)
                        if (aTag == HVVI_INVALID_MEASURE_TAG)
                            TraceDriver ("Hvvi Average Measure Tag Error. (Reading empty FIFO ?)");
                        else
                            TraceDriver ("Hvvi Average Measure Tag Error. (Averaging different measure types ?)");
            }
            }
            else
            {
                TraceDriver ("Hvvi First Average Measure Tag Error. (Reading empty FIFO ?)");
            }
        }
        delete [] rawResults;
    }
    return value;
}

double HvviReadPinMeasuredAverage(UINT slot, UINT pin, int &samples)
{
#if 0
	printf( "\t\t ####### HvviReadPinMeasuredAverage( slot %3d, pin %3d ) : requested %4d samples\n", slot, pin, samples );
#endif
    			slot  	= ValidHvviSlot (slot);
    UINT		chan  	= ValidHvviPin  (slot, pin);
    double 		value 	= INVALID_FLOAT;
    if ( (slot != INVALIDSLOT) && (chan != INVALIDPIN) )
    {
        samples = ValidSamples (samples);

		StiHvviCalibration *calibration = GetCalibration(slot);
		bool	calibrationOK = false;
		if (calibration)
		{
			if (HvviGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
			{
				calibrationOK = true;
			}
		}

		double	measValue 	= 0.0;
		bool	firstData	= false;
		bool	syncData	= false;
		bool	lastData	= false;
		bool	rptSample	= false;
		int		validPoints	= 0;
				value 		= 0.0;

		STEPREG	fifoSamples = 0;
		STEPREG	fifoMTag	= 0;
		STEPREG	fifoValue	= 0;

        HVVI_CHANNEL_MODE 	mode;
        HVVI_RANGES			range;

		ReadRegister (slot, PAR_MEAS_FIFO_SAMPLES + chan, &fifoSamples);
#if 0
		//	if ( fifoSamples != samples )
		{
			printf( "\t\t #######   Requested %4d samples : found %4d\n", samples, fifoSamples );
		}
#endif
		int	idx;
		double 	gain   	  =    1.0;
		double 	offset 	  =    0.0;
		double 	fullScale = -102.0;
		int		prevMode  = 	0;
		for ( idx = 0; (idx < fifoSamples) && ! lastData; idx++ )
		{
			ReadRegister (slot, PAR_MEAS_FIFO_MTAG    + chan, &fifoMTag);
			firstData 	= ( fifoMTag & firstPoint );
			syncData 	= ( fifoMTag & syncTrigger );
			lastData 	= ( fifoMTag & lastPoint );
			rptSample 	= ( fifoMTag & rptSample );
			mode		= ( fifoMTag & mRangeRsltMask ) >= result10V ? HVVI_MODE_VOLTAGE : HVVI_MODE_CURRENT ;

#if 0
			if ( (validPoints == 0) && ! firstData )
			{
				printf( "\t\t ####### First data point in FIFO but not marked as firstData : %d %d\n", validPoints, firstData );
			}
#endif
			ReadRegister (slot, PAR_MEAS_FIFO_RESULT  + chan, &fifoValue);
			validPoints++;

			if ( (mode != prevMode) || (idx == 0) )
			{
			switch( fifoMTag & mRangeRsltMask )
			{
				case	result5uA	:	range = HVVI_RANGE_5UA;		fullScale	= -HVVI_MRANGE_5UA;		break;
				case	result50uA	:	range = HVVI_RANGE_50UA;	fullScale	= -HVVI_MRANGE_50UA;	break;
				case	result500uA	:	range = HVVI_RANGE_500UA;	fullScale	= -HVVI_MRANGE_500UA;	break;
				case	result5mA	:	range = HVVI_RANGE_5MA;		fullScale	= -HVVI_MRANGE_5MA;		break;
				case	result50mA	:	range = HVVI_RANGE_50MA;	fullScale	= -HVVI_MRANGE_50MA;	break;
				case	result500mA	:	range = HVVI_RANGE_500MA;	fullScale	= -HVVI_MRANGE_500MA;	break;

				case	result100V	:	range = HVVI_RANGE_100V;	fullScale 	= -HVVI_MRANGE_100V;	break;
				case	result50V	:	range = HVVI_RANGE_50V;		fullScale 	= -HVVI_MRANGE_50V;		break;
				case	result25V	:	range = HVVI_RANGE_25V;		fullScale 	= -HVVI_MRANGE_25V;		break;

				case	result10V	:	range = HVVI_RANGE_10V;		fullScale 	=  HVVI_MRANGE_10V;		break;
				case	result5V	:	range = HVVI_RANGE_5V;		fullScale 	=  HVVI_MRANGE_5V;		break;
				case	result2P5V	:	range = HVVI_RANGE_2P5V;	fullScale 	=  HVVI_MRANGE_2P5V;	break;

				default :	
                        TraceDriver ("Hvvi Average Measure Tag Error. (Bad tag found ?)");
						continue;		//	invalid tag found so on to next data point
			}

				if (calibrationOK)
				{
					if (mode == HVVI_MODE_VOLTAGE)
					{
						gain 	= calibration->GetMeasureGain  (chan, (int)( range + HVVI_RANGE_AUTO ) );
						offset 	= calibration->GetMeasureOffset(chan, (int)( range + HVVI_RANGE_AUTO ) );
					}
					else if (mode == HVVI_MODE_CURRENT)
					{
						gain 	= calibration->GetMeasureGain  (chan, range);
						offset 	= calibration->GetMeasureOffset(chan, range);
					}
				}
				prevMode = mode;
			}
			double unitsPerBit = fullScale * 2.0 / (double)0x0FFFF;
			measValue += ((((short)fifoValue) * unitsPerBit) - offset) * gain;

#if 0
			printf( "\t ######  slot %3d : chan %2d : range %3d  :: offset %12.6f   gain %12.6f\n", slot, chan, (int)( range + HVVI_RANGE_AUTO ), offset, gain ); 
#endif
#ifdef	SHOW_DATA
			printf( "\t\t\t #####  Point %4d :: Voltage : slot %3d pin %3d range %3d FS %4.1f :: fifo %09X <%05hX>  :: first %d last %d sync %d :: mTag %05X :: gain %12.8f  offset %12.8f :: value %8.6g V\n", 
						validPoints, slot, pin, range, fabs( fullScale ), (short)fifoValue, fifoValue, firstData, lastData, syncData, fifoMTag & mRangeRsltMask, gain, offset, ((short)fifoValue) * unitsPerBit );
#endif
#ifdef	SHOW_DATA
			printf( "\t\t\t #####  Point %4d :: Current : slot %3d pin %3d range %3d FS %4.1f :: fifo %09X <%05hX>  :: first %d last %d sync %d :: mTag %05X :: gain %12.8f  offset %12.8f :: value %8.6g uA\n", 
						validPoints, slot, pin, range, fabs( fullScale ) * 1.0e6, (short)fifoValue, fifoValue, firstData, lastData, syncData, fifoMTag & mRangeRsltMask, gain, offset, ((short)fifoValue) * unitsPerBit * 1.0e6 );
#endif
		}
		if ( validPoints > 0 )
		{
			value = measValue / validPoints;
		}
#if 0
		if ( lastData && (validPoints != samples) )
		{
			printf( "\t\t ####### Found last data point in FIFO but valid points not equal to samples : %d / %d\n", validPoints, samples );
		}
#endif
		samples = validPoints;
        ShadowMeasure(slot, pin, value, range, mode, samples);
    }
#ifdef	SHOW_DATA
	printf( "\n" );
#endif
    return value;
}

int HvviGetProgramedSamples (UINT slot, UINT pin)
{
    int average = 0;
    pin  = ValidHvviPin  (slot, pin);
    if (pin != INVALIDPIN)
    {
        StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
        if (testHeadBoard)
            average = testHeadBoard->GetShadow().GetMeasureSamples(pin);
    }
    return average;
}

#define GATEOFF_RANGE HVVI_RANGE_5MA

STISTATUS HvviGateOff (UINT slot, UINT pin, HVVI_GATEOFF_MODE mode, BOOL report) 
{
//--------------------------------------------------------------------------------
// Save the existing setup for the channel, and turn channel off.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHvviPin  (slot, pin);
    if (pin != INVALIDPIN)
    {
	    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
		if (testHeadBoard)
	    {
		    if (pin != INVALIDPIN && slot != INVALIDSLOT)
			{
                STEPREG reg = 0x0001 << pin;
                WriteRegister(slot, CPU_GATE_OFF, reg);
                if (mode != HVVI_GATEOFF_DEFAULT)
                {
                    STEPREG gateReg = 0x0003;
                    if (mode == HVVI_GATEOFF_HIGH_Z)
                        gateReg |= 0x0020;
                    WriteRegister(slot, GATEOFF_MODE_BASE + pin, gateReg);
                    STEPREG gateDac = 0x8000;
                    StiHvviCalibration* calibration = GetCalibration(slot);
                    if (calibration)
                        if (HvviGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
                            if (mode == HVVI_GATEOFF_LOW_Z)
                                gateDac = calibration->GetLowZOffset(pin, GATEOFF_RANGE);
                            else
                                gateDac = calibration->GetHighZOffset(pin, GATEOFF_RANGE);
                    WriteRegister (slot, PP_FORCE_GATE_DAC_BASE + (pin * 2), gateDac);
                    ShadowGateOffMode(slot, pin, mode);
                }
	            if (testHeadBoard->GetGated(pin) && report)
		        {
			        char message[512];
				    sprintf (message, LoadIDriverString(IDS_OVIDRIVER_TRACE27), slot, pin + 1);
					TraceDriver (message);
	                status = STISTATUS_ERROR;
		        }
                testHeadBoard->SetGated(pin, TRUE);
			}
	        else
		    {
			    TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE8));
				status = STISTATUS_ERROR;
	        }
		}
	    else
		{
			TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE30));
	        status = STISTATUS_ERROR;
		}
	}
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE31));
        status = STISTATUS_ERROR;
    }

    return status;
}


STISTATUS HvviGateOn (UINT slot, UINT pin, BOOL report) 
{
//--------------------------------------------------------------------------------
// Restore the saved channel's state from shadow.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHvviPin  (slot, pin);
    if (pin != INVALIDPIN)
    {
	    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
		if (testHeadBoard)
	    {
		    if (pin != INVALIDPIN && slot != INVALIDSLOT)
			{
                STEPREG reg = 0x0001 << pin;
                WriteRegister(slot, CPU_GATE_ON, reg);
				if (! testHeadBoard->GetGated(pin) && report)
	            {
		            char message[512];
			        sprintf (message, LoadIDriverString(IDS_OVIDRIVER_TRACE28), slot, pin + 1);
				    TraceDriver (message);
					status = STISTATUS_ERROR;
	            }
                testHeadBoard->SetGated(pin, FALSE);
		    }
			else
	        {
	            TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE8));
		        status = STISTATUS_ERROR;
		    }
	    }
		else
	    {
		    TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE29));
			status = STISTATUS_ERROR;
	    }
	}
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE32));
        status = STISTATUS_ERROR;
    }

    return status;
}

	
BOOL HvviIsGatedOn (UINT slot, UINT pin)
{
    BOOL gated = TRUE;
    pin  = ValidHvviPin  (slot, pin);
    if (pin != INVALIDPIN)
	{
	    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
	    if (testHeadBoard)
		    gated = ! testHeadBoard->GetGated (pin);
	}
    return gated;
}

STISTATUS HvviConnectLocalGroundSense (UINT slot, HVVI_RELAY_COMMAND command)
{
    STISTATUS status = STISTATUS_OK;
    slot = ValidHvviSlot (slot);
    if (slot != INVALIDSLOT)
    {
        if (command == HVVI_RELAY_OPEN)
            SetBits  (slot, RELAY_CAL_MOD, 0x0090);
        else
            ClearBits(slot, RELAY_CAL_MOD, 0x0090);
        ShadowGSRelays(slot, command);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        status = STISTATUS_ERROR;
    }
    return status;
}

static STEPREG relayMask[HVVI_RELAY_OUTPUT] = 
{   0x0001,         //	HVVI_RELAY_FORCE
    0x0100,         //	HVVI_RELAY_SENSE       
    0x0100,         //	HVVI_RELAY_CALIBRATION 
};
	
STISTATUS HvviSetRelays(UINT slot, UINT pin, HVVI_RELAY_COMMAND command, HVVI_RELAY_SET set)
{
	if (set == HVVI_RELAY_OUTPUT)
    {
        HvviSetRelays (slot, pin, command, HVVI_RELAY_FORCE);
        return HvviSetRelays (slot, pin, command, HVVI_RELAY_SENSE);
    }
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHvviPin  (slot, pin);

    if (pin != INVALIDPIN && set < HVVI_RELAY_OUTPUT)
    {
        UINT pinMask = relayMask[set];
        STEPREG controlRegisterValue = 0xFFFF;
        pinMask <<= pin;
        if (set == HVVI_RELAY_CALIBRATION)
            controlRegisterValue = GetShadowedRegister(slot, RELAY_CAL_MOD);
        else
            controlRegisterValue = GetShadowedRegister(slot, RELAY_FORCE_SENSE);

        if (command == HVVI_RELAY_OPEN)
            controlRegisterValue |=   pinMask;
        else if (command == HVVI_RELAY_CLOSE)
            controlRegisterValue &=  ~pinMask;

        if (set == HVVI_RELAY_CALIBRATION)
            WriteRegister (slot, RELAY_CAL_MOD, controlRegisterValue);
        else
            WriteRegister (slot, RELAY_FORCE_SENSE, controlRegisterValue);
        ShadowRelay(slot, pin, set, command);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        status = STISTATUS_ERROR;
    }
    return status;
}

// SPR89767 - JACK
//#define MAX_HVVI_PARALLEL 32
static BOOL HvviConnectStage1(UINT* slot, UINT* pin, UINT pinCount, HVVI_SWITCH_MODE switchMode, BOOL* gateFlags)
{
    UINT i;
    BOOL gateDelay = FALSE;
    // Stage 1 Gate off
    for (i = 0 ; i < pinCount ; i++)
    {
        gateFlags[i] = HvviIsGatedOn(slot[i], pin[i] + 1);
        if (switchMode == HVVI_GATE_SWITCH && gateFlags[i])
        {
            HvviGateOff(slot[i], pin[i] + 1, HVVI_GATEOFF_DEFAULT, FALSE);
            gateDelay = TRUE;
        }
    }
    return gateDelay;
}

static void HvviConnectStage2(UINT* slot, UINT* pin, UINT pinCount, HVVI_CONNECTION_MODE mode)
{
    UINT i;
    // Stage 2 Force relay
    for (i = 0 ; i < pinCount ; i++)
    {
        STEPREG relays = GetShadowedRegister(slot[i], RELAY_FORCE_SENSE);
        switch (mode)
        {
        case HVVI_LOCAL:
            relays &= ~ (relayMask[HVVI_RELAY_FORCE] << pin[i]);
            relays |=   (relayMask[HVVI_RELAY_SENSE] << pin[i]);
            ShadowRelay(slot[i], pin[i], HVVI_RELAY_FORCE, HVVI_RELAY_CLOSE);
            ShadowRelay(slot[i], pin[i], HVVI_RELAY_SENSE, HVVI_RELAY_OPEN);
            break;
        case HVVI_REMOTE:
            relays &= ~ (relayMask[HVVI_RELAY_FORCE] << pin[i]);
            relays &= ~ (relayMask[HVVI_RELAY_SENSE] << pin[i]);
            ShadowRelay(slot[i], pin[i], HVVI_RELAY_FORCE, HVVI_RELAY_CLOSE);
            ShadowRelay(slot[i], pin[i], HVVI_RELAY_SENSE, HVVI_RELAY_CLOSE);
            break;
        case HVVI_VM:
            relays |=   (relayMask[HVVI_RELAY_FORCE] << pin[i]);
            relays &= ~ (relayMask[HVVI_RELAY_SENSE] << pin[i]);
            ShadowRelay(slot[i], pin[i], HVVI_RELAY_FORCE, HVVI_RELAY_OPEN);
            ShadowRelay(slot[i], pin[i], HVVI_RELAY_SENSE, HVVI_RELAY_CLOSE);
            break;
        }
        WriteRegister (slot[i], RELAY_FORCE_SENSE, relays);
    }
}

static void HvviConnectStage3(UINT* slot, UINT* pin, UINT pinCount, HVVI_CONNECTION_MODE mode, HVVI_SWITCH_MODE switchMode, BOOL* gateFlags)
{
    UINT i;
    // Stage 3 Gate on
    for (i = 0 ; i < pinCount ; i++)
    {
        if (switchMode == HVVI_GATE_SWITCH && gateFlags[i])
            HvviGateOn(slot[i], pin[i] + 1, FALSE);
        ShadowConnection (slot[i], pin[i], mode, switchMode);
    }
}

STISTATUS HvviConnectP(UINT* slot, UINT* pinIn, UINT pinCount, HVVI_CONNECTION_MODE mode, HVVI_SWITCH_MODE switchMode)
{
    UINT i;
    STISTATUS status = STISTATUS_OK;
    if (mode == HVVI_DISCONNECTED)
        return HvviDisconnectP(slot, pinIn, pinCount);
// SPR89767 - JACK
//    if (pinCount > MAX_HVVI_PARALLEL)
//        return STISTATUS_ERROR;
//    UINT pin[MAX_HVVI_PARALLEL];

// SPR89767 - JACK
	if (!slot || !pinIn || !pinCount || mode > HVVI_VM)
	{
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
		return STISTATUS_ERROR;
	}

// SPR89767 - JACK
	UINT * pin = new UINT[pinCount];

    for (i = 0 ; i < pinCount ; i++)
        pin[i]  = ValidHvviPin  (slot[i], pinIn[i]);
    for (i = 0 ; i < pinCount ; i++)
        if (pin[i] == INVALIDPIN)
        {
            TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
// SPR89767 - JACK
			delete [] pin;
            return STISTATUS_ERROR;
        }
// SPR89767 - JACK
// We need to verify it before allocating memory
//    if (pinCount > 0 && mode <= HVVI_VM)
//    {
        // Stage 1 Gate off
// SPR89767 - JACK
//        BOOL gateFlags[MAX_HVVI_PARALLEL];
		BOOL * gateFlags = new BOOL[pinCount];
        BOOL gateDelay = HvviConnectStage1(slot, pin, pinCount, switchMode, gateFlags);
        // Stage 2 Force/Sense relays
        if (switchMode == HVVI_GATE_SWITCH && gateDelay)
            WaitWithSlotWrite (GetHotSwitchDelay (slot[0], pin[0]), slot[0]);
        HvviConnectStage2(slot, pin, pinCount, mode);
        // Stage 3 Gate on
        if (switchMode == HVVI_GATE_SWITCH && gateDelay)
            WaitWithSlotWrite (1000, slot[0]);     // For relay close
        HvviConnectStage3(slot, pin, pinCount, mode, switchMode, gateFlags);
// SPR89767 - JACK
		delete [] gateFlags;
// SPR89767 - JACK
//    }
//    else
//    {
//        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
//        status = STISTATUS_ERROR;
//    }

// SPR89767 - JACK
	delete [] pin;

    return status;
}

STISTATUS HvviConnect(UINT slot, UINT pin, HVVI_CONNECTION_MODE mode, HVVI_SWITCH_MODE switchMode)
{
    STISTATUS status = STISTATUS_OK;
    if (mode == HVVI_DISCONNECTED)
        return HvviDisconnect(slot, pin);

    pin  = ValidHvviPin  (slot, pin);

    if (pin != INVALIDPIN && mode <= HVVI_VM)
    {
        // Stage 1 Gate off
        BOOL gatedOn = HvviIsGatedOn(slot, pin + 1);
        if (switchMode == HVVI_GATE_SWITCH && gatedOn)
            HvviGateOff(slot, pin + 1, HVVI_GATEOFF_DEFAULT, FALSE);
        // Stage 2 Force/Sense relays
        if (switchMode == HVVI_GATE_SWITCH && gatedOn)
            WaitWithSlotWrite (GetHotSwitchDelay (slot, pin), slot);
        STEPREG relays = GetShadowedRegister(slot, RELAY_FORCE_SENSE);
        switch (mode)
        {
        case HVVI_LOCAL:
            relays &= ~ (relayMask[HVVI_RELAY_FORCE] << pin);
            relays |=   (relayMask[HVVI_RELAY_SENSE] << pin);
            ShadowRelay(slot, pin, HVVI_RELAY_FORCE, HVVI_RELAY_CLOSE);
            ShadowRelay(slot, pin, HVVI_RELAY_SENSE, HVVI_RELAY_OPEN);
            break;
        case HVVI_REMOTE:
            relays &= ~ (relayMask[HVVI_RELAY_FORCE] << pin);
            relays &= ~ (relayMask[HVVI_RELAY_SENSE] << pin);
            ShadowRelay(slot, pin, HVVI_RELAY_FORCE, HVVI_RELAY_CLOSE);
            ShadowRelay(slot, pin, HVVI_RELAY_SENSE, HVVI_RELAY_CLOSE);
            break;
        case HVVI_VM:
            relays |=   (relayMask[HVVI_RELAY_FORCE] << pin);
            relays &= ~ (relayMask[HVVI_RELAY_SENSE] << pin);
            ShadowRelay(slot, pin, HVVI_RELAY_FORCE, HVVI_RELAY_OPEN);
            ShadowRelay(slot, pin, HVVI_RELAY_SENSE, HVVI_RELAY_CLOSE);
            break;
        }
        WriteRegister (slot, RELAY_FORCE_SENSE, relays);
        // Stage 3 Gate On
        if (switchMode == HVVI_GATE_SWITCH && gatedOn)
        {
            WaitWithSlotWrite (1000, slot);     // For relay close
            HvviGateOn(slot, pin + 1, FALSE);
        }
        ShadowConnection (slot, pin, mode, switchMode);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        status = STISTATUS_ERROR;
    }
    return status;
}

static BOOL HvviDisconnectStage1(UINT* slot, UINT* pin, UINT pinCount, BOOL* gateFlags)
{
    UINT i;
    BOOL wasGatedOn = FALSE;
    HVVI_SWITCH_MODE switchMode = HVVI_GATE_SWITCH;
    // Stage 1 Gate off
    for (i = 0 ; i < pinCount ; i++)
    {
        gateFlags[i] = HvviIsGatedOn(slot[i], pin[i] + 1);
        StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot[i]);
        if (testHeadBoard)
            switchMode = testHeadBoard->GetShadow().GetSwitchMode (pin[i]);
        if (switchMode == HVVI_GATE_SWITCH && gateFlags[i])
        {
            HvviGateOff(slot[i], pin[i] + 1, HVVI_GATEOFF_DEFAULT, FALSE);
            wasGatedOn = TRUE;
        }
    }
    return wasGatedOn;
}

static void HvviDisconnectStage2(UINT* slot, UINT* pin, UINT pinCount)
{
    UINT i;
    // Stage 2 relays
    for (i = 0 ; i < pinCount ; i++)
    {
        STEPREG relays = GetShadowedRegister(slot[i], RELAY_FORCE_SENSE);
        relays |= ((relayMask[HVVI_RELAY_FORCE] + relayMask[HVVI_RELAY_SENSE])<< pin[i]);
        WriteRegister (slot[i], RELAY_FORCE_SENSE, relays);
        ShadowRelay(slot[i], pin[i], HVVI_RELAY_FORCE, HVVI_RELAY_OPEN);
        ShadowRelay(slot[i], pin[i], HVVI_RELAY_SENSE, HVVI_RELAY_OPEN);
    }
}

static void HvviDisconnectStage3(UINT* slot, UINT* pin, UINT pinCount, BOOL* gateFlags)
{
    UINT i;
    // Stage 3 Gate on
    HVVI_SWITCH_MODE switchMode = HVVI_GATE_SWITCH;
    for (i = 0 ; i < pinCount ; i++)
    {
        StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot[i]);
        if (testHeadBoard)
            switchMode = testHeadBoard->GetShadow().GetSwitchMode (pin[i]);
        if (switchMode == HVVI_GATE_SWITCH && gateFlags[i])
            HvviGateOn(slot[i], pin[i] + 1, FALSE);
        ShadowConnection(slot[i], pin[i], HVVI_DISCONNECTED, HVVI_GATE_SWITCH);
    }
}

STISTATUS HvviDisconnectP(UINT* slot, UINT* pinIn, UINT pinCount)
{
    UINT i;
    STISTATUS status = STISTATUS_OK;
// SPR89767 - JACK
//    if (pinCount > MAX_HVVI_PARALLEL)
//        return STISTATUS_ERROR;
//    UINT pin[MAX_HVVI_PARALLEL];

// SPR89767 - JACK
	if (!slot || !pinIn || !pinCount)
	{
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
		return STISTATUS_ERROR;
	}

	UINT * pin = new UINT[pinCount];

	for (i = 0 ; i < pinCount ; i++)
        pin[i]  = ValidHvviPin  (slot[i], pinIn[i]);
    for (i = 0 ; i < pinCount ; i++)
        if (pin[i] == INVALIDPIN)
        {
            TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
// SPR89767 - JACK
			delete [] pin;
            return STISTATUS_ERROR;
        }

// SPR89767 - JACK
// We need to verify it before allocating memory
//    if (pinCount > 0)
//    {
        // Stage 1 Gate off
// SPR89767 - JACK
//        BOOL gateFlags[MAX_HVVI_PARALLEL];
		BOOL * gateFlags = new BOOL[pinCount];
        BOOL gateDelay = HvviDisconnectStage1(slot, pin, pinCount, gateFlags);
        // Stage 2 relays
        if (gateDelay)
            WaitWithSlotWrite (GetHotSwitchDelay (slot[0], pin[0]), slot[0]);
        HvviDisconnectStage2(slot, pin, pinCount);
        // Stage 3 Gate on
        if (gateDelay)
            WaitWithSlotWrite (1000, slot[0]);
        HvviDisconnectStage3(slot, pin, pinCount, gateFlags);
// SPR89767 - JACK
		delete [] gateFlags;
// SPR89767 - JACK
//    }
//    else
//    {
//        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
//        status = STISTATUS_ERROR;
//    }

// SPR89767 - JACK
	delete [] pin;
    return status;
}

STISTATUS HvviDisconnect(UINT slot, UINT pin)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHvviPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        // Stage 1 Gate off
        BOOL gatedOn = HvviIsGatedOn(slot, pin + 1);
        HVVI_SWITCH_MODE switchMode = HVVI_GATE_SWITCH;
        StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
        if (testHeadBoard)
            switchMode = testHeadBoard->GetShadow().GetSwitchMode (pin);
        if (switchMode == HVVI_GATE_SWITCH && gatedOn)
            HvviGateOff(slot, pin + 1, HVVI_GATEOFF_DEFAULT, FALSE);
        // Stage 2 relays
        if (switchMode == HVVI_GATE_SWITCH && gatedOn)
            WaitWithSlotWrite (GetHotSwitchDelay (slot, pin), slot);
        STEPREG relays = GetShadowedRegister(slot, RELAY_FORCE_SENSE);
        relays |= ((relayMask[HVVI_RELAY_FORCE] + relayMask[HVVI_RELAY_SENSE])<< pin);
        WriteRegister (slot, RELAY_FORCE_SENSE, relays);
        ShadowRelay(slot, pin, HVVI_RELAY_FORCE, HVVI_RELAY_OPEN);
        ShadowRelay(slot, pin, HVVI_RELAY_SENSE, HVVI_RELAY_OPEN);
        // Stage 3 Gate on
        if (switchMode == HVVI_GATE_SWITCH && gatedOn)
        {
            WaitWithSlotWrite (1000, slot);     // For relay close
            HvviGateOn(slot, pin + 1, FALSE);
        }
        ShadowConnection(slot, pin, HVVI_DISCONNECTED, HVVI_GATE_SWITCH);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        status = STISTATUS_ERROR;
    }
    return status;
}

static STEPREG modRelayMask[4] =
{
    0x0002, 0x0008, 0x0004, 0x0001
};

STISTATUS HvviSetModulationRelay(UINT slot, HVVI_RELAY_COMMAND command, HVVI_MOD_RELAY relay)
{
    STISTATUS status = STISTATUS_OK;
    slot  = ValidHvviSlot  (slot);

    if (slot != INVALIDSLOT)
    {
        if (command == HVVI_RELAY_OPEN)
            SetBits  (slot, RELAY_CAL_MOD, modRelayMask[relay]);
        else
            ClearBits(slot, RELAY_CAL_MOD, modRelayMask[relay]);
        ShadowModRelay(slot, relay, command);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS HvviConnectModulationIncomplete(UINT slot, UINT pin, HVVI_MODULATION_SOURCE_INCOMPLETE source, HVVI_MODULATION mode)
{
//--------------------------------------------------------------------------------
// Connect analog bus and modulation.
//--------------------------------------------------------------------------------
    if (source == HVVI_MOD_DISC)
        return HvviDisconnectModulation(slot, pin);

    STISTATUS status = STISTATUS_OK;
    pin  = ValidHvviPin (slot, pin);

    if (pin != INVALIDPIN)
    {
        if (source == HVVI_MOD_DUT)
        {
            HvviSetModulationRelay(slot, HVVI_RELAY_CLOSE, HVVI_RELAY_MOD_DUT);
            HvviSetModulationRelay(slot, HVVI_RELAY_OPEN, HVVI_RELAY_MOD_DGS);
        	PhxXAdapterUtils::controlXAdapterAbusRelays(slot, false, false, false, false); // open all Analog bus relays
        }
        else if (source == HVVI_MOD_ABUS3)
        {
          HvviSetModulationRelay(slot, HVVI_RELAY_CLOSE, HVVI_RELAY_MOD_ANA3);
          HvviSetModulationRelay(slot, HVVI_RELAY_OPEN, HVVI_RELAY_MOD_ANA4);
        	PhxXAdapterUtils::controlXAdapterAbusRelays(slot, false, false, true, false); // close KB9: BAB3, open KB8: BAB4
        } 

        //Added by Mike Collins /14/03/2013 for Hvvi Checker. This is not an option for UNISON and will never be executed in UNISON
        else if (source == HVVI_MOD_ABUS4)
        {
            HvviSetModulationRelay(slot, HVVI_RELAY_CLOSE, HVVI_RELAY_MOD_ANA4);
        	PhxXAdapterUtils::controlXAdapterAbusRelays(slot, false, false, false, true); // close KB8: BAB4, open KB9: BAB3
        } 

        STEPREG rangeReg = GetShadowedRegister(slot, RANGE_BASE + pin);
        rangeReg &= 0xFFF0;
        rangeReg |= rangeList[12 + mode].registerMask;
        WriteRegister(slot, RANGE_BASE + pin, rangeReg);
		WaitWithSlotWrite(5, slot);										//	needs min 1.8 us to complete
        ShadowRange(slot, pin, (HVVI_RANGES) (+HVVI_RANGE_100V + mode), HVVI_MODE_VOLTAGE);
//      ShadowModulation(slot, pin, source, mode);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE10));
        status = STISTATUS_ERROR;
    }
 
    return status;
}

STISTATUS HvviConnectModulation(UINT slot, UINT pin, HVVI_MODULATION_SOURCE source, HVVI_MODULATION mode)
{
//--------------------------------------------------------------------------------
// Connect analog bus and modulation.
//--------------------------------------------------------------------------------
    if (source == HVVI_MODULATION_DISC)
        return HvviDisconnectModulation(slot, pin);

    STISTATUS status = STISTATUS_OK;
    pin  = ValidHvviPin (slot, pin);

    if (pin != INVALIDPIN)
    {
        if (source == HVVI_MODULATION_DUT)
        {
            HvviSetModulationRelay(slot, HVVI_RELAY_CLOSE, HVVI_RELAY_MOD_DUT);
            HvviSetModulationRelay(slot, HVVI_RELAY_CLOSE, HVVI_RELAY_MOD_DGS);
        	PhxXAdapterUtils::controlXAdapterAbusRelays(slot, false, false, false, false); // open all Analog bus relays
        }
        else if (source == HVVI_MODULATION_ABUS)
        {
            HvviSetModulationRelay(slot, HVVI_RELAY_CLOSE, HVVI_RELAY_MOD_ANA3);
            HvviSetModulationRelay(slot, HVVI_RELAY_CLOSE, HVVI_RELAY_MOD_ANA4);
        	PhxXAdapterUtils::controlXAdapterAbusRelays(slot, false, false, true, true); // close KB9: BAB3, KB8: BAB4
        }
        STEPREG rangeReg = GetShadowedRegister(slot, RANGE_BASE + pin);
        rangeReg &= 0xFFF0;
        rangeReg |= (rangeList[12 + mode].registerMask);
        WriteRegister(slot, RANGE_BASE + pin, rangeReg);
		WaitWithSlotWrite(5, slot);										//	needs min 1.8 us to complete
        ShadowRange(slot, pin, (HVVI_RANGES) (+HVVI_RANGE_100V + mode), HVVI_MODE_VOLTAGE);
        ShadowModulation(slot, pin, source, mode);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE10));
        status = STISTATUS_ERROR;
    }
 
    return status;
}

STISTATUS HvviDisconnectModulation(UINT slot, UINT pin)
{
//--------------------------------------------------------------------------------
// Disconnect modulation.  
// If no other channels are using modulation.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHvviPin (slot, pin);

    if (pin != INVALIDPIN)
    {
        int i;
        for (i = 0 ; i <= HVVI_RELAY_MOD_ANA4 ; i++)
            ShadowModRelay(slot, (HVVI_MOD_RELAY)i, HVVI_RELAY_OPEN);
        SetBits (slot, RELAY_CAL_MOD, 0x000F);
        ShadowModulation(slot, pin, HVVI_MODULATION_DISC, HVVI_MOD_100V_NORMAL);
        STEPREG rangeReg = GetShadowedRegister(slot, RANGE_BASE + pin);
        rangeReg &= 0xFFF0;
        rangeReg |= 0x0003;
        WriteRegister(slot, RANGE_BASE + pin, rangeReg);
		WaitWithSlotWrite(5, slot);										//	needs min 1.8 us to complete
        ShadowRange(slot, pin, HVVI_RANGE_10V, HVVI_MODE_VOLTAGE);
    	PhxXAdapterUtils::controlXAdapterAbusRelays(slot, false, false, false, false); // open all Analog bus relays
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE10));
        status = STISTATUS_ERROR;
    }
 
    return status;
}

STISTATUS HvviPulseSetup(UINT slot, UINT pin, double gateOnTime, 
                         HVVI_GATE_SOURCE source, HVVI_GATE_TRIG_MODE mode, SYNCBUS_LINE line)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHvviPin (slot, pin);
    UINT timeCount = (UINT) (gateOnTime * 33000000.0);    // 33 MHz per tick. 

    if (pin != INVALIDPIN && timeCount < 0x00800000 && timeCount != 0x00000000)
    {
        STEPREG timeLo = timeCount;
        WriteRegister (slot, GATE_TIME, timeLo);
        STEPREG timeHi = timeCount >> 16;
        ShadowGateTime   (slot, gateOnTime);
        WriteRegister (slot, GATE_TIME + 1, timeHi);

        STEPREG gateControl = GetShadowedRegister (slot, GATE_CONTROL);
        gateControl &= 0xFF00;  // Preserve other channels assuming they pulse the same.
        gateControl |= line;
        if (source == HVVI_SYNCBUS)
			gateControl |= (0x0100 << pin);
        if (mode == HVVI_LEVEL)
        {
            TraceIDriver("PulseSetup():  Level mode not supported.", TH_SLOT_HVVI);
            gateControl |= 0x0008;
            status = STISTATUS_ERROR;
        }
        ShadowGateControl(slot, source, mode, line);
        WriteRegister (slot, GATE_CONTROL, gateControl);
    } 
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE10));
        status = STISTATUS_ERROR;
    }
    return status;
}


static HVVI_GATEOFF_MODE GetGateOffMode (UINT slot, UINT pin)
{
    HVVI_GATEOFF_MODE gateOffMode = HVVI_GATEOFF_DEFAULT;
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard(slot);
    if (testHeadBoard)
        gateOffMode = testHeadBoard->GetShadow().GetGateOffMode(pin);
    return gateOffMode;
}

STISTATUS HvviWaitForPulseReady (UINT slot, UINT pin)
{
    char msg[256];
    STISTATUS status = STISTATUS_OK;
    pin = ValidHvviPin (slot, pin);
    if (pin != INVALIDPIN)
    {
    	BOOL testHeadPresent = ! IsHWEmulating ();
	    if (testHeadPresent)
    	{
            STEPREG readStatus;
            int watchDogCount = 430000; // About 2 Seconds with NT release build.
	        ReadRegister (slot, WATCHDOG_STATE_BASE + pin, &readStatus);
		    while ((readStatus & 0x001E) && watchDogCount)
            {
			    ReadRegister (slot, WATCHDOG_STATE_BASE + pin, &readStatus);
                watchDogCount--;
            }
            if (watchDogCount == 0)
            {
                sprintf (msg, "Timeout while waiting for Pulse Ready, slot %d, channel %d.", slot, pin + 1);
                TraceDriver(msg);
            }
    	}

        HVVI_GATE_ALARM_STATE alarm = HvviGateAlarms(slot, pin + 1);
        if (alarm)
        {
            STEPREG reg = 0x0001 << pin;
            WriteRegister(slot, WATCHDOG_RESET, reg);
            if (alarm == HVVI_ALARM_GATE || alarm == HVVI_ALARM_GATE_BOTH)
            {
                sprintf (msg, "Gate alarm cleared in after Pulse Ready, slot %d, channel %d.", slot, pin + 1);
                TraceDriver(msg);
            }
            if (alarm == HVVI_ALARM_DUTY || alarm == HVVI_ALARM_GATE_BOTH)
            {
                sprintf (msg, "Duty cycle alarm cleared in after Pulse Ready, slot %d, channel %d.", slot, pin + 1);
                TraceDriver(msg);
            }
            if (alarm != HVVI_ALARM_OK)
                HvviGateOff (slot, pin + 1, GetGateOffMode (slot, pin) , FALSE);
        }
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE15));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS HvviIsPulseReady (UINT slot, UINT pin, bool & isReady)
{
    char msg[256];
    STISTATUS status = STISTATUS_OK;
    pin = ValidHvviPin (slot, pin);
    isReady = false;
    if (pin != INVALIDPIN)
    {
    	BOOL testHeadPresent = ! IsHWEmulating ();
        if (testHeadPresent)
    	{
            STEPREG readStatus;
	    ReadRegister (slot, WATCHDOG_STATE_BASE + pin, &readStatus);
            isReady = !(readStatus & 0x001E);
    	}

        HVVI_GATE_ALARM_STATE alarm = HvviGateAlarms(slot, pin + 1);
        if (alarm)
        {
            STEPREG reg = 0x0001 << pin;
            WriteRegister(slot, WATCHDOG_RESET, reg);
            if (alarm == HVVI_ALARM_GATE || alarm == HVVI_ALARM_GATE_BOTH)
            {
                sprintf (msg, "Gate alarm cleared in after Pulse Ready, slot %d, channel %d.", slot, pin + 1);
                TraceDriver(msg);
            }
            if (alarm == HVVI_ALARM_DUTY || alarm == HVVI_ALARM_GATE_BOTH)
            {
                sprintf (msg, "Duty cycle alarm cleared in after Pulse Ready, slot %d, channel %d.", slot, pin + 1);
                TraceDriver(msg);
            }
            if (alarm != HVVI_ALARM_OK)
                HvviGateOff (slot, pin + 1, GetGateOffMode (slot, pin) , FALSE);
        }
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE15));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS HvviCreatePulse(UINT* slots, UINT* pins, UINT pinCount, HvviChannelState& pulseState)
{
    STISTATUS status = STISTATUS_OK;
    UINT i;
    for (i = 0 ; i < pinCount ; i++)
    {
        UINT slot = slots[i];
        UINT pin  = pins [i];
        pin = ValidHvviPin (slot, pin);
        if (slot != INVALIDSLOT)
        {   // Record pulse sequence.
            if (HvviIsGatedOn(slot, pin + 1))
            {
                TraceDriver ("All channels must be gated off in order to create a pulse.");
                status = STISTATUS_ERROR;
            }
            if (pulseState.pulsePeriod == INVALID_FLOAT)
            {
                TraceDriver ("Pulse Period has not been entered.");
                status = STISTATUS_ERROR;
            }
            if (pulseState.pulsePeriod < 0.0)
            {
                TraceDriver ("Pulse Period cannot be negative.");
                status = STISTATUS_ERROR;
            }
            if (pulseState.maxPulsePeriod != INVALID_FLOAT)
                if (pulseState.pulsePeriod > pulseState.maxPulsePeriod)
                {
                    TraceDriver ("Pulse Period is greater than the maximum possible pulse.");
                    status = STISTATUS_ERROR;
                }
        }
        else
            status = STISTATUS_ERROR;
    }
//  if (status == STISTATUS_OK)
    if (status == STISTATUS_OK && !is_sim) //~~~
    {   // Record Sequence.
        SeqStartRecording (NULL);
        for (i = 0 ; i < pinCount ; i++)
        {
            UINT slot = slots[i];
            UINT pin  = pins [i];
            HvviGateOn(slot, pin, FALSE);
        }
        WaitWithSlotWrite ((UINT) (pulseState.pulsePeriod * 1000000.0), slots[0]);
        for (i = 0 ; i < pinCount ; i++)
        {
            UINT slot = slots[i];
            UINT pin  = pins [i];
            HvviGateOff(slot, pin, pulseState.gateOffMode, FALSE);
        }
        UINT handle = SeqEndRecording();
        SeqStartHandle(handle);
        SeqFastWaitFor(10.0);
        SeqDeleteHandle(handle);
    }
    return status;
}

STISTATUS HvviClearClampAlarms(UINT slot)
{
    STISTATUS status = STISTATUS_OK;
    slot = ValidHvviSlot (slot);
    if (slot != INVALIDSLOT)
    {
        WriteRegister (slot, HVVI_CONTROL_STATUS, 0x0803);
        WriteRegister (slot, HVVI_CONTROL_STATUS, 0x0003);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE15));
        status = STISTATUS_ERROR;
    }
    return status;
}


STISTATUS HvviClearGateAlarms(UINT slot)
{   // This API is questionable ?
    STISTATUS status = STISTATUS_OK;
    slot = ValidHvviSlot (slot);
    if (slot != INVALIDSLOT)
    {
        WriteRegister(slot, WATCHDOG_RESET, 0x00FF);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE15));
        status = STISTATUS_ERROR;
    }
    return status;
}


HVVI_CLAMP_ALARM_STATE HvviClampAlarms(UINT slot, UINT pin)
{
    pin  = ValidHvviPin  (slot, pin);
    HVVI_CLAMP_ALARM_STATE alarm = HVVI_ALARM_NONE;
    if (pin != INVALIDPIN)
    {
        STEPREG alarmRegisterValue = 0;
        ReadRegister (slot, CLAMP_ALARM_REGISTER, &alarmRegisterValue);
        STEPREG alarmMask = 0x0003 << (pin * 2);
        alarmMask &= alarmRegisterValue;
        alarmMask >>= (pin * 2);
        alarm = (HVVI_CLAMP_ALARM_STATE)alarmMask;
        ShadowClampAlarms(slot, pin, alarm);
    }
    else
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE15));
    return alarm;
}

BOOL HvviAnyClampAlarms(UINT slot)
{
    slot = ValidHvviSlot (slot);
    BOOL alarm = FALSE;
    if (slot != INVALIDSLOT)
    {
        STEPREG alarmRegisterValue = 0;
        ReadRegister (slot, CLAMP_ALARM_REGISTER, &alarmRegisterValue);
        if (alarmRegisterValue != 0)
            alarm = TRUE;
    }
    else
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE15));
    return alarm;
}


HVVI_GATE_ALARM_STATE HvviGateAlarms(UINT slot, UINT pin)
{
    pin  = ValidHvviPin  (slot, pin);
    HVVI_GATE_ALARM_STATE alarm = HVVI_ALARM_OK;
    if (pin != INVALIDPIN)
    {
        STEPREG alarmRegisterValue = 0x0000;
        ReadRegister (slot, GATE_ALARM_REGISTER, &alarmRegisterValue);
        STEPREG alarmMask = 0x0003 << (pin * 2);
        alarmMask &= alarmRegisterValue;
        alarmMask >>= (pin * 2);
        alarm = (HVVI_GATE_ALARM_STATE)alarmMask;
        ShadowGateAlarms(slot, pin, alarm);
    }
    else
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE15));
    return alarm;
}


static double GetRailScale(UINT slot, UINT pin, HVVI_CHANNEL_MODE meterMode)
{
    double scale = 1.0;
    pin  = ValidHvviPin  (slot, pin);

    if (pin != INVALIDPIN)
        if (meterMode == HVVI_MODE_POS_RAIL || meterMode == HVVI_MODE_NEG_RAIL)
        {
            StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard(slot);
            if (testHeadBoard)
            {
//                HVVI_POWER_RAIL power = testHeadBoard->GetShadow().GetPowerRail(pin, TRUE);
//                if (meterMode == HVVI_MODE_NEG_RAIL)
//                    power = testHeadBoard->GetShadow().GetPowerRail(pin, FALSE);
//                scale = t_powerScale[power];
				if (meterMode == HVVI_MODE_POS_RAIL)
				{
					scale = 120.0;
				} else { 
					scale = -60.0;
				}
            }
        }
    return scale;
}

double    HvviMeasureRailPercentage (UINT slot, UINT pin, HVVI_CHANNEL_MODE meterMode, int samples, double period)
{
    double result = HvviMeasureRail(slot, pin, meterMode, samples, period);
    double scale = GetRailScale(slot, pin, meterMode);
    double percentage = (result / scale) * 100.0;
    return percentage;
}

static void ShadowHighPowerOn (UINT slot, BOOL powerOn)
{
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowHighPowerOn (powerOn);
}

BOOL HvviIsHighPowerOn(UINT slot) 
{
//--------------------------------------------------------------------------------
// Measure a power rail in order to determine if the high voltage is on.
//--------------------------------------------------------------------------------
    BOOL powerOn = TRUE;
    slot = ValidHvviSlot (slot);
    if (slot != INVALIDSLOT && (! IsHWEmulating()))
    {
        StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
        HVVI_CHANNEL_MODE measureMode          = HVVI_MODE_VOLTAGE;
        HVVI_RANGES       voltageMeasureRange  = HVVI_RANGE_10V;
        double            voltageMeasuredValue = INVALID_FLOAT;
        if (testHeadBoard)
        {
            measureMode          = testHeadBoard->GetShadow().GetMeasureMode(0);
            voltageMeasureRange  = testHeadBoard->GetShadow().GetMeasureRange(0);
            voltageMeasuredValue = testHeadBoard->GetShadow().GetLastVoltageMeasure(0);
        }
        double measured = HvviMeasureRailPercentage(slot, 1, HVVI_MODE_POS_RAIL, 1, SAMPLE_PERIOD_MINIMUM);
        ShadowSetMeasure(slot, 0, HVVI_MODE_VOLTAGE, voltageMeasureRange);
        ShadowMeasure (slot, 0, voltageMeasuredValue, voltageMeasureRange, HVVI_MODE_VOLTAGE, 1);
        ShadowSetMeasure(slot, 0 , measureMode, voltageMeasureRange);
        if (measured < 80.0 || measured > 120.0)
            powerOn = FALSE;
    }
    ShadowHighPowerOn (slot, powerOn);
    return powerOn;
}


STISTATUS HvviSetForceGain (UINT slot, UINT pin, HVVI_RANGES range, double gain, HVVI_POWER_RAIL rail)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHvviPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        StiHvviCalibration* calibration = GetCalibration(slot);
        if (calibration)
            calibration->SetForceGain (pin, range, gain, rail);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE16));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS HvviSetForceOffset (UINT slot, UINT pin, HVVI_RANGES range, double offset, HVVI_POWER_RAIL rail)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHvviPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        StiHvviCalibration* calibration = GetCalibration(slot);
        if (calibration)
            calibration->SetForceOffset (pin, range, offset, rail);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE17));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS HvviSetMeasureGain (UINT slot, UINT pin, HVVI_RANGES range, double gain)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHvviPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        StiHvviCalibration* calibration = GetCalibration(slot);
        if (calibration)
            calibration->SetMeasureGain (pin, range, gain);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE18));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS HvviSetMeasureOffset (UINT slot, UINT pin, HVVI_RANGES range, double offset)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHvviPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        StiHvviCalibration* calibration = GetCalibration(slot);
        if (calibration)
            calibration->SetMeasureOffset (pin, range, offset);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE19));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS HvviSetLowZOffset (UINT slot, UINT pin, HVVI_RANGES range, STEPREG offset)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHvviPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        StiHvviCalibration* calibration = GetCalibration(slot);
        if (calibration)
            calibration->SetLowZOffset (pin, range, offset);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE17));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS HvviSetHighZOffset (UINT slot, UINT pin, HVVI_RANGES range, STEPREG offset)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHvviPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        StiHvviCalibration* calibration = GetCalibration(slot);
        if (calibration)
            calibration->SetHighZOffset (pin, range, offset);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE17));
        status = STISTATUS_ERROR;
    }
    return status;
}

UINT HvviChannelCount (UINT slot)
{
    return HVVI_PINS;
}

BOOL HvviIsRangeValid (UINT slot, HVVI_RANGES range)
{   // Force range.
    return HvviIsHvvi(slot);
}

static const HvviChannelState& GetChannelHsState (UINT slot, UINT channel)
{
    StiHvviBoard* board = HvviGetTestHeadBoard(slot);
    return board->GetShadow().GetChannel(channel);
}

static BOOL PowerUp (UINT slot, UINT channel, const HvviChannelState& storedState)
{
    const HvviChannelState& hardwareState = GetChannelHsState(slot, channel);
    BOOL powerUp = TRUE;
    if (storedState.connection == HVVI_DISCONNECTED && hardwareState.connection != HVVI_DISCONNECTED)
        powerUp = FALSE;
    else if (storedState.gated && hardwareState.gated)
        powerUp = FALSE;
    return powerUp;
}

static void GoToConnect (UINT slot, UINT pin, const HvviChannelState& storedState)
{
    const HvviChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.connection != hardwareState.connection)
        HvviConnect(slot, pin + 1, storedState.connection, HVVI_GATE_SWITCH);
}

static void GoToGate (UINT slot, UINT pin, const HvviChannelState& storedState)
{
    const HvviChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.gateCommand != hardwareState.gateCommand)
        if (storedState.gateCommand == HVVI_GATE_COMMAND_ON)
            HvviGateOn  (slot, pin + 1, FALSE);
        else if (storedState.gateCommand == HVVI_GATE_COMMAND_OFF_LOW_Z)
            HvviGateOff (slot, pin + 1, HVVI_GATEOFF_LOW_Z, FALSE);
        else
            HvviGateOff (slot, pin + 1, HVVI_GATEOFF_HIGH_Z, FALSE);
}

static void GoToRelays (UINT slot, UINT pin, const HvviChannelState& storedState)
{
    const HvviChannelState& hardwareState = GetChannelHsState(slot, pin);
//    if (storedState.m_relays[VI_RELAY_FORCE] != hardwareState.m_relays[VI_RELAY_FORCE])
//        ViSetRelays(slot, pin + 1, storedState.m_relays[VI_RELAY_FORCE], VI_RELAY_FORCE);
//    if (storedState.m_relays[VI_RELAY_SENSE] != hardwareState.m_relays[VI_RELAY_SENSE])
//        ViSetRelays(slot, pin + 1, storedState.m_relays[VI_RELAY_SENSE], VI_RELAY_SENSE);
    if (storedState.relays[HVVI_RELAY_CALIBRATION] != hardwareState.relays[HVVI_RELAY_CALIBRATION])
        HvviSetRelays(slot, pin + 1, storedState.relays[HVVI_RELAY_CALIBRATION], HVVI_RELAY_CALIBRATION);
    if (storedState.localGroundSense != hardwareState.localGroundSense)
        HvviConnectLocalGroundSense (slot, storedState.localGroundSense);
}

static void GoToForce (UINT slot, UINT pin, const HvviChannelState& storedState)
{
    const HvviChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.mode == HVVI_MODE_CURRENT)
    {
        if (IsStateChanged(slot, pin, storedState.mode, storedState.range, storedState.bandWidth, storedState.ampMeterCompensation) ||
            storedState.forceDac != hardwareState.forceDac)
            HvviSetCurrent(slot, pin + 1, storedState.forceDac, storedState.range, storedState.bandWidth, storedState.ampMeterCompensation);
    }
    else
    {
        if (IsStateChanged(slot, pin, storedState.mode, storedState.range, storedState.bandWidth, storedState.ampMeterCompensation) ||
            storedState.forceDac != hardwareState.forceDac)
            HvviSetVoltage(slot, pin + 1, storedState.forceDac, storedState.range, storedState.bandWidth, storedState.ampMeterCompensation);
    }
}

static void GoToClamps (UINT slot, UINT pin, const HvviChannelState& storedState)
{
    const HvviChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.mode == HVVI_MODE_CURRENT)
    {
        if (storedState.clampHiDac != hardwareState.clampHiDac ||
            storedState.clampLoDac != hardwareState.clampLoDac ||
            storedState.clampRange != hardwareState.clampRange)
            HvviSetVClamps(slot, pin + 1, storedState.clampHiDac, storedState.clampLoDac, storedState.clampRange);
    }
    else
    {
        if (storedState.clampHiDac != hardwareState.clampHiDac ||
            storedState.clampLoDac != hardwareState.clampLoDac ||
            storedState.clampRange != hardwareState.clampRange)
            HvviSetIClamps(slot, pin + 1, storedState.clampHiDac, storedState.clampLoDac, storedState.clampRange);
    }
}

static void GoToSetMeasure (UINT slot, UINT pin, const HvviChannelState& storedState)
{
    const HvviChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.measureMode  != hardwareState.measureMode || 
        storedState.measureRange != hardwareState.measureRange)
    {
        HvviSetMeasure (slot, pin + 1, storedState.measureMode, storedState.measureRange);
    }
}


static void GoToGDTPulseSetup (UINT slot, UINT pin, const HvviChannelState& storedState)
{
    const HvviChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.pulsePeriod != hardwareState.pulsePeriod)
    {
        StiHvviBoard* board = HvviGetTestHeadBoard(slot);
        if (board)
            board->ShadowPulseSetup (pin, storedState.pulsePeriod);
    }
}

static BOOL StayingInSteadyStateMode (UINT slot, UINT pin, const HvviChannelState& storedState)
{
    BOOL steadyStateMode = TRUE;
    if (! storedState.gated)
    {
        steadyStateMode = storedState.maxPulsePeriod == INVALID_FLOAT;
        if (! steadyStateMode)
            TraceDriver("Cannot set pulse level setting in steady state mode - use 'Create Pulse' action.");
    }
    return steadyStateMode;
}

STISTATUS HvviGotoStoredState (UINT slot, UINT pin, const HvviChannelState& storedState)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHvviPin  (slot, pin);
    if (pin != INVALIDPIN)
    {
        if (PowerUp(slot, pin, storedState))
        {   // Turning things on.
            GoToConnect   (slot, pin, storedState);
            GoToRelays    (slot, pin, storedState);
            if (StayingInSteadyStateMode (slot, pin, storedState))
            {
                GoToGate      (slot, pin, storedState);
                GoToForce     (slot, pin, storedState);
                GoToClamps    (slot, pin, storedState);
            }
            GoToSetMeasure(slot, pin, storedState);
            GoToGDTPulseSetup (slot, pin, storedState);
//          GoToMeasureSetup(slot, pin, storedState);
        }
        else
        {   // Turning things off.
            GoToGDTPulseSetup (slot, pin, storedState);
            GoToSetMeasure(slot, pin, storedState);
//          GoToMeasureSetup(slot, pin, storedState);
            GoToForce     (slot, pin, storedState);
            GoToClamps    (slot, pin, storedState);
            GoToGate      (slot, pin, storedState);
            GoToRelays    (slot, pin, storedState);
            GoToConnect   (slot, pin, storedState);
        }
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE19));
        status = STISTATUS_ERROR;
    }
    return status;
}

static void SetTestState (UINT slot, UINT pin, HvviChannelState* testState)
{
    StiHvviBoard* board = HvviGetTestHeadBoard(slot);
    if (board)
        board->ModShadow().SetTestState (pin, testState);
}

STISTATUS HvviTestAndUpdateState (UINT slot, UINT pin, HvviChannelState& testState)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHvviPin  (slot, pin);
    if (pin != INVALIDPIN)
    {
        SuppressRegisterIO (TRUE);
        SetTestState (slot, pin, &testState);
        ShadowSwitchMode (slot, pin, HVVI_HOT_SWITCH);
        HvviConnect       (slot, pin + 1, testState.connection, HVVI_HOT_SWITCH);
//        GoToRelays    (slot, pin, storedState);
        if (testState.gateCommand == HVVI_GATE_COMMAND_ON)
            HvviGateOn  (slot, pin + 1, FALSE);
        else if (testState.gateCommand == HVVI_GATE_COMMAND_OFF_LOW_Z)
            HvviGateOff (slot, pin + 1, HVVI_GATEOFF_LOW_Z, FALSE);
        else
            HvviGateOff (slot, pin + 1, HVVI_GATEOFF_HIGH_Z, FALSE);
        HvviGetTestHeadBoard(slot)->ModShadow().SwitchModeIndex(pin);
        HvviGetTestHeadBoard(slot)->ModShadow().SwitchMeasureModeIndex(pin);
        HvviSetBandWidth (slot, pin + 1, testState.bandWidth);
        if (testState.mode == HVVI_MODE_CURRENT)
        {
            HvviSetCurrent(slot, pin + 1, testState.forceDac, testState.range, testState.bandWidth, testState.ampMeterCompensation);
            HvviSetVClamps(slot, pin + 1, testState.clampHiDac, testState.clampLoDac, testState.clampRange);
        }
        else
        {
            HvviSetVoltage(slot, pin + 1, testState.forceDac, testState.range, testState.bandWidth, testState.ampMeterCompensation);
            HvviSetIClamps(slot, pin + 1, testState.clampHiDac, testState.clampLoDac, testState.clampRange);
        }
//        GoToMeasureSetup (slot, pin, storedState);
        SetTestState (slot, pin, NULL);
        SuppressRegisterIO (FALSE);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE19));
        status = STISTATUS_ERROR;
    }
    return status;
}

///////////////////////////////////////////////////////////////////////////////
// Power Rails section
///////////////////////////////////////////////////////////////////////////////

struct RailsXlate
{
    double maxValue;
    double minValue;
    HVVI_POWER_RAIL railsEnum;
    UINT registerMask;
};

#define RAILSLIST_SIZE 4
static RailsXlate railsList [RAILSLIST_SIZE] =
{
    100.0,   -40.0,  HVVI_RAIL_POSITIVE,  0x0100,
     40.0,  -100.0,  HVVI_RAIL_NEGATIVE,  0x0001,
     40.0,   -40.0,  HVVI_RAIL_BALANCED,  0x0000,
    100.0,  -100.0,  HVVI_RAIL_FULL,      0x0101,
};


void HvviGetRailsMaxMinValue (HVVI_POWER_RAIL rail, double &max, double &min)
{
    for (int i = 0 ; i < RAILSLIST_SIZE ; i++)
        if (rail == railsList[i].railsEnum)
        {
        	max = railsList[i].maxValue;
			min = railsList[i].minValue;
			return;
        }
    max = 0.0;
    min = 0.0;
}

// Set power rails (HVVIx)
//=============================================================================
STISTATUS HvviSetPowerRails (UINT slot, UINT pin, HVVI_POWER_RAIL rail)
{
    STISTATUS status = STISTATUS_OK;
	if (!is_PHX_Tester) // isn't HVVIx ?
	{
		TraceDriver ("HVVI: Isn't HVVIx, Set power rails not supported for this type of HVVI");
		return STISTATUS_ERROR;
	}

    pin = ValidHvviPin (slot, pin);
    if (pin != INVALIDPIN && slot != INVALIDSLOT && rail <= HVVI_RAIL_MAX)
    {
	    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
		if (testHeadBoard)
	    {
			if (rail != HVVI_RAIL_AUTO)
			{
#if 0
				if (rail == testHeadBoard->GetRails(pin))
				{
				    return status;
				}
#endif

		        STEPREG reg = GetShadowedRegister(slot, RAILS_CONTROL);
		                reg &= ~(0x101 << pin);			//	clear the pin
				switch ( rail )
				{
					case	HVVI_RAIL_POSITIVE : 
		                reg |= (0x0100 << pin);			//	set the positive mode for the pin	+100 / -40
						break;
					case	HVVI_RAIL_NEGATIVE : 
		                reg |= (0x0001 << pin);			//	set the negative mode for the pin	+40 / -100
						break;
					case	HVVI_RAIL_BALANCED : 
		                reg |= (0x0000 << pin);			//	set the balanced mode for the pin	+40 / -40
						break;
					case	HVVI_RAIL_FULL     : 		// NOTE: not allowed in Unison
		                reg |= (0x0101 << pin);			//	set the full mode for the pin		+100 / -100
						break;
				}
#if 0
				printf( "\t\t $$$$$  HvviSetPowerRails( slot %3d, channel %3d, rail %2d ) : reg = %05X  :: %s\n", 
						slot, pin + 1, rail, reg, (rail == 2) ? "BALANCED" : (rail == 1) ? "NEGATIVE" : "POSITIVE" );
#endif

				WriteRegister(slot, RAILS_CONTROL, reg);
    			WaitWithSlotWrite(5, slot); // delay 5 us for complete
			}
			testHeadBoard->SetRails(pin, rail);
	    }
		else
	    {
		    TraceDriver ("HVVI: Shadow not properly configured for SetPowerRails function");
			status = STISTATUS_ERROR;
	    }
	}
    else
    {
        TraceDriver ("HVVI: Parameter error on SetPowerRails() function call.");
        status = STISTATUS_ERROR;
    }
    return status;
}


// End of Power Rails section

///////////////////////////////////////////////////////////////////////////////
// Transient Detect section
///////////////////////////////////////////////////////////////////////////////

#define TD_DAC_MAX_VOLTAGE          4.096  // Transient Detect DAC maximum exactly voltage (used for DAC conversion)
#define TD_DAC_MIN_VOLTAGE         -4.096  // Transient Detect DAC minimum exactly voltage (used for DAC conversion)
#define TD_DAC_HIGH_DISABLE_CODE   0xFFFF  // Transient Detect DAC code for disable high limit (for DAC's data twos complement coding)
#define TD_DAC_LOW_DISABLE_CODE    0x0000  // Transient Detect DAC code for disable low limit (for DAC's data twos complement coding)

#define TD_DELAY_REG				 2.0  // delay after sending the code to Transient Detect DAC control register [usec]
#define TD_DELAY_SEND				 4.0  // delay after sending the code to Transient Detect DAC [usec]
#define TD_DELAY_UPDATE				14.0  // delay after update all channels of Transient Detect DAC [usec]

#define TD_RANGELIST_SIZE 7

// Transient Detect ranges table entry
struct TransientDetectRangeXlate
{
	 double maxValue;				// maximum value
	 double maxRangeValue;			// range maximum value (used for DAC conversion)
	 double convRangeMinValue;		// converted range minimum voltage (on the input of comparator, used for DAC conversion)
	 double convRangeMaxValue;		// converted range maximum voltage (on the input of comparator, used for DAC conversion)
	 HVVI_RANGES rangeEnum;			// HVVI range enumeration
};

// Transient Detect ranges table
static TransientDetectRangeXlate TD_rangeList [TD_RANGELIST_SIZE] =
{
     101.0, 	100.0, 		-3.32,	3.32,	HVVI_RANGE_100V,
     0.55, 		0.5, 		-0.5,	0.5,	HVVI_RANGE_500MA,
     0.055,		0.05, 		-0.5,	0.5,	HVVI_RANGE_50MA,
     0.0055, 	0.005, 		-0.5,	0.5,	HVVI_RANGE_5MA,
     0.00055, 	0.0005, 	-0.5,	0.5,	HVVI_RANGE_500UA,
     0.000055, 	0.00005, 	-0.5,	0.5,	HVVI_RANGE_50UA,
     0.0000055,	0.000005,	-0.5,	0.5,	HVVI_RANGE_5UA
};

// Find range index in the Transient Detect ranges table
static int TD_FindRangeEnumIndex (HVVI_RANGES range)
{
	int i;
    for (i = 0 ; i < TD_RANGELIST_SIZE ; i++)
        if (range == TD_rangeList[i].rangeEnum)
            return i;
    return -1;
}

// Write Transient Detect DAC code
//=============================================================================================
// if highlimit == true  then set high limit DAC value
// if highlimit == false then set low limit DAC value
// if highlimit == true  and value == TR_NO_FLOAT then set DAC code = TD_DAC_HIGH_DISABLE_CODE
// if highlimit == false and value == TR_NO_FLOAT then set DAC code = TD_DAC_LOW_DISABLE_CODE
// if no_max_check == true then value don't truncate by range max value (for calibration in DCV), default is false
// return DAC code
//=============================================================================================
STEPREG TransientDetectDac(UINT slot, UINT pin, double value, HVVI_RANGES range, bool highlimit, bool no_max_check)
{
	int range_i = TD_FindRangeEnumIndex(range);
	double gain, offset, convValue;
    STEPREG dacValue, dacControl;

	if (value != TR_NO_FLOAT && range_i >= 0)
	{
		if (fabs(value) > TD_rangeList[range_i].maxValue && (!no_max_check))
		{
			if (value < 0.0)
				value = -TD_rangeList[range_i].maxValue;
			else
				value = TD_rangeList[range_i].maxValue;
		}

		StiHvviCalibration* calibration = GetCalibration(slot);
		if (calibration)
			if (HvviGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
			{
				if (highlimit)
				{
					gain   = calibration->GetTransientDetectHighGain  (pin, range);
					offset = calibration->GetTransientDetectHighOffset(pin, range);
				}
				else
				{
					gain   = calibration->GetTransientDetectLowGain  (pin, range);
					offset = calibration->GetTransientDetectLowOffset(pin, range);
				}
				value -= offset;
				value *= gain;
			}

		convValue = (value + TD_rangeList[range_i].maxRangeValue) * (TD_rangeList[range_i].convRangeMaxValue - TD_rangeList[range_i].convRangeMinValue);
		convValue /= 2 * TD_rangeList[range_i].maxRangeValue;
		convValue += TD_rangeList[range_i].convRangeMinValue;

		int dacIntValue = (int)((convValue - TD_DAC_MIN_VOLTAGE) * (double)0xFFFF / (TD_DAC_MAX_VOLTAGE - TD_DAC_MIN_VOLTAGE));
		if (dacIntValue > 0xFFFF)
			dacIntValue = 0xFFFF;
		if (dacIntValue < 0)
			dacIntValue = 0;
		dacValue = (STEPREG)dacIntValue; // for DAC's data binary coding
	}

	else
	{
		if (highlimit)
			dacValue = TD_DAC_HIGH_DISABLE_CODE;
		else
			dacValue = TD_DAC_LOW_DISABLE_CODE;
	}

    WriteRegister(slot, TD_DAC_DATA, dacValue); // write DAC code
    WaitWithSlotWrite(5, slot);
   	if (highlimit)
   	   	dacControl = 0x01C8 + pin; // control code: we=1,m=3,a=8..15 (DAC0..DAC7)
   	else
   	   	dacControl = 0x01D0 + pin; // control code: we=1,m=3,a=16..23 (DAC8..DAC15)
	WriteRegister(slot, TD_DAC_CONTROL, dacControl); // write DAC code in X1A register
   	WaitWithSlotWrite(TD_DELAY_SEND, slot); // wait after sending the code to DAC
   	return dacValue;
}

// Reset all Transient Detect registers and programming DACs
static void ResetTransientDetect(UINT slot)
{
		// reset DAC
	WriteRegister(slot, TD_DAC_CONTROL, 0x4000); // reset DAC (AD5360)
	WaitWithSlotWrite(500, slot); // wait after reset
		// write high limit disable code in DAC0..DAC7 X1A registers
	WriteRegister(slot, TD_DAC_DATA, TD_DAC_HIGH_DISABLE_CODE); // write DAC data code
	WaitWithSlotWrite(5, slot);
	WriteRegister(slot, TD_DAC_CONTROL, 0x1C1); // write code in DAC0-DAC7 registers: m=3,a=1
	WaitWithSlotWrite(TD_DELAY_UPDATE, slot); // wait after update all channels of DAC
		// write low limit disable code in DAC8..DAC15 X1A registers
	WriteRegister(slot, TD_DAC_DATA, TD_DAC_LOW_DISABLE_CODE); // write DAC data code
	WaitWithSlotWrite(5, slot);
	WriteRegister(slot, TD_DAC_CONTROL, 0x1C2); // write code in DAC8-DAC15 registers: m=3,a=2
	WaitWithSlotWrite(500, slot); // wait 0.5 ms

	StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    for (int i = 0; i < HVVI_PINS; i++)
    {
	    WriteRegister(slot, TD_CONTROL_BASE + i, 0x39); // select check source 0 voltage, reset Transient Detect alarms
	    WaitWithSlotWrite(5, slot);
	    if (testHeadBoard)
	    {
	    	testHeadBoard->ShadowSetTransientDetectEnable(i, FALSE); // save Transient Detect state in shadow memory
	    	testHeadBoard->ShadowTransientDetectAlarms(i, HVVI_TRANSIENT_ALARM_NONE); // reset Transient Detect alarms in shadow memory
	    }
	}
    WaitWithSlotWrite(500, slot); // wait 0.5 ms
}

// SPR159325
// Disable Transient Detect limits to prevent alarms (used when changing current range)
STISTATUS DisableTransientDetectLimits(UINT slot, UINT pin)
{
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard(slot);
    if (!testHeadBoard)
       return STISTATUS_ERROR;
    TransientDetectDac(slot, pin, TR_NO_FLOAT, HVVI_RANGE_100V, true); 	// write high limit DAC code - disable high limit
    TransientDetectDac(slot, pin, TR_NO_FLOAT, HVVI_RANGE_100V, false);	// write low limit DAC code - disable low limit

    testHeadBoard->ShadowSetTransientDetectEnable(pin, FALSE); // save Transient Detect state in shadow memory
    return STISTATUS_OK;
}

// Enable Transient Detect limits according to parameters in shadow and current range (used when changing current range)
STISTATUS EnableTransientDetectLimits(UINT slot, UINT pin)
{
    STISTATUS status = STISTATUS_OK;
    StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard(slot);
    if (!testHeadBoard)
       return STISTATUS_ERROR;

    const StiHvviShadow& shadow = testHeadBoard->GetShadow();
    HVVI_TRANSIENT_STATUS limMode = shadow.GetTransientLimMode (pin);
    HVVI_RANGES range = GetCurrentMeasureRange (slot, pin);
    double iRangeValue = HvviGetRangeValue (range);
    double highlimit = testHeadBoard->GetShadow().GetTransientHighLimit(pin);
    double lowlimit  = testHeadBoard->GetShadow().GetTransientLowLimit (pin);
    if (iRangeValue < fabs(highlimit))
    {
       highlimit =  iRangeValue;
       lowlimit  = -iRangeValue;
    }

    if (range < HVVI_RANGE_500MA || range > HVVI_RANGE_5UA)
    {
       TraceDriver("The current measure range is unknown.");
       return STISTATUS_ERROR;
    }

    WaitWithSlotWrite(500, slot); // wait 0.5 ms
    // write Transient Detect high and low limits DACs in hardware
    if (limMode == HVVI_TRANSIENT_TRIP_HIGH || limMode == HVVI_TRANSIENT_TRIP_BOTH)
       TransientDetectDac(slot, pin, highlimit, range, true);	// write high limit DAC code
    if (limMode == HVVI_TRANSIENT_TRIP_LOW || limMode == HVVI_TRANSIENT_TRIP_BOTH)
       TransientDetectDac(slot, pin, lowlimit, range, false); // write low limit DAC code

    testHeadBoard->ShadowSetTransientDetectEnable(pin, TRUE); // save Transient Detect state in shadow memory

    return status;
}


// Set Transient Detect and enable
//=================================
STISTATUS HvviSetTransientDetect (UINT slot, UINT pin, HVVI_CHANNEL_MODE VImode, HVVI_TRANSIENT_STATUS limMode,
								  double highlimit, double lowlimit)
{
	pin = ValidHvviPin (slot, pin);
	// check slot, pin and HVVI type (must be HVVIx)
	if (pin == INVALIDPIN)
		return STISTATUS_ERROR;

	if (!is_PHX_Tester) // isn't HVVIx ?
	{
		TraceDriver ("Hvvi: Isn't HVVIx, Transient Detect not supported for this type of HVVI");
		return STISTATUS_ERROR;
	}

	if (VImode != HVVI_MODE_VOLTAGE && VImode != HVVI_MODE_CURRENT)
		return STISTATUS_ERROR;

	if (limMode != HVVI_TRANSIENT_TRIP_HIGH && limMode != HVVI_TRANSIENT_TRIP_LOW &&
	    limMode != HVVI_TRANSIENT_TRIP_BOTH)
		return STISTATUS_ERROR;

	// check boundaries
	double max_value = (VImode == HVVI_MODE_VOLTAGE) ? HVVI_MAX_VOLTAGE + 1.0  // +1V
													 : HVVI_MAX_CURRENT * 1.1; // +10%

#if 0
	printf ( "\t ########## HvviSetTransientDetect :: slot %3d  chan %3d  : VIMode %3d  LimMode %3d :: high %10.6f  low %10.6f :: \n",
						slot, pin, VImode, limMode, highlimit, lowlimit );
#endif

//	if (fabs(highlimit) > max_value || fabs(lowlimit) > max_value || (highlimit <= lowlimit && limMode == HVVI_TRANSIENT_TRIP_BOTH))
	if (fabs(highlimit) > max_value || fabs(lowlimit) > max_value)
		return STISTATUS_ERROR;

	StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    if (!testHeadBoard)
		return STISTATUS_ERROR;

	HVVI_RANGES range 	= HVVI_RANGE_100V;
	STEPREG 	control = 0xA; 								// voltage check select code

	if (VImode == HVVI_MODE_CURRENT)
	{
		control = 0xC; 										// current check select code
		range = GetCurrentMeasureRange (slot, pin);
		if (range < HVVI_RANGE_500MA || range > HVVI_RANGE_5UA)
		{
			range = HVVI_RANGE_500MA;						//	better this than nothing
		}
	}

#if 0
	printf ( "\t            HvviSetTransientDetect :: slot %3d  chan %3d  : VIMode %3d  LimMode %3d :: high %10.6f  low %10.6f :: range %3d  control %#04X\n",
						slot, pin, VImode, limMode, highlimit, lowlimit, range, control );
#endif

	//---------------------------------------------------------------------
	// Set Transient Detect in hardware
	//---------------------------------------------------------------------
	WriteRegister (slot, TD_CONTROL_BASE + pin, control); // select check source
    WaitWithSlotWrite(500, slot); // wait 0.5 ms

	if (limMode == HVVI_TRANSIENT_TRIP_HIGH || limMode == HVVI_TRANSIENT_TRIP_BOTH)
		TransientDetectDac(slot, pin, highlimit, range, true);	// write high limit DAC code
	else
		TransientDetectDac(slot, pin, TR_NO_FLOAT, range, true); // write high limit DAC code - disable high limit

	if (limMode == HVVI_TRANSIENT_TRIP_LOW || limMode == HVVI_TRANSIENT_TRIP_BOTH)
		TransientDetectDac(slot, pin, lowlimit, range, false); // write low limit DAC code
	else
		TransientDetectDac(slot, pin, TR_NO_FLOAT, range, false); // write low limit DAC code - disable low limit

	WriteRegister (slot, TD_CONTROL_BASE + pin, 0x30); // reset Transient Detect alarms
	WaitWithSlotWrite(TD_DELAY_REG, slot); // wait after sending the code to DAC register

	testHeadBoard->ShadowSetTransientDetect (pin, VImode, limMode, highlimit, lowlimit, TRUE); // save parameters in shadow memory
	testHeadBoard->ShadowTransientDetectAlarms (pin,HVVI_TRANSIENT_ALARM_NONE); // reset Transient Detect alarms in shadow memory

	return STISTATUS_OK;
}

// Disable Transient Detect
//==========================
STISTATUS HvviDisableTransientDetect (UINT slot, UINT pin)
{
	pin  = ValidHvviPin (slot, pin);
	// check slot, pin and HVVI type (must be HVVIx)
	if (pin == INVALIDPIN)
		return STISTATUS_ERROR;

	if (!is_PHX_Tester) // isn't HVVIx ?
	{
		TraceDriver ("Hvvi: Isn't HVVIx, Transient Detect not supported for this type of HVVI");
		return STISTATUS_ERROR;
	}

	StiHvviBoard* testHeadBoard = HvviGetTestHeadBoard (slot);
    if (!testHeadBoard)
		return STISTATUS_ERROR;

    //---------------------------------------------------------------------
    // Disable Transient Detect in hardware
    //---------------------------------------------------------------------
    TransientDetectDac(slot, pin, TR_NO_FLOAT, HVVI_RANGE_100V, true); 	// write high limit DAC code - disable high limit
    TransientDetectDac(slot, pin, TR_NO_FLOAT, HVVI_RANGE_100V, false);	// write low limit DAC code - disable low limit

    WriteRegister (slot, TD_CONTROL_BASE + pin, 0x0039); // reset Transient Detect alarms
    WaitWithSlotWrite(500, slot); // wait 0.5 ms

    testHeadBoard->ShadowSetTransientDetectEnable(pin, FALSE); // save Transient Detect state in shadow memory
    testHeadBoard->ShadowTransientDetectAlarms (pin, HVVI_TRANSIENT_ALARM_NONE); // reset Transient Detect alarms in shadow memory

	return STISTATUS_OK;
}

// Read Transient Detect alarm flags from instrument
//===================================================
HVVI_TRANSIENT_ALARM_STATE HvviTransientDetectAlarms(UINT slot, UINT pin)
{
	pin  = ValidHvviPin (slot, pin);
	// check slot, pin and HVVI type (must be HVVIx)
	if (pin == INVALIDPIN || HvviChannelCount(slot) != HVVI_PINS)
		return HVVI_TRANSIENT_ALARM_NONE;

	HVVI_TRANSIENT_ALARM_STATE alarm = HVVI_TRANSIENT_ALARM_NONE;
	StiHvviBoard* board = HvviGetTestHeadBoard (slot);
	if (board)
	{
		STEPREG data;
		ReadRegister(slot, TD_CONTROL_BASE + pin, &data);
		if ((data & 0x30) == 0x30)
			alarm = HVVI_TRANSIENT_ALARM_BOTH;
		else
		{
			if ((data & 0x10) == 0x10)
				alarm = HVVI_ALARM_TRANSIENT_LOWLIMIT;
			if ((data & 0x20) == 0x20)
				alarm = HVVI_ALARM_TRANSIENT_HIGHLIMIT;
		}
		board->ShadowTransientDetectAlarms(pin,alarm);
	}
	return alarm;
}

// Clear Transient Detect alarm flags in instrument by mask
//==========================================================
STISTATUS HvviClearTransientDetectAlarms(UINT slot, UINT pin, HVVI_TRANSIENT_ALARM_STATE mask)
{
    pin  = ValidHvviPin (slot, pin);
	// check slot, pin and HVVI type (must be HVVIx)
	if (pin == INVALIDPIN || HvviChannelCount(slot) != HVVI_PINS)
		return STISTATUS_ERROR;

	StiHvviBoard* board = HvviGetTestHeadBoard (slot);
	if (board)
	{
		STEPREG control;
		if (mask == HVVI_TRANSIENT_ALARM_BOTH)
			control = 0x30;
		else
		{
			if (mask & HVVI_ALARM_TRANSIENT_LOWLIMIT)
				control = 0x10;
			if (mask & HVVI_ALARM_TRANSIENT_HIGHLIMIT)
				control = 0x20;
		}
		WriteRegister(slot, TD_CONTROL_BASE + pin, control);
		board->ShadowTransientDetectAlarms(pin, HVVI_TRANSIENT_ALARM_NONE, mask);
	}
	return STISTATUS_OK;
}

// Transient Detect Calibration Gains and Offsets
//================================================
STISTATUS HvviSetTransientDetectHighGain (UINT slot, UINT pin, HVVI_RANGES range, double gain)
{
	STISTATUS status = STISTATUS_OK;
	pin = ValidHvviPin (slot, pin);

	if (pin != INVALIDPIN)
	{
		StiHvviCalibration* calibration = GetCalibration(slot);
		if (calibration)
			calibration->SetTransientDetectHighGain (pin, range, gain);
	}
	else
	{
		TraceDriver ("Parameter error on HvviSetTransientDetectHighGain() function call.");
		status = STISTATUS_ERROR;
	}
	return status;
}

STISTATUS HvviSetTransientDetectHighOffset (UINT slot, UINT pin, HVVI_RANGES range, double offset)
{
	STISTATUS status = STISTATUS_OK;
	pin = ValidHvviPin (slot, pin);

	if (pin != INVALIDPIN)
	{
		StiHvviCalibration* calibration = GetCalibration(slot);
		if (calibration)
			calibration->SetTransientDetectHighOffset (pin, range, offset );
	}
	else
	{
		TraceDriver ("Parameter error on HvviSetTransientDetectHighOffset() function call.");
		status = STISTATUS_ERROR;
	}
	return status;
}

STISTATUS HvviSetTransientDetectLowGain (UINT slot, UINT pin, HVVI_RANGES range, double gain)
{
	STISTATUS status = STISTATUS_OK;
	pin = ValidHvviPin (slot, pin);

	if (pin != INVALIDPIN)
	{
		StiHvviCalibration* calibration = GetCalibration(slot);
		if (calibration)
			calibration->SetTransientDetectLowGain (pin, range, gain);
	}
	else
	{
		TraceDriver ("Parameter error on HvviSetTransientDetectLowGain() function call.");
		status = STISTATUS_ERROR;
	}
	return status;
}

STISTATUS HvviSetTransientDetectLowOffset (UINT slot, UINT pin, HVVI_RANGES range, double offset)
{
	STISTATUS status = STISTATUS_OK;
	pin = ValidHvviPin (slot, pin);

	if (pin != INVALIDPIN)
	{
		StiHvviCalibration* calibration = GetCalibration(slot);
		if (calibration)
			calibration->SetTransientDetectLowOffset (pin, range, offset );
	}
	else
	{
		TraceDriver ("Parameter error on HvviSetTransientDetectLowOffset() function call.");
		status = STISTATUS_ERROR;
	}
	return status;
}

// End of Transient Detect section
