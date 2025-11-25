// Copyright Cohu 2023
#include "Internal_RFSource.h"

#include <string>
#include <ostream>

#include "UTL_ModDemodRfWaveformInfo.h"
#include "UTL_ModDemodMath.h"
#include "UTL_ModDemodWaveCorrector.h"

namespace UTL
{
namespace APPS
{
    constexpr bool RFSOURCE_DEBUG_TAGS = false;

    const std::string RFSOURCE_SETUP = "MDM_SOURCE_SETUP_";



    StringS WaveformMapper::GetMappedName(const StringS& waveformName, const RfBasebandSourceS& bbSource)
    {
        const auto mapIter = m_waveMap.find(std::string(waveformName));
        if(mapIter != m_waveMap.end())
        {
            return (mapIter->second).c_str();
        }
        
        // waveform doesn't exist, add it to map and give it a number that 
        // will id it in the driver
        const int suffix = m_waveMap.size();
       
        const std::string driverName = "MDM_WAVEFORM_" + std::to_string(suffix);
        m_waveMap.insert({std::string(waveformName), driverName});

        return (driverName).c_str();

    }

    bool SourceSetupMap::IsSavedSetupMod(const StringS& name, const BoolS& iQCalEnabled)
    {
        const auto setupIter = m_setups.find(std::string(name));
        if(RFSOURCE_DEBUG_TAGS) 
        {
            std::cout<< "IsSavedSetupMod:(setup to search for) "<< name <<std::endl;
            for (const auto & setupIter2 : m_setups)
            {
                std::cout<< "Key: " << setupIter2.first << " value :" << setupIter2.second << std::endl;
            }
        }
        if(setupIter == m_setups.end())
            return false;

        // iq cal state doesn't match what was loaded, need to reload
        if(setupIter->second != iQCalEnabled)
            return false;
        
        // setup exists and all waveform names exist
        return true;
    }

        // all the setups that could share a waveform need to be the same name
    // this is because a new awg pin is created for each new setup name, and the waveform name can be
    // associated with 1 and only 1 awg pin.. hence, same setup name for all
    StringS SourceSetupMap::GetSetupNameMod(const PinML& pins,
                             const RfBasebandSourceS& bbSource, 
                             const BoolS& split)
    {
        StringS name = RFSOURCE_SETUP.c_str();
        name += "_" + pins.GetText();
        name += ((bbSource == SYSTEM_AWG) ? "_SYS_AWG" : "_EXT_AWG");
        name += (split ? "_SPLIT" : "");

        return name;
    }

    void SourceSetupMap::SaveSetupMod(const StringS& name,  const BoolS& iQCalEnabled)
    {
        const bool iqcal = iQCalEnabled;
        m_setups[std::string(name)] = iqcal;
    }

    StringS SourceSetupMap::GetSetupNameCw(const PinML& pins, BoolS split)
    {
        return StringS(RFSOURCE_SETUP.c_str()) + "_" + pins.GetText() + (split ? "_SPLIT" : "");
    }

    void SourceSetupMap::SaveSetupCw(const StringS& name)
    {
        m_cwSetups.insert(std::string(name));
    }

    bool SourceSetupMap::isSavedSetupCw(const StringS& name)
    {
        if(m_cwSetups.find(std::string(name)) == m_cwSetups.end())
            return false;

        return true;
    }

    SourceSetupMap& GetSourceSetupMap()
    {
        static SourceSetupMap srcMap;
        return srcMap;
    }


    WaveformMapper& GetWaveformMapper()
    {
        static WaveformMapper mapper;
        return mapper;
    }

    AccessManager<Internal_RFSource>& sourceManager() 
    {
        static AccessManager<Internal_RFSource> sourceLib;
        return sourceLib;
    }

    Internal_RFSource::Internal_RFSource(const std::string& name):
    m_sourceId(name.c_str()),
    m_Pins(),
    m_waveformName{},
    m_frequency(0.0), // we want source to err if not set
    m_level(-999), // we want source to err if not set
    m_maxLevel(boost::none),
    m_loops(0),
    m_split(false),
    m_modulated(false),
    m_bbInstrmnt(SYSTEM_AWG),
    m_triggerMode(SourceTriggerMode::TRIGGER_SOFTWARE ),
    m_rangeMode(RF_PERFORMANCE_HIGH_SNR),
    m_syncRef(""),
    m_triggerEdge(DSP_TRIGGER_RISING),
    m_iqCal(std::unique_ptr<WaveCorrectorDiag>(new WaveCorrectorDiag())),
    m_calEnabled(false),
    m_cache{}
    {
    }

