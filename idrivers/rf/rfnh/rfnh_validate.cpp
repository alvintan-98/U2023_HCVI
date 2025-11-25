/********************************************
 *  Copyright (C) LTX Corporation 2007
 *               ALL RIGHTS RESERVED
 *
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/

#include "rfnh.h"
#include "rfnh_driver.h"
#include "rfnh_properties.h"


extern RFNH_HARDWARE *         RFNHHW;
extern UTL_RF_SETUP_MANAGER*   RFNHSM;
extern RFNH_DRIVER*            RFNHDRV;
extern UTL_RESOURCE_MANAGER*   RFNHRM;
extern UTL_PROPERTY_MANAGER*   RFNHPM;

/***********************************************************
 * UTL_RFNH_PR_MEASURE_SETUP::Validate
 ***********************************************************/
bool UTL_RFNH_PR_MEASURE_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  // get reference to struct
  const UTL_RF_MEASURE_STRUCT& st = (const UTL_RF_MEASURE_STRUCT&) value;

  // get # of pins
  int num_pins = pins.GetNumPins();
  switch(st.Task)
  {
  case UTL_RF_MEASURE_SETUP_TASK:
  case UTL_RF_HARMONICS_MEASURE_SETUP_TASK:
    {
      // validate mode
      if (!(RFNHPM->ValidateProperty(UTL_RF_PR_MEASURE_MODE, pins, RFMeasureModeM1D(num_pins, RFMeasureModeM(st.Mode)))))
        return false;

      // validate level
      if (!(RFNHPM->ValidateProperty(UTL_RF_PR_MEASURE_LEVEL, pins, st.Level)))
        return false;

      // validate frequency
      if (!(RFNHPM->ValidateProperty(UTL_RF_PR_MEASURE_FREQUENCY, pins, st.Frequency)))
        return false;

      // validate resolution bandwidth
      if (!(RFNHPM->ValidateProperty(UTL_RF_PR_RESOLUTION_BANDWIDTH, pins, st.ResolutionBandwidth)))
        return false;

      // validate averages
      if (!(RFNHPM->ValidateProperty(UTL_RF_PR_AVERAGES, pins, UnsignedM1D(num_pins, UnsignedM(st.Averages)))))
        return false;

      // validate average mode
      if (!(RFNHPM->ValidateProperty(UTL_RF_PR_AVERAGE_MODE, pins, RFAverageModeM1D(num_pins, RFAverageModeM(st.AverageMode)))))
        return false;

      break;
    }

  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
    return false;
  }

  // otherwise return valid
  return true;
}

/********************************************************
 * UTL_RFNH_PR_MEASURE_SETUP::Validate
 *******************************************************/

bool UTL_RFNH_PR_MEASURE_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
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
  if (!(RFNHMeasureMode->Validate(hw_type, RFMeasureModeM(st.Mode))))
		return false;

  // validate level
  if (!(RFNHMeasureLevel->Validate(hw_type, st.Level[pin_index])))
    return false;

  // validate frequency
  if (!(RFNHMeasureFrequency->Validate(hw_type, st.Frequency[pin_index])))
    return false;

  // validate resolution bandwidth
  if (!(RFNHResolutionBandwidth->Validate(hw_type, st.ResolutionBandwidth[pin_index])))
    return false;

  // validate averages
  if (!(RFNHAverages->Validate(hw_type, UnsignedM(st.Averages))))
    return false;
  
  // validate average mode
  if (!(RFNHAverageMode->Validate(hw_type, RFAverageModeM(st.AverageMode))))
    return false;
  
  // otherwise return valid
  return true;
}

/****************************************************************
 * UTL_RFNH_PR_DIG_MEASURE_SETUP::Validate
 **************************************************************/
