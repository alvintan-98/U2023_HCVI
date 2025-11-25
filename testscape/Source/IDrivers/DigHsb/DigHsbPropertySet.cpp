//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Flash information.
// Used by boxed and test head boards.
//---------------------------------------------------------------------------

#include "DigHsbPropertySet.h"
#include "DigHsbIDriver.h"
#include "../Sba/SbaIDriver.h"
//#include "StringTranslate.h"

#define PUNITS_SAMPLERATE       1
#define PUNITS_OFFSETDAC        2
#define PVALID_FORCE            1
#define PRANGE_FORCE            1
#define STEXT_GAIN              1
#define STEXT_ATTEN             2
#define STEXT_RANGE             3
#define STEXT_FILTER            4
#define STEXT_TRIGGER           5
#define STEXT_DUT_CONNECTION    7
#define STEXT_COAX_CONNECTION   8
#define STEXT_REFERENCE         9
#define STEXT_SYNCBUS_LINE     10
#define STEXT_CLOCK            11
#define DTEXT_WAVEFORM         12
#define STEXT_OUT_OF_AC_SPEC   13
#define STEXT_PRECISION        14
#define STEXT_STATUS           15

static DigHsbChannelState* stateProto = NULL;  // Only used for compiler prototype.
static CXPropertyInfo propertyTable [] = 
{// Name                type                 editable setable   text                    units          valid          range    classification     sharedResource    offset

    "Selected Waveform",CX_PROPERTY_TYPE_ENUM,  TRUE,    TRUE,  DTEXT_WAVEFORM,         0,             0,             0,            1,                  0x0,         HS_STRUCT_OFFSET (selectedWaveform)
    "Waveform Address", CX_PROPERTY_TYPE_INT32,  TRUE,   TRUE,  0,                      0,             0,             0,            1,                  0x0,         HS_STRUCT_OFFSET (selectedAddress)
    "Waveform Points",  CX_PROPERTY_TYPE_INT32,  TRUE,   TRUE,  0,                      0,             0,             0,            1,                  0x0,         HS_STRUCT_OFFSET (selectedNumPoints)       
    "Waveform Loops",   CX_PROPERTY_TYPE_INT32,  TRUE,   TRUE,  0,                      0,             0,             0,            1,                  0x0,         HS_STRUCT_OFFSET (selectedLoops)
    "Precision",        CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_PRECISION,        0,             0,             0,            1,                  0x0,         HS_STRUCT_OFFSET (selectedSixteenBits) 

    "Utp Average",      CX_PROPERTY_TYPE_INT32,  TRUE,   TRUE,  0,                      0,             0,             0,            1,                  0x0,         HS_STRUCT_OFFSET (utpAverage)

//  "Last Address",     CX_PROPERTY_TYPE_INT32, FALSE,  TRUE,  0,                       0,             0,             0,            1,                  0x0,         HS_STRUCT_OFFSET (lastStartAddress)

    "Clock",            CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_CLOCK,            0,             0,             0,            1,                  0x3,         HS_STRUCT_OFFSET (sampleClock)
    "Clock Freq",       CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,                  PUNITS_SAMPLERATE, 0,             0,            1,                  0x3,         HS_STRUCT_OFFSET (clockFreq)  
    "Sample Rate",      CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,                  PUNITS_SAMPLERATE, 0,             0,            1,                  0x3,         HS_STRUCT_OFFSET (sampleRate)
    "Digital Filter",   CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,                  PUNITS_SAMPLERATE, 0,             0,            1,                  0x0,        HS_STRUCT_OFFSET (clockFreq)
    "Lo Freq",          CX_PROPERTY_TYPE_DOUBLE, TRUE,   TRUE,  0,                  PUNITS_SAMPLERATE, 0,             0,            1,                  0x0,         HS_STRUCT_OFFSET (loFrequency)
    "Divider",          CX_PROPERTY_TYPE_INT16,  TRUE,   FALSE,  0,                      0,            0,             0,            1,                  0x0,         HS_STRUCT_OFFSET (divVal)   
    "Decimation",       CX_PROPERTY_TYPE_INT16,  TRUE,   TRUE,   0,                      0,            0,             0,            1,                  0x0,         HS_STRUCT_OFFSET (decimationRatio)   
    "Start Syncline",   CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_SYNCBUS_LINE,     0,             0,             0,            1,                  0x0,         HS_STRUCT_OFFSET (syncCon[DIGHSB_SYNC_START]) 
    "Stop Syncline",    CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_SYNCBUS_LINE,     0,             0,             0,            1,                  0x0,         HS_STRUCT_OFFSET (syncCon[DIGHSB_SYNC_STOP]) 
    "Trigger Syncline", CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_SYNCBUS_LINE,     0,             0,             0,            1,                  0x0,         HS_STRUCT_OFFSET (syncCon[DIGHSB_SYNC_SINGLESTEP])
    "Out of AC Spec",   CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_OUT_OF_AC_SPEC,   0,             0,             0,            1,                  0x3,         HS_STRUCT_OFFSET (clockMode)

    "Status",           CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_STATUS,           0,             0,             0,            1,                  0x0,         HS_STRUCT_OFFSET (state)

    "Dut Coax",         CX_PROPERTY_TYPE_RELAY_OC, FALSE,    TRUE,  0,                  0,             0,             0,            1,                  0x0,         HS_STRUCT_OFFSET ( gdtRelays[DIGHSB_DUT_COAX_RELAY])          
    "Dut Connection",   CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_DUT_CONNECTION,   0,             0,             0,            1,                  0x0,         HS_STRUCT_OFFSET (connection) 
    "Coax Connection",  CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_COAX_CONNECTION,  0,             0,             0,            1,                  0x0,         HS_STRUCT_OFFSET (connection) 

    "Range",            CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_RANGE,            0,             0,             0,            1,                  0x0,         HS_STRUCT_OFFSET (range) 

    "Filter",           CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_FILTER,           0,             0,             0,            1,                  0x0,         HS_STRUCT_OFFSET (filter)
    "Offset",           CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_REFERENCE,        0,             0,             0,            1,                  0x0,         HS_STRUCT_OFFSET (reference)
//    "Gain",             CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_GAIN,             0,             0,             0,            1,                  0x0,         HS_STRUCT_OFFSET (gain)
//    "Attenuation",      CX_PROPERTY_TYPE_ENUM,   TRUE,   TRUE,  STEXT_ATTEN,            0,             0,             0,            1,                  0x0,         HS_STRUCT_OFFSET (atten)

    "Dac Value",        CX_PROPERTY_TYPE_FLOAT,  TRUE,   TRUE,  0,                PUNITS_OFFSETDAC,    0,             0,            1,                  0x0,         HS_STRUCT_OFFSET (offsetDac)
//    "Offset Dac Bit",   CX_PROPERTY_TYPE_INT32, FALSE,   TRUE,  0,                      0,             0,             0,            1,                  0x0,         HS_STRUCT_OFFSET (offsetDacBits) 
//    "Comp Dac",         CX_PROPERTY_TYPE_FLOAT,  TRUE,   TRUE,  0,                      0,             0,             0,            1,                  0x0,         HS_STRUCT_OFFSET (compDac) 
//    "Comp Dac Bit",     CX_PROPERTY_TYPE_INT32, FALSE,   TRUE,  0,                      0,             0,             0,            1,                  0x0,         HS_STRUCT_OFFSET (compDacBits)
  
    "Dut RefA",        CX_PROPERTY_TYPE_RELAY_OC, FALSE,    TRUE,  0,                  0,             0,             0,            1,                    0x0,         HS_STRUCT_OFFSET (gdtRelays[DIGHSB_REF_A_RELAY])           
    "Dut RefB",        CX_PROPERTY_TYPE_RELAY_OC, FALSE,    TRUE,  0,                  0,             0,             0,            1,                    0x0,         HS_STRUCT_OFFSET (gdtRelays[DIGHSB_REF_B_RELAY])        
    "Offset Dac Relay",    CX_PROPERTY_TYPE_RELAY_OC, FALSE,  TRUE,  0,                0,             0,             0,         1,                      0x0,         HS_STRUCT_OFFSET (gdtRelays[DIGHSB_OFFSET_DAC_RELAY]) 
    "Offset Ground Relay", CX_PROPERTY_TYPE_RELAY_OC, FALSE,  TRUE,  0,                0,             0,             0,         1,                      0x0,         HS_STRUCT_OFFSET (gdtRelays[DIGHSB_OFFSET_GROUND_RELAY])    

    "Dut Pos",             CX_PROPERTY_TYPE_RELAY_OC, FALSE,  TRUE,  0,                        0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (gdtRelays[DIGHSB_DUT_POS_RELAY])    
    "Dut Neg",             CX_PROPERTY_TYPE_RELAY_OC, FALSE,  TRUE,  0,                        0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (gdtRelays[DIGHSB_DUT_NEG_RELAY])    
    "Dut A+",          CX_PROPERTY_TYPE_RELAY_OC, FALSE,    TRUE,  0,                  0,             0,             0,            1,                   0x0,         HS_STRUCT_OFFSET ( gdtRelays[DIGHSB_DUT_P_A_RELAY])    
    "Dut B+",          CX_PROPERTY_TYPE_RELAY_OC, FALSE,    TRUE,  0,                  0,             0,             0,            1,                   0x0,         HS_STRUCT_OFFSET (gdtRelays[DIGHSB_DUT_P_B_RELAY])  
    "Dut A-",          CX_PROPERTY_TYPE_RELAY_OC, FALSE,    TRUE,  0,                  0,             0,             0,            1,                   0x0,         HS_STRUCT_OFFSET ( gdtRelays[DIGHSB_DUT_N_A_RELAY]) 
    "Dut B-",          CX_PROPERTY_TYPE_RELAY_OC, FALSE,    TRUE,  0,                  0,             0,             0,            1,                   0x0,         HS_STRUCT_OFFSET ( gdtRelays[DIGHSB_DUT_N_B_RELAY]) 
    "Abus1",           CX_PROPERTY_TYPE_RELAY_OC, FALSE,    TRUE,  0,                  0,             0,             0,            1,                   0x0,         HS_STRUCT_OFFSET ( gdtRelays[DIGHSB_ABUS1_P_RELAY]) 
    "Abus2",           CX_PROPERTY_TYPE_RELAY_OC, FALSE,    TRUE,  0,                  0,             0,             0,            1,                   0x0,         HS_STRUCT_OFFSET (gdtRelays[DIGHSB_ABUS2_RELAY]) 
    "Abus3",           CX_PROPERTY_TYPE_RELAY_OC, FALSE,    TRUE,  0,                  0,             0,             0,            1,                   0x0,         HS_STRUCT_OFFSET (gdtRelays[DIGHSB_ABUS3_N_RELAY]) 
    "Abus4",           CX_PROPERTY_TYPE_RELAY_OC, FALSE,    TRUE,  0,                  0,             0,             0,            1,                   0x0,         HS_STRUCT_OFFSET ( gdtRelays[DIGHSB_ABUS4_RELAY]) 
    "System Coax",     CX_PROPERTY_TYPE_RELAY_OC, FALSE,    TRUE,  0,                  0,             0,             0,            1,                   0x0,         HS_STRUCT_OFFSET (gdtRelays[DIGHSB_SYS_COAX_RELAY])   
    "Cal Coax",        CX_PROPERTY_TYPE_RELAY_OC, FALSE,    TRUE,  0,                  0,             0,             0,            1,                   0x0,         HS_STRUCT_OFFSET ( gdtRelays[DIGHSB_CAL_COAX_RELAY])  
    "User Coax",       CX_PROPERTY_TYPE_RELAY_OC, FALSE,    TRUE,  0,                  0,             0,             0,            1,                   0x0,         HS_STRUCT_OFFSET (gdtRelays[DIGHSB_USER_COAX_RELAY])  
    ""
};

