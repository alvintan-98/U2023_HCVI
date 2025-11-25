/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "StdAfx.h"

#include "math.h"

#include "../IDriversRes.h"
#include "../StepBusIo.h"
#include "../Sequencer.h"
#include "FcsIDriver.h"

#include "TraceMessage.h"
#include "MSVSDefs.h"

//-----------------------------------------------------------------------------
// Fcs primative level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

static void TraceDriver (const char * messageText)
{
#ifdef WIN32
    TraceIDriver(messageText, TH_SLOT_FCS);
#else
	StiTraceForEnvision ( messageText, STITRACE_DRIVER_GENERAL, STITRACE_STATUS_ERROR );
#endif
}

StiFcsBoard* FcsGetTestHeadBoard (UINT slot)
{
    return (StiFcsBoard*) GetTestHeadBoard (slot, TH_SLOT_FCS);
}
	
static int ValidFcsSlot (UINT slot)
{
    if (! FcsGetTestHeadBoard (slot))
    {
        char message[512];
        sprintf (message, LoadIDriverString (IDS_DRIVER_TRACE21), slot, "Fcs");
        TraceDriver (message);
        slot = INVALIDSLOT;
    }

    return slot;
}

static int ValidFcsPin (int slot, int pin)
{
    if (ValidFcsSlot(slot) == INVALIDSLOT)
        return INVALIDPIN;
    
    if (pin <= 0 || pin > FCS_PINS)
    {
        char message[512];
        sprintf (message, LoadIDriverString (IDS_OVIDRIVER_TRACE5), pin);
        TraceDriver (message);
        return INVALIDPIN;
    }
    return pin - 1;
}

static void ShadowRange (UINT slot, UINT pin, FCS_RANGES range, FCS_CHANNEL_MODE mode)
{
    StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowRange (pin, range, mode);
}

static BOOL IsStateChanged (UINT slot, UINT pin, FCS_CHANNEL_MODE mode, FCS_RANGES fRange)
{
    BOOL changed = TRUE;
    StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard (slot);
    if (testHeadBoard)
        changed = testHeadBoard->IsStateChanged (pin, mode, fRange);
    return changed;
}

static void ShadowForce (UINT slot, UINT pin, double force)
{
    StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowForce (pin, force);
}

static void ShadowShutdownEnable (UINT slot, UINT pin, BOOL enable)
{
    StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowShutdownEnable (pin, enable);
}

static void ShadowMeasure (UINT slot, UINT pin, double measureValue, FCS_RANGES range, FCS_CHANNEL_MODE mode, int average)
{
    StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard (slot);
    if (testHeadBoard)
    {
        testHeadBoard->ShadowMeasureSetup(pin, 1, FCS_INTERNAL, SYNCBUS_LINE_1);  // Turn off
        testHeadBoard->ShadowMeasure (pin, measureValue, range, mode, average);
    }
}

static void ShadowSetMeasure (UINT slot, UINT pin, FCS_CHANNEL_MODE measureMode, FCS_RANGES measureRange)
{
    StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowSetMeasure (pin, measureMode, measureRange);
}

static void ShadowMeasureSetup (UINT slot, UINT pin, int numberSamples, FCS_MEASURE_MODE mode, SYNCBUS_LINE line)
{
    StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowMeasureSetup (pin, numberSamples, mode, line);
}

static void ShadowCalRelay (UINT slot, FCS_CAL_RELAY_SET relay, FCS_RELAY_COMMAND command)
{
    StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowCalRelay (relay, command);
}

static void ShadowRelay (UINT slot, UINT pin, FCS_RELAY_SET set, FCS_RELAY_COMMAND command)
{
    StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowRelay (pin, set, command);
}

static void ShadowGateControl (UINT slot, FCS_GATE_SOURCE source, FCS_GATE_TRIG_MODE mode, SYNCBUS_LINE line)
{
    StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowGateControl (source, mode, line);
}

static void ShadowGateTime (UINT slot, double onTime)
{
    StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowGateTime (onTime);
}

static void ShadowGateOffMode (UINT slot, UINT pin, FCS_GATEOFF_MODE mode)
{
    StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowGateOffMode (pin, mode);
}

//static void ShadowPowerRails (UINT slot, UINT pin, FCS_POWER_RAIL posRail, FCS_POWER_RAIL negRail)
//{
//    StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard (slot);
//    if (testHeadBoard)
//        testHeadBoard->ShadowPowerRails (pin, posRail, negRail);
//}
//
static void ShadowConnection (UINT slot, UINT pin, FCS_CONNECTION_MODE connection, FCS_SWITCH_MODE switchMode)
{
    StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowConnection (pin, connection, switchMode);
}

static void ShadowMeasureConnection (UINT slot, UINT pin, FCS_CONNECTION_MODE connected)
{
    StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowMeasureConnection (pin, connected);
}

static void ShadowUnderCurrentAlarms (UINT slot, UINT pin, BOOL alarm)
{
    StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowUnderCurrentAlarms (pin, alarm);
}

static void ShadowOverDriveAlarms (UINT slot, UINT pin, FCS_OVER_DRIVE_ALARM_STATE alarm)
{
    StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowOverDriveAlarms (pin, alarm);
}

static void ShadowGateAlarms (UINT slot, UINT pin, FCS_GATE_ALARM_STATE alarm)
{
    StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowGateAlarms (pin, alarm);
}

static StiFcsCalibration* GetCalibration (UINT slot)
{
    StiFcsCalibration* calibration = NULL;
    StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard (slot);
    if (testHeadBoard)
        calibration = testHeadBoard->GetCalibration ();
    return calibration;
}

static UINT connectDelays [2][4] = 
{   //  10A, 5A, 500mA, 50mA
    {100, 100, 100, 100},   // High Z
    {100, 100, 100, 100}    // Low Z
};

static UINT GetHotSwitchDelay (UINT slot, UINT pin)
{
    UINT delay = 1500;
    StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard(slot);
    if (testHeadBoard)
    {
        const StiFcsShadow& shadow = testHeadBoard->GetShadow();
	    FCS_RANGES range = shadow.GetRange (pin);
        FCS_GATEOFF_MODE gateOffMode = shadow.GetGateOffMode(pin);
        delay = connectDelays[gateOffMode][range - FCS_RANGE_20A];
    }
    return delay;
}

struct RangeXlate
{
    double maxValue;
    FCS_RANGES rangeEnum;
    UINT   registerMask;
};

#define RANGELIST_SIZE 8
static RangeXlate rangeList [RANGELIST_SIZE] = 
{
    0.05,     FCS_RANGE_50MA,          0x0000,
    0.5,      FCS_RANGE_500MA,         0x0200,
    5.0,      FCS_RANGE_5A,            0x0500,
    20.0,     FCS_RANGE_20A,           0x0600,
    0.625,    FCS_RANGE_P625V,         0x0000,
    1.25,     FCS_RANGE_1P25V,         0x0000,
    2.5,      FCS_RANGE_2P5V,          0x0000,
    5.0,      FCS_RANGE_5V,            0x0000,
};

struct MeasureRangeXlate
{
    double maxValue;
    FCS_RANGES rangeEnum;
    STEPREG   vmRange;
};

#define VMEAS_RANGELIST_SIZE  4
static MeasureRangeXlate measureVRangeList [VMEAS_RANGELIST_SIZE] = 
{
    0.625,  FCS_RANGE_P625V,    0x0003,
    1.25,   FCS_RANGE_1P25V,    0x0002,
    2.5,    FCS_RANGE_2P5V,     0x0001,
    5.0,    FCS_RANGE_5V,       0x0000,
};

double FcsGetRangeValue (FCS_RANGES range)
{
	int i;

    for (i = 0 ; i < RANGELIST_SIZE ; i++)
        if (range == rangeList[i].rangeEnum)
            return rangeList[i].maxValue;
    return 0.0;
}

double FcsGetMVRangeValue (FCS_RANGES range)
{
	int i;

    for (i = 0 ; i < VMEAS_RANGELIST_SIZE ; i++)
        if (range == measureVRangeList[i].rangeEnum)
            return measureVRangeList[i].maxValue;
    return 0.0;
}

static int FindRangeEnumIndex (FCS_RANGES range)
{
	int i;

    for (i = 0 ; i < RANGELIST_SIZE ; i++)
        if (range == rangeList[i].rangeEnum)
            return i;

    return -1;
}

FCS_RANGES FcsFindIRangeEnum (double range)
{   // Current ranges only, FCS_RANGE_AUTO indicated not found.
	int i;
    FCS_RANGES rangeEnum = FCS_RANGE_AUTO;
    range = fabs(range);
    if (range <= rangeList[0].maxValue)
        rangeEnum = FCS_RANGE_50MA;
    else
        for (i = 1 ; i < 4 ; i++)
            if (range <= rangeList[i].maxValue && range > rangeList[i - 1].maxValue)
                rangeEnum = rangeList[i].rangeEnum;
    return rangeEnum;
}

