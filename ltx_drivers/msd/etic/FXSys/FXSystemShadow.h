#ifndef FXSYSTEMSHADOW_H
#define FXSYSTEMSHADOW_H
#include <EVm_Include.h>

#include <FXPatternShadow.h>
#include <LowSpeedModeData.h>

#ifndef EV_SEGMENT_HXX
#include <Segments.hxx>
#endif

#include <string>

const int rsltArrySize = 512;
const int maxNumFX1Tmu = 4;

struct FX1MasterClockShadowData {
    double frequency;
    MSD_MCLK_SRC source;
    int int_enable;
    int ext_enable;
};

/*TMU Shadow*/
struct FXTMUShadowData { 
    int TestPins; 
    int ReferencePins; 
    MSD_TMU_DIAG_INPUT InputType;  
    float DirectVstart;
    float DirectVstop; 
    float DirectVtrig; 
    float DirectHysteresis; 
    MSD_TMU_MEASURE MeasureType; 
    MSD_TMU_EDGE StartEdge; 
    MSD_TMU_EDGE StopEdge; 
    MSD_TMU_INPUT StartCmp; 
    MSD_TMU_INPUT StopCmp; 
    MSD_TMU_DIGITAL_DIRECTION StartDir; 
    MSD_TMU_DIGITAL_DIRECTION StopDir; 
    unsigned Samples; 
    unsigned FrequencyPeriods; 
    unsigned TEDEvents;
    bool TMUMuxMode;      
    MSD_TMU_ARM ArmMode; 
    MSD_TMU_EDGE ArmEdge; 
    int ArmPin; 
    float TimeDelay; 
    unsigned  EventDelay; 
    char SyncRef[128];
    MSD_TMU_STAT ResultType;
	ULONG* BurstResult;
    float Timeout; 
    bool TimeoutFlag; 
    bool WindowMode;
    unsigned EventsCaptured;
    MSD_TMU_MASTER MasterType;
    boolean masterArr[maxNumFX1Tmu];
    boolean masterArrDir[maxNumFX1Tmu];
    int masterPinArr[maxNumFX1Tmu];
    int masterPinArrStop[maxNumFX1Tmu];
	int masterPinArrTrig[maxNumFX1Tmu];
    MSD_TMU_DIGITIZE TMUDigType;
    int32 hsdiv;
    int32 pll_invert;
    bool debug_flag;
    int32 refclkdiv;
    int32 internal_start;
    bool isValidFlag[maxNumFX1Tmu];
    int prescaler;
    LWORD tmu_sites;
    LWORD tmu_tr_sites;   
    bool on_site_used;
    bool tr_on_site_used;
    MSD_TMU_PATTERN_TYPE patternType;
    int ct_chan[maxNumFX1Tmu];
};

struct FX1VSegShadowData {
    MSD_MCLK clock;
    int enable;
};

struct FX1SyncBusShadowData {
    bool mode[128][8];
};

struct FX1SystemCxtData {
    MSD_MCLK_REF mclk_ref;
    FX1MasterClockShadowData MasterClock[Num_MSD_MasterClocks];
    FXTMUShadowData TMUShadow;
    FX1VSegShadowData vseg[ev_MaxVSegment];
    FX1SharedPatternList patternData;
    FX1SharedWaveformList regSendWaveforms;
    FX1SharedWaveformList acquireWaveforms;
    bool patternAborted;
    char lastPatternLabelExecuted[256];
};

struct FX1SystemIndData {
    // When adding values here, consider clearing them when MSD context is switched
    // (function is msd_switch_init_inst_shadow() in EVm_InstrumentShadow.cpp)
    
    FX1SyncBusShadowData syncBus;
    EVP_ExecutionMode patternExecMode;
    LoopCounterMode patternLoopCounterMode;
    bool patternExecStarted;
};

class FX1MasterClockShadow {
public:
    FX1MasterClockShadow(FX1MasterClockShadowData* data) :
        m_data(data) { Init(); }

    void Init();
    void SetClock (const double frequency, const MSD_MCLK_SRC source)
        {m_data->frequency = frequency; m_data->source = source;}
    void GetClock (double& frequency, MSD_MCLK_SRC& source) const
        {frequency = m_data->frequency; source = m_data->source;}

