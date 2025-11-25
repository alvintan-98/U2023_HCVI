//
// Copyright (c) 2000 StepTech Inc.
// All Rights Reserved
//
//---------------------------------------------------------------------------
// OEM Tester Flash information.
// Used by boxed and test head boards.
//---------------------------------------------------------------------------

#include "DigHrPropertySet.h"
#include "DigHrIDriver.h"
//#include "StringTranslate.h"
#include "DigHr.h"
#include "../InitTester.h"


enum punits { 
    PUNITS_SAMPLE_RATE =1,
    PUNITS_DUT_CLK_FREQ,
    PUNITS_OFFSET
};

enum pvalid {
    PVALID_SAMPLE_RATE =1,
    PVALID_TIMEOUT
};

enum stext {
    STEXT_TRIGGER =1,
    STEXT_RANGE,
    STEXT_CONNECTION,
    //STEXT_FILTER,
    STEXT_LP_FILTER,
    STEXT_BR_FILTER,
    STEXT_SAMPLE_CLOCK,
    STEXT_CLOCKMODE,
    STEXT_MARKER,
    STEXT_STATUS
};


static DigHRChannelState* stateProto = NULL;  // Only used for compiler prototype.

static CXPropertyInfo propertyTable [] =  {
// "name" & "type" must match element in gdt xml page design file
// each "offset" corresponds to an element in DigHRChannelState
// Name                type                     editable setable  text                units           valid    range         classification         sharedResource      offset 
    "Samples",          CX_PROPERTY_TYPE_INT32,  TRUE,    TRUE,    0,                  0,              0,       0,            1,                           0x0,          HS_STRUCT_OFFSET (points)                 
    // hardcoded as DIGHR_DEFAULT_TIMEOUT // "Timeout",          CX_PROPERTY_TYPE_DOUBLE, TRUE,    TRUE,    0,            PUNITS_TIMEOUT,     0,             0,            1,                    0x0,          HS_STRUCT_OFFSET (timeout)

    "Trigger",          CX_PROPERTY_TYPE_ENUM,   TRUE,    TRUE,    STEXT_TRIGGER,      0,              0,       0,            1,                    0x0,          HS_STRUCT_OFFSET (trigger)
    "Range",            CX_PROPERTY_TYPE_ENUM,   TRUE,    TRUE,    STEXT_RANGE,        0,              0,       0,            1,                    0x0,          HS_STRUCT_OFFSET (range)
    "Connection",       CX_PROPERTY_TYPE_ENUM,   TRUE,    TRUE,    STEXT_CONNECTION,   0,              0,       0,            1,                    0x0,          HS_STRUCT_OFFSET (connection)
    // these display-only switches to be kept in sync with Connection
    "Ana1/3Switch",     CX_PROPERTY_TYPE_RELAY_OC,   FALSE,   TRUE,    0,                  0,              0,       0,            1,                    0x0,          HS_STRUCT_OFFSET (Ana1Switch)
    "DutPosSwitch",     CX_PROPERTY_TYPE_RELAY_OC,   FALSE,   TRUE,    0,                  0,              0,       0,            1,                    0x0,          HS_STRUCT_OFFSET (DutPosSwitch)
    "AuxPosSwitch",     CX_PROPERTY_TYPE_RELAY_OC,   FALSE,   TRUE,    0,                  0,              0,       0,            1,                    0x0,          HS_STRUCT_OFFSET (AuxPosSwitch)
    "AuxNegSwitch",     CX_PROPERTY_TYPE_RELAY_OC,   FALSE,   TRUE,    0,                  0,              0,       0,            1,                    0x0,          HS_STRUCT_OFFSET (AuxNegSwitch)
    "DutNegSwitch",     CX_PROPERTY_TYPE_RELAY_OC,   FALSE,   TRUE,    0,                  0,              0,       0,            1,                    0x0,          HS_STRUCT_OFFSET (DutNegSwitch)
    "Ana2/4Switch",     CX_PROPERTY_TYPE_RELAY_OC,   FALSE,   TRUE,    0,                  0,              0,       0,            1,                    0x0,          HS_STRUCT_OFFSET (Ana2Switch)
    //
    //"Filter",           CX_PROPERTY_TYPE_ENUM,   TRUE,    TRUE,    STEXT_FILTER,       0,              0,       0,            1,                    0x0,          HS_STRUCT_OFFSET (filter)
    "LpFilter",         CX_PROPERTY_TYPE_ENUM,   TRUE,    TRUE,    STEXT_LP_FILTER,       0,              0,       0,            1,                    0x0,          HS_STRUCT_OFFSET (lpFilter)
    "BrFilter",         CX_PROPERTY_TYPE_ENUM,   TRUE,    TRUE,    STEXT_BR_FILTER,       0,              0,       0,            1,                    0x0,          HS_STRUCT_OFFSET (brFilter)
    "SampleClock",      CX_PROPERTY_TYPE_ENUM,   TRUE,    TRUE,    STEXT_SAMPLE_CLOCK, 0,              0,       0,            1,                    0x0,          HS_STRUCT_OFFSET (clock)
    "SampleRate",       CX_PROPERTY_TYPE_DOUBLE,  TRUE,    TRUE,    0,                  PUNITS_SAMPLE_RATE,              0,       0,            1,                    0x0,          HS_STRUCT_OFFSET (sampleFrequency)
    "DutClkFreq",       CX_PROPERTY_TYPE_DOUBLE,  TRUE,    TRUE,    0,                  PUNITS_DUT_CLK_FREQ,              0,       0,            1,                    0x3,          HS_STRUCT_OFFSET (dutClkFrequency)
    "DutClkWaveform",   CX_PROPERTY_TYPE_ENUM,    TRUE,    TRUE,    STEXT_CLOCKMODE,    0,              0,       0,            1,                    0x3,          HS_STRUCT_OFFSET (dutClkMode)
    //"SyncRef",          CX_PROPERTY_TYPE_STRING, TRUE,    TRUE,    0,                0,                  0,       0,            1,                    0x0,         HS_STRUCT_OFFSET (syncRef)
    "Offset",           CX_PROPERTY_TYPE_DOUBLE,  TRUE,    TRUE,    0,                  PUNITS_OFFSET,              0,       0,            1,                    0x0,         HS_STRUCT_OFFSET (offset)                 
    "Marker",           CX_PROPERTY_TYPE_ENUM,    TRUE,    TRUE,    STEXT_MARKER,    0,              0,       0,            1,                    0x0,          HS_STRUCT_OFFSET (marker)
    "Status",           CX_PROPERTY_TYPE_ENUM,  FALSE,    TRUE,    STEXT_STATUS,    0,              0,       0,            1,                    0x0,          HS_STRUCT_OFFSET (running)
    ""
};

