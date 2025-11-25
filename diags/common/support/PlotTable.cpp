/* @file PlotTable.cpp
 * @par  Package: RFMUX
 * @par  Project: RFMUX
 * @par  Copyright (c) 2023, Cohu,  Inc.
 *
 *        Author                    Date                Description of change
 *===========================================================================
 *@author Matt Begg                 08/13/2023          Created.
 */

#include "PlotTable.h"
#include "user/PinVars.h"       // PinML
#include <stdio.h>              // fopen()
#include <ostream>              // cout
#include <iomanip>              // std::setprecision
#include <math.h>               // NAN
#include <algorithm>            // std::sort
#include <sstream>              // std::stringstream
#include <string.h>             // memcpy()

using namespace UTL;

#ifndef STRINGIFY
// e.g. STRINGIFY() wraps the value of its argument (a macro) in "".  e.g. STRINGIFY(__LINE__) --> "41"
#define STRINGIFY(sss) STRINGIFY1(sss)
#define STRINGIFY1(sss) #sss
#endif


Plottable::TypedLevel::LevelType Plottable::operator|(Plottable::TypedLevel::LevelType a, Plottable::TypedLevel::LevelType b) { return (Plottable::TypedLevel::LevelType)((unsigned)a | (unsigned)b); }
Plottable::TypedLevel::LevelType Plottable::operator&(Plottable::TypedLevel::LevelType a, Plottable::TypedLevel::LevelType b) { return (Plottable::TypedLevel::LevelType)((unsigned)a & (unsigned)b); }
Plottable::TypedLevel::LevelType Plottable::operator|=(Plottable::TypedLevel::LevelType &a, Plottable::TypedLevel::LevelType b) { return a = (Plottable::TypedLevel::LevelType)((unsigned)a | (unsigned)b); }
Plottable::TypedLevel::LevelType Plottable::operator&=(Plottable::TypedLevel::LevelType &a, Plottable::TypedLevel::LevelType b) { return a = (Plottable::TypedLevel::LevelType)((unsigned)a & (unsigned)b); }


Plottable::PlotTable::PlotTable(PinML srcPins, PinML msrPins, DoubleList &freqList, LevelList &levelList, AdditionalTraces* additionalTraces, std::string tracePrefix) :
    _srcPins(srcPins), _msrPins(msrPins), _numPins(srcPins.GetNumPins()),
    _freqList(freqList), _numFreqs(freqList.size()), _maxSrcLvl(freqList.size()), _maxSrcPow(_numPins*_numFreqs, NAN),
    _data(nullptr), _tracePrefix(tracePrefix)
{
    for (const TypedLevel &tl : levelList.typedLevels) {
        if (tl.levelType == TypedLevel::SrcMaxLevel)
            continue;   // Can't handle levels which move as a function of frequency here
        _levelList.push_back(tl.level);
    }
    _numLevels = _levelList.size();

    int numElements(_numPins * _numFreqs * _numLevels);
    if (numElements) {
        _data = new double[numElements];
        for (int ppp = 0; ppp < _numPins; ++ppp)
            for (int fff = 0; fff < _numFreqs; ++fff)
                for (int lll = 0; lll < _numLevels; ++lll)
                    access(ppp, fff, lll) = NAN;
    }

    if (additionalTraces)
        for (AdditionalTrace& trace : *additionalTraces)
            _additionalTraces.push_back(&trace);
}

Plottable::PlotTable::PlotTable(const PlotTable& pt) :
    _srcPins(pt._srcPins), _msrPins(pt._msrPins), _numPins(pt._numPins),
    _freqList(pt._freqList), _numFreqs(pt._numFreqs), _levelList(pt._levelList),
    _maxSrcLvl(pt._maxSrcLvl), _maxSrcPow(pt._maxSrcPow),
    _numLevels(pt._numLevels), _data(nullptr),
    _additionalTraces(pt._additionalTraces), _tracePrefix(pt._tracePrefix)
{
    int numElements(_numPins * _numFreqs * _numLevels);
    if (numElements) {
        _data = new double[numElements];
        memcpy(_data, pt._data, numElements*sizeof(double));
    }
}


