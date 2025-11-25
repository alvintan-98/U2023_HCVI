//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Flash information.
// Used by boxed and test head boards.
//---------------------------------------------------------------------------

#include "ViPropertySet.h"
#include "OviIDriver.h"
#include "../StepBusIo.h"
//#include "StringTranslate.h"

#define PUNITS_FORCE        1
#define PUNITS_CLAMP        2
#define PUNITS_MEASURE      3
#define PUNITS_MEASURE_I    4
#define PUNITS_MEASURE_V    5
#define PUNITS_PERIOD       6
#define PUNITS_TEMPERATURE  7
#define PVALID_FORCE        1
#define PVALID_CLAMP        2
#define PRANGE_FORCE        1
#define PRANGE_CLAMP        2
#define STEXT_CHANNEL_MODE  1
#define STEXT_MEASURE_MODE  2
#define STEXT_MEASURE_SMODE 3
#define STEXT_SWITCH_MODE   4
#define STEXT_MEASURE_RANGE 5
#define STEXT_CLAMP_RANGE   6
#define STEXT_FORCE_RANGE   7
#define STEXT_MODULATION    8
#define STEXT_CONNECTION    9
#define STEXT_CONNECTION_A 10
#define STEXT_BANDWIDTH    11
#define STEXT_SYNCBUS_LINE 12
#define STEXT_GATE         13
#define STEXT_ANALOG       14

static ViChannelState* stateProto = NULL;  // Only used for compiler prototype.

