//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// dctm_validate.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2012-07-09 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// dctm
#include "dctm_properties.h"


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// driver object
extern DCTM_DRIVER* DCTMDRV;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// VALIDATE METHODS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_ABUS_CONNECT_SETUP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_DCTM_PR_ABUS_CONNECT_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_ABUS_CONNECT_SETUP::Validate()");

	// get reference to struct
	UTL_ABUS_CONNECT_SETUP_STRUCT& st = (UTL_ABUS_CONNECT_SETUP_STRUCT&)value;

	// check path
	if (!(st.Path == SYS_PATH_DUT || st.Path == SYS_PATH_INSTRUMENT))
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Connect Path Specified", UTL_VOID, NO_SITES, "Property", this->GetName(), "Path", st.Path, __FILE__, __LINE__); 
		return false;
	}

	// check mode
	if (!(st.Mode == SYS_DSP_MODE_SE || st.Mode == SYS_DSP_MODE_SE_SHORTED || st.Mode == SYS_DSP_MODE_DIFF || (st.Mode == SYS_DSP_MODE_PSEUDO_DIFF && st.Path == SYS_PATH_INSTRUMENT)))
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Connect Mode Specified", UTL_VOID, NO_SITES, "Property", this->GetName(), "Mode", st.Mode, __FILE__, __LINE__); 
		return false;
	}

	// if we got here we are ok
	return true;
}

bool UTL_DCTM_PR_ABUS_CONNECT_SETUP::Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	UTL_ABUS_CONNECT_SETUP_STRUCT& st = (UTL_ABUS_CONNECT_SETUP_STRUCT&)value;

	// check path
	if (!(st.Path == SYS_PATH_DUT || st.Path == SYS_PATH_INSTRUMENT))
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Connect Path Specified", UTL_VOID, NO_SITES, "Property", this->GetName(), "Path", st.Path, __FILE__, __LINE__); 
		return false;
	}

	// check mode
	if (!(st.Mode == SYS_DSP_MODE_SE || st.Mode == SYS_DSP_MODE_SE_SHORTED || st.Mode == SYS_DSP_MODE_DIFF || (st.Mode == SYS_DSP_MODE_PSEUDO_DIFF && st.Path == SYS_PATH_INSTRUMENT)))
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Connect Mode Specified", UTL_VOID, NO_SITES, "Property", this->GetName(), "Mode", st.Mode, __FILE__, __LINE__); 
		return false;
	}

	// if we got here we are ok
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONFIGURATION
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_DCTM_PR_CONFIGURATION::Validate(const utl_IPinML& pins, const DSPConfigM1D& config) const
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_CONFIGURATION::Validate()");

	// loop pins
	for (utl_IPinMLIter ipin = pins.Begin(); !ipin.End(); ipin++)
		if (!DCTMFunction->IsMsr(CONVERT_INSTANCE(*ipin)))
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid source pin for meaure only API", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
			return false;
		}

	// check constraints using base class Validate
	return DCTMFunction->IsAC(pins) ? DCTMConfigurationAC->Validate(pins, config) : DCTMConfigurationDC->Validate(pins, config);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_CONNECT 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_DCTM_PR_CONNECT::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_CONNECT::Validate()");

	// get reference to struct
	const UTL_DSP_CONNECT_STRUCT& st = (const UTL_DSP_CONNECT_STRUCT&) value;

	// ac or dc
	DCTMFunction->IsAC(pins);

	// connect task
	if (st.Task == UTL_DSP_CONNECT_TASK)
	{
		// convert mode from S to M1D
		DSPConnectModeM1D mode(pins.GetNumPins(), DSPConnectModeM(st.Mode));

		// convert path from M1D to S
		DSPConnectPathS path = st.Path[*(ActiveSites.Begin())][0];

		// DUT path
		if (path == DSP_TO_DUT)
			return DCTMPM->ValidateProperty(DCTMFunction->IsAC() ? UTL_DSP_PR_CONNECT_MODE_DUT_AC : UTL_DSP_PR_CONNECT_MODE_DUT_DC, pins, mode);

		// loopback path
		else if (path == DSP_LOOPBACK)
			return DCTMPM->ValidateProperty(DCTMFunction->IsAC() ? UTL_DSP_PR_CONNECT_MODE_LOOPBACK_AC : UTL_DSP_PR_CONNECT_MODE_LOOPBACK_DC, pins, mode);

		// invalid paths
		else
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid path", UTL_VOID, NO_SITES, "Property", this->GetName(), "Path", path, __FILE__, __LINE__);
			return false;
		}
	}

	// disconnect task
	else if (st.Task == UTL_DSP_DISCONNECT_TASK)
	{
		// convert path from M1D to S
		DSPConnectPathS path = st.Path[*(ActiveSites.Begin())][0];

		// check path
		if (path != DSP_TO_DUT && path != DSP_LOOPBACK)
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid path", UTL_VOID, NO_SITES, "Property", this->GetName(), "Path", path, __FILE__, __LINE__);
			return false;
		}
	}

	// invalid task
	else
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
		return false;
	}


	// if we got here return valid
	return true;
}

