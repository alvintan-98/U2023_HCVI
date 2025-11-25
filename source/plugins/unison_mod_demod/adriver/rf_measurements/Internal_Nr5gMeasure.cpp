// Copyright Cohu 2023
#include "Internal_Nr5gMeasure.h"

#include <algorithm>
#include <map>
#include <vector>

#include <boost/optional.hpp>

#include <Unison.h>
#include "MeasurementSupport.h"
#include "dev/UnisonErrors.h"
#include "UTL_ModDemod.h"


constexpr bool MEAS_DEBUG_TAGS = false;


namespace UTL
{
namespace APPS
{

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//                  Internal_Nr5gMeasure
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    /////////////////////////////// Basic function Nr5g ///////////////////////////////////
    Internal_Nr5gMeasure::~Internal_Nr5gMeasure()=default;
    
    Internal_Nr5gMeasure::Internal_Nr5gMeasure(const std::string& measureName) :
        Internal_BaseMeasure(measureName),
        m_simData(UTL_VOID),
        m_waveformName(boost::none), 
        
        m_channelBandwidth(NR5G_BANDWIDTH::NR5G_BW_100MHZ),
        m_dmrsAddPos(1),
        m_dmrsConfiguration(NR5G_DMRS_CONFIG::NR5G_DMRS_CONFIG_TYPE1),
        m_dmrsDuration(NR5G_DMRS_DURATION::NR5G_DMRS_SINGLE_SYMBOL),
        m_dmrsPosition(NR5G_DMRS_TYPEA_POS::NR5G_DMRS_POS2),
        m_frequencyRange(NR5G_FREQ_RANGE::NR5G_FR1),
        m_numerology(NR5G_NUMEROLOGY::NR5G_30KHZ_SCS),
        m_puschMappingType(NR5G_PUSCH_MAPPING_TYPE::NR5G_PUSCH_TYPEA),
        m_transformPrecoding(NR5G_TRANSFORM_PRECODING::TRANSFORM_PRECODING_ON), 
        
        m_dcCorrection(NR5G_DC_CORRECTION::DC_CORRECTION_OFF),
        m_resampleMode(ResamplingMode::RESAMPLE_REFERENCE),  // Corina: should we have it like Nr5gCalc: DOWNSAMPLE
        m_syncMode(NR5G_SYNC_MODE::NR5G_FREE_RUN),
        m_debugFlag(0),
        
        m_demodTimeGate(),
        m_aclrTimeGate(),
        
        m_measEvm(false),
        m_measNrAclr(false),
        m_measUTRA1(false),
        m_measUTRA2(false),
        
        m_enableTimeDomain(false),
        m_enableConstellation(false),
        
        m_refSampleRate(0.0),
        m_refArrayCache()
     {
     }
     
     
     
    void Internal_Nr5gMeasure::InitializeDerived()
    {
        m_simData.Clear();
        m_waveformName = boost::none;     
            
        m_channelBandwidth = NR5G_BANDWIDTH::NR5G_BW_100MHZ;
        m_dmrsAddPos = 1;
        m_dmrsConfiguration = NR5G_DMRS_CONFIG::NR5G_DMRS_CONFIG_TYPE1;
        m_dmrsDuration = NR5G_DMRS_DURATION::NR5G_DMRS_SINGLE_SYMBOL;
        m_dmrsPosition = NR5G_DMRS_TYPEA_POS::NR5G_DMRS_POS2;
        m_frequencyRange = NR5G_FREQ_RANGE::NR5G_FR1;
        m_numerology = NR5G_NUMEROLOGY::NR5G_30KHZ_SCS;
        m_puschMappingType = NR5G_PUSCH_MAPPING_TYPE::NR5G_PUSCH_TYPEA;
        m_transformPrecoding = NR5G_TRANSFORM_PRECODING::TRANSFORM_PRECODING_ON; 
        
        m_dcCorrection = NR5G_DC_CORRECTION::DC_CORRECTION_OFF;
        m_resampleMode = ResamplingMode::RESAMPLE_REFERENCE;  // Corina: should we have it like Nr5gCalc: DOWNSAMPLE
        m_syncMode = NR5G_SYNC_MODE::NR5G_FREE_RUN;
        m_debugFlag = 0;
        
        m_demodTimeGate = TimeGateSettings();
        m_aclrTimeGate  = TimeGateSettings();
        
        m_measEvm = false;
        m_measNrAclr = false;
        m_measUTRA1 = false;
        m_measUTRA2 = false;
        
        m_enableTimeDomain      = false;
        m_enableConstellation   = false;
        
        m_refSampleRate = 0.0;
        m_refArrayCache.Clear();
    }     
    
    bool Internal_Nr5gMeasure::isAnyMeasEnabled()
    {
        bool result = false;
        result = m_measPower || m_measEvm 
                || m_measNrAclr || m_measUTRA1 || m_measUTRA2      // we should have only actual measurements enabled. Enable Constellation is not a  measurement per say. However, Retrieving the time domain is a posibility without running other measurements. 
                || m_enableTimeDomain || m_enableConstellation;
        return result;
    }
    
    bool Internal_Nr5gMeasure::ValidateSetup()
    {
        bool status = true;
        
        if (!isAnyMeasEnabled() )
        {
            UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "Nr5gRFMeasurement::ValidateSetup::Error::All measurements are disabled!", UTL_VOID, NO_SITES,  m_measurementId,  __FILE__, __LINE__);
            status = false;
            return status;
        }
        
        if(m_Pins == UTL_VOID)
        {
            UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "Nr5gRFMeasurement::ValidateSetup::Error::The pins have not been set!", UTL_VOID, NO_SITES,  m_measurementId,  __FILE__, __LINE__);

            status = false;
        }
        
        if (m_signalPeriod == 0)
        {
            UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "Nr5gRFMeasurement::ValidateSetup::Error::Capture period can not be 0!", UTL_VOID, NO_SITES,  m_measurementId,  __FILE__, __LINE__);

