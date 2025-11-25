//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Flash information.
// Used by boxed and test head boards.
//---------------------------------------------------------------------------

#include "QfviPropertySet.h"
#include "QfviIDriver.h"
#include "Qfvi.h"
#ifndef WIN32
#include "InitTester.h"
#endif
#include "../StepBusIo.h"
//#include "StringTranslate.h"

#define PUNITS_FORCE        1
#define PUNITS_CLAMP        2
#define PUNITS_MEASURE      3
#define PUNITS_PERIOD       4
#define PUNITS_COMP         5
#define PUNITS_MEASUREV     6
#define PUNITS_MEASUREI     7
#define PUNITS_LASTMEASUREV 9
#define PUNITS_LASTMEASUREI 10
#define PUNITS_BANDWIDTH    8
#define PUNITS_TEMPERATURE  11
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
#define STEXT_SYNCBUS_LINE 11
#define STEXT_PARALLEL_STATE 12
#define STEXT_GATE			 13
#define STEXT_RAIL			 14
#define STEXT_GATEOFF_MODE	 15
#define STEXT_OFFON		 16

static QfviChannelState* stateProto = NULL;  // Only used for compiler prototype.

static CXPropertyInfo propertyTable [] = 
{// Name                type                 editable setable   text                units          valid          range				classification      sharedResource     offset
	
    "Mode",             CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_CHANNEL_MODE, 0,             0,             0,   				1,                       0x0,           HS_STRUCT_OFFSET (m_mode)                            
    "Force",            CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,                  PUNITS_FORCE,  PVALID_FORCE,  PRANGE_FORCE,   	1,                   0x0,           HS_STRUCT_OFFSET (m_ic_forceDac)                        
    "Range",            CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,					PUNITS_FORCE,  PVALID_FORCE,  PRANGE_FORCE,		1,     /*ic*/     0x0,             	HS_STRUCT_OFFSET (m_ic_range)                           
    "Clamp Max",        CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,                  PUNITS_CLAMP,  PVALID_CLAMP,  PRANGE_CLAMP,   	1,                   0x0,           HS_STRUCT_OFFSET (m_ic_clampHiDac)                      
    "Clamp Min",        CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,                  PUNITS_CLAMP,  PVALID_CLAMP,  PRANGE_CLAMP,		1,                   0x0,           HS_STRUCT_OFFSET (m_ic_clampLoDac)                      
    "Clamp Range",      CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,                  PUNITS_CLAMP,  PVALID_CLAMP,  PRANGE_CLAMP,		1,     /*ic*/  	     0x0,           HS_STRUCT_OFFSET (m_ic_clampRange)                      
    "Gate",		        CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_GATE,         0,             0,             0,   				1,                   0x0,           HS_STRUCT_OFFSET (m_gated)                          
                                                                                                                                                       
    "Connection",       CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_CONNECTION,   0,             0,             0,   				1,                   0x0,           HS_STRUCT_OFFSET (m_connection)                      
    "Bandwidth", 		CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,                  PUNITS_BANDWIDTH,   0,             0,               1,                      0x0,           HS_STRUCT_OFFSET (m_bandwidth)                                                                                                                                                                      
    "Loop Gain", 		CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,                  0,   0,             0,               1,                      0x0,           HS_STRUCT_OFFSET (m_loopGain)                                                                                                                                                                      
                                                                                                                                                          
																			  
    "Measure Mode",     CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_MEASURE_MODE, 0,             0,             0,   				1,                   0x0,           HS_STRUCT_OFFSET (m_measureMode)                     
    "Measure Setup",    CX_PROPERTY_TYPE_BOOL,  FALSE,  FALSE,  0,                  0,             0,             0,   				1,                   0x0,           HS_STRUCT_OFFSET (m_measureIsSetup)                 
    "Measure Trigger",  CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_MEASURE_SMODE,0,             0,             0,   				1,                   0x0,           HS_STRUCT_OFFSET (m_measureSetupMode)               
    "SyncBus Line",     CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_SYNCBUS_LINE, 0,             0,             0,   				1,                   0x0,           HS_STRUCT_OFFSET (m_measureSyncbusLine)              
    "Voltage Measure Range", CX_PROPERTY_TYPE_DOUBLE, TRUE,TRUE,  0,				PUNITS_MEASUREV,  PVALID_FORCE,  PRANGE_FORCE,		1,                   0x0,           HS_STRUCT_OFFSET (m_ic_measureRange) 		             
    "Current Measure Range", CX_PROPERTY_TYPE_DOUBLE, TRUE,TRUE,  0,				PUNITS_MEASUREI,  PVALID_FORCE,  PRANGE_FORCE,		1,             	     0x0,           HS_STRUCT_OFFSET (m_ic_currentMeasureRange) 
    "Measure Samples",  CX_PROPERTY_TYPE_INT32,  TRUE,   TRUE,  0,                  0,             0,             0,   				1,                   0x0,           HS_STRUCT_OFFSET (m_measureSamples)                 
    "Measure Period",   CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,                  PUNITS_PERIOD, 0,             0,				1,                   0x0,           HS_STRUCT_OFFSET (m_measurePeriod)                  

	"User Rail Max",        CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,         0,             0,             0,   				1,                   0x0,           HS_STRUCT_OFFSET (m_ic_posRail)   		           
	"User Rail Min",        CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,         0,             0,             0,   				1,                   0x0,           HS_STRUCT_OFFSET (m_ic_negRail)           		   

    "Measured Mode",    CX_PROPERTY_TYPE_ENUM,  FALSE,  FALSE,  STEXT_CHANNEL_MODE, 0,             0,             0,   				1,                   0x0,           HS_STRUCT_OFFSET (m_lastMeasureMode)                 
    "Measured",         CX_PROPERTY_TYPE_DOUBLE,FALSE,  FALSE,  0,                  PUNITS_MEASURE,0,             0,				1,                   0x0,           HS_STRUCT_OFFSET (m_lastMeasure)                    
    "Measured Voltage",         CX_PROPERTY_TYPE_DOUBLE,FALSE,  FALSE,  0,                  PUNITS_LASTMEASUREV,0,             0,				1,                   0x0,           HS_STRUCT_OFFSET (m_ic_lastVoltageMeasure)                    
    "Measured Current",         CX_PROPERTY_TYPE_DOUBLE,FALSE,  FALSE,  0,                  PUNITS_LASTMEASUREI,0,             0,				1,                   0x0,           HS_STRUCT_OFFSET (m_ic_lastCurrentMeasure)                    

	"Measured Range",    CX_PROPERTY_TYPE_DOUBLE, FALSE,FALSE,  0,				PUNITS_FORCE,  PVALID_FORCE,  PRANGE_FORCE, 				1,   /*ic*/  	     0x0,           HS_STRUCT_OFFSET (m_ic_lastMeasureRange)               

    "Measured Samples", CX_PROPERTY_TYPE_INT32, FALSE,  FALSE,  0,                  0,             0,             0,				1,                   0x0,           HS_STRUCT_OFFSET (m_averageCount)                   
    "Measured Period",  CX_PROPERTY_TYPE_DOUBLE,FALSE,  FALSE,  0,                  PUNITS_PERIOD, 0,             0,   				1,                   0x0,           HS_STRUCT_OFFSET (m_lastMeasurePeriod)              
                                                                                                                                                     
    "High Force Relay",      CX_PROPERTY_TYPE_RELAY_OC,FALSE, TRUE,  0,                  0,             0,             0,   		1,                   0x0,           HS_STRUCT_OFFSET (m_relays[QFVI_RELAY_FORCE_H])
    "Low Force Relay",      CX_PROPERTY_TYPE_RELAY_OC,FALSE, TRUE,  0,                  0,             0,             0,   			1,                   0x0,           HS_STRUCT_OFFSET (m_relays[QFVI_RELAY_FORCE_L])
    "High Sense Relay",      CX_PROPERTY_TYPE_RELAY_OC,FALSE, TRUE,  0,                  0,             0,             0,   		1,                   0x0,           HS_STRUCT_OFFSET (m_relays[QFVI_RELAY_HS]) 		    
    "Low Sense Relay",      CX_PROPERTY_TYPE_RELAY_OC,FALSE, TRUE,  0,                  0,             0,             0,   			1,                   0x0,           HS_STRUCT_OFFSET (m_relays[QFVI_RELAY_LS])       	
    "Ground Relay",      CX_PROPERTY_TYPE_RELAY_OC,FALSE, TRUE,  0,                  0,             0,             0,   			1,                   0x0,           HS_STRUCT_OFFSET (m_relays[QFVI_RELAY_GND_COMM])       	
    "Local High Sense Relay",      CX_PROPERTY_TYPE_RELAY_OC,FALSE, TRUE,  0,                  0,             0,             0,   			1,                   0x0,           HS_STRUCT_OFFSET (m_relays[QFVI_RELAY_LOCAL_HS])       	
    "Local Low Sense Relay",      CX_PROPERTY_TYPE_RELAY_OC,FALSE, TRUE,  0,                  0,             0,             0,   			1,                   0x0,           HS_STRUCT_OFFSET (m_relays[QFVI_RELAY_LOCAL_LS])       	
    "Ammeter Compensation",      CX_PROPERTY_TYPE_RELAY_OC,FALSE, TRUE,  0,                  0,             0,             0,   			1,                   0x0,           HS_STRUCT_OFFSET (m_ampMeterCompensation)       	
    "HF Calibration Relay",CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,   			1,                   0x0,           HS_STRUCT_OFFSET (m_relays[QFVI_RELAY_FORCE_CAL_H]) 
    "LF Calibration Relay",CX_PROPERTY_TYPE_RELAY_OC, TRUE, TRUE,  0,                  0,             0,             0,   			1,                   0x0,           HS_STRUCT_OFFSET (m_relays[QFVI_RELAY_FORCE_CAL_L]) 
                                                                                                                                                     
    "Clamp Alarm Plus",   CX_PROPERTY_TYPE_BOOL,  FALSE,  FALSE,  0,                  0,             0,             0,   				1,               0x0,           HS_STRUCT_OFFSET (m_clampAlarmPlus)                  
    "Clamp Alarm Minus",  CX_PROPERTY_TYPE_BOOL,  FALSE,  FALSE,  0,                  0,             0,             0,   				1,               0x0,           HS_STRUCT_OFFSET (m_clampAlarmMinus)                 
    "Gate Alarm", CX_PROPERTY_TYPE_BOOL,  FALSE,  FALSE,  0,                  0,             0,             0,   				1,               0x0,           HS_STRUCT_OFFSET (m_temperatureAlarm)               
    "Duty Cycle Alarm", CX_PROPERTY_TYPE_BOOL,  FALSE,  FALSE,  0,                  0,             0,             0,   				1,               0x0,           HS_STRUCT_OFFSET (m_dutyAlarm)                   

	"Pulse Period",        CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,      0,             0,             0,   				1,                       0x0,           HS_STRUCT_OFFSET (gateOnTime)   		           
    "FIFO Count", 		   CX_PROPERTY_TYPE_INT32, FALSE,  FALSE,  0,                  0,             0,             0,				1,                   0x0,           HS_STRUCT_OFFSET (m_fifoCount)                   

    "Measure Filter",	    CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_OFFON,         0,             0,             0,   				1,                   0x0,           HS_STRUCT_OFFSET (m_measureFilter)
    "Rail Auto Mode",	    CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_RAIL,         0,             0,             0,   				1,                   0x0,           HS_STRUCT_OFFSET (m_railAutoMode)
	"Interconnect Mode",	 CX_PROPERTY_TYPE_STRING,   FALSE, FALSE,  0,         0,             0,             0,   				1,                   0x0,           HS_STRUCT_OFFSET (m_interconnectText)
	"Board Temperature",        CX_PROPERTY_TYPE_DOUBLE, FALSE,   FALSE,  0,         PUNITS_TEMPERATURE,             0,             0,   				1,                   0x0,           HS_STRUCT_OFFSET (m_boardTemperature)   		           
    "Gate Off Mode",    CX_PROPERTY_TYPE_ENUM,  TRUE,  TRUE,  STEXT_GATEOFF_MODE, 0,             0,             0,   				1,                   0x0,           HS_STRUCT_OFFSET (m_gateOffMode)                 
    "Voltage Supply Mode",    CX_PROPERTY_TYPE_ENUM,  FALSE,  FALSE,  STEXT_OFFON, 0,             0,             0,   				1,                   0x0,           HS_STRUCT_OFFSET (m_disableExpertDutyCycle)                 
	"Positive Power Supply Voltage",        CX_PROPERTY_TYPE_DOUBLE, FALSE,   FALSE,  0,      0,             0,             0,   				1,                      0x0,           HS_STRUCT_OFFSET (m_posRailDac)   		           
	"Negative Power Supply Voltage",        CX_PROPERTY_TYPE_DOUBLE, FALSE,   FALSE,  0,        0,             0,             0,   				1,                   0x0,           HS_STRUCT_OFFSET (m_negRailDac)           		   
	""
};