bool UTL_RFNH_PR_DIG_MEASURE_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_DIG_MEASURE_STRUCT& st = (const UTL_RF_DIG_MEASURE_STRUCT&) value;

	// get # of pins
	int num_pins = pins.GetNumPins();

	// validate sample rate
	if (!(st.SampleRate == UTL_VOID))
		if (!(RFNHPM->ValidateProperty(UTL_RF_PR_SAMPLE_RATE, pins, FloatM1D(num_pins, FloatM(st.SampleRate)))))
			return false;

		// validate samples
	if (!(RFNHPM->ValidateProperty(UTL_RF_PR_SAMPLES, pins, UnsignedM1D(num_pins, UnsignedM(st.Samples)))))
		return false;

	// validate filter frequency
	if (!(RFNHPM->ValidateProperty(UTL_RF_PR_DIG_FILTER_FREQUENCY, pins, FloatM1D(num_pins, FloatM(st.FilterFrequency)))))
		return false;

	// validate averages
	if (!(RFNHPM->ValidateProperty(UTL_RF_PR_AVERAGES, pins, UnsignedM1D(num_pins, UnsignedM(st.Averages)))))
		return false;

	// validate precision
	if (!(RFNHPM->ValidateProperty(UTL_RF_PR_PRECISION, pins, RFPrecisionM1D(pins.GetNumPins(), RFPrecisionM(st.Precision)))))
		return false;

	// validate loops
	if (!(RFNHPM->ValidateProperty(UTL_RF_PR_LOOPS, pins, UnsignedM1D(num_pins, UnsignedM(st.Loops)))))
		return false;

	// down conversion
	if (st.Task == UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK)
	{
		// validate carrier
		if (!(RFNHPM->ValidateProperty(UTL_RF_PR_CARRIER, pins, FloatM1D(num_pins, FloatM(st.Carrier)))))
			return false;

		// validate frequency type
		if (!(RFNHPM->ValidateProperty(UTL_RF_PR_FREQUENCY_TYPE, pins, RFFrequencyTypeM1D(pins.GetNumPins(), RFFrequencyTypeM(st.FrequencyType)))))
			return false;

		// validate IF or LO frequency FIX
		//if (!(RF32PM->ValidateProperty(UTL_RF_PR_IF_LO_FREQUENCY, pins, FloatM1D(num_pins, st.Frequency))))
		//  return false;

		// validate decimation ratio
		if (!(st.DecimationRatio == UTL_VOID))
			if (!(RFNHPM->ValidateProperty(UTL_RF_PR_DECIMATION_RATIO, pins, UnsignedM1D(num_pins, UnsignedM(st.DecimationRatio)))))
				return false;
	}

	// otherwise return valid
	return true;
}

/****************************************************************
 * UTL_RFNH_PR_DIG_MEASURE_SETUP::Validate
 **************************************************************/
bool UTL_RFNH_PR_DIG_MEASURE_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_DIG_MEASURE_STRUCT& st = (const UTL_RF_DIG_MEASURE_STRUCT&) value;

	// validate sample rate
	if (!(RFNHSampleRate->Validate(hw_type, st.SampleRate)))
		return false;

	// validate samples
	if (!(RFNHSamples->Validate(hw_type, st.Samples)))
		return false;

	// validate filter frequency
	if (!(RFNHDigFilterFrequency->Validate(hw_type, st.FilterFrequency)))
		return false;

	// validate averages
	if (!(RFNHAverages->Validate(hw_type, st.Averages)))
		return false;

	// validate precision
	if (!(RFNHPrecision->Validate(hw_type, RFPrecisionM(st.Precision))))
		return false;

	// validate loops
	if (!(RFNHLoops->Validate(hw_type, st.Loops)))
		return false;

	// down conversion
	if (st.Task == UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK)
	{
		// validate carrier
		if (!(RFNHCarrier->Validate(hw_type, FloatM(st.Carrier))))
			return false;

		// validate frequency type
		if (!(RFNHFrequencyType->Validate(hw_type, RFFrequencyTypeM(st.FrequencyType))))
			return false;

		// validate decimation ratio
		if (!(st.DecimationRatio == UTL_VOID))
			if (!(RFNHDecimationRatio->Validate(hw_type, st.DecimationRatio)))
				return false;
	}

	// otherwise return valid
	return true;
}
/*********************************************************
 * UTL_RFNH_PR_USER_MEASURE_READ_DATA::Validate
 **********************************************************/
bool UTL_RFNH_PR_USER_MEASURE_READ_DATA::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_USER_MEASURE_READ_STRUCT& st = (const UTL_RF_USER_MEASURE_READ_STRUCT&) value;

	// otherwise return valid
	return true;
}
/************************************************************
 * UTL_RFNH_PR_USER_MEASURE_READ_DATA::Validate
 *************************************************************/
bool UTL_RFNH_PR_USER_MEASURE_READ_DATA::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_USER_MEASURE_READ_STRUCT& st = (const UTL_RF_USER_MEASURE_READ_STRUCT&) value;

	// otherwise return valid
	return true;
}
/******************************************************************
 * UTL_RFNH_PR_USER_MEASURE_SETUP::Validate
 *******************************************************************/