            status = false;
        }

        return(status);
    }
    
    void Internal_Nr5gMeasure::PrepareAclr()
    {
        if(MEAS_DEBUG_TAGS) { std::cout<<"Trace: PrepareAclr()"<<std::endl; }
        
        //If the user hasn't set a duration for the aclr measurement, then default to the entire capture    
        m_aclrTimeGate.SetTimeGate(0.0, m_signalPeriod, OVERWRITE::TRY);
    }
    
    void Internal_Nr5gMeasure::PrepareDemodulation()
    {
        if(MEAS_DEBUG_TAGS) { std::cout<<"Trace: PrepareDemodulation()"<<std::endl; }
            
        //If the user hasn't set a duration for the demod measurement, then default to the entire capture    
        m_demodTimeGate.SetTimeGate(0.0, m_signalPeriod, OVERWRITE::TRY);
        
    }
    
    int Internal_Nr5gMeasure::Nr5gBandwidthToTableIndex(const NR5G_BANDWIDTH bandwidth)
    {
        int idx = 6;    // 15
        if( m_frequencyRange == NR5G_FREQ_RANGE::NR5G_FR1)
        {
            switch(bandwidth)
            {
            case(NR5G_BW_5MHZ):
                idx = 0;
                break;
            case(NR5G_BW_10MHZ):
                idx = 1;
                break;
            case(NR5G_BW_15MHZ):
                idx = 2;
                break;
            case(NR5G_BW_20MHZ):
                idx = 3;
                break;
            case(NR5G_BW_25MHZ):
                idx = 4;
                break;
            case(NR5G_BW_30MHZ):
                idx = 5;
                break;
            case(NR5G_BW_35MHZ):
                idx = 6;
                break;
            case(NR5G_BW_40MHZ):
                idx = 7;
                break;
            case(NR5G_BW_45MHZ):
                idx = 8;
                break;
            case(NR5G_BW_50MHZ):
                idx = 9;
                break;
            case(NR5G_BW_60MHZ):
                idx = 10;
                break;
            case(NR5G_BW_70MHZ):
                idx = 11;
                break;
            case(NR5G_BW_80MHZ):
                idx = 12;
                break;
            case(NR5G_BW_90MHZ):
                idx = 13;
                break;
            case(NR5G_BW_100MHZ):
                idx = 14;
                break;
            default:
                UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "Nr5gRFMeasurement::Nr5gBandwidthToTableIndex: ERROR invalid NR5G bandwidth", UTL_VOID, NO_SITES,IntS(static_cast<int>( bandwidth)),  __FILE__, __LINE__);
            };
        }else       // TODO : FR2 has not been implemented.
            {
                 UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "Nr5gRFMeasurement::Nr5gBandwidthToTableIndex: ERROR invalid NR5G frequency range and bandwidth ", UTL_VOID, NO_SITES,IntS(static_cast<int>( bandwidth)),  __FILE__, __LINE__);
            }
    
        return(idx);
    }
    
    void Internal_Nr5gMeasure::DetermineSamplingParameters() 
    {
        using measType = RfMeasureConstants::Nr5GFR1MeasurementType;
        
        auto getDecimation = [this](measType type, NR5G_BANDWIDTH bandwidth) 
        {   if ( !GetSpectrumOptimizationEnabled() )    // if spectrum optimization was enabled, use the lower sample rate while also optimizing the spectrum ! ! ! 
                { return RfMeasureConstants::Nr5GFR1Decimation1966p08[static_cast<int>(type)][ static_cast<int>(Nr5gBandwidthToTableIndex(bandwidth))];
                }
            else
                { return RfMeasureConstants::Nr5GFR1DecimationOpt1966p08[static_cast<int>(type)][ static_cast<int>(Nr5gBandwidthToTableIndex(bandwidth))];
                }
        };
        
        m_converterRate = 1966.08e6;
        
#if 1
        if (!isAnyMeasEnabled() )
        {
            UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "Nr5gRFMeasurement::ValidateSetup::Error::All measurements are disabled!", UTL_VOID, NO_SITES,  m_measurementId,  __FILE__, __LINE__);
            return;
        }
        
        std::vector<int> possibleDecimation;
        possibleDecimation.reserve(static_cast<int>(measType::numelements));

        if( m_enableConstellation ) possibleDecimation.push_back(getDecimation(measType::EVM,   m_channelBandwidth));
        if( m_enableTimeDomain ) possibleDecimation.push_back(getDecimation(measType::EVM,   m_channelBandwidth));
        if( m_measPower     ) possibleDecimation.push_back(getDecimation(measType::POWER,   m_channelBandwidth)); 
        if( m_measEvm       ) possibleDecimation.push_back(getDecimation(measType::EVM,     m_channelBandwidth));
        if( m_measNrAclr    ) possibleDecimation.push_back(getDecimation(measType::NRACLR,  m_channelBandwidth));
        if( m_measUTRA1     ) possibleDecimation.push_back(getDecimation(measType::UTRA1,   m_channelBandwidth));
        if( m_measUTRA2     ) possibleDecimation.push_back(getDecimation(measType::UTRA2,   m_channelBandwidth));


        m_decimation = *std::min_element(possibleDecimation.begin(), possibleDecimation.end()); 
        m_sampleRate = m_converterRate/m_decimation;
            
        m_numSamples = static_cast<int>(round(m_signalPeriod * m_sampleRate));
        
        if(m_measPower)
        {
            m_powerDecimation = getDecimation(measType::POWER, m_channelBandwidth);
            
            double decv = static_cast<double>(m_powerDecimation)/static_cast<double>(m_decimation);
            m_powerDecimation = static_cast<int> (decv);
            if(decv<1) m_powerDecimation = 1;
            if(decv>4) m_powerDecimation = 4;  // TODO(jkondel) This is a WDSP restriction. Needs to be removed from here somehow
        }
        
