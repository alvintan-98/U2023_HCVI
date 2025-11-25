// Copyright 2022 Cohu
#pragma once 

#include <map>
#include <memory>
#include <unordered_map>
#include <ostream>
#include <string>
#include <utility>
#include <unordered_set>
#include <vector>

#include <boost/variant.hpp>
#include <boost/functional/hash_fwd.hpp>

#include <Unison.h>
#include "UTL_ModDemodTrigger.h"
#include "UTL_ModDemodRfWaveformInfo.h"
#include "UTL_ModDemodRFSweep.h"


namespace UTL {
    namespace APPS {

enum DISC_GROUP{DISC_BYPASS, DISC_1P6, DISC_3P2, DISC_4P4};
enum FILT_COMBO{FILT_17, FILT_9, FILT_10, FILT_13};

extern ModDemodHw SWEEP_HARDWARE;

// class is used as a way to represent multiple FloatM1D's as the size of 2 smart pointers,
// seems to be faster(I measured it) storing this in the SweepPoint rather than using the directly.
// Not sure what the added time is coming from though, just know it is Unison slowness
class CalFactorProxy
{
    public:
    CalFactorProxy()
    : m_rfCalfactor(nullptr),
      m_ifCalfactor(nullptr) {}

    void SetRfCalfactor(const FloatM1D &value) 
    { 
        if(m_rfCalfactor == nullptr)
            m_rfCalfactor = std::unique_ptr<FloatM1D>(new FloatM1D(value));
        else
        {
            // this is to keep the values of unactive sites that were previously loaded
            for(SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
            {
                (*m_rfCalfactor)[*iter] = value[*iter];
            }
        }
    }

    void SetIfCalfactor(const FloatM1D &value)
    {
        if(m_ifCalfactor == nullptr)
            m_ifCalfactor = std::unique_ptr<FloatM1D>(new FloatM1D(value));
        else
        {
            // this is to keep the values of unactive sites that were previously loaded
            for(SiteIter iter = ActiveSites.Begin(); !iter.End(); ++iter)
            {
                (*m_ifCalfactor)[*iter] = value[*iter];
            }
        }
    }



    void ReadRfCalfactor(FloatM1D &calfactor) const 
    { 
        if(m_rfCalfactor)
            calfactor = *m_rfCalfactor;
    }
    void ReadIfCalfactor(FloatM1D &calfactor) const 
    { 
        if(m_ifCalfactor)
            calfactor = *m_ifCalfactor;
    }

    CalFactorProxy& operator=(const CalFactorProxy& other)
    {
        if(this != &other)
        {
            if(other.m_rfCalfactor)
                this->m_rfCalfactor = std::unique_ptr<FloatM1D>(new FloatM1D(*(other.m_rfCalfactor)));
            
            if(other.m_ifCalfactor)
                this->m_ifCalfactor = std::unique_ptr<FloatM1D>(new FloatM1D(*(other.m_ifCalfactor)));
        }

        return *this;
    }

    CalFactorProxy(const CalFactorProxy &other)
    {
        if(this != &other)
        {
            if(other.m_rfCalfactor)
                this->m_rfCalfactor = std::unique_ptr<FloatM1D>(new FloatM1D(*(other.m_rfCalfactor)));
            if(other.m_ifCalfactor)
                this->m_ifCalfactor = std::unique_ptr<FloatM1D>(new FloatM1D(*(other.m_ifCalfactor)));
        }
    }

    private:
    std::unique_ptr<FloatM1D> m_rfCalfactor;
    std::unique_ptr<FloatM1D> m_ifCalfactor;
};

class SweepPoint
{
    public:
    explicit SweepPoint(const std::string &pointId)
    : m_pointId(pointId),
    m_sourceLevel(0),
    m_measureLevel(0),
    m_sourceFrequency(0),
    m_measureFrequency(0),
    m_duration(0),
    m_averages(0),
    m_cluster(0),
    m_calfactors() {}

    void SetSourceLevel(const FloatM &value) { m_sourceLevel = value ;}
    void SetMeasureLevel(const FloatM &value) { m_measureLevel = value ;}
    void SetSourceFreq(const FloatS &value) { m_sourceFrequency = value ;}
    void SetMeasureFreq(const FloatS &value) { m_measureFrequency = value ;}
    void SetDuration(const FloatS &value) { m_duration = value ;}
    void SetAverages(const UnsignedS &value) { m_averages = value;}
    void SetRfCalfactor(const FloatM1D &value) { m_calfactors.SetRfCalfactor(value); }
    void SetIfCalfactor(const FloatM1D &value) { m_calfactors.SetIfCalfactor(value); }
    void SetOptimizationCluster(const UnsignedS &value) { m_cluster = value; }