// corresponds to enum DIGHR_OPERATION, must match text in xml diagram
static CXOperationInfo operationTable [] = 
{// Name             type                        Data size
    "Init HW",       CX_OPERATION_TYPE_NULL,     0,  FALSE,   // DIGHR_OPER_INITIALIZE_HW
    "Init HW + MEM", CX_OPERATION_TYPE_NULL,     0,  FALSE,   // DIGHR_OPER_INITIALIZE_HW_MEM
    "Measure",       CX_OPERATION_TYPE_NULL,     0,  TRUE,    // DIGHR_OPER_MEASURE
    "Stop",          CX_OPERATION_TYPE_NULL,     0,  FALSE,   // DIGHR_OPER_STOP
    "Software Trigger", CX_OPERATION_TYPE_NULL,     0,  FALSE, // DIGHR_OPER_SW_TRIGGER
    ""
};

/* -------------------------------------------------------------*/

static const char* triggerStrings[] =    // corresponds to DSPHR_TRIGGERSRC
{
    "Immediate",  // DSPHR_TRIGGER_CPU
    "sync1",     // DSPHR_TRIGGER_SYNC_1
    "sync2",
    "sync3",
    "sync4",
    "sync5",
    "sync6",
    "sync7",
    "sync8",     // DSPHR_TRIGGER_SYNC_8
    "SW Trigger", // DSPHR_TRIGGER_SW
    NULL
};

int DigHrPropertySet::TriggerList (char* text) 
{
    return WholeList (text, triggerStrings);
}

/* -------------------------------------------------------------*/
static const char* rangeStrings[] =   //  corresponds to DIGHR_RANGETYPE
{
    "6 V",      // DIGHR_RANGE_6V
    "3 V",      // DIGHR_RANGE_3V
    "1.5 V",    // DIGHR_RANGE_1_5V
    "750 mV",   // DIGHR_RANGE_0_75V
    "375 mV",  // DIGHR_RANGE_0_375V
    "",         // DIGHR_RANGETYPE_MAX
    NULL
};