#endif           
    
    }
    
    void Internal_Nr5gMeasure::PrepareCalcs()
    {
    
        if(MEAS_DEBUG_TAGS) { std::cout<<"Trace: PrepareCalcs()"<<std::endl; }
        
        boost::optional<RfModulation::RfWaveformInfo> wave(boost::none);
        if(m_waveformName) { wave = RfModulation::RfWaveformInfo(*m_waveformName); }
        //Setup the calcs for each pin in the list
        for(PinMLIter iter = m_Pins.Begin();!iter.End();++iter)
        {
            Nr5gCalc calcObj (m_measurementId, *iter);
            calcObj.SignalSetSampleRate(m_sampleRate);
            
            if(m_waveformName)
            {
//                std::cout<< " Internal_Nr5gMeasure::PrepareCalcs() if m_waveformName: " <<std::endl;
                calcObj.DemodLoadReferenceData(*wave);
//                calcObj.Print();
            }else 
            {
//                std::cout<< "No waveform, load from a cache array: " <<std::endl;
                if(m_refArrayCache.GetSize() > 0)
                calcObj.DemodLoadReferenceData(m_refArrayCache, m_refSampleRate, true);
            }
            m_refArrayCache.Resize(0);
            
            calcObj.SignalSetChannelBandwidth(m_channelBandwidth);
            calcObj.SignalSetDmrsAddPos(m_dmrsAddPos);
            calcObj.SignalSetDmrsConfiguration(m_dmrsConfiguration);
            calcObj.SignalSetDmrsDuration(m_dmrsDuration);
            calcObj.SignalSetDmrsPosition(m_dmrsPosition);
            calcObj.SignalSetFrequencyRange(m_frequencyRange);
            calcObj.SignalSetNumerology(m_numerology);
            calcObj.SignalSetPuschMappingType(m_puschMappingType);
            if ( m_transformPrecoding == NR5G_TRANSFORM_PRECODING::TRANSFORM_PRECODING_ON )
            {
                calcObj.SignalSetTransformPrecodingEnabled(true);
            }else
            {
                calcObj.SignalSetTransformPrecodingEnabled(false);
            }
            
            calcObj.DemodSetDcOffsetCorrection( m_dcCorrection == NR5G_DC_CORRECTION::DC_CORRECTION_ON);
            calcObj.DemodSetResamplingMode(ConvResampleModes(m_resampleMode));
            calcObj.DemodSetSyncMode(m_syncMode);
            calcObj.DemodSetDebugFlag(m_debugFlag);
            
            calcObj.DemodEnable(m_measEvm);
            calcObj.DemodEnableEvmResult(m_measEvm);
            
            // If measureEvm was not enabled, but, the constellation result was enabled, we should be able to retrieve the constellation result:
            if ( ( m_measEvm == false) && ( m_enableConstellation == true ) )
            {   
                calcObj.DemodEnable(true);
                
            }
            calcObj.DemodEnableConstellationResult(m_enableConstellation);      // TODO(jkondel):: Need a user control over this
            
            calcObj.DemodEnableTimeDomainResult(m_enableTimeDomain);        
            
            IntM demodStartOffset = MATH.Round(m_demodTimeGate.startTime * m_sampleRate);
            IntS demodAnalysisSamples = MATH.Round(m_demodTimeGate.duration*m_sampleRate);
            calcObj.DemodSetCalcSamples(demodAnalysisSamples);  
            calcObj.DemodSetOffsetSamples(demodStartOffset);
            
            // ACLR : 
            calcObj.AclrEnableNr(m_measNrAclr);
            calcObj.AclrEnableUTRA1(m_measUTRA1);
            calcObj.AclrEnableUTRA2(m_measUTRA2);
            
            IntM aclrStartOffset = MATH.Round(m_aclrTimeGate.startTime * m_sampleRate);
            IntS aclrAnalysisSamples = MATH.Round(m_aclrTimeGate.duration*m_sampleRate);
            
            calcObj.AclrSetCalcSamples(aclrAnalysisSamples); 
            calcObj.AclrSetOffsetSamples(aclrStartOffset);
            
            calcObj.DemodEnableSpectrumOptimization( GetSpectrumOptimizationEnabled() );
            
        }

        m_results.StoreResults(m_measurementId, m_Pins);
        if (GetDataTimeout()>0)     // if the user set a data time out for the results, we set it
        {
            for(PinMLIter iter = m_Pins.Begin();!iter.End();++iter)
            {
                auto ptr = m_results.get(*iter);
                ptr->SetDataTimeOut(GetDataTimeout());
            }
        }

    }
    
    void Internal_Nr5gMeasure::StartCalcs()
    {

//        std::cout<< "StartCalcs:: before CheckOverrange() " <<std::endl;
        CheckOverrange();
//        std::cout<< "StartCalcs:: before captureTime " <<std::endl;
        BoolM1D captureTimeout = RF.Wait(m_Pins);

        if (captureTimeout.AnyEqual(true))
        {
            UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Nr5gRFMeasurement::StartProcessing:: Measurement Timed Out!", UTL_VOID, NO_SITES, m_measurementId, __FILE__, __LINE__);
        }

        // TODO(jkondel): This can be improved by re-implemeing the StartCalcs with a PinML interface
        for (PinMLIter iter = m_Pins.Begin(); !iter.End(); ++iter)
        {
            Nr5gCalc calcObj(m_measurementId, *iter);
            
//            std::cout<< "AfterCalc object created :  " <<std::endl;
//            std::cout<< "m_measurementId " << m_measurementId << "  *iter " << *iter << std::endl; 
            if(MEAS_DEBUG_TAGS)
            {   calcObj.Print();    
            }

            VSA.HW.StartCalcs(calcObj, m_calibrationMode, m_simData);
        }
    }
        
    void Internal_Nr5gMeasure::Prepare()
    {         
        PrepareAclr();
        PrepareDemodulation();
        PreparePower();
        DetermineSamplingParameters();
        const auto valid = ValidateSetup();
        if(!valid)
            return;
        PrepareCalcs();
        PrepareHardware();
        
        if(MEAS_DEBUG_TAGS) { std::cout<<"Create SimData"<<std::endl; }
        if(m_waveformName)   
            RfSupportUtility::CreateSimData(*m_waveformName, m_sampleRate,m_signalPeriod,m_simData, m_simPower);
        else
            RfSupportUtility::CreateSimData(m_sampleRate,m_signalPeriod,m_simData, m_simPower);
        
        m_state = MEASURE_STATE::PREPARED;
        
    }   
    
    void Internal_Nr5gMeasure::StartProcessing()
    {
        if(m_state == MEASURE_STATE::STARTED)
        {
            m_state = MEASURE_STATE::DONE;
            BoolM1D captureTimeout = RF.Wait(m_Pins);

            // If user calls WaitForCapture they can retrieve and handle timeouts without error. 
            // Otherwise we can assume they are not expecting a timeout so we can throw an error if we catch it internally
            if (captureTimeout.AnyEqual(true))
            {
                UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "Nr5gRFMeasurement::StartProcessing:: Measurement Timed Out!", UTL_VOID, NO_SITES, m_measurementId, __FILE__, __LINE__);
            }
            
        }
        
        if(m_state != MEASURE_STATE::DONE)
        {
                UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "Nr5gRFMeasurement::StartProcessing::ERROR::The capture has not been started. Please be sure to call StartMeasurement before calling StartProcessing", UTL_VOID, NO_SITES, m_measurementId,  __FILE__, __LINE__);
        }
        
        m_state = MEASURE_STATE::PROCESSING;
    
        CheckOverrange();
        StartCalcs();
        StartProcessingPower();
    }
    
    
    void Internal_Nr5gMeasure::StartProcessing(const PinM& pin, const FloatS& sampleRate, const FloatM1D& timeDomain)
    {
        m_state = MEASURE_STATE::PROCESSING;
        FloatM1D localTimeDomain = timeDomain;

        if(sampleRate != m_sampleRate)
        {
            Channelizer myChan(sampleRate, true, 0.0);
            myChan.AddChannel(0.0, m_sampleRate, m_sampleRate);
            myChan.Channelize(localTimeDomain);
            myChan.RetrieveTimeDomain(0, localTimeDomain);
            localTimeDomain/=localTimeDomain.GetSize();
        }

        Nr5gCalc calcObj(m_measurementId, pin);
        VSA.HW.StartCalcs(calcObj, localTimeDomain, m_sampleRate, true);
    }
        
    void Internal_Nr5gMeasure::SignalLoadReferenceData(const RfModulation::RfWaveformInfo &waveformInfo)
    {
        m_waveformName = waveformInfo.GetWaveId();  //reference data is extracted in calc, only need to save name to pass to calc in prepare
                                                    
    }
    
    void Internal_Nr5gMeasure::SignalLoadReferenceData(const FloatM1D &refArray, const FloatS &refSampleRate, const BoolS &forceReload)
    {
        if(forceReload)
        {
            m_refArrayCache = refArray;
            m_refSampleRate = refSampleRate;
        }
    }
        
    void Internal_Nr5gMeasure::SignalDescribeFromWaveform(const RfModulation::RfWaveformInfo &waveformInfo)
    {
        UnsignedS numCarriers = waveformInfo.GetNumCarriers();
        
        if(numCarriers>1)
        {
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, "Nr5gRFMeasurement::SignalDescribeFromWaveform::Warning::NR5G RF Measurement supports single carrier waveforms only. Using Carrier #1.", UTL_VOID, NO_SITES,  m_measurementId,  __FILE__, __LINE__);
        }
        RfModulation::InfoType type = waveformInfo.GetWaveformInfo(0); //Only support the first carrier
        if(type!=RfModulation::InfoType::NR5G)
        {
            UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "Nr5gRFMeasurement::SignalDescribeFromWaveform::ERROR::The Waveform is not a NR5G signal.", UTL_VOID, NO_SITES, m_measurementId,  __FILE__, __LINE__);
        }
        
        RfModulation::Nr5gWaveformInfo wave(waveformInfo);
        
    // TODO(jkondel): Review these enums, they dont match 1:1
    // Corina, the functions with a comment after the line have matching types/ enums
        SignalSetChannelBandwidth(wave.GetChannelBandwidth());  // enum: NR5G_BANDWIDTH
        SignalSetDmrsAddPos(wave.GetDmrsAddPosition());         // IntS
        SignalSetDmrsConfiguration(wave.GetDmrsConfiguration());// NR5G_DMRS_CONFIG
        SignalSetDmrsDuration(wave.GetDmrsDuration());          // NR5G_DMRS_DURATION
        SignalSetDmrsPosition(wave.GetDmrsPosition());          // NR5G_DMRS_TYPEA_POS
        SignalSetFrequencyRange(wave.GetFrequencyRange());      // NR5G_FREQ_RANGE
        SignalSetNumerology(wave.GetNumerology());              // NR5G_NUMEROLOGY
        SignalSetPuschMappingType(wave.GetPuschType());         // NR5G_PUSCH_MAPPING_TYPE
        if (wave.GetTransformPrecoding()== true)                      // BoolS vs. enum NR5G_TRANSFORM_PRECODING
            SignalSetTransformPrecoding(NR5G_TRANSFORM_PRECODING::TRANSFORM_PRECODING_ON);
        else
            SignalSetTransformPrecoding(NR5G_TRANSFORM_PRECODING::TRANSFORM_PRECODING_OFF);


        FloatM wfPeriod = waveformInfo.GetPeriod();
        FloatS maxPeriodz = wfPeriod[*ActiveSites.Begin()];
        for (SiteIter siterator = ActiveSites.Begin(); !siterator.End(); ++siterator)
        {
            if (wfPeriod[*siterator] > maxPeriodz)
                maxPeriodz = wfPeriod[*siterator];
        }
        SignalSetPeriod(maxPeriodz);
        
        SignalLoadReferenceData(waveformInfo);
    }
    
    
    //////////////// Signal description ///////////////////////////////////
    
    void Internal_Nr5gMeasure::SignalSetChannelBandwidth  (const NR5G_BANDWIDTH           bandwidth)
    {
        m_channelBandwidth = bandwidth;
    }
    
    void Internal_Nr5gMeasure::SignalSetDmrsAddPos        (const IntS                     value)
    {
        m_dmrsAddPos = value;
    }
    
    void Internal_Nr5gMeasure::SignalSetDmrsConfiguration (const NR5G_DMRS_CONFIG         &value)
    {
        m_dmrsConfiguration = value;
    }
    
    void Internal_Nr5gMeasure::SignalSetDmrsDuration      (const NR5G_DMRS_DURATION       &value)
    {
        m_dmrsDuration = value;
    }
    
    void Internal_Nr5gMeasure::SignalSetDmrsPosition      (const NR5G_DMRS_TYPEA_POS      &value)
    {
        m_dmrsPosition = value;
    }
    
    void Internal_Nr5gMeasure::SignalSetFrequencyRange    (const NR5G_FREQ_RANGE          &value)
    {
        m_frequencyRange = value;
    }
    
    void Internal_Nr5gMeasure::SignalSetNumerology        (const NR5G_NUMEROLOGY          &value)
    {
        m_numerology = value;
    }
    
    void Internal_Nr5gMeasure::SignalSetPuschMappingType  (const NR5G_PUSCH_MAPPING_TYPE  &value)
    {
        m_puschMappingType = value;
    }
    
    void Internal_Nr5gMeasure::SignalSetTransformPrecoding(const NR5G_TRANSFORM_PRECODING &value)
    {
        m_transformPrecoding = value;
    }
        
    NR5G_BANDWIDTH              Internal_Nr5gMeasure::GetSignalChannelBandwidth()             const
    {
        return m_channelBandwidth;
    }
    
    IntS                        Internal_Nr5gMeasure::GetSignalDmrsAddPos()                   const
    {
        return m_dmrsAddPos;
    }
    
    NR5G_DMRS_CONFIG            Internal_Nr5gMeasure::GetSignalDmrsConfiguration()            const
    {
        return m_dmrsConfiguration;
    }
    
    NR5G_DMRS_DURATION          Internal_Nr5gMeasure::GetSignalDmrsDuration()                 const
    {
        return m_dmrsDuration;
    }
    
    NR5G_DMRS_TYPEA_POS         Internal_Nr5gMeasure::GetSignalDmrsPosition()                 const
    {
        return m_dmrsPosition;
    }
    
    NR5G_FREQ_RANGE             Internal_Nr5gMeasure::GetSignalFrequencyRange()               const
    {
        return m_frequencyRange;
    }
    
    NR5G_NUMEROLOGY             Internal_Nr5gMeasure::GetSignalNumerology()                   const
    {
        return m_numerology;
    }
    
    NR5G_PUSCH_MAPPING_TYPE     Internal_Nr5gMeasure::GetSignalPuschMappingType()             const
    {
        return m_puschMappingType;
    }
    
    NR5G_TRANSFORM_PRECODING Internal_Nr5gMeasure::GetSignalTransformPrecoding()    const
    {
        return m_transformPrecoding;
    }
    
    //////////////// Demod configuration ///////////////////////////////////
    
    void Internal_Nr5gMeasure::DemodSetDcOffsetCorrection (const NR5G_DC_CORRECTION &value)
    {
        m_dcCorrection  = value;
    }
    void Internal_Nr5gMeasure::DemodSetResamplingMode     (const ResamplingMode &mode)
    {
        m_resampleMode = mode;
    }
    void Internal_Nr5gMeasure::DemodSetSyncMode           (const NR5G_SYNC_MODE &value)
    {
        m_syncMode = value;
    }
    void Internal_Nr5gMeasure::DemodSetDebugFlag(const IntS &value)
    {
        m_debugFlag = value;
    }

    NR5G_DC_CORRECTION  Internal_Nr5gMeasure::GetDemodDcOffsetCorrection()    const
    {
        return m_dcCorrection;
    }
    ResamplingMode  Internal_Nr5gMeasure::GetDemodResamplingMode()        const
    {
        return m_resampleMode;
    }
    NR5G_SYNC_MODE      Internal_Nr5gMeasure::GetDemodSyncMode()              const
    {
        return m_syncMode;
    }
    IntS                Internal_Nr5gMeasure::GetDemodDebugFlag()             const
    {
        return m_debugFlag;
    }
    
    FloatM  Internal_Nr5gMeasure::GetDemodGateStart() const 
    {
        return m_demodTimeGate.startTime; 
    }
    
    FloatS  Internal_Nr5gMeasure::GetDemodGateDuration() const 
    { 
        return m_demodTimeGate.duration; 
    }
    
    BoolS   Internal_Nr5gMeasure::GetDemodEnabled() const 
    { 
        return m_measEvm; 
    }
    
    ///////////////////////// ACLR configuration /////////////////////////////////////////////////////////
    void Internal_Nr5gMeasure::ACLRSetTimeGate(const FloatM &dataStartTime, const FloatS &dataDuration)
    {
        if(dataStartTime < 0 || dataDuration < 0)
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, 
                "Nr5gRFMeasurement::ACLRSetTimeGate Start time and duration cannot be negative!", 
                UTL_VOID, 
                NO_SITES, 
                m_measurementId, 
                __FILE__, __LINE__);

                return;
        }
        m_aclrTimeGate.SetTimeGate(dataStartTime, dataDuration, OVERWRITE::FORCE);
        
    }
    
    void Internal_Nr5gMeasure::ACLRSetTimeGate(const RfModulation::RfWaveformInfo &waveformInfo, const FloatM &startReference, const FloatM &stopReference)
    {
        const auto err = m_aclrTimeGate.SetTimeGate(waveformInfo, startReference, stopReference);
        if (err<0)
        {
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, "ACLRSetTimeGate::Warning::RfWaveform has no information about burst samples. Can not set time gate from waveform info!", UTL_VOID, NO_SITES, m_measurementId, __FILE__, __LINE__);
        }
    }

    FloatM Internal_Nr5gMeasure::GetACLRGateStart() const
    {
        return m_aclrTimeGate.startTime;
    }
    FloatS Internal_Nr5gMeasure::GetACLRGateDuration() const
    {
        return m_aclrTimeGate.duration;
    }
    
    void Internal_Nr5gMeasure::EnableAclrNrResult(const BoolS &enableAclrNr)
    {
        m_measNrAclr = enableAclrNr;
    }
    
     void Internal_Nr5gMeasure::EnableAclrUTRA1Result(const BoolS &enableAclrUTRA1)
    {
        m_measUTRA1 = enableAclrUTRA1;
    }
    
     void Internal_Nr5gMeasure::EnableAclrUTRA2Result(const BoolS &enableAclrUTRA2)
    {
        m_measUTRA2 = enableAclrUTRA2;
    }           
    
    BoolS Internal_Nr5gMeasure::GetDemodAclrUTRA1Enabled() const
    {
        return m_measUTRA1;
    }
    
    BoolS Internal_Nr5gMeasure::GetDemodAclrUTRA2Enabled() const
    {
        return m_measUTRA2;
    }
    
    BoolS Internal_Nr5gMeasure::GetDemodAclrNrEnabled() const
    {
        return m_measNrAclr;
    }
    
    /////////////////////////////////// Results Nr5g /////////////////////////////////////////////////////
    
    void Internal_Nr5gMeasure::PlotResults(const PinM &pin)
    {
        auto ptr = m_results.get(pin);
        if(!ptr)
            return;

        ptr->Plot();
        
        if (m_measNrAclr||m_measUTRA1||m_measUTRA2)
            ptr->PlotAclrResults();
    }
    
    // This function returns the smallest symbol period of smallest symbol in us. 
    // For the Nr5g standard, depending on the CP length there might be different symbols length. 
    // FOR ECP : same length symbol
    // FOR NCP (normal CP length) length symbol, every 7 * 2^(mu) we have a longer symbol length. mu - numerology of the frame. 
    // Formulas derived based on the data from the NR5G standard. 
    double Internal_Nr5gMeasure::GetEnvelopeTrigFilter()
    {
        double  timeSlot = 1000e-6;
        double  symbolDifference = 0.521e-6;
        double  nrOfSlots = 0;
        int     mu = 0;
        double  lengthMinSymbol;
        
        switch (m_numerology)
        {
            case NR5G_15KHZ_SCS:     ///< Mu0        15kHz subcarrier spacing
            {
                mu = 0;
                nrOfSlots = 7 * pow(2,mu) /14;
                lengthMinSymbol = timeSlot / 14 - symbolDifference  / ( 14 * nrOfSlots );
                break;
            }
            case NR5G_30KHZ_SCS:     ///< Mu1        30kHz subcarrier spacing
            {
                mu = 1;
                timeSlot = timeSlot / ( pow(2,mu) ) ;
                nrOfSlots = 7 * pow(2,mu) /14;
                lengthMinSymbol = timeSlot / 14 - symbolDifference / (14 * nrOfSlots);
                break;
            }
            case NR5G_60KHZNCP_SCS:  ///< Mu2 with Normal Cyclic Prefix    60kHz subcarrier spacing
            {
                mu = 2;
                timeSlot = timeSlot / ( pow(2,mu) ) ;
                nrOfSlots = 7 * pow(2,mu) /14;
                lengthMinSymbol = timeSlot / 14 - symbolDifference / (14 * nrOfSlots);
                break;
            }
            case NR5G_60KHZECP_SCS:  ///< Mu2 with Extended Cyclic Prefix    60kHz subcarrier spacing
            {
                mu = 2;
                timeSlot = timeSlot / ( pow(2,mu) ) ;
                lengthMinSymbol = timeSlot / 12;                // all symbols are equal 
                break;
            }
            case NR5G_120KHZ_SCS:     ///< Mu3        120kHz subcarrier spacing
            {
                UTL_ReportError( UTL_ERR_GENERIC_WARNING, "Nr5gRgMeasurement::Prepare:: This numerology is not currently supported! numerology set:"+ToString(m_numerology), UTL_VOID, NO_SITES, m_measurementId, __FILE__, __LINE__);
                break;
            }
            case NR5G_240KHZ_SCS:
            {
                UTL_ReportError( UTL_ERR_GENERIC_WARNING, "Nr5gRgMeasurement::Prepare:: This numerology is not currently supported! numerology set:"+ToString(m_numerology), UTL_VOID, NO_SITES, m_measurementId, __FILE__, __LINE__);
                break;
            }
            default:
            {
                UTL_ReportError( UTL_ERR_GENERIC_WARNING, "Nr5gRgMeasurement::Prepare:: This numerology is not currently supported! numerology set:"+ToString(m_numerology), UTL_VOID, NO_SITES, m_measurementId, __FILE__, __LINE__);
                break;
            }
        }
        
        return lengthMinSymbol;

    }
    
    void Internal_Nr5gMeasure::EnableEVMResult(const BoolS enableEvm)
    {
        m_measEvm = enableEvm;
    }
    
    void Internal_Nr5gMeasure::EnableConstellationResult(const BoolS &enableConstellationResult)
    {
        m_enableConstellation = enableConstellationResult;
    }
    void Internal_Nr5gMeasure::EnableTimeDomainResult         (const BoolS &enableTimeDomainResult)
    {
        m_enableTimeDomain = enableTimeDomainResult;
    }   
    BoolS Internal_Nr5gMeasure::GetConstellationResultEnabled()  const
    {
        return m_enableConstellation;
    }
    BoolS Internal_Nr5gMeasure::GetTimeDomainResultEnabled()     const
    {
        return m_enableTimeDomain;
    }

    FloatM Internal_Nr5gMeasure::GetDemodDataEvm(const PinM &pin) const
    {
        auto ptr = m_results.get(pin);
        if(!ptr)
            return DEFAULT_FLOAT;

        return ptr->DemodGetDataEvm();
    }
    
    FloatM Internal_Nr5gMeasure::GetDemodDmrsEvm(const PinM &pin) const
    {
        auto ptr = m_results.get(pin);
        if(!ptr)
            return DEFAULT_FLOAT;

        return ptr->DemodGetDmrsEvm();
    }
    
    FloatM Internal_Nr5gMeasure::GetDemodExecutionTime(const PinM &pin) const
    {
        auto ptr = m_results.get(pin);
        if(!ptr)
            return DEFAULT_FLOAT;

        return ptr->DemodGetExecutionTime();
    }
    
    FloatM Internal_Nr5gMeasure::GetDemodIQOffset     (const PinM &pin)   const
    {
        auto ptr = m_results.get(pin);
        if(!ptr)
            return DEFAULT_FLOAT;

        return ptr->DemodGetIQOffset();
    }
    
    FloatM Internal_Nr5gMeasure::GetDemodRmsEvmDb(const PinM &pin) const
    {
        auto ptr = m_results.get(pin);
        if(!ptr)
            return DEFAULT_FLOAT;

        return ptr->DemodGetRmsEvmDb();
    }
    
    FloatM Internal_Nr5gMeasure::GetDemodRmsEvmPercent(const PinM &pin) const
    {
        auto ptr = m_results.get(pin);
        if(!ptr)
            return DEFAULT_FLOAT;

        return ptr->DemodGetRmsEvmPercent();
    }
    
