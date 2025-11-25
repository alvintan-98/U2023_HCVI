//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// cmpu.cpp
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SYNOPSIS:
// The generic DC power (CPMU) instrument driver defines the APIs for all the CPMU physical instrument drivers.
// The stratigy is to have the generic driver provide the superset of all CPMU functions, and have the phyical 
// drivers ignor APIs that they cannot support.
// This module implements a set of CPMU properties that represent atomic parameters to a CPMU instrument,
// amd a set of APIs that breakdown a users function into property values.  The phyical driver then builds
// a hardware manipulation APIs from the properties.
// The scheme allows for a totally general mapping from user generic APIs to physical APIs (whatever they might be).
// 
// IMPLEMENTATION:
// Data classes:
// CPMU_PR is the set of CPMU properties which represent the values that define the state of any CPMU pin.
// CPMU parameter enums which work with the generic APIs.
// UTL_CPMU class contains the API for unison users.
// Initializes property names and IDs for generic and all physical drivers.
// All generic APIs.
// 
// 2007-11-15 kps
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

#include "cpmu.h"
#include "target_name.h"


const	char *CPMU_VERSION	= BUILD_ID;


namespace UTL {
  UTL_CPMU CPMU; // useless since all methods are static be still define for completeness
}
namespace {
  UTL_PROPERTY_MANAGER* cpmuPropertyManager = NULL;
  UTL_DELAY_MANAGER*    DelayManager = UTL_DELAY_MANAGER::GetDelayManager();
}

