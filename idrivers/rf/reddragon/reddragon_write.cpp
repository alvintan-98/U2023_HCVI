/*************************************************************************\
* (c) Copyright 2019-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// reddragon_write.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// /vobs/idrivers
#include "rf/reddragon/reddragon.h"
#include "rf/reddragon/reddragon_properties.h"
#include "rf/reddragon/reddragon_background.h"
#include "support_lib/rf/rf_properties.h"
#include "support_lib/rf/rf_math.h"
#include "support_lib/rf/rfLicenseSupport.h"
#include "support_lib/reddragon_support/idriver/RedDragonSupport.h"
#include "stgcore/licensing/server/InstanceContext.h"

// unison
#include <UTLSerMapIterSupport.h>
#include "dev/UTLFocusFrequencySupport.h"
#include "support_lib/reddragon_support/idriver/RedDragonSupport.h"
#include "support_lib/rf/rf_overlay_callback.h" // for insertion loss

#include "dev/UTL_ModelSupport.h"
#include "cosmlib/exception/BaseException.h"
#include "cosmlib/numeric/EngValue.h"
#include "cosmlib/thread_support/FutureData.h"
#include "UTLRFDSPRecorderSupport.h"

// cal support
#include "instrument_generic/caldata/CalDataCharacterizer.h"

// c++
#include <cmath>
#include <vector>
#include <tuple>

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace LTXC;
using namespace REDDRAGON;

namespace {
    // REDDRAGON number of licenses acquired
    RFS::LicenseSupport HBF400("HBF400");
    RFS::LicenseSupport WDSP1P25G("WDSP1P25G");
    RFS::LicenseSupport WDSP2P5G("WDSP2P5G");
    RFS::LicenseSupport RDSRCSPLIT("RDSRCSPLIT");
    RFS::LicenseSupport RDSRC8P5G("RDSRC8P5G");
    RFS::LicenseSupport RDMEAS8P5G("RDMEAS8P5G");

    void dumpPinSRec(const utl_PinSRec &pRec)
    {
         std::cout << "pinInfo instance = " << pRec.GetInstance()
                   << " slot = " << pRec.GetBoardSlot() 
                   << " chan = " << pRec.GetBoardChannel() 
                   << " site = " << pRec.GetSite()
                   << " resource = " << pRec.GetResource()
                   << std::endl;
    }
 
    //--------------------------------------------------------------------------

    // Get the max capture time per trigger
    double GetMaxCaptureTimePerTrigger(const PinML &digPins, bool isDdc, bool isUtpSync, unsigned long samples, unsigned averages, double effectiveSampleRate)
    {
        unsigned const numDigPins(digPins.GetNumPins());
        UTL_DSP_CALC_CAPTURE_TIME_STRUCT calcCaptureTimeStruct(isDdc, isUtpSync, samples, averages, effectiveSampleRate);
        calcCaptureTimeStruct.DigitizerCaptureTimeSec.Resize(numDigPins, 0.0);
        REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_CALC_CAPTURE_TIME, digPins, calcCaptureTimeStruct);

        // Get the max capture time
        double maxCaptureTime(0.0);
        const utl_IPinML& i_digPins(UTL_GetInternalPinML(digPins));
        utl_IPinMLIter i_digPins_itr;
        utl_IRFloatM1DIter i_time(calcCaptureTimeStruct.DigitizerCaptureTimeSec, i_digPins_itr);
        for (i_digPins_itr = i_digPins.Begin(); !i_digPins_itr.End(); ++i_digPins_itr)
            maxCaptureTime = std::max(maxCaptureTime, *i_time);
        return maxCaptureTime;
    }

    // Set GainControl to BYPASS and DSA values to Max Attenuation.
    // This is so we won't overrange the digitizers when setting up the RF for measurements
    void SetGainToBypassAndDsaToMaxAttenuation(Core::HWContext &hwc, RF_PORT_RCV_MODE mode, RF_BRICK brick, RF_PORT port)
    {
        // All DSAs set to maximum [DUT DSA, Vector DSA on coupler legs, IF DSA, MSB DSA)
        // All Gain Blocks set to bypass [2 stages of gain in RF]
        // Just want to set to bypass and max for scalar as to not affect source setups
        if (mode == RF_PORT_RCV_MODE_SCALAR) {
            const double maxAttenuation(31.75);
            const RF_PORT_GAIN bypassGain(RF_PORT_GAIN_OFF); // BYPASS

            REDDRAGON_RFBRICK *getBrick = REDDRAGONHW->GetBrick(brick);
            if (getBrick)
                getBrick->setIFDSA(hwc, REDDRAGON_PORT_MOD(port), maxAttenuation); // msb dsa_1 thru dsa_4

            REDDRAGON_PORT_MODULE *getPortMod = REDDRAGONHW->GetPortModule(port);
            if (getPortMod)
                getPortMod->setPortMaxAttenBypass(hwc, REDDRAGON_PORT_MOD_PORT(port), bypassGain);
        }
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_DIG_MEASURE_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_DIG_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// debug
	if (REDDRAGONDebugActive)
		REDDRAGON_DEBUG("UTL_REDDRAGON_PR_DIG_MEASURE_SETUP::Write()");

	// get reference to struct
	const UTL_RF_DIG_MEASURE_STRUCT& st = (const UTL_RF_DIG_MEASURE_STRUCT&)value;

	// get digs pins
	PinML dig_pins = REDDRAGONSM->GetDIGPins();
	unsigned short const num_pins = dig_pins.GetNumPins();

	// check for down conversion
	bool ddc = (st.Task == UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK);
    if (REDDRAGONDebugActive)
		REDDRAGON_DEBUG(RF_DEBUG_INFO, "DDC enabled? %d", ddc);

	// calculate actual sample rate
	UTL_DSP_CLOCK_PARAMS_STRUCT st_clock_params(st.SampleRate, st.DecimationRatio, st.Samples, ddc, REDDRAGONSM->IsSwept());
	REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_CLOCK_PARAMS, dig_pins, st_clock_params);

	if (!REDDRAGONHW->IsDigWDSP())
	// clear readback parameters
		REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_READ_SETUP, dig_pins, UTL_DSP_READ_SETUP_STRUCT(UTL_DSP_READ_SETUP_TASK, 1, 0.0, 0.0, 1, st_clock_params.ComputedModulo));

	// check ADC license	
      unsigned short const num_channels(num_pins * ActiveSites.GetNumSites());

  if (!REDDRAGONHW->IsDigWDSP()) { // Hummingbird
      // stgcore::Licensing::InstanceContext ctx { stgcore::Licensing::InstanceContext::Mode::PerSession };
      stgcore::Licensing::InstanceContext ctx { stgcore::Licensing::InstanceContext::Mode::PerSession };
	    // TODO (ref. SPR 181347) - need to check for converter_rate > 250000000(or RD limit) (RD requires HF ADC)?
      unsigned numHBF400License = HBF400.CheckAndAcquireLicenses(num_channels > 4 ? 2 : 1);
      
      if (num_channels > 4 && numHBF400License < 2) {
          std::stringstream ss;
          ss << "Two 400Mhz ADC license instances are required to use 400Mhz in more than four channels.";
          ss << " This feature requires 2 HBF400 licenses.";
          ss << " " << numHBF400License << " HBF400 licenses acquired.";
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, ss.str().c_str(), UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
          return;
      }
      else if (num_channels <= 4 && numHBF400License < 1) {
          std::stringstream ss;
          ss << "No license found for 400MHz ADC.";
          ss << " This feature requires 1 HBF400 licenses.";
          ss << " " << numHBF400License << " HBF400 licenses acquired.";
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, ss.str().c_str(), UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
          return;
      }
  }
  else { // WDSP
    
    // if sampleRate above 250MHz then need WDSP1P25G or WDSP2P5G license per 4channels
    // if sampleRate above 1.25Ghz then need WDSP2P5G license per 4channels
    
    const double RATE250M(250.0e6);
    const double RATE1250M(1.25e9);
    
    unsigned numWDSP1P25GLicense(0);
    unsigned numWDSP2P55GLicense(0);
    
    double rate250MComplex = ddc ? (RATE250M / 2.0) : RATE250M;
    double rate1250MComplex = ddc ? (RATE1250M / 2.0) : RATE1250M;
    // The "WDSP1P25G" license can be used for sample rates between 250MHz and 1.25GHz
    if ((rate250MComplex < st_clock_params.ComputedSampleRate) && (st_clock_params.ComputedSampleRate <= rate1250MComplex)) {
        stgcore::Licensing::InstanceContext ctx { stgcore::Licensing::InstanceContext::Mode::PerSession };
        numWDSP1P25GLicense = WDSP1P25G.CheckAndAcquireLicenses((num_channels > 4 ? 2 : 1));
    }
    
    // The "WDSP2P5G" license can be used for sample rates between 250MHz and 1.25GHz instead of the "WDSP1P25" license
    // and the "WDSP2P5G" license is needed for sample rates above 1.25GHz
    if (((rate250MComplex < st_clock_params.ComputedSampleRate) && (st_clock_params.ComputedSampleRate <= rate1250MComplex) && (numWDSP1P25GLicense == 0)) || 
        (rate1250MComplex < st_clock_params.ComputedSampleRate)) {
        stgcore::Licensing::InstanceContext ctx { stgcore::Licensing::InstanceContext::Mode::PerSession };
        numWDSP2P55GLicense = WDSP2P5G.CheckAndAcquireLicenses((num_channels > 4 ? 2 : 1));
    }

    // Check for WDSP1P25G or WDSP2P5G license if sampleRate between 250M and 1.25G (including 1.25G)
    if ((rate250MComplex < st_clock_params.ComputedSampleRate) && (st_clock_params.ComputedSampleRate <= rate1250MComplex)) {
      
      if (num_channels > 4) {
        if ((numWDSP1P25GLicense < 2) && (numWDSP2P55GLicense < 2)) {
            std::stringstream ss;
            ss << "Two 1.25GHz sample rate license instances or two 2.5GHz sample rate license instances are required to use greater than 250MHz for more than four channels.";
            ss << " This feature requires 2 WDSP1P25G or 2 WDSP2P5G licenses.";
            ss << " " << numWDSP1P25GLicense << " WDSP1P25G and " << numWDSP2P55GLicense << " WDSP2P5G licenses acquired.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, ss.str().c_str(), UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
            return;
        }
      }
      else {
        if ((numWDSP1P25GLicense < 1) && (numWDSP2P55GLicense < 1)) {
            std::stringstream ss;
            ss << "No license found for greater than 250MHz sample rate.";
            ss << " This feature requires 1 WDSP1P25G or 1 WDSP2P5G license.";
            ss << " " << numWDSP1P25GLicense << " WDSP1P25G and " << numWDSP2P55GLicense << " WDSP2P5G licenses acquired.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, ss.str().c_str(), UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
            return;
        }
      }
    }
    // Check for WDSP2P5G license if sampleRate is greater than 1.25G
    else if (rate1250MComplex < st_clock_params.ComputedSampleRate) {
      
      if (num_channels > 4) {
        if (numWDSP2P55GLicense < 2) {
            std::stringstream ss;
            ss << "Two 2.5GHz sample rate license instances are required to use greater than 1.25GHz for more than four channels.";
            ss << " This feature requires 2 WDSP2P5G licenses.";
            ss << " " << numWDSP2P55GLicense << " WDSP2P5G licenses acquired.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, ss.str().c_str(), UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
            return;
        }
      }
      else {
        if (numWDSP2P55GLicense < 1) {
            std::stringstream ss;
            ss << "No license found for greater than 1.25GHz sample rate.";
            ss << " This feature requires 1 WDSP2P5G license. ";
            ss << " " << numWDSP2P55GLicense << " WDSP2P5G licenses acquired.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, ss.str().c_str(), UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
            return;
        }
      }
    }
  }

	// loop pins and create waveforms
	FloatS filter_frequency = st.FilterFrequency;
	StringM1D waves(num_pins);
	for (unsigned short pin_index = 0; pin_index < num_pins; ++pin_index)
	{
		// look for waveform, if not found, create one
		StringS wave = "__REDDRAGON_" + dig_pins[pin_index].GetName();
		UTL_DSP_ARBITRARY_WAVEFORM* waveform = new UTL_DSP_ARBITRARY_WAVEFORM(wave, dig_pins[pin_index], ddc ? UTL_COMPLEX : UTL_REAL);
		REDDRAGONWM->Add(waveform);
        
		// set waveform parameters
		waveform->SetSampleRate(st_clock_params.ComputedSampleRate);
		if (REDDRAGONHW->IsDigWDSP() && st.Samples< WDSP_MIN_SAMPLES)
            waveform->SetPoints(WDSP_MIN_SAMPLES);
		else
            waveform->SetPoints(st.Samples);
		waveform->SetUTPAverages(st.AverageMode == RF_AVERAGE_UTP ? st.Averages : UnsignedM(1));
		waveform->SetLoopCount(st.Loops);
		waveform->SetRange(1.0);
		waveform->SetFilterFrequency(st.FilterFrequency);

        // Set filter type and frequency based on which digitizer we have.
        // HB has bandpass filters so program them.
        // WDSP doesn't have filters so use the MSB Module filters.
        if (REDDRAGONHW->IsDigWDSP())
        {
            // Bypass all types that aren't LOW_PASS.
            // If filter_type is DSP_FILTER_LOW_PASS then use filter_frequency to set the filter on the MSB module.
            waveform->SetFilter((DSP_FILTER_TYPE)st.FilterType == DSP_FILTER_LOW_PASS ? DSP_FILTER_BYPASS : (DSP_FILTER_TYPE)st.FilterType);
            if (st.FilterType != DSP_FILTER_LOW_PASS)
               filter_frequency = FloatS(0.0);
        }
        else
        {
            waveform->SetFilter(st.FilterType == DSP_FILTER_LOW_PASS ? DSP_FILTER_BYPASS : (DSP_FILTER_TYPE)st.FilterType);
            if (st.FilterType != DSP_FILTER_BANDPASS)
                filter_frequency = FloatS(1e9);
        }
        
		waveform->SetDecimationRatio(st_clock_params.ComputedDecimationRatio);
		waveform->SetSelection(0, 0);

		// select waveform
		REDDRAGONWM->Select(waveform, dig_pins[pin_index]);

		// save waveform name
		waves.SetValue(pin_index, wave);
	}

	// send selected waveform names to the physical driver
	REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, dig_pins, waves);

	// set precision
	bool low_precision = (st.Precision == RF_LOW_PRECISION || st.Precision == UTL_VOID);
	if (st.Precision == UTL_VOID && st.AverageMode == RF_AVERAGE_UTP && st.Averages > 1)
		low_precision = false;
	REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_LOW_PRECISION_MODE, dig_pins, BoolM1D(num_pins, low_precision));

	// set under sampling
	REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_LOW_SAMPLING_MODE, dig_pins, BoolM1D(num_pins, BoolM(st.LowSampling)));

	// set down conversion   
    FloatM if_frequency(0.0);
    FloatM lo_frequency(0.0);
    FloatM carrier_frequency(st.Carrier);
    
    if (ddc)
    {
    
        //since these values are FloatM's, we need to loop through every site     
        for (SiteIter si = ActiveSites.Begin(); !si.End(); ++si)
        {
            SITE curSite = *si;
            /*
                DDC - FrequencyType == RF_LO_FREQUENCY
                
                Goal here is to make sure the passed in LO frequency is what the digitizer uses to compute the tuning word.
                This is not straightforward because the RF driver passes in a Carrier and IF instead. The Logic Below will make sure
                the passed in Carrier and IF will yield the user-given LO frequency (except for a negative carrier, which will result
                in the LO being the negative equivalent of the user LO)
                
                Examples (MHz):                  
                
                //   <----------Input--------->   <--------Output---------------->
                //   Carrier FreqType Frequency   DIG-Carrier    DIG-IF    DIG_LO
                // 1.    300       LO       200           300       100       200
                // 2.    300       LO      -200          -300      -100      -200
                // 3.   -300       LO       200          -300      -100      -200
                // 4.   -300       LO      -200           300       100       200
                // 5.    300       LO         0           300       300         0
            
            */
            if (st.FrequencyType == RF_LO_FREQUENCY)
            {
                if (st.Frequency[curSite] < 0) 
                {
                    if_frequency[curSite] = MATH.Abs(st.Frequency[curSite]) - MATH.Abs(st.Carrier[curSite]);
                
                    carrier_frequency[curSite] = carrier_frequency[curSite] * -1;
                    if (carrier_frequency[curSite] > 0) //if carrier is + after *= -1, we have 2 negatives passed, make if freq negative
                    {
                        if_frequency[curSite] = if_frequency[curSite] * -1;
                    }
                }
                else
                {
                    if_frequency[curSite] = MATH.Abs(st.Carrier[curSite]) - MATH.Abs(st.Frequency[curSite]);
                    
                    if (carrier_frequency[curSite] < 0) //if carrier is negative, flip
                        if_frequency[curSite] = if_frequency[curSite] * -1;
                }
            }
            /* DDC - FrequencyType == RF_IF_FREQUENCY
            
                First, calculate the expected LO frequency based on the Carrier and IF passed by the user,
                using the equations below provided by Jim M.
                
                Then, since DigHB takes in a Carrier and IF, algebra is done to derive an 'updated' IF
                that will give the calculated LO value at the Dig driver. This essentially means that
                the carrier (+ or -) will determine whether to perform an spectral inversion, while the IF
                will determine any offset from 0Hz. In general, the calculated new IF is either the exact
                user value, or that value * -1, but it depends on whether the passed in IF and Carrier are
                positive or negative.
                
                Examples (MHz):
                
                //   <----------Input--------->   <--------Output---------------->
                //   Carrier FreqType Frequency   DIG-Carrier    DIG-IF    DIG_LO
                // 1.    300       IF        50           300        50       250
                // 2.    300       IF       -50           300       -50       350
                // 3.   -300       IF        50          -300       -50      -250
                // 4    -300       IF       -50          -300        50      -350
                // 5.    300       IF         0           300         0       300
            
            */
            else 
            {                                                      
                if (st.Frequency[curSite] < 0)
                    lo_frequency[curSite] = MATH.Abs(carrier_frequency[curSite]) + MATH.Abs(st.Frequency[curSite]);
                else
                    lo_frequency[curSite] = MATH.Abs(carrier_frequency[curSite]) - MATH.Abs(st.Frequency[curSite]);
                
                if (carrier_frequency[curSite] < 0)
                    lo_frequency[curSite] = lo_frequency[curSite] * -1;
                
                // derive updated if_frequency that will give the DigHB driver the lo_frequency
                // calculated above
                if_frequency[curSite] = carrier_frequency[curSite] - lo_frequency[curSite];
    
            }
        
        } //end site loop
        
    } // end ddc
    	
	REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, dig_pins, UTL_DSP_DOWNCONVERSION_STRUCT(ddc ? UTL_DSP_DOWNCONVERSION_ENABLE_TASK : UTL_DSP_DOWNCONVERSION_DISABLE_TASK, FloatM1D(num_pins, carrier_frequency), FloatM1D(num_pins, if_frequency)));

	// set UTP sync mode
	REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_ENABLE_UTP_SYNC, dig_pins, BoolM1D(num_pins, BoolM(st.UTPSync)));

	// set DDC sync mode
	REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_SYNCHRONIZE_DDC, dig_pins, BoolM1D(num_pins, BoolM(ddc && st.SyncDDC)));

    // set XSeg sync
    DSPSyncModeS mySyncMode = st.SyncMode != UTL_VOID ? st.SyncMode : DSPSyncModeS(DSP_SYNC_CHANNEL_ON);
    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_SYNC_MODE, dig_pins, DSPSyncModeM1D(num_pins, DSPSyncModeM(mySyncMode)));

	// set internal trigger
	UTL_DSP_TRIGGER_CONNECT_TASK_ENUM task = (st.UseInternalTrigger && (st.Loops > 1) ? UTL_DSP_TRIGGER_CONNECT_INTERNAL_TASK : UTL_DSP_TRIGGER_DISCONNECT_TASK);
	REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, dig_pins, UTL_DSP_TRIGGER_CONNECT_STRUCT(task, DSP_TRIGGER_START, DSP_TRIGGER_RISING, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));

	// connect to coax
	BoolM1D coax_a = REDDRAGONSM->GetDIGSystemCoax();
	utl_IPinMLIter i_pin;
	utl_IPinML idig_pins = UTL_GetInternalPinML(dig_pins);
	DSPConnectPathM1D connect_path(num_pins);
	utl_IRWEnumM1DIter i_connect_path(connect_path, i_pin);
	utl_IRBoolM1DIter i_coax_a(coax_a, i_pin);
	for (i_pin = idig_pins.Begin(); !i_pin.End(); ++i_pin)
	{
		*i_connect_path = (*i_coax_a ? DSP_TO_COAX2 : DSP_TO_COAX1);
		if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "  DIG: CHANNEL=%d INSTANCE=%d COAX=%d\n", (*i_pin).GetBoardChannel(), (*i_pin).GetInstance(), *i_connect_path == DSP_TO_COAX2 ? 2 : 1);
	}
	REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_CONNECT, dig_pins, UTL_DSP_CONNECT_STRUCT(UTL_DSP_CONNECT_TASK, connect_path, DSPConnectModeS(DSP_MODE_SE), ConnectMethodS(CONNECT_REPLACE)));
	DSPConverterSelectionS const &dspConverterS = REDDRAGON_DATA::GetDSPConverter();
	REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_CONVERTER_SELECTION, dig_pins, DSPConverterSelectionM1D(num_pins, DSPConverterSelectionM(dspConverterS)));

	// loop pins
	for (i_pin = pins.Begin(); !i_pin.End(); ++i_pin)
	{
		// get pin info
		SITE site = (*i_pin).GetSite();
		int instance = (*i_pin).GetInstance();

		// cache data
		REDDRAGONSampleRate->SetCache(instance, st_clock_params.ComputedSampleRate[site]);
		REDDRAGONSamples->SetCache(instance, st.Samples);
		REDDRAGONResolutionBandwidth->SetCache(instance, st_clock_params.ComputedSampleRate[site] / st.Samples);
		REDDRAGONDigFilterFrequency->SetCache(instance, filter_frequency);
		REDDRAGONAverages->SetCache(instance, st.Averages);
		REDDRAGONAverageMode->SetCache(instance, st.AverageMode);
		REDDRAGONPrecision->SetCache(instance, low_precision ? RF_LOW_PRECISION : RF_HIGH_PRECISION);
		REDDRAGONDownConversion->SetCache(instance, ddc);
		REDDRAGONLowSampling->SetCache(instance, st.LowSampling);
		REDDRAGONCarrier->SetCache(instance, ddc ? (double)st.Carrier[site] : 0.0);
		REDDRAGONLoops->SetCache(instance, st.Loops);
		REDDRAGONDigLOFrequency->SetCache(instance, lo_frequency[site]);
		REDDRAGONDigIFFrequency->SetCache(instance, if_frequency[site]);
		REDDRAGONConverterRate->SetCache(instance, st_clock_params.ComputedConverterRate[site]);
		REDDRAGONDecimationRatio->SetCache(instance, st_clock_params.ComputedDecimationRatio[site]);
		REDDRAGONBin->SetCache(instance, ddc ? 0 : RFS::MATH::Bin(st.Samples, st_clock_params.ComputedSampleRate[site], REDDRAGONIFFrequency->GetCache(instance), lo_frequency[site]));
        }

	// save local data
	m_averages = st.Averages;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_ENVELOPE_POWER::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_ENVELOPE_POWER::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// debug
	if (REDDRAGONDebugActive)
		REDDRAGON_DEBUG("UTL_REDDRAGON_PR_ENVELOPE_POWER::Write()");

	// get reference to struct
	const UTL_RF_ENVELOPE_POWER_STRUCT& st = (const UTL_RF_ENVELOPE_POWER_STRUCT&)value;

	// get digs pins
	PinML dig_pins = REDDRAGONSM->GetDIGPins();
	unsigned short const num_pins = dig_pins.GetNumPins();

	// send to digitizer
	REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_WINDOW, dig_pins, st.Window);
	REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_HOLD, dig_pins, st.Hold);
	REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_RATIO, dig_pins, st.Ratio);
	REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_SET, dig_pins, BoolM1D(num_pins, true));
	if (REDDRAGONDebugActive) {
		REDDRAGON_DRIVER::getDebugLog() << "UTL_REDDRAGON_PR_ENVELOPE_POWER::Write() WINDOW:" << st.Window << " HOLD: " << st.Hold << " RATIO:" <<  st.Ratio << std::endl;
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_GENERATOR_COMMAND::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_GENERATOR_COMMAND::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    // debug
    if (REDDRAGONDebugActive)
        REDDRAGON_DEBUG("UTL_REDDRAGON_PR_GENERATOR_COMMAND::Write()");

    // get reference to struct
    const UTL_RF_GENERATOR_COMMAND_STRUCT& st = (const UTL_RF_GENERATOR_COMMAND_STRUCT&)value;

    bool    firstResponse = true;
    StringM response;   
    BackGroundMgr &bgMgr(BackGroundMgr::get());

    utl_IPinMLIter i_pin;
    if (st.Task == UTL_RF_GENERATOR_COMMAND_TASK) {
        int genMask(0);
        unsigned taskId(bgMgr.getNextTaskSequenceId());
    
        for (i_pin = pins.Begin(); !i_pin.End(); ++i_pin) {
            RF_PORT port = (RF_PORT)i_pin->GetBoardChannel();

            // define generator # based on setup mode
            RF_GENERATOR generator = (st.External == RF_SOURCE_EXTERNAL) ? RF_GENERATOR_2 : (REDDRAGONSM->IsSource() ? REDDRAGONSM->GetGenerator(port, st.Tone) : RF_GENERATOR_5);
            RFGenWrapper *gWrap(REDDRAGONHW->GetGenerator(generator));
            if (!gWrap)
                continue;

            int genBit(1<<(int)generator);
            if (!(genMask & genBit)) { // Only send command once to each generator.
                bgMgr.insertTask(new SendGenCmdTask(taskId, gWrap, st.Command));
                genMask |= genBit;
            }

            if (st.External == RF_SOURCE_EXTERNAL)
                break;
        }
        bgMgr.checkTaskProgress(hwc); // Check progress after everything is posted.
    }
    else if (st.Task == UTL_RF_GENERATOR_RESPONSE_TASK) {
        for (i_pin = pins.Begin(); !i_pin.End(); ++i_pin) {
            RF_PORT port = (RF_PORT)i_pin->GetBoardChannel();

            // define generator # based on setup mode
            RF_GENERATOR generator = (st.External == RF_SOURCE_EXTERNAL) ? RF_GENERATOR_2 : (REDDRAGONSM->IsSource() ? REDDRAGONSM->GetGenerator(port, st.Tone) : RF_GENERATOR_5);
            auto gen = REDDRAGONHW->GetGenerator(generator);
            RFS::GENERATOR *rfsGen(gen ? gen->rfsGen() : nullptr);
            if (!rfsGen)
                continue;

            bgMgr.waitForGenBusy(generator); // Wait for any pending actions before we try anything new.
            if (st.External == RF_SOURCE_EXTERNAL) { 
                if (firstResponse) {
                    response = rfsGen->ReadResponse().c_str();
                    firstResponse = false;
                }
                st.Response.SetValue(i_pin->GetPinIndex(), response);
            }
            else 
                st.Response.SetValue(i_pin->GetPinIndex(), StringM(rfsGen->ReadResponse().c_str()));
        }
    }
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_IF_OUTPUT_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// connect/disconnect IF OUTPUT relay
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_IF_OUTPUT_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    // debug
    if (REDDRAGONDebugActive)
        REDDRAGON_DEBUG("UTL_REDDRAGON_PR_IF_OUTPUT_SETUP::Write()");
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

    // disable quiet mode
    RFSystem::BrickClockContext activateSBC(hwc, *REDDRAGONHW);

    // get reference to struct
    const UTL_RF_CONNECT_IF_OUTPUT_STRUCT& st = (const UTL_RF_CONNECT_IF_OUTPUT_STRUCT&)value;

    // loop pins
    utl_IPinMLIter i_pin;
    for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
    {
        // get pin info
        int instance = (*i_pin).GetInstance();
        RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
        RF_BRICK brick = REDDRAGON_BRICK_PORT(port);
        REDDRAGON_RFBRICK *getBrick(REDDRAGONHW->GetBrick(brick));

        // connect
        if (UTL_RF_CONNECT_TASK == st.Task)
        {
            if (getBrick) 
                getBrick->connectIFOutput(hwc, REDDRAGON_PORT_MOD(port), RF_IF_TO_DIGITIZER);
            REDDRAGONIFOutput->SetCache(instance, CONNECT_ON);
            REDDRAGONIFOutputPath->outputSettings[(port - 1) % 2] |= (int)MONITOR_CONN;
        }
    
        // disconnect
        else
        {
            if (getBrick) 
                getBrick->connectIFOutput(hwc, REDDRAGON_PORT_MOD(port), RF_IF_TO_ANALOG_MONITOR);
            REDDRAGONIFOutput->SetCache(instance, CONNECT_OFF);
            REDDRAGONIFOutputPath->outputSettings[(port - 1) % 2] &= ~(int)MONITOR_CONN;
        }
    
        // cache
        REDDRAGONIFOutputPath->SetCache(instance, RF_IF_TO_ANALOG_MONITOR);
    }

    // enable quiet mode
    // when activateSBC is disposed, the clock is disabled.
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_INITIALIZE::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// initializes the REDDRAGON hardware
// 0 = RF_INITIALIZE_FULL
// 1 = RF_INITIALIZE_PARTIAL
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_INITIALIZE::Write(const int& value)
{
    bool full = (value == 0);

    // debug
    if (REDDRAGONDebugActive)
        REDDRAGON_DEBUG("UTL_REDDRAGON_PR_INITIALIZE::Write(full=%c)", value == 0 ? 'T' : 'F');

    // enable clock
    //Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    //RFSystem::BrickClockContext activateSBC(hwc, *REDDRAGONHW);
    // intialize hardware
    REDDRAGONHW->Initialize(full);
    BackGroundMgr::get().initialize();

    // hardware dump
    if (REDDRAGONDebugActive)
        REDDRAGONHW->Dump();

    // initialize cache
    if (full)
        REDDRAGON_DRIVER::GetRDDriver()->InitializeEntirePropertyCache();
    else
        REDDRAGONModulatonCalMode->SetCache(RF_MODULATION_CAL_MODE_PER_FREQUENCY);

	// Build tuning word tables for SweptS
    REDDRAGON_DATA::BuildSweptMeasureTables();

    // initialize DSP
    if (full) {

        // DSP DIG initialization
        for (int dig : { 1, 5 }) {
            if (REDDRAGONHW->GetDIGResource(dig) > 0) {
                std::vector<int> resources;
                resources.push_back(-1);
                SITE next_site = SITE_1;
                for (SiteIter site = ActiveSites.Begin(); !site.End(); ++site) {
                    if (*site > next_site)
                        for (SITE deactivated_site = next_site; deactivated_site <= (SITE) ((int) (*site) - 1); deactivated_site = (SITE) ((int) deactivated_site + 1))
                            resources.push_back(-1);
                    resources.push_back(REDDRAGONHW->GetDIGResource(dig));
                    if (REDDRAGONDebugActive)
                        REDDRAGON_DEBUG(RF_DEBUG_INFO, "RES: DIG[%d]=%d\n", dig, REDDRAGONHW->GetDIGResource(dig));
                    next_site = (SITE) ((int) (*site) + 1);
                }
                PinM pin = UTL_AllocateDynamicPin("DIG_RESET", resources);
                DSP.Initialize(pin);
                UTL_DeallocDynamicPin(pin);
            }
        }

        // internal SWGHSB (1/2) / external M9336A (3/4)
        for (RF_GENERATOR generator = RF_GENERATOR_1; generator <= RF_GENERATOR_4; ++generator) {
            for (RF_MODULATION_MODE modulation = RF_MODULATION_I; modulation <= RF_MODULATION_Q; ++modulation) {
                if (REDDRAGONHW->GetAWGResource(generator, modulation) > 0) {
                    std::vector<int> resources;
                    resources.push_back(-1);
                    SITE next_site = SITE_1;
                    for (SiteIter site = ActiveSites.Begin(); !site.End(); ++site) {
                        if (*site > next_site)
                            for (SITE deactivated_site = next_site; deactivated_site <= (SITE) ((int) (*site) - 1); deactivated_site = (SITE) ((int) deactivated_site + 1))
                                resources.push_back(-1);
                        resources.push_back(REDDRAGONHW->GetAWGResource(generator, modulation));
                        if (REDDRAGONDebugActive)
                            REDDRAGON_DEBUG(RF_DEBUG_INFO, "RES: AWG[%d:%d]=%d\n", (int) generator, (int) modulation, resources.back());
                        next_site = (SITE) ((int) (*site) + 1);
                    }
                    PinM pin = UTL_AllocateDynamicPin("SWG_RESET", resources);
                    DSP.Initialize(pin);
                    UTL_DeallocDynamicPin(pin);
                }
            }
        }
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_MEASURE_LO_FREQUENCY::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// stes the LO frequency
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_MEASURE_LO_FREQUENCY::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    // get reference to struct
    const UTL_RF_MEASURE_LO_FREQUENCY_STRUCT& st = (const UTL_RF_MEASURE_LO_FREQUENCY_STRUCT&)value;
    RFGenWrapper *loGen(REDDRAGONHW->GetLOGenerator());
    if (!loGen->rfsGen()) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Error: LO generator not found.");
        return;
    }
    BackGroundMgr &bgMgr(BackGroundMgr::get());
    bgMgr.waitForGenBusy(loGen->getGenId()); // Wait for any loGen pending actions before we try anything new.

    REDDRAGON_LO_DATA lo_data;
    utl_IPinMLIter i_pin;
    utl_IRFloatM1DIter i_frequency(st.Frequency, i_pin);
    utl_IRFloatM1DIter i_offset(st.Offset, i_pin);
    for (i_pin = pins.Begin(); !i_pin.End(); i_pin++) { // Walk whole table to get to last value.
        lo_data = REDDRAGON_DATA::CalculateLOData(loGen->rfsGen(), *i_offset, *i_frequency, /* update_lo_level= */ false);

        int instance(i_pin->GetInstance()); // cache values for each pin
        REDDRAGONIFFrequency->SetCache(instance, lo_data.if_frequency);
        REDDRAGONLOFrequency->SetCache(instance, lo_data.frequency);
        REDDRAGONLOOffset->SetCache(instance, lo_data.offset);
    }
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    unsigned bgTaskSetLo(bgMgr.getNextTaskSequenceId()); // Background task
    bgMgr.insertTask(new SetupLOGenTask(bgTaskSetLo, loGen, lo_data)); // setup LO generator using last pin value.
    bgMgr.checkTaskProgress(hwc);  // Check for background error and accum wait delayItem into QueuedDelay mechanism.
    hwc.usDelay() |= bgMgr.getDelayItem(); // Add delay item for wait by delayManager.
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_MEASURE_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    // debug
    if (REDDRAGONDebugActive)
        REDDRAGON_DEBUG("UTL_REDDRAGON_PR_MEASURE_SETUP::Write()");

    // get reference to struct
    const UTL_RF_MEASURE_STRUCT& st = (const UTL_RF_MEASURE_STRUCT&)value;

    //disable SweptS measurements in digitizer
    if (REDDRAGONSM->CurrentSetup(RF_SETUP_MEASURE, false))
    {
       // Enable/disable SweptS measurements in digitizer
       if(!REDDRAGONSM->IsSwept()) 
       {
           PinML digPins = REDDRAGONSM->GetDIGPins();
           if (digPins != UTL_VOID)
           {   
               unsigned64 dummyTW=0;
               unsigned dummyAvgs(0);
               std::vector<double> dummyFirFilters;
               UTL_DSP_TUNING_WORD_STRUCT st(UTL_DSP_TUNING_WORD_DISABLE_SWEPTS_TASK, dummyTW, dummyAvgs, dummyFirFilters);
               REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, digPins, st);
           }
       }
    }

    // save resolution bandwidth and frequency (scalar values)
    // Validate checks for scalar value across all pins of the active sites (similar to st.Frequency below)
    SITE const firstActiveSite(*(ActiveSites.Begin()));
    double band = st.ResolutionBandwidth[firstActiveSite][0];

    //spr 141942- measure frequency now has a validate method to check that the FloatM is scalar or contains
    //equal values for all sites, since REDDRAGON only supports a single measure frequency at a time
    SiteIter si = ActiveSites.Begin();
    double frequency = st.Frequency[*si][0];

    REDDRAGON_MEASURE_DATA msr_data;
    REDDRAGON_DATA::GetMeasureData(msr_data, st.Harmonic * frequency, band);

    // get number of pins
    unsigned short num_pins = pins.GetNumPins();

    // setup digitizer (if not log amp measure)
    if (REDDRAGONSM->UseDigitizer())
    {
        UTL_RF_DIG_MEASURE_TASK_ENUM task = (((band == 0.0) || (msr_data.Dig_DDC)) ? UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK : UTL_RF_DIG_MEASURE_TASK);
        // TODO, Niraj: Review and finalize for RedDragon
        REDDRAGONDigMeasureSetup->Write(pins, UTL_RF_DIG_MEASURE_STRUCT(task, msr_data.samples, (msr_data.sample_rate * msr_data.Dig_DecRatio), msr_data.Dig_DecRatio, msr_data.Dig_FilterType, msr_data.Dig_FilterFrequency, st.Averages, st.AverageMode, UTL_VOID, 1, false,
                                                                        msr_data.if_frequency, RF_IF_FREQUENCY, 0.0, false, false, true, REDDRAGON_DATA::GetDSPConverter()));
    }

    // setup measure
    REDDRAGONUserMeasureSetup->Write(pins, UTL_RF_USER_MEASURE_STRUCT(st.Task, st.Mode, st.Level, st.Frequency, UnsignedM1D(num_pins, UnsignedM(st.Harmonic)), FloatM1D(num_pins, msr_data.if_frequency),
                                                                      msr_data.pm_filter_type,
                                                                      FloatM1D(num_pins, msr_data.pm_filter_frequency),
                                                                      FloatM1D(num_pins, msr_data.diplexer_frequency), 
                                                                      UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, st.SyncMode, RF_IF_PATH_AUTO, RF_RCV_PATH_UNKNOWN, true));
}