static CXOperationInfo operationTable [] = 
{// Name                type                        Data size
    "Initialize",       CX_OPERATION_TYPE_NULL,     0,  FALSE,  
    "UpdateAlarms",     CX_OPERATION_TYPE_NULL,     0,  FALSE,
    "Measure",          CX_OPERATION_TYPE_DOUBLE,   8,  TRUE,
    "MeasureAveraged",  CX_OPERATION_TYPE_DOUBLE,   8,  FALSE,
    "Pulse Ready",      CX_OPERATION_TYPE_NULL,     0,  FALSE,  
    "Create Pulse",     CX_OPERATION_TYPE_NULL,     0,  FALSE,  
    ""
};

static const char* gateStrings[] =
{
    "On",
    "Off",
	"N/A",
    NULL
};

static const char* offonStrings[] =
{
    "Off",
    "On",
	"N/A",
    NULL
};


static const char* railStrings[] =
{
    "Expert",
    "Automatic",
	"N/A",
    NULL
};

static const char* switchModeStrings[] =
{
    "Gate",
    "Hot",
	"N/A",
    NULL
};

static const char* measureModeStrings[] =
{
    "Internal",
    "Async Trigger",
    "Sync",
	"N/A",
    NULL
};

static const char* channelModeStrings[] =
{
    "Voltage",
    "Current",
    "Positive Rail",
    "Negative Rail",
	"N/A",
	"N/A",
	"N/A",
    NULL
};

