/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */


#include "math.h"

#include "../IDriversRes.h"
#include "../Sequencer.h"
#include "HcoviIDriver.h"
#include "../Sba/Dtt.h"
#include "../Sba/SbaIDriver.h"

#include "TraceMessage.h"

BOOL DisableHcoviRemoteHiz = FALSE;

//-----------------------------------------------------------------------------
// Hcovi primative level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// Parallel Rules
// None of the APIs below can be used directly with a slave channel.
//
// Connect          master and all slaves.
// Disconnect       master and all slaves.
// GateOn           master, then gate on all slaves.
// GateOff          master, then gate on all slaves.
// SetVoltage       Same voltage on all master/slaves, divide clamp values.
// SetMeasure       Same voltage on all master/slaves.
// GetCurrentRange  Divide current parm, then look up current range.
// SetCompensation  Same values on all master/slaves.
// SetCompensation  Same values on all master/slaves / divide capacitance
// SetCurrent       Divide current on all channels, same clamps on all master slaves
// Measure Voltage  On master.
// Measure Current  Sum all channels either with hardware or software.
//-----------------------------------------------------------------------------

static  const STEPREG bit4Mask = 0x01 << 4;
static void ClearBit4SyncBusControl(UINT slot)
{
#if 1
    STEPREG syncBusControl = 0x00;
    ReadRegister ( slot, HCOVI_SYNCBUS_CONTROL, &syncBusControl );
    WriteRegister( slot, HCOVI_SYNCBUS_CONTROL, syncBusControl & ~bit4Mask );
#else
    STEPREG shadowedMux = GetShadowedRegister(slot, HCOVI_SYNCBUS_CONTROL);
    if (shadowedMux != 0x0000)
    {
	WriteRegister (slot, HCOVI_SYNCBUS_CONTROL, 0x0000);
    }
#endif
    WaitWithSlotWrite(5, slot);
}

static void TraceDriver (const char * messageText)
{
#ifdef WIN32
    TraceIDriver(messageText, TH_SLOT_HCOVI);
#else
	StiTraceForEnvision ( messageText, STITRACE_DRIVER_GENERAL, STITRACE_STATUS_ERROR );
#endif
}

StiHcoviBoard* HcoviGetTestHeadBoard (UINT slot)
{
    return (StiHcoviBoard*) GetTestHeadBoard (slot, TH_SLOT_HCOVI);
}
	
static int ValidHcoviSlot (int slot)
{
    if (! HcoviGetTestHeadBoard (slot))
    {
        char message[512];
        sprintf (message, LoadIDriverString (IDS_DRIVER_TRACE21), slot, "Hcovi");
        TraceDriver (message);
        slot = INVALIDSLOT;
    }

    return slot;
}

static int ValidHcoviPin (int slot, int pin)
{
    if (ValidHcoviSlot(slot) == INVALIDSLOT)
        return INVALIDPIN;
    
    if (pin <= 0 || pin > HCOVI_PINS)
    {
        char message[512];
        sprintf (message, LoadIDriverString (IDS_OVIDRIVER_TRACE5), pin);
        TraceDriver (message);
        return INVALIDPIN;
    }
    return pin - 1;
}

static void ShadowRange (UINT slot, UINT pin, HCOVI_RANGES range, HCOVI_CHANNEL_MODE mode)
{
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowRange (pin, range, mode);
}

static void ShadowClamps (UINT slot, UINT pin, double clampHi, double clampLo, HCOVI_RANGES clampRange)
{
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowClamps (pin, clampHi, clampLo, clampRange);
}

static BOOL AreClampsChanged (UINT slot, UINT pin, double iClampHi, double iClampLo)
{
    BOOL changed = TRUE;
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
        changed = testHeadBoard->AreClampsChanged (pin, iClampHi, iClampLo);
    return changed;
}

static BOOL IsIMeasureChanged (UINT slot, UINT pin, HCOVI_RANGES measureRange)
{
    BOOL changed = TRUE;
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
        changed = testHeadBoard->IsIMeasureChanged (pin, measureRange);
    return changed;
}

static BOOL IsStateChanged (UINT slot, UINT pin, HCOVI_CHANNEL_MODE mode, HCOVI_RANGES fRange)
{
    BOOL changed = TRUE;
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
        changed = testHeadBoard->IsStateChanged (pin, mode, fRange);
    return changed;
}

static void ShadowForce (UINT slot, UINT pin, double force)
{
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowForce (pin, force);
}

static void ShadowMeasure (UINT slot, UINT pin, double measureValue, HCOVI_RANGES range, HCOVI_CHANNEL_MODE mode, int average)
{
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
    {
        testHeadBoard->ShadowMeasureSetup(pin, average, INVALID_FLOAT, HCOVI_INTERNAL, SYNCBUS_LINE_1);  // Turn off
        testHeadBoard->ShadowMeasure (pin, measureValue, range, mode, average);
    }
}

static void ShadowSetMeasure (UINT slot, UINT pin, HCOVI_CHANNEL_MODE measureMode, HCOVI_RANGES measureRange)
{
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowSetMeasure (pin, measureMode, measureRange);
}

static void ShadowSetMeasureCurrent (UINT slot, UINT pin, HCOVI_RANGES measureRange)
{
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowSetMeasureCurrent (pin, measureRange);
}

static int GetPinNumber (UINT slot, UINT pin)
{
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
        return testHeadBoard->GetShadow().GetPinNumber(pin);
    return 0;
}

static char* measureMode[HCOVI_SYNC + 1] = 
{
    "None",
    "Trigger",
    "Sampled"
};

static void SyncBusConnection (UINT slot, UINT pin, HCOVI_MEASURE_MODE mode, SYNCBUS_LINE line)
{
    int pinNumber = GetPinNumber (slot, pin);
    SyncBusConnectionState connection;
    connection.channel = pin + 1;
    connection.slot    = slot;
    connection.channelType = TH_SLOT_HCOVI;
    connection.master = FALSE;
    connection.slave  = TRUE;
    connection.usageMode = mode;

    if (pinNumber > 0)
        snprintf (connection.pinName, PIN_NAME_LENGTH, "HCOVI%d, %s", pinNumber, measureMode[mode]);
    else
        connection.pinName[0] = '\0';

    if (mode == HCOVI_INTERNAL)
        SbaRemoveSyncBusConnection (slot, line, connection);
    else
        SbaAddSyncBusConnection    (slot, line, connection);
}

static void ShadowMeasureSetup (UINT slot, UINT pin, int numberSamples, double period, HCOVI_MEASURE_MODE mode, SYNCBUS_LINE line)
{
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowMeasureSetup (pin, numberSamples, period, mode, line);
    SyncBusConnection (slot, pin, mode, line);
}

static void ShadowGSRelays (UINT slot, HCOVI_RELAY_COMMAND command)
{
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
    {
        testHeadBoard->ShadowGSRelay (HCOVI_RELAY_GS_GND,  command);
        testHeadBoard->ShadowGSRelay (HCOVI_RELAY_CAL_GND, command);
    }
}

static void ShadowABRelay (UINT slot, HCOVI_BOARD_RELAY_SET set, HCOVI_RELAY_COMMAND command)
{
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowABRelay (set, command);
}

static void ShadowRelay (UINT slot, UINT pin, HCOVI_RELAY_SET set, HCOVI_RELAY_COMMAND command)
{
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowRelay (pin, set, command);
}

static void ShadowParallel (UINT slot, UINT masterPin, UINT slavePin, BOOL parallel, const char* masterPinName)
{
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowParallel (masterPin, slavePin, parallel, masterPinName);
}

static void ShadowParallelCount (UINT slot, UINT masterPin, int count, BOOL parallel)
{
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowParallelCount (masterPin, count, parallel);
}

static void ShadowExternalSlave (UINT slot, UINT slavePin, BOOL parallel)
{
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowExternalSlave (slavePin, parallel);
}

static void ShadowMasterBus (UINT slot, HCOVI_PARALLEL_BUS bus)
{
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowMasterBus (bus);
}

static void ShadowSlaveBus (UINT slot, HCOVI_PARALLEL_BUS bus)
{
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowSlaveBus (bus);
}

static void ShadowCompensation (UINT slot, UINT pin, HCOVI_COMP_GAIN1 gain1, HCOVI_COMP_GAIN2 gain2, HCOVI_COMP_TIME time, HCOVI_COMP_DCTEST dcTest)
{
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowCompensation(pin, gain1, gain2, time, dcTest);
}

static void ShadowCompensationUser (UINT slot, UINT pin, double gain, double time)
{
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowCompensationUser(pin, gain, time);
}

 void HcoviGetCompensationUser (UINT slot, UINT pin, double& gain, double& time)
{
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->GetCompensationUser(pin, gain, time);
}


static void ShadowCompensationCap (UINT slot, UINT pin, double cap)
{
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowCompensationCap(pin, cap);
}

static void ShadowCompensationDeviantRange (UINT slot, UINT pin, double capacitance, HCOVI_RANGES iRange, double gain, double time, BOOL active)
{
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowCompensationDeviantRange(pin, capacitance, iRange, gain, time, active);
}

static void ShadowConnection (UINT slot, UINT pin, HCOVI_CONNECTION_MODE connection, HCOVI_SWITCH_MODE switchMode)
{
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowConnection (pin, connection, switchMode);
}

static char* connectMode[HCOVI_DISCONNECTED + 1] = 
{
    "Local",
    "Remote",
    "VM",
    "Remote Hiz",
    "Disconnected"
};

static void AnalogBusConnection (UINT slot, UINT pin, HCOVI_CONNECTION_MODE mode, ABUS_LINE line)
{
    int pinNumber = GetPinNumber (slot, pin);
    AnalogBusConnectionState connection;
    connection.channel = pin + 1;
    connection.slot    = slot;
    connection.channelType = TH_SLOT_HCOVI;

    if (pinNumber > 0)
        snprintf (connection.pinName, PIN_NAME_LENGTH, "HCOVI%d, %s", pinNumber, connectMode[mode]);
    else
        connection.pinName[0] = '\0';

    if (mode == HCOVI_DISCONNECTED)
        SbaRemoveAnalogBusConnection (slot, line, connection);
    else
        SbaAddAnalogBusConnection    (slot, line, connection);
}

static void ShadowAnalogConnection (UINT slot, UINT pin, HCOVI_CONNECTION_MODE connection)
{
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowAnalogConnection (pin, connection);
    ABUS_LINE forceLine = ABUS_LINE_1;
    ABUS_LINE senseLine = ABUS_LINE_2;
    if (pin == 1)
    {
        forceLine = ABUS_LINE_3;
        senseLine = ABUS_LINE_4;
    }
    if (connection == HCOVI_DISCONNECTED || connection == HCOVI_REMOTE ||  connection == HCOVI_REMOTE_HIZ)
    {
        AnalogBusConnection (slot, pin, connection, forceLine);
        AnalogBusConnection (slot, pin, connection, senseLine);
    }
    if (connection == HCOVI_LOCAL)
    {
        AnalogBusConnection (slot, pin, connection, forceLine);
        AnalogBusConnection (slot, pin, HCOVI_DISCONNECTED, senseLine);
    }
    if (connection == HCOVI_VM)
    {
        AnalogBusConnection (slot, pin, HCOVI_DISCONNECTED, forceLine);
        AnalogBusConnection (slot, pin, connection, senseLine);
    }
}


static void ShadowClampAlarms (UINT slot, UINT pin, HCOVI_CLAMP_ALARM_STATE alarm)
{
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowClampAlarms (pin, alarm);
}

static void ShadowTemperatureAlarm (UINT slot, UINT pin, BOOL alarm)
{
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowTemperatureAlarm (pin, alarm);
}

static void ShadowBoardTemperature (UINT slot, double temperature)
{
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowBoardTemperature (temperature);
}

static int ShadowFIFOCount (UINT slot, int countRegister)
{   // also converts register count value to unread samples.
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    int unreadSamples = countRegister;
    if (testHeadBoard)
    {
        testHeadBoard->ShadowFIFOCount (countRegister);
        unreadSamples = testHeadBoard->GetShadow().GetFIFOCount(0);
    }
    return unreadSamples;
}

static void ShadowIncrementReadCount (UINT slot)
{
    StiHcoviBoard* board = HcoviGetTestHeadBoard(slot);
    if (board)
        board->ShadowIncrementReadCount();
}


static BOOL IsSlave (UINT slot, UINT pin)
{
    BOOL slave = FALSE;
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
        slave = testHeadBoard->GetParallelState(pin) > HCOVI_MASTER;
    return slave;
}

static StiHcoviCalibration* GetCalibration (UINT slot)
{
    StiHcoviCalibration* calibration = NULL;
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
        calibration = testHeadBoard->GetCalibration ();
    return calibration;
}