void UTL_REDDRAGON_PR_START::Write(const utl_IPinML& pins, const int& value)
{
	if (REDDRAGONDebugActive)
		REDDRAGON_DEBUG("UTL_REDDRAGON_PR_START::Write()");

    BackGroundMgr &bgMgr(BackGroundMgr::get());
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    bgMgr.waitForBusy(); // wait for background task primary execution (does not include settling).
    bgMgr.checkTaskProgress(hwc); // accumulate background settling delays to our thread.
    if (REDDRAGONDM->GetAnonymousSystemDelays())
        hwc.usDelay().wait();   // Wait for remaing settle delay.
    else hwc.usDelay().clear(); // RF User knows best (**NOT**) but need to maintain existing functionality according to marketing / James.
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_MEASURE_START::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_MEASURE_START::Write(const utl_IPinML& pins, const int& value)
{
	// debug
	if (REDDRAGONDebugActive)
		REDDRAGON_DEBUG("UTL_REDDRAGON_PR_MEASURE_START::Write()");

    /////////////////////////////////////
    // FIR filter support- if FIR filter is enabled, but not built/loaded for these pins, do it now (see root cause SPR183852)
    // This removes the need to call EnableTimeDomainCalibration() before Prepare()
    utl_IPinMLIter i_pin;  
    
    //if any dig pin has FIR enabled but not loaded, re-load them into dig now
    bool anyFIRNotLoaded = false;
    for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
    {
        int instance = (*i_pin).GetInstance();
        if (REDDRAGONFIRFilterEnabled->GetCache(instance) && !REDDRAGONFIRFilterLoaded->GetCache(instance) && !REDDRAGONSM->IsSwept())
        {
            anyFIRNotLoaded = true;
            break;
        }
    }

    if (anyFIRNotLoaded)
    {
        //Loop through measure pins same form as Prepare() to build all FIR filters in this setup
        UTL_RF_SETUP_PIN *p_pin = REDDRAGONSM->FirstPin();
        
        do
        {
            // check for measure only
            if (p_pin->IsMeasure() && !p_pin->IsMeasureExtended())
            {
                PinML setup_pins = p_pin->GetDIGPins();
                utl_IPinML pins_local = UTL_GetInternalPinML(p_pin->GetPins());
                utl_IPinMLIter i_pin;
                
                utl_IPinML dig_pins = UTL_GetInternalPinML(setup_pins);
                int num_dig_pins = dig_pins.GetNumPins();
                
                //Get number of filter samples from digitizer
                // - presumes all dig_pins from same DIG type
                int num_filter_samples = 0;
                int filtercombo = 0;
                
                if (!REDDRAGONSM->IsSwept())
                {
                    UnsignedM1D filter_samples(num_dig_pins);
                    REDDRAGONDSPPM->GetProperty(UTL_DSP_PR_FIR_FILTER_SAMPLES, setup_pins, filter_samples);
                    SITE const firstActiveSite(*(ActiveSites.Begin()));
                    num_filter_samples = filter_samples[firstActiveSite][0];
                    REDDRAGONTimeDomainRead->_fir_filter.Resize(num_dig_pins, num_filter_samples);
                }
             
                //will be true if one or more dig pins are set to use FIR filters                  
                bool newFIRtoLoad = false;
             
                for (i_pin = pins_local.Begin(); !i_pin.End(); i_pin++)
                {
                    int instance = (*i_pin).GetInstance();
    
                    double diplexer_frequency = REDDRAGONDiplexerFrequency->GetCache(instance), hw_diplexer_frequency = 0;
                    RF_PORT_DIPLEXER if_diplexer = REDDRAGON_DATA::GetRcvPortDiplexer(diplexer_frequency, hw_diplexer_frequency);
                    RF_FILTER_TYPE filter_type = REDDRAGONFilterType->GetCache(instance);
                    double filter_frequency = REDDRAGONFilterFrequency->GetCache(instance), hw_filter_frequency = 0;                                  
                    RF_PORT_FILTER if_filter = REDDRAGON_DATA::GetRcvPortFilter(filter_type, filter_frequency, hw_filter_frequency);
                                                     
                    //with a new scan through all measure pins, forget about previous FIR Loaded states
                    REDDRAGONFIRFilterLoaded->SetCache(instance, false);
                    
                    // build FIR filter
                    if (REDDRAGONFIRFilterEnabled->GetCache(instance) && !REDDRAGONSM->IsSwept())
                    {
                        if ((if_diplexer == RF_PORT_DIPLEXER_400MHZ) && (if_filter == RF_RD_FILTER_LP_1000MHZ)) //filter combo 9
                        {
                            filtercombo = 9;
                        }
                        else if(if_diplexer == RF_PORT_DIPLEXER_800MHZ)//filter combo 10
                        {
                          filtercombo = 10;
                        }
                        else if(if_diplexer == RF_PORT_DIPLEXER_3200MHZ)//filter combo 13
                        {
                          filtercombo = 13;
                        }
                        else if(if_diplexer == RF_PORT_DIPLEXER_200MHZ)//filter combo 7
                        {
                          filtercombo = 7;
                        }
                        else
                        {
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "FIR filter is not supported with the selected Port Filter and Diplexer. To continue, disable the FIR filter for this port using RF.DisableTimeDomainCalibration(). Try using RF.ReadCalfactorsIF() to retrieve the calfactors manually instead.", (*i_pin).GetPinName(), (*i_pin).GetSite(), "Property", this->GetName(), "Diplexer", EnumS<RF_PORT_DIPLEXER>(if_diplexer), "Port Filter", EnumS<RF_PORT_FILTER>(if_filter),  __FILE__, __LINE__);
                            return;
                        }

                        bool firOK = REDDRAGONTimeDomainRead->BuildFIRFilter(i_pin, num_filter_samples, filtercombo);
                        newFIRtoLoad = newFIRtoLoad || firOK;
                        REDDRAGONFIRFilterLoaded->SetCache(instance, firOK);
                    } // end if FirEnabled check 
                } //end i_pin loop
                
                //if newFIRtoLoad, disable the filters and then load the coefficients into the dig
                //The filter will be enabled again during StartScalar()
                if (newFIRtoLoad)
                {
                    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_FIR_FILTER, setup_pins, BoolM1D(num_dig_pins, false));
                    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_FIR_FILTER_LOAD, setup_pins, REDDRAGONTimeDomainRead->_fir_filter);
                }
            } //end if p_pin->IsMeasure()
        }  while ((p_pin = REDDRAGONSM->NextPin()));

    } // end anyFIRNotLoaded

    // end FIR filter Support
    /////////////////////////////////////

    BackGroundMgr &bgMgr(BackGroundMgr::get());
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    bgMgr.waitForBusy(); // wait for background task primary execution (does not include settling).
    bgMgr.checkTaskProgress(hwc); // accumulate background settling delays to our thread.
    if (REDDRAGONDM->GetAnonymousSystemDelays())
        hwc.usDelay().wait();   // Wait for remaing settle delay.
    else hwc.usDelay().clear(); // RF User knows best (**NOT**) but need to maintain existing functionality according to marketing / James.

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
		case UTL_RF_SWEPT_1PORT_MEASURE_SETUP_TASK:
			StartSwept1Port(pins);
			break;
		case UTL_RF_SWEPT_2PORT_MEASURE_SETUP_TASK:
			StartSwept2Port(pins);
			break;
		default: break;
	}
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_MODULATION::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// enables/disables modulation
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_MODULATION::Write(const utl_IPinML& pins, const BoolM1D& modulation)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    unsigned genSize(REDDRAGONHW->getMaxGeneratorId()+1);
    int modTbl[genSize];
    memset(modTbl, -1, sizeof(modTbl));

    utl_IPinMLIter i_pin;
    utl_IRBoolM1DIter i_modulation(modulation, i_pin);
    for (i_pin = pins.Begin(); !i_pin.End(); i_pin++) {
        RF_PORT port = (RF_PORT)i_pin->GetBoardChannel();

        // setup modulation for each tone (if modulated)
        for (RF_TONE tone = RF_TONE_1; tone <= REDDRAGONSM->GetLastTone(); ++tone)
            if (REDDRAGONSM->IsModulated(tone)) {
				unsigned genId(REDDRAGONSM->GetGenerator(port, tone));
                if (genId < genSize)
                    modTbl[genId] = (*i_modulation ? 1 : 0); // Only program each generator once using last value, maintains existing functionality.
			}
        SetCache(i_pin->GetInstance(), *i_modulation); // cache it
    }
    BackGroundMgr &bgMgr(BackGroundMgr::get());
    unsigned taskId(bgMgr.getNextTaskSequenceId()); // Background task Id for changing modulation.
    for(int i(genSize); --i >= 0; ) 
        if (modTbl[i] >= 0) {
            RF_GENERATOR genId(static_cast<RF_GENERATOR>(i));
            RFGenWrapper *gWrap(REDDRAGONHW->GetGenerator(genId)); 
            if (gWrap) 
                bgMgr.insertTask(new SetGenModTask(taskId, gWrap, modTbl[i]));
        }
    bgMgr.checkTaskProgress(hwc);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_QUIET_MODE::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// enables/disables Quiet Mode
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_QUIET_MODE::Write(const BoolS& QuietMode)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
            
    if (QuietMode)
        REDDRAGONHW->setSbcClock(hwc, 0);
    else
        REDDRAGONHW->setSbcClock(hwc, 1);

    // set cache
    this->SetCache(QuietMode);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_NOISE_MEASURE_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_NOISE_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    // debug
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG("UTL_REDDRAGON_PR_NOISE_MEASURE_SETUP::Write()");
           
    PinML digPins = REDDRAGONSM->GetDIGPins();

    //disable SweptS measurements in digitizer
    if (REDDRAGONSM->CurrentSetup(RF_SETUP_MEASURE, false))
    {
       // Enable/disable SweptS measurements in digitizer
       if(!REDDRAGONSM->IsSwept()) 
       {
           if (digPins != UTL_VOID)
           {   
               unsigned64 dummyTW=0;
               unsigned dummyAvgs(0);
               std::vector<double> dummyFirFilters;
               UTL_DSP_TUNING_WORD_STRUCT st(UTL_DSP_TUNING_WORD_DISABLE_SWEPTS_TASK, dummyTW, dummyAvgs, dummyFirFilters);
               REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, digPins, st);
           }
       }
    }

    // get reference to struct
    const UTL_RF_NOISE_MEASURE_STRUCT& st = (const UTL_RF_NOISE_MEASURE_STRUCT&)value;
    REDDRAGONNoiseMode->SetCache(st.NoiseMode);                                                                                    
  
    REDDRAGON_MEASURE_DATA noiseDSP;
    REDDRAGON_DATA::GetNoiseMeasureCommonData(noiseDSP, st.NoiseMode);

    UnsignedS capSamples = noiseDSP.samples * st.Averages;  
    //Change the LO if necessary
    double loOffset = noiseDSP.if_frequency;    
    if (st.LOMode == RF_LOW_SIDE_LO)
      loOffset = -(loOffset);
      
    //DigParams const &digParams(getDigParams());
    UTL_RF_DIG_MEASURE_TASK_ENUM task = (noiseDSP.Dig_DDC) ? UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK : UTL_RF_DIG_MEASURE_TASK;
    

    if (REDDRAGONDebugActive) std::cout<< "\treddragon_write. SampleRate: " << noiseDSP.Dig_ConverterRate <<"\tSamples: " << capSamples << "\tIF Freq: "<< noiseDSP.if_frequency << "\tDiplexer: " << noiseDSP.diplexer_frequency <<"\tIF Filter: " << noiseDSP.pm_filter_frequency << "\tDecRatio: " << noiseDSP.Dig_DecRatio << std::endl;
    REDDRAGONDigMeasureSetup->Write(pins, UTL_RF_DIG_MEASURE_STRUCT(task,
                                                                   capSamples,                                          //NumSamples Single capture. NumSamples * NumAverages
                                                                   noiseDSP.Dig_ConverterRate,                          //Converter rate
                                                                   noiseDSP.Dig_DecRatio,                               //Decimation Ratio
                                                                   noiseDSP.Dig_FilterType,                             //DSPFilterType
                                                                   noiseDSP.Dig_FilterFrequency,                        //DSP Filter Frequency
                                                                   1,                                                   //Averages. averages is used above in cap samples. Single capture
                                                                   RF_AVERAGE_UTP,                                      //Average type
                                                                   RF_HIGH_PRECISION,                                   //Precision
                                                                   1,                                                   //loops = 
                                                                   false,                                               //Low Sampling
                                                                   noiseDSP.if_frequency,                               //Carrier
                                                                   RF_LO_FREQUENCY,                                     //RFFrequencyTypeS
                                                                   noiseDSP.if_frequency,                               //LO Offset
                                                                   false,                                               //Sync DDC, only req'd for V2P phase alignments
                                                                   false,                                               //UTP Sync
                                                                   true,                                                //Use trigger
                                                                   REDDRAGON_DATA::GetDSPConverter()));
                                                                   
    // MK: spr188660 - make sure any previous SetEnvelopePower() user API does not change NF results
    unsigned short num_dig_pins = digPins.GetNumPins();
    BoolM1D envelopePowerSet(num_dig_pins, false);
    REDDRAGONDSPPM->GetProperty(UTL_DSP_PR_ENVELOPE_POWER_SET, digPins, envelopePowerSet);
    if (envelopePowerSet.AnyEqual(true))
    {
        //std::cout << envelopePowerSet << std::endl;
        REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_WINDOW, digPins, UnsignedM1D(num_dig_pins, UnsignedM(capSamples)));
        REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_HOLD,   digPins, UnsignedM1D(num_dig_pins, 0));
        REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_RATIO,  digPins, UnsignedM1D(num_dig_pins, 1));
        REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_ENVELOPE_POWER_SET,    digPins, BoolM1D(num_dig_pins, true));
    }
    
    // setup source noise
   if (st.Task == UTL_RF_NOISE_YFACTOR_MEASURE_SETUP_TASK) REDDRAGONSourceNoiseSetup->Write(UTL_GetInternalPinML(st.SrcPins), st.SrcFrequency);

   unsigned short num_pins = pins.GetNumPins();
   REDDRAGONUserMeasureSetup->Write(pins, UTL_RF_USER_MEASURE_STRUCT(st.Task,
                                                                   RF_SCALAR,                                           //RFMeasureModeS
                                                                   FloatM1D(num_pins, REDDRAGON_NOISE_MEASURE_LEVEL),   //Measure level
                                                                   st.Frequency,                                        //Frequency   //set but user
                                                                   UnsignedM1D(num_pins, 1),                            //Harmonic
                                                                   FloatM1D(num_pins, loOffset),                        //LO Offset
                                                                   noiseDSP.pm_filter_type,                             //RF Filter Type
                                                                   FloatM1D(num_pins, noiseDSP.pm_filter_frequency),    //FilterFrequency
                                                                   FloatM1D(num_pins, noiseDSP.diplexer_frequency),     //DiplexerFrequency                                                                    
                                                                   UTL_VOID,                                            //Occupied Banwidth
                                                                   RF_PERFORMANCE_HIGH_LINEARITY,                       //RFPerformanceS
                                                                   RF_SYNC_MODE_SYNCHRONOUS,                            //RFSyncModeS
                                                                   RF_IF_PATH_AUTO,                                     //IF Path
                                                                   RF_RCV_PATH_13,                                      //Path RF_RCV_PATH_13
                                                                   false));                                             //Reset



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
    for (i_pin = pins.Begin(), i_srcpin = src_pins.Begin(); !i_pin.End(); i_pin++, i_srcpin++)
    {
        int instance = (*i_pin).GetInstance();
        RF_PORT port = (RF_PORT)(*i_srcpin).GetBoardChannel();
        REDDRAGONDUTGain->SetCache(instance, st.DUTGain == UTL_VOID ? REDDRAGON_NO_FLOAT : *i_dut_gain);
        REDDRAGONNoiseSourceFrequency->SetCache(instance, *i_src_frequency);
        UTLFocusFrequencySupport::AddFocusFreqData("RF_SETUP_NOISE", port, *i_frequency);
        if (*i_src_frequency != *i_frequency) UTLFocusFrequencySupport::AddFocusFreqData("RF_SETUP_NOISE", port, *i_src_frequency);
    }
    // store local data
    m_pins = st.SrcPins;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_NOISE_SOURCE::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// turns noise source on and off
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_NOISE_SOURCE::Write(const utl_IPinML& pins, const RFNoiseSourceM1D& noise)
{
    // debug
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG("UTL_REDDRAGON_PR_NOISE_SOURCE::Write()");
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

    // enable clocks
    RFSystem::BrickClockContext activateSBC(hwc, *REDDRAGONHW);

    static RFSystem::OverlayInsertionLossLookup *insertionLookup(RFSystem::OverlayInsertionLossLookup::getLookup(REDDRAGON_DRIVER::GetRDDriver()->HWTypeREDDRAGON));

    // loop pins
    utl_IPinMLIter i_pin;
    utl_IREnumM1DIter i_noise(noise, i_pin);
    for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
    {
        // get pin info
        int instance = (*i_pin).GetInstance();
        RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
        int resource = (*i_pin).GetResource();  

        //get dsa calfactor (if not nominal)
        
        // if using Overlay Pin RF33+
        bool IsOverlayPin =  port >= REDDRAGON_FIRST_REF_PORT &&
                 insertionLookup && 
                 insertionLookup->supportsOverlayPortExp() && 
                 insertionLookup->getOverlayPortNumberFromPinResource(resource) != -1;

        double dutDSA = 0.0;
        // if not overlay pin, normal RD mode with 6.0dB DUT DSA nominal and use calfactor for DSA val
        // if overlay pin, RD DUT DSA is 0.0 and overlay DSA is used instead
        if (!IsOverlayPin)
        {
            dutDSA = 6.0;
            if (!(REDDRAGONNominalCalFactor->GetCache() & RF_NOISE_SRC))
            {
                double frequency = REDDRAGONSourceNoiseSetup->GetCache(instance);
                double *factors = REDDRAGONReadCalFactors->Get(REDDRAGON_NOISE_SOURCE, port, 0, 0, 0, 0, 0, 0, 0, frequency, false);
                if (factors) 
                    dutDSA = factors[1];
                if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "CALFACTOR NOISE SRC(%d,%f)=%f\n", port, frequency, dutDSA);
            }
        }

        REDDRAGON_PORT_MODULE *getPortMod = REDDRAGONHW->GetPortModule(port);
        bool noiseOn(*i_noise == RF_NOISE_ON);
        if (getPortMod)
            getPortMod->setPortForNoise(hwc, REDDRAGON_PORT_MOD_PORT(port), dutDSA, noiseOn, 
                                        (noiseOn  ? RF_PORT_RCV_MODE_SOURCE : RF_PORT_RCV_MODE_REFLECTED_TERM));
        // cache it
        SetCache(instance, *i_noise);
    }

    // disable clocks
    // when activateSBC is disposed, the clock is disabled.
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_PREPARE::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_PREPARE::Write(const int& value)
{
   // debug
   if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "UTL_REDDRAGON_PR_PREPARE::Write()");
   RD_DEBUG_TRACE();
   
   // Bail out in a mixed brick system with Dragon if the setup is not applicable
   if (!REDDRAGONSM->IsHWTypeValid(REDDRAGON_DRIVER::GetRDDriver()->HWTypeREDDRAGON))
       return;

   Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
   // turn on SBC Clock
   RFSystem::BrickClockContext activateSBC(hwc, *REDDRAGONHW);

   // overlay callback mechanism to get insertion loss
   static RFSystem::OverlayInsertionLossLookup *insertionLookup(RFSystem::OverlayInsertionLossLookup::getLookup(REDDRAGON_DRIVER::GetRDDriver()->HWTypeREDDRAGON));

   //we use this to determine which port modules are being used for measure, so we can open the LO Mux Out switches to those modules
   bool measurePMsUsed[2][4] = {{false, false, false, false}, {false, false, false, false}};
   bool anyMeasureUsed(false);
   
   SITE const firstActiveSite(*(ActiveSites.Begin()));
   
   //get LO Frequency from Cache during pin iteration below 
   double lo_freq = 0;  
        
   if (!(REDDRAGONNominalCalFactor->GetCache() & RF_NOMINAL_CAL_FACTOR_ALL_MSR) &&
       (REDDRAGONMeasureStart->m_task == UTL_RF_USER_MEASURE_SETUP_TASK || REDDRAGONMeasureStart->m_task == UTL_RF_MEASURE_SETUP_TASK || REDDRAGONMeasureStart->m_task == UTL_RF_HARMONICS_MEASURE_SETUP_TASK))
   {
      // loop setup pins
      UTL_RF_SETUP_PIN *p_pin = REDDRAGONSM->FirstPin();

        RD_TIME_SCOPE("Prepare Measure Outer Scope", 1);  //Timer profile, do not remove, does not impact Test Time without env vars set
      do
      {
         // check for measure only
         if ((p_pin->IsMeasure()) && !(p_pin->IsMeasureExtended()))
         {

            // loop selected waveforms
            PinML setup_pins = p_pin->GetDIGPins();
            UTL_CONST_WAVEFORM_ITERATOR i_waveform;
            UTL_WAVEFORM *waveform = REDDRAGONWM->GetFirstSelectedWaveform(i_waveform);
            bool selected = false;
            while (waveform)
            {
               if (waveform->GetSelectedPins().HasIntersection(setup_pins))
               {
                  selected = true;
                  break;
               }
               waveform = REDDRAGONWM->GetNextSelectedWaveform(i_waveform);
            }
            // if selected waveform
            if (selected)
            {
               // loop pins
               utl_IPinML pins = UTL_GetInternalPinML(p_pin->GetPins());
               utl_IPinML dig_pins = UTL_GetInternalPinML(setup_pins);
               int num_dig_pins = dig_pins.GetNumPins();
               utl_IPinMLIter i_pin, i_dig_pin;

               //Get number of filter samples from digitizer
               // - presumes all dig_pins from same DIG type
               // swept loads its own coefficients so no need to fetch for that
               int num_filter_samples = 0;
               
               if (!REDDRAGONSM->IsSwept())
               {
                   RDTimer timerFir("Resize FIR", 1); // timer starts here
                   UnsignedM1D filter_samples(num_dig_pins);
                   REDDRAGONDSPPM->GetProperty(UTL_DSP_PR_FIR_FILTER_SAMPLES, setup_pins, filter_samples);
                   num_filter_samples = filter_samples[firstActiveSite][0];
                   REDDRAGONTimeDomainRead->_fir_filter.Resize(num_dig_pins, num_filter_samples);
                   timerFir.endTimer(); // timer ends here
               }
               
               //will be true if one or more dig pins are set to use FIR filters         
               bool newFIRtoLoad = false;
               
               RDTimer timerPinLoop("Measure Pin Loop", 1); // timer starts here
               for (i_pin = pins.Begin(), i_dig_pin = dig_pins.Begin(); !i_pin.End(); i_pin++, i_dig_pin++)
               {
                  // pin info
                  // SITE site = (*i_pin).GetSite();
                  int instance = (*i_pin).GetInstance();
                  RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
                  // unsigned short pin_index = (*i_pin).GetPinIndex();
                  RF_MODULE module = REDDRAGON_PORT_MOD(port);
                  RF_BRICK brick = REDDRAGON_BRICK_PORT(port);
                  int overlay_pin_resource = (*i_pin).GetResource();
                  
                  measurePMsUsed[brick - 1][module - 1] = true;
                  anyMeasureUsed = true;
                  lo_freq = REDDRAGONLOFrequency->GetCache(instance); 
                  
                  if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "PORT=%d\n", port);

                  // rf hardware settings
                  RF_FILTER_TYPE filter_type = REDDRAGONFilterType->GetCache(instance);
                  double filter_frequency = REDDRAGONFilterFrequency->GetCache(instance), hw_filter_frequency = 0;
                  double diplexer_frequency = REDDRAGONDiplexerFrequency->GetCache(instance), hw_diplexer_frequency = 0;
                  RF_PORT_DIPLEXER if_diplexer = REDDRAGON_DATA::GetRcvPortDiplexer(diplexer_frequency, hw_diplexer_frequency);                  
                  RF_PORT_FILTER if_filter = REDDRAGON_DATA::GetRcvPortFilter(filter_type, filter_frequency, hw_filter_frequency);

                  RF_MSB_FILTER msb_filter;
                  if (REDDRAGONHW->IsDigWDSP())
                  {
                      // WDSP has no filters, so we use the MSB filter on RedDragon instead.
                      double msb_filter_frequency = REDDRAGONDigFilterFrequency->GetCache(instance);
                      msb_filter = REDDRAGON_DATA::GetRcvMSBFilter(RF_FILTER_LOW_PASS, msb_filter_frequency);
                  }
                  else
                      msb_filter = RF_MSB_FILTER_LP_900MHZ;

                  double if_frequency = REDDRAGONIFFrequency->GetCache(instance);
                  double frequency = REDDRAGONMeasureFrequency->GetCache(instance);
                  unsigned short harmonic = REDDRAGONHarmonic->GetCache(instance);
                  double msr_frequency = frequency * harmonic;
                  RF_PORT_DISCRIMINATOR rcv_rf_discriminator = REDDRAGON_SUPPORT::GetRcvPortDiscriminator(frequency,harmonic);
                  bool linearity = (REDDRAGONMeasurePerformance->GetCache() == RF_PERFORMANCE_HIGH_LINEARITY);
                  if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "RF: IF=%fMHz FLT=%fMHz DISC=%d\n", if_frequency / 1e6, filter_frequency / 1e6, rcv_rf_discriminator);

                  // digitizer hardware settings
                  int dig_filter = 3;  // Default value, correct for WDSP (bypass)
                  int dig_converter = 1; // Default value, correct for WDSP (only one converter)
                  if (!REDDRAGONHW->IsDigWDSP()) // Hummingbird
                  {
                      double dig_filter_frequency = REDDRAGONDigFilterFrequency->GetCache(instance);
                      dig_filter = (dig_filter_frequency == 150e6 ? 2 : (dig_filter_frequency == 300e6 ? 1 : 3));
                      dig_converter = (REDDRAGONConverterRate->GetCache(instance) >= 200e6 ? 1 : 2);
                  if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "DIG: FLT=%fMHz ADC=%d\n", dig_filter_frequency / 1e6, dig_converter);
                  }

                  if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Prepare: MSBFILT=%d DIGFILT=%d DIGCONV=%d\n", msb_filter, dig_filter, dig_converter);

                  // setup RF hardware (user measure only)
                  if ((REDDRAGONMeasureStart->m_task == UTL_RF_USER_MEASURE_SETUP_TASK) ||  (REDDRAGONMeasureStart->m_task == UTL_RF_HARMONICS_MEASURE_SETUP_TASK))
                  {
                     REDDRAGON_DEBUG(RF_DEBUG_INFO, "m_task = UTL_RF_USER_MEASURE_SETUP_TASK");
                     // calfactors
                     //TODO MCollins Remove if_response
                     double rf_gain = 0.0, if_gain = 0.0, if_response = 0.0, if_dsa_gain_cache = 0.0;
                     
                     // hardware DSA code/values to program
                     int port_dsa_code_to_program = 0 /* nominal */, if_dsa_code_to_program = 0 /* nominal */, msb_dsa_code_to_program = 0 /* nominal */;
                     double port_dsa_attn_value = 0 /* nominal */, if_dsa_attn_value = 0 /* nominal */, msb_dsa_attn_value = 0 /* nominal */;

                     // retrive calibration factors
                     double level = REDDRAGONMeasureLevel->GetCache(instance) + REDDRAGONMeasureLevelOffset->GetCache(instance); // TODO, Niraj: Confirm. (REDDRAGONMeasureMode->GetCache(instance) == RF_SCALAR ? REDDRAGONMeasureLevelOffset->GetCache(instance) : 0.0);
                     RF_RCV_PATH path = REDDRAGONReceivePath->GetCache(instance);
                     
                     //temporary fix so vector cal and verify always bypass the discrimiator. May not be needed if both cal and verify use the same RFDIAG API
                     //if(path == RF_RCV_PATH_7 || path == RF_RCV_PATH_6) rcv_rf_discriminator = RF_PORT_DISCRIMINATOR_BYPASS;
                     
                     //overlay gain
                     double rf_gain_overlay = 0.0;
                     if (insertionLookup != 0)
                     {
                        rf_gain_overlay = insertionLookup->getOverlayCalFactorDelta(REDDRAGON_SCALAR_MEASURE_PATH_ABS_GAIN, i_pin->GetResource(), path, rcv_rf_discriminator + 1, if_diplexer + 1, if_filter + 1, msb_filter + 1,  dig_filter, 1, msr_frequency);
                        if (rf_gain_overlay == 0.0 && !(REDDRAGONNominalCalFactor->GetCache() & PORTEXP_NOMINAL_MSR_RF_PATH_GAIN))
                         rf_gain_overlay = insertionLookup->getInsertionLoss(i_pin->GetResource(), msr_frequency);
                     }

                     REDDRAGON_DATA::ApplyScalarMeasureCalibration(/* input  params */ port, rcv_rf_discriminator, if_diplexer, if_filter, msb_filter, dig_filter, dig_converter, path, linearity, level + rf_gain_overlay, msr_frequency, if_frequency,
                                                                   /* output params */ rf_gain, if_gain, if_response, if_dsa_gain_cache, port_dsa_code_to_program, port_dsa_attn_value, if_dsa_code_to_program, if_dsa_attn_value, msb_dsa_code_to_program, msb_dsa_attn_value, overlay_pin_resource);

                     rf_gain += rf_gain_overlay;
                     REDDRAGON_MSR_FACTORS factors = REDDRAGON_DATA::GetMeasureFactors(path, (double)port_dsa_code_to_program / 4, (double)if_dsa_code_to_program / 4, /*vectorDSA=*/ REDDRAGON_MODULE::RF_DSA_IGNORE, /*is_vector=*/ false);
                     if (REDDRAGONDebugActive)
                         REDDRAGON_DEBUG(RF_DEBUG_INFO, "MEASURE FACTORS: MODE=%i DSA_PORT=%f DSA_VEC=%f PORT_GN=%i RCV_GN=%i DSA_IF=%f OVERLAY=%f\n", 
                                         factors.mode, factors.dsa_port, factors.dsa_vector, factors.port_gain, factors.rcv_gain, factors.dsa_if, rf_gain_overlay);

                     SetGainToBypassAndDsaToMaxAttenuation(hwc, factors.mode, brick, port);
                     REDDRAGON_PORT_MODULE *getPortMod = REDDRAGONHW->GetPortModule(port);
                     if (getPortMod)
                         getPortMod->setPortForMeas(hwc, REDDRAGON_PORT_MOD_PORT(port), 
                                                    factors.mode, factors.dsa_port, factors.port_gain, factors.dsa_vector,
                                                    factors.rcv_gain, rcv_rf_discriminator, if_diplexer, factors.dsa_if, if_filter);

                     REDDRAGON_RFBRICK *getBrick(REDDRAGONHW->GetBrick(brick));
                     if (getBrick) // Program the IF Filter and IF DSA on MSB Module
                         getBrick->setPortIFPath(hwc, REDDRAGON_PORT_MOD(port), msb_filter, msb_dsa_code_to_program / 4.0, p_pin->UseDigitizer());

                     // TODO, Niraj: Verify which all caches needs to be updated
                     // REDDRAGONMeasureMode->SetCache(instance, mode);
                     // REDDRAGONMeasureLevel->SetCache(instance, level);
                     // REDDRAGONMeasureFrequency->SetCache(instance, frequency);
                     // REDDRAGONHarmonic->SetCache(instance, harmonic);
                     // REDDRAGONLOOffset->SetCache(instance, lo_data.offset);
                     // REDDRAGONIFFrequency->SetCache(instance, lo_data.if_frequency);
                     // REDDRAGONLOFrequency->SetCache(instance, lo_data.frequency);
                     // REDDRAGONFilterType->SetCache(instance, filter_type);
                     // REDDRAGONFilterFrequency->SetCache(instance, hw_filter_frequency);
                     // REDDRAGONDiplexerFrequency->SetCache(instance, hw_diplexer_frequency);
                     // REDDRAGONOccupiedBandwidth->SetCache(instance, occupied_bandwidth);
                     // REDDRAGONReceivePath->SetCache(instance, path);
                     // REDDRAGONBin->SetCache(instance, REDDRAGONDownConversion->GetCache(instance) ? 0 : RFS::MATH::Bin(REDDRAGONSamples->GetCache(instance), REDDRAGONSampleRate->GetCache(instance), lo_data.if_frequency, REDDRAGONDigLOFrequency->GetCache(instance)));
                     REDDRAGONRFGain->SetCache(instance, rf_gain);
                     REDDRAGONRFCalfactor->SetCache(instance, -(rf_gain + if_gain));
                     REDDRAGONIFGain->SetCache(instance, if_gain);
                     REDDRAGONIFResponse->SetCache(instance, if_response);
                     // REDDRAGONIFDetSlope->SetCache(instance, if_det_slope_offset[0]);
                     // REDDRAGONIFDetOffset->SetCache(instance, if_det_slope_offset[1]);
                     REDDRAGONIFDSAGain->SetCache(instance, if_dsa_gain_cache);
                     REDDRAGONDecimationRatioRead->SetCache(instance, 1);
                     REDDRAGONDownConversionRead->SetCache(instance, false);
                     REDDRAGONUndersamplingFactor->SetCache(instance, 1);
                     REDDRAGONRecvRXDsa->SetCache(instance, port_dsa_attn_value);
                     //TODO Mcollins Need seperate ones for IF DSA and MSB DSA
                     REDDRAGONRecvIFDsa->SetCache(instance, if_dsa_attn_value + msb_dsa_attn_value);
                  }
                  //with a new setup in Prepare, forget about previous FIR Loaded states
                  REDDRAGONFIRFilterLoaded->SetCache(instance, false);

                  // build FIR filter (gets saved to REDDRAGONTimeDomainRead->_fir_filter)
                  // swept loads its own hardcoded taps, dont build for Swept
                  if (REDDRAGONFIRFilterEnabled->GetCache(instance) && !REDDRAGONSM->IsSwept())
                  {  
                    int filtercombo = 0;
                    //FIR Filter is only supported with FC9, FC10, FC13 - Error out on the user if attempting to measure using FC1 / FC17
                    if ((if_diplexer == RF_PORT_DIPLEXER_400MHZ) && (if_filter == RF_RD_FILTER_LP_1000MHZ)) 
                    {
                      filtercombo = 9;
                    }
                    else if (if_diplexer == RF_PORT_DIPLEXER_800MHZ)
                    {
                      filtercombo = 10;
                    }
                    else if (if_diplexer == RF_PORT_DIPLEXER_3200MHZ)
                    {
                      filtercombo = 13;
                    }
                    else if(if_diplexer == RF_PORT_DIPLEXER_200MHZ)//filter combo 7
                    {
                      filtercombo = 7;
                    }
                    else
                    {
                      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "FIR filter is not supported with the selected Port Filter and Diplexer. To continue, disable the FIR filter for this port using RF.DisableTimeDomainCalibration(). Try using RF.ReadCalfactorsIF() to retrieve the calfactors manually instead.", (*i_pin).GetPinName(), (*i_pin).GetSite(), "Property", this->GetName(), "Diplexer", EnumS<RF_PORT_DIPLEXER>(if_diplexer), "Port Filter", EnumS<RF_PORT_FILTER>(if_filter),  __FILE__, __LINE__);
                      return;
                    }

                    bool firOK = REDDRAGONTimeDomainRead->BuildFIRFilter(i_pin, num_filter_samples, filtercombo);
                    newFIRtoLoad = newFIRtoLoad || firOK;
                    REDDRAGONFIRFilterLoaded->SetCache(instance, firOK);
                  }
               
               } //end i_pin loop
               timerPinLoop.endTimer();
               
               //if at least one measure pin has FIR enabled during this prepare, disable the filters and then load the coefficients into the dig
               //The filter will be enabled again during StartMeasure()
               if (newFIRtoLoad)
               {
                   RD_TIME_SCOPE("FIRFilterLoad", 1);  //Timer profile, do not remove 
                    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_FIR_FILTER, setup_pins, BoolM1D(num_dig_pins, false));
                    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_FIR_FILTER_LOAD, setup_pins, REDDRAGONTimeDomainRead->_fir_filter);
               }
            }
         }
      }
      while ((p_pin = REDDRAGONSM->NextPin()));

   }
   else //if in nominal mode, just loop through the pins and find the lo frequency and port modules being used
   {
   
         // loop setup pins
      UTL_RF_SETUP_PIN *p_pin = REDDRAGONSM->FirstPin();
      
      do
      {
         // check for measure only
         if (p_pin->IsMeasure() && !p_pin->IsMeasureExtended())
         {
             PinML setup_pins = p_pin->GetDIGPins();
             utl_IPinML pins = UTL_GetInternalPinML(p_pin->GetPins());
             utl_IPinMLIter i_pin;
             
             utl_IPinML dig_pins = UTL_GetInternalPinML(setup_pins);
             int num_dig_pins = dig_pins.GetNumPins();
             
             //Get number of filter samples from digitizer
             // - presumes all dig_pins from same DIG type
             int num_filter_samples = 0;
             int filtercombo = 0;
             
             if (!REDDRAGONSM->IsSwept())
             {
                 UnsignedM1D filter_samples(num_dig_pins);
                 REDDRAGONDSPPM->GetProperty(UTL_DSP_PR_FIR_FILTER_SAMPLES, setup_pins, filter_samples);
                 num_filter_samples = filter_samples[firstActiveSite][0];
                 REDDRAGONTimeDomainRead->_fir_filter.Resize(num_dig_pins, num_filter_samples);
             }
             
             //will be true if one or more dig pins are set to use FIR filters                  
             bool newFIRtoLoad = false;
             
             for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
             {
                  // pin info
                  // SITE site = (*i_pin).GetSite();
                  int instance = (*i_pin).GetInstance();
                  RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
                  RF_MODULE module = REDDRAGON_PORT_MOD(port);
                  RF_BRICK brick = REDDRAGON_BRICK_PORT(port);

                  measurePMsUsed[brick - 1][module - 1] = true;
                  anyMeasureUsed = true;
                  lo_freq = REDDRAGONLOFrequency->GetCache(instance); 
                  double diplexer_frequency = REDDRAGONDiplexerFrequency->GetCache(instance), hw_diplexer_frequency = 0;
                  RF_PORT_DIPLEXER if_diplexer = REDDRAGON_DATA::GetRcvPortDiplexer(diplexer_frequency, hw_diplexer_frequency);
                                                    
                  //with a new setup in Prepare, forget about previous FIR Loaded states
                  REDDRAGONFIRFilterLoaded->SetCache(instance, false);
                  
                  // build FIR filter
                  if (REDDRAGONFIRFilterEnabled->GetCache(instance) && !REDDRAGONSM->IsSwept())
                  {
                    if(if_diplexer == RF_PORT_DIPLEXER_400MHZ)//filter combo 9
                    {
                      filtercombo = 9;
                    }
                    else if(if_diplexer == RF_PORT_DIPLEXER_800MHZ)//filter combo 10
                    {
                      filtercombo = 10;
                    }
                    else if(if_diplexer == RF_PORT_DIPLEXER_3200MHZ)//filter combo 13
                    {
                      filtercombo = 13;
                    }
                    else if(if_diplexer == RF_PORT_DIPLEXER_200MHZ)//filter combo 7
                    {
                      filtercombo = 7;
                    }
                    else
                    {
                      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "FIR filter is not supported with the LO frequency in nominal mode. To continue, disable the FIR filter for this port using RF.DisableTimeDomainCalibration(). Try using RF.ReadCalfactorsIF() to retrieve the calfactors manually instead.", (*i_pin).GetPinName(), (*i_pin).GetSite(), "Property", this->GetName(), "LO frequency", (FloatS)lo_freq, __FILE__, __LINE__);
                      return;
                    }

                    bool firOK = REDDRAGONTimeDomainRead->BuildFIRFilter(i_pin, num_filter_samples, filtercombo);
                    newFIRtoLoad = newFIRtoLoad || firOK;
                    REDDRAGONFIRFilterLoaded->SetCache(instance, firOK);
                  }
                  
             } //end i_pin loop
                
             //if at least one measure pin has FIR enabled during this prepare, disable the filters and then load the coefficients into the dig
             //The filter will be enabled again during StartMeasure()
             if (newFIRtoLoad)
             {
                 REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_FIR_FILTER, setup_pins, BoolM1D(num_dig_pins, false));
                 REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_FIR_FILTER_LOAD, setup_pins, REDDRAGONTimeDomainRead->_fir_filter);
             }
         }
      }  while ((p_pin = REDDRAGONSM->NextPin()));
   } //nominal mode


   if (anyMeasureUsed)
   {
       // Setup LOMux in background thread to let generator delay propagate.
       BackGroundMgr &bgMgr(BackGroundMgr::get());
       unsigned bgTaskLoMux(bgMgr.getNextTaskSequenceId()); // Background task Id for programming LoMux.
       SetupLOMuxTaskPtr loMuxTask(new SetupLOMuxTask(bgTaskLoMux, lo_freq));
       if (auto loMuxMod = REDDRAGONHW->GetLOMuxModule(RF_BRICK_1))
           loMuxTask->setMuxPorts(loMuxMod, measurePMsUsed[0]);
       if (auto loMuxMod2 = REDDRAGONHW->GetLOMuxModule(RF_BRICK_2))
           loMuxTask->setMuxPorts(loMuxMod2, measurePMsUsed[1]);
       if (!loMuxTask->muxPorts.empty()) 
           bgMgr.insertTask(loMuxTask);
   }

    // check for nominal calfactors
   bool isNominalModulation(REDDRAGONNominalCalFactor->GetCache() & RF_MODULATION);
   //if (!isNominalModulation)
   {
        //*****************************************************************
        //********************    Modulation   ****************************
        //*****************************************************************
        UTL_RF_SETUP_PIN *rfSetupPin = REDDRAGONSM->FirstPin();
        while (rfSetupPin) { // for all rfSetupPins
            // only loop through modulation setups
            if (!(rfSetupPin->IsSource()) || (rfSetupPin->IsSource() && !(rfSetupPin->IsModulated(RF_TONE_1) || rfSetupPin->IsModulated(RF_TONE_2)))) {
                rfSetupPin = REDDRAGONSM->NextPin();
                continue;
            }

            RDTimer timerAwg("AWGTimePin", 1);
            // only loop through modulation setups with selected awg pins
            PinML awgPins(rfSetupPin->GetAWGPins(RF_MODULATION_I_Q, RF_TONE_BOTH)); // all awg pins of the rf setup pin
            // properly size awg values
            int const numAwgPins(awgPins.GetNumPins());

            FloatM1D maxGainM1D(numAwgPins, 0.6);
            FloatM1D averageOffsetM1D(numAwgPins, 0.0);
            FloatM1D calOffsetM1D(numAwgPins, (isNominalModulation) ? 0.0 : UTL_VOID_VALUE); // defaulted to nominal or unselected (skipped by dsp_pr)
            FloatM1D calGainM1D  (numAwgPins, (isNominalModulation) ? 0.5 : UTL_VOID_VALUE); // defaulted to nominal or unselected (skipped by dsp_pr)
            if (REDDRAGONDebugActive) {
                std::cout << __FILE__ << ":" << __LINE__ << ": Looping rfSetupPin name = " << rfSetupPin->GetPins().GetName() << " numPins = " << rfSetupPin->GetPins().GetNumPins() << std::endl;
                rfSetupPin->Dump();
                std::cout << __FILE__ << ":" << __LINE__ << ((isNominalModulation) ? ": Using " : ": Not ") << "Nominals, numAwgPins," << numAwgPins << ", awgPins,";
                for (int idx = 0; idx < numAwgPins; ++idx)
                    std::cout << " " << awgPins[idx];
                std::cout << std::endl;
            }
            bool isAnySelected(false);
            if (!isNominalModulation) { // not Nominals
                utl_IPinML iawgPins(UTL_GetInternalPinML(awgPins));
                utl_IPinMLIter awgPinItr;
                utl_IRWFloatM1DIter calOffsetItr(calOffsetM1D, awgPinItr);
                utl_IRWFloatM1DIter calGainItr(calGainM1D, awgPinItr);
                utl_IRWFloatM1DIter averageOffsetItr(averageOffsetM1D, awgPinItr);
                utl_IRWFloatM1DIter maxGainItr(maxGainM1D, awgPinItr);
                static std::map<std::tuple<int, int, int, int>, std::tuple<double, double>> awgGainAndOffset;

                FloatM1D awgFilterFreqM1D(numAwgPins);
                std::map<int/*instance*/, double/*offset*/> offsetMap;
                std::map<int/*instance*/, double/*gain*/>   gainMap;
                
                REDDRAGONDSPPM->GetProperty(UTL_DSP_PR_FILTER_FREQUENCY, awgPins, awgFilterFreqM1D);
                if (REDDRAGONDebugActive) std::cout << __FILE__ << ":" << __LINE__ << ": awgFilterFreq," << awgFilterFreqM1D << std::endl;
                utl_IRWFloatM1DIter awgFilterFreqItr(awgFilterFreqM1D, awgPinItr);

                PinML overlayPinML(rfSetupPin->GetOverlayPins());
                REDDRAGONSourceSetup->refPortToOverlayPgid.clear();
                bool usingOverlayPins = false;   
                  
                // if overlay pins found that support pgid map, store pgid of overlay to be used to find waveform below (since DefineWaveform stores based on overlay pgid)
                if (overlayPinML != UTL_VOID && insertionLookup->supportsOverlayPgidMap())
                {
                    utl_IPinML rfOverlayPins(UTL_GetInternalPinML(overlayPinML));
                    for (utl_IPinMLIter rfOverlayPinItr(rfOverlayPins.Begin()); !rfOverlayPinItr.End(); ++rfOverlayPinItr)
                    {
                        int refChannel = rfOverlayPinItr->GetBoardChannel();

                        //convert PORTEXP pin # to base ref port pin #
                        while (refChannel > 32) refChannel -= 8;

                        int pinPgid = rfOverlayPinItr->GetPgid();
                        
                        REDDRAGONSourceSetup->refPortToOverlayPgid[refChannel] = pinPgid;
                        usingOverlayPins = true;
                    }
                }

                PinML rfPinML(rfSetupPin->GetPins());
                utl_IPinML rfPins(UTL_GetInternalPinML(rfPinML));
                rfPins.SetFilter(utl_HWAttr(REDDRAGON_DRIVER::GetRDDriver()->HWTypeREDDRAGON));
                for (utl_IPinMLIter rfPinItr(rfPins.Begin()); !rfPinItr.End(); ++rfPinItr) {
                    int port = rfPinItr->GetBoardChannel();
                    // if overlay pins being used, then use overlay pin's pgid, as was registered with DefineWaveform
                    int const pgid((usingOverlayPins && REDDRAGONSourceSetup->refPortToOverlayPgid.find(port) != REDDRAGONSourceSetup->refPortToOverlayPgid.end())? REDDRAGONSourceSetup->refPortToOverlayPgid[port] : rfPinItr->GetPgid());
                    
                    if (REDDRAGONDebugActive) std::cout << __FILE__ << ":" << __LINE__ << ": Looping rfPinItr," << rfPinItr->GetPinName() << ". Getting Mod Calfactors" << std::endl;
                    for (RF_TONE tone = RF_TONE_1; tone <= rfSetupPin->GetLastTone(); ++tone) {
                        UTL_RF_WAVEFORM const *waveform(REDDRAGONRFWM->FindRFWaveform(pgid, tone));
                        if (!waveform)
                            continue; // skip unselected tone
                        double const rfFreq((tone == RF_TONE_2) ? REDDRAGONFrequencyTone2->GetCache(rfPinItr->GetInstance()) : REDDRAGONFrequencyTone1->GetCache(rfPinItr->GetInstance()));
                        RF_GENERATOR generator(rfSetupPin->GetGenerator((RF_PORT)rfPinItr->GetBoardChannel(), tone));

                        for (RF_MODULATION_MODE modulation = RF_MODULATION_I; modulation <= RF_MODULATION_Q; ++modulation) {
                            if (!waveform || (waveform->GetSelectedModulationMode() != modulation && waveform->GetSelectedModulationMode() != RF_MODULATION_I_Q))
                                continue; // skip unselected modulation
                            if (REDDRAGONDebugActive) std::cout << __FILE__ << ":" << __LINE__ << ": Looping Tone," << tone << ", Modulation," << modulation << std::endl;
                            PinML lawgPins(rfSetupPin->GetAWGPins(modulation, tone));
                            int const numlAwgPins(lawgPins.GetNumPins());
                            if (REDDRAGONDebugActive) {
                                std::cout << __FILE__ << ":" << __LINE__ << ": numlAwgPins," << numlAwgPins << ", lAwgPins,";
                                for (int idx = 0; idx < numlAwgPins; ++idx)
                                    std::cout << " " << lawgPins[idx];
                                std::cout << std::endl;
                            }
                            // if no awg pins in the setup, skip to next tone and modulation
                            if (numlAwgPins) {
                                utl_IPinML ilawgPins(UTL_GetInternalPinML(lawgPins));
                                for (utl_IPinMLIter lawgPinItr(ilawgPins.Begin()); !lawgPinItr.End(); ++lawgPinItr) {
                                    if (REDDRAGONDebugActive)  {
                                        const utl_PinSRec &pRec = *lawgPinItr;
                                        dumpPinSRec(pRec);
                                        std::cout << __FILE__ << ":" << __LINE__ << ": inside AWG Pin Iter: " << lawgPinItr->GetResourceName() << std::endl;
                                    }
                                    if (rfPinItr->GetSite() == lawgPinItr->GetSite()) {
                                        // find awgPinItr to update awg values iterators
                                        for (awgPinItr = iawgPins.Begin(); !awgPinItr.End() && (&awgPinItr->GetTesterBusResourceItem() != &lawgPinItr->GetTesterBusResourceItem() || awgPinItr->GetSite() != lawgPinItr->GetSite() || awgPinItr->GetPgid() != lawgPinItr->GetPgid()); ++awgPinItr) ;
                                        if (awgPinItr.End()) { // should never be here because lawgPins is always a subset of awgPins
                                            UTL_ReportError(UTL_ERR_INTERNAL, "awgPins not found", *rfPinItr, lawgPinItr->GetPinName(), __FILE__, __LINE__);
                                            return;
                                        }

                                       //get Awg Type
                                       int  awgFilterIdx;
                                       int awgType;
                                       if (RF_AWG_EXTERNAL & rfSetupPin->GetResourceMode())
                                       {
                                        awgType = 2;
                                        awgFilterIdx = 1; //only 1 filter selection for AWGKS
                                       }
                                       else       //TODO FIX.  This returns a a non valid awg filter frequency for KeySite
                                       {
                                        double const awgFilterFreq(*awgFilterFreqItr);
                                        const int awgFilterIdxTmp((awgFilterFreq <= 10e6) ? 1 : (awgFilterFreq <= 50e6) ? 2 : 3); // TODO should call helper // TODO same criteria for AWGKS?
                                        awgFilterIdx = awgFilterIdxTmp;
                                        awgType = 1;
                                       }
                                        
                                        if (REDDRAGONDebugActive) std::cout << __FILE__ << ":" << __LINE__ << ": Modulation calfactors Keys: RF_PORT,1, generator," << generator << ", awgFilterIdx," << awgFilterIdx << ", awg type=" << awgType << ", rfFreq," << rfFreq <<std::endl;
                                        double *calfactors(REDDRAGONReadCalFactors->Get(REDDRAGON_AWG_MODULATION, RF_PORT(1), int(generator),awgFilterIdx, awgType, 0, 0, 0,0, rfFreq, /*interpolate*/ true, /*offset*/ NULL, /*error*/ false));
                                        if (!calfactors) { // James request we produce a warning if can't find the right cal factor instead of error and default values to 0.5 and 0.0
                                            std::ostringstream ss;
                                            ss << "Invalid Modulation calfactors: using default gains of 0.5 and default offsets of 0.0. "
                                               << "Keys: [port=1, generator=" << generator << ", awgFilter=" << awgFilterIdx << ", awg type=" << awgType << ", Frequency=" << rfFreq << "]" << std::endl;
                                            UTL_ReportWarning(ss.str().c_str());
                                        }
                                        else {
                                            if (REDDRAGONDebugActive) std::cout << __FILE__ << ":" << __LINE__ << ": valid Modulation CalFactors." << std::endl;
                                            int const modulationOffset((RF_MODULATION_I == modulation) ? 0 : 1);
                                            int instance(lawgPinItr->GetInstance());
                                            offsetMap[instance] = calfactors[1 + modulationOffset];
                                            gainMap[instance] = calfactors[3 + modulationOffset];

                                            if (REDDRAGONModulatonCalMode->GetCache() == RF_MODULATION_CAL_MODE_STATIC)
                                            {
                                                std::tuple<int, int, int, int> key = std::make_tuple ( int(generator), awgType, awgFilterIdx, instance );

                                                if (awgGainAndOffset.find(key) == awgGainAndOffset.end())
                                                {
                                                    int numFactors;
                                                    double *calfactors = REDDRAGON::REDDRAGONCAL->Get(UTL::RFFactorTypeS(REDDRAGON_AWG_MODULATION), RF_PORT(1), int(generator), awgFilterIdx, awgType, 0, 0, 0, 0, -1, /*interpolate*/false, /*offset*/NULL, &numFactors);

                                                    double maxGain = 0;
                                                    double avOffset = 0;
                                                    for (int i = 0; i < numFactors*6; i += 6)
                                                    {
                                                        maxGain = std::max(maxGain, calfactors[i + 4 + modulationOffset]);
                                                        avOffset += calfactors[i + 2 + modulationOffset];
                                                    }

                                                    avOffset/= numFactors;
                                                    awgGainAndOffset[key] = std::make_tuple(avOffset, maxGain);
                                                }

                                                *averageOffsetItr = std::get<0>(awgGainAndOffset[key]);
                                                *maxGainItr =  std::get<1>(awgGainAndOffset[key]);
                                            }

                                            if (REDDRAGONDebugActive)
                                                std::cout << "\tinstance," << instance<< ", calOffset," << offsetMap[instance] << ", calGain," << gainMap[instance] << std::endl;

                                            isAnySelected = true;                                                
                                        }
                                    } // if (rfPinSite == site)
                                } // for AWG pin iter
                            } // if numlAwgPins
                        } // for modulation mode
                        //SPR178645 Add to the customer frequency file. We currently only cal port 1
                        UTLFocusFrequencySupport::AddFocusFreqData("RF_SOURCE_MOD", 1 , rfFreq);
                    } // for tone
                } // for RF pin iter
                // Loop thru all awgpins again and update all same resource to have the same value as last one
                for (awgPinItr = iawgPins.Begin(); !awgPinItr.End(); *awgPinItr++)
                {
                    int instance(awgPinItr->GetInstance());
                    if (gainMap[instance] < 0.157) // TODO this kind of code should not be here // TODO same criteria for AWGKS?
                        gainMap[instance] = 0.157;
                    *calOffsetItr = offsetMap[instance];
                    *calGainItr = gainMap[instance];                    
                }                                                                       
            } // not Nominals

            if (isAnySelected) { // set awg offsets and gains            
                if (REDDRAGONDebugActive)
                    std::cout << __FILE__ << ":" << __LINE__ << ": awgPins," << awgPins << ", calOffsetM1D," << calOffsetM1D << ", calGainM1D," << calGainM1D << std::endl;
                REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_OFFSET_MODE, awgPins, DSPOffsetModeM1D(numAwgPins, DSP_OFFSET_INTERNAL));

                if (REDDRAGONModulatonCalMode->GetCache() == RF_MODULATION_CAL_MODE_STATIC)
                {
                    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_OFFSET, awgPins, averageOffsetM1D);
                    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_GAIN, awgPins, UTL_DSP_GAIN_STRUCT(UTL_DSP_GAIN_ANALOG_TASK, maxGainM1D));
                    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_GAIN, awgPins, UTL_DSP_GAIN_STRUCT(UTL_DSP_GAIN_DIGITAL_TASK, calGainM1D/maxGainM1D));
                }
                else
                {
                    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_OFFSET, awgPins, calOffsetM1D);
                    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_GAIN, awgPins, UTL_DSP_GAIN_STRUCT(UTL_DSP_GAIN_ANALOG_TASK, calGainM1D));
                    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_GAIN, awgPins, UTL_DSP_GAIN_STRUCT(UTL_DSP_GAIN_DIGITAL_TASK, FloatM1D(calGainM1D.GetSize(), 1))); //reset digital gain to default of 1                    
                }
            }
            
            timerAwg.endTimer();  
            
            rfSetupPin = REDDRAGONSM->NextPin();

        } // while rfSetupPin
    } // if RF_NOMINAL_CAL_FACTOR_ALL_SRC

   // turn off SBC Clock
   // when activateSBC is disposed, the clock is disabled.

} //UTL_REDDRAGON_PR_PREPARE::Write(const int& value)




