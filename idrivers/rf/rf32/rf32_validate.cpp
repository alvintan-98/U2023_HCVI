//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf32_validate.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2011-03-15 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include "rf32_driver.h"
#include "rf/rf32/rf32_hardware.h"
#include <math.h>


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// driver object pointer
extern RF32_DRIVER* RF32DRV;

// setup manager object pointer
extern UTL_RF_SETUP_MANAGER* RF32SM;

// generic RF driver property manager object pointer
extern UTL_PROPERTY_MANAGER* RF32PM;

// hardware object pointer
extern RF32_HARDWARE* RF32HW;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VALIDATE METHODS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_DIG_MEASURE_SETUP::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RF32_PR_DIG_MEASURE_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_DIG_MEASURE_STRUCT& st = (const UTL_RF_DIG_MEASURE_STRUCT&) value;

	// get # of pins
	int num_pins = pins.GetNumPins();

	// validate sample rate or converter rate and decimation ratio
	if (st.DecimationRatio == UTL_VOID)
	{
		// validate sample rate
		if (st.SampleRate != UTL_VOID)
		if (!(RF32PM->ValidateProperty(UTL_RF_PR_SAMPLE_RATE, pins, FloatM1D(num_pins, FloatM(st.SampleRate)))))
			return false;
	}
	else
	{
		// validate converter rate
		if (st.SampleRate != UTL_VOID)
			if (!(RF32PM->ValidateProperty(UTL_RF_PR_CONVERTER_RATE, pins, FloatM1D(num_pins, FloatM(st.SampleRate)))))
				return false;

		// validate decimation ratio
		if (!(RF32PM->ValidateProperty(UTL_RF_PR_DECIMATION_RATIO, pins, UnsignedM1D(num_pins, UnsignedM(st.DecimationRatio)))))
			return false;
	}

		// validate samples
	if (!(RF32PM->ValidateProperty(UTL_RF_PR_SAMPLES, pins, UnsignedM1D(num_pins, UnsignedM(st.Samples)))))
		return false;

	// validate filter frequency
	if (!(RF32PM->ValidateProperty(UTL_RF_PR_DIG_FILTER_FREQUENCY, pins, FloatM1D(num_pins, FloatM(st.FilterFrequency)))))
		return false;

	// validate averages
	if (!(RF32PM->ValidateProperty(UTL_RF_PR_AVERAGES, pins, UnsignedM1D(num_pins, UnsignedM(st.Averages)))))
		return false;

	// validate precision
	if (!(st.Precision == UTL_VOID))
		if (!(RF32PM->ValidateProperty(UTL_RF_PR_PRECISION, pins, RFPrecisionM1D(pins.GetNumPins(), RFPrecisionM(st.Precision)))))
			return false;

	// validate loops
	if (!(RF32PM->ValidateProperty(UTL_RF_PR_LOOPS, pins, UnsignedM1D(num_pins, UnsignedM(st.Loops)))))
		return false;

	// down conversion
	if (st.Task == UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK)
	{
		// validate carrier
		if (!(RF32PM->ValidateProperty(UTL_RF_PR_CARRIER, pins, FloatM1D(num_pins, FloatM(st.Carrier)))))
			return false;

		// validate frequency type
		if (!(RF32PM->ValidateProperty(UTL_RF_PR_FREQUENCY_TYPE, pins, RFFrequencyTypeM1D(pins.GetNumPins(), RFFrequencyTypeM(st.FrequencyType)))))
			return false;

		// validate IF or LO frequency FIX
		//if (!(RF32PM->ValidateProperty(UTL_RF_PR_IF_LO_FREQUENCY, pins, FloatM1D(num_pins, st.Frequency))))
		//  return false;
	}

	// otherwise return valid
	return true;
}

bool UTL_RF32_PR_DIG_MEASURE_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_DIG_MEASURE_STRUCT& st = (const UTL_RF_DIG_MEASURE_STRUCT&) value;

	// validate sample rate
	if (!(RF32SampleRate->Validate(hw_type, st.SampleRate)))
		return false;

	// validate samples
	if (!(RF32Samples->Validate(hw_type, st.Samples)))
		return false;

	// validate filter frequency
	if (!(RF32DigFilterFrequency->Validate(hw_type, st.FilterFrequency)))
		return false;

	// validate averages
	if (!(RF32Averages->Validate(hw_type, st.Averages)))
		return false;

	// validate precision
	if (!(st.Precision == UTL_VOID))
		if (!(RF32Precision->Validate(hw_type, RFPrecisionM(st.Precision))))
			return false;

	// validate loops
	if (!(RF32Loops->Validate(hw_type, st.Loops)))
		return false;

	// down conversion
	if (st.Task == UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK)
	{
		// validate carrier
		if (!(RF32Carrier->Validate(hw_type, FloatM(st.Carrier))))
			return false;

		// validate frequency type
		if (!(RF32FrequencyType->Validate(hw_type, RFFrequencyTypeM(st.FrequencyType))))
			return false;

		// validate decimation ratio
		if (!(st.DecimationRatio == UTL_VOID))
			if (!(RF32DecimationRatio->Validate(hw_type, st.DecimationRatio)))
				return false;
	}

	// otherwise return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_ENVELOPE_POWER::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RF32_PR_ENVELOPE_POWER::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_ENVELOPE_POWER_STRUCT& st = (const UTL_RF_ENVELOPE_POWER_STRUCT&) value;

	// otherwise return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_FREQUENCY_DOMAIN_READ_DATA::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RF32_PR_FREQUENCY_DOMAIN_READ_DATA::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_FREQUENCY_DOMAIN_STRUCT& st = (const UTL_RF_FREQUENCY_DOMAIN_STRUCT&) value;

	// otherwise return valid
	return true;
}

