//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// raven_write.cpp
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

// unison
#include <UTLSerMapIterSupport.h>
#include "dev/UTLFocusFrequencySupport.h"

#include "dev/UTL_ModelSupport.h"

#include <cmath>
#include "stgcore/licensing/server/InstanceContext.h"
// c++

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace RAVEN;


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_DIG_MEASURE_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_DIG_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG("UTL_RAVEN_PR_DIG_MEASURE_SETUP::Write()");

	// get reference to struct
	const UTL_RF_DIG_MEASURE_STRUCT& st = (const UTL_RF_DIG_MEASURE_STRUCT&)value;

	// get digs pins
	PinML dig_pins = RAVENSM->GetDIGPins();
	unsigned short num_pins = dig_pins.GetNumPins();

	// check for down conversion
	bool bcomplex = (st.Task == UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK);

	// calculate actual sample rate
	unsigned int modulo = 1;
	FloatM sample_rate, converter_rate;
	UnsignedM decimation_ratio;
	double min_rate = RAVENConverterRate->MinConverterRate();
	double max_rate = RAVENConverterRate->MaxConverterRate();
	if (st.DecimationRatio == UTL_VOID)
	{
		sample_rate = st.SampleRate;
		UnsignedM decimation_stages = sample_rate >= min_rate ? 0 : MATH.Log(min_rate * 2.0 / sample_rate) / MATH.Log(2.0);
		decimation_ratio = MATH.Pow(2, decimation_stages);
		converter_rate = sample_rate * decimation_ratio / RFS::MATH::UndersamplingFactor(st.SampleRate, max_rate);
		modulo = RFS::MATH::ResequencingModulo(st.SampleRate, max_rate, st.Samples, bcomplex);
	}
	else
	{
		decimation_ratio = (int)st.DecimationRatio;
		converter_rate = st.SampleRate;
		sample_rate = converter_rate / decimation_ratio;
		modulo = RFS::MATH::ResequencingModulo(st.SampleRate / st.DecimationRatio, max_rate, st.Samples, bcomplex);
	}

	// clear readback parameters
	RAVENDSPPM->WriteProperty(UTL_DSP_PR_READ_SETUP, dig_pins, UTL_DSP_READ_SETUP_STRUCT(UTL_DSP_READ_SETUP_TASK, 1, 0.0, 0.0, 1, modulo));
        {
            stgcore::Licensing::InstanceContext ctx { stgcore::Licensing::InstanceContext::Mode::PerSession };
	    // check ADC license
            if (!RAVENDRV->IsDiag() && converter_rate > 250000000 && !UTLRuntimeSupport::TestAndCheckoutLicense("HBF400", 1))
            {	
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "No license found for 400MHz ADC", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
			return;
	    }
        }

	// loop pins and create waveforms
	FloatM filter_frequency = st.FilterFrequency;
	StringM1D waves(num_pins);
	for (unsigned short pin_index = 0; pin_index < num_pins; pin_index++)
	{
		// look for waveform, if not found, create one
		StringS wave = "__RAVEN_" + dig_pins[pin_index].GetName();
		UTL_DSP_ARBITRARY_WAVEFORM* waveform = new UTL_DSP_ARBITRARY_WAVEFORM(wave, dig_pins[pin_index], bcomplex ? UTL_COMPLEX : UTL_REAL);
		RAVENWM->Add(waveform);

		// set waveform parameters
		waveform->SetSampleRate(sample_rate);
		waveform->SetPoints(st.Samples);
		waveform->SetUTPAverages(st.AverageMode == RF_AVERAGE_UTP ? st.Averages : UnsignedM(1));
		waveform->SetLoopCount(st.Loops);
		waveform->SetRange(1.0);
		filter_frequency = st.FilterFrequency;
		waveform->SetFilterFrequency(st.FilterFrequency);
		waveform->SetFilter(st.FilterType == DSP_FILTER_LOW_PASS ? DSP_FILTER_BYPASS : (DSP_FILTER_TYPE)st.FilterType);
		filter_frequency = (st.FilterType == DSP_FILTER_BANDPASS ? st.FilterFrequency : FloatM(1e9));
		waveform->SetDecimationRatio(!st.LowSampling && st.DecimationRatio != UTL_VOID ? st.DecimationRatio : UTL_VOID);
		waveform->SetSelection(0, 0);

		// select waveform
		RAVENWM->Select(waveform, dig_pins[pin_index]);

		// save waveform name
		waves.SetValue(pin_index, wave);
	}

	// send selected waveform names to the physical driver
	RAVENDSPPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, dig_pins, waves);

	// set precision
	bool low_precision = (st.Precision == RF_LOW_PRECISION || st.Precision == UTL_VOID);
	if (st.Precision == UTL_VOID && st.AverageMode == RF_AVERAGE_UTP && st.Averages > 1)
		low_precision = false;
	RAVENDSPPM->WriteProperty(UTL_DSP_PR_LOW_PRECISION_MODE, dig_pins, BoolM1D(num_pins, low_precision));

	// set under sampling
	RAVENDSPPM->WriteProperty(UTL_DSP_PR_LOW_SAMPLING_MODE, dig_pins, BoolM1D(num_pins, BoolM(st.LowSampling)));

	// set down conversion
	FloatM if_frequency = (bcomplex ? (st.FrequencyType == RF_IF_FREQUENCY ? st.Frequency : st.Carrier - st.Frequency) : FloatM(0.0));
	FloatM lo_frequency = (bcomplex ? (st.FrequencyType == RF_LO_FREQUENCY ? st.Frequency : st.Carrier - st.Frequency) : FloatM(0.0));
	RAVENDSPPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, dig_pins, UTL_DSP_DOWNCONVERSION_STRUCT(bcomplex ? UTL_DSP_DOWNCONVERSION_ENABLE_TASK : UTL_DSP_DOWNCONVERSION_DISABLE_TASK,
																																															 FloatM1D(num_pins, st.Carrier), FloatM1D(num_pins, if_frequency)));

	// set UTP sync mode
	RAVENDSPPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, dig_pins, BoolM1D(num_pins, BoolM(st.UTPSync)));

	// set DDC sync mode
	RAVENDSPPM->WriteProperty(UTL_DSP_PR_SYNCHRONIZE_DDC, dig_pins, BoolM1D(num_pins, BoolM(bcomplex && st.SyncDDC)));

	// set internal trigger
	UTL_DSP_TRIGGER_CONNECT_TASK_ENUM task = (st.UseInternalTrigger && st.Loops > 1 ? UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK : UTL_DSP_TRIGGER_DISCONNECT_TASK);
	RAVENDSPPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, dig_pins, UTL_DSP_TRIGGER_CONNECT_STRUCT(task, DSP_TRIGGER_START, DSP_TRIGGER_RISING, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));

	// connect to coax
	BoolM1D coax_a = RAVENSM->GetDIGSystemCoax();
	utl_IPinMLIter i_pin;
	utl_IPinML idig_pins = UTL_GetInternalPinML(dig_pins);
	DSPConnectPathM1D connect_path(num_pins);
	utl_IRWEnumM1DIter i_connect_path(connect_path, i_pin);
	utl_IRBoolM1DIter i_coax_a(coax_a, i_pin);
	for (i_pin = idig_pins.Begin(); !i_pin.End(); i_pin++)
	{
		*i_connect_path = (*i_coax_a ? DSP_TO_COAX2 : DSP_TO_COAX1);
    if (RAVENDebugActive)
      RAVEN_DEBUG(RF_DEBUG_INFO, "  DIG: CHANNEL=%d INSTANCE=%d COAX=%d\n", i_pin->GetBoardChannel(), i_pin->GetInstance(), *i_connect_path == DSP_TO_COAX2 ? 2 : 1);
	}
	RAVENDSPPM->WriteProperty(UTL_DSP_PR_CONNECT, dig_pins, UTL_DSP_CONNECT_STRUCT(UTL_DSP_CONNECT_TASK, connect_path, DSPConnectModeS(DSP_MODE_SE), ConnectMethodS(CONNECT_REPLACE)));

	// loop pins
	for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
	{
		// get pin info
		SITE site = i_pin->GetSite();
		int instance = i_pin->GetInstance();
		unsigned pinIndex = i_pin->GetPinIndex();

		// cache data
		RAVENSampleRate->SetCache(instance, sample_rate[site]);
		RAVENSamples->SetCache(instance, st.Samples);
		RAVENResolutionBandwidth->SetCache(instance, sample_rate[site] / st.Samples);
		RAVENDigFilterFrequency->SetCache(instance, filter_frequency[site]);
		RAVENAverages->SetCache(instance, st.Averages);
		RAVENAverageMode->SetCache(instance, st.AverageMode);
		RAVENPrecision->SetCache(instance, low_precision ? RF_LOW_PRECISION : RF_HIGH_PRECISION);
		RAVENDownConversion->SetCache(instance, bcomplex);
		RAVENLowSampling->SetCache(instance, st.LowSampling);
		RAVENCarrier->SetCache(instance, bcomplex ? (double)st.Carrier[site] : 0.0);
		RAVENLoops->SetCache(instance, st.Loops);
		RAVENDigLOFrequency->SetCache(instance, lo_frequency[site]);
		RAVENDigIFFrequency->SetCache(instance, if_frequency[site]);
		RAVENConverterRate->SetCache(instance, converter_rate[site]);
		RAVENDecimationRatio->SetCache(instance, decimation_ratio[site]);
		RAVENBin->SetCache(instance, bcomplex ? 0 : RFS::MATH::Bin(st.Samples, sample_rate[site], RAVENIFFrequency->GetCache(instance), lo_frequency[site]));
	}

	// save local data
	m_averages = st.Averages;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_ENVELOPE_POWER::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_ENVELOPE_POWER::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG("UTL_RAVEN_PR_ENVELOPE_POWER::Write()");

	// get reference to struct
	const UTL_RF_ENVELOPE_POWER_STRUCT& st = (const UTL_RF_ENVELOPE_POWER_STRUCT&)value;

	// get digs pins
	PinML dig_pins = RAVENSM->GetDIGPins();
	unsigned short num_pins = dig_pins.GetNumPins();

	// send to digitizer
	RAVENDSPPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_WINDOW, dig_pins, st.Window);
	RAVENDSPPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_HOLD, dig_pins, st.Hold);
	RAVENDSPPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_RATIO, dig_pins, st.Ratio);
	RAVENDSPPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_SET, dig_pins, BoolM1D(num_pins, true));
	if (RAVENDebugActive)
		std::cout << "UTL_RAVEN_PR_ENVELOPE_POWER::Write() WINDOW:" << st.Window << " HOLD: " << st.Hold << " RATIO:" <<  st.Ratio << std::endl;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_GENERATOR_COMMAND::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_GENERATOR_COMMAND::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG("UTL_RAVEN_PR_GENERATOR_COMMAND::Write()");

	// get reference to struct
	const UTL_RF_GENERATOR_COMMAND_STRUCT& st = (const UTL_RF_GENERATOR_COMMAND_STRUCT&)value;

	// loop pins
	utl_IPinMLIter i_pin;
	for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
	{
		// get pin info
		RF_PORT port = (RF_PORT)i_pin->GetBoardChannel();

		// define generator # based on setup mode
		RF_GENERATOR generator = RAVENSM->IsSource() ? RAVENSM->GetGenerator(port, RF_TONE_1) : RF_GENERATOR_5;

		// send command
		if (st.Task == UTL_RF_GENERATOR_COMMAND_TASK)
			RAVENHW->GetGenerator(generator)->SendCommand(string(st.Command));

		else if (st.Task == UTL_RF_GENERATOR_RESPONSE_TASK)
			st.Response.SetValue(i_pin->GetPinIndex(), StringM(RAVENHW->GetGenerator(generator)->ReadResponse().c_str()));
	}
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_IF_OUTPUT_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// connect/disconnect IF OUTPUT relay
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_IF_OUTPUT_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG("UTL_RAVEN_PR_IF_OUTPUT_SETUP::Write()");

  // disable quiet mode
	RAVENHW->EnableSBCClock();

	// get reference to struct
	const UTL_RF_CONNECT_IF_OUTPUT_STRUCT& st = (const UTL_RF_CONNECT_IF_OUTPUT_STRUCT&)value;

  // loop pins
	utl_IPinMLIter i_pin;
	for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
	{
		// get pin info
		int instance = i_pin->GetInstance();
		RF_PORT port = (RF_PORT)i_pin->GetBoardChannel();
		RF_BRICK brick = RAVEN_BRICK_PORT(port);

		// connect
		if (UTL_RF_CONNECT_TASK == st.Task)
		{
            RAVENHW->GetBrick(brick)->ConnectIFOutput(RAVEN_PORT_MOD(port));
            RAVENIFOutput->SetCache(instance, CONNECT_ON);
			RAVENIFOutputPath->outputSettings[(port - 1) % 2] |= (int)MONITOR_CONN;
        }
    
        // disconnect
        else {
            RAVENHW->GetBrick(brick)->DisconnectIFOutput(RAVEN_PORT_MOD(port));
            RAVENIFOutput->SetCache(instance, CONNECT_OFF);
            RAVENIFOutputPath->outputSettings[(port - 1) % 2] &= ~(int)MONITOR_CONN;
        }
    
        // cache
        RAVENIFOutputPath->SetCache(instance, RF_IF_TO_ANALOG_MONITOR);
    }

    // enable quiet mode
	RAVENHW->DisableSBCClock();
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_INITIALIZE::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// initializes the RAVEN hardware
// 0 = RF_INITIALIZE_FULL
// 1 = RF_INITIALIZE_PARTIAL
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_INITIALIZE::Write(const int& value)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG("UTL_RAVEN_PR_INITIALIZE::Write(full=%c)", value == 0 ? 'T' : 'F');

    if (!RAVENHW)
        return;

	// enable clock
	//RAVENHW->EnableSBCClock();

	// intialize hardware
	bool full = (value == 0);
	RAVENHW->Initialize(full);

	// disable clock
	//RAVENHW->DisableSBCClock();

	// hardware dump
	if (RAVENDebugActive)
		RAVENHW->Dump();

	// initialize cache
	if (full)
		RAVENDRV->InitializeEntirePropertyCache();

	// initialize DSP
	if (full) {
        // internal DIGHB (1/2) / external M9203A (3/4)
		for (int dig = 1; dig <= RAVEN_DIG_CHANNELS; dig++) // Include internal and external Digs
			if (RAVENHW->GetDIGResource(dig) > 0) {
				std::vector<int> resources;
				resources.push_back(-1);
				SITE next_site = SITE_1;
				for (SiteIter site = ActiveSites.Begin(); !site.End(); ++site) {
					if (*site > next_site)
						for (SITE deactivated_site = next_site; deactivated_site <= (SITE)((int)(*site) - 1); deactivated_site = (SITE)((int)deactivated_site + 1))
							resources.push_back(-1);
					resources.push_back(RAVENHW->GetDIGResource(dig));
					if (RAVENDebugActive)
						RAVEN_DEBUG(RF_DEBUG_INFO, "RES: DIG[%d]=%d\n", dig, resources.back());
					next_site = (SITE)((int)(*site) + 1);
				}
				PinM pin = UTL_AllocateDynamicPin("DIG_RESET", resources);
				//DSP.Initialize(pin);
				UTL_DeallocDynamicPin(pin);
			}
			
        // internal SWGHSB (1/2) / external M9336A (3/4)
        for (RF_GENERATOR generator = RF_GENERATOR_1; generator <= RF_GENERATOR_4; ++generator)
			for (RF_MODULATION_MODE modulation = RF_MODULATION_I; modulation <= RF_MODULATION_Q; ++modulation)
				if (RAVENHW->GetAWGResource(generator, modulation) > 0) {
					std::vector<int> resources;
					resources.push_back(-1);
					SITE next_site = SITE_1;
					for (SiteIter site = ActiveSites.Begin(); !site.End(); ++site) {
						if (*site > next_site)
							for (SITE deactivated_site = next_site; deactivated_site <= (SITE)((int)(*site) - 1); deactivated_site = (SITE)((int)deactivated_site + 1))
								resources.push_back(-1);
						resources.push_back(RAVENHW->GetAWGResource(generator, modulation));
						if (RAVENDebugActive)
							RAVEN_DEBUG(RF_DEBUG_INFO, "RES: AWG[%d:%d]=%d\n", (int)generator, (int)modulation, resources.back());
						next_site = (SITE)((int)(*site) + 1);
					}
					PinM pin = UTL_AllocateDynamicPin("SWG_RESET", resources);
					//DSP.Initialize(pin);
					UTL_DeallocDynamicPin(pin);
				}
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_MEASURE_LO_FREQUENCY::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stes the LO frequency
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_MEASURE_LO_FREQUENCY::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// get reference to struct
	const UTL_RF_MEASURE_LO_FREQUENCY_STRUCT& st = (const UTL_RF_MEASURE_LO_FREQUENCY_STRUCT&)value;

	utl_IPinMLIter i_pin;
	utl_IRFloatM1DIter i_frequency(st.Frequency, i_pin);
	utl_IRFloatM1DIter i_offset(st.Offset, i_pin);
	for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
	{
		// get pin info
		int instance = i_pin->GetInstance();

		// setup generator
		RFS::LO_DATA lo_data = RAVENHW->SetupLOGenerator(*i_offset, *i_frequency);

		// cache it
		RAVENIFFrequency->SetCache(instance, lo_data.if_frequency);
		RAVENLOFrequency->SetCache(instance, lo_data.frequency);
		RAVENLOOffset->SetCache(instance, lo_data.offset);
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_MEASURE_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG("UTL_RAVEN_PR_MEASURE_SETUP::Write()");

	// get reference to struct
	const UTL_RF_MEASURE_STRUCT& st = (const UTL_RF_MEASURE_STRUCT&)value;

	// save resolution bandwidth and frequency (scalar values)
	double band = st.ResolutionBandwidth.GetScalarValue();

	//spr 141942- measure frequency now has a validate method to check that the FloatM is scalar or contains
	//equal values for all sites, since RAVEN only supports a single measure frequency at a time
	SiteIter si = ActiveSites.Begin();
	double frequency = st.Frequency[*si][0];

	// get measure setup based on resolution bandwidth
	RAVEN_MEASURE_DATA msr_data = RAVEN_DATA::GetMeasureData(band);

	// get number of pins
	unsigned short num_pins = pins.GetNumPins();

	// setup digitizer (if not log amp measure)
	if (RAVENSM->UseDigitizer())
	{
		UTL_RF_DIG_MEASURE_TASK_ENUM task = (band == 0.0 ? UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK : UTL_RF_DIG_MEASURE_TASK);
		RAVENDigMeasureSetup->Write(pins, UTL_RF_DIG_MEASURE_STRUCT(task, msr_data.samples, msr_data.sample_rate, UTL_VOID, DSP_FILTER_LOW_PASS, 1e9, st.Averages, st.AverageMode, UTL_VOID, 1, false,
																																msr_data.if_frequency, RF_IF_FREQUENCY, 0.0, false, false, true, DSP_CONVERTER_AUTO));
	}

	// setup measure
	RAVENUserMeasureSetup->Write(pins, UTL_RF_USER_MEASURE_STRUCT(st.Task, st.Mode, st.Level, st.Frequency, UnsignedM1D(num_pins, UnsignedM(st.Harmonic)), FloatM1D(num_pins, msr_data.if_frequency),
																																RF_FILTER_LOW_PASS, FloatM1D(num_pins, 1e6), FloatM1D(num_pins, 7e6), UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, st.SyncMode,
																																RF_IF_PATH_AUTO, RF_RCV_PATH_UNKNOWN, true));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_MEASURE_START::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_MEASURE_START::Write(const utl_IPinML& pins, const int& value)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG("UTL_RAVEN_PR_MEASURE_START::Write()");

	// check measure type
	switch(m_task)
	{
		case UTL_RF_MEASURE_SETUP_TASK:
			StartScalar(pins);
			break;
		case UTL_RF_USER_MEASURE_SETUP_TASK:
			StartScalar(pins);
			break;
		case UTL_RF_HARMONICS_MEASURE_SETUP_TASK:
			StartScalar(pins);
			break;
		case UTL_RF_NOISE_TERMINATION_MEASURE_SETUP_TASK:
			StartNoise(pins, true);
			break;
		case UTL_RF_NOISE_YFACTOR_MEASURE_SETUP_TASK:
			StartNoise(pins, false);
			break;
		case UTL_RF_VECTOR_1PORT_MEASURE_SETUP_TASK:
			StartVector1Port(pins);
			break;
		case UTL_RF_VECTOR_2PORT_MEASURE_SETUP_TASK:
			StartVector2Port(pins);
			break;
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_MODULATION::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// enables/disables modulation
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_MODULATION::Write(const utl_IPinML& pins, const BoolM1D& modulation)
{
	utl_IPinMLIter i_pin;
	utl_IRBoolM1DIter i_modulation(modulation, i_pin);
	for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
	{
		// get pin info
		int instance = i_pin->GetInstance();
		RF_PORT port = (RF_PORT)i_pin->GetBoardChannel();

		// setup modulation for each tone (if modulated)
		for (RF_TONE tone = RF_TONE_1; tone <= RAVENSM->GetLastTone(); ++tone)
			if (RAVENSM->IsModulated(tone))
				RAVENHW->GetGenerator(RAVENSM->GetGenerator(port, tone))->SetModulation(*i_modulation);

		// cache it
		SetCache(instance, *i_modulation);
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_QUIET_MODE::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// enables/disables Quiet Mode
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_QUIET_MODE::Write(const BoolS& QuietMode)
{
	if (QuietMode)
		RAVENHW->DisableSBCClock();
	else
		RAVENHW->EnableSBCClock();

	// set cache
	this->SetCache(QuietMode);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_NOISE_MEASURE_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_NOISE_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG("UTL_RAVEN_PR_NOISE_MEASURE_SETUP::Write()");

	// get reference to struct
	const UTL_RF_NOISE_MEASURE_STRUCT& st = (const UTL_RF_NOISE_MEASURE_STRUCT&)value;

	// calculate # loops (based on noise mode and # of averages)
	unsigned long loops = (st.Task == UTL_RF_NOISE_YFACTOR_MEASURE_SETUP_TASK ? 2 : 1) * st.Averages;

	// setup digitizer
	utl_IPinML dig_pins = UTL_GetInternalPinML(RAVENSM->GetDIGPins());
                                                                                     
        RAVENDigMeasureSetup->Write(pins, UTL_RF_DIG_MEASURE_STRUCT(UTL_RF_DIG_MEASURE_TASK, RAVEN_NOISE_SAMPLES, RAVEN_NOISE_SAMPLE_RATE, UTL_VOID, DSP_FILTER_LOW_PASS, 45e6, st.Averages, RF_AVERAGE_POWER,
                                          UTL_VOID, st.Averages, true, UTL_VOID, UTL_VOID, UTL_VOID, false, false, true, DSP_CONVERTER_AUTO));

	// setup source noise
	if (st.Task == UTL_RF_NOISE_YFACTOR_MEASURE_SETUP_TASK)
		RAVENSourceNoiseSetup->Write(UTL_GetInternalPinML(st.SrcPins), st.SrcFrequency);

	// setup measure (do not apply scalar measure cal factors)
	unsigned short num_pins = pins.GetNumPins();

	RAVENUserMeasureSetup->Write(pins, UTL_RF_USER_MEASURE_STRUCT(st.Task, RF_SCALAR, FloatM1D(num_pins, -200.0), st.Frequency, UnsignedM1D(num_pins, 1), FloatM1D(num_pins, RAVEN_NOISE_LO_OFFSET),
        RF_FILTER_LOW_PASS, FloatM1D(num_pins, 45e6), FloatM1D(num_pins, 7e6), UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, RF_IF_PATH_GAIN, RF_RCV_PATH_2, false));


	// loop all pins
	utl_IPinMLIter i_pin, i_srcpin, i_dig_pin;
	utl_IPinML src_pins = UTL_GetInternalPinML(st.SrcPins);
	utl_IRFloatM1DIter i_frequency(st.Frequency, i_pin);
	utl_IRFloatM1DIter i_src_frequency(st.SrcFrequency, i_pin);
	utl_IRFloatM1DIter i_dut_gain;
	if (!(st.DUTSparameters == UTL_VOID))
	{
        NoiseDUTSpar = st.DUTSparameters;
	}
	else
	{
        NoiseDUTSpar.Resize(num_pins, 8, RAVEN_NO_FLOAT);
        
        // Only use DUTGain if there are no DUTSparameters
        if (!(st.DUTGain == UTL_VOID))
        {
            i_dut_gain.Install(i_pin);
            i_dut_gain.Install(st.DUTGain);
        }
	}
	for (i_pin = pins.Begin(), i_dig_pin = dig_pins.Begin(), i_srcpin = src_pins.Begin(); !i_pin.End(); i_pin++, i_srcpin++, i_dig_pin++)
	{
		// get pin info
		SITE site = i_pin->GetSite();
		int instance = i_pin->GetInstance();
		RF_PORT port = (RF_PORT)i_pin->GetBoardChannel();
		RF_PORT src_port = (RF_PORT)i_srcpin->GetBoardChannel();

		// cache data
		if (st.DUTSparameters == UTL_VOID)
		{
		RAVENDUTGain->SetCache(instance, st.DUTGain == UTL_VOID ? RAVEN_NO_FLOAT : *i_dut_gain);
		}		
		RAVENNoiseSourceFrequency->SetCache(instance, *i_src_frequency);

		// add measure and source frequency to focus frequency file
		UTLFocusFrequencySupport::AddFocusFreqData("RF_SETUP_NOISE", port, *i_frequency);
		if (*i_src_frequency != *i_frequency)
			UTLFocusFrequencySupport::AddFocusFreqData("RF_SETUP_NOISE", port, *i_src_frequency);
	}

	// store local data
	m_pins = st.SrcPins;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_NOISE_SOURCE::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// turns noise source on and off
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_NOISE_SOURCE::Write(const utl_IPinML& pins, const RFNoiseSourceM1D& noise)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG("UTL_RAVEN_PR_NOISE_SOURCE::Write()");

	// enable clocks
	RAVENHW->EnableSBCClock();

	// loop pins
	utl_IPinMLIter i_pin;
	utl_IREnumM1DIter i_noise(noise, i_pin);
	for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
	{
		// get pin info
		int instance = i_pin->GetInstance();
		RF_PORT port = (RF_PORT)i_pin->GetBoardChannel();

		// setup source input path for noise
		RAVENHW->GetPortModule(port)->SetSrcIn(RF_PORT_SRC_MODE_B, 0.0); // fixed - was passing in port num instead of DSA value to SetSrcIn(const RF_PORT_SRC_MODE mode, const double srcDSA) 
		RAVENHW->GetPortModule(port)->SetSrcNoise(*i_noise == RF_NOISE_ON);

		// noise source on
		if (*i_noise == RF_NOISE_ON)
		{
			// get dsa calfactor (if not nominal)
			double dsa = 0.0;
			if (!(RAVENNominalCalFactor->GetCache() & RF_NOISE_SRC))
			{
				double frequency = RAVENSourceNoiseSetup->GetCache(instance);
				double* factors = RAVENReadCalFactors->Get(RAVEN_NOISE_SOURCE, port, 0, 0, 0, 0, 0, 0, 0, frequency, false);
				if (factors)
					dsa = factors[1];
			}

			// setup port module
			RAVENHW->GetPortModule(port)->SetSrcOut(RAVEN_PORT_MOD_PORT(port), 0);
		}

		// noise source off
		else
			RAVENHW->GetPortModule(port)->ResetPort(RAVEN_PORT_MOD_PORT(port));

		// cache it
		SetCache(instance, *i_noise);
	}

	// disable clocks
	RAVENHW->DisableSBCClock();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_PREPARE::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_PREPARE::Write(const int& value)
{
   // debug
   if (RAVENDebugActive) RAVEN_DEBUG("UTL_RAVEN_PR_PREPARE::Write()");
    
   // Bail out in a mixed brick system with Dragon if the setup is not applicable
   if (!RAVENSM->IsHWTypeValid(RAVENDRV->HWTypeRAVEN))
       return;
        
    // Bail out in a mixed brick system with Dragon if the setup is not applicable
    if (!RAVENSM->IsHWTypeValid(RAVENDRV->HWTypeRAVEN))
        return;
        
   // for HB only
   if (!(RAVENNominalCalFactor->GetCache() & RF_NOMINAL_CAL_FACTOR_ALL_MSR) &&
       (RAVENMeasureStart->m_task == UTL_RF_USER_MEASURE_SETUP_TASK || RAVENMeasureStart->m_task == UTL_RF_MEASURE_SETUP_TASK || RAVENMeasureStart->m_task == UTL_RF_HARMONICS_MEASURE_SETUP_TASK))
   {
      // turn on SBC Clock
      RAVENHW->EnableSBCClock();

      // loop setup pins
      UTL_RF_SETUP_PIN *p_pin = RAVENSM->FirstPin();
      do
      {
         // check for measure only
         if (p_pin->IsMeasure())
         {

            // loop selected waveforms
            PinML setup_pins = p_pin->GetDIGPins();
            UTL_CONST_WAVEFORM_ITERATOR i_waveform;
            UTL_WAVEFORM *waveform = RAVENWM->GetFirstSelectedWaveform(i_waveform);
            bool selected = false;
            while (waveform)
            {
               PinML wave_pins = waveform->GetSelectedPins();
               if (waveform->GetSelectedPins() == setup_pins)
               {
                  selected = true;
                  break;
               }
               waveform = RAVENWM->GetNextSelectedWaveform(i_waveform);
            }
            // if selected waveform
            if (selected)
            {
               // loop pins
               utl_IPinML pins = UTL_GetInternalPinML(p_pin->GetPins());
               utl_IPinML dig_pins = UTL_GetInternalPinML(p_pin->GetDIGPins());
               int num_dig_pins = dig_pins.GetNumPins();
               utl_IPinMLIter i_pin, i_dig_pin;
               RAVENTimeDomainRead->_fir_filter.Resize(num_dig_pins, RAVEN_FILTER_SAMPLES);
               for (i_pin = pins.Begin(), i_dig_pin = dig_pins.Begin(); !i_pin.End(); i_pin++, i_dig_pin++)
               {
                  // pin info
                  SITE site = i_pin->GetSite();
                  int instance = i_pin->GetInstance();
                  RF_PORT port = (RF_PORT)i_pin->GetBoardChannel();
                  unsigned short pin_index = i_pin->GetPinIndex();
                  RF_MODULE module = RAVEN_PORT_MOD(port);
                  RF_BRICK brick = RAVEN_BRICK_PORT(port);
                  if (RAVENDebugActive) RAVEN_DEBUG(RF_DEBUG_INFO, "PORT=%d\n", port);

                  // rf hardware settings
                  double filter_frequency = RAVENFilterFrequency->GetCache(instance);
                  RF_PORT_FILTER filter = RAVEN_DATA::GetRcvFilter(filter_frequency);
                  int amp = (RAVENUserMeasureSetup->m_if_path == RF_IF_PATH_AUTO ? ((filter_frequency > 45e6) ? 1 : 0) : (RAVENUserMeasureSetup->m_if_path == RF_IF_PATH_THRU ? 0 : 1));
                  double if_frequency = RAVENIFFrequency->GetCache(instance);
                  double frequency = RAVENMeasureFrequency->GetCache(instance);
                  double msr_frequency = frequency;
                  bool linearity = (RAVENMeasurePerformance->GetCache() == RF_PERFORMANCE_HIGH_LINEARITY);
                  if (RAVENDebugActive) RAVEN_DEBUG(RF_DEBUG_INFO, "RF: IF=%fMHz FLT=%fMHz AMP=%d\n", if_frequency / 1e6, filter_frequency / 1e6, amp);

                  // digitizer hardware settings
                  unsigned short dig_opt = 1; 
                  short dig_idx = RAVENHW->GetDIGIndexFromDIGOption(port, dig_opt);
                  //std::cout << "dig_channel is: " << dig_channel << " dig_opt is: " << dig_opt << "dig_idx is:" << dig_idx << std::endl;

                  double dig_filter_frequency = RAVENDigFilterFrequency->GetCache(instance);
                  int dig_filter = (dig_filter_frequency == 150e6 ? 2 : (dig_filter_frequency == 300e6 ? 3 : 1));
                  int dig_adc = (RAVENConverterRate->GetCache(instance) <= 250e6 ? 1 : 2);
                  if (RAVENDebugActive) RAVEN_DEBUG(RF_DEBUG_INFO, "DIG: IDX=%d FLT=%fMHz ADC=%d\n", dig_idx, dig_filter_frequency / 1e6, dig_adc);

                  // setup RF hardware (user measure only)
                  if (RAVENMeasureStart->m_task == UTL_RF_USER_MEASURE_SETUP_TASK)
                  {
                     // calfactors
                     double if_response = 0.0, if_dsa_gain = 0.0, if_gain = 0.0;

                     // retrive calibration factors
                     double level = RAVENMeasureLevel->GetCache(instance) + (RAVENMeasureMode->GetCache(instance) == RF_SCALAR ? RAVENMeasureLevelOffset->GetCache(instance) : 0.0);
                     RF_RCV_PATH path = (dig_filter ? RAVENReceivePathFilter->GetCache(instance) : RAVENReceivePathNoFilter->GetCache(instance));
                     double *rf = RAVENReadCalFactors->Get(RAVEN_SCALAR_MEASURE_RF_PATH_GAIN, port, path, 0, 0, 0, 0, 0, 0, msr_frequency);
                     double *path_delta = RAVENReadCalFactors->Get(RAVEN_SCALAR_MEASURE_IF_PATH_DELTA_GAIN, RAVEN_IF_PORT_MODULE_NUM(port), filter, 0, 0, 0, 0, 0, 0, 0.0);
                     double *dig_delta = RAVENReadCalFactors->Get(RAVEN_SCALAR_MEASURE_IF_DIGITIZER_DELTA_GAIN, RAVEN_IF_PORT_MODULE_NUM(port), dig_idx, dig_adc, dig_filter, 0, 0, 0, 0, 0.0);
                     double *freq_delta = RAVENReadCalFactors->Get(RAVEN_SCALAR_MEASURE_IF_FREQUENCY_DELTA_GAIN, RAVEN_IF_PORT_MODULE_NUM(port), filter, dig_idx, dig_filter, dig_adc, 0, 0, 0, if_frequency);


                     //std::cout<<"raven_write. rf Calfactor: " << rf[0] <<"\tpath Delta: " << path_delta[0] <<"\tdig_delta: " << dig_delta[0] << "\tfreq_delta: " <<   freq_delta[0] <<std::endl;




                     // check for valid calfactors
                     if (rf && freq_delta && path_delta && dig_delta)
                     {


                        //std::cout<<"raven_write. valid calfactors" << std::endl;

                        // debug
                        if (RAVENDebugActive)
                        {
                           RAVEN_DEBUG(RF_DEBUG_INFO, "CF: RF=%.6f [%d:%d-%f]\n", rf[0], port, path, msr_frequency);
                           RAVEN_DEBUG(RF_DEBUG_INFO, "CF: IF=%.6f [%d:%d:%d]\n", path_delta[0], RAVEN_IF_PORT_MODULE_NUM(port), filter, 0);
                           RAVEN_DEBUG(RF_DEBUG_INFO, "CF: DIG=%.6f [%d:%d:%d]\n", dig_delta[0], RAVEN_IF_PORT_MODULE_NUM(port), dig_idx, dig_adc);
                           RAVEN_DEBUG(RF_DEBUG_INFO, "CF: IFF=%.6f [%d:%d:%d:%d:%d-%f]\n", freq_delta[0], RAVEN_IF_PORT_MODULE_NUM(port), filter, dig_idx, dig_filter, dig_adc, if_frequency);
                        }

                        // IF response and DSA gains
                        double rf_gain = rf[0];
                        if_response = freq_delta[0];
                        double if_dsa_gain_cache = (linearity ? 4.0 : 9.0) - (level + rf_gain);
                        if_dsa_gain = if_dsa_gain_cache - path_delta[0] - (filter == RF_PORT_FILTER_BYPASS ? 0.0 : if_response);
                        if_dsa_gain = (if_dsa_gain > -1.0 ? -1.0 : (if_dsa_gain < -31.75 ? -31.75 : if_dsa_gain));
                        RF_DSA dsa = (RF_DSA)((unsigned short)(-if_dsa_gain * 4.0));

                        // path delta calfactor
                         path_delta = RAVENReadCalFactors->Get(RAVEN_SCALAR_MEASURE_IF_PATH_DELTA_GAIN, RAVEN_IF_PORT_MODULE_NUM(port), filter, dsa, 0, 0, 0, 0, 0, 0.0);
                        if (RAVENDebugActive)	RAVEN_DEBUG(RF_DEBUG_INFO, "CF: IF=%.6f [%d:%d:%d]\n", path_delta[0], port, filter, dsa);

                        // IF gain
                        if_gain = path_delta[0] + dig_delta[0];
                        if (RAVENDebugActive) RAVEN_DEBUG(RF_DEBUG_INFO, "IF=%.6f IFF=%.6f DSA=%.6f\n", if_gain, if_response, if_dsa_gain);

                        // setup RF hardware (user measure only)
                        if (RAVENMeasureStart->m_task == UTL_RF_USER_MEASURE_SETUP_TASK)
                        {
                           RAVEN_MSR_FACTORS factors = RAVEN_DATA::GetMeasureFactors(path);
                           if (RAVENDebugActive)
                               RAVEN_DEBUG(RF_DEBUG_INFO, "MEASURE FACTORS: MODE=%i DSA_IN=%f DSA_VEC=%f PORT_GN=%i RCV_GN=%i DSA_IF=%f\n", 
                                           factors.mode, factors.dsa_in, factors.dsa_vector, factors.port_gain, factors.rcv_gain, factors.dsa_if);

                           RAVENHW->GetPortModule(port)->SetRcvIn(factors.mode, RAVEN_PORT_MOD_PORT(port), factors.dsa_in, factors.dsa_vector, factors.port_gain);
                           RAVENHW->GetPortModule(port)->SetRcvRF(factors.rcv_gain);
                           RAVENReceivePath->SetCache(instance, path);
                           RAVENRFGain->SetCache(instance, rf_gain);
                           RAVENIFDSAGain->SetCache(instance, if_dsa_gain_cache);
                        }
                     }

                     // setup rf hardware 
                     RAVENHW->GetPortModule(port)->SetRcvDSAIF(-if_dsa_gain);

                     // cache cal factors
                     RAVENRFCalfactor->SetCache(instance, -(RAVENRFGain->GetCache(instance) + if_gain));
                     RAVENIFGain->SetCache(instance, if_gain);
                     RAVENIFResponse->SetCache(instance, if_response);
                  }

                  // build FIR filter



                  //RAVENTimeDomainRead->BuildFIRFilter(i_pin, dig_opt, RAVENFIRFilter->GetCache(instance) ? RAVENSampleRate->GetCache(instance) * RAVENDecimationRatio->GetCache(instance) : RAVENSampleRate->GetCache(instance));

                  RAVENTimeDomainRead->BuildFIRFilter(i_pin, dig_idx, RAVENFIRFilter->GetCache(instance) ? RAVENSampleRate->GetCache(instance) * RAVENDecimationRatio->GetCache(instance) : RAVENSampleRate->GetCache(instance));
               }

               // disable (from previous run) and load new FIR filter
               RAVENDSPPM->WriteProperty(UTL_DSP_PR_FIR_FILTER, p_pin->GetDIGPins(), BoolM1D(num_dig_pins, false));
               RAVENDSPPM->WriteProperty(UTL_DSP_PR_FIR_FILTER_LOAD, p_pin->GetDIGPins(), RAVENTimeDomainRead->_fir_filter);
            }
         }
      }
      while (p_pin = RAVENSM->NextPin());

      // turn off SBC Clock
      RAVENHW->DisableSBCClock();
   }






//*****************************************************************
//********************    Modulation   ****************************
//*****************************************************************

   //RAVENDebugActive  = true;
   //check for nominal calfactors
   //if (!(RAVENNominalCalFactor->GetCache()))
   {
      UTL_RF_SETUP_PIN *p_pin = RAVENSM->FirstPin();

      //for all pins
      do
      {
         if (RAVENDebugActive) std::cout << "raven_write.cpp. Not Nominal Calfactors, Inside do While Waveform: " << p_pin << std::endl;

         FloatM1D iCalGain(0.5);
         FloatM1D iCalOffset(0.0);
         FloatM1D qCalGain(0.5);
         FloatM1D qCalOffset(0.0);

         PinML rfPinML = p_pin->GetPins();
         if (RAVENDebugActive) std::cout << "raven_write.cpp.rfPinML:" << rfPinML <<std::endl;
         utl_IPinML rfPins = UTL_GetInternalPinML(rfPinML);
         rfPins.SetFilter(utl_HWAttr(RAVENDRV->HWTypeRAVEN));
         utl_IPinMLIter i_pin;




         for (i_pin = rfPins.Begin(); !i_pin.End(); i_pin++)
         {
            if (RAVENDebugActive) std::cout << "raven_write.cpp.i_Pin:" << i_pin <<std::endl;



            if (i_pin != rfPins.Begin()) continue;



            if (RAVENDebugActive) std::cout << "raven_write.cpp. Getting Mod Calfactors" << std::endl;
            for (RF_MODULATION_MODE modulationMode = RF_MODULATION_I; modulationMode <= RF_MODULATION_Q; ++modulationMode)
            {
               for (RF_TONE tone = RF_TONE_1; tone <= p_pin->GetLastTone(); ++tone)
               {
                  if (RAVENDebugActive) std::cout << "raven_write.cpp. For Modulation Mode: " << modulationMode  <<"\tFor Tone:" << tone <<std::endl;
                  PinML awgPinML = p_pin->GetAWGPins(modulationMode, tone);
                  int numAwgPins = awgPinML.GetNumPins();
                  if (RAVENDebugActive) std::cout << "raven_write.cpp. numAwgPins: " << numAwgPins << std::endl;
                  if (RAVENDebugActive) std::cout << "raven_write.cpp. awgPinML: " << awgPinML << std::endl;






                  // if no awg pins in the setup, skip to next tone and mode
                  if (numAwgPins)
                  {
                     utl_IPinML awgPins = UTL_GetInternalPinML(awgPinML);
                     utl_IPinMLIter pinItr;
                     for (utl_IPinMLIter pinItr = awgPins.Begin(); !pinItr.End(); ++pinItr)
                     {
                        if (RAVENDebugActive) std::cout << "raven_write.cpp. inside Pin Iter: " << pinItr << std::endl;

                        SITE site = pinItr->GetSite();
                        SITE rfPinSite = i_pin->GetSite();
                        if (rfPinSite == site)
                        {
if (RAVENDebugActive)  std::cout<<"Raven Write.cpp. rfPinSite == site: "<< site <<std::endl;

//Get Calfactors
double modCalFactors[512];
if (RAVENDebugActive)  std::cout<<"Raven Write.cpp. RAVENNominalCalFactor: " << RAVENNominalCalFactor->GetCache() << std::endl;
if (!(RAVENNominalCalFactor->GetCache()))
{
     FloatM1D filterFreq (awgPinML.GetNumPins());
        
     RAVENDSPPM->GetProperty(UTL_DSP_PR_FILTER_FREQUENCY, awgPinML, filterFreq);
     if (RAVENDebugActive)  std::cout<<"raven_write.cpp. Awg Filter Freq: "  << filterFreq  <<std::endl;


    int awgFilterIndex;
    if (filterFreq <= 10e6)
      awgFilterIndex = 1;
    else if  (filterFreq <= 50e6)  
      awgFilterIndex = 2;
    else
      awgFilterIndex = 3;
    if (RAVENDebugActive)  std::cout<<"raven_write.cpp. Awg Filter index: "  << awgFilterIndex  <<std::endl;

     int instance = i_pin->GetInstance();
     double rfFreq = RAVENFrequencyTone1->GetCache(instance);

     RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();


     double *ptr= RAVENReadCalFactors->Get(RAVEN_AWG_MODULATION, port, awgFilterIndex, 0, 0, 0, 0,0,0, rfFreq);




     for (int i = 0; i< 512; ++i) 
     {
        modCalFactors[i] = ptr[i];        
        if (RAVENDebugActive)  std::cout<< "Raven Write.cpp. Not Using Nominals. index: "<< i << " \tcalfactor: "<< modCalFactors[i] <<std::endl;
        if ((modCalFactors[i] >  -101) && (modCalFactors[i] <  -99)) i = 512;
     }    
}
else
{
     if (RAVENDebugActive)  std::cout<< "Raven Write Using Nominals." <<std::endl;
     modCalFactors[0]  = 0;
     modCalFactors[1]  = 0;
     modCalFactors[2]  = 0;
     modCalFactors[3]  = 0.5;
     modCalFactors[4]  = 0.5;
     modCalFactors[5]  = 0;

}



iCalGain.Resize(awgPinML.GetNumPins(), UTL::SV_CONTENT_KEEP);
iCalOffset.Resize(awgPinML.GetNumPins(), UTL::SV_CONTENT_KEEP);
qCalGain.Resize(awgPinML.GetNumPins(), UTL::SV_CONTENT_KEEP);
qCalOffset.Resize(awgPinML.GetNumPins(), UTL::SV_CONTENT_KEEP);

qCalGain = 0.15625;
iCalGain = 0.15625;

unsigned pinIndex = pinItr->GetPinIndex();


//Put same calfactors for all sites                                   
Sites SaveSites = ActiveSites;            
for (SiteIter s1 = SaveSites.Begin(); !s1.End(); ++s1) 
{
                              if (modCalFactors[3] > 0.125)
         iCalGain[*s1][pinIndex] = modCalFactors[3];
      iCalOffset[*s1][pinIndex] = modCalFactors[1];  //0;
                              if (modCalFactors[4] > 0.125)
         qCalGain[*s1][pinIndex] = modCalFactors[4];;
         qCalOffset[*s1][pinIndex] = modCalFactors[2];                                      // do my task here
}














                        } //if ( rfPinSite == site )
                     } // for AWG pin iter
                  } //if awgpins










               } // for tone tone
            } // for modulation mode
         












         for (RF_MODULATION_MODE modulationMode = RF_MODULATION_I; modulationMode <= RF_MODULATION_Q; ++modulationMode) 
            for (RF_TONE tone = RF_TONE_1; tone <= p_pin->GetLastTone(); ++tone)
            {
               PinML awgPinML = p_pin->GetAWGPins(modulationMode, tone);
               int numAwgPins = awgPinML.GetNumPins();
               if (RAVENDebugActive) std::cout << "raven_write.cpp. awgPinML: "<< awgPinML << "\tNum Of Raven AWG Pins: " <<  numAwgPins    <<std::endl;


                  if (RAVENDebugActive) std::cout << "raven_write.cpp. awgPinML: " << awgPinML << std::endl;

               if (awgPinML.GetNumPins())
               {
                  // loop selected waveforms
                  UTL_CONST_WAVEFORM_ITERATOR i_waveform;
                  UTL_WAVEFORM *waveform = RAVENWM->GetFirstSelectedWaveform(i_waveform);
                  while (waveform)
                  {                 
                     if (RAVENDebugActive) std::cout << "raven_write.cpp. Setting Calfactors awgPinML: "<< awgPinML <<"\tNum Of  Raven AWG Pins: " <<  numAwgPins    <<std::endl;
                     if (RAVENDebugActive) std::cout << "raven_write.cpp. Setting Calfactors waveform->GetSelectedPins(): "<< waveform->GetSelectedPins() <<std::endl;
                     if (waveform->GetSelectedPins() == awgPinML)
                     {
                        FloatM1D dGain;
                        dGain.Resize(1);

                        dGain = 1;
                        iCalGain.Resize(1);
                        qCalGain.Resize(1);



Sites SaveSites = ActiveSites;            // get a copy of ActiveSites
Sites my_sites(ActiveSites);
SiteIter s1 = SaveSites.RBegin();         //Last Site Has the valid data   
int numSites  =my_sites.GetNumSites();


//disable all sites except the last 1
BoolM result (numSites);
result = false;
if (numSites > 0) 
   result[*s1] = true;
int failCount = my_sites.DisableFailingSites(result);   

//numSites  =my_sites.GetNumSites();
//std::cout<<"Num sites After Disable: " << numSites  <<std::endl;
RunTime.SetActiveSites(my_sites);   





                        //set awghsb gains
                        RAVENDSPPM->WriteProperty(UTL_DSP_PR_GAIN, awgPinML, UTL_DSP_GAIN_STRUCT(UTL_DSP_GAIN_DIGITAL_TASK, (RF_MODULATION_I == modulationMode) ?  dGain : dGain));


                        if (RAVENDebugActive)
                            std::cout << "raven_write.cpp. awgPinML: "<< awgPinML << "\tiGain: " <<  iCalGain   << "\tqGain: " <<  qCalGain   << std::endl;
                        RAVENDSPPM->WriteProperty(UTL_DSP_PR_GAIN, awgPinML, UTL_DSP_GAIN_STRUCT(UTL_DSP_GAIN_ANALOG_TASK, (RF_MODULATION_I == modulationMode) ?  iCalGain : qCalGain));


                        //set offset mode
                        RAVENDSPPM->WriteProperty(UTL_DSP_PR_OFFSET_MODE, awgPinML, DSPOffsetModeM1D(awgPinML.GetNumPins(), DSPOffsetModeM(DSP_OFFSET_INTERNAL)));
                        if (RAVENDebugActive) 
                           std::cout << "raven_write.cpp. awgPinML: "<< awgPinML << "\tiOffset: " <<  iCalOffset  << "\tqOffset: " <<  qCalOffset << "\tiGain: " <<  iCalGain   << "\tqGain: " <<  qCalGain  << std::endl;
                        RAVENDSPPM->WriteProperty(UTL_DSP_PR_OFFSET, awgPinML, (RF_MODULATION_I == modulationMode) ? iCalOffset : qCalOffset);



//reenable all sites
if (SaveSites.GetNumSites() > 0 )
   RunTime.SetActiveSites(SaveSites);        // restore all active sites





                     } //if waveform->GetSelectedPins()
                     waveform = RAVENWM->GetNextSelectedWaveform(i_waveform);
                  } //while waveform
               } //if (awgPinML.GetNumPins())
            } //for RF tone for mod mode




            } //for RF pin iter
      }//Do While Waveform
            while (p_pin = RAVENSM->NextPin());
   } //check for nominal
 // }//if waveform
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_READ_CALFACTORS::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_READ_CALFACTORS::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// get reference to struct
	const UTL_RF_READ_CALFACTOR_STRUCT& st = (const UTL_RF_READ_CALFACTOR_STRUCT&)value;

	// save data
	switch(st.Task)
	{
	case UTL_RF_PR_READ_NOISE_CALFACTOR_TASK:
		m_frequency = st.Frequency;
		m_noiseFactorType = st.NoiseCalfactorType;
		break;

	case UTL_RF_PR_READ_1PORTVECTOR_CALFACTOR_TASK:
		m_frequency = st.Frequency;
		break;

	case UTL_RF_PR_READ_2PORTVECTOR_CALFACTOR_TASK:
		m_frequency = st.Frequency;
		m_vector2ndPort = st.Pin2;
		break;

	case UTL_RF_PR_READ_IF_CALFACTOR_TASK:
		m_if_frequencies = st.Frequencies;
		m_bandwidths = st.Bandwidths;
		if (st.Elements)
      *(st.Elements) = 129*2;
		break;
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_READ_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_READ_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// get reference to struct
	const UTL_RF_READ_SETUP_STRUCT& st = (const UTL_RF_READ_SETUP_STRUCT&)value;
	if (RAVENDebugActive)
		RAVEN_DEBUG("UTL_RAVEN_PR_READ_SETUP::Write(DEC=%d, DDC=%f/%f FAC=%d MOD=%d)", (int)st.DecimationRatio, (double)st.Carrier, (double)st.Frequency, (int)st.UndersamplingFactor,
								(int)st.ResequenceModulo);

	// struct parameters
	BoolS read_ddc = (st.Carrier != 0.0 || st.Frequency != 0.0);
	UnsignedS read_dec = st.DecimationRatio;
	FloatS if_frequency(st.FrequencyType == RF_IF_FREQUENCY ? st.Frequency : st.Carrier - st.Frequency);
	FloatS lo_frequency(st.FrequencyType == RF_LO_FREQUENCY ? st.Frequency : st.Carrier - st.Frequency);

	// loop pins
	utl_IPinML dig_pins = UTL_GetInternalPinML(RAVENSM->GetDIGPins());
	utl_IPinMLIter i_pin, i_dig_pin;
	for (i_pin = pins.Begin(), i_dig_pin = dig_pins.Begin(); !i_pin.End(); i_pin++, i_dig_pin++)
	{
		int instance = i_pin->GetInstance();
		StringS wave("__RAVEN_" + RAVENSM->GetDIGPins()[i_pin->GetPinIndex()].GetName());
		UTL_DSP_WAVEFORM* waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(RAVENWM->FindWaveform(wave));
		unsigned long samples = waveform->GetPoints()[i_pin->GetSite()] / (read_dec * (read_ddc ? 2 : 1));
		double sample_rate = RAVENConverterRate->GetCache(instance) / RAVENDecimationRatio->GetCache(instance) * st.UndersamplingFactor / (read_dec * (read_ddc ? 2 : 1));
		unsigned long bin = RFS::MATH::Bin(samples, sample_rate, RAVENIFFrequency->GetCache(instance), lo_frequency);
		if (RAVENDebugActive)
			RAVEN_DEBUG(RF_DEBUG_INFO, "DDC=%c SAMPLES=%ld RATE=%f IF=%f LO=%f BIN=%ld\n", read_ddc ? 'T' : 'F', samples, sample_rate, RAVENIFFrequency->GetCache(instance),
									(double)lo_frequency, bin);

		// build FIR filter
        RAVENTimeDomainRead->BuildFIRFilter(i_pin, RAVENHW->GetDIGIndexFromDIGOption((RF_PORT) i_pin->GetBoardChannel(), 1), sample_rate);

		// cache
		RAVENDecimationRatioRead->SetCache(instance, read_dec);
		RAVENDownConversionRead->SetCache(instance, read_ddc);
		RAVENUndersamplingFactor->SetCache(instance, st.UndersamplingFactor);
		RAVENSamples->SetCache(instance, samples);
		RAVENSampleRate->SetCache(instance, sample_rate);
		RAVENDigLOFrequency->SetCache(instance, lo_frequency);
		RAVENDigIFFrequency->SetCache(instance, if_frequency);
		RAVENBin->SetCache(instance, bin);
	}

	// send to dsp driver
	UTL_DSP_READ_SETUP_STRUCT setup(UTL_DSP_READ_SETUP_TASK, read_dec, st.Carrier, if_frequency, st.UndersamplingFactor, st.ResequenceModulo);
	RAVENDSPPM->WriteProperty(UTL_DSP_PR_READ_SETUP, RAVENSM->GetDIGPins(), setup);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_SETUP::Write(const StringS& value)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG("UTL_RAVEN_PR_SETUP::Write()");

	// Not going to use the passed in value, eventually might get rid of it.
	UTL_RF_SETUP* setup_tr = RAVENSM->GetSetupToResolve();
    
    // Bail out in a mixed brick system with Dragon if the setup is not applicable
    if (!setup_tr->IsHWTypeValid(RAVENDRV->HWTypeRAVEN))
        return;
        
	StringS value_setup(setup_tr->GetSerialMapName());
	int lc = setup_tr->GetSerialMapSize();
	bool src, msr;
	bool ok = false;
	int lc2 = 0;

	// Check for a valid Serial Map name
	if (value_setup == UTL_VOID)  // Old code without serial map
	{
		// Setup the correct map sizes.  Size of 1 for no serial map
		UTL_RF_SETUP_PIN* p_pin = RAVENSM->GetSetupToResolve()->FirstPin();
		do
		{
			p_pin->AllocMaps(1);
		}
		while (p_pin = RAVENSM->GetSetupToResolve()->NextPin());


		// check for user reserved dsp (awg and dig) resources and mark them as unavailable for resolver

		ResolveReservedResources(src, msr);

		// mark port modules used for source and measure, rejecting multiple ports used per port module
		if (src || msr)
			ok = CheckPortModuleConstraint();

		// resolve generators and awgs

		if (src && ok)
		{
			// clear generator usage
			for (unsigned short i = 0; i < RAVEN_SOURCE_GENERATORS; i++)
			{
				m_gen_free[i] = true;
			}

			// resolve reserved generators
			ok = ResolveSource((RF_SETUP_MODE)RF_SETUP_ALL, RF_GEN_RESERVED);


			// resolve modulated pins
			if (ok)
                        {
				ok = ResolveSource((RF_SETUP_MODE)RF_SETUP_AWG);
                        }

			// resolve remaining pins
			if (ok)
                        {

				ok = ResolveSource();



                        }
		}

		// resolve digitizers
		if (msr && ok)
                {
			ok = ResolveMeasure();
                }

		// save resolved status
		RAVENSM->SetResolved(ok);
	}

	else // New code with serial map
	{
		if (!value_setup.Valid())  // If it's not UTL_VOID it had better be valid
		{
			std::cout << "In UTL_RAVEN_PR_SETUP2::Write with invalid map = " << value_setup << std::endl;
			return;
		}

		SerMap smap = value_setup;
		SerMapIter smap_iter(smap);

		// Setup the correct map sizes
		UTL_RF_SETUP_PIN* p_pin = RAVENSM->GetSetupToResolve()->FirstPin();
		do
		{
			p_pin->AllocMaps(lc);
		}
		while (p_pin = RAVENSM->GetSetupToResolve()->NextPin());

		for (smap_iter.Begin(), lc2 = 0; !smap_iter.End(); smap_iter++, lc2++)
		{
			SerMapIter* sm_test_iter = UTLSerMapIterSupport::GetSerMapIterPtr();
			int lpc = UTLSerMapIterSupport::GetSerMapIterCurrentLoopIndex();
			if (lpc == -1)
				lpc = 1;
			int lpm = UTLSerMapIterSupport::GetSerMapIterMaxLoopIndex();
			const char* ln = UTLSerMapIterSupport::GetSerMapIterName();

			// Setup the correct maps
			UTL_RF_SETUP_PIN* p_pin = RAVENSM->GetSetupToResolve()->FirstPin();
			do
			{
				p_pin->SetMaps(lpc - 1);  // Set the current map to the correctly indexed map (0 based)
			}
			while (p_pin = RAVENSM->GetSetupToResolve()->NextPin());

			// check for user reserved dsp (awg and dig) resources and mark them as unavailable for resolver
			ResolveReservedResources(src, msr);

			// mark port modules used for source and measure, rejecting multiple ports used per port module
			if (src || msr)
				ok = CheckPortModuleConstraint();

			// resolve generators and awgs
			if (src && ok)
			{
				// clear generator usage
				for (unsigned short i = 0; i < RAVEN_SOURCE_GENERATORS; i++)
				{
					m_gen_free[i] = true;
				}

				// resolve reserved generators
				ok = ResolveSource((RF_SETUP_MODE)RF_SETUP_ALL, RF_GEN_RESERVED);

				// resolve modulated pins
				if (ok)
					ok = ResolveSource((RF_SETUP_MODE)RF_SETUP_AWG);

				// resolve remaining pins
				if (ok)
					ok = ResolveSource();
			}

			// resolve digitizers
			if (msr && ok)
				ok = ResolveMeasure();
		}

		// save resolved status
		RAVENSM->SetResolved(ok);
	}

//	ok = ResolveSource(); //BTJ Why is this here? Merge error?

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_SOURCE_NOISE_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// turns noise source on and off
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_SOURCE_NOISE_SETUP::Write(const utl_IPinML& pins, const FloatM1D& frequency)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG("UTL_RAVEN_PR_SOURCE_NOISE_SETUP::Write()");

	// enable clocks
	RAVENHW->EnableSBCClock();

	// loop pins
	utl_IPinMLIter i_pin;
	utl_IRFloatM1DIter i_frequency(frequency, i_pin);
	for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
	{
		// get pin info
		int instance = i_pin->GetInstance();
		RF_PORT port = (RF_PORT)i_pin->GetBoardChannel();

		// cache data
		SetCache(instance, *i_frequency);
		RAVENConnection->SetCache(instance, CONNECT_OFF);
		RAVENNoiseSourceConnection->SetCache(instance, CONNECT_ON);

		// add frequency to focus frequency file
		UTLFocusFrequencySupport::AddFocusFreqData("RF_SETUP_NOISE", port, *i_frequency);
	}

	// set noise source off
	RAVENNoiseSource->Write(pins, RFNoiseSourceM1D(pins.GetNumPins(), RF_NOISE_OFF));

	// disable clocks
	RAVENHW->DisableSBCClock();

	// hardware dump
	if (RAVENDebugActive)
		RAVENHW->Dump();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_SOURCE_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_SOURCE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  // debug
  if (RAVENDebugActive)
    RAVEN_DEBUG("UTL_RAVEN_PR_SOURCE_SETUP::Write()");

  // enable sbc clock
  RAVENHW->EnableSBCClock();

  // get reference to struct
  const UTL_RF_SOURCE_STRUCT& st = (const UTL_RF_SOURCE_STRUCT&)value;

  //reset the Input DSAs of all Port Modules to max attenuation before creating a new setup
  RAVENHW->SetAllPortInputDSAs(RF_BRICK_ALL, 31.75);

  // get # of tones
  unsigned short tones = RAVENSM->GetTones();
  RF_TONE last_tone = RAVENSM->GetLastTone();

  // get split status
  bool split = RAVENSM->IsSplit();
  
  bool isVector = (RAVENSM->IsVector() || st.Path == RF_SRC_PATH_19 || 
                        st.Performance == RF_PERFORMANCE_CONSTANT_VSWR || 
                        st.Performance == (RF_PERFORMANCE_HIGH_SNR | RF_PERFORMANCE_CONSTANT_VSWR));
  
    //if using Path 19 (vector source) and multiple pins, use split mode for parallel vector
  if (st.Path == RF_SRC_PATH_19 && (pins.GetNumPins() > 1 || pins.GetNumSites() > 1))
    split = true;
  
  /*if (split && st.MaxLevel == UTL_VOID)
  {
   UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Split Mode Source requires passing in a MaxLevel. Please refer to the SetSource documentation.", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
          return;
  }*/
  
  double MaxLevel = st.MaxLevel;
  
  const double GEN_MIN_LINEAR = 5;
  const double GEN_MIN_HI_SNR = 10;
  const double GEN_MAX = 15;

  //mode where we set the mux DSA before the other two, used when sourcing all very low levels
  bool muxFirst = false;
  
  //level used as a threshold for mux first mode
  double MUX_FIRST_LEVEL = 48;
  
  //if we're doing vector, this threshold to turn the mux to max attenuation is lower
  if (isVector)
     MUX_FIRST_LEVEL = 28;
  
  double RAVEN_MAX_PORT_LEVEL_DIFFERENCE = 6;
  
  // user S2P files (to be implemented)
  bool s2p_file = false;

  // check for forced path (dcv only)
  RF_SRC_PATH forced_path = (st.Task == UTL_RF_SOURCE_PATH_TASK ? (RF_SRC_PATH)st.Path : RF_SRC_PATH_UNKNOWN);

  // temporary storage for path mode
  bool split_locked = false;
  RF_SRC_PATH split_path = forced_path;
  
  //split mode utility vars
  bool high_snr = (st.Performance == RF_PERFORMANCE_HIGH_SNR || st.Performance == (RF_PERFORMANCE_HIGH_SNR | RF_PERFORMANCE_CONSTANT_VSWR));
  

  // temporary storage (per port)
  double expected_level[16];
  double dut_gain[16];
  double user_offset[16];
  double s2p[16][2];
  for (RF_PORT port = RF_PORT_1 ; port <= RF_PORT_16 ; ++port)
  {
    expected_level[port - RF_PORT_1] = -200.0;
    dut_gain[port - RF_PORT_1] = 0.0;
    user_offset[port - RF_PORT_1] = 0.0;
    s2p[port - RF_PORT_1][0] = 0.0;
    s2p[port - RF_PORT_1][1] = 0.0;
  }

  // store max expected level for split mode (per brick)
  double max_expected_level = -200.0;

  // save the lowest frequency when dual tone (per brick)
  double frequency = 0.0;
  
  //DSA Freq Offset when 1 DSA is on
 // double DSAfreqOffset = 0.0;

  
  double DSA_MAX_ATN = -88; //approximate level of max attenuation (accounting for path gain as well)

  // check for nominal cal factors (DCV only)
  const RF_NOMINAL_CAL_FACTOR nominal = RAVENNominalCalFactor->GetCache();

  // loop pins
  utl_IPinMLIter i_pin;
  utl_IRFloatM1DIter i_level1(st.Level1, i_pin);
  utl_IRFloatM1DIter i_frequency1(st.Frequency1, i_pin);

  // debug info
  if (RAVENDebugActive)
    RAVEN_DEBUG(RF_DEBUG_INFO, "NON SPLIT PIN LOOP\n");

  // port modules used
  bool module_used[2][4] = { { false, false, false, false }, { false, false, false, false } };

  // loop all pins
  for (i_pin = pins.Begin() ; !i_pin.End() ; i_pin++)
  {
    // get pin info
    SITE site = (*i_pin).GetSite();
    RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
    int instance = (*i_pin).GetInstance();
    RF_BRICK brick = RAVEN_BRICK_PORT(port);
    unsigned short i_brick = RAVEN_BRICK_PORT(port) - RF_BRICK_1;
    unsigned short i_module = RAVEN_PORT_MOD(port) - RF_MODULE_1;
    unsigned short i_port = port - RF_PORT_1;

    // port modules used
    module_used[i_brick][i_module] = true;

    // get brick (port module) version
    //version[i_brick] = (RAVENHW->GetPortModule(port)->ReadVersion() >= "30" ? 1 : 0);
//
    //get s2p cal values
    RFUserCal* uCal = RAVENSetUserCal->getUserCal();
    if (uCal)
    {
      s2p_file = true;
      s2p[port - RF_PORT_1][0] = uCal->GetReal(site, (*i_pin).GetPinIndex(), (double)*i_frequency1, RF_S21);
      s2p[port - RF_PORT_1][1] = uCal->GetImaginary(site, (*i_pin).GetPinIndex(), (double)*i_frequency1, RF_S21);
    }

    // calculate dut gain (based on S2P file)
    dut_gain[i_port] = (s2p_file ? 10.0 * log10(s2p[i_port][0] * s2p[i_port][0] + s2p[i_port][1] * s2p[i_port][1]) : (double)0.0);

    // get user offset
    user_offset[i_port] = RAVENSourceLevelOffset->GetCache(instance);

    // calculate expected level
    expected_level[i_port] = *i_level1 - (user_offset[i_port] + dut_gain[i_port]);

    //frequency is the same in Raven always when sourcing, save it to a fixed value
    frequency = *i_frequency1;

    // debug info
    if (RAVENDebugActive)
      RAVEN_DEBUG(RF_DEBUG_INFO, "PORT=%d LEVEL=%f FREQ=%f OFFSET=%f GAIN=%f\n", port, expected_level[i_port], frequency, user_offset[i_port], dut_gain[i_port]);

    // if not split mode we can determine the path and setup the hardware
    if (!split)
    {
      // determine path (if not forced or locked)
      RF_SRC_PATH path = forced_path;
      bool locked = (RAVENPathMode->GetCache(instance) == RF_PATH_LOCKED);
      if (path == RF_SRC_PATH_UNKNOWN)
        if (locked)
          path = RAVENSourcePath->GetCache(instance);
        else
          path = RAVEN_DATA::GetSourcePath(expected_level[i_port], frequency, st.Performance == RF_PERFORMANCE_HIGH_LINEARITY, 0);
      RAVEN_SRC_FACTORS factors = RAVEN_DATA::GetSourceFactors(path);
      RAVENSourcePath->SetCache(instance, path);
      if (RAVENDebugActive)
        RAVEN_DEBUG(RF_DEBUG_INFO, "PORT=%d PATH=%d\n", port, path);

      // set mux input and port output dsas to max attenuation
      if (!locked)
      {
        // set mux input dsa(s) to max attenuation
        RF_GENERATOR generator = RAVENSM->GetGenerator(port, RF_TONE_1);
        RAVENHW->GetMuxModule(brick)->SetInput(RF_MUX_INPUT_A, 31.5);

        // set port output dsas to max attenuation
        RAVENHW->GetPortModule(port)->SetPortOutputDSA(RAVEN_PORT_MOD_PORT(port), 31.75);
      }
      
    RF_DSA path_dsa_code[2];
    RF_DSA path_dsa_code_2[2]; //set of dsa codes for the second dsa of the path (port in dsa or port out depending on SNR/OIP3)
    RF_DSA path_dsa_code_3[2]; //set of dsa codes for the third dsa of the path (mux in dsa, only use if both other dsas are used to max)


    if (high_snr)
    {
      path_dsa_code[i_brick] = (RF_DSA)((unsigned short)(factors.port_dsa_out * 4.0)); ///how do we start dsas?? 0?
      path_dsa_code_2[i_brick] = (RF_DSA)((unsigned short)(factors.port_dsa_in * 4.0));
    }
    else
    {
      path_dsa_code[i_brick] = (RF_DSA)((unsigned short)(factors.port_dsa_in * 4.0));
      path_dsa_code_2[i_brick] = (RF_DSA)((unsigned short)(factors.port_dsa_out * 4.0));
    }
    
     path_dsa_code_3[i_brick] = (RF_DSA)((unsigned short)(factors.mux_dsa_in * 4.0)); 

      // calculate generator(s) level and set it
      double gen_level = -200.0;
     
      // get generator
      RF_GENERATOR generator = RAVENSM->GetGenerator(port, RF_TONE_1);

     // double gain = GetSourceGain(port, generator, path, factors, frequency, RF_ADJACENT_PORT_MODULE_DISABLED);
     double gain = GetSourceGain(port, *i_frequency1, *i_level1, RF_ADJACENT_PORT_MODULE_DISABLED, factors);
      
     // double gain = GetSourceGain(port, frequnecy, 
      gen_level = *i_level1 - gain - (user_offset[i_port] + dut_gain[i_port]);
      
      //save original level in case we're in nominal mode
      double orig_gen_level = gen_level;
      
      bool needDSACalc = false;
      
      if (gen_level < DSA_MAX_ATN) // -92 = 4 - 96 -> 4 is the minimum level we set on the gen, and 96 is approx the max attenuation from all 3 dsas
        {
			//UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Setup requires generator to set level below 4db, which is not allowed.", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
			
			//if we need very low levels, we max all DSAs and set the gen to the difference
			/*factors.port_dsa_out = 31.5;
			factors.port_dsa_in = 31.5;
			factors.mux_dsa_in = 31.5;
			
			gen_level = gen_level + 93;*/
			
			
			//update: let the algorithm go by naturally instead of hard coding all DSAs
			if (!high_snr)
			gen_level = GEN_MIN_LINEAR;
			else
			gen_level = GEN_MIN_HI_SNR;
			
			needDSACalc = true;
			
        }
        else if (gen_level > 15)
        {
          
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Setup requires generator to set level above 15dbm, which is not allowed.", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
          return;
        }
        else
        {
        
            //if linear and trying to get between -92 (max atten) and 4, set gen to 4
            if (!high_snr && gen_level > DSA_MAX_ATN && gen_level < GEN_MIN_LINEAR)
            {
        
                //we can still reach these levels by using the three dsas in the source path
                gen_level = GEN_MIN_LINEAR;
            
            }
            else if (high_snr && gen_level > DSA_MAX_ATN && gen_level < GEN_MIN_HI_SNR)
            {
               
                //check for the small range where we can't accomodate 10dbm generator with max attenuation
                //example- user requests -88dbm with high snr mode.
                //we try to make the generator 10dbm, but 10dbm with max atten = 10 - 92 = ~-82dbm is our max
                //we then have to lower the generator to achieve that value
              //  if (gen_level - DSA_MAX_ATN < GEN_MIN_HI_SNR)
             //   {
             //       gen_level = gen_level - DSA_MAX_ATN;
              //  }
               // else
             //   {
                gen_level = GEN_MIN_HI_SNR;
            
             //   }
                
            
            
            }
            else //between 4 and 15 is needed, just set it
            {
                
            }
            needDSACalc = true;
            
        }
        
        double compLeft = 0;
        
        if (needDSACalc)
        {
        // calculate compensation
        double compensation =  gen_level - *i_level1 + gain + (user_offset[i_port] + dut_gain[i_port]);

        // defaults
        double dsa_compensation = 0.0;
        RF_DSA dsa_code = RF_DSA_0_00_dB;
        double dsa_gain = 0.0;
        compLeft = compensation;
        
        double path_dsa_gain;

        // if not nominal
        if (!(nominal & (RF_SRC_OUT_DSA_REL_GAIN | RF_SRC_PA_IN_PATH_REL_GAIN)))
        {
          // get all dsa calfactors
          
          //NOTE: As of now, DSA cal factors are only present in the 10.7GHz frequency, need to extract from those (they are independent
          //of frequency but Denny set factors at that freq for now)
         // double DSA_CAL_FREQ = 10.7e9;
         double DSA_CAL_FREQ = frequency;
          
          //port out dsa ///////////FIX - FIND CAL CODE FOR EACH DSA
          double* dsas_p_out = RAVENReadCalFactors->Get(RAVEN_SCALAR_SOURCE_DELTA_RF_DSA_GAIN, port, 3, 0, 0, 0, 0, 0, 0, DSA_CAL_FREQ);
         
         //port in dsa
          double* dsas_p_in = RAVENReadCalFactors->Get(RAVEN_SCALAR_SOURCE_DELTA_RF_DSA_GAIN, port, 2, 0, 0, 0, 0, 0, 0, DSA_CAL_FREQ);
          
          //mux in dsa
          double* dsas_m_in = RAVENReadCalFactors->Get(RAVEN_SCALAR_SOURCE_DELTA_RF_DSA_GAIN, port, 0, 0, 0, 0, 0, 0, 0, DSA_CAL_FREQ);
         
          double * dsas1 = NULL; // first dsa we use to attenuate (varies depending on mode)
          double * dsas2 = NULL; // second dsa used to attenutate
          
          if (high_snr)
          {
            dsas1 = dsas_p_out;
            
            dsas2 = dsas_p_in;
          
          }
          else //high OIP3
          {
            dsas1 = dsas_p_in;
       
            dsas2 = dsas_p_out;
          
          }
          
         if (!dsas1)
         {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Cal factors for DSAs not found", UTL_VOID, NO_SITES, 
                                            "Property", this->GetName(), __FILE__, __LINE__);
         
         }
                    
         int codePIN = -1, codePOUT = -1;
         
         //algorithm update: if we try to compensate more than about 48dBm, turn on mux to max first
         if (compLeft > MUX_FIRST_LEVEL)
         {
            factors.mux_dsa_in = 31.5;
         
            compLeft += dsas_m_in[126];
         
         }
         
         
         if (isVector) //Port OUT DSA is fixed at 4db for vector
         {
         
         factors.port_dsa_out = (double)RF_DSA_4_00_dB / 4.0;
         
         //remove the gain from turning on 4dbm on the pOut DSA
         compLeft += dsas_p_out[RF_DSA_4_00_dB];
                
         //calculate DSA p in with a fixed p_out of 4db
         path_dsa_gain = dsas_p_in[0];
          
         for (dsa_code = RF_DSA_0_00_dB ; dsa_code < RF_DSA_31_75_dB ; ++dsa_code)
         {
            dsa_compensation = dsas_p_in[dsa_code] - path_dsa_gain;// path_dsa_gain - dsas_m_in[dsa_code + 1];
            
            //since dsa gains are negative, check that compLeft is less than next_dsa_comp * -1
            if (compLeft < (dsa_compensation * -1))
            {
            break;
            }
         }
         
        // dsa_compensation = dsas_p_in[dsa_code] - path_dsa_gain;//path_dsa_gain - dsas_m_in[dsa_code];
         compLeft = compLeft + dsa_compensation;
           
              
         factors.port_dsa_in = (double)dsa_code / 4.0;
         
         
         }
         else
         {
         
         //in single mode, we go through one DSA at a time
         if (dsas1)
          {
          
           //DSA frequency offset
          //  compLeft += DSAfreqOffset;
            double dsa_compensation = 0;
            
            // find dsa code, save gain and adjust compensation
            path_dsa_gain = dsas1[path_dsa_code[i_brick]];
            for (dsa_code = path_dsa_code[i_brick] ; dsa_code < RF_DSA_31_75_dB ; ++dsa_code)
            {
              //double next_dsa_compensation = path_dsa_gain - dsas1[dsa_code + 1];
              dsa_compensation = dsas1[dsa_code] - path_dsa_gain;
              if (compLeft < (dsa_compensation * -1))
              {
                break;
              }
            }

            compLeft += dsa_compensation;

            if (high_snr)
            // save dsa value
            factors.port_dsa_out = (double)dsa_code / 4.0;
            else
            factors.port_dsa_in = (double)dsa_code / 4.0;
            
            
            //if the first dsa is not enough, we move on the second
            if (dsa_code >= RF_DSA_31_50_dB && dsas2)
            {
            
            //DSA frequency offset
           // compLeft += DSAfreqOffset;
            
                path_dsa_gain = dsas2[path_dsa_code_2[i_brick]];
                for (dsa_code = path_dsa_code_2[i_brick] ; dsa_code < RF_DSA_31_75_dB ; ++dsa_code)
                {
                    dsa_compensation = dsas2[dsa_code] - path_dsa_gain;//path_dsa_gain - dsas2[dsa_code + 1];
                    if (compLeft < (dsa_compensation * -1))
                    {
                        break;
                    }
                }
                
                compLeft += dsa_compensation;
            
                 // save 2nd dsa value
                if (high_snr)
                factors.port_dsa_in = (double)dsa_code / 4.0;
                else
                factors.port_dsa_out = (double)dsa_code / 4.0;
         
             }
           
         
        /* if (dsas2 && dsa_code >= RF_DSA_31_50_dB && compLeft > .5)
         {
         
             //DSA frequency offset
          //  compLeft += DSAfreqOffset;
            
               //path_dsa_gain = dsas_m_in[path_dsa_code_3[i_brick]];
               path_dsa_gain = dsas_m_in[0];
               for (dsa_code = RF_DSA_0_00_dB ; dsa_code < RF_DSA_31_75_dB ; ++dsa_code)
               {
               double dsa_compensation = dsas_m_in[dsa_code] - path_dsa_gain;// path_dsa_gain - dsas_m_in[dsa_code + 1];
               if (compLeft < (dsa_compensation * -1))
               {
                    break;
               }
               }
                
               dsa_gain = dsas_m_in[dsa_code];
             //  dsa_compensation = dsas_m_in[dsa_code] - path_dsa_gain;//path_dsa_gain - dsas_m_in[dsa_code];
               compLeft += dsa_compensation;
              
               factors.mux_dsa_in = (double)dsa_code / 4.0;
         
         
                       }*/ //end compLeft
         
                    } //end dsas1
            } //end else (!isVector)
         } //end if !nominal
         
         else //if in nominal mode, just set the generator to the intended level and ignore any compensation
         {
         
            gen_level = orig_gen_level;
            compLeft = 0;
         
         }
             
                        
            // debug
            if (RAVENDebugActive)
              RAVEN_DEBUG(RF_DEBUG_INFO, "PORT=%d COMP=%f LastDSACode=%02f COMPLEFT=%f\n", port, compensation, dsa_code, compLeft);
          
        
      } //END needDSAs block
      
      
      //set generator based on gen_level and compLeft
        RAVENHW->GetGenerator(generator)->SetFrequencyAndLevel(*i_frequency1, gen_level - compLeft);
        RAVENGenLevelTone1->SetCache(instance, gen_level - compLeft);
      
      
      if (!RAVENSM->IsModulated())
        RAVENHW->GetGenerator(generator)->SetModulation(false);

      // setup hardware
      if (!locked)
      {
        RF_GENERATOR generator = RAVENSM->GetGenerator(port, RF_TONE_1);
        //RF_MODULE mux = (brick == RF32_BRICK_GEN(generator) ? RF32_MUX_GEN(generator) : RF32_OTHER_MUX(RF32_MUX_GEN(generator)));
        
        RAVENHW->GetMuxModule(brick)->SetOutput((RF_PORT)RAVEN_PORT_MOD(port));
        //RAVENHW->GetMuxModule(brick)->ResetPort(RF_PORT_ALL); 
        RAVENHW->GetMuxModule(brick)->SetInput(RF_MUX_INPUT_A, factors.mux_dsa_in);
   
        SetupSourcePortPath(port, factors, frequency, locked);
        
      }
    } //END NOT SPLIT MODE
    
    // if split mode, check path mode and path
    else
    {
      // determine path mode (per brick)
      split_locked = (RAVENPathMode->GetCache(instance) == RF_PATH_LOCKED);
      if (split_locked)
        split_path = RAVENSourcePath->GetCache(instance);
    }

    // cache values
    RAVENFrequencyTone1->SetCache(instance, *i_frequency1);
    RAVENLevelTone1->SetCache(instance, *i_level1);
    RAVENConnection->SetCache(instance, CONNECT_ON);
    RAVENNoiseSourceConnection->SetCache(instance, CONNECT_OFF);
    RAVENNoiseSource->SetCache(instance, RF_NOISE_OFF);

    // send to focus frequency file
    UTLFocusFrequencySupport::AddFocusFreqData("RF_SETUP_SOURCE", port, *i_frequency1, *i_level1);

    // define max expected level per brick (if split mode)
    if (split && expected_level[port - RF_PORT_1] > max_expected_level)
      max_expected_level = expected_level[port - RF_PORT_1];
  }

  // cache non pin based properties
  RAVENSourcePerformance->SetCache(st.Performance);

  // complete split setup
  if (split)
  {

    // determine path and get source path factors (per brick)
    RAVEN_SRC_FACTORS factors;
    // determine path (if not forced) and get its factors
    //unsigned short i_brick = brick - RF_BRICK_1;
    if (split_path == RF_SRC_PATH_UNKNOWN)
      split_path = RAVEN_DATA::GetSourcePath(max_expected_level, frequency, st.Performance == RF_PERFORMANCE_HIGH_LINEARITY, 0);
    factors = RAVEN_DATA::GetSourceFactors(split_path);
   
   // if (RAVENDebugActive)
    //  RAVEN_DEBUG(RF_DEBUG_INFO, "BRICK=%d PATH=%d\n", brick, split_path);

    // for 1st port, get generator
    utl_IPinMLIter i_pin = pins.Begin();
    RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
    RF_GENERATOR gen = RAVENSM->GetGenerator(port, RF_TONE_1);

    // get total path gain for each port, determine minimum gain and reference port
    double gain[16];
    double port_dsa_in[16];
    double level[16];
    for (RF_PORT port = RF_PORT_1 ; port <= RF_PORT_16 ; ++port)
    {
      gain[port - RF_PORT_1] = 0.0;
      port_dsa_in[port - RF_PORT_1] = 0.0;
      level[port - RF_PORT_1] = -200.0;
    }
    double min_gain = 200.0;
    double frequency = 0.0;
    double gen_level = -200;
    double orig_gen_level = -200;
    RF_PORT reference_port = RF_PORT_NONE;
    int reference_instance;
    for (utl_IPinMLIter i_pin = pins.Begin() ; !i_pin.End() ; i_pin++)
    {

      RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
      int instance = (*i_pin).GetInstance();
      unsigned short i_port = port - RF_PORT_1;
      unsigned short i_brick = RAVEN_BRICK_PORT(port) - RF_BRICK_1;
      {
        SitesContext loaded(LOADED_SITES_TYPE);
        //utl_IPinMLIter i_pin;
        utl_IRFloatM1DIter i_level1(st.Level1, i_pin);
        utl_IRFloatM1DIter i_frequency1(st.Frequency1, i_pin);
        RF_ADJACENT_PORT_MODULE adjacent = (module_used[i_brick][RAVEN_ADJ_PORT_MOD(port) - RF_MODULE_1] ? RF_ADJACENT_PORT_MODULE_ACTIVE : RF_ADJACENT_PORT_MODULE_DISABLED);
          // save level
          level[i_port]= *i_level1;

          // save frequency (one per brick)
          frequency = *i_frequency1;
          gain[i_port] = GetSourceGain(port, frequency, level[i_port], adjacent, factors);//split_path, factors, , adjacent);
          
          double user_gain;
          
         // user_gain = gain[i_port] - level[i_port] + (user_offset[i_port] + dut_gain[i_port]);
         
          //as Jim Morse requested, reference port is determined by lowest path gain
          user_gain = gain[i_port]; //- level[i_port] + (user_offset[i_port] + dut_gain[i_port]);
          
          if (RAVENDebugActive)
            RAVEN_DEBUG(RF_DEBUG_INFO, "PORT=%d ADJ=%d FREQ=%f LEVEL=%f GAIN=%f USER=%f\n", port, adjacent == RF_ADJACENT_PORT_MODULE_ACTIVE,
                                                       frequency,  level[i_brick], gain[i_port], user_gain);

          // find minimum gain and save reference port/tone for each brick
          if (user_gain < min_gain)
          {
            min_gain = user_gain;
            reference_port = port;
            reference_instance = instance;
          }

        // set port output dsa to max attenuation
        if (!split_locked)
          RAVENHW->GetPortModule(port)->SetPortOutputDSA(RAVEN_PORT_MOD_PORT(port), 31.75);
      }
    }
    
    
    
    // setup generators and mux module(s) (per brick and tone)
    if (RAVENDebugActive)
      RAVEN_DEBUG(RF_DEBUG_INFO, "SPLIT BRICK/TONE LOOP (GENERATOR LEVEL)\n");
    RF_DSA path_dsa_code;
    RF_DSA path_dsa_code_2; //set of dsa codes for the second dsa of the path (port in dsa or port out depending on SNR/OIP3)
    RF_DSA path_dsa_code_3; //set of dsa codes for the third dsa of the path (mux in dsa, only use if both other dsas are used to max)
    
   // for (RF_BRICK brick = first_brick ; brick <= last_brick ; ++brick) //NEED THIS?
    
      // set mux input and to max attenuation
     // unsigned short i_brick = brick - RF_BRICK_1;
     
      unsigned short i_ref_port = reference_port - RF_PORT_1;
      
      // debug
      if (RAVENDebugActive)
        RAVEN_DEBUG(RF_DEBUG_INFO, "REF PORT=%d MIN GAIN=%f\n", reference_port, min_gain);

    if (high_snr)
    {
      path_dsa_code = (RF_DSA)((unsigned short)(factors.port_dsa_out * 4.0)); ///how do we start dsas?? 0?
      path_dsa_code_2 = (RF_DSA)((unsigned short)(factors.port_dsa_in * 4.0));
    }
    else
    {
      path_dsa_code = (RF_DSA)((unsigned short)(factors.port_dsa_in * 4.0));
      path_dsa_code_2 = (RF_DSA)((unsigned short)(factors.port_dsa_out * 4.0));
    }
    
     path_dsa_code_3 = (RF_DSA)((unsigned short)(factors.mux_dsa_in * 4.0)); 
     
        // calculate and set generator frequency and level
        if (st.MaxLevel != UTL_VOID)
        {
        
        gen_level = MaxLevel - gain[i_ref_port] - (user_offset[i_ref_port] + dut_gain[i_ref_port]);
        
        }
        else
        gen_level = level[i_ref_port] - gain[i_ref_port] - (user_offset[i_ref_port] + dut_gain[i_ref_port]);
        
        orig_gen_level = gen_level;
        
        if (gen_level < DSA_MAX_ATN) // -92 = 4 - 96 -> 4 is the minimum level we set on the gen, and 96 is approx the max attenuation from all 3 dsas
        {
			//UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Reference port requires more than max attenuation available in the instrument.", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
			//return;
			
			gen_level = gen_level - DSA_MAX_ATN;
        }
        else if (gen_level > 15)
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Setup requires generator to set level above 15dbm, which is not allowed.", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
			return;
        }
       else
        {
        
            //if linear and trying to get between -92 (max atten) and 4, set gen to 4
            if (!high_snr && gen_level > DSA_MAX_ATN && gen_level < GEN_MIN_LINEAR)
            {
        
                //we can still reach these levels by using the three dsas in the source path
                gen_level = GEN_MIN_LINEAR;
            
            }
            else if (high_snr && gen_level > DSA_MAX_ATN && gen_level < GEN_MIN_HI_SNR)
            {
               
                //check for the small range where we can't accomodate 10dbm generator with max attenuation
                //example- user requests -88dbm with high snr mode.
                //we try to make the generator 10dbm, but 10dbm with max atten = 10 - 92 = ~-82dbm is our max
                //we then have to lower the generator to achieve that value
                if (gen_level - DSA_MAX_ATN < GEN_MIN_HI_SNR)
                {
                    gen_level = gen_level - DSA_MAX_ATN;
                }
                else
                {
                    gen_level = GEN_MIN_HI_SNR;
            
                }
    
            }
            else //between 4 and 15 is needed, just set it
            {
                
            }
           
            
        }
               

      // setup hardware
      /*if (!split_locked)
      {
        //RF_GENERATOR generator = RAVENSM->GetGenerator(reference_port, RF_TONE_1);
        
        RAVENHW->GetMuxModule(RF_BRICK_1)->SetInput(RF_MUX_INPUT_A, factors.mux_dsa_in);
        RAVENHW->GetMuxModule(RF_BRICK_1)->SetOutput(RF_PORT_ALL);
        RAVENHW->GetMuxModule(RF_BRICK_1)->Reset();
        
        RAVENHW->GetMuxModule(RF_BRICK_2)->SetInput(RF_MUX_INPUT_A, factors.mux_dsa_in);
        RAVENHW->GetMuxModule(RF_BRICK_2)->SetOutput(RF_PORT_ALL);
        RAVENHW->GetMuxModule(RF_BRICK_2)->Reset();
      }*/
    
     //check if all levels are low, if so we will set the Mux first mode
    //also check if the difference between levels is within the 6dBm limit
    
    bool allLevelsBelow = true;
    double highestLevel = -200;
    double lowestLevel = 100;
    
    for (RF_PORT port = RF_PORT_1 ; port <= RF_PORT_16 ; ++port)
    {
    
        double curPortLevel = level[port - RF_PORT_1];
        
    //only check used ports
    if (curPortLevel == -200)
        continue;
    
    //calculate temp compensation
        double cmp = gen_level + gain[port - RF_PORT_1] - level[port- RF_PORT_1] + (user_offset[port- RF_PORT_1] + dut_gain[port - RF_PORT_1]);
    
    
    if (curPortLevel > highestLevel)
        highestLevel = curPortLevel;
        
    if (curPortLevel < lowestLevel)
        lowestLevel = curPortLevel;
    
    //if any compensation is higher than 48dBm, we set muxFirst mode
    if (cmp > MUX_FIRST_LEVEL)
        muxFirst = true;
    
    
    }
    
    //check to be sure all passed in levels are within 6dBm
    if (highestLevel - lowestLevel > RAVEN_MAX_PORT_LEVEL_DIFFERENCE)
    {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Passed in Split Mode Levels must be within 6dBm of each other.", 
                        UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
    
    }
    
    if (RAVENDebugActive)
      RAVEN_DEBUG(RF_DEBUG_INFO, "SPLIT PIN LOOP (DSAs)\n");
      
    // calculate attenuation factor for each port
    for (utl_IPinMLIter i_pin = pins.Begin() ; !i_pin.End() ; i_pin++)
    {
      // get pin info
      RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
      int instance = (*i_pin).GetInstance();
      unsigned short i_port = port - RF_PORT_1;
      RF_BRICK brick = RAVEN_BRICK_PORT(port);
      unsigned short i_brick = brick - RF_BRICK_1;
      
      factors.mux_dsa_in = 0;
      factors.port_dsa_in = 0;
      factors.port_dsa_out = 0;

      // default pa code
      double path_dsa_gain = (double)path_dsa_code / 4.0;

        // calculate compensation
        double compensation = gen_level + gain[i_port] - level[i_port] + (user_offset[i_port] + dut_gain[i_port]);

        // defaults
        double dsa_compensation = 0.0;
        RF_DSA dsa_code = RF_DSA_0_00_dB;
        double dsa_gain = 0.0;

        // if not nominal
        if (!(nominal & (RF_SRC_OUT_DSA_REL_GAIN | RF_SRC_PA_IN_PATH_REL_GAIN)))
        {
          // get all dsa calfactors
          
          //NOTE: As of now, DSA cal factors are only present in the 10.7GHz frequency, need to extract from those (they are independent
          //of frequency but Denny set factors at that freq for now)
         // double DSA_CAL_FREQ = 10.7e9;
          double DSA_CAL_FREQ = frequency;
          
          //port out dsa ///////////FIX - FIND CAL CODE FOR EACH DSA
          double* dsas_p_out = RAVENReadCalFactors->Get(RAVEN_SCALAR_SOURCE_DELTA_RF_DSA_GAIN, port, 3, 0, 0, 0, 0, 0, 0, DSA_CAL_FREQ);
         
         //port in dsa
          double* dsas_p_in = RAVENReadCalFactors->Get(RAVEN_SCALAR_SOURCE_DELTA_RF_DSA_GAIN, port, 2, 0, 0, 0, 0, 0, 0, DSA_CAL_FREQ);
          
          //mux in dsa
          double* dsas_m_in = RAVENReadCalFactors->Get(RAVEN_SCALAR_SOURCE_DELTA_RF_DSA_GAIN, port, 0, 0, 0, 0, 0, 0, 0, DSA_CAL_FREQ);
           
         int codePIN = -1, codePOUT = -1;
         
         
         //if we determined we are using muxFirst mode, apply that now
         if (muxFirst)
         {
            factors.mux_dsa_in = 31.5;
         
            compensation += dsas_m_in[126];
         }
         
         double compLeft = compensation;
         
         if (isVector) //Port OUT DSA is fixed at 4db for vector
         {
         
         factors.port_dsa_out = (double)RF_DSA_4_00_dB / 4.0;
         
         //remove the gain from turning on 4dbm on the pOut DSA
         compLeft += dsas_p_out[RF_DSA_4_00_dB];
         
         //calculate DSA p in with a fixed p_out of 4db
         path_dsa_gain = dsas_p_in[0];
         
         dsa_compensation = 0;
         
         for (dsa_code = RF_DSA_0_00_dB ; dsa_code < RF_DSA_31_75_dB ; ++dsa_code)
         {
            dsa_compensation = dsas_p_in[dsa_code] - path_dsa_gain;// path_dsa_gain - dsas_m_in[dsa_code + 1];
            
            if (compLeft < (dsa_compensation * -1))
            {
                break;
            }
         }
         
         compLeft += dsa_compensation;
           
              
         factors.port_dsa_in = (double)dsa_code / 4.0;
         
         
         }
         else
         {
         
         //get combination of PortIn and PortOut DSA settings that is closest to target compensation
         GetBestDSACombo (compensation, dsas_p_in, dsas_p_out, codePIN, codePOUT, compLeft);
         
         factors.port_dsa_in = (double)codePIN / 4.0;
         factors.port_dsa_out = (double)codePOUT / 4.0;
         
         }
         
        /* if (compLeft > 1.0)
         {
               //compLeft += DSAfreqOffset; //if we're using the third DSA, add DSA freq correction
               
               //path_dsa_gain = dsas_m_in[path_dsa_code_3[i_brick]];
               path_dsa_gain = dsas_m_in[0];
               for (dsa_code = RF_DSA_0_00_dB ; dsa_code < RF_DSA_31_75_dB ; ++dsa_code)
               {
               double next_dsa_compensation = dsas_m_in[dsa_code + 1] - path_dsa_gain;// path_dsa_gain - dsas_m_in[dsa_code + 1];
               if (compLeft < (next_dsa_compensation * -1))
               {
                    break;
               }
               }
                
               dsa_gain = dsas_m_in[dsa_code];
               dsa_compensation = dsas_m_in[dsa_code] - path_dsa_gain;//path_dsa_gain - dsas_m_in[dsa_code];
               compensation_left += dsa_compensation;
              
               factors.mux_dsa_in = (double)dsa_code / 4.0;
         
         }*/
            /*
            // debug
            if (RAVENDebugActive)
              RAVEN_DEBUG(RF_DEBUG_INFO, "PORT=%d COMP=%f DSA=%f (%02X) REMAIN=%f\n", port, compensation, dsa_compensation, dsa_code, compensation_left);
          */
        } //end if !nonimal
        else
        {
            gen_level = orig_gen_level;      
        }  
          
      //} //end pin for loop
      
      // setup source port
      SetupSourcePortPath(port, factors, frequency, split_locked);

      // cache generator level
      RAVENGenLevelTone1->SetCache(instance, gen_level);
      RAVENSourcePath->SetCache(instance, split_path);
    } //end for pin loop
    
          
   RF_GENERATOR generator = RAVENSM->GetGenerator(reference_port, RF_TONE_1);
   RAVENHW->GetGenerator(generator)->SetFrequencyAndLevel(frequency, gen_level);
   if (!RAVENSM->IsModulated())
      RAVENHW->GetGenerator(generator)->SetModulation(false);
   RAVENGenLevelTone1->SetCache(reference_instance, gen_level);
   if (RAVENDebugActive)
      RAVEN_DEBUG(RF_DEBUG_INFO, "GEN LEVEL=%f REF LEVEL=%f\n", gen_level, level[i_ref_port]);
    
    SetupSourceMuxPorts (module_used[0], module_used[1]);
  } //end split setup

  // turn off sbc clock
  RAVENHW->DisableSBCClock();

  // hardware dump
  if (RAVENDebugActive)
    RAVENHW->Dump();

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_SOURCE_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//void UTL_RAVEN_PR_SOURCE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
//{
//	// debug
//	if (RAVENDebugActive)
//		RAVEN_DEBUG("UTL_RAVEN_PR_SOURCE_SETUP::Write()");

//	// enable sbc clock
//	RAVENHW->EnableSBCClock();

//	// get reference to struct
//	const UTL_RF_SOURCE_STRUCT& st = (const UTL_RF_SOURCE_STRUCT&)value;

//	// loop all pins
//	utl_IPinMLIter i_pin;
//	utl_IRFloatM1DIter i_level(st.Level1, i_pin);
//	utl_IRFloatM1DIter i_frequency(st.Frequency1, i_pin);
//	for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
//	{
//		// get pin info
//		SITE site = (*i_pin).GetSite();
//		int instance = (*i_pin).GetInstance();
//		RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
//		RF_BRICK brick = RAVEN_BRICK_PORT(port);

//		// calculate dut gain (based on S2P file)
//    double dut_gain = 0.0;

//		RFUserCal* uCal = RAVENSetUserCal->getUserCal();
//		if (uCal)
//		{
//			double s21_r = uCal->GetReal(site, (*i_pin).GetPinIndex(), *i_frequency, RF_S21);
//			double s21_i = uCal->GetImaginary(site, (*i_pin).GetPinIndex(), *i_frequency, RF_S21);
//		  dut_gain = 10.0 * log10(s21_r * s21_r + s21_i * s21_i);
//		}

//		// get user offset
//		double user_offset = RAVENSourceLevelOffset->GetCache(instance);

//		// calculate and set generator level
//		RF_GENERATOR generator = RAVENSM->GetGenerator(port, RF_TONE_1);
//		double gain = GetSourceGain(port, *i_frequency, *i_level);
//		double gen_level = *i_level - gain - (user_offset + dut_gain);
//		RAVENHW->GetGenerator(generator)->SetFrequencyAndLevel(*i_frequency, gen_level);

//		// debug info
//		if (RAVENDebugActive)
//			RAVEN_DEBUG(RF_DEBUG_INFO, "PORT=%d LEVEL=%f FREQ=%f OFFSET=%f GAIN=%f GEN LEVEL=%f\n", port, *i_level, *i_frequency, user_offset, dut_gain, gen_level);

//               // std::cout<<"PORT: "   << port <<"\tLEVEL: "  << *i_level << "\tFreq: " << *i_frequency << "\tOFFSET: " << user_offset << "\tGAIN: "  << dut_gain  << "\tGen Level: " << gen_level   << std::endl; 



//		// check for locked path
//		if (RAVENPathMode->GetCache(instance) != RF_PATH_LOCKED)
//		{
//			// turn off modulation if applicable
//			if (!RAVENSM->IsModulated())
//				RAVENHW->GetGenerator(generator)->SetModulation(false);

//			// setup mux module
//			RAVENHW->GetMuxModule(brick)->SetInput(RF_MUX_INPUT_A);
//			RAVENHW->GetMuxModule(brick)->SetOutput(RAVEN_MUX_MOD_PORT_PORT(port));

//			// setup port module
//			RAVENHW->GetPortModule(port)->SetSrcIn(RF_PORT_SRC_MODE_A);
//			RAVENHW->GetPortModule(port)->SetSrcOut();

//			// Raven only has one valid source path at this time
//			// cache the value so we know that source has been setup
//			RAVENSourcePath->SetCache(instance, RF_SRC_PATH_1);
//		}

//		// cache values
//		RAVENGenLevelTone1->SetCache(instance, gen_level);
//		RAVENFrequencyTone1->SetCache(instance, *i_frequency);
//		RAVENLevelTone1->SetCache(instance, *i_level);
//		RAVENConnection->SetCache(instance, CONNECT_ON);
//		RAVENNoiseSourceConnection->SetCache(instance, CONNECT_OFF);
//		RAVENNoiseSource->SetCache(instance, RF_NOISE_OFF);

//		// send to focus frequency file
//		UTLFocusFrequencySupport::AddFocusFreqData("RF_SETUP_SOURCE", port, *i_frequency, *i_level);
//	}

//	// cache non pin based properties
//	RAVENSourcePerformance->SetCache(st.Performance);

//	// turn off sbc clock
//	RAVENHW->DisableSBCClock();

//	// hardware dump
//	if (RAVENDebugActive)
//		RAVENHW->Dump();
//}
	//		RAVENHW->GetMuxModule(brick)->SetOutput(RAVEN_MUX_MOD_PORT(port));
	//		RAVENHW->GetPortModule(port)->SetSrcIn(RF_PORT_SRC_MODE_A, RAVEN_PORT_MOD(port));
		//	RAVENHW->GetPortModule(port)->SetSrcOut(RAVEN_PORT_MOD_PORT(port), 0);

			//RAVENHW->GetPortModule(port)->SetSrcIn(RF_PORT_SRC_MODE_A, 0.0); // fixed - was passing in port num instead of DSA value to SetSrcIn(const RF_PORT_SRC_MODE mode, const double srcDSA) 

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_TERMINATION::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_TERMINATION::Write(const utl_IPinML& pins, const int& value)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG("UTL_RAVEN_PR_TERMINATION::Write()");

	// turn on SBC Clock
	RAVENHW->EnableSBCClock();

	// loop pins
	utl_IPinMLIter i_pin;
	for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
	{
		// get pin info
		RF_PORT port = (RF_PORT)i_pin->GetBoardChannel();

		// reset port
		RAVENHW->GetPortModule(port)->ResetPort();
	}

	// turn off SBC Clock
	RAVENHW->DisableSBCClock();

	// hardware dump
	if (RAVENDebugActive)
		RAVENHW->Dump();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_USER_MEASURE_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_USER_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG("UTL_RAVEN_PR_USER_MEASURE_SETUP::Write()");

	// turn on SBC Clock
	RAVENHW->EnableSBCClock();

	// get reference to struct
	const UTL_RF_USER_MEASURE_STRUCT& st = (const UTL_RF_USER_MEASURE_STRUCT&)value;

	// save measure type
	RAVENMeasureStart->m_task = st.Task;

	// save for prepare
	m_if_path = st.IFPath;

	// check some conditions
	bool is_vector = (st.Task == UTL_RF_VECTOR_1PORT_MEASURE_SETUP_TASK || st.Task == UTL_RF_VECTOR_2PORT_MEASURE_SETUP_TASK);
	bool is_noise = (st.Task == UTL_RF_NOISE_TERMINATION_MEASURE_SETUP_TASK || st.Task == UTL_RF_NOISE_YFACTOR_MEASURE_SETUP_TASK);
	bool use_dig = RAVENSM->UseDigitizer();
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_INFO, "VECTOR MEASURE: %s\n", is_vector ? "TRUE" : "FALSE");
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_INFO, "NOISE MEASURE: %s\n", is_noise ? "TRUE" : "FALSE");

	// save frequency (checks for scalar in validate)
	SiteIter si = ActiveSites.Begin();
	double frequency = st.Frequency[*si][0];

	// check for high linearity or high SNR mode
	bool linearity = (st.Performance == RF_PERFORMANCE_HIGH_LINEARITY);

	// reset LO MUX (before change generator frequency)
	//if (st.ResetLO)
	//	for (RF_BRICK brick = RF_BRICK_1; brick <= RF_BRICK_2; ++brick)
	//		if (RAVENHW->GetBrick(brick))
	//			RAVENHW->GetMuxModule(brick, RF_MODULE_1)->ResetPort();

	// program LO generator
	unsigned short harmonic = st.Harmonic[*(ActiveSites.Begin())][0];
	double lo_freq = frequency * harmonic;
	double lo_offset = st.LOOffset[*(ActiveSites.Begin())][0];
	RFS::LO_DATA lo_data = RAVENHW->SetupLOGenerator(lo_offset, lo_freq);
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_INFO, "LO GENERATOR:: FREQ=%10.6fGHz  OFFSET=%12.6fMHz\n", lo_freq / 1e9, lo_offset / 1e6);

	// loop pins
	utl_IPinML dig_pins;
	utl_IPinMLIter i_pin, i_dig_pin;
	if (use_dig)
	{
		dig_pins = UTL_GetInternalPinML(RAVENSM->GetDIGPins());
		i_dig_pin = dig_pins.Begin();
	}
	utl_IRFloatM1DIter i_level(st.Level, i_pin);
	for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
	{
		// get pin info
		SITE site = i_pin->GetSite();
		int instance = i_pin->GetInstance();
		RF_PORT port = (RF_PORT)i_pin->GetBoardChannel();
		RF_BRICK brick = RAVEN_BRICK_PORT(port);
		RF_MODULE module = RAVEN_PORT_MOD(port);
		unsigned short pin_index = i_pin->GetPinIndex();
		
		//put the filter in Isolated mode to prevent a signal from going into the dig
		//until the measure setup is complete
		RAVENHW->GetPortModule(port)->SetRcvIF(31.5, RF_PORT_FILTER_ISOLATED);

		// calculate filter frequencies based on occupied bandwidth if applicable
		double filter_frequency, occupied_bandwidth = 0.0;
		RF_FILTER_TYPE filter_type;
		if (!(st.OccupiedBandwidth == UTL_VOID))
		{
			// if LO offset is < occupied bandwidth / 2.0 there would be spectral foldover in the IF (can be used for IMD3 testing to compress IF bandwidth)
			occupied_bandwidth = st.OccupiedBandwidth[site][pin_index];
			double highest_signal_frequency = fabs(st.LOOffset[*(ActiveSites.Begin())][0]) + occupied_bandwidth / 2.0;
			filter_frequency = (highest_signal_frequency <= 45e6 ? 45e6 : highest_signal_frequency);
			filter_type = (highest_signal_frequency <= 45e6 ? RF_FILTER_LOW_PASS : highest_signal_frequency >= 180e6 ? RF_FILTER_HIGH_PASS : RF_FILTER_NONE);
		}
		else
		{
			filter_type = st.FilterType;
			filter_frequency = (filter_type == RF_FILTER_LOW_PASS ? 45e6 : (filter_type == RF_FILTER_HIGH_PASS ? 180e6 : 800e6));
		}
		RF_PORT_FILTER filter = RAVEN_DATA::GetRcvFilter(filter_frequency);

		// get digitizer info (index and filter)
		short dig_channel= -1;
		short dig_idx = -1;
		unsigned short dig_opt = 1;                //there is only 1 dig option
		int dig_filter = 0;
		int dig_adc = 1;
		if (use_dig)
		{
		   
		  dig_idx = RAVENHW->GetDIGIndexFromDIGOption(port, dig_opt);
		  double dig_filter_frequency = RAVENDigFilterFrequency->GetCache(instance);
		  dig_filter = (dig_filter_frequency == 150e6 ? 2 : (dig_filter_frequency == 300e6 ? 3 : 1));
		  dig_adc = (RAVENConverterRate->GetCache(instance) <=  250e6 ? 1 : 2);
		  ++i_dig_pin;
		}

		// compute measure frequency based on fundamental freq
		double msr_frequency = frequency;

		// consider level offset to determinne actual level
		double level_offset = 0.0;
		if (st.Scalar)
			level_offset = RAVENMeasureLevelOffset->GetCache(instance);
		double level = (*i_level) + level_offset;

		// define path (if not given)
		bool locked = (RAVENPathMode->GetCache(instance) == RF_PATH_LOCKED);
		RF_RCV_PATH path = st.Path;
		if (path == RF_RCV_PATH_UNKNOWN)
			if (locked)
				path = RAVENReceivePath->GetCache(instance);
			else
				path = RAVEN_DATA::GetMeasurePath(st.Mode, is_vector, level, !use_dig, linearity);
		else
			locked = false;
		RAVENReceivePathNoFilter->SetCache(instance, path); 
		RAVENReceivePathFilter->SetCache(instance, path); 

		// degub info
		if (RAVENDebugActive)
			RAVEN_DEBUG(RF_DEBUG_INFO, "PATH=%d FILT=%d MODE=%d ISVECTOR=%d LEVEL=%f FREQ=%f MEASFREQ=%f LOCKED=%d ISDIG=%d)\n", path, filter, (unsigned int)(st.Mode), is_vector, level, frequency, 
			            msr_frequency, locked, use_dig);

		// hardware gains
		double rf_gain = 0.0, if_gain = 0.0, if_response = 0.0, if_dsa_gain = 0.0, if_dsa_gain_calc = 0.0;
		double if_det_slope_offset[2] = { 1.0, 0.0 };

		// get factors for path (based on level or given)
		RAVEN_MSR_FACTORS factors = RAVEN_DATA::GetMeasureFactors(path);
        if (RAVENDebugActive)
            RAVEN_DEBUG(RF_DEBUG_INFO, "MEASURE FACTORS: MODE=%i DSA_IN=%f DSA_VEC=%f PORT_GN=%i RCV_GN=%i DSA_IF=%f\n", 
                        factors.mode, factors.dsa_in, factors.dsa_vector, factors.port_gain, factors.rcv_gain, factors.dsa_if);
                        
		// scalar measure
		if (!(RAVENNominalCalFactor->GetCache() & RF_NOMINAL_CAL_FACTOR_ALL_MSR) && !is_noise && !is_vector)
		{
			double* rf = RAVENReadCalFactors->Get(RAVEN_SCALAR_MEASURE_RF_PATH_GAIN, port, path, 0, 0, 0, 0, 0, 0, msr_frequency);
			double* path_delta = RAVENReadCalFactors->Get(RAVEN_SCALAR_MEASURE_IF_PATH_DELTA_GAIN, RAVEN_IF_PORT_MODULE_NUM(port), filter, 0, 0, 0, 0, 0, 0, 0.0);
			double* dig_delta = NULL;
			double* dig_delta_det_ref = NULL;
			double* freq_delta;
			if (use_dig)
			{
				dig_delta = RAVENReadCalFactors->Get(RAVEN_SCALAR_MEASURE_IF_DIGITIZER_DELTA_GAIN, RAVEN_IF_PORT_MODULE_NUM(port), dig_idx, dig_adc, dig_filter, 0, 0, 0, 0, 0.0);
				freq_delta = RAVENReadCalFactors->Get(RAVEN_SCALAR_MEASURE_IF_FREQUENCY_DELTA_GAIN, RAVEN_IF_PORT_MODULE_NUM(port), filter, dig_idx, dig_filter, dig_adc, 0, 0, 0, lo_data.if_frequency);
			}
			else
			{
				dig_delta_det_ref = RAVENReadCalFactors->Get(RAVEN_SCALAR_MEASURE_IF_DIGITIZER_DELTA_GAIN, RAVEN_IF_PORT_MODULE_NUM(port), 1, 1, 1, 0, 0, 0, 0, 0.0);
				dig_delta = RAVENReadCalFactors->Get(RAVEN_SCALAR_MEASURE_IF_DECTECTOR_DELTA_GAIN_AND_OFFSET, RAVEN_IF_PORT_MODULE_NUM(port), 0, 0, 0, 0, 0, 0, 0, 0.0);
				freq_delta = RAVENReadCalFactors->Get(RAVEN_SCALAR_MEASURE_IF_DECTECTOR_FREQUENCY_RESPONSE_DELTA_GAIN_AND_OFFSET, RAVEN_IF_PORT_MODULE_NUM(port), filter, dig_idx, 0, 0, 0, 0, 0, lo_data.if_frequency);
			}
			if (rf && path_delta && dig_delta && freq_delta )
			{
				// calculate all gains
				rf_gain = rf[0];
				if (use_dig)
				{
					if_response = freq_delta[0];
					if_dsa_gain_calc = (linearity ? 4.0 : 9.0) - (level + rf_gain);
				}
				else
				{
					if_response = freq_delta[1];
					if_dsa_gain_calc = -level - 25.0;
					if_det_slope_offset[0] = dig_delta[0];
					if_det_slope_offset[1] = dig_delta[1];
				}
				if (RAVENDebugActive)
					RAVEN_DEBUG(RF_DEBUG_INFO, "dig_delta[0]=%.6f dig_delta[1]=%.6f level=%.6f rf_gain=%.6f if_response=%.6f if_dsa_gain_calc=%.6f if_det_slope_offset[0]=%.6f/[1]%.6f\n", dig_delta[0], dig_delta[1], level, rf_gain, if_response, if_dsa_gain_calc,	if_det_slope_offset[0],	if_det_slope_offset[1]);

				if_dsa_gain = if_dsa_gain_calc - path_delta[0] - if_response;
				if_dsa_gain = (if_dsa_gain > -1.0 ? -1.0 : (if_dsa_gain < -31.75 ? -31.75 : if_dsa_gain));
				RF_DSA dsa_code = (RF_DSA)((unsigned short)(-if_dsa_gain * 4.0));

				if (RAVENDebugActive)
					RAVEN_DEBUG(RF_DEBUG_INFO, "RF=%.6f IF=%.6f IFF=%.6f DSA=%.6f/%.6f\n", rf_gain, if_gain, if_response, if_dsa_gain, if_dsa_gain_calc);

				double* path_delta = RAVENReadCalFactors->Get(RAVEN_SCALAR_MEASURE_IF_PATH_DELTA_GAIN, RAVEN_IF_PORT_MODULE_NUM(port), filter, dsa_code, 0, 0, 0, 0, 0, 0.0);
				if(use_dig)
					if_gain = path_delta[0] + dig_delta[0];
				else
					if_gain = path_delta[0] + dig_delta_det_ref[0];

				if (RAVENDebugActive)
					RAVEN_DEBUG(RF_DEBUG_INFO, "IF=%.6f\n", if_gain);
			}
		}

		// noise
		else if (is_noise)
		{
			FACTOR_TYPE offset;
			FACTOR_TYPE* msr_cf = RAVENReadCalFactors->Get(RAVEN_NOISE_MEASURE, port, dig_idx, 0, 0, 0, 0, 0, 0, msr_frequency, false, &offset);
			if (msr_cf)
			{
                           //TODO Lets not do this         
                           /*                  
				if_dsa_gain = (msr_frequency < 3e9 ? -20.0 : -8.0);
				if (msr_frequency < 3e9 && (msr_frequency + offset) >= 3e9)
					if_dsa_gain = -8.0;
                           */   
			}
		}

		// vector
		else if ((is_vector || (RAVENNominalCalFactor->GetCache() & RF_NOMINAL_CAL_FACTOR_ALL_MSR)) && st.Mode != RF_SCALAR)
		{
		  if_dsa_gain = -factors.dsa_if;
		}

		// debug info
		if (RAVENDebugActive)
			RAVEN_DEBUG(RF_DEBUG_INFO, "CALFACTOR MSR: RF=%f IF=%f DSA=%f\n", rf_gain, if_gain, if_dsa_gain);

		// setup port module
		RAVENHW->GetPortModule(port)->SetRcvIn(factors.mode, RAVEN_PORT_MOD_PORT(port), factors.dsa_in, factors.dsa_vector, factors.port_gain);
		RAVENHW->GetPortModule(port)->SetRcvIF(-if_dsa_gain, filter);
		RAVENHW->GetPortModule(port)->SetRcvRF(factors.rcv_gain);

		// FIX setup LO mux
		RAVENHW->GetLOMuxModule(brick)->Set(RF_MUX_INPUT_A, 0.0, RAVEN_MUX_MOD_PORT(port), 0.0, true);

		// setup IF matrix if not log amp
		if (use_dig)
        {

            // Determine if we want the main port or the adjacent port, which
            // is connected to the external PXI digitizer
            RF_RESOURCE_MODE mode = RAVENSM->GetResourceMode(RF_SETUP_MEASURE);
            const bool adjacent = mode & RF_DIG_EXTERNAL;
	    //            printf("mode = %d, adjacent = %s\n", mode, (adjacent ? "true" : "false"));

            // I don't know why this was left here commented out
            //DSL RAVENHW->GetBrick(brick)->Connect(RAVEN_PORT_MOD_PORT(port), (dig_opt == 1 ? RF_MODULE_3 : RF_MODULE_1), true, (dig_opt == 1 ? RF_PORT_2 : RF_PORT_1));
            // my old one			RAVENHW->GetBrick(brick)->Connect(RAVEN_PORT_MOD_PORT(port), (dig_idx == 1 ? RF_MODULE_3 : RF_MODULE_1), true, (dig_idx == 1 ? RF_PORT_2 : RF_PORT_1), adjacent); 
			RAVENHW->GetBrick(brick)->ConnectDIG(port, dig_idx, true, adjacent);
        } 
		else
		{
			RF_MODULE output[] = { RF_MODULE_4, RF_MODULE_4, RF_MODULE_3, RF_MODULE_2 };
			RF_MODULE input[] = { RF_MODULE_4, RF_MODULE_4, RF_MODULE_1, RF_MODULE_2 };
			RAVENHW->GetBrick(brick)->SetIFMatrixInput(module, output[module - RF_MODULE_1]);
			RAVENHW->GetBrick(brick)->SetIFMatrixOutput(output[module - RF_MODULE_1], input[module - RF_MODULE_1]);
		}

		// cache data
		RAVENMeasureMode->SetCache(instance, st.Mode);
		RAVENMeasureLevel->SetCache(instance, *i_level);
		RAVENMeasureFrequency->SetCache(instance, frequency);
		RAVENLOOffset->SetCache(instance, lo_data.offset);
		RAVENIFFrequency->SetCache(instance, lo_data.if_frequency);
		RAVENLOFrequency->SetCache(instance, lo_data.frequency);
		RAVENFilterType->SetCache(instance, filter_type);
		RAVENFilterFrequency->SetCache(instance, filter_frequency);
		RAVENOccupiedBandwidth->SetCache(instance, occupied_bandwidth);
		RAVENReceivePath->SetCache(instance, path);
		RAVENBin->SetCache(instance, RAVENDownConversion->GetCache(instance) ? 0 : RFS::MATH::Bin(RAVENSamples->GetCache(instance), RAVENSampleRate->GetCache(instance), lo_data.if_frequency, RAVENDigLOFrequency->GetCache(instance)));
		RAVENRFGain->SetCache(instance, rf_gain);
		RAVENRFCalfactor->SetCache(instance, -(rf_gain + if_gain));
		RAVENIFGain->SetCache(instance, if_gain);
		RAVENIFResponse->SetCache(instance, if_response);
		RAVENIFDetSlope->SetCache(instance, if_det_slope_offset[0]);
		RAVENIFDetOffset->SetCache(instance, if_det_slope_offset[1]);
        RAVENIFDSAGain->SetCache(instance, if_dsa_gain);
		RAVENDecimationRatioRead->SetCache(instance, 1);
		RAVENDownConversionRead->SetCache(instance, false);
		RAVENUndersamplingFactor->SetCache(instance, 1);

		// send to focus frequency file
		UTLFocusFrequencySupport::AddFocusFreqData("RF_SETUP_MEASURE", port, frequency * harmonic, *i_level);
	}

	// cache no pin based properties
	RAVENMeasurePerformance->SetCache(st.Performance);
	RAVENSyncMode->SetCache(st.SyncMode);

	// turn off SBC Clock
	RAVENHW->DisableSBCClock();

	// hardware dump
	if (RAVENDebugActive)
		RAVENHW->Dump();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_VECTOR_1PORT_MEASURE_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// setup for a 1 port vector measurement
// . source uses path 19 (specific for vector)
// . measure uses a negative LO offset
// . 7MHz diplexer and 1MHz band pass filter are always selected
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_VECTOR_1PORT_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG("UTL_RAVEN_PR_VECTOR_1PORT_MEASURE_SETUP::Write()");

	// get reference to struct
	const UTL_RF_VECTOR_MEASURE_STRUCT& st = (const UTL_RF_VECTOR_MEASURE_STRUCT&)value;

	// get # pins
	unsigned short num_pins = pins.GetNumPins();

	// get # frequencies
	unsigned long num_frequencies = st.Frequency.GetSize();

	// get # ratio averages
	unsigned long numRatioLoops = st.RatioAverages;

	// get measure setup based on resolution bandwidth
	RAVEN_MEASURE_DATA data = RAVEN_DATA::GetMeasureData(st.ResolutionBandwidth);

	// make conversions
	FloatM1D level(num_pins, st.Level);
	FloatM1D frequency(num_pins, FloatM(st.Frequency[0]));
	FloatM1D bandwidth(num_pins, FloatM(st.ResolutionBandwidth));
	FloatM1D if_frequency(num_pins, data.if_frequency);

	// setup digitzer (2 loops per frequency)
	UTL_RF_DIG_MEASURE_TASK_ENUM task = (st.ResolutionBandwidth == 0.0 ? UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK : UTL_RF_DIG_MEASURE_TASK);
	RAVENDigMeasureSetup->Write(pins, UTL_RF_DIG_MEASURE_STRUCT(task, data.samples, data.sample_rate, UTL_VOID, DSP_FILTER_LOW_PASS, 1e9, st.Averages, RF_AVERAGE_UTP, UTL_VOID,
																															st.Frequency.GetSize() * 2 * numRatioLoops, false, data.if_frequency, RF_IF_FREQUENCY, 0.0, true, true, true, DSP_CONVERTER_AUTO));

	// setup source (always use path 1)
	RAVENSourceSetup->Write(pins, UTL_RF_SOURCE_STRUCT(UTL_RF_SOURCE_PATH_TASK, level, frequency, UTL_VOID, UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, RF_SRC_PATH_1, UTL_VOID));

	// setup measure (always use negative LO offset)
	RAVENUserMeasureSetup->Write(pins, UTL_RF_USER_MEASURE_STRUCT(st.Task, RF_INCIDENT, level, frequency, UnsignedM1D(num_pins, 1), -if_frequency, RF_FILTER_LOW_PASS,
																																FloatM1D(num_pins, 40e6), FloatM1D(num_pins, 0.0), UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS,
																																RF_IF_PATH_AUTO, RF_RCV_PATH_UNKNOWN, false));

	// for all ports
	utl_IPinMLIter i_pin;
	for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
	{
		// get pin info
		int instance = i_pin->GetInstance();
		RF_PORT port = (RF_PORT)i_pin->GetBoardChannel();

		// send to focus frequency file
		for (unsigned long index = 0; index < num_frequencies; index++)
			UTLFocusFrequencySupport::AddFocusFreqData("RF_SETUP_VECTOR", port, st.Frequency[index], st.Level[i_pin->GetSite()]);

		// cache data
		RAVENVectorRatioAverages->SetCache(instance, st.RatioAverages);
	}

	// store local data
	m_capture_wait = data.samples / data.sample_rate * st.Averages;
	if (RAVENDebugActive)
		RAVEN_DEBUG(RF_DEBUG_INFO, "m_capture_wait: %f\n", m_capture_wait);
	m_level = level;
	PRS->VectorMeasureReadData()->_frequencies = st.Frequency;
	BoolS1D isMuxDsaMax( PRS->VectorMeasureReadData()->_frequencies.GetSize(), false);
	PRS->VectorMeasureReadData()->_isMuxDsaMaxAtFreq = isMuxDsaMax;
	m_if_frequency = if_frequency;
	m_ratio_averages = st.RatioAverages;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_VECTOR_2PORT_MEASURE_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_VECTOR_2PORT_MEASURE_SETUP::Write(const utl_IPinML& ipins1, const UTL_GENERIC_STRUCT& value)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG("UTL_RAVEN_PR_VECTOR_2PORT_MEASURE_SETUP::Write()");

	// Check for Serialization map and get current index or set to default 0
	//int smidx = smidx = UTLSerMapIterSupport::GetSerMapIterCurrentLoopIndex();
	//int max_smidx = UTLSerMapIterSupport::GetSerMapIterMaxLoopIndex();

	// get reference to struct
	const UTL_RF_VECTOR_MEASURE_STRUCT& st = (const UTL_RF_VECTOR_MEASURE_STRUCT&)value;

	// get measure setup based on resolution bandwidth
	RAVEN_MEASURE_DATA data = RAVEN_DATA::GetMeasureData(st.ResolutionBandwidth);

	// get # frequencies
	unsigned long num_frequencies = st.Frequency.GetSize();

	// get # ratio averages
	unsigned long numRatioLoops = st.RatioAverages;

	// get all pins
	PinML pins1 = RAVENSM->GetCurrentPin(RF_SETUP_MEASURE);
	PinML pins2 = st.ForwardPins;
	utl_IPinML ipins2 = UTL_GetInternalPinML(pins2);
	ipins2.SetFilter(utl_HWAttr(RAVENDRV->HWTypeRAVEN));
	PinML pins = pins1 + pins2;
	RAVENSM->FindPin(pins, RF_SETUP_MEASURE, true);
	m_dig_pins = RAVENSM->GetDIGPins();
	utl_IPinML ipins = UTL_GetInternalPinML(pins);

	// setup digitzer
	UTL_RF_DIG_MEASURE_TASK_ENUM task = (st.ResolutionBandwidth == 0.0 ? UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK : UTL_RF_DIG_MEASURE_TASK);
	RAVENDigMeasureSetup->Write(ipins, UTL_RF_DIG_MEASURE_STRUCT(task, data.samples, data.sample_rate, UTL_VOID, DSP_FILTER_LOW_PASS, 1e9, st.Averages, RF_AVERAGE_UTP, UTL_VOID, num_frequencies * 4 * numRatioLoops,
																															 false, data.if_frequency, RF_IF_FREQUENCY, 0.0, true, true, true, DSP_CONVERTER_AUTO));
	// make conversions
	unsigned short num_pins = pins1.GetNumPins();
	FloatM1D level(num_pins, st.Level);
	FloatM1D frequency(num_pins, FloatM(st.Frequency[0]));
	FloatM1D bandwidth(num_pins, FloatM(0.0));
	FloatM1D if_frequency(num_pins, data.if_frequency);

	// setup measure (always use negative LO offset)
	RAVENSM->FindPin(pins1, RF_SETUP_MEASURE, true);
	RAVENUserMeasureSetup->Write(ipins1, UTL_RF_USER_MEASURE_STRUCT(st.Task, RF_INCIDENT, level + st.DUTGain, frequency, UnsignedM1D(num_pins, 1), -if_frequency, RF_FILTER_NONE,
																																	FloatM1D(num_pins, 1e9), FloatM1D(num_pins, 0.0), UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS,
																																	RF_IF_PATH_AUTO, RF_RCV_PATH_UNKNOWN, false));


	// setup measure (always use negative LO offset)
	RAVENSM->FindPin(pins2, RF_SETUP_MEASURE, true);
	RAVENUserMeasureSetup->Write(ipins2, UTL_RF_USER_MEASURE_STRUCT(st.Task, RF_REFLECTED, level + st.DUTGain, frequency, UnsignedM1D(num_pins, 1), -if_frequency, RF_FILTER_NONE,
																																	FloatM1D(num_pins, 1e9), FloatM1D(num_pins, 0.0), UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS,
																																	RF_IF_PATH_AUTO, RF_RCV_PATH_UNKNOWN, false, false));

	// for all ports (both pins)
	RAVENSM->FindPin(pins, RF_SETUP_MEASURE, true);
	utl_IPinMLIter i_pin1, i_pin2;
	for (i_pin1 = ipins1.Begin(), i_pin2 = ipins2.Begin(); !i_pin1.End(); i_pin1++, i_pin2++)
	{
		// get pin info
		int instance1 = i_pin1->GetInstance();
		RF_PORT port1 = (RF_PORT)i_pin1->GetBoardChannel();
		int instance2 = i_pin2->GetInstance();
		RF_PORT port2 = (RF_PORT)i_pin2->GetBoardChannel();

		// send to focus frequency file
		for (unsigned long index = 0; index < num_frequencies; index++)
			UTLFocusFrequencySupport::AddFocusFreqData("RF_SETUP_VECTOR", (short unsigned int)(port1 < port2 ? port1 : port2), (short unsigned int)(port1 < port2 ? port2 : port1), (double)st.Frequency[index], (double)st.Level[i_pin1->GetSite()]);

		// cache data
		RAVENVectorWait->SetCache(instance1, st.Wait);
		RAVENVectorWait->SetCache(instance2, st.Wait);
		RAVENVectorRatioAverages->SetCache(instance1, st.RatioAverages);
		RAVENVectorRatioAverages->SetCache(instance2, st.RatioAverages);
	}

	// store local data
	m_capture_wait = data.samples / data.sample_rate * (st.Averages + 2);
	m_user_wait = st.Wait;
	m_level = level;
	m_dut_gain = st.DUTGain;
	m_pins = st.ForwardPins;
	m_if_frequency = if_frequency;
	m_ratio_averages = st.RatioAverages;
	PRS->VectorMeasureReadData()->_frequencies = st.Frequency;
	BoolS1D isMuxDsaMax( PRS->VectorMeasureReadData()->_frequencies.GetSize(), false);
	PRS->VectorMeasureReadData()->_isMuxDsaMaxAtFreq = isMuxDsaMax;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_SET_USERCAL::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_SET_USERCAL::Write(const UTL_GENERIC_STRUCT& value)
{
	//converts the given generic struct value into the USERCAL_STRUCT, then extracts the RFUserCal data
	userCal = ((const UTL_RF_SET_USERCAL_STRUCT&)value).data;

	return;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_TO_DSP_GAIN_OFFSET::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RAVEN_PR_TO_DSP_GAIN_OFFSET::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// debug
	if (RAVENDebugActive)
		RAVEN_DEBUG("UTL_RAVEN_TO_DSP_PR_GAIN_OFFSET::Write()");

	// get reference to struct
	const UTL_RF_TO_DSP_GAIN_OFFSET_STRUCT& st = (const UTL_RF_TO_DSP_GAIN_OFFSET_STRUCT&)value;

	PinML awg_pins = RAVENSM->GetAWGPins(st.ModulationMode, st.Tone);
	if (st.Type == UTL_VOID) // common mode offset
	{
		// set common mode offset
		const DSPOffsetModeM1D mode(awg_pins.GetNumPins(), DSPOffsetModeM(DSP_OFFSET_INTERNAL));
		RAVENDSPPM->WriteProperty(UTL_DSP_PR_OFFSET_MODE, awg_pins, mode);
		const FloatM1D offset(awg_pins.GetNumPins(), st.Value[0]);
		RAVENDSPPM->WriteProperty(UTL_DSP_PR_OFFSET, awg_pins, offset);
	}
	else
	{
		switch(st.Type)
		{
		case DSP_ANALOG_GAIN:
			{
				const FloatM1D myGain(awg_pins.GetNumPins(), st.Value[0]);
				RAVENDSPPM->WriteProperty(UTL_DSP_PR_GAIN, awg_pins,UTL_DSP_GAIN_STRUCT(UTL_DSP_GAIN_ANALOG_TASK, myGain));
				break;

			}
		case DSP_DIGITAL_GAIN:
			{
				const FloatM1D myGain(awg_pins.GetNumPins(), st.Value[0]);
				RAVENDSPPM->WriteProperty(UTL_DSP_PR_GAIN, awg_pins,UTL_DSP_GAIN_STRUCT(UTL_DSP_GAIN_DIGITAL_TASK, myGain));
				break;

			}

		} // switch
	} //else
}