int DigHrPropertySet::RangeList (char* text) 
{
    return WholeList (text, rangeStrings, TRUE);
}

/* -------------------------------------------------------------*/
static const char* connectionStrings[] = // corresponds to DIGHR_CONNECTIONTYPE
{
    "DUT Single Ended +",        // DIGHR_SINGLE_ENDED_POS
    "DUT Single Ended -",        // DIGHR_SINGLE_ENDED_NEG
    "DUT Balanced",     // DIGHR_DIFFERENTIAL
    "Aux Single Ended +",        // DIGHR_AUX_SINGLE_ENDED_POS
    "Aux Single Ended -",        // DIGHR_AUX_SINGLE_ENDED_NEG
    "Aux Balanced",     // DIGHR_AUX_DIFFERENTIAL
    "Analog Single Ended +",        // DIGHR_ANA_SINGLE_ENDED_POS
    "Analog Single Ended -",        // DIGHR_ANA_SINGLE_ENDED_NEG
    "Analog Balanced",     // DIGHR_ANA_DIFFERENTIAL
    "Cal Single Ended +",        // DIGHR_CAL_SINGLE_ENDED_POS
    "Cal Single Ended -",        // DIGHR_CAL_SINGLE_ENDED_NEG
    "Cal Balanced",     // DIGHR_CAL_DIFFERENTIAL
    "Disconnected",         // DIGHR_DISCONNECTED
    NULL
};

int DigHrPropertySet::ConnectionList (char* text) 
{
    return WholeList (text, connectionStrings);
}

/* -------------------------------------------------------------*/
/*
static const char* filterStrings[] =  // corresponds to DIGHR_FILTERTYPE
{
    "None",                                     // DIGHR_FILTER_LP_BYPASS_BR_BYPASS
    "Low Pass Anti-Alias",                      // DIGHR_FILTER_LP_ANTIALIAS_BR_BYPASS
    "Low Pass Noise",                           // DIGHR_FILTER_LP_NOISE_BR_BYPASS
    "Band Reject/Notch",                        // DIGHR_FILTER_LP_BYPASS_BR_NOTCH
    "Low Pass Anti-Alias & Band Reject/Notch",  // DIGHR_FILTER_LP_ANTIALIAS_BR_NOTCH
    "Low Pass Noise & Band Reject/Notch",       // DIGHR_FILTER_LP_NOISE_BR_NOTCH
    "",                                         // DIGHR_FILTERTYPE_MAX
    NULL
};
*/

static const char* lpFilterStrings[] =  // corresponds to DIGHR_FILTERTYPE
{
    "Bypass",                                   // DIGHR_LP_FILTER_BYPASS       -> DIGHR_FILTER_LP_BYPASS_BR_BYPASS | DIGHR_FILTER_LP_BYPASS_BR_NOTCH 
    "Low Pass Anti-Alias",                      // DIGHR_LP_FILTER_ANTIALIAS    -> DIGHR_FILTER_LP_ANTIALIAS_BR_BYPASS | DIGHR_FILTER_LP_ANTIALIAS_BR_NOTCH
    "Low Pass Noise",                           // DIGHR_LP_FILTER_NOISE        -> DIGHR_FILTER_LP_NOISE_BR_BYPASS | DIGHR_FILTER_LP_NOISE_BR_NOTCH
    "",                                         // DIGHR_LP_FILTERTYPE_MAX      -> DIGHR_FILTERTYPE_MAX
    NULL
};

/* -------------------------------------------------------------*/
static const char* brFilterStrings[] =  // corresponds to DIGHR_FILTERTYPE
{   
    "Bypass",                                   // DIGHR_BR_FILTER_BYPASS   -> DIGHR_FILTER_LP_BYPASS_BR_BYPASS | DIGHR_FILTER_LP_ANTIALIAS_BR_BYPASS | DIGHR_FILTER_LP_NOISE_BR_BYPASS
    "Band Reject/Notch",                        // DIGHR_BR_FILTER_NOTCH    -> DIGHR_FILTER_LP_BYPASS_BR_NOTCH | DIGHR_FILTER_LP_ANTIALIAS_BR_NOTCH | DIGHR_FILTER_LP_NOISE_BR_NOTCH
    "",                                         // DIGHR_BR_FILTERTYPE_MAX  -> DIGHR_FILTERTYPE_MAX
    NULL
};

