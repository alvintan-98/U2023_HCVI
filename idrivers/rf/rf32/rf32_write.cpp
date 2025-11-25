//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf32_write.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2011-04-01 jfulco
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//testing

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include <math.h>
#include "rf32_driver.h"
#include "rf/rf32/rf32_hardware.h"
#include "rf/rf32/rf32_math.h"
#include <UTLSerMapIterSupport.h>
#include "stgcore/licensing/server/InstanceContext.h"

// enVision
#include "dev/UTLFocusFrequencySupport.h"
#include <stdio.h>

//licensing
#include "dev/UTL_ModelSupport.h"

// Overlay Support
#include "support_lib/rf/rf_overlay_callback.h"

// cal support
#include "instrument_generic/caldata/CalDataCharacterizer.h"

// stdlib
using namespace std;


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
extern UTL_RF_WAVEFORM_MANAGER *RF32RFWM;

// generic DSP driver property manager object pointer
extern UTL_PROPERTY_MANAGER* RF32DSPPM;

// resource manager object pointer
extern UTL_RESOURCE_MANAGER* RF32RM;

// delay manager object pointer
extern UTL_DELAY_MANAGER* RF32DM;

// RF32 HB number of licenses acquired
extern int RF32_HBF400_License;

// RF32 Qorvo DSA number of licenses acquired
extern int RF32_QorvoDSA_License;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_DIG_MEASURE_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_DIG_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// debug
	if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_DIG_MEASURE_SETUP::Write()");

	// get reference to struct
	const UTL_RF_DIG_MEASURE_STRUCT& st = (const UTL_RF_DIG_MEASURE_STRUCT&)value;

	// get digs pins
	PinML dig_pins = RF32SM->GetDIGPins();
	unsigned short num_pins = dig_pins.GetNumPins();
	unsigned short num_channels = num_pins * ActiveSites.GetNumSites();

  // redundancy check
  if (!RF32HW->IsDIGHSB() && m_st.RedundantButAverages(st, dig_pins))
  {
    StringM1D waves(num_pins);
    for (unsigned short pin_index = 0; pin_index < num_pins; pin_index++)
    {
      StringS wavename = "__RF32_" + dig_pins[pin_index].GetName();
      UTL_DSP_ARBITRARY_WAVEFORM* waveform = dynamic_cast<UTL_DSP_ARBITRARY_WAVEFORM*>(RF32WM->FindWaveform(wavename));
      if (waveform)
      {
        waveform->SetUTPAverages(st.Averages);
        waveform->SetRedundantButAverages(true);
        waveform->SetSelection(0, 0);
        RF32WM->Select(waveform, dig_pins[pin_index]);
        waves.SetValue(pin_index, wavename);
      }
      else
        printf("uexpected error\n");
    }
    RF32DSPPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, dig_pins, waves);
    bool low_precision = (st.Precision == RF_LOW_PRECISION || st.Precision == UTL_VOID);
    if (st.Precision == UTL_VOID && st.AverageMode == RF_AVERAGE_UTP && st.Averages > 1)
      low_precision = false;
    RF32DSPPM->WriteProperty(UTL_DSP_PR_LOW_PRECISION_MODE, dig_pins, BoolM1D(num_pins, low_precision));
    for (utl_IPinMLIter i_pin = pins.Begin(); !i_pin.End(); i_pin++)
    {
      RF32Averages->SetCache((*i_pin).GetInstance(), st.Averages);
		  RF32Precision->SetCache((*i_pin).GetInstance(), low_precision ? RF_LOW_PRECISION : RF_HIGH_PRECISION);
    }
    m_st.Averages = st.Averages;
    return;
  }

	// check for down conversion
	bool bcomplex = (st.Task == UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK);

	// calculate actual sample rate
	unsigned int modulo = 1;
	FloatM sample_rate, converter_rate;
	UnsignedM decimation_ratio;
	double min_rate = RF32ConverterRate->MinConverterRate();
	double max_rate = RF32ConverterRate->MaxConverterRate();
	if (st.DecimationRatio == UTL_VOID)
	{
    ProfilerContext pc( "NoTest" );

		sample_rate = st.SampleRate;
		{
			ProfilerContext	pc( "NoTest" );
			UnsignedM decimation_stages = sample_rate >= min_rate ? 0 : MATH.Log(min_rate * 2.0 / sample_rate) / MATH.Log(2.0);
			decimation_ratio = MATH.Pow(2, decimation_stages);
		}
		converter_rate =  sample_rate * decimation_ratio / RF32_MATH::UndersamplingFactor(st.SampleRate, max_rate);
		modulo = RF32_MATH::ResequencingModulo(st.SampleRate, max_rate, st.Samples, bcomplex);
	}
	else
	{
		decimation_ratio = (int)st.DecimationRatio;
		converter_rate =  st.SampleRate;
		sample_rate = converter_rate / decimation_ratio;
		modulo = RF32_MATH::ResequencingModulo(st.SampleRate/st.DecimationRatio, max_rate, st.Samples, bcomplex);
	}

	
	if (!RF32HW->IsDIGHSB())
	{
		// clear readback parameters (HB only)
		RF32DSPPM->WriteProperty(UTL_DSP_PR_READ_SETUP, dig_pins, UTL_DSP_READ_SETUP_STRUCT(UTL_DSP_READ_SETUP_TASK, 1, 0.0, 0.0, 1, modulo));
                stgcore::Licensing::InstanceContext ctx { stgcore::Licensing::InstanceContext::Mode::PerSession };

		// check ADC license	
		if (converter_rate > 250000000 && num_channels > 4 && RF32_HBF400_License < 2)
		{
                        if (!UTLRuntimeSupport::TestAndCheckoutLicense("HBF400", 2)) {
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Two 400Mhz ADC license instances are required to use 400Mhz in more than four channels", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
                                    return;
                        }
                        else {
                            RF32_HBF400_License = 2;     
                        }
		}
		else if (converter_rate > 250000000 && num_channels <= 4 && RF32_HBF400_License < 1)
		{
                        if ( !UTLRuntimeSupport::TestAndCheckoutLicense("HBF400", 1)) {
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "No license found for 400MHz ADC", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
                                    return;
                        }
                        else {
                            RF32_HBF400_License = 1;     
                        }                      
		}
	
	}
	

	// loop pins and create waveforms
	FloatM filter_frequency = st.FilterFrequency;
	StringM1D waves(num_pins);
	for (unsigned short pin_index = 0; pin_index < num_pins; pin_index++)
	{
		// look for waveform, if not found, create one
		StringS wave = "__RF32_" + dig_pins[pin_index].GetName();
		UTL_DSP_ARBITRARY_WAVEFORM *waveform = new UTL_DSP_ARBITRARY_WAVEFORM(wave, dig_pins[pin_index], bcomplex ? UTL_COMPLEX : UTL_REAL);
		RF32WM->Add(waveform);

		// set waveform parameters
		waveform->SetSampleRate(RF32HW->IsDIGHSB() && sample_rate > max_rate ? converter_rate : sample_rate);
		waveform->SetPoints(st.Samples);
		waveform->SetUTPAverages(st.AverageMode == RF_AVERAGE_UTP ? st.Averages : UnsignedM(1));
		waveform->SetLoopCount(st.Loops);
		waveform->SetRange(1.0);
		filter_frequency = st.FilterFrequency;
		waveform->SetFilterFrequency(st.FilterFrequency);
		if (RF32HW->IsDIGHSB())
  		waveform->SetFilter(st.FilterFrequency > 40e6 ? DSP_FILTER_BYPASS : DSP_FILTER_LOW_PASS);
		else
		{
			waveform->SetFilter(st.FilterType == DSP_FILTER_LOW_PASS ? DSP_FILTER_BYPASS : (DSP_FILTER_TYPE)st.FilterType);
			filter_frequency = (st.FilterType == DSP_FILTER_BANDPASS ? st.FilterFrequency : FloatM(1e9));
		}
		waveform->SetDecimationRatio(!st.LowSampling && st.DecimationRatio != UTL_VOID ? st.DecimationRatio : UTL_VOID);
    waveform->SetRedundantButAverages(false);
		waveform->SetSelection(0, 0);

		// select waveform
		RF32WM->Select(waveform, dig_pins[pin_index]);

		// save waveform name
		waves.SetValue(pin_index, wave);
	}

	// send selected waveform names to the physical driver
	RF32DSPPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, dig_pins, waves);

	// set precision
	bool low_precision = (st.Precision == RF_LOW_PRECISION || st.Precision == UTL_VOID);
	if (st.Precision == UTL_VOID && st.AverageMode == RF_AVERAGE_UTP && st.Averages > 1)
		low_precision = false;
	RF32DSPPM->WriteProperty(UTL_DSP_PR_LOW_PRECISION_MODE, dig_pins, BoolM1D(num_pins, low_precision));

	// set under sampling
	RF32DSPPM->WriteProperty(UTL_DSP_PR_LOW_SAMPLING_MODE, dig_pins, BoolM1D(num_pins, BoolM(st.LowSampling)));

	// set down conversion
	FloatM if_frequency = (bcomplex ? (st.FrequencyType == RF_IF_FREQUENCY ? st.Frequency : st.Carrier - st.Frequency) : FloatM(0.0));
	FloatM lo_frequency = (bcomplex ? (st.FrequencyType == RF_LO_FREQUENCY ? st.Frequency : st.Carrier - st.Frequency) : FloatM(0.0));
	RF32DSPPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, dig_pins, UTL_DSP_DOWNCONVERSION_STRUCT(bcomplex ? UTL_DSP_DOWNCONVERSION_ENABLE_TASK : UTL_DSP_DOWNCONVERSION_DISABLE_TASK,
													 FloatM1D(num_pins, st.Carrier), FloatM1D(num_pins, if_frequency)));

	// set UTP sync mode
	RF32DSPPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, dig_pins, BoolM1D(num_pins, BoolM(st.UTPSync)));

	// set DDC sync mode
	RF32DSPPM->WriteProperty(UTL_DSP_PR_SYNCHRONIZE_DDC, dig_pins, BoolM1D(num_pins, BoolM(bcomplex && st.SyncDDC)));

	// set internal trigger
	UTL_DSP_TRIGGER_CONNECT_TASK_ENUM task = (st.UseInternalTrigger && st.Loops > 1 ? UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK : UTL_DSP_TRIGGER_DISCONNECT_TASK);
	RF32DSPPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, dig_pins, UTL_DSP_TRIGGER_CONNECT_STRUCT(task, DSP_TRIGGER_START, DSP_TRIGGER_RISING, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));

	// set sample rate on hardware (required for performance reasons on HSB only)
	if (RF32HW->IsDIGHSB())
		RF32DSPPM->WriteProperty(UTL_DSP_PR_SAMPLE_RATE, dig_pins, FloatM1D(num_pins, converter_rate));

	// connect to coax
	BoolM1D system_coax = RF32SM->GetDIGSystemCoax();
	utl_IPinMLIter i_dig_pin;
	utl_IPinML idig_pins = UTL_GetInternalPinML(dig_pins);
	DSPConnectPathM1D connect_path(num_pins);
	utl_IRWEnumM1DIter i_connect_path(connect_path, i_dig_pin);
	utl_IRBoolM1DIter i_system_coax(system_coax, i_dig_pin);
	for (i_dig_pin = idig_pins.Begin(); !i_dig_pin.End(); i_dig_pin++)
		*i_connect_path = (*i_system_coax ? DSP_TO_COAX2 : DSP_TO_COAX1);
	constexpr UTL_DSP_CONNECT_TASK_ENUM conn_task = UTL_DSP_CONNECT_TASK;
	RF32DSPPM->WriteProperty(UTL_DSP_PR_CONNECT, dig_pins, UTL_DSP_CONNECT_STRUCT(conn_task, connect_path, DSPConnectModeS(DSP_MODE_SE), ConnectMethodS(CONNECT_REPLACE)));        

  // force converter
  if (st.ConverterSelection != DSP_CONVERTER_AUTO)
    RF32DSPPM->WriteProperty(UTL_DSP_PR_CONVERTER_SELECTION, dig_pins, DSPConverterSelectionM1D(num_pins, DSPConverterSelectionM(st.ConverterSelection)));
    
	// loop pins
	for (utl_IPinMLIter i_pin = pins.Begin(); !i_pin.End(); i_pin++)
	{
		// get pin info
		SITE site = (*i_pin).GetSite();
		RF_PORT port 	 = (RF_PORT)(*i_pin).GetBoardChannel();
		int		instance = (*i_pin).GetInstance();
		unsigned pinIndex = (*i_pin).GetPinIndex();

		// cache data
		RF32SampleRate			->SetCache(instance, sample_rate[site]);
		RF32Samples				->SetCache(instance, st.Samples);
		RF32ResolutionBandwidth	->SetCache(instance, sample_rate[site] / st.Samples);
		RF32DigFilterFrequency	->SetCache(instance, filter_frequency[site]);
		RF32Averages			->SetCache(instance, st.Averages);
		RF32AverageMode			->SetCache(instance, st.AverageMode);
		RF32Precision			->SetCache(instance, low_precision ? RF_LOW_PRECISION : RF_HIGH_PRECISION);
		RF32DownConversion		->SetCache(instance, bcomplex);
		RF32LowSampling			->SetCache(instance, st.LowSampling);
		RF32Carrier				->SetCache(instance, bcomplex ? (double)st.Carrier[site] : 0.0);
		RF32Loops				->SetCache(instance, st.Loops);
		RF32DigLOFrequency		->SetCache(instance, lo_frequency[site]);
		RF32DigIFFrequency		->SetCache(instance, if_frequency[site]);
		RF32ConverterRate		->SetCache(instance, converter_rate[site]);
		RF32DecimationRatio		->SetCache(instance, decimation_ratio[site]);
		RF32Bin					->SetCache(instance, bcomplex ? 0 : RF32_MATH::Bin(st.Samples, sample_rate[site], RF32IFFrequency->GetCache(instance), lo_frequency[site]));

	}

	// save local data
	m_averages = st.Averages;

  // copy structure for redundancy check
  m_st.Copy(st, dig_pins);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_ENVELOPE_POWER::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_ENVELOPE_POWER::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
	// debug
	if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_ENVELOPE_POWER::Write()");

	// get reference to struct
	const UTL_RF_ENVELOPE_POWER_STRUCT& st =(const UTL_RF_ENVELOPE_POWER_STRUCT&) value;

	// get digs pins
	PinML dig_pins = RF32SM->GetDIGPins();
	unsigned short num_pins = dig_pins.GetNumPins();

	// send to digitizer
	if (!RF32HW->IsDIGHSB())
	{
		RF32DSPPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_WINDOW, dig_pins, st.Window);
		RF32DSPPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_HOLD, dig_pins, st.Hold);
		RF32DSPPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_RATIO, dig_pins, st.Ratio);
		RF32DSPPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_SET, dig_pins, BoolM1D(num_pins, true));
		if (RF32DebugActive) 
   		  std::cout << "UTL_RF32_PR_ENVELOPE_POWER::Write() WINDOW:" << st.Window << " HOLD: " << st.Hold << " RATIO:" <<  st.Ratio << std::endl;			
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_FREQUENCY_DOMAIN_READ_DATA::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_FREQUENCY_DOMAIN_READ_DATA::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
  // debug
  if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_FREQUENCY_DOMAIN_READ_DATA::Write()");

  // get reference to struct
  const UTL_RF_FREQUENCY_DOMAIN_STRUCT& st =(const UTL_RF_FREQUENCY_DOMAIN_STRUCT&) value;

  // save frequency domain mode and data mode
  m_fft_type = st.Mode;
  m_data_mode = st.DataMode;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_GENERATOR_COMMAND::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_GENERATOR_COMMAND::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
  // debug
  if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_GENERATOR_COMMAND::Write()");

  // get reference to struct
  const UTL_RF_GENERATOR_COMMAND_STRUCT& st =(const UTL_RF_GENERATOR_COMMAND_STRUCT&) value;
  bool	firstResponse = true;
  StringM response;

  // loop pins
  utl_IPinMLIter i_pin;
  for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
  {
    // get pin info
	RF_PORT port 	 = (RF_PORT)(*i_pin).GetBoardChannel();

    // define generator # based on setup mode
    RF_GENERATOR generator = (st.External == RF_SOURCE_EXTERNAL) ? RF_GENERATOR_2 : (RF32SM->IsSource() ? RF32SM->GetGenerator(port, st.Tone) : RF_GENERATOR_5);

    RF32_GEN* pGen = RF32HW->GetGenerator(generator);
    
    if(pGen)
    {
    // send command
    if (st.Task == UTL_RF_GENERATOR_COMMAND_TASK)
	{
            pGen->SendCommand(string(st.Command));
        
	  if ( st.External == RF_SOURCE_EXTERNAL )
	  	return;				//	no need to repeat same value for each pin
	}

    else if (st.Task == UTL_RF_GENERATOR_RESPONSE_TASK)
	{
	  if ( st.External == RF_SOURCE_EXTERNAL )
	  {
		  if ( firstResponse )
		  {
		            response = pGen->ReadResponse().c_str();
			  firstResponse = false;
		  }
		  st.Response.SetValue((*i_pin).GetPinIndex(),  response);			//	same value for all pins and sites
	  }
	  else
	  {
		        st.Response.SetValue((*i_pin).GetPinIndex(), StringM(pGen->ReadResponse().c_str()));
	  }
	}
    } // end if pGen
  } // end for i_pin
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_IF_OUTPUT_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// connect/disconnect IF OUTPUT relay
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_IF_OUTPUT_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    RF32HW->EnableSBCClock();

  const UTL_RF_CONNECT_IF_OUTPUT_STRUCT& st =(const UTL_RF_CONNECT_IF_OUTPUT_STRUCT&) value;

  utl_IPinMLIter i_pin;
  for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
  {
    // get port #
	RF_PORT port 	 = (RF_PORT)(*i_pin).GetBoardChannel();
	int		instance = (*i_pin).GetInstance();

    // retrieve brick based on port #
    RF_BRICK    brickNum = RF32_BRICK_PORT(port);
    RF32_BRICK *brick = RF32HW->GetBrick(brickNum);
    if ( brick )
    {
      if (UTL_RF_CONNECT_TASK == st.Task)
      {
        brick->ConnectIFOutput(port);
        RF32IFOutput->SetCache(instance, CONNECT_ON);
		RF32IFOutputPath->outputSettings[ (port - 1) % 2 ] |= (int)MONITOR_CONN;

      }   
      else 
      {
        brick->DisconnectIFOutput(port);
        RF32IFOutput->SetCache(instance, CONNECT_OFF);
		RF32IFOutputPath->outputSettings[ (port - 1) % 2 ] &= ~(int)MONITOR_CONN;
      }
      RF32IFOutputPath->SetCache(instance, RF_IF_TO_ANALOG_MONITOR);
    }
  }

  RF32HW->DisableSBCClock();

}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_INITIALIZE::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// initializes the RF32 hardware
// 0 = RF_INITIALIZE_FULL
// 1 = RF_INITIALIZE_PARTIAL
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_INITIALIZE::Write(const int& value)
{
	// debug
	if (RF32DebugActive)
		RF32_DEBUG("UTL_RF32_PR_INITIALIZE::Write(%d)", value);

	// enable clock
	RF32HW->EnableSBCClock();

	// intialize hardware
	RF32HW->Initialize(!value);

	// disable clock
	RF32HW->DisableSBCClock();

	// hardware dump
	if (RF32DebugActive) RF32HW->Dump();

	//	reset invalid measure value
	for (int instance = 0 ; instance <= 32 ; instance++)
		RF32InvalidMeasureValue->SetCache(instance, UTL_FAIL_VALUE);

	// initialize cache
	if (!value)
		RF32DRV->InitializeEntirePropertyCache();

	// initialize HSB
	if (!value)
	{
		for (unsigned short dig = 1; dig <= 8; dig++)
			if (RF32HW->GetDIGResource(dig) > 0)
			{
				vector<int> resources;
				resources.push_back(-1);
				SITE next_site = SITE_1;
				for (SiteIter site = ActiveSites.Begin(); !site.End(); ++site)
				{
					if (*site > next_site)
						for (SITE deactivated_site = next_site; deactivated_site <= (SITE)((int)(*site) - 1); deactivated_site = (SITE)((int)deactivated_site + 1))
							resources.push_back(-1);
					resources.push_back(RF32HW->GetDIGResource(dig));
					if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "RES: DIG[%d]=%d\n", dig, RF32HW->GetDIGResource(dig));
					next_site = (SITE)((int)(*site) + 1);
				}
				PinM pin = UTL_AllocateDynamicPin("DIG_RESET", resources);
				DSP.Initialize(pin);
				UTL_DeallocDynamicPin(pin);
			}
		for (RF_GENERATOR generator = RF_GENERATOR_1; generator <= RF_GENERATOR_4; ++generator)
			for (RF_MODULATION_MODE modulation = RF_MODULATION_I; modulation <= RF_MODULATION_Q; ++modulation)
          if (RF32_CONFIG::GetAWGResource(generator, modulation) > 0)
				{
					vector<int> resources;
					resources.push_back(-1);
					SITE next_site = SITE_1;
					for (SiteIter site = ActiveSites.Begin(); !site.End(); ++site)
					{
						if (*site > next_site)
							for (SITE deactivated_site = next_site; deactivated_site <= (SITE)((int)(*site) - 1); deactivated_site = (SITE)((int)deactivated_site + 1))
								resources.push_back(-1);
						resources.push_back(RF32_CONFIG::GetAWGResource(generator, modulation));
						if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "RES: AWG[%d:%d]=%d\n", (int)generator, (int)modulation, RF32_CONFIG::GetAWGResource(generator, modulation));
						next_site = (SITE)((int)(*site) + 1);
					}
					PinM pin = UTL_AllocateDynamicPin("SWG_RESET", resources);
					DSP.Initialize(pin);
					UTL_DeallocDynamicPin(pin);
				}
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_MEASURE_LO_FREQUENCY::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stes the LO frequency
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_MEASURE_LO_FREQUENCY::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
	// get reference to struct
	const UTL_RF_MEASURE_LO_FREQUENCY_STRUCT& st =(const UTL_RF_MEASURE_LO_FREQUENCY_STRUCT&) value;

	utl_IPinMLIter i_pin;
	utl_IRFloatM1DIter	i_frequency	( st.Frequency, i_pin );
	utl_IRFloatM1DIter	i_offset	( st.Offset, 	i_pin );
	for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
	{
		// get pin info
		RF_PORT port 	 = (RF_PORT)(*i_pin).GetBoardChannel();
		int		instance = (*i_pin).GetInstance();

		RF32_LO_DATA	lo_data;
		// setup generator
		lo_data = RF32HW->SetupLOGenerator( *i_offset, *i_frequency );

		// cache it
		RF32IFFrequency	->SetCache(instance, lo_data.if_frequency);
		RF32LOFrequency	->SetCache(instance, lo_data.frequency);
		RF32LOOffset	->SetCache(instance, lo_data.offset);
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_MEASURE_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_MEASURE_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
	// debug
	if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_MEASURE_SETUP::Write()");

	// get reference to struct
	const UTL_RF_MEASURE_STRUCT& st =(const UTL_RF_MEASURE_STRUCT&) value;

	// save resolution bandwidth and frequency (scalar values)
	double band = st.ResolutionBandwidth.GetScalarValue();
	
	//spr 141942- measure frequency now has a validate method to check that the FloatM is scalar or contains
	//equal values for all sites, since RF32 only supports a single measure frequency at a time
	SiteIter si = ActiveSites.Begin();
	double frequency = st.Frequency[*si][0];

	// get measure setup based on resolution bandwidth
	RF32_MEASURE_DATA msr_data = RF32_DATA::GetMeasureData(band);

	// get number of pins
	unsigned short num_pins = pins.GetNumPins();

	// setup digitizer (if not log amp measure)
	if (RF32SM->UseDigitizer())
	{
		UTL_RF_DIG_MEASURE_TASK_ENUM task = (band == 0.0 ? UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK : UTL_RF_DIG_MEASURE_TASK);
		RF32DigMeasureSetup->Write(pins, UTL_RF_DIG_MEASURE_STRUCT(task, msr_data.samples, msr_data.sample_rate, UTL_VOID, DSP_FILTER_LOW_PASS, 1e9, st.Averages, st.AverageMode, UTL_VOID, 1, false, 
																															 msr_data.if_frequency, RF_IF_FREQUENCY, 0.0, false, false, true, DSP_CONVERTER_AUTO));
	}

	// setup measure
	RF32UserMeasureSetup->Write(pins, UTL_RF_USER_MEASURE_STRUCT (st.Task, st.Mode, st.Level, st.Frequency, UnsignedM1D(num_pins, UnsignedM(st.Harmonic)), FloatM1D(num_pins, msr_data.if_frequency), 
																																RF_FILTER_BAND_PASS, FloatM1D(num_pins, 1e6), FloatM1D(num_pins, 7e6), UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, st.SyncMode, 
																																RF_IF_PATH_AUTO, RF_RCV_PATH_UNKNOWN, true));
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_MEASURE_START::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_MEASURE_START::Write (const utl_IPinML& pins, const int& value) 
{
  // debug
  if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_MEASURE_START::Write()");

  // check measure type
  switch (m_task)
  {
    case UTL_RF_MEASURE_SETUP_TASK:            				StartScalar(pins);       break;
		case UTL_RF_USER_MEASURE_SETUP_TASK:            	StartScalar(pins);       break;
		case UTL_RF_HARMONICS_MEASURE_SETUP_TASK:         StartScalar(pins);       break;
    case UTL_RF_NOISE_TERMINATION_MEASURE_SETUP_TASK:	StartNoise(pins, true);  break;   
    case UTL_RF_NOISE_YFACTOR_MEASURE_SETUP_TASK:    	StartNoise(pins, false); break;
    case UTL_RF_VECTOR_1PORT_MEASURE_SETUP_TASK:      StartVector1Port(pins);  break;
    case UTL_RF_VECTOR_2PORT_MEASURE_SETUP_TASK:      StartVector2Port(pins);  break;
	case UTL_RF_SWEPT_1PORT_MEASURE_SETUP_TASK:      		StartSwept1Port(pins);   break;
	case UTL_RF_SWEPT_2PORT_MEASURE_SETUP_TASK:      		StartSwept2Port(pins);   break;
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_MODULATION::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// enables/disables modulation
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_MODULATION::Write(const utl_IPinML& pins, const BoolM1D& modulation)
{
  utl_IPinMLIter i_pin;
  utl_IRBoolM1DIter i_modulation(modulation, i_pin);
  for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
  {
    // get pin info
	RF_PORT port 	 = (RF_PORT)(*i_pin).GetBoardChannel();
	int		instance = (*i_pin).GetInstance();

    // setup modulation for each tone (if modulated)
    for (RF_TONE tone = RF_TONE_1 ; tone <= RF32SM->GetLastTone() ; ++tone)
	{
			if (RF32SM->IsModulated(tone))
			{
				RF32HW->GetGenerator(RF32SM->GetGenerator(port, tone))->SetModulation(*i_modulation);
			}
	}

	// cache it
	SetCache(instance, *i_modulation);
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_QUIET_MODE::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// enables/disables Quiet Mode
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_QUIET_MODE::Write(const BoolS& QuietMode)
{
	if (QuietMode)
	{
		RF32HW->DisableSBCClock();
	}
	else
	{
		RF32HW->EnableSBCClock();
	}

	// set cache
	this->SetCache(QuietMode);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_NOISE_MEASURE_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_NOISE_MEASURE_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
  // debug
  if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_NOISE_MEASURE_SETUP::Write()");

  // get reference to struct
  const UTL_RF_NOISE_MEASURE_STRUCT& st =(const UTL_RF_NOISE_MEASURE_STRUCT&) value;

  // calculate # loops (based on noise mode and # of averages)
  unsigned int loops = (st.Task == UTL_RF_NOISE_YFACTOR_MEASURE_SETUP_TASK ? 2 : 1) * st.Averages;

	// setup digitizer
  utl_IPinML dig_pins = UTL_GetInternalPinML(RF32SM->GetDIGPins());
	RF32DigMeasureSetup->Write(pins, UTL_RF_DIG_MEASURE_STRUCT(UTL_RF_DIG_MEASURE_TASK, RF32_NOISE_SAMPLES, RF32_NOISE_SAMPLE_RATE, UTL_VOID, DSP_FILTER_LOW_PASS, 21e6, st.Averages, RF_AVERAGE_POWER, 
																														 UTL_VOID, loops, true, UTL_VOID, UTL_VOID, UTL_VOID, false, false, true, DSP_CONVERTER_AUTO));

	// setup source noise
	if (st.Task == UTL_RF_NOISE_YFACTOR_MEASURE_SETUP_TASK)
		RF32SourceNoiseSetup->Write(UTL_GetInternalPinML(st.SrcPins), st.SrcFrequency);

  // setup measure (do not apply scalar measure cal factors)
	unsigned short num_pins = pins.GetNumPins();
	RF32UserMeasureSetup->Write(pins, UTL_RF_USER_MEASURE_STRUCT (st.Task, RF_SCALAR, FloatM1D(num_pins, -200.0), st.Frequency, UnsignedM1D(num_pins, 1), FloatM1D(num_pins, RF32_NOISE_LO_OFFSET), 
															RF_FILTER_LOW_PASS, FloatM1D(num_pins, 25e6), FloatM1D(num_pins, 7e6), UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, RF_IF_PATH_AUTO, 
															RF_RCV_PATH_0DB_GAIN_GAIN_GAIN, false));

  // loop all pins
  utl_IPinMLIter i_pin, i_srcpin, i_dig_pin;
	utl_IPinML src_pins = UTL_GetInternalPinML(st.SrcPins);
  utl_IRFloatM1DIter i_frequency(st.Frequency, i_pin);
  utl_IRFloatM1DIter i_src_frequency(st.SrcFrequency, i_pin);
  utl_IRFloatM1DIter i_dut_gain;
  if (!(st.DUTGain == UTL_VOID))
  {
    i_dut_gain.Install(i_pin);
    i_dut_gain.Install(st.DUTGain);
  }
  for (i_pin = pins.Begin(), i_dig_pin = dig_pins.Begin(), i_srcpin = src_pins.Begin() ; !i_pin.End(); i_pin++, i_srcpin++, i_dig_pin++)
  {
    // get pin info
    SITE site = (*i_pin).GetSite();
	RF_PORT port 	 = (RF_PORT)(*i_pin).GetBoardChannel();
	RF_PORT src_port 	 = (RF_PORT)(*i_srcpin).GetBoardChannel();
	int		instance 	 = (*i_pin).GetInstance();
	int		src_instance = (*i_srcpin).GetInstance();

    // cache data
    RF32DUTGain->SetCache(instance, st.DUTGain == UTL_VOID ? RF32_NO_FLOAT : *i_dut_gain);
		RF32NoiseSourceFrequency->SetCache(instance, *i_src_frequency);

    // add measure and source frequency to focus frequency file
    UTLFocusFrequencySupport::AddFocusFreqData("RF_SETUP_NOISE", port, *i_frequency);
    if (*i_src_frequency != *i_frequency)
			UTLFocusFrequencySupport::AddFocusFreqData("RF_SETUP_NOISE", port, *i_src_frequency);
  }

  // store local data
  m_pins = st.SrcPins;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_NOISE_SOURCE::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// turns noise source on and off
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_NOISE_SOURCE::Write(const utl_IPinML& pins, const RFNoiseSourceM1D& noise)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_NOISE_SOURCE::Write()");

  // enable clocks
  RF32HW->EnableSBCClock();

  // loop pins
  utl_IPinMLIter i_pin;
	utl_IREnumM1DIter i_noise(noise, i_pin);
  for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
  {
    // get pin info
	RF_PORT port 	 = (RF_PORT)(*i_pin).GetBoardChannel();
	int		instance = (*i_pin).GetInstance();

		// setup source input path for noise
		RF32HW->GetPortModule(port)->SetSrcIn(RF_PORT_SRC_MODE_ISOLATED, 31.75, RF_PORT_SRC_NOISE);   
    RF32HW->GetPortModule(port)->SetSrcNoise(*i_noise == RF_NOISE_ON);

		// noise source on
		if (*i_noise == RF_NOISE_ON) 
		{
			// get dsa calfactor (if not nominal)
			double dsa = 0.0;
			if (!(RF32NominalCalFactor->GetCache() & RF_NOISE_SRC))
			{
			double frequency = RF32SourceNoiseSetup->GetCache(instance);
				double* factors = RF32ReadCalFactors->Get(RF32_NOISE_SOURCE, port, 0, 0, 0, 0, 0, 0, 0, frequency, false);
				if (factors)
				{
					dsa = factors[1];
					if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "CALFACTOR NOISE SRC(%d,%f)=%f\n", port, frequency, dsa);
				}
			}

			// setup port module
			RF32HW->GetPortModule(port)->SetSrcOut(RF32_PORT_MOD_PORT_PORT(port), dsa);   
		}

		// noise source off
		else
			RF32HW->GetPortModule(port)->ResetPort(RF32_PORT_MOD_PORT_PORT(port), false);

    // cache it
    SetCache(instance, *i_noise);
  }

	// disable clocks
  RF32HW->DisableSBCClock();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_PREPARE::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_PREPARE::Write(const int& value)
{
	using namespace LTXC::RFSystem;
	// debug
	if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_PREPARE::Write()");

    // Bail out in a mixed brick system with Raven if the setup is not applicable
    if (!RF32SM->IsHWTypeValid(RF32DRV->HWTypeRF32))
        return;

    // overlay callback mechanism to get insertion loss
    static OverlayInsertionLossLookup *insertionLookup(OverlayInsertionLossLookup::getLookup(RF32DRV->HWTypeRF32));

	// for HB only
	if (!RF32HW->IsDIGHSB() && !(RF32NominalCalFactor->GetCache() & RF_NOMINAL_CAL_FACTOR_ALL_MSR) &&
			(RF32MeasureStart->m_task == UTL_RF_USER_MEASURE_SETUP_TASK || RF32MeasureStart->m_task == UTL_RF_MEASURE_SETUP_TASK || RF32MeasureStart->m_task == UTL_RF_HARMONICS_MEASURE_SETUP_TASK))
	{
		// turn on SBC Clock
		RF32HW->EnableSBCClock();

		// loop setup pins
		UTL_RF_SETUP_PIN* p_pin = RF32SM->FirstPin();
		do 
		{
			// check for measure only
			if (p_pin->IsMeasure())
			{
				if (p_pin->IsMeasureExtended()) // overlay handles measure extended
					continue;

				// loop selected waveforms
				PinML setup_pins = p_pin->GetDIGPins();
				UTL_CONST_WAVEFORM_ITERATOR i_waveform;
				UTL_WAVEFORM *waveform = RF32WM->GetFirstSelectedWaveform(i_waveform);
				bool selected = false;
				while (waveform)
				{
					PinML wave_pins = waveform->GetSelectedPins();
					if (waveform->GetSelectedPins() == setup_pins)
					{
						selected = true;
						break;
					}
					waveform = RF32WM->GetNextSelectedWaveform(i_waveform);
				}

				// if selected waveform
				if (selected)
				{
				// loop pins
				utl_IPinML pins = UTL_GetInternalPinML(p_pin->GetPins());
				utl_IPinML dig_pins = UTL_GetInternalPinML(p_pin->GetDIGPins());
				int num_dig_pins = dig_pins.GetNumPins();
				utl_IPinMLIter i_pin, i_dig_pin;
				RF32TimeDomainRead->_fir_filter.Resize(num_dig_pins, RF32_FILTER_SAMPLES);
				for (i_pin = pins.Begin(), i_dig_pin = dig_pins.Begin(); !i_pin.End(); i_pin++, i_dig_pin++)
				{
					// pin info
					SITE site = (*i_pin).GetSite();
					RF_PORT port 	 = (RF_PORT)(*i_pin).GetBoardChannel();
					int		instance = (*i_pin).GetInstance();
					unsigned short pin_index = (*i_pin).GetPinIndex();
					RF_MODULE module = RF32_PORT_MOD_PORT(port);
					RF_BRICK brick = RF32_BRICK_PORT(port);
					if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "PORT=%d\n", port);

					// rf hardware settings
					RF_FILTER_TYPE filter_type = RF32FilterType->GetCache(instance);
					double filter_frequency = RF32FilterFrequency->GetCache(instance);
					double diplexer_frequency = RF32DiplexerFrequency->GetCache(instance);
					RF_PORT_DIPLEXER diplexer = RF32_CONFIG::GetRcvDiplexer(diplexer_frequency);
						RF_PORT_FILTER filter = RF32_CONFIG::GetRcvFilter(filter_type, filter_frequency);
					int amp = (RF32UserMeasureSetup->m_if_path == RF_IF_PATH_AUTO ? ((diplexer_frequency > 50e6) && (filter_frequency > 50e6) ? 1 : 0) : (RF32UserMeasureSetup->m_if_path == RF_IF_PATH_THRU ? 0 : 1));
					double if_frequency = RF32IFFrequency->GetCache(instance);
					double frequency = RF32MeasureFrequency->GetCache(instance);
					unsigned short harmonic = RF32Harmonic->GetCache(instance);
					double msr_frequency = frequency * harmonic;
					RF_PORT_DISCRIMINATOR discriminator = RF_PORT_DISCRIMINATOR_BYPASS;
					if (harmonic > 1)
						discriminator = (frequency <= 1.35e9 ? RF_PORT_DISCRIMINATOR_1_6GHZ : RF_PORT_DISCRIMINATOR_3_2GHZ);
					else if (frequency > 1.82e9)
						discriminator = (frequency <= 3.42e9 ? RF_PORT_DISCRIMINATOR_1_6GHZ : RF_PORT_DISCRIMINATOR_3_2GHZ);
					RF_PERFORMANCE performance = RF32MeasurePerformance->GetCache();
					if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "RF: IF=%fMHz FLT=%fMHz DPL=%fMHz AMP=%d\n", if_frequency/1e6, filter_frequency/1e6, diplexer_frequency/1e6, amp);

					// digitizer hardware settings
            int dig = RF32HW->GetDIGIndexR(i_dig_pin->GetResource())-1;
					double dig_filter_frequency = RF32DigFilterFrequency->GetCache(instance);
					int dig_filter = (dig_filter_frequency == 150e6 ? 1 : (dig_filter_frequency == 300e6 ? 2 : 0));
					bool dig_hi_adc = RF32ConverterRate->GetCache(instance) > 250e6;
					if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "DIG: IDX=%d FLT=%fMHz ADC=%s\n", dig, dig_filter_frequency/1e6, dig_hi_adc ? "YES" : "NO");

					// setup RF hardware (user measure only)
					if (RF32MeasureStart->m_task == UTL_RF_USER_MEASURE_SETUP_TASK)
					{
						// calfactors
						double if_gain = 0.0, if_response = 0.0, if_dsa_gain = 0.0;

						// retrive calibration factors
					double level = RF32MeasureLevel->GetCache(instance) + (RF32MeasureMode->GetCache(instance) == RF_SCALAR ? RF32MeasureLevelOffset->GetCache(instance) : 0.0);
						RF_RCV_PATH path = (dig_filter ? RF32ReceivePathFilter->GetCache(instance) : RF32ReceivePathNoFilter->GetCache(instance));
						double* rf = RF32ReadCalFactors->Get(RF32_SCALAR_MEASURE_RF_PATH_GAIN, port, path, discriminator, 0, 0, 0, 0, 0, msr_frequency);
						double* path_delta = RF32ReadCalFactors->Get(RF32_SCALAR_MEASURE_IF_PATH_DELTA_GAIN, module, brick, diplexer, 0, filter, 0, 0, 0, 0.0);
						double* dig_delta = RF32ReadCalFactors->Get(RF32_SCALAR_MEASURE_IF_DIGITIZER_DELTA_GAIN, module, brick, amp, dig, 0, 0, 0, 0, 0.0);
						double* freq_delta = RF32ReadCalFactors->Get(RF32_SCALAR_MEASURE_IF_FREQUENCY_DELTA_GAIN, module, brick, diplexer, filter, amp, dig, dig_filter, 0, if_frequency);

						// check for valid calfactors
						if (rf && freq_delta && path_delta && dig_delta)
						{
							// debug
							if (RF32DebugActive) 
							{
								RF32_DEBUG(RF_DEBUG_INFO, "CALFACTOR: RF PATH %11.6f [%d:%d:%d-%f]\n", rf[0], port, path, discriminator, msr_frequency);
								RF32_DEBUG(RF_DEBUG_INFO, "CALFACTOR: IF PATH %11.6f [%d:%d:%d:%d:%d]\n", path_delta[0], module, brick, diplexer, 0, filter);
								RF32_DEBUG(RF_DEBUG_INFO, "CALFACTOR: IF DIG  %11.6f [%d:%d:%d:%d]\n", dig_delta[dig_hi_adc ? 1 : 0], module, brick, amp, dig);
								RF32_DEBUG(RF_DEBUG_INFO, "CALFACTOR: IF FREQ %11.6f [%d:%d:%d:%d:%d:%d:%d-%f]\n", freq_delta[dig_hi_adc ? 1 : 0], module, brick, diplexer, filter, amp, dig, dig_filter,
													 if_frequency);
							}

							// overlay gain (like HMM)
							double insertion_loss(0.0);
							if (insertionLookup != 0)
							{
								insertion_loss = insertionLookup->getInsertionLoss(i_pin->GetResource(), msr_frequency);
							}

	// IF response and DSA gains
	double rf_gain = rf[0] + insertion_loss;
	if_response = freq_delta[dig_hi_adc ? 1 : 0];
	double if_dsa_gain_cache = (performance == RF_PERFORMANCE_HIGH_LINEARITY ? 4.0 : 9.0) - (level + rf_gain);
	if (performance == RF_PERFORMANCE_ENHANCED_SNR)
	  if_dsa_gain = if_dsa_gain_cache - dig_delta[dig_hi_adc ? 1 : 0] - (filter == RF_PORT_FILTER_BP_1MHZ ? 0.0 : if_response);
	else
	  if_dsa_gain = if_dsa_gain_cache - path_delta[0] - (filter == RF_PORT_FILTER_BP_1MHZ ? 0.0 : if_response);
	if_dsa_gain = (if_dsa_gain > -1.0 ? -1.0 : (if_dsa_gain < -31.75 ? -31.75 : if_dsa_gain));
	if (performance == RF_PERFORMANCE_ENHANCED_SNR)
	{
	  int code = 0;
	  for (code = 0 ; code < 127 ; code++)
	  {
	    path_delta = RF32ReadCalFactors->Get(RF32_SCALAR_MEASURE_IF_PATH_DELTA_GAIN, module, brick, diplexer, code, filter, 0, 0, 0, 0.0);
	    if (path_delta[0] < if_dsa_gain)
	      break;
	  }
       if_dsa_gain = -((double)code /4.0);
      
	}
	RF_DSA dsa = (RF_DSA)((unsigned short)(-if_dsa_gain * 4.0));

	// path delta calfactor
	path_delta = RF32ReadCalFactors->Get(RF32_SCALAR_MEASURE_IF_PATH_DELTA_GAIN, module, brick, diplexer, dsa, filter, 0, 0, 0, 0.0);
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "CF=%02d %2X:%2X:%2X:%2X:%2X\n", RF32_SCALAR_MEASURE_IF_PATH_DELTA_GAIN, module, brick, diplexer, dsa, filter);

	// IF gain
	if_gain = path_delta[0]+dig_delta[dig_hi_adc ? 1 : 0];
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "IF:%10.6f IFFR:%10.6f IFDSA:%10.6f\n", if_gain, if_response, if_dsa_gain);

							// setup RF hardware (user measure only)
							if (RF32MeasureStart->m_task == UTL_RF_USER_MEASURE_SETUP_TASK)
							{
								RF32_MSR_FACTORS factors = RF32_DATA::GetMeasureFactors(path);
								RF32HW->GetPortModule(port)->SetRcvIn(RF32_PORT_MOD_PORT_PORT(port), factors.mode, factors.dsa_in, factors.port_gain);
								RF32HW->GetPortModule(port)->SetRcvRFGain1(factors.gain1);
								RF32HW->GetPortModule(port)->SetRcvRFGain2(factors.gain2);
						RF32ReceivePath->SetCache(instance, path);
						RF32RFGain->SetCache(instance, rf_gain);
						RF32IFDSAGain->SetCache(instance, if_dsa_gain);
		    RF32RecvRXDSA->SetCache(instance, factors.dsa_in);
							}
						}

					// setup rf hardware`
						RF32HW->GetPortModule(port)->SetRcvDSAIF(-if_dsa_gain);

						// cache cal factors
					RF32RFCalfactor->SetCache(instance, -(RF32RFGain->GetCache(instance) + if_gain));
					RF32IFGain->SetCache(instance, if_gain);
					RF32IFResponse->SetCache(instance, if_response);
					}

					// build FIR filter
						RF32TimeDomainRead->BuildFIRFilter(i_pin, dig+1, RF32FIRFilter->GetCache(instance) ? RF32SampleRate->GetCache(instance)*RF32DecimationRatio->GetCache(instance) : RF32SampleRate->GetCache(instance));
					}

					// disable (from previous run) and load new FIR filter
				RF32DSPPM->WriteProperty(UTL_DSP_PR_FIR_FILTER, p_pin->GetDIGPins(), BoolM1D(num_dig_pins, false));
					RF32DSPPM->WriteProperty(UTL_DSP_PR_FIR_FILTER_LOAD, p_pin->GetDIGPins(), RF32TimeDomainRead->_fir_filter);
			}
		}
		}
		while (p_pin = RF32SM->NextPin());

		// turn off SBC Clock
		RF32HW->DisableSBCClock();
	}

	// check for nominal calfactors
  if (!(RF32NominalCalFactor->GetCache() & RF_NOMINAL_CAL_FACTOR_ALL_SRC))
	{
		PinML allAwgPinML;

		//PinML currPin  = RF32SM->GetCurrentPin();		//	remember the current pin

#if 0
		cout << "\t (prep) SetupMode : " << RF32SM->GetSetupMode() << endl;
#endif

		PinML rfPinML;
		UTL_RF_SETUP_PIN* p_pin = RF32SM->FirstPin();

#if 0
		cout << "\t (prep) Curr Pin : " << currPin << endl;
		cout << "\t (prep) rf   Pin : " << rfPinML << endl;
#endif

		do 
		{
			// get pins
			rfPinML = p_pin->GetPins();

			bool  calSuccess = true;;

			FloatM1D           iCalGain  ;
			FloatM1D           iCalOffset;
			FloatM1D           qCalGain  ;
			FloatM1D           qCalOffset;

#if 0
			cout << "\t (prep) SetupMode : " << p_pin->GetSetupMode() << endl;
#endif

			// get internal version of the pin (and filter it by hardware type)
			utl_IPinML rfPins = UTL_GetInternalPinML(rfPinML);
			utl_IPinMLIter i_pin;
			for (i_pin = rfPins.Begin() ; !i_pin.End() ; i_pin++)
			{
				// get pin info
				RF_PORT port 	 = (RF_PORT)(*i_pin).GetBoardChannel();
				int		instance = (*i_pin).GetInstance();
				SITE    rfPinSite = (*i_pin).GetSite();

				// skip applying calfactors, if modulation is NOT enabled
				if (RF32Modulation->GetCache(instance) == false)
				{
					calSuccess = false;
					continue;
				}

				for ( RF_MODULATION_MODE modulationMode = RF_MODULATION_I; modulationMode <= RF_MODULATION_Q; ++modulationMode)
				{
					for (RF_TONE tone = RF_TONE_1; tone <= p_pin->GetLastTone(); ++tone)
					{
						PinML              awgPinML = p_pin->GetAWGPins(modulationMode, tone);
						int                numAwgPins = awgPinML.GetNumPins();

						// if no awg pins in the setup, skip to next tone and mode
						if ( 0 == numAwgPins )
						{
							continue;
						}

						iCalGain.Resize     (numAwgPins, UTL::SV_CONTENT_KEEP);
						iCalOffset.Resize   (numAwgPins, UTL::SV_CONTENT_KEEP);
						qCalGain.Resize     (numAwgPins, UTL::SV_CONTENT_KEEP);
						qCalOffset.Resize   (numAwgPins, UTL::SV_CONTENT_KEEP);

						utl_IPinML         awgPins  = UTL_GetInternalPinML(awgPinML);

						FloatM1D filterFrequency (awgPinML.GetNumPins());

						RF32DSPPM->GetProperty(UTL_DSP_PR_FILTER_FREQUENCY, awgPinML, filterFrequency);


						utl_IPinMLIter     pinItr;
						utl_IRFloatM1DIter i_filterFrequency(filterFrequency, pinItr);
						for (utl_IPinMLIter pinItr = awgPins.Begin(); !pinItr.End(); ++pinItr)
						{
							SITE            site         = (*pinItr).GetSite();
							unsigned        pinIndex     = (*pinItr).GetPinIndex();
							FloatS          sigFreq      = (tone == RF_TONE_1) ? RF32FrequencyTone1->GetCache(instance) : RF32FrequencyTone2->GetCache(instance);

							if ( rfPinSite == site )
							{
								RF_GENERATOR    generatorNum = p_pin->GetGenerator(port, tone);
								PinML           singlePinML  = awgPinML[pinIndex];

								// convert filter frequency to RF_AWG_FILTER_x
								RFAwgFilterS awghsbFilter;
								if ( (filterFrequency[site][pinIndex] <= 10e6) )	//&& (hwType == AWGHSBDriver->HWTypeSWGHSB) )
									awghsbFilter = RFAwgFilterS(RF_AWG_FILTER_1);
								else if ( filterFrequency[site][pinIndex] <= 50e6 )
									awghsbFilter = RFAwgFilterS(RF_AWG_FILTER_2);
								//else if ( (*i_filterFrequency <= 70e6) && (hwType != AWGHSBDriver->HWTypeSWGHSB) )
								//awghsbFilter = AWGHSB_FILTER_70MHZ;
								else if ( filterFrequency[site][pinIndex] <= 100e6)
									awghsbFilter = RFAwgFilterS(RF_AWG_FILTER_3);
								else
									awghsbFilter = RFAwgFilterS(RF_AWG_FILTER_4);

								// read the calfile and retrieve AWG modulation calfactors
								double* awgCalFactors = RF32ReadCalFactors->Get(RF32_AWG_MODULATION, RF32_BRICK_PORT(port), (int)generatorNum, (int)awghsbFilter, 0, 0, 0, 0, 0, (double)sigFreq);

								if (awgCalFactors && !using_sim)
								{
									if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "Retrieved awgCalfactor for port: %d, gen: %d, filter freq: %f, filter: %d, freq: %fMHz, Mod Mode: %d, tone: %d, site: %d, pinIndex: %d\n",
										   (int)port, (int)generatorNum, (double)filterFrequency[site][pinIndex], (int)awghsbFilter, (double)sigFreq/1e6, (int)modulationMode, (int)tone, (int)site, pinIndex);
									if ( RF_MODULATION_I == modulationMode )
									{
										iCalGain  [site][pinIndex] = awgCalFactors[0];
										iCalOffset[site][pinIndex] = awgCalFactors[2];
									}
									else if ( RF_MODULATION_Q == modulationMode )
									{
										qCalGain  [site][pinIndex] = awgCalFactors[1];
										qCalOffset[site][pinIndex] = awgCalFactors[3];
									}
								}
								else
									calSuccess = false;

							}		 //	      if ( rfPinSite == site )

						}	 // loop thru awghsbPins

					}	 // loop thru tone

				}	 // loop thru mode

			}

			// if calfactors are successfully read in, write them to AWG
			for ( RF_MODULATION_MODE modulationMode = RF_MODULATION_I; modulationMode <= RF_MODULATION_Q; ++modulationMode)
				for (RF_TONE tone = RF_TONE_1; tone <= p_pin->GetLastTone(); ++tone)
				{
					PinML              awgPinML   = p_pin->GetAWGPins(modulationMode, tone);
					if (awgPinML.GetNumPins())
					{
						// loop selected waveforms
						UTL_CONST_WAVEFORM_ITERATOR i_waveform;
						UTL_WAVEFORM *waveform = RF32WM->GetFirstSelectedWaveform(i_waveform);
						while (waveform)
						{
							PinML wave_pins = waveform->GetSelectedPins();
							if (waveform->GetSelectedPins() == awgPinML)
							{
								// set calibrated gain and offset 
								if (calSuccess)
								{
									// set analog gain
									RF32DSPPM->WriteProperty(UTL_DSP_PR_GAIN, awgPinML, UTL_DSP_GAIN_STRUCT(UTL_DSP_GAIN_ANALOG_TASK, ( RF_MODULATION_I == modulationMode ) ? iCalGain : qCalGain));

									// set offset mode
									RF32DSPPM->WriteProperty(UTL_DSP_PR_OFFSET_MODE, awgPinML, DSPOffsetModeM1D(awgPinML.GetNumPins(), DSPOffsetModeM(DSP_OFFSET_INTERNAL)));

									// set offset voltage
									RF32DSPPM->WriteProperty(UTL_DSP_PR_OFFSET, awgPinML, ( RF_MODULATION_I == modulationMode ) ? iCalOffset : qCalOffset);
								}

								// set nominal gain to 0.5 (SPR140824)
								else 
									RF32DSPPM->WriteProperty(UTL_DSP_PR_GAIN, awgPinML, UTL_DSP_GAIN_STRUCT(UTL_DSP_GAIN_ANALOG_TASK, FloatM1D(awgPinML.GetNumPins(), 0.5)));	
								break;
							}
							waveform = RF32WM->GetNextSelectedWaveform(i_waveform);
						}
					}
				}
		}	 // loop thru rfpinsn
		while (p_pin = RF32SM->NextPin());

#if 0
		cout << "\t (prep) SetupMode : " << p_pin->GetSetupMode() << endl;
#endif

		//RF32SM->SelectPin( (const PinML)currPin );		//	restore the current pin

#if 0
		cout << "\t (prep) SetupMode : " << p_pin->GetSetupMode() << endl << endl;
#endif

	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_READ_CALFACTORS::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_READ_CALFACTORS::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// get reference to struct
	const UTL_RF_READ_CALFACTOR_STRUCT& st = (const UTL_RF_READ_CALFACTOR_STRUCT&) value;    

	// save data
	switch (st.Task)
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
			break; 
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_READ_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_READ_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// get reference to struct
	const UTL_RF_READ_SETUP_STRUCT& st = (const UTL_RF_READ_SETUP_STRUCT&)value;
	if (RF32DebugActive) 
		RF32_DEBUG("UTL_RF32_PR_READ_SETUP::Write(DEC=%d, DDC=%f/%f FAC=%d MOD=%d)", (int)st.DecimationRatio, (double)st.Carrier, (double)st.Frequency, (int)st.UndersamplingFactor, 
							 (int)st.ResequenceModulo);

	// hummingbird only
	if (!RF32HW->IsDIGHSB())
	{
		// struct parameters
		BoolS read_ddc = (st.Carrier != 0.0 || st.Frequency != 0.0);
		UnsignedS read_dec = st.DecimationRatio;
		FloatS if_frequency(st.FrequencyType == RF_IF_FREQUENCY ? st.Frequency : st.Carrier-st.Frequency);
		FloatS lo_frequency(st.FrequencyType == RF_LO_FREQUENCY ? st.Frequency : st.Carrier-st.Frequency);

		// loop pins
    PinML dig_pins = RF32SM->GetDIGPins();
		utl_IPinML i_dig_pins = UTL_GetInternalPinML(dig_pins);
		utl_IPinMLIter i_pin, i_dig_pin;
		for (i_pin = pins.Begin(), i_dig_pin = i_dig_pins.Begin(); !i_pin.End(); i_pin++, i_dig_pin++)
		{
			int instance = (*i_pin).GetInstance();
			StringS wave("__RF32_" + RF32SM->GetDIGPins()[(*i_pin).GetPinIndex()].GetName());
			UTL_DSP_WAVEFORM* waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(RF32WM->FindWaveform(wave));
			unsigned long samples = waveform->GetPoints()[(*i_pin).GetSite()] / (read_dec * (read_ddc ? 2 : 1));
			double sample_rate = RF32ConverterRate->GetCache(instance) / RF32DecimationRatio->GetCache(instance) * st.UndersamplingFactor / (read_dec * (read_ddc ? 2 : 1));
			unsigned long bin = RF32_MATH::Bin(samples, sample_rate, RF32IFFrequency->GetCache(instance), lo_frequency);
			if (RF32DebugActive) 
				RF32_DEBUG(RF_DEBUG_INFO, "DDC=%c SAMPLES=%ld RATE=%f IF=%f LO=%f BIN=%ld\n", read_ddc ? 'T' : 'F', samples, sample_rate, RF32IFFrequency->GetCache(instance), 
									 (double)lo_frequency, bin);

			// build FIR filter
			RF32TimeDomainRead->BuildFIRFilter(i_pin, RF32HW->GetDIGIndexR(i_dig_pin->GetResource()), sample_rate);

			// cache 
			RF32DecimationRatioRead->SetCache(instance, read_dec);
			RF32DownConversionRead->SetCache(instance, read_ddc);
			RF32UndersamplingFactor->SetCache(instance, st.UndersamplingFactor);
			RF32Samples->SetCache(instance, samples);
			RF32SampleRate->SetCache(instance, sample_rate);
			RF32DigLOFrequency->SetCache(instance, lo_frequency);
			RF32DigIFFrequency->SetCache(instance, if_frequency);
			RF32Bin->SetCache(instance, bin);
		}

		// send to dsp driver
		UTL_DSP_READ_SETUP_STRUCT setup(UTL_DSP_READ_SETUP_TASK, read_dec, st.Carrier, if_frequency, st.UndersamplingFactor, st.ResequenceModulo);
		RF32DSPPM->WriteProperty(UTL_DSP_PR_READ_SETUP, dig_pins, setup);
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_RECV_RX_DSA_WRITE::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// sets the RX DSA value
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_RECV_RX_DSA_WRITE::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
	// get reference to struct
	const UTL_RF_RECV_RX_DSA_STRUCT& st =(const UTL_RF_RECV_RX_DSA_STRUCT&) value;

    // Validate the key
    if (st.Key != RF32_RXDSA_KEY)
    {
        // If key=0 check for license
        if (st.Key == 0)
        {
            if (RF32_QorvoDSA_License < 1)
            {
                stgcore::Licensing::InstanceContext ctx { stgcore::Licensing::InstanceContext::Mode::PerSession };
                if (!UTLRuntimeSupport::TestAndCheckoutLicense("QorvoDSA", 1))
                {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "No license found for Setting RxDSA", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
                    return;
                }
                else 
                {
                    RF32_QorvoDSA_License = 1;
                }
            }
        }
        // If key != 0 it's invalid
        else
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid key", UTL_VOID, NO_SITES, "Property", this->GetName(), "Key", IntS(st.Key), __FILE__, __LINE__);
            return;
        }
    }

    utl_IPinMLIter i_pin;
    utl_IRFloatM1DIter	i_dsa	( st.DSA, i_pin );
    // Ignore the key here, we took care of it in validate
    for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
    {
        // get pin info
        RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
        int instance = (*i_pin).GetInstance();
        
        // write it
        RF32HW->GetPortModule(port)->SetPortDSA(*i_dsa, RF32_PORT_MOD_PORT_PORT(port));
        
        // cache it
        RF32RecvRXDSA->SetCache(instance, *i_dsa);
    }
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_START::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_START::Write(const utl_IPinML& pins, const int& value)
{
    // debug
    if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_START::Write()");
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_SETUP::Write(const StringS& value)
{
	// Not going to use the passed in value, eventually might get rid of it.

    UTL_RF_SETUP* setup_tr = RF32SM->GetSetupToResolve();
    
    // Bail out in a mixed brick system with Raven if the setup is not applicable
    if (!setup_tr->IsHWTypeValid(RF32DRV->HWTypeRF32))
        return;

    StringS value_setup(setup_tr->GetSerialMapName());
    int lc = setup_tr->GetSerialMapSize();
    bool src, msr;
    bool ok = false;
    int lc2 = 0;
    m_extended = false; // default to false for a new setup

	// debug
    if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_SETUP::Write()");

    // Check for a valid Serial Map name
    if (value_setup == UTL_VOID)  // Old code without serial map
        {
        // Setup the correct map sizes.  Size of 1 for no serial map
        UTL_RF_SETUP_PIN* p_pin = RF32SM->GetSetupToResolve()->FirstPin();
        do
            {
            p_pin->AllocMaps(1);

            // loop through setup pins and mark measure extended if any pins are measure extended
            // overlay driver handles the case where some are measure extended and others are not
            if (!m_extended)
                m_extended = p_pin->IsMeasureExtended();
            }
        while (p_pin = RF32SM->GetSetupToResolve()->NextPin());
        

	// check for user reserved dsp (awg and dig) resources and mark them as unavailable for resolver

	ResolveReservedResources(src, msr);
        
	// mark port modules used for source and measure, rejecting multiple ports used per port module
	if (src || msr)
		ok = CheckPortModuleConstraint();
        
    // resolve generators and awgs

	if (src && ok)
            {
            // clear generator usage
            for (unsigned short i = 0 ; i < RF32_SOURCE_GENERATORS ; i++)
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
        
        // save resolved status
        RF32SM->SetResolved(ok);
        }

    else // New code with serial map
        {
        if (!value_setup.Valid())  // If it's not UTL_VOID it had better be valid
            {
            cout << "In UTL_RF32_PR_SETUP2::Write with invalid map = " << value_setup << endl;
            return;
            }
        
        SerMap smap = value_setup;
        SerMapIter smap_iter(smap);
        
      // Setup the correct map sizes
        UTL_RF_SETUP_PIN* p_pin = RF32SM->GetSetupToResolve()->FirstPin();
        do
            {
            p_pin->AllocMaps(lc);
            }
        while (p_pin = RF32SM->GetSetupToResolve()->NextPin());
        
        for (smap_iter.Begin(), lc2 = 0; !smap_iter.End(); smap_iter++, lc2++)
            {
            SerMapIter *sm_test_iter = UTLSerMapIterSupport::GetSerMapIterPtr();
            int lpc = UTLSerMapIterSupport::GetSerMapIterCurrentLoopIndex();
            if (lpc == -1) lpc = 1;
            int lpm = UTLSerMapIterSupport::GetSerMapIterMaxLoopIndex();
            const char *ln = UTLSerMapIterSupport::GetSerMapIterName();

            // Setup the correct maps
            UTL_RF_SETUP_PIN* p_pin = RF32SM->GetSetupToResolve()->FirstPin();
            do 
                {
                p_pin->SetMaps(lpc-1);  // Set the current map to the correctly indexed map (0 based)
                }
            while (p_pin = RF32SM->GetSetupToResolve()->NextPin());
            
            // check for user reserved dsp (awg and dig) resources and mark them as unavailable for resolver
            ResolveReservedResources(src, msr);
            
            // mark port modules used for source and measure, rejecting multiple ports used per port module
            if(src || msr)
				ok = CheckPortModuleConstraint();
            
            // resolve generators and awgs
            if (src && ok)
                {
                // clear generator usage
                for (unsigned short i = 0 ; i < RF32_SOURCE_GENERATORS ; i++)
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
        RF32SM->SetResolved(ok);
        }
        
//    ok = ResolveSource();
		
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SOURCE_NOISE_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// turns noise source on and off
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_SOURCE_NOISE_SETUP::Write(const utl_IPinML& pins, const FloatM1D& frequency)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_SOURCE_NOISE_SETUP::Write()");

	// enable clocks
  RF32HW->EnableSBCClock();

  // loop pins
  utl_IPinMLIter i_pin;
	utl_IRFloatM1DIter i_frequency(frequency, i_pin);
  for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
  {
    // get pin info
		RF_PORT port 	 = (RF_PORT)(*i_pin).GetBoardChannel();
		int		instance = (*i_pin).GetInstance();

		// cache data
		SetCache(instance, *i_frequency);
		RF32Connection->SetCache(instance, CONNECT_OFF);
		RF32NoiseSourceConnection->SetCache(instance, CONNECT_ON);

		// add frequency to focus frequency file
		UTLFocusFrequencySupport::AddFocusFreqData("RF_SETUP_NOISE", port, *i_frequency);
  }

	// set noise source off
	RF32NoiseSource->Write(pins, RFNoiseSourceM1D(pins.GetNumPins(), RF_NOISE_OFF));

	// disable clocks
  RF32HW->DisableSBCClock();

  // hardware dump
  if (RF32DebugActive) RF32HW->Dump();
}


// The following variables and table are also in the DCV RF32Base.cpp for applying levelresolution so if you change it here also change it there.
//static const float UsePALoFreq = 100.0e6; // hz
//static const int   UsePAPoints = 4;
//static const float UsePALevels[UsePAPoints] = { 4.0,    4.0,   1.0,   -5.0 }; //dBm
//static const float UsePAFreqs[UsePAPoints]  = { 100.e6, 1.0e9, 4.0e9, 6.0e9}; //hz

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SOURCE_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_SOURCE_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
	// debug
	if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_SOURCE_SETUP::Write()");

	// enable sbc clock
	RF32HW->EnableSBCClock();

	// get reference to struct
	const UTL_RF_SOURCE_STRUCT& st =(const UTL_RF_SOURCE_STRUCT&) value;

	// get # of tones
	unsigned short tones = RF32SM->GetTones();
	RF_TONE last_tone = RF32SM->GetLastTone();;

	// get split status
	bool split = RF32SM->IsSplit();

	// user S2P files (to be implemented)
	bool s2p_file = false;

	// check for forced path (dcv only)
	RF_SRC_PATH forced_path = (st.Task == UTL_RF_SOURCE_PATH_TASK ? (RF_SRC_PATH)st.Path : RF_SRC_PATH_UNKNOWN);

	// temporary storage for path mode
	bool split_locked[2] = {false, false};
	RF_SRC_PATH split_path[2] = {forced_path,forced_path};

	// temporary storage (per port)
    double papr_port_tone[RF32_PORTS][2];	
	double papr_brick_tone[RF32_BRICKS][2] = { { 0, 0 }, { 0, 0 } };
    double expected_level[32];      //pk pwr for ranging
    double expected_level_avg[32];  //avg power for pa comp
	double dut_gain[32];
	double user_offset[32];
	double s2p[32][2];
	for (RF_PORT port = RF_PORT_1 ; port <= RF_PORT_32 ; ++port)
	{
		expected_level[port-RF_PORT_1] = -200.0;
		dut_gain[port-RF_PORT_1] = 0.0;
		user_offset[port-RF_PORT_1] = 0.0;
		s2p[port-RF_PORT_1][0] = 0.0;
		s2p[port-RF_PORT_1][1] = 0.0;
		papr_port_tone[port-RF_PORT_1][0] = 0.0;
		papr_port_tone[port-RF_PORT_1][1] = 0.0;
	}
	
	std::vector<bool> isSiteActive(LoadedSites.GetNumSites()+1, false);

	// store max expected level for split mode (per brick)
	FloatS max_level = st.MaxLevel;
	double max_expected_level[2] = {-200.0, -200.0};
	// save the lowest frequency when dual tone (per brick)
	double lowest_frequency[2] = {0.0, 0.0};
	double highest_frequency[2] = {0.0, 0.0};
	double closest_frequency[2] = {0.0, 0.0};

	// check for nominal cal factors (DCV only)
	const RF_NOMINAL_CAL_FACTOR nominal = RF32NominalCalFactor->GetCache();

	// brick version (0=PM-20 1=PM-30)
	int version[2] = {0,0};

	// loop pins
	utl_IPinMLIter i_pin;
	utl_IRFloatM1DIter i_level1(st.Level1, i_pin);
	utl_IRFloatM1DIter i_frequency1(st.Frequency1, i_pin);
	utl_IRFloatM1DIter i_level2, i_frequency2;
	if (tones == 2)
	{
		i_level2.Install(i_pin);
		i_level2.Install(st.Level2);
		i_frequency2.Install(i_pin);
		i_frequency2.Install(st.Frequency2);
	}

	// debug info
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "NON SPLIT PIN LOOP\n");

	// port modules used
	bool module_used[RF32_SYSTEM_BRICKS][RF32_PORT_MODULES] = {{false, false, false, false},{false, false, false, false}};
	
	//used in MaxLevel mode to determine whether to use adjacent or non adjacent calfactor when determining ref port
	bool module_used_loadedSites[RF32_SYSTEM_BRICKS][RF32_PORT_MODULES] = {{false, false, false, false},{false, false, false, false}};

    // to set RF32SourceLevelRangeMin/Max later
    double minReachableLevel = RF32_SOURCE_MIN_LEVEL;
    double maxReachableLevel = RF32_SOURCE_MAX_LEVEL;

	// loop all pins
	for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
	{
		// get pin info
		SITE site = (*i_pin).GetSite();
		RF_PORT port 	 = (RF_PORT)(*i_pin).GetBoardChannel();
		int		instance = (*i_pin).GetInstance();
		RF_BRICK brick = RF32_BRICK_PORT(port);
		unsigned short i_brick = RF32_BRICK_PORT(port) - RF_BRICK_1;
		unsigned short i_module = RF32_PORT_MOD_PORT(port) - RF_MODULE_1;
		unsigned short i_port = port - RF_PORT_1;
        int const pgid = (*i_pin).GetPgid();
		// port modules used
		module_used[i_brick][i_module] = true;
        // site used
        isSiteActive[site] = true;  
		// get brick (port module) version
		version[i_brick] = (RF32HW->GetPortModule(port)->ReadVersion() >= "30" ? 1 : 0);

		//get s2p cal values
		RFUserCal* uCal = RF32SetUserCal->getUserCal();
		if (uCal) 
		{
			s2p_file = true;	
			s2p[port-RF_PORT_1][0] = uCal->GetReal(site, (*i_pin).GetPinIndex(), (double)*i_frequency1, RF_S21);
			s2p[port-RF_PORT_1][1] = uCal->GetImaginary(site, (*i_pin).GetPinIndex(), (double)*i_frequency1, RF_S21);
		}

		// calculate dut gain (based on S2P file)
		dut_gain[i_port] = (s2p_file ? 10.0 * log10(s2p[i_port][0] * s2p[i_port][0] + s2p[i_port][1] * s2p[i_port][1]) : (double)0.0);

		// get user offset
		user_offset[i_port] = RF32SourceLevelOffset->GetCache(instance);

		// calculate expected level
		expected_level[i_port] = 10.0 * log10(pow(10.0, *i_level1 / 10.0) + (tones == 2 ? pow(10.0, *i_level2 / 10.0) : 0.0)) - (user_offset[i_port] + dut_gain[i_port]);
        expected_level_avg[i_port] = expected_level[i_port] ;  
        
        //Check whether PaPR is used, and if so, apply it to expected peak level
        if (RF32Modulation->GetCache(instance) && !using_sim)  // modulation enabled
        {
            if(!RF32SM->IsModulated(RF_TONE_1) && !(RF32SM->IsMultiTone() && RF32SM->IsModulated(RF_TONE_2)))
                RF32Modulation->SetCache(instance, false);
            
            if (RF32SM->IsModulated(RF_TONE_1))  // tone1 in modulation mode
            {
                UTL_RF_WAVEFORM const *waveform(RF32RFWM->FindRFWaveform(pgid, RF_TONE_1));
                if (waveform)
                    papr_port_tone[i_port][RF_TONE_1] = waveform->GetPapr()[site];
                else
                    //if waveform not found, Prepare() not called yet, grab it from the cache instead
                    papr_port_tone[i_port][RF_TONE_1] = RF32SourcePAPRTone1->GetCache(instance);

                expected_level[i_port] += papr_port_tone[i_port][RF_TONE_1];
                
                //in split, check to make sure all PaPR values are the same (no unique values per site allowed)
                if (split && papr_port_tone[i_port][RF_TONE_1] != 0.0)
                {
                    //Check that in split mode user is passing in the same value for PAPR
                    if (papr_brick_tone[i_brick][RF_TONE_1] == 0.0)  //Hasn't been populated yet
                        papr_brick_tone[i_brick][RF_TONE_1] = papr_port_tone[i_port][RF_TONE_1];
                    else
                    {
                        //Perform the check
                        if (papr_brick_tone[i_brick][RF_TONE_1] != papr_port_tone[i_port][RF_TONE_1])
                        {
                            //Error
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Split Mode - Unique PAPR values are not allowed. Tone 1.", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
                            return;
                        }
                    }
                } //end if split
            } // end if IsModulated Tone1

            if (RF32SM->IsMultiTone() && RF32SM->IsModulated(RF_TONE_2))  // tone2 in modulation mode
            {
                UTL_RF_WAVEFORM const *waveform(RF32RFWM->FindRFWaveform(pgid, RF_TONE_2));
                if (waveform)
                    papr_port_tone[i_port][RF_TONE_2] = waveform->GetPapr()[site];
                else
                    //if waveform not found, Prepare() not called yet, grab it from the cache instead
                    papr_port_tone[i_port][RF_TONE_2] = RF32SourcePAPRTone2->GetCache(instance);
                    
                expected_level[i_port] += papr_port_tone[i_port][RF_TONE_2];
                    
                //in split, check to make sure all PaPR values are the same (no unique values per site allowed)
                if (split && papr_port_tone[i_port][RF_TONE_2] != 0.0)
                {
                    //Check that in split mode user is passing in the same value for PAPR
                    if (papr_brick_tone[i_brick][RF_TONE_2] == 0.0)  //Hasn't been populated yet
                        papr_brick_tone[i_brick][RF_TONE_2] = papr_port_tone[i_port][RF_TONE_2];
                    else
                    {
                        //Perform the check
                        if (papr_brick_tone[i_brick][RF_TONE_2] != papr_port_tone[i_port][RF_TONE_2])
                        {
                            //Error
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Split Mode - Unique PAPR values are not allowed. Tone 2.", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
                            return;
                        }
                    }
                 } //end if split
            } //end  if IsMultiTone()
        }  //end if Modulation->GetCatche
               
		// determine lowest frequency for path selection (in split mode the frequency of all ports in each brick are the same, so frequency from last port will be used)
		lowest_frequency[i_brick] = (tones == 1 ? *i_frequency1 : (*i_frequency1 < *i_frequency2 ? *i_frequency1 : *i_frequency2));
		highest_frequency[i_brick] = (tones == 1 ? *i_frequency1 : (*i_frequency1 >= *i_frequency2 ? *i_frequency1 : *i_frequency2));
		closest_frequency[i_brick] = highest_frequency[i_brick];
		if (tones == 2)
		{
			double lowest, highest;
			GetPortDSAInputCalFactor(port, RF_MODULE_1, lowest_frequency[i_brick], &lowest);
			GetPortDSAInputCalFactor(port, RF_MODULE_1, highest_frequency[i_brick], &highest);
			closest_frequency[i_brick] = (fabs(highest) <= fabs(lowest) ? highest_frequency[i_brick] : lowest_frequency[i_brick]);
		}

		// debug info
		if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "PORT=%d LEVEL=%f FREQ=%f OFFSET=%f GAIN=%f\n", port, expected_level[i_port], lowest_frequency[i_brick], user_offset[i_port], dut_gain[i_port]);

		// if not split mode we can determine the path and setup the hardware
		if (!split)
		{
			// determine path (if not forced or locked)
			RF_SRC_PATH path = forced_path;
			bool locked = (RF32PathMode->GetCache(instance) == RF_PATH_LOCKED);
			if (path == RF_SRC_PATH_UNKNOWN)
				if (locked)
					path = RF32SourcePath->GetCache(instance);
				else
					path = RF32_DATA::GetSourcePath(expected_level[i_port], lowest_frequency[i_brick], st.Performance == RF_PERFORMANCE_HIGH_LINEARITY, version[i_brick]);
			RF32_SRC_FACTORS factors = RF32_DATA::GetSourceFactors(path);
			RF32SourcePath->SetCache(instance, path);
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "PORT=%d PATH=%d\n", port, path);

			// set mux input and port output dsas to max attenuation
			if (!locked)
			{
				// set mux input dsa(s) to max attenuation
				RF_GENERATOR generator = RF32SM->GetGenerator(port, RF_TONE_1);
				RF_MODULE mux = (brick == RF32_BRICK_GEN(generator) ? RF32_MUX_GEN(generator) : RF32_OTHER_MUX(RF32_MUX_GEN(generator)));
				RF32HW->GetMuxModule(brick, mux)->SetInput(tones == 1 ? RF_MUX_INPUT_A : RF_MUX_2TONE);

				// set port output dsas to max attenuation
				RF32HW->GetPortModule(port)->SetPortDSA(31.75, RF32_PORT_MOD_PORT_PORT(port));
                RF32RecvRXDSA->SetCache(instance, 31.75);
			}

            double steperr_gen[4] = {0.0, 0.0, 0.0, 0.0};
            double steperr_dsa[4] = {0.0, 0.0, 0.0, 0.0};
			// calculate generator(s) level and set it
			double gen_level[2] = {-200.0, -200.0};
			for (RF_TONE tone = RF_TONE_1 ; tone <= last_tone ; ++tone)
			{
				// get generator
				RF_GENERATOR generator = RF32SM->GetGenerator(port, tone);

				double gain = GetSourceGain(port, generator, path, factors, closest_frequency[i_brick], RF_ADJACENT_PORT_MODULE_DISABLED);
				gen_level[tone - RF_TONE_1] = (tone == RF_TONE_1 ? *i_level1 : *i_level2) - gain - (user_offset[i_port] + dut_gain[i_port]);
				// adjust for papr to get the right power out of the port
				gen_level[tone - RF_TONE_1] += papr_port_tone[i_port][tone - RF_TONE_1];

                if (!RF32SM->IsModulated() && !locked)
                    steperr_gen[generator - 1] = GetGeneratorCalfactors(generator, (tone == RF_TONE_1 ? *i_frequency1 : *i_frequency2), gen_level[tone - RF_TONE_1], steperr_dsa[generator -1]);
				
				RF32HW->GetGenerator(generator)->SetFrequencyAndLevel((tone == RF_TONE_1 ? *i_frequency1 : *i_frequency2), gen_level[tone - RF_TONE_1] - steperr_gen[generator - 1]);
				if (!RF32SM->IsModulated())
					RF32HW->GetGenerator(generator)->SetModulation(false);
				RF32GenLevelTone1->SetCache(instance, gen_level[tone-RF_TONE_1]);
			}

			// setup hardware
 			if (!locked)
			{
				RF_GENERATOR generator = RF32SM->GetGenerator(port, RF_TONE_1);
				RF_MODULE mux = (brick == RF32_BRICK_GEN(generator) ? RF32_MUX_GEN(generator) : RF32_OTHER_MUX(RF32_MUX_GEN(generator)));
				RF32HW->GetMuxModule(brick, mux)->SetInput(tones == 1 ? RF_MUX_INPUT_A : RF_MUX_2TONE, steperr_dsa, factors.mux_dsa_in, port % 2 ? true : false );
				
				RF32HW->GetMuxModule(brick, mux)->SetOutput(31.75, false, RF_PORT_ALL, true);
				RF32HW->GetMuxModule(brick, mux)->ResetPort(RF_PORT_ALL);
				RF32HW->GetMuxModule(brick, RF32_OTHER_MUX(mux))->SetOutput(31.75, false, RF32_MUX_MOD_PORT_PORT(port), true);
				RF32HW->GetMuxModule(brick, RF32_OTHER_MUX(mux))->ResetPort(RF32_MUX_MOD_PORT_PORT(port));
				if (brick != RF32_BRICK_GEN(generator))
				{
					RF32HW->GetMuxModule(RF32_BRICK_GEN(generator), RF_MODULE_1)->Set(RF_MUX_OTHER_BRICK, 31.75, RF_PORT_ALL, 31.75, false, false);
					RF32HW->GetMuxModule(RF32_BRICK_GEN(generator), RF_MODULE_1)->ResetPort(RF_PORT_ALL);
				}
				if (tones == 2)
				{
					generator = RF32SM->GetGenerator(port, RF_TONE_2);
					if (brick != RF32_BRICK_GEN(generator))
					{
						RF32HW->GetMuxModule(RF32_BRICK_GEN(generator), RF_MODULE_1)->Set(RF_MUX_OTHER_BRICK, 31.75, RF_PORT_ALL, 31.75, false, false);
						RF32HW->GetMuxModule(RF32_BRICK_GEN(generator), RF_MODULE_1)->ResetPort(RF_PORT_ALL);
					}
					RF32HW->GetMuxModule(brick, RF_MODULE_2)->Set(RF_MUX_OTHER_MUX, 31.75, RF_PORT_ALL, 31.75, false, false);
					RF32HW->GetMuxModule(brick, RF_MODULE_2)->ResetPort(RF_PORT_ALL);
				}

                // This function call was brought in from U4.4.X while merging
                // split mode changes from SPR161283.  SetupSourceCommonPath()
                // is present in U4.4.X but is not in U1709.  We (Henry and
                // Joao) believe that it was some sort of temporary function
                // and is not necessary here, since U1709 works fine without
                // it, and it was not part of the SPR161283 change.  However,
                // if anything blows up with regard to port paths, this is
                // a good place to look, and it's possible that we need to
                // bring in the function after all.

				// SetupSourceCommonPath (port, tone, generator, factors, gen_level[i_tone], frequency, locked);

                SetupSourcePortPath (port, factors, closest_frequency[i_brick], locked);
			}
		}
		// if split mode, check path mode and path
		else
		{
			// determine path mode (per brick)
			split_locked[i_brick] = (RF32PathMode->GetCache(instance) == RF_PATH_LOCKED);
			if (split_locked[i_brick])
				split_path[i_brick] = RF32SourcePath->GetCache(instance);
		}

		// cache values
		RF32FrequencyTone1->SetCache(instance, *i_frequency1);
		RF32LevelTone1->SetCache(instance, *i_level1);
		RF32FrequencyTone2->SetCache(instance, (tones == 2 ? *i_frequency2 : 0.0));
		RF32LevelTone2->SetCache(instance, (tones == 2 ? *i_level2 : -200.0));
		RF32Connection->SetCache(instance, CONNECT_ON);
		RF32NoiseSourceConnection->SetCache(instance, CONNECT_OFF);
		RF32NoiseSource->SetCache(instance, RF_NOISE_OFF);
        RF32SourceLevelRangeMin->SetCache(instance, minReachableLevel);
        RF32SourceLevelRangeMax->SetCache(instance, maxReachableLevel);
              
		// send to focus frequency file
		UTLFocusFrequencySupport::AddFocusFreqData("RF_SETUP_SOURCE", port, *i_frequency1, *i_level1);
		if (tones == 2)
			UTLFocusFrequencySupport::AddFocusFreqData("RF_SETUP_SOURCE", port, *i_frequency2, *i_level2);

		// define max expected level per brick (if split mode)
		if (split && expected_level[port-RF_PORT_1] > max_expected_level[RF32_BRICK_PORT(port)-RF_BRICK_1])
			max_expected_level[RF32_BRICK_PORT(port)-RF_BRICK_1] = (max_level == UTL_VOID ? expected_level[port-RF_PORT_1] : (double)max_level + papr_port_tone[i_port][RF_TONE_1] + papr_port_tone[i_port][RF_TONE_2]);
	}

	// cache non pin based properties
	RF32SourcePerformance->SetCache(st.Performance);

	// complete split setup
	if (split)
	{

		// determine path and get source path factors (per brick)
		RF_BRICK first_brick = (max_expected_level[0] != -200.0 ? RF_BRICK_1 : RF_BRICK_2);
		RF_BRICK last_brick = (max_expected_level[1] != -200.0 ? RF_BRICK_2 : RF_BRICK_1);

		// debug info
		if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "SPLIT BRICK LOOP (PATH)\n");

		RF32_SRC_FACTORS factors[2];
		for (RF_BRICK brick = first_brick ; brick <= last_brick ; ++brick)
		{
			// determine path (if not forced) and get its factors
			unsigned short i_brick = brick - RF_BRICK_1;

			if (split_path[i_brick] == RF_SRC_PATH_UNKNOWN)
				split_path[i_brick] = RF32_DATA::GetSourcePath(max_expected_level[i_brick], lowest_frequency[i_brick], st.Performance == RF_PERFORMANCE_HIGH_LINEARITY, version[i_brick]);
			factors[i_brick] = RF32_DATA::GetSourceFactors(split_path[i_brick]);
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "BRICK=%d PATH=%d\n", brick, split_path[i_brick]);
		}

		// for each port
		if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "SPLIT PIN/TONE LOOP (GAIN AND REFERENCE)\n");
		// get generator per brick/tone
		RF_GENERATOR gen[2][2] = {{RF_GENERATOR_NONE,RF_GENERATOR_NONE},{RF_GENERATOR_NONE,RF_GENERATOR_NONE}};
		for (utl_IPinMLIter i_pin = pins.Begin(); !i_pin.End(); i_pin++)
		{
			RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
			unsigned short i_brick = RF32_BRICK_PORT(port) - RF_BRICK_1;
			for (RF_TONE tone = RF_TONE_1 ; tone <= RF32SM->GetLastTone() ; ++tone)
			{
				RF_GENERATOR generator = RF32SM->GetGenerator(port, tone);
				if (generator != RF_GENERATOR_NONE)
					gen[i_brick][tone - RF_TONE_1] = generator;
			}
		}

		// get total path gain for each port, determine minimum gain and reference port
		double gain[32][2];
		for (RF_PORT port = RF_PORT_1 ; port <= RF_PORT_32 ; ++port)
		{
			gain[port-RF_PORT_1][0] = 0.0;
			gain[port-RF_PORT_1][1] = 0.0;
		}
		double min_gain[2] = {200.0, 200.0};
		double frequency[2][2] = { { 0.0, 0.0}, { 0.0, 0.0}};
		double level[32][2];
		double gen_level[2][2] = { { -200.0, -200.0}, { -200.0, -200.0}};
		RF_PORT reference_port[2] = { RF_PORT_NONE, RF_PORT_NONE};
        int reference_instance[2];
		RF_TONE reference_tone[2] = { RF_TONE_1, RF_TONE_1};
		
		
		//Loaded Sites used here to make sure MaxLevel always picks the same reference port, active or not
		{
            SitesContext loaded(LOADED_SITES_TYPE);
            utl_IPinMLIter i_pin;
            utl_IRFloatM1DIter i_level1(st.Level1, i_pin);
            utl_IRFloatM1DIter i_frequency1(st.Frequency1, i_pin);
            utl_IRFloatM1DIter i_level2, i_frequency2;
            if (tones == 2)
            {
                i_level2.Install(i_pin);
                i_level2.Install(st.Level2);
                i_frequency2.Install(i_pin);
                i_frequency2.Install(st.Frequency2);
            }

            //Mark QPMs used in loaded sites to determine whether ADJ or not in MaxLevel
            if (max_level != UTL_VOID)
                for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
                {
                    RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
                    unsigned short i_brick = RF32_BRICK_PORT(port) - RF_BRICK_1;
                    unsigned short i_module = RF32_PORT_MOD_PORT(port) - RF_MODULE_1;
                    
                    module_used_loadedSites[i_brick][i_module] = true;
                }
            
            for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
            {
                // get port info
                SITE site = (*i_pin).GetSite();
                RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
                int instance = (*i_pin).GetInstance();
                int const pgid = (*i_pin).GetPgid();
                unsigned short i_port = port - RF_PORT_1;
                unsigned short i_brick = RF32_BRICK_PORT(port) - RF_BRICK_1;
                
                //skip non active sites unless max level is enabled
                if (!isSiteActive[site] && max_level == UTL_VOID)
                    continue;
                
                // define if port is adjacent
                RF_ADJACENT_PORT_MODULE adjacent = RF_ADJACENT_PORT_MODULE_DISABLED;
                
                //maxLevel uses loadedSites to determine, this ensures always same choice of ref port
                if (max_level != UTL_VOID)
                    adjacent = (module_used_loadedSites[i_brick][RF32_ADJ_PORT_MOD_PORT(port)-RF_MODULE_1] ? RF_ADJACENT_PORT_MODULE_ACTIVE : RF_ADJACENT_PORT_MODULE_DISABLED);
                else
                    adjacent = (module_used[i_brick][RF32_ADJ_PORT_MOD_PORT(port)-RF_MODULE_1] ? RF_ADJACENT_PORT_MODULE_ACTIVE : RF_ADJACENT_PORT_MODULE_DISABLED);
    
                // choose closest frequency to the calibrated one
                if (tones == 2)
                {
                    double lowest, highest;
                    GetPortDSAInputCalFactor(port, RF_MODULE_1, lowest_frequency[i_brick], &lowest);
                    GetPortDSAInputCalFactor(port, RF_MODULE_1, highest_frequency[i_brick], &highest);
                    closest_frequency[i_brick] = (fabs(highest) <= fabs(lowest) ? highest_frequency[i_brick] : lowest_frequency[i_brick]);
                }
    
                // for all tones
                for (RF_TONE tone = RF_TONE_1 ; tone <= RF32SM->GetLastTone() ; ++tone)
                {
                    // get tone index
                    unsigned short i_tone = tone - RF_TONE_1;
    
                    if (RF32Modulation->GetCache(instance))
                    {
                        if (RF32SM->IsModulated(tone) && !using_sim)  // tone in modulation mode
                        {
                            UTL_RF_WAVEFORM const *waveform(RF32RFWM->FindRFWaveform(pgid, tone));
                            if (waveform)
                                papr_port_tone[i_port][i_tone] = waveform->GetPapr()[site];
                            else
                                //if waveform not found, Prepare() not called yet, grab it from the cache instead
                                papr_port_tone[i_port][i_tone] = (tone == RF_TONE_1)? RF32SourcePAPRTone1->GetCache(instance) : RF32SourcePAPRTone2->GetCache(instance);
    
                        }
                    }
                    // save level
                    level[i_port][i_tone] = (tone == RF_TONE_1 ? *i_level1 : *i_level2);
    
                    // save frequency (one per brick)
                    frequency[i_brick][i_tone] = (tone == RF_TONE_1 ? *i_frequency1 : *i_frequency2);
    
                    // get source gain (stage 1..4 calfactors)
                    gain[i_port][i_tone] = GetSourceGain(port, gen[i_brick][i_tone], split_path[i_brick], factors[i_brick], closest_frequency[i_brick], adjacent);
    
                    // total path gain (including user offset and dut gain)
                    double user_gain = gain[i_port][i_tone] -  (max_level == UTL_VOID ? level[i_port][i_tone] : (double)max_level) + (user_offset[i_port] + dut_gain[i_port]);
    
                    // debug
                    if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "PORT=%d TONE=%d ADJ=%d LEVEL=%f FREQ=%f GAIN=%f TOTAL=%f\n", port, tone + 1, adjacent == RF_ADJACENT_PORT_MODULE_ACTIVE, 
                                                                                    level[i_port][i_tone], frequency[i_brick][i_tone], gain[i_port][i_tone], user_gain);
    
                    // determine minimum gain and reference port
                    if (user_gain < min_gain[i_brick])
                    {
                        // save minimum gain for each brick
                        min_gain[i_brick] = user_gain;
    
                        // save reference port in each brick
                        reference_port[i_brick] = port;
                        reference_instance[i_brick] = instance;
                        reference_tone[i_brick] = tone;
                    }
                }// end tone loop
            }// end pin loop
		} //end loaded sites context

		// setup generators and mux module(s) (per brick and tone)
		if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "SPLIT BRICK/TONE LOOP (GENERATOR LEVEL)\n");
		RF_DSA path_dsa_code[2];
		for (RF_BRICK brick = first_brick ; brick <= last_brick ; ++brick)
		{
			// set mux input and to max attenuation
			unsigned short i_brick = brick - RF_BRICK_1;
			if (!split_locked[i_brick])
			{
				RF_GENERATOR generator = gen[i_brick][RF_TONE_1];
				RF_MODULE mux = (brick == RF32_BRICK_GEN(generator) ? RF32_MUX_GEN(generator) : RF32_OTHER_MUX(RF32_MUX_GEN(generator)));
				RF32HW->GetMuxModule(brick, mux)->SetInput(tones == 1 ? RF_MUX_INPUT_A : RF_MUX_2TONE);
			}
            //Here we set generator based on Max Level / gain of reference port
			// for each tone
			unsigned short i_port = reference_port[i_brick] - RF_PORT_1;
			// debug
			if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "BRICK=%d REF TONE=%d REF PORT=%d MIN GAIN=%f\n", brick, reference_tone[i_brick] + 1, reference_port[i_brick], min_gain[i_brick]);

            double steperr_gen[4] = {0.0, 0.0, 0.0, 0.0};
            double steperr_dsa[4] = {0.0, 0.0, 0.0, 0.0};
            path_dsa_code[i_brick] = (RF_DSA)((unsigned short)(factors[i_brick].port_dsa_out * 4.0));
			for (RF_TONE tone = RF_TONE_1 ; tone <= last_tone ; ++tone)
			{
				// calculate and set generator frequency and level
				unsigned short i_tone = tone - RF_TONE_1;
				gen_level[i_brick][i_tone] = (max_level == UTL_VOID ? level[i_port][i_tone] : (double)max_level) - gain[i_port][i_tone] - (user_offset[i_port] + dut_gain[i_port]);
				// adjust for papr to get the right level out of the port
				gen_level[i_brick][i_tone] += papr_brick_tone[i_brick][i_tone];
				RF_GENERATOR generator = gen[i_brick][i_tone];
				
				if (!RF32SM->IsModulated() && !split_locked[i_brick])
                    steperr_gen[generator - 1] = GetGeneratorCalfactors(generator, frequency[i_brick][i_tone], gen_level[i_brick][i_tone], steperr_dsa[generator -1]);
				
				RF32HW->GetGenerator(generator)->SetFrequencyAndLevel(frequency[i_brick][i_tone], gen_level[i_brick][i_tone] - steperr_gen[generator - 1]);
				if (!RF32SM->IsModulated())
					RF32HW->GetGenerator(generator)->SetModulation(false);
				RF32GenLevelTone1->SetCache(reference_instance[i_brick], gen_level[i_brick][i_tone]);
				if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "BRICK=%d TONE=%d GEN LEVEL=%f REF LEVEL=%f\n", brick, tone, gen_level[i_brick][i_tone], level[i_port][i_tone]);
			}

			// setup hardware
			if (!split_locked[i_brick])
			{
				RF_GENERATOR generator = gen[i_brick][RF_TONE_1]; //RF_TONE_1 = 0
				RF_MODULE mux = (brick == RF32_BRICK_GEN(generator) ? RF32_MUX_GEN(generator) : RF32_OTHER_MUX(RF32_MUX_GEN(generator)));
				RF32HW->GetMuxModule(brick, mux)->SetInput(tones == 1 ? RF_MUX_INPUT_A : RF_MUX_2TONE, steperr_dsa, factors[i_brick].mux_dsa_in, reference_port[i_brick]  % 2 ? true : false);
				RF32HW->GetMuxModule(brick, mux)->SetOutput(31.75, false, RF_PORT_ALL, true);
				RF32HW->GetMuxModule(brick, mux)->ResetPort(RF_PORT_ALL);
				RF32HW->GetMuxModule(brick, RF32_OTHER_MUX(mux))->SetOutput(31.75, false, RF32_MUX_MOD_PORT_PORT(reference_port[i_brick]), true);
				RF32HW->GetMuxModule(brick, RF32_OTHER_MUX(mux))->ResetPort(RF32_MUX_MOD_PORT_PORT(reference_port[i_brick]));
				if (brick != RF32_BRICK_GEN(generator))
				{
					RF32HW->GetMuxModule(RF32_BRICK_GEN(generator), RF_MODULE_1)->Set(RF_MUX_OTHER_BRICK, 31.75, RF_PORT_ALL, 31.75, false, false);
					RF32HW->GetMuxModule(RF32_BRICK_GEN(generator), RF_MODULE_1)->ResetPort(RF_PORT_ALL);
				}
				if (tones == 2)
				{
					generator = RF32SM->GetGenerator(reference_port[i_brick], RF_TONE_2);
					if (brick != RF32_BRICK_GEN(generator))
					{
						RF32HW->GetMuxModule(RF32_BRICK_GEN(generator), RF_MODULE_1)->Set(RF_MUX_OTHER_BRICK, 31.75, RF_PORT_ALL, 31.75, false, false);
						RF32HW->GetMuxModule(RF32_BRICK_GEN(generator), RF_MODULE_1)->ResetPort(RF_PORT_ALL);
					}
					RF32HW->GetMuxModule(brick, RF_MODULE_2)->Set(RF_MUX_OTHER_MUX, 31.75, RF_PORT_ALL, 31.75, false, false);
					RF32HW->GetMuxModule(brick, RF_MODULE_2)->ResetPort(RF_PORT_ALL);
				}

				// setup generator and mux(s)
                // See comment at previous call (currently line 1676)
                //				SetupSourceCommonPath (reference_port[i_brick], tone, gen[i_brick][i_tone], factors[i_brick], gen_level[i_brick][i_tone], frequency[i_brick][i_tone], split_locked[i_brick]);

			}
		}

		// calculate attenuation factor (not reference port)
		if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "SPLIT PIN LOOP (DSA AND PA)\n");
		for (utl_IPinMLIter i_pin = pins.Begin(); !i_pin.End(); i_pin++)
		{
			// get pin info
			RF_PORT port 	 = (RF_PORT)(*i_pin).GetBoardChannel();
			int		instance = (*i_pin).GetInstance();
			unsigned short i_port = port - RF_PORT_1;
			RF_BRICK brick = RF32_BRICK_PORT(port);
			unsigned short i_brick = brick - RF_BRICK_1;
			RF_TONE tone = reference_tone[i_brick];
			unsigned short i_tone = tone - RF_TONE_1;

			// default pa code
			double path_dsa_gain = (double)path_dsa_code[i_brick] / 4.0;
			factors[i_brick].port_dsa_out = path_dsa_gain;
			int pa_code = 0x00;
			// per JM 11/01/2022: the latest rf32 QPM ver = 31 as of 2017
			int pa_max_code = (version[i_brick] ? RF32_PA_CODE_MAX_GAIN_V30 : RF32_PA_CODE_MAX_GAIN_V02) - 0xB;
            // if not reference port (or when max level is available)
			if (port != reference_port[i_brick] || max_level != UTL_VOID)
			{
                //max_level uses loaded sites adjacent to get gain and determine ref port, if activeSites setup is different ADJ value, update it here
                if (max_level != UTL_VOID)
                {
                    RF_ADJACENT_PORT_MODULE real_adjacent = (module_used[i_brick][RF32_ADJ_PORT_MOD_PORT(port)-RF_MODULE_1] ? RF_ADJACENT_PORT_MODULE_ACTIVE : RF_ADJACENT_PORT_MODULE_DISABLED);
                    RF_ADJACENT_PORT_MODULE loadedSites_adjacent = (module_used_loadedSites[i_brick][RF32_ADJ_PORT_MOD_PORT(port)-RF_MODULE_1] ? RF_ADJACENT_PORT_MODULE_ACTIVE : RF_ADJACENT_PORT_MODULE_DISABLED);
			
                    if (real_adjacent != loadedSites_adjacent)
                    {
                        for (RF_TONE tone_local = RF_TONE_1 ; tone_local <= RF32SM->GetLastTone() ; ++tone_local)
                        {
                            unsigned short i_tone_local = tone_local - RF_TONE_1;
                            gain[i_port][i_tone_local] = GetSourceGain(port, gen[i_brick][i_tone_local], split_path[i_brick], factors[i_brick], closest_frequency[i_brick], real_adjacent);
                        }
                    }
                }
                // remove papr from gen_level to get required gain
				double required_gain = -(gen_level[i_brick][i_tone] - papr_port_tone[i_port][i_tone] + gain[i_port][i_tone] - level[i_port][i_tone] + (user_offset[i_port] + dut_gain[i_port]));
				if (!(nominal & (RF_SRC_OUT_DSA_REL_GAIN | RF_SRC_PA_IN_PATH_REL_GAIN)))
				{
					double* dsas = RF32ReadCalFactors->Get(RF32_SCALAR_SOURCE_OUTPUT_DSA_RELATIVE_GAIN, port, 0, 0, 0, 0, 0, 0, 0, frequency[i_brick][i_tone]);
					if (dsas)
					{
						double min_error = 100.0;
						RF_DSA dsa_code = path_dsa_code[i_brick];
						double dsa_gain = dsas[dsa_code];
						for (RF_DSA cur_dsa_code = path_dsa_code[i_brick] ; cur_dsa_code < RF_DSA_31_75_dB ; ++cur_dsa_code)
						{
							double cur_dsa_gain = dsas[cur_dsa_code] - dsas[path_dsa_code[i_brick]];
							double error = cur_dsa_gain - required_gain;
                            
							if (error >= 0.0 && error < min_error)
							{
								min_error = error;
								dsa_code = cur_dsa_code;
								dsa_gain = cur_dsa_gain;
							}
						}
						factors[i_brick].port_dsa_out = (double)(dsa_code) / 4.0;
                        if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "MIN_ERROR=%f DSA_CODE=%02x DSA_GAIN=%f REQUIRED_GAIN=%f \n",min_error, dsa_code, dsa_gain, required_gain);
                        
						const double levels[] = {-10.0, -5.0, -2.0, 1.0, 4.0, 7.0, 10.0};
						int pa_ranges = 7;
						int index;
						for (index = 1 ; index <= pa_ranges ; index++)
							if ((expected_level_avg[i_port]-dsa_gain) <= levels[index-1])
								break;
						if (index > pa_ranges)
							index = pa_ranges;
						double* pa1 = RF32ReadCalFactors->Get(RF32_SCALAR_SOURCE_POWER_AMPLIFIER_RELATIVE_GAIN, RF32_PORT_MOD_PORT(port), brick, index, 0, 0, 0, 0, 0, frequency[i_brick][i_tone]);
						double* pa2 = pa1;
						if (index > 1)
							pa2= RF32ReadCalFactors->Get(RF32_SCALAR_SOURCE_POWER_AMPLIFIER_RELATIVE_GAIN, RF32_PORT_MOD_PORT(port), brick, index-1, 0, 0, 0, 0, 0, frequency[i_brick][i_tone]);
						double pa_gain;
						int sel_pa_code;
						int sel_index;
						if (pa1 && pa2)
						{
							min_error = 100.0;
							for (int cur_pa_code = pa_max_code ; cur_pa_code >= (pa_max_code-0x70) ; cur_pa_code--)
							{
								double cur_pa_gain;
								if (index > 1)
									cur_pa_gain = ((((expected_level[i_port]-dsa_gain) - levels[index-2]) * (pa1[cur_pa_code] - pa2[cur_pa_code])) / (levels[index-1] - levels[index-2])) + pa2[cur_pa_code];
								else
									cur_pa_gain = pa1[cur_pa_code];
								double error = fabs(required_gain - (dsa_gain + cur_pa_gain));
								if (error < min_error)
								{
									min_error = error;
									pa_code = cur_pa_code;
									pa_gain = cur_pa_gain;
								}
							}
                            if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "port=%d papr=%f split_path#%d index=%d MIN_ERROR=%f PA_CODE=%d PA_GAIN=%f DSA_CODE=%d DSA_GAIN=%f REQUIRED_GAIN=%f gen_level=%f \n",
                                                            port, papr_port_tone[i_port][i_tone], split_path[i_brick], index, min_error, pa_code, pa_gain, dsa_code, dsa_gain, required_gain, gen_level[i_brick][i_tone]);
                        }
						else if (!using_sim)
							UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid scalar source PA relative gain calfactor", UTL_VOID, NO_SITES, "Brick", IntS(brick), "Module", IntS(RF32_PORT_MOD_PORT(port)), 
															"Frequency", FloatS(frequency[i_brick][tone]), __FILE__, __LINE__);
                        if (max_level != UTL_VOID)
                        {
                            int maxDSAcode = 120;
                            double min_dsa_gain = dsas[maxDSAcode]; 
                            minReachableLevel  = max_expected_level[i_brick] - papr_port_tone[i_port][RF_TONE_1] - papr_port_tone[i_port][RF_TONE_2] + min_dsa_gain;
                            maxReachableLevel  = max_expected_level[i_brick] - papr_port_tone[i_port][RF_TONE_1] - papr_port_tone[i_port][RF_TONE_2];
                        } 
                            
                    } // end if (dsa)
					else if (!using_sim)
						UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid scalar source DSA relative gain calfactor", UTL_VOID, NO_SITES, "Brick", IntS(brick), "Module", IntS(RF32_PORT_MOD_PORT(port)), 
														"Frequency", FloatS(frequency[i_brick][tone]), __FILE__, __LINE__);
                   
				}
    
			} //end if (port != reference_port[i_brick] || max_level != UTL_VOID)
  
  			
			// setup source port
			SetupSourcePortPath (port, factors[i_brick], closest_frequency[i_brick], split_locked[i_brick], pa_code);
			// cache generator level
			RF32GenLevelTone1->SetCache(instance, gen_level[i_brick][0]);
			RF32GenLevelTone2->SetCache(instance, gen_level[i_brick][1]);
			RF32SourcePath->SetCache(instance, split_path[i_brick]);
			RF32SourceLevelRangeMin->SetCache(instance, minReachableLevel);
            RF32SourceLevelRangeMax->SetCache(instance, maxReachableLevel);
              
		} // end for i_pin
	} // end if (split)

	// turn off sbc clock
	RF32HW->DisableSBCClock();

	// hardware dump
	if (RF32DebugActive) RF32HW->Dump();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_TERMINATION::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_TERMINATION::Write (const utl_IPinML& pins, const int& value) 
{
  // debug
  if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_TERMINATION::Write()");

  // turn on SBC Clock
  RF32HW->EnableSBCClock();

  // loop pins
  utl_IPinMLIter i_pin;
  for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
  {
    // get pin info
	RF_PORT port 	 = (RF_PORT)(*i_pin).GetBoardChannel();
	int		instance = (*i_pin).GetInstance();

    // reset port
    RF32HW->GetPortModule(port)->ResetPort(RF32_PORT_MOD_PORT_PORT(port));

  }

  // turn off SBC Clock
  RF32HW->DisableSBCClock();

  // hardware dump
  if (RF32DebugActive) RF32HW->Dump();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_TIME_DOMAIN_READ_DATA::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_TIME_DOMAIN_READ_DATA::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
  // debug
  if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_TIME_DOMAIN_READ_DATA::Write()");

  // get reference to struct
  const UTL_RF_TIME_DOMAIN_STRUCT& st =(const UTL_RF_TIME_DOMAIN_STRUCT&) value;

    // save offset and samples
  m_offset = st.Offset;
  m_samples = st.Samples;
  m_data_mode = st.DataMode;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_USER_MEASURE_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_USER_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	using namespace LTXC::RFSystem;
	// debug
	if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_USER_MEASURE_SETUP::Write()");

	// turn on SBC Clock
	RF32HW->EnableSBCClock();

	// get reference to struct
	const UTL_RF_USER_MEASURE_STRUCT& st = (const UTL_RF_USER_MEASURE_STRUCT&)value;

	// save measure type
	RF32MeasureStart->m_task = st.Task;

	// save for prepare
	m_if_path = st.IFPath;

	// overlay callback mechanism to get insertion loss
	static OverlayInsertionLossLookup *insertionLookup(OverlayInsertionLossLookup::getLookup(RF32DRV->HWTypeRF32));

	// check some conditions
	bool is_vector = (st.Task == UTL_RF_VECTOR_1PORT_MEASURE_SETUP_TASK || st.Task == UTL_RF_VECTOR_2PORT_MEASURE_SETUP_TASK );
	bool is_swept = (st.Task == UTL_RF_SWEPT_1PORT_MEASURE_SETUP_TASK || st.Task == UTL_RF_SWEPT_2PORT_MEASURE_SETUP_TASK );
	bool is_noise = (st.Task == UTL_RF_NOISE_TERMINATION_MEASURE_SETUP_TASK || st.Task == UTL_RF_NOISE_YFACTOR_MEASURE_SETUP_TASK);
	bool use_dig = RF32SM->UseDigitizer();
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "VECTOR MEASURE: %s\n", is_vector ? "TRUE" : "FALSE");
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "SWEPT MEASURE: %s\n", is_swept ? "TRUE" : "FALSE");
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "NOISE MEASURE: %s\n", is_noise ? "TRUE" : "FALSE");

	// save frequency (checks for scalar in validate)
	SiteIter si = ActiveSites.Begin();
	double frequency = st.Frequency[*si][0];

	// reset LO MUX (before change generator frequency)
	if (st.ResetLO)
		for (RF_BRICK brick = RF_BRICK_1 ; brick <= RF_BRICK_2 ; ++brick)
			if (RF32HW->GetBrick(brick))
				RF32HW->GetMuxModule(brick, RF_MODULE_3)->ResetPort();

	// program LO generator
	unsigned short harmonic = st.Harmonic[*(ActiveSites.Begin())][0];
	double lo_freq = frequency * harmonic;
	double lo_offset = st.LOOffset[*(ActiveSites.Begin())][0];
	RF32_LO_DATA lo_data(RF32HW->SetupLOGenerator(lo_offset, lo_freq));
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "LO GENERATOR:: FREQ=%10.6fGHz  OFFSET=%12.6fMHz\n", lo_freq/1e9, lo_offset/1e6);

	// loop pins
    utl_IPinML dig_pins;
	utl_IPinMLIter i_pin, i_dig_pin;
	if (use_dig)
	{
		dig_pins = UTL_GetInternalPinML(RF32SM->GetDIGPins());
		i_dig_pin = dig_pins.Begin();
	}
	utl_IRFloatM1DIter i_level(st.Level, i_pin);
	for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
	{
		// get pin info
		SITE site = (*i_pin).GetSite();
		RF_PORT  port 	  = (RF_PORT)(*i_pin).GetBoardChannel();
		int		 instance = (*i_pin).GetInstance();
		RF_BRICK brick = RF32_BRICK_PORT(port);
		RF_MODULE module = RF32_PORT_MOD_PORT(port);
		unsigned short pin_index = (*i_pin).GetPinIndex();

		// calculate filter frequencies based on occupied bandwidth if applicable
		double filter_frequency, diplexer_frequency = 0.0, occupied_bandwidth = 0.0;
		RF_FILTER_TYPE filter_type;
		if (!(st.OccupiedBandwidth == UTL_VOID))
		{
			// if LO offset is < occupied bandwidth / 2.0 there would be spectral foldover in the IF (can be used for IMD3 testing to compress IF bandwidth)
			occupied_bandwidth = st.OccupiedBandwidth[site][pin_index];
			double highest_signal_frequency = fabs(st.LOOffset[*(ActiveSites.Begin())][0]) + occupied_bandwidth / 2.0;
			filter_frequency = diplexer_frequency = (highest_signal_frequency < 1.25e6 ? 1.0e6 : highest_signal_frequency);
			filter_type = (highest_signal_frequency < 1.25e6 ? RF_FILTER_BAND_PASS : RF_FILTER_LOW_PASS);
		}
		else
		{
			filter_frequency = st.FilterFrequency[site][pin_index];
			diplexer_frequency = (!(st.DiplexerFrequency == UTL_VOID) ? st.DiplexerFrequency[site][pin_index] : (st.FilterType == RF_FILTER_LOW_PASS ? filter_frequency : 0.0));
			filter_type = st.FilterType;
		}
		RF_PORT_DIPLEXER diplexer = RF32_CONFIG::GetRcvDiplexer(diplexer_frequency);
		RF_PORT_FILTER filter = RF32_CONFIG::GetRcvFilter(filter_type, filter_frequency);

		// get digitizer info (index and filter)
		short dig_det = -1;
		int dig_filter = 0;
		bool dig_hi_adc = false;
		if (use_dig)
		{
			dig_det = RF32HW->GetDIGIndexR(i_dig_pin->GetResource());
			if (!RF32HW->IsDIGHSB())
			{
				double dig_filter_frequency = RF32DigFilterFrequency->GetCache(instance);
				dig_filter = (dig_filter_frequency == 150e6 ? 1 : (dig_filter_frequency == 300e6 ? 2 : 0));
				dig_filter = (diplexer == RF_PORT_DIPLEXER_200MHZ && filter == RF_PORT_FILTER_LP_200MHZ ? dig_filter : 0);
				dig_hi_adc = RF32ConverterRate->GetCache(instance) > 250e6;
			}
			i_dig_pin++;
		}

		// compute measure frequency based on fundamental freq and harmonic #
		double msr_frequency = frequency * harmonic;

		// consider level offset to determinne actual level
		double level_offset = 0.0;
		if (st.Scalar)
			level_offset = RF32MeasureLevelOffset->GetCache(instance);
		double level = (*i_level) + level_offset;
		double insertion_loss(0.0);

		//If this is an RF pin with an overlay module installed, there is an additional loss that must be accounted for in selecting the path if we are doing 
		// a fundamental measure.
		if (insertionLookup != 0)
		{
			insertion_loss = insertionLookup->getInsertionLoss(i_pin->GetResource(), msr_frequency);
		}

		// define path (if not given)
		bool locked = (RF32PathMode->GetCache(instance) == RF_PATH_LOCKED);
		RF_RCV_PATH path = st.Path;
		if (path == RF_RCV_PATH_UNKNOWN)
			if (locked)
				path = RF32ReceivePath->GetCache(instance);
			else
			{
        path = RF32_DATA::GetMeasurePath(st.Mode, is_vector || is_swept, level+insertion_loss, frequency, harmonic, st.Performance, !use_dig, dig_filter == 1);
        RF_RCV_PATH path_other = RF32_DATA::GetMeasurePath(st.Mode, is_vector || is_swept, level+insertion_loss, frequency, harmonic, st.Performance, !use_dig, dig_filter != 1);
				RF32ReceivePathNoFilter->SetCache(instance, dig_filter == 1 ? path_other : path);
				RF32ReceivePathFilter->SetCache(instance, dig_filter == 1 ? path : path_other);
			}
		else
			locked = false;

		// define discriminator
		RF_PORT_DISCRIMINATOR discriminator = RF_PORT_DISCRIMINATOR_BYPASS;
		if (harmonic > 1)
			discriminator = (frequency <= 1.35e9 ? RF_PORT_DISCRIMINATOR_1_6GHZ : RF_PORT_DISCRIMINATOR_3_2GHZ);
		else if (frequency > 1.82e9)
			discriminator = (frequency <= 3.42e9 ? RF_PORT_DISCRIMINATOR_1_6GHZ : RF_PORT_DISCRIMINATOR_3_2GHZ);

		// define msb amplifier/opamp path (use amplifier if above 70MHz) // change to use if diplexer_frequency > 50e6 and filter_frequency > 50e6
		unsigned short amp = 0;
		if (use_dig)
			amp = (st.IFPath == RF_IF_PATH_AUTO ? ((diplexer_frequency > 50e6) && (filter_frequency > 50e6) ? 1 : 0) : (st.IFPath == RF_IF_PATH_THRU ? 0 : 1));

		// degub info
		if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "PATH=%d DIPL=%d FILT=%d DISC=%d AMPL=%d (MODE=%d ISVECTOR=%d LEVEL=%f FREQ=%f MEASFREQ=%f HARM=%d LOCKED=%d ISDIG=%d)\n", path, diplexer, filter,
																		discriminator, amp, (unsigned int)(st.Mode), is_vector, level, frequency, msr_frequency, harmonic, locked, use_dig);

		// hardware gains
		double rf_gain = 0.0, if_gain = 0.0, if_response = 0.0, if_dsa_gain = 0.0, if_dsa_gain_cache = 0.0;
		double if_det_slope_offset[2] = { 1.0, 0.0 };

		// scalar measure 
		if (!(RF32NominalCalFactor->GetCache() & RF_NOMINAL_CAL_FACTOR_ALL_MSR) && !is_noise && !is_vector && !is_swept)
		{
			double* rf = RF32ReadCalFactors->Get(RF32_SCALAR_MEASURE_RF_PATH_GAIN, port, path, discriminator, 0, 0, 0, 0, 0, msr_frequency);
			double* path_delta = RF32ReadCalFactors->Get(RF32_SCALAR_MEASURE_IF_PATH_DELTA_GAIN, module, brick, diplexer, RF_DSA_0_00_dB, filter, 0, 0, 0, 0.0);
			double* dig_delta = RF32ReadCalFactors->Get(RF32_SCALAR_MEASURE_IF_DIGITIZER_DELTA_GAIN, module, brick, amp, (use_dig ? dig_det - 1 : brick - RF_BRICK_1), 0, 0, 0, 0, 0.0);
			double* det_to_dig_delta = NULL;
			double* freq_delta;
			if (use_dig)
				freq_delta = RF32ReadCalFactors->Get(RF32_SCALAR_MEASURE_IF_FREQUENCY_DELTA_GAIN, module, brick, diplexer, filter, amp, dig_det-1, dig_filter, 0, lo_data.if_frequency);
			else
			{
				det_to_dig_delta = RF32ReadCalFactors->Get(RF32_SCALAR_MEASURE_IF_DECTECTOR_DELTA_GAIN_AND_OFFSET, module, brick, 0, 0, 0, 0, 0, 0, 0.0);
				freq_delta = RF32ReadCalFactors->Get(RF32_SCALAR_MEASURE_IF_DECTECTOR_FREQUENCY_RESPONSE_DELTA_GAIN_AND_OFFSET, module, brick, diplexer, filter, 0, 0, 0, 0, lo_data.if_frequency);
			}
			if (rf && path_delta && dig_delta && freq_delta && ((dig_det >= 0) || ((dig_det < 0) && det_to_dig_delta)))
			{
				// debug
				if (RF32DebugActive)
				{
					RF32_DEBUG(RF_DEBUG_INFO, "CALFACTOR: RF PATH %11.6f [%d:%d:%d-%f]\n", rf[0], port, path, discriminator, msr_frequency);
					RF32_DEBUG(RF_DEBUG_INFO, "CALFACTOR: IF PATH %11.6f [%d:%d:%d:%d:%d]\n", path_delta[0], module, brick, diplexer, 0, filter);
					RF32_DEBUG(RF_DEBUG_INFO, "CALFACTOR: IF DIG  %11.6f [%d:%d:%d:%d]\n", dig_delta[dig_hi_adc ? 1 : 0], module, brick, amp, dig_det-1);
					if (use_dig)
						RF32_DEBUG(RF_DEBUG_INFO, "CALFACTOR: IF FREQ %11.6f [%d:%d:%d:%d:%d:%d:%d-%f]\n", freq_delta[dig_hi_adc ? 1 : 0], module, brick, diplexer, filter, amp, dig_det-1, dig_filter, 
											 lo_data.if_frequency);
					else
					{
						RF32_DEBUG(RF_DEBUG_INFO, "CF=%02d %2X:%2X\n", RF32_SCALAR_MEASURE_IF_DECTECTOR_DELTA_GAIN_AND_OFFSET, module, brick);
						RF32_DEBUG(RF_DEBUG_INFO, "CF=%02d %2X:%2X:%2X:%2X %12.1f\n", RF32_SCALAR_MEASURE_IF_DECTECTOR_FREQUENCY_RESPONSE_DELTA_GAIN_AND_OFFSET, module, brick, diplexer, filter, lo_data.if_frequency);
					}
				}

				// calculate RF, IFF and IFDSA gains
				rf_gain = rf[0] + insertion_loss;
				if (use_dig)
				{
					if_response = freq_delta[dig_hi_adc ? 1 : 0];
    if_dsa_gain_cache = (st.Performance == RF_PERFORMANCE_HIGH_LINEARITY ? 4.0 : 9.0) - (level + rf_gain);  
				}
				else
				{
					if_response = freq_delta[1];
    if_dsa_gain_cache = det_to_dig_delta[1] - (level + rf_gain + 10.0);
				}
  if (st.Performance == RF_PERFORMANCE_ENHANCED_SNR)
    if_dsa_gain = if_dsa_gain_cache - dig_delta[dig_hi_adc ? 1 : 0] - (filter == RF_PORT_FILTER_BP_1MHZ ? 0.0 : if_response);
  else
    if_dsa_gain = if_dsa_gain_cache - path_delta[0] - (filter == RF_PORT_FILTER_BP_1MHZ ? 0.0 : if_response);
  if_dsa_gain = (if_dsa_gain > -1.0 ? -1.0 : (if_dsa_gain < -31.75 ? -31.75 : if_dsa_gain));
  if (st.Performance == RF_PERFORMANCE_ENHANCED_SNR)
  {
    for (int code = 0 ; code < 127 ; code++)
    {
      path_delta = RF32ReadCalFactors->Get(RF32_SCALAR_MEASURE_IF_PATH_DELTA_GAIN, module, brick, diplexer, code, filter, 0, 0, 0, 0.0);
      if (path_delta[0] < if_dsa_gain)
      {
	if_dsa_gain = -((double)code /4.0);
	break;
      }
    }
  }
  RF_DSA dsa = (RF_DSA)((unsigned short)(-if_dsa_gain * 4.0));
  path_delta = RF32ReadCalFactors->Get(RF32_SCALAR_MEASURE_IF_PATH_DELTA_GAIN, module, brick, diplexer, dsa, filter, 0, 0, 0, 0.0);
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "CF=%02d %2X:%2X:%2X:%2X:%2X\n", RF32_SCALAR_MEASURE_IF_PATH_DELTA_GAIN, module, brick, diplexer, dsa, filter);
  if_gain = path_delta[0] + dig_delta[dig_hi_adc ? 1 : 0];
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "RF:%10.6f IF:%10.6f IFFR:%10.6f IFDSA:%10.6f/%10.6f\n", rf_gain, if_gain, if_response, if_dsa_gain, if_dsa_gain_cache);
			}

			// if good det cafactors determine values to cache
			if (det_to_dig_delta)
			{
				if_det_slope_offset[0] = det_to_dig_delta[0];
				if_det_slope_offset[1] = det_to_dig_delta[1];
			}
		}

		// noise
		else if (is_noise)
		{
			FACTOR_TYPE offset;
			FACTOR_TYPE* msr_cf = RF32ReadCalFactors->Get(RF32_NOISE_MEASURE, port, dig_det - 1, 0, 0, 0, 0, 0, 0, msr_frequency, false, &offset);
			if (msr_cf)
			{
				if_dsa_gain = (msr_frequency < 3e9 ? -20.0 : -8.0);
				if (msr_frequency < 3e9 && (msr_frequency + offset) >= 3e9)
					if_dsa_gain = -8.0;
			}
		}

		// degub info
		if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "CALFACTOR MSR: RF=%f IF=%f DSA=%f\n", rf_gain, if_gain, if_dsa_gain);

		// setup RF hardware
		// get factors for path (based on level or given)
		RF32_MSR_FACTORS factors = RF32_DATA::GetMeasureFactors(path);

		// setup port module
		RF32HW->GetPortModule(port)->SetRcvIn(RF32_PORT_MOD_PORT_PORT(port), factors.mode, factors.dsa_in, factors.port_gain);
		RF32HW->GetPortModule(port)->SetRcvRF(factors.gain1, discriminator, factors.gain2);
		RF32HW->GetPortModule(port)->SetRcvLO(false, msr_frequency < RF32_LO_AMP_SWITCH_FEQUENCY);
		RF32HW->GetPortModule(port)->SetRcvIF(diplexer, -if_dsa_gain, filter);
    RF32RecvRXDSA->SetCache(instance, factors.dsa_in);

		// setup LO mux
		RF32HW->GetMuxModule(brick, RF_MODULE_3)->Set(RF_MUX_INPUT_A, 0.0, RF32_MUX_MOD_PORT_PORT(port), 0.0,
																									(msr_frequency <= RF32_LO_MUX_SWITCH_FREQUENCY_1 || msr_frequency >= RF32_LO_MUX_SWITCH_FREQUENCY_2));

		// setup IF matrix if not log amp
		if (use_dig)
			RF32HW->GetBrick(brick)->ConnectDIG(port, dig_det, amp);
		else
		{
			RF_MODULE output[] = { RF_MODULE_4, RF_MODULE_4, RF_MODULE_3, RF_MODULE_2 };
			RF_MODULE input[] = { RF_MODULE_4, RF_MODULE_4, RF_MODULE_1, RF_MODULE_2 };
			RF32HW->GetBrick(brick)->SetIFMatrixInput(module, output[module - RF_MODULE_1]);
			RF32HW->GetBrick(brick)->SetIFMatrixOutput(output[module - RF_MODULE_1], input[module - RF_MODULE_1]);
		}

		// cache data
		RF32MeasureMode->SetCache(instance, st.Mode);
		RF32MeasureLevel->SetCache(instance, *i_level);
		RF32MeasureFrequency->SetCache(instance, frequency);
		RF32Harmonic->SetCache(instance, harmonic);
		RF32LOOffset->SetCache(instance, lo_data.offset);
		RF32IFFrequency->SetCache(instance, lo_data.if_frequency);
		RF32LOFrequency->SetCache(instance, lo_data.frequency);
		RF32FilterType->SetCache(instance, filter_type);
		RF32FilterFrequency->SetCache(instance, filter_frequency);
		RF32DiplexerFrequency->SetCache(instance, diplexer_frequency);
		RF32OccupiedBandwidth->SetCache(instance, occupied_bandwidth);
		RF32ReceivePath->SetCache(instance, path);
		RF32Bin->SetCache(instance, RF32DownConversion->GetCache(instance) ? 0 : RF32_MATH::Bin(RF32Samples->GetCache(instance), RF32SampleRate->GetCache(instance), lo_data.if_frequency, RF32DigLOFrequency->GetCache(instance)));
		RF32RFGain->SetCache(instance, rf_gain);
		RF32RFCalfactor->SetCache(instance, -(rf_gain + if_gain));
		RF32IFGain->SetCache(instance, if_gain);
		RF32IFResponse->SetCache(instance, if_response);
		RF32IFDetSlope->SetCache(instance, if_det_slope_offset[0]);
		RF32IFDetOffset->SetCache(instance, if_det_slope_offset[1]);
		RF32IFDSAGain->SetCache(instance, if_dsa_gain_cache);
		RF32DecimationRatioRead->SetCache(instance, 1);
		RF32DownConversionRead->SetCache(instance, false);
		RF32UndersamplingFactor->SetCache(instance, 1);

		// send to focus frequency file
		UTLFocusFrequencySupport::AddFocusFreqData("RF_SETUP_MEASURE", port, frequency * harmonic, *i_level);
	}

	// cache no pin based properties
	RF32MeasurePerformance->SetCache(st.Performance);
	RF32SyncMode->SetCache(st.SyncMode);

	// turn off SBC Clock
	RF32HW->DisableSBCClock();

	// hardware dump
	if (RF32DebugActive) RF32HW->Dump();
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_VECTOR_1PORT_MEASURE_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// setup for a 1 port vector measurement
// . source uses path 19 (specific for vector)
// . measure uses a negative LO offset
// . 7MHz diplexer and 1MHz band pass filter are always selected
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_VECTOR_1PORT_MEASURE_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
  // debug
  if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_VECTOR_1PORT_MEASURE_SETUP::Write()");

  // get reference to struct
  const UTL_RF_VECTOR_MEASURE_STRUCT& st =(const UTL_RF_VECTOR_MEASURE_STRUCT&) value;

  // get # pins
  unsigned short num_pins = pins.GetNumPins();

  // get # frequencies
  unsigned int num_frequencies = st.Frequency.GetSize();

  // get measure setup based on resolution bandwidth
  RF32_MEASURE_DATA data = RF32_DATA::GetMeasureData(st.ResolutionBandwidth);

  // make conversions
  FloatM1D level(num_pins, st.Level);
  FloatM1D frequency(num_pins, FloatM(st.Frequency[0]));
  FloatM1D bandwidth(num_pins, FloatM(st.ResolutionBandwidth));
  FloatM1D if_frequency(num_pins, data.if_frequency);

	// setup digitzer (2 loops per frequency)
	UTL_RF_DIG_MEASURE_TASK_ENUM task = (st.ResolutionBandwidth == 0.0 ? UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK : UTL_RF_DIG_MEASURE_TASK);
	RF32DigMeasureSetup->Write(pins, UTL_RF_DIG_MEASURE_STRUCT(task, data.samples, data.sample_rate, UTL_VOID, DSP_FILTER_LOW_PASS, 1e9, st.Averages, RF_AVERAGE_UTP, UTL_VOID, 
																														 st.Frequency.GetSize() * 2, false, data.if_frequency, RF_IF_FREQUENCY, 0.0, true, true, true, DSP_CONVERTER_AUTO));

  // setup source (always use path 19)
  RF32SourceSetup->Write(pins, UTL_RF_SOURCE_STRUCT(UTL_RF_SOURCE_PATH_TASK, level, frequency, UTL_VOID, UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, RF_SRC_PATH_19, UTL_VOID));

  // setup measure (always use negative LO offset)
	RF32UserMeasureSetup->Write(pins, UTL_RF_USER_MEASURE_STRUCT(st.Task, RF_INCIDENT, level, frequency, UnsignedM1D(num_pins, 1), -if_frequency, RF32_VECTOR_FILTER_TYPE,
															FloatM1D(num_pins, RF32_VECTOR_FILTER_FREQUENCY), FloatM1D(num_pins, RF32_VECTOR_DIPLEXER_FREQUENCY), UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS,
															RF_IF_PATH_AUTO, RF_RCV_PATH_UNKNOWN, false));

  // for all ports
  utl_IPinMLIter	 i_pin;
  for (i_pin = pins.Begin() ; !i_pin.End() ; i_pin++)
  {
    // get pin info
		RF_PORT port 	 = (RF_PORT)(*i_pin).GetBoardChannel();
		int		instance = (*i_pin).GetInstance();

    // send to focus frequency file
    for (unsigned int index = 0 ; index < num_frequencies ; index++)
        UTLFocusFrequencySupport::AddFocusFreqData("RF_SETUP_VECTOR", port, st.Frequency[index], st.Level[(*i_pin).GetSite()]);
  }

  // store local data
  m_capture_wait = data.samples / data.sample_rate * st.Averages;
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "m_capture_wait: %f\n", m_capture_wait);
	m_level = level;
  RF32VectorMeasureReadData->m_frequencies = st.Frequency;
  m_if_frequency = if_frequency;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_VECTOR_2PORT_MEASURE_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_VECTOR_2PORT_MEASURE_SETUP::Write (const utl_IPinML& ipins1, const UTL_GENERIC_STRUCT& value) 
{
  // debug
  if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_VECTOR_2PORT_MEASURE_SETUP::Write()");

  // Check for Serialization map and get current index or set to default 0
  //int smidx = smidx = UTLSerMapIterSupport::GetSerMapIterCurrentLoopIndex();
  //int max_smidx = UTLSerMapIterSupport::GetSerMapIterMaxLoopIndex();
  
  // get reference to struct
  const UTL_RF_VECTOR_MEASURE_STRUCT& st =(const UTL_RF_VECTOR_MEASURE_STRUCT&) value;

	// get measure setup based on resolution bandwidth
	RF32_MEASURE_DATA data = RF32_DATA::GetMeasureData(st.ResolutionBandwidth);

	// get # frequencies
	unsigned int num_frequencies = st.Frequency.GetSize();

  // get all pins
  PinML pins1 = RF32SM->GetCurrentPin(RF_SETUP_MEASURE);
  PinML pins2 = st.ForwardPins;
  utl_IPinML ipins2 = UTL_GetInternalPinML(pins2);
  ipins2.SetFilter(utl_HWAttr(RF32DRV->HWTypeRF32));
  PinML pins = pins1 + pins2;
	RF32SM->FindPin(pins, RF_SETUP_MEASURE, true);
	m_dig_pins = RF32SM->GetDIGPins();
  utl_IPinML ipins = UTL_GetInternalPinML(pins);

	// setup digitzer
  UTL_RF_DIG_MEASURE_TASK_ENUM task = (st.ResolutionBandwidth == 0.0 ? UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK : UTL_RF_DIG_MEASURE_TASK);
	RF32DigMeasureSetup->Write(ipins, UTL_RF_DIG_MEASURE_STRUCT(task, data.samples, data.sample_rate, UTL_VOID, DSP_FILTER_LOW_PASS, 1e9, st.Averages, RF_AVERAGE_UTP, UTL_VOID, num_frequencies * 4, 
																															false, data.if_frequency, RF_IF_FREQUENCY, 0.0, true, true, true, DSP_CONVERTER_AUTO));
	// make conversions
	unsigned short num_pins = pins1.GetNumPins();
	FloatM1D level(num_pins, st.Level);
	FloatM1D frequency(num_pins, FloatM(st.Frequency[0]));
	FloatM1D bandwidth(num_pins, FloatM(0.0));
	FloatM1D if_frequency(num_pins, data.if_frequency);

	// setup measure (always use negative LO offset)
	RF32SM->FindPin(pins1, RF_SETUP_MEASURE, true);
	RF32UserMeasureSetup->Write(ipins1, UTL_RF_USER_MEASURE_STRUCT(st.Task, RF_INCIDENT, level + st.DUTGain, frequency, UnsignedM1D(num_pins, 1), -if_frequency, RF32_VECTOR_FILTER_TYPE,
															FloatM1D(num_pins, RF32_VECTOR_FILTER_FREQUENCY), FloatM1D(num_pins, RF32_VECTOR_DIPLEXER_FREQUENCY), UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, 
															RF_IF_PATH_AUTO, RF_RCV_PATH_UNKNOWN, false));


	// setup measure (always use negative LO offset)
	RF32SM->FindPin(pins2, RF_SETUP_MEASURE, true);
	RF32UserMeasureSetup->Write(ipins2, UTL_RF_USER_MEASURE_STRUCT(st.Task, RF_REFLECTED, level + st.DUTGain, frequency, UnsignedM1D(num_pins, 1), -if_frequency, RF32_VECTOR_FILTER_TYPE,
															FloatM1D(num_pins, RF32_VECTOR_FILTER_FREQUENCY), FloatM1D(num_pins, RF32_VECTOR_DIPLEXER_FREQUENCY), UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, RF_SYNC_MODE_SYNCHRONOUS, 
															RF_IF_PATH_AUTO, RF_RCV_PATH_UNKNOWN, false, false));

  // for all ports (both pins)
	RF32SM->FindPin(pins, RF_SETUP_MEASURE, true);
  utl_IPinMLIter	 i_pin1, i_pin2;
  for (i_pin1 = ipins1.Begin(), i_pin2 = ipins2.Begin() ; !i_pin1.End() ; i_pin1++, i_pin2++)
  {
    // get pin info
		RF_PORT port1 	 = (RF_PORT)(*i_pin1).GetBoardChannel();
		RF_PORT port2 	 = (RF_PORT)(*i_pin2).GetBoardChannel();
		int	instance1 = (*i_pin1).GetInstance();
		int	instance2 = (*i_pin2).GetInstance();

    // send to focus frequency file
    for (unsigned int index = 0 ; index < num_frequencies ; index++)
        UTLFocusFrequencySupport::AddFocusFreqData("RF_SETUP_VECTOR", (short unsigned int)(port1 < port2 ? port1 : port2), (short unsigned int)(port1 < port2 ? port2 : port1), (double)st.Frequency[index], (double)st.Level[(*i_pin1).GetSite()]);

    // cache data
    RF32VectorWait->SetCache(instance1, st.Wait);
    RF32VectorWait->SetCache(instance2, st.Wait);
  }

  // store local data
	m_capture_wait = data.samples / data.sample_rate * (st.Averages + 2);
	m_user_wait = st.Wait;
	m_level = level;
	m_dut_gain = st.DUTGain;
	m_pins = st.ForwardPins;
	m_if_frequency = if_frequency;
  RF32VectorMeasureReadData->m_frequencies = st.Frequency;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_VECTOR_MEASURE_READ_DATA::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_VECTOR_MEASURE_READ_DATA::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
  // debug
  if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_VECTOR_MEASURE_READ_DATA::Write()");

  // get reference to struct
  const UTL_RF_VECTOR_MEASURE_READ_STRUCT& st =(const UTL_RF_VECTOR_MEASURE_READ_STRUCT&) value;

	// save vector result type
  m_result_type = st.ResultType;
	m_data_mode = st.DataMode;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_USER_MEASURE_READ_DATA::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_USER_MEASURE_READ_DATA::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
  // debug
  if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_USER_MEASURE_READ_DATA::Write()");

  // get reference to struct
  const UTL_RF_USER_MEASURE_READ_STRUCT& st = (const UTL_RF_USER_MEASURE_READ_STRUCT&) value;

  // save frequencies and bandwidths
  m_bandwidths = st.Bandwidths;
  m_frequencies = st.Frequencies;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SET_USERCAL::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_SET_USERCAL::Write (const UTL_GENERIC_STRUCT& value) 
{
	//converts the given generic struct value into the USERCAL_STRUCT, then extracts the RFUserCal data
	userCal = ((const UTL_RF_SET_USERCAL_STRUCT&)value).data;

	return;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_TO_DSP_GAIN_OFFSET::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_TO_DSP_GAIN_OFFSET::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
  // debug
  if (RF32DebugActive) RF32_DEBUG("UTL_RF32_TO_DSP_PR_GAIN_OFFSET::Write()");

  // get reference to struct
  const UTL_RF_TO_DSP_GAIN_OFFSET_STRUCT& st = (const UTL_RF_TO_DSP_GAIN_OFFSET_STRUCT&) value;

  PinML awg_pins = RF32SM->GetAWGPins(st.ModulationMode, st.Tone);
  if(st.Type == UTL_VOID) // common mode offset
  {
      // set common mode offset
      const DSPOffsetModeM1D mode(awg_pins.GetNumPins(), DSPOffsetModeM(DSP_OFFSET_INTERNAL));
      RF32DSPPM->WriteProperty(UTL_DSP_PR_OFFSET_MODE, awg_pins, mode);
      const FloatM1D offset(awg_pins.GetNumPins(), st.Value[0]);
      RF32DSPPM->WriteProperty(UTL_DSP_PR_OFFSET, awg_pins, offset);    
  }
  else
  {
    switch(st.Type)
   {
     case DSP_ANALOG_GAIN:
     {
       const FloatM1D    myGain( awg_pins.GetNumPins(), st.Value[0]);

       RF32DSPPM->WriteProperty(UTL_DSP_PR_GAIN, awg_pins, 
                UTL_DSP_GAIN_STRUCT(UTL_DSP_GAIN_ANALOG_TASK, myGain));      
       break;
      
      }
      case DSP_DIGITAL_GAIN:
      {
       const FloatM1D    myGain( awg_pins.GetNumPins(), st.Value[0] );

        RF32DSPPM->WriteProperty(UTL_DSP_PR_GAIN, awg_pins, 
                UTL_DSP_GAIN_STRUCT(UTL_DSP_GAIN_DIGITAL_TASK, myGain));         
        break;
      
      }    

    }// switch   
  } //else
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SWEPT_1PORT_MEASURE_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// setup for a 1 port swept S-Parameter measurement
// . source uses path 19 (specific for vector)
// . measure uses a negative LO offset
// . 7MHz diplexer and 1MHz band pass filter are always selected
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_SWEPT_1PORT_MEASURE_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
  // debug
  if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_SWEPT_1PORT_MEASURE_SETUP::Write()");

  // get reference to struct
  const UTL_RF_SWEPT_MEASURE_STRUCT& st =(const UTL_RF_SWEPT_MEASURE_STRUCT&) value;


  // get # pins
  unsigned short num_pins = pins.GetNumPins();

  // initialize measure setup based on fixed frequency plan
  RF32_SWEPT_MEASURE_COMMON_SETTING sweptCommon = RF32_DATA::GetSweptMeasureCommonData();
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "SweptCommon Data: Rate %d, Samples %d, deci Ratio %d, Filter Freq %f, IF Freq %f\n",
	sweptCommon.sample_rate, sweptCommon.samples, sweptCommon.decimationRatio, sweptCommon.filterFrequency, sweptCommon.ifFreq);


  // make conversions
  FloatM1D level(num_pins, st.Level);
  FloatM1D frequency(num_pins, FloatM(st.StartFrequency));
  FloatM1D if_frequency(num_pins, sweptCommon.ifFreq);
  unsigned long frequencies = RF32_DATA::BuildSweptMeasureFrequencyPlan(st.StartFrequency, st.StopFrequency, st.FrequencyStep, m_measureFreqSet);
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "Number of frequencies in plan: %d, Size of measure freq set: %d\n",frequencies, m_measureFreqSet.size());

  // setup digitzer (2 loops per frequency)
  unsigned		  loops = 2 * m_measureFreqSet.size();
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "Loops: %d\n",loops);
  RF32DigMeasureSetup->Write(pins, UTL_RF_DIG_MEASURE_STRUCT(UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK, 
															   sweptCommon.samples, 
															   sweptCommon.sample_rate * sweptCommon.decimationRatio, 
															   sweptCommon.decimationRatio,
															   DSP_FILTER_LOW_PASS, 
															   sweptCommon.filterFrequency, 
															   st.Averages, 
															   RF_AVERAGE_UTP, 
															   RF_HIGH_PRECISION, 		//Precision
															   loops, 					//Loops
															   false, 					//Low Sampling
															   sweptCommon.ifFreq, 		//Carrier
															   RF_IF_FREQUENCY, 		//FrequencyType
															   0.0, 					//Frequency
															   true, 					//syncDDC
															   true, 					//UTPSync
															   true, 					//use Internal Trigger
															   DSP_CONVERTER_HIGH_SPEED)); // force 400MHz converter

  // setup source (always use path 19)
  RF32SourceSetup->Write(pins, UTL_RF_SOURCE_STRUCT(UTL_RF_SOURCE_PATH_TASK, 
													level, 
													frequency, 
													UTL_VOID, 
													UTL_VOID, 
													RF_PERFORMANCE_HIGH_LINEARITY, 
													RF_SRC_PATH_19,
													UTL_VOID));
	// AWG Setup

    FloatS filter = 100e6; // 100 MHz low pass filter
    FloatS Frequency = 209.7152e6/2; // sets the sample rate as well as freq
	FloatS Phase = 0.0;
    RFModulationModeS mode = RF_MODULATION_I;
	RFToneS tone = RF_TONE_1;
	StringS Wave = "SweptSAWGWave";
    //RF.DefineSineWaveform(Wave, pins, filter, FDDS, 0.0, mode);
		PinML awg_pins = RF32SM->GetAWGPins(RF_MODULATION_I, RF_TONE_1);
		//StringS rf_wave = RFGetWaveformName(Wave, mode, tone);
		StringS rf_wave = StringS(Wave + (mode == RF_MODULATION_I ? "__I" : "__Q") + (tone == RF_TONE_1 ? "" : "2"));

		RF32WM->Add(new UTL_DSP_SINE_WAVEFORM(rf_wave, awg_pins, 1.0, 0.0, Frequency, Phase, 4096));
		// look for waveform
		UTL_DSP_WAVEFORM* waveform = (UTL_DSP_WAVEFORM*)(RF32WM->FindWaveform(rf_wave));

		// if not found report error
		if (!waveform)
			UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "Waveform not found", UTL_VOID, NO_SITES, Wave, __FILE__, __LINE__);

		if (waveform)
		{
			waveform->SetSampleRate(Frequency);
			waveform->SetFilter(DSP_FILTER_LOW_PASS);
			waveform->SetFilterFrequency(filter);
			waveform->SetRange(1.0);
			waveform->SetLoopCount(0);
			//WaveformHWSetting[wave] = HWSetting(awg_pins, SamplingMode);
			//also, set sample rate on hardware
			RF32DSPPM->WriteProperty(UTL_DSP_PR_SAMPLE_RATE, awg_pins, FloatM1D(awg_pins.GetNumPins(), (double)Frequency));              
		}

    //RF.LoadWaveform(Wave, RF_TONE_1);
		BoolS Scaling = false;
		BoolS ApplyIQSkew = false;
		bool min_interpolation = false;
		bool zero_order_hold = false;
		RF32DSPPM->WriteProperty(UTL_DSP_PR_WAVEFORM_LOAD, awg_pins, 
								 UTL_DSP_WAVEFORM_LOAD_STRUCT(UTL_DSP_WAVEFORM_LOAD_TASK, 
															  waveform, UTL_VOID, 
															  Scaling, 
															  ApplyIQSkew,
															  min_interpolation, 
															  zero_order_hold));
    //RF.SelectWaveform(Wave, pins, mode);
		UnsignedS Offset = 0;
		UnsignedS Samples = 0;
		RF32WM->Select(waveform, awg_pins);
		waveform->SetSelection(Offset, Samples);
		RF32DSPPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, awg_pins, StringM1D(awg_pins.GetNumPins(), rf_wave));

	// need to connect, enable and start the AWG
	//RF.ConnectAWG(awg_pins, mode);

	   if (RF32SM->SelectPin (RF32SM->GetCurrentPin(RF_SETUP_SOURCE), RF_SETUP_SOURCE, true))
		  {
			// enables generator modulation
			//RFPropertyManager->WriteProperty (UTL_RF_PR_MODULATION, Pins, BoolM1D(Pins.GetNumPins(), true));
			for (utl_IPinMLIter i_pin = pins.Begin() ; !i_pin.End() ; ++i_pin)
				 RF32Modulation->SetCache((*i_pin).GetInstance(), true);
	      }  	

		  BoolM1D mod(pins.GetNumPins(), true);
		  RF32Modulation->Write(pins, mod);

		  // start AWG
