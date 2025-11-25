//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Flash information.
// Used by boxed and test head boards.
//---------------------------------------------------------------------------

#include "AwgHsbPropertySet.h"
#include "AwgHsbIDriver.h"
//#include "StringTranslate.h"

#define PUNITS_SAMPLERATE          1
#define PUNITS_VOLT                2
#define PUNITS_RAD                 3
#define PVALID_FORCE               1
#define PRANGE_FORCE               1
#define STEXT_GAIN                 1
#define STEXT_ATTEN                2
#define STEXT_RANGE                3
#define STEXT_FILTER               4
#define STEXT_TRIGGER              5
#define STEXT_DUT_CONNECTION       7
#define STEXT_COAX_CONNECTION      8
#define STEXT_REFERENCE            9
#define STEXT_SYNCBUS_LINE         10
#define STEXT_CLOCK                11
#define DTEXT_WAVEFORM             12
#define STEXT_OUT_OF_AC_SPEC       13
#define STEXT_SAMPLE_RATE_MODE     14
#define STEXT_INVERT_Q             15
#define STEXT_MARKER_SYNCBUS_LINE  16
#define DTEXT_MARKER               17
#define STEXT_HOLD_LAST_VALUE      18
#define DTEXT_JUMP_PATTERN         19
#define STEXT_STATUS               20

