// Copyright Cohu 2023
#include <map>

#include "Internal_BaseMeasure.h"
#include "MeasurementSupport.h"
#include "dev/UnisonDriver.h"

namespace UTL
{
namespace APPS
{
    constexpr bool BASE_DEBUG_TAGS = false;

    std::map<std::string, size_t> _globPowerRunId;
    std::map<std::string, FloatM> _globPowerResults;

    AccessManager<Internal_BaseMeasure>& measManager() 
    {
        static AccessManager<Internal_BaseMeasure> measLib;
        return measLib;
    }

    Internal_BaseMeasure::Internal_BaseMeasure(const std::string& measureName) : 
        m_measurementId(measureName.c_str()),
        m_deviceSerialNum(-1),
        m_powerResults(),
        m_centerFrequency(0),
        m_Pins(UTL_VOID),    
        m_refLevel(-999),  
        m_performanceMode(RF_PERFORMANCE_HIGH_SNR),
        m_calibrationMode(RF_DATA_CALIBRATED),
        m_enableFIR(true),
        m_NumAvgsUTP(1),
        m_triggerMode(MeasureTriggerMode::TRIGGER_SOFTWARE),
        m_syncRef(""),    
        m_triggerEdge(DSP_TRIGGER_RISING),
        m_triggerDelaySeconds(0),
        m_triggerdBmThreshold(0.0),
        m_signalPeriod(0.0), 
        m_siteMode(LOADED_SITES_TYPE),
        m_timeout(-1),
        m_dataTimeout(-1),
        
        m_powerTimeGate(),
        m_measPower(false),

        m_sampleRate(0.0),
        m_decimation(1),
        m_converterRate(0),
        m_numSamples(0), 
        m_powerDecimation(1), 
        m_measureFrequency(0),
        m_harmonicNum(1),
        
        m_simPower(UTL_VOID),
        m_state(MEASURE_STATE::INIT),
        m_checkOverrange(true),
        m_enableSpecOptimization(false)
    {

    }

    void Internal_BaseMeasure::Initialize()
    {
        m_deviceSerialNum = -1,
        m_powerResults.clear();
        m_centerFrequency = 0;
        m_Pins.Clear();    
        m_refLevel = -999;  
        m_performanceMode = RF_PERFORMANCE_HIGH_SNR;
        m_calibrationMode = RF_DATA_CALIBRATED;
        m_enableFIR = true;
        m_NumAvgsUTP = 1;
        m_triggerMode = MeasureTriggerMode::TRIGGER_SOFTWARE;
        m_syncRef = "";
        m_triggerEdge = DSP_TRIGGER_RISING;
        m_triggerDelaySeconds = 0;
        m_triggerdBmThreshold = 0.0;
        m_signalPeriod = 0.0;
        m_siteMode = LOADED_SITES_TYPE;
        m_timeout = -1;
        m_dataTimeout = -1;
        
        m_powerTimeGate = TimeGateSettings();
        m_measPower = false;

        m_sampleRate = 0.0;
        m_decimation = 1;
        m_converterRate = 0;
        m_numSamples = 0;
        m_powerDecimation = 1; 
        m_measureFrequency = 0;
        m_harmonicNum = 1;
        
        m_simPower.Clear();
        m_state = MEASURE_STATE::INIT;
        m_checkOverrange = true;
        m_enableSpecOptimization = false;

        InitializeDerived();
    }

    RfSupportUtility::HtmlTable<3> Internal_BaseMeasure::GetGeneralDisplayTable(const StringS& workspaceName) const
    {
        RfSupportUtility::HtmlTable<3> generalDisplay(workspaceName, "General", "General Settings", {"", "Value", "Unit"});
        generalDisplay.AddRow({"Measurement ID", m_measurementId, ""});
        generalDisplay.AddRow({"Pins",  m_Pins.GetText(), ""});
        generalDisplay.AddRow({"Center Frequency", CONV.FloatToString(m_centerFrequency/1e6), "MHz"});
        generalDisplay.AddRow({"Reference Level", RfSupportUtility::PackMultisiteFloatIntoString(m_refLevel), "dBm"});
        generalDisplay.AddRow({"Power Start Time", RfSupportUtility::PackMultisiteFloatIntoString(m_powerTimeGate.startTime/1e-3), "ms"});
        generalDisplay.AddRow({"Power Duration", CONV.FloatToString(m_powerTimeGate.duration/1e-3), "ms"});
        if (GetDataTimeout()>0)
        {   
            generalDisplay.AddRow({"DataTimeout", CONV.FloatToString(GetDataTimeout()),"ms"});
        }    
        return generalDisplay;
    }