    void Internal_RFSource::Initialize()
    {
        m_Pins = PinML();
        m_waveformName = PinMap{};
        m_frequency = 0.0; // we want source to err if not set
        m_level = -999; // we want source to err if not set
        m_maxLevel = boost::none;
        m_loops = 0;
        m_split = false;
        m_modulated = false;
        m_bbInstrmnt = SYSTEM_AWG;
        m_triggerMode = SourceTriggerMode::TRIGGER_SOFTWARE;
        m_rangeMode = RF_PERFORMANCE_HIGH_SNR;
        m_syncRef = "";
        m_triggerEdge = DSP_TRIGGER_RISING;
        m_iqCal = std::move(std::unique_ptr<WaveCorrectorDiag>(new WaveCorrectorDiag())),
        m_calEnabled = false;
        m_cache = sourceSettings{};
    }

    void Internal_RFSource::SetPins(const PinML& Pins)
    {
        m_Pins  = Pins;
    }

    void Internal_RFSource::SetWaveform(const PinM& Pin, const RfModulation::RfWaveformInfo& waveInfo)
    {
        // we only accept a single waveform info so we will expand the name across all pins that exist
        StringS name(waveInfo.GetWaveId());
        m_waveformName.Add(Pin, name);
    }

    StringS Internal_RFSource::GetWaveformName(const PinM& sourcePin) const
    {
        return m_waveformName.GetWaveName(sourcePin);
    }

    StringS1D Internal_RFSource::GetWaveformNames() const
    {
        return m_waveformName.GetWaveNames();
    }

    void Internal_RFSource::SetSourceMode(RfSourceMode mode)
    {
        if(mode == RfSourceMode::MODULATED)
            m_modulated = true;
        else
            m_modulated = false;
    }

    void Internal_RFSource::SetLoops(const IntS& loops)
    {
        m_loops = loops;
    }

    void Internal_RFSource::SetSplitMode(const BoolS& enable)
    {
        m_split = enable;
    }

    void Internal_RFSource::SetTriggerMode(const SourceTriggerMode mode)
    {
        m_triggerMode = mode;
    }

    void Internal_RFSource::SetBasebandSource(const RfBasebandSourceS &bbOption)
    {
        m_bbInstrmnt = bbOption;
    }

    void Internal_RFSource::SetSyncBusTrigger(const StringS &syncRef, const DSPTriggerEventS& whichEdge)
    {
        m_syncRef=syncRef;
        m_triggerEdge = whichEdge;
    }

    void Internal_RFSource::Prepare()
    {
        Prepare(false);
    }

    void Internal_RFSource::Prepare(const BoolS& forceLoad)
    {
        if(RFSOURCE_DEBUG_TAGS) { std::cout << "Trace " << "Preparing Source" << std::endl; }
        if(!m_modulated)
        {
            PrepareCw();
        }
        else
        {
            PrepareModulated(forceLoad);
        }
        m_cache.state = SOURCE_STATE::PREPARED;
    }

    void Internal_RFSource::StartBasebandSource()
    {
        if(RFSOURCE_DEBUG_TAGS) { std::cout << "Trace " << "Start Source lvl = " << m_level << " freq = " << m_frequency << std::endl; }

        if(!m_cache.modulated)
        {   
            return;
        }

        if(m_cache.state == SOURCE_STATE::STARTED)
        {
            for(PinMLIter it=m_cache.pins.Begin(); !it.End(); ++it)
            {
                RF.StopAWG(*it, RF_MODULATION_I_Q, RF_TONE_1);
            }
        }

        // required for software trigger, but if the wavform hasn't been started or stopped since last prepare we don't want to prepare twice
        if(m_triggerMode == SourceTriggerMode::TRIGGER_SOFTWARE && m_cache.state != SOURCE_STATE::PREPARED)
        {
            // still don't know why we need this, but we do
            for(PinMLIter it=m_cache.pins.Begin(); !it.End(); ++it)
            {
                RF.SelectWaveform(m_cache.driverWaves.at(*it), *it, RF_MODULATION_I_Q, RF_TONE_1);
                if (RFSOURCE_DEBUG_TAGS) 
                {
                    std::cout<< "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~>>>> StartBasebandSource:: Selected waveform: "<< m_cache.driverWaves.at(*it)  <<std::endl;
                }
            }
            RF.Prepare();
        }

        for(PinMLIter it=m_cache.pins.Begin(); !it.End(); ++it)
        {
            RF.StartAWG(*it, RF_MODULATION_I_Q, RF_TONE_1);
        }
        m_cache.state = SOURCE_STATE::STARTED;
    }

