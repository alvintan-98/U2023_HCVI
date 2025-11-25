//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// raven_read.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2016-08-10 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// /vobs/idrivers
#include "rf/raven/raven.h"
#include "rf/raven/raven_debug.h"
#include "support_lib/rf/rf_math.h"
#include "rf/raven/raven_properties.h"

// /vobs/ltx_sys
#include "fftw/mathConstants.h"


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace RAVEN;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_ENVELOPE_POWER_READ::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_ENVELOPE_POWER_READ::Read(const utl_IPinML& pins, FloatM1D& value)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG("UTL_RAVEN_PR_ENVELOPE_POWER_READ::Read()");

	// get digitizer pins from setup manager and internal version
	unsigned short num_pins = pins.GetNumPins();
	PinML dig_pins = RAVENSM->GetDIGPins();
	utl_IPinML dig_pins_int = UTL_GetInternalPinML(dig_pins);

	// wait for capture to finish
	BoolM1D timeout(dig_pins.GetNumPins());
	RAVENDSPPM->GetProperty(UTL_DSP_PR_WAIT, dig_pins, timeout);
	if (timeout.AnyEqual(true))
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Capture not started or not done yet", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
		return;
	}

	// read accumulated power
	FloatM1D power(num_pins), power_sim(num_pins);
	RAVENDSPPM->ReadProperty(UTL_DSP_PR_ENVELOPE_POWER, dig_pins, power, power_sim);

	// loop pins
	utl_IPinMLIter i_pin, i_dig_pin;
	utl_IRWFloatM1DIter i_value(value, i_pin);
	for (i_pin = pins.Begin(), i_dig_pin = dig_pins_int.Begin(); !i_pin.End(); i_pin++, i_dig_pin++)
	{
		// get pin info
		int instance = i_pin->GetInstance();
		SITE site = i_pin->GetSite();
		int pin_index = i_pin->GetPinIndex();

		// convert to dBm
		double power_raw = 10.0 * log10(power[site][pin_index] * 10.0 + 1e-21);

		//get s2p cal values
		double uCalOffset = 0.0;
		RFUserCal* uCal = RAVENSetUserCal->getUserCal();
		if (uCal)
		{
			FloatS1D s21Pair = uCal->GetRIPair(site, pin_index, RAVENMeasureFrequency->GetCache(instance), RF_S21);
			uCalOffset = 10.0 * log10(s21Pair[0] * s21Pair[0] + s21Pair[1] * s21Pair[1]);
		}

		// apply calfactors
		double if_response = (RAVENFIRFilterCopy->GetCache(instance) ? 0.0 : RAVENIFResponse->GetCache(instance));
		double power_cal = power_raw - (RAVENRFGain->GetCache(instance) + RAVENIFGain->GetCache(instance) + if_response + RAVENMeasureLevelOffset->GetCache(instance) + uCalOffset);
		*i_value = power_cal;
		if (RAVENDebugActive)
			RAVEN_DEBUG(RF_DEBUG_INFO, "  POWER: RAW=%f CAL=%f\n", power_raw, power_cal);
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_FREQUENCY_DOMAIN_READ::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_FREQUENCY_DOMAIN_READ::Read(const utl_IPinML& pins, FloatM2D& value)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG("UTL_RAVEN_PR_FREQUENCY_DOMAIN_READ::Read()");

	// get pin information
	unsigned short num_pins = pins.GetNumPins();
	PinML dig_pins = RAVENSM->GetDIGPins();
	utl_IPinML dig_ipins = UTL_GetInternalPinML(dig_pins);

	// wait for capture to finish
	BoolM1D timeout(dig_pins.GetNumPins());
	RAVENDSPPM->GetProperty(UTL_DSP_PR_WAIT, dig_pins, timeout);
	if (timeout.AnyEqual(true))
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Capture not started or not done yet", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
		return;
	}

	// initial parameters
	unsigned long data_size = value.GetSize(1);
	bool power_fft = (PRS->FrequencyDomainReadData()->_fft_type != RF_FFT);
	bool calibrated = (PRS->FrequencyDomainReadData()->_data_mode == RF_DATA_CALIBRATED);
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_INFO, "BUFFER=%ld CALIBRATED=%c POWER=%c\n", data_size, calibrated ? 'T' : 'F', power_fft ? 'T' : 'F');

	// local storage for waveform (make sure pointer is NULL)
	UTL_DSP_WAVEFORM* waveform[num_pins];
	for (unsigned short pin_index = 0; pin_index < num_pins; pin_index++)
		waveform[pin_index] = NULL;

	// loop both rf and dig pins
	double sample_rate[num_pins];
	bool ddc[num_pins], capt_ddc[num_pins], read_ddc[num_pins];
	unsigned long samples[num_pins];
	unsigned long loops[num_pins];
	unsigned long fd_size[num_pins];
	bool enable_fir[num_pins];
	RAVENTimeDomainRead->_fir_filter.Resize(dig_pins.GetNumPins(), RAVEN_FILTER_SAMPLES);
	for (utl_IPinMLIter i_pin = pins.Begin(), i_dig_pin = dig_ipins.Begin(); !i_pin.End(); i_pin++, i_dig_pin++)
	{



		// get pin data
		int instance = i_pin->GetInstance();
		SITE site = i_pin->GetSite();
		unsigned short pin_index = i_pin->GetPinIndex();
		unsigned short dig = RAVENHW->GetDIGIndexR(i_dig_pin->GetResource());

		// get info for each pin (no sites)
		if (!waveform[pin_index])
		{
			// get waveform
			StringS wave = "__RAVEN_" + dig_pins[pin_index].GetName();
			waveform[pin_index] = dynamic_cast<UTL_DSP_WAVEFORM*>(RAVENWM->FindWaveform(wave));
			if (!waveform[pin_index])
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
				return;
			}

			// get data from cache and calculate array sizes
			sample_rate[pin_index] = RAVENSampleRate->GetCache(instance);
			capt_ddc[pin_index] = RAVENDownConversion->GetCache(instance);
			read_ddc[pin_index] = RAVENDownConversionRead->GetCache(instance);
			ddc[pin_index] = capt_ddc[pin_index] || read_ddc[pin_index];
			samples[pin_index] = RAVENSamples->GetCache(instance);
			loops[pin_index] = RAVENLoops->GetCache(instance);



                        enable_fir[pin_index] = (calibrated && !RAVENFIRFilterCopy->GetCache(instance) && !capt_ddc[pin_index]);


//std::cout<<"Raven_read. ReadFreqDomain. Enable Fir Filter: " << enable_fir[pin_index]   << std::endl;



                        bool utp = (RAVENAverageMode->GetCache(instance) == RF_AVERAGE_UTP || RAVENAverages->GetCache(instance) == 1);
			fd_size[pin_index] = RFS::MATH::FFTSize(samples[pin_index], ddc[pin_index], power_fft);
			if (RAVENDebugActive)
				RAVEN_DEBUG(RF_DEBUG_INFO, "INDEX=%d WAVE=%s RATE=%f COMPLEX=%c/%c SAMPLES=%ld LOOPS=%ld UTP=%c FFT=%ld FFT=%c\n", pin_index, (const char*)wave, sample_rate[pin_index],
										capt_ddc[pin_index] ? 'T' : 'F', read_ddc[pin_index] ? 'T' : 'F', samples[pin_index], loops[pin_index], utp ? 'T' : 'F', fd_size[pin_index], enable_fir[pin_index] ? 'T' : 'F');

			// utp averaging
			if (utp)
			{
				// read data from digitizer
				unsigned long td_size = samples[pin_index] * (ddc[pin_index] ? 2 : 1);
				unsigned long raw_size = td_size * loops[pin_index];
				m_td_data.Resize(1, raw_size);
				RAVENTimeDomainRead->ReadRaw(dig_pins[pin_index], waveform[pin_index], 0, raw_size, m_td_data, -1, enable_fir[pin_index]);



                                //std::cout<<"raven_read.in UTP. read Time Domain Raw. Max: " << MATH.Max(m_td_data[site][pin_index]) << "\t FFT Array Min: " <<MATH.Min(m_td_data[site][pin_index]) << std::endl;

				// no loops
				if (loops[pin_index] == 1)
				{
					// apply hann window (if applicable)
					if (RAVENSyncMode->GetCache() == RF_SYNC_MODE_ASYNCHRONOUS)
						RFS::MATH::ApplyHannWindow(td_size, ddc[pin_index], m_td_data);

					// perform fft
					if (data_size == fd_size[pin_index])
						value.SetValue(pin_index, RFS::MATH::FFT(power_fft, ddc[pin_index], m_td_data[0]));
					else if (data_size > fd_size[pin_index])
					{
						value[pin_index].Slice(0, fd_size[pin_index] - 1) = RFS::MATH::FFT(power_fft, ddc[pin_index], m_td_data[0]);
                                                double invalid_value = RAVENInvalidMeasureValue->GetCache(instance);
                                                for (int i = fd_size[pin_index] ; i <= (data_size-1) ; i++)
  						  value[pin_index].Slice(i,i) = invalid_value;
					}
					else
					{
						UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Data container not large enough to hold FFT", UTL_VOID, NO_SITES, "User size", IntS(data_size), "Data size", IntS(fd_size[pin_index]),
														__FILE__, __LINE__);
						return;
					}
					if (RAVENDebugActive)
						RFS::MATH::ArrayDump("FD:RAW", value[pin_index]);
				}

				// multiple loops
				else
				{
					// perform fft (on each slice)
					for (unsigned long loop = 0; loop < loops[pin_index]; loop++)
					{
						// get time domain slice
						FloatM1D td_data_m1d = m_td_data[0].Slice(loop * td_size, (loop + 1) * td_size - 1);

						// apply hann window (if applicable)
						if (RAVENSyncMode->GetCache() == RF_SYNC_MODE_ASYNCHRONOUS)
							RFS::MATH::ApplyHannWindow(td_size, ddc[pin_index], td_data_m1d);

						// perform fft
						value[pin_index].Slice(loop * fd_size[pin_index], (loop + 1) * fd_size[pin_index] - 1) = RFS::MATH::FFT(power_fft, ddc[pin_index], td_data_m1d);
					}
				}

                                //std::cout<<"raven_read.After UTP. FFT Array Max: " << MATH.Max(value[site][pin_index]) << "\t FFT Array Min: " <<MATH.Min(value[site][pin_index]) << std::endl;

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
					value[pin_index].Slice(fd_size[pin_index], data_size - 1) = RAVENInvalidMeasureValue->GetCache(instance);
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
		if (PRS->FrequencyDomainReadData()->_data_mode == RF_DATA_CALIBRATED)
		{
			// calculate cal factor to be applied to data


                        //std::cout<<"raven_read. readFrequencyDomain. Raven Gain: " << RAVENRFGain->GetCache(instance)  << "\tif Gain: " <<  RAVENIFGain->GetCache(instance) << "\t measure Level Offset: " << RAVENMeasureLevelOffset->GetCache(instance) <<std::endl;

			double calfactor = pow(10.0, (RAVENRFGain->GetCache(instance) + RAVENIFGain->GetCache(instance)) / (power_fft ? 10.0 : 20.0)) * pow(10.0, RAVENMeasureLevelOffset->GetCache(instance) / 
			                   (power_fft ? 10.0 : 20.0));
			if (RAVENDebugActive)
				RAVEN_DEBUG(RF_DEBUG_INFO, "CAL=%f (RF=%f IF=%f PWR=%c OFF=%f\n", calfactor, RAVENRFGain->GetCache(instance), RAVENIFGain->GetCache(instance), power_fft ? 'T' : 'F', 
				            RAVENMeasureLevelOffset->GetCache(instance));

                        //std::cout<<"raven_read. readFrequencyDomain. calfactor: " << calfactor  << std::endl;




                        //std::cout<<"raven_read. FFT Array Max: " << MATH.Max(value[site][pin_index]) << "\t FFT Array Min: " <<MATH.Min(value[site][pin_index]) << std::endl;


			// apply calfactor
			value[site][pin_index] /= calfactor;
		}
	}

	// post processing for log versions
	if (PRS->FrequencyDomainReadData()->_fft_type == RF_LOG_DBM || PRS->FrequencyDomainReadData()->_fft_type == RF_LOG_DBC)
	{
		value = UTL_MATH::Log(value * 10.0 + 1e-21) * 10.0;
		if (PRS->FrequencyDomainReadData()->_fft_type == RF_LOG_DBC)
			for (short i = 0; i < num_pins; ++i)
				value.SetValue(i, value[i] - UTL_MATH::Max(value[i]));
		if (RAVENDebugActive)
			RFS::MATH::ArrayDump("FD:LOG", value);
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_MEASURE_READ::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_MEASURE_READ::Read(const utl_IPinML& pins, FloatM1D& value)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG("UTL_RAVEN_PR_MEASURE_READ::Read()");

	// get digitizer pins
	unsigned short num_pins = pins.GetNumPins();
	PinML dig_pins = RAVENSM->GetDIGPins();
	utl_IPinML dig_pins_int = UTL_GetInternalPinML(dig_pins);

	// wait for capture to finish
	BoolM1D timeout(dig_pins.GetNumPins());
	RAVENDSPPM->GetProperty(UTL_DSP_PR_WAIT, dig_pins, timeout);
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
		int instance = i_pin->GetInstance();
		RF_PORT port = (RF_PORT)i_pin->GetBoardChannel();
		SITE site = i_pin->GetSite();
		int pin_index = i_pin->GetPinIndex();
		RF_BRICK brick = RAVEN_BRICK_PORT(port);
		RF_MODULE module = RAVEN_PORT_MOD(port);
		unsigned short dig = RAVENHW->GetDIGIndexR(i_dig_pin->GetResource());

		// power in dBm
		double power = 0.0;

		// use detector
		if (RAVENSM->UseLogAmp())
		{
			// calculating power(dBm) = DetectorSlope x DetectorVoltage + DetectorOffset
			RAVENHW->EnableSBCClock();
			double volts = RAVENHW->GetPortModule(port)->ReadMonitor(RF_PORT_DETECTOR_5);
			RAVENHW->DisableSBCClock();
			double powerRaw = (volts - 0.6) * (-40.0); // dBm
			double slope = RAVENIFDetSlope->GetCache(instance);
			double offset = RAVENIFDetOffset->GetCache(instance);
			power = slope * powerRaw + offset;
			if (RAVENDebugActive)
				RAVEN_DEBUG(RF_DEBUG_INFO, "DETECTOR: RAW=%fV/%fdBm * SLOPE=%f + OFFSET=%f = PWR=%f\n", volts, powerRaw, slope, offset, power);
		}

		// use digitizer
		else
		{
			// process waveform
			if (!waveform[pin_index])
			{
				// get waveform
				StringS wave = "__RAVEN_" + dig_pins[pin_index].GetName();
				waveform[pin_index] = dynamic_cast<UTL_DSP_WAVEFORM*>(RAVENWM->FindWaveform(wave));
				if (!waveform[pin_index])
				{
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
					return;
				}

				// get data from cache
				unsigned short read_dec = RAVENDecimationRatioRead->GetCache(instance);
				capt_ddc[pin_index] = RAVENDownConversion->GetCache(instance);
				read_ddc[pin_index] = RAVENDownConversionRead->GetCache(instance);
				samples[pin_index] = RAVENSamples->GetCache(instance);
				sample_rate[pin_index] = RAVENSampleRate->GetCache(instance);
				bin[pin_index] = RAVENBin->GetCache(instance);
				utp[pin_index] = (RAVENAverageMode->GetCache(instance) == RF_AVERAGE_UTP || RAVENAverages->GetCache(instance) == 1);
				if (RAVENDebugActive)
					RAVEN_DEBUG(RF_DEBUG_INFO, "DIGITIZER: SAMPLES=%ld RATE=%f UTP=%ld BIN=%ld DDC=%c/%c DEC=%d\n", samples[pin_index], sample_rate[pin_index], utp[pin_index], bin[pin_index],
											capt_ddc[pin_index] ? 'T' : 'F', read_ddc[pin_index] ? 'T' : 'F', read_dec);

				// utp averaging
				if (utp[pin_index])
				{
					// read raw data
					unsigned long raw_size = samples[pin_index] * (capt_ddc[pin_index] || read_ddc[pin_index] ? 2 : 1);
					m_td_data.Resize(1, raw_size);
					RAVENTimeDomainRead->ReadRaw(dig_pins[pin_index], waveform[pin_index], 0, raw_size, m_td_data);
				}
			}

			// utp averaging power calculation
			if (utp[pin_index])
			{
				// get native pointer to time domain data
				double* p_td = RFS::MATH::S1DRef(m_td_data[site][0]);

				// calculate power
				double real = 0.0, imag = 0.0;
				if (capt_ddc[pin_index] || read_ddc[pin_index])
					RFS::MATH::ComplexAverage(samples[pin_index], p_td, real, imag);
				else
					RFS::MATH::DFT(samples[pin_index], p_td, RAVENLOOffset->GetCache(instance), sample_rate[pin_index], real, imag);
				power = (real * real + imag * imag);
			}

			// power averaging
			else
				power = RAVENFrequencyDomainRead->m_fd_data_m1d[pin_index][site][bin[pin_index]];

			// convert to dBm
			power = 10.0 * log10(power * 10.0 + 1e-21);
		} // else using digitizer

		// get calibration factors
		double rf_gain = RAVENRFGain->GetCache(instance);
		double if_gain = RAVENIFGain->GetCache(instance);
		double if_response = (RAVENSM->UseDigitizer() && RAVENFIRFilterCopy->GetCache(instance) ? 0.0 : RAVENIFResponse->GetCache(instance));
		double level_offset = RAVENMeasureLevelOffset->GetCache(instance);
		double user_offset = 0.0;
		RFUserCal* user_cal = RAVENSetUserCal->getUserCal();
		if (user_cal)
		{
			FloatS1D s21 = user_cal->GetRIPair(site, pin_index, RAVENMeasureFrequency->GetCache(instance), RF_S21);
			user_offset = 10.0 * log10(s21[0] * s21[0] + s21[1] * s21[1]);
		}

		// apply calibration factors
		*i_value = power - (rf_gain + if_gain + if_response + level_offset + user_offset);
		if (RAVENDebugActive)
		{
			RAVEN_DEBUG(RF_DEBUG_INFO, "CALFACTORS: RF=%f IF=%f IFF=%f LEVEL OFFSET=%f USER OFFSET=%f\n", rf_gain, if_gain, if_response, level_offset, user_offset);
			RAVEN_DEBUG(RF_DEBUG_INFO, "POWER: RAW=%f CAL=%f\n", power, *i_value);
		}
	} // for( i_pin = pins.Begin()...
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_NOISE_MEASURE_READ::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_NOISE_MEASURE_READ::Read(const utl_IPinML& pins, FloatM2D& value)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG("UTL_RAVEN_PR_NOISE_MEASURE_READ::Read()");

	// get # of pins
	unsigned short num_pins = pins.GetNumPins();

	// get digitizer pins from setup manager and internal version
	PinML dig_pins = RAVENSM->GetDIGPins();
	utl_IPinML dig_pins_int = UTL_GetInternalPinML(dig_pins);

	// wait for capture to finish
	BoolM1D timeout(dig_pins.GetNumPins());
	RAVENDSPPM->GetProperty(UTL_DSP_PR_WAIT, dig_pins, timeout);
	if (timeout.AnyEqual(true))
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Capture not started or not done yet", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
		return;
	}

	// get secondary internal pins
	utl_IPinML secondary_pins = UTL_GetInternalPinML(RAVENNoiseMeasureSetup->m_pins);

	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_INFO, "PINS=%d BUFFER=%ld/%ld/%ld DIG=", num_pins, value.GetSize(0), value.GetSize(1), value.GetSize(2));

	// waveform (make sure pointer is NULL)
	UTL_DSP_WAVEFORM* waveform[num_pins];
	for (unsigned short pin_index = 0; pin_index < num_pins; pin_index++)
		waveform[pin_index] = NULL;

	// local storage per pin
	unsigned long averages[num_pins];
	unsigned long loops[num_pins];
	unsigned long raw_size[num_pins];
	FloatM1D power_average[2];
	power_average[0].Resize(num_pins);
	power_average[1].Resize(num_pins);
	FloatM1D noise_floor_sigma[2];
	noise_floor_sigma[0].Resize(num_pins);
	noise_floor_sigma[1].Resize(num_pins);

	// loop pins
	utl_IPinMLIter i_pin, i_src_pin, i_dig_pin;
	for (utl_IPinMLIter i_pin = pins.Begin(), i_src_pin = secondary_pins.Begin(), i_dig_pin = dig_pins_int.Begin(); !i_pin.End(); i_pin++, i_src_pin++, i_dig_pin++)
	{
		// get pin info
		int instance = i_pin->GetInstance();
		RF_PORT port = (RF_PORT)i_pin->GetBoardChannel();
		RF_PORT src_port = (RF_PORT)i_src_pin->GetBoardChannel();
		SITE site = i_pin->GetSite();
		int pin_index = i_pin->GetPinIndex();
		unsigned short dig = RAVENHW->GetDIGIndexR(i_dig_pin->GetResource());

		// get info for each pin (no sites)
		if (!waveform[pin_index])
		{
			// get waveform
			StringS wave = "__RAVEN_" + dig_pins[pin_index].GetName();
			waveform[pin_index] = dynamic_cast<UTL_DSP_WAVEFORM*>(RAVENWM->FindWaveform(wave));
			if (!waveform[pin_index])
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
				return;
			}

			// get data from cache
			averages[pin_index] = RAVENAverages->GetCache(instance);
			loops[pin_index] = RAVENLoops->GetCache(instance);

			// calculate actual size (could depend on user settings)
			raw_size[pin_index] = RAVEN_NOISE_SAMPLES * loops[pin_index];
			if (RAVENDebugActive)
				RAVEN_DEBUG(RF_DEBUG_INFO, "INDEX=%d WAVE=%s AVERAGES=%ld LOOPS=%ld SIZE=%ld\n", pin_index, (const char*)wave, averages[pin_index], loops[pin_index], raw_size[pin_index]);

			// read data from digitizer if utp averaging
			m_td_data.Resize(1, raw_size[pin_index]);
			RAVENTimeDomainRead->ReadRaw(dig_pins[pin_index], waveform[pin_index], 0, raw_size[pin_index], m_td_data);

			// calculate average noise power for hot (only for Y Fdut) and cold (for both)
			for (unsigned short loop = 0; loop < (RAVENMeasureStart->m_task == UTL_RF_NOISE_TERMINATION_MEASURE_SETUP_TASK ? 1 : 2); ++loop)
			{
				power_average[loop].SetValue(pin_index, RFS::MATH::PowerAverage(m_td_data[pin_index], averages[pin_index], loop, RAVEN_NOISE_SAMPLES, RAVEN_NOISE_FIRST_BIN, RAVEN_NOISE_LAST_BIN, 
				                             RAVEN_NOISE_SPUR_LIMIT, RAVEN_NOISE_LO_OFFSET_INDEX, RAVEN_NOISE_BANDWIDTH));
				if (RAVENDebugActive)
					RAVEN_DEBUG(RF_DEBUG_INFO, "LOOP=%d INDEX=%d PWR AVG=%15.12ff\n", (int)loop, pin_index, (double)power_average[loop][SITE_1][pin_index]);
			}
		}

		// get dut gain (power ratio)
		double Gdut = RAVENDUTGain->GetCache(instance);
		if (Gdut != RAVEN_NO_FLOAT)
			Gdut = pow(10.0, Gdut / 10.0);
			
		// get measure cal factors
		double frequency = RAVENMeasureFrequency->GetCache(instance);
		double* msr_cf = RAVENReadCalFactors->Get(RAVEN_NOISE_MEASURE, port, dig - 1, 0, 0, 0, 0, 0, 0, frequency, false);
		double* Gst = RAVENReadCalFactors->Get(RAVEN_NOISE_SOURCE_GAMMA, port, 0, 0, 0, 0, 0, 0, 0, frequency, false);
		double* Gm = RAVENReadCalFactors->Get(RAVEN_NOISE_MEASURE_GAMMA, port, 0, 0, 0, 0, 0, 0, 0, frequency, false);

		////////////////////////////////////////////////////////////////////////////
