//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf32_support.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2009-10-29 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include "rf32_driver.h"
#include "rf/rf32/rf32_hardware.h"
#include "rf/rf32/rf32_math.h"


#include <cmath>

// envision

//licensing
#include "dev/UTL_ModelSupport.h"

#include "stgcore/licensing/server/InstanceContext.h"

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// EXTERNAL REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// driver object pointer
extern RF32_DRIVER* RF32DRV;

// hardware object pointer
extern RF32_HARDWARE* RF32HW;

// setup manager object pointer
extern UTL_RF_SETUP_MANAGER* RF32SM;

// waveform manager object pointer
extern UTL_WAVEFORM_MANAGER* RF32WM;

// resource manager object pointer
extern UTL_RESOURCE_MANAGER* RF32RM;

// generic DSP driver property manager object pointer
extern UTL_PROPERTY_MANAGER* RF32DSPPM;

// delay manager object pointer
extern UTL_DELAY_MANAGER* RF32DM;

// RF32 number of channel licenses acquired
extern int RF32_HBC4_License;

// RF32 number of Swept-S measurement licenses acquired
extern int RF32_SWEPTS_License;

using namespace std;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SUPPORT METHODS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_CONVERTER_RATE::MaxConverterRate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double UTL_RF32_PR_CONVERTER_RATE::MaxConverterRate() const
{
	double mini, maxi;
	GetConstraints(mini, maxi);
	return maxi;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_CONVERTER_RATE::MinConverterRate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double UTL_RF32_PR_CONVERTER_RATE::MinConverterRate() const
{
	double mini, maxi;
	GetConstraints(mini, maxi);
	return mini;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_MEASURE_START::StartScalar
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_MEASURE_START::StartScalar(const utl_IPinML pins)
{
	// trace
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "StartScalar()\n");

	// look for mixed averaging modes
	unsigned short num_pins = pins.GetNumPins();
	bool all_utp = true, all_pwr = true;
	bool utp[num_pins];
	unsigned int averages[num_pins];
	unsigned int max_pwr_averages = 0;
	for (utl_IPinMLIter i_pin = pins.Begin(NO_SITES) ; !i_pin.End() ; i_pin++)
	{
		// get average modes and averages
		RF_PORT port 	 = (RF_PORT)(*i_pin).GetBoardChannel();
		int		instance = (*i_pin).GetInstance();
		int pin_index = (*i_pin).GetPinIndex();
		averages[pin_index] = RF32Averages->GetCache(instance);
		utp[pin_index] = (RF32AverageMode->GetCache(instance) == RF_AVERAGE_UTP || averages[pin_index] == 1);
		if (utp[pin_index])
			all_pwr = false;
		else
			all_utp = false;
		if (!utp[pin_index] && averages[pin_index] > max_pwr_averages)
			max_pwr_averages = averages[pin_index];
	}
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "  UTP AVERAGE=%s\n    POWER AVERAGE=%s  MAX AVERAGES=%d\n", all_utp ? "YES" : "NO", all_pwr ? "YES" : "NO", max_pwr_averages);

	// if utp averaging on some pins (or no averaging)
	PinML dig_pins = RF32SM->GetDIGPins();
	PinML utp_dig_pins, pwr_dig_pins;
	if (!all_utp && !all_pwr)
	{
		for (unsigned short pin_index = 0 ; pin_index < num_pins ; pin_index++)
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

	// enable FIR filter (HB only)
	if (!RF32HW->IsDIGHSB())
	{
		BoolM1D enable_fir(num_pins, false);
		utl_IPinMLIter i_pin;
		utl_IRWBoolM1DIter i_enable_fir(enable_fir, i_pin);
		for (i_pin = pins.Begin() ; !i_pin.End() ; i_pin++)
		{
			int instance = (*i_pin).GetInstance();
			bool fir = RF32FIRFilter->GetCache(instance); 
			*i_enable_fir = RF32FIRFilter->GetCache(instance); 
			RF32FIRFilterCopy->SetCache(instance, *i_enable_fir);
			RF32FIRFilter->SetCache(instance, false);
		}
		RF32DSPPM->WriteProperty(UTL_DSP_PR_FIR_FILTER, dig_pins, enable_fir);
		if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "  FIR FILTER: %s\n", enable_fir.AnyEqual(true) ? "ENABLED" : "DISABLED");
	}

	// wait for hardware to be ready
	RF32DM->WaitForSystem();

	// if utp averaging (or no averaging)
	if (!all_pwr)
		RF32DSPPM->WriteProperty(UTL_DSP_PR_START, dig_pins, 1);

	// if power averaging
	if (!all_utp)
	{
		// get # of pins
		unsigned short pwr_num_pins = pwr_dig_pins.GetNumPins();

		// waveform (make sure pointer is NULL)
		UTL_DSP_WAVEFORM* waveform[pwr_num_pins];
		for (unsigned short pin_index = 0 ; pin_index < pwr_num_pins ; pin_index++)
			waveform[pin_index] = NULL;

		// local storage per pin
		double sample_rate[pwr_num_pins];
		bool bcomplex[pwr_num_pins];
		unsigned int samples[pwr_num_pins];
		unsigned int td_size[pwr_num_pins];
		unsigned int fd_size[pwr_num_pins];
		unsigned int modulo[pwr_num_pins];

		// average averages
		for (unsigned int average = 0 ; average < max_pwr_averages ; average++)
		{
			// start capture
			RF32DSPPM->WriteProperty(UTL_DSP_PR_START, pwr_dig_pins, 1);

			// wait for capture to finish
			BoolM1D timeout(pwr_num_pins);
			RF32DSPPM->GetProperty(UTL_DSP_PR_WAIT, pwr_dig_pins, timeout);
			if (timeout.AnyEqual(true))
			{
				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Capture not started or not done yet", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
				return;
			}

			// get internal version of dig pins
			utl_IPinML i_dig_pins = UTL_GetInternalPinML(dig_pins);

			// average all pins
			for (utl_IPinMLIter i_pin = pins.Begin(NO_SITES), i_dig_pin = i_dig_pins.Begin() ; !i_pin.End() ; i_pin++, i_dig_pin++)
			{
				// get pin info
				RF_PORT port 	 = (RF_PORT)(*i_pin).GetBoardChannel();
				int		instance = (*i_pin).GetInstance();
				int pin_index = (*i_pin).GetPinIndex();

				// get info for each pin (only once)
				if (average == 0)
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
					bcomplex[pin_index] = RF32DownConversion->GetCache(instance);
					samples[pin_index] = RF32Samples->GetCache(instance);

					// calculate actual capture offset and td_size
					td_size[pin_index] = samples[pin_index] * (bcomplex[pin_index] ? 2 : 1);
					fd_size[pin_index] = td_size[pin_index] / 2 + (bcomplex[pin_index] ? 0 : 1);

					// get undersampling factor
					modulo[pin_index] = RF32_MATH::ResequencingModulo(sample_rate[pin_index], RF32ConverterRate->MaxConverterRate(), samples[pin_index], bcomplex[pin_index]);

					// resize internal fft storage and clear it for summing
					RF32FrequencyDomainRead->m_fd_data_m1d[pin_index].Resize(fd_size[pin_index]);
					RF32FrequencyDomainRead->m_fd_data_m1d[pin_index] = 0.0;

					// debug
					if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "  INDEX=%d WAVE=%s RATE=%f COMPLEX=%d SAMPLES=%ld SIZE=%ld MODULO=%d\n", pin_index, (const char*)wave, sample_rate[pin_index], 
																					bcomplex[pin_index], samples[pin_index], td_size[pin_index], modulo[pin_index]);
				}

				// read data from digitizer
				m_td_data.Resize(1, td_size[pin_index]);
				RF32TimeDomainRead->ReadRaw(dig_pins[pin_index], waveform[pin_index], 0, td_size[pin_index], m_td_data);

				// resequence data if undersampling
				if (modulo[pin_index] > 1)
				{
					FloatM1D m1d = m_td_data[0];
					RF32_MATH::ResequenceData(modulo[pin_index], td_size[pin_index], m1d);
					m_td_data.SetValue(0, m1d);
				}

				// apply hann window if asynchronous
				if (RF32SyncMode->GetCache() == RF_SYNC_MODE_ASYNCHRONOUS)
				{
					FloatM1D m1d = m_td_data[0];
					RF32_MATH::ApplyHannWindow(td_size[pin_index], bcomplex[pin_index], m1d);
					m_td_data.SetValue(0, m1d);
				}

				// perform fft and sum it (into internal storage)
				RF32FrequencyDomainRead->m_fd_data_m1d[pin_index] += RF32_MATH::FFT(true, bcomplex[pin_index], m_td_data[0]);
			}
		}

		// average all pins
		for (unsigned short pin_index = 0 ; pin_index < num_pins ; ++pin_index)
		{
			RF32FrequencyDomainRead->m_fd_data_m1d[pin_index] /= FloatM(averages[pin_index]);
			if (RF32DebugActive) RF32_MATH::ArrayDump("FD:PWR", RF32FrequencyDomainRead->m_fd_data_m1d[pin_index]);
		}
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_MEASURE_START::StartNoise
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_MEASURE_START::StartNoise(const utl_IPinML pins, const bool termination)
{
	// debug
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "StartNoise()\n");

	// get dig pins
	PinML dig_pins = RF32SM->GetDIGPins();

	// get secondary internal pins
	utl_IPinML src_pins = UTL_GetInternalPinML(RF32NoiseMeasureSetup->m_pins);

	// calculate capture execution time (+10%)
	double capture = (double)RF32_NOISE_SAMPLES / RF32_NOISE_SAMPLE_RATE * 1.1;

	// get # of averages
	unsigned int averages = RF32DigMeasureSetup->m_averages;

	// start digitizer
	if (!((averages == 1) && termination))
        RF32DSPPM->WriteProperty(UTL_DSP_PR_START, dig_pins, 1);

	// run for hot (only for Y factor) and cold (for both)
	for (RF_NOISE_SOURCE noise = (termination ? RF_NOISE_OFF : RF_NOISE_ON) ; noise <= RF_NOISE_OFF ; ++noise)
	{
		// setup noise source
		RF32NoiseSource->Write(src_pins, RFNoiseSourceM1D(src_pins.GetNumPins(), noise));

		// hardware dump
		if (RF32DebugActive) RF32HW->Dump();

		// wait for hardware to be ready
		RF32DM->WaitForSystem();

		// loop averages
		for (unsigned int average = 0 ; average < averages ; average++)
		{
			// start digitizer
			RF32DSPPM->WriteProperty((termination && (averages == 1) ? UTL_DSP_PR_START : UTL_DSP_PR_GENERATE_TRIGGERS), dig_pins, 1);

			// wait for capture to complete
            if (!(average == (averages - 1) && noise == RF_NOISE_OFF))
				RF32DM->Wait(capture);
		}
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_MEASURE_START::StartVector1Port
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_MEASURE_START::StartVector1Port(const utl_IPinML pins)
{
	// debug
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "StartVector1Port()\n");

	// enable clocks until the end and disable system delays
	RF32HW->EnableSBCClock(true);
	bool system_delays = RF32DM->GetAnonymousSystemDelays();
	if (system_delays)
		RF32DM->DisableAnonymousSystemDelays();

	// get number of pins and frequencies
	unsigned short num_pins = pins.GetNumPins();
	unsigned int frequencies = RF32VectorMeasureReadData->m_frequencies.GetSize();

	// save ports and generators
	RF_PORT port[4];
	RF_GENERATOR generator[4];
	int instance[4];
	double src_level[4];
	unsigned short num_ports = 0;
	utl_IPinMLIter i_pin;
	utl_IRFloatM1DIter i_level(RF32Vector1PortMeasureSetup->m_level, i_pin);
	for (i_pin = pins.Begin() ; !i_pin.End() ; ++i_pin, num_ports++)
	{
		port[num_ports] = (RF_PORT)(*i_pin).GetBoardChannel();
		instance[num_ports] = (*i_pin).GetInstance();
		generator[num_ports] = RF32SM->GetGenerator(port[num_ports], RF_TONE_1);
		src_level[num_ports] = *i_level;
	}

	// setup hardware (use first frequency)
	FloatM1D frequency_m1d(num_pins, RF32VectorMeasureReadData->m_frequencies[0]);
	RF32UserMeasureSetup->Write(pins, UTL_RF_USER_MEASURE_STRUCT (UTL_RF_VECTOR_1PORT_MEASURE_SETUP_TASK, RF_INCIDENT, RF32Vector1PortMeasureSetup->m_level, frequency_m1d, UnsignedM1D(num_pins, 1),
				    -RF32Vector1PortMeasureSetup->m_if_frequency, RF32_VECTOR_FILTER_TYPE, FloatM1D(num_pins, RF32_VECTOR_FILTER_FREQUENCY), 
				    FloatM1D(num_pins, RF32_VECTOR_DIPLEXER_FREQUENCY), UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, RF_IF_PATH_AUTO, RF_RCV_PATH_UNKNOWN, false));
	RF32SourceSetup->Write(pins, UTL_RF_SOURCE_STRUCT(UTL_RF_SOURCE_PATH_TASK, RF32Vector1PortMeasureSetup->m_level, frequency_m1d, UTL_VOID, UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, RF_SRC_PATH_19, UTL_VOID));
	RF32_SRC_FACTORS factors = RF32_DATA::GetSourceFactors(RF_SRC_PATH_19);

	// calculate wait time
	double wait_time = RF32Vector1PortMeasureSetup->m_capture_wait / RF32DigMeasureSetup->m_averages + RF32Vector1PortMeasureSetup->m_capture_wait * 1.1;

	// arm digitizer
	PinML dig_pins = RF32SM->GetDIGPins();
	RF32DSPPM->WriteProperty(UTL_DSP_PR_START, dig_pins, 1);

	// loop all frequencies
	double lo_offset = RF32LOOffset->GetCache(instance[0]);
	for (unsigned int f = 0 ; f < frequencies ; f++)
	{
		// setup generators
		double frequency = RF32VectorMeasureReadData->m_frequencies[f];
		for (unsigned short n = 0 ; n < num_ports ; n++)
		{
			double gen_level = src_level[n] - RF32SourceSetup->GetSourceGain(port[n], RF32SM->GetGenerator(port[n], RF_TONE_1), RF_SRC_PATH_19, factors, frequency, RF_ADJACENT_PORT_MODULE_DISABLED);
			RF32HW->GetGenerator(generator[n])->SetFrequencyAndLevel(frequency, gen_level, false);
		}
		RF32HW->SetupLOGenerator(lo_offset, frequency, false);
		RF32DM->QueueUserDelay("RF32_GENERATOR", 200e-6);

		// setup rf
		RF_PORT_DISCRIMINATOR discriminator = (frequency <= 1.82e9 ? RF_PORT_DISCRIMINATOR_BYPASS : (frequency <= 3.42e9 ? RF_PORT_DISCRIMINATOR_1_6GHZ : RF_PORT_DISCRIMINATOR_3_2GHZ));
		for (unsigned short n = 0 ; n < num_ports ; n++)
		{
			RF32HW->GetPortModule(port[n])->SetRcvLOLowFrequency(frequency < RF32_LO_AMP_SWITCH_FEQUENCY);
			RF32HW->GetPortModule(port[n])->SetRcvRFDiscriminator(discriminator);
			double gain = (frequency <= RF32_LO_MUX_SWITCH_FREQUENCY_1 || frequency >= RF32_LO_MUX_SWITCH_FREQUENCY_2);
			RF32HW->GetMuxModule(RF32_BRICK_PORT(port[n]), RF_MODULE_3)->SetOutputGain(gain, RF32_MUX_MOD_PORT_PORT(port[n]));
			RF32HW->GetPortModule(port[n])->SetPortVector(RF_PORT_RCV_MODE_INCIDENT, RF32_PORT_MOD_PORT_PORT(port[n]));
		}

		// loop for incident and reflected measurements
		for (unsigned short coupler = 0 ; coupler < 2 ; coupler++)
		{
			// change coupler
			for (unsigned short n = 0 ; n < num_ports ; n++)
				RF32HW->GetPortModule(port[n])->SetPortVector(coupler == 0 ? RF_PORT_RCV_MODE_INCIDENT : RF_PORT_RCV_MODE_REFLECTED, RF32_PORT_MOD_PORT_PORT(port[n]));
			RF32DM->QueueUserDelay("RF32_COUPLER", 50e-6);

			// wait for hardware to be ready, trigger capture and wait for completion
			RF32DM->WaitForUser();
			RF32DSPPM->WriteProperty(UTL_DSP_PR_GENERATE_TRIGGERS, dig_pins, 1);
			RF32DM->Wait(wait_time);
		}
	}

	// disconnect trigger
	RF32DSPPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, dig_pins, UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_DISCONNECT_TASK, DSP_TRIGGER_START, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));

	// enable delays back and disable clocks
	if (system_delays)
		RF32DM->EnableAnonymousSystemDelays();
	RF32HW->DisableSBCClock(false);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_MEASURE_START::StartVector2Port
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_MEASURE_START::StartVector2Port(const utl_IPinML pins1)
{
	// debug
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "StartVector2Port()\n");

	// enable clocks until the end and disable system delays
	RF32HW->EnableSBCClock(true);
	bool system_delays = RF32DM->GetAnonymousSystemDelays();
	if (system_delays)
		RF32DM->DisableAnonymousSystemDelays();

	// get number of pins and frequencies
	unsigned short num_pins = pins1.GetNumPins();
	unsigned int frequencies = RF32VectorMeasureReadData->m_frequencies.GetSize();

	// get setup data
	FloatM1D level = RF32Vector2PortMeasureSetup->m_level + RF32Vector2PortMeasureSetup->m_dut_gain;
	FloatM1D if_frequency = -RF32Vector2PortMeasureSetup->m_if_frequency;
	FloatM1D filter_frequency(num_pins, RF32_VECTOR_FILTER_FREQUENCY);
	FloatM1D diplexer_frequency(num_pins, RF32_VECTOR_DIPLEXER_FREQUENCY);
	RF32_SRC_FACTORS factors = RF32_DATA::GetSourceFactors(RF_SRC_PATH_19);

	// loop pins and save ports in list
	PinML pins[2];
	pins[0] = RF32SM->GetPins(RF_SETUP_MEASURE, 0);
	pins[1] = RF32SM->GetPins(RF_SETUP_MEASURE, 1);
	utl_IPinML ipins[2];
	ipins[0] = UTL_GetInternalPinML(pins[0]); //pins1;
	ipins[1] = UTL_GetInternalPinML(pins[1]);
	RF_PORT port[2][2];
	int instance[2][2];
	double src_level[2];
	unsigned short num_pairs;
	utl_IPinMLIter i_pin[2];
	utl_IRFloatM1DIter i_level(RF32Vector2PortMeasureSetup->m_level, i_pin[0]);
	for (num_pairs = 0, i_pin[0] = ipins[0].Begin(), i_pin[1] = ipins[1].Begin() ; !i_pin[0].End() ; i_pin[0]++, i_pin[1]++, num_pairs++)
	{
		port[0][num_pairs] = (RF_PORT)(*i_pin[0]).GetBoardChannel();
		port[1][num_pairs] = (RF_PORT)(*i_pin[1]).GetBoardChannel();
		instance[0][num_pairs] = (*i_pin[0]).GetInstance();
		src_level[num_pairs] = *i_level;
	}
	double lo_offset = RF32LOOffset->GetCache(instance[0][0]);

	// calculate wait times
	double capture_wait = RF32Vector2PortMeasureSetup->m_capture_wait / RF32DigMeasureSetup->m_averages + RF32Vector2PortMeasureSetup->m_capture_wait * 1.1;
	double user_wait = RF32Vector2PortMeasureSetup->m_user_wait;

	// arm digitizer
	RF32DSPPM->WriteProperty(UTL_DSP_PR_START, RF32Vector2PortMeasureSetup->m_dig_pins, 1);

	// loop for forward and reverse
	RF_GENERATOR generator[2][2];
	for (unsigned short direction = 0 ; direction < 2 ; direction++)
	{
		// setup hardware for first frequency (full setup)
		FloatM1D frequency (num_pins, FloatM(RF32VectorMeasureReadData->m_frequencies[0]));
		RF32SM->SelectPin(pins[1-direction], RF_SETUP_MEASURE, true);
		RF32Termination->Write(ipins[1-direction], 0);
		RF32UserMeasureSetup->Write(ipins[1-direction], UTL_RF_USER_MEASURE_STRUCT(UTL_RF_VECTOR_2PORT_MEASURE_SETUP_TASK, RF_REFLECTED, level, frequency, UnsignedM1D(num_pins, 1), if_frequency, 
																																							 RF32_VECTOR_FILTER_TYPE, filter_frequency, diplexer_frequency, UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, 
																																							 RF_SYNC_MODE_SYNCHRONOUS, RF_IF_PATH_AUTO, RF_RCV_PATH_UNKNOWN, false, false));
		RF32SM->SelectPin(pins[direction], RF_SETUP_MEASURE, true);
		RF32Termination->Write(ipins[direction], 0);
		RF32SourceSetup->Write(ipins[direction], UTL_RF_SOURCE_STRUCT(UTL_RF_SOURCE_PATH_TASK, RF32Vector2PortMeasureSetup->m_level, frequency, UTL_VOID, UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, 
																																	RF_SRC_PATH_19, UTL_VOID));
		RF32UserMeasureSetup->Write(ipins[direction], UTL_RF_USER_MEASURE_STRUCT(UTL_RF_VECTOR_2PORT_MEASURE_SETUP_TASK, RF_INCIDENT, level, frequency, UnsignedM1D(num_pins, 1), if_frequency, 
																																						 RF32_VECTOR_FILTER_TYPE, filter_frequency, diplexer_frequency, UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, 
																																						 RF_SYNC_MODE_SYNCHRONOUS, RF_IF_PATH_AUTO, RF_RCV_PATH_UNKNOWN, false, false));
		for (unsigned short pair = 0 ; pair < num_pairs ; pair++)
			generator[direction][pair] = RF32SM->GetGenerator(port[direction][pair], RF_TONE_1);

		// loop all frequencies
		for (unsigned int index = 0 ; index < frequencies ; index++)
		{
			// setup generators
			double frequency = RF32VectorMeasureReadData->m_frequencies[index];
			for (unsigned short pair = 0 ; pair < num_pairs ; pair++)
			{
				double gen_level = src_level[pair] - RF32SourceSetup->GetSourceGain(port[direction][pair], RF32SM->GetGenerator(port[direction][pair], RF_TONE_1), RF_SRC_PATH_19, factors, frequency, RF_ADJACENT_PORT_MODULE_DISABLED);
				RF32HW->GetGenerator(generator[direction][pair])->SetFrequencyAndLevel(frequency, gen_level, false);
			}
			RF32HW->SetupLOGenerator(lo_offset, frequency, false);
			RF32DM->QueueUserDelay("RF32_GENERATOR", 200e-6);

			// setup hardware
			RF_PORT_DISCRIMINATOR discriminator = (frequency <= 1.82e9 ? RF_PORT_DISCRIMINATOR_BYPASS : (frequency <= 3.42e9 ? RF_PORT_DISCRIMINATOR_1_6GHZ : RF_PORT_DISCRIMINATOR_3_2GHZ));
			for (unsigned short pair = 0 ; pair < num_pairs ; pair++)
			{
				RF32HW->GetPortModule(port[direction][pair])->SetRcvLOLowFrequency(frequency < RF32_LO_AMP_SWITCH_FEQUENCY);
				RF32HW->GetPortModule(port[1-direction][pair])->SetRcvLOLowFrequency(frequency < RF32_LO_AMP_SWITCH_FEQUENCY);
				RF32HW->GetPortModule(port[direction][pair])->SetRcvRFDiscriminator(discriminator);
				RF32HW->GetPortModule(port[1-direction][pair])->SetRcvRFDiscriminator(discriminator);
				double gain = (frequency <= RF32_LO_MUX_SWITCH_FREQUENCY_1 || frequency >= RF32_LO_MUX_SWITCH_FREQUENCY_2);
				RF32HW->GetMuxModule(RF32_BRICK_PORT(port[direction][pair]), RF_MODULE_3)->SetOutputGain(gain, RF32_MUX_MOD_PORT_PORT(port[direction][pair]));
				RF32HW->GetMuxModule(RF32_BRICK_PORT(port[1-direction][pair]), RF_MODULE_3)->SetOutputGain(gain, RF32_MUX_MOD_PORT_PORT(port[1-direction][pair]));
				RF32HW->GetPortModule(port[direction][pair])->SetPortVector(RF_PORT_RCV_MODE_INCIDENT, RF32_PORT_MOD_PORT_PORT(port[direction][pair]));
			}

			// loop for incident and reflected modes
			for (unsigned short coupler = 0 ; coupler < 2 ; coupler++)
			{
				// set coupler
				for (unsigned short pair = 0 ; pair < num_pairs ; pair++)
					RF32HW->GetPortModule(port[1-(direction ^ coupler)][pair])->SetPortVector(RF_PORT_RCV_MODE_REFLECTED, RF32_PORT_MOD_PORT_PORT(port[1-(direction ^ coupler)][pair]));
				RF32DM->QueueUserDelay("RF32_COUPLER", 50e-6);

				// capture and wait
				RF32DM->WaitForUser();
				RF32DSPPM->WriteProperty(UTL_DSP_PR_GENERATE_TRIGGERS, RF32Vector2PortMeasureSetup->m_dig_pins, 1);
				RF32DM->Wait(capture_wait);
			}
		}

		// terminate 1st port
		RF32Termination->Write(ipins[0], 0);

		// add user wait if applicable
		if (user_wait > 0.0 && direction == 0)
			RF32DM->Wait(user_wait);
	}

	// disconnect trigger
	RF32DSPPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, RF32Vector2PortMeasureSetup->m_dig_pins, UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_DISCONNECT_TASK, DSP_TRIGGER_START, UTL_VOID, UTL_VOID, 
																																																															 UTL_VOID, UTL_VOID, UTL_VOID));

	// enable delays back and disable clocks
	if (system_delays)
		RF32DM->EnableAnonymousSystemDelays();
	RF32HW->DisableSBCClock(false);
}

