/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */


#include "math.h"

#include "../IDriversRes.h"
#include "../Sequencer.h"
#include "OviIDriver.h"
#include "../Sba/Dtt.h"
#include "../Sba/SbaIDriver.h"

#include "TraceMessage.h"

static char* nameOvi = "VI";

// spr121773 & spr121720
static  const STEPREG bit4Mask = 0x01 << 4;
static void ClearBit4SyncBusControl(UINT slot)
{
    //if ( IsSeqRecording() || IsSeqRunning() )
    //    return;

    STEPREG syncBusControl = 0x00;
    ReadRegister( slot, VI_SYNCBUS_CONTROL, &syncBusControl );
    WriteRegister( slot, VI_SYNCBUS_CONTROL, syncBusControl & ~bit4Mask );
}

// spr121773 & spr121720 debug check
/*
static bool CheckBit4ClearedSyncBusControl(UINT slot)
{
    if ( IsSeqRecording() || IsSeqRunning() )
        return true;
        
    STEPREG syncBusControl = 0x00;
    ReadRegister( slot, VI_SYNCBUS_CONTROL, &syncBusControl ); 
    if ( syncBusControl & bit4Mask ) 
        return false;
    
    return true;
}
*/

static void TraceDriver (const char * messageText)
{
#ifdef WIN32
    TraceIDriver(messageText, TH_SLOT_OVI);
#else
    StiTraceForEnvision ( messageText, STITRACE_DRIVER_OVI, STITRACE_STATUS_ERROR );
#endif
}

BOOL ViIsGatedOff (UINT slot, UINT pin)
{
    return ! ViIsGatedOn(slot, pin);
}

StiViBoard* ViGetTestHeadBoard (UINT slot)
{
    StiViBoard* testHeadBoard = NULL;
        testHeadBoard = (StiViBoard*) GetTestHeadBoard (slot, TH_SLOT_OVI);
    if (testHeadBoard == NULL)
        testHeadBoard = (StiViBoard*) GetTestHeadBoard (slot, TH_SLOT_VI16);
    if (testHeadBoard == NULL)
        testHeadBoard = (StiViBoard*) GetTestHeadBoard (slot, TH_SLOT_VI16B);
    return testHeadBoard;
}
    
BOOL ViIsGatedOn (UINT slot, UINT pin)
{
    BOOL gated = TRUE;
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    if (testHeadBoard)
        gated = ! testHeadBoard->GetGated (pin);
    return gated;
}

static BOOL IsAnyChannelGatedOn (UINT slot)
{
    UINT i;
    BOOL gated = FALSE;
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    if (testHeadBoard)
    {
        for (i = 0 ; i < testHeadBoard->GetNumberOfChannels() ; i++)
            gated |= (! testHeadBoard->GetGated (i));
    }
    return gated;
}

static BOOL ViIsVi16BExtended (UINT slot)
{
    BOOL extended = FALSE;
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    if (testHeadBoard)
        extended = testHeadBoard->GetVi16BExtended ();
    return extended;
}

static void ShadowRelay (UINT slot, UINT pin, VI_RELAY_SET set, VI_RELAY_COMMAND command)
{
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowRelay (pin, set, command);
}

static void ShadowConnection (UINT slot, UINT pin, VI_CONNECTION_MODE connection, VI_SWITCH_MODE switchMode)
{
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowConnection (pin, connection, switchMode);
}

static int GetPinNumber (UINT slot, UINT pin)
{
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    if (testHeadBoard)
        return testHeadBoard->GetShadow().GetPinNumber(pin);
    return 0;
}

static char* connectMode[VI_DISCONNECTED + 1] = 
{
    "Local",
    "Remote",
    "VM",
    "Remote Hiz",
    "Disconnected"
};

static void AnalogBusConnection (UINT slot, UINT pin, VI_CONNECTION_MODE mode, ABUS_LINE line)
{
    int pinNumber = GetPinNumber (slot, pin);
    AnalogBusConnectionState connection;
    connection.channel = pin + 1;
    connection.slot    = slot;
    connection.channelType = TH_SLOT_OVI;
    
    if (pinNumber > 0)
    {
        snprintf (connection.pinName, PIN_NAME_LENGTH, "OVI%d, %s", pinNumber, connectMode[mode]);
        if (ViIsVi16 (slot))
        {
            connection.channelType = TH_SLOT_VI16;
            snprintf (connection.pinName, PIN_NAME_LENGTH, "VI16_%d, %s", pinNumber, connectMode[mode]);
        }
        if (ViIsVi16B (slot))
        {
            connection.channelType = TH_SLOT_VI16B;
            snprintf (connection.pinName, PIN_NAME_LENGTH, "VI16B%d, %s", pinNumber, connectMode[mode]);
        }
    }
    else
    {
        connection.pinName[0] = '\0';
    }

    if (mode == VI_DISCONNECTED)
        SbaRemoveAnalogBusConnection (slot, line, connection);
    else
        SbaAddAnalogBusConnection    (slot, line, connection);
}

static void ShadowAnalogConnection (UINT slot, UINT pin, VI_CONNECTION_MODE connection)
{
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowAnalogConnection (pin, connection);
    ABUS_LINE forceLine = ABUS_LINE_1;
    ABUS_LINE senseLine = ABUS_LINE_2;
    if (pin == 1)
    {
        forceLine = ABUS_LINE_3;
        senseLine = ABUS_LINE_4;
    }
    if (connection == VI_DISCONNECTED || connection == VI_REMOTE ||  connection == VI_REMOTE_HIZ)
    {
        AnalogBusConnection (slot, pin, connection, forceLine);
        AnalogBusConnection (slot, pin, connection, senseLine);
    }
    if (connection == VI_LOCAL)
    {
        AnalogBusConnection (slot, pin, connection, forceLine);
        AnalogBusConnection (slot, pin, VI_DISCONNECTED, senseLine);
    }
    if (connection == VI_VM)
    {
        AnalogBusConnection (slot, pin, VI_DISCONNECTED, forceLine);
        AnalogBusConnection (slot, pin, connection, senseLine);
    }
}

static void ShadowModulation (UINT slot, UINT pin, OVI_MODULATION modulation)
{
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowModulation (pin, modulation);
}

static void ShadowRange (UINT slot, UINT pin, VI_RANGES range, VI_RANGES clampRange, VI_CHANNEL_MODE mode)
{
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowRange (pin, range, clampRange, mode);
}

static void ShadowGating (UINT slot, UINT pin, BOOL isGating)
{
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowGating (pin, isGating);
}

static void ShadowChannel (UINT slot, UINT pin, double force, double clampHi, double clampLo, VI_CONTROL_MODE bandWidth)
{
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowChannel (pin, force, clampHi, clampLo, bandWidth);
}

static void ShadowSetMeasure (UINT slot, UINT pin, VI_CHANNEL_MODE measureMode, VI_RANGES measureRange)
{
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowSetMeasure (pin, measureMode, measureRange);
}

static void ShadowVi16BExtended (UINT slot, BOOL extended)
{
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowVi16BExtended (extended);
}

static void ShadowBoardTemperature (UINT slot, double temperature)
{
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowBoardTemperature (temperature);
}

static int ShadowFIFOCount (UINT slot, int countRegister)
{   // also converts register count value to unread samples.
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    int unreadSamples = countRegister;
    if (testHeadBoard)
    {
        testHeadBoard->ShadowFIFOCount (countRegister);
        unreadSamples = testHeadBoard->GetShadow().GetFIFOCount(0);
    }
    return unreadSamples;
}

static void FixExtendedMeasureRangesInNormalMode (UINT slot, BOOL extended)
{
    if (! extended)
    {
        int i;
        StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
        if (testHeadBoard)
            for (i = 0 ; i < VI16_PINS ; i++)
                if (testHeadBoard->GetShadow().GetMeasureRange(i) == VI_RANGE_44V)
                    ShadowSetMeasure(slot, i, testHeadBoard->GetShadow().GetMeasureMode(i), VI_RANGE_16V);
    }
}

static BOOL IsStateChanged (UINT slot, UINT pin, VI_CHANNEL_MODE mode, double clampHi, double clampLo, VI_RANGES fRange, VI_RANGES clampRange, VI_CONTROL_MODE bandWidth)
{
    BOOL changed = TRUE;
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    if (testHeadBoard)
        changed = testHeadBoard->IsStateChanged (pin, mode, clampHi, clampLo, fRange, clampRange, bandWidth);
    return changed;
}

static VI_CONNECTION_MODE GetShadowedConnection (UINT slot, UINT pin)
{
    VI_CONNECTION_MODE connection = VI_DISCONNECTED;
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    if (testHeadBoard)
        connection = testHeadBoard->GetConnection(pin);
    return connection;
}

static VI_CONTROL_MODE GetShadowedBandWidth (UINT slot, UINT pin)
{
    VI_CONTROL_MODE bandWidth = VI_LOBAND;
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    if (testHeadBoard)
        bandWidth = testHeadBoard->GetBandWidth(pin);
    return bandWidth;
}

static void ShadowAdjustCurrentClamps (UINT slot, UINT pin, int adjustCurrentClamps)
{
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowAdjustCurrentClamps (pin, adjustCurrentClamps);
}

static char* measureMode[VI_SYNC + 1] = 
{
    "None",
    "Trigger",
    "Sampled"
};

static void SyncBusConnection (UINT slot, UINT pin, VI_MEASURE_MODE mode, SYNCBUS_LINE line)
{
    int pinNumber = GetPinNumber (slot, pin);
    SyncBusConnectionState connection;
    connection.channel = pin + 1;
    connection.slot    = slot;
    connection.channelType = TH_SLOT_OVI;

    if (pinNumber > 0)
    {
        snprintf (connection.pinName, PIN_NAME_LENGTH, "OVI%d, %s", pinNumber, measureMode[mode]);
        if (ViIsVi16 (slot))
        {
            connection.channelType = TH_SLOT_VI16;
            snprintf (connection.pinName, PIN_NAME_LENGTH, "VI16_%d, %s", pinNumber, measureMode[mode]);
        }
        if (ViIsVi16B (slot))
        {
            connection.channelType = TH_SLOT_VI16B;
            snprintf (connection.pinName, PIN_NAME_LENGTH, "VI16B%d, %s", pinNumber, measureMode[mode]);
        }
    }
    else
    {
        connection.pinName[0] = '\0';
    }

    connection.master = FALSE;
    connection.slave  = TRUE;
    connection.usageMode = mode;

    if (mode == VI_INTERNAL)
        SbaRemoveSyncBusConnection (slot, line, connection);
    else
        SbaAddSyncBusConnection    (slot, line, connection);
}

static void ShadowMeasureSetup (UINT slot, UINT pin, int samples, double period, VI_MEASURE_MODE mode, SYNCBUS_LINE line)
{
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowMeasureSetup (pin, samples, period, mode, line);
    SyncBusConnection (slot, pin, mode, line);
}

static void ShadowMeasure (UINT slot, UINT pin, double measureValue, VI_RANGES range, VI_CHANNEL_MODE mode, int average)
{
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    if (testHeadBoard)
    {
        ShadowMeasureSetup(slot, pin, average, INVALID_FLOAT, VI_INTERNAL, SYNCBUS_LINE_1); // Turn off.
        testHeadBoard->ShadowMeasure (pin, measureValue, range, mode, average);
    }
}

static void ShadowClampAlarms (UINT slot, UINT pin, VI_ALARM_STATE alarm)
{
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowClampAlarms (pin, alarm);
}

static void ShadowTemperatureAlarms (UINT slot, UINT pin, BOOL alarm)
{
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->ShadowTemperatureAlarms (pin, alarm);
}

static void ShadowABRelays (UINT slot, STEPREG relays)
{
    StiViBoard* board = ViGetTestHeadBoard(slot);
    if (board)
        board->ShadowABRelays(relays);
}

static void ShadowGSRelays (UINT slot, STEPREG relays)
{
    StiViBoard* board = ViGetTestHeadBoard(slot);
    if (board)
        board->ShadowGSRelays(relays);
}

static void ShadowIncrementReadCount (UINT slot)
{
    StiViBoard* board = ViGetTestHeadBoard(slot);
    if (board)
        board->ShadowIncrementReadCount();
}

static StiViCalibration* GetCalibration (UINT slot)
{
    StiViCalibration* calibration = NULL;
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    if (testHeadBoard)
    {
        calibration = testHeadBoard->GetCalibration ();
        if (ViIsVi16B(slot) && ViIsVi16BExtended(slot))
            calibration = testHeadBoard->GetCalibrationBExtended ();
    }
    return calibration;
}

static StiViCalibration* GetExtendedCalibration (UINT slot)
{
    StiViCalibration* calibration = NULL;
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    if (testHeadBoard)
        if (ViIsVi16B(slot))
            calibration = testHeadBoard->GetCalibrationBExtended ();
    return calibration;
}

static int ValidViSlot (UINT slot)
{
    if (! ViGetTestHeadBoard (slot))
    {
        char message[512];
        sprintf (message, LoadIDriverString (IDS_DRIVER_TRACE21), slot, nameOvi);
        TraceDriver (message);
        slot = INVALIDSLOT;
    }

    return slot;
}

static int ValidOviPin (int pin)
{
    if (pin <= 0 || pin > OVI_PINS)
    {
        char message[512];
        sprintf (message, LoadIDriverString (IDS_OVIDRIVER_TRACE5), pin);
        TraceDriver (message);
        return INVALIDPIN;
    }
    return pin - 1;
}


static int ValidViPin (int slot, int pin)
{
    int pins = OVI_PINS;
    if (ValidViSlot(slot) != INVALIDSLOT)
    {
        StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
        if (testHeadBoard)
            pins = testHeadBoard->GetNumberOfChannels();
    }
    else
        return INVALIDPIN;
    
    if (pin <= 0 || pin > pins)
    {
        char message[512];
        sprintf (message, LoadIDriverString (IDS_OVIDRIVER_TRACE5), pin);
        TraceDriver (message);
        return INVALIDPIN;
    }
    return pin - 1;
}

struct RangeXlate
{
    double maxValue;
    VI_RANGES rangeEnum;
    UINT   registerMask;
};

struct MVRangeXlate
{
    double maxValue;
    VI_RANGES rangeEnum;
};

#define MV_RANGELIST_SIZE 6
static MVRangeXlate measureVRangeList [MV_RANGELIST_SIZE] = 
{
    0.0,      VI_RANGE_0V,
    2.0,      VI_RANGE_2V,
    4.0,      VI_RANGE_4V,
    8.0,      VI_RANGE_8V,
    16.0,     VI_RANGE_16V,
    44.0,     VI_RANGE_44V,
};

#define MEASURE_RANGELIST_SIZE 13
/*static MVRangeXlate measureRangeList [MEASURE_RANGELIST_SIZE] = 
{
    0.0,      VI_RANGE_0V,    
    0.000005, VI_RANGE_5UA,   
    0.00005,  VI_RANGE_50UA,  
    0.0005,   VI_RANGE_500UA, 
    0.005,    VI_RANGE_5MA,   
    0.05,     VI_RANGE_50MA,  
    0.1,      VI_RANGE_100MA, 
    1.0,      VI_RANGE_1A,    
    2.0,      VI_RANGE_2V,    
    4.0,      VI_RANGE_4V,    
    8.0,      VI_RANGE_8V,    
    16.0,     VI_RANGE_16V,
    44.0,     VI_RANGE_44V,
};*/


#define RANGELIST_SIZE 12
static RangeXlate rangeList [RANGELIST_SIZE] = 
{   // Force ranges
    0.0,      VI_RANGE_0V,    0x0000,
    0.000005, VI_RANGE_5UA,   0x03E0,
    0.00005,  VI_RANGE_50UA,  0x02E0,
    0.0005,   VI_RANGE_500UA, 0x01E0,
    0.005,    VI_RANGE_5MA,   0x00E0,
    0.05,     VI_RANGE_50MA,  0x0320,
    0.1,      VI_RANGE_100MA, 0x0320,
    1.0,      VI_RANGE_1A,    0x0350,
    4.0,      VI_RANGE_4V,    0x0008,
    8.0,      VI_RANGE_8V,    0x8000,
    16.0,     VI_RANGE_16V,   0x0004,
    44.0,     VI_RANGE_44V,   0x4000,
};

double ViGetRangeValue (VI_RANGES range)
{
    int i;

    for (i = 0 ; i < RANGELIST_SIZE ; i++)
        if (range == rangeList[i].rangeEnum)
            return rangeList[i].maxValue;
    return 0.0;
}

static int FindRangeEnumIndex (VI_RANGES range)
{
    int i;

    for (i = 0 ; i < RANGELIST_SIZE ; i++)
        if (range == rangeList[i].rangeEnum)
            return i;

    return -1;
}

VI_RANGES ViFindIRangeEnum (UINT slot, double range)
{   // Current ranges only
    int i;
    VI_RANGES rangeEnum = VI_RANGE_5UA;
    range = fabs(range);
    range -= (range * 0.000001);    // For when constants are not exact.
    for (i = 1 ; i <= 7 ; i++)
        if (range <= rangeList[i].maxValue && range > rangeList[i - 1].maxValue)
            rangeEnum = rangeList[i].rangeEnum;
    if (rangeEnum == VI_RANGE_100MA)
        if (ViIsOvi(slot))
            rangeEnum = VI_RANGE_1A;
    if (rangeEnum == VI_RANGE_50MA)
        if (ViIsVi16(slot))
            rangeEnum = VI_RANGE_100MA;
    return rangeEnum;
}

VI_RANGES ViFindVRangeEnum (UINT slot, double range)
{   // Voltage ranges only
    int i;
    VI_RANGES rangeEnum = VI_RANGE_4V;

    range = fabs(range);
    range -= (range * 0.000001);    // For when constants are not exact.
    for (i = 8 ; i < RANGELIST_SIZE ; i++)
        if (range <= rangeList[i].maxValue && range > rangeList[i - 1].maxValue)
            rangeEnum = rangeList[i].rangeEnum;
    if (rangeEnum == VI_RANGE_4V)
        if (ViIsOvi(slot))
            rangeEnum = VI_RANGE_16V;
    if (rangeEnum == VI_RANGE_8V)
        if (! ViIsVi16B(slot))
            rangeEnum = VI_RANGE_16V;
    return rangeEnum;
}

