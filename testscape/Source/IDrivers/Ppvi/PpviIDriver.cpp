/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "StdAfx.h"

#include "math.h"

#include "../IDriversRes.h"
#include "../StepBusIo.h"
#include "../Sequencer.h"
#include "PpviIDriver.h"
#include "../Sba/Dtt.h"
#include "../Sba/SbaIDriver.h"

#include "TraceMessage.h"
#include "MSVSDefs.h"

//-----------------------------------------------------------------------------
// Ppvi primative level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

static void TraceDriver (const char * messageText)
{
#ifdef WIN32
    TraceIDriver(messageText, TH_SLOT_PPVI);
#else
	StiTraceForEnvision ( messageText, STITRACE_DRIVER_GENERAL, STITRACE_STATUS_ERROR );
#endif
}

StiPpviBoard* PpviGetTestHeadBoard (UINT slot)
{
    return (StiPpviBoard*) GetTestHeadBoard (slot, TH_SLOT_PPVI);
}
	
static int ValidPpviSlot (UINT slot)
{
    if (! PpviGetTestHeadBoard (slot))
    {
        char message[512];
        sprintf (message, LoadIDriverString (IDS_DRIVER_TRACE21), slot, "Ppvi");
        TraceDriver (message);
        slot = INVALIDSLOT;
    }

    return slot;
}

static int ValidPpviPin (int slot, int pin)
{
    if (ValidPpviSlot(slot) == INVALIDSLOT)
        return INVALIDPIN;
    
    if (pin <= 0 || pin > PPVI_PINS)
    {
        char message[512];
        sprintf (message, LoadIDriverString (IDS_OVIDRIVER_TRACE5), pin);
        TraceDriver (message);
        return INVALIDPIN;
    }
    return pin - 1;
}

static void ShadowRange (UINT slot, UINT pin, PPVI_RANGES range, PPVI_CHANNEL_MODE mode)
{
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowRange (pin, range, mode);
}

static void ShadowVClamps (UINT slot, UINT pin, double vClampHi, double vClampLo, PPVI_RANGES vClampRange)
{
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowVClamps (pin, vClampHi, vClampLo, vClampRange);
}

static void ShadowIClamps (UINT slot, UINT pin, double iClampHi, double iClampLo, PPVI_RANGES iClampRange)
{
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowIClamps (pin, iClampHi, iClampLo, iClampRange);
}

static void ReShadowIClamps (UINT slot, UINT pin, PPVI_RANGES range)
{   // Used when setting current range changes the clamp range.
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
    if (testHeadBoard)
        if (range != testHeadBoard->GetShadow().GetIClampRange(pin))
        {
//            double multiplier = PpviGetRangeValue(range) / PpviGetRangeValue(testHeadBoard->GetShadow().GetIClampRange(pin));
            const StiPpviShadow& shadow = testHeadBoard->GetShadow();
            double iClampHi = shadow.GetIClampHi(pin)/* * multiplier*/;
            double iClampLo = shadow.GetIClampLo(pin)/* * multiplier*/;
            testHeadBoard->ShadowIClamps (pin, iClampHi, iClampLo, range);
        }
}

static void ReShadowIRange (UINT slot, UINT pin, PPVI_RANGES range)
{   // Used when setting clamp range changes the current range.
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
    if (testHeadBoard)
        if (range != testHeadBoard->GetShadow().GetRange(pin) 
			&& testHeadBoard->GetShadow().GetMode(pin) == PPVI_MODE_CURRENT)
        {
            double multiplier = PpviGetRangeValue(range) / PpviGetRangeValue(testHeadBoard->GetShadow().GetRange(pin));
            const StiPpviShadow& shadow = testHeadBoard->GetShadow();
            double iForce = shadow.GetForce(pin) * multiplier;
            testHeadBoard->ShadowForce (pin, iForce);
            testHeadBoard->ShadowRange (pin, range, PPVI_MODE_CURRENT);
        }
}

static BOOL IsStateChanged (UINT slot, UINT pin, PPVI_CHANNEL_MODE mode, PPVI_RANGES fRange, double bandWidth, BOOL ampMeterCompensation)
{
    BOOL changed = TRUE;
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
    if (testHeadBoard)
        changed = testHeadBoard->IsStateChanged (pin, mode, fRange, bandWidth, ampMeterCompensation);
    return changed;
}

static void ShadowForce (UINT slot, UINT pin, double force)
{
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowForce (pin, force);
}

static void ShadowBandWidth (UINT slot, UINT pin, double bandWidth)
{
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowBandWidth (pin, bandWidth);
}

static void ShadowMeasure (UINT slot, UINT pin, double measureValue, PPVI_RANGES range, PPVI_CHANNEL_MODE mode, int average)
{
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
    if (testHeadBoard)
    {
        testHeadBoard->ShadowMeasureSetup(pin, average, INVALID_FLOAT, PPVI_INTERNAL, SYNCBUS_LINE_1);  // Turn off
        testHeadBoard->ShadowMeasure (pin, measureValue, range, mode, average);
    }
}

static void ShadowSetMeasure (UINT slot, UINT pin, PPVI_CHANNEL_MODE measureMode, PPVI_RANGES measureRange)
{
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowSetMeasure (pin, measureMode, measureRange);
}

static int GetPinNumber (UINT slot, UINT pin)
{
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
    if (testHeadBoard)
        return testHeadBoard->GetShadow().GetPinNumber(pin);
    return 0;
}

static char* measureMode[PPVI_SYNC + 1] = 
{
    "None",
    "Trigger",
    "Sampled"
};

static void SyncBusConnection (UINT slot, UINT pin, PPVI_MEASURE_MODE mode, SYNCBUS_LINE line)
{
    char text[64];
    int pinNumber = GetPinNumber (slot, pin);
    SyncBusConnectionState connection;
    connection.channel = pin + 1;
    connection.slot    = slot;
    connection.channelType = TH_SLOT_PPVI;
    sprintf (text, "PPVI%d, %s", pinNumber, measureMode[mode]);
    connection.master = FALSE;
    connection.slave  = TRUE;
    connection.usageMode = mode;
    connection.pinName[0] = '\0';
    if (pinNumber > 0)
        strncpy (connection.pinName, text, PIN_NAME_LENGTH);
    if (mode == PPVI_INTERNAL)
        SbaRemoveSyncBusConnection (slot, line, connection);
    else
        SbaAddSyncBusConnection    (slot, line, connection);
}

static void ShadowMeasureSetup (UINT slot, UINT pin, int numberSamples, double period, PPVI_MEASURE_MODE mode, SYNCBUS_LINE line)
{
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowMeasureSetup (pin, numberSamples, period, mode, line);
    SyncBusConnection (slot, pin, mode, line);
}

static void ShadowGSRelays (UINT slot, PPVI_RELAY_COMMAND command)
{
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
    if (testHeadBoard)
    {
        testHeadBoard->ShadowGSRelay (PPVI_RELAY_GS_GND,  command);
        testHeadBoard->ShadowGSRelay (PPVI_RELAY_CAL_GND, command);
    }
}

static void ShadowModRelay (UINT slot, UINT pin, PPVI_MOD_RELAY relay, PPVI_RELAY_COMMAND command)
{
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowModRelay (pin, relay, command);
}

static void ShadowRelay (UINT slot, UINT pin, PPVI_RELAY_SET set, PPVI_RELAY_COMMAND command)
{
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowRelay (pin, set, command);
}

static void ShadowGateControl (UINT slot, PPVI_GATE_SOURCE source, PPVI_GATE_TRIG_MODE mode, SYNCBUS_LINE line)
{
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowGateControl (source, mode, line);
}

static void ShadowGateTime (UINT slot, double onTime)
{
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowGateTime (onTime);
}

static void ShadowGateOffMode (UINT slot, UINT pin, PPVI_GATEOFF_MODE mode)
{
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowGateOffMode (pin, mode);
}

static void ShadowPowerRails (UINT slot, UINT pin, PPVI_POWER_RAIL posRail, PPVI_POWER_RAIL negRail)
{
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowPowerRails (pin, posRail, negRail);
}

static void ShadowConnection (UINT slot, UINT pin, PPVI_CONNECTION_MODE connection, PPVI_SWITCH_MODE switchMode)
{
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowConnection (pin, connection, switchMode);
}

static void ShadowSwitchMode (UINT slot, UINT pin, PPVI_SWITCH_MODE switchMode)
{
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowSwitchMode (pin, switchMode);
}

static void ShadowMeasureSenseConnection (UINT slot, UINT pin, BOOL connected)
{
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowMeasureSenseConnection (pin, connected);
}

static void ShadowModulation (UINT slot, UINT pin, PPVI_MODULATION_SOURCE source, PPVI_MODULATION mode)
{
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowModulation (pin, source, mode);
}

static void ShadowAmpMeterCompensation (UINT slot, UINT pin, BOOL comp)
{
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowAmpMeterComp (pin, comp);
}

static void ShadowClampAlarms (UINT slot, UINT pin, PPVI_CLAMP_ALARM_STATE alarm)
{
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowClampAlarms (pin, alarm);
}

static void ShadowGateAlarms (UINT slot, UINT pin, PPVI_GATE_ALARM_STATE alarm)
{
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowGateAlarms (pin, alarm);
}

static void ShadowIncrementReadCount (UINT slot)
{
    StiPpviBoard* board = PpviGetTestHeadBoard(slot);
    if (board)
        board->ShadowIncrementReadCount();
}

static StiPpviCalibration* GetCalibration (UINT slot)
{
    StiPpviCalibration* calibration = NULL;
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
    if (testHeadBoard)
        calibration = testHeadBoard->GetCalibration ();
    return calibration;
}

struct BandWidthXlate
{
    double  maxValue;    // Hz
    STEPREG bandWidthValue;
};

#define BANDWIDTHLIST_SIZE 8
#define VMODE_MAX_BANDWIDTH 169300.0
static BandWidthXlate bandWidthList [BANDWIDTHLIST_SIZE] = 
{
      5300.0,   0x0000,
     10400.0,   0x0001,
     20900.0,   0x0002,
     42000.0,   0x0003,
     84200.0,   0x0004,
    169300.0,   0x0005,
    338600.0,   0x0006,
    678600.0,   0x0007,
};

static int FindBandWidthIndex (double bandWidth)
{
    for (int i = 0 ; i < BANDWIDTHLIST_SIZE ; i++)
        if (bandWidth <= bandWidthList[i].maxValue)
            return i;
    return -1;
}

static UINT connectDelays [8][2][7] = 
{   //  10A, 500mA, 50mA,  5mA, 500uA, 50uA, 5uA
    {   // 5300.0 Hz 
        {12000, 12000, 12000, 12000, 12000, 12000, 12000},   // High Z
        {12000, 12000, 12000, 12000, 12000, 12000, 12000}    // Low Z
    },
    {   // 10400.0 Hz
        {6000, 6000, 6000, 6000, 6000, 6000, 6000},   // High Z
        {6000, 6000, 6000, 6000, 6000, 6000, 6000}    // Low Z
    },
    {   // 20900.0 Hz
        {3000, 3000, 3000, 3000, 3000, 3000, 3000},   // High Z
        {3000, 3000, 3000, 3000, 3000, 3000, 3000}    // Low Z
    },
    {   // 42000.0 Hz
        {1500, 1500, 1500, 1500, 1500, 1500, 1500},   // High Z
        {1500, 1500, 1500, 1500, 1500, 1500, 1500}    // Low Z
    },
    {   // 84200.0 Hz
        { 950,  950,  950,  950,  950,  950,  950},   // High Z
        {1000, 1000, 1000, 1000, 1000, 1100, 1200}    // Low Z
    },
    {   // 169300.0 Hz
        {900, 900, 900, 900, 900, 900, 900},   // High Z
        {900, 900, 900, 900, 900, 900, 900}    // Low Z
    },
    {   // 338600.0 Hz
        {800, 800, 800, 800, 800, 800, 800},   // High Z
        {800, 800, 800, 800, 800, 800, 800}    // Low Z
    },
    {   // 678600.0 Hz
        {700, 700, 700, 700, 700, 700, 700},   // High Z
        {700, 700, 700, 700, 700, 700, 700}    // Low Z
    }
};

static UINT GetHotSwitchDelay (UINT slot, UINT pin)
{
    UINT delay = 1500;
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard(slot);
    if (testHeadBoard)
    {
        const StiPpviShadow& shadow = testHeadBoard->GetShadow();
        double bandWidth = shadow.GetBandWidth(pin);
        PPVI_RANGES range = shadow.GetIClampRange(pin);
		if (shadow.GetMode(pin) == PPVI_MODE_CURRENT)
	        range = shadow.GetRange (pin);
        PPVI_GATEOFF_MODE gateOffMode = shadow.GetGateOffMode(pin);
        int index = FindBandWidthIndex(bandWidth);
        delay = connectDelays[index][gateOffMode][range - PPVI_RANGE_10A];
    }
    return delay;
}

struct RangeXlate
{
    double maxValue;
    PPVI_RANGES rangeEnum;
    UINT   registerMask;
};

#define RANGELIST_SIZE 17
static RangeXlate rangeList [RANGELIST_SIZE] = 
{
    0.000005, PPVI_RANGE_5UA,           0x0007,
    0.00005,  PPVI_RANGE_50UA,          0x0107,
    0.0005,   PPVI_RANGE_500UA,         0x0207,
    0.005,    PPVI_RANGE_5MA,           0x0307,
    0.05,     PPVI_RANGE_50MA,          0x0407,
    0.5,      PPVI_RANGE_500MA,         0x0507,
    10.0,     PPVI_RANGE_10A,           0x0607,
    2.5,      PPVI_RANGE_2P5V,          0x0001,
    5.0,      PPVI_RANGE_5V,            0x0002,
    10.0,     PPVI_RANGE_10V,           0x0003,
    25.0,     PPVI_RANGE_25V,           0x0004,
    50.0,     PPVI_RANGE_50V,           0x0005,
    100.0,    PPVI_RANGE_100V,          0x0006,
    100.0,    PPVI_RANGE_X50_MOD_POS,   0x000B,
    100.0,    PPVI_RANGE_X50_MOD_NEG,   0x000C,
    100.0,    PPVI_RANGE_X5_MOD_POS,    0x000D,
    100.0,    PPVI_RANGE_X5_MOD_NEG,    0x000E,
};

struct MeasureRangeXlate
{
    double maxValue;
    PPVI_RANGES rangeEnum;
    UINT   singleRegisterMask1;
    UINT   singleRegisterMask2;
    UINT   diffRegisterMask1;
    UINT   diffRegisterMask2;
};

#define VMEAS_RANGELIST_SIZE  6
static MeasureRangeXlate measureVRangeList [VMEAS_RANGELIST_SIZE] = 
{
    2.5,      PPVI_RANGE_2P5V,  0x8504, 0x0400,     // 10XX 0101 XXXX 0100  XXXX X01c XXXX X00c
                                0x8504, 0x0000,     // 10XX 0101 XXXX 0100  XXXX X00c XXXX X00c
    5.0,      PPVI_RANGE_5V,    0x4504, 0x0400,     // 01XX 0101 XXXX 0100  XXXX X01c XXXX X00c
                                0x4504, 0x0000,     // 01XX 0101 XXXX 0100  XXXX X00c XXXX X00c
    10.0,     PPVI_RANGE_10V,   0x0504, 0x0400,     // 00XX 0101 XXXX 0100  XXXX X01c XXXX X00c
                                0x0504, 0x0000,     // 00XX 0101 XXXX 0100  XXXX X00c XXXX X00c
    25.0,     PPVI_RANGE_25V,   0x8600, 0x0000,     // 10XX 011c XXXX 000c
                                0x8000, 0x0000,     // 10XX 000c XXXX 000c
    50.0,     PPVI_RANGE_50V,   0x4600, 0x0000,     // 01XX 011c XXXX 000c
                                0x4000, 0x0000,     // 01XX 000c XXXX 000c
    100.0,    PPVI_RANGE_100V,  0x0600, 0x0000,     // 00XX 011c XXXX 000c
                                0x0000, 0x0000,     // 00XX 000c XXXX 000c
};

