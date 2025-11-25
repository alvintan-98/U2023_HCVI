/* @file RFMUXVerifyScalar.cpp
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2023-2024, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Matt Begg                 05/22/2023          Created.
 *
 */

// Concept:
//
// VerifyScalar sweeps from high level to low level with the Source and Measure,
// verifying both at the same time.
//
// Key functionality: Allow sweeping Source and Measure beyond range covered
// by power sensor.
//
// Assuming the full Level range is covered:
//
// 0) The Source and Measure are programmed to their maximum Levels
// 1) The Measure is walked down until it gets to the same level as the Source
//    Record this measured power (Source Level == Measure Level) for normalization later.
// 2) The Source is walked down by TBD dB. (TBD chosen to preserve Measure SNR)
//    Record the power for this bottom Source Level for normalization later.
// 3) If Measure is at max gain, go back to 1, else just keep walking the Source down.
//
// Normalization Analogy:
// Assume you have a ruler which is too short to measure a rod.
// Start by placing the zero of the ruler at one end of the rod, then mark
// the rod at the other end of the ruler.  Move the ruler so its zero is at
// the mark and repeat until you know how many ruler lengths + some fraction
// measured by the ruler at the other end of the rod.
//
// Normalization with Source and Measure:
// Assumption 1: The Measure is linear so long as we are not in compression or
//               too close to the noise floor.  The Measure dynamic range is
//               much smaller than the Source's.
// Assumption 2: The Source is stable over the timeframe it takes the Measure
//               to change states, so by leaving it at one state we can effectively
//               "mark" the Source's range and measure the same point with "both
//               ends of the ruler" (the Measure range.)
// If the Measure is completely uncalibrated, we can measure the source at some
// Reference level then, by using the linearity of the measure, tell how many dB
// down any point on the Source is relative to that Reference.  If we measure
// the Reference (or any other point on the measured range of the Source) with a
// power sensor we can establish Source absolute accuracy anywhere in its range.
//
// This normalization can be used at boundaries where the Source and Measure
// change paths, which is typically where the largest errors occur.
//
// This normalization is not perfect - there is noise, the measure is not perfectly
// linear and the effect of the change in impedance from DSAs and path changes
// gets normalized out.
//
// Other Measurements:
//  P1dB - 1dB compression point - separate program
//  DNL - Differential Non-Linearity - source verify
//  SNR - Signal to Noise Ratio (and Measure Noise Floor)
//  Digitizer Usage - Are we using the digitizer optimally? - No SVM spec on this,
//                    not monotonic --> hard to come up with good limits and lots
//                    of limits --> Removed
//
// Goals:
//  * Prove system has specified accuracy (with guardband)
//  * 100% CalFactor coverage: Bill Reid to Matt Begg 5/11/23
//    - This code only looks for RFMUX specific coverage - not underlying driver
// Non-goals:
//  * Prove driver is correct
//  * Prove we can do math
//  * Prove hardware is correct
//  * State coverage
//
// 100% CalFactor coverage may be impossible - some cal factors may never be used.
//      (100% coverage of accessible cal factors should be satisfactory.)
//
// "Not State Coverage" means we don't have to test the same DSA setting or
// same Level in both High SNR and High Linearity modes, for instance, so long
// as the same CalFactors are used for both.
//
// How do we know we have 100% CalFactor Coverage?
// * Can read cal factors from cal file
// * Cal factors map to specific hardware (e.g. DSA) states
// * Read back hardware state to know which hardware states are being used
// * Force Level+MaxLevel resolution to 0.01dB --> enumerable number of states per frequency
//   (Issue for PA Cal)


#include "RFMUXVerifyScalar.h"
#include "RFMUXVerifyTestIDRegistry.h" // for localRegistry[]
#include "../../common/support/RFInitializeFunctions.h"
#include "../../common/support/RFLoadboardFunctions.h"
#include "../support_lib/reddragon_support/idriver/RedDragonSupport.h"
#include "dev/UTLCalFactorCoverage.h"
#include "rfmux_cal_object.h"
#include <sstream>

using namespace RFMUXFunctions;
using namespace Plottable;

#define ONE_MHZ 1e6
using namespace DCV;


enum LoopSrcMsrSens {
    Loop,
    Src,
    Msr,
    Sens
};
enum LinSnr {
    Lin,
    Snr
};
enum MeasType {
    Error,
    CapSnr,     // Capture SNR (not normalized to 1Hz)
    Noise,      // Measure noise floor (normalized to 1Hz bandwidth)
    SrcSnr,      // Source SNR (with the noise normalized to 1Hz bandwidth)
    SplitError   //PortExp Source split mode 
};

#define KEY(loopSrcMsrSens, linSnr, measType, filtCombo) (filtCombo + 100*measType + 1000*linSnr + 10000*loopSrcMsrSens)

struct TstIdCategoryInfo {
    int     key;
    int     startId;
    double  levelOffset;    // If the min level is -120.00, set this to +120 to prevent negative numbers
    double  resScale;       // Set to 10 for 0.1dB resolution, 100 for 0.01dB resolution
    const char* testName;   // For comment string
};

// TestID Allocation
const int nLTIDs = (23 - -120) * 10/*resScale*/ + 1; // = 1431
const int tidBase = nLTIDs*57;
static const TstIdCategoryInfo categoryInfo[] = {
    // High Linearity mode
    // Length = 2*((23.00 - -120) * 100 + 1) = 2862
    // (points measured twice: src sweep + msr sweep)
    // Answers the question: How far off are we from the expected value?
    { KEY(Loop, Lin, Error , 17), nLTIDs *  0,   120.00,  10, "RFMuxScaVrf Loop LIN Error  FC17 " },
    // Answers the question: Is the SNR good enough for a stable capture?
    { KEY(Loop, Lin, CapSnr, 17), nLTIDs *  2,   120.00,  10, "RFMuxScaVrf Loop LIN capSNR FC17 " },
    { KEY(Loop, Lin, Error ,  9), nLTIDs *  4,   120.00,  10, "RFMuxScaVrf Loop LIN Error  FC9  " },
    { KEY(Loop, Lin, CapSnr,  9), nLTIDs *  6,   120.00,  10, "RFMuxScaVrf Loop LIN capSNR FC9  " },
    { KEY(Loop, Lin, Error , 10), nLTIDs *  8,   120.00,  10, "RFMuxScaVrf Loop LIN Error  FC10 " },
    { KEY(Loop, Lin, CapSnr, 10), nLTIDs * 10,   120.00,  10, "RFMuxScaVrf Loop LIN capSNR FC10 " },
    { KEY(Loop, Lin, Error , 13), nLTIDs * 12,   120.00,  10, "RFMuxScaVrf Loop LIN Error  FC13 " },
    { KEY(Loop, Lin, CapSnr, 13), nLTIDs * 14,   120.00,  10, "RFMuxScaVrf Loop LIN capSNR FC13 " },

    // High SNR mode
    { KEY(Loop, Snr, Error , 17), nLTIDs * 16,   120.00,  10, "RFMuxScaVrf Loop SNR Error  FC17 " },
    { KEY(Loop, Snr, CapSnr, 17), nLTIDs * 18,   120.00,  10, "RFMuxScaVrf Loop SNR capSNR FC17 " },
    { KEY(Loop, Snr, Error ,  9), nLTIDs * 20,   120.00,  10, "RFMuxScaVrf Loop SNR Error  FC9  " },
    { KEY(Loop, Snr, CapSnr,  9), nLTIDs * 22,   120.00,  10, "RFMuxScaVrf Loop SNR capSNR FC9  " },
    { KEY(Loop, Snr, Error , 10), nLTIDs * 24,   120.00,  10, "RFMuxScaVrf Loop SNR Error  FC10 " },
    { KEY(Loop, Snr, CapSnr, 10), nLTIDs * 26,   120.00,  10, "RFMuxScaVrf Loop SNR capSNR FC10 " },
    { KEY(Loop, Snr, Error , 13), nLTIDs * 28,   120.00,  10, "RFMuxScaVrf Loop SNR Error  FC13 " },
    { KEY(Loop, Snr, CapSnr, 13), nLTIDs * 30,   120.00,  10, "RFMuxScaVrf Loop SNR capSNR FC13 " },

    // After separating Source from Measure
    // Length = 1*((23.00 - -120) * 100 + 1) = 2862
    { KEY(Src , Lin, Error , 17), nLTIDs * 31,   120.00,  10, "RFMuxScaVrf Src  LIN Error  FC17 " },
    { KEY(Msr , Lin, Error , 17), nLTIDs * 32,   120.00,  10, "RFMuxScaVrf Msr  LIN Error  FC17 " },
    { KEY(Src , Lin, Error ,  9), nLTIDs * 33,   120.00,  10, "RFMuxScaVrf Src  LIN Error  FC9  " },
    { KEY(Msr , Lin, Error ,  9), nLTIDs * 34,   120.00,  10, "RFMuxScaVrf Msr  LIN Error  FC9  " },
    { KEY(Src , Lin, Error , 10), nLTIDs * 35,   120.00,  10, "RFMuxScaVrf Src  LIN Error  FC10 " },
    { KEY(Msr , Lin, Error , 10), nLTIDs * 36,   120.00,  10, "RFMuxScaVrf Msr  LIN Error  FC10 " },
    { KEY(Src , Lin, Error , 13), nLTIDs * 37,   120.00,  10, "RFMuxScaVrf Src  LIN Error  FC13 " },
    { KEY(Msr , Lin, Error , 13), nLTIDs * 38,   120.00,  10, "RFMuxScaVrf Msr  LIN Error  FC13 " },

    { KEY(Src , Snr, Error , 17), nLTIDs * 39,   120.00,  10, "RFMuxScaVrf Src  SNR Error  FC17 " },
    { KEY(Msr , Snr, Error , 17), nLTIDs * 40,   120.00,  10, "RFMuxScaVrf Msr  SNR Error  FC17 " },
    { KEY(Src , Snr, Error ,  9), nLTIDs * 41,   120.00,  10, "RFMuxScaVrf Src  SNR Error  FC9  " },
    { KEY(Msr , Snr, Error ,  9), nLTIDs * 42,   120.00,  10, "RFMuxScaVrf Msr  SNR Error  FC9  " },
    { KEY(Src , Snr, Error , 10), nLTIDs * 43,   120.00,  10, "RFMuxScaVrf Src  SNR Error  FC10 " },
    { KEY(Msr , Snr, Error , 10), nLTIDs * 44,   120.00,  10, "RFMuxScaVrf Msr  SNR Error  FC10 " },
    { KEY(Src , Snr, Error , 13), nLTIDs * 45,   120.00,  10, "RFMuxScaVrf Src  SNR Error  FC13 " },
    { KEY(Msr , Snr, Error , 13), nLTIDs * 46,   120.00,  10, "RFMuxScaVrf Msr  SNR Error  FC13 " },

    //PortEXP split mode error 
    { KEY(Src , Lin, SplitError , 17), nLTIDs * 47,   120.00,  10, "RFMuxScaVrf Src  Lin Split Error FC17 " },
    { KEY(Src , Snr, SplitError , 17), nLTIDs * 48,   120.00,  10, "RFMuxScaVrf Src  Snr Split Error FC17 " },
    { KEY(Src , Lin, SplitError , 9),  nLTIDs * 49,   120.00,  10, "RFMuxScaVrf Src  Lin Split Error FC9 " },    
    { KEY(Src , Snr, SplitError , 9),  nLTIDs * 50,   120.00,  10, "RFMuxScaVrf Src  Snr Split Error FC9 " },    

    // Verify the Measure Noise Floor
    // Length =  1  *((23.00 - -120) * 100 + 1) = 1431
    { KEY(Msr , Lin, Noise , 17), nLTIDs * 51,   120.00,  10, "RFMuxScaVrf Msr  LIN Noise 1HzBW FC17 " },
    { KEY(Msr , Lin, Noise ,  9), nLTIDs * 52,   120.00,  10, "RFMuxScaVrf Msr  LIN Noise 1HzBW FC9  " },
    { KEY(Msr , Lin, Noise , 10), nLTIDs * 53,   120.00,  10, "RFMuxScaVrf Msr  LIN Noise 1HzBW FC10 " },
    { KEY(Msr , Lin, Noise , 13), nLTIDs * 54,   120.00,  10, "RFMuxScaVrf Msr  LIN Noise 1HzBW FC13 " },

    { KEY(Msr , Snr, Noise , 17), nLTIDs * 55,   120.00,  10, "RFMuxScaVrf Msr  SNR Noise 1HzBW FC17 " },
    { KEY(Msr , Snr, Noise ,  9), nLTIDs * 56,   120.00,  10, "RFMuxScaVrf Msr  SNR Noise 1HzBW FC9  " },
    { KEY(Msr , Snr, Noise , 10), nLTIDs * 57,   120.00,  10, "RFMuxScaVrf Msr  SNR Noise 1HzBW FC10 " },
    { KEY(Msr , Snr, Noise , 13), nLTIDs * 58,   120.00,  10, "RFMuxScaVrf Msr  SNR Noise 1HzBW FC13 " },

    // This is supposed to verify the Source SNR but we are measure limited below a certain point
    // Length =  1  *((23.00 - -120) * 100 + 1) = 1431
    { KEY(Loop, Lin, SrcSnr,  0), nLTIDs * 59,   120.00,  10, "RFMuxScaVrf Loop LIN SNR   1HzBW  " },
    { KEY(Loop, Snr, SrcSnr,  0), nLTIDs * 60,   120.00,  10, "RFMuxScaVrf Loop SNR SNR   1HzBW  " },

    { KEY(Sens, Lin, Error ,  0),       tidBase+0,       0.00,   1, "RFMuxScaVrf Sensor High Lin Error " },   // Length = 1, TstIdRefSensLinErr
    { KEY(Sens, Lin, Noise ,  0),       tidBase+1,       0.00,   1, "RFMuxScaVrf Sensor High Lin Noise " },   // Length = 1, TstIdRefSensLinNoise
    { KEY(Sens, Snr, Error ,  0),       tidBase+2,       0.00,   1, "RFMuxScaVrf Sensor High SNR Error " },   // Length = 1, TstIdRefSensSnrErr
    { KEY(Sens, Snr, Noise ,  0),       tidBase+3,       0.00,   1, "RFMuxScaVrf Sensor High SNR Noise " },   // Length = 1, TstIdRefSensSnrNoise
    { KEY(Sens, Lin, SplitError ,  0),  tidBase+4,       0.00,   1, "RFMuxScaVrf Sensor High Lin SplitError " },   // Length = 1, TstIdRefSensLinSplitErr
    { KEY(Sens, Snr, SplitError ,  0),  tidBase+5,       0.00,   1, "RFMuxScaVrf Sensor High SNR SplitError " },   // Length = 1, TstIdRefSensSnrSplitErr    
//  { KEY(0   , 0  , 0     ,  0), tidBase+4,       0.00,   1, "" },   // next

    // Also: Linearity w. different MaxLevel values, PortEXP Split mode
};

std::map<int, int> keyMap;



// TODO:  Extend to include Reflected coupler since Path 8(6) cal factors not tested by RF_SCALAR path tables.  Only need one level?
static const MeasSetup measSetups[] = {

    // 10kHz RBW
#if 1
    // Agrees with ADC Frequencies in currently released Cals
    // DDC to 0Hz assumes the WDSP Firmware Fix is in use
    // Start  Stop     BandW   LO Offs  doDDc BBand  IF Filt Type    IF Filt Freq MSB Frq Diplex  ADC Fs    Deci Samps FC-1
    {   10e6,  600e6,    6e6,    4.8e6, true,  0.0, RF_FILTER_LOW_PASS,    50e6,  900e6,    7e6, 2.4576e9, 1024, 240, 16 }, // FC 17
    {  600e6, 8500e6,  400e6, 288.0e6,  true,  0.0, RF_FILTER_LOW_PASS,  1000e6,  900e6,  400e6, 2.3040e9, 1536, 150,  8 }, // FC  9
    // User Doc specifies center freq of 430MHz but DCV uses 570MHz
    { 1200e6, 8500e6,  840e6,  570.0e6, true,  0.0, RF_FILTER_LOW_PASS,  1000e6,  900e6,  800e6, 2.4576e9, 1024, 240,  9 }, // FC 10
    // User Doc specifies center freq of 1700MHz but DCV use 1843.2MHz
    { 4800e6, 8500e6, 1400e6, 1843.2e6, true,  0.0, RF_FILTER_HIGH_PASS, 1000e6, 2400e6, 3200e6, 2.4576e9, 1024, 240, 12 }, // FC 13
#else
    // Start  Stop     BandW   LO Offs  doDDc BBand IF Filt Type    IF Filt Freq MSB Frq Diplex  ADC Fs    Deci Samps FC-1
    {   10e6,  600e6,    6e6,    4.8e6, true,  0.0, RF_FILTER_LOW_PASS,    50e6,  900e6,    7e6, 2.4576e9, 1024, 240, 16 }, // FC 17 - baseband Fs = 2.4MHz
    {  600e6, 8500e6,  400e6,  288.0e6, true,  0.0, RF_FILTER_LOW_PASS,  1000e6,  900e6,  400e6, 2.4576e9, 1024, 240,  8 }, // FC  9
    // User Doc specifies center freq of 430MHz but DCV uses 570MHz
    { 1200e6, 8500e6,  840e6,  570.0e6, true,  0.0, RF_FILTER_LOW_PASS,  1000e6,  900e6,  800e6, 2.4576e9, 1024, 240,  9 }, // FC 10
    // User Doc specifies center freq of 1700MHz but DCV use 1843.2MHz
    { 4800e6, 8500e6, 1400e6, 1843.2e6, true,  0.0, RF_FILTER_HIGH_PASS, 1000e6, 2400e6, 3200e6, 2.4576e9, 1024, 240, 12 }, // FC 13 - Samples must be a multiple of 3
#endif
/*
    // Demonstrate effect of different Fs values on Measure Gain
    // 10kHz RBW
    // Start  Stop     BandW   LO Offs  doDDc BBand  IF Filt Type    IF Filt Freq MSB Frq Diplex  ADC Fs    Deci   Samps  FC-1               Sample Rate
    {  600e6, 8500e6,  400e6, 288.0e6,  true, 150e3, RF_FILTER_LOW_PASS, 1000e6,   900e6,  400e6,  2.304e9, 96	, 2400  ,  8 }, // FC  9    24,000,000	 Old Standard ADC Fs
    {  600e6, 8500e6,  400e6, 288.0e6,  true, 150e3, RF_FILTER_LOW_PASS, 1000e6,   900e6,  400e6,  1.920e9, 80	, 2400  ,  8 }, // FC  9    24,000,000	 Computed by driver if asked for 24MSPS

    {  600e6, 8500e6,  400e6, 288.0e6,  true, 150e3, RF_FILTER_LOW_PASS, 1000e6,   900e6,  400e6,  2.4576e9,256 ,  960  ,  8 }, // FC  9      9,600,000	 New Standard ADC Fs
    {  600e6, 8500e6,  400e6, 288.0e6,  true, 150e3, RF_FILTER_LOW_PASS, 1000e6,   900e6,  400e6,  1.8432e9,192 ,  960  ,  8 }, // FC  9      9,600,000	 Computed by driver if asked for 9.6MSPS
*/

};
static const int numMeasSetups(sizeof(measSetups)/sizeof(measSetups[0]));


void LevelFreqLimitsTable::buildTable(const char* prefix, const std::vector<double>& levels, const std::vector<double>& freqs, RFMUXBase* rfmb)
{
    // Prevent table from being rebuilt on subsequent runs
    if (_prefix == prefix)
        return;

    // The SVM is written in terms of individual levels but ranges of frequencies
    const int numFreqs(freqs.size());
    const int numLevels(levels.size());

    _prefix = prefix;
    _levels = levels;
    _freqs = freqs;
    _levelMult = numFreqs-1;
    _limits.resize(numLevels*_levelMult);
    _rfmb = rfmb;

    for (int levelIdx = 0; levelIdx < numLevels; ++levelIdx) {
        for (int freqIdx = 0; freqIdx < numFreqs-1; ++freqIdx) {
            std::stringstream tag;
            tag << prefix << "_" << std::fixed << std::setprecision(0) << _levels[levelIdx]
                << "_" << std::setprecision(0) << _freqs[freqIdx]
                << "_" << std::setprecision(0) << _freqs[freqIdx+1];
            RFMUXBase::Limit_struct lims(_rfmb->GetLimits(tag.str().c_str()));
            accessLimit(levelIdx, freqIdx) = lims;
        }
    }
}


RFMUXBase::Limit_struct LevelFreqLimitsTable::getLimits(double level, double freq) const
{
    int levelIdx(findLevelIdx(level));
    int freqIdx(findFreqIdx(freq));
    return accessLimit(levelIdx, freqIdx);
}


int LevelFreqLimitsTable::findLevelIdx(double level) const
{
    const int numLevels(_levels.size());
    int levelIdx(0);
    for ( ; levelIdx < numLevels-1 && level <= _levels[levelIdx+1]; ++levelIdx) { }
    return levelIdx;
}