static const char* gateoffModeStrings[] =
{
    "HIZ",
    "LOWZ",
	"N/A",
	"N/A",
    NULL
};

static const char* connectionStrings[] =
{
    "Local",
    "Remote",
    "VM",
    "Disconnected",
	"N/A",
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
    "60 V",
    "25 V",
    "10 V",
    "5 V",
    "2.5 V",
	"1 V",
    "5 A",
    "500 mA",
    "50 mA",
    "5 mA",
    "500 uA",
    "50 uA",
    "5 uA",
	"N/A",
	"N/A",
    NULL
};

int QfviPropertySet::ForceModeList (char* text)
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

int QfviPropertySet::MeasureModeList (char* text)
{
    char* place = text;
    int i, imax;

	imax = (int)QFVI_MODE_NO_CHANGE;

	if (m_editState.m_measureMode <= QFVI_MODE_NEG_RAIL)
		imax = (int)QFVI_MODE_NEG_RAIL;

	if (m_editState.m_measureMode <= QFVI_MODE_CURRENT)
		imax = (int)QFVI_MODE_CURRENT;

    for (i = 0 ; i <= imax; i++)
    {
        strcpy (place, channelModeStrings[i]);
        place += strlen (channelModeStrings[i]);
        *place++ = '\n';
    }
    *place = '\0';
    return imax+1;
}

