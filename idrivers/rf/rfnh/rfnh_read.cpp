/********************************************
 *  Copyright (C) LTX Corporation 2007
 *               ALL RIGHTS RESERVED
 *
 * NightHawk RF Physical driver
 * 2011-12-21 rnardi
 ******************************************/

#include "rfnh_properties.h"
// math library
#include "fftw/mathConstants.h"
#include "rfnh_data.h"

extern RFNH_HARDWARE * RFNHHW;
extern UTL_RF_SETUP_MANAGER* RFNHSM;
extern UTL_PROPERTY_MANAGER* RFNHDSPPM;
extern UTL_WAVEFORM_MANAGER* RFNHWM;
extern UTL_RFNH_PR_MEASURE_FREQUENCY*           RFNHMeasureFrequency; 
extern UTL_RFNH_PR_TIME_DOMAIN_READ_DATA* RFNHTimeDomainReadData;



/****************************************************************
 *  UTL_RFNH_PR_TIME_DOMAIN_READ_DATA::Write
 ****************************************************************/

  // validate
  bool UTL_RFNH_PR_TIME_DOMAIN_READ_DATA::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const{
    //Copy of what RF32 does
    // get reference to struct
    const UTL_RF_TIME_DOMAIN_STRUCT& st = (const UTL_RF_TIME_DOMAIN_STRUCT&) value;
    
    // otherwise return valid
    return true;
  }
  // validate (hardware type)
  bool UTL_RFNH_PR_TIME_DOMAIN_READ_DATA::Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const{
    //Copy of what RF32 does
    // get reference to struct
    const UTL_RF_TIME_DOMAIN_STRUCT& st = (const UTL_RF_TIME_DOMAIN_STRUCT&) value;
    
    // otherwise return valid
    return true;
  }

    // write
  void UTL_RFNH_PR_TIME_DOMAIN_READ_DATA::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value){

    const UTL_RF_TIME_DOMAIN_STRUCT& st =(const UTL_RF_TIME_DOMAIN_STRUCT&) value;
    
    m_offset = st.Offset;
    m_samples = st.Samples;
    if(st.DataMode != UTL_VOID){
      m_data_mode = st.DataMode;
      m_integer_data = false;
    }
    if(st.ScaleFactor != UTL_VOID){
      m_scale_factor = st.ScaleFactor;
      m_integer_data = true;
    }
//    logStatus("IN: UTL_RFNH_PR_TIME_DOMAIN_READ_DATA::Write offset=%d, samples=%d mode=%d",RFNHTimeDomainReadData->m_offset,m_samples,m_data_mode);
  }



/****************************************************************
 *  UTL_RFNH_PR_INTEGER_TIME_DOMAIN_READ::Read
 ****************************************************************/
void UTL_RFNH_PR_INTEGER_TIME_DOMAIN_READ::Read (const utl_IPinML& pins, IntM2D& value) 
{
  std::string me("IN: UTL_RFNH_PR_INTEGER_TIME_DOMAIN_READ::Read#1");
  logStatus("%s ",me.c_str());

  // get # of pins
  unsigned short num_pins = pins.GetNumPins();

  // get digitizer pins from setup manager and internal version
  PinML dig_pins = RFNHSM->GetDIGPins();
  utl_IPinML dig_pins_int = UTL_GetInternalPinML(dig_pins);
  
  // wait for capture to finish
  BoolM1D wait(num_pins);
  RFNHDSPPM->GetProperty(UTL_DSP_PR_WAIT, dig_pins, wait);

  //  std::string digName=dig_pins.GetStringS();
  // debug
  logStatus("     PINS=%d BUFFERsz=%ld/%ld/%ld CAL=%c DIG=%s See Dataviewer", num_pins, value.GetSize(0), value.GetSize(1), value.GetSize(2), 
	    RFNHTimeDomainReadData->m_data_mode == RF_DATA_CALIBRATED ? 'T' : 'F',(const char *)dig_pins.GetName());



  // waveform (make sure pointer is NULL)
  UTL_DSP_WAVEFORM* waveform[num_pins];
  for (unsigned short pin_index = 0 ; pin_index < num_pins ; pin_index++)
    waveform[pin_index] = NULL;
  
  // local storage per pin
  double sample_rate[num_pins];
  bool complex[num_pins];
  unsigned int samples[num_pins];
  unsigned int loops[num_pins];
  UnsignedM offset;
  //unsigned int td_size[num_pins];
  unsigned int size;
  //BBBB
  // loop pins
  for (utl_IPinMLIter i_pin = pins.Begin(), i_dig_pin = dig_pins_int.Begin() ; !i_pin.End(); i_pin++, i_dig_pin++)
    {
      // get pin info
      int	 	inst = (*i_pin).GetInstance();
	  RF_PORT 	port = (RF_PORT)(inst+1);
      SITE site = (*i_pin).GetSite();
      int pin_index = (*i_pin).GetPinIndex();
      unsigned short dig = RFNH_DIG_INDEX((*i_dig_pin).GetInstance());
      unsigned short slot = (*i_dig_pin).GetBoardSlot();
      unsigned short chan = (*i_dig_pin).GetBoardChannel();
      
      // get info for each pin (no sites)
      if (!waveform[pin_index])
	{
	  // get waveform
	  StringS wave = "__RFNH_" + dig_pins[pin_index].GetName();
	  waveform[pin_index] = dynamic_cast<UTL_DSP_WAVEFORM*>(RFNHWM->FindWaveform(wave));
	  if (!waveform[pin_index])
	    {
	      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
	      return;
	    }
	  
	  // get data from cache
	  sample_rate[pin_index] = RFNHSampleRate->GetCache(inst);
	  complex[pin_index] = RFNHDownConversion->GetCache(inst);
	  samples[pin_index] = RFNHSamples->GetCache(inst);
	  loops[pin_index] = RFNHLoops->GetCache(inst);
	  //BBBBBB	  
	  // calculate actual capture offset and size (could depend on user settings)
    unsigned short complex_factor = (complex[pin_index] ? 2 : 1);
	  offset = (RFNHTimeDomainReadData->m_samples > 0 ? RFNHTimeDomainReadData->m_offset[site].GetScalarValue() *  complex_factor : 0);
	  //td_size[pin_index] = (RFNHTimeDomainReadData->m_samples > 0 ? RFNHTimeDomainReadData->m_samples : samples[pin_index]) * (complex[pin_index] ? 2 : 1);
	  size = (RFNHTimeDomainReadData->m_samples > 0 ? RFNHTimeDomainReadData->m_samples : samples[pin_index] * loops[pin_index]) * (complex[pin_index] ? 2 : 1);
	  
	  //BBBB	  
	  // debug
	  logStatus("     INDEX=%d WAVE=%s RATE=%f COMPLEX=%d SAMPLES=%ld LOOPS=%ld SIZE=%ld ",   
		    pin_index, (const char*)wave, sample_rate[pin_index], 
		    complex[pin_index], samples[pin_index], loops[pin_index],  size);
	
      
      // debug
      logStatus("     PORT=%d DIG=%d chan=%d\n", port, slot, chan);
      

      if(size>value[site][pin_index].GetSize()){
	UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Array size not large enough", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
	return;
      }
      // read data from digitizer

      Read(dig_pins[pin_index], waveform[pin_index], offset, size/*td_size_all*/, value, num_pins == 1 ? -1 : pin_index);
	} 
      // for every slice
      for (unsigned int loop = 0 ; loop < loops[pin_index] ; loop++)
	{
	  // debug
	  bool dump = (loop == 0 || loop == (loops[pin_index] - 1));
	  	  
	}
   

    }
};