//		  RF32DSPPM->WriteProperty(UTL_DSP_PR_START, awg_pins, 1);

  // setup measure (always use negative LO offset)
  RF32UserMeasureSetup->Write(pins, UTL_RF_USER_MEASURE_STRUCT(st.Task, 
															   RF_INCIDENT, 				// mode
															   level, 						// level
															   frequency, 					// frequency
															   UnsignedM1D(num_pins, 1), 	// harmonic
															   -if_frequency, 				// lo_offset
															   RF_FILTER_LOW_PASS,			// filter type
															   FloatM1D(num_pins, 100e6), 	// filter freq
															   FloatM1D(num_pins, 200e6), 	// diplexer freq
															   UTL_VOID, 					// occupied BW
															   RF_PERFORMANCE_HIGH_LINEARITY, 
															   RF_SYNC_MODE_SYNCHRONOUS,
															   RF_IF_PATH_THRU, 
															   RF_RCV_PATH_UNKNOWN, 
															   false));						// scalar


//  // for all ports (both pins)
//  UTL_RF_SETUP_PIN* p_pin = RF32SM->FirstPin();
//
//  // Preset AWG Analog gain & offset to minimize effect of settling time delay
//  do 
//  {
//	  PinML rfPinML = p_pin->GetPins();
//
//    FloatM1D iCalGain;
//	  FloatM1D           iCalOffset;
//	  RF_MODULATION_MODE modulationMode = RF_MODULATION_I;
//	  RF_TONE tone = RF_TONE_1;
//
//	  // loop through the RF pins
//	  utl_IPinML rfPins = UTL_GetInternalPinML(rfPinML);
//	  for (utl_IPinMLIter i_pin = rfPins.Begin(); !i_pin.End(); i_pin++)
//	  {
//      bool calSuccess = true;
//      ;
//		  // get pin info
//		  RF_PORT port      = (RF_PORT)(*i_pin).GetInstance();
//		  SITE    rfPinSite = (*i_pin).GetSite();
//		  RF_GENERATOR    generatorNum = p_pin->GetGenerator(port, tone);
//
//      if (RF32DebugActive)
//        RF32_DEBUG(RF_DEBUG_INFO, "RF Port %d, Site %d, Gen %d\n", port, rfPinSite, generatorNum);
//      int numAwgPins = awg_pins.GetNumPins();
//      iCalGain.Resize(numAwgPins, UTL::SV_CONTENT_KEEP);
//      iCalOffset.Resize(numAwgPins, UTL::SV_CONTENT_KEEP);
//
//      utl_IPinML iAwgPins = UTL_GetInternalPinML(awg_pins);
//
//      // Loop through the AWG pins
//      for (utl_IPinMLIter pinItr = iAwgPins.Begin(); !pinItr.End(); ++pinItr)
//      {
//        SITE site = (*pinItr).GetSite();
//        unsigned pinIndex = (*pinItr).GetPinIndex();
//        if (RF32DebugActive)
//          RF32_DEBUG(RF_DEBUG_INFO, "AWG Site %d, Pin Index %d\n", site, pinIndex);
//        FloatS sigFreq = RF32FrequencyTone1->GetCache(port);
//
//        if (rfPinSite == site)
//        {
//          // convert filter frequency to RF_AWG_FILTER_x
//          RFAwgFilterS awghsbFilter;
//          if ((sweptCommon.filterFrequency <= 10e6))
//            awghsbFilter = RFAwgFilterS(RF_AWG_FILTER_1);
//          else if (sweptCommon.filterFrequency <= 50e6)
//            awghsbFilter = RFAwgFilterS(RF_AWG_FILTER_2);
//          else if (sweptCommon.filterFrequency <= 100e6)
//            awghsbFilter = RFAwgFilterS(RF_AWG_FILTER_3);
//          else
//            awghsbFilter = RFAwgFilterS(RF_AWG_FILTER_4);
//
//          // read the calfile and retrieve AWG modulation calfactors
//          double* awgCalFactors = RF32ReadCalFactors->Get(RF32_AWG_MODULATION, RF32_BRICK_PORT(port), (int)generatorNum, (int)awghsbFilter, 0, 0, 0, 0, 0, (double)sigFreq);
//
//          if (awgCalFactors)
//          {
//            if (RF32DebugActive)
//              RF32_DEBUG(RF_DEBUG_INFO, "Retrieved awgCalfactor for port: %d, gen: %d, filter freq: %f, filter: %d, freq: %fMHz, Mod Mode: %d, tone: %d, site: %d, pinIndex: %d\n",
//                         (int)port, (int)generatorNum, (double)sweptCommon.filterFrequency, (int)awghsbFilter, (double)sigFreq / 1e6, (int)modulationMode, (int)tone, (int)site, pinIndex);
//            iCalGain[site][pinIndex] = awgCalFactors[0];
//            iCalOffset[site][pinIndex] = awgCalFactors[2];
//          }
//          else
//          {
//            if (RF32DebugActive)
//              RF32_DEBUG(RF_DEBUG_INFO, "No awgCalfactors found for port: %d, gen: %d, filter freq: %f, filter: %d, freq: %fMHz, Mod Mode: %d, tone: %d, site: %d, pinIndex: %d\n",
//                         (int)port, (int)generatorNum, (double)sweptCommon.filterFrequency, (int)awghsbFilter, (double)sigFreq / 1e6, (int)modulationMode, (int)tone, (int)site, pinIndex);
//            calSuccess = false;
//          }
//        }  //	if ( rfPinSite == site )
//      }  // loop thru awghsbPins
//
//      // if calfactors are successfully read in, write them to AWG
//      if (calSuccess)
//      {
//        // set analog gain
//        FloatM1D awgGainSB(numAwgPins, 0.67);
//        RF32DSPPM->WriteProperty(UTL_DSP_PR_GAIN, awg_pins, UTL_DSP_GAIN_STRUCT(UTL_DSP_GAIN_DIGITAL_TASK, awgGainSB));
//        RF32DSPPM->WriteProperty(UTL_DSP_PR_GAIN, awg_pins, UTL_DSP_GAIN_STRUCT(UTL_DSP_GAIN_ANALOG_TASK, iCalGain));
//
//        // set offset mode
//        RF32DSPPM->WriteProperty(UTL_DSP_PR_OFFSET_MODE, awg_pins, DSPOffsetModeM1D(awg_pins.GetNumPins(), DSPOffsetModeM(DSP_OFFSET_INTERNAL)));
//
//        // set offset voltage
//        RF32DSPPM->WriteProperty(UTL_DSP_PR_OFFSET, awg_pins, iCalOffset);
//      }
//    }
//  }
//  while (p_pin = RF32SM->NextPin());
//
//
//  RF32DSPPM->WriteProperty(UTL_DSP_PR_CONNECT, awg_pins,
//                           UTL_DSP_CONNECT_STRUCT(UTL_DSP_CONNECT_TASK, DSPConnectPathM1D(awg_pins.GetNumPins(), DSP_TO_COAX2), DSP_MODE_SE, CONNECT_REPLACE));

  // for all ports
  utl_IPinMLIter	 i_pin;
  for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
  {
    // get pin info
    RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();

    // send to focus frequency file
    UTLFocusFrequencySupport::AddFocusFreqData("RF_SETUP_SWEPT", port, st.StartFrequency, st.StopFrequency, st.Level[(*i_pin).GetSite()]);
  }

  // store local data
