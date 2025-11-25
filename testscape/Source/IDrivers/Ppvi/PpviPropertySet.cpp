//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Flash information.
// Used by boxed and test head boards.
//---------------------------------------------------------------------------

#include "StdAfx.h"
#include "StiException.h"
#include "PpviPropertySet.h"
#include "PpviBoard.h"
#include "PpviIDriver.h"
#include "../StepBusIo.h"
//#include "StringTranslate.h"

#define PUNITS_FORCE        1
#define PUNITS_CLAMP        2
#define PUNITS_MEASURE      3
#define PUNITS_MEASURE_I    4
#define PUNITS_MEASURE_V    5
#define PUNITS_PERIOD       6
#define PUNITS_TEMPERATURE  8
#define PUNITS_BANDW        9
#define PVALID_FORCE        1
#define PVALID_CLAMP        2
#define PRANGE_FORCE        1
#define PRANGE_CLAMP        2
#define STEXT_CHANNEL_MODE  1
#define STEXT_MEASURE_MODE  2
#define STEXT_MEASURE_SMODE 3
#define STEXT_SWITCH_MODE   4
#define STEXT_MEASURE_RANGE 5
#define STEXT_VOLTAGE_MEASURE_RANGE 6
#define STEXT_CURRENT_MEASURE_RANGE 7
#define STEXT_CLAMP_RANGE   8
#define STEXT_FORCE_RANGE   9
#define STEXT_CONNECTION   10
#define STEXT_GATEOFF_MODE 11
#define STEXT_GATE_COMMAND 12
#define STEXT_SYNCBUS_LINE 13
#define STEXT_GATE         14
#define STEXT_MODULATION   15
#define STEXT_MOD_SOURCE   16
#define STEXT_MEASURE_CONNECTION 17
#define STEXT_RAIL         18

static PpviChannelState* stateProto = NULL;  // Only used for compiler prototype.