/*******************************************************************
 *  UTL_RFNH_PR_INTEGER_TIME_DOMAIN_READ::Read
 *******************************************************************/
void UTL_RFNH_PR_INTEGER_TIME_DOMAIN_READ::Read (const PinM& pin, UTL_DSP_WAVEFORM* waveform, const UnsignedM& offset, const unsigned int size, 
					 IntM2D& data, const short pin_index)
{
	// create M1D versions of data passed to struct
	UnsignedM1D offset_m1d(1, offset);
	UnsignedM1D size_m1d(1, size);

	// read time domain data when 1 pin only
	if (pin_index == -1)
	{
	  StringS name=waveform->GetName();
	  //printf("Here waveform name=");name.Print();
		// pass data to dsp driver
		// read back data from dsp driver

		UTL_DSP_WAVEFORM_READ_STRUCT st(UTL_DSP_WAVEFORM_READ_INTEGER_TASK, waveform, offset_m1d, size_m1d, data,RFNHTimeDomainReadData->m_scale_factor);
		RFNHDSPPM->WriteProperty(UTL_DSP_PR_WAVEFORM_READ, pin, st);

		// read back data from dsp driver
		RFNHDSPPM->ReadProperty(UTL_DSP_PR_WAVEFORM_INTEGER_DATA, pin, data, UTL_VOID);

	}

	// read time domain data when multiple pins

	else
	{
		// create temporary M2D data storage
		m_td_data.Resize(1, size);

		// pass data to dsp driver
		UTL_DSP_WAVEFORM_READ_STRUCT st(UTL_DSP_WAVEFORM_READ_INTEGER_TASK, waveform, offset_m1d, size_m1d, m_td_data, RFNHTimeDomainReadData->m_scale_factor);
		RFNHDSPPM->WriteProperty(UTL_DSP_PR_WAVEFORM_READ, pin, st);    

		// read back data from dsp driver
		RFNHDSPPM->ReadProperty(UTL_DSP_PR_WAVEFORM_INTEGER_DATA, pin, m_td_data, UTL_VOID);

		// copy into user space
	       data.SetValue(pin_index, m_td_data[0]);

	}

}




/****************************************************************
 *  UTL_RFNH_PR_TIME_DOMAIN_READ::Read
 ****************************************************************/