bool UTL_RF32_PR_FREQUENCY_DOMAIN_READ_DATA::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_FREQUENCY_DOMAIN_STRUCT& st = (const UTL_RF_FREQUENCY_DOMAIN_STRUCT&) value;

	// otherwise return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_GENERATOR_COMMAND::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RF32_PR_GENERATOR_COMMAND::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_GENERATOR_COMMAND_STRUCT& st = (const UTL_RF_GENERATOR_COMMAND_STRUCT&) value;

	// validate task
	if (st.Task != UTL_RF_GENERATOR_COMMAND_TASK && st.Task != UTL_RF_GENERATOR_RESPONSE_TASK)
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
		return false;
	}

	// otherwise return valid
	return true;
}

bool UTL_RF32_PR_GENERATOR_COMMAND::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_GENERATOR_COMMAND_STRUCT& st = (const UTL_RF_GENERATOR_COMMAND_STRUCT&) value;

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
// UTL_RF32_PR_MEASURE_SETUP::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RF32_PR_MEASURE_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_MEASURE_STRUCT& st = (const UTL_RF_MEASURE_STRUCT&) value;

	// get # of pins
	int num_pins = pins.GetNumPins();

	// validate task
	if (st.Task != UTL_RF_MEASURE_SETUP_TASK && st.Task != UTL_RF_HARMONICS_MEASURE_SETUP_TASK)
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
		return false;
	}

	// validate mode
	if (!(RF32PM->ValidateProperty(UTL_RF_PR_MEASURE_MODE, pins, RFMeasureModeM1D(num_pins, RFMeasureModeM(st.Mode)))))
		return false;

	// validate level
	if (!(RF32PM->ValidateProperty(UTL_RF_PR_MEASURE_LEVEL, pins, st.Level)))
		return false;

	// validate frequency
	if (!(RF32PM->ValidateProperty(UTL_RF_PR_MEASURE_FREQUENCY, pins, st.Frequency)))
		return false;

	// validate resolution bandwidth
	if (!(RF32PM->ValidateProperty(UTL_RF_PR_RESOLUTION_BANDWIDTH, pins, st.ResolutionBandwidth)))
		return false;

	// validate averages
	if (!(RF32PM->ValidateProperty(UTL_RF_PR_AVERAGES, pins, UnsignedM1D(num_pins, UnsignedM(st.Averages)))))
		return false;

	// validate average mode
	if (!(RF32PM->ValidateProperty(UTL_RF_PR_AVERAGE_MODE, pins, RFAverageModeM1D(num_pins, RFAverageModeM(st.AverageMode)))))
		return false;

	// validate harmonic against measure mode
	if (st.Mode != RF_REFLECTED && st.Harmonic > 1)
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Harmonic measurements only valid with RF_REFLECTED measure mode", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
		return false;
	}

    //validate measurement freq vs setup type
	if ((st.Harmonic * st.Frequency) > 8e9) // normal RF measure is limited to 8GHz
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RF measurements over 8GHz are only supported with RF_MEASURE_EXTENDED setup. ", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
		return false;
	}

	// otherwise return valid
	return true;
}

bool UTL_RF32_PR_MEASURE_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_MEASURE_STRUCT& st = (const UTL_RF_MEASURE_STRUCT&) value;

	// validate task
	if (st.Task != UTL_RF_MEASURE_SETUP_TASK && st.Task != UTL_RF_HARMONICS_MEASURE_SETUP_TASK)
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
		return false;
	}

	// reject zero span with power averaging

	// validate mode
	if (!(RF32MeasureMode->Validate(hw_type, RFMeasureModeM(st.Mode))))
		return false;

	// validate level
	if (!(RF32MeasureLevel->Validate(hw_type, st.Level[pin_index])))
		return false;

	// validate frequency
	if (!(RF32MeasureFrequency->Validate(hw_type, st.Frequency[pin_index])))
		return false;

	// validate resolution bandwidth
	if (!(RF32ResolutionBandwidth->Validate(hw_type, st.ResolutionBandwidth[pin_index])))
		return false;

	// validate averages
	if (!(RF32Averages->Validate(hw_type, UnsignedM(st.Averages))))
		return false;

	// validate average mode
	if (!(RF32AverageMode->Validate(hw_type, RFAverageModeM(st.AverageMode))))
		return false;

	// validate harmonic against measure mode
	if (st.Mode != RF_REFLECTED && st.Harmonic > 1)
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Harmonic measurements only valid with RF_REFLECTED measure mode", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
		return false;
	}

    //validate measurement freq vs setup type
	if ((st.Harmonic * st.Frequency[pin_index]) > 8e9) // normal RF measure is limited to 8GHz
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RF measurements over 8GHz are only supported with RF_MEASURE_EXTENDED setup. ", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
		return false;
	}

	// otherwise return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_MEASURE_LO_FREQUENCY
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RF32_PR_MEASURE_LO_FREQUENCY::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	//
	const UTL_RF_MEASURE_LO_FREQUENCY_STRUCT  &st = (const UTL_RF_MEASURE_LO_FREQUENCY_STRUCT &) value;

	// validate task
	//
	if (st.Task != UTL_RF_MEASURE_LO_FREQUENCY_TASK )
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
		return false;
	}

	// RF gain
	//
	if (!(RF32PM->ValidateProperty(UTL_RF_PR_LO_FREQUENCY, pins, st.Frequency)))
	  return false;
	
	// IF gain
	//
	if (!(RF32PM->ValidateProperty(UTL_RF_PR_LO_OFFSET, pins, st.Offset)))
	  return false;
	

	return true;
}