//  m_capture_wait = (double)(((double)sweptCommon.samples / (double)sweptCommon.sample_rate) * ((unsigned)st.Averages) * 1.2);
//  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "m_capture_wait: %0.3f uS\n", m_capture_wait * 1e6);
  m_level = level;
  m_startFreq = st.StartFrequency;
  m_stopFreq =  st.StopFrequency;
  m_freqStep =  st.FrequencyStep;
  m_if_frequency = if_frequency;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SWEPT_2PORT_MEASURE_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_SWEPT_2PORT_MEASURE_SETUP::Write (const utl_IPinML& ipins1, const UTL_GENERIC_STRUCT& value) 
{
  // debug
  if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_SWEPT_2PORT_MEASURE_SETUP::Write()");

  // get reference to struct
  const UTL_RF_SWEPT_MEASURE_STRUCT& st =(const UTL_RF_SWEPT_MEASURE_STRUCT&) value;

  // get # frequencies
  unsigned long num_frequencies = RF32_DATA::BuildSweptMeasureFrequencyPlan(st.StartFrequency, st.StopFrequency, st.FrequencyStep, m_measureFreqSet);
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "Number of frequencies in plan: %d, Size of measure freq set: %d\n",num_frequencies, m_measureFreqSet.size());

  // initialize measure setup based on fixed frequency plan
  RF32_SWEPT_MEASURE_COMMON_SETTING sweptCommon = RF32_DATA::GetSweptMeasureCommonData();

  // get all pins
  PinML pins1 = RF32SM->GetCurrentPin(RF_SETUP_MEASURE);
  PinML pins2 = st.ForwardPins;
  utl_IPinML ipins2 = UTL_GetInternalPinML(pins2);
  ipins2.SetFilter(utl_HWAttr(RF32DRV->HWTypeRF32));
  PinML pins = pins1 + pins2;
  RF32SM->FindPin(pins, RF_SETUP_MEASURE, true);
  m_dig_pins = RF32SM->GetDIGPins();
  utl_IPinML ipins = UTL_GetInternalPinML(pins);
  unsigned short num_pins = pins1.GetNumPins();

  // make conversions
  FloatM1D level(num_pins, st.Level);
  FloatM1D frequency(num_pins, FloatM(st.StartFrequency));
  FloatM1D if_frequency(num_pins, sweptCommon.ifFreq);

  // setup digitzer
  unsigned		  loops 			= 4 * m_measureFreqSet.size();
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "Loops: %d\n",loops);
  unsigned 		  wait				= (unsigned) st.Wait;

  RF32DigMeasureSetup->Write(ipins, UTL_RF_DIG_MEASURE_STRUCT(UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK, 
															   sweptCommon.samples, 
															   sweptCommon.sample_rate * sweptCommon.decimationRatio, 
															   sweptCommon.decimationRatio, 
															   DSP_FILTER_LOW_PASS, 
															   sweptCommon.filterFrequency, 
															   st.Averages, 
															   RF_AVERAGE_UTP, 
															   RF_HIGH_PRECISION, 		//Precision
															   loops, 					//Loops
															   false, 					//Low Sampling
															   sweptCommon.ifFreq, 	    //Carrier
															   RF_IF_FREQUENCY, 		//FrequencyType
															   0.0, 					//Frequency
															   true, 					//syncDDC
															   true, 					//UTPSync
															   true,					//use Internal Trigger
															   DSP_CONVERTER_HIGH_SPEED)); // force 400MHz converter

  // setup source (always use path 19)
  RF32SourceSetup->Write(ipins1, UTL_RF_SOURCE_STRUCT(UTL_RF_SOURCE_PATH_TASK, 
													level, 
													frequency, 
													UTL_VOID, 
													UTL_VOID, 
													RF_PERFORMANCE_HIGH_LINEARITY, 
													RF_SRC_PATH_19,
													UTL_VOID));

  RF32SourceSetup->Write(ipins2, UTL_RF_SOURCE_STRUCT(UTL_RF_SOURCE_PATH_TASK, 
													level, 
													frequency, 
													UTL_VOID, 
													UTL_VOID, 
													RF_PERFORMANCE_HIGH_LINEARITY, 
													RF_SRC_PATH_19,
													UTL_VOID));
	// AWG Setup

    FloatS filter = 100e6; // 100 MHz low pass filter
    FloatS Frequency = 209.7152e6/2; //102.4e6; // sets the sample rate as well as freq
	FloatS Phase = 0.0;
    RFModulationModeS mode = RF_MODULATION_I;
	RFToneS tone = RF_TONE_1;
	StringS Wave = "SweptS2PAWGWave";

    //RF.DefineSineWaveform(Wave, pins, filter, FDDS, 0.0, mode);
		PinML awg_pins = RF32SM->GetAWGPins(RF_MODULATION_I, RF_TONE_1);
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "awg pins: %d, %s",awg_pins.GetNumPins(), (const char *)awg_pins.GetText() );
		//StringS rf_wave = RFGetWaveformName(Wave, mode, tone);
		StringS rf_wave = StringS(Wave + (mode == RF_MODULATION_I ? "__I" : "__Q") + (tone == RF_TONE_1 ? "" : "2"));

		RF32WM->Add(new UTL_DSP_SINE_WAVEFORM(rf_wave, awg_pins, 1.0, 0.0, Frequency, Phase, 4096));
		// look for waveform
		UTL_DSP_WAVEFORM* waveform = (UTL_DSP_WAVEFORM*)(RF32WM->FindWaveform(rf_wave));

		// if not found report error
		if (!waveform)
			UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "Waveform not found", UTL_VOID, NO_SITES, Wave, __FILE__, __LINE__);

		if (waveform)
		{
			waveform->SetSampleRate(Frequency);
			waveform->SetFilter(DSP_FILTER_LOW_PASS);
			waveform->SetFilterFrequency(filter);
			waveform->SetRange(1.0);
			waveform->SetLoopCount(0);
			//WaveformHWSetting[wave] = HWSetting(awg_pins, SamplingMode);
			//also, set sample rate on hardware
			RF32DSPPM->WriteProperty(UTL_DSP_PR_SAMPLE_RATE, awg_pins, FloatM1D(awg_pins.GetNumPins(), (double)Frequency));              
		}

    //RF.LoadWaveform(Wave, RF_TONE_1);
		BoolS Scaling = false;
		BoolS ApplyIQSkew = false;
		bool min_interpolation = false;
		bool zero_order_hold = false;
		RF32DSPPM->WriteProperty(UTL_DSP_PR_WAVEFORM_LOAD, awg_pins, 
								 UTL_DSP_WAVEFORM_LOAD_STRUCT(UTL_DSP_WAVEFORM_LOAD_TASK, 
															  waveform, UTL_VOID, 
															  Scaling, 
															  ApplyIQSkew,
															  min_interpolation, 
															  zero_order_hold));
    //RF.SelectWaveform(Wave, pins, mode);
		UnsignedS Offset = 0;
		UnsignedS Samples = 0;
		RF32WM->Select(waveform, awg_pins);
		waveform->SetSelection(Offset, Samples);
		RF32DSPPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, awg_pins, StringM1D(awg_pins.GetNumPins(), rf_wave));

	// need to connect, enable and start the AWG
	//RF.ConnectAWG(awg_pins, mode);