Plottable::PlotTable::~PlotTable()
{
    if(_data)
        delete [] _data;
}

// This file does not contain any "additionalTraces" in order to preserve the regular frequency/level grid.
// Plot the files for the additionalTraces separately on the same axes.
void Plottable::PlotTable::saveFileFreq(const char* filename, int pinIdx, bool adjustLevelsAboveMaxSrcLevel)
{
    FILE *file = fopen(filename, "w");
    if (!file) {
        std::cout << "Could not write file '" << filename << "'\n";
        return;
    }

    // Header Comment
    fprintf(file, "    Freq");
    for (int lll = 0; lll < _numLevels; ++lll)
        fprintf(file, " %7.2f", _levelList[lll]);
    fprintf(file, "\n");
    for (int fff = 0; fff < _numFreqs; ++fff) {
        double maxSrcLvl(_maxSrcLvl[fff]);
        fprintf(file, "%8.3f", _freqList[fff]*1e-6);
        for (int lll = 0; lll < _numLevels; ++lll) {
            double val(access(pinIdx, fff, lll));
            if (val == val) { // test for NaN
                if (adjustLevelsAboveMaxSrcLevel && _levelList[lll] > maxSrcLvl) {
                    val += maxSrcLvl; // Project the Source level up so we can see if Measure is working
                }
                fprintf(file, " %7.2f", val);
            } else {
                fprintf(file, "     nan");   // NaN does not print as width 7 --> messes up columns
            }
        }
        fprintf(file, "\n");
    }
    fclose(file);
}


namespace {
    struct LevelMeas {
        double level;
        double meas;
        void set(double l, double m) { level = l; meas = m; }
    };
    bool operator<(const LevelMeas& a, const LevelMeas& b) { return a.level < b.level; }
}

// This file has only 2 columns: programmed Level and measured Power, but _numFreqs data segments,
// so the levels can vary from frequency to frequency
void Plottable::PlotTable::saveFileLevel(const char* filename, int pinIdx, bool plotLevelErr)
{
    FILE *file = fopen(filename, "w");
    if (!file) {
        std::cout << "Could not write file '" << filename << "'\n";
        return;
    }

    // special traces must have one entry per frequency, if only NaN - do not use with Limits
    int numLevels(_numLevels);
    for (AdditionalTrace* trace : _additionalTraces)
        if (trace->pinIdx == pinIdx)
            ++numLevels;

    double msp(_maxSrcPow[0]);
    bool includeMaxLevel(msp == msp); // check for NaN
    if (includeMaxLevel)
        ++numLevels;
        
    std::vector<LevelMeas> sortedLevels(numLevels);

    // Header Comment
    fprintf(file, "  Level   Error\n");
    for (int fff = 0; fff < _numFreqs; ++fff) {

        int lll = 0;
        for ( ; lll < _numLevels; ++lll)
            sortedLevels[lll].set(_levelList[lll], access(pinIdx, fff, lll));

        double maxSrcPow(getMaxSrcPow(pinIdx, fff));
        if (maxSrcPow == maxSrcPow) { // check for NAN
            sortedLevels[lll].set(_maxSrcLvl[fff], maxSrcPow);
            ++lll;
        }

        for (AdditionalTrace* trace : _additionalTraces) {
            if (trace->pinIdx == pinIdx) {
                if (trace->trace[fff].freq != _freqList[fff]) {
                    std::cout << __FILE__ " " STRINGIFY(__LINE__) ": Frequency misalignment merging \"" << trace->traceName << "\" with measured data for file \"" << filename << "\"\n";
                    return;
                }
                sortedLevels[lll].set(trace->trace[fff].level, trace->trace[fff].measured);
                ++lll;
            }
        }

        // Sort
        std::sort(sortedLevels.begin(), sortedLevels.end());
        // Don't bother removing duplicates unless there is a problem

        // Write to file
        for (LevelMeas& lvl : sortedLevels) {
            double delta = lvl.meas;
            if (plotLevelErr)
                delta -= lvl.level;
            fprintf(file, "%7.2f %7.2f\n", lvl.level, delta);
        }
        fprintf(file, "\n\n"); // Skip to new section for each frequency
    }
    fclose(file);
}


