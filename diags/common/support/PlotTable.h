/* @file PlotTable.h
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2023, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Matt Begg                 08/13/2023          Created.
 */

#pragma once
#include "multiplot.h"
#include <cosmos/cosmlib/exception/Exceptions.h>

namespace UTL {
    class PinM;
    class PinML;
}

namespace Plottable {
    // Lines are drawn point to point for AdditionalTrace, suitable for limits or levels which vary by frequency
    struct AdditionalPoint {
        AdditionalPoint() { }
        AdditionalPoint(double frq, double lvl, double meas) : freq(frq), level(lvl), measured(meas) { }
        void set(double frq, double lvl, double meas) { freq = frq; level = lvl; measured = meas; }
        double  freq;
        double  level;
        double  measured;   // May contain NaN to prevent this point from being connected to the next (e.g. separate high limit from low limit)
    };

    struct AdditionalTrace {
        int pinIdx;         // < 0 --> shared across all pins (limits)
        std::string traceName;
//        std::string traceColor;
//        std::string traceWidth;
        std::vector<AdditionalPoint> trace;
    };
    typedef std::vector <AdditionalTrace>  AdditionalTraces;
    typedef std::vector <AdditionalTrace*> AdditionalTracePtrs;

    // LevelLists - allow for "special" traces which change their level as a function of frequency
    struct TypedLevel {
        enum LevelType {
            Normal = 0x01,         // Does not move with frequency
            SrcMaxLevel = 0x02,
            LevelNormalize = 0x04,
            // RangeChangeAbove, RangeChangeBelow
        } levelType;
        double level;
        TypedLevel(void) {}
        TypedLevel(LevelType lt, double lvl) : levelType(lt), level(lvl) { }
    };
    TypedLevel::LevelType operator|(TypedLevel::LevelType a, TypedLevel::LevelType b);
    TypedLevel::LevelType operator&(TypedLevel::LevelType a, TypedLevel::LevelType b);
    TypedLevel::LevelType operator|=(TypedLevel::LevelType& a, TypedLevel::LevelType b);
    TypedLevel::LevelType operator&=(TypedLevel::LevelType& a, TypedLevel::LevelType b);
    typedef std::vector<TypedLevel> TypedLevels;

    struct LevelList {
        TypedLevels typedLevels;
        // Special values in list which can move around with frequency
        int         maxLevelIdx = -1;
        void updateSpecialLevel(double newLevel, int& currIdx);
        int size() const { return typedLevels.size(); }
        TypedLevel& operator[](int idx) { return typedLevels[idx]; }
        const TypedLevel& operator[](int idx) const { return typedLevels[idx]; }
        int getLevelIdx(double level) const {
            int numLevels(typedLevels.size());
            int levelCount(0);
            for (int idx(0); idx < numLevels; ++idx)
                if (typedLevels[idx].level == level)
                    return levelCount;
                else if (typedLevels[idx].levelType & TypedLevel::LevelType::Normal)
                    ++levelCount;
            COSMOS_USER_THROW(LTXC::Cosmos::OutOfBounds, "PlotTable::LevelList::getLevelIdx() did not find the requested level", "");
            return 0;
        }
    };

    AdditionalTraces* getAdditionalTraces(int numPins, std::string name, int numPoints);

    // PlotTable:
    // Goal is to accumulate data in a format which is easy to plot for
    // Error vs Frequency, Error vs Level, Level vs Freq, differential
    // non-linearity
    class PlotTable {
      public:
        typedef std::vector<double> DoubleList;
        PlotTable(UTL::PinML srcPins, UTL::PinML msrPins, DoubleList &freqList, LevelList &levelList, AdditionalTraces* additionalTraces, std::string tracePrefix = "");
        PlotTable(const PlotTable& pt); // copy ctor
        ~PlotTable();
        PlotTable(PlotTable&& pt) = delete; // move ctor
        PlotTable& operator=(const PlotTable&) = delete;    // const members --> can't assign to or move to
        PlotTable& operator=(const PlotTable&&) = delete;