//		RF32DSPPM->WriteProperty(UTL_DSP_PR_CONNECT, awg_pins,
//                           UTL_DSP_CONNECT_STRUCT(UTL_DSP_CONNECT_TASK, DSPConnectPathM1D(awg_pins.GetNumPins(), DSP_TO_COAX2), DSP_MODE_SE, CONNECT_REPLACE));

		  if (RF32SM->SelectPin (RF32SM->GetCurrentPin(RF_SETUP_SOURCE), RF_SETUP_SOURCE, true))
		  {
			// enables generator modulation
			//RFPropertyManager->WriteProperty (UTL_RF_PR_MODULATION, Pins, BoolM1D(Pins.GetNumPins(), true));
			for (utl_IPinMLIter i_pin = ipins.Begin() ; !i_pin.End() ; ++i_pin)
				 RF32Modulation->SetCache((*i_pin).GetInstance(), true);
	      }  	

		  BoolM1D mod(pins.GetNumPins(), true);
		  RF32Modulation->Write(ipins, mod);

		// start AWG
//		RF32DSPPM->WriteProperty(UTL_DSP_PR_START, awg_pins, 1);

	// setup measure (always use negative LO offset)
	RF32SM->FindPin(pins1, RF_SETUP_MEASURE, true);
	RF32UserMeasureSetup->Write(ipins1, UTL_RF_USER_MEASURE_STRUCT(st.Task, 
																   RF_INCIDENT, 
																   level, 
																   frequency, 
																   UnsignedM1D(num_pins, 1), 
																   -if_frequency, 
																   RF_FILTER_LOW_PASS,
															       FloatM1D(num_pins, 100e6), 
																   FloatM1D(num_pins, 200e6), 
																   UTL_VOID, 
																   RF_PERFORMANCE_HIGH_LINEARITY, 
																   RF_SYNC_MODE_SYNCHRONOUS, 
															       RF_IF_PATH_THRU, 
																   RF_RCV_PATH_UNKNOWN, 
																   false));


	// setup measure (always use negative LO offset)
	RF32SM->FindPin(pins2, RF_SETUP_MEASURE, true);
	RF32UserMeasureSetup->Write(ipins2, UTL_RF_USER_MEASURE_STRUCT(st.Task, 
																   RF_REFLECTED, 
																   level, 
																   frequency, UnsignedM1D(num_pins, 1), 
																   -if_frequency, 
																   RF_FILTER_LOW_PASS,
															       FloatM1D(num_pins, 100e6), 
																   FloatM1D(num_pins, 200e6), 
																   UTL_VOID, 
																   RF_PERFORMANCE_HIGH_LINEARITY, 
																   RF_SYNC_MODE_SYNCHRONOUS, 
															       RF_IF_PATH_THRU, 
																   RF_RCV_PATH_UNKNOWN, 
																   false));