void Plottable::PlotTable::saveFileAdditional(const char* filename, int pinIdx, const AdditionalTrace& trace)
{
    FILE *file = fopen(filename, "w");
    if (!file) {
        std::cout << "Could not write file '" << filename << "'\n";
        return;
    }

    // Header Comment
    fprintf(file, "Frequency  Level  Measured Error\n");
    for (const AdditionalPoint& point : trace.trace)
        fprintf(file, "%8.3f  %7.2f %7.2f  %7.2f\n",
                point.freq*1e-6, point.level, point.measured, point.measured - point.level);
    fclose(file);
}


void Plottable::PlotTable::plotAdditionalTrace(const AdditionalTrace& trace, int pinIdx, int which, MultiplotScalarParameters& plot, int traceNum)
{
    if (pinIdx != trace.pinIdx && trace.pinIdx >= 0)
        return;  // This pin does not belong on this plot

    std::stringstream fname;
    fname << "/tmp/VerifyScalarAdditional_P" << pinIdx << "_T" << traceNum << ".txt";
    saveFileAdditional(fname.str().c_str(), pinIdx, trace);

    int plotIdx = 0;    // Only have one set of axes right now
    switch (which) {
    case 0: // Measured vs Frequency
        plot.addTrace(plotIdx, fname.str(), 1/*Freq*/, 3/*Measured*/,
                      trace.traceName.c_str(), trace.traceName.c_str(),
                      Multiplot::ColumnType_Scalar, 1/*xScale: MHz*/);
        break;
    case 1: // Error vs Frequency
        plot.addTrace(plotIdx, fname.str(), 1/*Freq*/, 4/*Error*/,
                      trace.traceName.c_str(), trace.traceName.c_str(),
                      Multiplot::ColumnType_Scalar, 1/*xScale: MHz*/);
        break;
    case 2: // Error vs Level
        plot.addTrace(plotIdx, fname.str(), 2/*Level*/, 4/*Error*/,
                      trace.traceName.c_str(), trace.traceName.c_str(),
                      Multiplot::ColumnType_Scalar, 1/*xScale: MHz*/);
        break;
    }
}


void Plottable::PlotTable::plotMaxSrcLevel(MultiplotScalarParameters& plt, int traceNum, bool plotErr, std::string tracePrefix)
{
    AdditionalTrace maxSrcLevelTrace;
    for (int pinIdx = 0; pinIdx < _numPins; ++pinIdx) {
        maxSrcLevelTrace.pinIdx = pinIdx;
        maxSrcLevelTrace.traceName = tracePrefix + "Max Source Level";
        maxSrcLevelTrace.trace.resize(_numFreqs);
        for (int fff(0); fff < _numFreqs; ++fff) {
            double vvv = getMaxSrcPow(pinIdx, fff);
            if (plotErr)
                vvv -= _maxSrcLvl[fff];
            maxSrcLevelTrace.trace[fff] = AdditionalPoint(_freqList[fff], _maxSrcLvl[fff], vvv);
        }
        plotAdditionalTrace(maxSrcLevelTrace, pinIdx, 0/*which*/, plt, traceNum);
    }
}