        double& access(int pinIdx, int freqIdx, int lvlIdx);
        void saveFileFreq(const char* filename, int pinIdx, bool adjustLevelsAboveMaxSrcLevel);
        void saveFileLevel(const char* filename, int pinIdx, bool plotLevelErr);
        void saveFileAdditional(const char* filename, int pinIdx, const AdditionalTrace& trace);
        void plotMaxSrcLevel(MultiplotScalarParameters& plt, int traceNum, bool plotErr, std::string tracePrefix);
        void plotLevelVsFreq(const char* titleBase, const char* filenameBase, bool adjustLevelsAboveMaxSrcLevel, bool includeMaxSrcLevel);
        // Plot array of PlotTables, such as where each PlotTable comes from a different FC and therefore has different frequency ranges
        static void plotLevelVsFreq(std::vector<PlotTable> plotTables, const char* titleBase, const char* filenameBase, bool adjustLevelsAboveMaxSrcLevel, bool includeMaxSrcLevel);
        void plotLevelErrVsFreq(const AdditionalTraces& limitLines, const char* titleBase, const char* filenameBase, bool adjustLevelsAboveMaxSrcLevel = false, bool includeMaxSrcLevel = false);
        static void plotLevelErrVsFreq(std::vector<PlotTable> plotTables, const AdditionalTraces& limitLines, const char* titleBase, const char* filenameBase, bool adjustLevelsAboveMaxSrcLevel = false, bool includeMaxSrcLevel = false);
        void plotLinearityVsLevel(const AdditionalTraces* limitLines, const char* titleBase, const char* filenameBase, bool plotLevelErr, const char* yLabel);
        static void plotLinearityVsLevel(std::vector<PlotTable> plotTables, const AdditionalTraces* limitLines, const char* titleBase, const char* filenameBase, bool plotLevelErr, const char* yLabel);
        void plotAdditionalTrace(const AdditionalTrace& trace, int pinIdx, int which, MultiplotScalarParameters& plot, int traceNum);
        // Adding the trace does NOT tranfer ownership - caller must allocate and release memory
        void addTracePtr(AdditionalTrace* trace) { _additionalTraces.push_back(trace); }
        void addTracePtrs(AdditionalTraces* traces) { for (AdditionalTrace& trace : *traces) addTracePtr(&trace); }
        void clearTracePtrs(void) { _additionalTraces.clear(); }
        void setMaxSrcLvl(int freqIdx, double maxSrcLvl) { _maxSrcLvl[freqIdx] = maxSrcLvl; }
        void setMaxSrcPow(int pinIdx, int freqIdx, double maxSrcPow) { _maxSrcPow[_numPins*pinIdx + freqIdx] = maxSrcPow; }
        double getMaxSrcPow(int pinIdx, int freqIdx) const { return _maxSrcPow[_numPins*pinIdx + freqIdx]; }
        double getMaxSrcLvl(int freqIdx) const { return _maxSrcLvl[freqIdx]; }
        double freq(int idx) const { return _freqList[idx]; }
        double level(int idx) const { return _levelList[idx]; }
        int  numLevels() const { return _numLevels; }
        UTL::PinM srcPins(int idx) const { return _srcPins[idx]; }
        UTL::PinM msrPins(int idx) const { return _msrPins[idx]; }
        int findFreqIdx(double freq) const;

      private:
        // Rectangular Grid; may have NaN for some values
        const UTL::PinML _srcPins;
        const UTL::PinML _msrPins;
        const int        _numPins;
        const DoubleList _freqList;
        const int        _numFreqs;
        DoubleList       _levelList;
        DoubleList       _maxSrcLvl;    // MaxSrcLevel changes with frequency
        DoubleList       _maxSrcPow;    // Measured power for MaxSrcLevel [_numPins][_numFreqs]
        int              _numLevels;
        double*          _data; // [_numPins][_numFreqs][_numLevels]

        // Traces where the reference level changes vs freq (e.g. maxLevel, top/bottom of gain range)
        AdditionalTracePtrs _additionalTraces;
        const std::string   _tracePrefix;

        // UPDATE CTORs if new parameters are added
    };

    inline double& PlotTable::access(int pinIdx, int freqIdx, int lvlIdx)
    {
        if (pinIdx >= _numPins || pinIdx < 0)
            COSMOS_USER_THROW(LTXC::Cosmos::OutOfBounds, "PlotTable::access() called with bad pinIdx", "");
        if (freqIdx >= _numFreqs || freqIdx < 0)
            COSMOS_USER_THROW(LTXC::Cosmos::OutOfBounds, "PlotTable::access() called with bad freqIdx", "");
        if (lvlIdx >= _numLevels || lvlIdx < 0)
            COSMOS_USER_THROW(LTXC::Cosmos::OutOfBounds, "PlotTable::access() called with bad lvlIdx", "");
        return _data[pinIdx*_numFreqs*_numLevels + freqIdx*_numLevels + lvlIdx];
    }
}