//  // for all ports (both pins)
//  RF32SM->FindPin(pins, RF_SETUP_MEASURE, true);
//  UTL_RF_SETUP_PIN* p_pin = RF32SM->FirstPin();
//
//  // Preset AWG Analog gain & offset to minimize effect of settling time delay
//  do 
//  {
//	  PinML rfPinML = p_pin->GetPins();
//
//    FloatM1D iCalGain;
//	  FloatM1D           iCalOffset;
//	  RF_MODULATION_MODE modulationMode = RF_MODULATION_I;
//	  RF_TONE tone = RF_TONE_1;
//
//	  // loop through the RF pins
//	  utl_IPinML rfPins = UTL_GetInternalPinML(rfPinML);
//	  for (utl_IPinMLIter i_pin = rfPins.Begin(); !i_pin.End(); i_pin++)
//	  {
//      bool calSuccess = true;
//      ;
//		  // get pin info
//		  RF_PORT port      = (RF_PORT)(*i_pin).GetInstance();
//		  SITE    rfPinSite = (*i_pin).GetSite();
//		  RF_GENERATOR    generatorNum = p_pin->GetGenerator(port, tone);
//
//      if (RF32DebugActive)
//        RF32_DEBUG(RF_DEBUG_INFO, "RF Port %d, Site %d, Gen %d\n", port, rfPinSite, generatorNum);
//      int numAwgPins = awg_pins.GetNumPins();
//      iCalGain.Resize(numAwgPins, UTL::SV_CONTENT_KEEP);
//      iCalOffset.Resize(numAwgPins, UTL::SV_CONTENT_KEEP);
//
//      utl_IPinML iAwgPins = UTL_GetInternalPinML(awg_pins);
//
//      // Loop through the AWG pins
//      for (utl_IPinMLIter pinItr = iAwgPins.Begin(); !pinItr.End(); ++pinItr)
//      {
//        SITE site = (*pinItr).GetSite();
//        unsigned pinIndex = (*pinItr).GetPinIndex();
//        if (RF32DebugActive)
//          RF32_DEBUG(RF_DEBUG_INFO, "AWG Site %d, Pin Index %d\n", site, pinIndex);
//        FloatS sigFreq = RF32FrequencyTone1->GetCache(port);
//
//        if (rfPinSite == site)
//        {
//          // convert filter frequency to RF_AWG_FILTER_x
//          RFAwgFilterS awghsbFilter;
//          if ((sweptCommon.filterFrequency <= 10e6))
//            awghsbFilter = RFAwgFilterS(RF_AWG_FILTER_1);
//          else if (sweptCommon.filterFrequency <= 50e6)
//            awghsbFilter = RFAwgFilterS(RF_AWG_FILTER_2);
//          else if (sweptCommon.filterFrequency <= 100e6)
//            awghsbFilter = RFAwgFilterS(RF_AWG_FILTER_3);
//          else
//            awghsbFilter = RFAwgFilterS(RF_AWG_FILTER_4);
//
//          // read the calfile and retrieve AWG modulation calfactors
//          double* awgCalFactors = RF32ReadCalFactors->Get(RF32_AWG_MODULATION, RF32_BRICK_PORT(port), (int)generatorNum, (int)awghsbFilter, 0, 0, 0, 0, 0, (double)sigFreq);
//
//          if (awgCalFactors)
//          {
//            if (RF32DebugActive)
//              RF32_DEBUG(RF_DEBUG_INFO, "Retrieved awgCalfactor for port: %d, gen: %d, filter freq: %f, filter: %d, freq: %fMHz, Mod Mode: %d, tone: %d, site: %d, pinIndex: %d\n",
//                         (int)port, (int)generatorNum, (double)sweptCommon.filterFrequency, (int)awghsbFilter, (double)sigFreq / 1e6, (int)modulationMode, (int)tone, (int)site, pinIndex);
//            iCalGain[site][pinIndex] = awgCalFactors[0];
//            iCalOffset[site][pinIndex] = awgCalFactors[2];
//          }
//          else
//          {
//            if (RF32DebugActive)
//              RF32_DEBUG(RF_DEBUG_INFO, "No awgCalfactors found for port: %d, gen: %d, filter freq: %f, filter: %d, freq: %fMHz, Mod Mode: %d, tone: %d, site: %d, pinIndex: %d\n",
//                         (int)port, (int)generatorNum, (double)sweptCommon.filterFrequency, (int)awghsbFilter, (double)sigFreq / 1e6, (int)modulationMode, (int)tone, (int)site, pinIndex);
//            calSuccess = false;
//          }
//        }  //	if ( rfPinSite == site )
//      }  // loop thru awghsbPins
//
//      // if calfactors are successfully read in, write them to AWG
//      if (calSuccess)
//      {
//        // set analog gain
//        RF32DSPPM->WriteProperty(UTL_DSP_PR_GAIN, awg_pins, UTL_DSP_GAIN_STRUCT(UTL_DSP_GAIN_ANALOG_TASK, iCalGain));
//
//        // set offset mode
//        RF32DSPPM->WriteProperty(UTL_DSP_PR_OFFSET_MODE, awg_pins, DSPOffsetModeM1D(awg_pins.GetNumPins(), DSPOffsetModeM(DSP_OFFSET_INTERNAL)));
//
//        // set offset voltage
//        RF32DSPPM->WriteProperty(UTL_DSP_PR_OFFSET, awg_pins, iCalOffset);
//      }
//    }
//  }
//  while (p_pin = RF32SM->NextPin());

  utl_IPinMLIter	 i_pin1, i_pin2;
  for (i_pin1 = ipins1.Begin(), i_pin2 = ipins2.Begin(); !i_pin1.End(); i_pin1++, i_pin2++)
  {
    // get pin info
    RF_PORT port1	= (RF_PORT)(*i_pin1).GetBoardChannel();
    RF_PORT port2	= (RF_PORT)(*i_pin2).GetBoardChannel();

    // send to focus frequency file
    UTLFocusFrequencySupport::AddFocusFreqData("RF_SETUP_SWEPT", (short unsigned int)(port1 < port2 ? port1 : port2), 
											                     (short unsigned int)(port1 < port2 ? port2 : port1), 
											                     (double)st.StartFrequency, 
											                     (double)st.StopFrequency, 
											                     (double)st.Level[(*i_pin1).GetSite()]);

    // cache data
    RF32VectorWait->SetCache((*i_pin1).GetInstance(), wait);
    RF32VectorWait->SetCache((*i_pin2).GetInstance(), wait);
  }

  // store local data