//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_READ_CALFACTORS::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_READ_CALFACTORS::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    // get reference to struct
    const UTL_RF_READ_CALFACTOR_STRUCT& st = (const UTL_RF_READ_CALFACTOR_STRUCT&)value;

    // clear the previously cached value, before updating ones based on st.Task
    m_frequency = 0.0;
    m_noiseFactorType = RF_CALFACTOR_TYPE_NUM;
    m_vector2ndPort = UTL_VOID;
    m_if_frequencies = UTL_VOID;
    m_bandwidths = UTL_VOID;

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

    case UTL_RF_PR_READ_1PORTSWEPT_CALFACTOR_TASK:
        if (st.Frequency == UTL_VOID)
            m_frequency = -1;
        else
            m_frequency = st.Frequency;
        break;

    case UTL_RF_PR_READ_2PORTSWEPT_CALFACTOR_TASK:
        if (st.Frequency == UTL_VOID)
            m_frequency = -1;
        else
            m_frequency = st.Frequency;
        m_vector2ndPort = st.Pin2;
        break;

    case UTL_RF_PR_READ_IF_CALFACTOR_TASK:
        m_if_frequencies = st.Frequencies;
        m_bandwidths = st.Bandwidths;
        if (st.Elements)
           *(st.Elements) = (REDDRAGONCAL != NULL && !using_sim) ? REDDRAGONCAL->GetCalFactorNumValues( (UTL::RFFactorTypeS)REDDRAGON_SCALAR_MEASURE_IF_FREQ_DELTA_GAIN) : 0;
        break;
    case UTL_RF_PR_READ_RF_CALFACTOR_TASK:
        m_rf_frequencies = st.Frequencies;
        break;
    default: break;
    }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_READ_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// TODO: Figure out usage of RF.SetReadbackParameters() with WDSP, since WDSP does not have any DSP processing controls
