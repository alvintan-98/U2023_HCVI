//----------------------------------------------------------------------------
// dmm_gdt.cpp
//----------------------------------------------------------------------------

//----------------------------------------------------------------------------
// INCLUDES
//----------------------------------------------------------------------------
// unison
#include "UnisonDriver.h"
//#include "dev/UTLDmmSupport.h"

///////////////////////////////////////////////////////
//
//      DMM GDT APPS DRIVER
//
///////////////////////////////////////////////////////

// for readability sake
#define WRITEABLE           (true)
#define READ_ONLY           (false)
#define NO_UNIT             (NULL)

//#define TRACE_DMMGDT

namespace {
#if defined(TRACE_DMMGDT)
	int ShowDebugDmmGdt(1);
#else
	int showDebugDmmGdt(0);
#endif
}

extern UTL_PROPERTY_MANAGER *dmmPM;

//----------------------------------------------------------------------------
// DMM_GDT_Instrument
//----------------------------------------------------------------------------

// Create the GDT properties.
// The enumerated lists are supposed to be loaded by the GDT infrastructure
// from the XML files when such a file is selected.
//

int DMM_GDT_Instrument::Initialize ()
{
    // Create and register properties by specifying an ID, name, type,
    // units, editable flag and optional tool tip and property check flags.
    //

if (showDebugDmmGdt) {
    printf( "\nDMM_GDT_Instrument::Initialize ()\n" );
}

    // DMM GDT Properties                                                          name                          type             units     write        tool tip                         prop_check on
    RegisterProperty( DMM_GDT_PR_DMM_CONNECT_STATE_RELAY,new UTL_GDT_PROPERTY("DMM Connect State Relay",GDT_PROPERTY_TYPE_BOOLEAN,  NO_UNIT, READ_ONLY, "DMM connection status",           0));
    RegisterProperty( DMM_GDT_PR_DMM_MEASURE_MODE,       new UTL_GDT_PROPERTY("DMM Measure Mode",       GDT_PROPERTY_TYPE_ENUM,  NO_UNIT, WRITEABLE, "DMM Mode - V, I, R2W, R4W or POWER", 0));
    RegisterProperty( DMM_GDT_PR_DMM_MEASURE_SAMPLES,    new UTL_GDT_PROPERTY("DMM Measure Samples",    GDT_PROPERTY_TYPE_UINT,  NO_UNIT, WRITEABLE, "DMM Number of samples to average",   0));
    RegisterProperty( DMM_GDT_PR_DMM_MEASURE_RESOLUTION, new UTL_GDT_PROPERTY("DMM Measure Resolution", GDT_PROPERTY_TYPE_FLOAT, NO_UNIT, WRITEABLE, "DMM Resolution",                     0));
    RegisterProperty( DMM_GDT_PR_DMM_MEASURE_RANGE,      new UTL_GDT_PROPERTY("DMM Measure Range",      GDT_PROPERTY_TYPE_FLOAT, NO_UNIT, WRITEABLE, "DMM Range",                          0));
    RegisterProperty( DMM_GDT_PR_DMM_MEASURE_DATA,       new UTL_GDT_PROPERTY("DMM Measure Result",     GDT_PROPERTY_TYPE_FLOAT, NO_UNIT, READ_ONLY, "DMM Measurement",                    0));
    RegisterProperty( DMM_GDT_PR_DMM_MEASURE_FREQUENCY,  new UTL_GDT_PROPERTY("DMM Measure Frequency",  GDT_PROPERTY_TYPE_FLOAT, NO_UNIT, WRITEABLE, "DMM Frequency",                      0));
    RegisterProperty( DMM_GDT_PR_DMM_MEASURE_LEVEL,      new UTL_GDT_PROPERTY("DMM Measure Level",      GDT_PROPERTY_TYPE_FLOAT, NO_UNIT, WRITEABLE, "DMM Level",                          0));

    // DMM Operations
    RegisterOperation(DMM_GDT_OP_DMM_INITIALIZE,      new UTL_GDT_OPERATION("DMM Initialize"));
    RegisterOperation(DMM_GDT_OP_DMM_MEASURE_IV,      new UTL_GDT_OPERATION("DMM Measure"));
    RegisterOperation(DMM_GDT_OP_DMM_MEASURE_POWER,   new UTL_GDT_OPERATION("DMM Measure Power"));

    //UTL_DRIVER_MANAGER *driverMgr = UTL_DRIVER_MANAGER::GetDriverManager ();
    //UTL_PROPERTY_MANAGER *dmmPM = driverMgr -> GetPropertyManager ("dmm");
    
    InitializeSpecific();               //      defined by each physical driver GDT instrument
    return 0;
}