static CXOperationInfo operationTable [] = 
{// Name                type                        Data size
    "Initialize",       CX_OPERATION_TYPE_NULL,     0,  FALSE,  
    "Update Status",    CX_OPERATION_TYPE_NULL,     0,  FALSE,
    "Zero Mem",         CX_OPERATION_TYPE_NULL,     0,  FALSE,
    "Trigger",          CX_OPERATION_TYPE_NULL,     0,  FALSE,
    "Start",            CX_OPERATION_TYPE_NULL,     0,  FALSE,
    "Stop",             CX_OPERATION_TYPE_NULL,     0,  FALSE,
    "Read",             CX_OPERATION_TYPE_FLOAT,    4,  TRUE,
    ""
};

static const char* dutConnectionStrings[] =
{
    "None",
    "Input A Single Ended +",
    "Input A Single Ended -", 
    "Input A Balanced",
    "Input A Balanced AC", 
    "Input B Single Ended +",
    "Input B single Ended -", 
    "Input B Balanced",
    "Input B Balanced AC",
    "Analog Single Ended +", 
    "Analog Single Ended -",
    "Analog Balanced",
    "Analog Balanced AC",
    "Analog Kelvin Single Ended +",
    "Analog Kelvin Single Ended -",
    "Analog Kelvin Balanced",
    "Analog Kelvin Balanced AC",
    "Analog Input A Single Ended +", 
    "Analog Input A Single Ended -",
    "Analog Input A Balanced", 
    "Analog Input B Single Ended +", 
    "Analog Input B Single Ended -",
    "Analog Input B Balanced",
    "Analog Input A Kelvin Single Ended +", 
    "Analog Input A Kelvin Single Ended -", 
    "Analog Input A Kelvin Balanced", 
    "Analog Input B Kelvin Single Ended +", 
    "Analog Input B Kelvin Single Ended -", 
    "Analog Input B Kelvin Balanced",        
    NULL
};