bool UTL_RF32_PR_MEASURE_LO_FREQUENCY::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	//
	const UTL_RF_MEASURE_LO_FREQUENCY_STRUCT &st = (const UTL_RF_MEASURE_LO_FREQUENCY_STRUCT &) value;

	// validate task
	//
	if (st.Task != UTL_RF_MEASURE_LO_FREQUENCY_TASK)
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
		return false;
	}

	// RF gain
	//
	if (!(RF32LOFrequency->Validate(hw_type, st.Frequency[ pin_index ])))
	  return false;
	
	// IF gain
	//
	if (!(RF32LOOffset->Validate(hw_type, st.Offset[ pin_index ])))
	  return false;
	
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_MEASURE_START::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RF32_PR_MEASURE_START::Validate (const utl_IPinML& pins, const int& value) const
{
	// otherwise return valid
	return true;
}

bool UTL_RF32_PR_MEASURE_START::Validate (int hw_type, int pin_index, const int& value) const
{
	// otherwise return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_NOISE_MEASURE_SETUP::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RF32_PR_NOISE_MEASURE_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_NOISE_MEASURE_STRUCT& st = (const UTL_RF_NOISE_MEASURE_STRUCT&) value;

	// validate frequency
	if (!(RF32PM->ValidateProperty(UTL_RF_PR_MEASURE_FREQUENCY, pins, st.Frequency)))
		return false;

	// validate source frequency (y factor only and optional)
	if (st.Task == UTL_RF_NOISE_YFACTOR_MEASURE_SETUP_TASK)
		if (!(st.SrcFrequency == UTL_VOID))
			if (!(RF32PM->ValidateProperty(UTL_RF_PR_FREQUENCY_TONE_1, pins, st.SrcFrequency)))
				return false;

			// validate dut gain
	if (!(st.DUTGain == UTL_VOID))
		if (!(RF32PM->ValidateProperty(UTL_RF_PR_DUT_GAIN, pins, st.DUTGain)))
			return false;

		// validate averages
	if (!(RF32PM->ValidateProperty(UTL_RF_PR_AVERAGES, pins, UnsignedM1D(pins.GetNumPins(), UnsignedM(st.Averages)))))
		return false;

	// otherwise return valid
	return true;
}

bool UTL_RF32_PR_NOISE_MEASURE_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_NOISE_MEASURE_STRUCT& st = (const UTL_RF_NOISE_MEASURE_STRUCT&) value;

	// validate frequency
	if (!(RF32MeasureFrequency->Validate(hw_type, st.Frequency[pin_index])))
		return false;

	// validate source frequency (y factor only and optional)
	if (st.Task == UTL_RF_NOISE_YFACTOR_MEASURE_SETUP_TASK)
		if (!(st.SrcFrequency == UTL_VOID))
			if (!(RF32FrequencyTone1->Validate(hw_type, st.SrcFrequency[pin_index])))
				return false;

			// validate dut gain
	if (!(st.DUTGain == UTL_VOID))
		if (!(RF32DUTGain->Validate(hw_type, st.DUTGain[pin_index])))
		return false;

	// validate averages
	if (!(RF32Averages->Validate(hw_type, UnsignedM(st.Averages))))
		return false;

	// otherwise return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_PATH_MODE::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RF32_PR_PATH_MODE::Validate (const utl_IPinML& pins, const RFPathModeM1D& mode) const
{
	// call base class validation
	if (!UTL_PROPERTY_ENUM_PM1D<RF_PATH_MODE>::Validate(pins, mode))
		return false;

	// check if valid stored path
	utl_IPinMLIter i_pin;
	utl_IREnumM1DIter i_mode(mode, i_pin);
	for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
		if (*i_mode == RF_PATH_LOCKED)
			if (RF32SourcePath->GetCache((*i_pin).GetInstance()) == RF_SRC_PATH_UNKNOWN && RF32ReceivePath->GetCache((*i_pin).GetInstance()) == RF_RCV_PATH_UNKNOWN)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Path cannot be locked before being set", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
				return false;
			}

	// otherwise return valid
	return true;
}