struct BandWidthXlate
{
    double  maxValue;           // Hz
    STEPREG bandWidthValue;     // register bits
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

static UINT GetHotSwitchDelay (UINT slot, UINT pin)
{
    UINT delay = 1500;
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard(slot);
    if (testHeadBoard)
    {
        const StiHcoviShadow& shadow = testHeadBoard->GetShadow();
        HCOVI_RANGES range = shadow.GetClampRange(pin);
		if (shadow.GetMode(pin) == HCOVI_MODE_CURRENT)
	        range = shadow.GetRange (pin);
        delay = connectDelays[0][0][range - HCOVI_RANGE_1A];
    }
    return delay;
}

struct RangeXlate
{
    double maxValue;
    HCOVI_RANGES rangeEnum;
    UINT   registerMask;
};

#define RANGELIST_SIZE 8
static RangeXlate rangeList [RANGELIST_SIZE] = 
{
    0.000005, HCOVI_RANGE_5UA,          0x0000,
    0.00005,  HCOVI_RANGE_50UA,         0x0010,
    0.0005,   HCOVI_RANGE_500UA,        0x0020,
    0.005,    HCOVI_RANGE_5MA,          0x0030,
    0.05,     HCOVI_RANGE_50MA,         0x0040,
    1.0,      HCOVI_RANGE_1A,           0x0050,
    4.0,      HCOVI_RANGE_4V,           0x0006,
    8.0,      HCOVI_RANGE_8V,           0x0002,
};

struct MeasureRangeXlate
{
    double maxValue;
    double scaleValue;
    HCOVI_RANGES rangeEnum;
    UINT   gainMask;
};

#define VMEAS_RANGELIST_SIZE  4
static MeasureRangeXlate measureVRangeList [VMEAS_RANGELIST_SIZE] = 
{
    1.0,      1.25,     HCOVI_RANGE_1V,   0xC000,
    2.0,      2.5,      HCOVI_RANGE_2V,   0x8000,
    4.0,      5.0,      HCOVI_RANGE_4V,   0x4000,
    8.0,     10.0,      HCOVI_RANGE_8V,   0x0000,
};

double HcoviGetRangeValue (HCOVI_RANGES range)
{
	int i;

    for (i = 0 ; i < RANGELIST_SIZE ; i++)
        if (range == rangeList[i].rangeEnum)
            return rangeList[i].maxValue;
    return 0.0;
}

double HcoviGetMVRangeValue (HCOVI_RANGES range)
{
	int i;

    for (i = 0 ; i < VMEAS_RANGELIST_SIZE ; i++)
        if (range == measureVRangeList[i].rangeEnum)
            return measureVRangeList[i].maxValue;
    return 0.0;
}

static double HcoviGetMVRangeScale (HCOVI_RANGES range)
{
	int i;

    for (i = 0 ; i < VMEAS_RANGELIST_SIZE ; i++)
        if (range == measureVRangeList[i].rangeEnum)
            return measureVRangeList[i].scaleValue;
    return 0.0;
}

static STEPREG GetMVRangeVGainBits (HCOVI_RANGES range)
{
	int i;

    for (i = 0 ; i < VMEAS_RANGELIST_SIZE ; i++)
        if (range == measureVRangeList[i].rangeEnum)
            return measureVRangeList[i].gainMask;
    return 0x0000;
}

static int FindRangeEnumIndex (HCOVI_RANGES range)
{
	int i;

    for (i = 0 ; i < RANGELIST_SIZE ; i++)
        if (range == rangeList[i].rangeEnum)
            return i;

    return -1;
}

HCOVI_RANGES HcoviFindIRangeEnum (double range)
{   // Current ranges only, HCOVI_RANGE_AUTO indicates not found.
	int i;
    HCOVI_RANGES rangeEnum = HCOVI_RANGE_AUTO;
    range = fabs(range);
    range -= (range * 0.000001);    // For when constants are not exact.
    if (range <= rangeList[0].maxValue)
        rangeEnum = HCOVI_RANGE_5UA;
    else
        for (i = 1 ; i < 6 ; i++)
            if (range <= rangeList[i].maxValue && range > rangeList[i - 1].maxValue)
                rangeEnum = rangeList[i].rangeEnum;
    return rangeEnum;
}

HCOVI_RANGES HcoviFindVRangeEnum (double range)
{   // Voltage ranges only, HCOVI_RANGE_AUTO indicated not found.
	int i;
    HCOVI_RANGES rangeEnum = HCOVI_RANGE_AUTO;

    range = fabs(range);
    range -= (range * 0.000001);    // For when constants are not exact.
    if (range <= rangeList[6].maxValue)
        rangeEnum = HCOVI_RANGE_4V;
    else
        for (i = 6 ; i < RANGELIST_SIZE ; i++)
            if (range <= rangeList[i].maxValue && range > rangeList[i - 1].maxValue)
                rangeEnum = rangeList[i].rangeEnum;
    return rangeEnum;
}

HCOVI_RANGES HcoviFindMVRangeEnum (double range)
{   // Voltage ranges only, HCOVI_RANGE_AUTO indicated not found.
	int i;
    HCOVI_RANGES rangeEnum = HCOVI_RANGE_AUTO;

    range = fabs(range);
    if (range <= measureVRangeList[0].maxValue)
        rangeEnum = HCOVI_RANGE_1V;
    else
        for (i = 1 ; i < VMEAS_RANGELIST_SIZE ; i++)
            if (range <= measureVRangeList[i].maxValue && range > measureVRangeList[i - 1].maxValue)
                rangeEnum = measureVRangeList[i].rangeEnum;
    return rangeEnum;
}

BOOL HcoviIsHcovi (UINT slot)
{
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
        return TRUE;
    return FALSE;
}

BOOL HcoviCheckClamps (double clampHi, double clampLo, double clampRange)
{
    BOOL valid = TRUE;
//    double clampDiff = clampHi - clampLo;
//    double minimumClampDiff = clampRange * 0.04;
//    if (clampDiff < minimumClampDiff)
//    {
//        char message[512];
//        sprintf (message, LoadIDriverString (IDS_OVIDRIVER_TRACE20), clampLo, clampHi, clampRange);
//        TraceDriver (message);
//        valid = FALSE;
//    }
    clampHi = fabs(clampHi);
    clampHi -= (clampHi * 0.000001);    // For when constants are not exact.
    clampLo = fabs(clampLo);
    clampLo -= (clampLo * 0.000001);    // For when constants are not exact.
    if ((clampHi > clampRange) || (clampLo > clampRange))
    {
        char message[512];
        sprintf (message, LoadIDriverString (IDS_OVIDRIVER_TRACE24), clampLo, clampHi, clampRange);
        TraceDriver (message);
        valid = FALSE;
    }
    return valid;
}

BOOL HcoviCheckMagnitude (double magnitude, double range)
{
//--------------------------------------------------------------------------------
// Ensure that the value does not exceed the range.
//--------------------------------------------------------------------------------
    BOOL valid = TRUE;
    magnitude = fabs (magnitude);
    magnitude -= (magnitude * 0.000001);    // For when constants are not exact.
    
    if (magnitude > range)
    {
        char message[512];
        sprintf (message, LoadIDriverString (IDS_OVIDRIVER_TRACE25), magnitude, range);
        TraceDriver (message);
        valid = FALSE;
    }
    return valid;
}


BOOL HcoviIsIRangeValid (UINT slot, HCOVI_RANGES range)
{   // Force Current range.
    BOOL validRange = HcoviIsHcovi(slot);
    if (validRange)
        if (range < HCOVI_RANGE_1A || range >= HCOVI_RANGE_AUTO)
            validRange = FALSE;
    return validRange;
}

BOOL HcoviIsVRangeValid (UINT slot, HCOVI_RANGES range)
{   // Force Voltage Range.
    BOOL validRange = HcoviIsHcovi(slot);
    if (validRange)
    {
        if (range > HCOVI_RANGE_4V)
            validRange = FALSE;
    }
    return validRange;
}

int FindMVRangeIndex (UINT slot, HCOVI_RANGES range)
{   // Measure Voltage range.
    if (HcoviIsHcovi(slot))
    {
        for (int j = 0 ; j < VMEAS_RANGELIST_SIZE ; j++)
            if (range == measureVRangeList[j].rangeEnum)
                return j;
        return -1;
    }
    return -1;
}

BOOL HcoviIsMVRangeValid (UINT slot, HCOVI_RANGES range)
{   // Measure Voltage range.
    return FindMVRangeIndex(slot, range) != -1;
}


static void ForceClampPos(UINT slot, UINT pin, double value, HCOVI_RANGES range)
{
    double unitsPerBit = (HcoviGetRangeValue(range) / (double)0x0FFF);
    if (value < 0.0)
        value = - value;
    if (range <= HCOVI_RANGE_1V)
    {
        value += 0.16;  // Calculated nomimal offset
        value -= 0.04;  // Observed differance offset from nominal
        value *= 0.9;   // Calculated nominal gain
        value *= 0.99;  // Observed difference gain from nominal
    }
    else
    {
        value += 0.05;
        value *= 0.83;
    }
    STEPREG clampValue = (STEPREG) (value / unitsPerBit);
    clampValue |= ((((pin << 1) + 1) % 8) << 12);
    WriteRegister (slot, CLAMP_DAC_BASE + pin / 4, clampValue);
    WaitWithSlotWrite(1, slot);
}
  
static void ForceClampNeg(UINT slot, UINT pin, double value, HCOVI_RANGES range)
{
    double unitsPerBit = (HcoviGetRangeValue(range) / (double)0x0FFF);
    if (value < 0.0)
        value = - value;
    if (range <= HCOVI_RANGE_1V)
    {
        value += 0.16;  // Calculated nomimal offset
        value += 0.035; // Observed differance offset from nominal
        value *= 0.9;   // Calculated nominal gain
        value *= 0.992; // Observed difference gain from nominal
    }
    else
    {
        value += 0.05;
        value *= 0.83;
    }
    STEPREG clampValue = (STEPREG) (value / unitsPerBit);
    clampValue |= ((((pin << 1) + 0) % 8) << 12);
    WriteRegister (slot, CLAMP_DAC_BASE + pin / 4, clampValue);
    WaitWithSlotWrite(1, slot);
}

static void ForceDac(UINT slot, UINT pin, double value, HCOVI_RANGES range)
{
    StiHcoviCalibration* calibration = GetCalibration(slot);
    if (calibration)
        if (HcoviGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
        {
            double gain   = calibration->GetForceGain(pin, range);
            double offset = calibration->GetForceOffset(pin, range);
            value -= offset;
            value *= gain;
        }

    double unitsPerBit = ((HcoviGetRangeValue(range) * 2.0) / (double)0xFFFF);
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
//    dacValue = - dacValue;
//    dacValue--;
    UINT pinAddress = FORCE_DAC_BASE + pin;
    WriteRegister (slot, pinAddress, dacValue);
}

static STEPREG t_timeBits[5] = {0x0001, 0x0002, 0x0004, 0x0008, 0x0000};
static STEPREG t_gainBits[5] = {0x0000, 0x0010, 0x0020, 0x0040, 0x0080};
static void SetCompensationBits (UINT slot, UINT pin, HCOVI_COMP_GAIN1 gain1, HCOVI_COMP_GAIN2 gain2, HCOVI_COMP_TIME timeConstant, HCOVI_COMP_DCTEST dcTest)
{
    ShadowCompensation (slot, pin, gain1, gain2, timeConstant, dcTest);
    STEPREG reg = t_timeBits[timeConstant];
    reg |= t_gainBits [gain1];
    if (gain2)
        reg |= 0x0100;
    if (dcTest)
        reg |= 0x1000;

    WriteRegister(slot, COMPENSATION_BASE + pin, reg);
}

STISTATUS HcoviBoardInit (UINT slot)
{
  	STISTATUS status = STISTATUS_OK;
	int i, j;
    slot = ValidHcoviSlot (slot);
    if (slot != INVALIDSLOT)
    {
        for (i = 0 ; i < HCOVI_PINS / 4 ; i++)
        {
    		WriteRegister(slot, CLAMP_DAC_BASE + i, 0x800E);
            WaitWithSlotWrite(1, slot);
    		WriteRegister(slot, CLAMP_DAC_BASE + i, 0x900F);
            WaitWithSlotWrite(1, slot);
    		WriteRegister(slot, CLAMP_DAC_BASE + i, 0xA200);
            WaitWithSlotWrite(1, slot);
        }

        for (i = 0 ; i < HCOVI_PINS ; i++)
        {
            WriteRegister   (slot, RANGE_BASE + i, 0x0022);
            HcoviGateOff    (slot, i + 1, FALSE);
            ShadowRange     (slot, i, HCOVI_RANGE_8V, HCOVI_MODE_VOLTAGE);
            ShadowSetMeasure(slot, i, HCOVI_MODE_VOLTAGE, HCOVI_RANGE_8V);

            ForceDac        (slot, i, 0.0, HCOVI_RANGE_8V);
            ShadowForce     (slot, i, 0.0);
            SetCompensationBits (slot, i, HCOVI_COMP_GAIN1_X0, HCOVI_COMP_GAIN2_X1P5, HCOVI_COMP_TIME_5000US, HCOVI_COMP_DCTEST_OFF);
            ShadowCompensationCap          (slot, i, INVALID_FLOAT);
            ShadowCompensationUser         (slot, i, INVALID_FLOAT, INVALID_FLOAT);
            ShadowCompensationDeviantRange (slot, i, INVALID_FLOAT, HCOVI_RANGE_500UA, INVALID_FLOAT, INVALID_FLOAT,FALSE);

            ForceClampNeg   (slot, i, -0.1,       HCOVI_RANGE_1A);
            ShadowClamps    (slot, i,  0.1, -0.1, HCOVI_RANGE_1A);
            ForceClampPos   (slot, i,  0.1,       HCOVI_RANGE_1A);

            ShadowConnection(slot, i, HCOVI_DISCONNECTED, HCOVI_GATE_SWITCH);

            for (j = 0 ; j < HCOVI_RELAY_OUTPUT; j++)
                ShadowRelay(slot, i, (HCOVI_RELAY_SET)j, HCOVI_RELAY_OPEN);
            ShadowRelay(slot, i , HCOVI_RELAY_DIFF, HCOVI_RELAY_CLOSE);
            for (j = 0 ; j < HCOVI_PINS; j++)
                ShadowParallel (slot, i, j, FALSE, "");
            ShadowExternalSlave(slot, i, FALSE);
        }

        WriteRegister (slot, RELAY_FORCE,           0x0000);
        WriteRegister (slot, RELAY_SENSE,           0x0000);
        WriteRegister (slot, RELAY_ANALOG,          0x0000);
        WriteRegister (slot, RELAY_CALIBRATION,     0x0000);
        WriteRegister (slot, RELAY_DIFF,            0x00FF);
        WriteRegister (slot, RELAY_CBITS,           0x0000);

        WriteRegister (slot, RELAY_ISENSE_ANALOG,   0x0000);
        WriteRegister (slot, RELAY_ISHARE_SLAVE,    0x0000);
        ShadowMasterBus (slot, HCOVI_PARALLEL_DISC);
        WriteRegister (slot, RELAY_ISHARE_EXT,      0x0000);
        ShadowSlaveBus (slot, HCOVI_PARALLEL_DISC);

// pwr up problem
    	WriteRegister (slot, HCOVI_SYNCBUS_CONTROL, 0x0011);

    	WriteRegister (slot, HCOVI_SYNCBUS_CONTROL, 0x0000);
        for (i = 0 ; i <= HCOVI_RELAY_ABUS4 ; i++)
            ShadowABRelay(slot, (HCOVI_BOARD_RELAY_SET)i, HCOVI_RELAY_OPEN);
        WriteRegister (slot, MUX_CONTROL_REGISTER,  0x0000);
        ShadowGSRelays(slot, HCOVI_RELAY_OPEN);
        WriteRegister (slot, HCOVI_CONTROL_STATUS,  0x0A07); // Clear alarms.
        WriteRegister (slot, HCOVI_CONTROL_STATUS,  0x0007); // Relay, alarm, and ExtReset enable.
//        SetAnalogCMRDac   (slot);   // Uses Cal factor.
//        SetAnalogSpareDac (slot);   // Uses Cal factor.
        // dummy measure to solve AD976 first measure after powerup problem 
        HcoviSetMeasure  (slot, 1, HCOVI_MODE_VOLTAGE, HCOVI_RANGE_8V, FALSE);
        HcoviMeasureSetup(slot, 1, 0, HCOVI_INTERNAL, 1, 0.0, SYNCBUS_LINE_1, TRUE);
        double v;
        HcoviReadMeasured(slot, &v, 1);
        HcoviSyncShadow  (slot);
    }
    else
        status = STISTATUS_ERROR;
    return status;
}

STISTATUS HcoviChannelInit (UINT* slots, UINT* pins, UINT pinCount)
{
  	STISTATUS status = STISTATUS_OK;
	UINT i;
    for (i = 0 ; i < pinCount ; i++)
    {
        UINT slot = slots[i];
        UINT pin  = pins [i];
        slot = ValidHcoviSlot (slot);
        if (slot != INVALIDSLOT)
        {
            HcoviSetVoltage (slot, pin, 0.0, 0.1, -0.1, HCOVI_RANGE_1A, HCOVI_RANGE_8V);
            HcoviGateOff    (slot, pin, FALSE);
            HcoviDisconnect (slot, pin);
            HcoviConnectLocalGroundSense(slot, HCOVI_RELAY_OPEN);
            HcoviSetRelays  (slot, pin, HCOVI_RELAY_OPEN, HCOVI_RELAY_CALIBRATION);
            HcoviSetCBits   (slot, pin, HCOVI_RELAY_OPEN);
            HcoviSetMeasure (slot, pin, HCOVI_MODE_VOLTAGE, HCOVI_RANGE_8V, FALSE);
//            HcoviSetCompensation (sl
//            HcoviSetIParallel(slot, pin, FALSE);
        }
        else
            status = STISTATUS_ERROR;
    }
    return status;
}


int HcoviFIFOCount (UINT slot, UINT chan=0) // SPR114552_DROTH 
{ 
    int count = -1;
    
    slot = ValidHcoviSlot (slot);
    if (slot == INVALIDSLOT)
	    return -1;
	
    STEPREG regCount;
    ReadRegister (slot, SAMPLE_COUNT, &regCount);
    count = regCount;
    return ShadowFIFOCount (slot, count);
}

/* SPR114552_DROTH
static int HcoviFIFOCount (UINT slot) 
{   // Could be API.
    int count = -1;
    slot = ValidHcoviSlot (slot);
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

void HcoviResetFIFO (UINT slot) 
{ 
    slot = ValidHcoviSlot (slot);
    if (slot != INVALIDSLOT)
    {
        StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
        
	if (testHeadBoard)
	{
	    testHeadBoard->ResetMeasureTags();
	    testHeadBoard->ResetFifoQueue  ();
	    testHeadBoard->ShadowClearReadCount ();
	}
	
	WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x3003); // Reset FIFO.
	WaituSec (25); //the Fifo data sheet specifies a 12us setup and 12us recovery time SPR138006
    }
}

BOOL HcoviSyncShadow (UINT slot)
{
    BOOL done = FALSE;
    if (! IsSeqRecording() && ! IsSeqRunning()) 
    {
        HcoviClearClampAlarms(slot);
        HcoviClearTemperatureAlarms(slot);
        for (int i = 1 ; i <= HCOVI_PINS ; i++)
        {
            HcoviClampAlarms(slot, i);
            HcoviTemperatureAlarms(slot, i);
        }
        if (! IsHWEmulating())
        {
            double boardTemperature = SbaReadTemperature (slot, 1, 1);
            ShadowBoardTemperature (slot, boardTemperature);
            HcoviFIFOCount (slot);
        }
        done = TRUE;
    }
    return done;
}

static STEPREG GetIRangeReg (UINT slot, UINT pin)
{
    STEPREG rangeReg = 0x0000;
    StiHcoviBoard* board = HcoviGetTestHeadBoard(slot);
    if (board)
    {
		int iRangeIndex = FindRangeEnumIndex(board->GetShadow().GetCurrentMeasureRange(pin));
        rangeReg = rangeList[iRangeIndex].registerMask & 0x0070;
    }
    else
    {
        rangeReg = GetShadowedRegister(slot, RANGE_BASE + pin);
        rangeReg &= 0x0070;
    }
    return rangeReg;
}

static BOOL GetParallelChannelList (UINT slot, UINT pin, HcoviParallelList& list)
{
    int i;
    BOOL parallelList = FALSE;
    pin  = ValidHcoviPin  (slot, pin);
    if (pin != INVALIDPIN)
    {
        StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
        if (testHeadBoard)
        {
            parallelList = testHeadBoard->GetParallelChannelList(pin, list);
            if (parallelList)
                for (i = 0 ; i < list.count ; i++)
                    list.slots[i] = slot;
        }
    }
    return parallelList;
}
static BOOL GetBase1ParallelChannelList (UINT slot, UINT pin, HcoviParallelList& list)
{
    int i;
    BOOL parallelList = FALSE;
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
    {
        parallelList = testHeadBoard->GetBase1ParallelChannelList(pin, list);
        if (parallelList)
            for (i = 0 ; i < list.count ; i++)
                list.slots[i] = slot;
    }
    return parallelList;
}
static BOOL ValidMasterSlaveList (HcoviParallelList& list)
{
    char msg[128];
    BOOL valid = TRUE;
    if (list.count == 0)
    {
        TraceDriver ("Zero count on master channel list.");
        valid = FALSE;
    }
    else if (list.count == 1)
    {
        if (IsSlave(list.slots[0], list.pins[0]))
        {
            sprintf (msg, "Slave Channel %d, on slot %d, must be controlled through the master channel.", list.pins[0] + 1, list.slots[0]);
            TraceDriver (msg);
            valid = FALSE;
        }
    }
    return valid;
}

static STISTATUS HcoviSetCompensationSingle (UINT slot, UINT pin, HCOVI_COMP_GAIN1 gain1, HCOVI_COMP_GAIN2 gain2, HCOVI_COMP_TIME time, HCOVI_COMP_DCTEST dcTest)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHcoviPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        SetCompensationBits (slot, pin, gain1, gain2, time, dcTest);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE6));
        status = STISTATUS_ERROR;
    }
    return status;
}

//	NOTE : do not "fix" this table lookup since this is likely to break legacy unfortunately
//
//	work on SPR 127753 showed that this lookup table and CompGainXlate are not working very well;
//	of the 40 legal settings for T2 and Gain, only 4 are ever set correctly
//
struct CompTimeXlate
{
    double  cTime;
    HCOVI_COMP_TIME time;
};

static CompTimeXlate compTimeList [5] = 
{
    0.005,   HCOVI_COMP_TIME_5000US,
    0.0005,  HCOVI_COMP_TIME_500US, 
    0.00005, HCOVI_COMP_TIME_50US,  
    0.00001, HCOVI_COMP_TIME_10US,  
    0.0,     HCOVI_COMP_TIME_INFINITE,
};

static HCOVI_COMP_TIME XlateTime (double time, HCOVI_COMP_GAIN2 gain2)
{
	HCOVI_COMP_TIME	compTime = HCOVI_COMP_TIME_5000US;

    double gTime = 3.0;
    if (gain2 == HCOVI_COMP_GAIN2_X5)
        gTime = 10.0;
    double cTime = time * gTime;
    int i;
    for (i = 0 ; i < 4 ; i++)
    {
        if (cTime < compTimeList[i].cTime && cTime >= compTimeList[i + 1].cTime)
		{
            compTime = compTimeList[i].time;
			break;
		}
    }

	//	compensation should never be set to infinity
	//	select this instead as this is the failing setting found in SPR 127753
	//
	if ( compTime == HCOVI_COMP_TIME_INFINITE )
	{
		compTime = HCOVI_COMP_TIME_5000US;
	}
    return compTime; 
}

struct CompGainXlate
{
    double  gain;
    HCOVI_COMP_GAIN1 gain1;
    HCOVI_COMP_GAIN2 gain2;
};

//	NOTE : do not "fix" this table lookup since this is likely to break legacy unfortunately
//
//	work on SPR 127753 showed that this lookup table and CompTimeXlate are not working very well;
//	of the 40 legal settings for T2 and Gain, only 4 are ever set correctly
//
static CompGainXlate compGainList [10] = 
{
    40.0,   HCOVI_COMP_GAIN1_X4,    HCOVI_COMP_GAIN2_X5,
    12.0,   HCOVI_COMP_GAIN1_X4,    HCOVI_COMP_GAIN2_X1P5,
    10.0,   HCOVI_COMP_GAIN1_X1,    HCOVI_COMP_GAIN2_X5,
     3.0,   HCOVI_COMP_GAIN1_X1,    HCOVI_COMP_GAIN2_X1P5,
     2.5,   HCOVI_COMP_GAIN1_X1_4,  HCOVI_COMP_GAIN2_X5,
     0.75,  HCOVI_COMP_GAIN1_X1_4,  HCOVI_COMP_GAIN2_X1P5,
     0.625, HCOVI_COMP_GAIN1_X1_16, HCOVI_COMP_GAIN2_X5,
     0.188, HCOVI_COMP_GAIN1_X1_16, HCOVI_COMP_GAIN2_X1P5,
     0.0,   HCOVI_COMP_GAIN1_X0,    HCOVI_COMP_GAIN2_X5,
     0.0,   HCOVI_COMP_GAIN1_X0,    HCOVI_COMP_GAIN2_X1P5,
};

static HCOVI_COMP_GAIN1 XlateGain1 (double gain)
{
    int i;
    for (i = 0 ; i < 9 ; i++)
    {
        if (gain < compGainList[i].gain && gain >= compGainList[i + 1].gain)
            return compGainList[i].gain1;
    }
    return HCOVI_COMP_GAIN1_X0; 
}

static HCOVI_COMP_GAIN2 XlateGain2 (double gain)
{
    int i;
    for (i = 0 ; i < 9 ; i++)
    {
        if (gain < compGainList[i].gain && gain >= compGainList[i + 1].gain)
            return compGainList[i].gain2;
    }
    return HCOVI_COMP_GAIN2_X5; 
}

STISTATUS HcoviSetCompensation (UINT slot, UINT   pin, HCOVI_COMP_GAIN1 gain1, HCOVI_COMP_GAIN2 gain2, HCOVI_COMP_TIME time, HCOVI_COMP_DCTEST dcTest)
{
//--------------------------------------------------------------------------------
// Set range to the best choice, and then set the force Dac.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_ERROR;
    HcoviParallelList list;
    int i;
    
    if (GetParallelChannelList(slot, pin, list))
    {
        status = STISTATUS_OK;
        if (ValidMasterSlaveList (list))
        {
            for (i = 0 ; i < list.count ; i++)
                status = HcoviSetCompensationSingle (list.slots[i], list.pins[i] + 1, gain1, gain2, time, dcTest);
        }
        else
            status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS HcoviSetCompensationUser (UINT slot, UINT pin, double gain, double time)
{
//--------------------------------------------------------------------------------
// Set compensation based on gain and time.
// Translates the gain and time to enumerated values, which can then be translated
// into register bits fields.
// Using this API disables safe setting by capacitance.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_ERROR;
    HcoviParallelList list;
    int i;
    
    if (GetParallelChannelList(slot, pin, list))
    {
        status = STISTATUS_OK;
        if (ValidMasterSlaveList (list))
        {
			HCOVI_COMP_GAIN1 gain1 = XlateGain1 (gain);
            HCOVI_COMP_GAIN2 gain2 = XlateGain2 (gain);
            HCOVI_COMP_TIME  compTime = XlateTime (time, gain2);

            ShadowCompensationCap          (list.slots[0], list.pins[0], INVALID_FLOAT);
            ShadowCompensationDeviantRange (list.slots[0], list.pins[0], INVALID_FLOAT, HCOVI_RANGE_500UA, INVALID_FLOAT, INVALID_FLOAT, FALSE);
            for (i = 0 ; i < list.count ; i++)
            {
                ShadowCompensationUser              (list.slots[i], list.pins[i], gain, time);
                status = HcoviSetCompensationSingle (list.slots[i], list.pins[i] + 1, gain1, gain2, compTime, HCOVI_COMP_DCTEST_OFF);
            }
        }
        else
            status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS HcoviSetCompensationByCap (UINT slot, UINT   pin, double capacitance, double iRange, double gain, double time)
{
//--------------------------------------------------------------------------------
// Uses the capacitence and the gain/time to set an override to safe setting for the
// measure currently used.
// Using this API enables safe setting by capacitance.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_ERROR;
    HcoviParallelList list;
    int i;
    
    if (GetParallelChannelList(slot, pin, list))
    {
        status = STISTATUS_OK;
        if (ValidMasterSlaveList (list))
        {
            HCOVI_RANGES iRangeEnum = HcoviFindIRangeEnum (iRange);
			HCOVI_COMP_GAIN1 gain1 = XlateGain1 (gain);
            HCOVI_COMP_GAIN2 gain2 = XlateGain2 (gain);
            HCOVI_COMP_TIME  compTime = XlateTime (time, gain2);

            ShadowCompensationCap          (list.slots[0], list.pins[0], capacitance);
            ShadowCompensationDeviantRange (list.slots[0], list.pins[0], capacitance, iRangeEnum, gain, time, TRUE);
            for (i = 0 ; i < list.count ; i++)
            {
                ShadowCompensationUser              (list.slots[i], list.pins[i], gain, time);
                status = HcoviSetCompensationSingle (list.slots[i], list.pins[i] + 1, gain1, gain2, compTime, HCOVI_COMP_DCTEST_OFF);
            }
        }
        else
            status = STISTATUS_ERROR;
    }
    return status;
}

static HCOVI_RANGES GetShadowedCurrentRangeForCompensation (UINT slot, UINT pin)
{   // For use by compensation.
    // Voltage mode returns measure range. Current mode return force range.
    HCOVI_RANGES iRange = HCOVI_RANGE_500UA;
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
    {
        if (testHeadBoard->GetShadow().GetMode(pin) == HCOVI_MODE_CURRENT)
            iRange = testHeadBoard->GetShadow().GetRange(pin);
        else
            iRange = testHeadBoard->GetShadow().GetCurrentMeasureRange(pin);
    }
    return iRange;
}

static double capValue [4] = { 0.000001, 0.00001, 0.0001, 0.001 };
static UINT GetCapIndex (double capacitance)
{
    int i;
    for (i = 0 ; i < 4 ; i++)
        if (capacitance < capValue[i])
            return i;
    return i;
}

// The Safe Settings work was never completed in HCOVI.
// Following tables were kluged up to work with existing kluged up functions.
// The compTimes table assumes that the compGains table entries are all 0.0.
// It also assumes that the XlateTime function multiplies the table entry by 3 to get
// to the desired time.  If XlateTime changes, then this scheme is broken.

// Safe settings
static double compTimes [6][5] =
{   //   1uF      10uF     100uF    1000uF    other
    {0.000001, 0.000001, 0.000001, 0.000001, 0.001000}, // 1A
    {0.000001, 0.000001, 0.000010, 0.000010, 0.001000}, // 50mA
    {0.000010, 0.000010, 0.000100, 0.000100, 0.001000}, // 5mA
    {0.000100, 0.000100, 0.001000, 0.001000, 0.001000}, // 500uA
    {0.001000, 0.001000, 0.001000, 0.001000, 0.001000}, // 50uA
    {0.001000, 0.001000, 0.001000, 0.001000, 0.001000}  // 5uA
};

//static double compGains [6][5] =
//{//   1uF  10uF 100uF 1000uF other
//    {0.625, 2.5,  10.0, 40.0, 0.0},   // 1A
//    {0.625, 2.5,  10.0, 12.0, 0.0},   // 50mA
//    {0.625, 2.5,   3.0, 12.0, 0.0},   // 5mA
//    {0.625, 0.75,  3.0, 12.0, 0.0},   // 500uA
//    {0.188, 0.75,  3.0, 12.0, 0.0},   // 50uA
//    {0.188, 0.75,  3.0, 12.0, 0.0}    // 5uA
//};
//
// Safe settings
static double compGains [6][5] =
{//   1uF  10uF 100uF 1000uF other
    {0.0, 0.0, 0.0, 0.0, 0.0},  // 1A
    {0.0, 0.0, 0.0, 0.0, 0.0},  // 50mA
    {0.0, 0.0, 0.0, 0.0, 0.0},  // 5mA
    {0.0, 0.0, 0.0, 0.0, 0.0},  // 500uA
    {0.0, 0.0, 0.0, 0.0, 0.0},  // 50uA
    {0.0, 0.0, 0.0, 0.0, 0.0}   // 5uA
};

STISTATUS HcoviSetCompensationByCapOnly (UINT slot, UINT   pin, double capacitance)
{
//--------------------------------------------------------------------------------
// Uses the capacitence to look up the safe setting for compensation.
// If the setting for a specific range was overridden (using SetCompensationByCap)
// then the specified compensation is used.
// Using this API enables safe setting by capacitance.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_ERROR;
    HcoviParallelList list;
    int i;
    double gain, time;
    
    if (GetParallelChannelList(slot, pin, list) &&
        capacitance != INVALID_FLOAT)
    {
        status = STISTATUS_OK;
        if (ValidMasterSlaveList (list))
        {
            capacitance = capacitance/list.count;
            HCOVI_RANGES iRangeEnum = GetShadowedCurrentRangeForCompensation(list.slots[0], list.pins[0]);
            int capIndex = GetCapIndex (capacitance); // divided by the number of parallel channels
            gain = compGains [iRangeEnum - HCOVI_RANGE_1A][capIndex]; 
            time = compTimes [iRangeEnum - HCOVI_RANGE_1A][capIndex];
            const StiHcoviShadow& shadow = HcoviGetTestHeadBoard(list.slots[0])->GetShadow();
            if (shadow.IsDeviantSetup(list.pins[0], capacitance, iRangeEnum))
                shadow.GetDeviantCompSettings (list.pins[0], &gain, &time);

            HCOVI_COMP_GAIN1 gain1 = XlateGain1 (gain);
            HCOVI_COMP_GAIN2 gain2 = XlateGain2 (gain);
            HCOVI_COMP_TIME  compTime = XlateTime (time, gain2);

            ShadowCompensationCap (list.slots[0], list.pins[0], capacitance);
            for (i = 0 ; i < list.count ; i++)
            {
                ShadowCompensationUser              (list.slots[i], list.pins[i], gain, time);
                status = HcoviSetCompensationSingle (list.slots[i], list.pins[i] + 1, gain1, gain2, compTime, HCOVI_COMP_DCTEST_OFF);
            }
        }
        else
            status = STISTATUS_ERROR;
    }
    return status;
}

static STISTATUS HcoviSetVoltageRange(UINT slot, UINT pin, HCOVI_RANGES vRange)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHcoviPin  (slot, pin);

    if (pin != INVALIDPIN && HcoviIsVRangeValid (slot, vRange))
    {
        int vRangeIndex = FindRangeEnumIndex(vRange);
        if (vRangeIndex >= 0)
        {
            STEPREG rangeReg = GetIRangeReg(slot, pin);
            rangeReg |= rangeList[vRangeIndex].registerMask;
            WriteRegister (slot, RANGE_BASE + pin, rangeReg);
            ShadowRange (slot, pin, vRange, HCOVI_MODE_VOLTAGE);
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

STISTATUS HcoviSetCurrentRange(UINT slot, UINT pin, HCOVI_RANGES iRange)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHcoviPin  (slot, pin);

    if (pin != INVALIDPIN && HcoviIsIRangeValid (slot, iRange))
    {
        int rangeIndex = FindRangeEnumIndex(iRange);
        if (rangeIndex != -1)
        {
            STEPREG rangeReg = rangeList[rangeIndex].registerMask;
            WriteRegister (slot, RANGE_BASE + pin, rangeReg);
            ShadowRange (slot, pin, rangeList[rangeIndex].rangeEnum, HCOVI_MODE_CURRENT);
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

static STISTATUS SetClampDacs (UINT   slot, 
                               UINT   pin, 
                               double clampHi,
                               double clampLo,
                               HCOVI_RANGES clampRange)
{
//--------------------------------------------------------------------------------
// Set the clamps by percentage of range, and change range.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHcoviPin  (slot, pin);
    double clampMax = HcoviGetRangeValue (clampRange);
    BOOL validClamps = HcoviCheckClamps (clampHi, clampLo, clampMax);

    if (validClamps && pin != INVALIDPIN)
    {
        ForceClampPos(slot, pin, clampHi, clampRange);
        ForceClampNeg(slot, pin, clampLo, clampRange);
        ShadowClamps (slot, pin, clampHi, clampLo, clampRange);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE8));
        status = STISTATUS_ERROR;
    }

    return status;
}

static void SetCurrentMeasureRange (UINT slot, UINT pin, HCOVI_RANGES measureRange)
{
    if (measureRange >= HCOVI_RANGE_1A && measureRange <= HCOVI_RANGE_5UA)
    {
        STEPREG rangeReg = GetShadowedRegister(slot, RANGE_BASE + pin);
        rangeReg &= 0x0006;
        int iRangeIndex = FindRangeEnumIndex(measureRange);
        rangeReg |= (rangeList[iRangeIndex].registerMask & 0x0070);
        WriteRegister(slot, RANGE_BASE + pin, rangeReg);
        // Reset compensation.
//        const StiHcoviShadow& shadow = HcoviGetTestHeadBoard(slot)->GetShadow();
//        if (shadow.GetParallelState(pin) <= HCOVI_MASTER)
//            HcoviSetCompensationByCapOnly (slot, pin + 1, shadow.GetCompensationCap(pin));
    }
}

static STISTATUS HcoviSetVoltageSingle (UINT   slot, 
                                        UINT   pin, 
                                        double forceVoltage,
                                        double iClampHi,
                                        double iClampLo,
                                        HCOVI_RANGES iMeasureRange,
                                        HCOVI_RANGES vRange)
{
//--------------------------------------------------------------------------------
// Set range to the best choice, and then set the force Dac.
// If mode changes, then reset the clamps.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHcoviPin  (slot, pin);
    if (vRange == HCOVI_RANGE_AUTO)  // AutoRange
        vRange = HcoviFindVRangeEnum (forceVoltage);
    double vRangeValue = HcoviGetRangeValue (vRange);
    BOOL validMag = HcoviCheckMagnitude (forceVoltage, vRangeValue);

    if (validMag && pin != INVALIDPIN)
    {
        BOOL slowSet        = TRUE;
        BOOL clampChange    = TRUE;
        BOOL measureChange  = TRUE;
        BOOL record         = FALSE;
        BOOL sb2Queue       = FALSE;
        if (! IsSeqRecording())
        {
            measureChange = IsIMeasureChanged (slot, pin, iMeasureRange);
            clampChange = AreClampsChanged (slot, pin, iClampHi, iClampLo);
            slowSet = IsStateChanged (slot, pin, HCOVI_MODE_VOLTAGE, vRange);
            slowSet = (slowSet || clampChange || measureChange);
        }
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
            status = HcoviSetVoltageRange (slot, pin + 1, vRange);
        if (slowSet && clampChange)
            SetClampDacs (slot, pin + 1, iClampHi, iClampLo, HCOVI_RANGE_1A);
        if (slowSet && measureChange)
        {
            ShadowSetMeasureCurrent(slot, pin, iMeasureRange);
            SetCurrentMeasureRange (slot, pin, iMeasureRange);
        }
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

STISTATUS HcoviSetVoltage (UINT   slot, 
                          UINT   pin, 
                          double forceVoltage,
                          double iClampHi,
                          double iClampLo,
                          HCOVI_RANGES iMeasureRange,
                          HCOVI_RANGES vRange)
{
//--------------------------------------------------------------------------------
// Set range to the best choice, and then set the force Dac.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_ERROR;
    HcoviParallelList list;
    int i;
    
    if (GetParallelChannelList(slot, pin, list))
    {
        status = STISTATUS_OK;
        if (ValidMasterSlaveList (list))
        {
            for (i = 0 ; i < list.count ; i++)
                status = HcoviSetVoltageSingle (list.slots[i], list.pins[i] + 1, forceVoltage,
                                                iClampHi / list.count, iClampLo / list.count, 
                                                iMeasureRange, vRange);
        }
        else
            status = STISTATUS_ERROR;
    }
    return status;
}

static STISTATUS HcoviSetCurrentSingle (UINT   slot, 
                                        UINT   pin, 
                                        double forceCurrent,
                                        double vClampHi,
                                        double vClampLo,
                                        HCOVI_RANGES iRange)
{
//--------------------------------------------------------------------------------
// Set range to the best choice, and then set the force Dac.
// If mode changes, then reset the clamps.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHcoviPin  (slot, pin);
    if (iRange == HCOVI_RANGE_AUTO)  // AutoRange
        iRange = HcoviFindIRangeEnum (fabs (forceCurrent));
    double iRangeValue = HcoviGetRangeValue (iRange);
    BOOL validMag    = HcoviCheckMagnitude (forceCurrent, iRangeValue);

    if (validMag && pin != INVALIDPIN)
    {
        BOOL slowSet    = TRUE;
        BOOL clampChange= TRUE;
        BOOL record     = FALSE;
        BOOL sb2Queue   = FALSE;
        if (! IsSeqRecording())
        {
            clampChange = AreClampsChanged (slot, pin, vClampHi, vClampLo);
            slowSet = IsStateChanged (slot, pin, HCOVI_MODE_CURRENT, iRange);
            slowSet = (slowSet || clampChange);
        }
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
        {
            status = HcoviSetCurrentRange (slot, pin + 1, iRange);
            ShadowSetMeasureCurrent(slot, pin, iRange);
        }
        if (slowSet && clampChange)
            SetClampDacs (slot, pin + 1, vClampHi, vClampLo, HCOVI_RANGE_8V);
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

STISTATUS HcoviSetCurrent (UINT   slot, 
                          UINT   pin, 
                          double forceCurrent,
                          double vClampHi,
                          double vClampLo,
                          HCOVI_RANGES iRange)
{
//--------------------------------------------------------------------------------
// Set range to the best choice, and then set the force Dac.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_ERROR;
    HcoviParallelList list;
    int i;
    
    if (GetParallelChannelList(slot, pin, list))
    {
        status = STISTATUS_OK;
        if (ValidMasterSlaveList (list))
        {
            for (i = 0 ; i < list.count ; i++)
                status = HcoviSetCurrentSingle (list.slots[i], list.pins[i] + 1, 
                                                forceCurrent / list.count,
                                                vClampHi, vClampLo, iRange);
        }
        else
            status = STISTATUS_ERROR;
    }
    return status;
}

static STISTATUS HcoviSetMeasureSingle (UINT   slot, 
                           UINT   pin, 
                           HCOVI_CHANNEL_MODE measureMode, 
                           HCOVI_RANGES measureRange,
                           BOOL adjustCurrentClamps)
{
//--------------------------------------------------------------------------------
// Setup the shadow to remember the type for measurement that will be made later.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHcoviPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        if (measureRange == HCOVI_RANGE_AUTO)
            measureRange = HCOVI_RANGE_NO_CHANGE;
        ShadowSetMeasure(slot, pin, measureMode, measureRange);
        if (measureMode == HCOVI_MODE_VOLTAGE || measureMode == HCOVI_MODE_DIFFERENTIAL)
        {
            if (measureRange != HCOVI_RANGE_NO_CHANGE)
                if (FindMVRangeIndex(slot, measureRange) == -1)
                {
                    TraceDriver ("SetMeasure: Invalid voltage measure range specifed.");
                    status = STISTATUS_ERROR;
                }
        }
        else if (measureMode == HCOVI_MODE_CURRENT || measureMode == HCOVI_MODE_PARALLEL_CURRENT)
            SetCurrentMeasureRange(slot, pin, measureRange);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE9));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS HcoviSetMeasure (UINT   slot, 
                           UINT   pin, 
                           HCOVI_CHANNEL_MODE measureMode, 
                           HCOVI_RANGES measureRange,
                           BOOL adjustCurrentClamps)
{
//--------------------------------------------------------------------------------
// Setup the shadow to remember the type for measurement that will be made later.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_ERROR;
    HcoviParallelList list;
    int i;
    
    if (GetParallelChannelList(slot, pin, list))
    {
        status = STISTATUS_OK;
        if (ValidMasterSlaveList (list))
        {
            for (i = 0 ; i < list.count ; i++)
                status = HcoviSetMeasureSingle (list.slots[i], list.pins[i] + 1, measureMode,
                                                measureRange, adjustCurrentClamps);
        }
        else
            status = STISTATUS_ERROR;
    }
    return status;
}

static int LoadFromQueue (UINT slot, STEPREG* results, int samples)
{
    int i = 0;
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
        for (i = 0 ; i < samples && testHeadBoard->GetFifoQueueCount() ; i++)
        {
            results[i] = testHeadBoard->GetNextFifoValue();
            ShadowIncrementReadCount (slot);
        }
    return i;
}

STISTATUS HcoviWaitForFifoCount (UINT slot, int unreadWaitTillCount, double timeout)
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
	    // if timedout while in 'trigger mode'
	    // reset syncbus stuff
	    if (GetShadowedRegister(slot, HCOVI_SYNCBUS_CONTROL) != 0x0000)
	    {
		// took this two lines from HcoviBoardInit()
		// this sequence is how SyncBus is initialized
		WriteRegister (slot, HCOVI_SYNCBUS_CONTROL, 0x0011);
		WaitWithSlotWrite(5, slot);
		WriteRegister (slot, HCOVI_SYNCBUS_CONTROL, 0x0000);
		WaitWithSlotWrite(5, slot);
	    }

            char message[512];
            sprintf (message, "Timeout while waiting for FIFO count (%d samples, %lf secs).", unreadWaitTillCount, timeout);
            TraceDriver (message);
            return STISTATUS_ERROR;
        }
        HcoviWaitForMeasure (slot, timeout);   // Have to wait for the standard ready bit, which lags the FIFO count by the sample interval.
    }
    return STISTATUS_OK;
}

STISTATUS HcoviWaitForMeasure (UINT slot, double timeout)
{
    if (! IsHWEmulating ())
    {	// This will hang when SBI board is present and test head is powered off.
        STEPREG readStatus;
        double timeoutTime = 0.0;
        double timeoutWarningTime = 0.0;
        ReadRegister (slot, HCOVI_CONTROL_STATUS, &readStatus);
        while (readStatus & 0x0400 && BusNotDead (readStatus) && timeoutTime < timeout)
        {
            ReadRegister (slot, HCOVI_CONTROL_STATUS, &readStatus);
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

static STISTATUS HcoviReadMeasuredData (UINT slot, STEPREG* results, int samples)
{
    STEPREG readStatus;
	BOOL testHeadPresent = ! IsHWEmulating ();
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    int setupSamples = samples;
    if (testHeadBoard)
        setupSamples = testHeadBoard->GetSetupSampleCount();

    int samplesFromQueue = LoadFromQueue (slot, results, samples);
    if (samples == samplesFromQueue)
        return STISTATUS_OK;

    if (HcoviWaitForMeasure (slot, VI_READ_TIMEOUT_TIME) == STISTATUS_ERROR)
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
        // AVERAGE_NUMBER register is written in "HcoviMeasureSetup"
        // SAMPLE_COUNT register has the number of measurement that is made.
            ReadRegister (slot, SAMPLE_COUNT, &readStatus);
            if (samples > readStatus)
            {
                char message[512];
                sprintf (message, LoadIDriverString(IDS_OVIDRIVER_TRACES), readStatus, samples);
                TraceDriver (message);
                if (readStatus == 0)
                    return STISTATUS_ERROR;
            }
        }

	// Disable Sync Trigger
	ClearBit4SyncBusControl(slot);     // SPR144054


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
            ReadRegister (slot, HCOVI_CONTROL_STATUS, &readStatus);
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
    if (samples > HCOVI_FIFO_SIZE)
    {
        MakeSampleError (samples, HCOVI_FIFO_SIZE);
        samples = HCOVI_FIFO_SIZE;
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

static int SetISense (UINT slot, UINT pin)
{
    HcoviParallelList list;
    int i;
    STEPREG iSense = 0;
    
    if (GetParallelChannelList(slot, pin + 1, list))
    {
        if (ValidMasterSlaveList (list))
        {
            for (i = 0 ; i < HCOVI_PINS ; i++)
                ShadowRelay (slot, i, HCOVI_RELAY_ISENSE, HCOVI_RELAY_OPEN);
            for (i = 0 ; i < list.count ; i++)
            {
                iSense |= 1 << list.pins[i];
                ShadowRelay (slot, list.pins[i], HCOVI_RELAY_ISENSE, HCOVI_RELAY_CLOSE);
            }
        }
        WriteRegister (slot, RELAY_ISENSE_ANALOG, iSense);
    }
    return list.count;
}

STISTATUS HcoviMeasureSetup(UINT slot, UINT pin, UINT pinDiff, HCOVI_MEASURE_MODE measureMode, 
                            int samples, double period, SYNCBUS_LINE line, BOOL resetFifo)
{
    STISTATUS status = STISTATUS_OK;
    pin     = ValidHcoviPin  (slot, pin);
    if (pin != INVALIDPIN)
    {
        BOOL startMode1 = TRUE;
        if (samples == 0)
            startMode1 = FALSE;
        samples = ValidSamples (samples);
        period  = ValidPeriod  (samples, period);
        StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
            
        if (resetFifo && testHeadBoard)
        {
            testHeadBoard->ResetMeasureTags();
            testHeadBoard->ResetFifoQueue  ();
            testHeadBoard->ShadowClearReadCount ();
        }
        HCOVI_CHANNEL_MODE mode   = HCOVI_MODE_VOLTAGE;
        HCOVI_RANGES measureRange = HCOVI_RANGE_8V;
        if (testHeadBoard)
        {
            if (samples + testHeadBoard->GetSetupSampleCount() > HCOVI_FIFO_SIZE)
            {   // Make sure the total FIFO size has not been exceeded.
                MakeSampleError(samples, HCOVI_FIFO_SIZE - testHeadBoard->GetSetupSampleCount());
                samples = HCOVI_FIFO_SIZE - testHeadBoard->GetSetupSampleCount();
            }
            mode         = testHeadBoard->GetShadow().GetMeasureMode(pin);
            measureRange = testHeadBoard->GetShadow().GetVoltageMeasureRange(pin);
        }
        if (mode == HCOVI_MODE_DIFFERENTIAL)
        {
            pinDiff = ValidHcoviPin  (slot, pinDiff);
            if (pinDiff == INVALIDPIN)
                return STISTATUS_ERROR;
        }

        STEPREG mux = 0x1600 + (pin << 6); // Voltage measurement with GS for same pin
        if (mode == HCOVI_MODE_CURRENT)
        {
            mux = 0x4400;
            measureRange = testHeadBoard->GetShadow().GetCurrentMeasureRange(pin);
        }
        if (mode == HCOVI_MODE_PARALLEL_CURRENT)
        {
            mux = 0x4800;
            pinDiff = SetISense (slot, pin) - 1;   // Number of slaves.
            measureRange = testHeadBoard->GetShadow().GetCurrentMeasureRange(pin);
        }
        if (mode == HCOVI_MODE_DIFFERENTIAL)
            mux = 0x2600 + HcoviChannelCount(slot) * pinDiff;
        mux = mux + pin;
        if (mode == HCOVI_MODE_VOLTAGE || mode == HCOVI_MODE_DIFFERENTIAL)
        {
            mux |= GetMVRangeVGainBits (measureRange);
        }
        STEPREG shadowedMux = GetShadowedRegister(slot, MUX_CONTROL_REGISTER);
        if (shadowedMux != mux || IsSeqRecording())
        {
            WriteRegister (slot, MUX_CONTROL_REGISTER, mux);
            WaitWithSlotWrite(8, slot);
        }
        if (IsSeqRecording())
        {
            SeqMakeMeasureTag (slot, (pinDiff << 21) + (pin << 18) + (mode << 16) + (measureRange << 12) + samples);
        }
        else
        {
            if (testHeadBoard)
                testHeadBoard->AddMeasureTag(pin, pinDiff, mode, measureRange, samples);
        }

        int aSamples = samples;
        if (aSamples == 0)
            aSamples = 1;
        WriteRegister (slot, AVERAGE_NUMBER, aSamples);
        UINT delay = (UINT) (period / SAMPLE_PERIOD_RESOLUTION);
        WriteRegister (slot, AVERAGE_DELAY, delay);

		mux = 0x0000;
		if (measureMode == HCOVI_ASYNC_TRIGGER)
			mux = 0x0010 + line;
		if (measureMode == HCOVI_SYNC)
			mux = 0x0018 + line;
        shadowedMux = GetShadowedRegister(slot, HCOVI_SYNCBUS_CONTROL);
        if (shadowedMux != mux || IsSeqRecording())
		{
            WriteRegister (slot, HCOVI_SYNCBUS_CONTROL, (mux & 0xf)); // Set Sync Mode and Trig Lines before Trig Enable
            WaitWithSlotWrite(5, slot);

            WriteRegister (slot, HCOVI_SYNCBUS_CONTROL, mux);
            WaitWithSlotWrite(5, slot);
		}
        if (resetFifo)
		{
            WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x3003); // Reset FIFO.
			WaituSec (25); //the Fifo data sheet specifies a 12us setup and 12us recovery time SPR138006
		}
        if (measureMode == HCOVI_INTERNAL && startMode1)
        {   // Set up the Mode 1 FIFO.    
            WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x0403); // Enable mode 1 measure.
        }
        ShadowMeasureSetup(slot, pin, samples, period, measureMode, line);
    }
    else
        status = STISTATUS_ERROR;
    return status;
}

STISTATUS HcoviMeasureParallelCurrent (UINT slot, UINT pin, double* results, int samples, double period)
{
    HcoviSetMeasure(slot, pin, HCOVI_MODE_PARALLEL_CURRENT, HCOVI_RANGE_NO_CHANGE, FALSE);
    STISTATUS status = HcoviMeasureSetup(slot, pin, 0, HCOVI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
    if (status == STISTATUS_OK)
        status = HcoviReadMeasured (slot, results, samples);
    return status;
}

static STISTATUS HcoviMeasureCurrentSingle (UINT slot, UINT pin, double* results, int samples, double period)
{
    HcoviSetMeasureSingle(slot, pin, HCOVI_MODE_CURRENT, HCOVI_RANGE_NO_CHANGE, FALSE);
    STISTATUS status = HcoviMeasureSetup(slot, pin, 0, HCOVI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
    if (status == STISTATUS_OK)
        status = HcoviReadMeasured (slot, results, samples);
    return status;
}

STISTATUS HcoviMeasureCurrent(UINT slot, UINT pin, double* results, int samples, double period)
{
    STISTATUS status = STISTATUS_ERROR;
    HcoviParallelList list;
    int i, j;
    double* summingResults = new double [samples];
    
    if (GetParallelChannelList(slot, pin, list))
    {
        status = STISTATUS_OK;
        if (ValidMasterSlaveList (list))
        {
            for (j = 0 ; j < samples ; j++)
                results[j] = 0.0;
            for (i = 0 ; i < list.count ; i++)
            {
                status = HcoviMeasureCurrentSingle (list.slots[i], list.pins[i] + 1, summingResults, samples, period);
                for (j = 0 ; j < samples ; j++)
                    results[j] += summingResults[j];
            }
        }
        else
            status = STISTATUS_ERROR;
    }
    delete [] summingResults;
    return status;
}

double HcoviMeasureAverageParallelCurrent(UINT slot, UINT pin, int samples, double period)
{
    double result = 0.0;
    HcoviSetMeasure(slot, pin, HCOVI_MODE_PARALLEL_CURRENT, HCOVI_RANGE_NO_CHANGE, FALSE);
    STISTATUS status = HcoviMeasureSetup(slot, pin, 0, HCOVI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
    if (status == STISTATUS_OK)
        result = HcoviReadMeasuredAverage (slot, samples);
    return result;
}

static double HcoviMeasureAverageCurrentSingle(UINT slot, UINT pin, int samples, double period)
{
    double result = 0.0;
    HcoviSetMeasureSingle(slot, pin, HCOVI_MODE_CURRENT, HCOVI_RANGE_NO_CHANGE, FALSE);
    STISTATUS status = HcoviMeasureSetup(slot, pin, 0, HCOVI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
    if (status == STISTATUS_OK)
        result = HcoviReadMeasuredAverage (slot, samples);
    return result;
}

double    HcoviMeasureAverageCurrent(UINT slot, UINT pin, int samples, double period)
{
    //STISTATUS status = STISTATUS_ERROR;
    HcoviParallelList list;
    int i;
    double result = 0.0;
    
    if (GetParallelChannelList(slot, pin, list))
    {
        //status = STISTATUS_OK;
        if (ValidMasterSlaveList (list))
        {
            for (i = 0 ; i < list.count ; i++)
                result += HcoviMeasureAverageCurrentSingle (list.slots[i], list.pins[i] + 1, samples, period);
        }
        /*else
            status = STISTATUS_ERROR;*/
    }
    return result;
}