    RfSupportUtility::HtmlTable<3> Internal_BaseMeasure::GetDspDisplayTable(const StringS& workspaceName) const
    {
        RfSupportUtility::HtmlTable<3> dspSettings(workspaceName, "Capture", "Capture Settings", {"", "Value", "Unit"});
        dspSettings.AddRow({"Capture Bandwidth",CONV.FloatToString( (m_sampleRate*0.8)*1e-6), "MHz"});
        dspSettings.AddRow({"Capture Period ", CONV.FloatToString( m_signalPeriod*1e3), "ms"});
        dspSettings.AddRow({"Sample Rate", CONV.FloatToString( m_sampleRate*1e-6), "MHz"});
        dspSettings.AddRow({"Converter Rate", CONV.FloatToString( m_converterRate*1e-6), "MHz"});
        dspSettings.AddRow({"Decimation",CONV.IntToString(  m_decimation), ""});
        dspSettings.AddRow({"Capture Samples",CONV.IntToString(  m_numSamples), "Complex Samples"});
        dspSettings.AddRow({"Calibration Mode", RfSupportUtility::CalModeToString(m_calibrationMode), ""});
        dspSettings.AddRow({"IF Equalization Enabled", RfSupportUtility::BoolToYesNo(m_enableFIR), ""});
        dspSettings.AddRow({"SpectrumOptimization Enabled", RfSupportUtility::BoolToYesNo(m_enableSpecOptimization), ""});

        StringS timeoutMode = (m_timeout > -1) ? "USER: " : "AUTO: ";
        dspSettings.AddRow({"Capture Timeout", CONV.FloatToString(GetCaptureTimeout()*1e3), "ms"});

        return dspSettings;
    }
    
    std::ostream& operator<<(std::ostream& os, const Internal_BaseMeasure& meas)
    {
        StringS workspaceName = "RFMeasurement: "+ meas.m_measurementId;

        os << meas.GetGeneralDisplayTable(workspaceName);
        os << meas.GetDspDisplayTable(workspaceName);

        return os;
    }

    void Internal_BaseMeasure::Display()
    {
        StringS workspaceName = "RFMeasurement: "+ m_measurementId;
        
        GetGeneralDisplayTable(workspaceName).Display();
        GetDspDisplayTable(workspaceName).Display();

    }

    void Internal_BaseMeasure::PreparePower()
    {
        if(BASE_DEBUG_TAGS) { std::cout<<"Trace: PreparePower()"<<std::endl; }
   
        
        m_powerTimeGate.SetTimeGate(0.0, m_signalPeriod, OVERWRITE::TRY);
        
       
    }