FloatM1D Internal_Nr5gMeasure::GetDemodConstellation(const PinM &pin)
{
        auto ptr = m_results.get(pin);
        if(!ptr)
            return FloatM1D(DEFAULT_FLOAT);
            
        if ( GetConstellationResultEnabled() )
            return ptr->DemodGetConstellation();
        else
        {   
             UTL_ReportError(UTL_ERR_GENERIC_WARNING, 
                "Nr5gRFMeasurement::GetConstellation: Constellation result needs to be enabled with: EnableConstellationResult !", 
                UTL_VOID, 
                NO_SITES, 
                m_measurementId, 
                __FILE__, __LINE__);
            return FloatM1D(DEFAULT_FLOAT);    
        }
}
FloatM1D Internal_Nr5gMeasure::GetDemodMeasuredTimeDomain(const PinM &pin)
{
        auto ptr = m_results.get(pin);
        if(!ptr)
            return FloatM1D(DEFAULT_FLOAT);
        if ( GetTimeDomainResultEnabled() )
            return ptr->DemodGetMeasuredTimeDomain();
        else
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, 
                "Nr5gRFMeasurement::GetMeasuredTimeDomain: Time domain result needs to be enabled with: EnableTimeDomainResult !", 
                UTL_VOID, 
                NO_SITES, 
                m_measurementId, 
                __FILE__, __LINE__);
            return FloatM1D(DEFAULT_FLOAT); 
        }
}

