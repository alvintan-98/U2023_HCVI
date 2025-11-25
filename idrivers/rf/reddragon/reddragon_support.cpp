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
// reddragon_support.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "dev/UTL_ModelSupport.h"
#include "include/dev/UTLRFConnectionMap.h"
// /vobs/idrivers
#include "reddragon.h"
#include "reddragon_driver.h"
#include "reddragon_properties.h"
#include "reddragon_background.h"
#include "support_lib/rf/rf_properties.h"
#include "support_lib/rf/rfLicenseSupport.h"
#include "support_lib/rf_config/RFConfigManager.h"
#include <map>
#include <tuple>
#include <vector>
// /vobs/ltx_sys
#include "fftw/mathConstants.h"
#include "support_lib/reddragon_support/idriver/RedDragonSupport.h"

#include "stgcore/licensing/server/InstanceContext.h"


//#define RD_DEBUG_TIME

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// NAMESPACES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
using namespace LTXC;
using namespace REDDRAGON;

namespace {
    // REDDRAGON number of licenses acquired
    bool license_SWEPTS(false);

    RFS::LicenseSupport HBC4("HBC4");
    RFS::LicenseSupport SWEPTS("SWEPTS");

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// SUPPORT METHODS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_CONVERTER_RATE::MaxConverterRate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double UTL_REDDRAGON_PR_CONVERTER_RATE::MaxConverterRate() const
{
  double mini, maxi;
  GetConstraints(mini, maxi);
  return maxi;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_CONVERTER_RATE::MinConverterRate
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double UTL_REDDRAGON_PR_CONVERTER_RATE::MinConverterRate() const
{
  double mini, maxi;
  GetConstraints(mini, maxi);
  return mini;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_MEASURE_START::StartScalar
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_MEASURE_START::StartScalar(utl_IPinML const &pins)
{
  // trace
  if (REDDRAGONDebugActive)
    REDDRAGON_DEBUG(RF_DEBUG_INFO, "StartScalar()\n");

  BackGroundMgr &bgMgr(BackGroundMgr::get());
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());

  // look for mixed averaging modes
  unsigned short const num_pins = pins.GetNumPins();
  bool all_utp = true, all_pwr = true;
  bool utp[num_pins];
  unsigned long averages[num_pins];
  unsigned long max_pwr_averages = 0;
  for (utl_IPinMLIter i_pin = pins.Begin(NO_SITES); !i_pin.End(); i_pin++)
  {
    // get average modes and averages
    int instance = (*i_pin).GetInstance();
    int pin_index = (*i_pin).GetPinIndex();
    averages[pin_index] = REDDRAGONAverages->GetCache(instance);
    utp[pin_index] = (REDDRAGONAverageMode->GetCache(instance) == RF_AVERAGE_UTP || averages[pin_index] == 1);
    if (utp[pin_index])
      all_pwr = false;
    else
      all_utp = false;
    if (!utp[pin_index] && averages[pin_index] > max_pwr_averages)
      max_pwr_averages = averages[pin_index];
  }
  if (REDDRAGONDebugActive)
    REDDRAGON_DEBUG(RF_DEBUG_INFO, "  UTP AVERAGE=%s\n    POWER AVERAGE=%s  MAX AVERAGES=%d\n", all_utp ? "YES" : "NO", all_pwr ? "YES" : "NO", max_pwr_averages);

  // if utp averaging on some pins (or no averaging)
  PinML dig_pins = REDDRAGONSM->GetDIGPins();
  unsigned short const num_dig_pins = dig_pins.GetNumPins();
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
  BoolM1D enable_fir(num_dig_pins, false);
  utl_IPinMLIter i_pin;
  utl_IRWBoolM1DIter i_enable_fir(enable_fir, i_pin);
  for (i_pin = pins.Begin(); !i_pin.End(); i_pin++)
  {
    int instance = (*i_pin).GetInstance();
    *i_enable_fir = REDDRAGONFIRFilterEnabled->GetCache(instance);
    
    //set 'copy' Property to value that was when measured, so if user changes external version before read, we still remember measurement was done with FIR on
    REDDRAGONFIRFilterEnabledCopy->SetCache(instance, *i_enable_fir);
  }
  
  REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_FIR_FILTER, dig_pins, enable_fir);
  if (REDDRAGONDebugActive)
    REDDRAGON_DEBUG(RF_DEBUG_INFO, "  FIR FILTER: %s\n", enable_fir.AnyEqual(true) ? "ENABLED" : "DISABLED");

  // wait for hardware to be ready
  bgMgr.waitForBusy();          // Wait for any background activity.
  bgMgr.checkTaskProgress(hwc); // accumulate background settling delays to our thread.
  if (REDDRAGONDM->GetAnonymousSystemDelays())
      hwc.usDelay().wait();   // Wait for remaing settle delay.
  else hwc.usDelay().clear(); // RF User knows best (**NOT**) but need to maintain existing functionality according to marketing / James.

  // if utp averaging (or no averaging)
  if (!all_pwr)
    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_START, dig_pins, 1);

  // if power averaging
  if (!all_utp)
  {
    // get # of pins
    unsigned short const pwr_num_pins = pwr_dig_pins.GetNumPins();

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
      REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_START, pwr_dig_pins, 1);

      // wait for capture to finish
      BoolM1D timeout(pwr_num_pins);
      REDDRAGONDSPPM->GetProperty(UTL_DSP_PR_WAIT, pwr_dig_pins, timeout);
      if (timeout.AnyEqual(true))
      {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Capture not started or not done yet", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
        return;
      }

      // get internal version of dig pins
      //utl_IPinML i_dig_pins = UTL_GetInternalPinML(dig_pins);

      // average all pins
      for (utl_IPinMLIter i_pin = pins.Begin(NO_SITES); !i_pin.End(); ++i_pin)
      {
        // get pin info
        int instance = (*i_pin).GetInstance();
        int pin_index = (*i_pin).GetPinIndex();

        // get info for each pin (only once)
        if (average == 0)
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
          bcomplex[pin_index] = REDDRAGONDownConversion->GetCache(instance);
          samples[pin_index] = REDDRAGONSamples->GetCache(instance);

          // calculate actual capture offset and td_size
          td_size[pin_index] = samples[pin_index] * (bcomplex[pin_index] ? 2 : 1);
          fd_size[pin_index] = td_size[pin_index] / 2 + (bcomplex[pin_index] ? 0 : 1);

          // get undersampling factor
          modulo[pin_index] = RFS::MATH::ResequencingModulo(sample_rate[pin_index], REDDRAGONConverterRate->MaxConverterRate(), samples[pin_index], bcomplex[pin_index]);

          // resize internal fft storage and clear it for summing
          REDDRAGONFrequencyDomainRead->m_fd_data_m1d[pin_index].Resize(fd_size[pin_index]);
          REDDRAGONFrequencyDomainRead->m_fd_data_m1d[pin_index] = 0.0;

          // debug
          if (REDDRAGONDebugActive)
            REDDRAGON_DEBUG(RF_DEBUG_INFO, "  INDEX=%d WAVE=%s RATE=%f COMPLEX=%d SAMPLES=%ld SIZE=%ld MODULO=%d\n", pin_index, (const char*)wave, sample_rate[pin_index],
                        bcomplex[pin_index], samples[pin_index], td_size[pin_index], modulo[pin_index]);
        }

        // read data from digitizer
        m_td_data.Resize(1, td_size[pin_index]);
        REDDRAGONTimeDomainRead->ReadRaw(dig_pins[pin_index], waveform[pin_index], 0, td_size[pin_index], m_td_data);

        // resequence data if undersampling
        if (modulo[pin_index] > 1)
        {
          FloatM1D m1d = m_td_data[0];
          RFS::MATH::ResequenceData(modulo[pin_index], td_size[pin_index], m1d);
          m_td_data.SetValue(0, m1d);
        }

        // apply hann window if asynchronous
        if (REDDRAGONSyncMode->GetCache() == RF_SYNC_MODE_ASYNCHRONOUS)
        {
          FloatM1D m1d = m_td_data[0];
          RFS::MATH::ApplyHannWindow(td_size[pin_index], bcomplex[pin_index], m1d);
          m_td_data.SetValue(0, m1d);
        }