int QfviPropertySet::ForceRangeList(char* text)
{
    if (m_channelCount == 0)
         return WholeList (text, rangeStrings);
    char* place = text;
    int i;
    int count = 0;
    int iStart = 0;
    int iEnd = QFVI_RANGE_MAX;
	
    if (m_editState.m_mode == QFVI_MODE_CURRENT)
        iStart = QFVI_RANGE_5A;
    else
        iEnd = QFVI_RANGE_2P5V;

    for (i = iStart ; i < iEnd ; i++)
        if (QfviIsRangeValid(m_slots[0], (QFVI_RANGES) i))
        {
            strcpy (place, rangeStrings[i]);
            place += strlen (rangeStrings[i]);
            *place++ = '\n';
            count++;
        }
    *place = '\0';
    return count;
}

int QfviPropertySet::ClampRangeList(char* text)
{
    char* place = text;
    int i;
    int count = 0;
    BOOL rangeValid;
    int iStart = 0;
    int iEnd = QFVI_RANGE_MAX;

	if (m_channelCount == 0)
		 return WholeList (text, rangeStrings);


    if (m_editState.m_mode == QFVI_MODE_CURRENT)
        iEnd = QFVI_RANGE_2P5V;
    else
        iStart = QFVI_RANGE_5A;

    for (i = iStart ; i < iEnd ; i++)
    {
        if (m_editState.m_mode != QFVI_MODE_CURRENT)
            rangeValid = QfviIsIRangeValid(m_slots[0], (QFVI_RANGES) i);
        else
            rangeValid = QfviIsVRangeValid(m_slots[0], (QFVI_RANGES) i);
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

int QfviPropertySet::MeasureRangeList(char* text, QFVI_CHANNEL_MODE mode)
{
    char* place = text;
    int i;
    int count = 0;
    BOOL rangeValid;
    int iStart = 0;
    int iEnd = QFVI_RANGE_MAX;

	if (m_channelCount == 0)
		 return WholeList (text, rangeStrings);

	if (mode == QFVI_MODE_CURRENT)
        iStart = QFVI_RANGE_5A;
    else
        iEnd = QFVI_RANGE_1V;

    for (i = iStart ; i < iEnd ; i++)
    {
        if (mode == QFVI_MODE_CURRENT)
            rangeValid = QfviIsIRangeValid(m_slots[0], (QFVI_RANGES) i);
        else
            rangeValid = QfviIsMVRangeValid(m_slots[0], (QFVI_RANGES) i);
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

int QfviPropertySet::CreateSpecialText(char* text, int id)
{
    int count = -1;
    switch (id)
    {
    case STEXT_CHANNEL_MODE:
        count = ForceModeList(text);
        break;
    case STEXT_MEASURE_MODE:
        //count = WholeList(text, channelModeStrings);
		count = MeasureModeList(text);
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
        count = MeasureRangeList(text, QFVI_MODE_VOLTAGE);
        break;
    case STEXT_CURRENT_MEASURE_RANGE:
        count = MeasureRangeList(text, QFVI_MODE_CURRENT);
        break;
    case STEXT_CONNECTION:
        count = WholeList(text, connectionStrings);
        break;
    case STEXT_SYNCBUS_LINE:
        count = WholeList(text, syncbusStrings);
        break;
	case STEXT_GATE:
		count = WholeList(text, gateStrings);
		break;
	case STEXT_RAIL:
		count = WholeList(text, railStrings);
		break;
	case STEXT_GATEOFF_MODE:
		count = WholeList(text, gateoffModeStrings);
		break;
	case STEXT_OFFON:
		count = WholeList(text, offonStrings);
		break;
	default:
        count = CXPropertySet::CreateSpecialText(text, id);
        break;
    }
    return count;
}

char* QfviPropertySet::SpecialTextForValue (char* text, int id, int item)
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
    case STEXT_CONNECTION:
        GetSpecialText(text, connectionStrings, item);
        break;
    case STEXT_SYNCBUS_LINE:
        GetSpecialText(text, syncbusStrings, item);
        break;
	case STEXT_GATE:
		GetSpecialText(text, gateStrings, item);
		break;
	case STEXT_RAIL:
		GetSpecialText(text, railStrings, item);
		break;
	case STEXT_GATEOFF_MODE:
		GetSpecialText(text, gateoffModeStrings, item);
		break;
	case STEXT_OFFON:
		GetSpecialText(text, offonStrings, item);
		break;
	}
    return text;
}

int QfviPropertySet::EvaluateSpecialText(const char* text, int id)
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
    case STEXT_CONNECTION:
        item = TranslateSpecialText(text, connectionStrings);
        break;
    case STEXT_SYNCBUS_LINE:
        item = TranslateSpecialText(text, syncbusStrings);
        break;
	case STEXT_GATE:
		item = TranslateSpecialText(text, gateStrings);
		break;
	case STEXT_RAIL:
		item = TranslateSpecialText(text, railStrings);
		break;
	case STEXT_GATEOFF_MODE:
		item = TranslateSpecialText(text, gateoffModeStrings);
		break;
	case STEXT_OFFON:
		item = TranslateSpecialText(text, offonStrings);
		break;
	}
    return item;
}