FloatM Internal_Nr5gMeasure::GetAclrResult(const PinM &pin, const Nr5gAclrChannelType &ChannelType, const AclrChannel &Channel)
{
        auto ptr = m_results.get(pin);
        if(!ptr)
            return DEFAULT_FLOAT;
            
        Nr5gCalc calcObj(m_measurementId, pin);
        if (ChannelType == NR5G_ACLR_EUTRA)
        {
            if ( calcObj.AclrNrIsEnabled() != true )
            {
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, 
                "Nr5gRFMeasurement::GetAclrResult ACLR NR result needs to be enabled with: UTL::APPS::Nr5gRFMeasurement::EnableAclrNrResult !", 
                UTL_VOID, 
                NO_SITES, 
                m_measurementId, 
                __FILE__, __LINE__);
                return DEFAULT_FLOAT;
            }
        }
        
        if (ChannelType == NR5G_ACLR_UTRA_1)
        {
            if ( calcObj.AclrUTRA1IsEnabled() != true )
            {
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, 
                "Nr5gRFMeasurement::GetAclrResult ACLR UTRA 1st channel result needs to be enabled with: UTL::APPS::Nr5gRFMeasurement::EnableAclrUTRA1Result !", 
                UTL_VOID, 
                NO_SITES, 
                m_measurementId, 
                __FILE__, __LINE__);
                return DEFAULT_FLOAT;
            }
        }  
        
        if (ChannelType == NR5G_ACLR_UTRA_2)
        {
            if ( calcObj.AclrUTRA2IsEnabled() != true )
            {
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, 
                "Nr5gRFMeasurement::GetAclrResult ACLR UTRA 2nd channel result needs to be enabled with: UTL::APPS::Nr5gRFMeasurement::EnableAclrUTRA2Result !", 
                UTL_VOID, 
                NO_SITES, 
                m_measurementId, 
                __FILE__, __LINE__);
                return DEFAULT_FLOAT;
            }
        }

        return ptr->GetAclrResult(ChannelType, Channel);
}