void UTL_RFNH_PR_TIME_DOMAIN_READ::Read (const utl_IPinML& pins, FloatM2D& value) 
{
  std::string me("IN: UTL_RFNH_PR_TIME_DOMAIN_READ::Read#1");
  logStatus("%s ",me.c_str());

  // get # of pins
  unsigned short num_pins = pins.GetNumPins();

  // get digitizer pins from setup manager and internal version
  PinML dig_pins = RFNHSM->GetDIGPins();
  utl_IPinML dig_pins_int = UTL_GetInternalPinML(dig_pins);
  
  // wait for capture to finish
  BoolM1D wait(num_pins);
  RFNHDSPPM->GetProperty(UTL_DSP_PR_WAIT, dig_pins, wait);

  //  std::string digName=dig_pins.GetStringS();
  // debug
  logStatus("     PINS=%d BUFFERsz=%ld/%ld/%ld CAL=%c DIG=%s See Dataviewer", num_pins, value.GetSize(0), value.GetSize(1), value.GetSize(2), 
	    RFNHTimeDomainReadData->m_data_mode == RF_DATA_CALIBRATED ? 'T' : 'F',(const char *)dig_pins.GetName());



  // waveform (make sure pointer is NULL)
  UTL_DSP_WAVEFORM* waveform[num_pins];
  for (unsigned short pin_index = 0 ; pin_index < num_pins ; pin_index++)
    waveform[pin_index] = NULL;
  
  // local storage per pin
  double sample_rate[num_pins];
  bool complex[num_pins];
  unsigned int samples[num_pins];
  unsigned int loops[num_pins];
  UnsignedM offset;
  //unsigned int td_size[num_pins];
  unsigned int size;
  //BBBB
  // loop pins
  for (utl_IPinMLIter i_pin = pins.Begin(), i_dig_pin = dig_pins_int.Begin() ; !i_pin.End(); i_pin++, i_dig_pin++)
    {
      // get pin info
      int	 	inst = (*i_pin).GetInstance();
	  RF_PORT 	port = (RF_PORT)(inst+1);
      SITE site = (*i_pin).GetSite();
      int pin_index = (*i_pin).GetPinIndex();
      unsigned short dig = RFNH_DIG_INDEX((*i_dig_pin).GetInstance());
      unsigned short slot = (*i_dig_pin).GetBoardSlot();
      unsigned short chan = (*i_dig_pin).GetBoardChannel();
      
      // get info for each pin (no sites)
      if (!waveform[pin_index])
	{
	  // get waveform
	  StringS wave = "__RFNH_" + dig_pins[pin_index].GetName();
	  waveform[pin_index] = dynamic_cast<UTL_DSP_WAVEFORM*>(RFNHWM->FindWaveform(wave));
	  if (!waveform[pin_index])
	    {
	      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
	      return;
	    }
	  
	  // get data from cache
	  sample_rate[pin_index] = RFNHSampleRate->GetCache(inst);
	  complex[pin_index] = RFNHDownConversion->GetCache(inst);
	  samples[pin_index] = RFNHSamples->GetCache(inst);
	  loops[pin_index] = RFNHLoops->GetCache(inst);
	  //BBBBBB	  
	  // calculate actual capture offset and size (could depend on user settings)
    unsigned short complex_factor = (complex[pin_index] ? 2 : 1);
	  offset = (RFNHTimeDomainReadData->m_samples > 0 ? RFNHTimeDomainReadData->m_offset[site].GetScalarValue() *  complex_factor : 0);
	  //td_size[pin_index] = (RFNHTimeDomainReadData->m_samples > 0 ? RFNHTimeDomainReadData->m_samples : samples[pin_index]) * (complex[pin_index] ? 2 : 1);
	  size = (RFNHTimeDomainReadData->m_samples > 0 ? RFNHTimeDomainReadData->m_samples : samples[pin_index] * loops[pin_index]) * (complex[pin_index] ? 2 : 1);
	  
	  //BBBB	  
	  // debug
	  logStatus("     INDEX=%d WAVE=%s RATE=%f COMPLEX=%d SAMPLES=%ld LOOPS=%ld SIZE=%ld ",   
		    pin_index, (const char*)wave, sample_rate[pin_index], 
		    complex[pin_index], samples[pin_index], loops[pin_index],  size);
	
      
      // debug
      logStatus("     PORT=%d DIG=%d chan=%d\n", port, slot, chan);
      

      if(size>value[site][pin_index].GetSize()){
	UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Array size not large enough", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
	return;
      }
      // read data from digitizer

      Read(dig_pins[pin_index], waveform[pin_index], offset, size/*td_size_all*/, value, num_pins == 1 ? -1 : pin_index);
	} 
      // for every slice
      for (unsigned int loop = 0 ; loop < loops[pin_index] ; loop++)
	{
	  // debug
	  bool dump = (loop == 0 || loop == (loops[pin_index] - 1));
	  
	  // get pointer to time domain data
	  //BOB double *td_data = data + loop * td_size[pin_index];
	  
	  
	  // calibrate it if required
	  //BOB if (RFNHTimeDomainReadData->m_data_mode == RF_DATA_CALIBRATED && loops[pin_index] == 1)
	  //Calibrate(port, waveform[pin_index], sample_rate[pin_index], td_size[pin_index], complex[pin_index], dig, td_data, dump);
	}
   

    }
};
/*******************************************************************
 * UTL_RFNH_PR_TIME_DOMAIN_READ::Calibrate
 *******************************************************************/
void UTL_RFNH_PR_TIME_DOMAIN_READ::Calibrate(const RF_PORT port, const UTL_DSP_WAVEFORM* waveform, 
					     const double rate, const unsigned int size, const bool complex, 
					     const unsigned short dig, double* data, const bool dump)
{
  logStatus("IN: UTL_RFNH_PR_TIME_DOMAIN_READ::Calibration");

    // get diplexer and filter
  double diplexer_freq = RFNHDiplexerFrequency->GetCache(port - 1);
  RF_PORT_DIPLEXER diplexer = RFNH_CONFIG::GetRcvDiplexer(diplexer_freq);
  double filter_freq = RFNHFilterFrequency->GetCache(port - 1);
  RF_FILTER_TYPE filter_type = RFNHFilterType->GetCache(port - 1);
  RF_PORT_FILTER filter = RFNH_CONFIG::GetRcvFilter(filter_type, filter_freq);
  
  // get IF frequency response calfactors
  double* factors = NULL; /*BOB: RF32CAL->Get(RF32_SCALAR_MEASURE_IF_FREQUENCY_DELTA_GAIN, RF32_PORT_MOD_PORT(port), RF32_BRICK_PORT(port), 
			    diplexer, filter, RF32_DIG_GAIN_PATH(filter_freq, diplexer_freq), dig, -1.0);*/
  if (!factors)
    {
      UTL_ReportWarning("BOB: Unable to read Calibrated Time Domain Waveforms since there are no cal factors available");
      return;
    }
  
  // get filter/diplexer frequency limits
  double low_frequency, high_frequency;
  RFNH_DATA::GetFilterFrequencyLimits(filter, diplexer, low_frequency, high_frequency);
  
  // build and apply filter
  double filter_data[RFNH_FILTER_SAMPLES];
  if (!complex)
    {
      RFNH_MATH::TimeDomainFilter(factors, rate, low_frequency, high_frequency, filter_data);
      FirResponse (size, RFNH_FILTER_SAMPLES, filter_data, data, data);
    }
  else
    {
      RFNH_MATH::TimeDomainFilter(factors, rate, low_frequency, high_frequency, RFNHCarrier->GetCache(port - 1), RFNHDigIFFrequency->GetCache(port - 1), filter_data);
      cFirResponse (size, RFNH_FILTER_SAMPLES, filter_data, data, data);
    }
  
  // define calfactor
  double calfactor = pow(10.0, (RFNHRFGain->GetCache(port - 1) + RFNHIFGain->GetCache(port - 1)) / 20.0);
  
  // applying calfactor
  for (unsigned int i = 0 ; i < size ; i++)
    data[i] /= calfactor;
}