STISTATUS HcoviMeasureVoltage(UINT slot, UINT pin, double* results, HCOVI_RANGES measureRange, int samples, double period)
{
    HcoviSetMeasure(slot, pin, HCOVI_MODE_VOLTAGE, measureRange, FALSE);
    STISTATUS status = HcoviMeasureSetup(slot, pin, 0, HCOVI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
    if (status == STISTATUS_OK)
        status = HcoviReadMeasured (slot, results, samples);
    return status;
}

double    HcoviMeasureAverageVoltage(UINT slot, UINT pin, HCOVI_RANGES measureRange, int samples, double period)
{
    double result = 0.0;
    HcoviSetMeasure(slot, pin, HCOVI_MODE_VOLTAGE, measureRange, FALSE);
    STISTATUS status = HcoviMeasureSetup(slot, pin, 0, HCOVI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
    if (status == STISTATUS_OK)
        result = HcoviReadMeasuredAverage (slot, samples);
    return result;
}


STISTATUS HcoviMeasureDifferential(UINT slot, UINT pinHi, UINT pinLo, double* results, HCOVI_RANGES measureRange, int samples, double period)
{
    HcoviSetMeasure(slot, pinHi, HCOVI_MODE_DIFFERENTIAL, measureRange, FALSE);
    STISTATUS status = HcoviMeasureSetup(slot, pinHi, pinLo, HCOVI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
    if (status == STISTATUS_OK)
        status = HcoviReadMeasured (slot, results, samples);
    return status;
}

double HcoviMeasureAverageDifferential(UINT slot, UINT pinHi, UINT pinLo, HCOVI_RANGES measureRange, int samples, double period)
{
    double result = 0.0;
    HcoviSetMeasure(slot, pinHi, HCOVI_MODE_DIFFERENTIAL, measureRange, FALSE);
    STISTATUS status = HcoviMeasureSetup(slot, pinHi, pinLo, HCOVI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
    if (status == STISTATUS_OK)
        result = HcoviReadMeasuredAverage (slot, samples);
    return result;
}

static UINT TagToPin (HCOVI_MEASURE_TAG tag)
{
//---------------------------------------------------------------------------
// Measure Tag Format:  XDDDXPPP MMMRRRRR
// X = spare, P = pin, D = diff pin, M = measure mode, R = measure range.
//---------------------------------------------------------------------------
    return (tag & 0x0700) >> 8;
}

static UINT TagToPinDiff (HCOVI_MEASURE_TAG tag)
{
    return (tag & 0x7000) >> 12;
}

static HCOVI_CHANNEL_MODE TagToMode (HCOVI_MEASURE_TAG tag)
{
    return (HCOVI_CHANNEL_MODE) ((tag & 0x00E0) >> 5);
}

static HCOVI_RANGES TagToRange (HCOVI_MEASURE_TAG tag)
{
    return (HCOVI_RANGES) (tag & 0x001F);
}

static double ScaleVoltageFifoValue (UINT slot, UINT pin, HCOVI_RANGES range, STEPREG fifoValue)
{
    double result = INVALID_FLOAT;
        double gain = 1.0;
    double offset = 0.0;
    StiHcoviCalibration* calibration = GetCalibration(slot);
    if (calibration)
        if (HcoviGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
        {
	        gain = calibration->GetMeasureGain(pin, range);
		    offset = calibration->GetMeasureOffset(pin, range);
        }

    // Scale the data
    double unitsPerBit = ((HcoviGetMVRangeScale(range) * 2.0) / (double)0xFFFF);
    result = (short) fifoValue * unitsPerBit;//  * (-1.0); // ???
    result -= offset;
    result *= gain;
    return result;
}

static double ScaleCurrentFifoValue (UINT slot, UINT pin, HCOVI_RANGES range, STEPREG fifoValue)
{
    double result = INVALID_FLOAT;
    double gain = 1.0;
    double offset = 0.0;
    StiHcoviCalibration* calibration = GetCalibration(slot);
    if (calibration)
        if (HcoviGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
	    {
	        gain = calibration->GetMeasureGain(pin, range);
    		offset = calibration->GetMeasureOffset(pin, range);
	    }

    // Scale the data
    double unitsPerBit = ((HcoviGetRangeValue(range) * 2.0) / (double)0xFFFF); // ???
    result = (short) fifoValue * unitsPerBit * (-1.0); 
    result -= offset; // ????
    result *= gain;
    return result;
}

static double ScaleParallelCurrentFifoValue (UINT slot, UINT pin, UINT slaves, HCOVI_RANGES range, STEPREG fifoValue)
{
    double result = INVALID_FLOAT;
    double gain = 1.0;
    double offset = 0.0;
    StiHcoviCalibration* calibration = GetCalibration(slot);
    if (calibration)
        if (HcoviGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
	    {
	        gain = calibration->GetParallelMeasureGain(pin, slaves, range);
    		offset = calibration->GetParallelMeasureOffset(pin, slaves, range);
	    }

    // Scale the data
    double unitsPerBit = (((HcoviGetRangeValue(range) * (1.04166 * (HCOVI_PINS/*slaves + 1*/))) * 2.0) / (double)0xFFFF); // ???
    result = (short) fifoValue * unitsPerBit * (-1.0); 
    result -= offset; // ????
    result *= gain;
	return result;
}

static double ScaleDifferentialFifoValue (UINT slot, UINT pinHi, UINT pinLo, HCOVI_RANGES range, STEPREG fifoValue)
{
    double result = INVALID_FLOAT;
    double gainHi = 1.0;
    double offsetHi = 0.0;
    double gainLo = 1.0;
    //double offsetLo = 0.0;
    StiHcoviCalibration* calibration = GetCalibration(slot);
    if (calibration)
        if (HcoviGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
        {
	        gainHi   = calibration->GetMeasureGain  (pinHi, range);
		    offsetHi = calibration->GetMeasureOffset(pinHi, range);
	        gainLo   = calibration->GetMeasureGain  (pinLo, range);
		    //offsetLo = calibration->GetMeasureOffset(pinLo, range);
	    }

    // Scale the data
    double unitsPerBit = ((HcoviGetMVRangeScale(range) * 2.0) / (double)0xFFFF);
    result = (short) fifoValue * unitsPerBit;// * (-1.0);  // ???
    result -= offsetHi;
	// result += offsetLo;
    result *= (gainHi + gainLo) / 2;
    return result;
}

static double ScaleFifoValue (UINT slot, UINT pin, UINT pinDiff, HCOVI_CHANNEL_MODE mode, HCOVI_RANGES range, STEPREG fifoValue)
{
    double result = INVALID_FLOAT;
    if (mode == HCOVI_MODE_VOLTAGE)
        result = ScaleVoltageFifoValue (slot, pin, range, fifoValue);
    else if (mode == HCOVI_MODE_CURRENT)
        result = ScaleCurrentFifoValue (slot, pin, range, fifoValue);
    else if (mode == HCOVI_MODE_DIFFERENTIAL)
        result = ScaleDifferentialFifoValue (slot, pin, pinDiff, range, fifoValue);
    else if (mode == HCOVI_MODE_PARALLEL_CURRENT)
        result = ScaleParallelCurrentFifoValue (slot, pin, pinDiff, range, fifoValue);
    return result;
}

STISTATUS HcoviReadMeasured(UINT slot, double* results, int samples)
{
    int i;
    STISTATUS status = STISTATUS_ERROR;
    slot  = ValidHcoviSlot  (slot);
    if (slot != INVALIDSLOT)
    {
        StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
        samples = ValidSamples (samples);
        if (testHeadBoard && samples == 0)
            samples = HcoviFIFOCount(slot) + testHeadBoard->GetFifoQueueCount();
        STEPREG* rawResults = new STEPREG [samples];
        status = HcoviReadMeasuredData (slot, rawResults, samples);
        if (testHeadBoard && status == STISTATUS_OK)
        {
            for (i = 0 ; i < samples ; i++)
            {
                HCOVI_MEASURE_TAG tag = testHeadBoard->GetNextMeasureTag();
                if (tag != HCOVI_INVALID_MEASURE_TAG)
                {
                    UINT pin = TagToPin (tag);
                    UINT pinDiff = TagToPinDiff (tag);
                    HCOVI_CHANNEL_MODE mode = TagToMode (tag);
                    HCOVI_RANGES range = TagToRange (tag);
                    results[i] = ScaleFifoValue (slot, pin, pinDiff, mode, range, rawResults[i]);
                    ShadowMeasure(slot, pin, results[i], range, mode, samples);
                    status = STISTATUS_OK;
                }
                else
                {
                    TraceDriver ("Hcovi Measure Tag Error. (Reading empty FIFO ?)");
                }
            }

	    //ClearBit4SyncBusControl(slot);     // SPR144054
        }

        delete [] rawResults;
    }
    return status;
}

double HcoviReadMeasuredAverage(UINT slot, int samples)
{
    int i;
    double value = INVALID_FLOAT;
    STISTATUS status = STISTATUS_ERROR;
    slot  = ValidHcoviSlot  (slot);
    if (slot != INVALIDSLOT)
    {
        StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
        samples = ValidSamples (samples);
        if (testHeadBoard && samples == 0)
            samples = HcoviFIFOCount(slot) + testHeadBoard->GetFifoQueueCount();
        STEPREG* rawResults = new STEPREG [samples];
        status = HcoviReadMeasuredData (slot, rawResults, samples);
        if (testHeadBoard && status == STISTATUS_OK && samples > 0)
        {
            HCOVI_MEASURE_TAG tag = testHeadBoard->GetNextMeasureTag();
            if (tag != HCOVI_INVALID_MEASURE_TAG)
            {
                UINT pin = TagToPin (tag);
                UINT pinDiff = TagToPinDiff (tag);
                HCOVI_CHANNEL_MODE mode = TagToMode (tag);
                HCOVI_RANGES range = TagToRange (tag);
                int rawSum = 0;
                for (i = 0 ; i < samples ; i++)
                    rawSum += (short) rawResults[i];
                rawSum /= samples;
                value = ScaleFifoValue (slot, pin, pinDiff, mode, range, rawSum);
                ShadowMeasure(slot, pin, value, range, mode, samples);
                for (i = 1 ; i < samples ; i++)
                {
                    HCOVI_MEASURE_TAG aTag = testHeadBoard->GetNextMeasureTag();
                    if (tag != aTag)
                        if (aTag == HCOVI_INVALID_MEASURE_TAG)
                            TraceDriver ("Hcovi Average Measure Tag Error. (Reading empty FIFO ?)");
                        else
                            TraceDriver ("Hcovi Average Measure Tag Error. (Averaging different measure types ?)");
                }
            }
            else
            {
                TraceDriver ("Hcovi First Average Measure Tag Error. (Reading empty FIFO ?)");
            }

	    //ClearBit4SyncBusControl(slot);     // SPR144054

        }
        if (samples == 0)
        {
            TraceDriver ("Hcovi Reading zero sample count for average");
        }
        delete [] rawResults;
    }
    return value;
}

HCOVI_COMP_TIME HcoviGetCompensationTime (UINT slot, UINT pin)
{
    HCOVI_COMP_TIME t = HCOVI_COMP_TIME_5000US;
    pin = ValidHcoviPin  (slot, pin);
    if (pin != INVALIDPIN)
    {
        StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
        if (testHeadBoard)
            t = testHeadBoard->GetShadow().GetCompensationTime(pin);
    }
    return t;
}

#define GATEOFF_RANGE HCOVI_RANGE_5MA

static STISTATUS HcoviGateOffSingle (UINT slot, UINT pin, BOOL report) 
{
//--------------------------------------------------------------------------------
// Save the existing setup for the channel, and turn channel off.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHcoviPin  (slot, pin);
    if (pin != INVALIDPIN)
    {
	    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
		if (testHeadBoard)
	    {
		    if (pin != INVALIDPIN && slot != INVALIDSLOT)
			{
                STEPREG reg = 0x0001 << pin;
                WriteRegister(slot, CPU_GATE_OFF, reg);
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

STISTATUS HcoviGateOff (UINT slot, UINT pin, BOOL report)
{
//--------------------------------------------------------------------------------
// Set range to the best choice, and then set the force Dac.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_ERROR;
    HcoviParallelList list;
    int i;

    if (GetParallelChannelList(slot, pin, list))
    {
        status = STISTATUS_OK;
        if (ValidMasterSlaveList (list))
        {
            for (i = 0 ; i < list.count ; i++)
                status = HcoviGateOffSingle (list.slots[i], list.pins[i] + 1, report);
        }
        else
            status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS HcoviGateAllChannelsOff () 
{
//--------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------
    int slot, pin;
    for (slot = 0 ; slot < OEM_TOTAL_SLOTS ; slot++)
        if (HcoviGetTestHeadBoard(slot))
            for (pin = 1 ; pin <= HCOVI_PINS ; pin++)
			{
                HcoviGateOff(slot, pin, FALSE);
			}
    return STISTATUS_OK;
}

static STISTATUS HcoviGateOnSingle (UINT slot, UINT pin, BOOL report) 
{
//--------------------------------------------------------------------------------
// Restore the saved channel's state from shadow.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHcoviPin  (slot, pin);
    if (pin != INVALIDPIN)
    {
	    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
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

STISTATUS HcoviGateOn (UINT slot, UINT pin, BOOL report)
{
//--------------------------------------------------------------------------------
// Set range to the best choice, and then set the force Dac.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_ERROR;
    HcoviParallelList list;
    int i;
    
    if (GetParallelChannelList(slot, pin, list))
    {
        status = STISTATUS_OK;
        if (ValidMasterSlaveList (list))
        {
            for (i = 0 ; i < list.count ; i++)
                status = HcoviGateOnSingle (list.slots[i], list.pins[i] + 1, report);
        }
        else
            status = STISTATUS_ERROR;
    }
    return status;
}

BOOL HcoviIsGatedOff (UINT slot, UINT pin)
{
    return ! HcoviIsGatedOn(slot, pin);
}
	
BOOL HcoviIsGatedOn (UINT slot, UINT pin)
{
    BOOL gated = TRUE;
    pin  = ValidHcoviPin  (slot, pin);
    if (pin != INVALIDPIN)
	{
	    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
	    if (testHeadBoard)
		    gated = ! testHeadBoard->GetGated (pin);
	}
    return gated;
}

STISTATUS HcoviConnectLocalGroundSense (UINT slot, HCOVI_RELAY_COMMAND command)
{
    STISTATUS status = STISTATUS_OK;
    slot = ValidHcoviSlot (slot);
    if (slot != INVALIDSLOT)
    {
        if (command == HCOVI_RELAY_OPEN)
        {
            ClearBits(slot, RELAY_SENSE,  0x8000);
            ClearBits(slot, RELAY_ANALOG, 0x0010);
        }
        else
        {
            SetBits  (slot, RELAY_SENSE,  0x8000);
            SetBits  (slot, RELAY_ANALOG, 0x0010);
        }
        ShadowGSRelays(slot, command);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS HcoviSetRelays(UINT slot, UINT pin, HCOVI_RELAY_COMMAND command, HCOVI_RELAY_SET set)
{
	if (set == HCOVI_RELAY_OUTPUT)
    {
        HcoviSetRelays (slot, pin, command, HCOVI_RELAY_FORCE);
        return HcoviSetRelays (slot, pin, command, HCOVI_RELAY_SENSE);
    }
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHcoviPin  (slot, pin);

    if (pin != INVALIDPIN && set < HCOVI_RELAY_ANALOG_FORCE && set != HCOVI_RELAY_ANALOG)
    {
        UINT pinMask = 1;
        STEPREG controlRegisterValue = 0xFFFF;
        pinMask <<= pin;
        controlRegisterValue = GetShadowedRegister(slot, RELAY_FORCE + set);

        if (command == HCOVI_RELAY_OPEN)
            controlRegisterValue &=  ~pinMask;
        else if (command == HCOVI_RELAY_CLOSE)
            controlRegisterValue |=   pinMask;

        WriteRegister (slot, RELAY_FORCE + set, controlRegisterValue);
        ShadowRelay(slot, pin, set, command);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS HcoviSetCBits(UINT slot, UINT pin, HCOVI_RELAY_COMMAND command)
{
    STISTATUS status = HcoviSetRelays(slot, pin, command, HCOVI_RELAY_CBIT);
    return status;
}

BOOL HcoviPossibleMaster (UINT slot, UINT masterPin)
{
    BOOL possibleMaster = FALSE;
    masterPin  = ValidHcoviPin (slot, masterPin);
    if (masterPin != INVALIDPIN)
        possibleMaster = (masterPin % 2 == 0);
    return possibleMaster;
}

static STEPREG slaveMask[HCOVI_PINS] = {0x00FE, 0x0000,0x0008,0x0000,0x00E0,0x0000,0x0080,0x0000};

BOOL HcoviPossibleSlave (UINT slot, UINT masterPin, UINT slavePin)
{
    BOOL possibleSlave = FALSE;
    masterPin  = ValidHcoviPin (slot, masterPin);
    if (masterPin != INVALIDPIN)
    {
        slavePin  = ValidHcoviPin (slot, slavePin);
        if (slavePin != INVALIDPIN)
            possibleSlave = slaveMask[masterPin] & (1 << slavePin);
    }
    return possibleSlave;
}

UINT HcoviParallelChannels (UINT slot, UINT masterPin)
{
    HcoviParallelList list;
    UINT parallelChannels = 1;
    
    if (GetParallelChannelList(slot, masterPin, list))
        parallelChannels = list.count;
    return parallelChannels;
}

STISTATUS HcoviParallelReset (UINT slot)
{
    UINT i, j;
    STISTATUS status = STISTATUS_OK;
    slot  = ValidHcoviSlot  (slot);
    if (slot != INVALIDSLOT)
    {
        for (i = 0 ; i < HCOVI_PINS ; i++)
        {
            for (j = 0 ; j < HCOVI_PINS; j++)
                ShadowParallel (slot, i, j, FALSE, "");
        }
        WriteRegister (slot, RELAY_ISHARE_SLAVE, 0x0000);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        status = STISTATUS_ERROR;
    }
    return status;
}
STISTATUS HcoviParallelResetByMasterPin (UINT slot, UINT masterPin)
{
    HcoviParallelList list;
    STISTATUS status = STISTATUS_OK;
    if (GetBase1ParallelChannelList(slot, masterPin, list))
        status = HcoviSetIParallel(slot, masterPin, &list.pins[1] , list.count-1, FALSE);
    return status;
}
void HcoviTesterParallelReset() 
{
//--------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------
    int slot;
    for (slot = 0 ; slot < OEM_TOTAL_SLOTS ; slot++)
        if (HcoviGetTestHeadBoard(slot))
            HcoviParallelReset(slot);
}

static BOOL ParallelMasterCheckError (UINT slot, UINT masterPin)
{
    char msg[128];
    BOOL error = FALSE;
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
    {
        HCOVI_PARALLEL_STATE parallelState = testHeadBoard->GetParallelState(masterPin);
        if (! testHeadBoard->GetGated(masterPin))
        {
            sprintf (msg, "Master Channel %d, on slot %d, cannot be gated on for SetParallel() operation.", masterPin + 1, slot);
            TraceDriver (msg);
            error = TRUE;
        }
        if (parallelState > HCOVI_MASTER)
        {
            sprintf (msg, "Channel %d, on slot %d, is already slave to master channel %d.", masterPin + 1, slot, ((parallelState - HCOVI_SLAVE_TO_1) * 2) + 1);
            TraceDriver (msg);
            error = TRUE;
        }
    }
    return error;
}

static BOOL ParallelSlaveCheckError (UINT slot, UINT masterPin, UINT slavePinIn)
{
    char msg[128];
    BOOL error = FALSE;
    UINT slavePin = ValidHcoviPin(slot, slavePinIn);
    if (slavePin == INVALIDPIN)
    {
        sprintf (msg, "Slave Channel %d, on slot %d, is not a valid pin number.", slavePinIn, slot);
        TraceDriver (msg);
        return TRUE;
    }
    StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
    if (testHeadBoard)
    {
        HCOVI_PARALLEL_STATE parallelState = testHeadBoard->GetParallelState(slavePin);
        if (! testHeadBoard->GetGated(slavePin))
        {
            sprintf (msg, "Slave Channel %d, on slot %d, cannot be gated on for SetParallel() operation.", slavePin + 1, slot);
            TraceDriver (msg);
            error = TRUE;
        }
        if (parallelState == HCOVI_MASTER)
        {
            sprintf (msg, "Channel %d, on slot %d, is already a master channel.", slavePin + 1, slot);
            TraceDriver (msg);
            error = TRUE;
        }
        else if (parallelState != HCOVI_INDEPENDENT && parallelState != (HCOVI_PARALLEL_STATE) (HCOVI_SLAVE_TO_1 + masterPin / 2))
        {
            sprintf (msg, "Channel %d, on slot %d, is already slave to master channel %d.", slavePin + 1, slot, ((parallelState - HCOVI_SLAVE_TO_1) * 2) + 1);
            TraceDriver (msg);
            error = TRUE;
        }
        if (! HcoviPossibleSlave (slot, masterPin + 1, slavePin + 1))
        {
            sprintf (msg, "Channel %d, on slot %d, cannot be a slave channel for master channel %d.", slavePin + 1, slot, masterPin + 1);
            TraceDriver (msg);
            error = TRUE;
        }
    }
    return error;
}

static void MasterConnectionName (UINT slot, UINT masterPin, char* name)
{
    int pinNumber = GetPinNumber (slot, masterPin);
    
    if (pinNumber > 0)
        snprintf (name, HCOVI_PIN_NAME_LENGTH, "HCOVI%d", pinNumber);
}

static UINT slaveMaskShifts [HCOVI_PINS] = {0, 0, 10, 0, 4 , 0 , 8, 0};

STISTATUS HcoviSetIParallel(UINT slot, UINT masterPin, UINT* slavePins, UINT pinCount, BOOL parallel)
{   // Internal (slot) parallel.
    UINT i;
    UINT slavePin;
    STISTATUS status = STISTATUS_OK;
    masterPin  = ValidHcoviPin  (slot, masterPin);

    if (masterPin != INVALIDPIN && masterPin % 2 == 1)
    {
        if (pinCount == 0)
            return status;
        else
            masterPin = INVALIDPIN;
    }

    if (masterPin != INVALIDPIN)
    {
        BOOL anyError = FALSE;
        char masterPinName [HCOVI_PIN_NAME_LENGTH];
        masterPinName[0] = '\0';
        if (parallel)
            MasterConnectionName (slot, masterPin, masterPinName);
        anyError |= ParallelMasterCheckError(slot, masterPin);
        for (i = 0 ; i < pinCount ; i++)
            anyError |= ParallelSlaveCheckError (slot, masterPin, slavePins[i]);
        if (anyError)
            return STISTATUS_ERROR;
        STEPREG slaveMask = 0x0000;
        for (i = 0 ; i < pinCount ; i++)
        {
            slavePin = ValidHcoviPin(slot, slavePins[i]);
            slaveMask |= (1 << slavePin);
            ShadowParallel (slot, masterPin, slavePin, parallel, masterPinName);
        }
        ShadowParallelCount (slot, masterPin, pinCount + 1, parallel);
        slaveMask <<= slaveMaskShifts[masterPin];
        STEPREG controlRegisterValue = GetShadowedRegister(slot, RELAY_ISHARE_SLAVE);
        if (parallel)
            controlRegisterValue |=   slaveMask;
        else            
            controlRegisterValue &=  ~slaveMask;

        WriteRegister (slot, RELAY_ISHARE_SLAVE, controlRegisterValue);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        status = STISTATUS_ERROR;
    }
    return status;
}

//static STEPREG slaveMasks [5] = {0x0100, 0x0200, 0x0400, 0x0800, 0x0000};
//static STEPREG masterMasks[5] = {0x1000, 0x2000, 0x4000, 0x8000, 0x0000};

static STISTATUS HcoviDisconnectSingle (UINT slot, UINT pin)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHcoviPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        // Stage 1 Gate off
        BOOL gatedOn = HcoviIsGatedOn(slot, pin + 1);
        HCOVI_SWITCH_MODE switchMode = HCOVI_GATE_SWITCH;
        StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot);
        if (testHeadBoard)
            switchMode = testHeadBoard->GetShadow().GetSwitchMode (pin);
        if (switchMode == HCOVI_GATE_SWITCH && gatedOn)
		{
            HcoviGateOff(slot, pin + 1, FALSE);
		}
        // Stage 2 relays
        if (switchMode == HCOVI_GATE_SWITCH && gatedOn)
            WaituSec (GetHotSwitchDelay (slot, pin));
        STEPREG relays = GetShadowedRegister(slot, RELAY_FORCE);
        relays &= ~ (0x0001 << pin);
        WriteRegister (slot, RELAY_FORCE, relays);
        ShadowRelay(slot, pin, HCOVI_RELAY_FORCE, HCOVI_RELAY_OPEN);
        relays = GetShadowedRegister(slot, RELAY_SENSE);
        relays &= ~ (0x0001 << pin);
        WriteRegister (slot, RELAY_SENSE, relays);
        ShadowRelay(slot, pin, HCOVI_RELAY_SENSE, HCOVI_RELAY_OPEN);
        relays = GetShadowedRegister(slot, RELAY_DIFF);
        relays |=   (0x0001 << pin);
        WriteRegister (slot, RELAY_DIFF, relays);
        ShadowRelay(slot, pin, HCOVI_RELAY_DIFF, HCOVI_RELAY_CLOSE);
        if (pin < 2)
        {
            relays = GetShadowedRegister(slot, RELAY_ANALOG);
            relays &= ~ (0x0003 << pin * 2);
            WriteRegister (slot, RELAY_ANALOG, relays);
            ShadowABRelay (slot, (HCOVI_BOARD_RELAY_SET) (HCOVI_RELAY_ABUS1 + pin * 2), HCOVI_RELAY_OPEN);
            ShadowABRelay (slot, (HCOVI_BOARD_RELAY_SET) (HCOVI_RELAY_ABUS2 + pin * 2), HCOVI_RELAY_OPEN);
            ShadowRelay   (slot, pin, HCOVI_RELAY_ANALOG_FORCE, HCOVI_RELAY_OPEN);
            ShadowRelay   (slot, pin, HCOVI_RELAY_ANALOG_SENSE, HCOVI_RELAY_OPEN);
        }
        // Stage 3 Gate on
        if (switchMode == HCOVI_GATE_SWITCH && gatedOn)
        {
            WaituSec (1000);     // For relay close
            HcoviGateOn(slot, pin + 1, FALSE);
        }
        ShadowConnection(slot, pin, HCOVI_DISCONNECTED, HCOVI_GATE_SWITCH);
        ShadowAnalogConnection(slot, pin, HCOVI_DISCONNECTED);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        status = STISTATUS_ERROR;
    }
    return status;
}

static BOOL HcoviConnectStage1(UINT* slot, UINT* pin, UINT pinCount, HCOVI_SWITCH_MODE switchMode, BOOL* gateFlags)
{
    UINT i;
    BOOL gateDelay = FALSE;
    // Stage 1 Gate off
    for (i = 0 ; i < pinCount ; i++)
    {
        gateFlags[i] = HcoviIsGatedOn(slot[i], pin[i] + 1);
        if (switchMode == HCOVI_GATE_SWITCH && gateFlags[i])
        {
            HcoviGateOffSingle(slot[i], pin[i] + 1, FALSE);
            gateDelay = TRUE;
        }
    }
    return gateDelay;
}

static void HcoviConnectStage2(UINT* slot, UINT* pin, UINT pinCount, HCOVI_CONNECTION_MODE mode)
{
    UINT i;
    // Stage 2 Force relay
    for (i = 0 ; i < pinCount ; i++)
    {
        STEPREG forceRelays = GetShadowedRegister(slot[i], RELAY_FORCE);
        STEPREG senseRelays = GetShadowedRegister(slot[i], RELAY_SENSE);
        STEPREG diffRelays  = GetShadowedRegister(slot[i], RELAY_DIFF);
        switch (mode)
        {
        case HCOVI_LOCAL:
            forceRelays |=   (0x0001 << pin[i]);
            senseRelays &= ~ (0x0001 << pin[i]);
            diffRelays  |=   (0x0001 << pin[i]);
            ShadowRelay(slot[i], pin[i], HCOVI_RELAY_FORCE, HCOVI_RELAY_CLOSE);
            ShadowRelay(slot[i], pin[i], HCOVI_RELAY_SENSE, HCOVI_RELAY_OPEN);
            ShadowRelay(slot[i], pin[i], HCOVI_RELAY_DIFF,  HCOVI_RELAY_CLOSE);
            break;
        case HCOVI_REMOTE:
            forceRelays |=   (0x0001 << pin[i]);
            senseRelays |=   (0x0001 << pin[i]);
            diffRelays  |=   (0x0001 << pin[i]);
            ShadowRelay(slot[i], pin[i], HCOVI_RELAY_FORCE, HCOVI_RELAY_CLOSE);
            ShadowRelay(slot[i], pin[i], HCOVI_RELAY_SENSE, HCOVI_RELAY_CLOSE);
            ShadowRelay(slot[i], pin[i], HCOVI_RELAY_DIFF,  HCOVI_RELAY_OPEN);
            break;
        case HCOVI_VM:
            forceRelays &= ~ (0x0001 << pin[i]);
            senseRelays |=   (0x0001 << pin[i]);
            diffRelays  &= ~ (0x0001 << pin[i]);
            ShadowRelay(slot[i], pin[i], HCOVI_RELAY_FORCE, HCOVI_RELAY_OPEN);
            ShadowRelay(slot[i], pin[i], HCOVI_RELAY_SENSE, HCOVI_RELAY_CLOSE);
            ShadowRelay(slot[i], pin[i], HCOVI_RELAY_DIFF,  HCOVI_RELAY_OPEN);
            break;
        case HCOVI_REMOTE_HIZ:
#ifdef WIN32
            forceRelays &= ~ (0x0001 << pin[i]);
            senseRelays |=   (0x0001 << pin[i]);
            diffRelays  |=   (0x0001 << pin[i]);
            ShadowRelay(slot[i], pin[i], HCOVI_RELAY_FORCE, HCOVI_RELAY_OPEN);
            ShadowRelay(slot[i], pin[i], HCOVI_RELAY_SENSE, HCOVI_RELAY_CLOSE);
            ShadowRelay(slot[i], pin[i], HCOVI_RELAY_DIFF,  HCOVI_RELAY_CLOSE);
#else
			if ( DisableHcoviRemoteHiz != FALSE )
			{
				forceRelays &= ~ (0x0001 << pin[i]);
				senseRelays |=   (0x0001 << pin[i]);
				diffRelays  |=   (0x0001 << pin[i]);
				ShadowRelay(slot[i], pin[i], HCOVI_RELAY_FORCE, HCOVI_RELAY_OPEN);
				ShadowRelay(slot[i], pin[i], HCOVI_RELAY_SENSE, HCOVI_RELAY_CLOSE);
				ShadowRelay(slot[i], pin[i], HCOVI_RELAY_DIFF,  HCOVI_RELAY_CLOSE);
			}
			else
			{
				forceRelays |=   (0x0001 << pin[i]);
				senseRelays |=   (0x0001 << pin[i]);
				diffRelays  &= ~ (0x0001 << pin[i]);
				ShadowRelay(slot[i], pin[i], HCOVI_RELAY_FORCE, HCOVI_RELAY_CLOSE);
				ShadowRelay(slot[i], pin[i], HCOVI_RELAY_SENSE, HCOVI_RELAY_CLOSE);
				ShadowRelay(slot[i], pin[i], HCOVI_RELAY_DIFF,  HCOVI_RELAY_OPEN);
			}
#endif
            break;
        }
        WriteRegister (slot[i], RELAY_FORCE, forceRelays);
        WriteRegister (slot[i], RELAY_SENSE, senseRelays);
        WriteRegister (slot[i], RELAY_DIFF,  diffRelays);
    }
}

static void HcoviConnectStage3(UINT* slot, UINT* pin, UINT pinCount, HCOVI_CONNECTION_MODE mode, HCOVI_SWITCH_MODE switchMode, BOOL* gateFlags)
{
    UINT i;
    // Stage 3 Gate on
    for (i = 0 ; i < pinCount ; i++)
    {
        if (switchMode == HCOVI_GATE_SWITCH && gateFlags[i])
            HcoviGateOnSingle(slot[i], pin[i] + 1, FALSE);
        ShadowConnection (slot[i], pin[i], mode, switchMode);
    }
}

STISTATUS HcoviConnectP(UINT* slot, UINT* pinIn, UINT pinCount, HCOVI_CONNECTION_MODE mode, HCOVI_SWITCH_MODE switchMode)
{
    UINT i, j, offset;
    STISTATUS status = STISTATUS_OK;
    if (mode == HCOVI_DISCONNECTED)
        return HcoviDisconnectP(slot, pinIn, pinCount);
    if (!slot || !pinIn || !pinCount || mode > HCOVI_REMOTE_HIZ)
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        return STISTATUS_ERROR;
    }

    UINT *slot_ar = NULL;
    UINT *pin_ar  = NULL;
    UINT  ar_size = 0;
    HcoviParallelList list;

    for (i = 0; i < pinCount; ++i)
    {
        if (GetParallelChannelList(slot[i], pinIn[i], list) &&
            ValidMasterSlaveList (list))
        {
            ar_size += list.count;
            pin_ar  = (UINT*)realloc (pin_ar,  ar_size * sizeof (UINT));
            slot_ar = (UINT*)realloc (slot_ar, ar_size * sizeof (UINT));
            if (pin_ar && slot_ar)
            {
                for (j = 0, offset = ar_size - list.count; j < list.count; ++j, ++offset)
                {
                    pin_ar [offset] = list.pins[j];
                    slot_ar[offset] = list.slots[j];
                }
            }
            else
            {
                free (pin_ar);
                free (slot_ar);
                return STISTATUS_ERROR;
            }
        }
        else
        {
            free (pin_ar);
            free (slot_ar);
            return STISTATUS_ERROR;
        }
    }

    BOOL * gateFlags = new BOOL[ar_size];
    BOOL gateDelay = HcoviConnectStage1(slot_ar, pin_ar, ar_size, switchMode, gateFlags);
    // Stage 2 Force/Sense relays
    if (switchMode == HCOVI_GATE_SWITCH && gateDelay)
        WaituSec (GetHotSwitchDelay (slot_ar[0], pin_ar[0]));
    HcoviConnectStage2(slot_ar, pin_ar, ar_size, mode);
    // Stage 3 Gate on
    if (switchMode == HCOVI_GATE_SWITCH && gateDelay)
        WaituSec (1000);     // For relay close
    HcoviConnectStage3(slot_ar, pin_ar, ar_size, mode, switchMode, gateFlags);
    delete [] gateFlags;
    free (pin_ar);
    free (slot_ar);
    return status;
}

static STISTATUS HcoviConnectSingle(UINT slot, UINT pin, HCOVI_CONNECTION_MODE mode, HCOVI_SWITCH_MODE switchMode)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHcoviPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        // Stage 1 Gate off
        BOOL gatedOn = HcoviIsGatedOn(slot, pin + 1);
        if (switchMode == HCOVI_GATE_SWITCH && gatedOn)
            HcoviGateOffSingle(slot, pin + 1, FALSE);
        // Stage 2 Force/Sense relays
        if (switchMode == HCOVI_GATE_SWITCH && gatedOn)
            WaituSec (GetHotSwitchDelay (slot, pin));
        STEPREG forceRelays = GetShadowedRegister(slot, RELAY_FORCE);
        STEPREG senseRelays = GetShadowedRegister(slot, RELAY_SENSE);
        STEPREG diffRelays  = GetShadowedRegister(slot, RELAY_DIFF);
        switch (mode)
        {
        case HCOVI_LOCAL:
            forceRelays |=   (0x0001 << pin);
            senseRelays &= ~ (0x0001 << pin);
            diffRelays  |=   (0x0001 << pin);
            ShadowRelay(slot, pin, HCOVI_RELAY_FORCE, HCOVI_RELAY_CLOSE);
            ShadowRelay(slot, pin, HCOVI_RELAY_SENSE, HCOVI_RELAY_OPEN);
            ShadowRelay(slot, pin, HCOVI_RELAY_DIFF,  HCOVI_RELAY_CLOSE);
            break;
        case HCOVI_REMOTE:
            forceRelays |=   (0x0001 << pin);
            senseRelays |=   (0x0001 << pin);
            diffRelays  |=   (0x0001 << pin);
            ShadowRelay(slot, pin, HCOVI_RELAY_FORCE, HCOVI_RELAY_CLOSE);
            ShadowRelay(slot, pin, HCOVI_RELAY_SENSE, HCOVI_RELAY_CLOSE);
            ShadowRelay(slot, pin, HCOVI_RELAY_DIFF,  HCOVI_RELAY_CLOSE);
            break;
        case HCOVI_VM:
            forceRelays &= ~ (0x0001 << pin);
            senseRelays |=   (0x0001 << pin);
            diffRelays  &= ~ (0x0001 << pin);
            ShadowRelay(slot, pin, HCOVI_RELAY_FORCE, HCOVI_RELAY_OPEN);
            ShadowRelay(slot, pin, HCOVI_RELAY_SENSE, HCOVI_RELAY_CLOSE);
            ShadowRelay(slot, pin, HCOVI_RELAY_DIFF,  HCOVI_RELAY_OPEN);
            break;
        case HCOVI_REMOTE_HIZ:
#ifdef WIN32
            forceRelays &= ~ (0x0001 << pin);
            senseRelays |=   (0x0001 << pin);
            diffRelays  |=   (0x0001 << pin);
            ShadowRelay(slot, pin, HCOVI_RELAY_FORCE, HCOVI_RELAY_OPEN);
            ShadowRelay(slot, pin, HCOVI_RELAY_SENSE, HCOVI_RELAY_CLOSE);
            ShadowRelay(slot, pin, HCOVI_RELAY_DIFF,  HCOVI_RELAY_CLOSE);
#else
			if ( DisableHcoviRemoteHiz != FALSE )
			{
				forceRelays &= ~ (0x0001 << pin);
				senseRelays |=   (0x0001 << pin);
				diffRelays  |=   (0x0001 << pin);
				ShadowRelay(slot, pin, HCOVI_RELAY_FORCE, HCOVI_RELAY_OPEN);
				ShadowRelay(slot, pin, HCOVI_RELAY_SENSE, HCOVI_RELAY_CLOSE);
				ShadowRelay(slot, pin, HCOVI_RELAY_DIFF,  HCOVI_RELAY_CLOSE);
			}
			else
			{
				forceRelays |=   (0x0001 << pin);
				senseRelays |=   (0x0001 << pin);
				diffRelays  &= ~ (0x0001 << pin);
				ShadowRelay(slot, pin, HCOVI_RELAY_FORCE, HCOVI_RELAY_CLOSE);
				ShadowRelay(slot, pin, HCOVI_RELAY_SENSE, HCOVI_RELAY_CLOSE);
				ShadowRelay(slot, pin, HCOVI_RELAY_DIFF,  HCOVI_RELAY_OPEN);
			}
#endif
            break;
        case HCOVI_DISCONNECTED:
            forceRelays &= ~ (0x0001 << pin);
            senseRelays &= ~ (0x0001 << pin);
            diffRelays  |=   (0x0001 << pin);
            ShadowRelay(slot, pin, HCOVI_RELAY_FORCE, HCOVI_RELAY_OPEN);
            ShadowRelay(slot, pin, HCOVI_RELAY_SENSE, HCOVI_RELAY_OPEN);
            ShadowRelay(slot, pin, HCOVI_RELAY_DIFF,  HCOVI_RELAY_CLOSE);
            break;
        }
        WriteRegister (slot, RELAY_FORCE, forceRelays);
        WriteRegister (slot, RELAY_SENSE, senseRelays);
        WriteRegister (slot, RELAY_DIFF,  diffRelays);
        // Stage 3 Gate On
        if (switchMode == HCOVI_GATE_SWITCH && gatedOn)
        {
            WaituSec (1000);     // For relay close
            HcoviGateOnSingle(slot, pin + 1, FALSE);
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

STISTATUS HcoviConnect(UINT slot, UINT pin, HCOVI_CONNECTION_MODE mode, HCOVI_SWITCH_MODE switchMode)
{
//--------------------------------------------------------------------------------
// Set range to the best choice, and then set the force Dac.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_ERROR;
    HcoviParallelList list;
    int i;
    
    if (GetParallelChannelList(slot, pin, list))
    {
        status = STISTATUS_OK;
        if (ValidMasterSlaveList (list))
        {
            for (i = 0 ; i < list.count ; i++)
                status = HcoviConnectSingle (list.slots[i], list.pins[i] + 1, mode, switchMode);
        }
        else
            status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS HcoviConnectAnalog (UINT slot, UINT pin, HCOVI_CONNECTION_MODE mode, HCOVI_SWITCH_MODE switchMode)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHcoviPin  (slot, pin);

    if (pin != INVALIDPIN && pin < 2)
    {
        // Stage 1 Gate off
        UINT fMask = (0x0001 << (pin*2));
        UINT sMask = (0x0002 << (pin*2));
        BOOL gatedOn = HcoviIsGatedOn(slot, pin + 1);
        if (switchMode == HCOVI_GATE_SWITCH && gatedOn)
		{
            HcoviGateOff(slot, pin + 1, FALSE);
		}
        // Stage 2 Force/Sense relays
        if (switchMode == HCOVI_GATE_SWITCH && gatedOn)
            WaituSec (GetHotSwitchDelay (slot, pin));
        STEPREG analogRelays = GetShadowedRegister(slot, RELAY_ANALOG);
        STEPREG diffRelays   = GetShadowedRegister(slot, RELAY_DIFF);
        switch (mode)
        {
        case HCOVI_LOCAL:
            analogRelays |=   fMask;
            analogRelays &= ~ sMask;
            diffRelays   |=   (0x0001 << pin);
            ShadowABRelay(slot, (HCOVI_BOARD_RELAY_SET) (HCOVI_RELAY_ABUS1 + pin * 2), HCOVI_RELAY_CLOSE);
            ShadowABRelay(slot, (HCOVI_BOARD_RELAY_SET) (HCOVI_RELAY_ABUS2 + pin * 2), HCOVI_RELAY_OPEN);
            ShadowRelay(slot, pin, HCOVI_RELAY_ANALOG_FORCE, HCOVI_RELAY_CLOSE);
            ShadowRelay(slot, pin, HCOVI_RELAY_ANALOG_SENSE, HCOVI_RELAY_OPEN);
            ShadowRelay(slot, pin, HCOVI_RELAY_DIFF,  HCOVI_RELAY_CLOSE);
            break;
        case HCOVI_REMOTE:
            analogRelays |=   fMask;
            analogRelays |=   sMask;
            diffRelays   |=   (0x0001 << pin);
            ShadowABRelay(slot, (HCOVI_BOARD_RELAY_SET) (HCOVI_RELAY_ABUS1 + pin * 2), HCOVI_RELAY_CLOSE);
            ShadowABRelay(slot, (HCOVI_BOARD_RELAY_SET) (HCOVI_RELAY_ABUS2 + pin * 2), HCOVI_RELAY_CLOSE);
            ShadowRelay(slot, pin, HCOVI_RELAY_ANALOG_FORCE, HCOVI_RELAY_CLOSE);
            ShadowRelay(slot, pin, HCOVI_RELAY_ANALOG_SENSE, HCOVI_RELAY_CLOSE);
            ShadowRelay(slot, pin, HCOVI_RELAY_DIFF,  HCOVI_RELAY_CLOSE);
            break;
        case HCOVI_VM:
            analogRelays &= ~ fMask;
            analogRelays |=   sMask;
            diffRelays   &= ~ (0x0001 << pin);
            ShadowABRelay(slot, (HCOVI_BOARD_RELAY_SET) (HCOVI_RELAY_ABUS1 + pin * 2), HCOVI_RELAY_OPEN);
            ShadowABRelay(slot, (HCOVI_BOARD_RELAY_SET) (HCOVI_RELAY_ABUS2 + pin * 2), HCOVI_RELAY_CLOSE);
            ShadowRelay(slot, pin, HCOVI_RELAY_ANALOG_FORCE, HCOVI_RELAY_OPEN);
            ShadowRelay(slot, pin, HCOVI_RELAY_ANALOG_SENSE, HCOVI_RELAY_CLOSE);
            ShadowRelay(slot, pin, HCOVI_RELAY_DIFF,  HCOVI_RELAY_OPEN);
            break;
        case HCOVI_REMOTE_HIZ:
#ifdef WIN32
            analogRelays &= ~ fMask;
            analogRelays |=   sMask;
            diffRelays   |=   (0x0001 << pin);
            ShadowABRelay(slot, (HCOVI_BOARD_RELAY_SET) (HCOVI_RELAY_ABUS1 + pin * 2), HCOVI_RELAY_OPEN);
            ShadowABRelay(slot, (HCOVI_BOARD_RELAY_SET) (HCOVI_RELAY_ABUS2 + pin * 2), HCOVI_RELAY_CLOSE);
            ShadowRelay(slot, pin, HCOVI_RELAY_ANALOG_FORCE, HCOVI_RELAY_OPEN);
            ShadowRelay(slot, pin, HCOVI_RELAY_ANALOG_SENSE, HCOVI_RELAY_CLOSE);
            ShadowRelay(slot, pin, HCOVI_RELAY_DIFF,  HCOVI_RELAY_CLOSE);
#else
			if ( DisableHcoviRemoteHiz != FALSE )
			{
				analogRelays &= ~ fMask;
				analogRelays |=   sMask;
				diffRelays   |=   (0x0001 << pin);
				ShadowABRelay(slot, (HCOVI_BOARD_RELAY_SET) (HCOVI_RELAY_ABUS1 + pin * 2), HCOVI_RELAY_OPEN);
				ShadowABRelay(slot, (HCOVI_BOARD_RELAY_SET) (HCOVI_RELAY_ABUS2 + pin * 2), HCOVI_RELAY_CLOSE);
				ShadowRelay(slot, pin, HCOVI_RELAY_ANALOG_FORCE, HCOVI_RELAY_OPEN);
				ShadowRelay(slot, pin, HCOVI_RELAY_ANALOG_SENSE, HCOVI_RELAY_CLOSE);
				ShadowRelay(slot, pin, HCOVI_RELAY_DIFF,  HCOVI_RELAY_CLOSE);
			}
			else
			{
				analogRelays |=   fMask;
				analogRelays |=   sMask;
				diffRelays   &= ~ (0x0001 << pin);
				ShadowABRelay(slot, (HCOVI_BOARD_RELAY_SET) (HCOVI_RELAY_ABUS1 + pin * 2), HCOVI_RELAY_OPEN);
				ShadowABRelay(slot, (HCOVI_BOARD_RELAY_SET) (HCOVI_RELAY_ABUS2 + pin * 2), HCOVI_RELAY_CLOSE);
				ShadowRelay(slot, pin, HCOVI_RELAY_ANALOG_FORCE, HCOVI_RELAY_CLOSE);
				ShadowRelay(slot, pin, HCOVI_RELAY_ANALOG_SENSE, HCOVI_RELAY_CLOSE);
				ShadowRelay(slot, pin, HCOVI_RELAY_DIFF,  HCOVI_RELAY_OPEN);
			}
#endif
            break;
        case HCOVI_DISCONNECTED:
            analogRelays &= ~ fMask;
            analogRelays &= ~ sMask;
            diffRelays   |=   (0x0001 << pin);
            ShadowABRelay(slot, (HCOVI_BOARD_RELAY_SET) (HCOVI_RELAY_ABUS1 + pin * 2), HCOVI_RELAY_OPEN);
            ShadowABRelay(slot, (HCOVI_BOARD_RELAY_SET) (HCOVI_RELAY_ABUS2 + pin * 2), HCOVI_RELAY_OPEN);
            ShadowRelay(slot, pin, HCOVI_RELAY_ANALOG_FORCE, HCOVI_RELAY_OPEN);
            ShadowRelay(slot, pin, HCOVI_RELAY_ANALOG_SENSE, HCOVI_RELAY_OPEN);
            ShadowRelay(slot, pin, HCOVI_RELAY_DIFF,  HCOVI_RELAY_CLOSE);
            break;
        }
        WriteRegister (slot, RELAY_ANALOG, analogRelays);
        WriteRegister (slot, RELAY_DIFF,   diffRelays);
        // Stage 3 Gate On
        if (switchMode == HCOVI_GATE_SWITCH && gatedOn)
        {
            WaituSec (1000);     // For relay close
            HcoviGateOn(slot, pin + 1, FALSE);
        }
        ShadowAnalogConnection (slot, pin, mode);
    }
    else if (mode != HCOVI_DISCONNECTED)
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        status = STISTATUS_ERROR;
    }
    return status;
}

static BOOL HcoviDisconnectStage1(UINT* slot, UINT* pin, UINT pinCount, BOOL* gateFlags)
{
    UINT i;
    BOOL wasGatedOn = FALSE;
    HCOVI_SWITCH_MODE switchMode = HCOVI_GATE_SWITCH;
    // Stage 1 Gate off
    for (i = 0 ; i < pinCount ; i++)
    {
        gateFlags[i] = HcoviIsGatedOn(slot[i], pin[i] + 1);
        StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot[i]);
        if (testHeadBoard)
            switchMode = testHeadBoard->GetShadow().GetSwitchMode (pin[i]);
        if (switchMode == HCOVI_GATE_SWITCH && gateFlags[i])
        {
            HcoviGateOff(slot[i], pin[i] + 1, FALSE);
            wasGatedOn = TRUE;
        }
    }
    return wasGatedOn;
}

static void HcoviDisconnectStage2(UINT* slot, UINT* pin, UINT pinCount)
{
    UINT i;
    // Stage 2 relays
    for (i = 0 ; i < pinCount ; i++)
    {
        STEPREG relays = GetShadowedRegister(slot[i], RELAY_FORCE);
        relays &= ~ (0x0001 << pin[i]);
        WriteRegister (slot[i], RELAY_FORCE, relays);
        ShadowRelay(slot[i], pin[i], HCOVI_RELAY_FORCE, HCOVI_RELAY_OPEN);
        relays = GetShadowedRegister(slot[i], RELAY_SENSE);
        relays &= ~ (0x0001 << pin[i]);
        WriteRegister (slot[i], RELAY_SENSE, relays);
        ShadowRelay(slot[i], pin[i], HCOVI_RELAY_SENSE, HCOVI_RELAY_OPEN);
        relays = GetShadowedRegister(slot[i], RELAY_DIFF);
        relays |=   (0x0001 << pin[i]);
        WriteRegister (slot[i], RELAY_DIFF, relays);
        ShadowRelay(slot[i], pin[i], HCOVI_RELAY_DIFF, HCOVI_RELAY_CLOSE);
        if (pin[i] < 2)
        {
            relays = GetShadowedRegister(slot[i], RELAY_ANALOG);
            relays &= ~ (0x0003 << pin[i] * 2);
            WriteRegister (slot[i], RELAY_ANALOG, relays);
            ShadowABRelay (slot[i], (HCOVI_BOARD_RELAY_SET) (HCOVI_RELAY_ABUS1 + pin[i] * 2), HCOVI_RELAY_OPEN);
            ShadowABRelay (slot[i], (HCOVI_BOARD_RELAY_SET) (HCOVI_RELAY_ABUS2 + pin[i] * 2), HCOVI_RELAY_OPEN);
            ShadowRelay   (slot[i], pin[i], HCOVI_RELAY_ANALOG_FORCE, HCOVI_RELAY_OPEN);
            ShadowRelay   (slot[i], pin[i], HCOVI_RELAY_ANALOG_SENSE, HCOVI_RELAY_OPEN);
        }
    }
}

static void HcoviDisconnectStage3(UINT* slot, UINT* pin, UINT pinCount, BOOL* gateFlags)
{
    UINT i;
    // Stage 3 Gate on
    HCOVI_SWITCH_MODE switchMode = HCOVI_GATE_SWITCH;
    for (i = 0 ; i < pinCount ; i++)
    {
        StiHcoviBoard* testHeadBoard = HcoviGetTestHeadBoard (slot[i]);
        if (testHeadBoard)
            switchMode = testHeadBoard->GetShadow().GetSwitchMode (pin[i]);
        if (switchMode == HCOVI_GATE_SWITCH && gateFlags[i])
            HcoviGateOn(slot[i], pin[i] + 1, FALSE);
        ShadowConnection(slot[i], pin[i], HCOVI_DISCONNECTED, HCOVI_GATE_SWITCH);
        ShadowAnalogConnection(slot[i], pin[i], HCOVI_DISCONNECTED);
    }
}

STISTATUS HcoviDisconnectP(UINT* slot, UINT* pinIn, UINT pinCount)
{
    UINT i, j, offset;
    STISTATUS status = STISTATUS_OK;

    if (!slot || !pinIn || !pinCount)
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        return STISTATUS_ERROR;
    }

    UINT *slot_ar = NULL;
    UINT *pin_ar  = NULL;
    UINT  ar_size = 0;
    HcoviParallelList list;

    for (i = 0; i < pinCount; ++i)
    {
        if (GetParallelChannelList(slot[i], pinIn[i], list) &&
            ValidMasterSlaveList (list))
        {
            ar_size += list.count;
            pin_ar  = (UINT*)realloc (pin_ar,  ar_size * sizeof (UINT));
            slot_ar = (UINT*)realloc (slot_ar, ar_size * sizeof (UINT));
            if (pin_ar && slot_ar)
            {
                for (j = 0, offset = ar_size - list.count; j < list.count; ++j, ++offset)
                {
                    pin_ar [offset] = list.pins[j];
                    slot_ar[offset] = list.slots[j];
                }
            }
            else
            {
                free (pin_ar);
                free (slot_ar);
                return STISTATUS_ERROR;
            }
        }
        else
        {
            free (pin_ar);
            free (slot_ar);
            return STISTATUS_ERROR;
        }
    }

    BOOL * gateFlags = new BOOL[ar_size];
    BOOL gateDelay = HcoviDisconnectStage1(slot_ar, pin_ar, ar_size, gateFlags);
    // Stage 2 relays
    if (gateDelay)
        WaituSec (GetHotSwitchDelay (slot_ar[0], pin_ar[0]));
    HcoviDisconnectStage2(slot_ar, pin_ar, ar_size);
    // Stage 3 Gate on
    if (gateDelay)
        WaituSec (1000);
    HcoviDisconnectStage3(slot_ar, pin_ar, ar_size, gateFlags);
    delete [] gateFlags;
    free (pin_ar);
    free (slot_ar);
    return status;
}

STISTATUS HcoviDisconnect(UINT slot, UINT pin)
{
//--------------------------------------------------------------------------------
// Set range to the best choice, and then set the force Dac.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_ERROR;
    HcoviParallelList list;
    int i;
    
    if (GetParallelChannelList(slot, pin, list))
    {
        status = STISTATUS_OK;
        if (ValidMasterSlaveList (list))
        {
            for (i = 0 ; i < list.count ; i++)
                status = HcoviDisconnectSingle (list.slots[i], list.pins[i] + 1);
        }
        else
            status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS HcoviClearTemperatureAlarms(UINT slot)
{
    STISTATUS status = STISTATUS_OK;
    slot = ValidHcoviSlot (slot);
    if (slot != INVALIDSLOT)
    {
        WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x0203);
        WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x0003);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE15));
        status = STISTATUS_ERROR;
    }
    return status;
}

BOOL HcoviTemperatureAlarms(UINT slot, UINT pin)
{
    pin  = ValidHcoviPin  (slot, pin);
    BOOL alarm = FALSE;
    if (pin != INVALIDPIN)
    {
        STEPREG alarmRegisterValue = 0;
        ReadRegister (slot, TEMPERATURE_ALARMS, &alarmRegisterValue);
        STEPREG alarmMask = 0x0001 << pin;
        alarmMask &= alarmRegisterValue;
        alarmMask >>= pin;
        alarm = alarmMask;
        ShadowTemperatureAlarm(slot, pin, alarm);
    }
    else
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE15));
    return alarm;
}

STISTATUS HcoviClearClampAlarms(UINT slot)
{
    STISTATUS status = STISTATUS_OK;
    slot = ValidHcoviSlot (slot);
    if (slot != INVALIDSLOT)
    {
        WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x0803);
        WriteRegister (slot, HCOVI_CONTROL_STATUS, 0x0003);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE15));
        status = STISTATUS_ERROR;
    }
    return status;
}

HCOVI_CLAMP_ALARM_STATE HcoviClampAlarms(UINT slot, UINT pin)
{
    pin  = ValidHcoviPin  (slot, pin);
    HCOVI_CLAMP_ALARM_STATE alarm = HCOVI_ALARM_NONE;
    if (pin != INVALIDPIN)
    {
        if (HcoviIsGatedOn(slot, pin + 1))
        {
            STEPREG alarmRegisterValue = 0;
            ReadRegister (slot, CLAMP_ALARM_REGISTER, &alarmRegisterValue);
            STEPREG alarmMask = 0x0003 << (pin * 2);
            alarmMask &= alarmRegisterValue;
            alarmMask >>= (pin * 2);
            alarm = (HCOVI_CLAMP_ALARM_STATE)alarmMask;
            ShadowClampAlarms(slot, pin, alarm);
        }
    }
    else
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE15));
    return alarm;
}

static STEPREG AlarmRegisterGatedOnMask (UINT slot)
{
    int i;
    STEPREG mask = 0;
    STEPREG maskBits = 0x0003;

    for (i = 0 ; i < HCOVI_PINS ; i++)
    {
        if (HcoviIsGatedOn(slot, i + 1))
            mask |= maskBits;
        maskBits <<= 2;
    }
    return mask;
}

BOOL HcoviAnyClampAlarms(UINT slot)
{
    slot = ValidHcoviSlot (slot);
    BOOL alarm = FALSE;
    if (slot != INVALIDSLOT)
    {
        STEPREG alarmRegisterValue = 0;
        ReadRegister (slot, CLAMP_ALARM_REGISTER, &alarmRegisterValue);
        alarmRegisterValue &= AlarmRegisterGatedOnMask (slot);
        if (alarmRegisterValue != 0)
            alarm = TRUE;
    }
    else
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE15));
    return alarm;
}

STISTATUS HcoviSetForceGain (UINT slot, UINT pin, HCOVI_RANGES range, double gain)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHcoviPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        StiHcoviCalibration* calibration = GetCalibration(slot);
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

STISTATUS HcoviSetForceOffset (UINT slot, UINT pin, HCOVI_RANGES range, double offset)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHcoviPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        StiHcoviCalibration* calibration = GetCalibration(slot);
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

STISTATUS HcoviSetMeasureGain (UINT slot, UINT pin, HCOVI_RANGES range, double gain)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHcoviPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        StiHcoviCalibration* calibration = GetCalibration(slot);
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

STISTATUS HcoviSetMeasureOffset (UINT slot, UINT pin, HCOVI_RANGES range, double offset)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHcoviPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        StiHcoviCalibration* calibration = GetCalibration(slot);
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

STISTATUS HcoviSetParallelMeasureGain (UINT slot, UINT pin, UINT slaves, HCOVI_RANGES range, double gain)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHcoviPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        StiHcoviCalibration* calibration = GetCalibration(slot);
        if (calibration)
            calibration->SetParallelMeasureGain(pin, slaves, range, gain);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE17));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS HcoviSetParallelMeasureOffset (UINT slot, UINT pin, UINT slaves, HCOVI_RANGES range, double offset)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHcoviPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        StiHcoviCalibration* calibration = GetCalibration(slot);
        if (calibration)
            calibration->SetParallelMeasureOffset(pin, slaves, range, offset);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE17));
        status = STISTATUS_ERROR;
    }
    return status;
}