static CXPropertyInfo propertyTable [] = 
{// Name                type                 editable setable   text                units          valid          range         classification     sharedResource        offset
    "Mode",             CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_CHANNEL_MODE, 0,             0,             0,            1,                      0x0,         HS_STRUCT_OFFSET (m_mode)                          
    "Force",            CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,                  PUNITS_FORCE,  PVALID_FORCE,  PRANGE_FORCE, 1,                      0x0,         HS_STRUCT_OFFSET (m_forceDac)                      
    "Range",            CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_FORCE_RANGE,  0,             PVALID_FORCE,  0,            1,                      0x0,         HS_STRUCT_OFFSET (m_range)                         
    "Clamp Max",        CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,                  PUNITS_CLAMP,  PVALID_CLAMP,  PRANGE_CLAMP, 1,                      0x0,         HS_STRUCT_OFFSET (m_clampADac)                     
    "Clamp Min",        CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,                  PUNITS_CLAMP,  PVALID_CLAMP,  PRANGE_CLAMP, 1,                      0x0,         HS_STRUCT_OFFSET (m_clampBDac)                     
    "Clamp Range",      CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_CLAMP_RANGE,  0,             PVALID_CLAMP,  0,            1,                      0x0,         HS_STRUCT_OFFSET (m_clampRange)                    
    "Band Width",       CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_BANDWIDTH,    0,             0,             0,            1,                      0x0,         HS_STRUCT_OFFSET (m_bandWidth)                     
    "Gate",             CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_GATE,         0,             0,             0,            1,                      0x0,         HS_STRUCT_OFFSET (m_gated)                         
                                                                                                                                
    "Connection",       CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_CONNECTION,   0,             0,             0,            1,                      0x0,         HS_STRUCT_OFFSET (m_connection)                    
    "Analog Connection",CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_CONNECTION_A, 0,             0,             0,            1,                      0x0,         HS_STRUCT_OFFSET (m_analogConnection)              
    "Switch Mode",      CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_SWITCH_MODE,  0,             0,             0,            2,                      0x0,         HS_STRUCT_OFFSET (m_switchMode)                    
    "Modulation",       CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_MODULATION,   0,             0,             0,            2,                      0x0,         HS_STRUCT_OFFSET (m_modulation)                    
                                                                                                                                                 
    "Measure Mode",     CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_MEASURE_MODE, 0,             0,             0,            1,                      0x0,         HS_STRUCT_OFFSET (m_measureMode)                   
    "Measure Setup",    CX_PROPERTY_TYPE_BOOL,  FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,         HS_STRUCT_OFFSET (m_measureIsSetup)                
    "Measure Trigger",  CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_MEASURE_SMODE,0,             0,             0,            1,                      0x0,         HS_STRUCT_OFFSET (m_measureSetupMode)              
    "SyncBus Line",     CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_SYNCBUS_LINE, 0,             0,             0,            1,                      0x0,         HS_STRUCT_OFFSET (m_syncbusLine)                   
    "Voltage Measure Range", CX_PROPERTY_TYPE_ENUM, TRUE,TRUE,  STEXT_MEASURE_RANGE,0,             0,             0,            1,                      0x0,         HS_STRUCT_OFFSET (m_measureRange)                  
    "Current Measure Range", CX_PROPERTY_TYPE_ENUM,FALSE,TRUE,  STEXT_MEASURE_RANGE,0,     0,             0,            1,                              0x0,         HS_STRUCT_OFFSET (m_currentMeasureRange)           
    "Measure Samples",  CX_PROPERTY_TYPE_INT32,  TRUE,   TRUE,  0,                  0,             0,             0,            1,                      0x0,         HS_STRUCT_OFFSET (m_measureSamples)                
    "Measure Period",   CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,                  PUNITS_PERIOD, 0,             0,            1,                      0x0,         HS_STRUCT_OFFSET (m_measurePeriod)                 
                                                                                                                                                 
    "Measured Mode",    CX_PROPERTY_TYPE_ENUM,  FALSE,  FALSE,  STEXT_CHANNEL_MODE, 0,             0,             0,            2,                      0x0,         HS_STRUCT_OFFSET (m_lastMeasureMode)               
    "Measured",         CX_PROPERTY_TYPE_DOUBLE,FALSE,  FALSE,  0,                  PUNITS_MEASURE,0,             0,            2,                      0x0,         HS_STRUCT_OFFSET (m_lastMeasure)                   
    "Measured Current", CX_PROPERTY_TYPE_DOUBLE,FALSE,  FALSE,  0,                  PUNITS_MEASURE_I,0,           0,            1,                      0x0,         HS_STRUCT_OFFSET (m_lastCurrentMeasure)            
    "Measured Voltage", CX_PROPERTY_TYPE_DOUBLE,FALSE,  FALSE,  0,                  PUNITS_MEASURE_V,0,           0,            1,                      0x0,         HS_STRUCT_OFFSET (m_lastVoltageMeasure)            
    "Measured Range",   CX_PROPERTY_TYPE_ENUM,  FALSE,  FALSE,  STEXT_MEASURE_RANGE,0,             0,             0,            2,                      0x0,         HS_STRUCT_OFFSET (m_lastMeasureRange)              
    "Measured Samples", CX_PROPERTY_TYPE_INT32, FALSE,  FALSE,  0,                  0,             0,             0,            2,                      0x0,         HS_STRUCT_OFFSET (m_averageCount)                  
    "Measured Period",  CX_PROPERTY_TYPE_DOUBLE,FALSE,  FALSE,  0,                  PUNITS_PERIOD, 0,             0,            2,                      0x0,         HS_STRUCT_OFFSET (m_lastMeasurePeriod)             
                                                                                                                                                 
    "Force Relay",      CX_PROPERTY_TYPE_RELAY_OC,FALSE, TRUE,  0,                  0,             0,             0,            1,                      0x0,         HS_STRUCT_OFFSET (m_relays[VI_RELAY_FORCE])        
    "Sense Relay",      CX_PROPERTY_TYPE_RELAY_OC,FALSE, TRUE,  0,                  0,             0,             0,            1,                      0x0,         HS_STRUCT_OFFSET (m_relays[VI_RELAY_SENSE])        
    "Analog Force Relay",CX_PROPERTY_TYPE_RELAY_OC,FALSE,TRUE,  0,                  0,             0,             0,            1,                      0x0,         HS_STRUCT_OFFSET (m_relays[VI_RELAY_ANALOG_FORCE]) 
    "Analog Sense Relay",CX_PROPERTY_TYPE_RELAY_OC,FALSE,TRUE,  0,                  0,             0,             0,            1,                      0x0,         HS_STRUCT_OFFSET (m_relays[VI_RELAY_ANALOG_SENSE]) 
    "VM Relay",         CX_PROPERTY_TYPE_RELAY_OC,FALSE, TRUE,  0,                  0,             0,             0,            1,                      0x0,         HS_STRUCT_OFFSET (m_relays[VI_RELAY_ANALOG_SWITCH])
    "Calibration Relay",CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                      0x0,         HS_STRUCT_OFFSET (m_relays[VI_RELAY_CALIBRATION])  
    "CBit",             CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,            1,                      0x0,         HS_STRUCT_OFFSET (m_relays[VI_RELAY_CBITS])        
    "Local Ground Sense",CX_PROPERTY_TYPE_RELAY_OC, TRUE,TRUE,  0,                  0,             0,             0,            1,                      0xFFFF,      HS_STRUCT_OFFSET (m_localGroundSense)              
                                                                                                                                                 
    "Clamp Alarm Plus", CX_PROPERTY_TYPE_BOOL,  FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,         HS_STRUCT_OFFSET (m_clampAlarmPlus)                
    "Clamp Alarm Minus",CX_PROPERTY_TYPE_BOOL,  FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,         HS_STRUCT_OFFSET (m_clampAlarmMinus)               
    "Temperature Alarm",CX_PROPERTY_TYPE_BOOL,  FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,         HS_STRUCT_OFFSET (m_temperatureAlarms)             
    "Board Temperature",CX_PROPERTY_TYPE_DOUBLE,FALSE,  FALSE,  0,                  PUNITS_TEMPERATURE, 0,        0,            1,                      0x0,         HS_STRUCT_OFFSET (m_boardTemperature)              
    "FIFO Count"       ,CX_PROPERTY_TYPE_INT32 ,FALSE,  FALSE,  0,                  0,             0,             0,            1,                      0x0,         HS_STRUCT_OFFSET (m_FIFOCount)                     
                                                                                                                                
    "Analog Force Line",CX_PROPERTY_TYPE_ENUM,  FALSE,  FALSE,  STEXT_ANALOG,       0,             0,             0,            1,                      0x0,         HS_STRUCT_OFFSET (m_analogForceLine)               
    "Analog Sense Line",CX_PROPERTY_TYPE_ENUM,  FALSE,  FALSE,  STEXT_ANALOG,       0,             0,             0,            1,                      0x0,         HS_STRUCT_OFFSET (m_analogSenseLine)               

    "Is Vi16B",         CX_PROPERTY_TYPE_BOOL,  FALSE,  FALSE,  0,                  0,             0,             0,            2,                      0x0,         HS_STRUCT_OFFSET (m_isVi16B)                       
    "Vi16B Extended",   CX_PROPERTY_TYPE_BOOL,   TRUE,   TRUE,  0,                  0,             0,             0,            1,                      0x0,         HS_STRUCT_OFFSET (m_vi16BExtended)                 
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

static const char* switchModeStrings[] =
{
    "Gate",
    "Hot",
    NULL
};

static const char* gateStrings[] =
{
    "On",
    "Off",
    NULL
};

static const char* bandwidthStrings[] =
{
    "Low",
    "High",
    "Default",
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

static const char* modulationStrings[] =
{
    "Normal",
    "Inverted",
    "None",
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
    "44 V",
    "16 V",
    "8 V",
    "4 V",
    "2 V",
    "0 V",
    "1 A",
    "100 mA",
    "50 mA",
    "5 mA",
    "500 uA",
    "50 uA",
    "5 uA",
    "Auto",     // If you see this, then there is an error in the driver.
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

int ViPropertySet::ConnectionList (char* text)
{   // Remote Hiz for OVIs only.
    char* place = text;
    int count = 0, i;
    for (i = 0 ; connectionStrings[i] ; i++)
    {
        if (strcmp (connectionStrings[i], connectionStrings[VI_REMOTE_HIZ]) ||
            ViIsOvi(m_slots[0]))
        {
            strcpy (place, connectionStrings[i]);
            place += strlen (connectionStrings[i]);
            *place++ = '\n';
            count++;
        }
    }
    *place = '\0';
    return count;
}

int ViPropertySet::ConnectionList (char* text, BOOL analog)
{
    if (m_channelCount == 0)
        return WholeList (text, connectionStrings);
    char* place = text;
    int count = 0;
    if (analog)
    {
        if (m_channels[0] <= 2)
        {
            if (m_editState.m_connection == VI_DISCONNECTED)
                return ConnectionList (text);
            strcpy (place, connectionStrings[m_editState.m_connection]);
            place += strlen (connectionStrings[m_editState.m_connection]);
            *place++ = '\n';
            count++;
        }
    }
    else
    {
        if (m_editState.m_analogConnection == VI_DISCONNECTED)
            return ConnectionList (text);
        strcpy (place, connectionStrings[m_editState.m_analogConnection]);
        place += strlen (connectionStrings[m_editState.m_analogConnection]);
        *place++ = '\n';
        count++;
    }
          
    strcpy (place, connectionStrings[VI_DISCONNECTED]);
    place += strlen (connectionStrings[VI_DISCONNECTED]);
    *place++ = '\n';
    *place = '\0';
    count++;
    return count;
}

int ViPropertySet::ForceModeList (char* text)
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

int ViPropertySet::ForceRangeList(char* text)
{
    if (m_channelCount == 0)
        return WholeList (text, rangeStrings);
    char* place = text;
    int i;
    int count = 0;
    int iStart = 0;
    int iEnd = VI_RANGE_MAX;
    if (m_editState.m_mode == VI_MODE_CURRENT)
        iStart = VI_RANGE_1A;
    else
        iEnd = VI_RANGE_0V;

    for (i = iStart ; i < iEnd ; i++)
        if (ViIsRangeValid(m_slots[0], (VI_RANGES) i))
        {
            strcpy (place, rangeStrings[i]);
            place += strlen (rangeStrings[i]);
            *place++ = '\n';
            count++;
        }
    *place = '\0';
    return count;
}

int ViPropertySet::ClampRangeList(char* text)
{
    if (m_channelCount == 0)
        return WholeList (text, rangeStrings);
    char* place = text;
    int i;
    int count = 0;
    BOOL rangeValid;
    int iStart = 0;
    int iEnd = VI_RANGE_MAX;
    if (m_editState.m_mode == VI_MODE_CURRENT)
        iEnd = VI_RANGE_0V;
    else
        iStart = VI_RANGE_1A;

    for (i = iStart ; i < iEnd ; i++)
    {
        if (m_editState.m_mode != VI_MODE_CURRENT)
            rangeValid = ViIsRangeValid(m_slots[0], (VI_RANGES) i);
        else
            rangeValid = ViIsVRangeValid(m_slots[0], (VI_RANGES) i);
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

int ViPropertySet::MeasureRangeList(char* text)
{
    if (m_channelCount == 0)
        return WholeList (text, rangeStrings);
    char* place = text;
    int i;
    int count = 0;
    BOOL rangeValid;
    int iStart = 0;
    int iEnd = VI_RANGE_MAX;
    if (m_editState.m_measureMode == VI_MODE_CURRENT)
        iStart = VI_RANGE_1A;
    else
        iEnd = VI_RANGE_0V;

    for (i = iStart ; i < iEnd ; i++)
    {
        if (m_editState.m_measureMode == VI_MODE_CURRENT)
            rangeValid = ViIsRangeValid(m_slots[0], (VI_RANGES) i);
        else
            rangeValid = ViIsMVRangeValid(m_slots[0], (VI_RANGES) i);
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

int ViPropertySet::CreateSpecialText(char* text, int id)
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
    case STEXT_GATE:
        count = WholeList(text, gateStrings);
        break;
    case STEXT_BANDWIDTH:
        count = WholeList(text, bandwidthStrings);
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
        count = MeasureRangeList(text);
        break;
    case STEXT_MODULATION:
        count = WholeList(text, modulationStrings);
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
    default:
        count = CXPropertySet::CreateSpecialText(text, id);
        break;
    }
    return count;
}

char* ViPropertySet::SpecialTextForValue (char* text, int id, int item)
{
    switch (id)
    {
    case STEXT_CHANNEL_MODE:
    case STEXT_MEASURE_MODE:
        GetSpecialText(text, channelModeStrings, item);
        break;
    case STEXT_GATE:
        GetSpecialText(text, gateStrings, item);
        break;
    case STEXT_BANDWIDTH:
        GetSpecialText(text, bandwidthStrings, item);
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
        GetSpecialText(text, rangeStrings, item);
        break;
    case STEXT_MODULATION:
        GetSpecialText(text, modulationStrings, item);
        break;
    case STEXT_CONNECTION:
    case STEXT_CONNECTION_A:
        GetSpecialText(text, connectionStrings, item);
        break;
    case STEXT_SYNCBUS_LINE:
        GetSpecialText(text, syncbusStrings, item);
        break;
    case STEXT_ANALOG:
        GetSpecialText(text, analogStrings, item);
        break;
    }
    return text;
}

int ViPropertySet::EvaluateSpecialText(const char* text, int id)
{
    int item = -1;
    switch (id)
    {
    case STEXT_CHANNEL_MODE:
    case STEXT_MEASURE_MODE:
        item = TranslateSpecialText(text, channelModeStrings);
        break;
    case STEXT_GATE:
        item = TranslateSpecialText(text, gateStrings);
        break;
    case STEXT_BANDWIDTH:
        item = TranslateSpecialText(text, bandwidthStrings);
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
        item = TranslateSpecialText(text, rangeStrings);
        break;
    case STEXT_MODULATION:
        item = TranslateSpecialText(text, modulationStrings);
        break;
    case STEXT_CONNECTION:
    case STEXT_CONNECTION_A:
        item = TranslateSpecialText(text, connectionStrings);
        break;
    case STEXT_SYNCBUS_LINE:
        item = TranslateSpecialText(text, syncbusStrings);
        break;
    }
    return item;
}

STI_UNITS ViPropertySet::TranslateDisplayUnits (VI_RANGES range)
{
    STI_UNITS measureUnits = U_V;
    if (range > VI_RANGE_0V)
    {
        measureUnits = U_uA;
        if (range == VI_RANGE_100MA || range == VI_RANGE_50MA || range == VI_RANGE_5MA)
            measureUnits = U_mA;
        else if (range == VI_RANGE_1A)
            measureUnits = U_A;
    }
    return measureUnits;
}

STI_UNITS ViPropertySet::ForceUnits(BOOL display)
{
    STI_UNITS units = U_V;
    if (m_editState.m_mode == VI_MODE_CURRENT)
        units = U_A;
    if (display)
        units = TranslateDisplayUnits (m_editState.m_range);
    return units;
}

STI_UNITS ViPropertySet::ClampUnits(BOOL display)
{
    STI_UNITS units = U_A;
    if (m_editState.m_mode == VI_MODE_CURRENT)
        units = U_V;
    if (display)
        units = TranslateDisplayUnits (m_editState.m_clampRange);
    return units;
}

STI_UNITS ViPropertySet::LastMeasureUnits(BOOL display)
{
    STI_UNITS units = U_V;
    if (m_channelCount && IsHardwarePtrValid(0))
    {
        if (m_hardwareStates[0]->m_lastMeasureMode == VI_MODE_CURRENT)
            units = U_A;
        if (display)
            units = TranslateDisplayUnits (m_hardwareStates[0]->m_lastMeasureRange);
    }
    return units;
}

STI_UNITS ViPropertySet::LastVoltageMeasureUnits(BOOL display)
{
    STI_UNITS units = U_V;
    if (m_channelCount && IsHardwarePtrValid(0))
        if (display)
            units = TranslateDisplayUnits (m_hardwareStates[0]->m_lastVoltageMeasureRange);
    return units;
}

STI_UNITS ViPropertySet::LastCurrentMeasureUnits(BOOL display)
{
    STI_UNITS units = U_A;
    if (m_channelCount && IsHardwarePtrValid(0))
        if (display)
            units = TranslateDisplayUnits (m_hardwareStates[0]->m_lastCurrentMeasureRange);
    return units;
}

STI_UNITS ViPropertySet::GetUnits (BOOL display, int id)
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
    case PUNITS_TEMPERATURE:
        units = U_deg_C;
        break;
    default:
        units = CXPropertySet::GetUnits(display, id);
        break;
    }
    return units;
}

BOOL ViPropertySet::ForceValue ()
{
    StiMessageList* messageList = GetMessageList();
    SetMessageList (NULL);
    double range = ViGetRangeValue(m_editState.m_range);
    BOOL valid = ViCheckMagnitude(m_editState.m_forceDac, range);
    if (m_editState.m_mode == VI_MODE_CURRENT)
    {
        valid &= ViCheckVi16BCurrentMagnitude(m_slots[0], m_channels[0], m_editState.m_forceDac);
        valid &= ViCheckVi16BClamps(m_slots[0], m_channels[0], m_editState.m_clampADac, m_editState.m_clampBDac);
    }
    else
        valid &= ViCheckVi16BVoltageMagnitude(m_slots[0], m_channels[0], m_editState.m_forceDac);
    SetMessageList (messageList);
    return valid;
}

BOOL ViPropertySet::ClampValue ()
{
    StiMessageList* messageList = GetMessageList();
    SetMessageList (NULL);
    double range = ViGetRangeValue(m_editState.m_clampRange);
    BOOL valid = ViCheckClamps(m_editState.m_clampADac, m_editState.m_clampBDac, range, range);
    SetMessageList (messageList);
    return valid;
}

BOOL ViPropertySet::IsValidEditValue (int id)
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

double ViPropertySet::GetFloatRange (BOOL minimum, int id)
{
    double range = INVALID_FLOAT;
    switch (id)
    {
    case PRANGE_FORCE:
        range = ViGetRangeValue(m_editState.m_range);
        if (minimum)
            range = - range;
        break;
    case PRANGE_CLAMP:
        range = ViGetRangeValue(m_editState.m_clampRange);
        if (minimum)
            range = - range;
        break;
    }
    return range;
}

BOOL ViPropertySet::CreateSet (UINT* slots, UINT* channels, UINT count)
{
    BOOL success = TRUE;
    StiViBoard* board;
    ReleaseStates ();
    m_hardwareStates = new ViChannelState* [count];
    m_slots          = new UINT [count];
    m_channels       = new UINT [count];
    m_channelCount   = count;
    for (UINT i = 0 ; i < count ; i++)
    {
        m_hardwareStates[i] = NULL;
        m_slots[i] = 0;
        m_channels[i] = 0;
        board = ViGetTestHeadBoard(slots[i]);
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

BOOL ViPropertySet::CreateSet(PGID_HANDLE pinGroupId)
{
    return CXPropertySet::CreateSet(pinGroupId);
}

BOOL ViPropertySet::CreateSet(const char* pinGroupName)
{
    return CXPropertySet::CreateSet(pinGroupName);
}

char* ViPropertySet::GetEditPointer(int offset)
{
    char* pointer = (char*) &m_editState + offset;
    return pointer;
}

char* ViPropertySet::GetStoredPointer(int offset)
{
    char* pointer = (char*) &m_storedState + offset;
    return pointer;
}

char* ViPropertySet::GetHardwarePointer(UINT channelIndex, int offset)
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

BOOL ViPropertySet::IsHardwarePtrValid(UINT channelIndex)
{
    BOOL valid = FALSE;
    if (m_hardwareStates)
        if (channelIndex < m_channelCount)
            if (m_hardwareStates[channelIndex])
                valid = TRUE;
    return valid;
}

char* ViPropertySet::GetPhysicalName(UINT channelIndex, char* text)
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

void ViPropertySet::EditHardwareState()
{   // Hardware(0) goes into edit
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_editState, m_hardwareStates[0], sizeof(m_storedState));
}

void ViPropertySet::EditStoredState()
{   // Stored goes into edit
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_editState, &m_storedState, sizeof(m_storedState));
}

void ViPropertySet::StoreEditState()
{   // Edit goes into stored
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_storedState, &m_editState, sizeof(m_storedState));
}

void ViPropertySet::StoreHardwareState()
{   // Hardware(0) goes into stored
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_storedState, m_hardwareStates[0], sizeof(m_storedState));
}

void ViPropertySet::TestEditState()
{
    if (m_channelCount)
        ViTestAndUpdateState (m_slots[0], m_channels[0], m_editState);
}

void ViPropertySet::GotoEditState()
{
    for (UINT i = 0 ; i < m_channelCount ; i++)
        ViGotoStoredState (m_slots[i], m_channels[i], m_editState);
}

void ViPropertySet::GotoStoredState()
{
    for (UINT i = 0 ; i < m_channelCount ; i++)
        ViGotoStoredState (m_slots[i], m_channels[i], m_storedState);
}

CXPropertyInfo* ViPropertySet::LookupInfo (const char* propertyName)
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

CXProperty ViPropertySet::GetProperty(UINT index)
{
    CXPropertyInfo* info = NULL;
    if (index < m_numberOfProperties)
        info = &propertyTable[index];
    CXProperty prop (*this, *info, 0);
    return prop;
}

CXProperty ViPropertySet::GetProperty(const char* property)
{
    UINT index = GetPropertyIndex (property);
    CXPropertyInfo* info = NULL;
    if (index < m_numberOfProperties)
        info = &propertyTable[index];
    CXProperty prop (*this, *info, 0);
    return prop;
}

BOOL ViPropertySet::IsProperty(const char* property)
{
    return GetPropertyIndex(property) < m_numberOfProperties;
}

BOOL ViPropertySet::IsOperation(const char* operation)
{
    return GetOperationIndex(operation) < m_numberOfOperations;
}

UINT ViPropertySet::GetPropertyIndex(const char* propertyName)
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

void ViPropertySet::DoOperation(UINT operationIndex, void* data, int countPerChannel)
{
    double* doubleData = (double*) data;
    if (operationIndex == VI_OPER_INITIALIZE)
    {
        ViChannelInit(m_slots, m_channels, m_channelCount);
        EditHardwareState();
        return;
    }
    for (UINT i = 0 ; i < m_channelCount ; i++)
    {
        switch (operationIndex)
        {
        case VI_OPER_ALARMS:
            ViSyncShadow(m_slots[i]);
            break;
        case VI_OPER_MEASURE:
            ViMeasureSetup(m_slots[i], m_channels[i], 0, m_editState.m_measureMode, m_editState.m_measureSetupMode, m_editState.m_measureSamples, m_editState.m_measurePeriod, m_editState.m_syncbusLine, TRUE);
            ViReadMeasured(m_slots[i], &(doubleData[i * countPerChannel]), countPerChannel);
            break;
        case VI_OPER_MEASURE_AVERAGE:
            ViMeasureSetup(m_slots[i], m_channels[i], 0, m_editState.m_measureMode, m_editState.m_measureSetupMode, m_editState.m_measureSamples, m_editState.m_measurePeriod, m_editState.m_syncbusLine, TRUE);
            doubleData[i] = ViReadMeasuredAverage(m_slots[i], m_editState.m_measureSamples);
            break;
        case VI_OPER_READ:
            ViReadMeasured(m_slots[i], &(doubleData[i * countPerChannel]), countPerChannel);
            break;
        case VI_OPER_READ_AVERAGE:
            doubleData[i] = ViReadMeasuredAverage(m_slots[i], m_editState.m_measureSamples);
            break;
        }
    }
}

void ViPropertySet::DoOperation(const char* operation, void* data, int countPerChannel)
{
    DoOperation (GetOperationIndex(operation), data, countPerChannel);
}

char* ViPropertySet::MakeResultString(UINT channelIndex, char* text, double value, BOOL display, BOOL unitDisplay)
{
    STI_UNITS units = GetUnits(display, PUNITS_MEASURE);
    return CXProperty::MakeFloatString(text, value, units, display, unitDisplay);
}

UINT ViPropertySet::GetOperationIndex(const char* operationName)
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

const char* ViPropertySet::GetPropertyName(UINT index)
{
    const char* name = NULL;
    if (index < m_numberOfProperties && index >= 0)
        name = propertyTable[index].propertyName;
    return name;
}

const char* ViPropertySet::GetOperationName(UINT index)
{
    const char* name = NULL;
    if (index < m_numberOfOperations && index >= 0)
        name = operationTable[index].operationName;
    return name;
}

UINT ViPropertySet::GetOperationDataSize(UINT index)
{
    UINT dataSize = 0;
    if (index < m_numberOfOperations && index >= 0)
        dataSize = operationTable[index].dataSize;
    return dataSize;
}

int ViPropertySet::GetOperationSampleCount(UINT index)
{
    int sampleCount = 0;
    if (operationTable[index].type != CX_OPERATION_TYPE_NULL)
        sampleCount = 1;
    if (operationTable[index].arrayData)
        sampleCount = GetProperty("Measure Samples").GetIntValue();
    return sampleCount;
}

double ViPropertySet::GetOperationSampleRate(UINT index)
{
    double sampleRate = 1.0;
    if (operationTable[index].type != CX_OPERATION_TYPE_NULL)
        sampleRate = 1.0;
    if (operationTable[index].arrayData)
        sampleRate = 1.0 / GetProperty("Measure Period").GetDoubleValue();
    return sampleRate;
}

CX_OPERATION_TYPE ViPropertySet::GetOperationType(UINT index)
{
    CX_OPERATION_TYPE type = CX_OPERATION_TYPE_NULL;
    if (index < m_numberOfOperations && index >= 0)
        type = operationTable[index].type;
    return type;
}

BOOL ViPropertySet::IsOperationArrayData(UINT index)
{
    BOOL arrayData = FALSE;
    if (index < m_numberOfOperations && index >= 0)
        arrayData = operationTable[index].arrayData;
    return arrayData;
}

ViPropertySet::ViPropertySet ()
{
    m_hardwareStates = NULL;
    m_slots = NULL;
    m_channels = NULL;
    m_numberOfProperties = (sizeof (propertyTable ) / sizeof (CXPropertyInfo))  - 1;
    m_numberOfOperations = (sizeof (operationTable) / sizeof (CXOperationInfo)) - 1;
}

// Copy and assignment are not allowed.
//ViPropertySet::ViPropertySet (const ViPropertySet& source)
//{
//    *this = source;
//}

//ViPropertySet& ViPropertySet::operator = (const ViPropertySet& source)
//{
//    return *this;
//}

void ViPropertySet::ReleaseStates ()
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
ViPropertySet::~ViPropertySet ()
{
    ReleaseStates ();
}
