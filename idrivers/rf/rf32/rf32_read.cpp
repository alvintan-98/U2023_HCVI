//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf32_read.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2011-04-01 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include "rf32_properties.h"
#include "rf32_hardware.h"
#include "rf32_math.h"

// math library
#include "fftw/mathConstants.h"


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// hardware object pointer
extern RF32_HARDWARE* RF32HW;

// setup manager object pointer
extern UTL_RF_SETUP_MANAGER* RF32SM;

// waveform manager object pointer
extern UTL_WAVEFORM_MANAGER* RF32WM;

// generic DSP driver property manager object pointer
extern UTL_PROPERTY_MANAGER* RF32DSPPM;

// pointer to user cal object
extern RFUserCal * RFUserCalGlobal;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_ENVELOPE_POWER_READ::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_ENVELOPE_POWER_READ::Read(const utl_IPinML& pins, FloatM1D& value)
{
	// debug
	if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_ENVELOPE_POWER_READ::Read()");

	// get digitizer pins from setup manager and internal version
	unsigned short num_pins = pins.GetNumPins();
	PinML dig_pins = RF32SM->GetDIGPins();
	utl_IPinML dig_pins_int = UTL_GetInternalPinML(dig_pins);

	// wait for capture to finish
	BoolM1D timeout(dig_pins.GetNumPins());
	RF32DSPPM->GetProperty(UTL_DSP_PR_WAIT, dig_pins, timeout);
	if (timeout.AnyEqual(true))
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Capture not started or not done yet", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
		return;
	}

	// read accumulated power
	FloatM1D power(num_pins), power_sim(num_pins);
	RF32DSPPM->ReadProperty(UTL_DSP_PR_ENVELOPE_POWER, dig_pins, power, power_sim);

	// loop pins
	utl_IPinMLIter i_pin, i_dig_pin;
	utl_IRWFloatM1DIter i_value(value, i_pin);
	for (i_pin = pins.Begin(), i_dig_pin = dig_pins_int.Begin(); !i_pin.End(); i_pin++, i_dig_pin++)
	{
		// get pin info
		RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
		int instance = (*i_pin).GetInstance();
		SITE site = (*i_pin).GetSite();
		int pin_index = (*i_pin).GetPinIndex();
		RF_BRICK brick = RF32_BRICK_PORT(port);
		RF_MODULE module = RF32_PORT_MOD_PORT(port);

		// convert to dBm
		double power_raw = 10.0 * log10(power[site][pin_index] * 10.0 + 1e-21);

		//get s2p cal values
		double uCalOffset = 0.0;
		RFUserCal* uCal = RF32SetUserCal->getUserCal();
		if (uCal)
		{
			FloatS1D s21Pair = uCal->GetRIPair(site, pin_index, RF32MeasureFrequency->GetCache(instance), RF_S21);
			uCalOffset = 10.0 * log10(s21Pair[0] * s21Pair[0] + s21Pair[1] * s21Pair[1]);
		}

		// apply calfactors
		double if_response = (RF32FIRFilterCopy->GetCache(instance) ? 0.0 : RF32IFResponse->GetCache(instance));
		double power_cal = power_raw - (RF32RFGain->GetCache(instance) + RF32IFGain->GetCache(instance) + if_response + RF32MeasureLevelOffset->GetCache(instance) + uCalOffset);
		*i_value = power_cal;
		if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "  POWER: RAW=%f CAL=%f\n", power_raw, power_cal);
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_FREQUENCY_DOMAIN_READ::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_FREQUENCY_DOMAIN_READ::Read(const utl_IPinML& pins, FloatM2D& value)
{
	// debug
	if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_FREQUENCY_DOMAIN_READ::Read()");

	// get pin information
	unsigned short num_pins = pins.GetNumPins();
	PinML dig_pins = RF32SM->GetDIGPins();
	utl_IPinML dig_ipins = UTL_GetInternalPinML(dig_pins);

	// wait for capture to finish
	BoolM1D timeout(dig_pins.GetNumPins());
	RF32DSPPM->GetProperty(UTL_DSP_PR_WAIT, dig_pins, timeout);
	if (timeout.AnyEqual(true))
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Capture not started or not done yet", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
		return;
	}

	// initial parameters
	unsigned long data_size = value.GetSize(1);
	bool power_fft = (RF32FrequencyDomainReadData->m_fft_type != RF_FFT);
	bool calibrated = (RF32FrequencyDomainReadData->m_data_mode == RF_DATA_CALIBRATED);
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "BUFFER=%ld CALIBRATED=%c POWER=%c\n", data_size, calibrated ? 'T' : 'F', power_fft ? 'T' : 'F');

	// local storage for waveform (make sure pointer is NULL)
	UTL_DSP_WAVEFORM* waveform[num_pins];
	for (unsigned short pin_index = 0; pin_index < num_pins; pin_index++)
		waveform[pin_index] = NULL;

	// loop both rf and dig pins
	double	sample_rate[num_pins];
	bool ddc[num_pins], capt_ddc[num_pins], read_ddc[num_pins];
	unsigned int samples[num_pins];
	unsigned int loops[num_pins];
	unsigned int fd_size[num_pins];
	bool enable_fir[num_pins];
	RF32TimeDomainRead->_fir_filter.Resize(dig_pins.GetNumPins(), RF32_FILTER_SAMPLES);
	for (utl_IPinMLIter i_pin = pins.Begin(), i_dig_pin = dig_ipins.Begin(); !i_pin.End(); i_pin++, i_dig_pin++)
	{
		// get pin data
		RF_PORT port 	 = (RF_PORT)(*i_pin).GetBoardChannel();
		int		instance = (*i_pin).GetInstance();
		SITE site = (*i_pin).GetSite();
		unsigned short pin_index = (*i_pin).GetPinIndex();
		unsigned short dig = RF32HW->GetDIGIndexR(i_dig_pin->GetResource());

		// get info for each pin (no sites)
		if (!waveform[pin_index])
		{
			// get waveform
			StringS wave = "__RF32_" + dig_pins[pin_index].GetName();
			waveform[pin_index] = dynamic_cast<UTL_DSP_WAVEFORM*>(RF32WM->FindWaveform(wave));
			if (!waveform[pin_index])
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
				return;
			}

			// get data from cache and calculate array sizes
			sample_rate[pin_index] = RF32SampleRate->GetCache(instance);
			capt_ddc[pin_index] = RF32DownConversion->GetCache(instance);
			read_ddc[pin_index] = RF32DownConversionRead->GetCache(instance);
			ddc[pin_index] = capt_ddc[pin_index] || read_ddc[pin_index];
			samples[pin_index] = RF32Samples->GetCache(instance);
			loops[pin_index] = RF32Loops->GetCache(instance);
			enable_fir[pin_index] = (calibrated && !RF32HW->IsDIGHSB() && !RF32FIRFilterCopy->GetCache(instance) && !capt_ddc[pin_index]);
			bool utp = (RF32AverageMode->GetCache(instance) == RF_AVERAGE_UTP || RF32Averages->GetCache(instance) == 1);
			fd_size[pin_index] = RF32_MATH::FFTSize(samples[pin_index], ddc[pin_index], power_fft);
			if (RF32DebugActive) 
				RF32_DEBUG(RF_DEBUG_INFO, "INDEX=%d WAVE=%s RATE=%f COMPLEX=%c/%c SAMPLES=%ld LOOPS=%ld UTP=%c FFT=%ld FFT=%c\n", pin_index, (const char*)wave, sample_rate[pin_index], 
									 capt_ddc[pin_index] ? 'T' : 'F', read_ddc[pin_index] ? 'T' : 'F', samples[pin_index], loops[pin_index], utp ? 'T' : 'F', fd_size[pin_index], enable_fir[pin_index] ? 'T' : 'F');

			// utp averaging
			if (utp)
			{
				// read data from digitizer
				unsigned long td_size = samples[pin_index] * (ddc[pin_index] ? 2 : 1);
				unsigned long raw_size = td_size * loops[pin_index];
				m_td_data.Resize(1, raw_size);
				RF32TimeDomainRead->ReadRaw(dig_pins[pin_index], waveform[pin_index], 0, raw_size, m_td_data, -1, enable_fir[pin_index]);

				// get undersampling modulo (HSB only)
				unsigned long modulo = (RF32HW->IsDIGHSB() ? RF32_MATH::ResequencingModulo(sample_rate[pin_index], RF32ConverterRate->MaxConverterRate(), samples[pin_index], capt_ddc[pin_index]) : 1);

				// no loops
				if (loops[pin_index] == 1)
				{
					// resequence data if undersampling
					if (modulo > 1 && RF32HW->IsDIGHSB())
						RF32_MATH::ResequenceData(modulo, td_size, m_td_data);

					// apply hann window (if applicable)
					if (RF32SyncMode->GetCache() == RF_SYNC_MODE_ASYNCHRONOUS)
						RF32_MATH::ApplyHannWindow(td_size, ddc[pin_index], m_td_data);

					// perform fft
					if (data_size == fd_size[pin_index])
						value.SetValue(pin_index, RF32_MATH::FFT(power_fft, ddc[pin_index], m_td_data[0]));
					else if (data_size > fd_size[pin_index])
					{
						value[pin_index].Slice(0, fd_size[pin_index] - 1) = RF32_MATH::FFT(power_fft, ddc[pin_index], m_td_data[0]);
						value[pin_index].Slice(fd_size[pin_index], data_size - 1) = RF32InvalidMeasureValue->GetCache(instance);
					}
					else
					{
						UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Data container not large enough to hold FFT", UTL_VOID, NO_SITES, "User size", IntS(data_size), "Data size", IntS(fd_size[pin_index]),  
														__FILE__, __LINE__);
						return;
					}
					if (RF32DebugActive) 
						RF32_MATH::ArrayDump("FD:RAW", value[pin_index]);
				}

				// multiple loops
				else
				{
			// perform fft (on each slice)
			for (unsigned int loop = 0 ; loop < loops[pin_index] ; loop++)
			{
						// get time domain slice
						FloatM1D td_data_m1d = m_td_data[0].Slice(loop * td_size, (loop + 1) * td_size - 1);

						// resequence data if undersampling
						if (modulo > 1 && RF32HW->IsDIGHSB())
							RF32_MATH::ResequenceData(modulo, td_size, td_data_m1d);

						// apply hann window (if applicable)
						if (RF32SyncMode->GetCache() == RF_SYNC_MODE_ASYNCHRONOUS)
							RF32_MATH::ApplyHannWindow(td_size, ddc[pin_index], td_data_m1d);

						// perform fft
						value[pin_index].Slice(loop * fd_size[pin_index], (loop + 1) * fd_size[pin_index] - 1) = RF32_MATH::FFT(power_fft, ddc[pin_index], td_data_m1d);
					}
				}
			}

			// power averaging
			else
			{
				// copy fft to user space
				if (data_size == fd_size[pin_index])
					value.SetValue(pin_index, m_fd_data_m1d[pin_index]);
				else if (data_size > fd_size[pin_index])
				{
					value[pin_index].Slice(0, fd_size[pin_index] - 1) = m_fd_data_m1d[pin_index];
					value[pin_index].Slice(fd_size[pin_index], data_size-1) = RF32InvalidMeasureValue->GetCache(instance);
				}
				else
				{
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Data container not large enough to hold FFT", UTL_VOID, NO_SITES, "User size", IntS(data_size), "Data size", IntS(fd_size[pin_index]),  
													__FILE__, __LINE__);
					return;
				}
			}
		}

		// calibration
		if (RF32FrequencyDomainReadData->m_data_mode == RF_DATA_CALIBRATED)
		{
			// calculate cal factor to be applied to data
			double calfactor = pow(10.0, (RF32RFGain->GetCache(instance) + RF32IFGain->GetCache(instance)) / (power_fft ? 10.0 : 20.0)) * pow(10.0, RF32MeasureLevelOffset->GetCache(instance) / (power_fft ? 10.0 : 20.0));
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "PORT=%d CAL=%f\n", port, calfactor);

			// if real-time calibration (HB)
			if (!RF32HW->IsDIGHSB())
				value[site][pin_index] /= calfactor;

			// if no real-time calibration (HSB)
			else
			{
			// build filter
			double band = sample_rate[pin_index] / (double)samples[pin_index];
				double carrier = (ddc[pin_index] ? RF32Carrier->GetCache(instance) : 0.0);
			double* factors = new double[fd_size[pin_index]]; 

				// read calfactors
				int num_factors;
				double* p_factors = RF32ReadCalFactors->ReadIFFrequency(port, instance, -1, dig, &num_factors);
				if (p_factors)
				{
					// build frequency and factor lists
					double frequencies[num_factors];
					double ifffactors[num_factors];
					for (int i = 0 ; i < num_factors ; i++)
					{
						frequencies[i] = p_factors[i*3];
						ifffactors[i] = p_factors[i*3+1];
					}
					if (RF32DebugActive) 
						RF32_MATH::ArrayDump("  FREQUENCIES", num_factors, frequencies);
					if (RF32DebugActive) 
						RF32_MATH::ArrayDump("  FACTORS", num_factors, ifffactors);

					// for each bin
					for (unsigned long index = 0; index < fd_size[pin_index]; ++index)
			{
				// start with a nominal calfactor
				factors[index] = 1.0;

				// calculate frequency
				double frequency;
						if (!ddc[pin_index] && !power_fft)
					frequency = (double)(index / 2) * band; 
						else if (!ddc[pin_index] && power_fft)
					frequency = (double)index * band;
						else if (ddc[pin_index] && !power_fft)
					frequency = carrier + (index / 2 - ((index / 2) > (samples[pin_index] / 2) ? samples[pin_index] : 0)) * band;
						else if (ddc[pin_index] && power_fft)
					frequency = carrier + (index - (index > (samples[pin_index] / 2) ? samples[pin_index] : 0)) * band;

							// calculate factor by interpolation
							if (num_factors > 0 && frequency >= frequencies[0] && frequency <= frequencies[num_factors-1])
				{
								unsigned short n;
								for (n = 0 ; n < num_factors ; n++)
									if (frequencies[n] >= frequency)
										break;
								if (n == 0)
									n++;
								double factor1 = factors[index] / pow(10.0, ifffactors[n-1] / (power_fft ? 10.0 : 20.0));
								double factor2 = factors[index] / pow(10.0, ifffactors[n] / (power_fft ? 10.0 : 20.0));
								factors[index] = factor1 + (factor2 - factor1) / (frequencies[n] - frequencies[n-1]) * (frequency - frequencies[n-1]);
							}
					}

						// adjust if down conversion
					if (ddc[pin_index] && RF32DigIFFrequency->GetCache(instance) != 0.0)
						ArrayShift(samples[pin_index], -(signed int)(fabs(RF32DigIFFrequency->GetCache(instance)) / band), factors, factors);
			if (RF32DebugActive) RF32_MATH::ArrayDump("FILTER", fd_size[pin_index], factors);

					// get native pointer to frequency domain data
					double* p_fd = RF32_MATH::S1DRef(value[site][pin_index]);

			// for all slices
			for (unsigned int loop = 0 ; loop < loops[pin_index] ; loop++)
			{
				// apply calfactor on each bin
						for (unsigned int bin = 0; bin < fd_size[pin_index]; ++bin)
							p_fd[bin] *= factors[bin] / calfactor;
						if (RF32DebugActive) RF32_MATH::ArrayDump("FD:CAL", fd_size[pin_index], p_fd);

				// advance pointer
				if (loop < (loops[pin_index] - 1))
							p_fd += fd_size[pin_index];
			}

				} // end if (p_factors)

			// delete factors array
				delete[] factors;

			} // end else
		} // end if RF_DATA_CALIBRATED
	} // end pin loop

	// post processing for log versions
	if (RF32FrequencyDomainReadData->m_fft_type == RF_LOG_DBM || RF32FrequencyDomainReadData->m_fft_type == RF_LOG_DBC)
	{
		value = UTL_MATH::Log(value * 10.0 + 1e-21) * 10.0;
		if (RF32FrequencyDomainReadData->m_fft_type == RF_LOG_DBC)
		{
			for (short i = 0; i < num_pins; ++i)
			{
				ProfilerContext	pc( "NoTest" );

				value.SetValue(i, value[i] - UTL_MATH::Max(value[i]));
			}
		}
		if (RF32DebugActive) RF32_MATH::ArrayDump("FD:LOG", value);
		}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_MEASURE_READ::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_MEASURE_READ::Read(const utl_IPinML& pins, FloatM1D& value)
{
    // debug
	if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_MEASURE_READ::Read()");

	// get digitizer pins
	unsigned short num_pins = pins.GetNumPins();
    PinML dig_pins = RF32SM->GetDIGPins();
    utl_IPinML dig_pins_int = UTL_GetInternalPinML(dig_pins);

#if 0


	int idx = 0;
    for ( utl_IPinMLIter 	ipinsIter 	= dig_pins_int.Begin(); ! ipinsIter.End(); ipinsIter++, idx++ )
	{
		int 	slot 		= (*ipinsIter).GetBoardSlot();
		int 	channel		= (*ipinsIter).GetBoardChannel();

		const char *name = dig_pins[idx].GetName();

		if ( idx < 1 ) 
		{
			printf ( "\t  $$$$$$$$$   UTL_RF32_PR_MEASURE_READ::Read : slot = %4d   channel = %4d  ==>> name %s\n", slot, channel, name );
		}
		else
		{
			printf ( "\t              UTL_RF32_PR_MEASURE_READ::Read : slot = %4d   channel = %4d  ==>> name %s\n", slot, channel, name );
		}
	}


#endif

		// wait for capture to finish
		BoolM1D timeout(dig_pins.GetNumPins());
		RF32DSPPM->GetProperty(UTL_DSP_PR_WAIT, dig_pins, timeout);
		if (timeout.AnyEqual(true))
		{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Capture timed out", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
			return;
		}

    // storage for pin based data
    UTL_DSP_WAVEFORM* waveform[num_pins];
	for (unsigned short pin_index = 0; pin_index < num_pins; pin_index++)
        waveform[pin_index] = NULL;
    double sample_rate[num_pins];
	unsigned long samples[num_pins], bin[num_pins];
	bool utp[num_pins], capt_ddc[num_pins], read_ddc[num_pins];

	// loop pins
	utl_IPinMLIter i_pin, i_dig_pin;
	utl_IRWFloatM1DIter i_value(value, i_pin);
	for (i_pin = pins.Begin(), i_dig_pin = dig_pins_int.Begin(); !i_pin.End(); i_pin++, i_dig_pin++)
	{
		// get pin info
		RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
		int instance = (*i_pin).GetInstance();
		SITE site = (*i_pin).GetSite();
		int pin_index = (*i_pin).GetPinIndex();
		RF_BRICK brick = RF32_BRICK_PORT(port);
		RF_MODULE module = RF32_PORT_MOD_PORT(port);
		unsigned short dig = RF32HW->GetDIGIndexR(i_dig_pin->GetResource());

		// power in dBm
		double power = 0.0;

		// use detector
		if (RF32SM->UseLogAmp())
		{
			// calculating power(dBm) = DetectorSlope x DetectorVoltage + DetectorOffset
            RF32HW->EnableSBCClock();
			double volts = RF32HW->GetPortModule(port)->ReadMonitor(RF_PORT_DETECTOR_5);
			RF32HW->DisableSBCClock();
			double powerRaw = (volts - 0.6) * (-40.0); // dBm
			double slope = RF32IFDetSlope->GetCache(instance);
			double offset = RF32IFDetOffset->GetCache(instance);
            power  = slope * powerRaw + offset; 
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "DETECTOR: RAW=%fV/%fdBm * SLOPE=%f + OFFSET=%f = PWR=%f\n", volts, powerRaw, slope, offset, power);
		}

		// use digitizer
		else
		{
			// process waveform
			if (!waveform[pin_index])
			{
				// get waveform
				StringS wave = "__RF32_" + dig_pins[pin_index].GetName();
				waveform[pin_index] = dynamic_cast<UTL_DSP_WAVEFORM*>(RF32WM->FindWaveform(wave));
				if (!waveform[pin_index])
				{
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
					return;
				}

				// get data from cache
				unsigned short read_dec = RF32DecimationRatioRead->GetCache(instance);
				capt_ddc[pin_index] = RF32DownConversion->GetCache(instance);
				read_ddc[pin_index] = RF32DownConversionRead->GetCache(instance);
				samples[pin_index] = RF32Samples->GetCache(instance);
				sample_rate[pin_index] = RF32SampleRate->GetCache(instance);
				utp[pin_index] = (RF32AverageMode->GetCache(instance) == RF_AVERAGE_UTP || RF32Averages->GetCache(instance) == 1);
                bin[pin_index] = RF32Bin->GetCache(instance);
				if (RF32DebugActive)
					RF32_DEBUG(RF_DEBUG_INFO, "DIGITIZER: SAMPLES=%ld RATE=%f UTP=%ld BIN=%ld DDC=%c/%c DEC=%d\n", samples[pin_index], sample_rate[pin_index], utp[pin_index], bin[pin_index],
										 capt_ddc[pin_index] ? 'T' : 'F', read_ddc[pin_index] ? 'T' : 'F', read_dec);

				// utp averaging
				if (utp[pin_index])
				{
					// read raw data
					unsigned int raw_size = samples[pin_index] * (capt_ddc[pin_index] || read_ddc[pin_index]? 2 : 1);
					m_td_data.Resize(1, raw_size);
					RF32TimeDomainRead->ReadRaw(dig_pins[pin_index], waveform[pin_index], 0, raw_size, m_td_data);

					// resequence data if undersampling
					unsigned int modulo = RF32_MATH::ResequencingModulo(sample_rate[pin_index], RF32ConverterRate->MaxConverterRate(), samples[pin_index], capt_ddc[pin_index]);
					if (modulo > 1 && RF32HW->IsDIGHSB())
						RF32_MATH::ResequenceData(modulo, raw_size, m_td_data);
				}
			}

			// utp averaging power calculation
			if (utp[pin_index])
			{
				// get native pointer to time domain data
				double* p_td = RF32_MATH::S1DRef(m_td_data[site][0]);

				// calculate power
                double real = 0.0, imag = 0.0;
				if (capt_ddc[pin_index] || read_ddc[pin_index])
					RF32_MATH::ComplexAverage(samples[pin_index], p_td, real, imag);
                else
					RF32_MATH::DFT(samples[pin_index], p_td, RF32LOOffset->GetCache(instance), sample_rate[pin_index], real, imag);
                power = (real * real + imag * imag);
            }

			// power averaging
			else
                power = RF32FrequencyDomainRead->m_fd_data_m1d[pin_index][site][bin[pin_index]];

            // convert to dBm
            power = 10.0 * log10(power * 10.0 + 1e-21);
        } // else using digitizer

		// get calibration factors
		double rf_gain = RF32RFGain->GetCache(instance);
		double if_gain = RF32IFGain->GetCache(instance);
		double if_response = (RF32SM->UseDigitizer() && !RF32HW->IsDIGHSB() && RF32FIRFilterCopy->GetCache(instance) ? 0.0 : RF32IFResponse->GetCache(instance));
		double level_offset = RF32MeasureLevelOffset->GetCache(instance);
		double user_offset = 0.0;
		RFUserCal* user_cal = RF32SetUserCal->getUserCal();
		if (user_cal)
		{
			FloatS1D s21 = user_cal->GetRIPair(site, pin_index, RF32MeasureFrequency->GetCache(instance), RF_S21);
			user_offset = 10.0 * log10(s21[0] * s21[0] + s21[1] * s21[1]);
		}

		// apply calibration factors
		*i_value = power - (rf_gain + if_gain + if_response + level_offset + user_offset);
		if (RF32DebugActive)
		{
			RF32_DEBUG(RF_DEBUG_INFO, "CALFACTORS: RF=%f IF=%f IFF=%f LEVEL OFFSET=%f USER OFFSET=%f\n", rf_gain, if_gain, if_response, level_offset, user_offset);
			RF32_DEBUG(RF_DEBUG_INFO, "POWER: RAW=%f CAL=%f\n", power, *i_value);
		}
    } // for( i_pin = pins.Begin()...
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_NOISE_MEASURE_READ::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_NOISE_MEASURE_READ::Read (const utl_IPinML& pins, FloatM2D& value) 
{
	// debug
	if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_NOISE_MEASURE_READ::Read()");

	// get # of pins
	unsigned short num_pins = pins.GetNumPins();

	// get digitizer pins from setup manager and internal version
	PinML dig_pins = RF32SM->GetDIGPins();
	utl_IPinML dig_pins_int = UTL_GetInternalPinML(dig_pins);

	// wait for capture to finish
	BoolM1D timeout(dig_pins.GetNumPins());
	RF32DSPPM->GetProperty(UTL_DSP_PR_WAIT, dig_pins, timeout);
	if (timeout.AnyEqual(true))
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Capture not started or not done yet", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
		return;
	}

	// get secondary internal pins
	utl_IPinML secondary_pins = UTL_GetInternalPinML(RF32NoiseMeasureSetup->m_pins);

	// debug
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "PINS=%d BUFFER=%d/%d/%d DIG=", num_pins, value.GetSize(0), value.GetSize(1), value.GetSize(2));
	if (RF32DebugActive) dig_pins.Print();

	// waveform (make sure pointer is NULL)
	UTL_DSP_WAVEFORM* waveform[num_pins];
	for (unsigned short pin_index = 0 ; pin_index < num_pins ; pin_index++)
		waveform[pin_index] = NULL;

	// local storage per pin
	unsigned int averages[num_pins];
	unsigned int loops[num_pins];
	unsigned int td_size[num_pins];
	unsigned int raw_size[num_pins];
	FloatM1D power_average[2];
	power_average[0].Resize(num_pins);
	power_average[1].Resize(num_pins);
	FloatM1D noise_floor_sigma[2];
	noise_floor_sigma[0].Resize(num_pins);
	noise_floor_sigma[1].Resize(num_pins);

	// loop pins
	utl_IPinMLIter i_pin, i_src_pin, i_dig_pin;
	for (utl_IPinMLIter i_pin = pins.Begin(), i_src_pin = secondary_pins.Begin(), i_dig_pin = dig_pins_int.Begin() ; !i_pin.End(); i_pin++, i_src_pin++, i_dig_pin++)
	{
			// get pin info
		RF_PORT port 	 	 = (RF_PORT) (*i_pin).GetBoardChannel();
		RF_PORT src_port 	 = (RF_PORT)(*i_src_pin).GetBoardChannel();
		int		instance 	 = (*i_pin).GetInstance();
		int		src_instance = (*i_src_pin).GetInstance();
		SITE site = (*i_pin).GetSite();
		int pin_index = (*i_pin).GetPinIndex();
		unsigned short dig = RF32HW->GetDIGIndexR(i_dig_pin->GetResource());

		// get info for each pin (no sites)
		if (!waveform[pin_index])
		{
			// get waveform
			StringS wave = "__RF32_" + dig_pins[pin_index].GetName();
			waveform[pin_index] = dynamic_cast<UTL_DSP_WAVEFORM*>(RF32WM->FindWaveform(wave));
			if (!waveform[pin_index])
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
				return;
			}

			// get data from cache
			averages[pin_index] = RF32Averages->GetCache(instance);
			loops[pin_index] = RF32Loops->GetCache(instance);

			// calculate actual size (could depend on user settings)
			raw_size[pin_index] = RF32_NOISE_SAMPLES * loops[pin_index];
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "INDEX=%d WAVE=%s AVERAGES=%d LOOPS=%d SIZE=%d\n", pin_index, (const char*)wave, averages[pin_index], loops[pin_index], raw_size[pin_index]);

			// read data from digitizer if utp averaging
			m_td_data.Resize(1, raw_size[pin_index]);
			RF32TimeDomainRead->ReadRaw(dig_pins[pin_index], waveform[pin_index], 0, raw_size[pin_index], m_td_data);

			// calculate average noise power for hot (only for Y Fdut) and cold (for both)
			for (unsigned short loop = 0 ; loop < (RF32MeasureStart->m_task == UTL_RF_NOISE_TERMINATION_MEASURE_SETUP_TASK ? 1 : 2) ; ++loop)
			{
				power_average[loop].SetValue(pin_index, RF32_MATH::PowerAverage(m_td_data[pin_index], averages[pin_index], loop));
				if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "LOOP=%d INDEX=%d PWR AVG=%15.12ff\n", (int)loop, pin_index, (double)power_average[loop][SITE_1][pin_index]);
			}
		}

		// get dut gain (power ratio)
		double Gdut = RF32DUTGain->GetCache(instance);
		if (Gdut != RF32_NO_FLOAT)
			Gdut = pow(10.0, Gdut / 10.0);

		// get measure cal factors
		double frequency = RF32MeasureFrequency->GetCache(instance);
		double* msr_cf = RF32ReadCalFactors->Get(RF32_NOISE_MEASURE, port, dig-1, 0, 0, 0, 0, 0, 0, frequency, false);

		// define factors
		double Fdut = 1.0, NFdut = 0.0;
		if (msr_cf)
		{
			// debug
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "CALFACTOR MSR(%d,%d,%f)=%e/%e/%f/%f\n", port, dig, frequency, msr_cf[0], msr_cf[1], msr_cf[2], msr_cf[3]);

			// get receiver's gain bandwidth calfactor
			double kBG = msr_cf[1];

			// get receiver's noise figure calfactor
			double NFsys = msr_cf[3];
			double Fsys = pow(10.0, NFsys / 10.0);

			// get the user's loadboard measure network and convert to linear (from measure level offset)
			double Glb_msr = pow(10.0, RF32MeasureLevelOffset->GetCache(instance) / 10.0);

			// calculate adjusted noise figure
			double F = Fsys / Glb_msr;

			// apply s2p cal values
			double userOffset = 1.0;
			RFUserCal* uCal = RF32SetUserCal->getUserCal();
			if (uCal) 
			{
				double s21real = uCal->GetReal(site, pin_index, frequency, RF_S21);
				double s21imag = uCal->GetImaginary(site, pin_index, frequency, RF_S21);
				userOffset = s21real * s21real + s21imag * s21imag;
				if (userOffset == 0.0) 
				userOffset = 1.0;
			}
			F = F / userOffset;

			// calculate Fdut for termination mode (dut gain is given)
			if (RF32MeasureStart->m_task == UTL_RF_NOISE_TERMINATION_MEASURE_SETUP_TASK)
			{
				// get cold measurement 
				double Ndut_c = power_average[0][site][pin_index];

				// get cold calfactor
				double Nc = msr_cf[0];

				// calculate the ENR of the terminated DUT
				double ENRdut = (Ndut_c / Nc - 1.0) * F;

				// calculates the noise factor
				Fdut = (ENRdut + 1.0) / Gdut;
                if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "Gdut=%f,\tFdut=%f,\tNdut_c= %e, \n", log10(Gdut) * 10.0,Fdut ,Ndut_c);
			}

			// calculate dut gain and Fdut for y Fdut mode
			else
			{
				// get sorce cal factors
				double* src_cf = RF32ReadCalFactors->Get(RF32_NOISE_SOURCE, src_port, 0, 0, 0, 0, 0, 0, 0, frequency, false);
				if (src_cf)
				{
					// debug
					if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "CALFACTOR SRC(%d,%f) %f/%f/%f\n", src_port, frequency, src_cf[0], src_cf[1], src_cf[2]);

					// get cold and hot measurements
					double Ndut_c = power_average[1][site][pin_index];
					double Ndut_h = power_average[0][site][pin_index];

					// get the user's loadboard source network and convert to linear (from measure level offset)
					double Glb_src = pow(10.0, RF32SourceLevelOffset->GetCache(instance) / 10.0);

					// read ENR calfactor (in dB), convert it to linear and apply loadboard source network gain
					double ENR = pow(10.0, src_cf[0] / 10.0) * Glb_src;

					// calculate the nh-nc term
					double Nh_Nc  = 290.0 * kBG * ENR;

					// calculate dut gain (in power ratio units) and cache it (if applicable)
					if (Gdut == RF32_NO_FLOAT)
						Gdut = (Ndut_h - Ndut_c) / Nh_Nc;

					// calculate noise Fdut
					double Ydut = Ndut_h / Ndut_c;
					double Fsys_total = ENR / (Ydut - 1.0);
					Fdut = Fsys_total -  (F - 1.0) / Gdut;

					// special case for pasive networks
					if (Gdut < 1.0 && Fdut < 1.0)
					{
						Fdut = Fsys_total / Fsys;
						Gdut = 1.0 / Fdut;
					}
					if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "Ydut=%f Fsystotal=%f Gdut=%f, kBG=%e, Nh-Nc=%e, Fdut=%f,\tNdut_h = %e \tNdut_c= %e, \n", Ydut, Fsys_total, log10(Gdut) * 10.0, msr_cf[1], Nh_Nc, Fdut,Ndut_h,Ndut_c);
				}
			}

			// calculate noise figure
			NFdut = 10.0 * log10(Fdut);
		}

		// save noise Fdut
		value[site][pin_index][0] = Fdut;

		// calculate noise figure
		value[site][pin_index][1] = NFdut;

		// return dut gain as dB
		value[site][pin_index][2] = log10(Gdut) * 10.0;
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_TIME_DOMAIN_READ::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_TIME_DOMAIN_READ::Read (const utl_IPinML& pins, FloatM2D& value) 
{
	// debug
	if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_TIME_DOMAIN_READ::Read(%ld)",value.GetSize(1));

	// pin information
	unsigned short num_pins = pins.GetNumPins();
	PinML dig_pins = RF32SM->GetDIGPins();
	utl_IPinML dig_pins_int = UTL_GetInternalPinML(dig_pins);

	// wait for capture to finish
	BoolM1D timeout(dig_pins.GetNumPins());
	RF32DSPPM->GetProperty(UTL_DSP_PR_WAIT, dig_pins, timeout);
	if (timeout.AnyEqual(true))
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Capture not started or not done yet", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
		return;
	}

	// calibrated data requested 
	bool calibrated = (RF32TimeDomainReadData->m_data_mode == RF_DATA_CALIBRATED);

	// loop pins
	UTL_DSP_WAVEFORM* waveform[num_pins];
	for (unsigned short pin_index = 0 ; pin_index < num_pins ; pin_index++)
		waveform[pin_index] = NULL;
	double sample_rate[num_pins];
	bool capt_ddc[num_pins], read_ddc[num_pins];
	unsigned int samples[num_pins];
	unsigned int loops[num_pins];
	unsigned int td_size = 0;
	bool enable_fir[num_pins];
	RF32TimeDomainRead->_fir_filter.Resize(dig_pins.GetNumPins(), RF32_FILTER_SAMPLES);
	for (utl_IPinMLIter i_pin = pins.Begin(), i_dig_pin = dig_pins_int.Begin() ; !i_pin.End(); i_pin++, i_dig_pin++)
	{
			// get pin info
		RF_PORT port 	 = (RF_PORT)(*i_pin).GetBoardChannel();
		int		instance = (*i_pin).GetInstance();
		SITE site = (*i_pin).GetSite();
		int pin_index = (*i_pin).GetPinIndex();
		unsigned short dig = RF32HW->GetDIGIndexR(i_dig_pin->GetResource());

		// get info for each pin (no sites)
		if (!waveform[pin_index])
		{
			// get waveform
			StringS wave = "__RF32_" + dig_pins[pin_index].GetName();
			waveform[pin_index] = dynamic_cast<UTL_DSP_WAVEFORM*>(RF32WM->FindWaveform(wave));
			if (!waveform[pin_index])
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
				return;
			}

			// get data from cache
			sample_rate[pin_index] = RF32SampleRate->GetCache(instance);
			capt_ddc[pin_index] = RF32DownConversion->GetCache(instance);
			read_ddc[pin_index] = RF32DownConversionRead->GetCache(instance);
			samples[pin_index] = RF32Samples->GetCache(instance);
			loops[pin_index] = RF32Loops->GetCache(instance);
			enable_fir[pin_index] = (calibrated && !RF32HW->IsDIGHSB() && !RF32FIRFilterCopy->GetCache(instance) && !capt_ddc[pin_index]);
			unsigned int modulo = RF32_MATH::ResequencingModulo(sample_rate[pin_index], RF32ConverterRate->MaxConverterRate(), samples[pin_index], capt_ddc[pin_index]);
			if (RF32DebugActive) 
				RF32_DEBUG(RF_DEBUG_INFO, "SAMPLES=%ld RATE=%f COMPLEX=%c/%c RATIO=%d LOOPS=%ld MODULO=%d FIR=%c\n", samples[pin_index], sample_rate[pin_index], capt_ddc[pin_index] ? 'T' : 'F', 
									 read_ddc[pin_index] ? 'T' : 'F', RF32DecimationRatioRead->GetCache(instance), loops[pin_index], modulo, enable_fir[pin_index] ? 'T' : 'F');

			// read raw data from digitizer
			UnsignedM offset(0);
			td_size = samples[pin_index] * (capt_ddc[pin_index] || read_ddc[pin_index] ? 2 : 1);
			unsigned int raw_size = td_size * loops[pin_index];
			if (RF32TimeDomainReadData->m_samples > 0)
			{
				td_size = RF32TimeDomainReadData->m_samples * (capt_ddc[pin_index] || read_ddc[pin_index] ? 2 : 1);
				raw_size = td_size;
				offset = RF32TimeDomainReadData->m_offset * (capt_ddc[pin_index] || read_ddc[pin_index] ? 2 : 1);
			}
			ReadRaw(dig_pins[pin_index], waveform[pin_index], offset, raw_size, value, num_pins == 1 ? -1 : pin_index, enable_fir[pin_index]);

			// resequence data (only HSB and if undersampling and single capture)
			if (modulo > 1 && RF32HW->IsDIGHSB() && td_size == samples[pin_index])
				RF32_MATH::ResequenceData(modulo, td_size, value, pin_index);
		}

		// calibration
		if (calibrated && loops[pin_index] == 1)
		{
			// get native pointer to time domain data array (user value)
			double* p_td = RF32_MATH::S1DRef(value[site][pin_index]);

			// if no real-time calibration (HSB only)
			if (RF32HW->IsDIGHSB())
			{
				BuildFIRFilter(i_pin, dig, sample_rate[pin_index]);
				double* p_fir = RF32_MATH::S1DRef(_fir_filter[site][pin_index]);
				if (!capt_ddc[pin_index])
					FirResponse (td_size, RF32_FILTER_SAMPLES, p_fir, p_td, p_td);
				else
					cFirResponse (td_size, RF32_FILTER_SAMPLES, p_fir, p_td, p_td);
			}

			// apply calfactors
			double rf_gain = RF32RFGain->GetCache(instance);
			double if_gain = RF32IFGain->GetCache(instance);
			double level_offset = RF32MeasureLevelOffset->GetCache(instance);
			double calfactor = pow(10.0, (rf_gain + if_gain + level_offset) / 20.0);
				for (unsigned int i = 0 ; i < td_size ; ++i)
				p_td[i] /= calfactor;
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "CALFACTOR=%f (RF GAIN=%f IF GAIN=%f LEVEL OFFSET=%f)\n", calfactor, rf_gain, if_gain, level_offset);
			if (RF32DebugActive) RF32_MATH::ArrayDump("TD:CAL", td_size, p_td);
		}
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_USER_MEASURE_READ::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_USER_MEASURE_READ::Read (const utl_IPinML& pins, FloatM2D& value) 
{
	// debug
	if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_USER_MEASURE_READ::Read()");

	// get # of pins
	unsigned short num_pins = pins.GetNumPins();

	// get internal digitizer pins
	PinML dig_pins = RF32SM->GetDIGPins();
	utl_IPinML dig_ipins = UTL_GetInternalPinML(dig_pins);

	// wait for capture to finish
	BoolM1D timeout(dig_pins.GetNumPins());
	RF32DSPPM->GetProperty(UTL_DSP_PR_WAIT, dig_pins, timeout);
	if (timeout.AnyEqual(true))
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Capture not started or not done yet", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
		return;
	}

	// temporary storage
	UTL_DSP_WAVEFORM* waveform[num_pins];
	for (unsigned short pin_index = 0 ; pin_index < num_pins ; pin_index++)
		waveform[pin_index] = NULL;
	double sample_rate[num_pins];
	bool ddc[num_pins], capt_ddc[num_pins], read_ddc[num_pins];
	unsigned int samples[num_pins];
	double dig_lo_frequency[num_pins];

	// resize FIR filter internal storage
	RF32TimeDomainRead->_fir_filter.Resize(dig_pins.GetNumPins(), RF32_FILTER_SAMPLES);

	// loop both rf and dig pins
	for (utl_IPinMLIter i_pin = pins.Begin(), i_dig_pin = dig_ipins.Begin() ; !i_pin.End(); i_pin++, i_dig_pin++)
	{
		// get pin data
		RF_PORT port 	 = (RF_PORT)(*i_pin).GetBoardChannel();
		int		instance = (*i_pin).GetInstance();
		SITE site = (*i_pin).GetSite();
		unsigned short pin_index = (*i_pin).GetPinIndex();
		unsigned short dig = RF32HW->GetDIGIndexR(i_dig_pin->GetResource());

		// get info for each pin (no sites)
		if (!waveform[pin_index])
		{
			// get waveform
			StringS wave = "__RF32_" + dig_pins[pin_index].GetName();
			waveform[pin_index] = dynamic_cast<UTL_DSP_WAVEFORM*>(RF32WM->FindWaveform(wave));
			if (!waveform[pin_index])
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
				return;
			}

			// get data from cache
			sample_rate[pin_index] = RF32SampleRate->GetCache(instance);
			ddc[pin_index] = RF32DownConversion->GetCache(instance);
			samples[pin_index] = RF32Samples->GetCache(instance);
			bool utp = (RF32AverageMode->GetCache(instance) == RF_AVERAGE_UTP || RF32Averages->GetCache(instance) == 1);
			dig_lo_frequency[pin_index] = RF32DigLOFrequency->GetCache(instance);
			capt_ddc[pin_index] = RF32DownConversion->GetCache(instance);
			read_ddc[pin_index] = RF32DownConversionRead->GetCache(instance);
			ddc[pin_index] = capt_ddc[pin_index] || read_ddc[pin_index];
			unsigned int fd_size  = RF32_MATH::FFTSize(samples[pin_index], ddc[pin_index], true);
			unsigned int modulo = RF32_MATH::ResequencingModulo(sample_rate[pin_index], RF32ConverterRate->MaxConverterRate(), samples[pin_index], ddc[pin_index]);
			if (RF32DebugActive) 
				RF32_DEBUG(RF_DEBUG_INFO, "INDEX=%d WAVE=%s RATE=%f COMPLEX=%c/%c SAMPLES=%ld UTP=%c FFT=%ld MODULO=%d\n", pin_index, (const char*)wave, sample_rate[pin_index], capt_ddc[pin_index], 
									 read_ddc[pin_index], samples[pin_index], utp ? 'T' : 'F', fd_size, modulo);

			// if utp averaging
			if (utp)
			{
				// check if FIR filter should be enabled
				bool enable_fir = !RF32HW->IsDIGHSB() && !RF32FIRFilterCopy->GetCache(instance) && !capt_ddc[pin_index] && !(RF32NominalCalFactor->GetCache() & RF_NOMINAL_CAL_FACTOR_ALL_MSR);

				// read data from digitizer 
				unsigned long raw_size = samples[pin_index] * (ddc[pin_index] ? 2 : 1);
				m_td_data.Resize(1, raw_size);
				RF32TimeDomainRead->ReadRaw(dig_pins[pin_index], waveform[pin_index], 0, raw_size, m_td_data, -1, enable_fir);

				// resequence data if undersampling
				if (modulo > 1 && RF32HW->IsDIGHSB())
					RF32_MATH::ResequenceData(modulo, raw_size, m_td_data);

			//s2p user cal factors
			double userCal = 1.0; 
			RFUserCal* uCal = RF32SetUserCal->getUserCal();
			if (uCal) 
			{
				double frequency = RF32MeasureFrequency->GetCache(instance);
				//RF32MeasureFrequency->GetCache(instance);
				double s21real = uCal->GetReal(site, pin_index, frequency, RF_S21);
				double s21imag = uCal->GetImaginary(site, pin_index, frequency, RF_S21);
		
				userCal = s21real * s21real + s21imag * s21imag;

				//we gonna multiply this factor into the total offset
				//if we can't retrieve the ucal factors and userCal =0, make it 1
				// Factor * 1 = Factor (therefore unchanged)
				if (userCal == 0) 
				{
					userCal = 1.0;
				}
			}

				// apply hann window (if applicable)
				if (RF32SyncMode->GetCache() == RF_SYNC_MODE_ASYNCHRONOUS)
					RF32_MATH::ApplyHannWindow(raw_size, ddc[pin_index], m_td_data);

				// perform a power fft (using internal storage)
				RF32FrequencyDomainRead->m_fd_data_m1d[pin_index].Resize(fd_size);
				RF32FrequencyDomainRead->m_fd_data_m1d[pin_index] = RF32_MATH::FFT(true, ddc[pin_index], m_td_data[0]);
			}
		}

		// determine ADC
		bool dig_hi_adc = RF32ConverterRate->GetCache(instance) > 250e6;

		// calculate cal factor to be applied to data
		double calfactor = pow(10.0, (RF32RFGain->GetCache(instance) + RF32IFGain->GetCache(instance)) / 10.0) * pow(10.0, RF32MeasureLevelOffset->GetCache(instance) / 10.0);

		// get native pointer to frequency domain data
		double* p_fd = RF32_MATH::S1DRef(RF32FrequencyDomainRead->m_fd_data_m1d[pin_index][site]);

		// loop user frequencies
		for (unsigned int index = 0 ; index < RF32UserMeasureReadData->m_frequencies.GetSize() ; index++)
	    {
			// get frequency and bandwidth
			double frequency = RF32UserMeasureReadData->m_frequencies[index];
			double bandwidth = (RF32UserMeasureReadData->m_bandwidths == UTL_VOID ? 0.0 : RF32UserMeasureReadData->m_bandwidths[index]);

			// calculate bin start and stop
			signed int bin_start = RF32_MATH::Bin(samples[pin_index], sample_rate[pin_index], frequency - bandwidth / 2.0, dig_lo_frequency[pin_index]);
			signed int bin_stop = RF32_MATH::Bin(samples[pin_index], sample_rate[pin_index], frequency + bandwidth / 2.0, dig_lo_frequency[pin_index]);

			// apply calfactors over bandwidth
			double power = 0.0;
			for (signed int bin = bin_start ; bin <= bin_stop ; ++bin)
			{
				double if_response = 1.0;
				if (RF32HW->IsDIGHSB())
				{
					double factor = 0.0;
					double* p_factor = RF32ReadCalFactors->ReadIFFrequency(port, instance, frequency, dig);
					if (p_factor)
						factor = p_factor[0];
					if_response = pow(10.0, factor / 10.0);
				}
					power += p_fd[bin] * if_response / calfactor;
				if (RF32DebugActive) 
					RF32_DEBUG(RF_DEBUG_INFO, "BIN=%ld IFF=%f RAW=%f CAL=%f\n", bin, if_response, p_fd[bin], power);
			}

			// convert to dBm adding to result array
			value[site][pin_index][index] = 10.0 * log10(power * 10.0 + 1e-21);
			if (RF32DebugActive) 
				RF32_DEBUG(RF_DEBUG_INFO, "FREQ=%f CAL=%f\n", frequency, value[site][pin_index][index]);
		}
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_VECTOR_1PORT_MEASURE_READ::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_VECTOR_1PORT_MEASURE_READ::Read (const utl_IPinML& pins, FloatM2D& value) 
{
	// debug
	if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_VECTOR_1PORT_MEASURE_READ::Read()");

	// get # pins
	unsigned short num_pins = pins.GetNumPins();

	// get internal digitizer pins
	PinML dig_pins = RF32SM->GetDIGPins();
	utl_IPinML dig_ipins = UTL_GetInternalPinML(dig_pins);

	// wait for capture to finish
	BoolM1D timeout(dig_pins.GetNumPins());
	RF32DSPPM->GetProperty(UTL_DSP_PR_WAIT, dig_pins, timeout);
	if (timeout.AnyEqual(true))
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Capture not started or not done yet", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
		return;
	}

	// get # frequencies
	unsigned int frequencies = RF32VectorMeasureReadData->m_frequencies.GetSize();

	// temporary storage
	UTL_DSP_WAVEFORM* waveform[num_pins];
	for (unsigned short pin_index = 0 ; pin_index < num_pins ; pin_index++)
		waveform[pin_index] = NULL;
	bool ddc[num_pins];
	unsigned int samples[num_pins];
	unsigned int loops[num_pins];

	// loop pins
	for (utl_IPinMLIter i_pin = pins.Begin(), i_dig_pin = dig_ipins.Begin() ; !i_pin.End(); i_pin++, i_dig_pin++)
	{
		// get port #
		RF_PORT port 	 = (RF_PORT)(*i_pin).GetBoardChannel();
		int		instance = (*i_pin).GetInstance();
		SITE site = (*i_pin).GetSite();
		int pin_index = (*i_pin).GetPinIndex();

		// get info for each pin (no sites)
		if (!waveform[pin_index])
		{
			// get waveform
			StringS wave = "__RF32_" + dig_pins[pin_index].GetName();
			waveform[pin_index] = dynamic_cast<UTL_DSP_WAVEFORM*>(RF32WM->FindWaveform(wave));
			if (!waveform[pin_index])
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
				return;
			}

			// get data from cache
			samples[pin_index] = RF32Samples->GetCache(instance);
			ddc[pin_index] = RF32DownConversion->GetCache(instance);
			loops[pin_index] = RF32Loops->GetCache(instance);
			ddc[pin_index] = RF32DownConversion->GetCache(instance);
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "INDEX=%d WAVE=%s COMPLEX=%d SAMPLES=%ld\n", pin_index, (const char*)wave, ddc[pin_index], samples[pin_index]);

			// read raw data from digitizer 
			unsigned int raw_size = samples[pin_index] * (ddc[pin_index] ? 2 : 1) * loops[pin_index];
			m_td_data.Resize(1, raw_size);
			RF32TimeDomainRead->ReadRaw(dig_pins[pin_index], waveform[pin_index], 0, raw_size, m_td_data);
		}

		// get native pointer to time domain data
		double* p_td = RF32_MATH::S1DRef(m_td_data[site][0]);

		// calculate real/imag values
		FloatS1D coupler[2];
		coupler[0].Resize(frequencies * 2, 0.0);
		coupler[1].Resize(frequencies * 2, 0.0);
		for (unsigned int frequency = 0 ; frequency < (frequencies * 2) ; frequency += 2)
		for (unsigned short side = 0 ; side < 2 ; side++)
		{
			if (ddc[pin_index])
				RF32_MATH::ComplexAverage(samples[pin_index], p_td, coupler[side][frequency], coupler[side][frequency+1]);
				else
				RF32_MATH::DFT(samples[pin_index], p_td, RF32IFFrequency->GetCache(instance), RF32SampleRate->GetCache(instance), coupler[side][frequency], coupler[side][frequency+1]);
			p_td += samples[pin_index] * (ddc[pin_index] ? 2 : 1);
			}

		// calculate raw measurement
		FloatS1D raw = MATH.ComplexDivide(coupler[1], coupler[0]);

		//if raw result above tries to divide coupler values of 0, it will return a raw S1D
		//value of size 0, which will cause a critical error in the raw-error math below
		if (!raw.GetSize())
			raw.Resize(frequencies * 2, 0.0);

		// define arrays to store cal factors
		FloatS1D e00(frequencies * 2, 0.0);
		FloatS1D e11(frequencies * 2, 0.0);
		FloatS1D e10e01(frequencies * 2, 0.0);
		FloatS1D s11;
		FloatS1D s11u(frequencies * 2, 0.0);
		FloatS1D s21u(frequencies * 2, 0.0);
		FloatS1D s12u(frequencies * 2, 0.0);
		FloatS1D s22u(frequencies * 2, 0.0);

		// get user cal object pointer
		RFUserCal* uCal = RF32SetUserCal->getUserCal();

		// read cal factors (if not raw results)
		if (RF32VectorMeasureReadData->m_data_mode == RF_DATA_CALIBRATED)
		{
			// get path
			RF_RCV_PATH path = RF32ReceivePath->GetCache(instance);

			// loop frequencies
			for (unsigned int frequency_index = 0 ; frequency_index < frequencies ; frequency_index++)
			{
				// get frequency
				double frequency = RF32VectorMeasureReadData->m_frequencies[frequency_index];
				unsigned int index = frequency_index * 2;

				// read cal factors
				double* terms = RF32ReadCalFactors->Get(RF32_VECTOR_ONE_PORT_ERROR_TERM, port, path, 0, 0, 0, 0, 0, 0, RF32VectorMeasureReadData->m_frequencies[frequency_index], false);
				if (terms)
				{
				// debug
					if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "(%d,%d,%f) e00=[%f][%f] e11=[%f][%f] e10e01=[%f][%f]\n", port, path, RF32VectorMeasureReadData->m_frequencies[frequency_index], terms[0], 
																					terms[1], terms[2], terms[3], terms[4], terms[5]);

					// save error terms
					e00[index] = terms[0];
					e00[index+1] = terms[1];
					e11[index] = terms[2];
					e11[index+1] = terms[3];
					e10e01[index] = terms[4];
					e10e01[index+1] = terms[5];
				}

				if (uCal) 
				{
					///u for user
					s11u[index] = uCal->GetReal(site,pin_index,frequency, RF_S11);
					s11u[index + 1] = uCal->GetImaginary(site,pin_index,frequency, RF_S11);

					s21u[index] = uCal->GetReal(site,pin_index,frequency, RF_S21);
					s21u[index + 1] = uCal->GetImaginary(site,pin_index,frequency, RF_S21);

					s12u[index] = uCal->GetReal(site,pin_index,frequency, RF_S12);
					s12u[index + 1] = uCal->GetImaginary(site,pin_index,frequency, RF_S12);

					s22u[index] = uCal->GetReal(site,pin_index,frequency, RF_S22);
					s22u[index + 1] = uCal->GetImaginary(site,pin_index,frequency, RF_S22);
				}	
			}

			// calculate s11
			FloatS1D raw_e00 = raw - e00;
			FloatS1D rawe11 = MATH.ComplexMultiply(raw, e11);
			FloatS1D e00e11 = MATH.ComplexMultiply(e00, e11);
			FloatS1D deltaE = e00e11 - e10e01;
			FloatS1D rawe11_deltaE = rawe11 - deltaE;
			s11 = MATH.ComplexDivide(raw_e00, rawe11_deltaE);
		
			// adjust s11 for user cal
			if (uCal) 
			{
				FloatS1D SDet = MATH.ComplexMultiply(s11u, s22u) - MATH.ComplexMultiply(s21u,s12u);
				s11 = MATH.ComplexDivide(s11 - s11u, MATH.ComplexMultiply(s22u, s11) - SDet);
			}
		}

		// calculate for other result modes
		double* p_data = RF32_MATH::S1DRef(value[site][pin_index]);
		for (unsigned long frequency = 0 ; frequency < (frequencies * 2) ; frequency += 2)
		{
			// raw results
			double r, i;
			if (RF32VectorMeasureReadData->m_data_mode == RF_DATA_RAW)
			{
				r = raw[frequency];
				i = raw[frequency + 1];
			}

			// calibrated results
			else
			{
				r = s11[frequency];
				i = s11[frequency + 1];
			}
			double ss = r * r + i * i;

			// calculate results based on type requested
			switch(RF32VectorMeasureReadData->m_result_type)
			{
				// cartesian
				case RF_VECTOR_CARTESIAN:
					*p_data++ = r;
					*p_data++ = i;
					break;

				// log polar
				case RF_VECTOR_LOG_POLAR:
					*p_data++ = 10.0 * log10(ss);
					*p_data++ = atan2(i, r);
					break;

				// polar
				case RF_VECTOR_POLAR:
					*p_data++ = sqrt(ss);
					*p_data++ = atan2(i, r);
					break;

				 // vswr
				case RF_VECTOR_VSWR:
					*p_data++ = (1.0 + sqrt(ss)) / (1.0 - sqrt(ss));
					break;

				// return loss
				case RF_VECTOR_RETURN_LOSS:
					*p_data++ = -10.0 * log10(ss);
					break;
			}
		}
	}
}