void CPMU_DRIVER::Initialize( UTL_DRIVER_MODE driver_mode )
{
    //  Setups
    RegisterPropertyName (CPMU_PR_MEASURE_SETUP,	    "MEASURE_SETUP",    "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);
    RegisterPropertyName (CPMU_PR_FORCE_SETUP, 	    "FORCE_SETUP",      "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_STRUCT_GENERIC_PINML);

    // register property names
    RegisterPropertyName (CPMU_PR_FORCE_TYPE_PM1D,           "FORCE_TYPE",       "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (CPMU_PR_VFORCE_PM1D,               "FORCE_V",          "V",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (CPMU_PR_IFORCE_PM1D,               "FORCE_I",          "A",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (CPMU_PR_VRANGE_PM1D,               "RANGE_V",          "V",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (CPMU_PR_IRANGE_PM1D,               "RANGE_I",          "A",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (CPMU_PR_VCLAMP_MIN_PM1D,           "CLAMP_V_MIN",      "V",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (CPMU_PR_VCLAMP_MAX_PM1D,           "CLAMP_V_MAX",      "V",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (CPMU_PR_ICLAMP_MIN_PM1D,           "CLAMP_I_MIN",      "A",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (CPMU_PR_ICLAMP_MAX_PM1D,           "CLAMP_I_MAX",      "A",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (CPMU_PR_GATE_STATE_PM1D,           "GATE",             "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);

    RegisterPropertyName (CPMU_PR_CONNECT_STATE_PM1D,        "CONNECT_STATE",    "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (CPMU_PR_SWITCH_MODE_PM1D,          "SWITCH_MODE",      "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);

    RegisterPropertyName (CPMU_PR_MEASURE_INITIALIZE_PM1D,   "MEASURE_INITIALIZE","",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);
    RegisterPropertyName (CPMU_PR_CLEAR_MEASUREMENTS_PM1D,   "CLEAR_MEASUREMENTS","",   UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);
    RegisterPropertyName (CPMU_PR_MEASURE_TYPE_PM1D,         "MEASURE_TYPE",     "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (CPMU_PR_MEASURE_MODE_PM1D,         "MEASURE_MODE",     "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_PM1D);
    RegisterPropertyName (CPMU_PR_MEASURE_DELAY_PM1D,        "MEASURE_DELAY",    "s",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (CPMU_PR_MEASURE_METHOD_S,         "MEASURE_METHOD",   "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_ENUM_S);
    RegisterPropertyName (CPMU_PR_INVALID_MEASURE_VALUE_PM1D,"INVALID_MEASURE_VALUE","",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);

    RegisterPropertyName (CPMU_PR_MEASURED_PM1D,             "MEASURED",         "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (CPMU_PR_MEASURED_PM2D,             "MEASURED 2D",      "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM2D);
    RegisterPropertyName (CPMU_PR_VMEASURED_RANGE_PM1D,      "MEASURED_V_RANGE", "V",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (CPMU_PR_IMEASURED_RANGE_PM1D,      "MEASURED_I_RANGE", "A",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (CPMU_PR_MEASURED_SAMPLES_PM1D,     "MEASURED_SAMPLES", "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_PM1D);
    RegisterPropertyName (CPMU_PR_MEASURED_V_AVERAGE_PM1D,   "MEASURED_V_AVERAGE","V",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (CPMU_PR_MEASURED_I_AVERAGE_PM1D,   "MEASURED_V_AVERAGE","V",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM1D);
    RegisterPropertyName (CPMU_PR_MEASURED_V_SAMPLE_PM2D,    "MEASURED_V_SAMPLE", "V",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM2D); //cannot have cache
    RegisterPropertyName (CPMU_PR_MEASURED_I_SAMPLE_PM2D,    "MEASURED_V_SAMPLE", "V",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_FLOAT_PM2D); //cannot have cache

    RegisterPropertyName (CPMU_PR_INITIALIZE, 	    	    "INITIALIZE", 		"",    UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_INT_GENERIC_PINML);

    RegisterPropertyName (CPMU_PR_DEBUG_TRACE_S,            "TRACE",            "",     UTL_PROPERTY_TYPE_INTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_S);
    RegisterPropertyName (CPMU_PR_DEBUG_TRACE_M1D,          "TRACE_PER_PIN",    "",     UTL_PROPERTY_TYPE_EXTERNAL, UTL_PROPERTY_VALUE_UNSIGNED_M1D);
    cpmuPropertyManager = GetPropertyManager();

	//	register the new fangle GDT panel 
	//
    //	RegisterGDTInstrument( new CPMU_GDT_Instrument( "CPMU" ) );
};


UTL_CPMU::UTL_CPMU( void )
{
	//	printf ( "    Found the ctor for UTL_CPMU\n" );
}

UTL_CPMU::~UTL_CPMU( void )
{
	//	printf ( "    Called the dtor for UTL_CPMU\n" );
}

//-------------------------------------------------------------------------------------------------
//
// Start of Generic API
//
//-------------------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------------------
// Connect - GetConnectState
//-------------------------------------------------------------------------------------------------
void UTL_CPMU::Connect (const PinML& Pins)
{
    IDRIVER_TRACE();
    int numpins = Pins.GetNumPins();
    ConnectStateM1D conM1D(numpins, CONNECT_ON);
    cpmuPropertyManager->WriteProperty(CPMU_PR_CONNECT_STATE_PM1D, Pins, conM1D);
}

// Connect Get
ConnectStateM1D UTL_CPMU::GetConnectState (const PinML& Pins)
{
    IDRIVER_TRACE();
    int numpins = Pins.GetNumPins();
    //    IntM1D conM1D(numpins, int(CONNECT_OFF));
    ConnectStateM1D conM1D  (numpins, CONNECT_OFF);
    cpmuPropertyManager->GetProperty(CPMU_PR_CONNECT_STATE_PM1D, Pins, conM1D);
    return conM1D;
}

ConnectStateM  UTL_CPMU::GetConnectState (const PinM& Pins)
{
    return (GetConnectState((PinML)Pins))[0];
}

void UTL_CPMU::Disconnect (const PinML& Pins)
{   // Should we leave mode alone and just disconnect the path ?
    IDRIVER_TRACE();
    ConnectStateM1D conM1D   (Pins.GetNumPins(), CONNECT_OFF);
    cpmuPropertyManager->WriteProperty(CPMU_PR_CONNECT_STATE_PM1D, Pins, conM1D);
}

//-------------------------------------------------------------------------------------------------
// Gate - GetGateState
//-------------------------------------------------------------------------------------------------
void UTL_CPMU::Gate (const PinML& Pins, const VIGateStateM& State)
{
    IDRIVER_TRACE();
    VIGateStateM1D gateStateM1D (Pins.GetNumPins(), State);
    cpmuPropertyManager->WriteProperty(CPMU_PR_GATE_STATE_PM1D, Pins, gateStateM1D);
}
void UTL_CPMU::Gate (const PinML& Pins, const VIGateStateM1D& State)
{
    IDRIVER_TRACE();
    cpmuPropertyManager->WriteProperty(CPMU_PR_GATE_STATE_PM1D, Pins, State);
}
VIGateStateM   UTL_CPMU::GetGateState   (const PinM& Pins)
{
    return (GetGateState((PinML)Pins))[0];
}

VIGateStateM1D   UTL_CPMU::GetGateState   (const PinML& Pins)
{
    IDRIVER_TRACE();
    VIGateStateM1D gateStateM1D  (Pins.GetNumPins());
    cpmuPropertyManager->GetProperty(CPMU_PR_GATE_STATE_PM1D, Pins, gateStateM1D);
    return gateStateM1D;
}

//-------------------------------------------------------------------------------------------------
// SetSwitchMode - GetSwitchMode
//-------------------------------------------------------------------------------------------------
void UTL_CPMU::SetSwitchMode   (const PinML& Pins, const VISwitchModeM& Mode)
{
    IDRIVER_TRACE();
    VISwitchModeM1D modeM1D (Pins.GetNumPins(), Mode);
    cpmuPropertyManager->WriteProperty(CPMU_PR_SWITCH_MODE_PM1D, Pins, modeM1D);
}

void UTL_CPMU::SetSwitchMode   (const PinML& Pins, const VISwitchModeM1D& Mode)
{
    IDRIVER_TRACE();
    cpmuPropertyManager->WriteProperty(CPMU_PR_SWITCH_MODE_PM1D, Pins, Mode);
}


VISwitchModeM1D  UTL_CPMU::GetSwitchMode  (const PinML& Pins)
{
    IDRIVER_TRACE();
    VISwitchModeM1D switchModeM1D  (Pins.GetNumPins());
    cpmuPropertyManager->GetProperty(CPMU_PR_SWITCH_MODE_PM1D, Pins, switchModeM1D);
    return switchModeM1D;
}

VISwitchModeM  UTL_CPMU::GetSwitchMode  (const PinM& Pins)
{
    IDRIVER_TRACE();
    return (GetSwitchMode((PinML)Pins))[0];;
}

// Clamps  =================================================================
//-------------------------------------------------------------------------------------------------
// SetClampsI
//-------------------------------------------------------------------------------------------------

BoolM UTL_CPMU::SetClampsI (const PinM& Pins, const FloatM& Iclamp)
    {
    FloatM1D IclampM1D (1, Iclamp);
    return SetClampsI (Pins, IclampM1D, -IclampM1D)[0]; 
    }

BoolM1D UTL_CPMU::SetClampsI  (const PinML& Pins, const FloatM& Iclamp)
    {
    FloatM1D IclampM1D (Pins.GetNumPins(), Iclamp);
    return SetClampsI (Pins, IclampM1D, -IclampM1D);
    }

BoolM1D UTL_CPMU::SetClampsI  (const PinML& Pins, const FloatM1D& Iclamp)
    {
    return SetClampsI (Pins, Iclamp, -Iclamp);
    }

BoolM UTL_CPMU::SetClampsI (const PinM& Pins, const FloatM& Imax, const FloatM& Imin)
    {
    FloatM1D ImaxM1D (1, Imax);
    FloatM1D IminM1D (1, Imin);
    return SetClampsI (Pins, ImaxM1D, IminM1D)[0];
    }
	
BoolM1D UTL_CPMU::SetClampsI  (const PinML& Pins, const FloatM& Imax, const FloatM& Imin)
    {
    FloatM1D ImaxM1D (Pins.GetNumPins(), Imax);
    FloatM1D IminM1D (Pins.GetNumPins(), Imin);
    return SetClampsI (Pins, ImaxM1D, IminM1D);
    }

BoolM1D UTL_CPMU::SetClampsI  (const PinML& Pins, const FloatM1D& Imax, const FloatM1D& Imin)
    {
    IDRIVER_TRACE();  
    IntM1D dummy (Pins.GetNumPins());
    BoolM1D success (Pins.GetNumPins());

    cpmuPropertyManager->WriteProperty(CPMU_PR_FORCE_SETUP, Pins,
                UTL_CPMU_FORCE_SETUP_STRUCT(UTL_CPMU_SET_ICLAMPS_TASK, Imax, Imin, success));

    return success;   
    }

//-------------------------------------------------------------------------------------------------
// SetClampsV
//-------------------------------------------------------------------------------------------------
BoolM UTL_CPMU::SetClampsV (const PinM& Pins, const FloatM& Vmax, const FloatM& Vmin)
    {
    FloatM1D VmaxM1D (1, Vmax);
    FloatM1D VminM1D (1, Vmin);
    return SetClampsV (Pins, VmaxM1D, VminM1D)[0];
    }

BoolM1D UTL_CPMU::SetClampsV  (const PinML& Pins, const FloatM& Vmax, const FloatM& Vmin)
    {
    FloatM1D VmaxM1D (Pins.GetNumPins(), Vmax);
    FloatM1D VminM1D (Pins.GetNumPins(), Vmin);
    return SetClampsV (Pins, VmaxM1D, VminM1D);
    }

BoolM1D UTL_CPMU::SetClampsV  (const PinML& Pins, const FloatM1D& Vmax, const FloatM1D& Vmin)
    {
    IDRIVER_TRACE();  
    IntM1D dummy (Pins.GetNumPins());
    BoolM1D success (Pins.GetNumPins());

    cpmuPropertyManager->WriteProperty(CPMU_PR_FORCE_SETUP, Pins,
           UTL_CPMU_FORCE_SETUP_STRUCT(UTL_CPMU_SET_VCLAMPS_TASK, Vmax, Vmin, success));

    return success;   
    }

//-------------------------------------------------------------------------------------------------
// GetClampImax
//-------------------------------------------------------------------------------------------------
FloatM UTL_CPMU::GetClampImax    (const PinM& Pins)
{
    IDRIVER_TRACE();    
    FloatM1D clampM1D  (1);
    cpmuPropertyManager->GetProperty(CPMU_PR_ICLAMP_MAX_PM1D, Pins, clampM1D);
    return clampM1D[0];
}

FloatM1D UTL_CPMU::GetClampImax    (const PinML& Pins)
{
    IDRIVER_TRACE(); 
    FloatM1D clampM1D (Pins.GetNumPins());
    cpmuPropertyManager->GetProperty(CPMU_PR_ICLAMP_MAX_PM1D, Pins, clampM1D);
    return clampM1D;
}

//-------------------------------------------------------------------------------------------------
// GetClampImin
//-------------------------------------------------------------------------------------------------
FloatM UTL_CPMU::GetClampImin    (const PinM& Pins)
{
    IDRIVER_TRACE();    
    FloatM1D clampM1D  (1);
    cpmuPropertyManager->GetProperty(CPMU_PR_ICLAMP_MIN_PM1D, Pins, clampM1D);
    return clampM1D[0];
}

FloatM1D UTL_CPMU::GetClampImin    (const PinML& Pins)
{
    IDRIVER_TRACE(); 
    FloatM1D clampM1D (Pins.GetNumPins());
    cpmuPropertyManager->GetProperty(CPMU_PR_ICLAMP_MIN_PM1D, Pins, clampM1D);
    return clampM1D;
}

//-------------------------------------------------------------------------------------------------
// GetClampVmax
//-------------------------------------------------------------------------------------------------
FloatM UTL_CPMU::GetClampVmax    (const PinM& Pins)
{
    IDRIVER_TRACE();  
    FloatM1D clampM1D  (1);
    cpmuPropertyManager->GetProperty(CPMU_PR_VCLAMP_MAX_PM1D, Pins, clampM1D);
    return clampM1D[0];
}

FloatM1D UTL_CPMU::GetClampVmax    (const PinML& Pins)
{
    IDRIVER_TRACE();    
    FloatM1D clampM1D (Pins.GetNumPins());
    cpmuPropertyManager->GetProperty(CPMU_PR_VCLAMP_MAX_PM1D, Pins, clampM1D);
    return clampM1D;
}

//-------------------------------------------------------------------------------------------------
// GetClampVmin
//-------------------------------------------------------------------------------------------------
FloatM UTL_CPMU::GetClampVmin  (const PinM& Pins)
{
    IDRIVER_TRACE();     
    FloatM1D clampM1D (1);
    cpmuPropertyManager->GetProperty(CPMU_PR_VCLAMP_MIN_PM1D, Pins, clampM1D);
    return clampM1D[0];
}

FloatM1D UTL_CPMU::GetClampVmin    (const PinML& Pins)
{
    IDRIVER_TRACE();      
    FloatM1D clampM1D  (Pins.GetNumPins());
    cpmuPropertyManager->GetProperty(CPMU_PR_VCLAMP_MIN_PM1D, Pins, clampM1D);
    return clampM1D;
}


// Force ==============================================================
//-------------------------------------------------------------------------------------------------
// ForceV
//-------------------------------------------------------------------------------------------------
void UTL_CPMU::ForceV (const PinML& Pins, const FloatM& Vforce)
    {
    FloatM1D VforceM1D (Pins.GetNumPins(), Vforce);
    ForceV(Pins, VforceM1D, VforceM1D);
    }

void UTL_CPMU::ForceV (const PinML& Pins, const FloatM1D& Vforce)
    {
    //    ForceV(Pins, Vforce, Vforce);
    IDRIVER_TRACE();
    cpmuPropertyManager->WriteProperty(CPMU_PR_FORCE_SETUP, Pins,
                                       UTL_CPMU_FORCE_SETUP_STRUCT(UTL_CPMU_FORCEV_TASK, Vforce, Vforce));
    }

void UTL_CPMU::ForceV (const PinML& Pins, const FloatM& Vforce, const FloatM& Vrange)
    {
    FloatM1D VforceM1D (Pins.GetNumPins(), Vforce);
    FloatM1D VrangeM1D   (Pins.GetNumPins(), Vrange);
    ForceV(Pins, VforceM1D, VrangeM1D);
    }

void UTL_CPMU::ForceV (const PinML& Pins, const FloatM1D& Vforce, const FloatM1D& Vrange)
    {
    IDRIVER_TRACE();
    cpmuPropertyManager->WriteProperty(CPMU_PR_FORCE_SETUP, Pins,
                     UTL_CPMU_FORCE_SETUP_STRUCT(UTL_CPMU_FORCEV_RANGE_TASK, Vforce, Vrange));
    }

//-------------------------------------------------------------------------------------------------
// ForceI
//-------------------------------------------------------------------------------------------------
void UTL_CPMU::ForceI (const PinML& Pins, const FloatM& Iforce)
    {
    FloatM1D IforceM1D (Pins.GetNumPins(), Iforce);
    ForceI (Pins, IforceM1D);
    }

void UTL_CPMU::ForceI (const PinML& Pins, const FloatM1D& Iforce)
    {
    IDRIVER_TRACE();
    cpmuPropertyManager->WriteProperty(CPMU_PR_FORCE_SETUP,Pins,
                 UTL_CPMU_FORCE_SETUP_STRUCT(UTL_CPMU_FORCEI_TASK, Iforce));
    }

void UTL_CPMU::ForceI (const PinML& Pins, const FloatM& Iforce, const FloatM& Irange)
    {
    FloatM1D IforceM1D (Pins.GetNumPins(), Iforce);
    FloatM1D IrangeM1D   (Pins.GetNumPins(), Irange);
    ForceI (Pins, IforceM1D, IrangeM1D);
    }

void UTL_CPMU::ForceI (const PinML& Pins, const FloatM1D& Iforce, const FloatM1D& Irange)
    {
    IDRIVER_TRACE();
    cpmuPropertyManager->WriteProperty(CPMU_PR_FORCE_SETUP,Pins,
                 UTL_CPMU_FORCE_SETUP_STRUCT(UTL_CPMU_FORCEI_RANGE_TASK, Iforce, Irange));
    }

//--------------------------------------------------------------------------------
// Force Execute Sequence (M, M1D, PinML, PinM1D) 3 each
//-------------------------------------------------------------------------------------------------
// These composite statements allow all force parameters to be programmed with a single call.
//-------------------------------------------------------------------------------------------------
BoolM UTL_CPMU::Force (const PinM& Pins, const VIForceTypeS& ForceType, const FloatM& ForceValue,
                       const FloatM& ForceRange, const FloatM& ClampValue)
    {
    FloatM1D ForceValueM1D  (1, ForceValue);
    FloatM1D ForceRangeM1D      (1, ForceRange);
    FloatM1D ClampValueM1D      (1, ClampValue);
    return  Force (Pins, ForceType, ForceValueM1D, ForceRangeM1D, ClampValueM1D, -ClampValueM1D)[0];
    }

BoolM1D UTL_CPMU::Force (const PinML& Pins, const VIForceTypeS& ForceType, const FloatM& ForceValue,
                         const FloatM& ForceRange, const FloatM& ClampValue)
    {
    int numPins = Pins.GetNumPins();
    FloatM1D ForceValueM1D  (numPins, ForceValue);
    FloatM1D ForceRangeM1D      (numPins, ForceRange);
    FloatM1D ClampValueM1D      (numPins, ClampValue);
    return Force (Pins, ForceType, ForceValueM1D, ForceRangeM1D, ClampValueM1D, -ClampValueM1D);
    }

BoolM1D UTL_CPMU::Force (const PinML& Pins, const VIForceTypeS& ForceType, const FloatM1D& ForceValue,
                         const FloatM1D& ForceRange, const FloatM1D& ClampValue)
    {
    return Force (Pins, ForceType, ForceValue, ForceRange, ClampValue, -ClampValue);
    }

BoolM UTL_CPMU::Force (const PinM& Pins, const VIForceTypeS& ForceType, const FloatM& ForceValue,
                       const FloatM& ForceRange, const FloatM& ClampMaxValue, const FloatM& ClampMinValue)
    {
    FloatM1D ForceValueM1D  (1, ForceValue);
    FloatM1D ForceRangeM1D      (1, ForceRange);
    FloatM1D ClampMaxValueM1D   (1, ClampMaxValue);
    FloatM1D ClampMinValueM1D   (1, ClampMinValue);
    return Force (Pins, ForceType, ForceValueM1D, ForceRangeM1D, ClampMaxValueM1D, ClampMinValueM1D)[0];
    }

BoolM1D UTL_CPMU::Force (const PinML& Pins, const VIForceTypeS& ForceType, const FloatM& ForceValue,
                         const FloatM& ForceRange, const FloatM& ClampMaxValue, const FloatM& ClampMinValue)
    {
    int numPins = Pins.GetNumPins();
    FloatM1D ForceValueM1D  (numPins, ForceValue);
    FloatM1D ForceRangeM1D      (numPins, ForceRange);
    FloatM1D ClampMaxValueM1D   (numPins, ClampMaxValue);
    FloatM1D ClampMinValueM1D   (numPins, ClampMinValue);
    return Force (Pins, ForceType, ForceValueM1D, ForceRangeM1D, ClampMaxValueM1D, ClampMinValueM1D);
    }

BoolM1D UTL_CPMU::Force (const PinML& Pins, const VIForceTypeS& ForceType, const FloatM1D& ForceValue,
                         const FloatM1D& ForceRange, const FloatM1D& ClampMaxValue,
                         const FloatM1D& ClampMinValue)
    {
    IDRIVER_TRACE();
    int numPins = Pins.GetNumPins();
    BoolM1D success (numPins);
    success = true; 
    if (ForceType == VI_FORCE_V)
         cpmuPropertyManager->WriteProperty(CPMU_PR_FORCE_SETUP, Pins,
                            UTL_CPMU_FORCE_SETUP_STRUCT(UTL_CPMU_FORCEV_SETUP_TASK,
                            ForceValue, ForceRange, ClampMaxValue, ClampMinValue, success)); 
    else
         cpmuPropertyManager->WriteProperty(CPMU_PR_FORCE_SETUP, Pins,
                            UTL_CPMU_FORCE_SETUP_STRUCT (UTL_CPMU_FORCEI_SETUP_TASK,
                            ForceValue, ForceRange, ClampMaxValue, ClampMinValue, success));
    return (success);
}

//--------------------------------------------------------------------------------
// Force Meas Execute Sequence
//-------------------------------------------------------------------------------------------------
// These composite statements allow all force & measure parameters to be programmed with a single call.
//-------------------------------------------------------------------------------------------------

BoolM UTL_CPMU::Force (const PinM& pin, const VIForceTypeS& ForceType, const FloatM& ForceValue,
                       const FloatM& ForceRange, const FloatM& MeasureRange, const FloatM& ClampMaxValue,
                       const FloatM& ClampMinValue, VIForceControlS& ForceControl)
{
    FloatM1D ForceValueM1D  (1, ForceValue);
    FloatM1D ForceRangeM1D      (1, ForceRange);
    FloatM1D MeasureRangeM1D  (1, MeasureRange);
    FloatM1D ClampMaxValueM1D   (1, ClampMaxValue);
    FloatM1D ClampMinValueM1D   (1, ClampMinValue);
    return Force (pin, ForceType, ForceValueM1D, ForceRangeM1D, MeasureRangeM1D, ClampMaxValueM1D,
                  ClampMinValueM1D,ForceControl)[0];

}

BoolM1D UTL_CPMU::Force (const PinML& pins, const VIForceTypeS& ForceType, const FloatM& ForceValue,
                         const FloatM& ForceRange, const FloatM& MeasureRange, const FloatM& ClampMaxValue,
                         const FloatM& ClampMinValue, VIForceControlS& ForceControl)
{
    int numPins = pins.GetNumPins();
    FloatM1D ForceValueM1D  (numPins, ForceValue);
    FloatM1D ForceRangeM1D      (numPins, ForceRange);
    FloatM1D MeasureRangeM1D  (numPins, MeasureRange);
    FloatM1D ClampMaxValueM1D   (numPins, ClampMaxValue);
    FloatM1D ClampMinValueM1D   (numPins, ClampMinValue);
    return Force (pins, ForceType, ForceValueM1D, ForceRangeM1D, MeasureRangeM1D, ClampMaxValueM1D,
                  ClampMinValueM1D, ForceControl);
}

BoolM1D UTL_CPMU::Force (const PinML& pins, const VIForceTypeS& ForceType, const FloatM1D& ForceValue,
                         const FloatM1D& ForceRange, const FloatM1D& MeasureRange, const FloatM1D& ClampMaxValue,
                         const FloatM1D& ClampMinValue, VIForceControlS& ForceControl)
    {
    IDRIVER_TRACE();
    int numPins = pins.GetNumPins();
    BoolM1D success (numPins);
    success = true; 
    if(ForceControl == VI_FORCE_APPLY || ForceControl == VI_FORCE_REMOVE ||ForceControl == VI_FORCE_DISABLE )
	{//will gate off, connect, force and gate on 
        Gate (pins, VIGateStateM(VI_GATE_OFF_LOZ) ); 
        DelayManager->WaitForSystem();
        DelayManager->WaitForUser();
	}
    
    if(ForceControl == VI_FORCE_APPLY || ForceControl == VI_FORCE_CONNECT)
	{
        Connect (pins);	
        if( ForceControl == VI_FORCE_CONNECT)  //wait for all delays
            {
            DelayManager->WaitForSystem();
            DelayManager->WaitForUser();
            }
	}
    
    
    //measure range
    if (ForceType == VI_FORCE_V)
        {
        // Do the Measure range first because it limits the clamp values.
        SetMeasureIRange(pins, MeasureRange);

        cpmuPropertyManager->WriteProperty(CPMU_PR_FORCE_SETUP, pins, UTL_CPMU_FORCE_SETUP_STRUCT
                                           (UTL_CPMU_FORCEV_MEAS_SETUP_TASK, ForceValue, ForceRange,
                                            ClampMaxValue, ClampMinValue, MeasureRange, success )); 
        }
    else
        {
        // Do the Measure range first because it limits the clamp values.
        SetMeasureVRange(pins, MeasureRange);

        cpmuPropertyManager->WriteProperty(CPMU_PR_FORCE_SETUP, pins,  UTL_CPMU_FORCE_SETUP_STRUCT
                                          (UTL_CPMU_FORCEI_SETUP_TASK, ForceValue, ForceRange,
                                           ClampMaxValue, ClampMinValue, MeasureRange, success)); 
        }
    
    if(ForceControl == VI_FORCE_APPLY || ForceControl == VI_FORCE_ENABLE)
        {
        Gate (pins, VIGateStateM(VI_GATE_ON) );
        //will Wait for all queded system delays  
        }
    if(ForceControl == VI_FORCE_REMOVE)
        {
        Disconnect (pins);
        }
    
    return success;
    }



//-------------------------------------------------------------------------------------------------
// GetForceV
//-------------------------------------------------------------------------------------------------
FloatM UTL_CPMU::GetForceV (const PinM& Pins)
{
    IDRIVER_TRACE();
    FloatM1D forceM1D  (1);
    cpmuPropertyManager->GetProperty(CPMU_PR_VFORCE_PM1D, Pins, forceM1D);    
    return forceM1D[0];
}

FloatM1D UTL_CPMU::GetForceV (const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D forceM1D  (Pins.GetNumPins());
    cpmuPropertyManager->GetProperty(CPMU_PR_VFORCE_PM1D, Pins, forceM1D);
    return forceM1D;
}

//-------------------------------------------------------------------------------------------------
// GetForceVRange
//-------------------------------------------------------------------------------------------------
FloatM UTL_CPMU::GetForceVRange (const PinM& Pins)
{
    IDRIVER_TRACE();
    FloatM1D rangeM1D  (1);
    cpmuPropertyManager->GetProperty(CPMU_PR_VRANGE_PM1D, Pins, rangeM1D);
    return rangeM1D[0];
}

FloatM1D UTL_CPMU::GetForceVRange (const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D rangeM1D  (Pins.GetNumPins());
    cpmuPropertyManager->GetProperty(CPMU_PR_VRANGE_PM1D, Pins, rangeM1D);
    return rangeM1D;
}

//-------------------------------------------------------------------------------------------------
// GetForceI
//-------------------------------------------------------------------------------------------------
FloatM UTL_CPMU::GetForceI (const PinM& Pins)
{
    IDRIVER_TRACE();
    FloatM1D forceM1D  (1);
    cpmuPropertyManager->GetProperty(CPMU_PR_IFORCE_PM1D, Pins, forceM1D);
    return forceM1D[0];
}
FloatM1D UTL_CPMU::GetForceI (const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D forceM1D  (Pins.GetNumPins());
    cpmuPropertyManager->GetProperty(CPMU_PR_IFORCE_PM1D, Pins, forceM1D);
    return forceM1D;
}

//-------------------------------------------------------------------------------------------------
// GetForceIRange
//-------------------------------------------------------------------------------------------------
FloatM UTL_CPMU::GetForceIRange (const PinM& Pins)
{
    IDRIVER_TRACE();
    FloatM1D rangeM1D  (1);
    cpmuPropertyManager->GetProperty(CPMU_PR_IRANGE_PM1D, Pins, rangeM1D);    
    return rangeM1D[0];
}

FloatM1D UTL_CPMU::GetForceIRange (const PinML& Pins)
{
    IDRIVER_TRACE(); 
    FloatM1D rangeM1D  (Pins.GetNumPins());
    cpmuPropertyManager->GetProperty(CPMU_PR_IRANGE_PM1D, Pins, rangeM1D);    
    return rangeM1D;
}

//-------------------------------------------------------------------------------------------------
// GetForceType
//-------------------------------------------------------------------------------------------------
VIForceTypeM  UTL_CPMU::GetForceType(const PinM& Pins)
    {
    IDRIVER_TRACE();
    VIForceTypeM1D typeM1D (1);
    IntM1D typeIntM1D (1);
    cpmuPropertyManager->GetProperty(CPMU_PR_FORCE_TYPE_PM1D, Pins, typeM1D);  
    return typeM1D[0];
    }

VIForceTypeM1D  UTL_CPMU::GetForceType(const PinML& Pins)
    {
    IDRIVER_TRACE();  
    VIForceTypeM1D typeM1D (Pins.GetNumPins());
    IntM1D typeIntM1D (Pins.GetNumPins());
    cpmuPropertyManager->GetProperty(CPMU_PR_FORCE_TYPE_PM1D, Pins, typeM1D);  
    return typeM1D;
    }

//################################################################################
// Measure
//################################################################################
//-------------------------------------------------------------------------------------------------
// SetInvalidMeasureValue
//-------------------------------------------------------------------------------------------------
void UTL_CPMU::SetInvalidMeasureValue (const PinML& Pins, const FloatM& Value)
{
    IDRIVER_TRACE();      
    FloatM1D ValueM1D (Pins.GetNumPins(), Value);
    cpmuPropertyManager->WriteProperty(CPMU_PR_INVALID_MEASURE_VALUE_PM1D, Pins, ValueM1D);
}

void UTL_CPMU::SetInvalidMeasureValue (const PinML& Pins, const FloatM1D& Value)
{
    IDRIVER_TRACE();
    cpmuPropertyManager->WriteProperty(CPMU_PR_INVALID_MEASURE_VALUE_PM1D, Pins, Value);
}                                     

//-------------------------------------------------------------------------------------------------
// GetInvalidMeasureValue
//-------------------------------------------------------------------------------------------------
FloatM UTL_CPMU::GetInvalidMeasureValue (const PinM& Pins)
{
    IDRIVER_TRACE();
    FloatM1D iValueM1D  (1);
    cpmuPropertyManager->GetProperty(CPMU_PR_INVALID_MEASURE_VALUE_PM1D, Pins, iValueM1D);
    return iValueM1D[0];
}

FloatM1D UTL_CPMU::GetInvalidMeasureValue (const PinML& Pins)
{
    IDRIVER_TRACE();
    FloatM1D iValueM1D  (Pins.GetNumPins());
    cpmuPropertyManager->GetProperty(CPMU_PR_INVALID_MEASURE_VALUE_PM1D, Pins, iValueM1D);
    return iValueM1D;
}

//-------------------------------------------------------------------------------------------------
// SetMeasureVRange
//-------------------------------------------------------------------------------------------------
void UTL_CPMU::SetMeasureVRange (const PinML& Pins, const FloatM& Vrange)
{
    FloatM1D VrangeM1D (Pins.GetNumPins(), Vrange);
    SetMeasureVRange(Pins, VrangeM1D);
}

void UTL_CPMU::SetMeasureVRange (const PinML& Pins, const FloatM1D& Vrange)
{
    IDRIVER_TRACE();   
    cpmuPropertyManager->WriteProperty(CPMU_PR_MEASURE_SETUP, Pins,
                     UTL_CPMU_MEASURE_SETUP_STRUCT(UTL_CPMU_MEASURE_VRANGE_TASK, Vrange));
}

//-------------------------------------------------------------------------------------------------
// GetMeasureVRange
//-------------------------------------------------------------------------------------------------
FloatM UTL_CPMU::GetMeasureVRange    (const PinM& Pins)
{
    IDRIVER_TRACE();    
    FloatM1D VrangeM1D  (1);
    cpmuPropertyManager->GetProperty(CPMU_PR_VMEASURED_RANGE_PM1D, Pins, VrangeM1D);
    return VrangeM1D[0];
}

FloatM1D UTL_CPMU::GetMeasureVRange    (const PinML& Pins)
{
    IDRIVER_TRACE();  
    FloatM1D VrangeM1D  (Pins.GetNumPins());
    cpmuPropertyManager->GetProperty(CPMU_PR_VMEASURED_RANGE_PM1D, Pins, VrangeM1D);
    return VrangeM1D;
}

//-------------------------------------------------------------------------------------------------
// SetMeasureIRange
//-------------------------------------------------------------------------------------------------
void UTL_CPMU::SetMeasureIRange (const PinML& Pins, const FloatM& Irange)
{
    FloatM1D IrangeM1D (Pins.GetNumPins(), Irange);
    SetMeasureIRange(Pins, IrangeM1D);
}

void UTL_CPMU::SetMeasureIRange (const PinML& Pins, const FloatM1D& Irange)
{
    IDRIVER_TRACE();  
    cpmuPropertyManager->WriteProperty(CPMU_PR_MEASURE_SETUP, Pins,
                     UTL_CPMU_MEASURE_SETUP_STRUCT(UTL_CPMU_MEASURE_IRANGE_TASK, Irange));
}

//-------------------------------------------------------------------------------------------------
// GetMeasureIRange
//-------------------------------------------------------------------------------------------------
FloatM UTL_CPMU::GetMeasureIRange (const PinM& Pins)
{
    IDRIVER_TRACE();    
    FloatM1D IrangeM1D  (1);
    cpmuPropertyManager->GetProperty(CPMU_PR_IMEASURED_RANGE_PM1D, Pins, IrangeM1D);
    return IrangeM1D[0];    
}

FloatM1D UTL_CPMU::GetMeasureIRange (const PinML& Pins)
{
    IDRIVER_TRACE();  
    FloatM1D IrangeM1D  (Pins.GetNumPins());
    cpmuPropertyManager->GetProperty(CPMU_PR_IMEASURED_RANGE_PM1D, Pins, IrangeM1D);
    return IrangeM1D;    
}

//-------------------------------------------------------------------------------------------------
// SetMeasureSamples
//-------------------------------------------------------------------------------------------------
void UTL_CPMU::SetMeasureSamples (const PinML& Pins, const UnsignedM& Samples)
{
    UnsignedM1D SamplesM1D (Pins.GetNumPins(), Samples);
    SetMeasureSamples (Pins, SamplesM1D);
}

void UTL_CPMU::SetMeasureSamples (const PinML& Pins, const UnsignedM1D& Samples)
{
    IDRIVER_TRACE();   
    cpmuPropertyManager->WriteProperty(CPMU_PR_MEASURE_SETUP, Pins,
                     UTL_CPMU_MEASURE_SETUP_STRUCT(UTL_CPMU_MEASURE_SAMPLES_TASK, Samples));
}

//-------------------------------------------------------------------------------------------------
// GetMeasureSamples
//-------------------------------------------------------------------------------------------------
UnsignedM UTL_CPMU::GetMeasureSamples (const PinM& Pins)
{
    IDRIVER_TRACE();   
    UnsignedM1D samplesM1D  (1);
    cpmuPropertyManager->GetProperty(CPMU_PR_MEASURED_SAMPLES_PM1D, Pins, samplesM1D); 
    return samplesM1D[0];
}

UnsignedM1D UTL_CPMU::GetMeasureSamples (const PinML& Pins)
{
    IDRIVER_TRACE();   
    UnsignedM1D samplesM1D (Pins.GetNumPins());
    cpmuPropertyManager->GetProperty(CPMU_PR_MEASURED_SAMPLES_PM1D, Pins, samplesM1D); 
    return samplesM1D;    
}

//-------------------------------------------------------------------------------------------------
// SetMeasureDelay
//-------------------------------------------------------------------------------------------------
void UTL_CPMU::SetMeasureDelay (const PinML& Pins, const FloatM& Delay)
    {
    FloatM1D DelayM1D (Pins.GetNumPins());

    // Allow user to program UTL_VOID to get smallest delay.

    if (Delay == UTL_VOID)
        DelayM1D = FloatM(0.00000504);
    else 
        DelayM1D = Delay;

    SetMeasureDelay (Pins, DelayM1D);
    }

void UTL_CPMU::SetMeasureDelay (const PinML& Pins, const FloatM1D& Delay)
    {
    IDRIVER_TRACE();   
    FloatM1D DelayM1D (Pins.GetNumPins());

    // Allow user to program UTL_VOID to get smallest delay.
    if (Delay == UTL_VOID)
        DelayM1D = FloatM(0.00000504);
    else 
        DelayM1D = Delay;

    cpmuPropertyManager->WriteProperty(CPMU_PR_MEASURE_SETUP, Pins,
                     UTL_CPMU_MEASURE_SETUP_STRUCT(UTL_CPMU_MEASURE_DELAY_TASK,
                     UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID,
                     UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, DelayM1D));
    }

//-------------------------------------------------------------------------------------------------
// GetMeasureDelay
//-------------------------------------------------------------------------------------------------
FloatM UTL_CPMU::GetMeasureDelay (const PinM& Pins)
{
    IDRIVER_TRACE();    
    FloatM1D DelayM1D  (1);
    cpmuPropertyManager->GetProperty(CPMU_PR_MEASURE_DELAY_PM1D, Pins, DelayM1D);
    return DelayM1D[0];
}

FloatM1D UTL_CPMU::GetMeasureDelay (const PinML& Pins)
{
    IDRIVER_TRACE();    
    FloatM1D DelayM1D(Pins.GetNumPins());
    cpmuPropertyManager->GetProperty(CPMU_PR_MEASURE_DELAY_PM1D, Pins, DelayM1D);
    return DelayM1D;    
}

//-------------------------------------------------------------------------------------------------
// SetMeasureMethod
//-------------------------------------------------------------------------------------------------
void UTL_CPMU::SetMeasureMethod (const MeasureMethodS& Method)
{
    IDRIVER_TRACE();   
    cpmuPropertyManager->WriteProperty(CPMU_PR_MEASURE_METHOD_S, Method);
}


//-------------------------------------------------------------------------------------------------
// GetMeasureMethod
//-------------------------------------------------------------------------------------------------
MeasureMethodS UTL_CPMU::GetMeasureMethod ()
{
    IDRIVER_TRACE();    
    MeasureMethodS method;
    cpmuPropertyManager->GetProperty(CPMU_PR_MEASURE_METHOD_S, method);
    return method;
}


//-------------------------------------------------------------------------------------------------
// InitializeMeasure
// initializes the measure setup with the default values
//-------------------------------------------------------------------------------------------------
void UTL_CPMU::InitializeMeasure (const PinML& Pins)
    {
    IDRIVER_TRACE();        
    SetInvalidMeasureValue  (Pins, UTL_FAIL_VALUE);

    int numpins = Pins.GetNumPins();
    FloatM1D range(numpins, 0.0);             // Set to actual max when validate is fixed
    FloatM1D delay(numpins, 0.00000012 * 42);
    UnsignedM1D samples(numpins, 1);

    cpmuPropertyManager->WriteProperty(CPMU_PR_MEASURE_SETUP, Pins,
                     UTL_CPMU_MEASURE_SETUP_STRUCT(UTL_CPMU_MEASURE_INITIALIZE_TASK,
                     MEASURE_PARALLEL,  range, samples,delay));
    }


//-------------------------------------------------------------------------------------------------
// ClearMeasurements
// This statement clears the measurement FIFO. It should be used with CPMU.StartMeasure and
// CPMU.StartMeasureDiff to start a new series of measurements
//-------------------------------------------------------------------------------------------------
void UTL_CPMU::ClearMeasurements (const PinML& Pins)
{
    IDRIVER_TRACE();
    cpmuPropertyManager->WriteProperty(CPMU_PR_CLEAR_MEASUREMENTS_PM1D, Pins, 1 );
}


//================================================================================
//  Measure
//================================================================================

//ForceMeasureMode - VI_FORCE_V_MEASURE_I, VI_FORCE_I_MEASURE_V, VI_FORCE_V_MEASURE_V, VI_FORCE_I_MEASURE_I
//MeasureMethodS   - MEASURE_PARALLEL, MEASURE_SERIAL    
//ConnectSequence  - VI_MAKE_BEFORE_BREAK, VI_BREAK_BEFORE_MAKE, VI_NO_BREAK        
//MeasureMode      - VI_MEASURE_AVERAGE,  VI_MEASURE_SAMPLES   
//SettlingDelay    - Settling delay after establishing the connection
//MeasureDelay     - Inter-sample delay
void UTL_CPMU::Measure (const PinM& Pins, const VIForceMeasureTypeS& ForceMeasureMode,
                        const MeasureMethodS& MeasureMethod, const FloatM& ForceValue,
                        const FloatM& ClampMaxValue, const FloatM& ClampMinValue, 
                        const VIConnectSequenceS& ConnectSequence, const FloatS& SettlingDelay,
                        const FloatM& MeasureRange, const VIMeasureModeS& MeasureMode,
                        const UnsignedM& Samples, const FloatM& MeasureDelay)
{
    IDRIVER_TRACE(); 
    FloatM1D ForceValueM1D (1, ForceValue);
    FloatM1D ClampMaxValueM1D(1, ClampMaxValue);
    FloatM1D ClampMinValueM1D(1, ClampMinValue);
    FloatM1D MeasureRangeM1D(1, MeasureRange);
    UnsignedM1D SamplesM1D(1, Samples);
    FloatM1D MeasureDelayM1D(1, MeasureDelay);

    Measure (Pins, ForceMeasureMode, MeasureMethod, ForceValueM1D, ClampMaxValueM1D,
             ClampMinValueM1D, ConnectSequence, SettlingDelay, MeasureRangeM1D,
             MeasureMode, SamplesM1D, MeasureDelayM1D);
}

void UTL_CPMU::Measure (const PinML& Pins, const VIForceMeasureTypeS& ForceMeasureMode,
                        const MeasureMethodS MeasureMethod, const FloatM1D ForceValue,
                        const FloatM1D ClampMaxValue, const FloatM1D ClampMinValue, 
                        const VIConnectSequenceS ConnectSequence, const FloatS& SettlingDelay,
                        const FloatM1D& MeasureRange, const VIMeasureModeS& MeasureMode,
                        const UnsignedM1D& Samples, const FloatM1D& MeasureDelay)
    {
    IDRIVER_TRACE();
    cpmuPropertyManager->WriteProperty( CPMU_PR_MEASURE_SETUP, Pins,
                           UTL_CPMU_MEASURE_SETUP_STRUCT( UTL_CPMU_MEASURE_START_TASK,
                           ForceMeasureMode, MeasureMethod, ForceValue, ClampMaxValue, ClampMinValue,
                           ConnectSequence, SettlingDelay, MeasureRange, MeasureMode, Samples,
                           MeasureDelay)); 

    }

//-------------------------------------------------------------------------------------------------
// GetMeasureType
//-------------------------------------------------------------------------------------------------
VIMeasureTypeM UTL_CPMU::GetMeasureType (const PinM& Pins)
{
    IDRIVER_TRACE();
    VIMeasureTypeM1D typeM1D  (1);
    cpmuPropertyManager->GetProperty(CPMU_PR_MEASURE_TYPE_PM1D, Pins, typeM1D);
    return typeM1D[0];
}

VIMeasureTypeM1D UTL_CPMU::GetMeasureType (const PinML& Pins)
{
    IDRIVER_TRACE();
    VIMeasureTypeM1D typeM1D  (Pins.GetNumPins());
    cpmuPropertyManager->GetProperty(CPMU_PR_MEASURE_TYPE_PM1D, Pins, typeM1D);
    return typeM1D;
}


//-------------------------------------------------------------------------------------------------
// GetMeasureMode
//-------------------------------------------------------------------------------------------------
VIMeasureModeM UTL_CPMU::GetMeasureMode (const PinM& Pins)
{
    IDRIVER_TRACE();
    VIMeasureModeM1D modeM1D  (1);
    cpmuPropertyManager->GetProperty(CPMU_PR_MEASURE_MODE_PM1D, Pins, modeM1D);
    return modeM1D[0];
}

VIMeasureModeM1D UTL_CPMU::GetMeasureMode (const PinML& Pins)
{
    IDRIVER_TRACE();
    VIMeasureModeM1D modeM1D  (Pins.GetNumPins());
    cpmuPropertyManager->GetProperty(CPMU_PR_MEASURE_MODE_PM1D, Pins, modeM1D);
    return modeM1D;
}

//-------------------------------------------------------------------------------------------------
// MeasureVAverage
//-------------------------------------------------------------------------------------------------
void UTL_CPMU::MeasureVAverage (const PinM& Pins, FloatM &Result, const FloatM& SimulatedValue)
    {
    PinML TmpPins = Pins;
    FloatM1D results (TmpPins.GetNumPins());
    FloatM1D SimulatedValueM1D (TmpPins.GetNumPins(), SimulatedValue);
    MeasureVAverage (TmpPins, results, SimulatedValueM1D);
    Result =  results[0];
    }

void UTL_CPMU::MeasureVAverage (const PinML& Pins, FloatM1D &Result, const FloatM& SimulatedValue)
    {
    FloatM1D SimulatedValueM1D (Pins.GetNumPins(), SimulatedValue);
    MeasureVAverage (Pins, Result, SimulatedValueM1D);
    }

void UTL_CPMU::MeasureVAverage (const PinML& Pins, FloatM1D &Result, const FloatM1D& SimulatedValue)
    {
    IDRIVER_TRACE();
    ClearMeasurements (Pins);

    // if the user passes in a unsized result lets size it here, otherwise 
    // we will check the size in the physical driver.
    int arraySize = Result.GetSize(1);
    if(arraySize == 0 )
        Result.Resize(Pins.GetNumPins());	
    
    // Wait for the system delays to expire. If the user has had a  wait previously, that has 
    // already caused the queued system delays to expire before waiting for the user wait.
    DelayManager->WaitForSystem();
    
    // Tell it to start the measure. This structure-based property does all kinds of measure 
    // setups and measures with more or less arguments.
    cpmuPropertyManager->WriteProperty (CPMU_PR_MEASURE_SETUP, Pins,
                                        UTL_CPMU_MEASURE_SETUP_STRUCT(UTL_CPMU_MEASURE_VAVERAGE_TASK));
    
    cpmuPropertyManager->ReadProperty(CPMU_PR_MEASURED_V_AVERAGE_PM1D, Pins, Result, SimulatedValue);

    // Make sure you set the units if you know them:
    Result.SetUnits("V"); 
    }

//-------------------------------------------------------------------------------------------------
// GetMaxM2DSize
// this function is used by MeasureSamples to create a 2-D array to be passed back
//-------------------------------------------------------------------------------------------------
static int GetMaxM2DSize (const PinML& Pins)
{
    unsigned int maxSamples = 0;
    UnsignedM1D samplesM1D = UTL_CPMU::GetMeasureSamples (Pins);

    for (int i = 0; i < Pins.GetNumPins(); i++)
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
        {
           unsigned int sample = samplesM1D[*siter][i];
           if (sample > maxSamples)
               maxSamples = sample;
        }
    return (int) maxSamples;
}

//-------------------------------------------------------------------------------------------------
// MeasureVSamples
//-------------------------------------------------------------------------------------------------
// This statement takes multiple voltage samples on the given pins and returns them in a twodimensional
// multi-site array. The first dimension corresponds to the pin index and the second
// one is the sample index. It requires all measurement setup parameters (range, samples, delay,
// trigger, etc.) to be set prior to the measurement. The CPMU.Measure method can be used
// to establish the default settings.
//-------------------------------------------------------------------------------------------------
void UTL_CPMU::MeasureVSamples (const PinM& Pins, FloatM1D& Result, const FloatM& SimulatedValue)
    {
    PinML TmpPins = Pins;
    int numPins = TmpPins.GetNumPins();
    int arraySize = Result.GetSize(1);

    // if the user passes in a unsized result lets size it here, otherwise 
    // we will check the size in the physical driver.
    if(arraySize == 0 )
        {
        arraySize = GetMaxM2DSize (TmpPins);
        Result.Resize(numPins,arraySize);
        }

    FloatM2D results (numPins, arraySize);
    FloatM2D SimulatedValueM2D (numPins, arraySize, SimulatedValue);  

    MeasureVSamples (TmpPins, results, SimulatedValueM2D);
    Result = results[0];
    }

void UTL_CPMU::MeasureVSamples (const PinM& Pins, FloatM1D& Result, const FloatM1D& SimulatedValue)
    {
    PinML TmpPins = Pins;
    int numPins = TmpPins.GetNumPins();
    int arraySize = Result.GetSize(1);

    // if the user passes in a unsized result lets size it here, otherwise 
    // we will check the size in the physical driver.
    if(arraySize == 0 )
        {
        arraySize = GetMaxM2DSize (TmpPins);
        Result.Resize(numPins,arraySize);	
        }

    FloatM2D results (numPins, arraySize);
    FloatM2D SimulatedValueM2D (TmpPins.GetNumPins(), arraySize, SimulatedValue[0]);   // Should not need pin subscript.

    MeasureVSamples (TmpPins, results, SimulatedValueM2D);
    Result = results[0];
    }

void UTL_CPMU::MeasureVSamples (const PinML& Pins, FloatM2D& Result, const FloatM& SimulatedValue)
    {
    int numPins = Pins.GetNumPins();
    int arraySize = Result.GetSize(1);

    // if the user passes in a unsized result lets size it here, otherwise 
    // we will check the size in the physical driver.
    if(arraySize == 0 )
        {
        arraySize = GetMaxM2DSize (Pins);
        Result.Resize(numPins,arraySize);
        }

    FloatM2D SimulatedValueM2D ( numPins, arraySize, SimulatedValue);   
    
    MeasureVSamples (Pins, Result, SimulatedValueM2D);
    }

void UTL_CPMU::MeasureVSamples (const PinML& Pins, FloatM2D& Result, const FloatM2D& SimulatedValue)
    {
    IDRIVER_TRACE();
    ClearMeasurements (Pins);
    
    // if the user passes in a unsized result lets size it here, otherwise 
    // we will check the size in the physical driver.
    int arraySize = Result.GetSize(1);
    if(arraySize == 0 )
        Result.Resize(Pins.GetNumPins(),GetMaxM2DSize (Pins));	
    
    // Wait for the system delays to expire. If the user has had a  wait previously, that has 
    // already caused the queued system delays to expire before waiting for the user wait.
    DelayManager->WaitForSystem();
    
    // Tell it to start the measure. This structure-based property does all kinds of measure 
    // setups and measures with more or less arguments.
    cpmuPropertyManager->WriteProperty (CPMU_PR_MEASURE_SETUP, Pins,
                                     UTL_CPMU_MEASURE_SETUP_STRUCT(UTL_CPMU_MEASURE_VSAMPLES_TASK));

    cpmuPropertyManager->ReadProperty(CPMU_PR_MEASURED_V_SAMPLE_PM2D, Pins, Result, SimulatedValue);
    
    // Make sure you set the units if you know them:
    Result.SetUnits("V"); 
    }

//-------------------------------------------------------------------------------------------------
// MeasureIAverage
//-------------------------------------------------------------------------------------------------
void UTL_CPMU::MeasureIAverage (const PinM& Pins, FloatM& Result, const FloatM& SimulatedValue)
    {
    PinML TmpPins = Pins;
    FloatM1D results (1);
    FloatM1D SimulatedValueM1D (TmpPins.GetNumPins(), SimulatedValue);
    MeasureIAverage (TmpPins, results, SimulatedValueM1D);
    Result = results[0];
    }

void UTL_CPMU::MeasureIAverage (const PinML& Pins, FloatM1D &Result, const FloatM& SimulatedValue)
    {
    int numPins = Pins.GetNumPins();
    FloatM1D SimulatedValueM1D (numPins, SimulatedValue);
    MeasureIAverage (Pins, Result, SimulatedValueM1D);
    }

void UTL_CPMU::MeasureIAverage (const PinML& Pins, FloatM1D &Result, const FloatM1D& SimulatedValue)
    {
    IDRIVER_TRACE();
    PinML refPins;      // Used to clear previous reference pin property.
    ClearMeasurements (Pins);

    // if the user passes in a unsized result lets size it here, otherwise 
    // we will check the size in the physical driver.
    int arraySize = Result.GetSize(1);
    if(arraySize == 0 )
        Result.Resize(Pins.GetNumPins());	
    
    // Wait for the system delays to expire. If the user has had a  wait previously, that has 
    // already caused the queued system delays to expire before waiting for the user wait.
    DelayManager->WaitForSystem();
    
    // Tell it to start the measure. This structure-based property does all kinds of measure 
    // setups and measures with more or less arguments.
    cpmuPropertyManager->WriteProperty (CPMU_PR_MEASURE_SETUP, Pins,
                                    UTL_CPMU_MEASURE_SETUP_STRUCT(UTL_CPMU_MEASURE_IAVERAGE_TASK));
    
    
    // Define a variable to hold the result. Make sure you set the units
    // if you know them:
    cpmuPropertyManager->ReadProperty(CPMU_PR_MEASURED_I_AVERAGE_PM1D, Pins, Result, SimulatedValue);
    
    // Make sure you set the units if you know them:
    Result.SetUnits("A"); 
    }

//-------------------------------------------------------------------------------------------------
// MeasureISamples
//-------------------------------------------------------------------------------------------------
void UTL_CPMU::MeasureISamples (const PinM& Pins, FloatM1D& Result, const FloatM& SimulatedValue)
    {
    PinML TmpPins = Pins;
    int numPins = TmpPins.GetNumPins();
    int arraySize = Result.GetSize(1);

    // if the user passes in a unsized result lets size it here, otherwise 
    // we will check the size in the physical driver.
    if(arraySize == 0 )
        {
        arraySize = GetMaxM2DSize (TmpPins);
        Result.Resize(numPins,arraySize);	
        }

    FloatM2D results (numPins, arraySize);
    FloatM2D SimulatedValueM2D (TmpPins.GetNumPins(), arraySize, SimulatedValue);
    
    MeasureISamples (TmpPins, results, SimulatedValueM2D);
    Result =  results[0];
    }

void UTL_CPMU::MeasureISamples (const PinM& Pins, FloatM1D& Result, const FloatM1D& SimulatedValue)
    {
    PinML TmpPins = Pins;
    int numPins = TmpPins.GetNumPins();
    int arraySize = Result.GetSize(1);

    // if the user passes in a unsized result lets size it here, otherwise 
    // we will check the size in the physical driver.
    if(arraySize == 0 )
        {
        arraySize = GetMaxM2DSize (TmpPins);
        Result.Resize(numPins,arraySize);	
        }

    FloatM2D results (numPins, arraySize);
    FloatM2D SimulatedValueM2D (TmpPins.GetNumPins(), arraySize, SimulatedValue[0]); 

    MeasureISamples (TmpPins, results, SimulatedValueM2D);
    Result = results[0];
    }

void UTL_CPMU::MeasureISamples (const PinML& Pins, FloatM2D& Result, const FloatM& SimulatedValue)
    {
    int numPins = Pins.GetNumPins();
    int arraySize = Result.GetSize(1);

    // if the user passes in a unsized result lets size it here, otherwise 
    // we will check the size in the physical driver.
    if(arraySize == 0 )
        {
        arraySize = GetMaxM2DSize (Pins);
        Result.Resize(numPins,arraySize);	
        }
    
    FloatM2D SimulatedValueM2D (Pins.GetNumPins(), arraySize, SimulatedValue);  

    MeasureISamples (Pins, Result, SimulatedValueM2D);
    }

void UTL_CPMU::MeasureISamples (const PinML& Pins, FloatM2D& Result, const FloatM2D& SimulatedValue)
    {
    IDRIVER_TRACE();
    ClearMeasurements (Pins);
    
    // if the user passes in a unsized result lets size it here, otherwise 
    // we will check the size in the physical driver.
    int arraySize = Result.GetSize(1);
    if(arraySize == 0 )
        Result.Resize(Pins.GetNumPins(),GetMaxM2DSize (Pins));	
    
    // Wait for the system delays to expire. If the user has had a  wait previously, that has 
    // already caused the queued system delays to expire before waiting for the user wait.
    DelayManager->WaitForSystem();
    
    // Tell it to start the measure. This structure-based property does all kinds of measure 
    // setups and measures with more or less arguments.
    cpmuPropertyManager->WriteProperty (CPMU_PR_MEASURE_SETUP, Pins,
                                        UTL_CPMU_MEASURE_SETUP_STRUCT(UTL_CPMU_MEASURE_ISAMPLES_TASK));

    cpmuPropertyManager->ReadProperty(CPMU_PR_MEASURED_I_SAMPLE_PM2D, Pins, Result, SimulatedValue);

    // Make sure you set the units if you know them:
    Result.SetUnits("A"); 
    }



//-------------------------------------------------------------------------------------------------
// ReadMeasureAverage
//-------------------------------------------------------------------------------------------------
void UTL_CPMU::ReadMeasureAverage (const PinM& Pins, FloatM& Result, const FloatM& SimulatedValue)
    {
    IDRIVER_TRACE();
    PinML TmpPins = Pins;
    FloatM1D ResultM1D (1, Result);
    FloatM1D SimulatedValueM1D (1, SimulatedValue);
    ReadMeasureAverage(TmpPins, ResultM1D, SimulatedValueM1D);
    Result =  ResultM1D[0];
    }

void UTL_CPMU::ReadMeasureAverage (const PinML& Pins, FloatM1D& Result, const FloatM& SimulatedValue)
    {
    IDRIVER_TRACE();
    int numPins = Pins.GetNumPins();
    FloatM1D SimulatedValueM1D (numPins, SimulatedValue);
    ReadMeasureAverage(Pins, Result, SimulatedValueM1D);
    }


void UTL_CPMU::ReadMeasureAverage (const PinML& Pins, FloatM1D& Result, const FloatM1D& SimulatedValue)
    {
    IDRIVER_TRACE();
    int arraySize = Result.GetSize(1); 		
    if(arraySize == 0 ) 						
        Result.Resize(Pins.GetNumPins());		
	
    cpmuPropertyManager->ReadProperty(CPMU_PR_MEASURED_PM1D, Pins, Result, SimulatedValue);
    }

//-------------------------------------------------------------------------------------------------
// ReadMeasureGanged
//-------------------------------------------------------------------------------------------------
void UTL_CPMU::ReadMeasureGanged (const PinML& Pins, FloatM& Result, const FloatM& SimulatedValue)
{
    IDRIVER_TRACE();
    FloatM1D results   (Pins.GetNumPins());
    FloatM1D SimulatedValueM1D (Pins.GetNumPins(), SimulatedValue / Pins.GetNumPins());
    cpmuPropertyManager->ReadProperty(CPMU_PR_MEASURED_PM1D, Pins, results, SimulatedValueM1D);
    FloatM sum(0.0);
    for (int i = 0; i < Pins.GetNumPins(); i++)
        for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
            sum[*siter] += results[*siter][i];
    Result = sum;
}

//-------------------------------------------------------------------------------------------------
// ReadMeasureSamples
//-------------------------------------------------------------------------------------------------
void    UTL_CPMU::ReadMeasureSamples (const PinM& Pins, FloatM1D& Result, const FloatM& SimulatedValue)
    {
    PinML TmpPins = Pins;
    int arraySize = Result.GetSize(1);

    // if the user passes in a unsized results lets size it here, otherwise 
    // we will check the size in the physical driver.
    if(arraySize == 0 )
        {
        int arraySize = GetMaxM2DSize (TmpPins);
        Result.Resize(1, arraySize);
        }
    FloatM2D results (1, arraySize);
    FloatM2D SimulatedValueM2D (1, arraySize, SimulatedValue);   // Should not need pin subscript.
    ReadMeasureSamples (TmpPins, results, SimulatedValueM2D);
    Result = results[0];
    }

void    UTL_CPMU::ReadMeasureSamples (const PinM& Pins, FloatM1D& Result, const FloatM1D& SimulatedValue)
    {
    PinML TmpPins = Pins;
    int arraySize = Result.GetSize(1);

    // if the user passes in a unsized results lets size it here, otherwise 
    // we will check the size in the physical driver.
    if(arraySize == 0 )
        {
        int arraySize = GetMaxM2DSize (TmpPins);
        Result.Resize(1, arraySize);
        }
    FloatM2D results (1, arraySize);
    FloatM2D SimulatedValueM2D (1, arraySize, SimulatedValue[0]);   // Should not need pin subscript.

    ReadMeasureSamples (TmpPins, results, SimulatedValueM2D);
    Result = results[0];
    }

void    UTL_CPMU::ReadMeasureSamples (const PinML& Pins, FloatM2D& Result, const FloatM& SimulatedValue)
    {
    int numPins = Pins.GetNumPins();
    int arraySize = Result.GetSize(1);

    // if the user passes in a unsized results lets size it here, otherwise 
    // we will check the size in the physical driver.
    if(arraySize == 0 )
        {
        int arraySize = GetMaxM2DSize (Pins);
        Result.Resize(1, arraySize);
        }
    
    FloatM2D results (numPins, arraySize);
    FloatM2D SimulatedValueM2D (numPins, arraySize, SimulatedValue);   // Should not need pin subscript.
    ReadMeasureSamples (Pins, Result, SimulatedValueM2D);
    }

void    UTL_CPMU::ReadMeasureSamples (const PinML& Pins, FloatM2D& Result, const FloatM1D& SimulatedValue)
    {
    int numPins = Pins.GetNumPins();
    int arraySize = Result.GetSize(1);

    // if the user passes in a unsized results lets size it here, otherwise 
    // we will check the size in the physical driver.
    if(arraySize == 0 )
        {
        int arraySize = GetMaxM2DSize (Pins);
        Result.Resize(1, arraySize);
        }
    
    FloatM2D SimulatedValueM2D (numPins, arraySize, SimulatedValue[0]);   // Should not need pin subscript.
    ReadMeasureSamples (Pins, Result, SimulatedValueM2D);
    }
void    UTL_CPMU::ReadMeasureSamples (const PinML& Pins, FloatM2D& Result, const FloatM2D& SimulatedValue)
    {
    IDRIVER_TRACE();
    int numPins = Pins.GetNumPins();

    // if the user passes in a unsized results lets size it here, otherwise 
    // we will check the size in the physical driver.
    int arraySize = Result.GetSize(1);
    if(arraySize == 0 )
        {
        int arraySize = GetMaxM2DSize (Pins);
        Result.Resize(numPins, arraySize);
        }

    cpmuPropertyManager->ReadProperty(CPMU_PR_MEASURED_PM2D, Pins, Result, SimulatedValue);
    }


//-------------------------------------------------------------------------------------------------
// initializes the measure setup with the default values
//-------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------------------------------------
// Initialize
// initializes the measure force setups
//-------------------------------------------------------------------------------------------------
void UTL_CPMU::Initialize (const PinML& Pins)
    {
//     IDRIVER_TRACE();        
//     Disconnect(Pins);
//     SetSwitchMode(Pins, VI_SWITCH_AUTO);
//     Gate(Pins, VI_GATE_OFF_LOZ);
//     InitializeMeasure(Pins);

//     UNTIL VALIDATE is fixed
//     SetClampsV(Pins, 16.0, -16.0);
//     SetClampsI(Pins, 1.0, -1.0);
//     ForceI(Pins, 0.0, 0.0);
    }

//-------------------------------------------------------------------------------------------------
// used to convert the user level constraints to the proper driver level names
//-------------------------------------------------------------------------------------------------
static CPMU_PR ConvertConstrProp(CPMU_CONSTR property)
{
	switch(property)
	{
	case CPMU_CONSTR_VFORCE:
		return CPMU_PR_VRANGE_PM1D;

	case CPMU_CONSTR_IFORCE:
		return CPMU_PR_IRANGE_PM1D;

	case CPMU_CONSTR_VCLAMP_MAX:
		return CPMU_PR_VCLAMP_MAX_PM1D;

	case CPMU_CONSTR_VCLAMP_MIN:
		return CPMU_PR_VCLAMP_MIN_PM1D;

	case CPMU_CONSTR_ICLAMP_MAX:
		return CPMU_PR_ICLAMP_MAX_PM1D;

	case CPMU_CONSTR_ICLAMP_MIN:
		return CPMU_PR_ICLAMP_MIN_PM1D;

	case CPMU_CONSTR_VMEASURE: 
		return CPMU_PR_VMEASURED_RANGE_PM1D;

	case CPMU_CONSTR_IMEASURE: 
		return CPMU_PR_IMEASURED_RANGE_PM1D;

	case CPMU_CONSTR_MEASURE_SAMPLES: 
		return CPMU_PR_MEASURED_SAMPLES_PM1D;

	case CPMU_CONSTR_MEASURE_DELAY: 
		return CPMU_PR_MEASURE_DELAY_PM1D;

	}//switch
	//if we get here then there is an error.
	return CPMU_PR_INVALID;
}

//-------------------------------------------------------------------------------------------------
// GetConstraints
//-------------------------------------------------------------------------------------------------

void UTL_CPMU::GetConstraints  (const PinML& Pins, CPMU_CONSTR Property, UnsignedS1D& MaxConstraint,
                                UnsignedS1D& MinConstraint)
{
    IDRIVER_TRACE();
    CPMU_PR cpmu_property = ConvertConstrProp(Property);
    if(cpmu_property != CPMU_PR_INVALID )    
        cpmuPropertyManager->GetPropertyConstraints (cpmu_property, Pins, MinConstraint,
                                                              MaxConstraint);
}

void UTL_CPMU::GetConstraints  (const PinML& Pins, CPMU_CONSTR Property, FloatS1D& MaxConstraint,
                                FloatS1D& MinConstraint)
    {
    IDRIVER_TRACE();
    CPMU_PR cpmu_property = ConvertConstrProp(Property);
    if(cpmu_property != CPMU_PR_INVALID )    
        cpmuPropertyManager->GetPropertyConstraints (cpmu_property, Pins, MinConstraint,
                                                                  MaxConstraint);
    }

void UTL_CPMU::SetDebugTrace (const UnsignedS& Trace)
{
    IDRIVER_TRACE();   // Global CPMU trace with generic.
    cpmuPropertyManager->WriteProperty(CPMU_PR_DEBUG_TRACE_S, Trace); // FIX (driver to save cache)
}

UnsignedS UTL_CPMU::GetDebugTrace ()
{
    IDRIVER_TRACE();
    UnsignedS valueS;
    cpmuPropertyManager->GetProperty(CPMU_PR_DEBUG_TRACE_S, valueS);
    return valueS;
}

void UTL_CPMU::SetDebugTrace (const PinML& Pins, const UnsignedS& Trace)
{
    IDRIVER_TRACE();   // Per pin trace. physical only.
    UnsignedM1D traceM1D (Pins.GetNumPins(), (unsigned int) Trace);
    cpmuPropertyManager->WriteProperty(CPMU_PR_DEBUG_TRACE_M1D, Pins, traceM1D); // FIX (driver to save cache)
}

UnsignedS UTL_CPMU::GetDebugTrace (const PinML& Pins)
{
    IDRIVER_TRACE();
    UnsignedS valueS;
    UnsignedM1D valueM1D  (Pins.GetNumPins());
    cpmuPropertyManager->GetProperty(CPMU_PR_DEBUG_TRACE_M1D, Pins, valueM1D);
    SITE firstSite = ActiveSites.Begin().GetValue();    
    valueS = valueM1D[firstSite][0];
    return valueS;
}