bool UTL_DCTM_PR_CONNECT::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_CONNECT::Validate()");

	// no tester type found (when no user_config)
	if (DCTMDRV->NoTester())
		return false;

	// get reference to struct
	const UTL_DSP_CONNECT_STRUCT& st = (const UTL_DSP_CONNECT_STRUCT&) value;

	// check task
	if (st.Task == UTL_DSP_CONNECT_TASK)
	{
		// convert path from M1D to S
		DSPConnectPathS path = st.Path[*(ActiveSites.Begin())][pin_index];

		if (DCTMDRV->IsPHX())
		{
			// DUT path (use DC check)
			if (path == DSP_TO_DUT)
				return DCTMFunction->IsAC() ? DCTMConnectModeDUTAC->Validate(hw_type, st.Mode) : DCTMConnectModeDUTDC->Validate(hw_type, st.Mode);

			// loopback path (use DC check)
			else if (path == DSP_LOOPBACK)
				return DCTMFunction->IsAC() ? DCTMConnectModeLoopbackAC->Validate(hw_type, st.Mode) : DCTMConnectModeLoopbackDC->Validate(hw_type, st.Mode);

			// invalid paths
			else
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid path", UTL_VOID, NO_SITES, "Property", this->GetName(), "Path", path, __FILE__, __LINE__);
				return false;
			}
		}
		else
		{
			// DUT path (use DC check)
			if (path == DSP_TO_DUT)
				return DCTMConnectModeDUTDC->Validate(hw_type, st.Mode);

			// loopback path (use DC check)
			else if (path == DSP_LOOPBACK)
				return DCTMConnectModeLoopbackDC->Validate(hw_type, st.Mode);

			// invalid paths
			else
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid path", UTL_VOID, NO_SITES, "Property", this->GetName(), "Path", path, __FILE__, __LINE__);
				return false;
			}
		}
	}

	// if we got here return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_FUNCTION
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_DCTM_PR_FUNCTION::Validate (const utl_IPinML& pins, const DSPFunctionM1D& value) const
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_FUNCTION::Validate()");

	// ac or dc
	DCTMFunction->IsAC(pins);

	// use base class to validate enum value
	if (UTL_PROPERTY_ENUM_PM1D<DSP_FUNCTION>::Validate(pins, value))
		if (DCTMDRV->IsPHX())
			for (utl_IPinMLIter ipin = pins.Begin(); !ipin.End(); ipin++)
				if ((value == DSP_FUNCTION_AC) != DCTMFunction->IsAC(CONVERT_INSTANCE(*ipin)))
				{
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid function/pin combination", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
					return false;
				}

	// if we got here we are ok
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_GENERATE_TRIGGERS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_DCTM_PR_GENERATE_TRIGGERS::Validate (const utl_IPinML& pins, const int& value) const
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_GENERATE_TRIGGERS::Validate()");

	// check for valid pins
	if (DCTMFunction->IsAC(pins))
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid API for AC function", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
		return false;
	}

	// otherwise return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_OFFSET
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_DCTM_PR_OFFSET::Validate(const utl_IPinML& pins, const FloatM1D& offset) const
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_OFFSET::Validate()");

	// loop pins
	for (utl_IPinMLIter ipin = pins.Begin(); !ipin.End(); ipin++)
		if (DCTMFunction->IsMsr(CONVERT_INSTANCE(*ipin)))
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid measure pin for source only API", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
			return false;
		}

	// call function based version
	return DCTMFunction->IsAC(pins) ? DCTMOffsetAC->Validate(pins, offset) : DCTMOffsetDC->Validate(pins, offset);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_OFFSET_MODE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_DCTM_PR_OFFSET_MODE::Validate(const utl_IPinML& pins, const DSPOffsetModeM1D& mode) const
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_OFFSET_MODE::Validate()");

	// loop pins
	for (utl_IPinMLIter ipin = pins.Begin(); !ipin.End(); ipin++)
		if (DCTMFunction->IsMsr(CONVERT_INSTANCE(*ipin)))
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid measure pin for source only API", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
			return false;
		}

	// call function based version
	return DCTMFunction->IsAC(pins) ? DCTMOffsetModeAC->Validate(pins, mode) : DCTMOffsetModeDC->Validate(pins, mode);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_PREPARE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_DCTM_PR_PREPARE::Validate (const utl_IPinML& pins, const int& value) const
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_PREPARE::Validate()");

	// no tester type found (when no user_config)
	if (DCTMDRV->NoTester())
		return false;

	// get waveform manager instance
	UTL_WAVEFORM_MANAGER* waveform_manager = UTL_WAVEFORM_MANAGER::GetDSPInstance();
	if (!waveform_manager)
		return false;

	// get first selected waveform
	UTL_CONST_WAVEFORM_ITERATOR iwave;
	UTL_DSP_WAVEFORM* waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(waveform_manager->GetFirstSelectedWaveform(iwave));

	// check for selected waveform
	if (!waveform)
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "No Selected Waveform(s)", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
		return false;
	}

	// check for arbitrary waveform
	UTL_DSP_ARBITRARY_WAVEFORM* arbWaveform(dynamic_cast<UTL_DSP_ARBITRARY_WAVEFORM*>(waveform));
	bool isNotArbReal(arbWaveform != NULL && arbWaveform->GetDataType() != UTL_REAL);
	if (isNotArbReal)
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid complex waveform", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
		return false;
	}

	// loop all waveforms
	bool valid = true;
	while(waveform)
	{
		// get pins, convert to internal and filter by hardware type
		utl_IPinML mypins = UTL_GetInternalPinML(waveform->GetSelectedPins());

		// ac or dc
		DCTMFunction->IsAC(mypins);

		// filter by hardware type
		if (DCTMDRV->IsX()) // legacy tester
			mypins.SetFilter(utl_HWAttr(DCTMDRV->HWTypeDCTM));
		else
			mypins.SetFilter(DCTMFunction->IsAC() ? utl_HWAttr(DCTMDRV->HWTypeDCTMACMTX) : utl_HWAttr(DCTMDRV->HWTypeDCTMDCMTX));

		// loop all pins and prepare waveform
		for (utl_IPinMLIter ipin = mypins.Begin(utl_IPinML::Remove) ; !ipin.End() ; ipin++)
		{
			// get pin info
			int instance = CONVERT_INSTANCE(*ipin);

			// check waveform type and function
			if ((DCTMFunction->IsACSrc(instance) || DCTMFunction->IsACMsr(instance)) && waveform->GetType() == UTL_WAVEFORM_TYPE_SINE)
				valid = ValidateACSource(mypins, waveform);
			else if (DCTMFunction->IsACMsr(instance) && waveform->GetType() == UTL_WAVEFORM_TYPE_ARBITRARY)
				valid = ValidateACMeasure(mypins, waveform);
			else if (DCTMFunction->IsDCSrc(instance) && (waveform->GetType() == UTL_WAVEFORM_TYPE_RAMP || waveform->GetType() == UTL_WAVEFORM_TYPE_TRIANGLE))
				valid = ValidateDCSource(mypins, waveform);
			else if (DCTMFunction->IsDCMsr(instance) && waveform->GetType() == UTL_WAVEFORM_TYPE_ARBITRARY)
				valid = ValidateDCMeasure(mypins, waveform);
			else
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid waveform type", waveform->GetSelectedPins(), NO_SITES, "Property", this->GetName(), "Waveform", StringS(waveform->GetName()), 
												"Type", EnumS<UTL_WAVEFORM_TYPE>(waveform->GetType()), __FILE__, __LINE__);
				return false;
			}

			// check for validation results
			if (!valid)
				return false;
		}

		// get next waveform
		waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(waveform_manager->GetNextSelectedWaveform(iwave));
	}

	// if we got here we are ok
	return true;
}