    void SetInternalEnable(const bool enable) {m_data->int_enable = enable;}

    bool IsInternalEnabled() const
        {return (m_data->int_enable && m_data->int_enable != TR_NO_INT) ? true : false;}

    bool IsInternalDisabled() const 
        {return (m_data->int_enable || m_data->int_enable == TR_NO_INT) ? false : true;}

    void SetExternalEnable(const bool enable) {m_data->ext_enable = enable;}

    bool IsExternalEnabled() const
        {return (m_data->ext_enable && m_data->ext_enable != TR_NO_INT) ? true : false;}

    bool IsExternalDisabled() const
        {return (m_data->ext_enable || m_data->ext_enable == TR_NO_INT) ? false : true;}
private:
    FX1MasterClockShadowData* m_data;
};

class FX1VSegShadow {
public:
    FX1VSegShadow(FX1VSegShadowData* data) : m_data(data) {Init();}

    void Init();
    void SetClock(const MSD_MCLK clock) {m_data->clock = clock;}
    void GetClock(MSD_MCLK& clock) const {clock = m_data->clock;}

    void SetEnable(const bool enable) {m_data->enable = enable;}
    bool IsEnabled() const {return m_data->enable ? true : false;}
    bool IsDisabled() const {return m_data->enable ? false : true;}
private:
    FX1VSegShadowData* m_data;
};

class FX1SyncBusShadow {
public:
    FX1SyncBusShadow(FX1SyncBusShadowData* data) : m_data(data) {Init(); }
    void Init();
    bool GetMode(int slot, unsigned short line) const {return m_data->mode[slot][line];}
    void SetMode(int slot, unsigned short line, bool value) {m_data->mode[slot][line] = value;}
private:
    FX1SyncBusShadowData* m_data;
};

class FX1SystemShadow {
public:
    FX1SystemShadow(FX1SystemCxtData* cxtData, FX1SystemIndData* indData);
    ~FX1SystemShadow();

    void Init();

    void InitTiming ();
    
    /* TMU set and get functions for data in struct */
   
    void SetTMUTestPins(const int TestPins) {m_cxtData->TMUShadow.TestPins = TestPins; }
    int GetTMUTestPins() const {return m_cxtData->TMUShadow.TestPins; }
    
    void SetTMUReferencePins(const int ReferencePins) {m_cxtData->TMUShadow.ReferencePins = ReferencePins; }
    int GetTMUReferencePins() const {return m_cxtData->TMUShadow.ReferencePins; }   
    
    void SetTMUInputType(MSD_TMU_DIAG_INPUT InputType) {m_cxtData->TMUShadow.InputType = InputType; }
    MSD_TMU_DIAG_INPUT GetTMUInputType() const {return m_cxtData->TMUShadow.InputType; }      
    void SetTMUMeasureType(  MSD_TMU_MEASURE MeasureType) {m_cxtData->TMUShadow.MeasureType = MeasureType; }
    MSD_TMU_MEASURE GetTMUMeasureType() const {return m_cxtData->TMUShadow.MeasureType; }
        
    void SetTMUStartEdge(  MSD_TMU_EDGE StartEdge) {m_cxtData->TMUShadow.StartEdge = StartEdge; }
    MSD_TMU_EDGE GetTMUStartEdge() const {return m_cxtData->TMUShadow.StartEdge; }
    
    void SetTMUStopEdge(  MSD_TMU_EDGE StopEdge) {m_cxtData->TMUShadow.StopEdge = StopEdge; }
    MSD_TMU_EDGE GetTMUStopEdge() const {return m_cxtData->TMUShadow.StopEdge; }   
    
    void SetTMUStartCmp(  MSD_TMU_INPUT StartCmp) {m_cxtData->TMUShadow.StartCmp = StartCmp; }
    MSD_TMU_INPUT GetTMUStartCmp() const {return m_cxtData->TMUShadow.StartCmp; }    
 
    void SetTMUStopCmp(  MSD_TMU_INPUT StopCmp) {m_cxtData->TMUShadow.StopCmp = StopCmp; }
    MSD_TMU_INPUT GetTMUStopCmp() const {return m_cxtData->TMUShadow.StopCmp; }    
 
