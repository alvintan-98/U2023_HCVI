//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Flash information.
// Used by boxed and test head boards.
//---------------------------------------------------------------------------

#include "HcoviPropertySet.h"
#include "HcoviIDriver.h"
#include "../StepBusIo.h"
//#include "StringTranslate.h"

#define PUNITS_FORCE        1
#define PUNITS_CLAMP        2
#define PUNITS_MEASURE      3
#define PUNITS_MEASURE_I    4
#define PUNITS_MEASURE_V    5
#define PUNITS_PERIOD       6
#define PUNITS_COMP         7
#define PUNITS_TEMPERATURE  8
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
#define STEXT_CONNECTION_A 11
#define STEXT_SYNCBUS_LINE 12
#define STEXT_PARALLEL_STATE 13
#define STEXT_GATE         14
#define STEXT_ANALOG       15

static HcoviChannelState* stateProto = NULL;  // Only used for compiler prototype.

static CXPropertyInfo propertyTable [] = 
{// Name                type                 editable setable   text                units          valid          range         classification       sharedResource    offset
    "Mode",             CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_CHANNEL_MODE, 0,             0,             0,            1,                         0x0,         HS_STRUCT_OFFSET (mode)                            
    "Force",            CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,                  PUNITS_FORCE,  PVALID_FORCE,  PRANGE_FORCE, 1,                         0x0,         HS_STRUCT_OFFSET (forceDacParallel)                
    "Force/Channel",    CX_PROPERTY_TYPE_DOUBLE,FALSE,   TRUE,  0,                  PUNITS_FORCE,  PVALID_FORCE,  PRANGE_FORCE, 2,                         0x0,         HS_STRUCT_OFFSET (forceDac)                        
    "Range",            CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_FORCE_RANGE,  0,             PVALID_FORCE,  0,            1,                         0x0,         HS_STRUCT_OFFSET (range)                           
    "Clamp Max",        CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,                  PUNITS_CLAMP,  PVALID_CLAMP,  PRANGE_CLAMP, 1,                         0x0,         HS_STRUCT_OFFSET (clampHiDacParallel)              
    "Clamp Min",        CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,                  PUNITS_CLAMP,  PVALID_CLAMP,  PRANGE_CLAMP, 1,                         0x0,         HS_STRUCT_OFFSET (clampLoDacParallel)              
    "Clamp Max/Channel",CX_PROPERTY_TYPE_DOUBLE,FALSE,   TRUE,  0,                  PUNITS_CLAMP,  PVALID_CLAMP,  PRANGE_CLAMP, 2,                         0x0,         HS_STRUCT_OFFSET (clampHiDac)                      
    "Clamp Min/Channel",CX_PROPERTY_TYPE_DOUBLE,FALSE,   TRUE,  0,                  PUNITS_CLAMP,  PVALID_CLAMP,  PRANGE_CLAMP, 2,                         0x0,         HS_STRUCT_OFFSET (clampLoDac)                      
    "Clamp Range",      CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_CLAMP_RANGE,  0,             PVALID_CLAMP,  0,            1,                         0x0,         HS_STRUCT_OFFSET (clampRange)                      
    "Compensation Cap", CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,                  PUNITS_COMP,   0,             0,            1,                         0x0,         HS_STRUCT_OFFSET (compensationCap)                 
    "Gate",             CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_GATE,         0,             0,             0,            1,                         0x0,         HS_STRUCT_OFFSET (gated)                           
                                                                                                                                
    "Connection",       CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_CONNECTION,   0,             0,             0,            1,                         0x0,         HS_STRUCT_OFFSET (connection)                      
    "Analog Connection",CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_CONNECTION_A, 0,             0,             0,            1,                         0x0,         HS_STRUCT_OFFSET (analogConnection)                
    "Switch Mode",      CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_SWITCH_MODE,  0,             0,             0,            2,                         0x0,         HS_STRUCT_OFFSET (switchMode)                      
                                                                                                                                                 
    "Compensation Gain",CX_PROPERTY_TYPE_DOUBLE,FALSE,   TRUE,  0,                  0,             0,             0,            2,                         0x0,         HS_STRUCT_OFFSET (compensationCapGain)             
    "Compensation Time",CX_PROPERTY_TYPE_DOUBLE,FALSE,   TRUE,  0,                  0,             0,             0,            2,                         0x0,         HS_STRUCT_OFFSET (compensationCapTime)             
    "Safe Settings",    CX_PROPERTY_TYPE_BOOL,  FALSE,  FALSE,  0,                  0,             0,             0,            2,                         0x0,         HS_STRUCT_OFFSET (safeSettingsActive)              
    "SS Override",      CX_PROPERTY_TYPE_BOOL,  FALSE,  FALSE,  0,                  0,             0,             0,            2,                         0x0,         HS_STRUCT_OFFSET (deviantCompensation.traceActive) 
    "SS Override Range",CX_PROPERTY_TYPE_ENUM,  FALSE,  FALSE,  STEXT_MEASURE_RANGE,0,             0,             0,            2,                         0x0,         HS_STRUCT_OFFSET (deviantCompensation.range)       
                                                                                                                                                      
    "Measure Mode",     CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_MEASURE_MODE, 0,             0,             0,            1,                         0x0,         HS_STRUCT_OFFSET (measureMode)                     
    "Measure Setup",    CX_PROPERTY_TYPE_BOOL,  FALSE,  FALSE,  0,                  0,             0,             0,            1,                         0x0,         HS_STRUCT_OFFSET (measureIsSetup)                  
    "Measure Trigger",  CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_MEASURE_SMODE,0,             0,             0,            1,                         0x0,         HS_STRUCT_OFFSET (measureSetupMode)                
    "SyncBus Line",     CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_SYNCBUS_LINE, 0,             0,             0,            1,                         0x0,         HS_STRUCT_OFFSET (measureSyncbusLine)              
    "Voltage Measure Range", CX_PROPERTY_TYPE_ENUM, TRUE,TRUE,  STEXT_VOLTAGE_MEASURE_RANGE,0,     0,             0,            1,                         0x0,         HS_STRUCT_OFFSET (voltageMeasureRange)             
    "Current Measure Range", CX_PROPERTY_TYPE_ENUM, TRUE,TRUE,  STEXT_CURRENT_MEASURE_RANGE,0,     0,             0,            1,                         0x0,         HS_STRUCT_OFFSET (currentMeasureRange)             
    "Measure Samples",  CX_PROPERTY_TYPE_INT32,  TRUE,   TRUE,  0,                  0,             0,             0,            1,                         0x0,         HS_STRUCT_OFFSET (measureSamples)                  
    "Measure Period",   CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,                  PUNITS_PERIOD, 0,             0,            1,                         0x0,         HS_STRUCT_OFFSET (measurePeriod)                   
                                                                                                                                                 
    "Measured Mode",    CX_PROPERTY_TYPE_ENUM,  FALSE,  FALSE,  STEXT_CHANNEL_MODE, 0,             0,             0,            2,                         0x0,         HS_STRUCT_OFFSET (lastMeasureMode)                 
    "Measured",         CX_PROPERTY_TYPE_DOUBLE,FALSE,  FALSE,  0,                  PUNITS_MEASURE,0,             0,            2,                         0x0,         HS_STRUCT_OFFSET (lastMeasure)                     
    "Measured Current", CX_PROPERTY_TYPE_DOUBLE,FALSE,  FALSE,  0,                  PUNITS_MEASURE_I,0,           0,            1,                         0x0,         HS_STRUCT_OFFSET (lastCurrentMeasure)              
    "Measured Voltage", CX_PROPERTY_TYPE_DOUBLE,FALSE,  FALSE,  0,                  PUNITS_MEASURE_V,0,           0,            1,                         0x0,         HS_STRUCT_OFFSET (lastVoltageMeasure)              
    "Measured Range",   CX_PROPERTY_TYPE_ENUM,  FALSE,  FALSE,  STEXT_MEASURE_RANGE,0,             0,             0,            2,                         0x0,         HS_STRUCT_OFFSET (lastMeasureRange)                
    "Measured Samples", CX_PROPERTY_TYPE_INT32, FALSE,  FALSE,  0,                  0,             0,             0,            2,                         0x0,         HS_STRUCT_OFFSET (averageCount)                    
    "Measured Period",  CX_PROPERTY_TYPE_DOUBLE,FALSE,  FALSE,  0,                  PUNITS_PERIOD, 0,             0,            2,                         0x0,         HS_STRUCT_OFFSET (lastMeasurePeriod)               
                                                                                                                                                 
    "Force Relay",      CX_PROPERTY_TYPE_RELAY_OC,FALSE, TRUE,  0,                  0,             0,             0,            1,                         0x0,         HS_STRUCT_OFFSET (relays[HCOVI_RELAY_FORCE])       
    "Sense Relay",      CX_PROPERTY_TYPE_RELAY_OC,FALSE, TRUE,  0,                  0,             0,             0,            1,                         0x0,         HS_STRUCT_OFFSET (relays[HCOVI_RELAY_SENSE])       
    "Analog Force Relay",CX_PROPERTY_TYPE_RELAY_OC,FALSE,TRUE,  0,                  0,             0,             0,            1,                         0x0,         HS_STRUCT_OFFSET (relays[HCOVI_RELAY_ANALOG_FORCE])
    "Analog Sense Relay",CX_PROPERTY_TYPE_RELAY_OC,FALSE,TRUE,  0,                  0,             0,             0,            1,                         0x0,         HS_STRUCT_OFFSET (relays[HCOVI_RELAY_ANALOG_SENSE])
    "VM Relay",         CX_PROPERTY_TYPE_RELAY_OC,FALSE, TRUE,  0,                  0,             0,             0,            1,                         0x0,         HS_STRUCT_OFFSET (relays[HCOVI_RELAY_DIFF])        
    "I Sense",          CX_PROPERTY_TYPE_RELAY_OC,FALSE, TRUE,  0,                  0,             0,             0,            2,                         0x0,         HS_STRUCT_OFFSET (relays[HCOVI_RELAY_ISENSE])      
    "Calibration Relay",CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                         0x0,         HS_STRUCT_OFFSET (relays[HCOVI_RELAY_CALIBRATION]) 
    "CBit",             CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                         0x0,         HS_STRUCT_OFFSET (relays[HCOVI_RELAY_CBIT])        
    "Local Ground Sense",CX_PROPERTY_TYPE_RELAY_OC, TRUE,TRUE,  0,                  0,             0,             0,            1,                         0xFF,        HS_STRUCT_OFFSET (localGroundSense)                
                                                                                                                                                 
    "Clamp Alarm Plus", CX_PROPERTY_TYPE_BOOL,  FALSE,  FALSE,  0,                  0,             0,             0,            1,                         0x0,         HS_STRUCT_OFFSET (clampAlarmPlus)                  
    "Clamp Alarm Minus",CX_PROPERTY_TYPE_BOOL,  FALSE,  FALSE,  0,                  0,             0,             0,            1,                         0x0,         HS_STRUCT_OFFSET (clampAlarmMinus)                 
    "Temperature Alarm",CX_PROPERTY_TYPE_BOOL,  FALSE,  FALSE,  0,                  0,             0,             0,            1,                         0x0,         HS_STRUCT_OFFSET (temperatureAlarm)                
    "Board Temperature",CX_PROPERTY_TYPE_DOUBLE,FALSE,  FALSE,  0,                  PUNITS_TEMPERATURE, 0,        0,            1,                         0x0,         HS_STRUCT_OFFSET (boardTemperature)                
    "FIFO Count"       ,CX_PROPERTY_TYPE_INT32 ,FALSE,  FALSE,  0,                  0,             0,             0,            1,                         0x0,         HS_STRUCT_OFFSET (FIFOCount)                       
                                                                                                                                
    "Analog Force Line",CX_PROPERTY_TYPE_ENUM,  FALSE,  FALSE,  STEXT_ANALOG,       0,             0,             0,            1,                         0x0,         HS_STRUCT_OFFSET (analogForceLine)                 
    "Analog Sense Line",CX_PROPERTY_TYPE_ENUM,  FALSE,  FALSE,  STEXT_ANALOG,       0,             0,             0,            1,                         0x0,         HS_STRUCT_OFFSET (analogSenseLine)                 
                                                                                                                                                 
    "Parallel",         CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_PARALLEL_STATE,0,            0,             0,            1,                         0x0,         HS_STRUCT_OFFSET (parallelState)
    "Paralleled Force Count", CX_PROPERTY_TYPE_INT32, FALSE, TRUE, 0,                0,            0,             0,            1,                         0x0,         HS_STRUCT_OFFSET (modeParms[HCOVI_MODE_CURRENT].paralleledWithThisMaster)
    "Paralleled Clamp Count", CX_PROPERTY_TYPE_INT32, FALSE, TRUE, 0,                0,            0,             0,            1,                         0x0,         HS_STRUCT_OFFSET (modeParms[HCOVI_MODE_VOLTAGE].paralleledWithThisMaster)
    "Slaves Master",    CX_PROPERTY_TYPE_STRING, TRUE,   TRUE,  0,                   0,            0,             0,            1,                         0x0,         HS_STRUCT_OFFSET (masterPinName)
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

static const char* channelModeStrings[] =
{
    "Voltage",
    "Current",
    "Differential",
    "Parallel Current",
    NULL
};

static const char* connectionStrings[] =
{
    "Local",
    "Remote",
    "VM",
    "Remote Hiz",
    "Disconnected",
    NULL
};

static const char* parallelStateStrings[] =
{
    "Independent",
    "Master",
    "Slave to 1",
    "Slave to 3",
    "Slave to 5",
    "Slave to 7",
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
    "8 V",
    "4 V",
    "2 V",
    "1 V",
    "S V",
    "S A",
    "1 A",
    "50 mA",
    "5 mA",
    "500 uA",
    "50 uA",
    "5 uA",
    "Auto",     // If you see this, then there is an error in the driver.
    "No Change",// If you see this, then there is an error in the driver.
    NULL
};

static const char* analogStrings[] =
{
    "N/C",
    "Analog 1",
    "Analog 2",
    "Analog 3",
    "Analog 4",
    NULL
};

int HcoviPropertySet::ConnectionList (char* text, BOOL analog)
{
    if (m_channelCount == 0)
        return WholeList (text, connectionStrings);
    char* place = text;
    int count = 0;
    if (analog)
    {
        if (m_channels[0] <= 2)
        {
            if (m_editState.connection == HCOVI_DISCONNECTED)
                return WholeList (text, connectionStrings);
            strcpy (place, connectionStrings[m_editState.connection]);
            place += strlen (connectionStrings[m_editState.connection]);
            *place++ = '\n';
            count++;
        }
    }
    else
    {
        if (m_editState.analogConnection == HCOVI_DISCONNECTED)
            return WholeList (text, connectionStrings);
        strcpy (place, connectionStrings[m_editState.analogConnection]);
        place += strlen (connectionStrings[m_editState.analogConnection]);
        *place++ = '\n';
        count++;
    }
          
    strcpy (place, connectionStrings[HCOVI_DISCONNECTED]);
    place += strlen (connectionStrings[HCOVI_DISCONNECTED]);
    *place++ = '\n';
    *place = '\0';
    count++;
    return count;
}

int HcoviPropertySet::ParallelList (char* text)
{
    if (m_channelCount == 0)
        return WholeList (text, parallelStateStrings);
    char* place = text;
    int count = 1;

    if (m_editState.parallelState == HCOVI_MASTER)
    {
        strcpy (place, parallelStateStrings[HCOVI_MASTER]);
        place += strlen (parallelStateStrings[HCOVI_MASTER]);
        *place++ = '\n';
    }
    else
    {
        strcpy (place, parallelStateStrings[HCOVI_INDEPENDENT]);
        place += strlen (parallelStateStrings[HCOVI_INDEPENDENT]);
        *place++ = '\n';
        for (int i = 1 ; i < 8 ; i+=2)
            if (HcoviPossibleSlave(m_slots[0], i, m_channels[0]))
            {
                strcpy (place, parallelStateStrings[((i - 1) / 2) + 2]);
                place += strlen (parallelStateStrings[((i - 1) / 2) + 2]);
                *place++ = '\n';
                count++;
            }
    }
    *place = '\0';
    return count;
}

int HcoviPropertySet::ForceModeList (char* text)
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

int HcoviPropertySet::ForceRangeList(char* text)
{
    if (m_channelCount == 0)
        return WholeList (text, rangeStrings);
    char* place = text;
    int i;
    int count = 0;
    int iStart = 0;
    int iEnd = HCOVI_RANGE_MAX;
    if (m_editState.mode == HCOVI_MODE_CURRENT)
        iStart = HCOVI_RANGE_1A;
    else
        iEnd = HCOVI_RANGE_SPAREV;

    for (i = iStart ; i < iEnd ; i++)
        if (HcoviIsRangeValid(m_slots[0], (HCOVI_RANGES) i))
        {
            strcpy (place, rangeStrings[i]);
            place += strlen (rangeStrings[i]);
            *place++ = '\n';
            count++;
        }
    *place = '\0';
    return count;
}

int HcoviPropertySet::ClampRangeList(char* text)
{
    if (m_channelCount == 0)
        return WholeList (text, rangeStrings);
    char* place = text;
    int i;
    int count = 0;
    BOOL rangeValid;
    int iStart = 0;
    int iEnd = HCOVI_RANGE_MAX;
    if (m_editState.mode == HCOVI_MODE_CURRENT)
        iEnd = HCOVI_RANGE_SPAREV;
    else
        iStart = HCOVI_RANGE_1A;

    for (i = iStart ; i < iEnd ; i++)
    {
        if (m_editState.mode != HCOVI_MODE_CURRENT)
            rangeValid = HcoviIsCIRangeValid(m_slots[0], (HCOVI_RANGES) i);
        else
            rangeValid = HcoviIsCVRangeValid(m_slots[0], (HCOVI_RANGES) i);
        if (rangeValid)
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

int HcoviPropertySet::MeasureRangeList(char* text, HCOVI_CHANNEL_MODE mode)
{
    if (m_channelCount == 0)
        return WholeList (text, rangeStrings);
    char* place = text;
    int i;
    int count = 0;
    BOOL rangeValid;
    int iStart = 0;
    int iEnd = HCOVI_RANGE_MAX;
    if (mode == HCOVI_MODE_CURRENT)
        iStart = HCOVI_RANGE_1A;
    else
        iEnd = HCOVI_RANGE_SPAREV;

    for (i = iStart ; i < iEnd ; i++)
    {
        if (mode == HCOVI_MODE_CURRENT)
            rangeValid = HcoviIsIRangeValid(m_slots[0], (HCOVI_RANGES) i);
        else
            rangeValid = HcoviIsMVRangeValid(m_slots[0], (HCOVI_RANGES) i);
        if (rangeValid)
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

int HcoviPropertySet::CreateSpecialText(char* text, int id)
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
        count = MeasureRangeList(text, HCOVI_MODE_VOLTAGE);
        break;
    case STEXT_CURRENT_MEASURE_RANGE:
        count = MeasureRangeList(text, HCOVI_MODE_CURRENT);
        break;
    case STEXT_GATE:
        count = WholeList(text, gateStrings);
        break;
    case STEXT_CONNECTION:
        count = ConnectionList(text, FALSE);
        break;
    case STEXT_CONNECTION_A:
        count = ConnectionList(text, TRUE);
        break;
    case STEXT_SYNCBUS_LINE:
        count = WholeList(text, syncbusStrings);
        break;
    case STEXT_PARALLEL_STATE:
        count = ParallelList(text);
        break;
    default:
        count = CXPropertySet::CreateSpecialText(text, id);
        break;
    }
    return count;
}

char* HcoviPropertySet::SpecialTextForValue (char* text, int id, int item)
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
    case STEXT_CONNECTION_A:
        GetSpecialText(text, connectionStrings, item);
        break;
    case STEXT_SYNCBUS_LINE:
        GetSpecialText(text, syncbusStrings, item);
        break;
    case STEXT_PARALLEL_STATE:
        GetSpecialText(text, parallelStateStrings, item);
        break;
    case STEXT_ANALOG:
        GetSpecialText(text, analogStrings, item);
        break;
    }
    return text;
}

int HcoviPropertySet::EvaluateSpecialText(const char* text, int id)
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
    case STEXT_CONNECTION_A:
        item = TranslateSpecialText(text, connectionStrings);
        break;
    case STEXT_SYNCBUS_LINE:
        item = TranslateSpecialText(text, syncbusStrings);
        break;
    case STEXT_PARALLEL_STATE:
        item = TranslateSpecialText(text, parallelStateStrings);
        break;
    }
    return item;
}