//This has to match the order of the DIGHSB_CONN_TYPE enum
static const char *completeDutConnectionStrings[] =
{
    "None",
    "Input A Single Ended +",
    "Input A Single Ended -", 
    "Input A Balanced",
    "Input A Balanced AC", 
    "Input B Single Ended +",
    "Input B single Ended -", 
    "Input B Balanced",
    "Input B Balanced AC",
    "Analog Single Ended +", 
    "Analog Single Ended -",
    "Analog Balanced",
    "Analog Balanced AC",
    "Analog Kelvin Single Ended +",
    "Analog Kelvin Single Ended -",
    "Analog Kelvin Balanced",
    "Analog Kelvin Balanced AC",
    "Cal Single Ended +",
    "Cal Single Ended -",
    "Cal Single Ended Balanced",
    "System Coax",
    "User Coax",
    "Cal Coax",
    "Analog Input A Single Ended +", 
    "Analog Input A Single Ended -",
    "Analog Input A Balanced", 
    "Analog Input B Single Ended +", 
    "Analog Input B Single Ended -",
    "Analog Input B Balanced",
    "Analog Input A Kelvin Single Ended +", 
    "Analog Input A Kelvin Single Ended -", 
    "Analog Input A Kelvin Balanced", 
    "Analog Input B Kelvin Single Ended +", 
    "Analog Input B Kelvin Single Ended -", 
    "Analog Input B Kelvin Balanced", 
    NULL
};
static const char* coaxConnectionStrings[] =
{
    "None",
    "System Coax", 
    "User Coax",
    "Cal Coax",
    NULL
};