//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_VECTOR_2PORT_MEASURE_READ::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_VECTOR_2PORT_MEASURE_READ::Read (const utl_IPinML& pins, FloatM2D& value) 
{
	// debug
	if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_VECTOR_2PORT_MEASURE_READ::Read()");

	// get # pins
	unsigned short num_pins = pins.GetNumPins();

	// save current pin
	PinML pins_1st = RF32SM->GetCurrentPin(RF_SETUP_MEASURE);
	PinML pins_2nd = RF32Vector2PortMeasureSetup->m_pins;

	// get 1st pins
	utl_IPinML ipins = pins;
	RF32SM->FindPin(pins_1st, RF_SETUP_MEASURE, false); 
	PinML dig_pins = RF32SM->GetDIGPins();
	utl_IPinML dig_ipins = UTL_GetInternalPinML(dig_pins);

	// get 2nd pins
	utl_IPinML ipins_2nd = UTL_GetInternalPinML(pins_2nd);

	// wait for capture to finish
	BoolM1D timeout(dig_pins.GetNumPins());
	RF32DSPPM->GetProperty(UTL_DSP_PR_WAIT, dig_pins, timeout);
	if (timeout.AnyEqual(true))
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Capture not started or not done yet", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
		return;
	}

	// get # frequencies
	unsigned int frequencies = RF32VectorMeasureReadData->m_frequencies.GetSize();

	// temporary storage
	UTL_DSP_WAVEFORM* waveform[num_pins];
	for (unsigned short pin_index = 0 ; pin_index < num_pins ; pin_index++)
		waveform[pin_index] = NULL;
	bool ddc[num_pins];
	double sample_rate[num_pins];
	unsigned int samples[num_pins];
	unsigned int loops[num_pins];

	RFUserCal* uCal = RF32SetUserCal->getUserCal();

	// loop pins
	for (utl_IPinMLIter i_pin = ipins.Begin(), i_pin_2nd = ipins_2nd.Begin(), i_dig_pin = dig_ipins.Begin() ; !i_pin.End(); i_pin++, i_pin_2nd++, i_dig_pin++)
	{
		// get port #s
		RF_PORT port 	 = (RF_PORT)(*i_pin).GetBoardChannel();
		int		instance = (*i_pin).GetInstance();
		RF_PORT paired_port = (RF_PORT)(*i_pin_2nd).GetBoardChannel();
		SITE site = (*i_pin).GetSite();
		SITE site2 = (*i_pin_2nd).GetSite();
		int pin_index = (*i_pin).GetPinIndex();

		// get info for each pin (no sites)
		if (!waveform[pin_index])
		{
			// get 1st pins
			RF32SM->FindPin(pins_1st, RF_SETUP_MEASURE, false); 
			PinML dig_pins = RF32SM->GetDIGPins();

			// get waveform
			StringS wave = "__RF32_" + dig_pins[pin_index].GetName();
			waveform[pin_index] = dynamic_cast<UTL_DSP_WAVEFORM*>(RF32WM->FindWaveform(wave));

			if (!waveform[pin_index])
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
				return;
			}

			// get data from cache
			sample_rate[pin_index] = RF32SampleRate->GetCache(instance);
			samples[pin_index] = RF32Samples->GetCache(instance);
			ddc[pin_index] = RF32DownConversion->GetCache(instance);
			loops[pin_index] = RF32Loops->GetCache(instance);
			ddc[pin_index] = RF32DownConversion->GetCache(instance);
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "INDEX=%d WAVE=%s COMPLEX=%d SAMPLES=%ld\n", pin_index, (const char*)wave, ddc[pin_index], samples[pin_index]);

			// read data from digitizer 
			unsigned int raw_size = samples[pin_index] * (ddc[pin_index] ? 2 : 1) * loops[pin_index];
			m_td_data.Resize(1, raw_size);
			RF32TimeDomainRead->ReadRaw(dig_pins[pin_index], waveform[pin_index], 0, raw_size, m_td_data);

			// get 2nd pins
			RF32SM->FindPin(pins_2nd, RF_SETUP_MEASURE, false);
			PinML dig_pins_2nd = RF32SM->GetDIGPins();

			// get 2nd waveform
			wave = "__RF32_" + dig_pins_2nd[pin_index].GetName();
			waveform[pin_index] = dynamic_cast<UTL_DSP_WAVEFORM*>(RF32WM->FindWaveform(wave));
			if (!waveform[pin_index])
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
				return;
			}

			// read data from 2nd digitizer 
			m_td_data_2nd.Resize(1, raw_size);
			RF32TimeDomainRead->ReadRaw(dig_pins_2nd[pin_index], waveform[pin_index], 0, raw_size, m_td_data_2nd);
		}

		// get generator id
		RF_GENERATOR generator = RF32SM->GetGenerator(port, RF_TONE_1);

		// get digitizer index
		unsigned short dig = RF32HW->GetDIGIndexR(i_dig_pin->GetResource());

		// debug info
		if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "PORT=%d GEN=%d DIG=%d\n", port, generator, dig);

		// get native pointer to time domain data
		double *p_td[2];
		p_td[0] = RF32_MATH::S1DRef(m_td_data[site][pin_index]);
		p_td[1] = RF32_MATH::S1DRef(m_td_data_2nd[site][pin_index]);

		// loop for forward/reverse, incident/reflected, pin1/pin2 and all frequencies to store raw data
		FloatS1D raw[2][2][2];
		unsigned int slice = samples[pin_index] * (ddc[pin_index] ? 2 : 1);
		for (unsigned short direction = 0 ; direction < 2 ; direction++)
			for (unsigned short frequency = 0 ; frequency < (frequencies * 2) ; frequency += 2)
				for (unsigned short coupler = 0 ; coupler < 2 ; coupler++)
					for (unsigned short pin = 0 ; pin < 2 ; pin++)
					{
						raw[direction][coupler][pin].Resize(frequencies * 2, 0.0);
						if (!((direction == 0 && coupler == 0 && pin == 1) || (direction == 1 && coupler == 0 && pin == 0)))
						{
							if (ddc[pin_index])
								RF32_MATH::ComplexAverage(samples[pin_index], p_td[pin], raw[direction][coupler][pin][frequency], raw[direction][coupler][pin][frequency+1]);
							else
								RF32_MATH::DFT(samples[pin_index], p_td[pin], RF32IFFrequency->GetCache(instance), sample_rate[pin_index], raw[direction][coupler][pin][frequency], 
															 raw[direction][coupler][pin][frequency+1]);
						}
						p_td[pin] += slice;
					}

		// S parameters measured
		FloatS1D S11meas = MATH.ComplexDivide(raw[0][1][0], raw[0][0][0]);
		FloatS1D S21meas = MATH.ComplexDivide(raw[0][1][1], raw[0][0][0]);
		FloatS1D S22meas = MATH.ComplexDivide(raw[1][1][1], raw[1][0][1]);
		FloatS1D S12meas = MATH.ComplexDivide(raw[1][1][0], raw[1][0][1]);

		if (!S11meas.GetSize())
			S11meas.Resize(frequencies * 2, 0.0);
		if (!S21meas.GetSize())
			S21meas.Resize(frequencies * 2, 0.0);
		if (!S12meas.GetSize())
			S12meas.Resize(frequencies * 2, 0.0);
		if (!S22meas.GetSize())
			S22meas.Resize(frequencies * 2, 0.0);


		// calibrated S parameters
		FloatS1D S11act, S21act, S22act, S12act;

		// perform calibration if applicable
		if (RF32VectorMeasureReadData->m_data_mode == RF_DATA_CALIBRATED)
		{
		// error term variables
		FloatS1D e00(frequencies*2, 0.0);
		FloatS1D e11(frequencies*2, 0.0);
		FloatS1D e10e01(frequencies*2, 0.0);
		FloatS1D e10e32(frequencies*2, 0.0);
		FloatS1D e30(frequencies*2, 0.0);
		FloatS1D e22(frequencies*2, 0.0);
		FloatS1D e33(frequencies*2, 0.0);
		FloatS1D e22r(frequencies*2, 0.0);
		FloatS1D e23e32(frequencies*2, 0.0);
		FloatS1D e11r(frequencies*2, 0.0);
		FloatS1D e23e01(frequencies*2, 0.0);
		FloatS1D e03(frequencies*2, 0.0);

			// get data from cache
			RF_RCV_PATH path = RF32ReceivePath->GetCache(instance);

			// loop all frequencies
			for (unsigned int frequency = 0 ; frequency < frequencies ; frequency++)
			{
				// read cal factors for 1st port
				double* one_port_terms1 = RF32ReadCalFactors->Get(RF32_VECTOR_ONE_PORT_ERROR_TERM, port, path-RF_RCV_PATH_3, 0, 0, 0, 0, 0, 0, RF32VectorMeasureReadData->m_frequencies[frequency], false);
					if (one_port_terms1)
					{
					// debug
					if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "(%d,%d,%d,%d,%f) e00=[%f][%f] e11=[%f][%f] e10e01=[%f][%f]\n", port, path-RF_RCV_PATH_3, generator, dig, RF32VectorMeasureReadData->m_frequencies[frequency], 
										 one_port_terms1[0], one_port_terms1[1], one_port_terms1[2], one_port_terms1[3], one_port_terms1[4], one_port_terms1[5]);

						// save error onePortTerms
					unsigned int index = frequency * 2;
						e00[index] =      one_port_terms1[0];
						e00[index+1] =    one_port_terms1[1];
						e11[index] =      one_port_terms1[2];
						e11[index+1] =    one_port_terms1[3];
						e10e01[index] =   one_port_terms1[4];
						e10e01[index+1] = one_port_terms1[5];
					}

					// read cal factors for paired_port
				double* one_port_terms2 = RF32ReadCalFactors->Get(RF32_VECTOR_ONE_PORT_ERROR_TERM, paired_port, path-RF_RCV_PATH_3, 0, 0, 0, 0, 0, 0, RF32VectorMeasureReadData->m_frequencies[frequency], false);
					if (one_port_terms2)
					{
					// debug
					if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "(%d,%d,%d,%d,%f) e33=[%f][%f] e22r=[%f][%f] e23e32=[%f][%f]\n", paired_port, path-RF_RCV_PATH_3, generator, dig, RF32VectorMeasureReadData->m_frequencies[frequency], 
										 one_port_terms2[0], one_port_terms2[1], one_port_terms2[2], one_port_terms2[3], one_port_terms2[4], one_port_terms2[5]);

					// save error terms
					unsigned int index = frequency * 2;
						e33[index] =        one_port_terms2[0];
						e33[index+1] =      one_port_terms2[1];
						e22r[index] =       one_port_terms2[2];
						e22r[index+1] =     one_port_terms2[3];
						e23e32[index] =     one_port_terms2[4];
						e23e32[index+1] =   one_port_terms2[5];
					}

					// read two port cal factors
				double* two_port_terms = RF32ReadCalFactors->Get(RF32_VECTOR_TWO_PORT_ERROR_TERM, port, paired_port, path-RF_RCV_PATH_3, dig-1, 0, 0, 0, 0, RF32VectorMeasureReadData->m_frequencies[frequency], false);
				if (two_port_terms)
				{
					// debug
					if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "(%d,%d,%d,%d,%f) e30=[%f][%f] e03=[%f][%f] e22=[%f][%f] e10e32=[%f][%f] e11r=[%f][%f] e23e01=[%f][%f]\n", port, paired_port, path-RF_RCV_PATH_3, dig, 
										 RF32VectorMeasureReadData->m_frequencies[frequency], two_port_terms[0], two_port_terms[1], two_port_terms[2], two_port_terms[3], two_port_terms[4], two_port_terms[5], two_port_terms[6], 
										 two_port_terms[7], two_port_terms[8], two_port_terms[9], two_port_terms[10], two_port_terms[11]);

					// save error terms
					unsigned int index = frequency * 2;
						e30[index] =        two_port_terms[0];
						e30[index+1] =      two_port_terms[1];
						e03[index] =        two_port_terms[2];
						e03[index+1] =      two_port_terms[3];
						e22[index] =        two_port_terms[4];
						e22[index+1] =      two_port_terms[5];
						e10e32[index] =     two_port_terms[6];
						e10e32[index+1] =   two_port_terms[7];
						e11r[index] =       two_port_terms[8];
						e11r[index+1] =     two_port_terms[9];
						e23e01[index] =     two_port_terms[10];
						e23e01[index+1] =   two_port_terms[11];
					}
			}

			// create a complex array of one
			FloatS1D one(frequencies * 2, 0.0);
			for (unsigned int real_index = 0 ; real_index < one.GetSize() ; real_index += 2)
				one[real_index] = 1.0;

			// calculate actual S-parameters
			FloatS1D s11 = MATH.ComplexDivide(S11meas - e00, e10e01);	// (S11m - e00) / e10e01
			FloatS1D s22 = MATH.ComplexDivide(S22meas - e33, e23e32);	// (S22m - e33) / e23e32
			FloatS1D s21 = MATH.ComplexDivide(S21meas - e30, e10e32);	// (S21m - e30) / e10e32
			FloatS1D s12 = MATH.ComplexDivide(S12meas - e03, e23e01);	// (S12m - e03) / e23e01

			// Calculate Denominator 
			FloatS1D td1 = one + MATH.ComplexMultiply(s11, e11);			// 1 + e11 * (S11m - e00) / e10e01
			FloatS1D td2 = one + MATH.ComplexMultiply(s22, e22r);			// 1 + e22r * (S22m - e33) / e23e32
			FloatS1D td3 = MATH.ComplexMultiply(e22, e11r);						// e22 * e11r
			td3 = MATH.ComplexMultiply(td3, s12);											// e22 * e11r * (S12m-e03) / e23e01
			td3 = MATH.ComplexMultiply(td3, s21);											// e22 * e11r * (S12m-e03) / e23e01 * (S21m - e30) / e10e32
			FloatS1D den = MATH.ComplexMultiply(td1, td2) - td3;			// [1 + e11 * (S11m - e00) / e10e01] * [1 + e22r * (S22m - e33) / e23e32] - e22 * e11r * (S21m - e30) / e10e32 * (S12m - e03) / e23e01

			// Calculate S11act                                   		
			FloatS1D t1 = MATH.ComplexMultiply(s11, td2);							// (S11m - e00) / e10e01 * (1 + e22r * (S22m - e33) / e23e32)       
			FloatS1D t2 = MATH.ComplexMultiply(e22, s21);							// e22 * (S21m - e30) / e10e32		
			t2 = MATH.ComplexMultiply(t2, s12);												// e22 * (S21m - e30) / e10e32 * (S12m - e03) / e23e01
			S11act = MATH.ComplexDivide(t1 - t2, den);								// ((S11m - e00) / e10e01 * (1 + e22r * (S22m - e33) / e23e32) - e22 * (S21m - e30) / e10e32 * (S12m - e03) / e23e01) / den

			// Calculate S21act                                   		                     		
			S21act = one + MATH.ComplexMultiply(e22r - e22, s22);			// 1 + (e22r - e22) * (S22m-e33) / e23e32)
			S21act = MATH.ComplexMultiply(S21act, s21);								// (1 + (e22r - e22) * (S22m-e33) / e23e32)) * (S21m - e30) / e10e32
			S21act = MATH.ComplexDivide(S21act, den);									// ((1 + (e22r - e22) * (S22m-e33) / e23e32)) * (S21m - e30) / e10e32) / den

			// Calculate S22act                                   		                     		
			t1 = MATH.ComplexMultiply(s22, td1);											// (S22m - e33) / e23e32 * (1 + e11 * (S11m - e00) / e10e01)       
			t2 = MATH.ComplexMultiply(e11r, s21);											// e11r * (S21m - e30) / e10e32		
			t2 = MATH.ComplexMultiply(t2, s12);												// e11r * (S21m - e30) / e10e32 * (S12m - e03) / e23e01
			S22act = MATH.ComplexDivide(t1 - t2, den);								// ((S22m - e33) / e23e32 * (1 + e11 * (S11m - e00) / e10e01) - e11r * (S21m - e30) / e10e32 * (S12m - e03) / e23e01) / den

			// Calculate S12act                                   		                     		
			S12act = one + MATH.ComplexMultiply(e11 - e11r, s11);			// 1 + (e11 - e11r) * (S11m - e00) / e10e01
			S12act = MATH.ComplexMultiply(S12act, s12);								// (1 + (e11 - e11r) * (S11m - e00) / e10e01) * (S12m - e03) / e23e01
			S12act = MATH.ComplexDivide(S12act, den);									// ((1 + (e11 - e11r) * (S11m - e00) / e10e01) * (S12m - e03) / e23e01) / den
		}

		// calculate and store results
		double* p_data = RF32_MATH::S1DRef(value[site][pin_index]);
		for (unsigned int frequency = 0 ; frequency < (frequencies * 2) ; frequency += 2)
		{
			// raw
			double results[8];
			if (RF32VectorMeasureReadData->m_data_mode == RF_DATA_RAW)
			{
				results[0] = S11meas[frequency];
				results[1] = S11meas[frequency + 1];
				results[2] = S21meas[frequency];
				results[3] = S21meas[frequency + 1];
				results[4] = S12meas[frequency];
				results[5] = S12meas[frequency + 1];
				results[6] = S22meas[frequency];
				results[7] = S22meas[frequency + 1];
			}
			// calibrate results with s2p now
			else if (uCal) 
			{

			FloatS3D resultMatrixFromUcal (2,2,2);
			//double frequency = RF32MeasureFrequency->GetCache(instance);
			//2 x 2 matrices of complex numbers (therefore 2 x 2 x 2)
			FloatS3D gammaTotal (2,2,2);
			FloatS3D uCalp1 (2,2,2);
			FloatS3D uCalp2 (2,2,2);

			double freq = RF32VectorMeasureReadData->m_frequencies[frequency / 2];
			
			///get S terms from s2p user cal file
			// For 2-port S-parameters, the measure pins are always passed as pairs.
			// The pin and paired-pin indexes will always be 0 and 1
			// in the 2 port pinlist therefore we need to pass these indexes into
			// RFUserCal::GetRIPair() routine in order to retrieve the correct S-parameters
			// values for each pin. - SPR160697
			// 
			FloatS1D s11p1 = uCal->GetRIPair(port,freq, RF_S11);
			FloatS1D s21p1 = uCal->GetRIPair(port,freq, RF_S21);
			FloatS1D s12p1 = uCal->GetRIPair(port,freq, RF_S12);
			FloatS1D s22p1 = uCal->GetRIPair(port,freq, RF_S22);

			FloatS1D s11p2 = uCal->GetRIPair(paired_port,freq, RF_S11);
			FloatS1D s21p2 = uCal->GetRIPair(paired_port,freq, RF_S21);
			FloatS1D s12p2 = uCal->GetRIPair(paired_port,freq, RF_S12);
			FloatS1D s22p2 = uCal->GetRIPair(paired_port,freq, RF_S22);

			//assign 2x2 matrices
			gammaTotal[0][0][0] = S11act[frequency];
			gammaTotal[0][0][1] = S11act[frequency + 1];

			gammaTotal[0][1][0] = S12act[frequency];
			gammaTotal[0][1][1] = S12act[frequency + 1];

			gammaTotal[1][0][0] = S21act[frequency];
			gammaTotal[1][0][1] = S21act[frequency + 1];

			gammaTotal[1][1][0] = S22act[frequency];
			gammaTotal[1][1][1] = S22act[frequency + 1];

			uCalp1[0][0][0] = s11p1[0];
			uCalp1[0][0][1] = s11p1[1];

			uCalp1[0][1][0] = s12p1[0];
			uCalp1[0][1][1] = s12p1[1];

			uCalp1[1][0][0] = s21p1[0];
			uCalp1[1][0][1] = s21p1[1];

			uCalp1[1][1][0] = s22p1[0];
			uCalp1[1][1][1] = s22p1[1];

			uCalp2[0][0][0] = s22p2[0];
			uCalp2[0][0][1] = s22p2[1];

			uCalp2[0][1][0] = s21p2[0];
			uCalp2[0][1][1] = s21p2[1];

			uCalp2[1][0][0] = s12p2[0];
			uCalp2[1][0][1] = s12p2[1];

			uCalp2[1][1][0] = s11p2[0];
			uCalp2[1][1][1] = s11p2[1];

			//invert both s2p matrices, then convert them into T terms
			uCalp1 = RF32_MATH::inverse2by2Matrix(RF32_MATH::convert2by2StoTmatrix(uCalp1));
			uCalp2 = RF32_MATH::inverse2by2Matrix(RF32_MATH::convert2by2StoTmatrix(uCalp2));

			//convert gammaTotal to T
			gammaTotal = RF32_MATH::convert2by2StoTmatrix(gammaTotal);

			//now we can multiply inverted uCalp1 * gammaTotal * inverted uCalp2 to get the result
			resultMatrixFromUcal = RF32_MATH::multiply2by2Matrix(RF32_MATH::multiply2by2Matrix(uCalp1, gammaTotal),
														 uCalp2);

			resultMatrixFromUcal = RF32_MATH::convert2by2TtoSmatrix(resultMatrixFromUcal);
			//result matrix has new results! Pass

			results[0] = resultMatrixFromUcal[0][0][0];
			results[1] = resultMatrixFromUcal[0][0][1];
			results[2] = resultMatrixFromUcal[1][0][0];
			results[3] = resultMatrixFromUcal[1][0][1];
			results[4] = resultMatrixFromUcal[0][1][0];
			results[5] = resultMatrixFromUcal[0][1][1];
			results[6] = resultMatrixFromUcal[1][1][0];
			results[7] = resultMatrixFromUcal[1][1][1];

			}
			else
			{
				// store temporary results
				results[0] = S11act[frequency];
				results[1] = S11act[frequency + 1];
				results[2] = S21act[frequency];
				results[3] = S21act[frequency + 1];
				results[4] = S12act[frequency];
				results[5] = S12act[frequency + 1];
				results[6] = S22act[frequency];
				results[7] = S22act[frequency + 1];
			}

			// loop for s11, s21, s22, s12
			for (unsigned short n = 0 ; n < 4 ; n++)
			{
				// get each pair
				double r = results[n * 2];
				double i = results[n * 2 + 1];
				double ss = r * r + i * i;

				// calculate results based on type requested
				switch(RF32VectorMeasureReadData->m_result_type)
				{
					// cartesian
					case RF_VECTOR_CARTESIAN:
						*p_data++ = r;
						*p_data++ = i;
						break;

					// log polar
					case RF_VECTOR_LOG_POLAR:
						*p_data++ = 10.0 * log10(ss);
						*p_data++ = atan2(i, r);
						break;

					// polar
					case RF_VECTOR_POLAR:
						*p_data++ = sqrt(ss);
						*p_data++ = atan2(i, r);
						break;
				}
			}
		}
	}
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SWEPT_1PORT_MEASURE_READ::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_SWEPT_1PORT_MEASURE_READ::Read (const utl_IPinML& pins, FloatM2D& value) 
{
	// debug
	if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_SWEPT_1PORT_MEASURE_READ::Read()");

	// get # pins
	unsigned short num_pins = pins.GetNumPins();

	// get internal digitizer pins
	PinML dig_pins_list = RF32SM->GetDIGPins();
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO,"Reading from %d Dig pins. First pin name: %s\n", dig_pins_list.GetNumPins(), (const char *)dig_pins_list[0].GetName());
	utl_IPinML dig_ipins = UTL_GetInternalPinML(dig_pins_list);

	// wait for capture to finish
	BoolM1D timeout(dig_pins_list.GetNumPins());
	RF32DSPPM->GetProperty(UTL_DSP_PR_WAIT, dig_pins_list, timeout);
	if (timeout.AnyEqual(true))
	{
		if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "*** Error: Timeout reading Dig Data\n");
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Capture not started or not done yet", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
		return;
	}

	// loop pins
	for (utl_IPinMLIter i_pin = pins.Begin(), i_dig_pin = dig_ipins.Begin(); !i_pin.End() && !i_dig_pin.End(); i_pin++, i_dig_pin++)
	{
		// get port #
		RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
		int instance = (*i_pin).GetInstance();
		SITE site = (*i_pin).GetSite();
		int pin_index = (*i_pin).GetPinIndex();

		// temporary storage
		PinM dig_pin = dig_pins_list[pin_index];
		UTL_DSP_WAVEFORM* waveform = NULL;
		bool bcomplex;
		unsigned long samples;
		unsigned long loops;

		// get # frequencies
		int numFreqs = RF32SweptFrequencies->m_frequencies.GetSize();
		if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "   Number of frequencies is %d\n", numFreqs);
		// get info for each pin (no sites)
		if (!waveform)
		{
			// get waveform
			StringS wave = "__RF32_" + dig_pin.GetName();
			waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(RF32WM->FindWaveform(wave));
			if (!waveform)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
				return;
			}

			// get data from cache
			samples = RF32Samples->GetCache(instance);
			bcomplex = RF32DownConversion->GetCache(instance);
			loops = RF32Loops->GetCache(instance); // this is the number of dig triggers
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "INDEX=%d WAVE=%s COMPLEX=%d SAMPLES=%ld, Loops %ld\n", pin_index, (const char*)wave, bcomplex, samples, loops);
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "IFFrequency=%f RF32SampleRate=%f loops=%d\n", RF32IFFrequency->GetCache(instance), RF32SampleRate->GetCache(instance));

			// read data from digitizer 
			unsigned long raw_size = samples * (bcomplex ? 2 : 1) * loops;
			m_td_data.Resize(1, raw_size);
			RF32TimeDomainRead->ReadRaw(dig_pin, waveform, 0, raw_size, m_td_data);
		}

		// get pointer to time domain data
		double *td_data, *dummy;
		FloatS1DRef td_ref = m_td_data[site][0];
		td_ref.GetPointers(td_data, dummy);

		FloatS1D incident(numFreqs*2, 0.0);
		FloatS1D reflected(numFreqs*2, 0.0);

		int bin0Idx = 0;
		int bin1Idx = 2;
		int binM3Idx = 54;

		int startDex,stopDex;		//Stop and Start Index used to index raw data
		int stepCount = 0;			//Freq step used to digitize data
		int dualSideBandCount = 0;	//number of dual sideband freqs in band
		int storeIndex = 0;
		int sideStoreIndex = 0;
		int freqCount = 0;

		std::set<double>::iterator measure_freq_it = RF32Swept1PortMeasureSetup->m_measureFreqSet.begin();

		for( int bandIndex = 0; bandIndex < RF32SweptMeasureReadData->m_numCenterFreqs; bandIndex++ )
		{
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "\nReading  BandIndex %d, in %d steps \n", bandIndex, RF32SweptMeasureReadData->m_bandStepCounts[bandIndex]);
			for (int stepIndex = 0; stepIndex < RF32SweptMeasureReadData->m_bandStepCounts[bandIndex]; stepIndex++)
			{
				startDex = (samples*2)*2*stepCount;
				stopDex =  startDex+(samples*2)-1;
				FloatS1D incidentData = td_ref.Slice(startDex, stopDex);
				FloatS1D reflectedData = td_ref.Slice(startDex+(samples*2), stopDex+(samples*2));

				FloatS1D complexFFTIncident = MATH.ComplexFFT(incidentData);
				FloatS1D complexFFTReflected = MATH.ComplexFFT(reflectedData);
				bool dualBand = false;

				if( RF32SweptMeasureReadData->m_bandStepData[bandIndex][stepIndex] ==0 ) // center frequency is DC bin 0
				{
					if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "\nStoring Center freq %0.0f MHz (bandIndex %d, cf %0.3f MHz) at %d/%d. Incident: %f/%f Reflected: %f/%f \n", 
													*measure_freq_it/1e6, bandIndex, RF32SweptMeasureReadData->m_centerFreqs[bandIndex]/1e6, storeIndex*2, storeIndex*2+1, 
													complexFFTIncident[bin0Idx],  complexFFTIncident[bin0Idx+1], 
													complexFFTReflected[bin0Idx], complexFFTReflected[bin0Idx+1]);
					incident[storeIndex*2] = complexFFTIncident[bin0Idx];
					incident[storeIndex*2+1] = complexFFTIncident[bin0Idx+1];
					reflected[storeIndex*2] = complexFFTReflected[bin0Idx];
					reflected[storeIndex*2+1] = complexFFTReflected[bin0Idx+1];
					freqCount++;
				}
				else
				{
					if (!RF32SweptMeasureReadData->m_dualSideBand[bandIndex][stepIndex])
					{
						// no dual side band for this freq step
						if (*measure_freq_it < RF32SweptMeasureReadData->m_centerFreqs[bandIndex])
						{
							if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "\nStoring single lower side band freq %0.3f MHz at %d/%d. Incident: %f/%f Reflected: %f/%f \n", 
															*measure_freq_it/1e6, storeIndex*2, storeIndex*2+1,
															complexFFTIncident[binM3Idx+1],  complexFFTIncident[binM3Idx], 
															complexFFTReflected[binM3Idx+1], complexFFTReflected[binM3Idx]);
							incident[storeIndex*2]   = complexFFTIncident[binM3Idx+1];
							incident[storeIndex*2+1] = complexFFTIncident[binM3Idx];
							reflected[storeIndex*2]   = complexFFTReflected[binM3Idx+1];
							reflected[storeIndex*2+1] = complexFFTReflected[binM3Idx];
							freqCount++;
						}
						else
						{
							if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "\nStoring single upper side band freq %0.3f MHz at %d/%d. Incident: %f/%f Reflected: %f/%f \n", 
															*measure_freq_it/1e6, storeIndex*2, storeIndex*2+1, 
															complexFFTIncident[bin1Idx],  complexFFTIncident[bin1Idx+1], 
															complexFFTReflected[bin1Idx], complexFFTReflected[bin1Idx+1]);
							incident[storeIndex*2]   = complexFFTIncident[bin1Idx];
							incident[storeIndex*2+1] = complexFFTIncident[bin1Idx+1];
							reflected[storeIndex*2]   = complexFFTReflected[bin1Idx];
							reflected[storeIndex*2+1] = complexFFTReflected[bin1Idx+1];
							freqCount++;
						}
					}
					else
					{
						if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "\nStoring first dual (lower) side band freq %0.3f MHz at %d/%d. Incident: %f/%f Reflected: %f/%f \n", 
														*measure_freq_it/1e6, storeIndex*2, storeIndex*2+1, 
														complexFFTIncident[binM3Idx+1],  complexFFTIncident[binM3Idx], 
														complexFFTReflected[binM3Idx+1], complexFFTReflected[binM3Idx]);
						// store the lower side band data
						incident[storeIndex*2]   = complexFFTIncident[binM3Idx+1]; //complexFFTIncident[bin1Idx];
						incident[storeIndex*2+1] = complexFFTIncident[binM3Idx]; //complexFFTIncident[bin1Idx+1];
						reflected[storeIndex*2]   = complexFFTReflected[binM3Idx+1]; //complexFFTReflected[bin1Idx];
						reflected[storeIndex*2+1] = complexFFTReflected[binM3Idx]; //complexFFTReflected[bin1Idx+1];

						// also store the upper side band data
						sideStoreIndex = 2*(RF32SweptMeasureReadData->m_centerFreqStep[bandIndex] - stepIndex) + storeIndex;

						if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "Storing second dual (upper) side band freq %0.3f MHz at %d/%d. Incident: %f/%f Reflected: %f/%f \n", 
											(2 * RF32SweptMeasureReadData->m_centerFreqs[bandIndex] - *measure_freq_it)/1e6, sideStoreIndex*2, sideStoreIndex*2+1,
														complexFFTIncident[bin1Idx],  complexFFTIncident[bin1Idx+1], 
														complexFFTReflected[bin1Idx], complexFFTReflected[bin1Idx+1]);

						incident[sideStoreIndex*2]   = complexFFTIncident[bin1Idx]; //complexFFTIncident[binM3Idx];	//dual side band
						incident[sideStoreIndex*2+1] = complexFFTIncident[bin1Idx+1]; //complexFFTIncident[binM3Idx+1]; //dual side band
						reflected[sideStoreIndex*2]   = complexFFTReflected[bin1Idx]; //complexFFTReflected[binM3Idx]; //dual side band
						reflected[sideStoreIndex*2+1] = complexFFTReflected[bin1Idx+1]; //complexFFTReflected[binM3Idx+1]; //dual side band
						dualSideBandCount++;
						dualBand = true;
						freqCount += 2;
					}
				}
				if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "  Stored Band %d, Freq Step %d in:\n", bandIndex, stepCount);
				if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "   Loc %d, Freq %0.3f MHz: Incident( %0.6f, %0.6f ) Reflected( %0.6f, %0.6f )\n", 
						                        storeIndex*2, *measure_freq_it/1e6, 
												incident[storeIndex*2], incident[storeIndex*2+1], 
												reflected[storeIndex*2], reflected[storeIndex*2+1]);

				if (RF32DebugActive && dualBand) RF32_DEBUG(RF_DEBUG_INFO, "   Loc %d, Freq %0.3f MHz: Incident( %0.6f, %0.6f ) Reflected( %0.6f, %0.6f )\n", 
												 sideStoreIndex*2, (2 * RF32SweptMeasureReadData->m_centerFreqs[bandIndex] - *measure_freq_it)/1e6, 
												 incident[sideStoreIndex*2], incident[sideStoreIndex*2+1], 
												 reflected[sideStoreIndex*2], reflected[sideStoreIndex*2+1]);
				stepCount++;
				storeIndex++;
				if (*measure_freq_it == RF32SweptMeasureReadData->m_centerFreqs[bandIndex])
					storeIndex += dualSideBandCount;
				measure_freq_it++;
			}
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "Processed  %d dual side bands \n", dualSideBandCount);
			dualSideBandCount = 0;

		} //end loop for all bands

		if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "Read data for %d frequencies \n", freqCount);

		// calculate raw measurement
		if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "Reflected Array %d entries, Incident Array %d entries\n", reflected.GetSize(), incident.GetSize());
		FloatS1D raw = MATH.ComplexDivide(reflected, incident);

		//if raw result above tries to divide incident values of 0, it will return a raw S1D
		//value of size 0, which will cause a critical error in the raw-error math below
		//this typically happens in the simulator
		if (!raw.GetSize())
		{
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "Warning *** Resizing raw to avoid critical error!!\n");
			raw.Resize(numFreqs * 2, 0.0);
		}

		// define arrays to store cal factors
		FloatS1D e00(numFreqs * 2, 0.0);
		FloatS1D e11(numFreqs * 2, 0.0);
		FloatS1D e10e01(numFreqs * 2, 0.0);
		FloatS1D s11;

		FloatS1D s11u(numFreqs * 2, 0.0);
		FloatS1D s21u(numFreqs * 2, 0.0);
		FloatS1D s12u(numFreqs * 2, 0.0);
		FloatS1D s22u(numFreqs * 2, 0.0);

		RFUserCal* uCal = RF32SetUserCal->getUserCal();

		// read cal factors (if not raw results)
		if (RF32SweptMeasureReadData->m_data_mode == RF_DATA_CALIBRATED)
		{
			// get path
			RF_RCV_PATH path = RF32ReceivePath->GetCache(instance);

			// loop frequencies
			for (unsigned long frequency_index = 0 ; frequency_index < numFreqs ; frequency_index++)
			{
				// get frequency
				double frequency = RF32SweptMeasureReadData->m_frequencies[frequency_index];
				unsigned long index = frequency_index * 2;

				// read cal factors
				double* terms = RF32ReadCalFactors->Get(RF32_SWEPT_ONE_PORT_ERROR_TERM, port, path, 0, 0, 0, 0, 0, 0, RF32SweptMeasureReadData->m_frequencies[frequency_index], false);
				if (terms)
				{
					// debug
					if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "(%d,%d,%f) e00=[%f][%f] e11=[%f][%f] e10e01=[%f][%f]\n", port, path, RF32SweptMeasureReadData->m_frequencies[frequency_index], terms[0], terms[1], terms[2], terms[3], terms[4], terms[5]);

					// save error terms
					
					e00[index] = terms[0];
					e00[index+1] = terms[1];
					e11[index] = terms[2];
					e11[index+1] = terms[3];
					e10e01[index] = terms[4];
					e10e01[index+1] = terms[5];
				}
				else
				{
					// debug
					if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "No error terms found for port: %d, path: %d, frequency: %5.3f MHz)\n", port, path, RF32SweptMeasureReadData->m_frequencies[frequency_index]/1e6);
				}

				if (uCal) 
				{
					///u for user
					s11u[index] = uCal->GetReal(site,pin_index,frequency, RF_S11);
					s11u[index + 1] = uCal->GetImaginary(site,pin_index,frequency, RF_S11);

					s21u[index] = uCal->GetReal(site,pin_index,frequency, RF_S21);
					s21u[index + 1] = uCal->GetImaginary(site,pin_index,frequency, RF_S21);

					s12u[index] = uCal->GetReal(site,pin_index,frequency, RF_S12);
					s12u[index + 1] = uCal->GetImaginary(site,pin_index,frequency, RF_S12);

					s22u[index] = uCal->GetReal(site,pin_index,frequency, RF_S22);
					s22u[index + 1] = uCal->GetImaginary(site,pin_index,frequency, RF_S22);
				}	
			}

			// calculate s11
			FloatS1D raw_e00 = raw - e00;
			FloatS1D rawe11 = MATH.ComplexMultiply(raw, e11);
			FloatS1D e00e11 = MATH.ComplexMultiply(e00, e11);
			FloatS1D deltaE = e00e11 - e10e01;
			FloatS1D rawe11_deltaE = rawe11 - deltaE;
			s11 = MATH.ComplexDivide(raw_e00, rawe11_deltaE);
			if (!raw.GetSize())
			{
				if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "Warning *** Resizing raw to avoid critical error!!\n");
				raw.Resize(numFreqs * 2, 1e-27);
			}

			if (uCal) 
			{
				FloatS1D SDet = MATH.ComplexMultiply(s11u, s22u) - MATH.ComplexMultiply(s21u,s12u);
	
				//s11 = GammaTotal
				s11 = MATH.ComplexDivide(s11 - s11u, MATH.ComplexMultiply(s22u, s11) - SDet);
			}

			if (!s11.GetSize())
			{
				if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "Warning *** Resizing s11 to avoid critical error!!\n");
				s11.Resize(numFreqs * 2, 1e-27);
			}
		}

		// calculate for other result modes
		double *data = NULL;
		FloatS1DRef ref = value[site][pin_index];
		ref.GetPointers(data, dummy);

		for (unsigned long frequency = 0 ; frequency < (numFreqs * 2) && data < dummy; frequency += 2)
		{
			// raw results
			double r, i;
			if (RF32SweptMeasureReadData->m_data_mode == RF_DATA_RAW)
			{
				r = raw[frequency];
				i = raw[frequency + 1];
			}

			// calibrated results
			else
			{
				r = s11[frequency];
				i = s11[frequency + 1];
			}
			double ss = r * r + i * i;

			// cartesian
			if (RF32SweptMeasureReadData->m_result_type == RF_VECTOR_CARTESIAN)
			{
				*data++ = r;
				*data++ = i;
			}

			// log polar
			else if (RF32SweptMeasureReadData->m_result_type == RF_VECTOR_LOG_POLAR)
			{
				*data++ = 10.0 * log10(ss);
				*data++ = atan2(i, r);
			}

			// convert to log
			else if (RF32SweptMeasureReadData->m_result_type == RF_VECTOR_POLAR)
			{
				*data++ = sqrt(ss);
				*data++ = atan2(i, r);
			}

			// calculate VSWR
			else if (RF32SweptMeasureReadData->m_result_type == RF_VECTOR_VSWR)
			{
				double s = sqrt(ss);
				*data++ = (1.0 + s) / (1.0 - s);
			}

			// calculate return loss
			else if (RF32SweptMeasureReadData->m_result_type == RF_VECTOR_RETURN_LOSS)
			{
				*data++ = -10.0 * log10(ss);
			}
		}

	} // end loop pins
}