/*******************************************************************
 *  UTL_RFNH_PR_TIME_DOMAIN_READ::Read
 *******************************************************************/
void UTL_RFNH_PR_TIME_DOMAIN_READ::Read (const PinM& pin, UTL_DSP_WAVEFORM* waveform, const UnsignedM& offset, const unsigned int size, 
					 FloatM2D& data, const short pin_index)
{
	// create M1D versions of data passed to struct
	UnsignedM1D offset_m1d(1, offset);
	UnsignedM1D size_m1d(1, size);

	// read time domain data when 1 pin only
	if (pin_index == -1)
	{
	  StringS name=waveform->GetName();
	  //printf("Here waveform name=");name.Print();
		// pass data to dsp driver
		// read back data from dsp driver
		UTL_DSP_WAVEFORM_READ_STRUCT st(UTL_DSP_WAVEFORM_READ_TASK, waveform, offset_m1d, size_m1d, data, DSP_DATA_TYPE_ALL);
		RFNHDSPPM->WriteProperty(UTL_DSP_PR_WAVEFORM_READ, pin, st);

		// read back data from dsp driver
		RFNHDSPPM->ReadProperty(UTL_DSP_PR_WAVEFORM_DATA, pin, data, UTL_VOID);

	}

	// read time domain data when multiple pins

	else
	{
		// create temporary M2D data storage
		m_td_data.Resize(1, size);

		// pass data to dsp driver
		UTL_DSP_WAVEFORM_READ_STRUCT st(UTL_DSP_WAVEFORM_READ_TASK, waveform, offset_m1d, size_m1d, m_td_data, DSP_DATA_TYPE_ALL);
		RFNHDSPPM->WriteProperty(UTL_DSP_PR_WAVEFORM_READ, pin, st);    

		// read back data from dsp driver
		RFNHDSPPM->ReadProperty(UTL_DSP_PR_WAVEFORM_DATA, pin, m_td_data, UTL_VOID);

		// copy into user space
	       data.SetValue(pin_index, m_td_data[0]);

	}

}

/********************************************************
 * UTL_RFNH_PR_USER_MEASURE_READ::Read
 **********************************************************/