FCS_RANGES FcsFindVRangeEnum (double range)
{   // Voltage ranges only, FCS_RANGE_AUTO indicated not found.
	int i;
    FCS_RANGES rangeEnum = FCS_RANGE_AUTO;

    range = fabs(range);
    if (range <= rangeList[4].maxValue)
        rangeEnum = FCS_RANGE_P625V;
    else
        for (i = 5 ; i < RANGELIST_SIZE ; i++)
            if (range <= rangeList[i].maxValue && range > rangeList[i - 1].maxValue)
                rangeEnum = rangeList[i].rangeEnum;
    return rangeEnum;
}

FCS_RANGES FcsFindMVRangeEnum (double range)
{   // Voltage ranges only, FCS_RANGE_AUTO indicated not found.
	int i;
    FCS_RANGES rangeEnum = FCS_RANGE_AUTO;

    range = fabs(range);
    if (range <= measureVRangeList[0].maxValue)
        rangeEnum = FCS_RANGE_P625V;
    else
        for (i = 1 ; i < VMEAS_RANGELIST_SIZE ; i++)
            if (range <= measureVRangeList[i].maxValue && range > measureVRangeList[i - 1].maxValue)
                rangeEnum = measureVRangeList[i].rangeEnum;
    return rangeEnum;
}

FcsHardwareStatus* FcsGetHs (UINT slot)
{
    FcsHardwareStatus* hs = NULL;
    slot = ValidFcsSlot (slot);

    if (slot != INVALIDSLOT)
    {
        StiFcsBoard* board = FcsGetTestHeadBoard (slot);
        if (board)
            hs = board->GetHs();
    }
    return hs;
}

BOOL FcsIsFcs (UINT slot)
{
    StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard (slot);
    if (testHeadBoard)
        return TRUE;
    return FALSE;
}

static BOOL CheckMagnitude (double magnitude, double range)
{
//--------------------------------------------------------------------------------
// Ensure that the value does not exceed the range.
//--------------------------------------------------------------------------------
    BOOL valid = TRUE;
    if (magnitude > range)
    {
        char message[512];
        sprintf (message, LoadIDriverString (IDS_OVIDRIVER_TRACE25), magnitude, range);
        TraceDriver (message);
        valid = FALSE;
    }
    if (magnitude < 0.0)
    {
        char message[512];
        sprintf (message, "Negative values (%lf) are not supported by FCS channels.", magnitude);
        TraceDriver (message);
        valid = FALSE;
    }
    return valid;
}

BOOL FcsIsIRangeValid (UINT slot, FCS_RANGES range)
{   // Force Current range.
    BOOL validRange = FcsIsFcs(slot);
    if (validRange)
        if (range < FCS_RANGE_20A || range >= FCS_RANGE_AUTO)
            validRange = FALSE;
    return validRange;
}

BOOL FcsIsVRangeValid (UINT slot, FCS_RANGES range)
{   // Force Voltage Range.
    BOOL validRange = FcsIsFcs(slot);
    if (validRange)
        validRange = FALSE;
    return validRange;
}

int FindMVRangeIndex (UINT slot, FCS_RANGES range)
{   // Measure Voltage range.
    if (FcsIsFcs(slot))
    {
        for (int j = 0 ; j < VMEAS_RANGELIST_SIZE ; j++)
            if (range == measureVRangeList[j].rangeEnum)
                return j;
        return -1;
    }
    return -1;
}

BOOL FcsIsMVRangeValid (UINT slot, FCS_RANGES range)
{   // Measure Voltage range.
    return FindMVRangeIndex(slot, range) != -1;
}


