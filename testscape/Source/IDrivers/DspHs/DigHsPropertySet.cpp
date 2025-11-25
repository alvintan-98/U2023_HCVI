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
#include "DigHsPropertySet.h"
#include "DspHsBoard.h"
#include "DigHsIDriver.h"
#include "../StepBusIo.h"
//#include "StringTranslate.h"
#include "DigHs.h"
#include "../InitTester.h"


enum punits { 
   PUNITS_SAMPLE_RATE =1,
//    PUNITS_DUT_CLK_FREQ,
//   PUNITS_OFFSET,
   PUNITS_TIMEOUT
};

enum pvalid {
//    PVALID_SAMPLE_RATE =1,
//    PVALID_TIMEOUT,
};

enum stext {
    STEXT_RANGE=1,
    STEXT_FILTER,
    STEXT_TRIGGER,
    STEXT_CONNECTION,
    STEXT_COMMON_REFERENCE,
    STEXT_REFERENCE_SELECT,
    STEXT_CLOCK_SELECT,
    STEXT_MARKER,
    STEXT_STATUS,
};


//static DspHsChannelState* stateProto = NULL;  // Only used for compiler prototype.

static CXPropertyInfo propertyTable [] =  {
// "name" & "type" must match element in gdt xml page design file
// each "offset" corresponds to an element in DigHSChannelStateConnect
// Name                type                     editable setable  text                units           valid    range         classification   sharedResource    offset 
    "Range",            CX_PROPERTY_TYPE_ENUM,   TRUE,    TRUE,    STEXT_RANGE,        0,              0,       0,            1,                  0x0,       HS_STRUCT_OFFSET2 (DspHsChannelState, range)
    "LpFilter",         CX_PROPERTY_TYPE_ENUM,   TRUE,    TRUE,    STEXT_FILTER,       0,              0,       0,            1,                  0x0,       HS_STRUCT_OFFSET2 (DspHsChannelState, filter) 
    "Trigger",          CX_PROPERTY_TYPE_ENUM,   TRUE,    TRUE,    STEXT_TRIGGER,      0,              0,       0,            1,                  0x0,       HS_STRUCT_OFFSET2 (DspHsChannelState, trigger) 
    "Connection",       CX_PROPERTY_TYPE_ENUM,   TRUE,    TRUE,    STEXT_CONNECTION,   0,              0,       0,            1,                  0x0,       HS_STRUCT_OFFSET2 (DspHsChannelState, connection) 
    // these display-only switches to be kept in sync with Connection
    "Ana1Switch",       CX_PROPERTY_TYPE_RELAY_OC,   FALSE,   TRUE,    0,                  0,              0,       0,            1,                  0x0,       HS_STRUCT_OFFSET2 (DspHsChannelState, Ana1Switch) 
    "DutAPosSwitch",     CX_PROPERTY_TYPE_RELAY_OC,   FALSE,   TRUE,    0,                  0,              0,       0,            1,                 0x0,        HS_STRUCT_OFFSET2 (DspHsChannelState, DutAPosSwitch)
    "DutBPosSwitch",     CX_PROPERTY_TYPE_RELAY_OC,   FALSE,   TRUE,    0,                  0,              0,       0,            1,                 0x0,        HS_STRUCT_OFFSET2 (DspHsChannelState, DutBPosSwitch) 
    "DutBNegSwitch",     CX_PROPERTY_TYPE_RELAY_OC,   FALSE,   TRUE,    0,                  0,              0,       0,            1,                 0x0,        HS_STRUCT_OFFSET2 (DspHsChannelState, DutBNegSwitch) 
    "DutANegSwitch",     CX_PROPERTY_TYPE_RELAY_OC,   FALSE,   TRUE,    0,                  0,              0,       0,            1,                  0x0,       HS_STRUCT_OFFSET2 (DspHsChannelState, DutANegSwitch) 
    "Ana3Switch",       CX_PROPERTY_TYPE_RELAY_OC,   FALSE,   TRUE,    0,                  0,              0,       0,            1,                 0x0,        HS_STRUCT_OFFSET2 (DspHsChannelState, Ana3Switch) 
    "AdcSwitchPos",       CX_PROPERTY_TYPE_RELAY_OC,   FALSE,   TRUE,    0,                  0,              0,       0,            1,                 0x0,        HS_STRUCT_OFFSET2 (DspHsChannelState, AdcSwitchPos) 
    "AdcSwitchNeg",       CX_PROPERTY_TYPE_RELAY_OC,   FALSE,   TRUE,    0,                  0,              0,       0,            1,                 0x0,        HS_STRUCT_OFFSET2 (DspHsChannelState, AdcSwitchNeg) 
    "CoaxSwitch",       CX_PROPERTY_TYPE_RELAY_OC,   FALSE,   TRUE,    0,                  0,              0,       0,            1,                  0x0,       HS_STRUCT_OFFSET2 (DspHsChannelState, CoaxSwitch) 
    "CoaxSwitch2",       CX_PROPERTY_TYPE_RELAY_OC,   FALSE,   TRUE,    0,                  0,              0,       0,            1,                 0x0,        HS_STRUCT_OFFSET2 (DspHsChannelState, CoaxSwitch) 
    //
    
    
    // these are associated
    "CommonReference",        CX_PROPERTY_TYPE_ENUM,   TRUE,    TRUE,    STEXT_COMMON_REFERENCE,   0,              0,       0,            1,                 0x0,        HS_STRUCT_OFFSET2 (DspHsChannelState, reference)
    "DutARefSwitch",       CX_PROPERTY_TYPE_RELAY_OC,   FALSE,   TRUE,    0,                  0,              0,       0,            1,                  0x0,       HS_STRUCT_OFFSET2 (DspHsChannelState, dutARefSwitch) 
    "DutBRefSwitch",       CX_PROPERTY_TYPE_RELAY_OC,   FALSE,   TRUE,    0,                  0,              0,       0,            1,                 0x0,        HS_STRUCT_OFFSET2 (DspHsChannelState, dutBRefSwitch) 
    "GndRefSwitch",       CX_PROPERTY_TYPE_RELAY_OC,   FALSE,   TRUE,    0,                  0,              0,       0,            1,                  0x0,       HS_STRUCT_OFFSET2 (DspHsChannelState, gndRefSwitch) 
    //
    
    "ClockSelect",        CX_PROPERTY_TYPE_ENUM,   TRUE,    TRUE,    STEXT_CLOCK_SELECT,   0,              0,       0,            1,                  0x3,       HS_STRUCT_OFFSET2 (DspHsChannelState, directMux) 
    "ReferenceSelect",     CX_PROPERTY_TYPE_ENUM,   TRUE,    TRUE,    STEXT_REFERENCE_SELECT,   0,              0,       0,            1,                  0x3,       HS_STRUCT_OFFSET2 (DspHsChannelState, referenceMux) 
    "SampleRate",       CX_PROPERTY_TYPE_DOUBLE,  TRUE,    TRUE,    0,                  PUNITS_SAMPLE_RATE,              0,       0,            1,                  0x3,       HS_STRUCT_OFFSET2 (DspHsChannelState, clockFreq) 

    "Marker",           CX_PROPERTY_TYPE_ENUM,   TRUE,    TRUE,    STEXT_MARKER,    0,              0,       0,            1,                  0x0,       HS_STRUCT_OFFSET2 (DspHsChannelState, markerEnabled) 
    //"TMU Connected",    CX_PROPERTY_TYPE_BOOL,   TRUE,    TRUE,    0,    0,              0,       0,            1,                 0x0,           0x0,        HS_STRUCT_OFFSET2 (DspHsChannelState, tmuConnected) 
    "Address",          CX_PROPERTY_TYPE_INT32,  TRUE,    TRUE,    0,                  0,              0,       0,            1,                 0x0,        HS_STRUCT_OFFSET2 (DspHsChannelState, startAddress) 
    "Samples",          CX_PROPERTY_TYPE_INT32,  TRUE,    TRUE,    0,                  0,              0,       0,            1,                 0x0,        HS_STRUCT_OFFSET2 (DspHsChannelState, numPoints)          
    // not used -- "Offset",           CX_PROPERTY_TYPE_FLOAT,  FALSE,    TRUE,    0,                  PUNITS_OFFSET,              0,       0,            1,         0x0,                HS_STRUCT_OFFSET2 (DspHsChannelState, offset) 
    //"Fullscale",        CX_PROPERTY_TYPE_DOUBLE,  TRUE,    TRUE,    0,                  0,              0,       0,            1,                0x0,         HS_STRUCT_OFFSET2 (DspHsChannelState, fullScale)
    //"Pin Number",       CX_PROPERTY_TYPE_INT32,  TRUE,    TRUE,    0,                  0,              0,       0,            1,            0x0,             HS_STRUCT_OFFSET2 (DspHsChannelState, pinNumber)

    "TimeOut",           CX_PROPERTY_TYPE_DOUBLE,  FALSE,    TRUE,    0,                  PUNITS_TIMEOUT,              0,       0,            1,          0x0,               HS_STRUCT_OFFSET2 (DspHsChannelState, timeOut) 

    "Status",           CX_PROPERTY_TYPE_ENUM,   FALSE,    TRUE,    STEXT_STATUS,   0,              0,       0,            1,                0x0,         HS_STRUCT_OFFSET2 (DspHsChannelState, running) 
    ""
};