bool UTL_RF32_PR_PATH_MODE::Validate (int hw_type, const RFPathModeM& mode) const
{
	// call base class validation
	return UTL_PROPERTY_ENUM_PM1D<RF_PATH_MODE>::Validate(hw_type, mode);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_RECV_RX_DSA_WRITE::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RF32_PR_RECV_RX_DSA_WRITE::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const{
	// get reference to struct
	//
	const UTL_RF_RECV_RX_DSA_STRUCT &st = (const UTL_RF_RECV_RX_DSA_STRUCT &) value;

	// validate task
	//
	if (st.Task != UTL_RF_RECV_RX_DSA_TASK)
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
		return false;
	}

    // No need to validate the value here, done by GetConstraints()

	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SOURCE_SETUP::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RF32_PR_SOURCE_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_SOURCE_STRUCT& st = (const UTL_RF_SOURCE_STRUCT&) value;

	// validate task
	if (st.Task != UTL_RF_SOURCE_TASK && st.Task != UTL_RF_SOURCE_PATH_TASK)
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
		return false;
	}

	// check if valid stored path when in locked mode
	if (st.Path == RF_SRC_PATH_UNKNOWN)
		for (utl_IPinMLIter  i_pin = pins.Begin(); !i_pin.End(); i_pin++)
			if (RF32PathMode->GetCache((*i_pin).GetInstance()) == RF_PATH_LOCKED && RF32SourcePath->GetCache((*i_pin).GetInstance()) == RF_SRC_PATH_UNKNOWN)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unlock path before setting the source", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
				return false;
			}

	// validate level tone 1
	if (st.Path == UTL_VOID && !(RF32PM->ValidateProperty(UTL_RF_PR_LEVEL_TONE_1, pins, st.Level1)))
		return false;

	// validate level tone 2
	if (st.Path == UTL_VOID && RF32SM->IsMultiTone())
	{ 
		ProfilerContext	pc( "NoTest" );

		int num_pins = pins.GetNumPins();
		FloatM1D level = MATH.Log(MATH.Pow(FloatM1D(num_pins, 10.0), st.Level1 / 10.0) + MATH.Pow(FloatM1D(num_pins, 10.0), st.Level2 / 10.0)) * 10.0;
		if (!(RF32PM->ValidateProperty(UTL_RF_PR_LEVEL_TONE_1, pins, level)))
			return false;
	}

	// validate frequency tone 1
	if (st.Path == UTL_VOID && !(RF32PM->ValidateProperty(UTL_RF_PR_FREQUENCY_TONE_1, pins, st.Frequency1)))
		return false;

	// validate frequency tone 2
	if (st.Path == UTL_VOID && RF32SM->IsMultiTone() && !(RF32PM->ValidateProperty(UTL_RF_PR_FREQUENCY_TONE_2, pins, st.Frequency2)))
		return false;

    // validate MaxLevel with a warning 
    if (st.Path == UTL_VOID && st.MaxLevel != UTL_VOID )
    {
        double maxLevel = st.MaxLevel;
        if (maxLevel < -120 || maxLevel > RF32_SOURCE_MAX_LEVEL)
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, "MaxLevel value out of system range", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
            return false;
        }

        //iterate through all levels passed in and make sure MaxLevel is >= to them
        utl_IPinMLIter i_pin;
        utl_IRFloatM1DIter i_level1(st.Level1, i_pin);
        utl_IRFloatM1DIter i_level2(st.Level2, i_pin);

        for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
        {
            if (*i_level1 > maxLevel)
            {
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Invalid Level used for Tone 1- no level can be greater than MaxLevel", (*i_pin).GetPinName(), (*i_pin).GetSite(), "Property", this->GetName(), __FILE__, __LINE__);
                return false;
            }

            if (RF32SM->IsMultiTone() && *i_level2 > maxLevel)
            {
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Invalid Level used for Tone 2- no level can be greater than MaxLevel", (*i_pin).GetPinName(), (*i_pin).GetSite(), "Property", this->GetName(), __FILE__, __LINE__);
                return false;
            }
        }
    }

	// otherwise return valid
	return true;
}

bool UTL_RF32_PR_SOURCE_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_SOURCE_STRUCT& st = (const UTL_RF_SOURCE_STRUCT&) value;

	// validate task
	if (st.Task != UTL_RF_SOURCE_TASK && st.Task != UTL_RF_SOURCE_PATH_TASK)
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
		return false;
	}

	// validate level tone 1
	if (st.Path == UTL_VOID && !(RF32LevelTone1->Validate(hw_type, st.Level1[pin_index])))
		return false;

	// validate level tone 2
	if (st.Path == UTL_VOID && RF32SM->IsMultiTone() && !(RF32LevelTone2->Validate(hw_type, st.Level2[pin_index])))
		return false;

	// validate frequency tone 1
	if (st.Path == UTL_VOID && !(RF32FrequencyTone1->Validate(hw_type, st.Frequency1[pin_index])))
		return false;

	// validate frequency tone 2
	if (st.Path == UTL_VOID && RF32SM->IsMultiTone() && !(RF32FrequencyTone2->Validate(hw_type, st.Frequency2[pin_index])))
		return false;

	// otherwise return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_TIME_DOMAIN_READ_DATA::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RF32_PR_TIME_DOMAIN_READ_DATA::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_TIME_DOMAIN_STRUCT& st = (const UTL_RF_TIME_DOMAIN_STRUCT&) value;

	// otherwise return valid
	return true;
}

bool UTL_RF32_PR_TIME_DOMAIN_READ_DATA::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_TIME_DOMAIN_STRUCT& st = (const UTL_RF_TIME_DOMAIN_STRUCT&) value;

	// otherwise return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_USER_MEASURE_READ_DATA::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RF32_PR_USER_MEASURE_READ_DATA::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_USER_MEASURE_READ_STRUCT& st = (const UTL_RF_USER_MEASURE_READ_STRUCT&) value;

	// otherwise return valid
	return true;
}