static CXPropertyInfo propertyTable [] = 
{// Name                type                 editable setable   text                units          valid          range         classification    sharedResource       offset
    "Mode",             CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_CHANNEL_MODE, 0,             0,             0,            1,                      0x0,           HS_STRUCT_OFFSET (m_mode)
    "Force",            CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,                  PUNITS_FORCE,  PVALID_FORCE,  PRANGE_FORCE, 1,                      0x0,           HS_STRUCT_OFFSET (m_forceDac)
    "Range",            CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_FORCE_RANGE,  0,             PVALID_FORCE,  0,            1,                      0x0,           HS_STRUCT_OFFSET (m_range)
    "Clamp Max",        CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,                  PUNITS_CLAMP,  PVALID_CLAMP,  PRANGE_CLAMP, 1,                      0x0,           HS_STRUCT_OFFSET (m_clampHiDac)
    "Clamp Min",        CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,                  PUNITS_CLAMP,  PVALID_CLAMP,  PRANGE_CLAMP, 1,                      0x0,           HS_STRUCT_OFFSET (m_clampLoDac)
    "Clamp Range",      CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_CLAMP_RANGE,  0,             PVALID_CLAMP,  0,            1,                      0x0,           HS_STRUCT_OFFSET (m_clampRange)
    "Band Width",       CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,                  PUNITS_BANDW,  0,             0,            1,                      0x0,           HS_STRUCT_OFFSET (m_bandWidth)
    "Amp Meter Comp",   CX_PROPERTY_TYPE_BOOL,  FALSE,  FALSE,  0,                  0,             0,             0,            2,                      0x0,           HS_STRUCT_OFFSET (m_ampMeterCompensation)
    
    "Gate",             CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_GATE_COMMAND, 0,             0,             0,            1,                      0x0,           HS_STRUCT_OFFSET (m_gateCommand)
    "Gate State",       CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_GATE,         0,             0,             0,            2,                      0x0,           HS_STRUCT_OFFSET (m_gated)
    "Gate Off Mode",    CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_GATEOFF_MODE, 0,             0,             0,            2,                      0x0,           HS_STRUCT_OFFSET (m_gateOffMode)
                                                                                                                                                 
    "Connection",       CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_CONNECTION,   0,             0,             0,            1,                      0x0,           HS_STRUCT_OFFSET (m_connection)
    "Measure Sense Connection", CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_MEASURE_CONNECTION,   0, 0,         0,            1,                      0x0,           HS_STRUCT_OFFSET (m_measureSenseConnected)
    "Switch Mode",      CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_SWITCH_MODE,  0,             0,             0,            2,                      0x0,           HS_STRUCT_OFFSET (m_switchMode)
                                                                                                                                                 
    "Measure Mode",     CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_MEASURE_MODE, 0,             0,             0,            1,                      0x0,           HS_STRUCT_OFFSET (m_measureMode)
    "Measure Setup",    CX_PROPERTY_TYPE_BOOL,  FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,           HS_STRUCT_OFFSET (m_measureIsSetup)
    "Measure Trigger",  CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_MEASURE_SMODE,0,             0,             0,            1,                      0x0,           HS_STRUCT_OFFSET (m_measureSetupMode)
    "SyncBus Line",     CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_SYNCBUS_LINE, 0,             0,             0,            1,                      0x0,           HS_STRUCT_OFFSET (m_measureSyncbusLine)
    "Voltage Measure Range", CX_PROPERTY_TYPE_ENUM, TRUE,TRUE,  STEXT_VOLTAGE_MEASURE_RANGE,0,     0,             0,            1,                      0x0,           HS_STRUCT_OFFSET (m_measureRange)
    "Current Measure Range", CX_PROPERTY_TYPE_ENUM,FALSE,TRUE,  STEXT_CURRENT_MEASURE_RANGE,0,     0,             0,            1,                      0x0,           HS_STRUCT_OFFSET (m_currentMeasureRange)
    "Measure Samples",  CX_PROPERTY_TYPE_INT32,  TRUE,   TRUE,  0,                  0,             0,             0,            1,                      0x0,           HS_STRUCT_OFFSET (m_measureSamples)
    "Measure Period",   CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,                  PUNITS_PERIOD, 0,             0,            1,                      0x0,           HS_STRUCT_OFFSET (m_measurePeriod)
                                                                                                                                                 
    "Measured Mode",    CX_PROPERTY_TYPE_ENUM,  FALSE,  FALSE,  STEXT_CHANNEL_MODE, 0,             0,             0,            2,                      0x0,           HS_STRUCT_OFFSET (m_lastMeasureMode)
    "Measured",         CX_PROPERTY_TYPE_DOUBLE,FALSE,  FALSE,  0,                  PUNITS_MEASURE,0,             0,            2,                      0x0,           HS_STRUCT_OFFSET (m_lastMeasure)
    "Measured Current", CX_PROPERTY_TYPE_DOUBLE,FALSE,  FALSE,  0,                  PUNITS_MEASURE_I,0,           0,            1,                      0x0,           HS_STRUCT_OFFSET (m_lastCurrentMeasure)
    "Measured Voltage", CX_PROPERTY_TYPE_DOUBLE,FALSE,  FALSE,  0,                  PUNITS_MEASURE_V,0,           0,            1,                      0x0,           HS_STRUCT_OFFSET (m_lastVoltageMeasure)
    "Measured Range",   CX_PROPERTY_TYPE_ENUM,  FALSE,  FALSE,  STEXT_MEASURE_RANGE,0,             0,             0,            2,                      0x0,           HS_STRUCT_OFFSET (m_lastMeasureRange)
    "Measured Samples", CX_PROPERTY_TYPE_INT32, FALSE,  FALSE,  0,                  0,             0,             0,            2,                      0x0,           HS_STRUCT_OFFSET (m_averageCount)
    "Measured Period",  CX_PROPERTY_TYPE_DOUBLE,FALSE,  FALSE,  0,                  PUNITS_PERIOD, 0,             0,            2,                      0x0,           HS_STRUCT_OFFSET (m_lastMeasurePeriod)
                                                                                                                                                 
    "Force Relay",      CX_PROPERTY_TYPE_RELAY_OC,FALSE, TRUE,  0,                  0,             0,             0,            1,                      0x0,           HS_STRUCT_OFFSET (m_relays[PPVI_RELAY_FORCE])
    "Sense Relay",      CX_PROPERTY_TYPE_RELAY_OC,FALSE, TRUE,  0,                  0,             0,             0,            1,                      0x0,           HS_STRUCT_OFFSET (m_relays[PPVI_RELAY_SENSE])
    "Measure Sense Relay", CX_PROPERTY_TYPE_RELAY_OC,FALSE, TRUE, 0,                0,             0,             0,            1,                      0x0,           HS_STRUCT_OFFSET (m_relays[PPVI_RELAY_MEASURE_SENSE])
    "HS to MS Relay",   CX_PROPERTY_TYPE_RELAY_OC,FALSE, TRUE,  0,                  0,             0,             0,            1,                      0x0,           HS_STRUCT_OFFSET (m_relays[PPVI_RELAY_HS_TO_MS])
    "VM Relay",         CX_PROPERTY_TYPE_RELAY_OC,FALSE, TRUE,  0,                  0,             0,             0,            1,                      0x0,           HS_STRUCT_OFFSET (m_relays[PPVI_RELAY_HF_TO_HS])
    "Calibration Relay",CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                      0x0,           HS_STRUCT_OFFSET (m_relays[PPVI_RELAY_CALIBRATION])
    "Local Ground Sense",CX_PROPERTY_TYPE_RELAY_OC, TRUE,TRUE,  0,                  0,             0,             0,            1,                      0x3,           HS_STRUCT_OFFSET (m_localGroundSense)
                                                                                                                                                 
    "Pulse Period",     CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,                  PUNITS_PERIOD, 0,             0,            1,                      0x0,           HS_STRUCT_OFFSET (m_pulsePeriod)
    "Max On Time",      CX_PROPERTY_TYPE_DOUBLE,FALSE,   TRUE,  0,                  PUNITS_PERIOD, 0,             0,            1,                      0x0,           HS_STRUCT_OFFSET (m_maxPulsePeriod)
                                                                                                                                                 
    "Modulation",       CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_MODULATION,   0,             0,             0,            2,                      0x0,           HS_STRUCT_OFFSET (m_modulation)
    "Modulation Source",CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_MOD_SOURCE,   0,             0,             0,            2,                      0x0,           HS_STRUCT_OFFSET (m_modulationSource)

    "Positive Rail",    CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_RAIL,         0,             0,             0,            1,                      0x0,           HS_STRUCT_OFFSET (m_posRail)
    "Negative Rail",    CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_RAIL,         0,             0,             0,            1,                      0x0,           HS_STRUCT_OFFSET (m_negRail)

    "Clamp Alarm Plus", CX_PROPERTY_TYPE_BOOL,  FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,           HS_STRUCT_OFFSET (m_clampAlarmPlus)
    "Clamp Alarm Minus",CX_PROPERTY_TYPE_BOOL,  FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,           HS_STRUCT_OFFSET (m_clampAlarmMinus)
    "Gate Alarm",       CX_PROPERTY_TYPE_BOOL,  FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,           HS_STRUCT_OFFSET (m_gateAlarm)
    "Duty Alarm",       CX_PROPERTY_TYPE_BOOL,  FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,           HS_STRUCT_OFFSET (m_dutyAlarm)
    "High Power On",    CX_PROPERTY_TYPE_BOOL,  FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,           HS_STRUCT_OFFSET (m_highPowerOn)
    "Board Temperature",CX_PROPERTY_TYPE_DOUBLE,FALSE,  FALSE,  0,                  PUNITS_TEMPERATURE, 0,        0,            1,                      0x0,           HS_STRUCT_OFFSET (m_boardTemperature[0])
    "Board Top Temperature",CX_PROPERTY_TYPE_DOUBLE,FALSE, FALSE, 0,                PUNITS_TEMPERATURE, 0,        0,            1,                      0x0,           HS_STRUCT_OFFSET (m_boardTemperature[1])
    "Board Bottom Temperature",CX_PROPERTY_TYPE_DOUBLE,FALSE, FALSE, 0,             PUNITS_TEMPERATURE, 0,        0,            1,                      0x0,           HS_STRUCT_OFFSET (m_boardTemperature[2])
    "FIFO Count"       ,CX_PROPERTY_TYPE_INT32 ,FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,           HS_STRUCT_OFFSET (m_FIFOCount)
    ""
};