void UTL_RFNH_PR_USER_MEASURE_READ::Read (const utl_IPinML& pins, FloatM2D& value) 
{
#ifdef BOB
  logStatus("IN: UTL_RFNH_PR_USER_MEASURE_READ::Read()");
  
  // get # of pins
  unsigned short num_pins = pins.GetNumPins();
  
  // get internal digitizer pins
  PinML dig_pins = RFNHSM->GetDIGPins();
  utl_IPinML i_dig_pins = UTL_GetInternalPinML(dig_pins);
  
  // wait for capture to finish
  BoolM1D wait(num_pins);
  RFNHDSPPM->GetProperty(UTL_DSP_PR_WAIT, dig_pins, wait);
  
  // waveform (make sure pointer is NULL)
  UTL_DSP_WAVEFORM* waveform[num_pins];
  for (unsigned short pin_index = 0 ; pin_index < num_pins ; pin_index++)
    waveform[pin_index] = NULL;
  
  // get data from cache
  double sample_rate[num_pins];
  bool complex[num_pins];
  unsigned int samples[num_pins];
  bool utp[num_pins];
  double dig_lo_frequency[num_pins];
  unsigned int td_size[num_pins];
  unsigned int fd_size[num_pins];
  
  // loop both rf and dig pins
  for (utl_IPinMLIter i_pin = pins.Begin(), i_dig_pin = i_dig_pins.Begin() ; !i_pin.End(); i_pin++, i_dig_pin++)
    {
      // get pin data
      int	 	inst = (*i_pin).GetInstance();
	  RF_PORT 	port = (RF_PORT)(inst+1);
      SITE site = (*i_pin).GetSite();
      unsigned short pin_index = (*i_pin).GetPinIndex();
      unsigned short dig = RFNH_DIG_INDEX((*i_dig_pin).GetInstance());
      unsigned short slot = (*i_dig_pin).GetBoardSlot();
      unsigned short chan = (*i_dig_pin).GetBoardChannel();
      
      // get info for each pin (no sites)
      if (!waveform[pin_index])
	{
	  // get waveform
	  StringS wave = "__RFNH_" + dig_pins[pin_index].GetName();
	  waveform[pin_index] = dynamic_cast<UTL_DSP_WAVEFORM*>(RFNHWM->FindWaveform(wave));
	  if (!waveform[pin_index])
	    {
	      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
	      return;
	    }
	  
	  // get data from cache
	  sample_rate[pin_index] = RFNHSampleRate->GetCache(inst);
	  complex[pin_index] = RFNHDownConversion->GetCache(inst);
	  samples[pin_index] = RFNHSamples->GetCache(inst);
	  utp[pin_index] = (RFNHAverageMode->GetCache(inst) == RF_AVERAGE_UTP || RFNHAverages->GetCache(inst) == 1);
	  dig_lo_frequency[pin_index] = RFNHDigLOFrequency->GetCache(inst);
	  
	  // calculate total capture size and fft size
	  td_size[pin_index] = samples[pin_index] * (complex[pin_index] ? 2 : 1);
	  fd_size[pin_index]	= td_size[pin_index]	/	2	+	(complex[pin_index] ? 0 : 1);
	  
	  
	}
      
      
      // fft local storage
      double fd_data[fd_size[pin_index]];
      
      // utp averaging
      if (utp[pin_index])
	{
	  // read data from digitizer
	  double td_data[td_size[pin_index]];
	  RFNHTimeDomainRead->Read(waveform[pin_index], slot, chan, 0, td_size[pin_index], td_data);
	  
	  
	  // calibrate it
	  RFNHTimeDomainRead->Calibrate(port, waveform[pin_index], sample_rate[pin_index], td_size[pin_index], complex[pin_index], dig, td_data);
	  
	  // apply hann window (if applicable)
	  if (RFNHSyncMode->GetCache() == RF_SYNC_MODE_ASYNCHRONOUS)
	    RFNH_MATH::ApplyHannWindow(td_size[pin_index], complex[pin_index], td_data);
	  
	  // perform fft
	  RFNH_MATH::FFT(true, complex[pin_index], td_size[pin_index], td_data, fd_size[pin_index], fd_data);
	}
      
      // power averaging
      else
	{
	  // get keys for reading frequency response calfactors
	  double diplexer_frequency = RFNHDiplexerFrequency->GetCache(inst);
	  RF_PORT_DIPLEXER diplexer = RFNH_CONFIG::GetRcvDiplexer(diplexer_frequency);
	  double filter_frequency = RFNHFilterFrequency->GetCache(inst);
	  RF_PORT_FILTER filter = RFNH_CONFIG::GetRcvFilter(RFNHFilterType->GetCache(inst), filter_frequency);
	  

	  // read frequency response calfactors
	  double* factors = NULL;/*BOB  RFNHCAL->Get(RFNH_SCALAR_MEASURE_IF_FREQUENCY_DELTA_GAIN, RFNH_PORT_MOD_PORT(port), RFNH_BRICK_PORT(port), 
				   diplexer, filter, RFNH_DIG_GAIN_PATH(filter_frequency, diplexer_frequency), dig, -1.0);*/
	  if (!factors)
	    {
	      UTL_ReportWarning("BOB: Unable to perform power averiging due to no cal factors");
	      return;
	    }
	  // get filter/diplexer frequency limits
	  double low_frequency, high_frequency;
	  RFNH_DATA::GetFilterFrequencyLimits(filter, diplexer, low_frequency, high_frequency);
	  
	  // build filter
	  double filter_data[fd_size[pin_index]];
	  RFNH_MATH::FrequencyDomainFilter(factors, sample_rate[pin_index], samples[pin_index], low_frequency, high_frequency, filter_data, RFNHCarrier->GetCache(inst), 
	    RFNHDigIFFrequency->GetCache(inst), complex[pin_index]);
	  
	  // calculate cal factor to be applied to data
	  //BOB Need to verify the need to do following math
	  double calfactor = pow(10.0, (RFNHRFGain->GetCache(inst) + RFNHIFGain->GetCache(inst)) / 10.0);
      
	  // get level offset
	  double level_offset = pow(10.0, RFNHMeasureLevelOffset->GetCache(inst) / 10.0);
	  
	  // convert impulse response filter_data to frequency domain and complex multiply the arrays
	  double correction = calfactor * level_offset;
	  for (unsigned int i = 0 ; i < fd_size[pin_index] ; i++)
	    fd_data[i] = RFNHFrequencyDomainRead->m_fft[port][i] * filter_data[i] / correction;
	}
  
      // loop user frequencies
      for (unsigned int index = 0 ; index < RFNHUserMeasureReadData->m_frequencies.GetSize() ; index++)
	{
	  // calculate bin
	  signed int bin = RFNH_MATH::Bin(samples[pin_index], sample_rate[pin_index], RFNHUserMeasureReadData->m_frequencies[index], dig_lo_frequency[pin_index]);
	  
	  // calculate power for bandwidth
	  double power = 0.0;
	  if (RFNHUserMeasureReadData->m_bandwidths != UTL_VOID)
	    {
	      unsigned int bins = static_cast<unsigned int>(static_cast<int>(RFNHUserMeasureReadData->m_bandwidths[index] / 2.0 / (sample_rate[pin_index] / (double)samples[pin_index])));
	      for (unsigned int i = (bin-bins) ; i <= (bin+bins) ; i++)
		power += fd_data[i];
	    }
	  
	  // calculate power for single frequency
	  else
	    power = fd_data[bin < 0 ? samples[pin_index] + bin : bin];
	  
	  // convert to dBm adding to result array
	  value[site][pin_index][index] = 10.0 * log10(power * 10.0 + 1e-21);
	  
	}
    }
#endif
}

/*****************************************************
 * UTL_RFNH_PR_FREQUENCY_DOMAIN_READ::Read
 *****************************************************/