static AwgHsbChannelState* stateProto = NULL;  // Only used for compiler prototype.
static CXPropertyInfo propertyTable [] = 
{        // Name                    type          editable  setable        text              units          valid          range    classification   sharedResources   offset

    "Selected Waveform",   CX_PROPERTY_TYPE_ENUM,   TRUE,     TRUE,     DTEXT_WAVEFORM,        0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (selectedWaveform)
    "Waveform Points",     CX_PROPERTY_TYPE_INT32,  FALSE,    TRUE,     0,                     0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (selectedNumPoints)       
    "Waveform Loops",      CX_PROPERTY_TYPE_INT16,  TRUE,     TRUE,     0,                     0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (loopCount)
    "Waveform Offset",     CX_PROPERTY_TYPE_INT32,  TRUE,     TRUE,     0,                     0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (waveformOffset)

    "Clear Marker",        CX_PROPERTY_TYPE_ENUM,   TRUE,     TRUE,     DTEXT_MARKER,          0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (selectedClearMarker)
    "Clear Marker Name",   CX_PROPERTY_TYPE_STRING, TRUE,     TRUE,     0,                     0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (clearMarkerName)
    "Jump Pattern",        CX_PROPERTY_TYPE_ENUM,   TRUE,     TRUE,     DTEXT_JUMP_PATTERN,    0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (selectedJumpPattern)
    "Jump Pattern Name",   CX_PROPERTY_TYPE_STRING, TRUE,     TRUE,     0,                     0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (jumpPatternName)

    "Clock",               CX_PROPERTY_TYPE_ENUM,   TRUE,     TRUE,     STEXT_CLOCK,           0,             0,             0,         1,               0x3,        HS_STRUCT_OFFSET (sampleClock)
    "Clock Freq",          CX_PROPERTY_TYPE_DOUBLE, TRUE,     TRUE,     0,               PUNITS_SAMPLERATE,   0,             0,         1,               0x3,        HS_STRUCT_OFFSET (clockFreq)  
    "Sample Rate",         CX_PROPERTY_TYPE_DOUBLE, TRUE,     TRUE,     0,               PUNITS_SAMPLERATE,   0,             0,         1,               0x3,        HS_STRUCT_OFFSET (sampleRate)
    "Lo Freq",             CX_PROPERTY_TYPE_DOUBLE, TRUE,     TRUE,     0,               PUNITS_SAMPLERATE,   0,             0,         1,               0x0,        HS_STRUCT_OFFSET (loFrequency)
    "Divider",             CX_PROPERTY_TYPE_INT32,  TRUE,     FALSE,    0,                     0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (divVal)   
    "Interpolation",       CX_PROPERTY_TYPE_INT32,  TRUE,     TRUE,     0,                     0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (interpolationRatio)   

    "Sine Frequency",      CX_PROPERTY_TYPE_DOUBLE, TRUE,     TRUE,     0,               PUNITS_SAMPLERATE,   0,             0,         1,               0x0,        HS_STRUCT_OFFSET (sineFreq)
    "Sine Phase",          CX_PROPERTY_TYPE_DOUBLE, TRUE,     TRUE,     0,               PUNITS_RAD,          0,             0,         1,               0x0,        HS_STRUCT_OFFSET (sinePhase)

    "Start Syncline",      CX_PROPERTY_TYPE_ENUM,   TRUE,     TRUE,  STEXT_SYNCBUS_LINE,       0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (syncCon[AWGHSB_SYNC_START]) 
    "Stop Syncline",       CX_PROPERTY_TYPE_ENUM,   TRUE,     TRUE,  STEXT_SYNCBUS_LINE,       0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (syncCon[AWGHSB_SYNC_STOP])    
    "Next Syncline",       CX_PROPERTY_TYPE_ENUM,   TRUE,     TRUE,  STEXT_SYNCBUS_LINE,       0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (syncCon[AWGHSB_SYNC_NEXT])    
    "Trigger Syncline",    CX_PROPERTY_TYPE_ENUM,   TRUE,     TRUE,  STEXT_SYNCBUS_LINE,       0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (syncCon[AWGHSB_SYNC_SINGLESTEP])
    "Marker Syncline",     CX_PROPERTY_TYPE_ENUM,   TRUE,     TRUE,  STEXT_MARKER_SYNCBUS_LINE,0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (markerLine)

    "Hold Last Value",     CX_PROPERTY_TYPE_ENUM,   TRUE,     TRUE,  STEXT_HOLD_LAST_VALUE,    0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (holdLastValFlag)
    "DC On Stop",          CX_PROPERTY_TYPE_DOUBLE, TRUE,     TRUE,     0,               PUNITS_VOLT,         0,             0,         1,               0x0,        HS_STRUCT_OFFSET (dcOnStopVal)
    "DC Output",           CX_PROPERTY_TYPE_DOUBLE, TRUE,     TRUE,     0,               PUNITS_VOLT,         0,             0,         1,               0x0,        HS_STRUCT_OFFSET (staticDc)

    "Status",              CX_PROPERTY_TYPE_ENUM,   TRUE,     TRUE,  STEXT_STATUS,             0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (state)
    "Flags",               CX_PROPERTY_TYPE_INT16,  TRUE,     TRUE,     0,                     0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (seqFlag)   


    "Out of AC Spec",      CX_PROPERTY_TYPE_ENUM,   TRUE,     TRUE,  STEXT_OUT_OF_AC_SPEC,     0,             0,             0,         1,               0x3,        HS_STRUCT_OFFSET (clockMode)
    "Sample Rate Mode",    CX_PROPERTY_TYPE_ENUM,   TRUE,     TRUE,  STEXT_SAMPLE_RATE_MODE,   0,             0,             0,         1,               0x3,        HS_STRUCT_OFFSET (sampleRateModeFlag)
    "Extended",            CX_PROPERTY_TYPE_ENUM,   TRUE,     TRUE,  STEXT_OUT_OF_AC_SPEC,                        0,             0,             0,         1,               0x3,        HS_STRUCT_OFFSET (extendedModeFlag)
    "Pattern Gain",        CX_PROPERTY_TYPE_FLOAT,  TRUE,     TRUE,  0,                        0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (patternGain)   
    "Invert Q",            CX_PROPERTY_TYPE_ENUM,   TRUE,     TRUE,  STEXT_INVERT_Q,           0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (invertQ)

    "Dut Connection",      CX_PROPERTY_TYPE_ENUM,   TRUE,     TRUE,  STEXT_DUT_CONNECTION,     0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (connection) 
    "Coax Connection",     CX_PROPERTY_TYPE_ENUM,   TRUE,     TRUE,  STEXT_COAX_CONNECTION,    0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (connection) 

    "Range",               CX_PROPERTY_TYPE_DOUBLE, TRUE,     TRUE,  0,                  PUNITS_VOLT,         0,             0,         1,               0x0,        HS_STRUCT_OFFSET (range) 
    "Filter",              CX_PROPERTY_TYPE_ENUM,   TRUE,     TRUE,  STEXT_FILTER,             0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (filter)
    "Offset",              CX_PROPERTY_TYPE_ENUM,   TRUE,     TRUE,  STEXT_REFERENCE,          0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (reference)
//  "Gain",                CX_PROPERTY_TYPE_ENUM,   FALSE,    TRUE,  STEXT_GAIN,               0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (gain)
//  "Attenuation",         CX_PROPERTY_TYPE_ENUM,   FALSE,    TRUE,  STEXT_ATTEN,              0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (atten)
  
    "Dac Value",           CX_PROPERTY_TYPE_FLOAT,  TRUE,     TRUE,  0,                  PUNITS_VOLT,         0,             0,         1,               0x0,       HS_STRUCT_OFFSET (offsetDac)
//  "Offset Dac Bit",      CX_PROPERTY_TYPE_INT32, FALSE,     TRUE,  0,                        0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (offsetDacBits) 
//  "Comp Dac",            CX_PROPERTY_TYPE_FLOAT,  FALSE,    TRUE,  0,                        0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (compDac) 
//  "Comp Dac Bit",        CX_PROPERTY_TYPE_INT32, FALSE,     TRUE,  0,                        0,             0,             0,         1,               0x0,       HS_STRUCT_OFFSET (compDacBits)

    "Dut Pos",             CX_PROPERTY_TYPE_RELAY_OC, FALSE,  TRUE,  0,                        0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (gdtRelays[AWGHSB_DUT_POS_RELAY])    
    "Dut Neg",             CX_PROPERTY_TYPE_RELAY_OC, FALSE,  TRUE,  0,                        0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (gdtRelays[AWGHSB_DUT_NEG_RELAY])    
    "Dut A+",              CX_PROPERTY_TYPE_RELAY_OC, FALSE,  TRUE,  0,                        0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (gdtRelays[AWGHSB_DUT_P_A_RELAY])    
    "Dut B+",              CX_PROPERTY_TYPE_RELAY_OC, FALSE,  TRUE,  0,                        0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (gdtRelays[AWGHSB_DUT_P_B_RELAY])  
    "Dut A-",              CX_PROPERTY_TYPE_RELAY_OC, FALSE,  TRUE,  0,                        0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (gdtRelays[AWGHSB_DUT_N_A_RELAY]) 
    "Dut B-",              CX_PROPERTY_TYPE_RELAY_OC, FALSE,  TRUE,  0,                        0,             0,             0,         1,               0x0,       HS_STRUCT_OFFSET (gdtRelays[AWGHSB_DUT_N_B_RELAY]) 
    "Output Relay",        CX_PROPERTY_TYPE_RELAY_OC, FALSE,  TRUE,  0,                        0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (gdtRelays[AWGHSB_OUTPUT_RELAY])    

    "Abus1",               CX_PROPERTY_TYPE_RELAY_OC, FALSE,  TRUE,  0,                        0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (gdtRelays[AWGHSB_ABUS1_P_RELAY]) 
    "Abus2",               CX_PROPERTY_TYPE_RELAY_OC, FALSE,  TRUE,  0,                        0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (gdtRelays[AWGHSB_ABUS2_RELAY]) 
    "Abus3",               CX_PROPERTY_TYPE_RELAY_OC, FALSE,  TRUE,  0,                        0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (gdtRelays[AWGHSB_ABUS3_N_RELAY]) 
    "Abus4",               CX_PROPERTY_TYPE_RELAY_OC, FALSE,  TRUE,  0,                        0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (gdtRelays[AWGHSB_ABUS4_RELAY]) 
    "System Coax",         CX_PROPERTY_TYPE_RELAY_OC, TRUE,   TRUE,  0,                        0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (gdtRelays[AWGHSB_SYS_COAX_RELAY])   
    "Cal Coax",            CX_PROPERTY_TYPE_RELAY_OC, TRUE,   TRUE,  0,                        0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (gdtRelays[AWGHSB_CAL_COAX_RELAY])  
    "User Coax",           CX_PROPERTY_TYPE_RELAY_OC, TRUE,   TRUE,  0,                        0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (gdtRelays[AWGHSB_USER_COAX_RELAY])  
    "Dut RefA",            CX_PROPERTY_TYPE_RELAY_OC, FALSE,  TRUE,  0,                        0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (gdtRelays[AWGHSB_REF_A_RELAY])  
    "Dut RefB",            CX_PROPERTY_TYPE_RELAY_OC, FALSE,  TRUE,  0,                        0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (gdtRelays[AWGHSB_REF_B_RELAY])  
    "Offset Dac Relay",    CX_PROPERTY_TYPE_RELAY_OC, FALSE,  TRUE,  0,                        0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (gdtRelays[AWGHSB_OFFSET_DAC_RELAY]) 
    "Offset Ground Relay", CX_PROPERTY_TYPE_RELAY_OC, FALSE,  TRUE,  0,                        0,             0,             0,         1,               0x0,        HS_STRUCT_OFFSET (gdtRelays[AWGHSB_OFFSET_GROUND_RELAY])    
    ""
};
static CXOperationInfo operationTable [] = 
{// Name                  type                        Data size
    "Initialize",         CX_OPERATION_TYPE_NULL,     0,  FALSE,  
    "Initialize Seq Mem", CX_OPERATION_TYPE_NULL,     0,  FALSE,  
    "Update Status",      CX_OPERATION_TYPE_NULL,     0,  FALSE,
    "Start",              CX_OPERATION_TYPE_NULL,     0,  FALSE,
    "Stop",               CX_OPERATION_TYPE_NULL,     0,  FALSE,
    "Clear Marker",       CX_OPERATION_TYPE_NULL,     0,  FALSE,
    "Clear All Markers",  CX_OPERATION_TYPE_NULL,     0,  FALSE,
    "Generate",           CX_OPERATION_TYPE_NULL,     0,  FALSE,
    "Apply",              CX_OPERATION_TYPE_NULL,     0,  FALSE,
    ""
};