    std::string GetPointId() const { return m_pointId; }
    FloatM GetSourceLevel() const { return m_sourceLevel;} 
    FloatM GetMeasureLevel() const { return m_measureLevel;}
    FloatS GetSourceFreq() const { return m_sourceFrequency;}
    FloatS GetMeasureFreq() const { return m_measureFrequency;}
    FloatS GetDuration() const { return m_duration;}
    UnsignedS GetAverages() const { return m_averages;}
    void ReadRfCalfactor(FloatM1D &calfactor) const { m_calfactors.ReadRfCalfactor(calfactor); } 
    void ReadIfCalfactor(FloatM1D &calfactor) const { m_calfactors.ReadIfCalfactor(calfactor); }
    UnsignedS GetOptimizationCluster() const { return m_cluster; }

    friend std::ostream& operator<<(std::ostream& os, const SweepPoint &point);
    friend uint64_t hash_value(SweepPoint const& point);
    friend bool operator<(const SweepPoint &left, const SweepPoint &right);

    private:
    std::string m_pointId;

    FloatM m_sourceLevel;
    FloatM m_measureLevel;
    double m_sourceFrequency;
    double m_measureFrequency;
    double m_duration;
    unsigned m_averages;
    unsigned m_cluster; // named so not to confuse with frequency "group"
    CalFactorProxy m_calfactors;

};




struct SweepGroup
{       
        FILT_COMBO m_filter;
        DISC_GROUP m_discriminatorGroup;
        
        double m_centerFrequency;
        double m_loOffset;
        double m_bandwidth;

        std::vector<SweepPoint> m_points;
};

struct digSettings
{
    double sampleRate;
    double converterClock;
    unsigned decimation;
    bool clockAutoSelect;
    unsigned blockDecimation;

};

class DigitizerSetup
{
    public:
    DigitizerSetup()
    : m_settings(), 
    m_entrySettings(),
    m_avoidResync(false) {}

    void SetInfo(const digSettings &setup) { m_settings = setup; }
    digSettings GetInfo() const { return m_settings; }
    
    void AvoidResync(bool avoidResync) { m_avoidResync = avoidResync; }
    bool IsResyncAvoidanceEnabled() const { return m_avoidResync; }

    void SetEntrySetup(const digSettings &setup) { m_entrySettings = setup; }
    digSettings GetEntrySetup() const { return m_entrySettings; }

    

   

    private:
    digSettings m_settings;
    digSettings m_entrySettings;
    bool m_avoidResync;

    

};

// need to know if you have a valid setup so 
// you can retrieve it without error
bool isCurrentSetupValid(const PinML &measurePins);

// will give a unison error if there is no valid digitizer setup
digSettings GetCurrentSetup(const PinML measurePins);

// will find the wdsp settings that use the same decimation and
// converter rate combo to hit the bandwidth and avoid a resync
digSettings findCompatibleSetup(double bandwidth, unsigned blockOneDecimation, double converterRate);

// will check the previous settings in the Digitizer setup, and the 
// sync mode and determine if a new call to setdigitizer is needed
bool RequiresNewSetup(const PinML &measurePins, const DigitizerSetup &setup);

// update the required and previous entry settings in the DigitizerSetup,
// finding a compatible sample rate for the bandwidth requested and 
// settings from the previous test if need, works for cw only
void UpdateDigSettings(const PinML &measurePins, double bandwidth, DigitizerSetup &setup);

// update the required settings directly from a digSettings object,
// also updates previous entry settings. Meant to be used for modulation
// because entry settings are ignored, but also we want to track the
// previous entry settings in case it is switched back to cw
void UpdateDigSettings(const PinML &measurePins, const digSettings &settings, DigitizerSetup &setup);


class SweepTriggerSource : public RfTriggerSource
{
    public:
    SweepTriggerSource()
    : RfTriggerSource(),
    m_syncName(UTL_VOID),
    m_trigType(UTL_VOID),
    m_event(UTL_VOID),
    m_delay(UTL_VOID) {}