int LevelFreqLimitsTable::findFreqIdx(double freq) const
{
    double freqMHz(freq*1e-6);
    int freqIdx(0);
    for ( ; freqIdx < _levelMult-1 && freqMHz >= _freqs[freqIdx+1]; ++freqIdx) { }
    return freqIdx;
}


struct TempPlots {
    PlotTable* rdSrcTable;
    PlotTable* peSrcTable;
    PlotTable* rdMsrTable;
    PlotTable* peMsrTable;
    std::vector<double> pmeSrcTemperature;  // index by pin
    std::vector<double> pmeMsrTemperature;
    std::vector<double> rdSrcTemperature;
    std::vector<double> rdMsrTemperature;
    TempPlots() : rdSrcTable(nullptr), peSrcTable(nullptr), rdMsrTable(nullptr), peMsrTable(nullptr) { }
    ~TempPlots() { delete rdSrcTable; delete peSrcTable; delete rdMsrTable; delete peMsrTable; }
    void init(UTL::PinML srcPins, UTL::PinML msrPins, DoubleList &freqList, LevelList &levelList, double pmeSrcTemperature_[], double pmeMsrTemperature_[], double rdSrcTemperature_[], double rdMsrTemperature_[]);
    void recordBaseline();
    void recordTemperatures(ResultsT &results, int pinIdx, int rsltIdx, double freq, int freqIdx, RFMUX::RFMUX_CAL_OBJECT *pCalObject, const Plottable::LevelList *levelList, const MeasSetup& measSetup);
    void plotLinearity();
};

void TempPlots::init(UTL::PinML srcPins, UTL::PinML msrPins, DoubleList &freqList, LevelList &levelList, double pmeSrcTemperature_[], double pmeMsrTemperature_[], double rdSrcTemperature_[], double rdMsrTemperature_[])
{
    rdSrcTable = new PlotTable(srcPins, msrPins, freqList, levelList, nullptr/*additionalTraces*/);
    peSrcTable = new PlotTable(srcPins, msrPins, freqList, levelList, nullptr/*additionalTraces*/);
    rdMsrTable = new PlotTable(srcPins, msrPins, freqList, levelList, nullptr/*additionalTraces*/);
    peMsrTable = new PlotTable(srcPins, msrPins, freqList, levelList, nullptr/*additionalTraces*/);
    int numPins(srcPins.GetNumPins());
    pmeSrcTemperature.resize(numPins);
    pmeMsrTemperature.resize(numPins);
    rdSrcTemperature .resize(numPins);
    rdMsrTemperature .resize(numPins);
    for (int pinIdx = 0; pinIdx < numPins; ++pinIdx) {
        pmeSrcTemperature[pinIdx] = pmeSrcTemperature_[pinIdx];
        pmeMsrTemperature[pinIdx] = pmeMsrTemperature_[pinIdx];
        rdSrcTemperature[pinIdx]  = rdSrcTemperature_[pinIdx];
        rdMsrTemperature[pinIdx]  = rdMsrTemperature_[pinIdx];
    }
}

void TempPlots::recordTemperatures(ResultsT &results, int pinIdx, int rsltIdx, double freq, int freqIdx, RFMUX::RFMUX_CAL_OBJECT *pCalObject, const Plottable::LevelList *levelList, const MeasSetup& measSetup)
{
    PlotTable* plotTables[] = { rdSrcTable, peSrcTable, rdMsrTable, peMsrTable };
    std::vector<double>* plotTemps[] = { &pmeSrcTemperature, &pmeMsrTemperature, &rdSrcTemperature, &rdMsrTemperature };

    double *temperatures; //[RD_temp, PME_temp]

    for (int plotIdx = 0; plotIdx < 4; ++plotIdx) {
        PinM pin;
        int  path;
        double level;
        if (!(plotIdx & 0x02)) {
            pin  = plotTables[plotIdx]->srcPins(pinIdx);
            path = results.srcPath[pinIdx][rsltIdx];
            level = results.srcLevel[rsltIdx];
        } else {
            pin  = plotTables[plotIdx]->msrPins(pinIdx);
            path = results.msrPath[pinIdx][rsltIdx];
            level = results.msrLevel[rsltIdx];
        }
        int dlogPortNum = GetChanFromPinM(pin);
        FloatS freqS(freq);
        double temp;
        if (!(plotIdx & 0x01)) {
            UTL_CAL_OBJECT* utlCalObj(pCalObject);
            if (!(plotIdx & 0x02)) {
                temperatures = utlCalObj->Get(
                    (RFFactorTypeS)RFMUX::RFMUX_SCALAR_SOURCE_PATH_TEMPERATURE,
                    dlogPortNum, 1/*muxMode*/, 1/*path*/, 1/*toneModeNum*/,
                    1/*levelNum*/, 0/*adjacentPortActive*/, 1/*genOpt*/, 0, freqS);
                if (!temperatures) {
                    std::cout << "RFMUXVerifyScalar: Cannot retrieve Source Cal Temperature data for: "
                              << " Port# " << dlogPortNum << " muxMode " << 1 << " path " << path << " toneModeNum " << 1
                              << " levelNum 1 adjacentPortActive 0 genOpt 1 "
                              << std::fixed << std::setprecision(3) << freq * 1e-6 << "MHz for plot\n";
                    return;
                }
            } else {
                RF_PORT_DISCRIMINATOR disc = REDDRAGON::REDDRAGON_SUPPORT::GetRcvPortDiscriminator(freq,1/*harmonic*/);
                REDDRAGON::IFFilterCombo filterCombo = REDDRAGON::filterCombos[measSetup.filterComboIdx];
                temperatures = utlCalObj->Get(
                    (RFFactorTypeS)RFMUX::RFMUX_SCALAR_MEASURE_PATH_TEMPERATURE,
                    dlogPortNum, path, int(disc)+1, int(filterCombo.diplexer)+1, int(filterCombo.portFilter)+1, int(filterCombo.msbFilter)+1, int(HB_FILTER_BYPASS), int(HB_CONVERTER_400MHZ), freq);
                if (!temperatures) {
                    std::cout << "RFMUXVerifyScalar: Cannot retrieve Measure Cal Temperature data for: "
                              << " Port# " << dlogPortNum << " path " << path << " discriminator " << int(disc)+1
                              << " diplexer " << int(filterCombo.diplexer)+1 << " ifFilter " << int(filterCombo.portFilter)+1
                              << " msbFilter " << int(filterCombo.msbFilter)+1 << " digFilt " << int(HB_FILTER_BYPASS)
                              << " digConverter " <<  int(HB_CONVERTER_400MHZ) << " "
                              << std::fixed << std::setprecision(3) << freq * 1e-6 << "MHz for plot\n";
                    return;
                }
            }
            temp = temperatures[0];
        } else {
            temp = temperatures[1];
        }
        double deltaT((*plotTemps[plotIdx])[pinIdx] - temp);
        int lvlIdx(levelList->getLevelIdx(level));
        plotTables[plotIdx]->access(pinIdx, freqIdx, lvlIdx) = deltaT;
    }
}

// Plot temperatures to align with Linearity plots: X axis is Level
void TempPlots::plotLinearity()
{
    rdSrcTable->plotLinearityVsLevel(nullptr/*&limitLines*/, "Verify Scalar: Red Dragon Temperature Change Since Source Cal", "/tmp/VerifyScalarTempLinearityRdSrc_", false/*plotErr*/, "Change in Temperature [K]");
    rdMsrTable->plotLinearityVsLevel(nullptr/*&limitLines*/, "Verify Scalar: Red Dragon Temperature Change Since Measure Cal", "/tmp/VerifyScalarTempLinearityRdMsr_", false/*plotErr*/, "Change in Temperature [K]");
    peSrcTable->plotLinearityVsLevel(nullptr/*&limitLines*/, "Verify Scalar: Port Expansion Temperature Change Since Source Cal", "/tmp/VerifyScalarTempLinearityPmeSrc_", false/*plotErr*/, "Change in Temperature [K]");
    peMsrTable->plotLinearityVsLevel(nullptr/*&limitLines*/, "Verify Scalar: Port Expansion Temperature Change Since Measure Cal", "/tmp/VerifyScalarTempLinearityPmeMsr_", false/*plotErr*/, "Change in Temperature [K]");

}

//////////////////////////////////////////////////////////////////////////////

static const std::vector<double> svmSrcFreqs = { 10, 300, 600, 1000, 3000, 4200, 5500, 6000, 8500 };
static const std::vector<double> svmSrcLevels = { 6, 0, -10, -20, -40, -60, -80, -100 };

static const std::vector<double> svmMsrFreqs = { 10, 100, 300, 600, 1000, 2000, 3000, 6000, 8500 };
static const std::vector<double> svmMsrLevels = { 23, 10, 3, -12, -27, -42, -57 };


RFMUXVerifyScalar::RFMUXVerifyScalar()
{
    // Build map for looking up testIDs
    int idx(0);
    for (const TstIdCategoryInfo& ci : categoryInfo)
        keyMap.insert(pair<int, int>(ci.key, idx++));
}

void RFMUXVerifyScalar::InitParams()
{ // Used to initialize Task data
  // characterization parameters added here.
    RFMUX_TRACE("RFMUXVerifyScalar::InitParams", "ENTER");

    // characterization parameters added here.
    AddCharParameter("SelectedPerformanceMode", "0 = Both Modes (High SNR+High Linearity), Num=PerfMode(1=High SNR,2=High Linearity)", IntS(0));
    AddCharParameter("SelectedFilterCombo", "0 = All, 9 = 600-8500MHz (A), 10 = 1.2-8.5GHz (B), 13 = 4.8-8.5GHz (C), 17 = 10-600MHz (D)", IntS(0));
    AddCharParameter("FreqStart", "Frequency Start MHz, >= 10MHz", FloatS(10.0));
    AddCharParameter("FreqStop", "Frequency Stop  MHz, <= 8500MHz", FloatS(8500.0));
    AddCharParameter("FreqStep", "Frequency Step  MHz, StepFreq <= 0 --> Use FFF, otherwise sweep StartFreq to StopFreq", FloatS(0.0));
    AddCharParameter("LevelStart","Level Start dBm, <= +23dBm", FloatS(20.0));
    AddCharParameter("LevelStop", "Level Stop  dBm, >= -120dBm", FloatS(-60.0));
    AddCharParameter("LevelStep", "Level Step  dB,  >= 0.01", FloatS(10.0));
    
    AddCharParameter("RunScalarVrf", "TRUE = Run Scalar Source and Measure Verify.", BoolS(true));
    AddCharParameter("RunSourceSplitVrf", "TRUE = Run Source Split Verify.", BoolS(true));

    // Level Reference
    // For Sensor Reference Measurements to be 20dB above the noise floor -5dBm is right on the edge.
    // (Enable "MeasNoiseFloorSensor" to see.)
    // To avoid compression in reference measurements want the reference level to be as low as possible.
    // (Trying to avoid +2dBm max level at high frequency.) --> picked -3dBm reference, but wasn't repeatable.
    // There is an on-carrier spur in the measure ~80dB below the programmed level in Red Dragon + WDSP Measure
    // chain with FC13.  (Use an app to set Msr to a fixed level and sweep Src down from there.)
    // When the Source level is -50dBm, Measure sees -50dBm - 12dB ALB loss - 5dB round trip PortEXP loss
    // --> ~-67dBm while the spur is at LevelReference - 80dB.
    // LevelReference = -3dBm  --> -83dBm spur --> 16dB down --> +/-0.22dB interference(!)
    // LevelReference = -10dBm --> -90dBm spur --> 23dB down --> +/-0.04dB interference (which we can live with)
    // Note: If we run out of measure gain at -40dBm and the spur is 80dB down, we can get [+3.5, -6dB] errors
    // when trying to measure -120dBm --> major spec issue
    // --> Have to change to lower loss THRU to have a chance of making it to -120dBm
    LevelReference = -10.0;
    AddCharParameter("UsePowerSensor", "Normalize to LevelReference with(1)/without(0) power sensor correction, 2 = sweep sensor across levels", IntS(1));
    AddCharParameter("UseGPP", "True=Use GenPerPort RD src mode during loopback msr; false = genSplitMode", BoolS(false));
    AddCharParameter("DiffLevelsSplit", "True=Use different levels in Split Verify; false = sameLevels", BoolS(true));

    AddCharParameter("IncludeMaxSrcLevel", "Check = Add Source Max Level to Sweep", BoolS(true));
    AddCharParameter("IncludeMaxMsrLevel", "Check = Add Measure Max Level to Sweep", BoolS(true));

    AddCharParameter("PlotLevelFreq", "Check = Plot Measured Power vs Frequency", BoolS(false));
    AddCharParameter("PlotLevelError", "Check = Plot Power Error vs Frequency", BoolS(false));
    AddCharParameter("PlotLinearityError", "Check = Plot Power Error vs Level", BoolS(false));
    AddCharParameter("PlotTempDiff", "Check = Plot Temperature difference from Cal time (use with PlotLevelError or PlotLinearityError)", BoolS(false));

    AddCharParameter("MeasNoiseFloorSensor", "Check = Use Power Sensor to measure the Source Noise Floor (slow)", BoolS(false));
    AddCharParameter("MeasNoiseFloorMeasure", "Check = Terminate Input to measure the Measure Noise Floor", BoolS(false));
    AddCharParameter("MeasNoiseFloorSource", "Check = Use Measure to measure the Source Noise Floor", BoolS(false));
    AddCharParameter("MeasLevelErrors", "Check = Loop Source to Measure and Compute Errors (main loop)", BoolS(true));
    AddCharParameter("ForceReflectedPath", "Check = Use RF_REFLECTED instead of RF_SCALAR for MeasLevelErrors Measure setup", BoolS(false));
    AddCharParameter("DatalogCaptureSNR", "Check = Datalog Signal to Noise Ratio for MeasLevelErrors", BoolS(false));
    
    AddCharParameter("GetCalFactorCoverage", "Check = Collect CalFactor Coverage data", BoolS(false));
    
    AddCharParameter("SerialExecutionMode", "Check = Serial port src/msr mode", BoolS(true));
    
    RFMUX_TRACE("RFMUXCalScalarSource::InitParams", "EXIT");
}

void RFMUXVerifyScalar::TaskSetup()
{
    RFMUX_TRACE("RFMUXCalScalarSource::TaskSetup", "ENTER");

    // skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        RFMUX_TRACE("RFMUXCalScalarSource::TaskSetup", "EXIT");
        return;
    }

    // Populate Characterization Parameters from the UI
    GET_CHAR_PARAM_INT  (SelectedPerformanceMode, 0, 0, 2);
    GET_CHAR_PARAM_INT  (SelectedFilterCombo, 0, 0, 17);
    GET_CHAR_PARAM_FLOAT(FreqStart, 10, 10, 8500);
    GET_CHAR_PARAM_FLOAT(FreqStop, 8500, 10, 8500);
    GET_CHAR_PARAM_FLOAT(FreqStep, 0.0, 0.0,8490);
    GET_CHAR_PARAM_FLOAT(LevelStart, 20, minMsrLevel, maxMsrLevel);
    GET_CHAR_PARAM_FLOAT(LevelStop, -60, minMsrLevel, maxMsrLevel);
    GET_CHAR_PARAM_FLOAT(LevelStep, 10.0,  0.0, 40);
    GET_CHAR_PARAM_BOOL( RunScalarVrf, true);
    GET_CHAR_PARAM_BOOL( RunSourceSplitVrf, true);
    GET_CHAR_PARAM_INT  (UsePowerSensor, 1, 0, 2);
    GET_CHAR_PARAM_BOOL (PlotLevelFreq, false);
    GET_CHAR_PARAM_BOOL (PlotLevelError, false);
    GET_CHAR_PARAM_BOOL (PlotLinearityError, false);
    GET_CHAR_PARAM_BOOL (PlotTempDiff, false);
    GET_CHAR_PARAM_BOOL (GetCalFactorCoverage, false);
    GET_CHAR_PARAM_BOOL (SerialExecutionMode, true);
    GET_CHAR_PARAM_BOOL (DatalogCaptureSNR, false);
    GET_CHAR_PARAM_BOOL (IncludeMaxSrcLevel, true);
    GET_CHAR_PARAM_BOOL (UseGPP, false);
    GET_CHAR_PARAM_BOOL (DiffLevelsSplit, true);
    GET_CHAR_PARAM_BOOL (IncludeMaxMsrLevel, true);
    GET_CHAR_PARAM_BOOL (MeasNoiseFloorSensor, false);
    GET_CHAR_PARAM_BOOL (MeasNoiseFloorMeasure, false);
    GET_CHAR_PARAM_BOOL (MeasNoiseFloorSource, false);
    GET_CHAR_PARAM_BOOL (MeasLevelErrors, true);
    GET_CHAR_PARAM_BOOL (ForceReflectedPath, false);
    LimitScale = 1;
    
    RFMUX_TRACE("SystemDelays", "ENABLED");
    TIME.EnableSystemDelays();

    srcSnrLims.buildTable("ScaVrfSrcSNR", svmSrcLevels, svmSrcFreqs, (RFMUXBase*)this);
    msrNoiseLims.buildTable("ScaVrfMsrNoise", svmMsrLevels, svmMsrFreqs, (RFMUXBase*)this);
    
    RFMUX_TRACE("TaskPass", TaskPass);

    RFMUX_TRACE("RFMUXVerifyScalar::TaskSetup", "EXIT");
}

void RFMUXVerifyScalar::DCVTaskExecute() // Used to execute a Task
{
    RFMUX_TRACE("RFMUXVerifyScalar::DCVTaskExecute", "ENTER");

    // skip if setup failed unless Continue on Fail is true or in simulator mode
    if (TaskSetupPassed == false and ContinueOnCheckSetupFail == false and using_sim == false)
    {
        RFMUX_TRACE("RFMUXVerifyScalar::DCVTaskExecute", "EXIT");
        TaskPass = false;
        return;
    }

    pDatalogger->useRegistry(localRegistry);

    //-------------------
    // RD Init & Nominal RD Calfactors
    //-------------------
    IF_TESTER RF.Initialize(RF_INITIALIZE_FULL);
    IF_TESTER RFDIAG.UseNominalCalFactor(RF_NOMINAL_CAL_FACTOR_NONE);

    //---------------
    // Open Loadboard
    //---------------
    BoolS isSuccess(true);
    if (AutoCalLbStatus!=RF_AUTOCAL_OK)
    {
        RFMUX_TRACE_COUT << "OpenAutoCalLoadBoard" << endl;
        IF_TESTER isSuccess = RFFunctions::LoadboardOpen( true); // BoolS openLB: true=open, false=close
        RFMUX_TRACE_COUT << endl << "AutoCalLbStatus=" << AutoCalLbStatus << endl;
    }
    IF_TESTER if (!isSuccess)
        COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError, "Could not open Autocal Load Board", "");
    
    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);    
    if (RFDIAG.GetNumBricks() < 2)
    {
        SerialExecutionMode = true;
        cout << "Forcing SerialExecutionMode due to single RD brick config" << endl;
    }
    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);

    if (RunScalarVrf) {
        doScalarVerify();
    } else {
        std::cout << "Skipping Scalar Verify\n";
    }
        
    if (RunSourceSplitVrf) {
        doScalarSourceSplitVerify();
    } else { 
        std::cout << "Skipping Scalar Source Split Verify\n";
    }

    TaskIncomplete = false; // reset to false at the end of the task, when the task runs all the way through
    RFMUX_TRACE("TaskIncomplete", TaskIncomplete);
    RFMUX_TRACE("TaskPass", TaskPass);
    RFMUX_TRACE("CalPass", CalPass);

    RFMUX_TRACE("RFMUXVerifyScalar::DCVTaskExecute", "EXIT");
    return;
}