int DigHrPropertySet::LpFilterList (char* text) 
{
    return WholeList (text, lpFilterStrings, TRUE);
}

int DigHrPropertySet::BrFilterList (char* text) 
{
    return WholeList (text, brFilterStrings, TRUE);
}
 
/* -------------------------------------------------------------*/
static const char* clockStrings[] =   // corresponds to DSPHR_CLOCKSELECT
{
    "SCB",      // DSPHR_CLOCK_SCB =0
    "DDS A",        // DSPHR_CLOCK_A   =1 
    "DDS B",        // DSPHR_CLOCK_B   =2 
    "",                             // =3
    "",                             // =4 
    "",                             // =5 
    "",                             // =6 
    "",                             // =7 
    "sync1",   // DSPHR_CLOCK_SYNC_1 = 8   // enum skips to 8
    "sync2",
    "sync3",
    "sync4",
    "sync5",
    "sync6",
    "sync7",
    "sync8",   // DSPHR_CLOCK_SYNC_8
    NULL
};

int DigHrPropertySet::ClockList (char* text) 
{
    BOOL skipEmptyStrings;
    return WholeList (text, clockStrings, skipEmptyStrings=TRUE);
}

/* -------------------------------------------------------------*/
static const char* clockModeStrings[] =   // corresponds to DSPHR_PCLOCKMODE
{
    "Sine Wave",     // DSPHR_PCLOCK_SINE
    "Square Wave",   // DSPHR_PCLOCK_SQUARE
    "Off",      // DSPHR_PCLOCK_OFF
    NULL
};

int DigHrPropertySet::ClockModeList (char* text) 
{
    return WholeList (text, clockModeStrings);
}
        
/* -------------------------------------------------------------*/
static const char* markerStrings[] =   // corresponds to 
{
    "Both Disabled",      // DSPHR_MARKER_NONE
    "Marker 1 Enabled",          // DSPHR_MARKER_1
    "Marker 2 Enabled",          // DSPHR_MARKER_2
    "Both Enabled ",       // DSPHR_MARKER_BOTH
    NULL
};

int DigHrPropertySet::MarkerList (char* text) 
{
    return WholeList (text, markerStrings);
}
        
/* -------------------------------------------------------------*/
static const char* statusStrings[] =  
{
    "Idle",      
    "Running",          
    NULL
};

int DigHrPropertySet::StatusList (char* text) 
{
    return WholeList (text, statusStrings);
}
        
/* -------------------------------------------------------------*/
// must match DIGHR_PINS enum
/*static const char* pinStrings[] =
{
    "Chan 1",
    "Chan 2",
    "Dual Chan",
    NULL
};*/

/* -------------------------------------------------------------*/
int DigHrPropertySet::CreateSpecialText(char* text, int id)
{
    int count = -1;
    
    switch (id)
    {
    case STEXT_TRIGGER:
        count = TriggerList( text );
        break;
        
    case STEXT_RANGE:
        count = RangeList( text );
        break;
        
    case STEXT_CONNECTION:
        count = ConnectionList( text );
        break;

    case STEXT_LP_FILTER:
        count = LpFilterList( text );
        break;

    case STEXT_BR_FILTER:
        count = BrFilterList( text );
        break;
        
    case STEXT_SAMPLE_CLOCK:
        count = ClockList( text );
        break;
        
    case STEXT_CLOCKMODE:
        count = ClockModeList( text );
        break;
        
    case STEXT_MARKER:
        count = MarkerList( text );
        break;

    case STEXT_STATUS:
        count = StatusList( text );
        break;
        
    default:
        count = CXPropertySet::CreateSpecialText(text, id);
        break;
    }
    
    return count;
}