//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SWEPT_2PORT_MEASURE_READ::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_SWEPT_2PORT_MEASURE_READ::Read (const utl_IPinML& pins, FloatM2D& value) 
{
	// debug
	if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_SWEPT_2PORT_MEASURE_READ::Read()");

	// get # pins
	unsigned short num_pins = pins.GetNumPins();

	// save current pin
	PinML pins_1st = RF32SM->GetCurrentPin(RF_SETUP_MEASURE);
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO,"%d 1st pins. 1st pin names: %s\n", pins_1st.GetNumPins(), (const char *)pins_1st.GetText());
	PinML pins_2nd = RF32Swept2PortMeasureSetup->m_pins;
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO,"%d 2nd pins. 2nd pin name: %s\n", pins_2nd.GetNumPins(), (const char *)pins_2nd.GetText());

	// get 1st pins
	utl_IPinML ipins = pins;
	RF32SM->FindPin(pins_1st, RF_SETUP_MEASURE, false); 
	PinML dig_pins_list = RF32SM->GetDIGPins();
	RF32SM->FindPin(pins_2nd, RF_SETUP_MEASURE, false); 
	dig_pins_list += RF32SM->GetDIGPins();

	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO,"Reading from %d Dig pins. Pin name: %s\n", dig_pins_list.GetNumPins(), (const char *)dig_pins_list.GetText());
	utl_IPinML dig_ipins = UTL_GetInternalPinML(dig_pins_list);

	// get 2nd pins
	utl_IPinML ipins_2nd = UTL_GetInternalPinML(pins_2nd);

	// wait for capture to finish
	BoolM1D timeout(dig_pins_list.GetNumPins());
	RF32DSPPM->GetProperty(UTL_DSP_PR_WAIT, dig_pins_list, timeout);
	if (timeout.AnyEqual(true))
	{
		if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "*** Error: Timeout reading Dig Data\n");
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Capture not started or not done yet", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
		return;
	}

	RFUserCal* uCal = RF32SetUserCal->getUserCal();

	// loop pins
	for (utl_IPinMLIter i_pin = ipins.Begin(), i_pin_2nd = ipins_2nd.Begin(), i_dig_pin = dig_ipins.Begin() ; !i_pin.End(); i_pin++, i_pin_2nd++, i_dig_pin++)
	{
		// get port #s
		RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
		int instance = (*i_pin).GetInstance();
		RF_PORT paired_port = (RF_PORT)(*i_pin_2nd).GetBoardChannel();
		SITE site = (*i_pin).GetSite();
		SITE site2 = (*i_pin_2nd).GetSite();
		int pin_index = (*i_pin).GetPinIndex();

		// temporary storage
		PinM dig_pin = dig_pins_list[pin_index];
		UTL_DSP_WAVEFORM* waveform = NULL;
		bool bcomplex;
		//double sample_rate;
		unsigned long samples;
		unsigned long loops;
		bool ddc;

		// get # frequencies
		int numFreqs = RF32SweptFrequencies->m_frequencies.GetSize();
		if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "   Number of frequencies is %d\n", numFreqs);

		// get info for each pin (no sites)
		if (!waveform)
		{
			// get 1st pins
			RF32SM->FindPin(pins_1st, RF_SETUP_MEASURE, false); 
			PinML dig_pins = RF32SM->GetDIGPins();

			// get waveform
			StringS wave = "__RF32_" + dig_pins[pin_index].GetName();
			waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(RF32WM->FindWaveform(wave));

			if (!waveform)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
				return;
			}

			// get data from cache
			//sample_rate = RF32SampleRate->GetCache(instance);
			samples = RF32Samples->GetCache(instance); 
			bcomplex = RF32DownConversion->GetCache(instance);
			loops = RF32Loops->GetCache(instance); // this is loops per frequency * frequencies
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "INDEX=%d WAVE=%s COMPLEX=%d SAMPLES=%ld\n", pin_index, (const char*)wave, bcomplex, samples);

			// read data from digitizer 
			unsigned long raw_size = samples * (bcomplex ? 2 : 1) * loops;
			m_td_data.Resize(1, raw_size);
			RF32TimeDomainRead->ReadRaw(dig_pins[pin_index], waveform, 0, raw_size, m_td_data);

			// get 2nd pins
			RF32SM->FindPin(pins_2nd, RF_SETUP_MEASURE, false);
			PinML dig_pins_2nd = RF32SM->GetDIGPins();

			// get 2nd waveform
			wave = "__RF32_" + dig_pins_2nd[pin_index].GetName();
			waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(RF32WM->FindWaveform(wave));
			if (!waveform)
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
				return;
			}

			// debug
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "2nd pin WAVE=%s \n", (const char*)wave);

			// read data from 2nd digitizer 
			m_td_data_2nd.Resize(1, raw_size);
			RF32TimeDomainRead->ReadRaw(dig_pins_2nd[pin_index], waveform, 0, raw_size, m_td_data_2nd);
		}

		// get generator id
		RF_GENERATOR generator = RF32SM->GetGenerator(port, RF_TONE_1);

		// get digitizer index
		unsigned short dig = RF32HW->GetDIGIndexR(i_dig_pin->GetResource());

		// debug info
		if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "PORT=%d GEN=%d DIG=%d\n", port, generator, dig);

		int bin0Idx = 0;
		int bin1Idx = 2;
		int binM3Idx = 54;
		int startDex,stopDex;
		int stepCount = 0;
		int dualSideBandCount = 0;
		int storeIndex = 0;
		int sideStoreIndex = 0;
		std::set<double>::iterator measure_freq_it;

		// get pointer to time domain data
		double *td_data[2], *dummy;
		FloatS1DRef td_ref[2] = {m_td_data[site][pin_index], m_td_data_2nd[site][pin_index]};
		td_ref[0].GetPointers(td_data[0], dummy);
		td_ref[1].GetPointers(td_data[1], dummy);

		// loop for forward/reverse, incident/reflected, pin1/pin2 and all frequencies to store raw data
		FloatS1D raw[2][2][2];

		if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "Resizing raw array to: %d floats\n", numFreqs*2 );
		for (unsigned short direction = 0 ; direction < 2 ; direction++)
		{
			for (unsigned short coupler = 0 ; coupler < 2 ; coupler++)
			{
				for (unsigned short pin = 0 ; pin < 2 ; pin++)
				{
					raw[direction][coupler][pin].Resize(numFreqs*2, 0.0);
				}
			}
		}

		startDex = 0;
		stopDex =  (samples*2)-1;
		for (unsigned short direction = 0 ; direction < 2 ; direction++)
		{
			stepCount=0;
			storeIndex=0;
			measure_freq_it = RF32Swept2PortMeasureSetup->m_measureFreqSet.begin();

			for( int bandIndex = 0; bandIndex < RF32SweptMeasureReadData->m_numCenterFreqs; bandIndex++ )
			{
				for (int stepIndex = 0; stepIndex < RF32SweptMeasureReadData->m_bandStepCounts[bandIndex]; stepIndex++)
				{
					bool dualBand = false;
					for (unsigned short coupler = 0 ; coupler < 2 ; coupler++)
					{
						for (unsigned short pin = 0 ; pin < 2 ; pin++)
						{
							if (!((direction == 0 && coupler == 0 && pin == 1) || (direction == 1 && coupler == 0 && pin == 0)))
							{
								FloatS1D rawData = td_ref[pin].Slice(startDex, stopDex);

								if (RF32DebugActive) 
								{
									RF32_DEBUG(RF_DEBUG_INFO, "\n Direction: %d, Coupler: %d, Pin: %d, stepCount: %d, StartDex %d, StopDex %d\n",
																				  direction, coupler, pin, stepCount, startDex, stopDex);

									RF32_DEBUG(RF_DEBUG_INFO, "  rawData: %f, %f, %f, %f, %f, %f, %f, %f\n",
											   (double)rawData[0], (double)rawData[1], (double)rawData[2], (double)rawData[3],
											   (double)rawData[4], (double)rawData[5], (double)rawData[6], (double)rawData[7]);

									#if 0
									for (int offset = 0; offset<3; offset++)
									{
										RF32_DEBUG(RF_DEBUG_INFO, "           %f, %f, %f, %f, %f, %f, %f, %f\n",
												   (double)rawData[offset+8], (double)rawData[offset+9], (double)rawData[offset+10], (double)rawData[offset+11],
												   (double)rawData[offset+12], (double)rawData[offset+13], (double)rawData[offset+14], (double)rawData[offset+15]);
									}
									#endif
							 }

								FloatS1D complexFFTRaw = MATH.ComplexFFT(rawData);

								if( RF32SweptMeasureReadData->m_bandStepData[bandIndex][stepIndex] ==0 ) // center frequency is DC bin 0
								{
									if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "\nStoring Center freq %0.1f MHz (bandIndex %d, cf %0.3f MHz) at %d/%d. Raw: %f/%f \n", 
																	*measure_freq_it/1e6, bandIndex, RF32SweptMeasureReadData->m_centerFreqs[bandIndex]/1e6, storeIndex*2, storeIndex*2+1, 
																			complexFFTRaw[bin0Idx],  complexFFTRaw[bin0Idx+1]);
									raw[direction][coupler][pin][storeIndex*2] = complexFFTRaw[bin0Idx];
									raw[direction][coupler][pin][storeIndex*2+1] = complexFFTRaw[bin0Idx+1];
								}
								else
								{
									if (!RF32SweptMeasureReadData->m_dualSideBand[bandIndex][stepIndex])
									{
										// no dual side band for this freq step
										if (*measure_freq_it < RF32SweptMeasureReadData->m_centerFreqs[bandIndex])
										{
											if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "\nStoring single lower side band freq %0.1f MHz at %d/%d. Raw: %f/%f \n", 
																			*measure_freq_it/1e6, storeIndex*2, storeIndex*2+1, 
																			complexFFTRaw[binM3Idx+1],  complexFFTRaw[binM3Idx]);
											raw[direction][coupler][pin][storeIndex*2]   = complexFFTRaw[binM3Idx+1];
											raw[direction][coupler][pin][storeIndex*2+1] = complexFFTRaw[binM3Idx];
										}
										else
										{
											if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "\nStoring single upper side band freq %0.1f MHz at %d/%d. Raw: %f/%f \n", 
																			*measure_freq_it/1e6, storeIndex*2, storeIndex*2+1, 
																			complexFFTRaw[bin1Idx],  complexFFTRaw[bin1Idx+1]);
											raw[direction][coupler][pin][storeIndex*2]   = complexFFTRaw[bin1Idx];
											raw[direction][coupler][pin][storeIndex*2+1] = complexFFTRaw[bin1Idx+1];
										}
									}
									else
									{
										if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "\nStoring first dual (lower) side band freq %0.1f MHz at %d/%d. Raw: %f/%f \n", 
																		*measure_freq_it/1e6, storeIndex*2, storeIndex*2+1, 
																		complexFFTRaw[binM3Idx+1], complexFFTRaw[binM3Idx]);
										raw[direction][coupler][pin][storeIndex*2]   = complexFFTRaw[binM3Idx+1];
										raw[direction][coupler][pin][storeIndex*2+1] = complexFFTRaw[binM3Idx];

										// also store the side band data
										sideStoreIndex = 2*(RF32SweptMeasureReadData->m_centerFreqStep[bandIndex] - stepIndex) + storeIndex;

										if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "Storing second dual (upper) side band freq %0.1f MHz at %d/%d. Raw: %f/%f \n", 
															(2 * RF32SweptMeasureReadData->m_centerFreqs[bandIndex] - *measure_freq_it)/1e6, sideStoreIndex*2, sideStoreIndex*2+1,
																		complexFFTRaw[bin1Idx], complexFFTRaw[bin1Idx+1]);

										raw[direction][coupler][pin][sideStoreIndex*2]   = complexFFTRaw[bin1Idx];	//dual side band
										raw[direction][coupler][pin][sideStoreIndex*2+1] = complexFFTRaw[bin1Idx+1]; //dual side band
										dualBand = true;
									}
								}
							}
						} //end for pin
						stepCount++;
						startDex += samples*2;
						stopDex  += samples*2;
					} // end for coupler
					storeIndex++;
					if (dualBand) dualSideBandCount++;
					if (*measure_freq_it == RF32SweptMeasureReadData->m_centerFreqs[bandIndex])
						storeIndex += dualSideBandCount;
					measure_freq_it++;
				} // end for stepIndex
				if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "*** Band complete: %d sidebands added, starting Loc for next band %d\n\n",dualSideBandCount, storeIndex);
				dualSideBandCount = 0;
			} // end for bandIndex
		} // end for direction

		// S parameters measured				 [d][c][p]     [d][c][p]
		FloatS1D S11meas = MATH.ComplexDivide(raw[0][1][0], raw[0][0][0]);
		FloatS1D S21meas = MATH.ComplexDivide(raw[0][1][1], raw[0][0][0]);
		FloatS1D S22meas = MATH.ComplexDivide(raw[1][1][1], raw[1][0][1]);
		FloatS1D S12meas = MATH.ComplexDivide(raw[1][1][0], raw[1][0][1]);

		if (!S11meas.GetSize())
			S11meas.Resize(numFreqs * 2, 0.0);
		if (!S21meas.GetSize())
			S21meas.Resize(numFreqs * 2, 0.0);
		if (!S12meas.GetSize())
			S12meas.Resize(numFreqs * 2, 0.0);
		if (!S22meas.GetSize())
			S22meas.Resize(numFreqs * 2, 0.0);

		// calibrated S parameters
		FloatS1D S11act, S21act, S22act, S12act;

		// perform calibration if applicable
		if (RF32SweptMeasureReadData->m_data_mode == RF_DATA_CALIBRATED)
		{
			// error term variables
			FloatS1D e00(numFreqs*2, 0.0);
			FloatS1D e11(numFreqs*2, 0.0);
			FloatS1D e10e01(numFreqs*2, 0.0);
			FloatS1D e10e32(numFreqs*2, 0.0);
			FloatS1D e30(numFreqs*2, 0.0);
			FloatS1D e22(numFreqs*2, 0.0);
			FloatS1D e33(numFreqs*2, 0.0);
			FloatS1D e22r(numFreqs*2, 0.0);
			FloatS1D e23e32(numFreqs*2, 0.0);
			FloatS1D e11r(numFreqs*2, 0.0);
			FloatS1D e23e01(numFreqs*2, 0.0);
			FloatS1D e03(numFreqs*2, 0.0);

			// get data from cache
			RF_RCV_PATH path = RF32ReceivePath->GetCache(instance);

			// loop all frequencies
			for (unsigned long frequency = 0 ; frequency < numFreqs ; frequency++)
			{
				// read cal factors for 1st port
				double* one_port_terms1 = RF32ReadCalFactors->Get(RF32_SWEPT_ONE_PORT_ERROR_TERM, port, path-RF_RCV_PATH_3, 0, 0, 0, 0, 0, 0, RF32SweptMeasureReadData->m_frequencies[frequency], false);
				if (one_port_terms1)
				{
					// debug
					if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "(%d,%d,%d,%d,%f) e00=[%f][%f] e11=[%f][%f] e10e01=[%f][%f]\n", port, path-RF_RCV_PATH_3, generator, dig, RF32SweptMeasureReadData->m_frequencies[frequency], 
										 one_port_terms1[0], one_port_terms1[1], one_port_terms1[2], one_port_terms1[3], one_port_terms1[4], one_port_terms1[5]);

					// save error onePortTerms
					unsigned long index = frequency * 2;
					e00[index] =      one_port_terms1[0];
					e00[index+1] =    one_port_terms1[1];
					e11[index] =      one_port_terms1[2];
					e11[index+1] =    one_port_terms1[3];
					e10e01[index] =   one_port_terms1[4];
					e10e01[index+1] = one_port_terms1[5];
				}
				else
				{
					// debug
					if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "No one port error terms found for port: %d, path: %d, frequency: %5.3f MHz)\n", port, path, RF32SweptMeasureReadData->m_frequencies[frequency]/1e6);
				}

				// read cal factors for paired_port
				double* one_port_terms2 = RF32ReadCalFactors->Get(RF32_SWEPT_ONE_PORT_ERROR_TERM, paired_port, path-RF_RCV_PATH_3, 0, 0, 0, 0, 0, 0, RF32SweptMeasureReadData->m_frequencies[frequency], false);
				if (one_port_terms2)
				{
					// debug
					if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "(%d,%d,%d,%d,%f) e33=[%f][%f] e22r=[%f][%f] e23e32=[%f][%f]\n", paired_port, path-RF_RCV_PATH_3, generator, dig, RF32SweptMeasureReadData->m_frequencies[frequency], 
										 one_port_terms2[0], one_port_terms2[1], one_port_terms2[2], one_port_terms2[3], one_port_terms2[4], one_port_terms2[5]);

					// save error terms
					unsigned long index = frequency * 2;
					e33[index] =        one_port_terms2[0];
					e33[index+1] =      one_port_terms2[1];
					e22r[index] =       one_port_terms2[2];
					e22r[index+1] =     one_port_terms2[3];
					e23e32[index] =     one_port_terms2[4];
					e23e32[index+1] =   one_port_terms2[5];
				}
				else
				{
					// debug
					if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "No one port error terms found for port: %d, path: %d, frequency: %5.3f MHz)\n", port, path, RF32SweptMeasureReadData->m_frequencies[frequency]/1e6);
				}

					// read two port cal factors
				double* two_port_terms = RF32ReadCalFactors->Get(RF32_SWEPT_TWO_PORT_ERROR_TERM, port, paired_port, path-RF_RCV_PATH_3, dig-1, 0, 0, 0, 0, RF32SweptMeasureReadData->m_frequencies[frequency], false);
				if (two_port_terms)
				{
					// debug
					if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "(%d,%d,%d,%d,%f) e30=[%f][%f] e03=[%f][%f] e22=[%f][%f] e10e32=[%f][%f] e11r=[%f][%f] e23e01=[%f][%f]\n", port, paired_port, path-RF_RCV_PATH_3, dig, 
										 RF32SweptMeasureReadData->m_frequencies[frequency], two_port_terms[0], two_port_terms[1], two_port_terms[2], two_port_terms[3], two_port_terms[4], two_port_terms[5], two_port_terms[6], 
										 two_port_terms[7], two_port_terms[8], two_port_terms[9], two_port_terms[10], two_port_terms[11]);

					// save error terms
					unsigned long index = frequency * 2;
					e30[index] =        two_port_terms[0];
					e30[index+1] =      two_port_terms[1];
					e03[index] =        two_port_terms[2];
					e03[index+1] =      two_port_terms[3];
					e22[index] =        two_port_terms[4];
					e22[index+1] =      two_port_terms[5];
					e10e32[index] =     two_port_terms[6];
					e10e32[index+1] =   two_port_terms[7];
					e11r[index] =       two_port_terms[8];
					e11r[index+1] =     two_port_terms[9];
					e23e01[index] =     two_port_terms[10];
					e23e01[index+1] =   two_port_terms[11];
				}
				else
				{
					// debug
					if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "No two port error terms found for ports: %d/%d, path: %d, dig: %d, frequency: %5.3f MHz)\n", port, paired_port, path-RF_RCV_PATH_3, dig, RF32SweptMeasureReadData->m_frequencies[frequency]/1e6);
				}
		 }

			// create a complex array of one
			FloatS1D one(numFreqs * 2, 0.0);
			for (unsigned long real_index = 0 ; real_index < one.GetSize() ; real_index += 2)
				one[real_index] = 1.0;

			// calculate actual S-parameters
			FloatS1D s11 = MATH.ComplexDivide(S11meas - e00, e10e01);	// (S11m - e00) / e10e01
			FloatS1D s22 = MATH.ComplexDivide(S22meas - e33, e23e32);	// (S22m - e33) / e23e32
			FloatS1D s21 = MATH.ComplexDivide(S21meas - e30, e10e32);	// (S21m - e30) / e10e32
			FloatS1D s12 = MATH.ComplexDivide(S12meas - e03, e23e01);	// (S12m - e03) / e23e01

			if (!s11.GetSize())
				s11.Resize(numFreqs * 2, 0.0);
			if (!s21.GetSize())
				s21.Resize(numFreqs * 2, 0.0);
			if (!s12.GetSize())
				s12.Resize(numFreqs * 2, 0.0);
			if (!s22.GetSize())
				s22.Resize(numFreqs * 2, 0.0);

			// Calculate Denominator 
			FloatS1D td1 = one + MATH.ComplexMultiply(s11, e11);			// 1 + e11 * (S11m - e00) / e10e01
			FloatS1D td2 = one + MATH.ComplexMultiply(s22, e22r);			// 1 + e22r * (S22m - e33) / e23e32
			FloatS1D td3 = MATH.ComplexMultiply(e22, e11r);						// e22 * e11r
			td3 = MATH.ComplexMultiply(td3, s12);											// e22 * e11r * (S12m-e03) / e23e01
			td3 = MATH.ComplexMultiply(td3, s21);											// e22 * e11r * (S12m-e03) / e23e01 * (S21m - e30) / e10e32
			FloatS1D den = MATH.ComplexMultiply(td1, td2) - td3;			// [1 + e11 * (S11m - e00) / e10e01] * [1 + e22r * (S22m - e33) / e23e32] - e22 * e11r * (S21m - e30) / e10e32 * (S12m - e03) / e23e01

			// Calculate S11act                                   		
			FloatS1D t1 = MATH.ComplexMultiply(s11, td2);							// (S11m - e00) / e10e01 * (1 + e22r * (S22m - e33) / e23e32)       
			FloatS1D t2 = MATH.ComplexMultiply(e22, s21);							// e22 * (S21m - e30) / e10e32		
			t2 = MATH.ComplexMultiply(t2, s12);												// e22 * (S21m - e30) / e10e32 * (S12m - e03) / e23e01
			S11act = MATH.ComplexDivide(t1 - t2, den);								// ((S11m - e00) / e10e01 * (1 + e22r * (S22m - e33) / e23e32) - e22 * (S21m - e30) / e10e32 * (S12m - e03) / e23e01) / den

			// Calculate S21act                                   		                     		
			S21act = one + MATH.ComplexMultiply(e22r - e22, s22);			// 1 + (e22r - e22) * (S22m-e33) / e23e32)
			S21act = MATH.ComplexMultiply(S21act, s21);								// (1 + (e22r - e22) * (S22m-e33) / e23e32)) * (S21m - e30) / e10e32
			S21act = MATH.ComplexDivide(S21act, den);									// ((1 + (e22r - e22) * (S22m-e33) / e23e32)) * (S21m - e30) / e10e32) / den

			// Calculate S22act                                   		                     		
			t1 = MATH.ComplexMultiply(s22, td1);											// (S22m - e33) / e23e32 * (1 + e11 * (S11m - e00) / e10e01)       
			t2 = MATH.ComplexMultiply(e11r, s21);											// e11r * (S21m - e30) / e10e32		
			t2 = MATH.ComplexMultiply(t2, s12);												// e11r * (S21m - e30) / e10e32 * (S12m - e03) / e23e01
			S22act = MATH.ComplexDivide(t1 - t2, den);								// ((S22m - e33) / e23e32 * (1 + e11 * (S11m - e00) / e10e01) - e11r * (S21m - e30) / e10e32 * (S12m - e03) / e23e01) / den

			// Calculate S12act                                   		                     		
			S12act = one + MATH.ComplexMultiply(e11 - e11r, s11);			// 1 + (e11 - e11r) * (S11m - e00) / e10e01
			S12act = MATH.ComplexMultiply(S12act, s12);								// (1 + (e11 - e11r) * (S11m - e00) / e10e01) * (S12m - e03) / e23e01
			S12act = MATH.ComplexDivide(S12act, den);									// ((1 + (e11 - e11r) * (S11m - e00) / e10e01) * (S12m - e03) / e23e01) / den
		}

		// calculate and store results
		double *data = NULL;
		FloatS1DRef ref = value[site][pin_index];
		ref.GetPointers(data, dummy);
		for (unsigned long frequency = 0 ; frequency < (numFreqs * 2) ; frequency += 2)
		{
			// raw
			double results[8];
			if (RF32SweptMeasureReadData->m_data_mode == RF_DATA_RAW)
			{
				results[0] = S11meas[frequency];
				results[1] = S11meas[frequency + 1];
				results[2] = S21meas[frequency];
				results[3] = S21meas[frequency + 1];
				results[4] = S12meas[frequency];
				results[5] = S12meas[frequency + 1];
				results[6] = S22meas[frequency];
				results[7] = S22meas[frequency + 1];
			}
			// calibrate results with s2p now
			else if (uCal) 
			{
				FloatS3D resultMatrixFromUcal (2,2,2);
				//double frequency = RF32MeasureFrequency->GetCache(instance);
				//2 x 2 matrices of complex numbers (therefore 2 x 2 x 2)
				FloatS3D gammaTotal (2,2,2);
				FloatS3D uCalp1 (2,2,2);
				FloatS3D uCalp2 (2,2,2);

				double freq = RF32SweptMeasureReadData->m_frequencies[frequency / 2];
				
				///get S terms from s2p user cal file
				// For 2-port S-parameters, the measure pins are always passed as pairs.
				// The pin and paired-pin indexes will always be 0 and 1
				// in the 2 port pinlist therefore we need to pass these indexes into
				// RFUserCal::GetRIPair() routine in order to retrieve the correct S-parameters
				// values for each pin. - SPR160697
				// 
				FloatS1D s11p1 = uCal->GetRIPair(site,0,freq, RF_S11);
				FloatS1D s21p1 = uCal->GetRIPair(site,0,freq, RF_S21);
				FloatS1D s12p1 = uCal->GetRIPair(site,0,freq, RF_S12);
				FloatS1D s22p1 = uCal->GetRIPair(site,0,freq, RF_S22);

				FloatS1D s11p2 = uCal->GetRIPair(site2,1,freq, RF_S11);
				FloatS1D s21p2 = uCal->GetRIPair(site2,1,freq, RF_S21);
				FloatS1D s12p2 = uCal->GetRIPair(site2,1,freq, RF_S12);
				FloatS1D s22p2 = uCal->GetRIPair(site2,1,freq, RF_S22);

			//assign 2x2 matrices
			gammaTotal[0][0][0] = S11act[frequency];
			gammaTotal[0][0][1] = S11act[frequency + 1];

			gammaTotal[0][1][0] = S21act[frequency];
			gammaTotal[0][1][1] = S21act[frequency + 1];

			gammaTotal[1][0][0] = S12act[frequency];
			gammaTotal[1][0][1] = S12act[frequency + 1];

			gammaTotal[1][1][0] = S22act[frequency];
			gammaTotal[1][1][1] = S22act[frequency + 1];

			uCalp1[0][0][0] = s11p1[0];
			uCalp1[0][0][1] = s11p1[1];

			uCalp1[0][1][0] = s21p1[0];
			uCalp1[0][1][1] = s21p1[1];

			uCalp1[1][0][0] = s12p1[0];
			uCalp1[1][0][1] = s12p1[1];

			uCalp1[1][1][0] = s22p1[0];
			uCalp1[1][1][1] = s22p1[1];

			uCalp2[0][0][0] = s11p2[0];
			uCalp2[0][0][1] = s11p2[1];

			uCalp2[0][1][0] = s21p2[0];
			uCalp2[0][1][1] = s21p2[1];

			uCalp2[1][0][0] = s12p2[0];
			uCalp2[1][0][1] = s12p2[1];

			uCalp2[1][1][0] = s22p2[0];
			uCalp2[1][1][1] = s22p2[1];

			//invert both s2p matrices, then convert them into T terms
			uCalp1 = RF32_MATH::inverse2by2Matrix(RF32_MATH::convert2by2StoTmatrix(uCalp1));
			uCalp2 = RF32_MATH::inverse2by2Matrix(RF32_MATH::convert2by2StoTmatrix(uCalp2));

			//convert gammaTotal to T
			gammaTotal = RF32_MATH::convert2by2StoTmatrix(gammaTotal);

			//now we can multiply gammaTotal * inverted uCalp1 * inverted uCalp2 to get the result
			resultMatrixFromUcal = RF32_MATH::multiply2by2Matrix(RF32_MATH::multiply2by2Matrix(uCalp1, gammaTotal),
														 uCalp2);

			resultMatrixFromUcal = RF32_MATH::convert2by2TtoSmatrix(resultMatrixFromUcal);
			//result matrix has new results! Pass

			results[0] = resultMatrixFromUcal[0][0][0];
			results[1] = resultMatrixFromUcal[0][0][1];
			results[2] = resultMatrixFromUcal[0][1][0];
			results[3] = resultMatrixFromUcal[0][1][1];
			results[4] = resultMatrixFromUcal[1][0][0];
			results[5] = resultMatrixFromUcal[1][0][1];
			results[6] = resultMatrixFromUcal[1][1][0];
			results[7] = resultMatrixFromUcal[1][1][1];

			}
			else
			{
				// store temporary results
				results[0] = S11act[frequency];
				results[1] = S11act[frequency + 1];
				results[2] = S21act[frequency];
				results[3] = S21act[frequency + 1];
				results[4] = S12act[frequency];
				results[5] = S12act[frequency + 1];
				results[6] = S22act[frequency];
				results[7] = S22act[frequency + 1];
			}

			// loop for s11, s21, s22, s12
			for (unsigned short n = 0 ; n < 4 ; n++)
			{
				// get each pair
				double r = results[n * 2];
				double i = results[n * 2 + 1];
				double ss = r * r + i * i;

				// just return real and imaginary
				if (RF32SweptMeasureReadData->m_result_type == RF_VECTOR_CARTESIAN)
				{
					*data++ = r;
					*data++ = i;
				}

				// convert to log polar
				else if (RF32SweptMeasureReadData->m_result_type == RF_VECTOR_LOG_POLAR)
				{
					*data++ = 10.0 * log10(ss);
					*data++ = atan2(i, r);
				}

				// convert to log polar
				else if (RF32SweptMeasureReadData->m_result_type == RF_VECTOR_POLAR)
				{
					*data++ = sqrt(ss);
					*data++ = atan2(i, r);
				}
			}
		}
	}
}