// corresponds to enum DIGHS_OPERATION, must match text in xml diagram
static CXOperationInfo operationTable [] = 
{// Name             type                        Data size
    "Init HW",       CX_OPERATION_TYPE_NULL,     0,  FALSE,   // DIGHS_OPER_INITIALIZE_HW
    "Init HW + MEM", CX_OPERATION_TYPE_NULL,     0,  FALSE,   // DIGHS_OPER_INITIALIZE_HW_MEM
    "Measure",       CX_OPERATION_TYPE_NULL,     0,  TRUE,    // DIGHS_OPER_MEASURE
    "Stop",          CX_OPERATION_TYPE_NULL,     0,  FALSE,   // DIGHS_OPER_STOP
    "Software Trigger", CX_OPERATION_TYPE_NULL,     0,  FALSE, // DIGHS_OPER_SW_TRIGGER
    ""
};

/* -------------------------------------------------------------*/

static const char* rangeStrings[] =    // corresponds to DSPHS_RANGE enum 
{
    "1 V",      // DSPHS_RANGE_1 or DIGHS_RANGE_MAX_V
    "250 mV",   // DSPHS_RANGE_2 or DIGHS_RANGE_MID_V
    "62.5 mV",  // DSPHS_RANGE_3 or DIGHS_RANGE_MIN_V
    "",         // DSPHS_RANGE_4 or DIGHS_RANGE_NO_CHANGE
    NULL
};