        // perform fft and sum it (into internal storage)
        REDDRAGONFrequencyDomainRead->m_fd_data_m1d[pin_index] += RFS::MATH::FFT(true, bcomplex[pin_index], m_td_data[0]);
      }
    }

    // average all pins
    for (unsigned short pin_index = 0; pin_index < num_pins; ++pin_index)
    {
      REDDRAGONFrequencyDomainRead->m_fd_data_m1d[pin_index] /= FloatM(averages[pin_index]);
      if (REDDRAGONDebugActive)
        RFS::MATH::ArrayDump("FD:PWR", REDDRAGONFrequencyDomainRead->m_fd_data_m1d[pin_index]);
    }
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_MEASURE_START::StartNoise
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_MEASURE_START::StartNoise(utl_IPinML const& pins, bool termination)
{
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "StartNoise()\n");
    BackGroundMgr &bgMgr(BackGroundMgr::get());
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    PinML dig_pins = REDDRAGONSM->GetDIGPins();
    int const numDigPins = dig_pins.GetNumPins();
    utl_IPinML src_pins = UTL_GetInternalPinML(REDDRAGONNoiseMeasureSetup->m_pins);
    int const numSrcPins = src_pins.GetNumPins();

    for (RF_NOISE_SOURCE noise = (termination ? RF_NOISE_OFF : RF_NOISE_ON); noise <= RF_NOISE_OFF; ++noise)
    {
        //Set noise source. only if YFactorMethod
        if(termination != true)        
           REDDRAGONNoiseSource->Write(src_pins, RFNoiseSourceM1D(numSrcPins, noise));

        if (REDDRAGONDebugActive)  REDDRAGONHW->Dump();
        //Start
        bgMgr.waitForBusy();          // Wait for any background activity.
        bgMgr.checkTaskProgress(hwc); // accumulate background settling delays to our thread.
        if (REDDRAGONDM->GetAnonymousSystemDelays())
            hwc.usDelay().wait();   // Wait for remaing settle delay.
        else hwc.usDelay().clear(); // RF User knows best (**NOT**) but need to maintain existing functionality according to marketing / James.

        REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_START, dig_pins, 1);
        // wait for capture to finish or timeout
        BoolM1D timeout(numDigPins);
        REDDRAGONDSPPM->GetProperty(UTL_DSP_PR_WAIT, dig_pins, timeout);
        if (timeout.AnyEqual(true))
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Capture not started or not done yet", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
            return;
        }

        //Save the data to a file

        if (REDDRAGONDebugActive)
        {
            // Get values for the first pin
            int instance_first = pins.Begin()->GetInstance();
            unsigned long samples_first = REDDRAGONSamples->GetCache(instance_first);
            UTL_DSP_WAVEFORM* waveform = NULL;
            StringS wave = "__REDDRAGON_" + dig_pins[0].GetName();
            if (!waveform) 
            {
                // get waveform
                waveform = dynamic_cast<UTL_DSP_WAVEFORM*>(REDDRAGONWM->FindWaveform(wave));
                if (!waveform) 
                {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Waveform not found", UTL_VOID, NO_SITES, "Wave", wave, __FILE__, __LINE__);
                    return;
                } 
            }
			
            bool ddc_first = REDDRAGONDownConversion->GetCache(instance_first);
            unsigned long loops_first  = REDDRAGONLoops->GetCache(instance_first);
            if (REDDRAGONDebugActive)
                REDDRAGON_DEBUG(RF_DEBUG_INFO, "INDEX=%d WAVE=%s COMPLEX=%d SAMPLES=%ld\n", 0, (const char*)wave, ddc_first, samples_first);

            //read data from digitizer
            unsigned long rawSize = samples_first * (ddc_first ? 2 : 1) * loops_first;
            FloatM2D timeDomain(1, rawSize);
            REDDRAGONTimeDomainRead->ReadRaw(dig_pins[0] ,waveform, 0, rawSize, timeDomain, -1, UTL_VOID);

            FloatM1D fft = RFS::MATH::FFT(true, ddc_first,timeDomain[0]);
            //std::cout<<"StartNoise. Samples Size: " <<  samples_first << "\tStartNoise.TimeDomain Size: " <<  timeDomain[0].GetSize()    <<"\tFFT Size " << fft.GetSize()  <<std::endl;

            FloatM noiseMeasurement = MATH.Sum(fft); 
            // std::cout<<"StartNoise. Time Domain. Noise Power from Sum FFT: "  << noiseMeasurement[SITE_1]  <<std::endl;

            noiseMeasurement = noiseMeasurement * 10;
            //std::cout<<"StartNoise. Time Domain. Noise Power.mWatts: "  << noiseMeasurement[SITE_1]  <<std::endl;

           //Save the data
           string name;
           if  (noise == RF_NOISE_OFF) 
               name = "/tmp/ColdNoiseTD.txt";
           else 
               name = "/tmp/HotNoiseTD.txt";

           FILE* tdData = fopen(name.c_str(), "w");
           for (int i = 0; i < timeDomain.GetSize(); ++i)
           {
                fprintf(tdData, "%e\n", timeDomain[SITE_1][0][i]);
                //std::cout<< timeDomain[SITE_1][0][i] <<std::endl;
           }
           fclose(tdData);
        }//Save the data to a file

        FloatM1D  powerSim(numDigPins), noiseM1D(numDigPins);
        REDDRAGONDSPPM->ReadProperty(UTL_DSP_PR_ENVELOPE_POWER, dig_pins, noiseM1D, powerSim);        
        if (REDDRAGONDebugActive) std::cout<<"StartNoise. ReadEnvelope : " << noiseM1D[SITE_1][0]   << std::endl;
        noiseM1D= noiseM1D * 10.0;     //convert to mWatts
        if (REDDRAGONDebugActive) 
           std::cout<<"StartNoise. Envelope mW: " << noiseM1D[SITE_1][0]   << std::endl;

        for (utl_IPinMLIter i_pin = pins.Begin(); !i_pin.End(); i_pin++)
        {
            int instance = (*i_pin).GetInstance();
            int pin_index = (*i_pin).GetPinIndex();
            SITE site = (*i_pin).GetSite();

            if  (noise == RF_NOISE_OFF) 
            {
                REDDRAGONNoisePowerCold->SetCache(instance, noiseM1D[site][pin_index]);  
                if (REDDRAGONDebugActive) 
                   std::cout<<"MeasureStart. ReadEnvelopePower. Noise power Cold: "<< noiseM1D[site][pin_index] << std::endl;
            }
            else 
            {
                REDDRAGONNoisePowerHot->SetCache(instance, noiseM1D[site][pin_index]);
                if (REDDRAGONDebugActive) 
                   std::cout<<"MeasureStart. ReadEnvelopePower. Noise power Hot: "<< noiseM1D[site][pin_index] << std::endl;
            } 
         }//for Pin
   }//For Noise Source On/Off
}//StartNoise

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_MEASURE_START::StartVector1Port
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_MEASURE_START::StartVector1Port(utl_IPinML const &pins)
{
    // debug
    if (REDDRAGONDebugActive)
        REDDRAGON_DEBUG(RF_DEBUG_INFO, "StartVector1Port()\n");
    
    BackGroundMgr &bgMgr(BackGroundMgr::get());
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    
    // enable clocks until the end and disable system delays    
    RFSystem::BrickClockContext activateSBC(hwc, *REDDRAGONHW);
    
    //get number of frequencies
    unsigned long frequencies = PRS->VectorMeasureReadData()->_frequencies.GetSize();
    
    // get setup data
    unsigned long numRatioLoops = REDDRAGONVector1PortMeasureSetup->m_ratio_averages;
    
    // save ports and generators
    unsigned int max_ports = REDDRAGON_PORTS;
    unsigned int num_pins = pins.GetNumPins();
    int instance[max_ports];
    RF_PORT port[max_ports];
    FloatM1D src_level = REDDRAGONVector1PortMeasureSetup->m_level;
    RF_PATH_MODE pathMode[max_ports];
    unsigned int num_ports = 0;
    utl_IPinMLIter i_pin;
    
    for (i_pin = pins.Begin(); !i_pin.End(); ++i_pin, ++num_ports)
    {
        instance[num_ports] = (*i_pin).GetInstance();
        port[num_ports] = (RF_PORT)(*i_pin).GetBoardChannel();
        //src_level[num_ports] = REDDRAGONVector1PortMeasureSetup->m_level;
        pathMode[num_ports] = REDDRAGONPathMode->GetCache(instance[num_ports]);
    }

    // Setup for capture
    PinML dig_pins = REDDRAGONSM->GetDIGPins();
    unsigned const numDigPins(dig_pins.GetNumPins());
    double captureTimePerTrigger(REDDRAGONVector1PortMeasureSetup->m_capture_wait);
    unsigned numTriggersExp(frequencies*numRatioLoops*2); // 2 couplers
    unsigned numTriggersSent(0);
    UTL_DSP_CAPTURE_STATUS_STRUCT captureStatus(UTL_DSP_CAPTURE_STATUS_LOOP_COMPLETE_TASK, numTriggersSent, numTriggersExp, captureTimePerTrigger);
    captureStatus.Status.Resize(numDigPins, true);

    // arm digitizer
    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_START, dig_pins, 1);
    
    PinML temp;
    temp = REDDRAGONSM->GetPins(RF_SETUP_MEASURE, 0);
    
    for (unsigned int cur_freq = 0; cur_freq < frequencies; ++cur_freq)
    {
        double frequency = PRS->VectorMeasureReadData()->_frequencies[cur_freq];
                        
        for(unsigned int cur_port = 0; cur_port < num_ports; ++cur_port)
        {
            REDDRAGONPathMode->SetCache(instance[cur_port], RF_PATH_NORMAL);
        }
        
        REDDRAGONSourceSetup->Write(pins, UTL_RF_SOURCE_STRUCT(UTL_RF_SOURCE_PATH_TASK,
                                                              src_level,
                                                              FloatM1D(num_pins, frequency),
                                                              UTL_VOID,
                                                              UTL_VOID,
                                                              RF_PERFORMANCE_HIGH_LINEARITY,
                                                              RF_SRC_PATH_1));
        
        for(unsigned int cur_port = 0; cur_port < num_ports; ++cur_port)
        {
            REDDRAGONPathMode->SetCache(instance[cur_port], pathMode[cur_port]);
        }

        REDDRAGONUserMeasureSetup->Write(pins, UTL_RF_USER_MEASURE_STRUCT
                (
                    UTL_RF_VECTOR_1PORT_MEASURE_SETUP_TASK, 
                    RF_INCIDENT, 
                    src_level, 
                    FloatM1D(num_pins, frequency), 
                    UnsignedM1D(num_pins, 1),
                    REDDRAGONVector1PortMeasureSetup->m_if_frequency, 
                    REDDRAGONVector1PortMeasureSetup->pm_filter_type,//RF_FILTER_LOW_PASS, 
                    FloatM1D(num_pins, REDDRAGONVector1PortMeasureSetup->pm_filter_frequency), 
                    FloatM1D(num_pins, REDDRAGONVector1PortMeasureSetup->diplexer_frequency), 
                    UTL_VOID, 
                    RF_PERFORMANCE_HIGH_LINEARITY, 
                    RF_SYNC_MODE_SYNCHRONOUS, 
                    RF_IF_PATH_AUTO, 
                    RF_RCV_PATH_UNKNOWN, 
                    false
                    //false
                )
            );    
        bgMgr.waitForBusy();          // Wait for any background activity.
        bgMgr.checkTaskProgress(hwc); // Accumulate remaining settling delays to our thread.
        hwc.usDelay().wait();         // Wait for remaing settle delay.

        for (unsigned int loopIdx = 0; loopIdx < numRatioLoops; ++loopIdx)
        {
            // loop for incident and reflected measurements
            for (unsigned int coupler = 0; coupler < 2; ++coupler)
            {
                // change coupler on each port before triggering the digitizer
                for (unsigned int cur_port = 0; cur_port < num_ports; ++cur_port) {
                    REDDRAGON_PORT_MODULE *getPortMod = REDDRAGONHW->GetPortModule(port[cur_port]);
                    if (getPortMod)
                        getPortMod->setPortVectorSwitch(hwc, REDDRAGON_PORT_MOD_PORT(port[cur_port]), coupler == 0);
                }
                if (!activateSBC.toggleClkOff(hwc))
                    std::cout<<" Warning:**** RedDragon::2PortVectorMeasure cannot turn SBC clock off, not soul owner, expect noise"<<std::endl;
                 // wait for hardware to be ready, trigger capture and wait for completion                
                hwc.usDelay().wait();                
                REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_GENERATE_TRIGGERS, dig_pins, 1);

                // Wait for capture to complete or timeout
                ++numTriggersSent;
                captureStatus.NumTriggersSent = numTriggersSent;
                REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_CAPTURE_STATUS, dig_pins, captureStatus);
                if(captureStatus.Status.AnyEqual(false)) {
                  std::ostringstream stm;
                  stm << "Capture not started or not done yet for trigger number " << numTriggersSent;
                  UTL_ReportError(UTL_ERR_INVALID_PARAMETER, stm.str().c_str(), UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
                  return;
                }
                
#if 0           
                //use this to make sure measurements match autocal loadboard power sensor
                for(int i = 0; i < temp.GetNumPins(); ++i)
                {
                    RF.ConnectAutoCalLoadBoard(temp[i], RF_AUTOCAL_POWER_SENSOR);  
                //RFAutoCalConnectModeM1D mode = RF.GetAutoCalLoadBoardConnectionMode(temp);     
                //RF.ConnectAutoCalLoadBoard(temp, RF_AUTOCAL_POWER_SENSOR);
                FloatM data;
                    
                    RF.MeasureAutoCalLoadBoardPower(temp[i], /*(FloatM)src_level[0]*/ -4.0, (FloatM)frequency, data, UTL_VOID);
                    FloatM diff = MATH.Abs(src_level[i] - data);
                FloatM coupleDiff = 0.0;
                
                    if(diff > 1.0)
                {
                        std::cout << "freq: " << frequency << ", coupler: " << (coupler? "reflect" : "incident") << ", Expected source: " << src_level[i] << ", actual: " << data << ", diff: " << diff << ", pin: " << temp[i] << std::endl;
                        //std::cout << "pin: " << temp[i] << ", frequency: " << frequency << ", standard: " << calStdString << ", coupler: " << (coupler? "reflect" : "incident") << std::endl;                
                }
                if(!coupler)
                {
                    incident = data;
                }
                else
                {
                    coupleDiff = MATH.Abs(incident - data);
                        //std::cout << "difference between autocal power after coupler switch: " << coupleDiff << std::endl << std::endl;
                }
                }
                //RF.ConnectAutoCalLoadBoard(temp, mode[0][SITE_1]);
#endif                
                activateSBC.toggleClkOn(hwc);
                
                // hardware dump
                if (REDDRAGONDebugActive && loopIdx == 0 && cur_freq == 0)
                {
                    REDDRAGON_DEBUG(RF_DEBUG_DUMP, "------------------------------------------------------- %s\n    ", coupler == 0 ? "INCIDENT" : "REFLECTED");
                    REDDRAGONHW->Dump();
                    REDDRAGON_DEBUG(RF_DEBUG_DUMP, "-------------------------------------------------------\n");
                }
            }
        } // for int loopIdx
    } // for cur_freq

    /*BoolM1D overrange(frequencies*num_pins);
                
    RF.ReadDigitizerOverrangeFlag(temp, overrange, UTL_VOID);
    
    if (overrange.AnyEqual(true))
    {
        int overRangeCount = 0;
        std::cout << "if any equal size: " << overrange.GetSize() << std::endl;
        for(int i=0; i < overrange.GetSize(); ++i)
        {           
            if (overrange[i] == true )
                ++overRangeCount;
        }
        std::cout << "OVERRANGE: ReadDigitizerOverrangeFlag returned TRUE, OverRangeCount : " << overRangeCount << ", " << overrange << ", MsrRng: " << src_level[0] << std::endl;
    }*/
    
    // disconnect trigger
    //TODO: this could be in the wrong place; we wont be able to perform another measure capture without setting up for vector measure again with this here
    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, dig_pins, UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_DISCONNECT_TASK, DSP_TRIGGER_START, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));
    
    if(REDDRAGONHW->IsDigWDSP())
    {
        //disconnect dsp pins
        REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_CONNECT, dig_pins, 
        UTL_DSP_CONNECT_STRUCT(UTL_DSP_DISCONNECT_TASK, DSPConnectPathM1D(numDigPins, DSP_TO_COAX1), UTL_VOID, UTL_VOID));
    }
    // enable quiet mode
    // when activateSBC is disposed, the clock is disabled.
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_MEASURE_START::StartVector2Port
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_MEASURE_START::StartVector2Port(utl_IPinML const &pins1)
{
    // debug
    if (REDDRAGONDebugActive)
        REDDRAGON_DEBUG(RF_DEBUG_INFO, "StartVector2Port()\n");

    BackGroundMgr &bgMgr(BackGroundMgr::get());
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    //BackGroundMgr::DisableBackgrounding lock("Vector2PortMeasure"); // With vector measure there is nothing to background against.

    // enable clocks until the end and disable system delays
    RFSystem::BrickClockContext activateSBC(hwc, *REDDRAGONHW);
    
    // get number of pins and frequencies
    int num_pins = pins1.GetNumPins();
    int frequencies = PRS->VectorMeasureReadData()->_frequencies.GetSize();
    
    // get setup data
    FloatM1D level = REDDRAGONVector2PortMeasureSetup->m_level; 
    FloatM1D level_gain = level + REDDRAGONVector2PortMeasureSetup->m_dut_gain;
    
    //This is the ranging plan for ports.  DUT Gain only applies to second (revPort)
    //The ranging is fixed, it can not change during a fwd/ rev measurement.
    FloatM1D fwdPortLevel = level;
    FloatM1D revPortLevel = level;
    if (level_gain > level)
        revPortLevel = level_gain;
            
    FloatM1D if_frequency = REDDRAGONVector2PortMeasureSetup->m_if_frequency;
    int numRatioLoops = REDDRAGONVector2PortMeasureSetup->m_ratio_averages;
    
    // loop pins and save ports in list
    PinML pins[2];
    pins[0] = REDDRAGONSM->GetPins(RF_SETUP_MEASURE, 0);
    pins[1] = REDDRAGONSM->GetPins(RF_SETUP_MEASURE, 1);
    utl_IPinML ipins[2];
    ipins[0] = UTL_GetInternalPinML(pins[0]); //pins1;
    ipins[1] = UTL_GetInternalPinML(pins[1]);
    
    ipins[0].SetFilter(utl_HWAttr(REDDRAGON_DRIVER::GetRDDriver()->HWTypeREDDRAGON));
    ipins[1].SetFilter(utl_HWAttr(REDDRAGON_DRIVER::GetRDDriver()->HWTypeREDDRAGON));
    
    //TODO: 2nd index shouldn't be hard coded, should be total num_pairs
    int instances[2][4];
    RF_PATH_MODE pathModes[2][4];
    
    RF_PORT port[2][4];
    //double src_level[2];
    int num_pairs;
    utl_IPinMLIter i_pin[2];
    utl_IPinMLIter pin1;
    utl_IRFloatM1DIter i_level(REDDRAGONVector2PortMeasureSetup->m_level, i_pin[0]);

    for (num_pairs = 0, i_pin[0] = ipins[0].Begin(), i_pin[1] = ipins[1].Begin(), pin1 = pins1.Begin(); !i_pin[0].End(); i_pin[0]++, i_pin[1]++, num_pairs++, ++pin1)
    {   
        port[0][num_pairs] = (RF_PORT)(*i_pin[0]).GetBoardChannel();
        port[1][num_pairs] = (RF_PORT)(*i_pin[1]).GetBoardChannel();        
        RF_PORT firstPin = (RF_PORT)(*pin1).GetBoardChannel();
        
        if(firstPin != port[0][num_pairs] || pin1.GetNumPins() != i_pin[0].GetNumPins())
        {
            UTL_ReportError(UTL_ERR_INVALID_PIN, "StartMeasure requires Pins1 from SetMeasure2PortVector as its argument", pins[0], NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
			return;
        }

        instances[0][num_pairs] = (*i_pin[0]).GetInstance();
        instances[1][num_pairs] = (*i_pin[1]).GetInstance();
        pathModes[0][num_pairs] = REDDRAGONPathMode->GetCache(instances[0][num_pairs]);
        pathModes[1][num_pairs] = REDDRAGONPathMode->GetCache(instances[1][num_pairs]);       
        //src_level[num_pairs] = *i_level;
    }
            
    // calculate wait times
    double user_wait = REDDRAGONVector2PortMeasureSetup->m_user_wait;
    
    // Setup for capture
    unsigned const numDigPins(REDDRAGONVector2PortMeasureSetup->m_dig_pins.GetNumPins());
    double captureTimePerTrigger(REDDRAGONVector2PortMeasureSetup->m_capture_wait);
    unsigned numTriggersExp(frequencies*numRatioLoops*2*2); // 2 couplers, 2 directions
    unsigned numTriggersSent(0);
    UTL_DSP_CAPTURE_STATUS_STRUCT captureStatus(UTL_DSP_CAPTURE_STATUS_LOOP_COMPLETE_TASK, numTriggersSent, numTriggersExp, captureTimePerTrigger);
    captureStatus.Status.Resize(numDigPins, true);

    // arm digitizer
    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_START, REDDRAGONVector2PortMeasureSetup->m_dig_pins, 1);
    
    for (int freq = 0; freq < frequencies; freq++)
    {
        double frequency = PRS->VectorMeasureReadData()->_frequencies[freq];
         
        for (int direction = 0; direction < 2; direction++)
        {            
        
            REDDRAGONSM->SelectPin(pins[1 - direction], RF_SETUP_MEASURE, true); 
             
            //make sure source path doesnt lock
            for (int pair = 0; pair < num_pairs; pair++)
            {
                REDDRAGONPathMode->SetCache(instances[direction][pair], RF_PATH_NORMAL);
            }

            //make sure transmit port is completely shut off
            REDDRAGONSourceSetup->Write(ipins[1-direction], UTL_RF_SOURCE_STRUCT
                (
                    UTL_RF_SOURCE_PATH_TASK, 
                    FloatM1D(num_pins, -115), 
                    FloatM1D(num_pins, frequency), 
                    UTL_VOID, 
                    UTL_VOID, 
                    RF_PERFORMANCE_HIGH_LINEARITY,
                    RF_SRC_PATH_1
                )
            );
            for (int pair = 0; pair < num_pairs; pair++)
            {
                REDDRAGONPathMode->SetCache(instances[direction][pair], pathModes[direction][pair]);
            }
            bgMgr.waitForBusy(); // Wait for shutoff tasks (not settle delay) prior to moving forward.

            //terminate source mux/inputs for transmit port          
            REDDRAGONTermination->Write(ipins[1 - direction], 0);            
            
            for(int pair = 0; pair < num_pairs; ++pair)
            {              
                //Shut off the input dsa/PA's on the transmission port
                REDDRAGON_PORT_MODULE* getPortMod = REDDRAGONHW->GetPortModule(port[1-direction][pair]);
                if (getPortMod)                                           
                    getPortMod->isolateSrcIn(hwc);
                
                //terminate output src mux
                RF_BRICK brick = REDDRAGON_BRICK_PORT(port[1-direction][pair]);
                RF_GENERATOR generator = REDDRAGONSM->GetGenerator(port[1-direction][pair], RF_TONE_1);
                RF_MODULE mux = (brick == REDDRAGON_BRICK_GEN(generator) ? REDDRAGON_MUX_GEN(generator) : REDDRAGON_OTHER_MUX(REDDRAGON_MUX_GEN(generator)));
                REDDRAGON_MUX_MODULE* mux_ptr = REDDRAGONHW->GetMuxModule(brick, mux);
                if (mux_ptr)
                    mux_ptr->resetPort(hwc, (RF_PORT)REDDRAGON_PORT_MOD(port[1-direction][pair]));
            }
            
            //for the cal and verify when we lock the path with the RFDIAG API, user measure setup will ignore the mode argument (incident/reflect)
            //so for the transmitted port we need to manually grab the reflected path based on which path we're locked on. 
            RF_RCV_PATH path;
            RF_RCV_PATH lockpath = REDDRAGONReceivePath->GetCache(instances[1-direction][0]);
            bool locked = pathModes[1-direction][0] == RF_PATH_LOCKED;
            
            if(locked && lockpath == RF_RCV_PATH_6)// && getpath == path 6)
                path = RF_RCV_PATH_8;
            else if(locked && lockpath == RF_RCV_PATH_7)
                path = RF_RCV_PATH_9;
            else
                path = RF_RCV_PATH_UNKNOWN;
            
            //only add the dut gain to port 2 when we are transmitting to it
            FloatM1D msr_lvl = direction ? fwdPortLevel : revPortLevel;
                           
            //transmitted port
            REDDRAGONUserMeasureSetup->Write(ipins[1 - direction], UTL_RF_USER_MEASURE_STRUCT
                (
                    UTL_RF_VECTOR_2PORT_MEASURE_SETUP_TASK, 
                    RF_REFLECTED, 
                    msr_lvl, 
                    FloatM1D(num_pins, frequency),//frequency, 
                    UnsignedM1D(num_pins, 1), 
                    if_frequency,
                    REDDRAGONVector2PortMeasureSetup->pm_filter_type,//RF_FILTER_LOW_PASS, 
                    FloatM1D(num_pins, REDDRAGONVector2PortMeasureSetup->pm_filter_frequency), 
                    FloatM1D(num_pins, REDDRAGONVector2PortMeasureSetup->diplexer_frequency), 
                    UTL_VOID, 
                    RF_PERFORMANCE_HIGH_LINEARITY,
                    RF_SYNC_MODE_SYNCHRONOUS, 
                    RF_IF_PATH_AUTO,
                    path, 
                    false
                    //false
                )
            );

            //make sure portmodule is terminated
            for(int pair = 0; pair < num_pairs; ++pair) {
                REDDRAGON_PORT_MODULE* getPortMod = REDDRAGONHW->GetPortModule(port[1-direction][pair]);
                if (getPortMod)
                    getPortMod->setPortVectorTerm(hwc, REDDRAGON_PORT_MOD_PORT(port[1-direction][pair]), /*vecDSA*/0);
            }
            
            REDDRAGONSM->SelectPin(pins[direction], RF_SETUP_MEASURE, true);
            REDDRAGONTermination->Write(ipins[direction], 0);
            
            //make sure source path doesnt lock
            for (int pair = 0; pair < num_pairs; pair++)
            {
                REDDRAGONPathMode->SetCache(instances[direction][pair], RF_PATH_NORMAL);
            }

            //incident port
            REDDRAGONSourceSetup->Write(ipins[direction], UTL_RF_SOURCE_STRUCT( UTL_RF_SOURCE_PATH_TASK, 
                    level, 
                    FloatM1D(num_pins, frequency), 
                    UTL_VOID, 
                    UTL_VOID, 
                    RF_PERFORMANCE_HIGH_LINEARITY,
                    RF_SRC_PATH_1));             
            
            for (int pair = 0; pair < num_pairs; pair++)
            {
                REDDRAGONPathMode->SetCache(instances[direction][pair], pathModes[direction][pair]);
            }
            
            //make sure only paths 6 and 7 get cached for the source port, for the case when paths 8 or 9 were cached on a previous measurement.
            lockpath = REDDRAGONReceivePath->GetCache(instances[direction][0]);
            locked = pathModes[direction][0] == RF_PATH_LOCKED;
            
            if(locked && lockpath == RF_RCV_PATH_8)// && getpath == path 6)
                path = RF_RCV_PATH_6;
            else if(locked && lockpath == RF_RCV_PATH_9)
                path = RF_RCV_PATH_7;
            else
                path = RF_RCV_PATH_UNKNOWN;


            //incident port 
            FloatM1D msr_lvl2 = direction ? revPortLevel : fwdPortLevel;                                                  
            REDDRAGONUserMeasureSetup->Write(ipins[direction], UTL_RF_USER_MEASURE_STRUCT
                (
                    UTL_RF_VECTOR_2PORT_MEASURE_SETUP_TASK, 
                    RF_INCIDENT, 
                    msr_lvl2, //level, 
                    FloatM1D(num_pins, frequency), 
                    UnsignedM1D(num_pins, 1), 
                    if_frequency,
                    REDDRAGONVector2PortMeasureSetup->pm_filter_type,//RF_FILTER_LOW_PASS, 
                    FloatM1D(num_pins, REDDRAGONVector2PortMeasureSetup->pm_filter_frequency), 
                    FloatM1D(num_pins, REDDRAGONVector2PortMeasureSetup->diplexer_frequency), 
                    UTL_VOID, 
                    RF_PERFORMANCE_HIGH_LINEARITY,
                    RF_SYNC_MODE_SYNCHRONOUS, 
                    RF_IF_PATH_AUTO, 
                    path, 
                    false,
                    false
                )
            );
            bgMgr.waitForBusy();          // Wait for any background activity.
            bgMgr.checkTaskProgress(hwc); // accumulate background settling delays to our thread.
            hwc.usDelay().wait();         // Wait for remaing settle delay.
                                                                   
            for (int loopIdx = 0; loopIdx < numRatioLoops; ++loopIdx)
            {
                // loop for incident and reflected modes
                for (int coupler = 0; coupler < 2; coupler++)
                {
                    // set coupler
                    for (int pair = 0; pair < num_pairs; pair++)
                    { 
                        REDDRAGON_PORT_MODULE *getPortMod = REDDRAGONHW->GetPortModule(port[direction][pair]);
                        if (getPortMod)                                           
                            getPortMod->setPortVectorSwitch(hwc, REDDRAGON_PORT_MOD_PORT(port[direction][pair]), coupler == 0);
                    }
                    if (!activateSBC.toggleClkOff(hwc))
                        std::cout<<" Warning:**** RedDragon::2PortVectorMeasure cannot turn SBC clock off, not soul owner, expect noise"<<std::endl;
                    //coupler delay, capture, and wait
                    hwc.usDelay().wait(); 
                    //std::cout << "freq: " << frequency << ", port1 " << ipins[direction] << ", port2" << ipins[1-direction] << std::endl;
                    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_GENERATE_TRIGGERS, REDDRAGONVector2PortMeasureSetup->m_dig_pins, 1);

                    // Wait for capture to complete or timeout
                    ++numTriggersSent;
                    captureStatus.NumTriggersSent = numTriggersSent;
                    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_CAPTURE_STATUS, REDDRAGONVector2PortMeasureSetup->m_dig_pins, captureStatus);
                    if(captureStatus.Status.AnyEqual(false)) {
                      std::ostringstream stm;
                      stm << "Capture not started or not done yet for trigger number " << numTriggersSent;
                      UTL_ReportError(UTL_ERR_INVALID_PARAMETER, stm.str().c_str(), UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
                      return;
                    }
#if 0           
                    //use this to make sure measurements match autocal loadboard power sensor
                    for (int pair = 0; pair < num_pairs; pair++)
                    {
                        RF.ConnectAutoCalLoadBoard(pins[direction][pair], RF_AUTOCAL_POWER_SENSOR);  
                        //RFAutoCalConnectModeM1D mode = RF.GetAutoCalLoadBoardConnectionMode(temp);     
                        //RF.ConnectAutoCalLoadBoard(temp, RF_AUTOCAL_POWER_SENSOR);
                        FloatM data;
                        FloatM data1;
                        FloatM lvl = REDDRAGONVector2PortMeasureSetup->m_level[0];
                        FloatM incident;
                        FloatM incident1;
                        RF.MeasureAutoCalLoadBoardPower(pins[direction][pair], /*(FloatM)src_level[0]*/ lvl, (FloatM)frequency, data, UTL_VOID);
                        RF.ConnectAutoCalLoadBoard(pins[1-direction][pair], RF_AUTOCAL_POWER_SENSOR);  
                        RF.MeasureAutoCalLoadBoardPower(pins[1-direction][pair], /*(FloatM)src_level[0]*/ lvl, (FloatM)frequency, data1, UTL_VOID);
                        FloatM diff = MATH.Abs(lvl - data);
                        FloatM diff1 = MATH.Abs(lvl - data1);
                        FloatM coupleDiff = 0.0;
                        FloatM coupleDiff1 = 0.0;
                    
                        if(true || diff > 1.0)
                        {
                            std::cout << "freq: " << frequency << ", coupler: " << (coupler? "reflect" : "incident") << ", Expected source: " << lvl << ", actual: " << data << ", diff: " << diff << ", pin: " << pins[direction][pair] << std::endl;
                            std::cout << "transmit port power: " << data1 << ", diff from src port: " << diff1 << std::endl;     
                                //std::cout << "pin: " << temp[i] << ", frequency: " << frequency << ", standard: " << calStdString << ", coupler: " << (coupler? "reflect" : "incident") << std::endl;                
                        }
                        if(!coupler)
                        {
                            incident = data;
                            incident1 = data1;
                        }
                        else
                        {
                            coupleDiff = MATH.Abs(incident - data);
                            coupleDiff1 = MATH.Abs(incident1 - data1);
                                std::cout << "difference between autocal power after coupler switch: " << coupleDiff << ", transmit: " << coupleDiff1 << std::endl << std::endl;
                        }
                    }
                    //RF.ConnectAutoCalLoadBoard(temp, mode[0][SITE_1]);
#endif   
                    activateSBC.toggleClkOn(hwc);                    

                    // hardware dump
                    if (REDDRAGONDebugActive && loopIdx == 0 && freq == 0)
                    {
                        REDDRAGON_DEBUG(RF_DEBUG_DUMP, "-------------------------------------------------------%s,  %s\n    ", direction==0 ? "FORWARD" : "REVERSE", coupler == 0 ? "INCIDENT" : "REFLECTED");
                        REDDRAGONHW->Dump();
                        REDDRAGON_DEBUG(RF_DEBUG_DUMP, "-------------------------------------------------------\n");
                    }
                }
            } // int loopIdx = 0; loopIdx < numRatioLoops; ++loopIdx
            
            
         
            // terminate incident port
            //REDDRAGONTermination->Write(ipins[direction], 0);
            
            // add user wait if applicable
            if (user_wait > 0.0 && direction == 0) {
                hwc.usDelay().wait(user_wait*1e6); 
            }
                      
        } //for direction
    }// for freq
    
    /*BoolM1D overrange(frequencies*num_pins);                
  
    for(int n = 0; n < 2; ++n)
    {
        RF.ReadDigitizerOverrangeFlag(pins[n], overrange, UTL_VOID);
        if (overrange.AnyEqual(true))
        {
            int overRangeCount = 0;
            for(int i=0; i < overrange.GetSize(); ++i)
            {              
                if (overrange[i] == true )
                    ++overRangeCount;
            }
            std::cout << "OVERRANGE: ReadDigitizerOverrangeFlag returned TRUE, OverRangeCount : " << overRangeCount << ", " << overrange << ", MsrRng: " << level[0] << std::endl;
        }
    }
        */    
    // disconnect trigger
    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, REDDRAGONVector2PortMeasureSetup->m_dig_pins, UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_DISCONNECT_TASK, DSP_TRIGGER_START, UTL_VOID, UTL_VOID,
                                                                                                                                 UTL_VOID, UTL_VOID, UTL_VOID));
   
    if(REDDRAGONHW->IsDigWDSP())
    {
        //disconnect dsp pins
        REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_CONNECT, REDDRAGONVector2PortMeasureSetup->m_dig_pins, 
        UTL_DSP_CONNECT_STRUCT(UTL_DSP_DISCONNECT_TASK, DSPConnectPathM1D(numDigPins, DSP_TO_COAX1), UTL_VOID, UTL_VOID));
    }
    
    // enable quiet mode
    // when activateSBC is disposed, the clock is disabled.
}