    void SetTMUStartDir(  MSD_TMU_DIGITAL_DIRECTION StartDir) {m_cxtData->TMUShadow.StartDir = StartDir; }
    MSD_TMU_DIGITAL_DIRECTION GetTMUStartDir() const {return m_cxtData->TMUShadow.StartDir; }    

    void SetTMUStopDir(  MSD_TMU_DIGITAL_DIRECTION StopDir) {m_cxtData->TMUShadow.StopDir = StopDir; }
    MSD_TMU_DIGITAL_DIRECTION GetTMUStopDir() const {return m_cxtData->TMUShadow.StopDir; }    

    void SetTMUSamples(const unsigned Samples) {m_cxtData->TMUShadow.Samples = Samples; }
    unsigned GetTMUSamples() const {return m_cxtData->TMUShadow.Samples; }   

    void SetTMUFrequencyPeriods(const unsigned FrequencyPeriods) {m_cxtData->TMUShadow.FrequencyPeriods = FrequencyPeriods; }
    unsigned GetTMUFrequencyPeriods() const {return m_cxtData->TMUShadow.FrequencyPeriods; } 

    void SetTMUTEDEvents(const unsigned TEDEvents) {m_cxtData->TMUShadow.TEDEvents = TEDEvents; }
    unsigned GetTMUTEDEvents() const {return m_cxtData->TMUShadow.TEDEvents; } 

    void SetTMUEventsCaptured(const unsigned EventsCaptured) {m_cxtData->TMUShadow.EventsCaptured = EventsCaptured; }
    unsigned GetTMUEventsCaptured() const {return m_cxtData->TMUShadow.EventsCaptured; } 

    void SetTMUMuxMode(const bool muxMode) {m_cxtData->TMUShadow.TMUMuxMode = muxMode; }
    bool GetTMUMuxMode() const {return m_cxtData->TMUShadow.TMUMuxMode; } 

    void SetTMUDigType(MSD_TMU_DIGITIZE digType) {m_cxtData->TMUShadow.TMUDigType = digType; }
    MSD_TMU_DIGITIZE GetTMUDigType() const {return m_cxtData->TMUShadow.TMUDigType; } 
 
    void SetTMUArmMode(  MSD_TMU_ARM ArmMode) {m_cxtData->TMUShadow.ArmMode = ArmMode; }
    MSD_TMU_ARM GetTMUArmMode() const {return m_cxtData->TMUShadow.ArmMode; } 
     
    void SetTMUArmEdge(  MSD_TMU_EDGE ArmEdge) {m_cxtData->TMUShadow.ArmEdge = ArmEdge; }
    MSD_TMU_EDGE GetTMUArmEdge() const {return m_cxtData->TMUShadow.ArmEdge; }    
    
    void SetTMUArmPin(const int ArmPin) {m_cxtData->TMUShadow.ArmPin = ArmPin; }
    int GetTMUArmPin() const {return m_cxtData->TMUShadow.ArmPin; }    
   
    void SetTMUTimeDelay(const float TimeDelay) {m_cxtData->TMUShadow.TimeDelay = TimeDelay; }
    float GetTMUTimeDelay() const {return m_cxtData->TMUShadow.TimeDelay; }
    
    void SetTMUEventDelay(const unsigned EventDelay) {m_cxtData->TMUShadow.EventDelay = EventDelay; }
    unsigned GetTMUEventDelay() const {return m_cxtData->TMUShadow.EventDelay; }
 
    void SetTMUSyncRef(const std::string SyncRef) { 
        if (!SyncRef.empty()) 
            strncpy (m_cxtData->TMUShadow.SyncRef, SyncRef.c_str(), 128); 
        else 
            m_cxtData->TMUShadow.SyncRef[0] = '\0'; 
    }
    const std::string GetTMUSyncRef() const { return std::string(m_cxtData->TMUShadow.SyncRef); }

    void SetTMUResultType(  MSD_TMU_STAT ResultType) {m_cxtData->TMUShadow.ResultType = ResultType; }
    MSD_TMU_STAT GetTMUResultType() const {return m_cxtData->TMUShadow.ResultType; }  

    void SetTMUBurstResult(const ULONG* BurstResult, const unsigned points ) 
    {
        for(unsigned int i = 0; i < points; i++)
         m_cxtData->TMUShadow.BurstResult[i] = BurstResult[i]; 
    }