void Plottable::PlotTable::plotLevelVsFreq(const char* titleBase, const char* filenameBase, bool adjustLevelsAboveMaxSrcLevel, bool includeMaxSrcLevel)
{
    int traceNum = 0;  // give files unique names
    for (int pinIdx = 0; pinIdx < _numPins; ++pinIdx) {
        std::stringstream fname;
        fname << filenameBase << _srcPins[pinIdx].GetName() << ".txt";
        saveFileFreq(fname.str().c_str(), pinIdx, adjustLevelsAboveMaxSrcLevel);
        int srcCh(_srcPins[pinIdx].GetSlotChannel()[SITE_1]);
        int msrCh(_msrPins[pinIdx].GetSlotChannel()[SITE_1]);
        std::stringstream titleSS;
        titleSS << titleBase << " Source Ch " << srcCh << " Measure Ch " << msrCh;
        MultiplotScalarParameters freqPower(titleSS.str(), "Frequency [MHz]", 0.0, 0.0, 0.0, "Measured Power [dBm]");
        for (int lvlIdx = 0; lvlIdx < _numLevels; ++lvlIdx) {
            // Prevent traces which are all NaN from showing up in Legend
            int iii(0);
            for ( ; iii < _numFreqs; ++iii) {
                double tmp(access(pinIdx, iii, lvlIdx));
                if (tmp == tmp)
                    break;
            }
            if (iii == _numFreqs)
                continue;

            std::stringstream traceLabel;
            traceLabel << _tracePrefix << std::fixed << std::setw(7) << std::setprecision(2) << _levelList[lvlIdx] << "dBm";
            freqPower.addTrace(0, fname.str(), 1/*Freq*/, lvlIdx+2/*column*/, traceLabel.str().c_str(), traceLabel.str().c_str(), Multiplot::ColumnType_Scalar, 1/*xScale: MHz*/);
        }

        if (includeMaxSrcLevel)
            plotMaxSrcLevel(freqPower, traceNum++, false/*plotErr*/, _tracePrefix);

        for (const AdditionalTrace* trace : _additionalTraces)
            plotAdditionalTrace(*trace, pinIdx, 0, freqPower, traceNum++);

        freqPower.plot();
    }
}


void Plottable::PlotTable::plotLevelVsFreq(std::vector<PlotTable> plotTables, const char* titleBase, const char* filenameBase, bool adjustLevelsAboveMaxSrcLevel, bool includeMaxSrcLevel)
{
    int traceNum = 0;  // give files unique names
    for (int pinIdx = 0; pinIdx < plotTables[0]._numPins; ++pinIdx) {
        // Assume all plot tables are for the same pins or don't care about the pins in the title
        int srcCh(plotTables[0]._srcPins[pinIdx].GetSlotChannel()[SITE_1]);
        int msrCh(plotTables[0]._msrPins[pinIdx].GetSlotChannel()[SITE_1]);

        std::stringstream titleSS;
        titleSS << titleBase << " Source Ch " << srcCh << " Measure Ch " << msrCh;
        MultiplotScalarParameters freqPower(titleSS.str(), "Frequency [MHz]", 0.0, 0.0, 0.0, "Measured Power [dBm]");

        int plotTableIdx(-1);
        for (PlotTable &ppp : plotTables) {
            ++plotTableIdx;

            if (!ppp._numFreqs)
                continue;       // Don't plot traces which don't have any points - they show up in the Legend

            std::stringstream fname;
            fname << filenameBase << ppp._srcPins[pinIdx].GetName() << "_" << plotTableIdx << ".txt";

            ppp.saveFileFreq(fname.str().c_str(), pinIdx, adjustLevelsAboveMaxSrcLevel);

            for (int lvlIdx = 0; lvlIdx < ppp._numLevels; ++lvlIdx) {
                // Prevent traces which are all NaN from showing up in Legend
                int iii(0);
                for ( ; iii < ppp._numFreqs; ++iii) {
                    double tmp(ppp.access(pinIdx, iii, lvlIdx));
                    if (tmp == tmp)
                        break;
                }
                if (iii == ppp._numFreqs)
                    continue;

                std::stringstream traceLabel;
                traceLabel << ppp._tracePrefix << std::fixed << std::setw(7) << std::setprecision(2) << ppp._levelList[lvlIdx] << "dBm";
                freqPower.addTrace(0, fname.str(), 1/*Freq*/, lvlIdx+2/*column*/, traceLabel.str().c_str(), traceLabel.str().c_str(), Multiplot::ColumnType_Scalar, 1/*xScale: MHz*/);
            }

            if (includeMaxSrcLevel)
                ppp.plotMaxSrcLevel(freqPower, traceNum++, false/*plotErr*/, ppp._tracePrefix);

            for (const AdditionalTrace* trace : ppp._additionalTraces)
                ppp.plotAdditionalTrace(*trace, pinIdx, 0, freqPower, traceNum++);
        }

        freqPower.plot();
    }
}