namespace {
  double const TRIG_DELAY(25e-6);
  double const CF_SETUP_DELAY(80e-6);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_MEASURE_START::StartSwept1Port
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_MEASURE_START::StartSwept1Port(utl_IPinML const &pins)
{
    // debug
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG("UTL_REDDRAGON_PR_MEASURE_START::StartSwept1Port()");
    RDTimer timer1("StartSwept1Port timing", 0, true); // timer1 starts here
    
    RDTimer timer2("bgMgrHWCgetPinsGetSweptCommonCaptureSetup", 1); // timer2 starts here
    
    BackGroundMgr &bgMgr(BackGroundMgr::get());
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    
    // enable clocks until the end and disable system delays
    RFSystem::BrickClockContext activateSBC(hwc, *REDDRAGONHW);
       
    //Set up the frequency plan based start/stop frequencies and step size
    //The frequency plan will consist of measurements from one or more 
    //contiguous frequency bands.
    // Since this was already done in the setup, we just retrieve it here.
    FloatS startFreq = REDDRAGONSwept1PortMeasureSetup->m_startFreq;
    FloatS stopFreq  = REDDRAGONSwept1PortMeasureSetup->m_stopFreq;
    FloatS freqStep  = REDDRAGONSwept1PortMeasureSetup->m_freqStep;
  
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Size of Frequency Set: %d\n", REDDRAGONSwept1PortMeasureSetup->m_measureFreqSet.size());

    // save ports and generators
    unsigned int max_ports = REDDRAGON_PORTS;
    unsigned int num_pins = pins.GetNumPins();
    int instance[max_ports];
    RF_PORT port[max_ports];
    FloatM1D src_level = REDDRAGONSwept1PortMeasureSetup->m_level;
    RF_PATH_MODE pathMode[max_ports];
    unsigned int num_ports = 0;
    // bool double_wait = false;
    utl_IPinMLIter i_pin;
    
    // get # frequencies
    int numFreqs = REDDRAGONSweptMeasureReadData->m_frequencies.GetSize();
    
    REDDRAGON_MEASURE_DATA sweptCommon;
    REDDRAGON_DATA::GetSweptMeasureCommonData(sweptCommon);

    for (i_pin = pins.Begin(); !i_pin.End(); ++i_pin, ++num_ports)
    {
        instance[num_ports] = (*i_pin).GetInstance();
        port[num_ports] = (RF_PORT)(*i_pin).GetBoardChannel();
        //src_level[num_ports] = REDDRAGONVector1PortMeasureSetup->m_level;
        pathMode[num_ports] = REDDRAGONPathMode->GetCache(instance[num_ports]);
        // if (REDDRAGONSamples->GetCache(instance[num_ports]) != 16) double_wait = true;
    }

    PinML awg_pins = REDDRAGONSM->GetAWGPins(RF_MODULATION_I, RF_TONE_1);
    int const num_awg_pins = awg_pins.GetNumPins();
    PinML dig_pins = REDDRAGONSM->GetDIGPins();
    int const num_dig_pins = dig_pins.GetNumPins();
    
#if 0   
    if(REDDRAGONHW->IsDigWDSP())
               {
                    FloatM1D coefficients = (double[]){
                        0.006405807722893367,
                        0.00775736208209018,
                        0.008817435915362746,
                        0.009466847397045895,
                        0.009591228997591824,
                        0.009087681194454592,
                        0.007871286411588692,
                        0.005881103047690821,
                        0.003085272495223913,
                        -0.0005150924731186242,
                        -0.004883513149751101,
                        -0.009947444815034512,
                        -0.01559938310770574,
                        -0.02169979098211759,
                        -0.02808175903874171,
                        -0.03455721309970133,
                        -0.04092439234557966,
                        -0.04697624464732143,
                        -0.05250932767739915,
                        -0.05733276866930354,
                        -0.06127682471728858,
                        -0.06420060021313993,
                        -0.06599851781700426,
                        0.8833947978379515,
                        -0.06599851781700426,
                        -0.06420060021313993,
                        -0.06127682471728858,
                        -0.05733276866930354,
                        -0.05250932767739915,
                        -0.04697624464732143,
                        -0.04092439234557966,
                        -0.03455721309970133,
                        -0.02808175903874171,
                        -0.02169979098211759,
                        -0.01559938310770574,
                        -0.009947444815034512,
                        -0.004883513149751101,
                        -0.0005150924731186242,
                        0.003085272495223913,
                        0.005881103047690821,
                        0.007871286411588692,
                        0.009087681194454592,
                        0.009591228997591824,
                        0.009466847397045895,
                        0.008817435915362746,
                        0.00775736208209018,
                        0,
                        0
                    };
                    
                    FloatM2D fir_filter(num_dig_pins, coefficients.GetSize());
                    
                    for(int i = 0; i < num_dig_pins; ++i)
                        for(int j = 0; j < coefficients.GetSize(); ++j)
                            for(SiteIter site = ActiveSites.Begin(); !site.End(); ++site)
                                fir_filter[*site][i][j] = coefficients[*site][j];
                
                   REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_FIR_FILTER, dig_pins, BoolM1D(num_dig_pins, true));
                   REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_FIR_FILTER_LOAD, dig_pins, fir_filter);
               }
#endif
  

    FloatM1D awgGainSB( num_awg_pins, 0.67); //1.0);
    const FloatM1D awgGainCF( num_awg_pins, 0.2); //0.3);
    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_GAIN, awg_pins, UTL_DSP_GAIN_STRUCT(UTL_DSP_GAIN_DIGITAL_TASK, awgGainSB));

    // connect awg
    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_CONNECT, awg_pins, UTL_DSP_CONNECT_STRUCT(UTL_DSP_CONNECT_TASK, DSPConnectPathM1D(num_awg_pins, DSP_TO_COAX2), DSP_MODE_SE, CONNECT_REPLACE));
    
    //RF.StartAWG(awg_pins, mode);
    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_START, awg_pins, 1);
    
    // Program dig for positive trigger delay
    const FloatM1D trigDelay(num_dig_pins, TRIG_DELAY); 
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Dig Pos Trig Delay: %0.3f uS\n",(double)(trigDelay[SITE_1][0])*1e6);
    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY, (const PinML)dig_pins, trigDelay);

    // arm digitizer
    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_START, dig_pins, 1);

    // unsigned int freqIndex = 0;
    double centerFreq = -200e6;
    //int centerFreqIndex = 0;
    
    unsigned int expected_loops = 2 * (REDDRAGONSwept1PortMeasureSetup->m_measureFreqSet.size() + REDDRAGONSweptMeasureReadData->numRingingLoops) * REDDRAGONSweptMeasureReadData->numSweepsRequired - REDDRAGONSweptMeasureReadData->numTriggerSkips;
    
    // Setup for capture
    double captureTimePerTrigger(REDDRAGONSwept1PortMeasureSetup->m_capture_wait);
    unsigned numTriggersSent(0);
    UTL_DSP_CAPTURE_STATUS_STRUCT captureStatus(UTL_DSP_CAPTURE_STATUS_LOOP_COMPLETE_TASK, numTriggersSent, expected_loops, captureTimePerTrigger);
    captureStatus.Status.Resize(num_dig_pins, true);
   
    unsigned int sweepOffset;
    timer2.endTimer();
    // ** iterate over center offset sweeps - if freq step is <250KHz, we must run multiple passes with an offset to get the data
    for (int sweepNum=0; sweepNum < REDDRAGONSweptMeasureReadData->numSweepsRequired; sweepNum++)
    {
        sweepOffset = REDDRAGONSweptMeasureReadData->FreqOffsets[sweepNum];

        // ** loop center freq **
        for( int bandIndex = 0; bandIndex < REDDRAGONSweptMeasureReadData->m_numCenterFreqs; ++bandIndex) 
        {       
            RDTimer timerFc("loopThruAllCenterFreqs", 1);
            //setup for that center freq
            centerFreq = REDDRAGONSweptMeasureReadData->m_centerFreqs[bandIndex] + sweepOffset;       
        
            if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "+++ Setting Center Freq to %0.3f MHz +++\n", (centerFreq)/1e6);
        
            RDTimer timerHWsetup("HWsetupPerBand", 1);
            // setup hardware with the center frequency for this band
            FloatM1D frequency_m1d(num_pins, centerFreq);
            REDDRAGONSourceSetup->Write(pins, UTL_RF_SOURCE_STRUCT
            (
                UTL_RF_SOURCE_PATH_TASK, 
                FloatM1D(num_pins,-60.0), 
                frequency_m1d, 
                UTL_VOID, 
                UTL_VOID, 
                RF_PERFORMANCE_HIGH_LINEARITY, 
                RF_SRC_PATH_1
            ));
            bgMgr.waitForBusy(); // Wait for shutoff tasks (not settle delay) prior to moving forward.

            for (unsigned short ndx(0); ndx < num_ports; ++ndx) {
                REDDRAGON_PORT_MODULE *getPortMod = REDDRAGONHW->GetPortModule(port[ndx]);
                if (getPortMod)
                    getPortMod->setPortGain(hwc, REDDRAGON_PORT_MOD_PORT(port[ndx]), RF_PORT_GAIN_TERMINATED);
            }
        
            // REDDRAGONSourceSetup->Write(pins, UTL_RF_SOURCE_STRUCT(UTL_RF_SOURCE_PATH_TASK, REDDRAGONSwept1PortMeasureSetup->m_level, frequency_m1d, UTL_VOID, UTL_VOID, RF_PERFORMANCE_HIGH_LINEARITY, RF_SRC_PATH_1, UTL_VOID));
            
            for(unsigned int cur_port = 0; cur_port < num_ports; ++cur_port)
            {
                REDDRAGONPathMode->SetCache(instance[cur_port], RF_PATH_NORMAL);
            }
            
            REDDRAGONSourceSetup->Write(pins, UTL_RF_SOURCE_STRUCT( UTL_RF_SOURCE_PATH_TASK, 
                                                                    src_level, 
                                                                    frequency_m1d, 
                                                                    UTL_VOID, 
                                                                    UTL_VOID, 
                                                                    RF_PERFORMANCE_HIGH_LINEARITY, 
                                                                    RF_SRC_PATH_1));            
            
            for(unsigned int cur_port = 0; cur_port < num_ports; ++cur_port)
            {
                REDDRAGONPathMode->SetCache(instance[cur_port], pathMode[cur_port]);
            }
            
            REDDRAGONUserMeasureSetup->Write(pins, UTL_RF_USER_MEASURE_STRUCT 
            (
                UTL_RF_SWEPT_1PORT_MEASURE_SETUP_TASK, 
                RF_INCIDENT, 
                //TODO: +3 is temporary fix for dig clipping. Measure range table is subject to change as a permanant fix.
                src_level + 3, 
                frequency_m1d, 
                UnsignedM1D(num_pins, 1),
                REDDRAGONSwept1PortMeasureSetup->m_if_frequency, 
                sweptCommon.pm_filter_type, 
                FloatM1D(num_pins, sweptCommon.pm_filter_frequency), 
                FloatM1D(num_pins, sweptCommon.diplexer_frequency), 
                UTL_VOID, 
                RF_PERFORMANCE_HIGH_LINEARITY, 
                RF_SYNC_MODE_SYNCHRONOUS, 
                RF_IF_PATH_THRU, 
                RF_RCV_PATH_UNKNOWN, 
                false
            ));
            bgMgr.waitForBusy();          // Wait for any background activity.
            bgMgr.checkTaskProgress(hwc); // accumulate background settling delays to our thread.
            hwc.usDelay().wait();         // Wait for remaing settle delay.
           
            if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\n\nReading  BandIndex %d, in %d steps \n", bandIndex, REDDRAGONSweptMeasureReadData->m_bandStepCounts[bandIndex]);
            
            timerHWsetup.endTimer();
            // ** loop through measurements steps to be done while using that center freq **
            for (int stepIndex = 0; stepIndex < REDDRAGONSweptMeasureReadData->m_bandStepCounts[bandIndex]; ++stepIndex) 
            {   
                RDTimer timeAllFreqSteps("loopThruAllFreqSteps", 1);
                // Get SWG and HB DDC tuning words based on offset       
                int freqStepIndex = REDDRAGONSweptMeasureReadData->m_bandStepData[bandIndex][stepIndex];

                double curFreq = REDDRAGONSweptMeasureReadData->m_bandPosition[bandIndex][stepIndex] == SWEPT_BAND_RIGHT? 
                                    centerFreq + (freqStepIndex * SWEPT_FREQ_STEP_SIZE): 
                                    centerFreq - (freqStepIndex * SWEPT_FREQ_STEP_SIZE);
                
                int storeIndex = REDDRAGONSweptMeasureReadData->m_freqIndex[bandIndex][stepIndex].first;
                
                //skip triggers for freqs that would go beyond stopFreq (happens due to the sweep loop for center freq offset)
                if ((storeIndex + sweepNum)*2 >= numFreqs * 2)
                {
                    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Skipped trigger for freq %.3fMHz, beyond stopFreq of %.3fMHz\n", curFreq/1e6, (double)stopFreq/1e6);
                    continue;       
                }
                
                //if duplicate measurements (due to ringing index), do NOT reprogram tuning words
                //reprogram tuning words if first DDC index OR previous DDC index is different from current one
                if (stepIndex == 0 || freqStepIndex != REDDRAGONSweptMeasureReadData->m_bandStepData[bandIndex][stepIndex - 1])
                {
                    RDTimer timerTW("programTuningWords", 2);
                    REDDRAGON_SWEPT_MEASURE_STEP_SETTING sweptStepData = REDDRAGON_DATA::GetSweptMeasureStepData(freqStepIndex);
                    
                    // Write SWG and HB DDC tuning words
                    unsigned64 digTW = sweptStepData.ddcTuningWord;
                    unsigned64 awgTW = sweptStepData.swgTuningWord;
                    unsigned dummyAvgs(0);
                    std::vector<double> dummyFirFilters;
                    
                    FloatM1D digitalGain = FloatM1D(num_awg_pins, sweptStepData.swgDigitalGain);
                    
                    //if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "--- Frequency: %0.3f MHz ----\n", measureFreq/1e6);
                    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Freq Step Index %d (%.3fMHz): Retrieved SWG Tuning Word: %lld, DIG Tuning word: %lld, digital gain: %f \n", 
                                                      freqStepIndex, curFreq/1e6, awgTW, digTW, sweptStepData.swgDigitalGain);
                    
                    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_GAIN, awg_pins, UTL_DSP_GAIN_STRUCT(UTL_DSP_GAIN_DIGITAL_TASK, digitalGain));                    
                    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, awg_pins, UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_WRITE_TASK, awgTW, dummyAvgs, dummyFirFilters));
                    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, dig_pins, UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_WRITE_TASK, digTW, dummyAvgs, dummyFirFilters));
                } //timerTW ends here
                          
                // loop for incident and reflected measurements
                for (unsigned short coupler = 0; coupler < 2; ++coupler) 
                {     
                    RDTimer timerIncRefl("Inc+ReflMeas", 2);                     
                    // change coupler on each port before triggering the digitizer
                    for (unsigned int cur_port = 0; cur_port < num_ports; ++cur_port)
                    {
                        RDTimer couplerSwitch("programCouplerSwitch", 2);
                        REDDRAGON_PORT_MODULE *getPortMod = REDDRAGONHW->GetPortModule(port[cur_port]);
                        if (getPortMod)
                            getPortMod->setPortVectorSwitch(hwc, REDDRAGON_PORT_MOD_PORT(port[cur_port]), coupler == 0);
                    } //couplerSwitch timer ends here
                    
                    if (!activateSBC.toggleClkOff(hwc))
                        std::cout<<" Warning:**** RedDragon::1PortSweptMeasure cannot turn SBC clock off, not soul owner, expect noise"<<std::endl;
                    
                    // wait for hardware to be ready, trigger capture and wait for completion  
                    // if measure band is for 38.25MHz, need to add extra delay to avoid issues in the data
                    double extraDelay = (freqStepIndex == REDDRAGONSweptMeasureReadData->DELAY_INDEX)? REDDRAGONSweptMeasureReadData->DELAY_INDEX_TIME : 0;
		                  
                    hwc.usDelay().wait(); // Wait for hw delay.
                    if (extraDelay > 1e-6) hwc.usDelay().wait(extraDelay*1e6); // Wait for extraDelay
                    
                    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_GENERATE_TRIGGERS, dig_pins, 1); 
                                      
                    ++numTriggersSent;
                    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Generated trigger %d\n", numTriggersSent);
                    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Coupler: %d\n", coupler);
                    
                    // Wait for capture to complete or timeout
                    captureStatus.NumTriggersSent = numTriggersSent;
                    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_CAPTURE_STATUS, dig_pins, captureStatus);
                    if(captureStatus.Status.AnyEqual(false)) 
                    {
                        std::ostringstream stm;
                        stm << "Capture not started or not done yet for trigger number " << numTriggersSent;
                        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, stm.str().c_str(), UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
                        return;
                    }
                    activateSBC.toggleClkOn(hwc);
                }
    
            } //end cur CenterFreq step loop
            
        } //end centerFreq loop
    
    } // end center frequency offset sweep num

    RDTimer cleanup("cleanup", 1);
    // make sure the digital gain is set to 1.0 after the last measure
    const FloatM1D awgGain( num_awg_pins, 1.0 );
    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_GAIN, awg_pins, UTL_DSP_GAIN_STRUCT(UTL_DSP_GAIN_DIGITAL_TASK, awgGain));
    
    // Set the dig POS Trigger delay to 0
    const FloatM1D trigNoDelay(num_dig_pins, 0.0);  
    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY, (const PinML)dig_pins, trigNoDelay);
    
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Swept1PortStart complete. Generated %d triggers\n", numTriggersSent); 
		       
    // disconnect trigger
    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, dig_pins, UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_DISCONNECT_TASK, DSP_TRIGGER_START, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));
    
    if(REDDRAGONHW->IsDigWDSP())
    {
        //disable FIR filter
        REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_FIR_FILTER, dig_pins, BoolM1D(num_dig_pins, false));
    
        //disconnect dsp pins
        REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_CONNECT, dig_pins, 
        UTL_DSP_CONNECT_STRUCT(UTL_DSP_DISCONNECT_TASK, DSPConnectPathM1D(num_dig_pins, DSP_TO_COAX1), UTL_VOID, UTL_VOID));      
    }
    
    //disable swept task
    unsigned64 dummyTW=0;
    unsigned dummyAvgs(0);
    std::vector<double> dummyFirFilters;
    UTL_DSP_TUNING_WORD_STRUCT st2(UTL_DSP_TUNING_WORD_DISABLE_SWEPTS_TASK, dummyTW,dummyAvgs, dummyFirFilters);
    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, dig_pins, st2);
    
    // disconnect awg
    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_CONNECT, awg_pins, 
                        UTL_DSP_CONNECT_STRUCT(UTL_DSP_DISCONNECT_TASK, DSPConnectPathM1D(num_awg_pins, DSP_TO_COAX2), UTL_VOID, UTL_VOID));
    
    // disable modulation
    for (i_pin = pins.Begin() ; !i_pin.End() ; ++i_pin)
        REDDRAGONModulation->SetCache((*i_pin).GetInstance(), false);
    BoolM1D mod(pins.GetNumPins(), false);
    REDDRAGONModulation->Write(pins, mod);
    
    // enable quiet mode
    // when activateSBC is disposed, the clock is disabled.
}