UINT HcoviChannelCount (UINT slot)
{
    return HCOVI_PINS;
}

BOOL HcoviIsRangeValid (UINT slot, HCOVI_RANGES range)
{   // Force range.
    BOOL rangeValid = TRUE;
    if (range == HCOVI_RANGE_2V || range == HCOVI_RANGE_1V)
        rangeValid = FALSE;
    if (! HcoviIsHcovi(slot))
        rangeValid = FALSE;
    return rangeValid;
}

BOOL HcoviIsCVRangeValid (UINT slot, HCOVI_RANGES range)
{   // Clamp voltage range.
    BOOL rangeValid = FALSE;
    if (range == HCOVI_RANGE_8V)
        rangeValid = TRUE;
    if (! HcoviIsHcovi(slot))
        rangeValid = FALSE;
    return rangeValid;
}

BOOL HcoviIsCIRangeValid (UINT slot, HCOVI_RANGES range)
{   // Clamp current range.
    BOOL rangeValid = FALSE;
    if (range == HCOVI_RANGE_1A)
        rangeValid = TRUE;
    if (! HcoviIsHcovi(slot))
        rangeValid = FALSE;
    return rangeValid;
}
static const HcoviChannelState& GetChannelHsState (UINT slot, UINT channel)
{
    StiHcoviBoard* board = HcoviGetTestHeadBoard(slot);
    return board->GetShadow().GetChannel(channel);
}