static CXOperationInfo operationTable [] = 
{// Name                type                        Data size
    "Initialize",       CX_OPERATION_TYPE_NULL,     0,  FALSE,  
    "Update Alarms",    CX_OPERATION_TYPE_NULL,     0,  FALSE,
    "Measure",          CX_OPERATION_TYPE_DOUBLE,   8,  TRUE,
    "Measure Averaged", CX_OPERATION_TYPE_DOUBLE,   8,  FALSE,
    "Read",             CX_OPERATION_TYPE_DOUBLE,   8,  TRUE,
    "Read Averaged",    CX_OPERATION_TYPE_DOUBLE,   8,  FALSE,
    "Pulse Ready",      CX_OPERATION_TYPE_NULL,     0,  FALSE,
    "Create Pulse",     CX_OPERATION_TYPE_NULL,     0,  FALSE,
    ""
};

static const char* gateStrings[] =
{
    "On",
    "Off",
    NULL
};

static const char* measureSenseStrings[] =
{
    "Disconnected",
    "Connected",
    NULL
};

static const char* railStrings[] =
{
    "40 V",
    "100 V",
    NULL
};

static const char* switchModeStrings[] =
{
    "Gate",
    "Hot",
    NULL
};

static const char* measureModeStrings[] =
{
    "Internal",
    "Async Trigger",
    "Sync",
    NULL
};

static const char* gateOffModeStrings[] =
{
    "High Z",
    "Low Z",
    "Default",
    NULL
};

static const char* gateCommandStrings[] =
{
    "On",
    "Off Low Z",
    "Off High Z",
    NULL
};

static const char* channelModeStrings[] =
{
    "Voltage",
    "Current",
    "Differential",
    "V Meter LS",
    "V Meter HS",
    "Positive Rail",
    "Negative Rail",
    NULL
};

static const char* modulationStrings[] =
{
    "100 V Normal",
    "100 V Inverted",
    "10 V Normal",
    "10 V Inverted",
    NULL
};

static const char* modulationSourceStrings[] =
{
    "DUT",
    "Analog 3-4",
    "Disconnected",
    NULL
};

static const char* connectionStrings[] =
{
    "Local",
    "Remote",
    "VM",
    "Disconnected",
    NULL
};

static const char* syncbusStrings[] =
{
    "Line 1",
    "Line 2",
    "Line 3",
    "Line 4",
    "Line 5",
    "Line 6",
    "Line 7",
    "Line 8",
    "Disabled",
    NULL
};

