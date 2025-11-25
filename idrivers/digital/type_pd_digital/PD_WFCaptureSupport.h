#pragma once
/*************************************************************************\
* (c) Copyright 2014-2014, Xcerra Corporation                             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Xcerra.  Unless otherwise agreed to in       *
*   writing by Xcerra, you have no license to use or exploit this         *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Xcerra.                 *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include <map>
#include <vector>

#include "dev/UTLWFCaptureSupport.h"
#include "utl_PinML.h"

double const PD_RESOLUTION_DC(10.0e-9); // sampler at 10nS

namespace LTXC {
  namespace Core {
    class HWContext;
  }
typedef void (*SimDataSetupCallback)(int slice, int iteration, int level); 

class PDWaveToolCompareLevel
{
public:
    PDWaveToolCompareLevel( int nResId, double hi, double lo );
    PDWaveToolCompareLevel( int nResId, int vSteps, double hi, double lo );
    PDWaveToolCompareLevel() {}
    ~PDWaveToolCompareLevel() {}
    void setResid( int nResId ) { m_nResId = nResId; }
    int getResid() const { return m_nResId; }
    void setCompareLevels(double hi, double lo) { m_hi = hi; m_lo = lo; }
    void getCompareLevels(double &hi, double &lo ) { hi = m_hi; lo = m_lo; }
    void getCompareLevels(int nStep, double &hi, double &lo );

private:
    int m_nResId;
    double m_hi;
    double m_lo;
    double m_fStep;
};


struct PD_RegistersSet
{
    unsigned int armMode;      // Register CGEN_INPUT_FILT_CSR - ARM_MD
    unsigned int trigMode;     // Register CGEN_INPUT_FILT_CSR - TRIG_MD
    unsigned int dcQualMode;   // Register CGEN_INPUT_FILT_CSR - DC_QUAL_MD
    unsigned int armAddr;      // Register CGEN_ARM_ADR
    unsigned int trigCyc;      // Register CGEN_TRIG_CNT
    unsigned int stopCounter;  // Register CGEN_LEN
    unsigned int vol;          // Register CMPL_TH_REF
    unsigned int voh;          // Register CMPH_TH_REF
    unsigned int phase;        // Register TG_WFCAP
    unsigned int tg_mode_stb;  // Register TG_MODE_STB
};

typedef std::map<int, PD_RegistersSet> RegisterMap;

class PD_WFCPContext
{
public:
    PD_WFCPContext();
    ~PD_WFCPContext() {}

    void saveContext(utl_IPinML const &pins);
    void restoreContext();
    void dumpContext( RegisterMap &dumpMap );

private:
    void save_dcm();

    RegisterMap m_mapRegisters;  // std::map< resID, PD_RegistersSet>
    utl_IPinML ipins;
};

struct PD_WFCSliceParams
{
    utl_IPinML              activeIPins;
    UTLWFCaptureSliceParams sliceParams;

    unsigned int            nCurStartCycle; // StartCycle number for the current burst execution
};

class PD_WFCManager
{
public:
    static PD_WFCManager *getInstance();
    static void releaseInstance();

    ~PD_WFCManager();
    void setupResponseCapture(int objectId, utl_IPinML const &pins);
    bool setupScopeCapture(int objectId, utl_IPinML const &pins);
    void wfCaptureObjectSetup( int objectId );
    void releaseCapture();
    void setupNextBurst(int objectId);
    void setupNextStep();
    typedef std::vector<std::pair<double, char> > TimeStateList; // <time offset, state>
    struct TransInfo {
        TimeStateList   timeStates;
        double voh;
        double vol;
        int resId;
    };
    typedef std::map<int, TransInfo> TransInfoMap; // <pgid, TransInfo>
    void fillResponseDatalogStream(Core::HWContext &hwc, TransInfoMap &pgidTransInfos);
    void fillScopeDatalogStream(Core::HWContext &hwc, TransInfoMap &pgidTransInfos);
    
    unsigned int getNumBursts(double res, double duration);
    bool isLastBurst() const;
    double getResolution(double res) const;
    double getHwResolution() const;
    int getVSteps(int vstep = -1);
    bool CaptureInProgress()                   { return m_bCaptureInProgress; }
    void saveContext( const utl_IPinML &pins ) { m_Context.saveContext( pins ); }
    void restoreContext()                      { m_Context.restoreContext(); }
    void setSimDataCallbackFunction(SimDataSetupCallback callbackFunc);
    int  getPhaseIdx() const                   { return phaseIdxCurrent; }
 private:
    PD_WFCManager();
    void hwSetup(bool isResponseMode);
    void setupResToPinMap();
    void processCompareLevels(utl_IPinML const &pins, double vol, UTLWFCaptureVoltageType volType, double voh, UTLWFCaptureVoltageType vohType);
    void processCompareLevels(utl_IPinML const &pins, int nSteps, double vol, double voh);

    // for SUT usage
    void dumpContext( RegisterMap &dumpMap ) { m_Context.dumpContext( dumpMap ); }

    // Capture inputs
    Core::Resource m_curRsrc;   // resource list for capture
    utl_IPinML m_CurIPins;      // current internal PinML
    double resolution;          // resolution even out within sampling period
    double m_sampleResolution;  // time interval between samples in the sampler. Nominally 10nS but affected by base period
    double m_5nsResolution;     // time interval between samples in the sampler. Nominally 5nS but affected by base period
    int vstepIdxMax;            // total voltage steps (scope mode only)
    int vstepIdxCurrent;        // current Voltage step index (scope mode only)
    double timestampMax;        // greatest timestamp from capture retrieval per iteration
    int phaseIdxMax;            // total number of phase per pair of voltage levels
    int phaseIdxCurrent;        // per slice?
    bool isBurstComplete;       // per phase burst completion flag per slice?
    double maxPipelineOffset;   // maximum value of PipelineOffset (these values vary per pin)

    bool                                m_bCaptureInProgress;   //
    std::map< int, const utl_PinSRec *> m_mResToPin;            // std::map< resID, utl_PinSRec>
    std::map< int, UTLDigitalSlice>     m_mResToSlice;          // std::map< resID, utl_PinSRec>
    std::vector< PD_WFCSliceParams >    m_aSliceParams;
    std::map< int, std::vector< std::pair< char, int > > >     m_aMergedScopeArray;
    std::map< int, std::vector< std::pair< char, double > > >  m_aMergedResponseArray; // std::map<pgid, vector<state, time>>>
    std::map< int, PDWaveToolCompareLevel *> m_mapCapResidLevels;
    UTL::FloatM1D volM1D, vohM1D;
    
    PD_WFCPContext       m_Context;
    SimDataSetupCallback simDataSetupCallback;
    static PD_WFCManager *m_pInstance;
};
}