    void Internal_BaseMeasure::PrepareHardware()
    {
        if(BASE_DEBUG_TAGS) { std::cout<<"Trace: PrepareHardware()"<<std::endl; }
            
        StringS measureSetupId(m_measurementId+"_RF_MSR_SETUP");  
        StringS1D setups = RF.GetSetups();  
        
        bool defineSetup = true;
        if(setups.AnyEqual( measureSetupId) )
        {
        
            UTL_RF_SETUP_MANAGER::GetRFSetupManager()->SelectSetup(measureSetupId);
            PinML pinsSetup = UTL_RF_SETUP_MANAGER::GetRFSetupManager()->GetPins(RF_SETUP_MEASURE, 0); 
            if(pinsSetup.HasIntersection(m_Pins) && UTL_RF_SETUP_MANAGER::GetRFSetupManager()->GetResolved() && UTL_RF_SETUP_MANAGER::GetRFSetupManager()->IsMeasure())
            {
                defineSetup = false;
                if(BASE_DEBUG_TAGS) { std::cout<<"Reusing existing setup"<<std::endl; }
            }
            
        }
               
        if(defineSetup)
        {
            if(BASE_DEBUG_TAGS) { std::cout<<"Define setup"<<std::endl; }
            SitesContext ctx(m_siteMode);
            RF.DefineSetup(m_measurementId+"_RF_MSR_SETUP", m_Pins, RF_MEASURE);
            RF.SelectSetup(m_measurementId+"_RF_MSR_SETUP");
            RF.ResolveSetup(m_measurementId+"_RF_MSR_SETUP");
        }
        
        DSPFilterTypeS digitizerFilterType(DSP_FILTER_LOW_PASS);
        FloatS filterDigitizer(900e6);
        FloatS rfLoOffset(250e6);
        FloatS digLoFrequency(-250e6);
        RFFilterTypeS FilterTypeToUse(RF_FILTER_LOW_PASS);
        FloatS IfFilterFreqToUse(1e9);
        FloatS DiplexerToUse(400e6);
        
        RF.SetDigitizer(m_Pins, m_sampleRate, m_numSamples, digitizerFilterType, filterDigitizer,
                            RF_HIGH_PRECISION, m_NumAvgsUTP, RF_AVERAGE_UTP, 1,  rfLoOffset, RF_LO_FREQUENCY,
                            digLoFrequency);
        
        RF.SetMeasureUser(m_Pins, RF_SCALAR, m_refLevel, m_measureFrequency, rfLoOffset, FilterTypeToUse,
                        IfFilterFreqToUse, DiplexerToUse, m_performanceMode, RF_SYNC_MODE_SYNCHRONOUS, m_harmonicNum);

        if (m_enableFIR)
            RF.EnableTimeDomainCalibration(m_Pins);
        else
            RF.DisableTimeDomainCalibration(m_Pins);


        if(m_triggerMode ==  MeasureTriggerMode::TRIGGER_BUS)     
        {
            RF.ConnectTrigger(m_Pins, DSP_TRIGGER_START, m_syncRef, m_triggerEdge);
            RF.SetTriggerDelay(m_Pins, m_triggerDelaySeconds);
        }

        if(m_triggerMode == MeasureTriggerMode::TRIGGER_ENVELOPE)
        {
            // TODO(lzakrajs) add option to set the filter setting
            RF.ConnectTrigger(m_Pins, DSP_TRIGGER_ENVELOPE_DETECTOR, m_triggerEdge);
            RF.SetEnvelopeTriggerLevel(m_Pins, m_triggerdBmThreshold, GetEnvelopeTrigFilter(), m_triggerEdge, false);
            RF.SetTriggerDelay(m_Pins, m_triggerDelaySeconds);
        }   
        
        if(m_measPower)
        {
            UnsignedS windowval  = m_powerTimeGate.computeTotalSamples(m_sampleRate, m_powerDecimation);
            UnsignedM holdoffval = m_powerTimeGate.computeStartSample(m_sampleRate, m_powerDecimation);
            RF.SetMeasureEnvelopePowerM (m_Pins, windowval,holdoffval,m_powerDecimation);
        }
   
        RF.Prepare(); 
        RF.SetTimeout(GetCaptureTimeout());
    }

    FloatS Internal_BaseMeasure::GetCaptureTimeout() const
    {
        if(m_timeout > -1)
        {
            return m_timeout;
        }

        if(m_sampleRate == 0)
        {
            return 0;
        }

        return static_cast<double>(m_numSamples*m_NumAvgsUTP)/static_cast<double>(m_sampleRate) * 4.5;
    }
    
    BoolM1D Internal_BaseMeasure::WaitForCapture()
    {
        if(m_state == MEASURE_STATE::STARTED)
        {
            m_state = MEASURE_STATE::DONE;
            return RF.Wait(m_Pins);
        }

        return BoolM1D(false);
    }

    void Internal_BaseMeasure::CheckOverrange()
    {
        if(!m_checkOverrange)
            return;
            
        BoolM1D ovr;
        RF.ReadDigitizerOverrangeFlag(m_Pins, ovr, UTL_VOID);
        
        if(ovr.AnyEqual(true))
        {
                UTL_ReportError( UTL_ERR_GENERIC_WARNING, "Internal_BaseMeasure::CheckOverrange::Warning::Internal_BaseMeasure is clipping! Use SetReferenceLevel Api to adjust the expected power for the measurement", UTL_VOID, NO_SITES,  m_measurementId,  __FILE__, __LINE__);
        }
    }