//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_MEASURE_START::StartSwept2Port
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_MEASURE_START::StartSwept2Port(utl_IPinML const &pins1)
{
    // debug
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG("UTL_REDDRAGON_PR_MEASURE_START::StartSwept2Port()");
    RDTimer timer1("StartSwept2Port timing", 0, true); // timer1 starts here
    
    RDTimer timer2("bgMgrHWCgetPinsGetSweptCommonCaptureSetup", 1); // timer2 starts here

    BackGroundMgr &bgMgr(BackGroundMgr::get());
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    
    // enable clocks until the end and disable system delays
    RFSystem::BrickClockContext activateSBC(hwc, *REDDRAGONHW);

    //Set up the frequency plan based start/stop frequencies and step size
    //The frequency plan will consist of measurements from one or more 
    //contiguous frequency bands.
    // Since this was already done in the setup, we just retrieve it here.
    FloatS startFreq = REDDRAGONSwept2PortMeasureSetup->m_startFreq;
    FloatS stopFreq  = REDDRAGONSwept2PortMeasureSetup->m_stopFreq;
    FloatS freqStep  = REDDRAGONSwept2PortMeasureSetup->m_freqStep;
  
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Size of Frequency Set: %d\n", REDDRAGONSwept1PortMeasureSetup->m_measureFreqSet.size());

    unsigned int num_pins = pins1.GetNumPins();

    FloatM1D src_level = REDDRAGONSwept2PortMeasureSetup->m_level;
    double user_wait = REDDRAGONSwept2PortMeasureSetup->m_user_wait;

     // get setup data
     FloatM1D level = REDDRAGONSwept2PortMeasureSetup->m_level;
     FloatM1D level_gain = level + REDDRAGONSwept2PortMeasureSetup->m_dut_gain;
     FloatM1D if_frequency = REDDRAGONSwept2PortMeasureSetup->m_if_frequency;
     FloatM1D filter_frequency(num_pins, 100e6);
     FloatM1D diplexer_frequency(num_pins, 200e6); 
    
    //This is the ranging plan for ports.  DUT Gain only applies to second (revPort)
    //The ranging is fixed, it can not change during a fwd/ rev measurement.
    FloatM1D fwdPortLevel = level;
    FloatM1D revPortLevel = level;
    if (level_gain > level)
        revPortLevel = level_gain;  
    
     // loop pins and save ports in list
     PinML pins[2];
     pins[0] = REDDRAGONSM->GetPins(RF_SETUP_MEASURE, 0);
     pins[1] = REDDRAGONSM->GetPins(RF_SETUP_MEASURE, 1);
     
     if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO,"%d 1st pins. 1st pin names: %s\n", pins[0].GetNumPins(), (const char *)pins[0].GetText());
     if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO,"%d 2nd pins. 2nd pin names: %s\n", pins[1].GetNumPins(), (const char *)pins[1].GetText());
         
     utl_IPinML ipins[2];
    ipins[0] = UTL_GetInternalPinML(pins[0]); //pins1;
    ipins[1] = UTL_GetInternalPinML(pins[1]);
    
    ipins[0].SetFilter(utl_HWAttr(REDDRAGON_DRIVER::GetRDDriver()->HWTypeREDDRAGON));
    ipins[1].SetFilter(utl_HWAttr(REDDRAGON_DRIVER::GetRDDriver()->HWTypeREDDRAGON));
       
    int instances[2][4];
    RF_PATH_MODE pathModes[2][4];
    
    RF_PORT port[2][4];

    int num_pairs;
    utl_IPinMLIter i_pin[2];
    utl_IPinMLIter pin1; //first pin

    for (num_pairs = 0, i_pin[0] = ipins[0].Begin(), i_pin[1] = ipins[1].Begin(), pin1 = pins1.Begin(); !i_pin[0].End(); i_pin[0]++, i_pin[1]++, num_pairs++, ++pin1)
    {   
        port[0][num_pairs] = (RF_PORT)(*i_pin[0]).GetBoardChannel();
        port[1][num_pairs] = (RF_PORT)(*i_pin[1]).GetBoardChannel();
        RF_PORT firstPin = (RF_PORT)(*pin1).GetBoardChannel();
        
        if(firstPin != port[0][num_pairs] || pin1.GetNumPins() != i_pin[0].GetNumPins())
        {
            UTL_ReportError(UTL_ERR_INVALID_PIN, "StartMeasure requires Pins1 from SetMeasure2PortVector as its argument", pins[0], NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
			return;
        }

        instances[0][num_pairs] = (*i_pin[0]).GetInstance();
        instances[1][num_pairs] = (*i_pin[1]).GetInstance();
        pathModes[0][num_pairs] = REDDRAGONPathMode->GetCache(instances[0][num_pairs]);
        pathModes[1][num_pairs] = REDDRAGONPathMode->GetCache(instances[1][num_pairs]);       
        //src_level[num_pairs] = *i_level;
    }
  
    
    // get # frequencies
    int numFreqs = REDDRAGONSweptMeasureReadData->m_frequencies.GetSize();
    
    REDDRAGON_MEASURE_DATA sweptCommon;
    REDDRAGON_DATA::GetSweptMeasureCommonData(sweptCommon);
    
    PinML dig_pins, dig_pins1, dig_pins2;
    REDDRAGONSM->SelectPin(pins[0], RF_SETUP_MEASURE, true);
    dig_pins1 = REDDRAGONSM->GetDIGPins();
    REDDRAGONSM->SelectPin(pins[1], RF_SETUP_MEASURE, true);
    dig_pins2 = REDDRAGONSM->GetDIGPins();
    dig_pins = dig_pins1 + dig_pins2;
    int const num_dig_pins = dig_pins.GetNumPins();
    if (num_dig_pins == 0) {
      UTL_ReportError(UTL_ERR_INVALID_PIN, "Attempt to access Empty PinML", dig_pins, NO_SITES, "Setup", REDDRAGONSM->GetSetupToResolve()->GetSetupName(),__FILE__, __LINE__);
    }
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO,"StartSwept2Port: Reading from %d Dig pins. First pin name: %s\n", num_dig_pins, (const char *)dig_pins.GetText());

#if 0
    if(REDDRAGONHW->IsDigWDSP())
   {
        FloatM1D coefficients = (double[]){
            0.006405807722893367,
            0.00775736208209018,
            0.008817435915362746,
            0.009466847397045895,
            0.009591228997591824,
            0.009087681194454592,
            0.007871286411588692,
            0.005881103047690821,
            0.003085272495223913,
            -0.0005150924731186242,
            -0.004883513149751101,
            -0.009947444815034512,
            -0.01559938310770574,
            -0.02169979098211759,
            -0.02808175903874171,
            -0.03455721309970133,
            -0.04092439234557966,
            -0.04697624464732143,
            -0.05250932767739915,
            -0.05733276866930354,
            -0.06127682471728858,
            -0.06420060021313993,
            -0.06599851781700426,
            0.8833947978379515,
            -0.06599851781700426,
            -0.06420060021313993,
            -0.06127682471728858,
            -0.05733276866930354,
            -0.05250932767739915,
            -0.04697624464732143,
            -0.04092439234557966,
            -0.03455721309970133,
            -0.02808175903874171,
            -0.02169979098211759,
            -0.01559938310770574,
            -0.009947444815034512,
            -0.004883513149751101,
            -0.0005150924731186242,
            0.003085272495223913,
            0.005881103047690821,
            0.007871286411588692,
            0.009087681194454592,
            0.009591228997591824,
            0.009466847397045895,
            0.008817435915362746,
            0.00775736208209018,
            0,
            0
        };
        
        FloatM2D fir_filter(num_dig_pins, coefficients.GetSize());
        
        for(int i = 0; i < num_dig_pins; ++i)
            for(int j = 0; j < coefficients.GetSize(); ++j)
                for(SiteIter site = ActiveSites.Begin(); !site.End(); ++site)
                    fir_filter[*site][i][j] = coefficients[*site][j];
    
       REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_FIR_FILTER, dig_pins, BoolM1D(num_dig_pins, true));
       REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_FIR_FILTER_LOAD, dig_pins, fir_filter);
   }