//       for readback of already captured data. Validate currently error'ing when dig used is WDSP
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_READ_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// get reference to struct
	const UTL_RF_READ_SETUP_STRUCT& st = (const UTL_RF_READ_SETUP_STRUCT&)value;
	if (REDDRAGONDebugActive)
		REDDRAGON_DEBUG(RF_DEBUG_INFO, "UTL_REDDRAGON_PR_READ_SETUP::Write(DEC=%d, DDC=%f/%f FAC=%d MOD=%d)", (int)st.DecimationRatio, (double)st.Carrier, (double)st.Frequency, (int)st.UndersamplingFactor,
								(int)st.ResequenceModulo);

	// struct parameters
	BoolS read_ddc = (st.Carrier != 0.0 || st.Frequency != 0.0);
	UnsignedS read_dec = st.DecimationRatio;

    //SetDig version of these paramaters are FloatM, while these are FloatS
    //this means that if this API is used to set such values, we cannot differentiate between sites
    FloatS if_frequency(0.0);
    FloatS lo_frequency(0.0);
    FloatS carrier_frequency(st.Carrier);
    /*
        DDC - FrequencyType == RF_LO_FREQUENCY
        
        Goal here is to make sure the passed in LO frequency is what the digitizer uses to compute the tuning word.
        This is not straightforward because the RF driver passes in a Carrier and IF instead. The Logic Below will make sure
        the passed in Carrier and IF will yield the user-given LO frequency (except for a negative carrier, which will result
        in the LO being the negative equivalent of the user LO)
        
        Examples (MHz):                  
        
        //   <----------Input--------->   <--------Output---------------->
        //   Carrier FreqType Frequency   DIG-Carrier    DIG-IF    DIG_LO
        // 1.    300       LO       200           300       100       200
        // 2.    300       LO      -200          -300      -100      -200
        // 3.   -300       LO       200          -300      -100      -200
        // 4.   -300       LO      -200           300       100       200
        // 5.    300       LO         0           300       300         0
    
    */
    if (st.FrequencyType == RF_LO_FREQUENCY)
    {
        if (st.Frequency < 0) 
        {
            if_frequency = MATH.Abs(st.Frequency) - MATH.Abs(st.Carrier);
        
            carrier_frequency = carrier_frequency * -1;
            if (carrier_frequency > 0) //if carrier is + after *= -1, we have 2 negatives passed, make if freq negative
            {
                if_frequency = if_frequency * -1;
            }
        }
        else
        {
            if_frequency = MATH.Abs(st.Carrier) - MATH.Abs(st.Frequency);
            
            if (carrier_frequency < 0) //if carrier is negative, flip
                if_frequency = if_frequency * -1;
        }
    }
    /* DDC - FrequencyType == RF_IF_FREQUENCY
    
        First, calculate the expected LO frequency based on the Carrier and IF passed by the user,
        using the equations below provided by Jim M.
        
        Then, since DigHB takes in a Carrier and IF, algebra is done to derive an 'updated' IF
        that will give the calculated LO value at the Dig driver. This essentially means that
        the carrier (+ or -) will determine whether to perform an spectral inversion, while the IF
        will determine any offset from 0Hz. In general, the calculated new IF is either the exact
        user value, or that value * -1, but it depends on whether the passed in IF and Carrier are
        positive or negative.
        
        Examples (MHz):
        
        //   <----------Input--------->   <--------Output---------------->
        //   Carrier FreqType Frequency   DIG-Carrier    DIG-IF    DIG_LO
        // 1.    300       IF        50           300        50       250
        // 2.    300       IF       -50           300       -50       350
        // 3.   -300       IF        50          -300       -50      -250
        // 4    -300       IF       -50          -300        50      -350
        // 5.    300       IF         0           300         0       300
    
    */
    else 
    {                                                      
        if (st.Frequency < 0)
            lo_frequency = MATH.Abs(carrier_frequency) + MATH.Abs(st.Frequency);
        else
            lo_frequency = MATH.Abs(carrier_frequency) - MATH.Abs(st.Frequency);
        
        if (carrier_frequency < 0)
            lo_frequency = lo_frequency * -1;
        
        // derive updated if_frequency that will give the DigHB driver the lo_frequency
        // calculated above
        if_frequency = carrier_frequency - lo_frequency;
    
    }

	// loop pins
	utl_IPinML dig_pins = UTL_GetInternalPinML(REDDRAGONSM->GetDIGPins());
	utl_IPinMLIter i_pin, i_dig_pin;
	for (i_pin = pins.Begin(), i_dig_pin = dig_pins.Begin(); !i_pin.End(); i_pin++, i_dig_pin++)
	{
		int instance = (*i_pin).GetInstance();
		StringS wave("__REDDRAGON_" + REDDRAGONSM->GetDIGPins()[(*i_pin).GetPinIndex()].GetName());
		UTL_DSP_WAVEFORM* waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(REDDRAGONWM->FindWaveform(wave));
		unsigned long samples = waveform->GetPoints()[(*i_pin).GetSite()] / (read_dec * (read_ddc ? 2 : 1));
		double sample_rate = REDDRAGONConverterRate->GetCache(instance) / REDDRAGONDecimationRatio->GetCache(instance) * st.UndersamplingFactor / (read_dec * (read_ddc ? 2 : 1));
		unsigned long bin = RFS::MATH::Bin(samples, sample_rate, REDDRAGONIFFrequency->GetCache(instance), lo_frequency);
		if (REDDRAGONDebugActive)
			REDDRAGON_DEBUG(RF_DEBUG_INFO, "DDC=%c SAMPLES=%ld RATE=%f IF=%f LO=%f BIN=%ld\n", read_ddc ? 'T' : 'F', samples, sample_rate, REDDRAGONIFFrequency->GetCache(instance),
									(double)lo_frequency, bin);

		// build FIR filter
		// TODO: Needs IFF Design         REDDRAGONTimeDomainRead->BuildFIRFilter(i_pin, INT_MAX, sample_rate);

		// cache
		REDDRAGONDecimationRatioRead->SetCache(instance, read_dec);
		REDDRAGONDownConversionRead->SetCache(instance, read_ddc);
		REDDRAGONUndersamplingFactor->SetCache(instance, st.UndersamplingFactor);
		REDDRAGONSamples->SetCache(instance, samples);
		REDDRAGONSampleRate->SetCache(instance, sample_rate);
		REDDRAGONDigLOFrequency->SetCache(instance, lo_frequency);
		REDDRAGONDigIFFrequency->SetCache(instance, if_frequency);
		REDDRAGONBin->SetCache(instance, bin);
	}

	// send to dsp driver
	UTL_DSP_READ_SETUP_STRUCT setup(UTL_DSP_READ_SETUP_TASK, read_dec, carrier_frequency, if_frequency, st.UndersamplingFactor, st.ResequenceModulo);
	REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_READ_SETUP, REDDRAGONSM->GetDIGPins(), setup);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_SETUP::Write(const StringS& value)
{
	// debug
	if (REDDRAGONDebugActive)
		REDDRAGON_DEBUG(RF_DEBUG_INFO, "UTL_REDDRAGON_PR_SETUP::Write()");
    
    //Check setup pins if they're RD6 restricted. If an invalid pin found, delete the invalid setup and exit.
    if(REDDRAGON_SUPPORT::isRD6())
    {
        UTL_RF_SETUP* setup = REDDRAGONSM->GetSetupToResolve();
        
        UTL_RF_SETUP_PIN* p_pin = setup->FirstPin();
        do
        {
            utl_IPinML ipins = UTL_GetInternalPinML(p_pin->GetPins());
            
            for(utl_IPinMLIter ipin = ipins.Begin(); !ipin.End(); ++ipin)
            {   
                RF_PORT port = (RF_PORT)(*ipin).GetBoardChannel();
                
                if(!REDDRAGON_SUPPORT::isRD6Port((int)port))
                {
                    std::stringstream ss;
                    ss << "Invalid setup pins. RD6 only supports RF ports below 17.";
                    StringS pinName = (*ipin).GetPinName();
                    REDDRAGONSM->DeleteSetup(setup->GetSetupName());
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, ss.str().c_str(), UTL_VOID, NO_SITES, "Property", GetName(), "Pin", pinName, __FILE__, __LINE__);
                    return;  
                }
            }
        }
        while ((p_pin = REDDRAGONSM->GetSetupToResolve()->NextPin()));
        
    }
    
	// Not going to use the passed in value, eventually might get rid of it.
	UTL_RF_SETUP* setup_tr = REDDRAGONSM->GetSetupToResolve();
    
    // Bail out in a mixed brick system with Dragon if the setup is not applicable
    if (!setup_tr->IsHWTypeValid(REDDRAGON_DRIVER::GetRDDriver()->HWTypeREDDRAGON))
        return;
        
	StringS value_setup(setup_tr->GetSerialMapName());
	int lc = setup_tr->GetSerialMapSize();
	bool src, msr;
	bool ok = false;
	int lc2 = 0;
	m_extended = false; // default to false for a new setup

	// Check for a valid Serial Map name
	if (value_setup == UTL_VOID)  // Old code without serial map
	{
		// Setup the correct map sizes.  Size of 1 for no serial map
		UTL_RF_SETUP_PIN* p_pin = REDDRAGONSM->GetSetupToResolve()->FirstPin();
		do
		{
			p_pin->AllocMaps(1);

			// loop through setup pins and mark measure extended if any pins are measure extended
			// HMM driver handles the case where some are measure extended and others are not
			if (!m_extended)
				m_extended = p_pin->IsMeasureExtended();
		}
		while ((p_pin = REDDRAGONSM->GetSetupToResolve()->NextPin()));


		// check for user reserved dsp (awg and dig) resources and mark them as unavailable for resolver

		ResolveReservedResources(src, msr);

		// mark port modules used for source and measure, rejecting multiple ports used per port module
		if (src || msr)
			ok = CheckPortModuleConstraint();

		// resolve generators and awgs

		if (src && ok)
		{
			// clear generator usage
			for (unsigned short i = 0; i <= REDDRAGON_SOURCE_GENERATORS; i++)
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
		REDDRAGONSM->SetResolved(ok);
	}

	else // New code with serial map
	{
		if (!value_setup.Valid())  // If it's not UTL_VOID it had better be valid
		{
			std::cout << "In UTL_REDDRAGON_PR_SETUP2::Write with invalid map = " << value_setup << std::endl;
			return;
		}

		SerMap smap = value_setup;
		SerMapIter smap_iter(smap);

		// Setup the correct map sizes
		UTL_RF_SETUP_PIN* p_pin = REDDRAGONSM->GetSetupToResolve()->FirstPin();
		do
		{
			p_pin->AllocMaps(lc);
		}
		while ((p_pin = REDDRAGONSM->GetSetupToResolve()->NextPin()));

		for (smap_iter.Begin(), lc2 = 0; !smap_iter.End(); smap_iter++, lc2++)
		{
			// SerMapIter* sm_test_iter = UTLSerMapIterSupport::GetSerMapIterPtr();
			int lpc = UTLSerMapIterSupport::GetSerMapIterCurrentLoopIndex();
			if (lpc == -1)
				lpc = 1;
			// int lpm = UTLSerMapIterSupport::GetSerMapIterMaxLoopIndex();
			// const char* ln = UTLSerMapIterSupport::GetSerMapIterName();

			// Setup the correct maps
			UTL_RF_SETUP_PIN* p_pin = REDDRAGONSM->GetSetupToResolve()->FirstPin();
			do
			{
				p_pin->SetMaps(lpc - 1);  // Set the current map to the correctly indexed map (0 based)
			}
			while ((p_pin = REDDRAGONSM->GetSetupToResolve()->NextPin()));

			// check for user reserved dsp (awg and dig) resources and mark them as unavailable for resolver
			ResolveReservedResources(src, msr);

			// mark port modules used for source and measure, rejecting multiple ports used per port module
			if (src || msr)
				ok = CheckPortModuleConstraint();

			// resolve generators and awgs
			if (src && ok)
			{
				// clear generator usage
				for (unsigned short i = 0; i <= REDDRAGON_SOURCE_GENERATORS; i++)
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
		REDDRAGONSM->SetResolved(ok);
	}

//	ok = ResolveSource(); //BTJ Why is this here? Merge error?

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_SOURCE_NOISE_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// caches the noise setup, turns noise source off
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_SOURCE_NOISE_SETUP::Write(const utl_IPinML& pins, const FloatM1D& frequency)
{
    // debug
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "UTL_REDDRAGON_PR_SOURCE_NOISE_SETUP::Write()");
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

    // enable clocks
    RFSystem::BrickClockContext activateSBC(hwc, *REDDRAGONHW);

    // loop pins
    utl_IPinMLIter i_pin;
    utl_IRFloatM1DIter i_frequency(frequency, i_pin);
    for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
    {
        // get pin info
        int instance = (*i_pin).GetInstance();
        RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();

        // cache data
        SetCache(instance, *i_frequency);
        REDDRAGONConnection->SetCache(instance, CONNECT_OFF);
        REDDRAGONNoiseSourceConnection->SetCache(instance, CONNECT_ON);
        
        REDDRAGONNoiseSourceFrequency->SetCache(instance, *i_frequency);

        REDDRAGONNoiseSourceFrequency->SetCache(instance, *i_frequency);

        // add frequency to focus frequency file. Need Source DSA Cal factors too
        UTLFocusFrequencySupport::AddFocusFreqData("RF_SETUP_NOISE", port, *i_frequency);
        UTLFocusFrequencySupport::AddFocusFreqData("RF_SETUP_SOURCE", port, *i_frequency);
    }

    // set noise source off
    REDDRAGONNoiseSource->Write(pins, RFNoiseSourceM1D(pins.GetNumPins(), RF_NOISE_OFF));

    // hardware dump
    if (REDDRAGONDebugActive) REDDRAGONHW->Dump();

    // disable clocks
    // when activateSBC is disposed, the clock is disabled.
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_SOURCE_SETUP::Write NEW
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_SOURCE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    // debug
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\n***********************************************\nUTL_REDDRAGON_PR_SOURCE_SETUP::Write()\n");
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

    // enable sbc clock
    RFSystem::BrickClockContext activateSBC(hwc, *REDDRAGONHW);

    // get reference to struct
    const UTL_RF_SOURCE_STRUCT& st = (const UTL_RF_SOURCE_STRUCT&) value;

    // spr191844: request for quicker level transitions in maxLevel mode w/o blanking the source
    bool uninterruptedSource(st.SourceLevelMode == RF_SOURCE_UNINTERRUPTED);

    REDDRAGON_DEBUG(RF_DEBUG_INFO, "\t--> uninterruptedSource=%d \n", uninterruptedSource);

    // get # of tones
    unsigned short tones = REDDRAGONSM->GetTones();
    RF_TONE last_tone = REDDRAGONSM->GetLastTone();

    // get split status
    bool split = REDDRAGONSM->IsSplit();
    if (split) 
    { 
        // Check split licensing
        const unsigned numLicenseNeeded(1);
        stgcore::Licensing::InstanceContext ctx { stgcore::Licensing::InstanceContext::Mode::PerSession };
        unsigned numRDSRCSPLITLicense = RDSRCSPLIT.CheckAndAcquireLicenses(numLicenseNeeded);

        if (numRDSRCSPLITLicense < numLicenseNeeded) {
            std::stringstream ss;
            ss << "No license found for splitting source to multiple ports.";
            ss << " This feature requires 1 RDSRCSPLIT license.";
            ss << " " << numRDSRCSPLITLicense << " RDSRCSPLIT licenses acquired.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, ss.str().c_str(), UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
            return;
        }
    }


    bool isVector = REDDRAGONSM->IsVector();

    bool skipRedundantPins = (st.SkipRedundantPins != UTL_VOID)? (bool)st.SkipRedundantPins : false;
    bool overlay_mode_split = skipRedundantPins;
    
    // If user in DCV passed in BoolS to Check for Interpolation, set it to initial state = false
    // (will be changed to true later if source path interpolation is used)
    if (st.CheckForInterpolation != UTL_VOID)
        st.CheckForInterpolation = false;

    static RFSystem::OverlayInsertionLossLookup *insertionLookup(RFSystem::OverlayInsertionLossLookup::getLookup(REDDRAGON_DRIVER::GetRDDriver()->HWTypeREDDRAGON));
    

    //using RFUserCal
    bool s2p_file = false;
    
    // check for nominal cal factors (DCV only)
    const RF_NOMINAL_CAL_FACTOR nominal = REDDRAGONNominalCalFactor->GetCache();
    bool isNominalMode = (nominal & (RF_SRC_OUT_DSA_REL_GAIN | RF_SRC_PA_IN_PATH_REL_GAIN));
    
    bool enableGenCorrection = !isVector && !isNominalMode; //dont use the Gen correcton calfactor if Vector Mode or Nominal Mode
    
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\nNominal Mode: %d\nSplit Mode: %d\nNum Tones: %d\n", (int) isNominalMode, split, tones);
    
    // check for forced path (dcv only)
    RF_SRC_PATH forced_path = (st.Task == UTL_RF_SOURCE_PATH_TASK && st.Path != UTL_VOID) ? (RF_SRC_PATH) st.Path : RF_SRC_PATH_UNKNOWN;
    
    if (st.Task == UTL_RF_SOURCE_DSA_TASK)
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "SetSource API with DSAs not supported in Red Dragon.", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
        return;
    }

    // temporary storage for path and locked mode (per brick for split, per port for Gen Per Port)
    bool locked_split[2] = { false, false };
    RF_SRC_PATH locked_path_split[2] = { RF_SRC_PATH_UNKNOWN, RF_SRC_PATH_UNKNOWN };
    RF_SRC_PATH path_split[2] = { forced_path, forced_path };
    
    //Gen Per Port
    RF_SRC_PATH path_GPP[REDDRAGON_PORTS];
    bool locked_GPP[REDDRAGON_PORTS];
    RF_SRC_PATH locked_path_GPP[REDDRAGON_PORTS];

    // temporary storage (per port)
    double expected_level[REDDRAGON_PORTS];  //Average power
    double expected_level_peak[REDDRAGON_PORTS];  //Peak power
    double expected_level_perTone[REDDRAGON_PORTS][2];
    double papr_port_tone[REDDRAGON_PORTS][2];
    double target_level[REDDRAGON_BRICKS][2] = { { -200.0, -200.0 }, { -200.0, -200.0 } };
    double dut_gain[REDDRAGON_PORTS];
    double user_offset[REDDRAGON_PORTS];
    double max_expected_level_GPP[REDDRAGON_PORTS];
    double s2p[REDDRAGON_PORTS][2];
    bool refPortIsActive[REDDRAGON_BRICKS] = { false, false };
    int overlay_port_number[REDDRAGON_PORTS];
    int overlay_pin_resource[REDDRAGON_PORTS];
    double overlay_port_loss_nominal_GPP[REDDRAGON_PORTS];    
    double overlay_port_gain_delta[REDDRAGON_PORTS];    
    
    for (RF_PORT port = RF_PORT_1; port <= REDDRAGON_PORTS; ++port)
    {
        expected_level[port - RF_PORT_1] = -200.0;
        expected_level_peak[port - RF_PORT_1] = -200.0;
        expected_level_perTone[port - RF_PORT_1][0] = -200.0;
        expected_level_perTone[port - RF_PORT_1][1] = -200.0;
        max_expected_level_GPP[port - RF_PORT_1] = -200.0;
        papr_port_tone[port - RF_PORT_1][0] = 0.0;
        papr_port_tone[port - RF_PORT_1][1] = 0.0;
        dut_gain[port - RF_PORT_1] = 0.0;
        user_offset[port - RF_PORT_1] = 0.0;
        s2p[port - RF_PORT_1][0] = 0.0;
        s2p[port - RF_PORT_1][1] = 0.0;
        
        path_GPP[port - RF_PORT_1] = forced_path;
        locked_GPP[port - RF_PORT_1] = false;
        locked_path_GPP[port - RF_PORT_1] = RF_SRC_PATH_UNKNOWN;
        overlay_port_number[port - RF_PORT_1] = -1;
        overlay_port_loss_nominal_GPP[port - RF_PORT_1] = 0;
        overlay_port_gain_delta[port - RF_PORT_1]  = 0;
        overlay_pin_resource[port - RF_PORT_1] = -1;
    }
    
    //used across the function
    const int i_tone1 = 0;
    const int i_tone2 = RF_TONE_2 - RF_TONE_1;

    // store max expected level for split mode (per brick)
    double max_expected_level[2] = { -200.0, -200.0 };
    double papr_brick_tone[REDDRAGON_BRICKS][2] = { { 0, 0 }, { 0, 0 } };

    // save the lowest frequency when dual tone (per brick)
    double lowest_frequency[2] = { 0.0, 0.0 };

    // used to determine if ports are adjacent active or not in split mode
    bool brick_used[REDDRAGON_SYSTEM_BRICKS] = { false, false };
    bool module_used[REDDRAGON_SYSTEM_BRICKS][REDDRAGON_PORT_MODULES] = { { false, false, false, false }, { false, false, false, false } };

    //used to keep track of mux out gain block for the path that is selected, used at the end to set the Mux Out for all ports
    bool mux_gain_of_used_path[2] = { false, false };
    
    //used to determine which mux/brick is doing the split mode (a split setup always uses the same mux module/ brick)
    RF_MODULE muxUsed = RF_MODULE_1;    

    // check RD license
    if (st.Frequency1.AnyGreater(6e9)) {
        const unsigned numLicenseNeeded(1);
        stgcore::Licensing::InstanceContext ctx { stgcore::Licensing::InstanceContext::Mode::PerSession };
        unsigned numRDSRC8P5GLicense = RDSRC8P5G.CheckAndAcquireLicenses(numLicenseNeeded);

        if (numRDSRC8P5GLicense < numLicenseNeeded) {
            std::stringstream ss;
            ss << "No license found for Tone 1 Sourcing 6GHz to 8.5GHz.";
            ss << " This feature requires 1 RDSRC8P5G license.";
            ss << " " << numRDSRC8P5GLicense << " RDSRC8P5G licenses acquired.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, ss.str().c_str(), UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
            return;
        }
    }

    //if generator is below this level, we will set generator to this level and use DSA to compensate for rest
    double REDDRAGON_GEN_LOW_LEVEL_THRESHOLD = -23;

    FloatM1D levelM1D = st.Level1;
    // loop all pins
    utl_IPinMLIter i_pin;
    utl_IRWFloatM1DIter i_level1(levelM1D, i_pin);
    utl_IRFloatM1DIter i_frequency1(st.Frequency1, i_pin);
    utl_IRFloatM1DIter i_level2, i_frequency2;
    if (tones == 2)
    {
        i_level2.Install(i_pin);
        i_level2.Install(st.Level2);
        i_frequency2.Install(i_pin);
        i_frequency2.Install(st.Frequency2);

        // check RD license
        if (st.Frequency2.AnyGreater(6e9)) {
            const unsigned numLicenseNeeded(1);
            stgcore::Licensing::InstanceContext ctx { stgcore::Licensing::InstanceContext::Mode::PerSession };
            unsigned numRDSRC8P5GLicense = RDSRC8P5G.CheckAndAcquireLicenses(numLicenseNeeded);

            if (numRDSRC8P5GLicense < numLicenseNeeded) {
                std::stringstream ss;
                ss << "No license found for Tone 2 Sourcing 6GHz to 8.5GHz.";
                ss << " This feature requires 1 RDSRC8P5G license.";
                ss << " " << numRDSRC8P5GLicense << " RDSRC8P5G licenses acquired.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, ss.str().c_str(), UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
                return;
            }
        }
    }

   bool overlay_port_active = false;
    utl_IRFloatM1DIter i_overlay_ports; 
    if(st.OverlayPorts != UTL_VOID)
    {
        overlay_port_active = true;
        i_overlay_ports.Install(i_pin);
        i_overlay_ports.Install(st.OverlayPorts);  
    }      

    double overlay_port_loss_nominal[REDDRAGON_BRICKS] = {0, 0};    

    //We need to get the user_offset and overlay port numbers in terms of loaded_sites when in Split Mode
    if (split)
    {
        int const numPins(pins.GetNumPins());
        for (SiteIter siteItr(LoadedSites.Begin()); !siteItr.End(); ++siteItr)
        {
            SITE const site(siteItr.GetValue());
            for (int pinIdx(0); pinIdx < numPins; ++pinIdx)
            {
                utl_PinSRec const &psrec(pins.GetFilteredPinRec(site, pinIdx));
                int i_port = psrec.GetBoardChannel() - RF_PORT_1;
                user_offset[i_port] = REDDRAGONSourceLevelOffset->GetCache(psrec.GetInstance());
                if (overlay_port_active)
                {
                    overlay_port_number[i_port] = st.OverlayPorts[site][pinIdx];
                    if (overlay_port_number[i_port] > REDDRAGON_PORTS)
                        overlay_pin_resource[i_port] = psrec.GetResource();   
                    
                }
            }
        }
    }


    /************************************************************************
     ****** INITIAL SET UP OF VARIABLES AND CACHE ***************************
    
       1. Define expected_level[port] based on whether 2-tone or not
       2. Define expected_level_peak[port] and add PaPR if applicable
       3. Save Path and locked status (in case of locked mode)
       4. Cache in the driver values like frequency and level for each instance (port based)
       
    **********************************CHAPTER 1*******************************/
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\n\t****** INITIAL VARS + CACHING ****************\n");
    
    Cosmos::BitMask processedPins;
    for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
    {

        // get pin info
        SITE site = (*i_pin).GetSite();
        int instance = (*i_pin).GetInstance();
  
        RF_PORT port = (RF_PORT) (*i_pin).GetBoardChannel();
        RF_BRICK brick = REDDRAGON_BRICK_PORT(port);

        unsigned short i_brick = brick - RF_BRICK_1;
        unsigned short i_module = REDDRAGON_PORT_MOD(port) - RF_MODULE_1;
        unsigned short i_port = port - RF_PORT_1;

        if (skipRedundantPins)
        {
            if (processedPins[i_pin->GetResource()])
                continue;
            processedPins += i_pin->GetResource(); // mark this pin as processed
        }

        if(overlay_port_active & !split)
        {
            overlay_port_number[i_port] = *i_overlay_ports;
            
            if (overlay_port_number[i_port] > REDDRAGON_PORTS)
                overlay_pin_resource[i_port] = (*i_pin).GetResource();
        }

        brick_used[i_brick] = true;
        module_used[i_brick][i_module] = true;

        // calculate dut gain (based on S2P file)
        dut_gain[i_port] = (s2p_file ? 10.0 * log10(s2p[i_port][0] * s2p[i_port][0] + s2p[i_port][1] * s2p[i_port][1]) : (double) 0.0);

        // get user offset
        user_offset[i_port]= REDDRAGONSourceLevelOffset->GetCache(instance);
        if(isVector)
        {
            // overlay callback mechanism to get overlay path loss
            if(insertionLookup)
            {
                //TODO: hard coded genOpt1 for vector here?
                double overlay_loss = insertionLookup->getOverlaySourceCalFactorDelta(i_pin->GetResource(), *i_level1 , *i_frequency1, st.Performance == RF_PERFORMANCE_HIGH_LINEARITY, isNominalMode,skipRedundantPins, st.Path, 1); 
                *i_level1 = *i_level1 - overlay_loss;
            }
        }

        // calculate expected level
        expected_level[i_port] = 10.0 * log10(pow(10.0, *i_level1 / 10.0) + (tones == 2 ? pow(10.0, *i_level2 / 10.0) : 0.0)) - (user_offset[i_port] + dut_gain[i_port]);
        expected_level_peak[i_port] = expected_level[i_port];
        expected_level_perTone[i_port][0] = *i_level1;
        if (tones == 2)
            expected_level_perTone[i_port][1] = *i_level2;
        else
            expected_level_perTone[i_port][1] = *i_level1;

        //highest_frequency[i_brick] = f1;
        if (tones == 2)
        {
            lowest_frequency[i_brick] = (*i_frequency1 < *i_frequency2 ? *i_frequency1 : *i_frequency2);
            //highest_frequency[i_brick] = (*i_frequency1 > *i_frequency2 ? *i_frequency1 : *i_frequency2);
        }
        else
            lowest_frequency[i_brick] = *i_frequency1;


        if (REDDRAGONPathMode->GetCache(instance) == RF_PATH_LOCKED)
        {
            locked_split[i_brick] = true;
            locked_path_split[i_brick] = REDDRAGONSourcePath->GetCache(instance);
            
            locked_path_GPP[i_port] = REDDRAGONSourcePath->GetCache(instance);
            locked_GPP[i_port] = true;
        }

        //Peak power combined
        expected_level_peak[i_port] = expected_level[i_port];  //Average total power, now add in PAR


        //Check whether PaPR is used, and if so, apply it to expected peak level  
        if (REDDRAGONModulation->GetCache(instance))  // modulation enabled
        {
            if(!REDDRAGONSM->IsModulated(RF_TONE_1) && !(REDDRAGONSM->IsMultiTone() && REDDRAGONSM->IsModulated(RF_TONE_2)))
                REDDRAGONModulation->SetCache(instance, false);
            
            //if using PORTEXP, waveform defined with overlay pgid via DefineWaveform, need to get overlay pgid
            int const pgid = (overlay_port_active && refPortToOverlayPgid.find(port) != refPortToOverlayPgid.end())? 
                                                                                refPortToOverlayPgid[port] :
                                                                                (*i_pin).GetPgid();
                                            
            if (REDDRAGONSM->IsModulated(RF_TONE_1))  // tone1 in modulation mode
            {
                UTL_RF_WAVEFORM const *waveform(REDDRAGONRFWM->FindRFWaveform(pgid, RF_TONE_1));
                if (waveform)
                    papr_port_tone[i_port][RF_TONE_1] = waveform->GetPapr()[site];
                else
                    //if waveform not found, Prepare() not called yet, grab it from the cache instead
                    papr_port_tone[i_port][RF_TONE_1] = REDDRAGONSourcePAPRTone1->GetCache(instance);

                expected_level_peak[i_port] += papr_port_tone[i_port][RF_TONE_1];
                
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

            if (REDDRAGONSM->IsMultiTone() && REDDRAGONSM->IsModulated(RF_TONE_2))  // tone2 in modulation mode
            {
                UTL_RF_WAVEFORM const *waveform(REDDRAGONRFWM->FindRFWaveform(pgid, RF_TONE_2));
                if (waveform)
                    papr_port_tone[i_port][RF_TONE_2] = waveform->GetPapr()[site];
                else
                    //if waveform not found, Prepare() not called yet, grab it from the cache instead
                    papr_port_tone[i_port][RF_TONE_2] = REDDRAGONSourcePAPRTone2->GetCache(instance);
                    
                expected_level_peak[i_port] += papr_port_tone[i_port][RF_TONE_2];
                    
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

        // define max expected level per brick or per port
        if (split)
        {
            if(expected_level_peak[i_port] > max_expected_level[i_brick])
                max_expected_level[i_brick] = (st.MaxLevel == UTL_VOID) ? (FloatS) expected_level_peak[i_port] : st.MaxLevel + papr_port_tone[i_port][RF_TONE_1] + papr_port_tone[i_port][RF_TONE_2];
        }
        else
        {
            if(expected_level_peak[i_port] > max_expected_level_GPP[i_port])
                max_expected_level_GPP[i_port] = (st.MaxLevel == UTL_VOID) ? (FloatS) expected_level_peak[i_port] : st.MaxLevel + papr_port_tone[i_port][RF_TONE_1] + papr_port_tone[i_port][RF_TONE_2];
        }
        
        // cache values
        REDDRAGONFrequencyTone1->SetCache(instance, *i_frequency1);
        REDDRAGONLevelTone1->SetCache(instance, *i_level1);
        REDDRAGONFrequencyTone2->SetCache(instance, (tones == 2 ? *i_frequency2 : 0.0));
        REDDRAGONLevelTone2->SetCache(instance, (tones == 2 ? *i_level2 : -200.0));
        REDDRAGONConnection->SetCache(instance, CONNECT_ON);
        REDDRAGONNoiseSourceConnection->SetCache(instance, CONNECT_OFF);
        REDDRAGONNoiseSource->SetCache(instance, RF_NOISE_OFF);

         // send to focus frequency file, ignore for vector and swept tasks since they do this separately
        if(!isVector)
        {
            UTLFocusFrequencySupport::AddFocusFreqData("RF_SETUP_SOURCE", port, *i_frequency1, *i_level1);
            if (tones == 2) UTLFocusFrequencySupport::AddFocusFreqData("RF_SETUP_SOURCE", port, *i_frequency2, *i_level2);
        }

        if (REDDRAGONDebugActive)
        {
            REDDRAGON_DEBUG(RF_DEBUG_INFO, "\n\t-- PORT %d BRICK %d --\n", port, brick);
            REDDRAGON_DEBUG(RF_DEBUG_INFO, "\texpected_level = %.2f\n", expected_level[i_port]);
                
            if (tones == 2)
                REDDRAGON_DEBUG(RF_DEBUG_INFO, "\texpected_level_perTone[tone1] = %.2f, [tone2] = %.2f\n", expected_level_perTone[i_port][0], expected_level_perTone[i_port][1]);
            else
                REDDRAGON_DEBUG(RF_DEBUG_INFO, "\texpected_level_perTone[tone1] = %.2f\n", expected_level_perTone[i_port][0]);
            
            REDDRAGON_DEBUG(RF_DEBUG_INFO, "\texpected_level_peak (+PaPR) = %.2f\n---\n", expected_level_peak[i_port]);
            REDDRAGON_DEBUG(RF_DEBUG_INFO, "\tmax_expected_level_GPP (+PaPR) = %.2f\n---\n", max_expected_level_GPP[i_port]);
        }

        if (insertionLookup && !isNominalMode && !isVector)
        {        
            if (split)
            {    
                //get nominal path loss for the overlay ports
                if(overlay_port_number[i_port] > REDDRAGON_PORTS)
                {
                    overlay_port_loss_nominal[i_brick] = insertionLookup->getOverlayLossNominal(overlay_pin_resource[i_port], lowest_frequency[i_brick], overlay_mode_split ? 2/*split*/ : 1/*mux*/, false);
                }
                else //get nominal path loss for the base ports
                {
                    if (insertionLookup->supportsOverlayPortExp() && port >= REDDRAGON_FIRST_REF_PORT)
                    {
                        overlay_port_loss_nominal[i_brick] = insertionLookup->getOverlayLossNominal(i_pin->GetResource(), lowest_frequency[i_brick], overlay_mode_split ? 2/*split*/ : 1/*mux*/, true);
                    }
                }
            }
            else
            {
                if(overlay_port_number[i_port] > REDDRAGON_PORTS)//get nominal path loss for the overlay ports
                {
                    overlay_port_loss_nominal_GPP[i_port] = insertionLookup->getOverlayLossNominal(overlay_pin_resource[i_port], *i_frequency1, overlay_mode_split ? 2 : 1, false);
                }
                else//get nominal path loss for the base ports
                {
                    if (insertionLookup->supportsOverlayPortExp() && port >= REDDRAGON_FIRST_REF_PORT)
                    {
                        overlay_port_loss_nominal_GPP[i_port] = insertionLookup->getOverlayLossNominal(i_pin->GetResource(), *i_frequency1, overlay_mode_split ? 2 : 1, true);
                    }
                }
            }
        }
    }  // end ipin loop

    if (skipRedundantPins) processedPins.clear();


    if (REDDRAGONDebugActive && split) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\tmax_expected_level[BRICK1] = %.2f, [BRICK2] = %.2f\n", max_expected_level[0], max_expected_level[1]);

    // cache non pin based properties
    REDDRAGONSourcePerformance->SetCache(st.Performance);

    BackGroundMgr &bgMgr(BackGroundMgr::get());
    unsigned bgTaskSetGen   (bgMgr.getNextTaskSequenceId()); // Background generator programming group
    unsigned bgTaskInputDsa (bgMgr.getNextTaskSequenceId()); // Background mux programming group.  Runs after generators are done.
    SetupMuxInputTaskPtr muxGroup(new SetupMuxInputTask(bgTaskInputDsa));
    // Split Mode: determine path and get source path factors per brick
    REDDRAGON_SRC_FACTORS factors_split[2];
    REDDRAGON_SRC_FACTORS reference_factors[2];  //Store the reference to recall later
    unsigned short ref_paCode[2] { SRC_PA_REF_CODE, SRC_PA_REF_CODE };
    //                     MUX_MODULE              MUX_MODE  DSA_VALUE
    std::vector<std::tuple<REDDRAGON::REDDRAGON_MUX_MODULE *,RF_MUX_MODE, double> > inputDSAs;


    // Gen Per Port: determine path and source path factors per pin
    REDDRAGON_SRC_FACTORS factors_GPP[REDDRAGON_PORTS];

    //determine bricks used
    RF_BRICK first_brick = (brick_used[0] ? RF_BRICK_1 : RF_BRICK_2);
    RF_BRICK last_brick = (brick_used[1] ? RF_BRICK_2 : RF_BRICK_1);

    /*************************************************************************
     ********** DETERMINE PATH + FACTORS TO USE ******************************
    
       1. Figure out Path based on Freq, Level and Performance Mode
       2. Determine whether will be using Target Level, or just normal expected user level
       3. Get factors for that path (mux gain on/off, port gain on/off)
       
    **********************************CHAPTER 2*********************************/
    
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\n\t****** PATH + FACTORS ****************\n");
    
    if (split) //Loop <per brick> for split mode, loop <per pin> for Gen PP
    {
        for (RF_BRICK brick = first_brick; brick <= last_brick; ++brick)
        {
            unsigned short i_brick = brick - RF_BRICK_1;

            // determine path (if not forced or locked) and get its factors
            if (path_split[i_brick] == RF_SRC_PATH_UNKNOWN)
            {
                if (locked_split[i_brick])
                    path_split[i_brick] = locked_path_split[i_brick];
                else
                    path_split[i_brick] = REDDRAGON_SUPPORT::GetSourcePath(max_expected_level[i_brick] - overlay_port_loss_nominal[i_brick], lowest_frequency[i_brick], st.Performance == RF_PERFORMANCE_HIGH_LINEARITY);
            }
            
            factors_split[i_brick] = REDDRAGON_DATA::GetSourceFactors(path_split[i_brick]);

            mux_gain_of_used_path[i_brick] = factors_split[i_brick].mux_gain;

            REDDRAGON_DEBUG(RF_DEBUG_INFO, "\tBRICK=%d PATH=%d\n", brick, path_split[i_brick]);
            REDDRAGON_DEBUG(RF_DEBUG_INFO, "\tFACTORS: [MUX GAIN: %d | PORT GAIN: %d]\n---\n", factors_split[i_brick].mux_gain, factors_split[i_brick].port_gain);
        }
            
    }
    else // Gen Per Port - Loop pins rather than bricks
    {
        for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
        {
    
            // get pin info
            //SITE site = (*i_pin).GetSite();
            //int instance = (*i_pin).GetInstance();
            //int const pgid((*i_pin).GetPgid());
            RF_PORT port = (RF_PORT) (*i_pin).GetBoardChannel();
            unsigned short i_port = port - RF_PORT_1;
            //RF_BRICK brick = REDDRAGON_BRICK_PORT(port);
            
            if (skipRedundantPins)
            {
                if (processedPins[i_pin->GetResource()])
                    continue;
                processedPins += i_pin->GetResource(); // mark this pin as processed
            }         
 
            RF_SRC_PATH path = forced_path;
            if (path == RF_SRC_PATH_UNKNOWN)
            {
                if (locked_GPP[i_port])
                    path_GPP[i_port] = locked_path_GPP[i_port];
                else
                    path_GPP[i_port] = REDDRAGON_SUPPORT::GetSourcePath(max_expected_level_GPP[i_port] - overlay_port_loss_nominal_GPP[i_port], *i_frequency1, st.Performance == RF_PERFORMANCE_HIGH_LINEARITY);
            }
            
            factors_GPP[i_port] = REDDRAGON_DATA::GetSourceFactors(path_GPP[i_port]);
            
            REDDRAGON_DEBUG(RF_DEBUG_INFO, "\tPORT=%d PATH=%d\n", port, path_GPP[i_port]);
            REDDRAGON_DEBUG(RF_DEBUG_INFO, "\tFACTORS: [MUX GAIN: %d | PORT GAIN: %d]\n---\n", factors_GPP[i_port].mux_gain, factors_GPP[i_port].port_gain);
            
        } //end i_pin loop
        if (skipRedundantPins) processedPins.clear();
    
    } //end Split/Gen Per Port path and factors selection
    

    // * Variables used in both Split/GPP *
    //
        double gain[REDDRAGON_PORTS][2];  // [port][tone]
        double avg_level[REDDRAGON_PORTS][2];  // [port][tone]
        double peak_level[REDDRAGON_PORTS][2];  // [port][tone]
        double total_papr[REDDRAGON_PORTS];  // used to track combined Papr for PA operating point determination
    
    // * Gen Per Port Specific Variables * (tracks based on port, since each port will be independent and have its own generator)
    //
    double gen_level_GPP[REDDRAGON_PORTS][2];
    double frequency_GPP[REDDRAGON_PORTS][2];
    double compLeftForTone_GPP[REDDRAGON_PORTS][2];
    bool mux_in_dsa_needed_GPP[REDDRAGON_PORTS][2];
    bool useTargetLevelHighSNR_GPP[REDDRAGON_PORTS][2];

    /////////////////////////////////////////
    
    // * Split mode specific Variables * (tracks based on brick and tone, since with split setup all pins of brick have these same values)
    //
        double min_gain[2] = { 200.0, 200.0 };  // [brick]
    double frequency_split[2][2] = { { 0.0, 0.0 }, { 0.0, 0.0 } };   // [brick][tone]
    double gen_level_split[2][2] = { { -200.0, -200.0 }, { -200.0, -200.0 } };  // [brick][tone]
    double compLeftForTone_split[2][2] = { { 0, 0 }, { 0, 0 } };
    bool mux_in_dsa_needed_split[2][2] = { { false, false }, { false, false } };
    bool useTargetLevelHighSNR_split[2] = { false, false };    
    
    //used to store Gen correction calfactor
    double genCorrection_split[2][2] = { { 0.0, 0.0 }, { 0.0, 0.0 } };  // [brick][tone]
    
    double target_level_perPort[REDDRAGON_PORTS][2]; //keep target level per port in order to get the reference port's target levels after looping all ports

    
        RF_PORT reference_port[2] = { RF_PORT_NONE, RF_PORT_NONE };  //[brick]
        RF_PORT anyActive_port_onBrick[2] = { RF_PORT_NONE, RF_PORT_NONE };  //[brick]
        double anyActive_frequency_onBrick[2][2] = {{-1, -1}, {-1, -1}}; //[brick][tone]
        int reference_instance[2] = { -1, -1 }; //[brick]

        RF_TONE reference_tone[2] = { RF_TONE_1, RF_TONE_1 };  //[brick]

        double highest_level[2][2] = { { -200.0, -200.0 }, { -200.0, -200.0 } };  // [brick][tone]
        RF_PORT highest_level_port[2][2] = {{RF_PORT_NONE, RF_PORT_NONE}, {RF_PORT_NONE, RF_PORT_NONE}};  //track highest level port
    /////////////////////////////////////////
    
    //initialize port-based data
    for (unsigned short p = 0; p < REDDRAGON_PORTS; ++p)
    {
        gain[p][i_tone1] = 0.0;
        gain[p][i_tone2] = 0.0;
        avg_level[p][i_tone1] = peak_level[p][0] = -200.0;
        avg_level[p][i_tone2] = peak_level[p][1] = -200.0;
        total_papr[p] = 0.0;
        
        gen_level_GPP[p][i_tone1] = -200.0;
        gen_level_GPP[p][i_tone2] = -200.0;
        
        frequency_GPP[p][i_tone1] = 0.0;
        frequency_GPP[p][i_tone2] = 0.0;
        
        compLeftForTone_GPP[p][i_tone1] = 0.0;
        compLeftForTone_GPP[p][i_tone2] = 0.0;
        
        mux_in_dsa_needed_GPP[p][i_tone1] = false;
        mux_in_dsa_needed_GPP[p][i_tone2] = false;
        
        useTargetLevelHighSNR_GPP[p][i_tone1] = false;
        useTargetLevelHighSNR_GPP[p][i_tone2] = false;
        
        target_level_perPort[p][i_tone1] = -200.0;
        target_level_perPort[p][i_tone2] = -200.0;
    }

        
        //In Split Mode we need to talk to ACTIVE ports for parameters which are otherwise undefined
    if (split)
    {
        for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
        {
            // for each tone
            RF_PORT port = (RF_PORT) (*i_pin).GetBoardChannel();
            RF_BRICK brick = REDDRAGON_BRICK_PORT(port);
            unsigned short i_brick = brick - RF_BRICK_1;

            if (skipRedundantPins)
            {
                if (processedPins[i_pin->GetResource()])
                    continue;
                processedPins += i_pin->GetResource();
            }

            anyActive_port_onBrick[i_brick] = port;  //Just grab any live port to determine generator behind it
            
            // frequency must be the same for all ports of a brick in a split mode setup (since using the same generator)
            // save it to use in the LoadedSites loop below (to avoid possibly using a freq value from a disabled site)
            anyActive_frequency_onBrick[i_brick][RF_TONE_1] = *i_frequency1;
            if (tones == 2)
                anyActive_frequency_onBrick[i_brick][RF_TONE_2] = *i_frequency2;

            highest_level_port[i_brick][RF_TONE_1] =  port;
            highest_level_port[i_brick][RF_TONE_2] =  port;
        }
        if (skipRedundantPins) processedPins.clear();

        if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\tanyActive Port[BRICK1]: %d [BRICK2]: %d\n", anyActive_port_onBrick[0], anyActive_port_onBrick[1]);
    }

    /************************************************************************
     **** DETERMINE GAIN PER PORT / PICK REFERENCE PORT FOR SPLIT ***********
    
       1. Loop through every pin, save frequency of each brick (split) or port (Gen PP)
       2. Calculate and store gain for each port
       3. Determine if Target Level will be used, if so, update peak level
       4. Calculate user_gain for each port, and determine which port has the least gain to be used as reference port
       
    **********************************CHAPTER 3**************************************/
    
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\n\t****** DETERMINE GAIN / PICK REFERENCE IF SPLIT ****************\n");
    
        int const numPins(pins.GetNumPins());
        //When Max Level + Split, loop through LoadedSites instead of ActiveSites, so if a site is disabled, the reference port is the same and generator does not move
        // Gen Per port always uses ActiveSites, Max Level or Not, since each site uses its own generator
        Sites sites((st.MaxLevel == UTL_VOID || !split) ? ActiveSites /*Not recommended use model but supported since it is possible*/: LoadedSites);
        for (SiteIter siteItr(sites.Begin()); !siteItr.End(); ++siteItr)
        {
            SITE const site(siteItr.GetValue());
            
            //st.Level1 will be updated with port expansion mux delta gain calfactor for port expansion vector and swept setups
            //so use levelM1D[site] instead of st.Level1
            //for all RedDragon setups levelM1D[site] should be equal to st.Level1[site]
            FloatS1D const &level1_S1D(levelM1D[site]), &frequency1_S1D(st.Frequency1[site]);
            for (int pinIdx(0); pinIdx < numPins; ++pinIdx)
            {
                utl_PinSRec const &psrec(pins.GetFilteredPinRec(site, pinIdx));
                int instance(psrec.GetInstance());
                RF_PORT port = (RF_PORT) psrec.GetBoardChannel();
                
                //if using PORTEXP, waveform defined with overlay pgid via DefineWaveform, need to get overlay pgid
                int const pgid = (overlay_port_active && REDDRAGONModulation->GetCache(instance) && refPortToOverlayPgid.find(port) != refPortToOverlayPgid.end())? 
                                                                                refPortToOverlayPgid[port] :
                                                                                psrec.GetPgid();

                unsigned short i_port = port - RF_PORT_1;
                unsigned short i_brick = REDDRAGON_BRICK_PORT(port) - RF_BRICK_1;

                if (split && (!anyActive_port_onBrick[i_brick])) // no need to loop for brick that has no active sites
                {
                  REDDRAGON_DEBUG(RF_DEBUG_INFO, "Skipping brick with no active port, bricknum: %d, site: %d\n", i_brick+1, site);
                  continue;
                }

                if (skipRedundantPins)
                {
                    if (processedPins[psrec.GetResource()])
                        continue;
                    processedPins += psrec.GetResource();
                }

                double const level1(level1_S1D[pinIdx]), frequency1(frequency1_S1D[pinIdx]);
                double const level2((tones == 2) ? st.Level2[site][pinIdx] : 0.0), frequency2((tones == 2) ? st.Frequency2[site][pinIdx] : 0.0);
            
                double overlay_rd_gain_tone[2] = {0.0, 0.0};

                // for each tone
                for (RF_TONE tone = RF_TONE_1; tone <= last_tone; ++tone)
                {
                    unsigned short i_tone = tone - RF_TONE_1;

                    // save level and frequency (one freq per brick, if 2-tone use tone 1)
                    avg_level[i_port][i_tone] = (tone == RF_TONE_1 ? level1 : level2);
                
                    double curFrequency = split? anyActive_frequency_onBrick[i_brick][tone] : (tone == RF_TONE_1 ? frequency1 : frequency2);
                
                    frequency_split[i_brick][i_tone] = curFrequency;                    
                    frequency_GPP[i_port][i_tone] = curFrequency;
                
                    double cur_PaPR_level = split? papr_port_tone[anyActive_port_onBrick[i_brick] - 1][i_tone] : papr_port_tone[i_port][i_tone];

                    // Add in peak to average power ratio if necessary
                    peak_level[i_port][i_tone] = avg_level[i_port][i_tone];
                    if (REDDRAGONModulation->GetCache(instance))  // modulation enabled
                    {
                        if (REDDRAGONSM->IsModulated(tone))
                        {
                            UTL_RF_WAVEFORM const *waveform(REDDRAGONRFWM->FindRFWaveform(pgid, tone));
                            if (waveform)
                            {
                                peak_level[i_port][i_tone] += waveform->GetPapr()[site];
                                total_papr[i_port] += waveform->GetPapr()[site];
                            }
                            else
                            {
                                //use cached values if caling pre-Prepare()
                                double paprCurTone = (tone == RF_TONE_1)? REDDRAGONSourcePAPRTone1->GetCache(instance) : REDDRAGONSourcePAPRTone2->GetCache(instance);
                                peak_level[i_port][i_tone] += paprCurTone;
                                total_papr[i_port] += paprCurTone;
                            }
                        }
                    }

                    REDDRAGON_DEBUG(RF_DEBUG_INFO, "\n\t-- PORT %d TONE %d --\n\tPEAK_LEVEL (Post PaPR) = %.2f, PaPR = %.2f\n", port, tone + 1, peak_level[i_port][i_tone], cur_PaPR_level);

                
                    double levelForGain = peak_level[i_port][i_tone]; // HighSNRTargetLevel;
                
                    if (st.MaxLevel != UTL_VOID)
                    {
                        //get PaPR from any active port (split), or specific port (GPP)
                        levelForGain = st.MaxLevel + cur_PaPR_level;
                            
                        REDDRAGON_DEBUG(RF_DEBUG_INFO, "\tUSING MAXLEVEL. MAX LEVEL=%.2f\n", (double)st.MaxLevel);                            
                    }              
                        
                    // Variables used to Get Gain and target level will either be port based (gen PP) or brick based (split)
                    //
                    RF_GENERATOR gen;
                    RF_ADJACENT_PORT_MODULE adjacent = RF_ADJACENT_PORT_MODULE_DISABLED;
                    RF_SRC_PATH curPath;
                    REDDRAGON_SRC_FACTORS curFactors;
                    bool * curUseTargetLevelHighSNR;
                
                    //split variables used to apply Max Level/ determine reference port
                    double levelAtDut;
                    double user_gain = -1;
                    int overlay_port = -1;
                    double overlay_loss_nominal = 0;
                    if (split)
                    {
                        gen = REDDRAGONSM->GetGenerator(anyActive_port_onBrick[i_brick], tone);
                        adjacent = (module_used[i_brick][REDDRAGON_ADJ_PORT_MOD(port) - RF_MODULE_1] ? RF_ADJACENT_PORT_MODULE_ACTIVE : RF_ADJACENT_PORT_MODULE_DISABLED);
                
                        curPath = path_split[i_brick];
                        curFactors = factors_split[i_brick];
                        curUseTargetLevelHighSNR = useTargetLevelHighSNR_split;
                        overlay_port = overlay_port_number[i_port];
                        overlay_loss_nominal = overlay_port_loss_nominal[i_brick]; 
                        
                    }
                    else //Gen Per Port
                    {
                        gen = REDDRAGONSM->GetGenerator(port, tone);
                        curPath = path_GPP[i_port];
                        curFactors = factors_GPP[i_port];
                        curUseTargetLevelHighSNR = useTargetLevelHighSNR_GPP[i_port];
                        overlay_port = overlay_port_number[i_port]; 
                        overlay_loss_nominal = overlay_port_loss_nominal_GPP[i_port]; 
                    }
                
                    //cache path being used for that port
                    REDDRAGONSourcePath->SetCache(instance, curPath);
                    
                    //Use Target Level?
                    curUseTargetLevelHighSNR[tone] = (st.Performance == RF_PERFORMANCE_HIGH_SNR) || (st.Performance == RF_PERFORMANCE_HIGH_LINEARITY && curPath == RF_SRC_PATH_4);
                    
                    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\tUSE TARGET LEVEL? %d\n", curUseTargetLevelHighSNR[tone]);
                    
                    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\t(BEFORE TARGET LEVEL) LevelForGain=%.2f curPapr=%.2f\n", levelForGain, cur_PaPR_level);
                    //only use target source level algorithm if user level is above threshold
                    if (curUseTargetLevelHighSNR[tone] && !isNominalMode)
                    {
                        levelForGain = REDDRAGON_SUPPORT::GetSourceTargetLevel(levelForGain - overlay_loss_nominal, curFrequency, st.Performance) + overlay_loss_nominal;   
                    }
                    
                    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\t(AFTER TARGET LEVEL) OVERLAY_PORT=%d, OVERLAY_PORT_LOSS_NOMINAL=%.2f, LevelForGain=%.2f\n", overlay_port, overlay_loss_nominal, levelForGain);
                
                    //update peak level after potential changes from using MaxLevel or Target Level mode
                    peak_level[i_port][i_tone] = levelForGain;

                    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\t(AFTER TARGET LEVEL)  LevelForGain=%.2f\n", levelForGain);

                    // calculate path gain      
                    gain[i_port][i_tone] = GetSourceGain(port, 
                                                         gen,
                                                         levelForGain,
                                                         curPath,
                                                         curFactors,
                                                         curFrequency,
                                                         adjacent,
                                                         overlay_rd_gain_tone,
                                                         i_tone,                                                      
                                                         overlay_mode_split ? 2/*split*/ : 1/*mux*/, 
                                                         overlay_pin_resource[i_port],
                                                         st.CheckForInterpolation);    
                                                             
                   // overlay callback mechanism to get overlay path gain delta
                    if(insertionLookup && 
                      !isNominalMode &&
                      overlay_port > REDDRAGON_PORTS)
                    {
                        RF_BRICK portBrick = REDDRAGON_BRICK_PORT(port);
                        unsigned genOpt = (portBrick == REDDRAGON_BRICK_GEN(gen)) ? REDDRAGON_MUX_GEN(gen) : REDDRAGON_OTHER_MUX(REDDRAGON_MUX_GEN(gen));

                        double overlay_gain_delta = insertionLookup->getOverlaySourceCalFactorDelta(overlay_pin_resource[i_port], levelForGain - overlay_loss_nominal , curFrequency, st.Performance == RF_PERFORMANCE_HIGH_LINEARITY, isNominalMode,skipRedundantPins, curPath, genOpt); 
                        overlay_port_gain_delta[i_port] = overlay_gain_delta;
                    }
                        
                     if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\t(OVERLAY SOURCE GAINS)  OVERLAY_PORT=%d, OVERLAY_MODE=%s, GAIN_TONE=%.2f", overlay_port, overlay_mode_split ? "SPLIT" : "MUX", gain[i_port][RF_TONE_1]);

                     // during overlay instrument active use the below math to get the tone2 gain
                     // GAIN TONE2 = GAIN TONE1 - (delta gain between base instrument(RD) tone1 and tone2)                                 
                     if (overlay_port > REDDRAGON_PORTS  && 
                         tone == RF_TONE_2)
                     {
                        double tone_1_2_delta_gain = overlay_rd_gain_tone[RF_TONE_1] - overlay_rd_gain_tone[RF_TONE_2];
                        gain[i_port][i_tone] = gain[i_port][RF_TONE_1] - tone_1_2_delta_gain;
                        
                        if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\t(OVERLAY 2TONE SOURCE GAINS)  OVERLAY_GAIN_TONE1=%.2f",gain[i_port][RF_TONE_1]);
                        if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\t(OVERLAY 2TONE SOURCE GAINS)  OVERLAY_RD_GAIN_TONE1=%.2f",overlay_rd_gain_tone[RF_TONE_1]);
                        if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\t(OVERLAY 2TONE SOURCE GAINS)  OVERLAY_RD_GAIN_TONE2=%.2f",overlay_rd_gain_tone[RF_TONE_2]);
                        if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\t(OVERLAY 2TONE SOURCE GAINS)  OVERLAY_GAIN_TONE2=%.2f",gain[i_port][RF_TONE_2]);
                        
                     }  

                //additional setup for split to use Max Level and calculate user gain of each port to determine reference port
                if (split)
                {            
                    if (st.MaxLevel == UTL_VOID)
                        levelAtDut = avg_level[i_port][i_tone];
                    else
                        levelAtDut = st.MaxLevel;  //In Max Level ref port can't move

                    user_gain = gain[i_port][i_tone] - levelAtDut + user_offset[i_port];
                    
                    REDDRAGON_DEBUG(RF_DEBUG_INFO, "\tPORT=%d  TONE=%d  ADJ=%d  USER_GAIN: %.2f\n", port, i_tone + 1, adjacent, user_gain);
                }

                if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\tGAIN[PORT=%d][TONE=%d]=%.2f\n---\n", port, i_tone + 1, gain[i_port][i_tone]);
                

                    //Nominal (Cal mode) requires tracking of target level for all
                if (isNominalMode) target_level[i_brick][i_tone] = levelForGain;

                //store target level for both tones
                target_level_perPort[i_port][i_tone] = levelForGain;

                // find minimum gain and save reference port/tone for each brick (split only)
                if (split && user_gain < min_gain[i_brick])
                    {
                        min_gain[i_brick] = user_gain;
                        reference_port[i_brick] = port;
                        reference_instance[i_brick] = instance;
                        reference_tone[i_brick] = tone;
                    reference_factors[i_brick] = factors_split[i_brick];
                    //target_level[i_brick][i_tone] = levelForGain;  // Track target level for the Ref Port only
                    }
                }  // tone
            
            if (split)
            {
                //save target level of brick with reference port's TONE1 and TONE2 values
                target_level[i_brick][i_tone1] = target_level_perPort[reference_port[i_brick] - RF_PORT_1][i_tone1];
                target_level[i_brick][i_tone2] = target_level_perPort[reference_port[i_brick] - RF_PORT_1][i_tone2];
            }
   
            }  // pinIdx
        }  // siteItr
        if (skipRedundantPins) processedPins.clear();
        
    // (SPLIT ONLY) Track the highest and lowest levels so that we can error check
        // Level check must be only for active sites
    if (split)
    {
    
        for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
        {
            // for each tone
            RF_PORT port = (RF_PORT) (*i_pin).GetBoardChannel();
            unsigned short i_port = port - RF_PORT_1;
            unsigned short i_brick = REDDRAGON_BRICK_PORT(port) - RF_BRICK_1;
          
            if (skipRedundantPins)
            {
                if (processedPins[i_pin->GetResource()])
                    continue;
                processedPins += i_pin->GetResource(); // mark this pin as processed
            }

            // Track the highest and lowest levels so that we can error check
            if (expected_level_perTone[i_port][RF_TONE_1] > highest_level[i_brick][RF_TONE_1])
            {
                highest_level     [i_brick][RF_TONE_1] = expected_level_perTone[i_port][RF_TONE_1];
                highest_level_port[i_brick][RF_TONE_1] = port;
            }
            if (expected_level_perTone[i_port][RF_TONE_2] > highest_level[i_brick][RF_TONE_2])
            {
                highest_level     [i_brick][RF_TONE_2] = expected_level_perTone[i_port][RF_TONE_2];
                highest_level_port[i_brick][RF_TONE_2] = port;                
            }
            //Check if ref port is active site
            if (port == reference_port[i_brick]) refPortIsActive[i_brick] = true;
        }
        if (skipRedundantPins) processedPins.clear();

        //Split Debug Prints
        if (REDDRAGONDebugActive) 
        {          
            REDDRAGON_DEBUG(RF_DEBUG_INFO, "\tREF PORT[BRICK1]=%d [BRICK2]=%d\n", reference_port[0], reference_port[1]);
            REDDRAGON_DEBUG(RF_DEBUG_INFO, "\ttarget_level[BRICK1] [tone1]=%.2f [tone2]=%.2f\n", target_level[0][0], target_level[0][1]);
            REDDRAGON_DEBUG(RF_DEBUG_INFO, "\ttarget_level[BRICK2] [tone1]=%.2f [tone2]=%.2f\n", target_level[1][0], target_level[1][1]);
                
            REDDRAGON_DEBUG(RF_DEBUG_INFO, "\n\thighest_level[BRICK1] [tone1]=%.2f [tone2]=%.2f\n", highest_level[0][0], highest_level[0][1]);
            REDDRAGON_DEBUG(RF_DEBUG_INFO, "\thighest_level[BRICK2] [tone1]=%.2f [tone2]=%.2f\n", highest_level[1][0], highest_level[1][1]);
            REDDRAGON_DEBUG(RF_DEBUG_INFO, "\thighest_level_port[BRICK1] [tone1]=%d [tone2]=%d\n", highest_level_port[0][0], highest_level_port[0][1]);
            REDDRAGON_DEBUG(RF_DEBUG_INFO, "\thighest_level_port[BRICK2] [tone1]=%d [tone2]=%d\n", highest_level_port[1][0], highest_level_port[1][1]);
        }
    } //end split


    /***************************************************************************
     *********** GEN LEVEL AND COMPLEFT  ***************************************
           
        Loop Through Brick and Tones, calculate generator level to set and compLeft, Set up generator switches in the module
    
        -Split Mode uses reference port to calculate the Gen Level- calculates compLeft during Split Reference Block
        -Gen Per Port calculates a gen value and compLeft value for each port and tone being programmed
        
        Check if Mux In DSA is needed for Gen PP (this is done in the Reference Port block for Split)     
    
     *********************************CHAPTER 4***********************************/
     
    REDDRAGON_DEBUG(RF_DEBUG_INFO, "\n\t****** GEN LEVEL + COMP LEFT ****************\n");
     
        for (RF_BRICK brick = first_brick; brick <= last_brick; ++brick)
        {
            // set mux input and to max attenuation
            unsigned short i_brick = brick - RF_BRICK_1;


        RF_MODULE mux;
        
        //iterator for reference port (split only)
        unsigned short i_ref_port = reference_port[i_brick] - RF_PORT_1;           

        for (RF_TONE tone = RF_TONE_1; tone <= last_tone; ++tone)
        {
            unsigned short i_tone = tone - RF_TONE_1;

            if (split)
            {
                //calculate initial gen level based on target level and path gain
                gen_level_split[i_brick][i_tone] = target_level[i_brick][i_tone] - gain[i_ref_port][i_tone] - (user_offset[i_ref_port] + dut_gain[i_ref_port]);

                //if gen level will go below threshold AND not using target level, we will use low level threshold as gen level, and put the difference in compLeft
                bool usingLowLevelThreshold = gen_level_split[i_brick][i_tone] < REDDRAGON_GEN_LOW_LEVEL_THRESHOLD && !useTargetLevelHighSNR_split[tone];

                // Round up and add 1dBm
                if (enableGenCorrection && !usingLowLevelThreshold)
                {
                    gen_level_split[i_brick][i_tone] = ceil( gen_level_split[i_brick][i_tone]) +1.0;
                }

                REDDRAGON_DEBUG(RF_DEBUG_INFO, "\n\t--> BRICK=%d, TONE=%d\n", brick, tone + 1);
                
                if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\t(BEFORE THRESHOLD CHECK): TARGET LEVEL=%.2f  PATH GAIN=%.2f  CALCULATED GEN LEVEL=%.2f  GEN CORRECTION=%d\n", target_level[i_brick][i_tone], gain[i_ref_port][i_tone], gen_level_split[i_brick][i_tone], enableGenCorrection);

                if (gen_level_split[i_brick][i_tone] > REDDRAGON_HIGH_LEVEL_THRESHOLD)
                {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Setup requires generator to set level above 18dbm, which is not allowed.", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
                    return;
                }
                else if (usingLowLevelThreshold)
                {
                    //no gen correction 'bumping up' necessary in this case, so use pre-bump origGenLvl
                    compLeftForTone_split[i_brick][i_tone] = REDDRAGON_GEN_LOW_LEVEL_THRESHOLD - gen_level_split[i_brick][i_tone] - papr_port_tone[i_ref_port][i_tone];
                    gen_level_split[i_brick][i_tone] = REDDRAGON_GEN_LOW_LEVEL_THRESHOLD;
                    
                }
                
                if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\t(AFTER THRESHOLD CHECK): CALCULATED GEN LEVEL=%.2f   REF PEAK LEVEL=%.2f   COMP LEFT=%.2f\n---\n", gen_level_split[i_brick][i_tone], peak_level[i_ref_port][i_tone], compLeftForTone_split[i_brick][i_tone]);
                      
            }
            else //if not split, need to loop through pins instead of just brick and tone (since each pin has its own generator)
            {
            
                for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
                {
            
                    RF_PORT port = (RF_PORT) (*i_pin).GetBoardChannel();
                    RF_BRICK pin_brick = REDDRAGON_BRICK_PORT(port);
                    
                    REDDRAGON_DEBUG(RF_DEBUG_INFO, "\t--> PORT=%d, TONE=%d\n", port, tone + 1);
                    
                    if (skipRedundantPins)
                    {
                        if (processedPins[i_pin->GetResource()])
                            continue;
                        processedPins += i_pin->GetResource(); // mark this pin as processed
                    }

                    //if pin is not in this looped brick, skip
                    if (pin_brick != brick)
                        continue;
                    
                    unsigned short i_port = port - RF_PORT_1;
                    
                    //determine generator level to get to the desired target level
                    gen_level_GPP[i_port][i_tone] = peak_level[i_port][i_tone] - gain[i_port][i_tone] - (user_offset[i_port] + dut_gain[i_port]);                  
             
                    //if gen level will go below threshold AND not using target level, we will use low level threshold as gen level
                    bool usingLowLevelThreshold = gen_level_GPP[i_port][i_tone] < REDDRAGON_GEN_LOW_LEVEL_THRESHOLD && !useTargetLevelHighSNR_GPP[i_port][tone];
                    
                    // Round up and add 1dBm (Gen Correction bumping to give us more power to attenuate the up to 1dBm generator correction calfactor)
                    if (enableGenCorrection && !usingLowLevelThreshold)
                    {
                        gen_level_GPP[i_port][i_tone] = ceil( gen_level_GPP[i_port][i_tone]) + 1.0;
                    }
                                       
                    compLeftForTone_GPP[i_port][i_tone] = gen_level_GPP[i_port][i_tone] - expected_level_perTone[i_port][i_tone] + gain[i_port][i_tone] + (user_offset[i_port] + dut_gain[i_port]) - papr_port_tone[i_port][i_tone];

                    if (gen_level_GPP[i_port][tone] > REDDRAGON_HIGH_LEVEL_THRESHOLD)
                    {
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Setup requires generator to set level above 18dbm, which is not allowed.", UTL_VOID, NO_SITES, "Property", this->GetName(), "Generator Level", FloatS(gen_level_GPP[i_port][tone]), __FILE__, __LINE__);
                        return;
                    }
                    else if (usingLowLevelThreshold)
                    {
                        //only set generator to LOW_LEVEL_THRESHOLD if NOT using target level                  
 
                        //generator will be set to LOW_LEVEL_THRESHOLD, so the difference between calculated gen level and THRESHOLD should be added to compLeft
                        // For example, if calculated gen level is -27dB and the generator is set to LOW_LEVEL_THRES = -23dB, 
                        // we need to add that extra 4 dB to the compLeft to reach desired level
                        compLeftForTone_GPP[i_port][tone] += (REDDRAGON_GEN_LOW_LEVEL_THRESHOLD - gen_level_GPP[i_port][i_tone]);
                        
                        gen_level_GPP[i_port][tone] = REDDRAGON_GEN_LOW_LEVEL_THRESHOLD;
                        
                         //if compLeft is less than 1, bump both the gen level and compLeft so we have same target level, but compLeft > 1.0 (to accomodate gen correction CF)
                        if (enableGenCorrection && compLeftForTone_GPP[i_port][tone] < 1.0)
                        {
                            compLeftForTone_GPP[i_port][tone] += 1.0;
                            gen_level_GPP[i_port][tone] += 1.0; 
                        }     
                    }

                    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\t\tCALCULATED GEN LEVEL=%.2f  PEAK LEVEL=%.2f  COMP LEFT=%.2f\n", gen_level_GPP[i_port][i_tone], peak_level[i_port][i_tone], compLeftForTone_GPP[i_port][i_tone]);   
            
            
                } //end i_pin loop
                if (skipRedundantPins) processedPins.clear();
            } //end !split

        }  // tone loop


        RF_GENERATOR generatorTone1;
        RF_GENERATOR generatorTone2;
        
        /**** 
            Set up switches to connect the generator being used to the mux module
            
            -Split is basing this on the reference port only, so we use loop brick and mux
            -Gen PP needs to set up for all ports (since each pin would use a different generator) 
        *****/
        if (!uninterruptedSource)
        {
        if (split)
        {
        
            generatorTone1 = REDDRAGONSM->GetGenerator(anyActive_port_onBrick[i_brick], RF_TONE_1);
            generatorTone2  = REDDRAGONSM->GetGenerator(anyActive_port_onBrick[i_brick], RF_TONE_2); //Is this right? reference vs anyActive?
            
            mux = (brick == REDDRAGON_BRICK_GEN(generatorTone1) ? REDDRAGON_MUX_GEN(generatorTone1) : REDDRAGON_OTHER_MUX(REDDRAGON_MUX_GEN(generatorTone1)));
            
            //each split setup is always limited to a specific mux module and brick, used at the end to open Src Mux Out
            muxUsed = mux;            
            REDDRAGON_MUX_MODULE *muxMod(REDDRAGONHW->GetMuxModule(brick, mux));
            if (muxMod) {
                bgMgr.waitForModBusy(muxMod); // wait for pending actions for module.
                muxMod->setInput(hwc, tones == 1 ? RF_MUX_INPUT_A : RF_MUX_2TONE, 31.75);
            }

                SetupGeneneratorConnections(brick, mux, generatorTone1, generatorTone2, tones);            
            if(REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\tSetup -> NUM_TONES: %d, GEN_USED[TONE1] = %d, GEN_USED[TONE2] = %d, MUX_USED = %d, BRICK_USED = %d\n", tones, generatorTone1, generatorTone2, mux, brick);
        }
        else //Gen Per Port
        {
            for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
            {
                RF_PORT port = (RF_PORT) (*i_pin).GetBoardChannel();
                RF_BRICK pin_brick = REDDRAGON_BRICK_PORT(port);
                
                if (skipRedundantPins)
                {
                    if (processedPins[i_pin->GetResource()])
                        continue;
                    processedPins += i_pin->GetResource(); // mark this pin as processed
                }
                
                //if pin is not part of the brick being looped, skip
                if (pin_brick != brick)
                    continue;
            
                generatorTone1 = REDDRAGONSM->GetGenerator(port, RF_TONE_1);
                generatorTone2 = REDDRAGONSM->GetGenerator(port, RF_TONE_2);
                
                mux = (pin_brick == REDDRAGON_BRICK_GEN(generatorTone1) ? REDDRAGON_MUX_GEN(generatorTone1) : REDDRAGON_OTHER_MUX(REDDRAGON_MUX_GEN(generatorTone1)));

                REDDRAGON_MUX_MODULE *muxMod(REDDRAGONHW->GetMuxModule(brick, mux));
                    
                if (muxMod)  {
                    bgMgr.waitForModBusy(muxMod); // wait for pending actions for module.
                    muxMod->setInput(hwc, tones == 1 ? RF_MUX_INPUT_A : RF_MUX_2TONE, 31.75);
                }
              
                    SetupGeneneratorConnections(brick, mux, generatorTone1, generatorTone2, tones);                
                if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\tSetup -> PORT=%d, NUM_TONES = %d, GEN_USED[TONE1] = %d, GEN_USED[TONE2] = %d, MUX_USED = %d\n", port, tones, generatorTone1, generatorTone2, mux);
                }
                if (skipRedundantPins) processedPins.clear();
            }
  
        } //end if (!uninterruptedSource)
            
        }  // for brick


    /************************************************************************
     ******  REFERENCE PORT SETUP (SPLIT ONLY) ******************************

     Now determine the REF port setup (factors, dsa, pa usage), and adjust the Gen Levels if necessary(can't get gain from DSA)
     -This block is only required in SPLIT mode, as Gen Per Port does not have a reference port (all ports are programmed independently)
     -In Gen PP, this piece is done in the pin loop following this block
     
     This needs to be run before other ports since reference port determines whether mux_in DSA is needed
     
     *********************************CHAPTER 5********************************/
    
    if (split)
    {
        if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\n\t****** REF PORT SETUP ****************\n");
    
        for (RF_BRICK brick = first_brick; brick <= last_brick; ++brick)
        {
            unsigned short i_brick = brick - RF_BRICK_1;

            //**Get Ref Port DSA combos based on path and initial gen level
            unsigned short i_ref_port = reference_port[i_brick] - RF_PORT_1;
            RF_PORT port = reference_port[i_brick];

            //we use the generator needing a higher level to calculate initial DSA usage
            RF_TONE higherLevelTone;

            higherLevelTone = reference_tone[i_brick];  //(gen_level_split[i_brick][i_tone1] >= gen_level_split[i_brick][i_tone2])? RF_TONE_1 : RF_TONE_2;
  
            //both require DSAs, both set to low threshold, check comp left instead to pick higher power signal
            if (gen_level_split[i_brick][i_tone1] == gen_level_split[i_brick][i_tone2])
            {
                higherLevelTone = (compLeftForTone_split[i_brick][i_tone1] > compLeftForTone_split[i_brick][i_tone2]) ? RF_TONE_2 : RF_TONE_1;
                reference_tone[i_brick] = higherLevelTone;  //be sure to update reference tone
            }
            RF_TONE lowerLevelTone = (reference_tone[i_brick] == RF_TONE_1) ? RF_TONE_2 : RF_TONE_1;
            
            if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\tHIGHER LEVEL TONE: %d, LOWER LEVEL TONE: %d\n", higherLevelTone+1, lowerLevelTone+1);
            
            //total attenuation to be applied by the two Port Module DSAs (DUT and Port In)
            double totalPortDSAUsed = 0.0; 
            
            // maxPortDSA = max attenuation available that still preserves performance, used to determine min source level range in MaxLevel
            //if no mux In DSA used, maxPortDSA equals first used port DSA maxed (DUT for High SNR, PortIn for High Lin)
            //if mux In DSA used, then maxPortDSA equals the max attenuation of both PortIn and DUT DSAs
            double maxPortDSA = 0.0; 

            // if not nominal 
            if (!isNominalMode)
            {
                //select frequency of signal with higher power
                double DSA_CAL_FREQ = frequency_split[i_brick][higherLevelTone - RF_TONE_1];

                unsigned short portIdxBrick = i_ref_port;
                
                double levelPerTone = expected_level_perTone[i_ref_port][higherLevelTone - RF_TONE_1];
                double levelPerToneLower = expected_level_perTone[i_ref_port][lowerLevelTone - RF_TONE_1];
                if (!refPortIsActive[i_brick])  //If it's active we are good, otherwise need to use brick specific vals
                {
                    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\tREF Port is NOT active. Using anyActive port=%d\n", anyActive_port_onBrick[i_brick]);
                    
                    portIdxBrick = anyActive_port_onBrick[i_brick] - 1;  //In split mode all PAPR are the same
                    levelPerTone = target_level[i_brick][higherLevelTone - RF_TONE_1];
                    levelPerToneLower = target_level[i_brick][lowerLevelTone - RF_TONE_1];
                }
                
                int highestLevelPort = (int)highest_level_port[i_brick][higherLevelTone - RF_TONE_1] -1;
                int lowestLevelPort  = (int)highest_level_port[i_brick][lowerLevelTone - RF_TONE_1] -1;
                
                
                //double compLeftHighest = gen_level[i_brick][higherLevelTone - RF_TONE_1] - highest_level[i_brick][higherLevelTone - RF_TONE_1] + gain[i_ref_port][higherLevelTone - RF_TONE_1] + (user_offset[i_ref_port] + dut_gain[i_ref_port]) - papr_port_tone[portIdxBrick][higherLevelTone - RF_TONE_1];
                double compLeftHighest = gen_level_split[i_brick][higherLevelTone - RF_TONE_1] - highest_level[i_brick][higherLevelTone - RF_TONE_1] + gain[highestLevelPort][higherLevelTone - RF_TONE_1] + (user_offset[highestLevelPort] + dut_gain[highestLevelPort]) - papr_port_tone[portIdxBrick][higherLevelTone - RF_TONE_1];
                double compLeft = gen_level_split[i_brick][higherLevelTone - RF_TONE_1] - levelPerTone + gain[i_ref_port][higherLevelTone - RF_TONE_1] + (user_offset[i_ref_port] + dut_gain[i_ref_port]) - papr_port_tone[i_ref_port][higherLevelTone - RF_TONE_1];
                compLeftForTone_split[i_brick][higherLevelTone] = compLeft;

                double compLeftLowest = gen_level_split[i_brick][lowerLevelTone - RF_TONE_1] - highest_level[i_brick][lowerLevelTone - RF_TONE_1] + gain[lowestLevelPort][lowerLevelTone - RF_TONE_1] + (user_offset[lowestLevelPort] + dut_gain[lowestLevelPort]) - papr_port_tone[portIdxBrick][lowerLevelTone - RF_TONE_1];
                double compLeftLower = gen_level_split[i_brick][lowerLevelTone - RF_TONE_1] - levelPerToneLower + gain[i_ref_port][lowerLevelTone - RF_TONE_1] + (user_offset[i_ref_port] + dut_gain[i_ref_port]) - papr_port_tone[i_ref_port][lowerLevelTone - RF_TONE_1];
                compLeftForTone_split[i_brick][lowerLevelTone] = compLeftLower;

                RF_GENERATOR generatorUsed = REDDRAGONSM->GetGenerator(anyActive_port_onBrick[i_brick],higherLevelTone);
                                
                if (enableGenCorrection)
                {
                    if (compLeft < 1.0)
                    {
                        gen_level_split[i_brick][higherLevelTone - RF_TONE_1] += 1.0;
                        compLeftForTone_split[i_brick][higherLevelTone] += 1.0;
                        compLeft += 1.0;
                    }  
                
                    // Get generator correction calfactor and apply it to the compensation         
                    genCorrection_split[i_brick][higherLevelTone] = GetGenCorrection (brick, generatorUsed, path_split[i_brick], gen_level_split[i_brick][higherLevelTone], frequency_split[i_brick][higherLevelTone]);
                          
                    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\tGEN CORRECTION CALFACTOR: %.3f\n\n", genCorrection_split[i_brick][higherLevelTone]);
                    
                    compLeftForTone_split[i_brick][higherLevelTone] += genCorrection_split[i_brick][higherLevelTone];
                    
                    
                }
                
                
                if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\tGEN LEVEL=%.2f, EXPECTED LEVEL=%.2f, GAIN=%.2f, PAPR=%.2f\n", gen_level_split[i_brick][higherLevelTone - RF_TONE_1], expected_level_perTone[i_ref_port][higherLevelTone - RF_TONE_1], gain[i_ref_port][higherLevelTone - RF_TONE_1], papr_port_tone[i_ref_port][higherLevelTone - RF_TONE_1]);

                if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\tCOMP_LEFT Initial TONE1=%.2f  TONE2=%.2f\n", compLeftForTone_split[i_brick][RF_TONE_1], compLeftForTone_split[i_brick][RF_TONE_2]);

                if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\tCOMP_LEFT Highest=%.2f Lowest=%.2f\n", compLeftHighest, compLeftLowest);
                
                //Determine DSAs to be used in this setup. 
                //Output -> CompLeft[higher Tone], Mux In DSA Needed?[both tones], factors (decided DSA values), totalPortDSAUsed (DUT + PortIn Attenuation Used), and maxPortDSA (max DSA usage in this setup to maintain performance for MaxLevel)
                GetDsaCombo(split, true /*isRefPort*/, isVector, useTargetLevelHighSNR_split[higherLevelTone], port, DSA_CAL_FREQ, frequency_split[i_brick], tones, higherLevelTone, generatorUsed, gen_level_split[i_brick], overlay_pin_resource[i_ref_port], mux_in_dsa_needed_split[i_brick], reference_factors[i_brick], compLeftForTone_split[i_brick], totalPortDSAUsed, maxPortDSA);

               //GetDSACombo took care of the higher level tone, now apply the decided DUT and Port IN DSA attenuation to the lower tone too
               //add the Port Attenuation to the Lower Level Tone now
                compLeftForTone_split[i_brick][lowerLevelTone] += totalPortDSAUsed;
                
                //Populate LevelRange cache, specific reachable min and max if MaxLevel, otherwise system source min and max
                double minReachableLevel = REDDRAGON_SOURCE_MIN_LEVEL;
                double maxReachableLevel = REDDRAGON_SOURCE_MAX_LEVEL;
                if (st.MaxLevel != UTL_VOID)
                {
                    //if Mux In DSA used in MaxLevel, cannot move level of reference tone at all or generator will move
                    //since DUT and Port In DSA are hard coded and genAdjust moves the generator at the end to reach user level
                    if (mux_in_dsa_needed_split[i_brick][higherLevelTone])
                    {
                        minReachableLevel = expected_level_perTone[i_ref_port][higherLevelTone];
                        maxReachableLevel = expected_level_perTone[i_ref_port][higherLevelTone];
                    }
                    else
                    {
                        minReachableLevel = expected_level_perTone[i_ref_port][higherLevelTone] + (maxPortDSA - totalPortDSAUsed + compLeftForTone_split[i_brick][higherLevelTone]);
                        maxReachableLevel = st.MaxLevel;
                    }
                    
                    //Extended validation warning if user is using MaxLevel below recommended limit
                    if (expected_level_perTone[i_ref_port][higherLevelTone] < minReachableLevel && UTL_DRIVER_MANAGER::IsExtendedValidation() && !using_sim)
                    {
                      std::ostringstream stm;
                      stm.precision(5);
                      stm << "Warning: SetSource MaxLevel - Setting Port " << port << " level to " << expected_level_perTone[i_ref_port][higherLevelTone];
                      stm << "dBm, which is less than the min recommended level of " << minReachableLevel << "dBm for optimized MaxLevel performance in the current setup. See GetSourceLevelRange() API for recommended limits.";
                      UTL_ReportExtValidationWarning(stm.str().c_str());    
                    }
                }

                REDDRAGONSourceLevelRangeMin->SetCache(reference_instance[i_brick], minReachableLevel);
                REDDRAGONSourceLevelRangeMax->SetCache(reference_instance[i_brick], maxReachableLevel); 

                if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\tCOMP LEFT PER TONE Remainder [TONE1]=%3f\t[TONE2]=%3f\n", compLeftForTone_split[i_brick][i_tone1], compLeftForTone_split[i_brick][i_tone2]);
                if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\tMUX IN DSA?[BRICK=%d] [TONE1]=%d, [TONE2]=%d\n", brick, mux_in_dsa_needed_split[i_brick][i_tone1], mux_in_dsa_needed_split[i_brick][i_tone2]);

            }  // !nominal
            else
            {
                if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\tAPPLY_NOMINALS\n");
            }
            
            // Reference Port, find PA code setting for the highest level tone
            //  We need to adjust generators one final time exiting by this value
            //  Both tones are affected
            //  Non-reference ports need to know gen levels
            double outputAtten = reference_factors[i_brick].port_dsa_out;
            
            if (!isNominalMode)
            {
                double *dsas_p_outTmp = REDDRAGONReadCalFactors->Get(REDDRAGON_SCALAR_SOURCE_DELTA_RF_DSA_GAIN, port, 4, 0, 0, 0, 0, 0, 0, frequency_split[i_brick][higherLevelTone]);
                if (dsas_p_outTmp)
                {
                    unsigned short outCode = 0;
                    outCode = 4 * reference_factors[i_brick].port_dsa_out;
                    outputAtten = -1.0 * dsas_p_outTmp[outCode];
                }
                else if (!using_sim)
                {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid DSA Out calfactor", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
                    return;
                }
            }
            
            double pa_op = expected_level_peak[i_ref_port] - total_papr[i_ref_port] + outputAtten + compLeftForTone_split[i_brick][higherLevelTone] - overlay_port_gain_delta[i_ref_port];  //PA operating point, average power, backoff by DUT DSA attenuation

            double pa_compensation;
            if (!isNominalMode)
                GetPaDigiPotCode(port, frequency_split[i_brick][higherLevelTone], compLeftForTone_split[i_brick][higherLevelTone], pa_op, ref_paCode[i_brick], pa_compensation);
            else
            {
                pa_compensation = 0.0;
            }

            //Update both tones by port PA setting
            compLeftForTone_split[i_brick][RF_TONE_1] += pa_compensation;
            compLeftForTone_split[i_brick][RF_TONE_2] += pa_compensation;
            
            if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\tPA COMPENSATION: %.3f\n", pa_compensation);
            
            //Now find the end point for Generators
            for (RF_TONE tone = RF_TONE_1; tone <= last_tone; ++tone)
            {
                // get generator
                RF_GENERATOR generator = REDDRAGONSM->GetGenerator(anyActive_port_onBrick[i_brick], tone);
                
                //get mux
                RF_MODULE mux = (brick == REDDRAGON_BRICK_GEN(generator) ? REDDRAGON_MUX_GEN(generator) : REDDRAGON_OTHER_MUX(REDDRAGON_MUX_GEN(generator)));
                
                double curFreq = frequency_split[i_brick][tone];  //(tone == RF_TONE_1 ? *i_frequency1 : *i_frequency2);
                
                double muxin_dsa_val = 0;

                //if determined to use mux in, and the dsa calfactors exist (not nominal mode)
                if (mux_in_dsa_needed_split[i_brick][tone]) muxin_dsa_val = 31.75;

                int toneNum = (tone == RF_TONE_1) ? 1 : 2;
                double genAdjust = 0.0;

                //need to move Generator in Max Level as well to get the desired MaxLevel at the DUT
                //if Mux In is needed, algorithm will overcompensate and force generator higher so we can't ignore genAdjust
                if (mux_in_dsa_needed_split[i_brick][tone])
                    genAdjust = compLeftForTone_split[i_brick][tone];
                else
                {
                    //if (nominal mode OR vector) and reference tone (highLevelTone) (Generator can move)
                    if ((isNominalMode || isVector) && (tone == reference_tone[i_brick])) 
                    {
                        genAdjust = (st.MaxLevel == UTL_VOID) ? compLeftForTone_split[i_brick][tone] : 0.0;  //If MaxLevel controlled don't touch the gen
                    }
                    //else if reference tone (highLevelTone) and NOT nominal, normal driver usage, do not touch the gen adjust since gen correction was applied
                    else if ((tone == reference_tone[i_brick]) && (!isNominalMode)) 
                    {
                        genAdjust = 0.0;
                    }
                    else //if lower level tone, allow it to move
                        genAdjust = compLeftForTone_split[i_brick][tone]; 
                }

                if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\n\tGENERATOR Pre GenAdjust(TONE %d): Level=%.3f, Freq=%.3f, Brick %d, CompLeft=%.3f, GenAdj=%.3f\n", toneNum, gen_level_split[i_brick][tone], curFreq, i_brick, compLeftForTone_split[i_brick][tone], genAdjust);

                //generator level will be the decided level from earlier + any final compensation left
                double finalGenLevel = gen_level_split[i_brick][tone] - genAdjust;
                gen_level_split[i_brick][tone] = finalGenLevel;  //added to fix follow on calcs

                if (finalGenLevel > REDDRAGON_HIGH_LEVEL_THRESHOLD)
                {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Setup requires generator to set level above 18dBm, which is not allowed.", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
                    return;
                }

                //After adjusting the generator to final level we need to correct the compensation
                compLeftForTone_split[i_brick][tone] -= genAdjust;
                if (!uninterruptedSource)
                {
                auto gen = REDDRAGONHW->GetGenerator(generator);
                if (gen && gen->rfsGen())
                {
                    bgMgr.insertTask(new SetFreqLvlTask(bgTaskSetGen, generator, curFreq, finalGenLevel, REDDRAGONSM->IsModulated()));
                }

                if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\tGENERATOR SET(Brick %d, Tone %d, Generator %d): LEVEL=%.3f, FREQ=%.3f\n", brick, toneNum, generator, finalGenLevel, curFreq);

                //reopen Mux in DSA after setting generator  
                if (tone == RF_TONE_1)
                {
                    muxGroup->items.push_back(std::make_tuple(REDDRAGONHW->GetMuxModule(brick, mux), RF_MUX_INPUT_A, muxin_dsa_val, true));
                }
                else if (tone == RF_TONE_2)
                {
                    //if in 2tone mode, we're always using source mux A
                    muxGroup->items.push_back(std::make_tuple(REDDRAGONHW->GetMuxModule(brick, RF_MODULE_1), RF_MUX_INPUT_B, muxin_dsa_val, true));
                }
                } // end if (!uninterruptedSource)
            }  //End For TONE*/
        }  //End For BRICK - retrieving gen levels and reference port gains based on DSA CFs
        
    } // end Split Mode Reference port setup
     
    /******************************************************************************************
     ***** FINISH SETUP OF ALL PORTS - DSAs, SWITCHES, (and GENERATORS FOR GPP)  **************
    
      -Loop Every Port, figure out required DSAs and final Gen Level, Open Port Module Switches
      
      -For split, the Reference Port generator calculations and setting were already done in the chapter above
      -For Gen Per Port, gen levels and setting is done here
    
    **********************************CHAPTER 6*************************************************/
    
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\n\n\t****** FINISHING SETUP ****************\n");
    
    for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
    {
        // get pin info
        int instance = (*i_pin).GetInstance();
        RF_PORT port = (RF_PORT) (*i_pin).GetBoardChannel();
        unsigned short i_port = port - RF_PORT_1;
        RF_BRICK brick = REDDRAGON_BRICK_PORT(port);
        unsigned short i_brick = brick - RF_BRICK_1;
        
        if (skipRedundantPins)
        {
            if (processedPins[i_pin->GetResource()])
                continue;
            processedPins += i_pin->GetResource(); // mark this pin as processed
        }

       if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\n\t---- PORT %d ----\n", port);

            unsigned short pa_code = SRC_PA_REF_CODE;
            double pa_compensation = 0;
            
        //keep track of current values for this pin, will be different depending if Gen PP or Split
        REDDRAGON_SRC_FACTORS curFactors;
        double curGenLevel[2] = {0.0, 0.0};
        double curCompLeftPerTone[2] = {0.0, 0.0};
        double curFreq[2] = {0.0, 0.0};
        bool curUseTargetLevelHighSNR[2] = {false, false};
        
        bool isRefPort = split && (port == reference_port[i_brick]);
        
        
        //set 'current' variables depending whether split or Gen Per Port                  
        if (split)
        {
            curFactors = factors_split[i_brick];
            
            curGenLevel[i_tone1] = gen_level_split[i_brick][i_tone1];
            curGenLevel[i_tone2] = gen_level_split[i_brick][i_tone2];
            
            curCompLeftPerTone[i_tone1] = compLeftForTone_split[i_brick][i_tone1];
            curCompLeftPerTone[i_tone2] = compLeftForTone_split[i_brick][i_tone2];
            
            curFreq[i_tone1] = frequency_split[i_brick][i_tone1];
            curFreq[i_tone2] = frequency_split[i_brick][i_tone2];
            
            curUseTargetLevelHighSNR[i_tone1] = useTargetLevelHighSNR_split[i_tone1];
            curUseTargetLevelHighSNR[i_tone2] = useTargetLevelHighSNR_split[i_tone2];
            
            //reference port has been determined in the reference setup code above
            if (isRefPort) 
            {
                curFactors = reference_factors[i_brick];  
                pa_code = ref_paCode[i_brick];

            }
            else
            {
                //reset factors for each pin, since we use these DSA values for each port
                curFactors.mux_dsa_in = 0;
                curFactors.port_dsa_in = 0;
                curFactors.port_dsa_out = 0;
            }
        
        }
        else // gen per port
        {
            curFactors = factors_GPP[i_port];
            curGenLevel[i_tone1] = gen_level_GPP[i_port][i_tone1];
            curGenLevel[i_tone2] = gen_level_GPP[i_port][i_tone2];
            
            curCompLeftPerTone[i_tone1] = compLeftForTone_GPP[i_port][i_tone1];
            curCompLeftPerTone[i_tone2] = compLeftForTone_GPP[i_port][i_tone2];
            
            curFreq[i_tone1] = frequency_GPP[i_port][i_tone1];
            curFreq[i_tone2] = frequency_GPP[i_port][i_tone2];
            
            curUseTargetLevelHighSNR[i_tone1] = useTargetLevelHighSNR_GPP[i_port][i_tone1];
            curUseTargetLevelHighSNR[i_tone2] = useTargetLevelHighSNR_GPP[i_port][i_tone2];
        }

        const int i_tone1 = 0;
        const int i_tone2 = RF_TONE_2 - RF_TONE_1;

        //we use the generator needing a higher level to calculate initial DSA usage
        RF_TONE higherLevelTone;
        RF_TONE lowerLevelTone;
        unsigned short i_ref_tone;
             
        //Split uses reference tone calculated in Reference block, Gen PP will use the higher level tone just calculated
        if (split)
        { 
            higherLevelTone = reference_tone[i_brick];
            i_ref_tone = reference_tone[i_brick] - RF_TONE_1;
        } 
        else
        {
            higherLevelTone = (curGenLevel[i_tone1] >= curGenLevel[i_tone2]) ? RF_TONE_1 : RF_TONE_2;

            //both require DSAs, both set to low threshold, check comp left instead to pick higher power signal
            if (curGenLevel[i_tone1] == curGenLevel[i_tone2])
                higherLevelTone = (curCompLeftPerTone[i_tone1] > curCompLeftPerTone[i_tone2]) ? RF_TONE_2 : RF_TONE_1;
        
            i_ref_tone = higherLevelTone - RF_TONE_1;
        }

        lowerLevelTone = (higherLevelTone == RF_TONE_1) ? RF_TONE_2 : RF_TONE_1;
        
        if (REDDRAGONDebugActive && tones == 2) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\tREF TONE (HIGHER LVL): %d\n", higherLevelTone + 1);

            // calculate compensation
        double compensation_left;

        //already calculated for GPP during 'Gen Levels + Compleft' block. Split needs to calculate for each port, only reference has been done
        if (split)
            compensation_left = curGenLevel[i_ref_tone] - expected_level_perTone[i_port][i_ref_tone] + gain[i_port][i_ref_tone] + (user_offset[i_port] + dut_gain[i_port]) - papr_port_tone[i_port][i_ref_tone];
        else
            compensation_left = curCompLeftPerTone[i_ref_tone];

        //Gen Correction Cafactor - use value determined in reference port for split, or get it now if GPP
        double genCorrection = 0.0;
        if (enableGenCorrection && !isRefPort)
        {
            if (split)
            {
                genCorrection = genCorrection_split[i_brick][higherLevelTone];   
            }
            else // fetch value for GPP
            {
                // Get generator correction calfactor and apply it to the compensation
                RF_GENERATOR generator = REDDRAGONSM->GetGenerator(port, higherLevelTone);
                
                genCorrection = GetGenCorrection (brick, generator, path_GPP[i_port], gen_level_GPP[i_port][higherLevelTone], frequency_GPP[i_port][higherLevelTone]);
            }
            
            if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\tGEN CORRECTION CALFACTOR: %.3f\n\n", genCorrection);
        }
        
        compensation_left += genCorrection;

        pa_compensation = 0.0;
 

            // if not nominal
            if (!isNominalMode)
            {
                // get all dsa calfactors
            double dsa_cal_freq = curFreq[i_ref_tone];    

                int codePIN = -1, codePOUT = -1;

                //get combination of PortIn and PortOut DSA settings that is closest to target compensation
            if (isRefPort)  //Reference port we have the factors determined, just use the compensation remaining to pass to PA Cf lookup
                {
                compensation_left = curCompLeftPerTone[i_ref_tone];
                if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\tREFERENCE PORT (SPLIT)\n\n");
            }
            else
            {
                double totalPortDSAUsed = 0.0;
                double maxPortDSA = 0.0;
                //used to get back results from GetDSACombo()
                double resultCompLeft[2]; //per tone
                
                resultCompLeft[higherLevelTone] = compensation_left;
                resultCompLeft[lowerLevelTone] = curCompLeftPerTone[lowerLevelTone];
                               
                if (split && REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\tNON REF PORT (SPLIT)\n\n");
                
                if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\tGEN LEVEL=%.2f, EXPECTED LEVEL=%.2f, PATH GAIN=%.2f, PAPR=%.2f\n", curGenLevel[i_ref_tone], expected_level_perTone[i_port][i_tone1], gain[i_port][i_ref_tone], papr_port_tone[i_port][i_ref_tone]);
                
                RF_GENERATOR curGen = REDDRAGONSM->GetGenerator(port, higherLevelTone);
                //Determine DSAs to be used in this setup. 
                //Output -> CompLeft[higher Tone], Mux In DSA Needed?[both tones], factors (decided DSA values), and totalPortDSA (DUT + PortIn Attenuation)  
                GetDsaCombo(split, isRefPort, isVector, curUseTargetLevelHighSNR[higherLevelTone], port, dsa_cal_freq, curFreq, tones, higherLevelTone, curGen, curGenLevel, overlay_pin_resource[i_port],
                                                                                (split?  mux_in_dsa_needed_split[i_brick] : mux_in_dsa_needed_GPP[i_port]), curFactors, resultCompLeft, totalPortDSAUsed, maxPortDSA);
                
                //update compLeft for both tones after GetDSACombo (split mode does this earlier during the reference port setup)
                if (!split)
                {
                    compLeftForTone_GPP[i_port][higherLevelTone] = resultCompLeft[higherLevelTone]; 
                    compLeftForTone_GPP[i_port][lowerLevelTone] = resultCompLeft[lowerLevelTone] + totalPortDSAUsed;       
                }
                
                double minReachableLevel = REDDRAGON_SOURCE_MIN_LEVEL;
                double maxReachableLevel = REDDRAGON_SOURCE_MAX_LEVEL;
                //Populate LevelRange cache, specific reachable min and max if MaxLevel, otherwise system source min and max
                if (st.MaxLevel != UTL_VOID)
                {
                    //if split and mux in DSA activated
                    if (split && mux_in_dsa_needed_split[i_brick][higherLevelTone])
                    {
                        minReachableLevel = expected_level_perTone[i_port][i_ref_tone] + (maxPortDSA - totalPortDSAUsed + resultCompLeft[higherLevelTone]);
                        
                        //max level for non ref ports is when port module DSAs are set to 0, only mux in DSA for attenuation
                        maxReachableLevel = expected_level_perTone[i_port][i_ref_tone] - totalPortDSAUsed + resultCompLeft[higherLevelTone];
                        
                    }
                    //if mux in DSA is activated in GPP MaxLevel, any change in level will move generator, so Min and Max are user level
                    else if (!split && mux_in_dsa_needed_GPP[i_port][i_ref_tone])
                    {
                        minReachableLevel = expected_level_perTone[i_port][i_ref_tone];
                        maxReachableLevel = expected_level_perTone[i_port][i_ref_tone];
                    }
                    //if no mux in DSA, max is MaxLevel, and min is based on totalPortDSAUsed vs maxPortDSA (only first Port DSA maxed)
                    else
                    {
                        minReachableLevel = expected_level_perTone[i_port][i_ref_tone] + (maxPortDSA - totalPortDSAUsed + resultCompLeft[higherLevelTone]);
                        maxReachableLevel = st.MaxLevel;
                    }
                    
                    //Extended validation warning if user is using MaxLevel below recommended limit
                    if (expected_level_perTone[i_port][i_ref_tone] < minReachableLevel && UTL_DRIVER_MANAGER::IsExtendedValidation() && !using_sim)
                    {
                      std::ostringstream stm;
                      stm.precision(5);
                      stm << "Warning: SetSource MaxLevel - Setting Port " << port << " level to " << expected_level_perTone[i_port][i_ref_tone];
                      stm << "dBm, which is less than the min recommended level of " << minReachableLevel << "dBm for optimized MaxLevel performance in the current setup. See GetSourceLevelRange() API for recommended limits.";
                      UTL_ReportExtValidationWarning(stm.str().c_str());    
                    }
                }

                REDDRAGONSourceLevelRangeMin->SetCache(instance, minReachableLevel);
                REDDRAGONSourceLevelRangeMax->SetCache(instance, maxReachableLevel);
                
                compensation_left = resultCompLeft[higherLevelTone];
            } // end if !isRefPort
            
            codePIN = (curFactors.port_dsa_in * 4);
            codePOUT = (curFactors.port_dsa_out * 4);       

            if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\tCOMP_LEFT=%f (in=%02X, out=%02X)\n", compensation_left, codePIN, codePOUT);
                
                // Now fine tune using the PA for non-ref ports
            if (compensation_left > 0.0 && !isRefPort)  //PA compensation only when requiring attenuation, can not guarantee amp above reference
                {
                
                double outputAtten = curFactors.port_dsa_out;
                double *dsas_p_outTmp = REDDRAGONReadCalFactors->Get(REDDRAGON_SCALAR_SOURCE_DELTA_RF_DSA_GAIN, port, 4, 0, 0, 0, 0, 0, 0, curFreq[i_ref_tone]);
                if (dsas_p_outTmp)
                {
                    unsigned short outCode = 0;
                    outCode = 4 * curFactors.port_dsa_out;
                        outputAtten = -1.0 * dsas_p_outTmp[outCode];
                    }
                    else if (!using_sim)
                    {
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid DSA Out calfactor", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
                        return;
                    }
                    
                    double pa_op = expected_level_peak[i_port] - total_papr[i_port] + outputAtten + compensation_left - overlay_port_gain_delta[i_port];  //PA operating point, average power, backoff by DUT DSA attenuation

                GetPaDigiPotCode(port, curFreq[i_ref_tone], compensation_left, pa_op, pa_code, pa_compensation);
                    compensation_left += pa_compensation;  //track the comp after PA does its thing

                   if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "PORT=%d PA=%f (%02X) REMAIN=%f\n", port, -pa_compensation, pa_code, compensation_left);
                }  //Comp Left >0 and !ref port
            }
            else
                //Nominals
                pa_code = SRC_PA_REF_CODE;

        if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\n\t*** FINAL DSAs / PA USED *** (Port %d): \n\t\tMuxIn[T1: %.2f, T2: %.2f] PortIn[%.2f] PortOut[%.2f]\n", port, (split? mux_in_dsa_needed_split[i_brick][RF_TONE_1] : mux_in_dsa_needed_GPP[i_port][RF_TONE_1]) ? 31.75 : 0.0, 
                                                    (split? mux_in_dsa_needed_split[i_brick][RF_TONE_2] : mux_in_dsa_needed_GPP[i_port][RF_TONE_2]) ? 31.75 : 0.0, curFactors.port_dsa_in, curFactors.port_dsa_out);

        //Now find the end point for Generators (Gen PP only, already determined in Reference Block for Split)
        if (!split)
        {           
            //Update both tones by port PA setting
            compLeftForTone_GPP[i_port][RF_TONE_1] += pa_compensation;
            compLeftForTone_GPP[i_port][RF_TONE_2] += pa_compensation;
         } 
         
         if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\t\tPA COMPENSATION: %.2f   COMP_LEFT: %.2f\n", pa_compensation, compensation_left);
        
        // if exhausted all DSAs and compLeft is still large, advise the user his setup could not reach the desired level
        if (!using_sim && split && !isVector && (compensation_left > REDDRAGON_COMPLEFT_THRESHOLD))
        {
            SITE si = (*i_pin).GetSite();               
           
            if (st.MaxLevel == UTL_VOID)
                UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, "Unable to provide accurate level in split mode.", UTL_VOID, si, "Port", FloatS(port), "Level", FloatS(peak_level[i_port][i_ref_tone]), __FILE__, __LINE__);
            else
                UTL_ReportError(UTL_ERR_GENERIC_ADVISORY, "Unable to provide accurate level in split mode.", UTL_VOID, si, "Port", FloatS(port), "Level", FloatS(peak_level[i_port][i_ref_tone]), "Suggested Min Level for Current MaxLevel Setup", FloatS(REDDRAGONSourceLevelRangeMin->GetCache(instance)), __FILE__, __LINE__);
            
        }
        
        /******* GENERATOR - FINAL CALCULATIONS AND PROGRAMMING (GPP ONLY) ****
            
            -Determine final generator levels
            -Set up job to program generators with determined gen level
            -Split mode already took care of this in the Reference Port block above
              
        ******************************CHAPTER 7*********************************/
        if (!split)
        {
        
            for (RF_TONE tone = RF_TONE_1; tone <= last_tone; ++tone)
            {
                //local vars that vary depending if in split mode / Gen PP
                RF_GENERATOR generator;
                double curFreq;
                
                //pointers to [tone] arrays
                double * curCompLeft;
                bool * curMuxInDSANeeded;
                double * curGenLevel;
                
                RF_TONE refTone;
                
                //gen per port values
                generator = REDDRAGONSM->GetGenerator(port, tone);
                curFreq = frequency_GPP[i_port][tone];
                curMuxInDSANeeded = mux_in_dsa_needed_GPP[i_port];
                refTone = higherLevelTone;
                curCompLeft = compLeftForTone_GPP[i_port];
                curGenLevel = gen_level_GPP[i_port];                                                                                                      
                
                //get mux
                RF_MODULE mux = (brick == REDDRAGON_BRICK_GEN(generator) ? REDDRAGON_MUX_GEN(generator) : REDDRAGON_OTHER_MUX(REDDRAGON_MUX_GEN(generator)));             
                
                double muxin_dsa_val = 0;
    
                //if determined to use mux in, and the dsa calfactors exist (not nominal mode)
                if (curMuxInDSANeeded[tone]) muxin_dsa_val = 31.75;
    
                int toneNum = (tone == RF_TONE_1) ? 1 : 2;
                double genAdjust = 0.0;
    
                //need to move Generator in Max Level as well to get the desired MaxLevel at the DUT
                //if Mux In is needed, algorithm will overcompensate and force generator higher so we can't ignore genAdjust
                if (curMuxInDSANeeded[tone])
                    genAdjust = curCompLeft[tone];
                else
                {
                    //(nominal mode OR vector) AND Reference (higher level) tone (Generator can move)
                    if ((isNominalMode || isVector) && (tone == refTone)) 
                    {
                        genAdjust = (st.MaxLevel == UTL_VOID) ? curCompLeft[tone] : 0.0;  //If MaxLevel controlled don't touch the gen
                    }
                    //Reference (higher level) tone and NOT nominal mode (Generator can't move)
                    else if ((tone == refTone) && (!isNominalMode))
                    {
                        genAdjust = 0.0;
                    }
                    else //not Reference tone
                        genAdjust = curCompLeft[tone];  //Allow lower level tone to move
                }
    
                if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\n\tGENERATOR Pre GenAdj: Level=%.3f, Freq=%.3f, Brick %d, CompLeft=%.3f, GenAdj=%.3f\n", toneNum, gen_level_GPP[i_port][tone], curFreq, i_brick, compLeftForTone_GPP[i_port][tone], genAdjust);
    
                //generator level will be the decided level from earlier + any final compensation left
                double finalGenLevel = curGenLevel[tone] - genAdjust;
                curGenLevel[tone] = finalGenLevel;  //added to fix follow on calcs
    
                if (finalGenLevel > REDDRAGON_HIGH_LEVEL_THRESHOLD)
                {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Setup requires generator to set level above 18dBm, which is not allowed.", UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
                    return;
                }
    
                //After adjusting the generator to final level we need to correct the compensation
                //curCompLeft[tone] -= genAdjust;
                if (!uninterruptedSource)
                {
                auto gen = REDDRAGONHW->GetGenerator(generator);
                if (gen && gen->rfsGen())
                {
                    bgMgr.insertTask(new SetFreqLvlTask(bgTaskSetGen, generator, curFreq, finalGenLevel, REDDRAGONSM->IsModulated())); 
                }
    
                if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\tGENERATOR SET(Brick %d, Tone %d, Generator %d): LEVEL=%.3f, FREQ=%.3f\n---\n", brick, toneNum, generator, finalGenLevel, curFreq);
    
                //reopen Mux in DSA after setting generator  
                if (tone == RF_TONE_1)
                {
                    muxGroup->items.push_back(std::make_tuple(REDDRAGONHW->GetMuxModule(brick, mux), RF_MUX_INPUT_A, muxin_dsa_val, true));
                 }
                else if (tone == RF_TONE_2)
                {
                    //if in 2tone mode, we're always using source mux A
                    muxGroup->items.push_back(std::make_tuple(REDDRAGONHW->GetMuxModule(brick, RF_MODULE_1), RF_MUX_INPUT_B, muxin_dsa_val, true));
                }
                } //end if (!uninterruptedSource)
            }  //End For TONE
        } //end !split
                
        // setup hardware  
        RF_GENERATOR generator = REDDRAGONSM->GetGenerator(port, RF_TONE_1);
        RF_MODULE mux = (brick == REDDRAGON_BRICK_GEN(generator) ? REDDRAGON_MUX_GEN(generator) : REDDRAGON_OTHER_MUX(REDDRAGON_MUX_GEN(generator)));

        // setup input stage of port module
        // determine port module input mode
        REDDRAGON_PORT_MODULE *getPortMod = REDDRAGONHW->GetPortModule(port);
        if (getPortMod)
            getPortMod->setPortForSource(hwc, REDDRAGON_PORT_MOD_PORT(port), (mux == RF_MODULE_1 ? RF_PORT_SRC_MODE_A : RF_PORT_SRC_MODE_B),
                                         curFactors.port_dsa_in, (curFactors.port_gain ? RF_PORT_SRC_GAIN_ON : RF_PORT_SRC_GAIN_OFF),
                                         curFactors.port_dsa_out, pa_code, !uninterruptedSource);

        // ** Open Mux Out switches (GPP) ** only one output mux switch is on at a time
        //In Split Mode, Mux Out switches are set by the two calls below after the pin loop
        if ((!split) && !uninterruptedSource)
        {
            //Set Port Path
            // setup output stage of the mux module connected to the port
            REDDRAGON_MUX_MODULE *getMuxMod(REDDRAGONHW->GetMuxModule(brick, mux)); // Mux output stage not affected by background.
            if (getMuxMod)  getMuxMod->setOutput(hwc, 0.0, REDDRAGON_MUX_MOD_PORT(port), curFactors.mux_gain);

            //close Mux Output Leg in other mux for this port module, since only one mux should be connected to a PM at a time
            // setup output stage of the mux module connected to the port
            REDDRAGON_MUX_MODULE *getOtherMuxMod(REDDRAGONHW->GetMuxModule(brick, REDDRAGON_OTHER_MUX(mux)));
            if (getOtherMuxMod)  getOtherMuxMod->resetPort(hwc, REDDRAGON_MUX_MOD_PORT(port)); // Mux port outputs not affected by background.
        }       

            // cache generator level
        REDDRAGONGenLevelTone1->SetCache(instance, curGenLevel[0]);
        REDDRAGONGenLevelTone2->SetCache(instance, curGenLevel[1]);
            
    }  // end pins
    if (skipRedundantPins) processedPins.clear();
        
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\n\t----End port loop\n");
    if (!uninterruptedSource)
    {
    // ** Open Mux Src Out switches (SPLIT) ** for port modules being used for source, close switches to the same PMs in the other mux
    if (split) 
    {
        /*check each brick to cover all possible brick configs*/
        for (RF_BRICK brick = first_brick; brick <= last_brick; ++brick) {
            unsigned short i_brick = brick - RF_BRICK_1;

            RF_GENERATOR generatorTone1 = REDDRAGONSM->GetGenerator(anyActive_port_onBrick[i_brick], RF_TONE_1);
            muxUsed = (brick == REDDRAGON_BRICK_GEN(generatorTone1) ? REDDRAGON_MUX_GEN(generatorTone1) : REDDRAGON_OTHER_MUX(REDDRAGON_MUX_GEN(generatorTone1)));

            REDDRAGON_MUX_MODULE *getMuxMod(REDDRAGONHW->GetMuxModule(brick, muxUsed)); // Mux output stage not affected by background.
            if (getMuxMod)  getMuxMod->setOutput(hwc, 0.0, module_used[i_brick], mux_gain_of_used_path[i_brick]);
            REDDRAGON_MUX_MODULE *getOthrMux(REDDRAGONHW->GetMuxModule(brick, REDDRAGON_OTHER_MUX(muxUsed)));
            if (getOthrMux) getOthrMux->resetPort(hwc, module_used[i_brick]);
        }
    }

    if (!muxGroup->items.empty())  // Done with direct setup, insert muxInput DSA programming for background setup once generator setup completes.
        bgMgr.insertTask(muxGroup);
    } // end if (!uninterruptedSource)

    bgMgr.checkTaskProgress(hwc);  // Check for background error and accum wait delayItem into QueuedDelay mechanism.
    hwc.usDelay() |= bgMgr.getDelayItem(); // Add delay item for wait by delayManager.
    
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\nEND UTL_REDDRAGON_PR_SOURCE_SETUP::Write()\n***********************************************\n\n");
    
    // hardware dump
    if (REDDRAGONDebugActive) REDDRAGONHW->Dump();

    // turn off sbc clock
    // when activateSBC is disposed, the clock is disabled.
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_TERMINATION::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_TERMINATION::Write(const utl_IPinML& pins, const int& value)
{
	// debug
	if (REDDRAGONDebugActive)
		REDDRAGON_DEBUG("UTL_REDDRAGON_PR_TERMINATION::Write()");
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

	// turn on SBC Clock
    RFSystem::BrickClockContext activateSBC(hwc, *REDDRAGONHW);

	// loop pins
	utl_IPinMLIter i_pin;
	for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
	{
		// get pin info
		RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();

		// reset port
		REDDRAGON_PORT_MODULE* getPortMod = REDDRAGONHW->GetPortModule(port);
		
		if (getPortMod)
            getPortMod->resetPort(hwc, REDDRAGON_PORT_MOD_PORT(port));
        else
        {
        	   char portStr[20];
		    snprintf(portStr, 20, "%d", (int)port);
		
            UTL_ReportError(UTL_ERR_INVALID_PIN, "Invalid Pin passed to Terminate- Port Module object not found", UTL_VOID, NO_SITES, "Pin Number", StringS(portStr), __FILE__, __LINE__);
            return;
        } 
           
	}

	// hardware dump
	if (REDDRAGONDebugActive)
		REDDRAGONHW->Dump();


	// turn off SBC Clock
    // when activateSBC is disposed, the clock is disabled.
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_USER_MEASURE_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_USER_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    // debug
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG("UTL_REDDRAGON_PR_USER_MEASURE_SETUP::Write()");
    RD_DEBUG_TRACE();
    
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

    //disable SweptS measurements in digitizer
    RDTimer timeDisableSwSTw("DisableSweptS_TW", 1);
    if (REDDRAGONSM->CurrentSetup(RF_SETUP_MEASURE, false))
    {
       if(!REDDRAGONSM->IsSwept()) 
       {
           PinML digPins = REDDRAGONSM->GetDIGPins();
           if (digPins != UTL_VOID)
           {   
               unsigned64 dummyTW=0;
               unsigned dummyAvgs(0);
               std::vector<double> dummyFirFilters;
               UTL_DSP_TUNING_WORD_STRUCT st(UTL_DSP_TUNING_WORD_DISABLE_SWEPTS_TASK, dummyTW, dummyAvgs, dummyFirFilters);
               REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, digPins, st);
           }
       }
    }
    timeDisableSwSTw.endTimer();

    // turn on SBC Clock
    RDTimer timeActSbc("activateSBC", 1);
    RFSystem::BrickClockContext activateSBC(hwc, *REDDRAGONHW);
    timeActSbc.endTimer();

    RDTimer timeLaundry("Housekeeping", 1);
    // get reference to struct
    const UTL_RF_USER_MEASURE_STRUCT& st = (const UTL_RF_USER_MEASURE_STRUCT&)value;

    // save measure type
    REDDRAGONMeasureStart->m_task = st.Task;

    // overlay callback mechanism to get insertion loss
    static RFSystem::OverlayInsertionLossLookup *insertionLookup(RFSystem::OverlayInsertionLossLookup::getLookup(REDDRAGON_DRIVER::GetRDDriver()->HWTypeREDDRAGON));

    // save for prepare
    m_if_path = st.IFPath;

    // check some conditions
    bool is_scalar = ((st.Task == UTL_RF_MEASURE_SETUP_TASK) || (st.Task == UTL_RF_USER_MEASURE_SETUP_TASK) || (st.Task == UTL_RF_HARMONICS_MEASURE_SETUP_TASK));
    bool is_vector = ((st.Task == UTL_RF_VECTOR_1PORT_MEASURE_SETUP_TASK) || (st.Task == UTL_RF_VECTOR_2PORT_MEASURE_SETUP_TASK));
    bool is_swept  = ((st.Task == UTL_RF_SWEPT_1PORT_MEASURE_SETUP_TASK) || (st.Task == UTL_RF_SWEPT_2PORT_MEASURE_SETUP_TASK));
    bool is_noise  = ((st.Task == UTL_RF_NOISE_TERMINATION_MEASURE_SETUP_TASK) || (st.Task == UTL_RF_NOISE_YFACTOR_MEASURE_SETUP_TASK));
    bool use_dig = REDDRAGONSM->UseDigitizer();
    if (REDDRAGONDebugActive) {
        REDDRAGON_DEBUG(RF_DEBUG_INFO, "SCALAR MEASURE: %s\n", is_scalar ? "TRUE" : "FALSE");
        REDDRAGON_DEBUG(RF_DEBUG_INFO, "VECTOR MEASURE: %s\n", is_vector ? "TRUE" : "FALSE");
        REDDRAGON_DEBUG(RF_DEBUG_INFO, " SWEPT MEASURE: %s\n",  is_swept ? "TRUE" : "FALSE");
        REDDRAGON_DEBUG(RF_DEBUG_INFO, " NOISE MEASURE: %s\n",  is_noise ? "TRUE" : "FALSE");
    }

    // check RD license
    if ((st.Harmonic * st.Frequency).AnyGreater(8e9)) {
        const unsigned numLicenseNeeded(1);
        stgcore::Licensing::InstanceContext ctx { stgcore::Licensing::InstanceContext::Mode::PerSession };
        unsigned numRDMEAS8P5GLicense = RDMEAS8P5G.CheckAndAcquireLicenses(numLicenseNeeded);

        if (numRDMEAS8P5GLicense < numLicenseNeeded) {
            std::stringstream ss;
            ss << "No license found for Measuring 8GHz to 8.5GHz.";
            ss << " This feature requires 1 RDMEAS8P5G license.";
            ss << " " << numRDMEAS8P5GLicense << " RDMEAS8P5G licenses acquired.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, ss.str().c_str(), UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
            return;
        }
    }

    // save frequency (checks for scalar in validate)
    SiteIter si = ActiveSites.Begin();
    double frequency = st.Frequency[*si][0];

    //if RF DSP Recorder on, send measure type string to digitizer
    if (UTLRFDSPRecorderSupport::IsRecording() && REDDRAGONSM->CurrentSetup(RF_SETUP_MEASURE, false))
    {
        PinML digPins = REDDRAGONSM->GetDIGPins();
        if (digPins != UTL_VOID)
        {
            StringS measType;
            if (st.Task == UTL_RF_MEASURE_SETUP_TASK)
                measType = "CW";
            else if (st.Task == UTL_RF_USER_MEASURE_SETUP_TASK)
                measType = "USER";
            else if (is_vector)
                measType = "VECTOR";
            else if (is_swept)
                measType = "SWEPTS";
            else if (is_noise)
                measType = "NOISE";

            // send one string with 3 CSV values to DSP Recorder tool: "<Measure Type>,<Measure Freq>,<RF Measure Setup Name>"
            std::stringstream msrDescStream;
            msrDescStream << measType << ",";
            msrDescStream << std::to_string(frequency/1e6).c_str() << ",";
            msrDescStream << REDDRAGONSM->GetSetupName(RF_SETUP_MEASURE);
            
            StringS msrDescStr = msrDescStream.str().c_str();

            REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_MEASURE_DESCRIPTION, digPins, StringM1D(digPins.GetNumPins(), msrDescStr));  
        }
    }

    // If user in DCV passed in BoolS to Check for Interpolation, set it to initial state = false
    // (will be changed to true later if measure path interpolation is used)
    if (st.CheckForInterpolation != UTL_VOID)
        st.CheckForInterpolation = false;

    // check for high linearity or high SNR mode
    bool linearity = (st.Performance == RF_PERFORMANCE_HIGH_LINEARITY);
    timeLaundry.endTimer();
    
    RDTimer timeLoMuxWait("loMuxMod_waitForModBusy", 1);    
    BackGroundMgr &bgMgr(BackGroundMgr::get());
    for (RF_BRICK brick = RF_BRICK_1; brick <= RF_BRICK_2; ++brick) 
        if (auto loMuxMod = REDDRAGONHW->GetLOMuxModule(brick))
            bgMgr.waitForModBusy(loMuxMod); // Wait for any prior activity (not delays).
    timeLoMuxWait.endTimer();

    RDTimer timeLoPath("loPathSetup", 1);
    // reset LO MUX (before change generator frequency)
    if (st.ResetLO) {
        for (RF_BRICK brick = RF_BRICK_1; brick <= RF_BRICK_2; ++brick) 
			if (auto loMuxMod = REDDRAGONHW->GetLOMuxModule(brick))
				loMuxMod->resetPort(hwc, RF_PORT_ALL);
    }

    //max Mux In DSAs of LO Mux's before programming generator to prevent spikes
    for (RF_BRICK brick = RF_BRICK_1; brick <= RF_BRICK_2; ++brick) 
		if (auto loMuxMod = REDDRAGONHW->GetLOMuxModule(brick))
			loMuxMod->setInputDSA(hwc, RF_MUX_INPUT_A, 31.75);        
    timeLoPath.endTimer();

    RDTimer timeLoGen("programLoGen", 1);
    // program LO generator
    unsigned short harmonic = st.Harmonic[*(ActiveSites.Begin())][0];
    double lo_freq = frequency * harmonic;
    double lo_offset = st.LOOffset[*(ActiveSites.Begin())][0];
    RFGenWrapper *loGen(REDDRAGONHW->GetLOGenerator());
    if (!loGen->rfsGen()) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Error: LO generator not found.");
        return;
    }    
    auto lo_data(REDDRAGON_DATA::CalculateLOData(loGen->rfsGen(), lo_offset, lo_freq, /* update_lo_level= */ true));   
    unsigned bgTaskSetLo(bgMgr.getNextTaskSequenceId()); // Background task Id for programming Lo Generator
    unsigned bgTaskLoMux(bgMgr.getNextTaskSequenceId()); // Background task Id for programming LoMux. Must be allocated after loGeneratorId.
    bgMgr.insertTask(new SetupLOGenTask(bgTaskSetLo, loGen, lo_data));
    SetupLOMuxTaskPtr loMuxTask(new SetupLOMuxTask(bgTaskLoMux, lo_data.frequency));
    timeLoGen.endTimer();
    
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "LO GENERATOR:: FREQ=%10.6fGHz  OFFSET=%12.6fMHz\n", lo_freq / 1e9, lo_offset / 1e6);

    // loop pins
    utl_IPinML dig_pins;
    utl_IPinMLIter i_pin, i_dig_pin;
    if (use_dig)
    {
        dig_pins = UTL_GetInternalPinML(REDDRAGONSM->GetDIGPins());
        i_dig_pin = dig_pins.Begin();
    }
    utl_IRFloatM1DIter i_level(st.Level, i_pin);
    for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
    {
        RD_TIME_SCOPE("digPinLoop", 2);
        // get pin info
        SITE site = (*i_pin).GetSite();
        int instance = (*i_pin).GetInstance();
        RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
        RF_BRICK brick = REDDRAGON_BRICK_PORT(port);
        unsigned short pin_index = (*i_pin).GetPinIndex();
        int overlay_pin_resource = (*i_pin).GetResource();
        
        double filter_frequency = 0.0, hw_filter_frequency = 0.0, diplexer_frequency = 0.0, hw_diplexer_frequency = 0.0,
            occupied_bandwidth = st.OccupiedBandwidth == UTL_VOID ? 0 : st.OccupiedBandwidth[site][pin_index];
        
        RF_FILTER_TYPE filter_type;
        RF_PORT_FILTER if_filter;
        //diplexer must be set to default value since UTL error case will not have a default set and cause compiler error
        RF_PORT_DIPLEXER if_diplexer = RFPortDiplexerS(UTL_VOID);       
        
        //Allow internal driver or diag tasks to set specific filters, but not user measure RF API 
        if(st.Task != UTL_RF_USER_MEASURE_SETUP_TASK || !(st.Path == RF_RCV_PATH_UNKNOWN || st.Path == UTL_VOID))
        {
            //TODO: this is the old way of handling occupied bandwidth, left alone in case any internal drivers used it and expect it to work as such
            if (!(st.OccupiedBandwidth == UTL_VOID))
            {
                // if LO offset is < occupied bandwidth / 2.0 there would be spectral foldover in the IF (can be used for IMD3 testing to compress IF bandwidth)
                double highest_signal_frequency = fabs(st.LOOffset[*(ActiveSites.Begin())][0]) + (occupied_bandwidth / 2.0);
                filter_frequency = diplexer_frequency = (highest_signal_frequency < 1.25e6 ? 1.0e6 : highest_signal_frequency);
                filter_type = (highest_signal_frequency < 1.25e6 ? RF_FILTER_BAND_PASS : RF_FILTER_LOW_PASS);
            }
            else
            {
                filter_type = st.FilterType;
                filter_frequency = st.FilterFrequency[site][pin_index];
                diplexer_frequency = (!(st.DiplexerFrequency == UTL_VOID) ? st.DiplexerFrequency[site][pin_index] : (st.FilterType == RF_FILTER_LOW_PASS ? filter_frequency : 0.0));
            }
            
            if_diplexer = REDDRAGON_DATA::GetRcvPortDiplexer(diplexer_frequency, hw_diplexer_frequency);
            if_filter = REDDRAGON_DATA::GetRcvPortFilter(filter_type, filter_frequency, hw_filter_frequency);  
        }
        //Make sure user filter selection is a valid calibrated filter combo
        else if(st.FilterType != UTL_VOID && st.FilterFrequency != UTL_VOID )
        {
            if_filter = REDDRAGON_DATA::GetRcvPortFilter(st.FilterType, st.FilterFrequency[site][pin_index], hw_filter_frequency);
            
            bool validFilter = false; 
            bool validDiplexer = false; 
            
            int filterCombo = -1;
            for(int i = 0; i < ((REDDRAGONHW->IsDigWDSP() && is_scalar) ? REDDRAGON_CALIBRATED_FILTER_COMBOS_WDSP : REDDRAGON_CALIBRATED_FILTER_COMBOS); ++i)
            {

                switch(i)
                {
                    case 0: filterCombo = 1; break;
                    case 1: filterCombo = 9 - !REDDRAGONHW->IsDigWDSP(); break;
                    case 2: filterCombo = 10; break;
                    case 3: filterCombo = 13; break;
                    case 4: filterCombo = 17; break;
                    case 5: filterCombo = 7;  break;
                }
                
                REDDRAGON_SUPPORT::GetIFParamsFromFC(filterCombo, filter_frequency, filter_type, diplexer_frequency);
                
                if(hw_filter_frequency == filter_frequency && st.FilterType == filter_type)
                {
                    validFilter = true;
                    
                    //make sure user has selected a valid diplexer, only check diplexer if IF filter options are valid
                    if(st.DiplexerFrequency != UTL_VOID)
                    {   
                        if_diplexer = REDDRAGON_DATA::GetRcvPortDiplexer(st.DiplexerFrequency[site][pin_index], hw_diplexer_frequency); 
                        
                        if(hw_diplexer_frequency == diplexer_frequency)
                        {
                            validDiplexer = true;
                            break;
                        }
                    }
                    //if diplexer not selected just get it from the filter combo selection
                    else
                    {
                        if_diplexer = REDDRAGON_DATA::GetRcvPortDiplexer(diplexer_frequency, hw_diplexer_frequency);
                        validDiplexer = true;
                        break;
                    }
                }
                
            }// for filter combos
            
            if(!validFilter)
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Selected FilterType and IF_FilterFrequency are not supported",
                    UTL_VOID, NO_SITES, "Property", GetName(), "FilterType", st.FilterType, "IF_FilterFrequency", st.FilterFrequency,  __FILE__, __LINE__); 
                return;
            }
            if(st.DiplexerFrequency != UTL_VOID && !validDiplexer)
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Selected DiplexerFrequency and IF Filter are not supported",
                        UTL_VOID, NO_SITES, "Property", GetName(), "DiplexerFrequency", st.DiplexerFrequency, "FilterType", st.FilterType, "IF_FilterFrequency", st.FilterFrequency, __FILE__, __LINE__); 
                return;
            }
            if (!(REDDRAGONNominalCalFactor->GetCache() & RF_NOMINAL_CAL_FACTOR_ALL_MSR) && !REDDRAGON_SUPPORT::DoesFCSupportThisFreq(filterCombo, frequency, REDDRAGONHW->IsDigWDSP()? REDDRAGON::ParamsToDetermineFC_WDSP : REDDRAGON::ParamsToDetermineFC_DigHB))
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Measure frequency not supported with the selected IF filter and diplexer. Please refer to the Reddragon supported filters in the SetMeasureUser documentation.",
                        UTL_VOID, NO_SITES, "Measure Frequency", FloatS(frequency), "DiplexerFrequency", FloatS(diplexer_frequency), "FilterType", EnumS<RF_FILTER_TYPE>(filter_type), "IF_FilterFrequency", FloatS(filter_frequency), __FILE__, __LINE__); 
                return; 
            }
            
            
        }// if filter selections not void
        //otherwise set filters based on the highest IF freq, accounts for occupied bandwidth   
        else
        {
            double highest_signal_frequency = fabs(st.LOOffset[*(ActiveSites.Begin())][0]);
            int filterCombo = -1;

            if(highest_signal_frequency < 1.25e6)
            {
                if(highest_signal_frequency + occupied_bandwidth/2 >= 1.25e6)
                {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Selected LOOffset and OccupiedBandwidth exceed available IFFilter bandwidth",
                        UTL_VOID, NO_SITES, "Property", GetName(), "LOOffset + OBW/2", st.LOOffset + occupied_bandwidth/2, "IFFilter bandwidth", FloatM(1.25e6),  __FILE__, __LINE__); 
                    return;
                }
                
                filterCombo = 1;  
            }
                
            else if(highest_signal_frequency <= 20e6 && REDDRAGONHW->IsDigWDSP())
            {
                if(highest_signal_frequency + occupied_bandwidth/2 > 20e6)
                {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Selected LOOffset and OccupiedBandwidth exceed available IFFilter bandwidth",
                        UTL_VOID, NO_SITES, "Property", GetName(), "LOOffset + OBW/2", st.LOOffset + occupied_bandwidth/2, "IFFilter bandwidth", FloatM(1.25e6),  __FILE__, __LINE__); 
                    return;
                }

                filterCombo = 17;
            }         
            else
                filterCombo = REDDRAGONHW->IsDigWDSP()? 9 : 8;
             
            REDDRAGON_SUPPORT::GetIFParamsFromFC(filterCombo, filter_frequency, filter_type, diplexer_frequency);  
  
            if_diplexer = REDDRAGON_DATA::GetRcvPortDiplexer(diplexer_frequency, hw_diplexer_frequency);
            if_filter = REDDRAGON_DATA::GetRcvPortFilter(filter_type, filter_frequency, hw_filter_frequency);
            
            if (!(REDDRAGONNominalCalFactor->GetCache() & RF_NOMINAL_CAL_FACTOR_ALL_MSR) && !REDDRAGON_SUPPORT::DoesFCSupportThisFreq(filterCombo, frequency, REDDRAGONHW->IsDigWDSP()? REDDRAGON::ParamsToDetermineFC_WDSP : REDDRAGON::ParamsToDetermineFC_DigHB))
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Measure frequency not supported with the IF filter and diplexer selected for this setup. Please refer to the Reddragon supported filters in the SetMeasureUser documentation.",
                        UTL_VOID, NO_SITES, "Measure Frequency", FloatS(frequency), "DiplexerFrequency", FloatS(diplexer_frequency), "FilterType", EnumS<RF_FILTER_TYPE>(filter_type), "IF_FilterFrequency", FloatS(filter_frequency), __FILE__, __LINE__); 
                return; 
            }
        }

        RF_MSB_FILTER msb_filter;
        if (REDDRAGONHW->IsDigWDSP())
        {
            // WDSP has no filters, so we use the MSB filter on RedDragon instead.
            double msb_filter_frequency = REDDRAGONDigFilterFrequency->GetCache(instance);
            msb_filter = REDDRAGON_DATA::GetRcvMSBFilter(RF_FILTER_LOW_PASS, msb_filter_frequency);
        }
        else
            msb_filter = RF_MSB_FILTER_LP_900MHZ;


        // get digitizer info (index and filter), TODO, Niraj: This is serious hack. This should be coming from the digitizer itself and not hardcoded in RF driver.
        // short dig_idx = -1;
        // unsigned short dig_opt = 1;
        int dig_filter = 3;  // Default value, correct for WDSP (bypass)
        int dig_converter = 1; // Default value, correct for WDSP (only one converter)
        if (use_dig) {
            if (!REDDRAGONHW->IsDigWDSP()) // Hummingbird
            {                
                dig_filter = (st.DiplexerFrequency == 200e6 ? 2 : (st.DiplexerFrequency == 400e6 ? 1 : 3));
                dig_converter = (REDDRAGONConverterRate->GetCache(instance) >= 200e6 ? 1 : 2);
            }
            ++i_dig_pin;
        }

        if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "SetMeasureUser: MSBFILT=%d DIGFILT=%d DIGCONV=%d\n", msb_filter, dig_filter, dig_converter);

        // compute measure frequency based on fundamental freq and harmonic #
        double msr_frequency = frequency * harmonic;

        // consider level offset to determinne actual level
        double level_offset = 0.0;
        if (st.Scalar)
            level_offset = REDDRAGONMeasureLevelOffset->GetCache(instance);
        double level = (*i_level) + level_offset;

        //If this is an RF pin with an HMM module installed, there is an additional loss that must be accounted for in selecting the path if we are doing 
        // a fundamental measure.
        double overlay_rf_gain_nominal(0.0);
        double overlay_rf_gain(0.0);
     
        //RedDragon Calls overlay instrument twice 
        //first call will get the nominal gain value to compute the measure path for the PortEXP instrument
        //and other instrument like HMM return the actual insertion loss
        if (insertionLookup != 0 && !is_noise)
        {
            overlay_rf_gain_nominal = insertionLookup->getInsertionLoss(i_pin->GetResource(), msr_frequency);
            
            // vector needs to apply overlay in same direction for reflected and incident to pick same path for both
            // we pick path based on incident since it's highest power and we dont want to clip the digitizer
            if (st.Mode == RF_INCIDENT || is_vector || is_swept)
                overlay_rf_gain_nominal *= -1;
        }
        // define path (if not given)
        bool locked = (REDDRAGONPathMode->GetCache(instance) == RF_PATH_LOCKED);
        RF_RCV_PATH path = st.Path;
        if (path == RF_RCV_PATH_UNKNOWN)
            if (locked)
                path = REDDRAGONReceivePath->GetCache(instance);
            else
                path = REDDRAGON_DATA::GetMeasurePath(st.Mode, msr_frequency, is_vector, level + overlay_rf_gain_nominal, !use_dig, st.Performance, harmonic > 1);
        else
            locked = false;
        REDDRAGONReceivePathNoFilter->SetCache(instance, path); 
        REDDRAGONReceivePathFilter->SetCache(instance, path); 
            
        // define discriminator
        RF_PORT_DISCRIMINATOR rcv_rf_discriminator = REDDRAGON_SUPPORT::GetRcvPortDiscriminator(frequency,harmonic);

        //this is the second call to the overlay instrument to get the actual measure path gain for the PortEXP
        // other instrument like HMM return 0.0 on the second call
        if (insertionLookup != 0 && !is_noise && !is_vector && !is_swept)
        {
            overlay_rf_gain = insertionLookup->getOverlayCalFactorDelta(REDDRAGON_SCALAR_MEASURE_PATH_ABS_GAIN, i_pin->GetResource(), path, rcv_rf_discriminator + 1, if_diplexer + 1, if_filter + 1, msb_filter + 1,  dig_filter, 1, msr_frequency);
        }

        //for HMM kind of overlay instrument just use the nominal gain because thats the actual gain.
        if (overlay_rf_gain == 0.0 && !(REDDRAGONNominalCalFactor->GetCache() & PORTEXP_NOMINAL_MSR_RF_PATH_GAIN))
            overlay_rf_gain = overlay_rf_gain_nominal;

        // debug info
        if (REDDRAGONDebugActive)
            REDDRAGON_DEBUG(RF_DEBUG_INFO, "PATH=%d FILT=%d DISC=%d MODE=%d ISVECTOR=%d LEVEL=%f OVERLAY=%f FREQ=%f MEASFREQ=%f LOCKED=%d ISDIG=%d)\n" ,
                            path, if_filter, rcv_rf_discriminator, (unsigned int)(st.Mode), is_vector, level, overlay_rf_gain, frequency, msr_frequency, locked, use_dig);

        // hardware gains
        //TODO Mcollins Remove if_response
        double rf_gain = 0.0, if_gain = 0.0, if_response = 0.0, if_dsa_gain_cache = 0.0;
        double if_det_slope_offset[2] = { 1.0, 0.0 };

        // hardware DSA code/values to program
        int port_dsa_code_to_program = 0 /* nominal */, if_dsa_code_to_program = 0 /* nominal */, msb_dsa_code_to_program = 0 /* nominal */;
        double port_dsa_attn_value = 0 /* nominal */, if_dsa_attn_value = 0 /* nominal */, msb_dsa_attn_value = 0 /* nominal */, vector_dsa_attn = 0 /* nominal */;

        if (!(REDDRAGONNominalCalFactor->GetCache() & RF_NOMINAL_CAL_FACTOR_ALL_MSR) && !is_noise && !is_vector && !is_swept) // scalar measure
        {   //TODO Mcollins Remove if_response
            REDDRAGON_DATA::ApplyScalarMeasureCalibration(/* input  params */ port, rcv_rf_discriminator, if_diplexer, if_filter, msb_filter, dig_filter, dig_converter, path, linearity, level + overlay_rf_gain, msr_frequency, lo_data.if_frequency,
                                                          /* output params */ rf_gain, if_gain, if_response, if_dsa_gain_cache, port_dsa_code_to_program, port_dsa_attn_value, if_dsa_code_to_program, if_dsa_attn_value, msb_dsa_code_to_program, msb_dsa_attn_value, overlay_pin_resource, st.CheckForInterpolation);

            rf_gain += overlay_rf_gain;
        }
        else if (is_noise) // noise
        {
            // TODO, Niraj: Not implemented yet
//             REDDRAGON_DATA::ApplyNoiseMeasureCalibration(/* input  params */ port, rcv_rf_discriminator, if_diplexer, if_filter, msb_filter, dig_filter, dig_converter, path, linearity, level, msr_frequency, lo_data.if_frequency,
//                                                          /* output params */ rf_gain, if_gain, if_response, if_dsa_gain_cache, port_dsa_code_to_program, port_dsa_attn_value, if_dsa_code_to_program, if_dsa_attn_value, msb_dsa_code_to_program, msb_dsa_attn_value);
        }
        // debug info
        if (REDDRAGONDebugActive)
            REDDRAGON_DEBUG(RF_DEBUG_INFO, "PORT DSA=%.6f (0x%02x) IF DSA=%.6f (0x%02x) MSB DSA=%.6f (0x%02x)\n", port_dsa_attn_value, port_dsa_code_to_program, if_dsa_attn_value, if_dsa_code_to_program, msb_dsa_attn_value, msb_dsa_code_to_program);

        // get factors for path (based on level or given)
        REDDRAGON_MSR_FACTORS factors = REDDRAGON_DATA::GetMeasureFactors(path, (double)port_dsa_code_to_program / 4, (double)if_dsa_code_to_program / 4, vector_dsa_attn, is_vector);

        if (REDDRAGONDebugActive)
            REDDRAGON_DEBUG(RF_DEBUG_INFO, "MEASURE FACTORS: MODE=%i DSA_PORT=%f DSA_VEC=%f PORT_GN=%i RCV_GN=%i DSA_IF=%f\n", 
                            factors.mode, factors.dsa_port, factors.dsa_vector, factors.port_gain, factors.rcv_gain, factors.dsa_if);
        
        SetGainToBypassAndDsaToMaxAttenuation(hwc, factors.mode, brick, port);
        REDDRAGON_PORT_MODULE *getPortMod = REDDRAGONHW->GetPortModule(port);
        if (getPortMod)
            getPortMod->setPortForMeas(hwc, REDDRAGON_PORT_MOD_PORT(port), 
                                       factors.mode, factors.dsa_port, factors.port_gain, factors.dsa_vector,
                                       factors.rcv_gain, rcv_rf_discriminator, if_diplexer, factors.dsa_if, if_filter);

        // The calls below (Opening the LO switches/dsa) are now being done in Prepare to allow for concurrent measurements 
        // not overriding previous LO setting. For now leaving in both places, to be discussed with James Kondel
        // ** Must maintain this position since used in vector / swept setups. 
        loMuxTask->muxPorts[REDDRAGONHW->GetLOMuxModule(brick)] += REDDRAGON_MUX_MOD_PORT(port);
         
        // Program the IF Filter and IF DSA on MSB Module
        REDDRAGON_RFBRICK *getBrick(REDDRAGONHW->GetBrick(brick));
        if (getBrick)
            getBrick->setPortIFPath(hwc, REDDRAGON_PORT_MOD(port), msb_filter, msb_dsa_code_to_program / 4.0, use_dig);

        // cache data
        REDDRAGONMeasureMode->SetCache(instance, st.Mode);
        REDDRAGONMeasureLevel->SetCache(instance, *i_level);
        REDDRAGONMeasureFrequency->SetCache(instance, frequency);
        REDDRAGONHarmonic->SetCache(instance, harmonic);
        REDDRAGONLOOffset->SetCache(instance, lo_data.offset);
        REDDRAGONIFFrequency->SetCache(instance, lo_data.if_frequency);
        REDDRAGONLOFrequency->SetCache(instance, lo_data.frequency);
        REDDRAGONFilterType->SetCache(instance, filter_type);
        REDDRAGONFilterFrequency->SetCache(instance, hw_filter_frequency);
        REDDRAGONDiplexerFrequency->SetCache(instance, hw_diplexer_frequency);
        REDDRAGONOccupiedBandwidth->SetCache(instance, occupied_bandwidth);
        REDDRAGONReceivePath->SetCache(instance, path);
        REDDRAGONBin->SetCache(instance, REDDRAGONDownConversion->GetCache(instance) ? 0 : RFS::MATH::Bin(REDDRAGONSamples->GetCache(instance), REDDRAGONSampleRate->GetCache(instance), lo_data.if_frequency, REDDRAGONDigLOFrequency->GetCache(instance)));
        REDDRAGONRFGain->SetCache(instance, rf_gain);
        REDDRAGONRFCalfactor->SetCache(instance, -(rf_gain + if_gain));
        REDDRAGONIFGain->SetCache(instance, if_gain);
        //TODO Mcollins Remove if_response
        REDDRAGONIFResponse->SetCache(instance, if_response);
        REDDRAGONIFDetSlope->SetCache(instance, if_det_slope_offset[0]);
        REDDRAGONIFDetOffset->SetCache(instance, if_det_slope_offset[1]);
        REDDRAGONIFDSAGain->SetCache(instance, if_dsa_gain_cache);
        REDDRAGONDecimationRatioRead->SetCache(instance, 1);
        REDDRAGONDownConversionRead->SetCache(instance, false);
        REDDRAGONUndersamplingFactor->SetCache(instance, 1);
        REDDRAGONRecvRXDsa->SetCache(instance, port_dsa_attn_value);
        //TODO Mcollins need seperate Cache for if_dsa_attn_value and msb_dsa_attn_value
        REDDRAGONRecvIFDsa->SetCache(instance, if_dsa_attn_value + msb_dsa_attn_value);
        
        //if SetMeasure/SetMeasureUser is called, filter combo could have changed, mark FIR not loaded so it builds/fetches again in Prepare()/StartMeasure()
        REDDRAGONFIRFilterLoaded->SetCache(instance, false);

        // send to focus frequency file, ignore for vector and swept tasks since this is done separately for them
        if(st.Task != UTL_RF_VECTOR_1PORT_MEASURE_SETUP_TASK && st.Task != UTL_RF_VECTOR_2PORT_MEASURE_SETUP_TASK && st.Task != UTL_RF_SWEPT_1PORT_MEASURE_SETUP_TASK && st.Task != UTL_RF_SWEPT_2PORT_MEASURE_SETUP_TASK)
        UTLFocusFrequencySupport::AddFocusFreqData("RF_SETUP_MEASURE", port, msr_frequency, *i_level);
    } //end i_pins loop
    if (!loMuxTask->muxPorts.empty()) 
        bgMgr.insertTask(loMuxTask);

    // cache no pin based properties
    REDDRAGONMeasurePerformance->SetCache(st.Performance);
    REDDRAGONSyncMode->SetCache(st.SyncMode);

    RDTimer timeBgMgr("bgMgr_Delay",1);
    bgMgr.checkTaskProgress(hwc);  // Check for background error and accum wait delayItem into QueuedDelay mechanism.
    hwc.usDelay() |= bgMgr.getDelayItem(); // Add delay item for wait by delayManager.
    timeBgMgr.endTimer();
    
    // hardware dump
    if (REDDRAGONDebugActive)
        REDDRAGONHW->Dump();

    // turn off SBC Clock
    // when activateSBC is disposed, the clock is disabled.
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_VECTOR_1PORT_MEASURE_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// setup for a 1 port vector measurement
// . source uses path 19 (specific for vector)
// . measure uses a negative LO offset
// . 7MHz diplexer and 1MHz band pass filter are always selected
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_VECTOR_1PORT_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// debug
	if (REDDRAGONDebugActive)
		REDDRAGON_DEBUG("UTL_REDDRAGON_PR_VECTOR_1PORT_MEASURE_SETUP::Write()");

		//disable SweptS measurements in digitizer
    if (REDDRAGONSM->CurrentSetup(RF_SETUP_MEASURE, false))
    {
       if(!REDDRAGONSM->IsSwept()) 
       {
           PinML digPins = REDDRAGONSM->GetDIGPins();
           if (digPins != UTL_VOID)
           {   
               unsigned64 dummyTW=0;
               unsigned dummyAvgs(0);
               std::vector<double> dummyFirFilters;
               UTL_DSP_TUNING_WORD_STRUCT st(UTL_DSP_TUNING_WORD_DISABLE_SWEPTS_TASK, dummyTW, dummyAvgs, dummyFirFilters);
               REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, digPins, st);
           }
       }
    }

	// get reference to struct
	const UTL_RF_VECTOR_MEASURE_STRUCT& st = (const UTL_RF_VECTOR_MEASURE_STRUCT&)value;

	// check RD license
  if (st.Frequency.AnyGreater(6e9)) {
      const unsigned numLicenseNeeded(1);
      stgcore::Licensing::InstanceContext ctx { stgcore::Licensing::InstanceContext::Mode::PerSession };
      unsigned numRDSRC8P5GLicense = RDSRC8P5G.CheckAndAcquireLicenses(numLicenseNeeded);

      if (numRDSRC8P5GLicense < numLicenseNeeded) {
          std::stringstream ss;
          ss << "No license found for Sourcing 6GHz to 8.5GHz.";
          ss << " This feature requires 1 RDSRC8P5G license.";
          ss << " " << numRDSRC8P5GLicense << " RDSRC8P5G licenses acquired.";
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, ss.str().c_str(), UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
          return;
      }
	}

	// get # pins
	unsigned short num_pins = pins.GetNumPins();

	// get # frequencies
	unsigned long num_frequencies = st.Frequency.GetSize();

	// get # ratio averages
	unsigned long numRatioLoops = st.RatioAverages;
    
	// get measure setup based on resolution bandwidth
	REDDRAGON_MEASURE_DATA data;
	REDDRAGON_DATA::GetVectorMeasureCommonData(data, st.Frequency, st.ResolutionBandwidth);

	// make conversions
	FloatM1D level(num_pins, st.Level);
	FloatM1D frequency(num_pins, FloatM(st.Frequency[0]));
	FloatM1D bandwidth(num_pins, FloatM(st.ResolutionBandwidth));
	FloatM1D if_frequency(num_pins, data.if_frequency);
	bool isUtpSync(true);

	UTL_RF_DIG_MEASURE_TASK_ENUM task = (data.Dig_DDC ? UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK : UTL_RF_DIG_MEASURE_TASK);
		
	REDDRAGONDigMeasureSetup->Write(pins, UTL_RF_DIG_MEASURE_STRUCT
        (
            task,                                           //Task
            data.samples,                                   //Samples
            data.Dig_ConverterRate,                         //SampleRate
            data.Dig_DecRatio,                              //DecimationRatio
            data.Dig_FilterType,                            //FilterType
            data.Dig_FilterFrequency,                       //FilterFrequency
            st.Averages,                                    //Averages
            RF_AVERAGE_UTP,                                 //AverageMode
            UTL_VOID,                                       //Precision
            st.Frequency.GetSize() * 2 * numRatioLoops,     //Loops
            false,                                          //LowSampling
            data.if_frequency,                              //Carrier
            RF_IF_FREQUENCY,                                //FrequencyType
            0.0,                                            //Frequency
            true,                                           //SyncDDC - no-op flag
            isUtpSync,                                      //UTPSync
            true,                                           //UseInternalTrigger
            REDDRAGON_DATA::GetDSPConverter()               //ConverterSelection
         )
      );
    
	// setup source (always use path 1)
	REDDRAGONSourceSetup->Write(pins, UTL_RF_SOURCE_STRUCT(UTL_RF_SOURCE_PATH_TASK, level, frequency, UTL_VOID, UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, RF_SRC_PATH_1));

    REDDRAGONUserMeasureSetup->Write(pins, UTL_RF_USER_MEASURE_STRUCT
        (   
            st.Task,                        //Task
            RF_INCIDENT,                    //Mode
            level,                          //Level
            frequency,                      //Frequency
            UnsignedM1D(num_pins, 1),       //Harmonic
            if_frequency,                   //LOOffset
            data.pm_filter_type,             //FilterType                                    
            FloatM1D(num_pins, data.pm_filter_frequency),        //FilterFrequency
            FloatM1D(num_pins, data.diplexer_frequency),      //DiplexerFrequency
            UTL_VOID,                       //OccupiedBandwidth
            RF_PERFORMANCE_HIGH_LINEARITY,  //Performance
            RF_SYNC_MODE_SYNCHRONOUS,       //SyncMode
            RF_IF_PATH_AUTO,                //IFPath
            st.Path1,                        //Path
            false                           //Scalar
            //false                           //reset LO
         )
      );

	// for all ports
	utl_IPinMLIter i_pin;
	for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
	{
		// get pin info
		int instance = (*i_pin).GetInstance();
		RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();

		// send to focus frequency file
		for (unsigned long index = 0; index < num_frequencies; ++index)
			UTLFocusFrequencySupport::AddFocusFreqData("RF_SETUP_VECTOR", port, st.Frequency[index], st.Level[(*i_pin).GetSite()]);

		// cache data
		REDDRAGONVectorRatioAverages->SetCache(instance, st.RatioAverages);
	}

	// store local data
	// Get the max capture time per trigger
	m_capture_wait = GetMaxCaptureTimePerTrigger(REDDRAGONSM->GetDIGPins(), data.Dig_DDC, isUtpSync, data.samples, st.Averages, data.Dig_ConverterRate/data.Dig_DecRatio);
	if (REDDRAGONDebugActive)
		REDDRAGON_DEBUG(RF_DEBUG_INFO, "m_capture_wait: %f\n", m_capture_wait);
	m_level = level;
    pm_filter_type = data.pm_filter_type;
    pm_filter_frequency = data.pm_filter_frequency;
    diplexer_frequency = data.diplexer_frequency;
	PRS->VectorMeasureReadData()->_frequencies = st.Frequency;
	m_if_frequency = if_frequency;
	m_ratio_averages = st.RatioAverages;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_VECTOR_2PORT_MEASURE_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_VECTOR_2PORT_MEASURE_SETUP::Write(const utl_IPinML& ipins1, const UTL_GENERIC_STRUCT& value)
{
	// debug
	if (REDDRAGONDebugActive)
		REDDRAGON_DEBUG("UTL_REDDRAGON_PR_VECTOR_2PORT_MEASURE_SETUP::Write()");

		//disable SweptS measurements in digitizer
    if (REDDRAGONSM->CurrentSetup(RF_SETUP_MEASURE, false))
    {
       if(!REDDRAGONSM->IsSwept()) 
       {
           PinML digPins = REDDRAGONSM->GetDIGPins();
           if (digPins != UTL_VOID)
           {   
               unsigned64 dummyTW=0;
               unsigned dummyAvgs(0);
               std::vector<double> dummyFirFilters;
               UTL_DSP_TUNING_WORD_STRUCT st(UTL_DSP_TUNING_WORD_DISABLE_SWEPTS_TASK, dummyTW, dummyAvgs, dummyFirFilters);
               REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, digPins, st);
           }
       }
    }

    // get reference to struct
    const UTL_RF_VECTOR_MEASURE_STRUCT& st = (const UTL_RF_VECTOR_MEASURE_STRUCT&)value;

  //check if multiport pins in RD6
    if(REDDRAGON_SUPPORT::isRD6())
    {
    
        PinML pins[2];
        pins[0] = REDDRAGONSM->GetPins(RF_SETUP_MEASURE, 0);
        pins[1] = REDDRAGONSM->GetPins(RF_SETUP_MEASURE, 1);
        
        utl_IPinML ipins[2];
        ipins[0] = UTL_GetInternalPinML(pins[0]); //pins1;
        ipins[1] = UTL_GetInternalPinML(pins[1]);
        
        for(utl_IPinMLIter ipins1 = ipins[0].Begin(), ipins2 = ipins[1].Begin(); !ipins1.End() && !ipins2.End(); ++ipins1, ++ipins2)
        {
            RF_PORT port1 = (RF_PORT)(*ipins1).GetBoardChannel();
            RF_PORT port2 = (RF_PORT)(*ipins2).GetBoardChannel();
            
            if(!REDDRAGON_SUPPORT::isRD6Port((int)port1, (int)port2, true))
            {
                std::stringstream ss;
                ss << "Invalid setup pins, These pins require multiport support. Multiport pairs are not supported with RD6.";
                StringS pinName = (*ipins1).GetPinName();
                StringS pin2Name = (*ipins2).GetPinName();
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, ss.str().c_str(), UTL_VOID, NO_SITES, "Property", GetName(), "Pin1", pinName, "Pin2", pin2Name, __FILE__, __LINE__);
                return;  
            }
        }
    }
  
  // check RD license
  if (st.Frequency.AnyGreater(6e9)) {
      const unsigned numLicenseNeeded(1);
      stgcore::Licensing::InstanceContext ctx { stgcore::Licensing::InstanceContext::Mode::PerSession };
      unsigned numRDSRC8P5GLicense = RDSRC8P5G.CheckAndAcquireLicenses(numLicenseNeeded);

      if (numRDSRC8P5GLicense < numLicenseNeeded) {
          std::stringstream ss;
          ss << "No license found for Sourcing 6GHz to 8.5GHz.";
          ss << " This feature requires 1 RDSRC8P5G license.";
          ss << " " << numRDSRC8P5GLicense << " RDSRC8P5G licenses acquired.";
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, ss.str().c_str(), UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
          return;
      }
  }

	// get measure setup based on resolution bandwidth
	REDDRAGON_MEASURE_DATA data;
	REDDRAGON_DATA::GetVectorMeasureCommonData(data, st.Frequency, st.ResolutionBandwidth);

	// get # frequencies
	unsigned long num_frequencies = st.Frequency.GetSize();

	// get # ratio averages
	unsigned long numRatioLoops = st.RatioAverages;

	// get all pins
	PinML pins1 = REDDRAGONSM->GetCurrentPin(RF_SETUP_MEASURE);
	PinML pins2 = st.ForwardPins;
	utl_IPinML ipins2 = UTL_GetInternalPinML(pins2);
	ipins2.SetFilter(utl_HWAttr(REDDRAGON_DRIVER::GetRDDriver()->HWTypeREDDRAGON));
	PinML pins = pins1 + pins2;
	REDDRAGONSM->FindPin(pins, RF_SETUP_MEASURE, true);
	m_dig_pins = REDDRAGONSM->GetDIGPins();
	utl_IPinML ipins = UTL_GetInternalPinML(pins);
	bool isUtpSync(true);

	// setup digitzer // { "COMBO 8: 400MHz DIP / 1GHz LPF / HB 300MHz BPF",   RF_PORT_DIPLEXER_400MHZ,  RF_RD_FILTER_LP_1000MHZ, RF_MSB_FILTER_LP_900MHZ,  HB_FILTER_BP_300MHZ, HB_CONVERTER_400MHZ },
    UTL_RF_DIG_MEASURE_TASK_ENUM task = (data.Dig_DDC ? UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK : UTL_RF_DIG_MEASURE_TASK);
    
    REDDRAGONDigMeasureSetup->Write(ipins, UTL_RF_DIG_MEASURE_STRUCT
        (
            task, 
            data.samples, 
            data.Dig_ConverterRate,
            data.Dig_DecRatio,
            data.Dig_FilterType,
            data.Dig_FilterFrequency,
            st.Averages, 
            RF_AVERAGE_UTP, 
            UTL_VOID, 
            num_frequencies * 4 * numRatioLoops,
            false, 
            data.if_frequency, 
            RF_IF_FREQUENCY, 
            0.0, 
            true,   //SyncDDC - no-op flag
            isUtpSync, 
            true, 
            REDDRAGON_DATA::GetDSPConverter()
        )
    );
    
    // make conversions
	unsigned short num_pins = pins1.GetNumPins();
	FloatM1D level(num_pins, st.Level);
	FloatM1D frequency(num_pins, FloatM(st.Frequency[0]));
	FloatM1D bandwidth(num_pins, FloatM(0.0));
	FloatM1D if_frequency(num_pins, data.if_frequency);

	// setup measure (always use negative LO offset)
	REDDRAGONSM->FindPin(pins1, RF_SETUP_MEASURE, true);
	
	//TODO check out IF DSA, if it changes
    REDDRAGONUserMeasureSetup->Write(ipins1, UTL_RF_USER_MEASURE_STRUCT
        (
            st.Task, 
            RF_INCIDENT, 
            level, 
            frequency, 
            UnsignedM1D(num_pins, 1), 
            if_frequency, 
            data.pm_filter_type,
            FloatM1D(num_pins, data.pm_filter_frequency), 
            FloatM1D(num_pins, data.diplexer_frequency), 
            UTL_VOID, 
            RF_PERFORMANCE_HIGH_LINEARITY, 
            RF_SYNC_MODE_SYNCHRONOUS,
            RF_IF_PATH_AUTO, 
            st.Path1, 
            false
            //false
        )
    );
    
	// setup measure (always use negative LO offset)
	REDDRAGONSM->FindPin(pins2, RF_SETUP_MEASURE, true);
	
	 //if path is locked make sure we set the reflected path for the intial transmitted port
    RF_RCV_PATH path;
    
    if(st.Path2 == RF_RCV_PATH_6)
        path = RF_RCV_PATH_8;
    else if(st.Path2 == RF_RCV_PATH_7)
        path = RF_RCV_PATH_9;
    else
        path = RF_RCV_PATH_UNKNOWN;

    REDDRAGONUserMeasureSetup->Write(ipins2, UTL_RF_USER_MEASURE_STRUCT
        (
            st.Task, 
            RF_REFLECTED, 
            level + st.DUTGain, 
            frequency, 
            UnsignedM1D(num_pins, 1), 
            if_frequency, 
            data.pm_filter_type,
            FloatM1D(num_pins, data.pm_filter_frequency), 
            FloatM1D(num_pins, data.diplexer_frequency),  
            UTL_VOID, 
            RF_PERFORMANCE_HIGH_LINEARITY, 
            RF_SYNC_MODE_SYNCHRONOUS,
            RF_IF_PATH_AUTO, 
            path, 
            false
            //false
        )
    );
	
	// for all ports (both pins)
	REDDRAGONSM->FindPin(pins, RF_SETUP_MEASURE, true);
	utl_IPinMLIter i_pin1, i_pin2;
	for (i_pin1 = ipins1.Begin(), i_pin2 = ipins2.Begin(); !i_pin1.End(); i_pin1++, i_pin2++)
	{
		// get pin info
		int instance1 = (*i_pin1).GetInstance();
		RF_PORT port1 = (RF_PORT)(*i_pin1).GetBoardChannel();
		int instance2 = (*i_pin2).GetInstance();
		RF_PORT port2 = (RF_PORT)(*i_pin2).GetBoardChannel();

		// send to focus frequency file
		for (unsigned long index = 0; index < num_frequencies; index++)
			UTLFocusFrequencySupport::AddFocusFreqData("RF_SETUP_VECTOR", (short unsigned int)(port1 < port2 ? port1 : port2), (short unsigned int)(port1 < port2 ? port2 : port1), (double)st.Frequency[index], (double)st.Level[(*i_pin1).GetSite()]);

		// cache data
		REDDRAGONVectorWait->SetCache(instance1, st.Wait);
		REDDRAGONVectorWait->SetCache(instance2, st.Wait);
		REDDRAGONVectorRatioAverages->SetCache(instance1, st.RatioAverages);
		REDDRAGONVectorRatioAverages->SetCache(instance2, st.RatioAverages);
	}
    //TODO: change sample rate back when firmware is ready
	// store local data
	// Get the max capture time per trigger
	m_capture_wait = GetMaxCaptureTimePerTrigger(m_dig_pins, data.Dig_DDC, isUtpSync, data.samples, st.Averages, data.Dig_ConverterRate/data.Dig_DecRatio);
	m_user_wait = st.Wait;
	m_level = level;
	pm_filter_type = data.pm_filter_type;
    pm_filter_frequency = data.pm_filter_frequency;
    diplexer_frequency = data.diplexer_frequency;
	m_dut_gain = st.DUTGain;
	m_pins = st.ForwardPins;
	m_if_frequency = if_frequency;
	m_ratio_averages = st.RatioAverages;
	PRS->VectorMeasureReadData()->_frequencies = st.Frequency;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_SET_USERCAL::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_SET_USERCAL::Write(const UTL_GENERIC_STRUCT& value)
{
	//converts the given generic struct value into the USERCAL_STRUCT, then extracts the RFUserCal data
	userCal = ((const UTL_RF_SET_USERCAL_STRUCT&)value).data;

	return;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_TO_DSP_GAIN_OFFSET::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_TO_DSP_GAIN_OFFSET::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	// debug
	if (REDDRAGONDebugActive)
		REDDRAGON_DEBUG("UTL_REDDRAGON_TO_DSP_PR_GAIN_OFFSET::Write()");

	// get reference to struct
	const UTL_RF_TO_DSP_GAIN_OFFSET_STRUCT& st = (const UTL_RF_TO_DSP_GAIN_OFFSET_STRUCT&)value;

	PinML awg_pins = REDDRAGONSM->GetAWGPins(st.ModulationMode, st.Tone);
	if (st.Type == UTL_VOID) // common mode offset
	{
		// set common mode offset
		const DSPOffsetModeM1D mode(awg_pins.GetNumPins(), DSPOffsetModeM(DSP_OFFSET_INTERNAL));
		REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_OFFSET_MODE, awg_pins, mode);
		const FloatM1D offset(awg_pins.GetNumPins(), st.Value[0]);
		REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_OFFSET, awg_pins, offset);
	}
	else
	{
		switch(st.Type)
		{
		case DSP_ANALOG_GAIN:
			{
				const FloatM1D myGain(awg_pins.GetNumPins(), st.Value[0]);
				REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_GAIN, awg_pins,UTL_DSP_GAIN_STRUCT(UTL_DSP_GAIN_ANALOG_TASK, myGain));
				break;

			}
		case DSP_DIGITAL_GAIN:
			{
				const FloatM1D myGain(awg_pins.GetNumPins(), st.Value[0]);
				REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_GAIN, awg_pins,UTL_DSP_GAIN_STRUCT(UTL_DSP_GAIN_DIGITAL_TASK, myGain));
				break;

			}

		default: break;
		} // switch
	} //else
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_SWEPT_1PORT_MEASURE_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// setup for a 1 port swept S-Parameter measurement
// . source uses path 19 (specific for vector)
// . measure uses a negative LO offset
// . 7MHz diplexer and 1MHz band pass filter are always selected
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_SWEPT_1PORT_MEASURE_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "UTL_REDDRAGON_PR_SWEPT_1PORT_MEASURE_SETUP::Write()");

    UTL_RF_SWEPT_MEASURE_STRUCT const &st(static_cast<UTL_RF_SWEPT_MEASURE_STRUCT const &>(value));

    // check RD src license
    if ((st.StartFrequency > 6e9 || st.StopFrequency > 6e9)) {
        const unsigned numLicenseNeeded(1);
        stgcore::Licensing::InstanceContext ctx { stgcore::Licensing::InstanceContext::Mode::PerSession };
        unsigned numRDSRC8P5GLicense = RDSRC8P5G.CheckAndAcquireLicenses(numLicenseNeeded);

        if (numRDSRC8P5GLicense < numLicenseNeeded) {
            std::stringstream ss;
            ss << "No license found for Sourcing 6GHz to 8.5GHz.";
            ss << " This feature requires 1 RDSRC8P5G license.";
            ss << " " << numRDSRC8P5GLicense << " RDSRC8P5G licenses acquired.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, ss.str().c_str(), UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
            return;
        }
    }
    
    // check RD meas license
    if ((st.StartFrequency > 8e9 || st.StopFrequency > 8e9)) {
        const unsigned numLicenseNeeded(1);
        stgcore::Licensing::InstanceContext ctx { stgcore::Licensing::InstanceContext::Mode::PerSession };
        unsigned numRDMEAS8P5GLicense = RDMEAS8P5G.CheckAndAcquireLicenses(numLicenseNeeded);

        if (numRDMEAS8P5GLicense < numLicenseNeeded) {
            std::stringstream ss;
            ss << "No license found for Measuring 8GHz to 8.5GHz.";
            ss << " This feature requires 1 RDMEAS8P5G license.";
            ss << " " << numRDMEAS8P5GLicense << " RDMEAS8P5G licenses acquired.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, ss.str().c_str(), UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
            return;
        }
    }

    unsigned short num_pins = pins.GetNumPins();
    
    // initialize measure setup based on fixed frequency plan

    REDDRAGON_MEASURE_DATA sweptCommon;
    REDDRAGON_DATA::GetSweptMeasureCommonData(sweptCommon);
    
  if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "SweptCommon Data: Rate %d, Samples %d, deci Ratio %d, Filter Freq %f, IF Freq %f\n",
                                    sweptCommon.sample_rate, sweptCommon.samples, sweptCommon.Dig_DecRatio, sweptCommon.Dig_FilterFrequency, sweptCommon.if_frequency);

  // make conversions
 
    PinML pins1 = REDDRAGONSM->GetCurrentPin(RF_SETUP_MEASURE);
  unsigned long frequencies = REDDRAGON_DATA::BuildSweptMeasureFrequencyPlan(pins1, st.Path1, st.Level, st.StartFrequency, st.StopFrequency, st.FrequencyStep, m_measureFreqSet, st.GridMode);
   FloatM1D level(num_pins, st.Level);
  FloatM1D frequency(num_pins, FloatM(REDDRAGONSweptMeasureReadData->m_centerFreqs[0]));
    FloatM1D if_frequency(num_pins, sweptCommon.if_frequency);
  
  if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Number of frequencies in plan: %d, Size of measure freq set: %d\n",frequencies, m_measureFreqSet.size());
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Number of freq skips: %d \n", REDDRAGONSweptMeasureReadData->numTriggerSkips);

  // setup digitizer (2 loops per frequency)
     
    unsigned loops = 2 * (m_measureFreqSet.size() + REDDRAGONSweptMeasureReadData->numRingingLoops) * REDDRAGONSweptMeasureReadData->numSweepsRequired - REDDRAGONSweptMeasureReadData->numTriggerSkips;
    
   //first check if calculated loops for the sweep would fit in the digitizer, error if not
   IntS1D minloops;
   IntS1D maxloops;
   REDDRAGONDSPPM->GetPropertyConstraints(UTL_DSP_PR_LOOP_COUNT, REDDRAGONSM->GetDIGPins(), minloops, maxloops);
  
   if (maxloops.AnyLess(loops))
   {
       UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Defined Swept-S Setup exceeds maximum allowed memory of the digitizer. Please decrease the number of frequencies in the sweep.", UTL_VOID, NO_SITES, "Property", this->GetName(), "Sweep Required Loops", UnsignedS(loops), "Max Allowed Loops", UnsignedS(maxloops[0]),  __FILE__, __LINE__);
       return;
   }
   
  bool isUtpSync(true);
  bool ddc(true);
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "********* Loops: %d *********\n",loops);
    
    REDDRAGONDigMeasureSetup->Write(pins, UTL_RF_DIG_MEASURE_STRUCT
    (
        UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK, 
        sweptCommon.samples, 
        sweptCommon.sample_rate * sweptCommon.Dig_DecRatio, 
        sweptCommon.Dig_DecRatio,
        sweptCommon.Dig_FilterType, 
        sweptCommon.Dig_FilterFrequency, 
        st.Averages, 
        RF_AVERAGE_UTP, 
        RF_HIGH_PRECISION,     //Precision
        loops,           //Loops
        false,           //Low Sampling
        sweptCommon.if_frequency,     //Carrier
        RF_IF_FREQUENCY,     //FrequencyType
        0.0,           //Frequency
        true,           //SyncDDC - no-op flag
        isUtpSync,      //UTPSync
        true,           //use Internal Trigger
        REDDRAGON_DATA::GetDSPConverter()
    ));
    
    // setup source 
    REDDRAGONSourceSetup->Write(pins, UTL_RF_SOURCE_STRUCT
    (
        UTL_RF_SOURCE_PATH_TASK, 
        level, 
        frequency, 
        UTL_VOID, 
        UTL_VOID, 
        RF_PERFORMANCE_HIGH_LINEARITY, 
        RF_SRC_PATH_1        
    ));
    // AWG Setup
    
     //use swg instead of keysight
    const BoolS useExternalAWG = false;
    REDDRAGONPM->WriteProperty(UTL_RF_PR_RF_AWG_EXTERNAL, useExternalAWG);
    
    FloatS filter = 100e6; // 100 MHz low pass filter
    FloatS Frequency = 209.7152e6 / 2; // sets the sample rate as well as freq
  FloatS Phase = 0.0;
  RFModulationModeS mode = RF_MODULATION_I;
  RFToneS tone = RF_TONE_1;
  StringS Wave = "SweptSAWGWave";
  //RF.DefineSineWaveform(Wave, pins, filter, FDDS, 0.0, mode);
  PinML awg_pins = REDDRAGONSM->GetAWGPins(RF_MODULATION_I, RF_TONE_1);
  //StringS rf_wave = RFGetWaveformName(Wave, mode, tone);
  StringS rf_wave = StringS(Wave + (mode == RF_MODULATION_I ? "__I" : "__Q") + (tone == RF_TONE_1 ? "" : "2"));

  REDDRAGONWM->Add(new UTL_DSP_SINE_WAVEFORM(rf_wave, awg_pins, 1.0, 0.0, Frequency, Phase, 4096));
  // look for waveform
  UTL_DSP_WAVEFORM* waveform = (UTL_DSP_WAVEFORM*)(REDDRAGONWM->FindWaveform(rf_wave));

  // if not found report error
  if (!waveform) {
    UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "Waveform not found", UTL_VOID, NO_SITES, Wave, __FILE__, __LINE__);
    return;
  }

    waveform->SetSampleRate(Frequency);
    waveform->SetFilter(DSP_FILTER_LOW_PASS);
    waveform->SetFilterFrequency(filter);
    waveform->SetRange(1.0);
    waveform->SetLoopCount(0);
    //WaveformHWSetting[wave] = HWSetting(awg_pins, SamplingMode);
    //also, set sample rate on hardware
    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_SAMPLE_RATE, awg_pins, FloatM1D(awg_pins.GetNumPins(), (double)Frequency));              

  //RF.LoadWaveform(Wave, RF_TONE_1);
  BoolS Scaling = false;
  BoolS ApplyIQSkew = false;
  bool min_interpolation = false;
  bool zero_order_hold = false;
    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_WAVEFORM_LOAD, awg_pins, UTL_DSP_WAVEFORM_LOAD_STRUCT
    (
        UTL_DSP_WAVEFORM_LOAD_TASK, 
                                                             waveform, UTL_VOID, 
                                                             Scaling, 
                                                             ApplyIQSkew,
                                                             min_interpolation, 
        zero_order_hold
    ));
  //RF.SelectWaveform(Wave, pins, mode);
  UnsignedS Offset = 0;
  UnsignedS Samples = 0;
  REDDRAGONWM->Select(waveform, awg_pins);
  waveform->SetSelection(Offset, Samples);
  REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, awg_pins, StringM1D(awg_pins.GetNumPins(), rf_wave));

  // need to connect, enable and start the AWG
  //RF.ConnectAWG(awg_pins, mode);

    if (REDDRAGONSM->SelectPin (REDDRAGONSM->GetCurrentPin(RF_SETUP_SOURCE), RF_SETUP_SOURCE, true)) 
    {
    // enables generator modulation
    //RFPropertyManager->WriteProperty (UTL_RF_PR_MODULATION, Pins, BoolM1D(Pins.GetNumPins(), true));
    for (utl_IPinMLIter i_pin = pins.Begin() ; !i_pin.End() ; ++i_pin)
      REDDRAGONModulation->SetCache(i_pin->GetInstance(), true);
  }    

  BoolM1D mod(pins.GetNumPins(), true);
  REDDRAGONModulation->Write(pins, mod);

    
    
  // start AWG