void Plottable::PlotTable::plotLevelErrVsFreq(const Plottable::AdditionalTraces& limitLines, const char* titleBase, const char* filenameBase, bool adjustLevelsAboveMaxSrcLevel, bool includeMaxSrcLevel)
{
    for (int pinIdx = 0; pinIdx < _numPins; ++pinIdx) {
        std::stringstream fname;
        fname << filenameBase << _srcPins[pinIdx].GetName() << ".txt";
        saveFileFreq(fname.str().c_str(), pinIdx, adjustLevelsAboveMaxSrcLevel);
        int srcCh(_srcPins[pinIdx].GetSlotChannel()[SITE_1]);
        int msrCh(_msrPins[pinIdx].GetSlotChannel()[SITE_1]);
        std::stringstream title;
        title << titleBase << " Source Ch " << srcCh << " Measure Ch " << msrCh;
        MultiplotScalarParameters freqPower(title.str(), "Frequency [MHz]", 0.0, 0.0, 0.0, "Error [dB]");
        for (int lvlIdx = 0; lvlIdx < _numLevels; ++lvlIdx) {
            // Prevent traces which are all NaN from showing up in Legend
            int iii(0);
            for ( ; iii < _numFreqs; ++iii) {
                double tmp(access(pinIdx, iii, lvlIdx));
                if (tmp == tmp)
                    break;
            }
            if (iii == _numFreqs)
                continue;

            std::stringstream traceLabel;
            traceLabel << _tracePrefix << std::fixed << std::setw(7) << std::setprecision(2) << _levelList[lvlIdx] << "dBm";
            freqPower.addTrace(0, fname.str(), 1/*Freq*/, lvlIdx+2/*column*/, traceLabel.str().c_str(), traceLabel.str().c_str(), Multiplot::ColumnType_ColHdrDiff, 1/*xScale: MHz*/);
        }

        int traceNum = 10;  // give files unique names

        if (includeMaxSrcLevel)
            plotMaxSrcLevel(freqPower, traceNum++, true/*plotErr*/, _tracePrefix);

        for (const AdditionalTrace* trace : _additionalTraces)
            plotAdditionalTrace(*trace, pinIdx, 1, freqPower, traceNum++);

        for (const AdditionalTrace& trace : limitLines)
            plotAdditionalTrace(trace, pinIdx, 1, freqPower, traceNum++);

        freqPower.plot();
    }
}