static void ForceDac(UINT slot, UINT pin, double value, FCS_RANGES range)
{
    StiFcsCalibration* calibration = GetCalibration(slot);
    if (calibration)
        if (FcsGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
        {
            double gain   = calibration->GetForceGain(pin, range);
            double offset = calibration->GetForceOffset(pin, range);
            value -= offset;
            value *= gain;
        }

    double unitsPerBit = (FcsGetRangeValue(range) / (double)0xFFFF);
    int dacIntValue = (int) (value / unitsPerBit);
    if (dacIntValue >  65535)
	{
        dacIntValue =  65535;
		TraceDriver("Dac value over range corrected to maximum.");
	}
    if (dacIntValue < 0)
	{
        dacIntValue = 0;
		TraceDriver("Dac value under range corrected to minimum.");
	}
    STEPREG dacValue = (STEPREG)(dacIntValue);
//    dacValue = - dacValue;
//    dacValue--;
    UINT pinAddress = FCS_FORCE_DAC_BASE + pin;
    WriteRegister (slot, pinAddress, dacValue);
}

//static FCS_POWER_RAIL DeterminePowerRail (double vMax)
//{   // 
//  	FCS_POWER_RAIL powerRail = FCS_RAIL_40V;
//    double posVMax = fabs(vMax);
//    if (posVMax > 40.0)
//        powerRail = FCS_RAIL_100V;
//    return powerRail;
//}
//
STISTATUS FcsSetAnalogCMR (UINT slot, UINT pin, STEPREG value)
{   // Use register value from calibration.
    slot = ValidFcsSlot  (slot);
    STISTATUS status = STISTATUS_ERROR;
    if (slot != INVALIDSLOT)
    {
        StiFcsCalibration* calibration = GetCalibration(slot);
        if (calibration)
        {
	        calibration->SetAnalogCMRDac(pin, value);
            status = STISTATUS_OK;
        }
    }
    return status;
}
  
STISTATUS FcsSetAnalogSpare (UINT slot, STEPREG value)
{   // Use register value from calibration.
    slot = ValidFcsSlot  (slot);
    STISTATUS status = STISTATUS_ERROR;
    if (slot != INVALIDSLOT)
    {
        StiFcsCalibration* calibration = GetCalibration(slot);
        if (calibration)
        {
	        calibration->SetAnalogSpareDac(value);
            status = STISTATUS_OK;
        }
    }
    return status;
}
  
STISTATUS FcsBoardInit (UINT slot)
{
  	STISTATUS status = STISTATUS_OK;
	int i,j;
    slot = ValidFcsSlot (slot);
    if (slot != INVALIDSLOT)
    {
        for (i = 0 ; i < FCS_PINS ; i++)
        {
            FcsGateOff (slot, i + 1, FCS_GATEOFF_LOW_Z, FALSE);

            WriteRegister (slot, RANGE_BASE + i, 0x0000);
            ShadowRange   (slot, i, FCS_RANGE_50MA, FCS_MODE_CURRENT);
            WriteRegister (slot, VM_RANGE_BASE + i, 0x0000);
            ShadowSetMeasure(slot, i, FCS_MODE_VOLTAGE, FCS_RANGE_5V);
//            WriteRegister (slot, POWER_CONFIG_BASE + i, 0x0005);
//            ShadowPowerRails(slot, i, FCS_RAIL_40V, FCS_RAIL_40V);

            ForceDac      (slot, i, 0.0, FCS_RANGE_50MA);
            ShadowForce   (slot, i, 0.0);

            ShadowConnection(slot, i, FCS_DISCONNECTED, FCS_GATE_SWITCH);
            ShadowShutdownEnable (slot, i, FALSE);

            for (j = 0 ; j < FCS_RELAY_OUTPUT ; j++)
                ShadowRelay(slot, i, (FCS_RELAY_SET)j, FCS_RELAY_OPEN);
        }

        WriteRegister (slot, GATE_CONTROL, 0x0008);
        ShadowGateControl(slot, FCS_CPU, FCS_LEVEL, SYNCBUS_LINE_1);
        WriteRegister (slot, GATE_TIME,     0x0000);
        WriteRegister (slot, GATE_TIME + 1, 0x0000);
        ShadowGateTime(slot, 0.0);

        WriteRegister (slot, SYNCBUS_DIRECTION, 0x0000);
        WriteRegister (slot, SYNCBUS_SELECTION, 0x0000);
        WriteRegister (slot, SHUTDOWN_ENABLE,   0x0000);
        WriteRegister (slot, WATCHDOG_RESET,    0x0003);
        WriteRegister (slot, RELAY_FORCE_SENSE, 0xFFFF);
        WriteRegister (slot, RELAY_CAL,         0xFFFF);
        for (j = 0 ; j <= FCS_RELAY_P3_OHM_SHORT ; j++)
            ShadowCalRelay(slot, (FCS_CAL_RELAY_SET)j, FCS_RELAY_OPEN);

// pwr up problem
    	WriteRegister (slot, FCS_SYNCBUS_CONTROL,  0x0011);

    	WriteRegister (slot, FCS_SYNCBUS_CONTROL,   0x0000);
        WriteRegister (slot, MUX_CONTROL_REGISTER1, 0x0000);
        WriteRegister (slot, MUX_CONTROL_REGISTER2, 0x0000);
        WriteRegister (slot, FCS_CONTROL_STATUS,    0x0007); // Relay, alarm, and ExtReset enable.
		WriteRegister (slot, VICOR_CONTROL,         0x003F); // Both Vicors Enabled 9V
	}
    else
        status = STISTATUS_ERROR;
    return status;
}

BOOL FcsSyncShadow (UINT slot)
{
    FcsClearOverDriveAlarms(slot);
    for (int i = 1 ; i <= FCS_PINS ; i++)
    {
        FcsUnderCurrentAlarms (slot, i);
        FcsOverDriveAlarms    (slot, i);
        FcsGateAlarms         (slot, i);
    }
    return TRUE;
}

STISTATUS FcsBoardReset (UINT slot)
{
  	STISTATUS status = STISTATUS_OK;
    slot = ValidFcsSlot (slot);
    if (slot != INVALIDSLOT)
    {
        SetBits  (slot, FCS_CONTROL_STATUS, 0x8000);
        ClearBits(slot, FCS_CONTROL_STATUS, 0x8000);
        StiFcsBoard* board = FcsGetTestHeadBoard (slot);
        if (board)
            board->ResetRegisterShadow();
    }
    else
        status = STISTATUS_ERROR;

    return status;
}


static STISTATUS FcsSetCurrentRange(UINT slot, UINT pin, FCS_RANGES iRange)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidFcsPin  (slot, pin);

    if (pin != INVALIDPIN && FcsIsIRangeValid (slot, iRange))
    {
        int rangeIndex = FindRangeEnumIndex(iRange);
        if (rangeIndex != -1)
        {
            STEPREG rangeReg = rangeList[rangeIndex].registerMask;
            WriteRegister (slot, RANGE_BASE + pin, rangeReg);
            ShadowRange (slot, pin, rangeList[rangeIndex].rangeEnum, FCS_MODE_CURRENT);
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

STISTATUS FcsSetCurrent (UINT slot, UINT pin, double forceCurrent, FCS_RANGES iRange)
{
//--------------------------------------------------------------------------------
// Set range to the best choice, and then set the force Dac.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    pin  = ValidFcsPin  (slot, pin);
    if (iRange == FCS_RANGE_AUTO)  // AutoRange
        iRange = FcsFindIRangeEnum (fabs (forceCurrent));
    double iRangeValue = FcsGetRangeValue (iRange);
    BOOL validMag    = CheckMagnitude (forceCurrent, iRangeValue);

    if (validMag && pin != INVALIDPIN)
    {
        BOOL slowSet = TRUE;
        BOOL record = FALSE;
        BOOL sb2Queue = FALSE;
        if (! IsSeqRecording())
            slowSet = IsStateChanged (slot, pin, FCS_MODE_CURRENT, iRange);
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
            status = FcsSetCurrentRange (slot, pin + 1, iRange);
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

STISTATUS FcsShutdownEnable (UINT slot, UINT pin, BOOL enable)
{
//--------------------------------------------------------------------------------
// Set shutdown enable mode.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    pin  = ValidFcsPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        STEPREG reg = GetShadowedRegister (slot, SHUTDOWN_ENABLE);
        STEPREG enableBit = 1 << pin;
        if (enable)
            reg |=   enableBit;
        else
            reg &= ~ enableBit;
        WriteRegister (slot, SHUTDOWN_ENABLE, reg);
        ShadowShutdownEnable (slot, pin, enable);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE9));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS FcsSetMeasure (UINT   slot, 
                         UINT   pin, 
                         FCS_CHANNEL_MODE measureMode, 
                         FCS_RANGES measureRange)
{
//--------------------------------------------------------------------------------
// Setup the shadow to remember the type for measurement that will be made later.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    pin  = ValidFcsPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        if (measureMode == FCS_MODE_VOLTAGE)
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
    StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard (slot);
    if (testHeadBoard)
        for (i = 0 ; i < samples && testHeadBoard->GetFifoQueueCount() ; i++)
            results[i] = testHeadBoard->GetNextFifoValue();
    return i;
}

static STISTATUS FcsReadMeasuredData (UINT slot, STEPREG* results, int samples)
{
    STEPREG readStatus;
	BOOL testHeadPresent = ! IsHWEmulating ();
    StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard (slot);
    int setupSamples = samples;
    if (testHeadBoard)
        setupSamples = testHeadBoard->GetSetupSampleCount();

    int samplesFromQueue = LoadFromQueue (slot, results, samples);
    if (samples == samplesFromQueue)
        return STISTATUS_OK;

    if (testHeadPresent)
    {	// This will hang when SBI board is present and test head is powered off.
        double timeoutTime = 0.0;
        double timeoutWarningTime = 0.0;
        ReadRegister (slot, FCS_CONTROL_STATUS, &readStatus);
        while (readStatus & 0x0400 && BusNotDead (readStatus) && timeoutTime < VI_READ_TIMEOUT_TIME)
        {
            ReadRegister (slot, FCS_CONTROL_STATUS, &readStatus);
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
        else if (timeoutTime >= VI_READ_TIMEOUT_TIME)
        {
            StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard (slot);
            if (testHeadBoard)
            {
                testHeadBoard->ResetMeasureTags();
                testHeadBoard->ResetFifoQueue  ();
            }
            TraceDriver ("Timeout while waiting for FIFO ready.");
            return STISTATUS_ERROR;
        }	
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
            results[i] = rawData;
        else
        {
            if (testHeadBoard)
                testHeadBoard->SaveFifoValue(rawData);
        }
    }

	if (testHeadPresent)
        if (GetDiagnosticFlags() & DIAGS_IDRIVER)
        {   // Check that FIFO had all values.
            ReadRegister (slot, FCS_CONTROL_STATUS, &readStatus);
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
    if (samples > FCS_FIFO_SIZE)
    {
        MakeSampleError (samples, FCS_FIFO_SIZE);
        samples = FCS_FIFO_SIZE;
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

STISTATUS FcsMeasureIntoFifo(UINT slot)
{    // Enable mode 1 measure from last setup.
    STISTATUS status = STISTATUS_OK;
    slot  = ValidFcsSlot  (slot);
    if (slot != INVALIDSLOT)
    {
        WriteRegister (slot, FCS_CONTROL_STATUS, 0x0403);
        if (IsSeqRecording())
        {
            SeqIncrementMeasureTag (slot);
        }
        else
        {
            StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard (slot);
            if (testHeadBoard)
                testHeadBoard->DuplicateMeasureTag();
        }
    }
    else
        status = STISTATUS_ERROR;
    return status;
}

STISTATUS FcsMeasureSetup(UINT slot, UINT pin, UINT pinDiff, FCS_MEASURE_MODE measureMode, 
                          int samples, double period, SYNCBUS_LINE line, BOOL resetFifo)
{
	STEPREG cmrDac = 0x8000;
    STISTATUS status = STISTATUS_OK;
    pin  = ValidFcsPin  (slot, pin);
    if (pin != INVALIDPIN)
    {
        BOOL startMode1 = TRUE;
        if (samples == 0)
            startMode1 = FALSE;
        samples = ValidSamples (samples);
        period  = ValidPeriod  (samples, period);
        StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard (slot);
        
        if (resetFifo && testHeadBoard)
        {
            testHeadBoard->ResetMeasureTags();
            testHeadBoard->ResetFifoQueue  ();
        }

        FCS_CHANNEL_MODE mode = FCS_MODE_VOLTAGE;
        FCS_RANGES measureRange = FCS_RANGE_5V;
        if (testHeadBoard)
        {
            if (samples + testHeadBoard->GetSetupSampleCount() > FCS_FIFO_SIZE)
            {   // Make sure the total FIFO size has not been exceeded.
                MakeSampleError(samples, FCS_FIFO_SIZE - testHeadBoard->GetSetupSampleCount());
                samples = FCS_FIFO_SIZE - testHeadBoard->GetSetupSampleCount();
            }
            mode         = testHeadBoard->GetShadow().GetMeasureMode(pin);
            measureRange = testHeadBoard->GetShadow().GetMeasureRange(pin);
        }

        STEPREG mux1 = 0x0000;
        STEPREG mux2 = 0x0000;
        STEPREG vmRange = 0x0000;
        if (mode == FCS_MODE_CURRENT)
        {
            return STISTATUS_ERROR;
        }
        else if (mode == FCS_MODE_POS_RAIL)
        {
            mux1 = 0x0E0C;
            mux2 = GetShadowedRegister(slot, MUX_CONTROL_REGISTER2);
            measureRange = FCS_RANGE_5V;
        }
        else if (mode == FCS_MODE_NEG_RAIL)
        {
            mux1 = 0x0B0C;
            mux2 = GetShadowedRegister(slot, MUX_CONTROL_REGISTER2);
            measureRange = FCS_RANGE_5V;
        }
        else if (mode == FCS_MODE_VOLTAGE)
        {
            int rangeIndex = FindMVRangeIndex(slot, measureRange);
            vmRange = measureVRangeList[rangeIndex].vmRange;
            mux1 = 0x0504;
            mux2 = 0x0200;
            if (pin == 1)
                mux2 |= 0x0301;

			StiFcsCalibration* calibration = GetCalibration(slot);
			if (calibration)
    			if (FcsGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
	        		cmrDac = calibration->GetAnalogCMRDac(pin);
        }
        STEPREG shadowedMux1 = GetShadowedRegister(slot, MUX_CONTROL_REGISTER1);
        STEPREG shadowedMux2 = GetShadowedRegister(slot, MUX_CONTROL_REGISTER2);
        if (IsSeqRecording())
        {
			WriteRegister (slot, ANALOG_CMR_DAC, cmrDac);
            WriteRegister (slot, MUX_CONTROL_REGISTER1, mux1);
            WriteRegister (slot, MUX_CONTROL_REGISTER2, mux2);
            WriteRegister (slot, VM_RANGE_BASE + pin, vmRange);
            SeqWait(0.000005);
            SeqMakeMeasureTag (slot, (pin << 20) + (mode << 17) + (measureRange << 12) + samples);
        }
        else
        {
            if (shadowedMux1 != mux1 || shadowedMux2 != mux2)
            {
				WriteRegister (slot, ANALOG_CMR_DAC, cmrDac);
                WriteRegister (slot, MUX_CONTROL_REGISTER1, mux1);
                WriteRegister (slot, MUX_CONTROL_REGISTER2, mux2);
                WaitWithSlotWrite(5, slot);
            }
            WriteRegister (slot, VM_RANGE_BASE + pin, vmRange);
            if (testHeadBoard)
                testHeadBoard->AddMeasureTag(pin, mode, measureRange, samples);
        }

        int aSamples = samples;
        if (aSamples == 0)
            aSamples = 1;

		if (measureMode == FCS_SYNC)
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

		mux1 = 0x0000;
		if (measureMode == FCS_ASYNC_TRIGGER)
			mux1 = 0x0010 + line;
		if (measureMode == FCS_SYNC)
			mux1 = 0x0018 + line;
        shadowedMux1 = GetShadowedRegister(slot, FCS_SYNCBUS_CONTROL);
        if (shadowedMux1 != mux1 || IsSeqRecording())
		{
            WriteRegister (slot, FCS_SYNCBUS_CONTROL, mux1);
            WaitWithSlotWrite(5, slot);
		}
        if (resetFifo)
            WriteRegister (slot, FCS_CONTROL_STATUS, 0x3003); // Reset FIFO.
        if (measureMode == FCS_INTERNAL && startMode1)
        {   // Set up the Mode 1 FIFO.    
            WriteRegister (slot, FCS_CONTROL_STATUS, 0x0403); // Enable mode 1 measure.
        }
        ShadowMeasureSetup(slot, pin, samples, measureMode, line);
    }
    else
        status = STISTATUS_ERROR;
    return status;
}

STISTATUS FcsMeasureVoltage(UINT slot, UINT pin, double* results, FCS_RANGES measureRange, int samples, double period)
{
    FcsSetMeasure(slot, pin, FCS_MODE_VOLTAGE, measureRange);
    STISTATUS status = FcsMeasureSetup(slot, pin, 0, FCS_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
    if (status == STISTATUS_OK)
        status = FcsReadMeasured (slot, results, samples);
    return status;
}

double    FcsMeasureAverageVoltage(UINT slot, UINT pin, FCS_RANGES measureRange, int samples, double period)
{
    double result = 0.0;
    FcsSetMeasure(slot, pin, FCS_MODE_VOLTAGE, measureRange);
    STISTATUS status = FcsMeasureSetup(slot, pin, 0, FCS_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
    if (status == STISTATUS_OK)
        result = FcsReadMeasuredAverage (slot, samples);
    return result;
}

double FcsMeasureRail (UINT slot, UINT pin, FCS_CHANNEL_MODE meterMode, int samples, double period)
{   // Average
    double result = 0.0;
    FcsSetMeasure(slot, pin, meterMode, FCS_RANGE_5V);
    STISTATUS status = FcsMeasureSetup(slot, pin, 0, FCS_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
    if (status == STISTATUS_OK)
        result = FcsReadMeasuredAverage (slot, samples);
    return result;
}

static UINT TagToPin (FCS_MEASURE_TAG tag)
{
//---------------------------------------------------------------------------
// Measure Tag Format:  XXXDXXXP MMMRRRRR
// X = spare, P = pin, D = diff pin, M = measure mode, R = measure range.
//---------------------------------------------------------------------------
    return (tag & 0x0100) >> 8;
}

static UINT TagToPinDiff (FCS_MEASURE_TAG tag)
{
    return (tag & 0x1000) >> 12;
}

static FCS_CHANNEL_MODE TagToMode (FCS_MEASURE_TAG tag)
{
    return (FCS_CHANNEL_MODE) ((tag & 0x00E0) >> 5);
}

static FCS_RANGES TagToRange (FCS_MEASURE_TAG tag)
{
    return (FCS_RANGES) (tag & 0x001F);
}

static double ScaleVoltageFifoValue (UINT slot, UINT pin, FCS_RANGES range, STEPREG fifoValue)
{
    double result = INVALID_FLOAT;
    double gain = 1.0;
    double offset = 0.0;
    StiFcsCalibration* calibration = GetCalibration(slot);
    if (calibration)
        if (FcsGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
        {
	        gain = calibration->GetMeasureGain(pin, range);
		    offset = calibration->GetMeasureOffset(pin, range);
        }

    // Scale the data
    double unitsPerBit = ((FcsGetMVRangeValue(range) * 2.0) / (double)0xFFFF);
    result = (short) fifoValue * unitsPerBit;
    result -= offset;
    result *= gain;
    return result;
}


static double ScaleRailFifoValue (UINT slot, UINT pin, FCS_RANGES range, STEPREG fifoValue)
{
    // Scale the data
    double unitsPerBit = ((-141.0 * 2.0) / (double)0xFFFF);
    double result = (short) fifoValue * unitsPerBit;
    return result;
}

static double ScaleFifoValue (UINT slot, UINT pin, UINT pinDiff, FCS_CHANNEL_MODE mode, FCS_RANGES range, STEPREG fifoValue)
{
    double result = INVALID_FLOAT;
    if (mode == FCS_MODE_VOLTAGE)
        result = ScaleVoltageFifoValue (slot, pin, range, fifoValue);
    else if (mode == FCS_MODE_CURRENT)
    {
        char msg[256];
        sprintf (msg, "Attempted to measure current with FCS channel %d, slot %d.", pin, slot);
        TraceDriver (msg);
        result = 0.0;
    }
    else if (mode == FCS_MODE_POS_RAIL || mode == FCS_MODE_NEG_RAIL)
        result = ScaleRailFifoValue (slot, pin, range, fifoValue);
    return result;
}

STISTATUS FcsReadMeasured(UINT slot, double* results, int samples)
{
    int i;
    STISTATUS status = STISTATUS_ERROR;
    slot  = ValidFcsSlot  (slot);
    if (slot != INVALIDSLOT)
    {
        StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard (slot);
        samples = ValidSamples (samples);
        if (testHeadBoard && samples == 0)
            samples = testHeadBoard->GetSetupSampleCount();
        STEPREG* rawResults = new STEPREG [samples];
        FcsReadMeasuredData (slot, rawResults, samples);
        if (testHeadBoard)
            for (i = 0 ; i < samples ; i++)
            {
                FCS_MEASURE_TAG tag = testHeadBoard->GetNextMeasureTag();
                if (tag != FCS_INVALID_MEASURE_TAG)
                {
                    UINT pin = TagToPin (tag);
                    UINT pinDiff = TagToPinDiff (tag);
                    FCS_CHANNEL_MODE mode = TagToMode (tag);
                    FCS_RANGES range = TagToRange (tag);
                    results[i] = ScaleFifoValue (slot, pin, pinDiff, mode, range, rawResults[i]);
                    status = STISTATUS_OK;
                    ShadowMeasure(slot, pin, results[i], range, mode, samples);
                }
                else
                {
                    TraceDriver ("Fcs Measure Tag Error. (Reading empty FIFO ?)");
                }
            }
        delete []rawResults;
    }
    return status;
}

double FcsReadMeasuredAverage(UINT slot, int samples)
{
    int i;
    double value = INVALID_FLOAT;
    slot  = ValidFcsSlot  (slot);
    if (slot != INVALIDSLOT)
    {
        StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard (slot);
        samples = ValidSamples (samples);
        if (testHeadBoard && samples == 0)
            samples = testHeadBoard->GetSetupSampleCount();
        STEPREG* rawResults = new STEPREG [samples];
        FcsReadMeasuredData (slot, rawResults, samples);
        if (testHeadBoard)
        {
            FCS_MEASURE_TAG tag = testHeadBoard->GetNextMeasureTag();
            if (tag != FCS_INVALID_MEASURE_TAG)
            {
                UINT pin = TagToPin (tag);
                UINT pinDiff = TagToPinDiff (tag);
                FCS_CHANNEL_MODE mode = TagToMode (tag);
                FCS_RANGES range = TagToRange (tag);
                int rawSum = 0;
                for (i = 0 ; i < samples ; i++)
                    rawSum += (short) rawResults[i];
                rawSum /= samples;
                value = ScaleFifoValue (slot, pin, pinDiff, mode, range, rawSum);
                ShadowMeasure(slot, pin, value, range, mode, samples);
                for (i = 1 ; i < samples ; i++)
                {
                    FCS_MEASURE_TAG aTag = testHeadBoard->GetNextMeasureTag();
                    if (tag != aTag)
                        if (aTag == FCS_INVALID_MEASURE_TAG)
                            TraceDriver ("Fcs Average Measure Tag Error. (Reading empty FIFO ?)");
                        else
                            TraceDriver ("Fcs Average Measure Tag Error. (Averaging different measure types ?)");
                }
            }
            else
            {
                TraceDriver ("Fcs First Average Measure Tag Error. (Reading empty FIFO ?)");
            }
        }
        delete []rawResults;
        rawResults = NULL;
    }
    return value;
}

int FcsGetProgramedSamples (UINT slot, UINT pin)
{
    int average = 0;
    pin  = ValidFcsPin  (slot, pin);
    if (pin != INVALIDPIN)
    {
        StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard (slot);
        if (testHeadBoard)
            average = testHeadBoard->GetShadow().GetMeasureSamples(pin);
    }
    return average;
}

#define GATEOFF_RANGE FCS_RANGE_50MA

STISTATUS FcsGateOff (UINT slot, UINT pin, FCS_GATEOFF_MODE mode, BOOL report) 
{
//--------------------------------------------------------------------------------
// Save the existing setup for the channel, and turn channel off.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    pin  = ValidFcsPin  (slot, pin);
    if (pin != INVALIDPIN)
    {
	    StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard (slot);
		if (testHeadBoard)
	    {
		    if (pin != INVALIDPIN && slot != INVALIDSLOT)
			{
                STEPREG reg = 0x0001 << pin;
                WriteRegister(slot, CPU_GATE_OFF, reg);
                if (mode != FCS_GATEOFF_DEFAULT)
                {
                    STEPREG gateReg = 0x0000;
                    if (mode == FCS_GATEOFF_LOW_Z)
                        gateReg |= 0x0008;
                    WriteRegister(slot, GATEOFF_MODE_BASE + pin, gateReg);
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

STISTATUS FcsGateAllChannelsOff (FCS_GATEOFF_MODE mode) 
{
//--------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------
    int slot, pin;
    for (slot = 0 ; slot < OEM_TOTAL_SLOTS ; slot++)
        if (FcsGetTestHeadBoard(slot))
            for (pin = 1 ; pin <= FCS_PINS ; pin++)
                FcsGateOff(slot, pin, mode, FALSE);
    return STISTATUS_OK;
}

STISTATUS FcsGateOn (UINT slot, UINT pin, BOOL report) 
{
//--------------------------------------------------------------------------------
// Restore the saved channel's state from shadow.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    pin  = ValidFcsPin  (slot, pin);
    if (pin != INVALIDPIN)
    {
	    StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard (slot);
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

STISTATUS FcsGateAllChannelsOn () 
{
//--------------------------------------------------------------------------------
// Restore all channels state from hardware.
//--------------------------------------------------------------------------------
    int slot, pin;
    for (slot = 0 ; slot < OEM_TOTAL_SLOTS ; slot++)
        if (FcsGetTestHeadBoard(slot))
            for (pin = 1 ; pin <= FCS_PINS ; pin++)
                FcsGateOn(slot, pin, FALSE);
    return STISTATUS_OK;
}

BOOL FcsIsGatedOff (UINT slot, UINT pin)
{
    return ! FcsIsGatedOn(slot, pin);
}
	
BOOL FcsIsGatedOn (UINT slot, UINT pin)
{
    BOOL gated = TRUE;
    pin  = ValidFcsPin  (slot, pin);
    if (pin != INVALIDPIN)
	{
	    StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard (slot);
	    if (testHeadBoard)
		    gated = ! testHeadBoard->GetGated (pin);
	}
    return gated;
}

static STEPREG relayMask[FCS_RELAY_OUTPUT] = 
{   0x0001,         //	FCS_RELAY_FORCE_NEG
    0x0002,         //	FCS_RELAY_FORCE_POS
    0x0004,         //	FCS_RELAY_MEASURE_SENSE       
    0x0008,         //	FCS_RELAY_DIAG_SENSE  
    0x0100,         //	FCS_RELAY_HCAL_VSENSE 
    0x4000,         //	FCS_RELAY_CLEAN 
    0x0040,         //	FCS_RELAY_POS_GROUND
    0x0100,         //	FCS_RELAY_POS_CALIBRATION
    0x0400,         //	FCS_RELAY_NEG_CALIBRATION
};
	
STISTATUS FcsSetRelays(UINT slot, UINT pin, FCS_RELAY_COMMAND command, FCS_RELAY_SET set)
{
	if (set == FCS_RELAY_OUTPUT)
    {
        FcsSetRelays (slot, pin, command, FCS_RELAY_FORCE_POS);
        return FcsSetRelays (slot, pin, command, FCS_RELAY_FORCE_NEG);
    }
    STISTATUS status = STISTATUS_OK;
    pin  = ValidFcsPin  (slot, pin);

    if (pin != INVALIDPIN && set < FCS_RELAY_OUTPUT)
    {
        UINT pinMask = relayMask[set];
        STEPREG controlRegisterValue = 0;
        if (set <= FCS_RELAY_DIAG_SENSE)
        {
           controlRegisterValue = GetShadowedRegister(slot, RELAY_FORCE_SENSE);
           pinMask <<= pin * 4;
            if (command == FCS_RELAY_OPEN)
                controlRegisterValue |=   pinMask;
            else if (command == FCS_RELAY_CLOSE)
                controlRegisterValue &= ~ pinMask;
           WriteRegister (slot, RELAY_FORCE_SENSE, controlRegisterValue);
        }
        else if (set >= FCS_RELAY_HCAL_VSENSE && set <= FCS_RELAY_CLEAN)
        {
            controlRegisterValue = GetShadowedRegister(slot, RELAY_FORCE_SENSE);
            pinMask <<= pin;
            if (command == FCS_RELAY_OPEN)
                controlRegisterValue |=   pinMask;
            else if (command == FCS_RELAY_CLOSE)
                controlRegisterValue &= ~ pinMask;
            WriteRegister (slot, RELAY_FORCE_SENSE, controlRegisterValue);
        }
        else if (set >= FCS_RELAY_GROUND_POS)
        {
            controlRegisterValue = GetShadowedRegister(slot, RELAY_CAL);
            pinMask <<= pin;
            if (command == FCS_RELAY_OPEN)
                controlRegisterValue |=   pinMask;
            else if (command == FCS_RELAY_CLOSE)
                controlRegisterValue &= ~ pinMask;
            WriteRegister (slot, RELAY_CAL, controlRegisterValue);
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

static STEPREG calRelayMask[FCS_RELAY_P3_OHM_SHORT + 1] = 
{
    0x0001,         //  FCS_RELAY_CALR_FORCEH
    0x0002,         //  FCS_RELAY_CALR_FORCEL
    0x0004,         //  FCS_RELAY_CALR_SENSEH
    0x0008,         //  FCS_RELAY_CALR_SENSEL
    0x0010,         //  FCS_RELAY_CALR_ANLG1
    0x0020,         //  FCS_RELAY_P3_OHM_SHORT
};
	
STISTATUS FcsSetCalRelays(UINT slot, FCS_RELAY_COMMAND command, FCS_CAL_RELAY_SET set)
{
    STISTATUS status = STISTATUS_OK;

    if (ValidFcsSlot(slot) && set <= FCS_RELAY_P3_OHM_SHORT)
    {
        UINT pinMask = calRelayMask[set];
        STEPREG controlRegisterValue = GetShadowedRegister(slot, RELAY_CAL);
        if (command == FCS_RELAY_OPEN)
            controlRegisterValue |=   pinMask;
        else if (command == FCS_RELAY_CLOSE)
            controlRegisterValue &= ~ pinMask;
        WriteRegister (slot, RELAY_CAL, controlRegisterValue);
        ShadowCalRelay(slot, set, command);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        status = STISTATUS_ERROR;
    }
    return status;
}
static BOOL FcsConnectStage1(UINT* slot, UINT* pin, UINT pinCount, FCS_SWITCH_MODE switchMode, BOOL* gateFlags)
{
    UINT i;
    BOOL gateDelay = FALSE;
    // Stage 1 Gate off
    for (i = 0 ; i < pinCount ; i++)
    {
        gateFlags[i] = FcsIsGatedOn(slot[i], pin[i] + 1);
        if (switchMode == FCS_GATE_SWITCH && gateFlags[i])
        {
            FcsGateOff(slot[i], pin[i] + 1, FCS_GATEOFF_DEFAULT, FALSE);
            gateDelay = TRUE;
        }
    }
    return gateDelay;
}

static void FcsConnectStage2(UINT* slot, UINT* pin, UINT pinCount, FCS_CONNECTION_MODE mode)
{
    UINT i;
    // Stage 2 Force relay
    for (i = 0 ; i < pinCount ; i++)
    {
        STEPREG relays = GetShadowedRegister(slot[i], RELAY_FORCE_SENSE);
        relays &= ~ (relayMask[FCS_RELAY_FORCE_NEG] << (pin[i] * 4));
        relays &= ~ (relayMask[FCS_RELAY_FORCE_POS] << (pin[i] * 4));
        ShadowRelay(slot[i], pin[i], FCS_RELAY_FORCE_NEG, FCS_RELAY_CLOSE);
        ShadowRelay(slot[i], pin[i], FCS_RELAY_FORCE_POS, FCS_RELAY_CLOSE);
        WriteRegister (slot[i], RELAY_FORCE_SENSE, relays);
    }
}
static void FcsConnectStage3(UINT* slot, UINT* pin, UINT pinCount, FCS_CONNECTION_MODE mode)
{
//    UINT i;
    // Stage 3 Sense relay
//    for (i = 0 ; i < pinCount ; i++)
//    {
//        STEPREG relays = GetShadowedRegister(slot[i], RELAY_FORCE_SENSE);
//        relays |=   (relayMask[FCS_RELAY_SENSE] << (pin[i] * 4));
//        ShadowRelay(slot[i], pin[i], FCS_RELAY_SENSE, FCS_RELAY_OPEN);
//        relays |=   (relayMask[FCS_RELAY_HF_TO_HS] << (pin[i] * 2));
//        ShadowRelay(slot[i], pin[i], FCS_RELAY_HF_TO_HS, FCS_RELAY_CLOSE);
//        WriteRegister (slot[i], RELAY_FORCE_SENSE, relays);
//    }
}
static void FcsConnectStage4(UINT* slot, UINT* pin, UINT pinCount, FCS_CONNECTION_MODE mode, FCS_SWITCH_MODE switchMode, BOOL* gateFlags)
{
    UINT i;
    // Stage 4 Force Sense switch
    for (i = 0 ; i < pinCount ; i++)
    {
        ShadowConnection (slot[i], pin[i], mode, switchMode);
        if (switchMode == FCS_GATE_SWITCH && gateFlags[i])
            FcsGateOn(slot[i], pin[i] + 1, FALSE);
    }
}

#define MAX_FCS_PARALLEL 32
STISTATUS FcsConnectP(UINT* slot, UINT* pinIn, UINT pinCount, FCS_CONNECTION_MODE mode, FCS_SWITCH_MODE switchMode)
{
    UINT i;
    STISTATUS status = STISTATUS_OK;
    if (mode == FCS_DISCONNECTED)
        return FcsDisconnectP(slot, pinIn, pinCount);
    if (pinCount > MAX_FCS_PARALLEL)
        return STISTATUS_ERROR;
    UINT pin[MAX_FCS_PARALLEL];
    for (i = 0 ; i < pinCount ; i++)
        pin[i]  = ValidFcsPin  (slot[i], pinIn[i]);
    for (i = 0 ; i < pinCount ; i++)
        if (pin[i] == INVALIDPIN)
        {
            TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
            return STISTATUS_ERROR;
        }
    if (pinCount > 0)
    {
        // Stage 1 Gate off
        BOOL gateFlags[MAX_FCS_PARALLEL];
        BOOL gateDelay = FcsConnectStage1(slot, pin, pinCount, switchMode, gateFlags);
        // Stage 2 Force relay
        if (switchMode == FCS_GATE_SWITCH && gateDelay)
            WaituSec (GetHotSwitchDelay (slot[0], pin[0]));
        FcsConnectStage2(slot, pin, pinCount, mode);
        // Stage 3 Sense relay
        WaituSec (10000);
        FcsConnectStage3(slot, pin, pinCount, mode);
        // Stage 4 Force Sense switch
        FcsConnectStage4(slot, pin, pinCount, mode, switchMode, gateFlags);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS FcsConnect(UINT slot, UINT pin, FCS_CONNECTION_MODE mode, FCS_SWITCH_MODE switchMode)
{
    STISTATUS status = STISTATUS_OK;
    if (mode == FCS_DISCONNECTED)
        return FcsDisconnect(slot, pin);

    pin  = ValidFcsPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        // Stage 1 Gate off
        BOOL gatedOn = FcsIsGatedOn(slot, pin + 1);
        if (switchMode == FCS_GATE_SWITCH && gatedOn)
            FcsGateOff(slot, pin + 1, FCS_GATEOFF_DEFAULT, FALSE);
        // Stage 2 Force relay
        if (switchMode == FCS_GATE_SWITCH && gatedOn)
            WaituSec (GetHotSwitchDelay (slot, pin));
        STEPREG relays = GetShadowedRegister(slot, RELAY_FORCE_SENSE);
        relays &= ~ (relayMask[FCS_RELAY_FORCE_NEG] << (pin * 4));
        relays &= ~ (relayMask[FCS_RELAY_FORCE_POS] << (pin * 4));
        ShadowRelay(slot, pin, FCS_RELAY_FORCE_NEG, FCS_RELAY_CLOSE);
        ShadowRelay(slot, pin, FCS_RELAY_FORCE_POS, FCS_RELAY_CLOSE);
        WriteRegister (slot, RELAY_FORCE_SENSE, relays);
        // Stage 3 Sense relay
        WaituSec (10000);
        
        ShadowConnection (slot, pin, mode, switchMode);
        if (switchMode == FCS_GATE_SWITCH && gatedOn)
            FcsGateOn(slot, pin + 1, FALSE);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        status = STISTATUS_ERROR;
    }
    return status;
}

static BOOL FcsDisconnectStage1(UINT* slot, UINT* pin, UINT pinCount, BOOL* gateFlags)
{
    UINT i;
    BOOL wasGatedOn = FALSE;
    FCS_SWITCH_MODE switchMode = FCS_GATE_SWITCH;
    // Stage 1 Gate off
    for (i = 0 ; i < pinCount ; i++)
    {
        gateFlags[i] = FcsIsGatedOn(slot[i], pin[i] + 1);
        StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard (slot[i]);
        if (testHeadBoard)
            switchMode = testHeadBoard->GetShadow().GetSwitchMode (pin[i]);
        if (switchMode == FCS_GATE_SWITCH && gateFlags[i])
        {
            FcsGateOff(slot[i], pin[i] + 1, FCS_GATEOFF_DEFAULT, FALSE);
            wasGatedOn = TRUE;
        }
    }
    return wasGatedOn;
}

static void FcsDisconnectStage2(UINT* slot, UINT* pin, UINT pinCount)
{
    UINT i;
    // Stage 2 relays
    for (i = 0 ; i < pinCount ; i++)
    {
        STEPREG relays = GetShadowedRegister(slot[i], RELAY_FORCE_SENSE);
        relays |=   (relayMask[FCS_RELAY_FORCE_NEG] << (pin[i] * 4));
        relays |=   (relayMask[FCS_RELAY_FORCE_POS] << (pin[i] * 4));
        WriteRegister (slot[i], RELAY_FORCE_SENSE, relays);
        ShadowRelay(slot[i], pin[i], FCS_RELAY_FORCE_NEG, FCS_RELAY_OPEN);
        ShadowRelay(slot[i], pin[i], FCS_RELAY_FORCE_POS, FCS_RELAY_OPEN);
    }
}

static void FcsDisconnectStage3(UINT* slot, UINT* pin, UINT pinCount, BOOL* gateFlags)
{
    UINT i;
    // Stage 3 Gate on
    FCS_SWITCH_MODE switchMode = FCS_GATE_SWITCH;
    for (i = 0 ; i < pinCount ; i++)
    {
        StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard (slot[i]);
        if (testHeadBoard)
            switchMode = testHeadBoard->GetShadow().GetSwitchMode (pin[i]);
        if (switchMode == FCS_GATE_SWITCH && gateFlags[i])
            FcsGateOn(slot[i], pin[i] + 1, FALSE);
        ShadowConnection(slot[i], pin[i], FCS_DISCONNECTED, FCS_GATE_SWITCH);
    }
}

STISTATUS FcsDisconnectP(UINT* slot, UINT* pinIn, UINT pinCount)
{
    UINT i;
    STISTATUS status = STISTATUS_OK;
    if (pinCount > MAX_FCS_PARALLEL)
        return STISTATUS_ERROR;
    UINT pin[MAX_FCS_PARALLEL];
    for (i = 0 ; i < pinCount ; i++)
        pin[i]  = ValidFcsPin  (slot[i], pinIn[i]);
    for (i = 0 ; i < pinCount ; i++)
        if (pin[i] == INVALIDPIN)
        {
            TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
            return STISTATUS_ERROR;
        }

    if (pinCount > 0)
    {
        // Stage 1 Gate off
        BOOL gateFlags[MAX_FCS_PARALLEL];
        BOOL gateDelay = FcsDisconnectStage1(slot, pin, pinCount, gateFlags);
        // Stage 2 relays
        if (gateDelay)
            WaituSec (GetHotSwitchDelay (slot[0], pin[0]));
        FcsDisconnectStage2(slot, pin, pinCount);
        // Stage 3 Gate on
        WaituSec (10000);
        FcsDisconnectStage3(slot, pin, pinCount, gateFlags);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS FcsDisconnect(UINT slot, UINT pin)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidFcsPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        // Stage 1 Gate off
        BOOL gatedOn = FcsIsGatedOn(slot, pin + 1);
        FCS_SWITCH_MODE switchMode = FCS_GATE_SWITCH;
        StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard (slot);
        if (testHeadBoard)
            switchMode = testHeadBoard->GetShadow().GetSwitchMode (pin);
        if (switchMode == FCS_GATE_SWITCH && gatedOn)
            FcsGateOff(slot, pin + 1, FCS_GATEOFF_DEFAULT, FALSE);
        // Stage 2 relays
        if (switchMode == FCS_GATE_SWITCH && gatedOn)
            WaituSec (GetHotSwitchDelay (slot, pin));
        STEPREG relays = GetShadowedRegister(slot, RELAY_FORCE_SENSE);
        relays |=   (relayMask[FCS_RELAY_FORCE_NEG] << (pin * 4));
        relays |=   (relayMask[FCS_RELAY_FORCE_POS] << (pin * 4));
        WriteRegister (slot, RELAY_FORCE_SENSE, relays);
        ShadowRelay(slot, pin, FCS_RELAY_FORCE_NEG, FCS_RELAY_OPEN);
        ShadowRelay(slot, pin, FCS_RELAY_FORCE_POS, FCS_RELAY_OPEN);
        // Stage 3 Gate on
        WaituSec (10000);
        ShadowConnection(slot, pin, FCS_DISCONNECTED, FCS_GATE_SWITCH);
        if (switchMode == FCS_GATE_SWITCH && gatedOn)
            FcsGateOn(slot, pin + 1, FALSE);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS FcsConnectMeasureSense (UINT slot, UINT pin)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidFcsPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        STEPREG relays = GetShadowedRegister(slot, RELAY_FORCE_SENSE);
        relays &= ~ (relayMask[FCS_RELAY_MEASURE_SENSE] << (pin * 4));
        ShadowRelay(slot, pin, FCS_RELAY_MEASURE_SENSE, FCS_RELAY_CLOSE);
        WriteRegister (slot, RELAY_FORCE_SENSE, relays);
        ShadowMeasureConnection (slot, pin, FCS_CONNECTED);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS FcsDisconnectMeasureSense (UINT slot, UINT pin)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidFcsPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        STEPREG relays = GetShadowedRegister(slot, RELAY_FORCE_SENSE);
        relays |=   (relayMask[FCS_RELAY_MEASURE_SENSE] << (pin * 4));
        ShadowRelay(slot, pin, FCS_RELAY_MEASURE_SENSE, FCS_RELAY_OPEN);
        WriteRegister (slot, RELAY_FORCE_SENSE, relays);
        ShadowMeasureConnection (slot, pin, FCS_DISCONNECTED);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        status = STISTATUS_ERROR;
    }
    return status;
}

//struct railXlate
//{
//    FCS_POWER_RAIL posRail;
//    FCS_POWER_RAIL negRail;
//    STEPREG         powerConfigReg;
//};
//
//#define POWER_CHOICES 4
//static railXlate railList [POWER_CHOICES] = 
//{
//    FCS_RAIL_40V,  FCS_RAIL_40V,  0x0005,
//    FCS_RAIL_40V,  FCS_RAIL_100V, 0x0006,
//    FCS_RAIL_100V, FCS_RAIL_40V,  0x0009,
//    FCS_RAIL_100V, FCS_RAIL_100V, 0x000A,
//};
//
//STISTATUS FcsSetPowerRails(UINT slot, UINT pin, FCS_POWER_RAIL posRail, FCS_POWER_RAIL negRail)
//{
//    STISTATUS status = STISTATUS_OK;
//    pin  = ValidFcsPin (slot, pin);
//
//    if (pin != INVALIDPIN)
//    {
//        STEPREG powerReg = 0x0005;
//        for (int i = 0 ; i < POWER_CHOICES ; i++)
//            if (posRail == railList[i].posRail && negRail == railList[i].negRail)
//                powerReg = railList[i].powerConfigReg;
//        WriteRegister (slot, POWER_CONFIG_BASE + pin, powerReg);
//        ShadowPowerRails(slot, pin, posRail, negRail);
//    }
//    else
//    {
//        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE10));
//        status = STISTATUS_ERROR;
//    }
//    return status;
//}
//
STISTATUS FcsPulseSetup(UINT slot, UINT pin, double gateOnTime, 
                        FCS_GATE_SOURCE source, FCS_GATE_TRIG_MODE mode, SYNCBUS_LINE line)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidFcsPin (slot, pin);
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
        if (source == FCS_SYNCBUS)
			gateControl |= (0x0100 << pin);
        if (mode == FCS_LEVEL)
        {
            TraceIDriver("PulseSetup():  Level mode not supported.", TH_SLOT_FCS);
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

STISTATUS FcsResetWatchdog (UINT slot, UINT pin)
{   // This API is questionable.
    STISTATUS status = STISTATUS_OK;
    pin = ValidFcsPin (slot, pin);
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

STISTATUS FcsWaitForPulseReady (UINT slot, UINT pin)
{
    char msg[256];
    STISTATUS status = STISTATUS_OK;
    pin = ValidFcsPin (slot, pin);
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

        FCS_GATE_ALARM_STATE alarm = FcsGateAlarms(slot, pin + 1);
        if (alarm)
        {
            STEPREG reg = 0x0001 << pin;
            WriteRegister (slot, WATCHDOG_RESET, reg);
            if (alarm == FCS_ALARM_GATE || alarm == FCS_ALARM_GATE_BOTH)
            {
                sprintf (msg, "Gate alarm cleared in after Pulse Ready, slot %d, channel %d.", slot, pin + 1);
                TraceDriver(msg);
            }
            if (alarm == FCS_ALARM_DUTY || alarm == FCS_ALARM_GATE_BOTH)
            {
                sprintf (msg, "Duty cycle alarm cleared in after Pulse Ready, slot %d, channel %d.", slot, pin + 1);
                TraceDriver(msg);
            }
        }
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE15));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS FcsClearOverDriveAlarms(UINT slot)
{
    STISTATUS status = STISTATUS_OK;
    slot = ValidFcsSlot (slot);
    if (slot != INVALIDSLOT)
    {
        WriteRegister (slot, FCS_CONTROL_STATUS, 0x0803);
        WriteRegister (slot, FCS_CONTROL_STATUS, 0x0003);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE15));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS FcsClearGateAlarms(UINT slot)
{   // This API is questionable ?
    STISTATUS status = STISTATUS_OK;
    slot = ValidFcsSlot (slot);
    if (slot != INVALIDSLOT)
    {
        FcsResetWatchdog (slot, 1);
        FcsResetWatchdog (slot, 2);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE15));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS FcsClearTesterOverDriveAlarms () 
{
//--------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------
    int slot;
    for (slot = 0 ; slot < OEM_TOTAL_SLOTS ; slot++)
        if (FcsGetTestHeadBoard(slot))
            FcsClearOverDriveAlarms(slot);
    return STISTATUS_OK;
}

STISTATUS FcsClearTesterGateAlarms () 
{
//--------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------
    int slot;
    for (slot = 0 ; slot < OEM_TOTAL_SLOTS ; slot++)
        if (FcsGetTestHeadBoard(slot))
            FcsClearGateAlarms(slot);
    return STISTATUS_OK;
}

BOOL FcsUnderCurrentAlarms(UINT slot, UINT pin)
{
    pin  = ValidFcsPin  (slot, pin);
    BOOL alarm = FALSE;
    if (pin != INVALIDPIN)
    {
        STEPREG alarmRegisterValue = 0;
        ReadRegister (slot, CLAMP_ALARM_REGISTER, &alarmRegisterValue);
        STEPREG alarmMask = 0x0010 << pin;
        alarmMask &= alarmRegisterValue;
        alarmMask >>= (pin + 4);
        alarm = (BOOL)alarmMask;
        ShadowUnderCurrentAlarms(slot, pin, alarm);
    }
    else
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE15));
    return alarm;
}

FCS_OVER_DRIVE_ALARM_STATE FcsOverDriveAlarms(UINT slot, UINT pin)
{
    pin  = ValidFcsPin  (slot, pin);
    FCS_OVER_DRIVE_ALARM_STATE alarm = FCS_ALARM_NONE;
    if (pin != INVALIDPIN)
    {
        STEPREG alarmRegisterValue = 0;
        ReadRegister (slot, CLAMP_ALARM_REGISTER, &alarmRegisterValue);
        STEPREG alarmMask = 0x0003 << (pin * 2);
        alarmMask &= alarmRegisterValue;
        alarmMask >>= (pin * 2);
        alarm = (FCS_OVER_DRIVE_ALARM_STATE)alarmMask;
        ShadowOverDriveAlarms(slot, pin, alarm);
    }
    else
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE15));
    return alarm;
}

BOOL FcsAnyUnderCurrentAlarms(UINT slot)
{
    slot = ValidFcsSlot (slot);
    BOOL alarm = FALSE;
    if (slot != INVALIDSLOT)
    {
        STEPREG alarmRegisterValue = 0;
        ReadRegister (slot, CLAMP_ALARM_REGISTER, &alarmRegisterValue);
        alarmRegisterValue &= 0x0030;
        if (alarmRegisterValue != 0)
            alarm = TRUE;
    }
    else
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE15));
    return alarm;
}

BOOL FcsAnyOverDriveAlarms(UINT slot)
{
    slot = ValidFcsSlot (slot);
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

BOOL FcsAnyTesterUnderCurrentAlarms() 
{
//--------------------------------------------------------------------------------
// Restore all channels state from hardware.
//--------------------------------------------------------------------------------
    int slot;
    BOOL alarm = FALSE;
    for (slot = 0 ; slot < OEM_TOTAL_SLOTS ; slot++)
        if (FcsGetTestHeadBoard(slot))
            alarm |= FcsAnyUnderCurrentAlarms(slot);
    return alarm;
}

BOOL FcsAnyTesterOverDriveAlarms() 
{
//--------------------------------------------------------------------------------
// Restore all channels state from hardware.
//--------------------------------------------------------------------------------
    int slot;
    BOOL alarm = FALSE;
    for (slot = 0 ; slot < OEM_TOTAL_SLOTS ; slot++)
        if (FcsGetTestHeadBoard(slot))
            alarm |= FcsAnyOverDriveAlarms(slot);
    return alarm;
}

FCS_GATE_ALARM_STATE FcsGateAlarms(UINT slot, UINT pin)
{
    pin  = ValidFcsPin  (slot, pin);
    FCS_GATE_ALARM_STATE alarm = FCS_ALARM_OK;
    if (pin != INVALIDPIN)
    {
        STEPREG alarmRegisterValue = 0x0000;
        ReadRegister (slot, GATE_ALARM_REGISTER, &alarmRegisterValue);
        alarmRegisterValue &= (0x0003 << (pin * 2));
        alarm = (FCS_GATE_ALARM_STATE)alarmRegisterValue;
        ShadowGateAlarms(slot, pin, alarm);
    }
    else
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE15));
    return alarm;
}

BOOL FcsAnyGateAlarms(UINT slot)
{
    slot = ValidFcsSlot (slot);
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

BOOL FcsAnyTesterGateAlarms() 
{
//--------------------------------------------------------------------------------
// Restore all channels state from hardware.
//--------------------------------------------------------------------------------
    int slot;
    BOOL alarm = FALSE;
    for (slot = 0 ; slot < OEM_TOTAL_SLOTS ; slot++)
        if (FcsGetTestHeadBoard(slot))
            alarm |= FcsAnyGateAlarms(slot);
    return alarm;
}

//static double t_powerScale [FCS_RAIL_100V + 1] =
//{
//      60.0,
//     120.0,
//};
//
static double GetRailScale(UINT slot, UINT pin, FCS_CHANNEL_MODE meterMode)
{
    double scale = 1.0;
    pin  = ValidFcsPin  (slot, pin);

    if (pin != INVALIDPIN)
        if (meterMode == FCS_MODE_POS_RAIL || meterMode == FCS_MODE_NEG_RAIL)
        {
            StiFcsBoard* testHeadBoard = FcsGetTestHeadBoard(slot);
            if (testHeadBoard)
            {
//                FCS_POWER_RAIL power = testHeadBoard->GetShadow().GetPowerRail(pin, TRUE);
//                if (meterMode == FCS_MODE_NEG_RAIL)
//                    power = testHeadBoard->GetShadow().GetPowerRail(pin, FALSE);
//                scale = t_powerScale[power];
				if (meterMode == FCS_MODE_POS_RAIL)
				{
					scale = 120.0;
				} else { 
					scale = -60.0;
				}
            }
        }
    return scale;
}

double    FcsMeasureRailPercentage (UINT slot, UINT pin, FCS_CHANNEL_MODE meterMode, int samples, double period)
{
    double result = FcsMeasureRail(slot, pin, meterMode, samples, period);
    double scale = GetRailScale(slot, pin, meterMode);
    double percentage = (result / scale) * 100.0;
    return percentage;
}

BOOL FcsIsHighPowerOn(UINT slot) 
{
//--------------------------------------------------------------------------------
// Measure a power rail in order to determine if the high voltage is on.
//--------------------------------------------------------------------------------
    BOOL powerOn = TRUE;
    slot = ValidFcsSlot (slot);
    if (slot != INVALIDSLOT && (! IsHWEmulating()))
    {
        double measured = FcsMeasureRailPercentage(slot, 1, FCS_MODE_POS_RAIL, 1, SAMPLE_PERIOD_MINIMUM);
        if (measured < 40.0 || measured > 120.0)
            powerOn = FALSE;
    }
    return powerOn;
}

BOOL FcsIsAllHighPowerOn() 
{
//--------------------------------------------------------------------------------
// Restore all channels state from hardware.
//--------------------------------------------------------------------------------
    int slot;
    BOOL powerOn = FALSE;
    for (slot = 0 ; slot < OEM_TOTAL_SLOTS ; slot++)
        if (FcsGetTestHeadBoard(slot))
            powerOn |= FcsIsHighPowerOn(slot);
    return powerOn;
}

STISTATUS FcsSetForceGain (UINT slot, UINT pin, FCS_RANGES range, double gain)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidFcsPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        StiFcsCalibration* calibration = GetCalibration(slot);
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

STISTATUS FcsSetForceOffset (UINT slot, UINT pin, FCS_RANGES range, double offset)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidFcsPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        StiFcsCalibration* calibration = GetCalibration(slot);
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

STISTATUS FcsSetMeasureGain (UINT slot, UINT pin, FCS_RANGES range, double gain)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidFcsPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        StiFcsCalibration* calibration = GetCalibration(slot);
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

STISTATUS FcsSetMeasureOffset (UINT slot, UINT pin, FCS_RANGES range, double offset)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidFcsPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        StiFcsCalibration* calibration = GetCalibration(slot);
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

UINT FcsChannelCount (UINT slot)
{
    return FCS_PINS;
}

BOOL FcsIsRangeValid (UINT slot, FCS_RANGES range)
{   // Force range.
    return FcsIsFcs(slot);
}

