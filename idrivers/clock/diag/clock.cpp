//
// Copyright (C) LTX Corporation 2007
//               ALL RIGHTS RESERVED
//

// generic clock driver - apps

#include "UnisonDriver.h"
#include "clock.h"

using namespace std;
using namespace UTL;

static const char *CLOCK_VERSION = BUILD_ID;

#define	UTL_GDT_SYNTAX( func, pins ) 	func( pins )
#define READ_ONLY           false
#define WRITEABLE           true
#define NO_UNITS            NULL
#define PROP_CHECK_OFF		0
#define PROP_CHECK_ON		1

namespace UTL {
  UTL_CLOCK CLOCK; // useless since all methods are static be still define for completeness
}

//-------------------------------------------------------------------------------------------------
// Constructor
//-------------------------------------------------------------------------------------------------
UTL_CLOCK::UTL_CLOCK(void) 
{
}

//-------------------------------------------------------------------------------------------------
// Destructor
//-------------------------------------------------------------------------------------------------
UTL_CLOCK::~UTL_CLOCK() 
{
}

extern CLOCK_DRIVER* CLOCKDriver;

//--------------------------------------------------------------------------------------------------------------------------
// CLOCK_DRIVER Class
//--------------------------------------------------------------------------------------------------------------------------


// store a copy of property manager here
static UTL_PROPERTY_MANAGER *clockPM;

// constructor creates single object
CLOCK_DRIVER::CLOCK_DRIVER()
: UTL_DRIVER( CLOCK_NAME, CLOCK_VERSION, UTL_DRIVER_TYPE_GENERIC_APPS ) {
}