void RFMUXVerifyScalar::doSensorSweep(PinML pins, const DoubleList& freqList, FloatS3D& powerSensorReadings, Plottable::LevelList *levelList, RF_PERFORMANCE perf)
{
    RFMUX_TRACE("RFMUXVerifyScalar::doSensorSweep", "ENTER");
    IF_TESTER RF.ConnectAutoCalLoadBoard(pins, RF_AUTOCAL_POWER_SENSOR);
    TIME.Wait(ALBConnectDelay);

    StringS setupSensor("sensorSetup");
    if(UseGPP)
        RF.DefineSetup(setupSensor, pins, RF_SOURCE_CW, RF_GEN_PER_PORT);
    else
        RF.DefineSetup(setupSensor, pins, RF_SOURCE_CW, RF_GEN_SPLIT);
        
    RF.ResolveSetup(setupSensor);
    RF.SelectSetup(setupSensor);
    // Measure sensor/source noise floor
    RF.SetSource(pins, LevelReference, freqList[0], perf);
    int numPins(pins.GetNumPins());
    FloatM1D freqM1D(numPins, freqList[0]);
    FloatM1D levelM1D(numPins, (double)LevelReference);
    FloatM1D powerM1D(numPins);
    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    PinML rdPins;
    for (int pinIdx = 0; pinIdx < numPins; ++pinIdx)
        rdPins += RFMUXBase::MapPMEpinToRDrefPinXseries(pins[pinIdx]);
    RFGeneratorM1D gens(RFDIAG.GetGeneratorID(rdPins, RF_TONE_1));
    static StringS srcPow(":POW -119");

    LevelList shortLevelList;
    if (!levelList)
        shortLevelList.typedLevels.emplace_back(TypedLevel::Normal, (double)LevelReference);
    LevelList *llist (levelList ? levelList : &shortLevelList);

    int freqIdx(0);
    for (double freq : freqList) {
        int freqId(floor(freq*1e-6+0.5)); // 4 digit freq not shifted
        // Note: Sensor testIds are unique across frequencies, but not across level.
        // (Don't think the power sensor will be measured across level very often - too slow.)
        LinSnr linSnr(perf == RF_PERFORMANCE_HIGH_LINEARITY ? Lin : Snr);
        int catIdx(keyMap[KEY(Sens, linSnr, Error, 0)]);
        const TstIdCategoryInfo &errInfo(  categoryInfo[catIdx]);
        const TstIdCategoryInfo &noiseInfo(categoryInfo[catIdx+1]);
        int testId =      freqId + errInfo.startId * 10000;
        int noiseTestId = freqId + noiseInfo.startId * 10000;
        FloatM1D freqM1D(numPins, freq);

        for (TypedLevel tl : llist->typedLevels) {
            // Measure Source Power with Sensor
            double level(tl.level);
            RF.SetSource(pins, level, freq, perf);
            TIME.Wait(SourceDelay);
            FloatM1D levelM1D(numPins, level);
            RF.MeasureAutoCalLoadBoardPower(pins, levelM1D, freqM1D, powerM1D, FloatM1D(numPins, level));
            if (fabs(level - LevelReference) < 0.005)
                for (int pinIdx(0); pinIdx < numPins; ++pinIdx)
                    powerSensorReadings[pinIdx][freqIdx][perf] = powerM1D[SITE_1][pinIdx];

            std::stringstream commentStr;
            commentStr << std::setw(4) << freqId << "MHz " << std::fixed << std::setw(6) << std::setprecision(2) << level;
            FloatS1D simPow(numPins, level);
            RFMUXBase::Limit_struct lims(getSrcTolerance(freq, level, false /*PortEXP splitMode*/));
            
            for (int pinIdx(0); pinIdx < numPins; ++pinIdx)
                TaskPass &= pDatalogger->DLog(
                    testId,
                    pins[pinIdx],
                    powerM1D[SITE_1][pinIdx] - level,
                    lims.dlogTargetS,
                    lims.dlogLoLimS*LimitScale,
                    lims.dlogHiLimS*LimitScale,
                    DLOG_SCALE_NONE,
                    DLOG_UNIT_DB,
                    (errInfo.testName + commentStr.str()).c_str(),
                    2,
                    STDF_RATIO_LINEAR);

            // Sensor averages for a long time at lower levels --> slow
            if (MeasNoiseFloorSensor) {
                // Measure Sensor Noise Floor
                for (int genIdx(0); genIdx < numPins; ++genIdx)
                    RFDIAG.SendGeneratorCommand((UTL::RF_GENERATOR)gens[genIdx][SITE_1], srcPow);
                TIME.Wait(SourceDelay);
                // TODO:  Noise floor 20dB down is undesirable - really want more, but 12dB is REALLY BAD
                double lowLim(RF_PERFORMANCE_HIGH_LINEARITY == perf ? level -12 : level -20);
                RF.MeasureAutoCalLoadBoardPower(pins, levelM1D, freqM1D, powerM1D, simPow);
                for (int pinIdx(0); pinIdx < numPins; ++pinIdx)
                    TaskPass &= pDatalogger->DLog(
                        noiseTestId,
                        pins[pinIdx],
                        powerM1D[SITE_1][pinIdx],
                        level -40,
                        -120,
                        lowLim,
                        DLOG_SCALE_NONE,
                        DLOG_UNIT_DBM,
                        (noiseInfo.testName + commentStr.str()).c_str(),
                        2,
                        STDF_RATIO_LINEAR);
            }
        }
        ++freqIdx;
    }
    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
    
    RF.SetSource(pins, -119, 8.5e9, perf);
    RFMUX_TRACE("RFMUXVerifyScalar::doSensorSweep", "EXIT");
}


void RFMUXVerifyScalar::doSensorSweepSplit(PinML splitSrcPins, PinML pins, const DoubleList& freqList, FloatS3D& powerSensorReadings, Plottable::LevelList *levelList, RF_PERFORMANCE perf)
{
    RFMUX_TRACE("RFMUXVerifyScalar::doSensorSweepSplit", "ENTER");
    RFMUX_TRACE_COUT << "RF.ConnectAutoCalLoadBoard(" << pins << ", RF_AUTOCAL_POWER_SENSOR);" << endl;
    IF_TESTER RF.ConnectAutoCalLoadBoard(pins, RF_AUTOCAL_POWER_SENSOR);
    TIME.Wait(ALBConnectDelay);

    StringS setupSensor("sensorSetup");
  
    RFMUX_TRACE_COUT << "RF.DefineSetup(setupSensor, " << splitSrcPins << ", RF_SOURCE_CW, RF_PORTEXP_SPLIT);" << endl;
    if (UseGPP)    
        RF.DefineSetup(setupSensor, splitSrcPins, RF_SOURCE_CW, RF_PORTEXP_SPLIT);
    else
        RF.DefineSetup(setupSensor, splitSrcPins, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
    RF.ResolveSetup(setupSensor);
    RF.SelectSetup(setupSensor);
    // Measure sensor/source noise floor
    RF.SetSource(splitSrcPins, LevelReference, freqList[0], perf);                
    int numPins(pins.GetNumPins());
    int numSplitPins(splitSrcPins.GetNumPins());
    FloatM1D levelM1D(numPins, (double)LevelReference);
    FloatM1D powerM1D(numPins);
    static StringS srcPow(":POW -119");

    LevelList shortLevelList;
    if (!levelList)
        shortLevelList.typedLevels.emplace_back(TypedLevel::Normal, (double)LevelReference);
    LevelList *llist (levelList ? levelList : &shortLevelList);

    int freqIdx(0);
    for (double freq : freqList) {
        int freqId(floor(freq*1e-6+0.5)); // 4 digit freq not shifted
        // Note: Sensor testIds are unique across frequencies, but not across level.
        // (Don't think the power sensor will be measured across level very often - too slow.)
        LinSnr linSnr(perf == RF_PERFORMANCE_HIGH_LINEARITY ? Lin : Snr);
        int catIdx(keyMap[KEY(Sens, linSnr, SplitError, 0)]);
        const TstIdCategoryInfo &errInfo(  categoryInfo[catIdx]);
        const TstIdCategoryInfo &noiseInfo(categoryInfo[catIdx+1]);
        int testId =      freqId + errInfo.startId * 10000;
        int noiseTestId = freqId + noiseInfo.startId * 10000;
        FloatM1D freqM1D(numSplitPins, freq);
        RFMUX_TRACE_COUT << "freqM1D:" << freqM1D << endl;
        for (TypedLevel tl : llist->typedLevels) {
            // Measure Source Power with Sensor
            double level(tl.level);

            FloatM1D srcLvlM1D(numSplitPins, level);
            
            if(DiffLevelsSplit) // == Using Different Levels for Source
            {
                //Source on one port higher, and 2 ports lower than the test port level
                srcLvlM1D.SetValue(1,level+1.8);
                srcLvlM1D.SetValue(2,level+0.7);
                srcLvlM1D.SetValue(3,level+3);
            }

            RFMUX_TRACE_COUT << "SetSource : splitSrcPins:" << splitSrcPins << " level:" << srcLvlM1D << " freq:" << freqM1D << " perf:" << perf << endl;
            RF.SetSource(splitSrcPins, srcLvlM1D, freqM1D, perf);
            /////
            //SetMux Parameters
            RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
            RF_BRICK brickNum = RFDIAG.GetBrick( pins[0]);
            RF_MODULE muxModuleNum = RFDIAG.GetMuxModule( pins[0]);
            RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
        
            //Max out the DSAs on the other src ports to improve isolation.
            for(int pinItr = 0; pinItr<splitSrcPins.GetNumPins(); ++pinItr)
            {
                if (splitSrcPins[pinItr] == pins[0]) //Do not max out DSA on Port under test
                    continue;
                                        

                if (numPins == 2)
                {
                    if (splitSrcPins[pinItr] == pins[1]) //Do not max out DSA on Port under test
                        continue;  
                        
                }                         
                int rfport = GetChanFromPinM(splitSrcPins[pinItr]);
                RFDIAG.SetMuxOutputDSA( brickNum, muxModuleNum, rfport, 31.5);
                RFMUX_TRACE_COUT << " RFDIAG.SetMuxOutputDSA(" << brickNum << ", " << muxModuleNum << ", " << rfport << ", 31.5);" << endl;
            }

            TIME.Wait(SourceDelay);
            FloatM1D levelM1D(numPins, level);
            RF.MeasureAutoCalLoadBoardPower(pins, levelM1D, freqM1D, powerM1D, FloatM1D(numPins, level));
            RFMUX_TRACE_COUT << " RF.MeasureAutoCalLoadBoardPower(" << pins << ", powerM1D) = " << powerM1D << endl;

            if (fabs(level - LevelReference) < 0.005)
                for (int pinIdx(0); pinIdx < numPins; ++pinIdx)
                    powerSensorReadings[pinIdx][freqIdx][perf] = powerM1D[SITE_1][pinIdx];

            std::stringstream commentStr;
            commentStr << std::setw(4) << freqId << "MHz " << std::fixed << std::setw(6) << std::setprecision(2) << level;
            FloatS1D simPow(numPins, level);
            RFMUXBase::Limit_struct lims(getSrcTolerance(freq, level, true /*PortEXP splitMode*/));
            
            for (int pinIdx(0); pinIdx < numPins; ++pinIdx)
            {
                TaskPass &= pDatalogger->DLog(
                    testId,
                    pins[pinIdx],
                    powerM1D[SITE_1][pinIdx] - level,
                    lims.dlogTargetS,
                    lims.dlogLoLimS*LimitScale,
                    lims.dlogHiLimS*LimitScale,
                    DLOG_SCALE_NONE,
                    DLOG_UNIT_DB,
                    (errInfo.testName + commentStr.str()).c_str(),
                    2,
                    STDF_RATIO_LINEAR);
            }

        }
        ++freqIdx;
    }    
    RF.SetSource(splitSrcPins, -119, 8.5e9, perf);
    RFMUX_TRACE("RFMUXVerifyScalar::doSensorSweepSplit", "EXIT");
}


// Noise is dBfs normalized to 1Hz.
// Fundamental is dBfs.
// Add 10dB to either number to convert to dBm at the digitizer.
void RFMUXVerifyScalar::readNoise(PinML msrPins, const MeasSetup &ms, int fftbin, RF_PERFORMANCE perf, double freq, const FloatM1D& srcLevelM1D, const FloatM1D& msrLevelM1D, int numUTPs, FloatS1D& noise, FloatS1D& fundamental)
{
    int numPins(msrPins.GetNumPins());
    FloatM2D timeDomain;
    FloatM2D simTimeDomain(numPins, ms.samples);
    RF.ReadTimeDomain(msrPins, RF_DATA_RAW, timeDomain, simTimeDomain);
    int numSamples = timeDomain.GetSize(1);
    bool doDDC = ms.doDDC;
    if (doDDC) numSamples /= 2;
    // OverRange Check
    BoolM1D overrangeM1D;
    RF.ReadDigitizerOverrangeFlag(msrPins, overrangeM1D, UTL_VOID);
    if (overrangeM1D.AnyEqual(true)) {
        for (int pinIdx=0; pinIdx < numPins; ++pinIdx) {
            if (overrangeM1D[SITE_1][pinIdx])
                if (UTL_VOID == srcLevelM1D)
                    UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Digitizer Overrange", msrPins[pinIdx], NO_SITES,
                                    "Frequency", FloatS(freq),
                                    "Msr Level", msrLevelM1D[pinIdx],
                                    "Performance", StringS(perf == RF_PERFORMANCE_HIGH_LINEARITY ? "High Linearity" : "High SNR"),
                                    __FILE__, __LINE__);
                else
                    UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Digitizer Overrange", msrPins[pinIdx], NO_SITES,
                                    "Frequency", FloatS(freq),
                                    "Src Level", srcLevelM1D[pinIdx],
                                    "Msr Level", msrLevelM1D[pinIdx],
                                    "Performance", StringS(perf == RF_PERFORMANCE_HIGH_LINEARITY ? "High Linearity" : "High SNR"),
                                    __FILE__, __LINE__);
        }
    }

    double rbw = ms.converterRate/((double)ms.decimation*numSamples*numUTPs);
    double bwFudge = 10*log10(rbw);
    for (int pinIdx=0; pinIdx < numPins; ++pinIdx) {
        FloatS1D tDom(timeDomain[SITE_1][pinIdx]);
        FloatS1D cpfft(UTL_MATH::ComplexPowerFFT(tDom));
        FloatS1D logfft;
        static bool takeLog(false);
        if (takeLog)
            logfft = 10*MATH.Log(cpfft+1e-100);

        FloatS1D cpfftDespurred(cpfft);
        int numSamps(cpfft.GetSize());
        // non-trivial signals near DC in some captures
        double linNoise = (MATH.Sum(cpfft) - cpfft[0] - cpfft[1] - cpfft[numSamps-1]);
        if (fftbin >= 0 && fftbin <= numSamps-1) {
            if (fftbin > 1 && fftbin < numSamps-1) {
                linNoise -= cpfft[fftbin];
                linNoise /= (numSamps - 4);
            } else {
                linNoise /= (numSamps - 3);
            }
            cpfftDespurred[fftbin] = linNoise;
            double fund = 10*log10(cpfft[fftbin]);
            fundamental[pinIdx] = fund;
        } else {
            linNoise /= (numSamps - 3);
            fundamental[pinIdx] = 0.0;
        }
        double stddev(MATH.Sigma(cpfftDespurred));
        for (int iii(0); iii < numSamps; ++iii)
            if (cpfftDespurred[iii] > linNoise + 3*stddev) {
                cpfftDespurred[iii] = linNoise;
                RFMUX_TRACE_COUT << "DESPUR: " << std::fixed << std::setprecision(3) << std::setw(8) << freq*1e-6 << "MHz Src " << std::setprecision(2) << std::setw(6) << srcLevelM1D[SITE_1][pinIdx] << "dBm bin " << std::setw(3) << iii << " " << std::setw(7) << iii*rbw*1e-3 << "kHz\n";
            }
        FloatS1D cpfftDespurredLog;
        if (takeLog)
            cpfftDespurredLog = 10*MATH.Log(cpfftDespurred + 1e-100);
        linNoise = MATH.Sum(cpfftDespurred)/numSamps;
        double noise1Hz = 10*log10(linNoise + 1e-100) - bwFudge;
        noise[pinIdx] = noise1Hz;
    }
}

void RFMUXVerifyScalar::doMsrNoiseSweep(PinML pins, const DoubleList& freqList, Plottable::LevelList *levelList, RF_PERFORMANCE perf)
{
    if (ForceReflectedPath) {
        // SVM has no specs for Measure Noise when the Reflected coupler is forced
        UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Forcing Reflected Path not supported for Measure Noise sweeps",
                        pins, NO_SITES,
                        "ForceReflectedPath", ForceReflectedPath,
                        __FILE__, __LINE__);
        return;
    }

    IF_TESTER RF.ConnectAutoCalLoadBoard(pins, RF_AUTOCAL_50OHM);
    TIME.Wait(ALBConnectDelay);

    StringS setupMsrNoise("MsrNoiseSetup");
    RF.DefineSetup("MsrNoiseSetup", pins, RF_MEASURE);
    RF.ResolveSetup(setupMsrNoise);
    RF.SelectSetup(setupMsrNoise);

    int numUTPs(1);
    LinSnr linSnr(perf == RF_PERFORMANCE_HIGH_LINEARITY ? Lin : Snr);

    // Measure receiver noise floor
    int numPins(pins.GetNumPins());

    LevelList shortLevelList;
    if (!levelList)
        shortLevelList.typedLevels.emplace_back(TypedLevel::Normal, (double)LevelReference);
    LevelList *llist (levelList ? levelList : &shortLevelList);

    for (const MeasSetup& ms : measSetups) {

        if (SelectedFilterCombo != 0 && SelectedFilterCombo != ms.filterComboIdx+1)
            continue;

        int freqIdx(0);
        for (double freq : freqList) {

            if (ms.freqStart > freq || ms.freqStop < freq)
                continue;

            int freqId(floor(freq*1e-6+0.5)); // 4 digit freq not shifted
            FloatM1D freqM1D(numPins, freq);

            RF.SetDigitizer(pins, ms.converterRate, ms.decimation, ms.samples, ms.msbFilterFreq, RF_HIGH_PRECISION, numUTPs, RF_AVERAGE_UTP, 1u/*loops*/, ms.doDDC ? ms.loOffset : 0.0, RF_IF_FREQUENCY, ms.basebandFreq, false, false);

            int catIdx(keyMap[KEY(Msr, linSnr, Noise, ms.filterComboIdx+1)]);
            const TstIdCategoryInfo &noiseInfo(categoryInfo[catIdx]);
            int noiseTestId = freqId + noiseInfo.startId * 10000;

            for (TypedLevel tl : llist->typedLevels) {
                // Measure Measure Noise Floor
                double level(tl.level);
                FloatM1D levelM1D(numPins, level);

                RF.SetMeasureUser(pins, RF_SCALAR, level, freq, ms.loOffset, ms.ifFilterType, ms.ifFilterFreq, ms.diplexerFreq, perf);

                RF.Prepare();

                TIME.Wait(0.005);
                RF.StartMeasure(pins);

                RFRcvPathM1D msrPaths;
                if (ExpandedDatalog)
                    msrPaths = RFDIAG.GetMeasurePath(pins);

                FloatS1D noise(numPins);
                FloatS1D fundamental(numPins);
                readNoise(pins, ms, -1/*ignore fftbin*/, perf, freq, UTL_VOID, levelM1D, numUTPs, noise, fundamental);
            
                for (int pinIdx=0; pinIdx < numPins; ++pinIdx) {
                    double noisedBm1Hz = noise[pinIdx] + 10;   // noise at digitizer in dBm/Hz

                    FloatM calfRF(0), calfIF(0);
                    RF.ReadCalFactorsRF(pins[pinIdx], calfRF);
                    RF.ReadCalFactorsIF(pins[pinIdx], ms.loOffset, calfIF);
                    // rxCalFact is -gain
                    double rxCalFact = calfIF[SITE_1] + calfRF[SITE_1];
                    double inputNoisedBm1Hz = noisedBm1Hz + rxCalFact;    // Input Referred Noise dBm/Hz

                    std::stringstream commentStr;
                    commentStr << std::setw(4) << freqId << "MHz " << std::fixed << std::setw(6) << std::setprecision(2) << level << " dBm";
                    if (ExpandedDatalog)
                        commentStr << " MsrPath " << (int)msrPaths[SITE_1][pinIdx];
//                                   << " Noise1HzAtDig " << std::setw(6) << std::setprecision(2) << noisedBm1Hz;
                    RFMUXBase::Limit_struct lims(msrNoiseLims.getLimits(level, freq));
                    lims.dlogTargetS = (lims.dlogLoLimS + lims.dlogHiLimS)/2;
                    TaskPass &= pDatalogger->DLog(
                        noiseTestId,
                        pins[pinIdx],
                        inputNoisedBm1Hz,
                        lims.dlogTargetS,
                        lims.dlogLoLimS,
                        lims.dlogHiLimS,
                        DLOG_SCALE_NONE,
                        DLOG_UNIT_DBM,
                        (noiseInfo.testName + commentStr.str()).c_str(),
                        2,
                        STDF_RATIO_LINEAR);
                } // for pinIdx
            } // for TypedLevel
        ++freqIdx;
        } // freq
    } // for MeasSetup
    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
}



