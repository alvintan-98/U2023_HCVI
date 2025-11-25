#include "hmm_measure.h"
#include "hmm_hardware.h"
#include "hmm_module.h"
#include "hmm_driver.h"
#include "hmm_cache_manager.h"
#include "UTLXferProperty.h"
#include "dev/UTLRFSupport.h"
#include "dev/UTLRFSetupManager.h"
#include "dev/UTLPropertyManager.h"
#include "dev/UTLFocusFrequencySupport.h"
#include "config/xseries_hmm/HMM_HardwareDefines.h"

using namespace mmWave_HMM;
using namespace UTL;
using namespace LTXC;
using namespace LTXC::Xseries;

namespace
{
    UTL_RF_SETUP_MANAGER &setupMan(*UTL_RF_SETUP_MANAGER::GetRFSetupManager());

    int _Bin(const unsigned int samples, const double rate, const double if_frequency, const double lo_frequency)
    {
        double frequency = if_frequency - lo_frequency;
        signed int bin = (signed int)(fmod(fabs(frequency), rate / 2.0) / (rate / samples));
        if ((signed int)(fabs(frequency) / (rate / 2.0)) % 2)
            bin = samples / 2 - bin;
        bin *= (signed int)(frequency / fabs(frequency));
        return bin;
    }


	HMM_CACHE_MANAGER &cacheMan(HMM_CACHE_MANAGER::get());
}

UTL_HMM_PR_USER_MEASURE_SETUP::UTL_HMM_PR_USER_MEASURE_SETUP( UTL_RF_PR property_id
															, UTL_PROPERTY_DESCRIPTION description
															, const UTL::XferPropInfo::Helper &xferHelper
															) : Xfer_PROPERTY_STRUCT_PINML(
																  property_id
		               										  	, description
															  	, xferHelper
															  	)
															, m_if_path(RF_IF_PATH_AUTO) {}

//----------------------------------------------------------------------------------------------------------------------------------
bool UTL_HMM_PR_USER_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    bool status(false);
    const bool extended(setupMan.IsMeasureExtended());

    if (false == extended)
    {
		return XferPinBaseType::Validate(pins, value);
    }

    // get reference to struct
	const UTL_RF_USER_MEASURE_STRUCT& st = (const UTL_RF_USER_MEASURE_STRUCT&)value;

	// check if valid stored path when in locked mode
	if (st.Path == RF_RCV_PATH_UNKNOWN)
    {
		for (utl_IPinMLIter  i_pin = pins.Begin(); !i_pin.End(); i_pin++)
        {
			if (cacheMan.PathMode->GetCache((*i_pin).GetInstance()) == RF_PATH_LOCKED && cacheMan.ReceivePath->GetCache((*i_pin).GetInstance()) == RF_RCV_PATH_UNKNOWN)
			{


				UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unlock path before setting the measure", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
				return false;
			}
        }
    }

    status = true;

	// validate mode
	if (!(cacheMan.MeasureMode->Validate(pins, RFMeasureModeM1D(pins.GetNumPins(), RFMeasureModeM(st.Mode)))))
		return false;

	// validate level
	if (!(cacheMan.MeasureLevel->Validate(pins, st.Level)))
		return false;

	// validate frequency
	if (!(cacheMan.MeasureFrequency->Validate(pins, st.Frequency)))
		return false;

	// validate LO offset
	if (!(cacheMan.LOOffset->Validate(pins, st.LOOffset)))
		return false;

	// validate harmonic
	if (!(cacheMan.Harmonic->Validate(pins, st.Harmonic)))
		return false;

	// validate filter type
	if (!(st.FilterType == UTL_VOID))
                if (!(cacheMan.FilterType->Validate(pins, RFFilterTypeM1D(pins.GetNumPins(), RFFilterTypeM(st.FilterType)))))
                        return false;

        // validate filter frequency
	if (!(st.FilterFrequency == UTL_VOID))
                if (!(cacheMan.FilterFrequency->Validate(pins, st.FilterFrequency)))
                        return false;

        // validate diplexer frequency
	if (!(st.DiplexerFrequency == UTL_VOID))
		if (!(cacheMan.DiplexerFrequency->Validate(pins, st.DiplexerFrequency)))
			return false;

		// validate occupied bandwidth
	if (!(st.OccupiedBandwidth == UTL_VOID))
		if (!(cacheMan.OccupiedBandwidth->Validate(pins, st.OccupiedBandwidth)))
			return false;

	// validate harmonic against measure mode
	if (st.Mode != RF_REFLECTED && st.Harmonic > 1)
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Harmonic measurements only valid with RF_REFLECTED measure mode", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
		return false;
	}

    // handle it here
    if ((st.Harmonic * st.Frequency) > 18e9) // no configs handle measures over 18GHz
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RF measurements over 18GHz are not supported", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
        return false;
    }

    if ((st.Harmonic * st.Frequency) < 8e9) // Extended measures are not valid < 8GHz
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "RF measurements under 8GHz are not supported with setup RF_MEASURE_EXTENDED", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
        return false;
    }

    return status;
}