bool UTL_DCTM_PR_PREPARE::Validate (int hw_type, int pin_index, const int& value) const
{
	return true; // FIX:: TO BE IMPLEMENTED
}

bool UTL_DCTM_PR_PREPARE::ValidateACSource (utl_IPinML& pins, UTL_DSP_WAVEFORM* waveform) const
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_PREPARE::ValidateACSource()");

	// check range (check for UTL_VOID first)
	if (waveform->GetRange() != UTL_VOID)
		if (!DCTMRangeAC->Validate(pins, FloatM1D(pins.GetNumPins(), waveform->GetRange())))
			return false;

	UTL_DSP_SINE_WAVEFORM* sineWaveform(dynamic_cast<UTL_DSP_SINE_WAVEFORM*>(waveform));
	if(sineWaveform == NULL)
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Waveform", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
		return false;        
	}

	// check frequency
	if (!DCTMFrequency->Validate(pins, FloatM1D(pins.GetNumPins(), sineWaveform->GetFrequency())))
		return false;

	// check amplitude
	if (!DCTMAmplitude->Validate(pins, FloatM1D(pins.GetNumPins(), sineWaveform->GetAmplitude())))
		return false;

	// check offset
	if (!DCTMDCOffset->Validate(pins, FloatM1D(pins.GetNumPins(), sineWaveform->GetOffset())))
		return false;

	return true;
}