    void Internal_RFSource::UpdateRF()
    {
        for(PinMLIter it=m_cache.pins.Begin(); !it.End(); ++it)
        {
            if(m_maxLevel)
                RF.SetSource(*it, m_level, m_frequency, m_rangeMode, *m_maxLevel);
            else
                RF.SetSource(*it, m_level, m_frequency, m_rangeMode);
        }
    }
    
    void Internal_RFSource::StopBasebandSource()
    {
        for(PinMLIter it=m_cache.pins.Begin(); !it.End(); ++it)
        {
            RF.StopAWG(*it, RF_MODULATION_I_Q, RF_TONE_1);
        }
        m_cache.state = SOURCE_STATE::STOPPED;
    }

    void Internal_RFSource::SetLevel(const FloatM& level)
    {
        m_level = level;
        m_maxLevel = boost::none;
    }

    void Internal_RFSource::SetLevel(const FloatM& level, const FloatS& maxLevel)
    {
        m_level = level;
        m_maxLevel = maxLevel;
    }

    void Internal_RFSource::SetRangingMode(const RFPerformanceS& rangingMode)
    {
        m_rangeMode = rangingMode;
    }

    void Internal_RFSource::SetFrequency(const FloatS& frequency)
    {
        m_frequency = frequency;
    }

    void Internal_RFSource::PrepareCw()
    {
        const StringS& setupName = GetSourceSetupMap().GetSetupNameCw(m_Pins, m_split);

        if(GetSourceSetupMap().isSavedSetupCw(setupName) == false)
        {
            RFResourceModeS mode(RF_GEN_SPLIT);
            if(!m_split)
                mode = RF_GEN_PER_PORT;

            for(PinMLIter it=m_Pins.Begin(); !it.End(); ++it)
            {
                RF.DefineSetup(setupName, *it, RF_SOURCE_CW, mode);
            }

            RF.ResolveSetup(setupName);
            GetSourceSetupMap().SaveSetupCw(setupName);
        }

        RF.SelectSetup(setupName);
        for(PinMLIter it=m_Pins.Begin(); !it.End(); ++it)
        {
            if(m_maxLevel)
                RF.SetSource(*it, m_level, m_frequency, m_rangeMode, *m_maxLevel);
            else
                RF.SetSource(*it, m_level, m_frequency, m_rangeMode);

        }

        m_cache.pins = m_Pins;
        m_cache.modulated = m_modulated;
        m_cache.setupName = setupName;
    }