void UTL_RFNH_PR_FREQUENCY_DOMAIN_READ::Read (const utl_IPinML& pins, FloatM2D& value) 
{
#ifdef BOB
  // get # of pins
  unsigned short num_pins = pins.GetNumPins();

  // get internal digitizer pins
  PinML dig_pins = RFNHSM->GetDIGPins();
  utl_IPinML i_dig_pins = UTL_GetInternalPinML(dig_pins);
  
  // wait for capture to finish
  BoolM1D wait(num_pins);
  RFNHDSPPM->GetProperty(UTL_DSP_PR_WAIT, dig_pins, wait);
  
  // waveform (make sure pointer is NULL)
  UTL_DSP_WAVEFORM* waveform[num_pins];
  for (unsigned short pin_index = 0 ; pin_index < num_pins ; pin_index++)
    waveform[pin_index] = NULL;
  
  // local storage per pin
  double sample_rate[num_pins];
  bool complex[num_pins];
  unsigned int samples[num_pins];
  unsigned int loops[num_pins];
  unsigned int td_size[num_pins];
  unsigned int size[num_pins];
  unsigned int fd_size[num_pins];
  bool utp[num_pins];
  bool all_complex = true;
  
  
  // loop both rf and dig pins
  for (utl_IPinMLIter i_pin = pins.Begin(), i_dig_pin = i_dig_pins.Begin() ; !i_pin.End(); i_pin++, i_dig_pin++)
    {
      // get pin data
      int	 	inst = (*i_pin).GetInstance();
	  RF_PORT 	port = (RF_PORT)(inst+1);
      SITE site = (*i_pin).GetSite();
      unsigned short pin_index = (*i_pin).GetPinIndex();
      unsigned short dig = RFNH_DIG_INDEX((*i_dig_pin).GetInstance());
      unsigned short slot = (*i_dig_pin).GetBoardSlot();
      unsigned short chan = (*i_dig_pin).GetBoardChannel();
      
      // get info for each pin (no sites)
      if (!waveform[pin_index])
	{
	  // get waveform
	  StringS wave = "__RFNH_" + dig_pins[pin_index].GetName();
	  waveform[pin_index] = dynamic_cast<UTL_DSP_WAVEFORM*>(RFNHWM->FindWaveform(wave));
	  if (!waveform[pin_index])
	    {
	      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
	      return;
	    }
	  
	  // get data from cache
	  sample_rate[pin_index] = RFNHSampleRate->GetCache(inst);
	  complex[pin_index] = RFNHDownConversion->GetCache(inst);
	  samples[pin_index] = RFNHSamples->GetCache(inst);
	  loops[pin_index] = RFNHLoops->GetCache(inst);
	  utp[pin_index] = (RFNHAverageMode->GetCache(inst) == RF_AVERAGE_UTP || RFNHAverages->GetCache(inst) == 1);
	  
	  // calculate total capture size and fft size
	  td_size[pin_index] = samples[pin_index] * (complex[pin_index] ? 2 : 1);
	  size[pin_index] = td_size[pin_index] * loops[pin_index];
	  if (RFNHFrequencyDomainReadData->m_fft_type == RF_FFT)
	    fd_size[pin_index] = samples[pin_index] * (complex[pin_index] ? 2 : 1);
	  else
	    fd_size[pin_index]	= samples[pin_index] * (complex[pin_index] ? 2 : 1)	/	2	+	(complex[pin_index] ? 0 : 1);
	  
	  
	}
      
      // utp averaging
      if (utp[pin_index])
	{
	  // read data from digitizer
	  double data[size[pin_index]];
	  RFNHTimeDomainRead->Read(waveform[pin_index], slot, chan, 0, size[pin_index], data);
	  
	  // perform fft (on each slice)
	  for (unsigned int loop = 0 ; loop < loops[pin_index] ; loop++)
	    {
	      // debug
	      bool dump = (loops == 0 || loop == (loops[pin_index] - 1));
	      
	      // get pointer to time domain slice
	      double* td_data = data + loop * td_size[pin_index];
	      
	      
	      // additional processing if calibrated
	      if (RFNHFrequencyDomainReadData->m_data_mode == RF_DATA_CALIBRATED && loops[pin_index] == 1)
		RFNHTimeDomainRead->Calibrate(port, waveform[pin_index], sample_rate[pin_index], td_size[pin_index], complex[pin_index], dig, td_data, dump);
	      
	      // apply hann window (if applicable)
	      if (RFNHSyncMode->GetCache() == RF_SYNC_MODE_ASYNCHRONOUS)
		RFNH_MATH::ApplyHannWindow(td_size[pin_index], complex[pin_index], td_data, dump);
	      
	      // get pointer to user data
	      double *fd_data, *dummy;
	      FloatS1DRef ref = value[site][pin_index].Slice(fd_size[pin_index] * loop, fd_size[pin_index] * (loop + 1) -1);
	      ref.GetPointers(fd_data, dummy);
	      
	      // perform fft
	      RFNH_MATH::FFT(RFNHFrequencyDomainReadData->m_fft_type != RF_FFT, complex[pin_index], td_size[pin_index], td_data, fd_size[pin_index], fd_data, dump);
	      
	      // post processing for log versions
	      if (RFNHFrequencyDomainReadData->m_fft_type == RF_LOG_DBM)
		RFNH_MATH::PwrFFTToLogdBm(fd_size[pin_index], fd_data);
	      else if (RFNHFrequencyDomainReadData->m_fft_type == RF_LOG_DBC)
		RFNH_MATH::PwrFFTToLogdBc(fd_size[pin_index], fd_data);
	    }
	}
      
      // power averaging
      else
	{
	  // if calibrated
	  double calfactor = 1.0;
	  double level_offset = 1.0;
	  double filter_data[fd_size[pin_index]];
	  if (RFNHFrequencyDomainReadData->m_data_mode == RF_DATA_CALIBRATED)
	    {
	      // get keys for reading frequency response calfactors
	      double diplexer_frequency = RFNHDiplexerFrequency->GetCache(inst);
	      RF_PORT_DIPLEXER diplexer = RFNH_CONFIG::GetRcvDiplexer(diplexer_frequency);
	      double filter_frequency = RFNHFilterFrequency->GetCache(inst);
	      RF_PORT_FILTER filter = RFNH_CONFIG::GetRcvFilter(RFNHFilterType->GetCache(inst), filter_frequency);
	      
	      // read frequency response calfactors
	      double* factors = NULL;/*BOB: RFNHCAL->Get(RFNH_SCALAR_MEASURE_IF_FREQUENCY_DELTA_GAIN, RFNH_PORT_MOD_PORT(port), RFNH_BRICK_PORT(port), 
				       diplexer, filter, RFNH_DIG_GAIN_PATH(filter_frequency, diplexer_frequency), dig, -1.0);*/
	      if (!factors)
		{
		  UTL_ReportWarning("BOB: Unable to perform power averiging due to no cal factors");
		  return;

		}   
	      // get filter/diplexer frequency limits
	      double low_frequency, high_frequency;
	      RFNH_DATA::GetFilterFrequencyLimits(filter, diplexer, low_frequency, high_frequency);
	      
	      // build filter
	      RFNH_MATH::FrequencyDomainFilter(factors, sample_rate[pin_index], samples[pin_index], low_frequency, high_frequency, filter_data, RFNHCarrier->GetCache(inst), 
		RFNHDigIFFrequency->GetCache(inst), complex[pin_index]);
	      
	      // calculate cal factor to be applied to data
	      calfactor = pow(10.0, (RFNHRFGain->GetCache(inst) + RFNHIFGain->GetCache(inst)) / 10.0);
	      
	      // get level offset
	      level_offset = pow(10.0, RFNHMeasureLevelOffset->GetCache(inst) / 10.0);
	    }
	  
	  // get internal double pointer to user data
	  double* p_value = NULL, *dummy;
	  FloatS1DRef ref = value[site][pin_index];
	  ref.GetPointers(p_value, dummy);
	  
	  // copy to user buffer applying calfactor if applicable
	  if (RFNHFrequencyDomainReadData->m_data_mode == RF_DATA_CALIBRATED)
	    {
	      double correction = calfactor * level_offset;
	      for (unsigned int i = 0 ; i < fd_size[pin_index] ; i++)
		p_value[i] = RFNHFrequencyDomainRead->m_fft[port][i] * (filter_data[i] / correction);
	    }
	  else
	    for (unsigned int i = 0 ; i < fd_size[pin_index] ; i++)
	      p_value[i] = RFNHFrequencyDomainRead->m_fft[port][i];
	  
	  // post processing for log versions
	  if (RFNHFrequencyDomainReadData->m_fft_type == RF_LOG_DBM)
	    RFNH_MATH::PwrFFTToLogdBm(fd_size[pin_index], p_value);
	  else if (RFNHFrequencyDomainReadData->m_fft_type == RF_LOG_DBC)
	    RFNH_MATH::PwrFFTToLogdBc(fd_size[pin_index], p_value);
	}
    }
#endif
}


