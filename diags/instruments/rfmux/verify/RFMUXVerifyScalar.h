/*
 * @file RFMUXVerifyScalar.h
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2023-2024 Cohu, Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Matt Begg                 05/22/2023          Created.
 *
 */

#pragma once

#include "../RFMUXBase.h"
#include "PlotTable.h"          // PlotTable, AdditionalTrace, TypedLevel, LevelList

typedef std::vector<double> DoubleList;
struct TempPlots;

typedef EnumS2D<RF_RCV_PATH> RFRcvPathS2D;
typedef EnumS2D<RF_SRC_PATH> RFSrcPathS2D;
typedef EnumS1D<Plottable::TypedLevel::LevelType> LevelTypeS1D;

struct ResultsT {
    ResultsT(int numPins, int numResults) :
        msrLevel    (         numResults),
        srcLevel    (         numResults),
        levelType   (         numResults),
        srcSweep    (         numResults),
        measPow     (numPins, numResults),
        digUsage    (numPins, numResults),
        calFactRF   (numPins, numResults),
        calFactIF   (numPins, numResults),
        capSNR      (numPins, numResults),
        rbw         (numPins, numResults),
        msrPath     (numPins, numResults),
        srcPath     (numPins, numResults),
        msrDutDsa   (numPins, numResults),
        msrVectorDsa(numPins, numResults),
        msrIfDsa    (numPins, numResults),
        msbDsa      (numPins, numResults),
        srcDutDsa   (numPins, numResults),
        portInDsa   (numPins, numResults),
        muxOutDsa   (numPins, numResults),
        muxInDsa    (numPins, numResults),
        genLevel    (numPins, numResults)
    { }

    void copyLevel(int levelIdxTo, int levelIdxFrom) {
        int numPins(measPow.GetSize(2));
        for (int pinIdx(0); pinIdx < numPins; ++pinIdx) {
            measPow     [pinIdx][levelIdxTo] = measPow      [pinIdx][levelIdxFrom];
            digUsage    [pinIdx][levelIdxTo] = digUsage     [pinIdx][levelIdxFrom];
            calFactRF   [pinIdx][levelIdxTo] = calFactRF    [pinIdx][levelIdxFrom];
            calFactIF   [pinIdx][levelIdxTo] = calFactIF    [pinIdx][levelIdxFrom];
            capSNR      [pinIdx][levelIdxTo] = capSNR       [pinIdx][levelIdxFrom];
            rbw         [pinIdx][levelIdxTo] = rbw          [pinIdx][levelIdxFrom];
            msrPath     [pinIdx][levelIdxTo] = msrPath      [pinIdx][levelIdxFrom];
            srcPath     [pinIdx][levelIdxTo] = srcPath      [pinIdx][levelIdxFrom];
            msrDutDsa   [pinIdx][levelIdxTo] = msrDutDsa    [pinIdx][levelIdxFrom];
            msrVectorDsa[pinIdx][levelIdxTo] = msrVectorDsa [pinIdx][levelIdxFrom];
            msrIfDsa    [pinIdx][levelIdxTo] = msrIfDsa     [pinIdx][levelIdxFrom];
            msbDsa      [pinIdx][levelIdxTo] = msbDsa       [pinIdx][levelIdxFrom];
            srcDutDsa   [pinIdx][levelIdxTo] = srcDutDsa    [pinIdx][levelIdxFrom];
            portInDsa   [pinIdx][levelIdxTo] = muxInDsa     [pinIdx][levelIdxFrom];
            muxOutDsa   [pinIdx][levelIdxTo] = muxOutDsa    [pinIdx][levelIdxFrom];
            muxInDsa    [pinIdx][levelIdxTo] = muxInDsa     [pinIdx][levelIdxFrom];
            genLevel    [pinIdx][levelIdxTo] = genLevel     [pinIdx][levelIdxFrom];
        }
    }
    FloatS1D msrLevel;
    FloatS1D srcLevel;
    LevelTypeS1D levelType;
    BoolS1D  srcSweep;
    FloatS2D measPow;
    FloatS2D digUsage;
    FloatS2D calFactRF;
    FloatS2D calFactIF;
    FloatS2D capSNR;
    FloatS2D rbw;
    RFRcvPathS2D msrPath;
    RFSrcPathS2D srcPath;
    FloatS2D msrDutDsa;
    FloatS2D msrVectorDsa;
    FloatS2D msrIfDsa;
    FloatS2D msbDsa;
    FloatS2D srcDutDsa;
    FloatS2D portInDsa;
    FloatS2D muxOutDsa;
    FloatS2D muxInDsa;
    FloatS2D genLevel;
};