//  REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_START, awg_pins, 1);

  // setup measure (always use negative LO offset)
    REDDRAGONUserMeasureSetup->Write(pins, UTL_RF_USER_MEASURE_STRUCT
    (
        st.Task, 
                                                                    RF_INCIDENT,         // mode
                                                                    level,             // level
                                                                    frequency,           // frequency
                                                                    UnsignedM1D(num_pins, 1),   // harmonic
        if_frequency,         // lo_offset
        sweptCommon.pm_filter_type,      // filter type
        FloatM1D(num_pins, sweptCommon.pm_filter_frequency),   // filter freq
        FloatM1D(num_pins, sweptCommon.diplexer_frequency),   // diplexer freq
                                                                    UTL_VOID,           // occupied BW
                                                                    RF_PERFORMANCE_HIGH_LINEARITY, 
                                                                    RF_SYNC_MODE_SYNCHRONOUS,
                                                                    RF_IF_PATH_THRU, 
        st.Path1, 
        false
    ));            // scalar
    
    
    
    //
    //  REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_CONNECT, awg_pins,
    //                           UTL_DSP_CONNECT_STRUCT(UTL_DSP_CONNECT_TASK, DSPConnectPathM1D(awg_pins.GetNumPins(), DSP_TO_COAX2), DSP_MODE_SE, CONNECT_REPLACE));
    
    // for all ports
    utl_IPinMLIter   i_pin;
    for (i_pin = pins.Begin(); !i_pin.End(); ++i_pin) 
    {
    RF_PORT port = (RF_PORT)i_pin->GetBoardChannel();

    // send to focus frequency file
    UTLFocusFrequencySupport::AddFocusFreqData("RF_SETUP_SWEPT", (double)port, 
        (double)9999,
        (double)st.StartFrequency, 
        (double)st.StopFrequency,
        (double)st.FrequencyStep, 
        (double)st.Level[i_pin->GetSite()]);
  }

    
    
    //TODO: Disabling the task here will reset necessary state from dig measure setup and
    //will cause improper setup of the wdsp dig, and result in incorrect swept measurements.
    //The tuning word task as it is needs to remain enabled throughout setup, prepare, and start measure
    //and will fail if disabled anywhere other than the end of the overall measurement.
    //However, if we don't disable this, any other 
    //non-swept related APIs called between swept api calls or in the same runtime
    //that use wdsp will inherit state/setup/settings that are specific
    //to swept mode, and will cause incorrect settings to be used everywhere else.
    //dummyTW=0;
    //dummAvgs=0;
    //std::vector<double> dummyFirFilters;
    //UTL_DSP_TUNING_WORD_STRUCT st3(UTL_DSP_TUNING_WORD_DISABLE_SWEPTS_TASK, dummyTW, dummyAvgs, dummyFirFilters);
    //REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, REDDRAGONSM->GetDIGPins(), st3);
    
    // store local data
    m_capture_wait = GetMaxCaptureTimePerTrigger(REDDRAGONSM->GetDIGPins(), ddc, isUtpSync, sweptCommon.samples, st.Averages, sweptCommon.sample_rate); // FIXME are these from the SweptSConcept.pdf?
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "m_capture_wait: %0.3f uS\n", m_capture_wait * 1e6);
    m_level = level;
    m_startFreq = st.StartFrequency;
    m_stopFreq =  st.StopFrequency;
    m_freqStep =  st.FrequencyStep;
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "User sweep args: start %f, stop %f, step %f", (double)m_startFreq, (double)m_stopFreq, (double)m_freqStep);
    m_if_frequency = if_frequency;
    

    unsigned64 dummyTW=0;
    unsigned maxUTPAvgs(0);
    unsigned points = sweptCommon.samples;
    unsigned utpAvgs = st.Averages; 

    UTL_DSP_TUNING_WORD_STRUCT st2(UTL_DSP_TUNING_WORD_ENABLE_SWEPTS_TASK, dummyTW, points, utpAvgs, loops, maxUTPAvgs, REDDRAGONSweptMeasureReadData->sweptSFirFilterCoefficients);
    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, REDDRAGONSM->GetDIGPins(), st2);

    // check returned MaxUTPAvgs and see if dig has enough memory to handle the sweep
    // if MaxUTPAvgs returns the same value as programmed, all is well. If different, then
    // dig could not handle sweep and suggests to the user the maximum UTP allowed for that sweep
    if (st.Averages != maxUTPAvgs)
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Defined Swept-S Setup exceeds maximum allowed memory of the digitizer. Please decrease the number of frequencies in the sweep, or lower the UTP averaging", UTL_VOID, NO_SITES, "Property", this->GetName(), "Current UTP Averages", UnsignedS(utpAvgs), "Max UTP Averages for this Sweep", UnsignedS(maxUTPAvgs),  __FILE__, __LINE__);
        return;
    }
 
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_SWEPT_2PORT_MEASURE_SETUP::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_SWEPT_2PORT_MEASURE_SETUP::Write(utl_IPinML const &ipins1, UTL_GENERIC_STRUCT const &value)
{
  if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "UTL_REDDRAGON_PR_SWEPT_2PORT_MEASURE_SETUP::Write()");
  RD_DEBUG_TRACE();

  UTL_RF_SWEPT_MEASURE_STRUCT const &st(static_cast<UTL_RF_SWEPT_MEASURE_STRUCT const &>(value));
    
    //check if multiport pins in RD6
    if(REDDRAGON_SUPPORT::isRD6())
    {
    
        PinML pins[2];
        pins[0] = REDDRAGONSM->GetPins(RF_SETUP_MEASURE, 0);
        pins[1] = REDDRAGONSM->GetPins(RF_SETUP_MEASURE, 1);
        
        utl_IPinML ipins[2];
        ipins[0] = UTL_GetInternalPinML(pins[0]); //pins1;
        ipins[1] = UTL_GetInternalPinML(pins[1]);
        
        for(utl_IPinMLIter ipins1 = ipins[0].Begin(), ipins2 = ipins[1].Begin(); !ipins1.End() && !ipins2.End(); ++ipins1, ++ipins2)
        {
            RF_PORT port1 = (RF_PORT)(*ipins1).GetBoardChannel();
            RF_PORT port2 = (RF_PORT)(*ipins2).GetBoardChannel();
            
            if(!REDDRAGON_SUPPORT::isRD6Port((int)port1, (int)port2, true))
            {
                std::stringstream ss;
                ss << "Invalid setup pins, These pins require multiport support. Multiport pairs are not supported with RD6.";
                StringS pinName = (*ipins1).GetPinName();
                StringS pin2Name = (*ipins2).GetPinName();
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, ss.str().c_str(), UTL_VOID, NO_SITES, "Property", GetName(), "Pin1", pinName, "Pin2", pin2Name, __FILE__, __LINE__);
                return;  
            }
        }
    }
    
  // check RD src license
  if ((st.StartFrequency > 6e9 || st.StopFrequency > 6e9)) {
      const unsigned numLicenseNeeded(1);
      stgcore::Licensing::InstanceContext ctx { stgcore::Licensing::InstanceContext::Mode::PerSession };
      unsigned numRDSRC8P5GLicense = RDSRC8P5G.CheckAndAcquireLicenses(numLicenseNeeded);

      if (numRDSRC8P5GLicense < numLicenseNeeded) {
          std::stringstream ss;
          ss << "No license found for Sourcing 6GHz to 8.5GHz.";
          ss << " This feature requires 1 RDSRC8P5G license.";
          ss << " " << numRDSRC8P5GLicense << " RDSRC8P5G licenses acquired.";
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, ss.str().c_str(), UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
          return;
      }
  }

  // check RD meas license
  if ((st.StartFrequency > 8e9 || st.StopFrequency > 8e9)) {
      const unsigned numLicenseNeeded(1);
      stgcore::Licensing::InstanceContext ctx { stgcore::Licensing::InstanceContext::Mode::PerSession };
      unsigned numRDMEAS8P5GLicense = RDMEAS8P5G.CheckAndAcquireLicenses(numLicenseNeeded);

      if (numRDMEAS8P5GLicense < numLicenseNeeded) {
          std::stringstream ss;
          ss << "No license found for Measuring 8GHz to 8.5GHz.";
          ss << " This feature requires 1 RDMEAS8P5G license.";
          ss << " " << numRDMEAS8P5GLicense << " RDMEAS8P5G licenses acquired.";
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER, ss.str().c_str(), UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
          return;
      }
  }

    RDTimer timerHousekeeping("Housekeeping", 1);


  // initialize measure setup based on fixed frequency plan
   REDDRAGON_MEASURE_DATA sweptCommon;
   REDDRAGON_DATA::GetSweptMeasureCommonData(sweptCommon);

  // get all pins
  PinML pins1 = REDDRAGONSM->GetCurrentPin(RF_SETUP_MEASURE);
  PinML pins2 = st.ForwardPins;
  utl_IPinML ipins2 = UTL_GetInternalPinML(pins2);
  ipins2.SetFilter(utl_HWAttr(REDDRAGON_DRIVER::GetRDDriver()->HWTypeREDDRAGON));
  PinML pins = pins1 + pins2;
  REDDRAGONSM->FindPin(pins, RF_SETUP_MEASURE, true);
  m_dig_pins = REDDRAGONSM->GetDIGPins();
  utl_IPinML ipins = UTL_GetInternalPinML(pins);

    //std::cout << st.CalMode << std::endl;
    
  // get # frequencies
  unsigned long num_frequencies = REDDRAGON_DATA::BuildSweptMeasureFrequencyPlan(pins1, pins2, st.Path1, st.Path2, st.Level, st.Level + st.DUTGain, st.StartFrequency, st.StopFrequency, st.FrequencyStep, m_measureFreqSet, st.GridMode);
  if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Number of frequencies in plan: %d, Size of measure freq set: %d\n",num_frequencies, m_measureFreqSet.size());

  // make conversions
  unsigned short num_pins = pins1.GetNumPins();
  FloatM1D level(num_pins, st.Level);
  FloatM1D frequency(num_pins, FloatM(REDDRAGONSweptMeasureReadData->m_centerFreqs[0]));
  FloatM1D if_frequency(num_pins, sweptCommon.if_frequency);

  // setup digitzer
  
  unsigned loops = 4 * (m_measureFreqSet.size() + REDDRAGONSweptMeasureReadData->numRingingLoops) * REDDRAGONSweptMeasureReadData->numSweepsRequired - (REDDRAGONSweptMeasureReadData->numTriggerSkips * 2);
  
  //check first if calculated sweep loops will fit in dig memory, error if not
  IntS1D minloops;
  IntS1D maxloops;
  REDDRAGONDSPPM->GetPropertyConstraints(UTL_DSP_PR_LOOP_COUNT, m_dig_pins, minloops, maxloops);
  
  if (maxloops.AnyLess(loops))
  {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Defined Swept-S Setup exceeds maximum allowed memory of the digitizer. Please decrease the number of frequencies in the sweep.", UTL_VOID, NO_SITES, "Property", this->GetName(), "Sweep Required Loops", UnsignedS(loops), "Max Allowed Loops", UnsignedS(maxloops[0]),  __FILE__, __LINE__);
      return;
  }
  
  bool isUtpSync(true);
  bool ddc(true);
  if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Loops: %d\n",loops);
  timerHousekeeping.endTimer();

    RDTimer timerDigWr("DigSetupWr", 1);

  REDDRAGONDigMeasureSetup->Write(ipins, UTL_RF_DIG_MEASURE_STRUCT(UTL_RF_DIG_MEASURE_DOWN_CONVERTED_TASK, 
                                                                   sweptCommon.samples, 
                                                                   sweptCommon.sample_rate * sweptCommon.Dig_DecRatio, 
                                                                   sweptCommon.Dig_DecRatio,
                                                                   DSP_FILTER_LOW_PASS, 
                                                                   sweptCommon.Dig_FilterFrequency, 
                                                                   st.Averages, 
                                                                   RF_AVERAGE_UTP, 
                                                                   RF_HIGH_PRECISION,     //Precision
                                                                   loops,           //Loops
                                                                   false,           //Low Sampling
                                                                   sweptCommon.if_frequency,       //Carrier
                                                                   RF_IF_FREQUENCY,     //FrequencyType
                                                                   0.0,           //Frequency
                                                                   true,           //SyncDDC - no-op flag
                                                                   isUtpSync,      //UTPSync
                                                                   true,          //use Internal Trigger
                                                                   REDDRAGON_DATA::GetDSPConverter()
                                                                   ));
  timerDigWr.endTimer();
      

  // AWG Setup
  
   //use swg instead of keysight
  const BoolS useExternalAWG = false;
  REDDRAGONPM->WriteProperty(UTL_RF_PR_RF_AWG_EXTERNAL, useExternalAWG);

  FloatS filter = 100e6; // 100 MHz low pass filter
  FloatS Frequency = 209.7152e6/2; //102.4e6; // sets the sample rate as well as freq
  FloatS Phase = 0.0;
  RFModulationModeS mode = RF_MODULATION_I;
  RFToneS tone = RF_TONE_1;
  StringS Wave = "SweptS2PAWGWave";

  //RF.DefineSineWaveform(Wave, pins, filter, FDDS, 0.0, mode);
  PinML awg_pins = REDDRAGONSM->GetAWGPins(RF_MODULATION_I, RF_TONE_1);
  if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "awg pins: %d, %s",awg_pins.GetNumPins(), (const char *)awg_pins.GetText() );
  //StringS rf_wave = RFGetWaveformName(Wave, mode, tone);
  StringS rf_wave = StringS(Wave + (mode == RF_MODULATION_I ? "__I" : "__Q") + (tone == RF_TONE_1 ? "" : "2"));

  REDDRAGONWM->Add(new UTL_DSP_SINE_WAVEFORM(rf_wave, awg_pins, 1.0, 0.0, Frequency, Phase, 4096));
  // look for waveform
  UTL_DSP_WAVEFORM* waveform = (UTL_DSP_WAVEFORM*)(REDDRAGONWM->FindWaveform(rf_wave));

  // if not found report error
  if (!waveform) {
    UTL_ReportError(UTL_ERR_OBJECT_NOT_FOUND, "Waveform not found", UTL_VOID, NO_SITES, Wave, __FILE__, __LINE__);
    return;
  }

    waveform->SetSampleRate(Frequency);
    waveform->SetFilter(DSP_FILTER_LOW_PASS);
    waveform->SetFilterFrequency(filter);
    waveform->SetRange(1.0);
    waveform->SetLoopCount(0);
    //WaveformHWSetting[wave] = HWSetting(awg_pins, SamplingMode);
    //also, set sample rate on hardware
    RDTimer timerAwgFs("AwgFs", 1);
    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_SAMPLE_RATE, awg_pins, FloatM1D(awg_pins.GetNumPins(), (double)Frequency));              
    timerAwgFs.endTimer();
    
  //RF.LoadWaveform(Wave, RF_TONE_1);
  BoolS Scaling = false;
  BoolS ApplyIQSkew = false;
  bool min_interpolation = false;
  bool zero_order_hold = false;
    RDTimer timerAwgWvLoad("AwgWaveLoad", 1);
  REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_WAVEFORM_LOAD, awg_pins, 
                                UTL_DSP_WAVEFORM_LOAD_STRUCT(UTL_DSP_WAVEFORM_LOAD_TASK, 
                                                             waveform, UTL_VOID, 
                                                             Scaling, 
                                                             ApplyIQSkew,
                                                             min_interpolation, 
                                                             zero_order_hold));
    timerAwgWvLoad.endTimer();
                                                             
  //RF.SelectWaveform(Wave, pins, mode);
  UnsignedS Offset = 0;
  UnsignedS Samples = 0;
    RDTimer timerAwgWvSel("AwgWaveSelect", 1);
  REDDRAGONWM->Select(waveform, awg_pins);
  waveform->SetSelection(Offset, Samples);
  REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_SELECTED_PATTERN_NAME, awg_pins, StringM1D(awg_pins.GetNumPins(), rf_wave));
    timerAwgWvSel.endTimer();
    
  // need to connect, enable and start the AWG
  //RF.ConnectAWG(awg_pins, mode);