void RFMUXVerifyScalar::doSrcNoiseSweep(PinML srcPins, PinML msrPins, const DoubleList& freqList, Plottable::LevelList *levelList, RF_PERFORMANCE perf)
{
    IF_TESTER RF.ConnectAutoCalLoadBoard(srcPins, msrPins, RF_AUTOCAL_THRU);
    TIME.Wait(ALBConnectDelay);

    RF.DefineSetup("mysetup", srcPins, RF_SOURCE_CW);
    RF.DefineSetup("mysetup", msrPins, RF_MEASURE);
    RF.ResolveSetup("mysetup");
    RF.SelectSetup("mysetup");

    // Measure Source noise floor
    int numPins(srcPins.GetNumPins());
    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);

    LevelList shortLevelList;
    if (!levelList)
        shortLevelList.typedLevels.emplace_back(TypedLevel::Normal, (double)LevelReference);
    LevelList *llist (levelList ? levelList : &shortLevelList);

    // Allow for source and measure tolerances in High SNR mode
    double headroom(RF_PERFORMANCE_HIGH_LINEARITY == perf ? 0 : 2);

    LinSnr linSnr(perf == RF_PERFORMANCE_HIGH_LINEARITY ? Lin : Snr);
    int currMeasSetup(0);
    int measSetupIdx(-1);
    for (const MeasSetup& ms : measSetups) {
        ++measSetupIdx;
        if (SelectedFilterCombo != 0 && SelectedFilterCombo != ms.filterComboIdx+1)
            continue;
        int freqIdx(0);
        for (double freq : freqList) {
            int freqId(floor(freq*1e-6+0.5)); // 4 digit freq not shifted
            FloatM1D freqM1D(numPins, freq);

            // TODO: Replace with driver calls for maxLevel
            // Values from "RedDragon RDEXP - Specification-Rev0.00.docx"
            double maxSrcLevelForFreq(freq >= 6e9 ? 2 : freq < 4e9 ? 6 : 5);

            if (ms.freqStart > freq || ms.freqStop < freq)
                continue;

            currMeasSetup = measSetupIdx;

            int numUTPs(1);

            RF.SetDigitizer(msrPins, ms.converterRate, ms.decimation, ms.samples, ms.msbFilterFreq, RF_HIGH_PRECISION, numUTPs, RF_AVERAGE_UTP, 1u/*loops*/, ms.doDDC ? ms.loOffset : 0.0, RF_IF_FREQUENCY, ms.basebandFreq, false, false);
            FloatS1D lbGain(GetAutoCalLbS12Mag(srcPins, msrPins, RF_AUTOCAL_THRU, freqM1D)[SITE_1]);

            int catIdx(keyMap[KEY(Loop, linSnr, SrcSnr, 0)]);
            const TstIdCategoryInfo &snrInfo(categoryInfo[catIdx]);
            int testId = freqId + snrInfo.startId * 10000;
            long fftbin = RFS::MATH::Bin(ms.samples, ms.converterRate/ms.decimation, ms.doDDC ? ms.basebandFreq : ms.loOffset, 0.0);

            bool firstTime(true);
            for (TypedLevel tl : llist->typedLevels) {
                // Measure Source Noise Floor (or at least as close as we can given Measure noise floor)
                double srcLevel(tl.level);
                if (srcLevel > maxSrcLevelForFreq)
                    continue;
                FloatM1D srcLevelM1D(numPins, srcLevel);
                FloatM1D msrLevelM1D(numPins);

                // Set source first - level is going down - unless it's the 1st time through after another loop
                if (!firstTime)
                    RF.SetSource(srcPins, srcLevelM1D, freqM1D, perf);

                for (int pinIdx = 0; pinIdx < numPins; ++pinIdx) {
                    double tmp = srcLevelM1D[SITE_1][pinIdx] + lbGain[pinIdx] + headroom;
                    msrLevelM1D[SITE_1][pinIdx] = tmp;
                }
                RF.SetMeasureUser(msrPins, RF_SCALAR, msrLevelM1D, freqM1D, FloatM1D(numPins, ms.loOffset), RFFilterTypeS(ms.ifFilterType), FloatM1D(numPins, ms.ifFilterFreq), FloatM1D(numPins, ms.diplexerFreq), perf);

                if (firstTime) {
                    RF.SetSource(srcPins, srcLevelM1D, freqM1D, perf);
                    firstTime = false;
                }
                RF.Prepare();

                TIME.Wait(0.005);
                RF.StartMeasure(msrPins);

                RFRcvPathM1D msrPaths(RFDIAG.GetMeasurePath(msrPins));
                RFSrcPathM1D srcPaths(RFDIAG.GetSourcePath(srcPins));

                FloatS1D noise(numPins);        // dBfs in 1Hz BW
                FloatS1D fundamental(numPins);  // dBfs
                readNoise(msrPins, ms, fftbin, perf, freq, UTL_VOID, srcLevelM1D, numUTPs, noise, fundamental);

                for (int pinIdx=0; pinIdx < numPins; ++pinIdx) {
                    double noisedBm1Hz = noise[pinIdx] + 10;    // dBm/Hz at digitizer
                    double SNR = fundamental[pinIdx] - noise[pinIdx];

                    std::stringstream commentStr;
                    commentStr << std::setw(4) << freqId << "MHz Src " << std::fixed << std::setw(7) << std::setprecision(2) << srcLevelM1D[SITE_1][pinIdx] << " dBm";
                    if (ExpandedDatalog)
                        commentStr << " SrcPath " << (int)srcPaths[SITE_1][pinIdx] << " MsrPath " << (int)msrPaths[SITE_1][pinIdx] << " Noise1HzAtDig " << std::setw(6) << std::setprecision(2) << noisedBm1Hz << "\n";
                    RFMUXBase::Limit_struct lims(srcSnrLims.getLimits(srcLevelM1D[SITE_1][pinIdx], freq));
                    lims.dlogTargetS = (lims.dlogLoLimS + lims.dlogHiLimS)/2;
                    TaskPass &= pDatalogger->DLog(
                        testId,
                        srcPins[pinIdx],
                        SNR,
                        lims.dlogTargetS,
                        lims.dlogLoLimS,
                        lims.dlogHiLimS,
                        DLOG_SCALE_NONE,
                        DLOG_UNIT_DB,
                        (snrInfo.testName + commentStr.str()).c_str(),
                        2,
                        STDF_RATIO_LINEAR);
                } // for pinIdx
            } // for TypedLevel
            ++freqIdx;
        } // freq
    } // for MeasSetup
    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);

    // Prevent Measure from being glitched by transition to the top of the next set of measurements
    const MeasSetup& ms(measSetups[currMeasSetup]);
    RF.SetMeasureUser(msrPins, RF_SCALAR, maxMsrLevel, freqList[freqList.size()-1], ms.loOffset, ms.ifFilterType, ms.ifFilterFreq, ms.diplexerFreq, perf);

    // Shut off the source
    RF.SetSource(srcPins, FloatM1D(numPins, -120), FloatM1D(numPins, freqList[freqList.size()-1]), perf);
}


void RFMUXVerifyScalar::buildFreqList(DoubleList &freqList, const TestFreqPortStructure &calStruct)
{
    // Build frequency list based on char params
    const double fstart = FreqStart * ONE_MHZ;
    const double fstop  = FreqStop  * ONE_MHZ;

    if (ForceReflectedPath && fstop < 300e6) {
        UTL_ReportError(UTL_ERR_GENERIC_WARNING,
                        "Forcing Reflected Path when highest frequency < 300MHz (directional couplers not specified < 300MHz)",
                        UTL_VOID, NO_SITES,
                        "ForceReflectedPath", ForceReflectedPath,
                        "FreqStop [MHz]", FreqStop,
                        __FILE__, __LINE__);
        return;
    }

    if (FreqStep > 0 || fstop == fstart)
    {
        const double fstep = fstop == fstart ? 1.0 : (double)FreqStep * ONE_MHZ;
        for (double freq = fstart; freq <= fstop; freq += fstep)
            freqList.push_back(freq);
        // Make sure sweep ends on lastFreq
        double lastFreq = *freqList.rbegin();
        if (lastFreq < fstop)
        {
            if (lastFreq > fstop - fstep/2)
                // Avoid situation where 0.33 + 0.33 + 0.33 = 0.99 and lastFreq is 1.0
                *freqList.rbegin() = fstop;
            else
                // Sweep 200MHz to 8.5GHz in 200MHz steps - and include 8.5GHz
                freqList.push_back(fstop);
        }
    }
    else
    {
        int numFreqs = calStruct.FrequencyList.GetSize();
        for (int freqIndex = 0; freqIndex < numFreqs; freqIndex++)
        {
            double freq = calStruct.FrequencyList[freqIndex][SITE_1];
            if (freq >= fstart && freq <= fstop)
                freqList.push_back(freq);
        }
    }
}


// levelList may have "extra" levels which can change as a function of frequency;
// regularLevelList only has levels which are constant across frequency.
void RFMUXVerifyScalar::buildLevelList(Plottable::LevelList &levelList, int& numResults)
{
    // Edict: Always normalize at the same levels to improve debuggability
    double normalizeLevels[] = { -10.0, -40.0 };
    const int numNormalizeLevels(sizeof(normalizeLevels)/sizeof(normalizeLevels[0]));

    normalizeLevels[0] = LevelReference;

    // Build Level list based on char params

    // If max level is specified, any measure level greater than it will be normalized to it
    // --> it needs the LevelNormalize flag set.  MaxLevel moves so conditionally treat it
    // as a normalization level after the actual MeasureLevel is known.
    if (IncludeMaxSrcLevel)
        levelList.typedLevels.emplace_back(TypedLevel::SrcMaxLevel, 10.0/*arbitrary default for sorting*/);

    double lStart = LevelStart;
    double lStop = LevelStop;
    if (lStop > lStart)
        lStop = lStart; // guarantee at least one level in list

    // Insert other special Levels
    // e.g. top and bottom of gain ranges
    // They will get sorted

    if (IncludeMaxMsrLevel && maxMsrLevel > lStart)
        // So long as MaxMsrLevel is not frequency dependent its type can be normal
        levelList.typedLevels.emplace_back(TypedLevel::Normal, maxMsrLevel);

    if (LevelStep > 0)
    {
        const double lStep = LevelStep;
        for (double level = lStart; level >= lStop; level -= lStep)
            levelList.typedLevels.emplace_back(TypedLevel::Normal, level);
        // Make sure sweep ends on lastLevel
        double lastLevel = levelList.typedLevels.rbegin()->level;
        if (lastLevel < lStop)
        {
            if (lastLevel > lStop - lStep/2)
                levelList.typedLevels.rbegin()->level = lStop;
            else
                levelList.typedLevels.emplace_back(TypedLevel::Normal, lStop);
        }
        // Need to normalize at the last Source level - unless we are going to be inserting a normalization level after it
        if (lastLevel <= normalizeLevels[0])
            levelList.typedLevels.rbegin()->levelType |= TypedLevel::LevelNormalize;
    }

    sort(levelList.typedLevels.begin(), levelList.typedLevels.end(),[](const TypedLevel& a, const TypedLevel& b){return a.level > b.level;});

    int results = levelList.typedLevels.size();

    TypedLevels::iterator itBegin(levelList.typedLevels.begin());
    TypedLevels::iterator it(itBegin);
    TypedLevels::iterator itEnd(levelList.typedLevels.end());
    for (int lll = 0; lll < numNormalizeLevels; ++lll) {
        double normLevel(normalizeLevels[lll]);
        // The "<" here prevents inserting normalization at the top level; need it at bottom
        // Make sure reference level always inserted in list, and -50 if working with low levels
        if (normLevel >= lStop || lll == 0) {
            double val = it->level; // Expect there is always at least one entry already
            // levelList is sorted high to low --> std::find() won't work
            for ( ; it != itEnd && val > normLevel; ++it)
                val = it->level;
            if (it != itBegin && val <= normLevel)
                --it;   // undo last ++it in loop so it matches val (unless exited on itEnd)
            if (val == normLevel) {
                // Already in list.  Mark as normalization level too.
                it->levelType |= TypedLevel::LevelNormalize;
            } else {
                it = levelList.typedLevels.insert(it, TypedLevel(TypedLevel::LevelNormalize, normalizeLevels[lll]));
                itBegin = levelList.typedLevels.begin();
                itEnd = levelList.typedLevels.end();
                ++results;
                continue;
            }
            ++it;
        }
    }

    if (IncludeMaxSrcLevel) {
        // Update maxLevelIdx after sorting and insertions
        for (int lll = 0; lll < results; ++lll)
            if (levelList.typedLevels[lll].levelType & TypedLevel::SrcMaxLevel) {
                levelList.maxLevelIdx = lll;
                break;
            }
    }

    numResults = results*2-1;
}

struct SegmentPoint {
    double srcLevel;
    double msrLevel;
    double error;
    double normError;
    SegmentPoint() { }
    SegmentPoint(double sl, double ml, double err, double normErr) : srcLevel(sl), msrLevel(ml), error(err), normError(normErr) { }
};
typedef std::vector<SegmentPoint> SegmentPoints;
typedef std::vector<SegmentPoints> PinSegmentPoints;
static void dump(const SegmentPoints& points)
{
    for (const SegmentPoint& pt : points)
        std::cout << "    " << std::fixed << std::setw(7) << std::setprecision(2) << pt.srcLevel
                  << " " << std::setw(7) << std::setprecision(2) << pt.msrLevel
                  << " " << std::setw(7) << std::setprecision(2) << pt.error
                  << " " << std::setw(7) << std::setprecision(2) << pt.normError << "\n";
}


struct Segment {
    bool normalizeToTop;
    bool isReference;
    SegmentPoints points;
    void dump() const {
        std::cout << "     SrcLvl  MsrLvl   Error NormErr    normalizeToTop = " << normalizeToTop
                  << (isReference ? "  isReference\n" : "\n");
        ::dump(points);
    }
    void computeNormErrors(double delta) {
        for (SegmentPoint& pt : points)
            pt.normError = pt.error - delta;
    }
};
typedef std::vector<Segment> Segments;
static void dump(const Segments &segs) {
    for (const Segment& seg : segs)
        seg.dump();
}



void RFMUXVerifyScalar::normalizeAcrossSegs(Segments &segs, double normError)
{
     int numSegs(segs.size());
     // Walk down to find reference
     int segIdx(0);
     for ( ; segIdx < numSegs && !segs[segIdx].isReference; ++segIdx) { }
 
     if (segIdx == numSegs)
        COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError, "RFMUXVerifyScalar::normalizeAcrossSegs():  Reference level not marked", "");
 
     int referenceSegIdx(segIdx);
 
     int idx;
     if (segs[segIdx].normalizeToTop)
         idx = 0;
     else
         idx = segs[segIdx].points.size()-1;
     // sensorDelta is subtracted out --> normError will replace reference level error
     double sensorDelta = segs[segIdx].points[idx].error - normError;
 
     if (RfmuxTrace)
          std::cout << "normError = " << std::fixed << std::setprecision(2) << std::setw(6) << normError << "  SensorDelta " << std::setw(5) << std::setprecision(2) << sensorDelta << "\n";
 
     // Reference Level
     segs[segIdx].computeNormErrors(sensorDelta);
 
     // Walk up segments and normalize
     for ( ; segIdx > 0; --segIdx) {
         int numPoints(segs[segIdx-1].points.size());
         double delta = segs[segIdx-1].points[numPoints-1].error - segs[segIdx].points[0].normError;
         segs[segIdx-1].computeNormErrors(delta);
     }
 
     segIdx = referenceSegIdx;
 
     // Walk down segments
     for ( ; segIdx+1 < numSegs; ++segIdx) {
         int numPoints(segs[segIdx].points.size());
         double delta = segs[segIdx+1].points[0].error - segs[segIdx].points[numPoints-1].normError;
         segs[segIdx+1].computeNormErrors(delta);
     }
}

 void consolidateSegments(const Segments& segs, SegmentPoints& linearized)
 {
     int numSegs(segs.size());
     for (const Segment& seg : segs) {
         int numPoints(seg.points.size());
         int start(!seg.normalizeToTop || seg.isReference ? 0 : 1);
         int stop(  seg.normalizeToTop || seg.isReference ? numPoints : numPoints-1);
         for (int pointIdx(start); pointIdx < stop; ++pointIdx)
             linearized.emplace_back(seg.points[pointIdx]);
     }
 }


 // Normalize Source and Measure sweeps to Src = Msr = -20dBm
 // (Red Dragon Verify Scalar Measure normalizes to max power which is much simpler but because of compression
 //  at max power the lower levels are all biased away from 0.  Trying to avoid that here by normalizing
 //  to a level which is not in (significant) compression at any frequency.)
 // Whatever error there is at -20dBm gets carried through rather than zeroed
 // If we make power sensor measurements they will be at -20dBm.
void RFMUXVerifyScalar::extractNormalized(double freq, int freqIdx, ResultsT &results, PinSegmentPoints& linearizedSrc, PinSegmentPoints& linearizedMsr, const FloatS3D& powerSensorReadings, RF_PERFORMANCE perf, double levelReference)
{
    int numResults(results.measPow.GetSize(1));
    int numPins(results.measPow.GetSize(2));

    for (int pinIdx(0); pinIdx < numPins; ++pinIdx) {

        int normIdx(0);

        // Search down results for reference level set for both instruments
        for ( ; normIdx < numResults; ++normIdx) {
            if (results.levelType[normIdx] & Plottable::TypedLevel::LevelNormalize
                && results.msrLevel[normIdx] == levelReference)
                break;
        }
        if (normIdx >= numResults)
            normIdx = numResults-1;
        int refLevelIdx(normIdx);
        //        std::cout << "Ref level idx " << std::setw(2) << normIdx << " (" << std::setprecision(2) << results.srcLevel[normIdx] << "dBm)\n";

        // Cases to handle:
        // Msr-Src-Msr sweeps:  Measure starts > max src level
        // Src-Msr sweeps:      Measure starts == max src level
        // Src point:           Reference level is only level
        // Src-Msr sweeps:      Source/Measure sweeps starting at ref level
        // Src-Msr sweeps:      Source/Measure sweeps starting below ref level
        // Each subsweep goes into a Segment

        Segments srcSegs;
        Segments msrSegs;
        Segment seg;
        // Normalize toward refLevelIdx
        seg.normalizeToTop = false;
        seg.isReference = false;
        // May end up with a segment of just one point: the reference level.
        bool isSrcSweep(results.srcSweep[0]);
        for (int rsltIdx(0); rsltIdx <= refLevelIdx; ++rsltIdx) {
            seg.points.emplace_back(results.srcLevel[rsltIdx],
                                    results.msrLevel[rsltIdx],
                                    results.measPow[pinIdx][rsltIdx] - results.srcLevel[rsltIdx],
                                    0.0);
            if (results.levelType[rsltIdx] & TypedLevel::LevelNormalize) {
                if (rsltIdx == refLevelIdx)
                    seg.isReference = true;
                if (isSrcSweep)
                    srcSegs.push_back(seg);
                else
                    msrSegs.push_back(seg);
                isSrcSweep = !isSrcSweep;
                seg.points.clear();
                if (rsltIdx != refLevelIdx)
                    seg.points.emplace_back(results.srcLevel[rsltIdx],
                                            results.msrLevel[rsltIdx],
                                            results.measPow[pinIdx][rsltIdx] - results.srcLevel[rsltIdx],
                                            0.0);
            }
        }

        isSrcSweep = true;
        seg.normalizeToTop = true;
        seg.isReference = true;
        for (int rsltIdx(refLevelIdx); rsltIdx < numResults; ++rsltIdx) {
            seg.points.emplace_back(results.srcLevel[rsltIdx],
                                    results.msrLevel[rsltIdx],
                                    results.measPow[pinIdx][rsltIdx] - results.srcLevel[rsltIdx],
                                    0.0);
            if (rsltIdx != refLevelIdx || rsltIdx+1 == numResults) {
                if (results.levelType[rsltIdx] & TypedLevel::LevelNormalize) {
                    if (isSrcSweep)
                        srcSegs.push_back(seg);
                    else
                        msrSegs.push_back(seg);
                    isSrcSweep = !isSrcSweep;
                    seg.points.clear();
                    seg.isReference = false;
                }
                if (rsltIdx+1 != numResults && results.levelType[rsltIdx] & TypedLevel::LevelNormalize)
                    seg.points.emplace_back(results.srcLevel[rsltIdx],
                                            results.msrLevel[rsltIdx],
                                            results.measPow[pinIdx][rsltIdx] - results.srcLevel[rsltIdx],
                                            0.0);
            }
        }

        // Normalize segments to power sensor (or assume source is perfect)
        double sensorMeas(results.srcLevel[refLevelIdx]);
        if (UsePowerSensor)
            sensorMeas = powerSensorReadings[pinIdx][freqIdx][perf];
        double sensorErr = sensorMeas - results.srcLevel[refLevelIdx];
        normalizeAcrossSegs(srcSegs, sensorErr);
        // Loopback Err = SrcErr + MsrErr
        // SrcErr = powerSensor - programmed level
        // Loopback Err = loopbackPow - programmed level
        // MsrErr = loopbackPow - powerSensor
        double msrErr = results.measPow[pinIdx][refLevelIdx] - sensorMeas;
        normalizeAcrossSegs(msrSegs, msrErr);

        if (RFMUXBase::RfmuxTrace) {
            std::cout << "Dump Source Sweep Segments - After Norm Across Segs\n";
            dump(srcSegs);
            std::cout << "Dump Measure Sweep Segments - After Norm Across Segs\n";
            dump(msrSegs);
        }

        consolidateSegments(srcSegs, linearizedSrc[pinIdx]);
        consolidateSegments(msrSegs, linearizedMsr[pinIdx]);
    } // for (pins)
}