bool UTL_DCTM_PR_PREPARE::ValidateACMeasure (utl_IPinML& pins, UTL_DSP_WAVEFORM* waveform) const
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_PREPARE::ValidateACMeasure()");

  // check range
	if (!DCTMRangeAC->Validate(pins, FloatM1D(pins.GetNumPins(), waveform->GetRange())))
		return false;

  // check sample rate
	utl_IPinMLIter ipin;
	FloatM sample_rate = waveform->GetSampleRate();
	for (ipin = pins.Begin() ; !ipin.End() ; ipin++)
	{
		int instance = dctmIndexer->GetPinInstance( *ipin );
		if (DCTMSampleClockSourceAC->GetCache(instance) != DSP_CLOCK_INTERNAL)
			sample_rate[(*ipin).GetSite()] = 192e3;
	}
  if (!DCTMSampleRate->Validate(pins, UnsignedM1D(pins.GetNumPins(), sample_rate)))
    return false;

  // check points
  if (!DCTMPoints->Validate(pins, UnsignedM1D(pins.GetNumPins(), waveform->GetPoints())))
    return false;

  // check filter
  if (!DCTMFilterAC->Validate(pins, DSPFilterTypeM1D(pins.GetNumPins(), DSPFilterTypeM(waveform->GetFilter()))))
    return false;

	return true;
}