static const char* rangeStrings[] =
{
    "100 V",
    "X50 Mod Pos",
    "X50 Mod Neg",
    "X5 Mod Pos",
    "X5 Mod Neg",
    "50 V",
    "25 V",
    "10 V",
    "5 V",
    "2.5 V",
    "10 A",
    "500 mA",
    "50 mA",
    "5 mA",
    "500 uA",
    "50 uA",
    "5 uA",
    "Auto",     // If you see this, then there is an error in the driver.
    "No Change",// If you see this, then there is an error in the driver.
    NULL
};

int PpviPropertySet::ForceModeList (char* text)
{
    char* place = text;
    int i;
    for (i = 0 ; i < 2 ; i++)
    {
        strcpy (place, channelModeStrings[i]);
        place += strlen (channelModeStrings[i]);
        *place++ = '\n';
    }
    *place = '\0';
    return 2;
}

int PpviPropertySet::ForceRangeList(char* text)
{
    if (m_channelCount == 0)
        return WholeList (text, rangeStrings);
    char* place = text;
    int i;
    BOOL validRange;
    int count = 0;
    int iStart = 0;
    int iEnd = PPVI_RANGE_MAX;

    for (i = iStart ; i < iEnd ; i++)
    {
        validRange = FALSE;
        if (m_editState.m_mode == PPVI_MODE_CURRENT)
            validRange = PpviIsIRangeValid (m_slots[0], (PPVI_RANGES) i);
        else
            validRange = PpviIsVRangeValidNoMod (m_slots[0], (PPVI_RANGES) i);
        if (validRange)
        {
            strcpy (place, rangeStrings[i]);
            place += strlen (rangeStrings[i]);
            *place++ = '\n';
            count++;
        }
    }
    *place = '\0';
    return count;
}

int PpviPropertySet::ClampRangeList(char* text)
{
    if (m_channelCount == 0)
        return WholeList (text, rangeStrings);
    char* place = text;
    int i;
    int count = 0;
    BOOL validRange;
    int iStart = 0;
    int iEnd = PPVI_RANGE_MAX;

    for (i = iStart ; i < iEnd ; i++)
    {
        validRange = FALSE;
        if (m_editState.m_mode != PPVI_MODE_CURRENT)
            validRange = PpviIsCIRangeValid(m_slots[0], (PPVI_RANGES) i);
        else
            validRange = PpviIsCVRangeValid(m_slots[0], (PPVI_RANGES) i);
        if (validRange)
        {
            strcpy (place, rangeStrings[i]);
            place += strlen (rangeStrings[i]);
            *place++ = '\n';
            count++;
        }
    }
    *place = '\0';
    return count;
}

int PpviPropertySet::MeasureRangeList(char* text, PPVI_CHANNEL_MODE mode)
{
    if (m_channelCount == 0)
        return WholeList (text, rangeStrings);
    char* place = text;
    int i;
    int count = 0;
    BOOL validRange;
    int iStart = 0;
    int iEnd = PPVI_RANGE_MAX;

    for (i = iStart ; i < iEnd ; i++)
    {
        validRange = FALSE;
        if (mode == PPVI_MODE_CURRENT)
            validRange = PpviIsIRangeValid(m_slots[0], (PPVI_RANGES) i);
        else
            validRange = PpviIsMVRangeValid(m_slots[0], (PPVI_RANGES) i);
        if (validRange)
        {
            strcpy (place, rangeStrings[i]);
            place += strlen (rangeStrings[i]);
            *place++ = '\n';
            count++;
        }
    }
    *place = '\0';
    return count;
}

int PpviPropertySet::CreateSpecialText(char* text, int id)
{
    int count = -1;
    switch (id)
    {
    case STEXT_CHANNEL_MODE:
        count = ForceModeList(text);
        break;
    case STEXT_MEASURE_MODE:
        count = WholeList(text, channelModeStrings);
        break;
    case STEXT_MEASURE_SMODE:
        count = WholeList(text, measureModeStrings);
        break;
    case STEXT_SWITCH_MODE:
        count = WholeList(text, switchModeStrings);
        break;
    case STEXT_FORCE_RANGE:
        count = ForceRangeList(text);
        break;
    case STEXT_CLAMP_RANGE:
        count = ClampRangeList(text);
        break;
    case STEXT_MEASURE_RANGE:
        count = WholeList(text, rangeStrings);
        break;
    case STEXT_VOLTAGE_MEASURE_RANGE:
        count = MeasureRangeList(text, PPVI_MODE_VOLTAGE);
        break;
    case STEXT_CURRENT_MEASURE_RANGE:
        count = MeasureRangeList(text, PPVI_MODE_CURRENT);
        break;
    case STEXT_GATE:
        count = WholeList(text, gateStrings);
        break;
    case STEXT_CONNECTION:
        count = WholeList(text, connectionStrings);
        break;
    case STEXT_GATEOFF_MODE:
        count = WholeList(text, gateOffModeStrings);
        break;
    case STEXT_GATE_COMMAND:
        count = WholeList(text, gateCommandStrings);
        break;
    case STEXT_SYNCBUS_LINE:
        count = WholeList(text, syncbusStrings);
        break;
    case STEXT_MODULATION:
        count = WholeList(text, modulationStrings);
        break;
    case STEXT_MOD_SOURCE:
        count = WholeList(text, modulationSourceStrings);
        break;
    case STEXT_MEASURE_CONNECTION:
        count = WholeList(text, measureSenseStrings);
        break;
    case STEXT_RAIL:
        count = WholeList(text, railStrings);
        break;
    default:
        count = CXPropertySet::CreateSpecialText(text, id);
        break;
    }
    return count;
}