void DMM_GDT_Instrument::InitializeSpecific(void)
{
}

// Pass the instrument state to the GDT properties.  The PinML that the GDT
// passes is created at run time out of the channels it is interested in. They
// are typically stored in the first active site, but we do not want to impose
// such a limitation. There is a service that can create such a PinML out of
// an array of tester resources. The pin and data iterators used by the driver
// infrastructure know how to handle such PinMLs. All pin-based instrument Get
// APIs return M1D types and the GDT property Set APIs should accept PinML and
// M1D types or single-site types along with a pin index and a site. The
// latter can be used also for non-pin-based instruments. Note that such a
// call will be made for each hardware type of the pins of interest. This is
// because each hardware type may imply a different set of properties to get.
// The GDT infrastructure must provide a way for this code to find out if a
// given property is applicable to the hardware type and its XML respectively
// and only then the corresponding instrument APIs should be called.
//
void DMM_GDT_Instrument::GetProperties (const PinML& pins)
{
if (showDebugDmmGdt) {
    printf( "\nDMM_GDT_Instrument::GetProperties() : Pins = " );
    pins.Print();
}

    int   npins = pins.GetNumPins();

    if ( PropertyExists(DMM_GDT_PR_DMM_CONNECT_STATE_RELAY) )
    {
if (showDebugDmmGdt) {
        printf("  -> DMM_GDT_PR_DMM_CONNECT_STATE_RELAY:  ");
        UTL::DMM.GetConnectState(pins[0]).GetEnumM().Print();
}
        ConnectStateM connectState = UTL_DMM::GetConnectState(pins[0]);
        bool bConnected = (connectState == CONNECT_ON) ? true : false;
        BoolM1D connectedM1D(npins, bConnected);
        SetPropertyValueBoolM1D (DMM_GDT_PR_DMM_CONNECT_STATE_RELAY, pins, connectedM1D);
    }

    if ( PropertyExists(DMM_GDT_PR_DMM_MEASURE_MODE) )
    {
if (showDebugDmmGdt) {
        printf("  -> DMM_GDT_PR_DMM_MEASURE_MODE:");
        UTL::DMM.GetMeasureMode(pins[0]).GetEnumM().Print();
}
        // retrieve and set the value
        DMMMeasureModeM1D modeM1D(npins, DMM.GetMeasureMode(pins[0]));
        SetPropertyValueIntM1D(DMM_GDT_PR_DMM_MEASURE_MODE, pins, modeM1D);
    }

    if ( PropertyExists(DMM_GDT_PR_DMM_MEASURE_SAMPLES) )
    {
if (showDebugDmmGdt) {
        printf("  -> DMM_GDT_PR_DMM_MEASURE_SAMPLES: ");
        UTL::DMM.GetMeasureSamples(pins[0]).Print();
}
        // retrieve and set the value
        UnsignedM1D numSamplesM1D(npins, DMM.GetMeasureSamples(pins[0]));
        SetPropertyValueUnsignedM1D(DMM_GDT_PR_DMM_MEASURE_SAMPLES, pins, numSamplesM1D);
    }

    if ( PropertyExists(DMM_GDT_PR_DMM_MEASURE_RESOLUTION) )
    {
if (showDebugDmmGdt) {
        printf("  -> DMM_GDT_PR_DMM_MEASURE_RESOLUTION: ");
}

        // retrieve from the driver and set the value
        FloatM1D resolutionM1D(npins, DMM.GetMeasureResolution(pins[0]));
        SetPropertyValueFloatM1D(DMM_GDT_PR_DMM_MEASURE_RESOLUTION, pins, resolutionM1D);
            
if (showDebugDmmGdt) {
            resolutionM1D.Print();
}
    }

    if ( PropertyExists(DMM_GDT_PR_DMM_MEASURE_RANGE) )
    {
		if (showDebugDmmGdt) {
        printf("  -> DMM_GDT_PR_DMM_MEASURE_RANGE: ");
		}
        
        // retrieve from the driver and set the value
        FloatM1D rangeM1D(npins, DMM.GetMeasureRange(pins[0]));
        SetPropertyValueFloatM1D(DMM_GDT_PR_DMM_MEASURE_RANGE, pins, rangeM1D);

if (showDebugDmmGdt) {
            rangeM1D.Print();
}
    }

    if ( PropertyExists(DMM_GDT_PR_DMM_MEASURE_FREQUENCY) )
    {
if (showDebugDmmGdt) {
        printf("  -> DMM_GDT_PR_DMM_MEASURE_FREQUENCY: ");
}

        if ( PropertyHasNewValue(DMM_GDT_PR_DMM_MEASURE_FREQUENCY, pins[0]) )
        {
            // retrieve from the GDT Panel and set the value
            FloatM1D frequencyM1D(npins, GetPropertyValueFloatS(DMM_GDT_PR_DMM_MEASURE_FREQUENCY, pins[0]));
            SetPropertyValueFloatM1D(DMM_GDT_PR_DMM_MEASURE_FREQUENCY, pins, frequencyM1D);

if (showDebugDmmGdt) {
            frequencyM1D.Print();
}
        }
        else
        {
            // retrieve from the driver and set the value
            FloatM1D frequencyM1D(npins, DMM.GetPowerFrequency(pins[0]));
            SetPropertyValueFloatM1D(DMM_GDT_PR_DMM_MEASURE_FREQUENCY, pins, frequencyM1D);

if (showDebugDmmGdt) {
            frequencyM1D.Print();
}
        }
    }


    if ( PropertyExists(DMM_GDT_PR_DMM_MEASURE_LEVEL) )
    {
if (showDebugDmmGdt) {
        printf("  -> DMM_GDT_PR_DMM_MEASURE_LEVEL: ");
}

        if ( PropertyHasNewValue(DMM_GDT_PR_DMM_MEASURE_LEVEL, pins[0]) )
        {
            // retrieve from the GDT Panel and set the value
            FloatM1D levelM1D(npins, GetPropertyValueFloatS(DMM_GDT_PR_DMM_MEASURE_LEVEL, pins[0]));
            SetPropertyValueFloatM1D(DMM_GDT_PR_DMM_MEASURE_LEVEL, pins, levelM1D);

if (showDebugDmmGdt) {
            levelM1D.Print();
}
        }
        else
        {
            // retrieve from the driver and set the value
            FloatM1D levelM1D(npins, DMM.GetPowerLevel(pins[0]));
            SetPropertyValueFloatM1D(DMM_GDT_PR_DMM_MEASURE_LEVEL, pins, levelM1D);

if (showDebugDmmGdt) {
            levelM1D.Print();
}
        }
    }
}