STI_UNITS QfviPropertySet::TranslateDisplayUnits (QFVI_RANGES range)
{
    STI_UNITS measureUnits = U_V;

	if (range > QFVI_RANGE_1V)
    {
        measureUnits = U_uA;
        if (range ==  QFVI_RANGE_500MA || range == QFVI_RANGE_50MA || range == QFVI_RANGE_5MA)
            measureUnits = U_mA;
        else if (range == QFVI_RANGE_5A)
            measureUnits = U_A;
    }
    return measureUnits;
}

STI_UNITS QfviPropertySet::TranslateDisplayValueI (double value)
{
   STI_UNITS measureUnits = U_uA;
   if (value > 0.5)
	  measureUnits = U_A;
   else if (value > 0.0049)
      measureUnits = U_mA;

   return measureUnits;
}


STI_UNITS QfviPropertySet::ForceUnits(BOOL display)
{
    STI_UNITS units = U_V;
    if (m_editState.m_mode == QFVI_MODE_CURRENT)
        units = U_A;
    if (display)
        units = TranslateDisplayUnits (m_editState.m_range);
    return units;
}

STI_UNITS QfviPropertySet::ClampUnits(BOOL display)
{
    STI_UNITS units = U_A;
    if (m_editState.m_mode == QFVI_MODE_CURRENT)
        units = U_V;
    if (display)
        units = TranslateDisplayUnits (m_editState.m_clampRange);
    return units;
}

STI_UNITS QfviPropertySet::LastMeasureUnits(BOOL display, STI_UNITS units)
{
	if (m_channelCount && IsHardwarePtrValid(0))
        if (display)
		{
			if (units == U_V)
				units = U_V; //TranslateDisplayUnits (m_hardwareStates[0]->m_ic_lastVoltageMeasureRange);
			if (units == U_A)
				units = TranslateDisplayValueI (m_hardwareStates[0]->m_ic_lastCurrentMeasureRange);
		}
    return units;
}