void RFMUXVerifyScalar::doScalarSourceSplitVerify()
{
    RFMUX_TRACE("RFMUXVerifyScalar::doScalarSourceSplitVerify", "ENTER");
    pDatalogger->DLogTestTitle("RFMUXVerifyScalarSourceSplit");
    
    if(DiffLevelsSplit) { // Using Different Levels for Source
        std::cout << "Using different levels for each port in split source\n";
    }


    //-----------------
    // GET PORT LIST
    //-----------------
    RFMUX::RFMUX_CAL_OBJECT *pRFMUXCalObj = (RFMUX::RFMUX_CAL_OBJECT *)RFDIAG.GetCalObject(RF_SYSTEM_RFMUX);

    RFMUXCoverage *cfCoverage(nullptr);
    // Build table of cal factors in cal object which need coverage
    if (GetCalFactorCoverage)
        cfCoverage = new RFMUXCoverage(pRFMUXCalObj);

    std::vector<RF_PERFORMANCE> perfList;
    if (SelectedPerformanceMode != 1)
        perfList.push_back(RF_PERFORMANCE_HIGH_LINEARITY);
    if (SelectedPerformanceMode != 2)
        perfList.push_back(RF_PERFORMANCE_HIGH_SNR);
        
    if (SerialExecutionMode)
        pRFMUXCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  
    else
        pRFMUXCalObj->LoadEngineeringCalMode(RF_ENG_CAL_PARALLEL);
         

    RFCalPortFreqList *pCalList = pRFMUXCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU_10DB, FREQUENCIES_ONLY, &(RFMUXFunctions::MapFFFRemoveNonRFMUXPorts));
    UnsignedS numPinSets = pCalList->size();
    if (numPinSets < 1)
        std::cout << "VerifyScalar Cal Port List Has No Ports" << std::endl;

    bool warnedOnce(false);

    //-----------------
    // LOOP PORTLIST
    //-----------------

    for (RFCalPortFreqList::iterator calListIter = pCalList->begin();
         calListIter != pCalList->end();
         ++calListIter)
    {
        const TestFreqPortStructure &calStruct(*calListIter);

        PinML srcPins;
        PinML msrPins;
        {
            PinML srcPins_ = calStruct.Ports;
            PinML msrPins_ = calStruct.PairedPort;
            IntS  numPins = srcPins_.GetNumPins();

            for (int pinIdx = 0; pinIdx < numPins; ++pinIdx) {
                PinM srcPin = srcPins_[pinIdx];
                IntS Port1NumI = IntS(GetChanFromPinM(srcPin));
                if (!RFMUXBase::isPortSelected(Port1NumI))
                {
                    std::cout << "Source port " << Port1NumI << " not selected, skipping." << std::endl;
                    continue;
                }
                srcPins += srcPin;
                if (SerialExecutionMode)
                    msrPins += msrPins_[pinIdx];
                else
                {
                    IntS msrPort = Port1NumI + 1;
                    if ((Port1NumI % 2)==0)                        
                        msrPort = Port1NumI - 1;
                    PinM msrPin = GetGabPin(msrPort);
                    msrPins += msrPin;
                }                 
            }
        }
        int numPins = srcPins.GetNumPins();
        if (!numPins)
            continue;
            
        //Assumes srcPins is Serial, create A pinlist with all Split ports
        StringS pinName("Slot230_RF_");
        IntS port = IntS(GetChanFromPinM(srcPins[0]));
        port = ((port-1) % 8) + 33;
        PinM pin1(pinName + port.GetText());
        PinM pin2(pinName + (port + 8).GetText());
        PinM pin3(pinName + (port + 16).GetText());
        PinM pin4(pinName + (port + 24).GetText());
        
        PinML splitSrcPins = srcPins[0] + pin1 + pin2 + pin3 + pin4; //Since we do not allow duplicates, splitSrcPins[0] will always be srcPins[0]
        
        if (numPins == 2)
        {
            port = IntS(GetChanFromPinM(srcPins[1]));
            port = ((port-1) % 8) + 33;
            PinM pin1(pinName + port.GetText());
            PinM pin2(pinName + (port + 8).GetText());
            PinM pin3(pinName + (port + 16).GetText());
            PinM pin4(pinName + (port + 24).GetText());        
            splitSrcPins += srcPins[1] + pin1 + pin2 + pin3 + pin4; //Since we do not allow duplicates, splitSrcPins[0] will always be srcPins[0]
        }
        int numSplitPins = splitSrcPins.GetNumPins();

        char buff[26];
        time_t now = time(NULL);    // current time (in seconds)
        strftime(buff, 26, "Time: %Y-%m-%d %H:%M:%S", localtime(&now));
        pDatalogger->DLogTestMessage( 0, buff );
        
        std::cout << "Verifying Source: ";
        std::cout << srcPins;
        std::cout << " In split mode with ports: ";
        for (int iii(1); iii < numSplitPins; ++iii)
        {
            std::cout << GetChanFromPinM(splitSrcPins[iii]) << ", " ;
        }
        std::cout << " to Measure: ";
        std::cout << GetChanFromPinM(msrPins[0]);
        for (int iii(1); iii < numPins; ++iii)
            std::cout << ", " << GetChanFromPinM(msrPins[iii]);
        std::cout << "\n";

        LevelList levelList;
        int numResults;
        buildLevelList(levelList, numResults);

        DoubleList freqList;
        buildFreqList(freqList, calStruct);
        int numFreqs(freqList.size());
        if (!numFreqs)
            COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError, "RFMUXVerifyScalarSplit:  No frequencies selected", "(Try separating start and stop frequencies more)");

        FloatS3D powerSensorReadings(numPins, numFreqs, 2/*perf*/);

        for (RF_PERFORMANCE perf : perfList)
        {
            if (UsePowerSensor == 1)
            {
                    doSensorSweepSplit(splitSrcPins, srcPins, freqList, powerSensorReadings, nullptr, perf);
            }
            else if (UsePowerSensor == 2)
            {
                // Enable sensor sweep across levelList to compare sensor and loopback results
                doSensorSweepSplit(splitSrcPins, srcPins, freqList, powerSensorReadings, &levelList, perf);
            }
        }

        if (!MeasLevelErrors) {
            if (!MeasNoiseFloorMeasure && !MeasNoiseFloorSource && !UsePowerSensor) {
                COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError, "RFMUXVerifyScalarSplit:  No measurements selected; exiting\n",
                                  "(Select at least one of MeasLevelErrors, MeasNoiseFloorMeasure, MeasNoiseFloorSource, or UsePowerSensor)");
                return;
            }
            continue;
        }

        IF_TESTER RF.ConnectAutoCalLoadBoard(srcPins, msrPins, RF_AUTOCAL_THRU_10DB);
        TIME.Wait(ALBConnectDelay);

        StringS setupLoopback("loopbackSetup");
        if (UseGPP)
            RF.DefineSetup(setupLoopback, splitSrcPins, RF_SOURCE_CW, RF_PORTEXP_SPLIT);
        else
            RF.DefineSetup(setupLoopback, splitSrcPins, RF_SOURCE_CW, RF_PORTEXP_GEN_SPLIT);
            
        RF.DefineSetup(setupLoopback, msrPins, RF_MEASURE);
        RF.ResolveSetup(setupLoopback);
        RF.SelectSetup(setupLoopback);

        std::vector<PlotTable> srcPlotTables;
        bool plottingMeasurements(PlotLevelFreq || PlotLinearityError || PlotLevelError);
        if (plottingMeasurements) {
            for (int msIdx(0); msIdx < numMeasSetups; ++msIdx) {
                const MeasSetup& ms(measSetups[msIdx]);
                if (13 == ms.filterComboIdx+1 || 10 == ms.filterComboIdx+1) //If FC 10, 13, skip
                    continue;
                DoubleList fcFreqList;
                if (SelectedFilterCombo == 0 || SelectedFilterCombo == ms.filterComboIdx+1) {
                    for (double fff : freqList) {
                        if (ForceReflectedPath && fff < 300e6)
                            continue;
                        if (ms.freqStart <= fff && ms.freqStop >= fff)
                            fcFreqList.push_back(fff);
                    }
                }
                std::stringstream tracePrefix;
                tracePrefix << "FC" << ms.filterComboIdx+1 << " ";
                Plottable::PlotTable pt(srcPins, msrPins, fcFreqList, levelList, nullptr/*additionalTraces*/, tracePrefix.str());
                srcPlotTables.push_back(pt);
            }
        }


        for (RF_PERFORMANCE perf : perfList) {

            //-----------------
            // LOOP FREQUENCIES
            //-----------------
            ResultsT results(numPins, numResults);

            // TODO: Handle FCs w. temperature plots
            TempPlots tempPlots;    // 4 temperatures per loopback measurement: src+msr, portexp+RD

            double absMaxLevel = levelList[0].level;
            double absMinLevel = levelList[levelList.size()-1].level;

            for (int msIdx(0); msIdx < numMeasSetups; ++msIdx) {
                const MeasSetup& ms(measSetups[msIdx]);
                if (SelectedFilterCombo != 0 && SelectedFilterCombo != ms.filterComboIdx+1)
                    continue;
                    
                if (13 == ms.filterComboIdx+1 || 10 == ms.filterComboIdx+1) // If FC 10, 13, skip
                    continue;

                for (int freqIdx=0; freqIdx < numFreqs; ++freqIdx) {
                    double freq(freqList[freqIdx]);
                    if (ms.freqStart > freq || ms.freqStop < freq)
                        continue;

                    // Coupler behavior < 300MHz is unspecified
                    if (ForceReflectedPath && freq < 300e6) {
                        if (!warnedOnce) {
                            warnedOnce = true;
                            std::cout << "ForceReflectedPath is selected --> frequencies < 300MHz will be skipped.  (Couplers not specified < 300MHz)\n";
                        }
                        continue;
                    }

                    FloatM1D freqM1D(numPins, freq);
                    FloatS1D lbGain(GetAutoCalLbS12Mag(srcPins, msrPins, RF_AUTOCAL_THRU_10DB, freqM1D)[SITE_1]);
                    double maxSrcLvl(-999); // set by doLevelSweep()
                    
                    doLevelSweepSplit(splitSrcPins, srcPins, msrPins, freqList, freqIdx, levelList, lbGain, results, cfCoverage, maxSrcLvl, tempPlots, pRFMUXCalObj, perf, ms);

                    if (RFMUXBase::RfmuxTrace)
                    {
                                std::cout << "RRR: maxSrcLvl " << maxSrcLvl << "  levelList idx " << levelList.maxLevelIdx  << "  filterCombo " << ms.filterComboIdx << "\n";
                        for (int ppp = 0; ppp < numPins; ++ppp)
                            for (int rrr = 0; rrr < numResults; ++rrr)
                                std::cout << "results[" << ppp << "][" << std::setw(2) << rrr << "]  msrLevel "
                                          << std::fixed
                                          << std::setw(7) << std::setprecision(2) << results.msrLevel     [rrr] << "  srcLevel "
                                          << std::setw(7) << std::setprecision(2) << results.srcLevel     [rrr] << "  measPow "
                                          << std::setw(7) << std::setprecision(2) << results.measPow [ppp][rrr] << "  levelType "
                                          << results.levelType[rrr] << " error "
                                          << std::setw(7) << std::setprecision(2) << results.measPow[ppp][rrr] - results.srcLevel[rrr] << "\n";
                    }

                    // Linearize
                    int numLevels(levelList.size());
                    PinSegmentPoints linearizedSrc(numPins);
                    PinSegmentPoints linearizedMsr(numPins);
                    extractNormalized(freq, freqIdx, results, linearizedSrc, linearizedMsr, powerSensorReadings, perf, (double)LevelReference);

                    LinSnr linSnr(perf == RF_PERFORMANCE_HIGH_LINEARITY ? Lin : Snr);
                    int srcKey(keyMap[KEY(Src, linSnr, SplitError, ms.filterComboIdx+1)]);
                    datalogLinearized(srcPins, msrPins, freq, freqIdx, linearizedSrc, srcKey, true, true);
                    if (plottingMeasurements) {
                        plotLinearizedError(freq, levelList, linearizedSrc, srcPlotTables[msIdx], true/*isSrc*/);
                    }

                    if (absMaxLevel < levelList[0].level)
                        absMaxLevel = levelList[0].level;

                    if (absMinLevel < levelList[levelList.size()-1].level)
                        absMinLevel = levelList[levelList.size()-1].level;
                } // for freqIdx
            } // for MeasSetup
            
            if (plottingMeasurements) {
                std::string perfStr(perf == RF_PERFORMANCE_HIGH_LINEARITY ? "Linearity" : "SNR");
                if (ForceReflectedPath)
                    perfStr += " Reflect";
                 std::string titlePrefix;
                if (PlotLevelFreq) {
                         titlePrefix = std::string("Verify Scalar: Normalized Source Power vs Frequency, High ") + perfStr + ":";
                        Plottable::PlotTable::plotLevelVsFreq(srcPlotTables, titlePrefix.c_str(), "/tmp/VerifyScalarPowFreqSrc_", false/*adjustLevelsAboveMaxSrcLevel*/, IncludeMaxSrcLevel);
                }
                if (PlotLevelError) {
                         titlePrefix = std::string("Verify Scalar: Source Frequency Response Err, High ") + perfStr + ":";
                    Plottable::AdditionalTraces limitLines;
                    ScalarVerifyGetFreqErrLimitLines(limitLines, absMaxLevel, absMinLevel, freqList[numFreqs-1], freqList[0], true/*isSrc*/, LimitScale);
                        Plottable::PlotTable::plotLevelErrVsFreq(srcPlotTables, limitLines, titlePrefix.c_str(), "/tmp/VerifyScalarFreqSrc_", false/*adjustLevelsAboveMaxSrcLevel*/, IncludeMaxSrcLevel);
                    limitLines.clear();
                }
                if (PlotLinearityError) {
                         titlePrefix = std::string("Verify Scalar: Source Power Error vs Level, High ") + perfStr + ":";
                    Plottable::AdditionalTraces limitLines;
                    ScalarVerifyGetLinearityErrLimitLines(limitLines, absMaxLevel, absMinLevel, freqList[numFreqs-1], freqList[0], true/*isSrc*/, LimitScale);
                        Plottable::PlotTable::plotLinearityVsLevel(srcPlotTables, &limitLines, titlePrefix.c_str(), "/tmp/VerifyScalarSrcLinearityErr_", true, "Measured Power Error [dB]");
                    limitLines.clear();
                }
            } // if plottingMeasurements
        } // for (RF_PERFORMANCE)

        if (GetCalFactorCoverage) {
            cfCoverage->dumpStates(srcPins, UTL::RFSetupModeS1D(numPins, RF_SOURCE_CW), "RFMUXVerifyScalarSplitCalFactorCoverage");
        }
        
        //clean up : MK something doesn't get cleared up if you src on P61 msr on P63, then src on P63 msr on P61 causing high freq failures (ex 8.2GHz) at low levels
        ResetMuxesAndPorts();

    } // for (RFCalPortFreqList::iterator)

    delete cfCoverage;

    RFMUX_TRACE("RFMUXVerifyScalar::doScalarSourceSplitVerify", "EXIT");
}