/* -------------------------------------------------------------*/
char* DigHrPropertySet::SpecialTextForValue (char* text, int id, int item)
{
    switch (id)
    {
    case STEXT_TRIGGER:
        GetSpecialText(text, triggerStrings, item);
        break;

    case STEXT_RANGE:
        GetSpecialText(text, rangeStrings, item);
        break;
        
    case STEXT_CONNECTION:
        GetSpecialText(text, connectionStrings, item);
        break;

    case STEXT_LP_FILTER:
        GetSpecialText(text, lpFilterStrings, item);
        break;

    case STEXT_BR_FILTER:
        GetSpecialText(text, brFilterStrings, item);
        break;
        
    case STEXT_SAMPLE_CLOCK:
        //if ( item <= DSPHR_CLOCK_B )
            GetSpecialText(text, clockStrings, item);
        //else 
        //    GetSpecialText(text, clockStrings, item + (DSPHR_CLOCK_SYNC_1 - DSPHR_CLOCK_B - 1) ); // enum skips from 2 to 8
        break;
        
    case STEXT_CLOCKMODE:
        GetSpecialText(text, clockModeStrings, item);
        break;

    case STEXT_MARKER:
        GetSpecialText(text, markerStrings, item);
        break;
        
    case STEXT_STATUS:
        GetSpecialText(text, statusStrings, item);
        break;

    default:
        CXPropertySet::CreateSpecialText(text, id);
        break;
    }
 
    return text;
}

/* -------------------------------------------------------------*/
int DigHrPropertySet::EvaluateSpecialText(const char* text, int id)
{
    int item = -1;
    
    switch (id)
    {
    case STEXT_TRIGGER:
        item = TranslateSpecialText(text, triggerStrings);
        break;
        
     case STEXT_RANGE:
        item = TranslateSpecialText(text, rangeStrings);
        break;
        
    case STEXT_CONNECTION:
        item = TranslateSpecialText(text, connectionStrings);
        break;

    case STEXT_LP_FILTER:
        item = TranslateSpecialText(text, lpFilterStrings);
        break;

    case STEXT_BR_FILTER:
        item = TranslateSpecialText(text, brFilterStrings);
        break;
        
    case STEXT_SAMPLE_CLOCK:
        item = TranslateSpecialText(text, clockStrings);
        break;
        
    case STEXT_CLOCKMODE:
        item = TranslateSpecialText(text, clockModeStrings);
        break;

    case STEXT_MARKER:
        item = TranslateSpecialText(text, markerStrings);
        break;

    case STEXT_STATUS:
        item = TranslateSpecialText(text, statusStrings);
        break;
    }
 
    return item;
}

/* -------------------------------------------------------------*/
STI_UNITS DigHrPropertySet::GetUnits (BOOL display, int id)
{
    STI_UNITS units = U_NULL;
    switch (id)
    {
    case PUNITS_SAMPLE_RATE:
    case PUNITS_DUT_CLK_FREQ:
        units = U_Hz;
        break;
        
    case PUNITS_OFFSET:
        units = U_V;
        break;
        
    default:
        units = CXPropertySet::GetUnits(display, id);
        break;
    }
    return units;
}

/* -------------------------------------------------------------*/
BOOL DigHrPropertySet::IsValidEditValue (int id)
{
    BOOL valid = TRUE;
    return valid;
}

/* -------------------------------------------------------------*/
double DigHrPropertySet::GetFloatRange (BOOL minimum, int id)
{
    double range = INVALID_FLOAT;
    return range;
}