    void Internal_BaseMeasure::SetCenterFrequency(const FloatS &centerFrequencyHz)
    {
        m_centerFrequency = centerFrequencyHz;
        m_measureFrequency = centerFrequencyHz; // only different if measurement has offset from center freq (ex. some harmonics)
    }

    void Internal_BaseMeasure::SetPins(const PinML &pins)
    {
        m_Pins=pins;
    }
            
    void Internal_BaseMeasure::SetCalibrationMode(const RF_DATA_MODE& calibrationMode, const BoolS& enableIFEqualization)
    {
        m_calibrationMode = calibrationMode;
        m_enableFIR = enableIFEqualization;
    }
            
    void Internal_BaseMeasure::SetReferenceLevel(const FloatM &refLevelDbm, const RF_PERFORMANCE& performanceMode)
    {
        m_refLevel = refLevelDbm;
        m_performanceMode = performanceMode;
    }

    void Internal_BaseMeasure::SetReferenceLevel(const FloatM &refLevelDbm)
    {
        m_refLevel=refLevelDbm;
        m_performanceMode = RF_PERFORMANCE_HIGH_SNR;
    }
            
    void Internal_BaseMeasure::SetDynamicRangeEnhancement(const IntS &numAvgs)
    {
        m_NumAvgsUTP = numAvgs;
    }

    void Internal_BaseMeasure::SignalSetPeriod(const FloatS& signalPeriod)
    {
        m_signalPeriod = signalPeriod;
    }

    void Internal_BaseMeasure::SetTriggerMode(const MeasureTriggerMode mode)
    {
        m_triggerMode = mode;
    }

    void Internal_BaseMeasure::SetSyncBusTrigger(const StringS &syncRef, const DSPTriggerEventS& whichEdge, FloatS& delaySeconds)
    {
        m_syncRef=syncRef;
        m_triggerEdge = whichEdge;
        m_triggerDelaySeconds = delaySeconds;
    }

    void Internal_BaseMeasure::SetEnvelopeTrigger(const FloatS &dBmThreshold, const DSPTriggerEventS& whichEdge, FloatS& delaySeconds)
    {
        m_triggerdBmThreshold = dBmThreshold;
        m_triggerEdge = whichEdge;
        m_triggerDelaySeconds = delaySeconds;
    }


    void Internal_BaseMeasure::PowerSetTimeGate(const FloatM &dataStartTime, const FloatS &dataDuration)
    {
        if(dataStartTime < 0 || dataDuration < 0)
        {
            UTL_ReportError(UTL_ERR_GENERIC_WARNING, 
                "RFMeasurement::PowerSetTimeGate Start time and duration cannot be negative!", 
                UTL_VOID, 
                NO_SITES, 
                m_measurementId, 
                __FILE__, __LINE__);
                
                return;
        }
        m_powerTimeGate.SetTimeGate(dataStartTime, dataDuration, OVERWRITE::FORCE);
    }

    void Internal_BaseMeasure::PowerSetTimeGate(const RfModulation::RfWaveformInfo &waveformInfo, const FloatM &gateStartOffset, const FloatM &gateStopOffset)
    {
        const auto err = m_powerTimeGate.SetTimeGate(waveformInfo, gateStartOffset, gateStopOffset);

        if(err < 0)
        {
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, "PowerTimeGateSetup::Warning::RfWaveform has no information about burst samples. Cannot set time gate from waveform info!", UTL_VOID, NO_SITES,  m_measurementId,  __FILE__, __LINE__);
            return;
        }
    }

    void Internal_BaseMeasure::StartMeasurement()
    {
        m_state = MEASURE_STATE::STARTED;
        RF.StartMeasure(m_Pins);
    }

    void Internal_BaseMeasure::EnableOverrangeResult(const BoolS& enableOverrange)
    {
        m_checkOverrange = enableOverrange;
    }

    void Internal_BaseMeasure::EnablePowerResult(const BoolS& enablePower)
    {
        m_measPower = enablePower;
    }

