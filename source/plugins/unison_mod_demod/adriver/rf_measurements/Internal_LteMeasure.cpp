// Copyright Cohu 2023
#include "Internal_LteMeasure.h"

#include <algorithm>
#include <map>
#include <vector>

#include <boost/optional.hpp>

#include <Unison.h>
#include "UTL_ModDemodLteCalc.h"
#include "UTL_ModDemodLteResults.h"
#include "MeasurementSupport.h"
#include "dev/UnisonErrors.h"
#include "UTL_ModDemod.h"


constexpr bool MEAS_DEBUG_TAGS = false;


namespace UTL
{
namespace APPS
{

    
    Internal_LteMeasure::~Internal_LteMeasure() = default;

    Internal_LteMeasure::Internal_LteMeasure(const std::string& measureName) : 
        Internal_BaseMeasure(measureName),
        m_simData(UTL_VOID),
        m_waveformName(boost::none),     
            
        m_channelBandwidth(LTE_BW_20MHZ),
        m_cpType(LTE_NCP),
        m_linkDirection(LTE_UPLINK),
        m_frameType(LTE_FRAME_FDD),
        m_udConfig(LTE_TDD_UD_CONFIG_NONE),
        
        m_syncMode(LTE_SYNC_MODE::FREE_RUN),
        m_eqMode(LTE_EQ_MODE::DMRS),
        m_cfoMode(LTE_CFO_MODE::CFO_OFF),
        m_windowMode(LTE_EVM_WINDOW::WINDOW_MODE_OFF),
        m_resampMode(ResamplingMode::RESAMPLE_REFERENCE),
        m_dcOffset(LTE_DC_CORRECTION::DC_CORRECTION_OFF),
        m_iqImbalance(LTE_IQ_IMBALANCE_CALC::IQ_IMBALANCE_OFF),
        
        m_demodTimeGate(),
        m_aclrTimeGate(),
        
        m_measEvm(false),
        m_measEutra(false),
        m_measUtra1(false),
        m_measUtra2(false),
        m_measUTRATDD1(false),
        m_measUTRATDD2(false),
        m_measUTRAFDD1(false),
        m_measUTRAFDD2(false),
        m_enableTime(false),
        m_enableConstellation(false),

        m_refSampleRate(0.0),
        m_refArrayCache()

        
    {

    }

    void Internal_LteMeasure::InitializeDerived()
    {
        m_simData.Clear();
        m_waveformName = boost::none;     
            
        m_channelBandwidth = LTE_BW_20MHZ;
        m_cpType = LTE_NCP;
        m_linkDirection = LTE_UPLINK;
        m_frameType = LTE_FRAME_FDD;
        m_udConfig = LTE_TDD_UD_CONFIG_NONE;
        
        m_syncMode = LTE_SYNC_MODE::FREE_RUN;
        m_eqMode = LTE_EQ_MODE::DMRS;
        m_cfoMode = LTE_CFO_MODE::CFO_OFF;
        m_windowMode = LTE_EVM_WINDOW::WINDOW_MODE_OFF;
        m_resampMode = ResamplingMode::RESAMPLE_REFERENCE;
        m_dcOffset = LTE_DC_CORRECTION::DC_CORRECTION_OFF;
        m_iqImbalance = LTE_IQ_IMBALANCE_CALC::IQ_IMBALANCE_OFF;
        
        m_demodTimeGate = TimeGateSettings();
        m_aclrTimeGate = TimeGateSettings();
        
        m_measEvm = false;
        m_measEutra = false;
        m_measUTRATDD1 = false;
        m_measUTRATDD2 = false;
        m_measUTRAFDD1 = false;
        m_measUTRAFDD2 = false;

        m_enableTime = false;
        m_enableConstellation = false;

        
        m_measUtra1 = false;
        m_measUtra2 = false;
        m_refSampleRate = 0.0;
        m_refArrayCache.Clear();
    }

    RfSupportUtility::HtmlTable<3> Internal_LteMeasure::GetSignalDisplayTable(const StringS workspaceName) const
    {
        RfSupportUtility::HtmlTable<3> signalParams(workspaceName, "Signal", "Signal Characteristics", {"", "Value", "Unit"});
            
        StringS bws;
        StringS uns;
        ToString(m_channelBandwidth,bws, uns);
        StringS waveName = m_waveformName ? *m_waveformName : "N/A";

        signalParams.AddRow({"Waveform Name", waveName, ""});
        signalParams.AddRow({"Channel Bandwidth", bws, uns});
        signalParams.AddRow({"Period",        CONV.FloatToString(m_signalPeriod*1e3), "ms"});
        signalParams.AddRow({"CP Type",        ToString(m_cpType), ""});
        signalParams.AddRow({"Frame Structure",ToString(m_frameType), ""});
        signalParams.AddRow({"Direction",      ToString(m_linkDirection), ""});
        signalParams.AddRow({"UDC Config",     ToString(m_udConfig), ""});

        return signalParams;
    }
    