static const char* dutConnectionStrings[] =
{
    "None",
    "Output A Single Ended +",
    "Output A Single Ended -", 
    "Output A Balanced",
    "Output B Single Ended +",
    "Output B Single Ended -", 
    "Output B Balanced",
    "Analog Single Ended +", 
    "Analog Single Ended -",
    "Analog Balanced",
    "Analog Kelvin Single Ended +",
    "Analog Kelvin Single Ended -",
    "Analog Kelvin Balanced",
    "Analog Output A Single Ended +", 
    "Analog Output A Single Ended -",
    "Analog Output A Balanced", 
    "Analog Output B Single Ended +", 
    "Analog Output B Single Ended -",
    "Analog Output B Balanced",
    "Analog Output A Kelvin Single Ended +", 
    "Analog Output A Kelvin Single Ended -", 
    "Analog Output A Kelvin Balanced", 
    "Analog Output B Kelvin Single Ended +", 
    "Analog Output B Kelvin Single Ended -", 
    "Analog Output B Kelvin Balanced", 
    NULL
};

//This has to match the order of the DIGHSB_CONN_TYPE enum
static const char *completeDutConnectionStrings[] =
{
    "None",
    "Output A Single Ended +",
    "Output A Single Ended -", 
    "Output A Balanced",
    "Output B Single Ended +",
    "Output B Single Ended -", 
    "Output B Balanced",
    "Analog Single Ended +", 
    "Analog Single Ended -",
    "Analog Balanced",
    "Analog Kelvin Single Ended +",
    "Analog Kelvin Single Ended -",
    "Analog Kelvin Balanced",
    "Cal Single Ended +",
    "Cal Single Ended -",
    "Cal Balanced",
    "System Coax",
    "User Coax",
    "Cal Coax",
    "Analog Output A Single Ended +", 
    "Analog Output A Single Ended -",
    "Analog Output A Balanced", 
    "Analog Output B Single Ended +", 
    "Analog Output B Single Ended -",
    "Analog Output B Balanced",
    "Analog Output A Kelvin Single Ended +", 
    "Analog Output A Kelvin Single Ended -", 
    "Analog Output A Kelvin Balanced", 
    "Analog Output B Kelvin Single Ended +", 
    "Analog Output B Kelvin Single Ended -", 
    "Analog Output B Kelvin Balanced",     
    NULL
};
static const char* coaxConnectionStrings[] =
{
    "System Coax", 
    "User Coax",
    "Cal Coax",
    NULL
};