int DigHsPropertySet::RangeList (char* text) 
{
    return WholeList (text, rangeStrings, TRUE);
}

/* -------------------------------------------------------------*/
static const char* filterStrings[] =   //  corresponds to DSPHS_FILTER enum
{
 
    "65 Mhz",   // DSPHS_FILTER_1 or DIGHS_FILTER_65MHZ
    "32 Mhz",   // DSPHS_FILTER_2 or DIGHS_FILTER_32MHZ
    "Bypass",   // DSPHS_FILTER_3 or DIGHS_FILTER_NONE
    "",         // DSPHS_FILTER_4 or DIGHS_FILTER_NO_CHANGE
    NULL
};

int DigHsPropertySet::FilterList (char* text) 
{
    return WholeList (text, filterStrings, TRUE);
}

/* -------------------------------------------------------------*/
static const char* triggerStrings[] =   //  corresponds to DSPHS_TRIGGER enum
{
    "Immediate",   // DSPHS_TRIGGER_1 or DIGHS_TRIGGER_CPU
    "sync1",   // DSPHS_TRIGGER_2 or DIGHS_TRIGGER_SYNC_1
    "sync2",  
    "sync3",   
    "sync4",   
    "sync5",   
    "sync6",  
    "sync7",   
    "sync8",   // DSPHS_TRIGGER_9 or DIGHS_TRIGGER_SYNC_8
    "Software",   // DSPHS_TRIGGER_10 or DIGHS_TRIGGER_SW
    NULL
};

int DigHsPropertySet::TriggerList (char* text) 
{
    return WholeList (text, triggerStrings, TRUE);
}