bool UTL_RF32_PR_USER_MEASURE_READ_DATA::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_USER_MEASURE_READ_STRUCT& st = (const UTL_RF_USER_MEASURE_READ_STRUCT&) value;

	// otherwise return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_USER_MEASURE_SETUP::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RF32_PR_USER_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_USER_MEASURE_STRUCT& st = (const UTL_RF_USER_MEASURE_STRUCT&)value;

	// check if valid stored path when in locked mode
	if (st.Path == RF_RCV_PATH_UNKNOWN)
		for (utl_IPinMLIter  i_pin = pins.Begin(); !i_pin.End(); i_pin++)
			if (RF32PathMode->GetCache((*i_pin).GetInstance()) == RF_PATH_LOCKED && RF32ReceivePath->GetCache((*i_pin).GetInstance()) == RF_RCV_PATH_UNKNOWN)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unlock path before setting the measure", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
				return false;
			}

	// validate mode
	if (!(RF32PM->ValidateProperty(UTL_RF_PR_MEASURE_MODE, pins, RFMeasureModeM1D(pins.GetNumPins(), RFMeasureModeM(st.Mode)))))
		return false;

	// validate level
	if (!(RF32PM->ValidateProperty(UTL_RF_PR_MEASURE_LEVEL, pins, st.Level)))
		return false;

	// validate frequency
	if (!(RF32PM->ValidateProperty(UTL_RF_PR_MEASURE_FREQUENCY, pins, st.Frequency)))
		return false;

	// validate LO offset
	if (!(RF32PM->ValidateProperty(UTL_RF_PR_LO_OFFSET, pins, st.LOOffset)))
		return false;

	// validate harmonic
	if (!(RF32PM->ValidateProperty(UTL_RF_PR_HARMONIC, pins, st.Harmonic)))
		return false;

	// validate filter type
	if (!(st.FilterType == UTL_VOID))
		if (!(RF32PM->ValidateProperty(UTL_RF_PR_FILTER_TYPE, pins, RFFilterTypeM1D(pins.GetNumPins(), RFFilterTypeM(st.FilterType)))))
			return false;

		// validate filter frequency
	if (!(st.FilterFrequency == UTL_VOID))
		if (!(RF32PM->ValidateProperty(UTL_RF_PR_FILTER_FREQUENCY, pins, st.FilterFrequency)))
			return false;

		// validate diplexer frequency
	if (!(st.DiplexerFrequency == UTL_VOID))
		if (!(RF32PM->ValidateProperty(UTL_RF_PR_DIPLEXER_FREQUENCY, pins, st.DiplexerFrequency)))
			return false;

		// validate occupied bandwidth
	if (!(st.OccupiedBandwidth == UTL_VOID))
		if (!(RF32PM->ValidateProperty(UTL_RF_PR_OCCUPIED_BANDWIDTH, pins, st.OccupiedBandwidth)))
			return false;

	// validate harmonic against measure mode
	if (st.Mode != RF_REFLECTED && st.Harmonic > 1)
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Harmonic measurements only valid with RF_REFLECTED measure mode", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
		return false;
	}

    //validate measurement freq vs setup type
	if ((st.Harmonic * st.Frequency) > 8e9) // normal RF harmonic measure is limited to 8GHz
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RF Harmonic measurements over 8GHz are only supported with RF_MEASURE_EXTENDED setup. ", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
		return false;
	}

	// otherwise return valid
	return true;
}

bool UTL_RF32_PR_USER_MEASURE_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_USER_MEASURE_STRUCT& st = (const UTL_RF_USER_MEASURE_STRUCT&) value;

	// validate mode
	if (!(RF32MeasureMode->Validate(hw_type, RFMeasureModeM(st.Mode))))
		return false;

	// validate level
	if (!(RF32MeasureLevel->Validate(hw_type, st.Level[pin_index])))
		return false;

	// validate frequency
	if (!(RF32MeasureFrequency->Validate(hw_type, st.Frequency[pin_index])))
		return false;

	// validate LO offset
	if (!(RF32LOOffset->Validate(hw_type, st.LOOffset[pin_index])))
		return false;

	// validate filter type
	if (!(st.FilterType == UTL_VOID))
		if (!(RF32FilterType->Validate(hw_type, RFFilterTypeM(st.FilterType))))
			return false;

		// validate filter frequency
	if (!(st.FilterFrequency == UTL_VOID))
		if (!(RF32FilterFrequency->Validate(hw_type, st.FilterFrequency[pin_index])))
			return false;

		// validate diplexer frequency
	if (!(st.DiplexerFrequency == UTL_VOID))
		if (!(RF32DiplexerFrequency->Validate(hw_type, st.DiplexerFrequency[pin_index])))
			return false;

		// validate occupied bandwidth
	if (!(st.OccupiedBandwidth == UTL_VOID))
		if (!(RF32OccupiedBandwidth->Validate(hw_type, st.OccupiedBandwidth[pin_index])))
			return false;

	// validate harmonic against measure mode
	if (st.Mode != RF_REFLECTED && st.Harmonic > 1)
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Harmonic measurements only valid with RF_REFLECTED measure mode", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
		return false;
	}


	if ((st.Harmonic * st.Frequency[pin_index]) > 8e9) // normal RF measure is limited to 8GHz
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RF measurements over 8GHz are only supported with RF_MEASURE_EXTENDED setup. ", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
		return false;
	}

	// otherwise return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_VECTOR_1PORT_MEASURE_SETUP::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RF32_PR_VECTOR_1PORT_MEASURE_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_VECTOR_MEASURE_STRUCT& st = (const UTL_RF_VECTOR_MEASURE_STRUCT&) value;

	// validate level
	if (!(RF32PM->ValidateProperty(UTL_RF_PR_MEASURE_LEVEL, pins, FloatM1D(pins.GetNumPins(), st.Level))))
		return false;

	// validate frequency
	for (unsigned short index = 0 ; index < st.Frequency.GetSize() ; index++)
	{
		double frequency = st.Frequency[index];
		if (!(RF32PM->ValidateProperty(UTL_RF_PR_MEASURE_FREQUENCY, pins, FloatM1D(pins.GetNumPins(), FloatM(frequency)))))
			return false;
	}

	// validate averages
	if (!(RF32PM->ValidateProperty(UTL_RF_PR_AVERAGES, pins, UnsignedM1D(pins.GetNumPins(), UnsignedM(st.Averages)))))
		return false;

	// otherwise return valid
	return true;
}