    void ExecBeforeMeasurePrepare(const PinML &pin) { 
        RF.SetTriggerDelay(pin, m_delay);
        RF.ConnectTrigger(pin, m_trigType, m_syncName, m_event); }
    void ExecBeforeSourcePrepare(const PinM &pin) override { RF.ConnectTrigger(pin, m_trigType, m_syncName, m_event, RF_TONE_1);};

    void SetSyncRef(const StringS &syncRef) { m_syncName = syncRef; }
    void SetTrigType(const DSPTriggerTypeS &trigType) { m_trigType = trigType; }
    void SetTrigEvent(const DSPTriggerEventS &event) { m_event = event; }
    void SetTrigDelay(const FloatS &delay) { m_delay = delay; }

    void Disconnect(const PinM &sourcePin, const PinML &measurePins) 
    {
        RF.DisconnectTrigger(sourcePin, m_trigType, RF_MODULATION_I_Q);
        RF.DisconnectTrigger(measurePins, m_trigType);
    }

    private:
    StringS m_syncName;
    DSPTriggerTypeS m_trigType;
    DSPTriggerEventS m_event;
    FloatS m_delay;
};

struct pointsList
{
    std::vector<SweepPoint> points;
    std::unordered_map<std::string, unsigned> index;

    size_t size() const { return points.size(); }

    void clear() { 
        points.clear();
        index.clear();
    }

    void AddPoint(SweepPoint &point);
};


class BasicSweep
{
    public:
    explicit BasicSweep(const std::string &name)
    : 
    m_duration(0),
    m_samples(0),
    m_loops(0),
    m_utpAverages(0),
    m_sourcePin(UTL_VOID),
    m_measurePins(UTL_VOID),
    m_digitizerPins(UTL_VOID),
    m_waveInfo(),
    m_usingWaveInfo(false),
    m_usingTrigger(false),
    m_usingSpectrum(false),
    m_settingsChanged(true),
    m_calFactorsLoaded(false),
    m_sweepName(name),
    m_trigger(),
    m_rbw(10e3),
    m_avoidResync(false),
    m_sortPoints(true),
    m_userDelaysEnabled(true),
    m_clockSetup(),
    m_pointsHash(),
    m_switchSort(),
    m_sites() {}

    PinM GetSourcePin() const { return m_sourcePin; }
    PinML GetMeasurePins() const {  return m_measurePins; }
    RfSourceMode GetSourceMode() const { return (m_usingWaveInfo == true) ? RfSourceMode::MODULATED : RfSourceMode::CW ;}
    MeasureTriggerMode GetTriggerMode() const { return (m_usingTrigger == true) ? MeasureTriggerMode::TRIGGER_BUS : MeasureTriggerMode::TRIGGER_SOFTWARE; }
    FloatS GetRbw() const { return m_rbw; }
    MeasurePower GetMeasureType() const { return (m_usingSpectrum == true) ?  MeasurePower::SPECTRUM : MeasurePower::ENVELOPE;}
    


    void SetSourcePin(const PinM &sourcePin) { 
        m_sourcePin = sourcePin;
    }

    void SetMeasurePins(const PinML &measurePins) {
        m_measurePins = measurePins;
    }

    

    void SetSourceWaveform(const RfModulation::RfWaveformInfo &waveInfo)
    {
        m_waveInfo = waveInfo.GetWaveId();
    }
    void SetSyncTrigger(const StringS &syncRef,const DSPTriggerEventS &edge,  const FloatS &delaySeconds)
    {
        m_trigger.SetSyncRef(syncRef);
        m_trigger.SetTrigEvent(edge);
        m_trigger.SetTrigDelay(delaySeconds);
        m_trigger.SetTrigType(DSP_TRIGGER_START);

    }

    void SetSourceMode(RfSourceMode mode) 
    { 
        m_usingWaveInfo = (mode == RfSourceMode::MODULATED) ? true : false;
    }
   
    void SetTriggerMode(const MeasureTriggerMode mode);

    void AddMeasurePoint(   const StringS &pointId, 
                            const FloatM &sourceLevel, 
                            const FloatM &measureLevel, 
                            const FloatS &sourceFrequency, 
                            const FloatS &measureFrequency, 
                            const FloatS &duration,
                            const UnsignedS &utpAverages );