#define TRIG_DELAY 25e-6
#define CF_SETUP_DELAY 80e-6


UTL_RF32_PR_SETUP::UTL_RF32_PR_SETUP(UTL_RF_PR property_id, UTL_PROPERTY_DESCRIPTION description)
 : UTL_PROPERTY_STRING_S (property_id, description, "")
{
	memset(m_option, 0, sizeof(m_option));
}



//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_MEASURE_START::StartSwept1Port
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_MEASURE_START::StartSwept1Port(const utl_IPinML pins)
{
	// debug
	if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_MEASURE_START::StartSwept1Port()");

	// enable clocks until the end and disable system delays
	RF32HW->EnableSBCClock(false);
	bool system_delays = RF32DM->GetAnonymousSystemDelays();
	if (system_delays)
		RF32DM->DisableAnonymousSystemDelays();

	// get number of pins
	unsigned short num_pins = pins.GetNumPins();

	// Since this was already done in the setup, we just retrieve it here.

	//Set up the frequency plan based start/stop frequencies and step size
	//The frequency plan will consist of measurements from one or more 
	//contiguous frequency bands.
	// Since this was already done in the setup, we just retrieve it here.
	FloatS startFreq = RF32Swept1PortMeasureSetup->m_startFreq;
	FloatS stopFreq  = RF32Swept1PortMeasureSetup->m_stopFreq;
	FloatS freqStep  = RF32Swept1PortMeasureSetup->m_freqStep;
	std::set<double, std::less<double> > measureFreqSet = RF32Swept1PortMeasureSetup->m_measureFreqSet;
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "Size of Frequency Set: %d\n", measureFreqSet.size());
	std::set<double>::iterator measureFreqSetItor;

	// save ports
	RF_PORT port[4];
	unsigned short num_ports = 0;
	utl_IPinMLIter i_pin;
	for (i_pin = pins.Begin() ; !i_pin.End() ; ++i_pin, num_ports++)
	{
		port[num_ports] = (RF_PORT)(*i_pin).GetBoardChannel();
	}

	PinML awg_pins = RF32SM->GetAWGPins(RF_MODULATION_I, RF_TONE_1);
	PinML dig_pins = RF32SM->GetDIGPins();

	FloatM1D awgGainSB( awg_pins.GetNumPins(), 0.67); //1.0);
	const FloatM1D awgGainCF( awg_pins.GetNumPins(), 0.2); //0.3);
	RF32DSPPM->WriteProperty(UTL_DSP_PR_GAIN, awg_pins, UTL_DSP_GAIN_STRUCT(UTL_DSP_GAIN_DIGITAL_TASK, awgGainSB));

  // connect awg
  RF32DSPPM->WriteProperty(UTL_DSP_PR_CONNECT, awg_pins, UTL_DSP_CONNECT_STRUCT(UTL_DSP_CONNECT_TASK, DSPConnectPathM1D(awg_pins.GetNumPins(), DSP_TO_COAX2), DSP_MODE_SE, CONNECT_REPLACE));

    //RF.StartAWG(awg_pins, mode);
	RF32DSPPM->WriteProperty(UTL_DSP_PR_START, awg_pins, 1);

	RF32_SWEPT_MEASURE_COMMON_SETTING sweptCommon = RF32_DATA::GetSweptMeasureCommonData();

	// Program dig for positive trigger delay
	const FloatM1D trigDelay(dig_pins.GetNumPins(), TRIG_DELAY);  
    if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "Dig Pos Trig Delay: %0.3f uS\n",(double)(trigDelay[SITE_1][0])*1e6);
	RF32DSPPM->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY, (const PinML)dig_pins, trigDelay);

	// arm digitizer
	RF32DSPPM->WriteProperty(UTL_DSP_PR_START, dig_pins, 1);

	unsigned int freqIndex = 0;
	double centerFreq = -200e6;
	int centerFreqIndex = 0;
	unsigned int triggers = 0;
	unsigned int expected_loops = 2 * RF32Swept1PortMeasureSetup->m_measureFreqSet.size();

	double lo_offset = sweptCommon.ifFreq; 

	bool started = false; 
	bool idle =  false;

	// Iterate over the measure frequencies
	for (std::set<double>::iterator measureFreqSetItor = RF32Swept1PortMeasureSetup->m_measureFreqSet.begin(); 
								   measureFreqSetItor != RF32Swept1PortMeasureSetup->m_measureFreqSet.end(); 
								   ++measureFreqSetItor)
	{
		double measureFreq = *measureFreqSetItor;

		//Check to see if we need a new center freq for this measure freq
		double offSetFromCenter = fabs(centerFreq - measureFreq);
		if (offSetFromCenter >= 100e6 && measureFreq < 6.0e9)
		{
			//Set Module Clock count to 6500 for all modules
			 if (RF32HW->GetBrick(RF_BRICK_1))
			 {
				 for (int mod = 0; mod < 8; mod++)
				 {
					 RF32HW->GetBrick(RF_BRICK_1)->WriteReg16(0xC0 + mod, 6500);
				 }
			 }

			 if (RF32HW->GetBrick(RF_BRICK_2))
			 {
				 for (int mod = 0; mod < 8; mod++)
				 {
					 RF32HW->GetBrick(RF_BRICK_2)->WriteReg16(0xC0 + mod, 6500);
				 }
			 }

			centerFreq = RF32SweptMeasureReadData->m_centerFreqs[centerFreqIndex++];
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "+++ Setting Center Freq to %0.3f MHz +++\n", centerFreq/1e6);
			offSetFromCenter = fabs(centerFreq - measureFreq); //recompute with new center freq

			// setup hardware with the center frequency for this band
			FloatM1D frequency_m1d(num_pins, centerFreq);
			RF32SourceSetup->Write(pins, UTL_RF_SOURCE_STRUCT(UTL_RF_SOURCE_PATH_TASK, FloatM1D(num_pins,-60.0), frequency_m1d, UTL_VOID, UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, RF_SRC_PATH_19, UTL_VOID));
			RF32DM->Wait(CF_SETUP_DELAY);
			for (unsigned short n = 0 ; n < num_ports ; n++)
			{
				RF32HW->GetPortModule(port[n])->SetPortGain(RF_PORT_GAIN_TERMINATED, RF32_PORT_MOD_PORT_PORT(port[n]));
			}

			//RF32_SRC_FACTORS factors = RF32_DATA::GetSourceFactors(RF_SRC_PATH_19);
			RF32UserMeasureSetup->Write(pins, UTL_RF_USER_MEASURE_STRUCT (UTL_RF_SWEPT_1PORT_MEASURE_SETUP_TASK, RF_INCIDENT, RF32Swept1PortMeasureSetup->m_level, frequency_m1d, UnsignedM1D(num_pins, 1),
							-RF32Swept1PortMeasureSetup->m_if_frequency, RF_FILTER_LOW_PASS, FloatM1D(num_pins, 100e6), 
							FloatM1D(num_pins, 200e6), UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, RF_IF_PATH_THRU, RF_RCV_PATH_UNKNOWN, false));

			RF32SourceSetup->Write(pins, UTL_RF_SOURCE_STRUCT(UTL_RF_SOURCE_PATH_TASK, RF32Swept1PortMeasureSetup->m_level, frequency_m1d, UTL_VOID, UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, RF_SRC_PATH_19, UTL_VOID));

			// setup rf hardware
			RF_PORT_DISCRIMINATOR discriminator = (centerFreq <= 1.82e9 ? RF_PORT_DISCRIMINATOR_BYPASS : (centerFreq <= 3.42e9 ? RF_PORT_DISCRIMINATOR_1_6GHZ : RF_PORT_DISCRIMINATOR_3_2GHZ));
			for (unsigned short n = 0 ; n < num_ports ; n++)
			{
				RF32HW->GetPortModule(port[n])->SetRcvLOLowFrequency(centerFreq < RF32_LO_AMP_SWITCH_FEQUENCY);
				RF32HW->GetPortModule(port[n])->SetRcvRFDiscriminator(discriminator);
				double gain = (centerFreq <= RF32_LO_MUX_SWITCH_FREQUENCY_1 || centerFreq >= RF32_LO_MUX_SWITCH_FREQUENCY_2);
				RF32HW->GetMuxModule(RF32_BRICK_PORT(port[n]), RF_MODULE_3)->SetOutputGain(gain, RF32_MUX_MOD_PORT_PORT(port[n]));
				RF32HW->GetPortModule(port[n])->SetPortVector(RF_PORT_RCV_MODE_INCIDENT, RF32_PORT_MOD_PORT_PORT(port[n]));
			}

			//Set Module Clock count to 70 for all modules
			if (RF32HW->GetBrick(RF_BRICK_1))
			{
				for (int mod = 0; mod < 8; mod++)
				{
					RF32HW->GetBrick(RF_BRICK_1)->WriteReg16(0xC0 + mod, 70);
				}
			}

			if (RF32HW->GetBrick(RF_BRICK_2))
			{
				for (int mod = 0; mod < 8; mod++)
				{
					RF32HW->GetBrick(RF_BRICK_2)->WriteReg16(0xC0 + mod, 70);
				}
			}
			RF32DM->Wait(CF_SETUP_DELAY);
	 }

		// Get SWG and HB DDC tuning words based on offset
		int freqStepIndex = (int)(offSetFromCenter/sweptCommon.freqStepSize);
		RF32_SWEPT_MEASURE_STEP_SETTING sweptStepData = RF32_DATA::GetSweptMeasureStepData(freqStepIndex);

		// Write SWG and HB DDC tuning words
		unsigned64 digTW = sweptStepData.ddcTuningWord;
		unsigned64 awgTW = sweptStepData.swgTuningWord;
		unsigned   dummyAvgs(0);
		std::vector<double> dummyFirFilters;
		if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "--- Frequency: %0.3f MHz ----\n", measureFreq/1e6);
		if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "Freq Step Index %d: Retrieved SWG Tuning Word: %lld, DIG Tuning word: %lld \n", 
			   freqStepIndex, awgTW, digTW);

		// Each modulated frequency has half the energy of the carrier frequency so we need to 
		// knock down the center frequency by 6dB by setting the digital gain of the AWG to 0.75
		if(freqStepIndex > 0)
		{
			awgGainSB = 0.67 * (0.55 + freqStepIndex*0.00225);
			RF32DSPPM->WriteProperty(UTL_DSP_PR_GAIN, awg_pins, UTL_DSP_GAIN_STRUCT(UTL_DSP_GAIN_DIGITAL_TASK, awgGainSB));
		}
		else
		{
			// Center freq
			RF32DSPPM->WriteProperty(UTL_DSP_PR_GAIN, awg_pins, UTL_DSP_GAIN_STRUCT(UTL_DSP_GAIN_DIGITAL_TASK, awgGainCF));
		}

		RF32DSPPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, awg_pins, UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_WRITE_TASK, awgTW, dummyAvgs, dummyFirFilters));
		RF32DSPPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, dig_pins, UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_WRITE_TASK, digTW, dummyAvgs, dummyFirFilters));

		// loop for incident and reflected measurements
		for (unsigned short coupler = 0 ; coupler < 2 ; coupler++)
		{
			// change coupler
			for (unsigned short n = 0 ; n < num_ports ; n++)
				RF32HW->GetPortModule(port[n])->SetPortVector(coupler == 0 ? RF_PORT_RCV_MODE_INCIDENT : RF_PORT_RCV_MODE_REFLECTED, RF32_PORT_MOD_PORT_PORT(port[n]));

    	    RF32DSPPM->WriteProperty(UTL_DSP_PR_GENERATE_TRIGGERS, dig_pins, 1);
			triggers++;
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "Generated trigger %d\n", triggers);

			// wait for capture complete by polling DigHB registers
			bool done = false;
			unsigned long waitCount = 100000;
			unsigned short	address;
			unsigned long 	trig_value, stat_value;							
			while (!done && !using_sim && --waitCount)
			{			
				if (started)
				{
					if (triggers < expected_loops)
					{
						// RD:DSP_DBG_CUR_TRG
						address = 0x504; // DSP_DBG_CUR_TRG;
						UTL_DSP_REGISTER_STRUCT st1(UTL_DSP_REGISTER_READ_TASK, address, 0);
						RF32DSPPM->WriteProperty(UTL_DSP_PR_REGISTER, dig_pins, st1);
						trig_value = st1.Value & 0xFFFF;

						if (trig_value > triggers) //capture complete
						{
							done = true;
						}
					}
					else
					{
						// RD:STAT
						 address = 0x0100; // STAT;
						 UTL_DSP_REGISTER_STRUCT st2(UTL_DSP_REGISTER_READ_TASK, address, 0);
						 RF32DSPPM->WriteProperty(UTL_DSP_PR_REGISTER, dig_pins, st2);
						 stat_value = st2.Value;
						 idle =  ((stat_value & 0xF0) == 0);
						 if (idle) // final capture complete
						 {
							 done = true;
						 }
					}
				}
				else
				{
					// RD:STAT
					address = 0x0100; // STAT;
					UTL_DSP_REGISTER_STRUCT st2(UTL_DSP_REGISTER_READ_TASK, address, 0);
					RF32DSPPM->WriteProperty(UTL_DSP_PR_REGISTER, dig_pins, st2);
					stat_value = st2.Value;
					started = stat_value & 0x300; // (STAT_STRT1 | STAT_STRT0);
				}

				if (RF32DebugActive && waitCount == 1)
				{
					RF32_DEBUG(RF_DEBUG_INFO, "  DigHB Handshake timeout\n");
					RF32_DEBUG(RF_DEBUG_INFO, "   DSP_DBG_CUR_TRG 0x%x, numTrigs %d\n", trig_value, triggers);
					RF32_DEBUG(RF_DEBUG_INFO, "   STAT 0x%x\n", stat_value);
					RF32_DEBUG(RF_DEBUG_INFO, "   started: %s, idle %s\n", started ? "T":"F", idle ? "T":"F");
				}
			}
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "   Capture Wait %d, DSP_DBG_CUR_TRG: %d, triggers: %d, expected loops %d\n", 100000 - waitCount, trig_value, triggers, expected_loops);
		}
	}

	// make sure the digial gain is set to 1.0 after the last measure
	const FloatM1D awgGain( awg_pins.GetNumPins(), 1.0 );
	RF32DSPPM->WriteProperty(UTL_DSP_PR_GAIN, awg_pins, UTL_DSP_GAIN_STRUCT(UTL_DSP_GAIN_DIGITAL_TASK, awgGain));

	// Set the dig POS Trigger delay to 0
	const FloatM1D trigNoDelay(dig_pins.GetNumPins(), 0.0);  
	RF32DSPPM->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY, (const PinML)dig_pins, trigNoDelay);

	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "Swept1PortStart complete. Generated %d triggers\n", triggers);

	// disconnect trigger
	RF32DSPPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, dig_pins, UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_DISCONNECT_TASK, DSP_TRIGGER_START, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));

	// disconnect awg
	RF32DSPPM->WriteProperty(UTL_DSP_PR_CONNECT, awg_pins, 
					  UTL_DSP_CONNECT_STRUCT(UTL_DSP_DISCONNECT_TASK, DSPConnectPathM1D(awg_pins.GetNumPins(), DSP_TO_COAX2), UTL_VOID, UTL_VOID));

	// disable modulation
	for (i_pin = pins.Begin() ; !i_pin.End() ; ++i_pin)
		RF32Modulation->SetCache((*i_pin).GetInstance(), false);
	BoolM1D mod(pins.GetNumPins(), false);
	RF32Modulation->Write(pins, mod);

	//Set Module Clock count to 6500 for all modules
	if (RF32HW->GetBrick(RF_BRICK_1))
	{
		for (int mod = 0; mod < 8; mod++)
		{
			RF32HW->GetBrick(RF_BRICK_1)->WriteReg16(0xC0 + mod, 6500);
		}
	}

	if (RF32HW->GetBrick(RF_BRICK_2))
	{
		for (int mod = 0; mod < 8; mod++)
		{
			RF32HW->GetBrick(RF_BRICK_2)->WriteReg16(0xC0 + mod, 6500);
		}
	}

	// enable delays back and disable clocks
	if (system_delays)
		RF32DM->EnableAnonymousSystemDelays();
	RF32HW->DisableSBCClock(false);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_MEASURE_START::StartSwept2Port
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_MEASURE_START::StartSwept2Port(const utl_IPinML pins1)
{
	// debug
	if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_MEASURE_START::StartSwept2Port()");

	// enable clocks until the end and disable system delays
	RF32HW->EnableSBCClock(false);
	bool system_delays = RF32DM->GetAnonymousSystemDelays();
	if (system_delays)
		RF32DM->DisableAnonymousSystemDelays();

	// get number of pins and frequencies
	unsigned short num_pins = pins1.GetNumPins();

	//Retrieve the frequency plan based start/stop frequencies and step size
	//The frequency plan will consist of measurements from one or more 
	//contiguous frequency bands.
	FloatS startFreq = RF32Swept2PortMeasureSetup->m_startFreq;
	FloatS stopFreq  = RF32Swept2PortMeasureSetup->m_stopFreq;
	FloatS freqStep  = RF32Swept2PortMeasureSetup->m_freqStep;

	// get setup data
	FloatM1D level = RF32Swept2PortMeasureSetup->m_level + RF32Swept2PortMeasureSetup->m_dut_gain;
	FloatM1D if_frequency = -RF32Swept2PortMeasureSetup->m_if_frequency;
	FloatM1D filter_frequency(num_pins, 100e6);
	FloatM1D diplexer_frequency(num_pins, 200e6);
	//RF32_SRC_FACTORS factors = RF32_DATA::GetSourceFactors(RF_SRC_PATH_19);

	// loop pins and save ports in list
	PinML pins[2];
	pins[0] = RF32SM->GetPins(RF_SETUP_MEASURE, 0);
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO,"%d 1st pins. 1st pin names: %s\n", pins[0].GetNumPins(), (const char *)pins[0].GetText());
	pins[1] = RF32SM->GetPins(RF_SETUP_MEASURE, 1);
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO,"%d 2nd pins. 2nd pin names: %s\n", pins[1].GetNumPins(), (const char *)pins[1].GetText());

	utl_IPinML ipins[2];
	ipins[0] = UTL_GetInternalPinML(pins[0]); //pins1;
	ipins[1] = UTL_GetInternalPinML(pins[1]);
	RF_PORT port[2][2];
	//RF_PORT portList[4];
	unsigned short num_pairs;
	utl_IPinMLIter i_pin[2];
	for (num_pairs = 0, i_pin[0] = ipins[0].Begin(), i_pin[1] = ipins[1].Begin() ; !i_pin[0].End() ; i_pin[0]++, i_pin[1]++, num_pairs++)
	{
		port[0][num_pairs] = (RF_PORT)(*i_pin[0]).GetBoardChannel();
		//portList[2*num_pairs] = (RF_PORT)(*i_pin[0]).GetBoardChannel();
	    port[1][num_pairs] = (RF_PORT)(*i_pin[1]).GetBoardChannel();
		//portList[1 + 2*num_pairs] = (RF_PORT)(*i_pin[1]).GetBoardChannel();
	}

	RF32_SWEPT_MEASURE_COMMON_SETTING sweptCommon = RF32_DATA::GetSweptMeasureCommonData();
	double lo_offset = sweptCommon.ifFreq;
	unsigned int triggers = 0;
	unsigned int expected_loops = 4 * RF32Swept2PortMeasureSetup->m_measureFreqSet.size();
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "Loops: %d\n", expected_loops);

	double user_wait = RF32Swept2PortMeasureSetup->m_user_wait;
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "user_wait: %0.6f seconds\n", user_wait);

	PinML dig_pins, dig_pins1, dig_pins2;
	RF32SM->SelectPin(pins[0], RF_SETUP_MEASURE, true);
	dig_pins1 = RF32SM->GetDIGPins();
	RF32SM->SelectPin(pins[1], RF_SETUP_MEASURE, true);
	dig_pins2 = RF32SM->GetDIGPins();
	dig_pins = dig_pins1 + dig_pins2;
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO,"StartSwept2Port: Reading from %d Dig pins. First pin name: %s\n", dig_pins.GetNumPins(), (const char *)dig_pins.GetText());

	// Program dig for positive trigger delay
	const FloatM1D trigDelay(dig_pins.GetNumPins(), TRIG_DELAY);  
    if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "Dig Pos Trig Delay: %0.3f uS\n",(double)(trigDelay[SITE_1][0])*1e6);
	RF32DSPPM->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY, (const PinML)dig_pins, trigDelay);

	// arm digitizer
	RF32DSPPM->WriteProperty(UTL_DSP_PR_START, dig_pins, 1);

	PinML awg_pins = RF32SM->GetAWGPins(RF_MODULATION_I, RF_TONE_1);
	FloatM1D awgGainSB( awg_pins.GetNumPins(), 0.67); //1.0);
	const FloatM1D awgGainCF( awg_pins.GetNumPins(), 0.2); //0.3);
	RF32DSPPM->WriteProperty(UTL_DSP_PR_GAIN, awg_pins, UTL_DSP_GAIN_STRUCT(UTL_DSP_GAIN_DIGITAL_TASK, awgGainSB));

  // connect awg
  RF32DSPPM->WriteProperty(UTL_DSP_PR_CONNECT, awg_pins, UTL_DSP_CONNECT_STRUCT(UTL_DSP_CONNECT_TASK, DSPConnectPathM1D(awg_pins.GetNumPins(), DSP_TO_COAX2), DSP_MODE_SE, CONNECT_REPLACE));

	RF32DSPPM->WriteProperty(UTL_DSP_PR_START, awg_pins, 1);

	bool started = false; 
	bool idle =  false;

	// loop for forward and reverse
	for (unsigned short direction = 0 ; direction < 2 ; direction++)
	{
		// loop all frequencies
		unsigned int freqIndex = 0;
		double centerFreq = -200e6;	// initialize to -200 MHz to force setup of first Center Freq in freq loop
		int centerFreqIndex = 0;

		// Iterate over the measure frequencies
		for (std::set<double>::iterator measureFreqSetItor = RF32Swept2PortMeasureSetup->m_measureFreqSet.begin(); 
			                           measureFreqSetItor != RF32Swept2PortMeasureSetup->m_measureFreqSet.end(); 
									   ++measureFreqSetItor)
		{
			double measureFreq = *measureFreqSetItor;

			//Check to see if we need a new center freq for this measure freq
			double offSetFromCenter = fabs(centerFreq - measureFreq);
			if (offSetFromCenter >= 100e6 && measureFreq < 6.0e9)
			{

				//Set Module Clock count to 6500 for all modules
				if (RF32HW->GetBrick(RF_BRICK_1))
				{
					for (int mod = 0; mod < 8; mod++)
					{
						RF32HW->GetBrick(RF_BRICK_1)->WriteReg16(0xC0 + mod, 6500);
					}
				}

				if (RF32HW->GetBrick(RF_BRICK_2))
				{
					for (int mod = 0; mod < 8; mod++)
					{
						RF32HW->GetBrick(RF_BRICK_2)->WriteReg16(0xC0 + mod, 6500);
					}
				}

				centerFreq = RF32SweptMeasureReadData->m_centerFreqs[centerFreqIndex++];
				if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "+++ Setting Center Freq to %f +++\n", centerFreq);
				offSetFromCenter = fabs(centerFreq - measureFreq); //recompute with new center freq

				RF32SM->SelectPin(pins[1-direction], RF_SETUP_MEASURE, true);
				RF32Termination->Write(ipins[1-direction], 0);
				RF32UserMeasureSetup->Write(ipins[1-direction], UTL_RF_USER_MEASURE_STRUCT(UTL_RF_SWEPT_2PORT_MEASURE_SETUP_TASK, 
																							RF_REFLECTED, 
																							level, 
																							FloatM1D (num_pins, centerFreq), 
																							UnsignedM1D(num_pins, 1), 
																							if_frequency, 
																							RF_FILTER_LOW_PASS, 
																							filter_frequency, 
																							diplexer_frequency, 
																							UTL_VOID, 
																							RF_PERFORMANCE_HIGH_LINEARITY, 
																							RF_SYNC_MODE_SYNCHRONOUS, 
																							RF_IF_PATH_THRU, 
																							RF_RCV_PATH_UNKNOWN, false, false));

				RF32SM->SelectPin(pins[direction], RF_SETUP_MEASURE, true);
				RF32Termination->Write(ipins[direction], 0);
				RF32SourceSetup->Write(ipins[direction], UTL_RF_SOURCE_STRUCT(UTL_RF_SOURCE_PATH_TASK,
																			  RF32Swept2PortMeasureSetup->m_level,
																			  FloatM1D (num_pins, centerFreq),
																			  UTL_VOID,
																			  UTL_VOID,
																			  RF_PERFORMANCE_HIGH_LINEARITY,
																			  RF_SRC_PATH_19,
																			  UTL_VOID));

				RF32UserMeasureSetup->Write(ipins[direction], UTL_RF_USER_MEASURE_STRUCT(UTL_RF_SWEPT_2PORT_MEASURE_SETUP_TASK, 
																						RF_INCIDENT,
																						level,
																						FloatM1D (num_pins, centerFreq),
																						UnsignedM1D(num_pins, 1),
																						if_frequency,
																						RF_FILTER_LOW_PASS,
																						filter_frequency,
																						diplexer_frequency,
																						UTL_VOID,
																						RF_PERFORMANCE_HIGH_LINEARITY,
																						RF_SYNC_MODE_SYNCHRONOUS,
																						RF_IF_PATH_THRU,
																						RF_RCV_PATH_UNKNOWN, false, false));

        // setup rf hardware
				RF_PORT_DISCRIMINATOR discriminator = (centerFreq <= 1.82e9 ? RF_PORT_DISCRIMINATOR_BYPASS : (centerFreq <= 3.42e9 ? RF_PORT_DISCRIMINATOR_1_6GHZ : RF_PORT_DISCRIMINATOR_3_2GHZ));
				for (unsigned short pair = 0 ; pair < num_pairs ; pair++)
				{
					RF32HW->GetPortModule(port[direction][pair])->SetRcvLOLowFrequency(centerFreq < RF32_LO_AMP_SWITCH_FEQUENCY);
					RF32HW->GetPortModule(port[1-direction][pair])->SetRcvLOLowFrequency(centerFreq < RF32_LO_AMP_SWITCH_FEQUENCY);
					RF32HW->GetPortModule(port[direction][pair])->SetRcvRFDiscriminator(discriminator);
					RF32HW->GetPortModule(port[1-direction][pair])->SetRcvRFDiscriminator(discriminator);
					double gain = (centerFreq <= RF32_LO_MUX_SWITCH_FREQUENCY_1 || centerFreq >= RF32_LO_MUX_SWITCH_FREQUENCY_2);
					RF32HW->GetMuxModule(RF32_BRICK_PORT(port[direction][pair]), RF_MODULE_3)->SetOutputGain(gain, RF32_MUX_MOD_PORT_PORT(port[direction][pair]));
					RF32HW->GetMuxModule(RF32_BRICK_PORT(port[1-direction][pair]), RF_MODULE_3)->SetOutputGain(gain, RF32_MUX_MOD_PORT_PORT(port[1-direction][pair]));
					RF32HW->GetPortModule(port[direction][pair])->SetPortVector(RF_PORT_RCV_MODE_INCIDENT, RF32_PORT_MOD_PORT_PORT(port[direction][pair]));
				}

				//Set Module Clock count to 70 for all modules
				if (RF32HW->GetBrick(RF_BRICK_1))
				{
					for (int mod = 0; mod < 8; mod++)
					{
						RF32HW->GetBrick(RF_BRICK_1)->WriteReg16(0xC0 + mod, 70);
					}
				}

				if (RF32HW->GetBrick(RF_BRICK_2))
				{
					for (int mod = 0; mod < 8; mod++)
					{
						RF32HW->GetBrick(RF_BRICK_2)->WriteReg16(0xC0 + mod, 70);
					}
				}

				RF32DM->Wait(CF_SETUP_DELAY);
			}

			// Get SWG and HB DDC tuning words based on offset
			int freqStepIndex = (int)(offSetFromCenter/sweptCommon.freqStepSize);
			RF32_SWEPT_MEASURE_STEP_SETTING sweptStepData = RF32_DATA::GetSweptMeasureStepData(freqStepIndex);

			// Write SWG and HB DDC tuning words
			unsigned64 digTW = sweptStepData.ddcTuningWord;
			unsigned64 awgTW = sweptStepData.swgTuningWord;
			unsigned   dummyAvgs(0);
			std::vector<double> dummyFirFilters;
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "--- Frequency: %0.3f MHz ----\n", measureFreq/1e6);
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "Freq Step Index %d: Retrieved SWG Tuning Word: %lld, Dig Tuning word: %lld \n", 
				   freqStepIndex, awgTW, digTW);

			// Each modulated frequency has half the energy of the carrier frequency so we need to 
			// knock down the center frequency by 6dB by setting the digital gain of the AWG
			if(freqStepIndex > 0)
			{
				awgGainSB = 0.67 * (0.55 + freqStepIndex*0.00225);
				RF32DSPPM->WriteProperty(UTL_DSP_PR_GAIN, awg_pins, UTL_DSP_GAIN_STRUCT(UTL_DSP_GAIN_DIGITAL_TASK, awgGainSB));
			}
			else
			{
				// Center Freq
				RF32DSPPM->WriteProperty(UTL_DSP_PR_GAIN, awg_pins, UTL_DSP_GAIN_STRUCT(UTL_DSP_GAIN_DIGITAL_TASK, awgGainCF));
			}

			RF32DSPPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, awg_pins, UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_WRITE_TASK, awgTW, dummyAvgs, dummyFirFilters));
			RF32DSPPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, dig_pins, UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_WRITE_TASK, digTW, dummyAvgs, dummyFirFilters));

			// loop for incident and reflected modes
			for (unsigned short coupler = 0 ; coupler < 2 ; coupler++)
			{
				// set coupler
				for (unsigned short pair = 0 ; pair < num_pairs ; pair++)
				{
					if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "   Setting Port %d coupler to Reflected mode\n", port[1-(direction ^ coupler)][pair]);
					RF32HW->GetPortModule(port[1-(direction ^ coupler)][pair])->SetPortVector(RF_PORT_RCV_MODE_REFLECTED, RF32_PORT_MOD_PORT_PORT(port[1-(direction ^ coupler)][pair]));
				}

				RF32DSPPM->WriteProperty(UTL_DSP_PR_GENERATE_TRIGGERS, dig_pins, 1);
				triggers++;
				if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "Generated trigger %d\n", triggers);

				// wait for capture complete by polling DigHB registers
				bool done = false;
				unsigned long waitCount = 100000;
				unsigned short	address;
				unsigned long 	trig_value, stat_value;							
				while (!done && !using_sim && --waitCount)
				{			
					if (started)
					{
						if (triggers < expected_loops)
						{
							// RD:DSP_DBG_CUR_TRG
							address = 0x504; // DSP_DBG_CUR_TRG;
							UTL_DSP_REGISTER_STRUCT st1(UTL_DSP_REGISTER_READ_TASK, address, 0);
							RF32DSPPM->WriteProperty(UTL_DSP_PR_REGISTER, dig_pins, st1);
							trig_value = st1.Value & 0xFFFF;

							if (trig_value > triggers) //capture complete
							{
								done = true;
							}
						}
						else
						{
							// RD:STAT
							 address = 0x0100; // STAT;
							 UTL_DSP_REGISTER_STRUCT st2(UTL_DSP_REGISTER_READ_TASK, address, 0);
							 RF32DSPPM->WriteProperty(UTL_DSP_PR_REGISTER, dig_pins, st2);
							 stat_value = st2.Value;
							 idle =  ((stat_value & 0xF0) == 0);
							 if (idle) // final capture complete
							 {
								 done = true;
							 }
						}
					}
					else
					{
						// RD:STAT
						address = 0x0100; // STAT;
						UTL_DSP_REGISTER_STRUCT st2(UTL_DSP_REGISTER_READ_TASK, address, 0);
						RF32DSPPM->WriteProperty(UTL_DSP_PR_REGISTER, dig_pins, st2);
						stat_value = st2.Value;
						started = stat_value & 0x300; // (STAT_STRT1 | STAT_STRT0);
					}

					if (RF32DebugActive && waitCount == 1)
					{
						RF32_DEBUG(RF_DEBUG_INFO, "  DigHB Handshake timeout\n");
						RF32_DEBUG(RF_DEBUG_INFO, "   DSP_DBG_CUR_TRG 0x%x, numTrigs %d\n", trig_value, triggers);
						RF32_DEBUG(RF_DEBUG_INFO, "   STAT 0x%x\n", stat_value);
						RF32_DEBUG(RF_DEBUG_INFO, "   started: %s, idle %s\n", started ? "T":"F", idle ? "T":"F");
					}
				}
				if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "   Capture Wait %d, DSP_DBG_CUR_TRG: %d, triggers: %d, expected loops %d\n", 100000 - waitCount, trig_value, triggers, expected_loops);

			}

			// need to set the forward port back to incident for the next measure
			for (unsigned short pair = 0 ; pair < num_pairs ; pair++)
			{
				if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "   Setting Port %d coupler to Incident mode\n", port[direction][pair]);
				RF32HW->GetPortModule(port[direction][pair])->SetPortVector(RF_PORT_RCV_MODE_INCIDENT, RF32_PORT_MOD_PORT_PORT(port[direction][pair]));
			}
		}

		//Set Module Clock count to 6500 for all modules
		if (RF32HW->GetBrick(RF_BRICK_1))
		{
			for (int mod = 0; mod < 8; mod++)
			{
				RF32HW->GetBrick(RF_BRICK_1)->WriteReg16(0xC0 + mod, 6500);
			}
		}

		if (RF32HW->GetBrick(RF_BRICK_2))
		{
			for (int mod = 0; mod < 8; mod++)
			{
				RF32HW->GetBrick(RF_BRICK_2)->WriteReg16(0xC0 + mod, 6500);
			}
		}

		// terminate 1st port
		RF32Termination->Write(ipins[0], 0);

		// add user wait if applicable
		if (user_wait > 0.0 && direction == 0)
			RF32DM->Wait(user_wait);
	}
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "Swept2PortStart complete. Generated %d triggers\n", triggers);

	// make sure the digial gain is set to 1.0 after the last measure
	const FloatM1D awgGain( awg_pins.GetNumPins(), 1.0 );
	RF32DSPPM->WriteProperty(UTL_DSP_PR_GAIN, awg_pins, UTL_DSP_GAIN_STRUCT(UTL_DSP_GAIN_DIGITAL_TASK, awgGain));

	// Set the dig POS Trigger delay to 0
	const FloatM1D trigNoDelay(dig_pins.GetNumPins(), 0.0);  
	RF32DSPPM->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY, (const PinML)dig_pins, trigNoDelay);


	// disable modulation
	for (int dir = 0; dir <2; dir++)
	{
		BoolM1D mod(ipins[dir].GetNumPins(), false);
		utl_IPinMLIter i_pin;
		utl_IRBoolM1DIter i_modulation(mod, i_pin);
		for (i_pin = ipins[dir].Begin(); !i_pin.End(); i_pin++)
		{
			// get pin info
			RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
			int instance = (*i_pin).GetInstance();

			// setup modulation for each tone (if modulated)
			for (RF_TONE tone = RF_TONE_1 ; tone <= RF32SM->GetLastTone() ; ++tone)
			{
				if (RF32SM->IsModulated(tone))
				{
					if (RF32SM->GetGenerator(port, tone) != RF_GENERATOR_NONE)
					{
						RF32HW->GetGenerator(RF32SM->GetGenerator(port, tone))->SetModulation(*i_modulation);
					}
				}
				// cache it
				RF32Modulation->SetCache(instance, *i_modulation);
			}
		}
	}

	// disconnect trigger
	RF32DSPPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, dig_pins, UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_DISCONNECT_TASK, DSP_TRIGGER_START, UTL_VOID, UTL_VOID, 
																								UTL_VOID, UTL_VOID, UTL_VOID));
	// disconnect awg
	RF32DSPPM->WriteProperty(UTL_DSP_PR_CONNECT, awg_pins, 
					  UTL_DSP_CONNECT_STRUCT(UTL_DSP_DISCONNECT_TASK, DSPConnectPathM1D(awg_pins.GetNumPins(), DSP_TO_COAX2), UTL_VOID, UTL_VOID));

	//Set Module Clock count to 6500 for all modules
	if (RF32HW->GetBrick(RF_BRICK_1))
	{
		for (int mod = 0; mod < 8; mod++)
		{
			RF32HW->GetBrick(RF_BRICK_1)->WriteReg16(0xC0 + mod, 6500);
		}
	}

	if (RF32HW->GetBrick(RF_BRICK_2))
	{
		for (int mod = 0; mod < 8; mod++)
		{
			RF32HW->GetBrick(RF_BRICK_2)->WriteReg16(0xC0 + mod, 6500);
		}
	}

	// enable delays back and disable clocks
	if (system_delays)
		RF32DM->EnableAnonymousSystemDelays();
	RF32HW->DisableSBCClock(false);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SETUP::CheckPortModuleConstraint()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// mark port modules used for source and/or measure
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RF32_PR_SETUP::CheckPortModuleConstraint()
{
	// debug
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "CheckPortModuleConstraint()\n");

	// mark all port modules as available for source and measure
	bool used_src[RF32_SYSTEM_BRICKS][RF32_PORT_MODULES];
	bool used_msr[RF32_SYSTEM_BRICKS][RF32_PORT_MODULES];
	for (unsigned short brick = 0 ; brick < RF32_SYSTEM_BRICKS ; brick++)
		for (unsigned short module = 0 ; module < RF32_PORT_MODULES ; module++)
		{
			used_src[brick][module] = false;
			used_msr[brick][module] = false;
		}
	m_ports = 0;
	m_option_forced = false;
	m_same_board = false;
	m_distinct_board = false;
	PinML pins;
	UTL_RF_SETUP_PIN* p_pin = RF32SM->GetSetupToResolve()->FirstPin();
	do
	{
		// get pins and make sure the list isn't empty.  Continue if it is.
		pins = p_pin->GetPins();
		if (pins.GetNumPins() == 0)
			continue;   

		// get internal version of the pin (and filter it by hardware type)
		utl_IPinML ipins = UTL_GetInternalPinML(pins);
		ipins.SetFilter(utl_HWAttr(RF32DRV->HWTypeRF32));

		// check for single port per port module
		utl_IPinMLIter i_pin;
		for (i_pin = ipins.Begin(utl_IPinML::Remove) ; !i_pin.End() ; i_pin++)
		{
			// get pin info
			RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();

			// check if source pin
			if (p_pin->IsSource())
			{
				// check if port module already used for source
				if (used_src[RF32_BRICK_PORT(port)-+RF_BRICK_1][RF32_PORT_MOD_PORT(port)-+RF_PORT_1])
				{
					RF32SM->GetSetupToResolve()->SetResolved(false);
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid setup: More than one port used for source in the same module", UTL_VOID, NO_SITES, "Setup", RF32SM->GetSetupToResolve()->GetSetupName(), __FILE__, __LINE__);
					return false;
				}

				// mark port module as used for source
				used_src[RF32_BRICK_PORT(port)-+RF_BRICK_1][RF32_PORT_MOD_PORT(port)-+RF_PORT_1] = true;
			} //end if source

			// check if measure pin
			if (p_pin->IsMeasure())
			{
				// measure extended mode goes to HMM driver
				if (!m_extended)
                                {
					// check if port module already used for measure
					if (used_msr[RF32_BRICK_PORT(port)-+RF_BRICK_1][RF32_PORT_MOD_PORT(port)-+RF_PORT_1])
					{
						RF32SM->GetSetupToResolve()->SetResolved(false);
						UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid setup: More than one port used for measure in the same module", UTL_VOID, NO_SITES, "Setup", RF32SM->GetSetupToResolve()->GetSetupName(), __FILE__, __LINE__);
						return false;
					}

					// mark port module as used for measure
					used_msr[RF32_BRICK_PORT(port)-+RF_BRICK_1][RF32_PORT_MOD_PORT(port)-+RF_PORT_1] = true;
					m_port[m_ports] = port;
					m_option[m_ports] = p_pin->GetResourceOption(RF_MEASURE);
					m_option_forced = (m_option_forced ? m_option_forced : m_option[m_ports]);
					m_ports++;
					m_same_board = (m_same_board ? m_same_board : p_pin->IsSameBoard());
					m_distinct_board = (m_distinct_board ? m_distinct_board : p_pin->IsDistinctBoard());
				}
			} //end if measure
		} // end for ipin
	}
	while (p_pin = RF32SM->GetSetupToResolve()->NextPin());
	
        if (!m_extended && !RF32HW->IsDIGHSB())
        {
            stgcore::Licensing::InstanceContext ctx { stgcore::Licensing::InstanceContext::Mode::PerSession };
            if (m_ports > 4 && RF32_HBC4_License < 2)
            {
                if (!UTLRuntimeSupport::TestAndCheckoutLicense("HBC4", 2)) {		
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid setup: Not enough digitizer channels available and/or licensed", UTL_VOID, NO_SITES, "Setup", RF32SM->GetSetupToResolve()->GetSetupName(), 
                                                                                            "Channels Required", IntS(m_ports), "Boards Available", IntS(RF32HW->GetNumDIGs()), __FILE__, __LINE__);
                    return false;
                }
                else {
                    RF32_HBC4_License = 2;     
                }
            }
            else if (m_ports > 2 && m_ports < 5 && RF32_HBC4_License < 1)
            {
                if (!UTLRuntimeSupport::TestAndCheckoutLicense("HBC4", 1)) {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid setup: Not enough digitizer channels available and/or licensed", UTL_VOID, NO_SITES, "Setup", RF32SM->GetSetupToResolve()->GetSetupName(), 
                                                                                            "Channels Required", IntS(m_ports), "Channels Available", IntS(2), "Boards Available", IntS(RF32HW->GetNumDIGs()), __FILE__, __LINE__);
                    return false;
                }
                else {
                    RF32_HBC4_License = 1;     
                }
            }
        }	
	

	// if we got here we are good
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SETUP::ResolveMeasure()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// resolve resources used for measure (dig)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RF32_PR_SETUP::ResolveMeasure()
{
	// debug
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "ResolveMeasure()\n");

        if (m_extended)
            return true;

	// index for digitizer channels
	unsigned short dig_index[m_ports];
	
	//iterate through pins in setup to check if any of them are for a swept measurement
	UTL_RF_SETUP* rfsetup = RF32SM->GetSetupToResolve();
	bool isSwept = false;
	UTL_RF_SETUP_PIN* p_pin = rfsetup->FirstPin();
	
	while (!isSwept && p_pin)
	{
		if (p_pin->GetSetupMode() == RF_MEASURE_SWEPT)
			isSwept = true;
			
		p_pin = rfsetup->NextPin();
	}
	
	if (isSwept && RF32_SWEPTS_License < 1)
  	{
            stgcore::Licensing::InstanceContext ctx { stgcore::Licensing::InstanceContext::Mode::PerSession };
            if (!UTLRuntimeSupport::TestAndCheckoutLicense("SWEPTS", 1)) {
                rfsetup->SetResolved(false);
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "No license found for Swept-S Measurements", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
                return false;
            }
            else {
                RF32_SWEPTS_License = 1;     
            }
  	}

	bool resolved = false;

        // define options
        unsigned short option[m_ports];
        for (unsigned short port_index = 0 ; port_index < m_ports ; port_index++)
                option[port_index] = (m_option[port_index] ? m_option[port_index] : 1);

        // loop while not resolved
        unsigned short tries = 0;
        while (!resolved)
        {
                // mark digitizers as available
                tries++;
                bool dig_used[RF32_DIG_CHANNELS];
                for (unsigned short i = 0 ; i < RF32_DIG_CHANNELS ; i++)
                        dig_used[i] = false;
                bool dig_module_used[RF32_SYSTEM_BRICKS][RF32_PORT_MODULES] = { false, false, false, false, false, false, false, false};

                // loop through all ports
                unsigned short port_index;
                for (port_index = 0 ; port_index < m_ports ; port_index++)
                {
                        // get digitizer index # (1-8, or 0 if invalid) for the port using a specific option (1-6)
                        RF_BRICK brick = RF32_BRICK_PORT(m_port[port_index]);
                        RF_MODULE module = RF32_PORT_MOD_PORT(m_port[port_index]);
                        dig_index[port_index] = RF32HW->GetDIGIndex(brick, module, option[port_index]);

                        // debug
                        if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "  TRY[%d]: PORT=%d DIG=%d OPTION=%d FORCED=%d\n", tries, m_port[port_index], dig_index[port_index], option[port_index], 
                                                                                                                                                        m_option[port_index]);

                        // if first port and dig index is invalid we ran out of options
                        if (dig_index[port_index] == 0 && port_index == 0)
                        {
                                RF32SM->GetSetupToResolve()->SetResolved(false);
                                if (!m_option_forced)
                                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid setup: Cannot resolve digitizers", UTL_VOID, NO_SITES, "Setup", RF32SM->GetSetupToResolve()->GetSetupName(), __FILE__, __LINE__);
                                return false;
                        }

                        // if dig index is invalid increment options
                        if (dig_index[port_index] == 0)  //we run out of options for current one and have to go back to the previous one.
                        {
                                bool changed = false;
                                if (!m_option[port_index-1])
                                {
                                        option[port_index-1]++;
                                        for (unsigned short index = port_index ; index < m_ports ; index++)
                                                if (!m_option[index])
                                                {
                                                        option[index] = 1;        //what if option 1 is the same channel
                                                        changed = true;
                                                }
                                }
                                if (!changed)
                                {
                                        RF32SM->GetSetupToResolve()->SetResolved(false);
                                        if (!m_option_forced)
                                                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid setup: Cannot resolve digitizers", UTL_VOID, NO_SITES, "Setup", RF32SM->GetSetupToResolve()->GetSetupName(), __FILE__, __LINE__);
                                        return false;
                                }
                                break;
                        }

                        // if dig index is invalid increment options
                        if (dig_used[dig_index[port_index]-1] || m_dig_reserved[dig_index[port_index]-1] || dig_module_used[brick-RF_BRICK_1][RF32_MATRIX_OUT_MOD(dig_index[port_index], brick)-RF_MODULE_1])
                        {
                                option[port_index]++;
                                break;                   //why do we need to break?
                        }

                        // if same board is required check both channels
                        if (m_same_board && port_index >= (m_ports / 2) && dig_index[port_index] != RF32_DIG_OTHER_INDEX(dig_index[port_index - m_ports / 2]))
                        {
                                if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "  PORT[%d]=%d DIG[%d]=%d NOT SAME BOARD AS DIG[%d]=%d\n", port_index, m_port[port_index], port_index, dig_index[port_index], 
                                                                                                                                                                port_index - m_ports / 2, dig_index[port_index - m_ports / 2]);
                                option[port_index]++;
                                break;
                        }

                        // if distinct board is required check both channels
                        if (m_distinct_board && port_index >= (m_ports / 2) && dig_index[port_index] == RF32_DIG_OTHER_INDEX(dig_index[port_index - m_ports / 2]))
                        {
                                if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "  PORT[%d]=%d DIG[%d]=%d SAME BOARD AS DIG[%d]=%d\n", port_index, m_port[port_index], port_index, dig_index[port_index], 
                                                                                                                                                                port_index - m_ports / 2, dig_index[port_index - m_ports / 2]);
                                option[port_index]++;
                                break;
                        }

                        // if we got here we have a valid dig channel
                        dig_used[dig_index[port_index]-1] = true;
                        dig_module_used[brick-RF_BRICK_1][RF32_MATRIX_OUT_MOD(dig_index[port_index], brick)-RF_MODULE_1] = true;

                        // debug
                        if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "  SELECTED: PORT=%d DIG=%d\n", m_port[port_index], dig_index[port_index]);
                }

                // check if all ports processed
                if (port_index == m_ports)
                        resolved = true;
        }

	// check for success
	if (resolved)
	{
		// loop all measure pins
		unsigned short port_index = 0;
		PinML pins;
		UTL_RF_SETUP_PIN* p_pin = RF32SM->GetSetupToResolve()->FirstPin();
		do
		{
			// get pins
			pins = p_pin->GetPins();

			// if digitizers needed
			if (p_pin->IsMeasure())
			{
				// get internal version of the pin (and filter it by hardware type)
				utl_IPinML ipins = UTL_GetInternalPinML(pins);

				ipins.SetFilter(utl_HWAttr(RF32DRV->HWTypeRF32));
				int num_pins = ipins.GetNumPins();

				// loop pins
				utl_IPinMLIter i_pin;
				UnsignedM1D dig_resource(num_pins);
				utl_IRWUnsignedM1DIter i_dig_resource(dig_resource, i_pin);
				BoolM1D dig_path(num_pins);
				utl_IRWBoolM1DIter i_dig_path(dig_path, i_pin);
				for (i_pin = ipins.Begin(); !i_pin.End(); i_pin++, port_index++)
				{
					*i_dig_resource = RF32HW->GetDIGResource(dig_index[port_index]);
					*i_dig_path = RF32HW->GetDIGPath(m_port[port_index], dig_index[port_index]);
					if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "  RESOLVED: PORT=%d DIG=%d PATH=%d RES=%d\n", m_port[port_index], dig_index[port_index], *i_dig_path, *i_dig_resource);
				}

				// add digitizer pin and path to setup
				p_pin->SetDIGPins(dig_resource, dig_path);
			}
		}
		while (p_pin = RF32SM->GetSetupToResolve()->NextPin()); 
	}

  RF32DigMeasureSetup->m_st.Clear();

	// return resolved status
	return resolved;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SETUP::ResolveSource()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// resolve resources used for source (gen and awg)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_RF32_PR_SETUP::ResolveSource(const RF_SETUP_MODE setup_mode, const RF_RESOURCE_MODE resource_mode)
{
	// debug
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "ResolveSource(mode=%X, resource=%X)\n", setup_mode, resource_mode);

	// loop all pins in setup
	PinML pins;
	UTL_RF_SETUP_PIN* p_pin = RF32SM->GetSetupToResolve()->FirstPin();
	do
	{
		// get pins
		pins = p_pin->GetPins();

		// check for source bit
		if (!p_pin->GetResolved() && p_pin->IsSource() && (p_pin->GetSetupMode() & setup_mode) && (p_pin->GetResourceMode() & resource_mode))
		{
			// get internal version of the pin (and filter it by hardware type)
			utl_IPinML ipins = UTL_GetInternalPinML(pins);
			ipins.SetFilter(utl_HWAttr(RF32DRV->HWTypeRF32));

			// count pins
			int num_pins = ipins.GetNumSites() * ipins.GetNumPins();

			// get forced option if applicable
			unsigned short forced_option = p_pin->GetResourceOption(RF_SOURCE_CW);
			bool option_forced = forced_option;

			// follow generator usage
			RF_BRICK gen_brick[RF32_SOURCE_GENERATORS] = {RF_BRICK_NONE, RF_BRICK_NONE, RF_BRICK_NONE, RF_BRICK_NONE};
			bool gen_split[RF32_SOURCE_GENERATORS] = {false, false, false, false};

			// loop all ports
			utl_IPinMLIter i_pin;
			UnsignedM1D awg_resource[2][2];
			utl_IRWUnsignedM1DIter i_awg_resource[2][2];
			for (RF_MODULATION_MODE mode = RF_MODULATION_I ; mode <= RF_MODULATION_Q ; ++mode)
				for (RF_TONE tone = RF_TONE_1 ; tone <= p_pin->GetLastTone() ; ++tone)
				{
					i_awg_resource[mode-RF_MODULATION_I][tone-RF_TONE_1].Install(i_pin);
					awg_resource[mode-RF_MODULATION_I][tone-RF_TONE_1].Resize(num_pins);
					i_awg_resource[mode-RF_MODULATION_I][tone-RF_TONE_1].Install(awg_resource[mode-RF_MODULATION_I][tone-RF_TONE_1]);
				}
			unsigned short ports_resolved = 0;
			unsigned short ports = 0;
			bool brick_option[2] = { false, false};
			for (i_pin = ipins.Begin() ; !i_pin.End() ; i_pin++)
			{
				// get pin info
				RF_PORT port 	 = (RF_PORT)(*i_pin).GetBoardChannel();
				int		instance = (*i_pin).GetInstance();

				// define brick and module #
				RF_BRICK brick = RF32_BRICK_PORT(port);

				// define port as not resolved and increment port count
				bool port_resolved = false;
				ports++;

				// loop all tones
				for (RF_TONE tone = RF_TONE_1 ; tone <= p_pin->GetLastTone() ; ++tone)
				{
					// loop all options
					bool tone_resolved = false;
					unsigned short first_option = (tone == RF_TONE_1 ? (option_forced && !brick_option[brick-RF_BRICK_1] ? forced_option : 1) : 2);
					unsigned short last_option = (tone == RF_TONE_1 && option_forced && !brick_option[brick-RF_BRICK_1] ? forced_option : 2);
					brick_option[brick-RF_BRICK_1] = !(p_pin->IsSplit());
					for (unsigned short option = first_option ; option <= last_option ; option++)
					{
						// get generator number based on the mux module
						RF_GENERATOR generator = RF32HW->GetGeneratorMux(brick, (RF_MODULE)option);

						// debug
						if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "  PORT=%d TONE=%d OPTION=%d GEN=%d\n", port, tone, option, generator);

						// if valid available generator and has modulation if required
						if (generator != RF_GENERATOR_NONE)
							if (m_gen_free[generator-RF_GENERATOR_1])
								if (gen_brick[generator-RF_GENERATOR_1] == RF_BRICK_NONE || (gen_split[generator-RF_GENERATOR_1] && gen_brick[generator-RF_GENERATOR_1] == brick))
									if (!p_pin->IsModulated(tone) || (p_pin->IsModulated(tone) && RF32HW->GetAWG(generator)))
									{
										// save generator number for this port
										p_pin->SetGenerator(port, tone, generator);
										tone == RF_TONE_1 ? RF32GenIDTone1->SetCache(instance, generator) : RF32GenIDTone2->SetCache(instance, generator);

										// mark generator unavailable
										gen_brick[generator-RF_GENERATOR_1] = brick;

										// save split mode status
										gen_split[generator-RF_GENERATOR_1] = p_pin->IsSplit();

										// if modulation
										if (p_pin->IsModulated(tone))
										{
											bool awg_resolved = true;
											for (RF_MODULATION_MODE mode = RF_MODULATION_I ; mode <= RF_MODULATION_Q ; ++mode)
											{
												int resource = RF32_CONFIG::GetAWGResource(generator, mode);
												if (!m_awg_reserved[RF32_AWG_INDEXR(resource)])
													*i_awg_resource[mode-RF_MODULATION_I][tone-RF_TONE_1] = RF32_CONFIG::GetAWGResource(generator, mode);
												else
												{
													awg_resolved = false;
													break;
												}
											}
											if (!awg_resolved)
												break;
										}

										// mark tone and port, if last tone, as resolved
										tone_resolved = true;
										if (tone == p_pin->GetLastTone())
										{
											port_resolved = true;
											ports_resolved++;
										}

										// debug
										if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "  PORT=%d TONE=%d GEN=%d\n", port, tone, generator);

										// get out of loop
										break;
									}
					}

					// if tone not resolved get out of tone loop
					if (!tone_resolved)
						break;
				}

				// if port not resolved get out of pin loop
				if (!port_resolved)
					break;
			}

			// if not resolved, issue error message
			bool resolved = (ports_resolved == ports);
			if (!resolved)
			{
				RF32SM->GetSetupToResolve()->SetResolved(false);
				if (!option_forced)
					UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid setup: Cannot resolve generators/awgs", UTL_VOID, NO_SITES, "Setup", RF32SM->GetSetupToResolve()->GetSetupName(), __FILE__, __LINE__);
				return false;
			}

			// if resolved, add awg pins to setup if applicable
			else if (p_pin->GetAWGsNeeded() > 0)
				p_pin->SetAWGPins(awg_resource);

			// saved resolved status
			p_pin->SetResolved(resolved);

			// mark used generators
			if (!p_pin->IsShared())
				for (unsigned short i = 0 ; i < RF32_SOURCE_GENERATORS ; i++)
					m_gen_free[i] = (gen_brick[i] == RF_BRICK_NONE);
		}
	}
	while (p_pin = RF32SM->GetSetupToResolve()->NextPin());

	// if we got here we are good
	return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SETUP::ResolveReservedResources()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// mark dsp (awg or dig) resources reserved by user
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_SETUP::ResolveReservedResources (bool& src, bool& msr)
{
	// debug
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "ResolveReservedResources()\n");

	// mark dsp resources as not reserved
	for (unsigned short i = 0 ; i < RF32_AWG_CHANNELS ; i++)
		m_awg_reserved[i] = false;
	for (unsigned short i = 0 ; i < RF32_DIG_CHANNELS ; i++)
		m_dig_reserved[i] = false;

	// check for reserved resources (awg or dig)
	src = false;
	msr = false;
	UTL_RF_SETUP_PIN* p_pin = RF32SM->GetSetupToResolve()->FirstPin();
	do
	{
                // measure extended mode goes to HMM driver
                if (p_pin->IsMeasure() && m_extended)
                    continue;

		// get internal version of the pin (and filter it by hardware type)
		utl_IPinML ipins_rf32 = UTL_GetInternalPinML(p_pin->GetPins());
		ipins_rf32.SetFilter(utl_HWAttr(RF32DRV->HWTypeRF32));
		int rf32_pin_count = 0;
		for (utl_IPinMLIter i_pin_rf32_iter = ipins_rf32.Begin() ;!i_pin_rf32_iter.End(); i_pin_rf32_iter++)
			rf32_pin_count++;

		if (rf32_pin_count>0)
		{
		// resolve dsp reserved resources
		if (p_pin->GetSetupMode() == RF_SETUP_AWG || p_pin->GetSetupMode() == RF_SETUP_DIG)
		{
			// get internal version of the pin (and filter it by hardware type)
			utl_IPinML ipins = UTL_GetInternalPinML(p_pin->GetPins());
			const char* dsp = (p_pin->GetSetupMode() == RF_SETUP_DIG ? "dighsb" : "awghsb");
			//ipins.SetFilter(utl_HWAttr(UTL_DRIVER_MANAGER::GetDriverManager()->GetHardwareType(dsp, dsp)));

			// mark channel as unavailable
			for (utl_IPinMLIter i_pin = ipins.Begin() ; !i_pin.End() ; i_pin++)
			{
				// mark awg or dig as unavailable
				if (p_pin->GetSetupMode() == RF_SETUP_DIG)
					m_dig_reserved[RF32HW->GetDIGIndexR(i_pin->GetResource())]	= true;
				else
					m_awg_reserved[RF32_AWG_INDEXR(i_pin->GetResource())] = true;

				// debug
					if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "  RESERVED: %s[%d]\n", (p_pin->GetSetupMode() == RF_SETUP_DIG ? "DIG" : "AWG"), 
																				(p_pin->GetSetupMode() == RF_SETUP_DIG ? RF32HW->GetDIGIndexR(i_pin->GetResource()) : RF32_AWG_INDEXR(i_pin->GetResource())));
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
	while (p_pin = RF32SM->GetSetupToResolve()->NextPin());
}



//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SOURCE_SETUP::SetupSourcePortPath()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// setups source common part of the source path
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_SOURCE_SETUP::SetupSourcePortPath (const RF_PORT port, const RF32_SRC_FACTORS& factors, const double frequency, const bool locked, const unsigned short pa)
{
	// debug
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "SetupSourcePortPath(port=%d, frequency=%f, pa=%X)\n", port, frequency, pa);

	// determine brick
	RF_BRICK brick = RF32_BRICK_PORT(port);

	// determine mux module #
	RF_GENERATOR generator = RF32SM->GetGenerator(port, RF_TONE_1);
	RF_MODULE mux = (brick == RF32_BRICK_GEN(generator) ? RF32_MUX_GEN(generator) : RF32_OTHER_MUX(RF32_MUX_GEN(generator)));
 
	// determine port module input mode
	RF_PORT_SRC_MODE mode = (mux == RF_MODULE_1 ? RF_PORT_SRC_MODE_A : RF_PORT_SRC_MODE_B);

	// get mux module output dsa calfactor (from flash)
	double mux_dsa_out = RF32HW->GetMuxModule(brick, mux)->GetOutputDSACalFactor(RF32_MUX_MOD_PORT_PORT(port), factors.mux_gain, frequency);

	// get port module input dsa calfactor (rounded to 1dB steps)
	double port_dsa_in = (double)((int)(GetPortDSAInputCalFactor(port, mux, frequency)));

	// debug
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "  PORT=%d MUX=%d MODE=%d DSA(M)=%f DSA(P)=%f PA=%02X\n", port, mux, mode, mux_dsa_out, port_dsa_in, pa);

	// normal mode
	if (!locked)
	{
	// setup output stage of the mux module connected to the port
	RF32HW->GetMuxModule(brick, mux)->SetOutput(mux_dsa_out, factors.mux_gain, RF32_MUX_MOD_PORT_PORT(port), RF32SM->IsSplit());

	// setup input stage of port module
	RF32HW->GetPortModule(port)->SetSrcIn(mode, factors.port_dsa_in + port_dsa_in, factors.port_gain ? RF_PORT_SRC_GAIN_ON : RF_PORT_SRC_GAIN_OFF, pa);

	// setup output stage of port module
	RF32HW->GetPortModule(port)->SetSrcOut(RF32_PORT_MOD_PORT_PORT(port), RF32SM->IsVector() ? RF32_VECTOR_MEASURE_OUTPUT_DSA : factors.port_dsa_out);
}

	// locked mode
	else
	{
		// setup port module PA code
		RF32HW->GetPortModule(port)->SetSrcPA(pa);

		// setup port output DSA
		RF32HW->GetPortModule(port)->SetPortDSA(RF32SM->IsVector() ? RF32_VECTOR_MEASURE_OUTPUT_DSA : factors.port_dsa_out, RF32_PORT_MOD_PORT_PORT(port));
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SOURCE_SETUP::GetPortDSAInputCalFactor()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns the port module input dsa cal factor for the corresponding port, generator and frequency
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double UTL_RF32_PR_SOURCE_SETUP::GetPortDSAInputCalFactor (const RF_PORT port, const RF_MODULE mux, const double frequency, double* offset)
{
	// debug
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "GetPortDSAInputCalFactor(port=%d, mux=%d frequency=%f)\n", port, mux, frequency);

	// read internal DSA calfactor (if not nominal)
	if (!(RF32NominalCalFactor->GetCache() & RF_SRC_INT_DSA_REL_GAIN))
	{
		double* factor = RF32ReadCalFactors->Get(RF32_SCALAR_SOURCE_INTERNAL_DSA_4LSB_RELATIVE_GAIN, RF32_PORT_MOD_PORT(port), RF32_BRICK_PORT(port), mux, 0, 0, 0, 0, 0, frequency, true, offset);
		if (factor)
		{
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "  CALFACTOR: SRC STAGE0 KEY=%d:%d:%d FREQ=%f VALUE=%f\n", RF32_PORT_MOD_PORT(port), RF32_BRICK_PORT(port), mux, frequency, factor[0]);
			return factor[0];
		}
	}

	// otherwise return nominal DSA
	return 0.0;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SOURCE_SETUP::GetSourceGain()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns source gain = stage1 + stage 2 + stage 3 + stage 4
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double UTL_RF32_PR_SOURCE_SETUP::GetSourceGain (const RF_PORT port, const RF_GENERATOR generator, const RF_SRC_PATH path, const RF32_SRC_FACTORS& factors, const double frequency, 
																								const RF_ADJACENT_PORT_MODULE adjacent)
{
	// debug
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "GetSourceGain(port=%d, generator=%d, path=%d frequency=%f, adjacent=%c)\n", port, generator, path, frequency, adjacent ? 'T' : 'F');

	// calculate gain based on calfactors (if not nominal)
	const RF_NOMINAL_CAL_FACTOR nominal = RF32NominalCalFactor->GetCache();
	if (!(nominal & (RF_SRC_PRI_REF_PATH_GAIN | RF_SRC_SEC_REF_PATH_REL_GAIN | RF_SRC_OUT_DSA_REL_GAIN | RF_SRC_PA_IN_PATH_REL_GAIN)))
	{
		// get calfactor keys
		RF_SRC_PATH path_stage2 = RF32_DATA::GetSourcePathStage2(path);
		RF_SRC_PATH path_stage4 = RF32_DATA::GetSourcePathStage4(path);
		RF_DSA dsa = (RF_DSA)((unsigned short)(factors.port_dsa_out * 4));
		RF_SOURCE_SETUP_MODE mode = (RF32SM->GetTones() == 1 ? RF_SOURCE_SETUP_CW : RF_SOURCE_SETUP_2TONE);
		if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "  PORT=%d PATH(2)=%d PATH(4)=%d GEN=%d DSA=%02X MODE=%d ADJ=%d NOM=%04X\n", port, path_stage2, path_stage4, generator, dsa, mode, 
																		adjacent == RF_ADJACENT_PORT_MODULE_ACTIVE, nominal);

		// get calfactors from stages 1..4 and return total gain
		double* stage1 = RF32ReadCalFactors->Get(RF32_SCALAR_SOURCE_PRIMARY_REFERENCE_PATH_GAIN, port, mode, generator, adjacent, 0, 0, 0, 0, frequency);
		double* stage2 = RF32ReadCalFactors->Get(RF32_SCALAR_SOURCE_SECONDARY_REFERENCE_PATH_RELATIVE_GAIN, port, path_stage2, mode, generator, adjacent, 0, 0, 0, frequency); 
		double* stage3 = RF32ReadCalFactors->Get(RF32_SCALAR_SOURCE_OUTPUT_DSA_RELATIVE_GAIN, port, 0, 0, 0, 0, 0, 0, 0, frequency);
		double* stage4 = RF32ReadCalFactors->Get(RF32_SCALAR_SOURCE_PA_INPUT_CIRCUIT_PATH_RELATIVE_GAIN, port, path_stage4, mode, generator, adjacent, 0, 0, 0, frequency); 
		if (stage1 && stage2 && stage3 && stage4)
		{
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "  CALFACTOR PRI(%d,%d,%d,%d)=%f SEC(%d,%d,%d,%d,%d)=%f DSA(%d)=%f PA(%d,%d,%d,%d,%d)=%f\n", port, mode, generator, adjacent, stage1[0], port, 
																			path_stage2, mode, generator, adjacent, stage2[0], port, stage3[dsa], port, path_stage4, mode, generator, adjacent, stage4[0]);
			return (stage1[0] + stage2[0] + stage3[dsa] + stage4[0]);
		}
	}

	// otherwise return nominal gain
	return 0.0;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SOURCE_SETUP::GetSourceOutputDSAGain()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns port module output dsa gain calfactor
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double UTL_RF32_PR_SOURCE_SETUP::GetSourceOutputDSAGain (const RF_PORT port, const double dsa, const double frequency)
{
	// debug
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "GetSourceOutputDSAGain(port=%d, dsa=%f, frequency=%f)\n", port, dsa, frequency);

	// get gain calfactor (if not nominal)
	if (!(RF32NominalCalFactor->GetCache() & RF_SRC_OUT_DSA_REL_GAIN))
	{
		double* factor = RF32ReadCalFactors->Get(RF32_SCALAR_SOURCE_OUTPUT_DSA_RELATIVE_GAIN, port, (unsigned short)(dsa * 4.0), 0, 0, 0, 0, 0, 0, frequency);
		if (factor)
		{
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "  CALFACTOR: SRC DSA GAIN KEY=%d:%d FREQ=%f VALUE=%f\n", RF32_SCALAR_SOURCE_OUTPUT_DSA_RELATIVE_GAIN, port, (unsigned short)(dsa * 4.0), 
																			frequency, factor[0]);
			return factor[0];
		}
	}

	// otherwise return nominal gain
	return 0.0;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_TIME_DOMAIN_READ::Read()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// reads back capture data from the digitizer
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_TIME_DOMAIN_READ::ReadRaw (const PinM& pin, UTL_DSP_WAVEFORM* waveform, const UnsignedM& offset, const unsigned int size, FloatM2D& data, const short pin_index, 
																						const bool enable_fir)
{
	// debug
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "ReadRaw(waveform=%s, size=%ld, single pin=%c, fir=%c)\n", waveform->GetName(), size, pin_index == -1 ? 'T' : 'F', enable_fir ? 'T' : 'F');

	// load FIR filter (if applicable)
	if (enable_fir)
	{
		RF32DSPPM->WriteProperty(UTL_DSP_PR_FIR_FILTER_LOAD, pin, _fir_filter);
		if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "  FIR FILTER: LOADED\n");
	}

	// create M1D versions of data passed to struct
	UnsignedM1D offset_m1d(1, offset);
	UnsignedM1D size_m1d(1, size);

	// read time domain data when 1 pin only
	if (pin_index == -1)
	{
		// pass data to dsp driver
		UTL_DSP_WAVEFORM_READ_STRUCT st(UTL_DSP_WAVEFORM_READ_TASK, waveform, offset_m1d, size_m1d, data, DSP_DATA_TYPE_ALL, BoolS(enable_fir));
		RF32DSPPM->WriteProperty(UTL_DSP_PR_WAVEFORM_READ, pin, st);

		// read back data from dsp driver
		RF32DSPPM->ReadProperty(UTL_DSP_PR_WAVEFORM_DATA, pin, data, UTL_VOID);
		if (RF32DebugActive) RF32_MATH::ArrayDump("  TD:RAW", data);

	}

	// read time domain data when multiple pins
	else
	{
		// create temporary M2D data storage
		m_td_data.Resize(1, size);

		// pass data to dsp driver
		UTL_DSP_WAVEFORM_READ_STRUCT st(UTL_DSP_WAVEFORM_READ_TASK, waveform, offset_m1d, size_m1d, m_td_data, DSP_DATA_TYPE_ALL, enable_fir);
		RF32DSPPM->WriteProperty(UTL_DSP_PR_WAVEFORM_READ, pin, st);    

		// read back data from dsp driver
		RF32DSPPM->ReadProperty(UTL_DSP_PR_WAVEFORM_DATA, pin, m_td_data, UTL_VOID);

		// copy into user space
		data.SetValue(pin_index, m_td_data[0]);
		if (RF32DebugActive) RF32_MATH::ArrayDump("  TD:RAW", data[pin_index]);
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_TIME_DOMAIN_READ::BuildFIRFilter()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_TIME_DOMAIN_READ::BuildFIRFilter (const utl_IPinMLIter i_pin, const int dig, const double rate)
{
	// debug
	if (RF32DebugActive) 
		RF32_DEBUG(RF_DEBUG_INFO, "BuildFIRFilter(dig=%d, rate=%f)\n", dig, rate);

	// pin and hardware info
	RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
	int instance = (*i_pin).GetInstance();

	// load cal factors
	int num_factors(0);
	double* p_factors = RF32ReadCalFactors->ReadIFFrequency(port, instance, -1.0, dig, &num_factors);
	if (p_factors)
	{
		// build list of cal factors
		constexpr int num_values_per_factor(3);
		const int value_offset((RF32ConverterRate->GetCache(instance) > 250e6 ? 2 : 1));
		double frequencies[num_factors];
		double factors[num_factors];
		for (int i = 0 ; i < num_factors ; i++)
		{
			int factor_offset = i * num_values_per_factor;
			frequencies[i] = p_factors[factor_offset];
			factors[i] = p_factors[factor_offset+value_offset];
		}
		if (RF32DebugActive) 
		{
			RF32_MATH::ArrayDump("  FREQUENCIES", num_factors, frequencies);
			RF32_MATH::ArrayDump("  FACTORS", num_factors, factors);
		}

		// get pointer to filter M2D array
		double* p_fir = RF32_MATH::S1DRef(RF32TimeDomainRead->_fir_filter[(*i_pin).GetSite()][(*i_pin).GetPinIndex()]);

		// bandpass ?
		double low = frequencies[0];
		double high = frequencies[num_factors-1];
		RF_PORT_FILTER filter = RF32_CONFIG::GetRcvFilter(RF32FilterType->GetCache(instance), RF32FilterFrequency->GetCache(instance));
		if (filter == RF_PORT_FILTER_BP_1MHZ)
		{
			low = 850e3;
			high = 1250e3;
		}

		RF32_MATH::TimeDomainFilter(frequencies, factors, num_factors, floor(fabs(RF32LOOffset->GetCache(instance)) / (rate / 2)), rate, p_fir, low, high);
		if (RF32DebugActive) 
			RF32_MATH::ArrayDump("  FIR", RF32_FILTER_SAMPLES, p_fir);
	}
}


/**
 * @brief Calculates the generator calibration factors for a given RF generator.
 *
 * This function computes the step error for a given RF generator based on the calibration factors.
 * It adjusts the generator level and/or MUX_IN_DSA (Digital Step Attenuator)  based on the calibration data.
 *
 * @param generator The RF generator for which the calibration factors are to be calculated.
 * @param frequency The frequency at which the calibration factors are to be calculated.
 * @param genLevel The generator level for which the calibration factors are to be calculated.
 * @param steperr_dsa Reference to a double where the DSA step error will be stored.
 * @return The generator step error.
 */
double UTL_RF32_PR_SOURCE_SETUP::GetGeneratorCalfactors(const RF_GENERATOR generator, const double frequency, const double genLevel, double &steperr_dsa)
{
	double steperr_gen = 0.0;
	steperr_dsa = 0.0;

	// calculate gain based on calfactors (if not nominal)
	const RF_NOMINAL_CAL_FACTOR nominal = RF32NominalCalFactor->GetCache();
	if (!(nominal & RF_SRC_GEN_STEP_ERROR_NOMINAL || nominal & RF_NOMINAL_CAL_FACTOR_ALL_SRC) && frequency >= 5e9)
	{
		double *stepErrors = RF32ReadCalFactors->Get(RF32_SOURCE_GEN_STEP_ERROR, generator, 0, 0, 0, 0, 0, 0, 0, frequency);

		if (stepErrors)
		{
			// Data format
			// [0] = StartLevel
			// [1] = LevelStep
			// [3] = NumLevels
			// [4..N] = genStepCalfactors
			const double START_LEVEL = stepErrors[0];
			const double LEVEL_STEP = stepErrors[1];
			const size_t NUM_LEVELS = stepErrors[2];
			const int GEN_CALFAC_START_INDEX = 3;

			const double STOP_LEVEL = START_LEVEL + ((NUM_LEVELS - 1) * LEVEL_STEP);
			const double gen_level = genLevel < START_LEVEL ? START_LEVEL : genLevel;

			if (gen_level >= START_LEVEL && gen_level <= STOP_LEVEL)
			{
				int calculatedIndex = static_cast<int>(std::round((gen_level - START_LEVEL) / LEVEL_STEP)) + GEN_CALFAC_START_INDEX;

				if (calculatedIndex >= GEN_CALFAC_START_INDEX && calculatedIndex < (NUM_LEVELS + GEN_CALFAC_START_INDEX))
				{
					steperr_gen = stepErrors[calculatedIndex];
				}
				else
				{
                    //never get here
					std::cout << "GetGeneratorStepError Error: Level, calculatedIndex out of bounds = " << genLevel << " , " << calculatedIndex << " , " << NUM_LEVELS << std::endl;
					return steperr_gen;
				}

				if (steperr_gen <= -0.125) // Negative steps,  just pump up the gen_level
				{
					double new_inputGenLvl = gen_level - steperr_gen;
					int new_calculatedIndex = ((new_inputGenLvl - START_LEVEL) / LEVEL_STEP) + GEN_CALFAC_START_INDEX;

					double new_stepErr = 0;
					if (new_calculatedIndex >= GEN_CALFAC_START_INDEX && new_calculatedIndex < (NUM_LEVELS + GEN_CALFAC_START_INDEX))
					{
						new_stepErr = stepErrors[new_calculatedIndex];
					}
					else
					{
						// std::cout << "Error: new_calculatedIndex out of bounds" << std::endl;
						return steperr_gen;
					}

					if ((new_stepErr - steperr_gen) > 0.2) // if its the transition point then use mux_dsa_in to bring the level down otherwise dont use any steperr_dsa.
					{
						steperr_dsa = new_stepErr - steperr_gen;
					}
				}
				else if (steperr_gen >= 0.125) // positive steps, compensate with mux_dsa_in DSA and don't touch gen_level
				{
					steperr_dsa = steperr_gen;
					steperr_gen = 0.0;
				}
			}
		}
	}

	// debug
	if (RF32DebugActive)
		RF32_DEBUG(RF_DEBUG_INFO, "GetGeneratorStepError(generator=%d, frequency=%f, genlevel=%c, steperr_gen=%c)\n", generator, frequency, genLevel, steperr_gen);

	//  otherwise return nominal gain
	return steperr_gen;
}