#endif
    
    PinML awg_pins, awg_pins1, awg_pins2;
    REDDRAGONSM->SelectPin(pins[0], RF_SETUP_MEASURE, true);
    awg_pins1 = REDDRAGONSM->GetAWGPins(RF_MODULATION_I, RF_TONE_1);
    REDDRAGONSM->SelectPin(pins[1], RF_SETUP_MEASURE, true);
    awg_pins2 = REDDRAGONSM->GetAWGPins(RF_MODULATION_I, RF_TONE_1);
    awg_pins = awg_pins1 + awg_pins2;
    int const num_awg_pins = awg_pins.GetNumPins();
    int num_awg_pin[2];
    num_awg_pin[0] = PinML(awg_pins[0]).GetNumPins();
    num_awg_pin[1] = PinML(awg_pins[1]).GetNumPins();
    PinML awg_fwd;
    PinML awg_rev;
    
    FloatM1D awgGainSB( num_awg_pins, 0.67); //1.0);
    const FloatM1D awgGainCF( num_awg_pins, 0.2); //0.3);
    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_GAIN, awg_pins, UTL_DSP_GAIN_STRUCT(UTL_DSP_GAIN_DIGITAL_TASK, awgGainSB));
    
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO,"StartSwept2Port: %d Awg pins. First pin name: %s\n", num_awg_pins, (const char *)awg_pins.GetText());
    // Program dig for positive trigger delay
    const FloatM1D trigDelay(num_dig_pins, TRIG_DELAY); 
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Dig Pos Trig Delay: %0.3f uS\n",(double)(trigDelay[SITE_1][0])*1e6);
        REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY, (const PinML)dig_pins, trigDelay);

    // arm digitizer
    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_START, dig_pins, 1);

    double centerFreq = -200e6;

    unsigned int expected_loops = 4 * (REDDRAGONSwept2PortMeasureSetup->m_measureFreqSet.size() + REDDRAGONSweptMeasureReadData->numRingingLoops) * REDDRAGONSweptMeasureReadData->numSweepsRequired - (REDDRAGONSweptMeasureReadData->numTriggerSkips * 2);
    
    // Setup for capture
    double captureTimePerTrigger(REDDRAGONSwept2PortMeasureSetup->m_capture_wait);
    unsigned numTriggersSent(0);
    UTL_DSP_CAPTURE_STATUS_STRUCT captureStatus(UTL_DSP_CAPTURE_STATUS_LOOP_COMPLETE_TASK, numTriggersSent, expected_loops, captureTimePerTrigger);
    captureStatus.Status.Resize(num_dig_pins, true);
   
    unsigned int sweepOffset;

    timer2.endTimer();
    
    // loop for forward and reverse
    for (unsigned short direction = 0 ; direction < 2 ; ++direction) 
    {
        RDTimer timerDir("loopThruFwdRevDir"+std::to_string(direction), 1);
        //set individual awgpin variables, since indexing PinML is really slow
        if(direction == 0)
        {
            awg_fwd = awg_pins1;
            awg_rev = awg_pins2;
        }
        else
        {
            awg_fwd = awg_pins2;
            awg_rev = awg_pins1;
        }
        
        // disconnect reverse awg
        REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_CONNECT, awg_rev, UTL_DSP_CONNECT_STRUCT(
        UTL_DSP_DISCONNECT_TASK, DSPConnectPathM1D(num_awg_pin[1-direction], DSP_TO_COAX2), UTL_VOID, UTL_VOID));
        
        // connect forward awg
        REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_CONNECT, awg_fwd, UTL_DSP_CONNECT_STRUCT(
        UTL_DSP_CONNECT_TASK, DSPConnectPathM1D(num_awg_pin[direction], DSP_TO_COAX2), DSP_MODE_SE, CONNECT_REPLACE));
        
        REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_START, awg_fwd, 1);
 
        // ** iterate over center offset sweeps - if freq step is <250KHz, we must run multiple passes with an offset to get the data
        for (int sweepNum=0; sweepNum < REDDRAGONSweptMeasureReadData->numSweepsRequired; sweepNum++)
        {
            RDTimer timerAllSweeps("loopThruSweepIdx"+std::to_string(sweepNum), 1);
            sweepOffset = REDDRAGONSweptMeasureReadData->FreqOffsets[sweepNum];
    
            // ** loop center freq **
            for( int bandIndex = 0; bandIndex < REDDRAGONSweptMeasureReadData->m_numCenterFreqs; ++bandIndex) 
            {
                RDTimer timerFc("loopThruCenterFreqIdx"+std::to_string(bandIndex), 1);
            
                //setup for that center freq
                centerFreq = REDDRAGONSweptMeasureReadData->m_centerFreqs[bandIndex] + sweepOffset;       
            
                if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "+++ Setting Center Freq to %0.3f MHz +++\n", (centerFreq)/1e6);
            
                // setup hardware with the center frequency for this band
                RDTimer timerHWsetup("HWsetupPerBand", 1);
                //make sure source path doesnt lock
                for (int pair = 0; pair < num_pairs; pair++)
                {
                    REDDRAGONPathMode->SetCache(instances[direction][pair], RF_PATH_NORMAL);
                }
                
                REDDRAGONSM->SelectPin(pins[1 - direction], RF_SETUP_MEASURE, true);
                RDTimer timerTransPortSrc("HWsetupTransPortSrcOff", 1);
                //make sure transmit port is completely shut off
                REDDRAGONSourceSetup->Write(ipins[1-direction], UTL_RF_SOURCE_STRUCT
                    (
                        UTL_RF_SOURCE_PATH_TASK, 
                        FloatM1D(num_pins, -115), 
                        FloatM1D(num_pins, centerFreq), 
                        UTL_VOID, 
                        UTL_VOID, 
                        RF_PERFORMANCE_HIGH_LINEARITY,
                        RF_SRC_PATH_1
                    )
                );
                for (int pair = 0; pair < num_pairs; pair++)
                {
                    REDDRAGONPathMode->SetCache(instances[direction][pair], pathModes[direction][pair]);
                }
                bgMgr.waitForBusy(); // Wait for shutoff tasks (not settle delay) prior to moving forward.

                //terminate source mux/inputs for transmit port
                REDDRAGONTermination->Write(ipins[1 - direction], 0);            
                
                for(int pair = 0; pair < num_pairs; ++pair)
                {              
                    //Shut off the input dsa/PA's on the transmission port
                    REDDRAGON_PORT_MODULE *getPortMod = REDDRAGONHW->GetPortModule(port[1-direction][pair]);
                    if (getPortMod)
                        getPortMod->isolateSrcIn(hwc);
                    
                    //terminate output src mux
                    RF_BRICK brick = REDDRAGON_BRICK_PORT(port[1-direction][pair]);
                    RF_GENERATOR generator = REDDRAGONSM->GetGenerator(port[1-direction][pair], RF_TONE_1);
                    RF_MODULE mux = (brick == REDDRAGON_BRICK_GEN(generator) ? REDDRAGON_MUX_GEN(generator) : REDDRAGON_OTHER_MUX(REDDRAGON_MUX_GEN(generator)));
                    REDDRAGON_MUX_MODULE* mux_ptr = REDDRAGONHW->GetMuxModule(brick, mux);
                    if (mux_ptr)
                        mux_ptr->resetPort(hwc, (RF_PORT)REDDRAGON_PORT_MOD(port[1-direction][pair]));
                }
                timerTransPortSrc.endTimer();
                //for the cal and verify when we lock the path with the RFDIAG API, user measure setup will ignore the mode argument (incident/reflect)
                //so for the transmitted port we need to manually grab the reflected path based on which path we're locked on. 
                RF_RCV_PATH path;
                RF_RCV_PATH lockpath = REDDRAGONReceivePath->GetCache(instances[1-direction][0]);
                bool locked = pathModes[1-direction][0] == RF_PATH_LOCKED;
                
                if(locked && lockpath == RF_RCV_PATH_6)// && getpath == path 6)
                    path = RF_RCV_PATH_8;
                else if(locked && lockpath == RF_RCV_PATH_7)
                    path = RF_RCV_PATH_9;
                else
                    path = RF_RCV_PATH_UNKNOWN;
                
                //only add the dut gain to port 2 when we are transmitting to it
                FloatM1D msr_lvl = direction ? fwdPortLevel : revPortLevel;
                RDTimer timerTransPortMsr("HWsetupTransPortMsr", 1);
                //transmitted port
                REDDRAGONUserMeasureSetup->Write(ipins[1 - direction], UTL_RF_USER_MEASURE_STRUCT
                    (
                        UTL_RF_VECTOR_2PORT_MEASURE_SETUP_TASK, 
                        RF_REFLECTED, 
                        //TODO: +3 is temporary fix for dig clipping. Measure range table is subject to change as a permanant fix.
                        msr_lvl + 3, 
                        FloatM1D(num_pins, centerFreq),//frequency, 
                        UnsignedM1D(num_pins, 1), 
                        if_frequency,
                        sweptCommon.pm_filter_type,//RF_FILTER_LOW_PASS, 
                        FloatM1D(num_pins, sweptCommon.pm_filter_frequency), 
                        FloatM1D(num_pins, sweptCommon.diplexer_frequency), 
                        UTL_VOID, 
                        RF_PERFORMANCE_HIGH_LINEARITY,
                        RF_SYNC_MODE_SYNCHRONOUS, 
                        RF_IF_PATH_THRU, // or IF_PATH_AUTO?
                        path, 
                        false
                        //false
                    )
                );
                timerTransPortMsr.endTimer();
                //make sure portmodule is terminated
                for(int pair = 0; pair < num_pairs; ++pair) {
                    REDDRAGON_PORT_MODULE* getPortMod = REDDRAGONHW->GetPortModule(port[1-direction][pair]);
                    if (getPortMod)
                        getPortMod->setPortVectorTerm(hwc, REDDRAGON_PORT_MOD_PORT(port[1-direction][pair]), /*vecDSA*/0);
                }
                
                REDDRAGONSM->SelectPin(pins[direction], RF_SETUP_MEASURE, true);
                REDDRAGONTermination->Write(ipins[direction], 0);
                
                //make sure only paths 6 and 7 get cached for the source port, for the case when paths 8 or 9 were cached on a previous measurement.
                lockpath = REDDRAGONReceivePath->GetCache(instances[direction][0]);
                locked = pathModes[direction][0] == RF_PATH_LOCKED;
                
                if(locked && lockpath == RF_RCV_PATH_8)// && getpath == path 6)
                    path = RF_RCV_PATH_6;
                else if(locked && lockpath == RF_RCV_PATH_9)
                    path = RF_RCV_PATH_7;
                else
                    path = RF_RCV_PATH_UNKNOWN;
                    
                FloatM1D msr_lvl2 = direction ? revPortLevel : fwdPortLevel;
                RDTimer timerIncPortMsr("HWsetupIncPortMsr", 1);
                //incident port                                                    
                REDDRAGONUserMeasureSetup->Write(ipins[direction], UTL_RF_USER_MEASURE_STRUCT
                    (
                        UTL_RF_VECTOR_2PORT_MEASURE_SETUP_TASK, 
                        RF_INCIDENT, 
                        //TODO: +3 is temporary fix for dig clipping. Measure range table is subject to change as a permanant fix.
                        msr_lvl2 + 3, 
                        FloatM1D(num_pins, centerFreq), 
                        UnsignedM1D(num_pins, 1), 
                        if_frequency,
                        sweptCommon.pm_filter_type,//RF_FILTER_LOW_PASS, 
                        FloatM1D(num_pins, sweptCommon.pm_filter_frequency), 
                        FloatM1D(num_pins, sweptCommon.diplexer_frequency),
                        UTL_VOID, 
                        RF_PERFORMANCE_HIGH_LINEARITY,
                        RF_SYNC_MODE_SYNCHRONOUS, 
                        RF_IF_PATH_THRU, //or RF_IF_PATH_AUTO?
                        path, 
                        false,
                        false
                    )
                );
                timerIncPortMsr.endTimer();
                //make sure source path doesnt lock
                for (int pair = 0; pair < num_pairs; pair++)
                {
                    REDDRAGONPathMode->SetCache(instances[direction][pair], RF_PATH_NORMAL);
                }
                
                RDTimer timerIncPortSrc("HWsetupIncPortSrc", 1);
                //incident port
                REDDRAGONSourceSetup->Write(ipins[direction], UTL_RF_SOURCE_STRUCT
                    (
                        UTL_RF_SOURCE_PATH_TASK, 
                        level, 
                        FloatM1D(num_pins, centerFreq), 
                        UTL_VOID, 
                        UTL_VOID, 
                        RF_PERFORMANCE_HIGH_LINEARITY,
                        RF_SRC_PATH_1
                    )
                );
                timerIncPortSrc.endTimer();
                
                for (int pair = 0; pair < num_pairs; pair++)
                {
                    REDDRAGONPathMode->SetCache(instances[direction][pair], pathModes[direction][pair]);
                }
                
                if (REDDRAGONDebugActive) 
                {
                    double port1level = fwdPortLevel[*ActiveSites.Begin()][0] + 3;
                    double port2level = revPortLevel[*ActiveSites.Begin()][0] + 3;
                    
                    RF_RCV_PATH debugpath1 = REDDRAGON_DATA::GetMeasurePath(RF_INCIDENT, centerFreq, true, port1level, false, RF_PERFORMANCE_HIGH_LINEARITY);
                    RF_RCV_PATH debugpath2 = REDDRAGON_DATA::GetMeasurePath(RF_INCIDENT, centerFreq, true, port2level, false, RF_PERFORMANCE_HIGH_LINEARITY);
                    
                    REDDRAGON_DEBUG(RF_DEBUG_INFO, "\nSUPPORT port paths - Center Freq: %0.3f MHz, port1 path: %d, port2 path: %d\n", (centerFreq)/1e6, (int)debugpath1, (int)debugpath2);
                    REDDRAGON_DEBUG(RF_DEBUG_INFO, "port1 level: %f, port2 level: %f\n\n", port1level, port2level);
                }
                
                RDTimer timerBGsettleWaits("HWsetupBGsettleWaits", 1);
                bgMgr.waitForBusy();          // Wait for any background activity.
                bgMgr.checkTaskProgress(hwc); // accumulate background settling delays to our thread.
                hwc.usDelay().wait();         // Wait for remaing settle delay.
                timerBGsettleWaits.endTimer();
               
                if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\n\nReading  BandIndex %d, in %d steps \n", bandIndex, REDDRAGONSweptMeasureReadData->m_bandStepCounts[bandIndex]);
                
                timerHWsetup.endTimer();
                
                // ** loop through measurements steps to be done while using that center freq **
                for (int stepIndex = 0; stepIndex < REDDRAGONSweptMeasureReadData->m_bandStepCounts[bandIndex]; ++stepIndex) 
                {
                    RDTimer timeAllFreqSteps("loopThruFreqStepIdx"+std::to_string(stepIndex), 1);
                    // Get SWG and HB DDC tuning words based on offset       
                    int freqStepIndex = REDDRAGONSweptMeasureReadData->m_bandStepData[bandIndex][stepIndex];
    
                    double curFreq = REDDRAGONSweptMeasureReadData->m_bandPosition[bandIndex][stepIndex] == SWEPT_BAND_RIGHT? 
                                        centerFreq + (freqStepIndex * SWEPT_FREQ_STEP_SIZE): 
                                        centerFreq - (freqStepIndex * SWEPT_FREQ_STEP_SIZE);
                    
                    int storeIndex = REDDRAGONSweptMeasureReadData->m_freqIndex[bandIndex][stepIndex].first;
                    
                    //skip triggers for freqs that would go beyond stopFreq (happens due to the sweep loop for center freq offset)
                    if ((storeIndex + sweepNum)*2 >= numFreqs * 2)
                    {
                        if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Skipped trigger for freq %.3fMHz, beyond stopFreq of %.3fMHz\n", curFreq/1e6, (double)stopFreq/1e6);
                        continue;       
                    }
                    
                    //if duplicate measurements (due to ringing index), do NOT reprogram tuning words
                    //reprogram tuning words if first DDC index OR previous DDC index is different from current one
                    if (stepIndex == 0 || freqStepIndex != REDDRAGONSweptMeasureReadData->m_bandStepData[bandIndex][stepIndex - 1])
                    {
                        RDTimer timerTW("programTuningWords", 2);
                        REDDRAGON_SWEPT_MEASURE_STEP_SETTING sweptStepData = REDDRAGON_DATA::GetSweptMeasureStepData(freqStepIndex);
                        
                        // Write SWG and HB DDC tuning words
                        unsigned64 digTW = sweptStepData.ddcTuningWord;
                        unsigned64 awgTW = sweptStepData.swgTuningWord;
                        unsigned dummyAvgs(0);
                        std::vector<double> dummyFirFilters;
                        
                        FloatM1D digitalGain = FloatM1D(num_awg_pin[direction], sweptStepData.swgDigitalGain);
                        
                        if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Freq Step Index %d (%.3fMHz): Retrieved SWG Tuning Word: %lld, DIG Tuning word: %lld \n", 
                                                          freqStepIndex, curFreq/1e6, awgTW, digTW);
                        
                        REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_GAIN, awg_fwd, UTL_DSP_GAIN_STRUCT(UTL_DSP_GAIN_DIGITAL_TASK, digitalGain));
                        REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, awg_fwd, UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_WRITE_TASK, awgTW, dummyAvgs, dummyFirFilters));
                        REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, dig_pins, UTL_DSP_TUNING_WORD_STRUCT(UTL_DSP_TUNING_WORD_WRITE_TASK, digTW, dummyAvgs, dummyFirFilters));              
                    }
                    
                    // loop for incident and reflected measurements
                    for (unsigned short coupler = 0; coupler < 2; ++coupler) 
                    {   
                        RDTimer timerIncRefl("Inc+ReflMeas", 2);        
                        // change coupler on each port before triggering the digitizer
                        for (int pair = 0; pair < num_pairs; ++pair)
                        {
                            RDTimer couplerSwitch("programCouplerSwitch", 2);
                            REDDRAGON_PORT_MODULE *getPortMod = REDDRAGONHW->GetPortModule(port[direction][pair]);
                            if (getPortMod)
                                getPortMod->setPortVectorSwitch(hwc, REDDRAGON_PORT_MOD_PORT(port[direction][pair]), coupler == 0);
                        }
                        if (!activateSBC.toggleClkOff(hwc))
                            std::cout<<" Warning:**** RedDragon::2PortSweptMeasure cannot turn SBC clock off, not soul owner, expect noise"<<std::endl;

                        // wait for hardware to be ready, trigger capture and wait for completion  
                        // if measure band is for 38.25MHz, need to add extra delay to avoid issues in the data
                        double extraDelay = (freqStepIndex == REDDRAGONSweptMeasureReadData->DELAY_INDEX)? REDDRAGONSweptMeasureReadData->DELAY_INDEX_TIME : 0;
                        hwc.usDelay().wait(); // Wait for hw delay.
                        if (extraDelay > 1e-6) hwc.usDelay().wait(extraDelay*1e6); // Wait for extra delay.
                                                   
                        REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_GENERATE_TRIGGERS, dig_pins, 1); 
                                          
                        ++numTriggersSent;
                        if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Generated trigger %d\n", numTriggersSent);
                        if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Coupler: %d\n", coupler);
                        
                        // Wait for capture to complete or timeout
                        captureStatus.NumTriggersSent = numTriggersSent;
                        REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_CAPTURE_STATUS, dig_pins, captureStatus);
                        if(captureStatus.Status.AnyEqual(false)) 
                        {
                            std::ostringstream stm;
                            stm << "Capture not started or not done yet for trigger number " << numTriggersSent;
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, stm.str().c_str(), UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
                            return;
                        }
                        activateSBC.toggleClkOn(hwc);
                    }
        
                } //end cur CenterFreq step loop
                
            } //end centerFreq loop
        
        } // end center frequency offset sweep num
        
        // add user wait if applicable
        if (user_wait > 0.0 && direction == 0) {
            hwc.usDelay().wait(user_wait*1e6);
        }
    } // end direction loop
    
    BoolM1D overrange(numFreqs*num_pins);                
  
    for(int n = 0; n < 2; ++n)
    {
        RDTimer chkOver("checkOverrange", 1);
        RF.ReadDigitizerOverrangeFlag(pins[n], overrange, UTL_VOID);
        if (overrange.AnyEqual(true))
        {
            int overRangeCount = 0;
            for(int i=0; i < overrange.GetSize(); ++i)
            {              
                if (overrange[i] == true )
                {
                    ++overRangeCount;
                    std::cout << "overrange at freq: " << REDDRAGONSweptMeasureReadData->m_frequencies[i] << std::endl;
                }
            }
            std::cout << "OVERRANGE: ReadDigitizerOverrangeFlag returned TRUE, OverRangeCount : " << overRangeCount << ", " << overrange << std::endl;
        }
    }
    
    RDTimer cleanup("cleanup", 1);
    // make sure the digital gain is set to 1.0 after the last measure
    const FloatM1D awgGain( num_awg_pins, 1.0 );
    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_GAIN, awg_pins, UTL_DSP_GAIN_STRUCT(UTL_DSP_GAIN_DIGITAL_TASK, awgGain));
    
    // Set the dig POS Trigger delay to 0
    const FloatM1D trigNoDelay(num_dig_pins, 0.0);  
    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_TRIGGER_DELAY, (const PinML)dig_pins, trigNoDelay);
    
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "Swept2PortStart complete. Generated %d triggers\n", numTriggersSent);
    
    // disconnect trigger
    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_TRIGGER_CONNECT, dig_pins, UTL_DSP_TRIGGER_CONNECT_STRUCT(UTL_DSP_TRIGGER_DISCONNECT_TASK, DSP_TRIGGER_START, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID, UTL_VOID));
    
    if(REDDRAGONHW->IsDigWDSP())
    {   
        //reset FIR filter 
        REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_FIR_FILTER, dig_pins, BoolM1D(num_dig_pins, false));
        
        //disconnect dsp pins
        REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_CONNECT, dig_pins, 
        UTL_DSP_CONNECT_STRUCT(UTL_DSP_DISCONNECT_TASK, DSPConnectPathM1D(num_dig_pins, DSP_TO_COAX1), UTL_VOID, UTL_VOID));
    }
    
    
    //disable swept task
    unsigned64 dummyTW=0;
    unsigned dummyAvgs(0);
    std::vector<double> dummyFirFilters;
    UTL_DSP_TUNING_WORD_STRUCT st(UTL_DSP_TUNING_WORD_DISABLE_SWEPTS_TASK, dummyTW, dummyAvgs, dummyFirFilters);
    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_TUNING_WORD, dig_pins, st);
    
    // disconnect awg
    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_CONNECT, awg_pins, 
                        UTL_DSP_CONNECT_STRUCT(UTL_DSP_DISCONNECT_TASK, DSPConnectPathM1D(num_awg_pins, DSP_TO_COAX2), UTL_VOID, UTL_VOID));    

    // disable modulation
    {
        RDTimer disableModulation("disableModulation", 1);
        Cosmos::BitMask disableGens;
        utl_IPinMLIter i_pin;
        for (int dir(0); dir <2; ++dir)
            for (i_pin = ipins[dir].Begin(); !i_pin.End(); ++i_pin) {
                RF_PORT port = (RF_PORT)i_pin->GetBoardChannel();
                // setup modulation for each tone (if modulated)
                for (RF_TONE tone = RF_TONE_1 ; tone <= REDDRAGONSM->GetLastTone() ; ++tone) 
                    if (REDDRAGONSM->IsModulated(tone)) {
                        unsigned genId(REDDRAGONSM->GetGenerator(port, tone));
                        if (genId < 20) 
                            disableGens += genId; // Record gens to disable.
                    }
                REDDRAGONModulation->SetCache(i_pin->GetInstance(), false);
            }
        BackGroundMgr &bgMgr(BackGroundMgr::get());
        for(Cosmos::BitMask::iterator bItr(disableGens.begin()); !bItr.atEnd(); ++bItr) {
            RF_GENERATOR genId(static_cast<RF_GENERATOR>(*bItr));
            auto gen = REDDRAGONHW->GetGenerator(genId);
            RFS::GENERATOR *rfsGen(gen ? gen->rfsGen() : nullptr);
            if (rfsGen) {
                RDTimer setModFalse("setModFalse"+std::to_string(num_pins), 2);
                bgMgr.waitForGenBusy(genId); // Assure generator is not running in background.
                BoolM1D mod(num_pins, false);
                REDDRAGONModulation->Write(pins1, mod); //non-blocking way to disable modulation 
            }
        }
    }
    
    // enable quiet mode
    // when activateSBC is disposed, the clock is disabled.
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_SETUP::CheckPortModuleConstraint()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// mark port modules used for source and/or measure
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_REDDRAGON_PR_SETUP::CheckPortModuleConstraint()
{
    // debug
    if (REDDRAGONDebugActive)
        REDDRAGON_DEBUG(RF_DEBUG_INFO, "CheckPortModuleConstraint()\n");

    // mark all port modules as available for source and measure
    bool used_src[REDDRAGON_SYSTEM_BRICKS][REDDRAGON_PORT_MODULES];
    bool used_msr[REDDRAGON_SYSTEM_BRICKS][REDDRAGON_PORT_MODULES];

    for (unsigned short brick = 0; brick < REDDRAGON_SYSTEM_BRICKS; brick++)
    {
        for (unsigned short module = 0; module < REDDRAGON_PORT_MODULES; module++)
        {
            used_src[brick][module] = false;
            used_msr[brick][module] = false;
        }
    }
    m_ports = 0;

    PinML pins;
    Cosmos::BitMask procPins;   
    UTL_RF_SETUP_PIN* p_pin = REDDRAGONSM->GetSetupToResolve()->FirstPin();
    while (p_pin)
    {
        // get pins and make sure the list isn't empty.  Continue if it is.
        pins = p_pin->GetPins();
        if (pins.GetNumPins())
        {
            // get internal version of the pin (and filter it by hardware type)
            utl_IPinML ipins = UTL_GetInternalPinML(pins);
            ipins.SetFilter(utl_HWAttr(REDDRAGON_DRIVER::GetRDDriver()->HWTypeREDDRAGON));

            // check for single port per port module
            utl_IPinMLIter i_pin;
            for (i_pin = ipins.Begin(utl_IPinML::Remove); !i_pin.End(); i_pin++)
                if (!procPins[i_pin->GetResource()]) //verify the pins are not processed, this is for the possible usage from the RFMUX overlay
                {
                    procPins += i_pin->GetResource(); // mark this pin as processed

                // get pin info
                RF_PORT port = (RF_PORT) (*i_pin).GetBoardChannel();

                // check if source pin
                if (p_pin->IsSource())
                {
                    // check if port module already used
                    if (used_src[REDDRAGON_BRICK_PORT(port) - +RF_BRICK_1][REDDRAGON_PORT_MOD(port) - +RF_PORT_1] && !p_pin->IsShared())
                    {
                        REDDRAGONSM->GetSetupToResolve()->SetResolved(false);
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Only one port per REDDRAGON port module can be used for sourcing", UTL_VOID, NO_SITES, "Setup", REDDRAGONSM->GetSetupToResolve()->GetSetupName(), __FILE__, __LINE__);
                        return false;
                    }

                    // mark port module as used for source
                    used_src[REDDRAGON_BRICK_PORT(port) - +RF_BRICK_1][REDDRAGON_PORT_MOD(port) - +RF_PORT_1] = true;
                }

                // check if measure pin
                if (p_pin->IsMeasure() && !m_extended)
                {

                    // if regular measure pin
                    // check if port module already used for measure
                    if (used_msr[REDDRAGON_BRICK_PORT(port) - +RF_BRICK_1][REDDRAGON_PORT_MOD(port) - +RF_PORT_1])
                    {
                        REDDRAGONSM->GetSetupToResolve()->SetResolved(false);
                            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid setup: More than one port used for measure in the same REDDRAGON port module", UTL_VOID, NO_SITES, "Setup", REDDRAGONSM->GetSetupToResolve()->GetSetupName(), __FILE__, __LINE__);
                        return false;
                    }

                    // mark port module as used for measure
                    used_msr[REDDRAGON_BRICK_PORT(port) - +RF_BRICK_1][REDDRAGON_PORT_MOD(port) - +RF_PORT_1] = true;

                    m_ports++;
                }
            }
        }
        p_pin = REDDRAGONSM->GetSetupToResolve()->NextPin();
    }
   
    // For 1-2 ports no license is required. For 3-4 ports 1 license required.
    // Greater than 4 ports 2 licenses required.
    unsigned const numLicenseRequested((m_ports > 4 ? 2 : (m_ports > 2 ? 1 : 0)));
    stgcore::Licensing::InstanceContext ctx { stgcore::Licensing::InstanceContext::Mode::PerSession };
    unsigned numHBC4License = HBC4.CheckAndAcquireLicenses(numLicenseRequested);
    if ((m_ports > 4) && (numHBC4License < numLicenseRequested)) {
        std::stringstream ss;
        ss << "Invalid setup: Not enough digitizer channels available and/or licensed.";
        ss << " This feature requires 2 HBC4 licenses.";
        ss << " " << numHBC4License << " HBC4 licenses acquired.";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, ss.str().c_str(), UTL_VOID, NO_SITES, "Setup", REDDRAGONSM->GetSetupToResolve()->GetSetupName(), 
                        "Channels Required", IntS(m_ports), "Boards Available", IntS(REDDRAGONHW->GetNumDIGs()), __FILE__, __LINE__);
        return false;
    }
    else if ((m_ports > 2) && (m_ports < 5) && (numHBC4License < numLicenseRequested)) {
        std::stringstream  ss;
        ss << "Invalid setup: Not enough digitizer channels available and/or licensed.";
        ss << " This feature requires 1 HBC4 license.";
        ss << " " << numHBC4License << " HBC4 licenses acquired.";
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, ss.str().c_str(), UTL_VOID, NO_SITES, "Setup", REDDRAGONSM->GetSetupToResolve()->GetSetupName(), 
                      "Channels Required", IntS(m_ports), "Channels Available", IntS(2), "Boards Available", IntS(REDDRAGONHW->GetNumDIGs()), __FILE__, __LINE__);
        return false;
    }

    // if we got here we are good
    return true;
}
namespace
{
    using namespace LTXC::RFSystem;
    using namespace LTXC::Core;
    class SharedRsrcHelper
    {
    public:
        static SharedRsrcHelper& get()
        {
            static SharedRsrcHelper *instance(new SharedRsrcHelper);
            return *instance;
        }
        int lookupSharedRsrcNum(const int rsrcNum)
        {
            if (rsrcNum == -1)
                return -1;

            auto itr(_rsrcNumToSharedRsrcNum.insert(std::map<int, int>::value_type(rsrcNum, 0)).first);
            if (!itr->second)
            {
                const ResourceItem &digRsrcItem(utl_PinSRec::LookupRsrcItemByUtlRsrcNum(rsrcNum));
                const HwConfigTable::InstrHelper *instrHelper(_hwConfigTable.getHelper(digRsrcItem));
                const ResourceItem &digSharedRsrcItem(instrHelper->getPrimaryRsrcItem(digRsrcItem));
                int digSharedRsrcNum(digSharedRsrcItem.getRsrcNum());
                itr->second = digSharedRsrcNum;
                
            }
            return itr->second;
        }
        SharedRsrcHelper(const SharedRsrcHelper&)            = delete; // No copies allowed
        SharedRsrcHelper &operator=(const SharedRsrcHelper&) = delete;
    private:
        SharedRsrcHelper() : _rsrcNumToSharedRsrcNum()
                            , _hwConfigTable(HwConfigTable::get())
                            {};
        std::map<int, int> _rsrcNumToSharedRsrcNum;
        const HwConfigTable &_hwConfigTable;
    };
}
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_RAVEN_PR_SETUP::ResolveMeasure()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// resolve resources used for measure (dig)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_REDDRAGON_PR_SETUP::ResolveMeasure()
{
    // debug
    if (REDDRAGONDebugActive)
        REDDRAGON_DEBUG(RF_DEBUG_INFO, "ResolveMeasure()\n");

    if (m_extended) return true;

    //iterate through pins in setup to check if any of them are for a swept measurement
    if (!REDDRAGON_DRIVER::GetRDDriver()->IsDiag() && !license_SWEPTS) {
        UTL_RF_SETUP *rfsetup(REDDRAGONSM->GetSetupToResolve());
        bool isSwept(false);
        UTL_RF_SETUP_PIN *p_pin(rfsetup->FirstPin());
        while (!isSwept && p_pin) {
            if (p_pin->GetSetupMode() == RF_MEASURE_SWEPT)
                isSwept = true;
            p_pin = rfsetup->NextPin();
        }

        if (isSwept) {
            const unsigned numLicenseNeeded(1);
            stgcore::Licensing::InstanceContext ctx { stgcore::Licensing::InstanceContext::Mode::PerSession };
            unsigned numSWEPTSLicense = SWEPTS.CheckAndAcquireLicenses(numLicenseNeeded);

            if (numSWEPTSLicense < numLicenseNeeded) {
                rfsetup->SetResolved(false);
                std::stringstream ss;
                ss << "No license found for Swept-S Measurements.";
                ss << " This feature requires 1 SWEPTS license.";
                ss << " " << numSWEPTSLicense << " SWEPTS licenses acquired.";
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, ss.str().c_str(), UTL_VOID, NO_SITES, "Property", this->GetName(), __FILE__, __LINE__);
                license_SWEPTS = false;                
                return false;
            }
            license_SWEPTS = true;
        }
    }

    int dig_num = REDDRAGONHW->GetNumDIGs();

    if (m_ports > (dig_num == 2 ? REDDRAGON_DIG_CHANNELS : REDDRAGON_DIG_CHANNELS / 2)) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid setup: Cannot resolve digitizers. More number of ports than digitizer channels", UTL_VOID, NO_SITES, "Setup", REDDRAGONSM->GetSetupToResolve()->GetSetupName(), __FILE__, __LINE__);
        return false;
    }

    SharedRsrcHelper &sharedRsrcHelper(SharedRsrcHelper::get());
    std::set<int> resourceIsUsed;

    std::map<int, int> digResourceNumToPort;

    UTL_RF_SETUP_PIN* p_pin = REDDRAGONSM->GetSetupToResolve()->FirstPin();
    while (p_pin) {

        // if digitizers needed
        if (p_pin->IsMeasure()) {

            // get pins
            PinML pins = p_pin->GetPins();

            // get internal version of the pin (and filter it by hardware type)
            utl_IPinML ipins = UTL_GetInternalPinML(pins);

            ipins.SetFilter(utl_HWAttr(REDDRAGON_DRIVER::GetRDDriver()->HWTypeREDDRAGON));
            int num_pins = ipins.GetNumPins();

            // loop pins
            utl_IPinMLIter i_pin;
            UnsignedM1D dig_resource(num_pins);
            utl_IRWUnsignedM1DIter i_dig_resource(dig_resource, i_pin);
            BoolM1D dig_path(num_pins);
            utl_IRWBoolM1DIter i_dig_path(dig_path, i_pin);


            for (i_pin = ipins.Begin(); !i_pin.End(); ++i_pin) {
                RF_PORT port = (RF_PORT) i_pin->GetBoardChannel();
                int dig_chan_index = (REDDRAGON_BRICK_PORT(port) - 1) * 4 + REDDRAGON_PORT_MOD(port) - 1;

                bool coax;
                *i_dig_resource = UTL_RF_CONNECTION_MAP::get().GetRDDIGConnectionResource(dig_chan_index, coax);
                *i_dig_path = coax;

                int digSharedRsrcNum(sharedRsrcHelper.lookupSharedRsrcNum(*i_dig_resource));
                
                //if shared resource (ex. same RF pin # in multiple sites), they will use same dig resource, dont error
                bool alreadyDoneThisPin = digResourceNumToPort.find(digSharedRsrcNum) != digResourceNumToPort.end()
                                               && digResourceNumToPort[digSharedRsrcNum] == port;
                
                // set::insert returns a pair where second is true if the insert occurred (thus it was not already in the set)
                // if the insertion didn't happen this time this resource is already in use, thus we will report an error
                // however, if pin is shared resource (same pin on multiple sites), the resource will be used by all
                // shared pins, so only throw this error if using same resource AND it's a different pin used for that resource
                if (!resourceIsUsed.insert(digSharedRsrcNum).second && !alreadyDoneThisPin)
                {
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid setup: Cannot share the DSP channel between multiple pins/sites", UTL_VOID, NO_SITES, "Setup", REDDRAGONSM->GetSetupToResolve()->GetSetupName(), __FILE__, __LINE__);
                    return false;
                }

                digResourceNumToPort[digSharedRsrcNum] = port;
                
                if (REDDRAGONDebugActive)
                    REDDRAGON_DEBUG(RF_DEBUG_INFO, "  RESOLVED: PORT=%d DIG=%d PATH=%d RES=%d\n", port, dig_chan_index, *i_dig_path, *i_dig_resource);
            }

            // add digitizer pin and path to setup
            p_pin->SetDIGPins(dig_resource, dig_path);
        }
        p_pin = REDDRAGONSM->GetSetupToResolve()->NextPin();
    }

    // return resolved status
    return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_SETUP::ResolveSource()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// resolve resources used for source (gen and awg)
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_REDDRAGON_PR_SETUP::ResolveSource(const RF_SETUP_MODE setup_mode, const RF_RESOURCE_MODE resource_mode)
{
    if (REDDRAGONDebugActive)
        REDDRAGON_DEBUG(RF_DEBUG_INFO, "ResolveSource(mode=%X, resource=%X)\n", setup_mode, resource_mode);

    bool resolveFail = false;
    RF_BRICK owner[REDDRAGON_SOURCE_GENERATORS + 1] = { RF_BRICK_NONE, RF_BRICK_NONE, RF_BRICK_NONE, RF_BRICK_NONE, RF_BRICK_NONE };

    bool split[REDDRAGON_SOURCE_GENERATORS+1][2];  //CSV; split mode needs to be based on tone #
    for (int first = 0; first < REDDRAGON_SOURCE_GENERATORS+1; ++first)
        for (int second = 0; second < 2; ++second)
                split[first][second] = false;

    UTL_RF_SETUP_PIN* pinSetup = REDDRAGONSM->GetSetupToResolve()->FirstPin();

    Cosmos::BitMask procPins; 
    while (pinSetup and !resolveFail)
    {
        // check for source bit
        if (pinSetup->GetResolved() or !pinSetup->IsSource() or pinSetup->IsNoise() or ((pinSetup->GetSetupMode() & setup_mode) == 0) or ((pinSetup->GetResourceMode() & resource_mode) == 0))
        {
            if (pinSetup->IsNoise()) pinSetup->SetResolved(true);
            pinSetup = REDDRAGONSM->GetSetupToResolve()->NextPin();

            if (REDDRAGONDebugActive) std::cout << "\tpin already resolved" << std::endl;
        }
        else
        {

            utl_IPinML pins = UTL_GetInternalPinML(pinSetup->GetPins());
            pins.SetFilter(utl_HWAttr(REDDRAGON_DRIVER::GetRDDriver()->HWTypeREDDRAGON));
            int numResources = pins.GetNumSites() * pins.GetNumPins();

            utl_IPinMLIter piter;
            UnsignedM1D awgResource[2][2];
            utl_IRWUnsignedM1DIter awgResourceIter[2][2];
            
            // map with key= [port#, mode, tone], used to populate awg resources when an RF pin has 
            // already been resolved but has duplicate entries
            std::map<std::tuple<int, int, int>, int> awgResourceMap; 

            for (RF_MODULATION_MODE mode = RF_MODULATION_I; mode <= RF_MODULATION_Q; ++mode)
            {
                for (RF_TONE tone = RF_TONE_1; tone <= pinSetup->GetLastTone(); ++tone)
                {
                    awgResourceIter[mode - RF_MODULATION_I][tone - RF_TONE_1].Install(piter);
                    awgResource[mode - RF_MODULATION_I][tone - RF_TONE_1].Resize(numResources);
                    awgResourceIter[mode - RF_MODULATION_I][tone - RF_TONE_1].Install(awgResource[mode - RF_MODULATION_I][tone - RF_TONE_1]);
                }
            }

            for (piter = pins.Begin(); !piter.End() and !resolveFail; piter++)
                if (!procPins[piter->GetResource()]) //verify the pins are not processed, this is for the possible usage from the RFMUX overlay
                {
                    procPins += piter->GetResource(); // mark this pin as processed           

                int instance = piter->GetInstance();
                RF_PORT portNo = (RF_PORT) piter->GetBoardChannel();
                RF_BRICK brickNo = REDDRAGON_BRICK_PORT(portNo);

                static std::map<std::tuple<int, RF_BRICK>, std::vector<RF_GENERATOR> > generatorPools =
                {
                    { std::make_tuple(1, RF_BRICK_1), { RF_GENERATOR_NONE, RF_GENERATOR_1, RF_GENERATOR_3, RF_GENERATOR_NONE, RF_GENERATOR_NONE } },
                    { std::make_tuple(1, RF_BRICK_2), { RF_GENERATOR_NONE, RF_GENERATOR_2, RF_GENERATOR_4, RF_GENERATOR_NONE, RF_GENERATOR_NONE } },
                    { std::make_tuple(2, RF_BRICK_1), { RF_GENERATOR_NONE, RF_GENERATOR_1, RF_GENERATOR_2, RF_GENERATOR_NONE, RF_GENERATOR_NONE } },
                    { std::make_tuple(2, RF_BRICK_2), { RF_GENERATOR_NONE, RF_GENERATOR_2, RF_GENERATOR_1, RF_GENERATOR_NONE, RF_GENERATOR_NONE } },
                };

                static std::map<RF_GENERATOR, std::vector<RF_GENERATOR> > awgGenerators =
                {
                    { RF_GENERATOR_1, { RF_GENERATOR_1, RF_GENERATOR(RF_GENERATOR_1 + 4) } },
                    { RF_GENERATOR_2, { RF_GENERATOR_2, RF_GENERATOR(RF_GENERATOR_2 + 4) } },
                    { RF_GENERATOR_3, { RF_GENERATOR_3, RF_GENERATOR(RF_GENERATOR_3 + 4) } },
                    { RF_GENERATOR_4, { RF_GENERATOR_4, RF_GENERATOR(RF_GENERATOR_4 + 4) } },
                };

                const auto& generatorPool = generatorPools[std::make_tuple(REDDRAGONHW->GetNumBricks(), brickNo)];

                std::vector<int> options = { 1, 2, 3, 4 }; //default

                // If not 0 the GetResourceOption(RF_SOURCE_CW) option changes the lookup order generators.
                // The option can be set only using RFDIAG.DefineSetup.
                // For RF_SOURCE_CW it will return requested generator for TONE_1 and distribute remaining for TONE_2 and other pins.
                // Per Denny - ignore genOpt for two tone
                if (pinSetup->GetLastTone() == RF_TONE_1)
                {
                    switch (pinSetup->GetResourceOption(RF_SOURCE_CW))
                    {
                        case 2:
                            options = std::vector<int> { 2, 1, 3, 4 };
                            break;
                        default:
                            break;
                    }
                }

                for (RF_TONE tone = RF_TONE_1; tone <= pinSetup->GetLastTone() and !resolveFail; ++tone)
                {
                    unsigned int optionNo;

                    for (optionNo = 0; optionNo < options.size() and !resolveFail; ++optionNo)
                    {
                        auto generatorNo = generatorPool[options[optionNo]];

                        if ((generatorNo != RF_GENERATOR_NONE) and m_gen_free[generatorNo] and !resolveFail)
                        {
                            auto gen = REDDRAGONHW->GetGenerator(generatorNo);
                            auto generator(gen ? gen->rfsGen() : nullptr);

                            if (generator and ((owner[generatorNo] == RF_BRICK_NONE) or ((owner[generatorNo] == brickNo) and split[generatorNo][tone])) and !resolveFail)
                            {
                                if (pinSetup->IsModulated(tone) and generator->CanModulate() and !resolveFail)
                                {
                                    auto awgChannelNo = (pinSetup->GetResourceMode() & RF_AWG_EXTERNAL) ? awgGenerators[generatorNo][1] : awgGenerators[generatorNo][0];

                                    for (RF_MODULATION_MODE mode = RF_MODULATION_I; mode <= RF_MODULATION_Q; ++mode)
                                    {
                                        int awgResource = REDDRAGONHW->GetAWGResource(awgChannelNo, mode);
                                        if (awgResource != -1 and !m_awg_reserved[REDDRAGONHW->GetAWGIndexR(awgResource)])
                                        {
                                            *awgResourceIter[mode - RF_MODULATION_I][tone] = awgResource;
                                            awgResourceMap[std::make_tuple(portNo, mode - RF_MODULATION_I, tone)] = awgResource;
                                        }
                                        else
                                        {
                                            resolveFail |= true;
                                            break;
                                        }
                                    }
                                }

                                pinSetup->SetGenerator(portNo, tone, generatorNo);
                                if (REDDRAGONDebugActive) std::cout << "Resolver: SetGenerator(port=" << portNo << ", tone=" << tone << ", generatorNo = " << generatorNo << ")" << std::endl;

                                if (tone == RF_TONE_1)
                                    REDDRAGONGenIDTone1->SetCache(instance, generatorNo);
                                else
                                    REDDRAGONGenIDTone2->SetCache(instance, generatorNo);

                                owner[generatorNo] = brickNo;
                                split[generatorNo][tone] = pinSetup->IsSplit();
                                break;
                            }
                        }
                    } // end optionNo loop
                    resolveFail |= (optionNo >= options.size());
                } // end tone loop
            } // end if procPins
            else
            {
                // if pin already resolved (happens if using shared pins, or overlay pins that map to same Reddragon pin),
                // no need to resolve again, populate awgResources UnsignedM1D with awgResourceMap values stored during resolve
                for (RF_TONE tone = RF_TONE_1; tone <= pinSetup->GetLastTone() and !resolveFail; ++tone)
                {
                    for (RF_MODULATION_MODE mode = RF_MODULATION_I; mode <= RF_MODULATION_Q; ++mode)
                    {
                        std::tuple<int,int,int> awgResourceMapKey = std::make_tuple(piter->GetBoardChannel(), mode - RF_MODULATION_I, tone);
                        if (awgResourceMap.find(awgResourceMapKey) != awgResourceMap.end())
                            *awgResourceIter[mode - RF_MODULATION_I][tone] = awgResourceMap[awgResourceMapKey];
                    }
                }
            }

            if (resolveFail)
            {
                REDDRAGONSM->GetSetupToResolve()->SetResolved(false);
                if (!pinSetup->GetResourceOption(RF_SOURCE_CW))
                    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, string("Invalid setup: Cannot resolve generators/awgs. Setup \"" + REDDRAGONSM->GetSetupToResolve()->GetSetupName() + "\".").c_str());
                return false;
            }

            if (pinSetup->GetAWGsNeeded() > 0)
            {
                pinSetup->SetAWGPins(awgResource);
            }

            pinSetup->SetResolved(true);

            // mark used generators
            if (!pinSetup->IsShared())
            {
                for (int i = 0; i <= REDDRAGON_SOURCE_GENERATORS; i++)
                {
                    m_gen_free[i] = (owner[i] == RF_BRICK_NONE);
                }
            }
        }
    }

    return true;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_SETUP::ResolveReservedResources()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// mark dsp (awg or dig) resources reserved by user
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_SETUP::ResolveReservedResources(bool& src, bool& msr)
{
    // debug
    if (REDDRAGONDebugActive)
        REDDRAGON_DEBUG(RF_DEBUG_INFO, "ResolveReservedResources()\n");

    // mark dsp resources as not reserved
    for (unsigned short i = 0; i < REDDRAGON_AWG_CHANNELS; i++)
        m_awg_reserved[i] = false;
    for (unsigned short i = 0; i < REDDRAGON_DIG_CHANNELS; i++)
        m_dig_reserved[i] = false;

    // check for reserved resources (awg or dig)
    src = false;
    msr = false;
    UTL_RF_SETUP_PIN* p_pin = REDDRAGONSM->GetSetupToResolve()->FirstPin();
    do
    {
        // measure extended mode goes to HMM driver
        if (p_pin->IsMeasure() && m_extended) continue;

        // get internal version of the pin (and filter it by hardware type)
        utl_IPinML ipins_reddragon = UTL_GetInternalPinML(p_pin->GetPins());
        ipins_reddragon.SetFilter(utl_HWAttr(REDDRAGON_DRIVER::GetRDDriver()->HWTypeREDDRAGON));
        int reddragon_pin_count = 0;
        for (utl_IPinMLIter i_pin_reddragon_iter = ipins_reddragon.Begin(); !i_pin_reddragon_iter.End(); i_pin_reddragon_iter++)
            reddragon_pin_count++;

        if (reddragon_pin_count > 0)
        {
            // resolve dsp reserved resources
            if (p_pin->GetSetupMode() == RF_SETUP_AWG || p_pin->GetSetupMode() == RF_SETUP_DIG)
            {
                // get internal version of the pin (and filter it by hardware type)
                utl_IPinML ipins = UTL_GetInternalPinML(p_pin->GetPins());
                // const char* dsp = (p_pin->GetSetupMode() == RF_SETUP_DIG ? "dighsb" : "awghsb");
                //ipins.SetFilter(utl_HWAttr(UTL_DRIVER_MANAGER::GetDriverManager()->GetHardwareType(dsp, dsp)));

                // mark channel as unavailable
                for (utl_IPinMLIter i_pin = ipins.Begin(); !i_pin.End(); i_pin++)
                {
                    // mark awg or dig as unavailable
                    if (p_pin->GetSetupMode() == RF_SETUP_DIG)
                        m_dig_reserved[REDDRAGONHW->GetDIGIndexR((*i_pin).GetResource())] = true;
                    else
                    m_awg_reserved[REDDRAGONHW->GetAWGIndexR(i_pin->GetResource())] = true;

                    // debug
                    if (REDDRAGONDebugActive)
                        REDDRAGON_DEBUG(RF_DEBUG_INFO, "  RESERVED: %s[%d]\n", (p_pin->GetSetupMode() == RF_SETUP_DIG ? "DIG" : "AWG"),
                                        (p_pin->GetSetupMode() == RF_SETUP_DIG ?
                                                                                 REDDRAGONHW->GetDIGIndexR((*i_pin).GetResource())
                                                                                                          :
                                                                                 REDDRAGONHW->GetAWGIndexR(i_pin->GetResource())));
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
    while ((p_pin = REDDRAGONSM->GetSetupToResolve()->NextPin()));
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_SOURCE_SETUP::CheckBestDSAValuesForOneAttLevel()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Checks the best choice for a single 
// TODO copied directly from Raven.  Put in support library?
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_SOURCE_SETUP::CheckBestDSAValuesForOneAttLevel (double AttLevel, double targetLevel, double * PortInDSA, double * PortOutDSA, int & bestPortIn, int & bestPortOut, double & gainDiff)
{
    double minDiff = 1000;
    double curDiff = 1000;
    int pIN = 0;
    int pOUT = 0;
    int curBestPIN = -1;
    int curBestPOUT = -1;

    const unsigned short maxCode = 127;
    const double maxDSA = 31.75;
    const double maxAtten = 31.75*2;  // max atten of both port module DSAs
    const double stepSize = 0.25;
    const double stepMult = 1.0/stepSize;

    if (AttLevel > maxAtten) //if the desired attenuation is beyond the Port Module DSAs, set both DSAs to max
    {
        gainDiff = AttLevel - maxAtten;
        bestPortIn = maxCode;
        bestPortOut = maxCode;
        return;
    }

    // find the starting point ('corner' of the table) where we will check all diag values (ex. check 31.5 + 0, 31 + 0.25, 30.5 + 0.5) by moving one
    // DSA to decrease .25 and one DSA to increase .25 in each step
    pIN = AttLevel >= maxDSA ? maxCode : AttLevel * stepMult;
    pOUT = AttLevel > maxDSA ? (AttLevel - maxDSA) * stepMult : 0;


    for (; pIN > 0; pIN--)
    {
        if (pIN < 0 || pOUT > maxCode)
            break;
        
        curDiff = fabs(targetLevel + (PortInDSA[pIN] + PortOutDSA[pOUT]));
        if (curDiff < minDiff)
        {
            minDiff = curDiff;
            curBestPIN = pIN;
            curBestPOUT = pOUT;
        }
     
        pOUT++;;
    }

    gainDiff = minDiff;
    bestPortIn = curBestPIN;
    bestPortOut = curBestPOUT;

}

//------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_SOURCE_SETUP::SetupGeneneratorConnections()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Sets up the basic switches from generator to module to support both 2tone mode and using a generator from the opposite mux
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_SOURCE_SETUP::SetupGeneneratorConnections (RF_BRICK brick, RF_MODULE mux, RF_GENERATOR generatorTone1, RF_GENERATOR generatorTone2, unsigned int numTones)
{
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    BackGroundMgr &bgMgr(BackGroundMgr::get());

    // determine port module input mode
    RF_PORT_SRC_MODE mode = (mux == RF_MODULE_1 ? RF_PORT_SRC_MODE_A : RF_PORT_SRC_MODE_B);
    REDDRAGON_MUX_MODULE *muxMod = REDDRAGONHW->GetMuxModule(brick, mux);
    if (muxMod) {
        // done later once we have final dsa value
        // REDDRAGONHW->GetMuxModule(brick, mux)->SetInput(numTones == 1 ? RF_MUX_INPUT_A : RF_MUX_2TONE, factors[i_brick].mux_dsa_in);
        muxMod->resetPort(hwc, RF_PORT_ALL); // Mux-Port output is not on background list so no need to wait.
    }

    REDDRAGON_MUX_MODULE *muxGen1Mod1 = REDDRAGONHW->GetMuxModule(REDDRAGON_BRICK_GEN(generatorTone1), RF_MODULE_1);
    if (brick != REDDRAGON_BRICK_GEN(generatorTone1) && muxGen1Mod1) {
        bgMgr.waitForModBusy(muxGen1Mod1); // wait for pending actions for module.  Set hits input we need to wait for.
        muxGen1Mod1->set(hwc, RF_MUX_OTHER_BRICK, 31.75, RF_PORT_ALL, 31.75, false, false);
        muxGen1Mod1->resetPort(hwc, RF_PORT_ALL);
    }
    if (numTones == 2) {
        // generator = REDDRAGONSM->GetGenerator(reference_port[i_brick], RF_TONE_2);
        REDDRAGON_MUX_MODULE *muxGen2Mod1 = REDDRAGONHW->GetMuxModule(REDDRAGON_BRICK_GEN(generatorTone2), RF_MODULE_1);
        if (brick != REDDRAGON_BRICK_GEN(generatorTone2) && muxGen2Mod1) {
            bgMgr.waitForModBusy(muxGen2Mod1); // wait for pending actions for module. Set hits input we need to wait for.
            muxGen2Mod1->set(hwc, RF_MUX_OTHER_BRICK, 31.75, RF_PORT_ALL, 31.75, false, false);
            muxGen2Mod1->resetPort(hwc, RF_PORT_ALL);
        }
        REDDRAGON_MUX_MODULE *muxMod2 = REDDRAGONHW->GetMuxModule(brick, RF_MODULE_2);
        if (muxMod2) {
            bgMgr.waitForModBusy(muxMod2); // wait for pending actions for module. Set hits input we need to wait for.
            muxMod2->set(hwc, RF_MUX_OTHER_MUX, 31.75, RF_PORT_ALL, 31.75, false, false);
            muxMod2->resetPort(hwc, RF_PORT_ALL);
        }
    }
    else
        //if signal is going into Port Module Input A (coming from Mux A) and we're in single tone mode,
        //always max the Mux A Input B DSA
        if (mode == RF_PORT_SRC_MODE_A) {
            REDDRAGON_MUX_MODULE *muxMod1 = REDDRAGONHW->GetMuxModule(brick, RF_MODULE_1);
            if (muxMod1) {
                bgMgr.waitForModBusy(muxMod1); // wait for pending actions for module. 
                muxMod1->setInputDSA(hwc, RF_MUX_INPUT_B, 31.75);
            }
        }
}



//------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_SOURCE_SETUP::GetDsaCombo()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Determines the DSAs to use in a source setup, retrieves and applies DSA calfactors to the 'compensation left' for source to reach the desired level
//
//
//  Output: 
//  1. mux_in_dsa_needed for both tones (determine if we need to use Mux In DSA for each tone)
//  2. SRC_FACTORS (factors to program the hardware, updates port in and DUT dsa values)
//  3. CompLeft for higher level tone (after deciding what to program the DSAS, and applying all DSA calfactors)
//  4. totalPortDSAUsed (attenuation of Port In + DUT) to be applied to compLeft of lower tone in main function
//  5. maxPortDSAAtten (used to calculate source level range min with MaxLevel. Equals maxed first port DSA if Mux In dsa not needed, or maxed DUT+PortIn DSA if Mux In DSA needed)
//
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_SOURCE_SETUP::GetDsaCombo (bool isSplitMode, bool isReferencePort, bool isVector, bool useTargetLevelHighSNR, RF_PORT port, double dsa_cal_freq, double (&frequencyPerTone)[2], 
                                                    int tones, RF_TONE higherLevelTone, RF_GENERATOR genUsed, double genLevels[2], int overlayPinResourceNum, bool (&mux_in_dsa_needed)[2], 
                                                    REDDRAGON_SRC_FACTORS& factors, double (&compLeftPerTone)[2], double &totalPortDSAUsed, double &maxPortDSAAtten)
{
     int brick = (int) REDDRAGON_BRICK_PORT(port);

     if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\t\tGetDsaCombo Brick%d, Port %d, Tone %d, HigherTone %d, Freq %f, Comp %f\n", brick, port, tones, higherLevelTone, dsa_cal_freq, compLeftPerTone[higherLevelTone]);

     double *dsas_p_out = NULL;
     double *dsas_p_in = NULL;
     double *dsas_m_in = NULL;
     double *ret_dsas_m_in_other_tone = NULL;
          
     RF_DSA path_dsa_p_in = (RF_DSA) 0;  //Initial setting of DSA
     RF_DSA path_dsa_p_out = (RF_DSA) 0; //Initial setting of DSA
     
     //port out dsa  - DSA Key 4
     if (overlayPinResourceNum != -1)
        dsas_p_out = REDDRAGONReadCalFactors->Get(REDDRAGON_SCALAR_SOURCE_DELTA_RF_DSA_GAIN, overlayPinResourceNum, 1, 4, 0, 0, 0, 0, 0, dsa_cal_freq,  true, NULL, true, NULL, overlayPinResourceNum);
     else
        dsas_p_out = REDDRAGONReadCalFactors->Get(REDDRAGON_SCALAR_SOURCE_DELTA_RF_DSA_GAIN, port, 4, 0, 0, 0, 0, 0, 0, dsa_cal_freq);
     
     unsigned short muxChoice = 0;
     unsigned short genOptChoice = 0;
     unsigned short toneChoice = 0;
     
     double REDDRAGON_DSA_MUX_ON_THRESHOLD = 50;
     
     RF_TONE lowerLevelTone = higherLevelTone == RF_TONE_1? RF_TONE_2 : RF_TONE_1;
     
     unsigned short otherToneChoice = 1;               
          
     // if two tone, it's always first mux, first tone (we calculating DSAs on main path not second), first Input DSA
     if (tones == 2)
     {
        muxChoice = 1; //for two tone, we always use mux 1 to combine signals
        if (brick == 2) muxChoice = 3;
        toneChoice = ((short) higherLevelTone) + 1; //higher level tone will be used as 1st choice
        genOptChoice = 1; //since we only use mux 1, gen opt is 1 (the first DSA in coming from mux A)
        
        //get other tone so we get mux in calfactors for the second mux in
        otherToneChoice = toneChoice == 1? 2 : 1;
        double otherFreq = frequencyPerTone[lowerLevelTone];
        
        //fetch DSA calfactors of other mux in DSA to use later
        ret_dsas_m_in_other_tone = REDDRAGONReadCalFactors->Get(REDDRAGON_SCALAR_SOURCE_DELTA_RF_DSA_GAIN, muxChoice, 1, otherToneChoice, 0, 0, 0, 0, 0, otherFreq);       
        
        if (!ret_dsas_m_in_other_tone)
        {
           UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Cal factors for Mux In DSAs not found", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
           return;
        }

     }
     else
     {
        muxChoice = (short)(brick == REDDRAGON_BRICK_GEN(genUsed) ? REDDRAGON_MUX_GEN(genUsed) : REDDRAGON_OTHER_MUX(REDDRAGON_MUX_GEN(genUsed)));
        genOptChoice = muxChoice; //if using mux two, always using GenOpt2 in Port In DSA?
        if (brick == 2) muxChoice += 2;
        toneChoice = 1; //always toneChoice 1 for single tone mode, since we use top leg of either mux A or B
     }

    //port in dsa - DSA KEY 3
    dsas_p_in = REDDRAGONReadCalFactors->Get(REDDRAGON_SCALAR_SOURCE_DELTA_RF_DSA_GAIN, REDDRAGON_IF_PORT_MODULE_NUM(port), 3, genOptChoice, 0, 0, 0, 0, 0, dsa_cal_freq);
      
    //mux in dsa - DSA KEY 1
    dsas_m_in = REDDRAGONReadCalFactors->Get(REDDRAGON_SCALAR_SOURCE_DELTA_RF_DSA_GAIN, muxChoice, 1, toneChoice, 0, 0, 0, 0, 0, dsa_cal_freq);
        
    if (!dsas_p_out || !dsas_p_in || !dsas_m_in)
    {
       UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Cal factors for DSAs not found", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
       return;
    }

    RF_DSA dsa_limit = RF_DSA_16_25_dB;
    
    double compLeft = compLeftPerTone[higherLevelTone];
      
    //if the higher level signal needs a mux dsa, hard code DUT DSA to 31.75, and P IN to 16.25 (or 10.25dBm in Split).
    //generator will be bumped up later to compensate for the over compensation (negative compLeft)
    //Also, a final check is done to be sure generator will not try to go over max, and not
    //use the mux in if that is the case.
    //this change significantly improves the SNR when making the transition to use the Mux In DSA
    
    //attenuation that would be applied with the Mux In turned on (31.75dBm Mux In, 31.75 DUT, 16.25 PortIn
    double muxIn_totalAttn = 0;
    
    muxIn_totalAttn += dsas_m_in[RF_DSA_31_75_dB]; //Mux In
    muxIn_totalAttn += dsas_p_out[RF_DSA_31_75_dB]; //DUT
    muxIn_totalAttn += (isSplitMode? dsas_p_in[RF_DSA_10_25_dB] : dsas_p_in[RF_DSA_16_25_dB]); //P IN  
    
    //Use Mux In DSA for Higher Tone if:
    if ((!isSplitMode || (isSplitMode && isReferencePort)) //not split or split and reference port (only those can make decision to use mux)
        && compLeft > REDDRAGON_DSA_MUX_ON_THRESHOLD                //compLeft passes threshold (since we only apply mux in with DUT also maxed and port in halfway there
        && (genLevels[higherLevelTone] - (compLeft + muxIn_totalAttn) < REDDRAGON_HIGH_LEVEL_THRESHOLD)) //calculated gen level would not exceed the max gen level (due to over compensation)
    {
        mux_in_dsa_needed[higherLevelTone] = true;
               
        compLeftPerTone[higherLevelTone] += muxIn_totalAttn;
        
        factors.port_dsa_out = 31.75; 

        if (isSplitMode)
            factors.port_dsa_in = 10.25;
        else
            factors.port_dsa_in = 16.25;
            
        totalPortDSAUsed += dsas_p_out[RF_DSA_31_75_dB];
        totalPortDSAUsed += (isSplitMode? dsas_p_in[RF_DSA_10_25_dB] : dsas_p_in[RF_DSA_16_25_dB]);
        
        //mux in DSA usage ON will lock reference port at this setup (DUT Max + Port In either 10.25dB or 16.25dB)
        //and move generator to get to desired level
        maxPortDSAAtten = (dsas_p_out[RF_DSA_31_75_dB] + (isSplitMode? dsas_p_in[RF_DSA_10_25_dB] : dsas_p_in[RF_DSA_16_25_dB]));

        if (tones == 2)
        {
            //check if we are to use mux in dsa for lower level tone
            double muxIn_totalAttn_lowerTone = totalPortDSAUsed + ret_dsas_m_in_other_tone[RF_DSA_31_75_dB];
            
            if (compLeftPerTone[lowerLevelTone] > muxIn_totalAttn_lowerTone
                && (genLevels[lowerLevelTone] - (compLeftPerTone[lowerLevelTone] + muxIn_totalAttn_lowerTone) < REDDRAGON_HIGH_LEVEL_THRESHOLD))
            {
                mux_in_dsa_needed[lowerLevelTone] = true;
                
                compLeftPerTone[lowerLevelTone] += ret_dsas_m_in_other_tone[RF_DSA_31_75_dB];
          
            }
        }
        
        if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\t\tFINAL DSAS USED: MuxIn[T1: %.2f, T2: %.2f] PortIn[%.2f] PortOut[%.2f], CompLeft[%.2f]\n",
                mux_in_dsa_needed[RF_TONE_1]? 31.75 : 0 , mux_in_dsa_needed[RF_TONE_2]? 31.75 : 0, factors.port_dsa_in, factors.port_dsa_out, compLeftPerTone[higherLevelTone]);

                                  
        return;
          
    }
    else if (isSplitMode && mux_in_dsa_needed[higherLevelTone]) //if not reference port in split mode, just apply the mux in and use rest of algorithm to determine DUT and Port In
    {
        compLeft += dsas_m_in[RF_DSA_31_75_dB];
    }


    double dsa_compensation = 0;
    int dsa_code = 0;
        
    
    if (isVector) //Port OUT DSA is fixed at 6db for vector
    {
        factors.port_dsa_out = (double)RF_DSA_6_00_dB / 4.0;
        
        //remove the gain from turning on 6dB on the pOut DSA
        compLeft     += dsas_p_out[RF_DSA_6_00_dB];
        totalPortDSAUsed += dsas_p_out[RF_DSA_6_00_dB];
        
        double path_gain = dsas_p_in[path_dsa_p_in];
        
        //limit for port in DSA is 16.25
        dsa_limit = RF_DSA_16_25_dB;
        
        DsaSearch approximationSearch(dsas_p_in, path_gain, true);
        approximationSearch.run(path_dsa_p_in, dsa_limit, compLeft);
        dsa_code = approximationSearch.getComparisonIndex();
        dsa_compensation = approximationSearch.getComparisonValue();

        if (isSplitMode)
        {
            //In Split Mode we have to guarantee we aren't asking for any more Gain from port
            if (dsa_code != 0)  //First code is minimum, allow it
            {                    
                if ( compLeft < (dsa_compensation))  //Forces less than, does nothing if equal to
                {
                    dsa_code --;
                    dsa_compensation = path_gain - dsas_p_in[dsa_code];
                }
            }
        }

        compLeft     -= dsa_compensation; 
        totalPortDSAUsed -= dsa_compensation;

        
//        //TODO: keep input dsa at dsa_limit for now, but might change when calibration is more accurate  
//        for (dsa_code = path_dsa_p_in[brick] ; dsa_code < dsa_limit ; ++dsa_code)
//        {
//        dsa_compensation = dsas_p_in[dsa_code] - path_dsa_gain;
//        
//        //since dsa gains are negative, check that compLeft is less than next_dsa_comp * -1
//        if (compLeft < (dsa_compensation * -1))
//        {
//            break;
//        }
//        }
        
        //compLeft += dsa_compensation;
        //totalPortDSA += dsa_compensation;
                
        if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\t\tDSA[P_OUT] USED: CODE %d (%.3f dB), CALFACTOR: %.3f\n", dsa_code, (double)dsa_code/ 4.0, dsa_compensation);
        
        factors.port_dsa_in = (double)dsa_code / 4.0;                    
    }
    else  //Not Vector
    {
        double * dsa1;
        double * dsa2;
        
        //initial code of DSA for that path (default 0)
        double path_init_code_dsa1;
        double path_init_code_dsa2;
        
        //initial value of dsa for that particular path (based off cal factors)
        double path_gain_dsa1;
        double path_gain_dsa2;        
    
        //if not using target level, we're in higher level high linearity, use port in first
        if (!useTargetLevelHighSNR)
        {
            dsa1 = dsas_p_in;
            dsa2 = dsas_p_out;
            
            path_init_code_dsa1 = path_dsa_p_in;
            path_init_code_dsa2 = path_dsa_p_out;
            
            path_gain_dsa1 = dsas_p_in[path_dsa_p_in];
            path_gain_dsa2 = dsas_p_out[path_dsa_p_out];  
            
            if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\t\t(DSA 1 = PORT IN DSA, DSA 2 = DUT DSA)\n");
        }
        else //use port out first
        {
            dsa1 = dsas_p_out;
            dsa2 = dsas_p_in;
            
            path_init_code_dsa1 = path_dsa_p_out;
            path_init_code_dsa2 = path_dsa_p_in;
            
            path_gain_dsa1 = dsas_p_out[path_dsa_p_out];
            path_gain_dsa2 = dsas_p_in[path_dsa_p_in];
                        
            if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\t\t(DSA1 = DUT DSA, DSA2 = PORT IN DSA)\n");
        }       
  
        //dut dsa limit is 31.75(max), while port in limit is 16.25 due to inconsistent calfactors at later codes
        dsa_limit = (dsa1 == dsas_p_out)? RF_DSA_31_75_dB : RF_DSA_16_25_dB;
 
        //maxPortDSAAtten is used to calculate MaxLevel Lower Limit, which is when first DSA is maxed and second DSA not yet used
        //this gives us the lowest reachable level where EVM/performance has not degraded
        maxPortDSAAtten = dsa1[dsa_limit];
        
        //if mux in DSA used, however, maxPortDSA is both DSAs max (to determine how low source can go without moving the generator)
        if (mux_in_dsa_needed[higherLevelTone])
            maxPortDSAAtten += dsa2[(dsa2 == dsas_p_out)? RF_DSA_31_75_dB : RF_DSA_16_25_dB];
        
        //** DSA1 - Loop Codes until enough attenuation
        DsaSearch approximationSearch(dsa1, path_gain_dsa1);
        approximationSearch.run(path_init_code_dsa1, dsa_limit, compLeft);
        dsa_code = approximationSearch.getComparisonIndex();
        dsa_compensation = approximationSearch.getComparisonValue();

        //remove dsa_compensation from compensation left and store the dsa value in the factors
        compLeft     -= dsa_compensation;
        totalPortDSAUsed -= dsa_compensation;

                    
        if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\t\t(DSA 1 USED: CODE %d (%.3f dB), CALFACTOR: %.3f)\n", 
            dsa_code, (double)dsa_code/ 4.0, dsa_compensation);
        
        //update factors based on results above
        if (dsa1 == dsas_p_out)
            factors.port_dsa_out = (double)dsa_code / 4.0;
        else
            factors.port_dsa_in = (double)dsa_code / 4.0;


        //** DSA2
        if (dsa_code >= dsa_limit && compLeft > .25)
        {               
           if (useTargetLevelHighSNR)
               if (REDDRAGONDebugActive) std::cout << "\t\tWarning: Target Level/ EVM Mode, ran out of DUT DSA Attenuation! Using Port In DSA Next" << std::endl;
    
            dsa_limit = (dsa2 == dsas_p_out)? RF_DSA_31_75_dB : RF_DSA_16_25_dB;
    
            DsaSearch approximationSearch(dsa2, path_gain_dsa2);
            approximationSearch.run(path_init_code_dsa2, dsa_limit, compLeft);
            dsa_code = approximationSearch.getComparisonIndex();
            dsa_compensation = approximationSearch.getComparisonValue();
            
            compLeft     -= dsa_compensation; 
            totalPortDSAUsed -= dsa_compensation;
            
            if (dsa2 == dsas_p_out)
                factors.port_dsa_out = (double)dsa_code / 4.0;
            else
                factors.port_dsa_in = (double)dsa_code / 4.0;
                   
            if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\t\tDSA 2 USED: CODE %d (%.3f dB), CALFACTOR: %.3f\n", dsa_code, (double)(dsa_code) / 4.0, dsa_compensation);
        }
        
        //DLin fix for asking too much of PA (curve resolution poor)
        //If we can help PA (by reducing attenuation asked of it) by using Port In DSA at min code, let's do that
        if (isSplitMode && useTargetLevelHighSNR) //Only Split mode & High SNR due to use model
        {
            if (factors.port_dsa_in == 0.0)  //only if we haven't already used Port In DSA
            {
                if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\tCheck if we can use Port In to help in Split: CompLeft[%.2f] PortInMin[%.2f]\n", compLeft, dsas_p_in[1]);
                if (compLeft >= -1.0*dsas_p_in[1]) //min code of Port In can help how much PA needs to attenuate
                {
                    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\t-->YES!\n");
                    factors.port_dsa_in = 0.25;    // Used the min code now for Port In DSA
                    compLeft     += dsas_p_in[1];  // Reduce compLeft by Port In[1] which makes PA lookup less attenuation
                    totalPortDSAUsed += dsas_p_in[1];  // Record
                    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\tUpdated: CompLeft[%.2f] totalPortDSAUsed[%.2f]\n", compLeft, totalPortDSAUsed);
                }
                else
                    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\t-->NOPE\n");
                
            }
        }        
       
    }  //DUT DSA Out, !isVector
    
    
    //update output compLeft for both tones
    compLeftPerTone[higherLevelTone] = compLeft;
    
    if (tones == 2)
    {
        double compLower_withPortDSAs = compLeftPerTone[lowerLevelTone] + totalPortDSAUsed;
        double muxInLowerTone = ret_dsas_m_in_other_tone[RF_DSA_31_75_dB];
        
        //Use mux in Lower Level Tone dsa if for Higher Tone if:
        if ((!isSplitMode || (isSplitMode && isReferencePort)) //not split or split and reference port (only those can make decision to use mux in)
            && compLeftPerTone[lowerLevelTone] > REDDRAGON_DSA_MUX_ON_THRESHOLD                    //compLeft needs more than the Mux In
            && (genLevels[lowerLevelTone] - (compLower_withPortDSAs + muxInLowerTone) < REDDRAGON_HIGH_LEVEL_THRESHOLD)) //calculated gen level would not exceed the max gen level (due to over compensation)
        {
            mux_in_dsa_needed[lowerLevelTone] = true;
    
            compLeftPerTone[lowerLevelTone] += muxInLowerTone;
        }
    }

    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\t\t*FINAL DSAS USED:\tMuxIn[T1: %.2f, T2: %.2f] PortIn[%.2f] PortOut[%.2f], CompLeft[%.2f]\n",
    mux_in_dsa_needed[RF_TONE_1]? 31.75 : 0 , mux_in_dsa_needed[RF_TONE_2]? 31.75 : 0, factors.port_dsa_in, factors.port_dsa_out, compLeft);

    return;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_SOURCE_SETUP::GetDSAComboDiagonal()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Uses the DSA Calfactors of the Port In and Port Out DSAs to find the combination of DSA settings that gets the
// closest possible level of attenuation desired
// TODO copied directly from Raven.  Put in support library?
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_SOURCE_SETUP::GetDSAComboDiagonal (double targetAttenuation, double * PortInDSA, double * PortOutDSA, int & pInDSAIndex, int & pOutDSAIndex, double & leftoverDiff)
{

    const unsigned short maxCode = 127;
    double nearestAttenStep;

    //if we need more attenuation than we can provide with 2 DSAs, just set them to max and exit
    double maxAttenuation = fabs(PortInDSA[maxCode] + PortOutDSA[maxCode]);

    if (targetAttenuation > maxAttenuation)
    {
        pInDSAIndex = maxCode;
        pOutDSAIndex = maxCode;
        leftoverDiff = targetAttenuation - maxAttenuation;
        return;
    }
    // If the target attenuation is less that 1/4dB, set to min and exit
    else if (targetAttenuation < .25)
    {
        pInDSAIndex = 0;
        pOutDSAIndex = 0;
        leftoverDiff = targetAttenuation;
        return;
    }

    //get closest nominal attenuation value to the desired targetAttenuation
    double flooredAtten = floor(targetAttenuation);
    double decimalValue = targetAttenuation - flooredAtten;

    if (decimalValue < .25)
        nearestAttenStep = flooredAtten;
    else if (decimalValue >= .25 && decimalValue <= .50)
        nearestAttenStep = flooredAtten + .25;
    else if (decimalValue >= .50 && decimalValue <= .75)
        nearestAttenStep = flooredAtten + .75;
    else // > .75
        nearestAttenStep = flooredAtten + 1;

    int curPIN = 0, curPOUT = 0, minPIN = 0, minPOUT = 0;
    double curDiff = 1000, minDiff = 1000;


    //call CheckBest with the nearest DSA attenuation to the target, then call it with neighboring values
    for (double j = 0; j < 0.75; j += .25)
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
    
    if (REDDRAGONDebugActive) 
        REDDRAGON_DEBUG(RF_DEBUG_INFO, "GetDSAComboDiagonal(TargetAttn=%f, Diff=%f, pIN=%d, pOut=%d)\n", targetAttenuation, leftoverDiff, pInDSAIndex, pOutDSAIndex);

}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_SOURCE_SETUP::GetSourceGain()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// returns source gain
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

double  UTL_REDDRAGON_PR_SOURCE_SETUP::GetSourceGain (const RF_PORT port, const RF_GENERATOR generator, double level,const RF_SRC_PATH path, const REDDRAGON_SRC_FACTORS& factors, 
                                                const double frequency, const RF_ADJACENT_PORT_MODULE adjacent, double* overlay_rd_tone_gain, unsigned int toneNumber, 
                                                unsigned int overlayMode, int resourceNum, BoolS& CheckForInterpolation)
{
    // debug
  if (REDDRAGONDebugActive)
    REDDRAGON_DEBUG(RF_DEBUG_INFO, "\n\tGetSourceGain(port=%d, frequency=%f, level=%f)\n", port, frequency, level);

  // calculate gain based on calfactors (if not nominal)
  const RF_NOMINAL_CAL_FACTOR nominal = REDDRAGONNominalCalFactor->GetCache();
  
  RF_SOURCE_SETUP_MODE mode = (REDDRAGONSM->GetTones() == 1 ? RF_SOURCE_SETUP_CW : RF_SOURCE_SETUP_2TONE);
  
  // if nominal mode, return sourceGain as 0.0
  double sourceGain = 0.0;
  
  RF_BRICK brick = REDDRAGON_BRICK_PORT(port);
  
  //std::cout << "Generator Passed in to GetSourceGain: " << generator << std::endl;
  
  unsigned short genOpt = (brick == REDDRAGON_BRICK_GEN(generator) ? REDDRAGON_MUX_GEN(generator) : REDDRAGON_OTHER_MUX(REDDRAGON_MUX_GEN(generator)));

  if (!(nominal & RF_SRC_PRI_REF_PATH_GAIN))
  {

    // get calfactor and return total gain //Keys:  PORT : Path          Tone      GenOpt       Level
        int levelNum = 1; // right now there is only one cal level, if this changes the cal levelNum will be based on level 
    double* src = NULL;
    double* rd_src = NULL;

    //Overlay - if using overlay pin, get overlay calfactor (ReadCalfactors::Get() call below will call overlay driver if additional params are passed in)
    if(resourceNum != -1 &&
       !(nominal & PORTEXP_NOMINAL_SRC_RF_PATH_GAIN))
    {
        if (toneNumber == 0)
        {
            src = REDDRAGONReadCalFactors->Get(REDDRAGON_SCALAR_SOURCE_PRIMARY_REFERENCE_PATH_GAIN, port, overlayMode /*1 for Mux, 2 for Split*/, path, 1/*tone num*/, levelNum, adjacent,  genOpt, 0, frequency, true, NULL, true, NULL, resourceNum, -1, CheckForInterpolation); // overlay version

            if (src)
                sourceGain = src[0];
            
            // for this CF->Get() call above that accesses the overlay getOverlayCalFactor() for source,
            // we need to manually delete this pointer to avoid memory leak, as it is a 'new double[1]' heap allocated value.
            // Usually, the pointers fetched via UTL_CAL_OBJ::Get() point directly to UTL_CAL_OBJ object memory, that gets deleted in the CAL_OBJ destructor
            //
            // this gain value, however, is a sum of the overlay source gain + the overlay user DSA set, which depends on the cached overlay user DSA value for that port
            // Perhaps the better solution would be to retrieve both overlay Cal Obj pointers- for the source gain CFs, and the user DSA CFs and compute it here,
            // but then the RD driver needs to also be aware of the overlay user DSA setting at this point
            delete[] src;
        }
           
        if (mode == RF_SOURCE_SETUP_2TONE)
        {
            rd_src = REDDRAGONReadCalFactors->Get(REDDRAGON_SCALAR_SOURCE_PRIMARY_REFERENCE_PATH_GAIN, port, path, mode + 1, genOpt, levelNum, adjacent, 0 , 0, frequency, true, NULL, true, NULL, -1, -1, CheckForInterpolation); // RedDragon version
           
            if(rd_src && overlay_rd_tone_gain)
                overlay_rd_tone_gain[toneNumber] = rd_src[0];
        }              
    }
    //normal RD use
    else
    {
        src = REDDRAGONReadCalFactors->Get(REDDRAGON_SCALAR_SOURCE_PRIMARY_REFERENCE_PATH_GAIN, port, path, mode + 1, genOpt, levelNum, adjacent, 0 , 0, frequency, true, NULL, true, NULL, -1, -1, CheckForInterpolation); // RedDragon version
        if (src)
            sourceGain = src[0];
    }

  }

    return sourceGain;                                            
}


static void rd_fill_simulate_data(FloatM2D &data, const unsigned long size)
{
  // Single pin no longer copies the data due to performance updates. Need compatibility with previous simulate behavior 
  int nsites = 0;
  const UTL::SITE *sites = UTL_SiteInfo::GetActiveSites(nsites);
  for (int ii = 0; ii < nsites; ii++)
  {
    double *sptr = NULL, *eptr = NULL;
    data[sites[ii]].GetPointers(sptr, eptr);
    if (sptr != NULL) 
    {
      unsigned long vsize = data[sites[ii]].GetSize();
      unsigned long len = vsize < size ? vsize : size;
      if (sptr != NULL)
      {
        for (unsigned int loc = 0; loc < len; loc++)
          sptr[loc] = 0.0;
      }
    }
  }
}


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_TIME_DOMAIN_READ::Read()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// reads back capture data from the digitizer
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void UTL_REDDRAGON_PR_TIME_DOMAIN_READ::ReadRaw(const PinM& pin, UTL_DSP_WAVEFORM* waveform, const UnsignedM& offset, const unsigned long size, FloatM2D& data, const short pin_index, const FloatM1D& multFact)
{
  // debug
  if (REDDRAGONDebugActive)
    REDDRAGON_DEBUG(RF_DEBUG_INFO, "ReadRaw(waveform=%s, size=%ld, single pin=%c)\n", waveform->GetName(), size, pin_index == -1 ? 'T' : 'F');

  // create M1D versions of data passed to struct
  UnsignedM1D offset_m1d(1, offset);
  UnsignedM1D size_m1d(1, size);

  // read time domain data when 1 pin only
  if (pin_index == -1)
  {
    RDTimer timerSinglePin("UTL_REDDRAGON_PR_TIME_DOMAIN_READ::ReadRawSinglePinPnts:"+std::to_string(size), 0); 
    // pass data to dsp driver
    UTL_DSP_WAVEFORM_READ_STRUCT st(UTL_DSP_WAVEFORM_READ_TASK, waveform, offset_m1d, size_m1d, data, DSP_DATA_TYPE_ALL, BoolS(false), multFact);
    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_WAVEFORM_READ, pin, st);
    if (UTL_DRIVER_MANAGER::isSimulator())
      rd_fill_simulate_data(data, size);

    // read back data from dsp driver
    REDDRAGONDSPPM->ReadProperty(UTL_DSP_PR_WAVEFORM_DATA, pin, data, UTL_VOID);
    
    if (REDDRAGONDebugActive)
      RFS::MATH::ArrayDump("  TD:RAW", data);

  }

  // read time domain data when multiple pins
  else
  {
    RDTimer timerMultiPin("UTL_REDDRAGON_PR_TIME_DOMAIN_READ::ReadRawMultiplePinsPnts:"+std::to_string(size), 0);  
    // create temporary M2D data storage
//    m_td_data.Resize(1, size);
    FloatM2DRef pin_slice = data.Slice(pin_index, pin_index);

    // pass data to dsp driver (WDSP does not support FIR application on readback, so we pass a false)
    UTL_DSP_WAVEFORM_READ_STRUCT st(UTL_DSP_WAVEFORM_READ_TASK, waveform, offset_m1d, size_m1d, pin_slice, DSP_DATA_TYPE_ALL, BoolS(false), multFact);
    REDDRAGONDSPPM->WriteProperty(UTL_DSP_PR_WAVEFORM_READ, pin, st);

    // read back data from dsp driver
    REDDRAGONDSPPM->ReadProperty(UTL_DSP_PR_WAVEFORM_DATA, pin, pin_slice, UTL_VOID);

    if (UTL_DRIVER_MANAGER::isSimulator())
      rd_fill_simulate_data(pin_slice, size);

    if (REDDRAGONDebugActive)
      RFS::MATH::ArrayDump("  TD:RAW", data[pin_index]);
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_TIME_DOMAIN_READ::BuildFIRFilter()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
bool UTL_REDDRAGON_PR_TIME_DOMAIN_READ::BuildFIRFilter(const utl_IPinMLIter i_pin, int filter_samples, int filterCombo)
{
    RDTimer timer1("UTL_REDDRAGON_PR_TIME_DOMAIN_READ::BuildFIRFilter", 0, true); // timer1 starts here
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "BuildFIRFilter(filter_samples=%d)\n", filter_samples);
    
    // pin and hardware info
    int instance = (*i_pin).GetInstance();
    RF_PORT port = (RF_PORT)(*i_pin).GetBoardChannel();
    RF_BRICK brick = REDDRAGON_BRICK_PORT(port);
    RF_MODULE module = REDDRAGON_PORT_MOD(port);
    int moduleNum = (brick - 1) * 4 + module;
    
    // load cal factors
    int num_factors = 0;
    double* p_factors = UTL_REDDRAGON_PR_READ_CALFACTORS::ReadIFFrequency(instance, port, &num_factors);
    if (p_factors)
    {
          
        // get pointer to filter M2D array
        double* finalFilterCoeff = RFS::MATH::S1DRef(REDDRAGONTimeDomainRead->_fir_filter[(*i_pin).GetSite()][(*i_pin).GetPinIndex()]);
        
        double sampleRate =  REDDRAGONSampleRate->GetCache(instance);
        double decRatio = REDDRAGONDecimationRatio->GetCache(instance);
        double rfLOOffset = REDDRAGONLOOffset->GetCache(instance);
        double ddcLO = REDDRAGONDigLOFrequency->GetCache(instance);
        double rfMeasureFreq = REDDRAGONMeasureFrequency->GetCache(instance);
        double adcClockRate = sampleRate * decRatio;
        double rfCarrier = REDDRAGONCarrier->GetCache(instance);       
        
        // key used to check if Coeffs already exist, and if not, calculate and save them in the cache for future calls
        std::tuple<double, double, int, int> key = std::make_tuple(adcClockRate, rfCarrier, filterCombo, moduleNum);
        
        // if coefficients already exist, use them
        if (REDDRAGONTimeDomainRead->coeffCache.find(key) != REDDRAGONTimeDomainRead->coeffCache.end())
        {
            double * retrievedCoeffs = REDDRAGONTimeDomainRead->coeffCache[key];
            
            //copy coefficients and fir scale
            for (int i = 0; i < filter_samples; i++)
            {
                finalFilterCoeff[i] = retrievedCoeffs[i];
            }

            double firScale = REDDRAGONTimeDomainRead->FIRscale[key];
            REDDRAGONFIRFilterScale->SetCache(instance, firScale);

        }
        else //get IF calfactors and build FIR filter coefficients
        {
        
            // build list of cal factors
            double calFrequencies[num_factors];
            double calFactors[num_factors];
            double nyquist = adcClockRate/2;
            int nyquistzone = (int)(fabs(rfLOOffset/nyquist));
            double range_first_nyquist = nyquistzone * nyquist;
            double range_second_nyquist = (nyquistzone + 1) * nyquist;
            
            for (int i = 0; i < num_factors; i++)
            {
                calFrequencies[i] = p_factors[i*2];
                calFactors[i] = p_factors[i*2 + 1];
              
                //exit early and update num_factors to remove padded 0's at the end
                if (calFrequencies[i] == 0.0)
                {
                    num_factors = i;
                    break;
                }
            }
            
            if (REDDRAGONDebugActive)
            {
                RFS::MATH::ArrayDump("  FREQUENCIES", num_factors, calFrequencies);
                RFS::MATH::ArrayDump("  FACTORS", num_factors, calFactors);
            }   
            std::vector<double> freqsnyquist;
            std::vector<double> correctionfactorsnyquist; 
            
            //remove frequencies that are not in the correct nyquist zone
    
            for(int i = 0; i < num_factors; ++i)
            {
              if(calFrequencies[i] >= range_first_nyquist && calFrequencies[i] <= range_second_nyquist)
              {
                freqsnyquist.push_back(calFrequencies[i]);
                correctionfactorsnyquist.push_back(calFactors[i]);
              }
            }
            int numFactorsInRightNyquist = freqsnyquist.size();

            if (numFactorsInRightNyquist == 0 && num_factors > 1)
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Failed to build FIR Filter: No IFF Calfactors of this filter combination fall in the nyquist zone of the given IF Frequency", UTL_VOID, NO_SITES, "IF Frequency", FloatS(rfLOOffset), "Nyquist", FloatS(nyquist), "Min Calibrated IF Freq", FloatS(calFrequencies[0]), "Max Calibrated IF Freq", FloatS(calFrequencies[num_factors - 1]),  __FILE__, __LINE__);
                return false;
            }
            else
                num_factors = numFactorsInRightNyquist;

            if(freqsnyquist.size()%2)
            {
              num_factors = freqsnyquist.size() - 1;
              freqsnyquist.resize(freqsnyquist.size() - 1);
              correctionfactorsnyquist.resize(correctionfactorsnyquist.size() - 1);
            }
            if(nyquistzone%2)
            {
              std::reverse(freqsnyquist.begin(), freqsnyquist.end());
              std::reverse(correctionfactorsnyquist.begin(), correctionfactorsnyquist.end());
            }
    
            //Compute alias frequencies
            for(int i = 0; i < num_factors; ++i)
            {
              freqsnyquist[i] = ((int)(freqsnyquist[i]/nyquist)%2) ? (range_second_nyquist - fabs(freqsnyquist[i])) : (fabs(freqsnyquist[i]) - range_first_nyquist);
            } 

            bool buildSuccess = (num_factors > 0) && RFS::MATH::BuildFilterCoefficients(freqsnyquist, correctionfactorsnyquist, num_factors, adcClockRate, decRatio, ddcLO, rfLOOffset, filterCombo, finalFilterCoeff, filter_samples - 1);
            
            //if build coeffs failed for any reason (or using sim with no calfactors), exit now instead of saving cache with bad coefficients, any error is given in MATH::BuildFilterCoeff
            if (!buildSuccess)
                return false;

            //add a 0 to the last element since algorithm generates 1 less tap
            finalFilterCoeff[filter_samples - 1] = 0;
        
            //normalize coefficients so that max value is slightly less than 1 to fit with digitizer limit of [-1, 1)        
            //first, find the largest coefficient
            double maxCoeff = -100;
            for (int i = 0; i < filter_samples; i++)
            {
                if (finalFilterCoeff[i] > maxCoeff)            
                    maxCoeff = finalFilterCoeff[i];
            }
            // divide by 1 LSB worth of scale factor to avoid hitting upper limit of digitizer FIR Filter coefficient (1.0)
            const double LSB_VALUE = .9999; //equivalent of 1 - (1 / pow(2, 16)), should be 0.999984741, but that error'ed in a tester one time claiming it was 1.0
            maxCoeff = maxCoeff / LSB_VALUE;
            
            // then divide all coefficients by that max value so that the largest coefficient is slightly less than 1, and the others are scaled around it
            for (int i = 0; i < filter_samples; i++)
            {
                finalFilterCoeff[i] = finalFilterCoeff[i] / maxCoeff;
            }
            
            //calculate and store this FIR Filter Scale calfactor to apply to the measurement during Read()
            double cf_FIR_filter_scale = 20.0 * log10(maxCoeff);
            REDDRAGONFIRFilterScale->SetCache(instance, cf_FIR_filter_scale);
            
            /*std::cout << "-----------------\nCoefficients post scaling" << std::endl;
            for (int i = 0; i < filter_samples; i++)
            {
                std::cout << "i= " << i << ", Value = " << finalFilterCoeff[i] << std::endl;
            }
            
            std::cout << "\n\nMax Coefficient " << maxCoeff << std::endl;
            std::cout << "Scale Factor " << cf_FIR_filter_scale << std::endl;*/
            
            
            //save calfactors in map for future runs, along with filter scale
            REDDRAGONTimeDomainRead->coeffCache[key] = new double[filter_samples];
            for (int i = 0; i < filter_samples; i++)
            {
                REDDRAGONTimeDomainRead->coeffCache[key][i] = finalFilterCoeff[i];
            }
            REDDRAGONTimeDomainRead->FIRscale[key] = cf_FIR_filter_scale;
            
               
            if (REDDRAGONDebugActive)
            {              
                RFS::MATH::ArrayDump("  FIR", filter_samples, finalFilterCoeff);
            }
        
            //debug- if using that environment variable, generate files for plotting FIR FreqResponse vs IFF Calfactors
            if (getenv("RF_DEBUG_FIRFILTER"))
            {
                RFS::MATH::FirFilterDebug(finalFilterCoeff, filter_samples, sampleRate * decRatio, correctionfactorsnyquist, freqsnyquist, num_factors, port, rfMeasureFreq);
            }
        
        } // end else coeffCache.find()
        
        //if got here, successful FIR filter built or retrieved
        return true;

  } //end if p_factors
  
  //if !p_factors
  return false;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_TIME_DOMAIN_READ::~UTL_REDDRAGON_PR_TIME_DOMAIN_READ()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
UTL_REDDRAGON_PR_TIME_DOMAIN_READ::~UTL_REDDRAGON_PR_TIME_DOMAIN_READ()
{
    RDTimer timer1("~UTL_REDDRAGON_PR_TIME_DOMAIN_READ(delete FIR filter)", 0, true); // timer1 starts here
	//delete FIR filter coefficient cache memory
	std::map<std::tuple<double, double, int, int>, double *>::iterator it = coeffCache.begin();
	while (it != coeffCache.end())
	{
        if (it->second)
            delete[] it->second;
	}

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_SOURCE_SETUP::GetPaDigiPotCode()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Determines the PA digipot code based on passed in Compensation
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double UTL_REDDRAGON_PR_SOURCE_SETUP:: GetPaDigiPotCode(const RF_PORT port, double freq, double compensation_left, double pa_op, unsigned short &pa_code, double &pa_compensation)
{

    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\n\tGetPaDigiPotCode(compensation_left=%.3f, pa_op=%.3f)\n", compensation_left, pa_op);

    pa_compensation = 0.0;
    pa_code = SRC_PA_REF_CODE;

    // get all pa calfactors
    int num_levels = SRC_PA_LVL_SZ;
    const double *levels = SRC_PA_CAL_LVLS;
    
    unsigned short index = 0;
    for (index = 0; index < num_levels; ++index)
    {
        if (pa_op <= levels[index])
        {
            break;
        }
    }
    
    bool use2PaCurves = ((index > 0) && (index < num_levels));

    if (index >= num_levels)
    {
        index = num_levels - 1;
    }

    if (REDDRAGONDebugActive)
    {
        REDDRAGON_DEBUG(RF_DEBUG_INFO, "\t\tPORT=%d COMP=%f INDEX=%d  PA_OP=%f\n", port, compensation_left, index, pa_op);
    }

    //PA calfactors are level indexed and 1 based
    double* pa1 = REDDRAGONReadCalFactors->Get(REDDRAGON_SCALAR_SOURCE_DELTA_RF_PA_GAIN, port, index + 1, 0, 0, 0, 0, 0, 0, freq);
    double* pa2 = pa1;

    if (use2PaCurves)
    {
        pa2 = REDDRAGONReadCalFactors->Get(REDDRAGON_SCALAR_SOURCE_DELTA_RF_PA_GAIN, port, index, 0, 0, 0, 0, 0, 0, freq);
    }
    if (pa1 && pa2)
    {
        unsigned short pa_max_code = SRC_PA_REF_CODE; //0xC0; //Use the reference code as the upper bound on search

        //Re-write the search algorithim
        //  1.) Determine the interpolated calfactor array (y=mx+b) performed in Linear MAG
        //  2.) Search for target based on a min of normalized squares array... ( (ary-targ)*(ary-targ) )
        double x1 = 0.0, x2 = 0.0;
        double m = 0.0, b = 0.0;
        double interpXlin = pow(10.0, pa_op / 10.0);
        double calFactor = 0.0;
        double calFactorDelta = 0.0;
        double minCalFactorDelta = DBL_MAX;
        
        x1 = pow(10.0, levels[index] / 10.0);  // mW work in linear terms
        // if (index != 0)
        if (use2PaCurves)
        {
            x2 = pow(10.0, levels[index - 1] / 10.0);
        }
        else
        {
            x2 = x1;
        }
        double deltaX = x2 - x1;
        
        for (unsigned short i = SRC_PA_MIN_CODE; i <= pa_max_code; ++i)
        {
            double y1 = pow(10.0, pa1[i] / 10.0); // dBm to mW
            double y2 = pow(10.0, pa2[i] / 10.0); // dBm to mW
            
            if (deltaX != 0.0) // Watch for division by zero
            {
                // This is the expected case
                m = (y2 - y1) / deltaX;
            }
            else
            {
                m = 0.0;
            }
            b = y2 - (x2 * m);

            calFactor = 10.0 * log10((m * interpXlin) + b); // Back to dBm
            calFactorDelta = fabs(calFactor + compensation_left);

            if (calFactorDelta < minCalFactorDelta)
            {
                minCalFactorDelta = calFactorDelta;
                pa_compensation = calFactor;
                pa_code = i;
            }

            //if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "m %f  b %f  interpX %f levelX %f\n", m, b, interpXlin , expected_level[i_port]);
            //if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "%d %f  %f  %f  %f\n", pa_code, pa1[pa_code], pa2[pa_code], interpCf[pa_code] , cfNormAry[pa_code]);
        }
        
        compensation_left += pa_compensation;
        
        if (REDDRAGONDebugActive)
        {
            REDDRAGON_DEBUG(RF_DEBUG_INFO, "\t\tPORT=%d PA=%f (%02X) REMAIN=%f\n", port, -pa_compensation, pa_code, compensation_left);
        }
    }
    else if (!using_sim)
    {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid scalar source PA Split Mode calfactor", UTL_VOID, NO_SITES, "Property", GetName(), __FILE__, __LINE__);
        return 0.0;
    }
    
    return compensation_left;

}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// UTL_REDDRAGON_PR_SOURCE_SETUP::GetGenCorrection()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// Gets the secondary 'Gen Correction' calfactor that compensates for the lack of linearity when using the R&S generators
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
double UTL_REDDRAGON_PR_SOURCE_SETUP::GetGenCorrection (const RF_BRICK brick, const RF_GENERATOR generator, const RF_SRC_PATH path, const double genLevel, const double frequency)
{
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\n\tGetGenCorrection(brick=%d, gen = %d, path = %d, gen level=%.2f, freq=%.2f)\n", brick, generator, path, genLevel, frequency);

    //This Key is which source generator # is being used in the system:
    //  If  Odd Brick: Gen1 = Key #1, Gen3 = Key #2
    //  If Even Brick: Gen2 = Key #1, Gen4 = Key #2
    //  If Dual Brick: Gen1 = Key #1, Gen2 = Key #2
    unsigned short genSelectionKey = generator;
    
    if(REDDRAGONHW->GetNumBricks() == 2)
        genSelectionKey = generator;
    else
        genSelectionKey = REDDRAGON_MUX_GEN(generator);
        
    int genLevelKey = LEVEL_KEY(genLevel);
       
    if (REDDRAGONDebugActive) REDDRAGON_DEBUG(RF_DEBUG_INFO, "\tREDDRAGONReadCalFactors->Get genSelectionKey=%d\tpath=%d\tgenLevelKey=%d \tfreq=%3f\n", genSelectionKey, path, genLevelKey, frequency);
    
    double* genErr = REDDRAGONReadCalFactors->Get(REDDRAGON_SCALAR_SOURCE_DELTA_RF_GEN_GAIN, int(genSelectionKey), path, genLevelKey, 0, 0, 0,  0, 0, frequency);
    
    if (genErr)
        return genErr[0];       
    else
        return 0.0;
}