    RfSupportUtility::HtmlTable<3> Internal_LteMeasure::GetDemodDisplayTable(const StringS workspaceName) const
    {
        RfSupportUtility::HtmlTable<3> demodParams(workspaceName, "Demodulation", "Demodulation Settings", {"", "Value", "Unit"});
        demodParams.AddRow({"Synchronization Mode",   ToString(m_syncMode), ""});
        demodParams.AddRow({"Equalization Mode",      ToString(m_eqMode), ""});
        demodParams.AddRow({"Frequency Offset Mode",  ToString(m_cfoMode), ""});
        demodParams.AddRow({"3GPP EVM Window",        ToString(m_windowMode), ""});
        demodParams.AddRow({"Resampling Mode",        ToString(m_resampMode), ""});
        demodParams.AddRow({"Demod Start Time",RfSupportUtility::PackMultisiteFloatIntoString(m_demodTimeGate.startTime*1e3), "ms"});
        demodParams.AddRow({"Demod Duration",      CONV.FloatToString(m_demodTimeGate.duration*1e3), "ms"});
        demodParams.AddRow({"DC Offset Correction",   ToString(m_dcOffset), ""});
        demodParams.AddRow({"IQ Imbalance Correction", ToString(m_iqImbalance), ""});

        demodParams.AddRow({"ACLR Start Time", RfSupportUtility::PackMultisiteFloatIntoString(m_aclrTimeGate.startTime*1e3), "ms"});
        demodParams.AddRow({"ACLR Duration", CONV.FloatToString(m_aclrTimeGate.duration*1e3), "ms"});

        return demodParams;
    }

    std::ostream& operator<<(std::ostream& os, const Internal_LteMeasure& meas)
    {
        StringS workspaceName = "RFMeasurement: "+ meas.m_measurementId;

        os << meas.GetGeneralDisplayTable(workspaceName);
        os << meas.GetDspDisplayTable(workspaceName);    
        os << meas.GetSignalDisplayTable(workspaceName);
        os << meas.GetDemodDisplayTable(workspaceName);

        return os;
    }

    void Internal_LteMeasure::Display()
    {
        StringS workspaceName = "RFMeasurement: "+ m_measurementId;

        GetGeneralDisplayTable(workspaceName).Display();
        GetDspDisplayTable(workspaceName).Display();
        GetSignalDisplayTable(workspaceName).Display();
        GetDemodDisplayTable(workspaceName).Display();
    }

    void Internal_LteMeasure::Prepare()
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

    void Internal_LteMeasure::StartProcessing()
    {
        if(m_state == MEASURE_STATE::STARTED)
        {
            m_state = MEASURE_STATE::DONE;
            BoolM1D captureTimeout = RF.Wait(m_Pins);

            // If user calls WaitForCapture they can retrieve and handle timeouts without error. 
            // Otherwise we can assume they are not expecting a timeout so we can throw an error if we catch it internally
            if (captureTimeout.AnyEqual(true))
            {
                UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, "LteRFMeasurement::StartProcessing:: Measurement Timed Out!", UTL_VOID, NO_SITES, m_measurementId, __FILE__, __LINE__);
            }
            
        }
        if(m_state != MEASURE_STATE::DONE)
        {
                UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "LteRFMeasurement::StartProcessing::ERROR::The capture has not been started. Please be sure to call StartMeasurement before calling StartProcessing", UTL_VOID, NO_SITES, m_measurementId,  __FILE__, __LINE__);
        }
        
        m_state = MEASURE_STATE::PROCESSING;
    