char* PpviPropertySet::SpecialTextForValue (char* text, int id, int item)
{
    switch (id)
    {
    case STEXT_CHANNEL_MODE:
    case STEXT_MEASURE_MODE:
        GetSpecialText(text, channelModeStrings, item);
        break;
    case STEXT_MEASURE_SMODE:
        GetSpecialText(text, measureModeStrings, item);
        break;
    case STEXT_SWITCH_MODE:
        GetSpecialText(text, switchModeStrings, item);
        break;
    case STEXT_FORCE_RANGE:
    case STEXT_CLAMP_RANGE:
    case STEXT_MEASURE_RANGE:
    case STEXT_VOLTAGE_MEASURE_RANGE:
    case STEXT_CURRENT_MEASURE_RANGE:
        GetSpecialText(text, rangeStrings, item);
        break;
    case STEXT_GATE:
        GetSpecialText(text, gateStrings, item);
        break;
    case STEXT_CONNECTION:
        GetSpecialText(text, connectionStrings, item);
        break;
    case STEXT_GATEOFF_MODE:
        GetSpecialText(text, gateOffModeStrings, item);
        break;
    case STEXT_GATE_COMMAND:
        GetSpecialText(text, gateCommandStrings, item);
        break;
    case STEXT_SYNCBUS_LINE:
        GetSpecialText(text, syncbusStrings, item);
        break;
    case STEXT_MODULATION:
        GetSpecialText(text, modulationStrings, item);
        break;
    case STEXT_MOD_SOURCE:
        GetSpecialText(text, modulationSourceStrings, item);
        break;
    case STEXT_MEASURE_CONNECTION:
        GetSpecialText(text, measureSenseStrings, item);
        break;
    case STEXT_RAIL:
        GetSpecialText(text, railStrings, item);
        break;
    }
    return text;
}

int PpviPropertySet::EvaluateSpecialText(const char* text, int id)
{
    int item = -1;
    switch (id)
    {
    case STEXT_CHANNEL_MODE:
    case STEXT_MEASURE_MODE:
        item = TranslateSpecialText(text, channelModeStrings);
        break;
    case STEXT_MEASURE_SMODE:
        item = TranslateSpecialText(text, measureModeStrings);
        break;
    case STEXT_SWITCH_MODE:
        item = TranslateSpecialText(text, switchModeStrings);
        break;
    case STEXT_FORCE_RANGE:
    case STEXT_CLAMP_RANGE:
    case STEXT_MEASURE_RANGE:
    case STEXT_VOLTAGE_MEASURE_RANGE:
    case STEXT_CURRENT_MEASURE_RANGE:
        item = TranslateSpecialText(text, rangeStrings);
        break;
    case STEXT_GATE:
        item = TranslateSpecialText(text, gateStrings);
        break;
    case STEXT_CONNECTION:
        item = TranslateSpecialText(text, connectionStrings);
        break;
    case STEXT_GATEOFF_MODE:
        item = TranslateSpecialText(text, gateOffModeStrings);
        break;
    case STEXT_GATE_COMMAND:
        item = TranslateSpecialText(text, gateCommandStrings);
        break;
    case STEXT_SYNCBUS_LINE:
        item = TranslateSpecialText(text, syncbusStrings);
        break;
    case STEXT_MODULATION:
        item = TranslateSpecialText(text, modulationStrings);
        break;
    case STEXT_MOD_SOURCE:
        item = TranslateSpecialText(text, modulationSourceStrings);
        break;
    case STEXT_MEASURE_CONNECTION:
        item = TranslateSpecialText(text, measureSenseStrings);
        break;
    case STEXT_RAIL:
        item = TranslateSpecialText(text, railStrings);
        break;
    }
    return item;
}

STI_UNITS PpviPropertySet::TranslateDisplayUnits (PPVI_RANGES range)
{
    STI_UNITS measureUnits = U_V;
    if (range > PPVI_RANGE_2P5V)
    {
        measureUnits = U_uA;
        if (range == PPVI_RANGE_50MA || range == PPVI_RANGE_5MA)
            measureUnits = U_mA;
        else if (range == PPVI_RANGE_500MA || PPVI_RANGE_10A)
            measureUnits = U_A;
    }
    return measureUnits;
}

STI_UNITS PpviPropertySet::ForceUnits(BOOL display)
{
    STI_UNITS units = U_V;
    if (m_editState.m_mode == PPVI_MODE_CURRENT)
        units = U_A;
    if (display)
        units = TranslateDisplayUnits (m_editState.m_range);
    return units;
}