void RFMUXVerifyScalar::doScalarVerify()
{
    RFMUX_TRACE("RFMUXVerifyScalar::doScalarVerify", "ENTER");
    pDatalogger->DLogTestTitle("RFMUXVerifyScalarSourceMeasure");

    //-----------------
    // GET PORT LIST
    //-----------------
    RFMUX::RFMUX_CAL_OBJECT *pRFMUXCalObj = (RFMUX::RFMUX_CAL_OBJECT *)RFDIAG.GetCalObject(RF_SYSTEM_RFMUX);

    RFMUXCoverage *cfCoverage(nullptr);
    // Build table of cal factors in cal object which need coverage
    if (GetCalFactorCoverage)
        cfCoverage = new RFMUXCoverage(pRFMUXCalObj);

    std::vector<RF_PERFORMANCE> perfList;
    if (SelectedPerformanceMode != 1)
        perfList.push_back(RF_PERFORMANCE_HIGH_LINEARITY);
    if (SelectedPerformanceMode != 2)
        perfList.push_back(RF_PERFORMANCE_HIGH_SNR);

    if (SerialExecutionMode)
        pRFMUXCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  
    else
        pRFMUXCalObj->LoadEngineeringCalMode(RF_ENG_CAL_PARALLEL);
 

    RFCalPortFreqList *pCalList = pRFMUXCalObj->GetPortList(RF_MEASURE, RF_AUTOCAL_THRU_10DB, FREQUENCIES_ONLY, &(RFMUXFunctions::MapFFFRemoveNonRFMUXPorts));
    UnsignedS numPinSets = pCalList->size();
    if (numPinSets < 1)
        std::cout << "VerifyScalar Cal Port List Has No Ports" << std::endl;

    bool warnedOnce(false);

    //-----------------
    // LOOP PORTLIST
    //-----------------

    for (RFCalPortFreqList::iterator calListIter = pCalList->begin();
         calListIter != pCalList->end();
         ++calListIter)
    {
        const TestFreqPortStructure &calStruct(*calListIter);

        PinML srcPins;
        PinML msrPins;
        {
            PinML srcPins_ = calStruct.Ports;
            PinML msrPins_ = calStruct.PairedPort;
            IntS  numPins = srcPins_.GetNumPins();

            for (int pinIdx = 0; pinIdx < numPins; ++pinIdx) {
                PinM srcPin = srcPins_[pinIdx];
                IntS Port1NumI = IntS(GetChanFromPinM(srcPin));
                if (!RFMUXBase::isPortSelected(Port1NumI))
                {
                    std::cout << "Source port " << Port1NumI << " not selected, skipping." << std::endl;
                    continue;
                }
                srcPins += srcPin;
                if (SerialExecutionMode)
                    msrPins += msrPins_[pinIdx];
                else
                {
                    IntS msrPort = Port1NumI + 1;
                    if ((Port1NumI % 2)==0)                        
                        msrPort = Port1NumI - 1;
                    PinM msrPin = GetGabPin(msrPort); //msrPort.Print();msrPin.Print();
                    msrPins += msrPin;
                } 
                   
            } // end for (int pinIdx = 0; pinIdx < numPins; ++pinIdx)
        }
        int numPins = srcPins.GetNumPins();
        if (!numPins)
            continue;
            
        std::cout << "Verifying Source: ";
        std::cout << GetChanFromPinM(srcPins[0]);
        for (int iii(1); iii < numPins; ++iii)
            std::cout << ", " << GetChanFromPinM(srcPins[iii]);
        std::cout << " to Measure: ";
        std::cout << GetChanFromPinM(msrPins[0]);
        for (int iii(1); iii < numPins; ++iii)
            std::cout << ", " << GetChanFromPinM(msrPins[iii]);
        std::cout << "\n";

        char buff[26];
        time_t now = time(NULL);    // current time (in seconds)
        strftime(buff, 26, "Time: %Y-%m-%d %H:%M:%S", localtime(&now));
        pDatalogger->DLogTestMessage( 0, buff );

        Limit_struct tempLims(GetLimits("RF_PORTEXP_TEMP"));

        // Record Temperature
        double pmeSrcTemperature[numPins];
        double pmeMsrTemperature[numPins];
        double rdSrcTemperature[numPins];
        double rdMsrTemperature[numPins];
        for (int pinIdx(0); pinIdx < numPins; ++pinIdx) {
            pmeSrcTemperature[pinIdx] = RFMUXBase::GetPMEtemperature(srcPins[pinIdx]);
            TaskPass &= pDatalogger->DLog(
                101,
                srcPins[pinIdx],
                pmeSrcTemperature[pinIdx],
                tempLims.dlogTargetS,
                tempLims.dlogLoLimS,
                tempLims.dlogHiLimS,
                DLOG_SCALE_NONE,
                DLOG_UNIT_DEGREE,
                "RFMuxScaVrf PortExp SrcPin Temperature",
                2,
                STDF_RATIO_LINEAR);
            pmeMsrTemperature[pinIdx] = RFMUXBase::GetPMEtemperature(msrPins[pinIdx]);
            TaskPass &= pDatalogger->DLog(
                102,
                msrPins[pinIdx],
                pmeMsrTemperature[pinIdx],
                tempLims.dlogTargetS,
                tempLims.dlogLoLimS,
                tempLims.dlogHiLimS,
                DLOG_SCALE_NONE,
                DLOG_UNIT_DEGREE,
                "RFMuxScaVrf PortExp MsrPin Temperature",
                2,
                STDF_RATIO_LINEAR);
            rdSrcTemperature[pinIdx] = RFMUXBase::GetRDtemperature(srcPins[pinIdx], 0);
            TaskPass &= pDatalogger->DLog(
                103,
                srcPins[pinIdx],
                rdSrcTemperature[pinIdx],
                tempLims.dlogTargetS,
                tempLims.dlogLoLimS,
                tempLims.dlogHiLimS,
                DLOG_SCALE_NONE,
                DLOG_UNIT_DEGREE,
                "RFMuxScaVrf RD SrcPin Temperature",
                2,
                STDF_RATIO_LINEAR);
            rdMsrTemperature[pinIdx] = RFMUXBase::GetRDtemperature(msrPins[pinIdx], 5);
            TaskPass &= pDatalogger->DLog(
                104,
                msrPins[pinIdx],
                rdMsrTemperature[pinIdx],
                tempLims.dlogTargetS,
                tempLims.dlogLoLimS,
                tempLims.dlogHiLimS,
                DLOG_SCALE_NONE,
                DLOG_UNIT_DEGREE,
                "RFMuxScaVrf RD MsrPin Temperature",
                2,
                STDF_RATIO_LINEAR);
        }

        LevelList levelList;
        int numResults;
        buildLevelList(levelList, numResults);

        DoubleList freqList;
        buildFreqList(freqList, calStruct);
        int numFreqs(freqList.size());
        if (!numFreqs)
            COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError, "RFMUXVerifyScalar:  No frequencies selected", "(Try separating start and stop frequencies more)");

        FloatS3D powerSensorReadings(numPins, numFreqs, 2/*perf*/);
        if (MeasNoiseFloorMeasure)
            for (RF_PERFORMANCE perf : perfList)
                doMsrNoiseSweep(msrPins, freqList, &levelList, perf);

        if (MeasNoiseFloorSource)
            for (RF_PERFORMANCE perf : perfList)
                doSrcNoiseSweep(srcPins, msrPins, freqList, &levelList, perf);

        for (RF_PERFORMANCE perf : perfList) {
            if (UsePowerSensor == 1)
                    doSensorSweep(srcPins, freqList, powerSensorReadings, nullptr, perf);
            else if (UsePowerSensor == 2)
                // Enable sensor sweep across levelList to compare sensor and loopback results
                    doSensorSweep(srcPins, freqList, powerSensorReadings, &levelList, perf);
        }

        if (!MeasLevelErrors) {
            if (!MeasNoiseFloorMeasure && !MeasNoiseFloorSource && !UsePowerSensor) {
                COSMOS_USER_THROW(LTXC::Cosmos::RuntimeError, "RFMUXVerifyScalar:  No measurements selected; exiting\n",
                                  "(Select at least one of MeasLevelErrors, MeasNoiseFloorMeasure, MeasNoiseFloorSource, or UsePowerSensor)");
                return;
            }
            continue;
        }

        IF_TESTER RF.ConnectAutoCalLoadBoard(srcPins, msrPins, RF_AUTOCAL_THRU_10DB);
        TIME.Wait(ALBConnectDelay);

        StringS setupLoopback("loopbackSetup");
        if(UseGPP)
            RF.DefineSetup(setupLoopback, srcPins, RF_SOURCE_CW, RF_GEN_PER_PORT);      
        else
            RF.DefineSetup(setupLoopback, srcPins, RF_SOURCE_CW, RF_GEN_SPLIT);
            
        RF.DefineSetup(setupLoopback, msrPins, RF_MEASURE);
        RF.ResolveSetup(setupLoopback);
        RF.SelectSetup(setupLoopback);

        std::vector<PlotTable> srcPlotTables;
        std::vector<PlotTable> msrPlotTables;
        bool plottingMeasurements(PlotLevelFreq || PlotLinearityError || PlotLevelError);
        if (plottingMeasurements) {
            for (int msIdx(0); msIdx < numMeasSetups; ++msIdx) {
                const MeasSetup& ms(measSetups[msIdx]);
                DoubleList fcFreqList;
                if (SelectedFilterCombo == 0 || SelectedFilterCombo == ms.filterComboIdx+1) {
                    for (double fff : freqList) {
                        if (ForceReflectedPath && fff < 300e6)
                            continue;
                        if (ms.freqStart <= fff && ms.freqStop >= fff)
                            fcFreqList.push_back(fff);
                    }
                }
                std::stringstream tracePrefix;
                tracePrefix << "FC" << ms.filterComboIdx+1 << " ";
                Plottable::PlotTable pt(srcPins, msrPins, fcFreqList, levelList, nullptr/*additionalTraces*/, tracePrefix.str());
                srcPlotTables.push_back(pt);
                msrPlotTables.push_back(pt);
            }
        }

        for (RF_PERFORMANCE perf : perfList) {

            //-----------------
            // LOOP FREQUENCIES
            //-----------------
            ResultsT results(numPins, numResults);

            // TODO: Handle FCs w. temperature plots
            TempPlots tempPlots;    // 4 temperatures per loopback measurement: src+msr, portexp+RD
            if (PlotTempDiff)
                tempPlots.init(srcPins, msrPins, freqList, levelList,
                                   pmeSrcTemperature, pmeMsrTemperature, rdSrcTemperature, rdSrcTemperature);

            double absMaxLevel = levelList[0].level;
            double absMinLevel = levelList[levelList.size()-1].level;

            for (int msIdx(0); msIdx < numMeasSetups; ++msIdx) {
                const MeasSetup& ms(measSetups[msIdx]);
                if (SelectedFilterCombo != 0 && SelectedFilterCombo != ms.filterComboIdx+1)
                    continue;

                for (int freqIdx=0; freqIdx < numFreqs; ++freqIdx) {
                    double freq(freqList[freqIdx]);
                    if (ms.freqStart > freq || ms.freqStop < freq)
                        continue;

                    // Coupler behavior < 300MHz is unspecified
                    if (ForceReflectedPath && freq < 300e6) {
                        if (!warnedOnce) {
                            warnedOnce = true;
                            std::cout << "ForceReflectedPath is selected --> frequencies < 300MHz will be skipped.  (Couplers not specified < 300MHz)\n";
                        }
                        continue;
                    }

                    FloatM1D freqM1D(numPins, freq);
                    FloatS1D lbGain(GetAutoCalLbS12Mag(srcPins, msrPins, RF_AUTOCAL_THRU_10DB, freqM1D)[SITE_1]);
                    double maxSrcLvl(-999); // set by doLevelSweep()

                    doLevelSweep(srcPins, msrPins, freqList, freqIdx, levelList, lbGain, results, cfCoverage, maxSrcLvl, tempPlots, pRFMUXCalObj, perf, ms);
                    
                    if (RFMUXBase::RfmuxTrace)
                    {
                                std::cout << "RRR: maxSrcLvl " << maxSrcLvl << "  levelList idx " << levelList.maxLevelIdx  << "  filterCombo " << ms.filterComboIdx << "\n";
                        for (int ppp = 0; ppp < numPins; ++ppp)
                            for (int rrr = 0; rrr < numResults; ++rrr)
                                std::cout << "results[" << ppp << "][" << std::setw(2) << rrr << "]  msrLevel "
                                          << std::fixed
                                          << std::setw(7) << std::setprecision(2) << results.msrLevel     [rrr] << "  srcLevel "
                                          << std::setw(7) << std::setprecision(2) << results.srcLevel     [rrr] << "  measPow "
                                          << std::setw(7) << std::setprecision(2) << results.measPow [ppp][rrr] << "  levelType "
                                          << results.levelType[rrr] << " error "
                                          << std::setw(7) << std::setprecision(2) << results.measPow[ppp][rrr] - results.srcLevel[rrr] << "\n";
                    }

                    // Linearize
                    int numLevels(levelList.size());
                    PinSegmentPoints linearizedSrc(numPins);
                    PinSegmentPoints linearizedMsr(numPins);
                    extractNormalized(freq, freqIdx, results, linearizedSrc, linearizedMsr, powerSensorReadings, perf, (double)LevelReference);

                    LinSnr linSnr(perf == RF_PERFORMANCE_HIGH_LINEARITY ? Lin : Snr);
                    int srcKey(keyMap[KEY(Src, linSnr, Error, ms.filterComboIdx+1)]);
                    datalogLinearized(srcPins, msrPins, freq, freqIdx, linearizedSrc, srcKey, true, false);
                    //Dont need this for the Source Split
                    int msrKey(keyMap[KEY(Msr, linSnr, Error, ms.filterComboIdx+1)]);
                    datalogLinearized(srcPins, msrPins, freq, freqIdx, linearizedMsr, msrKey, false, false);

                    if (plottingMeasurements) {
                        plotLinearizedError(freq, levelList, linearizedSrc, srcPlotTables[msIdx], true/*isSrc*/);
                        //Dont need this for the Source Split
                        plotLinearizedError(freq, levelList, linearizedMsr, msrPlotTables[msIdx], false/*isSrc*/);
                    }

                    if (absMaxLevel < levelList[0].level) absMaxLevel = levelList[0].level;
                    if (absMinLevel < levelList[levelList.size()-1].level) absMinLevel = levelList[levelList.size()-1].level;
                } // for freqIdx
            } // for MeasSetup
            
            RFMUX_TRACE_COUT << "Plotting code start" << endl;
            if (plottingMeasurements) {
                std::string perfStr(perf == RF_PERFORMANCE_HIGH_LINEARITY ? "Linearity" : "SNR");
                if (ForceReflectedPath)
                    perfStr += " Reflect";
                 std::string titlePrefix;
                if (PlotLevelFreq) {
                         titlePrefix = std::string("Verify Scalar: Normalized Source Power vs Frequency, High ") + perfStr + ":";
                        Plottable::PlotTable::plotLevelVsFreq(srcPlotTables, titlePrefix.c_str(), "/tmp/VerifyScalarPowFreqSrc_", false/*adjustLevelsAboveMaxSrcLevel*/, IncludeMaxSrcLevel);
                         titlePrefix = std::string("Verify Scalar: Normalized Measure Power vs Frequency, High ") + perfStr + ":";
                        Plottable::PlotTable::plotLevelVsFreq(msrPlotTables, titlePrefix.c_str(), "/tmp/VerifyScalarPowFreqMsr_", false/*adjustLevelsAboveMaxSrcLevel*/, IncludeMaxSrcLevel);
                }
                if (PlotLevelError) {
                         titlePrefix = std::string("Verify Scalar: Source Frequency Response Err, High ") + perfStr + ":";
                    Plottable::AdditionalTraces limitLines;
                    ScalarVerifyGetFreqErrLimitLines(limitLines, absMaxLevel, absMinLevel, freqList[numFreqs-1], freqList[0], true/*isSrc*/, LimitScale);
                        Plottable::PlotTable::plotLevelErrVsFreq(srcPlotTables, limitLines, titlePrefix.c_str(), "/tmp/VerifyScalarFreqSrc_", false/*adjustLevelsAboveMaxSrcLevel*/, IncludeMaxSrcLevel);
                    limitLines.clear();
                         titlePrefix = std::string("Verify Scalar: Measure Frequency Response Err, High ") + perfStr + ":";
                    ScalarVerifyGetFreqErrLimitLines(limitLines, absMaxLevel, absMinLevel, freqList[numFreqs-1], freqList[0], false/*isSrc*/, LimitScale);
                        Plottable::PlotTable::plotLevelErrVsFreq(msrPlotTables, limitLines, titlePrefix.c_str(), "/tmp/VerifyScalarFreqMsr_", false/*adjustLevelsAboveMaxSrcLevel*/, IncludeMaxSrcLevel);
                }
                if (PlotLinearityError) {
                         titlePrefix = std::string("Verify Scalar: Source Power Error vs Level, High ") + perfStr + ":";
                    Plottable::AdditionalTraces limitLines;
                    ScalarVerifyGetLinearityErrLimitLines(limitLines, absMaxLevel, absMinLevel, freqList[numFreqs-1], freqList[0], true/*isSrc*/, LimitScale);
                        Plottable::PlotTable::plotLinearityVsLevel(srcPlotTables, &limitLines, titlePrefix.c_str(), "/tmp/VerifyScalarSrcLinearityErr_", true, "Measured Power Error [dB]");
                    limitLines.clear();
                         titlePrefix = std::string("Verify Scalar: Measure Power Error vs Level, High ") + perfStr + ":";
                    ScalarVerifyGetLinearityErrLimitLines(limitLines, absMaxLevel, absMinLevel, freqList[numFreqs-1], freqList[0], false/*isSrc*/, LimitScale);
                        Plottable::PlotTable::plotLinearityVsLevel(msrPlotTables, &limitLines, titlePrefix.c_str(), "/tmp/VerifyScalarMsrLinearityErr_", true, "Measured Power Error [dB]");
                }
            } // if plottingMeasurements

            if (PlotTempDiff) {
                tempPlots.plotLinearity();
            }

        } // for (RF_PERFORMANCE)

        if (GetCalFactorCoverage) {
            cfCoverage->dumpStates(srcPins, UTL::RFSetupModeS1D(numPins, RF_SOURCE_CW), "RFMUXVerifyScalarCalFactorCoverage");
            cfCoverage->dumpStates(msrPins, UTL::RFSetupModeS1D(numPins, RF_MEASURE), "RFMUXVerifyScalarCalFactorCoverage");
        }
        
        //clean up : MK something doesn't get cleared up if you src on P61 msr on P63, then src on P63 msr on P61 causing high freq failures (ex 8.2GHz) at low levels
        ResetMuxesAndPorts();

    } // for (RFCalPortFreqList::iterator)

    delete cfCoverage;

    RFMUX_TRACE("RFMUXVerifyScalar::doScalarVerify", "EXIT");
}

// Read Red Dragon Generator Levels.
// Assume reading generators is expensive and generators may be shared by multiple pins.
// Assume RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON) was called before this.
FloatS1D RFMUXVerifyScalar::getGenLevels(PinML portExpPins)
{
    int numPins(portExpPins.GetNumPins());
    PinML rdPins;
    for (int pinIdx = 0; pinIdx < numPins; ++pinIdx)
        rdPins += RFMUXBase::MapPMEpinToRDrefPinXseries(portExpPins[pinIdx]);
    RFGeneratorM1D gens1(RFDIAG.GetGeneratorID(rdPins, RF_TONE_1));
    std::set<RF_GENERATOR> gens;
    std::vector<int> genMap(numPins);
    for (int pinIdx = 0; pinIdx < numPins; ++pinIdx) {
        RF_GENERATOR gen(gens1[SITE_1][pinIdx]);
        gens.insert(gen);
        genMap[pinIdx] = gen;
    }

    static StringS srcPow(":POW?");
    for (RF_GENERATOR gen : gens)
        RFDIAG.SendGeneratorCommand(gen, srcPow);
    int numGens = gens.size();
    double genRdbk[RF_GENERATOR_NUM];
    for (RF_GENERATOR gen : gens) {
        StringS pow = RFDIAG.ReadGeneratorResponse(gen);
        genRdbk[gen] = atof((const char*)pow);
    }
    FloatS1D genLevels(numPins);
    for (int pinIdx = 0; pinIdx < numPins; ++pinIdx)
        genLevels[pinIdx] = genRdbk[genMap[pinIdx]];

    return genLevels;
}

void RFMUXVerifyScalar::PortExpPinToRdBrick(PinM portExpPin, RF_BRICK& brick, RF_MODULE& module, unsigned& port)
{
    PinM portPin(RFMUXBase::MapPMEpinToRDrefPinXseries(portExpPin));
    int chan = int(GetChanFromPinM(portPin));
    brick = RF_BRICK(chan & 0x1 ? 1 : 2);
    module = RF_MODULE(((chan-1)/2) % 4 + 1);
    port = (chan-1)/8+1;
}

double RFMUXVerifyScalar::getPortDutDsa(PinM portExpPin)
{
    RF_BRICK brick;
    RF_MODULE module;
    unsigned port;
    PortExpPinToRdBrick(portExpPin, brick, module, port);
    double dsaVal(RFDIAG.GetPortSrcOutputDSA(brick, module, port));
    return dsaVal;
}

double RFMUXVerifyScalar::getPortVectorDsa(PinM portExpPin)
{
    RF_BRICK brick;
    RF_MODULE module;
    unsigned port;
    PortExpPinToRdBrick(portExpPin, brick, module, port);
    double dsaVal(RFDIAG.GetPortVectorDSA(brick, module, port));
    return dsaVal;
}

double RFMUXVerifyScalar::getPortIfDsa(PinM portExpPin)
{
    RF_BRICK brick;
    RF_MODULE module;
    unsigned port;
    PortExpPinToRdBrick(portExpPin, brick, module, port);
    double dsaVal(RFDIAG.GetPortRcvIFDSA(brick, module));
    return dsaVal;
}

double RFMUXVerifyScalar::getMsbDsa(PinM portExpPin)
{
    RF_BRICK brick;
    RF_MODULE module;
    unsigned port;
    PortExpPinToRdBrick(portExpPin, brick, module, port);
    double dsaVal(RFDIAG.GetIFDSA(brick, module));
    return dsaVal;
}

double RFMUXVerifyScalar::getPortInDsa(PinM portExpPin)
{
    RF_BRICK brick;
    RF_MODULE module;
    unsigned port;
    PortExpPinToRdBrick(portExpPin, brick, module, port);
    double dsaVal(RFDIAG.GetPortSrcInputDSA(brick, module, UTL::RF_PORT_SRC_MODE_A));
    return dsaVal;
}

double RFMUXVerifyScalar::getMuxOutDsa(PinM portExpPin)
{
    RF_BRICK brick;
    RF_MODULE module;
    unsigned port;
    PortExpPinToRdBrick(portExpPin, brick, module, port);
    double dsaVal(RFDIAG.GetMuxOutputDSA(brick, 1/*mux module*/, module));
    return dsaVal;
}

double RFMUXVerifyScalar::getMuxInDsa(PinM portExpPin)
{
    RF_BRICK brick;
    RF_MODULE module;
    unsigned port;
    PortExpPinToRdBrick(portExpPin, brick, module, port);
    double dsaVal(RFDIAG.GetMuxInputDSA(brick, 1/*module*/, UTL::RF_MUX_INPUT_A));
    return dsaVal;
}