struct MeasSetup {
    double freqStart;
    double freqStop;
    double bandwidth;
    double loOffset;
    bool   doDDC;
    double basebandFreq;
    RF_FILTER_TYPE ifFilterType;
    double ifFilterFreq;
    double msbFilterFreq;
    double diplexerFreq;
    double converterRate;
    unsigned decimation;
    unsigned samples;
    int filterComboIdx;
};


struct SegmentPoint;
typedef std::vector<SegmentPoint> SegmentPoints;
typedef std::vector<SegmentPoints> PinSegmentPoints;
struct Segment;
typedef std::vector<Segment> Segments;


class RFMUXVerifyScalar;

class LevelFreqLimitsTable {
  public:
    LevelFreqLimitsTable() : _prefix(nullptr), _levelMult(0), _rfmb(nullptr) { }
    void buildTable(const char* prefix, const std::vector<double>& levels, const std::vector<double>& freqs, RFMUXBase* rfmb);
    RFMUXBase::Limit_struct getLimits(double level, double freq) const;
  private:
    int findLevelIdx(double level) const;
    int findFreqIdx(double freq) const;
    RFMUXBase::Limit_struct& accessLimit(int levelIdx, int freqIdx) { return _limits[levelIdx*_levelMult+freqIdx]; }
    const RFMUXBase::Limit_struct& accessLimit(int levelIdx, int freqIdx) const { return _limits[levelIdx*_levelMult+freqIdx]; }
    const char* _prefix;
    std::vector<double> _levels;
    std::vector<double> _freqs;
    int _levelMult;
    std::vector<RFMUXBase::Limit_struct> _limits;
    RFMUXBase *_rfmb;
};


class RFMUXVerifyScalar : public RFMUXBase
{

public:
    RFMUXVerifyScalar();
//    Limit_struct GetLimits(const StringS& limitName) { return RFMUXBase::GetLimits(limitName); }

    typedef CFCoverage::CalFactorCoverage<RFMUX::RFMUX_CAL_OBJECT> RFMUXCoverage;

private:

    // Characterization Parameter Variable Declarations
    IntS   SelectedPerformanceMode;
    IntS   SelectedFilterCombo;
    FloatS FreqStart;
    FloatS FreqStop;
    FloatS FreqStep;
    FloatS LevelStart;
    FloatS LevelStop;
    FloatS LevelStep;
    FloatS LevelReference;      // Where power sensor is measured, top normalization level
    IntS   UsePowerSensor;      // 0 = normalize to whatever we get at LevelReference
    BoolS  UseGPP;
    BoolS  IncludeMaxSrcLevel;  // Add Max Source Level
    BoolS  IncludeMaxMsrLevel;  // Add Max Measure Level
    BoolS  PlotLevelFreq;       // Frequency Response Plots
    BoolS  PlotLevelError;      // Frequency Response Plots
    BoolS  PlotLinearityError;  // Level Linearity Response Plots
    BoolS  PlotTempDiff;        // Difference in temperature between cal time and now
    BoolS  GetCalFactorCoverage;
    BoolS  SerialExecutionMode; // RF_ENG_CAL_SERIAL or RF_ENG_CAL_PARALLEL
    BoolS  MeasNoiseFloorSensor;// To confirm that we have a decent SNR at Sensor
    BoolS  MeasNoiseFloorMeasure;// Check against SVM specs
    BoolS  MeasNoiseFloorSource;// Check against SVM specs
    BoolS  MeasLevelErrors;  // Check against SVM specs (main loop)
    BoolS  DatalogCaptureSNR;   // Record SNR of captures in main loop (can we expect stable measurements?)
    BoolS  ForceReflectedPath;  // To exercise Measure Reflected gain table
    FloatS LimitScale;          // Scale certain limits up or down
    BoolS  DiffLevelsSplit;     // Wheather to test all split ports at same levels or different levels
    
    BoolS RunScalarVrf;
    BoolS RunSourceSplitVrf;

    
    LevelFreqLimitsTable srcSnrLims;    // From Source SVM
    LevelFreqLimitsTable msrNoiseLims;  // From Measure SVM

    void InitParams();               // Used to initialize Task data
    void TaskSetup();                // Hardware setup
    void DCVTaskExecute();           // Used to execute a Task
    void TaskCleanup(bool is_reset); // Cleanup hardware setup
    void UpdateCharParams();         // Used to update Char parameters