double PpviGetRangeValue (PPVI_RANGES range)
{
	int i;

    for (i = 0 ; i < RANGELIST_SIZE ; i++)
        if (range == rangeList[i].rangeEnum)
            return rangeList[i].maxValue;
    return 0.0;
}

double PpviGetMVRangeValue (PPVI_RANGES range)
{
	int i;

    for (i = 0 ; i < VMEAS_RANGELIST_SIZE ; i++)
        if (range == measureVRangeList[i].rangeEnum)
            return measureVRangeList[i].maxValue;
    return 0.0;
}

static int FindRangeEnumIndex (PPVI_RANGES range)
{
	int i;

    for (i = 0 ; i < RANGELIST_SIZE ; i++)
        if (range == rangeList[i].rangeEnum)
            return i;

    return -1;
}

PPVI_RANGES PpviFindIRangeEnum (double range)
{   // Current ranges only, PPVI_RANGE_AUTO indicated not found.
	int i;
    PPVI_RANGES rangeEnum = PPVI_RANGE_AUTO;
    range = fabs(range);
    if (range <= rangeList[0].maxValue)
        rangeEnum = PPVI_RANGE_5UA;
    else
        for (i = 1 ; i < 7 ; i++)
            if (range <= rangeList[i].maxValue && range > rangeList[i - 1].maxValue)
                rangeEnum = rangeList[i].rangeEnum;
    return rangeEnum;
}

PPVI_RANGES PpviFindVRangeEnum (double range)
{   // Voltage ranges only, PPVI_RANGE_AUTO indicated not found.
	int i;
    PPVI_RANGES rangeEnum = PPVI_RANGE_AUTO;

    range = fabs(range);
    if (range <= rangeList[7].maxValue)
        rangeEnum = PPVI_RANGE_2P5V;
    else
        for (i = 8 ; i < RANGELIST_SIZE ; i++)
            if (range <= rangeList[i].maxValue && range > rangeList[i - 1].maxValue)
                rangeEnum = rangeList[i].rangeEnum;
    return rangeEnum;
}

PPVI_RANGES PpviFindMVRangeEnum (double range)
{   // Voltage ranges only, PPVI_RANGE_AUTO indicated not found.
	int i;
    PPVI_RANGES rangeEnum = PPVI_RANGE_AUTO;

    range = fabs(range);
    if (range <= measureVRangeList[0].maxValue)
        rangeEnum = PPVI_RANGE_2P5V;
    else
        for (i = 1 ; i < VMEAS_RANGELIST_SIZE ; i++)
            if (range <= measureVRangeList[i].maxValue && range > measureVRangeList[i - 1].maxValue)
                rangeEnum = measureVRangeList[i].rangeEnum;
    return rangeEnum;
}

PpviHardwareStatus* PpviGetHs (UINT slot)
{
    PpviHardwareStatus* hs = NULL;
    slot = ValidPpviSlot (slot);

    if (slot != INVALIDSLOT)
    {
        StiPpviBoard* board = PpviGetTestHeadBoard (slot);
        if (board)
            hs = board->GetHs();
    }
    return hs;
}