bool UTL_RFNH_PR_USER_MEASURE_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_USER_MEASURE_STRUCT& st = (const UTL_RF_USER_MEASURE_STRUCT&) value;

	// validate mode
	if (!(RFNHPM->ValidateProperty(UTL_RF_PR_MEASURE_MODE, pins, RFMeasureModeM1D(pins.GetNumPins(), RFMeasureModeM(st.Mode)))))
		return false;

  if(UTL_RF_MEASURE_DSA_TASK == st.Task)
  {

      if (!(RFNHPM->ValidateProperty(UTL_RF_PR_RECV_RX_DSA, pins, st.RXDSA)))
        return false;
        
      if (!(RFNHPM->ValidateProperty(UTL_RF_PR_RECV_IF_DSA, pins, st.IFDSA)))
        return false;
 
      if (!((RF_GAIN_GAIN == st.PathRF) || (RF_GAIN_THRU == st.PathRF) || (RF_THRU_THRU == st.PathRF)))
      {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Path", UTL_VOID, NO_SITES, "Property", this->GetName(), "Path", RFPathS(st.PathRF), __FILE__, __LINE__);
        return false;
      }
  
  }
  else
  {
	  // validate level
	  if (!(RFNHPM->ValidateProperty(UTL_RF_PR_MEASURE_LEVEL, pins, st.Level)))
		  return false;
  }

	// validate frequency
	if (!(RFNHPM->ValidateProperty(UTL_RF_PR_MEASURE_FREQUENCY, pins, st.Frequency)))
		return false;

	// validate LO offset
	if (!(RFNHPM->ValidateProperty(UTL_RF_PR_LO_OFFSET, pins, st.LOOffset)))
		return false;

	// validate filter type
	if (!(st.FilterType == UTL_VOID))
		if (!(RFNHPM->ValidateProperty(UTL_RF_PR_FILTER_TYPE, pins, RFFilterTypeM1D(pins.GetNumPins(), RFFilterTypeM(st.FilterType)))))
			return false;

		// validate filter frequency
	if (!(st.FilterFrequency == UTL_VOID))
		if (!(RFNHPM->ValidateProperty(UTL_RF_PR_FILTER_FREQUENCY, pins, st.FilterFrequency)))
			return false;

		// validate diplexer frequency
	if (!(st.DiplexerFrequency == UTL_VOID))
		if (!(RFNHPM->ValidateProperty(UTL_RF_PR_DIPLEXER_FREQUENCY, pins, st.DiplexerFrequency)))
			return false;

		// validate occupied bandwidth
	if (!(st.OccupiedBandwidth == UTL_VOID))
		if (!(RFNHPM->ValidateProperty(UTL_RF_PR_OCCUPIED_BANDWIDTH, pins, st.OccupiedBandwidth)))
			return false;

		// otherwise return valid
	return true;
}
/***************************************************************************
 * UTL_RFNH_PR_USER_MEASURE_SETUP::Validate
 ***************************************************************************/
bool UTL_RFNH_PR_USER_MEASURE_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_USER_MEASURE_STRUCT& st = (const UTL_RF_USER_MEASURE_STRUCT&) value;

	// validate mode
	if (!(RFNHMeasureMode->Validate(hw_type, RFMeasureModeM(st.Mode))))
		return false;

	
  if(UTL_RF_MEASURE_DSA_TASK == st.Task)
  {

      if (!(RFNHRecvRXDsa->Validate(hw_type, st.RXDSA[pin_index])))
        return false;
        
      if (!(RFNHRecvIFDsa->Validate(hw_type, st.IFDSA[pin_index])))
        return false;
 
      if (!((RF_GAIN_GAIN == st.PathRF) || (RF_GAIN_THRU == st.PathRF) || (RF_THRU_THRU == st.PathRF)))
      {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Path", UTL_VOID, NO_SITES, "Property", this->GetName(), "Path", RFPathS(st.PathRF), __FILE__, __LINE__);
        return false;
      }
  
  }
  else
  {
	  // validate level
	if (!(RFNHMeasureLevel->Validate(hw_type, st.Level[pin_index])))
		return false;
  }
	// validate frequency
	if (!(RFNHMeasureFrequency->Validate(hw_type, st.Frequency[pin_index])))
		return false;

	// validate LO offset
	if (!(RFNHLOOffset->Validate(hw_type, st.LOOffset[pin_index])))
		return false;

	// validate filter type
	if (!(st.FilterType == UTL_VOID))
		if (!(RFNHFilterType->Validate(hw_type, RFFilterTypeM(st.FilterType))))
			return false;

		// validate filter frequency
	if (!(st.FilterFrequency == UTL_VOID))
		if (!(RFNHFilterFrequency->Validate(hw_type, st.FilterFrequency[pin_index])))
			return false;

		// validate diplexer frequency
	if (!(st.DiplexerFrequency == UTL_VOID))
		if (!(RFNHDiplexerFrequency->Validate(hw_type, st.DiplexerFrequency[pin_index])))
			return false;

		// validate occupied bandwidth
	if (!(st.OccupiedBandwidth == UTL_VOID))
		if (!(RFNHOccupiedBandwidth->Validate(hw_type, st.OccupiedBandwidth[pin_index])))
			return false;

		// otherwise return valid
	return true;
}