bool UTL_RF32_PR_VECTOR_1PORT_MEASURE_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_VECTOR_MEASURE_STRUCT& st = (const UTL_RF_VECTOR_MEASURE_STRUCT&) value;

	// validate level
	if (!(RF32MeasureLevel->Validate(hw_type, st.Level)))
		return false;

	// validate frequency
	for (unsigned short frequency = 0 ; frequency < st.Frequency.GetSize() ; frequency++)
	{
		if (!(RF32MeasureFrequency->Validate(hw_type, FloatM(st.Frequency[frequency]))))
			return false;
	}

	// validate averages
	if (!(RF32Averages->Validate(hw_type, UnsignedM(st.Averages))))
		return false;

	// otherwise return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_VECTOR_2PORT_MEASURE_SETUP::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RF32_PR_VECTOR_2PORT_MEASURE_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_VECTOR_MEASURE_STRUCT& st = (const UTL_RF_VECTOR_MEASURE_STRUCT&) value;

	// validate level
	if (!(RF32PM->ValidateProperty(UTL_RF_PR_MEASURE_LEVEL, pins, FloatM1D(pins.GetNumPins(), st.Level))))
		return false;

	// validate frequency
	for (unsigned short index = 0 ; index < st.Frequency.GetSize() ; index++)
	{
		double frequency = st.Frequency[index];
		if (!(RF32PM->ValidateProperty(UTL_RF_PR_MEASURE_FREQUENCY, pins, FloatM1D(pins.GetNumPins(), FloatM(frequency)))))
			return false;
	}

	// validate averages
	if (!(RF32PM->ValidateProperty(UTL_RF_PR_AVERAGES, pins, UnsignedM1D(pins.GetNumPins(), UnsignedM(st.Averages)))))
		return false;

	// otherwise return valid
	return true;
}

bool UTL_RF32_PR_VECTOR_2PORT_MEASURE_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_VECTOR_MEASURE_STRUCT& st = (const UTL_RF_VECTOR_MEASURE_STRUCT&) value;

	// validate level
	if (!(RF32MeasureLevel->Validate(hw_type, st.Level)))
		return false;

	// validate frequency
	for (unsigned short frequency = 0 ; frequency < st.Frequency.GetSize() ; frequency++)
		if (!(RF32MeasureFrequency->Validate(hw_type, FloatM(st.Frequency[frequency]))))
			return false;

		// validate averages
	if (!(RF32Averages->Validate(hw_type, UnsignedM(st.Averages))))
		return false;

	// otherwise return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_VECTOR_MEASURE_READ_DATA::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RF32_PR_VECTOR_MEASURE_READ_DATA::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_VECTOR_MEASURE_READ_STRUCT& st = (const UTL_RF_VECTOR_MEASURE_READ_STRUCT&) value;

	// otherwise return valid
	return true;
}

bool UTL_RF32_PR_VECTOR_MEASURE_READ_DATA::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_VECTOR_MEASURE_READ_STRUCT& st = (const UTL_RF_VECTOR_MEASURE_READ_STRUCT&) value;

	// otherwise return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_IF_OUTPUT_SETUP::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RF32_PR_IF_OUTPUT_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_RF_CONNECT_IF_OUTPUT_STRUCT& st =(const UTL_RF_CONNECT_IF_OUTPUT_STRUCT&) value;

	if ( pins.GetNumPins() > 1 )
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid number of pins specified: cannot be greater than 1", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);  
		return false;
	}

	if ( (st.Task != UTL_RF_CONNECT_TASK)
			 && (st.Task != UTL_RF_DISCONNECT_TASK) )
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);  
		return false;
	}

	if ( st.Output != RF_IF_TO_ANALOG_MONITOR )
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Output; RF_IF_TO_ANALOG_MONITOR is the only valid Output", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);  
		return false;
	}



	return true;
}

bool UTL_RF32_PR_IF_OUTPUT_SETUP::Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_RF_CONNECT_IF_OUTPUT_STRUCT& st =(const UTL_RF_CONNECT_IF_OUTPUT_STRUCT&) value;

	if ( (st.Task != UTL_RF_CONNECT_TASK)
			 && (st.Task != UTL_RF_DISCONNECT_TASK) )
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);  
		return false;
	}

	if ( st.Output != RF_IF_TO_ANALOG_MONITOR )
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Output; RF_IF_TO_ANALOG_MONITOR is the only valid Output", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);  
		return false;
	}

	return true;
}