    void Internal_BaseMeasure::StartProcessingPower()
    {
        if(m_measPower)
        {
            FloatM1D measurePowers;
            FloatM1D simPowers(m_Pins.GetNumPins(), m_simPower);
            RF.ReadEnvelopePower(m_Pins, measurePowers, simPowers);

            m_deviceSerialNum = TestProg.GetCurrentSerial();
            
            size_t x = 0;
            for(PinMLIter iter = m_Pins.Begin();!iter.End();++iter)
            {
                m_powerResults[std::string((*iter).GetText())] = measurePowers[x];
                x++;
            }
    
        }
    }


    ///////////////////////////////
    //Results Readback
    //////////////////////////////
    // TODO(jkondel)Once the user has called StartProcessing we need to lock in the value from ReadEnvelopePower for later retrieval
    //This way the user doesnt try and retrieve power later on using this method and end up getting EnvelopePower from a later measurement 
    //in the test program. 
    FloatM Internal_BaseMeasure::GetEnvelopePower(const PinM& pin)
    {
        FloatM result(DEFAULT_FLOAT);
        if(!m_measPower)
        {
            UTL_ReportError( UTL_ERR_GENERIC_WARNING, "BaseRfMeasurement::GetEnvelopePower::Envelope power has not been enabled for this measurement. Use EnablePowerResult to enable power results", UTL_VOID, NO_SITES, m_measurementId,  __FILE__, __LINE__);
            return result;
        }

        if( m_state == MEASURE_STATE::STARTED)
        {
            m_state = MEASURE_STATE::DONE;
            RF.Wait(pin);
        }
        if(m_state == MEASURE_STATE::DONE)
        {
            if(BASE_DEBUG_TAGS) { std::cout<<"BaseRfMeasurement::GetEnvelopePower->Reading from hardware"<<std::endl; }
            RF.ReadEnvelopePower(pin, result, m_simPower);
            
            m_deviceSerialNum = TestProg.GetCurrentSerial();
            m_powerResults[std::string(pin.GetText())] = result;

            
            if(BASE_DEBUG_TAGS) { std::cout<<"Sim power = "<<m_simPower<<std::endl; }
        } 
        else 
        {
            if(BASE_DEBUG_TAGS) { std::cout<<"BaseRfMeasurement::GetEnvelopePower->Reading from buffer"<<std::endl; }

            if(m_deviceSerialNum.AnyEqual(-1))
            {
                UTL_ReportError( UTL_ERR_GENERIC_WARNING, "BaseRfMeasurement::GetEnvelopePower::No Measurement data to read", UTL_VOID, NO_SITES, m_measurementId,  __FILE__, __LINE__);
                return result;
            }

            if(m_deviceSerialNum.Equal(TestProg.GetCurrentSerial()).AnyEqual(false))
            {
                UTL_ReportError( UTL_ERR_GENERIC_WARNING, "BaseRfMeasurement::GetEnvelopePower::Attempt to read result from previous run", UTL_VOID, NO_SITES, m_measurementId,  __FILE__, __LINE__);
                return result;
            }
            
            if(m_powerResults.find(std::string(pin.GetText())) == m_powerResults.end())
            {
                UTL_ReportError( UTL_ERR_GENERIC_WARNING, "BaseRfMeasurement::GetEnvelopePower::Pin Not found in setup", pin, NO_SITES, m_measurementId,  __FILE__, __LINE__);
                return result;
            }

            result = m_powerResults[std::string(pin.GetText())];
    
        }
        
    
        return result;

    }

    void Internal_BaseMeasure::Cleanup(const BoolS &DisconnectTriggers, const BoolS &TerminatePort)
    {
        if(DisconnectTriggers)
        {
            if(m_triggerMode == MeasureTriggerMode::TRIGGER_BUS)
            {
                RF.DisconnectTrigger(m_Pins, DSP_TRIGGER_START);
            }
            if(m_triggerMode == MeasureTriggerMode::TRIGGER_ENVELOPE)
            {
                RF.DisconnectTrigger(m_Pins, DSP_TRIGGER_ENVELOPE_DETECTOR);
            }
            
        }

        if(TerminatePort)
        {
            RF.Terminate(m_Pins);
        }
    }



} // namespace APPS
} // namespace UTL