/***************************************************************************
 * UTL_RFNH_PR_DUT_CLK_SETUP::Validate
 ***************************************************************************/
bool UTL_RFNH_PR_DUT_CLK_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_DUT_CLK_STRUCT& st = (const UTL_RF_DUT_CLK_STRUCT&) value;
  
  if(UTL_RF_DUT_CLK_TASK == st.Task)
  {
    // validate level and freq
    if(st.Level > 15.0) {
      UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Power level exceeds Max 15.0dBm ", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
      return false;
    }
    if(st.Frequency > 200.0e6) {
      UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Frequency level exceeds Max 200 MHz ", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
      return false;  
    }  
    if(4.0e6 > st.Frequency ) {
      UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Frequency level too low Min 4 MHz ", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
      return false;  
    }   
  }


		// otherwise return valid
	return true;
}

/***************************************************************************
 * UTL_RFNH_PR_DUT_CLK_SETUP::Validate
 ***************************************************************************/
bool UTL_RFNH_PR_DUT_CLK_SETUP::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_DUT_CLK_STRUCT& st = (const UTL_RF_DUT_CLK_STRUCT&) value;

    if(UTL_RF_DUT_CLK_TASK == st.Task)
  {
    // validate level and freq
  if(UTL_RF_DUT_CLK_TASK == st.Task)
  {
    // validate level and freq
    if(st.Level > 9.0) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Power level exceeds Max 9.0dBm ", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
      return false;
    }
	if(st.Level < -20.0) {
	  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Power level below Min -20.0dBm ", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
	  return false;
	}
    if(st.Frequency > 200.0e6) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Frequency level exceeds Max 200 MHz ", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
      return false;  
    }  
    if(10.0e6 > st.Frequency ) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Frequency level too low Min 10 MHz ", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
      return false;  
    }   
  } 
    
  }

		// otherwise return valid
	return true;
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RNH_TO_DSP_PR_GAIN_OFFSET::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RFNH_PR_TO_DSP_GAIN_OFFSET::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_TO_DSP_GAIN_OFFSET_STRUCT& st = (const UTL_RF_TO_DSP_GAIN_OFFSET_STRUCT&) value;
// call the validation of the DSP property
    
    
    
	// otherwise return valid
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFNH_TO_DSP_PR_GAIN_OFFSET::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RFNH_PR_TO_DSP_GAIN_OFFSET::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	// get reference to struct
	const UTL_RF_TO_DSP_GAIN_OFFSET_STRUCT& st = (const UTL_RF_TO_DSP_GAIN_OFFSET_STRUCT&) value;

	// otherwise return valid
	return true;
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFNH_PR_MEASURE_FREQUENCY::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RFNH_PR_MEASURE_FREQUENCY::Validate (const utl_IPinML& pins, const FloatM1D& value) const
{

    //perform base class validate to check constraints
    if (!UTL_PROPERTY_FLOAT_PM1D::Validate(pins,value))
	return false;

    if (value.GetDataConfig() == UTL::SV_SCALAR_S)
	return true;
    else
    {
    	//since RFNH only supports one measurement frequency, we will check here if all the values in this FloatM1D are the same
	utl_IPinMLIter i_pin = pins.Begin();
	utl_IRFloatM1DIter i_frequency (value, i_pin);
		
	double freqValue = *i_frequency;
	i_pin++;
		
	for (; !i_pin.End(); i_pin++)
	{
		if (*i_frequency != freqValue)
		{
		       	UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Measure Frequency- RFNH only accepts a single value for this property", UTL_VOID, NO_SITES,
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
bool UTL_RFNH_PR_MEASURE_FREQUENCY::Validate (int& hw_type, const FloatM value) const
{

	SiteIter si = ActiveSites.Begin();
	double freqValue = value[*si];
		
	for (; !si.End(); ++si)
	{
		if (value[*si] != freqValue)
		{
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Measure Frequency- RFNH only accepts a single value for this property", UTL_VOID, NO_SITES,
			"Property", this->GetName(), "Frequency", value, __FILE__, __LINE__);
			return false;
		}
	}
	
	return true;

}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFNH_PR_IF_OUTPUT_SETUP::Validate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RFNH_PR_IF_OUTPUT_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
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
	return true;
}

bool UTL_RFNH_PR_IF_OUTPUT_SETUP::Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
	const UTL_RF_CONNECT_IF_OUTPUT_STRUCT& st =(const UTL_RF_CONNECT_IF_OUTPUT_STRUCT&) value;

	if ( (st.Task != UTL_RF_CONNECT_TASK)
			 && (st.Task != UTL_RF_DISCONNECT_TASK) )
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid task", UTL_VOID, NO_SITES, "Property", this->GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);  
		return false;
	}
	return true;
}