static const char* statusStrings[] =
{
    "Idle",
    "Init",
    "Load", 
    "Fetch",
    "Wait",
    "Armed",
    "Running",
    "Error",
    NULL
};

static const char* syncbusStrings[] =
{
    "sync1",     
    "sync2",     
    "sync3",  
    "sync4",  
    "sync5",  
    "sync6",  
    "sync7",  
    "sync8",  
    "CPU",
    NULL
};

static const char* offsetStrings[] =
{
    "None",
    "DUT A",
    "DUT B",
    "DAC",
    "Ground",
    NULL
};

static const char* completeOffsetStrings[] =
{
    "None",
    "DUT A",
    "DUT B",
    "DAC",
    "Analog",
    "Ground",
    NULL
};


static const char* attenStrings[] =
{
    "Open",
    "0 Db",
    "3 Db",
    "6 Db",
    "9 Db",
    "12 Db",
    NULL
};

static const char* gainStrings[] =
{
    "Off",
    "X 1",
    "X 4",
    "X 16",
    NULL
};

static const char* filterStrings[] =
{
//    "Disconnected",
    "22 MHz",
    "28 MHz",
    "40 MHz",
    "Bypass",
    NULL
};
static const char* completeFilterStrings[] =
{
    "Disconnected",
    "40 MHz",
    "28 MHz",
    "22 MHz",
    "Bypass",
    NULL
};
static const char* clockStrings[] =
{
    "Coax",      // External System Clock (coax)
    "DUT",       // External DUT Clock (direct to ADC sample clock)
    "Internal",  // DDS Clock 
    NULL
};