//	m_capture_wait = (double)(((double)sweptCommon.samples / (double)sweptCommon.sample_rate) * st.Averages * 1.2);
//	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "m_capture_wait: %0.3f uS\n", m_capture_wait * 1e6);
	m_user_wait = wait;
	m_level = level;
	m_startFreq = st.StartFrequency;
	m_stopFreq =  st.StopFrequency;
	m_freqStep =  st.FrequencyStep;
	m_dut_gain = st.DUTGain;
	m_pins = pins2;
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO,"%d Forward pins. First pin name: %s\n", m_pins.GetNumPins(), (const char *)m_pins.GetText());
	m_if_frequency = if_frequency;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RF32_PR_SWEPT_MEASURE_READ_DATA::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_RF32_PR_SWEPT_MEASURE_READ_DATA::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
  // debug
  if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_SWEPT_MEASURE_READ_DATA::Write()");

  // get reference to struct
  const UTL_RF_SWEPT_MEASURE_READ_STRUCT& st =(const UTL_RF_SWEPT_MEASURE_READ_STRUCT&) value;
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_INFO, "   Type: %d, Mode %d\n", (int)st.ResultType, (int)st.DataMode);

  // save vector result type
  m_result_type = st.ResultType;
  m_data_mode = st.DataMode;
}