STI_UNITS PpviPropertySet::ClampUnits(BOOL display)
{
    STI_UNITS units = U_A;
    if (m_editState.m_mode == PPVI_MODE_CURRENT)
        units = U_V;
    if (display)
        units = TranslateDisplayUnits (m_editState.m_clampRange);
    return units;
}

STI_UNITS PpviPropertySet::LastMeasureUnits(BOOL display)
{
    STI_UNITS units = U_V;
    if (m_channelCount && IsHardwarePtrValid(0))
    {
        if (m_hardwareStates[0]->m_lastMeasureMode == PPVI_MODE_CURRENT)
            units = U_A;
        if (display)
            units = TranslateDisplayUnits (m_hardwareStates[0]->m_lastMeasureRange);
    }
    return units;
}

STI_UNITS PpviPropertySet::LastVoltageMeasureUnits(BOOL display)
{
    STI_UNITS units = U_V;
    if (m_channelCount && IsHardwarePtrValid(0))
        if (display)
            units = TranslateDisplayUnits (m_hardwareStates[0]->m_lastVoltageMeasureRange);
    return units;
}

STI_UNITS PpviPropertySet::LastCurrentMeasureUnits(BOOL display)
{
    STI_UNITS units = U_A;
    if (m_channelCount && IsHardwarePtrValid(0))
        if (display)
            units = TranslateDisplayUnits (m_hardwareStates[0]->m_lastCurrentMeasureRange);
    return units;
}

STI_UNITS PpviPropertySet::GetUnits (BOOL display, int id)
{
    STI_UNITS units = U_NULL;
    switch (id)
    {
    case PUNITS_FORCE:
        units = ForceUnits(display);
        break;
    case PUNITS_CLAMP:
//        units = ClampUnits(display);
        units = U_PERCENT;
        break;
    case PUNITS_MEASURE:
        units = LastMeasureUnits(display);
        break;
    case PUNITS_MEASURE_V:
        units = LastVoltageMeasureUnits(display);
        break;
    case PUNITS_MEASURE_I:
        units = LastCurrentMeasureUnits(display);
        break;
    case PUNITS_PERIOD:
        units = U_s;
        if (display)
            units = U_us;
        break;
    case PUNITS_TEMPERATURE:
        units = U_deg_C;
        break;
    case PUNITS_BANDW:
        units = U_KHz;
        break;
    default:
        units = CXPropertySet::GetUnits(display, id);
        break;
    }
    return units;
}

BOOL PpviPropertySet::ForceValue ()
{
    StiMessageList* messageList = GetMessageList();
    SetMessageList (NULL);
//    double range = PpviGetRangeValue(m_editState.m_range);
    BOOL valid = TRUE;
//    BOOL valid = PpviCheckMagnitude(m_editState.forceDac, range);
    SetMessageList (messageList);
    return valid;
}

BOOL PpviPropertySet::ClampValue ()
{
    StiMessageList* messageList = GetMessageList();
    SetMessageList (NULL);
//    double range = PpviGetRangeValue(m_editState.m_clampRange);
    BOOL valid = TRUE;
//    BOOL valid = PpviCheckClamps(m_editState.clampHiDac, m_editState.clampLoDac, range);
    SetMessageList (messageList);
    return valid;
}

BOOL PpviPropertySet::IsValidEditValue (int id)
{
    BOOL valid = TRUE;
    switch (id)
    {
    case PVALID_FORCE:
        valid = ForceValue();
        break;
    case PVALID_CLAMP:
        valid = ClampValue();
        break;
    }
    return valid;
}

double PpviPropertySet::GetFloatRange (BOOL minimum, int id)
{
    double range = INVALID_FLOAT;
    switch (id)
    {
    case PRANGE_FORCE:
        range = PpviGetRangeValue(m_editState.m_range);
        if (minimum)
            range = - range;
        break;
    case PRANGE_CLAMP:
        range = PpviGetRangeValue(m_editState.m_clampRange);
        if (minimum)
            range = - range;
        break;
    }
    return range;
}

BOOL PpviPropertySet::CreateSet (UINT* slots, UINT* channels, UINT count)
{
    BOOL success = TRUE;
    StiPpviBoard* board;
    ReleaseStates ();
    m_hardwareStates = new PpviChannelState* [count];
    m_slots          = new UINT [count];
    m_channels       = new UINT [count];
    m_channelCount   = count;
    for (UINT i = 0 ; i < count ; i++)
    {
        m_hardwareStates[i] = NULL;
        m_slots[i] = 0;
        m_channels[i] = 0;
        board = PpviGetTestHeadBoard(slots[i]);
        if (board)
        {
            m_hardwareStates[i] = board->ModShadow().GetChannelStatePtr(channels[i] - 1);
            m_slots[i] = slots[i];
            m_channels[i] = channels[i];
        }
        else
            success = FALSE;
    }
    if (m_hardwareStates[0])
        EditHardwareState();
    return success;
}

BOOL PpviPropertySet::CreateSet(PGID_HANDLE pinGroupId)
{
    return CXPropertySet::CreateSet(pinGroupId);
}

BOOL PpviPropertySet::CreateSet(const char* pinGroupName)
{
    return CXPropertySet::CreateSet(pinGroupName);
}