STI_UNITS HcoviPropertySet::TranslateDisplayUnits (HCOVI_RANGES range)
{
    STI_UNITS measureUnits = U_V;
    if (range > HCOVI_RANGE_SPAREA)
    {
        measureUnits = U_uA;
        if (range == HCOVI_RANGE_50MA || range == HCOVI_RANGE_5MA)
            measureUnits = U_mA;
        else if (range == HCOVI_RANGE_1A)
            measureUnits = U_A;
    }
    return measureUnits;
}

STI_UNITS HcoviPropertySet::ForceUnits(BOOL display)
{
    STI_UNITS units = U_V;
    if (m_editState.mode == HCOVI_MODE_CURRENT)
        units = U_A;
    if (display)
        units = TranslateDisplayUnits (m_editState.range);
    return units;
}

STI_UNITS HcoviPropertySet::ClampUnits(BOOL display)
{
    STI_UNITS units = U_A;
    if (m_editState.mode == HCOVI_MODE_CURRENT)
        units = U_V;
    if (display)
        units = TranslateDisplayUnits (m_editState.clampRange);
    return units;
}

STI_UNITS HcoviPropertySet::LastMeasureUnits(BOOL display)
{
    STI_UNITS units = U_V;
    if (m_channelCount && IsHardwarePtrValid(0))
    {
        if (m_hardwareStates[0]->lastMeasureMode == HCOVI_MODE_CURRENT)
            units = U_A;
        if (display)
            units = TranslateDisplayUnits (m_hardwareStates[0]->lastMeasureRange);
    }
    return units;
}