void Plottable::PlotTable::plotLevelErrVsFreq(std::vector<PlotTable> plotTables, const Plottable::AdditionalTraces& limitLines, const char* titleBase, const char* filenameBase, bool adjustLevelsAboveMaxSrcLevel, bool includeMaxSrcLevel)
{

    int traceNum = 10;  // give files unique names

    for (int pinIdx = 0; pinIdx < plotTables[0]._numPins; ++pinIdx) {
        int srcCh(plotTables[0]._srcPins[pinIdx].GetSlotChannel()[SITE_1]);
        int msrCh(plotTables[0]._msrPins[pinIdx].GetSlotChannel()[SITE_1]);

        std::stringstream title;
        title << titleBase << " Source Ch " << srcCh << " Measure Ch " << msrCh;
        MultiplotScalarParameters freqPower(title.str(), "Frequency [MHz]", 0.0, 0.0, 0.0, "Error [dB]");

        int plotTableIdx(-1);
        for (PlotTable &ppp : plotTables) {
            ++plotTableIdx;

            if (!ppp._numFreqs)
                continue;       // Don't plot traces which don't have any points - they show up in the Legend

            std::stringstream fname;
            fname << filenameBase << ppp._srcPins[pinIdx].GetName() << "_" << plotTableIdx << ".txt";
            ppp.saveFileFreq(fname.str().c_str(), pinIdx, adjustLevelsAboveMaxSrcLevel);

            for (int lvlIdx = 0; lvlIdx < ppp._numLevels; ++lvlIdx) {
                // Prevent traces which are all NaN from showing up in Legend
                int iii(0);
                for ( ; iii < ppp._numFreqs; ++iii) {
                    double tmp(ppp.access(pinIdx, iii, lvlIdx));
                    if (tmp == tmp)
                        break;
                }
                if (iii == ppp._numFreqs)
                    continue;

                std::stringstream traceLabel;
                traceLabel << ppp._tracePrefix << std::fixed << std::setw(7) << std::setprecision(2) << ppp._levelList[lvlIdx] << "dBm";
                freqPower.addTrace(0, fname.str(), 1/*Freq*/, lvlIdx+2/*column*/, traceLabel.str().c_str(), traceLabel.str().c_str(), Multiplot::ColumnType_ColHdrDiff, 1/*xScale: MHz*/);
            }

            if (includeMaxSrcLevel)
                ppp.plotMaxSrcLevel(freqPower, traceNum++, true/*plotErr*/, ppp._tracePrefix);

            for (const AdditionalTrace* trace : ppp._additionalTraces)
                ppp.plotAdditionalTrace(*trace, pinIdx, 1, freqPower, traceNum++);

            for (const AdditionalTrace& trace : limitLines)
                plotTables[0].plotAdditionalTrace(trace, pinIdx, 1, freqPower, traceNum++);
        }

        freqPower.plot();
    }
}


// use mergeTraces for limits
void Plottable::PlotTable::plotLinearityVsLevel(const AdditionalTraces* limitLines, const char* titleBase, const char* filenameBase, bool plotLevelErr, const char* yLabel)
{
    for (int pinIdx = 0; pinIdx < _numPins; ++pinIdx) {
        std::stringstream fname;
        fname << filenameBase << _srcPins[pinIdx].GetName() << ".txt";

        saveFileLevel(fname.str().c_str(), pinIdx, plotLevelErr);
        int srcCh(_srcPins[pinIdx].GetSlotChannel()[SITE_1]);
        int msrCh(_msrPins[pinIdx].GetSlotChannel()[SITE_1]);
        std::stringstream title;
        title << titleBase << " Source Ch " << srcCh << " Measure Ch " << msrCh;
        MultiplotScalarParameters linearityPlot(title.str(), "Programmed Level [dBm]", 0.0, 0.0, 0.0, yLabel);
        for (int freqIdx = 0; freqIdx < _numFreqs; ++freqIdx) {
            std::stringstream traceLabel;
            traceLabel << _tracePrefix << std::fixed << std::setw(4) << std::setprecision(0) << _freqList[freqIdx]*1e-6 << "MHz";
            linearityPlot.addTrace(0, fname.str(), 1/*Lvl*/, 2/*Meas*/, traceLabel.str().c_str(), traceLabel.str().c_str(), Multiplot::ColumnType_Scalar, 1/*xScale: dB*/,1/*yScale: dB*/, Multiplot::WhichAxisX1, Multiplot::WhichAxisY1, ""/*color*/, ""/*width*/, freqIdx/*dataSetIdx*/);
        }

        int traceNum = 20;
        if (limitLines)
            for (const AdditionalTrace& trace : *limitLines)
                plotAdditionalTrace(trace, pinIdx, 2, linearityPlot, traceNum++);

        linearityPlot.plot();
    }
}


