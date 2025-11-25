//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// dighb_validate.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2013-03-04 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// dighb
#include "dighb_properties.h"
#include "dighb_driver.h"


#include <cmath>

using namespace LTXC;
using namespace LTXC::DIGHB;
using namespace LTXC::HBDIG::SEG1::HBDIG;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VALIDATE METHODS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_CONNECT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_DIGHB_PR_CONNECT::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// trace
	if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_CONNECT::Validate()");

	// get reference to structure
	const UTL_DSP_CONNECT_STRUCT& st = (const UTL_DSP_CONNECT_STRUCT&)value;

	// check path
	DSPConnectPathS path = st.Path[*(ActiveSites.Begin())][0];
	if (path != DSP_TO_COAX1 && path != DSP_TO_COAX2 && path != DSP_TO_COAX3 && path != DSP_TO_COAX4)
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid connection path", DIGHBDRV->GetHardwareType(), "Property", GetName(), "Path", path, __FILE__, __LINE__);
		return false;
	}

	// connect task
	if (st.Task == UTL_DSP_CONNECT_TASK)
	{
		// check mode
		if (st.Mode != DSP_MODE_SE)
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid connection mode (only DSP_MODE_SE allowed)", DIGHBDRV->GetHardwareType(), "Property", GetName(), "Mode", st.Mode, __FILE__, __LINE__);
			return false;
		}

		// check if coax3 is for 1st channel only
		if (path == DSP_TO_COAX3 || path == DSP_TO_COAX4)
			for (utl_IPinMLIter i_pins = pins.Begin(); !i_pins.End(); i_pins++)
				if ((*i_pins).GetBoardChannel() != 1)
				{
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid channel for COAX3/4 path (only channel 1 allowed)", DIGHBDRV->GetHardwareType(), "Property", GetName(),
													"Channel", IntS((*i_pins).GetBoardChannel()), __FILE__, __LINE__);
					return false;
				}

		// check method
		if (st.Method != CONNECT_REPLACE)
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid connection method (only CONNECT_REPLACE allowed)", DIGHBDRV->GetHardwareType(), "Property", GetName(), "Method", st.Method, __FILE__,
											__LINE__);
			return false;
		}
	}

	// if we got here return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_PREPARE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_DIGHB_PR_PREPARE::Validate(const utl_IPinML& pins, const int& value) const
{
	// trace
	if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_PREPARE::Validate()");

	// for each waveform
	UTL_CONST_WAVEFORM_ITERATOR i_waveform;
	UTL_DSP_ARBITRARY_WAVEFORM *waveform = dynamic_cast<UTL_DSP_ARBITRARY_WAVEFORM*>(UTLWM->GetFirstSelectedWaveform(i_waveform));
	while (waveform)
	{
		// get pin info
		utl_IPinML wave_pins = UTL_GetInternalPinML(waveform->GetSelectedPins());
		unsigned short num_pins = wave_pins.GetNumPins();

		// check for DIGHB waveforms
		utl_HWAttr attr = wave_pins.GetHWTypes();
		if (attr.Contains(DIGHBDRV->GetHardwareType()))
		{
			// for each pin in the waveform
			for (utl_IPinMLIter i_pins = wave_pins.Begin(); !i_pins.End(); i_pins++)
			{
				// get pin info
				int instance = (*i_pins).GetInstance();
				SITE site = (*i_pins).GetSite();

				// get ddc status and calculate factor
				bool ddc = DIGHBDownconversionStatus->GetCache(instance);
				unsigned short ddc_factor = (ddc ? 2 : 1);

				// check samples
				unsigned samples = waveform->GetPoints()[site];
				if (samples < 1 || samples > (DIGHB::MAX_SAMPLES / ddc_factor))
				{
					UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range.", *i_pins, "Property", StringS("Points" ), "Value", IntS(samples), "Min", IntS(1),
													"Max", IntS(DIGHB::MAX_SAMPLES / ddc_factor), __FILE__, __LINE__);
					return false;
				}
			
				// check sample rate
				double sample_rate = waveform->GetSampleRate()[site];
				if (ddc && sample_rate > DIGHB::MAX_SAMPLE_RATE_DDC)
				{
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Value out of range", *i_pins, "Property", StringS("Sample Rate"), "Value", FloatS(sample_rate), "Min", FloatS(DIGHB::MIN_SAMPLE_RATE),
													"Max", FloatS(DIGHB::MAX_SAMPLE_RATE_DDC), __FILE__, __LINE__);
					return false;
				}
				if (sample_rate < DIGHB::MIN_SAMPLE_RATE || sample_rate > DIGHB::MAX_SAMPLE_RATE)
				{
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Value out of range", *i_pins, "Property", StringS("Sample Rate"), "Value", FloatS(sample_rate), "Min", FloatS(DIGHB::MIN_SAMPLE_RATE),
													"Max", FloatS(DIGHB::MAX_SAMPLE_RATE), __FILE__, __LINE__);
					return false;
				}
			
				// check utp averages
				int averages = waveform->GetUTPAverages()[site];
				if (averages < 1  || averages > (DIGHB::MAX_UTP_AVERAGES * ddc_factor))
				{
					UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range.", *i_pins, "Property", StringS("UTP Averages"), "Value", IntS(averages), "Min", IntS(1),
													"Max", IntS(DIGHB::MAX_UTP_AVERAGES * ddc_factor), __FILE__, __LINE__);
					return false;
				}
			
				// check loops
				unsigned loops = waveform->GetLoopCount()[site];
				loops = (loops == 0 ? 1 : loops);
				unsigned int max_loops = DIGHB::MAX_SAMPLES / (samples * ddc_factor);
				max_loops = (max_loops > DIGHB::MAX_LOOP_COUNTS ? DIGHB::MAX_LOOP_COUNTS : max_loops);
				if (loops < 0 || loops > max_loops)
				{
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Value out of range", *i_pins, "Property", StringS("Loop Count"), "Value", IntS(loops), "Min", IntS(0), "Max", IntS(max_loops), __FILE__, __LINE__);
					return false;
				}
			
				// check waveform type
				if (ddc && waveform->IsReal())
				{
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "DDC requires a complex waveform", *i_pins, "Property", GetName(), __FILE__, __LINE__);
					return false;
				}

				// check filter type
				if (waveform->GetFilter() != DSP_FILTER_BYPASS && waveform->GetFilter() != DSP_FILTER_BANDPASS && waveform->GetFilter() != DSP_FILTER_LOW_PASS)
				{
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Value out of range", *i_pins, "Property", StringS("Filter"), "Value", DSPFilterTypeS(waveform->GetFilter()), __FILE__, __LINE__);
					return false;
				}

				// check filter frequency
				if (waveform->GetFilter() == DSP_FILTER_BANDPASS && waveform->GetFilterFrequency()[site] != FILTER_1_FREQUENCY && waveform->GetFilterFrequency()[site] != FILTER_2_FREQUENCY)
				{
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Value out of range (150MHz/300MHz)", *i_pins, "Property", StringS("Filter Frequency"), "Value", FloatS(waveform->GetFilterFrequency()[site]),
													__FILE__, __LINE__);
					return false;
				}

				// check envelope power parameters
				if (DIGHBEnvelopePowerSet->GetCache(instance))
				{
					unsigned int envelope_power_window = DIGHBEnvelopePowerWindow->GetCache(instance);
					if (envelope_power_window > samples)
					{
						DIGHBEnvelopePowerWindow->SetCache(instance, samples);
						UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Value out of range", *i_pins, "Property", StringS("Envelope Power Window"), "Value", IntS(envelope_power_window), "Min", IntS(1),
														"Max", IntS(samples), __FILE__, __LINE__);
						return false;
					}
					unsigned int envelope_power_hold = DIGHBEnvelopePowerHold->GetCache(instance);
					if (envelope_power_hold > (samples-1))
					{
						DIGHBEnvelopePowerHold->SetCache(instance, 0);
						UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Value out of range", *i_pins, "Property", StringS("Envelope Power Hold"), "Value", IntS(envelope_power_hold), "Min", IntS(0),
														"Max", IntS(samples-1), __FILE__, __LINE__);
						return false;
					}
					if ((envelope_power_hold + envelope_power_window) > samples)
					{
						DIGHBEnvelopePowerWindow->SetCache(instance, samples);
						DIGHBEnvelopePowerHold->SetCache(instance, 0);
						UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Envelope power offset and window size has to be less or equal to the total number of samples captured", *i_pins, "Offset",
														IntS(envelope_power_hold), "Window", IntS(envelope_power_window), __FILE__, __LINE__);
						return false;
					}
					unsigned short envelope_power_ratio = DIGHBEnvelopePowerRatio->GetCache(instance);
					if (envelope_power_ratio != 1 && envelope_power_ratio != 2 && envelope_power_ratio != 4)
					{
						DIGHBEnvelopePowerRatio->SetCache(instance, 1);
						UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid envelope power ratio (only 1, 2 or 4 allowed). Resetting envelope power ratio to 1.", *i_pins, "Value", IntS(envelope_power_ratio), __FILE__, __LINE__);
						return false;
					}
					unsigned short decimation_ratio = 1;
					if (waveform->GetDecimationRatio() != UTL_VOID)
						decimation_ratio = waveform->GetDecimationRatio()[site];
					else if (sample_rate <= MIN_CONVERTER_RATE)
						decimation_ratio = pow(2, floor(log10(MIN_CONVERTER_RATE * 2.0 / sample_rate) / log10(2.0)));
					if ((envelope_power_ratio*decimation_ratio) > 256)
					{
						DIGHBEnvelopePowerRatio->SetCache(instance, 1);
						UTL_ErrorValueList errorValueList;
						errorValueList.push_back(UTL_ErrorValueInfo("Property", StringS("Envelope Power Ratio")));
						errorValueList.push_back(UTL_ErrorValueInfo("Decimation ratio", IntS(decimation_ratio)));
						errorValueList.push_back(UTL_ErrorValueInfo("Envelope power ratio", IntS(envelope_power_ratio)));
						errorValueList.push_back(UTL_ErrorValueInfo("Min", FloatS(1)));
						errorValueList.push_back(UTL_ErrorValueInfo("Max", FloatS(256 / decimation_ratio)));
						UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "For the given decimation ratio the envelope power ratio is out of range. Resetting envelope power ratio to 1.", *i_pins, errorValueList, __FILE__, __LINE__);
						return false;
					}
				}

				// check envelope trigger parameters
				if (DIGHBTriggerStatusEnvelope->GetCache(instance) == CONNECT_ON)			
				{
					unsigned short envelope_power_ratio = DIGHBEnvelopePowerRatio->GetCache(instance);
					double envelope_trigger_window = DIGHBEnvelopeTriggerFilter->GetCache(instance);
					double min_window = 1.0 / (sample_rate / envelope_power_ratio);
					double max_window = 1024.0 / (sample_rate / envelope_power_ratio);
					if (envelope_trigger_window < min_window || envelope_trigger_window > max_window)
					{
						UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Value out of range", *i_pins, "Property", StringS("Envelope Trigger Window"), "Value", FloatS(envelope_trigger_window),
														"Min", FloatS(min_window), "Max", FloatS(max_window), __FILE__, __LINE__);
						return false;
					}
				}
			}
		}

		// next waveform
		waveform = dynamic_cast<UTL_DSP_ARBITRARY_WAVEFORM*>(UTLWM->GetNextSelectedWaveform(i_waveform));
	}

	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_TRIGGER_CONNECT
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_DIGHB_PR_TRIGGER_CONNECT::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// trace
	if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_TRIGGER_CONNECT::Validate()");

	// get reference to structure
	const UTL_DSP_TRIGGER_CONNECT_STRUCT& st = (const UTL_DSP_TRIGGER_CONNECT_STRUCT&)value;

	// syncbus and internal tasks
	if (st.Task == UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK)
	{
		// check type
		if (st.Type != DSP_TRIGGER_START)
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid syncbus trigger type", DIGHBDRV->GetHardwareType(), "Property", GetName(), "Type", st.Type, __FILE__, __LINE__);
			return false;
		}
	}

	// syncbus and internal tasks
	else if (st.Task == UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK)
	{
		// check type
		if (st.Type != DSP_TRIGGER_START && st.Type != DSP_TRIGGER_ENVELOPE_DETECTOR)
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid internal trigger type", DIGHBDRV->GetHardwareType(), "Property", GetName(), "Type", st.Type, __FILE__, __LINE__);
			return false;
		}
	}

	// disconnect
	else if (st.Task == UTL_DSP_TRIGGER_DISCONNECT_TASK)
	{
		// check type
		if (st.Type != DSP_TRIGGER_START && st.Type != DSP_TRIGGER_ENVELOPE_DETECTOR)
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid disconnect trigger type", DIGHBDRV->GetHardwareType(), "Property", GetName(), "Type", st.Type, __FILE__, __LINE__);
			return false;
		}
	}

	// envelope
	else if (st.Task == UTL_DSP_TRIGGER_ENVELOPE_THRESHOLD_TASK)
	{
	}

	else
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Task", DIGHBDRV->GetHardwareType(), "Property", GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
		return false;
	}

	// if we got here return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_WAVEFORM_READ
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_DIGHB_PR_WAVEFORM_READ::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// trace
	if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_WAVEFORM_READ::Validate()");

	// get reference to structure
	const UTL_DSP_WAVEFORM_READ_STRUCT& st = (const UTL_DSP_WAVEFORM_READ_STRUCT&)value;

	// task UTL_DSP_WAVEFORM_READ_TASK_ENUM
	if (st.Task == UTL_DSP_WAVEFORM_READ_SEQUENCE_TASK)
	{
		// invalid task
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", DIGHBDRV->GetHardwareType(), "Property", GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
		return false;
	}

	// waveform
	if (!UTLWM->Contains(st.Waveform))
	{
		UTL_ReportError(UTL_ERR_INTERNAL, "Undefined waveform", st.Waveform->GetPins(), NO_SITES, "Property", GetName(), "Waveform", StringS(st.Waveform->GetName()), __FILE__, __LINE__);
		return false;
	}

	// for each pin/site
	utl_IPinMLIter i_pins;
	utl_IRUnsignedM1DIter i_offset(st.OffsetM1D, i_pins);
	utl_IRUnsignedM1DIter i_count(st.CountM1D, i_pins);
	for (i_pins = pins.Begin(); !i_pins.End(); i_pins++)
	{
		// get pin info
		int instance = (*i_pins).GetInstance();

		// get total # of points
		unsigned int points = DIGHBPoints->GetCache(instance) * (DIGHBDownconversionStatus->GetCache(instance) ? 2 : 1) * DIGHBLoopCount->GetCache(instance);

		// check offset
		if (*i_offset > points)
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid offset",  DIGHBDRV->GetHardwareType(), "Property", GetName(), "Offset", IntS(*i_offset), "Max", IntS(points), __FILE__, __LINE__);
			return false;
		}

		// check count
		if (*i_count > points)
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid count",  DIGHBDRV->GetHardwareType(), "Property", GetName(), "Count", IntS(*i_count), "Max", IntS(points), __FILE__, __LINE__);
			return false;
		}

		// check offset + count
		if ((*i_offset + *i_count) > points)
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid slice",  DIGHBDRV->GetHardwareType(), "Property", GetName(), "Offset", IntS(*i_offset), "Count", IntS(*i_count), "Max", IntS(points),
											__FILE__, __LINE__);
			return false;
		}
	}

	// if we got here return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_WAVEFORM_SETUP_READ
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_DIGHB_PR_WAVEFORM_SETUP_READ::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// trace
	if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_WAVEFORM_SETUP_READ::Validate()");

	// get reference to structure
	const UTL_DSP_WAVEFORM_SETUP_READ_STRUCT& st = (const UTL_DSP_WAVEFORM_SETUP_READ_STRUCT&)value;

	// check waveform
	if (!UTLWM->Contains(st.Waveform))
	{
		UTL_ReportError(UTL_ERR_INTERNAL, "Undefined waveform", st.Waveform->GetPins(), NO_SITES, "Property", GetName(), "Waveform", StringS(st.Waveform->GetName()), __FILE__, __LINE__);
		return false;
	}

	// if we got here return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_TUNING_WORD
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_DIGHB_PR_TUNING_WORD::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  // trace
  if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_TUNING_WORD::Validate()");

  // get reference to structure
  const UTL_DSP_TUNING_WORD_STRUCT& st = (const UTL_DSP_TUNING_WORD_STRUCT&)value;

  switch(st.Task)
  {
    case UTL_DSP_TUNING_WORD_ENABLE_SWEPTS_TASK:
    {
      // Validate that points, utp's, loops, are within their individual constraints.
      // Enabling Swepts means using the ddc in the fpga so ddc is true (complex capture is used).
      bool const ddc(true);
      unsigned short const ddc_factor(ddc ? 2 : 1);

      // check samples
      unsigned samples(st.Points);
      if ( (samples < 1) || (samples > (DIGHB::MAX_SAMPLES / ddc_factor)) )
      {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range.", DIGHBDRV->GetHardwareType(), "Property", StringS("Points"), "Value", IntS(samples), "Min", IntS(1),
                        "Max", IntS(DIGHB::MAX_SAMPLES / ddc_factor), __FILE__, __LINE__);
        return false;
      }

      // check utp averages
      int averages(st.UtpAvgs);
      if ( (averages < 1) || (averages > (DIGHB::MAX_UTP_AVERAGES * ddc_factor)) )
      {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range.", DIGHBDRV->GetHardwareType(), "Property", StringS("UTP Averages"), "Value", IntS(averages), "Min", IntS(1),
                        "Max", IntS(DIGHB::MAX_UTP_AVERAGES * ddc_factor), __FILE__, __LINE__);
        return false;
      }
        
      // check loops
      unsigned loops(st.Loops);
      if ( loops > DIGHB::MAX_LOOP_COUNTS )
      {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Value out of range", DIGHBDRV->GetHardwareType(), "Property", StringS("Loop Count"), "Value", IntS(loops), "Min", IntS(0), "Max", IntS(DIGHB::MAX_LOOP_COUNTS), __FILE__, __LINE__);
        return false;
      }
    }
      // nothing to validate for these tasks
    case UTL_DSP_TUNING_WORD_WRITE_TASK:
    case UTL_DSP_TUNING_WORD_READ_TASK:
    case UTL_DSP_TUNING_WORD_DUMP_TASK:
    case UTL_DSP_TUNING_WORD_CACHE_TASK:
    case UTL_DSP_TUNING_WORD_DISABLE_SWEPTS_TASK:
    case UTL_DSP_TUNING_WORD_GET_FTW_TASK:
      break;

    default:
    {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Task", DIGHBDRV->GetHardwareType(), "Property", GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
      return false;
    }
    break;
  }
  return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DIGHB_PR_CLOCK_PARAMS::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_DIGHB_PR_CLOCK_PARAMS::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  // trace
  if (DIGHBDBG) DIGHBDRV->Debug(DEBUG_TRACE, "UTL_DIGHB_PR_CLOCK_PARAMS::Validate()");

  // get reference to struct
  const UTL_DSP_CLOCK_PARAMS_STRUCT& st = (const UTL_DSP_CLOCK_PARAMS_STRUCT&)value;
  int num_pins = pins.GetNumPins();

  // validate unsupported SampleRate
  if (st.SampleRate == UTL_VOID) {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid SampleRate", DIGHBDRV->GetHardwareType(), "Property", GetName(), "SampleRate", st.SampleRate, __FILE__, __LINE__);
    return false;
  }

  // validate unsupported Samples
  if (st.Samples == UTL_VOID) {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Samples", DIGHBDRV->GetHardwareType(), "Property", GetName(), "Samples", st.Samples, __FILE__, __LINE__);
    return false;
  }

  // validate sample rate or converter rate and decimation ratio
  if (st.DecimationRatio == UTL_VOID)
  {
    // validate sample rate
    if (!(DSPPM->ValidateProperty(UTL_DSP_PR_SAMPLE_RATE, pins, FloatM1D(num_pins, FloatM(st.SampleRate)))))
      return false;
  }
  else
  {
    // validate converter rate
    if (!(DSPPM->ValidateProperty(UTL_DSP_PR_CONVERTER_RATE, pins, FloatM1D(num_pins, FloatM(st.SampleRate)))))
      return false;

    // validate decimation ratio
    if (!(DSPPM->ValidateProperty(UTL_DSP_PR_DECIMATION_RATIO, pins, UnsignedM1D(num_pins, UnsignedM(st.DecimationRatio)))))
      return false;
  }

  return true;
}
