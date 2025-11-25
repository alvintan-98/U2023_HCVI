//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// raven_support.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2016-08-10 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// /vobs/idrivers
#include "rf/diag/RFDiag.h"
#include "support_lib/rf/rf_math.h"
#include "rf/raven/raven.h"
#include "rf/raven/raven_debug.h"
#include "rf/raven/raven_properties.h"

// /vobs/ltx_sys
#include "fftw/mathConstants.h"


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace RAVEN;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SUPPORT METHODS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_CONVERTER_RATE::MaxConverterRate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double UTL_RAVEN_PR_CONVERTER_RATE::MaxConverterRate() const
{
	double mini, maxi;
	GetConstraints(mini, maxi);
	return maxi;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_CONVERTER_RATE::MinConverterRate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double UTL_RAVEN_PR_CONVERTER_RATE::MinConverterRate() const
{
	double mini, maxi;
	GetConstraints(mini, maxi);
	return mini;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_MEASURE_START::StartScalar
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_MEASURE_START::StartScalar(const utl_IPinML pins)
{
	// trace
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_INFO, "StartScalar()\n");

	// look for mixed averaging modes
	unsigned short num_pins = pins.GetNumPins();
	bool all_utp = true, all_pwr = true;
	bool utp[num_pins];
	unsigned long averages[num_pins];
	unsigned long max_pwr_averages = 0;
	for (utl_IPinMLIter i_pin = pins.Begin(NO_SITES); !i_pin.End(); i_pin++)
	{
		// get average modes and averages
		int instance = i_pin->GetInstance();
		int pin_index = i_pin->GetPinIndex();
		averages[pin_index] = RAVENAverages->GetCache(instance);
		utp[pin_index] = (RAVENAverageMode->GetCache(instance) == RF_AVERAGE_UTP || averages[pin_index] == 1);
		if (utp[pin_index])
			all_pwr = false;
		else
			all_utp = false;
		if (!utp[pin_index] && averages[pin_index] > max_pwr_averages)
			max_pwr_averages = averages[pin_index];
	}
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_INFO, "  UTP AVERAGE=%s\n    POWER AVERAGE=%s  MAX AVERAGES=%d\n", all_utp ? "YES" : "NO", all_pwr ? "YES" : "NO", max_pwr_averages);

	// if utp averaging on some pins (or no averaging)
	PinML dig_pins = RAVENSM->GetDIGPins();
	PinML utp_dig_pins, pwr_dig_pins;
	if (!all_utp && !all_pwr)
	{
		for (unsigned short pin_index = 0; pin_index < num_pins; pin_index++)
			if (utp[pin_index])
				utp_dig_pins += dig_pins[pin_index];
			else
				pwr_dig_pins += dig_pins[pin_index];
	}

	// if utp averaging on all pins (or no averaging)
	else if (all_utp)
		utp_dig_pins = dig_pins;

	// if utp averaging on all pins (or no averaging)
	else if (all_pwr)
		pwr_dig_pins = dig_pins;

	// enable FIR filter
	BoolM1D enable_fir(num_pins, false);
	utl_IPinMLIter i_pin;
	utl_IRWBoolM1DIter i_enable_fir(enable_fir, i_pin);
	for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
	{
		int instance = i_pin->GetInstance();
		bool fir = RAVENFIRFilter->GetCache(instance);
		*i_enable_fir = RAVENFIRFilter->GetCache(instance);
		RAVENFIRFilterCopy->SetCache(instance, *i_enable_fir);
		RAVENFIRFilter->SetCache(instance, false);
	}
	RAVENDSPPM->WriteProperty(UTL_DSP_PR_FIR_FILTER, dig_pins, enable_fir);
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_INFO, "  FIR FILTER: %s\n", enable_fir.AnyEqual(true) ? "ENABLED" : "DISABLED");

	// wait for hardware to be ready
	RAVENDM->WaitForSystem();

	// if utp averaging (or no averaging)
	if (!all_pwr)
		RAVENDSPPM->WriteProperty(UTL_DSP_PR_START, dig_pins, 1);

	// if power averaging
	if (!all_utp)
	{
		// get # of pins
		unsigned short pwr_num_pins = pwr_dig_pins.GetNumPins();

		// waveform (make sure pointer is NULL)
		UTL_DSP_WAVEFORM* waveform[pwr_num_pins];
		for (unsigned short pin_index = 0; pin_index < pwr_num_pins; pin_index++)
			waveform[pin_index] = NULL;

		// local storage per pin
		double sample_rate[pwr_num_pins];
		bool bcomplex[pwr_num_pins];
		unsigned long samples[pwr_num_pins];
		unsigned long td_size[pwr_num_pins];
		unsigned long fd_size[pwr_num_pins];
		unsigned long modulo[pwr_num_pins];

		// average averages
		for (unsigned long average = 0; average < max_pwr_averages; average++)
		{
			// start capture
			RAVENDSPPM->WriteProperty(UTL_DSP_PR_START, pwr_dig_pins, 1);

			// wait for capture to finish
			BoolM1D timeout(pwr_num_pins);
			RAVENDSPPM->GetProperty(UTL_DSP_PR_WAIT, pwr_dig_pins, timeout);
			if (timeout.AnyEqual(true))
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Capture not started or not done yet", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
				return;
			}

			// get internal version of dig pins
			utl_IPinML i_dig_pins = UTL_GetInternalPinML(dig_pins);

			// average all pins
			for (utl_IPinMLIter i_pin = pins.Begin(NO_SITES), i_dig_pin = i_dig_pins.Begin(); !i_pin.End(); i_pin++, i_dig_pin++)
			{
				// get pin info
				int instance = i_pin->GetInstance();
				int pin_index = i_pin->GetPinIndex();

				// get info for each pin (only once)
				if (average == 0)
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
					bcomplex[pin_index] = RAVENDownConversion->GetCache(instance);
					samples[pin_index] = RAVENSamples->GetCache(instance);

					// calculate actual capture offset and td_size
					td_size[pin_index] = samples[pin_index] * (bcomplex[pin_index] ? 2 : 1);
					fd_size[pin_index] = td_size[pin_index] / 2 + (bcomplex[pin_index] ? 0 : 1);

					// get undersampling factor
					modulo[pin_index] = RFS::MATH::ResequencingModulo(sample_rate[pin_index], RAVENConverterRate->MaxConverterRate(), samples[pin_index], bcomplex[pin_index]);

					// resize internal fft storage and clear it for summing
					RAVENFrequencyDomainRead->m_fd_data_m1d[pin_index].Resize(fd_size[pin_index]);
					RAVENFrequencyDomainRead->m_fd_data_m1d[pin_index] = 0.0;

					// debug
					if (RAVENDebugActive)
						RAVEN_DEBUG(RF_DEBUG_INFO, "  INDEX=%d WAVE=%s RATE=%f COMPLEX=%d SAMPLES=%ld SIZE=%ld MODULO=%d\n", pin_index, (const char*)wave, sample_rate[pin_index],
												bcomplex[pin_index], samples[pin_index], td_size[pin_index], modulo[pin_index]);
				}

				// read data from digitizer
				m_td_data.Resize(1, td_size[pin_index]);
				RAVENTimeDomainRead->ReadRaw(dig_pins[pin_index], waveform[pin_index], 0, td_size[pin_index], m_td_data);

				// resequence data if undersampling
				if (modulo[pin_index] > 1)
				{
					FloatM1D m1d = m_td_data[0];
					RFS::MATH::ResequenceData(modulo[pin_index], td_size[pin_index], m1d);
					m_td_data.SetValue(0, m1d);
				}

				// apply hann window if asynchronous
				if (RAVENSyncMode->GetCache() == RF_SYNC_MODE_ASYNCHRONOUS)
				{
					FloatM1D m1d = m_td_data[0];
					RFS::MATH::ApplyHannWindow(td_size[pin_index], bcomplex[pin_index], m1d);
					m_td_data.SetValue(0, m1d);
				}

				// perform fft and sum it (into internal storage)
				RAVENFrequencyDomainRead->m_fd_data_m1d[pin_index] += RFS::MATH::FFT(true, bcomplex[pin_index], m_td_data[0]);
			}
		}

		// average all pins
		for (unsigned short pin_index = 0; pin_index < num_pins; ++pin_index)
		{
			RAVENFrequencyDomainRead->m_fd_data_m1d[pin_index] /= FloatM(averages[pin_index]);
			if (RAVENDebugActive)
				RFS::MATH::ArrayDump("FD:PWR", RAVENFrequencyDomainRead->m_fd_data_m1d[pin_index]);
		}
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_MEASURE_START::StartNoise
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_MEASURE_START::StartNoise(const utl_IPinML pins, const bool termination)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_INFO, "StartNoise()\n");

	// get dig pins
	PinML dig_pins = RAVENSM->GetDIGPins();

	// get secondary internal pins
	utl_IPinML src_pins = UTL_GetInternalPinML(RAVENNoiseMeasureSetup->m_pins);

	// calculate capture execution time (+10%)
	double capture = (double)RAVEN_NOISE_SAMPLES / RAVEN_NOISE_SAMPLE_RATE * 1.1;

	// get # of averages
	unsigned long averages = RAVENDigMeasureSetup->m_averages;

	// start digitizer
	if (!((averages == 1) && termination))
		RAVENDSPPM->WriteProperty(UTL_DSP_PR_START, dig_pins, 1);

	// run for hot (only for Y factor) and cold (for both)
	for (RF_NOISE_SOURCE noise = (termination ? RF_NOISE_OFF : RF_NOISE_ON); noise <= RF_NOISE_OFF; ++noise)
	{
		// setup noise source
		RAVENNoiseSource->Write(src_pins, RFNoiseSourceM1D(src_pins.GetNumPins(), noise));

		// hardware dump
		//if (RAVENDebugActive)
			RAVENHW->Dump();

		// wait for hardware to be ready
		RAVENDM->WaitForSystem();

		// loop averages
                //std::cout<<"Raven_support.cpp. Averages: " << averages <<std::endl;
		for (unsigned long average = 0; average < averages; average++)
		{
			RAVENDSPPM->WriteProperty((termination && (averages == 1) ? UTL_DSP_PR_START : UTL_DSP_PR_GENERATE_TRIGGERS), dig_pins, 1);
			// wait for capture to complete
			if (!(average == (averages - 1) && noise == RF_NOISE_OFF))
				TIME.Wait(capture);
		}
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_MEASURE_START::StartVector1Port
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_MEASURE_START::StartVector1Port(const utl_IPinML pins)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_INFO, "StartVector1Port()\n");

	// enable clocks until the end and disable system delays
	RAVENHW->EnableSBCClock(true);
	bool system_delays = RAVENDM->GetAnonymousSystemDelays();
	if (system_delays)
		RAVENDM->DisableAnonymousSystemDelays();

	// get number of pins and frequencies
	unsigned short num_pins = pins.GetNumPins();
	unsigned long frequencies = PRS->VectorMeasureReadData()->_frequencies.GetSize();

	// get setup data
	unsigned long numRatioLoops = RAVENVector1PortMeasureSetup->m_ratio_averages;

	// save ports and generators
	int instance[8];
	RF_PORT port[8];
	RF_GENERATOR generator[8];
	double src_level[8];
	unsigned short num_ports = 0;
	utl_IPinMLIter i_pin;
	utl_IRFloatM1DIter i_level(RAVENVector1PortMeasureSetup->m_level, i_pin);
	for (i_pin = pins.Begin(); !i_pin.End(); ++i_pin, num_ports++)
	{
	  instance[num_ports] = i_pin->GetInstance();
		port[num_ports] = (RF_PORT)i_pin->GetBoardChannel();
		generator[num_ports] = RAVENSM->GetGenerator(port[num_ports], RF_TONE_1);
		src_level[num_ports] = *i_level;
	}

	// setup hardware (use first frequency)
	FloatM1D frequency_m1d(num_pins, PRS->VectorMeasureReadData()->_frequencies[0]);
	RAVENSourceSetup->Write(pins, UTL_RF_SOURCE_STRUCT(UTL_RF_SOURCE_PATH_TASK, RAVENVector1PortMeasureSetup->m_level, frequency_m1d, UTL_VOID, UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, RF_SRC_PATH_19));
	RAVENUserMeasureSetup->Write(pins, UTL_RF_USER_MEASURE_STRUCT(UTL_RF_VECTOR_1PORT_MEASURE_SETUP_TASK, RF_INCIDENT, RAVENVector1PortMeasureSetup->m_level, frequency_m1d, UnsignedM1D(num_pins, 1),
																																-RAVENVector1PortMeasureSetup->m_if_frequency, RF_FILTER_LOW_PASS, FloatM1D(num_pins, 40e6), FloatM1D(num_pins, 0.0), UTL_VOID, 
																																RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, RF_IF_PATH_AUTO, RF_RCV_PATH_UNKNOWN, false));

	// calculate wait time
	double wait_time = RAVENVector1PortMeasureSetup->m_capture_wait / RAVENDigMeasureSetup->m_averages + RAVENVector1PortMeasureSetup->m_capture_wait * 1.1 + 60e-6;

	// arm digitizer
	PinML dig_pins = RAVENSM->GetDIGPins();
	RAVENDSPPM->WriteProperty(UTL_DSP_PR_START, dig_pins, 1);

	// loop all frequencies
	double lo_offset = RAVENLOOffset->GetCache(instance[0]);
	for (unsigned long f = 0; f < frequencies; f++)
	{
		// setup generators
        FloatM1D frequency2_m1d(num_pins, PRS->VectorMeasureReadData()->_frequencies[f]);
        RAVENSourceSetup->Write(pins, UTL_RF_SOURCE_STRUCT(UTL_RF_SOURCE_PATH_TASK, RAVENVector1PortMeasureSetup->m_level, frequency2_m1d, UTL_VOID, UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, RF_SRC_PATH_19));
		double frequency = PRS->VectorMeasureReadData()->_frequencies[f];
		
        // Check to see if Mux DSA is a at max attenuation for freq
        RF_BRICK brick = RAVEN_BRICK_PORT(port[0]);
        bool isMuxDsaMax = (RAVENHW->GetMuxModule(brick)->GetDSA(2) > 0.0 ? true : false);
        PRS->VectorMeasureReadData()->_isMuxDsaMaxAtFreq[f] = isMuxDsaMax;
    
		RAVENHW->SetupLOGenerator(lo_offset, frequency); //, false);


		for ( int loopIdx = 0; loopIdx < numRatioLoops; ++loopIdx)
		{
				// loop for incident and reflected measurements
				for (unsigned short coupler = 0; coupler < 2; coupler++)
				{
					// change coupler
					for (unsigned short n = 0; n < num_ports; n++)
						RAVENHW->GetPortModule(port[n])->SetPortVector(coupler == 0 ? RF_PORT_RCV_MODE_INCIDENT : RF_PORT_RCV_MODE_REFLECTED_SRC, RAVEN_PORT_MOD_PORT(port[n]), -1.0); // we don't want to change the vector dsa - set to negative value
					RAVENDM->QueueUserDelay("RAVEN_COUPLER", 50e-6);

					// wait for hardware to be ready, trigger capture and wait for completion
					RAVENDM->WaitForUser();
					RAVENDSPPM->WriteProperty(UTL_DSP_PR_GENERATE_TRIGGERS, dig_pins, 1);
					RAVENDM->Wait(wait_time);

					// hardware dump
					if (RAVENDebugActive && loopIdx == 0 && f == 0)
					{
						RAVEN_DEBUG(RF_DEBUG_DUMP, "------------------------------------------------------- %s\n    ", coupler == 0 ? "INCIDENT" : "REFLECTED");
						RAVENHW->Dump();
						RAVEN_DEBUG(RF_DEBUG_DUMP, "-------------------------------------------------------\n");
					}
				}
		} // for ( int loopIdx

	} // for (unsigned long f = 0

	// disconnect trigger
	RAVENDSPPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, dig_pins, UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_DISCONNECT_TASK, DSP_TRIGGER_START, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));

	// enable delays back and disable clocks
	if (system_delays)
		RAVENDM->EnableAnonymousSystemDelays();
	RAVENHW->DisableSBCClock(false);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_MEASURE_START::StartVector2Port
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_MEASURE_START::StartVector2Port(const utl_IPinML pins1)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_INFO, "StartVector2Port()\n");

	// enable clocks until the end and disable system delays
	RAVENHW->EnableSBCClock(true);
	bool system_delays = RAVENDM->GetAnonymousSystemDelays();
	if (system_delays)
		RAVENDM->DisableAnonymousSystemDelays();

	// get number of pins and frequencies
	unsigned short num_pins = pins1.GetNumPins();
	unsigned long frequencies = PRS->VectorMeasureReadData()->_frequencies.GetSize();

	// get setup data
	FloatM1D level = RAVENVector2PortMeasureSetup->m_level + RAVENVector2PortMeasureSetup->m_dut_gain;
	FloatM1D if_frequency = -RAVENVector2PortMeasureSetup->m_if_frequency;
	unsigned long numRatioLoops = RAVENVector2PortMeasureSetup->m_ratio_averages;

	// loop pins and save ports in list
	PinML pins[2];
	pins[0] = RAVENSM->GetPins(RF_SETUP_MEASURE, 0);
	pins[1] = RAVENSM->GetPins(RF_SETUP_MEASURE, 1);
	utl_IPinML ipins[2];
	ipins[0] = UTL_GetInternalPinML(pins[0]); //pins1;
	ipins[1] = UTL_GetInternalPinML(pins[1]);
	int instance;
	RF_PORT port[2][4];
	double src_level[4];
	unsigned short num_pairs;
	utl_IPinMLIter i_pin[2];
	utl_IRFloatM1DIter i_level(RAVENVector2PortMeasureSetup->m_level, i_pin[0]);
	for (num_pairs = 0, i_pin[0] = ipins[0].Begin(), i_pin[1] = ipins[1].Begin(); !i_pin[0].End(); i_pin[0]++, i_pin[1]++, num_pairs++)
	{
	  if (num_pairs == 0)
	    instance = i_pin[0]->GetInstance();
		port[0][num_pairs] = (RF_PORT)i_pin[0]->GetBoardChannel();
		port[1][num_pairs] = (RF_PORT)i_pin[1]->GetBoardChannel();
		src_level[num_pairs] = *i_level;
	}
	double lo_offset = RAVENLOOffset->GetCache(instance);

	// calculate wait times
	double capture_wait = RAVENVector2PortMeasureSetup->m_capture_wait / RAVENDigMeasureSetup->m_averages + RAVENVector2PortMeasureSetup->m_capture_wait * 1.1 + 60e-6;
	double user_wait = RAVENVector2PortMeasureSetup->m_user_wait;

	// arm digitizer
	RAVENDSPPM->WriteProperty(UTL_DSP_PR_START, RAVENVector2PortMeasureSetup->m_dig_pins, 1);

	// loop for forward and reverse
	RF_GENERATOR generator[2][2];
	for (unsigned short direction = 0; direction < 2; direction++)
	{
		// setup hardware for first frequency (full setup)
		FloatM1D frequency(num_pins, FloatM(PRS->VectorMeasureReadData()->_frequencies[0]));
		RAVENSM->SelectPin(pins[1 - direction], RF_SETUP_MEASURE, true);
		RAVENTermination->Write(ipins[1 - direction], 0);
		RAVENUserMeasureSetup->Write(ipins[1 - direction], UTL_RF_USER_MEASURE_STRUCT(UTL_RF_VECTOR_2PORT_MEASURE_SETUP_TASK, RF_REFLECTED, level, frequency, UnsignedM1D(num_pins, 1), if_frequency,
																																									RF_FILTER_LOW_PASS, FloatM1D(num_pins, 40e6), FloatM1D(num_pins, 0.0), UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY,
																																									RF_SYNC_MODE_SYNCHRONOUS, RF_IF_PATH_AUTO, RF_RCV_PATH_UNKNOWN, false, false));
		RAVENSM->SelectPin(pins[direction], RF_SETUP_MEASURE, true);
		RAVENTermination->Write(ipins[direction], 0);
		RAVENSourceSetup->Write(ipins[direction], UTL_RF_SOURCE_STRUCT(UTL_RF_SOURCE_PATH_TASK, RAVENVector2PortMeasureSetup->m_level, frequency, UTL_VOID, UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY,
																																	 RF_SRC_PATH_19));
		RAVENUserMeasureSetup->Write(ipins[direction], UTL_RF_USER_MEASURE_STRUCT(UTL_RF_VECTOR_2PORT_MEASURE_SETUP_TASK, RF_INCIDENT, level, frequency, UnsignedM1D(num_pins, 1), if_frequency,
																																							RF_FILTER_LOW_PASS, FloatM1D(num_pins, 40e6), FloatM1D(num_pins, 0.0), UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY,
																																							RF_SYNC_MODE_SYNCHRONOUS, RF_IF_PATH_AUTO, RF_RCV_PATH_UNKNOWN, false, false));
		//for (unsigned short pair = 0; pair < num_pairs; pair++)
		//	generator[direction][pair] = RAVENSM->GetGenerator(port[direction][pair], RF_TONE_1);

		// loop all frequencies
		for (unsigned long index = 0; index < frequencies; index++)
		{
			// setup generators
            FloatM1D frequency2(num_pins, FloatM(PRS->VectorMeasureReadData()->_frequencies[index]));
            RAVENSourceSetup->Write(ipins[direction], UTL_RF_SOURCE_STRUCT(UTL_RF_SOURCE_PATH_TASK, RAVENVector2PortMeasureSetup->m_level, frequency2, UTL_VOID, UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY,
																																	 RF_SRC_PATH_19));
			double frequency = PRS->VectorMeasureReadData()->_frequencies[index];
			
            // Check to see if Mux DSA is a at max attenuation for freq
            RF_BRICK brick = RAVEN_BRICK_PORT(port[direction][0]);
            bool isMuxDsaMax = (RAVENHW->GetMuxModule(brick)->GetDSA(2) > 0.0 ? true : false);
            PRS->VectorMeasureReadData()->_isMuxDsaMaxAtFreq[index] = isMuxDsaMax;
    
			RAVENHW->SetupLOGenerator(lo_offset, frequency); //, false);

			// setup hardware
			for (unsigned short pair = 0; pair < num_pairs; pair++)
			{
				RAVENHW->GetPortModule(port[1-direction][pair])->SetPortMode(RF_PORT_RCV_MODE_REFLECTED_TERM, RAVEN_PORT_MOD_PORT(port[1-direction][pair]), 31.5);
			}

			for (int loopIdx = 0; loopIdx < numRatioLoops; ++loopIdx)
			{
				// loop for incident and reflected modes
				for (unsigned short coupler = 0; coupler < 2; coupler++)
				{
					// set coupler
					for (unsigned short pair = 0; pair < num_pairs; pair++)
					{
						RAVENHW->GetPortModule(port[direction][pair])->SetPortVector(coupler == 0 ? RF_PORT_RCV_MODE_INCIDENT : RF_PORT_RCV_MODE_REFLECTED_SRC, RAVEN_PORT_MOD_PORT(port[direction][pair]), -1.0); // we don't want to change the vector dsa - set to negative value
					}
					RAVENDM->QueueUserDelay("RAVEN_COUPLER", 50e-6);

					// capture and wait
					RAVENDM->WaitForUser();
					RAVENDSPPM->WriteProperty(UTL_DSP_PR_GENERATE_TRIGGERS, RAVENVector2PortMeasureSetup->m_dig_pins, 1);
					RAVENDM->Wait(capture_wait);

					// hardware dump
					if (RAVENDebugActive && loopIdx == 0)// && index == 0)
					{
						RAVEN_DEBUG(RF_DEBUG_DUMP, "-------------------------------------------------------%s,  %s\n    ", direction==0 ? "FORWARD" : "REVERSE", coupler == 0 ? "INCIDENT" : "REFLECTED");
						RAVENHW->Dump();
						RAVEN_DEBUG(RF_DEBUG_DUMP, "-------------------------------------------------------\n");
					}
				}
			} // int loopIdx = 0; loopIdx < numRatioLoops; ++loopIdx

		} // for (unsigned long index

		// terminate 1st port
		RAVENTermination->Write(ipins[0], 0);

		// add user wait if applicable
		if (user_wait > 0.0 && direction == 0)
			RAVENDM->Wait(user_wait);
	}

	// disconnect trigger
	RAVENDSPPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, RAVENVector2PortMeasureSetup->m_dig_pins, UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_DISCONNECT_TASK, DSP_TRIGGER_START, UTL_VOID, UTL_VOID,
																																																																 UTL_VOID, UTL_VOID, UTL_VOID));

	// enable delays back and disable clocks
	if (system_delays)
		RAVENDM->EnableAnonymousSystemDelays();
	RAVENHW->DisableSBCClock(false);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_SETUP::CheckPortModuleConstraint()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// mark port modules used for source and/or measure
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RAVEN_PR_SETUP::CheckPortModuleConstraint()
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_INFO, "CheckPortModuleConstraint()\n");

	// mark all port modules as available for source and measure
  bool used_src[RAVEN_SYSTEM_BRICKS][RAVEN_PORT_MODULES];
  bool used_msr[RAVEN_SYSTEM_BRICKS][RAVEN_PORT_MODULES];
  
  for (unsigned short brick = 0 ; brick < RAVEN_SYSTEM_BRICKS ; brick++){
	  for (unsigned short module = 0 ; module < RAVEN_PORT_MODULES ; module++)
	  {
			used_src[brick][module] = false;
			used_msr[brick][module] = false;
		}
  }
	m_ports = 0;
	m_option_forced = false;
	m_same_board = false;
	m_distinct_board = false;
  
	PinML pins;
	UTL_RF_SETUP_PIN* p_pin = RAVENSM->GetSetupToResolve()->FirstPin();
	do
	{
		// get pins and make sure the list isn't empty.  Continue if it is.
		pins = p_pin->GetPins();
		if (pins.GetNumPins())
		{
      // get internal version of the pin (and filter it by hardware type)
      utl_IPinML ipins = UTL_GetInternalPinML(pins);
      ipins.SetFilter(utl_HWAttr(RAVENDRV->HWTypeRAVEN));
  
      // check for single port per port module
      utl_IPinMLIter i_pin;
      for (i_pin = ipins.Begin() ; !i_pin.End() ; i_pin++)
      {
        // get pin info
        RF_PORT port = (RF_PORT)i_pin->GetBoardChannel();
  
        // check if source pin
        if (p_pin->IsSource())
        {
          // check if brick already used
          if (used_src[RAVEN_BRICK_PORT(port) - RF_BRICK_1][RAVEN_PORT_MOD(port)-+RF_PORT_1] && !p_pin->IsShared())
          {
            RAVENSM->GetSetupToResolve()->SetResolved(false);
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Only 1 port per port module can be used for sourcing", UTL_VOID, NO_SITES, "Setup", RAVENSM->GetSetupToResolve()->GetSetupName(), __FILE__, __LINE__);
            return false;
          }
  
          // mark port module as used for source
          used_src[RAVEN_BRICK_PORT(port) - RF_BRICK_1][RAVEN_PORT_MOD(port)-+RF_PORT_1] = true;
        }
  
        // check if measure pin
		if (p_pin->IsMeasure())
		{

			// if regular measure pin
			// check if port module already used for measure
				if (used_msr[RAVEN_BRICK_PORT(port)-RF_BRICK_1][RAVEN_PORT_MOD(port)-+RF_PORT_1])
				{
					RAVENSM->GetSetupToResolve()->SetResolved(false);
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid setup: More than one port used for measure in the same module", UTL_VOID, NO_SITES, "Setup", RAVENSM->GetSetupToResolve()->GetSetupName(), __FILE__, __LINE__);
					return false;
				}

				// mark port module as used for measure
				used_msr[RAVEN_BRICK_PORT(port)-RF_BRICK_1][RAVEN_PORT_MOD(port)-+RF_PORT_1] = true;
				m_port[m_ports] = port;
				m_option[m_ports] = p_pin->GetResourceOption(RF_MEASURE);
				m_option_forced = (m_option_forced ? m_option_forced : m_option[m_ports]);
				m_ports++;
				m_same_board = (m_same_board ? m_same_board : p_pin->IsSameBoard());
				m_distinct_board = (m_distinct_board ? m_distinct_board : p_pin->IsDistinctBoard());
        }

      }
    }
	}
	while (p_pin = RAVENSM->GetSetupToResolve()->NextPin());

	// if we got here we are good
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_SETUP::ResolveMeasure()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// resolve resources used for measure (dig)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RAVEN_PR_SETUP::ResolveMeasure()
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_INFO, "ResolveMeasure()\n");

  int dig_num = RAVENHW->GetNumDIGHBs();

  if(m_ports > (dig_num == 2 ? RAVEN_DIG_CHANNELS : RAVEN_DIG_CHANNELS / 2)) 
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid setup: Cannot resolve digitizers. More number of ports than digitizer channels", UTL_VOID, NO_SITES, "Setup", RAVENSM->GetSetupToResolve()->GetSetupName(), __FILE__, __LINE__);

  // index for digitizer channels
  unsigned short dig_index[m_ports];
  
  // measure type
  bool resolved = true;
  
  unsigned short port_index = 0;
  
  // define options
  unsigned short option[m_ports];
  for (port_index = 0 ; port_index < m_ports ; port_index++)
    option[port_index] = (m_option[port_index] ? m_option[port_index] : 1);

  for (port_index = 0 ; port_index < m_ports ; port_index++)
    {
      // get digitizer index # (1-8, or 0 if invalid) for the port using a option 1, because there is only 1 option for each port
      RF_BRICK brick = RAVEN_BRICK_PORT(m_port[port_index]);
      RF_MODULE module = RAVEN_PORT_MOD(m_port[port_index]);
      if(dig_num == 2) dig_index[port_index] = RAVEN_CONFIG::GetDIGIndexTwoDIG(brick, module, option[port_index]);
      else dig_index[port_index] = RAVEN_CONFIG::GetDIGIndexOneDIG(brick, module, option[port_index]);
      if(dig_index[port_index] == 0)
        {
	  if (!m_option_forced)
	    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid setup: Cannot resolve digitizers", UTL_VOID, NO_SITES, "Setup", RAVENSM->GetSetupToResolve()->GetSetupName(), __FILE__, __LINE__);
	  return false;
        }
      if(RAVENDebugActive) RAVEN_DEBUG(RF_DEBUG_INFO, "  SELECTED: PORT=%d DIG=%d\n", m_port[port_index], dig_index[port_index]);
    }

		 // check for success
	if (resolved)
	{
		// loop all measure pins
		unsigned short port_index = 0;
		PinML pins;
		UTL_RF_SETUP_PIN* p_pin = RAVENSM->GetSetupToResolve()->FirstPin();
		do
		{
			// get pins
			pins = p_pin->GetPins();

			// if digitizers needed
			if (p_pin->IsMeasure())
			{
				// get internal version of the pin (and filter it by hardware type)
				utl_IPinML ipins = UTL_GetInternalPinML(pins);

				ipins.SetFilter(utl_HWAttr(RAVENDRV->HWTypeRAVEN));
				int num_pins = ipins.GetNumPins();

				// loop pins
				utl_IPinMLIter i_pin;
				UnsignedM1D dig_resource(num_pins);
                utl_IRWUnsignedM1DIter i_dig_resource(dig_resource, i_pin);
				BoolM1D dig_path(num_pins);
				utl_IRWBoolM1DIter i_dig_path(dig_path, i_pin);
				for (i_pin = ipins.Begin(); !i_pin.End(); i_pin++, port_index++)
      {
                    int dig_chan_index = (dig_index[port_index] + 1) / 2; // 0..8
                    *i_dig_resource = RAVENHW->GetDIGResource(dig_chan_index); 
					*i_dig_path = RAVENHW->GetDIGUserCoax(dig_chan_index); // false is B/system coax
					if (RAVENDebugActive) RAVEN_DEBUG(RF_DEBUG_INFO, "  RESOLVED: PORT=%d DIG=%d PATH=%d RES=%d\n", m_port[port_index], dig_index[port_index], *i_dig_path, *i_dig_resource);					
                }

                // add digitizer pin and path to setup
                p_pin->SetDIGPins(dig_resource, dig_path);
			}
		}
		while (p_pin = RAVENSM->GetSetupToResolve()->NextPin()); 
	}

	// return resolved status
  return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_SETUP::ResolveSource()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// resolve resources used for source (gen and awg)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RAVEN_PR_SETUP::ResolveSource(const RF_SETUP_MODE setup_mode, const RF_RESOURCE_MODE resource_mode)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_INFO, "ResolveSource(mode=%X, resource=%X)\n", setup_mode, resource_mode);

	// loop all pins in setup
	PinML pins;
	UTL_RF_SETUP_PIN* p_pin = RAVENSM->GetSetupToResolve()->FirstPin();
	do
	{
		// get pins
		pins = p_pin->GetPins();

		// check for source bit
		if (!p_pin->GetResolved() && p_pin->IsSource() && (p_pin->GetSetupMode() & setup_mode) && (p_pin->GetResourceMode() & resource_mode))
		{
			// get internal version of the pin (and filter it by hardware type)
			utl_IPinML ipins = UTL_GetInternalPinML(pins);
			ipins.SetFilter(utl_HWAttr(RAVENDRV->HWTypeRAVEN));

			// count pins
			int num_pins = ipins.GetNumSites() * ipins.GetNumPins();

			// get forced option if applicable
			//unsigned short forced_option = p_pin->GetResourceOption(RF_SOURCE_CW);
			//bool option_forced = forced_option;

			// follow generator usage
			RF_BRICK gen_brick[RAVEN_SOURCE_GENERATORS] = { RF_BRICK_NONE, RF_BRICK_NONE };

			// loop all ports
			utl_IPinMLIter i_pin;
			UnsignedM1D awg_resource[2][2];
			utl_IRWUnsignedM1DIter i_awg_resource[2][2];
			for (RF_MODULATION_MODE mode = RF_MODULATION_I; mode <= RF_MODULATION_Q; ++mode)
				for (RF_TONE tone = RF_TONE_1; tone <= p_pin->GetLastTone(); ++tone)
				{
					i_awg_resource[mode - RF_MODULATION_I][0].Install(i_pin);
					awg_resource[mode - RF_MODULATION_I][0].Resize(num_pins);
					i_awg_resource[mode - RF_MODULATION_I][0].Install(awg_resource[mode - RF_MODULATION_I][0]);
				}

			unsigned short ports_resolved = 0;
			unsigned short ports = 0;
			//bool brick_option[2] = { false, false };
			for (i_pin = ipins.Begin(); !i_pin.End(); i_pin++)
			{
				// get pin info
				int instance = i_pin->GetInstance();
				RF_PORT port = (RF_PORT)i_pin->GetBoardChannel();

				// define brick and module #
				RF_BRICK brick = RAVEN_BRICK_PORT(port);

				// define port as not resolved and increment port count
				bool port_resolved = false;
				ports++;

		 // generator based on port # and # of bricks
        RF_GENERATOR generator = (brick == RF_BRICK_1 && RAVENHW->GetNumBricks() == 1 ? RF_GENERATOR_1 : RF_GENERATOR_2);
	
	     //special case where we have two bricks but one is a test brick, we should still use Generator 2
        if (RAVENHW->GetNumBricks() > 1 && (RAVENHW->GetBrick(RF_BRICK_3) || RAVENHW->GetBrick(RF_BRICK_4)))
            generator = RF_GENERATOR_2;

						// if valid available generator and has modulation if required
                if (m_gen_free[generator - RF_GENERATOR_1])
                  if (!p_pin->IsModulated(RF_TONE_1) || (p_pin->IsModulated(RF_TONE_1) && RAVENHW->GetAWGSlot(generator) != -1))
                  {
										// save generator number for this port
                    p_pin->SetGenerator(port, RF_TONE_1, generator);
                    RAVENGenIDTone1->SetCache(instance, generator);
                    
										// mark generator unavailable
                    gen_brick[generator - RF_GENERATOR_1] = brick;

                    //if modulation
                    if (p_pin->IsModulated(RF_TONE_1)) {
                      bool awg_resolved = true;

                      RF_GENERATOR awgGen = generator;
                      if (p_pin->GetResourceMode() & RF_AWG_EXTERNAL) 
                          awgGen = (RF_GENERATOR) (((int)generator) + 2); // Generator3/4 is external connection id.

                      for (RF_MODULATION_MODE mode = RF_MODULATION_I; mode <= RF_MODULATION_Q; ++mode) {
                        int awg_resource = RAVENHW->GetAWGResource(awgGen, mode);
                        if (!m_awg_reserved[RAVENHW->GetAWGIndexR(awg_resource)])
                          *i_awg_resource[mode - RF_MODULATION_I][0] = awg_resource;
                        else {
                          awg_resolved = false;
                          break;
                        }
                      }//For modulation
                      if (!awg_resolved)
                          break;
                    }// if (p_pin->IsModulated(RF_TONE_1))

					// mark port as resolved
					port_resolved = true;
					ports_resolved++;

                  }//if (!p_pin->IsModulated(RF_TONE_1)

				// if port not resolved get out of pin loop
				if (!port_resolved)
					break;
			}	//end for



			// if not resolved, issue error message
			bool resolved = (ports_resolved == ports);
			if (!resolved)
			{
				RAVENSM->GetSetupToResolve()->SetResolved(false);
				//if (!option_forced)
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid setup: Cannot resolve generators/awgs", UTL_VOID, NO_SITES, "Setup", RAVENSM->GetSetupToResolve()->GetSetupName(), __FILE__, __LINE__);
				return false;
			}//if (!resolved)

			// if resolved, add awg pins to setup if applicable
			else if (p_pin->GetAWGsNeeded() > 0)
			{
				p_pin->SetAWGPins(awg_resource);
//        if (RAVENDebugActive)
//        {
//          utl_IPinML awg_pins = UTL_GetInternalPinML(p_pin->GetAWGPins());
//          for (utl_IPinMLIter i_awg_pin = awg_pins.Begin(); !i_awg_pin.End(); i_awg_pin++)
              // FIXME  Hardwire to AWGHSB is not correct.
//            RAVEN_DEBUG(RF_DEBUG_INFO, "  AWG: SLOT=%d CHANNEL=%d INSTANCE=%d RESOURCE=%d\n", i_awg_pin->GetBoardSlot(), i_awg_pin->GetBoardChannel(), i_awg_pin->GetInstance(), 
//                        RAVENRM->GetFirstResource(RAVENRM->GetResourceType("AWGHSB")) + i_awg_pin->GetInstance());
//        }
      }
			p_pin->SetResolved(resolved);
			// mark used generators
			if (!p_pin->IsShared())
				for (unsigned short i = 0; i < RAVEN_SOURCE_GENERATORS; i++)
					m_gen_free[i] = (gen_brick[i] == RF_BRICK_NONE);
                        }//else if (p_pin->GetAWGsNeeded() > 0)

	}
	while (p_pin = RAVENSM->GetSetupToResolve()->NextPin());

	// if we got here we are good
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_SETUP::ResolveReservedResources()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// mark dsp (awg or dig) resources reserved by user
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_SETUP::ResolveReservedResources(bool& src, bool& msr)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_INFO, "ResolveReservedResources()\n");

	// mark dsp resources as not reserved
	for (unsigned short i = 0; i < RAVEN_AWG_CHANNELS; i++)
		m_awg_reserved[i] = false;
	for (unsigned short i = 0; i < RAVEN_DIG_CHANNELS; i++)
		m_dig_reserved[i] = false;

	// check for reserved resources (awg or dig)
	src = false;
	msr = false;
	UTL_RF_SETUP_PIN* p_pin = RAVENSM->GetSetupToResolve()->FirstPin();
	do
	{
		// get internal version of the pin (and filter it by hardware type)
		utl_IPinML ipins_raven = UTL_GetInternalPinML(p_pin->GetPins());
		ipins_raven.SetFilter(utl_HWAttr(RAVENDRV->HWTypeRAVEN));
		int raven_pin_count = 0;
		for (utl_IPinMLIter i_pin_raven_iter = ipins_raven.Begin() ;!i_pin_raven_iter.End(); i_pin_raven_iter++)
			raven_pin_count++;

		if (raven_pin_count>0)
		{
		// resolve dsp reserved resources
		if (p_pin->GetSetupMode() == RF_SETUP_AWG || p_pin->GetSetupMode() == RF_SETUP_DIG)
		{
			// get internal version of the pin (and filter it by hardware type)
			utl_IPinML ipins = UTL_GetInternalPinML(p_pin->GetPins());

			// mark channel as unavailable
			for (utl_IPinMLIter i_pin = ipins.Begin(); !i_pin.End(); i_pin++)
			{
				// mark awg or dig as unavailable
				if (p_pin->GetSetupMode() == RF_SETUP_DIG)
					m_dig_reserved[RAVENHW->GetDIGIndexR(i_pin->GetResource())] = true;
				else
					m_awg_reserved[RAVENHW->GetAWGIndexR(i_pin->GetResource())] = true;

				// debug
				if (RAVENDebugActive)
					RAVEN_DEBUG(RF_DEBUG_INFO, "  RESERVED: %s[%d]\n", (p_pin->GetSetupMode() == RF_SETUP_DIG ? "DIG" : "AWG"),
											(p_pin->GetSetupMode() == RF_SETUP_DIG 
                                             ? RAVENHW->GetDIGIndexR(i_pin->GetResource()) 
                                             : RAVENHW->GetAWGIndexR(i_pin->GetResource())));
			}
		}

		// mark pins to be resolved
		else
		{
			src = (src ? src : p_pin->IsSource());
			msr = (msr ? msr : p_pin->IsMeasure());
			}
		}
	}
	while (p_pin = RAVENSM->GetSetupToResolve()->NextPin());
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_SOURCE_SETUP::GetSourceGain()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns source gain
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double UTL_RAVEN_PR_SOURCE_SETUP::GetSourceGain(const RF_PORT port, const double frequency, const double level, RF_ADJACENT_PORT_MODULE adjacent, const RAVEN_SRC_FACTORS& factors)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_INFO, "GetSourceGain(port=%d, frequency=%f, level=%f)\n", port, frequency, level);

	// calculate gain based on calfactors (if not nominal)
	const RF_NOMINAL_CAL_FACTOR nominal = RAVENNominalCalFactor->GetCache();
	if (!(nominal & RF_SRC_PRI_REF_PATH_GAIN))
	{
		// get calfactor keys
    // determine path(level calfactor key) base on level 
    // note: cal point levels are: path1=0dBm, path2=4dBm, path3=7dBm, path4=10dBm, path5=13dBm ... switch paths(calfactor keys) 1/2 way between the cal point levels
    int path = (level > 7 ? 5 : (level > 5 ? 4 : (level > 3 ? 3 : (level > -1 ? 2 : 1))));
    
		// get calfactor and return total gain
		double* src = RAVENReadCalFactors->Get(RAVEN_SCALAR_SOURCE_PRIMARY_REFERENCE_PATH_GAIN, port, path, adjacent, 0, 0, 0, 0, 0, frequency);
		if (src)
		{
			//arrays of DSA calfactors (1 each code)
			double* dsas_p_out;
			double* dsas_p_in;
			double* dsas_m_in;
			
			double dsa_m_in_gain = 0;
			double dsa_p_out_gain = 0;
			double dsa_p_in_gain = 0;
			
			
			//double DSA_CAL_FREQ = 10.7e9; //DSA cal factors only present in freq 10.7 at the moment
             double DSA_CAL_FREQ = frequency;
          
          if (factors.mux_dsa_in > 0)
          {
            dsas_m_in = RAVENReadCalFactors->Get(RAVEN_SCALAR_SOURCE_DELTA_RF_DSA_GAIN, port, 0, 0, 0, 0, 0, 0, 0, DSA_CAL_FREQ);
          
            int calindex = (int)(factors.mux_dsa_in * 4);
            dsa_m_in_gain = dsas_m_in[calindex];
          }
          
          if (factors.port_dsa_in > 0)
          {
            dsas_p_in = RAVENReadCalFactors->Get(RAVEN_SCALAR_SOURCE_DELTA_RF_DSA_GAIN, port, 2, 0, 0, 0, 0, 0, 0, DSA_CAL_FREQ);
          
            int calindex = (int)(factors.port_dsa_in * 4);
            dsa_p_in_gain = dsas_p_in[calindex];
          }
          
          if (factors.port_dsa_out > 0)
          {
            dsas_p_out = RAVENReadCalFactors->Get(RAVEN_SCALAR_SOURCE_DELTA_RF_DSA_GAIN, port, 3, 0, 0, 0, 0, 0, 0, DSA_CAL_FREQ);
          
            int calindex = (int)(factors.port_dsa_out * 4);
            dsa_p_out_gain = dsas_p_out[calindex]; 
          }
          
			return src[0] + (dsa_m_in_gain + dsa_p_in_gain + dsa_p_out_gain);
		}
	}

	// otherwise return nominal gain
	return 0.0;
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_SOURCE_SETUP::GetSourceGain()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns source gain - calls function above with a zero'ed out SRC_FACTORS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double UTL_RAVEN_PR_SOURCE_SETUP::GetSourceGain(const RF_PORT port, const double frequency, const double level, RF_ADJACENT_PORT_MODULE adjacent)
{

    RAVEN_SRC_FACTORS zeroFactors;
    
    zeroFactors.mux_dsa_in = 0;
    zeroFactors.port_dsa_in = 0;
    zeroFactors.port_dsa_out = 0;
    zeroFactors.port_gain = false;
    zeroFactors.mux_gain = false;

    return GetSourceGain(port, frequency, level, adjacent, zeroFactors);

}