// This method is called for one channel at a time.
// The purpose is to find properties which are related with the ones which are not applied yet and modify them
// in the GDT. This method does not interact with the hardware.
//
void DMM_GDT_Instrument::CheckProperties (const PinM& pin)
{
    // Check if specific properties have new values for the given pin,
    // then modify the data or the state of the related properties
    // accordigly.
    // If a property does not exist for the given pin
    // PropertyHasNewValue should return false.

                                           
if (showDebugDmmGdt) {
    printf( "\nDMM_GDT_Instrument::CheckProperties() : Pin = " );
    pin.Print();
}
}

// This method is called for one channel at a time.
// The purpose is apply the new values to the hardware.  This will also be used for syntax generation,
// hence the use of the macro.
//
void DMM_GDT_Instrument::ApplyProperties (const PinM& pin)
{
    // For each instrument statement, check if all corresponding
    // properties exist and if any of them have new values, call the
    // statement.

if (showDebugDmmGdt) {
    printf( "\nDMM_GDT_Instrument::ApplyProperties() : Pin  = " );
    pin.Print();
}

    PinML pins(pin);

    if (PropertyExists(DMM_GDT_PR_DMM_MEASURE_MODE))
    {
        if (PropertyHasNewValue(DMM_GDT_PR_DMM_MEASURE_MODE, pin))
        {
if (showDebugDmmGdt) {
            printf("  DMM_GDT_PR_DMM_MEASURE_MODE has new value: %d\n", GetPropertyValueIntS(DMM_GDT_PR_DMM_MEASURE_MODE, pin));
}
            UTL::DMM.SetMeasureMode(pin, DMMMeasureModeS(GetPropertyValueIntS(DMM_GDT_PR_DMM_MEASURE_MODE, pin)));
        }
    }

    if (PropertyExists(DMM_GDT_PR_DMM_MEASURE_SAMPLES))
    {
        if (PropertyHasNewValue(DMM_GDT_PR_DMM_MEASURE_SAMPLES, pin))
        {
if (showDebugDmmGdt) {
            printf("  DMM_GDT_PR_DMM_MEASURE_SAMPLES has new value: %d\n", GetPropertyValueUnsignedS(DMM_GDT_PR_DMM_MEASURE_SAMPLES, pin));
}
            UTL::DMM.SetMeasureSamples(pin, GetPropertyValueUnsignedS(DMM_GDT_PR_DMM_MEASURE_SAMPLES, pin));
        }
    }
    
    //Keep this at the end of this [if] scope
    if (PropertyExists(DMM_GDT_PR_DMM_MEASURE_RESOLUTION) && PropertyExists(DMM_GDT_PR_DMM_MEASURE_RANGE))
    {
        if (PropertyHasNewValue(DMM_GDT_PR_DMM_MEASURE_RESOLUTION, pin) || PropertyHasNewValue(DMM_GDT_PR_DMM_MEASURE_RANGE, pin))
        {
            FloatS Resolution = GetPropertyValueFloatS(DMM_GDT_PR_DMM_MEASURE_RESOLUTION, pin);    
            FloatS Range = GetPropertyValueFloatS(DMM_GDT_PR_DMM_MEASURE_RANGE, pin);
            
            DMM_MEASURE_SETUP_STRUCT measureSetup(DMM_MEASURE_TASK, Range, Resolution);
            dmmPM->WriteProperty(DMM_PR_MEASURE_SETUP, pin, measureSetup);
        }
    } // End of Keep this ...
}

