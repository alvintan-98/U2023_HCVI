//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Flash information.
// Used by boxed and test head boards.
//---------------------------------------------------------------------------

#include "HvviPropertySet.h"
#include "HvviIDriver.h"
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

static HvviChannelState* stateProto = NULL;  // Only used for compiler prototype.

static CXPropertyInfo propertyTable [] = 
{// Name                type                 editable setable   text                units          valid          range         classification    sharedResource  offset
    "Mode",             CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_CHANNEL_MODE, 0,             0,             0,            1,                      0x0,      HS_STRUCT_OFFSET (mode)                           
    "Force",            CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,                  PUNITS_FORCE,  PVALID_FORCE,  PRANGE_FORCE, 1,                      0x0,      HS_STRUCT_OFFSET (forceDac)                      
    "Range",            CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_FORCE_RANGE,  0,             PVALID_FORCE,  0,            1,                      0x0,      HS_STRUCT_OFFSET (range)                         
    "Clamp Max",        CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,                  PUNITS_CLAMP,  PVALID_CLAMP,  PRANGE_CLAMP, 1,                      0x0,      HS_STRUCT_OFFSET (clampHiDac)                    
    "Clamp Min",        CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,                  PUNITS_CLAMP,  PVALID_CLAMP,  PRANGE_CLAMP, 1,                      0x0,      HS_STRUCT_OFFSET (clampLoDac)                    
    "Clamp Range",      CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_CLAMP_RANGE,  0,             PVALID_CLAMP,  0,            1,                      0x0,      HS_STRUCT_OFFSET (clampRange)                    
    "Band Width",       CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,                  PUNITS_BANDW,  0,             0,            1,                      0x0,      HS_STRUCT_OFFSET (bandWidth)                     
    "Amp Meter Comp",   CX_PROPERTY_TYPE_BOOL,  FALSE,  FALSE,  0,                  0,             0,             0,            2,                      0x0,      HS_STRUCT_OFFSET (ampMeterCompensation)          
    
    "Gate",             CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_GATE_COMMAND, 0,             0,             0,            1,                      0x0,      HS_STRUCT_OFFSET (gateCommand)                   
    "Gate State",       CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_GATE,         0,             0,             0,            2,                      0x0,      HS_STRUCT_OFFSET (gated)                         
    "Gate Off Mode",    CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_GATEOFF_MODE, 0,             0,             0,            2,                      0x0,      HS_STRUCT_OFFSET (gateOffMode)                   
                                                                                                                                                 
    "Connection",       CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_CONNECTION,   0,             0,             0,            1,                      0x0,      HS_STRUCT_OFFSET (connection)                    
    "Switch Mode",      CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_SWITCH_MODE,  0,             0,             0,            2,                      0x0,      HS_STRUCT_OFFSET (switchMode)                    
                                                                                                                                                 
    "Max On Time",      CX_PROPERTY_TYPE_DOUBLE,FALSE,   TRUE,  0,                  PUNITS_PERIOD, 0,             0,            1,                      0x0,      HS_STRUCT_OFFSET (maxPulsePeriod)                
                                                                                                                                                 
    "Measure Mode",     CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_MEASURE_MODE, 0,             0,             0,            1,                      0x0,      HS_STRUCT_OFFSET (measureMode)                   
    "Measure Setup",    CX_PROPERTY_TYPE_BOOL,  FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,      HS_STRUCT_OFFSET (measureIsSetup)                
    "Measure Trigger",  CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_MEASURE_SMODE,0,             0,             0,            1,                      0x0,      HS_STRUCT_OFFSET (measureSetupMode)              
    "SyncBus Line",     CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_SYNCBUS_LINE, 0,             0,             0,            1,                      0x0,      HS_STRUCT_OFFSET (measureSyncbusLine)            
    "Voltage Measure Range", CX_PROPERTY_TYPE_ENUM, TRUE,TRUE,  STEXT_VOLTAGE_MEASURE_RANGE,0,     0,             0,            1,                      0x0,      HS_STRUCT_OFFSET (measureRange)                  
    "Current Measure Range", CX_PROPERTY_TYPE_ENUM,FALSE,TRUE,  STEXT_CURRENT_MEASURE_RANGE,0,     0,             0,            1,                      0x0,      HS_STRUCT_OFFSET (currentMeasureRange)           
    "Measure Samples",  CX_PROPERTY_TYPE_INT32,  TRUE,   TRUE,  0,                  0,             0,             0,            1,                      0x0,      HS_STRUCT_OFFSET (measureSamples)                
    "Measure Period",   CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,                  PUNITS_PERIOD, 0,             0,            1,                      0x0,      HS_STRUCT_OFFSET (measurePeriod)                 
                                                                                                                                                 
    "Measured Mode",    CX_PROPERTY_TYPE_ENUM,  FALSE,  FALSE,  STEXT_CHANNEL_MODE, 0,             0,             0,            2,                      0x0,      HS_STRUCT_OFFSET (lastMeasureMode)               
    "Measured",         CX_PROPERTY_TYPE_DOUBLE,FALSE,  FALSE,  0,                  PUNITS_MEASURE,0,             0,            2,                      0x0,      HS_STRUCT_OFFSET (lastMeasure)                   
    "Measured Current", CX_PROPERTY_TYPE_DOUBLE,FALSE,  FALSE,  0,                  PUNITS_MEASURE_I,0,           0,            1,                      0x0,      HS_STRUCT_OFFSET (lastCurrentMeasure)            
    "Measured Voltage", CX_PROPERTY_TYPE_DOUBLE,FALSE,  FALSE,  0,                  PUNITS_MEASURE_V,0,           0,            1,                      0x0,      HS_STRUCT_OFFSET (lastVoltageMeasure)            
    "Measured Range",   CX_PROPERTY_TYPE_ENUM,  FALSE,  FALSE,  STEXT_MEASURE_RANGE,0,             0,             0,            2,                      0x0,      HS_STRUCT_OFFSET (lastMeasureRange)              
    "Measured Samples", CX_PROPERTY_TYPE_INT32, FALSE,  FALSE,  0,                  0,             0,             0,            2,                      0x0,      HS_STRUCT_OFFSET (averageCount)                  
    "Measured Period",  CX_PROPERTY_TYPE_DOUBLE,FALSE,  FALSE,  0,                  PUNITS_PERIOD, 0,             0,            2,                      0x0,      HS_STRUCT_OFFSET (lastMeasurePeriod)             
                                                                                                                                                 
    "Force Relay",      CX_PROPERTY_TYPE_RELAY_OC,FALSE, TRUE,  0,                  0,             0,             0,            1,                      0x0,      HS_STRUCT_OFFSET (relays[HVVI_RELAY_FORCE])      
    "Sense Relay",      CX_PROPERTY_TYPE_RELAY_OC,FALSE, TRUE,  0,                  0,             0,             0,            1,                      0x0,      HS_STRUCT_OFFSET (relays[HVVI_RELAY_SENSE])      
    "Calibration Relay",CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                      0x0,      HS_STRUCT_OFFSET (relays[HVVI_RELAY_CALIBRATION])
    "Local Ground Sense",CX_PROPERTY_TYPE_RELAY_OC, TRUE,TRUE,  0,                  0,             0,             0,            1,                      0xFF,     HS_STRUCT_OFFSET (localGroundSense)              
                                                                                                                                                 
    "Pulse Period",     CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,                  PUNITS_PERIOD, 0,             0,            1,                      0x0,      HS_STRUCT_OFFSET (pulsePeriod)                   

    "Modulation",       CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_MODULATION,   0,             0,             0,            2,                      0x0,      HS_STRUCT_OFFSET (modulation) 
    "Modulation Source",CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_MOD_SOURCE,   0,             0,             0,            2,                      0x0,      HS_STRUCT_OFFSET (modulationSource)              

    "Clamp Alarm Plus", CX_PROPERTY_TYPE_BOOL,  FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,      HS_STRUCT_OFFSET (clampAlarmPlus)                
    "Clamp Alarm Minus",CX_PROPERTY_TYPE_BOOL,  FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,      HS_STRUCT_OFFSET (clampAlarmMinus)               
    "Gate Alarm",       CX_PROPERTY_TYPE_BOOL,  FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,      HS_STRUCT_OFFSET (gateAlarm)                     
    "Duty Alarm",       CX_PROPERTY_TYPE_BOOL,  FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,      HS_STRUCT_OFFSET (dutyAlarm)                     
    "High Power On",    CX_PROPERTY_TYPE_BOOL,  FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,      HS_STRUCT_OFFSET (highPowerOn)                   
    "Board Temperature",CX_PROPERTY_TYPE_DOUBLE,FALSE,  FALSE,  0,                  PUNITS_TEMPERATURE, 0,        0,            1,                      0x0,      HS_STRUCT_OFFSET (boardTemperature[0])           
    "Board Top Temperature",CX_PROPERTY_TYPE_DOUBLE,FALSE, FALSE, 0,                PUNITS_TEMPERATURE, 0,        0,            1,                      0x0,      HS_STRUCT_OFFSET (boardTemperature[1])           
    "Board Bottom Temperature",CX_PROPERTY_TYPE_DOUBLE,FALSE, FALSE, 0,             PUNITS_TEMPERATURE, 0,        0,            1,                      0x0,      HS_STRUCT_OFFSET (boardTemperature[2])           
    "FIFO Count"       ,CX_PROPERTY_TYPE_INT32 ,FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,      HS_STRUCT_OFFSET (FIFOCount)                     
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

int HvviPropertySet::ForceModeList (char* text)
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

int HvviPropertySet::ForceRangeList(char* text)
{
    if (m_channelCount == 0)
        return WholeList (text, rangeStrings);
    char* place = text;
    int i;
    BOOL validRange;
    int count = 0;
    int iStart = 0;
    int iEnd = HVVI_RANGE_MAX;

    for (i = iStart ; i < iEnd ; i++)
    {
        validRange = FALSE;
        if (m_editState.mode == HVVI_MODE_CURRENT)
            validRange = HvviIsIRangeValid (m_slots[0], (HVVI_RANGES) i);
        else
            validRange = HvviIsVRangeValidNoMod (m_slots[0], (HVVI_RANGES) i);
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

int HvviPropertySet::ClampRangeList(char* text)
{
    if (m_channelCount == 0)
        return WholeList (text, rangeStrings);
    char* place = text;
    int i;
    int count = 0;
    BOOL validRange;
    int iStart = 0;
    int iEnd = HVVI_RANGE_MAX;

    for (i = iStart ; i < iEnd ; i++)
    {
        validRange = FALSE;
        if (m_editState.mode != HVVI_MODE_CURRENT)
            validRange = HvviIsCIRangeValid(m_slots[0], (HVVI_RANGES) i);
        else
            validRange = HvviIsCVRangeValid(m_slots[0], (HVVI_RANGES) i);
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

int HvviPropertySet::MeasureRangeList(char* text, HVVI_CHANNEL_MODE mode)
{
    if (m_channelCount == 0)
        return WholeList (text, rangeStrings);
    char* place = text;
    int i;
    int count = 0;
    BOOL validRange;
    int iStart = 0;
    int iEnd = HVVI_RANGE_MAX;

    for (i = iStart ; i < iEnd ; i++)
    {
        validRange = FALSE;
        if (mode == HVVI_MODE_CURRENT)
            validRange = HvviIsIRangeValid(m_slots[0], (HVVI_RANGES) i);
        else
            validRange = HvviIsMVRangeValid(m_slots[0], (HVVI_RANGES) i);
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

int HvviPropertySet::CreateSpecialText(char* text, int id)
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
        count = MeasureRangeList(text, HVVI_MODE_VOLTAGE);
        break;
    case STEXT_CURRENT_MEASURE_RANGE:
        count = MeasureRangeList(text, HVVI_MODE_CURRENT);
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
    default:
        count = CXPropertySet::CreateSpecialText(text, id);
        break;
    }
    return count;
}

char* HvviPropertySet::SpecialTextForValue (char* text, int id, int item)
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
    }
    return text;
}

int HvviPropertySet::EvaluateSpecialText(const char* text, int id)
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
    }
    return item;
}

STI_UNITS HvviPropertySet::TranslateDisplayUnits (HVVI_RANGES range)
{
    STI_UNITS measureUnits = U_V;
    if (range > HVVI_RANGE_2P5V)
    {
        measureUnits = U_uA;
        if (range == HVVI_RANGE_50MA || range == HVVI_RANGE_5MA)
            measureUnits = U_mA;
        else if (range == HVVI_RANGE_500MA)
            measureUnits = U_A;
    }
    return measureUnits;
}

STI_UNITS HvviPropertySet::ForceUnits(BOOL display)
{
    STI_UNITS units = U_V;
    if (m_editState.mode == HVVI_MODE_CURRENT)
        units = U_A;
    if (display)
        units = TranslateDisplayUnits (m_editState.range);
    return units;
}

STI_UNITS HvviPropertySet::LastMeasureUnits(BOOL display)
{
    STI_UNITS units = U_V;
    if (m_channelCount && IsHardwarePtrValid(0))
    {
        if (m_hardwareStates[0]->lastMeasureMode == HVVI_MODE_CURRENT)
            units = U_A;
        if (display)
            units = TranslateDisplayUnits (m_hardwareStates[0]->lastMeasureRange);
    }
    return units;
}

STI_UNITS HvviPropertySet::LastVoltageMeasureUnits(BOOL display)
{
    STI_UNITS units = U_V;
    if (m_channelCount && IsHardwarePtrValid(0))
        if (display)
            units = TranslateDisplayUnits (m_hardwareStates[0]->lastVoltageMeasureRange);
    return units;
}

STI_UNITS HvviPropertySet::LastCurrentMeasureUnits(BOOL display)
{
    STI_UNITS units = U_A;
    if (m_channelCount && IsHardwarePtrValid(0))
        if (display)
            units = TranslateDisplayUnits (m_hardwareStates[0]->lastCurrentMeasureRange);
    return units;
}

STI_UNITS HvviPropertySet::GetUnits (BOOL display, int id)
{
    STI_UNITS units = U_NULL;
    switch (id)
    {
    case PUNITS_FORCE:
        units = ForceUnits(display);
        break;
    case PUNITS_CLAMP:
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

BOOL HvviPropertySet::ForceValue ()
{
    StiMessageList* messageList = GetMessageList();
    SetMessageList (NULL);
//    double range = HvviGetRangeValue(m_editState.range);
    BOOL valid = TRUE;
//    BOOL valid = HvviCheckMagnitude(m_editState.forceDac, range);
    SetMessageList (messageList);
    return valid;
}

BOOL HvviPropertySet::ClampValue ()
{
    StiMessageList* messageList = GetMessageList();
    SetMessageList (NULL);
//    double range = HvviGetRangeValue(m_editState.clampRange);
    BOOL valid = TRUE;
//    BOOL valid = HvviCheckClamps(m_editState.clampHiDac, m_editState.clampLoDac, range);
    SetMessageList (messageList);
    return valid;
}

BOOL HvviPropertySet::IsValidEditValue (int id)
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

double HvviPropertySet::GetFloatRange (BOOL minimum, int id)
{
    double range = INVALID_FLOAT;
    switch (id)
    {
    case PRANGE_FORCE:
        range = HvviGetRangeValue(m_editState.range);
        if (minimum)
            range = - range;
        break;
    case PRANGE_CLAMP:
        range = HvviGetRangeValue(m_editState.clampRange);
        if (minimum)
            range = - range;
        break;
    }
    return range;
}

BOOL HvviPropertySet::CreateSet (UINT* slots, UINT* channels, UINT count)
{
    BOOL success = TRUE;
    StiHvviBoard* board;
    ReleaseStates ();
    m_hardwareStates = new HvviChannelState* [count];
    m_slots          = new UINT [count];
    m_channels       = new UINT [count];
    m_channelCount   = count;
    for (UINT i = 0 ; i < count ; i++)
    {
        m_hardwareStates[i] = NULL;
        m_slots[i] = 0;
        m_channels[i] = 0;
        board = HvviGetTestHeadBoard(slots[i]);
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

BOOL HvviPropertySet::CreateSet(PGID_HANDLE pinGroupId)
{
    return CXPropertySet::CreateSet(pinGroupId);
}

BOOL HvviPropertySet::CreateSet(const char* pinGroupName)
{
    return CXPropertySet::CreateSet(pinGroupName);
}

char* HvviPropertySet::GetEditPointer(int offset)
{
    char* pointer = (char*) &m_editState + offset;
    return pointer;
}

char* HvviPropertySet::GetStoredPointer(int offset)
{
    char* pointer = (char*) &m_storedState + offset;
    return pointer;
}

char* HvviPropertySet::GetHardwarePointer(UINT channelIndex, int offset)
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

BOOL HvviPropertySet::IsHardwarePtrValid(UINT channelIndex)
{
    BOOL valid = FALSE;
    if (m_hardwareStates)
        if (channelIndex < m_channelCount)
            if (m_hardwareStates[channelIndex])
                valid = TRUE;
    return valid;
}

char* HvviPropertySet::GetPhysicalName(UINT channelIndex, char* text)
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

void HvviPropertySet::EditHardwareState()
{   // Hardware(0) goes into edit
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_editState, m_hardwareStates[0], sizeof(m_storedState));
}

void HvviPropertySet::EditStoredState()
{   // Stored goes into edit
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_editState, &m_storedState, sizeof(m_storedState));
}

void HvviPropertySet::StoreEditState()
{   // Edit goes into stored
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_storedState, &m_editState, sizeof(m_storedState));
}

void HvviPropertySet::StoreHardwareState()
{   // Hardware(0) goes into stored
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_storedState, m_hardwareStates[0], sizeof(m_storedState));
}

void HvviPropertySet::TestEditState()
{
    if (m_channelCount)
        HvviTestAndUpdateState (m_slots[0], m_channels[0], m_editState);
}

void HvviPropertySet::GotoEditState()
{
    for (UINT i = 0 ; i < m_channelCount ; i++)
        HvviGotoStoredState (m_slots[i], m_channels[i], m_editState);
}

void HvviPropertySet::GotoStoredState()
{
    for (UINT i = 0 ; i < m_channelCount ; i++)
        HvviGotoStoredState (m_slots[i], m_channels[i], m_storedState);
}

CXPropertyInfo* HvviPropertySet::LookupInfo (const char* propertyName)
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

CXProperty HvviPropertySet::GetProperty(UINT index)
{
    CXPropertyInfo* info = NULL;
    if (index < m_numberOfProperties)
        info = &propertyTable[index];
    CXProperty prop (*this, *info, 0);
    return prop;
}

CXProperty HvviPropertySet::GetProperty(const char* property)
{
    UINT index = GetPropertyIndex (property);
    CXPropertyInfo* info = NULL;
    if (index < m_numberOfProperties)
        info = &propertyTable[index];
    CXProperty prop (*this, *info, 0);
    return prop;
}

BOOL HvviPropertySet::IsProperty(const char* property)
{
    return GetPropertyIndex(property) < m_numberOfProperties;
}

BOOL HvviPropertySet::IsOperation(const char* operation)
{
    return GetOperationIndex(operation) < m_numberOfOperations;
}

UINT HvviPropertySet::GetPropertyIndex(const char* propertyName)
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

void HvviPropertySet::DoOperation(UINT operationIndex, void* data, int countPerChannel)
{
    double* doubleData = (double*) data;
    if (operationIndex == HVVI_OPER_INITIALIZE)
    {
        HvviChannelInit(m_slots, m_channels, m_channelCount);
        EditHardwareState();
        return;
    }
    if (operationIndex == HVVI_OPER_CREATE_PULSE)
        HvviCreatePulse(m_slots, m_channels, m_channelCount, m_editState);
    HVVI_RANGES range = m_editState.measureRange;
    if (m_editState.measureMode == HVVI_MODE_CURRENT)
        range = m_editState.currentMeasureRange;
    for (UINT i = 0 ; i < m_channelCount ; i++)
    {
        switch (operationIndex)
        {
        case HVVI_OPER_ALARMS:
            HvviSyncShadow(m_slots[i]);
            break;
        case HVVI_OPER_MEASURE:
            HvviSetMeasure  (m_slots[i], m_channels[i], m_editState.measureMode, range);
            HvviMeasureSetup(m_slots[i], m_channels[i], 0, m_editState.measureSetupMode, m_editState.measureSamples, m_editState.measurePeriod, m_editState.measureSyncbusLine, TRUE);
            HvviReadMeasured(m_slots[i], &(doubleData[i * countPerChannel]), countPerChannel);
            break;
        case HVVI_OPER_MEASURE_AVERAGE:
            HvviSetMeasure  (m_slots[i], m_channels[i], m_editState.measureMode, range);
            HvviMeasureSetup(m_slots[i], m_channels[i], 0, m_editState.measureSetupMode, m_editState.measureSamples, m_editState.measurePeriod, m_editState.measureSyncbusLine, TRUE);
            doubleData[i] = HvviReadMeasuredAverage(m_slots[i], m_editState.measureSamples);
            break;
        case HVVI_OPER_READ:
            HvviReadMeasured(m_slots[i], &(doubleData[i * countPerChannel]), countPerChannel);
            break;
        case HVVI_OPER_READ_AVERAGE:
            doubleData[i] = HvviReadMeasuredAverage(m_slots[i], m_editState.measureSamples);
            break;
        case HVVI_OPER_PULSE_READY:
            HvviWaitForPulseReady(m_slots[i], m_channels[i]);
            break;
        }
    }
}

void HvviPropertySet::DoOperation(const char* operation, void* data, int countPerChannel)
{
    DoOperation (GetOperationIndex(operation), data, countPerChannel);
}

char* HvviPropertySet::MakeResultString(UINT channelIndex, char* text, double value, BOOL display, BOOL unitDisplay)
{
    STI_UNITS units = GetUnits(display, PUNITS_MEASURE);
    return CXProperty::MakeFloatString(text, value, units, display, unitDisplay);
}

UINT HvviPropertySet::GetOperationIndex(const char* operationName)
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

const char* HvviPropertySet::GetPropertyName(UINT index)
{
    const char* name = NULL;
    if (index < m_numberOfProperties && index >= 0)
        name = propertyTable[index].propertyName;
    return name;
}

const char* HvviPropertySet::GetOperationName(UINT index)
{
    const char* name = NULL;
    if (index < m_numberOfOperations && index >= 0)
        name = operationTable[index].operationName;
    return name;
}

UINT HvviPropertySet::GetOperationDataSize(UINT index)
{
    UINT dataSize = 0;
    if (index < m_numberOfOperations && index >= 0)
        dataSize = operationTable[index].dataSize;
    return dataSize;
}

int HvviPropertySet::GetOperationSampleCount(UINT index)
{
    int sampleCount = 0;
    if (operationTable[index].type != CX_OPERATION_TYPE_NULL)
        sampleCount = 1;
    if (operationTable[index].arrayData)
        sampleCount = GetProperty("Measure Samples").GetIntValue();
    return sampleCount;
}

double HvviPropertySet::GetOperationSampleRate(UINT index)
{
    double sampleRate = 1.0;
    if (operationTable[index].type != CX_OPERATION_TYPE_NULL)
        sampleRate = 1.0;
    if (operationTable[index].arrayData)
        sampleRate = 1.0 / GetProperty("Measure Period").GetDoubleValue();
    return sampleRate;
}

CX_OPERATION_TYPE HvviPropertySet::GetOperationType(UINT index)
{
    CX_OPERATION_TYPE type = CX_OPERATION_TYPE_NULL;
    if (index < m_numberOfOperations && index >= 0)
        type = operationTable[index].type;
    return type;
}

BOOL HvviPropertySet::IsOperationArrayData(UINT index)
{
    BOOL arrayData = FALSE;
    if (index < m_numberOfOperations && index >= 0)
        arrayData = operationTable[index].arrayData;
    return arrayData;
}

HvviPropertySet::HvviPropertySet ()
{
    m_hardwareStates = NULL;
    m_slots = NULL;
    m_channels = NULL;
    m_numberOfProperties = (sizeof (propertyTable ) / sizeof (CXPropertyInfo))  - 1;
    m_numberOfOperations = (sizeof (operationTable) / sizeof (CXOperationInfo)) - 1;
}

// Copy and assignment are not allowed.
//HvviPropertySet::HvviPropertySet (const HvviPropertySet& source)
//{
//    *this = source;
//}

//HvviPropertySet& HvviPropertySet::operator = (const HvviPropertySet& source)
//{
//    return *this;
//}

void HvviPropertySet::ReleaseStates ()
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
HvviPropertySet::~HvviPropertySet ()
{
    ReleaseStates ();
}