void UTL_RF32_PR_OVERLAY_CONTROL::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	using namespace LTXC;
	// debug
	if (RF32DebugActive) RF32_DEBUG("UTL_RF32_PR_OVERLAY_CONTROL::Write()");

	// get reference to struct
	UTL_RF_OVERLAY_CONTROL_STRUCT& overlayStruct = (UTL_RF_OVERLAY_CONTROL_STRUCT&)value;

        if (overlayStruct.Task == UTL_RF_OVERLAY_LO_PASS_THRU_TASK) {
                // turn on SBC Clock
                RF32HW->EnableSBCClock();
                LTXC::Cosmos::BitMask brickMask;
                utl_IPinMLIter i_pin;
                for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
                {
                        // pin info
                        RF_PORT port 	 = (RF_PORT)(*i_pin).GetBoardChannel();
                        RF_BRICK brick = RF32_BRICK_PORT(port);
                        if (overlayStruct.TaskFlag && !brickMask[brick]) { // Only write once for each brick
                            RF32HW->GetMuxModule(brick, RF_MODULE_3)->SetInput(RF_MUX_HMM, 31.75); //Connects J5 to J6 and DSAs to max atten
                        }
                        brickMask += brick;
                }                                
                // turn off SBC Clock
                RF32HW->DisableSBCClock();
        } else if (overlayStruct.Task == UTL_RF_OVERLAY_CAL_CHECK_TASK)
	    {
		// figure out if we have up to date cal for each pin passed in
		utl_IPinMLIter iPin;
		int mySlot(-1);
		bool slotIsValid(false);
		utl_IRWBoolM1DIter iValue(overlayStruct.CalIsValid, iPin);
		for (iPin = pins.Begin(); !iPin.End(); ++iPin)
		{
		    if (iPin->GetBoardSlot() != mySlot)
		    {
		        mySlot = iPin->GetBoardSlot();
		        Core::InstrCal *myCal(Core::InstrCal::findCalTable(mySlot));
		        slotIsValid = (myCal != 0) ? myCal->isValid() : false;
		    }

		    *(iValue) &= slotIsValid;
		}
	    }
}