FloatM Internal_Nr5gMeasure::GetAclrResultAbs(const PinM &pin, const Nr5gAclrChannelType &ChannelType, const AclrChannel &Channel)
{
        auto ptr = m_results.get(pin);
        if(!ptr)
            return DEFAULT_FLOAT;
        
        Nr5gCalc calcObj(m_measurementId, pin);
        if (ChannelType == NR5G_ACLR_EUTRA)
        {
            if ( calcObj.AclrNrIsEnabled() != true )
            {
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, 
                "Nr5gRFMeasurement::GetAclrAbsResult ACLR NR result needs to be enabled with: UTL::APPS::Nr5gRFMeasurement::EnableAclrNrResult !", 
                UTL_VOID, 
                NO_SITES, 
                m_measurementId, 
                __FILE__, __LINE__);
                return DEFAULT_FLOAT;
            }
        }
        
        if (ChannelType == NR5G_ACLR_UTRA_1)
        {
            if ( calcObj.AclrUTRA1IsEnabled() != true )
            {
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, 
                "Nr5gRFMeasurement::GetAclrAbsResult ACLR UTRA 1st channel result needs to be enabled with: UTL::APPS::Nr5gRFMeasurement::EnableAclrUTRA1Result !", 
                UTL_VOID, 
                NO_SITES, 
                m_measurementId, 
                __FILE__, __LINE__);
                return DEFAULT_FLOAT;
            }
        }  
        
        if (ChannelType == NR5G_ACLR_UTRA_2)
        {
            if ( calcObj.AclrUTRA2IsEnabled() != true )
            {
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, 
                "Nr5gRFMeasurement::GetAclrAbsResult ACLR UTRA 2nd channel result needs to be enabled with: UTL::APPS::Nr5gRFMeasurement::EnableAclrUTRA2Result !", 
                UTL_VOID, 
                NO_SITES, 
                m_measurementId, 
                __FILE__, __LINE__);
                return DEFAULT_FLOAT;
            }
        }
        
        return ptr->GetAclrResultAbs(ChannelType, Channel);
}

