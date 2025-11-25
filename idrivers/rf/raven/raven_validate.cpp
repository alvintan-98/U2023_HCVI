//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// raven_validate.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2011-03-15 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// /vobs/idrivers
#include "rf/raven/raven.h"
#include "rf/raven/raven_properties.h"

// c++
#include <math.h>


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace RAVEN;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VALIDATE METHODS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_DIG_MEASURE_SETUP::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RAVEN_PR_DIG_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_DIG_MEASURE_STRUCT& st = (const UTL_RF_DIG_MEASURE_STRUCT&)value;

	// get # of pins
	int num_pins = pins.GetNumPins();

	// validate sample rate or converter rate and decimation ratio
	if (st.DecimationRatio == UTL_VOID)
	{
		// validate sample rate
		if (st.SampleRate != UTL_VOID)
			if (!(RAVENPM->ValidateProperty(UTL_RF_PR_SAMPLE_RATE, pins, FloatM1D(num_pins, FloatM(st.SampleRate)))))
				return false;
	}
	else
	{
		// validate converter rate
		if (st.SampleRate != UTL_VOID)
			if (!(RAVENPM->ValidateProperty(UTL_RF_PR_CONVERTER_RATE, pins, FloatM1D(num_pins, FloatM(st.SampleRate)))))
				return false;

		// validate decimation ratio
		if (!(RAVENPM->ValidateProperty(UTL_RF_PR_DECIMATION_RATIO, pins, UnsignedM1D(num_pins, UnsignedM(st.DecimationRatio)))))
			return false;
	}

	// validate samples
	if (!(RAVENPM->ValidateProperty(UTL_RF_PR_SAMPLES, pins, UnsignedM1D(num_pins, UnsignedM(st.Samples)))))
		return false;

	// validate filter frequency
	if (!(RAVENPM->ValidateProperty(UTL_RF_PR_DIG_FILTER_FREQUENCY, pins, FloatM1D(num_pins, FloatM(st.FilterFrequency)))))
		return false;

	// validate averages
	if (!(RAVENPM->ValidateProperty(UTL_RF_PR_AVERAGES, pins, UnsignedM1D(num_pins, UnsignedM(st.Averages)))))
		return false;

	// validate precision
	if (!(st.Precision == UTL_VOID))
		if (!(RAVENPM->ValidateProperty(UTL_RF_PR_PRECISION, pins, RFPrecisionM1D(pins.GetNumPins(), RFPrecisionM(st.Precision)))))
			return false;

	// validate loops
	if (!(RAVENPM->ValidateProperty(UTL_RF_PR_LOOPS, pins, UnsignedM1D(num_pins, UnsignedM(st.Loops)))))
		return false;

	// down conversion
	if (st.Task == UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK)
	{
		// validate carrier
		if (!(RAVENPM->ValidateProperty(UTL_RF_PR_CARRIER, pins, FloatM1D(num_pins, FloatM(st.Carrier)))))
			return false;

		// validate frequency type
		if (!(RAVENPM->ValidateProperty(UTL_RF_PR_FREQUENCY_TYPE, pins, RFFrequencyTypeM1D(pins.GetNumPins(), RFFrequencyTypeM(st.FrequencyType)))))
			return false;

		// validate IF or LO frequency FIX
		//if (!(RAVENPM->ValidateProperty(UTL_RF_PR_IF_LO_FREQUENCY, pins, FloatM1D(num_pins, st.Frequency))))
		//  return false;
	}

	// otherwise return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_ENVELOPE_POWER::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RAVEN_PR_ENVELOPE_POWER::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_ENVELOPE_POWER_STRUCT& st = (const UTL_RF_ENVELOPE_POWER_STRUCT&)value;

	// otherwise return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_GENERATOR_COMMAND::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RAVEN_PR_GENERATOR_COMMAND::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_GENERATOR_COMMAND_STRUCT& st = (const UTL_RF_GENERATOR_COMMAND_STRUCT&)value;

	// validate task
	if (st.Task != UTL_RF_GENERATOR_COMMAND_TASK && st.Task != UTL_RF_GENERATOR_RESPONSE_TASK)
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
		return false;
	}

	// otherwise return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_MEASURE_SETUP::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RAVEN_PR_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_MEASURE_STRUCT& st = (const UTL_RF_MEASURE_STRUCT&)value;

	// get # of pins
	int num_pins = pins.GetNumPins();

	// validate task
	if (st.Task != UTL_RF_MEASURE_SETUP_TASK)
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
		return false;
	}

	// validate mode
	if (!(RAVENPM->ValidateProperty(UTL_RF_PR_MEASURE_MODE, pins, RFMeasureModeM1D(num_pins, RFMeasureModeM(st.Mode)))))
		return false;

	// validate level
	if (!(RAVENPM->ValidateProperty(UTL_RF_PR_MEASURE_LEVEL, pins, st.Level)))
		return false;

	// validate frequency
	if (!(RAVENPM->ValidateProperty(UTL_RF_PR_MEASURE_FREQUENCY, pins, st.Frequency)))
		return false;

	// validate resolution bandwidth
	if (!(RAVENPM->ValidateProperty(UTL_RF_PR_RESOLUTION_BANDWIDTH, pins, st.ResolutionBandwidth)))
		return false;

	// validate averages
	if (!(RAVENPM->ValidateProperty(UTL_RF_PR_AVERAGES, pins, UnsignedM1D(num_pins, UnsignedM(st.Averages)))))
		return false;

	// validate average mode
	if (!(RAVENPM->ValidateProperty(UTL_RF_PR_AVERAGE_MODE, pins, RFAverageModeM1D(num_pins, RFAverageModeM(st.AverageMode)))))
		return false;

	// otherwise return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_MEASURE_LO_FREQUENCY
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RAVEN_PR_MEASURE_LO_FREQUENCY::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	//
	const UTL_RF_MEASURE_LO_FREQUENCY_STRUCT& st = (const UTL_RF_MEASURE_LO_FREQUENCY_STRUCT&)value;

	// validate task
	//
	if (st.Task != UTL_RF_MEASURE_LO_FREQUENCY_TASK)
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
		return false;
	}

	// RF gain
	//
	if (!(RAVENPM->ValidateProperty(UTL_RF_PR_LO_FREQUENCY, pins, st.Frequency)))
		return false;

	// IF gain
	//
	if (!(RAVENPM->ValidateProperty(UTL_RF_PR_LO_OFFSET, pins, st.Offset)))
		return false;


	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_NOISE_MEASURE_SETUP::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RAVEN_PR_NOISE_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_NOISE_MEASURE_STRUCT& st = (const UTL_RF_NOISE_MEASURE_STRUCT&)value;

	// validate frequency
	if (!(RAVENPM->ValidateProperty(UTL_RF_PR_MEASURE_FREQUENCY, pins, st.Frequency)))
		return false;

	// validate source frequency (y factor only and optional)
	if (st.Task == UTL_RF_NOISE_YFACTOR_MEASURE_SETUP_TASK)
		if (!(st.SrcFrequency == UTL_VOID))
			if (!(RAVENPM->ValidateProperty(UTL_RF_PR_FREQUENCY_TONE_1, pins, st.SrcFrequency)))
				return false;

	// validate dut gain
	if (!(st.DUTGain == UTL_VOID))
		if (!(RAVENPM->ValidateProperty(UTL_RF_PR_DUT_GAIN, pins, st.DUTGain)))
			return false;

	// validate averages
	if (!(RAVENPM->ValidateProperty(UTL_RF_PR_AVERAGES, pins, UnsignedM1D(pins.GetNumPins(), UnsignedM(st.Averages)))))
		return false;

	// otherwise return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_PATH_MODE::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RAVEN_PR_PATH_MODE::Validate(const utl_IPinML& pins, const RFPathModeM1D& mode) const
{
	// call base class validation
	if (!UTL_PROPERTY_ENUM_PM1D<RF_PATH_MODE>::Validate(pins, mode))
		return false;

	// check if valid stored path
	utl_IPinMLIter i_pin;
	utl_IREnumM1DIter i_mode(mode, i_pin);
	for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
		if (*i_mode == RF_PATH_LOCKED)
			if (RAVENSourcePath->GetCache((*i_pin).GetInstance()) == RF_SRC_PATH_UNKNOWN && RAVENReceivePath->GetCache((*i_pin).GetInstance()) == RF_RCV_PATH_UNKNOWN)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Path cannot be locked before being set", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
				return false;
			}

	// otherwise return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_SOURCE_SETUP::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RAVEN_PR_SOURCE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_SOURCE_STRUCT& st = (const UTL_RF_SOURCE_STRUCT&)value;

	// validate task
	if (st.Task != UTL_RF_SOURCE_TASK && st.Task != UTL_RF_SOURCE_PATH_TASK)
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
		return false;
	}

	// check if valid stored path when in locked mode
	if (st.Path == RF_SRC_PATH_UNKNOWN)
		for (utl_IPinMLIter i_pin = pins.Begin(); !i_pin.End(); i_pin++)
			if (RAVENPathMode->GetCache((*i_pin).GetInstance()) == RF_PATH_LOCKED && RAVENSourcePath->GetCache((*i_pin).GetInstance()) == RF_SRC_PATH_UNKNOWN)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unlock path before setting the source", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
				return false;
			}

	// validate level tone 1
	if (st.Path == UTL_VOID && !(RAVENPM->ValidateProperty(UTL_RF_PR_LEVEL_TONE_1, pins, st.Level1)))
		return false;

	// validate level tone 2
	if (st.Path == UTL_VOID && RAVENSM->IsMultiTone())
	{
		int num_pins = pins.GetNumPins();
		FloatM1D level = MATH.Log(MATH.Pow(FloatM1D(num_pins, 10.0), st.Level1 / 10.0) + MATH.Pow(FloatM1D(num_pins, 10.0), st.Level2 / 10.0)) * 10.0;
		if (!(RAVENPM->ValidateProperty(UTL_RF_PR_LEVEL_TONE_1, pins, level)))
			return false;
	}

	// validate frequency tone 1
	if (st.Path == UTL_VOID && !(RAVENPM->ValidateProperty(UTL_RF_PR_FREQUENCY_TONE_1, pins, st.Frequency1)))
		return false;

	// validate frequency tone 2
	if (st.Path == UTL_VOID && RAVENSM->IsMultiTone() && !(RAVENPM->ValidateProperty(UTL_RF_PR_FREQUENCY_TONE_2, pins, st.Frequency2)))
		return false;

	// otherwise return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_USER_MEASURE_SETUP::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RAVEN_PR_USER_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_USER_MEASURE_STRUCT& st = (const UTL_RF_USER_MEASURE_STRUCT&)value;

	// check if valid stored path when in locked mode
	if (st.Path == RF_RCV_PATH_UNKNOWN)
		for (utl_IPinMLIter i_pin = pins.Begin(); !i_pin.End(); i_pin++)
			if (RAVENPathMode->GetCache((*i_pin).GetInstance()) == RF_PATH_LOCKED && RAVENReceivePath->GetCache((*i_pin).GetInstance()) == RF_RCV_PATH_UNKNOWN)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unlock path before setting the measure", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
				return false;
			}

	// validate mode
	if (!(RAVENPM->ValidateProperty(UTL_RF_PR_MEASURE_MODE, pins, RFMeasureModeM1D(pins.GetNumPins(), RFMeasureModeM(st.Mode)))))
		return false;

	// validate level
	if (!(RAVENPM->ValidateProperty(UTL_RF_PR_MEASURE_LEVEL, pins, st.Level)))
		return false;

	// validate frequency
	if (!(RAVENPM->ValidateProperty(UTL_RF_PR_MEASURE_FREQUENCY, pins, st.Frequency)))
		return false;

	// validate LO offset
	if (!(RAVENPM->ValidateProperty(UTL_RF_PR_LO_OFFSET, pins, st.LOOffset)))
		return false;

	// validate filter type
	if (!(st.FilterType == UTL_VOID))
		if (!(RAVENFilterType->Validate(pins, RFFilterTypeM1D(pins.GetNumPins(), RFFilterTypeM(st.FilterType)))))
			return false;

	// validate filter frequency
	if (!(st.FilterFrequency == UTL_VOID))
		if (!(RAVENPM->ValidateProperty(UTL_RF_PR_FILTER_FREQUENCY, pins, st.FilterFrequency)))
			return false;

	// validate occupied bandwidth
	if (!(st.OccupiedBandwidth == UTL_VOID))
		if (!(RAVENPM->ValidateProperty(UTL_RF_PR_OCCUPIED_BANDWIDTH, pins, st.OccupiedBandwidth)))
			return false;

	// otherwise return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_VECTOR_1PORT_MEASURE_SETUP::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RAVEN_PR_VECTOR_1PORT_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_VECTOR_MEASURE_STRUCT& st = (const UTL_RF_VECTOR_MEASURE_STRUCT&)value;

	// validate path mode unlocked
	for (utl_IPinMLIter i_pin = pins.Begin(); !i_pin.End(); i_pin++)
		if (RAVENPathMode->GetCache((*i_pin).GetInstance()) == RF_PATH_LOCKED && RAVENReceivePath->GetCache((*i_pin).GetInstance()) == RF_RCV_PATH_UNKNOWN)
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unlock path before setting the measure", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
			return false;
		}

	// validate level
	if (!(RAVENPM->ValidateProperty(UTL_RF_PR_MEASURE_LEVEL, pins, FloatM1D(pins.GetNumPins(), st.Level))))
		return false;

	// validate frequency
	for (unsigned short index = 0; index < st.Frequency.GetSize(); index++)
	{
		double frequency = st.Frequency[index];
		if (!(RAVENPM->ValidateProperty(UTL_RF_PR_MEASURE_FREQUENCY, pins, FloatM1D(pins.GetNumPins(), FloatM(frequency)))))
			return false;
	}

	// validate averages
	if (!(RAVENPM->ValidateProperty(UTL_RF_PR_AVERAGES, pins, UnsignedM1D(pins.GetNumPins(), UnsignedM(st.Averages)))))
		return false;

	// validate ratio averages
	if (!(RAVENPM->ValidateProperty(UTL_RF_PR_VECTOR_RATIO_AVERAGES, pins, UnsignedM1D(pins.GetNumPins(), UnsignedM(st.RatioAverages)))))
		return false;

	// otherwise return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_VECTOR_2PORT_MEASURE_SETUP::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RAVEN_PR_VECTOR_2PORT_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_VECTOR_MEASURE_STRUCT& st = (const UTL_RF_VECTOR_MEASURE_STRUCT&)value;

	// validate path mode unlocked
	for (utl_IPinMLIter i_pin = pins.Begin(); !i_pin.End(); i_pin++)
		if (RAVENPathMode->GetCache((*i_pin).GetInstance()) == RF_PATH_LOCKED && RAVENReceivePath->GetCache((*i_pin).GetInstance()) == RF_RCV_PATH_UNKNOWN)
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unlock path before setting the measure", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
			return false;
		}

	// validate level
	if (!(RAVENPM->ValidateProperty(UTL_RF_PR_MEASURE_LEVEL, pins, FloatM1D(pins.GetNumPins(), st.Level))))
		return false;

	// validate frequency
	for (unsigned short index = 0; index < st.Frequency.GetSize(); index++)
	{
		double frequency = st.Frequency[index];
		if (!(RAVENPM->ValidateProperty(UTL_RF_PR_MEASURE_FREQUENCY, pins, FloatM1D(pins.GetNumPins(), FloatM(frequency)))))
			return false;
	}

	// validate averages
	if (!(RAVENPM->ValidateProperty(UTL_RF_PR_AVERAGES, pins, UnsignedM1D(pins.GetNumPins(), UnsignedM(st.Averages)))))
		return false;

	// validate ratio averages
	if (!(RAVENPM->ValidateProperty(UTL_RF_PR_VECTOR_RATIO_AVERAGES, pins, UnsignedM1D(pins.GetNumPins(), UnsignedM(st.RatioAverages)))))
		return false;

	// otherwise return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_IF_OUTPUT_SETUP::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RAVEN_PR_IF_OUTPUT_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_RF_CONNECT_IF_OUTPUT_STRUCT& st = (const UTL_RF_CONNECT_IF_OUTPUT_STRUCT&)value;

	if (pins.GetNumPins() > 1)
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid number of pins specified: cannot be greater than 1", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
		return false;
	}

	if ((st.Task != UTL_RF_CONNECT_TASK)
			&& (st.Task != UTL_RF_DISCONNECT_TASK))
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
		return false;
	}

	if (st.Output != RF_IF_TO_ANALOG_MONITOR)
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Output; RF_IF_TO_ANALOG_MONITOR is the only valid Output", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
		return false;
	}



	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_TO_DSP_PR_GAIN_OFFSET::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RAVEN_PR_TO_DSP_GAIN_OFFSET::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_TO_DSP_GAIN_OFFSET_STRUCT& st = (const UTL_RF_TO_DSP_GAIN_OFFSET_STRUCT&)value;
	// call the validation of the DSP property

	if (st.Type != UTL_VOID)
		if (st.Type == DSP_AUTO_GAIN)
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid DSP Gain Type", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
			return false;                                                                                                                                                                                                  // otherwise return valid
		}
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_MEASURE_FREQUENCY::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RAVEN_PR_MEASURE_FREQUENCY::Validate(const utl_IPinML& pins, const FloatM1D& value) const
{

	//perform base class validate to check constraints
	if (!UTL_PROPERTY_FLOAT_PM1D::Validate(pins, value))
		return false;

	if (value.GetDataConfig() == UTL::SV_SCALAR_S)
		return true;
	else
	{
		//since RAVEN only supports one measurement frequency, we will check here if all the values in this FloatM1D are the same
		utl_IPinMLIter i_pin = pins.Begin();
		utl_IRFloatM1DIter i_frequency(value, i_pin);

		double freqValue = *i_frequency;
		i_pin++;

		for (; !i_pin.End(); i_pin++)
		{
			if (*i_frequency != freqValue)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Measure Frequency- RAVEN only accepts a single value for this property", UTL_VOID, NO_SITES,
												"Property", this->GetName(), "Frequency", value, __FILE__, __LINE__);
				return false;
			}

		}

	}

	return true;

}