STI_UNITS QfviPropertySet::MeasureUnits(BOOL display, STI_UNITS units)
{
	if (m_channelCount && IsHardwarePtrValid(0))
        if (display)
		{
			if (units == U_V)
				units = U_V; //TranslateDisplayUnits (m_hardwareStates[0]->m_ic_measureRange);
			if (units == U_A)
				units = TranslateDisplayValueI (m_hardwareStates[0]->m_ic_currentMeasureRange);
		}
    return units;
}

STI_UNITS QfviPropertySet::LastMeasureUnits(BOOL display)
{
    STI_UNITS units = U_V;

	if (m_channelCount && IsHardwarePtrValid(0))
    {
        if (m_hardwareStates[0]->m_lastMeasureMode == QFVI_MODE_CURRENT)
            units = U_A;
        if (display)
            units = TranslateDisplayUnits (m_hardwareStates[0]->m_lastMeasureRange);
    }

    return units;
}

STI_UNITS QfviPropertySet::GetUnits (BOOL display, int id)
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
	case PUNITS_MEASUREI:
		units = MeasureUnits(display, U_A);
		break;
	case PUNITS_MEASUREV:
		units = MeasureUnits(display, U_V);
		break;
	case PUNITS_LASTMEASUREI:
		units = LastMeasureUnits(display, U_A);
		break;
	case PUNITS_LASTMEASUREV:
		units = LastMeasureUnits(display, U_V);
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
    case PUNITS_BANDWIDTH:
	units = U_Hz;
	if (display) 
		units = U_kHz;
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

BOOL QfviPropertySet::ForceValue ()
{
    StiMessageList* messageList = GetMessageList();
    SetMessageList (NULL);
    double range = m_editState.m_ic_range;
    BOOL valid = QfviCheckMagnitude(m_editState.m_forceDac, range);
    SetMessageList (messageList);
    return valid;
}

BOOL QfviPropertySet::ClampValue ()
{
    StiMessageList* messageList = GetMessageList();
    SetMessageList (NULL);
    BOOL valid = QfviCheckClamps(m_editState.m_ic_clampHiDac, m_editState.m_ic_clampLoDac, m_editState.m_ic_clampRange);
    SetMessageList (messageList);
    return valid;
}

BOOL QfviPropertySet::IsValidEditValue (int id)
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
/*
double QfviPropertySet::GetFloatRange (BOOL minimum, int id)
{
    double range = INVALID_FLOAT;
    switch (id)
    {
    case PRANGE_FORCE:
        range = QfviGetRangeValue(m_editState.m_range);
        if (minimum)
            range = - range;
        break;
    case PRANGE_CLAMP:
        range = QfviGetRangeValue(m_editState.m_clampRange);
        if (minimum)
            range = - range;
        break;
    }
    return range;
}
*/
BOOL QfviPropertySet::CreateSet (UINT* slots, UINT* channels, UINT count)
{
    BOOL success = TRUE;
    StiQfviBoard* board;
    ReleaseStates ();
    m_hardwareStates = new QfviChannelState* [count];
    m_slots          = new UINT [count];
    m_channels       = new UINT [count];
    m_channelCount   = count;
    for (UINT i = 0 ; i < count ; i++)
    {
        m_hardwareStates[i] = NULL;
        m_slots[i] = 0;
        m_channels[i] = 0;
        board = QfviGetTestHeadBoard(slots[i]);
        if (board)
        {
			m_hardwareStates[i] = board->ModShadow().GetChannelStatePtr(StiQfvi::TranslatePin(slots[i],channels[i]));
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

BOOL QfviPropertySet::CreateSet(PGID_HANDLE pinGroupId)
{
    return CXPropertySet::CreateSet(pinGroupId);
}

BOOL QfviPropertySet::CreateSet(const char* pinGroupName)
{
    return CXPropertySet::CreateSet(pinGroupName);
}

char* QfviPropertySet::GetEditPointer(int offset)
{
    char* pointer = (char*) &m_editState + offset;
    return pointer;
}

char* QfviPropertySet::GetStoredPointer(int offset)
{
    char* pointer = (char*) &m_storedState + offset;
    return pointer;
}

char* QfviPropertySet::GetHardwarePointer(UINT channelIndex, int offset)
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

BOOL QfviPropertySet::IsHardwarePtrValid(UINT channelIndex)
{
    BOOL valid = FALSE;
    if (m_hardwareStates)
        if (channelIndex < m_channelCount)
            if (m_hardwareStates[channelIndex])
                valid = TRUE;
    return valid;
}

char* QfviPropertySet::GetPhysicalName(UINT channelIndex, char* text)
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

void QfviPropertySet::EditHardwareState()
{   // Hardware(0) goes into edit
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_editState, m_hardwareStates[0], sizeof(m_storedState));
}

void QfviPropertySet::EditStoredState()
{   // Stored goes into edit
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_editState, &m_storedState, sizeof(m_storedState));
}

void QfviPropertySet::StoreEditState()
{   // Edit goes into stored
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_storedState, &m_editState, sizeof(m_storedState));
}

