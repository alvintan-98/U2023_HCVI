/*************************************************************************\
* (c) Copyright 2019-2021, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// reddragon_read.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include <complex>

// /vobs/idrivers
#include "rf/reddragon/reddragon.h"
#include "rf/reddragon/reddragon_properties.h"
#include "support_lib/data_buffer/namedBufferSupport.h" // For PinMapContext support.
#include "support_lib/rf/rf_properties.h"
#include "support_lib/rf/rf_overlay_callback.h" // for insertion loss
#include "cosmlib/numeric/EngValue.h" 
#include "cosmlib/time/CpuTickTime.h"

// /vobs/ltx_sys
#include "fftw/mathConstants.h"
#include <complex>
#include <array>
#include <iomanip>

//#define RD_DEBUG_TIME

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace LTXC;
using namespace REDDRAGON;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_ENVELOPE_POWER_READ::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_ENVELOPE_POWER_READ::Read(const utl_IPinML& pins, FloatM1D& value)
{
	// debug
	if (REDDRAGONDebugActive)
		REDDRAGON_DEBUG("UTL_REDDRAGON_PR_ENVELOPE_POWER_READ::Read()");

	// get digitizer pins from setup manager and internal version
	unsigned short const num_pins = pins.GetNumPins();
	PinML dig_pins = REDDRAGONSM->GetDIGPins();
	utl_IPinML dig_pins_int = UTL_GetInternalPinML(dig_pins);
	unsigned short const num_dig_pins = dig_pins.GetNumPins();

	// wait for capture to finish
	BoolM1D timeout(num_dig_pins);
	REDDRAGONDSPPM->GetProperty(UTL_DSP_PR_WAIT, dig_pins, timeout);
	if (timeout.AnyEqual(true))
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Capture not started or not done yet", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
		return;
	}

	// read accumulated power
	FloatM1D power(num_pins), power_sim(num_pins);
	REDDRAGONDSPPM->ReadProperty(UTL_DSP_PR_ENVELOPE_POWER, dig_pins, power, power_sim);

	// loop pins
	utl_IPinMLIter i_pin;
	utl_IRWFloatM1DIter i_value(value, i_pin);
	for (i_pin = pins.Begin(); !i_pin.End(); ++i_pin)
	{
		// get pin info
		int instance = (*i_pin).GetInstance();
		SITE site = (*i_pin).GetSite();
		int pin_index = (*i_pin).GetPinIndex();

		// convert to dBm
		double power_raw = 10.0 * log10(power[site][pin_index] * 10.0 + 1e-21);

		//get s2p cal values   
		double uCalOffset = 0.0;
        // For now, do not include the DUT gain from the user's s2p file, pending a revamp of the
        // deembedding strategy.  Decided on by Todor/James/Jim/Joao/Henry.  See SPR168912 for details.
		// RFUserCal* uCal = REDDRAGONSetUserCal->getUserCal();
		// if (uCal)
		// {
		// 	FloatS1D s21Pair = uCal->GetRIPair(site, pin_index, REDDRAGONMeasureFrequency->GetCache(instance), RF_S21);
		// 	uCalOffset = 10.0 * log10(s21Pair[0] * s21Pair[0] + s21Pair[1] * s21Pair[1]);
		// }

		// apply calfactors
        bool usingFIR = REDDRAGONFIRFilterEnabledCopy->GetCache(instance);
		
        double rf_gain = REDDRAGONRFGain->GetCache(instance);
        double if_gain = REDDRAGONIFGain->GetCache(instance);
        double level_offset = REDDRAGONMeasureLevelOffset->GetCache(instance);
		
        double if_response = usingFIR ? 0.0 : REDDRAGONIFResponse->GetCache(instance);
        double fir_filter_scale = usingFIR? REDDRAGONFIRFilterScale->GetCache(instance) * -1 : 0.0;

		double power_cal = power_raw - (rf_gain + if_gain + if_response + fir_filter_scale + level_offset + uCalOffset);
		*i_value = power_cal;
		if (REDDRAGONDebugActive)
		{
			BoolM1D ddc(num_dig_pins);
			REDDRAGONDSPPM->GetProperty(UTL_DSP_PR_DOWNCONVERSION_STATUS, dig_pins, ddc);
			REDDRAGON_DEBUG(RF_DEBUG_INFO, "  POWER: DDC=%s RAW=%f CAL=%f\n", (ddc.AnyEqual(true) ? "T" : "F"), power_raw, power_cal);
		}
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_FREQUENCY_DOMAIN_READ::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_FREQUENCY_DOMAIN_READ::Read(const utl_IPinML& pins, FloatM2D& value)
{
	// debug
	if (REDDRAGONDebugActive)
		REDDRAGON_DEBUG("UTL_REDDRAGON_PR_FREQUENCY_DOMAIN_READ::Read()");

	// get pin information
	unsigned short num_pins = pins.GetNumPins();
	PinML dig_pins = REDDRAGONSM->GetDIGPins();
	//utl_IPinML dig_ipins = UTL_GetInternalPinML(dig_pins);

	// wait for capture to finish
	BoolM1D timeout(dig_pins.GetNumPins());
	REDDRAGONDSPPM->GetProperty(UTL_DSP_PR_WAIT, dig_pins, timeout);
	if (timeout.AnyEqual(true))
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Capture not started or not done yet", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
		return;
	}

	// initial parameters
	unsigned long const data_size(value.GetSize(1));
	bool power_fft = (PRS->FrequencyDomainReadData()->_fft_type != RF_FFT);
	bool calibrated = (PRS->FrequencyDomainReadData()->_data_mode == RF_DATA_CALIBRATED);
	if (REDDRAGONDebugActive)
		REDDRAGON_DEBUG(RF_DEBUG_INFO, "BUFFER=%ld CALIBRATED=%c POWER=%c\n", data_size, calibrated ? 'T' : 'F', power_fft ? 'T' : 'F');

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
	unsigned long capture_size[num_pins];
		
	for (utl_IPinMLIter i_pin = pins.Begin(); !i_pin.End(); ++i_pin)
	{
		// get pin data
		int instance = (*i_pin).GetInstance();
		SITE site = (*i_pin).GetSite();
		unsigned short pin_index = (*i_pin).GetPinIndex();

		// get info for each pin (no sites)
		if (!waveform[pin_index])
		{
			// get waveform
			StringS wave = "__REDDRAGON_" + dig_pins[pin_index].GetName();
			waveform[pin_index] = dynamic_cast<UTL_DSP_WAVEFORM*>(REDDRAGONWM->FindWaveform(wave));
			if (!waveform[pin_index])
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
				return;
			}

			// get data from cache and calculate array sizes
			sample_rate[pin_index] = REDDRAGONSampleRate->GetCache(instance);
			capt_ddc[pin_index] = REDDRAGONDownConversion->GetCache(instance);
			read_ddc[pin_index] = REDDRAGONDownConversionRead->GetCache(instance);
			ddc[pin_index] = capt_ddc[pin_index] || read_ddc[pin_index];
			samples[pin_index] = REDDRAGONSamples->GetCache(instance);
			loops[pin_index] = REDDRAGONLoops->GetCache(instance);
			
			bool utp = ((REDDRAGONAverageMode->GetCache(instance) == RF_AVERAGE_UTP) || (REDDRAGONAverages->GetCache(instance) == 1));
			fd_size[pin_index] = RFS::MATH::FFTSize(samples[pin_index], ddc[pin_index], power_fft);
			if (REDDRAGONDebugActive)
				REDDRAGON_DEBUG(RF_DEBUG_INFO, "INDEX=%d WAVE=%s RATE=%f COMPLEX=%c/%c SAMPLES=%ld LOOPS=%ld UTP=%c FFT=%ld FFT=%c\n", pin_index, (const char*)wave, sample_rate[pin_index],
										capt_ddc[pin_index] ? 'T' : 'F', read_ddc[pin_index] ? 'T' : 'F', samples[pin_index], loops[pin_index], utp ? 'T' : 'F', fd_size[pin_index]);

			// utp averaging
			if (utp)
			{
				// read data from digitizer
				
				//If number of samples is less than minimum required for wdsp (128) we force this number of samples to always be measured, 
                //so we still need to read back blocks of 128 samples, but only save the requested number of samples
				bool min_samples = samples[pin_index] < WDSP_MIN_SAMPLES && loops[pin_index] > 1 && REDDRAGONHW->IsDigWDSP();
				unsigned long td_size = samples[pin_index] * (ddc[pin_index] ? 2 : 1);
				unsigned long raw_size = td_size * loops[pin_index];
				m_td_data.Resize(1, raw_size);
				
				if(!min_samples)
                    REDDRAGONTimeDomainRead->ReadRaw(dig_pins[pin_index], waveform[pin_index], 0, raw_size, m_td_data);
                else
                {
                    FloatM2D temp_value(num_pins, td_size);
                
                    for(unsigned int i = 0; i < loops[pin_index]; ++i)
                    {
                        temp_value.Resize(num_pins, td_size);
                        
                        //for each loop read the user number of samples at an offset of the loop_count * wdsp_min_samples to get correct data
                        REDDRAGONTimeDomainRead->ReadRaw(dig_pins[pin_index], waveform[pin_index], i * (ddc[pin_index] ? 2 : 1) * WDSP_MIN_SAMPLES, td_size, temp_value);
                        
                        double* temp_ptr = RFS::MATH::S1DRef(temp_value[site][pin_index]);
                        
                        //store user samples in output array 
                        for(unsigned int j = 0; j < td_size; ++j)
                            m_td_data[site][pin_index][i*td_size + j] = temp_ptr[j];
                        
                    }
                }

				capture_size[pin_index] = fd_size[pin_index] * loops[pin_index];
				if (data_size < capture_size[pin_index]) {
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Data container not large enough to hold FFT", UTL_VOID, NO_SITES, "User size", IntS(data_size), "Data size", IntS(fd_size[pin_index]), "Loops", IntS(loops[pin_index]), __FILE__, __LINE__);
					return;
				}
				// no loops
				if (loops[pin_index] == 1)
				{
					// apply hann window (if applicable)
					if (REDDRAGONSyncMode->GetCache() == RF_SYNC_MODE_ASYNCHRONOUS)
						RFS::MATH::ApplyHannWindow(td_size, ddc[pin_index], m_td_data);

#ifdef RD_DEBUG_TIME
FloatM1D valM1D(value[pin_index]);
LTXC::Cosmos::CpuTickTime time0;
if (data_size == fd_size[pin_index])
  valM1D = RFS::MATH::FFT(power_fft, ddc[pin_index], m_td_data[0]);
else if (data_size > fd_size[pin_index]) {
  valM1D.Slice(0, fd_size[pin_index] - 1) = RFS::MATH::FFT(power_fft, ddc[pin_index], m_td_data[0]);
  valM1D.Slice(fd_size[pin_index], data_size - 1) = REDDRAGONInvalidMeasureValue->GetCache(instance);
}
LTXC::Cosmos::CpuTickTime time1;
#endif
					// perform fft
					FloatM1D fft(RFS::MATH::FFT(power_fft, ddc[pin_index], m_td_data[0]));

					double *srcPtr, *srcEndPtr;
					double *destPtr, *destEndPtr;
					for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) { // iter per site because in here only once per waveform[pin_index]
						SITE const site(sItr.GetValue());
						fft[site].GetPointers(srcPtr, srcEndPtr);
						value[site].GetPointers(destPtr, destEndPtr);

						destPtr += pin_index * data_size;
						unsigned long idx(0);
						for (; idx < fd_size[pin_index]; ++idx) {
							*destPtr = *srcPtr;
							++destPtr;
							++srcPtr;
						}
					}
#ifdef RD_DEBUG_TIME
LTXC::Cosmos::CpuTickTime time2;
std::cout<<"* * * * utp old time,"<< time1.time(time0) << " ,new time,"<< time2.time(time1)<<std::endl;
if (valM1D != value[pin_index]) {
  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "freq utp", UTL_VOID, NO_SITES, "valM1D", valM1D, "value[pin_index]", value[pin_index], __FILE__, __LINE__);
  return;
}
#endif
					if (REDDRAGONDebugActive)
						RFS::MATH::ArrayDump("FD:RAW", value[pin_index]);
				}

				// multiple loops
				else
				{
#ifdef RD_DEBUG_TIME
FloatM1D valM1D(value[pin_index]);
#endif
					// perform fft (on each slice)
					for (unsigned long loop = 0; loop < loops[pin_index]; loop++)
					{
						// get time domain slice
						FloatM1D td_data_m1d(m_td_data[0].Slice(loop * td_size, (loop + 1) * td_size - 1));

						// apply hann window (if applicable)
						if (REDDRAGONSyncMode->GetCache() == RF_SYNC_MODE_ASYNCHRONOUS)
							RFS::MATH::ApplyHannWindow(td_size, ddc[pin_index], td_data_m1d);

						// perform fft
#ifdef RD_DEBUG_TIME
LTXC::Cosmos::CpuTickTime time0;
valM1D.Slice(loop * fd_size[pin_index], (loop + 1) * fd_size[pin_index] - 1) = RFS::MATH::FFT(power_fft, ddc[pin_index], td_data_m1d);
LTXC::Cosmos::CpuTickTime time1;
#endif
						FloatM1D fft(RFS::MATH::FFT(power_fft, ddc[pin_index], td_data_m1d));
						double *srcPtr, *srcEndPtr;
						double *destPtr, *destEndPtr;
						for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) { // iter per site because in here only once per waveform[pin_index]
							SITE const site(sItr.GetValue());
							fft[site].GetPointers(srcPtr, srcEndPtr);
							value[site].GetPointers(destPtr, destEndPtr);

							destPtr += pin_index * data_size + loop * fd_size[pin_index];
							unsigned long idx(0);
							for (; idx < fd_size[pin_index]; ++idx) {
								*destPtr = *srcPtr;
								++destPtr;
								++srcPtr;
							}
#ifdef RD_DEBUG_TIME
LTXC::Cosmos::CpuTickTime time2;
std::cout<<"* * * * utp loop old time,"<< time1.time(time0) << " ,new time,"<< time2.time(time1)<<std::endl;
#endif
						}
					}
#ifdef RD_DEBUG_TIME
if (data_size > capture_size[pin_index])
  valM1D.Slice(capture_size[pin_index], data_size - 1) = REDDRAGONInvalidMeasureValue->GetCache(instance);
if (valM1D != value[pin_index]) {
  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "freq utp loop", UTL_VOID, NO_SITES, "valM1D", valM1D, "value[pin_index]", value[pin_index], __FILE__, __LINE__);
  return;
}
#endif
				}
			}

			// power averaging
			else
			{
				// TODO take into account loops? generic code always size with loops but not here (not in rf32 neither)
				capture_size[pin_index] = fd_size[pin_index];
				if (data_size < capture_size[pin_index]) {
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Data container not large enough to hold FFT", UTL_VOID, NO_SITES, "User size", IntS(data_size), "Data size", IntS(capture_size[pin_index]),
													__FILE__, __LINE__);
					return;
				}
#ifdef RD_DEBUG_TIME
FloatM1D valM1D(value[pin_index]);
if (data_size == capture_size[pin_index])
	valM1D = m_fd_data_m1d[pin_index].Slice(0, data_size - 1);
else if (data_size > capture_size[pin_index]) {
	valM1D.Slice(0, fd_size[pin_index] - 1) = m_fd_data_m1d[pin_index].Slice(0, capture_size[pin_index] - 1);
  valM1D.Slice(capture_size[pin_index], data_size - 1) = REDDRAGONInvalidMeasureValue->GetCache(instance);
}
FloatM2D valM2D(value);
LTXC::Cosmos::CpuTickTime time0;
if (data_size == fd_size[pin_index])
  valM2D.SetValue(pin_index, m_fd_data_m1d[pin_index].Slice(0, capture_size[pin_index] - 1));
else if (data_size > capture_size[pin_index]) {
  valM2D[pin_index].Slice(0, capture_size[pin_index] - 1) = m_fd_data_m1d[pin_index].Slice(0, capture_size[pin_index] - 1);
  valM2D[pin_index].Slice(capture_size[pin_index], data_size - 1) = REDDRAGONInvalidMeasureValue->GetCache(instance);
}
LTXC::Cosmos::CpuTickTime time1;
#endif

				// copy fft to user space
				double *srcPtr, *srcEndPtr;
				double *destPtr, *destEndPtr;
				for (SiteIter sItr(ActiveSites.Begin()); !sItr.End(); ++sItr) { // iter per site because in here only once per waveform[pin_index]
					SITE const site(sItr.GetValue());
					m_fd_data_m1d[pin_index][site].GetPointers(srcPtr, srcEndPtr);
					value[site].GetPointers(destPtr, destEndPtr);

					destPtr += pin_index * data_size;
					unsigned long idx(0);
					for (; idx < capture_size[pin_index]; ++idx) {
						*destPtr = *srcPtr;
						++destPtr;
						++srcPtr;
					}
				}
#ifdef RD_DEBUG_TIME
LTXC::Cosmos::CpuTickTime time2;
std::cout<<"* * * * power old time,"<< time1.time(time0) << " ,new time,"<< time2.time(time1)<<std::endl;
if (valM1D != value[pin_index]) {
  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "freq power", UTL_VOID, NO_SITES, "valM1D", valM1D, "value[pin_index]", value[pin_index], __FILE__, __LINE__);
  return;
}
#endif
			}
		}

		double *destPtr(RFS::MATH::S1DRef(value[site][pin_index]));
		
		bool usingFIR = REDDRAGONFIRFilterEnabledCopy->GetCache(instance);

		// calibration
		if (PRS->FrequencyDomainReadData()->_data_mode == RF_DATA_CALIBRATED)
		{
		
            // apply calfactors
            double rf_gain = REDDRAGONRFGain->GetCache(instance);
            double if_gain = REDDRAGONIFGain->GetCache(instance);
            double level_offset = REDDRAGONMeasureLevelOffset->GetCache(instance); 

            double if_response = usingFIR ? 0.0 : REDDRAGONIFResponse->GetCache(instance);
            double fir_filter_scale = usingFIR? REDDRAGONFIRFilterScale->GetCache(instance) * -1 : 0.0; 
            	
			// calculate cal factor to be applied to data
			double calfactor = 1 / (pow(10.0, (rf_gain + if_gain + if_response + fir_filter_scale + level_offset) / (power_fft ? 10.0 : 20.0)));
			if (REDDRAGONDebugActive)
				REDDRAGON_DEBUG(RF_DEBUG_INFO, "CAL=%f (RF=%f IF=%f PWR_FFT=%c OFF=%f\n", calfactor, REDDRAGONRFGain->GetCache(instance), REDDRAGONIFGain->GetCache(instance), power_fft ? 'T' : 'F', 
				            REDDRAGONMeasureLevelOffset->GetCache(instance));

			// apply calfactor
			for (unsigned long idx(0); idx < capture_size[pin_index]; ++idx)
				destPtr[idx] *= calfactor;
		}
		else if (usingFIR) //even if not calibrated mode, if FIR filter is being used, FIR scale factor needs to be applied
		{
		
            double fir_filter_scale = usingFIR? REDDRAGONFIRFilterScale->GetCache(instance) * -1 : 0.0;
		
            double calfactor = 1 / pow(10.0, fir_filter_scale / (power_fft ? 10.0 : 20.0));
            
            // apply calfactor
			for (unsigned long idx(0); idx < capture_size[pin_index]; ++idx)
				destPtr[idx] *= calfactor;
		
            if (REDDRAGONDebugActive)
				REDDRAGON_DEBUG(RF_DEBUG_INFO, "(uncalibrated) FIR Scale in dBM: %f, CF=%f, PWR_FFT? %c", fir_filter_scale, calfactor, power_fft ? 'T' : 'F');
				
		}

		// SPR179864: even though padding is the right thing to do, skip it for better performance
		// pad with invalid value
		/*double const invalid_value(REDDRAGONInvalidMeasureValue->GetCache(instance)); // per site
		for (unsigned long idx(capture_size[pin_index]); idx < data_size; ++idx)
			destPtr[idx] = invalid_value;*/
	}

	// post processing for log versions
	if (PRS->FrequencyDomainReadData()->_fft_type == RF_LOG_DBM || PRS->FrequencyDomainReadData()->_fft_type == RF_LOG_DBC)
	{
		value = UTL_MATH::Log(value * 10.0 + 1e-21) * 10.0;
		if (PRS->FrequencyDomainReadData()->_fft_type == RF_LOG_DBC)
			for (short i = 0; i < num_pins; ++i)
				value.SetValue(i, value[i] - UTL_MATH::Max(value[i]));
		if (REDDRAGONDebugActive)
			RFS::MATH::ArrayDump("FD:LOG", value);
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_MEASURE_READ::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_MEASURE_READ::Read(const utl_IPinML& pins, FloatM1D& value)
{
	// debug
	if (REDDRAGONDebugActive) REDDRAGON_DEBUG("UTL_REDDRAGON_PR_MEASURE_READ::Read()");

	// get digitizer pins
	unsigned short num_pins = pins.GetNumPins();
	PinML dig_pins = REDDRAGONSM->GetDIGPins();
	//utl_IPinML dig_pins_int = UTL_GetInternalPinML(dig_pins);
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

	// wait for capture to finish
	BoolM1D timeout(dig_pins.GetNumPins());
	REDDRAGONDSPPM->GetProperty(UTL_DSP_PR_WAIT, dig_pins, timeout);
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
	utl_IPinMLIter i_pin;
	utl_IRWFloatM1DIter i_value(value, i_pin);
	for (i_pin = pins.Begin(); !i_pin.End(); ++i_pin)
	{
		// get pin info
		int instance = (*i_pin).GetInstance();
		RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
		SITE site = (*i_pin).GetSite();
		int pin_index = (*i_pin).GetPinIndex();

		// power in dBm
		double power = 0.0;

		// use detector
		if (REDDRAGONSM->UseLogAmp())
		{
			// calculating power(dBm) = DetectorSlope x DetectorVoltage + DetectorOffset
            RFSystem::BrickClockContext activateSBC(hwc, *REDDRAGONHW); // Enable SBC clock, disables upon destruction
            REDDRAGON_PORT_MODULE *prt(REDDRAGONHW->GetPortModule(port));
			double volts = (prt ? prt->readMonitor(hwc, RF_PORT_DETECTOR_5) : -1.0);
			double powerRaw = (volts - 0.6) * (-40.0); // dBm
			double slope = REDDRAGONIFDetSlope->GetCache(instance);
			double offset = REDDRAGONIFDetOffset->GetCache(instance);
			power = slope * powerRaw + offset;
			if (REDDRAGONDebugActive)
				REDDRAGON_DEBUG(RF_DEBUG_INFO, "DETECTOR: RAW=%fV/%fdBm * SLOPE=%f + OFFSET=%f = PWR=%f\n", volts, powerRaw, slope, offset, power);
		}

		// use digitizer
		else
		{
			// process waveform
			if (!waveform[pin_index])
			{
				// get waveform
				StringS wave = "__REDDRAGON_" + dig_pins[pin_index].GetName();
				waveform[pin_index] = dynamic_cast<UTL_DSP_WAVEFORM*>(REDDRAGONWM->FindWaveform(wave));
				if (!waveform[pin_index])
				{
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
					return;
				}

				// get data from cache
				unsigned short read_dec = REDDRAGONDecimationRatioRead->GetCache(instance);
				capt_ddc[pin_index] = REDDRAGONDownConversion->GetCache(instance);
				read_ddc[pin_index] = REDDRAGONDownConversionRead->GetCache(instance);
				samples[pin_index] = REDDRAGONSamples->GetCache(instance);
				sample_rate[pin_index] = REDDRAGONSampleRate->GetCache(instance);
				bin[pin_index] = REDDRAGONBin->GetCache(instance);
				utp[pin_index] = ((REDDRAGONAverageMode->GetCache(instance) == RF_AVERAGE_UTP) || (REDDRAGONAverages->GetCache(instance) == 1));
				if (REDDRAGONDebugActive)
					REDDRAGON_DEBUG(RF_DEBUG_INFO, "DIGITIZER: SAMPLES=%ld RATE=%f UTP=%ld BIN=%ld DDC=%c/%c DEC=%d\n", samples[pin_index], sample_rate[pin_index], utp[pin_index], bin[pin_index],
											capt_ddc[pin_index] ? 'T' : 'F', read_ddc[pin_index] ? 'T' : 'F', read_dec);

				// utp averaging
				if (utp[pin_index])
				{
					// read raw data 
					unsigned long raw_size = samples[pin_index] * (capt_ddc[pin_index] || read_ddc[pin_index] ? 2 : 1);
					m_td_data.Resize(1, raw_size);
                    REDDRAGONTimeDomainRead->ReadRaw(dig_pins[pin_index], waveform[pin_index], 0, raw_size, m_td_data);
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
					RFS::MATH::DFT(samples[pin_index], p_td, REDDRAGONLOOffset->GetCache(instance), sample_rate[pin_index], real, imag);
				power = (real * real + imag * imag);
			}

			// power averaging
			else
				power = REDDRAGONFrequencyDomainRead->m_fd_data_m1d[pin_index][site][bin[pin_index]];

			// convert to dBm
			power = 10.0 * log10(power * 10.0 + 1e-21);
		} // else using digitizer

		// get calibration factors
		double rf_gain = REDDRAGONRFGain->GetCache(instance);
		double if_gain = REDDRAGONIFGain->GetCache(instance);
		
		bool usingFIR = REDDRAGONFIRFilterEnabledCopy->GetCache(instance);
		double if_response = (REDDRAGONSM->UseDigitizer() && usingFIR)? 0.0 : REDDRAGONIFResponse->GetCache(instance);
		double fir_filter_scale = (REDDRAGONSM->UseDigitizer() && usingFIR) ? REDDRAGONFIRFilterScale->GetCache(instance) * -1 : 0.0;
		
		double level_offset = REDDRAGONMeasureLevelOffset->GetCache(instance);
		double user_offset = 0.0;
		/*TODO: Once RFUserCal is reworked, we will apply the calfactor
		RFUserCal* user_cal = REDDRAGONSetUserCal->getUserCal(); 
		if (user_cal)
		{
			FloatS1D s21 = user_cal->GetRIPair(site, pin_index, REDDRAGONMeasureFrequency->GetCache(instance), RF_S21);
			user_offset = 10.0 * log10(s21[0] * s21[0] + s21[1] * s21[1]);
		}*/

		// apply calibration factors

		*i_value = power - (rf_gain + if_gain + if_response + fir_filter_scale + level_offset + user_offset);

/*
double calPower = *i_value;
std::cout<<"Read Power. Raw Power: " <<  power << "\tAppling RFGain : "  << rf_gain   << "\tIF Gain: " << if_gain  << "\tIF_Response: " << if_response << "\tCF: " <<  - (rf_gain + if_gain + if_response + fir_filter_scale + level_offset + user_offset) <<"\t Calibrated Power: " << calPower <<std::endl;
*/


		if (REDDRAGONDebugActive)
		{
			REDDRAGON_DEBUG(RF_DEBUG_INFO, "CALFACTORS: RF=%f IF=%f IFF=%f LEVEL OFFSET=%f USER OFFSET=%f\n", rf_gain, if_gain, if_response, level_offset, user_offset);
			REDDRAGON_DEBUG(RF_DEBUG_INFO, "POWER: RAW=%f CAL=%f\n", power, *i_value);
		}
	} // for( i_pin = pins.Begin()...
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_NOISE_MEASURE_READ::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_NOISE_MEASURE_READ::Read(const utl_IPinML& pins, FloatM2D& value)
{
    // debug
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG("UTL_REDDRAGON_PR_NOISE_MEASURE_READ::Read()");
    // get # of pins
    unsigned short num_pins = pins.GetNumPins();

    // get digitizer pins from setup manager and internal version
    PinML dig_pins = REDDRAGONSM->GetDIGPins();
    //utl_IPinML dig_pins_int = UTL_GetInternalPinML(dig_pins);

    // get secondary internal pins
    utl_IPinML secondary_pins = UTL_GetInternalPinML(REDDRAGONNoiseMeasureSetup->m_pins);

    // debug
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "PINS=%d BUFFER=%ld", num_pins, value.GetSize(0));
    if (REDDRAGONDebugActive) dig_pins.Print();

    FloatM1D power_average[2];
    power_average[0].Resize(num_pins);
    power_average[1].Resize(num_pins);

    // loop pins
    utl_IPinMLIter i_pin, i_src_pin;
    for (utl_IPinMLIter i_pin = pins.Begin(), i_src_pin = secondary_pins.Begin(); !i_pin.End(); ++i_pin, ++i_src_pin)
    {
        // get pin info
	RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
	RF_PORT src_port = (RF_PORT)(*i_src_pin).GetBoardChannel();
	int instance = (*i_pin).GetInstance();
	SITE site = (*i_pin).GetSite();
	int pin_index = (*i_pin).GetPinIndex();
    int msrResourceNum = (*i_pin).GetResource();  
    int srcResourceNum = (*i_src_pin).GetResource();  
    

        power_average[0][site][pin_index] =  REDDRAGONNoisePowerCold->GetCache(instance);
        power_average[1][site][pin_index] =  REDDRAGONNoisePowerHot->GetCache(instance);

        double LOOffset = REDDRAGONLOOffset->GetCache(instance);
        int LOKey =  0;
        if (LOOffset < 0) LOKey = 1;                    
        RF_NOISE_BW  noiseMode = REDDRAGONNoiseMode->GetCache();
        int modeKey = noiseMode * 2 + LOKey +1;



	// get dut gain (power ratio)
        double Gdut = REDDRAGONDUTGain->GetCache(instance);
        if (Gdut != REDDRAGON_NO_FLOAT) Gdut = pow(10.0, Gdut / 10.0);

        // get measure cal factors
        double frequency = REDDRAGONMeasureFrequency->GetCache(instance);

        if (!(REDDRAGONNominalCalFactor->GetCache() & RF_NOISE_SRC))
        {
            double *msr_cf = REDDRAGONReadCalFactors->Get(REDDRAGON_NOISE_MEASURE, port, modeKey, 0 , 0, 0, 0, 0, 0, frequency, false, NULL, true, NULL, msrResourceNum);
        
            // define factors
            double Fdut = 1.0, NFdut = 0.0;
            if (msr_cf)
            {
                // debug
                if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "CALFACTOR MSR(%d,%d,%f)=%e/%e/%f/%f\n", port, LOKey, frequency, msr_cf[0], msr_cf[1], msr_cf[2], msr_cf[3]);

                // get receiver's gain bandwidth calfactor
                double kBG = msr_cf[1];

                // get receiver's noise figure calfactor
                double NFsys = msr_cf[3];
                double Fsys = pow( 10.0, NFsys / 10.0);

                // get the user's loadboard measure network and convert to linear (from measure level offset)
                double Glb_msr = pow( 10.0,REDDRAGONMeasureLevelOffset->GetCache(instance) / 10.0);

                // calculate adjusted noise figure
                double F = Fsys / Glb_msr;


/*
// apply s2p cal values
double userOffset = 1.0;
// For now, do not include the DUT gain from the user's s2p file, pending a revamp of the
// deembedding strategy.  Decided on by Todor/James/Jim/Joao/Henry.  See SPR168912 for details.
// RFUserCal* uCal = REDDRAGONSetUserCal->getUserCal();
// if (uCal)
// {
// 	double s21real = uCal->GetReal(site, pin_index, frequency, RF_S21);
// 	double s21imag = uCal->GetImaginary(site, pin_index, frequency, RF_S21);
// 	userOffset = s21real * s21real + s21imag * s21imag;
// 	if (userOffset == 0.0)
// 		userOffset = 1.0;
// }
F = F / userOffset;
*/




                // calculate Fdut for termination mode (dut gain is given)
                if (REDDRAGONMeasureStart->m_task == UTL_RF_NOISE_TERMINATION_MEASURE_SETUP_TASK)
                {
                    // get cold measurement
                    double Ndut_c = power_average[0][site][pin_index];

                    // get cold calfactor
                    double Nc = msr_cf[0];

                    // calculate the ENR of the terminated DUT
                    double ENRdut;
                    if (Ndut_c >= Nc)  
                        ENRdut = (Ndut_c / Nc - 1.0) * F;
                    else 
                       ENRdut =0;

                    // calculates the noise factor
                    Fdut = (ENRdut + 1.0) / Gdut;
                    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Gdut=%f,\tFdut=%f,\tNdut_c= %e, \n", log10(Gdut) * 10.0, Fdut, Ndut_c);

                } //Cold Term

               // calculate dut gain and Fdut for y Fdut mode
               else
               {
                   // get sorce cal factors
                   double *src_cf = REDDRAGONReadCalFactors->Get(REDDRAGON_NOISE_SOURCE, src_port, 0, 0, 0, 0, 0, 0, 0, frequency, false, NULL, true, NULL, srcResourceNum);
                   if (src_cf)
                   {
                       // debug
                       if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "CALFACTOR SRC(%d,%f) %f/%f/%f\n", src_port, frequency, src_cf[0], src_cf[1], src_cf[2]);

                       // get cold and hot measurements
                       double Ndut_c = power_average[0][site][pin_index];
                       double Ndut_h = power_average[1][site][pin_index];

                       //TODO MC Fix This Must be initalised in cache if we need to do this at all
                       // get the user's loadboard source network and convert to linear (from measure level offset)
                       // double Glb_src = pow(10.0, REDDRAGONSourceLevelOffset->GetCache(instance) / 10.0);
                       // read ENR calfactor (in dB), convert it to linear and apply loadboard source network gain
                       // double ENR = pow(10.0,src_cf[0] / 10.0) * Glb_src;

                       double ENR = pow(10.0,src_cf[0] / 10.0);

                       // calculate the nh-nc term
                       double Nh_Nc = 290.0 * kBG * ENR;

                       // calculate dut gain (in power ratio units) and cache it (if applicable)
                      if (Gdut == REDDRAGON_NO_FLOAT) Gdut = (Ndut_h - Ndut_c) / Nh_Nc;

                      // calculate noise Fdut
                      double Ydut = 1;
                      double Fsys_total = 10;

                      if (Ndut_c  > 0)
                           Ydut = Ndut_h / Ndut_c;

                      if (Ydut > 1)
                         Fsys_total = ENR / (Ydut - 1.0);

                      Fdut = Fsys_total - (F - 1.0) / Gdut;

                      // special case for passive network
                      if (Gdut < 1.0)
                      {
                          Fdut = Fsys_total / Fsys;
                          Gdut = 1.0 / Fdut;                       
                      }

                      if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Ydut=%f Fsystotal=%f Gdut=%f, kBG=%e, Nh-Nc=%e, Fdut=%f,\tNdut_h = %e \tNdut_c= %e, \n", Ydut, Fsys_total, log10(Gdut) * 10.0, msr_cf[1], Nh_Nc, Fdut, Ndut_h, Ndut_c);
                     } //if src_cf
                } //if yfactor

            // calculate noise figure
            NFdut = 10.0 * log10(Fdut);
            } //if msr_cf

            // save noise Fdut
            value[site][pin_index][0] = Fdut;

            // calculate noise figure
            value[site][pin_index][1] = NFdut;

            // return dut gain as dB
            double tmpGDut = 0.0;
            if (Gdut > 0) 
               tmpGDut = log10(Gdut) * 10.0;

            value[site][pin_index][2] = tmpGDut;
            REDDRAGONDUTGain->SetCache(instance,tmpGDut); 

        }//If not nominals

        if (value[site][pin_index].GetSize() >= 5)
        {
            // return Cold Noise
            value[site][pin_index][3] =  power_average[0][site][pin_index];

            // return Hot Noise
            value[site][pin_index][4] =   power_average[1][site][pin_index];
        }
   } //For Pin
} //Read noise

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_TIME_DOMAIN_READ::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_TIME_DOMAIN_READ::Read(const utl_IPinML& pins, FloatM2D& value)
{
	// debug
	if (REDDRAGONDebugActive)
		REDDRAGON_DEBUG("UTL_REDDRAGON_PR_TIME_DOMAIN_READ::Read(%ld)", value.GetSize(1));

	// pin information
	unsigned short num_pins = pins.GetNumPins();
	PinML dig_pins = REDDRAGONSM->GetDIGPins();
	//utl_IPinML dig_pins_int = UTL_GetInternalPinML(dig_pins);

	// wait for capture to finish
	BoolM1D timeout(dig_pins.GetNumPins());
	REDDRAGONDSPPM->GetProperty(UTL_DSP_PR_WAIT, dig_pins, timeout);
	if (timeout.AnyEqual(true))
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Capture not started or not done yet", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
		return;
	}

	// calibrated data requested
	bool calibrated = (PRS->TimeDomainReadData()->_data_mode == RF_DATA_CALIBRATED);
	unsigned long const data_size(value.GetSize(1));
	
    FloatM1D multFactor(PRS->TimeDomainReadData()->_mult_factor); // Start with user multiplication factor.
    if (multFactor == UTL_VOID)
        multFactor.Resize(num_pins, 1.0);	

	// loop pins
	UTL_DSP_WAVEFORM* waveform[num_pins];
	for (unsigned short pin_index = 0; pin_index < num_pins; pin_index++)
		waveform[pin_index] = NULL;
	double sample_rate[num_pins];
	bool capt_ddc[num_pins], read_ddc[num_pins];
	unsigned long samples[num_pins];
	unsigned long loops[num_pins];
	unsigned long raw_size[num_pins];
	unsigned long td_size = 0;
	bool enable_fir[num_pins] {};
    
    utl_IPinMLIter i_pin;
	utl_IRWFloatM1DIter multFac_itr(multFactor, i_pin);
	for (i_pin = pins.Begin(); !i_pin.End(); ++i_pin)
	{
		// get pin info
		int instance = (*i_pin).GetInstance();
		SITE site = (*i_pin).GetSite();
		int pin_index = (*i_pin).GetPinIndex();
        bool usingFIR = REDDRAGONFIRFilterEnabledCopy->GetCache(instance);
        
		// calibration
		if (calibrated)
		{
			// apply calfactors
			double rf_gain = REDDRAGONRFGain->GetCache(instance);
			double if_gain = REDDRAGONIFGain->GetCache(instance);
			double level_offset = REDDRAGONMeasureLevelOffset->GetCache(instance);	
			
			//if FIR filter enabled, apply FIR scale but not if_response. If FIR filter disabled, apply IF response but no FIR scale
            double if_response = usingFIR ? 0.0 : REDDRAGONIFResponse->GetCache(instance);
            double fir_filter_scale = usingFIR? REDDRAGONFIRFilterScale->GetCache(instance) * -1 : 0.0;
            
			double calfactor = 1 / (pow(10.0, (rf_gain + if_gain + level_offset + if_response + fir_filter_scale) / 20.0));
			*multFac_itr *= calfactor;
			
			if (REDDRAGONDebugActive)
				REDDRAGON_DEBUG(RF_DEBUG_INFO, "CALFACTOR=%f (RF GAIN=%f IF GAIN=%f IF_RESPONSE=%f, FIR_SCALE=%f LEVEL OFFSET=%f) MultFactor=%f\n", calfactor, rf_gain, if_gain, if_response,
                                                                                                                                                 fir_filter_scale, level_offset, *multFac_itr);
		}
		else if (usingFIR) //not calibrated but FIR filter enabled? still need to apply FIR scale factor since FIR filtering was performed in the dig
		{
            double fir_filter_scale = REDDRAGONFIRFilterScale->GetCache(instance) * -1;
            double calfactor = 1 / (pow(10.0, fir_filter_scale / 20.0));
            *multFac_itr *= calfactor;
                
            if (REDDRAGONDebugActive)
                REDDRAGON_DEBUG(RF_DEBUG_INFO, "(UNCALIBRATED) FIR SCALE CALFACTOR=%f (FIR_SCALE IN DBM=%f) MultFactor=%f\n", calfactor, fir_filter_scale, *multFac_itr);
		}
		
		// get info for each pin (no sites)
		if (!waveform[pin_index])
		{
			// get waveform
			StringS wave = "__REDDRAGON_" + dig_pins[pin_index].GetName();
			waveform[pin_index] = dynamic_cast<UTL_DSP_WAVEFORM*>(REDDRAGONWM->FindWaveform(wave));
			if (!waveform[pin_index])
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
				return;
			}

			// get data from cache
			sample_rate[pin_index] = REDDRAGONSampleRate->GetCache(instance);
			capt_ddc[pin_index] = REDDRAGONDownConversion->GetCache(instance);
			read_ddc[pin_index] = REDDRAGONDownConversionRead->GetCache(instance);
			samples[pin_index] = REDDRAGONSamples->GetCache(instance);
			loops[pin_index] = REDDRAGONLoops->GetCache(instance);
			
			unsigned long modulo = RFS::MATH::ResequencingModulo(sample_rate[pin_index], REDDRAGONConverterRate->MaxConverterRate(), samples[pin_index], capt_ddc[pin_index]);
			if (REDDRAGONDebugActive)
				REDDRAGON_DEBUG(RF_DEBUG_INFO, "SAMPLES=%ld RATE=%f COMPLEX=%c/%c RATIO=%d LOOPS=%ld MODULO=%d FIR=%c\n", samples[pin_index], sample_rate[pin_index], capt_ddc[pin_index] ? 'T' : 'F',
										read_ddc[pin_index] ? 'T' : 'F', REDDRAGONDecimationRatioRead->GetCache(instance), loops[pin_index], modulo, enable_fir[pin_index] ? 'T' : 'F');

			// read raw data from digitizer
			int ddc = (capt_ddc[pin_index] || read_ddc[pin_index] ? 2 : 1);
			UnsignedM offset(0);
			td_size = samples[pin_index] * ddc;
			raw_size[pin_index] = td_size * loops[pin_index];
			if (PRS->TimeDomainReadData()->_samples > 0) // user provided sample count
			{
				td_size = PRS->TimeDomainReadData()->_samples * ddc;
				raw_size[pin_index] = td_size; // no loops involved since based on user sample count
				offset = PRS->TimeDomainReadData()->_offset * ddc;
			}
			if (data_size < raw_size[pin_index]) {
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Data container not large enough to hold FFT", UTL_VOID, NO_SITES, "User size", IntS(data_size), "Data size", IntS(raw_size[pin_index]), __FILE__, __LINE__);
					return;
			}
			
			//If number of samples is less than minimum required for wdsp (128) we force this number of samples to always be measured, 
            //so we still need to read back blocks of 128 samples, but only save the requested number of samples
			bool min_samples = samples[pin_index] < WDSP_MIN_SAMPLES && loops[pin_index] > 1 && REDDRAGONHW->IsDigWDSP();
            FloatM1D multFac_m1d(1, *multFac_itr);

			if(!min_samples)
                ReadRaw(dig_pins[pin_index], waveform[pin_index], offset, raw_size[pin_index], value, num_pins == 1 ? -1 : pin_index, multFac_m1d);
            else
            {
                FloatM2D temp_value(num_pins, td_size);
                
                for(unsigned int i = 0; i < loops[pin_index]; ++i)
                {
                    temp_value.Resize(num_pins, td_size);
                    
                    //for each loop read the user number of samples at an offset of the loop_count * wdsp_min_samples to get correct data 
                    ReadRaw(dig_pins[pin_index], waveform[pin_index], offset + i * ddc * WDSP_MIN_SAMPLES, td_size, temp_value, num_pins == 1 ? -1 : pin_index, multFac_m1d);
                    
                    double* temp_ptr = RFS::MATH::S1DRef(temp_value[site][pin_index]);
                    
                    //store user samples in output array
                    for(unsigned int j = 0; j < td_size; ++j)
                        value[site][pin_index][i*td_size + j] = temp_ptr[j];
                    
                }
            }
		}

		// SPR179864: even though padding is the right thing to do, skip it for better performance
		// pad with invalid value
		/*double const invalid_value(REDDRAGONInvalidMeasureValue->GetCache(instance)); // per site
		for (unsigned long idx(raw_size[pin_index]); idx < data_size; ++idx)
			destPtr[idx] = invalid_value;*/
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_TIMEDOMAIN_TO_DATABUFF::Write //  This is a read operation so belongs here.
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_TIMEDOMAIN_TO_DATABUFF::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// debug
	if (REDDRAGONDebugActive)
		REDDRAGON_DEBUG("UTL_REDDRAGON_PR_TIMEDOMAIN_TO_DATABUFF::Write()");

	// get reference to struct
	const UTL_RF_TIMEDOMAIN_DATABUFF_STRUCT& st = (const UTL_RF_TIMEDOMAIN_DATABUFF_STRUCT&)value;
	PRS->TimeDomainReadData()->Write(pins, st); // Pass struct to TimeDomain setup so it is valid.

	unsigned short numPins = pins.GetNumPins();
	PinML digPins = REDDRAGONSM->GetDIGPins();

	// wait for capture to finish
	BoolM1D timeout(digPins.GetNumPins());
	REDDRAGONDSPPM->GetProperty(UTL_DSP_PR_WAIT, digPins, timeout);
	if (timeout.AnyEqual(true)) {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Capture not started or not done yet", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
		return;
	}

	// calibrated data requested
	bool calibrated = (PRS->TimeDomainReadData()->_data_mode == RF_DATA_CALIBRATED);

	UTL_DSP_WAVEFORM* waveform[numPins]; 
	for(unsigned pinIndex(0); pinIndex < numPins; pinIndex++)
		waveform[pinIndex] = NULL;

    FloatM1D multFactor(st.multFactor); // Start with user multiplication factor.
    if (multFactor == UTL_VOID)
        multFactor.Resize(numPins, 1.0);

    LTXC::NamedBuffer::NamedBufferSupp::PinMapContext nbufPinContext;
    utl_IPinML digIPins(UTL_GetInternalPinML(digPins));
    utl_IPinMLIter i_pin;
	utl_IRWFloatM1DIter multFac_itr(multFactor, i_pin);
	for(i_pin = pins.Begin(); !i_pin.End(); ++i_pin) {  // Determine calFactor to accumulate into userMultiplication factor.
        nbufPinContext.addMapping(*i_pin, digIPins.GetPinRec(i_pin->GetSite(), i_pin->GetPinIndex()));
		int instance(i_pin->GetInstance());
        bool usingFIR(REDDRAGONFIRFilterEnabledCopy->GetCache(instance));
		// calibration
		if (calibrated) { // determine calfactor
			double rf_gain = REDDRAGONRFGain->GetCache(instance);
			double if_gain = REDDRAGONIFGain->GetCache(instance);
			double level_offset = REDDRAGONMeasureLevelOffset->GetCache(instance);	
			
			//if FIR filter enabled, apply FIR scale but not if_response. If FIR filter disabled, apply IF response but no FIR scale
            double if_response = usingFIR ? 0.0 : REDDRAGONIFResponse->GetCache(instance);
            double fir_filter_scale = usingFIR? REDDRAGONFIRFilterScale->GetCache(instance) * -1 : 0.0;

			double calFactor = 1 / (pow(10.0, (rf_gain + if_gain + level_offset + if_response + fir_filter_scale) / 20.0));
            *multFac_itr *= calFactor;
			if (REDDRAGONDebugActive)
				REDDRAGON_DEBUG(RF_DEBUG_INFO, "CALFACTOR=%f (RF GAIN=%f IF GAIN=%f IF_RESPONSE=%f, FIR_SCALE=%f LEVEL OFFSET=%f) MultFactor=%f\n", 
                                calFactor, rf_gain, if_gain, if_response, fir_filter_scale, level_offset, *multFac_itr);
		}
		else if (usingFIR) //not calibrated but FIR filter enabled? still need to apply FIR scale factor since FIR filtering was performed in the dig
		{
            double fir_filter_scale = REDDRAGONFIRFilterScale->GetCache(instance) * -1;
            double calFactor = 1 / (pow(10.0, fir_filter_scale / 20.0));
            *multFac_itr *= calFactor;
            if (REDDRAGONDebugActive)
                REDDRAGON_DEBUG(RF_DEBUG_INFO, "(UNCALIBRATED) FIR SCALE CALFACTOR=%f (FIR_SCALE IN DBM=%f) MultFactor=%f\n", 
                                calFactor, fir_filter_scale, *multFac_itr);
		}
    }
    nbufPinContext.registerMap(); // Map auto deregisters when going away.
	for(i_pin = pins.Begin(); !i_pin.End(); ++i_pin) {
		// get pin info
		int instance(i_pin->GetInstance());
		int pinIndex(i_pin->GetPinIndex());

		if (!waveform[pinIndex]) { // get info for each pin (no sites)
			// get waveform
			StringS wave = "__REDDRAGON_" + digPins[pinIndex].GetName();
			waveform[pinIndex] = dynamic_cast<UTL_DSP_WAVEFORM*>(REDDRAGONWM->FindWaveform(wave));
			if (!waveform[pinIndex]) {
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
				return;
			}

			// get data from cache
            bool isComplex(REDDRAGONDownConversion->GetCache(instance));
			if (!isComplex) isComplex = REDDRAGONDownConversionRead->GetCache(instance);
			unsigned long samples(REDDRAGONSamples->GetCache(instance));
			unsigned long loops  (REDDRAGONLoops->GetCache(instance));
			
			if (REDDRAGONDebugActive) 
				REDDRAGON_DEBUG(RF_DEBUG_INFO, "SAMPLES=%ld COMPLEX=%c RATIO=%d LOOPS=%ld\n", samples, isComplex ? 'T' : 'F',
                                REDDRAGONDecimationRatioRead->GetCache(instance), loops);

			// read raw data from digitizer
            unsigned rawSize(0);
			UnsignedM offset(0);
			if (PRS->TimeDomainReadData()->_samples > 0) { // user provided sample count
				unsigned long td_size = PRS->TimeDomainReadData()->_samples * (isComplex ? 2 : 1);
				rawSize = td_size; // no loops involved since based on user sample count
				offset = PRS->TimeDomainReadData()->_offset * (isComplex ? 2 : 1);
            }
            else {
                unsigned long td_size = samples * (isComplex ? 2 : 1);
                rawSize = td_size * loops;
			}
            {
                // create M1D versions of data passed to struct
                UnsignedM1D offset_m1d(1, offset);
                UnsignedM1D size_m1d(1, rawSize);
                const FloatM &mFac_mSite1pin(multFactor[pinIndex]);
                FloatM1D multFac_m1d(1, mFac_mSite1pin);
                const PinM &pin(digPins[pinIndex]);

                UTL_DSP_WAVEFORM_READ_STRUCT dspst(UTL_DSP_WAVEFORM_READ_TASK, waveform[pinIndex], offset_m1d, size_m1d, st.DSimData, DSP_DATA_TYPE_ALL, BoolS(false));
                REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_WAVEFORM_READ, pin, dspst);
                REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_DATABUFF_READ, pin, UTL_DSP_DATABUFF_READ_STRUCT(UTL_DSP_DATABUFF_READ_TASK, st.BuffName, multFac_m1d));
            }
		}
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_USER_MEASURE_READ::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_USER_MEASURE_READ::Read(const utl_IPinML& pins, FloatM2D& value)
{
	// debug
	if (REDDRAGONDebugActive)
		REDDRAGON_DEBUG("UTL_REDDRAGON_PR_USER_MEASURE_READ::Read()");

	// get # of pins
	unsigned short num_pins = pins.GetNumPins();

	// get internal digitizer pins
	PinML dig_pins = REDDRAGONSM->GetDIGPins();
	//utl_IPinML dig_ipins = UTL_GetInternalPinML(dig_pins);

	// wait for capture to finish
	BoolM1D timeout(dig_pins.GetNumPins());
	REDDRAGONDSPPM->GetProperty(UTL_DSP_PR_WAIT, dig_pins, timeout);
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

	// loop both rf and dig pins
	for (utl_IPinMLIter i_pin = pins.Begin(); !i_pin.End(); ++i_pin)
	{
		// get pin data
		int instance = (*i_pin).GetInstance();
		SITE site = (*i_pin).GetSite();
		unsigned short pin_index = (*i_pin).GetPinIndex();

		// get info for each pin (no sites)
		if (!waveform[pin_index])
		{
			// get waveform
			StringS wave = "__REDDRAGON_" + dig_pins[pin_index].GetName();
			waveform[pin_index] = dynamic_cast<UTL_DSP_WAVEFORM*>(REDDRAGONWM->FindWaveform(wave));
			if (!waveform[pin_index])
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
				return;
			}

			// get data from cache
			sample_rate[pin_index] = REDDRAGONSampleRate->GetCache(instance);
			capt_ddc[pin_index] = REDDRAGONDownConversion->GetCache(instance);
			read_ddc[pin_index] = REDDRAGONDownConversionRead->GetCache(instance);
			ddc[pin_index] = capt_ddc[pin_index] || read_ddc[pin_index];
			samples[pin_index] = REDDRAGONSamples->GetCache(instance);
			bool utp = (REDDRAGONAverageMode->GetCache(instance) == RF_AVERAGE_UTP || REDDRAGONAverages->GetCache(instance) == 1);
			dig_lo_frequency[pin_index] = REDDRAGONDigLOFrequency->GetCache(instance);
			unsigned long fd_size = RFS::MATH::FFTSize(samples[pin_index], ddc[pin_index], true);
			unsigned long modulo = RFS::MATH::ResequencingModulo(sample_rate[pin_index], REDDRAGONConverterRate->MaxConverterRate(), samples[pin_index], ddc[pin_index]);
			if (REDDRAGONDebugActive)
				REDDRAGON_DEBUG(RF_DEBUG_INFO, "INDEX=%d WAVE=%s RATE=%f COMPLEX=%c/%c SAMPLES=%ld UTP=%c FFT=%ld MODULO=%d\n", pin_index, (const char*)wave, sample_rate[pin_index], capt_ddc[pin_index],
										read_ddc[pin_index], samples[pin_index], utp ? 'T' : 'F', fd_size, modulo);

			// if utp averaging
			if (utp)
			{
				// read data from digitizer
				unsigned long raw_size = samples[pin_index] * (ddc[pin_index] ? 2 : 1);
				m_td_data.Resize(1, raw_size);
				REDDRAGONTimeDomainRead->ReadRaw(dig_pins[pin_index], waveform[pin_index], 0, raw_size, m_td_data, -1, UTL_VOID);

				//s2p user cal factors
				// double userCal = 1.0;
				// For now, do not include the DUT gain from the user's s2p file, pending a revamp of the
				// deembedding strategy.  Decided on by Todor/James/Jim/Joao/Henry.  See SPR168912 for details.
				// RFUserCal* uCal = REDDRAGONSetUserCal->getUserCal();
				// if (uCal)
				// {
				// 	double frequency = REDDRAGONMeasureFrequency->GetCache(instance);
				// 	//REDDRAGONMeasureFrequency->GetCache(instance);
				// 	double s21real = uCal->GetReal(site, pin_index, frequency, RF_S21);
				// 	double s21imag = uCal->GetImaginary(site, pin_index, frequency, RF_S21);

				// 	userCal = s21real * s21real + s21imag * s21imag;

				// 	//we gonna multiply this factor into the total offset
				// 	//if we can't retrieve the ucal factors and userCal =0, make it 1
				// 	// Factor * 1 = Factor (therefore unchanged)
				// 	if (userCal == 0)
				// 		userCal = 1.0;
				// }

				// apply hann window (if applicable)
				if (REDDRAGONSyncMode->GetCache() == RF_SYNC_MODE_ASYNCHRONOUS)
					RFS::MATH::ApplyHannWindow(raw_size, ddc[pin_index], m_td_data);

				// perform a power fft (using internal storage)
				REDDRAGONFrequencyDomainRead->m_fd_data_m1d[pin_index].Resize(fd_size);
				REDDRAGONFrequencyDomainRead->m_fd_data_m1d[pin_index] = RFS::MATH::FFT(true, ddc[pin_index], m_td_data[0]);
			}
		}

        bool usingFIR = REDDRAGONFIRFilterEnabledCopy->GetCache(instance);

		// calculate cal factor to be applied to data
        double rf_gain = REDDRAGONRFGain->GetCache(instance);
        double if_gain = REDDRAGONIFGain->GetCache(instance);
        double level_offset = REDDRAGONMeasureLevelOffset->GetCache(instance); 
        double if_response = usingFIR? 0.0 : REDDRAGONIFResponse->GetCache(instance);
        double fir_filter_scale = usingFIR? REDDRAGONFIRFilterScale->GetCache(instance) * -1 : 0.0;
        
		
		double calfactor = 1 / (pow(10.0, (rf_gain + if_gain + fir_filter_scale + if_response + level_offset) / 10.0));

		// get native pointer to frequency domain data
		double* p_fd = RFS::MATH::S1DRef(REDDRAGONFrequencyDomainRead->m_fd_data_m1d[pin_index][site]);
		int m_fd_data_m1d_size = REDDRAGONFrequencyDomainRead->m_fd_data_m1d[pin_index].GetSize();

		// loop user frequencies
		for (unsigned long index = 0; index < (unsigned long)PRS->UserMeasureReadData()->_frequencies.GetSize(); index++)
		{
			// get frequency and bandwidth
			double frequency = PRS->UserMeasureReadData()->_frequencies[index];
			double bandwidth = (PRS->UserMeasureReadData()->_bandwidths == UTL_VOID ? 0.0 : PRS->UserMeasureReadData()->_bandwidths[index]);

			// calculate bin start and stop
			long bin_start = RFS::MATH::Bin(samples[pin_index], sample_rate[pin_index], frequency - bandwidth / 2.0, dig_lo_frequency[pin_index]);
			long bin_stop  = RFS::MATH::Bin(samples[pin_index], sample_rate[pin_index], frequency + bandwidth / 2.0, dig_lo_frequency[pin_index]);
			long bin_from  = std::min(bin_start, bin_stop);
			long bin_to    = std::max(bin_start, bin_stop);
// 			std::cout << "USER_MEASURE_READ::Read(1) ----- index: " << index << ", frequency: " << frequency << ", bandwidth: " << bandwidth << ", bin_start: " << bin_start << ", bin_stop: " << bin_stop  << std::endl;
// 			std::cout << "USER_MEASURE_READ::Read(2) ----- samples[pin_index]: " << samples[pin_index] << ", sample_rate[pin_index]: " << sample_rate[pin_index] << ", dig_lo_frequency[pin_index]: " << dig_lo_frequency[pin_index] << std::endl;
// 			std::cout << "USER_MEASURE_READ::Read(3) ----- RFS::MATH::FFTSize(samples[pin_index], ddc[pin_index], true) - fdsize: " << RFS::MATH::FFTSize(samples[pin_index], ddc[pin_index], true) << std::endl;
            
			// apply calfactors over bandwidth
			double power = 0.0;
			for (long bin = bin_from; bin <= bin_to; ++bin)
			{
                //MIGHT NEED TO APPLY IFF ON A BIN-BASED BASIS (CURRENTLY APPLYING JUST CENTER IF FOR WHOLE BIN)
                // sample rate / samples = bin resolution
                // bin resolution * bin = if_freq
                // search for if_freq, get calfactor
                // convert calfactor to mag                      
				//double if_response = 1.0;
				power += p_fd[((bin < 0) ? m_fd_data_m1d_size + bin : bin)];

				if (REDDRAGONDebugActive)
					REDDRAGON_DEBUG(RF_DEBUG_INFO, "BIN=%ld IFF=%f RAW=%f CAL=%f\n", ((bin < 0) ? m_fd_data_m1d_size + bin : bin), if_response, p_fd[bin], power);
			}
			
			//apply calfactor to full sum of powers instead of each measurement 
			power *= calfactor;

			// convert to dBm adding to result array
			value[site][pin_index][index] = 10.0 * log10(power * 10.0 + 1e-21);
			if (REDDRAGONDebugActive)
				REDDRAGON_DEBUG(RF_DEBUG_INFO, "FREQ=%f CAL=%f\n", frequency, value[site][pin_index][index]);
		}
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_VECTOR_1PORT_MEASURE_READ::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_VECTOR_1PORT_MEASURE_READ::Read(const utl_IPinML& pins, FloatM2D& value)
{
    // debug
    if (REDDRAGONDebugActive)
        REDDRAGON_DEBUG("UTL_REDDRAGON_PR_VECTOR_1PORT_MEASURE_READ::Read()");
    
    // get # pins
    unsigned short num_pins = pins.GetNumPins();
    
    // get internal digitizer pins
    PinML dig_pins = REDDRAGONSM->GetDIGPins();
    //utl_IPinML dig_ipins = UTL_GetInternalPinML(dig_pins);
    
    // wait for capture to finish
    BoolM1D timeout(dig_pins.GetNumPins());
    REDDRAGONDSPPM->GetProperty(UTL_DSP_PR_WAIT, dig_pins, timeout);
    if (timeout.AnyEqual(true))
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Capture not started or not done yet", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
        return;
    }
    
    // get # frequencies
    unsigned long frequencies = PRS->VectorMeasureReadData()->_frequencies.GetSize();
    
    // get # ratio averages
    unsigned long numRatioLoops = REDDRAGONVector1PortMeasureSetup->m_ratio_averages;
    
    static RFSystem::OverlayInsertionLossLookup *insertionLookup(RFSystem::OverlayInsertionLossLookup::getLookup(REDDRAGON_DRIVER::GetRDDriver()->HWTypeREDDRAGON));
    
    // temporary storage
    UTL_DSP_WAVEFORM* waveform[num_pins];
    for (unsigned short pin_index = 0; pin_index < num_pins; pin_index++)
        waveform[pin_index] = NULL;
    bool ddc[num_pins];
    unsigned long samples[num_pins];
    unsigned long loops[num_pins];
    
    // loop pins
    for (utl_IPinMLIter i_pin = pins.Begin(); !i_pin.End(); ++i_pin)
    {
        // get port #
        int instance = (*i_pin).GetInstance();
        RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
        SITE site = (*i_pin).GetSite();
        int pin_index = (*i_pin).GetPinIndex();
        int resource = (*i_pin).GetResource();  
        double* raw_ptr;
        
        
        // get waveform
        StringS wave = "__REDDRAGON_" + dig_pins[pin_index].GetName();
        waveform[pin_index] = dynamic_cast<UTL_DSP_WAVEFORM*>(REDDRAGONWM->FindWaveform(wave));
        if (!waveform[pin_index])
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
            return;
        }
        
        // get data from cache
        samples[pin_index] = REDDRAGONSamples->GetCache(instance);
        ddc[pin_index] = REDDRAGONDownConversion->GetCache(instance);
        loops[pin_index] = REDDRAGONLoops->GetCache(instance);
        if (REDDRAGONDebugActive)
        REDDRAGON_DEBUG(RF_DEBUG_INFO, "INDEX=%d WAVE=%s COMPLEX=%d SAMPLES=%ld\n", pin_index, (const char*)wave, ddc[pin_index], samples[pin_index]);
        
        // read raw data from digitizer
        int digN = samples[pin_index] * (ddc[pin_index] ? 2 : 1);
        unsigned long raw_size = digN * loops[pin_index];
        
        //If number of samples is less than minimum required for wdsp (128) we force this number of samples to always be measured, 
        //so we still need to read back blocks of 128 samples, but only save the requested number of samples
        bool min_samples = samples[pin_index] < WDSP_MIN_SAMPLES && REDDRAGONHW->IsDigWDSP();
        
        if(!min_samples)
        {
            m_td_data.Resize(1, raw_size);
            //TODO potentially change this to read all pins at once
            //text file this
            REDDRAGONTimeDomainRead->ReadRaw(dig_pins[pin_index], waveform[pin_index], 0, raw_size, m_td_data);
            raw_ptr = RFS::MATH::S1DRef(m_td_data[site][0]);
        }
        else
        {
            raw_ptr = new double[raw_size];
            
            for(unsigned int i = 0; i < loops[pin_index]; ++i)
            {
                m_td_data.Resize(1, digN);
                //for each loop read the user number of samples at an offset of the loop_count * wdsp_min_samples to get correct data
                REDDRAGONTimeDomainRead->ReadRaw(dig_pins[pin_index], waveform[pin_index], i*(ddc[pin_index] ? 2 : 1)*WDSP_MIN_SAMPLES, digN, m_td_data);
                double* temp_ptr = RFS::MATH::S1DRef(m_td_data[site][0]);
                
                //store user samples in output array 
                for(int j = 0; j < digN; ++j)
                    raw_ptr[i*digN + j] = temp_ptr[j];
            }
        }
        
        // calculate real/imag values
        // ratio averaging
        
        // complex ratio avg
        double* incidentData;
        double* reflectedData;
        unsigned long startDex;//, stopDex;
        
        std::complex<double> raw[frequencies];
        for( unsigned long j(0); j < frequencies; j++ )
        {
        
            // Sum the complex ratios over the number of loops
            std::complex<double> GammaRatioLoopAvg(0.0, 0.0);
            std::complex<double> GammaRatioLoop(0.0, 0.0);//double GammaRatioLoop[2] = {0.0, 0.0};
            
            for (unsigned long loopIndex(0); loopIndex < numRatioLoops; ++loopIndex)
            {
                startDex = digN * 2 * (loopIndex + j * numRatioLoops);
                incidentData = raw_ptr + startDex;
                reflectedData = raw_ptr + startDex + digN;
                
                if(0)
                {
                    //std::cout << "Raw capture fArrayS1D  UTL_REDDRAGON_PR_VECTOR_1PORT_MEASURE_READ::Read()" << fArrayS1D << ", fArrayS1D.GetSize() " << fArrayS1D.GetSize() << ", numRatioLoops " << numRatioLoops << ", frequencies " << frequencies << std::endl;
                    //std::cout << "Re \tIm  " << std::endl;
                    //for(int i=0; i < fArrayS1D.GetSize()/2; ++i)
                    //{
                    // std::cout << fArrayS1D[i*2] << "\t " << fArrayS1D[i*2+1] << std::endl;
                    //}
                    string fileString = "/tmp/REDDRAGONVector1PortRawDump";
                    
                    if(!opendir(fileString.c_str()))
                    mkdir(fileString.c_str(), (S_IRWXO | S_IRWXG | S_IRWXU));
                    
                    fileString.append("/port_" + std::to_string((int)port));
                    
                    if(!opendir(fileString.c_str()))
                    mkdir(fileString.c_str(), (S_IRWXO | S_IRWXG | S_IRWXU));
                    
                    fileString.append("/"+std::to_string(numRatioLoops));
                    fileString.append("_loops_");
                    fileString.append(std::to_string(PRS->VectorMeasureReadData()->_frequencies[j]));
                    fileString.append("_Hz");
                    
                    string fileInc = fileString + "_incident.txt";
                    string fileRef = fileString + "_reflect.txt";
                    
                    StringS fileStringSI = (StringS)fileInc.c_str();
                    StringS fileStringSR = (StringS)fileRef.c_str();
                    IntS file1 = IO.Open(fileStringSI, "w");
                    IntS file2 = IO.Open(fileStringSR, "w");       
                        
                    for(int i = 0; i < digN/2; ++i)
                    {
                        IO.Print(file1, "%f\t %f\n", (FloatS)incidentData[i*2], (FloatS)incidentData[i*2 + 1]);
                        IO.Print(file2, "%f\t %f\n", (FloatS)reflectedData[i*2], (FloatS)reflectedData[i*2 + 1]);             
                    }
                    IO.Close(file1);
                    IO.Close(file2);    
                
                }  
                
                if (ddc[pin_index])
                {
                    // Sum the complex ratios over the number of samples
                    double IncidentAvg[2] = {0.0, 0.0};
                    double ReflectAvg[2] = {0.0, 0.0};
                        
                    for(int n = 0; n < digN/2; ++n)
                    {
                        IncidentAvg[0] += *incidentData++;
                        ReflectAvg[0] += *reflectedData++;
                        
                        IncidentAvg[1] += *incidentData++ * -1.0;
                        ReflectAvg[1] += *reflectedData++ * -1.0;
                                                    
                    } // for(int n = 0; n < incidentData.GetSize()/2; ++n)
                    
                    //complex divide each average and add to running sum for each ratio loop
                    GammaRatioLoopAvg += *((std::complex<double> *)ReflectAvg) / *((std::complex<double> *)IncidentAvg);
                }
                else
                {
                    // get native pointer to time domain data
                    double* p_id = incidentData;//RFS::MATH::S1DRef(incidentData);
                    double* p_rd = reflectedData;//RFS::MATH::S1DRef(reflectedData);
                    
                    double incident[2] = {0.0, 0.0};
                    double reflected[2] = {0.0, 0.0};
                    
                    RFS::MATH::DFT(samples[pin_index], p_id, REDDRAGONIFFrequency->GetCache(instance), REDDRAGONSampleRate->GetCache(instance), incident[0], incident[1]);
                    RFS::MATH::DFT(samples[pin_index], p_rd, REDDRAGONIFFrequency->GetCache(instance), REDDRAGONSampleRate->GetCache(instance), reflected[0], reflected[1]);
                    
                    // Calculate the mag and phase ratios and average over the number of samples
                    GammaRatioLoop += *(std::complex<double> *)reflected / *(std::complex<double> *)incident;
                
                }
            } // for (int loopIndex
            if (ddc[pin_index])
            {
                // Average the complex ratios over the number of ratio loops
                GammaRatioLoopAvg /= (double)numRatioLoops;
                raw[j] = GammaRatioLoopAvg;
            }
            else
            {
                raw[j] = GammaRatioLoop / (double)numRatioLoops;
            }
        }
        
        if(min_samples)
            delete[] raw_ptr;
        
        // get user cal object pointer
        RFUserCal* uCal = REDDRAGONSetUserCal->getUserCal();
        
        // define arrays to store cal factors
        std::complex<double> s11[frequencies];
        // read cal factors (if not raw results)
        if (PRS->VectorMeasureReadData()->_data_mode == RF_DATA_CALIBRATED)
        {
            // loop frequencies
            for (unsigned long index(0); index < frequencies; index++)
            {
                std::complex<double> e00;
                std::complex<double> e11;
                std::complex<double> e10e01;
                // get frequency
                double frequency = PRS->VectorMeasureReadData()->_frequencies[index];
                
                // apply overlay to path lookup just like in USER_MEASURE_SETUP
                double overlay_rf_gain_nominal = 0.0;
                if (insertionLookup)
                {
                    // * -1 since its incident
                    overlay_rf_gain_nominal = insertionLookup->getInsertionLoss(i_pin->GetResource(), frequency) * -1;
                }

                RF_RCV_PATH path;
                
                //if path is locked get it from cache (this should only be used by verify), otherwise calculate it based on freq and level
                if(REDDRAGONPathMode->GetCache(instance) == RF_PATH_LOCKED)
                {
                    path = REDDRAGONReceivePath->GetCache(instance);
                }
                else
                {
                    float level = REDDRAGONMeasureLevel->GetCache(instance);                    
                    path = REDDRAGON_DATA::GetMeasurePath(RF_INCIDENT, frequency, true, level + overlay_rf_gain_nominal, false, RF_PERFORMANCE_HIGH_LINEARITY);
                }
                
                // read cal factors
                double* terms = REDDRAGONReadCalFactors->Get(REDDRAGON_VECTOR_ONE_PORT_ERROR_TERM, port, path, 0, 0, 0, 0, 0, 0, PRS->VectorMeasureReadData()->_frequencies[index], false, NULL, true, NULL, resource);
                if (terms)
                {
                    // debug
                    if (REDDRAGONDebugActive)
                    REDDRAGON_DEBUG(RF_DEBUG_INFO, "(%d,%d,%f) e00=[%f][%f] e11=[%f][%f] e10e01=[%f][%f]\n", port, path, PRS->VectorMeasureReadData()->_frequencies[index], terms[0],
                        terms[1], terms[2], terms[3], terms[4], terms[5]);
                    
                    // save error terms
                    e00 = *(std::complex<double> *)   &(terms[0]);
                    e11 = *(std::complex<double> *)   &(terms[2]);
                    e10e01 = *(std::complex<double> *)&(terms[4]);
                }
                // calculate s11
                std::complex<double> raw_e00 = raw[index] - e00;
                std::complex<double> rawe11 = raw[index] * e11;
                std::complex<double> e00e11 = e00 * e11;
                std::complex<double> deltaE = e00e11 - e10e01;
                std::complex<double> rawe11_deltaE = rawe11 - deltaE;
                s11[index] = raw_e00 / rawe11_deltaE;
                if (uCal)
                {
                    ///u for user
                    
                    std::complex<double> s11u(uCal->GetReal(site, pin_index, frequency, RF_S11), uCal->GetImaginary(site, pin_index, frequency, RF_S11));
                    std::complex<double> s21u(uCal->GetReal(site, pin_index, frequency, RF_S21), uCal->GetImaginary(site, pin_index, frequency, RF_S21));
                    std::complex<double> s12u(uCal->GetReal(site, pin_index, frequency, RF_S12), uCal->GetImaginary(site, pin_index, frequency, RF_S12));
                    std::complex<double> s22u(uCal->GetReal(site, pin_index, frequency, RF_S22), uCal->GetImaginary(site, pin_index, frequency, RF_S22));
                    std::complex<double> SDet = (s11u * s22u) - (s21u * s12u);
                    s11[index] = (s11[index] - s11u) / ((s22u * s11[index]) - SDet);
                }
            }
        }
        // calculate for other result modes
        double* p_data = RFS::MATH::S1DRef(value[site][pin_index]);
        for (unsigned long frequency(0); frequency < frequencies; frequency++)
        {
            // raw results
            double r, i;
            if (PRS->VectorMeasureReadData()->_data_mode == RF_DATA_RAW)
            {
                r = raw[frequency].real();
                i = raw[frequency].imag();
            }
            
            // calibrated results
            else
            {
                r = s11[frequency].real();
                i = s11[frequency].imag();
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
// UTL_REDDRAGON_PR_VECTOR_2PORT_MEASURE_READ::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_VECTOR_2PORT_MEASURE_READ::Read(const utl_IPinML& pins, FloatM2D& value)
{
  // debug
  if (REDDRAGONDebugActive)
    REDDRAGON_DEBUG("UTL_REDDRAGON_PR_VECTOR_2PORT_MEASURE_READ::Read()");
    
  // get # pins
  unsigned short num_pins = pins.GetNumPins();

  // save current pin
  PinML pins_1st = REDDRAGONSM->GetCurrentPin(RF_SETUP_MEASURE);
  PinML pins_2nd = REDDRAGONVector2PortMeasureSetup->m_pins;
    
  PinML port1 = REDDRAGONSM->GetPins(RF_SETUP_MEASURE, 0);
  utl_IPinML ipins_1st = UTL_GetInternalPinML(port1);
    
  for(utl_IPinMLIter ipins = pins.Begin(), ipins1 = ipins_1st.Begin(); !ipins.End(); ++ipins, ++ipins1)
    {
      RF_PORT chan1 = (RF_PORT)(*ipins).GetBoardChannel();
      RF_PORT chan2 = (RF_PORT)(*ipins1).GetBoardChannel();
        
      if(chan1 != chan2 || ipins.GetNumPins() != ipins1.GetNumPins())
        {
	  UTL_ReportError(UTL_ERR_INVALID_PIN, "Read2PortVector pins do not match DefineSetup pins (or pin order)", pins_1st, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
	  return;
        }              
    }
    
  // get 1st pins
  utl_IPinML ipins = pins;
  REDDRAGONSM->FindPin(pins_1st, RF_SETUP_MEASURE, false);
  PinML dig_pins = REDDRAGONSM->GetDIGPins();

  // get 2nd pins
  utl_IPinML ipins_2nd = UTL_GetInternalPinML(pins_2nd);
  ipins_2nd.SetFilter(utl_HWAttr(REDDRAGON_DRIVER::GetRDDriver()->HWTypeREDDRAGON));

  // wait for capture to finish
  BoolM1D timeout(dig_pins.GetNumPins());
  REDDRAGONDSPPM->GetProperty(UTL_DSP_PR_WAIT, dig_pins, timeout);
  if (timeout.AnyEqual(true))
    {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Capture not started or not done yet", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
      return;
    }

  // get # frequencies
  int frequencies = PRS->VectorMeasureReadData()->_frequencies.GetSize();

  // get # ratio averages
  int numRatioLoops = REDDRAGONVector2PortMeasureSetup->m_ratio_averages;

  // temporary storage
  UTL_DSP_WAVEFORM* waveform[num_pins];
  for (unsigned short pin_index = 0; pin_index < num_pins; pin_index++)
    waveform[pin_index] = NULL;
	
  unsigned long samples[num_pins];
  unsigned long loops[num_pins];

  RFUserCal* uCal = REDDRAGONSetUserCal->getUserCal();

  static RFSystem::OverlayInsertionLossLookup *insertionLookup(RFSystem::OverlayInsertionLossLookup::getLookup(REDDRAGON_DRIVER::GetRDDriver()->HWTypeREDDRAGON));

  // loop pins
  for (utl_IPinMLIter i_pin = ipins.Begin(), i_pin_2nd = ipins_2nd.Begin(); !i_pin.End(); i_pin++, i_pin_2nd++)
  {
      // get port #s
      int instance = (*i_pin).GetInstance();
      int instance2 = (*i_pin_2nd).GetInstance();
      RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
      RF_PORT paired_port = (RF_PORT)(*i_pin_2nd).GetBoardChannel();
      SITE site = (*i_pin).GetSite();
      int pin_index = (*i_pin).GetPinIndex();
      
      int resource = (*i_pin).GetResource();
      int resource2 = (*i_pin_2nd).GetResource();      
        
      double* raw_ptr1;
      double* raw_ptr2;
      
	  // get 1st pins
	  REDDRAGONSM->FindPin(pins_1st, RF_SETUP_MEASURE, false);
	  PinML dig_pins = REDDRAGONSM->GetDIGPins();

	  // get waveform
	  StringS wave = "__REDDRAGON_" + dig_pins[pin_index].GetName();
	  waveform[pin_index] = dynamic_cast<UTL_DSP_WAVEFORM*>(REDDRAGONWM->FindWaveform(wave));

	  if (!waveform[pin_index])
	    {
	      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
	      return;
	    }

	  // get data from cache
	  samples[pin_index] = REDDRAGONSamples->GetCache(instance);
	  loops[pin_index] = REDDRAGONLoops->GetCache(instance);
	  if (REDDRAGONDebugActive)
	    REDDRAGON_DEBUG(RF_DEBUG_INFO, "INDEX=%d WAVE=%s COMPLEX=%d SAMPLES=%ld\n", pin_index, (const char*)wave, true, samples[pin_index]);
        
      //If number of samples is less than minimum required for wdsp (128) we force this number of samples to always be measured, 
      //so we still need to read back blocks of 128 samples, but only save the requested number of samples        
      bool min_samples = samples[pin_index] < WDSP_MIN_SAMPLES && REDDRAGONHW->IsDigWDSP();
      int digN = samples[pin_index] * 2;
	  // read data from digitizer
	  unsigned long raw_size = digN * loops[pin_index];
	  
	if(!min_samples)
	{
	  m_td_data.Resize(1, raw_size);
	  REDDRAGONTimeDomainRead->ReadRaw(dig_pins[pin_index], waveform[pin_index], 0, raw_size, m_td_data);
	  raw_ptr1 = RFS::MATH::S1DRef(m_td_data[site][0]);
    }
    else
    {
        raw_ptr1 = new double[raw_size];
            
        for(unsigned int i = 0; i < loops[pin_index]; ++i)
        {
            m_td_data.Resize(1, digN, 0);
            //for each loop read the user number of samples at an offset of the loop_count * wdsp_min_samples to get correct data
            REDDRAGONTimeDomainRead->ReadRaw(dig_pins[pin_index], waveform[pin_index], i*2*WDSP_MIN_SAMPLES, digN, m_td_data);
            double* temp_ptr = RFS::MATH::S1DRef(m_td_data[site][0]);
            //store user samples in output array 
            for(int j = 0; j < digN; ++j)
                raw_ptr1[i*digN + j] = temp_ptr[j];
        }
    }
	  // get 2nd pins
	  REDDRAGONSM->FindPin(pins_2nd, RF_SETUP_MEASURE, false);
	  PinML dig_pins_2nd = REDDRAGONSM->GetDIGPins();

	  // get 2nd waveform
	  wave = "__REDDRAGON_" + dig_pins_2nd[pin_index].GetName();
	  waveform[pin_index] = dynamic_cast<UTL_DSP_WAVEFORM*>(REDDRAGONWM->FindWaveform(wave));
	  if (!waveform[pin_index])
	    {
	      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
	      return;
	    }

	  // read data from 2nd digitizer
    if(!min_samples)
    {
        m_td_data_2nd.Resize(1, raw_size);
        REDDRAGONTimeDomainRead->ReadRaw(dig_pins_2nd[pin_index], waveform[pin_index], 0, raw_size, m_td_data_2nd);
        raw_ptr2 = RFS::MATH::S1DRef(m_td_data_2nd[site][0]);
    }
	else
	{
        raw_ptr2 = new double[raw_size];
            
        for(unsigned int i = 0; i < loops[pin_index]; ++i)
        {
            m_td_data_2nd.Resize(1, digN);
            //for each loop read the user number of samples at an offset of the loop_count * wdsp_min_samples to get correct data
            REDDRAGONTimeDomainRead->ReadRaw(dig_pins_2nd[pin_index], waveform[pin_index], i*2*WDSP_MIN_SAMPLES, digN, m_td_data_2nd); 
            double* temp_ptr = RFS::MATH::S1DRef(m_td_data_2nd[site][0]);
            //store user samples in output array 
            for(int j = 0; j < digN; ++j)
                raw_ptr2[i*digN + j] = temp_ptr[j];
        }
	}

      // get generator id
      RF_GENERATOR generator = REDDRAGONSM->GetGenerator(port, RF_TONE_1);

      // debug info
      if (REDDRAGONDebugActive)
	REDDRAGON_DEBUG(RF_DEBUG_INFO, "PORT=%d GEN=%d", port, generator);
#if 0
      FloatS1D fArraySV = m_td_data[site][0];
      FloatS1D fArray2SV = m_td_data_2nd[site][0];
      if(0)
        {
	  std::cout << "UTL_REDDRAGON_PR_VECTOR_2PORT_MEASURE_READ::Read()" << std::endl;
	  std::cout << "Raw capture fArraySV  " << fArraySV << ", fArraySV.GetSize() " << fArraySV.GetSize() << ", numRatioLoops " << numRatioLoops << ", frequencies " << frequencies << std::endl;
	  std::cout << "port1: " << (*i_pin).GetBoardChannel() << ", \t \t \t port2: " << (*i_pin_2nd).GetBoardChannel() << std::endl;
	  std::cout << "Re \tIm  " << std::endl;
        }
      for(int i=0; i < fArraySV.GetSize()/2; ++i)
        {
	  if(MATH.Abs(fArraySV[i*2]) > 0.707 || MATH.Abs(fArraySV[i*2+1]) > 0.707 || MATH.Abs(fArray2SV[i*2]) > 0.707 || MATH.Abs(fArray2SV[i*2+1]) > 0.707)
            std::cout << fArraySV[i*2] << " " << fArraySV[i*2+1] << "\t \t" << fArray2SV[i*2] << " " << fArray2SV[i*2+1] << std::endl;
        }
#endif			

      double* incidentData;
      double* transmissionData;
      double* reflectedData;


      std::complex<double> S11meas[frequencies];
      std::complex<double> S21meas[frequencies];
      std::complex<double> S12meas[frequencies];
      std::complex<double> S22meas[frequencies];
      int startDex = 0;

      // complex ratio avg
      for (int j = 0; j < frequencies; j++)
	{
            
	  std::complex<double> S11RatioLoopAvg(0.0, 0.0);
	  std::complex<double> S21RatioLoopAvg(0.0, 0.0);
	  std::complex<double> S12RatioLoopAvg(0.0, 0.0);
	  std::complex<double> S22RatioLoopAvg(0.0, 0.0);
	  
	  for (int direction = 0; direction < 2; direction++)
	    {              
	      // Sum the complex ratios over the number of loops				
	      for (int loopIndex = 0; loopIndex < numRatioLoops; ++loopIndex)
		{					                   
		  //printf("\nstartdex: %d, start+dig: %d, direction: %d \n\n", startDex, startDex+digN, direction);
                  
		  incidentData = 		(direction == 0 ? 	raw_ptr1 + startDex		: raw_ptr2 + startDex);              
		  transmissionData = 	(direction == 0 ? raw_ptr2 + startDex	: raw_ptr1 + startDex);               
		  reflectedData = 	(direction == 0 ? raw_ptr1 + startDex	+ digN	: raw_ptr2 + startDex + digN);
                    
		  startDex += digN * 2;
		  //printf("incidentsize: %d, transmit: %d, reflect: %d\n", incidentData.GetSize(), transmissionData.GetSize(), reflectedData.GetSize());
                    
#if 0             
//use this to save raw text dump files of each individual capture       
                    
                    string folder = "/tmp/REDDRAGONReadVector2PortRawDump";
                    if(!opendir(folder.c_str()))
                        mkdir(folder.c_str(), (S_IRWXO | S_IRWXG | S_IRWXU));
                    //else closedir((DIR*)folder.c_str());
                        
                    string port_pair = std::to_string(((int)port)) + "_" + std::to_string(((int)paired_port));
                    folder += "/pair_" + port_pair;
                    
                    if(!opendir(folder.c_str()))
                        mkdir(folder.c_str(), (S_IRWXO | S_IRWXG | S_IRWXU));
                    //else closedir((DIR*)folder.c_str());
                    
                    //enable this to save under autocal connection mode sub directory
                    if(true)
                    {    
                        folder += "/" + RF.GetAutoCalLoadBoardConnectionMode(port1)[0];
                      
                        if(!opendir(folder.c_str()))
                            mkdir(folder.c_str(), (S_IRWXO | S_IRWXG | S_IRWXU));
                        //else closedir((DIR*)folder.c_str());  
                    }
                    
                    string msrRange = "";
                    
                    if(REDDRAGONPathMode->GetCache(instance) == RF_PATH_LOCKED || REDDRAGONPathMode->GetCache(instance2) == RF_PATH_LOCKED)
                    {
                        RF_RCV_PATH path1 = REDDRAGONReceivePath->GetCache(instance);
                        RF_RCV_PATH path2 = REDDRAGONReceivePath->GetCache(instance2);
                        
                        //make sure we only use path 6 and 7 for keys
                        if(path1 == RF_RCV_PATH_8)
                            path1 = RF_RCV_PATH_6;
                        else if(path1 == RF_RCV_PATH_9)
                            path1 = RF_RCV_PATH_7;
                        //path2
                        if(path2 == RF_RCV_PATH_8)
                            path2 = RF_RCV_PATH_6;
                        else if(path2 == RF_RCV_PATH_9)
                            path2 = RF_RCV_PATH_7;
                            
                        if(path1 == RF_RCV_PATH_7 && path2 == RF_RCV_PATH_7) msrRange += "/msrRange_1";
                        else if(path1 == RF_RCV_PATH_7 && path2 == RF_RCV_PATH_6) msrRange += "/msrRange_2";
                        else if(path1 == RF_RCV_PATH_6 && path2 == RF_RCV_PATH_7) msrRange += "/msrRange_3";
                        else msrRange += "/msrRange_4";  
                    }
                    
                    folder += msrRange;
                    
                    if(!opendir(folder.c_str()))
                        mkdir(folder.c_str(), (S_IRWXO | S_IRWXG | S_IRWXU));
                    //else closedir((DIR*)folder.c_str());      
                      
                    folder += "/" + std::to_string(PRS->VectorMeasureReadData()->_frequencies[j]) + "Hz";
                    
                    if(!opendir(folder.c_str()))
                        mkdir(folder.c_str(), (S_IRWXO | S_IRWXG | S_IRWXU));
                    //else closedir((DIR*)folder.c_str());                            
                    
                    string fileStringIncident  = folder + "/port_";
                    string fileStringReflect  = folder + "/port_"; 
                    string fileStringTransmit = folder + "/port_";
                    
                    if(direction == 0)
                    {
                        fileStringIncident += std::to_string(((int)port)) + "_incident_capture.txt";
                        fileStringReflect  += std::to_string(((int)port)) + "_reflect_capture.txt";
                        fileStringTransmit += std::to_string(((int)paired_port)) + "_transmission_capture.txt";
                    }
                    else
                    {
                        fileStringIncident += std::to_string(((int)paired_port)) + "_incident_capture.txt";
                        fileStringReflect  += std::to_string(((int)paired_port)) + "_reflect_capture.txt";
                        fileStringTransmit += std::to_string(((int)port)) + "_transmission_capture.txt";                        
                    }
                     
                    StringS fileIncident = (StringS)fileStringIncident.c_str();
                    StringS fileReflect  = (StringS)fileStringReflect.c_str();
                    StringS fileTransmit = (StringS)fileStringTransmit.c_str();
                    
                    IntS fileI = IO.Open(fileIncident, "w");
                    for(int n = 0; n < digN/2; ++n)  
                    {                      
                        IO.Print(fileI, "%f \t %f \n", (FloatS)*(incidentData + n*2), (FloatS)*(incidentData + n*2+1));
                    }
                    IO.Close(fileI);
                    
                    IntS fileR = IO.Open(fileReflect, "w");
                    for(int n = 0; n < digN/2; ++n)
                    {                       
                        IO.Print(fileR, "%f \t %f \n", (FloatS)*(reflectedData + n*2), (FloatS)*(reflectedData + n*2+1));
                    }
                    IO.Close(fileR);
                    
                    IntS fileT = IO.Open(fileTransmit, "w");
                    for(int n = 0; n < digN/2; ++n)               
                    {         
                        IO.Print(fileT, "%f \t %f \n", (FloatS)*(transmissionData + n*2), (FloatS)*(transmissionData + n*2+1));
                    }
                    IO.Close(fileT);
                    
                    //std::cout << "wrote files: \n" << fileStringIncident << "\n" << fileStringReflect << "\n" << fileStringTransmit << std::endl;
                    
#endif                    
		  double incidentSum[2] = {0.0, 0.0};
		  double transmissionSum[2] = {0.0, 0.0};
		  double reflectedSum[2] = {0.0, 0.0};
		  //sum all individul raw measurements
		  for(int n = 0; n < digN/2; ++n)
		    {
		      incidentSum[0] += *incidentData++;
		      transmissionSum[0] += *transmissionData++;
		      reflectedSum[0] += *reflectedData++;

		      incidentSum[1] += *incidentData++ * -1.0;
		      transmissionSum[1] += *transmissionData++ * -1.0;
		      reflectedSum[1] += *reflectedData++ * -1.0;
		    }
		  //calcualte ratios, add to ratio avg sum
		  if(direction == 0)
		    {
		      S11RatioLoopAvg += *((std::complex<double> *)reflectedSum) / *((std::complex<double> *)incidentSum);
		      S21RatioLoopAvg += *((std::complex<double> *)transmissionSum) / *((std::complex<double> *)incidentSum);
		    }
		  else
		    {
		      S22RatioLoopAvg += *((std::complex<double> *)reflectedSum) / *((std::complex<double> *)incidentSum);
		      S12RatioLoopAvg += *((std::complex<double> *)transmissionSum) / *((std::complex<double> *)incidentSum);
		    }
		  
		} //for ( int loopIndex                              
	      
	    } // for direction
            
	  // Average the complex ratios over the number of ratio loops
                
	  S11meas[j] = S11RatioLoopAvg / (double)numRatioLoops;
	  S21meas[j] = S21RatioLoopAvg / (double)numRatioLoops;    
	  S22meas[j] = S22RatioLoopAvg / (double)numRatioLoops;
	  S12meas[j] = S12RatioLoopAvg / (double)numRatioLoops;
	} // for( int j = 0; j < frequencies; j++ )						
        
        if(min_samples)
        {
            delete[] raw_ptr1;
            delete[] raw_ptr2;
        }
        
      // perform calibration if applicable
      std::complex<double> S11act[frequencies], S21act[frequencies], S22act[frequencies], S12act[frequencies];
      if (PRS->VectorMeasureReadData()->_data_mode == RF_DATA_CALIBRATED)
	{
	  std::complex<double> e00;
	  std::complex<double> e11;
	  std::complex<double> e10e01;
	  std::complex<double> e10e32;
	  std::complex<double> e30;
	  std::complex<double> e22;
	  std::complex<double> e33;
	  std::complex<double> e22r;
	  std::complex<double> e23e32;
	  std::complex<double> e11r;
	  std::complex<double> e23e01;
	  std::complex<double> e03;
	  // loop all frequencies
	  for (int frequency = 0; frequency < frequencies; frequency++)
	    {												
	      RF_RCV_PATH path1;
	      RF_RCV_PATH path2;
                
	      double freq = PRS->VectorMeasureReadData()->_frequencies[frequency];
          
          double overlay_rf_gain_nominal1 = 0.0, overlay_rf_gain_nominal2 = 0.0;
          if (insertionLookup)
          {
            overlay_rf_gain_nominal1 = insertionLookup->getInsertionLoss(resource, freq) * -1;
                            
            overlay_rf_gain_nominal2 = insertionLookup->getInsertionLoss(resource2, freq) * -1;
          } 
          
	      //if path is locked get it from cache (this should only be used by verify), otherwise calculate it based on freq and level
	      if(REDDRAGONPathMode->GetCache(instance) == RF_PATH_LOCKED || REDDRAGONPathMode->GetCache(instance2) == RF_PATH_LOCKED)
                {
		  path1 = REDDRAGONReceivePath->GetCache(instance);
		  path2 = REDDRAGONReceivePath->GetCache(instance2);
                    
		  //make sure we only use path 6 and 7 for keys
		  if(path1 == RF_RCV_PATH_8)
		    path1 = RF_RCV_PATH_6;
		  else if(path1 == RF_RCV_PATH_9)
		    path1 = RF_RCV_PATH_7;
		  //path2
		  if(path2 == RF_RCV_PATH_8)
		    path2 = RF_RCV_PATH_6;
		  else if(path2 == RF_RCV_PATH_9)
		    path2 = RF_RCV_PATH_7;       
                }
	      else
                {
		  float level1 = REDDRAGONMeasureLevel->GetCache(instance);                    
		  path1 = REDDRAGON_DATA::GetMeasurePath(RF_INCIDENT, freq, true, level1 + overlay_rf_gain_nominal1, false, RF_PERFORMANCE_HIGH_LINEARITY);
                    
		  //port 2 is output so we add dut gain to it
          float level2 = REDDRAGONMeasureLevel->GetCache(instance2);                   
		  path2 = REDDRAGON_DATA::GetMeasurePath(RF_INCIDENT, freq, true, level2 + overlay_rf_gain_nominal2, false, RF_PERFORMANCE_HIGH_LINEARITY);
                    }
                                        

				
	      double* one_port_terms1 = REDDRAGONReadCalFactors->Get(REDDRAGON_VECTOR_ONE_PORT_ERROR_TERM, port, path1, 0, 0, 0, 0, 0, 0, freq, false, NULL, true, NULL, resource);
	      if (one_port_terms1)
		{
		  // debug
		  if (REDDRAGONDebugActive)
		    REDDRAGON_DEBUG(RF_DEBUG_INFO, "(%d,%d,%d,%d,%f) e00=[%f][%f] e11=[%f][%f] e10e01=[%f][%f]\n", port, path1, 0, 0, freq,
				    one_port_terms1[0], one_port_terms1[1], one_port_terms1[2], one_port_terms1[3], one_port_terms1[4], one_port_terms1[5]);

		  // save error onePortTerms
		  e00 = *(std::complex<double> *)&(one_port_terms1[0]);
		  e11 = *(std::complex<double> *)&one_port_terms1[2];
		  e10e01 = *(std::complex<double> *)&one_port_terms1[4];
		}

	      // read cal factors for paired_port
	      double* one_port_terms2 = REDDRAGONReadCalFactors->Get(REDDRAGON_VECTOR_ONE_PORT_ERROR_TERM, paired_port, path2, 0, 0, 0, 0, 0, 0, freq, false, NULL, true, NULL, resource2);
	      if (one_port_terms2)
		{
		  // debug
		  if (REDDRAGONDebugActive)
		    REDDRAGON_DEBUG(RF_DEBUG_INFO, "(%d,%d,%d,%d,%f) e33=[%f][%f] e22r=[%f][%f] e23e32=[%f][%f]\n", paired_port, path2, 0, 0, freq,
				    one_port_terms2[0], one_port_terms2[1], one_port_terms2[2], one_port_terms2[3], one_port_terms2[4], one_port_terms2[5]);

		  // save error terms
		  e33 = *(std::complex<double> *)&one_port_terms2[0];
		  e22r = *(std::complex<double> *)&one_port_terms2[2];
		  e23e32 = *(std::complex<double> *)&one_port_terms2[4];
		}

	      // read two port cal factors
	      double* two_port_terms = REDDRAGONReadCalFactors->Get(REDDRAGON_VECTOR_TWO_PORT_ERROR_TERM, port, paired_port, path1, path2, 0, 0, 0, 0, freq, false, NULL, true, NULL, resource,resource2);
	      if (two_port_terms)
		{
		  // debug
		  if (REDDRAGONDebugActive)
		    REDDRAGON_DEBUG(RF_DEBUG_INFO, "(%d,%d,%d,%d,%f) e30=[%f][%f] e03=[%f][%f] e22=[%f][%f] e10e32=[%f][%f] e11r=[%f][%f] e23e01=[%f][%f]\n", port, paired_port, path1, path2,
				    freq, two_port_terms[0], two_port_terms[1], two_port_terms[2], two_port_terms[3], two_port_terms[4], two_port_terms[5], two_port_terms[6],
				    two_port_terms[7], two_port_terms[8], two_port_terms[9], two_port_terms[10], two_port_terms[11]);
		  // save error terms
		  e30 = *(std::complex<double> *)&two_port_terms[0];
		  e03 = *(std::complex<double> *)&two_port_terms[2];
		  e22 = *(std::complex<double> *)&two_port_terms[4];
		  e10e32 = *(std::complex<double> *)&two_port_terms[6];
		  e11r = *(std::complex<double> *)&two_port_terms[8];
		  e23e01 = *(std::complex<double> *)&two_port_terms[10];
		}

       			
	      // calculate actual S-parameters
	      std::complex<double> s11 = (S11meas[frequency] - e00) / e10e01;   // (S11m - e00) / e10e01
	      std::complex<double> s22 = (S22meas[frequency] - e33) / e23e32;   // (S22m - e33) / e23e32
	      std::complex<double> s21 = (S21meas[frequency] - e30) / e10e32;   // (S21m - e30) / e10e32
	      std::complex<double> s12 = (S12meas[frequency] - e03) / e23e01;   // (S12m - e03) / e23e01

	      // Calculate Denominator
	      std::complex<double> td1 = 1.0 + (s11 * e11);            // 1 + e11 * (S11m - e00) / e10e01
	      std::complex<double> td2 = 1.0 + (s22 * e22r);           // 1 + e22r * (S22m - e33) / e23e32
	      std::complex<double> td3 = e22 * e11r;                     // e22 * e11r
	      td3 = td3 * s12;                                           // e22 * e11r * (S12m-e03) / e23e01
	      td3 = td3 * s21;                                           // e22 * e11r * (S12m-e03) / e23e01 * (S21m - e30) / e10e32
	      std::complex<double> den = (td1 * td2) - td3;            // [1 + e11 * (S11m - e00) / e10e01] * [1 + e22r * (S22m - e33) / e23e32] - e22 * e11r * (S21m - e30) / e10e32 * (S12m - e03) / e23e01

	      // Calculate S11act
	      std::complex<double> t1 = s11 * td2;                           // (S11m - e00) / e10e01 * (1 + e22r * (S22m - e33) / e23e32)
	      std::complex<double> t2 = e22 * s21;                           // e22 * (S21m - e30) / e10e32
	      t2 = t2 * s12;                                             // e22 * (S21m - e30) / e10e32 * (S12m - e03) / e23e01
	      S11act[frequency] = (t1 - t2) / den;                              // ((S11m - e00) / e10e01 * (1 + e22r * (S22m - e33) / e23e32) - e22 * (S21m - e30) / e10e32 * (S12m - e03) / e23e01) / den
	      
	      // Calculate S21act
	      S21act[frequency] = 1.0 + ((e22r - e22) * s22);           // 1 + (e22r - e22) * (S22m-e33) / e23e32)
	      S21act[frequency] = S21act[frequency] * s21;                             // (1 + (e22r - e22) * (S22m-e33) / e23e32)) * (S21m - e30) / e10e32
	      S21act[frequency] = S21act[frequency] / den;                                   // ((1 + (e22r - e22) * (S22m-e33) / e23e32)) * (S21m - e30) / e10e32) / den

	      // Calculate S22act
	      t1 = s22 * td1;                                            // (S22m - e33) / e23e32 * (1 + e11 * (S11m - e00) / e10e01)
	      t2 = e11r * s21;                                           // e11r * (S21m - e30) / e10e32
	      t2 = t2 * s12;                                             // e11r * (S21m - e30) / e10e32 * (S12m - e03) / e23e01
	      S22act[frequency] = (t1 - t2)  / den;                              // ((S22m - e33) / e23e32 * (1 + e11 * (S11m - e00) / e10e01) - e11r * (S21m - e30) / e10e32 * (S12m - e03) / e23e01) / den

	      // Calculate S12act
	      S12act[frequency] = 1.0 + ((e11 - e11r) * s11);           // 1 + (e11 - e11r) * (S11m - e00) / e10e01
	      S12act[frequency] = S12act[frequency] * s12;                             // (1 + (e11 - e11r) * (S11m - e00) / e10e01) * (S12m - e03) / e23e01
	      S12act[frequency] = S12act[frequency] / den;                                   // ((1 + (e11 - e11r) * (S11m - e00) / e10e01) * (S12m - e03) / e23e01) / den
	    } // for (int frequency = 0; frequency < frequencies; frequency++)
	} // if (PRS->VectorMeasureReadData()->_data_mode == RF_DATA_CALIBRATED)
	
#if 0             
//use this to save raw text dump files of each individual capture       
                    
                    
                      
                    bool raw = PRS->VectorMeasureReadData()->_data_mode == RF_DATA_RAW;
                    
                    string folder = "/tmp/REDDRAGONReadVector2PortRawDump";
                    if(!opendir(folder.c_str()))
                        mkdir(folder.c_str(), (S_IRWXO | S_IRWXG | S_IRWXU));
                        
                    string port_pair = std::to_string(((int)port)) + "_" + std::to_string(((int)paired_port));
                    folder += "/pair_" + port_pair;
                    
                    if(!opendir(folder.c_str()))
                        mkdir(folder.c_str(), (S_IRWXO | S_IRWXG | S_IRWXU));
                        
                    folder += "/s2ps";
                    
                    if(!opendir(folder.c_str()))
                        mkdir(folder.c_str(), (S_IRWXO | S_IRWXG | S_IRWXU));
                        
                    folder += "/";
                    
                    string msrRange = "";
                    
                    if(REDDRAGONPathMode->GetCache(instance) == RF_PATH_LOCKED || REDDRAGONPathMode->GetCache(instance2) == RF_PATH_LOCKED)
                    {
                        RF_RCV_PATH path1 = REDDRAGONReceivePath->GetCache(instance);
                        RF_RCV_PATH path2 = REDDRAGONReceivePath->GetCache(instance2);
                        
                        //make sure we only use path 6 and 7 for keys
                        if(path1 == RF_RCV_PATH_8)
                            path1 = RF_RCV_PATH_6;
                        else if(path1 == RF_RCV_PATH_9)
                            path1 = RF_RCV_PATH_7;
                        //path2
                        if(path2 == RF_RCV_PATH_8)
                            path2 = RF_RCV_PATH_6;
                        else if(path2 == RF_RCV_PATH_9)
                            path2 = RF_RCV_PATH_7;
                            
                        if(path1 == RF_RCV_PATH_7 && path2 == RF_RCV_PATH_7) msrRange += "_msrRange_1";
                        else if(path1 == RF_RCV_PATH_7 && path2 == RF_RCV_PATH_6) msrRange += "_msrRange_2";
                        else if(path1 == RF_RCV_PATH_6 && path2 == RF_RCV_PATH_7) msrRange += "_msrRange_3";
                        else msrRange += "_msrRange_4";  
                    }
                    
                    if(raw) folder += "s2p_raw_" + RF.GetAutoCalLoadBoardConnectionMode(port1)[0];
                    else folder += "s2p_calibrated_" + RF.GetAutoCalLoadBoardConnectionMode(port1)[0];
                    
                    folder += msrRange + ".s2p";
                             
                    StringS fileString = (StringS)folder.c_str();   
                    IntS file = IO.Open(fileString, "w");
                    IO.Print(file, "# Hz S  RI   R 50\n");
                    
                    for (int i = 0; i < (frequencies * 2); i += 2)
                    {
                        if(raw)
                            IO.Print(file, "%f %f %f %f %f %f %f %f %f\n", (FloatS)PRS->VectorMeasureReadData()->_frequencies[i/2], (FloatS)S11meas[i], (FloatS)S11meas[i+1], 
                            (FloatS)S21meas[i], (FloatS)S21meas[i+1], (FloatS)S12meas[i], (FloatS)S12meas[i+1], (FloatS)S22meas[i], (FloatS)S22meas[i+1]);
                        else
                            IO.Print(file, "%f %f %f %f %f %f %f %f %f\n", (FloatS)PRS->VectorMeasureReadData()->_frequencies[i/2], (FloatS)S11act[i], (FloatS)S11act[i+1], 
                            (FloatS)S21act[i], (FloatS)S21act[i+1], (FloatS)S12act[i], (FloatS)S12act[i+1], (FloatS)S22act[i], (FloatS)S22act[i+1]);
#if 0             
//use this to save raw text dump files of each individual capture       
                    
                    
                      
                    bool raw = PRS->VectorMeasureReadData()->_data_mode == RF_DATA_RAW;
                    
                    string folder = "/tmp/REDDRAGONReadVector2PortRawDump";
                    if(!opendir(folder.c_str()))
                        mkdir(folder.c_str(), (S_IRWXO | S_IRWXG | S_IRWXU));
                        
                    string port_pair = std::to_string(((int)port)) + "_" + std::to_string(((int)paired_port));
                    folder += "/pair_" + port_pair;
                    
                    if(!opendir(folder.c_str()))
                        mkdir(folder.c_str(), (S_IRWXO | S_IRWXG | S_IRWXU));
                        
                    folder += "/s2ps";
                    
                    if(!opendir(folder.c_str()))
                        mkdir(folder.c_str(), (S_IRWXO | S_IRWXG | S_IRWXU));
                        
                    folder += "/";
                    
                    string msrRange = "";
                    
                    if(REDDRAGONPathMode->GetCache(instance) == RF_PATH_LOCKED ||REDDRAGONPathMode->GetCache(instance2) == RF_PATH_LOCKED)
                    {
                        RF_RCV_PATH path1 = REDDRAGONReceivePath->GetCache(instance);
                        RF_RCV_PATH path2 = REDDRAGONReceivePath->GetCache(instance2);
                        
                        //make sure we only use path 6 and 7 for keys
                        if(path1 == RF_RCV_PATH_8)
                            path1 = RF_RCV_PATH_6;
                        else if(path1 == RF_RCV_PATH_9)
                            path1 = RF_RCV_PATH_7;
                        //path2
                        if(path2 == RF_RCV_PATH_8)
                            path2 = RF_RCV_PATH_6;
                        else if(path2 == RF_RCV_PATH_9)
                            path2 = RF_RCV_PATH_7;
                            
                        if(path1 == RF_RCV_PATH_7 && path2 == RF_RCV_PATH_7) msrRange += "_msrRange_1";
                        else if(path1 == RF_RCV_PATH_7 && path2 == RF_RCV_PATH_6) msrRange += "_msrRange_2";
                        else if(path1 == RF_RCV_PATH_6 && path2 == RF_RCV_PATH_7) msrRange += "_msrRange_3";
                        else msrRange += "_msrRange_4";  
                    }
                    
                    if(raw) folder += "s2p_raw_" + RF.GetAutoCalLoadBoardConnectionMode(port1)[0];
                    else folder += "s2p_calibrated_" + RF.GetAutoCalLoadBoardConnectionMode(port1)[0];
                    
                    folder += msrRange + ".s2p";
                             
                    StringS fileString = (StringS)folder.c_str();   
                    IntS file = IO.Open(fileString, "w");
                    IO.Print(file, "# Hz S  RI   R 50\n");
                    
                    for (int i = 0; i < (frequencies * 2); i += 2)
                    {
                        if(raw)
                            IO.Print(file, "%f %f %f %f %f %f %f %f %f\n", (FloatS)PRS->VectorMeasureReadData()->_frequencies[i/2], (FloatS)S11meas[i], (FloatS)S11meas[i+1], 
                            (FloatS)S21meas[i], (FloatS)S21meas[i+1], (FloatS)S12meas[i], (FloatS)S12meas[i+1], (FloatS)S22meas[i], (FloatS)S22meas[i+1]);
                        else
                            IO.Print(file, "%f %f %f %f %f %f %f %f %f\n", (FloatS)PRS->VectorMeasureReadData()->_frequencies[i/2], (FloatS)S11act[i], (FloatS)S11act[i+1], 
                            (FloatS)S21act[i], (FloatS)S21act[i+1], (FloatS)S12act[i], (FloatS)S12act[i+1], (FloatS)S22act[i], (FloatS)S22act[i+1]);
                    }    
                    
                    IO.Close(file);       
                    
                    
#endif                    

		
                    }    
                    
                    IO.Close(file);       
                    
                    
#endif              
        
  // calculate and store results
  
      double* p_data = RFS::MATH::S1DRef(value[site][pin_index]);
      std::vector<RFS::SimpleMatrix> results;
        results.reserve(frequencies);

        if (PRS->VectorMeasureReadData()->_data_mode == RF_DATA_RAW)
        {
            for (int index = 0; index < frequencies; ++index)
            {
                // putting s21 before s12 to match unison return format
                auto s2p = RFS::SimpleMatrix();
                s2p[0] = S11meas[index];
                s2p[1] = S21meas[index];
                s2p[2] = S12meas[index];
                s2p[3] = S22meas[index];

                results.push_back(s2p);
            }
        }
        else 
        {
            for (int index = 0; index < frequencies; ++index)
            {
                // putting s21 before s12 to match unison return format
                auto s2p = RFS::SimpleMatrix();
                s2p[0] = S11act[index];
                s2p[1] = S21act[index];
                s2p[2] = S12act[index];
                s2p[3] = S22act[index];

                results.push_back(s2p);
            }

            if(uCal)
            {
                for(int index = 0; index < frequencies; ++index)
                {
                    //LTXC::Cosmos::CpuTickTime time0;
                    double freq = PRS->VectorMeasureReadData()->_frequencies[index];

                    // get S terms from s2p user cal file
                    FloatS1D s11p1 = uCal->GetRIPair(port, freq, RF_S11);
                    FloatS1D s21p1 = uCal->GetRIPair(port, freq, RF_S21);
                    FloatS1D s12p1 = uCal->GetRIPair(port, freq, RF_S12);
                    FloatS1D s22p1 = uCal->GetRIPair(port, freq, RF_S22);
                    
                    FloatS1D s11p2 = uCal->GetRIPair(paired_port, freq, RF_S11);
                    FloatS1D s21p2 = uCal->GetRIPair(paired_port, freq, RF_S21);
                    FloatS1D s12p2 = uCal->GetRIPair(paired_port, freq, RF_S12);
                    FloatS1D s22p2 = uCal->GetRIPair(paired_port, freq, RF_S22);

                    //LTXC::Cosmos::CpuTickTime time1;

                    auto port1_s2p = RFS::SimpleMatrix();
                    port1_s2p[0] = { s11p1[0], s11p1[1] };
                    port1_s2p[1] = { s12p1[0], s12p1[1] };
                    port1_s2p[2] = { s21p1[0], s21p1[1] };
                    port1_s2p[3] = { s22p1[0], s22p1[1] };

                    auto port2_s2p = RFS::SimpleMatrix();
                    port2_s2p[0] = { s22p2[0], s22p2[1] };
                    port2_s2p[1] = { s21p2[0], s21p2[1] };
                    port2_s2p[2] = { s12p2[0], s12p2[1] };
                    port2_s2p[3] = { s11p2[0], s11p2[1] };

                    // Watch out!! S21 and S12 are swapped in results
                    // Switching to matrix row format for calculations
                    auto fullPath = RFS::SimpleMatrix();
                    fullPath[0] = results[index][0];
                    fullPath[1] = results[index][2];
                    fullPath[2] = results[index][1];
                    fullPath[3] = results[index][3];

                    //LTXC::Cosmos::CpuTickTime time2;

                    auto resultMatrixFromUcal = RFS::MATH::deembedS2p(port1_s2p, fullPath, port2_s2p);

                    results[index][0] = resultMatrixFromUcal[0];
                    results[index][1] = resultMatrixFromUcal[2];
                    results[index][2] = resultMatrixFromUcal[1];
                    results[index][3] = resultMatrixFromUcal[3];

                    //LTXC::Cosmos::CpuTickTime timeEnd;

                }
                
            }
        }

        
        
        
        for (auto &frequencySParams : results)
        {

            for(auto &sparam : frequencySParams)
            {
                // get each pair
                double r = std::real(sparam);
                double i = std::imag(sparam);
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

                    default: break;
                }//switch
            }

		}// for frequency  
    }// for i_pin
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_READ_TEMPERATURE::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_READ_TEMPERATURE::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{    
    if (REDDRAGONDebugActive)
        REDDRAGON_DEBUG("UTL_REDDRAGON_PR_READ_TEMPERATURE::Read()");
       
    UTL_RF_TEMPERATURE_READ_STRUCT& st = (UTL_RF_TEMPERATURE_READ_STRUCT&)value;
    
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());  
    RFSystem::BrickClockContext activateSBC(hwc, *REDDRAGONHW); // Enable SBC clock, disables upon destruction
    // gen temp 
    StringS cmd(":DIAG:MEAS:POIN? 'D_TEMP_RFB'");
    std::string command = (const char*)cmd;   
	utl_IPinMLIter i_pin;
	// loop pin sites
	for (i_pin = pins.Begin(); !i_pin.End(); ++i_pin)
	{
        SITE site = (*i_pin).GetSite();
        double temp = ABSOLUTE_ZERO_TEMPERATURE;
		// get pin info		                
        RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();  
        RF_BRICK brick = REDDRAGON_BRICK_PORT(port);              
        REDDRAGON_PORT_MODULE *pM(REDDRAGONHW->GetPortModule(port));
            
        // read temp based on location requested
        switch (st.Location[site]) 
        {
            case 0: 
                // port src A input (there is no TEMP DET near PA)
                temp = (pM ? pM->readMonitor(hwc, RF_PORT_TEMP_1) : temp); 
                break;
            case 1: 
                // port src B input 
                temp = (pM ? pM->readMonitor(hwc, RF_PORT_TEMP_2) : temp); 
                break;
            case 2: 
            {   // src MUX A 
                REDDRAGON_MUX_MODULE *muxM(REDDRAGONHW->GetMuxModule(brick, RF_MODULE_1));            
                temp = (muxM ? muxM->readMonitor(hwc, RF_MUX_TEMP_1) : temp);
                break;
            }
            case 3: 
            {   // src MUX B 
                REDDRAGON_MUX_MODULE *muxM(REDDRAGONHW->GetMuxModule(brick, RF_MODULE_2));            
                temp = (muxM ? muxM->readMonitor(hwc, RF_MUX_TEMP_1) : temp);
                if (!muxM)
                     UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Source Mux B not found in setup.");
                   
                break;
            }            
            case 4: 
                // port LO input amp
                temp = (pM ? pM->readMonitor(hwc, RF_PORT_TEMP_4) : temp); 
                break;
            case 5: 
                // port IF amp out 
                temp = (pM ? pM->readMonitor(hwc, RF_PORT_TEMP_5) : temp); 
                break;                 
            case 6:
            {   // src gen tone 1 
                RF_GENERATOR gen1 = REDDRAGONSM->GetGenerator(port, RF_TONE_1);
                auto gen = REDDRAGONHW->GetGenerator(gen1);
                RFS::GENERATOR *genTone1(gen ? gen->rfsGen() : nullptr);
                if (!genTone1)
                {
                    UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Tone 1 generator not found in setup.");
                    break;
                }
                genTone1->SendCommand(command);
                StringS genResponse = genTone1->ReadResponse().c_str();
                if (genResponse != "")
                    temp = (FloatS)genResponse;
                break;
            }
            case 7:
            {   // src gen tone 2
                RF_GENERATOR gen2 = REDDRAGONSM->GetGenerator(port, RF_TONE_2);
                auto gen = REDDRAGONHW->GetGenerator(gen2);
                RFS::GENERATOR *genTone2(gen ? gen->rfsGen() : nullptr);
                if (!genTone2)
                { 
                    UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Tone 2 generator not found in setup.");
                    break;
                }
                genTone2->SendCommand(command);
                StringS genResponse = genTone2->ReadResponse().c_str(); 
                if (genResponse != "")
                    temp = (FloatS)genResponse; 
                break;                                  
            }                  
            case 8:
            {   // LO gen
            	  auto loGenerator = REDDRAGONHW->GetLOGenerator();
                RFS::GENERATOR *genLO(loGenerator ? loGenerator->rfsGen() : nullptr);
                if (!genLO) 
                {
                    UTL_ReportError(UTL_ERR_GENERIC_WARNING, "LO generator not found in setup.");
                    break;
                }
                genLO->SendCommand(command);
                StringS genResponse = genLO->ReadResponse().c_str(); 
                if (genResponse != "")
                    temp = (FloatS)genResponse; 
                break;                           
            }            
            case 9: 
            {   // LO MUX 
                REDDRAGON_MUX_MODULE *muxM(REDDRAGONHW->GetMuxModule(brick, RF_MODULE_3));            
                temp = (muxM ? muxM->readMonitor(hwc, RF_MUX_TEMP_1) : temp);
                break;
            }
            default:
                // invalid location
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, "ReadTemperature unsupported location: " + st.Location[site].GetText(), UTL_VOID, site, "Property", GetName(), __FILE__, __LINE__);
                break;    
        } // end switch
                   
        // update temperature
        if (using_sim)
        {
            if (st.TemperatureSim == UTL_VOID)
                st.Temperature[site] = ABSOLUTE_ZERO_TEMPERATURE;
            else
                st.Temperature[site] = st.TemperatureSim[site];
        }
        else
            st.Temperature[site] = temp;  
     
    } //end for pins     
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_WAVEFORM_LOAD::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_WAVEFORM_LOAD::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
   /*
  if (REDDRAGONDebugActive) 
    REDDRAGON_DEBUG("UTL_REDDRAGON_PR_WAVEFORM_LOAD::Read()");

	UTL_RF_WAVEFORM_LOAD_STRUCT& st = (UTL_RF_WAVEFORM_LOAD_STRUCT&)value;
  FloatM sampleRate = st.WaveI->GetSampleRate();
  UnsignedM numSamples = st.WaveI->GetPoints();
  RF_MODULATION_MODE modulationMode = RF_MODULATION_I_Q;
  PinML awgPinML = REDDRAGONSM->GetAWGPins(modulationMode, RF_TONE_1); 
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
    int port =   (*pinIter).GetBoardChannel();
    if (!(REDDRAGONNominalCalFactor->GetCache()))
    {
      st.DataICal = st.DataI;
      st.DataQCal = st.DataQ;
      int inst =   (*pinIter).GetInstance();
      double rfFreq = REDDRAGONFrequencyTone1->GetCache(inst);
      double modCalFactors[600] = {0, 0, 0, 1, 1, 0, 101e6, 0, 0, 1, 1, 0, -100};
if (!(REDDRAGONNominalCalFactor->GetCache()))
{
     int awgFilterIndex = 3;
     double *ptr= REDDRAGONReadCalFactors->Get(REDDRAGON_AWG_MODULATION, port, awgFilterIndex, 0, 0, 0, 0,0,0, rfFreq);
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

//      if (REDDRAGONDebugActive) 
//      {
//	std::cout<<"UTL_REDDRAGON_PR_WAVEFORM_LOAD. Calibrated WaveForm I Offset: "<< UTL::MATH.Average(st.DataICal[SITE_1]) <<std::endl; 
//	std::cout<<"UTL_REDDRAGON_PR_WAVEFORM_LOAD. Calibrated WaveForm Q Offset: " << UTL::MATH.Average(st.DataQCal[SITE_1]) <<std::endl; 
//	std::cout<<"UTL_REDDRAGON_PR_WAVEFORM_LOAD. Calibrated WaveForm I max-min: " << UTL::MATH.Max(st.DataICal[SITE_1]) - UTL::MATH.Min(st.DataICal[SITE_1])  <<std::endl; 
//	std::cout<<"UTL_REDDRAGON_PR_WAVEFORM_LOAD. Calibrated WaveForm Q max-min: " << UTL::MATH.Max(st.DataQCal[SITE_1]) - UTL::MATH.Min(st.DataQCal[SITE_1])  <<std::endl; 
//      } 


//}
 // }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_SWEPT_1PORT_MEASURE_READ::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_SWEPT_1PORT_MEASURE_READ::Read(utl_IPinML const &pins, FloatM2D &value)
{
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG("UTL_REDDRAGON_PR_SWEPT_1PORT_MEASURE_READ::Read()");

    unsigned short num_pins = pins.GetNumPins();

    // get internal digitizer pins
    PinML dig_pins = REDDRAGONSM->GetDIGPins();
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO,"Reading from %d Dig pins. First pin name: %s\n", dig_pins.GetNumPins(), (const char *)dig_pins[0].GetName());
    //utl_IPinML dig_ipins = UTL_GetInternalPinML(dig_pins);
    
    // wait for capture to finish
    BoolM1D timeout(dig_pins.GetNumPins());
    REDDRAGONDSPPM->GetProperty(UTL_DSP_PR_WAIT, dig_pins, timeout);
    if (timeout.AnyEqual(true)) {
        if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "*** Error: Timeout reading Dig Data\n");
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Capture not started or not done yet", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
        return;
    }
    
    static RFSystem::OverlayInsertionLossLookup *insertionLookup(RFSystem::OverlayInsertionLossLookup::getLookup(REDDRAGON_DRIVER::GetRDDriver()->HWTypeREDDRAGON));
    
  //  const REDDRAGON_SWEPT_MEASURE_COMMON_SETTING& sweptCommon = REDDRAGON_DATA::GetSweptMeasureCommonData();
    
    // temporary storage
    UTL_DSP_WAVEFORM* waveform[num_pins];
    for (unsigned short pin_index = 0; pin_index < num_pins; pin_index++)
        waveform[pin_index] = NULL;
    bool ddc[num_pins];
    unsigned long samples[num_pins];
    unsigned long loops[num_pins];

    // loop pins
    for (utl_IPinMLIter i_pin = pins.Begin(); !i_pin.End(); ++i_pin) 
    {
        
        // get # frequencies
        int numFreqs = REDDRAGONSweptMeasureReadData->m_frequencies.GetSize();
        
        // get port #
        RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
        int instance = (*i_pin).GetInstance();
        SITE site = (*i_pin).GetSite();
        int pin_index = (*i_pin).GetPinIndex();
        int resource = (*i_pin).GetResource();  
   
        // temporary storage
        //PinM dig_pin = dig_pins[pin_index];
        //UTL_DSP_WAVEFORM* waveform = NULL;
        //bool bcomplex;
        //unsigned long samples;
        // unsigned long loops;

        if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "   Number of frequencies is %d\n", numFreqs);
        
        unsigned long oneSweepSize;
        
        // get info for each pin (no sites)
        if (!waveform[pin_index]) 
        {
            // get waveform
            StringS wave = "__REDDRAGON_" + dig_pins[pin_index].GetName();
            waveform[pin_index] = dynamic_cast<UTL_DSP_WAVEFORM*>(REDDRAGONWM->FindWaveform(wave));
            if (!waveform[pin_index]) 
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
                return;
            }
            
            // get data from cache
            samples[pin_index] = REDDRAGONSamples->GetCache(instance);
            ddc[pin_index] = REDDRAGONDownConversion->GetCache(instance);
            loops[pin_index] = REDDRAGONLoops->GetCache(instance); // this is the number of dig triggers
            
            if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "INDEX=%d WAVE=%s COMPLEX=%d SAMPLES=%ld, Loops %ld\n", pin_index, (const char*)wave, ddc[pin_index], samples[pin_index], loops[pin_index]);
            if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "IFFrequency=%f REDDRAGONSampleRate=%f loops=%d\n", REDDRAGONIFFrequency->GetCache(instance), REDDRAGONSampleRate->GetCache(instance));
            
            // read data from digitizer         
            unsigned long raw_size = samples[pin_index] * (ddc[pin_index] ? 2 : 1) * loops[pin_index];
            
            oneSweepSize = raw_size / REDDRAGONSweptMeasureReadData->numSweepsRequired;
            
            m_td_data.Resize(1, raw_size);
              
            if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\nRaw Data size: %u\nOne Sweep Size: %u\n", raw_size, oneSweepSize);
            
            REDDRAGONTimeDomainRead->ReadRaw(dig_pins[pin_index], waveform[pin_index], 0, raw_size, m_td_data);
        }
    
        // get pointer to time domain data
        double *td_data, *dummy;
        FloatS1DRef td_ref = m_td_data[site][0];
        td_ref.GetPointers(td_data, dummy);
    
        FloatS1D incident(numFreqs*2, 0.0);
        FloatS1D reflected(numFreqs*2, 0.0);
        
        //for debug- maps the frequency being measured at that specific index of the result data: 
        //freqKeeper[0] = 2GHz means the first value stored in result data is for freq 2GHz
        FloatS1D freqKeeper (numFreqs*2, 0.0);
        
        if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\nRaw Data start address: %f\n", td_data);
       
        int bin0Idx = 156;
        //int bin1Idx = 2;
        //int binM3Idx = 54;
    
        int higherFreqBin = 156;
        int lowerFreqBin = 160;
    
        //Start and Stop Index used to index raw data
        int startDex = 0;
        int stopDex = 0; 
         
        int stepCount = 0;      //variable that keeps track of current position in the raw data being read

        int storeIndex = 0;
        int sideStoreIndex = 0;
        int freqCount = 0;

        unsigned long sweepOffset;
        double centerFreq;
        
        // Iterate over center offset sweeps - if freq step is <250KHz, we must run multiple passes with an offset to get the data
        for (int sweepNum=0; sweepNum < REDDRAGONSweptMeasureReadData->numSweepsRequired; sweepNum++)
        {
            sweepOffset = REDDRAGONSweptMeasureReadData->FreqOffsets[sweepNum];
            storeIndex = 0;
    
            // loop center freq
            for( int bandIndex = 0; bandIndex < REDDRAGONSweptMeasureReadData->m_numCenterFreqs; ++bandIndex) 
            {
                centerFreq = REDDRAGONSweptMeasureReadData->m_centerFreqs[bandIndex] + sweepOffset;

                if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\n-------------------------------------------------\nReading  BandIndex %d, in %d steps (cf = %0.3fMHz)\n", bandIndex, REDDRAGONSweptMeasureReadData->m_bandStepCounts[bandIndex], centerFreq / 1e6);
                //loop number of measurements for that center freq
                for (int stepIndex = 0; stepIndex < REDDRAGONSweptMeasureReadData->m_bandStepCounts[bandIndex]; ++stepIndex) 
                {
                    
                    
                    //gets index of how far from center freq (each index is one SWG sweep step (250KHz)
                    int ddcIndex = REDDRAGONSweptMeasureReadData->m_bandStepData[bandIndex][stepIndex];
                    double swgFreqOffset = ddcIndex * SWEPT_FREQ_STEP_SIZE;
                    
                    //since we return the data in order of the list of user frequencies, the storeIndex in our resultArray
                    //is the same as the frequency index populated in data
                    storeIndex = REDDRAGONSweptMeasureReadData->m_freqIndex[bandIndex][stepIndex].first;
                    
                    //if storeIndex + sweep Offset would try to populate beyond size of result array,
                    //skip it (this happens when freqStep < 250KHz, the sweep loop might set an offset that goes beyond stopFreq
                    if ((storeIndex + sweepNum) * 2 >= numFreqs * 2)
                     {
                        if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\nAttempted to store freq: %.3fMHz - Skipping since it's beyond stopFreq", (centerFreq - swgFreqOffset)/1e6);
                        continue;
                     }
                    
                    
                    int ringing_loops = REDDRAGONSweptMeasureReadData->RINGING_LOOPS;
                    
                    FloatS1D complexFFTIncident;
                    FloatS1D complexFFTReflected;
                    
                    if (ddcIndex != REDDRAGONSweptMeasureReadData->RINGING_INDEX)
                    {
                        //offset with curSweep * oneSweepSize to grab data from the appropriate 250MHz sweep (only applicable when freqStep < 250Mhz)
                        startDex = (samples[pin_index]*2)*2*stepCount; //+ (oneSweepSize * curSweep); //samples * 2 (DDC) * 2 (incident and reflected set) * stepCount (cur position of array)
                        stopDex =  startDex+(samples[pin_index]*2)-1;
                        FloatS1D incidentData = td_ref.Slice(startDex, stopDex);
                        FloatS1D reflectedData = td_ref.Slice(startDex+(samples[pin_index]*2), stopDex+(samples[pin_index]*2));
                
                        complexFFTIncident = MATH.ComplexFFT(incidentData);
                        complexFFTReflected = MATH.ComplexFFT(reflectedData);
                    }
                    else //if ringing idex, we measure RINGING_LOOPS times and find the average of the values before calculating the FFT
                    {
                        FloatS1D avgIncident  (samples[pin_index]*2, 0);
                        FloatS1D avgReflected (samples[pin_index]*2, 0);
                        
                        for (int i = 0; i < ringing_loops; i++)
                        {
                            startDex = (samples[pin_index]*2)*2*stepCount; //+ (oneSweepSize * curSweep); //samples * 2 (DDC) * 2 (incident and reflected set) * stepCount (cur position of array)
                            stopDex =  startDex+(samples[pin_index]*2)-1;
                            FloatS1D incidentData = td_ref.Slice(startDex, stopDex);
                            FloatS1D reflectedData = td_ref.Slice(startDex+(samples[pin_index]*2), stopDex+(samples[pin_index]*2));
                    
                            avgIncident += incidentData;
                            avgReflected += reflectedData;
                            
                            //move the step and collect all 128-samples of data for the offending DDC index (RINGING_LOOPS number of 128 samples). Last 'i' loop does not need increment
                            //since the rest of the stepIndex loop will take care of it
                            if (i != ringing_loops - 1)
                            {
                                stepCount++;
                                stepIndex++;
                            }
                        }
                        
                        avgIncident /= ringing_loops;
                        avgReflected /= ringing_loops;

                        complexFFTIncident = MATH.ComplexFFT(avgIncident);
                        complexFFTReflected = MATH.ComplexFFT(avgReflected);
                    }
                    
    #if 0             
                    //use this to save raw text dump files of each individual capture       
                            
                    string folder = "/tmp/REDDRAGONReadSwept1PortRawDump";
                    if(!opendir(folder.c_str()))
                        mkdir(folder.c_str(), (S_IRWXO | S_IRWXG | S_IRWXU));
                    //else closedir((DIR*)folder.c_str());
                        
                    string portS = std::to_string(((int)port));
                    folder += "/port_" + portS;
                    
                    if(!opendir(folder.c_str()))
                        mkdir(folder.c_str(), (S_IRWXO | S_IRWXG | S_IRWXU));
                    //else closedir((DIR*)folder.c_str());
                    
                    //enable this to save under autocal connection mode sub directory
                    if(false)
                    {    
                        folder += "/" + RF.GetAutoCalLoadBoardConnectionMode(REDDRAGONSM->GetPins(RF_SETUP_MEASURE, 0))[0];
                      
                        if(!opendir(folder.c_str()))
                            mkdir(folder.c_str(), (S_IRWXO | S_IRWXG | S_IRWXU));
                        //else closedir((DIR*)folder.c_str());  
                    }
                    /*
                    string msrRange = "";
                    
                    if(REDDRAGONPathMode->GetCache(instance) == RF_PATH_LOCKED)
                    {
                        RF_RCV_PATH path1 = REDDRAGONReceivePath->GetCache(instance);
                        
                        //make sure we only use path 6 and 7 for keys
                        if(path1 == RF_RCV_PATH_8)
                            path1 = RF_RCV_PATH_6;
                        else if(path1 == RF_RCV_PATH_9)
                            path1 = RF_RCV_PATH_7;
                            
                        if(path1 == RF_RCV_PATH_7) msrRange += "/msrRange_1";
                        else msrRange += "/msrRange_2";         
                    }
                    
                    folder += msrRange;
                    */
                    if(!opendir(folder.c_str()))
                        mkdir(folder.c_str(), (S_IRWXO | S_IRWXG | S_IRWXU));
                    //else closedir((DIR*)folder.c_str());      
                      
                    if (ddcIndex == 0)   
                        folder += "/" + std::to_string(centerFreq/1e6) + "MHz";
                    else if (REDDRAGONSweptMeasureReadData->m_bandPosition[bandIndex][stepIndex] == SWEPT_BAND_DUAL)   
                        folder += "/" + std::to_string((centerFreq - swgFreqOffset)/1e6) + "_" + std::to_string((centerFreq + swgFreqOffset)/1e6) + "MHz_dual";
                    else if (REDDRAGONSweptMeasureReadData->m_bandPosition[bandIndex][stepIndex] == SWEPT_BAND_LEFT)
                        folder += "/" + std::to_string((centerFreq - swgFreqOffset)/1e6) + "MHz";
                    else 
                        folder += "/" + std::to_string((centerFreq + swgFreqOffset)/1e6) + "MHz";
                        
                                                                  
                    string fileStringIncident  = folder;
                    string fileStringReflect  = folder; 
                    
                    fileStringIncident += /*std::to_string(((int)port)) +*/ "_incident_capture.txt";
                    fileStringReflect += /*std::to_string(((int)port)) +*/ "_reflect_capture.txt";
                    
                     
                    StringS fileIncident = (StringS)fileStringIncident.c_str();
                    StringS fileReflect = (StringS)fileStringReflect.c_str();
                    
                    IntS fileI = IO.Open(fileIncident, "w");
                    for(int n = 0; n < incidentData.GetSize()/2; ++n)                        
                        IO.Print(fileI, "%f \t %f \n", (FloatS)incidentData[n*2], (FloatS)incidentData[n*2+1]);
                    IO.Close(fileI);
                    
                    IntS fileR = IO.Open(fileReflect, "w");
                    for(int n = 0; n < reflectedData.GetSize()/2; ++n)                        
                        IO.Print(fileR, "%f \t %f \n", (FloatS)reflectedData[n*2], (FloatS)reflectedData[n*2+1]);
                    IO.Close(fileR);
        
                    //enable this to save the complex FFT data as well
                    if(false)
                    {
                        fileStringIncident = folder;
                        fileStringReflect = folder;
        
                        fileStringIncident += std::to_string(((int)port)) + "_FFT_incident_capture.txt";
                        fileStringReflect += std::to_string(((int)port)) + "_FFT_reflect_capture.txt";
                        
                         
                        fileIncident = (StringS)fileStringIncident.c_str();
                        fileReflect = (StringS)fileStringReflect.c_str();
                        
                        fileI = IO.Open(fileIncident, "w");
                        for(int n = 0; n < complexFFTIncident.GetSize()/2; ++n)                        
                            IO.Print(fileI, "%f \t %f \n", (FloatS)complexFFTIncident[n*2], (FloatS)complexFFTIncident[n*2+1]);
                        IO.Close(fileI);
                        
                        fileR = IO.Open(fileReflect, "w");
                        for(int n = 0; n < complexFFTReflected.GetSize()/2; ++n)                        
                            IO.Print(fileR, "%f \t %f \n", (FloatS)complexFFTReflected[n*2], (FloatS)complexFFTReflected[n*2+1]);
                        IO.Close(fileR);
                    }
                    
                    //std::cout << "wrote files: \n" << fileStringIncident << "\n" << fileStringReflect << "\n" << fileStringTransmit << std::endl;
                    
    #endif 


                    if (ddcIndex == 0) 
                    { // center frequency is DC bin 0
                        if (REDDRAGONDebugActive) REDDRAGON_DEBUG
                        (
                            RF_DEBUG_INFO, "\nStoring Center freq (bandIndex %d, cf %0.3f MHz, ddcIndex %d, (sweep #%d) at %d/%d. Incident: %f/%f Reflected: %f/%f \n Start Index Inc: %d, End Index Inc: %d, Start Index Ref: %d, End Index Ref %d\n", 
                            bandIndex, centerFreq/1e6, ddcIndex, sweepNum, (storeIndex + sweepNum)*2, (storeIndex + sweepNum)*2+1, 
                            complexFFTIncident[bin0Idx],  complexFFTIncident[bin0Idx+1], 
                            complexFFTReflected[bin0Idx], complexFFTReflected[bin0Idx+1],
                            startDex, stopDex, startDex+(samples[pin_index]*2), stopDex+(samples[pin_index]*2)
                        );
                                                            
                        incident[(storeIndex + sweepNum)*2] = complexFFTIncident[bin0Idx];
                        incident[(storeIndex + sweepNum)*2+1] = complexFFTIncident[bin0Idx+1] * -1;
                        reflected[(storeIndex + sweepNum)*2] = complexFFTReflected[bin0Idx];
                        reflected[(storeIndex + sweepNum)*2+1] = complexFFTReflected[bin0Idx+1] * -1;
                        ++freqCount;
                        
                        if (REDDRAGONDebugActive)
                        {
                            freqKeeper[(storeIndex + sweepNum)*2] = centerFreq/1e6;
                            freqKeeper[(storeIndex + sweepNum)*2+1] = centerFreq/1e6;
                        }
                    }
                    else // freq is not center frequency
                    {
                        //if we want the result from both tones
                        if (REDDRAGONSweptMeasureReadData->m_bandPosition[bandIndex][stepIndex] == SWEPT_BAND_DUAL)
                        {
                            if (REDDRAGONDebugActive) REDDRAGON_DEBUG
                            (
                                RF_DEBUG_INFO, "\nStoring first dual (lower) side band freq=%0.3fMHz, cf %0.3f, ddcIndex %d, at %d/%d. Incident: %f/%f Reflected: %f/%f \n Start Index Inc: %d, End Index Inc: %d, Start Index Ref: %d, End Index Ref %d\n", 
                                (centerFreq - swgFreqOffset)/1e6, centerFreq/1e6, ddcIndex, (storeIndex + sweepNum)*2, (storeIndex + sweepNum)*2+1, 
                                complexFFTIncident[lowerFreqBin+1],  complexFFTIncident[lowerFreqBin], 
                                complexFFTReflected[lowerFreqBin+1], complexFFTReflected[lowerFreqBin],
                                startDex, stopDex, startDex+(samples[pin_index]*2), stopDex+(samples[pin_index]*2)
                            );
                                                                  
                            // store the lower side band data
                            incident[(storeIndex + sweepNum)*2]   = complexFFTIncident[lowerFreqBin+1];
                            incident[(storeIndex + sweepNum)*2+1] = complexFFTIncident[lowerFreqBin];
                            reflected[(storeIndex + sweepNum)*2]   = complexFFTReflected[lowerFreqBin+1];
                            reflected[(storeIndex + sweepNum)*2+1] = complexFFTReflected[lowerFreqBin];
                        
                            //TODO: Perform inversion?
            
                            if (REDDRAGONDebugActive)
                            {
                                freqKeeper[(storeIndex + sweepNum)*2] = (centerFreq - swgFreqOffset)/1e6;
                                freqKeeper[(storeIndex + sweepNum)*2+1] = (centerFreq - swgFreqOffset)/1e6;
                            }
                            
                            // index to store the other tone of the dual band (centerFreq + offSet from center tone)
                            sideStoreIndex = REDDRAGONSweptMeasureReadData->m_freqIndex[bandIndex][stepIndex].second; 
                
                            //cannot write if we're going beyond last frequency (for example, in a sweep within a single band, the first
                            //step of that cf will be the freqStart and freqStop, but with an center frequency offset it's no longer a dual
                            //tone since the right tone will be freqStop + offset, which goes beyond the range the user asked for)
                            if ((sideStoreIndex + sweepNum)*2 < numFreqs * 2)
                            {
                                if (REDDRAGONDebugActive) REDDRAGON_DEBUG
                                (
                                    RF_DEBUG_INFO, "Storing second dual (upper) side band freq=%0.3f, cf %0.3f MHz, ddcIndex %d, at %d/%d. Incident: %f/%f Reflected: %f/%f \n Start Index Inc: %d, End Index Inc: %d, Start Index Ref: %d, End Index Ref %d\n", 
                                    (centerFreq+swgFreqOffset)/1e6, centerFreq/1e6, ddcIndex, (sideStoreIndex + sweepNum)*2, (sideStoreIndex + sweepNum)*2+1,
                                    complexFFTIncident[higherFreqBin],  complexFFTIncident[higherFreqBin+1], 
                                    complexFFTReflected[higherFreqBin], complexFFTReflected[higherFreqBin+1],
                                    startDex, stopDex, startDex+(samples[pin_index]*2), stopDex+(samples[pin_index]*2)
                                    );
                                            
                                incident[(sideStoreIndex + sweepNum)*2]   = complexFFTIncident[higherFreqBin];
                                incident[(sideStoreIndex + sweepNum)*2+1] = complexFFTIncident[higherFreqBin+1];
                                reflected[(sideStoreIndex + sweepNum)*2]   = complexFFTReflected[higherFreqBin];
                                reflected[(sideStoreIndex + sweepNum)*2+1] = complexFFTReflected[higherFreqBin+1];

                                freqCount += 2;
                                
                                if (REDDRAGONDebugActive)
                                {
                                    freqKeeper[(sideStoreIndex + sweepNum)*2] = (centerFreq + swgFreqOffset)/1e6;
                                    freqKeeper[(sideStoreIndex + sweepNum)*2+1] = (centerFreq + swgFreqOffset)/1e6;
                                }
                            }           
                            else
                            {
                                if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Skipping storage of upper tone since this value will go beyond the user stop frequency. Freq Value: %0.3fMHz\n",
                                                            (centerFreq + swgFreqOffset) / 1e6);                                                               
                                freqCount++;                         
                            }
                        }           
                        else if (REDDRAGONSweptMeasureReadData->m_bandPosition[bandIndex][stepIndex] == SWEPT_BAND_LEFT)
                        {
                                if (REDDRAGONDebugActive) REDDRAGON_DEBUG
                                (
                                    RF_DEBUG_INFO, "\nStoring single lower side band freq %0.3f MHz(cf %0.3f MHz, ddcIndex %d) at %d/%d. Incident: %f/%f Reflected: %f/%f \n Start Index Inc: %d, End Index Inc: %d, Start Index Ref: %d, End Index Ref %d\n", 
                                    (centerFreq - swgFreqOffset)/1e6, centerFreq/1e6, ddcIndex, (storeIndex + sweepNum)*2, (storeIndex + sweepNum)*2+1,
                                    complexFFTIncident[lowerFreqBin+1],  complexFFTIncident[lowerFreqBin], 
                                    complexFFTReflected[lowerFreqBin+1], complexFFTReflected[lowerFreqBin],
                                    startDex, stopDex, startDex+(samples[pin_index]*2), stopDex+(samples[pin_index]*2)
                                );
                                                                    
                                incident[(storeIndex + sweepNum)*2]   = complexFFTIncident[lowerFreqBin+1];
                                incident[(storeIndex + sweepNum)*2+1] = complexFFTIncident[lowerFreqBin];
                                reflected[(storeIndex + sweepNum)*2]   = complexFFTReflected[lowerFreqBin+1];
                                reflected[(storeIndex + sweepNum)*2+1] = complexFFTReflected[lowerFreqBin];
                                ++freqCount;
                                
                                if (REDDRAGONDebugActive)
                                {
                                    freqKeeper[(storeIndex + sweepNum)*2] = (centerFreq - swgFreqOffset)/1e6;
                                    freqKeeper[(storeIndex + sweepNum)*2+1] = (centerFreq - swgFreqOffset)/1e6;
                                }
                         }
                         else // REDDRAGONSweptMeasureReadData->m_bandPosition == SWEPT_BAND_RIGHT, measure_freq_it > center freq
                         {
                         
                                if (REDDRAGONDebugActive) REDDRAGON_DEBUG
                                (
                                    RF_DEBUG_INFO, "\nStoring single upper side band freq %0.3f MHz (cf %0.3f MHz, ddcIndex %d) at %d/%d. Incident: %f/%f Reflected: %f/%f \n Start Index Inc: %d, End Index Inc: %d, Start Index Ref: %d, End Index Ref %d\n", 
                                    (centerFreq + swgFreqOffset)/1e6, centerFreq/1e6, ddcIndex, (storeIndex + sweepNum)*2, (storeIndex + sweepNum)*2+1, 
                                    complexFFTIncident[higherFreqBin],  complexFFTIncident[higherFreqBin+1], 
                                    complexFFTReflected[higherFreqBin], complexFFTReflected[higherFreqBin+1],
                                    startDex, stopDex, startDex+(samples[pin_index]*2), stopDex+(samples[pin_index]*2)
                                );
                                                                                                     
                                incident[(storeIndex + sweepNum)*2]   = complexFFTIncident[higherFreqBin];
                                incident[(storeIndex + sweepNum)*2+1] = complexFFTIncident[higherFreqBin+1];
                                reflected[(storeIndex + sweepNum)*2]   = complexFFTReflected[higherFreqBin];
                                reflected[(storeIndex + sweepNum)*2+1] = complexFFTReflected[higherFreqBin+1];
                                ++freqCount;
                                
                                if (REDDRAGONDebugActive)
                                {
                                    freqKeeper[(storeIndex + sweepNum)*2] = (centerFreq + swgFreqOffset)/1e6;
                                    freqKeeper[(storeIndex + sweepNum)*2+1] = (centerFreq + swgFreqOffset)/1e6;
                                }
                         }
        
                       
                    }
                    
                    //moves one step to the next piece of the raw digitizer data
                    stepCount++;
                    
                } //end stepIndex loop
                
            } //end bandIndex loop
        
        } // end loop sweep
    
        if (REDDRAGONDebugActive) 
        {
            REDDRAGON_DEBUG(RF_DEBUG_INFO, "------------------\nMeasured Freqs of values stored in final data:\n", freqCount);
            for (int i = 0; i < freqKeeper.GetSize(); i++)
                REDDRAGON_DEBUG(RF_DEBUG_INFO, "freq[%d] = %0.3fMHz\n", i, freqKeeper[i]);
        }
    
        if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Read data for %d frequencies \n", freqCount);
    
        // calculate raw measurement
        if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Reflected Array %d entries, Incident Array %d entries\n", reflected.GetSize(), incident.GetSize());
        
        /*if (REDDRAGONDebugActive)
        {
                    REDDRAGON_DEBUG(RF_DEBUG_INFO, "zero at index: %d\n", i);
        }*/
        FloatS1D raw = MATH.ComplexDivide(reflected, incident);
    
        //if raw result above tries to divide incident values of 0, it will return a raw S1D
        //value of size 0, which will cause a critical error in the raw-error math below
        //this typically happens in the simulator
        if (!raw.GetSize()) 
        {
            if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Warning *** Resizing raw to avoid critical error!!\n");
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
    
        RFUserCal* uCal = REDDRAGONSetUserCal->getUserCal();
    
        // read cal factors (if not raw results)
        if (REDDRAGONSweptMeasureReadData->m_data_mode == RF_DATA_CALIBRATED) 
        {
            // Iterate over center offset sweeps - if freq step is <250KHz, we must run multiple passes with an offset to get the data
            for (int sweepNum=0; sweepNum < REDDRAGONSweptMeasureReadData->numSweepsRequired; sweepNum++)
            {
                sweepOffset = REDDRAGONSweptMeasureReadData->FreqOffsets[sweepNum];
                // loop center freq
                for( int bandIndex = 0; bandIndex < REDDRAGONSweptMeasureReadData->m_numCenterFreqs; ++bandIndex) 
                {
                    double centerFreq = REDDRAGONSweptMeasureReadData->m_centerFreqs[bandIndex] + sweepOffset;
                    

                    
                    RF_RCV_PATH path;
                    
                    //if path is locked get it from cache (this should only be used by verify), otherwise calculate it based on freq and level
                    if(REDDRAGONPathMode->GetCache(instance) == RF_PATH_LOCKED)
                    {
                        path = REDDRAGONReceivePath->GetCache(instance);
                    }
                    else
                    {
                        float level = REDDRAGONMeasureLevel->GetCache(instance);
                        
                        // get overlay to path lookup just like in USER_MEASURE_SETUP
                        double overlay_rf_gain_nominal = 0.0;
                        if (insertionLookup)
                        {
                            // * -1 since its RF_INCIDENT
                            overlay_rf_gain_nominal = insertionLookup->getInsertionLoss(resource, centerFreq) * -1;
                        }
                        //path is based on only center freq for swept, since setmeasure is only called with the center freq                    
                        path = REDDRAGON_DATA::GetMeasurePath(RF_INCIDENT, centerFreq, true, level + overlay_rf_gain_nominal, false, RF_PERFORMANCE_HIGH_LINEARITY);
                    }

                    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\n-------------------------------------------------\nReading  BandIndex %d, in %d steps (cf = %0.3fMHz)\n", bandIndex, REDDRAGONSweptMeasureReadData->m_bandStepCounts[bandIndex], centerFreq / 1e6);
                    //loop number of measurements for that center freq
                    for (int stepIndex = 0; stepIndex < REDDRAGONSweptMeasureReadData->m_bandStepCounts[bandIndex]; ++stepIndex) 
                    {
                    
                        // RINGING- if it's a duplicate step (from performing multiple measurements to resolve the ringing in the 68.25MHz band)
                        // skip this, we already calculated the error for that freq
                        if (stepIndex > 0 && REDDRAGONSweptMeasureReadData->m_bandStepData[bandIndex][stepIndex - 1] == REDDRAGONSweptMeasureReadData->m_bandStepData[bandIndex][stepIndex])
                            continue;
                            
                        for(int dual = 0; dual < 2; ++dual)
                        {
                            //index of the rfFreq 
                            int freqIndex; 
                            //index to map each rfFreq to its corresponding center freq. represents how many 250KHz steps each rfFreq is away from the center freq.
                            unsigned int ddcIndex; 
    
                            if(dual == 0)
                            {
                                freqIndex = REDDRAGONSweptMeasureReadData->m_freqIndex[bandIndex][stepIndex].first + sweepNum;
                            
                                //if right side band, use the right side index
                                if(REDDRAGONSweptMeasureReadData->m_bandPosition[bandIndex][stepIndex] == 1)
                                    ddcIndex = REDDRAGONSweptMeasureReadData->m_bandStepData[bandIndex][stepIndex] + 380;
                                else
                                    //can't use negative calfactors, so map low side bands from 0-380 (center at 380)
                                    ddcIndex = 380 - REDDRAGONSweptMeasureReadData->m_bandStepData[bandIndex][stepIndex];    
                            }
                            else
                            {
                                freqIndex = REDDRAGONSweptMeasureReadData->m_freqIndex[bandIndex][stepIndex].second;
                                //if right side index is 0, this is center freq which is not dual band, skip it
                                if(freqIndex == 0) continue; 
                                freqIndex += sweepNum;
                                //can't use negative calfactors, so map high side bands from 381-760
                                ddcIndex = REDDRAGONSweptMeasureReadData->m_bandStepData[bandIndex][stepIndex] + 380;
                            }
                            
                            //if storeIndex + sweep Offset would try to populate beyond size of result array,
                            //skip it (this happens when freqStep < 250KHz, the sweep loop might set an offset that goes beyond stopFreq
                            if(freqIndex >= numFreqs) continue;
                            
                            //each key can only hold 8 bits, but since our ddcIndex goes up to decimal 760, we need 10 bits to
                            //store the entire key, so shift the most significant 2 bits into the first key, and the least
                            //significant 8 bits into the second key.
                            unsigned short MSBIndex = (ddcIndex >> 8) & 0x3;
                            unsigned short LSBIndex = ddcIndex & 0xFF;
                            
                            double RFFreq = REDDRAGONSweptMeasureReadData->m_frequencies[freqIndex];
                                      
                            double* terms = REDDRAGONReadCalFactors->Get(REDDRAGON_SWEPT_ONE_PORT_ERROR_TERM, port, (int)path, MSBIndex, LSBIndex, 0, 0, 0, 0, centerFreq, false, NULL, true, NULL, resource);
                            
                            if (terms) 
                            {
                                // debug
                                
                                if (REDDRAGONDebugActive)  REDDRAGON_DEBUG(RF_DEBUG_INFO, "(%d,%d,%u, %u, %u, %f, %f, %d)\n e00=[%f][%f] e11=[%f][%f] e10e01=[%f][%f] \n\n", port, (int)path, ddcIndex, MSBIndex, LSBIndex, centerFreq, RFFreq, freqIndex, terms[0], terms[1], terms[2], terms[3], terms[4], terms[5]);
                                // save error terms
                                //if ((step == 0 && MSBIndex == 0 && LSBIndex == 0)) 
                                  //  printf("(%d,%d,%u, %u, %u, %f, %f, %d)\n e00=[%f][%f] e11=[%f][%f] e10e01=[%f][%f] \n\n", port, (int)path, ddcIndex, MSBIndex, LSBIndex, centerFreq, RFFreq, freqIndex, terms[0], terms[1], terms[2], terms[3], terms[4], terms[5]);
                                   
                                e00[freqIndex*2] = terms[0];
                                e00[freqIndex*2+1] = terms[1];
                                e11[freqIndex*2] = terms[2];
                                e11[freqIndex*2+1] = terms[3];
                                e10e01[freqIndex*2] = terms[4];
                                e10e01[freqIndex*2+1] = terms[5];
                            }
                            else if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "No error terms found for port: %d, path: %d, RFFreq: %5.3f MHz)\n", port, path, RFFreq/1e6);            
                
                        }
                    }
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
                if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Warning *** Resizing raw to avoid critical error!!\n");
                raw.Resize(numFreqs * 2, 1e-27);
            }
    
            
    
            if (!s11.GetSize()) 
            {
                if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Warning *** Resizing s11 to avoid critical error!!\n");
                s11.Resize(numFreqs * 2, 1e-27);
            }
        }
        
        FloatS1D rawFinal;
        FloatS1D s11Final;
        
        if(REDDRAGONSweptMeasureReadData->m_grid_mode == RF_SWEPT_DEFAULT_FREQ_GRID)
        {
#if 0
            //use this to save .s1p plots of the fixed measurement before it gets interpolated to the requested output
            string folder = "/tmp/s1ps_interpolated";
            if(!opendir(folder.c_str()))
                mkdir(folder.c_str(), (S_IRWXO | S_IRWXG | S_IRWXU));
            
            double startFreq = REDDRAGONSwept1PortMeasureSetup->m_startFreq, stopFreq = REDDRAGONSwept1PortMeasureSetup->m_stopFreq;
            
            std::stringstream stream;
            stream << std::fixed  << startFreq/1e6;
            string start = stream.str();
            
            std::stringstream stream2;
            stream2 << std::fixed  << stopFreq/1e6;
            string stop = stream2.str();
            
            folder += "/" + start + "to" + stop + "MHz_pre-interpolated.s1p";

            FILE *meas = fopen(folder.c_str(), "w");
            if(!meas)
            {
                printf("Unable to open file. DONE!\n");
                return;
            }    
            fprintf(meas, "# HZ  S  RI  R  50\n");
            
            if (REDDRAGONSweptMeasureReadData->m_data_mode == RF_DATA_RAW) 
                for(int i = 0; i < raw.GetSize()/2; ++i)
                    fprintf(meas, "%f  %f  %f\n",  REDDRAGONSweptMeasureReadData->m_frequencies[i], raw[i * 2], raw[i * 2 + 1]);
            else
                for(int i = 0; i < s11.GetSize()/2; ++i)
                    fprintf(meas, "%f  %f  %f\n", REDDRAGONSweptMeasureReadData->m_frequencies[i], s11[i * 2], s11[i * 2 + 1]);
            
            fclose(meas);
#endif            
            
            if(REDDRAGONSweptMeasureReadData->m_data_mode == RF_DATA_RAW)           
                REDDRAGON_DATA::InterpolateSweptMeasurement(REDDRAGONSweptMeasureReadData->m_frequencies, raw, REDDRAGONSwept1PortMeasureSetup->m_startFreq, REDDRAGONSwept1PortMeasureSetup->m_stopFreq, REDDRAGONSwept1PortMeasureSetup->m_freqStep, rawFinal);
            else            
                REDDRAGON_DATA::InterpolateSweptMeasurement(REDDRAGONSweptMeasureReadData->m_frequencies, s11, REDDRAGONSwept1PortMeasureSetup->m_startFreq, REDDRAGONSwept1PortMeasureSetup->m_stopFreq, REDDRAGONSwept1PortMeasureSetup->m_freqStep, s11Final);

            //in default grid mode, set numFreqs back to user requested frequencies before populating (instead of number of actual frequencies used to measure,
            // which could be more or less than user freqs). The real measurements are interpolated to fit into the user desired freqs
            numFreqs = REDDRAGONSweptNumRequestedFreqs->GetCache();
        }
        else
        {
            rawFinal = raw;
            s11Final = s11;
        }
        
        // calculate for other result modes
        double *data = NULL;
        FloatS1DRef ref = value[site][pin_index];
        ref.GetPointers(data, dummy);

        auto startFreq = REDDRAGONSwept1PortMeasureSetup->m_startFreq;
        auto stepFreq = REDDRAGONSwept1PortMeasureSetup->m_freqStep;
    
        for (int frequency = 0 ; frequency < (numFreqs * 2) && data < dummy; frequency += 2) 
        {
            // raw results
            double r, i;
            if (REDDRAGONSweptMeasureReadData->m_data_mode == RF_DATA_RAW) 
            {
                r = rawFinal[frequency];
                i = rawFinal[frequency + 1];
            }
            // calibrated results
            else 
            {
                r = s11Final[frequency];
                i = s11Final[frequency + 1];
                
                if(uCal)
                {
                    auto freq = startFreq + stepFreq*static_cast<double>(frequency/2);

                    std::complex<double> s11ucal = { uCal->GetReal(site, pin_index, freq, RF_S11), 
                                                     uCal->GetImaginary     (site, pin_index, freq, RF_S11) };
                    std::complex<double> s12ucal = { uCal->GetReal(site, pin_index, freq, RF_S12), 
                                                     uCal->GetImaginary     (site, pin_index, freq, RF_S12) };
                    std::complex<double> s21ucal = { uCal->GetReal(site, pin_index, freq, RF_S21), 
                                                     uCal->GetImaginary     (site, pin_index, freq, RF_S21) };
                    std::complex<double> s22ucal = { uCal->GetReal(site, pin_index, freq, RF_S22), 
                                                     uCal->GetImaginary     (site, pin_index, freq, RF_S22) };

                    std::complex<double> totalS11 = {r, i};
                    std::complex<double> SDet = (s11ucal * s22ucal) - (s21ucal * s12ucal);
                    std::complex<double> dutS11 = (totalS11 - s11ucal) / ((s22ucal * totalS11) - SDet);
                    
                    r = std::real(dutS11);
                    i = std::imag(dutS11);

                }

            }
            double ss = r * r + i * i;
    
            // cartesian
            if (REDDRAGONSweptMeasureReadData->m_result_type == RF_VECTOR_CARTESIAN) 
            {
                *data++ = r;
                *data++ = i;
            }
    
            // log polar
            else if (REDDRAGONSweptMeasureReadData->m_result_type == RF_VECTOR_LOG_POLAR) 
            {
                *data++ = 10.0 * log10(ss);
                *data++ = atan2(i, r);
            }
    
            // convert to log
            else if (REDDRAGONSweptMeasureReadData->m_result_type == RF_VECTOR_POLAR) 
            {
                *data++ = sqrt(ss);
                *data++ = atan2(i, r);
            }
    
            // calculate VSWR
            else if (REDDRAGONSweptMeasureReadData->m_result_type == RF_VECTOR_VSWR) 
            {
                double s = sqrt(ss);
                *data++ = (1.0 + s) / (1.0 - s);
            }
    
            // calculate return loss
            else if (REDDRAGONSweptMeasureReadData->m_result_type == RF_VECTOR_RETURN_LOSS)
                *data++ = -10.0 * log10(ss);
        }
    } // end loop pins
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_SWEPT_2PORT_MEASURE_READ::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_SWEPT_2PORT_MEASURE_READ::Read(utl_IPinML const &pins, FloatM2D &value)
{
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG("UTL_REDDRAGON_PR_SWEPT_2PORT_MEASURE_READ::Read()");

    unsigned short num_pins = pins.GetNumPins();

    // save current pin
    PinML pins_1st = REDDRAGONSM->GetCurrentPin(RF_SETUP_MEASURE);
    PinML pins_2nd = REDDRAGONSwept2PortMeasureSetup->m_pins;
    
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO,"%d 1st pins. 1st pin names: %s\n", pins_1st.GetNumPins(), (const char *)pins_1st.GetText());
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO,"%d 2nd pins. 2nd pin name: %s\n", pins_2nd.GetNumPins(), (const char *)pins_2nd.GetText());
      
    PinML port1 = REDDRAGONSM->GetPins(RF_SETUP_MEASURE, 0);
    utl_IPinML ipins_1st = UTL_GetInternalPinML(port1);
    
    for(utl_IPinMLIter ipins = pins.Begin(), ipins1 = ipins_1st.Begin(); !ipins.End(); ++ipins, ++ipins1)
    {
        RF_PORT chan1 = (RF_PORT)(*ipins).GetBoardChannel();
        RF_PORT chan2 = (RF_PORT)(*ipins1).GetBoardChannel();
        
        if(chan1 != chan2 || ipins.GetNumPins() != ipins1.GetNumPins())
        {
            UTL_ReportError(UTL_ERR_INVALID_PIN, "ReadSwept2Port pins do not match DefineSetup pins (or pin order)", pins_1st, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
			return;
        }              
    }
 
	// get 1st pins
	utl_IPinML ipins = pins;
	REDDRAGONSM->FindPin(pins_1st, RF_SETUP_MEASURE, false);
	PinML dig_pins = REDDRAGONSM->GetDIGPins();

	// get 2nd pins
	utl_IPinML ipins_2nd = UTL_GetInternalPinML(pins_2nd);
	ipins_2nd.SetFilter(utl_HWAttr(REDDRAGON_DRIVER::GetRDDriver()->HWTypeREDDRAGON));
    
    // wait for capture to finish
    BoolM1D timeout(dig_pins.GetNumPins());
    REDDRAGONDSPPM->GetProperty(UTL_DSP_PR_WAIT, dig_pins, timeout);
    if (timeout.AnyEqual(true)) {
        if (REDDRAGONDebugActive)
            REDDRAGON_DEBUG(RF_DEBUG_INFO, "*** Error: Timeout reading Dig Data\n");
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Capture not started or not done yet", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
        return;
    }
  
    static RFSystem::OverlayInsertionLossLookup *insertionLookup(RFSystem::OverlayInsertionLossLookup::getLookup(REDDRAGON_DRIVER::GetRDDriver()->HWTypeREDDRAGON));
    
   // const REDDRAGON_SWEPT_MEASURE_COMMON_SETTING& sweptCommon = REDDRAGON_DATA::GetSweptMeasureCommonData();
    
    // temporary storage
    UTL_DSP_WAVEFORM* waveform[num_pins];
    for (unsigned short pin_index = 0; pin_index < num_pins; pin_index++)
        waveform[pin_index] = NULL;
   // bool ddc[num_pins];
    unsigned long samples[num_pins];
    unsigned long loops[num_pins];
    
    RFUserCal* uCal = REDDRAGONSetUserCal->getUserCal();
        

	// loop pins
	for (utl_IPinMLIter i_pin = ipins.Begin(), i_pin_2nd = ipins_2nd.Begin(); !i_pin.End(); i_pin++, i_pin_2nd++)
	{
        // get # frequencies
        int numFreqs = REDDRAGONSweptMeasureReadData->m_frequencies.GetSize(); 
        
        // get port #s
        int instance = (*i_pin).GetInstance();
        int instance2 = (*i_pin_2nd).GetInstance();
        RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
        RF_PORT paired_port = (RF_PORT)(*i_pin_2nd).GetBoardChannel();
        SITE site = (*i_pin).GetSite();
        SITE site2 = (*i_pin_2nd).GetSite();
        int pin_index = (*i_pin).GetPinIndex();  
        int pin_index_2 = (*i_pin_2nd).GetPinIndex();   	
        int resource = (*i_pin).GetResource();  
        int resource2 = (*i_pin_2nd).GetResource();  
            
                    
        if (REDDRAGONDebugActive) std::cout << "PORT PAIR: " << port << ", " << paired_port << std::endl;
        
        if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "   Number of frequencies is %d\n", numFreqs);
            
        // get info for each pin (no sites)
		if (!waveform[pin_index])
		{
			// get 1st pins
			REDDRAGONSM->FindPin(pins_1st, RF_SETUP_MEASURE, false);
			PinML dig_pins = REDDRAGONSM->GetDIGPins();

			// get waveform
			StringS wave = "__REDDRAGON_" + dig_pins[pin_index].GetName();
			waveform[pin_index] = dynamic_cast<UTL_DSP_WAVEFORM*>(REDDRAGONWM->FindWaveform(wave));

			if (!waveform[pin_index])
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
				return;
			}

			// get data from cache
			samples[pin_index] = REDDRAGONSamples->GetCache(instance);
			loops[pin_index] = REDDRAGONLoops->GetCache(instance);
			if (REDDRAGONDebugActive)
				REDDRAGON_DEBUG(RF_DEBUG_INFO, "INDEX=%d WAVE=%s COMPLEX=%d SAMPLES=%ld\n", pin_index, (const char*)wave, true, samples[pin_index]);

			// read data from digitizer
			unsigned long raw_size = samples[pin_index] * 2 * loops[pin_index];
			m_td_data.Resize(1, raw_size);
			REDDRAGONTimeDomainRead->ReadRaw(dig_pins[pin_index], waveform[pin_index], 0, raw_size, m_td_data);

			// get 2nd pins
			REDDRAGONSM->FindPin(pins_2nd, RF_SETUP_MEASURE, false);
			PinML dig_pins_2nd = REDDRAGONSM->GetDIGPins();

			// get 2nd waveform
			wave = "__REDDRAGON_" + dig_pins_2nd[pin_index_2].GetName();
			waveform[pin_index_2] = dynamic_cast<UTL_DSP_WAVEFORM*>(REDDRAGONWM->FindWaveform(wave));
			if (!waveform[pin_index_2])
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
				return;
			}

			// read data from 2nd digitizer
			m_td_data_2nd.Resize(1, raw_size);
			REDDRAGONTimeDomainRead->ReadRaw(dig_pins_2nd[pin_index_2], waveform[pin_index_2], 0, raw_size, m_td_data_2nd);
		}
                
        // get pointer to time domain data
        double *td_data[2], *dummy;
        FloatS1DRef td_ref[2] = {m_td_data[site][0], m_td_data_2nd[site2][0]};
        td_ref[0].GetPointers(td_data[0], dummy);
        td_ref[1].GetPointers(td_data[1], dummy);
        
       // double* raw_ptr1 = RFS::MATH::S1DRef(m_td_data[site][0]);
		//double* raw_ptr2 = RFS::MATH::S1DRef(m_td_data_2nd[site][0]);
    
        // loop for forward/reverse (direction), incident/reflected, pin1/pin2 and all frequencies to store raw data
        FloatS1D raw[2][2][2];

        if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Resizing raw array to: %d floats\n", numFreqs*2 );
        for (unsigned short direction = 0 ; direction < 2 ; ++direction)
          for (unsigned short coupler = 0 ; coupler < 2 ; ++coupler)
            for (unsigned short pin = 0 ; pin < 2 ; ++pin)
              raw[direction][coupler][pin].Resize(numFreqs*2, 0.0);
    
        //FloatS1D incident(numFreqs*2, 0.0);
       // FloatS1D reflected(numFreqs*2, 0.0);
        
        //for debug- maps the frequency being measured at that specific index of the result data: 
        //freqKeeper[dir][0] = 2GHz means the first value stored in result data is for freq 2GHz
        FloatS1D freqKeeper[2] = {FloatS1D(numFreqs*2, 0.0), FloatS1D(numFreqs*2, 0.0)};
        
        if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\nRaw Data start address: %f\n", td_data);
       
         
        // S parameters measured         [d][c][p]     [d][c][p]
        FloatS1D S11meas;
        FloatS1D S21meas;
        FloatS1D S22meas;
        FloatS1D S12meas;
       
        int bin0Idx = 156;
        //int bin1Idx = 2;
        //int binM3Idx = 54;
    
        int higherFreqBin = 156;
        int lowerFreqBin = 160;
    
        //Start and Stop Index used to index raw data
        int startDex = 0;
        int stopDex = 0; 
        
        int stepCount = 0;      //variable that keeps track of current position in the raw data being read

        int storeIndex = 0;
        int sideStoreIndex = 0;
        int freqCount = 0;

        unsigned long sweepOffset;
        double centerFreq;
        
        int direction;
        
        //loop through direction
        for (direction = 0; direction < 2; direction++)
        {
            FloatS1D incident(numFreqs*2, 0.0);
            FloatS1D reflected(numFreqs*2, 0.0);
            FloatS1D transmit(numFreqs*2, 0.0);
        
            // Iterate over center offset sweeps - if freq step is <250KHz, we must run multiple passes with an offset to get the data
            for (int sweepNum=0; sweepNum < REDDRAGONSweptMeasureReadData->numSweepsRequired; sweepNum++)
            {
                sweepOffset = REDDRAGONSweptMeasureReadData->FreqOffsets[sweepNum];
                storeIndex = 0;
        
                // loop center freq
                for( int bandIndex = 0; bandIndex < REDDRAGONSweptMeasureReadData->m_numCenterFreqs; ++bandIndex) 
                {
                    centerFreq = REDDRAGONSweptMeasureReadData->m_centerFreqs[bandIndex] + sweepOffset;
                    
                    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\n-------------------------------------------------\nReading  BandIndex %d, in %d steps (cf = %0.3fMHz)\n", bandIndex, REDDRAGONSweptMeasureReadData->m_bandStepCounts[bandIndex], centerFreq / 1e6);
                    //loop number of measurements for that center freq
                    for (int stepIndex = 0; stepIndex < REDDRAGONSweptMeasureReadData->m_bandStepCounts[bandIndex]; ++stepIndex) 
                    {
                        
                        
                        //gets index of how far from center freq (each index is one SWG sweep step (250KHz)
                        int ddcIndex = REDDRAGONSweptMeasureReadData->m_bandStepData[bandIndex][stepIndex];
                        double swgFreqOffset = ddcIndex * SWEPT_FREQ_STEP_SIZE;
                        
                        //since we return the data in order of the list of user frequencies, the storeIndex in our resultArray
                        //is the same as the frequency index populated in data
                        storeIndex = REDDRAGONSweptMeasureReadData->m_freqIndex[bandIndex][stepIndex].first;
                        
                        //if storeIndex + sweep Offset would try to populate beyond size of result array,
                        //skip it (this happens when freqStep < 250KHz, the sweep loop might set an offset that goes beyond stopFreq
                        if ((storeIndex + sweepNum) * 2 >= numFreqs * 2)
                         {
                            if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\nAttempted to store freq: %.3fMHz - Skipping since it's beyond stopFreq", (centerFreq - swgFreqOffset)/1e6);
                            continue;
                         }
                                

                        const int ringing_loops = REDDRAGONSweptMeasureReadData->RINGING_LOOPS;
                        
                        FloatS1D complexFFTIncident;
                        FloatS1D complexFFTReflected;
                        FloatS1D complexFFTTransmit;
                        
                        if (ddcIndex != REDDRAGONSweptMeasureReadData->RINGING_INDEX)
                        {
                            startDex = (samples[pin_index]*2)*2*stepCount;
                            stopDex =  startDex+(samples[pin_index]*2)-1;
                        
                            //First Pin 
                            FloatS1D incidentData = direction == 0 ? td_ref[0].Slice(startDex, stopDex) : td_ref[1].Slice(startDex, stopDex);
                            FloatS1D reflectedData = direction == 0 ? td_ref[0].Slice(startDex+(samples[pin_index]*2), stopDex+(samples[pin_index]*2))
                                : td_ref[1].Slice(startDex+(samples[pin_index]*2), stopDex+(samples[pin_index]*2));
                                
                            FloatS1D transmitData = direction == 0 ? td_ref[1].Slice(startDex, stopDex) : td_ref[0].Slice(startDex, stopDex);   
                             
                            complexFFTIncident = MATH.ComplexFFT(incidentData);
                            complexFFTReflected = MATH.ComplexFFT(reflectedData);
                            complexFFTTransmit = MATH.ComplexFFT(transmitData);
                        
                        }
                        else // IF RINGING INDEX, then we perform RINGING_LOOPS measurements in a row, get the average of all before FFT
                        {
                            
                            FloatS1D avgIncident (samples[pin_index] * 2, 0);
                            FloatS1D avgReflected(samples[pin_index] * 2, 0);
                            FloatS1D avgTransmit (samples[pin_index] * 2, 0);
                            for (int i = 0; i < ringing_loops; i++)
                            {
                            
                                startDex = (samples[pin_index]*2)*2*stepCount;
                                stopDex =  startDex+(samples[pin_index]*2)-1;
                                
                                //First Pin 
                                FloatS1D incidentData = direction == 0 ? td_ref[0].Slice(startDex, stopDex) : td_ref[1].Slice(startDex, stopDex);
                                FloatS1D reflectedData = direction == 0 ? td_ref[0].Slice(startDex+(samples[pin_index]*2), stopDex+(samples[pin_index]*2))
                                    : td_ref[1].Slice(startDex+(samples[pin_index]*2), stopDex+(samples[pin_index]*2));
                                    
                                FloatS1D transmitData = direction == 0 ? td_ref[1].Slice(startDex, stopDex) : td_ref[0].Slice(startDex, stopDex);
                                 
                                
                                avgIncident += incidentData;
                                avgReflected += reflectedData;
                                avgTransmit += transmitData;
    
                                //move the step and collect all 128-samples of data for the offending DDC index (RINGING_LOOPS number of 128-sample measurements). Last 'i' loop does not need increment
                                //since the rest of the stepIndex loop will take care of it
                                if (i != ringing_loops - 1)
                                {
                                    stepCount++;
                                    stepIndex++;
                                }             
                            }
                            
                            //calculate average
                            avgIncident /= ringing_loops;
                            avgReflected /= ringing_loops;
                            avgTransmit /= ringing_loops;
                            
                            
                            //Perform FFTs of average measured data
                            complexFFTIncident = MATH.ComplexFFT(avgIncident);
                            complexFFTReflected = MATH.ComplexFFT(avgReflected);
                            complexFFTTransmit = MATH.ComplexFFT(avgTransmit);
                                   
                        }
                        

                        /*
                        for(int i = 0; i < complexFFTIncident.GetSize(); ++i)
                        {
                            if(MATH.Abs(complexFFTIncident[i]) >= 0.0001)
                                printf("incident component: bin0: %d, hi: %d, lo: %d, i: %d\n", bin0Idx, higherFreqBin, lowerFreqBin, i);
                            if(MATH.Abs(complexFFTReflected[i]) >= 0.0001)
                                printf("reflect component: bin0: %d, hi: %d, lo: %d, i: %d\n", bin0Idx, higherFreqBin, lowerFreqBin, i);
                            if(MATH.Abs(complexFFTTransmit[i]) >= 0.0001)
                                printf("transmit component: bin0: %d, hi: %d, lo: %d, i: %d\n", bin0Idx, higherFreqBin, lowerFreqBin, i);
                        }
                        */
                        
        #if 0             
                        //use this to save raw text dump files of each individual capture       
                                
                        string folder = "/tmp/REDDRAGONReadSwept2PortRawDump";
                        if(!opendir(folder.c_str()))
                            mkdir(folder.c_str(), (S_IRWXO | S_IRWXG | S_IRWXU));
                        //else closedir((DIR*)folder.c_str());
                            
                        string portS = std::to_string(((int)port));
                        folder += "/port_" + portS;
                        
                        if(!opendir(folder.c_str()))
                            mkdir(folder.c_str(), (S_IRWXO | S_IRWXG | S_IRWXU));
                        //else closedir((DIR*)folder.c_str());
                        
                        //enable this to save under autocal connection mode sub directory
                        if(false)
                        {    
                            folder += "/" + RF.GetAutoCalLoadBoardConnectionMode(REDDRAGONSM->GetPins(RF_SETUP_MEASURE, 0))[0];
                          
                            if(!opendir(folder.c_str()))
                                mkdir(folder.c_str(), (S_IRWXO | S_IRWXG | S_IRWXU));
                            //else closedir((DIR*)folder.c_str());  
                        }
                        /*
                        string msrRange = "";
                        
                        if(REDDRAGONPathMode->GetCache(instance) == RF_PATH_LOCKED)
                        {
                            RF_RCV_PATH path1 = REDDRAGONReceivePath->GetCache(instance);
                            
                            //make sure we only use path 6 and 7 for keys
                            if(path1 == RF_RCV_PATH_8)
                                path1 = RF_RCV_PATH_6;
                            else if(path1 == RF_RCV_PATH_9)
                                path1 = RF_RCV_PATH_7;
                                
                            if(path1 == RF_RCV_PATH_7) msrRange += "/msrRange_1";
                            else msrRange += "/msrRange_2";         
                        }
                        
                        folder += msrRange;
                        */
                        if(!opendir(folder.c_str()))
                            mkdir(folder.c_str(), (S_IRWXO | S_IRWXG | S_IRWXU));
                        //else closedir((DIR*)folder.c_str());      
                          
                        if (ddcIndex == 0)   
                            folder += "/" + std::to_string(centerFreq/1e6) + "MHz";
                        else if (REDDRAGONSweptMeasureReadData->m_bandPosition[bandIndex][stepIndex] == SWEPT_BAND_DUAL)   
                            folder += "/" + std::to_string((centerFreq - swgFreqOffset)/1e6) + "_" + std::to_string((centerFreq + swgFreqOffset)/1e6) + "MHz_dual";
                        else if (REDDRAGONSweptMeasureReadData->m_bandPosition[bandIndex][stepIndex] == SWEPT_BAND_LEFT)
                            folder += "/" + std::to_string((centerFreq - swgFreqOffset)/1e6) + "MHz";
                        else 
                            folder += "/" + std::to_string((centerFreq + swgFreqOffset)/1e6) + "MHz";
                            
                        folder += "_d" + std::to_string(direction);
                                                                      
                        string fileStringIncident  = folder;
                        string fileStringReflect  = folder;
                        string fileStringTransmit  = folder;  
                        
                        fileStringIncident +=  "_incident_capture.txt";
                        fileStringReflect += "_reflect_capture.txt";
                        fileStringTransmit += "_transmit_capture.txt";
                        
                         
                        StringS fileIncident = (StringS)fileStringIncident.c_str();
                        StringS fileReflect = (StringS)fileStringReflect.c_str();
                        StringS fileTransmit = (StringS)fileStringTransmit.c_str();
                        
                        IntS fileI = IO.Open(fileIncident, "w");
                        for(int n = 0; n < incidentData.GetSize()/2; ++n)                        
                            IO.Print(fileI, "%f \t %f \n", (FloatS)incidentData[n*2], (FloatS)incidentData[n*2+1]);
                        IO.Close(fileI);
                        
                        IntS fileR = IO.Open(fileReflect, "w");
                        for(int n = 0; n < reflectedData.GetSize()/2; ++n)                        
                            IO.Print(fileR, "%f \t %f \n", (FloatS)reflectedData[n*2], (FloatS)reflectedData[n*2+1]);
                        IO.Close(fileR);
                        
                        IntS fileT = IO.Open(fileTransmit, "w");
                        for(int n = 0; n < transmitData.GetSize()/2; ++n)                        
                            IO.Print(fileT, "%f \t %f \n", (FloatS)transmitData[n*2], (FloatS)transmitData[n*2+1]);
                        IO.Close(fileT);
            
                        //enable this to save the complex FFT data as well
                        if(false)
                        {
                            fileStringIncident = folder;
                            fileStringReflect = folder;
            
                            fileStringIncident += std::to_string(((int)port)) + "_FFT_incident_capture.txt";
                            fileStringReflect += std::to_string(((int)port)) + "_FFT_reflect_capture.txt";
                            
                             
                            fileIncident = (StringS)fileStringIncident.c_str();
                            fileReflect = (StringS)fileStringReflect.c_str();
                            
                            fileI = IO.Open(fileIncident, "w");
                            for(int n = 0; n < complexFFTIncident.GetSize()/2; ++n)                        
                                IO.Print(fileI, "%f \t %f \n", (FloatS)complexFFTIncident[n*2], (FloatS)complexFFTIncident[n*2+1]);
                            IO.Close(fileI);
                            
                            fileR = IO.Open(fileReflect, "w");
                            for(int n = 0; n < complexFFTReflected.GetSize()/2; ++n)                        
                                IO.Print(fileR, "%f \t %f \n", (FloatS)complexFFTReflected[n*2], (FloatS)complexFFTReflected[n*2+1]);
                            IO.Close(fileR);
                        }
                        
                        //std::cout << "wrote files: \n" << fileStringIncident << "\n" << fileStringReflect << "\n" << fileStringTransmit << std::endl;
                        
        #endif 
    
    
                        if (ddcIndex == 0) 
                        { // center frequency is DC bin 0
                            if (REDDRAGONDebugActive) REDDRAGON_DEBUG
                            (
                                RF_DEBUG_INFO, "\nStoring Center freq (bandIndex %d, cf %0.3f MHz, ddcIndex %d, (sweep #%d) at %d/%d. dir=%d incident: %f/%f , reflected: %f/%f, transmit: %f/%f  \n Start Index Inc: %d, End Index Inc: %d, Start Index Ref: %d, End Index Ref %d\n", 
                                bandIndex, centerFreq/1e6, ddcIndex, sweepNum, (storeIndex + sweepNum)*2, (storeIndex + sweepNum)*2+1, direction,
                                complexFFTIncident[bin0Idx], complexFFTIncident[bin0Idx+1], 
                                complexFFTReflected[bin0Idx], complexFFTReflected[bin0Idx+1],
                                complexFFTTransmit[bin0Idx],  complexFFTTransmit[bin0Idx+1], 
                                startDex, stopDex, startDex+(samples[pin_index]*2), stopDex+(samples[pin_index]*2)
                            );                                                               
                           
                            incident[(storeIndex + sweepNum)*2] = complexFFTIncident[bin0Idx];
                            incident[(storeIndex + sweepNum)*2 + 1] = complexFFTIncident[bin0Idx+1] * -1;
                            
                            reflected[(storeIndex + sweepNum)*2] = complexFFTReflected[bin0Idx];
                            reflected[(storeIndex + sweepNum)*2 + 1] = complexFFTReflected[bin0Idx + 1] * -1;
                            
                            //Pin 2
                            transmit[(storeIndex + sweepNum)*2] = complexFFTTransmit[bin0Idx];
                            transmit[(storeIndex + sweepNum)*2 + 1] = complexFFTTransmit[bin0Idx+1] * -1;
                            
                                         
                            ++freqCount;
                            
                            if (REDDRAGONDebugActive)
                            {
                                freqKeeper[direction][(storeIndex + sweepNum)*2] = centerFreq/1e6;
                                freqKeeper[direction][(storeIndex + sweepNum)*2+1] = centerFreq/1e6;
                            }
                        }
                        else // freq is not center frequency
                        {
                        /*
                            FloatM hiIFForward;
                            FloatM lowIFForward;
                            FloatM hiIFReverse;
                            FloatM lowIFReverse;
                            
                            if(direction == 0)
                            {
                                RF.ReadCalFactorsIF(pins_1st[0], 204.9e6 + stepIndex * 250e3, hiIFForward);
                                RF.ReadCalFactorsIF(pins_1st[0], 204.9e6 - stepIndex * 250e3, lowIFForward);
                                RF.ReadCalFactorsIF(pins_2nd[0], 204.9e6 + stepIndex * 250e3, hiIFReverse);
                                RF.ReadCalFactorsIF(pins_2nd[0], 204.9e6 - stepIndex * 250e3, lowIFReverse);
                            }
                            else
                            {
                                RF.ReadCalFactorsIF(pins_2nd[0], 204.9e6 + stepIndex * 250e3, hiIFForward);
                                RF.ReadCalFactorsIF(pins_2nd[0], 204.9e6 - stepIndex * 250e3, lowIFForward);
                                RF.ReadCalFactorsIF(pins_1st[0], 204.9e6 + stepIndex * 250e3, hiIFReverse);
                                RF.ReadCalFactorsIF(pins_1st[0], 204.9e6 - stepIndex * 250e3, lowIFReverse);
                            }
                            
                            hiIFForward = MATH.Pow(10, hiIFForward/20);
                            lowIFForward = MATH.Pow(10, lowIFForward/20);
                            hiIFReverse = MATH.Pow(10, hiIFReverse/20);
                            lowIFReverse = MATH.Pow(10, lowIFReverse/20);
                            
                        */
                            //if we want the result from both tones
                            if (REDDRAGONSweptMeasureReadData->m_bandPosition[bandIndex][stepIndex] == SWEPT_BAND_DUAL)
                            {
                                if (REDDRAGONDebugActive) REDDRAGON_DEBUG
                                (
                                    RF_DEBUG_INFO, "\nStoring first dual (lower) side band freq=%0.3fMHz, cf %0.3f, ddcIndex %d, at %d/%d. dir=%d incident: %f/%f , reflected: %f/%f, transmit: %f/%f  \n Start Index Inc: %d, End Index Inc: %d, Start Index Ref: %d, End Index Ref %d\n", 
                                    (centerFreq - swgFreqOffset)/1e6, centerFreq/1e6, ddcIndex, (storeIndex + sweepNum)*2, (storeIndex + sweepNum)*2+1, direction,
                                    complexFFTIncident[lowerFreqBin+1],  complexFFTIncident[lowerFreqBin], 
                                    complexFFTReflected[lowerFreqBin+1], complexFFTReflected[lowerFreqBin],
                                    complexFFTTransmit[lowerFreqBin+1],  complexFFTTransmit[lowerFreqBin], 
                                    startDex, stopDex, startDex+(samples[pin_index]*2), stopDex+(samples[pin_index]*2)
                                );
                                                                      
                                // store the lower side band data                         
                            
                                // raw[direction][coupler][pin #]
                                //Pin 1
                                incident[(storeIndex + sweepNum)*2] = complexFFTIncident[lowerFreqBin+1];// * lowIFForward[SITE_1];
                                incident[(storeIndex + sweepNum)*2 + 1] = complexFFTIncident[lowerFreqBin];// * lowIFForward[SITE_1];
                                
                               reflected[(storeIndex + sweepNum)*2] = complexFFTReflected[lowerFreqBin+1];// * lowIFForward[SITE_1];
                                reflected[(storeIndex + sweepNum)*2 + 1] = complexFFTReflected[lowerFreqBin];// * lowIFForward[SITE_1];
                                
                                //Pin 2
                                transmit[(storeIndex + sweepNum)*2] = complexFFTTransmit[lowerFreqBin+1];// * lowIFReverse[SITE_1];
                                transmit[(storeIndex + sweepNum)*2 + 1] = complexFFTTransmit[lowerFreqBin];// * lowIFReverse[SITE_1];
                                
                               
                            
                                //TODO: Perform inversion?
                
                                if (REDDRAGONDebugActive)
                                {
                                    freqKeeper[direction][(storeIndex + sweepNum)*2] = (centerFreq - swgFreqOffset)/1e6;
                                    freqKeeper[direction][(storeIndex + sweepNum)*2+1] = (centerFreq - swgFreqOffset)/1e6;
                                }
                                
                                // index to store the other tone of the dual band (centerFreq + offSet from center tone)
                                sideStoreIndex = REDDRAGONSweptMeasureReadData->m_freqIndex[bandIndex][stepIndex].second; 
                    
                                //cannot write if we're going beyond last frequency (for example, in a sweep within a single band, the first
                                //step of that cf will be the freqStart and freqStop, but with an center frequency offset it's no longer a dual
                                //tone since the right tone will be freqStop + offset, which goes beyond the range the user asked for)
                                if ((sideStoreIndex + sweepNum)*2 < numFreqs * 2)
                                {
                                    if (REDDRAGONDebugActive) REDDRAGON_DEBUG
                                    (
                                        RF_DEBUG_INFO, "Storing second dual (upper) side band freq=%0.3f, cf %0.3f MHz, ddcIndex %d, at %d/%d. dir=%d incident: %f/%f , reflected: %f/%f, transmit: %f/%f \n Start Index Inc: %d, End Index Inc: %d, Start Index Ref: %d, End Index Ref %d\n", 
                                        (centerFreq+swgFreqOffset)/1e6, centerFreq/1e6, ddcIndex, (sideStoreIndex + sweepNum)*2, (sideStoreIndex + sweepNum)*2+1, direction,
                                        complexFFTIncident[higherFreqBin],  complexFFTIncident[higherFreqBin+1], 
                                        complexFFTReflected[higherFreqBin], complexFFTReflected[higherFreqBin+1],
                                        complexFFTTransmit[higherFreqBin],  complexFFTTransmit[higherFreqBin+1], 
                                        startDex, stopDex, startDex+(samples[pin_index]*2), stopDex+(samples[pin_index]*2)
                                        );                                                                                   
                                    
                                    // raw[direction][coupler][pin #]
                                    //Pin 1
                                    incident[(sideStoreIndex + sweepNum)*2] = complexFFTIncident[higherFreqBin];// * hiIFForward[SITE_1];
                                    incident[(sideStoreIndex + sweepNum)*2 + 1] = complexFFTIncident[higherFreqBin + 1];// * hiIFForward[SITE_1];
                                    
                                    reflected[(sideStoreIndex + sweepNum)*2] = complexFFTReflected[higherFreqBin];// * hiIFForward[SITE_1];
                                    reflected[(sideStoreIndex + sweepNum)*2 + 1] = complexFFTReflected[higherFreqBin + 1];// * hiIFForward[SITE_1];
                                    
                                    //Pin 2
                                    transmit[(sideStoreIndex + sweepNum)*2] = complexFFTTransmit[higherFreqBin];// * hiIFReverse[SITE_1];
                                    transmit[(sideStoreIndex + sweepNum)*2 + 1] = complexFFTTransmit[higherFreqBin + 1];// * hiIFReverse[SITE_1];
    
                                    freqCount += 2;
                                    
                                    if (REDDRAGONDebugActive)
                                    {
                                        freqKeeper[direction][(sideStoreIndex + sweepNum)*2] = (centerFreq + swgFreqOffset)/1e6;
                                        freqKeeper[direction][(sideStoreIndex + sweepNum)*2+1] = (centerFreq + swgFreqOffset)/1e6;
                                    }
                                }          
                                else
                                {
                                    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Skipping storage of upper tone since this value will go beyond the user stop frequency. Freq Value: %0.3fMHz\n",
                                                                (centerFreq + swgFreqOffset) / 1e6);                                                               
                                    freqCount++;  //add just 1, since only left tone of dual is used                       
                                }
                            }           
                            else if (REDDRAGONSweptMeasureReadData->m_bandPosition[bandIndex][stepIndex] == SWEPT_BAND_LEFT)
                            {
                                    if (REDDRAGONDebugActive) REDDRAGON_DEBUG
                                    (
                                        RF_DEBUG_INFO, "\nStoring single lower side band freq %0.3f MHz(cf %0.3f MHz, ddcIndex %d) at %d/%d. dir=%d incident: %f/%f , reflected: %f/%f, transmit: %f/%f \n Start Index Inc: %d, End Index Inc: %d, Start Index Ref: %d, End Index Ref %d\n", 
                                        (centerFreq - swgFreqOffset)/1e6, centerFreq/1e6, ddcIndex, (storeIndex + sweepNum)*2, (storeIndex + sweepNum)*2+1, direction,
                                        complexFFTIncident[lowerFreqBin+1],  complexFFTIncident[lowerFreqBin],
                                        complexFFTReflected[lowerFreqBin+1], complexFFTReflected[lowerFreqBin],
                                        complexFFTTransmit[lowerFreqBin+1],  complexFFTTransmit[lowerFreqBin],
                                        startDex, stopDex, startDex+(samples[pin_index]*2), stopDex+(samples[pin_index]*2)
                                    );
                                                                        
                                    ++freqCount;
                                    
                                    // raw[direction][coupler][pin #]
                                    //Pin 1
                                    incident[(storeIndex + sweepNum)*2] = complexFFTIncident[lowerFreqBin+1];// * lowIFForward[SITE_1];
                                    incident[(storeIndex + sweepNum)*2 + 1] = complexFFTIncident[lowerFreqBin];// * lowIFForward[SITE_1];
                                
                                    reflected[(storeIndex + sweepNum)*2] = complexFFTReflected[lowerFreqBin+1];// * lowIFForward[SITE_1];
                                    reflected[(storeIndex + sweepNum)*2 + 1] = complexFFTReflected[lowerFreqBin];// * lowIFForward[SITE_1];
                                
                                    //Pin 2
                                    transmit[(storeIndex + sweepNum)*2] = complexFFTTransmit[lowerFreqBin+1];// * lowIFReverse[SITE_1];
                                    transmit[(storeIndex + sweepNum)*2 + 1] = complexFFTTransmit[lowerFreqBin];// * lowIFReverse[SITE_1];
                                    
                                                                    if (REDDRAGONDebugActive)
                                    {
                                        freqKeeper[direction][(storeIndex + sweepNum)*2] = (centerFreq - swgFreqOffset)/1e6;
                                        freqKeeper[direction][(storeIndex + sweepNum)*2+1] = (centerFreq - swgFreqOffset)/1e6;
                                    }
                             }
                             else // REDDRAGONSweptMeasureReadData->m_bandPosition == SWEPT_BAND_RIGHT, measure_freq_it > center freq
                             {
                             
                                    if (REDDRAGONDebugActive) REDDRAGON_DEBUG
                                    (
                                        RF_DEBUG_INFO, "\nStoring single upper side band freq %0.3f MHz (cf %0.3f MHz, ddcIndex %d) at %d/%d. dir=%d incident: %f/%f , reflected: %f/%f, transmit: %f/%f \n Start Index Inc: %d, End Index Inc: %d, Start Index Ref: %d, End Index Ref %d\n", 
                                        (centerFreq + swgFreqOffset)/1e6, centerFreq/1e6, ddcIndex, (storeIndex + sweepNum)*2, (storeIndex + sweepNum)*2+1, direction,
                                        complexFFTIncident[higherFreqBin],  complexFFTIncident[higherFreqBin+1], 
                                        complexFFTReflected[higherFreqBin], complexFFTReflected[higherFreqBin+1],
                                        complexFFTTransmit[higherFreqBin],  complexFFTTransmit[higherFreqBin+1], 
                                        startDex, stopDex, startDex+(samples[pin_index]*2), stopDex+(samples[pin_index]*2)
                                    );
                                                                                                         
                                    ++freqCount;
                                    
                                    // raw[direction][coupler][pin #]
                                    //Pin 1
                                    incident[(storeIndex + sweepNum)*2] = complexFFTIncident[higherFreqBin];// * hiIFForward[SITE_1];
                                    incident[(storeIndex + sweepNum)*2 + 1] = complexFFTIncident[higherFreqBin + 1];// * hiIFForward[SITE_1];
                                    
                                    reflected[(storeIndex + sweepNum)*2] = complexFFTReflected[higherFreqBin];// * hiIFForward[SITE_1];
                                    reflected[(storeIndex + sweepNum)*2 + 1] = complexFFTReflected[higherFreqBin + 1];// * hiIFForward[SITE_1];
                                    
                                    //Pin 2
                                    transmit[(storeIndex + sweepNum)*2] = complexFFTTransmit[higherFreqBin];// * hiIFReverse[SITE_1];
                                    transmit[(storeIndex + sweepNum)*2 + 1] = complexFFTTransmit[higherFreqBin + 1];// * hiIFReverse[SITE_1];
                                    
                                    if (REDDRAGONDebugActive)
                                    {
                                        freqKeeper[direction][(storeIndex + sweepNum)*2] = (centerFreq + swgFreqOffset)/1e6;
                                        freqKeeper[direction][(storeIndex + sweepNum)*2+1] = (centerFreq + swgFreqOffset)/1e6;
                                    }
                             }
            
                           
                        }
                        
                        //moves one step to the next piece of the raw digitizer data
                        stepCount++;
                        
                    } //end stepIndex loop
                    
                } //end bandIndex loop
            
            } // end loop sweep
                    
            // S parameters measured         [d][c][p]     [d][c][p]
            if(direction == 0)
            {        
                S11meas = MATH.ComplexDivide(reflected, incident);
                S21meas = MATH.ComplexDivide(transmit, incident);      
            }
            
            else
            {
                S22meas = MATH.ComplexDivide(reflected, incident);
                S12meas = MATH.ComplexDivide(transmit, incident);
            }
        } // end loop direction
    
        if (REDDRAGONDebugActive) 
        {
            REDDRAGON_DEBUG(RF_DEBUG_INFO, "------------------\nMeasured Freqs of values stored in final data:\n", freqCount);
            for (int dir = 0; dir < 2; dir++) //direction
            {
                for (int i = 0; i < freqKeeper[dir].GetSize(); i++)
                    REDDRAGON_DEBUG(RF_DEBUG_INFO, "freq[%d][%d] = %0.3fMHz\n", dir, i, freqKeeper[dir][i]);
            }
        }
    
        if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Read data for %d frequencies \n", freqCount/2);
    
        // calculate raw measurement
       // if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Reflected Array %d entries, Incident Array %d entries\n", reflected.GetSize(), incident.GetSize());
        
 
        //FloatS1D raw = MATH.ComplexDivide(reflected, incident);
    
        
    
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
        if (REDDRAGONSweptMeasureReadData->m_data_mode == RF_DATA_CALIBRATED) 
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
            
            // Iterate over center offset sweeps - if freq step is <250KHz, we must run multiple passes with an offset to get the data
            for (int sweepNum=0; sweepNum < REDDRAGONSweptMeasureReadData->numSweepsRequired; sweepNum++)
            {
                int sweepOffset = REDDRAGONSweptMeasureReadData->FreqOffsets[sweepNum];
                
                // loop center freq
                for( int bandIndex = 0; bandIndex < REDDRAGONSweptMeasureReadData->m_numCenterFreqs; ++bandIndex) 
                {
                    double centerFreq = REDDRAGONSweptMeasureReadData->m_centerFreqs[bandIndex] + sweepOffset;
                    
                    double overlay_rf_gain_nominal1 = 0.0, overlay_rf_gain_nominal2 = 0.0;
                    if (insertionLookup)
                    {
                        overlay_rf_gain_nominal1 = insertionLookup->getInsertionLoss(resource, centerFreq) * -1;
                            
                        overlay_rf_gain_nominal2 = insertionLookup->getInsertionLoss(resource2, centerFreq) * -1;
                    }  
                                    
                    RF_RCV_PATH path1;
                    RF_RCV_PATH path2;
                    
                    //if path is locked get it from cache (this should only be used by verify), otherwise calculate it based on freq and level
                    if(REDDRAGONPathMode->GetCache(instance) == RF_PATH_LOCKED || REDDRAGONPathMode->GetCache(instance2) == RF_PATH_LOCKED)
                    {
                        path1 = REDDRAGONReceivePath->GetCache(instance);
                        path2 = REDDRAGONReceivePath->GetCache(instance2);
                        
                        //make sure we only use path 6 and 7 for keys
                        if(path1 == RF_RCV_PATH_8)
                            path1 = RF_RCV_PATH_6;
                        else if(path1 == RF_RCV_PATH_9)
                            path1 = RF_RCV_PATH_7;
                        //path2
                        if(path2 == RF_RCV_PATH_8)
                            path2 = RF_RCV_PATH_6;
                        else if(path2 == RF_RCV_PATH_9)
                            path2 = RF_RCV_PATH_7;       
                    }
                    else
                    {
                        double level1 = REDDRAGONMeasureLevel->GetCache(instance);                    
                        path1 = REDDRAGON_DATA::GetMeasurePath(RF_INCIDENT, centerFreq, true, level1 + overlay_rf_gain_nominal1, false, RF_PERFORMANCE_HIGH_LINEARITY);
                        
                        //port 2 is output so we add dut gain to it     
                        double level2 = REDDRAGONMeasureLevel->GetCache(instance2);               
                        path2 = REDDRAGON_DATA::GetMeasurePath(RF_INCIDENT, centerFreq, true, level2 + overlay_rf_gain_nominal2, false, RF_PERFORMANCE_HIGH_LINEARITY);
                        
                        if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\nREAD port paths - Center Freq: %0.3f MHz, port1 path: %d, port2 path: %d\n", (centerFreq)/1e6, (int)path1, (int)path2);
                        if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "port1 level: %f, port2 level: %f\n\n", level1, level2);
                    }
                    
                    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\n-------------------------------------------------\nReading  BandIndex %d, in %d steps (cf = %0.3fMHz)\n", bandIndex, REDDRAGONSweptMeasureReadData->m_bandStepCounts[bandIndex], centerFreq / 1e6);
                    //loop number of measurements for that center freq
                    for (int stepIndex = 0; stepIndex < REDDRAGONSweptMeasureReadData->m_bandStepCounts[bandIndex]; ++stepIndex) 
                    {
                    
                        // RINGING- if it's a duplicate step (from performing multiple measurements to resolve the ringing in the 68.25MHz band)
                        // skip this, we already calculated the error for that freq
                        if (stepIndex > 0 && REDDRAGONSweptMeasureReadData->m_bandStepData[bandIndex][stepIndex - 1] == REDDRAGONSweptMeasureReadData->m_bandStepData[bandIndex][stepIndex])
                            continue;
                    
                        for(int dual = 0; dual < 2; ++dual)
                        {            
                           //index of the rfFreq 
                            int freqIndex; 
                            //index to map each rfFreq to its corresponding center freq. represents how many 250kHz steps each rfFreq is away from the center freq.
                            unsigned int ddcIndex; 
            
                            if(dual == 0)
                            {                        
                                freqIndex = REDDRAGONSweptMeasureReadData->m_freqIndex[bandIndex][stepIndex].first + sweepNum;
                            
                                //if right side band, use the right side index
                                if(REDDRAGONSweptMeasureReadData->m_bandPosition[bandIndex][stepIndex] == 1)
                                    ddcIndex = REDDRAGONSweptMeasureReadData->m_bandStepData[bandIndex][stepIndex] + 380;
                                else
                                    //can't use negative calfactors, so map low side bands from 0-380 (center at 380)
                                    ddcIndex = 380 - REDDRAGONSweptMeasureReadData->m_bandStepData[bandIndex][stepIndex];   
                            }    
                            else
                            {       
                                freqIndex = REDDRAGONSweptMeasureReadData->m_freqIndex[bandIndex][stepIndex].second;
                                //if right side index is 0, this is center freq which is not dual band, skip it
                                if(freqIndex == 0) continue; 
                                freqIndex += sweepNum;
                                //can't use negative calfactors, so map high side bands from 381-760
                                ddcIndex = REDDRAGONSweptMeasureReadData->m_bandStepData[bandIndex][stepIndex] + 380;
                            }
                            
                            //if storeIndex + sweep Offset would try to populate beyond size of result array,
                            //skip it (this happens when freqStep < 250KHz, the sweep loop might set an offset that goes beyond stopFreq
                            if(freqIndex >= numFreqs) continue; 
                            
                            //each key can only hold 8 bits, but since our ddcIndex goes up to decimal 760, we need 10 bits to
                            //store the entire key, so shift the most significant 2 bits into the first key, and the least
                            //significant 8 bits into the second key.
                            unsigned short MSBIndex = (ddcIndex >> 8) & 0x3;
                            unsigned short LSBIndex = ddcIndex & 0xFF;
                            
                            double rfFreq = REDDRAGONSweptMeasureReadData->m_frequencies[freqIndex];
                            
                                       
                               
                            
                            double* one_port_terms1 = REDDRAGONReadCalFactors->Get(REDDRAGON_SWEPT_ONE_PORT_ERROR_TERM, port, path1, MSBIndex, LSBIndex, 0, 0, 0, 0, centerFreq, false, NULL, true, NULL, resource);
                            if (one_port_terms1)
                            {
                                // debug
                                if (REDDRAGONDebugActive)
                                    REDDRAGON_DEBUG(RF_DEBUG_INFO, "(%d,%d,%d,%d,%f) e00=[%f][%f] e11=[%f][%f] e10e01=[%f][%f]\n", port, path1, MSBIndex, LSBIndex, centerFreq,
                                                            one_port_terms1[0], one_port_terms1[1], one_port_terms1[2], one_port_terms1[3], one_port_terms1[4], one_port_terms1[5]);
            
                                // save error onePortTerms                            
                                e00[freqIndex*2] = one_port_terms1[0];
                                e00[freqIndex*2 + 1] = one_port_terms1[1];
                                e11[freqIndex*2] = one_port_terms1[2];
                                e11[freqIndex*2 + 1] = one_port_terms1[3];
                                e10e01[freqIndex*2] = one_port_terms1[4];
                                e10e01[freqIndex*2 + 1] = one_port_terms1[5];
                            }
            
                            // read cal factors for paired_port
                            double* one_port_terms2 = REDDRAGONReadCalFactors->Get(REDDRAGON_SWEPT_ONE_PORT_ERROR_TERM, paired_port, path2, MSBIndex, LSBIndex, 0, 0, 0, 0, centerFreq, false, NULL, true, NULL, resource2);
                            if (one_port_terms2)
                            {
                                // debug
                                if (REDDRAGONDebugActive)
                                    REDDRAGON_DEBUG(RF_DEBUG_INFO, "(%d,%d,%d,%d,%f) e33=[%f][%f] e22r=[%f][%f] e23e32=[%f][%f]\n", paired_port, path2, MSBIndex, LSBIndex, centerFreq,
                                                            one_port_terms2[0], one_port_terms2[1], one_port_terms2[2], one_port_terms2[3], one_port_terms2[4], one_port_terms2[5]);
            
                                // save error terms                            
                                e33[freqIndex*2] = one_port_terms2[0];
                                e33[freqIndex*2 + 1] = one_port_terms2[1];
                                e22r[freqIndex*2] = one_port_terms2[2];
                                e22r[freqIndex*2 + 1] = one_port_terms2[3];
                                e23e32[freqIndex*2] = one_port_terms2[4];
                                e23e32[freqIndex*2 + 1] = one_port_terms2[5];
                            }
            
                            // read two port cal factors
                            double* two_port_terms = REDDRAGONReadCalFactors->Get(REDDRAGON_SWEPT_TWO_PORT_ERROR_TERM, port, paired_port, path1, path2, MSBIndex, LSBIndex, 0, 0, centerFreq, false, NULL, true, NULL, resource, resource2);
                            if (two_port_terms)
                            {
                                // debug
                                if (REDDRAGONDebugActive)
                                    REDDRAGON_DEBUG(RF_DEBUG_INFO, "(%d,%d,%d,%d,%f) e30=[%f][%f] e03=[%f][%f] e22=[%f][%f] e10e32=[%f][%f] e11r=[%f][%f] e23e01=[%f][%f]\n", port, paired_port, path1, path2,
                                                            rfFreq, two_port_terms[0], two_port_terms[1], two_port_terms[2], two_port_terms[3], two_port_terms[4], two_port_terms[5], two_port_terms[6],
                                                            two_port_terms[7], two_port_terms[8], two_port_terms[9], two_port_terms[10], two_port_terms[11]);
            
                                // save error terms
                                e30[freqIndex*2] = two_port_terms[0];
                                e30[freqIndex*2 + 1] = two_port_terms[1];
                                e03[freqIndex*2] = two_port_terms[2];
                                e03[freqIndex*2 + 1] = two_port_terms[3];
                                e22[freqIndex*2] = two_port_terms[4];
                                e22[freqIndex*2 + 1] = two_port_terms[5];
                                e10e32[freqIndex*2] = two_port_terms[6];
                                e10e32[freqIndex*2 + 1] = two_port_terms[7];
                                e11r[freqIndex*2] = two_port_terms[8];
                                e11r[freqIndex*2 + 1] = two_port_terms[9];
                                e23e01[freqIndex*2] = two_port_terms[10];
                                e23e01[freqIndex*2 + 1] = two_port_terms[11];
                            }
                        }// for dual tone
                    }// for step index
                }// for band index
            }
            // create a complex array of one
			FloatS1D one(numFreqs * 2, 0.0);
			for (unsigned long real_index = 0; real_index < (unsigned long)one.GetSize(); real_index += 2)
				one[real_index] = 1.0;

			// calculate actual S-parameters
			FloatS1D s11 = MATH.ComplexDivide(S11meas - e00, e10e01);   // (S11m - e00) / e10e01
			FloatS1D s22 = MATH.ComplexDivide(S22meas - e33, e23e32);   // (S22m - e33) / e23e32
			FloatS1D s21 = MATH.ComplexDivide(S21meas - e30, e10e32);   // (S21m - e30) / e10e32
			FloatS1D s12 = MATH.ComplexDivide(S12meas - e03, e23e01);   // (S12m - e03) / e23e01
			
			
			//if simulator, values won't be populated, need to resize
			if (!s11.GetSize())
                s11.Resize(numFreqs * 2, 0.0);
            if (!s22.GetSize())
                s22.Resize(numFreqs * 2, 0.0);
            if (!s21.GetSize())
                s21.Resize(numFreqs * 2, 0.0);
         			if (!s12.GetSize())
                s12.Resize(numFreqs * 2, 0.0);
                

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
    
            //if simulator, values won't be populated, need to resize
			if (S11act.GetSize())
                S11act.Resize(numFreqs * 2, 0.0);
            if (!S22act.GetSize())
                S22act.Resize(numFreqs * 2, 0.0);
            if (!S21act.GetSize())
                S21act.Resize(numFreqs * 2, 0.0);
         			if (!S12act.GetSize())
                S12act.Resize(numFreqs * 2, 0.0);
            
    
        } // end if calibrated
        
        //interpolated s parameters
        FloatS1D S11raw, S21raw, S12raw, S22raw;
        
        FloatS1D S11cal, S21cal, S12cal, S22cal;
        
        if(REDDRAGONSweptMeasureReadData->m_grid_mode == RF_SWEPT_DEFAULT_FREQ_GRID)
        {
#if 0
            //use this to save .s1p plots of the fixed measurement before it gets interpolated to the requested output
            string folder = "/tmp/s2ps_interpolated";
            if(!opendir(folder.c_str()))
                mkdir(folder.c_str(), (S_IRWXO | S_IRWXG | S_IRWXU));
            
            double startFreq = REDDRAGONSwept2PortMeasureSetup->m_startFreq, stopFreq = REDDRAGONSwept2PortMeasureSetup->m_stopFreq;
            
            std::stringstream stream;
            stream << std::fixed  << startFreq/1e6;
            string start = stream.str();
            
            std::stringstream stream2;
            stream2 << std::fixed  << stopFreq/1e6;
            string stop = stream2.str();
            
            folder += "/" + start + "to" + stop + "MHz_pre-interpolated.s2p";

            FILE *meas = fopen(folder.c_str(), "w");
            if(!meas)
            {
                printf("Unable to open file. DONE!\n");
                return;
            }    
            fprintf(meas, "# HZ  S  RI  R  50\n");
            
            if (REDDRAGONSweptMeasureReadData->m_data_mode == RF_DATA_RAW) 
                for(int i = 0; i < S11meas.GetSize()/2; ++i)
                    fprintf(meas, "%f  %f  %f  %f  %f  %f  %f  %f  %f\n",  REDDRAGONSweptMeasureReadData->m_frequencies[i], S11meas[i * 2], S11meas[i * 2 + 1], S21meas[i * 2], S21meas[i * 2 + 1], S12meas[i * 2], S12meas[i * 2 + 1], S22meas[i * 2], S22meas[i * 2 + 1]);
            else
                for(int i = 0; i < S11act.GetSize()/2; ++i)
                    fprintf(meas, "%f  %f  %f  %f  %f  %f  %f  %f  %f\n",  REDDRAGONSweptMeasureReadData->m_frequencies[i], S11act[i * 2], S11act[i * 2 + 1], S21act[i * 2], S21act[i * 2 + 1], S12act[i * 2], S12act[i * 2 + 1], S22act[i * 2], S22act[i * 2 + 1]);
            
            fclose(meas);
#endif            
            
            
            if(REDDRAGONSweptMeasureReadData->m_data_mode == RF_DATA_RAW)
            {
                REDDRAGON_DATA::InterpolateSweptMeasurement(REDDRAGONSweptMeasureReadData->m_frequencies, S11meas, REDDRAGONSwept2PortMeasureSetup->m_startFreq, REDDRAGONSwept2PortMeasureSetup->m_stopFreq, REDDRAGONSwept2PortMeasureSetup->m_freqStep, S11raw);
                REDDRAGON_DATA::InterpolateSweptMeasurement(REDDRAGONSweptMeasureReadData->m_frequencies, S21meas, REDDRAGONSwept2PortMeasureSetup->m_startFreq, REDDRAGONSwept2PortMeasureSetup->m_stopFreq, REDDRAGONSwept2PortMeasureSetup->m_freqStep, S21raw);
                REDDRAGON_DATA::InterpolateSweptMeasurement(REDDRAGONSweptMeasureReadData->m_frequencies, S12meas, REDDRAGONSwept2PortMeasureSetup->m_startFreq, REDDRAGONSwept2PortMeasureSetup->m_stopFreq, REDDRAGONSwept2PortMeasureSetup->m_freqStep, S12raw);
                REDDRAGON_DATA::InterpolateSweptMeasurement(REDDRAGONSweptMeasureReadData->m_frequencies, S22meas, REDDRAGONSwept2PortMeasureSetup->m_startFreq, REDDRAGONSwept2PortMeasureSetup->m_stopFreq, REDDRAGONSwept2PortMeasureSetup->m_freqStep, S22raw);
            }
            else
            {
                REDDRAGON_DATA::InterpolateSweptMeasurement(REDDRAGONSweptMeasureReadData->m_frequencies, S11act, REDDRAGONSwept2PortMeasureSetup->m_startFreq, REDDRAGONSwept2PortMeasureSetup->m_stopFreq, REDDRAGONSwept2PortMeasureSetup->m_freqStep, S11cal);
                REDDRAGON_DATA::InterpolateSweptMeasurement(REDDRAGONSweptMeasureReadData->m_frequencies, S21act, REDDRAGONSwept2PortMeasureSetup->m_startFreq, REDDRAGONSwept2PortMeasureSetup->m_stopFreq, REDDRAGONSwept2PortMeasureSetup->m_freqStep, S21cal);
                REDDRAGON_DATA::InterpolateSweptMeasurement(REDDRAGONSweptMeasureReadData->m_frequencies, S12act, REDDRAGONSwept2PortMeasureSetup->m_startFreq, REDDRAGONSwept2PortMeasureSetup->m_stopFreq, REDDRAGONSwept2PortMeasureSetup->m_freqStep, S12cal);
                REDDRAGON_DATA::InterpolateSweptMeasurement(REDDRAGONSweptMeasureReadData->m_frequencies, S22act, REDDRAGONSwept2PortMeasureSetup->m_startFreq, REDDRAGONSwept2PortMeasureSetup->m_stopFreq, REDDRAGONSwept2PortMeasureSetup->m_freqStep, S22cal);
            }
            
            //in default grid mode, set numFreqs back to user requested frequencies before populating (instead of number of actual frequencies used to measure,
            // which could be more or less than user freqs). Interpolation above will convert the actual measured freqs into desired user freqs
            numFreqs = REDDRAGONSweptNumRequestedFreqs->GetCache();
        }
        else
        {
            S11raw = S11meas;
            S21raw = S21meas;
            S12raw = S12meas;
            S22raw = S22meas;
            
            S11cal = S11act;
            S21cal = S21act;
            S12cal = S12act;
            S22cal = S22act;
        }
        
        if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Populating data with final results \n");
        
        
        // double totalSum(0);
        // double getCalPointsSum(0);
        // double assignMatricesSum(0);
        // double matrixMathSum(0);

        // calculate and store results
		double* p_data = RFS::MATH::S1DRef(value[site][pin_index]);
        std::vector<RFS::SimpleMatrix> results;
        results.reserve(numFreqs);

        // raw
        //double results[8];
        if (REDDRAGONSweptMeasureReadData->m_data_mode == RF_DATA_RAW)
        {
            for (int index = 0; index < (numFreqs * 2); index += 2)
            {
                // putting s21 before s12 to match unison return format
                auto s2p = RFS::SimpleMatrix();
                s2p[0] = { S11raw[index], S11raw[index+1] };
                s2p[1] = { S21raw[index], S21raw[index+1] };
                s2p[2] = { S12raw[index], S12raw[index+1] };
                s2p[3] = { S22raw[index], S22raw[index+1] };

                results.push_back(s2p);
            }
        }
        else 
        {
            for (int index = 0; index < (numFreqs * 2); index += 2)
            {
                // putting s21 before s12 to match unison return format
                auto s2p = RFS::SimpleMatrix();
                s2p[0] = { S11cal[index], S11cal[index+1] };
                s2p[1] = { S21cal[index], S21cal[index+1] };
                s2p[2] = { S12cal[index], S12cal[index+1] };
                s2p[3] = { S22cal[index], S22cal[index+1] };

                results.push_back(s2p);
            }

            if(uCal)
            {
                

                auto startFreq = REDDRAGONSwept2PortMeasureSetup->m_startFreq;
                auto stepFreq = REDDRAGONSwept2PortMeasureSetup->m_freqStep;

                for(int index = 0; index < numFreqs; ++index)
                {
                    //LTXC::Cosmos::CpuTickTime time0;
                    auto freq = startFreq + stepFreq * static_cast<double>(index);
                    
                    // get S terms from s2p user cal file
                    FloatS1D s11p1 = uCal->GetRIPair(port, freq, RF_S11);
                    FloatS1D s21p1 = uCal->GetRIPair(port, freq, RF_S21);
                    FloatS1D s12p1 = uCal->GetRIPair(port, freq, RF_S12);
                    FloatS1D s22p1 = uCal->GetRIPair(port, freq, RF_S22);
                    
                    FloatS1D s11p2 = uCal->GetRIPair(paired_port, freq, RF_S11);
                    FloatS1D s21p2 = uCal->GetRIPair(paired_port, freq, RF_S21);
                    FloatS1D s12p2 = uCal->GetRIPair(paired_port, freq, RF_S12);
                    FloatS1D s22p2 = uCal->GetRIPair(paired_port, freq, RF_S22);
                    //LTXC::Cosmos::CpuTickTime time1;

                    auto port1_s2p = RFS::SimpleMatrix();
                    port1_s2p[0] = { s11p1[0], s11p1[1] };
                    port1_s2p[1] = { s12p1[0], s12p1[1] };
                    port1_s2p[2] = { s21p1[0], s21p1[1] };
                    port1_s2p[3] = { s22p1[0], s22p1[1] };

                    auto port2_s2p = RFS::SimpleMatrix();
                    port2_s2p[0] = { s22p2[0], s22p2[1] };
                    port2_s2p[1] = { s21p2[0], s21p2[1] };
                    port2_s2p[2] = { s12p2[0], s12p2[1] };
                    port2_s2p[3] = { s11p2[0], s11p2[1] };

                    // Watch out!! S21 and S12 are swapped in results
                    // swapping to matrix row format for calculations
                    auto fullPath = RFS::SimpleMatrix();
                    fullPath[0] = results[index][0];
                    fullPath[1] = results[index][2];
                    fullPath[2] = results[index][1];
                    fullPath[3] = results[index][3];

                    //LTXC::Cosmos::CpuTickTime time2;

                    auto resultMatrixFromUcal = RFS::MATH::deembedS2p(port1_s2p, fullPath, port2_s2p);

                    results[index][0] = resultMatrixFromUcal[0];
                    results[index][1] = resultMatrixFromUcal[2];
                    results[index][2] = resultMatrixFromUcal[1];
                    results[index][3] = resultMatrixFromUcal[3];

                    //LTXC::Cosmos::CpuTickTime timeEnd;

                    // double total = timeEnd.time(time0);
                    // double getCalPoints = time1.time(time0);
                    // double assignMatrices = time2.time(time1);
                    // double matrixMath = timeEnd.time(time2);

                    // totalSum += total;
                    // getCalPointsSum += getCalPoints;
                    // assignMatricesSum += assignMatrices;
                    // matrixMathSum += matrixMath;
                }
                
            }
        }

        
        
        
        for (auto &frequencySParams : results)
        {

            for(auto &sparam : frequencySParams)
            {
                // get each pair
                double r = std::real(sparam);
                double i = std::imag(sparam);
                double ss = r * r + i * i;

                // calculate results based on type requested
                switch(REDDRAGONSweptMeasureReadData->m_result_type)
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

                    default: break;
                }//switch
            }

		}// for frequency  

        // std::cout << "Total Deembed Time = " << totalSum << std::endl;
        // std::cout << "Get Cal Points Time = " << getCalPointsSum<< std::endl;
        // std::cout << "Assign Matrix Time = " << assignMatricesSum << std::endl;
        // std::cout << "Matrix Math Time = " << matrixMathSum << std::endl;
		    
    } // end loop pins
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_WIDEBAND_IQ_MODE_READ::Read
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_WIDEBAND_IQ_MODE_READ::Read(BoolS& mode)
{
    bool lastmode = false;
    unsigned numgens(REDDRAGONHW->getMaxGeneratorId()+1);
    bool split = REDDRAGONSM->IsSplit();
    //Get wideband IQ mode
    for (RF_GENERATOR generator = RF_GENERATOR_1; generator <= (split ? RF_GENERATOR_1 : numgens); ++generator) 
    {
        RFGenWrapper *gWrap(REDDRAGONHW->GetGenerator(generator));
        if (!gWrap)
            continue;
        mode = gWrap->rfsGen()->IQWidebandMode();
        //Check all active generators' mode in GEN_PER_PORT
        if(!split && (generator > RF_GENERATOR_1) && (lastmode != mode)) UTL_ReportWarning("Warning: Not all generators are in the same wideband IQ mode.");
        lastmode = mode;
    }
    REDDRAGONReadWidebandIQMode->SetCache(mode);
}

void UTL_REDDRAGON_PR_VECTOR_2PORT_MEASURE_READ::FrequencyCorrect(FloatS1D &cplxArray, const FloatS &sampleRate, const FloatS &frequencyError)
{
    UnsignedS sizeC = cplxArray.GetSize();
    UnsignedS size  = sizeC / 2;
    FloatS1D  ramp(size);
    FloatS1D  cplxCorrect(sizeC);
    FloatS    offset = 0.0;
    FloatS    gain   = (-2.0 * M_PI * frequencyError) / sampleRate;
    VP.GenerateRamp(offset, gain, ramp, 1, size);
    CosSin(ramp, cplxCorrect);
    cplxArray = MATH.ComplexMultiply(cplxArray, cplxCorrect);
}

void UTL_REDDRAGON_PR_VECTOR_2PORT_MEASURE_READ::CosSin(const FloatS1D &in_ary, FloatS1D &cplx_out)
{
    UnsignedS in_size = in_ary.GetSize();
    if (cplx_out.GetSize() != in_size)
        cplx_out.Resize(in_size * 2);

    VP.Cos(in_ary, 1, cplx_out, 2, in_size);
    VP.Sin(in_ary, 1, cplx_out.Slice(1, in_size * 2 - 1), 2, in_size);
}
