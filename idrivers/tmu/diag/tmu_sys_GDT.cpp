/////////////////////////////////////////////////////////////////////////////////////////////////
//
//	TMU GDT Instrument Class
//
//
/////////////////////////////////////////////////////////////////////////////////////////////////

#include "UnisonDriver.h"


#define READ_ONLY           false
#define WRITEABLE           true
#define NO_UNITS            NULL
#define PROP_CHECK_OFF		0
#define PROP_CHECK_ON		1

//Debug flags
//#define TMU_GDT_DEBUG 
//#define TMU_GDT_DEBUG_APPLY

bool sys_tmu_gdt_debug = false;
#define dcout if (sys_tmu_gdt_debug) std::cout

extern  PinML CurrentTmuTestPins;
extern  PinML CurrentTmuRefPins;
extern  PinML CurrentTmuTrigPins;
extern  bool  CurrentTmuPinsFromGDT;

static PinML StopPins, StartPins, TrigPins;

//-------------------------------------------------------------------------------------------------
// UTL_SYS_TMU_GDT_Instrument
//-------------------------------------------------------------------------------------------------

// Create the GDT properties.
// The enumerated lists are supposed to be loaded by the GDT infrastructure from the XML files when such a file is selected.
//
int UTL_SYS_TMU_GDT_Instrument::Initialize ()   
    {
    // Create and register properties by specifying an ID, name, type, 
    // units, editable flag and optional tool tip and property check flags.
    //
    
    //UTL_GDT_PROPERTY( const char *name, GDT_PROPERTY_TYPE typ, const char *unitsString, int editable, const char *toolTip = NULL, int checkProperty = 0 );
    RegisterProperty (TMU_GDT_PR_RESULTS,           new UTL_GDT_PROPERTY ("Results",                    GDT_PROPERTY_TYPE_FLOAT,    "",    false,   "Results from last measurement" ));
    //measure setup
    RegisterProperty (TMU_GDT_PR_MEASURE_TYPE,      new UTL_GDT_PROPERTY ("Measurement Type",           GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Measurement Type"    ));
    RegisterProperty (TMU_GDT_PR_MEASURE_MODE,      new UTL_GDT_PROPERTY ("Measure Mode",               GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Voltage or Current"  ));
    RegisterProperty (TMU_GDT_PR_EXPECTED_FREQ,     new UTL_GDT_PROPERTY ("Expected Frequency",     	GDT_PROPERTY_TYPE_FLOAT,    "Hz",  true,    "Expected Frequency"   , PROP_CHECK_OFF ));
    RegisterProperty (TMU_GDT_PR_MEASURING_PULSE_COUNT,     new UTL_GDT_PROPERTY ("Pulses Count",     	GDT_PROPERTY_TYPE_UINT,     NULL,  true,    "Number of pulses which should be measured in the MeasureFrequencyByCount"   , PROP_CHECK_OFF ));
    RegisterProperty (TMU_GDT_PR_SAMPLES,           new UTL_GDT_PROPERTY ("Samples in Measurement",     GDT_PROPERTY_TYPE_UINT,     NULL,  true,    "Total Number of samples in a Measurement" ));
    RegisterProperty (TMU_GDT_PR_MUX_MODE,          new UTL_GDT_PROPERTY ("Mux Mode",                   GDT_PROPERTY_TYPE_ENUM,     NULL,  false,   "Mux Mode"             , PROP_CHECK_OFF ));
    RegisterProperty (TMU_GDT_PR_PRESCALER,         new UTL_GDT_PROPERTY ("Value of Prescaler",         GDT_PROPERTY_TYPE_UINT,     NULL,  false,   "Value of prescaler"   , PROP_CHECK_OFF ));
    RegisterProperty (TMU_GDT_PR_DIGITIZE_MODE,     new UTL_GDT_PROPERTY ("Digitize Mode",              GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Absolute or Relative" , PROP_CHECK_OFF ));  
    RegisterProperty (TMU_GDT_PR_EXPECTED_FREQ,     new UTL_GDT_PROPERTY ("Expected Frequency",         GDT_PROPERTY_TYPE_FLOAT,    NULL,  true,    "Defines Mux Mode and Prescaler" , PROP_CHECK_OFF ));  
    //trigger
    RegisterProperty (TMU_GDT_PR_TRIGGER_TYPE,      new UTL_GDT_PROPERTY ("Trigger Type",               GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Trigger Type" ));
    RegisterProperty (TMU_GDT_PR_EVENT_SKIP,        new UTL_GDT_PROPERTY ("Events to Skip",         	GDT_PROPERTY_TYPE_UINT,     NULL,  true,    "Total Number of events to skip in a Measurement" ));
    RegisterProperty (TMU_GDT_PR_TIME_DELAY,        new UTL_GDT_PROPERTY ("Time Delay",                 GDT_PROPERTY_TYPE_FLOAT,    "s",   true,    "Time delay for a measurement" ));
    RegisterProperty (TMU_GDT_PR_SYNC_REF,          new UTL_GDT_PROPERTY ("SyncRef ",                   GDT_PROPERTY_TYPE_STRING,   NULL,  true,    "SyncRef for Measure Trigger " ));
    
    //freq counter
    RegisterProperty (TMU_GDT_PR_PULSE_COUNT,       new UTL_GDT_PROPERTY ("Pulse Count",                GDT_PROPERTY_TYPE_FLOAT,    "",    false,    "Pulse Count " ));
    RegisterProperty (TMU_GDT_PR_RESOLUTION,        new UTL_GDT_PROPERTY ("Resolution",                 GDT_PROPERTY_TYPE_FLOAT,    "",    false,    "Resolution"   ));
    RegisterProperty (TMU_GDT_PR_GATE_TIME,         new UTL_GDT_PROPERTY ("Gate Time",                  GDT_PROPERTY_TYPE_FLOAT,    "",    false,    "Gate Time"    ));
    RegisterProperty (TMU_GDT_PR_TRIGGER_MODE,      new UTL_GDT_PROPERTY ("Trigger Mode",               GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Trigger Mode" ));
    
    //Start path
    RegisterProperty (TMU_GDT_PR_START_EDGE,                new UTL_GDT_PROPERTY ("Start Edge",                 GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Start Edge"                 , PROP_CHECK_OFF ));
    RegisterProperty (TMU_GDT_PR_START_DIGITAL_SEL,         new UTL_GDT_PROPERTY ("Start Digital Selection",    GDT_PROPERTY_TYPE_BOOLEAN,  NULL,  false,   "Select digital path to TMU" , PROP_CHECK_OFF ));   
    RegisterProperty (TMU_GDT_PR_START_DIGITAL_COMPARATOR,  new UTL_GDT_PROPERTY ("Start Digital Comparator",   GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Start Comparator"           , PROP_CHECK_OFF ));
    RegisterProperty (TMU_GDT_PR_START_DIGITAL_PIN,         new UTL_GDT_PROPERTY ("Start Digital Pin",          GDT_PROPERTY_TYPE_STRING,   NULL,  false,   "Digital Pin  "              , PROP_CHECK_OFF ));
    
    RegisterProperty (TMU_GDT_PR_START_DIRECT_SEL,          new UTL_GDT_PROPERTY ("Start Direct Selection",     GDT_PROPERTY_TYPE_BOOLEAN,  NULL,  false,   "Select direct path to TMU"  , PROP_CHECK_OFF ));     
    RegisterProperty (TMU_GDT_PR_START_DIRECT_COMPARATOR,   new UTL_GDT_PROPERTY ("Start Direct Comparator",    GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Start Comparator"           , PROP_CHECK_OFF ));
    RegisterProperty (TMU_GDT_PR_START_DIRECT_PIN,          new UTL_GDT_PROPERTY ("Start Direct Pin",           GDT_PROPERTY_TYPE_STRING,   NULL,  false,   "Direct Pin  "               , PROP_CHECK_OFF ));
    
    RegisterProperty (TMU_GDT_PR_START_THRESHOLD,           new UTL_GDT_PROPERTY ("Start Level",                GDT_PROPERTY_TYPE_FLOAT,    "",    true,    "Start Level"                , PROP_CHECK_OFF ));
    RegisterProperty (TMU_GDT_PR_START_HYSTERESIS,          new UTL_GDT_PROPERTY ("Start Hysteresis",           GDT_PROPERTY_TYPE_FLOAT,    "",    true,    "Start Hysteresis"           , PROP_CHECK_OFF ));
    RegisterProperty (TMU_GDT_PR_START_FILTER_TYPE,         new UTL_GDT_PROPERTY ("Start Fitler Type",          GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Start Fitler Type"          , PROP_CHECK_OFF ));
    RegisterProperty (TMU_GDT_PR_START_FILTER_FREQUENCY,    new UTL_GDT_PROPERTY ("Start Filter Frequency",     GDT_PROPERTY_TYPE_FLOAT,    "",    true,    "Start Filter Frequency"     , PROP_CHECK_OFF ));
    RegisterProperty (TMU_GDT_PR_START_RANGE_MAX,           new UTL_GDT_PROPERTY ("Start Maximum Range",        GDT_PROPERTY_TYPE_FLOAT,    "",    true,    "Start Maximum Range"        , PROP_CHECK_OFF ));
    RegisterProperty (TMU_GDT_PR_START_RANGE_MIN,           new UTL_GDT_PROPERTY ("Start Minimum Range",        GDT_PROPERTY_TYPE_FLOAT,    "",    true,    "Start Minimum Range"        , PROP_CHECK_OFF ));
    RegisterProperty (TMU_GDT_PR_START_CONNECT_PATH,        new UTL_GDT_PROPERTY ("Start Connect Path",         GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Start Connect Path"         , PROP_CHECK_OFF ));
    
    //Stop path
    RegisterProperty (TMU_GDT_PR_STOP_EDGE,                 new UTL_GDT_PROPERTY ("Stop Edge",                  GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Stop Edge"                  , PROP_CHECK_OFF ));
    RegisterProperty (TMU_GDT_PR_STOP_DIGITAL_SEL,          new UTL_GDT_PROPERTY ("Stop Digital Selection",     GDT_PROPERTY_TYPE_BOOLEAN,  NULL,  false,   "Select digital path to TMU" , PROP_CHECK_OFF ));   
    RegisterProperty (TMU_GDT_PR_STOP_DIGITAL_COMPARATOR,   new UTL_GDT_PROPERTY ("Stop Digital Comparator",    GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Stop Comparator"            , PROP_CHECK_OFF ));
    RegisterProperty (TMU_GDT_PR_STOP_DIGITAL_PIN,          new UTL_GDT_PROPERTY ("Stop Digital Pin",          GDT_PROPERTY_TYPE_STRING,   NULL,  false,   "Digital Pin  "              , PROP_CHECK_OFF ));
    
    RegisterProperty (TMU_GDT_PR_STOP_DIRECT_SEL,           new UTL_GDT_PROPERTY ("Stop Direct Selection",      GDT_PROPERTY_TYPE_BOOLEAN,  NULL,  false,   "Select direct path to TMU"  , PROP_CHECK_OFF ));     
    RegisterProperty (TMU_GDT_PR_STOP_DIRECT_COMPARATOR,    new UTL_GDT_PROPERTY ("Stop Direct Comparator",     GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Stop Comparator"            , PROP_CHECK_OFF ));
    RegisterProperty (TMU_GDT_PR_STOP_DIRECT_PIN,           new UTL_GDT_PROPERTY ("Stop Direct Pin",            GDT_PROPERTY_TYPE_STRING,   NULL,  false,   "Direct Pin  "               , PROP_CHECK_OFF ));
    
    RegisterProperty (TMU_GDT_PR_STOP_THRESHOLD,            new UTL_GDT_PROPERTY ("Stop Level",                 GDT_PROPERTY_TYPE_FLOAT,    "",    true,    "Stop Level"                 , PROP_CHECK_OFF ));
    RegisterProperty (TMU_GDT_PR_STOP_HYSTERESIS,           new UTL_GDT_PROPERTY ("Stop Hysteresis",            GDT_PROPERTY_TYPE_FLOAT,    "",    true,    "Stop Hysteresis"            , PROP_CHECK_OFF ));
    RegisterProperty (TMU_GDT_PR_STOP_FILTER_TYPE,          new UTL_GDT_PROPERTY ("Stop Fitler Type",           GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Stop Fitler Type"           , PROP_CHECK_OFF ));
    RegisterProperty (TMU_GDT_PR_STOP_FILTER_FREQUENCY,     new UTL_GDT_PROPERTY ("Stop Filter Frequency",      GDT_PROPERTY_TYPE_FLOAT,    "",    true,    "Stop Filter Frequency"      , PROP_CHECK_OFF ));
    RegisterProperty (TMU_GDT_PR_STOP_RANGE_MAX,            new UTL_GDT_PROPERTY ("Stop Maximum Range",         GDT_PROPERTY_TYPE_FLOAT,    "",    true,    "Stop Maximum Range"         , PROP_CHECK_OFF ));
    RegisterProperty (TMU_GDT_PR_STOP_RANGE_MIN,            new UTL_GDT_PROPERTY ("Stop Minimum Range",         GDT_PROPERTY_TYPE_FLOAT,    "",    true,    "Stop Minimum Range"         , PROP_CHECK_OFF ));
    RegisterProperty (TMU_GDT_PR_STOP_CONNECT_PATH,         new UTL_GDT_PROPERTY ("Stop Connect Path",          GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Stop Connect Path"          , PROP_CHECK_OFF ));
    
    //Trig path
    RegisterProperty (TMU_GDT_PR_TRIGGER_EDGE,              new UTL_GDT_PROPERTY ("Trigger Edge",               GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Trigger Edge"               , PROP_CHECK_OFF ));
    RegisterProperty (TMU_GDT_PR_TRIGGER_DIGITAL_SEL,       new UTL_GDT_PROPERTY ("Trigger Digital Selection",  GDT_PROPERTY_TYPE_BOOLEAN,  NULL,  false,   "Select digital path to TMU" , PROP_CHECK_OFF ));   
    RegisterProperty (TMU_GDT_PR_TRIGGER_DIGITAL_PIN,       new UTL_GDT_PROPERTY ("Trigger Digital Pin",        GDT_PROPERTY_TYPE_STRING,   NULL,  false,   "Digital Pin  "              , PROP_CHECK_OFF ));
    
    RegisterProperty (TMU_GDT_PR_TRIGGER_DIRECT_SEL,        new UTL_GDT_PROPERTY ("Trigger Direct Selection",   GDT_PROPERTY_TYPE_BOOLEAN,  NULL,  false,   "Select direct path to TMU"  , PROP_CHECK_OFF ));     
    RegisterProperty (TMU_GDT_PR_TRIGGER_THRESHOLD,         new UTL_GDT_PROPERTY ("Trigger Level",              GDT_PROPERTY_TYPE_FLOAT,    "",    true,    "Trigger Level"              , PROP_CHECK_OFF )); 
    RegisterProperty (TMU_GDT_PR_TRIGGER_HYSTERESIS,        new UTL_GDT_PROPERTY ("Trigger Hysteresis",         GDT_PROPERTY_TYPE_FLOAT,    "",    true,    "Trigger Hysteresis"         , PROP_CHECK_OFF ));
    RegisterProperty (TMU_GDT_PR_TRIGGER_FILTER_TYPE,       new UTL_GDT_PROPERTY ("Trigger Fitler Type",        GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Trigger Fitler Type"        , PROP_CHECK_OFF ));
    RegisterProperty (TMU_GDT_PR_TRIGGER_FILTER_FREQUENCY,  new UTL_GDT_PROPERTY ("Trigger Filter Frequency",   GDT_PROPERTY_TYPE_FLOAT,    "",    true,    "Trigger Filter Frequency"   , PROP_CHECK_OFF ));
    RegisterProperty (TMU_GDT_PR_TRIGGER_RANGE_MAX,         new UTL_GDT_PROPERTY ("Trigger Maximum Range",      GDT_PROPERTY_TYPE_FLOAT,    "",    true,    "Trigger Maximum Range"      , PROP_CHECK_OFF ));
    RegisterProperty (TMU_GDT_PR_TRIGGER_RANGE_MIN,         new UTL_GDT_PROPERTY ("Trigger Minimum Range",      GDT_PROPERTY_TYPE_FLOAT,    "",    true,    "Trigger Minimum Range"      , PROP_CHECK_OFF ));
    RegisterProperty (TMU_GDT_PR_TRIGGER_CONNECT_PATH,      new UTL_GDT_PROPERTY ("Trigger Connect Path",       GDT_PROPERTY_TYPE_ENUM,     NULL,  true,    "Trigger Connect Path"       , PROP_CHECK_OFF ));
    RegisterProperty (TMU_GDT_PR_TRIGGER_DIRECT_PIN,        new UTL_GDT_PROPERTY ("Trigger Direct Pin",         GDT_PROPERTY_TYPE_STRING,   NULL,  false,   "Direct Pin  "               , PROP_CHECK_OFF ));
    
    
    
    RegisterOperation (TMU_GDT_OP_INITIALIZE,    new UTL_GDT_OPERATION ( "Initialize" ));
    RegisterOperation (TMU_GDT_OP_MEASURE_START, new UTL_GDT_OPERATION ( "Start"      ));
    RegisterOperation (TMU_GDT_OP_MEASURE_READ,  new UTL_GDT_OPERATION ( "Read"       ));
    
#if 0		//	intended as an example only
    
    // Create and register graphic tags.
    //
    RegisterGraphicTag (TMU_GDT_TAG_TEXT1, new UTL_GDT_GRAPHIC_TAG ( "TEXT1", true, COLOR_BLACK ) ); // name, visible, color
    
#endif
    InitializeSpecific();		//	defined by each physical driver GDT instrument
    return 0;
    }

#ifdef TMU_GDT_DEBUG
//--------------------------------------------------------------------------------
// Misc support routines
//--------------------------------------------------------------------------------
void UTL_SYS_TMU_GDT_Instrument::dump_pin_info(const PinML& pins)
    {
    utl_IPinMLIter    piter;
    
    // UTL_GetInternalPinML doesn't aleways succeed, test before calling it.
    if (pins.Valid())
        {
        const utl_IPinML iTestPins = UTL_GetInternalPinML(pins);
        int pgid = iTestPins.GetPgid();
        
        for (piter = iTestPins.Begin(); !piter.End() ;  piter++ )
            {
            int res = (*piter).GetResource();
            int ht = (*piter).GetHardwareType();
            int inst = (*piter).GetInstance();
            int slot = (*piter).GetBoardSlot();
            int chan = (*piter).GetBoardChannel();
            int pg = (*piter).GetPgid();
            int idx = (*piter).GetPinIndex();
            int pt = (*piter).GetPinTypeID();
            int site = (*piter).GetSite();
            StringS pn = (*piter).GetPinName();
            StringS cn = resource_to_fx_chan_name(res);           
            std::cout << pn << "[ " << cn <<   "] : pgid " << pgid << " res " << res << " ht " << ht << " inst " << inst << " slot " << slot << " chan " << chan << " pg " << pg << " idx " << idx << " pt " << pt << " site " << site << std::endl;
            }
        }
    }
#endif
bool UTL_SYS_TMU_GDT_Instrument::is_fxtmp_pin (int res)
    {
    int first_fxtmp_instance = Get_Fxtmp_Rsrc();
    return ((res >= first_fxtmp_instance) && (res <= first_fxtmp_instance + 11));
    }

bool UTL_SYS_TMU_GDT_Instrument::is_fxtmp_pin (const PinML& pins)
    {
    
    // UTL_GetInternalPinML doesn't aleways succeed, test before calling it.
    if (pins.Valid())
        {
        const utl_IPinML ipins = UTL_GetInternalPinML(pins);
        utl_IPinMLIter   piter = ipins.Begin();
        int res = (*piter).GetResource();
        int first_fxtmp_instance = Get_Fxtmp_Rsrc();
        return ((res >= first_fxtmp_instance) && (res <= first_fxtmp_instance + 11));
        }
    else
        return (false);
    }

StringS UTL_SYS_TMU_GDT_Instrument::resource_to_fx_chan_name(int res)
    {
    int first_fxtmp_instance = Get_Fxtmp_Rsrc();
    if (!is_fxtmp_pin (res))
        return ("Digital Pin");

    switch (res - first_fxtmp_instance)
        {
        case 0:
            return ("FXTMU1_A");
        case 1:
            return ("FXTMU1_B");
        case 2:
            return ("FXTMU1_TRIG");
        case 3:
            return ("FXTMU2_A");
        case 4:
            return ("FXTMU2_B");
        case 5:
            return ("FXTMU2_TRIG");
        case 6:
            return ("FXTMU3_A");
        case 7:
            return ("FXTMU3_B");
        case 8:
            return ("FXTMU3_TRIG");
        case 9:
            return ("FXTMU4_A");
        case 10:
            return ("FXTMU4_B");
        case 11:
            return ("FXTMU4_TRIG");
        }
    return ("Unknown");
    }



//------------------------------------------------------------------------------------------------------------
//                                   Initialize Specific
//------------------------------------------------------------------------------------------------------------

//////////////////////////////////////////////////////////////////////////////////
//
//	Following is not intended to be instantiated or used as this is a generic instrument and 
//	GDT instruments are created from physical instruments. This is here as an example only.
//
//	Note : Call to GetHardwareType() should fail as generic drivers do not have hardware types.
//
void UTL_SYS_TMU_GDT_Instrument::InitializeSpecific( void )
    {
    const   char    *xmlFile = "TMU_general.xml" ;
    
    //
    //	register the GDT panel for the hardware type
    //
    RegisterPanel( TMU_NAME, TMU_GDT_PANEL_MAIN, new UTL_GDT_PANEL( "GDT_TMU_Link", xmlFile, "TMU", GetHardwareType() ) ); 
    
    
    //	register the all possible enum values for this physical GDT instrument
    
    //	Measure type enums
    LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  0,  "TMU_MEASURE_FREQUENCY",        TMU_MEASURE_FREQUENCY );    
    LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  1,  "TMU_MEASURE_DUTY_CYCLE",       TMU_MEASURE_DUTY_CYCLE );           
    LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  2,  "TMU_MEASURE_PERIOD",           TMU_MEASURE_PERIOD );           
    LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  3,  "TMU_MEASURE_DELAY",            TMU_MEASURE_DELAY );        
    LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  4,  "TMU_MEASURE_RISE_TIME",        TMU_MEASURE_RISE_TIME );    
    LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  5,  "TMU_MEASURE_FALL_TIME",        TMU_MEASURE_FALL_TIME );            
    LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  6,  "TMU_MEASURE_DIGITIZED",        TMU_MEASURE_DIGITIZED );            
    LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  7,  "TMU_MEASURE_PULSE_WIDTH",      TMU_MEASURE_PULSE_WIDTH );      
    LoadEnum( TMU_GDT_PR_MEASURE_TYPE,  8,  "TMU_MEASURE_FREQUENCY_COUNTER",TMU_MEASURE_FREQUENCY_COUNTER );
    //	Measure mode enums
    LoadEnum( TMU_GDT_PR_MEASURE_MODE,  0,  "TMU_MEASURE_VOLTAGE",  TMU_MEASURE_VOLTAGE );  
    LoadEnum( TMU_GDT_PR_MEASURE_MODE,  1,  "TMU_MEASURE_CURRENT",  TMU_MEASURE_CURRENT );  
    
    //	digitize mode enums
    LoadEnum( TMU_GDT_PR_DIGITIZE_MODE,     0,  "TMU_DIGITIZE_ABSOLUTE",  TMU_DIGITIZE_ABSOLUTE );  
    LoadEnum( TMU_GDT_PR_DIGITIZE_MODE,     1,  "TMU_DIGITIZE_RELATIVE",  TMU_DIGITIZE_RELATIVE );  
    
    //	trigger type enums
    LoadEnum( TMU_GDT_PR_TRIGGER_TYPE,  0,  "TMU_TRIGGER_IMMEDIATE",  TMU_TRIGGER_IMMEDIATE );  
    LoadEnum( TMU_GDT_PR_TRIGGER_TYPE,  1,  "TMU_TRIGGER_ON_PIN",     TMU_TRIGGER_ON_PIN );
    LoadEnum( TMU_GDT_PR_TRIGGER_TYPE,  2,  "TMU_TRIGGER_ON_SYNCREF", TMU_TRIGGER_ON_SYNCREF );
    
    //	trigger mode enums
    LoadEnum( TMU_GDT_PR_TRIGGER_MODE,  0,  "TMU_TRIGGER_NOW",  TMU_TRIGGER_NOW );  
    LoadEnum( TMU_GDT_PR_TRIGGER_MODE,  1,  "TMU_TRIGGER_START",TMU_TRIGGER_START );
    
    //start edge enums
    LoadEnum( TMU_GDT_PR_START_EDGE,    0,  "TMU_RISING_EDGE",  TMU_RISING_EDGE );  
    LoadEnum( TMU_GDT_PR_START_EDGE,    1,  "TMU_FALLING_EDGE", TMU_FALLING_EDGE);
    
    //start digital comparator enums
    LoadEnum( TMU_GDT_PR_START_DIGITAL_COMPARATOR,  0,  "TMU_CMP_HIGH",  TMU_CMP_HIGH );    
    LoadEnum( TMU_GDT_PR_START_DIGITAL_COMPARATOR,  1,  "TMU_CMP_LOW",   TMU_CMP_LOW  );
    
    //start direct comparator enums
    LoadEnum( TMU_GDT_PR_START_DIRECT_COMPARATOR,   0,  "TMU_CMP_HIGH",  TMU_CMP_HIGH );    
    LoadEnum( TMU_GDT_PR_START_DIRECT_COMPARATOR,   1,  "TMU_CMP_LOW",   TMU_CMP_LOW  );
    
    //start filter  enums
    LoadEnum( TMU_GDT_PR_START_FILTER_TYPE,     0,  "TMU_FILTER_BYPASS",     TMU_FILTER_BYPASS );   
    LoadEnum( TMU_GDT_PR_START_FILTER_TYPE,     1,  "TMU_FILTER_LOW_PASS",   TMU_FILTER_LOW_PASS );
    
    //start connect  enums
    LoadEnum( TMU_GDT_PR_START_CONNECT_PATH,    0,  "TMU_DIRECT_TO_DUT",     TMU_DIRECT_TO_DUT );   
    LoadEnum( TMU_GDT_PR_START_CONNECT_PATH,    1,  "TMU_FILTER_LOW_PASS",   TMU_FILTER_LOW_PASS );
    LoadEnum( TMU_GDT_PR_START_CONNECT_PATH,    2,  "TMU_DISCONNECTED",      TMU_DISCONNECTED );
    
    
    //stop edge enums
    LoadEnum( TMU_GDT_PR_STOP_EDGE,     0,  "TMU_RISING_EDGE",  TMU_RISING_EDGE );  
    LoadEnum( TMU_GDT_PR_STOP_EDGE,     1,  "TMU_FALLING_EDGE", TMU_FALLING_EDGE);
    
    //stop digital comparator enums
    LoadEnum( TMU_GDT_PR_STOP_DIGITAL_COMPARATOR,   0,  "TMU_CMP_HIGH",  TMU_CMP_HIGH );    
    LoadEnum( TMU_GDT_PR_STOP_DIGITAL_COMPARATOR,   1,  "TMU_CMP_LOW",   TMU_CMP_LOW  );
    
    //stop direct comparator enums
    LoadEnum( TMU_GDT_PR_STOP_DIRECT_COMPARATOR,    0,  "TMU_CMP_HIGH",  TMU_CMP_HIGH );    
    LoadEnum( TMU_GDT_PR_STOP_DIRECT_COMPARATOR,    1,  "TMU_CMP_LOW",   TMU_CMP_LOW  );
    
    //stop filter  enums
    LoadEnum( TMU_GDT_PR_STOP_FILTER_TYPE,  0,  "TMU_FILTER_BYPASS",     TMU_FILTER_BYPASS );   
    LoadEnum( TMU_GDT_PR_STOP_FILTER_TYPE,  1,  "TMU_FILTER_LOW_PASS",   TMU_FILTER_LOW_PASS );
    
    //stop connect  enums
    LoadEnum( TMU_GDT_PR_STOP_CONNECT_PATH,     0,  "TMU_DIRECT_TO_DUT",     TMU_DIRECT_TO_DUT );   
    LoadEnum( TMU_GDT_PR_STOP_CONNECT_PATH,     1,  "TMU_FILTER_LOW_PASS",   TMU_FILTER_LOW_PASS );
    LoadEnum( TMU_GDT_PR_STOP_CONNECT_PATH,     2,  "TMU_DISCONNECTED",      TMU_DISCONNECTED );
    
    
    //trigger edge enums
    LoadEnum( TMU_GDT_PR_TRIGGER_EDGE,  0,  "TMU_RISING_EDGE",  TMU_RISING_EDGE );  
    LoadEnum( TMU_GDT_PR_TRIGGER_EDGE,  1,  "TMU_FALLING_EDGE", TMU_FALLING_EDGE);
    
    //trigger filter  enums
    LoadEnum( TMU_GDT_PR_TRIGGER_FILTER_TYPE,   0,  "TMU_FILTER_BYPASS",     TMU_FILTER_BYPASS );   
    LoadEnum( TMU_GDT_PR_TRIGGER_FILTER_TYPE,   1,  "TMU_FILTER_LOW_PASS",   TMU_FILTER_LOW_PASS );
    
    //trigger connect  enums
    LoadEnum( TMU_GDT_PR_TRIGGER_CONNECT_PATH,  0,  "TMU_DIRECT_TO_DUT",     TMU_DIRECT_TO_DUT );   
    LoadEnum( TMU_GDT_PR_TRIGGER_CONNECT_PATH,  1,  "TMU_FILTER_LOW_PASS",   TMU_FILTER_LOW_PASS );
    LoadEnum( TMU_GDT_PR_TRIGGER_CONNECT_PATH,  2,  "TMU_DISCONNECTED",      TMU_DISCONNECTED );
    
    }

//extern void GetAssociatedPins(const PinM& pin, PinM& StartPin,  PinM& StopPin,  PinM& TrigPin);
//bool FindIndexOfPin(const PinM& pin, const utl_IPinML& TestPins, const utl_IPinML& RefPins, const utl_IPinML& TrigPins, SITE& site, int& pinIdx)
bool UTL_SYS_TMU_GDT_Instrument::FindIndexOfPin(const PinM& pin, const PinML& TestPins, const PinML& RefPins, const PinML& TrigPins, SITE& site, int& pinIdx) 
    {
    PinML temp_ml; 
    StringS pname, myPname;
    utl_IPinMLIter    testpiter, refpiter, trigpiter;
    
    // UTL_GetInternalPinML doesn't aleways succeed, test before calling it.
    if (TestPins.Valid())
        {
        const utl_IPinML iTestPins = UTL_GetInternalPinML(TestPins);
        
        for (testpiter = iTestPins.Begin(); !testpiter.End() ;  testpiter++ )
            {
#ifdef TMU_GDT_DEBUG
            printf("Inside FindIndexOfPin \n");
#endif
            temp_ml = UTL_GetPinMLFromPgid((*testpiter).GetPgid());
            if ((temp_ml.GetNumPins() > 0))
                {
                pname = temp_ml[0].GetName();
                }
#ifdef TMU_GDT_DEBUG
            printf("Inside FindIndexOfPin TestPinName =");
            pname.Print();
            printf("      Inside FindIndexOfPin PinName =");
#endif
            myPname = pin.GetName();
#ifdef TMU_GDT_DEBUG
            myPname.Print();
            printf("\n");
#endif
            if (pin.GetName() == pname)	//gdt pin is a start pin now find corresponding stop and trig pin
                {
                site     = (*testpiter).GetSite();
                pinIdx   = (*testpiter).GetPinIndex();
#ifdef TMU_GDT_DEBUG
                printf("start pin valid site = %d pinIdx = %d \n", site, pinIdx);
#endif
                return true;
                }
            }
        }
    
    if (RefPins.GetNumPins() > 0)
        {
        // UTL_GetInternalPinML doesn't aleways succeed, test before calling it.
        if (RefPins.Valid())
            {
            const utl_IPinML iRefPins = UTL_GetInternalPinML(RefPins);
            
            for (refpiter = iRefPins.Begin(); !refpiter.End() ;  refpiter++ )
                {
                temp_ml = UTL_GetPinMLFromPgid((*refpiter).GetPgid());
                if ((temp_ml.GetNumPins() > 0))
                    {
                    pname = temp_ml[0].GetName();
                    }
#ifdef TMU_GDT_DEBUG
                printf("Inside FindIndexOfPin RefPinName =");
                pname.Print();
                printf("      Inside FindIndexOfPin PinName =");
#endif
                myPname = pin.GetName();
#ifdef TMU_GDT_DEBUG
                myPname.Print();
                printf("\n");
#endif
                
                if (pin.GetName() == pname)	//gdt pin is a start pin now find corresponding stop and trig pin
                    {
                    site     = (*refpiter).GetSite();
                    pinIdx   = (*refpiter).GetPinIndex();
#ifdef TMU_GDT_DEBUG
                    printf("ref pin valid site = %d pinIdx = %d \n", site, pinIdx);
#endif
                    return true;
                    }
                
                }
            }
        }
    
    
    if (TrigPins.GetNumPins() > 0)
        {
        // UTL_GetInternalPinML doesn't aleways succeed, test before calling it.
        if (TrigPins.Valid())
            {
            const utl_IPinML iTrigPins = UTL_GetInternalPinML(TrigPins);
            
            for (trigpiter = iTrigPins.Begin(); !trigpiter.End() ;  trigpiter++ )
                {
                temp_ml = UTL_GetPinMLFromPgid((*trigpiter).GetPgid());
                if ((temp_ml.GetNumPins() > 0))
                    {
                    pname = temp_ml[0].GetName();
                    }
#ifdef TMU_GDT_DEBUG
                printf("Inside FindIndexOfPin TrigPinName =");
                pname.Print();
                printf("      Inside FindIndexOfPin PinName =");
#endif
                myPname = pin.GetName();
#ifdef TMU_GDT_DEBUG
                myPname.Print();
                printf("\n");		
#endif
                if (pin.GetName() == pname)	//gdt pin is a start pin now find corresponding stop and trig pin
                    {
                    site     = (*trigpiter).GetSite();
                    pinIdx   = (*trigpiter).GetPinIndex();
#ifdef TMU_GDT_DEBUG
                    printf("trig pin valid site = %d pinIdx = %d \n", site, pinIdx);
#endif
                    return true;
                    }
                
                }
            }
        }
#ifdef TMU_GDT_DEBUG
    printf("nothing found \n");
#endif
    return false;
    
    }

// bool is_fxtmp_pin(const PinML& pins)
//     {
//     utl_IPinML IPins = UTL_GetInternalPinML(pins);
//     utl_IPinMLIter piter = IPins.Begin();    
//     int hwt = (*piter).GetHardwareType();
//     bool isfxtmp = (hwt ==  HWTypeFXTMP);
//     return (isfxtmp);
//     }




// Pass the instrument state to the GDT properties.  The PinML that the GDT passes is created at run time out of the 
// channels it is interested in. They are typically stored in the first active site, but we do not want to impose such 
// a limitation. There is a service that can create such a PinML out of an array of tester resources. The pin and data 
// iterators used by the driver infrastructure know how to handle such PinMLs. All pin-based instrument Get APIs return 
// M1D types and the GDT property Set APIs should accept PinML and M1D types or single-site types along with a pin index 
// and a site. The latter can be used also for non-pin-based instruments. Note that such a call will be made for each 
// hardware type of the pins of interest. This is because each hardware type may imply a different set of properties to get.
// The GDT infrastructure must provide a way for this code to find out if a given property is applicable to the hardware type 
// and its XML respectively and only then the corresponding instrument APIs should be called.
//
//------------------------------------------------------------------------------------------------------------
//                                   Get Properties
//------------------------------------------------------------------------------------------------------------
void UTL_SYS_TMU_GDT_Instrument::GetProperties (const PinML& pins)
    {
    // First resolve the start pin to use for all TMU data
    // Use the last referenced pins if defined, otherwise use pins.
    if ((CurrentTmuTestPins == UTL_VOID) || (CurrentTmuTestPins.GetNumPins() <= 0))
        StartPins = pins;
    else
        StartPins = CurrentTmuTestPins;
    
    // Lots of things are measure type dependent
    TMUMeasureTypeM1D meas_type = UTL::TMU.GetMeasurementType(StartPins);
    utl_IPinMLIter    piter;
    SITE mySite = SITE_1;


    // Set mySite to the first valid site
    if (pins.Valid())
        {
        const utl_IPinML ipins = UTL_GetInternalPinML(pins);
        piter = ipins.Begin(); 
        mySite = (*piter).GetSite();
        }

#ifdef TMU_GDT_DEBUG
    std::cout << "Entering pins for start, stop, trigger :" << StartPins[0].GetName() << StopPins[0].GetName() << TrigPins[0].GetName() << std::endl;

    std::cout << "Passed in pin :" << pins[0].GetName() << "  ";

    // UTL_GetInternalPinML doesn't aleways succeed, test before calling it.
    if (pins.Valid())
        {
        const utl_IPinML ipins = UTL_GetInternalPinML(pins);
        
        for (piter = ipins.Begin(); !piter.End() ;  piter++ )
            {
            int res = (*piter).GetResource();
            if (is_fxtmp_pin(res))
                std::cout << resource_to_fx_chan_name(res) << "  " ;
            else
                std::cout << "Digital pin" << "  ";
            }
        std::cout << std::endl;
        }
#endif


    if ((meas_type == TMU_MEASURE_RISE_TIME) || (meas_type == TMU_MEASURE_FALL_TIME) || (meas_type == TMU_MEASURE_PULSE_WIDTH))
        StopPins = StartPins;

    else if ((meas_type == TMU_MEASURE_FREQUENCY) || (meas_type == TMU_MEASURE_PERIOD) || 
             (meas_type == TMU_MEASURE_DUTY_CYCLE) || (meas_type == TMU_MEASURE_DIGITIZED))
        StopPins = UTL_VOID;

    else if (meas_type == TMU_MEASURE_DELAY)
        {
        if ((CurrentTmuRefPins == UTL_VOID) || (CurrentTmuRefPins.GetNumPins() <= 0))
            StopPins = pins;
        else
            StopPins = CurrentTmuRefPins;
        }
    else  // Undefined measure type!?!? 
        StopPins = pins;

    
    if ((CurrentTmuTrigPins == UTL_VOID) || (CurrentTmuTrigPins.GetNumPins() <= 0))
        TrigPins = pins;
    else
        TrigPins = CurrentTmuTrigPins;
    

#ifdef TMU_GDT_DEBUG
    std::cout << "Collected pins for ";
    if (StartPins.Valid())
        std::cout << "Start: " << StartPins[0].GetName();
    if (StopPins.Valid())
        std::cout << "   Stop: " << StopPins[0].GetName();
    if (TrigPins.Valid())
        std::cout << "   Trig: " << TrigPins[0].GetName();
    std::cout << std::endl;
    std::cout << "\t FXTMP first resource number is: " << fxtmp_rsrc1 << std::endl;
    
    dump_pin_info(pins);
    dump_pin_info(StartPins);
    dump_pin_info(StopPins);
    dump_pin_info(TrigPins);
#endif
    
    // Read the data from the driver and pass it to GDT only for the 
    // properties that are valid for the current XML/HW type:
    
    int nsetpins = pins.GetNumPins();
    
    FloatM SimVal = 0.0;
    //	Results
    // 
    
    if (PropertyExists(TMU_GDT_PR_MEASURE_MODE))
	{
        TMUMeasureModeM1D mmode = UTL::TMU.GetMeasureMode(StartPins);
        //SetPropertyValueIntM1D (TMU_GDT_PR_MEASURE_MODE, StartPins, mmode);
        TMUMeasureModeM1D mmodeset (nsetpins, mmode[0]);
        SetPropertyValueIntM1D (TMU_GDT_PR_MEASURE_MODE, pins, mmodeset);
        dcout << "TMU_GDT_PR_MEASURE_MODE exists :" << mmode << "  " << mmodeset << std::endl;
	}
    else
        dcout << " TMU_GDT_PR_MEASURE_MODE doesnt exist!" << std::endl;
    
    
    if (PropertyExists(TMU_GDT_PR_MEASURE_TYPE))
	{
        TMUMeasureTypeM1D mtype = UTL::TMU.GetMeasurementType(StartPins);
        SetPropertyValueIntM1D (TMU_GDT_PR_MEASURE_TYPE, StartPins, mtype);
        TMUMeasureTypeM1D mtypeset (nsetpins, mtype[0]);
        SetPropertyValueIntM1D (TMU_GDT_PR_MEASURE_TYPE, pins, mtypeset);
        dcout << "TMU_GDT_PR_MEASURE_TYPE exists ::" << mtype <<  "  " << mtypeset << std::endl;
	} 
    else
        dcout << " TMU_GDT_PR_MEASURE_TYPE doesnt exist!\n";
    
    if (PropertyExists(TMU_GDT_PR_SAMPLES))
	{
        UnsignedM1D msamples = UTL::TMU.GetMeasureSamples(StartPins);
        SetPropertyValueUnsignedM1D (TMU_GDT_PR_SAMPLES, StartPins, msamples);
        UnsignedM1D msamplesset(nsetpins, msamples[0]);
        SetPropertyValueUnsignedM1D (TMU_GDT_PR_SAMPLES, pins, msamplesset);
        dcout << "TMU_GDT_PR_SAMPLES exists: " << msamples << "  " << msamplesset << std::endl;
	} 
    else
        dcout << " TMU_GDT_PR_SAMPLES doesnt exist!\n";
    
    
    if (PropertyExists(TMU_GDT_PR_EXPECTED_FREQ))
        dcout << "TMU_GDT_PR_EXPECTED_FREQ exists." << std::endl;
    else
        dcout << "TMU_GDT_PR_EXPECTED_FREQ doesn't exist!" << std::endl;
    
    if (PropertyExists(TMU_GDT_PR_MUX_MODE))
	{
        TMUMuxModeM1D mxmode = UTL::TMU.GetMuxMode(StartPins);
        SetPropertyValueIntM1D (TMU_GDT_PR_MUX_MODE, StartPins, mxmode);
        TMUMuxModeM1D mxmodeset(nsetpins, mxmode[0]);
        SetPropertyValueIntM1D (TMU_GDT_PR_MUX_MODE, pins, mxmodeset);
        dcout << "TMU_GDT_PR_MUX_MODE exists: " << mxmode << "  " <<  mxmodeset << std::endl;
	} 
    else
        dcout << "TMU_GDT_PR_MUX_MODE doesnt exist!" << std::endl;
    
    if (PropertyExists(TMU_GDT_PR_PRESCALER))
	{
        UnsignedM1D prescaler = UTL::TMU.GetPrescaler(StartPins);
        SetPropertyValueUnsignedM1D (TMU_GDT_PR_PRESCALER, StartPins, prescaler);
        UnsignedM1D prescalerset(nsetpins, prescaler[0]);
        SetPropertyValueUnsignedM1D (TMU_GDT_PR_PRESCALER, pins, prescalerset);
        dcout << "TMU_GDT_PR_PRESCALER exists: " << prescaler << "  " << prescalerset << std::endl;
	}
    else
        dcout << " TMU_GDT_PR_PRESCALER doesnt exist!" << std::endl;
    
    
    if (PropertyExists(TMU_GDT_PR_DIGITIZE_MODE))
	{
        TMUDigitizeModeM1D digmode = UTL::TMU.GetDigitizeMode(StartPins);
        SetPropertyValueIntM1D (TMU_GDT_PR_DIGITIZE_MODE, StartPins, digmode);
        TMUDigitizeModeM1D digmodeset(nsetpins, digmode[0]);
        SetPropertyValueIntM1D (TMU_GDT_PR_DIGITIZE_MODE, pins, digmodeset);
        dcout << "TMU_GDT_PR_DIGITIZE_MODE exists: " << digmode << "  " << digmodeset << std::endl;
	} 
    else
        dcout << " TMU_GDT_PR_DIGITIZE_MODE doesnt exist!" << std::endl;
    
    if (PropertyExists(TMU_GDT_PR_TRIGGER_TYPE))
	{
        TMUTriggerTypeM1D ttype = UTL::TMU.GetTriggerType(StartPins);
        SetPropertyValueIntM1D (TMU_GDT_PR_TRIGGER_TYPE, StartPins, ttype);
        TMUTriggerTypeM1D ttypeset(nsetpins, ttype[0]);
        SetPropertyValueIntM1D (TMU_GDT_PR_TRIGGER_TYPE, pins, ttypeset);
        dcout << "TMU_GDT_PR_TRIGGER_TYPE exists: " << ttype << std::endl;
	} 
    else
        dcout << " TMU_GDT_PR_TRIGGER_TYPE doesnt exist!" << std::endl;
    
    if (PropertyExists(TMU_GDT_PR_EVENT_SKIP))
	{
        UnsignedM1D eskip = UTL::TMU.GetTriggerEventDelay(StartPins);
        SetPropertyValueUnsignedM1D (TMU_GDT_PR_EVENT_SKIP, StartPins, eskip);
        UnsignedM1D eskipset(nsetpins, eskip[0]);
        SetPropertyValueUnsignedM1D (TMU_GDT_PR_EVENT_SKIP, pins, eskipset);
        dcout << "TMU_GDT_PR_EVENT_SKIP exists: " << eskip << "  " << eskipset << std::endl;
	} 
    else
        dcout << " TMU_GDT_PR_EVENT_SKIP doesnt exist!" << std::endl;
    
    if (PropertyExists(TMU_GDT_PR_TIME_DELAY))
	{
        FloatM1D tdelay = UTL::TMU.GetTriggerTimeDelay(StartPins);
        SetPropertyValueFloatM1D (TMU_GDT_PR_TIME_DELAY, StartPins, tdelay);
        FloatM1D tdelayset(nsetpins, tdelay[0]);
        SetPropertyValueFloatM1D (TMU_GDT_PR_TIME_DELAY, pins, tdelayset);
        dcout << "TMU_GDT_PR_TIME_DELAY exists: " << tdelay << "  " << tdelayset << std::endl;
	} 
    else
        dcout << " TMU_GDT_PR_TIME_DELAY doesnt exist!" << std::endl;
    
    if (PropertyExists (TMU_GDT_PR_SYNC_REF))
	{
        StringM1D sref = UTL::TMU.GetTriggerSyncRef(StartPins);
        dcout << "TMU_GDT_PR_SYNC_REF exists: " << sref << std::endl;
        SetPropertyValueStringM1D (TMU_GDT_PR_SYNC_REF, pins, sref);
	} 
    else
        dcout << " TMU_GDT_PR_SYNC_REF doesnt exist!" << std::endl;
    
    if (PropertyExists(TMU_GDT_PR_TRIGGER_MODE))
	{
        TMUTriggerModeM1D tmode = UTL::TMU.GetTriggerMode(StartPins);
        dcout << "TMU_GDT_PR_TRIGGER_MODE exists: " << tmode << std::endl;
        SetPropertyValueIntM1D (TMU_GDT_PR_TRIGGER_MODE, pins, tmode);
	} 
    else
        dcout << " TMU_GDT_PR_TRIGGER_MODE doesnt exist!" << std::endl;
    
    if (PropertyExists(TMU_GDT_PR_MEASURING_PULSE_COUNT))
	{
	}
    
    TMUMeasureTypeM1D measType = UTL::TMU.GetMeasurementType(StartPins);
    TMUTriggerTypeM1D TriggerType = UTL::TMU.GetTriggerType(StartPins);
    
    // Check if specific properties have new values for the given pin, then modify the data or the state of the related properties 
    // accordigly. If a property does not exist for the given pin  PropertyHasNewValue should return false.
    
    dcout << "Starting direct pins for start, stop, trigger :" << StartPins[0].GetName() << StopPins[0].GetName() << TrigPins[0].GetName() << std::endl;
    
    //################################################################################
    //	start path
    //################################################################################
    bool start_dir_sel = (is_fxtmp_pin(StartPins));

    //--------------------------------------------------------------------------------
    //  COMMON TO BOTH DIG AND DIRECT START
    //--------------------------------------------------------------------------------
    if (PropertyExists(TMU_GDT_PR_START_EDGE))
        {
        TMUEdgeTypeM1D tmpstedge = UTL::TMU.GetStartEdge(StartPins);
        TMUEdgeTypeM1D tmpstedgeset(nsetpins,tmpstedge[0]); 
        SetPropertyValueIntM1D (TMU_GDT_PR_START_EDGE, pins, tmpstedgeset);
        dcout << "TMU_GDT_PR_START_EDGE :" << tmpstedge << std::endl;
        }
    
    if (PropertyExists(TMU_GDT_PR_START_DIGITAL_SEL))
	{
        dcout << "TMU_GDT_PR_START_DIGITAL_SEL : " << !start_dir_sel << std::endl;   
        SetPropertyValueBoolS (TMU_GDT_PR_START_DIGITAL_SEL, 0, mySite, !start_dir_sel); 
	} 
    
    if (PropertyExists(TMU_GDT_PR_START_DIRECT_SEL))
	{
        dcout << "TMU_GDT_PR_START_DIRECT_SEL : " << start_dir_sel << std::endl;   
        SetPropertyValueBoolS (TMU_GDT_PR_START_DIRECT_SEL, 0, mySite, start_dir_sel); 
	}

    //--------------------------------------------------------------------------------
    //  IF DIGITAL START CHANNEL IS USED
    //--------------------------------------------------------------------------------
    if (!start_dir_sel)
        {
        if (PropertyExists(TMU_GDT_PR_START_DIGITAL_COMPARATOR))
            {
            TMUComparatorM1D tmpstcmp = UTL::TMU.GetStartComparator(StartPins);
            TMUComparatorM1D tmpstcmpset (nsetpins, tmpstcmp[0]);
            SetPropertyValueIntM1D (TMU_GDT_PR_START_DIGITAL_COMPARATOR, pins, tmpstcmpset); 
            dcout << "TMU_GDT_PR_START_DIGITAL_COMPARATOR :" << tmpstcmp << std::endl;
            }

        if (PropertyExists (TMU_GDT_PR_START_DIGITAL_PIN))
            SetPropertyValueStringM (TMU_GDT_PR_START_DIGITAL_PIN, pins[0], StartPins[0].GetName());

        if (PropertyExists (TMU_GDT_PR_START_DIRECT_PIN))
            SetPropertyValueStringM (TMU_GDT_PR_START_DIRECT_PIN, pins[0], " "); 
        }

    //--------------------------------------------------------------------------------
    //  IF DIRECT START CHANNEL IS USED
    //--------------------------------------------------------------------------------
    if (start_dir_sel)
        {
        if (PropertyExists (TMU_GDT_PR_START_DIGITAL_PIN))
            SetPropertyValueStringM (TMU_GDT_PR_START_DIGITAL_PIN, pins[0],  StringS(" "));

        if (PropertyExists (TMU_GDT_PR_START_DIRECT_PIN))
            SetPropertyValueStringM (TMU_GDT_PR_START_DIRECT_PIN, pins[0], StartPins[0].GetName()); 

        if (PropertyExists(TMU_GDT_PR_START_DIRECT_COMPARATOR))
            {
            TMUComparatorM1D tmpstcmp = UTL::TMU.GetStartComparator(StartPins);
            TMUComparatorM1D tmpstcmpset (nsetpins, tmpstcmp[0]);
            SetPropertyValueIntM1D (TMU_GDT_PR_START_DIRECT_COMPARATOR, pins, tmpstcmpset);
            dcout << "TMU_GDT_PR_START_DIRECT_COMPARATOR :" << tmpstcmp << std::endl;

            if (PropertyExists(TMU_GDT_PR_START_THRESHOLD ))
                {
                // Set the threshold and hysteresis based on comparator used.
                if ( tmpstcmp == TMU_CMP_HIGH  )  
                    {
                    FloatM1D tmpstthr = UTL::TMU.GetVoh(StartPins);
                    //SetPropertyValueFloatM1D (TMU_GDT_PR_START_THRESHOLD, StartPins, tmpstthr);
                    FloatM1D tmpstthrset(nsetpins, tmpstthr[0]);
                    SetPropertyValueFloatM1D (TMU_GDT_PR_START_THRESHOLD, pins, tmpstthrset);
                    dcout << "TMU_GDT_PR_START_THRESHOLD :" << tmpstthr << std::endl;
                    }
                else // has to be TMU_CMP_LOW
                    {
                    FloatM1D tmpstthr = UTL::TMU.GetVol(StartPins);
                    //SetPropertyValueFloatM1D (TMU_GDT_PR_START_THRESHOLD, StartPins, tmpstthr);
                    FloatM1D tmpstthrset(nsetpins, tmpstthr[0]);
                    SetPropertyValueFloatM1D (TMU_GDT_PR_START_THRESHOLD, pins, tmpstthrset);
                    dcout << "TMU_GDT_PR_START_THRESHOLD :" << tmpstthr << std::endl;
                    }
                }
            
            if (PropertyExists(TMU_GDT_PR_START_HYSTERESIS ))
                {
                // Set the hysteshold and hysteresis based on comparator used.
                if ( tmpstcmp == TMU_CMP_HIGH  )  
                    {
                    FloatM1D tmpsthyst = UTL::TMU.GetVohHysteresis(StartPins);
                    //SetPropertyValueFloatM1D (TMU_GDT_PR_START_HYSTERESIS, StartPins, tmpsthyst);
                    FloatM1D tmpsthystset(nsetpins, tmpsthyst[0]);
                    SetPropertyValueFloatM1D (TMU_GDT_PR_START_HYSTERESIS, pins, tmpsthystset);
                    dcout << "TMU_GDT_PR_START_HYSTERESIS :" << tmpsthyst << std::endl;
                    }
                else // has to be TMU_CMP_LOW
                    {
                    FloatM1D tmpsthyst = UTL::TMU.GetVolHysteresis(StartPins);
                    //SetPropertyValueFloatM1D (TMU_GDT_PR_START_HYSTERESIS, StartPins, tmpsthyst);
                    FloatM1D tmpsthystset(nsetpins, tmpsthyst[0]);
                    SetPropertyValueFloatM1D (TMU_GDT_PR_START_HYSTERESIS, pins, tmpsthystset);
                    dcout << "TMU_GDT_PR_START_HYSTERESIS :" << tmpsthyst << std::endl;
                    }
                }
            }

        if (PropertyExists(TMU_GDT_PR_START_FILTER_TYPE))
            {
            TMUFilterTypeM1D  tmpstfilter = UTL::TMU.GetFilterType(StartPins);
            //SetPropertyValueIntM1D (TMU_GDT_PR_START_FILTER_TYPE, StartPins, tmpstfilter);
            TMUFilterTypeM1D  tmpstfilterset (nsetpins, tmpstfilter[0]); 
            SetPropertyValueIntM1D (TMU_GDT_PR_START_FILTER_TYPE, pins, tmpstfilterset);
            dcout << "TMU_GDT_PR_START_FILTER_TYPE :" << tmpstfilter << std::endl;
            } 
        
        if (PropertyExists(TMU_GDT_PR_START_FILTER_FREQUENCY))
            { 
            FloatM1D tmpstffreq = UTL::TMU.GetFilterFrequency(StartPins);
            //SetPropertyValueFloatM1D (TMU_GDT_PR_START_FILTER_FREQUENCY, StartPins, tmpstffreq);
            FloatM1D tmpstffreqset(nsetpins, tmpstffreq[0]);
            SetPropertyValueFloatM1D (TMU_GDT_PR_START_FILTER_FREQUENCY, pins, tmpstffreqset);
            dcout << "TMU_GDT_PR_START_FILTER_FREQUENCY :" << tmpstffreq << std::endl;
            } 
        
        if (PropertyExists(TMU_GDT_PR_START_RANGE_MAX))
            { 
            FloatM1D tmpstrngmax = UTL::TMU.GetRangeMax(StartPins);
            //SetPropertyValueFloatM1D (TMU_GDT_PR_START_RANGE_MAX, StartPins, tmpstrngmax);
            FloatM1D tmpstrngmaxset(nsetpins, tmpstrngmax[0]);
            SetPropertyValueFloatM1D (TMU_GDT_PR_START_RANGE_MAX, pins, tmpstrngmaxset);
            dcout << "TMU_GDT_PR_START_RANGE_MAX :" << tmpstrngmax << std::endl;
            } 
        
        if (PropertyExists(TMU_GDT_PR_START_RANGE_MIN))
            { 
            FloatM1D tmpstrngmin = UTL::TMU.GetRangeMin(StartPins);
            //SetPropertyValueFloatM1D (TMU_GDT_PR_START_RANGE_MIN, StartPins, tmpstrngmin);
            FloatM1D tmpstrngminset(nsetpins, tmpstrngmin[0]);
            SetPropertyValueFloatM1D (TMU_GDT_PR_START_RANGE_MIN, pins, tmpstrngminset);
            dcout << "TMU_GDT_PR_START_RANGE_MIN :" << tmpstrngmin << std::endl;
            } 
        
        if (PropertyExists(TMU_GDT_PR_START_CONNECT_PATH))
            {
            TMUConnectPathM1D tmpstpath = UTL::TMU.GetConnectPath(StartPins);
            //SetPropertyValueIntM1D (TMU_GDT_PR_START_CONNECT_PATH, StartPins, tmpstpath);
            TMUConnectPathM1D tmpstpathset (nsetpins, tmpstpath[0]);
            SetPropertyValueIntM1D (TMU_GDT_PR_START_CONNECT_PATH, pins, tmpstpathset);
            dcout << "TMU_GDT_PR_START_CONNECT_PATH :" << tmpstpath << std::endl;
            } 
        }

    //################################################################################
    //  IF STOP CHANNEL IS BEING USED 
    //################################################################################
    if (StopPins != UTL_VOID)
        {
        bool stop_dir_sel = (is_fxtmp_pin(StopPins));

        //--------------------------------------------------------------------------------
        //  COMMON TO BOTH DIG AND DIRECT STOP
        //--------------------------------------------------------------------------------
        if (PropertyExists(TMU_GDT_PR_STOP_EDGE))
            {
            TMUEdgeTypeM1D tmpspedge = UTL::TMU.GetStopEdge(StopPins);
            TMUEdgeTypeM1D tmpspedgeset(nsetpins,tmpspedge[0]); 
            SetPropertyValueIntM1D (TMU_GDT_PR_STOP_EDGE, pins, tmpspedgeset);
            dcout << "TMU_GDT_PR_STOP_EDGE :" << tmpspedge << std::endl;
            }
    
        if (PropertyExists(TMU_GDT_PR_STOP_DIGITAL_SEL))
            {
            dcout << "TMU_GDT_PR_STOP_DIGITAL_SEL : " << !stop_dir_sel << std::endl;   
            SetPropertyValueBoolS (TMU_GDT_PR_STOP_DIGITAL_SEL, 0, mySite, !stop_dir_sel); 
            } 

        if (PropertyExists(TMU_GDT_PR_STOP_DIRECT_SEL))
            {
            dcout << "TMU_GDT_PR_STOP_DIRECT_SEL : " << stop_dir_sel << std::endl;   
            SetPropertyValueBoolS (TMU_GDT_PR_STOP_DIRECT_SEL, 0, mySite, stop_dir_sel); 
            }

        //--------------------------------------------------------------------------------
        //  IF DIGITAL STOP CHANNEL IS USED
        //--------------------------------------------------------------------------------
        if (!stop_dir_sel)
            {
            if (PropertyExists(TMU_GDT_PR_STOP_DIGITAL_COMPARATOR))
                {
                TMUComparatorM1D tmpspcmp = UTL::TMU.GetStopComparator(StopPins);
                TMUComparatorM1D tmpspcmpset (nsetpins, tmpspcmp[0]);
                SetPropertyValueIntM1D (TMU_GDT_PR_STOP_DIGITAL_COMPARATOR, pins, tmpspcmpset); 
                dcout << "TMU_GDT_PR_STOP_DIGITAL_COMPARATOR :" << tmpspcmp << std::endl;
                } 

            if (PropertyExists (TMU_GDT_PR_STOP_DIGITAL_PIN))
                SetPropertyValueStringM (TMU_GDT_PR_STOP_DIGITAL_PIN, pins[0], StopPins[0].GetName());

            if (PropertyExists (TMU_GDT_PR_STOP_DIRECT_PIN))
                SetPropertyValueStringM (TMU_GDT_PR_STOP_DIRECT_PIN, pins[0],StringS(" ")); 
            }
        
        
        //--------------------------------------------------------------------------------
        //  IF DIRECT STOP CHANNEL IS USED
        //--------------------------------------------------------------------------------
        if (stop_dir_sel)
            {
            if (PropertyExists (TMU_GDT_PR_STOP_DIGITAL_PIN))
                SetPropertyValueStringM (TMU_GDT_PR_STOP_DIGITAL_PIN, pins[0],  StringS(" "));
            
            if (PropertyExists (TMU_GDT_PR_STOP_DIRECT_PIN))
                SetPropertyValueStringM (TMU_GDT_PR_STOP_DIRECT_PIN, pins[0], StopPins[0].GetName()); 
            
            if (PropertyExists(TMU_GDT_PR_STOP_DIRECT_COMPARATOR))
                {
                TMUComparatorM1D tmpspcmp = UTL::TMU.GetStopComparator(StopPins);
                TMUComparatorM1D tmpspcmpset (nsetpins, tmpspcmp[0]);
                SetPropertyValueIntM1D (TMU_GDT_PR_STOP_DIRECT_COMPARATOR, pins, tmpspcmpset);
                dcout << "TMU_GDT_PR_STOP_DIRECT_COMPARATOR :" << tmpspcmp << std::endl;
                
                if (PropertyExists(TMU_GDT_PR_STOP_THRESHOLD ))
                    {
                    // Set the threshold and hysteresis based on comparator used.
                    if ( tmpspcmp == TMU_CMP_HIGH  )  
                        {
                        FloatM1D tmpspthr = UTL::TMU.GetVoh(StopPins);
                        //SetPropertyValueFloatM1D (TMU_GDT_PR_STOP_THRESHOLD, StopPins, tmpspthr);
                        FloatM1D tmpspthrset(nsetpins, tmpspthr[0]);
                        SetPropertyValueFloatM1D (TMU_GDT_PR_STOP_THRESHOLD, pins, tmpspthrset);
                        dcout << "TMU_GDT_PR_STOP_THRESHOLD :" << tmpspthr << std::endl;
                        }
                    else // has to be TMU_CMP_LOW
                        {
                        FloatM1D tmpspthr = UTL::TMU.GetVol(StopPins);
                        //SetPropertyValueFloatM1D (TMU_GDT_PR_STOP_THRESHOLD, StopPins, tmpspthr);
                        FloatM1D tmpspthrset(nsetpins, tmpspthr[0]);
                        SetPropertyValueFloatM1D (TMU_GDT_PR_STOP_THRESHOLD, pins, tmpspthrset);
                        dcout << "TMU_GDT_PR_STOP_THRESHOLD :" << tmpspthr << std::endl;
                        }
                    }
                if (PropertyExists(TMU_GDT_PR_STOP_HYSTERESIS))
                    {
                    // Set the hysteshold and hysteresis based on comparator used.
                    if ( tmpspcmp == TMU_CMP_HIGH  )  
                        {
                        FloatM1D tmpsphyst = UTL::TMU.GetVohHysteresis(StopPins);
                        //SetPropertyValueFloatM1D (TMU_GDT_PR_STOP_HYSTERESIS, StopPins, tmpsphyst);
                        FloatM1D tmpsphystset(nsetpins, tmpsphyst[0]);
                        SetPropertyValueFloatM1D (TMU_GDT_PR_STOP_HYSTERESIS, pins, tmpsphystset);
                        dcout << "TMU_GDT_PR_STOP_HYSTERESIS :" << tmpsphyst << std::endl;
                        }
                    else // has to be TMU_CMP_LOW
                        {
                        FloatM1D tmpsphyst = UTL::TMU.GetVolHysteresis(StopPins);
                        //SetPropertyValueFloatM1D (TMU_GDT_PR_STOP_HYSTERESIS, StopPins, tmpsphyst);
                        FloatM1D tmpsphystset(nsetpins, tmpsphyst[0]);
                        SetPropertyValueFloatM1D (TMU_GDT_PR_STOP_HYSTERESIS, pins, tmpsphystset);
                        dcout << "TMU_GDT_PR_STOP_HYSTERESIS :" << tmpsphyst << std::endl;
                        }
                    }
                }
    
            if (PropertyExists(TMU_GDT_PR_STOP_FILTER_TYPE))
                {
                TMUFilterTypeM1D  tmpspfilter = UTL::TMU.GetFilterType(StopPins);
                //SetPropertyValueIntM1D (TMU_GDT_PR_STOP_FILTER_TYPE, StopPins, tmpspfilter);
                TMUFilterTypeM1D  tmpspfilterset (nsetpins, tmpspfilter[0]); 
                SetPropertyValueIntM1D (TMU_GDT_PR_STOP_FILTER_TYPE, pins, tmpspfilterset);
                dcout << "TMU_GDT_PR_STOP_FILTER_TYPE :" << tmpspfilter << std::endl;
                } 
            
            if (PropertyExists(TMU_GDT_PR_STOP_FILTER_FREQUENCY))
                {
                FloatM1D tmpspffreq = UTL::TMU.GetFilterFrequency(StopPins);
                //SetPropertyValueFloatM1D (TMU_GDT_PR_STOP_FILTER_FREQUENCY, StopPins, tmpspffreq);
                FloatM1D tmpspffreqset(nsetpins, tmpspffreq[0]);
                SetPropertyValueFloatM1D (TMU_GDT_PR_STOP_FILTER_FREQUENCY, pins, tmpspffreqset);
                dcout << "TMU_GDT_PR_STOP_FILTER_FREQUENCY :" << tmpspffreq << std::endl;
                } 
            
            
            if (PropertyExists(TMU_GDT_PR_STOP_RANGE_MAX))
                { 
                FloatM1D tmpsprngmax = UTL::TMU.GetRangeMax(StopPins);
                //SetPropertyValueFloatM1D (TMU_GDT_PR_STOP_RANGE_MAX, StopPins, tmpsprngmax);
                FloatM1D tmpsprngmaxset(nsetpins, tmpsprngmax[0]);
                SetPropertyValueFloatM1D (TMU_GDT_PR_STOP_RANGE_MAX, pins, tmpsprngmaxset);
                dcout << "TMU_GDT_PR_STOP_RANGE_MAX :" << tmpsprngmax << std::endl;
                } 
            
            if (PropertyExists(TMU_GDT_PR_STOP_RANGE_MIN))
                {
                FloatM1D tmpsprngmin = UTL::TMU.GetRangeMin(StopPins);
                //SetPropertyValueFloatM1D (TMU_GDT_PR_STOP_RANGE_MIN, StopPins, tmpsprngmin);
                FloatM1D tmpsprngminset(nsetpins, tmpsprngmin[0]);
                SetPropertyValueFloatM1D (TMU_GDT_PR_STOP_RANGE_MIN, pins, tmpsprngminset);
                dcout << "TMU_GDT_PR_STOP_RANGE_MIN :" << tmpsprngmin << std::endl;
                } 
            
            
            if (PropertyExists(TMU_GDT_PR_STOP_CONNECT_PATH))
                { 
                TMUConnectPathM1D tmpsppath = UTL::TMU.GetConnectPath(StopPins);
                //SetPropertyValueIntM1D (TMU_GDT_PR_STOP_CONNECT_PATH, StopPins, tmpsppath);
                TMUConnectPathM1D tmpsppathset(nsetpins, tmpsppath[0]);
                SetPropertyValueIntM1D (TMU_GDT_PR_STOP_CONNECT_PATH, pins, tmpsppath);
                dcout << "TMU_GDT_PR_STOP_CONNECT_PATH :" << tmpsppath << std::endl;
                } 
            }
        }
    else   // No stop channel, clear pin names
        {
        if (PropertyExists (TMU_GDT_PR_STOP_DIGITAL_PIN))
            SetPropertyValueStringM (TMU_GDT_PR_STOP_DIGITAL_PIN, pins[0], StringS(" "));
        
        if (PropertyExists (TMU_GDT_PR_STOP_DIRECT_PIN))
            SetPropertyValueStringM (TMU_GDT_PR_STOP_DIRECT_PIN, pins[0], StringS(" ")); 
        }
    
    
    //################################################################################
    // trigger path
    //################################################################################
    bool trig_dir_sel = (is_fxtmp_pin(TrigPins));

    //--------------------------------------------------------------------------------
    //  COMMON TO BOTH DIG AND DIRECT TRIGGER
    //--------------------------------------------------------------------------------
    if (PropertyExists(TMU_GDT_PR_TRIGGER_EDGE))
        {
        TMUEdgeTypeM1D tmptrgedge = UTL::TMU.GetTriggerEdge(TrigPins);
        TMUEdgeTypeM1D tmptrgedgeset(nsetpins,tmptrgedge[0]); 
        SetPropertyValueIntM1D (TMU_GDT_PR_TRIGGER_EDGE, pins, tmptrgedgeset);
        dcout << "TMU_GDT_PR_TRIGGER_EDGE :" << tmptrgedge << std::endl;
        } 
    
    if (PropertyExists(TMU_GDT_PR_TRIGGER_DIGITAL_SEL))
	{
        dcout << "TMU_GDT_PR_TRIGGER_DIGITAL_SEL : " << !trig_dir_sel << std::endl;   
        SetPropertyValueBoolS (TMU_GDT_PR_TRIGGER_DIGITAL_SEL, 0, mySite, !trig_dir_sel); 
	} 
    
    if (PropertyExists(TMU_GDT_PR_TRIGGER_DIRECT_SEL))
	{
        dcout << "TMU_GDT_PR_TRIGGER_DIRECT_SEL : " << trig_dir_sel << std::endl;   
        SetPropertyValueBoolS (TMU_GDT_PR_TRIGGER_DIRECT_SEL, 0, mySite, trig_dir_sel); 
	}

    //--------------------------------------------------------------------------------
    //  IF DIGITAL TRIGGER CHANNEL IS USED
    //--------------------------------------------------------------------------------
    if (!trig_dir_sel)
        {
        if (PropertyExists (TMU_GDT_PR_TRIGGER_DIGITAL_PIN))
            SetPropertyValueStringM (TMU_GDT_PR_TRIGGER_DIGITAL_PIN, pins[0], TrigPins[0].GetName());

        if (PropertyExists (TMU_GDT_PR_TRIGGER_DIRECT_PIN))
            SetPropertyValueStringM (TMU_GDT_PR_TRIGGER_DIRECT_PIN, pins[0], StringS(" ")); 
        }

    //--------------------------------------------------------------------------------
    //  IF DIRECT TRIGGER CHANNEL IS USED
    //--------------------------------------------------------------------------------
    if (trig_dir_sel)
        {
        if (PropertyExists (TMU_GDT_PR_TRIGGER_DIGITAL_PIN))
            SetPropertyValueStringM (TMU_GDT_PR_TRIGGER_DIGITAL_PIN, pins[0],  StringS(" "));

        if (PropertyExists (TMU_GDT_PR_TRIGGER_DIRECT_PIN))
            SetPropertyValueStringM (TMU_GDT_PR_TRIGGER_DIRECT_PIN, pins[0], TrigPins[0].GetName()); 

        if (PropertyExists(TMU_GDT_PR_TRIGGER_FILTER_TYPE))
            {
            TMUFilterTypeM1D tmptrgfilter = UTL::TMU.GetFilterType(TrigPins);
            TMUFilterTypeM1D  tmptrgfilterset (nsetpins, tmptrgfilter[0]); 
            SetPropertyValueIntM1D (TMU_GDT_PR_TRIGGER_FILTER_TYPE, pins, tmptrgfilterset);
            dcout << "TMU_GDT_PR_TRIGGER_FILTER_TYPE :" << tmptrgfilter << std::endl;
            } 
    
        if (PropertyExists(TMU_GDT_PR_TRIGGER_FILTER_FREQUENCY))
            {
            FloatM1D tmptrgffreq = UTL::TMU.GetFilterFrequency(TrigPins);
            //SetPropertyValueFloatM1D (TMU_GDT_PR_TRIGGER_FILTER_FREQUENCY, TriggerPins, tmptrgffreq);
            FloatM1D tmptrgffreqset(nsetpins, tmptrgffreq[0]);
            SetPropertyValueFloatM1D (TMU_GDT_PR_TRIGGER_FILTER_FREQUENCY, pins, tmptrgffreqset);
            dcout << "TMU_GDT_PR_TRIGGER_FILTER_FREQUENCY :" << tmptrgffreq << std::endl;
            } 
        
        if (PropertyExists(TMU_GDT_PR_TRIGGER_RANGE_MAX))
            {
            FloatM1D tmptrgrngmax = UTL::TMU.GetRangeMax(TrigPins);
            //SetPropertyValueFloatM1D (TMU_GDT_PR_TRIGGER_RANGE_MAX, TriggerPins, tmptrgrngmax);
            FloatM1D tmptrgrngmaxset(nsetpins, tmptrgrngmax[0]);
            SetPropertyValueFloatM1D (TMU_GDT_PR_TRIGGER_RANGE_MAX, pins, tmptrgrngmaxset);
            dcout << "TMU_GDT_PR_TRIGGER_RANGE_MAX :" << tmptrgrngmax << std::endl;
            } 
        
        if (PropertyExists(TMU_GDT_PR_TRIGGER_RANGE_MIN))
            { 
            FloatM1D tmptrgrngmin = UTL::TMU.GetRangeMin(TrigPins);
            //SetPropertyValueFloatM1D (TMU_GDT_PR_TRIGGER_RANGE_MIN, TriggerPins, tmptrgrngmin);
            FloatM1D tmptrgrngminset(nsetpins, tmptrgrngmin[0]);
            SetPropertyValueFloatM1D (TMU_GDT_PR_TRIGGER_RANGE_MIN, pins, tmptrgrngminset);
            dcout << "TMU_GDT_PR_TRIGGER_RANGE_MIN :" << tmptrgrngmin << std::endl;
            } 
        
        
        if (PropertyExists(TMU_GDT_PR_TRIGGER_CONNECT_PATH))
            {
            TMUConnectPathM1D tmptrgpath = UTL::TMU.GetConnectPath(TrigPins);
            //SetPropertyValueIntM1D (TMU_GDT_PR_TRIGGER_CONNECT_PATH, TriggerPins, tmptrgpath);
            TMUConnectPathM1D tmptrgpathset (nsetpins, tmptrgpath[0]);
            SetPropertyValueIntM1D (TMU_GDT_PR_TRIGGER_CONNECT_PATH, pins, tmptrgpathset);
            dcout << "TMU_GDT_PR_TRIGGER_CONNECT_PATH :" << tmptrgpath << std::endl;
            }

        // trigger always defaults to VOH we need to use the trigger pin to get this information.
        if (PropertyExists(TMU_GDT_PR_TRIGGER_THRESHOLD))
            {
            FloatM1D tmptrgthr = UTL::TMU.GetVoh(TrigPins);
            //SetPropertyValueFloatM1D (TMU_GDT_PR_TRIGGER_THRESHOLD, TriggerPins, tmptrgthr);
            FloatM1D tmptrgthrset(nsetpins, tmptrgthr[0]);
            SetPropertyValueFloatM1D (TMU_GDT_PR_TRIGGER_THRESHOLD, pins, tmptrgthrset);
            dcout << "TMU_GDT_PR_TRIGGER_THRESHOLD :" << tmptrgthr << std::endl;
            } 
        
        if (PropertyExists(TMU_GDT_PR_TRIGGER_HYSTERESIS))
            {
            FloatM1D tmptrghyst = UTL::TMU.GetVohHysteresis(TrigPins);
            //SetPropertyValueFloatM1D (TMU_GDT_PR_TRIGGER_HYSTERESIS, TriggerPins, tmptrghyst);
            FloatM1D tmptrghystset(nsetpins, tmptrghyst[0]);
            SetPropertyValueFloatM1D (TMU_GDT_PR_TRIGGER_HYSTERESIS, pins, tmptrghystset);
            dcout << "TMU_GDT_PR_TRIGGER_HYSTERESIS :" << tmptrghyst << std::endl;
            } 
        } 
    
    dcout << "Exiting pins for start, stop, trigger :" << StartPins[0].GetName() << StopPins[0].GetName() << TrigPins[0].GetName() << std::endl;
    dcout << "Starting pins for start, stop, trigger :" << CurrentTmuTestPins[0].GetName() << CurrentTmuRefPins[0].GetName() << CurrentTmuTrigPins[0].GetName() << std::endl;
    }

//------------------------------------------------------------------------------------------------------------
//                                   Check Properties
//------------------------------------------------------------------------------------------------------------
// This method is called for one channel at a time.
// The purpose is to find properties which are related with the ones which are not applied yet and modify them 
// in the GDT. This method does not interact with the hardware.
//
void UTL_SYS_TMU_GDT_Instrument::CheckProperties (const PinM& pin)
    {   
    // Check if specific properties have new values for the given pin,
    // then modify the data or the state of the related properties 
    // accordingly. If a property does not exist for the given pin 
    // PropertyHasNewValue should return false.
    
    
#ifdef TMU_GDT_DEBUG
    printf("Inside CheckProperties \n");
#endif
    TMUMeasureTypeM measType = UTL::TMU.GetMeasurementType(pin);
    TMUTriggerTypeM TriggerType = UTL::TMU.GetTriggerType(pin);
    //CheckProperties is used for properties that depend on another proerty ie in a fxtmu if the digital is selected
    // we set the digital relay closed and open the direct path as well as setting all the corresponding properties
    // 
    }



//------------------------------------------------------------------------------------------------------------
//                                   Apply Properties
//------------------------------------------------------------------------------------------------------------
// This method is called for one channel at a time.
// The purpose is apply the new values to the hardware.  This will also be used for syntax generation, 
// hence the use of the macro.
//
void UTL_SYS_TMU_GDT_Instrument::ApplyProperties (const PinM& pin)
    {
    // For each instrument statement, check if all corresponding 
    // properties exist and if any of them have new values, call the 
    // statement.
#ifdef TMU_GDT_DEBUG
    printf("Inside ApplyProperties \n");
#endif
    
    // Let the driver know not to update the ref and trig pins
    CurrentTmuPinsFromGDT = true;
    
    //Pins specific API will require us to figure out which pins are start stop and trigger and pass the corresponding pin to the API
    
    // Here we need to get the TestPins, Reference Pins and Trigger pins so we can update the corresponding properties.
    //retrieve start stop and trig for current pin
    //PinM StartPin, StopPin, TrigPin;
    //GetAssociatedPins(pin, StartPin, StopPin, TrigPin);
    // 
    // 
    bool pinFound = false;
    int pinIdx = 0;
    SiteIter siter = ActiveSites.Begin();
    SITE mySite = *siter;
    
    bool tmpshared = true;
    PinML StopPins;
    PinML StartPins;
    if (tmpshared)
        {
        StopPins = CurrentTmuTestPins;
        if(StopPins.GetNumPins() <= 0 ) StopPins = PinML(pin);
        StartPins = CurrentTmuRefPins;
        if(StartPins.GetNumPins() <= 0 ) StartPins = PinML(pin);
        }
    else
        {
        StopPins = PinML(pin);
        StartPins = PinML(pin);
        }
    
    PinML TrigPins = CurrentTmuTrigPins; 
    if(TrigPins.GetNumPins() <= 0 ) TrigPins = PinML(pin);
    
    pinFound = FindIndexOfPin( pin, StartPins, StopPins, TrigPins, mySite, pinIdx);
    
    /* 
       #define		UTL_GDT_SYNTAX0( func ) 				func(  )
       #define		UTL_GDT_SYNTAX1( func, a ) 				func( a )
       #define		UTL_GDT_SYNTAX2( func, a, b ) 			func( a, b )
       #define		UTL_GDT_SYNTAX3( func, a, b, c ) 		func( a, b, c )
       #define		UTL_GDT_SYNTAX4( func, a, b, c, d ) 	func( a, b, c, d )
       #define		UTL_GDT_SYNTAX5( func, a, b, c, d, e ) 	func( a, b, c, d, e )
    */
    
    
    //----------------------------------------------------------------------
    //----------------------------------------------------------------------
    
    // we need to get the comparator so when we go to set the threshold or hysteresis we know which api to call VOL or VOH.
    // TMUComparatorM1D  StartComparator = UTL::TMU.GetStartComparator(StartPins);
    // TMUComparatorM1D  StopComparator = UTL::TMU.GetStopComparator(StopPins);
    // TMUMeasureModeM1D measurementMode = UTL::TMU.GetMeasureMode(StartPins);
    
    TMUMeasureModeM measurementMode = UTL_VOID;
    if (PropertyExists(TMU_GDT_PR_MEASURE_MODE ) )
        measurementMode = (UTL::TMU_MEASURE_MODE)GetPropertyValueIntS (TMU_GDT_PR_MEASURE_MODE, pin);
    
    bool isDirectStartPin = true;
    bool isDirectStopPin  = true;
    bool isDirectTrigPin  = true;
    
    TMUComparatorM  StartComparator; 
    TMUComparatorM  StopComparator; 
    
    if (PropertyExists(TMU_GDT_PR_START_DIGITAL_COMPARATOR ))
        {
        isDirectStartPin  = false;
        StartComparator  = (UTL::TMU_COMPARATOR)GetPropertyValueIntS (TMU_GDT_PR_START_DIGITAL_COMPARATOR, pin);
        }
    
    if (PropertyExists(TMU_GDT_PR_START_DIRECT_COMPARATOR))
        {
        isDirectStartPin  = true;
        StartComparator  = (UTL::TMU_COMPARATOR)GetPropertyValueIntS (TMU_GDT_PR_START_DIRECT_COMPARATOR, pin);
        }
    
    if (PropertyExists(TMU_GDT_PR_STOP_DIGITAL_COMPARATOR ))
        {
        isDirectStopPin  = false;
        StopComparator  = (UTL::TMU_COMPARATOR)GetPropertyValueIntS (TMU_GDT_PR_STOP_DIGITAL_COMPARATOR, pin);
        }
    
    if (PropertyExists(TMU_GDT_PR_STOP_DIRECT_COMPARATOR))
        {
        isDirectStopPin  = true;
        StopComparator  = (UTL::TMU_COMPARATOR)GetPropertyValueIntS (TMU_GDT_PR_STOP_DIRECT_COMPARATOR, pin);
        }
    
    
    
    
    //   if (PropertyExists(TMU_GDT_PR_STOP_DIGITAL_COMPARATOR ) || PropertyExists(TMU_GDT_PR_STOP_DIRECT_COMPARATOR))
    //   {
    // 	  if(isDirectStartPin) StartComparator = (UTL::TMU_COMPARATOR)GetPropertyValueIntS (TMU_GDT_PR_START_DIRECT_COMPARATOR, pin);
    // 	  else StartComparator = (UTL::TMU_COMPARATOR)GetPropertyValueIntS (TMU_GDT_PR_START_DIGITAL_COMPARATOR, pin);
    // 	  if(isDirectStopPin) StopComparator  = (UTL::TMU_COMPARATOR)GetPropertyValueIntS (TMU_GDT_PR_STOP_DIRECT_COMPARATOR, pin);
    // 	  else StopComparator  = (UTL::TMU_COMPARATOR)GetPropertyValueIntS (TMU_GDT_PR_STOP_DIGITAL_COMPARATOR, pin);
    //   }
    
    // 
    // 
    // The following is based on pin type.  
    // 
    // TMU_GDT_PR_STOP_DIGITAL_SEL, TMU_GDT_PR_STOP_DIRECT_SEL
    // TMU_GDT_PR_STOP_DIGITAL_PIN, TMU_GDT_PR_STOP_DIRECT_PIN
    // /*
    //there has got to be an easier way to do this!!
    /*
      PinML temp_ml = UTL_GetPinMLFromPgid((*testpiter).GetPgid());		// returns a system built pin group for the PinM
      if (temp_ml.Valid() && (temp.GetNumPins() > 0)) {
      StringS pname = temp_ml[0].GetName();
      }
    */
        
    
    if ( PropertyExists (TMU_GDT_PR_MEASURE_MODE) )
        {
        if ( PropertyHasNewValue (TMU_GDT_PR_MEASURE_MODE, pin) )
            {
            IntS	measureMode =	GetPropertyValueIntS (TMU_GDT_PR_MEASURE_MODE, pin);
#ifdef TMU_GDT_DEBUG_APPLY
            printf ( "\t  Measure Type : %d \n", measureMode.GetScalarValue() );
#endif
            
            UTL_GDT_SYNTAX2 (UTL::TMU.SetMeasureMode, pin, (UTL::TMU_MEASURE_MODE)GetPropertyValueIntS (TMU_GDT_PR_MEASURE_MODE, pin) );
            }
        }
    
    
    //--------------------
    //	start path
    //--------------------
    if(isDirectStartPin) //we need to check to see if there is a digital pin vs direct, if its digital we do not set these properties
        {
        if ( PropertyExists (TMU_GDT_PR_START_RANGE_MAX) && PropertyExists (TMU_GDT_PR_START_RANGE_MIN) )
            {
            if ( PropertyHasNewValue (TMU_GDT_PR_START_RANGE_MAX, pin) ||PropertyHasNewValue (TMU_GDT_PR_START_RANGE_MIN, pin) )
                {
                IntS	measureMode =	GetPropertyValueIntS (TMU_GDT_PR_MEASURE_MODE, pin);
                FloatM maxRange = GetPropertyValueFloatS(TMU_GDT_PR_START_RANGE_MAX , pin);
                FloatM minRange = GetPropertyValueFloatS(TMU_GDT_PR_START_RANGE_MIN , pin);
#ifdef TMU_GDT_DEBUG_APPLY
                printf ( "\t  Max Range = %7.3f, Min Range =   %7.3f Measure Type : %d \n", maxRange.GetScalarValue(), minRange.GetScalarValue(), measureMode.GetScalarValue() );
#endif
                
                UTL_GDT_SYNTAX4 (UTL::TMU.SetRange, StartPins, maxRange, minRange, (UTL::TMU_MEASURE_MODE)GetPropertyValueIntS (TMU_GDT_PR_MEASURE_MODE, pin) );
                }
            }
        
        
        //----------    TMU_GDT_PR_START_THRESHOLD TMU_GDT_PR_START_HYSTERESIS 
        if ( PropertyExists (TMU_GDT_PR_START_THRESHOLD)  && PropertyExists (TMU_GDT_PR_START_HYSTERESIS) )
            {
            if ( PropertyHasNewValue (TMU_GDT_PR_START_HYSTERESIS, pin) || PropertyHasNewValue (TMU_GDT_PR_START_THRESHOLD, pin) )
                {
                FloatM thres = GetPropertyValueFloatS(TMU_GDT_PR_START_THRESHOLD, pin);
                FloatM hyst  = GetPropertyValueFloatS(TMU_GDT_PR_START_HYSTERESIS, pin);
#ifdef TMU_GDT_DEBUG_APPLY
                printf ( "\t   Thres = %7.3f,  Hyst = %7.3f \n", thres.GetScalarValue(), hyst.GetScalarValue());
#endif
                if(TMU_MEASURE_VOLTAGE == measurementMode.GetScalarValue())
                    {
                    if( TMU_CMP_HIGH == StartComparator.GetScalarValue())UTL_GDT_SYNTAX3 (UTL::TMU.SetVoh, StartPins, thres, hyst);
                    else UTL_GDT_SYNTAX3 (UTL::TMU.SetVol, StartPins, thres, hyst);
                    }
                /* //hyst not supported for current
                   else if(TMU_MEASURE_CURRENT == measurementMode.GetScalarValue())
                   {
                   if( TMU_CMP_HIGH == StartComparator.GetScalarValue() )UTL_GDT_SYNTAX3 (UTL::TMU.SetIoh, StartPins, thres, hyst);
                   else UTL_GDT_SYNTAX3 (UTL::TMU.SetIol, StartPins, thres, hyst);
                   }
                */
                }
            }
        //--------    TMU_GDT_PR_START_THRESHOLD 
        else if (PropertyExists (TMU_GDT_PR_START_THRESHOLD)) //VIS16 has threshold but not hystersis
            {
            if ( PropertyHasNewValue (TMU_GDT_PR_START_THRESHOLD, pin) )
                {
                FloatM thres = GetPropertyValueFloatS(TMU_GDT_PR_START_THRESHOLD, pin);
#ifdef TMU_GDT_DEBUG_APPLY
                printf ( "\t    Thres = %7.3f \n", thres.GetScalarValue() );
#endif
                if(TMU_MEASURE_VOLTAGE == measurementMode.GetScalarValue())
                    {
                    if( TMU_CMP_HIGH == StartComparator.GetScalarValue() )UTL_GDT_SYNTAX2 (UTL::TMU.SetVoh, StartPins, thres);
                    else UTL_GDT_SYNTAX2 (UTL::TMU.SetVol, StartPins, thres);
                    }
                else if(TMU_MEASURE_CURRENT == measurementMode.GetScalarValue())
                    {
                    if( TMU_CMP_HIGH == StartComparator.GetScalarValue() )UTL_GDT_SYNTAX2 (UTL::TMU.SetIoh, StartPins, thres);
                    else UTL_GDT_SYNTAX2 (UTL::TMU.SetIol, StartPins, thres);
                    }
                }
            }
        
        //--------    TMU_GDT_PR_START_CONNECT_PATH  
        if ( PropertyExists (TMU_GDT_PR_START_CONNECT_PATH))
            {
            if ( PropertyHasNewValue (TMU_GDT_PR_START_CONNECT_PATH, pin) )
                {
                IntS connectPath = GetPropertyValueIntS(TMU_GDT_PR_START_CONNECT_PATH, pin);
#ifdef TMU_GDT_DEBUG_APPLY
                printf ( "\t   Connect Path = %d,  \n", connectPath.GetScalarValue());
#endif
                UTL_GDT_SYNTAX2 (UTL::TMU.Connect, StartPins, (UTL::TMU_CONNECT_PATH)GetPropertyValueIntS(TMU_GDT_PR_START_CONNECT_PATH, pin) );
                }
            }
        
        
        //--------    TMU_GDT_PR_START_FILTER_TYPE   TMU_GDT_PR_START_FILTER_FREQUENCY 
        
        //--------    TMU_GDT_PR_START_CONNECT_PATH  
        if ( PropertyExists (TMU_GDT_PR_START_FILTER_TYPE) && PropertyExists (TMU_GDT_PR_START_FILTER_FREQUENCY) )
            {
            if ( PropertyHasNewValue (TMU_GDT_PR_START_FILTER_TYPE, pin) || PropertyHasNewValue (TMU_GDT_PR_START_FILTER_FREQUENCY, pin) )
                {
                IntS filterType = GetPropertyValueIntS(TMU_GDT_PR_START_FILTER_TYPE, pin);
                FloatM freq     = GetPropertyValueFloatS(TMU_GDT_PR_START_FILTER_FREQUENCY, pin);
#ifdef TMU_GDT_DEBUG_APPLY
                printf ( "\t   filterType = %d,  freq \n", filterType.GetScalarValue(), freq.GetScalarValue());
#endif
                UTL_GDT_SYNTAX3 (UTL::TMU.SetFilter, StartPins, (UTL::TMU_FILTER_TYPE)GetPropertyValueIntS(TMU_GDT_PR_START_FILTER_TYPE, pin), freq );
                }
            }
        }//check for if direct pin
    
    
    
    //----------------------------------------
    //	stop path
    //----------------------------------------
    if(isDirectStopPin) //we need to check to see if there is a digital pin vs direct, if its digital we do not set these properties
        {
  	if ( PropertyExists (TMU_GDT_PR_STOP_RANGE_MAX) && PropertyExists (TMU_GDT_PR_STOP_RANGE_MIN) )
            {
            if ( PropertyHasNewValue (TMU_GDT_PR_STOP_RANGE_MAX, pin) ||PropertyHasNewValue (TMU_GDT_PR_STOP_RANGE_MIN, pin) )
  		{
                
                IntS	measureMode =	GetPropertyValueIntS (TMU_GDT_PR_MEASURE_MODE, pin);
                FloatM maxRange = GetPropertyValueFloatS(TMU_GDT_PR_STOP_RANGE_MAX , pin);
                FloatM minRange = GetPropertyValueFloatS(TMU_GDT_PR_STOP_RANGE_MIN , pin);
#ifdef TMU_GDT_DEBUG_APPLY
                printf ( "\t  Max Range = %7.3f, Min Range =   %7.3f Measure Type : %d", maxRange.GetScalarValue(), minRange.GetScalarValue(), measureMode.GetScalarValue() );
#endif
                
                UTL_GDT_SYNTAX4 (UTL::TMU.SetRange, StopPins, maxRange, minRange,  (UTL::TMU_MEASURE_MODE)GetPropertyValueIntS (TMU_GDT_PR_MEASURE_MODE, pin) );
  		}
            }
        
        //--------    TMU_GDT_PR_STOP_THRESHOLD TMU_GDT_PR_STOP_HYSTERESIS 
        if ( PropertyExists (TMU_GDT_PR_STOP_THRESHOLD)  && PropertyExists (TMU_GDT_PR_STOP_HYSTERESIS) )
            {
            if ( PropertyHasNewValue (TMU_GDT_PR_STOP_HYSTERESIS, pin) || PropertyHasNewValue (TMU_GDT_PR_STOP_THRESHOLD, pin) )
                {
                FloatM thres = GetPropertyValueFloatS(TMU_GDT_PR_STOP_THRESHOLD, pin);
                FloatM hyst  = GetPropertyValueFloatS(TMU_GDT_PR_STOP_HYSTERESIS, pin);
#ifdef TMU_GDT_DEBUG_APPLY
                printf ( "\t   Thres = %7.3f,  Hyst = %7.3f \n", thres.GetScalarValue(), hyst.GetScalarValue());
#endif
                if(TMU_MEASURE_VOLTAGE == measurementMode.GetScalarValue())
                    {
                    if( TMU_CMP_HIGH == StopComparator.GetScalarValue() )UTL_GDT_SYNTAX3 (UTL::TMU.SetVoh, StopPins, thres, hyst);
                    else UTL_GDT_SYNTAX3 (UTL::TMU.SetVol, StopPins, thres, hyst);
                    }
                /*hyst not supported for current
                  else if(TMU_MEASURE_CURRENT == measurementMode.GetScalarValue())
                  {
                  if( TMU_CMP_HIGH == StopComparator.GetScalarValue() )UTL_GDT_SYNTAX3 (UTL::TMU.SetIoh, StopPins, thres, hyst);
                  else UTL_GDT_SYNTAX3 (UTL::TMU.SetIol, StopPins, thres, hyst);
                  }
                */
                }
            }
        //--------    TMU_GDT_PR_STOP_THRESHOLD 
  	else if (PropertyExists (TMU_GDT_PR_STOP_THRESHOLD)) //VIS16 has threshold but not hystersis
            {
            if ( PropertyHasNewValue (TMU_GDT_PR_STOP_THRESHOLD, pin) )
  		{
                FloatM thres = GetPropertyValueFloatS(TMU_GDT_PR_STOP_THRESHOLD, pin);
#ifdef TMU_GDT_DEBUG_APPLY
                printf ( "\t    Thres = %7.3f \n", thres.GetScalarValue() );
#endif
                if(TMU_MEASURE_VOLTAGE == measurementMode.GetScalarValue())
                    {
                    if( TMU_CMP_HIGH == StopComparator.GetScalarValue() )UTL_GDT_SYNTAX2 (UTL::TMU.SetVoh, StopPins, thres);
                    else UTL_GDT_SYNTAX2 (UTL::TMU.SetVol, StopPins, thres);
                    }
                else if(TMU_MEASURE_CURRENT == measurementMode.GetScalarValue())
                    {
                    if( TMU_CMP_HIGH == StopComparator.GetScalarValue() )UTL_GDT_SYNTAX2 (UTL::TMU.SetIoh, StopPins, thres);
                    else UTL_GDT_SYNTAX2 (UTL::TMU.SetIol, StopPins, thres);
                    }
                
  		}
            }
        
        //--------    TMU_GDT_PR_STOP_CONNECT_PATH  
        if ( PropertyExists (TMU_GDT_PR_STOP_CONNECT_PATH))
            {
            if ( PropertyHasNewValue (TMU_GDT_PR_STOP_CONNECT_PATH, pin) )
                {
                IntS connectPath = GetPropertyValueIntS(TMU_GDT_PR_STOP_CONNECT_PATH, pin);
#ifdef TMU_GDT_DEBUG_APPLY
                printf ( "\t   Connect Path = %d,  \n", connectPath.GetScalarValue());
#endif
                UTL_GDT_SYNTAX2 (UTL::TMU.Connect, StopPins, (UTL::TMU_CONNECT_PATH)GetPropertyValueIntS(TMU_GDT_PR_STOP_CONNECT_PATH, pin) );
                }
            }
        
        
        //--------    TMU_GDT_PR_STOP_FILTER_TYPE   TMU_GDT_PR_STOP_FILTER_FREQUENCY 
        if ( PropertyExists (TMU_GDT_PR_STOP_FILTER_TYPE) && PropertyExists (TMU_GDT_PR_STOP_FILTER_FREQUENCY) )
            {
            if ( PropertyHasNewValue (TMU_GDT_PR_STOP_FILTER_TYPE, pin) || PropertyHasNewValue (TMU_GDT_PR_STOP_FILTER_FREQUENCY, pin) )
                {
                IntS filterType = GetPropertyValueIntS(TMU_GDT_PR_STOP_FILTER_TYPE, pin);
                FloatM freq     = GetPropertyValueFloatS(TMU_GDT_PR_STOP_FILTER_FREQUENCY, pin);
#ifdef TMU_GDT_DEBUG_APPLY
                printf ( "\t   filterType = %d,  freq \n", filterType.GetScalarValue(), freq.GetScalarValue());
#endif
                UTL_GDT_SYNTAX3 (UTL::TMU.SetFilter, StopPins, (UTL::TMU_FILTER_TYPE)GetPropertyValueIntS(TMU_GDT_PR_STOP_FILTER_TYPE, pin), freq );
                }
            }
        }//if direct pin
    
    
    //----------------------------------------
    //	trig path
    //----------------------------------------
    
    if(isDirectTrigPin)
	{
        if ( PropertyExists (TMU_GDT_PR_TRIGGER_RANGE_MAX) && PropertyExists (TMU_GDT_PR_TRIGGER_RANGE_MIN) )
            {
            if ( PropertyHasNewValue (TMU_GDT_PR_TRIGGER_RANGE_MAX, pin) ||PropertyHasNewValue (TMU_GDT_PR_TRIGGER_RANGE_MIN, pin) )
                {
                
                IntS   measureMode = GetPropertyValueIntS (TMU_GDT_PR_MEASURE_MODE, pin);
                FloatM maxRange    = GetPropertyValueFloatS(TMU_GDT_PR_TRIGGER_RANGE_MAX , pin);
                FloatM minRange    = GetPropertyValueFloatS(TMU_GDT_PR_TRIGGER_RANGE_MIN , pin);
#ifdef TMU_GDT_DEBUG_APPLY
                printf ( "\t  Max Range = %7.3f, Min Range =   %7.3f Measure Type : %d", maxRange.GetScalarValue(), minRange.GetScalarValue(), measureMode.GetScalarValue() );
#endif
                
                UTL_GDT_SYNTAX4 (UTL::TMU.SetRange, TrigPins, maxRange, minRange,  (UTL::TMU_MEASURE_MODE)GetPropertyValueIntS (TMU_GDT_PR_MEASURE_MODE, pin) );
                }
            }
        
        
        // we need to get the comparator so when we go to set the threshold or hysteresis we know which api to call VOL or VOH.
        
        //--------    TMU_GDT_PR_TRIGGER_THRESHOLD TMU_GDT_PR_TRIGGER_HYSTERESIS 
        if ( PropertyExists (TMU_GDT_PR_TRIGGER_THRESHOLD)  && PropertyExists (TMU_GDT_PR_TRIGGER_HYSTERESIS) )
            {
            if ( PropertyHasNewValue (TMU_GDT_PR_TRIGGER_HYSTERESIS, pin) || PropertyHasNewValue (TMU_GDT_PR_TRIGGER_THRESHOLD, pin) )
                {
                FloatM thres = GetPropertyValueFloatS(TMU_GDT_PR_TRIGGER_THRESHOLD, pin);
                FloatM hyst  = GetPropertyValueFloatS(TMU_GDT_PR_TRIGGER_HYSTERESIS, pin);
#ifdef TMU_GDT_DEBUG_APPLY
                printf ( "\t   Thres = %7.3f,  Hyst = %7.3f \n", thres.GetScalarValue(), hyst.GetScalarValue());
#endif
                if( PropertyExists (TMU_GDT_PR_TRIGGER_HYSTERESIS)) UTL_GDT_SYNTAX3 (UTL::TMU.SetVtrig, TrigPins, thres, hyst);
                else UTL_GDT_SYNTAX2 (UTL::TMU.SetVtrig, TrigPins, thres);
                
                }
            }
        //--------    TMU_GDT_PR_TRIGGER_THRESHOLD 
        else if (PropertyExists (TMU_GDT_PR_TRIGGER_THRESHOLD)) //VIS16 has threshold but not hystersis
            {
            if ( PropertyHasNewValue (TMU_GDT_PR_TRIGGER_THRESHOLD, pin) )
                {
                FloatM thres = GetPropertyValueFloatS(TMU_GDT_PR_TRIGGER_THRESHOLD, pin);
#ifdef TMU_GDT_DEBUG_APPLY
                printf ( "\t    Thres = %7.3f \n", thres.GetScalarValue() );
#endif
                UTL_GDT_SYNTAX2 (UTL::TMU.SetVtrig, TrigPins, thres);
                }
            }
        
        //--------    TMU_GDT_PR_TRIGGER_CONNECT_PATH  
        if ( PropertyExists (TMU_GDT_PR_TRIGGER_CONNECT_PATH))
            {
            if ( PropertyHasNewValue (TMU_GDT_PR_TRIGGER_CONNECT_PATH, pin) )
                {
                IntS connectPath = GetPropertyValueIntS(TMU_GDT_PR_TRIGGER_CONNECT_PATH, pin);
#ifdef TMU_GDT_DEBUG_APPLY
                printf ( "\t   Connect Path = %d,  \n", connectPath.GetScalarValue());
#endif
                UTL_GDT_SYNTAX2 (UTL::TMU.Connect, TrigPins, (UTL::TMU_CONNECT_PATH)GetPropertyValueIntS(TMU_GDT_PR_TRIGGER_CONNECT_PATH, pin) );
                }
            }
        
        
        //--------    TMU_GDT_PR_TRIGGER_FILTER_TYPE   TMU_GDT_PR_TRIGGER_FILTER_FREQUENCY 
        
        //--------    TMU_GDT_PR_TRIGGER_CONNECT_PATH  
        if ( PropertyExists (TMU_GDT_PR_TRIGGER_FILTER_TYPE) && PropertyExists (TMU_GDT_PR_TRIGGER_FILTER_FREQUENCY) )
            {
            if ( PropertyHasNewValue (TMU_GDT_PR_TRIGGER_FILTER_TYPE, pin) || PropertyHasNewValue (TMU_GDT_PR_TRIGGER_FILTER_FREQUENCY, pin) )
                {
                IntS filterType = GetPropertyValueIntS(TMU_GDT_PR_TRIGGER_FILTER_TYPE, pin);
                FloatM freq     = GetPropertyValueFloatS(TMU_GDT_PR_TRIGGER_FILTER_FREQUENCY, pin);
#ifdef TMU_GDT_DEBUG_APPLY
                printf ( "\t   filterType = %d,  freq \n", filterType.GetScalarValue(), freq.GetScalarValue());
#endif
                UTL_GDT_SYNTAX3 (UTL::TMU.SetFilter, TrigPins, (UTL::TMU_FILTER_TYPE)GetPropertyValueIntS(TMU_GDT_PR_TRIGGER_FILTER_TYPE, pin), freq );
                }
            }
        
	}//if direct pin
    
    //
    // if the trigger type changes to sync ref we need to update and call the setTrigger with sync ref
    //
    
    if ( PropertyExists (TMU_GDT_PR_TRIGGER_TYPE) )
	{
        if( PropertyExists (TMU_GDT_PR_SYNC_REF))
            {
            if ( PropertyHasNewValue (TMU_GDT_PR_TRIGGER_TYPE, pin) ||  PropertyHasNewValue (TMU_GDT_PR_SYNC_REF, pin)) // TMU_GDT_PR_SYNC_REF  
                {
                if( TMU_TRIGGER_ON_SYNCREF   == (UTL::TMU_TRIGGER_TYPE)GetPropertyValueIntS (TMU_GDT_PR_TRIGGER_TYPE, pin))
                    
                    StringS	syncRef = GetPropertyValueStringS (TMU_GDT_PR_SYNC_REF, pin);
#ifdef TMU_GDT_DEBUG_APPLY
                //std::cout << "\t\tSyncRef : " << syncRef << "\n";
#endif
                UTL_GDT_SYNTAX3 (UTL::TMU.SetTrigger,  TrigPins, (UTL::TMU_TRIGGER_TYPE)GetPropertyValueIntS (TMU_GDT_PR_TRIGGER_TYPE, pin),  GetPropertyValueStringS (TMU_GDT_PR_SYNC_REF, pin) );
                }
            }
        if( PropertyExists (TMU_GDT_PR_TRIGGER_EDGE))
            {
            if ( PropertyHasNewValue (TMU_GDT_PR_TRIGGER_TYPE, pin) || PropertyHasNewValue (TMU_GDT_PR_TRIGGER_EDGE, pin) )
                {
#ifdef TMU_GDT_DEBUG_APPLY
                IntS	trigType =	GetPropertyValueIntS (TMU_GDT_PR_TRIGGER_TYPE, pin);
                IntS	triggerEdge =	GetPropertyValueIntS (TMU_GDT_PR_TRIGGER_EDGE, pin);
                printf ( "\t  trigType  : %d  triggerEdge : %d \n", trigType.GetScalarValue(), triggerEdge.GetScalarValue() );
#endif
                
                UTL_GDT_SYNTAX4 (UTL::TMU.SetTrigger,  pin, TrigPins, (UTL::TMU_TRIGGER_TYPE)GetPropertyValueIntS (TMU_GDT_PR_TRIGGER_TYPE, pin) ,  (UTL::TMU_EDGE_TYPE)GetPropertyValueIntS (TMU_GDT_PR_TRIGGER_EDGE, pin) );
                }
            }
        /*  //I dont think I need this
            if ( PropertyHasNewValue (TMU_GDT_PR_TRIGGER_TYPE, pin)  )
            {
            #ifdef TMU_GDT_DEBUG_APPLY
            IntS	trigType =	GetPropertyValueIntS (TMU_GDT_PR_TRIGGER_TYPE, pin);
            printf ( "\t  trigType  : %d   \n", trigType.GetScalarValue());
            #endif
            
            UTL_GDT_SYNTAX3 (UTL::TMU.SetTrigger,  pin, TrigPins, (UTL::TMU_TRIGGER_TYPE)GetPropertyValueIntS (TMU_GDT_PR_TRIGGER_TYPE, pin)  );
            }
        */
	}
    
    
    if ( PropertyExists (TMU_GDT_PR_TIME_DELAY) )
	{
        if ( PropertyHasNewValue (TMU_GDT_PR_TIME_DELAY, pin) )
            {
            
#ifdef TMU_GDT_DEBUG_APPLY
            FloatM	TimeDelay =	GetPropertyValueFloatS (TMU_GDT_PR_TIME_DELAY, pin);
            
            printf ( "\t  TimeDelay  : %f  \n", TimeDelay.GetScalarValue() );
#endif
            
            UTL_GDT_SYNTAX2 (UTL::TMU.SetTriggerTimeDelay, TrigPins, GetPropertyValueFloatS (TMU_GDT_PR_TIME_DELAY, pin) );
            }
	}
    
    
    if ( PropertyExists (TMU_GDT_PR_EVENT_SKIP) )
	{
        if ( PropertyHasNewValue (TMU_GDT_PR_EVENT_SKIP, pin) )
            {
            
#ifdef TMU_GDT_DEBUG_APPLY
            IntM	eventSkip =	GetPropertyValueUnsignedS (TMU_GDT_PR_EVENT_SKIP, pin);
            
            printf ( "\t  eventSkip  : %d  \n", eventSkip.GetScalarValue() );
#endif
            UTL_GDT_SYNTAX2 (UTL::TMU.SetTriggerEventDelay, TrigPins, GetPropertyValueIntS (TMU_GDT_PR_EVENT_SKIP, pin) );
            }
	}
    
    
    
    //----------------------------------------
    //	Measurement level
    //----------------------------------------
    
    TMUMeasureTypeS 	measurementType 	= UTL_VOID; 
    UnsignedM		samples 		= UTL_VOID;
    TMUMuxModeS		muxMode 		= UTL_VOID;
    TMUDigitizeModeS      digitizeMode 		= UTL_VOID;
    UnsignedM		prescaler 		= UTL_VOID;
    UnsignedS             prescalerS = 0;
    TMUEdgeTypeS          startEdge 		= UTL_VOID;
    TMUEdgeTypeS          stopEdge 		= UTL_VOID;
    FloatM                ExpectedFrequency 	= UTL_VOID;
    TMUDelayDirectionS    delayDirection   	= UTL_VOID;
    
    UnsignedM			 PulseCount 		= UTL_VOID;
    // TMU_GDT_PR_SAMPLES, 
    if ( PropertyExists (TMU_GDT_PR_SAMPLES) )
  	{
        samples =	(GetPropertyValueUnsignedS (TMU_GDT_PR_SAMPLES, pin)); 
        if ( PropertyHasNewValue (TMU_GDT_PR_SAMPLES, pin) )
            {  
#ifdef TMU_GDT_DEBUG_APPLYs
            printf ( "\t  samples  : %d  \n", samples.GetScalarValue() );
#endif
            }
  	}
    //prescaler and mux mode are determiined based on the expected frequency that is passed in.
    // do we need to show the expected frequency?
    // the presecaler is digital only where the mux mode is for FXTMP and QTMP digital and direct
    
    // TMU_GDT_PR_MUX_MODE, 
    if ( PropertyExists (TMU_GDT_PR_MUX_MODE) )
  	{
        muxMode = (UTL::TMU_MUX_MODE)GetPropertyValueIntS (TMU_GDT_PR_MUX_MODE, pin);
        if ( PropertyHasNewValue (TMU_GDT_PR_MUX_MODE, pin) )
            {  
#ifdef TMU_GDT_DEBUG_APPLY
            IntM	mode =	GetPropertyValueIntS (TMU_GDT_PR_MUX_MODE, pin);
            printf ( "\t  Mux Mode  : %d  \n", mode.GetScalarValue() );
#endif
            }
  	}
    
    // TMU_GDT_PR_PRESCALER, 
    if ( PropertyExists (TMU_GDT_PR_PRESCALER) )
  	{
        prescalerS =	GetPropertyValueIntS (TMU_GDT_PR_PRESCALER, pin);  
        prescaler = prescalerS;
        if ( PropertyHasNewValue (TMU_GDT_PR_PRESCALER, pin) )
            { 
#ifdef TMU_GDT_DEBUG_APPLYs
            printf ( "\t  prescaler  : %d  \n", prescaler.GetScalarValue() );
#endif
            }
  	}
    
    // TMU_GDT_PR_EXPECTED_FREQ, 
    if ( PropertyExists (TMU_GDT_PR_EXPECTED_FREQ) )
        {
        ExpectedFrequency = GetPropertyValueFloatS (TMU_GDT_PR_EXPECTED_FREQ, pin);
        if ( PropertyHasNewValue (TMU_GDT_PR_EXPECTED_FREQ, pin) )
            {  
#ifdef TMU_GDT_DEBUG_APPLY
            FloatM	efreq =	GetPropertyValueFloatS (TMU_GDT_PR_EXPECTED_FREQ, pin);
            printf ( "\t  Expected Frequency  : %f  \n", efreq.GetScalarValue() );
#endif
            }
        else // Calculate the expected frequency from the current mux & prescaler values
            {
            // Figure out the Expected Frequency based on the Mux and Prescaler settings.
            // Set the Exp Frequency to 0 for invalid settings
#define INVALID_EXP_FREQUENCY 0.0
            
            if (prescalerS == 0)
                ExpectedFrequency = (muxMode == TMU_NON_MUXED) ? 10e+6 : 30e+6;
            else if (prescalerS == 1)
                ExpectedFrequency = (muxMode == TMU_NON_MUXED) ? INVALID_EXP_FREQUENCY : 50e+6;
            else if (prescalerS == 2)
                ExpectedFrequency = (muxMode == TMU_NON_MUXED) ? INVALID_EXP_FREQUENCY : 70e+6;
            else if (prescalerS == 3)
                ExpectedFrequency = (muxMode == TMU_NON_MUXED) ? 90e+6 : INVALID_EXP_FREQUENCY;
            else if (prescalerS == 4)
                ExpectedFrequency = (muxMode == TMU_NON_MUXED) ? 110e+6 : INVALID_EXP_FREQUENCY;
            else
                ExpectedFrequency = INVALID_EXP_FREQUENCY;
            
            }
        }
    
    
    // TMU_GDT_PR_DIGITIZE_MODE, 
    if ( PropertyExists (TMU_GDT_PR_DIGITIZE_MODE) )
  	{
        digitizeMode = (UTL::TMU_DIGITIZE_MODE)GetPropertyValueIntS (TMU_GDT_PR_DIGITIZE_MODE, pin);  
        if ( PropertyHasNewValue (TMU_GDT_PR_DIGITIZE_MODE, pin) )
            {
#ifdef TMU_GDT_DEBUG_APPLYs
            IntM	mode =	GetPropertyValueIntS (TMU_GDT_PR_DIGITIZE_MODE, pin);
            printf ( "\t  digitizeMode  : %d  \n", mode.GetScalarValue() );
#endif 
            }
  	}
    
    
    if ( PropertyExists (TMU_GDT_PR_MEASURE_TYPE) )
	{
        measurementType = (UTL::TMU_MEASURE_TYPE)GetPropertyValueIntS (TMU_GDT_PR_MEASURE_TYPE, pin);
        if ( PropertyHasNewValue (TMU_GDT_PR_MEASURE_TYPE, pin) )
            {
#ifdef TMU_GDT_DEBUG_APPLY
            IntM	MeasureType =	GetPropertyValueIntS (TMU_GDT_PR_MEASURE_TYPE, pin);
            printf ( "\t  MeasureType  : %d  \n", MeasureType.GetScalarValue() );
#endif
            }
	}
    
    
    //edge selection is not digital direct specific and measurement types may adjust but here we read them in
    
    if ( PropertyExists (TMU_GDT_PR_START_EDGE) )
	{
        startEdge = (UTL::TMU_EDGE_TYPE)GetPropertyValueIntS (TMU_GDT_PR_START_EDGE, pin);
        if ( PropertyHasNewValue (TMU_GDT_PR_START_EDGE, pin) )
            {
#ifdef TMU_GDT_DEBUG_APPLY
            IntM	startedge =	GetPropertyValueIntS (TMU_GDT_PR_START_EDGE, pin);
            printf ( "\t  startedge  : %d  \n", startedge.GetScalarValue() );
#endif
            }
	}
    
    
    if ( PropertyExists (TMU_GDT_PR_STOP_EDGE) )
	{
        stopEdge = (UTL::TMU_EDGE_TYPE)GetPropertyValueIntS (TMU_GDT_PR_STOP_EDGE, pin);
        if ( PropertyHasNewValue (TMU_GDT_PR_STOP_EDGE, pin) )
            {
#ifdef TMU_GDT_DEBUG_APPLY
            IntM	stopedge =	GetPropertyValueIntS (TMU_GDT_PR_STOP_EDGE, pin);
            printf ( "\t  stopedge  : %d  \n", stopedge.GetScalarValue() );
#endif
            }
	}
    
    // TMU_GDT_PR_PULSE_COUNT
    // TMU_GDT_PR_RESOLUTION
    // TMU_GDT_PR_GATE_TIME
    // TMU_GDT_PR_TRIGGER_MODE
    
    //we have StartComparator StopComparator
    // here based on the measurement we can set the following properties 
    //  I need to rely on the physical driver to update the cache correctly so that the gdt will corectly show the changes
    
    switch(measurementType.GetScalarValue())  // TMU_GDT_PR_MEASURE_TYPE
        {
        
        case TMU_MEASURE_FREQUENCY:
            {
            UTL_GDT_SYNTAX4 (UTL::TMU.SetFrequencyMeasure, StartPins, GetPropertyValueFloatS (TMU_GDT_PR_EXPECTED_FREQ, pin), startEdge, samples );
            //                        SetFrequencyMeasure (const PinM&  pin , const FloatM&   ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM&  SamplesToAverage);
            break;
            }
            
        case TMU_MEASURE_DUTY_CYCLE:
            {
            UTL_GDT_SYNTAX4 (UTL::TMU.SetDutyCycleMeasure, StartPins, ExpectedFrequency, startEdge, samples );
            //                        SetDutyCycleMeasure (const PinM&  pin , const FloatM& ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM&  SamplesToAverage); 
            break;
            }
            
        case TMU_MEASURE_PERIOD:
            {
            UTL_GDT_SYNTAX4 (UTL::TMU.SetPeriodMeasure, StartPins, GetPropertyValueFloatS (TMU_GDT_PR_EXPECTED_FREQ, pin), startEdge, samples );
            //                        SetPeriodMeasure (const PinM&  pin , const FloatM& ExpectedFrequency, const TMUEdgeTypeS& Edge, const UnsignedM&  SamplesToAverage); 
            break;
            }
            
        case TMU_MEASURE_DELAY:
            {
            UTL_GDT_SYNTAX8 (UTL::TMU.SetDelayMeasure, StartPins, StopPins, startEdge, StartComparator.GetScalarValue(), stopEdge, StopComparator.GetScalarValue(), delayDirection, samples );
            //SetDelayMeasure (const PinM&  pin ,  const PinM & refpin , const TMUEdgeTypeS& StartEdge, const TMUComparatorS& StartComparator, 
            //                 const TMUEdgeTypeS& StopEdge,  const TMUComparatorS& StopComparator, const TMUDelayDirectionS& Direction, const UnsignedM&  Samples)
            break;
            }
            
        case TMU_MEASURE_RISE_TIME:
            {
            UTL_GDT_SYNTAX2 (UTL::TMU.SetRiseTimeMeasure, StartPins, samples );
            //SetRiseTimeMeasure (const PinML& pins, const UnsignedM1D& Samples);  
            break;
            }
            
        case TMU_MEASURE_FALL_TIME:
            {
            UTL_GDT_SYNTAX2 (UTL::TMU.SetFallTimeMeasure, StartPins, samples );
            //SetFallTimeMeasure (const PinM&  pin , const UnsignedM&  Samples);  
            
            break;
            }
            
        case TMU_MEASURE_DIGITIZED:
            {
            UTL_GDT_SYNTAX5 (UTL::TMU.SetDigitizeMeasure, StartPins, ExpectedFrequency, samples, startEdge,  digitizeMode );
            //SetDigitizeMeasure (const PinM & pin , const FloatM&   ExpectedFrequency, const UnsignedM&   SamplesToCapture, const TMUEdgeTypeS& Edge, const TMUDigitizeModeS&  Mode);   
            break;
            }
            
            
        case TMU_MEASURE_PULSE_WIDTH:
            {
            UTL_GDT_SYNTAX5  (UTL::TMU.SetPulseWidthMeasure, StartPins, startEdge, StartComparator.GetScalarValue(), StopComparator.GetScalarValue(), samples );
            //SetPulseWidthMeasure (const PinM&  pin , const TMUEdgeTypeS& StartEdge, const TMUComparatorS&  StartComparator, 
            //                      const TMUComparatorS&  StopComparator, const UnsignedM&   Samples);	
            break;
            }
            
            
        case TMU_MEASURE_FREQUENCY_COUNTER:
            {
            //where can we get the pulse count,  expected etc.   Do we allow them to put it on the GDT?  If so how do we differentiate between input and results
            //there are only measure APIs so is this done when we hit start and here all we need to do is update cache?
            
            
            //MeasureFrequencyByCount (const PinML& pins, const UnsignedM1D& PulseCount, const FloatM1D& Expected, FloatM1D& Results, const FloatM1D& SimulatedValue); 
            // 
            //MeasureFrequencyByCount (const PinML& pins, const StringS& Name, const UnsignedM1D& PulseCount,
            //const FloatM1D& Expected, const TMUTriggerModeS& TriggerMode, FloatM1D& Results, const FloatM1D& SimulatedValue);
            
            //MeasureFrequencyByCount (const PinML& pins, const PatternBurst& Burst, const UnsignedM1D& PulseCount, const FloatM1D& Expected, 
            //const TMUTriggerModeS& TriggerMode, FloatM1D& Results, const FloatM1D& SimulatedValue);
            
            //MeasureFrequencyByCount (const PinML& pins, const Pattern& Pattrn, const StringS& StartLabel, const UnsignedM1D& PulseCount,
            //const FloatM1D& Expected, const TMUTriggerModeS& TriggerMode, FloatM1D& Results, const FloatM1D&   SimulatedValue);
            
            FloatM1D	results;
            int			npins = StartPins.GetNumPins();
            FloatM1D 	simValue( npins, 0.0 );
            UTL_GDT_SYNTAX5  (UTL::TMU.MeasureFrequencyByCount,
                              StartPins, GetPropertyValueUnsignedS (TMU_GDT_PR_MEASURING_PULSE_COUNT, pin),
                              GetPropertyValueFloatS (TMU_GDT_PR_EXPECTED_FREQ, pin),
                              results, simValue );
            for( SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter )
                for( int pIdx = 0; pIdx < npins; pIdx++ )
                    SetPropertyValueFloatS( TMU_GDT_PR_RESULTS,   pIdx, *siter, results[ *siter ][ pIdx ] );
            
            break;
            }
            
            
        }
    
    // Let the driver know apply properties is done.
    CurrentTmuPinsFromGDT = false;
    
    
    }// apply properties



//------------------------------------------------------------------------------------------------------------
//                                   Do Operation
//------------------------------------------------------------------------------------------------------------

// The purpose of this method is to perform an operation on the given pins.
// Its naturally called for one hardware type at a time since the operation buttons are only available in the diagrams 
// and those are hardware type specific.
//
void UTL_SYS_TMU_GDT_Instrument::DoOperation (const PinML& pins, int operation)
    {
#ifdef TMU_GDT_DEBUG
    printf("Inside DoOperation \n");
#endif
    
    int	        npins = pins.GetNumPins();
    
    UnsignedM1D samples(npins, 0);
    if ( PropertyExists (TMU_GDT_PR_SAMPLES) )
        samples = (GetPropertyValueUnsignedM1D (TMU_GDT_PR_SAMPLES, pins)); 
    
    IntM1D		measType( npins, 0 );
    SiteIter	siter = ActiveSites.Begin();
    measType = GetPropertyValueIntS (TMU_GDT_PR_MEASURE_TYPE, pins[ 0 ] );
    
    switch (operation)
	{
	case TMU_GDT_OP_INITIALIZE:
            {	
            UTL::TMU.Initialize (pins);
            break;
            }//case TMU_GDT_OP_INITIALIZE
            
	case TMU_GDT_OP_MEASURE_START:
            {			
            UTL::TMU.Start (pins);
            break;
            }// case TMU_GDT_OP_MEASURE_START:
            
            
	case TMU_GDT_OP_MEASURE_READ:
            {
            //need the switch to get the proper units
            FloatM1D simValue( npins, 0.0 );
            
            if(measType == TMU_MEASURE_FREQUENCY )
                {     
                simValue.SetUnits( "Hz" ); 
                }
            else if 	(measType == TMU_MEASURE_DUTY_CYCLE )
                {
                simValue.SetUnits( "" ); 
                }
            else
                {  
                simValue.SetUnits( "S" );
                }
            
            if( measType == TMU_MEASURE_FREQUENCY_COUNTER )
                {
                if(PropertyExists (TMU_GDT_PR_PULSE_COUNT) &&
                   PropertyExists (TMU_GDT_PR_GATE_TIME) &&
                   PropertyExists (TMU_GDT_PR_RESOLUTION))
                    {
                    UnsignedM1D	resultsPulse;
                    FloatM1D	  resultsGate, resultsRes ;
                    UnsignedM1D simValuePulse( npins, 0  );
                    FloatM1D    simValueGate( npins, 0.0 );
                    FloatM1D    simValueRes( npins,  0.0 );
                    simValueGate.SetUnits( "S" );
                    UTL::TMU.ReadPulseCount (pins, resultsPulse, simValuePulse);
                    UTL::TMU.ReadGateTime   (pins, resultsGate,  simValueGate);
                    UTL::TMU.ReadResolution (pins, resultsRes,   simValueRes); 
                    for( SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter )
                        {
                        for( int pIdx = 0; pIdx < npins; pIdx++ )
                            {		
                            SetPropertyValueFloatS( TMU_GDT_PR_PULSE_COUNT, pIdx, *siter, resultsPulse[ *siter ][ pIdx ] );
                            SetPropertyValueFloatS( TMU_GDT_PR_GATE_TIME,   pIdx, *siter, resultsGate[ *siter ][ pIdx ] );
                            SetPropertyValueFloatS( TMU_GDT_PR_RESOLUTION,  pIdx, *siter, resultsRes[ *siter ][ pIdx ] );
                            }
                        }
                    }
                }  //if( TMU_MEASURE_FREQUENCY_COUNTER ==  measType )
            
            
            if(PropertyExists (TMU_GDT_PR_RESULTS))
                {
                // M1D Measurements
                if ((measType == TMU_MEASURE_FREQUENCY) ||
                    (measType == TMU_MEASURE_DUTY_CYCLE) ||
                    (measType == TMU_MEASURE_PERIOD))
                    {
                    FloatM1D	results;
                    UTL::TMU.ReadMeasureAverage(pins, results, simValue);
                    for( SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter )
                        {
                        for( int pIdx = 0; pIdx < npins; pIdx++ )
                            {		
                            SetPropertyValueFloatS( TMU_GDT_PR_RESULTS,   pIdx, *siter, results[ *siter ][ pIdx ] );
                            }
                        }
                    }
                // M2D Measurements
                else if ((measType == TMU_MEASURE_DIGITIZED) || (samples > 1))
                    {
                    FloatM2D	results2D;
                    UTL::TMU.ReadMeasureSamples(pins, results2D, simValue);
                    for( SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter )
                        {
                        for( int pIdx = 0; pIdx < npins; pIdx++ )
                            {		
                            SetPropertyValueFloatS( TMU_GDT_PR_RESULTS,   pIdx, *siter, results2D[ *siter ][ pIdx ][0] );
                            }
                        }
                    }
                else  // Rise/Fall Delay or Pulse Width and samples = 1
                    {
                    FloatM1D	results;
                    UTL::TMU.ReadMeasureAverage(pins, results, simValue);
                    for( SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter )
                        {
                        for( int pIdx = 0; pIdx < npins; pIdx++ )
                            {		
                            SetPropertyValueFloatS( TMU_GDT_PR_RESULTS,   pIdx, *siter, results[ *siter ][ pIdx ] );
                            }
                        }
                    }
                
                }
            
            
            break;
            }//case TMU_GDT_OP_MEASURE_READ
            
	}//switch stmt on operation
    
    } // DoOperation