void RFMUXVerifyScalar::getResults(PinML srcPins, PinML msrPins, int rsltIdx, const FloatS1D &lbGain, const MeasSetup& ms, ResultsT& results, double maxSrcLevelForFreq, unsigned utps, double freq, RF_PERFORMANCE perf)
{
    int numPins(msrPins.GetNumPins());
    RFMUX_TRACE_COUT << "RF.ReadTimeDomain( " << msrPins << ", RF_DATA_RAW, timeDomain, UTL_VOID);" << endl;
    FloatM2D timeDomain;
    FloatM2D simTimeDomain(numPins, ms.samples);
    RF.ReadTimeDomain(msrPins, RF_DATA_RAW, timeDomain, simTimeDomain);
    int numSamples = timeDomain.GetSize(1);
    bool doDDC = ms.doDDC;
    if (doDDC) numSamples /= 2;
    long bin = RFS::MATH::Bin(numSamples, ms.converterRate/ms.decimation, doDDC ? ms.basebandFreq : ms.loOffset, 0.0);
    
    // OverRange Check
    BoolM1D overrangeM1D;
    IF_TESTER RF.ReadDigitizerOverrangeFlag(msrPins, overrangeM1D, UTL_VOID);
    if (IS_TESTER && overrangeM1D.AnyEqual(true)) {
        for (int pinIdx=0; pinIdx < numPins; ++pinIdx) {
            if (overrangeM1D[SITE_1][pinIdx])
                UTL_ReportError(UTL_ERR_GENERIC_WARNING, "Digitizer Overrange", msrPins[pinIdx], NO_SITES,
                                "Frequency", FloatS(freq),
                                "Msr Level", FloatS(results.msrLevel[rsltIdx]),
                                "Src Level", FloatS(results.srcLevel[rsltIdx]),
                                "Performance", StringS(perf == RF_PERFORMANCE_HIGH_LINEARITY ? "High Linearity" : "High SNR"),
                                __FILE__, __LINE__);
        }
    }

    double fundamental(-999.99);
    double rbw = ms.converterRate/((double)ms.decimation*numSamples*utps);
    for (int pinIdx=0; pinIdx < numPins; ++pinIdx) {
        double linSNR(1e-100);
        double linNoise(1e-100);
        FloatS1D tDom(timeDomain[SITE_1][pinIdx]);
        if (doDDC) {
            if (0.0 == ms.basebandFreq) {
            FloatM magMean, magMax, magStdDev;
            RFS::MATH::CplxStatsMag(timeDomain[pinIdx], UTL_VOID, magMean, UTL_VOID, magMax, UTL_VOID, magStdDev);
            RFMUX_TRACE_COUT << msrPins[pinIdx].GetName() << "  magMax:  " << magMax << "  magStdDev: " << magStdDev << endl;
                fundamental = magMean[SITE_1]*magMean[SITE_1];
                linNoise =  magStdDev[SITE_1]*magStdDev[SITE_1] / numSamples;
                linSNR = fundamental / linNoise;
            static bool takeFFT(false);
            if (takeFFT) {
                FloatM1D cpfft(UTL_MATH::ComplexPowerFFT(tDom));
                    double fund(cpfft[SITE_1][0]);
                    double noise((UTL_MATH::Sum(cpfft[SITE_1]) - fund)/(numSamples-1));
                    double snr(fund/noise);
                    if (fabs(fund-fundamental) > 1e-6)
                        std::cout << __FILE__ " " STRINGIFY(__LINE__) ": Mismatch between results of CplxStatsMag and ComplexPowerFFT for fundamental\n";
                    double snrdB(10*log10(snr));
                    double linSNRdB(10*log10(linSNR));
                    if (fabs(snrdB - linSNRdB) > 0.05)
                        std::cout << __FILE__ " " STRINGIFY(__LINE__) ": Mismatch between results of RMS based linSNR (" << std::fixed << std::setprecision(2) << linSNRdB << ") and ComplexPowerFFT (" << std::setprecision(2) << snrdB << ") for SNR: diff = " << std::setprecision(2) << snrdB-linSNRdB << "\n";
                }
            } else {
                // Use single point DFT unless we are collecting SNR data
                if (DatalogCaptureSNR) {
                    FloatS1D cpfft(UTL_MATH::ComplexPowerFFT(tDom));
                    fundamental = cpfft[bin];
                    int numSamps(cpfft.GetSize());
                    // non-trivial signals near DC in some captures
                    linNoise = (MATH.Sum(cpfft) - cpfft[bin] - cpfft[0] - cpfft[1] - cpfft[numSamps-1])/(numSamps-4);
                    linSNR = sqrt(fundamental/linNoise);
                    FloatS1D spurfft(cpfft);
                    spurfft[bin] = linNoise;
                    double stddev(MATH.Sigma(spurfft));
                    int divisor(numSamps);
                    for (int iii(0); iii < numSamps; ++iii)
                        if (spurfft[iii] > linNoise + 3*stddev) {
                            spurfft[iii] = 0.0;
                            RFMUX_TRACE_COUT << "DESPUR: " << std::fixed << std::setprecision(3) << std::setw(8) << freq*1e-6 << "MHz " << std::setprecision(2) << std::setw(6) << results.msrLevel[rsltIdx] << "dBm bin " << std::setw(3) << iii << " " << std::setw(7) << iii*rbw*1e-3 << "kHz " << std::setprecision(2) << std::setw(6) << 10*log10(cpfft[iii]/(fundamental+1e-100)+1e-100) << "dBc\n";
                            --divisor;
                        }
                    FloatS1D logfft;
                    static bool takeLog(false);
                    if (takeLog)
                        logfft = 10*MATH.Log(cpfft)+10;
                    linNoise = MATH.Sum(spurfft)/divisor;
               } else {
                    double real(0), imag(0);
                    double *begin, *end;
                    tDom.GetPointers(begin, end);
                    RFS::MATH::ComplexDFT(numSamples, begin, bin, numSamples, real, imag);
                    fundamental = real*real + imag*imag;
                }
            }
        } else {
            FloatS1D pfft = MATH.PowerFFT(tDom);
            fundamental = pfft[bin];
            int numSamps(pfft.GetSize());
            // non-trivial signals near DC in some captures
            linNoise = (MATH.Sum(pfft) - fundamental - pfft[0] - pfft[1] - pfft[numSamps-1])/(numSamps-4);
            // Spurs can mess up noise calculations
            FloatS1D spurfft(pfft);
            spurfft[bin] = linNoise;
            double stddev(MATH.Sigma(spurfft));
            FloatS1D pfftDespurred(spurfft);
            int divisor(numSamps);
            for (int iii(0); iii < numSamps; ++iii)
                if (spurfft[iii] > linNoise + 3*stddev) {
                    pfftDespurred[iii] = 0.0;
                    RFMUX_TRACE_COUT << "DESPUR: " << std::fixed << std::setprecision(3) << std::setw(8) << freq*1e-6 << "MHz " << std::setprecision(2) << std::setw(6) << results.msrLevel[rsltIdx] << "dBm bin " << std::setw(3) << iii << " " << std::setw(7) << iii*rbw*1e-3 << "kHz " << std::setprecision(2) << std::setw(6) << 10*log10(pfft[iii]/(fundamental+1e-100)+1e-100) << "dBc\n";
                    --divisor;
                }
            FloatS1D pfftDespurredLog(10*MATH.Log(pfftDespurred + 1e-100));
            linNoise = MATH.Sum(pfftDespurred)/divisor;
        }
        double logFundamental = 10*log10(fundamental);
        double measPow(logFundamental+10);
        FloatS ALBgain(lbGain[pinIdx]);
        FloatM calfRF(0), calfIF(0);
        RF.ReadCalFactorsRF(msrPins[pinIdx], calfRF);
        RF.ReadCalFactorsIF(msrPins[pinIdx], ms.loOffset, calfIF);
        results.calFactRF[pinIdx][rsltIdx] = calfRF[SITE_1];
        results.calFactIF[pinIdx][rsltIdx] = calfIF[SITE_1];
        results.measPow[pinIdx][rsltIdx] = measPow+calfIF[SITE_1]+calfRF[SITE_1] - ALBgain;
        if (DatalogCaptureSNR) {
            double captureSNR(20*log10(linSNR));
            results.capSNR[pinIdx][rsltIdx] = captureSNR;    // Was the specific capture SNR good?
        }
        results.rbw[pinIdx][rsltIdx] = rbw;
    }

    RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
    RFRcvPathM1D msrPath(RFDIAG.GetMeasurePath(msrPins));
    RFSrcPathM1D srcPath(RFDIAG.GetSourcePath(srcPins));
    FloatS1D genLevels(getGenLevels(srcPins));

    for (int pinIdx=0; pinIdx < numPins; ++pinIdx) {
        results.msrPath [pinIdx][rsltIdx] = msrPath[SITE_1][pinIdx];
        results.srcPath [pinIdx][rsltIdx] = srcPath[SITE_1][pinIdx];
        results.msrDutDsa[pinIdx][rsltIdx] = getPortDutDsa(msrPins[pinIdx]);
        results.msrVectorDsa[pinIdx][rsltIdx] = getPortVectorDsa(msrPins[pinIdx]);
        results.msrIfDsa [pinIdx][rsltIdx] = getPortIfDsa(msrPins[pinIdx]);
        results.msbDsa   [pinIdx][rsltIdx] = getMsbDsa(msrPins[pinIdx]);
        results.srcDutDsa[pinIdx][rsltIdx] = getPortDutDsa(srcPins[pinIdx]);
        results.portInDsa[pinIdx][rsltIdx] = getPortInDsa(srcPins[pinIdx]);
        results.muxOutDsa[pinIdx][rsltIdx] = getMuxOutDsa(srcPins[pinIdx]);
        results.muxInDsa [pinIdx][rsltIdx] = getMuxInDsa(srcPins[pinIdx]);
        results.genLevel [pinIdx][rsltIdx] = genLevels[pinIdx];
    }

    RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
}

static void adjustCaptureParams(double srcLvl, double msrLvl, int& numUTPs, UnsignedS& samples, double freq, bool forceReflectedPath, bool referenceLevel, const MeasSetup& ms)
{
    if (forceReflectedPath) {
            numUTPs = 10;
        return;
    }

    // TODO: This will not get us to -120dBm
    if ((freq < 25e6) || (freq > 8.4e9) || (srcLvl <= -50_dBm) /*|| ms.filterComboIdx == 13-1*/)
        numUTPs = 512;
    else
        numUTPs = 50;

#if 0
    double diff(fabs(msrLvl - srcLvl));
    if (freq < 25e6) {
        diff += 30;
    } else if (freq > 6e9) {
        if (freq > 8.4e9)
            diff += 30;
        else
            diff += 10;
    } else if (srcLvl < -40) {
        diff += 10;
    }

    if (diff < 10 && !referenceLevel)
        numUTPs = 1;        // 10kHz
    else if (diff < 20)
        numUTPs = 10;       // 1kHz
    else if (diff < 30)
        numUTPs = 100;      // 100Hz
    else if (diff < 40)
        numUTPs = 500;      // 20Hz

    else if (diff < 47)
        samples *= 2;       // 10Hz
    else if (diff < 50)
        samples *= 20;      // 1Hz
    else
        samples *= 200;     // 0.1Hz  (10 second long capture)
#endif
}

static bool msrOutOfGain(int numPins, const ResultsT &results, int rsltIdx)
{
    bool outOfGain(false);
    int rIdx(rsltIdx-1);
    for (int pinIdx(0); pinIdx < numPins; ++pinIdx) {
        int path(results.msrPath[pinIdx][rIdx]);
        // Path 1 is max gain for RF_SCALAR; path 8 is max gain for RF_REFLECTED
        if (path == 1) {
            if (results.msrDutDsa[pinIdx][rIdx] != 0)
                break;
// TODO: Forcing REFLECTED path breaks with this optimization
//        } else if (path == 8) {
//            if (results.msrVectorDsa[pinIdx][rIdx] != 0)
//                break;
        } else {
            break;
        }
        if (results.msrIfDsa[pinIdx][rIdx] != 0)
            break;
        if (results.msbDsa[pinIdx][rIdx] != 0)
            break;
        if (pinIdx == numPins-1)
            outOfGain = true;
    }
    return outOfGain;
}

// Measure starts >= Source.
// Sweep Source first.
// When get to a LevelNormalize in the Level List stop sweeping the Source and start sweeping Measure.
// Sweep Measure until it gets to the same level as the Source.
void RFMUXVerifyScalar::doLevelSweepSplit(PinML splitSrcPins, PinML srcPins, PinML msrPins, const DoubleList &freqList, int freqIdx, LevelList& levelList, const FloatS1D &lbGain, ResultsT &results, RFMUXCoverage* cfCoverage, double& maxSrcLvl, TempPlots& tempPlots, RFMUX::RFMUX_CAL_OBJECT *pCalObject, RF_PERFORMANCE perf, const MeasSetup& ms)
{
    int numPins(srcPins.GetNumPins());
    int numSplitPins(splitSrcPins.GetNumPins());
    double freq(freqList[freqIdx]);
    FloatM1D freqM1D(numSplitPins, freq);

    double maxSrcLevelForFreq(freq > 6e9 ? 6 : freq < 4.2e9 ? 10 : 9);
    maxSrcLvl = maxSrcLevelForFreq;
    // On the first pass through the loop set the source to its maximum level
    if (IncludeMaxSrcLevel)
        levelList.updateSpecialLevel(maxSrcLevelForFreq, levelList.maxLevelIdx);

    // RD doesn't spec < -40dBm src < 600Mhz; having Cpk issues below -40dBm
    // Per Bill Reid e-mail 2/12/24 we need to take the Source down to -60dBm at least
    // Reflected path does not have a spec but it transitions from the upper to lower path by -10dBm
    double minSrcLevelForFreq(ForceReflectedPath ? -20 : freq < 600e6 ? -60 : -120);

    int prevUTPs(-1);
    int numLevels(levelList.size());
    int srcIdx(0);
    int msrIdx(0);
    int maxLevelState(0);
    // Only do a Measure sweep if Measure Level > maxSrcLevel
    bool srcSweep(levelList[0].level <= maxSrcLvl ^ bool(levelList[0].levelType & TypedLevel::LevelNormalize));
    int rsltIdxEnd(results.msrLevel.GetSize());
    bool outOfGain(false);
    for (int rsltIdx = 0; rsltIdx < rsltIdxEnd; ++rsltIdx)
    {
        // results fields not indexed by pin must be set before calling getResults()
        double msrLvl(levelList[msrIdx].level);

        // Measure runs out of gain at some point.  Stop sweeping measure after we hit that point.
        if (!outOfGain && rsltIdx > 0)
            outOfGain = msrOutOfGain(numPins, results, rsltIdx);

        double minMsrLevelForFreq(outOfGain ? results.msrLevel[rsltIdx-1] : minSrcLevelForFreq);
        if (msrLvl < minMsrLevelForFreq)
            msrLvl = minMsrLevelForFreq;
        results.msrLevel [rsltIdx] = msrLvl;
        results.levelType[rsltIdx] = srcSweep ? levelList[srcIdx].levelType : levelList[msrIdx].levelType;
        results.srcSweep [rsltIdx] = srcSweep;
 
        double srcLvl(levelList[srcIdx].level);
        if (srcLvl > maxSrcLevelForFreq) {
            srcLvl = maxSrcLevelForFreq;
            maxLevelState = 1;
        }

        if (srcLvl < minSrcLevelForFreq)
            srcLvl = minSrcLevelForFreq;

        // Need to insert a normalization point at the last level >= maxSrcLevel (but not the very top)
        // Problem: can't just look ahead because next level may be > maxSrcLevel and get changed --> spurious normalize --> messed up src+msr indices
        if (msrLvl > maxSrcLevelForFreq) {
            maxLevelState = 1;
        }
        if (maxLevelState >= 0 &&
            (srcSweep
             ? srcLvl <= maxSrcLevelForFreq
             // Handle case where Measure level steps over maxSrcLevel
             : msrLvl <= maxSrcLevelForFreq || msrIdx+1 < numLevels && levelList[msrIdx+1].level < maxSrcLevelForFreq)
            ) {
            maxLevelState = -1;
            // srcSweep is only false if Measure level started higher than Source -> need to normalize
            if (!srcSweep)
                // Previous level was maxSrcLevel
                results.levelType[rsltIdx] |= TypedLevel::LevelNormalize;
        }
        
        results.srcLevel[rsltIdx]  = srcLvl;
        if (srcSweep) {
            if (results.levelType[rsltIdx] & TypedLevel::LevelNormalize || srcIdx == numLevels-1) {
                srcSweep = false;
                ++msrIdx;
            } else {
                ++srcIdx;
            }
        } else {
            if (results.levelType[rsltIdx] & TypedLevel::LevelNormalize) {
                srcSweep = true;
                ++srcIdx;
            } else {
                ++msrIdx;
            }
        }

        for (int pinIdx(0); pinIdx < numPins; ++pinIdx)
            results.measPow[pinIdx][rsltIdx] = NAN;

        // Used to use FloatM1D msrLvl(srcLvl + lbGain) but that made the programmed measure level unknown.
        // Fudge measured values up by lbGain later to account for it instead.

        // MaxLevel moves with frequency --> may be at a level also on the normal frequency grid --> duplicate level entry
        // (which we need for frequencies where maxLevel is not on the frequency grid --> can't just get rid of it)
        if (rsltIdx > 0 && results.msrLevel[rsltIdx-1] == msrLvl && results.srcLevel[rsltIdx-1] == srcLvl) {
            // Copy over previously measured results
            results.copyLevel(rsltIdx, rsltIdx-1);
            continue;
        }
        FloatM1D srcLvlM1D(numSplitPins, srcLvl);
        //Level range between sites should be within +/- 3dB
        if(DiffLevelsSplit) // == Using Different Levels for Source
        {
            if(srcLvl < (maxSrcLevelForFreq - 3))
            {
                //Source on one port higher, and 2 ports lower than the test port level
                srcLvlM1D.SetValue(1,srcLvl+1.8);
                srcLvlM1D.SetValue(2,srcLvl+0.7);
                srcLvlM1D.SetValue(3,srcLvl+3);
            } else {
                //Source on one port higher, and 2 ports lower than the test port level
                srcLvlM1D.SetValue(1,srcLvl-0.2);
                srcLvlM1D.SetValue(2,srcLvl-0.4);
                srcLvlM1D.SetValue(3,srcLvl-3);
            }          
        }

        // Set source first since level will go down - unless we are on the first loop
        if (rsltIdx > 0)
        {
            if (results.srcLevel[rsltIdx-1] != srcLvl) // Only re-program Source if it's actually changing
            {
                RF.SetSource(splitSrcPins, srcLvlM1D, freqM1D, perf);
                //SetMux Parameters, Max out DSA on other ports
                RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
                RF_BRICK brickNum = RFDIAG.GetBrick( srcPins[0]);
                RF_MODULE muxModuleNum = RFDIAG.GetMuxModule( srcPins[0]);
                RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
            
                //Max out the DSAs on the other src ports to improve isolation.
                for(int pinItr = 0; pinItr<numSplitPins; ++pinItr)
                {
                    if (splitSrcPins[pinItr] == srcPins[0]) //Do not max out DSA on src Port
                        continue;
                    
                    if (numPins == 2)
                    {
                        if (splitSrcPins[pinItr] == srcPins[1]) //Do not max out DSA on Port under test
                            continue;                              
                          
                    }                         
  
                    int rfport = GetChanFromPinM(splitSrcPins[pinItr]);
                    RFDIAG.SetMuxOutputDSA( brickNum, muxModuleNum, rfport, 31.5); 
                    RFMUX_TRACE_COUT << " RFDIAG.SetMuxOutputDSA(" << brickNum << ", " << muxModuleNum << ", " << rfport << ", 31.5);" << endl;

                }
            }
        }
                

        UnsignedS samples = ms.samples;
        int numUTPs(0);
        adjustCaptureParams(srcLvl, msrLvl, numUTPs, samples, freq, ForceReflectedPath, results.levelType[rsltIdx] & TypedLevel::LevelNormalize, ms);

        double capTime((double)numUTPs * samples * ms.decimation / ms.converterRate);
        double timeoutTime(capTime * 1.5);

        RF.SetTimeout(timeoutTime);

        // MeasSetup doesn't change during a level sweep but numUTPs does
        if (prevUTPs != numUTPs) {
            if (ms.doDDC)
                RF.SetDigitizer(msrPins, ms.converterRate, ms.decimation, samples, ms.msbFilterFreq, RF_HIGH_PRECISION, numUTPs, RF_AVERAGE_UTP, 1u/*loops*/, ms.loOffset, RF_IF_FREQUENCY, ms.basebandFreq, false, false);
            else
                RF.SetDigitizer(msrPins, ms.converterRate, ms.decimation, samples, ms.msbFilterFreq, RF_HIGH_PRECISION, numUTPs, RF_AVERAGE_UTP, 1u/*loops*/, false/*low sampling*/);
        }
        if (prevUTPs != numUTPs || rsltIdx == 0 || results.msrLevel[rsltIdx-1] != msrLvl) {
            RF.SetMeasureUser(msrPins, ForceReflectedPath ? RF_REFLECTED : RF_SCALAR, msrLvl, freq, ms.loOffset, ms.ifFilterType, ms.ifFilterFreq, ms.diplexerFreq, perf);
            RF.Prepare();
            prevUTPs = numUTPs;
        }

        if (rsltIdx == 0)
        {
            RF.SetSource(splitSrcPins, srcLvlM1D, freqM1D, perf);
            ///////
            //SetMux Parameters, Max out the DSAs for port not being tested
            RFDIAG.SetRFSystem(RF_SYSTEM_REDDRAGON);
            RF_BRICK brickNum = RFDIAG.GetBrick( srcPins[0]);
            RF_MODULE muxModuleNum = RFDIAG.GetMuxModule( srcPins[0]);
            RFDIAG.SetRFSystem(RF_SYSTEM_RFMUX);
        
            //Max out the DSAs on the other src ports to improve isolation.
            for(int pinItr = 0; pinItr<numSplitPins; ++pinItr)
            {
                if (splitSrcPins[pinItr] == srcPins[0]) //Do not max out DSA on src Port
                    continue;

                    if (numPins == 2)
                    {
                        if (splitSrcPins[pinItr] == srcPins[1]) //Do not max out DSA on Port under test
                            continue;  
                    } 
                    
                int rfport = GetChanFromPinM(splitSrcPins[pinItr]);
                RFDIAG.SetMuxOutputDSA( brickNum, muxModuleNum, rfport, 31.5);
                RFMUX_TRACE_COUT << " RFDIAG.SetMuxOutputDSA(" << brickNum << ", " << muxModuleNum << ", " << rfport << ", 31.5);" << endl;
                
            }
            /////////
        }

        if (!rsltIdx)
            TIME.Wait(0.005);   // Seeing some 1st time through fails
        else
        TIME.Wait(DigiPotDelay);
        RF.Wait(msrPins);
        RF.StartMeasure(msrPins);

        getResults(srcPins, msrPins, rsltIdx, lbGain, ms, results, maxSrcLevelForFreq, numUTPs, freq, perf);

    } // end for (int rsltIdx = 0; rsltIdx < rsltIdxEnd; ++rsltIdx)
    

    // Set Measure to a safe level so the start of the next loop won't glitch it
    RF.SetMeasureUser(msrPins, ForceReflectedPath ? RF_REFLECTED : RF_SCALAR, +23_dBm, freq, ms.loOffset, ms.ifFilterType, ms.ifFilterFreq, ms.diplexerFreq, perf);
    
    // Kill source 
    RF.SetSource(splitSrcPins, -119, freq, perf);

    return;
}