STI_UNITS HcoviPropertySet::LastVoltageMeasureUnits(BOOL display)
{
    STI_UNITS units = U_V;
    if (m_channelCount && IsHardwarePtrValid(0))
        if (display)
            units = TranslateDisplayUnits (m_hardwareStates[0]->lastVoltageMeasureRange);
    return units;
}

STI_UNITS HcoviPropertySet::LastCurrentMeasureUnits(BOOL display)
{
    STI_UNITS units = U_A;
    if (m_channelCount && IsHardwarePtrValid(0))
        if (display)
            units = TranslateDisplayUnits (m_hardwareStates[0]->lastCurrentMeasureRange);
    return units;
}

STI_UNITS HcoviPropertySet::GetUnits (BOOL display, int id)
{
    STI_UNITS units = U_NULL;
    switch (id)
    {
    case PUNITS_FORCE:
        units = ForceUnits(display);
        break;
    case PUNITS_CLAMP:
        units = ClampUnits(display);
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
    case PUNITS_COMP:
        units = U_F;
        if (display)
            units = U_uF;
        break;
    case PUNITS_TEMPERATURE:
        units = U_deg_C;
        break;
    default:
        units = CXPropertySet::GetUnits(display, id);
        break;
    }
    return units;
}

BOOL HcoviPropertySet::ForceValue ()
{
    StiMessageList* messageList = GetMessageList();
    SetMessageList (NULL);
    double range = HcoviGetRangeValue(m_editState.range);
    BOOL valid = HcoviCheckMagnitude(m_editState.forceDac, range);
    SetMessageList (messageList);
    return valid;
}