FloatM Internal_Nr5gMeasure::GetAclrCenterChannelPower(const PinM &pin)
{
        auto ptr = m_results.get(pin);
        if(!ptr)
            return DEFAULT_FLOAT;

        return ptr->GetAclrCenterChannelPower();
}
    
    
    
    RfSupportUtility::HtmlTable<3> Internal_Nr5gMeasure::GetSignalDisplayTable(const StringS workspaceName) const
    {
        RfSupportUtility::HtmlTable<3> signalParams(workspaceName, "Signal", "Signal Characteristics", {"", "Value", "Unit"});
            
        StringS bws;
        StringS uns;
        ToString(m_channelBandwidth,bws, uns);
        StringS waveName = m_waveformName ? *m_waveformName : "N/A";
        
        signalParams.AddRow({"Waveform Name", waveName, ""});
        signalParams.AddRow({"Channel Bandwidth",   bws, uns});
        signalParams.AddRow({"Period",              CONV.FloatToString(m_signalPeriod*1e3), "ms"});
        signalParams.AddRow({"DMRS configuration",  ToString(m_dmrsConfiguration),""});
        signalParams.AddRow({"DMRS Add. Pos.",      CONV.IntToString(m_dmrsAddPos),""});
        signalParams.AddRow({"DMRS duration",       ToString(m_dmrsDuration),""});
        signalParams.AddRow({"DMRS position",       ToString(m_dmrsPosition),""});
        signalParams.AddRow({"Frequency Range",     ToString(m_frequencyRange),""});
        signalParams.AddRow({"Numerology",          ToString(m_numerology),""});
        signalParams.AddRow({"PUSCH Mapping",       ToString(m_puschMappingType), ""});
        signalParams.AddRow({"Transform Precoding", ToString(m_transformPrecoding), ""});

        return signalParams;
    }
    
    RfSupportUtility::HtmlTable<3> Internal_Nr5gMeasure::GetDemodDisplayTable(const StringS workspaceName) const  // generate the tables for the Data Analysis tool.
    {
        RfSupportUtility::HtmlTable<3> demodParams(workspaceName, "Demodulation", "Demodulation Settings", {"", "Value",    "Unit"});
        demodParams.AddRow({"DC Offset Correction", ToString(m_dcCorrection),                                               ""});
        demodParams.AddRow({"Resampling Mode",      ToString(m_resampleMode),                                               ""});
        demodParams.AddRow({"Synchronization Mode", Internal_Nr5gMeasure::ToString(m_syncMode),                             ""});
        demodParams.AddRow({"Demod EVM Result",     m_measEvm == true ? "Enabled":"Disabled",                               ""});
        demodParams.AddRow({"Demod Start Time",     RfSupportUtility::PackMultisiteFloatIntoString(m_demodTimeGate.startTime/1e-3),  "ms"});
        demodParams.AddRow({"Demod Duration",       CONV.FloatToString(m_demodTimeGate.duration/1e-3),                               "ms"});
        demodParams.AddRow({"ACLR NR Result",       m_measNrAclr == true ? "Enabled":"Disabled",                            "" });
        demodParams.AddRow({"ACLR UTRA1 Result",    m_measUTRA1 == true ? "Enabled":"Disabled",                             "" });
        demodParams.AddRow({"ACLR UTRA2 Result",    m_measUTRA2 == true ? "Enabled":"Disabled",                             "" });
        demodParams.AddRow({"ACLR Start Time",      RfSupportUtility::PackMultisiteFloatIntoString(m_aclrTimeGate.startTime/1e-3),   "ms"});
        demodParams.AddRow({"ACLR Duration",        RfSupportUtility::PackMultisiteFloatIntoString(m_aclrTimeGate.duration/1e-3),   "ms"});
        demodParams.AddRow({"Constellation Result", m_enableConstellation == true ? "Enabled":"Disabled",                   "" });
        demodParams.AddRow({"Time Domain Result",   m_enableTimeDomain == true ? "Enabled":"Disabled",                      "" });

        return demodParams;
    }
    
    std::ostream& operator<<(std::ostream& os, const Internal_Nr5gMeasure& meas)
    {
        StringS workspaceName = "RFMeasurement: "+ meas.m_measurementId;

        os << meas.GetGeneralDisplayTable(workspaceName);
        os << meas.GetDspDisplayTable(workspaceName);    
        os << meas.GetSignalDisplayTable(workspaceName);
        os << meas.GetDemodDisplayTable(workspaceName);

        return os;
    }

    void Internal_Nr5gMeasure::Display()
    {
        StringS workspaceName = "RFMeasurement: "+ m_measurementId;

        GetGeneralDisplayTable(workspaceName).Display();
        GetDspDisplayTable(workspaceName).Display();
        GetSignalDisplayTable(workspaceName).Display();
        GetDemodDisplayTable(workspaceName).Display();
    }
    
    void Internal_Nr5gMeasure::DemodSetTimeGate(const FloatM &dataStartTime, const FloatS &dataDuration)
    {      
        if ( (dataStartTime < 0) || (dataDuration<0) )
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, 
                "Nr5gRFMeasurement::DemodSetTimeGate Start time and duration cannot be negative!", 
                UTL_VOID, 
                NO_SITES, 
                m_measurementId, 
                __FILE__, __LINE__);

                return;
        }else
        {
            m_demodTimeGate.SetTimeGate(dataStartTime, dataDuration, OVERWRITE::FORCE);
        }
    }
    
    void Internal_Nr5gMeasure::DemodSetTimeGate(const RfModulation::RfWaveformInfo &waveformInfo, const FloatM &startReference, const FloatM &stopReference)
    {
        const auto err = m_demodTimeGate.SetTimeGate(waveformInfo, startReference, stopReference);
        
        if(err < 0 )
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, 
                "Nr5gRFMeasurement::DemodSetTimeGate: Warning:: RfWaveform has no information about burst samples. Can not set time gate from waveform info!", 
                UTL_VOID, 
                NO_SITES, 
                m_measurementId, 
                __FILE__, __LINE__);

                return;
        }
    }
    
    /////////////////////// private Internal_Nr5gMeasure /////////////////////////////////////////////////
    
    NR5G_RESAMPLE_MODE Internal_Nr5gMeasure::ConvResampleModes(ResamplingMode mode)
    {
        switch(mode)
        {
            case ResamplingMode::DOWNSAMPLE_ONLY: 
                return(NR5G_DOWNSAMPLE_ONLY);  
            case ResamplingMode::RESAMPLE_REFERENCE: 
                return(NR5G_RESAMPLE_REF);
            case ResamplingMode::NO_RESAMPLING: 
                return(NR5G_DOWNSAMPLE_ONLY);
            default:
                    UTL_ReportError( UTL_ERR_GENERIC_WARNING, "Nr5gRFMeasurement::ConvResampleModes::Invalid Resampling Mode", UTL_VOID, NO_SITES, m_measurementId,  __FILE__, __LINE__);
        };
    
        return(NR5G_DOWNSAMPLE_ONLY);    // the default value 
    };
    
    /////////////////////// ToString functions ///////////////////////////////////////////////////////////

    StringS Internal_Nr5gMeasure::ToString(const NR5G_DMRS_CONFIG     value) const
    {
        StringS outString;
        switch(value)
        {
            case(NR5G_DMRS_CONFIG::NR5G_DMRS_CONFIG_TYPE1):
                outString = "DMRS configuration Type 1";
                break;
            case(NR5G_DMRS_CONFIG::NR5G_DMRS_CONFIG_TYPE2):
                outString = "DMRS configuration Type 2";
                break;
            default:
                outString  = "INVALID_TYPE!!";
        }
        return outString;
    }
    
    StringS Internal_Nr5gMeasure::ToString(const NR5G_DMRS_DURATION   value) const
    {
        StringS outString;
        switch(value)
        {
            case(NR5G_DMRS_DURATION::NR5G_DMRS_SINGLE_SYMBOL):
                outString = "Single symbol DMRS length";
                break;
            case(NR5G_DMRS_DURATION::NR5G_DMRS_DUAL_SYMBOL):
                outString = "Dual symbol DMRS length";
                break;
            default:
                outString = "INVALID_TYPE!!";
        }
        return outString;
    }
    
    StringS Internal_Nr5gMeasure::ToString(const NR5G_DMRS_TYPEA_POS  value)const
    {
        StringS outString;
        switch(value)
        {
            case(NR5G_DMRS_TYPEA_POS::NR5G_DMRS_POS2):
                outString = "Position 2 for DMRS";
                break;
            case(NR5G_DMRS_TYPEA_POS::NR5G_DMRS_POS3):
                outString = "Position 3 for DMRS";
                break;
            default:
                outString = "INVALID_TYPE!!";
        }
        return outString;
    }

    StringS Internal_Nr5gMeasure::ToString(const NR5G_FREQ_RANGE      value)const
    {
        StringS outString;
        switch(value)
        {
            case(NR5G_FREQ_RANGE::NR5G_FR1):
                outString = "FR1 : Sub 6GHz";
                break;
            case(NR5G_FREQ_RANGE::NR5G_FR2):
                outString = "FR2 : Above 6GHz";
                break;
            default:
                outString = "INVALID_TYPE!!";
        }
        return outString;
    }
   
    void    Internal_Nr5gMeasure::ToString(const NR5G_BANDWIDTH bandwidth,StringS &bwString, StringS &unitString)const
    {
        switch(bandwidth)
        {
            case(NR5G_BW_5MHZ):
                bwString="5";
                unitString = "MHz";
                break;
            case(NR5G_BW_10MHZ):
                bwString="10";
                unitString = "MHz";
                break;
            case(NR5G_BW_15MHZ):
                bwString="15";
                unitString = "MHz";
                break;
            case(NR5G_BW_20MHZ):
                bwString="20";
                unitString = "MHz";
                break;
            case(NR5G_BW_25MHZ):
                bwString="25";
                unitString = "MHz";
                break;
            case(NR5G_BW_30MHZ):
                bwString="30";
                unitString = "MHz";
                break;
            case(NR5G_BW_40MHZ):
                bwString="40";
                unitString = "MHz";
                break;
            case(NR5G_BW_50MHZ):
                bwString="50";
                unitString = "MHz";
                break;
            case(NR5G_BW_60MHZ):
                bwString="60";
                unitString = "MHz";
                break;
            case(NR5G_BW_70MHZ):
                bwString="70";
                unitString = "MHz";
                break;
            case(NR5G_BW_80MHZ):
                bwString="80";
                unitString = "MHz";
                break;
            case(NR5G_BW_90MHZ):
                bwString="90";
                unitString = "MHz";
                break;
            case(NR5G_BW_100MHZ):
                bwString="100";
                unitString = "MHz";
                break;
            case(NR5G_BW_200MHZ):
                bwString="200";
                unitString = "MHz";
                break;
            case(NR5G_BW_400MHZ):
                bwString="400";
                unitString = "MHz";
                break;
            case(NR5G_BW_35MHZ):
                bwString="35";
                unitString = "MHz";
                break;
            case(NR5G_BW_45MHZ):
                bwString="45";
                unitString = "MHz";
                break;
            default:
                bwString = "INVALID_TYPE!!";
                // UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "Internal_Nr5gMeasure::Nr5gBandwidthToDisplayString: ERROR invalid NR5G bandwidth", UTL_VOID, NO_SITES,IntS(static_cast<int>( bandwidth)),  __FILE__, __LINE__);

        };
    }
    
    StringS Internal_Nr5gMeasure::ToString(const NR5G_NUMEROLOGY& value)const
    {
        StringS outString;
        switch(value)
        {
            case(NR5G_NUMEROLOGY::NR5G_15KHZ_SCS):
                outString = "Mu0  -> 15kHz subcarrier spacing";
                break;
            case(NR5G_NUMEROLOGY::NR5G_30KHZ_SCS):
                outString = "Mu1  -> 30kHz subcarrier spacing";
                break;
            case(NR5G_NUMEROLOGY::NR5G_60KHZNCP_SCS):
                outString = "Mu2 with Normal Cyclic Prefix    60kHz subcarrier spacing";
                break;
            case(NR5G_NUMEROLOGY::NR5G_60KHZECP_SCS):
                outString = "Mu2 with Extended Cyclic Prefix    60kHz subcarrier spacing";
                break;
            case(NR5G_NUMEROLOGY::NR5G_120KHZ_SCS):
                outString = "Mu3   -> 120kHz subcarrier spacing";
                break;
            case(NR5G_NUMEROLOGY::NR5G_240KHZ_SCS):
                outString = "Mu4   -> 240kHz subcarrier spacing";
                break;
            default:
                outString = "INVALID_TYPE!!";
        }
        return outString;
    }

    StringS Internal_Nr5gMeasure::ToString(const NR5G_PUSCH_MAPPING_TYPE& type)const
    {
        StringS outString;
        switch(type)
        {
            case(NR5G_PUSCH_MAPPING_TYPE::NR5G_PUSCH_TYPEA):
                outString = "Type A";
                break;
            case(NR5G_PUSCH_MAPPING_TYPE::NR5G_PUSCH_TYPEB):
                outString = "Type B";
                break;
            default:
                outString = "INVALID_TYPE!!";
        }
        return outString;
    }
    
    StringS Internal_Nr5gMeasure::ToString(const NR5G_DC_CORRECTION& mode)const
    {
        StringS outString;
        switch(mode)
        {
            case(NR5G_DC_CORRECTION::DC_CORRECTION_OFF):
                outString = "Correction off";
                break;
            case(NR5G_DC_CORRECTION::DC_CORRECTION_ON):
                outString = "Correction on";
                break;
            default:
                outString  = "INVALID_TYPE!!";
        };
        return outString;
    }
    
    StringS Internal_Nr5gMeasure::ToString(const NR5G_TRANSFORM_PRECODING& mode)const
    {
        StringS outString;
        switch(mode)
        {
            case(NR5G_TRANSFORM_PRECODING::TRANSFORM_PRECODING_OFF):
                outString = "Precoding off";
                break;
            case(NR5G_TRANSFORM_PRECODING::TRANSFORM_PRECODING_ON):
                outString = "Precoding on";
                break;
            default:
                outString  = "INVALID_TYPE!!";
        };
        return outString;
    }
    
    StringS Internal_Nr5gMeasure::ToString(const ResamplingMode& mode)const          //Corina:  is this right? 
    {
        StringS outString;
        switch(mode)
        {
            case(ResamplingMode::NO_RESAMPLING):
                outString = "Resampling Off";
                break;
            case(ResamplingMode::DOWNSAMPLE_ONLY):
                outString = "Downsample Only";
                break;
            case(ResamplingMode::RESAMPLE_REFERENCE):
                outString = "Resample Ref";
                break;
            default:
                outString  = "INVALID_TYPE!!";
        };
        return outString;
    }

    StringS Internal_Nr5gMeasure::ToString(const NR5G_SYNC_MODE& mode)const
    {
        StringS outString;
        switch(mode)
        {
            case(NR5G_SYNC_MODE::NR5G_FREE_RUN):
                outString = "Free Run";
                break;
            case(NR5G_SYNC_MODE::NR5G_TRIGGERED):
                outString = "Triggered";
                break;
            case(NR5G_SYNC_MODE::NR5G_TRIGGERED_BURST):
                outString = "Triggered Burst";
                break;
            default:
                outString  = "INVALID_TYPE!!";
        };
        return outString;
    }



} // namespace APPS
} // namespace UTL    