/* -------------------------------------------------------------*/
static const char* connectionStrings[] =  // corresponds to DSPHS_CONN_TYPE
{
    "DUT A Single Ended +",  // DSPHS_CONN_DUT_SE_P_A
	"DUT A Single Ended -",  // DSPHS_CONN_DUT_SE_N_A,
	"DUT A Balanced",          // DSPHS_CONN_DUT_DIFF_A,
	"DUT B Single Ended +",  // DSPHS_CONN_DUT_SE_P_B,
	"DUT B Single Ended -",  // DSPHS_CONN_DUT_SE_N_B,
	"DUT B Balanced",          // DSPHS_CONN_DUT_DIFF_B,
	"Analog Single Ended +", // DSPHS_CONN_ABUS_SE_P,
	"Analog Single Ended -", // DSPHS_CONN_ABUS_SE_N,
	"Analog Balanced",         // DSPHS_CONN_ABUS_DIFF,
	"Cal Single Ended +",    // DSPHS_CONN_CF_SE_P,
	"Cal Single Ended -",    // DSPHS_CONN_CF_SE_N,
	"Cal Balanced",            // DSPHS_CONN_CF_DIFF,
	"Coax",                    // DSPHS_CONN_COAX,
	"DUT A Single Ended + Analog +", // DSPHS_CONN_DUT_SE_P_A_ABUS_1,     // loop-thru, no connect to ADC 
	"DUT A Single Ended - Analog -", // DSPHS_CONN_DUT_SE_N_A_ABUS_3,
	"DUT A Balanced Analog Balanced",    // DSPHS_CONN_DUT_DIFF_A_ABUS_1_3,
	"DUT B Single Ended + Analog +", // DSPHS_CONN_DUT_SE_P_B_ABUS_1,
	"DUT B Single Ended + Analog -", // DSPHS_CONN_DUT_SE_N_B_ABUS_3,
	"DUT B Balanced Analog Balanced",    // DSPHS_CONN_DUT_DIFF_B_ABUS_1_3,
	"Disconnected",                      // DSPHS_CONN_NONE,
    "",                                  // DSPHS_CONN_MAX
    NULL
};

 
int DigHsPropertySet::ConnectionList (char* text) 
{
    return WholeList (text, connectionStrings, TRUE);
}

/* -------------------------------------------------------------*/
static const char* commonReferenceStringsSelection[] =  // dropdown list selection choices
{
    "DUT", //"DUT A",   // DSPHS_OFFSET_REF_DUT_A 
    "GND",   // DSPHS_OFFSET_REF_GND 
    "None",  // DSPHS_OFFSET_REF_NONE
    "",      // DSPHS_OFFSET_REF_MAX
    NULL
};

static const char* commonReferenceStringsActual[] =  // dropdown list selected result, corresponds to DSPHS_OFFSET_REF to driver
{
    "DUT A",   // DSPHS_OFFSET_REF_DUT_A 
    "DUT B",   // DSPHS_OFFSET_REF_DUT_B  
    "GND",   // DSPHS_OFFSET_REF_GND 
    "None",  // DSPHS_OFFSET_REF_NONE
    "",      // DSPHS_OFFSET_REF_MAX
    NULL
};
 
int DigHsPropertySet::CommonReferenceList (char* text) 
{
    return WholeList (text, commonReferenceStringsSelection, TRUE);
}

/* -------------------------------------------------------------*/
static const char* referenceSelectStringsSelection[] =  // dropdown list selection choices, corresponds to DSPHS_REF_MUX
{
    "DUT",  // DIGHS_REF_MUX_REF_DUT
    "Internal",  // DIGHS_REF_MUX_REF_DDS
    "sync1",  // DIGHS_REF_MUX_REF_SYNC_1
    "sync2",  
    "sync3", 
    "sync4",  
    "sync5",  
    "sync6",  
    "sync7",  
    "sync8",  // DIGHS_REF_MUX_REF_SYNC_8
    "", // DSPHS_OFFSET_REF_NONE -- not selectable
    "",     // DSPHS_OFFSET_REF_MAX
    NULL
};

static const char* referenceSelectStringsActual[] =  // dropdown list selected result, corresponds to DSPHS_REF_MUX
{
    "DUT",  // DIGHS_REF_MUX_REF_DUT
    "Internal",  // DIGHS_REF_MUX_REF_DDS
    "sync1",  // DIGHS_REF_MUX_REF_SYNC_1
    "sync2",  
    "sync3", 
    "sync4",  
    "sync5",  
    "sync6",  
    "sync7",  
    "sync8",  // DIGHS_REF_MUX_REF_SYNC_8
    "None", // DSPHS_OFFSET_REF_NONE
    "",     // DSPHS_OFFSET_REF_MAX
    NULL
};

 
int DigHsPropertySet::ReferenceSelectList (char* text) 
{
    return WholeList (text, referenceSelectStringsSelection, TRUE);
}

/* -------------------------------------------------------------*/
static const char* clockSelectStringsSelection[] =  // dropdown list selection choices
{
    "Coax",  // DIGHS_DIRECT_MUX_EXT_COAX
    "DUT",  // DIGHS_DIRECT_MUX_EXT_DUT
    "100 MHz",  // DIGHS_DIRECT_MUX_FIXED_100M
    "80 MHz",  // DIGHS_DIRECT_MUX_FIXED_80M
    "66 MHz",  // DIGHS_DIRECT_MUX_FIXED_66M
    "",   //DIGHS_DIRECT_MUX_REF -- not selectable
    "", // DSPHS_OFFSET_REF_NONE -- not selectable
    "",     // DSPHS_OFFSET_REF_MAX
    NULL
};