BOOL PpviIsPpvi (UINT slot)
{
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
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

BOOL PpviIsIRangeValid (UINT slot, PPVI_RANGES range)
{   // Force Current range.
    BOOL validRange = PpviIsPpvi(slot);
    if (validRange)
        if (range < PPVI_RANGE_10A || range >= PPVI_RANGE_AUTO)
            validRange = FALSE;
    return validRange;
}

BOOL PpviIsVRangeValid (UINT slot, PPVI_RANGES range)
{   // Force Voltage Range.
    BOOL validRange = PpviIsPpvi(slot);
    if (validRange)
    {
        if (range > PPVI_RANGE_2P5V)
            validRange = FALSE;
    }
    return validRange;
}

BOOL PpviIsVRangeValidNoMod (UINT slot, PPVI_RANGES range)
{   // Force Voltage Range without Modulation.
    BOOL validRange = PpviIsPpvi(slot);
    if (validRange)
    {
        if (range > PPVI_RANGE_2P5V)
            validRange = FALSE;
        if (range >= PPVI_RANGE_X50_MOD_POS && range <= PPVI_RANGE_X5_MOD_NEG)
            validRange = FALSE;
    }
    return validRange;
}

BOOL PpviIsCVRangeValid (UINT slot, PPVI_RANGES range)
{   // Clamp voltage range.
    BOOL rangeValid = FALSE;
    if (range == PPVI_RANGE_100V)
        rangeValid = TRUE;
    if (! PpviIsPpvi(slot))
        rangeValid = FALSE;
    return rangeValid;
}

BOOL PpviIsCIRangeValid (UINT slot, PPVI_RANGES range)
{   // Clamp current range.
    return PpviIsIRangeValid (slot, range);
}

int FindMVRangeIndex (UINT slot, PPVI_RANGES range)
{   // Measure Voltage range.
    if (PpviIsPpvi(slot))
    {
        for (int j = 0 ; j < VMEAS_RANGELIST_SIZE ; j++)
            if (range == measureVRangeList[j].rangeEnum)
                return j;
        return -1;
    }
    return -1;
}

BOOL PpviIsMVRangeValid (UINT slot, PPVI_RANGES range)
{   // Measure Voltage range.
    return FindMVRangeIndex(slot, range) != -1;
}


static PPVI_RANGES GetCurrentMeasureRange (UINT slot, UINT pin)
{
//--------------------------------------------------------------------------------
// Get range from the shared memory hardware status data shadow.
// If the hardware status shadow is not set up, then use the register shadow.
//--------------------------------------------------------------------------------
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
    PPVI_RANGES range = PPVI_RANGE_AUTO;
    if (testHeadBoard)
	{
		const StiPpviShadow& shadow = testHeadBoard->GetShadow();
		if (shadow.GetMode(pin) == PPVI_MODE_CURRENT)
	        range = testHeadBoard->GetShadow().GetRange (pin);
		else
			range = testHeadBoard->GetShadow().GetIClampRange (pin);
	}
    else
    {
        range = PPVI_RANGE_10A;
//        range = BitsToRangeEnum (controlRegister);
    }
    return range;
}

static void ForceVClampPos(UINT slot, UINT pin, double value, PPVI_RANGES range)
{
	double unitsPerBit = (PpviGetRangeValue(range) / (double)0x0FFF);
	if (value < 0.0)
		value = - value;
	STEPREG clampValue = (STEPREG) (value / unitsPerBit);
    clampValue |= (((pin << 2) + 3) << 12);
    WriteRegister (slot, CLAMP_DAC, clampValue);
    WaitWithSlotWrite(5, slot);
}
  
static void ForceVClampNeg(UINT slot, UINT pin, double value, PPVI_RANGES range)
{
	double unitsPerBit = (PpviGetRangeValue(range) / (double)0x0FFF);
	if (value < 0.0)
		value = - value;
	STEPREG clampValue = (STEPREG) (value / unitsPerBit);
    clampValue |= (((pin << 2) + 2) << 12);
    WriteRegister (slot, CLAMP_DAC, clampValue);
    WaitWithSlotWrite(5, slot);
}

static void ForceIClampPos(UINT slot, UINT pin, double value, PPVI_RANGES range)
{
	double unitsPerBit = (PpviGetRangeValue(range) / (double)0x0FFF);
	if (value < 0.0)
		value = - value;
	STEPREG clampValue = (STEPREG) (value / unitsPerBit);
    clampValue |= (((pin << 2) + 1) << 12);
    WriteRegister (slot, CLAMP_DAC, clampValue);
    WaitWithSlotWrite(5, slot);
}
  
static void ForceIClampNeg(UINT slot, UINT pin, double value, PPVI_RANGES range)
{
	double unitsPerBit = (PpviGetRangeValue(range) / (double)0x0FFF);
	if (value < 0.0)
		value = - value;
	STEPREG clampValue = (STEPREG) (value / unitsPerBit);
    clampValue |= (((pin << 2) + 0) << 12);
    WriteRegister (slot, CLAMP_DAC, clampValue);
    WaitWithSlotWrite(5, slot);
}

static void ForceDac(UINT slot, UINT pin, double value, PPVI_RANGES range)
{
    StiPpviCalibration* calibration = GetCalibration(slot);
    if (calibration)
        if (PpviGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
        {
            double gain   = calibration->GetForceGain(pin, range);
            double offset = calibration->GetForceOffset(pin, range);
            value -= offset;
            value *= gain;
        }

    double unitsPerBit = ((PpviGetRangeValue(range) * 2.0) / (double)0xFFFF);
    int dacIntValue = (int) (value / unitsPerBit);
    if (dacIntValue >  32767)
	{
        dacIntValue =  32767;
		TraceDriver("Dac value over range corrected to maximum.");
	}
    if (dacIntValue < -32768)
	{
        dacIntValue = -32768;
		TraceDriver("Dac value under range corrected to minimum.");
	}
    STEPREG dacValue = (STEPREG)(dacIntValue + 32768);
    dacValue = - dacValue;
    dacValue--;
    UINT pinAddress = PP_FORCE_DAC_BASE + (pin * 2);
    WriteRegister (slot, pinAddress, dacValue);
}


static STISTATUS ForceBandWidth(UINT slot, UINT pin, double bandWidth)
{
    if (bandWidth != PPVI_BAND_NOCHANGE)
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
    STEPREG cmrDac = 0x0800;
    StiPpviCalibration* calibration = GetCalibration(slot);
    if (calibration)
        if (PpviGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
	        cmrDac = calibration->GetCMRDac(pin);
    WriteRegister(slot, CMR_DAC_BASE + pin, cmrDac);
}
  
//static void SetAnalogCMRDac (UINT slot, UINT pinHi, UINT pinLo)
//{   // Use register value from calibration.
//    STEPREG cmrDac = 0x8000;
//    StiPpviCalibration* calibration = GetCalibration(slot);
//    if (calibration)
//        if (PpviGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
//	        cmrDac = calibration->GetAnalogCMRDac(pinHi, pinLo);
//    WriteRegister(slot, ANALOG_CMR_DAC, cmrDac);
//}
  
//static void SetAnalogSpareDac (UINT slot)
//{   // Use register value from calibration.
//    STEPREG cmrDac = 0x8000;
//    StiPpviCalibration* calibration = GetCalibration(slot);
//    if (calibration)
//        if (PpviGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
//	        cmrDac = calibration->GetAnalogSpareDac();
//    WriteRegister(slot, ANALOG_SPARE_DAC, cmrDac);
//}
  
STISTATUS PpviSetCMR (UINT slot, UINT pin, STEPREG value)
{   // Use register value from calibration.
    pin  = ValidPpviPin  (slot, pin);
    STISTATUS status = STISTATUS_ERROR;
    if (pin != INVALIDPIN)
    {
        StiPpviCalibration* calibration = GetCalibration(slot);
        if (calibration)
        {
	        calibration->SetCMRDac(pin, value);
            status = STISTATUS_OK;
        }
    }
    return status;
}
  
STISTATUS PpviSetAnalogCMR (UINT slot, UINT pinHi, UINT pinLo, STEPREG value)
{   // Use register value from calibration.
    slot = ValidPpviSlot  (slot);
    STISTATUS status = STISTATUS_ERROR;
    if (slot != INVALIDSLOT)
    {
        StiPpviCalibration* calibration = GetCalibration(slot);
        if (calibration)
        {
	        calibration->SetAnalogCMRDac(pinHi, pinLo, value);
            status = STISTATUS_OK;
        }
    }
    return status;
}
  
STISTATUS PpviSetVMeterCMR (UINT slot, UINT pinHi, UINT pinLo, STEPREG value)
{   // Use register value from calibration.
    slot = ValidPpviSlot  (slot);
    STISTATUS status = STISTATUS_ERROR;
    if (slot != INVALIDSLOT)
    {
        StiPpviCalibration* calibration = GetCalibration(slot);
        if (calibration)
        {
	        calibration->SetVMeterCMRDac(pinHi, pinLo, value);
            status = STISTATUS_OK;
        }
    }
    return status;
}
  
STISTATUS PpviSetAnalogSpare (UINT slot, STEPREG value)
{   // Use register value from calibration.
    slot = ValidPpviSlot  (slot);
    STISTATUS status = STISTATUS_ERROR;
    if (slot != INVALIDSLOT)
    {
        StiPpviCalibration* calibration = GetCalibration(slot);
        if (calibration)
        {
	        calibration->SetAnalogSpareDac(value);
            status = STISTATUS_OK;
        }
    }
    return status;
}
  
STISTATUS PpviBoardInit (UINT slot)
{
  	STISTATUS status = STISTATUS_OK;
	int i,j;
    slot = ValidPpviSlot (slot);
    if (slot != INVALIDSLOT)
    {
		WriteRegister(slot, CLAMP_DAC, 0x800E);
        WaitWithSlotWrite(5, slot);
		WriteRegister(slot, CLAMP_DAC, 0x900F);
        WaitWithSlotWrite(5, slot);
		WriteRegister(slot, CLAMP_DAC, 0xA200);
        WaitWithSlotWrite(5, slot);

        for (i = 0 ; i < PPVI_PINS ; i++)
        {
            PpviGateOff (slot, i + 1, PPVI_GATEOFF_LOW_Z, FALSE);

            WriteRegister (slot, RANGE_BASE + i, 0x0003);
            ShadowAmpMeterCompensation(slot, i, FALSE);
            ShadowRange   (slot, i, PPVI_RANGE_10V, PPVI_MODE_VOLTAGE);
            ShadowSetMeasure(slot, i, PPVI_MODE_VOLTAGE, PPVI_RANGE_10V);
            WriteRegister (slot, POWER_CONFIG_BASE + i, 0x0005);
            ShadowPowerRails(slot, i, PPVI_RAIL_40V, PPVI_RAIL_40V);

            ForceDac      (slot, i, 0.0, PPVI_RANGE_10V);
            ShadowForce   (slot, i, 0.0);

            ForceIClampNeg  (slot, i, -0.0000005,   PPVI_RANGE_5UA);
            ShadowIClamps   (slot, i,  10.0, -10.0, PPVI_RANGE_5UA);
            ForceIClampPos  (slot, i,  0.0000005,   PPVI_RANGE_5UA);

            ForceVClampNeg  (slot, i, -10.0,        PPVI_RANGE_100V);
            ShadowVClamps   (slot, i,  10.0, -10.0, PPVI_RANGE_100V);
            ForceVClampPos  (slot, i,  10.0,        PPVI_RANGE_100V);

            ShadowConnection(slot, i, PPVI_DISCONNECTED, PPVI_GATE_SWITCH);

            for (j = 0 ; j <= PPVI_RELAY_CALIBRATION ; j++)
                ShadowRelay(slot, i, (PPVI_RELAY_SET)j, PPVI_RELAY_OPEN);
            for (j = PPVI_RELAY_HF_TO_HS ; j <= PPVI_RELAY_HS_TO_MS ; j++)
                ShadowRelay(slot, i, (PPVI_RELAY_SET)j, PPVI_RELAY_CLOSE);
            for (j = 0 ; j <= PPVI_RELAY_MOD_ANA4 ; j++)
                ShadowModRelay(slot, i, (PPVI_MOD_RELAY)j, PPVI_RELAY_OPEN);

            WriteRegister(slot, BANDWIDTH_BASE + i, 0x0000);
            ShadowBandWidth(slot, i , 5300.0);
            SetCMRDac (slot, i);   // Uses Cal factor.
        }

        WriteRegister (slot, GATE_CONTROL, 0x0008);
        ShadowGateControl(slot, PPVI_CPU, PPVI_LEVEL, SYNCBUS_LINE_1);
        WriteRegister (slot, GATE_TIME,     0x0000);
        WriteRegister (slot, GATE_TIME + 1, 0x0000);
        ShadowGateTime(slot, 0.0);

        WriteRegister (slot, WATCHDOG_RESET,    0x0003);
        WriteRegister (slot, RELAY_FORCE_SENSE, 0xFFFF);
        WriteRegister (slot, RELAY_CAL_MOD,     0xFFFF);
        ShadowGSRelays(slot, PPVI_RELAY_OPEN);

// pwr up problem
    	WriteRegister (slot, PPVI_SYNCBUS_CONTROL,  0x0011);

    	WriteRegister (slot, PPVI_SYNCBUS_CONTROL,  0x0000);
        WriteRegister (slot, MUX_CONTROL_REGISTER1, 0x0000);
        WriteRegister (slot, MUX_CONTROL_REGISTER2, 0x0000);
        WriteRegister (slot, PPVI_CONTROL_STATUS,   0x0007); // Relay, alarm, and ExtReset enable.
        PpviSyncShadow  (slot);
    }
    else
        status = STISTATUS_ERROR;
    return status;
}

STISTATUS PpviChannelInit (UINT* slots, UINT* pins, UINT pinCount)
{
  	STISTATUS status = STISTATUS_OK;
	UINT i;
    for (i = 0 ; i < pinCount ; i++)
    {
        UINT slot = slots[i];
        UINT pin  = pins [i];
        slot = ValidPpviSlot (slot);
        if (slot != INVALIDSLOT)
        {
            PpviSetVoltage (slot, pin, 0.0, PPVI_RANGE_10V, 5300.0, FALSE);
            PpviGateOff    (slot, pin, PPVI_GATEOFF_LOW_Z, FALSE);
            PpviSetVClamps (slot, pin, 10.0, -10.0, PPVI_RANGE_100V);
            PpviSetIClamps (slot, pin, 10.0, -10.0, PPVI_RANGE_5UA);
            PpviDisconnect (slot, pin);
            PpviDisconnectMeasureSense (slot, pin);
            PpviConnectLocalGroundSense(slot, PPVI_RELAY_OPEN);
            PpviSetRelays  (slot, pin, PPVI_RELAY_OPEN, PPVI_RELAY_CALIBRATION);
            PpviSetPowerRails(slot, pin, PPVI_RAIL_40V, PPVI_RAIL_40V);
            PpviSetMeasure (slot, pin, PPVI_MODE_VOLTAGE, PPVI_RANGE_10V);
        }
        else
            status = STISTATUS_ERROR;
    }
    return status;
}

static void ShadowBoardTemperature (UINT slot, int thermometer, double temperature)
{
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowBoardTemperature (thermometer - 1, temperature);
}

static int ShadowFIFOCount (UINT slot, int countRegister)
{   // also converts register count value to unread samples.
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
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
    StiPpviBoard* board = PpviGetTestHeadBoard (slot);
    if (board)
        if (board->GetShadow().IsAnyMeasureSetupOnBoard())
            return FALSE;
    return TRUE;
}

int PpviFIFOCount (UINT slot, UINT chan=0) // SPR114552_DROTH 
{ 
    int count = -1;
    
    slot = ValidPpviSlot (slot);
    if (slot == INVALIDSLOT)
	return -1;
	
    STEPREG regCount;
    ReadRegister (slot, SAMPLE_COUNT, &regCount);
    count = regCount;
    return ShadowFIFOCount (slot, count);
}

/* SPR114552_DROTH
static int PpviFIFOCount (UINT slot)
{   // Could be API.
    int count = -1;
    slot = ValidPpviSlot (slot);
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

BOOL PpviSyncShadow (UINT slot)
{
    BOOL done = FALSE;
    if (! IsSeqRecording() && ! IsSeqRunning()) 
    {
        PpviClearClampAlarms(slot);
        for (int i = 1 ; i <= PPVI_PINS ; i++)
        {
            PpviClampAlarms(slot, i);
            PpviGateAlarms (slot, i);
        }
        if (! IsHWEmulating())
        {
            double boardTemperature = SbaReadTemperature (slot, 1, 1);
            ShadowBoardTemperature (slot, 1, boardTemperature);
            boardTemperature = SbaReadTemperature (slot, 2, 1);
            ShadowBoardTemperature (slot, 2, boardTemperature);
            boardTemperature = SbaReadTemperature (slot, 3, 1);
            ShadowBoardTemperature (slot, 3, boardTemperature);
            PpviFIFOCount (slot);
        }
        if (MeasureFIFOEmpty(slot))
            PpviIsHighPowerOn(slot);
        done = TRUE;
    }
    return done;
}

STISTATUS PpviBoardReset (UINT slot)
{
  	STISTATUS status = STISTATUS_OK;
    slot = ValidPpviSlot (slot);
    if (slot != INVALIDSLOT)
    {
        SetBits  (slot, PPVI_CONTROL_STATUS, 0x8000);
        ClearBits(slot, PPVI_CONTROL_STATUS, 0x8000);
        StiPpviBoard* board = PpviGetTestHeadBoard (slot);
        if (board)
            board->ResetRegisterShadow();
    }
    else
        status = STISTATUS_ERROR;

    return status;
}

static STEPREG GetIRangeReg (UINT slot, UINT pin)
{
    STEPREG rangeReg = 0x0000;
    StiPpviBoard* board = PpviGetTestHeadBoard(slot);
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

static STISTATUS PpviSetVoltageRange(UINT slot, UINT pin, PPVI_RANGES vRange, double bandWidth, BOOL ampMeterCompensation)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidPpviPin  (slot, pin);

    if (pin != INVALIDPIN && PpviIsVRangeValid (slot, vRange) && bandWidth <= VMODE_MAX_BANDWIDTH)
    {
        int vRangeIndex = FindRangeEnumIndex(vRange);
        if (vRangeIndex >= 0)
        {
            STEPREG rangeReg = GetIRangeReg(slot, pin);
            rangeReg |= rangeList[vRangeIndex].registerMask;
            if (ampMeterCompensation)
                rangeReg |= 0x8000;
            WriteRegister (slot, RANGE_BASE + pin, rangeReg);
            ShadowRange (slot, pin, vRange, PPVI_MODE_VOLTAGE);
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

static STISTATUS PpviSetCurrentRange(UINT slot, UINT pin, PPVI_RANGES iRange, double bandWidth, BOOL ampMeterCompensation)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidPpviPin  (slot, pin);

    if (pin != INVALIDPIN && PpviIsIRangeValid (slot, iRange))
    {
        int rangeIndex = FindRangeEnumIndex(iRange);
        if (rangeIndex != -1)
        {
            int bandWidthIndex = FindBandWidthIndex(fabs(bandWidth));
            if (bandWidth == PPVI_BAND_NOCHANGE)
            {
                StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
	        	if (testHeadBoard)
                    bandWidthIndex = FindBandWidthIndex(fabs(testHeadBoard->GetShadow().GetBandWidth(pin)));
            }
            STEPREG rangeReg = rangeList[rangeIndex].registerMask;
            if (ampMeterCompensation)
                rangeReg |= 0x8000;
            WriteRegister (slot, RANGE_BASE + pin, rangeReg);
            ShadowRange (slot, pin, rangeList[rangeIndex].rangeEnum, PPVI_MODE_CURRENT);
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

STISTATUS PpviSetVClamps (UINT   slot, 
                          UINT   pin, 
                          double vClampHi,
                          double vClampLo,
                          PPVI_RANGES vClampRange)
{
//--------------------------------------------------------------------------------
// Set the voltage clamps.  There is only one voltage clamp range.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    pin  = ValidPpviPin  (slot, pin);
    vClampRange = PPVI_RANGE_100V;  // Override with only real choice.
    BOOL validClamps = (vClampRange == PPVI_RANGE_100V);

    if (validClamps && pin != INVALIDPIN)
    {
        ForceVClampPos(slot, pin, vClampHi, PPVI_RANGE_100V);
        ForceVClampNeg(slot, pin, vClampLo, PPVI_RANGE_100V);
        ShadowVClamps (slot, pin, vClampHi, vClampLo, vClampRange);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE8));
        status = STISTATUS_ERROR;
    }

    return status;
}

STISTATUS PpviSetIClamps (UINT   slot, 
                          UINT   pin, 
                          double iClampHi,
                          double iClampLo,
                          PPVI_RANGES iClampRange)
{
//--------------------------------------------------------------------------------
// Set the clamps by percentage of range, and change range.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    pin  = ValidPpviPin  (slot, pin);
    BOOL validClamps = CheckIClamps (iClampHi, iClampLo);
    iClampHi = AdjustICurrentClamp (iClampHi);
    iClampLo = AdjustICurrentClamp (iClampLo);
    if (iClampRange == PPVI_RANGE_AUTO || iClampRange == PPVI_RANGE_NO_CHANGE)
        iClampRange = PPVI_RANGE_NO_CHANGE;
    else if (validClamps)
        validClamps = PpviIsIRangeValid (slot, iClampRange);

    if (validClamps && pin != INVALIDPIN)
    {
        ForceIClampPos(slot, pin, iClampHi, PPVI_RANGE_100V);
        ForceIClampNeg(slot, pin, iClampLo, PPVI_RANGE_100V);
        ShadowIClamps (slot, pin, iClampHi, iClampLo, iClampRange);
        if (PpviIsIRangeValid(slot, iClampRange))
        {
            STEPREG rangeReg = GetShadowedRegister(slot, RANGE_BASE + pin);
            rangeReg &= 0x000F;
            int iRangeIndex = FindRangeEnumIndex(iClampRange);
            rangeReg |= (rangeList[iRangeIndex].registerMask & 0xFF00);
	    	WriteRegister(slot, RANGE_BASE + pin, rangeReg);
            ReShadowIRange(slot, pin, rangeList[iRangeIndex].rangeEnum);
        }        
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE8));
        status = STISTATUS_ERROR;
    }

    return status;
}

STISTATUS PpviSetVoltage (UINT   slot, 
                          UINT   pin, 
                          double forceVoltage,
                          PPVI_RANGES vRange,
                          double bandWidth,
                          BOOL ampMeterCompensation)
{
//--------------------------------------------------------------------------------
// Set range to the best choice, and then set the force Dac.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    pin  = ValidPpviPin  (slot, pin);
    if (vRange == PPVI_RANGE_AUTO)  // AutoRange
        vRange = PpviFindVRangeEnum (forceVoltage);
    double vRangeValue = PpviGetRangeValue (vRange);
    BOOL validMag = CheckMagnitude (forceVoltage, vRangeValue);

    if (validMag && pin != INVALIDPIN && bandWidth <= VMODE_MAX_BANDWIDTH)
    {
        BOOL slowSet = TRUE;
        BOOL record = FALSE;
        BOOL sb2Queue = FALSE;
        if (! IsSeqRecording())
            slowSet = IsStateChanged (slot, pin, PPVI_MODE_VOLTAGE, vRange, bandWidth, ampMeterCompensation);
        if (slowSet)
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
            status = PpviSetVoltageRange (slot, pin + 1, vRange, bandWidth, ampMeterCompensation);
        ForceDac(slot, pin, forceVoltage, vRange);
        if (sb2Queue)
            HoldStepBusQueue (FALSE);
        if (record)
            SeqStartHandle(SeqEndRecording());
        ShadowForce(slot, pin, forceVoltage);
        if (record)
            SeqFastWaitFor(0.02);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE8));
        status = STISTATUS_ERROR;
    }

    return status;
}

STISTATUS PpviSetCurrent (UINT   slot, 
                          UINT   pin, 
                          double forceCurrent,
                          PPVI_RANGES iRange,
                          double bandWidth,
                          BOOL ampMeterCompensation)
{
//--------------------------------------------------------------------------------
// Set range to the best choice, and then set the force Dac.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    pin  = ValidPpviPin  (slot, pin);
    if (iRange == PPVI_RANGE_AUTO)  // AutoRange
        iRange = PpviFindIRangeEnum (fabs (forceCurrent));
    double iRangeValue = PpviGetRangeValue (iRange);
    BOOL validMag    = CheckMagnitude (forceCurrent, iRangeValue);

    if (validMag && pin != INVALIDPIN)
    {
        BOOL slowSet = TRUE;
        BOOL record = FALSE;
        BOOL sb2Queue = FALSE;
        if (! IsSeqRecording())
            slowSet = IsStateChanged (slot, pin, PPVI_MODE_CURRENT, iRange, bandWidth, ampMeterCompensation);
        if (slowSet)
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
            status = PpviSetCurrentRange (slot, pin + 1, iRange, bandWidth, ampMeterCompensation);
        else
            ShadowRange (slot, pin, iRange, PPVI_MODE_CURRENT);
        ForceDac(slot, pin, forceCurrent, iRange);
        if (sb2Queue)
            HoldStepBusQueue (FALSE);
        if (record)
            SeqStartHandle(SeqEndRecording());
        ShadowForce(slot, pin, forceCurrent);
        if (record)
            SeqFastWaitFor(0.02);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE9));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS PpviSetBandWidth (UINT   slot, 
                            UINT   pin, 
                            double bandWidth)
{
//--------------------------------------------------------------------------------
// Set only bandwidth.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    pin  = ValidPpviPin  (slot, pin);
    if (pin != INVALIDPIN)
    {
        PPVI_CHANNEL_MODE mode = PPVI_MODE_VOLTAGE;
        StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
        if (testHeadBoard)
            mode = testHeadBoard->GetShadow().GetMode(pin);
        if (mode == PPVI_MODE_VOLTAGE && bandWidth > VMODE_MAX_BANDWIDTH)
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

STISTATUS PpviSetMeasure (UINT   slot, 
                          UINT   pin, 
                          PPVI_CHANNEL_MODE measureMode, 
                          PPVI_RANGES measureRange)
{
//--------------------------------------------------------------------------------
// Setup the shadow to remember the type for measurement that will be made later.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    pin  = ValidPpviPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        if (measureMode == PPVI_MODE_VOLTAGE || measureMode == PPVI_MODE_DIFFERENTIAL)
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
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
    if (testHeadBoard)
        for (i = 0 ; i < samples && testHeadBoard->GetFifoQueueCount() ; i++)
        {
            results[i] = testHeadBoard->GetNextFifoValue();
            ShadowIncrementReadCount (slot);
        }
    return i;
}

STISTATUS PpviWaitForFifoCount (UINT slot, int unreadWaitTillCount, double timeout)
{
    if (! IsHWEmulating ())
    {
        STEPREG fifoCount;
        int unreadActualCount;
        double timeoutTime = 0.0;
        double timeoutWarningTime = 0.0;

        ReadRegister (slot, SAMPLE_COUNT, &fifoCount);
        unreadActualCount = ShadowFIFOCount (slot, fifoCount);
        while (unreadActualCount < unreadWaitTillCount && BusNotDead (fifoCount) && timeoutTime < timeout)
        {
            ReadRegister (slot, SAMPLE_COUNT, &fifoCount);
            unreadActualCount = ShadowFIFOCount (slot, fifoCount);
            timeoutTime += VI_READ_TIMEOUT_TIME_INC;
            timeoutWarningTime += VI_READ_TIMEOUT_TIME_INC;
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
            char message[512];
            sprintf (message, "Timeout while waiting for FIFO count (%d samples, %lf secs).", unreadWaitTillCount, timeout);
            TraceDriver (message);
            return STISTATUS_ERROR;
        }
        PpviWaitForMeasure (slot, timeout);   // Have to wait for the standard ready bit, which lags the FIFO count by the sample interval.
    }
    return STISTATUS_OK;
}

STISTATUS PpviWaitForMeasure (UINT slot, double timeout)
{
    if (! IsHWEmulating ())
    {	// This will hang when SBI board is present and test head is powered off.
        STEPREG readStatus;
        double timeoutTime = 0.0;
        double timeoutWarningTime = 0.0;
        ReadRegister (slot, PPVI_CONTROL_STATUS, &readStatus);
        while (readStatus & 0x0400 && BusNotDead (readStatus) && timeoutTime < timeout)
        {
            ReadRegister (slot, PPVI_CONTROL_STATUS, &readStatus);
            timeoutTime += VI_READ_TIMEOUT_TIME_INC;
            timeoutWarningTime += VI_READ_TIMEOUT_TIME_INC;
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
        else if (timeoutTime >= timeout)
        {
            char message[512];
            sprintf (message, "Timeout while waiting for FIFO ready (%lf secs).", timeout);
            TraceDriver (message);
            return STISTATUS_ERROR;
        }	
    }
    return STISTATUS_OK;
}

static STISTATUS PpviReadMeasuredData (UINT slot, STEPREG* results, int samples)
{
    STEPREG readStatus;
	BOOL testHeadPresent = ! IsHWEmulating ();
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
    int setupSamples = samples;
    if (testHeadBoard)
        setupSamples = testHeadBoard->GetSetupSampleCount();

    int samplesFromQueue = LoadFromQueue (slot, results, samples);
    if (samples == samplesFromQueue)
        return STISTATUS_OK;

    if (PpviWaitForMeasure (slot, VI_READ_TIMEOUT_TIME) == STISTATUS_ERROR)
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
    ClearPipeLine(slot, PP_DATAFIFO);
    for (i = samplesFromQueue ; i < setupSamples ; i++)
    {
        ReadRegister (slot, PP_DATAFIFO, &rawData, FALSE);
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
            ReadRegister (slot, PPVI_CONTROL_STATUS, &readStatus);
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
    if (samples > PPVI_FIFO_SIZE)
    {
        MakeSampleError (samples, PPVI_FIFO_SIZE);
        samples = PPVI_FIFO_SIZE;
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
    if (samples <= 1)
        period = SAMPLE_PERIOD_MINIMUM;
    if (period < SAMPLE_PERIOD_MINIMUM)
    {
        MakePeriodError (period, SAMPLE_PERIOD_MINIMUM);
        period = SAMPLE_PERIOD_MINIMUM;
    }
    if (period > SAMPLE_PERIOD_MAXIMUM)
    {
        MakePeriodError (period, SAMPLE_PERIOD_MAXIMUM);
        period = SAMPLE_PERIOD_MAXIMUM;
    }
    return period;
}

STISTATUS PpviMeasureIntoFifo(UINT slot)
{    // Enable mode 1 measure from last setup.
    STISTATUS status = STISTATUS_OK;
    slot  = ValidPpviSlot  (slot);
    if (slot != INVALIDSLOT)
    {
        WriteRegister (slot, PPVI_CONTROL_STATUS, 0x0403);
        if (IsSeqRecording())
        {
            SeqIncrementMeasureTag (slot);
        }
        else
        {
            StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
            if (testHeadBoard)
                testHeadBoard->DuplicateMeasureTag();
        }
    }
    else
        status = STISTATUS_ERROR;
    return status;
}

STISTATUS PpviClearFifo(UINT slot)
{
   STISTATUS status = STISTATUS_OK;
   StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
      
   if (testHeadBoard)
   {
      testHeadBoard->ResetMeasureTags();
      testHeadBoard->ResetFifoQueue  ();
      testHeadBoard->ShadowClearReadCount ();
      WriteRegister (slot, PPVI_CONTROL_STATUS, 0x3003); // Reset FIFO.
   }

   return (status);
}

STISTATUS PpviMeasureSetup(UINT slot, UINT pin, UINT pinDiff, PPVI_MEASURE_MODE measureMode, 
                           int samples, double period, SYNCBUS_LINE line, BOOL resetFifo)
{
	STEPREG cmrDac = 0x8000;
    STISTATUS status = STISTATUS_OK;
    pin  = ValidPpviPin  (slot, pin);
    if (pin != INVALIDPIN)
    {
        BOOL startMode1 = TRUE;
        if (samples == 0)
            startMode1 = FALSE;
        samples = ValidSamples (samples);
        period  = ValidPeriod  (samples, period);
        StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
        
        if (resetFifo && testHeadBoard)
        {
            testHeadBoard->ResetMeasureTags();
            testHeadBoard->ResetFifoQueue  ();
            testHeadBoard->ShadowClearReadCount ();
        }

        PPVI_CHANNEL_MODE mode = PPVI_MODE_VOLTAGE;
        PPVI_RANGES measureRange = PPVI_RANGE_100V;
        if (testHeadBoard)
        {
            if (samples + testHeadBoard->GetSetupSampleCount() > PPVI_FIFO_SIZE)
            {   // Make sure the total FIFO size has not been exceeded.
                MakeSampleError(samples, PPVI_FIFO_SIZE - testHeadBoard->GetSetupSampleCount());
                samples = PPVI_FIFO_SIZE - testHeadBoard->GetSetupSampleCount();
            }
            mode         = testHeadBoard->GetShadow().GetMeasureMode(pin);
            measureRange = testHeadBoard->GetShadow().GetMeasureRange(pin);
        }
        if (mode == PPVI_MODE_DIFFERENTIAL)
        {
            pinDiff = ValidPpviPin  (slot, pinDiff);
            if (pinDiff == INVALIDPIN)
                return STISTATUS_ERROR;
        }

        STEPREG mux1 = 0x0000;
        STEPREG mux2 = 0x0000;
        if (mode == PPVI_MODE_CURRENT)
        {
            mux1  = 0x4506 + pin;
            measureRange = GetCurrentMeasureRange (slot, pin);
        }
		else if (mode == PPVI_MODE_VMETER_LS)
		{
			mux1 = 0x0504;
			if (pin == 0)
			{
				mux2 = 0x0402;
			} else {
				mux2 = 0x0503;
			}
			measureRange = PPVI_RANGE_10V;
			StiPpviCalibration* calibration = GetCalibration(slot);
			if (calibration)
    			if (PpviGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
					cmrDac = calibration->GetVMeterCMRDac( pin, pin);
		}
		else if (mode == PPVI_MODE_VMETER_HS)
		{
			mux1 = 0x0504;
			if (pin == 0)
			{
				mux2 = 0x0002;
			} else {
				mux2 = 0x0103;
			}
			measureRange = PPVI_RANGE_10V;
			StiPpviCalibration* calibration = GetCalibration(slot);
			if (calibration)
    			if (PpviGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
					cmrDac = calibration->GetVMeterCMRDac( pin, pin);
		}
        else if (mode == PPVI_MODE_POS_RAIL)
        {
            mux1 = ((0x0008 + pin * 2) << 8) + 5;
            mux2 = GetShadowedRegister(slot, MUX_CONTROL_REGISTER2);
            measureRange = PPVI_RANGE_10V;
        }
        else if (mode == PPVI_MODE_NEG_RAIL)
        {
            mux1 = ((0x0009 + pin * 2) << 8) + 5;
            mux2 = GetShadowedRegister(slot, MUX_CONTROL_REGISTER2);
            measureRange = PPVI_RANGE_10V;
        }
        else if (mode == PPVI_MODE_VOLTAGE)
        {
            int rangeIndex = FindMVRangeIndex(slot, measureRange);
            mux1 = measureVRangeList[rangeIndex].singleRegisterMask1;
            mux2 = measureVRangeList[rangeIndex].singleRegisterMask2;
            if (measureRange < PPVI_RANGE_10V)
            {   // 12.5 - 100 V
                mux1 |= pin << 8;
                mux1 |= pin;
            }
            else
            {   // 1.25 - 10 V
                mux2 |= pin << 8;
                mux2 |= pin;
            }
        }
        else if (mode == PPVI_MODE_DIFFERENTIAL)
        {
            int rangeIndex = FindMVRangeIndex(slot, measureRange);
            mux1 = measureVRangeList[rangeIndex].diffRegisterMask1;
            mux2 = measureVRangeList[rangeIndex].diffRegisterMask2;
            if (measureRange < PPVI_RANGE_10V)
            {   // 12.5 - 100 V
                mux1 |= pinDiff << 8;
                mux1 |= pin;
            }
            else
            {   // 1.25 - 10 V
                mux2 |= pinDiff << 8;
                mux2 |= pin;
            }
			StiPpviCalibration* calibration = GetCalibration(slot);
			if (calibration)
    			if (PpviGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
	        		cmrDac = calibration->GetAnalogCMRDac(pin, pinDiff);
        }
        STEPREG shadowedMux1 = GetShadowedRegister(slot, MUX_CONTROL_REGISTER1);
        STEPREG shadowedMux2 = GetShadowedRegister(slot, MUX_CONTROL_REGISTER2);
        if (IsSeqRecording())
        {
			WriteRegister(slot, ANALOG_CMR_DAC, cmrDac);
            WriteRegister (slot, MUX_CONTROL_REGISTER1, mux1);
            WriteRegister (slot, MUX_CONTROL_REGISTER2, mux2);
            SeqWait(0.000005);
            SeqMakeMeasureTag (slot, (pinDiff << 21) + (pin << 20) + (mode << 17) + (measureRange << 12) + samples);
        }
        else
        {
            if (shadowedMux1 != mux1 || shadowedMux2 != mux2)
            {
				WriteRegister(slot, ANALOG_CMR_DAC, cmrDac);
                WriteRegister (slot, MUX_CONTROL_REGISTER1, mux1);
                WriteRegister (slot, MUX_CONTROL_REGISTER2, mux2);
                WaitWithSlotWrite(5, slot);
            }
            if (testHeadBoard)
                testHeadBoard->AddMeasureTag(pin, pinDiff, mode, measureRange, samples);
        }

        int aSamples = samples;
        if (aSamples == 0)
            aSamples = 1;

		if (measureMode == PPVI_SYNC)
		{  // fix Mode 3 FPGA lockup
			WriteRegister (slot, AVERAGE_NUMBER, 0);
			WriteRegister (slot, AVERAGE_DELAY, 0);
		} else {
				WriteRegister (slot, AVERAGE_NUMBER, aSamples);
        		UINT delay = (UINT) (period / SAMPLE_PERIOD_RESOLUTION);
			  	WriteRegister (slot, AVERAGE_DELAY, delay);
		}

		mux1 = 0x0000;
		if (measureMode == PPVI_ASYNC_TRIGGER)
			mux1 = 0x0010 + line;
		if (measureMode == PPVI_SYNC)
			mux1 = 0x0018 + line;
        shadowedMux1 = GetShadowedRegister(slot, PPVI_SYNCBUS_CONTROL);
        if (shadowedMux1 != mux1 || IsSeqRecording())
		{
            WriteRegister (slot, PPVI_SYNCBUS_CONTROL, mux1);
            WaitWithSlotWrite(5, slot);
		}
        if (resetFifo)
            WriteRegister (slot, PPVI_CONTROL_STATUS, 0x3003); // Reset FIFO.
        if (measureMode == PPVI_INTERNAL && startMode1)
        {   // Set up the Mode 1 FIFO.    
            WriteRegister (slot, PPVI_CONTROL_STATUS, 0x0403); // Enable mode 1 measure.
        }
        ShadowMeasureSetup(slot, pin, samples, period, measureMode, line);
    }
    else
        status = STISTATUS_ERROR;
    return status;
}

STISTATUS PpviMeasureCurrent(UINT slot, UINT pin, double* results, int samples, double period)
{
    PpviSetMeasure(slot, pin, PPVI_MODE_CURRENT, PPVI_RANGE_10V);
    STISTATUS status = PpviMeasureSetup(slot, pin, 0, PPVI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
    if (status == STISTATUS_OK)
        status = PpviReadMeasured (slot, results, samples);
    return status;
}

double    PpviMeasureAverageCurrent(UINT slot, UINT pin, int samples, double period)
{
    double result = 0.0;
    PpviSetMeasure(slot, pin, PPVI_MODE_CURRENT, PPVI_RANGE_10V);
    STISTATUS status = PpviMeasureSetup(slot, pin, 0, PPVI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
    if (status == STISTATUS_OK)
        result = PpviReadMeasuredAverage (slot, samples);
    return result;
}

STISTATUS PpviMeasureVoltage(UINT slot, UINT pin, double* results, PPVI_RANGES measureRange, int samples, double period)
{
    PpviSetMeasure(slot, pin, PPVI_MODE_VOLTAGE, measureRange);
    STISTATUS status = PpviMeasureSetup(slot, pin, 0, PPVI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
    if (status == STISTATUS_OK)
        status = PpviReadMeasured (slot, results, samples);
    return status;
}

double    PpviMeasureAverageVoltage(UINT slot, UINT pin, PPVI_RANGES measureRange, int samples, double period)
{
    double result = 0.0;
    PpviSetMeasure(slot, pin, PPVI_MODE_VOLTAGE, measureRange);
    STISTATUS status = PpviMeasureSetup(slot, pin, 0, PPVI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
    if (status == STISTATUS_OK)
        result = PpviReadMeasuredAverage (slot, samples);
    return result;
}

STISTATUS PpviMeasureVMeter(UINT slot, UINT pin, double* results, PPVI_CHANNEL_MODE meterMode, int samples, double period)
{
    // check meter mode.
    PpviSetMeasure(slot, pin, meterMode, PPVI_RANGE_10V);
    STISTATUS status = PpviMeasureSetup(slot, pin, 0, PPVI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
    if (status == STISTATUS_OK)
        status = PpviReadMeasured (slot, results, samples);
    return status;
}

double    PpviMeasureAverageVMeter(UINT slot, UINT pin, PPVI_CHANNEL_MODE meterMode, int samples, double period)
{
    double result = 0.0;
    PpviSetMeasure(slot, pin, meterMode, PPVI_RANGE_10V);
    STISTATUS status = PpviMeasureSetup(slot, pin, 0, PPVI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
    if (status == STISTATUS_OK)
        result = PpviReadMeasuredAverage (slot, samples);
    return result;
}

STISTATUS PpviMeasureDifferential(UINT slot, UINT pinHi, UINT pinLo, double* results, PPVI_RANGES measureRange, int samples, double period)
{
    PpviSetMeasure(slot, pinHi, PPVI_MODE_DIFFERENTIAL, measureRange);
    STISTATUS status = PpviMeasureSetup(slot, pinHi, pinLo, PPVI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
    if (status == STISTATUS_OK)
        status = PpviReadMeasured (slot, results, samples);
    return status;
}

double PpviMeasureAverageDifferential(UINT slot, UINT pinHi, UINT pinLo, PPVI_RANGES measureRange, int samples, double period)
{
    double result = 0.0;
    PpviSetMeasure(slot, pinHi, PPVI_MODE_DIFFERENTIAL, measureRange);
    STISTATUS status = PpviMeasureSetup(slot, pinHi, pinLo, PPVI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
    if (status == STISTATUS_OK)
        result = PpviReadMeasuredAverage (slot, samples);
    return result;
}

double PpviMeasureRail (UINT slot, UINT pin, PPVI_CHANNEL_MODE meterMode, int samples, double period)
{   // Average
    double result = 0.0;
    PpviSetMeasure(slot, pin, meterMode, PPVI_RANGE_10V);
    STISTATUS status = PpviMeasureSetup(slot, pin, 0, PPVI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
    if (status == STISTATUS_OK)
        result = PpviReadMeasuredAverage (slot, samples);
    return result;
}

static UINT TagToPin (PPVI_MEASURE_TAG tag)
{
//---------------------------------------------------------------------------
// Measure Tag Format:  XXXDXXXP MMMRRRRR
// X = spare, P = pin, D = diff pin, M = measure mode, R = measure range.
//---------------------------------------------------------------------------
    return (tag & 0x0100) >> 8;
}

static UINT TagToPinDiff (PPVI_MEASURE_TAG tag)
{
    return (tag & 0x1000) >> 12;
}

static PPVI_CHANNEL_MODE TagToMode (PPVI_MEASURE_TAG tag)
{
    return (PPVI_CHANNEL_MODE) ((tag & 0x00E0) >> 5);
}

static PPVI_RANGES TagToRange (PPVI_MEASURE_TAG tag)
{
    return (PPVI_RANGES) (tag & 0x001F);
}

static double ScaleVoltageFifoValue (UINT slot, UINT pin, PPVI_RANGES range, STEPREG fifoValue)
{
    double result = INVALID_FLOAT;
    double gain = 1.0;
    double offset = 0.0;
    StiPpviCalibration* calibration = GetCalibration(slot);
    if (calibration)
        if (PpviGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
        {
	        gain = calibration->GetMeasureGain(pin, range);
		    offset = calibration->GetMeasureOffset(pin, range);
        }

    // Scale the data
    double unitsPerBit = ((PpviGetMVRangeValue(range) * 2.0) / (double)0xFFFF);
    result = (short) fifoValue * unitsPerBit * (-1.0);
    result -= offset;
    result *= gain;
    return result;
}

static double ScaleCurrentFifoValue (UINT slot, UINT pin, PPVI_RANGES range, STEPREG fifoValue)
{
    double result = INVALID_FLOAT;
    double gain = 1.0;
    double offset = 0.0;
    StiPpviCalibration* calibration = GetCalibration(slot);
    if (calibration)
        if (PpviGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
	    {
	        gain = calibration->GetMeasureGain(pin, range);
    		offset = calibration->GetMeasureOffset(pin, range);
	    }

    // Scale the data
    double unitsPerBit = ((PpviGetRangeValue(range) * 2.0) / (double)0xFFFF);
    result = (short) fifoValue * unitsPerBit * (-1.0);
    result -= offset;
    result *= gain;
    return result;
}

static double ScaleDifferentialFifoValue (UINT slot, UINT pinHi, UINT pinLo, PPVI_RANGES range, STEPREG fifoValue)
{
    double result = INVALID_FLOAT;
    double gainHi = 1.0;
    double offsetHi = 0.0;
    double gainLo = 1.0;
    double offsetLo = 0.0;
    StiPpviCalibration* calibration = GetCalibration(slot);
    if (calibration)
        if (PpviGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
        {
	        gainHi   = calibration->GetMeasureGain  (pinHi, range);
		    offsetHi = calibration->GetMeasureOffset(pinHi, range);
	        gainLo   = calibration->GetMeasureGain  (pinLo, range);
		    offsetLo = calibration->GetMeasureOffset(pinLo, range);
	    }

    // Scale the data
    double unitsPerBit = ((PpviGetMVRangeValue(range) * 2.0) / (double)0xFFFF);
    result = (short) fifoValue * unitsPerBit * (-1.0);
    result -= offsetHi;
	// result += offsetLo;
    result *= (gainHi + gainLo) / 2;
    return result;
}

static double ScaleVMeterFifoValue (UINT slot, UINT pin, PPVI_CHANNEL_MODE mode, PPVI_RANGES range, STEPREG fifoValue)
{
    double result = INVALID_FLOAT;
    double gain = 1.0;
    double offset = 0.0;
    StiPpviCalibration* calibration = GetCalibration(slot);
    if (calibration)        // Using the 
        if (PpviGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
	    {
	        // gain   = calibration->GetMeasureGain  (pin, PPVI_RANGE_10V);
		    // offset = calibration->GetMeasureOffset(pin, PPVI_RANGE_10V);
			gain   = calibration->GetVMeterGain  (pin, PPVI_RANGE_10V);
			offset = calibration->GetVMeterOffset(pin, PPVI_RANGE_10V);
        }

    // Scale the data
    double unitsPerBit = ((10.0 * 2.0) / (double)0xFFFF);
    result = (short) fifoValue * unitsPerBit * (-1.0);
    result -= offset;
    result *= gain;
//    if (mode == PPVI_MODE_VMETER_HS)
//        result = - result;
    return result;
}

static double ScaleRailFifoValue (UINT slot, UINT pin, PPVI_RANGES range, STEPREG fifoValue)
{
    // Scale the data
    double unitsPerBit = ((-141.0 * 2.0) / (double)0xFFFF);
    double result = (short) fifoValue * unitsPerBit;
    return result;
}

static double ScaleFifoValue (UINT slot, UINT pin, UINT pinDiff, PPVI_CHANNEL_MODE mode, PPVI_RANGES range, STEPREG fifoValue)
{
    double result = INVALID_FLOAT;
    if (mode == PPVI_MODE_VOLTAGE)
        result = ScaleVoltageFifoValue (slot, pin, range, fifoValue);
    else if (mode == PPVI_MODE_CURRENT)
        result = ScaleCurrentFifoValue (slot, pin, range, fifoValue);
    else if (mode == PPVI_MODE_DIFFERENTIAL)
        result = ScaleDifferentialFifoValue (slot, pin, pinDiff, range, fifoValue);
    else if (mode == PPVI_MODE_VMETER_LS || mode == PPVI_MODE_VMETER_HS)
        result = ScaleVMeterFifoValue (slot, pin, mode, range, fifoValue);
    else if (mode == PPVI_MODE_POS_RAIL || mode == PPVI_MODE_NEG_RAIL)
        result = ScaleRailFifoValue (slot, pin, range, fifoValue);
    return result;
}

STISTATUS PpviReadMeasured(UINT slot, double* results, int samples)
{
    int i;
    STISTATUS status = STISTATUS_ERROR;
    slot  = ValidPpviSlot  (slot);
    if (slot != INVALIDSLOT)
    {
        StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
        samples = ValidSamples (samples);
        if (testHeadBoard && samples == 0)
            samples = testHeadBoard->GetSetupSampleCount();
        STEPREG* rawResults = new STEPREG [samples];
        PpviReadMeasuredData (slot, rawResults, samples);
        if (testHeadBoard)
            for (i = 0 ; i < samples ; i++)
            {
                PPVI_MEASURE_TAG tag = testHeadBoard->GetNextMeasureTag();
                if (tag != PPVI_INVALID_MEASURE_TAG)
                {
                    UINT pin = TagToPin (tag);
                    UINT pinDiff = TagToPinDiff (tag);
                    PPVI_CHANNEL_MODE mode = TagToMode (tag);
                    PPVI_RANGES range = TagToRange (tag);
                    results[i] = ScaleFifoValue (slot, pin, pinDiff, mode, range, rawResults[i]);
                    status = STISTATUS_OK;
                    ShadowMeasure(slot, pin, results[i], range, mode, samples);
                }
                else
                {
                    TraceDriver ("Ppvi Measure Tag Error. (Reading empty FIFO ?)");
                }
            }
        delete [] rawResults;
    }
    return status;
}

double PpviReadMeasuredAverage(UINT slot, int samples)
{
    int i;
    double value = INVALID_FLOAT;
    slot  = ValidPpviSlot  (slot);
    if (slot != INVALIDSLOT)
    {
        StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
        samples = ValidSamples (samples);
        if (testHeadBoard && samples == 0)
            samples = testHeadBoard->GetSetupSampleCount();
        STEPREG* rawResults = new STEPREG [samples];
        PpviReadMeasuredData (slot, rawResults, samples);
        if (testHeadBoard)
        {
            PPVI_MEASURE_TAG tag = testHeadBoard->GetNextMeasureTag();
            if (tag != PPVI_INVALID_MEASURE_TAG)
            {
                UINT pin = TagToPin (tag);
                UINT pinDiff = TagToPinDiff (tag);
                PPVI_CHANNEL_MODE mode = TagToMode (tag);
                PPVI_RANGES range = TagToRange (tag);
                int rawSum = 0;
                for (i = 0 ; i < samples ; i++)
                    rawSum += (short) rawResults[i];
                rawSum /= samples;
                value = ScaleFifoValue (slot, pin, pinDiff, mode, range, rawSum);
                ShadowMeasure(slot, pin, value, range, mode, samples);
                for (i = 1 ; i < samples ; i++)
                {
                    PPVI_MEASURE_TAG aTag = testHeadBoard->GetNextMeasureTag();
                    if (tag != aTag)
                        if (aTag == PPVI_INVALID_MEASURE_TAG)
                            TraceDriver ("Ppvi Average Measure Tag Error. (Reading empty FIFO ?)");
                        else
                            TraceDriver ("Ppvi Average Measure Tag Error. (Averaging different measure types ?)");
                }
            }
            else
            {
                TraceDriver ("Ppvi First Average Measure Tag Error. (Reading empty FIFO ?)");
            }
        }
        delete [] rawResults;
    }
    return value;
}

int PpviGetProgramedSamples (UINT slot, UINT pin)
{
    int average = 0;
    pin  = ValidPpviPin  (slot, pin);
    if (pin != INVALIDPIN)
    {
        StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
        if (testHeadBoard)
            average = testHeadBoard->GetShadow().GetMeasureSamples(pin);
    }
    return average;
}

#define GATEOFF_RANGE PPVI_RANGE_5MA

STISTATUS PpviGateOff (UINT slot, UINT pin, PPVI_GATEOFF_MODE mode, BOOL report) 
{
//--------------------------------------------------------------------------------
// Save the existing setup for the channel, and turn channel off.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    pin  = ValidPpviPin  (slot, pin);
    if (pin != INVALIDPIN)
    {
	    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
		if (testHeadBoard)
	    {
		    if (pin != INVALIDPIN && slot != INVALIDSLOT)
			{
                STEPREG reg = 0x0001 << pin;
                WriteRegister(slot, CPU_GATE_OFF, reg);
                if (mode != PPVI_GATEOFF_DEFAULT)
                {
                    STEPREG gateReg = 0x0003;
                    if (mode == PPVI_GATEOFF_HIGH_Z)
                        gateReg |= 0x0020;
                    WriteRegister(slot, GATEOFF_MODE_BASE + pin, gateReg);
                    STEPREG gateDac = 0x8000;
                    StiPpviCalibration* calibration = GetCalibration(slot);
                    if (calibration)
                        if (PpviGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
                            if (mode == PPVI_GATEOFF_LOW_Z)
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

STISTATUS PpviGateAllChannelsOff (PPVI_GATEOFF_MODE mode) 
{
//--------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------
    int slot, pin;
    for (slot = 0 ; slot < OEM_TOTAL_SLOTS ; slot++)
        if (PpviGetTestHeadBoard(slot))
            for (pin = 1 ; pin <= PPVI_PINS ; pin++)
                PpviGateOff(slot, pin, mode, FALSE);
    return STISTATUS_OK;
}

STISTATUS PpviGateOn (UINT slot, UINT pin, BOOL report) 
{
//--------------------------------------------------------------------------------
// Restore the saved channel's state from shadow.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    pin  = ValidPpviPin  (slot, pin);
    if (pin != INVALIDPIN)
    {
	    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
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

STISTATUS PpviGateAllChannelsOn () 
{
//--------------------------------------------------------------------------------
// Restore all channels state from hardware.
//--------------------------------------------------------------------------------
    int slot, pin;
    for (slot = 0 ; slot < OEM_TOTAL_SLOTS ; slot++)
        if (PpviGetTestHeadBoard(slot))
            for (pin = 1 ; pin <= PPVI_PINS ; pin++)
                PpviGateOn(slot, pin, FALSE);
    return STISTATUS_OK;
}

BOOL PpviIsGatedOff (UINT slot, UINT pin)
{
    return ! PpviIsGatedOn(slot, pin);
}
	
BOOL PpviIsGatedOn (UINT slot, UINT pin)
{
    BOOL gated = TRUE;
    pin  = ValidPpviPin  (slot, pin);
    if (pin != INVALIDPIN)
	{
	    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
	    if (testHeadBoard)
		    gated = ! testHeadBoard->GetGated (pin);
	}
    return gated;
}

STISTATUS PpviConnectLocalGroundSense (UINT slot, PPVI_RELAY_COMMAND command)
{
    STISTATUS status = STISTATUS_OK;
    slot = ValidPpviSlot (slot);
    if (slot != INVALIDSLOT)
    {
        if (command == PPVI_RELAY_OPEN)
            SetBits  (slot, RELAY_CAL_MOD, 0x0100);
        else
            ClearBits(slot, RELAY_CAL_MOD, 0x0100);
        ShadowGSRelays(slot, command);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        status = STISTATUS_ERROR;
    }
    return status;
}

static STEPREG relayMask[PPVI_RELAY_OUTPUT] = 
{   0x0001,         //	PPVI_RELAY_FORCE
    0x0002,         //	PPVI_RELAY_SENSE       
    0x0004,         //	PPVI_RELAY_MEASURE_SENSE  
    0x0400,         //	PPVI_RELAY_CALIBRATION 
    0x0200,         //	PPVI_RELAY_HF_TO_HS
    0x0100,         //	PPVI_RELAY_HS_TO_MS
};
	
STISTATUS PpviSetRelays(UINT slot, UINT pin, PPVI_RELAY_COMMAND command, PPVI_RELAY_SET set)
{
	if (set == PPVI_RELAY_OUTPUT)
    {
        PpviSetRelays (slot, pin, command, PPVI_RELAY_FORCE);
        return PpviSetRelays (slot, pin, command, PPVI_RELAY_SENSE);
    }
    STISTATUS status = STISTATUS_OK;
    pin  = ValidPpviPin  (slot, pin);

    if (pin != INVALIDPIN && set < PPVI_RELAY_OUTPUT)
    {
        UINT pinMask = relayMask[set];
        STEPREG controlRegisterValue = 0;
        if (set <= PPVI_RELAY_MEASURE_SENSE)
        {
           controlRegisterValue = GetShadowedRegister(slot, RELAY_FORCE_SENSE);
           pinMask <<= pin * 4;
            if (command == PPVI_RELAY_OPEN)
                controlRegisterValue |=   pinMask;
            else if (command == PPVI_RELAY_CLOSE)
                controlRegisterValue &= ~ pinMask;
           WriteRegister (slot, RELAY_FORCE_SENSE, controlRegisterValue);
        }
        else if (set >= PPVI_RELAY_HF_TO_HS && set <= PPVI_RELAY_HS_TO_MS)
        {
            controlRegisterValue = GetShadowedRegister(slot, RELAY_FORCE_SENSE);
            pinMask <<= pin * 2;
            if (command == PPVI_RELAY_OPEN)
                controlRegisterValue &= ~ pinMask;
            else if (command == PPVI_RELAY_CLOSE)
                controlRegisterValue |=   pinMask;
            WriteRegister (slot, RELAY_FORCE_SENSE, controlRegisterValue);
        }
        else if (set == PPVI_RELAY_CALIBRATION)
        {
            controlRegisterValue = GetShadowedRegister(slot, RELAY_CAL_MOD);
            pinMask <<= pin;
            if (command == PPVI_RELAY_OPEN)
			{
                controlRegisterValue |=   pinMask;
				controlRegisterValue |= 0x0200;
            } else  
				if (command == PPVI_RELAY_CLOSE)
				{
					controlRegisterValue &= ~ pinMask;
					controlRegisterValue &= ~ 0x0200; // Force Low CAL
				}
            WriteRegister (slot, RELAY_CAL_MOD, controlRegisterValue);
        }

        ShadowRelay(slot, pin, set, command);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        status = STISTATUS_ERROR;
    }
    return status;
}

static BOOL PpviConnectStage1(UINT* slot, UINT* pin, UINT pinCount, PPVI_SWITCH_MODE switchMode, BOOL* gateFlags)
{
    UINT i;
    BOOL gateDelay = FALSE;
    // Stage 1 Gate off
    for (i = 0 ; i < pinCount ; i++)
    {
        gateFlags[i] = PpviIsGatedOn(slot[i], pin[i] + 1);
        if (switchMode == PPVI_GATE_SWITCH && gateFlags[i])
        {
            PpviGateOff(slot[i], pin[i] + 1, PPVI_GATEOFF_DEFAULT, FALSE);
            gateDelay = TRUE;
        }
    }
    return gateDelay;
}

static void PpviConnectStage2(UINT* slot, UINT* pin, UINT pinCount, PPVI_CONNECTION_MODE mode)
{
    UINT i;
    // Stage 2 Force relay
    for (i = 0 ; i < pinCount ; i++)
    {
        STEPREG relays = GetShadowedRegister(slot[i], RELAY_FORCE_SENSE);
        switch (mode)
        {
        case PPVI_LOCAL:
            relays &= ~ (relayMask[PPVI_RELAY_FORCE] << (pin[i] * 4));
            ShadowRelay(slot[i], pin[i], PPVI_RELAY_FORCE, PPVI_RELAY_CLOSE);
            break;
        case PPVI_REMOTE:
            relays &= ~ (relayMask[PPVI_RELAY_FORCE] << (pin[i] * 4));
            ShadowRelay(slot[i], pin[i], PPVI_RELAY_FORCE, PPVI_RELAY_CLOSE);
            break;
        case PPVI_VM:
            relays |=   (relayMask[PPVI_RELAY_FORCE] << (pin[i] * 4));
            ShadowRelay(slot[i], pin[i], PPVI_RELAY_FORCE, PPVI_RELAY_OPEN);
            break;
        }
        WriteRegister (slot[i], RELAY_FORCE_SENSE, relays);
    }
}
static void PpviConnectStage3(UINT* slot, UINT* pin, UINT pinCount, PPVI_CONNECTION_MODE mode)
{
    UINT i;
    // Stage 3 Sense relay
    for (i = 0 ; i < pinCount ; i++)
    {
        STEPREG relays = GetShadowedRegister(slot[i], RELAY_FORCE_SENSE);
        switch (mode)
        {
        case PPVI_LOCAL:
            relays |=   (relayMask[PPVI_RELAY_SENSE] << (pin[i] * 4));
            ShadowRelay(slot[i], pin[i], PPVI_RELAY_SENSE, PPVI_RELAY_OPEN);
            relays |=   (relayMask[PPVI_RELAY_HF_TO_HS] << (pin[i] * 2));
            ShadowRelay(slot[i], pin[i], PPVI_RELAY_HF_TO_HS, PPVI_RELAY_CLOSE);
            break;
        case PPVI_REMOTE:
            relays &= ~ (relayMask[PPVI_RELAY_SENSE] << (pin[i] * 4));
            ShadowRelay(slot[i], pin[i], PPVI_RELAY_SENSE, PPVI_RELAY_CLOSE);
            break;
        case PPVI_VM:
            relays &= ~ (relayMask[PPVI_RELAY_SENSE] << (pin[i] * 4));
            ShadowRelay(slot[i], pin[i], PPVI_RELAY_SENSE, PPVI_RELAY_CLOSE);
            break;
        }
        WriteRegister (slot[i], RELAY_FORCE_SENSE, relays);
    }
}
static void PpviConnectStage4(UINT* slot, UINT* pin, UINT pinCount, PPVI_CONNECTION_MODE mode, PPVI_SWITCH_MODE switchMode, BOOL* gateFlags)
{
    UINT i;
    // Stage 4 Force Sense switch
    for (i = 0 ; i < pinCount ; i++)
    {
    	if (mode == PPVI_REMOTE || mode == PPVI_VM)
	    {
            STEPREG relays = GetShadowedRegister(slot[i], RELAY_FORCE_SENSE);
            relays &= ~ (relayMask[PPVI_RELAY_HF_TO_HS] << (pin[i] * 2));
            WriteRegister (slot[i], RELAY_FORCE_SENSE, relays);
            ShadowRelay(slot[i], pin[i], PPVI_RELAY_HF_TO_HS, PPVI_RELAY_OPEN);
    	}

        ShadowConnection (slot[i], pin[i], mode, switchMode);
        if (switchMode == PPVI_GATE_SWITCH && gateFlags[i])
            PpviGateOn(slot[i], pin[i] + 1, FALSE);
    }
}

#define MAX_PPVI_PARALLEL 32
STISTATUS PpviConnectP(UINT* slot, UINT* pinIn, UINT pinCount, PPVI_CONNECTION_MODE mode, PPVI_SWITCH_MODE switchMode)
{
    UINT i;
    STISTATUS status = STISTATUS_OK;
    if (mode == PPVI_DISCONNECTED)
        return PpviDisconnectP(slot, pinIn, pinCount);
    if (pinCount > MAX_PPVI_PARALLEL)
        return STISTATUS_ERROR;
    UINT pin[MAX_PPVI_PARALLEL];
    for (i = 0 ; i < pinCount ; i++)
        pin[i]  = ValidPpviPin  (slot[i], pinIn[i]);
    for (i = 0 ; i < pinCount ; i++)
        if (pin[i] == INVALIDPIN)
        {
            TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
            return STISTATUS_ERROR;
        }
    if (pinCount > 0 && mode <= PPVI_VM)
    {
        // Stage 1 Gate off
        BOOL gateFlags[MAX_PPVI_PARALLEL];
        BOOL gateDelay = PpviConnectStage1(slot, pin, pinCount, switchMode, gateFlags);
        // Stage 2 Force relay
        if (switchMode == PPVI_GATE_SWITCH && gateDelay)
            WaituSec (GetHotSwitchDelay (slot[0], pin[0]));
        PpviConnectStage2(slot, pin, pinCount, mode);
        // Stage 3 Sense relay
        WaituSec (10000);
        PpviConnectStage3(slot, pin, pinCount, mode);
        // Stage 4 Force Sense switch
		if (mode == PPVI_REMOTE || mode == PPVI_VM)
			WaituSec (500);
        PpviConnectStage4(slot, pin, pinCount, mode, switchMode, gateFlags);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS PpviConnect(UINT slot, UINT pin, PPVI_CONNECTION_MODE mode, PPVI_SWITCH_MODE switchMode)
{
    STISTATUS status = STISTATUS_OK;
    if (mode == PPVI_DISCONNECTED)
        return PpviDisconnect(slot, pin);

    pin  = ValidPpviPin  (slot, pin);

    if (pin != INVALIDPIN && mode <= PPVI_VM)
    {
        // Stage 1 Gate off
        BOOL gatedOn = PpviIsGatedOn(slot, pin + 1);
        if (switchMode == PPVI_GATE_SWITCH && gatedOn)
            PpviGateOff(slot, pin + 1, PPVI_GATEOFF_DEFAULT, FALSE);
        // Stage 2 Force relay
        if (switchMode == PPVI_GATE_SWITCH && gatedOn)
            WaituSec (GetHotSwitchDelay (slot, pin));
        STEPREG relays = GetShadowedRegister(slot, RELAY_FORCE_SENSE);
        switch (mode)
        {
        case PPVI_LOCAL:
            relays &= ~ (relayMask[PPVI_RELAY_FORCE] << (pin * 4));
            ShadowRelay(slot, pin, PPVI_RELAY_FORCE, PPVI_RELAY_CLOSE);
            break;
        case PPVI_REMOTE:
            relays &= ~ (relayMask[PPVI_RELAY_FORCE] << (pin * 4));
            ShadowRelay(slot, pin, PPVI_RELAY_FORCE, PPVI_RELAY_CLOSE);
            break;
        case PPVI_VM:
            relays |=   (relayMask[PPVI_RELAY_FORCE] << (pin * 4));
            ShadowRelay(slot, pin, PPVI_RELAY_FORCE, PPVI_RELAY_OPEN);
            break;
        }
        WriteRegister (slot, RELAY_FORCE_SENSE, relays);
        // Stage 3 Sense relay
        WaituSec (10000);
        switch (mode)
        {
        case PPVI_LOCAL:
            relays |=   (relayMask[PPVI_RELAY_SENSE] << (pin * 4));
            ShadowRelay(slot, pin, PPVI_RELAY_SENSE, PPVI_RELAY_OPEN);
            relays |=   (relayMask[PPVI_RELAY_HF_TO_HS] << (pin * 2));
            ShadowRelay(slot, pin, PPVI_RELAY_HF_TO_HS, PPVI_RELAY_CLOSE);
            break;
        case PPVI_REMOTE:
            relays &= ~ (relayMask[PPVI_RELAY_SENSE] << (pin * 4));
            ShadowRelay(slot, pin, PPVI_RELAY_SENSE, PPVI_RELAY_CLOSE);
            break;
        case PPVI_VM:
            relays &= ~ (relayMask[PPVI_RELAY_SENSE] << (pin * 4));
            ShadowRelay(slot, pin, PPVI_RELAY_SENSE, PPVI_RELAY_CLOSE);
            break;
        }
        WriteRegister (slot, RELAY_FORCE_SENSE, relays);
        
        // Stage 4 Force Sense switch
		if (mode == PPVI_REMOTE || mode == PPVI_VM)
		{
			WaituSec (500);
            relays &= ~ (relayMask[PPVI_RELAY_HF_TO_HS] << (pin * 2));
            WriteRegister (slot, RELAY_FORCE_SENSE, relays);
            ShadowRelay(slot, pin, PPVI_RELAY_HF_TO_HS, PPVI_RELAY_OPEN);
		}

        ShadowConnection (slot, pin, mode, switchMode);
        if (switchMode == PPVI_GATE_SWITCH && gatedOn)
            PpviGateOn(slot, pin + 1, FALSE);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        status = STISTATUS_ERROR;
    }
    return status;
}

static BOOL PpviDisconnectStage1(UINT* slot, UINT* pin, UINT pinCount, BOOL* gateFlags)
{
    UINT i;
    BOOL wasGatedOn = FALSE;
    PPVI_SWITCH_MODE switchMode = PPVI_GATE_SWITCH;
    // Stage 1 Gate off
    for (i = 0 ; i < pinCount ; i++)
    {
        gateFlags[i] = PpviIsGatedOn(slot[i], pin[i] + 1);
        StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot[i]);
        if (testHeadBoard)
            switchMode = testHeadBoard->GetShadow().GetSwitchMode (pin[i]);
        if (switchMode == PPVI_GATE_SWITCH && gateFlags[i])
        {
            PpviGateOff(slot[i], pin[i] + 1, PPVI_GATEOFF_DEFAULT, FALSE);
            wasGatedOn = TRUE;
        }
    }
    return wasGatedOn;
}

static void PpviDisconnectStage2(UINT* slot, UINT* pin, UINT pinCount)
{
    UINT i;
    // Stage 2 relays
    for (i = 0 ; i < pinCount ; i++)
    {
        STEPREG relays = GetShadowedRegister(slot[i], RELAY_FORCE_SENSE);
        UINT pinMask = (0x0007 << (pin[i] * 4));   // Force, sense, measure sense.
        relays |= pinMask;
        pinMask = (relayMask[PPVI_RELAY_HF_TO_HS] << (pin[i] * 2));
        relays |= pinMask;
        WriteRegister (slot[i], RELAY_FORCE_SENSE, relays);
        ShadowRelay(slot[i], pin[i], PPVI_RELAY_FORCE, PPVI_RELAY_OPEN);
        ShadowRelay(slot[i], pin[i], PPVI_RELAY_SENSE, PPVI_RELAY_OPEN);
        ShadowRelay(slot[i], pin[i], PPVI_RELAY_MEASURE_SENSE, PPVI_RELAY_OPEN);
        ShadowRelay(slot[i], pin[i], PPVI_RELAY_HF_TO_HS, PPVI_RELAY_CLOSE);
    }
}

static void PpviDisconnectStage3(UINT* slot, UINT* pin, UINT pinCount, BOOL* gateFlags)
{
    UINT i;
    // Stage 3 Gate on
    PPVI_SWITCH_MODE switchMode = PPVI_GATE_SWITCH;
    for (i = 0 ; i < pinCount ; i++)
    {
        StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot[i]);
        if (testHeadBoard)
            switchMode = testHeadBoard->GetShadow().GetSwitchMode (pin[i]);
        if (switchMode == PPVI_GATE_SWITCH && gateFlags[i])
            PpviGateOn(slot[i], pin[i] + 1, FALSE);
        ShadowConnection(slot[i], pin[i], PPVI_DISCONNECTED, PPVI_GATE_SWITCH);
    }
}

STISTATUS PpviDisconnectP(UINT* slot, UINT* pinIn, UINT pinCount)
{
    UINT i;
    STISTATUS status = STISTATUS_OK;
    if (pinCount > MAX_PPVI_PARALLEL)
        return STISTATUS_ERROR;
    UINT pin[MAX_PPVI_PARALLEL];
    for (i = 0 ; i < pinCount ; i++)
        pin[i]  = ValidPpviPin  (slot[i], pinIn[i]);
    for (i = 0 ; i < pinCount ; i++)
        if (pin[i] == INVALIDPIN)
        {
            TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
            return STISTATUS_ERROR;
        }

    if (pinCount > 0)
    {
        // Stage 1 Gate off
        BOOL gateFlags[MAX_PPVI_PARALLEL];
        BOOL gateDelay = PpviDisconnectStage1(slot, pin, pinCount, gateFlags);
        // Stage 2 relays
        if (gateDelay)
            WaituSec (GetHotSwitchDelay (slot[0], pin[0]));
        PpviDisconnectStage2(slot, pin, pinCount);
        // Stage 3 Gate on
        WaituSec (10000);
        PpviDisconnectStage3(slot, pin, pinCount, gateFlags);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS PpviDisconnect(UINT slot, UINT pin)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidPpviPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        // Stage 1 Gate off
        BOOL gatedOn = PpviIsGatedOn(slot, pin + 1);
        PPVI_SWITCH_MODE switchMode = PPVI_GATE_SWITCH;
        StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
        if (testHeadBoard)
            switchMode = testHeadBoard->GetShadow().GetSwitchMode (pin);
        if (switchMode == PPVI_GATE_SWITCH && gatedOn)
            PpviGateOff(slot, pin + 1, PPVI_GATEOFF_DEFAULT, FALSE);
        // Stage 2 relays
        if (switchMode == PPVI_GATE_SWITCH && gatedOn)
            WaituSec (GetHotSwitchDelay (slot, pin));
        STEPREG relays = GetShadowedRegister(slot, RELAY_FORCE_SENSE);
        UINT pinMask = (0x0007 << (pin * 4));   // Force, sense, measure sense.
        relays |= pinMask;
        pinMask = (relayMask[PPVI_RELAY_HF_TO_HS] << (pin * 2));
        relays |= pinMask;
        WriteRegister (slot, RELAY_FORCE_SENSE, relays);
        ShadowRelay(slot, pin, PPVI_RELAY_FORCE, PPVI_RELAY_OPEN);
        ShadowRelay(slot, pin, PPVI_RELAY_SENSE, PPVI_RELAY_OPEN);
        ShadowRelay(slot, pin, PPVI_RELAY_MEASURE_SENSE, PPVI_RELAY_OPEN);
        ShadowRelay(slot, pin, PPVI_RELAY_HF_TO_HS, PPVI_RELAY_CLOSE);
        // Stage 3 Gate on
        WaituSec (10000);
        ShadowConnection(slot, pin, PPVI_DISCONNECTED, PPVI_GATE_SWITCH);
        if (switchMode == PPVI_GATE_SWITCH && gatedOn)
            PpviGateOn(slot, pin + 1, FALSE);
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

STISTATUS PpviSetModulationRelay(UINT slot, UINT pin, PPVI_RELAY_COMMAND command, PPVI_MOD_RELAY relay)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidPpviPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        if (command == PPVI_RELAY_OPEN)
            SetBits  (slot, RELAY_CAL_MOD, (modRelayMask[relay] << (pin * 4)));
        else
            ClearBits(slot, RELAY_CAL_MOD, (modRelayMask[relay] << (pin * 4)));
        ShadowModRelay(slot, pin, relay, command);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        status = STISTATUS_ERROR;
    }
    return status;
}

static PPVI_MOD_RELAY modSourceRelay[4] =
{
	PPVI_RELAY_MOD_DUT,
	PPVI_RELAY_MOD_DGS,
	PPVI_RELAY_MOD_ANA3,
	PPVI_RELAY_MOD_ANA4
};

STISTATUS PpviConnectModulationIncomplete(UINT slot, UINT pin, PPVI_MODULATION_SOURCE_INCOMPLETE source, PPVI_MODULATION mode)
{
//--------------------------------------------------------------------------------
// Connect analog bus and modulation.
// This API was implemented incorrectly, but existing applications have probably used 
// it with a workaround, so it must live forever.
//--------------------------------------------------------------------------------
    if (source == PPVI_MOD_DISC)
        return PpviDisconnectModulation(slot, pin);

    STISTATUS status = STISTATUS_OK;
    pin  = ValidPpviPin (slot, pin);

    if (pin != INVALIDPIN)
    {
        PpviSetModulationRelay(slot, pin + 1, PPVI_RELAY_CLOSE, modSourceRelay[source]);
        STEPREG rangeReg = GetShadowedRegister(slot, RANGE_BASE + pin);
        rangeReg &= 0xFFF0;
        rangeReg |= (rangeList[13 + mode].registerMask);
        WriteRegister(slot, RANGE_BASE + pin, rangeReg);
        ShadowRange(slot, pin, (PPVI_RANGES) (PPVI_RANGE_100V + mode), PPVI_MODE_VOLTAGE);
//        ShadowModulation(slot, pin, source, mode);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE10));
        status = STISTATUS_ERROR;
    }
 
    return status;
}

STISTATUS PpviConnectModulation(UINT slot, UINT pin, PPVI_MODULATION_SOURCE source, PPVI_MODULATION mode)
{
//--------------------------------------------------------------------------------
// Connect analog bus and modulation.
//--------------------------------------------------------------------------------
    if (source == PPVI_MODULATION_DISC)
        return PpviDisconnectModulation(slot, pin);

    STISTATUS status = STISTATUS_OK;
    pin  = ValidPpviPin (slot, pin);

    if (pin != INVALIDPIN)
    {
        if (source == PPVI_MODULATION_DUT)
        {
            PpviSetModulationRelay(slot, pin + 1, PPVI_RELAY_CLOSE, PPVI_RELAY_MOD_DUT);
            PpviSetModulationRelay(slot, pin + 1, PPVI_RELAY_CLOSE, PPVI_RELAY_MOD_DGS);
        }
        else if (source == PPVI_MODULATION_ABUS)
        {
            PpviSetModulationRelay(slot, pin + 1, PPVI_RELAY_CLOSE, PPVI_RELAY_MOD_ANA3);
            PpviSetModulationRelay(slot, pin + 1, PPVI_RELAY_CLOSE, PPVI_RELAY_MOD_ANA4);
        }
        STEPREG rangeReg = GetShadowedRegister(slot, RANGE_BASE + pin);
        rangeReg &= 0xFFF0;
        rangeReg |= (rangeList[13 + mode].registerMask);
        WriteRegister(slot, RANGE_BASE + pin, rangeReg);
        ShadowRange(slot, pin, (PPVI_RANGES) (PPVI_RANGE_100V + mode), PPVI_MODE_VOLTAGE);
        ShadowModulation(slot, pin, source, mode);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE10));
        status = STISTATUS_ERROR;
    }
 
    return status;
}

STISTATUS PpviDisconnectModulation(UINT slot, UINT pin)
{
//--------------------------------------------------------------------------------
// Disconnect modulation.  
// If no other channels are using modulation.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    pin  = ValidPpviPin (slot, pin);

    if (pin != INVALIDPIN)
    {
        int i;
        for (i = 0 ; i <= PPVI_RELAY_MOD_ANA4 ; i++)
            ShadowModRelay(slot, pin, (PPVI_MOD_RELAY)i, PPVI_RELAY_OPEN);
        SetBits (slot, RELAY_CAL_MOD, (0x000F << (pin * 4)));
        ShadowModulation(slot, pin, PPVI_MODULATION_DISC, PPVI_MOD_100V_NORMAL);
        STEPREG rangeReg = GetShadowedRegister(slot, RANGE_BASE + pin);
        rangeReg &= 0xFFF0;
        rangeReg |= 0x0003;
        WriteRegister(slot, RANGE_BASE + pin, rangeReg);
        ShadowRange(slot, pin, PPVI_RANGE_10V, PPVI_MODE_VOLTAGE);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE10));
        status = STISTATUS_ERROR;
    }
 
    return status;
}

STISTATUS PpviConnectMeasureSense(UINT slot, UINT pin)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidPpviPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        BOOL gatedOn = PpviIsGatedOn(slot, pin + 1);
        PPVI_SWITCH_MODE switchMode = PPVI_GATE_SWITCH;
        StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
        if (testHeadBoard)
            switchMode = testHeadBoard->GetShadow().GetSwitchMode (pin);
        if (switchMode == PPVI_GATE_SWITCH && gatedOn)
            PpviGateOff(slot, pin + 1, PPVI_GATEOFF_DEFAULT, FALSE);
        STEPREG relays = GetShadowedRegister(slot, RELAY_FORCE_SENSE);
        relays &= ~ (0x0004 << (pin * 4));
        relays &= ~ (0x0100 << (pin * 2));
        ShadowRelay(slot, pin, PPVI_RELAY_MEASURE_SENSE, PPVI_RELAY_CLOSE);
        ShadowRelay(slot, pin, PPVI_RELAY_HS_TO_MS,      PPVI_RELAY_OPEN);

        WriteRegister (slot, RELAY_FORCE_SENSE, relays);
        ShadowMeasureSenseConnection (slot, pin, TRUE);
        if (switchMode == PPVI_GATE_SWITCH && gatedOn)
            PpviGateOn(slot, pin + 1, FALSE);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS PpviDisconnectMeasureSense(UINT slot, UINT pin)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidPpviPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        BOOL gatedOn = PpviIsGatedOn(slot, pin + 1);
        PPVI_SWITCH_MODE switchMode = PPVI_GATE_SWITCH;
        StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
        if (testHeadBoard)
            switchMode = testHeadBoard->GetShadow().GetSwitchMode (pin);
        if (switchMode == PPVI_GATE_SWITCH && gatedOn)
            PpviGateOff(slot, pin + 1, PPVI_GATEOFF_DEFAULT, FALSE);

        STEPREG relays = GetShadowedRegister(slot, RELAY_FORCE_SENSE);
        relays |=  (0x0004 << (pin * 4));
        relays |=  (0x0100 << (pin * 2));
        ShadowRelay(slot, pin, PPVI_RELAY_MEASURE_SENSE, PPVI_RELAY_OPEN);
        ShadowRelay(slot, pin, PPVI_RELAY_HS_TO_MS,      PPVI_RELAY_CLOSE);
        WriteRegister (slot, RELAY_FORCE_SENSE, relays);
        ShadowMeasureSenseConnection (slot, pin, FALSE);
        if (switchMode == PPVI_GATE_SWITCH && gatedOn)
            PpviGateOn(slot, pin + 1, FALSE);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        status = STISTATUS_ERROR;
    }
    return status;
}

struct railXlate
{
    PPVI_POWER_RAIL posRail;
    PPVI_POWER_RAIL negRail;
    STEPREG         powerConfigReg;
};

#define POWER_CHOICES 4
static railXlate railList [POWER_CHOICES] = 
{
    PPVI_RAIL_40V,  PPVI_RAIL_40V,  0x0005,
    PPVI_RAIL_40V,  PPVI_RAIL_100V, 0x0006,
    PPVI_RAIL_100V, PPVI_RAIL_40V,  0x0009,
    PPVI_RAIL_100V, PPVI_RAIL_100V, 0x000A,
};

STISTATUS PpviSetPowerRails(UINT slot, UINT pin, PPVI_POWER_RAIL posRail, PPVI_POWER_RAIL negRail)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidPpviPin (slot, pin);

    if (pin != INVALIDPIN)
    {
        STEPREG powerReg = 0x0005;
        for (int i = 0 ; i < POWER_CHOICES ; i++)
            if (posRail == railList[i].posRail && negRail == railList[i].negRail)
                powerReg = railList[i].powerConfigReg;
        WriteRegister (slot, POWER_CONFIG_BASE + pin, powerReg);
        ShadowPowerRails(slot, pin, posRail, negRail);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE10));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS PpviPulseSetup(UINT slot, UINT pin, double gateOnTime, 
                         PPVI_GATE_SOURCE source, PPVI_GATE_TRIG_MODE mode, SYNCBUS_LINE line)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidPpviPin (slot, pin);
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
        if (source == PPVI_SYNCBUS)
			gateControl |= (0x0100 << pin);
        if (mode == PPVI_LEVEL)
        {
            TraceIDriver("PulseSetup():  Level mode not supported.", TH_SLOT_PPVI);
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

STISTATUS PpviResetWatchdog (UINT slot, UINT pin)
{   // This API is questionable.
    STISTATUS status = STISTATUS_OK;
    pin = ValidPpviPin (slot, pin);
    if (pin != INVALIDPIN)
    {
        STEPREG reg = 0x0001 << pin;
        WriteRegister(slot, WATCHDOG_RESET, reg);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE15));
        status = STISTATUS_ERROR;
    }
    return status;
}

static PPVI_GATEOFF_MODE GetGateOffMode (UINT slot, UINT pin)
{
    PPVI_GATEOFF_MODE gateOffMode = PPVI_GATEOFF_DEFAULT;
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard(slot);
    if (testHeadBoard)
        gateOffMode = testHeadBoard->GetShadow().GetGateOffMode(pin);
    return gateOffMode;
}

STISTATUS PpviWaitForPulseReady (UINT slot, UINT pin)
{
    char msg[256];
    STISTATUS status = STISTATUS_OK;
    pin = ValidPpviPin (slot, pin);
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

        PPVI_GATE_ALARM_STATE alarm = PpviGateAlarms(slot, pin + 1);
        if (alarm)
        {
            STEPREG reg = 0x0001 << pin;
            WriteRegister (slot, WATCHDOG_RESET, reg);
            if (alarm == PPVI_ALARM_GATE || alarm == PPVI_ALARM_GATE_BOTH)
            {
                sprintf (msg, "Gate alarm cleared in after Pulse Ready, slot %d, channel %d.", slot, pin + 1);
                TraceDriver(msg);
            }
            if (alarm == PPVI_ALARM_DUTY || alarm == PPVI_ALARM_GATE_BOTH)
            {
                sprintf (msg, "Duty cycle alarm cleared in after Pulse Ready, slot %d, channel %d.", slot, pin + 1);
                TraceDriver(msg);
            }
            if (alarm != PPVI_ALARM_OK)
                PpviGateOff (slot, pin + 1, GetGateOffMode (slot, pin) , FALSE);
        }
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE15));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS PpviCreatePulse(UINT* slots, UINT* pins, UINT pinCount, PpviChannelState& pulseState)
{
    STISTATUS status = STISTATUS_OK;
    UINT i;
    for (i = 0 ; i < pinCount ; i++)
    {
        UINT slot = slots[i];
        UINT pin  = pins [i];
        pin = ValidPpviPin (slot, pin);
        if (slot != INVALIDSLOT)
        {   // Record pulse sequence.
            if (PpviIsGatedOn(slot, pin + 1))
            {
                TraceDriver ("All channels must be gated off in order to create a pulse.");
                status = STISTATUS_ERROR;
            }
            if (pulseState.m_pulsePeriod == INVALID_FLOAT)
            {
                TraceDriver ("Pulse Period has not been entered.");
                status = STISTATUS_ERROR;
            }
            if (pulseState.m_pulsePeriod < 0.0)
            {
                TraceDriver ("Pulse Period cannot be negative.");
                status = STISTATUS_ERROR;
            }
            if (pulseState.m_maxPulsePeriod != INVALID_FLOAT)
                if (pulseState.m_pulsePeriod > pulseState.m_maxPulsePeriod)
                {
                    TraceDriver ("Pulse Period is greater than the maximum possible pulse.");
                    status = STISTATUS_ERROR;
                }
        }
        else
            status = STISTATUS_ERROR;
    }
    if (status == STISTATUS_OK)
    {   // Record Sequence.
        SeqStartRecording (NULL);
        for (i = 0 ; i < pinCount ; i++)
        {
            UINT slot = slots[i];
            UINT pin  = pins [i];
            PpviGateOn(slot, pin, FALSE);
        }
        WaituSec ((UINT) (pulseState.m_pulsePeriod * 1000000.0));
        for (i = 0 ; i < pinCount ; i++)
        {
            UINT slot = slots[i];
            UINT pin  = pins [i];
            PpviGateOff(slot, pin, pulseState.m_gateOffMode, FALSE);
        }
        SeqStartHandle(SeqEndRecording());
        SeqFastWaitFor(10.0);
    }
    return status;
}

STISTATUS PpviClearClampAlarms(UINT slot)
{
    STISTATUS status = STISTATUS_OK;
    slot = ValidPpviSlot (slot);
    if (slot != INVALIDSLOT)
    {
        WriteRegister (slot, PPVI_CONTROL_STATUS, 0x0803);
        WriteRegister (slot, PPVI_CONTROL_STATUS, 0x0003);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE15));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS PpviClearGateAlarms(UINT slot)
{   // This API is questionable ?
    STISTATUS status = STISTATUS_OK;
    slot = ValidPpviSlot (slot);
    if (slot != INVALIDSLOT)
    {
        PpviResetWatchdog (slot, 1);
        PpviResetWatchdog (slot, 2);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE15));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS PpviClearTesterClampAlarms () 
{
//--------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------
    int slot;
    for (slot = 0 ; slot < OEM_TOTAL_SLOTS ; slot++)
        if (PpviGetTestHeadBoard(slot))
            PpviClearClampAlarms(slot);
    return STISTATUS_OK;
}

STISTATUS PpviClearTesterGateAlarms () 
{
//--------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------
    int slot;
    for (slot = 0 ; slot < OEM_TOTAL_SLOTS ; slot++)
        if (PpviGetTestHeadBoard(slot))
            PpviClearGateAlarms(slot);
    return STISTATUS_OK;
}

PPVI_CLAMP_ALARM_STATE PpviClampAlarms(UINT slot, UINT pin)
{
    pin  = ValidPpviPin  (slot, pin);
    PPVI_CLAMP_ALARM_STATE alarm = PPVI_ALARM_NONE;
    if (pin != INVALIDPIN)
    {
        STEPREG alarmRegisterValue = 0;
        ReadRegister (slot, CLAMP_ALARM_REGISTER, &alarmRegisterValue);
        STEPREG alarmMask = 0x0003 << (pin * 2);
        alarmMask &= alarmRegisterValue;
        alarmMask >>= (pin * 2);
        alarm = (PPVI_CLAMP_ALARM_STATE)alarmMask;
        ShadowClampAlarms(slot, pin, alarm);
    }
    else
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE15));
    return alarm;
}

BOOL PpviAnyClampAlarms(UINT slot)
{
    slot = ValidPpviSlot (slot);
    BOOL alarm = FALSE;
    if (slot != INVALIDSLOT)
    {
        STEPREG alarmRegisterValue = 0;
        ReadRegister (slot, CLAMP_ALARM_REGISTER, &alarmRegisterValue);
        alarmRegisterValue &= 0x000F;
        if (alarmRegisterValue != 0)
            alarm = TRUE;
    }
    else
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE15));
    return alarm;
}

BOOL PpviAnyTesterClampAlarms() 
{
//--------------------------------------------------------------------------------
// Restore all channels state from hardware.
//--------------------------------------------------------------------------------
    int slot;
    BOOL alarm = FALSE;
    for (slot = 0 ; slot < OEM_TOTAL_SLOTS ; slot++)
        if (PpviGetTestHeadBoard(slot))
            alarm |= PpviAnyClampAlarms(slot);
    return alarm;
}

PPVI_GATE_ALARM_STATE PpviGateAlarms(UINT slot, UINT pin)
{
    pin  = ValidPpviPin  (slot, pin);
    PPVI_GATE_ALARM_STATE alarm = PPVI_ALARM_OK;
    if (pin != INVALIDPIN)
    {
        STEPREG alarmRegisterValue = 0x0000;
        ReadRegister (slot, GATE_ALARM_REGISTER, &alarmRegisterValue);
        STEPREG alarmMask = 0x0003 << (pin * 2);
        alarmMask &= alarmRegisterValue;
        alarmMask >>= (pin * 2);
        alarm = (PPVI_GATE_ALARM_STATE)alarmMask;
        ShadowGateAlarms(slot, pin, alarm);
    }
    else
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE15));
    return alarm;
}

BOOL PpviAnyGateAlarms(UINT slot)
{
    slot = ValidPpviSlot (slot);
    BOOL alarm = FALSE;
    if (slot != INVALIDSLOT)
    {
        STEPREG alarmRegisterValue = 0x0000;
        ReadRegister (slot, GATE_ALARM_REGISTER, &alarmRegisterValue);
        alarmRegisterValue &= 0x000F;
        if (alarmRegisterValue != 0)
            alarm = TRUE;
    }
    else
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE15));
    return alarm;
}

BOOL PpviAnyTesterGateAlarms() 
{
//--------------------------------------------------------------------------------
// Restore all channels state from hardware.
//--------------------------------------------------------------------------------
    int slot;
    BOOL alarm = FALSE;
    for (slot = 0 ; slot < OEM_TOTAL_SLOTS ; slot++)
        if (PpviGetTestHeadBoard(slot))
            alarm |= PpviAnyGateAlarms(slot);
    return alarm;
}

static double t_powerScale [PPVI_RAIL_100V + 1] =
{
      60.0,
     120.0,
};

static double GetRailScale(UINT slot, UINT pin, PPVI_CHANNEL_MODE meterMode)
{
    double scale = 1.0;
    pin  = ValidPpviPin  (slot, pin);

    if (pin != INVALIDPIN)
        if (meterMode == PPVI_MODE_POS_RAIL || meterMode == PPVI_MODE_NEG_RAIL)
        {
            StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard(slot);
            if (testHeadBoard)
            {
                PPVI_POWER_RAIL power = testHeadBoard->GetShadow().GetPowerRail(pin, TRUE);
                if (meterMode == PPVI_MODE_NEG_RAIL)
                    power = testHeadBoard->GetShadow().GetPowerRail(pin, FALSE);
                scale = t_powerScale[power];
            }
        }
    return scale;
}

double    PpviMeasureRailPercentage (UINT slot, UINT pin, PPVI_CHANNEL_MODE meterMode, int samples, double period)
{
    double result = PpviMeasureRail(slot, pin, meterMode, samples, period);
    double scale = GetRailScale(slot, pin, meterMode);
    double percentage = (result / scale) * 100.0;
    return percentage;
}

static void ShadowHighPowerOn (UINT slot, BOOL powerOn)
{
    StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowHighPowerOn (powerOn);
}

BOOL PpviIsHighPowerOn(UINT slot) 
{
//--------------------------------------------------------------------------------
// Measure a power rail in order to determine if the high voltage is on.
//--------------------------------------------------------------------------------
    BOOL powerOn = TRUE;
    slot = ValidPpviSlot (slot);
    if (slot != INVALIDSLOT && (! IsHWEmulating()))
    {
        StiPpviBoard* testHeadBoard = PpviGetTestHeadBoard (slot);
        PPVI_CHANNEL_MODE measureMode          = PPVI_MODE_VOLTAGE;
        PPVI_RANGES       voltageMeasureRange  = PPVI_RANGE_10V;
        double            voltageMeasuredValue = INVALID_FLOAT;
        if (testHeadBoard)
        {
            measureMode          = testHeadBoard->GetShadow().GetMeasureMode(0);
            voltageMeasureRange  = testHeadBoard->GetShadow().GetMeasureRange(0);
            voltageMeasuredValue = testHeadBoard->GetShadow().GetLastVoltageMeasure(0);
        }
        double measured = PpviMeasureRailPercentage(slot, 1, PPVI_MODE_POS_RAIL, 1, SAMPLE_PERIOD_MINIMUM);
        if (measured < 80.0 || measured > 120.0)
            powerOn = FALSE;
        ShadowSetMeasure(slot, 0, PPVI_MODE_VOLTAGE, voltageMeasureRange);
        ShadowMeasure (slot, 0, voltageMeasuredValue, voltageMeasureRange, PPVI_MODE_VOLTAGE, 1);
        ShadowSetMeasure(slot, 0 , measureMode, voltageMeasureRange);
    }
    ShadowHighPowerOn (slot, powerOn);
    return powerOn;
}

BOOL PpviIsAllHighPowerOn() 
{
//--------------------------------------------------------------------------------
// Restore all channels state from hardware.
//--------------------------------------------------------------------------------
    int slot;
    BOOL powerOn = FALSE;
    for (slot = 0 ; slot < OEM_TOTAL_SLOTS ; slot++)
        if (PpviGetTestHeadBoard(slot))
            powerOn |= PpviIsHighPowerOn(slot);
    return powerOn;
}

STISTATUS PpviSetForceGain (UINT slot, UINT pin, PPVI_RANGES range, double gain)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidPpviPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        StiPpviCalibration* calibration = GetCalibration(slot);
        if (calibration)
            calibration->SetForceGain (pin, range, gain);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE16));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS PpviSetForceOffset (UINT slot, UINT pin, PPVI_RANGES range, double offset)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidPpviPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        StiPpviCalibration* calibration = GetCalibration(slot);
        if (calibration)
            calibration->SetForceOffset (pin, range, offset);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE17));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS PpviSetMeasureGain (UINT slot, UINT pin, PPVI_RANGES range, double gain)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidPpviPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        StiPpviCalibration* calibration = GetCalibration(slot);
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

STISTATUS PpviSetMeasureOffset (UINT slot, UINT pin, PPVI_RANGES range, double offset)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidPpviPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        StiPpviCalibration* calibration = GetCalibration(slot);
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

STISTATUS PpviSetVMeterGain (UINT slot, UINT pin, PPVI_RANGES range, double gain)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidPpviPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        StiPpviCalibration* calibration = GetCalibration(slot);
        if (calibration)
            calibration->SetVMeterGain (pin, range, gain);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE18));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS PpviSetVMeterOffset (UINT slot, UINT pin, PPVI_RANGES range, double offset)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidPpviPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        StiPpviCalibration* calibration = GetCalibration(slot);
        if (calibration)
            calibration->SetVMeterOffset (pin, range, offset);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE19));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS PpviSetLowZOffset (UINT slot, UINT pin, PPVI_RANGES range, STEPREG offset)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidPpviPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        StiPpviCalibration* calibration = GetCalibration(slot);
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

STISTATUS PpviSetHighZOffset (UINT slot, UINT pin, PPVI_RANGES range, STEPREG offset)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidPpviPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        StiPpviCalibration* calibration = GetCalibration(slot);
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

UINT PpviChannelCount (UINT slot)
{
    return PPVI_PINS;
}

BOOL PpviIsRangeValid (UINT slot, PPVI_RANGES range)
{   // Force range.
    return PpviIsPpvi(slot);
}

static const PpviChannelState& GetChannelHsState (UINT slot, UINT channel)
{
    StiPpviBoard* board = PpviGetTestHeadBoard(slot);
    return board->GetShadow().GetChannel(channel);
}

static BOOL PowerUp (UINT slot, UINT channel, const PpviChannelState& storedState)
{
    const PpviChannelState& hardwareState = GetChannelHsState(slot, channel);
    BOOL powerUp = TRUE;
    if (storedState.m_connection == PPVI_DISCONNECTED && hardwareState.m_connection != PPVI_DISCONNECTED)
        powerUp = FALSE;
    if (storedState.m_gated && hardwareState.m_gated)
        powerUp = FALSE;
    return powerUp;
}

static void GoToRails (UINT slot, UINT pin, const PpviChannelState& storedState)
{
    const PpviChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.m_posRail != hardwareState.m_posRail ||
        storedState.m_posRail != hardwareState.m_posRail)
        PpviSetPowerRails(slot, pin + 1, storedState.m_posRail, storedState.m_negRail);
}

static void GoToConnect (UINT slot, UINT pin, const PpviChannelState& storedState)
{
    const PpviChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.m_connection != hardwareState.m_connection)
        PpviConnect(slot, pin + 1, storedState.m_connection, PPVI_GATE_SWITCH);
    if (storedState.m_measureSenseConnected != hardwareState.m_measureSenseConnected)
    {
        if (storedState.m_measureSenseConnected)
            PpviConnectMeasureSense(slot, pin + 1);
        else
            PpviDisconnectMeasureSense(slot, pin + 1);
    }
}

static void GoToGate (UINT slot, UINT pin, const PpviChannelState& storedState)
{
    const PpviChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.m_gateCommand != hardwareState.m_gateCommand)
        if (storedState.m_gateCommand == PPVI_GATE_COMMAND_ON)
            PpviGateOn  (slot, pin + 1, FALSE);
        else if (storedState.m_gateCommand == PPVI_GATE_COMMAND_OFF_LOW_Z)
            PpviGateOff (slot, pin + 1, PPVI_GATEOFF_LOW_Z, FALSE);
        else
            PpviGateOff (slot, pin + 1, PPVI_GATEOFF_HIGH_Z, FALSE);
}

static void GoToRelays (UINT slot, UINT pin, const PpviChannelState& storedState)
{
    const PpviChannelState& hardwareState = GetChannelHsState(slot, pin);
//    if (storedState.m_relays[VI_RELAY_FORCE] != hardwareState.m_relays[VI_RELAY_FORCE])
//        ViSetRelays(slot, pin + 1, storedState.m_relays[VI_RELAY_FORCE], VI_RELAY_FORCE);
//    if (storedState.m_relays[VI_RELAY_SENSE] != hardwareState.m_relays[VI_RELAY_SENSE])
//        ViSetRelays(slot, pin + 1, storedState.m_relays[VI_RELAY_SENSE], VI_RELAY_SENSE);
    if (storedState.m_relays[PPVI_RELAY_CALIBRATION] != hardwareState.m_relays[PPVI_RELAY_CALIBRATION])
        PpviSetRelays(slot, pin + 1, storedState.m_relays[PPVI_RELAY_CALIBRATION], PPVI_RELAY_CALIBRATION);
    if (storedState.m_localGroundSense != hardwareState.m_localGroundSense)
        PpviConnectLocalGroundSense (slot, storedState.m_localGroundSense);
}

static void GoToForce (UINT slot, UINT pin, const PpviChannelState& storedState)
{
    const PpviChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.m_mode == PPVI_MODE_CURRENT)
    {
        if (IsStateChanged(slot, pin, storedState.m_mode, storedState.m_range, storedState.m_bandWidth, storedState.m_ampMeterCompensation) ||
            storedState.m_forceDac != hardwareState.m_forceDac)
            PpviSetCurrent(slot, pin + 1, storedState.m_forceDac, storedState.m_range, storedState.m_bandWidth, storedState.m_ampMeterCompensation);
    }
    else
    {
        if (IsStateChanged(slot, pin, storedState.m_mode, storedState.m_range, storedState.m_bandWidth, storedState.m_ampMeterCompensation) ||
            storedState.m_forceDac != hardwareState.m_forceDac)
            PpviSetVoltage(slot, pin + 1, storedState.m_forceDac, storedState.m_range, storedState.m_bandWidth, storedState.m_ampMeterCompensation);
    }
}

static void GoToClamps (UINT slot, UINT pin, const PpviChannelState& storedState)
{
    const PpviChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.m_mode == PPVI_MODE_CURRENT)
    {
        if (storedState.m_clampHiDac != hardwareState.m_clampHiDac ||
            storedState.m_clampLoDac != hardwareState.m_clampLoDac ||
            storedState.m_clampRange != hardwareState.m_clampRange)
            PpviSetVClamps(slot, pin + 1, storedState.m_clampHiDac, storedState.m_clampLoDac, storedState.m_clampRange);
    }
    else
    {
        if (storedState.m_clampHiDac != hardwareState.m_clampHiDac ||
            storedState.m_clampLoDac != hardwareState.m_clampLoDac ||
            storedState.m_clampRange != hardwareState.m_clampRange)
            PpviSetIClamps(slot, pin + 1, storedState.m_clampHiDac, storedState.m_clampLoDac, storedState.m_clampRange);
    }
}

static void GoToSetMeasure (UINT slot, UINT pin, const PpviChannelState& storedState)
{
    const PpviChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.m_measureMode  != hardwareState.m_measureMode || 
        storedState.m_measureRange != hardwareState.m_measureRange)
    {
        PpviSetMeasure (slot, pin + 1, storedState.m_measureMode, storedState.m_measureRange);
    }
}


static void GoToGDTPulseSetup (UINT slot, UINT pin, const PpviChannelState& storedState)
{
    const PpviChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.m_pulsePeriod != hardwareState.m_pulsePeriod)
    {
        StiPpviBoard* board = PpviGetTestHeadBoard(slot);
        if (board)
            board->ShadowPulseSetup (pin, storedState.m_pulsePeriod);
    }
}

static BOOL StayingInSteadyStateMode (UINT slot, UINT pin, const PpviChannelState& storedState)
{
    BOOL steadyStateMode = TRUE;
    if (! storedState.m_gated)
    {
        steadyStateMode = storedState.m_maxPulsePeriod == INVALID_FLOAT;
        if (! steadyStateMode)
            TraceDriver("Cannot set pulse level setting in steady state mode - use 'Create Pulse' action.");
    }
    return steadyStateMode;
}

STISTATUS PpviGotoStoredState (UINT slot, UINT pin, const PpviChannelState& storedState)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidPpviPin  (slot, pin);
    if (pin != INVALIDPIN)
    {
        if (PowerUp(slot, pin, storedState))
        {   // Turning things on.
            GoToRails     (slot, pin, storedState);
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
            GoToRails     (slot, pin, storedState);
        }
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE19));
        status = STISTATUS_ERROR;
    }
    return status;
}

static void SetTestState (UINT slot, UINT pin, PpviChannelState* testState)
{
    StiPpviBoard* board = PpviGetTestHeadBoard(slot);
    if (board)
        board->ModShadow().SetTestState (pin, testState);
}

STISTATUS PpviTestAndUpdateState (UINT slot, UINT pin, PpviChannelState& testState)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidPpviPin  (slot, pin);
    if (pin != INVALIDPIN)
    {
        SuppressRegisterIO (TRUE);
        SetTestState (slot, pin, &testState);
        ShadowSwitchMode (slot, pin, PPVI_HOT_SWITCH);
        PpviConnect       (slot, pin + 1, testState.m_connection, PPVI_HOT_SWITCH);
        ShadowSwitchMode (slot, pin, PPVI_HOT_SWITCH);
        if (testState.m_measureSenseConnected)
            PpviConnectMeasureSense(slot, pin + 1);
        else
            PpviDisconnectMeasureSense(slot, pin + 1);
//        GoToRelays    (slot, pin, storedState);
        if (testState.m_gateCommand == PPVI_GATE_COMMAND_ON)
            PpviGateOn  (slot, pin + 1, FALSE);
        else if (testState.m_gateCommand == PPVI_GATE_COMMAND_OFF_LOW_Z)
            PpviGateOff (slot, pin + 1, PPVI_GATEOFF_LOW_Z, FALSE);
        else
            PpviGateOff (slot, pin + 1, PPVI_GATEOFF_HIGH_Z, FALSE);
        PpviGetTestHeadBoard(slot)->ModShadow().SwitchModeIndex(pin);
        PpviGetTestHeadBoard(slot)->ModShadow().SwitchMeasureModeIndex(pin);
        PpviSetBandWidth (slot, pin + 1, testState.m_bandWidth);
        if (testState.m_mode == PPVI_MODE_CURRENT)
        {
            PpviSetCurrent(slot, pin + 1, testState.m_forceDac, testState.m_range, testState.m_bandWidth, testState.m_ampMeterCompensation);
            PpviSetVClamps(slot, pin + 1, testState.m_clampHiDac, testState.m_clampLoDac, testState.m_clampRange);
        }
        else
        {
            PpviSetVoltage(slot, pin + 1, testState.m_forceDac, testState.m_range, testState.m_bandWidth, testState.m_ampMeterCompensation);
            PpviSetIClamps(slot, pin + 1, testState.m_clampHiDac, testState.m_clampLoDac, testState.m_clampRange);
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