void UTL_HMM_PR_USER_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	HMM_DRIVER &driver(HMM_DRIVER::get());
	std::ostream &logger(driver.GetDebugLog());
    const bool extended(setupMan.IsMeasureExtended());

    if (false == extended)
    {
        // let RF handle it
		Xfer_PROPERTY_STRUCT_PINML::Write(pins, value);
        return;
    }

    // handle it here
    	// debug
	if (driver.IsDebugActive()) logger<<"UTL_RF32_PR_USER_MEASURE_SETUP::Write()";

	HMM_HARDWARE &hardware(HMM_HARDWARE::get());

	// turn on SBC Clock
    hardware.EnableSBCClock();

	// get reference to struct
	const UTL_RF_USER_MEASURE_STRUCT& st = (const UTL_RF_USER_MEASURE_STRUCT&)value;

	// save measure type
	cacheMan.MeasureStart->SetTask(st.Task);

	// save for prepare
	m_if_path = st.IFPath;

	// check some conditions
	bool is_vector = (st.Task == UTL_RF_VECTOR_1PORT_MEASURE_SETUP_TASK || st.Task == UTL_RF_VECTOR_2PORT_MEASURE_SETUP_TASK );
	bool is_swept = (st.Task == UTL_RF_SWEPT_1PORT_MEASURE_SETUP_TASK || st.Task == UTL_RF_SWEPT_2PORT_MEASURE_SETUP_TASK );
	bool is_noise = (st.Task == UTL_RF_NOISE_TERMINATION_MEASURE_SETUP_TASK || st.Task == UTL_RF_NOISE_YFACTOR_MEASURE_SETUP_TASK);
	if (driver.IsDebugActive(HMM_DEBUG_INFO)) logger<<"VECTOR MEASURE: "<<(is_vector ? "TRUE" : "FALSE")<< std::endl;
	if (driver.IsDebugActive(HMM_DEBUG_INFO)) logger<<"SWEPT MEASURE: "<<(is_swept ? "TRUE" : "FALSE")<<std::endl;
	if (driver.IsDebugActive(HMM_DEBUG_INFO)) logger<<"NOISE MEASURE: "<<(is_noise ? "TRUE" : "FALSE")<<std::endl;

	// save frequency (checks for scalar in validate)
	SiteIter si = ActiveSites.Begin();
	double frequency = st.Frequency[*si][0];

	if (driver.IsDebugActive(HMM_DEBUG_INFO)) logger<<"EXTENDED MEASURE: TRUE"<<std::endl;

	// program LO generator
	unsigned short harmonic = st.Harmonic[*(ActiveSites.Begin())][0];
	double lo_freq = frequency * harmonic;
	double lo_offset = st.LOOffset[*(ActiveSites.Begin())][0];
	HMM_LO_DATA lo_data;
	lo_data = HMM_HARDWARE::get().getLoGenerator()->SetupLOGenerator(lo_offset, lo_freq);

	if (driver.IsDebugActive(HMM_DEBUG_INFO))
    {
        std::streamsize oldWidth(logger.width());
        std::streamsize oldPrecision(logger.precision());
        logger<<"LO GENERATOR:: FREQ=";
        logger.width(10);
        logger.precision(6);
        logger<<std::fixed<<lo_freq/1e9<<"GHz";
        logger<<"  OFFSET=";
        logger.width(12);
        logger.precision(6);
        logger<<std::fixed<<lo_offset/1e6<<"MHz"<<std::endl;
        logger.width(oldWidth);
        logger.precision(oldPrecision);
    }

	// We need to create a map of HMM chans which are being used or not and terminate unused ports
	const HMM_BRICK *hmmBrick = hardware.getHmm();
	
    const int numHmmModules = hmmBrick->numMsbModules();
    bool hmmChanUsed[4][2] = { { false, false }, { false, false }, { false, false }, { false, false } };

    // We need to create a map of HMM chans which are being used and terminate unused ports
    for (utl_IPinMLIter i_pin = pins.Begin(); !i_pin.End(); i_pin++)
    {
        const int modId = HMM_HARDWARE_DEFINES::instanceToHwModIdx((*i_pin).GetInstance());
        
        const int modChan = HMM_HARDWARE_DEFINES::instanceToHwModChan((*i_pin).GetInstance());
        hmmChanUsed[modId - RF_MODULE_1][modChan - RF_PORT_1] = true;
    }

	for (int module = 1; module <= numHmmModules; module++)
    {
        HMM_MODULE* hmmModule = hardware.getHmm()->getPortModule(module);
        if (NULL != hmmModule)
        {
            bool resetMap[2] = { !hmmChanUsed[module - 1][0], !hmmChanUsed[module - 1][1] };
            if (resetMap[0] || resetMap[1])
                hmmModule->ResetPort(resetMap);
        }
    }

        // Call pass through property to call RF32HW->GetMuxModule(brick, RF_MODULE_3)->SetInput(RF_MUX_HMM, 31.75)
        cacheMan.OverlayControl->Write(pins, UTL_RF_OVERLAY_CONTROL_STRUCT(UTL_RF_OVERLAY_LO_PASS_THRU_TASK, true));

	// loop pins
    utl_IPinML dig_pins;
	utl_IPinMLIter i_pin, i_dig_pin;

	dig_pins = UTL_GetInternalPinML(setupMan.GetDIGPins());
	i_dig_pin = dig_pins.Begin();

	utl_IRFloatM1DIter i_level(st.Level, i_pin);
	for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
	{
		// get pin info
		SITE site = (*i_pin).GetSite();
		int instance = (*i_pin).GetInstance();
		RF_PORT  modId 	  = (RF_PORT)HMM_HARDWARE_DEFINES::instanceToHwModIdx(instance);
		HMM_MODULE *module = (HMM_MODULE *)(hmmBrick->getPortModule(modId));
		unsigned short pin_index = (*i_pin).GetPinIndex();
                int calIndex(HMM_HARDWARE::hmmPinToCalPort(*i_pin));

		// calculate filter frequencies based on occupied bandwidth if applicable
		double filter_frequency, diplexer_frequency = 0.0, occupied_bandwidth = 0.0;
		RF_FILTER_TYPE filter_type;
		if (!(st.OccupiedBandwidth == UTL_VOID))
		{
			// if LO offset is < occupied bandwidth / 2.0 there would be spectral foldover in the IF (can be used for IMD3 testing to compress IF bandwidth)
			occupied_bandwidth = st.OccupiedBandwidth[site][pin_index];
			double highest_signal_frequency = fabs(st.LOOffset[*(ActiveSites.Begin())][0]) + occupied_bandwidth / 2.0;
            filter_frequency = (highest_signal_frequency <= 50e6 ? 50e6 : highest_signal_frequency <= 200e6 ? 200e6 : 800e6);
            filter_type = RF_FILTER_LOW_PASS;
		}
		else
		{
			filter_frequency = st.FilterFrequency[site][pin_index];
            filter_frequency = (filter_frequency <= 50e6 ? 50e6 : filter_frequency <= 200e6 ? 200e6 : 800e6);
            filter_type = RF_FILTER_LOW_PASS;

		}
		RF_PORT_DIPLEXER diplexer = HMM_HARDWARE::GetRcvDiplexer(diplexer_frequency);
		RF_PORT_FILTER filter = HMM_HARDWARE::GetRcvFilter(filter_frequency);

		// get digitizer info (index and filter)
		int dig_filter = 0;
		bool dig_hi_adc = false;
		double dig_filter_frequency = cacheMan.FilterFrequency->GetCache(instance);
		dig_filter = (dig_filter_frequency == 150e6 ? 1 : (dig_filter_frequency == 300e6 ? 2 : 0));
		dig_filter = (diplexer == RF_PORT_DIPLEXER_200MHZ && filter == RF_PORT_FILTER_LP_200MHZ ? dig_filter : 0);
		dig_hi_adc = cacheMan.ConverterRate->GetCache(instance) > 250e6;
		
		i_dig_pin++;

		// compute measure frequency based on fundamental freq and harmonic #
		double msr_frequency = frequency * harmonic;

		// consider level offset to determinne actual level
		double level_offset = 0.0;
		if (st.Scalar)
			level_offset = cacheMan.MeasureLevelOffset->GetCache(instance);
		double level = (*i_level) + level_offset;
		// define path (if not given)
		bool locked = (cacheMan.PathMode->GetCache(instance) == RF_PATH_LOCKED);
		RF_RCV_PATH path = st.Path;
        path = RF_RCV_PATH_HMM_HARM;
		locked = false;

		// define msb amplifier/opamp path (use amplifier if above 70MHz) // change to use if diplexer_frequency > 50e6 and filter_frequency > 50e6
		unsigned short amp = 0;
		amp = (st.IFPath == RF_IF_PATH_AUTO ? ((diplexer_frequency > 50e6) && (filter_frequency > 50e6) ? 1 : 0) : (st.IFPath == RF_IF_PATH_THRU ? 0 : 1));

		// degub info
		if (driver.IsDebugActive(HMM_DEBUG_INFO)) logger<<"PATH="<<path<<" DIPL="<<diplexer<<" FILT="<<filter<<" AMPL="<<amp
                                                    <<" (MODE="<<((unsigned int)st.Mode)<<"ISVECTOR="<<is_vector<<"LEVEL="<<level<<" FREQ="<<frequency
                                                    <<" MEASFREQ="<<msr_frequency<<" HARM="<<harmonic<<" LOCKED="<<locked<<")"<<std::endl;

		// hardware gains
		double rf_gain = 0.0, if_gain = 0.0, if_response = 0.0, if_dsa_gain = 0.0, if_dsa_gain_cache = 0.0;
		double if_det_slope_offset[2] = { 1.0, 0.0 };

		//Read HMM Calfactors if not using Nominal and if this pin maps to an installed HMM Module
		if (!(cacheMan.NominalCalFactor->GetCache() & HMM_NOMINAL_CAL_FACTOR_ALL) && !(cacheMan.NominalCalFactor->GetCache() & RF_NOMINAL_CAL_FACTOR_ALL_MSR))
		{
			double* hmm_harm_rf = cacheMan.ReadCalFactors->Get(HMM_HARMONIC_MEASURE_RF_PATH_GAIN, calIndex, 0, 0, 0, 0, 0, 0, 0, msr_frequency);
			double* hmm_path_delta = cacheMan.ReadCalFactors->Get(HMM_HARMONIC_MEASURE_IF_PATH_DELTA_GAIN, calIndex, RF_DSA_0_00_dB, filter, 0, 0, 0, 0, 0, 0.0); //Initial with DSA 0. We will read again after computing nominal DSA setting
			double* hmm_freq_delta = cacheMan.ReadCalFactors->Get(HMM_HARMONIC_MEASURE_IF_FREQUENCY_DELTA_GAIN, calIndex, filter, dig_hi_adc ? 1 : 0, 0, 0, 0, 0, 0, lo_data.if_frequency);
			if (hmm_harm_rf && hmm_path_delta && hmm_freq_delta)
			{
				rf_gain = hmm_harm_rf[0];
				//hmm_path_delta_gain = hmm_path_delta[0];
				if_response = hmm_freq_delta[0];
				if_dsa_gain = (st.Performance == RF_PERFORMANCE_HIGH_LINEARITY ? 4.0 : 9.0) - (level + rf_gain + hmm_path_delta[0]) - if_response;
				if_dsa_gain = (if_dsa_gain > -1.0 ? -1.0 : (if_dsa_gain < -31.75 ? -31.75 : if_dsa_gain));
				RF_DSA dsa = (RF_DSA)((unsigned short)(-if_dsa_gain * 4.0));
				hmm_path_delta = cacheMan.ReadCalFactors->Get(HMM_HARMONIC_MEASURE_IF_PATH_DELTA_GAIN, calIndex, dsa, filter, 0, 0, 0, 0, 0, 0.0);
				if_gain = hmm_path_delta[0];
				if (st.Performance == RF_PERFORMANCE_HIGH_LINEARITY)
					if_dsa_gain_cache = 4.0 - (level + rf_gain);
				else
					if_dsa_gain_cache = 9.0 - (level + rf_gain);
				if (driver.IsDebugActive(HMM_DEBUG_INFO)) logger<<"CALFACTOR HMM MSR: Level:"<<level
																<<" PATH(RFModule "<<modId<<", dsa "<<dsa<<", flt "<<filter
																<<", if_freq "<<lo_data.if_frequency<<", dig_hi "
																<<(dig_hi_adc ? "true" : "false")<<" rf_gain="
																<<rf_gain<<", if_gain="<<if_gain<<", if_response "
																<<if_response<<std::endl;
			}
		}
		// degub info
		if (driver.IsDebugActive(HMM_DEBUG_INFO)) logger<<"CALFACTOR MSR: RF="<<rf_gain<<" IF="<<if_gain<<" DSA="<<if_dsa_gain<<std::endl;

        // setup module
        RF_HMM_IF_FILTER IFfilt;
		if  (filter_frequency <= 50e6)
			IFfilt = RF_HMM_IF_FILTER_50MHz;
		else if (filter_frequency <= 200e6)
			IFfilt = RF_HMM_IF_FILTER_200MHz;
		else
			IFfilt = RF_HMM_IF_FILTER_BYPASS; 
        module->EnableHarmonicMeasure(-if_dsa_gain, IFfilt, (instance & 1) ? RF_PORT_2 : RF_PORT_1);

		// cache data
		cacheMan.MeasureMode->SetCache(instance, st.Mode);
		cacheMan.MeasureLevel->SetCache(instance, *i_level);
		cacheMan.MeasureFrequency->SetCache(instance, frequency);
		cacheMan.Harmonic->SetCache(instance, harmonic);
		cacheMan.LOOffset->SetCache(instance, lo_data.offset);
		cacheMan.IFFrequency->SetCache(instance, lo_data.if_frequency);
		cacheMan.LOFrequency->SetCache(instance, lo_data.frequency);
		cacheMan.FilterType->SetCache(instance, filter_type);
		cacheMan.FilterFrequency->SetCache(instance, filter_frequency);
		cacheMan.DiplexerFrequency->SetCache(instance, diplexer_frequency);
		cacheMan.OccupiedBandwidth->SetCache(instance, occupied_bandwidth);
		cacheMan.ReceivePath->SetCache(instance, path);

		int bin = 0;
		if (cacheMan.DownConversionRead->GetCache(instance))
			bin = 0;
		else
			bin = _Bin(cacheMan.Samples->GetCache(instance), cacheMan.SampleRate->GetCache(instance), lo_data.if_frequency, cacheMan.DigLOFrequency->GetCache(instance));

		cacheMan.Bin->SetCache(instance, bin);
		cacheMan.Gain->SetCache(instance, rf_gain);
		cacheMan.CalFactor->SetCache(instance, -(rf_gain + if_gain));
		cacheMan.IFGain->SetCache(instance, if_gain);
		cacheMan.IFResponse->SetCache(instance, if_response);
		cacheMan.IFDetSlope->SetCache(instance, if_det_slope_offset[0]);
		cacheMan.IFDetOffset->SetCache(instance, if_det_slope_offset[1]);
		cacheMan.IFDSAGain->SetCache(instance, if_dsa_gain_cache);
		cacheMan.DecimationRatioRead->SetCache(instance, 1);
		cacheMan.DownConversionRead->SetCache(instance, false);
		cacheMan.UnderSamplingFactor->SetCache(instance, 1);

		// send to focus frequency file
		UTLFocusFrequencySupport::AddFocusFreqData("RF_SETUP_MEASURE", calIndex, frequency * harmonic, *i_level);
	}

	// cache no pin based properties
	cacheMan.MeasurePerformance->SetCache(st.Performance);
	cacheMan.SyncMode->SetCache(st.SyncMode);

	// turn off SBC Clock
    HMM_HARDWARE::get().DisableSBCClock();

	// hardware dump
	if (driver.IsDebugActive()) HMM_HARDWARE::get().dump(Core::HWContext::getCurrentThreadHWContext(), std::cout);

    return;
}