static const char* rangeStrings[] =
{
    "0 V",
    "75 mV",
    "100 mV",
    "150 mV",
    "200 mV",
    "310 mV",
    "400 mV",
    "625 mV",
    "875 mV",
    "1.25 V",
    "1.75 V",
    "2.5 V",
    "3.5 V",
    "5 V",
    NULL
};

static const char* outOfACSpecStrings[] =
{
    "Disable",
    "Enable",
    NULL
};
static const char* precisionStrings[] =
{
    "High",
    "Low",
    NULL
};

int DigHsbPropertySet::TranslateWaveformName(const char* text)
{
    int index = -1;
    int count = 0;
    while (count < (int) m_editState.curUsedWaveform)
    {
        if (strcmp(text, m_editState.waveformList[count].name) == 0)
            index = count;
        count++;
    }
    return index;
}

int DigHsbPropertySet::CreateWaveformList (char* text)
{
    char* place = text;
    int count = 0;
    while (count < (int) m_editState.curUsedWaveform)
    {
        strcpy (place, m_editState.waveformList[count].name);
        place += strlen (m_editState.waveformList[count].name);
        *place++ = '\n';
        count++;
    }
    if(count == 0)
    {
        strcpy (place, " "); //need a space, otherwise will crash the GDT pannel, val is looking into it
        place++;
        count = 1;
    }
    *place = '\0';
    
    return count;  
}

int DigHsbPropertySet::CreateSpecialText(char* text, int id)
{
    int count = -1;
    switch (id)
    {
    case STEXT_RANGE:
        count = WholeList(text, rangeStrings);
        break;
    case STEXT_ATTEN:
        count = WholeList(text, attenStrings);
        break;
    case STEXT_GAIN:
        count = WholeList(text, gainStrings);
        break;
    case STEXT_FILTER:
        count = WholeList(text, filterStrings);
        break;
    case STEXT_CLOCK:
        count = WholeList(text, clockStrings);
        break;
    case STEXT_REFERENCE:
        count = WholeList(text, offsetStrings);
        break;
    case STEXT_PRECISION:
        count = WholeList(text, precisionStrings);
        break;
    case STEXT_DUT_CONNECTION:
        count = WholeList(text, dutConnectionStrings);
        break;
    case STEXT_COAX_CONNECTION:
        count = WholeList(text, coaxConnectionStrings);
        break;
    case STEXT_SYNCBUS_LINE:
        count = WholeList(text, syncbusStrings);
        break;
    case STEXT_OUT_OF_AC_SPEC:
        count = WholeList(text, outOfACSpecStrings);
        break;
    case DTEXT_WAVEFORM:
        count = CreateWaveformList (text);
        break;
    case STEXT_STATUS:
        count = WholeList (text, statusStrings);
        break;
    default:
        count = CXPropertySet::CreateSpecialText(text, id);
        break;
    }
    return count;
}
                         //value for Text
char* DigHsbPropertySet::SpecialTextForValue (char* text, int id, int item)
{
    switch (id)
    {
    case STEXT_RANGE:
        GetSpecialText(text, rangeStrings, item);
        break;
    case STEXT_ATTEN:
        GetSpecialText(text, attenStrings, item);
        break;
    case STEXT_GAIN:
        GetSpecialText(text, gainStrings, item);
        break;
    case STEXT_FILTER:
        GetSpecialText(text, completeFilterStrings, item);
        break;
    case STEXT_CLOCK:
        GetSpecialText(text, clockStrings, item);
        break;
    case STEXT_REFERENCE:
        GetSpecialText(text, completeOffsetStrings, item);
        break;
    case STEXT_PRECISION:
        GetSpecialText(text, precisionStrings, item);
        break;
    case STEXT_DUT_CONNECTION:
        GetSpecialText(text, completeDutConnectionStrings, item);
        break;
    case STEXT_COAX_CONNECTION:
        GetSpecialText(text, completeDutConnectionStrings, item);
        break;
    case STEXT_SYNCBUS_LINE:
        GetSpecialText(text, syncbusStrings, item);
        break;
    case STEXT_OUT_OF_AC_SPEC:
        GetSpecialText(text, outOfACSpecStrings, item);
        break;
    case STEXT_STATUS:
        GetSpecialText(text, statusStrings, item);
        break;
    case DTEXT_WAVEFORM:
        strcpy (text, m_editState.waveformList[item].name);
        break;
    }
    return text;
}
                      //text for Value