static void GoToParallel (UINT slot, UINT pin, const HcoviChannelState& storedState)
{
    const HcoviChannelState& hardwareState = GetChannelHsState(slot, pin);
    UINT channel = pin + 1;
    UINT master;
    if (storedState.parallelState != hardwareState.parallelState)
        if (storedState.parallelState == HCOVI_INDEPENDENT)
        {
            master = ((hardwareState.parallelState - 2) * 2) + 1;
            HcoviSetIParallel (slot, master, &channel, 1,FALSE);
        }
        else
        {
            master = ((storedState.parallelState - 2) * 2) + 1;
            HcoviSetIParallel (slot, master, &channel, 1, TRUE);
        }
}

static void GoToConnect (UINT slot, UINT pin, const HcoviChannelState& storedState)
{
    const HcoviChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.connection == HCOVI_DISCONNECTED)
    {   // if the connection and analog connection are different, 
        // then the disconnected on must go first due to shared relays.
        if (storedState.connection != hardwareState.connection)
            HcoviConnect(slot, pin + 1, storedState.connection, HCOVI_GATE_SWITCH);
        if (storedState.analogConnection != hardwareState.analogConnection)
            HcoviConnectAnalog(slot, pin + 1, storedState.analogConnection, HCOVI_GATE_SWITCH);
    }
    else
    {
        if (storedState.analogConnection != hardwareState.analogConnection)
            HcoviConnectAnalog(slot, pin + 1, storedState.analogConnection, HCOVI_GATE_SWITCH);
        if (storedState.connection != hardwareState.connection)
            HcoviConnect(slot, pin + 1, storedState.connection, HCOVI_GATE_SWITCH);
    }
}