char* PpviPropertySet::GetEditPointer(int offset)
{
    char* pointer = (char*) &m_editState + offset;
    return pointer;
}

char* PpviPropertySet::GetStoredPointer(int offset)
{
    char* pointer = (char*) &m_storedState + offset;
    return pointer;
}

char* PpviPropertySet::GetHardwarePointer(UINT channelIndex, int offset)
{
    if (m_hardwareStates)
        if (channelIndex < m_channelCount)
            if (m_hardwareStates[channelIndex])
            {
                char* pointer = (char*) m_hardwareStates[channelIndex] + offset;
                return pointer;
            }

    return NULL;
}

BOOL PpviPropertySet::IsHardwarePtrValid(UINT channelIndex)
{
    BOOL valid = FALSE;
    if (m_hardwareStates)
        if (channelIndex < m_channelCount)
            if (m_hardwareStates[channelIndex])
                valid = TRUE;
    return valid;
}

char* PpviPropertySet::GetPhysicalName(UINT channelIndex, char* text)
{
    if (m_hardwareStates)
        if (channelIndex < m_channelCount)
            if (m_hardwareStates[channelIndex])
            {
                sprintf (text, "Slot %d - Channel %d", m_slots[channelIndex], m_channels[channelIndex]);
                return text;
            }
    return NULL;
}

void PpviPropertySet::EditHardwareState()
{   // Hardware(0) goes into edit
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_editState, m_hardwareStates[0], sizeof(m_storedState));
}

void PpviPropertySet::EditStoredState()
{   // Stored goes into edit
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_editState, &m_storedState, sizeof(m_storedState));
}

void PpviPropertySet::StoreEditState()
{   // Edit goes into stored
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_storedState, &m_editState, sizeof(m_storedState));
}

void PpviPropertySet::StoreHardwareState()
{   // Hardware(0) goes into stored
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_storedState, m_hardwareStates[0], sizeof(m_storedState));
}

void PpviPropertySet::TestEditState()
{
    if (m_channelCount)
        PpviTestAndUpdateState (m_slots[0], m_channels[0], m_editState);
}

void PpviPropertySet::GotoEditState()
{
    for (UINT i = 0 ; i < m_channelCount ; i++)
        PpviGotoStoredState (m_slots[i], m_channels[i], m_editState);
}

void PpviPropertySet::GotoStoredState()
{
    for (UINT i = 0 ; i < m_channelCount ; i++)
        PpviGotoStoredState (m_slots[i], m_channels[i], m_storedState);
}

CXPropertyInfo* PpviPropertySet::LookupInfo (const char* propertyName)
{
    CXPropertyInfo* info = NULL;
    int i = 0;
    while (strlen(propertyTable[i].propertyName) > 0)
    {
        if (strcmp (propertyTable[i].propertyName, propertyName) == 0)
            info = &propertyTable[i];
        i++;
    }
    return info;
}

CXProperty PpviPropertySet::GetProperty(UINT index)
{
    CXPropertyInfo* info = NULL;
    if (index < m_numberOfProperties)
        info = &propertyTable[index];
    CXProperty prop (*this, *info, 0);
    return prop;
}

CXProperty PpviPropertySet::GetProperty(const char* property)
{
    UINT index = GetPropertyIndex (property);
    CXPropertyInfo* info = NULL;
    if (index < m_numberOfProperties)
        info = &propertyTable[index];
    CXProperty prop (*this, *info, 0);
    return prop;
}

BOOL PpviPropertySet::IsProperty(const char* property)
{
    return GetPropertyIndex(property) < m_numberOfProperties;
}

BOOL PpviPropertySet::IsOperation(const char* operation)
{
    return GetOperationIndex(operation) < m_numberOfOperations;
}

UINT PpviPropertySet::GetPropertyIndex(const char* propertyName)
{
    int i = 0;
    while (strlen(propertyTable[i].propertyName) > 0)
    {
        if (strcmp (propertyTable[i].propertyName, propertyName) == 0)
            return i;
        i++;
    }
    return 0xFFFFFFFF;
}