static const char* clockSelectStringsActual[] =  // dropdown list selected result, corresponds to DSPHS_DIRECT_MUX
{
    "Coax",  // DIGHS_DIRECT_MUX_EXT_COAX
    "DUT",  // DIGHS_DIRECT_MUX_EXT_DUT
    "100 MHz",  // DIGHS_DIRECT_MUX_FIXED_100M
    "80 MHz",  // DIGHS_DIRECT_MUX_FIXED_80M
    "66 MHz",  // DIGHS_DIRECT_MUX_FIXED_66M
    "Internal",   //DIGHS_DIRECT_MUX_REF
    "None", // DSPHS_OFFSET_REF_NONE
    "",     // DSPHS_OFFSET_REF_MAX
    NULL
};

int DigHsPropertySet::ClockSelectList (char* text)  
{
    return WholeList (text, clockSelectStringsSelection, TRUE);
}

/* -------------------------------------------------------------*/
static const char* markerStrings[] = // corresponds to DspHsChannelState->markerEnabled
{
    "Disabled",
    "Enabled",
    NULL
};

int DigHsPropertySet::MarkerList (char* text) 
{
    return WholeList (text, markerStrings);
}

/* -------------------------------------------------------------*/
static const char* statusStrings[] = // corresponds to DspHsChannelState->markerEnabled
{
    "Idle",
    "Running",
    NULL
};

int DigHsPropertySet::StatusList (char* text) 
{
    return WholeList (text, statusStrings);
}