int DigHsbPropertySet::EvaluateSpecialText(const char* text, int id)
{
    int item = -1;
    switch (id)
    {
    case STEXT_RANGE:
        item = TranslateSpecialText(text, rangeStrings);
        break;
    case STEXT_ATTEN:
        item = TranslateSpecialText(text, attenStrings);
        break;
    case STEXT_GAIN:
        item = TranslateSpecialText(text, gainStrings);
        break;
    case STEXT_FILTER:
        item = TranslateSpecialText(text, completeFilterStrings);
        break;
    case STEXT_CLOCK:
        item = TranslateSpecialText(text, clockStrings);
        break;
    case STEXT_REFERENCE:
        item = TranslateSpecialText(text, completeOffsetStrings);
        break;
    case STEXT_PRECISION:
        item = TranslateSpecialText(text, precisionStrings);
        break;
    case STEXT_DUT_CONNECTION:
        item = TranslateSpecialText(text, completeDutConnectionStrings);
        break;
    case STEXT_COAX_CONNECTION:
        item = TranslateSpecialText(text, completeDutConnectionStrings);
        break;
    case STEXT_SYNCBUS_LINE:
        item = TranslateSpecialText(text, syncbusStrings);
        break;
    case STEXT_OUT_OF_AC_SPEC:
        item = TranslateSpecialText(text, outOfACSpecStrings);
        break;
    case STEXT_STATUS:
        item = TranslateSpecialText(text, statusStrings);
        break;
    case DTEXT_WAVEFORM:
        item = TranslateWaveformName(text);
        break;
    }
    return item;
}


STI_UNITS DigHsbPropertySet::GetUnits (BOOL display, int id)
{
    STI_UNITS units = U_NULL;
    switch (id)
    {
    case PUNITS_SAMPLERATE:
        units = U_Hz;
        break;
    case PUNITS_OFFSETDAC:
        units = U_V;
        break;
    default:
        units = CXPropertySet::GetUnits(display, id);
        break;
    }
    return units;
}

BOOL DigHsbPropertySet::IsValidEditValue (int id)
{
    BOOL valid = TRUE;
//  switch (id)
//  {
//  }
    return valid;
}

double DigHsbPropertySet::GetFloatRange (BOOL minimum, int id)
{
    double range = INVALID_FLOAT;
//  switch (id)
//  {
//    case PRANGE_FORCE:
//        range = DigHsbGetRangeValue(m_editState.range);
//        if (minimum)
//            range = - range;
//        break;
//  }
    return range;
}

BOOL DigHsbPropertySet::CreateSet (UINT* slots, UINT* channels, UINT count)
{
    BOOL success = TRUE;
    StiDigHsbBoard* board;
    ReleaseStates ();
    m_hardwareStates = new DigHsbChannelState* [count];
    m_slots          = new UINT [count];
    m_channels       = new UINT [count];
    m_channelCount   = count;
    for (UINT i = 0 ; i < count ; i++)
    {
        m_hardwareStates[i] = NULL;
        m_slots[i] = 0;
        m_channels[i] = 0;
        board = DigHsbGetTestHeadBoard(slots[i]);
        if (board)
        {
            m_hardwareStates[i] = board->GetShadowPtr()->GetChannelStatePtr(channels[i]/* - 1*/);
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

BOOL DigHsbPropertySet::CreateSet(PGID_HANDLE pinGroupId)
{
    return CXPropertySet::CreateSet(pinGroupId);
}

BOOL DigHsbPropertySet::CreateSet(const char* pinGroupName)
{
    return CXPropertySet::CreateSet(pinGroupName);
}

char* DigHsbPropertySet::GetEditPointer(int offset)
{
    char* pointer = (char*) &m_editState + offset;
    return pointer;
}

char* DigHsbPropertySet::GetStoredPointer(int offset)
{
    char* pointer = (char*) &m_storedState + offset;
    return pointer;
}

char* DigHsbPropertySet::GetHardwarePointer(UINT channelIndex, int offset)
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

BOOL DigHsbPropertySet::IsHardwarePtrValid(UINT channelIndex)
{
    BOOL valid = FALSE;
    if (m_hardwareStates)
        if (channelIndex < m_channelCount)
            if (m_hardwareStates[channelIndex])
                valid = TRUE;
    return valid;
}

char* DigHsbPropertySet::GetPhysicalName(UINT channelIndex, char* text)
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

void DigHsbPropertySet::EditHardwareState()
{   // Hardware(0) goes into edit
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_editState, m_hardwareStates[0], sizeof(m_storedState));
}

void DigHsbPropertySet::EditStoredState()
{   // Stored goes into edit
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_editState, &m_storedState, sizeof(m_storedState));
}

void DigHsbPropertySet::StoreEditState()
{   // Edit goes into stored
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_storedState, &m_editState, sizeof(m_storedState));
}