BOOL HcoviPropertySet::ClampValue ()
{
    StiMessageList* messageList = GetMessageList();
    SetMessageList (NULL);
    double range = HcoviGetRangeValue(m_editState.clampRange);
    BOOL valid = HcoviCheckClamps(m_editState.clampHiDac, m_editState.clampLoDac, range);
    SetMessageList (messageList);
    return valid;
}

BOOL HcoviPropertySet::IsValidEditValue (int id)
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

double HcoviPropertySet::GetFloatRange (BOOL minimum, int id)
{
    double range = INVALID_FLOAT;
    switch (id)
    {
    case PRANGE_FORCE:
        range = HcoviGetRangeValue(m_editState.range);
        if (minimum)
            range = - range;
        break;
    case PRANGE_CLAMP:
        range = HcoviGetRangeValue(m_editState.clampRange);
        if (minimum)
            range = - range;
        break;
    }
    return range;
}

BOOL HcoviPropertySet::CreateSet (UINT* slots, UINT* channels, UINT count)
{
    BOOL success = TRUE;
    StiHcoviBoard* board;
    ReleaseStates ();
    m_hardwareStates = new HcoviChannelState* [count];
    m_slots          = new UINT [count];
    m_channels       = new UINT [count];
    m_channelCount   = count;
    for (UINT i = 0 ; i < count ; i++)
    {
        m_hardwareStates[i] = NULL;
        m_slots[i] = 0;
        m_channels[i] = 0;
        board = HcoviGetTestHeadBoard(slots[i]);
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

BOOL HcoviPropertySet::CreateSet(PGID_HANDLE pinGroupId)
{
    return CXPropertySet::CreateSet(pinGroupId);
}

BOOL HcoviPropertySet::CreateSet(const char* pinGroupName)
{
    return CXPropertySet::CreateSet(pinGroupName);
}

char* HcoviPropertySet::GetEditPointer(int offset)
{
    char* pointer = (char*) &m_editState + offset;
    return pointer;
}

char* HcoviPropertySet::GetStoredPointer(int offset)
{
    char* pointer = (char*) &m_storedState + offset;
    return pointer;
}

char* HcoviPropertySet::GetHardwarePointer(UINT channelIndex, int offset)
{
    if (m_hardwareStates)
        if (channelIndex < m_channelCount)
            if (m_hardwareStates[channelIndex])
            {
                char* pointer = (char*)(m_hardwareStates[channelIndex]) + offset;
                return pointer;
            }
    return NULL;
}

BOOL HcoviPropertySet::IsHardwarePtrValid(UINT channelIndex)
{
    BOOL valid = FALSE;
    if (m_hardwareStates)
        if (channelIndex < m_channelCount)
            if (m_hardwareStates[channelIndex])
                valid = TRUE;
    return valid;
}

char* HcoviPropertySet::GetPhysicalName(UINT channelIndex, char* text)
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

void HcoviPropertySet::EditHardwareState()
{   // Hardware(0) goes into edit
    if (m_channelCount)
	{
        if (m_hardwareStates[0])
		{
            memcpy (&m_editState, m_hardwareStates[0], sizeof(m_storedState));
		}
	}
}

void HcoviPropertySet::EditStoredState()
{   // Stored goes into edit
    if (m_channelCount)
	{
        if (m_hardwareStates[0])
		{
            memcpy (&m_editState, &m_storedState, sizeof(m_storedState));
		}
	}
}

void HcoviPropertySet::StoreEditState()
{   // Edit goes into stored
    if (m_channelCount)
	{
        if (m_hardwareStates[0])
		{
            memcpy (&m_storedState, &m_editState, sizeof(m_storedState));
		}
	}
}

void HcoviPropertySet::StoreHardwareState()
{   // Hardware(0) goes into stored
    if (m_channelCount)
	{
        if (m_hardwareStates[0])
		{
            memcpy (&m_storedState, m_hardwareStates[0], sizeof(m_storedState));
		}
	}
}

void HcoviPropertySet::TestEditState()
{
    if (m_channelCount)
        HcoviTestAndUpdateState (m_slots[0], m_channels[0], m_editState);
}

void HcoviPropertySet::GotoEditState()
{
    for (UINT i = 0 ; i < m_channelCount ; i++)
        HcoviGotoStoredState (m_slots[i], m_channels[i], m_editState);
}

void HcoviPropertySet::GotoStoredState()
{
    for (UINT i = 0 ; i < m_channelCount ; i++)
        HcoviGotoStoredState (m_slots[i], m_channels[i], m_storedState);
}

CXPropertyInfo* HcoviPropertySet::LookupInfo (const char* propertyName)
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

CXProperty HcoviPropertySet::GetProperty(UINT index)
{
    CXPropertyInfo* info = NULL;
    if (index < m_numberOfProperties)
        info = &propertyTable[index];
    CXProperty prop (*this, *info, 0);
    return prop;
}

CXProperty HcoviPropertySet::GetProperty(const char* property)
{
    UINT index = GetPropertyIndex (property);
    CXPropertyInfo* info = NULL;
    if (index < m_numberOfProperties)
        info = &propertyTable[index];
    CXProperty prop (*this, *info, 0);
    return prop;
}

BOOL HcoviPropertySet::IsProperty(const char* property)
{
    return GetPropertyIndex(property) < m_numberOfProperties;
}

BOOL HcoviPropertySet::IsOperation(const char* operation)
{
    return GetOperationIndex(operation) < m_numberOfOperations;
}

UINT HcoviPropertySet::GetPropertyIndex(const char* propertyName)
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

void HcoviPropertySet::DoOperation(UINT operationIndex, void* data, int countPerChannel)
{
    double* doubleData = (double*) data;
    if (operationIndex == HCOVI_OPER_INITIALIZE)
    {
        HcoviChannelInit(m_slots, m_channels, m_channelCount);
        EditHardwareState();
        return;
    }
    HCOVI_RANGES range = m_editState.voltageMeasureRange;
    if (m_editState.measureMode == HCOVI_MODE_CURRENT || m_editState.measureMode == HCOVI_MODE_PARALLEL_CURRENT)
        range = m_editState.currentMeasureRange;
    for (UINT i = 0 ; i < m_channelCount ; i++)
    {
        switch (operationIndex)
        {
        case HCOVI_OPER_ALARMS:
            HcoviSyncShadow(m_slots[i]);
            break;
        case HCOVI_OPER_MEASURE:
            HcoviSetMeasure  (m_slots[i], m_channels[i], m_editState.measureMode, range, FALSE);
            HcoviMeasureSetup(m_slots[i], m_channels[i], 0, m_editState.measureSetupMode, m_editState.measureSamples, m_editState.measurePeriod, m_editState.measureSyncbusLine, TRUE);
            HcoviReadMeasured(m_slots[i], &(doubleData[i * countPerChannel]), countPerChannel);
            break;
        case HCOVI_OPER_MEASURE_AVERAGE:
            HcoviSetMeasure  (m_slots[i], m_channels[i], m_editState.measureMode, range, FALSE);
            HcoviMeasureSetup(m_slots[i], m_channels[i], 0, m_editState.measureSetupMode, m_editState.measureSamples, m_editState.measurePeriod, m_editState.measureSyncbusLine, TRUE);
            doubleData[i] = HcoviReadMeasuredAverage(m_slots[i], m_editState.measureSamples);
            break;
        case HCOVI_OPER_READ:
            HcoviReadMeasured(m_slots[i], &(doubleData[i * countPerChannel]), countPerChannel);
            break;
        case HCOVI_OPER_READ_AVERAGE:
            doubleData[i] = HcoviReadMeasuredAverage(m_slots[i], m_editState.measureSamples);
            break;
        }
    }
}

void HcoviPropertySet::DoOperation(const char* operation, void* data, int countPerChannel)
{
    DoOperation (GetOperationIndex(operation), data, countPerChannel);
}

char* HcoviPropertySet::MakeResultString(UINT channelIndex, char* text, double value, BOOL display, BOOL unitDisplay)
{
    STI_UNITS units = GetUnits(display, PUNITS_MEASURE);
    return CXProperty::MakeFloatString(text, value, units, display, unitDisplay);
}

UINT HcoviPropertySet::GetOperationIndex(const char* operationName)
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

const char* HcoviPropertySet::GetPropertyName(UINT index)
{
    const char* name = NULL;
    if (index < m_numberOfProperties && index >= 0)
        name = propertyTable[index].propertyName;
    return name;
}

const char* HcoviPropertySet::GetOperationName(UINT index)
{
    const char* name = NULL;
    if (index < m_numberOfOperations && index >= 0)
        name = operationTable[index].operationName;
    return name;
}

UINT HcoviPropertySet::GetOperationDataSize(UINT index)
{
    UINT dataSize = 0;
    if (index < m_numberOfOperations && index >= 0)
        dataSize = operationTable[index].dataSize;
    return dataSize;
}

int HcoviPropertySet::GetOperationSampleCount(UINT index)
{
    int sampleCount = 0;
    if (operationTable[index].type != CX_OPERATION_TYPE_NULL)
        sampleCount = 1;
    if (operationTable[index].arrayData)
        sampleCount = GetProperty("Measure Samples").GetIntValue();
    return sampleCount;
}

double HcoviPropertySet::GetOperationSampleRate(UINT index)
{
    double sampleRate = 1.0;
    if (operationTable[index].type != CX_OPERATION_TYPE_NULL)
        sampleRate = 1.0;
    if (operationTable[index].arrayData)
        sampleRate = 1.0 / GetProperty("Measure Period").GetDoubleValue();
    return sampleRate;
}

CX_OPERATION_TYPE HcoviPropertySet::GetOperationType(UINT index)
{
    CX_OPERATION_TYPE type = CX_OPERATION_TYPE_NULL;
    if (index < m_numberOfOperations && index >= 0)
        type = operationTable[index].type;
    return type;
}

BOOL HcoviPropertySet::IsOperationArrayData(UINT index)
{
    BOOL arrayData = FALSE;
    if (index < m_numberOfOperations && index >= 0)
        arrayData = operationTable[index].arrayData;
    return arrayData;
}

HcoviPropertySet::HcoviPropertySet ()
{
    m_hardwareStates = NULL;
    m_slots = NULL;
    m_channels = NULL;
    m_numberOfProperties = (sizeof (propertyTable ) / sizeof (CXPropertyInfo))  - 1;
    m_numberOfOperations = (sizeof (operationTable) / sizeof (CXOperationInfo)) - 1;
}

// Copy and assignment are not allowed.
//HcoviPropertySet::HcoviPropertySet (const HcoviPropertySet& source)
//{
//    *this = source;
//}

//HcoviPropertySet& HcoviPropertySet::operator = (const HcoviPropertySet& source)
//{
//    return *this;
//}

void HcoviPropertySet::ReleaseStates ()
{
    if (m_hardwareStates)
    {
        delete [] m_hardwareStates;
        delete [] m_slots;
        delete [] m_channels;
    }
    m_hardwareStates = NULL;
    m_slots = NULL;
    m_channels = NULL;
}
HcoviPropertySet::~HcoviPropertySet ()
{
    ReleaseStates ();
}