/* -------------------------------------------------------------*/
int DigHsPropertySet::CreateSpecialText(char* text, int id)
{
    int count = -1;
    
    switch (id)
    {
    case STEXT_RANGE:
        count = RangeList( text );
        break;
        
    case STEXT_FILTER:
        count = FilterList( text );
        break;
        
    case STEXT_TRIGGER:
        count = TriggerList( text );
        break;
        
    case STEXT_CONNECTION:
        count = ConnectionList( text );
        break;

    case STEXT_COMMON_REFERENCE:
        count = CommonReferenceList( text );
        break;

    case STEXT_REFERENCE_SELECT:
        count = ReferenceSelectList( text );
        break;

    case STEXT_CLOCK_SELECT:
        count = ClockSelectList( text );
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
char* DigHsPropertySet::SpecialTextForValue (char* text, int id, int item)
{
    switch (id)
    {
    case STEXT_RANGE:
        GetSpecialText(text, rangeStrings, item);
        break;
        
    case STEXT_FILTER:
        GetSpecialText(text, filterStrings, item);
        break;

    case STEXT_TRIGGER:
        GetSpecialText(text, triggerStrings, item);
        break;
        
    case STEXT_CONNECTION:
        GetSpecialText(text, connectionStrings, item);
        break;

    case STEXT_COMMON_REFERENCE:
        GetSpecialText(text, commonReferenceStringsActual, item);
        break;

    case STEXT_REFERENCE_SELECT:
        GetSpecialText(text, referenceSelectStringsActual, item );
        break;

    case STEXT_CLOCK_SELECT:
        GetSpecialText(text, clockSelectStringsActual, item);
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
// called for index of text for display of selected value
int DigHsPropertySet::EvaluateSpecialText(const char* text /* picked from list */ , int id)  
{
    int item = -1;
    StiDspHsBoard* pDspHsBoard=0;
    DspHsHardwareStatus* pDspHsHardwareStatus=0;
    
    switch (id)
    {
    case STEXT_RANGE:
        item = TranslateSpecialText(text, rangeStrings);
        break;
        
     case STEXT_FILTER:
        item = TranslateSpecialText(text, filterStrings);
        break;
        
    case STEXT_TRIGGER:
        item = TranslateSpecialText(text, triggerStrings);
        break;
        
    case STEXT_CONNECTION:
        item = TranslateSpecialText(text, connectionStrings);
        break;

    case STEXT_COMMON_REFERENCE:
    
        if ( strcmp( text, commonReferenceStringsSelection[0] ) ==0 ) // translate a "DUT" selection to appropriate driver call
        { 
            for (UINT i = 0 ; i < m_channelCount ; i++)
            {
                if ( ValidDigHsSlot( m_slots[i] ) && ValidDigHsPin( m_channels[i] ) )
                {
                    pDspHsBoard = (StiDspHsBoard*)GetTestHeadBoard( m_slots[i], TH_SLOT_DIGHS ); 
                    pDspHsHardwareStatus = pDspHsBoard->GetHs();
                    DspHsChannelState& hardwareState = pDspHsHardwareStatus -> channelStatus[ m_channels[i] - 1 ];
                    item = SelectOffsetReference( hardwareState.connection );
                }
            }
        }
        else
        {
            item = TranslateSpecialText(text, commonReferenceStringsActual);
        }
        
        break;

    case STEXT_REFERENCE_SELECT:
        item = TranslateSpecialText(text, referenceSelectStringsActual);
        break;

    case STEXT_CLOCK_SELECT:
        item = TranslateSpecialText(text, clockSelectStringsActual);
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
STI_UNITS DigHsPropertySet::GetUnits (BOOL display, int id)
{
    STI_UNITS units = U_NULL;
    switch (id)
    {
    case PUNITS_SAMPLE_RATE:
    //case PUNITS_DUT_CLK_FREQ:
        units = U_Hz;
        break;
        
/*    case PUNITS_OFFSET:
        units = U_V;
        break;
*/

    case PUNITS_TIMEOUT:
        units = U_s;
        break;
        
    default:
        units = CXPropertySet::GetUnits(display, id);
        break;
    }
    return units;
}

/*
BOOL DigHsPropertySet::ForceValue ()
{
    StiMessageList* messageList = GetMessageList();
    SetMessageList (NULL);
    double range = DigHsGetRangeValue(m_editState.range);
    BOOL valid = DigHsCheckMagnitude(m_editState.forceDac, range);
    SetMessageList (messageList);
    return valid;
}
*/

/*
BOOL DigHsPropertySet::ClampValue ()
{
    StiMessageList* messageList = GetMessageList();
    SetMessageList (NULL);
    double range = DigHsGetRangeValue(m_editState.clampRange);
    BOOL valid = DigHsCheckClamps(m_editState.clampHiDac, m_editState.clampLoDac, range);
    SetMessageList (messageList);
    return valid;
}
*/

/* -------------------------------------------------------------*/
BOOL DigHsPropertySet::IsValidEditValue (int id)
{
    BOOL valid = TRUE;
    switch (id)
    {
/*
    case PVALID_FORCE:
        valid = ForceValue();
        break;
    case PVALID_CLAMP:
        valid = ClampValue();
        break;
*/
    }
    return valid;
}

/* -------------------------------------------------------------*/
double DigHsPropertySet::GetFloatRange (BOOL minimum, int id)
{
    double range = INVALID_FLOAT;
    switch (id)
    {
/*
    case PRANGE_FORCE:
        range = DigHsGetRangeValue(m_editState.range);
        if (minimum)
            range = - range;
        break;
    case PRANGE_CLAMP:
        range = DigHsGetRangeValue(m_editState.clampRange);
        if (minimum)
            range = - range;
        break;
*/
    }
    return range;
}

/* -------------------------------------------------------------*/
BOOL DigHsPropertySet::CreateSet (UINT* slots, UINT* channels, UINT count) 
{
    BOOL success = TRUE; 
    StiDspHsBoard* board;
    ReleaseStates ();
    m_hardwareStates = new DspHsChannelState* [count];
    m_slots          = new UINT [count];
    m_channels       = new UINT [count];
    m_channelCount   = count;
    for (UINT i = 0 ; i < count ; i++)  // count is always one so loop only done once !!!!
    {
        m_hardwareStates[i] = NULL;
        m_slots[i] = 0;
        m_channels[i] = 0;
        board = DspHsGetTestHeadBoard(slots[i]);
        if (board)
        {
            m_hardwareStates[i] = &( board->GetHs()->channelStatus[ channels[i] - 1 ] );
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
BOOL DigHsPropertySet::CreateSet(PGID_HANDLE pinGroupId)
{
    return CXPropertySet::CreateSet(pinGroupId);
}

/* -------------------------------------------------------------*/
BOOL DigHsPropertySet::CreateSet(const char* pinGroupName)
{
    return CXPropertySet::CreateSet(pinGroupName);
}

/* -------------------------------------------------------------*/
char* DigHsPropertySet::GetEditPointer(int offset)
{
    char* pointer = (char*) &m_editState + offset;
    return pointer;
}

/* -------------------------------------------------------------*/
char* DigHsPropertySet::GetStoredPointer(int offset)
{
    char* pointer = (char*) &m_storedState + offset;
    return pointer;
}

/* -------------------------------------------------------------*/
char* DigHsPropertySet::GetHardwarePointer(UINT channelIndex, int offset)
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
BOOL DigHsPropertySet::IsHardwarePtrValid(UINT channelIndex)
{
    BOOL valid = FALSE;
    if (m_hardwareStates)
        if (channelIndex < m_channelCount)
            if (m_hardwareStates[channelIndex])
                valid = TRUE;
    return valid;
}

/* -------------------------------------------------------------*/
char* DigHsPropertySet::GetPhysicalName(UINT channelIndex, char* text)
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
void DigHsPropertySet::EditHardwareState()
{   // Hardware(0) goes into edit
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_editState, m_hardwareStates[0], sizeof(m_storedState));
}

/* -------------------------------------------------------------*/
void DigHsPropertySet::EditStoredState()
{   // Stored goes into edit
    if (m_channelCount)
        if (m_hardwareStates[0])
            memcpy (&m_editState, &m_storedState, sizeof(m_storedState));
}

/* -------------------------------------------------------------*/
void DigHsPropertySet::StoreEditState()
{   // Edit goes into stored
    if (m_channelCount)
        if (m_hardwareStates[0])
        {
            memcpy (&m_storedState, &m_editState, sizeof(m_storedState));
            //m_storedState.SetSwitches( m_storedState.connection );
        }
}

/* -------------------------------------------------------------*/
void DigHsPropertySet::StoreHardwareState()
{   // Hardware(0) goes into stored
    if (m_channelCount)
        if (m_hardwareStates[0])
        {
            memcpy (&m_storedState, m_hardwareStates[0], sizeof(m_storedState));
            //m_storedState.SetSwitches( m_storedState.connection );
        }
}

/* -------------------------------------------------------------*/
void DigHsPropertySet::TestEditState()
{
    if (m_channelCount)
        DigHsTestAndUpdateState (m_slots[0], m_channels[0], m_editState);
}

/* -------------------------------------------------------------*/
void DigHsPropertySet::GotoEditState()
{
    for (UINT i = 0 ; i < m_channelCount ; i++)
        DigHsGotoStoredState( m_slots[i], m_channels[i], m_editState ); // , m_hardwareStates[i] ); 

}

/* -------------------------------------------------------------*/
void DigHsPropertySet::GotoStoredState()
{
    for (UINT i = 0 ; i < m_channelCount ; i++)
        DigHsGotoStoredState( m_slots[i], m_channels[i], m_storedState); //, m_hardwareStates[i] );
}

/* -------------------------------------------------------------*/
CXPropertyInfo* DigHsPropertySet::LookupInfo (const char* propertyName)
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
CXProperty DigHsPropertySet::GetProperty(UINT index)
{
    CXPropertyInfo* info = NULL;
    if (index < m_numberOfProperties)
        info = &propertyTable[index];
    CXProperty prop (*this, *info, 0);
    return prop;
}

/* -------------------------------------------------------------*/
CXProperty DigHsPropertySet::GetProperty(const char* property)
{
    UINT index = GetPropertyIndex (property);
    CXPropertyInfo* info = NULL;
    if (index < m_numberOfProperties)
        info = &propertyTable[index];
    CXProperty prop (*this, *info, 0);
    return prop;
}

/* -------------------------------------------------------------*/
BOOL DigHsPropertySet::IsProperty(const char* property)
{
    return GetPropertyIndex(property) < m_numberOfProperties;
}

/* -------------------------------------------------------------*/
BOOL DigHsPropertySet::IsOperation(const char* operation)
{
    return GetOperationIndex(operation) < m_numberOfOperations;
}

/* -------------------------------------------------------------*/
UINT DigHsPropertySet::GetPropertyIndex(const char* propertyName)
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
void DigHsPropertySet::DoOperation(UINT operationIndex, void* data, int countPerChannel) 
{
    StiDigHS* dighs = (StiDigHS*) GetIDriverPointer(TH_SLOT_DIGHS);

    for (UINT i = 0 ; i < m_channelCount ; i++)
    {
        switch (operationIndex)
        {
        

        case DIGHS_OPER_INITIALIZE_HW:
            dighs->BoardInit( m_slots[i], FALSE );
            break;

        case DIGHS_OPER_INITIALIZE_HW_MEM:
            dighs->BoardInit( m_slots[i], TRUE );
            break;
       

        case DIGHS_OPER_MEASURE:
            dighs->Start( m_slots[i], m_channels[i], m_editState.startAddress, m_editState.numPoints, m_editState.trigger, false );
            break;

        case DIGHS_OPER_STOP:
            dighs->Stop( m_slots[i], m_channels[i] );
            break;

        case DIGHS_OPER_SW_TRIGGER:
            dighs->Trigger( m_slots[i], m_channels[i] );
            break;
            
        case DIGHS_OPER_ALARMS:
            //DigHsSyncShadow(m_slots[i]);
            break;


        }
    }
}

/* -------------------------------------------------------------*/
void DigHsPropertySet::DoOperation(const char* operation, void* data, int countPerChannel) 
{
    DoOperation (GetOperationIndex(operation), data, countPerChannel);
}

/* -------------------------------------------------------------*/
char* DigHsPropertySet::MakeResultString(UINT channelIndex, char* text, double value, BOOL display, BOOL unitDisplay)
{
    STI_UNITS units = GetUnits(display, U_NULL);
    return CXProperty::MakeFloatString(text, value, units, display, unitDisplay);
}

/* -------------------------------------------------------------*/
UINT DigHsPropertySet::GetOperationIndex(const char* operationName)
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
const char* DigHsPropertySet::GetPropertyName(UINT index)
{
    const char* name = NULL;
    if (index < m_numberOfProperties && index >= 0)
        name = propertyTable[index].propertyName;
    return name;
}

/* -------------------------------------------------------------*/
const char* DigHsPropertySet::GetOperationName(UINT index)
{
    const char* name = NULL;
    if (index < m_numberOfOperations && index >= 0)
        name = operationTable[index].operationName;
    return name;
}

/* -------------------------------------------------------------*/
UINT DigHsPropertySet::GetOperationDataSize(UINT index)
{
    UINT dataSize = 0;
    if (index < m_numberOfOperations && index >= 0)
        dataSize = operationTable[index].dataSize;
    return dataSize;
}

/* -------------------------------------------------------------*/
int DigHsPropertySet::GetOperationSampleCount(UINT index)
{
    int sampleCount = 0;
    if (operationTable[index].type != CX_OPERATION_TYPE_NULL)
        sampleCount = 1;
    if (operationTable[index].arrayData)
        sampleCount = GetProperty("Samples").GetIntValue();
    return sampleCount;
}

/* -------------------------------------------------------------*/
double DigHsPropertySet::GetOperationSampleRate(UINT index)
{
    double sampleRate = 1.0;
    if (operationTable[index].type != CX_OPERATION_TYPE_NULL)
        sampleRate = 1.0;
    if (operationTable[index].arrayData)
        sampleRate = GetProperty("Sample Rate").GetDoubleValue();
    return sampleRate;
}

/* -------------------------------------------------------------*/
CX_OPERATION_TYPE DigHsPropertySet::GetOperationType(UINT index)
{
    CX_OPERATION_TYPE type = CX_OPERATION_TYPE_NULL;
    if (index < m_numberOfOperations && index >= 0)
        type = operationTable[index].type;
    return type;
}

/* -------------------------------------------------------------*/
BOOL DigHsPropertySet::IsOperationArrayData(UINT index)
{
    BOOL arrayData = FALSE;
    if (index < m_numberOfOperations && index >= 0)
        arrayData = operationTable[index].arrayData;
    return arrayData;
}

/* -------------------------------------------------------------*/
DigHsPropertySet::DigHsPropertySet ()
{
    m_hardwareStates = NULL;
    m_slots = NULL;
    m_channels = NULL;
    m_numberOfProperties = sizeof (propertyTable ) / sizeof (CXPropertyInfo) - 1;
    m_numberOfOperations = sizeof (operationTable) / sizeof (CXOperationInfo) - 1;
}

// Copy and assignment are not allowed.
//DigHsPropertySet::DigHsPropertySet (const DigHsPropertySet& source)
//{
//    *this = source;
//}

//DigHsPropertySet& DigHsPropertySet::operator = (const DigHsPropertySet& source)
//{
//    return *this;
//}

/* -------------------------------------------------------------*/
void DigHsPropertySet::ReleaseStates ()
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
DigHsPropertySet::~DigHsPropertySet ()
{
    ReleaseStates ();
}