    ULONG* GetTMUBurstResult() {return m_cxtData->TMUShadow.BurstResult; } 

    void SetTMUTimeout(const float Timeout) {m_cxtData->TMUShadow.Timeout = Timeout; }
    float GetTMUTimeout() const {return m_cxtData->TMUShadow.Timeout; }

    void SetTMUTimeoutFlag(const bool Timeout) {m_cxtData->TMUShadow.TimeoutFlag = Timeout; }
    bool GetTMUTimeoutFlag() const {return m_cxtData->TMUShadow.TimeoutFlag; }

    void SetTMUWindowMode(const bool window) {m_cxtData->TMUShadow.WindowMode = window; }
    bool GetTMUWindowMode() const {return m_cxtData->TMUShadow.WindowMode; }

    void SetTMUMasterType(const MSD_TMU_MASTER master) {m_cxtData->TMUShadow.MasterType = master; }
    MSD_TMU_MASTER GetTMUMasterType() const {return m_cxtData->TMUShadow.MasterType; }

    void SetTMUMasterPinArray(const int masterPinArr[maxNumFX1Tmu])
    {
        for (int i = 0; i < maxNumFX1Tmu; i++)
        {
            m_cxtData->TMUShadow.masterPinArr[i] = masterPinArr[i]; 
        }
     }
    void GetTMUMasterPinArray(int masterPinArr[maxNumFX1Tmu])  
    {
        for (int i = 0; i < maxNumFX1Tmu; i++)
        {
            masterPinArr[i] = m_cxtData->TMUShadow.masterPinArr[i]; 
        }
     }

    void SetTMUMasterArray(const bool masterArr[maxNumFX1Tmu]) 
    {
        for (int i = 0; i < maxNumFX1Tmu; i++)
        {
            m_cxtData->TMUShadow.masterArr[i] = masterArr[i]; 
        }
     }
    void GetTMUMasterArray(bool masterArr[maxNumFX1Tmu])  
    {
        for (int i = 0; i < maxNumFX1Tmu; i++)
        {
            masterArr[i] = m_cxtData->TMUShadow.masterArr[i]; 
        }
     }

    void SetTMUMasterArrayDir(const bool masterArrDir[maxNumFX1Tmu]) 
    {
        for (int i = 0; i < maxNumFX1Tmu; i++)
        {
            m_cxtData->TMUShadow.masterArrDir[i] = masterArrDir[i]; 
        }
     }
    void GetTMUMasterArrayDir(bool masterArrDir[maxNumFX1Tmu])  
    {
        for (int i = 0; i < maxNumFX1Tmu; i++)
        {
            masterArrDir[i] = m_cxtData->TMUShadow.masterArrDir[i]; 
        }
     }

    void SetTMUMasterPinArrayStop(const int masterPinArrStop[maxNumFX1Tmu])
    {
        for (int i = 0; i < maxNumFX1Tmu; i++)
        {
            m_cxtData->TMUShadow.masterPinArrStop[i] = masterPinArrStop[i]; 
        }
     }
    void GetTMUMasterPinArrayStop(int masterPinArrStop[maxNumFX1Tmu])  
    {
        for (int i = 0; i < maxNumFX1Tmu; i++)
        {
            masterPinArrStop[i] = m_cxtData->TMUShadow.masterPinArrStop[i]; 
        }
     }
    void SetTMUMasterPinArrayTrig(const int masterPinArrTrig[maxNumFX1Tmu])
    {
        for (int i = 0; i < maxNumFX1Tmu; i++)
        {
            m_cxtData->TMUShadow.masterPinArrTrig[i] = masterPinArrTrig[i]; 
        }
     }
    void GetTMUMasterPinArrayTrig(int masterPinArrTrig[maxNumFX1Tmu])  
    {
        for (int i = 0; i < maxNumFX1Tmu; i++)
        {
            masterPinArrTrig[i] = m_cxtData->TMUShadow.masterPinArrTrig[i]; 
        }
     }

