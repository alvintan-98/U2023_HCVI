// Copyright Cohu 2023
#pragma once 
#include <string>
#include <ostream>
#include <unordered_map>
#include <unordered_set>
#include <boost/optional.hpp>
#include <Unison.h>
#include "UTL_ModDemodRfWaveformInfo.h"
#include "UTL_ModDemodHardware.h"
#include "MeasurementSupport.h"
#include "UTL_ModDemodEnums.h"
#include "WaveCorrectorDiag.h"

namespace UTL
{
namespace APPS
{
    // maps a wave name to a pin in a pinML so that we can use pinML
    // with different wave data per pin and not lose track
    // probably there is a better name for this
    class PinMap
    {
        public:
        void Set(const PinML& pins, const StringS1D& waveNames)
        {
            m_data.clear();
            m_numPins = pins.GetNumPins();

            int index = 0;
            for(PinMLIter it = pins.Begin(); !it.End(); ++it)
            {
                m_data[std::string((*it).GetText())] = waveNames[index++];
            }
        }

        void Add(const PinM& pin, const StringS& waveName)
        {
            m_data[std::string(pin.GetText())] = waveName;
            m_numPins = m_data.size();
        }

        StringS1D GetWaveNames() const
        {
            StringS1D names(m_numPins);
            unsigned inc(0);
            for(auto& pair : m_data)
            {
                names[inc] = pair.second;
            }
            return names;
        }

        StringS GetWaveName(const PinM& pin) const
        {
            if(m_data.find(std::string(pin.GetText())) != m_data.end())
                return m_data.at(std::string(pin.GetText()));

            return "";
        }

        int GetSize() const { return m_numPins; }

        bool Contains(const PinM& pin) 
        { 
            if(m_data.find(std::string(pin.GetText())) != m_data.end())
                return true;
                
            return false;
        }

        StringS& at(const PinM& pin) { return m_data.at(std::string(pin.GetText())); }

        StringS GetText() const
        {
            StringS text;
            for(auto& name : m_data) { text = text + name.second + ","; }
            return text;

        }

        private:
        std::unordered_map<std::string, StringS> m_data;
        int m_numPins{0};
    };
    // This is so we can deal with restrictions in the driver on waveform name length and not have to make the user think about it
    // waveform will just get assigned a number based on which number it is loaded in as, ex first loaded waveform will 
    // be MDM_WAVEFORM_1, etc. This will be mapped to the real name for when we need to load later
    class WaveformMapper
    {
        public:
        StringS GetMappedName(const StringS& waveformName, const RfBasebandSourceS& bbSource);

        private:
        std::unordered_map<std::string, std::string> m_waveMap;
    };

    // access the waveform mapper singleton
    WaveformMapper& GetWaveformMapper();

    class SourceSetupMap
    {
        public:
        StringS GetSetupNameCw(const PinML& pins, BoolS split);

        bool isSavedSetupCw(const StringS& name);

        void SaveSetupCw(const StringS& name);

        StringS GetSetupNameMod(const PinML& pins,
                             const RfBasebandSourceS& bbSource, 
                             const BoolS& split);

        // returns
        bool IsSavedSetupMod(const StringS& name, const BoolS& iQCalEnabled);

        void SaveSetupMod(const StringS& name, const BoolS& iQCalEnabled);


        private:
        // map<setups, map<waveform, iq cal applied> > 
        std::unordered_map<std::string, bool> m_setups;
        std::unordered_set<std::string> m_cwSetups;
    };

    // access the source setup map singleton
    SourceSetupMap& GetSourceSetupMap();

    
    enum class InternalSourceType { Generic}; // no other types, but need this to use with generic obj manager

    enum class SOURCE_STATE
    {
        PREPARED,
        STARTED,
        STOPPED,
    };

    struct sourceSettings
    {
        PinML pins;
        PinMap driverWaves;
        StringS setupName;
        SOURCE_STATE state;
        bool modulated;
    };

    class Internal_RFSource
    {
        public:
        InternalSourceType getObjectType() { return InternalSourceType::Generic; }
        static  InternalSourceType getClassType()  { return InternalSourceType::Generic; }
        explicit Internal_RFSource(const std::string& name);
        void Initialize();
        void SetPins(const PinML& Pins);
        void SetWaveform(const PinM& Pin, const RfModulation::RfWaveformInfo& waveInfo);
        void SetSourceMode(RfSourceMode mode);
        void SetLoops(const IntS& loops);
        void SetSplitMode(const BoolS& enable);
        void Prepare();
        void Prepare(const BoolS& forceLoad);
        void UpdateRF();
        void StartBasebandSource();
        void StopBasebandSource();
        void SetLevel(const FloatM& level);
        void SetLevel(const FloatM& level, const FloatS& maxLevel);
        void SetRangingMode(const RFPerformanceS& rangingMode);
        void SetFrequency(const FloatS& frequency);

        void SetBasebandSource(const RfBasebandSourceS &bbOption);

        void SetTriggerMode(const SourceTriggerMode mode);
        void SetSyncBusTrigger(const StringS &syncRef, const DSPTriggerEventS& whichEdge);

        void EnableIQCal(const BoolS& enable) { m_calEnabled = enable; }

        void Display();

        StringS GetName() const { return m_sourceId; }
        StringS GetWaveformName(const PinM& sourcePin) const;
        StringS1D GetWaveformNames() const; // currently not brought out to userland, only used in MeasureGroup
        BoolS GetIQCalEnabled() const { return m_calEnabled; }
        PinML GetPins() const { return m_Pins; }
        RfSourceMode GetSourceMode() const { return (m_modulated) ? RfSourceMode::MODULATED : RfSourceMode::CW; }
        UnsignedS GetNumLoops() const { return m_loops; }
        BoolS GetSplitModeEnabled() const { return m_split; }
        FloatM GetLevel() const { return m_level; }
        FloatS GetFrequency() const { return m_frequency; }
        RfBasebandSourceS GetBasebandSource() const { return m_bbInstrmnt; }
        SourceTriggerMode GetSourceTriggerMode() const { return m_triggerMode; }
        StringS GetSyncRef() const { return m_syncRef; }
        DSPTriggerEventS GetTriggerEdge() const { return m_triggerEdge; }
        void Cleanup(const BoolS &DisconnectTriggers=true, const BoolS &TerminatePort=true);

        // these are for grouping code, will go away with change to single source
        void SetCache(const sourceSettings& settings);
        sourceSettings GetCache() { return m_cache; }

        private:
        StringS m_sourceId;
        PinML m_Pins;
        PinMap m_waveformName;
        FloatS m_frequency;
        FloatM m_level;
        boost::optional<FloatS> m_maxLevel;
        int m_loops;
        bool m_split;
        bool m_modulated;
        RfBasebandSourceS m_bbInstrmnt;
        SourceTriggerMode m_triggerMode;
        StringS m_syncRef;
        DSPTriggerEventS m_triggerEdge;
        RFPerformanceS m_rangeMode;
        
        std::unique_ptr<WaveCorrectorDiag> m_iqCal;
        bool m_calEnabled;

        sourceSettings m_cache;

        void PrepareCw();
        void PrepareModulated(const BoolS& forceLoad);

        RfSupportUtility::HtmlTable<3> getSrcTable() const;

        friend std::ostream& operator<<(std::ostream& os, const Internal_RFSource& source);
        
    };


    AccessManager<Internal_RFSource>& sourceManager(); 

} // namespace APPS
} // namespace UTL