VI_RANGES ViFindMVRangeEnum (UINT slot, double range)
{   // Voltage ranges only, VI_RANGE_AUTO indicates not found.
    int i;
    VI_RANGES rangeEnum = VI_RANGE_AUTO;

    range = fabs(range);
    for (i = 1 ; i < MV_RANGELIST_SIZE ; i++)
        if (range <= measureVRangeList[i].maxValue && range > measureVRangeList[i - 1].maxValue)
            rangeEnum = measureVRangeList[i].rangeEnum;
    if (ViIsOvi(slot))
        rangeEnum = VI_RANGE_16V;
    else if (range == 0.0)
        rangeEnum = VI_RANGE_2V;
    return rangeEnum;
}

static VI_RANGES BitsToRangeEnum (STEPREG rangeBits)
{   // Based on board.
    int i;
    rangeBits &= 0x03F0;
    for (i = 0 ; i < RANGELIST_SIZE ; i++)
        if (rangeBits == rangeList[i].registerMask)
            return rangeList[i].rangeEnum;

    return VI_RANGE_AUTO;
}

double ViGetMVRangeValue (VI_RANGES range)
{
    int i;

    for (i = 0 ; i < MV_RANGELIST_SIZE ; i++)
        if (range == measureVRangeList[i].rangeEnum)
            return measureVRangeList[i].maxValue;
    return 0.0;
}

static VI_RANGES GetVoltageMeasureRange (UINT slot, UINT pin)
{
//--------------------------------------------------------------------------------
// Get range from the shared memory hardware status data shadow.
// If the hardware status shadow is not set up, then use the register shadow.
//--------------------------------------------------------------------------------
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    VI_RANGES range = VI_RANGE_AUTO;
    if (testHeadBoard)
    {
        range = testHeadBoard->GetShadow().GetMeasureRange (pin);
    }
    else
    {
        STEPREG controlRegister = GetShadowedRegister(slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC);
        range = VI_RANGE_16V;
        if (controlRegister & 0x0000)
            range = VI_RANGE_4V;
    }
    return range;
}

static VI_RANGES GetCurrentMeasureRange (UINT slot, UINT pin)
{
//--------------------------------------------------------------------------------
// Get range from the shared memory hardware status data shadow.
// If the hardware status shadow is not set up, then use the register shadow.
//--------------------------------------------------------------------------------
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    VI_RANGES range = VI_RANGE_AUTO;
    if (testHeadBoard)
    {
        const StiViShadow& shadow = testHeadBoard->GetShadow();
        if (shadow.GetMode(pin) == VI_MODE_CURRENT)
            range = testHeadBoard->GetShadow().GetRange (pin);
        else
            range = testHeadBoard->GetShadow().GetClampRange (pin);
    }
    else
    {
        STEPREG controlRegister = GetShadowedRegister(slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC);
        range = BitsToRangeEnum (controlRegister);
    }
    return range;
}

UINT ViChannelCount (UINT slot)
{
    UINT pinCount = 8;
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    if (testHeadBoard)
        pinCount = testHeadBoard->GetNumberOfChannels();
    return pinCount;
}

static void SequencerConditionalWriteRegisiter(UINT slot, UINT pin, UINT pinAddress, STEPREG registerValue)
{
    BOOL writeRegister = ! (IsSeqRecording() && 
                            ViGetTestHeadBoard(slot)->GetFirstSequenceSetFlag(pin) && 
                            registerValue == GetShadowedRegister(slot, pinAddress));
    if (writeRegister)
        WriteRegister (slot, pinAddress, registerValue);
}

static void ForceClampPos(UINT slot, UINT pin, double value, VI_RANGES range)
{
    double unitsPerBit = ((ViGetRangeValue(range) * 2.0) / (double)0x0FFF);
    STEPREG clampValue = (STEPREG) (value / unitsPerBit);
    clampValue = clampValue + 2048;
    UINT pinAddress = CLAMPA_DAC_BASE + pin * CLAMP_DAC_INC;
    if (ViIsVi16(slot))
    {
        unitsPerBit = (ViGetRangeValue(range) / (double)0x0FFF);
        if (value < 0.0)
            value = - value;
        clampValue = (STEPREG) (value / unitsPerBit);
        pinAddress = CLAMP_DAC_BASE + (pin / 4);
        clampValue |= ((((pin << 1) + 1) % 8) << 12);
    }
    SequencerConditionalWriteRegisiter(slot, pin, pinAddress, clampValue); 
//    WriteRegister (slot, pinAddress, clampValue);
}
  
static void ForceClampNeg(UINT slot, UINT pin, double value, VI_RANGES range)
{
    double unitsPerBit = ((ViGetRangeValue(range) * 2.0) / (double)0x0FFF);
    STEPREG clampValue = (STEPREG) (value / unitsPerBit);
    clampValue = clampValue + 2048;
    UINT pinAddress = CLAMPB_DAC_BASE + pin * CLAMP_DAC_INC;
    if (ViIsVi16(slot))
    {
        unitsPerBit = (ViGetRangeValue(range) / (double)0x0FFF);
        if (value < 0.0)
            value = - value;
        clampValue = (STEPREG) (value / unitsPerBit);
        pinAddress = CLAMP_DAC_BASE + (pin / 4);
        clampValue |= (((pin << 1) % 8) << 12);
    }
    SequencerConditionalWriteRegisiter(slot, pin, pinAddress, clampValue); 
//    WriteRegister (slot, pinAddress, clampValue);
}

static void ForceDac(UINT slot, UINT pin, double value, VI_RANGES range)
{
    StiViCalibration* calibration = GetCalibration(slot);
    if ( calibration  &&  GetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED ) {
        if ( range < calibration->m_iNumUranges )
            calibration->AdjustUForceValue( pin, range, value );
        else {
            double gain   = calibration->GetForceGain(pin, range);
            double offset = calibration->GetForceOffset(pin, range);
            value -= offset;
            value *= gain;
        }
    }

    double unitsPerBit = ((ViGetRangeValue(range) * 2.0) / (double)0xFFFF);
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
    UINT pinAddress = CHANNEL_REGISTER_BASE + ViChannelCount(slot) + pin * FORCE_DAC_INC;
    WriteRegister (slot, pinAddress, dacValue);
}

BOOL ViCheckClamps (double clampHi, double clampLo, double clampRange, double clampMax)
{
    BOOL valid = TRUE;
    double clampDiff = clampHi - clampLo;
    double minimumClampDiff = clampRange * 0.04;
    if (clampDiff < minimumClampDiff)
    {
        char message[512];
        sprintf (message, LoadIDriverString (IDS_OVIDRIVER_TRACE20), clampLo, clampHi, clampRange);
        TraceDriver (message);
        valid = FALSE;
    }
    clampHi = fabs(clampHi);
    clampHi -= (clampHi * 0.000001);    // For when constants are not exact.
    clampLo = fabs(clampLo);
    clampLo -= (clampLo * 0.000001);    // For when constants are not exact.
    if ((clampHi > clampMax) || (clampLo > clampMax))
    {
        char message[512];
        sprintf (message, LoadIDriverString (IDS_OVIDRIVER_TRACE24), clampLo, clampHi, clampMax);
        TraceDriver (message);
        valid = FALSE;
    }
    return valid;
}