//CheckDSAValues

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_SOURCE_SETUP::CheckBestDSAValuesForOneAttLevel()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Checks the best choice for a single 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_SOURCE_SETUP::CheckBestDSAValuesForOneAttLevel (double AttLevel, double targetLevel, double * PortInDSA, double * PortOutDSA, int & bestPortIn, int & bestPortOut, double & gainDiff)
{
double minDiff = 1000;
double curDiff = 1000;
int pIN = 0;
int pOUT = 0;
int curBestPIN = -1;
int curBestPOUT = -1;

if (AttLevel > 62) //if the desired attenuation is beyond the Port Module DSAs, set both DSAs to max
{
    gainDiff = AttLevel - 62;
    bestPortIn = 126;
    bestPortOut = 126;
    
    return;
}

//find the starting point ('corner' of the table) where we will check all diag values (ex. check 31.5 + 0, 31 + 0.5, 30.5 + 1.0) by moving one
//DSA to decrease .5 and one DSA to increase .5 in each step
pIN = AttLevel >= 31.5? 126 : AttLevel * 4;
pOUT = AttLevel > 31.5? (AttLevel - 31.5) * 4 : 0;


for (; pIN > 0; pIN -= 2)
{

    if (pIN < 0 || pOUT > 127)
        break;
        
     curDiff = fabs(targetLevel + (PortInDSA[pIN] + PortOutDSA[pOUT]));
     if (curDiff < minDiff)
     {
            minDiff = curDiff;
            curBestPIN = pIN;
            curBestPOUT = pOUT;
            
     }
     
     pOUT+= 2;
}

/*}
else //targetLevel > 31
{
pIN = 127;
pOUT = (AttLevel - 31.5) * 4;

if (pIN < 0 || pOUT > 127)
        break;
        
for (pIN; pIN > 0; pIN -= 2)
{
}
}*/

gainDiff = minDiff;
bestPortIn = curBestPIN;
bestPortOut = curBestPOUT;

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_SOURCE_SETUP::GetBestDSACombo()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Uses the DSA Calfactors of the Port In and Port Out DSAs to find the combination of DSA settings that gets the
// closest possible level of attenuation desired
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_SOURCE_SETUP::GetBestDSACombo (double targetAttenuation, double * PortInDSA, double * PortOutDSA, int & pInDSAIndex, int & pOutDSAIndex, double & leftoverDiff)
{



double nearestAttenStep;

//if we need more attenuation than we can provide with 2 DSAs, just set them to max and exit
double max_attenuation = fabs(PortInDSA[126] + PortOutDSA[126]);

if (targetAttenuation > max_attenuation)
{

pInDSAIndex = 126;
pOutDSAIndex = 126;
leftoverDiff = targetAttenuation - max_attenuation;

return;
}
else if (targetAttenuation < .25)
{
pInDSAIndex = 0;
pOutDSAIndex = 0;
leftoverDiff = targetAttenuation;

return;
} 


//get closest nominal attenuation value (.5 based) to the desired targetAttenuation

double flooredAtten = floor(targetAttenuation);
double decimalValue = targetAttenuation - flooredAtten;

if (decimalValue < .25)
nearestAttenStep = flooredAtten;
else if (decimalValue >= .25 && decimalValue <= .75)
nearestAttenStep = flooredAtten + .5;
else // > .75
nearestAttenStep = flooredAtten + 1;


int curPIN = 0, curPOUT = 0, minPIN = 0, minPOUT = 0;
double curDiff = 1000, minDiff = 1000;


//call CheckBest with the nearest DSA attenuation to the target, then call it with neighboring values (ex. 10.5db, then 10.5 +/- .5, 10.5 +/- 1.0, etc)
for (double j = 0; j < 1.5; j += .5)
{
    
CheckBestDSAValuesForOneAttLevel (nearestAttenStep + j,  targetAttenuation, PortInDSA, PortOutDSA, curPIN, curPOUT, curDiff);

if (curDiff < minDiff)
{
    minDiff = curDiff;
    minPIN = curPIN;
    minPOUT = curPOUT;
}

CheckBestDSAValuesForOneAttLevel (nearestAttenStep - j,  targetAttenuation, PortInDSA, PortOutDSA, curPIN, curPOUT, curDiff);

if (curDiff < minDiff)
{
    minDiff = curDiff;
    minPIN = curPIN;
    minPOUT = curPOUT;
}

}


pInDSAIndex = minPIN;
pOutDSAIndex = minPOUT;
leftoverDiff = minDiff;

if (RAVENDebugActive) 
RAVEN_DEBUG(RF_DEBUG_INFO, "GetBestDSACombo(TargetAttn=%f, Diff=%f, pIN=%d, pOut=%d)\n", targetAttenuation, leftoverDiff, pInDSAIndex, pOutDSAIndex);

}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_SOURCE_SETUP::SetupSourcePortPath()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// setups source common part of the source path
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_SOURCE_SETUP::SetupSourcePortPath (const RF_PORT port, const RAVEN_SRC_FACTORS& factors, const double frequency, const bool locked)
{
	// debug
	//if (RAVENDebugActive) RAVEN_DEBUG(RF_DEBUG_INFO, "SetupSourcePortPath(port=%d, frequency=%f)\n", port, frequency);

    bool split = RAVENSM->IsSplit();

	// determine brick
	RF_BRICK brick = RAVEN_BRICK_PORT(port);

	// determine mux module #
	RF_GENERATOR generator = RAVENSM->GetGenerator(port, RF_TONE_1);
	RF_MODULE mux = RF_MODULE_1;//RAVEN_MUX_BRICK(brick);
	
	double port_dsa_in = factors.port_dsa_in;
	double port_dsa_out = factors.port_dsa_out;
	double mux_dsa_in = factors.mux_dsa_in;
	
	//double port_dsa_in = 0;
	//double port_dsa_out = 0;
	//double mux_dsa_in = 0;
 
	// determine port module input mode
	RF_PORT_SRC_MODE mode = RF_PORT_SRC_MODE_A;//(mux == RF_MODULE_1 ? RF_PORT_SRC_MODE_A : RF_PORT_SRC_MODE_B);

	// get mux module output dsa calfactor (from flash)
	//double mux_dsa_out = RF32HW->GetMuxModule(brick, mux)->GetOutputDSACalFactor(RF32_MUX_MOD_PORT_PORT(port), factors.mux_gain, frequency);



	// debug
	if (RAVENDebugActive) 
	RAVEN_DEBUG(RF_DEBUG_INFO, "SetupSourcePortPath(PORT=%d MUX=%d MODE=%d DSA(M_in)=%f DSA(P_in)=%f DSA(P_out)=%f )\n", port, mux, 
                    mode, mux_dsa_in, port_dsa_in, port_dsa_out);

	// normal mode
	if (!locked)
	{
	// setup output stage of the mux module connected to the port
	//RAVENHW->GetMuxModule(brick)->SetOutput(RAVEN_MUX_MOD_PORT(port));//, RF32SM->IsSplit());
   // RAVENHW->GetMuxModule(brick)->SetInputDSA(mux_dsa_in);
    
    RAVENHW->GetMuxModule(brick)->SetInput(RF_MUX_INPUT_A, mux_dsa_in);
    
	// setup input stage of port module
	RAVENHW->GetPortModule(port)->SetSrcIn(mode, port_dsa_in);

	// setup output stage of port module
	RAVENHW->GetPortModule(port)->SetSrcOut(RAVEN_PORT_MOD_PORT(port), port_dsa_out);//RAVENSM->IsVector() ? RAVEN_VECTOR_MEASURE_OUTPUT_DSA : factors.port_dsa_out);
    }

	// locked mode
	else
	{

		// setup port output DSA
		RAVENHW->GetPortModule(port)->SetPortOutputDSA(RAVEN_PORT_MOD_PORT(port), RAVENSM->IsVector() ? RAVEN_VECTOR_MEASURE_OUTPUT_DSA : factors.port_dsa_out);
	}
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_SOURCE_SETUP::SetupSourceMuxPorts()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets up the mux output ports when given an array of modules used during split mode
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_SOURCE_SETUP::SetupSourceMuxPorts (bool * brick1Ports, bool * brick2Ports)
{

   if (RAVENHW->GetBrick(RF_BRICK_1))
    	RAVENHW->GetMuxModule(RF_BRICK_1)->SetOutput(brick1Ports);

   if (RAVENHW->GetBrick(RF_BRICK_2))
   	RAVENHW->GetMuxModule(RF_BRICK_2)->SetOutput(brick2Ports);

}
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_TIME_DOMAIN_READ::Read()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// reads back capture data from the digitizer
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_TIME_DOMAIN_READ::ReadRaw(const PinM& pin, UTL_DSP_WAVEFORM* waveform, const UnsignedM& offset, const unsigned long size, FloatM2D& data, const short pin_index,
																						const bool enable_fir)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_INFO, "ReadRaw(waveform=%s, size=%ld, single pin=%c, fir=%c)\n", waveform->GetName(), size, pin_index == -1 ? 'T' : 'F', enable_fir ? 'T' : 'F');

	// load FIR filter (if applicable)
	if (enable_fir)
	{
		RAVENDSPPM->WriteProperty(UTL_DSP_PR_FIR_FILTER_LOAD, pin, _fir_filter);
		if (RAVENDebugActive)
			RAVEN_DEBUG(RF_DEBUG_INFO, "  FIR FILTER: LOADED\n");
	}

	// create M1D versions of data passed to struct
	UnsignedM1D offset_m1d(1, offset);
	UnsignedM1D size_m1d(1, size);

	// read time domain data when 1 pin only
	if (pin_index == -1)
	{
		// pass data to dsp driver
		UTL_DSP_WAVEFORM_READ_STRUCT st(UTL_DSP_WAVEFORM_READ_TASK, waveform, offset_m1d, size_m1d, data, DSP_DATA_TYPE_ALL, BoolS(enable_fir));
		RAVENDSPPM->WriteProperty(UTL_DSP_PR_WAVEFORM_READ, pin, st);

		// read back data from dsp driver
		RAVENDSPPM->ReadProperty(UTL_DSP_PR_WAVEFORM_DATA, pin, data, UTL_VOID);
		if (RAVENDebugActive)
			RFS::MATH::ArrayDump("  TD:RAW", data);

	}

	// read time domain data when multiple pins
	else
	{
		// create temporary M2D data storage
		m_td_data.Resize(1, size);

		// pass data to dsp driver
		UTL_DSP_WAVEFORM_READ_STRUCT st(UTL_DSP_WAVEFORM_READ_TASK, waveform, offset_m1d, size_m1d, m_td_data, DSP_DATA_TYPE_ALL, enable_fir);
		RAVENDSPPM->WriteProperty(UTL_DSP_PR_WAVEFORM_READ, pin, st);

		// read back data from dsp driver
		RAVENDSPPM->ReadProperty(UTL_DSP_PR_WAVEFORM_DATA, pin, m_td_data, UTL_VOID);

		// copy into user space
		data.SetValue(pin_index, m_td_data[0]);
		if (RAVENDebugActive)
			RFS::MATH::ArrayDump("  TD:RAW", data[pin_index]);
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_SOURCE_SETUP::GetPortDSAInputCalFactor()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the port module input dsa cal factor for the corresponding port, generator and frequency
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double UTL_RAVEN_PR_SOURCE_SETUP::GetPortDSAInputCalFactor (const RF_PORT port, const RF_MODULE mux, const double frequency, double* offset)
{
	// debug
	if (RAVENDebugActive) RAVEN_DEBUG(RF_DEBUG_INFO, "GetPortDSAInputCalFactor(port=%d, mux=%d frequency=%f)\n", port, mux, frequency);

    int numDSA = 0; //FIX - DSA NUMBERS IN CAL FOR EACH DSA?
	// read internal DSA calfactor (if not nominal)
	if (!(RAVENNominalCalFactor->GetCache() & RF_SRC_INT_DSA_REL_GAIN))
	{
		double* factor = RAVENReadCalFactors->Get(RAVEN_SCALAR_SOURCE_DELTA_RF_DSA_GAIN, RAVEN_PORT_MOD_PORT(port), numDSA, 0, 0, 0, 0, 0, 0, frequency, true, offset);
		if (factor)
		{
			if (RAVENDebugActive) RAVEN_DEBUG(RF_DEBUG_INFO, "  CALFACTOR: SRC STAGE0 KEY=%d:%d:%d FREQ=%f VALUE=%f\n", RAVEN_PORT_MOD_PORT(port), RAVEN_BRICK_PORT(port), mux, frequency, factor[0]);
			
			//do we need this function in Raven HVM?
			return factor[0];
		}
	}

	// otherwise return nominal DSA
	return 0.0;
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_TIME_DOMAIN_READ::BuildFIRFilter()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_TIME_DOMAIN_READ::BuildFIRFilter(const utl_IPinMLIter i_pin, const int dig, const double rate)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_INFO, "BuildFIRFilter(dig=%d, rate=%f)\n", dig, rate);

	// pin and hardware info
	int instance = i_pin->GetInstance();
	RF_PORT port = (RF_PORT)i_pin->GetBoardChannel();

	// load cal factors
	int num_factors;
	double* p_factors = RAVENReadCalFactors->ReadIFFrequency(instance, port, -1.0, dig, &num_factors);
	//std::cout<<"in BuildFirFilter. First p_factor: " <<std::endl; 
	
	if (p_factors)
	{
		// build list of cal factors
		int value_offset = (RAVENConverterRate->GetCache(instance) > 250e6 ? 2 : 1);
		double frequencies[num_factors];
		double factors[num_factors];
		for (int i = 0; i < num_factors; i++)
		{
			frequencies[i] = p_factors[i*2];
			factors[i] = p_factors[i*2 + 1];
			
			
			//std::cout<<"BuildFirFilter. Freqs: " << frequencies[i]  <<  "\t Factors: " << factors[i]  <<std::endl; 
			
			
			
		}
		if (RAVENDebugActive)
		{
		  RAVEN_DEBUG(RF_DEBUG_INFO, "  N=%d MIN=%10.6fMHz (%11.6f %11.6f %11.6f) MAX=%10.6fMHz (%11.6f %11.6f %11.6f)\n", num_factors, frequencies[0], factors[0], factors[1], factors[2], 
		              frequencies[num_factors-1], factors[num_factors-3], factors[num_factors-2], factors[num_factors-1]);
			RFS::MATH::ArrayDump("  FREQUENCIES", num_factors, frequencies);
			RFS::MATH::ArrayDump("  FACTORS", num_factors, factors);
		}

		// get pointer to filter M2D array
		double* p_fir = RFS::MATH::S1DRef(RAVENTimeDomainRead->_fir_filter[i_pin->GetSite()][i_pin->GetPinIndex()]);

		// bandpass ?
		double low = frequencies[0];
		double high = frequencies[num_factors - 1];

		RFS::MATH::TimeDomainFilter(frequencies, factors, num_factors, floor(fabs(RAVENLOOffset->GetCache(instance)) / (rate / 2)), rate, p_fir, low, high);
		if (RAVENDebugActive)
			RFS::MATH::ArrayDump("  FIR", RAVEN_FILTER_SAMPLES, p_fir);
	}
}