//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_TO_DSP_PR_GAIN_OFFSET::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RF32_PR_TO_DSP_GAIN_OFFSET::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_TO_DSP_GAIN_OFFSET_STRUCT& st = (const UTL_RF_TO_DSP_GAIN_OFFSET_STRUCT&) value;
// call the validation of the DSP property
   
    if(st.Type != UTL_VOID)
      if(st.Type == DSP_AUTO_GAIN)
	    {                                                                                                                                                                                                                      
		    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid DSP Gain Type", UTL_VOID, NO_SITES, "Property", this->GetName(),  __FILE__, __LINE__);      
		    return false;                                                                                                                                                                                                  // otherwise return valid
	    }  
                                                                                                                                                                                                                  return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_TO_DSP_PR_GAIN_OFFSET::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RF32_PR_TO_DSP_GAIN_OFFSET::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_TO_DSP_GAIN_OFFSET_STRUCT& st = (const UTL_RF_TO_DSP_GAIN_OFFSET_STRUCT&) value;
  
    if(st.Type != UTL_VOID)
      if(st.Type == DSP_AUTO_GAIN)                                                                                                                                                                                                              	// otherwise return valid
	    {                                                                                                                                                                                                                                         	return true;
		    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid DSPGainTypeS", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);                                                                         }
		    return false;                                                                                                                                                                                                  // otherwise return valid
	    }
	    
	    
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_MEASURE_FREQUENCY::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RF32_PR_MEASURE_FREQUENCY::Validate (const utl_IPinML& pins, const FloatM1D& value) const
{

    //perform base class validate to check constraints
    if (!UTL_PROPERTY_FLOAT_PM1D::Validate(pins,value))
	return false;

    if (value.GetDataConfig() == UTL::SV_SCALAR_S)
	return true;
    else
    {
    	//since RF32 only supports one measurement frequency, we will check here if all the values in this FloatM1D are the same
	utl_IPinMLIter i_pin = pins.Begin();
	utl_IRFloatM1DIter i_frequency (value, i_pin);
		
	double freqValue = *i_frequency;
	i_pin++;
		
	for (; !i_pin.End(); i_pin++)
	{
		if (*i_frequency != freqValue)
		{
		       	UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Measure Frequency- RF32 only accepts a single value for this property", UTL_VOID, NO_SITES,
			"Property", this->GetName(), "Frequency", value, __FILE__, __LINE__);
			return false;
		}
	
	}

     }
	
     return true;

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_MEASURE_FREQUENCY::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RF32_PR_MEASURE_FREQUENCY::Validate (int& hw_type, const FloatM value) const
{

	SiteIter si = ActiveSites.Begin();
	double freqValue = value[*si];
		
	for (; !si.End(); ++si)
	{
		if (value[*si] != freqValue)
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Measure Frequency- RF32 only accepts a single value for this property", UTL_VOID, NO_SITES,
			"Property", this->GetName(), "Frequency", value, __FILE__, __LINE__);
			return false;
		}
	}
	
	return true;

}	    
	    
 //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_MEASURE_FREQUENCY_STEP::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RF32_PR_MEASURE_FREQUENCY_STEP::Validate (const utl_IPinML& pins, const FloatM1D& value) const
{

    //perform base class validate to check constraints
    if (!UTL_PROPERTY_FLOAT_PM1D::Validate(pins,value))
	return false;

	utl_IPinMLIter i_pin = pins.Begin();
	utl_IRFloatM1DIter i_frequency (value, i_pin);

	double freqValue = *i_frequency;
	RF32_SWEPT_MEASURE_COMMON_SETTING commonData = RF32_DATA::GetSweptMeasureCommonData();
	unsigned long fstep = commonData.freqStepSize;

	// For swept measures the frequency step must be an even multiple of the minimum step size
	if (fmod(freqValue, fstep) != 0)
	{
		char s[1024];
		sprintf(s, "Invalid Measure Frequency Step - Must be an even multiple of %lu kHz", fstep/1000);
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s, UTL_VOID, NO_SITES,
		"Property", this->GetName(), "Frequency Step", value, __FILE__, __LINE__);

		return false;
	}

    if (value.GetDataConfig() == UTL::SV_SCALAR_S)
	{
		return true;
	}
    else
    {
		i_pin++;			
		//since RF32 only supports one measurement frequency, we will check here if all the values in this FloatM1D are the same
		for (; !i_pin.End(); i_pin++)
		{
			if (*i_frequency != freqValue)
			{
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Measure Frequency Step- RF32 only accepts a single value for this property", UTL_VOID, NO_SITES,
				"Property", this->GetName(), "Frequency", value, __FILE__, __LINE__);
				return false;
			}
		
		}
     }
	
     return true;

}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_MEASURE_FREQUENCY_STEP::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RF32_PR_MEASURE_FREQUENCY_STEP::Validate (int& hw_type, const FloatM value) const
{

	SiteIter si = ActiveSites.Begin();
	double freqValue = value[*si];

	RF32_SWEPT_MEASURE_COMMON_SETTING commonData = RF32_DATA::GetSweptMeasureCommonData();
	unsigned long fstep = commonData.freqStepSize;

	// For swept measures the frequency step must be an even multiple of the minimum step size
	if (fmod(freqValue, fstep) != 0)
	{
		char s[1024];
		sprintf(s, "Invalid Measure Frequency Step - Must be an even multiple of %lu kHz", fstep/1000);
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s, UTL_VOID, NO_SITES,
		"Property", this->GetName(), "Frequency Step", value, __FILE__, __LINE__);

		return false;
	}

	for (; !si.End(); ++si)
	{
		if (value[*si] != freqValue)
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Measure Frequency Step- RF32 only accepts a single value for this property", UTL_VOID, NO_SITES,
			"Property", this->GetName(), "Frequency", value, __FILE__, __LINE__);
			return false;
		}
	}
	
	return true;

}	    

 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SWEPT_1PORT_MEASURE_SETUP::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RF32_PR_SWEPT_1PORT_MEASURE_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_SWEPT_MEASURE_STRUCT& st = (const UTL_RF_SWEPT_MEASURE_STRUCT&) value;

	// validate level
	if (!(RF32PM->ValidateProperty(UTL_RF_PR_MEASURE_LEVEL, pins, FloatM1D(pins.GetNumPins(), st.Level))))
		return false;

	// validate start frequency
	if (!(RF32PM->ValidateProperty(UTL_RF_PR_MEASURE_FREQUENCY, pins, FloatM1D(pins.GetNumPins(), FloatM(st.StartFrequency)))))
		return false;

	// validate stop frequency
	if (!(RF32PM->ValidateProperty(UTL_RF_PR_MEASURE_FREQUENCY, pins, FloatM1D(pins.GetNumPins(), FloatM(st.StopFrequency)))))
		return false;

	// validate frequency step
	if (!(RF32PM->ValidateProperty(UTL_RF_PR_MEASURE_FREQUENCY_STEP, pins, FloatM1D(pins.GetNumPins(), FloatM(st.FrequencyStep)))))
		return false;

	// validate averages
	if (!(RF32PM->ValidateProperty(UTL_RF_PR_AVERAGES, pins, UnsignedM1D(pins.GetNumPins(), UnsignedM(st.Averages)))))
		return false;


	// otherwise return valid
	return true;
}

