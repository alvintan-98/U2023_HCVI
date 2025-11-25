///////////////////////////////////////////////////////
//
//      DMM APPS DRIVER
//
///////////////////////////////////////////////////////

#include "UnisonDriver.h"
#include "UTL_ModelInterface.h"
#include "shmem_struct.h"

namespace UTL {
  //-------------------------------------------------------------------------------------------------
  // DMM Class Singleton - It is through this singleton instance that user accesses all driver methods.
  //-------------------------------------------------------------------------------------------------
  UTL_DMM DMM; // useless since all methods are static be still define for completeness
}

//-------------------------------------------------------------------------------------------------
// Static pointers to manager instances
//-------------------------------------------------------------------------------------------------
extern UTL_PROPERTY_MANAGER *dmmPM;

//-------------------------------------------------------------------------------------------------
// Start of DMM API
//-------------------------------------------------------------------------------------------------

void UTL_DMM::Initialize(const PinM &Pin)
{
    IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext (OwnershipResource::DMM) == false)
        UTL_GenInstanceContextError("DMM.Initialize",  OwnershipResource::DMM);

	PinML pins(Pin);
	dmmPM->WriteProperty(DMM_PR_INITIALIZE, pins, 0);
}

void UTL_DMM::SetMeasureMode(const PinM &Pin, const DMMMeasureModeS &Mode)
{
    IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext (OwnershipResource::DMM) == false)
        UTL_GenInstanceContextError("DMM.SetMeasureMode",  OwnershipResource::DMM);

	DMMMeasureModeM1D mode(1, DMMMeasureModeM(Mode));
	dmmPM->WriteProperty(DMM_PR_MEASURE_MODE, Pin, mode);
}

DMMMeasureModeM UTL_DMM::GetMeasureMode(const PinM &Pin)
{
	IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext (OwnershipResource::DMM) == false)
        UTL_GenInstanceContextError("DMM.GetMeasureMode",  OwnershipResource::DMM);

	PinML pins(Pin);
	DMMMeasureModeM1D mode(1);
	dmmPM->GetProperty(DMM_PR_MEASURE_MODE, pins, mode);
	return mode[0];
}

void UTL_DMM::Measure(const PinM &Pin, const FloatS &Range, const FloatS &Resolution, FloatM &Result, const FloatM &SimulatedValue)
{
	IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::DMM) == false)
        UTL_GenInstanceContextError("DMM.Measure",  OwnershipResource::DMM);

	PinML pins(Pin);
	FloatM1D result(1, 0.0);
	FloatM1D sv(1, SimulatedValue);

	DMM_MEASURE_SETUP_STRUCT measureSetup(DMM_MEASURE_TASK, Range, Resolution);

	dmmPM->WriteProperty(DMM_PR_MEASURE_SETUP, pins, measureSetup);
	dmmPM->ReadProperty(DMM_PR_READ_MEASURE, (const PinML)pins, result, sv);
	Result = result[0];
}

void UTL_DMM::SetMeasureSamples(const PinM &Pin, const UnsignedS &Samples)
{
	IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::DMM) == false)
        UTL_GenInstanceContextError("DMM.SetMeasureSamples",  OwnershipResource::DMM);

	UnsignedM1D samples(1, Samples.GetScalarValue());
	dmmPM->WriteProperty(DMM_PR_MEASURE_SAMPLES, Pin, samples);
}

UnsignedM UTL_DMM::GetMeasureSamples(const PinM &Pin)
{
	IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::DMM) == false)
        UTL_GenInstanceContextError("DMM.GetMeasureSamples",  OwnershipResource::DMM);
    
	UnsignedM1D result(1, 0);
	dmmPM->GetProperty(DMM_PR_MEASURE_SAMPLES, Pin, result);
	return result[0];
}

FloatM UTL_DMM::GetMeasureRange(const PinM &Pin, FloatM sim_value)
{
	IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::DMM) == false)
        UTL_GenInstanceContextError("DMM.GetMeasureRange",  OwnershipResource::DMM);

	PinML pins(Pin);
	FloatM1D result(1, 0.0);
    FloatM1D sv(1, sim_value);
	dmmPM->ReadProperty(DMM_PR_MEASURE_RANGE, (const PinML)(pins), result, sv);

	return result[0];
}

FloatM UTL_DMM::GetMeasureResolution(const PinM &Pin)
{
	IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::DMM) == false)
        UTL_GenInstanceContextError("DMM.GetMeasureResolution",  OwnershipResource::DMM);

	FloatM1D result(1, 0.0);
	dmmPM->GetProperty(DMM_PR_MEASURE_RESOLUTION, Pin, result);
	return result[0];
}

void UTL_DMM::MeasurePower(const PinM &Pin, const FloatS &Level, FloatM &Result, const FloatM &SimulatedValue)
{
	IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::DMM) == false)
        UTL_GenInstanceContextError("DMM.MeasurePower",  OwnershipResource::DMM);

//	The frequency correction is turned off if the frequency argument is omitted. (Frequency = UTL_VOID)
	MeasurePower(Pin, UTL_VOID, Level, Result, SimulatedValue);
}

void UTL_DMM::MeasurePower(const PinM &Pin, const FloatS &Frequency, const FloatS &Level, FloatM &Result, const FloatM &SimulatedValue)
{
	IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::DMM) == false)
        UTL_GenInstanceContextError("DMM.MeasurePower",  OwnershipResource::DMM);

	PinML pins(Pin);
	FloatM1D result(1, 0.0);
	FloatM1D sv(1, SimulatedValue);

	DMM_MEASURE_SETUP_STRUCT measureSetup(DMM_MEASURE_POWER_TASK, UTL_VOID, UTL_VOID, Frequency, Level);

	dmmPM->WriteProperty(DMM_PR_MEASURE_SETUP, pins, measureSetup);
	dmmPM->ReadProperty(DMM_PR_READ_MEASURE, (const PinML)pins, result, sv);
	Result = result[0];
}

FloatM UTL_DMM::GetPowerFrequency(const PinM &Pin)
{
	IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::DMM) == false)
        UTL_GenInstanceContextError("DMM.GetPowerFrequency",  OwnershipResource::DMM);

	FloatM1D result(1, 0.0);
	dmmPM->GetProperty(DMM_PR_MEASURE_FREQUENCY, Pin,  result);
	return result[0];
}

FloatM UTL_DMM::GetPowerLevel(const PinM &Pin)
{
	IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::DMM) == false)
        UTL_GenInstanceContextError("DMM.GetPowerLevel",  OwnershipResource::DMM);

	FloatM1D result(1, 0.0);
	dmmPM->GetProperty(DMM_PR_MEASURE_LEVEL, Pin, result);
	return result[0];
}

ConnectStateM UTL_DMM::GetConnectState(const PinM &Pin)
{
    IDRIVER_TRACE();
    if (UTL_ValidateInstanceContext(OwnershipResource::DMM) == false)
        UTL_GenInstanceContextError("DMM.GetConnectState",  OwnershipResource::DMM);

    ConnectStateM1D connectStateM1D(1, CONNECT_OFF);    
    dmmPM->GetProperty(DMM_PR_CONNECT_STATE, (PinML)(Pin), connectStateM1D);
    return connectStateM1D[0];

}