// Measure starts >= Source.
// Sweep Source first.
// When get to a LevelNormalize in the Level List stop sweeping the Source and start sweeping Measure.
// Sweep Measure until it gets to the same level as the Source.
void RFMUXVerifyScalar::doLevelSweep(PinML srcPins, PinML msrPins, const DoubleList &freqList, int freqIdx, LevelList& levelList, const FloatS1D &lbGain, ResultsT &results, RFMUXCoverage* cfCoverage, double& maxSrcLvl, TempPlots& tempPlots, RFMUX::RFMUX_CAL_OBJECT *pCalObject, RF_PERFORMANCE perf, const MeasSetup& ms)
{
    int numPins(srcPins.GetNumPins());
    double freq(freqList[freqIdx]);

    // TODO: Replace with driver calls for maxLevel
    // Values from "RedDragon RDEXP - Specification-Rev0.00.docx"
    double maxSrcLevelForFreq(freq >= 6e9 ? 2 : freq < 4.2e9 ? 6 : 5);
    maxSrcLvl = maxSrcLevelForFreq;
    // On the first pass through the loop set the source to its maximum level
    if (IncludeMaxSrcLevel)
        levelList.updateSpecialLevel(maxSrcLevelForFreq, levelList.maxLevelIdx);

    // RD doesn't spec < -40dBm src < 600Mhz; having Cpk issues below -40dBm
    // Per Bill Reid e-mail 2/12/24 we need to take the Source down to -60dBm at least
    // Reflected path does not have a spec but it transitions from the upper to lower path by -10dBm
    double minSrcLevelForFreq(ForceReflectedPath ? -20 : freq < 600e6 ? -60 : -120);

    int prevUTPs(-1);
    int numLevels(levelList.size());
    int srcIdx(0);
    int msrIdx(0);
    int maxLevelState(0);
    // Only do a Measure sweep if Measure Level > maxSrcLevel
    bool srcSweep(levelList[0].level <= maxSrcLvl ^ bool(levelList[0].levelType & TypedLevel::LevelNormalize));
    int rsltIdxEnd(results.msrLevel.GetSize());
    bool outOfGain(false);
    for (int rsltIdx = 0; rsltIdx < rsltIdxEnd; ++rsltIdx)
    {
        // results fields not indexed by pin must be set before calling getResults()
        double msrLvl(levelList[msrIdx].level);

        // Measure runs out of gain at some point.  Stop sweeping measure after we hit that point.
        if (!outOfGain && rsltIdx > 0)
            outOfGain = msrOutOfGain(numPins, results, rsltIdx);

        double minMsrLevelForFreq(outOfGain ? results.msrLevel[rsltIdx-1] : minSrcLevelForFreq);
        if (msrLvl < minMsrLevelForFreq)
            msrLvl = minMsrLevelForFreq;
        results.msrLevel [rsltIdx] = msrLvl;
        results.levelType[rsltIdx] = srcSweep ? levelList[srcIdx].levelType : levelList[msrIdx].levelType;
        results.srcSweep [rsltIdx] = srcSweep;
 
        double srcLvl(levelList[srcIdx].level);
        if (srcLvl > maxSrcLevelForFreq) {
            srcLvl = maxSrcLevelForFreq;
            maxLevelState = 1;
        }

        if (srcLvl < minSrcLevelForFreq)
            srcLvl = minSrcLevelForFreq;

        // Need to insert a normalization point at the last level >= maxSrcLevel (but not the very top)
        // Problem: can't just look ahead because next level may be > maxSrcLevel and get changed --> spurious normalize --> messed up src+msr indices
        if (msrLvl > maxSrcLevelForFreq) {
            maxLevelState = 1;
        }
        if (maxLevelState >= 0 &&
            (srcSweep
             ? srcLvl <= maxSrcLevelForFreq
             // Handle case where Measure level steps over maxSrcLevel
             : msrLvl <= maxSrcLevelForFreq || msrIdx+1 < numLevels && levelList[msrIdx+1].level < maxSrcLevelForFreq)
            ) {
            maxLevelState = -1;
            // srcSweep is only false if Measure level started higher than Source -> need to normalize
            if (!srcSweep)
                // Previous level was maxSrcLevel
                results.levelType[rsltIdx] |= TypedLevel::LevelNormalize;
        }
        results.srcLevel[rsltIdx]  = srcLvl;

        if (srcSweep) {
            if (results.levelType[rsltIdx] & TypedLevel::LevelNormalize || srcIdx == numLevels-1) {
                srcSweep = false;
                ++msrIdx;
            } else {
                ++srcIdx;
            }
        } else {
            if (results.levelType[rsltIdx] & TypedLevel::LevelNormalize) {
                srcSweep = true;
                ++srcIdx;
            } else {
                ++msrIdx;
            }
        }

        for (int pinIdx(0); pinIdx < numPins; ++pinIdx)
            results.measPow[pinIdx][rsltIdx] = NAN;

        // Used to use FloatM1D msrLvl(srcLvl + lbGain) but that made the programmed measure level unknown.
        // Fudge measured values up by lbGain later to account for it instead.

        // MaxLevel moves with frequency --> may be at a level also on the normal frequency grid --> duplicate level entry
        // (which we need for frequencies where maxLevel is not on the frequency grid --> can't just get rid of it)
        if (rsltIdx > 0 && results.msrLevel[rsltIdx-1] == msrLvl && results.srcLevel[rsltIdx-1] == srcLvl) {
            // Copy over previously measured results
            results.copyLevel(rsltIdx, rsltIdx-1);
            continue;
        }

        // Set source first since level will go down - unless we are on the first loop
        if (rsltIdx > 0)
            if (results.srcLevel[rsltIdx-1] != srcLvl) // Only re-program Source if it's actually changing
                RF.SetSource(srcPins, srcLvl, freq, perf);

        UnsignedS samples = ms.samples;
        int numUTPs(0);
        adjustCaptureParams(srcLvl, msrLvl, numUTPs, samples, freq, ForceReflectedPath, results.levelType[rsltIdx] & TypedLevel::LevelNormalize, ms);

        double capTime((double)numUTPs * samples * ms.decimation / ms.converterRate);
        double timeoutTime(capTime * 1.5);

        RF.SetTimeout(timeoutTime);

        // MeasSetup doesn't change during a level sweep but numUTPs does
        if (prevUTPs != numUTPs) {
            if (ms.doDDC)
                RF.SetDigitizer(msrPins, ms.converterRate, ms.decimation, samples, ms.msbFilterFreq, RF_HIGH_PRECISION, numUTPs, RF_AVERAGE_UTP, 1u/*loops*/, ms.loOffset, RF_IF_FREQUENCY, ms.basebandFreq, false, false);
            else
                RF.SetDigitizer(msrPins, ms.converterRate, ms.decimation, samples, ms.msbFilterFreq, RF_HIGH_PRECISION, numUTPs, RF_AVERAGE_UTP, 1u/*loops*/, false/*low sampling*/);
        }
        if (prevUTPs != numUTPs || rsltIdx == 0 || results.msrLevel[rsltIdx-1] != msrLvl) {
            RF.SetMeasureUser(msrPins, ForceReflectedPath ? RF_REFLECTED : RF_SCALAR, msrLvl, freq, ms.loOffset, ms.ifFilterType, ms.ifFilterFreq, ms.diplexerFreq, perf);
//            RF.SetMeasureUser(msrPins, ForceReflectedPath ? RF_REFLECTED : RF_SCALAR, maxMsrLevel, freq, ms.loOffset, ms.bandwidth, perf);    // Try exercising the "bandwidth" version rather than setting FCs explicitly

            RF.Prepare();
            prevUTPs = numUTPs;
        }

        if (rsltIdx == 0)
            RF.SetSource(srcPins, srcLvl, freq, perf);

        if (!rsltIdx)
            TIME.Wait(0.005);   // Seeing some 1st time through fails
        else
        TIME.Wait(DigiPotDelay);
        RF.Wait(msrPins);
        RF.StartMeasure(msrPins);

        if (GetCalFactorCoverage) {
            cfCoverage->markCurrentState(srcPins, UTL::RFSetupModeS1D(numPins, RF_SOURCE_CW));
            cfCoverage->markCurrentState(msrPins, UTL::RFSetupModeS1D(numPins, RF_MEASURE));
        }

        getResults(srcPins, msrPins, rsltIdx, lbGain, ms, results, maxSrcLevelForFreq, numUTPs, freq, perf);

            // Datalog loopback which can determine if this capture was bad so GDT can break at a useful point
                datalogOne(srcPins, msrPins, freq, freqIdx, rsltIdx, results,
                   ms, srcSweep, maxSrcLevelForFreq, tempPlots, pCalObject, &levelList, perf);
    } // end for (int rsltIdx = 0; rsltIdx < rsltIdxEnd; ++rsltIdx)
    

    // Set Measure to a safe level so the start of the next loop won't glitch it
    RF.SetMeasureUser(msrPins, ForceReflectedPath ? RF_REFLECTED : RF_SCALAR, +23_dBm, freq, ms.loOffset, ms.ifFilterType, ms.ifFilterFreq, ms.diplexerFreq, perf);
    
    // Kill source 
    RF.SetSource(srcPins, -119, freq, perf);

    return;
}


RFMUXBase::Limit_struct RFMUXVerifyScalar::getRSSTolerances(double freq, double level, bool splitMode)
{
    float srcTol = RFMUXBase::RFMUXSourceVerifyGetTolerance(true, freq, level, splitMode/*PortEXP splitMode*/);
    RFMUXBase::Limit_struct msrLims = RFMUXBase::ScalarVerifyGetTolerance(freq, level);
    // Convert dB to linear uncertainty
    double srcUnc(pow(10, srcTol / 20) - 1);
    double msrUnc(pow(10, msrLims.dlogHiLimS / 20) - 1);
    RFMUXBase::Limit_struct lims;
    lims.dlogConditionS = NAN;
    lims.dlogTargetS = 0;
    lims.dlogLoLimS = 20*log10(1 - sqrt(srcUnc*srcUnc + msrUnc*msrUnc));
    lims.dlogHiLimS = 20*log10(1 + sqrt(srcUnc*srcUnc + msrUnc*msrUnc));
    return lims;
}

RFMUXBase::Limit_struct RFMUXVerifyScalar::getSrcTolerance(double freq, double level, bool splitMode)
{
    float srcTol = RFMUXBase::RFMUXSourceVerifyGetTolerance(true, freq, level, splitMode/*PortEXP splitMode*/);
    RFMUXBase::Limit_struct lims;
    lims.dlogConditionS = NAN;
    lims.dlogTargetS = 0;
    lims.dlogLoLimS = -srcTol;
    lims.dlogHiLimS = +srcTol;
    return lims;
}


void RFMUXVerifyScalar::datalogOne(PinML srcPins, PinML msrPins, double freq, int freqIdx, int rsltIdx, ResultsT &results, const MeasSetup& ms, bool srcSweep, double maxSrcLvl, TempPlots& tempPlots, RFMUX::RFMUX_CAL_OBJECT *pCalObject, Plottable::LevelList *levelList, RF_PERFORMANCE perf)
{
    // FFFs have resolution of 1MHz.  Will have to be close enough if user specifies frequencies not on 1MHz grid.
    int freqId(floor(freq*1e-6+0.5)); // 4 digit freq not shifted
    LinSnr linSnr(perf == RF_PERFORMANCE_HIGH_LINEARITY ? Lin : Snr);
    int catIdx(keyMap[KEY(Loop, linSnr, Error, ms.filterComboIdx+1)]);
    const TstIdCategoryInfo &errSInfo(  categoryInfo[catIdx]);
    const TstIdCategoryInfo &capSNRInfo(categoryInfo[catIdx+1]);

    int numPins(msrPins.GetNumPins());
    for (int pinIdx(0); pinIdx < numPins; ++pinIdx)
    {
        double result(results.measPow[pinIdx][rsltIdx]);
        if (result != result) // Check for NaN
            return; // NaN --> nothing to datalog
        // Prevent duplicate testIDs (and datalogging same info multiple times)
        // Easy if don't need to datalog both normalization measurements
        if (rsltIdx > 0
            && results.srcLevel[rsltIdx-1] == results.srcLevel[rsltIdx]
            && results.msrLevel[rsltIdx-1] == results.msrLevel[rsltIdx]) {
            return; // Duplicate level - don't datalog twice
        }

        int commentChan(GetChanFromPinM(!srcSweep ? srcPins[pinIdx] : msrPins[pinIdx]));
        const char* otherChan(!srcSweep ? "srcCh " : "msrCh ");

        std::stringstream errS;
        errS << errSInfo.testName << otherChan;
        std::stringstream cSNR;
        cSNR << capSNRInfo.testName << otherChan;

        std::stringstream commentStr;
        commentStr << commentChan << " " << std::setw(4) << freqId << "MHz"
                   << " Src " << std::setw(7) << std::fixed << std::setprecision(2) << results.srcLevel[rsltIdx]
                   << " Msr " << std::setw(6) << results.msrLevel[rsltIdx];
//                   << " ADC_Fs " << std::setw(12) << std::setprecision(6) << ms.converterRate << " Deci " << std::setw(4) << ms.decimation << " Samples " << std::setw(10) << ms.samples << "\n";

        RFMUXBase::Limit_struct lims(getRSSTolerances(freq, results.srcLevel[rsltIdx], false /*PortEXP splitMode*/));

        std::stringstream expDlog;
        if (ExpandedDatalog)
            expDlog << " CalRF " << std::fixed << std::setw(6) << std::setprecision(2) << results.calFactRF[pinIdx][rsltIdx] << " IF " << std::setw(5) << std::setprecision(2) << results.calFactIF[pinIdx][rsltIdx] << " Path " << results.msrPath[pinIdx][rsltIdx] << " DSAs DUT " << std::setw(5) << results.msrDutDsa[pinIdx][rsltIdx] << " Vect " << std::setw(5) << results.msrVectorDsa[pinIdx][rsltIdx] << " IF " << std::setw(5) << results.msrIfDsa[pinIdx][rsltIdx] << " Src Path " << results.srcPath[pinIdx][rsltIdx] << " DSAs DUT " << std::setw(5) << results.srcDutDsa[pinIdx][rsltIdx] << " PortIn " << std::setw(5) << results.portInDsa[pinIdx][rsltIdx] << " MuxOut " << std::setw(5) << results.muxOutDsa[pinIdx][rsltIdx] << " MuxIn " << std::setw(5) << results.muxInDsa[pinIdx][rsltIdx] << " Gen " << std::setw(6) << results.genLevel[pinIdx][rsltIdx];

        double measPow(results.measPow[pinIdx][rsltIdx]);
        double dlogValue(measPow - results.srcLevel[rsltIdx]);
        double level(srcSweep ? results.srcLevel[rsltIdx] : results.msrLevel[rsltIdx]);
        int lvlId(((srcSweep ? 0 : nLTIDs) + floor((level+errSInfo.levelOffset)*errSInfo.resScale) + errSInfo.startId)*10000); // Shift left 4 digits for freq
        int testId = freqId + lvlId;
        if (ExpandedDatalog)    
        {
            TaskPass &= pDatalogger->DLog(
                testId,
                srcSweep ? srcPins[pinIdx] : msrPins[pinIdx],
                dlogValue,
                lims.dlogTargetS,
                lims.dlogLoLimS*LimitScale,
                lims.dlogHiLimS*LimitScale,
                DLOG_SCALE_NONE,
                DLOG_UNIT_DB,
                (errS.str() + commentStr.str() + expDlog.str()).c_str(),
                2,
                STDF_RATIO_LINEAR);
        }
        if (DatalogCaptureSNR) {
            StringS perfString(perf == RF_PERFORMANCE_HIGH_LINEARITY ? "LIN" : "SNR");

            std::stringstream extraStr;
            extraStr << " RBW " << std::scientific << std::setw(3) << std::setprecision(0) << results.rbw[pinIdx][rsltIdx] << std::fixed;

            dlogValue = results.capSNR[pinIdx][rsltIdx];
            lvlId = ((srcSweep ? 0 : nLTIDs) + floor((level+capSNRInfo.levelOffset)*capSNRInfo.resScale) + capSNRInfo.startId)*10000;
            testId = freqId + lvlId;
            TaskPass &= pDatalogger->DLog(
                testId,
                srcSweep ? srcPins[pinIdx] : msrPins[pinIdx],
                dlogValue,
                80,
                30,
                250, // Too good an SNR and we are wasting capture time; have seen 85dB SNR with no averaging and > 200dB with 512UTPs at 8.5GHz
                DLOG_SCALE_NONE,
                DLOG_UNIT_DB,
                (cSNR.str() + commentStr.str() + extraStr.str()).c_str(),
                2,
                STDF_RATIO_LINEAR);
        }

        if (PlotTempDiff)
            tempPlots.recordTemperatures(results, pinIdx, rsltIdx, freq, freqIdx, pCalObject, levelList, ms);
    }
}


void RFMUXVerifyScalar::datalogLinearized(PinML srcPins, PinML msrPins, double freq, int freqIdx, const PinSegmentPoints& pinPoints, int testIdKey, bool isSrc, bool splitMode)
{
    // FFFs have resolution of 1MHz.  Will have to be close enough if user specifies frequencies not on 1MHz grid.
    int freqId(floor(freq*1e-6+0.5)); // 4 digit freq not shifted
    const TstIdCategoryInfo &errSInfo(  categoryInfo[testIdKey]);

    int numPins(srcPins.GetNumPins());
    int numPoints(pinPoints[0].size());

    for (int pinIdx(0); pinIdx < numPins; ++pinIdx)
    {
        int commentChan(GetChanFromPinM(!isSrc ? srcPins[pinIdx] : msrPins[pinIdx]));
        const char* otherChan(!isSrc ? "srcCh " : "msrCh ");
        
        if (splitMode && !isSrc)
            continue;
        std::stringstream errS;
        errS << errSInfo.testName << otherChan;
        const SegmentPoints& points(pinPoints[pinIdx]);

        for (int ptIdx = 0; ptIdx < numPoints; ++ptIdx) {
            double result(points[ptIdx].normError);
            if (result != result) // Check for NaN
                continue; // NaN --> nothing to datalog
            // Prevent duplicate testIDs (and datalogging same info multiple times)
            if (ptIdx > 0
                && points[ptIdx-1].normError == result) {
                continue; // Duplicate level - don't datalog twice
            }

            double srcLevel(points[ptIdx].srcLevel);
            double msrLevel(points[ptIdx].msrLevel);
            std::stringstream commentStr;
            commentStr << commentChan << " " << std::setw(4) << freqId << "MHz"
                       << " Src " << std::setw(7) << std::fixed << std::setprecision(2) << srcLevel
                       << " Msr " << std::setw(6) << msrLevel;

            double dlogValue(points[ptIdx].normError);

            double level(isSrc ? srcLevel : msrLevel);
            RFMUXBase::Limit_struct lims(isSrc ? getSrcTolerance(freq, level, splitMode) : RFMUXBase::ScalarVerifyGetTolerance(freq, level));
            int lvlId((floor((level+errSInfo.levelOffset)*100) + errSInfo.startId)*10000); // Shift left 4 digits for freq
            int testId = freqId + lvlId;
            TaskPass &= pDatalogger->DLog(
                    testId,
                    isSrc ? srcPins[pinIdx] : msrPins[pinIdx],
                    dlogValue,
                    lims.dlogTargetS,
                    lims.dlogLoLimS*LimitScale,
                    lims.dlogHiLimS*LimitScale,
                    DLOG_SCALE_NONE,
                    DLOG_UNIT_DB,
                    (errS.str() + commentStr.str()).c_str(),
                    2,
                    STDF_RATIO_LINEAR);
        }
    }
}


void RFMUXVerifyScalar::plotLinearizedError(double freq, LevelList& levelList, const PinSegmentPoints& linearized, PlotTable& plotTable, bool isSrc)
{
    int freqIdx(plotTable.findFreqIdx(freq));
    if (freqIdx < 0) {
        std::cout << "Verify Scalar: PlotLinearizedError: Frequency lookup error for " << std::setprecision(6) << std::setw(11) << freq << "\n";
        return;
    }
    int numPins(linearized.size());
    for (int pinIdx(0); pinIdx < numPins; ++pinIdx)
    {
        const SegmentPoints& seg(linearized[pinIdx]);
        int numPoints(seg.size());

        int pltIdx(0);
        int levelIdx(0);
        // Plotting
        for (int segIdx(0); segIdx < numPoints; ++segIdx)
        {
            const SegmentPoint& segPt(seg[segIdx]);
            double segLevel(isSrc ? segPt.srcLevel : segPt.msrLevel);
            double pltLevel(plotTable.level(pltIdx));
            // plot table levels do NOT include maxLevel
            if (segLevel == pltLevel) {
                // Easy case: levels match
                plotTable.access(pinIdx, freqIdx, pltIdx) = segLevel + segPt.normError;
                ++pltIdx;
                continue;
            }

            if (pltLevel > segLevel) {
                // Level > MaxSrcLevel --> segLevel is maxed out
                plotTable.access(pinIdx, freqIdx, pltIdx) = NAN;
                ++pltIdx;
            }

            TypedLevel& typedLevel(levelList[levelIdx]);
            double listLevel(typedLevel.level);
            for ( ; levelList[levelIdx].level > segLevel; ++levelIdx) { }

            if (levelList[levelIdx].level == segLevel) {
                // Plot maxLevel separately
                if (levelList[levelIdx].levelType & TypedLevel::SrcMaxLevel) {
                    plotTable.setMaxSrcLvl(freqIdx, segLevel);
                    plotTable.setMaxSrcPow(pinIdx, freqIdx, segLevel + segPt.normError);
                    ++levelIdx;
                }
            }

            // If we get here it's probably a duplicate
        }
    }
}


// The parameter is commented out to avoid compiler warnings re: unused args.
void RFMUXVerifyScalar::TaskCleanup(bool /*is_reset*/) // Cleanup hardware setup
{
    RFMUX_TRACE("RFMUXVerifyScalar::TaskCleanup", "ENTER");

    // Undo your hardware cleanup here. This function will be called in case of a user reset.

    RFMUX_TRACE("SystemDelays", "ENABLED");
    TIME.EnableSystemDelays();
        
    pRFMUXCalObj->LoadEngineeringCalMode(RF_ENG_CAL_SERIAL);  


    RFMUX_TRACE("RFMUXVerifyScalar::TaskCleanup", "EXIT");
}

void RFMUXVerifyScalar::UpdateCharParams() // Used to update Char parameters
{
    RFMUX_TRACE("RFMUXVerifyScalar::UpdateCharParams", "ENTER");

    // This function is called when the characterization parameters are
    // modified and should be used to validate the input values for the
    // characterization parameters.
    // Expect upper/lower limits to be checked by CharParam code
    if (FreqStop < FreqStart)
        FreqStop = FreqStart;
    if (LevelStop > LevelStart)
        LevelStop = LevelStart;

    RFMUX_TRACE("RFMUXVerifyScalar::UpdateCharParams", "EXIT");
}

UDSTASK_CLASS(RFMUXVerifyScalar)