void PpviPropertySet::DoOperation(UINT operationIndex, void* data, int countPerChannel)
{
    double* doubleData = (double*) data;
    if (operationIndex == PPVI_OPER_INITIALIZE)
    {
        PpviChannelInit(m_slots, m_channels, m_channelCount);
        EditHardwareState();
        return;
    }
    if (operationIndex == PPVI_OPER_CREATE_PULSE)
        PpviCreatePulse(m_slots, m_channels, m_channelCount, m_editState);
    PPVI_RANGES range = m_editState.m_measureRange;
    if (m_editState.m_measureMode == PPVI_MODE_CURRENT)
        range = m_editState.m_currentMeasureRange;
    for (UINT i = 0 ; i < m_channelCount ; i++)
    {
        switch (operationIndex)
        {
        case PPVI_OPER_ALARMS:
            PpviSyncShadow(m_slots[i]);
            break;
        case PPVI_OPER_MEASURE:
            PpviSetMeasure  (m_slots[i], m_channels[i], m_editState.m_measureMode, range);
            PpviMeasureSetup(m_slots[i], m_channels[i], 0, m_editState.m_measureSetupMode, m_editState.m_measureSamples, m_editState.m_measurePeriod, m_editState.m_measureSyncbusLine, TRUE);
            PpviReadMeasured(m_slots[i], &(doubleData[i * countPerChannel]), countPerChannel);
            break;
        case PPVI_OPER_MEASURE_AVERAGE:
            PpviSetMeasure  (m_slots[i], m_channels[i], m_editState.m_measureMode, range);
            PpviMeasureSetup(m_slots[i], m_channels[i], 0, m_editState.m_measureSetupMode, m_editState.m_measureSamples, m_editState.m_measurePeriod, m_editState.m_measureSyncbusLine, TRUE);
            doubleData[i] = PpviReadMeasuredAverage(m_slots[i], m_editState.m_measureSamples);
            break;
        case PPVI_OPER_READ:
            PpviReadMeasured(m_slots[i], &(doubleData[i * countPerChannel]), countPerChannel);
            break;
        case PPVI_OPER_READ_AVERAGE:
            doubleData[i] = PpviReadMeasuredAverage(m_slots[i], m_editState.m_measureSamples);
            break;
        case PPVI_OPER_PULSE_READY:
            PpviWaitForPulseReady(m_slots[i], m_channels[i]);
            break;
        }
    }
}

void PpviPropertySet::DoOperation(const char* operation, void* data, int countPerChannel)
{
    DoOperation (GetOperationIndex(operation), data, countPerChannel);
}

char* PpviPropertySet::MakeResultString(UINT channelIndex, char* text, double value, BOOL display, BOOL unitDisplay)
{
    STI_UNITS units = GetUnits(display, PUNITS_MEASURE);
    return CXProperty::MakeFloatString(text, value, units, display, unitDisplay);
}

UINT PpviPropertySet::GetOperationIndex(const char* operationName)
{
    int i = 0;
    while (strlen(operationTable[i].operationName) > 0)
    {
        if (strcmp (operationTable[i].operationName, operationName) == 0)
            return i;
        i++;
    }
    return 0xFFFFFFFF;
}

const char* PpviPropertySet::GetPropertyName(UINT index)
{
    const char* name = NULL;
    if (index < m_numberOfProperties && index >= 0)
        name = propertyTable[index].propertyName;
    return name;
}

const char* PpviPropertySet::GetOperationName(UINT index)
{
    const char* name = NULL;
    if (index < m_numberOfOperations && index >= 0)
        name = operationTable[index].operationName;
    return name;
}

UINT PpviPropertySet::GetOperationDataSize(UINT index)
{
    UINT dataSize = 0;
    if (index < m_numberOfOperations && index >= 0)
        dataSize = operationTable[index].dataSize;
    return dataSize;
}

int PpviPropertySet::GetOperationSampleCount(UINT index)
{
    int sampleCount = 0;
    if (operationTable[index].type != CX_OPERATION_TYPE_NULL)
        sampleCount = 1;
    if (operationTable[index].arrayData)
        sampleCount = GetProperty("Measure Samples").GetIntValue();
    return sampleCount;
}

double PpviPropertySet::GetOperationSampleRate(UINT index)
{
    double sampleRate = 1.0;
    if (operationTable[index].type != CX_OPERATION_TYPE_NULL)
        sampleRate = 1.0;
    if (operationTable[index].arrayData)
        sampleRate = 1.0 / GetProperty("Measure Period").GetDoubleValue();
    return sampleRate;
}

CX_OPERATION_TYPE PpviPropertySet::GetOperationType(UINT index)
{
    CX_OPERATION_TYPE type = CX_OPERATION_TYPE_NULL;
    if (index < m_numberOfOperations && index >= 0)
        type = operationTable[index].type;
    return type;
}

BOOL PpviPropertySet::IsOperationArrayData(UINT index)
{
    BOOL arrayData = FALSE;
    if (index < m_numberOfOperations && index >= 0)
        arrayData = operationTable[index].arrayData;
    return arrayData;
}

PpviPropertySet::PpviPropertySet ()
{
    m_hardwareStates = NULL;
    m_slots = NULL;
    m_channels = NULL;
    m_numberOfProperties = (sizeof (propertyTable ) / sizeof (CXPropertyInfo))  - 1;
    m_numberOfOperations = (sizeof (operationTable) / sizeof (CXOperationInfo)) - 1;
}

// Copy and assignment are not allowed.
//PpviPropertySet::PpviPropertySet (const PpviPropertySet& source)
//{
//    *this = source;
//}

//PpviPropertySet& PpviPropertySet::operator = (const PpviPropertySet& source)
//{
//    return *this;
//}

void PpviPropertySet::ReleaseStates ()
{
    if (m_hardwareStates)
    {
        delete m_hardwareStates;
        delete m_slots;
        delete m_channels;
    }
    m_hardwareStates = NULL;
    m_slots = NULL;
    m_channels = NULL;
}
PpviPropertySet::~PpviPropertySet ()
{
    ReleaseStates ();
}