bool UTL_DCTM_PR_PREPARE::ValidateDCSource (utl_IPinML& pins, UTL_DSP_WAVEFORM* waveform) const
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_PREPARE::ValidateDCSource()");

	// check range (if not void)
	if (waveform->GetRange() != UTL_VOID)
		if (!DCTMRangeDC->Validate(pins, FloatM1D(pins.GetNumPins(), waveform->GetRange())))
			return false;

	UTL_DSP_RAMP_WAVEFORM    * rampWaveform(dynamic_cast<UTL_DSP_RAMP_WAVEFORM*>(waveform));
	UTL_DSP_TRIANGLE_WAVEFORM* triWaveform (dynamic_cast<UTL_DSP_TRIANGLE_WAVEFORM*>(waveform));

	if(rampWaveform == NULL && triWaveform == NULL)
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Waveform", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
		return false;        
	}

	// check start
	FloatM start_level = (rampWaveform != NULL ? rampWaveform->GetStartLevel() : triWaveform->GetStartLevel());
	for (SiteIter site = ActiveSites.Begin() ; !site.End() ; ++site)
		if (start_level[*site] < -11.0 || start_level[*site] > 11.0)
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid start level", UTL_VOID, NO_SITES, "Property", this->GetName(), "Start Level", start_level[*site], __FILE__, __LINE__);
			return false;
		}

	// check stop/peak level
	if(rampWaveform != NULL) {
		FloatM stop_level = rampWaveform->GetStopLevel();
		for (SiteIter site = ActiveSites.Begin() ; !site.End() ; ++site)
			if (stop_level[*site] < -11.0 || stop_level[*site] > 11.0)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid stop level", UTL_VOID, NO_SITES, "Property", this->GetName(), "Stop Level", stop_level[*site], __FILE__, __LINE__);
				return false;
			}
	}
	else {
		FloatM peak_level = triWaveform->GetPeakLevel();
		for (SiteIter site = ActiveSites.Begin() ; !site.End() ; ++site)
			if (peak_level[*site] < -11.0 || peak_level[*site] > 11.0)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid peak level", UTL_VOID, NO_SITES, "Property", this->GetName(), "Peak Level", peak_level[*site], __FILE__, __LINE__);
				return false;
			}
	}

	// check steps
	if (!DCTMSteps->Validate(pins, FloatM1D(pins.GetNumPins(), waveform->GetPoints())))
		return false;

	return true;
}

bool UTL_DCTM_PR_PREPARE::ValidateDCMeasure (utl_IPinML& pins, UTL_DSP_WAVEFORM* waveform) const
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_PREPARE::ValidateDCMeasure()");

  // check range - no need validate if UTL_VOID
  if (waveform->GetRange() != UTL_VOID)
    if (!DCTMRangeDC->Validate(pins, FloatM1D(pins.GetNumPins(), waveform->GetRange())))
      return false;

  // check points
  if (!DCTMPoints->Validate(pins, UnsignedM1D(pins.GetNumPins(), waveform->GetPoints())))
    return false;

  // check samples per points
  if (!DCTMSamplesPerPoint->Validate(pins, UnsignedM1D(pins.GetNumPins(), UnsignedM(waveform->GetSamplesPerPoint()))))
    return false;

  // check measure mode
  if (!DCTMMeasureMode->Validate(pins, DSPMeasureModeM1D(pins.GetNumPins(), DSPMeasureModeM(waveform->GetMeasureMode()))))
    return false;

  // check filter
  if (!DCTMFilterDC->Validate(pins, DSPFilterTypeM1D(pins.GetNumPins(), DSPFilterTypeM(waveform->GetFilter()))))
    return false;

  return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_SAMPLE_CLOCK 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_DCTM_PR_SAMPLE_CLOCK::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_SAMPLE_CLOCK::Validate()");

	// get reference to struct
	const UTL_DSP_SAMPLE_CLOCK_STRUCT& st =(const UTL_DSP_SAMPLE_CLOCK_STRUCT&) value;

	// ac or dc
	DCTMFunction->IsAC(pins);

	// validate reference (convert first from S to M1D)
	if (st.Task == UTL_DSP_SAMPLE_CLOCK_REFERENCE_TASK)
		return DCTMPM->ValidateProperty(UTL_DSP_PR_SAMPLE_CLOCK_REFERENCE, pins, DSPClockRefM1D(pins.GetNumPins(), DSPClockRefM(st.Reference)));

	// validate source (convert first from S to M1D)
	else if (st.Task == UTL_DSP_SAMPLE_CLOCK_SOURCE_TASK)
		return DCTMPM->ValidateProperty(DCTMFunction->IsAC() ? UTL_DSP_PR_SAMPLE_CLOCK_SOURCE_AC : UTL_DSP_PR_SAMPLE_CLOCK_SOURCE_DC, pins, DSPClockSourceM1D(pins.GetNumPins(), DSPClockSourceM(st.Source)));

	// report invalid task and return not valid
	UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
	return false;
}