static const char* triggerStrings[] =
{
    "CPU",
    "sync",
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
static const char* markerSyncbusStrings[] =
{
    "sync1",     
    "sync2",     
    "sync3",  
    "sync4",  
    "sync5",  
    "sync6",  
    "sync7",  
    "sync8",  
    "Disabled",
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

static const char* swgFilterStrings[] =
{
 //   "Disconnected",
    "100 MHz",
    "50 MHz",
    "10 MHz",
    "Bypass",
    NULL
};
static const char* awgFilterStrings[] =
{
//    "Disconnected",
    "100 MHz",
    "70 MHz",
    "50 MHz",
    "Bypass",
    NULL
};
static const char* completeFilterStrings[] =
{
    "Disconnected",
    "100 MHz",
    "70 MHz",
    "50 MHz",
    "10 MHz",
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
static const char* outOfACSpecStrings[] =
{
    "Disable",
    "Enable",
    "Extended",
    NULL
};
static const char* sampleRateModeStrings[] =
{
    "Real",
    "Complex",
    NULL
};
static const char *invertQStrings[] =
{
    "Non-Invert",
    "Invert",
    NULL
};
static const char *holdLastValueStrings[] =
{
    "Return to DC",
    "Hold Last Value",
    NULL
};
static const char *statusStrings[] =
{
    "Idle",
    "Init", 
    "Load",
    "Fetch",
    "Wait",
    "Armed",
    "Running",
    "Unknown",
    NULL
};

int AwgHsbPropertySet::TranslateWaveformName(const char* text)
{
    int index = -1;
    //int count = 0;
    int wfCount = 0;
    int seqCount = 0;
    AWGHSB_WAVEFORM_TYPE waveform;
    AWGHSB_SEQUENCE_TYPE sequence;
    if(m_slots && m_channels)
    {
        StiAwgHsbBoard  *board =  AwgHsbGetTestHeadBoard(*m_slots);
        UINT curUsedWaveform = board->GetWaveformCount(*m_channels);
        while (wfCount < curUsedWaveform)
        {
            board->GetWaveform(*m_channels, wfCount, waveform);
            if (strcmp(text, waveform.name) == 0)
                return wfCount;
            wfCount++;
        }
        UINT curUsedSeq = board->GetSequenceCount(*m_channels);
        while (seqCount < curUsedSeq)
        {
            board->GetSequence(*m_channels, seqCount, sequence);
            if (strcmp(text, sequence.name) == 0)
            {
                index = wfCount + seqCount;
                return index;
            }
            seqCount++;
        }
    }
    return index;
}
int AwgHsbPropertySet::TranslateMarkedWaveformName(const char* text)
{
    int index = -1;
    int count = 0;
    AWGHSB_WAVEFORM_TYPE waveform;
    if(m_slots && m_channels)
    {
        StiAwgHsbBoard  *board =  AwgHsbGetTestHeadBoard(*m_slots);
        UINT curUsedWaveform = board->GetWaveformCount(*m_channels);
        while (count < curUsedWaveform)
        {
            board->GetWaveform(*m_channels, count, waveform);
            if(waveform.markerEnabled)
            {
                if (strcmp(text, waveform.name) == 0)
                    return count;
            }
            count++;
        }
    }
    return index;
}

int AwgHsbPropertySet::TranslateJumpPatternName(const char* text)
{
    int index = -1;
    int count = 0;
    if(m_slots && m_channels)
    {
        StiAwgHsbBoard  *board =  AwgHsbGetTestHeadBoard(*m_slots);
        AwgHsbDma **dmaTable = board->GetDmaTable(*m_channels);
        for(int i = 0; i < AWGHSB_MAX_DMA;  i++)
        {
            AwgHsbDma *tmp = dmaTable[i];
            AwgHsbDma *tmp2;
            while(tmp != NULL)
            {
                tmp2 = tmp;
                tmp = tmp->next;
                if (strcmp(text, tmp2->name) == 0)
                    return (count+1);
                count++;
            }
        }
    }
    return index;
}

int AwgHsbPropertySet::CreateWaveformList (char* text)
{
    char* place = text;
    int wfCount = 0;
    int seqCount = 0;
    int count = 0;
    AWGHSB_WAVEFORM_TYPE waveform;
    AWGHSB_SEQUENCE_TYPE sequence;
    if(m_slots && m_channels)
    {
        StiAwgHsbBoard  *board =  AwgHsbGetTestHeadBoard(*m_slots);
        UINT curUsedWaveform = board->GetWaveformCount(*m_channels);
        while (wfCount < curUsedWaveform)
        {
            board->GetWaveform(*m_channels, wfCount, waveform);
            strcpy (place, waveform.name);
            place += strlen (waveform.name);
            *place++ = '\n';
            wfCount++;
        }
        UINT curUsedSeq = board->GetSequenceCount(*m_channels);
        while (seqCount < curUsedSeq)
        {
            board->GetSequence(*m_channels, seqCount, sequence);
            strcpy (place, sequence.name);
            place += strlen (sequence.name);
            *place++ = '\n';
            seqCount++;
        }
        count = wfCount+seqCount;
    }
    if(count == 0)
    {
        strcpy (place, " ");//need a space, otherwise will crash the GDT pannel, val is looking into it
        place++;
        count = 1;
    }
    *place = '\0';
    
    return count;  
}
int AwgHsbPropertySet::CreateMarkerList (char* text)
{
    char* place = text;
    int markerCount = 0;
    int wfCount = 0;
    AWGHSB_WAVEFORM_TYPE waveform;
    if(m_slots && m_channels)
    {
        StiAwgHsbBoard  *board =  AwgHsbGetTestHeadBoard(*m_slots);
        UINT curUsedWaveform = board->GetWaveformCount(*m_channels);
        while (wfCount < curUsedWaveform)
        {
            board->GetWaveform(*m_channels, wfCount, waveform);
            if(waveform.markerEnabled)
            {
                strcpy (place, waveform.name);
                place += strlen (waveform.name);
                *place++ = '\n';
                markerCount++;
            }
            wfCount++;
        }
    }
    if(markerCount == 0)
    {
        strcpy (place, " "); //need a space, otherwise will crash the GDT pannel, val is looking into it
        place++;
        markerCount = 1;
    }
    *place = '\0';
    
    return markerCount;  
}
int AwgHsbPropertySet::CreateJumpPatternList (char* text)
{
    char* place = text;
    int patternCount = 0;
    if(m_slots && m_channels)
    {
        strcpy (place, " \n");
        place += 2;
        patternCount++;
        StiAwgHsbBoard  *board =  AwgHsbGetTestHeadBoard(*m_slots);
        AwgHsbDma **dmaTable = board->GetDmaTable(*m_channels);
        for(int i = 0; i < AWGHSB_MAX_DMA;  i++)
        {
            AwgHsbDma *tmp = dmaTable[i];
            AwgHsbDma *tmp2;
            while(tmp != NULL)
            {
                tmp2 = tmp;
                tmp = tmp->next;
                strcpy (place, tmp2->name);
                place += strlen (tmp2->name);
                *place++ = '\n';
                patternCount++;
            }
        }
        *place = '\0';
    }
    return patternCount;  
}
int AwgHsbPropertySet::CreateSpecialText(char* text, int id)
{
    int count = -1;
    switch (id)
    {
    case STEXT_FILTER://need to to pick the right filter strings depending on which instrument is being used
        {
        if(m_slots)
            {
            if(AwgHsbIsSwgHsb(*m_slots))
                count = WholeList(text, swgFilterStrings);
            else
                count = WholeList(text, awgFilterStrings);
            }
        else
            count = WholeList(text, completeFilterStrings);
        }
        break;
    case STEXT_CLOCK:
        count = WholeList(text, clockStrings);
        break;
    case STEXT_REFERENCE:
        count = WholeList(text, offsetStrings);
        break;
    case STEXT_TRIGGER:
        count = WholeList(text, triggerStrings);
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
    case STEXT_MARKER_SYNCBUS_LINE:
        count = WholeList(text, markerSyncbusStrings);
        break;
    case STEXT_OUT_OF_AC_SPEC:
        count = WholeList(text, outOfACSpecStrings);
        break;
    case STEXT_SAMPLE_RATE_MODE:
        count = WholeList(text, sampleRateModeStrings);
        break;
    case STEXT_INVERT_Q:
        count = WholeList(text, invertQStrings);
        break;
    case STEXT_HOLD_LAST_VALUE:
        count = WholeList(text, holdLastValueStrings);
        break;
    case STEXT_STATUS:
        count = WholeList(text, statusStrings);
        break;
    case DTEXT_WAVEFORM:
        count = CreateWaveformList (text);
        break;
    case DTEXT_MARKER:
        count = CreateMarkerList (text);
        break; 
    case DTEXT_JUMP_PATTERN:
        count = CreateJumpPatternList (text);
        break;
    default:
        count = CXPropertySet::CreateSpecialText(text, id);
        break;
    }
    return count;
}
                         //value for text
char* AwgHsbPropertySet::SpecialTextForValue (char* text, int id, int item)
{
    switch (id)
    {
    case STEXT_FILTER:
        if(item == 0)
            strcpy(text, "Disconnected");
        else
            GetSpecialText(text, completeFilterStrings, item);
        break;
    case STEXT_CLOCK:
        GetSpecialText(text, clockStrings, item);
        break;
    case STEXT_REFERENCE:
        GetSpecialText(text, completeOffsetStrings, item);
        break;
    case STEXT_TRIGGER:
        GetSpecialText(text, triggerStrings, item);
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
    case STEXT_MARKER_SYNCBUS_LINE:
        GetSpecialText(text, markerSyncbusStrings, item);
        break;
    case STEXT_OUT_OF_AC_SPEC:
        GetSpecialText(text, outOfACSpecStrings, item);
        break;
    case STEXT_SAMPLE_RATE_MODE:
        GetSpecialText(text, sampleRateModeStrings, item);
        break;    
    case STEXT_INVERT_Q:
        GetSpecialText(text, invertQStrings, item);
        break;
    case STEXT_HOLD_LAST_VALUE:
        GetSpecialText(text, holdLastValueStrings, item);
        break;
    case STEXT_STATUS:
        GetSpecialText(text, statusStrings, item);
        break;
    case DTEXT_WAVEFORM:
        if(m_slots && m_channels)
        {
            StiAwgHsbBoard  *board =  AwgHsbGetTestHeadBoard(*m_slots);
            UINT curUsedWaveform = board->GetWaveformCount(*m_channels);
            UINT seqCount = board->GetSequenceCount(*m_channels);
            strcpy(text,"None Loaded");
            if(curUsedWaveform > 0 || seqCount > 0)
            {
                strcpy(text,"None Selected");
                if(item >= 0)
                {
                    if(item < curUsedWaveform)
                    {
                        AWGHSB_WAVEFORM_TYPE waveform;
                        if(board->GetWaveform(*m_channels, item, waveform))
                            strcpy (text, waveform.name);
                    }
                    else
                    {
                        AWGHSB_SEQUENCE_TYPE sequence;
                        item -= curUsedWaveform;
                        if(board->GetSequence(*m_channels, item, sequence))
                            strcpy (text, sequence.name);
                    }
                }
            }
        }
        break;
    case DTEXT_MARKER:
        {
        if(m_slots && m_channels)
            {
            StiAwgHsbBoard  *board =  AwgHsbGetTestHeadBoard(*m_slots);
            //UINT curUsedWaveform = board->GetWaveformCount(*m_channels);
            AWGHSB_WAVEFORM_TYPE waveform;
            board->GetWaveform(*m_channels, item, waveform);
            if(waveform.markerEnabled)
                strcpy (text, waveform.name);
            else
                strcpy(text,"None Loaded");
            }
        }
        break;
    case DTEXT_JUMP_PATTERN:
        {
        if(m_slots && m_channels)
            {
            int count = 0;
            StiAwgHsbBoard  *board =  AwgHsbGetTestHeadBoard(*m_slots);
            AwgHsbDma **dmaTable = board->GetDmaTable(*m_channels);
            for(int i = 0; i < AWGHSB_MAX_DMA;  i++)
                {
                AwgHsbDma *tmp = dmaTable[i];
                AwgHsbDma *tmp2;
                while(tmp != NULL)
                    {
                    tmp2 = tmp;
                    tmp = tmp->next;
                    if(count == (item-1))
                        {
                        strcpy (text, tmp2->name);
                        return text;
                        }
                    count++;
                    }
                }
            *text= '\0';  
            }
        }
        break;
    }

    return text;
}
                       //text for value
int AwgHsbPropertySet::EvaluateSpecialText(const char* text, int id)
{
    int item = -1;
    switch (id)
    {
    case STEXT_FILTER:
        item = TranslateSpecialText(text, completeFilterStrings); 
        break;
    case STEXT_CLOCK:
        item = TranslateSpecialText(text, clockStrings);
        break;
    case STEXT_REFERENCE:
        item = TranslateSpecialText(text, completeOffsetStrings);
        break;
    case STEXT_TRIGGER:
        item = TranslateSpecialText(text, triggerStrings);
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
    case STEXT_MARKER_SYNCBUS_LINE:
        item = TranslateSpecialText(text, markerSyncbusStrings);
        break;
    case STEXT_OUT_OF_AC_SPEC:
        item = TranslateSpecialText(text, outOfACSpecStrings);
        break;
    case STEXT_SAMPLE_RATE_MODE:
        item = TranslateSpecialText(text, sampleRateModeStrings);
        break;
    case STEXT_INVERT_Q:
        item = TranslateSpecialText(text, invertQStrings);
        break;
    case STEXT_HOLD_LAST_VALUE:
        item = TranslateSpecialText(text, holdLastValueStrings);
        break;
    case STEXT_STATUS:
        item = TranslateSpecialText(text, statusStrings);
        break;
    case DTEXT_WAVEFORM:
        item = TranslateWaveformName(text);
        break;
    case DTEXT_MARKER:
        item = TranslateMarkedWaveformName(text);
        break;
    case DTEXT_JUMP_PATTERN:
        item = TranslateJumpPatternName(text);
        break;
    }
    return item;
}

STI_UNITS AwgHsbPropertySet::GetUnits (BOOL display, int id)
{
    STI_UNITS units = U_NULL;
    switch (id)
    {
    case PUNITS_SAMPLERATE:
        units = U_Hz;
        break;
    case PUNITS_VOLT:
        units = U_V;
        break;
    case PUNITS_RAD:
        units = U_rad;
        break;
    default:
        units = CXPropertySet::GetUnits(display, id);
        break;
    }
    return units;
}

BOOL AwgHsbPropertySet::IsValidEditValue (int id)
{
    BOOL valid = TRUE;
    switch (id)
    {
    }
    return valid;
}

BOOL AwgHsbPropertySet::CreateSet (UINT* slots, UINT* channels, UINT count)
{
    BOOL success = TRUE;
    StiAwgHsbBoard* board;
    ReleaseStates ();
    m_hardwareStates = new AwgHsbChannelState* [count];
    m_slots          = new UINT [count];
    m_channels       = new UINT [count];
    m_channelCount   = count;
    for (UINT i = 0 ; i < count ; i++)
    {
        m_hardwareStates[i] = NULL;
        m_slots[i] = 0;
        m_channels[i] = 0;
        board = AwgHsbGetTestHeadBoard(slots[i]);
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

BOOL AwgHsbPropertySet::CreateSet(PGID_HANDLE pinGroupId)
{
    return CXPropertySet::CreateSet(pinGroupId);
}

BOOL AwgHsbPropertySet::CreateSet(const char* pinGroupName)
{
    return CXPropertySet::CreateSet(pinGroupName);
}

char* AwgHsbPropertySet::GetEditPointer(int offset)
{
    char* pointer = (char*) &m_editState + offset;
    return pointer;
}

char* AwgHsbPropertySet::GetStoredPointer(int offset)
{
    char* pointer = (char*) &m_storedState + offset;
    return pointer;
}

char* AwgHsbPropertySet::GetHardwarePointer(UINT channelIndex, int offset)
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

BOOL AwgHsbPropertySet::IsHardwarePtrValid(UINT channelIndex)
{
    BOOL valid = FALSE;
    if (m_hardwareStates)
        if (channelIndex < m_channelCount)
            if (m_hardwareStates[channelIndex])
                valid = TRUE;
    return valid;
}

char* AwgHsbPropertySet::GetPhysicalName(UINT channelIndex, char* text)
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

void AwgHsbPropertySet::EditHardwareState()
{   // Hardware(0) goes into edit
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_editState, m_hardwareStates[0], sizeof(m_storedState));
}

void AwgHsbPropertySet::EditStoredState()
{   // Stored goes into edit
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_editState, &m_storedState, sizeof(m_storedState));
}

void AwgHsbPropertySet::StoreEditState()
{   // Edit goes into stored
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_storedState, &m_editState, sizeof(m_storedState));
}

void AwgHsbPropertySet::StoreHardwareState()
{   // Hardware(0) goes into stored
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_storedState, m_hardwareStates[0], sizeof(m_storedState));
}

void AwgHsbPropertySet::TestEditState()
{
   // if (m_channelCount)
        //DigHsbTestAndUpdateState (m_slots[0], m_channels[0], m_editState);
}

void AwgHsbPropertySet::GotoEditState()
{
    for (UINT i = 0 ; i < m_channelCount ; i++)
        AwgHsbGotoStoredState (m_slots[i], m_channels[i], m_editState);
}

void AwgHsbPropertySet::GotoStoredState()
{
    for (UINT i = 0 ; i < m_channelCount ; i++)
        AwgHsbGotoStoredState (m_slots[i], m_channels[i], m_storedState);
}

CXPropertyInfo* AwgHsbPropertySet::LookupInfo (const char* propertyName)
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

CXProperty AwgHsbPropertySet::GetProperty(UINT index)
{
    CXPropertyInfo* info = NULL;
    if (index < m_numberOfProperties)
        info = &propertyTable[index];
    CXProperty prop (*this, *info, 0);
    return prop;
}


CXProperty AwgHsbPropertySet::GetProperty(const char* property)
{
    UINT index = GetPropertyIndex (property);
    CXPropertyInfo* info = NULL;
    if (index < m_numberOfProperties)
        info = &propertyTable[index];
    CXProperty prop (*this, *info, 0);
    return prop;
}

BOOL AwgHsbPropertySet::IsProperty(const char* property)
{
    return GetPropertyIndex(property) < m_numberOfProperties;
}

BOOL AwgHsbPropertySet::IsOperation(const char* operation)
{
    return GetOperationIndex(operation) < m_numberOfOperations;
}

UINT AwgHsbPropertySet::GetPropertyIndex(const char* propertyName)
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

void AwgHsbPropertySet::DoOperation(UINT operationIndex, void* data, int countPerChannel)
{
    //float* floatData = (float*) data;
    if (operationIndex == AWGHSB_OPER_INITIALIZE)
    {
        UINT last_slot = 0;
        for(UINT i = 0 ; i <  m_channelCount; i++)
        {
            UINT slot = m_slots[i];
            if(slot != last_slot)
                AwgHsbBoardInit(slot,TRUE, TRUE);
            last_slot = slot;
        }
        EditHardwareState();
        return;
    }
    //double range = m_editState.range;
    for (UINT i = 0 ; i < m_channelCount ; i++)
    {
        switch (operationIndex)
        {
            case AWGHSB_OPER_HARDSTATE:
                AwgHsbSyncShadow(m_slots[i]);
                break;
            case AWGHSB_OPER_START:
                AwgHsbGdtStart  (m_slots[i], m_channels[i],m_editState);
            case AWGHSB_OPER_INIT_SEQ_MEM:
                AwgHsbInitSequencer(m_slots[i], m_channels[i]);
                break;
            case AWGHSB_OPER_STOP:
            {
                BOOL triggered = m_editState.trigger[AWGHSB_STOP_MUX] == AWGHSB_TRIGGER_SYNC;
                AwgHsbStop(m_slots[i], m_channels[i], triggered, m_editState.holdLastValFlag);
                break;    
            }
            case AWGHSB_OPER_CLEAR_ALL_MARKERS:
                AwgHsbClearAllMarkers(m_slots[i], m_channels[i]);
                break;
            case AWGHSB_OPER_CLEAR_MARKER:
                AwgHsbClearMarker(m_slots[i], m_channels[i],m_editState.clearMarkerName);
                break;    
            case AWGHSB_OPER_GENERATE_SINEWAVE:
                AwgHsbGenerateSineWave(m_slots[i], m_channels[i], m_editState.sineFreq, m_editState.sinePhase);
                break;
            case AWGHSB_OPER_APPLY_DC:
                AwgHsbSetDcOutput(m_slots[i], m_channels[i], m_editState.staticDc);
                break;
        }
    }
}

void AwgHsbPropertySet::DoOperation(const char* operation, void* data, int countPerChannel)
{
    DoOperation (GetOperationIndex(operation), data, countPerChannel);
}

char* AwgHsbPropertySet::MakeResultString(UINT channelIndex, char* text, double value, BOOL display, BOOL unitDisplay)
{
    STI_UNITS units = GetUnits(display, PUNITS_SAMPLERATE);
    return CXProperty::MakeFloatString(text, value, units, display, unitDisplay);
}

UINT AwgHsbPropertySet::GetOperationIndex(const char* operationName)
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

const char* AwgHsbPropertySet::GetPropertyName(UINT index)
{
    const char* name = NULL;
    if (index < m_numberOfProperties && index >= 0)
        name = propertyTable[index].propertyName;
    return name;
}

const char* AwgHsbPropertySet::GetOperationName(UINT index)
{
    const char* name = NULL;
    if (index < m_numberOfOperations && index >= 0)
        name = operationTable[index].operationName;
    return name;
}

UINT AwgHsbPropertySet::GetOperationDataSize(UINT index)
{
    UINT dataSize = 0;
    if (index < m_numberOfOperations && index >= 0)
        dataSize = operationTable[index].dataSize;
    return dataSize;
}

int AwgHsbPropertySet::GetOperationSampleCount(UINT index)
{
    int sampleCount = 0;
    if (operationTable[index].type != CX_OPERATION_TYPE_NULL)
        sampleCount = 1;
    if (operationTable[index].arrayData)
        sampleCount = GetProperty("Last Length").GetIntValue();
    return sampleCount;
}

CX_OPERATION_TYPE AwgHsbPropertySet::GetOperationType(UINT index)
{
    CX_OPERATION_TYPE type = CX_OPERATION_TYPE_NULL;
    if (index < m_numberOfOperations && index >= 0)
        type = operationTable[index].type;
    return type;
}

BOOL AwgHsbPropertySet::IsOperationArrayData(UINT index)
{
    BOOL arrayData = FALSE;
    if (index < m_numberOfOperations && index >= 0)
        arrayData = operationTable[index].arrayData;
    return arrayData;
}

AwgHsbPropertySet::AwgHsbPropertySet ()
{
    m_hardwareStates = NULL;
    m_slots = NULL;
    m_channels = NULL;
    m_numberOfProperties = (sizeof (propertyTable ) / sizeof (CXPropertyInfo)) - 1;
    m_numberOfOperations = (sizeof (operationTable) / sizeof (CXOperationInfo)) - 1;
    memset(reinterpret_cast<void*>(&m_editState),0,sizeof(AwgHsbChannelState));
    memset(reinterpret_cast<void*>(&m_storedState),0,sizeof(AwgHsbChannelState));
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

void AwgHsbPropertySet::ReleaseStates ()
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
AwgHsbPropertySet::~AwgHsbPropertySet ()
{
    ReleaseStates ();
}