#if 0 //TODO
		if (NoiseDUTSpar != RAVEN_NO_FLOAT)
		{
                FloatS3D resultMatrixFromUcal(2, 2, 2);
                
                //2 x 2 matrices of complex numbers (therefore 2 x 2 x 2)
                FloatS3D gammaTotal(2, 2, 2);
                FloatS3D uCalp1(2, 2, 2);
                FloatS3D uCalp2(2, 2, 2);
                
               
                ///get user cal
                FloatS1D s11p1 = uCal->GetRIPair(port, frequency, RF_S11);
                FloatS1D s21p1 = uCal->GetRIPair(port, frequency, RF_S21);
                FloatS1D s12p1 = uCal->GetRIPair(port, frequency, RF_S12);
                FloatS1D s22p1 = uCal->GetRIPair(port, frequency, RF_S22);
                
                FloatS1D s11p2 = uCal->GetRIPair(src_port, frequency, RF_S11);
                FloatS1D s21p2 = uCal->GetRIPair(src_port, frequency, RF_S21);
                FloatS1D s12p2 = uCal->GetRIPair(src_port, frequency, RF_S12);
                FloatS1D s22p2 = uCal->GetRIPair(src_port, frequency, RF_S22);
                
                //assign 2x2 matrices
                gammaTotal[0][0][0] = NoiseDUTSpar[port][0] // S11 real
                gammaTotal[0][0][1] = NoiseDUTSpar[port][1] // S11 imag
                gammaTotal[0][1][0] = NoiseDUTSpar[port][4] // S12 real
                gammaTotal[0][1][1] = NoiseDUTSpar[port][5] // S12 imag
                gammaTotal[1][0][0] = NoiseDUTSpar[port][2] // S21 real
                gammaTotal[1][0][1] = NoiseDUTSpar[port][3] // S21 imag
                gammaTotal[1][1][0] = NoiseDUTSpar[port][6] // S22 real
                gammaTotal[1][1][1] = NoiseDUTSpar[port][7] // S22 imag
                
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
                uCalp1 = RFS::MATH::inverse2by2Matrix(RFS::MATH::convert2by2StoTmatrix(uCalp1));
                uCalp2 = RFS::MATH::inverse2by2Matrix(RFS::MATH::convert2by2StoTmatrix(uCalp2));
                
                //convert gammaTotal to T
                gammaTotal = RFS::MATH::convert2by2StoTmatrix(gammaTotal);
                
                //now we can multiply inverted uCalp1 * gammaTotal * inverted uCalp2 to get the result
                resultMatrixFromUcal = RFS::MATH::multiply2by2Matrix(RFS::MATH::multiply2by2Matrix(uCalp1, gammaTotal), 
                                                              uCalp2);
                
                resultMatrixFromUcal = RFS::MATH::convert2by2TtoSmatrix(resultMatrixFromUcal);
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
#endif
		////////////////////////////////////////////////////////////////////////////	

		// define factors
		double Fdut = 1.0, NFdut = 0.0;
		if (msr_cf)
		{
			// debug
			if (RAVENDebugActive)
				RAVEN_DEBUG(RF_DEBUG_INFO, "CALFACTOR MSR(%d,%d,%f)=%e/%e/%f/%f\n", port, dig - 1, frequency, msr_cf[0], msr_cf[1], msr_cf[2], msr_cf[3]);

			// get receiver's gain bandwidth calfactor
			double kBG = msr_cf[1];

			// get receiver's noise figure calfactor
			double NFsys = msr_cf[3];
			double Fsys = pow(10.0, NFsys / 10.0);

			// get the user's loadboard measure network and convert to linear (from measure level offset)
			double Glb_msr = pow(10.0, RAVENMeasureLevelOffset->GetCache(instance) / 10.0);

			// calculate adjusted noise figure
			double F = Fsys / Glb_msr;

			// apply s2p cal values
			double userOffset = 1.0;
			RFUserCal* uCal = RAVENSetUserCal->getUserCal();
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
			if (RAVENMeasureStart->m_task == UTL_RF_NOISE_TERMINATION_MEASURE_SETUP_TASK)
			{
				// get cold measurement
				double Ndut_c = power_average[0][site][pin_index];

				// get cold calfactor
				double Nc = msr_cf[0];

				// calculate the ENR of the terminated DUT
				double ENRdut = (Ndut_c / Nc - 1.0) * F;

				// calculates the noise factor
				Fdut = (ENRdut + 1.0) / Gdut;
				if (RAVENDebugActive)
					RAVEN_DEBUG(RF_DEBUG_INFO, "Gdut=%f,\tFdut=%f,\tNdut_c= %e, \n", log10(Gdut) * 10.0, Fdut, Ndut_c);
			}

			// calculate dut gain and Fdut for y Fdut mode
			else
			{
				// get sorce cal factors
				double* src_cf = RAVENReadCalFactors->Get(RAVEN_NOISE_SOURCE, src_port, 0, 0, 0, 0, 0, 0, 0, frequency, false);
				if (src_cf)
				{
					// debug
					if (RAVENDebugActive)
						RAVEN_DEBUG(RF_DEBUG_INFO, "CALFACTOR SRC(%d,%f) %f/%f/%f\n", src_port, frequency, src_cf[0], src_cf[1], src_cf[2]);

					// get cold and hot measurements
					double Ndut_c = power_average[1][site][pin_index];
					double Ndut_h = power_average[0][site][pin_index];

					// get the user's loadboard source network and convert to linear (from measure level offset)
					double Glb_src = pow(10.0, RAVENSourceLevelOffset->GetCache(instance) / 10.0);

					// read ENR calfactor (in dB), convert it to linear and apply loadboard source network gain
					double ENR = pow(10.0, src_cf[0] / 10.0) * Glb_src;

					// calculate the nh-nc term
					double Nh_Nc = 290.0 * kBG * ENR;

					// calculate dut gain (in power ratio units) and cache it (if applicable)
					if (Gdut == RAVEN_NO_FLOAT)
						Gdut = (Ndut_h - Ndut_c) / Nh_Nc;

					// calculate noise Fdut
					double Ydut = Ndut_h / Ndut_c;
					double Fsys_total = ENR / (Ydut - 1.0);
					Fdut = Fsys_total - (F - 1.0) / Gdut;

					// special case for pasive networks
					if (Gdut < 1.0 && Fdut < 1.0)
					{
						Fdut = Fsys_total / Fsys;
						Gdut = 1.0 / Fdut;
					}
					if (RAVENDebugActive)
						RAVEN_DEBUG(RF_DEBUG_INFO, "Ydut=%f Fsystotal=%f Gdut=%f, kBG=%e, Nh-Nc=%e, Fdut=%f,\tNdut_h = %e \tNdut_c= %e, \n", Ydut, Fsys_total, log10(Gdut) * 10.0, msr_cf[1], Nh_Nc, Fdut, Ndut_h, Ndut_c);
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
// UTL_RAVEN_PR_TIME_DOMAIN_READ::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_TIME_DOMAIN_READ::Read(const utl_IPinML& pins, FloatM2D& value)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG("UTL_RAVEN_PR_TIME_DOMAIN_READ::Read(%ld)", value.GetSize(1));

	// pin information
	unsigned short num_pins = pins.GetNumPins();
	PinML dig_pins = RAVENSM->GetDIGPins();
	utl_IPinML dig_pins_int = UTL_GetInternalPinML(dig_pins);

	// wait for capture to finish
	BoolM1D timeout(dig_pins.GetNumPins());
	RAVENDSPPM->GetProperty(UTL_DSP_PR_WAIT, dig_pins, timeout);
	if (timeout.AnyEqual(true))
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Capture not started or not done yet", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
		return;
	}

	// calibrated data requested
	bool calibrated = (PRS->TimeDomainReadData()->_data_mode == RF_DATA_CALIBRATED);

	// loop pins
	UTL_DSP_WAVEFORM* waveform[num_pins];
	for (unsigned short pin_index = 0; pin_index < num_pins; pin_index++)
		waveform[pin_index] = NULL;
	double sample_rate[num_pins];
	bool capt_ddc[num_pins], read_ddc[num_pins];
	unsigned long samples[num_pins];
	unsigned long loops[num_pins];
	unsigned long td_size = 0;
	bool enable_fir[num_pins];
	RAVENTimeDomainRead->_fir_filter.Resize(dig_pins.GetNumPins(), RAVEN_FILTER_SAMPLES);
	for (utl_IPinMLIter i_pin = pins.Begin(), i_dig_pin = dig_pins_int.Begin(); !i_pin.End(); i_pin++, i_dig_pin++)
	{
		// get pin info
		int instance = i_pin->GetInstance();
		SITE site = i_pin->GetSite();
		int pin_index = i_pin->GetPinIndex();
		unsigned short dig = RAVENHW->GetDIGIndexR(i_dig_pin->GetResource());

		// get info for each pin (no sites)
		if (!waveform[pin_index])
		{
			// get waveform
			StringS wave = "__RAVEN_" + dig_pins[pin_index].GetName();
			waveform[pin_index] = dynamic_cast<UTL_DSP_WAVEFORM*>(RAVENWM->FindWaveform(wave));
			if (!waveform[pin_index])
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
				return;
			}

			// get data from cache
			sample_rate[pin_index] = RAVENSampleRate->GetCache(instance);
			capt_ddc[pin_index] = RAVENDownConversion->GetCache(instance);
			read_ddc[pin_index] = RAVENDownConversionRead->GetCache(instance);
			samples[pin_index] = RAVENSamples->GetCache(instance);
			loops[pin_index] = RAVENLoops->GetCache(instance);
			enable_fir[pin_index] = (calibrated && !RAVENFIRFilterCopy->GetCache(instance) && !capt_ddc[pin_index]);
			unsigned long modulo = RFS::MATH::ResequencingModulo(sample_rate[pin_index], RAVENConverterRate->MaxConverterRate(), samples[pin_index], capt_ddc[pin_index]);
			if (RAVENDebugActive)
				RAVEN_DEBUG(RF_DEBUG_INFO, "SAMPLES=%ld RATE=%f COMPLEX=%c/%c RATIO=%d LOOPS=%ld MODULO=%d FIR=%c\n", samples[pin_index], sample_rate[pin_index], capt_ddc[pin_index] ? 'T' : 'F',
										read_ddc[pin_index] ? 'T' : 'F', RAVENDecimationRatioRead->GetCache(instance), loops[pin_index], modulo, enable_fir[pin_index] ? 'T' : 'F');

			// read raw data from digitizer
			UnsignedM offset(0);
			td_size = samples[pin_index] * (capt_ddc[pin_index] || read_ddc[pin_index] ? 2 : 1);
			unsigned long raw_size = td_size * loops[pin_index];
			if (PRS->TimeDomainReadData()->_samples > 0)
			{
				td_size = PRS->TimeDomainReadData()->_samples * (capt_ddc[pin_index] || read_ddc[pin_index] ? 2 : 1);
				raw_size = td_size;
				offset = PRS->TimeDomainReadData()->_offset * (capt_ddc[pin_index] || read_ddc[pin_index] ? 2 : 1);
			}
			ReadRaw(dig_pins[pin_index], waveform[pin_index], offset, raw_size, value, num_pins == 1 ? -1 : pin_index, enable_fir[pin_index]);
		}

		// calibration
		if (calibrated && loops[pin_index] == 1)
		{
			// get native pointer to time domain data array (user value)
			double* p_td = RFS::MATH::S1DRef(value[site][pin_index]);

			// apply calfactors
			double rf_gain = RAVENRFGain->GetCache(instance);
			double if_gain = RAVENIFGain->GetCache(instance);
			double level_offset = RAVENMeasureLevelOffset->GetCache(instance);
			double calfactor = pow(10.0, (rf_gain + if_gain + level_offset) / 20.0);
			for (unsigned long i = 0; i < td_size; ++i)
				p_td[i] /= calfactor;
			if (RAVENDebugActive)
				RAVEN_DEBUG(RF_DEBUG_INFO, "CALFACTOR=%f (RF GAIN=%f IF GAIN=%f LEVEL OFFSET=%f)\n", calfactor, rf_gain, if_gain, level_offset);
			if (RAVENDebugActive)
				RFS::MATH::ArrayDump("TD:CAL", td_size, p_td);
		}
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_USER_MEASURE_READ::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_USER_MEASURE_READ::Read(const utl_IPinML& pins, FloatM2D& value)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG("UTL_RAVEN_PR_USER_MEASURE_READ::Read()");

	// get # of pins
	unsigned short num_pins = pins.GetNumPins();

	// get internal digitizer pins
	PinML dig_pins = RAVENSM->GetDIGPins();
	utl_IPinML dig_ipins = UTL_GetInternalPinML(dig_pins);

	// wait for capture to finish
	BoolM1D timeout(dig_pins.GetNumPins());
	RAVENDSPPM->GetProperty(UTL_DSP_PR_WAIT, dig_pins, timeout);
	if (timeout.AnyEqual(true))
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Capture not started or not done yet", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
		return;
	}

	// temporary storage
	UTL_DSP_WAVEFORM* waveform[num_pins];
	for (unsigned short pin_index = 0; pin_index < num_pins; pin_index++)
		waveform[pin_index] = NULL;
	double sample_rate[num_pins];
	bool ddc[num_pins], capt_ddc[num_pins], read_ddc[num_pins];
	unsigned long samples[num_pins];
	double dig_lo_frequency[num_pins];

	// resize FIR filter internal storage
	RAVENTimeDomainRead->_fir_filter.Resize(dig_pins.GetNumPins(), RAVEN_FILTER_SAMPLES);

	// loop both rf and dig pins
	for (utl_IPinMLIter i_pin = pins.Begin(), i_dig_pin = dig_ipins.Begin(); !i_pin.End(); i_pin++, i_dig_pin++)
	{
		// get pin data
		int instance = i_pin->GetInstance();
		SITE site = i_pin->GetSite();
		unsigned short pin_index = i_pin->GetPinIndex();
		unsigned short dig = RAVENHW->GetDIGIndexR(i_dig_pin->GetResource());

		// get info for each pin (no sites)
		if (!waveform[pin_index])
		{
			// get waveform
			StringS wave = "__RAVEN_" + dig_pins[pin_index].GetName();
			waveform[pin_index] = dynamic_cast<UTL_DSP_WAVEFORM*>(RAVENWM->FindWaveform(wave));
			if (!waveform[pin_index])
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
				return;
			}

			// get data from cache
			sample_rate[pin_index] = RAVENSampleRate->GetCache(instance);
			capt_ddc[pin_index] = RAVENDownConversion->GetCache(instance);
			read_ddc[pin_index] = RAVENDownConversionRead->GetCache(instance);
			ddc[pin_index] = capt_ddc[pin_index] || read_ddc[pin_index];
			samples[pin_index] = RAVENSamples->GetCache(instance);
			bool utp = (RAVENAverageMode->GetCache(instance) == RF_AVERAGE_UTP || RAVENAverages->GetCache(instance) == 1);
			dig_lo_frequency[pin_index] = RAVENDigLOFrequency->GetCache(instance);
			unsigned long fd_size = RFS::MATH::FFTSize(samples[pin_index], ddc[pin_index], true);
			unsigned long modulo = RFS::MATH::ResequencingModulo(sample_rate[pin_index], RAVENConverterRate->MaxConverterRate(), samples[pin_index], ddc[pin_index]);
			if (RAVENDebugActive)
				RAVEN_DEBUG(RF_DEBUG_INFO, "INDEX=%d WAVE=%s RATE=%f COMPLEX=%c/%c SAMPLES=%ld UTP=%c FFT=%ld MODULO=%d\n", pin_index, (const char*)wave, sample_rate[pin_index], capt_ddc[pin_index],
										read_ddc[pin_index], samples[pin_index], utp ? 'T' : 'F', fd_size, modulo);

			// if utp averaging
			if (utp)
			{
				// check if FIR filter should be enabled
				bool enable_fir = !RAVENFIRFilterCopy->GetCache(instance) && !capt_ddc[pin_index] && !(RAVENNominalCalFactor->GetCache() & RF_NOMINAL_CAL_FACTOR_ALL_MSR);

				// read data from digitizer
				unsigned long raw_size = samples[pin_index] * (ddc[pin_index] ? 2 : 1);
				m_td_data.Resize(1, raw_size);
				RAVENTimeDomainRead->ReadRaw(dig_pins[pin_index], waveform[pin_index], 0, raw_size, m_td_data, -1, enable_fir);

				//s2p user cal factors
				double userCal = 1.0;
				RFUserCal* uCal = RAVENSetUserCal->getUserCal();
				if (uCal)
				{
					double frequency = RAVENMeasureFrequency->GetCache(instance);
					//RAVENMeasureFrequency->GetCache(instance);
					double s21real = uCal->GetReal(site, pin_index, frequency, RF_S21);
					double s21imag = uCal->GetImaginary(site, pin_index, frequency, RF_S21);

					userCal = s21real * s21real + s21imag * s21imag;

					//we gonna multiply this factor into the total offset
					//if we can't retrieve the ucal factors and userCal =0, make it 1
					// Factor * 1 = Factor (therefore unchanged)
					if (userCal == 0)
						userCal = 1.0;
				}

				// apply hann window (if applicable)
				if (RAVENSyncMode->GetCache() == RF_SYNC_MODE_ASYNCHRONOUS)
					RFS::MATH::ApplyHannWindow(raw_size, ddc[pin_index], m_td_data);

				// perform a power fft (using internal storage)
				RAVENFrequencyDomainRead->m_fd_data_m1d[pin_index].Resize(fd_size);
				RAVENFrequencyDomainRead->m_fd_data_m1d[pin_index] = RFS::MATH::FFT(true, ddc[pin_index], m_td_data[0]);
			}
		}

		// determine ADC
		bool dig_hi_adc = RAVENConverterRate->GetCache(instance) > 250e6;

		// calculate cal factor to be applied to data
		double calfactor = pow(10.0, (RAVENRFGain->GetCache(instance) + RAVENIFGain->GetCache(instance)) / 10.0) * pow(10.0, RAVENMeasureLevelOffset->GetCache(instance) / 10.0);

		// get native pointer to frequency domain data
		double* p_fd = RFS::MATH::S1DRef(RAVENFrequencyDomainRead->m_fd_data_m1d[pin_index][site]);

		// loop user frequencies
		for (unsigned long index = 0; index < PRS->UserMeasureReadData()->_frequencies.GetSize(); index++)
		{
			// get frequency and bandwidth
			double frequency = PRS->UserMeasureReadData()->_frequencies[index];
			double bandwidth = (PRS->UserMeasureReadData()->_bandwidths == UTL_VOID ? 0.0 : PRS->UserMeasureReadData()->_bandwidths[index]);

			// calculate bin start and stop
			long bin_start = RFS::MATH::Bin(samples[pin_index], sample_rate[pin_index], frequency - bandwidth / 2.0, dig_lo_frequency[pin_index]);
			long bin_stop = RFS::MATH::Bin(samples[pin_index], sample_rate[pin_index], frequency + bandwidth / 2.0, dig_lo_frequency[pin_index]);

			// apply calfactors over bandwidth
			double power = 0.0;
			for (long bin = bin_start; bin <= bin_stop; ++bin)
			{
				double if_response = 1.0;
				power += p_fd[bin] * if_response / calfactor;
				if (RAVENDebugActive)
					RAVEN_DEBUG(RF_DEBUG_INFO, "BIN=%ld IFF=%f RAW=%f CAL=%f\n", bin, if_response, p_fd[bin], power);
			}

			// convert to dBm adding to result array
			value[site][pin_index][index] = 10.0 * log10(power * 10.0 + 1e-21);
			if (RAVENDebugActive)
				RAVEN_DEBUG(RF_DEBUG_INFO, "FREQ=%f CAL=%f\n", frequency, value[site][pin_index][index]);
		}
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_VECTOR_1PORT_MEASURE_READ::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_VECTOR_1PORT_MEASURE_READ::Read(const utl_IPinML& pins, FloatM2D& value)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG("UTL_RAVEN_PR_VECTOR_1PORT_MEASURE_READ::Read()");

	// get # pins
	unsigned short num_pins = pins.GetNumPins();

	// get internal digitizer pins
	PinML dig_pins = RAVENSM->GetDIGPins();
	utl_IPinML dig_ipins = UTL_GetInternalPinML(dig_pins);

	// wait for capture to finish
	BoolM1D timeout(dig_pins.GetNumPins());
	RAVENDSPPM->GetProperty(UTL_DSP_PR_WAIT, dig_pins, timeout);
	if (timeout.AnyEqual(true))
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Capture not started or not done yet", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
		return;
	}

	// get # frequencies
	unsigned long frequencies = PRS->VectorMeasureReadData()->_frequencies.GetSize();

	// get # ratio averages
	unsigned long numRatioLoops = RAVENVector1PortMeasureSetup->m_ratio_averages;

	// temporary storage
	UTL_DSP_WAVEFORM* waveform[num_pins];
	for (unsigned short pin_index = 0; pin_index < num_pins; pin_index++)
		waveform[pin_index] = NULL;
	bool ddc[num_pins];
	unsigned long samples[num_pins];
	unsigned long loops[num_pins];

	// loop pins
	for (utl_IPinMLIter i_pin = pins.Begin(), i_dig_pin = dig_ipins.Begin(); !i_pin.End(); i_pin++, i_dig_pin++)
	{
		// get port #
		int instance = i_pin->GetInstance();
		RF_PORT port = (RF_PORT)i_pin->GetBoardChannel();
		SITE site = i_pin->GetSite();
		int pin_index = i_pin->GetPinIndex();

		// get info for each pin (no sites)
		if (!waveform[pin_index])
		{
			// get waveform
			StringS wave = "__RAVEN_" + dig_pins[pin_index].GetName();
			waveform[pin_index] = dynamic_cast<UTL_DSP_WAVEFORM*>(RAVENWM->FindWaveform(wave));
			if (!waveform[pin_index])
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
				return;
			}

			// get data from cache
			samples[pin_index] = RAVENSamples->GetCache(instance);
			ddc[pin_index] = RAVENDownConversion->GetCache(instance);
			loops[pin_index] = RAVENLoops->GetCache(instance);
			if (RAVENDebugActive)
				RAVEN_DEBUG(RF_DEBUG_INFO, "INDEX=%d WAVE=%s COMPLEX=%d SAMPLES=%ld\n", pin_index, (const char*)wave, ddc[pin_index], samples[pin_index]);

			// read raw data from digitizer
			unsigned long raw_size = samples[pin_index] * (ddc[pin_index] ? 2 : 1) * loops[pin_index];
			m_td_data.Resize(1, raw_size);
			RAVENTimeDomainRead->ReadRaw(dig_pins[pin_index], waveform[pin_index], 0, raw_size, m_td_data);
		}

		// calculate real/imag values
		unsigned long digN = samples[pin_index] * (ddc[pin_index] ? 2 : 1);
		FloatS1D incidentData(frequencies * 2, 0.0);
		FloatS1D reflectedData(frequencies * 2, 0.0);
		FloatS1D GammaPolar(frequencies * 2, 0.0);
		FloatS1D GammaMeas(frequencies * 2, 0.0);
		FloatS1D raw(frequencies * 2, 0.0);
		FloatS1D GammaRatio(digN);

		FloatS1D fArrayS1D = m_td_data[site][0];

		if(0)
		{
			std::cout << "Raw capture fArrayS1D  UTL_RAVEN_PR_VECTOR_1PORT_MEASURE_READ::Read()" << fArrayS1D << ", fArrayS1D.GetSize() " << fArrayS1D.GetSize() << ", numRatioLoops " << numRatioLoops << ", frequencies " << frequencies << std::endl;
			std::cout << "Re \tIm  " << std::endl;
			for(int i=0; i < fArrayS1D.GetSize()/2; ++i)
			{
				std::cout << fArrayS1D[i*2] << "\t " << fArrayS1D[i*2+1] << std::endl;
			}
		}
        // complex ratio avg
		unsigned long startDex, stopDex, stepDex;
		for( unsigned long j = 0; j < frequencies; j++ )
		{

			// Sum the complex ratios over the number of loops
			FloatS1D GammaRatioLoopAvg(2);
			FloatS1D GammaRatioLoop ( 2, 0.0);
			for (int loopIndex = 0; loopIndex < numRatioLoops; ++loopIndex)
			{
				startDex = digN * 2 * (loopIndex + j * numRatioLoops);
				stopDex =  startDex + digN - 2;

				incidentData = fArrayS1D.Slice(startDex, stopDex + 1);
				reflectedData = fArrayS1D.Slice(startDex + digN, stopDex + digN + 1);

				if (ddc[pin_index])
				{
					// Calculate the mag and phase ratios
					GammaRatio = MATH.ComplexDivide(reflectedData, incidentData);

					// Sum the complex ratios over the number of samples
					FloatS1D GammaRatioSamplesAvg(2);
					for(IntS n = 0; n < digN; n+=2)
					{
						GammaRatioSamplesAvg += GammaRatio.Slice(n, n+1);
					} // for(IntS n = 0; n < digN; n+=2)
					GammaRatioSamplesAvg /= (double)(samples[pin_index]);
					GammaRatioLoopAvg += GammaRatioSamplesAvg;
				}
				else
				{
					// get native pointer to time domain data
					double* p_id = RFS::MATH::S1DRef(incidentData);
					double* p_rd = RFS::MATH::S1DRef(reflectedData);

					FloatS1D incident(2);
					FloatS1D reflected(2);
					FloatS1D gammaRatio(2);

					RFS::MATH::DFT(samples[pin_index], p_id, RAVENIFFrequency->GetCache(instance), RAVENSampleRate->GetCache(instance), incident[0], incident[1]);
					RFS::MATH::DFT(samples[pin_index], p_rd, RAVENIFFrequency->GetCache(instance), RAVENSampleRate->GetCache(instance), reflected[0], reflected[1]);

					// Calculate the mag and phase ratios
					gammaRatio = MATH.ComplexDivide(reflected, incident);

					// Average the mag and phase ratios over the number of samples
					GammaRatioLoop += gammaRatio;
				} // if (ddc[pin_index])

			} // for (int loopIndex

			if (ddc[pin_index])
			{
				// Average the complex ratios over the number of ratio loops
				GammaRatioLoopAvg = GammaRatioLoopAvg / (double)numRatioLoops;
				GammaMeas[j*2] = GammaRatioLoopAvg[0];
				GammaMeas[j*2+1] = GammaRatioLoopAvg[1];
			}
			else
			{
				GammaMeas[j*2] = GammaRatioLoop[0] / (double)numRatioLoops;
				GammaMeas[j*2+1] = GammaRatioLoop[1] / (double)numRatioLoops;
			}

		} // for( unsigned long j = 0; j < frequencies

		raw = GammaMeas;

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
		RFUserCal* uCal = RAVENSetUserCal->getUserCal();

		// read cal factors (if not raw results)
		if (PRS->VectorMeasureReadData()->_data_mode == RF_DATA_CALIBRATED)
		{
			// get path
            RFRcvPathS rfMeasurePath = RFRcvPathS(RAVENReceivePath->GetCache(instance) - RF_RCV_PATH_10);
			int path = rfMeasurePath % 4 + RF_RCV_PATH_10;

			// loop frequencies
			for (unsigned long frequency_index = 0; frequency_index < frequencies; frequency_index++)
			{
				// get frequency
				double frequency = PRS->VectorMeasureReadData()->_frequencies[frequency_index];
				unsigned long index = frequency_index * 2;
				
				// Range 2 is the only range that has 2 measurement points (0,1) all other ranges point = 0.
				// Get 2nd point cal factor for range 2 when the mux DSA is at max attenuation
				int point = 0;
				if ((path == 12) && PRS->VectorMeasureReadData()->_isMuxDsaMaxAtFreq[frequency_index])
				{
                    point = 1;
                }
				
				// read cal factors
				double* terms = RAVENReadCalFactors->Get(RAVEN_VECTOR_ONE_PORT_ERROR_TERM, port, path, point, 0, 0, 0, 0, 0, PRS->VectorMeasureReadData()->_frequencies[frequency_index], false);
				if (terms)
				{
					// debug
					if (RAVENDebugActive)
						RAVEN_DEBUG(RF_DEBUG_INFO, "(%d,%d,%d,%f) e00=[%f][%f] e11=[%f][%f] e10e01=[%f][%f]\n", port, path, point, PRS->VectorMeasureReadData()->_frequencies[frequency_index], terms[0],
												terms[1], terms[2], terms[3], terms[4], terms[5]);

					// save error terms
					e00[index] = terms[0];
					e00[index + 1] = terms[1];
					e11[index] = terms[2];
					e11[index + 1] = terms[3];
					e10e01[index] = terms[4];
					e10e01[index + 1] = terms[5];
				}

				if (uCal)
				{
					///u for user
					s11u[index] = uCal->GetReal(site, pin_index, frequency, RF_S11);
					s11u[index + 1] = uCal->GetImaginary(site, pin_index, frequency, RF_S11);

					s21u[index] = uCal->GetReal(site, pin_index, frequency, RF_S21);
					s21u[index + 1] = uCal->GetImaginary(site, pin_index, frequency, RF_S21);

					s12u[index] = uCal->GetReal(site, pin_index, frequency, RF_S12);
					s12u[index + 1] = uCal->GetImaginary(site, pin_index, frequency, RF_S12);

					s22u[index] = uCal->GetReal(site, pin_index, frequency, RF_S22);
					s22u[index + 1] = uCal->GetImaginary(site, pin_index, frequency, RF_S22);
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
				FloatS1D SDet = MATH.ComplexMultiply(s11u, s22u) - MATH.ComplexMultiply(s21u, s12u);
				s11 = MATH.ComplexDivide(s11 - s11u, MATH.ComplexMultiply(s22u, s11) - SDet);
			}
		}

		// calculate for other result modes
		double* p_data = RFS::MATH::S1DRef(value[site][pin_index]);
		for (unsigned long frequency = 0; frequency < (frequencies * 2); frequency += 2)
		{
			// raw results
			double r, i;
			if (PRS->VectorMeasureReadData()->_data_mode == RF_DATA_RAW)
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
			switch(PRS->VectorMeasureReadData()->_result_type)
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
// UTL_RAVEN_PR_VECTOR_2PORT_MEASURE_READ::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_VECTOR_2PORT_MEASURE_READ::Read(const utl_IPinML& pins, FloatM2D& value)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG("UTL_RAVEN_PR_VECTOR_2PORT_MEASURE_READ::Read()");

	// get # pins
	unsigned short num_pins = pins.GetNumPins();

	// save current pin
	PinML pins_1st = RAVENSM->GetCurrentPin(RF_SETUP_MEASURE);
	PinML pins_2nd = RAVENVector2PortMeasureSetup->m_pins;

	// get 1st pins
	utl_IPinML ipins = pins;
	RAVENSM->FindPin(pins_1st, RF_SETUP_MEASURE, false);
	PinML dig_pins = RAVENSM->GetDIGPins();
	utl_IPinML dig_ipins = UTL_GetInternalPinML(dig_pins);

	// get 2nd pins
	utl_IPinML ipins_2nd = UTL_GetInternalPinML(pins_2nd);

	// wait for capture to finish
	BoolM1D timeout(dig_pins.GetNumPins());
	RAVENDSPPM->GetProperty(UTL_DSP_PR_WAIT, dig_pins, timeout);
	if (timeout.AnyEqual(true))
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Capture not started or not done yet", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
		return;
	}

	// get # frequencies
	unsigned long frequencies = PRS->VectorMeasureReadData()->_frequencies.GetSize();

	// get # ratio averages
	unsigned long numRatioLoops = RAVENVector2PortMeasureSetup->m_ratio_averages;

	// temporary storage
	UTL_DSP_WAVEFORM* waveform[num_pins];
	for (unsigned short pin_index = 0; pin_index < num_pins; pin_index++)
		waveform[pin_index] = NULL;
	bool ddc[num_pins];
	double sample_rate[num_pins];
	unsigned long samples[num_pins];
	unsigned long loops[num_pins];

	RFUserCal* uCal = RAVENSetUserCal->getUserCal();

	// loop pins
	for (utl_IPinMLIter i_pin = ipins.Begin(), i_pin_2nd = ipins_2nd.Begin(), i_dig_pin = dig_ipins.Begin(); !i_pin.End(); i_pin++, i_pin_2nd++, i_dig_pin++)
	{
		// get port #s
		int instance = i_pin->GetInstance();
		RF_PORT port = (RF_PORT)i_pin->GetBoardChannel();
		RF_PORT paired_port = (RF_PORT)i_pin_2nd->GetBoardChannel();
		RF_PORT first_port = (port < paired_port ? port : paired_port);
		SITE site = i_pin->GetSite();
		SITE site2 = i_pin_2nd->GetSite();
		int pin_index = i_pin->GetPinIndex();
		int paired_pin_index = i_pin_2nd->GetPinIndex();

		// get info for each pin (no sites)
		if (!waveform[pin_index])
		{
			// get 1st pins
			RAVENSM->FindPin(pins_1st, RF_SETUP_MEASURE, false);
			PinML dig_pins = RAVENSM->GetDIGPins();

			// get waveform
			StringS wave = "__RAVEN_" + dig_pins[pin_index].GetName();
			waveform[pin_index] = dynamic_cast<UTL_DSP_WAVEFORM*>(RAVENWM->FindWaveform(wave));

			if (!waveform[pin_index])
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
				return;
			}

			// get data from cache
			sample_rate[pin_index] = RAVENSampleRate->GetCache(instance);
			samples[pin_index] = RAVENSamples->GetCache(instance);
			ddc[pin_index] = RAVENDownConversion->GetCache(instance);
			loops[pin_index] = RAVENLoops->GetCache(instance);
			if (RAVENDebugActive)
				RAVEN_DEBUG(RF_DEBUG_INFO, "INDEX=%d WAVE=%s COMPLEX=%d SAMPLES=%ld\n", pin_index, (const char*)wave, ddc[pin_index], samples[pin_index]);

			// read data from digitizer
			unsigned long raw_size = samples[pin_index] * (ddc[pin_index] ? 2 : 1) * loops[pin_index];
			m_td_data.Resize(1, raw_size);
			RAVENTimeDomainRead->ReadRaw(dig_pins[pin_index], waveform[pin_index], 0, raw_size, m_td_data);

			// get 2nd pins
			RAVENSM->FindPin(pins_2nd, RF_SETUP_MEASURE, false);
			PinML dig_pins_2nd = RAVENSM->GetDIGPins();

			// get 2nd waveform
			wave = "__RAVEN_" + dig_pins_2nd[pin_index].GetName();
			waveform[pin_index] = dynamic_cast<UTL_DSP_WAVEFORM*>(RAVENWM->FindWaveform(wave));
			if (!waveform[pin_index])
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
				return;
			}

			// read data from 2nd digitizer
			m_td_data_2nd.Resize(1, raw_size);
			RAVENTimeDomainRead->ReadRaw(dig_pins_2nd[pin_index], waveform[pin_index], 0, raw_size, m_td_data_2nd);
		}

		// get generator id
		RF_GENERATOR generator = RAVENSM->GetGenerator(port, RF_TONE_1);

                //get digitizer index
		unsigned short dig = RAVENHW->GetDIGIndex((*i_dig_pin).GetBoardChannel());

		// debug info
		if (RAVENDebugActive)
			RAVEN_DEBUG(RF_DEBUG_INFO, "PORT=%d GEN=%d DIG=%d\n", port, generator, dig);

		// ratio avg
		unsigned long numSamples = samples[pin_index];
		unsigned long digN = samples[pin_index] * (ddc[pin_index] ? 2 : 1);
		FloatS1D S11Ratio(digN);
		FloatS1D S21Ratio(digN);
		FloatS1D S12Ratio(digN);
		FloatS1D S22Ratio(digN);
		FloatS1D incidentData(digN);
		FloatS1D transmissionData(digN);
		FloatS1D reflectedData(digN);
		FloatS1D S11polar(frequencies * 2, 0.0);
		FloatS1D S21polar(frequencies * 2, 0.0);
		FloatS1D S12polar(frequencies * 2, 0.0);
		FloatS1D S22polar(frequencies * 2, 0.0);
		FloatS1D S11meas(frequencies * 2, 0.0);
		FloatS1D S21meas(frequencies * 2, 0.0);
		FloatS1D S12meas(frequencies * 2, 0.0);
		FloatS1D S22meas(frequencies * 2, 0.0);

		FloatS1D fArraySV = m_td_data[site][0];
		FloatS1D fArray2SV = m_td_data_2nd[site][0];

		if(0)
		{
			std::cout << "UTL_RAVEN_PR_VECTOR_2PORT_MEASURE_READ::Read()" << std::endl;
			std::cout << "Raw capture fArraySV  " << fArraySV << ", fArraySV.GetSize() " << fArraySV.GetSize() << ", numRatioLoops " << numRatioLoops << ", frequencies " << frequencies << std::endl;
			std::cout << "Re \tIm  " << std::endl;
			for(int i=0; i < fArraySV.GetSize()/2; ++i)
			{
				std::cout << fArraySV[i*2] << "\t " << fArraySV[i*2+1] << std::endl;
			}
			std::cout << "Raw capture fArray2SV  " << fArray2SV << ", fArray2SV.GetSize() " << fArray2SV.GetSize() << std::endl;
			std::cout << "Re \tIm  " << std::endl;
			for(int i=0; i < fArray2SV.GetSize()/2; ++i)
			{
				std::cout << fArray2SV[i*2] << "\t " << fArray2SV[i*2+1] << std::endl;
			}
		}

		unsigned long numSamplesPerDirection = digN * 2 * frequencies * numRatioLoops;
		unsigned long startDex, stopDex, stepDex;
		//printf( "\nSamplesPerDirection = %d, \tdigN*2*freqs = %d, \tRatioLoops = %d\n", numSamplesPerDirection, digN * 2 * frequencies, (unsigned short)numRatioLoops ); 
		//printf( "\nDir, \tFreq, \tLoop, \tStart, \tStop\n"); 

        // complex ratio avg
		for (unsigned short direction = 0; direction < 2; direction++)
		{
			for (unsigned short j = 0; j < frequencies; j++)
			{
				// Sum the complex ratios over the number of loops
				FloatS1D S11RatioLoopAvg(2);
				FloatS1D S21RatioLoopAvg(2);
				FloatS1D S12RatioLoopAvg(2);
				FloatS1D S22RatioLoopAvg(2);
				FloatS1D S11RatioLoop ( 2, 0.0);
				FloatS1D S21RatioLoop ( 2, 0.0);
				FloatS1D S12RatioLoop ( 2, 0.0);
				FloatS1D S22RatioLoop ( 2, 0.0);

				for ( unsigned long loopIndex = 0; loopIndex < numRatioLoops; ++loopIndex)
				{
					startDex = digN * 2 * (loopIndex + j * numRatioLoops) + numSamplesPerDirection * direction;
					stopDex =  startDex + digN - 2;

					//printf( "%d, \t%d, \t%d, \t%d, \t%d\n", direction, j, loopIndex, startDex, stopDex); 

					incidentData = 		(direction == 0 ? fArraySV.Slice(startDex, stopDex + 1)					: fArray2SV.Slice(startDex, stopDex + 1) );              
					transmissionData = 	(direction == 0 ? fArray2SV.Slice(startDex, stopDex + 1)				: fArraySV.Slice(startDex, stopDex + 1)  );               
					reflectedData = 	(direction == 0 ? fArraySV.Slice(startDex + digN, stopDex + digN + 1) 	: fArray2SV.Slice(startDex + digN, stopDex + digN + 1) );

					if (ddc[pin_index])
					{
						// Calculate the mag and phase ratios
						if (direction == 0) // RF_MEAS_DIRECTION_FORWARD)
						{
							S11Ratio = MATH.ComplexDivide(reflectedData, incidentData);
							S21Ratio = MATH.ComplexDivide(transmissionData, incidentData);
						}
						else
						{
							S22Ratio = MATH.ComplexDivide(reflectedData, incidentData);
							S12Ratio = MATH.ComplexDivide(transmissionData, incidentData);
						}

						// Sum the complex ratios over the number of samples
						FloatS1D S11RatioSamplesAvg(2);
						FloatS1D S21RatioSamplesAvg(2);
						FloatS1D S12RatioSamplesAvg(2);
						FloatS1D S22RatioSamplesAvg(2);
						for(IntS n = 0; n < digN; n+=2)
						{
							if (direction == 0) // RF_MEAS_DIRECTION_FORWARD)
							{
								S11RatioSamplesAvg += S11Ratio.Slice(n, n+1);
								S21RatioSamplesAvg += S21Ratio.Slice(n, n+1);
							}
							else
							{
								S22RatioSamplesAvg += S22Ratio.Slice(n, n+1);
								S12RatioSamplesAvg += S12Ratio.Slice(n, n+1);
							}
						} // for(IntS n = 0; n < digN; n+=2)

						if(direction == 0)
						{
							S11RatioSamplesAvg /= (double)(numSamples);
							S11RatioLoopAvg += S11RatioSamplesAvg;
							S21RatioSamplesAvg /= (double)(numSamples);
							S21RatioLoopAvg += S21RatioSamplesAvg;
						}
						else
						{
							S22RatioSamplesAvg /= (double)(numSamples);
							S22RatioLoopAvg += S22RatioSamplesAvg;
							S12RatioSamplesAvg /= (double)(numSamples);
							S12RatioLoopAvg += S12RatioSamplesAvg;
						}
					} // if (ddc[pin_index])
					else
					{
						// get native pointer to time domain data
						double* p_id = RFS::MATH::S1DRef(incidentData);
						double* p_td = RFS::MATH::S1DRef(transmissionData);
						double* p_rd = RFS::MATH::S1DRef(reflectedData);

						FloatS1D incident(2);
						FloatS1D transmission(2);
						FloatS1D reflected(2);

						RFS::MATH::DFT(samples[pin_index], p_id, RAVENIFFrequency->GetCache(instance), RAVENSampleRate->GetCache(instance), incident[0], incident[1]);
						RFS::MATH::DFT(samples[pin_index], p_td, RAVENIFFrequency->GetCache(instance), RAVENSampleRate->GetCache(instance), transmission[0], transmission[1]);
						RFS::MATH::DFT(samples[pin_index], p_rd, RAVENIFFrequency->GetCache(instance), RAVENSampleRate->GetCache(instance), reflected[0], reflected[1]);

						// Calculate the mag and phase ratios
						FloatS1D rlRatio = MATH.ComplexDivide(reflected, incident);
						FloatS1D gainRatio = MATH.ComplexDivide(transmission, incident);

						// Acummulate the ratios over the number of loops
						if(direction == 0)
						{
							S11RatioLoop[0] += rlRatio[0];
							S11RatioLoop[1] += rlRatio[1];
							S21RatioLoop[0] += gainRatio[0];
							S21RatioLoop[1] += gainRatio[1];
						}
						else
						{
							S22RatioLoop[0] += rlRatio[0];
							S22RatioLoop[1] += rlRatio[1];
							S12RatioLoop[0] += gainRatio[0];
							S12RatioLoop[1] += gainRatio[1];
						}

					} // if else (ddc[pin_index])

				} //for ( int loopIndex

				if (ddc[pin_index])
				{
					// Average the complex ratios over the number of ratio loops
					if(direction == 0)
					{
						S11RatioLoopAvg = S11RatioLoopAvg / (double)numRatioLoops;
						S11meas[j*2] = S11RatioLoopAvg[0];
						S11meas[j*2+1] = S11RatioLoopAvg[1];
						S21RatioLoopAvg = S21RatioLoopAvg / (double)numRatioLoops;
						S21meas[j*2] = S21RatioLoopAvg[0];    
						S21meas[j*2+1] = S21RatioLoopAvg[1];  
					}
					else
					{
						S22RatioLoopAvg = S22RatioLoopAvg / (double)numRatioLoops;
						S22meas[j*2] = S22RatioLoopAvg[0];
						S22meas[j*2+1] = S22RatioLoopAvg[1];
						S12RatioLoopAvg = S12RatioLoopAvg / (double)numRatioLoops;
						S12meas[j*2] = S12RatioLoopAvg[0];    
						S12meas[j*2+1] = S12RatioLoopAvg[1];  
					}
				}
				else
				{
					// Average the complex cartesian ratios over the number of ratio loops
					if(direction == 0)
					{
						S11polar[j*2] = S11RatioLoop[0] / (double)numRatioLoops;
						S11polar[j*2+1] = S11RatioLoop[1] / (double)numRatioLoops;
						S21polar[j*2] = S21RatioLoop[0] / (double)numRatioLoops;
						S21polar[j*2+1] = S21RatioLoop[1] / (double)numRatioLoops;
					}
					else
					{
						S22polar[j*2] = S22RatioLoop[0] / (double)numRatioLoops;  
						S22polar[j*2+1] = S22RatioLoop[1] / (double)numRatioLoops;
						S12polar[j*2] = S12RatioLoop[0] / (double)numRatioLoops;  
						S12polar[j*2+1] = S12RatioLoop[1] / (double)numRatioLoops;
					}
				}


			} // for( int j = 0; j < frequencies; j++ )

		} // for (unsigned short direction

		if (ddc[pin_index])
		{
			// No need to convert from polar to cartesian
		}
		else
		{
			// forward model measurements
			S11meas = S11polar;
			S21meas = S21polar;
			// reverse model measurements
			S12meas = S12polar;
			S22meas = S22polar;
		}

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
		if (PRS->VectorMeasureReadData()->_data_mode == RF_DATA_CALIBRATED)
		{
			// error term variables
			FloatS1D e00(frequencies * 2, 0.0);
			FloatS1D e11(frequencies * 2, 0.0);
			FloatS1D e10e01(frequencies * 2, 0.0);
			FloatS1D e10e32(frequencies * 2, 0.0);
			FloatS1D e30(frequencies * 2, 0.0);
			FloatS1D e22(frequencies * 2, 0.0);
			FloatS1D e33(frequencies * 2, 0.0);
			FloatS1D e22r(frequencies * 2, 0.0);
			FloatS1D e23e32(frequencies * 2, 0.0);
			FloatS1D e11r(frequencies * 2, 0.0);
			FloatS1D e23e01(frequencies * 2, 0.0);
			FloatS1D e03(frequencies * 2, 0.0);

			// get data from cache
            RFRcvPathS rfMeasurePath = RFRcvPathS(RAVENReceivePath->GetCache(instance) - RF_RCV_PATH_10);
			int path = rfMeasurePath % 4 + RF_RCV_PATH_10;
			
			// loop all frequencies
			for (unsigned long frequency = 0; frequency < frequencies; frequency++)
			{
				// Range 2 is the only range that has 2 measurement points (0,1) all other ranges point = 0.
				// Get 2nd point cal factor for range 2 when the mux DSA is at max attenuation
				int point = 0;
				if ((path == 12) && PRS->VectorMeasureReadData()->_isMuxDsaMaxAtFreq[frequency])
				{
                    point = 1;
                }
				
				// read cal factors for 1st port
				double* one_port_terms1 = RAVENReadCalFactors->Get(RAVEN_VECTOR_ONE_PORT_ERROR_TERM, port, path, point, 0, 0, 0, 0, 0, PRS->VectorMeasureReadData()->_frequencies[frequency], false);
				if (one_port_terms1)
				{
					// debug
					if (RAVENDebugActive)
						RAVEN_DEBUG(RF_DEBUG_INFO, "(%d,%d,%d,%d,%f) e00=[%f][%f] e11=[%f][%f] e10e01=[%f][%f]\n", port, path, point, 0, PRS->VectorMeasureReadData()->_frequencies[frequency],
												one_port_terms1[0], one_port_terms1[1], one_port_terms1[2], one_port_terms1[3], one_port_terms1[4], one_port_terms1[5]);

					// save error onePortTerms
					unsigned long index = frequency * 2;
					e00[index] = one_port_terms1[0];
					e00[index + 1] = one_port_terms1[1];
					e11[index] = one_port_terms1[2];
					e11[index + 1] = one_port_terms1[3];
					e10e01[index] = one_port_terms1[4];
					e10e01[index + 1] = one_port_terms1[5];
				}

				// read cal factors for paired_port
				double* one_port_terms2 = RAVENReadCalFactors->Get(RAVEN_VECTOR_ONE_PORT_ERROR_TERM, paired_port, path, point, 0, 0, 0, 0, 0, PRS->VectorMeasureReadData()->_frequencies[frequency], false);
				if (one_port_terms2)
				{
					// debug
					if (RAVENDebugActive)
						RAVEN_DEBUG(RF_DEBUG_INFO, "(%d,%d,%d,%d,%f) e33=[%f][%f] e22r=[%f][%f] e23e32=[%f][%f]\n", paired_port, path, point, 0, PRS->VectorMeasureReadData()->_frequencies[frequency],
												one_port_terms2[0], one_port_terms2[1], one_port_terms2[2], one_port_terms2[3], one_port_terms2[4], one_port_terms2[5]);

					// save error terms
					unsigned long index = frequency * 2;
					e33[index] = one_port_terms2[0];
					e33[index + 1] = one_port_terms2[1];
					e22r[index] = one_port_terms2[2];
					e22r[index + 1] = one_port_terms2[3];
					e23e32[index] = one_port_terms2[4];
					e23e32[index + 1] = one_port_terms2[5];
				}

				// read two port cal factors
				double* two_port_terms = RAVENReadCalFactors->Get(RAVEN_VECTOR_TWO_PORT_ERROR_TERM, port, paired_port, path, dig - 1, point, 0, 0, 0, PRS->VectorMeasureReadData()->_frequencies[frequency], false);
				if (two_port_terms)
				{
					// debug
					if (RAVENDebugActive)
						RAVEN_DEBUG(RF_DEBUG_INFO, "(%d,%d,%d,%d,%d,%f) e30=[%f][%f] e03=[%f][%f] e22=[%f][%f] e10e32=[%f][%f] e11r=[%f][%f] e23e01=[%f][%f]\n", port, paired_port, path, dig - 1, point,
												PRS->VectorMeasureReadData()->_frequencies[frequency], two_port_terms[0], two_port_terms[1], two_port_terms[2], two_port_terms[3], two_port_terms[4], two_port_terms[5], two_port_terms[6],
												two_port_terms[7], two_port_terms[8], two_port_terms[9], two_port_terms[10], two_port_terms[11]);

					// save error terms
					unsigned long index = frequency * 2;
					e30[index] = two_port_terms[0];
					e30[index + 1] = two_port_terms[1];
					e03[index] = two_port_terms[2];
					e03[index + 1] = two_port_terms[3];
					e22[index] = two_port_terms[4];
					e22[index + 1] = two_port_terms[5];
					e10e32[index] = two_port_terms[6];
					e10e32[index + 1] = two_port_terms[7];
					e11r[index] = two_port_terms[8];
					e11r[index + 1] = two_port_terms[9];
					e23e01[index] = two_port_terms[10];
					e23e01[index + 1] = two_port_terms[11];
				}
			}

			// create a complex array of one
			FloatS1D one(frequencies * 2, 0.0);
			for (unsigned long real_index = 0; real_index < one.GetSize(); real_index += 2)
				one[real_index] = 1.0;

			// calculate actual S-parameters
			FloatS1D s11 = MATH.ComplexDivide(S11meas - e00, e10e01);   // (S11m - e00) / e10e01
			FloatS1D s22 = MATH.ComplexDivide(S22meas - e33, e23e32);   // (S22m - e33) / e23e32
			FloatS1D s21 = MATH.ComplexDivide(S21meas - e30, e10e32);   // (S21m - e30) / e10e32
			FloatS1D s12 = MATH.ComplexDivide(S12meas - e03, e23e01);   // (S12m - e03) / e23e01

			// Calculate Denominator
			FloatS1D td1 = one + MATH.ComplexMultiply(s11, e11);            // 1 + e11 * (S11m - e00) / e10e01
			FloatS1D td2 = one + MATH.ComplexMultiply(s22, e22r);           // 1 + e22r * (S22m - e33) / e23e32
			FloatS1D td3 = MATH.ComplexMultiply(e22, e11r);                     // e22 * e11r
			td3 = MATH.ComplexMultiply(td3, s12);                                           // e22 * e11r * (S12m-e03) / e23e01
			td3 = MATH.ComplexMultiply(td3, s21);                                           // e22 * e11r * (S12m-e03) / e23e01 * (S21m - e30) / e10e32
			FloatS1D den = MATH.ComplexMultiply(td1, td2) - td3;            // [1 + e11 * (S11m - e00) / e10e01] * [1 + e22r * (S22m - e33) / e23e32] - e22 * e11r * (S21m - e30) / e10e32 * (S12m - e03) / e23e01

			// Calculate S11act
			FloatS1D t1 = MATH.ComplexMultiply(s11, td2);                           // (S11m - e00) / e10e01 * (1 + e22r * (S22m - e33) / e23e32)
			FloatS1D t2 = MATH.ComplexMultiply(e22, s21);                           // e22 * (S21m - e30) / e10e32
			t2 = MATH.ComplexMultiply(t2, s12);                                             // e22 * (S21m - e30) / e10e32 * (S12m - e03) / e23e01
			S11act = MATH.ComplexDivide(t1 - t2, den);                              // ((S11m - e00) / e10e01 * (1 + e22r * (S22m - e33) / e23e32) - e22 * (S21m - e30) / e10e32 * (S12m - e03) / e23e01) / den

			// Calculate S21act
			S21act = one + MATH.ComplexMultiply(e22r - e22, s22);           // 1 + (e22r - e22) * (S22m-e33) / e23e32)
			S21act = MATH.ComplexMultiply(S21act, s21);                             // (1 + (e22r - e22) * (S22m-e33) / e23e32)) * (S21m - e30) / e10e32
			S21act = MATH.ComplexDivide(S21act, den);                                   // ((1 + (e22r - e22) * (S22m-e33) / e23e32)) * (S21m - e30) / e10e32) / den

			// Calculate S22act
			t1 = MATH.ComplexMultiply(s22, td1);                                            // (S22m - e33) / e23e32 * (1 + e11 * (S11m - e00) / e10e01)
			t2 = MATH.ComplexMultiply(e11r, s21);                                           // e11r * (S21m - e30) / e10e32
			t2 = MATH.ComplexMultiply(t2, s12);                                             // e11r * (S21m - e30) / e10e32 * (S12m - e03) / e23e01
			S22act = MATH.ComplexDivide(t1 - t2, den);                              // ((S22m - e33) / e23e32 * (1 + e11 * (S11m - e00) / e10e01) - e11r * (S21m - e30) / e10e32 * (S12m - e03) / e23e01) / den

			// Calculate S12act
			S12act = one + MATH.ComplexMultiply(e11 - e11r, s11);           // 1 + (e11 - e11r) * (S11m - e00) / e10e01
			S12act = MATH.ComplexMultiply(S12act, s12);                             // (1 + (e11 - e11r) * (S11m - e00) / e10e01) * (S12m - e03) / e23e01
			S12act = MATH.ComplexDivide(S12act, den);                                   // ((1 + (e11 - e11r) * (S11m - e00) / e10e01) * (S12m - e03) / e23e01) / den
		}

		// calculate and store results
		double* p_data = RFS::MATH::S1DRef(value[site][pin_index]);
		for (unsigned long frequency = 0; frequency < (frequencies * 2); frequency += 2)
		{
			// raw
			double results[8];
			if (PRS->VectorMeasureReadData()->_data_mode == RF_DATA_RAW)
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

                FloatS3D resultMatrixFromUcal(2, 2, 2);
                //double frequency = RAVENMeasureFrequency->GetCache(instance);
                //2 x 2 matrices of complex numbers (therefore 2 x 2 x 2)
                FloatS3D gammaTotal(2, 2, 2);
                FloatS3D uCalp1(2, 2, 2);
                FloatS3D uCalp2(2, 2, 2);
                
                double freq = PRS->VectorMeasureReadData()->_frequencies[frequency / 2];
                
                ///get S terms from s2p user cal file
                FloatS1D s11p1 = uCal->GetRIPair(port, freq, RF_S11);
                FloatS1D s21p1 = uCal->GetRIPair(port, freq, RF_S21);
                FloatS1D s12p1 = uCal->GetRIPair(port, freq, RF_S12);
                FloatS1D s22p1 = uCal->GetRIPair(port, freq, RF_S22);
                
                FloatS1D s11p2 = uCal->GetRIPair(paired_port, freq, RF_S11);
                FloatS1D s21p2 = uCal->GetRIPair(paired_port, freq, RF_S21);
                FloatS1D s12p2 = uCal->GetRIPair(paired_port, freq, RF_S12);
                FloatS1D s22p2 = uCal->GetRIPair(paired_port, freq, RF_S22);
                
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
                uCalp1 = RFS::MATH::inverse2by2Matrix(RFS::MATH::convert2by2StoTmatrix(uCalp1));
                uCalp2 = RFS::MATH::inverse2by2Matrix(RFS::MATH::convert2by2StoTmatrix(uCalp2));
                
                //convert gammaTotal to T
                gammaTotal = RFS::MATH::convert2by2StoTmatrix(gammaTotal);
                
                //now we can multiply inverted uCalp1 * gammaTotal * inverted uCalp2 to get the result
                resultMatrixFromUcal = RFS::MATH::multiply2by2Matrix(RFS::MATH::multiply2by2Matrix(uCalp1, gammaTotal), 
                                                              uCalp2);
                
                resultMatrixFromUcal = RFS::MATH::convert2by2TtoSmatrix(resultMatrixFromUcal);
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
			for (unsigned short n = 0; n < 4; n++)
			{
				// get each pair
				double r = results[n * 2];
				double i = results[n * 2 + 1];
				double ss = r * r + i * i;

				// calculate results based on type requested
				switch(PRS->VectorMeasureReadData()->_result_type)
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
// UTL_RAVEN_PR_WAVEFORM_LOAD::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_WAVEFORM_LOAD::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
  /*
  if (RAVENDebugActive) 
    RAVEN_DEBUG("UTL_RAVEN_PR_WAVEFORM_LOAD::Read()");

	UTL_RF_WAVEFORM_LOAD_STRUCT& st = (UTL_RF_WAVEFORM_LOAD_STRUCT&)value;
  FloatM sampleRate = st.WaveI->GetSampleRate();
  UnsignedM numSamples = st.WaveI->GetPoints();
  RF_MODULATION_MODE modulationMode = RF_MODULATION_I_Q;
  PinML awgPinML = RAVENSM->GetAWGPins(modulationMode, RF_TONE_1); 
  FloatM1D filterFrequency(awgPinML.GetNumPins());
  filterFrequency = st.WaveI->GetFilterFrequency();
  utl_IPinMLIter pinIter;
  for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
  {
    FloatS awgFilterFreq = filterFrequency[SITE_1][0];
    int awgFilterIndex;
    if (awgFilterFreq <= 10e6)
      awgFilterIndex = 1;
    else if  (awgFilterFreq <= 50e6)  
      awgFilterIndex = 2;
    else
      awgFilterIndex = 3;
    int port =   pinIter->GetBoardChannel();
    if (!(RAVENNominalCalFactor->GetCache()))
    {
      st.DataICal = st.DataI;
      st.DataQCal = st.DataQ;
      int inst =   pinIter->GetInstance();
      double rfFreq = RAVENFrequencyTone1->GetCache(inst);
      double modCalFactors[600] = {0, 0, 0, 1, 1, 0, 101e6, 0, 0, 1, 1, 0, -100};
if (!(RAVENNominalCalFactor->GetCache()))
{
     int awgFilterIndex = 3;
     double *ptr= RAVENReadCalFactors->Get(RAVEN_AWG_MODULATION, port, awgFilterIndex, 0, 0, 0, 0,0,0, rfFreq);
     if (ptr)
     {
        for (int i = 0; i< 600; ++i) 
        {
           modCalFactors[i] = ptr[i];
           if ((modCalFactors[i] >  -101) && (modCalFactors[i] <  -99)) i = 600;  //kill the loop
        }
     }
}



      //Parse the Calfactor Array
      int maxCalFactor = 600;
      FloatS1D calArray(maxCalFactor); 
      int n;
      for (n = 0; n < maxCalFactor; ++n)
      {
	if ((modCalFactors[n] < -99.9) &&  (modCalFactors[n] > -100.01))//Terminating number
	  break;
	calArray[n] = modCalFactors[n];
      }
      calArray.Resize(n);


      FloatS1D tempIdata;
      FloatS1D tempQdata;
      FloatS sampleRateTemp;
      tempIdata = st.DataICal[SITE_1];
      tempQdata = st.DataQCal[SITE_1];
      sampleRateTemp = sampleRate[SITE_1];
*/

/*
      if (n > 3) //Check that there is calfactors
      {
         RFS::MATH::ApplyModCalFactors( tempIdata, tempQdata,calArray, sampleRateTemp);
         st.DataICal[SITE_1] = tempIdata;
         st.DataQCal[SITE_1] = tempQdata;
    }
*/

//      if (RAVENDebugActive) 
//      {
//	std::cout<<"UTL_RAVEN_PR_WAVEFORM_LOAD. Calibrated WaveForm I Offset: "<< UTL::MATH.Average(st.DataICal[SITE_1]) <<std::endl; 
//	std::cout<<"UTL_RAVEN_PR_WAVEFORM_LOAD. Calibrated WaveForm Q Offset: " << UTL::MATH.Average(st.DataQCal[SITE_1]) <<std::endl; 
//	std::cout<<"UTL_RAVEN_PR_WAVEFORM_LOAD. Calibrated WaveForm I max-min: " << UTL::MATH.Max(st.DataICal[SITE_1]) - UTL::MATH.Min(st.DataICal[SITE_1])  <<std::endl; 
//	std::cout<<"UTL_RAVEN_PR_WAVEFORM_LOAD. Calibrated WaveForm Q max-min: " << UTL::MATH.Max(st.DataQCal[SITE_1]) - UTL::MATH.Min(st.DataQCal[SITE_1])  <<std::endl; 
//      } 


//}
 // }
}