void Plottable::PlotTable::plotLinearityVsLevel(std::vector<PlotTable> plotTables, const AdditionalTraces* limitLines, const char* titleBase, const char* filenameBase, bool plotLevelErr, const char* yLabel)
{
    int traceNum = 100;  // give files unique names

    for (int pinIdx = 0; pinIdx < plotTables[0]._numPins; ++pinIdx) {
        int srcCh(plotTables[0]._srcPins[pinIdx].GetSlotChannel()[SITE_1]);
        int msrCh(plotTables[0]._msrPins[pinIdx].GetSlotChannel()[SITE_1]);

        std::stringstream title;
        title << titleBase << " Source Ch " << srcCh << " Measure Ch " << msrCh;
        MultiplotScalarParameters linearityPlot(title.str(), "Programmed Level [dBm]", 0.0, 0.0, 0.0, yLabel);

        int plotTableIdx(-1);
        for (PlotTable &ppp : plotTables) {
            ++plotTableIdx;

            if (!ppp._numFreqs)
                continue;       // Don't plot traces which don't have any points - they show up in the Legend

            std::stringstream fname;
            fname << filenameBase << ppp._srcPins[pinIdx].GetName() << "_" << plotTableIdx << ".txt";
            ppp.saveFileLevel(fname.str().c_str(), pinIdx, plotLevelErr);

            for (int freqIdx = 0; freqIdx < ppp._numFreqs; ++freqIdx) {
                std::stringstream traceLabel;
                traceLabel << ppp._tracePrefix << std::fixed << std::setw(4) << std::setprecision(0) << ppp._freqList[freqIdx]*1e-6 << "MHz";
                linearityPlot.addTrace(0, fname.str(), 1/*Lvl*/, 2/*Meas*/, traceLabel.str().c_str(), traceLabel.str().c_str(), Multiplot::ColumnType_Scalar, 1/*xScale: dB*/,1/*yScale: dB*/, Multiplot::WhichAxisX1, Multiplot::WhichAxisY1, ""/*color*/, ""/*width*/, freqIdx/*dataSetIdx*/);
            }
        }

        if (limitLines)
            for (const AdditionalTrace& trace : *limitLines)
                plotTables[0].plotAdditionalTrace(trace, pinIdx, 2, linearityPlot, traceNum++);

        linearityPlot.plot();
    }
}


int Plottable::PlotTable::findFreqIdx(double freq) const
{
    // assume no floating point comparison issues
    auto p = std::lower_bound(_freqList.begin(), _freqList.end(), freq);
    if (p == _freqList.end())
        return -1;
    return std::distance(_freqList.begin(), p);
}


// newLevel is the new value for the variable indexed by
// currIdx which can be: Plottable::LevelList::maxLevelIdx
// Warning:  This function only works if moving one special
//           variable won't move another one.
void Plottable::LevelList::updateSpecialLevel(double newLevel, int& currIdx)
{
    TypedLevel oldMaxLevel = typedLevels[currIdx];
    if (oldMaxLevel.level == newLevel)
        return;
    // Do an insertion sort style re-ordering
    // List is ordered from Largest (e.g. +23dBm) to smallest (e.g. -120dBm)
    int iii;
    if (newLevel > oldMaxLevel.level) {
        iii = currIdx-1;
        for ( ; iii >= 0; --iii) {
            TypedLevel tmp = typedLevels[iii];
            if (tmp.level >= newLevel)
                break;
            typedLevels[iii+1] = tmp;
        }
        ++iii;
    } else {
        iii = currIdx+1;
        int mmm = size();
        for ( ; iii < mmm; ++iii) {
            TypedLevel tmp = typedLevels[iii];
            if (tmp.level <= newLevel)
                break;
            typedLevels[iii-1] = tmp;
        }
        --iii;
    }
    typedLevels[iii].level = newLevel;
    typedLevels[iii].levelType = oldMaxLevel.levelType;
    currIdx = iii;
}


Plottable::AdditionalTraces* Plottable::getAdditionalTraces(int numPins, std::string name, int numPoints) {
    AdditionalTraces* ttt = new AdditionalTraces(numPins);
    for (int pinIdx = 0; pinIdx < numPins; ++pinIdx) {
        (*ttt)[pinIdx].pinIdx = pinIdx;
        (*ttt)[pinIdx].traceName = name;
        (*ttt)[pinIdx].trace.resize(numPoints);
    }
    return ttt;
}