        CheckOverrange();
        StartCalcs();
        StartProcessingPower();
    }

    void Internal_LteMeasure::StartProcessing(const PinM& pin, const FloatS& sampleRate, const FloatM1D& timeDomain)
    {
        m_state = MEASURE_STATE::PROCESSING;
        FloatM1D localTimeDomain = timeDomain;

        if(sampleRate != m_sampleRate)
        {
            double bw  = (m_sampleRate < sampleRate) ? m_sampleRate : static_cast<double>(sampleRate);
            Channelizer myChan(sampleRate, true, 0.0);
            myChan.AddChannel(0.0, bw, m_sampleRate);
            myChan.Channelize(localTimeDomain);
            myChan.RetrieveTimeDomain(0, localTimeDomain);
            localTimeDomain/=localTimeDomain.GetSize();
        }

        LteCalc calcObj(m_measurementId, pin);
        VSA.HW.StartCalcs(calcObj, localTimeDomain, m_sampleRate, true);
    }

    LTE_RESAMPLE_MODE Internal_LteMeasure::ConvResampleModes(ResamplingMode mode)
    {
        switch(mode)
        {
            case ResamplingMode::DOWNSAMPLE_ONLY: 
                return(LTE_DOWNSAMPLE_ONLY);  
            case ResamplingMode::RESAMPLE_REFERENCE: 
                return(LTE_RESAMPLE_REF);
            case ResamplingMode::NO_RESAMPLING: 
                return(LTE_RESAMPLE_NONE);
            default:
                    UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteMeasurement::ConvResampleModes::Invalid Resampling Mode", UTL_VOID, NO_SITES, m_measurementId,  __FILE__, __LINE__);
        };
    
        return(LTE_RESAMPLE_NONE);
    };
    
    int Internal_LteMeasure::LteBandwidthToTableIndex(const LTE_BANDWIDTH bandwidth)
    {
        int idx = 6;
        switch(bandwidth)
        {
            case(LTE_BW_200KHZ):
                idx = 0;
                break;
            case(LTE_BW_1p4MHZ):
                idx = 1;
                break;
            case(LTE_BW_3MHZ):
                idx = 2;
                break;
            case(LTE_BW_5MHZ):
                idx = 3;
                break;
            case(LTE_BW_10MHZ):
                idx = 4;
                break;
            case(LTE_BW_15MHZ):
                idx = 5;
                break;
            case(LTE_BW_20MHZ):
                idx = 6;
                break;
            default:
                UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "LteMeasurement::LteBandwidthToTableIndex: ERROR invalid LTE bandwidth", UTL_VOID, NO_SITES,IntS(static_cast<int>( bandwidth)),  __FILE__, __LINE__);

        };
    
        return(idx);
    }

    StringS Internal_LteMeasure::ToString(const LTE_IQ_IMBALANCE_CALC& type) const
    {
        StringS outString;
        switch(type)
        {
            case(LTE_IQ_IMBALANCE_CALC::IQ_IMBALANCE_OFF):
                outString = "Correction off";
                break;
            case(LTE_IQ_IMBALANCE_CALC::IQ_IMBALANCE_ON):
                outString = "Correction on";
                break;
            default:
                outString  = "INVALID_TYPE!!";
        };
        return outString;
    }

    StringS Internal_LteMeasure::ToString(const LTE_DC_CORRECTION& type) const
    {
        StringS outString;
        switch(type)
        {
            case(LTE_DC_CORRECTION::DC_CORRECTION_OFF):
                outString = "Correction off";
                break;
            case(LTE_DC_CORRECTION::DC_CORRECTION_ON):
                outString = "Correction on";
                break;
            default:
                outString  = "INVALID_TYPE!!";
        };
        return outString;
    }

    StringS Internal_LteMeasure::ToString(const LTE_SYNC_MODE& type) const
    {
        StringS outString;
        switch(type)
        {
            case(LTE_SYNC_MODE::FREE_RUN):
                outString = "Free Run";
                break;
            case(LTE_SYNC_MODE::TRIGGERED_BURST):
                outString = "Triggered Burst";
                break;
            default:
                outString  = "INVALID_TYPE!!";
        };
        return outString;
    }

    StringS Internal_LteMeasure::ToString(const LTE_EQ_MODE& type) const
    {
        StringS outString;
        switch(type)
        {
            case(LTE_EQ_MODE::DMRS):
                outString = "DMRS";
                break;
            case(LTE_EQ_MODE::DMRS_AND_DATA):
                outString = "DMRS and DATA";
                break;
            default:
                outString  = "INVALID_TYPE!!";
        };
        return outString;
    }

    StringS Internal_LteMeasure::ToString(const LTE_EVM_WINDOW& type) const
    {
        StringS outString;
        switch(type)
        {
            case(LTE_EVM_WINDOW::WINDOW_MODE_OFF):
                outString = "Window off";
                break;
            case(LTE_EVM_WINDOW::WINDOW_MODE_ON):
                outString = "Window on";
                break;
            default:
                outString  = "INVALID_TYPE!!";
        };
        return outString;
    }

    StringS Internal_LteMeasure::ToString(const ResamplingMode& type) const
    {
        StringS outString;
        switch(type)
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

    StringS Internal_LteMeasure::ToString(const LTE_CFO_MODE& type) const
    {
        StringS outString;
        switch(type)
        {
            case(LTE_CFO_MODE::CFO_OFF):
                outString = "Frequency Correction Off";
                break;
            case(LTE_CFO_MODE::CFO_ON):
                outString = "Frequency Correction On";
                break;
            default:
                outString  = "INVALID_TYPE!!";
        };
        return outString;
    }

    StringS Internal_LteMeasure::ToString(const LTE_FRAME_STRUCTURE type) const
    {
        StringS outString;
        switch(type)
        {
            case(LTE_FRAME_UNDEFINED):
                outString = "Undefined";
                break;
            case(LTE_FRAME_TDD):
                outString = "TDD";
                break;
            case(LTE_FRAME_FDD):
                outString = "FDD";
                break;
                
            default:
                outString = "INVALID_TYPE!!";

        };
        return outString;
    }

    StringS Internal_LteMeasure::ToString(const LTE_CP_TYPE type) const
    {
        StringS outString;
        switch(type)
        {
            case(LTE_CP_UNDEFINED):
                outString = "Undefined";
                break;
            case(LTE_NCP):
                outString = "NCP";
                break;
            case(LTE_ECP):
                outString = "ECP";
                break;  
            default:
                outString = "INVALID_TYPE!!";

        };
        return outString;
    }

    StringS Internal_LteMeasure::ToString(const LTE_LINK_DIRECTION direction) const
    {
        StringS outString;
        switch(direction)
        {
            case(LTE_CP_UNDEFINED):
                outString = "Undefined";
                break;
            case(LTE_UPLINK):
                outString = "Uplink";
                break;
            case(LTE_DOWNLINK):
                outString = "Downlink";
                break;
            default:
                outString = "INVALID_TYPE!!";

        };
        return outString;
    }
    
    StringS Internal_LteMeasure::ToString(const LTE_UD_CONFIG udc) const
    {
        StringS outString;
        outString = CONV.IntToString(static_cast<int>(udc));
        if(udc == LTE_TDD_UD_CONFIG_NONE)
            outString = "N/A";

        return outString;
    }        
    
    void Internal_LteMeasure::ToString(const LTE_BANDWIDTH bandwidth,StringS &bwString, StringS &unitString) const
    {
        switch(bandwidth)
        {
            case(LTE_BW_200KHZ):
                bwString="200";
                unitString = "KHz";
                break;
            case(LTE_BW_1p4MHZ):
                bwString="1.4";
                unitString = "MHz";
                break;
            case(LTE_BW_3MHZ):
                bwString="3";
                unitString = "MHz";
                break;
            case(LTE_BW_5MHZ):
                bwString="5";
                unitString = "MHz";
                break;
            case(LTE_BW_10MHZ):
                bwString="10";
                unitString = "MHz";
                break;
            case(LTE_BW_15MHZ):
                bwString="15";
                unitString = "MHz";
                break;
            case(LTE_BW_20MHZ):
                bwString="20";
                unitString = "MHz";
                break;
            default:
                bwString = "INVALID_TYPE!!";


        };
    }

    void Internal_LteMeasure::DetermineSamplingParameters() 
    {
        using measType = RfMeasureConstants::LteMeasurementType;

        

        auto getDecimation = [this](measType type, LTE_BANDWIDTH bandwidth) 
        {
            if ( !GetSpectrumOptimizationEnabled() )    // if spectrum optimization was enabled, use the lower sample rate while also optimizing the spectrum ! ! ! 
                { return RfMeasureConstants::LteMsrDecimation1966p08[static_cast<int>(type)][ static_cast<int>(LteBandwidthToTableIndex(bandwidth))];
                }
            else
                { return RfMeasureConstants::LteMsrDecimationOpt1966p08[static_cast<int>(type)][ static_cast<int>(LteBandwidthToTableIndex(bandwidth))];
                }
        };   
        m_converterRate = 1966.08e6;
        
#if 1
        std::vector<int> possibleDecimation;
        possibleDecimation.reserve(static_cast<int>(measType::numelements));

        if (! isAnyMeasEnabled() )
        {
            UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "LteRFMeasurement::ValidateSetup::Error::All measurements are disabled!", UTL_VOID, NO_SITES,  m_measurementId,  __FILE__, __LINE__);            
            return;     // This will fail in ValidateSetup and ERROR out to the user, but should we error out here, also? 
        }

        if( m_measPower    ) possibleDecimation.push_back(getDecimation(measType::POWER, m_channelBandwidth)); 
        if( m_measEvm      ) possibleDecimation.push_back(getDecimation(measType::EVM, m_channelBandwidth));
        if( m_measEutra    ) possibleDecimation.push_back(getDecimation(measType::EUTRA, m_channelBandwidth));
        if( m_measUTRATDD1 ) possibleDecimation.push_back(getDecimation(measType::UTRATDD1, m_channelBandwidth));
        if( m_measUTRATDD2 ) possibleDecimation.push_back(getDecimation(measType::UTRATDD2, m_channelBandwidth));
        if( m_measUTRAFDD1 ) possibleDecimation.push_back(getDecimation(measType::UTRAFDD1, m_channelBandwidth));
        if( m_measUTRAFDD2 ) possibleDecimation.push_back(getDecimation(measType::UTRAFDD2, m_channelBandwidth));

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
    
    double Internal_LteMeasure::GetEnvelopeTrigFilter()
    {
        if(m_cpType == LTE_CP_TYPE::LTE_NCP)
        {
            return 71.354e-6; // symbol period of smallest symbol
        }
        
        return 83.333e-6;
    }
    

    void Internal_LteMeasure::PrepareAclr()
    {
        if(MEAS_DEBUG_TAGS) { std::cout<<"Trace: PrepareAclr()"<<std::endl; }
        m_measUTRATDD1 = false;
        m_measUTRATDD2 = false;
        m_measUTRAFDD1 = false;
        m_measUTRAFDD2 = false;
        

        if(m_frameType == LTE_FRAME_STRUCTURE::LTE_FRAME_TDD)
        {
            if(m_measUtra1) { m_measUTRATDD1 = true; }
            if(m_measUtra2) { m_measUTRATDD2 = true; }
        }
        else
        {
            if(m_measUtra1) { m_measUTRAFDD1= true; }
            if(m_measUtra2) { m_measUTRAFDD2 = true; }
        }
        
        
        //If the user hasn't set a duration for the aclr measurement, then default to the entire capture    

        m_aclrTimeGate.SetTimeGate(0.0, m_signalPeriod, OVERWRITE::TRY);
        
    }

    void Internal_LteMeasure::PrepareDemodulation()
    {
        if(MEAS_DEBUG_TAGS) { std::cout<<"Trace: PrepareDemodulation()"<<std::endl; }

        //If the user hasn't set a duration for the demod measurement, then default to the entire capture    
        m_demodTimeGate.SetTimeGate(0.0, m_signalPeriod, OVERWRITE::TRY);
        
    }
    
    bool Internal_LteMeasure::isAnyMeasEnabled()
    {
        bool result = false;
        result = m_measPower    ||
                 m_measEvm      ||
                 m_measEutra    ||
                 m_measUtra1    ||
                 m_measUtra2;
        return result;
    }


    bool Internal_LteMeasure::ValidateSetup()
    {
        bool status = true;
        
        if (! isAnyMeasEnabled() )
        {
            UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "LteRFMeasurement::ValidateSetup::Error::All measurements are disabled!", UTL_VOID, NO_SITES,  m_measurementId,  __FILE__, __LINE__);
            status = false;
            return status;
        }
        
        if(m_Pins == UTL_VOID)
        {
            UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "LteRFMeasurement::ValidateSetup::Error::The pins have not been set!", UTL_VOID, NO_SITES,  m_measurementId,  __FILE__, __LINE__);

            status = false;
        }

        if(m_signalPeriod == 0)
        {
            UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "LteRFMeasurement::ValidateSetup::Error::Capture Period cannot be 0!", UTL_VOID, NO_SITES,  m_measurementId,  __FILE__, __LINE__);

            status = false;
        }

        using measType = RfMeasureConstants::LteMeasurementType;

        auto isValid = [this](measType type, LTE_BANDWIDTH bandwidth) {
            return RfMeasureConstants::LteMeasureValid[static_cast<int>(type)][ static_cast<int>(LteBandwidthToTableIndex(bandwidth))];
        };

        if( m_measUTRATDD1 && ( isValid(measType::UTRATDD1, m_channelBandwidth) == false ))
        {
            UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "LteRFMeasurement::ValidateSetup::Error::UTRA 1 ACLR Measurement is not supported for this frame type and channel bandwidth!", UTL_VOID, NO_SITES,  m_measurementId,  __FILE__, __LINE__);
            status = false;
        }

        if( m_measUTRATDD2 && ( isValid(measType::UTRATDD2, m_channelBandwidth) == false ))
        {
            UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "LteRFMeasurement::ValidateSetup::Error::UTRA 2 ACLR Measurement is not supported for this frame type and channel bandwidth!", UTL_VOID, NO_SITES,  m_measurementId,  __FILE__, __LINE__);
            status = false;
        }
        

        if( m_measUTRAFDD1 && ( isValid(measType::UTRAFDD1, m_channelBandwidth) == false ))
        {
            UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "LteRFMeasurement::ValidateSetup::Error::UTRA 1 ACLR Measurement is not supported for this frame type and channel bandwidth!", UTL_VOID, NO_SITES,  m_measurementId,  __FILE__, __LINE__);
            status = false;
        }

        if( m_measUTRAFDD2 && ( isValid(measType::UTRAFDD2, m_channelBandwidth) == false ))
        {
            UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "LteRFMeasurement::ValidateSetup::Error::UTRA 2 ACLR Measurement is not supported for this frame type and channel bandwidth!", UTL_VOID, NO_SITES,  m_measurementId,  __FILE__, __LINE__);
            status = false;
        }

        return(status);
    }

    void Internal_LteMeasure::StartCalcs()
    {

        CheckOverrange();

        // TODO(jkondel): This can be improved by re-implemeing the StartCalcs with a PinML interface
        for (PinMLIter iter = m_Pins.Begin(); !iter.End(); ++iter)
        {
            LteCalc calcObj(m_measurementId, *iter);

            VSA.HW.StartCalcs(calcObj, m_calibrationMode, m_simData);
        }
    }

    void Internal_LteMeasure::PrepareCalcs()
    {
        boost::optional<RfModulation::RfWaveformInfo> wave(boost::none);
        if(m_waveformName) { wave = RfModulation::RfWaveformInfo(*m_waveformName); }
        //Setup the calcs for each pin in the list
        for(PinMLIter iter = m_Pins.Begin();!iter.End();++iter)
        {
            LteCalc calcObj (m_measurementId, *iter);
            calcObj.SignalSetSampleRate(m_sampleRate);
            
            if(m_waveformName)
                { 
                    calcObj.DemodLoadReferenceData(*wave);
                    
                }
            else 
            {
                if(m_refArrayCache.GetSize() > 0)
                calcObj.DemodLoadReferenceData(m_refArrayCache, m_refSampleRate, true);
            }
            m_refArrayCache.Resize(0);

            calcObj.SignalSetChannelBandwidth(m_channelBandwidth);
            calcObj.SignalSetCyclicPrefixType(m_cpType);
            calcObj.SignalSetFrameStructure(m_frameType);
            calcObj.SignalSetLinkDirection(m_linkDirection);
            calcObj.SignalSetUdConfiguration(m_udConfig);
            
        
            calcObj.DemodEnable(m_measEvm || (m_iqImbalance==LTE_IQ_IMBALANCE_CALC::IQ_IMBALANCE_ON));
            calcObj.DemodEnableEvmResult(m_measEvm);
            calcObj.DemodEnableIqImbalanceCalc(m_iqImbalance==LTE_IQ_IMBALANCE_CALC::IQ_IMBALANCE_ON);
            
            calcObj.DemodEnableCfoCorrection(m_cfoMode==LTE_CFO_MODE::CFO_ON);
            calcObj.DemodEnableDataEqualizer(m_eqMode==LTE_EQ_MODE::DMRS_AND_DATA);
            calcObj.DemodEnableEvmWindow(m_windowMode==LTE_EVM_WINDOW::WINDOW_MODE_ON);
            calcObj.DemodSetResamplingMode(ConvResampleModes(m_resampMode));
        
            calcObj.DemodEnableConstellationResult(m_enableConstellation);
            calcObj.DemodEnableTimeDomainResult(m_enableTime);
            
            calcObj.DemodEnableDcOffsetCorrection(m_dcOffset==LTE_DC_CORRECTION::DC_CORRECTION_ON);
            
            
            IntM demodStartOffset = m_demodTimeGate.computeStartSample(m_sampleRate);
            IntS demodAnalysisSamples = m_demodTimeGate.computeTotalSamples(m_sampleRate);
            
            calcObj.DemodSetCalcSamples(demodAnalysisSamples);  
            calcObj.DemodSetOffsetSamples(demodStartOffset);
            
            
            if(m_syncMode == LTE_SYNC_MODE::FREE_RUN)
                calcObj.DemodSetSyncMode(LTE_FREE_RUN);
            else
                calcObj.DemodSetSyncMode(LTE_TRIGGERED);
                
            calcObj.AclrEnableEUTRA(m_measEutra);
            calcObj.AclrEnableUTRA1(m_measUTRAFDD1 || m_measUTRATDD1);
            calcObj.AclrEnableUTRA2(m_measUTRAFDD2 || m_measUTRATDD2);
            
            IntM aclrStartOffset = m_aclrTimeGate.computeStartSample(m_sampleRate);
            IntS aclrAnalysisSamples = m_aclrTimeGate.computeTotalSamples(m_sampleRate);
            
            calcObj.AclrSetCalcSamples(aclrAnalysisSamples); 
            calcObj.AclrSetOffsetSamples(aclrStartOffset);
            calcObj.DemodEnableSpectrumOptimization(GetSpectrumOptimizationEnabled());
            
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
    ///////////////////////////////////////////////////////////
    //Signal Description
    ///////////////////////////////////////////////////////////
    void Internal_LteMeasure::SignalDescribeFromWaveform(const RfModulation::RfWaveformInfo &waveformInfo)
    {
        UnsignedS numCarriers = waveformInfo.GetNumCarriers();
        
        if(numCarriers>1)
        {
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, "LteMeasurement::SignalDescribeFromWaveform::Warning::Internal_LteMeasure supports single carrier waveforms only. Using Carrier #1.", UTL_VOID, NO_SITES,  m_measurementId,  __FILE__, __LINE__);
        }
        RfModulation::InfoType type = waveformInfo.GetWaveformInfo(0); //Only support the first carrier
        if(type!=RfModulation::InfoType::LTE)
        {
            UTL_ReportError( UTL_ERR_GENERIC_CRITICAL, "LteMeasurement::SignalDescribeFromWaveform::ERROR::The Waveform is not a LTE signal.", UTL_VOID, NO_SITES, m_measurementId,  __FILE__, __LINE__);
        }
        
        RfModulation::LteWaveformInfo wave(waveformInfo);
        
    // TODO(jkondel): Review these enums, they dont match 1:1
        SignalSetChannelBandwidth(wave.GetChannelBandwidth());
        SignalSetCyclicPrefixType(wave.GetCpType());
        SignalSetLinkDirection(wave.GetLinkDirection());
        SignalSetFrameType(wave.GetFrameStructure());
        SignalSetUplinkDownlinkConfiguration(wave.GetUdConfig());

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
            
    
            
    void Internal_LteMeasure::SignalLoadReferenceData(const RfModulation::RfWaveformInfo &waveformInfo)
    {
        m_waveformName =waveformInfo.GetWaveId(); // reference data is extracted in calc, only need to save name to pass to calc in prepare
    }

    void Internal_LteMeasure::SignalLoadReferenceData(const FloatM1D &refArray, const FloatS &refSampleRate, const BoolS &forceReload)
    {
        if(forceReload)
        {
            m_refArrayCache = refArray;
            m_refSampleRate = refSampleRate;
        }
    }
            
    void Internal_LteMeasure::SignalSetChannelBandwidth(const LTE_BANDWIDTH bandwidth)
    {
        m_channelBandwidth = bandwidth;
    }

    void Internal_LteMeasure::SignalSetCyclicPrefixType(const LTE_CP_TYPE cpType)
    {
        m_cpType = cpType;
    }

    void Internal_LteMeasure::SignalSetLinkDirection(const LTE_LINK_DIRECTION linkDirection)
    {
        m_linkDirection = linkDirection;
    }

    void Internal_LteMeasure::SignalSetFrameType(const LTE_FRAME_STRUCTURE frameType)
    {
        m_frameType = frameType;
    }

    void Internal_LteMeasure::SignalSetUplinkDownlinkConfiguration(const LTE_UD_CONFIG udConfig)
    {
        m_udConfig = udConfig;
    }
            
    /////////////////////////////////
    //Demodulation Configuration
    /////////////////////////////////
    void Internal_LteMeasure::DemodSetSyncMode(const LTE_SYNC_MODE &syncMode)
    {
        m_syncMode = syncMode;
    }

    void Internal_LteMeasure::DemodSetDataEqualizer(const LTE_EQ_MODE eqMode)
    {
        m_eqMode = eqMode;
    }

    void Internal_LteMeasure::DemodSetCFOCorrection(const LTE_CFO_MODE cfoMode)
    {
        m_cfoMode = cfoMode;
    }

    void Internal_LteMeasure::DemodSetEvmWindow(const LTE_EVM_WINDOW windowMode)
    {
        m_windowMode = windowMode;
    }

    void Internal_LteMeasure::DemodSetResamplingMode(const ResamplingMode resampMode)
    {
        m_resampMode = resampMode;
    }
            
    void Internal_LteMeasure::DemodSetTimeGate(const FloatM &dataStartTime, const FloatS &dataDuration)
    {
        if(dataStartTime < 0 || dataDuration < 0)
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, 
                "LteRFMeasurement::DemodSetTimeGate Start time and duration cannot be negative!", 
                UTL_VOID, 
                NO_SITES, 
                m_measurementId, 
                __FILE__, __LINE__);

                return;
        }
        m_demodTimeGate.SetTimeGate(dataStartTime, dataDuration, OVERWRITE::FORCE);
    }

    void Internal_LteMeasure::DemodSetTimeGate(const RfModulation::RfWaveformInfo &waveformInfo, const FloatM &gateStartOffset, const FloatM &gateStopOffset)
    {
        const auto err = m_demodTimeGate.SetTimeGate(waveformInfo, gateStartOffset, gateStopOffset);

        if(err < 0)
        {
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, "DemodTimeGateSetup::Warning::RfWaveform has no information about burst samples. Cannot set time gate from waveform info!", UTL_VOID, NO_SITES,  m_measurementId,  __FILE__, __LINE__);
        }
    }

    void Internal_LteMeasure::DemodSetDcOffsetCorrection(const LTE_DC_CORRECTION dcCorr)
    {
        m_dcOffset = dcCorr;
    }
    
            
    ////////////////////////////////////
    //ACLR Configuration
    ///////////////////////////////////
    void Internal_LteMeasure::ACLRSetTimeGate(const FloatM &dataStartTime, const FloatS &dataDuration)
    {
        if(dataStartTime < 0 || dataDuration < 0)
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, 
                "LteRFMeasurement::ACLRSetTimeGate Start time and duration cannot be negative!", 
                UTL_VOID, 
                NO_SITES, 
                m_measurementId, 
                __FILE__, __LINE__);
                
                return;
        }
        m_aclrTimeGate.SetTimeGate(dataStartTime, dataDuration, OVERWRITE::FORCE);
    }
    
    void Internal_LteMeasure::ACLRSetTimeGate(const RfModulation::RfWaveformInfo &waveformInfo, const FloatM &gateStartOffset, const FloatM &gateStopOffset)
    {
        const auto err = m_aclrTimeGate.SetTimeGate(waveformInfo, gateStartOffset, gateStopOffset);

        if(err < 0)
        {
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, "ACLRTimeGateSetup::Warning::RfWaveform has no information about burst samples. Cannot set time gate from waveform info!", UTL_VOID, NO_SITES,  m_measurementId,  __FILE__, __LINE__);
        }
    }
            
    /////////////////////////////////
    //Harmonics Configuration
    /////////////////////////////////

    // TODO(jkondel) Implement harmonic apis


    /////////////////////////////////
    //Results Control
    /////////////////////////////////

    void Internal_LteMeasure::EnableAclrEUTRAResult(const BoolS& enableEUTRA)
    {
        m_measEutra = enableEUTRA;
    }

    void Internal_LteMeasure::EnableAclrUTRA1Result(const BoolS& enableUTRA1)
    {
        m_measUtra1 = enableUTRA1;
    }

    void Internal_LteMeasure::EnableAclrUTRA2Result(const BoolS& enableUTRA2)
    {
        m_measUtra2 = enableUTRA2;
    }
        
    void Internal_LteMeasure::EnableEVMResult(const BoolS& enableEvm)
    {
        m_measEvm = enableEvm;
    }

    void Internal_LteMeasure::EnableConstellationResult(const BoolS& value)
    {
        m_enableTime = value;
    }
    
    void Internal_LteMeasure::EnableTimeDomainResult(const BoolS& value)
    {
        m_enableConstellation = value;
    }

    void Internal_LteMeasure::EnableIqImbalanceResult(const BoolS& enableIQimbalance)
    {
        if(enableIQimbalance)
            m_iqImbalance = LTE_IQ_IMBALANCE_CALC::IQ_IMBALANCE_ON;
        else
            m_iqImbalance = LTE_IQ_IMBALANCE_CALC::IQ_IMBALANCE_OFF;

    }
    
    
    BoolS Internal_LteMeasure::ReadDataEvm(const PinM &pin, FloatM &result)
    {
        BoolS captureTimeout = false;   
        // TODO(lzakrajs) implement timeout
        auto ptr = m_results.get(pin);
        if(!ptr)
            return captureTimeout;

        ptr->DemodGetDataEvm();

        return(captureTimeout);
    }
        
        
    //////////////////////////////
    //Debug
    //////////////////////////////
    // TODO(lzakrajs) add option to add label
    void Internal_LteMeasure::PlotResults(const PinM &pin)
    {
        auto ptr = m_results.get(pin);
        if(!ptr)
            return;

        ptr->Plot();
        
    }

    FloatM Internal_LteMeasure::GetRmsEvmPercent(const PinM &pin) const
    {
        auto ptr = m_results.get(pin);
        if(!ptr)
            return DEFAULT_FLOAT;

        return ptr->DemodGetRmsEvmPercent();
    }

    FloatM Internal_LteMeasure::GetRmsEvmDb(const PinM &pin) const
    {
        auto ptr = m_results.get(pin);
        if(!ptr)
            return DEFAULT_FLOAT;

        return ptr->DemodGetRmsEvmDb();
    }

    FloatM Internal_LteMeasure::GetDataEvm(const PinM &pin)         const
    {
        auto ptr = m_results.get(pin);
        if(!ptr)
            return DEFAULT_FLOAT;

        return ptr->DemodGetDataEvm();
    }
    FloatM Internal_LteMeasure::GetIQOffset(const PinM &pin)        const
    {
        auto ptr = m_results.get(pin);
        if(!ptr)
            return DEFAULT_FLOAT;

        return ptr->DemodGetIQOffset();
    }

    FloatM Internal_LteMeasure::GetGainImbalance(const PinM &pin)   const
    {
        auto ptr = m_results.get(pin);
        if(!ptr)
            return DEFAULT_FLOAT;

        return ptr->DemodGetGainImbalance();
    }

    FloatM Internal_LteMeasure::GetQuadratureError(const PinM &pin)   const
    {
        auto ptr = m_results.get(pin);
        if(!ptr)
            return DEFAULT_FLOAT;

        return ptr->DemodGetQuadratureError();
    }

    FloatM Internal_LteMeasure::GetCarrierFrequencyOffset(const PinM &pin)   const
    {
        auto ptr = m_results.get(pin);
        if(!ptr)
            return DEFAULT_FLOAT;
            
        return ptr->DemodGetCarrierFrequencyOffset();
    }  

    FloatM Internal_LteMeasure::GetRmsMagError(const PinM &pin)   const
    {
        auto ptr = m_results.get(pin);
        if(!ptr)
            return DEFAULT_FLOAT;

        return ptr->DemodGetRmsMagError();
    }

    FloatM Internal_LteMeasure::GetRmsPhaseError(const PinM &pin)   const
    {
        auto ptr = m_results.get(pin);
        if(!ptr)
            return DEFAULT_FLOAT;

        return ptr->DemodGetRmsPhaseError();
    }   

    FloatM Internal_LteMeasure::GetMaxDataEvm(const PinM &pin)   const
    {
        auto ptr = m_results.get(pin);
        if(!ptr)
            return DEFAULT_FLOAT;

        return ptr->DemodGetMaxDataEvm();
    }   

    FloatM Internal_LteMeasure::GetMaxDataEvmLocation(const PinM &pin)   const
    {
        auto ptr = m_results.get(pin);
        if(!ptr)
            return DEFAULT_FLOAT;

        return ptr->DemodGetMaxDataEvmLocation();
    }   

    FloatM Internal_LteMeasure::GetRmsEvmHiWindow(const PinM &pin)   const
    {
        auto ptr = m_results.get(pin);
        if(!ptr)
            return DEFAULT_FLOAT;

        return ptr->DemodGetRmsEvmHiWindow();
    }

    FloatM Internal_LteMeasure::GetRmsEvmLoWindow(const PinM &pin)   const
    {
        auto ptr = m_results.get(pin);
        if(!ptr)
            return DEFAULT_FLOAT;

        return ptr->DemodGetRmsEvmLoWindow();
    }

    FloatM Internal_LteMeasure::GetMagErrorHiWindow(const PinM &pin)   const
    {
        auto ptr = m_results.get(pin);
        if(!ptr)
            return DEFAULT_FLOAT;

        return ptr->DemodGetMagErrorHiWindow();
    }

    FloatM Internal_LteMeasure::GetMagErrorLoWindow(const PinM &pin)   const
    {
        auto ptr = m_results.get(pin);
        if(!ptr)
            return DEFAULT_FLOAT;

        return ptr->DemodGetMagErrorLoWindow();
    }   

    FloatM Internal_LteMeasure::GetPhaseErrorHiWindow(const PinM &pin)   const
    {
        auto ptr = m_results.get(pin);
        if(!ptr)
            return DEFAULT_FLOAT;

        return ptr->DemodGetPhaseErrorHiWindow();
    }

    FloatM Internal_LteMeasure::GetPhaseErrorLoWindow(const PinM &pin)   const
    {
        auto ptr = m_results.get(pin);
        if(!ptr)
            return DEFAULT_FLOAT;

        return ptr->DemodGetPhaseErrorLoWindow();
    }
    
    FloatM Internal_LteMeasure::GetExecutionTime(const PinM &pin)   const
    {
        auto ptr = m_results.get(pin);
        if(!ptr)
            return DEFAULT_FLOAT;

        return ptr->DemodGetExecutionTime();
    }

    FloatM1D Internal_LteMeasure::GetConstellation(const PinM &pin)
    {
        auto ptr = m_results.get(pin);
        if(!ptr)
            return FloatM1D(DEFAULT_FLOAT);

        return ptr->DemodGetConstellation();
    }

    FloatM1D Internal_LteMeasure::GetMeasuredTimeDomain(const PinM &pin)
    {
        auto ptr = m_results.get(pin);
        if(!ptr)
            return FloatM1D(DEFAULT_FLOAT);

        return ptr->DemodGetMeasuredTimeDomain();
    }

    FloatM Internal_LteMeasure::GetAclrResult(const PinM &pin, const LteAclrChannelType &ChannelType, const AclrChannel &Channel)
    {
        auto ptr = m_results.get(pin);
        if(!ptr)
            return DEFAULT_FLOAT;

        return ptr->GetAclrResult(ChannelType, Channel);
    }

    FloatM Internal_LteMeasure::GetAclrResultAbs(const PinM &pin, const LteAclrChannelType &ChannelType, const AclrChannel &Channel)
    {
        auto ptr = m_results.get(pin);
        if(!ptr)
            return DEFAULT_FLOAT;

        return ptr->GetAclrResultAbs(ChannelType, Channel);
    }

    FloatM Internal_LteMeasure::GetAclrCenterChannelPower(const PinM &pin)
    {
        auto ptr = m_results.get(pin);
        if(!ptr)
            return DEFAULT_FLOAT;

        return ptr->GetAclrCenterChannelPower();
    }

    FloatM Internal_LteMeasure::GetExecutionTime(const PinM &pin)
    {
        auto ptr = m_results.get(pin);
        if(!ptr)
            return DEFAULT_FLOAT;

        return ptr->DemodGetExecutionTime();
    }

} // namespace APPS
} // namespace UTL