bool UTL_RF32_PR_SWEPT_1PORT_MEASURE_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_SWEPT_MEASURE_STRUCT& st = (const UTL_RF_SWEPT_MEASURE_STRUCT&) value;

	// validate level
	if (!(RF32MeasureLevel->Validate(hw_type, st.Level)))
		return false;

	// validate start frequency
	if (!(RF32MeasureFrequency->Validate(hw_type, FloatM(st.StartFrequency))))
		return false;

	// validate stop frequency
	if (!(RF32MeasureFrequency->Validate(hw_type, FloatM(st.StopFrequency))))
		return false;

	// validate frequency step
	if (!(RF32MeasureFrequencyStep->Validate(hw_type, FloatM(st.FrequencyStep))))
		return false;

	// validate averages
	if (!(RF32Averages->Validate(hw_type, UnsignedM(st.Averages))))
		return false;

	// otherwise return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SWEPT_2PORT_MEASURE_SETUP::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RF32_PR_SWEPT_2PORT_MEASURE_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_SWEPT_MEASURE_STRUCT& st = (const UTL_RF_SWEPT_MEASURE_STRUCT&) value;

	// validate level
	if (!(RF32PM->ValidateProperty(UTL_RF_PR_MEASURE_LEVEL, pins, FloatM1D(pins.GetNumPins(), st.Level))))
		return false;

	// validate start frequency
	if (!(RF32PM->ValidateProperty(UTL_RF_PR_MEASURE_FREQUENCY, pins, FloatM1D(pins.GetNumPins(), FloatM(st.StartFrequency)))))
		return false;

	// validate stop frequency
	if (!(RF32PM->ValidateProperty(UTL_RF_PR_MEASURE_FREQUENCY, pins, FloatM1D(pins.GetNumPins(), FloatM(st.StopFrequency)))))
		return false;

	// validate frequency step
	if (!(RF32PM->ValidateProperty(UTL_RF_PR_MEASURE_FREQUENCY_STEP, pins, FloatM1D(pins.GetNumPins(), FloatM(st.FrequencyStep)))))
		return false;

	// validate averages
	if (!(RF32PM->ValidateProperty(UTL_RF_PR_AVERAGES, pins, UnsignedM1D(pins.GetNumPins(), UnsignedM(st.Averages)))))
		return false;

	// otherwise return valid
	return true;
}

bool UTL_RF32_PR_SWEPT_2PORT_MEASURE_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_SWEPT_MEASURE_STRUCT& st = (const UTL_RF_SWEPT_MEASURE_STRUCT&) value;

	// validate level
	if (!(RF32MeasureLevel->Validate(hw_type, st.Level)))
		return false;

	// validate start frequency
	if (!(RF32MeasureFrequency->Validate(hw_type, FloatM(st.StartFrequency))))
		return false;

	// validate stop frequency
	if (!(RF32MeasureFrequency->Validate(hw_type, FloatM(st.StopFrequency))))
		return false;

	// validate frequency step
	if (!(RF32MeasureFrequencyStep->Validate(hw_type, FloatM(st.FrequencyStep))))
		return false;

	// validate averages
	if (!(RF32Averages->Validate(hw_type, UnsignedM(st.Averages))))
		return false;

	// otherwise return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SWEPT_MEASURE_READ_DATA::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RF32_PR_SWEPT_MEASURE_READ_DATA::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_SWEPT_MEASURE_READ_STRUCT& st = (const UTL_RF_SWEPT_MEASURE_READ_STRUCT&) value;

	// otherwise return valid
	return true;
}

bool UTL_RF32_PR_SWEPT_MEASURE_READ_DATA::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_SWEPT_MEASURE_READ_STRUCT& st = (const UTL_RF_SWEPT_MEASURE_READ_STRUCT&) value;

	// otherwise return valid
	return true;
}	    
	    
  
          