//  REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_CONNECT, awg_pins,
//                                UTL_DSP_CONNECT_STRUCT(UTL_DSP_CONNECT_TASK, DSPConnectPathM1D(awg_pins.GetNumPins(), DSP_TO_COAX2), DSP_MODE_SE, CONNECT_REPLACE));

  if (REDDRAGONSM->SelectPin (REDDRAGONSM->GetCurrentPin(RF_SETUP_SOURCE), RF_SETUP_SOURCE, true)) {
    // enables generator modulation
    //RFPropertyManager->WriteProperty (UTL_RF_PR_MODULATION, Pins, BoolM1D(Pins.GetNumPins(), true));
    for (utl_IPinMLIter i_pin = ipins.Begin() ; !i_pin.End() ; ++i_pin)
      REDDRAGONModulation->SetCache(i_pin->GetInstance(), true);
  }    

  BoolM1D mod(pins.GetNumPins(), true);
  REDDRAGONModulation->Write(ipins, mod);

  // start AWG
//  REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_START, awg_pins, 1);

  // setup measure 
  REDDRAGONSM->FindPin(pins1, RF_SETUP_MEASURE, true);
  RDTimer timerMeasureWr1 ("MeasureUserWrite1", 1);  
  REDDRAGONUserMeasureSetup->Write(ipins1, UTL_RF_USER_MEASURE_STRUCT(st.Task, 
                                                                      RF_INCIDENT, 
                                                                      level, 
                                                                      frequency, 
                                                                      UnsignedM1D(num_pins, 1), 
                                                                      if_frequency, 
                                                                      sweptCommon.pm_filter_type,
                                                                      FloatM1D(num_pins, sweptCommon.pm_filter_frequency), 
                                                                      FloatM1D(num_pins, sweptCommon.diplexer_frequency), 
                                                                      UTL_VOID, 
                                                                      RF_PERFORMANCE_HIGH_LINEARITY, 
                                                                      RF_SYNC_MODE_SYNCHRONOUS, 
                                                                      RF_IF_PATH_THRU, 
                                                                      st.Path1, //path 1 or unknown?
                                                                      false));
    timerMeasureWr1.endTimer();

  // setup measure 
  REDDRAGONSM->FindPin(pins2, RF_SETUP_MEASURE, true);
  
  	 //if path is locked make sure we set the reflected path for the intial transmitted port
    RF_RCV_PATH path;
    
    if(st.Path2 == RF_RCV_PATH_6)
        path = RF_RCV_PATH_8;
    else if(st.Path2 == RF_RCV_PATH_7)
        path = RF_RCV_PATH_9;
    else
        path = RF_RCV_PATH_UNKNOWN;
  
  RDTimer timerMeasureWr2 ("MeasureUserWrite2", 1);  
  REDDRAGONUserMeasureSetup->Write(ipins2, UTL_RF_USER_MEASURE_STRUCT(st.Task, 
                                                                      RF_REFLECTED, 
                                                                      level, 
                                                                      frequency, UnsignedM1D(num_pins, 1), 
                                                                      if_frequency, 
                                                                      sweptCommon.pm_filter_type,
                                                                      FloatM1D(num_pins, sweptCommon.pm_filter_frequency), 
                                                                      FloatM1D(num_pins, sweptCommon.diplexer_frequency), 
                                                                      UTL_VOID, 
                                                                      RF_PERFORMANCE_HIGH_LINEARITY, 
                                                                      RF_SYNC_MODE_SYNCHRONOUS, 
                                                                      RF_IF_PATH_THRU, 
                                                                      path,  //path 1 or uknown?
                                                                      false));
    timerMeasureWr2.endTimer();

  RDTimer timerPinLoop ("FFF_WaitCache", 1);
  for (utl_IPinMLIter i_pin1(ipins1.Begin()), i_pin2(ipins2.Begin()); !i_pin1.End(); ++i_pin1, ++i_pin2) {
    // get pin info
    RF_PORT port1((RF_PORT)i_pin1->GetBoardChannel());
    RF_PORT port2((RF_PORT)i_pin2->GetBoardChannel());

    // send to focus frequency file
    UTLFocusFrequencySupport::AddFocusFreqData("RF_SETUP_SWEPT", (short unsigned int)(port1 < port2 ? port1 : port2), 
                                               (short unsigned int)(port1 < port2 ? port2 : port1), 
                                               (double)st.StartFrequency, 
                                               (double)st.StopFrequency, 
                                               (double)st.FrequencyStep,
                                               (double)st.Level[i_pin1->GetSite()]);

    // cache data
    REDDRAGONVectorWait->SetCache(i_pin1->GetInstance(), st.Wait);
    REDDRAGONVectorWait->SetCache(i_pin2->GetInstance(), st.Wait);
  }
  timerPinLoop.endTimer();
  

  // store local data
  m_capture_wait = GetMaxCaptureTimePerTrigger(m_dig_pins, ddc, isUtpSync, sweptCommon.samples, st.Averages, sweptCommon.sample_rate); // FIXME are these from the SweptSConcept.pdf?
  if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "m_capture_wait: %0.3f uS\n", m_capture_wait * 1e6);
  m_user_wait = st.Wait;
  m_level = level;
  m_startFreq = st.StartFrequency;
  m_stopFreq  = st.StopFrequency;
  m_freqStep  = st.FrequencyStep;
  if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "User sweep args: start %f, stop %f, step %f", (double)m_startFreq, (double)m_stopFreq, (double)m_freqStep);
  m_dut_gain  = st.DUTGain;
  m_pins = pins2;
  if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO,"%d Forward pins. First pin name: %s\n", m_pins.GetNumPins(), (const char *)m_pins.GetText());
  m_if_frequency = if_frequency;
  
  unsigned64 dummyTW=0;
  unsigned maxUTPAvgs(0);
  unsigned points = sweptCommon.samples;
  unsigned utpAvgs = st.Averages;
  
  RDTimer timerWdspSwept ("WDSP_TW_FIR", 1);
  UTL_DSP_TUNING_WORD_STRUCT st2(UTL_DSP_TUNING_WORD_ENABLE_SWEPTS_TASK, dummyTW, points, utpAvgs, loops, maxUTPAvgs, REDDRAGONSweptMeasureReadData->sweptSFirFilterCoefficients);
  REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, m_dig_pins, st2);
  timerWdspSwept.endTimer();
  
  if (st.Averages != maxUTPAvgs)
  {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Defined Swept-S Setup exceeds maximum allowed memory of the digitizer. Please decrease the number of frequencies in the sweep, or lower the UTP averaging", UTL_VOID, NO_SITES, "Property", this->GetName(), "Current UTP Averages", UnsignedS(utpAvgs), "Max UTP Averages for this Sweep", UnsignedS(maxUTPAvgs),  __FILE__, __LINE__);
      return;
  
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_SWEPT_MEASURE_READ_DATA::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_SWEPT_MEASURE_READ_DATA::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "UTL_REDDRAGON_PR_SWEPT_MEASURE_READ_DATA::Write()");

  UTL_RF_SWEPT_MEASURE_READ_STRUCT const &st(static_cast<UTL_RF_SWEPT_MEASURE_READ_STRUCT const &>(value));
  if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "   Type: %d, Mode %d\n", (int)st.ResultType, (int)st.DataMode);

  // save vector result type
  m_result_type = st.ResultType;
  m_data_mode = st.DataMode;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_SOURCE_ALC_MODE::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_SOURCE_ALC_MODE::Write(utl_IPinML const &pins, RFAlcModeM1D const &value)
{
    unsigned genSize(REDDRAGONHW->getMaxGeneratorId()+1);
    int alcTbl[genSize];
    memset(alcTbl, -1, sizeof(alcTbl));

    utl_IPinMLIter pinItr;
    utl_IREnumM1DIter alcMode(value, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        //if (REDDRAGONSM->IsModulated(tone))  // (tone is class member).
        unsigned genId(REDDRAGONSM->GetGenerator((RF_PORT)pinItr->GetBoardChannel(), tone));
        if (genId < genSize) 
            alcTbl[genId] = *alcMode; // Only program each generator once using last value, maintains existing functionality.

        SetCache(pinItr->GetInstance(), *alcMode);
    }
    BackGroundMgr &bgMgr(BackGroundMgr::get());
    for(int i(genSize); --i >= 0; ) 
        if (alcTbl[i] >= 0) {
            RF_GENERATOR genId(static_cast<RF_GENERATOR>(i));
            auto gen = REDDRAGONHW->GetGenerator(genId);
            RFS::GENERATOR *rfsGen(gen ? gen->rfsGen() : nullptr);
            if (rfsGen) {
                bgMgr.waitForGenBusy(genId); // Assure generator is not running in background.
                rfsGen->SetAlcMode(static_cast<RFS::GENERATOR::ALC_MODE>(alcTbl[genId]));
            }
        }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_OVERLAY_CONTROL::Write
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_OVERLAY_CONTROL::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    using namespace LTXC;
    // debug
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG("UTL_REDDRAGON_PR_OVERLAY_CONTROL::Write()");
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

    // get reference to struct
    UTL_RF_OVERLAY_CONTROL_STRUCT& overlayStruct = (UTL_RF_OVERLAY_CONTROL_STRUCT&)value;

    if (overlayStruct.Task == UTL_RF_OVERLAY_LO_PASS_THRU_TASK) {
        // turn on SBC Clock
        RFSystem::BrickClockContext activateSBC(hwc, *REDDRAGONHW);
        Cosmos::BitMask brickMask;
        utl_IPinMLIter i_pin;
        for (i_pin = pins.Begin(); !i_pin.End(); i_pin++) {
            // pin info
            RF_PORT port     = (RF_PORT)(*i_pin).GetBoardChannel();
            RF_BRICK brick = REDDRAGON_BRICK_PORT(port);
            if (overlayStruct.TaskFlag && !brickMask[brick]) { // Only write once for each brick
                REDDRAGONHW->GetMuxModule(brick, RF_MODULE_3)->setInput(hwc, RF_MUX_HMM, 31.75); //Connects J5 to J6 and DSAs to max atten
            }
            brickMask += brick;
        }
        // turn off SBC Clock
        // when activateSBC is disposed, the clock is disabled.
    } else if (overlayStruct.Task == UTL_RF_OVERLAY_CAL_CHECK_TASK) {
        // figure out if we have up to date cal for each pin passed in
        utl_IPinMLIter iPin;
        int mySlot(-1);
        bool slotIsValid(false);
        utl_IRWBoolM1DIter iValue(overlayStruct.CalIsValid, iPin);
        for (iPin = pins.Begin(); !iPin.End(); ++iPin) {
            if (iPin->GetBoardSlot() != mySlot) {
                mySlot = iPin->GetBoardSlot();
                Core::InstrCal *myCal(Core::InstrCal::findCalTable(mySlot));
                slotIsValid = (myCal != 0) ? myCal->isValid() : false;
            }
            *(iValue) &= slotIsValid;
        }
    }      
}