void QfviPropertySet::StoreHardwareState()
{   // Hardware(0) goes into stored
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_storedState, m_hardwareStates[0], sizeof(m_storedState));
}

void QfviPropertySet::TestEditState()
{
    if (m_channelCount)
        QfviTestAndUpdateState (m_slots[0], m_channels[0], m_editState);
}

void QfviPropertySet::GotoEditState()
{
#ifndef WIN32
	StiQfvi* qfvi = (StiQfvi*)GetIDriverPointer(TH_SLOT_QFVI);
    for (UINT i = 0 ; i < m_channelCount ; i++)
        qfvi->GotoStoredState (m_slots[i], m_channels[i], m_editState);
#endif
}

void QfviPropertySet::GotoStoredState()
{
#ifndef WIN32
	StiQfvi* qfvi = (StiQfvi*)GetIDriverPointer(TH_SLOT_QFVI);
    for (UINT i = 0 ; i < m_channelCount ; i++)
        qfvi->GotoStoredState (m_slots[i], m_channels[i], m_storedState);
#endif
}

CXPropertyInfo* QfviPropertySet::LookupInfo (const char* propertyName)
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

CXProperty QfviPropertySet::GetProperty(UINT index)
{
    CXPropertyInfo* info = NULL;
    if (index < m_numberOfProperties)
        info = &propertyTable[index];
    CXProperty prop (*this, *info, 0);
    return prop;
}

CXProperty QfviPropertySet::GetProperty(const char* property)
{
    UINT index = GetPropertyIndex (property);
    CXPropertyInfo* info = NULL;
    if (index < m_numberOfProperties)
        info = &propertyTable[index];
    CXProperty prop (*this, *info, 0);
    return prop;
}

BOOL QfviPropertySet::IsProperty(const char* property)
{
    return GetPropertyIndex(property) < m_numberOfProperties;
}

BOOL QfviPropertySet::IsOperation(const char* operation)
{
    return GetOperationIndex(operation) < m_numberOfOperations;
}

UINT QfviPropertySet::GetPropertyIndex(const char* propertyName)
{
    int i = 0;
    while (strlen(propertyTable[i].propertyName) > 0)
    {
        if (strcmp (propertyTable[i].propertyName, propertyName) == 0)
            return i;
        i++;
    }
    //return -1;
	return 0;
}

void QfviPropertySet::DoOperation(UINT operationIndex, void* data, int countPerChannel)
{
#ifndef WIN32
    double* doubleData = (double*) data;
	StiQfvi* qfvi = (StiQfvi*)GetIDriverPointer(TH_SLOT_QFVI);
    if (operationIndex == QFVI_OPER_INITIALIZE)
    {
        qfvi->ChannelInit(m_slots, m_channels, m_channelCount);
        EditHardwareState();
        return;
    }
    for (UINT i = 0 ; i < m_channelCount ; i++)
    {
        switch (operationIndex)
        {
        case QFVI_OPER_ALARMS:
            qfvi->SyncShadow(m_slots[i]);
            break;
        case QFVI_OPER_MEASURE:
            qfvi->SetMeasure  (m_slots[i], m_channels[i], m_editState.m_measureMode, m_editState.m_ic_measureRange, FALSE);
            qfvi->MeasureSetup(m_slots[i], m_channels[i], m_editState.m_measureSetupMode, m_editState.m_measureSamples, m_editState.m_measurePeriod, m_editState.m_measureSyncbusLine, TRUE);
            qfvi->ReadMeasured (m_slots[i], m_channels[i], &(doubleData[i * countPerChannel]), countPerChannel);
            break;
        case QFVI_OPER_MEASURE_AVERAGE:
            qfvi->SetMeasure  (m_slots[i], m_channels[i], m_editState.m_measureMode, m_editState.m_ic_measureRange, FALSE);
            qfvi->MeasureSetup(m_slots[i], m_channels[i],  m_editState.m_measureSetupMode, m_editState.m_measureSamples, m_editState.m_measurePeriod, m_editState.m_measureSyncbusLine, TRUE);
            doubleData[i] = qfvi->ReadMeasuredAverage(m_slots[i], m_channels[i], m_editState.m_measureSamples);
            break;
		case QFVI_OPER_PULSE_READY:
			qfvi->WaitForPulseReady  (m_slots[i], m_channels[i]);
			qfvi->SyncShadow(m_slots[i]);
			break;
        }
    }
	switch (operationIndex) // this is done outside of the loop so all channels will be pulsed at the same time.
	{
	case QFVI_OPER_CREATE_PULSE:
		UINT i;
		for (i = 0 ; i < m_channelCount ; i++)
			qfvi->WaitForPulseReady(m_slots[i], m_channels[i]);
		for (UINT i = 0 ; i < m_channelCount ; i++)
			qfvi->GateOn(m_slots[i], m_channels[i]);

		qfvi->Wait(m_editState.gateOnTime);

		for (i = 0 ; i < m_channelCount ; i++)
			qfvi->GateOff(m_slots[i], m_channels[i]);
		for (i = 0 ; i < m_channelCount ; i++)
			qfvi->SyncShadow(m_slots[i]);
		break;
	}

#endif
}

