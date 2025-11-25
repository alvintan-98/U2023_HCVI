/*************************************************************************\
* (c) Copyright 2019-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// reddragon_validate.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// /vobs/idrivers
#include "rf/reddragon/reddragon.h"
#include "rf/reddragon/reddragon_properties.h"

// c++
#include <math.h>

#include "support_lib/reddragon_support/idriver/RedDragonSupport.h"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace REDDRAGON;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VALIDATE METHODS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_DIG_MEASURE_SETUP::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_REDDRAGON_PR_DIG_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_DIG_MEASURE_STRUCT& st = (const UTL_RF_DIG_MEASURE_STRUCT&)value;

	// get # of pins
	int num_pins = pins.GetNumPins();

//  Let DIGHB and WDSP validate these properties 
//	// validate sample rate or converter rate and decimation ratio
//    {	
//        if (st.DecimationRatio == UTL_VOID)
//        {
//            // validate sample rate
//            if (st.SampleRate != UTL_VOID)
//                if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_SAMPLE_RATE, pins, FloatM1D(num_pins, FloatM(st.SampleRate)))))
//                    return false;
//        }
//        else
//        {
//            // validate converter rate
//            if (st.SampleRate != UTL_VOID)
//                if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_CONVERTER_RATE, pins, FloatM1D(num_pins, FloatM(st.SampleRate)))))
//                    return false;
//    
//            // validate decimation ratio
//            if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_DECIMATION_RATIO, pins, UnsignedM1D(num_pins, UnsignedM(st.DecimationRatio)))))
//                return false;
//        }
    
  // validate samples
  if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_SAMPLES, pins, UnsignedM1D(num_pins, UnsignedM(st.Samples)))))
    return false;
     
  // validate filter type by the digitizer
  if (!(REDDRAGONDSPPM->ValidateProperty(UTL_DSP_PR_FILTER, REDDRAGONSM->GetDIGPins(), DSPFilterTypeM1D(REDDRAGONSM->GetDIGPins().GetNumPins(), DSPFilterTypeM(st.FilterType)))))
    return false;

	// validate filter frequency
	if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_DIG_FILTER_FREQUENCY, pins, FloatM1D(num_pins, FloatM(st.FilterFrequency)))))
		return false;

	// validate averages
	if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_AVERAGES, pins, UnsignedM1D(num_pins, UnsignedM(st.Averages)))))
		return false;

	// validate precision
	if (!(st.Precision == UTL_VOID))
		if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_PRECISION, pins, RFPrecisionM1D(pins.GetNumPins(), RFPrecisionM(st.Precision)))))
			return false;

	// validate loops
	if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_LOOPS, pins, UnsignedM1D(num_pins, UnsignedM(st.Loops)))))
		return false;

	// down conversion
	if (st.Task == UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK)
	{
		// validate carrier
		if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_CARRIER, pins, FloatM1D(num_pins, FloatM(st.Carrier)))))
			return false;

		// validate frequency type
		if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_FREQUENCY_TYPE, pins, RFFrequencyTypeM1D(pins.GetNumPins(), RFFrequencyTypeM(st.FrequencyType)))))
			return false;

        // validate IF or LO frequency
        if (st.FrequencyType == RF_IF_FREQUENCY)
        {        
            if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_DIG_IF_FREQUENCY, pins, FloatM1D(num_pins, st.Frequency))))
                return false;
        }
        else if (st.FrequencyType == RF_LO_FREQUENCY)
        {
            if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_DIG_LO_FREQUENCY, pins, FloatM1D(num_pins, st.Frequency))))
                return false;
        }
		
	}

	// otherwise return valid
	return true;
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_READ_SETUP::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_REDDRAGON_PR_READ_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{

    const UTL_RF_READ_SETUP_STRUCT& st = (UTL_RF_READ_SETUP_STRUCT &)value;

    // Check that the property is supported
    if(!REDDRAGONDSPPM->ValidateProperty(UTL_DSP_PR_READ_SETUP, REDDRAGONSM->GetDIGPins(),
                                         UTL_DSP_READ_SETUP_STRUCT(UTL_DSP_READ_SETUP_TASK, st.DecimationRatio, st.Carrier, 
                                           (st.FrequencyType == RF_LO_FREQUENCY) ? (st.Carrier - st.Frequency) : st.Frequency, 
                                           st.UndersamplingFactor, st.ResequenceModulo)))
    {
      return false;
    }

    // validate carrier
    if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_CARRIER, pins, FloatM1D(pins.GetNumPins(), FloatM(st.Carrier)))))
        return false;

    // validate frequency type
    if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_FREQUENCY_TYPE, pins, RFFrequencyTypeM1D(pins.GetNumPins(), RFFrequencyTypeM(st.FrequencyType)))))
        return false;

    // validate IF or LO frequency
    if (st.FrequencyType == RF_IF_FREQUENCY)
    {        
        if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_DIG_IF_FREQUENCY, pins, FloatM1D(pins.GetNumPins(), FloatM(st.Frequency)))))
            return false;
    }
    else if (st.FrequencyType == RF_LO_FREQUENCY)
    {
        if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_DIG_LO_FREQUENCY, pins, FloatM1D(pins.GetNumPins(), FloatM(st.Frequency)))))
            return false;
    }

    return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_ENVELOPE_POWER::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_REDDRAGON_PR_ENVELOPE_POWER::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	// const UTL_RF_ENVELOPE_POWER_STRUCT& st = (const UTL_RF_ENVELOPE_POWER_STRUCT&)value;

	// otherwise return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_GENERATOR_COMMAND::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_REDDRAGON_PR_GENERATOR_COMMAND::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_GENERATOR_COMMAND_STRUCT& st = (const UTL_RF_GENERATOR_COMMAND_STRUCT&)value;

	// validate task
	if (st.Task != UTL_RF_GENERATOR_COMMAND_TASK && st.Task != UTL_RF_GENERATOR_RESPONSE_TASK)
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
		return false;
	}
	
    if (st.Tone != RF_TONE_1 && st.Tone != RF_TONE_2)
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Tone- Please use Tone 1 or Tone 2 to select the generator associated with that tone", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
		return false;
	}

	// otherwise return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_MEASURE_SETUP::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_REDDRAGON_PR_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_MEASURE_STRUCT& st = (const UTL_RF_MEASURE_STRUCT&)value;

	// get # of pins
	int num_pins = pins.GetNumPins();

	// validate task
	if (st.Task != UTL_RF_MEASURE_SETUP_TASK && st.Task != UTL_RF_HARMONICS_MEASURE_SETUP_TASK)
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
		return false;
	}

	// validate mode
	if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_MEASURE_MODE, pins, RFMeasureModeM1D(num_pins, RFMeasureModeM(st.Mode)))))
		return false;

	// validate level
	if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_MEASURE_LEVEL, pins, st.Level)))
		return false;

	// validate frequency
	if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_MEASURE_FREQUENCY, pins, st.Frequency)))
		return false;

	// TODO, Niraj: Validate the st.Frequency is scalar
	// st.Frequency.GetScalarValue()

	// validate resolution bandwidth
	if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_RESOLUTION_BANDWIDTH, pins, st.ResolutionBandwidth)))
		return false;

	// Validate the st.ResolutionBandwidth is scalar across all pins of the active sites
	// warning: do not call GetScalarValue() which could throw an error if called within a SerMap iteration
	utl_IPinMLIter pinItr(pins.Begin());
	if (!pinItr.End()) {
		utl_IRFloatM1DIter resolutionBandwidthItr(st.ResolutionBandwidth, pinItr);
		double resolutionBandwidth(*resolutionBandwidthItr);
		for (++pinItr; !pinItr.End(); ++pinItr) {
			if (resolutionBandwidth != *resolutionBandwidthItr) {
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Resolution Bandwidth is not scalar", *REDDRAGONPM->GetCurrentPins(), NO_SITES, "Property", this->GetName(), "Resolution Bandwidth", st.ResolutionBandwidth, __FILE__, __LINE__);
				return false;
			}
		}
	}

	// validate averages
	if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_AVERAGES, pins, UnsignedM1D(num_pins, UnsignedM(st.Averages)))))
		return false;

	// validate average mode
	if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_AVERAGE_MODE, pins, RFAverageModeM1D(num_pins, RFAverageModeM(st.AverageMode)))))
		return false;

	if ((st.Task == UTL_RF_HARMONICS_MEASURE_SETUP_TASK) && ((st.SyncDDC != false) || (st.UTPSync != false)))
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Harmonic measurements only supported with SyncDDC = False and UTPSync = False.", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
		return false;
	}

	// At present not supporting LogAmp measurement
	if (REDDRAGONSM->UseLogAmp())
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RF measurements using LogAmp are not supported on RedDragon", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
		return false;
	}

	if ((st.Harmonic * st.Frequency) > REDDRAGON::REDDRAGON_FREQUENCY_MAX) // normal RF measure is limited to 10.6GHz
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RF measurements over 10.6GHz are only supported with RF_MEASURE_EXTENDED setup. ", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
		return false;
	}

	// otherwise return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_MEASURE_LO_FREQUENCY
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_REDDRAGON_PR_MEASURE_LO_FREQUENCY::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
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
	if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_LO_FREQUENCY, pins, st.Frequency)))
		return false;

	// IF gain
	//
	if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_LO_OFFSET, pins, st.Offset)))
		return false;
    // invalidate positive LO offset above 8.5GHz for apps use only, skip for DCV
    if (st.Offset > 0 && st.Frequency > REDDRAGON_MAX_FREQUENCY_SPEC && !REDDRAGON_DRIVER::GetRDDriver()->IsDiag())        
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "High side LO not allowed for measure freq > 8.5GHz. Use negative LO offset.", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
        return false;    
    }

	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_NOISE_MEASURE_SETUP::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_REDDRAGON_PR_NOISE_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_NOISE_MEASURE_STRUCT& st = (const UTL_RF_NOISE_MEASURE_STRUCT&)value;

	// validate frequency
	if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_MEASURE_FREQUENCY, pins, st.Frequency)))
		return false;

	// validate source frequency (y factor only and optional)
	if (st.Task == UTL_RF_NOISE_YFACTOR_MEASURE_SETUP_TASK)
		if (!(st.SrcFrequency == UTL_VOID))
			if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_FREQUENCY_TONE_1, pins, st.SrcFrequency)))
				return false;

	// validate dut gain
	if (!(st.DUTGain == UTL_VOID))
		if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_DUT_GAIN, pins, st.DUTGain)))
			return false;

	// validate averages
	if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_AVERAGES, pins, UnsignedM1D(pins.GetNumPins(), UnsignedM(st.Averages)))))
		return false;

	// validate DUTSparameters (not supported)
	if (!(st.DUTSparameters == UTL_VOID)) {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DUT SParameters not supported on RedDragon.", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
		return false;
	}
	
    // validate LO Mode
    if (st.LOMode != RF_HIGH_SIDE_LO && st.LOMode != RF_LOW_SIDE_LO)
    {   
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid LO Mode", UTL_VOID, NO_SITES, "Property", this->GetName(), "LO Mode", (RFLOModeS)st.LOMode, __FILE__, __LINE__);
        return false;
	}
	
    // validate Noise Mode
    if (st.NoiseMode < RF_NOISE_BW_1 || st.NoiseMode > RF_NOISE_BW_4)
    {   
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Noise Mode", UTL_VOID, NO_SITES, "Property", this->GetName(), "Noise Mode", (RFNOISEModeS)st.NoiseMode, __FILE__, __LINE__);
        return false;
    }


	// otherwise return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_PATH_MODE::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_REDDRAGON_PR_PATH_MODE::Validate(const utl_IPinML& pins, const RFPathModeM1D& mode) const
{
	// call base class validation
	if (!UTL_PROPERTY_ENUM_PM1D<RF_PATH_MODE>::Validate(pins, mode))
		return false;

	// check if valid stored path
	utl_IPinMLIter i_pin;
	utl_IREnumM1DIter i_mode(mode, i_pin);
	for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
		if (*i_mode == RF_PATH_LOCKED)
			if (REDDRAGONSourcePath->GetCache((*i_pin).GetInstance()) == RF_SRC_PATH_UNKNOWN && REDDRAGONReceivePath->GetCache((*i_pin).GetInstance()) == RF_RCV_PATH_UNKNOWN)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Path cannot be locked before being set", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
				return false;
			}

	// otherwise return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_SOURCE_SETUP::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_REDDRAGON_PR_SOURCE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_SOURCE_STRUCT& st = (const UTL_RF_SOURCE_STRUCT&)value;

	// validate task
	if (st.Task != UTL_RF_SOURCE_TASK && st.Task != UTL_RF_SOURCE_PATH_TASK)
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid SetSource API for Reddragon", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
		return false;
	}

	// check if valid stored path when in locked mode
	if (st.Path == RF_SRC_PATH_UNKNOWN)
		for (utl_IPinMLIter i_pin = pins.Begin(); !i_pin.End(); i_pin++)
			if (REDDRAGONPathMode->GetCache((*i_pin).GetInstance()) == RF_PATH_LOCKED && REDDRAGONSourcePath->GetCache((*i_pin).GetInstance()) == RF_SRC_PATH_UNKNOWN)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unlock path before setting the source", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
				return false;
			}

	// validate level tone 1
	if (st.Path == UTL_VOID && !(REDDRAGONPM->ValidateProperty(UTL_RF_PR_LEVEL_TONE_1, pins, st.Level1)))
		return false;

	// validate level tone 2
	if (st.Path == UTL_VOID && REDDRAGONSM->IsMultiTone())
	{
	
        if (st.Level2 == UTL_VOID || st.Frequency2 == UTL_VOID)
        {
        
        	UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Setup is Two-Tone, but no Level 2 or Freq 2 passed in", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
				return false;
        }
        
        // validate level tone 2
        if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_LEVEL_TONE_2, pins, st.Level2)))
            return false;
	
		int num_pins = pins.GetNumPins();
		FloatM1D level = MATH.Log(MATH.Pow(FloatM1D(num_pins, 10.0), st.Level1 / 10.0) + MATH.Pow(FloatM1D(num_pins, 10.0), st.Level2 / 10.0)) * 10.0;
		if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_LEVEL_TONE_1, pins, level)))
			return false;
	}

	// validate frequency tone 1
	if (st.Path == UTL_VOID && !(REDDRAGONPM->ValidateProperty(UTL_RF_PR_FREQUENCY_TONE_1, pins, st.Frequency1)))
		return false;

	// validate frequency tone 2
	if (st.Path == UTL_VOID && REDDRAGONSM->IsMultiTone() && !(REDDRAGONPM->ValidateProperty(UTL_RF_PR_FREQUENCY_TONE_2, pins, st.Frequency2)))
		return false;		
   
   //validate Performance
    if (st.Path == UTL_VOID && st.Performance != RF_PERFORMANCE_HIGH_LINEARITY && st.Performance != RF_PERFORMANCE_HIGH_SNR)
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Performance Mode Selected Invalid for Reddragon", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
        return false;
    }

    //validate MaxLevel
    if (st.Path == UTL_VOID && st.MaxLevel != UTL_VOID)
    {
        double maxLevel = (double) st.MaxLevel;
        if (maxLevel < -120 || maxLevel > REDDRAGON_SOURCE_MAX_LEVEL)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "MaxLevel value out of generator range", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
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
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Level used for Tone 1- no level can be greater than MaxLevel", (*i_pin).GetPinName(), (*i_pin).GetSite(), "Property", this->GetName(), __FILE__, __LINE__);
                return false;
            }

            if (REDDRAGONSM->IsMultiTone() && *i_level2 > maxLevel)
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Level used for Tone 2- no level can be greater than MaxLevel", (*i_pin).GetPinName(), (*i_pin).GetSite(), "Property", this->GetName(), __FILE__, __LINE__);
                return false;
            }
        }
    }

    //validate SourceMode
    if (st.Path == UTL_VOID && st.SourceLevelMode != RF_SOURCE_NORMAL && st.SourceLevelMode != RF_SOURCE_UNINTERRUPTED && st.SourceLevelMode != UTL_VOID)
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "SourceLevelMode Selected Invalid for Reddragon", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
        return false; 
    }
    //prevent RF_SOURCE_UNINTERRUPTED if maxLevel isn't used
    if (st.Path == UTL_VOID && st.MaxLevel == UTL_VOID && st.SourceLevelMode == RF_SOURCE_UNINTERRUPTED)
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Reddragon does not allow RF_SOURCE_UNINTERRUPTED mode while maxLevel isn't used", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
        return false;        
    }

    if ((REDDRAGONSM->GetSetupMode(RF_SETUP_SOURCE) & RF_SETUP_GEN) == 0)
    {
        for (utl_IPinMLIter i_pin = pins.Begin(); !i_pin.End(); i_pin++)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "No generators are used as part of current RF setup.", (*i_pin).GetPinName(), (*i_pin).GetSite(), "Property", this->GetName(), __FILE__, __LINE__);
            return false;
        }
    }

    utl_IPinMLIter i_pin;
    utl_IRFloatM1DIter i_freq1(st.Frequency1, i_pin);
    utl_IRFloatM1DIter i_freq2(st.Frequency2, i_pin);
        
    //if modulated, check that source frequency is at least > 300MHz (10-300MHz is CW only)
    for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
    {
        double freqT1 = *i_freq1;
        double freqT2 = REDDRAGONSM->IsMultiTone()? *i_freq2 : 0;
        
        //1 Tone Check
        if (REDDRAGONSM->IsModulated(RF_TONE_1) && (freqT1 > 0.0 && freqT1 < REDDRAGON_MIN_MODULATION_FREQ))
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Modulation is not allowed at requested source frequency.", (*i_pin).GetPinName(), (*i_pin).GetSite(), 
                "Property", this->GetName(), "Source Frequency Requested:", FloatS(freqT1), "Min Modulation Frequency:", FloatS(REDDRAGON_MIN_MODULATION_FREQ), __FILE__, __LINE__);
            return false;
        }
        
        //2 Tone check
        if (REDDRAGONSM->IsMultiTone() && REDDRAGONSM->IsModulated(RF_TONE_2) && freqT2 > 0.0 && freqT2 < REDDRAGON_MIN_MODULATION_FREQ)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Modulation is not allowed at requested source frequency.", (*i_pin).GetPinName(), (*i_pin).GetSite(), 
                "Property", this->GetName(), "Source Frequency Requested (tone2):", FloatS(freqT2), "Min Modulation Frequency:", FloatS(REDDRAGON_MIN_MODULATION_FREQ), __FILE__, __LINE__);
            return false;
        }
    }
    

    // otherwise return valid
    return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_USER_MEASURE_SETUP::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_REDDRAGON_PR_USER_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_USER_MEASURE_STRUCT& st = (const UTL_RF_USER_MEASURE_STRUCT&)value;

	// check if valid stored path when in locked mode
	if (st.Path == RF_RCV_PATH_UNKNOWN)
		for (utl_IPinMLIter i_pin = pins.Begin(); !i_pin.End(); i_pin++)
			if (REDDRAGONPathMode->GetCache((*i_pin).GetInstance()) == RF_PATH_LOCKED && REDDRAGONReceivePath->GetCache((*i_pin).GetInstance()) == RF_RCV_PATH_UNKNOWN)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unlock path before setting the measure", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
				return false;
			}

	// validate mode
	if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_MEASURE_MODE, pins, RFMeasureModeM1D(pins.GetNumPins(), RFMeasureModeM(st.Mode)))))
		return false;

	// validate level
	if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_MEASURE_LEVEL, pins, st.Level)))
		return false;

	// validate frequency
	if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_MEASURE_FREQUENCY, pins, st.Frequency)))
		return false;

	// validate LO offset
	if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_LO_OFFSET, pins, st.LOOffset)))
		return false;
    // invalidate positive LO offset above 8.5GHz for apps use only, skip for DCV
    if (st.LOOffset > 0 && st.Frequency > REDDRAGON_MAX_FREQUENCY_SPEC && !REDDRAGON_DRIVER::GetRDDriver()->IsDiag())        
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "High side LO not allowed for measure freq > 8.5GHz. Use negative LO offset.", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
        return false;    
    }
    
	// validate filter type
	if (!(st.FilterType == UTL_VOID))
		if (!(REDDRAGONFilterType->Validate(pins, RFFilterTypeM1D(pins.GetNumPins(), RFFilterTypeM(st.FilterType)))))
			return false;

	// validate filter frequency
	if (!(st.FilterFrequency == UTL_VOID))
		if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_FILTER_FREQUENCY, pins, st.FilterFrequency)))
			return false;
    
	// validate diplexer frequency
	if (!(st.DiplexerFrequency == UTL_VOID))
		if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_DIPLEXER_FREQUENCY, pins, st.DiplexerFrequency)))
			return false;
    
    //error if a pm_filter_type is specified but not frequency, and vice versa 
    if((st.FilterType == UTL_VOID && st.FilterFrequency != UTL_VOID) || (st.FilterType != UTL_VOID && st.FilterFrequency == UTL_VOID))
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid use of filter options. Both IF_FilterFrequency and FilterType options must either be specified or UTL_VOID",
            UTL_VOID, NO_SITES, "Property", this->GetName(), "FilterType", st.FilterType, "IF_FilterFrequency", st.FilterFrequency,  __FILE__, __LINE__); 
        return false;

    }
    //Don't allow users to specify a diplexer frequency without an IF filter since there is diplexer ambiguity between WDSP filter combo 1 and 17
    if(st.DiplexerFrequency != UTL_VOID && st.FilterType == UTL_VOID && st.FilterFrequency == UTL_VOID)
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid use of filter options. Both IF_FilterFrequency and FilterType options must be specified if DiplexerFrequency is specified",
            UTL_VOID, NO_SITES, "Property", this->GetName(), "FilterType", st.FilterType, "IF_FilterFrequency", st.FilterFrequency, "DiplexerFrequency", st.DiplexerFrequency,  __FILE__, __LINE__);
        return false;
    }
    
	// validate occupied bandwidth
	if (!(st.OccupiedBandwidth == UTL_VOID))
		if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_OCCUPIED_BANDWIDTH, pins, st.OccupiedBandwidth)))
			return false;

	if ((st.Harmonic * st.Frequency) > REDDRAGON::REDDRAGON_FREQUENCY_MAX) // normal RF harmonic measure is limited to 10.6GHz
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RF Harmonic measurements over 10.6GHz are only supported with RF_MEASURE_EXTENDED setup. ", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
		return false;
	}

	// validate IFPath (Valid: RF_IF_PATH_AUTO, RF_IF_PATH_THRU, Not supported: RF_IF_PATH_GAIN and any other)
	if (!(st.IFPath == UTL_VOID)) {
		if ((st.IFPath != RF_IF_PATH_AUTO) && (st.IFPath != RF_IF_PATH_THRU)) {
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Valid IF Path supported by RedDragon are: RF_IF_PATH_AUTO, RF_IF_PATH_THRU. Detected an invalid IF Path.", UTL_VOID, NO_SITES, "Property", this->GetName(), "IF Path", st.IFPath, __FILE__, __LINE__);
			return false;
		}
	}

#if 0   // Commented out, as for the NH version of SetMeasureUser() API call, the Levels(UTL_VOID) error is caught first above and hence these validation are not required
	// validate RXDSA (not supported)
	if (!(st.RXDSA == UTL_VOID)) {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Direct control of RX DSA not supported on RedDragon.", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
		return false;
	}

	// validate IFDSA (not supported)
	if (!(st.IFDSA == UTL_VOID)) {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Direct control of IF DSA not supported on RedDragon.", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
		return false;
	}

	// validate PathRF (not supported)
	if (!(st.PathRF == UTL_VOID)) {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Direct control of RF Path not supported on RedDragon.", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
		return false;
	}
#endif

	// otherwise return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_VECTOR_1PORT_MEASURE_SETUP::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_REDDRAGON_PR_VECTOR_1PORT_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_VECTOR_MEASURE_STRUCT& st = (const UTL_RF_VECTOR_MEASURE_STRUCT&)value;

	// validate path mode unlocked
	for (utl_IPinMLIter i_pin = pins.Begin(); !i_pin.End(); i_pin++)
	{
		if (REDDRAGONPathMode->GetCache((*i_pin).GetInstance()) == RF_PATH_LOCKED && REDDRAGONReceivePath->GetCache((*i_pin).GetInstance()) == RF_RCV_PATH_UNKNOWN)
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unlock path before setting the measure", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
			return false;
		}
    }
	// validate level
	if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_MEASURE_LEVEL, pins, FloatM1D(pins.GetNumPins(), st.Level))))
		return false;
    
    double maxFreq = REDDRAGONHW->GetMaxGenFrequency();
    if(maxFreq <= 6e9) maxFreq = 6e9;
    else  maxFreq = 8.5e9;      
    
	// validate frequency
	for (unsigned short index = 0; index < st.Frequency.GetSize(); index++)
	{
		double frequency = st.Frequency[index];
		  
        if (frequency > maxFreq)
        {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid Vector Frequency", UTL_VOID, NO_SITES, "Property", this->GetName(), 
                "Value", FloatS(frequency), "Min", FloatS(REDDRAGON_MIN_VECTOR_FREQ), "Max", FloatS(maxFreq), __FILE__, __LINE__);
            return false;
        }
			
        //check that freq is higher than minimum allowed frequency for Vector measurements
        if (frequency < REDDRAGON_MIN_VECTOR_FREQ)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Vector Frequency", UTL_VOID, NO_SITES, "Property", GetName(), "Requested Frequency", FloatS(frequency), "Min Vector Frequency", FloatS(REDDRAGON_MIN_VECTOR_FREQ),  __FILE__, __LINE__);
            return false;
        }
        
	}
	
	if(st.Frequency.AnyLess(REDDRAGON_BOUNDARY_VECTOR_FREQ) && st.Frequency.AnyGreaterOrEqual(REDDRAGON_BOUNDARY_VECTOR_FREQ))
    {
        std::stringstream ss;
        ss << "Invalid vector frequency list. All frequencies must lie between strictly one of the following ranges: \n"
            << REDDRAGON_MIN_VECTOR_FREQ/1e6 << "MHz inclusive through " << REDDRAGON_BOUNDARY_VECTOR_FREQ/1e6 << "MHz exclusive \nOr\n" << REDDRAGON_BOUNDARY_VECTOR_FREQ/1e6 
            << "MHz inclusive through " << maxFreq/1e9 << "GHz inclusive\n";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, ss.str().c_str(), UTL_VOID, NO_SITES, "Property", GetName(), "Frequencies", st.Frequency, __FILE__, __LINE__);
        return false;
    }

    //validate resolution bandwidth
    if(!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_RESOLUTION_BANDWIDTH, pins, FloatM1D(pins.GetNumPins(), FloatM(st.ResolutionBandwidth)))))
        return false;

	// validate averages
	if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_AVERAGES, pins, UnsignedM1D(pins.GetNumPins(), UnsignedM(st.Averages)))))
		return false;

	// validate ratio averages
	if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_VECTOR_RATIO_AVERAGES, pins, UnsignedM1D(pins.GetNumPins(), UnsignedM(st.RatioAverages)))))
		return false;

	// otherwise return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_VECTOR_2PORT_MEASURE_SETUP::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_REDDRAGON_PR_VECTOR_2PORT_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_VECTOR_MEASURE_STRUCT& st = (const UTL_RF_VECTOR_MEASURE_STRUCT&)value;

	// validate path mode unlocked
	for (utl_IPinMLIter i_pin = pins.Begin(); !i_pin.End(); i_pin++)
	{
        bool locked = REDDRAGONPathMode->GetCache((*i_pin).GetInstance()) == RF_PATH_LOCKED;
        RF_RCV_PATH path = REDDRAGONReceivePath->GetCache((*i_pin).GetInstance());
        
		if (locked && (path != RF_RCV_PATH_7 || path != RF_RCV_PATH_6))
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid lock path", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
			return false;
		}
    }
    //add comments
    PinML errpins[2];
    errpins[0] = REDDRAGONSM->GetPins(RF_SETUP_MEASURE, 0);
    errpins[1] = REDDRAGONSM->GetPins(RF_SETUP_MEASURE, 1);
    utl_IPinML checkpins[2]; 
	checkpins[0] = UTL_GetInternalPinML(errpins[0]); //pins1;
    checkpins[1] = UTL_GetInternalPinML(errpins[1]); //pins1;
    
    utl_IPinMLIter i_pin;//pins.Begin();
    utl_IPinML i_pins2 = UTL_GetInternalPinML(st.ForwardPins);
    i_pins2.SetFilter(utl_HWAttr(REDDRAGON_DRIVER::GetRDDriver()->HWTypeREDDRAGON));
    
    utl_IPinMLIter i_pin2;
    utl_IPinMLIter checkpin[2];
    
    for (i_pin = pins.Begin(),  i_pin2 = i_pins2.Begin(), checkpin[0] = checkpins[0].Begin(), checkpin[1] = checkpins[1].Begin(); 
        !i_pin.End(); i_pin++, i_pin2++, checkpin[0]++, checkpin[1]++)
    {
        //if (num_pairs == 0)
          //instance = (*i_pin[0]).GetInstance();
        RF_PORT chan1 = (RF_PORT)(*i_pin).GetBoardChannel();
        RF_PORT chan2 = (RF_PORT)(*i_pin2).GetBoardChannel();
        RF_PORT check1 = (RF_PORT)(*checkpin[0]).GetBoardChannel();
        RF_PORT check2 = (RF_PORT)(*checkpin[1]).GetBoardChannel();
        
        if(check1 != chan1 || checkpin[0].GetNumPins() != i_pin.GetNumPins())
        {
            UTL_ReportError(UTL_ERR_INVALID_PIN, "SetMeasure2PortVector pins do not match DefineSetup pins (or pin order)", errpins[0], NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
			return false;
        }
        
        if(check2 != chan2 || checkpin[1].GetNumPins() != i_pin2.GetNumPins())
        {
            UTL_ReportError(UTL_ERR_INVALID_PIN, "SetMeasure2PortVector pins do not match DefineSetup pins (or pin order)", errpins[1], NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
			return false;
        }
        
        if(REDDRAGON_BRICK_PORT(chan1) != REDDRAGON_BRICK_PORT(chan2) || pins.HasIntersection(i_pins2))
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid port pair", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
			return false;
        }
        if(i_pin2.End()) break;      
    }

	// validate level and DUT gain
	if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_MEASURE_LEVEL, pins, FloatM1D(pins.GetNumPins(), st.Level + st.DUTGain))))
		return false;
    
    double maxFreq = REDDRAGONHW->GetMaxGenFrequency();
    if(maxFreq <= 6e9) maxFreq = 6e9;
    else  maxFreq = 8.5e9;
    
	// validate frequency
	for (unsigned short index = 0; index < st.Frequency.GetSize(); index++)
	{
		double frequency = st.Frequency[index];
		      
        if (frequency > maxFreq)
        {
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Invalid Vector Frequency", UTL_VOID, NO_SITES, "Property", this->GetName(), 
                "Value", FloatS(frequency), "Min", FloatS(REDDRAGON_MIN_VECTOR_FREQ), "Max", FloatS(maxFreq), __FILE__, __LINE__);
            return false;
        }
			
        //check that freq is higher than minimum allowed frequency for Vector measurements
        if (frequency < REDDRAGON_MIN_VECTOR_FREQ)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Vector Frequency", UTL_VOID, NO_SITES, "Property", GetName(), "Requested Frequency", FloatS(frequency), "Min Vector Frequency", FloatS(REDDRAGON_MIN_VECTOR_FREQ),  __FILE__, __LINE__);
            return false;
        }
	}
	
	if(st.Frequency.AnyLess(REDDRAGON_BOUNDARY_VECTOR_FREQ) && st.Frequency.AnyGreaterOrEqual(REDDRAGON_BOUNDARY_VECTOR_FREQ))
    {
        std::stringstream ss;
        ss << "Invalid vector frequency list. All frequencies must lie between strictly one of the following ranges: \n"
            << REDDRAGON_MIN_VECTOR_FREQ/1e6 << "MHz inclusive through " << REDDRAGON_BOUNDARY_VECTOR_FREQ/1e6 << "MHz exclusive \nOr\n" << REDDRAGON_BOUNDARY_VECTOR_FREQ/1e6 
            << "MHz inclusive through " << maxFreq/1e9 << "GHz inclusive\n";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, ss.str().c_str(), UTL_VOID, NO_SITES, "Property", GetName(), "Frequencies", st.Frequency, __FILE__, __LINE__);
        return false;
    }
	
    //validate resolution bandwidth
    if(!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_RESOLUTION_BANDWIDTH, pins, FloatM1D(pins.GetNumPins(), FloatM(st.ResolutionBandwidth)))))
        return false;
        
	// validate averages
	if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_AVERAGES, pins, UnsignedM1D(pins.GetNumPins(), UnsignedM(st.Averages)))))
		return false;

	// validate ratio averages
	if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_VECTOR_RATIO_AVERAGES, pins, UnsignedM1D(pins.GetNumPins(), UnsignedM(st.RatioAverages)))))
		return false;
		
	// validate wait time
	if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_VECTOR_WAIT, pins, FloatM1D(pins.GetNumPins(), FloatM(st.Wait)))))
		return false;	

	// otherwise return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_IF_OUTPUT_SETUP::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_REDDRAGON_PR_IF_OUTPUT_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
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
// UTL_REDDRAGON_TO_DSP_PR_GAIN_OFFSET::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_REDDRAGON_PR_TO_DSP_GAIN_OFFSET::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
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
// UTL_REDDRAGON_PR_MEASURE_FREQUENCY::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_REDDRAGON_PR_MEASURE_FREQUENCY::Validate(const utl_IPinML& pins, const FloatM1D& value) const
{

	//perform base class validate to check constraints
	if (!UTL_PROPERTY_FLOAT_PM1D::Validate(pins, value))
		return false;

	if (value.GetDataConfig() == UTL::SV_SCALAR_S)
		return true;
	else
	{
		//since REDDRAGON only supports one measurement frequency, we will check here if all the values in this FloatM1D are the same
		utl_IPinMLIter i_pin = pins.Begin();
		utl_IRFloatM1DIter i_frequency(value, i_pin);

		double freqValue = *i_frequency;
		i_pin++;

		for (; !i_pin.End(); i_pin++)
		{
			if (*i_frequency != freqValue)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Measure Frequency- REDDRAGON only accepts a single value for this property", UTL_VOID, NO_SITES,
												"Property", this->GetName(), "Frequency", value, __FILE__, __LINE__);
				return false;
			}

		}

	}

	return true;

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_MEASURE_FREQUENCY_STEP::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_REDDRAGON_PR_MEASURE_FREQUENCY_STEP::Validate(utl_IPinML const &pins, FloatM1D const &value) const
{
  //perform base class validate to check constraints
  if (!UTL_PROPERTY_FLOAT_PM1D::Validate(pins,value))
    return false;

  utl_IPinMLIter i_pin(pins.Begin());
  utl_IRFloatM1DIter i_frequency(value, i_pin);
  double freqValue = *i_frequency;

  unsigned long fstep(SWEPT_FREQ_STEP_SIZE);

  // For swept measures, if less than the minimum step size, must be one of the fixed values below
  if (freqValue < fstep && freqValue != 10e3 && freqValue != 25e3 && freqValue != 50e3 && freqValue != 125e3)
   {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Measure Frequency Step - The only supported values below 250KHz are 10KHz, 25KHz, 50KHz, and 125KHz", UTL_VOID, NO_SITES,
                    "Property", this->GetName(), "Frequency Step", value, __FILE__, __LINE__);
        return false;  
  }
  else if (freqValue > fstep && fmod(freqValue, fstep) != 0) //the frequency step must be an even multiple of the minimum step size
  {
    char s[1024];
    sprintf(s, "Invalid Measure Frequency Step - Must be an even multiple of %lu kHz", fstep/1000);
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s, UTL_VOID, NO_SITES,
                    "Property", this->GetName(), "Frequency Step", value, __FILE__, __LINE__);
    return false;
  }

  if (value.GetDataConfig() == UTL::SV_SCALAR_S)
		return true;

  ++i_pin;
  // TODO true? since RF32 only supports one measurement frequency, we will check here if all the values in this FloatM1D are the same
  for (; !i_pin.End(); ++i_pin) {
    if (*i_frequency != freqValue) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Measure Frequency Step- RedDragon only accepts a single value for this property", UTL_VOID, NO_SITES,
                      "Property", this->GetName(), "Frequency", value, __FILE__, __LINE__);
      return false;
    }
  }
  return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_SWEPT_1PORT_MEASURE_SETUP::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_REDDRAGON_PR_SWEPT_1PORT_MEASURE_SETUP::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  // get reference to struct
  UTL_RF_SWEPT_MEASURE_STRUCT const &st(static_cast<UTL_RF_SWEPT_MEASURE_STRUCT const &>(value));

  // validate measure level
  if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_MEASURE_LEVEL, pins, FloatM1D(pins.GetNumPins(), st.Level))))
    return false;
  
  //validate source level
  if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_LEVEL_TONE_1, pins, FloatM1D(pins.GetNumPins(), st.Level))))
    return false;  

  // Check start freq > stop freq
  if (st.StartFrequency >= st.StopFrequency)
  {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Start Frequency must be less than the Stop Frequency", UTL_VOID, NO_SITES, "Property", GetName(), "StartFrequency", st.StartFrequency, "StopFrequency", st.StopFrequency,  __FILE__, __LINE__);
    return false;
  } 
  
  // validate start frequency and stop frequency against instrument's measure frequency contraints first
  if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_MEASURE_FREQUENCY, pins, FloatM1D(pins.GetNumPins(), FloatM(st.StartFrequency)))))
    return false;
     
  if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_MEASURE_FREQUENCY, pins, FloatM1D(pins.GetNumPins(), FloatM(st.StopFrequency)))))
    return false;
    
  //then validate that start freq is above minimum allowed freq for SWEPT
  if (st.StartFrequency < REDDRAGON_MIN_SWEPT_FREQ)
  {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Start Frequency", UTL_VOID, NO_SITES, "Property", GetName(), "StartFrequency", st.StartFrequency, "Min Swept Frequency", FloatS(REDDRAGON_MIN_SWEPT_FREQ),  __FILE__, __LINE__);
    return false;
  }
  //no need to validate against Stop Frequency because stopFreq cannot be less than MIN_SWEPT_FREQ if startFreq > MIN_SWEPT_FREQ

  // validate frequency step
  if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_MEASURE_FREQUENCY_STEP, pins, FloatM1D(pins.GetNumPins(), FloatM(st.FrequencyStep)))))
    return false;

  // validate averages
  if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_AVERAGES, pins, UnsignedM1D(pins.GetNumPins(), UnsignedM(st.Averages)))))
    return false;
  double maxFreq = REDDRAGONHW->GetMaxGenFrequency();
  if(maxFreq <= 6e9) maxFreq = 6e9;
  else  maxFreq = 8.5e9;      
  if (st.StopFrequency > maxFreq)
  {
    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range", UTL_VOID, NO_SITES, "Property", this->GetName(), 
        "Value", st.StopFrequency, "Max", FloatS(maxFreq), __FILE__, __LINE__);
    return false;
  }
    
  if (fmod(st.StopFrequency - st.StartFrequency, st.FrequencyStep) != 0)
  {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid SweptS setup- The span (difference between Stop and Start frequencies) must be evenly divisible by the frequency step. Try modifying the StopFrequency to align with StartFrequency + (FreqStep * Any Step Number).", UTL_VOID, NO_SITES,
                      "Property", this->GetName(), "StartFrequency", st.StartFrequency, "StopFrequency", st.StopFrequency, "Frequency Step", st.FrequencyStep, __FILE__, __LINE__);
    return false;
  }

  // otherwise return valid
  return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_SWEPT_2PORT_MEASURE_SETUP::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_REDDRAGON_PR_SWEPT_2PORT_MEASURE_SETUP::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  // get reference to struct
  UTL_RF_SWEPT_MEASURE_STRUCT const &st(static_cast<UTL_RF_SWEPT_MEASURE_STRUCT const &>(value));

  // validate measure level
  if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_MEASURE_LEVEL, pins, FloatM1D(pins.GetNumPins(), st.Level))))
    return false;
    
  // validate source level
  if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_LEVEL_TONE_1, pins, FloatM1D(pins.GetNumPins(), st.Level))))
    return false;

  // Check start freq > stop freq
  if (st.StartFrequency >= st.StopFrequency)
  {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Start Frequency must be less than the Stop Frequency", UTL_VOID, NO_SITES, "Property", GetName(), "StartFrequency", st.StartFrequency, "StopFrequency", st.StopFrequency,  __FILE__, __LINE__);
        return false;
  }

  // validate start frequency and stop frequency against instrument's measure frequency contraints first
  if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_MEASURE_FREQUENCY, pins, FloatM1D(pins.GetNumPins(), FloatM(st.StartFrequency)))))
    return false;

  if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_MEASURE_FREQUENCY, pins, FloatM1D(pins.GetNumPins(), FloatM(st.StopFrequency)))))
    return false;
    
  //then validate that start frequency is above minimum allowed freq for SWEPT
  if (st.StartFrequency > 0.0 && st.StartFrequency < REDDRAGON_MIN_SWEPT_FREQ)
  {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Start Frequency", UTL_VOID, NO_SITES, "Property", GetName(), "StartFrequency", st.StartFrequency, "Min Swept Frequency", FloatS(REDDRAGON_MIN_SWEPT_FREQ),  __FILE__, __LINE__);
    return false;
  }
  //no need to validate against Stop Frequency because stopFreq cannot be less than MIN_SWEPT_FREQ if startFreq > MIN_SWEPT_FREQ

  // validate frequency step
  if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_MEASURE_FREQUENCY_STEP, pins, FloatM1D(pins.GetNumPins(), FloatM(st.FrequencyStep)))))
    return false;

  // validate averages
  if (!(REDDRAGONPM->ValidateProperty(UTL_RF_PR_AVERAGES, pins, UnsignedM1D(pins.GetNumPins(), UnsignedM(st.Averages)))))
    return false;

  if (fmod(st.StopFrequency - st.StartFrequency, st.FrequencyStep) != 0)
  {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid SweptS setup- The span (difference between Stop and Start frequencies) must be evenly divisible by the frequency step. Try modifying the StopFrequency to align with StartFrequency + (FreqStep * Any Step Number).", UTL_VOID, NO_SITES,
                      "Property", this->GetName(), "StartFrequency", st.StartFrequency, "StopFrequency", st.StopFrequency, "Frequency Step", st.FrequencyStep, __FILE__, __LINE__);
    return false;
  }

  double maxFreq = REDDRAGONHW->GetMaxGenFrequency();
  if(maxFreq <= 6e9) maxFreq = 6e9;
  else  maxFreq = 8.5e9;      
  if (st.StopFrequency > maxFreq)
  {
    UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range", UTL_VOID, NO_SITES, "Property", this->GetName(), 
        "Value", st.StopFrequency, "Max", FloatS(maxFreq), __FILE__, __LINE__);
    return false;
  }
  //if sweep is too large for Unison to support, error here, rather than getting obscure internal fatal errors of size too large in Unison (SPR182762)
  int numDoubles_inResult = ((st.StopFrequency - st.StartFrequency) / st.FrequencyStep + 1) /*number of freqs being swept*/ * 8 /*result doubles per frequency in Swept2Port*/;
  
  if (numDoubles_inResult > MAX_DOUBLES_IN_SWEPTS_RESULT)
  {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "SweptS setup is too large - Size of result array exceeds maximum supported Unison FloatM1D size.", UTL_VOID, NO_SITES,
                      "Property", this->GetName(), "Number of Doubles in Result Data", IntS(numDoubles_inResult), "Max Doubles Allowed in Result Data", IntS(MAX_DOUBLES_IN_SWEPTS_RESULT), __FILE__, __LINE__);
    
    return false; 
  }

  // otherwise return valid
  return true;
}


#if 0 // TODO dead code?
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_SWEPT_MEASURE_READ_DATA::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_REDDRAGON_PR_SWEPT_MEASURE_READ_DATA::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  // get reference to struct
  UTL_RF_SWEPT_MEASURE_READ_STRUCT const &st(static_cast<UTL_RF_SWEPT_MEASURE_READ_STRUCT const &>(value));

  // otherwise return valid
  return true;
}
#endif