    void AddMeasurePoint(   const StringS   &pointId, 
                            const UnsignedS &userGroup,
                            const FloatM    &sourceLevel, 
                            const FloatM    &measureLevel, 
                            const FloatS    &sourceFrequency, 
                            const FloatS    &measureFrequency, 
                            const FloatS    &duration,
                            const UnsignedS &utpAverages  );


    void Prepare(/*optimize enum*/);

    void ClearMeasurePoints() 
    { 
        m_pointList.clear();
    }

    void ClearBandMeasurements()
    {
        m_bandPowerSetups.clear();
    }

    void ReadMeasurePoints(StringS1D& tags) const;

    void StartNextPoint(const FloatS &wait);

    StringS GetNextPoint();
    

    int GetSize() const { return m_pointList.size(); }

    void StartCalcs();

    void SpectrumSetRbw(const FloatS &rbw)
    { 
        m_rbw = rbw;
    }

    void SetupBandMeasure(const StringS &MeasureTag, const FloatS &Bandwidth);

    void SetMeasureType(const MeasurePower &powerType) 
    { 
        m_usingSpectrum = (powerType == MeasurePower::SPECTRUM) ? true : false;
    }

    void OptimizeConverterClock(const BoolS optimizeEnable) 
    { 
        m_clockSetup.AvoidResync(optimizeEnable);
    }

    void OptimizeMeasurePoints(const BoolS optimizeEnable) 
    { 
        if(m_sortPoints != optimizeEnable)
            m_switchSort = true;

        m_sortPoints = optimizeEnable;
    }

    FloatM1D GetPower(const StringS &pointId) const;

    FloatM1D GetPower(const StringS &pointId, const StringS &bandTag) const;

    void ReadPower(const PinM &capturePin, StringS1D &powerTags, FloatM1D &powers) const;

    void Cleanup(bool disconnectTriggers=true, bool terminateSource=true);

    friend std::ostream& operator<<(std::ostream& os, const BasicSweep &sweep);

    private:
    double m_duration;
    double m_samples;
    unsigned m_loops;
    unsigned m_utpAverages;

    PinM m_sourcePin;
    PinML m_measurePins;
    PinML m_digitizerPins;

    std::string m_waveInfo;
    bool m_usingWaveInfo;
    bool m_usingTrigger;
    bool m_usingSpectrum;
    bool m_settingsChanged;
    bool m_calFactorsLoaded;
    std::string m_sweepName;

    
    SweepTriggerSource m_trigger;
    FloatS m_rbw;

    bool m_avoidResync;

    bool m_sortPoints;
    bool m_userDelaysEnabled;

    DigitizerSetup m_clockSetup;

    uint64_t m_pointsHash;

    bool m_switchSort; // if the optimization method is changed we want force the grouping even if the set is the same

    Sites m_sites;

    std::vector<SweepPoint>::const_iterator m_currentPointIter;
    std::vector<SweepGroup>::iterator m_currentGroupIter;

    pointsList m_pointList;
    std::vector<SweepGroup> m_groups;
    std::vector<std::pair<StringS, PinM>> m_measureCalcs; // pinML need separate calc per pin
    std::unordered_map<std::string, std::pair<unsigned, unsigned>> m_groupMap;


    enum class PREPARE_TYPE {FULL, RF_ONLY};

    // full prepare will call rf measure, digitizer setup, and prepare
    // RF_ONLY will only run rf measure and calfactors if needed for group
    void PrepareGroup(SweepGroup &group, PREPARE_TYPE type);

    std::map<std::string, double> m_bandPowerSetups;

    // this one will use PowerVsTime Calc
    std::vector<std::pair<StringS, PinM>> SetupSweepCalcs( const StringS &name, const PinML &measPins, const UnsignedS &samples, const UnsignedS &loops);

    // this one will use spectrum calc, needs tags and bandwidth
    std::vector<std::pair<StringS, PinM>> SetupSweepCalcs( const StringS &name, const PinML &measPins, const UnsignedS &samples,const FloatS sampleRate, const UnsignedS &loops, const std::map<std::string, double> &bandSetups);

};



using SweepPtr = std::shared_ptr<BasicSweep>;

class SweepManager
{
    public:
    SweepManager();
    SweepPtr GetSweep(const std::string &sweepName);
    
    private:
        std::unordered_map<std::string, SweepPtr> m_sweeps;
};

SweepManager& GetDefaultSweepManager();

    } // namespace APPS
} // namespace UTL