void QfviPropertySet::DoOperation(const char* operation, void* data, int countPerChannel)
{
    DoOperation (GetOperationIndex(operation), data, countPerChannel);
}

char* QfviPropertySet::MakeResultString(UINT channelIndex, char* text, double value, BOOL display, BOOL unitDisplay)
{
//    double* valuePtr = (double*) m_set->GetHardwarePointer(channelIndex, m_structureOffset);
//    double value = *valuePtr;
    STI_UNITS units = GetUnits(display, PUNITS_MEASURE);
    if (display)
    {
        if (unitDisplay)
            units = StiUnitConvert::FindBestMetricDisplay(value, units);
        value = StiUnitConvert::ConvertToUser (value, units);
    }
    CXProperty::MakeFloatString (text, value);
    if (unitDisplay)
        strcpy (text + strlen (text), GetUnitsString (units));
    return text;
}

UINT QfviPropertySet::GetOperationIndex(const char* operationName)
{
    int i = 0;
    while (strlen(operationTable[i].operationName) > 0)
    {
        if (strcmp (operationTable[i].operationName, operationName) == 0)
            return i;
        i++;
    }
    //return -1;
	return 0;
}

const char* QfviPropertySet::GetPropertyName(UINT index)
{
    const char* name = NULL;
    if (index < m_numberOfProperties && index >= 0)
        name = propertyTable[index].propertyName;
    return name;
}

const char* QfviPropertySet::GetOperationName(UINT index)
{
    const char* name = NULL;
    if (index < m_numberOfOperations && index >= 0)
        name = operationTable[index].operationName;
    return name;
}

UINT QfviPropertySet::GetOperationDataSize(UINT index)
{
    UINT dataSize = 0;
    if (index < m_numberOfOperations && index >= 0)
        dataSize = operationTable[index].dataSize;
    return dataSize;
}

int QfviPropertySet::GetOperationSampleCount(UINT index)
{
    int sampleCount = 0;
    if (operationTable[index].type != CX_OPERATION_TYPE_NULL)
        sampleCount = 1;
    if (operationTable[index].arrayData)
        sampleCount = GetProperty("Measure Samples").GetIntValue();
    return sampleCount;
}

CX_OPERATION_TYPE QfviPropertySet::GetOperationType(UINT index)
{
    CX_OPERATION_TYPE type = CX_OPERATION_TYPE_NULL;
    if (index < m_numberOfOperations && index >= 0)
        type = operationTable[index].type;
    return type;
}

BOOL QfviPropertySet::IsOperationArrayData(UINT index)
{
    BOOL arrayData = FALSE;
    if (index < m_numberOfOperations && index >= 0)
        arrayData = operationTable[index].arrayData;
    return arrayData;
}

QfviPropertySet::QfviPropertySet ()
{
    m_hardwareStates = NULL;
    m_slots = NULL;
    m_channels = NULL;
    m_numberOfProperties = (sizeof (propertyTable ) / sizeof (CXPropertyInfo))  - 1;
    m_numberOfOperations = (sizeof (operationTable) / sizeof (CXOperationInfo)) - 1;
}

// Copy and assignment are not allowed.
//QfviPropertySet::QfviPropertySet (const QfviPropertySet& source)
//{
//    *this = source;
//}

//QfviPropertySet& QfviPropertySet::operator = (const QfviPropertySet& source)
//{
//    return *this;
//}

void QfviPropertySet::ReleaseStates ()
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
QfviPropertySet::~QfviPropertySet ()
{
    ReleaseStates ();
}