static void GoToGate (UINT slot, UINT pin, const HcoviChannelState& storedState)
{
    const HcoviChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.gated != hardwareState.gated)
	{
        if (storedState.gated)
		{
            HcoviGateOff (slot, pin + 1, FALSE);
		}
        else
		{
            HcoviGateOn  (slot, pin + 1, FALSE);
		}
	}
}

static void GoToRelays (UINT slot, UINT pin, const HcoviChannelState& storedState)
{
    const HcoviChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.relays[HCOVI_RELAY_FORCE] != hardwareState.relays[HCOVI_RELAY_FORCE])
        HcoviSetRelays(slot, pin + 1, storedState.relays[HCOVI_RELAY_FORCE], HCOVI_RELAY_FORCE);
    if (storedState.relays[HCOVI_RELAY_SENSE] != hardwareState.relays[HCOVI_RELAY_SENSE])
        HcoviSetRelays(slot, pin + 1, storedState.relays[HCOVI_RELAY_SENSE], HCOVI_RELAY_SENSE);
    if (storedState.relays[HCOVI_RELAY_CALIBRATION] != hardwareState.relays[HCOVI_RELAY_CALIBRATION])
        HcoviSetRelays(slot, pin + 1, storedState.relays[HCOVI_RELAY_CALIBRATION], HCOVI_RELAY_CALIBRATION);
    if (storedState.relays[HCOVI_RELAY_CBIT] != hardwareState.relays[HCOVI_RELAY_CBIT])
        HcoviSetCBits(slot, pin + 1, storedState.relays[HCOVI_RELAY_CBIT]);
    if (storedState.localGroundSense != hardwareState.localGroundSense)
        HcoviConnectLocalGroundSense (slot, storedState.localGroundSense);
}