void DigHsbPropertySet::StoreHardwareState()
{   // Hardware(0) goes into stored
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_storedState, m_hardwareStates[0], sizeof(m_storedState));
}

void DigHsbPropertySet::TestEditState()
{
   // if (m_channelCount)
        //DigHsbTestAndUpdateState (m_slots[0], m_channels[0], m_editState);
}

void DigHsbPropertySet::GotoEditState()
{
    for (UINT i = 0 ; i < m_channelCount ; i++)
        DigHsbGotoStoredState (m_slots[i], m_channels[i], m_editState);
}

void DigHsbPropertySet::GotoStoredState()
{
    for (UINT i = 0 ; i < m_channelCount ; i++)
        DigHsbGotoStoredState (m_slots[i], m_channels[i], m_storedState);
}

CXPropertyInfo* DigHsbPropertySet::LookupInfo (const char* propertyName)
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

CXProperty DigHsbPropertySet::GetProperty(UINT index)
{
    CXPropertyInfo* info = NULL;
    if (index < m_numberOfProperties)
        info = &propertyTable[index];
    CXProperty prop (*this, *info, 0);
    return prop;
}


CXProperty DigHsbPropertySet::GetProperty(const char* property)
{
    UINT index = GetPropertyIndex (property);
    CXPropertyInfo* info = NULL;
    if (index < m_numberOfProperties)
        info = &propertyTable[index];
    CXProperty prop (*this, *info, 0);
    return prop;
}

BOOL DigHsbPropertySet::IsProperty(const char* property)
{
    return GetPropertyIndex(property) < m_numberOfProperties;
}

BOOL DigHsbPropertySet::IsOperation(const char* operation)
{
    return GetOperationIndex(operation) < m_numberOfOperations;
}

UINT DigHsbPropertySet::GetPropertyIndex(const char* propertyName)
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

void DigHsbPropertySet::DoOperation(UINT operationIndex, void* data, int countPerChannel)
{
    //float* floatData = (float*) data;
    if (operationIndex == DIGHSB_OPER_INITIALIZE)
    {
        UINT last_slot = 0;
        for(UINT i = 0 ; i <  m_channelCount; i++)
        {
            UINT slot = m_slots[i];
            if(slot != last_slot)
                DigHsbBoardInit(slot,FALSE);
            last_slot = slot;
        }
        EditHardwareState();
        return;
    }
    //DIGHSB_RANGE range = m_editState.range;
    for (UINT i = 0 ; i < m_channelCount ; i++)
    {
        switch (operationIndex)
        {
            case DIGHSB_OPER_HARDSTATE:
                DigHsbSyncShadow(m_slots[i]);
                break;
            case DIGHSB_OPER_ZEROMEM:
                DigHsbZeroMemory(m_slots[i], m_channels[i]);
                break;
            case DIGHSB_OPER_TRIGGER:
                if (m_editState.trigger[0] == DIGHSB_TRIGGER_SYNC)
                    SbaSyncBusCPUTrigger(1, m_editState.syncCon[0]);
                break;
            case DIGHSB_OPER_START:
            {
                //const char* name = m_hardwareStates[0]->waveformList[m_hardwareStates[0]->selectedWaveform].name;
                DigHsbGdtStart  (m_slots[i], m_channels[i],m_editState);
            }
            break;
            case DIGHSB_OPER_STOP:
            {
                BOOL triggered = m_editState.trigger[DIGHSB_STOP_MUX] == DIGHSB_TRIGGER_SYNC;
                DigHsbStop(m_slots[i], m_channels[i], triggered);
                break;    
            }
            case DIGHSB_OPER_READ:
                //float* waveChan1 = NULL;
                //float* waveChan2 = NULL;
                //if (m_channels[i] % 2)
                    //waveChan1 = floatData;
                //else
                    //waveChan2 = floatData;
//              DigHsbDefineWaveform (m_slots[i], m_channels[i], name, m_editState.startStartAddress, m_editState.startlength, m_editState.startLoops);
//               DigHsbReadWaveform (m_slots[i], m_channels[i], name, waveChan1, waveChan2, 0, 0);
                break;
        }
    }
}