// The purpose of this method is to perform an operation on the given pins.
// It’s naturally called for one hardware type at a time since the operation buttons are only available in the diagrams
// and those are hardware type specific.
//
void DMM_GDT_Instrument::DoOperation(const PinML& pins, int operation)
{

if (showDebugDmmGdt) {
    printf("\nDMM_GDT_Instrument::DoOperation() : operation %d : Pins = ", operation);
    pins.Print();
}

    switch (operation)
    {
        case DMM_GDT_OP_DMM_INITIALIZE:
        {
            UTL::DMM.Initialize(pins[0]);
if (showDebugDmmGdt) {
            printf("DMM.Initialize => \n");
}
        }
        break;

        case DMM_GDT_OP_DMM_MEASURE_IV:
        {
            FloatM resolutionM(DMM.GetMeasureResolution(pins[0]));
            FloatM rangeM(DMM.GetMeasureRange(pins[0]));
            FloatM result;
            FloatM simResult;
            SITE firstSite(UTL_SiteInfo::GetFirstActiveSite());
if (showDebugDmmGdt) {
            printf("DMM.Measure => range:%g  resolution:%g  result:", (double)rangeM[firstSite], (double)resolutionM[firstSite]);
            result.Print();
}

            DMM.Measure(pins[0], rangeM[firstSite], resolutionM[firstSite], result, simResult);
            FloatM1D resultM1D(pins.GetNumPins(), result);
            SetPropertyValueFloatM1D(DMM_GDT_PR_DMM_MEASURE_DATA, pins, resultM1D);
        }
        break;

        case DMM_GDT_OP_DMM_MEASURE_POWER:
        {       
            FloatM result;
            FloatM simResult;
            DMM.MeasurePower(pins[0], 
                             GetPropertyValueFloatS(DMM_GDT_PR_DMM_MEASURE_FREQUENCY, pins[0]),
                             GetPropertyValueFloatS(DMM_GDT_PR_DMM_MEASURE_LEVEL, pins[0]),
                             result,
                             simResult);
if (showDebugDmmGdt) {
            printf("DMM.Power => frequency:%f  level:%f  result:", 
                   GetPropertyValueFloatS(DMM_GDT_PR_DMM_MEASURE_FREQUENCY, pins[0]),
                   GetPropertyValueFloatS(DMM_GDT_PR_DMM_MEASURE_LEVEL, pins[0]));
            result.Print();
}
            FloatM1D resultM1D(pins.GetNumPins(), result);
            SetPropertyValueFloatM1D(DMM_GDT_PR_DMM_MEASURE_DATA, pins, resultM1D);        // delete one of theses; either _DATA or _RESULT
        }
        break;
    }
}