bool UTL_DCTM_PR_SAMPLE_CLOCK::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_SAMPLE_CLOCK::Validate()");

	// no tester type found (when no user_config)
	if (DCTMDRV->NoTester())
		return false;

	// get reference to struct
	const UTL_DSP_SAMPLE_CLOCK_STRUCT& st =(const UTL_DSP_SAMPLE_CLOCK_STRUCT&) value;

	// validate reference
	if (st.Task == UTL_DSP_SAMPLE_CLOCK_REFERENCE_TASK)
		return DCTMSampleClockReference->Validate(hw_type, DSPClockRefM(st.Reference));

	// validate source (use ac validate)
	else if (st.Task == UTL_DSP_SAMPLE_CLOCK_SOURCE_TASK)
	{
		if (DCTMDRV->IsPHX())
			return DCTMFunction->IsAC() ? DCTMSampleClockSourceAC->UTL_PROPERTY_ENUM_PM1D<DSP_CLOCK_SOURCE>::Validate(hw_type, DSPClockSourceM(st.Source)) : DCTMSampleClockSourceDC->UTL_PROPERTY_ENUM_PM1D<DSP_CLOCK_SOURCE>::Validate(hw_type, DSPClockSourceM(st.Source));
		else
			return DCTMSampleClockSourceAC->UTL_PROPERTY_ENUM_PM1D<DSP_CLOCK_SOURCE>::Validate(hw_type, DSPClockSourceM(st.Source));
	}

	// report invalid task and return not valid
	UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
	return false;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_SAMPLE_CLOCK_SOURCE_AC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_DCTM_PR_SAMPLE_CLOCK_SOURCE_AC::Validate(const utl_IPinML& pins, const DSPClockSourceM1D& source) const
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_SAMPLE_CLOCK_SOURCE_AC::Validate()");

	// loop pins
	for (utl_IPinMLIter ipin = pins.Begin() ; !ipin.End() ; ipin++)
		if (!(source == DSP_CLOCK_INTERNAL || ((source == DSP_CLOCK_AWG || source == DSP_CLOCK_AWG_ALIGNED) && DCTMFunction->IsACMsr(CONVERT_INSTANCE(*ipin)))))
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid sample clock source", UTL_VOID, NO_SITES, "Property", this->GetName(), "Source", source, __FILE__, __LINE__);
			return false;
		}

	// return valid if we got here
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_STATIC_DC
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_DCTM_PR_STATIC_DC::Validate(const utl_IPinML& pins, const FloatM1D& static_dc) const
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_STATIC_DC::Validate()");

	// check for DC function
	if (DCTMFunction->IsAC(pins))
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid API for function", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
		return false;
	}

	// check for DC source pins
	for (utl_IPinMLIter ipin = pins.Begin(utl_IPinML::Remove); !ipin.End(); ipin++)
		if (!DCTMFunction->IsDCSrc(CONVERT_INSTANCE(*ipin)))
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid pin for API/function", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
			return false;
		}

	// check constraints using base property Validate
	return UTL_PROPERTY_FLOAT_PM1D::Validate(pins, static_dc);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_TRIGGER_CONNECT 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_DCTM_PR_TRIGGER_CONNECT::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_TRIGGER_CONNECT::Validate()");

	// get reference to struct
	const UTL_DSP_TRIGGER_CONNECT_STRUCT& st =(const UTL_DSP_TRIGGER_CONNECT_STRUCT&) value;

	// ac or dc
	DCTMFunction->IsAC(pins);

	// task UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK
	if (st.Task == UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK)
	{
		// check for DC pins
		if (DCTMFunction->IsAC())
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid AC pins while in DC function", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
			return false;
		}

		// check trigger type
		if (st.Type != DSP_TRIGGER_STEP)
		{
			// report
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid internal trigger type", UTL_VOID, NO_SITES, "Property", this->GetName(), "Type", st.Type, __FILE__, __LINE__);
			return false;
		}

		// check trigger count
		if (!DCTMPM->ValidateProperty(UTL_DSP_PR_TRIGGER_COUNT_STEP, pins, UnsignedM1D(pins.GetNumPins(), UnsignedM(st.Count))))
			return false;

		// check trigger period
		if (!DCTMPM->ValidateProperty(UTL_DSP_PR_TRIGGER_PERIOD_STEP, pins, FloatM1D(pins.GetNumPins(), FloatM(st.Period))))
			return false;

		// otherwise is valid
		return true;
	}

	// task UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK and UTL_DSP_TRIGGER_DISCONNECT_TASK
	else if (st.Task == UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK || st.Task == UTL_DSP_TRIGGER_DISCONNECT_TASK)
	{
		// check trigger type
		if (!((DCTMFunction->IsAC() && st.Type == DSP_TRIGGER_START) || (!DCTMFunction->IsAC() && st.Type == DSP_TRIGGER_STEP)))
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid trigger type", UTL_VOID, NO_SITES, "Property", this->GetName(), "Type", st.Type, __FILE__, __LINE__);
			return false;
		}

		// otherwise is valid
		return true;
	}

	// invalid task
	UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
	return false;
}