void DigHsbPropertySet::DoOperation(const char* operation, void* data, int countPerChannel)
{
    DoOperation (GetOperationIndex(operation), data, countPerChannel);
}

char* DigHsbPropertySet::MakeResultString(UINT channelIndex, char* text, double value, BOOL display, BOOL unitDisplay)
{
    STI_UNITS units = GetUnits(display, PUNITS_SAMPLERATE);
    return CXProperty::MakeFloatString(text, value, units, display, unitDisplay);
}

UINT DigHsbPropertySet::GetOperationIndex(const char* operationName)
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

const char* DigHsbPropertySet::GetPropertyName(UINT index)
{
    const char* name = NULL;
    if (index < m_numberOfProperties && index >= 0)
        name = propertyTable[index].propertyName;
    return name;
}

const char* DigHsbPropertySet::GetOperationName(UINT index)
{
    const char* name = NULL;
    if (index < m_numberOfOperations && index >= 0)
        name = operationTable[index].operationName;
    return name;
}

UINT DigHsbPropertySet::GetOperationDataSize(UINT index)
{
    UINT dataSize = 0;
    if (index < m_numberOfOperations && index >= 0)
        dataSize = operationTable[index].dataSize;
    return dataSize;
}

int DigHsbPropertySet::GetOperationSampleCount(UINT index)
{
    int sampleCount = 0;
    if (operationTable[index].type != CX_OPERATION_TYPE_NULL)
        sampleCount = 1;
    if (operationTable[index].arrayData)
        sampleCount = GetProperty("Last Length").GetIntValue();
    return sampleCount;
}

CX_OPERATION_TYPE DigHsbPropertySet::GetOperationType(UINT index)
{
    CX_OPERATION_TYPE type = CX_OPERATION_TYPE_NULL;
    if (index < m_numberOfOperations && index >= 0)
        type = operationTable[index].type;
    return type;
}

BOOL DigHsbPropertySet::IsOperationArrayData(UINT index)
{
    BOOL arrayData = FALSE;
    if (index < m_numberOfOperations && index >= 0)
        arrayData = operationTable[index].arrayData;
    return arrayData;
}

DigHsbPropertySet::DigHsbPropertySet ()
{
    m_hardwareStates = NULL;
    m_slots = NULL;
    m_channels = NULL;
    m_numberOfProperties = (sizeof (propertyTable ) / sizeof (CXPropertyInfo)) - 1;
    m_numberOfOperations = (sizeof (operationTable) / sizeof (CXOperationInfo)) - 1;
    memset(reinterpret_cast<void*>(&m_editState),0,sizeof(DigHsbChannelState));
    memset(reinterpret_cast<void*>(&m_storedState),0,sizeof(DigHsbChannelState));
}

// Copy and assignment are not allowed.
//DigHsbPropertySet::DigHsbPropertySet (const DigHsbPropertySet& source)
//{
//    *this = source;
//}

//DigHsbPropertySet& DigHsbPropertySet::operator = (const DigHsbPropertySet& source)
//{
//    return *this;
//}

void DigHsbPropertySet::ReleaseStates ()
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
DigHsbPropertySet::~DigHsbPropertySet ()
{
    ReleaseStates ();
}