    void Internal_RFSource::PrepareModulated(const BoolS& forceLoad)
    {
        if(RFSOURCE_DEBUG_TAGS) { std::cout << "Trace " << "Trace Define Setup Modulated " << std::endl; }

        for(PinMLIter it=m_Pins.Begin(); !it.End(); ++it)
        {
            if(m_waveformName.Contains(*it) == false)
            {
                UTL_ReportError( UTL_ERR_INVALID_SETUP, 
                            "No Waveform Set for this pin", 
                            *it, 
                            NO_SITES, 
                            "No Waveform",
                            __FILE__, __LINE__);
                return;
            }
        }
        
        // m_waveformName cannot change because it matches to stored user waveform info object.
        // however since this data may need to be altered during iq cal and end up being different per pin/frequency,
        // we need to have a local copy of the names that refer to all the unqiue sets of data for loading in the driver
        PinMap waveDataNames = m_waveformName;
        StringS bbName = (m_bbInstrmnt == SYSTEM_AWG) ? "_SWG" : "_AWG";
        StringS splitName = (m_split) ? "_SPLIT" : "";
        StringS pinsName = m_Pins.GetText();

        StringS suffix = pinsName + splitName + bbName;
        if(RFSOURCE_DEBUG_TAGS) {std::cout<< "RF SOURCE : Frequency: "<< m_frequency.GetText() <<" Result of: m_iqCal->RequiresWaveformPerCenterFreq() =" << m_iqCal->RequiresWaveformPerCenterFreq() << std::endl; }
        if(m_calEnabled && m_iqCal->RequiresWaveformPerCenterFreq())
        {
            suffix += m_frequency.GetText();
        }

        StringS setupName = RFSOURCE_SETUP.c_str() + suffix;
        for(PinMLIter it=m_Pins.Begin(); !it.End(); ++it)
        {
            StringS& waveName = waveDataNames.at(*it);

            // even if ideal data is the same, iq will result in different data per pin
            waveName += (*it).GetText();

            // every combination of waveforms has to be a unique setup name
            // because a new define setup seems to blow away existing waveforms
            setupName += waveName;
            waveName += suffix;    
        }
        if (RFSOURCE_DEBUG_TAGS)
        {
            std::cout<< "============> We have the current setup: " << setupName << " IqCal: "<<  m_calEnabled <<std::endl;
        }
        //Define a setup if not previously defined
        if( GetSourceSetupMap().IsSavedSetupMod(setupName, m_calEnabled) == false
            || forceLoad)
        {
            RFResourceModeS mode(RF_GEN_SPLIT);
            if ( m_split && (m_bbInstrmnt == EXTERNAL_AWG)) { mode = RF_GEN_SPLIT_EXTERNAL; }
            if (!m_split && (m_bbInstrmnt == SYSTEM_AWG))  { mode  = RF_GEN_PER_PORT; }
            if (!m_split && (m_bbInstrmnt == EXTERNAL_AWG)) { mode = RF_EXTERNAL; }

            for(PinMLIter it=m_Pins.Begin(); !it.End(); ++it)
            {
                RF.DefineSetup(setupName, *it, RF_SOURCE_MOD, mode);
            }
            RF.ResolveSetup(setupName);
            RF.SelectSetup(setupName);
        

            for(PinMLIter it=m_Pins.Begin(); !it.End(); ++it)
            {
                
                const StringS& userWaveName = m_waveformName.at(*it); // name associated with waveforminfo object
                const StringS& waveDataName = waveDataNames.at(*it); // pin/freq specific wave name
                if(RFSOURCE_DEBUG_TAGS) { std::cout << "Trace " << "Trace Loading Waveform " << userWaveName << std::endl; }
                RfModulation::RfWaveformInfo info(userWaveName);
                const FloatS realChanBw = info.GetAwgChannelBandwidth()[*ActiveSites.Begin()];
                const FloatS filter = (realChanBw < 50e6 ) ? 50e6 : 100e6;

                // there is a legacy length restriction in one of the drivers (63 characters). we can remove
                // that restriction by just mapping the names to waveform_1, 2, etc.
                const StringS driverWaveName = GetWaveformMapper().GetMappedName(waveDataName, m_bbInstrmnt);

                RF.DeleteWaveform(driverWaveName);
                RF.DefineWaveform(driverWaveName, *it, info.GetSampleRate(), filter, RF_SAMPLING_AUTO, RF_MODULATION_I_Q, RF_TONE_1);

                FloatM1D IArray = info.GetIArray();
                FloatM1D QArray = info.GetQArray();
                FloatS sourceRate = info.GetSampleRate();

                if(m_calEnabled)
                {
                    m_iqCal->SetBasebandSource(m_bbInstrmnt);
                    m_iqCal->ApplyCorrection(IArray, QArray, sourceRate, filter, m_frequency, *it, m_split, waveDataName, setupName);
                    
                }
                MD_MATH.NormalizeToRss(IArray, QArray);

                RF.LoadWaveform(driverWaveName, IArray, QArray, RF_TONE_1, true);
                RF.SetWaveformPAPR(driverWaveName, info.GetPeakToAverage());
            }

            GetSourceSetupMap().SaveSetupMod(setupName, m_calEnabled);
        }
        else
        {
            RF.SelectSetup(setupName);
        }

        StringS1D driverNames(m_Pins.GetNumPins());
        unsigned nameCnt(0);
        for(PinMLIter it=m_Pins.Begin(); !it.End(); ++it)
        {
            const StringS& waveDataName = waveDataNames.at(*it);
            // there is a legacy length restriction in one of the drivers (63 characters). we can remove
            // that restriction by just mapping the names to waveform_1, 2, etc.
            const StringS driverWaveName = GetWaveformMapper().GetMappedName(waveDataName, m_bbInstrmnt);
            driverNames[nameCnt++] = driverWaveName;
            if (RFSOURCE_DEBUG_TAGS)
            {   std::cout<< " --------------> driverWaveName: " << driverWaveName << " for frequency : "<< m_frequency << " waveDataName:  "<< waveDataName << std::endl; 
            }

            RF.SetWaveformLoopCount(driverWaveName, m_loops);
            RF.ConnectAWG(*it, RF_MODULATION_I_Q, RF_TONE_1);
            RF.SelectWaveform(driverWaveName, *it, RF_MODULATION_I_Q, RF_TONE_1);
            RF.EnableModulation(*it);

            if(m_maxLevel)
                RF.SetSource(*it, m_level, m_frequency, m_rangeMode, *m_maxLevel);
            else
                RF.SetSource(*it, m_level, m_frequency, m_rangeMode);

            if(m_triggerMode == SourceTriggerMode::TRIGGER_BUS)
            {
                RF.ConnectTrigger(*it, DSP_TRIGGER_START, m_syncRef, m_triggerEdge, RF_TONE_1);
            }
            else
            {
                RF.DisconnectTrigger(*it, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1);
            }
        }
        if (RFSOURCE_DEBUG_TAGS) 
        {
            for (int index =0; index<driverNames.GetSize(); index++)
            {
                std::cout<< "index i= "<< index << " is: " << driverNames[index]  <<std::endl;
            }
            std::cout << "Trace " << "Trace Prepare Modulated " << std::endl; 
        }
        RF.Prepare();

        m_cache.pins = m_Pins;
        m_cache.modulated = m_modulated;
        m_cache.setupName = setupName;
        m_cache.driverWaves.Set(m_Pins, driverNames);
    }