    void doScalarVerify();
    void doScalarSourceSplitVerify();
    void PortExpPinToRdBrick(PinM portExpPin, RF_BRICK& brick, RF_MODULE& module, unsigned& port);
    double getPortDutDsa(PinM portExpPin);
    double getPortIfDsa(PinM portExpPin);
    double getPortVectorDsa(PinM portExpPin);
    double getMsbDsa(PinM portExpPin);
    double getPortInDsa(PinM portExpPin);
    double getMuxOutDsa(PinM portExpPin);
    double getMuxInDsa(PinM portExpPin);
    void getResults(PinML srcPins, PinML msrPins, int rsltIdx, const FloatS1D &lbGain, const MeasSetup& ms, ResultsT& results, double maxSrcLevelForFreq, unsigned utps, double freq, RF_PERFORMANCE perf);
    void doSensorSweep(PinML pins, const DoubleList& freqList, FloatS3D& powerSensorReadings, Plottable::LevelList *levelList, RF_PERFORMANCE perf);
    void readNoise(PinML msrPins, const MeasSetup &ms, int fftbin, RF_PERFORMANCE perf, double freq, const FloatM1D& srcLevelM1D, const FloatM1D& msrLevelM1D, int numUTPs, FloatS1D& noise, FloatS1D& fundamental);
    void doMsrNoiseSweep(PinML pins, const DoubleList& freqList, Plottable::LevelList *levelList, RF_PERFORMANCE perf);
    void doSrcNoiseSweep(PinML srcPins, PinML msrPins, const DoubleList& freqList, Plottable::LevelList *levelList, RF_PERFORMANCE perf);
    void doLevelSweep(PinML srcPins, PinML msrPins, const DoubleList &freqList, int freqIdx, Plottable::LevelList& levelList, const FloatS1D &lbGain, ResultsT &results, RFMUXCoverage* cfCoverage, double &maxSrcLvl, TempPlots& tempPlots, RFMUX::RFMUX_CAL_OBJECT *pCalObject, RF_PERFORMANCE perf, const MeasSetup& ms);
    void doLevelSweepSplit(PinML splitSrcPins, PinML srcPins, PinML msrPins, const DoubleList &freqList, int freqIdx, Plottable::LevelList& levelList, const FloatS1D &lbGain, ResultsT &results, RFMUXCoverage* cfCoverage, double &maxSrcLvl, TempPlots& tempPlots, RFMUX::RFMUX_CAL_OBJECT *pCalObject, RF_PERFORMANCE perf, const MeasSetup& ms);
    void doSensorSweepSplit(PinML splitSrcPins, PinML pins, const DoubleList& freqList, FloatS3D& powerSensorReadings, Plottable::LevelList *levelList, RF_PERFORMANCE perf);

    RFMUXBase::Limit_struct getRSSTolerances(double freq, double level, bool splitMode);
    RFMUXBase::Limit_struct getSrcTolerance(double freq, double level, bool splitMode);
    // tstIdCategory allows multiple sets of measurements to use the 5+ digit TestId level field
    // OK to assign same Category number to levelLists which don't contain the same Levels
    // Fill in categoryOffset table as new enums are added
    void datalogOne(PinML dlogPins, PinML commentPins, double freq, int freqIdx, int rsltIdx, ResultsT &results, const MeasSetup& ms, bool srcSweep, double maxSrcLvl, TempPlots& tempPlots, RFMUX::RFMUX_CAL_OBJECT *pCalObject, Plottable::LevelList *levelList, RF_PERFORMANCE perf);
    void datalogLinearized(PinML dlogPins, PinML commentPins, double freq, int freqIdx, const PinSegmentPoints& points, int testIdKey, bool isSrc, bool splitMode);
    void plotLinearizedError(double freq, Plottable::LevelList& levelList, const PinSegmentPoints& linearized, Plottable::PlotTable& plotTable, bool isSrc);

    void buildFreqList(DoubleList &freqList, const TestFreqPortStructure &calStruct);
    void buildLevelList(Plottable::LevelList &levelList, int& numResults);
    void extractNormalized(double freq, int freqIdx, ResultsT &results, PinSegmentPoints& linearizedSrc, PinSegmentPoints& linearizedMsr, const FloatS3D& powerSensorReadings, RF_PERFORMANCE perf, double levelReference);
    void normalizeAcrossSegs(Segments &segs, double normError);
    FloatS1D getGenLevels(PinML portExpPins);

    const double maxMsrLevel = +23;
    const double minMsrLevel = -120;

};