BOOL ViCheckMagnitude (double magnitude, double range)
{
    BOOL valid = TRUE;
    magnitude = fabs(magnitude);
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

BOOL ViCheckVi16BVoltageMagnitude (UINT slot, UINT channel, double magnitude)
{
    BOOL valid = TRUE;
    if (ViIsVi16B(slot))
        if (magnitude < -4.0000001)
        {
            char message[512];
            sprintf (message, "Voltage (%lf) cannot be less than -4.0 V on a Vi16B board (slot %d, channel %d).", magnitude, slot, channel + 1);
            TraceDriver (message);
            valid = FALSE;
        }
    return valid;
}

BOOL ViCheckVi16BCurrentMagnitude (UINT slot, UINT channel, double magnitude)
{
    BOOL valid = TRUE;
    if (ViIsVi16B(slot))
    {
        magnitude = fabs(magnitude);
        magnitude -= (magnitude * 0.000001);    // For when constants are not exact.

        if (ViIsVi16BExtended(slot))
            if (magnitude > 0.0500000001)
            {
                char message[512];
                sprintf (message, "Current (%lf) cannot be greater than 50 mA on a Vi16B board in extended mode (slot %d, channel %d).", magnitude, slot, channel + 1);
                TraceDriver (message);
                valid = FALSE;
            }
    }
    return valid;
}

BOOL ViCheckVi16BClamps (UINT slot, UINT channel, double clampHi, double clampLo)
{
    BOOL valid = TRUE;
    if (ViIsVi16B(slot))
    {
        if (clampLo < -4.0)
        {
            char message[512];
            sprintf (message, "Clamp voltage (%lf) cannot be less than -4.0 V on a Vi16B board (slot %d, channel %d).", clampLo, slot, channel + 1);
            TraceDriver (message);
            valid = FALSE;
        }
    }
    return valid;
}

static double AdjustSetVoltageCurrentClamp (double clamp, double clampRange, int pole)
{
//--------------------------------------------------------------------------------
// Ensure that the current clamps on a force voltage are 4% above or below zero.
//--------------------------------------------------------------------------------
    double clampDiff = clamp * pole;
    double minimumClampDiff = clampRange * 0.04;
    if (clampDiff < minimumClampDiff)
        clamp = minimumClampDiff * pole;
    return clamp;
}

static double AdjustSmallCurrentClamp (VI_RANGES iRange, double iValue, int pole)
{
//--------------------------------------------------------------------------------
// Ensure that the current clamps on small ranges are wide open.
//--------------------------------------------------------------------------------
    double clamp= iValue;
    if (iRange == VI_RANGE_500UA || iRange == VI_RANGE_50UA || iRange == VI_RANGE_5UA)
        clamp = ViGetRangeValue(iRange) * pole;
    return clamp;
}

static VI_CONTROL_MODE GetDefaultMode(UINT slot, VI_RANGES iRange)
{
    VI_CONTROL_MODE mode = VI_HIBAND;
    if (ViIsOvi(slot))
        if (iRange == VI_RANGE_500UA || iRange == VI_RANGE_50UA || iRange == VI_RANGE_5UA)
            mode = VI_LOBAND;
    return mode;
}

BOOL ViIsIRangeValid (UINT slot, VI_RANGES range)
{   // Force current range.
    BOOL isOvi   = ViIsOvi(slot);
    BOOL isVi16  = ViIsVi16 (slot);
    BOOL validRange = isOvi || isVi16;
    if (validRange)
    {
        if (range == VI_RANGE_100MA && isOvi)
            validRange = FALSE;
        if (range == VI_RANGE_50MA  && isVi16)
            validRange = FALSE;
        if (range == VI_RANGE_1A    && isVi16)
            validRange = FALSE;
        if (range <= VI_RANGE_0V)
            validRange = FALSE;
    }
    return validRange;
}

static BOOL ViIsIRangeValidWithMessage (UINT slot, VI_RANGES range)
{   // Measure Voltage range.
    BOOL validRange = ViIsIRangeValid(slot, range);
    if (! validRange)
    {
        char message[512];
        sprintf (message, "Invalid current range specified (slot %d).", slot);
        TraceDriver (message);
    }
    return validRange;
}

BOOL ViIsVRangeValid (UINT slot, VI_RANGES range)
{   // Force Voltage Range.
    BOOL isOvi   = ViIsOvi(slot);
    BOOL isVi16  = ViIsVi16 (slot);
    BOOL isVi16B = ViIsVi16B (slot);
    BOOL validRange = isOvi || isVi16;
    if (validRange)
    {
        if (range >= VI_RANGE_0V)
            validRange = FALSE;
        if (range == VI_RANGE_44V && ! isVi16B)
            validRange = FALSE;
        if (range == VI_RANGE_44V && isVi16B && ! ViIsVi16BExtended(slot))
            validRange = FALSE;
        if (range == VI_RANGE_4V  && isOvi)
            validRange = FALSE;
        if (range == VI_RANGE_8V  && ! isVi16B)
            validRange = FALSE;
        if (range == VI_RANGE_2V)
            validRange = FALSE;
    }
    return validRange;
}

static BOOL ViIsVRangeValidWithMessage (UINT slot, VI_RANGES range)
{   // Measure Voltage range.
    BOOL validRange = ViIsVRangeValid(slot, range);
    if (! validRange)
    {
        char message[512];
        sprintf (message, "Invalid voltage range specified (slot %d).", slot);
        TraceDriver (message);
    }
    return validRange;
}

BOOL ViIsMVRangeValid (UINT slot, VI_RANGES range)
{   // Measure Voltage range.
    BOOL isOvi   = ViIsOvi(slot);
    BOOL isVi16  = ViIsVi16 (slot);
    BOOL isVi16B = ViIsVi16B (slot);
    BOOL validRange = isOvi || isVi16;
    if (validRange)
    {
        if (range >= VI_RANGE_0V)
            validRange = FALSE;
        if (range == VI_RANGE_44V && ! isVi16B)
            validRange = FALSE;
        if (range == VI_RANGE_44V && isVi16B && ! ViIsVi16BExtended(slot))
            validRange = FALSE;
        if (range >= VI_RANGE_8V  && range <= VI_RANGE_2V && isOvi)
            validRange = FALSE;
    }
    return validRange;
}

static BOOL ViIsMVRangeValidWithMessage (UINT slot, VI_RANGES range)
{   // Measure Voltage range.
    BOOL validRange = ViIsMVRangeValid(slot, range);
    if (! validRange)
    {
        char message[512];
        sprintf (message, "Invalid voltage measure range specified (slot %d).", slot);
        TraceDriver (message);
    }
    return validRange;
}

BOOL ViIsRangeValid (UINT slot, VI_RANGES range)
{   // Force range.
    BOOL isOvi   = ViIsOvi(slot);
    BOOL isVi16  = ViIsVi16 (slot);
    BOOL isVi16B = ViIsVi16B (slot);
    BOOL validRange = isOvi || isVi16;
    if (validRange)
    {
        if (range == VI_RANGE_100MA && isOvi)
            validRange = FALSE;
        if (range == VI_RANGE_4V    && isOvi)
            validRange = FALSE;
        if (range == VI_RANGE_50MA  && isVi16)
            validRange = FALSE;
        if (range == VI_RANGE_1A    && isVi16)
            validRange = FALSE;
        if (range == VI_RANGE_0V    && isVi16)
            validRange = FALSE;
        if (range == VI_RANGE_44V   && ! isVi16B)
            validRange = FALSE;
        if (range == VI_RANGE_44V && isVi16B && ! ViIsVi16BExtended(slot))
            validRange = FALSE;
        if (range == VI_RANGE_4V    && isOvi)
            validRange = FALSE;
        if (range == VI_RANGE_8V    && ! isVi16B)
            validRange = FALSE;
        if (range == VI_RANGE_2V)
            validRange = FALSE;
    }
    return validRange;
}

BOOL ViIsOvi (UINT slot)
{
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    if (testHeadBoard)
        return testHeadBoard->GetNumberOfChannels() == 8;
    return FALSE;
//    STEPREG id;
//    ReadRegister(slot, 0, &id);
//    return id == 0x0089;
}

BOOL ViIsVi16 (UINT slot)
{
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    if (testHeadBoard)
        return testHeadBoard->GetNumberOfChannels() == 16;
    return FALSE;
//    STEPREG id;
//    ReadRegister(slot, 0, &id);
//    return id == 0x00d7;
}

BOOL ViIsVi16B (UINT slot)
{
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    if (testHeadBoard)
        return testHeadBoard->IsVi16B();
    return FALSE;
//    STEPREG id;
//    ReadRegister(slot, 0, &id);
//    return id == 0x00d7;
}

static void SetCMRDac (UINT slot, UINT pin)
{   // Use register value from calibration.
    if (ViIsVi16B(slot))
    {
        STEPREG cmrDac = 0x8000;
        StiViCalibration* calibration = GetExtendedCalibration(slot);
        if (calibration)
            if (ViGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
                cmrDac = calibration->GetCMRDac(pin);
        WriteRegister(slot, VI_CMR_DAC_BASE + pin, cmrDac);
    }
}
  
STISTATUS ViSetCMR (UINT slot, UINT pin, STEPREG value)
{   // Use register value from calibration.
    pin  = ValidViPin  (slot, pin);
    STISTATUS status = STISTATUS_ERROR;
    if (pin != INVALIDPIN)
    {
        StiViCalibration* calibration = GetExtendedCalibration(slot);
        if (calibration)
        {
            calibration->SetCMRDac(pin, value);
            status = STISTATUS_OK;
        }
    }
    return status;
}
  
static STISTATUS ViBoardInitLevel1 (UINT slot)
{
    STISTATUS status = STISTATUS_ERROR;
    slot = ValidViSlot (slot);
    if (slot != INVALIDSLOT)
    {
        WriteRegister (slot, SENSE_RELAYS,       0xFFFF);
        status = STISTATUS_OK;
    }

    return status;
}

static STISTATUS ViBoardInitLevel2 (UINT slot)
{
    STISTATUS status = STISTATUS_ERROR;
    slot = ValidViSlot (slot);
    if (slot != INVALIDSLOT)
    {
        WriteRegister (slot, VI_CONTROL_STATUS,    0x0000);
        status = STISTATUS_OK;
    }

    return status;
}

static void ToggleDigitalIsolators (UINT slot)
{
    int i;
    if (ViIsVi16B(slot))
    {
        int numberOfPins = ViChannelCount(slot);
        for (i = 0 ; i < numberOfPins ; i++)  
            WriteRegister (slot, CHANNEL_CONTROL_BASE + i * CHANNEL_CONTROL_INC, 0xFA6A);
        WaituSec (1000);
        for (i = 0 ; i < numberOfPins ; i++)
            WriteRegister (slot, CHANNEL_CONTROL_BASE + i * CHANNEL_CONTROL_INC, 0xF9EA);
    }
}

static STISTATUS ViBoardInitLevel3 (UINT slot)
{
    STISTATUS status = STISTATUS_ERROR;
    slot = ValidViSlot (slot);
    if (slot != INVALIDSLOT)
    {
        int i, j;
        int numberOfPins = ViChannelCount(slot);
        StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);

        WriteRegister (slot, SENSE_RELAYS,       0xFFFF);
        WriteRegister (slot, FORCE_RELAYS,       0xFFFF);
        WriteRegister (slot, CALIBRATION_RELAYS, 0xFFFF);
        ShadowGSRelays(slot, 0x0003);
        WriteRegister (slot, CBITS             , 0x0000);
        WriteRegister (slot, ANALOG_BUS_RELAYS,  0x007F);

        if (ViIsVi16(slot))
            for (i = 0 ; i < 4 ; i++)
            {
                WriteRegister(slot, CLAMP_DAC_BASE + i, 0x800E);
                WaitWithSlotWrite(1, slot);
                WriteRegister(slot, CLAMP_DAC_BASE + i, 0x900F);
                WaitWithSlotWrite(1, slot);
                WriteRegister(slot, CLAMP_DAC_BASE + i, 0xA200);
                WaitWithSlotWrite(1, slot);
            }
        for (i = 0 ; i < numberOfPins ; i++)
        {
            WriteRegister (slot, CHANNEL_CONTROL_BASE + i * CHANNEL_CONTROL_INC, 0xF9EA);
            ShadowRange      (slot, i, VI_RANGE_16V, VI_RANGE_500UA, VI_MODE_VOLTAGE);
            ShadowSetMeasure (slot, i, VI_MODE_VOLTAGE, VI_RANGE_16V);

            ForceDac         (slot, i, 0.0, VI_RANGE_500UA);
            ShadowChannel    (slot, i, 0.0, 0.000050, -0.000050, VI_LOBAND);
            if (testHeadBoard)
                testHeadBoard->SetGated(i, TRUE);

            ForceClampPos(slot, i, 0.00005, VI_RANGE_500UA);
            ShadowConnection (slot, i, VI_DISCONNECTED, VI_GATE_SWITCH);
            ShadowAnalogConnection (slot, i, VI_DISCONNECTED);
            ShadowModulation (slot, i, OVI_NONE);
            if (ViIsVi16(slot)) {
                WaitWithSlotWrite(1, slot);
            }
            ForceClampNeg(slot, i, -0.00005, VI_RANGE_500UA);
            for (j = 0 ; j <= VI_RELAY_ANALOG_SWITCH; j++)
                ShadowRelay(slot, i, (VI_RELAY_SET)j, VI_RELAY_OPEN);
            ShadowRelay (slot, i, VI_RELAY_ANALOG_SWITCH, VI_RELAY_CLOSE);
            SetCMRDac (slot, i);   // Uses Cal factor.
        }

        WriteRegister (slot, VI_CONTROL_STATUS,    0x0001); // Relay enable ( required for the BW switch)

        // go into high bandwidth for 1 mS to discharge integrator cap
        for (i = 0 ; i < numberOfPins ; i++)  
        {
            WriteRegister (slot, CHANNEL_CONTROL_BASE + i * CHANNEL_CONTROL_INC, 0xD9EA); // Hi BW
        }
        WaituSec (1000);
        for (i = 0 ; i < numberOfPins ; i++)
        {
            WriteRegister (slot, CHANNEL_CONTROL_BASE + i * CHANNEL_CONTROL_INC, 0xF9EA); // Lo BW
        }

        ToggleDigitalIsolators (slot);

        WriteRegister (slot, VI_SYNCBUS_CONTROL,   0x0000);
        WriteRegister (slot, MUX_CONTROL_REGISTER, 0x0000); // Gnd to Gnd, x1.
        WriteRegister (slot, VI_CONTROL_STATUS,    0x0A07); // Clear alarms.
        WriteRegister (slot, VI_CONTROL_STATUS,    0x0007); // Relay, alarm, and ExtReset enable.
        ShadowVi16BExtended (slot, FALSE);
        // dummy measure to solve AD976 first measure after powerup problem 
        ViSetMeasure  (slot, 1, VI_MODE_VOLTAGE, VI_RANGE_16V, FALSE);
        ViMeasureSetup(slot, 1, 0, VI_MODE_VOLTAGE, VI_INTERNAL, 1, 0.0, SYNCBUS_LINE_1, TRUE);
        
        //CheckBit4ClearedSyncBusControl(slot); //spr121773 & spr121720
        //ClearBit4SyncBusControl(slot);     // spr121773 & spr121720
        
        status = STISTATUS_OK;
    }

    return status;
}

static STISTATUS ViBoardInitLevel4 (UINT slot)
{   // Cannot be run by sequencer.
    STISTATUS status = STISTATUS_ERROR;
    slot = ValidViSlot (slot);
    if (slot != INVALIDSLOT)
    {
        ViSyncShadow  (slot);
        status = STISTATUS_OK;
    }

    return status;
}

STISTATUS ViBoardInit (UINT slot)
{
    STISTATUS status = STISTATUS_ERROR;
    slot = ValidViSlot (slot);
    if (slot != INVALIDSLOT)
    {
        ViBoardInitLevel1(slot);
        WaituSec(500);
        ViBoardInitLevel2(slot);
        WaituSec(500);
        ViBoardInitLevel3(slot);
        ViBoardInitLevel4(slot);
        status = STISTATUS_OK;
        
        //CheckBit4ClearedSyncBusControl(slot); // spr121773 & spr121720 check
    }
    return status;
}

STISTATUS ViAllBoardInit()
{
    // return immediately if there is no vi board
    bool isAnyViBoard(false);
    for (int idx(0); !isAnyViBoard && idx < OEM_TOTAL_SLOTS; ++idx)
        if (ViGetTestHeadBoard(idx))
            isAnyViBoard = true;
    if (!isAnyViBoard)
        return STISTATUS_OK;

    STISTATUS status = STISTATUS_ERROR;
    BOOL record = RealTimeQueueAvailable();
    if (record)
        SeqStartRecording(NULL);
    int i;
    for (i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        if (ViGetTestHeadBoard(i))
        {
            ViBoardInitLevel1(i);
            status = STISTATUS_OK;
        }
    WaituSec(500);
    for (i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        if (ViGetTestHeadBoard(i))
            ViBoardInitLevel2(i);
    WaituSec(500);
    for (i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        if (ViGetTestHeadBoard(i))
            ViBoardInitLevel3(i);
    if (record)
    {
        SeqStartHandle(SeqEndRecording());
        SeqFastWaitFor(0.5);
    }
    for (i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
        if (ViGetTestHeadBoard(i))
            ViBoardInitLevel4(i);
            
    /*
    if ( status == STISTATUS_OK ) 
    {
        for (i = 0 ; i < OEM_TOTAL_SLOTS ; i++)
            if (ViGetTestHeadBoard(i)) 
                CheckBit4ClearedSyncBusControl(i); // spr121773 & spr121720 check
    }
    */
            
    return status;
}

static void ViChannelInitLevel1 (UINT slot, UINT pin)
{
    ViSetRelays(slot, pin, VI_RELAY_OPEN, VI_RELAY_SENSE);
}

static void ViChannelInitLevel2 (UINT slot, UINT pin)
{
    ViSetRelays(slot, pin, VI_RELAY_OPEN, VI_RELAY_FORCE);
}

static void ViChannelInitLevel3 (UINT slot, UINT pin)
{
    if (ViIsOvi(slot))
        OviSetCBits (slot, pin, VI_RELAY_OPEN);
    ViSetVoltage(slot, pin, 0.0,  0.00005, -0.00005, VI_RANGE_16V, VI_RANGE_500UA, VI_BAND_DEFAULT);
    ViSetMeasure(slot, pin, VI_MODE_VOLTAGE, VI_RANGE_16V);
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    if (testHeadBoard)
        testHeadBoard->SetGated(pin - 1, TRUE);
    ViDisconnect (slot, pin);
    ViSetRelays (slot, pin, VI_RELAY_OPEN, VI_RELAY_CALIBRATION);
}

static void ViChannelInitLevel4 (UINT slot)
{   // Cannot be run by sequencer.
        ViSyncShadow  (slot);
}

STISTATUS ViChannelInit (UINT* slot, UINT* pin, UINT pinCount)
{
    STISTATUS status = STISTATUS_ERROR;
    BOOL record = RealTimeQueueAvailable();
    if (record)
        SeqStartRecording(NULL);
    UINT i;
    for (i = 0 ; i < pinCount ; i++)
        if (ViGetTestHeadBoard(slot[i]))
        {
            ViChannelInitLevel1(slot[i], pin[i]);
            status = STISTATUS_OK;
        }
    WaituSec(500);
    for (i = 0 ; i < pinCount ; i++)
        if (ViGetTestHeadBoard(slot[i]))
            ViChannelInitLevel2(slot[i], pin[i]);
    WaituSec(500);
    for (i = 0 ; i < pinCount ; i++)
        if (ViGetTestHeadBoard(slot[i]))
            ViChannelInitLevel3(slot[i], pin[i]);
    if (record)
    {
        SeqStartHandle(SeqEndRecording());
        SeqFastWaitFor(0.5);
    }
    for (i = 0 ; i < pinCount ; i++)
        if (ViGetTestHeadBoard(slot[i]))
            ViChannelInitLevel4(slot[i]);
    return status;
}

int ViFIFOCount (UINT slot, UINT chan=0) // SPR114552_DROTH 
{ 
    int count = -1;
    
    slot = ValidViSlot (slot);
    if (slot == INVALIDSLOT)
	return -1;
	
    STEPREG regCount;
    ReadRegister (slot, SAMPLE_COUNT, &regCount);
    count = regCount;
    return ShadowFIFOCount (slot, count);
}

/* SPR114552_DROTH 
static int ViFIFOCount (UINT slot)
{   // Could be API.
    int count = -1;
    slot = ValidViSlot (slot);
	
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

/*
static void ViFIFOCount (UINT slot)  // SPR114552_DROTH
{
    ViFIFOCount ( slot, (UINT)0 );
}
*/

BOOL ViSyncShadow (UINT slot)
{
    BOOL done = FALSE;
    if (! IsSeqRecording() && ! IsSeqRunning()) 
    {
        ViClearClampAlarms      (slot);
        ViClearTemperatureAlarms(slot);
        ViClampAlarms           (slot, 1);
        if (ViIsVi16(slot))
            ViClampAlarms       (slot, 9);
        ViTemperatureAlarms     (slot, 1);
        if (! IsHWEmulating())
        {
            double boardTemperature = SbaReadTemperature (slot, 1, 1);
            ShadowBoardTemperature (slot, boardTemperature);
            ViFIFOCount (slot);
        }
        done = TRUE;
    }
    return done;
}


static int GetPostRangeSettlingTime (UINT slot, UINT pin, VI_RANGES rangeTo)
{
    int transitionTime = 0;
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    if (testHeadBoard)
    {
        const StiViShadow& shadow = testHeadBoard->GetShadow();
        VI_RANGES rangeFrom = shadow.GetRange (pin);
        if (shadow.GetMode(pin) != VI_MODE_CURRENT)
            rangeFrom = shadow.GetClampRange (pin);
        if (rangeFrom != VI_RANGE_1A && rangeTo == VI_RANGE_1A)
            transitionTime = 150;
        else if (rangeFrom == VI_RANGE_1A && rangeTo != VI_RANGE_1A)
            transitionTime = 7;
    }
    return transitionTime;
}

static void SetPostRange (UINT slot, UINT pin, VI_RANGES rangeTo, STEPREG controlReg)
{
    int rangeIndex = FindRangeEnumIndex(rangeTo);
    if (rangeIndex != -1)
    {
        int transitionTime = GetPostRangeSettlingTime(slot, pin, rangeTo);
        if (transitionTime > 0)
        {
            if (transitionTime > 50)
                WaituSec(transitionTime);
            else
                WaitWithSlotWrite(transitionTime, slot);
            STEPREG controlRegisterValue = controlReg;
            controlRegisterValue &= 0xFC0F;
            controlRegisterValue |= rangeList[rangeIndex].registerMask;
            UINT pinAddress = CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC;
            WriteRegister (slot, pinAddress, controlRegisterValue);
        }
    }
}

static STEPREG AddRangeBits (UINT slot, UINT pin, STEPREG controlRegisterValue, VI_RANGES rangeTo, int rangeIndex)
{
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    if (testHeadBoard)
    {
        const StiViShadow& shadow = testHeadBoard->GetShadow();
        VI_RANGES rangeFrom = shadow.GetRange (pin);
        if (shadow.GetMode(pin) != VI_MODE_CURRENT)
            rangeFrom = shadow.GetClampRange (pin);
        if (rangeFrom != VI_RANGE_1A && rangeTo == VI_RANGE_1A)
        {
            controlRegisterValue &= 0xFF0F;
            controlRegisterValue |= 0x0010;
        }
        else if (rangeFrom == VI_RANGE_1A && rangeTo != VI_RANGE_1A)
            controlRegisterValue |= rangeList[FindRangeEnumIndex(VI_RANGE_50MA)].registerMask;
        else
            controlRegisterValue |= rangeList[rangeIndex].registerMask;
    }
    else
        controlRegisterValue |= rangeList[rangeIndex].registerMask;
    return controlRegisterValue;
}

static STEPREG GetPreRangeBits (UINT slot, UINT pin)
{   // SPR 96379
    STEPREG preRangeBitMask = 0x000A;
    VI_CONNECTION_MODE connectMode = ViGetTestHeadBoard(slot)->GetHs()->channelStatus[pin].m_connection;
    if (connectMode == VI_VM)
        preRangeBitMask = 0x0002;
    return preRangeBitMask;
}


static STEPREG SetVoltagePreRange(UINT slot, UINT pin, VI_RANGES vRange, VI_RANGES clampRange, VI_CONTROL_MODE mode)
{
    if (mode == VI_BAND_DEFAULT)
        mode = GetDefaultMode(slot, clampRange);
    STEPREG controlRegisterValue = GetShadowedRegister(slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC);
    controlRegisterValue &= 0x1C00;
    int rangeIndex = FindRangeEnumIndex(vRange);
    if (ViIsOvi(slot))
        controlRegisterValue |= GetPreRangeBits(slot, pin);
    else
    {
        controlRegisterValue |= 0xC00E;
        controlRegisterValue &= ~ rangeList[rangeIndex].registerMask;
    }
    if (mode == VI_LOBAND)
        controlRegisterValue |= 0x2000;
    rangeIndex = FindRangeEnumIndex(clampRange);
    if (rangeIndex != -1)
    {
        controlRegisterValue = AddRangeBits (slot, pin, controlRegisterValue, clampRange, rangeIndex);
        UINT pinAddress = CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC;
        SequencerConditionalWriteRegisiter(slot, pin, pinAddress, controlRegisterValue); 
//        WriteRegister (slot, pinAddress, controlRegisterValue);
    }
    return controlRegisterValue;
}

static STEPREG ViSetCurrentPreRange(UINT slot, UINT pin, VI_RANGES iRange, VI_RANGES measureRange, VI_CONTROL_MODE mode)
{
    if (mode == VI_BAND_DEFAULT)
        mode = GetDefaultMode(slot, iRange);

    STEPREG controlRegisterValue = GetShadowedRegister(slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC);
    controlRegisterValue &= 0x0400;     // preserve analog switch
    VI_CONNECTION_MODE connectMode = GetShadowedConnection(slot, pin);
    if (connectMode == VI_VM && ViIsOvi(slot))
        controlRegisterValue |= 0xD804;     // Force current mode / Zero V switch closed
    else
        controlRegisterValue |= 0xD80C;     // Force current mode.
    if (mode == VI_LOBAND)
        controlRegisterValue |= 0x2000;
    int rangeIndex = FindRangeEnumIndex(iRange);
    if (rangeIndex != -1)
    {
        controlRegisterValue = AddRangeBits (slot, pin, controlRegisterValue, iRange, rangeIndex);
        UINT pinAddress = CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC;
        SequencerConditionalWriteRegisiter(slot, pin, pinAddress, controlRegisterValue); 
//        WriteRegister (slot, pinAddress, controlRegisterValue);
    }
    return controlRegisterValue;
}


static void GateOffChannel (UINT slot, UINT pin)
{
    BOOL record = ! IsSeqRecording();
    BOOL sb2Queue = FALSE;
    if (record)
    {
        if (RealTimeQueueAvailable() && ViIsOvi(slot) &&
            (GetPostRangeSettlingTime(slot, pin, VI_RANGE_500UA) == 0))
        {
            record = FALSE;
            sb2Queue = TRUE;
            HoldStepBusQueue (TRUE);
        }
        else
            SeqStartRecording(NULL);
    }
    VI_CONTROL_MODE bandWidth = VI_HIBAND;
    if (ViIsOvi(slot))
        bandWidth = VI_LOBAND;
    STEPREG controlReg = SetVoltagePreRange(slot, pin, VI_RANGE_16V, VI_RANGE_500UA, bandWidth);
    ForceClampPos(slot, pin, 0.00005, VI_RANGE_500UA);
    if (ViIsVi16(slot)) {
        WaitWithSlotWrite(1, slot);
	}
    ForceClampNeg(slot, pin, -0.00005, VI_RANGE_500UA);
    ForceDac     (slot, pin, 0.0, VI_RANGE_500UA);
    SetPostRange(slot, pin, VI_RANGE_500UA, controlReg);
    if (sb2Queue)
        HoldStepBusQueue (FALSE);
    if (record)
    {
        SeqStartHandle(SeqEndRecording());
        SeqFastWaitFor(0.02);
    }
}

STISTATUS ViSetCurrentRange(UINT slot, UINT pin, VI_RANGES iRange, VI_RANGES measureRange, VI_CONTROL_MODE mode)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidViPin  (slot, pin);
    if (mode == VI_BAND_DEFAULT)
        mode = GetDefaultMode(slot, iRange);

    if (pin != INVALIDPIN && ViIsMVRangeValid (slot, measureRange) && ViIsIRangeValid (slot, iRange))
    {
        STEPREG controlRegisterValue = GetShadowedRegister(slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC);
        controlRegisterValue &= 0x0400;     // preserve analog switch
        controlRegisterValue |= 0xD80C;     // Force current mode.
        if (mode == VI_LOBAND)
            controlRegisterValue |= 0x2000;
        int rangeIndex = FindRangeEnumIndex(iRange);
        if (rangeIndex != -1)
        {
            if (ViIsGatedOn(slot, pin) || IsSeqRecording())
            {
                controlRegisterValue |= rangeList[rangeIndex].registerMask;
                UINT pinAddress = CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC;
                WriteRegister (slot, pinAddress, controlRegisterValue);
            }
            ShadowRange (slot, pin, rangeList[rangeIndex].rangeEnum, measureRange, VI_MODE_CURRENT);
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

STISTATUS ViSetVoltage (UINT   slot, 
                        UINT   pin, 
                        double forceVoltage,
                        double iClampHi,
                        double iClampLo,
                        VI_RANGES vRange,
                        VI_RANGES clampRange,
                        VI_CONTROL_MODE mode)
{
//--------------------------------------------------------------------------------
// Set range to the best choice, and then set clamps and force Dac.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    pin  = ValidViPin  (slot, pin);
    if (vRange == VI_RANGE_AUTO)  // AutoRange
        vRange = ViFindVRangeEnum (slot, forceVoltage);
    if (clampRange == VI_RANGE_AUTO)  // AutoRange
        clampRange = ViFindIRangeEnum (slot, max (fabs (iClampHi), fabs (iClampLo)));
    double range = ViGetRangeValue (clampRange);
    BOOL validClamps = ViCheckClamps (iClampHi, iClampLo, range, range);
    double vRangeValue = ViGetRangeValue (vRange);
    BOOL validMag    = ViCheckMagnitude (forceVoltage, vRangeValue);
    validMag &= ViCheckVi16BVoltageMagnitude  (slot, pin, forceVoltage);
    iClampHi = AdjustSetVoltageCurrentClamp (iClampHi, range,  1);
    iClampLo = AdjustSetVoltageCurrentClamp (iClampLo, range, -1);
    if (mode == VI_BAND_DEFAULT)
        mode = GetDefaultMode(slot, clampRange);
    if (mode == VI_HIBAND && ViIsOvi(slot))
    {
        iClampHi = AdjustSmallCurrentClamp (clampRange, iClampHi,  1);
        iClampLo = AdjustSmallCurrentClamp (clampRange, iClampLo, -1);
    }
    if (validClamps && validMag && pin != INVALIDPIN &&
        ViIsVRangeValidWithMessage (slot, vRange) && ViIsIRangeValidWithMessage (slot, clampRange))
    {
        BOOL slowSet  = TRUE;
        BOOL record   = FALSE;
        BOOL sb2Queue = FALSE;
        if (! IsSeqRecording())
            slowSet = IsStateChanged (slot, pin, VI_MODE_VOLTAGE, iClampHi, iClampLo, vRange, clampRange, mode);
        if (slowSet)
            record = (ViIsGatedOn(slot, pin) && ! IsSeqRecording());
        if (record)
        {
            if (RealTimeQueueAvailable() && ViIsOvi(slot) &&
                (GetPostRangeSettlingTime(slot, pin, clampRange) == 0))
            {
                record = FALSE;
                sb2Queue = TRUE;
                HoldStepBusQueue (TRUE);
            }
            else
                SeqStartRecording(NULL);
        }
        if (ViIsGatedOn(slot, pin) || IsSeqRecording())
        {
            STEPREG controlReg;
            if (slowSet)
            {
                controlReg = SetVoltagePreRange (slot, pin, vRange, clampRange, mode);
                ForceClampPos(slot, pin, iClampHi, clampRange);
                if (ViIsVi16(slot)) {
                    WaitWithSlotWrite(1, slot);
				}
                ForceClampNeg(slot, pin, iClampLo, clampRange);
            }
            ForceDac(slot, pin, forceVoltage, vRange);
            if (slowSet)
                SetPostRange(slot, pin, clampRange, controlReg);
        }
        if (sb2Queue)
            HoldStepBusQueue (FALSE);
        if (record)
            SeqStartHandle(SeqEndRecording());
        ShadowRange  (slot, pin, vRange, clampRange, VI_MODE_VOLTAGE);
        ShadowChannel(slot, pin, forceVoltage, iClampHi, iClampLo, mode);
        if (record)
            SeqFastWaitFor(0.02);
        if (IsSeqRecording())
            ViGetTestHeadBoard(slot)->SetFirstSequenceSetFlag(pin, TRUE);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE8));
        status = STISTATUS_ERROR;
    }

    return status;
}

STISTATUS ViSetCurrent (UINT   slot, 
                        UINT   pin, 
                        double forceCurrent,
                        double vClampHi,
                        double vClampLo,
                        VI_RANGES iRange,
                        VI_RANGES measureRange,
                        VI_CONTROL_MODE mode)
{
///////////////////////////////////////////////////////////////////////////////
// Set range to the best choice, and then set clamps and force Dac.
///////////////////////////////////////////////////////////////////////////////
    STISTATUS status = STISTATUS_OK;
    pin  = ValidViPin  (slot, pin);
    if (iRange == VI_RANGE_AUTO)  // AutoRange
        iRange = ViFindIRangeEnum (slot, forceCurrent);
    double range = ViGetRangeValue (iRange);
    double clampMax = 16.0;
    if (ViIsVi16B(slot))
        clampMax = 44.0;
    BOOL validClamps = ViCheckClamps (vClampHi, vClampLo, 16.0, clampMax);
    validClamps &= ViCheckVi16BClamps (slot, pin, vClampHi, vClampLo);
    BOOL validMag = ViCheckMagnitude (forceCurrent, range);
    validMag &= ViCheckVi16BCurrentMagnitude (slot, pin, forceCurrent);
    if (mode == VI_BAND_DEFAULT)
        mode = GetDefaultMode(slot, iRange);
    if (validClamps && validMag && pin != INVALIDPIN &&
        ViIsMVRangeValidWithMessage (slot, measureRange) && ViIsIRangeValidWithMessage (slot, iRange))
    {
        BOOL slowSet = TRUE;
        BOOL record = FALSE;
        BOOL sb2Queue = FALSE;
        if (! IsSeqRecording())
            slowSet = IsStateChanged (slot, pin, VI_MODE_CURRENT, vClampHi, vClampLo, iRange, measureRange, mode);
        if (slowSet)
            record = (ViIsGatedOn(slot, pin) && ! IsSeqRecording());
        if (record)
        {
            if (RealTimeQueueAvailable() && ViIsOvi(slot) &&
                (GetPostRangeSettlingTime(slot, pin, iRange) == 0))
            {
                record = FALSE;
                sb2Queue = TRUE;
                HoldStepBusQueue (TRUE);
            }
            else
                SeqStartRecording(NULL);
        }
        VI_RANGES vClampRange = VI_RANGE_16V;
        if (ViIsVi16B(slot))
            vClampRange = VI_RANGE_44V;
        if (ViIsGatedOn(slot, pin) || IsSeqRecording())
        {
            STEPREG controlReg;
            if (slowSet)
            {
                controlReg = ViSetCurrentPreRange (slot, pin, iRange, measureRange, mode);
                ForceClampPos(slot, pin, vClampHi, vClampRange);
                if (ViIsVi16(slot)) {
                    WaitWithSlotWrite(1, slot);
				}
                ForceClampNeg(slot, pin, vClampLo, vClampRange);
            }
            ForceDac(slot, pin, forceCurrent, iRange);
            if (slowSet)
                SetPostRange(slot, pin, iRange, controlReg);
        }
        if (sb2Queue)
            HoldStepBusQueue (FALSE);
        if (record)
            SeqStartHandle(SeqEndRecording());
        ShadowRange  (slot, pin, iRange, vClampRange, VI_MODE_CURRENT);
        ShadowSetMeasure(slot, pin, VI_MODE_VOLTAGE, measureRange);
        ShadowChannel(slot, pin, forceCurrent, vClampHi, vClampLo, mode);
        if (record)
            SeqFastWaitFor(0.02);
        if (IsSeqRecording())
            ViGetTestHeadBoard(slot)->SetFirstSequenceSetFlag(pin, TRUE);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE9));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS ViGateOff (UINT slot, UINT pin, BOOL report) 
{
//--------------------------------------------------------------------------------
// Save the existing setup for the channel, and turn channel off.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    pin  = ValidViPin  (slot, pin);
    if (pin != INVALIDPIN)
    {
        if (IsSeqRecording())   // This API relies on the data shadow.
            FaultSequence();
        StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
        if (testHeadBoard)
        {
            if (pin != INVALIDPIN && slot != INVALIDSLOT)
            {
                if (! testHeadBoard->GetGated(pin))
                {
                    GateOffChannel(slot, pin);
                    testHeadBoard->SetGated(pin, TRUE);
                }
                else if (report)
                {
                    char message[512];
                    sprintf (message, LoadIDriverString(IDS_OVIDRIVER_TRACE27), slot, pin + 1);
                    TraceDriver (message);
                    status = STISTATUS_ERROR;
                }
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

STISTATUS ViGateAllChannelsOff () 
{
//--------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------
    int slot, pin;
    for (slot = 0 ; slot < OEM_TOTAL_SLOTS ; slot++)
        if (ViGetTestHeadBoard(slot))
        {
            int pins = ViChannelCount(slot);
            for (pin = 1 ; pin <= pins ; pin++)
                ViGateOff(slot, pin, FALSE);
        }
    return STISTATUS_OK;
}

STISTATUS ViGateOn (UINT slot, UINT pin, BOOL report) 
{
//--------------------------------------------------------------------------------
// Restore the saved channel's state from shadow.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    pin  = ValidViPin  (slot, pin);
    if (pin != INVALIDPIN)
    {
        if (IsSeqRecording())   // This API relies on the data shadow.
            FaultSequence();
        StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
        if (testHeadBoard)
        {
            if (pin != INVALIDPIN && slot != INVALIDSLOT)
            {
                if (testHeadBoard->GetGated(pin))
                {
                    testHeadBoard->SetGated(pin, FALSE);
                    const StiViShadow& shadow = testHeadBoard->GetShadow();
                    double forceValue = shadow.GetForceDac(pin);
                    VI_RANGES range = shadow.GetRange(pin);
                    VI_RANGES clampRange = shadow.GetClampRange(pin);
		    VI_CHANNEL_MODE measureMode = shadow.GetMeasureMode(pin);
                    VI_RANGES measureRange = shadow.GetMeasureRange(pin);
                    VI_CONTROL_MODE bandWidth = shadow.GetBandWidth(pin);
                    double iClampHi = shadow.GetClampADac(pin);
                    double iClampLo = shadow.GetClampBDac(pin);
                    VI_CHANNEL_MODE mode = shadow.GetMode(pin);
                    ShadowRange (slot, pin, VI_RANGE_16V, VI_RANGE_500UA, VI_MODE_VOLTAGE);
                    ShadowGating (slot, pin, TRUE);
                    if (mode == VI_MODE_VOLTAGE)
                        ViSetVoltage(slot, pin + 1, forceValue, iClampHi, iClampLo, range, clampRange, bandWidth);
                    else
		    {
			// pt - ViSetCurrent call simultaneously switches on measure voltage mode therefore special processing is required in the case of FI/MI
			if (measureMode == VI_MODE_VOLTAGE)
	                        ViSetCurrent(slot, pin + 1, forceValue, iClampHi, iClampLo, range, measureRange, bandWidth);
			else
			{
			        ViSetCurrent(slot, pin + 1, forceValue, iClampHi, iClampLo, range, VI_RANGE_16V, bandWidth);
				ShadowSetMeasure(slot, pin, measureMode, measureRange);
			}
                    }
		    ShadowGating (slot, pin, FALSE);
                }
                else if (report)
                {
                    char message[512];
                    sprintf (message, LoadIDriverString(IDS_OVIDRIVER_TRACE28), slot, pin + 1);
                    TraceDriver (message);
                    status = STISTATUS_ERROR;
                }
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


STISTATUS OviConnectModulation(UINT slot, UINT pin, OVI_MODULATION modulation)
{
//--------------------------------------------------------------------------------
// Connect analog bus and modulation.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    slot = ValidViSlot (slot);
    pin  = ValidOviPin (pin);

    if (pin != INVALIDPIN && slot != INVALIDSLOT && ViIsOvi(slot))
    {
        STEPREG analogRelays = GetShadowedRegister (slot, ANALOG_BUS_RELAYS);
        analogRelays &= ~ 0x0030;   // Set Modulation
        analogRelays |=   0x000C;   // Force AnalogBus Relays 3/4 open because of conflict.
        WriteRegister (slot, ANALOG_BUS_RELAYS, analogRelays);
        STEPREG controlRegisterValue = GetShadowedRegister (slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC);
        controlRegisterValue |= 0x1800;
        if (modulation == OVI_NORMAL)
            controlRegisterValue &= ~ 0x0800;
        else if (modulation == OVI_INVERTED)
            controlRegisterValue &= ~ 0x1000;
        WriteRegister (slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC, controlRegisterValue);
        ShadowModulation(slot, pin, modulation);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE10));
        status = STISTATUS_ERROR;
    }
 
    return status;
}

STISTATUS OviDisconnectModulation(UINT slot, UINT pin)
{
//--------------------------------------------------------------------------------
// Disconnect modulation.  
// If no other channels are using modulation, then disconnect analog bus.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    slot = ValidViSlot (slot);
    pin  = ValidOviPin (pin);

    if (pin != INVALIDPIN && slot != INVALIDSLOT && ViIsOvi(slot))
    {
        SetBits(slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC, 0x1800);
        ShadowModulation(slot, pin, OVI_NONE);
        StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
        if (testHeadBoard)
        {
            int i;
            const StiViShadow& shadow = testHeadBoard->GetShadow();
            BOOL anyModulation = FALSE;
            for (i = 0 ; i < OVI_PINS ; i++)
                if (shadow.GetModulation(i) != OVI_NONE)
                    anyModulation = TRUE;
            if (! anyModulation)
                SetBits(slot, ANALOG_BUS_RELAYS, 0x0030);
        }
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE10));
        status = STISTATUS_ERROR;
    }
 
    return status;
}

static int LoadFromQueue (UINT slot, STEPREG* results, int samples)
{
    int i = 0;
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    if (testHeadBoard)
        for (i = 0 ; i < samples && testHeadBoard->GetFifoQueueCount() ; i++)
        {
            results[i] = testHeadBoard->GetNextFifoValue();
            ShadowIncrementReadCount (slot);
        }
    return i;
}

STISTATUS ViWaitForFifoCount (UINT slot, int unreadWaitTillCount, double timeout)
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
	    ///////////////////////////////////////////////////////////////////
	    // SPR144142: to prevent ovi lock-up after missing trigger
	    // if timedout while in 'trigger mode'
	    // reset syncbus control register
	    if (GetShadowedRegister(slot, VI_SYNCBUS_CONTROL) != 0x0000)
	    {
		// this sequence is how SyncBus is initialized
		WriteRegister (slot, VI_SYNCBUS_CONTROL, 0x0011);
		WaitWithSlotWrite(5, slot);
		WriteRegister (slot, VI_SYNCBUS_CONTROL, 0x0000);
		WaitWithSlotWrite(5, slot);
	    }
	    ///////////////////////////////////////////////////////////////////

            char message[512];
            sprintf (message, "Timeout while waiting for FIFO count (%d samples, %lf secs).", unreadWaitTillCount, timeout);
            TraceDriver (message);
            return STISTATUS_ERROR;
        }
        ViWaitForMeasure (slot, timeout);   // Have to wait for the standard ready bit, which lags the FIFO count by the sample interval.
    }
    return STISTATUS_OK;
}

STISTATUS ViWaitForMeasure (UINT slot, double timeout)
{
    if (! IsHWEmulating ())
    {
        STEPREG readStatus;
        // This will hang when SBI board is present and test head is powered off.
        double timeoutTime = 0.0;
        double timeoutWarningTime = 0.0;
        ReadRegister (slot, VI_CONTROL_STATUS, &readStatus);
        while (readStatus & 0x0400 && BusNotDead (readStatus) && timeoutTime < timeout)
        {
            ReadRegister (slot, VI_CONTROL_STATUS, &readStatus);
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

int ViGetSetupSampleCount(UINT slot)
{
    return ViGetTestHeadBoard(slot)->GetSetupSampleCount();
}

static STISTATUS ViReadMeasuredData (UINT slot, STEPREG* results, int samples)
{
    STEPREG readStatus;
    BOOL testHeadPresent = ! IsHWEmulating ();
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    int setupSamples = samples;
    if (testHeadBoard)
        setupSamples = testHeadBoard->GetSetupSampleCount();

    //CheckBit4ClearedSyncBusControl(slot); //check
    ClearBit4SyncBusControl(slot);     // spr121773 & spr121720
    //CheckBit4ClearedSyncBusControl(slot); //check
     
    int samplesFromQueue = LoadFromQueue (slot, results, samples);
    if (samples == samplesFromQueue)
        return STISTATUS_OK;

    if (ViWaitForMeasure (slot, VI_READ_TIMEOUT_TIME) == STISTATUS_ERROR)
    {
        if (testHeadBoard)
        {
            testHeadBoard->ResetMeasureTags();
            testHeadBoard->ResetFifoQueue  ();
        }
        return STISTATUS_ERROR;
    }

    // CheckBit4ClearedSyncBusControl(slot); // spr121773 & spr121720 check
    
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

    //CheckBit4ClearedSyncBusControl(slot); // spr121773 & spr121720 check

    // Read the data
    STEPREG rawData;
    ClearPipeLine(slot, DATAFIFO);
    int i;
    for (i = samplesFromQueue ; i < setupSamples ; i++)
    {
        ReadRegister (slot, DATAFIFO, &rawData, FALSE);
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

        //CheckBit4ClearedSyncBusControl(slot); // spr121773 & spr121720 check
    }

    if (testHeadPresent)
        if (GetDiagnosticFlags() & DIAGS_IDRIVER)
        {   // Check that FIFO had all values.
            ReadRegister (slot, VI_CONTROL_STATUS, &readStatus);
            if (! (readStatus & 0x2000))
            {
                char message[512];
                sprintf (message, LoadIDriverString(IDS_OVIDRIVER_TRACE2), samples);
                TraceDriver (message);
            }
        }

    //CheckBit4ClearedSyncBusControl(slot); // spr121773 & spr121720 check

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
		//	printf("ValidSamples Katie was here  ");
        MakeSampleError (samples, 0);
        samples = 0;
    }
    if (samples > VI_FIFO_SIZE)
    {
		//	printf("Katie was here  ");
        MakeSampleError (samples, VI_FIFO_SIZE);
        samples = VI_FIFO_SIZE;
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

static void WriteBoardControlRegister (UINT slot, STEPREG regValue)
{
    if (ViIsVi16B(slot))
    {   // Preserve extended mode.
        if (ViIsVi16BExtended(slot))
            regValue |=  0x0020;
        else
            regValue &= ~0x0020;
        // Read modify write is to slow for renesis
//        STEPREG reg = GetShadowedRegister (slot, VI_CONTROL_STATUS);
//        reg &= 0x0020;
//        regValue |= reg;
    }

    WriteRegister (slot, VI_CONTROL_STATUS, regValue);
}

STISTATUS ViReadData (UINT slot, STEPREG* results, int samples, double period)
{
    samples = ValidSamples (samples);
    period  = ValidPeriod  (samples, period);
    // Set up the FIFO.    
    WriteRegister (slot, AVERAGE_NUMBER, samples);
    UINT delay = (UINT) (period / SAMPLE_PERIOD_RESOLUTION);
    WriteRegister (slot, AVERAGE_DELAY, delay);
    memset(results, 0, sizeof(STEPREG) * samples);

    WriteBoardControlRegister (slot, 0x3003); // Reset FIFO.
	WaituSec (25); //the Fifo data sheet specifies a 12us setup and 12us recovery time SPR128121

    WriteBoardControlRegister (slot, 0x0403); // Enable mode 1 measure.
    StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
    if (testHeadBoard)
    {
        testHeadBoard->ResetMeasureTags();
        testHeadBoard->ResetFifoQueue  ();
        testHeadBoard->SetSetupSampleCount(samples);
    }
    
    return ViReadMeasuredData(slot, results, samples);
}

static void AdjustCurrentClamps (UINT   slot, 
                                 UINT   pin, 
                                 VI_CHANNEL_MODE measureMode, 
                                 VI_RANGES measureRange,
                                 BOOL adjustCurrentClamps)
{
    if (adjustCurrentClamps && measureMode == VI_MODE_CURRENT)
    {
        StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
        if (testHeadBoard == NULL)
            return;
        double voltage   = testHeadBoard->GetShadow().GetForceDac (pin);
        double clampMax  = testHeadBoard->GetShadow().GetClampADac(pin);
        double clampMin  = testHeadBoard->GetShadow().GetClampBDac(pin);
        VI_RANGES vRange = testHeadBoard->GetShadow().GetRange    (pin);
        VI_RANGES clampRange = testHeadBoard->GetShadow().GetClampRange(pin);
        VI_CONTROL_MODE bandWidth = testHeadBoard->GetShadow().GetBandWidth(pin);
        if (measureRange == clampRange)
            return;
        BOOL areClampsAdjusted = testHeadBoard->GetShadow().AreCurrentClampsAdjusted(pin);

        if (areClampsAdjusted != 0 && measureRange == testHeadBoard->GetShadow().GetAdjustedFromClampRange(pin))
        {
            ViSetVoltage(slot, pin + 1, voltage, 
                         testHeadBoard->GetShadow().GetAdjustedFromClampADac(pin), 
                         testHeadBoard->GetShadow().GetAdjustedFromClampBDac(pin), 
                         vRange, measureRange, bandWidth);
            ShadowAdjustCurrentClamps (slot, pin, 0);
        }
        else if (measureRange >= VI_RANGE_1A && measureRange < clampRange)
        {   // measure range greater than clamp range, adjust clamps up.
            if (clampMax < ViGetRangeValue(measureRange) * 0.04 || clampMin > ViGetRangeValue(measureRange) * 0.04)
            {   // Adjust higher
                ShadowAdjustCurrentClamps (slot, pin, -1);
                ViSetVoltage(slot, pin + 1, voltage, 
                             ViGetRangeValue(measureRange) * 0.04, 
                          - (ViGetRangeValue(measureRange) * 0.04), 
                             vRange, measureRange, bandWidth);
            }
        }
        else if (measureRange <= VI_RANGE_5UA && measureRange > clampRange)
        {   // measure range less than clamp range, adjust clamps down
            if (clampMax > ViGetRangeValue(measureRange) || clampMin < - ViGetRangeValue (measureRange))
            {   // Adjust lower
                ShadowAdjustCurrentClamps (slot, pin, 1);
                ViSetVoltage(slot, pin + 1, voltage, 
                             ViGetRangeValue(measureRange), 
                           - ViGetRangeValue(measureRange), 
                             vRange, measureRange, bandWidth);
            }
        }
    }
}

STISTATUS ViSetMeasure (UINT   slot, 
                        UINT   pin, 
                        VI_CHANNEL_MODE measureMode, 
                        VI_RANGES measureRange,
                        BOOL adjustCurrentClamps)
{
//--------------------------------------------------------------------------------
// Setup the shadow to remember the type for measurement that will be made later.
// Steps to completion.
//  Add Range parameter to Measure Voltage and Measure Differential.
//  Undo Shadow Clamp Range.
//  Undo m_mode on ShadowMeasure.
//--------------------------------------------------------------------------------
    STISTATUS status = STISTATUS_OK;
    pin  = ValidViPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        if (measureMode == VI_MODE_VOLTAGE || measureMode == VI_MODE_DIFFERENTIAL)
        {
            if (ViGetMVRangeValue (measureRange) == 0.0)
            {
                TraceDriver ("SetMeasure: Invalid voltage measure range specifed.");
                status = STISTATUS_ERROR;
            }
        }
        else if (measureMode == VI_MODE_CURRENT)
            AdjustCurrentClamps (slot, pin, measureMode, measureRange, adjustCurrentClamps);
        ShadowSetMeasure(slot, pin, measureMode, measureRange);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE9));
        status = STISTATUS_ERROR;
    }
    return status;
}

//                                         44      16       8       4       2V
// SPR 85332
static STEPREG vi16MeasureBits  [5] = {0x0000, 0x0800, 0x2800, 0x4800, 0x6800};
static STEPREG vi16BMeasureBits [5] = {0x0800, 0x8800, 0xA800, 0xC800, 0xE800};

STISTATUS ViMeasureSetup(UINT slot, UINT pin, UINT pinDiff, VI_CHANNEL_MODE mode, VI_MEASURE_MODE measureMode, 
                         int samples, double period, SYNCBUS_LINE line, BOOL resetFifo)
{
    STISTATUS status = STISTATUS_OK;
    pin     = ValidViPin  (slot, pin);
    if (mode == VI_MODE_DIFFERENTIAL)
    {
        pinDiff = ValidViPin  (slot, pinDiff);
        if (pinDiff == INVALIDPIN)
            return STISTATUS_ERROR;
    }
    if (pin != INVALIDPIN)
    {
        BOOL startMode1 = TRUE;
        if (samples == 0)
            startMode1 = FALSE;
        samples = ValidSamples (samples);
        period  = ValidPeriod  (samples, period);;
        StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
            
        if (resetFifo && testHeadBoard)
        {
            testHeadBoard->ResetMeasureTags();
            testHeadBoard->ResetFifoQueue  ();
            testHeadBoard->ShadowClearReadCount ();
        }
//        VI_CHANNEL_MODE mode = VI_MODE_VOLTAGE;
        VI_RANGES measureRange = VI_RANGE_16V;
        if (testHeadBoard)
        {
            if (samples + testHeadBoard->GetSetupSampleCount() > VI_FIFO_SIZE)
            {   // Make sure the total FIFO size has not been exceeded.
				MakeSampleError(samples, VI_FIFO_SIZE - testHeadBoard->GetSetupSampleCount());
                samples = VI_FIFO_SIZE - testHeadBoard->GetSetupSampleCount();
            }
//            mode = testHeadBoard->GetShadow().GetMeasureMode(pin);
//            measureRange = testHeadBoard->GetShadow().GetMeasureRange(pin);
        }

        STEPREG mux = 0x0600;
        if (mode == VI_MODE_CURRENT)
        {
            mux = 0x2400;
            measureRange = GetCurrentMeasureRange(slot, pin);
        }
        if (mode == VI_MODE_DIFFERENTIAL)
            mux = 0x1E00 + ViChannelCount(slot) * pinDiff;
        mux = mux + pin;
        if (ViIsVi16(slot) && (mode == VI_MODE_VOLTAGE || mode == VI_MODE_DIFFERENTIAL))
        {
            measureRange = GetVoltageMeasureRange(slot, pin);

	    // pt - this shouldn't happen but the check is here to prevent out-of-bounds array access
	    // ASSERT (VI_RANGE_2V == 5)
	    if (measureRange > VI_RANGE_2V)
	    	measureRange = VI_RANGE_16V;
		
            if (ViIsVi16B(slot))
                mux |= vi16BMeasureBits[measureRange];
            else
                mux |= vi16MeasureBits [measureRange];
        }
	
	ShadowSetMeasure(slot, pin, mode, measureRange);

        // SPR 85332
        if (ViIsOvi(slot) && (mode == VI_MODE_VOLTAGE || mode == VI_MODE_DIFFERENTIAL))
        {
            mux |= 0x0800;
        }

        STEPREG shadowedMux = GetShadowedRegister(slot, MUX_CONTROL_REGISTER);
        if (shadowedMux != mux || IsSeqRecording())
        {
            WriteRegister (slot, MUX_CONTROL_REGISTER, mux);
            WaitWithSlotWrite(5, slot);
        }
        if (IsSeqRecording())
        {
            SeqMakeMeasureTag (slot, (pin << 20) + (mode << 16) + (measureRange << 12) + samples);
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

        // Hack for Rev 1 & 2 Vi16 hardware.
        // need to add logic to do 250uS for Rev 1 Vi16, 75 uS Rev 2
        if (ViIsVi16(slot) )
        {
            VI_RANGES clampRange = VI_RANGE_16V;
            StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
            UINT rev = 1;
            if (testHeadBoard)
            {
                clampRange = testHeadBoard->GetShadow().GetClampRange(pin);
                rev = atoi(testHeadBoard->GetEEProm().GetBoardRevision());
            }
            if (rev < 2)
            {
                if (clampRange == VI_RANGE_5UA || clampRange == VI_RANGE_50UA)
                { WaituSec (250); }
            } else {
                if (clampRange == VI_RANGE_5UA) {
                	WaitWithSlotWrite(75, slot);
				}
            }
        }
        // End Hack

        mux = 0x0000;
        if (measureMode == VI_ASYNC_TRIGGER)
            mux = 0x0010 + line;
        if (measureMode == VI_SYNC)
            mux = 0x0018 + line;
        shadowedMux = GetShadowedRegister(slot, VI_SYNCBUS_CONTROL);
        if (shadowedMux != mux || IsSeqRecording())
        {
            WriteRegister (slot, VI_SYNCBUS_CONTROL, (mux & 0xf));  // Set Sync Mode and Trig Lines before Trig Enable
            WaitWithSlotWrite(5, slot);

            WriteRegister (slot, VI_SYNCBUS_CONTROL, mux);
            WaitWithSlotWrite(5, slot);
        }

        if (resetFifo)
		{
            WriteBoardControlRegister (slot, 0x3003); // Reset FIFO.
			WaituSec (25); //the Fifo data sheet specifies a 12us setup and 12us recovery time SPR128121
		}
        if (measureMode == VI_INTERNAL && startMode1)
        {   // Set up the Mode 1 FIFO.    
            WriteBoardControlRegister (slot, 0x0403); // Enable mode 1 measure.
        }
        ShadowMeasureSetup(slot, pin, samples, period, measureMode, line);
    }
    else
        status = STISTATUS_ERROR;
        
    return status;
}


STISTATUS ViMeasureVoltage(UINT slot, UINT pin, double* results, int samples, double period)
{
//    ViSetMeasure (slot, pin, VI_MODE_VOLTAGE, measureRange);
    STISTATUS status = ViMeasureSetup(slot, pin, 0, VI_MODE_VOLTAGE, VI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
    if (status == STISTATUS_OK)
        status = ViReadMeasured (slot, results, samples);
    return status;
}

double    ViMeasureAverageVoltage(UINT slot, UINT pin, int samples, double period)
{
    double result = INVALID_FLOAT;
//    ViSetMeasure (slot, pin, VI_MODE_VOLTAGE, measureRange);
    STISTATUS status = ViMeasureSetup(slot, pin, 0, VI_MODE_VOLTAGE, VI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
    if (status == STISTATUS_OK)
        result = ViReadMeasuredAverage (slot, samples);
    return result;
}

STISTATUS ViMeasureCurrent(UINT slot, UINT pin, double* results, int samples, double period)
{
//    ViSetMeasure (slot, pin, VI_MODE_VOLTAGE, VI_RANGE_16V);
    STISTATUS status = ViMeasureSetup(slot, pin, 0, VI_MODE_CURRENT, VI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
    if (status == STISTATUS_OK)
        status = ViReadMeasured (slot, results, samples);
    return status;
}

double    ViMeasureAverageCurrent(UINT slot, UINT pin, int samples, double period)
{
    double result = INVALID_FLOAT;
//    ViSetMeasure (slot, pin, VI_MODE_VOLTAGE, VI_RANGE_16V);
    STISTATUS status = ViMeasureSetup(slot, pin, 0, VI_MODE_CURRENT, VI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
    if (status == STISTATUS_OK)
        result = ViReadMeasuredAverage (slot, samples);
    return result;
}

STISTATUS ViMeasureDifferential(UINT slot, UINT pinHi, UINT pinLo, double* results, int samples, double period)
{
//    ViSetMeasure (slot, pinHi, VI_MODE_VOLTAGE, measureRange);
    STISTATUS status = ViMeasureSetup(slot, pinHi, pinLo, VI_MODE_DIFFERENTIAL, VI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
    if (status == STISTATUS_OK)
        status = ViReadMeasured (slot, results, samples);
    return status;
}

double ViMeasureAverageDifferential(UINT slot, UINT pinHi, UINT pinLo, int samples, double period)
{
    double result = INVALID_FLOAT;
//    ViSetMeasure (slot, pinHi, VI_MODE_VOLTAGE, measureRange);
    STISTATUS status = ViMeasureSetup(slot, pinHi, pinLo, VI_MODE_DIFFERENTIAL, VI_INTERNAL, samples, period, SYNCBUS_LINE_1, TRUE);
    if (status == STISTATUS_OK)
        result = ViReadMeasuredAverage (slot, samples);
    return result;
}

static UINT              TagToPin   (VI_MEASURE_TAG tag)
{
//---------------------------------------------------------------------------
// Measure Tag Format:  DDDDPPPP XXMMRRRR
// X = spare, P = pin, D = diff pin, M = measure mode, R = measure range.
//---------------------------------------------------------------------------
    return (tag & 0x0F00) >> 8;
}

static UINT              TagToPinDiff   (VI_MEASURE_TAG tag)
{
    return (tag & 0xF000) >> 12;
}

static VI_CHANNEL_MODE TagToMode  (VI_MEASURE_TAG tag)
{
    return (VI_CHANNEL_MODE) ((tag & 0x0030) >> 4);
}

static VI_RANGES       TagToRange (VI_MEASURE_TAG tag)
{
    return (VI_RANGES) (tag & 0x000F);
}

static double ScaleVoltageFifoValue (UINT slot, UINT pin, VI_RANGES range, STEPREG fifoValue)
{
    double gain = 1.0;
    double offset = 0.0;
    double unitsPerBit = ((ViGetMVRangeValue(range) * 2.0) / (double)0xFFFF);
    double result = (short) fifoValue * unitsPerBit;

    StiViCalibration* calibration = GetCalibration(slot);
    if (calibration)
        if (ViGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
            if ( range < calibration->m_iNumUranges )
                calibration->AdjustUMeasureValue( pin, range, result);
            else
            {
                gain = calibration->GetMeasureGain(pin, range);
                offset = calibration->GetMeasureOffset(pin, range);
                result -= offset;
                result *= gain;
            }
    return result;
}

static double ScaleCurrentFifoValue (UINT slot, UINT pin, VI_RANGES range, STEPREG fifoValue)
{
    double result = INVALID_FLOAT;
    double gain = 1.0;
    double offset = 0.0;
    StiViCalibration* calibration = GetCalibration(slot);
    if (calibration)
        if (ViGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
        {
            gain = calibration->GetMeasureGain(pin, range);
            offset = calibration->GetMeasureOffset(pin, range);
        }

    // Scale the data
    double unitsPerBit = ((ViGetRangeValue(range) * 2.0) / (double)0xFFFF);
    result = (short) fifoValue * unitsPerBit;
    result += offset;
    result *= gain;
    result = -result;
    return result;
}


static double ScaleDifferentialFifoValue (UINT slot, UINT pinHi, UINT pinLo, VI_RANGES range, STEPREG fifoValue)
{
    double result = INVALID_FLOAT;
    double gainHi = 1.0;
    double offsetHi = 0.0;
    double gainLo = 1.0;
    double offsetLo = 0.0;
    StiViCalibration* calibration = GetCalibration(slot);
    if (calibration)
        if (ViGetTestHeadBoard(slot)->GetCalibrated() == CCV_PASSED)
            if (ViIsVi16B(slot))
            {
                gainHi   = calibration->GetDifferentialGain  (pinHi, pinLo, range);
                offsetHi = calibration->GetDifferentialOffset(pinHi, pinLo, range);
                gainLo   = gainHi;
                offsetLo = offsetHi;
            }
            else
            {
                gainHi   = calibration->GetMeasureGain  (pinHi, range);
                offsetHi = calibration->GetMeasureOffset(pinHi, range);
                gainLo   = calibration->GetMeasureGain  (pinLo, range);
                offsetLo = calibration->GetMeasureOffset(pinLo, range);
            }

    // Scale the data
    double unitsPerBit = ((ViGetMVRangeValue(range) * 2.0) / (double)0xFFFF);
    result = (short) fifoValue * unitsPerBit;
    result -= ((offsetHi + offsetLo) / 2);
    result *= (gainHi + gainLo) / 2;
    return result;
}

static double ScaleFifoValue (UINT slot, UINT pin, UINT pinDiff, VI_CHANNEL_MODE mode, VI_RANGES range, STEPREG fifoValue)
{
    double result = INVALID_FLOAT;
    if (mode == VI_MODE_VOLTAGE)
        result = ScaleVoltageFifoValue (slot, pin, range, fifoValue);
    else if (mode == VI_MODE_CURRENT)
        result = ScaleCurrentFifoValue (slot, pin, range, fifoValue);
    else if (mode == VI_MODE_DIFFERENTIAL)
        result = ScaleDifferentialFifoValue (slot, pin, pinDiff, range, fifoValue);
    return result;
}

STISTATUS ViReadMeasured(UINT slot, double* results, int samples)
{
    int i;
    STISTATUS status = STISTATUS_ERROR;
    slot  = ValidViSlot  (slot);
    if (slot != INVALIDSLOT)
    {
        StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
        samples = ValidSamples (samples);
        if (testHeadBoard && samples == 0)
            samples = ViFIFOCount(slot) + testHeadBoard->GetFifoQueueCount();
        STEPREG* rawResults = new STEPREG [samples];
        status = ViReadMeasuredData (slot, rawResults, samples);
        if (testHeadBoard && status == STISTATUS_OK)
        {
            for (i = 0 ; i < samples ; i++)
            {
                VI_MEASURE_TAG tag = testHeadBoard->GetNextMeasureTag();
                if (tag != VI_INVALID_MEASURE_TAG)
                {
                    UINT pin = TagToPin (tag);
                    UINT pinDiff = TagToPinDiff (tag);
                    VI_CHANNEL_MODE mode = TagToMode (tag);
                    VI_RANGES range = TagToRange (tag);
                    results[i] = ScaleFifoValue (slot, pin, pinDiff, mode, range, rawResults[i]);
                    ShadowMeasure(slot, pin, results[i], range, mode, samples);
                    status = STISTATUS_OK;
                }
                else
                {
                    TraceDriver ("Ovi/Vi16 Measure Tag Error. (Reading empty FIFO ?)");
                }
            }
        }
        delete [] rawResults;
    }
    return status;
}

double ViReadMeasuredAverage(UINT slot, int samples)
{
    int i;
    double value = INVALID_FLOAT;
    STISTATUS status = STISTATUS_ERROR;
    slot  = ValidViSlot  (slot);
    if (slot != INVALIDSLOT)
    {
        StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
        samples = ValidSamples (samples);
        if (testHeadBoard && samples == 0)
            samples = ViFIFOCount(slot) + testHeadBoard->GetFifoQueueCount();
        STEPREG* rawResults = new STEPREG [samples];
        status = ViReadMeasuredData (slot, rawResults, samples);
        if (testHeadBoard && status == STISTATUS_OK && samples > 0)
        {
            VI_MEASURE_TAG tag = testHeadBoard->GetNextMeasureTag();
            if (tag != VI_INVALID_MEASURE_TAG)
            {
                UINT pin = TagToPin (tag);
                UINT pinDiff = TagToPinDiff (tag);
                VI_CHANNEL_MODE mode = TagToMode (tag);
                VI_RANGES range = TagToRange (tag);
                int rawSum = 0;
                for (i = 0 ; i < samples ; i++)
                    rawSum += (short) rawResults[i];
                rawSum /= samples;
                value = ScaleFifoValue (slot, pin, pinDiff, mode, range, rawSum);
                ShadowMeasure(slot, pin, value, range, mode, samples);
                for (i = 1 ; i < samples ; i++)
                {
                    VI_MEASURE_TAG aTag = testHeadBoard->GetNextMeasureTag();
                    if (tag != aTag)
                        if (aTag == VI_INVALID_MEASURE_TAG)
                            TraceDriver ("Ovi/Vi16 Average Measure Tag Error. (Reading empty FIFO ?)");
                        else
                            TraceDriver ("Ovi/Vi16 Average Measure Tag Error. (Averaging different measure types ?)");
                }
            }
            else
            {
                TraceDriver ("Ovi/Vi16 First Average Measure Tag Error. (Reading empty FIFO ?)");
            }
        }
        if (samples == 0)
        {
            TraceDriver ("Ovi/Vi16 Reading zero sample count for average");
        }
        delete[] rawResults;
    }
    return value;
}


static void ConnectToVM (UINT slot, UINT pin, VI_CONNECTION_MODE mode, 
                         STEPREG forceRelays, STEPREG senseRelays, STEPREG controlRegister)
{
        switch (mode)
        {
        case VI_LOCAL:
            WriteRegister (slot, SENSE_RELAYS, senseRelays);
            WaituSec (400);
            WriteRegister (slot, FORCE_RELAYS, forceRelays);
            SetBits (slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC, 0x2000); // Low BandWidth
            WaituSec (400);
            WriteRegister (slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC, controlRegister);
            break;
        case VI_REMOTE:
            WriteRegister (slot, FORCE_RELAYS, forceRelays);
            WriteRegister (slot, SENSE_RELAYS, senseRelays);
            SetBits (slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC, 0x2000); // Low BandWidth
            SetBits (slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC, 0x0400); // Open VM switch
            WaituSec (400);
            ClearBits (slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC, 0x0008); // Close 0 Volt switch
            WriteRegister (slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC, controlRegister);
            break;
        case VI_VM:
            WriteRegister (slot, FORCE_RELAYS, forceRelays);
            WriteRegister (slot, SENSE_RELAYS, senseRelays);
            WriteRegister (slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC, controlRegister);
            break;
        case VI_REMOTE_HIZ:
            WriteRegister (slot, FORCE_RELAYS, forceRelays);
            SetBits (slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC, 0x2000); // Low BandWidth
            WriteRegister (slot, SENSE_RELAYS, senseRelays);
            WaituSec (400);
            WriteRegister (slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC, controlRegister);
            break;
        case VI_DISCONNECTED:
            WriteRegister (slot, FORCE_RELAYS, forceRelays);
            WriteRegister (slot, SENSE_RELAYS, senseRelays);
            WriteRegister (slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC, controlRegister);
            break;
        }
}

static void ConnectFromVM (UINT slot, UINT pin, VI_CONNECTION_MODE pastMode, 
                           STEPREG forceRelays, STEPREG senseRelays, STEPREG controlRegister)
{
        switch (pastMode)
        {
        case VI_LOCAL:
            WriteRegister (slot, FORCE_RELAYS, forceRelays);
            WaitWithSlotWrite(20, slot);
            ClearBits (slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC, 0x2400); // High BandWidth, close Kelvin
            WaitWithSlotWrite(1, slot);
            SetBits (slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC, 0x0008); // Open Zero V switch
            WaituSec (500);
            WriteRegister (slot, SENSE_RELAYS, senseRelays);
            WriteRegister (slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC, controlRegister);
            break;
        case VI_REMOTE:
            WriteRegister (slot, FORCE_RELAYS, forceRelays);
            WaitWithSlotWrite(20, slot);
            ClearBits (slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC, 0x2400); // High BandWidth, Close Kelvin
            WaitWithSlotWrite(1, slot);
            SetBits (slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC, 0x0008); // Open Zero V switch
            WaituSec (500);
            WriteRegister (slot, SENSE_RELAYS, senseRelays);
            WriteRegister (slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC, controlRegister);
            break;
        case VI_VM:
            WriteRegister (slot, FORCE_RELAYS, forceRelays);
            WriteRegister (slot, SENSE_RELAYS, senseRelays);
            WriteRegister (slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC, controlRegister);
            break;
        case VI_REMOTE_HIZ:
            WriteRegister (slot, FORCE_RELAYS, forceRelays);
            WaitWithSlotWrite(20, slot);
            ClearBits (slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC, 0x2400); // High BandWidth, Close Kelvin
            WaitWithSlotWrite(1, slot);
            SetBits (slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC, 0x0008); // Open Zero V switch
            WaituSec (500);
            WriteRegister (slot, SENSE_RELAYS, senseRelays);
            WriteRegister (slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC, controlRegister);
            break;
        case VI_DISCONNECTED:
            WriteRegister (slot, SENSE_RELAYS, senseRelays);
            WaituSec (400);
            WriteRegister (slot, FORCE_RELAYS, forceRelays);
            WriteRegister (slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC, controlRegister);
            break;
        }
}

STISTATUS ViConnect(UINT slot, UINT pin, VI_CONNECTION_MODE mode, VI_SWITCH_MODE switchMode, double hotSwitchRelayDelay)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidViPin  (slot, pin);

    if (pin != INVALIDPIN && mode <= VI_DISCONNECTED)
    {
        VI_CONNECTION_MODE pastConnection = GetShadowedConnection(slot, pin);
        STEPREG forceRelays = GetShadowedRegister(slot, FORCE_RELAYS);
        STEPREG senseRelays = GetShadowedRegister(slot, SENSE_RELAYS);
        STEPREG controlRegister = GetShadowedRegister(slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC);
        UINT pinMask = (0x0001 << pin);
        switch (mode)
        {
        case VI_LOCAL:
            forceRelays &= ~ pinMask;
            senseRelays |=   pinMask;
            controlRegister &= ~ 0x0400;
            if (ViIsOvi(slot))
                controlRegister |= 0x0008;
            ShadowRelay(slot, pin, VI_RELAY_FORCE, VI_RELAY_CLOSE);
            ShadowRelay(slot, pin, VI_RELAY_SENSE, VI_RELAY_OPEN);
            ShadowRelay(slot, pin, VI_RELAY_ANALOG_SWITCH, VI_RELAY_CLOSE);
            break;
        case VI_REMOTE:
            forceRelays &= ~ pinMask;
            senseRelays &= ~ pinMask;
            controlRegister &= ~ 0x0400;
            if (ViIsOvi(slot))
                controlRegister |= 0x0008;
            ShadowRelay(slot, pin, VI_RELAY_FORCE, VI_RELAY_CLOSE);
            ShadowRelay(slot, pin, VI_RELAY_SENSE, VI_RELAY_CLOSE);
            ShadowRelay(slot, pin, VI_RELAY_ANALOG_SWITCH, VI_RELAY_CLOSE);
            break;
        case VI_VM:
            forceRelays |=   pinMask;
            senseRelays &= ~ pinMask;
            controlRegister |=   0x0400;
            if (ViIsOvi(slot))
                controlRegister &= ~ 0x0008;
            ShadowRelay(slot, pin, VI_RELAY_FORCE, VI_RELAY_OPEN);
            ShadowRelay(slot, pin, VI_RELAY_SENSE, VI_RELAY_CLOSE);
            ShadowRelay(slot, pin, VI_RELAY_ANALOG_SWITCH, VI_RELAY_OPEN);
            break;
        case VI_REMOTE_HIZ:
            forceRelays &= ~ pinMask;
            senseRelays &= ~ pinMask;
            controlRegister |=   0x0400;
            if (ViIsOvi(slot))
                controlRegister |= 0x0008;
            ShadowRelay(slot, pin, VI_RELAY_FORCE, VI_RELAY_CLOSE);
            ShadowRelay(slot, pin, VI_RELAY_SENSE, VI_RELAY_CLOSE);
            ShadowRelay(slot, pin, VI_RELAY_ANALOG_SWITCH, VI_RELAY_OPEN);
            break;
        case VI_DISCONNECTED:
            forceRelays |=   pinMask;
            senseRelays |=   pinMask;
            controlRegister &= ~ 0x0400;
            if (ViIsOvi(slot))
                controlRegister |= 0x0008;
            ShadowRelay(slot, pin, VI_RELAY_FORCE, VI_RELAY_OPEN);
            ShadowRelay(slot, pin, VI_RELAY_SENSE, VI_RELAY_OPEN);
            ShadowRelay(slot, pin, VI_RELAY_ANALOG_SWITCH, VI_RELAY_CLOSE);
            break;
        }
        if (pastConnection == VI_VM)
            ConnectFromVM (slot, pin, mode, forceRelays, senseRelays, controlRegister);
        else if (mode == VI_VM)
            ConnectToVM (slot, pin, pastConnection, forceRelays, senseRelays, controlRegister);
        else
        {
            BOOL gatedOn = ViIsGatedOn(slot, pin);
            if (switchMode == VI_GATE_SWITCH && gatedOn)
            {
                ViGateOff(slot, pin + 1, FALSE);
                // SPR 99624
                VI_CONTROL_MODE bandWidth = GetShadowedBandWidth(slot, pin);
                if (bandWidth == VI_LOBAND)
                    ClearBits (slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC, 0x2000);
                WaituSec(200);
                if (bandWidth == VI_LOBAND)
                    SetBits (slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC, 0x2000);
                // SPR 99624
            }
            if (switchMode == VI_HOT_SWITCH && gatedOn && hotSwitchRelayDelay != 0.0 && (mode == VI_REMOTE || mode == VI_REMOTE_HIZ))
            {   // SPR 115840
                if (hotSwitchRelayDelay < 0.0)
                {
                    TraceDriver ("Negative hot switch delay time invalid, 100 us assumed.");
                    hotSwitchRelayDelay = 0.0001;
                    status = STISTATUS_ERROR;
                }
                else if (hotSwitchRelayDelay > 0.1)
                {
                    TraceDriver ("Large hot switch delay time invalid, 100 ms assumed.");
                    hotSwitchRelayDelay = 0.1;
                    status = STISTATUS_ERROR;
                }
                if (ViGetTestHeadBoard (slot)->GetShadow().GetMode(pin) == VI_MODE_CURRENT)
                {
                    WriteRegister (slot, SENSE_RELAYS, senseRelays);
                    WriteRegister (slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC, controlRegister);
                    WaituSec      ((UINT) (hotSwitchRelayDelay * 1000000.0));
                    WriteRegister (slot, FORCE_RELAYS, forceRelays);
                }
                else
                {
                    WriteRegister (slot, FORCE_RELAYS, forceRelays);
                    WaituSec      ((UINT) (hotSwitchRelayDelay * 1000000.0));
                    WriteRegister (slot, SENSE_RELAYS, senseRelays);
                    if (mode == VI_REMOTE_HIZ)
                        WaituSec  (500);
                    WriteRegister (slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC, controlRegister);
                }
            }
            else
            {   // Traditional logic
                WriteRegister (slot, FORCE_RELAYS, forceRelays);
                WriteRegister (slot, SENSE_RELAYS, senseRelays);
                WriteRegister (slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC, controlRegister);
            }
            if (switchMode == VI_GATE_SWITCH && gatedOn)
                ViGateOn(slot, pin + 1, FALSE);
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

STISTATUS ViConnectAnalog(UINT slot, UINT pin, VI_CONNECTION_MODE mode, VI_SWITCH_MODE switchMode)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidViPin  (slot, pin);

    if (pin != INVALIDPIN && mode <= VI_DISCONNECTED && pin < 2)
    {
        STEPREG abRelays = GetShadowedRegister(slot, ANALOG_BUS_RELAYS);
        STEPREG controlRegister = GetShadowedRegister(slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC);
        UINT fMask = (0x0001 << (pin*2));
        UINT sMask = (0x0002 << (pin*2));
        switch (mode)
        {
        case VI_LOCAL:
            abRelays &= ~ fMask;
            abRelays |=   sMask;
            controlRegister &= ~ 0x0400;
            if (ViIsOvi(slot))
                controlRegister |=   0x0008;
            ShadowRelay(slot, pin, VI_RELAY_ANALOG_FORCE, VI_RELAY_CLOSE);
            ShadowRelay(slot, pin, VI_RELAY_ANALOG_SENSE, VI_RELAY_OPEN);
            ShadowRelay(slot, pin, VI_RELAY_ANALOG_SWITCH, VI_RELAY_CLOSE);
            break;
        case VI_REMOTE:
            abRelays &= ~ fMask;
            abRelays &= ~ sMask;
            controlRegister &= ~ 0x0400;
            if (ViIsOvi(slot))
                controlRegister |=   0x0008;
            ShadowRelay(slot, pin, VI_RELAY_ANALOG_FORCE, VI_RELAY_CLOSE);
            ShadowRelay(slot, pin, VI_RELAY_ANALOG_SENSE, VI_RELAY_CLOSE);
            ShadowRelay(slot, pin, VI_RELAY_ANALOG_SWITCH, VI_RELAY_CLOSE);
            break;
        case VI_VM:
            abRelays |=   fMask;
            abRelays &= ~ sMask;
            controlRegister |=   0x0400;
            if (ViIsOvi(slot))
                controlRegister &= ~ 0x0008;
            ShadowRelay(slot, pin, VI_RELAY_ANALOG_FORCE, VI_RELAY_OPEN);
            ShadowRelay(slot, pin, VI_RELAY_ANALOG_SENSE, VI_RELAY_CLOSE);
            ShadowRelay(slot, pin, VI_RELAY_ANALOG_SWITCH, VI_RELAY_OPEN);
            break;
        case VI_REMOTE_HIZ:
            abRelays &= ~ fMask;
            abRelays &= ~ sMask;
            controlRegister |=   0x0400;
            if (ViIsOvi(slot))
                controlRegister |=   0x0008;
            ShadowRelay(slot, pin, VI_RELAY_ANALOG_FORCE, VI_RELAY_CLOSE);
            ShadowRelay(slot, pin, VI_RELAY_ANALOG_SENSE, VI_RELAY_CLOSE);
            ShadowRelay(slot, pin, VI_RELAY_ANALOG_SWITCH, VI_RELAY_OPEN);
            break;
        case VI_DISCONNECTED:
            abRelays |=   fMask;
            abRelays |=   sMask;
            controlRegister &= ~ 0x0400;
            if (ViIsOvi(slot))
                controlRegister |= 0x0008;
            ShadowRelay(slot, pin, VI_RELAY_ANALOG_FORCE, VI_RELAY_OPEN);
            ShadowRelay(slot, pin, VI_RELAY_ANALOG_SENSE, VI_RELAY_OPEN);
            ShadowRelay(slot, pin, VI_RELAY_ANALOG_SWITCH, VI_RELAY_CLOSE);
            break;
        }
        BOOL gatedOn = ViIsGatedOn(slot, pin);
        if (switchMode == VI_GATE_SWITCH && gatedOn)
            ViGateOff(slot, pin + 1, FALSE);
        WriteRegister (slot, ANALOG_BUS_RELAYS, abRelays);
        ShadowAnalogConnection (slot, pin, mode);
        WriteRegister (slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC, controlRegister);
        if (switchMode == VI_GATE_SWITCH && gatedOn)
            ViGateOn(slot, pin + 1, FALSE);
    }
    else if (mode != VI_DISCONNECTED)
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        status = STISTATUS_ERROR;
    }
    return status;
}

static BOOL ViDisconnectStage1(UINT* slot, UINT* pin, UINT pinCount, BOOL* gateFlags)
{
    UINT i;
    BOOL wasGatedOnWithVi16B = FALSE;
    VI_SWITCH_MODE switchMode = VI_GATE_SWITCH;
    // Stage 1 Gate off
    for (i = 0 ; i < pinCount ; i++)
    {
        gateFlags[i] = ViIsGatedOn(slot[i], pin[i]);
        StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot[i]);
        if (testHeadBoard)
            switchMode = testHeadBoard->GetShadow().GetSwitchMode (pin[i]);
        if (switchMode == VI_GATE_SWITCH && gateFlags[i])
        {
            ViGateOff(slot[i], pin[i] + 1, FALSE);
            if (ViIsVi16B(slot[i]))
                wasGatedOnWithVi16B = TRUE;
        }
    }
    return wasGatedOnWithVi16B;
}

static void ViDisconnectStage2(UINT* slotIn, UINT* pinIn, UINT pinCount)
{
    UINT i;
    // Stage 2 relays
    for (i = 0 ; i < pinCount ; i++)
    {
        UINT slot = slotIn[i];
        UINT pin  = pinIn[i];
        STEPREG forceRelays = GetShadowedRegister(slot, FORCE_RELAYS);
        STEPREG senseRelays = GetShadowedRegister(slot, SENSE_RELAYS);
        UINT pinMask = (0x0001 << pin);
        forceRelays |= pinMask;
        WriteRegister (slot, FORCE_RELAYS, forceRelays);
        ShadowRelay(slot, pin, VI_RELAY_FORCE, VI_RELAY_OPEN);
        senseRelays |= pinMask;
        WriteRegister (slot, SENSE_RELAYS, senseRelays);
        ShadowRelay(slot, pin, VI_RELAY_SENSE, VI_RELAY_OPEN);
        if (ViIsOvi(slot))
        {   // Remote Hiz
            STEPREG controlRegister = GetShadowedRegister(slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC);
            controlRegister &= ~ 0x0400;
            controlRegister |=   0x0008;
            WriteRegister (slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC, controlRegister);
        }
        if (pin < 2)
        {
            STEPREG abRelays = GetShadowedRegister(slot, ANALOG_BUS_RELAYS);
            UINT abMask  = (0x0003 << (pin * 2));
            abRelays |= abMask;
            WriteRegister (slot, ANALOG_BUS_RELAYS, abRelays);
            ShadowRelay(slot, pin, VI_RELAY_ANALOG_FORCE, VI_RELAY_OPEN);
            ShadowRelay(slot, pin, VI_RELAY_ANALOG_SENSE, VI_RELAY_OPEN);
        }
        ShadowRelay(slot, pin, VI_RELAY_ANALOG_SWITCH, VI_RELAY_CLOSE);
    }
}

static void ViDisconnectStage3(UINT* slot, UINT* pin, UINT pinCount, BOOL* gateFlags)
{
    UINT i;
    // Stage 3 Gate on
    VI_SWITCH_MODE switchMode = VI_GATE_SWITCH;
    for (i = 0 ; i < pinCount ; i++)
    {
        StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot[i]);
        if (testHeadBoard)
            switchMode = testHeadBoard->GetShadow().GetSwitchMode (pin[i]);
        if (switchMode == VI_GATE_SWITCH && gateFlags[i])
            ViGateOn(slot[i], pin[i] + 1, FALSE);
        ShadowConnection(slot[i], pin[i], VI_DISCONNECTED, VI_GATE_SWITCH);
        ShadowAnalogConnection(slot[i], pin[i], VI_DISCONNECTED);
    }
}

STISTATUS ViDisconnectP(UINT* slot, UINT* pinIn, UINT pinCount)
{
    UINT i;
    STISTATUS status = STISTATUS_OK;
    if (!slot || !pinIn || !pinCount)
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        return STISTATUS_ERROR;
    }

    UINT * pin = new UINT[pinCount];

    for (i = 0 ; i < pinCount ; i++)
        pin[i]  = ValidViPin  (slot[i], pinIn[i]);
    for (i = 0 ; i < pinCount ; i++)
        if (pin[i] == INVALIDPIN)
        {
            TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
            delete [] pin;
            return STISTATUS_ERROR;
        }

    BOOL * gateFlags = new BOOL[pinCount];
    BOOL gateDelay = ViDisconnectStage1(slot, pin, pinCount, gateFlags);
    // Stage 2 relays
//    if (gateDelay)
//        WaituSec (?);
    ViDisconnectStage2(slot, pin, pinCount);
    // Stage 3 Gate on
    if (gateDelay)
        WaituSec (800);
    ViDisconnectStage3(slot, pin, pinCount, gateFlags);
    delete [] gateFlags;
    delete [] pin;
    return status;
}

STISTATUS ViDisconnect(UINT slot, UINT pin)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidViPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        BOOL gatedOn = ViIsGatedOn(slot, pin);
        VI_SWITCH_MODE switchMode = VI_GATE_SWITCH;
        StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
        if (testHeadBoard)
            switchMode = testHeadBoard->GetShadow().GetSwitchMode (pin);
        if (switchMode == VI_GATE_SWITCH && gatedOn)
            ViGateOff(slot, pin + 1, FALSE);
        STEPREG forceRelays = GetShadowedRegister(slot, FORCE_RELAYS);
        STEPREG senseRelays = GetShadowedRegister(slot, SENSE_RELAYS);
        UINT pinMask = (0x0001 << pin);
        forceRelays |= pinMask;
        WriteRegister (slot, FORCE_RELAYS, forceRelays);
        ShadowRelay(slot, pin, VI_RELAY_FORCE, VI_RELAY_OPEN);
        senseRelays |= pinMask;
        WriteRegister (slot, SENSE_RELAYS, senseRelays);
        ShadowRelay(slot, pin, VI_RELAY_SENSE, VI_RELAY_OPEN);
        if (ViIsOvi(slot))
        {   // Remote Hiz
            STEPREG controlRegister = GetShadowedRegister(slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC);
            controlRegister &= ~ 0x0400;
            controlRegister |=   0x0008;
            WriteRegister (slot, CHANNEL_CONTROL_BASE + pin * CHANNEL_CONTROL_INC, controlRegister);
        }
        if (pin < 2)
        {
            STEPREG abRelays = GetShadowedRegister(slot, ANALOG_BUS_RELAYS);
            UINT abMask  = (0x0003 << (pin * 2));
            abRelays |= abMask;
            WriteRegister (slot, ANALOG_BUS_RELAYS, abRelays);
            ShadowRelay(slot, pin, VI_RELAY_ANALOG_FORCE, VI_RELAY_OPEN);
            ShadowRelay(slot, pin, VI_RELAY_ANALOG_SENSE, VI_RELAY_OPEN);
        }
        ShadowConnection(slot, pin, VI_DISCONNECTED, VI_GATE_SWITCH);
        ShadowAnalogConnection (slot, pin, VI_DISCONNECTED);
        ShadowRelay(slot, pin, VI_RELAY_ANALOG_SWITCH, VI_RELAY_CLOSE);
        if (switchMode == VI_GATE_SWITCH && gatedOn)
            ViGateOn(slot, pin + 1, FALSE);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS ViConnectP(UINT* slot, UINT* pinIn, UINT pinCount, VI_CONNECTION_MODE mode, VI_SWITCH_MODE switchMode)
{
    UINT i;
    STISTATUS status = STISTATUS_OK;
    if (mode == VI_DISCONNECTED)
        return ViDisconnectP(slot, pinIn, pinCount);
    if (!slot || !pinIn || !pinCount || mode > VI_VM)
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        return STISTATUS_ERROR;
    }

    for (i = 0 ; i < pinCount ; i++)
        status = ViConnect(slot[i], pinIn[i], mode, switchMode, 0.0);

/*
    UINT * pin = new UINT[pinCount];

    for (i = 0 ; i < pinCount ; i++)
        pin[i]  = ValidViPin  (slot[i], pinIn[i]);
    for (i = 0 ; i < pinCount ; i++)
        if (pin[i] == INVALIDPIN)
        {
            TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
            delete [] pin;
            return STISTATUS_ERROR;
        }
    BOOL * gateFlags = new BOOL[pinCount];
    BOOL gateDelay = ViConnectStage1(slot, pin, pinCount, switchMode, gateFlags);
    // Stage 2 Force/Sense relays
    if (switchMode == VI_GATE_SWITCH && gateDelay)
        WaituSec (GetHotSwitchDelay (slot[0], pin[0]));
    ViConnectStage2(slot, pin, pinCount, mode);
    // Stage 3 Gate on
    if (switchMode == VI_GATE_SWITCH && gateDelay)
        WaituSec (1000);     // For relay close
    ViConnectStage3(slot, pin, pinCount, mode, switchMode, gateFlags);
    delete [] gateFlags;
    delete [] pin;
*/
    return status;
}

STISTATUS ViConnectLocalGroundSense (UINT slot, VI_RELAY_COMMAND command)
{
    STISTATUS status = STISTATUS_OK;
    slot = ValidViSlot (slot);
    if (slot != INVALIDSLOT)
    {
        if (ViIsOvi(slot))
        {
            if (command == VI_RELAY_OPEN)
                SetBits  (slot, CALIBRATION_RELAYS, 0x8100);
            else
                ClearBits(slot, CALIBRATION_RELAYS, 0x8100);
        }
        else
        {
            if (command == VI_RELAY_OPEN)
                SetBits  (slot, ANALOG_BUS_RELAYS, 0x0030);
            else
                ClearBits(slot, ANALOG_BUS_RELAYS, 0x0030);
        }
        if (command == VI_RELAY_OPEN)
            ShadowGSRelays(slot, 0x0003);
        else
            ShadowGSRelays(slot, 0x0000);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS ViSetRelays(UINT slot, UINT pin, VI_RELAY_COMMAND command, VI_RELAY_SET set)
{
    if (set == VI_RELAY_OUTPUT)
    {
        ViSetRelays (slot, pin, command, VI_RELAY_FORCE);
        return ViSetRelays (slot, pin, command, VI_RELAY_SENSE);
    }
    STISTATUS status = STISTATUS_OK;
    pin  = ValidViPin  (slot, pin);

    if (pin != INVALIDPIN && set < VI_RELAY_CBITS)
    {
        STEPREG controlRegisterValue = GetShadowedRegister(slot, FORCE_RELAYS + set);
        UINT pinMask = (0x0001 << pin);
        if (command == VI_RELAY_OPEN)
            controlRegisterValue |= pinMask;
        else if (command == VI_RELAY_CLOSE)
            controlRegisterValue &= ~ pinMask;

        WriteRegister (slot, FORCE_RELAYS + set, controlRegisterValue);
        if (ViIsVi16(slot) && set == VI_RELAY_CALIBRATION)
            if (controlRegisterValue == 0xFFFF)
                SetBits(slot, ANALOG_BUS_RELAYS, 0x0040);
            else
                ClearBits(slot, ANALOG_BUS_RELAYS, 0x0040);
        ShadowRelay(slot, pin, set, command);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        status = STISTATUS_ERROR;
    }
    return status;
}


STISTATUS ViConnectAnalogBus(UINT slot, UINT pin, VI_RELAY_COMMAND command, VI_RELAY_SET set)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidViPin  (slot, pin);
    if (pin > 2)
        pin = INVALIDPIN;

    if (pin != INVALIDPIN)
    {
        STEPREG controlRegisterValue = GetShadowedRegister(slot, ANALOG_BUS_RELAYS);
        UINT pinMask = 0x0000;
        if (set == VI_RELAY_FORCE)
            pinMask = 0x0001;
        else if (set == VI_RELAY_SENSE)
            pinMask = 0x0002;
        else if (set == VI_RELAY_OUTPUT)
            pinMask = 0x0003;
        else if (set == VI_RELAY_MOD)
            pinMask = 0x0010;
        else if (set == VI_RELAY_MOD_GS)
            pinMask = 0x0020;
        else
            TraceDriver(LoadIDriverString (IDS_OVIDRIVER_TRACE26));
        if (set == VI_RELAY_FORCE || set == VI_RELAY_SENSE || set == VI_RELAY_OUTPUT)
            pinMask <<= (pin * 2);
        if (command == VI_RELAY_OPEN)
            controlRegisterValue |= pinMask;
        else if (command == VI_RELAY_CLOSE)
            controlRegisterValue &= ~ pinMask;
        controlRegisterValue &= 0x003F;

        WriteRegister (slot, ANALOG_BUS_RELAYS, controlRegisterValue);
        ShadowABRelays(slot, controlRegisterValue);
        ShadowGSRelays(slot, controlRegisterValue >> 4);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS OviSetCBits(UINT slot, UINT pin, VI_RELAY_COMMAND command)
{
    STISTATUS status = STISTATUS_OK;
    slot = ValidViSlot (slot);
    pin  = ValidOviPin (pin);

    if (pin != INVALIDPIN && slot != INVALIDSLOT && ViIsOvi(slot))
    {
        STEPREG controlRegisterValue = GetShadowedRegister(slot, CBITS);
        UINT pinMask = (0x0001 << pin);
        if (command == VI_RELAY_CLOSE)
            controlRegisterValue |= pinMask;
        else if (command == VI_RELAY_OPEN)
            controlRegisterValue &= ~ pinMask;

        WriteRegister (slot, CBITS, controlRegisterValue);
        ShadowRelay(slot, pin, VI_RELAY_CBITS, command);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE14));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS ViClearClampAlarms(UINT slot)
{
    STISTATUS status = STISTATUS_OK;
    slot = ValidViSlot (slot);
    if (slot != INVALIDSLOT)
    {
        WriteBoardControlRegister (slot, 0x0803);
        WriteBoardControlRegister (slot, 0x0003);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE15));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS ViClearTemperatureAlarms(UINT slot)
{
    STISTATUS status = STISTATUS_OK;
    slot = ValidViSlot (slot);
    if (slot != INVALIDSLOT)
    {
        WriteBoardControlRegister (slot, 0x0203);
        WriteBoardControlRegister (slot, 0x0003);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE15));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS ViClearTesterClampAlarms () 
{
//--------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------
    int slot;
    for (slot = 0 ; slot < OEM_TOTAL_SLOTS ; slot++)
        if (ViGetTestHeadBoard(slot))
            ViClearClampAlarms(slot);
    return STISTATUS_OK;
}

STISTATUS ViClearTesterTemperatureAlarms () 
{
//--------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------
    int slot;
    for (slot = 0 ; slot < OEM_TOTAL_SLOTS ; slot++)
        if (ViGetTestHeadBoard(slot))
            ViClearTemperatureAlarms(slot);
    return STISTATUS_OK;
}

static void ShadowAllClampAlarms(UINT slot, UINT offset, STEPREG alarmRegister)
{
    int i;
    int numberOfPins = ViChannelCount(slot);
    for (i = 0 ; i < numberOfPins ; i++)
    {
        STEPREG alarmMask = 0x0003 << (i * 2);
        alarmMask &= alarmRegister;
        alarmMask >>= (i * 2);
        UINT pin = i;
        if (offset == ALARM_REGISTER2)
            pin += 8;
        ShadowClampAlarms(slot, pin, (VI_ALARM_STATE) alarmMask);
    }
}

static void ShadowAllTemperatureAlarms(UINT slot, STEPREG alarmRegister)
{
    int i;
    int numberOfPins = ViChannelCount(slot);
    for (i = 0 ; i < numberOfPins ; i++)
    {
        STEPREG alarmMask = 0x0001 << i;
        alarmMask &= alarmRegister;
        alarmMask >>= i;
        ShadowTemperatureAlarms(slot, i, alarmMask);
    }
}

VI_ALARM_STATE ViClampAlarms(UINT slot, UINT pin)
{
    pin  = ValidViPin  (slot, pin);
    VI_ALARM_STATE alarm = VI_ALARM_NONE;
    if (pin != INVALIDPIN)
    {
        STEPREG alarmRegisterValue = 0;
        UINT offset = ALARM_REGISTER;
        if (pin > 7)
        {
            pin -= 8;
            offset = ALARM_REGISTER2;
        }
        ReadRegister (slot, offset, &alarmRegisterValue);
        ShadowAllClampAlarms (slot, offset, alarmRegisterValue);
        STEPREG alarmMask = 3 << (pin * 2);
        alarmMask &= alarmRegisterValue;
        alarmMask >>= (pin * 2);
        alarm = (VI_ALARM_STATE)alarmMask;
    }
    else
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE15));
    return alarm;
}

BOOL ViAnyClampAlarms(UINT slot)
{
    slot = ValidViSlot (slot);
    BOOL alarm = VI_ALARM_NONE;
    if (slot != INVALIDSLOT)
    {
        STEPREG alarmRegisterValue = 0;
        ReadRegister (slot, ALARM_REGISTER, &alarmRegisterValue);
        if (alarmRegisterValue != 0)
            alarm = TRUE;
        if (ViIsVi16(slot))
        {
            ReadRegister (slot, ALARM_REGISTER2, &alarmRegisterValue);
            if (alarmRegisterValue != 0)
                alarm = TRUE;
        }
    }
    else
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE15));
    return alarm;
}

BOOL ViAnyTesterClampAlarms() 
{
//--------------------------------------------------------------------------------
// Restore all channels state from hardware.
//--------------------------------------------------------------------------------
    int slot;
    BOOL alarm = FALSE;
    for (slot = 0 ; slot < OEM_TOTAL_SLOTS ; slot++)
        if (ViGetTestHeadBoard(slot))
            alarm |= ViAnyClampAlarms(slot);
    return alarm;
}

BOOL ViTemperatureAlarms(UINT slot, UINT pin)
{
    pin  = ValidViPin  (slot, pin);
    BOOL tempAlarm = FALSE;
    if (pin != INVALIDPIN)
    {
        STEPREG alarmRegisterValue = 0;
        ReadRegister (slot, TEMPERATURE_REGISTER, &alarmRegisterValue);
        ShadowAllTemperatureAlarms (slot, alarmRegisterValue);
        UINT tempMask  = 1 <<  pin;
        tempMask &= alarmRegisterValue;
        tempMask >>= pin;
        tempAlarm = tempMask;
    }
    else
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE15));
    return tempAlarm;
}

BOOL ViAnyTemperatureAlarms(UINT slot)
{
    slot = ValidViSlot (slot);
    BOOL tempAlarm = FALSE;
    if (slot != INVALIDSLOT)
    {
        STEPREG alarmRegisterValue = 0;
        ReadRegister (slot, TEMPERATURE_REGISTER, &alarmRegisterValue);
        ShadowAllTemperatureAlarms (slot, alarmRegisterValue);
        if (alarmRegisterValue != 0)
            tempAlarm = TRUE;
    }
    else
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE15));
    return tempAlarm;
}

BOOL ViAnyTesterTemperatureAlarms() 
{
//--------------------------------------------------------------------------------
// Restore all channels state from hardware.
//--------------------------------------------------------------------------------
    int slot;
    BOOL alarm = FALSE;
    for (slot = 0 ; slot < OEM_TOTAL_SLOTS ; slot++)
        if (ViGetTestHeadBoard(slot))
            alarm |= ViAnyTemperatureAlarms(slot);
    return alarm;
}

STISTATUS ViSetVi16BExtended (UINT slot, BOOL extended)
{
    slot = ValidViSlot(slot);
    char message[256];

    if (slot != INVALIDSLOT && ViIsVi16B(slot))
    {
        if (IsAnyChannelGatedOn (slot))
        {
            sprintf (message, "Extended mode (slot %d) cannot be changed while any channel is gated on.", slot);
            TraceDriver (message);
            return STISTATUS_ERROR;
        }
        if (extended)
            SetBits   (slot, VI_CONTROL_STATUS, 0x0020);
        else
            ClearBits (slot, VI_CONTROL_STATUS, 0x0020);
        FixExtendedMeasureRangesInNormalMode (slot, extended);
        ShadowVi16BExtended (slot, extended);
        return STISTATUS_OK;
    }
    else if (extended)
    {
        sprintf (message, "Extended mode only available on Vi16B type board (slot %d).", slot);
        TraceDriver (message);
        ShadowVi16BExtended (slot, FALSE);
        return STISTATUS_ERROR;
    }
    return STISTATUS_OK;
}

STISTATUS ViAssignUForceCalPoints( UINT slot, UINT pin, VI_RANGES range, const Plot2D &pnts )
{
    pin = ValidViPin( slot, pin );

    if ( pin != INVALIDPIN )
    {
        StiViCalibration* calibration = GetCalibration( slot );

        if ( calibration )
            calibration->AssignUForcePoints( pin, range, pnts );

        return STISTATUS_OK;
    }
    else
    {
        TraceDriver( LoadIDriverString(IDS_OVIDRIVER_TRACE16) );
        return STISTATUS_ERROR;
    }
}

STISTATUS ViAssignUMeasureCalPoints( UINT slot, UINT pin, VI_RANGES range, const Plot2D &pnts )
{
    pin = ValidViPin( slot, pin );

    if ( pin != INVALIDPIN )
    {
        StiViCalibration* calibration = GetCalibration( slot );

        if ( calibration )
            calibration->AssignUMeasurePoints( pin, range, pnts );

        return STISTATUS_OK;
    }
    else
    {
        TraceDriver( LoadIDriverString(IDS_OVIDRIVER_TRACE16) );
        return STISTATUS_ERROR;
    }
}

STISTATUS ViSetVCalMode( UINT slot, VI_CAL_MODE mode )
{
    StiViCalibration* calibration = GetCalibration( slot );

    if ( calibration ) {
        calibration->SetVCalMode( mode );
        return STISTATUS_OK;
    }

    return STISTATUS_ERROR;
}

STISTATUS ViGetVCalMode( UINT slot, VI_CAL_MODE &mode )
{
    StiViCalibration* calibration = GetCalibration( slot );

    if ( calibration ) {
        mode = calibration->GetVCalMode();
        return STISTATUS_OK;
    }

    return STISTATUS_ERROR;
}

STISTATUS ViSetVCalPnts( UINT slot, const DoubleArr &p )
{
    StiViCalibration* calibration = GetCalibration( slot );

    if ( calibration ) {
        calibration->SetVCalPnts( p );
        return STISTATUS_OK;
    }

    return STISTATUS_ERROR;
}

STISTATUS ViGetVCalPnts( UINT slot, DoubleArr &p )
{
    StiViCalibration* calibration = GetCalibration( slot );

    if ( calibration ) {
        p = calibration->GetVCalPnts();
        return STISTATUS_OK;
    }

    return STISTATUS_ERROR;
}

STISTATUS ViSetForceGain (UINT slot, UINT pin, VI_RANGES range, double gain)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidViPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        StiViCalibration* calibration = GetCalibration(slot);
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

STISTATUS ViSetForceOffset (UINT slot, UINT pin, VI_RANGES range, double offset)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidViPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        StiViCalibration* calibration = GetCalibration(slot);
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

STISTATUS ViSetMeasureGain (UINT slot, UINT pin, VI_RANGES range, double gain)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidViPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        StiViCalibration* calibration = GetCalibration(slot);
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

STISTATUS ViSetMeasureOffset (UINT slot, UINT pin, VI_RANGES range, double offset)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidViPin  (slot, pin);

    if (pin != INVALIDPIN)
    {
        StiViCalibration* calibration = GetCalibration(slot);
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

STISTATUS ViSetDifferentialGain (UINT slot, UINT pin1, UINT pin2, VI_RANGES range, double gain)
{
    STISTATUS status = STISTATUS_OK;
    pin1  = ValidViPin  (slot, pin1);
    pin2  = ValidViPin  (slot, pin2);

    if (pin1 != INVALIDPIN && pin2 != INVALIDPIN)
    {
        StiViCalibration* calibration = GetCalibration(slot);
        if (calibration)
            calibration->SetDifferentialGain (pin1, pin2, range, gain);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE18));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS ViSetDifferentialOffset (UINT slot, UINT pin1, UINT pin2, VI_RANGES range, double offset)
{
    STISTATUS status = STISTATUS_OK;
    pin1  = ValidViPin  (slot, pin1);
    pin2  = ValidViPin  (slot, pin2);

    if (pin1 != INVALIDPIN && pin2 != INVALIDPIN)
    {
        StiViCalibration* calibration = GetCalibration(slot);
        if (calibration)
            calibration->SetDifferentialOffset (pin1, pin2, range, offset);
    }
    else
    {
        TraceDriver (LoadIDriverString (IDS_OVIDRIVER_TRACE19));
        status = STISTATUS_ERROR;
    }
    return status;
}

STISTATUS ViGetRange (UINT slot, UINT pin, VI_RANGES* range)
{
    STISTATUS status = STISTATUS_ERROR;
    if (range) {
        *range = VI_RANGE_0V;
        pin  = ValidViPin  (slot, pin);

        if (pin != INVALIDPIN) {
            StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
            if (testHeadBoard) {
                *range = testHeadBoard->GetShadow().GetRange (pin);
                status = STISTATUS_OK;
            }
        }
    }
    
    return status;
}

static const ViChannelState& GetChannelHsState (UINT slot, UINT channel)
{
    StiViBoard* board = ViGetTestHeadBoard(slot);
    return board->GetShadow().GetChannel(channel);
}

static BOOL PowerUp (UINT slot, UINT channel, const ViChannelState& storedState)
{
    const ViChannelState& hardwareState = GetChannelHsState(slot, channel);
    BOOL powerUp = TRUE;
    if (storedState.m_connection == VI_DISCONNECTED && hardwareState.m_connection != VI_DISCONNECTED)
        powerUp = FALSE;
    if (! storedState.m_gated && hardwareState.m_gated)
        powerUp = FALSE;
    return powerUp;
}

static void GoToConnect (UINT slot, UINT pin, const ViChannelState& storedState)
{
    const ViChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.m_vi16BExtended != hardwareState.m_vi16BExtended)
        ViSetVi16BExtended(slot, storedState.m_vi16BExtended);
    if (storedState.m_connection == VI_DISCONNECTED)
    {   // if the connection and analog connection are different, 
        // then the disconnected on must go first due to shared relays.
        if (storedState.m_connection != hardwareState.m_connection)
            ViConnect(slot, pin + 1, storedState.m_connection, VI_GATE_SWITCH, 0.0);
        if (storedState.m_analogConnection != hardwareState.m_analogConnection)
            ViConnectAnalog(slot, pin + 1, storedState.m_analogConnection, VI_GATE_SWITCH);
    }
    else
    {
        if (storedState.m_analogConnection != hardwareState.m_analogConnection)
            ViConnectAnalog(slot, pin + 1, storedState.m_analogConnection, VI_GATE_SWITCH);
        if (storedState.m_connection != hardwareState.m_connection)
            ViConnect(slot, pin + 1, storedState.m_connection, VI_GATE_SWITCH, 0.0);
    }
}

static void GoToGate (UINT slot, UINT pin, const ViChannelState& storedState)
{
    const ViChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.m_gated != hardwareState.m_gated)
        if (storedState.m_gated)
            ViGateOff (slot, pin + 1, FALSE);
        else
            ViGateOn  (slot, pin + 1, FALSE);
}

static void GoToRelays (UINT slot, UINT pin, const ViChannelState& storedState)
{
    const ViChannelState& hardwareState = GetChannelHsState(slot, pin);
//    if (storedState.m_relays[VI_RELAY_FORCE] != hardwareState.m_relays[VI_RELAY_FORCE])
//        ViSetRelays(slot, pin + 1, storedState.m_relays[VI_RELAY_FORCE], VI_RELAY_FORCE);
//    if (storedState.m_relays[VI_RELAY_SENSE] != hardwareState.m_relays[VI_RELAY_SENSE])
//        ViSetRelays(slot, pin + 1, storedState.m_relays[VI_RELAY_SENSE], VI_RELAY_SENSE);
    if (storedState.m_relays[VI_RELAY_CALIBRATION] != hardwareState.m_relays[VI_RELAY_CALIBRATION])
        ViSetRelays(slot, pin + 1, storedState.m_relays[VI_RELAY_CALIBRATION], VI_RELAY_CALIBRATION);
    if (ViIsOvi(slot))
        if (storedState.m_relays[VI_RELAY_CBITS] != hardwareState.m_relays[VI_RELAY_CBITS])
            OviSetCBits(slot, pin + 1, storedState.m_relays[VI_RELAY_CBITS]);
    if (storedState.m_localGroundSense != hardwareState.m_localGroundSense)
        ViConnectLocalGroundSense (slot, storedState.m_localGroundSense);
}

static void GoToForce (UINT slot, UINT pin, const ViChannelState& storedState)
{
    const ViChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.m_mode == VI_MODE_CURRENT)
    {
        if (IsStateChanged(slot, pin, storedState.m_mode, storedState.m_clampADac, storedState.m_clampBDac, storedState.m_range, storedState.m_measureRange, storedState.m_bandWidth) ||
            storedState.m_forceDac != hardwareState.m_forceDac)
            ViSetCurrent(slot, pin + 1, storedState.m_forceDac, storedState.m_clampADac, storedState.m_clampBDac, storedState.m_range, storedState.m_measureRange, storedState.m_bandWidth);
    }
    else
    {
        if (IsStateChanged(slot, pin, storedState.m_mode, storedState.m_clampADac, storedState.m_clampBDac, storedState.m_range, storedState.m_clampRange, storedState.m_bandWidth) ||
            storedState.m_forceDac != hardwareState.m_forceDac)
            ViSetVoltage(slot, pin + 1, storedState.m_forceDac, storedState.m_clampADac, storedState.m_clampBDac, storedState.m_range, storedState.m_clampRange, storedState.m_bandWidth);
    }
}

static void GoToSetMeasure (UINT slot, UINT pin, const ViChannelState& storedState)
{
    const ViChannelState& hardwareState = GetChannelHsState(slot, pin);
    if (storedState.m_measureMode       != hardwareState.m_measureMode || 
        storedState.m_measureRange      != hardwareState.m_measureRange)
    {
        ViSetMeasure (slot, pin + 1, storedState.m_measureMode, storedState.m_measureRange, FALSE);
    }
}


STISTATUS ViGotoStoredState (UINT slot, UINT pin, const ViChannelState& storedState)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidViPin  (slot, pin);
    if (pin != INVALIDPIN)
    {
        if (PowerUp(slot, pin, storedState))
        {   // Turning things on.
            GoToConnect   (slot, pin, storedState);
            GoToRelays    (slot, pin, storedState);
            GoToGate      (slot, pin, storedState);
            GoToForce     (slot, pin, storedState);
            GoToSetMeasure(slot, pin, storedState);
//          GoToMeasureSetup(slot, pin, storedState);
        }
        else
        {   // Turning things off.
            GoToSetMeasure(slot, pin, storedState);
//          GoToMeasureSetup(slot, pin, storedState);
            GoToForce     (slot, pin, storedState);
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

static void SetTestState (UINT slot, UINT pin, ViChannelState* testState)
{
    StiViBoard* board = ViGetTestHeadBoard(slot);
    if (board)
        board->ModShadow().SetTestState (pin, testState);
}

STISTATUS ViTestAndUpdateState (UINT slot, UINT pin, ViChannelState& testState)
{
    STISTATUS status = STISTATUS_OK;
    pin  = ValidViPin  (slot, pin);
    if (pin != INVALIDPIN)
    {
        SuppressRegisterIO (TRUE);
        SetTestState (slot, pin, &testState);
        VI_CONNECTION_MODE amode = testState.m_analogConnection;
        if (testState.m_connection == VI_DISCONNECTED)
        {   // if the connection and analog connection are different, 
            // then the disconnected on must go first due to shared relays.
            ViConnect       (slot, pin + 1, testState.m_connection, VI_HOT_SWITCH, 0.0);
            ViConnectAnalog (slot, pin + 1, amode, VI_HOT_SWITCH);
        }
        else
        { 
            ViConnectAnalog (slot, pin + 1, amode, VI_HOT_SWITCH);
            ViConnect       (slot, pin + 1, testState.m_connection, VI_HOT_SWITCH, 0.0);
        }
        ViSetVi16BExtended (slot, testState.m_vi16BExtended);
//        GoToRelays    (slot, pin, storedState);
//        GoToGate      (slot, pin, storedState);
        ViGetTestHeadBoard(slot)->ModShadow().SwitchModeIndex(pin);
        ViGetTestHeadBoard(slot)->ModShadow().SwitchMeasureModeIndex(pin);
        // SetCurrent forces voltage measure mode, need to cache settings and reset after SetCurrent.
        VI_CHANNEL_MODE measureMode = testState.m_measureMode;
        VI_RANGES measureRange = testState.m_measureRange;
        if (testState.m_mode == VI_MODE_CURRENT)
            ViSetCurrent(slot, pin + 1, testState.m_forceDac, testState.m_clampADac, testState.m_clampBDac, testState.m_range, testState.m_measureRange, testState.m_bandWidth);
        else
            ViSetVoltage(slot, pin + 1, testState.m_forceDac, testState.m_clampADac, testState.m_clampBDac, testState.m_range, testState.m_clampRange,   testState.m_bandWidth);
        ViSetMeasure (slot, pin + 1, measureMode, measureRange);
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
//used for UTL 
STISTATUS ViClearFifo(UINT slot)
{
	StiViBoard* testHeadBoard = ViGetTestHeadBoard (slot);
  
	testHeadBoard->ResetMeasureTags();
	testHeadBoard->ResetFifoQueue  ();
	testHeadBoard->ShadowClearReadCount ();
	WriteBoardControlRegister (slot, 0x3003); // Reset FIFO.
	WaituSec (25); //the Fifo data sheet specifies a 12us setup and 12us recovery time SPR138006
    return STISTATUS_OK;
}