void UTL_REDDRAGON_PR_DIGITIZER_LO_FREQUENCY::Write(const utl_IPinML& pins, const FloatM1D& value)
{
    
    for (auto i_pin = pins.Begin(); !i_pin.End(); ++i_pin)
	{
		int instance = (*i_pin).GetInstance();
		
		if(!REDDRAGONDownConversion->GetCache(instance)){
            UTL_ReportWarning("Warning: SetDigitizerLOFrequency will do nothing because DDC is not already enabled.");
            return;
         }
    }
    
    // get associated hsb pins
    PinML digPins = REDDRAGONSM->GetDIGPins();
    auto num_pins = digPins.GetNumPins();
    FloatM1D IF(num_pins, 0.0);

    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_DOWNCONVERSION, digPins, UTL_DSP_DOWNCONVERSION_STRUCT(UTL_DSP_DOWNCONVERSION_TUNE_NCO_TASK, value, IF));
    REDDRAGONDigLOFrequency->SetCache(pins, value);
    REDDRAGONCarrier->SetCache(pins, value);
	REDDRAGONDigIFFrequency->SetCache(pins, IF);
}

void UTL_REDDRAGON_PR_WIDEBAND_IQ_MODE_WRITE::Write(const BoolS& mode)
{
    unsigned numgens(REDDRAGONHW->getMaxGeneratorId()+1);
    //Set wideband IQ mode for internal generators (Max # REDDRAGON_SOURCE_GENERATORS = 4)
    for (RF_GENERATOR generator = RF_GENERATOR_1; generator <= numgens; ++generator) 
    {
        RFGenWrapper *gWrap(REDDRAGONHW->GetGenerator(generator));
        if (!gWrap)
            continue;
        gWrap->rfsGen()->SetIQWidebandMode(mode);
    }
    REDDRAGONWriteWidebandIQMode->SetCache(mode);
}

void UTL_REDDRAGON_PR_WAIT::Write (const UTL_GENERIC_STRUCT& value)
{
    UTL_RF_PR_WAIT_STRUCT& st = (UTL_RF_PR_WAIT_STRUCT&)value;

    switch(st.Task)
    {
        case(UTL_RF_WAIT_FOR_THREADS):
        {
            BackGroundMgr &bgMgr(BackGroundMgr::get());
            bgMgr.waitForBusy(); // wait for background task primary execution (does not include settling).
            break;
        }
        default:
            break;
    }
}