static void GoToForce (UINT slot, UINT pin, const HcoviChannelState& storedState)
{
    const HcoviChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (IsStateChanged(slot, pin, storedState.mode, storedState.range) ||
        storedState.clampLoDacParallel != hardwareState.clampLoDacParallel ||
        storedState.clampHiDacParallel != hardwareState.clampHiDacParallel ||
        storedState.forceDacParallel != hardwareState.forceDacParallel)
        if (storedState.mode == HCOVI_MODE_CURRENT)
            HcoviSetCurrent(slot, pin + 1, storedState.forceDacParallel, storedState.clampHiDacParallel, storedState.clampLoDacParallel, storedState.range);
        else
            HcoviSetVoltage(slot, pin + 1, storedState.forceDacParallel, storedState.clampHiDacParallel, storedState.clampLoDacParallel, storedState.currentMeasureRange, storedState.range);
}

static void GoToCompensation (UINT slot, UINT pin, const HcoviChannelState& storedState)
{
    const HcoviChannelState& hardwareState = GetChannelHsState(slot, pin);
//    if (storedState.compensationCapGain != hardwareState.compensationCapGain ||
//        storedState.compensationCapTime != hardwareState.compensationCapTime)
//        HcoviSetCompensationUser(slot, pin + 1, storedState.compensationCapGain, storedState.compensationCapTime);
    if (storedState.compensationCap != hardwareState.compensationCap)
        HcoviSetCompensationByCapOnly(slot, pin + 1, storedState.compensationCap);
}