    void Internal_RFSource::Cleanup(const BoolS &DisconnectTriggers, const BoolS &TerminatePort)
    {
        if(DisconnectTriggers)
        {
            if(m_triggerMode == SourceTriggerMode::TRIGGER_BUS)
            {
                RF.DisconnectTrigger(m_Pins, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1);
            }
        }

        if(TerminatePort)
        {
            RF.Terminate(m_Pins);
        }
    }

    void Internal_RFSource::SetCache(const sourceSettings& settings)
    {
        m_cache = settings;
        m_cache.state = SOURCE_STATE::PREPARED;
    }

    void Internal_RFSource::Display()
    {
        getSrcTable().Display();
    }

    RfSupportUtility::HtmlTable<3> Internal_RFSource::getSrcTable() const
    {
        auto srcTbl = RfSupportUtility::HtmlTable<3>("RFSource:"+m_sourceId, "Source Settings", "settings", {"Setting", "Value"});
        srcTbl.AddRow({"Pins", m_Pins.GetText(), "" });
        srcTbl.AddRow({"Waveform Name", m_waveformName.GetText(), ""});
        srcTbl.AddRow({"Frequency", CONV.FloatToString(m_frequency*1e-6), "MHz"});
        srcTbl.AddRow({"Level", RfSupportUtility::PackMultisiteFloatIntoString(m_level), "dBm"});
        srcTbl.AddRow({"Loops",(m_loops == 0 ) ? "INFINITE": CONV.UnsignedToString(m_loops), ""});
        srcTbl.AddRow({"Split Mode", (m_split) ? "GEN SPLIT":"GEN PER PORT", ""});
        srcTbl.AddRow({"Source Mode", (m_modulated)? "MODULATED":"CW", ""});
        srcTbl.AddRow({"Baseband Instrument", (m_bbInstrmnt == SYSTEM_AWG)? "SYSTEM_AWG":"EXTERNAL_AWG", ""});
        srcTbl.AddRow({"Trigger Mode", (m_triggerMode == SourceTriggerMode::TRIGGER_SOFTWARE)? "Software":"BUS", ""});
        srcTbl.AddRow({"Ranging Mode", m_rangeMode.GetText(), ""});
        srcTbl.AddRow({"IQ Calibration", (m_calEnabled) ? "ENABLED":"DISABLED", ""});
        
        if(m_triggerMode == SourceTriggerMode::TRIGGER_BUS)
        {
            srcTbl.AddRow({"Sync Ref", m_syncRef, ""});
            srcTbl.AddRow({"Trigger Edge", m_triggerEdge.GetText(), ""});
        }

        return srcTbl;
        
    }

    std::ostream& operator<<(std::ostream& os, const Internal_RFSource& source)
    {
        os << source.getSrcTable();
        return os;
    }
    
} // namespace APPS
} // namespace UTL