/* -------------------------------------------------------------*/
BOOL DigHrPropertySet::CreateSet (UINT* slots, UINT* channels, UINT count) 
{
    BOOL success = TRUE; 
    StiDigHRBoard* board;
    ReleaseStates ();
    m_hardwareStates = new DigHRChannelState* [count];
    m_slots          = new UINT [count];
    m_channels       = new UINT [count];
    m_channelCount   = count;
    for (UINT i = 0 ; i < count ; i++)  // count is always one so loop only done once !!!!
    {
        m_hardwareStates[i] = NULL;
        m_slots[i] = 0;
        m_channels[i] = 0;
        board = DigHrBoard(slots[i]);
        if (board)
        {
            m_hardwareStates[i] = &( board->GetHs()->channelStates[ channels[i] - 1 ] );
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

/* -------------------------------------------------------------*/
BOOL DigHrPropertySet::CreateSet(PGID_HANDLE pinGroupId)
{
    return CXPropertySet::CreateSet(pinGroupId);
}

/* -------------------------------------------------------------*/
BOOL DigHrPropertySet::CreateSet(const char* pinGroupName)
{
    return CXPropertySet::CreateSet(pinGroupName);
}

/* -------------------------------------------------------------*/
char* DigHrPropertySet::GetEditPointer(int offset)
{
    char* pointer = (char*) &m_editState + offset;
    return pointer;
}

/* -------------------------------------------------------------*/
char* DigHrPropertySet::GetStoredPointer(int offset)
{
    char* pointer = (char*) &m_storedState + offset;
    return pointer;
}

/* -------------------------------------------------------------*/
char* DigHrPropertySet::GetHardwarePointer(UINT channelIndex, int offset)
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

/* -------------------------------------------------------------*/
BOOL DigHrPropertySet::IsHardwarePtrValid(UINT channelIndex)
{
    BOOL valid = FALSE;
    if (m_hardwareStates)
        if (channelIndex < m_channelCount)
            if (m_hardwareStates[channelIndex])
                valid = TRUE;
    return valid;
}

/* -------------------------------------------------------------*/
char* DigHrPropertySet::GetPhysicalName(UINT channelIndex, char* text)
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

/* -------------------------------------------------------------*/
void DigHrPropertySet::EditHardwareState()
{   // Hardware(0) goes into edit
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_editState, m_hardwareStates[0], sizeof(m_storedState));
}

/* -------------------------------------------------------------*/
void DigHrPropertySet::EditStoredState()
{   // Stored goes into edit
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_editState, &m_storedState, sizeof(m_storedState));
}

/* -------------------------------------------------------------*/
void DigHrPropertySet::StoreEditState()
{   // Edit goes into stored
    if (m_channelCount)
        if (m_hardwareStates[0])
        {
            memcpy (&m_storedState, &m_editState, sizeof(m_storedState));
            //m_storedState.SetSwitches( m_storedState.connection );
        }
}

/* -------------------------------------------------------------*/
void DigHrPropertySet::StoreHardwareState()
{   // Hardware(0) goes into stored
    if (m_channelCount)
        if (m_hardwareStates[0])
        {
            memcpy (&m_storedState, m_hardwareStates[0], sizeof(m_storedState));
            //m_storedState.SetSwitches( m_storedState.connection );
        }
}

/* -------------------------------------------------------------*/
void DigHrPropertySet::TestEditState()
{
    if (m_channelCount)
        DigHrTestAndUpdateState (m_slots[0], m_channels[0], m_editState);
}

/* -------------------------------------------------------------*/
void DigHrPropertySet::GotoEditState()
{
    for (UINT i = 0 ; i < m_channelCount ; i++)
        DigHrGotoStoredState( m_slots[i], m_channels[i], m_editState ); // , m_hardwareStates[i] ); 

}

/* -------------------------------------------------------------*/
void DigHrPropertySet::GotoStoredState()
{
    for (UINT i = 0 ; i < m_channelCount ; i++)
        DigHrGotoStoredState( m_slots[i], m_channels[i], m_storedState); //, m_hardwareStates[i] );
}

/* -------------------------------------------------------------*/
CXPropertyInfo* DigHrPropertySet::LookupInfo (const char* propertyName)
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

/* -------------------------------------------------------------*/
CXProperty DigHrPropertySet::GetProperty(UINT index)
{
    CXPropertyInfo* info = NULL;
    if (index < m_numberOfProperties)
        info = &propertyTable[index];
    CXProperty prop (*this, *info, 0);
    return prop;
}

/* -------------------------------------------------------------*/
CXProperty DigHrPropertySet::GetProperty(const char* property)
{
    UINT index = GetPropertyIndex (property);
    CXPropertyInfo* info = NULL;
    if (index < m_numberOfProperties)
        info = &propertyTable[index];
    CXProperty prop (*this, *info, 0);
    return prop;
}

/* -------------------------------------------------------------*/
BOOL DigHrPropertySet::IsProperty(const char* property)
{
    return GetPropertyIndex(property) < m_numberOfProperties;
}

/* -------------------------------------------------------------*/
BOOL DigHrPropertySet::IsOperation(const char* operation)
{
    return GetOperationIndex(operation) < m_numberOfOperations;
}

/* -------------------------------------------------------------*/
UINT DigHrPropertySet::GetPropertyIndex(const char* propertyName)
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

/* -------------------------------------------------------------*/
void DigHrPropertySet::DoOperation(UINT operationIndex, void* data, int countPerChannel) 
{
    DigHR* dighr = (DigHR*) GetIDriverPointer(TH_SLOT_DIGHR);

    for (UINT i = 0 ; i < m_channelCount ; i++)
    {
        switch (operationIndex)
        {
        
        case DIGHR_OPER_INITIALIZE_HW:
            dighr->BoardInit( m_slots[i], FALSE );
            break;

        case DIGHR_OPER_INITIALIZE_HW_MEM:
            dighr->BoardInit( m_slots[i], TRUE );
            break;
       
        case DIGHR_OPER_MEASURE:
            dighr->Start( m_slots[i], m_channels[i], m_editState.points, m_editState.trigger );
            break;

        case DIGHR_OPER_STOP:
            dighr->Stop( m_slots[i], m_channels[i] );
            break;

        case DIGHR_OPER_SW_TRIGGER:
            dighr->Trigger( m_slots[i], m_channels[i] );
            break;
            
        case DIGHR_OPER_ALARMS:
            //DigHrSyncShadow(m_slots[i]);
            break;

        }
    }
}

/* -------------------------------------------------------------*/
void DigHrPropertySet::DoOperation(const char* operation, void* data, int countPerChannel) 
{
    DoOperation (GetOperationIndex(operation), data, countPerChannel);
}

/* -------------------------------------------------------------*/
char* DigHrPropertySet::MakeResultString(UINT channelIndex, char* text, double value, BOOL display, BOOL unitDisplay)
{
    STI_UNITS units = GetUnits(display, U_NULL);
    return CXProperty::MakeFloatString(text, value, units, display, unitDisplay);
}

/* -------------------------------------------------------------*/
UINT DigHrPropertySet::GetOperationIndex(const char* operationName)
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

/* -------------------------------------------------------------*/
const char* DigHrPropertySet::GetPropertyName(UINT index)
{
    const char* name = NULL;
    if (index < m_numberOfProperties && index >= 0)
        name = propertyTable[index].propertyName;
    return name;
}

/* -------------------------------------------------------------*/
const char* DigHrPropertySet::GetOperationName(UINT index)
{
    const char* name = NULL;
    if (index < m_numberOfOperations && index >= 0)
        name = operationTable[index].operationName;
    return name;
}

/* -------------------------------------------------------------*/
UINT DigHrPropertySet::GetOperationDataSize(UINT index)
{
    UINT dataSize = 0;
    if (index < m_numberOfOperations && index >= 0)
        dataSize = operationTable[index].dataSize;
    return dataSize;
}

/* -------------------------------------------------------------*/
int DigHrPropertySet::GetOperationSampleCount(UINT index)
{
    int sampleCount = 0;
    if (operationTable[index].type != CX_OPERATION_TYPE_NULL)
        sampleCount = 1;
    if (operationTable[index].arrayData)
        sampleCount = GetProperty("Samples").GetIntValue();
    return sampleCount;
}

/* -------------------------------------------------------------*/
double DigHrPropertySet::GetOperationSampleRate(UINT index)
{
    double sampleRate = 1.0;
    if (operationTable[index].type != CX_OPERATION_TYPE_NULL)
        sampleRate = 1.0;
    if (operationTable[index].arrayData)
        sampleRate = GetProperty("Sample Rate").GetDoubleValue();
    return sampleRate;
}

/* -------------------------------------------------------------*/
CX_OPERATION_TYPE DigHrPropertySet::GetOperationType(UINT index)
{
    CX_OPERATION_TYPE type = CX_OPERATION_TYPE_NULL;
    if (index < m_numberOfOperations && index >= 0)
        type = operationTable[index].type;
    return type;
}

/* -------------------------------------------------------------*/
BOOL DigHrPropertySet::IsOperationArrayData(UINT index)
{
    BOOL arrayData = FALSE;
    if (index < m_numberOfOperations && index >= 0)
        arrayData = operationTable[index].arrayData;
    return arrayData;
}

/* -------------------------------------------------------------*/
DigHrPropertySet::DigHrPropertySet ()
{
    m_hardwareStates = NULL;
    m_slots = NULL;
    m_channels = NULL;
    m_numberOfProperties = sizeof (propertyTable ) / sizeof (CXPropertyInfo) - 1;
    m_numberOfOperations = sizeof (operationTable) / sizeof (CXOperationInfo) - 1;
}

/* -------------------------------------------------------------*/
void DigHrPropertySet::ReleaseStates ()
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

/* -------------------------------------------------------------*/
DigHrPropertySet::~DigHrPropertySet ()
{
    ReleaseStates ();
}