	void SetTMUMSDIPatternTrig(const int ct_chan[maxNumFX1Tmu])
    {
	    for (int i = 0; i < maxNumFX1Tmu; i++)
        {
            m_cxtData->TMUShadow.ct_chan[i] = ct_chan[i]; 
		}
     }
    void GetTMUMSDIPatternTrig(int ct_chan[maxNumFX1Tmu])  
    {
	    for (int i = 0; i < maxNumFX1Tmu; i++)
        {	
            ct_chan[i] = m_cxtData->TMUShadow.ct_chan[i]; 
		}
     }

    void SetTMUPrescaler(const int prescaleVal)
    {
        m_cxtData->TMUShadow.prescaler = prescaleVal; 

     }
    int GetTMUPrescaler()  
    {
        return m_cxtData->TMUShadow.prescaler; 

     }     

    void SetTMUSiteBitMask(LWORD tmu_sites, bool trigger)
    {
        if(trigger)
            m_cxtData->TMUShadow.tmu_tr_sites  = tmu_sites;       
        else
            m_cxtData->TMUShadow.tmu_sites = tmu_sites;
    }
    
    LWORD GetTMUSiteBitMask(bool trigger)
    {
        if(trigger)
            return m_cxtData->TMUShadow.tmu_tr_sites;       
        else    
            return m_cxtData->TMUShadow.tmu_sites;
    }

    void SetTMUOnSiteFlag(bool on_site_used, bool trigger)
    {
        if(trigger)
            m_cxtData->TMUShadow.tr_on_site_used = on_site_used;       
        else      
            m_cxtData->TMUShadow.on_site_used = on_site_used;
    }
    bool GetTMUOnSiteFlag(bool trigger) 
    {
        if(trigger)
            return m_cxtData->TMUShadow.tr_on_site_used;       
        else      
            return m_cxtData->TMUShadow.on_site_used;
    }

    void SetTMUPatternType(  MSD_TMU_PATTERN_TYPE PatType) {m_cxtData->TMUShadow.patternType = PatType; }
    MSD_TMU_PATTERN_TYPE GetTMUPatternType () const {return m_cxtData->TMUShadow.patternType; }   

  void SetTMUResolution(const int32 hsdiv) {m_cxtData->TMUShadow.hsdiv = hsdiv; }
  int32 GetTMUResolution() const {return m_cxtData->TMUShadow.hsdiv; }

  void SetTMUPllInvert(const int32 pll_invert) {m_cxtData->TMUShadow.pll_invert = pll_invert; }
  int32 GetTMUPllInvert() const {return m_cxtData->TMUShadow.pll_invert; }

 void SetTMUDebugFlag(const bool debug_flag) {m_cxtData->TMUShadow.debug_flag = debug_flag; }
 bool GetTMUDebugFlag() const {return m_cxtData->TMUShadow.debug_flag; }

  void SetTMURefClkDiv(const int32 refclkdiv) {m_cxtData->TMUShadow.refclkdiv = refclkdiv; }
  int32 GetTMURefClkDiv() const {return m_cxtData->TMUShadow.refclkdiv; }

  void SetTMUInternalStart(const int32 internal_start) {m_cxtData->TMUShadow.internal_start = internal_start; }
  int32 GetTMUInternalStart() const {return m_cxtData->TMUShadow.internal_start; }

  void GetTMUIsValidFlag(boolean isValidFlag[maxNumFX1Tmu])  
    {
        for (int i = 0; i < maxNumFX1Tmu; i++)
        {
            isValidFlag[i] = m_cxtData->TMUShadow.isValidFlag[i]; 
        }
     }
  void SetTMUIsValidFlag(boolean isValidFlag[maxNumFX1Tmu], int site) {m_cxtData->TMUShadow.isValidFlag[site] = isValidFlag[site]; }

    /*End TMU functions*/
    
    void SetMasterClockReference (const MSD_MCLK_REF reference) {m_cxtData->mclk_ref = reference;}
    void GetMasterClockReference (MSD_MCLK_REF& reference) const {reference = m_cxtData->mclk_ref;}

    void SetMasterClock (const MSD_MCLK mclk, const double frequency, const MSD_MCLK_SRC source)
        {m_MasterClock[mclk]->SetClock (frequency, source);}
    void GetMasterClock (const MSD_MCLK mclk, double& frequency, MSD_MCLK_SRC& source) const
        {m_MasterClock[mclk]->GetClock (frequency, source);}