bool UTL_DCTM_PR_TRIGGER_CONNECT::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	// debug
	if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_TRIGGER_CONNECT::Validate()");

	// get reference to struct
	const UTL_DSP_TRIGGER_CONNECT_STRUCT& st =(const UTL_DSP_TRIGGER_CONNECT_STRUCT&) value;

	// task UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK
	if (st.Task == UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK)
	{
		// check trigger type
		if (st.Type != DSP_TRIGGER_STEP)
		{
			// report
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid internal trigger type", UTL_VOID, NO_SITES, "Property", this->GetName(), "Type", st.Type, __FILE__, __LINE__);
			return false;
		}

		// check trigger count
		if (!DCTMTriggerCountStep->Validate(hw_type, UnsignedM(st.Count)))
			return false;

		// check trigger period
		if (!DCTMTriggerPeriodStep->Validate(hw_type, FloatM(st.Period)))
			return false;

		// otherwise is valid
		return true;
	}

	// task UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK and UTL_DSP_TRIGGER_DISCONNECT_TASK
	else if (st.Task == UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK || st.Task == UTL_DSP_TRIGGER_DISCONNECT_TASK)
	{
		// check trigger type
		if (st.Type != DSP_TRIGGER_START && st.Type != DSP_TRIGGER_STEP)
	  {
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid trigger type", UTL_VOID, NO_SITES, "Property", this->GetName(), "Type", st.Type, __FILE__, __LINE__);
			return false;
		}

		// otherwise is valid
		return true;
	}

	// invalid task
	UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
	return false;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_DCTM_PR_WAVEFORM_READ
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_DCTM_PR_WAVEFORM_READ::Validate (const utl_IPinML& /* pins */, const UTL_GENERIC_STRUCT& value) const
{
    // debug
    if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_WAVEFORM_READ::Validate()");

    // get reference to struct
    const UTL_DSP_WAVEFORM_READ_STRUCT& st =(const UTL_DSP_WAVEFORM_READ_STRUCT&) value;

    // task UTL_DSP_WAVEFORM_READ_TASK_ENUM
    if (st.Task == UTL_DSP_WAVEFORM_READ_SEQUENCE_TASK)
    {
	// invalid task
	UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
	return false;
    }

    return true;
}

bool UTL_DCTM_PR_WAVEFORM_READ::Validate (int /* hw_type */, int /* pin_index */, const UTL_GENERIC_STRUCT& value) const
{
    // debug
    if (DCTMDBG) DCTM_DBG("UTL_DCTM_PR_WAVEFORM_READ::Validate()");

    // get reference to struct
    const UTL_DSP_WAVEFORM_READ_STRUCT& st =(const UTL_DSP_WAVEFORM_READ_STRUCT&) value;

    // task UTL_DSP_WAVEFORM_READ_TASK_ENUM
    if (st.Task == UTL_DSP_WAVEFORM_READ_SEQUENCE_TASK)
    {
	// invalid task
	UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
	return false;
    }

    return true;
}
