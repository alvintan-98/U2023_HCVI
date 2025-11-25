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
#include "dev/UTLWFCaptureSupport.h"

#include <map>
#include <vector>

double XS_GetCT2HighCal(int t_pin);
const double EVw_RESOLUTION = 5e-9;
const double LORES_RESOLUTION_BASE = 160e-9;

namespace LTXC
{
class WFCTestClass;
namespace Core
{
class HWContext;
}
//  namespace XS {
typedef void (*SimDataSetupCallback)(int slice, int iteration, int level);

class XSWaveToolCompareLevel
{
public:
    XSWaveToolCompareLevel(int t_chan, double hi, double lo);
    XSWaveToolCompareLevel(int t_chan, int vSteps, double hi, double lo);
    XSWaveToolCompareLevel() { }
    ~XSWaveToolCompareLevel() { }
    void setTChan(int t_chan) { m_tchan = t_chan; }
    int getTChan() const { return (m_tchan); }
    void setCompareLevels(double hi, double lo) { m_hi = hi; m_lo = lo; }
    void getCompareLevels(double& hi, double& lo) { hi = m_hi; lo = m_lo; }
    void getCompareLevels(int nStep, double& hi, double& lo);

private:
    int m_tchan;
    double m_hi;
    double m_lo;
    double m_fStep;
};

class XS_WFCManager
{
public:

    static XS_WFCManager* getInstance();

    ~XS_WFCManager();

    static void XsStartBurst();
    static bool XsWaitForBurstDone();

    bool DoResponseLogStep (UTLWFCaptureSupport &wfCapture, int iteration, const utl_IPinML &pins);
    bool DoScopeLogStep (UTLWFCaptureSupport &wfCapture, int iteration, const utl_IPinML &pins);

    void ProcessGlobalParams(UTLWFCaptureSupport& wfCapture, utl_IPinML const& pins);
    void setupResponseCapture(UTLWFCaptureSupport& wfCapture, utl_IPinML const& pins);
    bool setupScopeCapture(UTLWFCaptureSupport& wfCapture, utl_IPinML const& pins);
    void releaseCapture();
    void setupNextBurst(UTLWFCaptureSupport& wfCapture);
    typedef std::vector<std::pair<double, char> > TimeStateList; // <time offset, state>
    struct TransInfo
    {
        TimeStateList	timeStates;
        double voh;
        double vol;
        int t_pin;
    };
    typedef std::map<int, TransInfo> TransInfoMap; // <pgid, TransInfo>
    void SaveSliceRegisters ();
    void RestoreSliceRegisters ();
    void SavePinRegisters (const utl_IPinML &backupPins);
    void RestorePinRegisters();
    void fillResponseDatalogStream(const utl_IPinML &pins, XS_WFCManager::TransInfoMap& pgidTransInfos);
    void fillScopeDatalogStream(const utl_IPinML &pins, XS_WFCManager::TransInfoMap& pgidTransInfos);

    unsigned int getNumBursts();
    bool isLastBurst() const;
    double getResolution() const { return m_resolution; }
    double GetHardwareResolution() const;
    int getVSteps(int vstep = -1);
    bool CaptureInProgress()		{ return (m_bCaptureInProgress); }
    void hwSetup();
    static void InitializeWFCaptureHW ();

private:
    XS_WFCManager();

    void processCompareLevels(utl_IPinML const& pins, double vol, UTLWFCaptureVoltageType volType, double voh, UTLWFCaptureVoltageType vohType);
    void processCompareLevels(utl_IPinML const& pins, int nSteps, double vol, double voh);
    double GetMaxScanTime(const utl_IPinML& pins, double log_resolution = EVw_RESOLUTION) const;

    // Hardware access funtions
    void setupVoltageLevels(utl_IPinML const& pins);
    bool GetLoresEnabled() const;
    void SetupLoresMode (int multiplier);
    void SetDelayForPhase(double delay);
    void SetTriggerAndArmMode(int startCycle, int cycleCount, int startAddr);
    void ReadResponseLog (int t_pin,  double remainingTime, double offset, TimeStateList &samples, double &maxTime);
    double GetMarkerMulti ();
    int StuffCalFactors (int t_pin, double offset, double &riseCalFactor, double &fallCalFactor  );

    // Capture inputs
    utl_IPinML	m_CurIPins;          // current internal PinML
    UTL::SITE m_site;                // current site
    double m_resolution;             // resolution even out within sampling period
    int m_vstepIdxMax;               // total voltage steps (scope mode only)
    int m_vstepIdxCurrent;           // current Voltage step index (scope mode only)
    double m_timestampMax;           // greatest timestamp from capture retrieval per iteration
    int m_phaseIdxMax;               // total number of phase per pair of voltage levels
    int m_phaseIdxCurrent;           // current phase in progress
    int m_numPass;                   // total number of passes needed
    double m_duration;               // expected duration of the capture
    int m_passCurrent;               // current pass in progress
    bool m_isBurstComplete;          // true if all passes are done and we are ready for next phase
    bool m_bCaptureInProgress;       // true if capture is in progress
    std::map<int, XSWaveToolCompareLevel *> m_mapCapResidLevels;


    SimDataSetupCallback m_simDataSetupCallback;
};
}