    void SetInternalMasterClockEnable(const MSD_MCLK mclk, const bool enable)
        {m_MasterClock[mclk]->SetInternalEnable(enable);}

    bool IsInternalMasterClockEnabled(const MSD_MCLK mclk) const 
        {return m_MasterClock[mclk]->IsInternalEnabled();}

    bool IsInternalMasterClockDisabled(const MSD_MCLK mclk) const
        {return m_MasterClock[mclk]->IsInternalDisabled();}

    void SetExternalMasterClockEnable(const MSD_MCLK mclk, const bool enable)
        {m_MasterClock[mclk]->SetExternalEnable(enable);}

    bool IsExternalMasterClockEnabled(const MSD_MCLK mclk) const
        {return m_MasterClock[mclk]->IsExternalEnabled();}

    bool IsExternalMasterClockDisabled(const MSD_MCLK mclk) const
        {return m_MasterClock[mclk]->IsExternalDisabled();}

    void SetVSegClock(const VSegmentID vseg, const MSD_MCLK clock) {m_vseg[vseg]->SetClock(clock);}

    void GetVSegClock(const VSegmentID vseg, MSD_MCLK& clock) const {m_vseg[vseg]->GetClock(clock);}

    void SetVSegEnable(const VSegmentID vseg, const bool enable) {m_vseg[vseg]->SetEnable(enable);}
    bool IsVSegEnabled(const VSegmentID vseg) const {return m_vseg[vseg]->IsEnabled();}
    bool IsVSegDisabled(const VSegmentID vseg) const {return m_vseg[vseg]->IsDisabled();}

    void SetTSetT0Period (const int tset, const double period)
        {m_cxtData->patternData.SetTSetT0Period(tset, period);}
    void GetTSetT0Period (const int tset, double& period) const
        {m_cxtData->patternData.GetTSetT0Period(tset, period);}

    void SetTSetC0Period (const int tset, const double period)
        {m_cxtData->patternData.SetTSetC0Period(tset, period);}
    void GetTSetC0Period (const int tset, double& period) const
        {m_cxtData->patternData.GetTSetC0Period(tset, period);}

    FX1SharedPatternList& PatternList() {return m_cxtData->patternData;}
    FX1SyncBusShadow& SyncBus() {return *m_syncBus;};

    bool GetPatternAborted() const {return m_cxtData->patternAborted;}
    void SetPatternAborted(bool patternAborted) {m_cxtData->patternAborted = patternAborted;}

    EVP_ExecutionMode GetExecMode() const { return m_indData->patternExecMode;}
    void SetExecMode(EVP_ExecutionMode execMode) {m_indData->patternExecMode = execMode;}

    LoopCounterMode PatternLoopCounterMode() const {return m_indData->patternLoopCounterMode;}
    void SetPatternLoopCounterMode(LoopCounterMode lcMode) { m_indData->patternLoopCounterMode = lcMode;}

    bool GetPatternExecStarted() const {return m_indData->patternExecStarted;}
    void SetPatternExecStarted(bool value) { m_indData->patternExecStarted = value;}

    const char* GetLastPatternLabelExecuted() const {return m_cxtData->lastPatternLabelExecuted;}
    void SetLastPatternLabelExecuted(const char* label) {strcpy(m_cxtData->lastPatternLabelExecuted, label ? label : "");}
private:
    FX1SystemCxtData* m_cxtData;
    FX1SystemIndData* m_indData;

    FX1MasterClockShadow* m_MasterClock[Num_MSD_MasterClocks];
    FX1VSegShadow* m_vseg[ev_MaxVSegment];
    
    
    FX1SharedPatternList m_patternData;
    FX1SharedWaveformList m_regSendWaveforms;
    FX1SharedWaveformList m_acquireWaveforms;

    FX1SyncBusShadow* m_syncBus;

    bool m_patternAborted;
};


inline void FX1MasterClockShadow::Init()
{
    m_data->frequency = TR_NO_FLOAT;
    m_data->source = (MSD_MCLK_SRC)TR_NO_INT;
    m_data->int_enable = m_data->ext_enable = TR_NO_INT;
}

inline void FX1VSegShadow::Init()
{
    m_data->clock = MSD_MCLK0;
    m_data->enable = true;
}




#endif //FXSYSTEMSHADOW_H