/*********************************************************
 * UTL_RFNH_PR_MEASURE_READ::Read
 ********************************************************/
void UTL_RFNH_PR_MEASURE_READ::Read (const utl_IPinML& pins, FloatM1D& value) 
{

 #ifdef BOB
 // get # of pins
  unsigned short num_pins = pins.GetNumPins();
  
  // storage for pin based data
  UTL_DSP_WAVEFORM* waveform[num_pins];
  for (unsigned short pin_index = 0 ; pin_index < num_pins ; pin_index++)
    waveform[pin_index] = NULL;
  unsigned int samples[num_pins];
  unsigned int bin[num_pins];
  double sample_rate[num_pins];
  bool complex[num_pins];
  unsigned int size[num_pins];
  
  // get digitizer pins from setup manager and internal version
  PinML dig_pins = RFNHSM->GetDIGPins();
  utl_IPinML dig_pins_int = UTL_GetInternalPinML(dig_pins);
  
  // wait for capture to finish
  BoolM1D wait(num_pins);
  RFNHDSPPM->GetProperty(UTL_DSP_PR_WAIT, dig_pins, wait);
  
  
  // loop pins
  utl_IPinMLIter i_pin, i_dig_pin;
  utl_IRWFloatM1DIter i_value(value, i_pin);
  for (i_pin = pins.Begin(), i_dig_pin = dig_pins_int.Begin() ; !i_pin.End(); i_pin++, i_dig_pin++)
    {
      // get pin info
      int	 	inst = (*i_pin).GetInstance();
	  RF_PORT 	port = (RF_PORT)(inst+1);
      int pin_index = (*i_pin).GetPinIndex();
      SITE site = (*i_pin).GetSite();
      unsigned short slot = (*i_dig_pin).GetBoardSlot();
      unsigned short chan = (*i_dig_pin).GetBoardChannel();
      
      // get data from cache (only once per pin)
      if (!waveform[pin_index])
	{
	  // get data from cache
	  sample_rate[pin_index] = RFNHSampleRate->GetCache(inst);
	  complex[pin_index] = RFNHDownConversion->GetCache(inst);
	  samples[pin_index] = RFNHSamples->GetCache(inst);
	  bin[pin_index] = RFNHBin->GetCache(inst);
	  size[pin_index] = samples[pin_index] * (complex[pin_index] ? 2 : 1);
	  
	  // get waveform
	  StringS wave = "__RFNH_" + dig_pins[pin_index].GetName();
	  waveform[pin_index] = dynamic_cast<UTL_DSP_WAVEFORM*>(RFNHWM->FindWaveform(wave));
	  if (!waveform[pin_index])
	    {
	      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
	      return;
	    }
	  
	  
	}
            
      // digitizer measure
      double power = -1.0;
      if (RFNHSM->UseDigitizer())
	{
	  // utp averaging
	  if (RFNHAverageMode->GetCache(inst) == RF_AVERAGE_UTP || RFNHAverages->GetCache(inst) == 1)
	    {
	      // read data from digitizer
	      double data[size[pin_index]];
	      RFNHTimeDomainRead->Read(waveform[pin_index], slot, chan, 0, size[pin_index], data);
	      
	      
	      // calculate real/imag values
	      double real = 0.0, imag = 0.0;
	      if (complex[pin_index])
		RFNH_MATH::ComplexAverage(samples[pin_index], data, real, imag);
	      else
		RFNH_MATH::ComplexAverage(samples[pin_index], data, RFNHLOOffset->GetCache(inst), sample_rate[pin_index], real, imag);
	      
	      // convert to power and save it
	      power = 10.0 * log10(10.0 * (real * real + imag * imag) + 1e-21);
	    }
	  
	  // power averaging
	  else
	    power	= 10.0 * log10(RFNHFrequencyDomainRead->m_fft[port][bin[pin_index]] * 10.0 + 1e-21);
	}
      //BOB else      // detector measure
	//BOB Not sure if we support this:->   power	= (RFNHHW->GetPortModule(port)->ReadMonitor(RF_PORT_DETECTOR_5) - 0.6) * 40.0;
      
      // apply calfactors
      *i_value = power - (RFNHRFGain->GetCache(inst) + RFNHIFGain->GetCache(inst) /*BOB + RFNHIFResponse->GetCache(inst)*/ + RFNHMeasureLevelOffset->GetCache(inst));
      
    }
#endif
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFNH_PR_READ_IF_CALFACTORS::Get
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
IfResponse*/*double*/ UTL_RFNH_PR_READ_IF_CALFACTORS::Get(unsigned short slot, RF_PORT port, double RfFreq/*, double ifFreq*/)
{
#ifdef BOB_OBSOLETE //Replaced by James Code 04.28
//    printf("UTL_RFNH_PR_IF_CALFACTORS_READ_DATA::Get \n ");
    double factor;
    double ifFactor;

    IfResponse* calfactors;

    RFNH_RECV_IF_FILTER userRfFilter = (RFNHFilterFrequency->GetCache(port - 1) > 65e6) ? IF_LPF_200_MHZ : IF_LPF_65_MHZ;
    if( IF_LPF_200_MHZ == userRfFilter)
      calfactors = RECV_IO::GetIf200MHzResponsePointer(slot, port, RfFreq);
    else
      calfactors = RECV_IO::GetIf65MHzResponsePointer(slot, port, RfFreq);

 //   if( IF_LPF_200_MHZ == userRfFilter) printf(" RFNHFilterFrequency = %7.7f userRfFilter == IF_LPF_200_MHZ \n ", RFNHFilterFrequency->GetCache(port - 1) / 1e6);
 //   else printf(" RFNHFilterFrequency = %7.7f userRfFilter == IF_LPF_65_MHZ \n ", RFNHFilterFrequency->GetCache(port - 1) / 1e6);

//    int returnVal = calfactors->GetCalfactor(ifFreq, ifFactor);  // get the IF calfactor for the specific IF freq
//    printf(" calfactors->GetCalfactor returnVal = %d \n ", returnVal);
   //  double GetCalfactor(unsigned slot, unsigned port, double frequency, unsigned int key, int& statusCode);

    
    unsigned int IFKey = RECV_IO::MakeIfKey(port,RFNHRecvIFDsa->GetCache(port - 1));
//      printf(" IFKey = %lu \n", IFKey);
    double ifDSAFactor =RECV_IO::GetIfCalfactor(slot, port, IFKey);
//      printf(" ifDSAFactor = %7.7f \n",  ifDSAFactor);
    factor = 10.0 * log10(ifDSAFactor + 1e-19);
//      factor = ifDSAFactor + ifFactor;
//      printf(" factor = %7.7f (ifDSAFactor + ifFactor) \n" , factor, ifDSAFactor, ifFactor);

    return factor;
#endif

    double factor;
    double ifFactor;
		IfResponse* calfactors;
   
//    if(RfFreq<300e6)  // James's lower level code takes care of this.
//      {
//	calfactors = NULL;//0; 	//James: We don't have calfactors for the FM band. Usage in this  band is narrow bandwidth, should not require IF flatness correction.
//      }else
	{
	  
	  RFNH_RECV_IF_FILTER userRfFilter = (RFNHFilterFrequency->GetCache(port - 1) > 65e6) ? IF_LPF_200_MHZ : IF_LPF_65_MHZ;
	  if( IF_LPF_200_MHZ == userRfFilter)
	    calfactors = RECV_IO::GetIf200MHzResponsePointer(slot, port, RfFreq);
	  else
	    calfactors = RECV_IO::GetIf65MHzResponsePointer(slot, port, RfFreq);
	  
	  
	  //int returnVal = calfactors->GetCalfactor(ifFreq, ifFactor);  // get the IF calfactor for the specific IF freq
	  //factor = 10.0 * log10(ifFactor + 1e-19);
	}
    
    
    return calfactors;
    
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RFNH_PR_READ_IF_CALFACTORS::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RFNH_PR_READ_IF_CALFACTORS::Read(const utl_IPinML& pins, FloatM1D& results)
{
	// loop pins
	for (utl_IPinMLIter i_pin = pins.Begin(); !i_pin.End(); i_pin++)
	{
		// get pin info
        int	 	inst = (*i_pin).GetInstance();
		RF_PORT 	port = (RF_PORT)(inst+1);
		SITE site = (*i_pin).GetSite();
		unsigned short slot = (*i_pin).GetBoardSlot();

		// get calfactors info
		double rfFreq = RFNHMeasureFrequency->GetCache(inst);
		IfResponse* calfactors = Get(slot, port, rfFreq);
		double start = calfactors->GetFreqStart();
		double step = calfactors->GetFreqStep();
		double ifFactor;

		// loop frequencies
		for (short i = 0; i < RFNHReadCalFactors->m_frequencies.GetSize(); i++)
			if (RFNHReadCalFactors->m_bandwidths[site][i] == 0.0)
			{
				calfactors->GetCalfactor(RFNHReadCalFactors->m_frequencies[site][i], ifFactor);
				results[site][i] = 10.0 * log10(ifFactor + 1e-19);
			}
			else
			{
				double half_band = RFNHReadCalFactors->m_bandwidths[site][i] / 2.0;
				double f1 = (int)((RFNHReadCalFactors->m_frequencies[site][i] - half_band - start) / step + 0.5) * step + start;
				double f2 = (int)((RFNHReadCalFactors->m_frequencies[site][i] + half_band - start) / step + 0.5) * step + start;
				results[site][i] = 0;
				for (double f = f1 ; f <= f2 ; f+=step)
				{
					calfactors->GetCalfactor(f, ifFactor);
					results[site][i] += ifFactor;
				}
				results[site][i] += (10.0 * log10(results[site][i] / ((f2 - f1) / step + 1) + 1e-19));
			}
	}
}