static void GoToSetMeasure (UINT slot, UINT pin, const HcoviChannelState& storedState)
{
    const HcoviChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.measureMode         != hardwareState.measureMode         || 
        storedState.voltageMeasureRange != hardwareState.voltageMeasureRange || 
        storedState.currentMeasureRange != hardwareState.currentMeasureRange) 
    {
        HCOVI_RANGES measureRange = storedState.currentMeasureRange;
        if (storedState.measureMode == HCOVI_MODE_VOLTAGE || storedState.measureMode == HCOVI_MODE_DIFFERENTIAL)
            measureRange = storedState.voltageMeasureRange;
        HcoviSetMeasure (slot, pin + 1, storedState.measureMode, measureRange, FALSE);
    }
}


static BOOL PowerUp (UINT slot, UINT channel, const HcoviChannelState& storedState)
{
    const HcoviChannelState& hardwareState = GetChannelHsState(slot, channel);
    BOOL powerUp = TRUE;
    if (storedState.connection == HCOVI_DISCONNECTED && hardwareState.connection != HCOVI_DISCONNECTED)
        powerUp = FALSE;

    if (! storedState.gated && hardwareState.gated)
        powerUp = FALSE;
    return powerUp;
}

STISTATUS HcoviGotoStoredState (UINT slot, UINT pin, const HcoviChannelState& storedState)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHcoviPin (slot, pin);
    if (pin != INVALIDPIN)
    {
        if (PowerUp(slot, pin, storedState))
        {   // Turning things on.
            GoToParallel    (slot, pin, storedState);
            if (storedState.parallelState == HCOVI_INDEPENDENT || storedState.parallelState == HCOVI_MASTER)
            {   // This protection is required because the envision GDT interface updates channels that have not changed.
                // A side effect of this is you do not get error messages when a slave channel is directly edited.
                GoToConnect     (slot, pin, storedState);
                GoToCompensation(slot, pin, storedState);
                GoToRelays      (slot, pin, storedState);
                GoToGate        (slot, pin, storedState);
                GoToForce       (slot, pin, storedState);
                GoToSetMeasure  (slot, pin, storedState);
//                GoToMeasureSetup(slot, pin, storedState);
            }
        }
        else
        {   // Turning things off.
            if (storedState.parallelState == HCOVI_INDEPENDENT || storedState.parallelState == HCOVI_MASTER)
            {   // This protection is required because the envision GDT interface updates channels that have not changed.
                // A side effect of this is you do not get error messages when a slave channel is directly edited.
                GoToSetMeasure  (slot, pin, storedState);
//                GoToMeasureSetup(slot, pin, storedState);
                GoToForce       (slot, pin, storedState);
                GoToGate        (slot, pin, storedState);
                GoToRelays      (slot, pin, storedState);
                GoToCompensation(slot, pin, storedState);
                GoToConnect     (slot, pin, storedState);
            }
            GoToParallel    (slot, pin, storedState);
        }
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE19));
        status = STISTATUS_ERROR;
    }
    return status;
}

static void SetTestState (UINT slot, UINT pin, HcoviChannelState* testState)
{
    StiHcoviBoard* board = HcoviGetTestHeadBoard(slot);
    if (board)
        board->ModShadow().SetTestState (pin, testState);
}

STISTATUS HcoviTestAndUpdateState (UINT slot, UINT pin, HcoviChannelState& testState)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidHcoviPin  (slot, pin);
    if (pin != INVALIDPIN)
    {
        if (testState.parallelState == HCOVI_INDEPENDENT || testState.parallelState == HCOVI_MASTER)
        {   // This protection is required because the envision GDT interface updates channels that have not changed.
            // A side effect of this is you do not get error messages when a slave channel is directly edited.
            SuppressRegisterIO (TRUE);
            SetTestState (slot, pin, &testState);
            
            HCOVI_CONNECTION_MODE amode = testState.analogConnection;
            if (testState.connection == HCOVI_DISCONNECTED)
            {   // if the connection and analog connection are different, 
                // then the disconnected on must go first due to shared relays.
                HcoviConnect       (slot, pin + 1, testState.connection, HCOVI_HOT_SWITCH);
                HcoviConnectAnalog (slot, pin + 1, amode, HCOVI_HOT_SWITCH);
            }
            else
            {
                HcoviConnectAnalog (slot, pin + 1, amode, HCOVI_HOT_SWITCH);
                HcoviConnect       (slot, pin + 1, testState.connection, HCOVI_HOT_SWITCH);
            }
//            GoToRelays    (slot, pin, storedState);
//            GoToGate      (slot, pin, storedState);
            HcoviGetTestHeadBoard(slot)->ModShadow().SwitchModeIndex(pin);
            HcoviGetTestHeadBoard(slot)->ModShadow().SwitchMeasureModeIndex(pin);
            if (testState.mode == HCOVI_MODE_CURRENT)
                HcoviSetCurrent(slot, pin + 1, testState.forceDacParallel, testState.clampHiDacParallel, testState.clampLoDacParallel, testState.range);
            else
                HcoviSetVoltage(slot, pin + 1, testState.forceDacParallel, testState.clampHiDacParallel, testState.clampLoDacParallel, testState.currentMeasureRange, testState.range);
//            HcoviSetCompensationUser(slot, pin + 1, testState.compensationCapGain, testState.compensationCapTime);
//            HcoviSetCompensationByCapOnly(slot, pin + 1, testState.compensationCap);
//            HCOVI_RANGES measureRange = testState.currentMeasureRange;
//            if (testState.measureMode == HCOVI_MODE_VOLTAGE || testState.measureMode == HCOVI_MODE_DIFFERENTIAL)
//                measureRange = testState.voltageMeasureRange;
//            HcoviSetMeasure (slot, pin + 1, testState.measureMode, measureRange, FALSE);
//            HcoviMeasureSetup (slot, pin + 1, 0, testState.measureSetupMode, testState.measureSamples, testState.measurePeriod, testState.measureSyncbusLine, TRUE);
            SetTestState (slot, pin, NULL);
            SuppressRegisterIO (FALSE);
        }
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE19));
        status = STISTATUS_ERROR;
    }
    return status;
}