void CLOCK_DRIVER::Initialize( UTL_DRIVER_MODE driver_mode)
    {
    
    // register property names
    // parameters are:    id(enum)            name          units  type(internal/external)     value type
    RegisterPropertyName (UTL_CLOCK_PR_CONNECT,    "Connect", "",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (UTL_CLOCK_PR_SET,        "Set", "",        UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (UTL_CLOCK_PR_MODE,       "Mode", "",       UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (UTL_CLOCK_PR_FREQUENCY,  "Frequency", "",  UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);        
    RegisterPropertyName (UTL_CLOCK_PR_LEVEL,      "Level", "",      UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);        
    
    // DCV Dispatcher
    RegisterPropertyName(UTL_CLOCK_PR_DCV_DISPATCH, "3rd party diag dispatch for CLOCK", "", UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    
    // save the property manager for future use
    clockPM = GetPropertyManager();
    }


//--------------------------------------------------------------------------------------------------------------------------
// Create the GDT properties and a single GDT panel that will be common to all physical drivers for the CLOCK instruments.
//--------------------------------------------------------------------------------------------------------------------------
int CLOCK_GDT_Instrument::Initialize ()	
    {
    // Create and register GDT specific properties for output status and input status.  The input status is a read-only values
    // that doesn't have a generic driver API for setting.  Therefore, as far as the GDT is concerned, it's not editable.
    // 	RegisterProperty(CLOCK_GDT_PR_OUTPUT_STATUS, new UTL_GDT_PROPERTY("GetBooleanStatus", GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, WRITEABLE, "Output Status"));
    // 	RegisterProperty(CLOCK_GDT_PR_INPUT_STATUS, new UTL_GDT_PROPERTY("ReadBooleanStatus", GDT_PROPERTY_TYPE_BOOLEAN, NO_UNITS, READ_ONLY, "Input Status"));

    RegisterProperty(CLOCK_GDT_PR_MODE, 	new UTL_GDT_PROPERTY("Clock Mode",       GDT_PROPERTY_TYPE_ENUM,		NO_UNITS,	WRITEABLE,	"Select mode for output clock", PROP_CHECK_OFF));
    RegisterProperty(CLOCK_GDT_PR_FREQ,		new UTL_GDT_PROPERTY("Clock Freq",       GDT_PROPERTY_TYPE_FLOAT,	"Hz",	    WRITEABLE,	"Enter frequency of output clock", PROP_CHECK_OFF));
    RegisterProperty(CLOCK_GDT_PR_LEVEL,	new UTL_GDT_PROPERTY("Clock Level",      GDT_PROPERTY_TYPE_FLOAT,	"dB",	    WRITEABLE,	"Enter level of output clock", PROP_CHECK_OFF));
    RegisterProperty(CLOCK_GDT_PR_CONNECT,	new UTL_GDT_PROPERTY("Clock Relay",      GDT_PROPERTY_TYPE_BOOLEAN,	NO_UNITS,	WRITEABLE,	"Close relay to enable output clock", PROP_CHECK_OFF));
    
    // Call the InitializeSpecific method to create any panels and enumerations.
    InitializeSpecific();
    
    return 0;
    }

//--------------------------------------------------------------------------------------------------------------------------
// Create the panel that will be common to all physical drivers for the CLOCK instruments.
//
// NOTE: Normally, each physical instrument would derive from CLOCK_GDT_Instrument and override this method to create the
//       GDT panels specific to that physical driver.  However, that won't be done for the CLOCK as the panel is common
//       to all physical drivers.
//--------------------------------------------------------------------------------------------------------------------------
void CLOCK_GDT_Instrument::InitializeSpecific ()	
{
	// Register the GDT panel for all CLOCK physical instruments 
	RegisterPanel( "clock", CLOCK_GDT_PANEL_MAIN, new UTL_GDT_PANEL("Main CLOCK Panel", "clock.xml", "CLOCK", GetHardwareType()));
}

//--------------------------------------------------------------------------------------------------------------------------
// Pass the instrument state to the GDT properties.  The PinML that the GDT passes is created at run time out of the 
// channels it is interested in. They are typically stored in the first active site, but we do not want to impose such 
// a limitation. There is a service that can create such a PinML out of an array of tester resources. The pin and data 
// iterators used by the driver infrastructure know how to handle such PinMLs. All pin-based instrument Get APIs return 
// M1D types and the GDT property Set APIs should accept PinML and M1D types or single-site types along with a pin index 
// and a site. The latter can be used also for non-pin-based instruments. Note that such a call will be made for each 
// hardware type of the pins of interest. This is because each hardware type may imply a different set of properties to get.
// The GDT infrastructure must provide a way for this code to find out if a given property is applicable to the hardware type 
// and its XML respectively and only then the corresponding instrument APIs should be called.
//--------------------------------------------------------------------------------------------------------------------------
void CLOCK_GDT_Instrument::GetProperties (const PinML& pins)
    {
    const SiteIter isite = ActiveSites.Begin();			//	only one site at a time passes into GetProperties
    int	npins = pins.GetNumPins();
    ConnectStateM1D cstate = UTL::CLOCK.GetConnectState(pins);

    if (PropertyExists(CLOCK_GDT_PR_MODE))
	{
	SetPropertyValueIntM1D(CLOCK_GDT_PR_MODE, pins, UTL::CLOCK.GetMode(pins));
	}
    
    if (PropertyExists(CLOCK_GDT_PR_FREQ))
	{
	SetPropertyValueFloatM1D(CLOCK_GDT_PR_FREQ, pins, UTL::CLOCK.GetFrequency(pins));
	}

    if (PropertyExists(CLOCK_GDT_PR_LEVEL))
	{
	SetPropertyValueFloatM1D(CLOCK_GDT_PR_LEVEL, pins, UTL::CLOCK.GetLevel(pins));
	}

    if (PropertyExists(CLOCK_GDT_PR_CONNECT))
	{
        for (int pIdx = 0; pIdx < npins; pIdx++)
            {
            bool cbool = (cstate[pIdx][*isite] == CONNECT_ON);
            SetPropertyValueBoolS (CLOCK_GDT_PR_CONNECT, pIdx, *isite, cbool );
            }
	}
    }

//--------------------------------------------------------------------------------------------------------------------------
// This method's purpose is to find properties which are related with the ones which are not applied yet and modify them 
// in the GDT. This method does not interact with the hardware.
// NOTE: This method is called for one channel at a time.
//--------------------------------------------------------------------------------------------------------------------------
void CLOCK_GDT_Instrument::CheckProperties (const PinM& pin)
{
	// No CLOCK GDT property relations required
}

//--------------------------------------------------------------------------------------------------------------------------
// This method reads the values of each GDT property (if it exists) and then writes or generates syntax for any changed
// properties if, and only if, the corresponding property in the generic CLOCK driver also exists.
// NOTE: This method is called for one channel at a time and the input status is not included because it cannot be changed.
//--------------------------------------------------------------------------------------------------------------------------
void CLOCK_GDT_Instrument::ApplyProperties (const PinM& pin)
    {
    if ((PropertyExists(CLOCK_GDT_PR_MODE)) && PropertyHasNewValue(CLOCK_GDT_PR_MODE, pin))
	{
        FloatM clocklvl = UTL_VOID;
        FloatM clockfreq = 0.0;
	IntM clockmode; 
        
        clockmode = GetPropertyValueIntS(CLOCK_GDT_PR_MODE, pin);

        // Get the value of the other arguments to the CLOCK.Set api
        if (PropertyExists(CLOCK_GDT_PR_FREQ))
            clockfreq = UTL::CLOCK.GetFrequency(pin);

        if (PropertyExists(CLOCK_GDT_PR_LEVEL))
            {
            clocklvl = UTL::CLOCK.GetLevel(pin);
            UTL::CLOCK.Set(pin, clockfreq, (ClockModeM)clockmode, clocklvl);
            }
        else // api without level
            UTL::CLOCK.Set(pin, clockfreq, (ClockModeM)clockmode);
        }

    // Note: This is an else because if mode had changed, freq would also be updated
    else if ((PropertyExists(CLOCK_GDT_PR_FREQ)) && PropertyHasNewValue(CLOCK_GDT_PR_FREQ, pin))
	{
        FloatM clocklvl = UTL_VOID;
        FloatM clockfreq = 0.0;
	ClockModeM clockmode = CLOCK_MODE_OFF;

        clockfreq = GetPropertyValueFloatS(CLOCK_GDT_PR_FREQ, pin);
         
       // Get the value of the other arguments to the CLOCK.Set api
        if (PropertyExists(CLOCK_GDT_PR_MODE))
            clockmode = UTL::CLOCK.GetMode(pin);

        if (PropertyExists(CLOCK_GDT_PR_LEVEL))
            {
            clocklvl = UTL::CLOCK.GetLevel(pin);
            UTL::CLOCK.Set(pin, clockfreq, clockmode, clocklvl);
            }
        else // api without level
            UTL::CLOCK.Set(pin, clockfreq, clockmode);
	}

    if ((PropertyExists(CLOCK_GDT_PR_LEVEL)) && PropertyHasNewValue(CLOCK_GDT_PR_LEVEL, pin))
	{
        FloatM clocklvl = UTL_VOID;
        FloatM clockfreq = 0.0;
	ClockModeM clockmode = CLOCK_MODE_OFF;

        clocklvl = GetPropertyValueFloatS(CLOCK_GDT_PR_LEVEL, pin);
         
       // Get the value of the other arguments to the CLOCK.Set api
        if (PropertyExists(CLOCK_GDT_PR_MODE))
            clockmode = UTL::CLOCK.GetMode(pin);

        if (PropertyExists(CLOCK_GDT_PR_FREQ))
            {
            clockfreq = UTL::CLOCK.GetFrequency(pin);
            }

        UTL::CLOCK.Set(pin, clockfreq, clockmode, clocklvl);
	}

    if ((PropertyExists(CLOCK_GDT_PR_CONNECT)) && PropertyHasNewValue(CLOCK_GDT_PR_CONNECT, pin))
	{
        ConnectStateM  clockconn = UTL::CLOCK.GetConnectState (pin);

        if (clockconn == CONNECT_ON)
            {
            UTL::CLOCK.Connect (pin);
            }
        else
            {
            UTL::CLOCK.Disconnect (pin);
            }
	}
    }

//--------------------------------------------------------------------------------------------------------------------------
// The purpose of this method is to perform an operation on the given pins.
// It’s naturally called for one hardware type at a time since the operation buttons are only available in the diagrams 
// and those are hardware type specific.
//--------------------------------------------------------------------------------------------------------------------------
void CLOCK_GDT_Instrument::DoOperation (const PinML& pins, int operation)
{
	// No CLOCK GDT operations needed
}



//-----------------------------------------------------------------------------
// UTL_CLOCK methods - Clock API
//-----------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
// Makes a connection for specified Pins 
//-------------------------------------------------------------------------------------------------
void UTL_CLOCK::Connect(const PinML& Pins)
{
    IDRIVER_TRACE();
    ConnectStateM1D conM1D(Pins.GetNumPins(), CONNECT_ON);
    clockPM->WriteProperty(UTL_CLOCK_PR_CONNECT, Pins, conM1D);
}


void UTL_CLOCK::Disconnect(const PinML& Pins)
{
    IDRIVER_TRACE();

    int numpins = Pins.GetNumPins();
    ConnectStateM1D conM1D(numpins, CONNECT_OFF);

    clockPM->WriteProperty(UTL_CLOCK_PR_CONNECT, Pins, conM1D);
}


ConnectStateM1D UTL_CLOCK::GetConnectState (const PinML& Pins)
{
    IDRIVER_TRACE();
    int numpins = Pins.GetNumPins();
    ConnectStateM1D conM1D  (numpins, CONNECT_OFF);
    clockPM->GetProperty(UTL_CLOCK_PR_CONNECT, Pins, conM1D);
    return conM1D;
}

ConnectStateM  UTL_CLOCK::GetConnectState (const PinM& Pins)
{
    return (GetConnectState((PinML)Pins))[0];
}



//-------------------------------------------------------------------------------------------------
// Sets up the clock frequency, mode and optionally level
//-------------------------------------------------------------------------------------------------
void UTL_CLOCK::Set(const PinM& Pin, const FloatM& Frequency, const ClockModeM& Mode)
    {
    Set((const PinML)Pin, FloatM1D(1, Frequency), ClockModeM1D(1, Mode));
    }

void UTL_CLOCK::Set (const PinML& Pins, const FloatM1D& Frequency, const ClockModeM1D& Mode)
    {
    IDRIVER_TRACE();

    FloatM1D level(Pins.GetNumPins(), UTL_VOID);

    clockPM->WriteProperty(UTL_CLOCK_PR_SET, Pins, 
                           UTL_CLOCK_SET_STRUCT(UTL_CLOCK_FREQ_MODE_TASK, Mode, Frequency, level));
    
    }

void UTL_CLOCK::Set(const PinM& Pin, const FloatM& Frequency, const ClockModeM& Mode, const FloatM& Level)
    {
    Set((const PinML)Pin, FloatM1D(1, Frequency), ClockModeM1D(1, Mode), FloatM1D(1, Level));
    }

void UTL_CLOCK::Set (const PinML& Pins, const FloatM1D& Frequency, const ClockModeM1D& Mode, const FloatM1D& Level)
    {
    IDRIVER_TRACE();

    clockPM->WriteProperty(UTL_CLOCK_PR_SET, Pins, 
                           UTL_CLOCK_SET_STRUCT(UTL_CLOCK_FREQ_MODE_LVL_TASK, Mode, Frequency, Level));
    
    }

    
//-------------------------------------------------------------------------------------------------
// Gets the clock mode
//-------------------------------------------------------------------------------------------------

ClockModeM UTL_CLOCK::GetMode (const PinM& Pin)
    {
    IDRIVER_TRACE();

    ClockModeM1D modeM1D(1);

    clockPM->GetProperty(UTL_CLOCK_PR_MODE, Pin, modeM1D);
    return(modeM1D[0]);
    }

ClockModeM1D UTL_CLOCK::GetMode (const PinML& Pins)
    {
    IDRIVER_TRACE();

    ClockModeM1D modeM1D(Pins.GetNumPins());

    clockPM->GetProperty(UTL_CLOCK_PR_MODE, Pins, modeM1D);
    return(modeM1D);
    }


//-------------------------------------------------------------------------------------------------
// Gets the clock frequency
//-------------------------------------------------------------------------------------------------

FloatM UTL_CLOCK::GetFrequency (const PinM& Pin)
    {
    IDRIVER_TRACE();

    FloatM1D frequencyM1D(1);

    clockPM->GetProperty(UTL_CLOCK_PR_FREQUENCY, Pin, frequencyM1D);
    return(frequencyM1D[0]);
    }

FloatM1D UTL_CLOCK::GetFrequency (const PinML& Pins)
    {
    IDRIVER_TRACE();

    FloatM1D frequencyM1D(Pins.GetNumPins());

    clockPM->GetProperty(UTL_CLOCK_PR_FREQUENCY, Pins, frequencyM1D);
    return(frequencyM1D);
    }

//-------------------------------------------------------------------------------------------------
// Gets the clock level
//-------------------------------------------------------------------------------------------------

FloatM UTL_CLOCK::GetLevel (const PinM& Pin)
    {
    IDRIVER_TRACE();

    FloatM1D levelM1D(1);

    clockPM->GetProperty(UTL_CLOCK_PR_LEVEL, Pin, levelM1D);
    return(levelM1D[0]);
    }

FloatM1D UTL_CLOCK::GetLevel (const PinML& Pins)
    {
    IDRIVER_TRACE();

    FloatM1D levelM1D(Pins.GetNumPins());

    clockPM->GetProperty(UTL_CLOCK_PR_LEVEL, Pins, levelM1D);
    return(levelM1D);
    }


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CLOCK_DRIVER::ProcessEvent(UTL_DRIVER_EVENT)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void CLOCK_DRIVER::ProcessEvent(UTL_DRIVER_EVENT driver_event)
{
    // process events
    switch (driver_event)
    {
        case UTL_DRIVER_EVENT_END_OF_TEST:            
        case UTL_DRIVER_EVENT_PROGRAM_PINMAP:       
        case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:       
        case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:                                        
        case UTL_DRIVER_EVENT_PROGRAM_START:                                            
        case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:                                       
        case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:    
        case UTL_DRIVER_GLOBAL_STORED_STATE_OPENED:                                     
        case UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED:                                   
        case UTL_DRIVER_GLOBAL_STORED_STATE_CLOSED:                                     
        default:                                                                        
            break;
    }
}



