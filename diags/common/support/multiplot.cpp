/*************************************************************************\
* (c) Copyright 2021-2022, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.               All Rights Reserved.  *
\*************************************************************************/

#define MULTIPLOT_INSTANTIATE_TEMPLATES
#include "multiplot.h"
#include <boost/lexical_cast.hpp>
#include <boost/filesystem.hpp>
#include <Unison.h>
#include <FloatVars.h>          // FloatS1D
#include <iomanip>              // std::setprecision

// gnuplot has a built in "unwrap" which might work for phase!

// STRINGIFY() wraps the value of its argument (a macro) in "".  e.g. STRINGIFY(__LINE__) --> "41"
#ifndef STRINGIFY
#define STRINGIFY(sss) STRINGIFY1(sss)
#define STRINGIFY1(sss) #sss
#endif

namespace {
    const char filenameTemplate[] = "/mnt/rd/GP_TMP/gpDataXXXXXX";
    const int  filenameTemplateSize = sizeof(filenameTemplate);
};


Multiplot::Multiplot(int numRows, int numCols, std::string const& multiplotTitle) :
    _multiplotTitle(multiplotTitle),
    _ramdisk(true),
    _gpp(nullptr),
    _numRows(numRows),
    _numCols(numCols),
    _perPlot(numRows*numCols),
    _traces(numRows*numCols)
{
}

Multiplot::Multiplot(PerPlotTs const& plotsIn, int numRows, int numCols, std::string const& multiplotTitle) :
    _multiplotTitle(multiplotTitle),
    _ramdisk(true),
    _gpp(nullptr),
    _numRows(numRows ? numRows : plotsIn.size()),
    _numCols(numCols),
    _perPlot(plotsIn),
    _traces(_numRows*numCols)
{
}

Multiplot::~Multiplot()
{
    disconnect();
}

void Multiplot::disconnect()
{
    if (_gpp) {
        FILE *tmp = _gpp;
        _gpp = nullptr;
        pclose(tmp);
    }
    clear();
}

void Multiplot::clear()
{
    _traces.clear();
    for (FnameMap::value_type const &fff : _filenames) {
        unlink(fff.second.c_str());
    }
    _filenames.clear();
    _perPlot.clear();
}

void Multiplot::initPlots(PerPlotTs const& plotsIn)
{
    if (plotsIn.size() != _numRows*_numCols) {
        std::cout << "Multiplot::initPlots():  size of plotsIn (" << plotsIn.size() << ") does not match size of plot object (" << _numRows << " rows * " << _numCols << " cols)\n";
        return;
    }
    int idx = 0;
    for (PerPlotT const& plot : plotsIn) {
        initSubPlot(idx, plot);
        ++idx;
    }
}

void Multiplot::initSubPlot(int idx, PerPlotT const& plot)
{
    _perPlot[idx] = plot;
}

// Plot accumulated traces
bool Multiplot::plot()
{
    bool ok = openGnuplot();
    if (!ok)
        return ok;

    bool multiplot = _numRows != 1 || _numCols != 1;
    if (multiplot)
        setMultiplot();
    else
        setNoMultiplot();

    // For a multiplot, issuing a plot command advances to the next plot
    // in the grid.  No random access unless we use "origin."
    for (int row = 1; row <= _numRows; ++row) { 
        for (int col = 1; col <= _numCols; ++col) { 
            int idx(rowColIdx(row, col));
            setupOnePlot(_perPlot[idx]);
            plotTraces(_traces[idx]);
        }
    }
    if (multiplot)
        unsetMultiplot();

    return ok;
}

bool Multiplot::openGnuplot()
{
    if (!_gpp)
        _gpp = popen("echo `date` > gnuplot.err; echo `pwd` >> gnuplot.err; /user/tools/LINUX/bin/gnuplot -persist 2>> gnuplot.err", "w");    // ltxplot is a gnuplot guaranteed to be installed with Unison
//        _gpp = popen("ltxplot -persist", "w");    // ltxplot is a gnuplot guaranteed to be installed with Unison
    if ((long long)_gpp < 0) {
//            COSMOS_USER_THROW(Cosmos::RuntimeError, "Multiplot: Failed to open connection to 'ltxplot'", std::to_string((int)_gpp).c_str());
        std::cout << "Multiplot: Failed to open connection to 'ltxplot': return code " << std::to_string((long long)_gpp).c_str() << std::endl;
        _gpp = nullptr;
        return false;
    }
    return true; // pipe opened
}

void Multiplot::setupOneAxis(AxisT const& axis)
{
    struct Keywords {
        const char*   axis;
    };
    static const Keywords kws[/*WhichAxis*/] = {
        { "x"  },
        { "y"  },
        { "y2" },
        { "x2" }
        // "z"
    };
    const Keywords& kw(kws[axis.whichAxis]);
    if (axis.label.empty())
        fprintf(_gpp, "unset %slabel;\n", kw.axis);
    else
        fprintf(_gpp, "set %slabel \"%s\";\n", kw.axis, axis.label.c_str());

    // start with auto tics then override
    fprintf(_gpp, "set %stics auto;\n", kw.axis);
    if (axis.min == axis.max) {
        fprintf(_gpp, "set autoscale %s;\n", kw.axis);
        if (axis.incr != 0.0)
            fprintf(_gpp, "set %stics %f;\n", kw.axis, axis.incr);
    } else {
        fprintf(_gpp, "set %srange [%f:%f];\n", kw.axis, axis.min, axis.max);
        if (axis.incr != 0.0)
            fprintf(_gpp, "set %stics %f,%f,%f;\n", kw.axis, axis.min, axis.incr, axis.max);
    }
    if (!axis.tics.ticStr.empty())
        fprintf(_gpp, "set %stics %s;\n", kw.axis, axis.tics.ticStr.c_str());
}

void Multiplot::setupOnePlot(PerPlotT const& pp)
{
    // "noenhanced" shuts off LaTeX processing of special chars: ^_@&~
    if (pp.plotTitle.empty())
        fprintf(_gpp, "unset title;\n");
    else
        fprintf(_gpp, "set title \"%s\" noenhanced;\n", pp.plotTitle.c_str());

    if (pp.showKey)
        fprintf(_gpp, "set key on;\n");
    else
        fprintf(_gpp, "set key off;\n");

    for (AxisMap::value_type const &ax : pp.axes)
        setupOneAxis(ax.second);
        
    // Draw grid after xtics, which may be set with axes
    if (pp.showGrid)
        fprintf(_gpp, "set grid;\n");
    else
        fprintf(_gpp, "unset grid;\n");
}

// Update current plot on gnuplot.
// X,Y plot using file col 1 for X and the data in fileColY for Y
// Allows files which have already been written to be used for plotting also
void Multiplot::plotTrace(PlotMode plotMode, TraceT const& ttt)
{
    // TODO: Add error check if try to send trace without
    //       PlotBegin or PlotBegin without PlotEnd?
    if (plotMode & PlotBegin)
        fprintf(_gpp, "plot");
    // Could support a replot option here
    double scale[2];
    scale[0] = ttt.xScale;
    scale[1] = ttt.yScale;
    std::vector<std::string> cols(3);
    cols[0] = ttt.fileColX > 0 ? std::to_string(ttt.fileColX) : "(column(" + std::to_string(ttt.fileColX) + "))";
    cols[1] = std::to_string(ttt.fileColY);
    cols[2] = std::to_string(ttt.fileColY+1);
    std::vector<std::string> colAccess(2);
    for (int iii = 1; iii >= 0; --iii) {
        // Generate "using 1:2", "using 1:(mag(2,3))", etc
        // Scale factor to convert Hz to GHz
        // Y axis scale can be used to zoom in to show correlation,
        // or just to get something to show up.  (put "10x" (scale factor) in Y traceLabel?)
        bool useScale(scale[iii] != 0.0);
        bool scalarCol(0 == iii || ColumnType_Scalar == ttt.colType);
        if (scalarCol && !useScale) {
            colAccess[iii] = cols[iii];
        } else {
            if (scalarCol)
                colAccess[iii] = "(column(" + cols[iii] + ")";
            else if (ColumnType_Scalar_Log == ttt.colType)
                colAccess[iii]  = "(20*log10(column(" + cols[iii] + "))";
            else if (ColumnType_RI_Phase == ttt.colType)
                colAccess[iii] = "(atan2(column(" + cols[iii+1] + "),column(" + cols[iii] + "))*(180/pi)";
            else if (ColumnType_ColHdrDiff == ttt.colType)
                colAccess[iii] = "(column(" + cols[iii] + ")-columnhead(" + cols[iii] + ")";
            else {
                // Magnitude based
                colAccess[iii] = "column(" + cols[iii] + ")*column(" + cols[iii] + ")+column(" + cols[iii+1] + ")*column(" + cols[iii+1] + ")";
                if (ColumnType_RI_Log == ttt.colType)
                    colAccess[iii] = "(10*log10(" + colAccess[iii] + "+1e-20)"; // Limits data shown to -200dB
                else {
                    colAccess[iii] = "(sqrt(" + colAccess[iii] + ")";
                    if (ColumnType_RI_Mag != ttt.colType)
                        std::cout << __FILE__ " " STRINGIFY(__LINE__) ": Bad colType (" << (int)ttt.colType << ") in plotTrace()\n";
                }
            }
            if (useScale) {
                // std::to_string(1e-9) --> "0.000000" --> breaks freq axis scaling to GHz
                std::ostringstream oss;
                oss << std::scientific << std::setprecision(5) << scale[iii];
                colAccess[iii] += "*" + oss.str() + ")";
            } else {
                colAccess[iii] += ")";
            }
        }
    }
    if (ttt.dataSetIdx >= 0)
        // Specified a specific data set within the file.  Select it and give it a distinct color (lc variable or traceColor)
        if (ttt.traceColor.empty())
            fprintf(_gpp, " \"%s\" index %d using %s:%s:(column(-2)) lc variable", ttt.filename.c_str(), ttt.dataSetIdx, colAccess[0].c_str(), colAccess[1].c_str());
        else
            fprintf(_gpp, " \"%s\" index %d using %s:%s", ttt.filename.c_str(), ttt.dataSetIdx, colAccess[0].c_str(), colAccess[1].c_str());
    else
        fprintf(_gpp, " \"%s\" using %s:%s", ttt.filename.c_str(), colAccess[0].c_str(), colAccess[1].c_str());
    if (ttt.traceLabel.empty())
        fprintf(_gpp, " notitle");  // without this puts file name and column in key
    else
        fprintf(_gpp, " title \"%s\" noenhanced ", ttt.traceLabel.c_str());
    fprintf(_gpp, " with lines");
    if (!ttt.traceColor.empty())
        fprintf(_gpp, " lt rgb \"%s\"", ttt.traceColor.c_str());
    if (!ttt.traceWidth.empty())
        fprintf(_gpp, " lw %s", ttt.traceWidth.c_str());
    if (plotMode & PlotEnd) {
        fprintf(_gpp, ";\n");
        fflush(_gpp);
    } else {
        fprintf(_gpp, ",\\\n     ");
    }
    // How do we know that gnuplot has processed the data before we remove or overwrite the data file?
    //  -- We don't, but if gnuplot still has the file open for read when we open it for write, gnuplot will
    //     retain a handle to the old file even after it's unlinked so we don't need to worry about
    //     corrupting the file while gnuplot is still reading it.
    //     If gnuplot starts reading a file while we are writing to it, that's another issue.
    //     Using uniqueId so real/imag/mag/phase/limits are in separate files is meant to help.
    //     _filenames map is meant to keep the files alive long enough to plot.  If utlrt
    //     exits or application code deletes this object before the plotting is done there
    //     isn't much we can do about that.
}

void Multiplot::plotTraces(TracesT const& traces)
{
    int const traceNumMax = traces.size()-1;
    int traceNum = 0;
    PlotMode plotMode = PlotBegin;
    for (TracesT::value_type const& ttt : traces) {
        if (traceNum == traceNumMax)
            plotMode = (Multiplot::PlotMode)(plotMode | PlotEnd);
        plotTrace(plotMode, ttt.second/*trace*/);
        plotMode = (Multiplot::PlotMode)(plotMode & ~PlotBegin);
        ++traceNum;
    }
}

void Multiplot::setNoMultiplot()
{
    fprintf(_gpp, "set nomultiplot;\n");
}

void Multiplot::setMultiplot()
{
    fprintf(_gpp, "set multiplot title \"%s\" noenhanced layout %d,%d;\n", _multiplotTitle.c_str(), _numRows, _numCols);
}

void Multiplot::unsetMultiplot()
{
    fprintf(_gpp, "unset multiplot;\n");
}

// uniqueId needs to distinguish any traces which need to coexst while this
// program is running.
// mode = "w" (start with empty file) or "a+" (append to file if it exists)
FILE *Multiplot::getTempFile(char const *uniqueId, std::string& filename, const char *mode)
{
    // Write data to temporary file so we can plot it.
    // May be possible to direct it through the pipe, but if something goes wrong..
    FILE *fff = nullptr;
    FnameMap::const_iterator fni = _filenames.find(uniqueId);
    if (fni != _filenames.end()) {
        filename = fni->second;
        fff = fopen(filename.c_str(), mode);
    }
    if (!fff && _ramdisk) {
        char tmp[filenameTemplateSize];
        strncpy(tmp, filenameTemplate, filenameTemplateSize);
        mkstemp(tmp);
        fff = fopen(tmp, mode);
        if (fff) {
            filename = tmp;
            _filenames.insert(FnameMap::value_type(uniqueId, filename));
        }
    }
    if (!fff) {
        // Failed to open RAM DISK (true on my simulator) --> use normal file (with unique name)
        _ramdisk = false;
        // Wanted to use traceLabel/uniqueId as part of filename to make it meaningful, but could contain '/' or other special chars
        filename = std::string(boost::filesystem::temp_directory_path().native()) + '/' + boost::filesystem::unique_path().native();
        fff = fopen(filename.c_str(), "w");
        if (!fff) {
//                COSMOS_THROW(Cosmos::RuntimeError, "Multiplot: Failed to open temporary file", filename.c_str());
            std::cout << "Multiplot: Failed to open temporary file " << filename << std::endl;
        } else {
            _filenames.insert(FnameMap::value_type(uniqueId, filename));
        }
    }

    return fff;
}

// setLabel can be used to build the key - useful if looping and want to put the data
// in the same file so traces accumulate rather than get overwritten.
bool Multiplot::buildFreqScalarFile(std::string& filename, char const *uniqueId, UTL::FloatS1D const& freqs, UTL::FloatS1D const& val, const char *setLabel, unsigned numSegments)
{
    FILE *fff(nullptr);
    if (filename.empty())
        fff = getTempFile(uniqueId, filename);
    else
        fff = fopen(filename.c_str(), "w");
    if (!fff)
        return false;
    bool haveFreqs(UTL::UTL_VOID != freqs);
    if (setLabel) {
        if (haveFreqs)
            fprintf(fff, "\"FreqGHz\" ");
        fprintf(fff, "\"%s\"\n", setLabel);
    }
    int iii_max(freqs.GetSize());
    if (val.GetSize() != iii_max) {
        std::cout << "Multiplot::buildFreqScalarFile(uniqueId=\"%s\") Error: freqs array length " << iii_max << " != value array length " << val.GetSize() << "\n";
        return false;
    }
    if (numSegments <= 0 || numSegments > iii_max)
        numSegments = 1;    // prevent divide by 0/infinite loop
    int samplesPerSegment(iii_max/numSegments);
    int iii(0);
    for (int sss = 0; sss < numSegments; ++sss) {
        for (int kkk = 0; kkk < samplesPerSegment; ++kkk, ++iii) {
            if (haveFreqs)
                fprintf(fff, "%12f  ", freqs[iii]);
            fprintf(fff, "%.5f\n", val[iii]);
        }
        fprintf(fff, "\n");   // blank lines indicates start of new segment
    }
    fclose(fff);
    return true;
}

// If numSegments > 1, insert blank lines between groups of data within each trace
// (e.g. between Incident and Reflect for Vector captures)
// sampleRate no longer used.
bool Multiplot::buildFreqCplxFile(std::string& filename, char const *traceLabel, UTL::FloatS1D const& freqs, UTL::FloatS1D const& valCplx, bool unrollPhase, int numCplxPairsPerFreq, char const **colhdrs/*[numCplxPairsPerFreq*(unrollPhase?3:2)]*/, int numSegments, double sampleRate)
{
    FILE *fff(nullptr);
    if (filename.empty())
        fff = getTempFile(traceLabel, filename);
    else
        fff = fopen(filename.c_str(), "w");
    if (!fff)
        return false;
    bool haveFreqs(UTL::UTL_VOID != freqs);
    // Could getPointers on valCplx and walk them instead of using array subscripts
    if (colhdrs) {
        if (haveFreqs)
            fprintf(fff, "! Freq      ");
        int stride(unrollPhase ? 3 : 2);
        for (int jjj = 0; jjj < numCplxPairsPerFreq; ++jjj) {
            fprintf(fff, " %13s %13s", colhdrs[jjj*stride], colhdrs[jjj*stride+1]);
            if (unrollPhase)
                fprintf(fff, " %15.10s  ", colhdrs[jjj*stride+2]);
        }
        fprintf(fff, "\n");
    }
    int iii_max = freqs != UTL::UTL_VOID ? freqs.GetSize() : valCplx.GetSize()/(numCplxPairsPerFreq*2);
    if (numSegments <= 0 || numSegments > iii_max)
        numSegments = 1;    // prevent divide by 0/infinite loop
    int samplesPerSegment(iii_max/numSegments);
    int iii(0);
    std::vector<double> wholePi(numCplxPairsPerFreq);
    std::vector<double> residualPhase(numCplxPairsPerFreq);
    std::vector<double> prevPhase(numCplxPairsPerFreq);
    for (int sss = 0; sss < numSegments; ++sss) {
        for (int kkk = 0; kkk < samplesPerSegment; ++kkk, ++iii) {
            if (haveFreqs)
                fprintf(fff, "%12f", freqs[iii]);
            for (int jjj = 0; jjj < numCplxPairsPerFreq; ++jjj) {
                int idx = (iii*numCplxPairsPerFreq+jjj)*2;
                fprintf(fff, " %13.10f %13.10f", valCplx[idx], valCplx[idx+1]);
                if (unrollPhase) {
                    double phase(atan2(valCplx[idx+1], valCplx[idx]) * (180/M_PI));
                    double delta(phase - prevPhase[jjj]);
                    prevPhase[jjj] = phase;
                    double const twoPi(360);
                    double const lim(180);
                    if (delta <= -lim)
                        delta += twoPi;
                    else if (delta > lim)
                        delta -= twoPi;
                    double rrr(residualPhase[jjj]);
                    rrr += delta;
                    if (rrr <= -lim) {
                        rrr += twoPi;
                        wholePi[jjj] -= twoPi;
                    } else if (rrr > lim) {
                        rrr -= twoPi;
                        wholePi[jjj] += twoPi;
                    }
                    double unwrapped(wholePi[jjj] + rrr);
                    fprintf(fff, " %16.10f  ", unwrapped);
                    residualPhase[jjj] = rrr;
                }
            }
            fprintf(fff, "\n");
        }
        // Blank lines separate data sets for gnuplot - lines won't connect them
        fprintf(fff, "\n");
        if (unrollPhase)
            for (int jjj = 0; jjj < numCplxPairsPerFreq; ++jjj) {
                wholePi[jjj] = 0.0;
                residualPhase[jjj] = 0.0;
                prevPhase[jjj] = 0.0;
            }
    }
    fclose(fff);
    return true;
}

void Multiplot::setAxis(AxisT const& axis, int idx)
{
    AxisMap& aaa(_perPlot[idx].axes);
    AxisMap::iterator iii(aaa.find(axis.whichAxis));
    if (iii != aaa.end())
        aaa.erase(iii);
    aaa.emplace(axis.whichAxis, axis);
}

Multiplot::AxisT const *Multiplot::getAxis(WhichAxis whichAxis, int idx) const
{
    AxisMap const& aaa(_perPlot[idx].axes);
    AxisMap::const_iterator iii(aaa.find(whichAxis));
    if (iii == aaa.end())
        // Do not want to insert a blank axis if one wasn't explicitly created
        // (Otherwise axis.min = min(axis.min, traceMin) will see 0.0 from
        //  axis.min when a new axis entry is created.)
        return nullptr;
    else
        return &iii->second;
}

void Multiplot::setPlotTitle(std::string const& sss, int row, int col)
{
    int idx(rowColIdx(row, col));
    _perPlot[idx].plotTitle = sss;
}

std::string const& Multiplot::getPlotTitle(int row, int col) const
{
    int idx(rowColIdx(row, col));
    return _perPlot[idx].plotTitle;
}


bool Multiplot::PinIdxPairLess::operator()(const PinIdxPair& aaa, const PinIdxPair& bbb) const
{
    return
        (aaa.second <  bbb.second) ||
        (aaa.second == bbb.second) &&
        (aaa.first.GetResourceInstance() < bbb.first.GetResourceInstance());
}


// plotIdx is 0 based
// Set fileColX = 0 if X axis is implicit such as for time domain samples (no X axis data in file)
// traceLabel appears in the key
// return value is "ok"
bool Multiplot::addTrace(int plotIdx, std::string const& filename, int fileColX, int fileColY, char const *traceLabel, char const *uniqueId, ColumnType colType, double xScale, double yScale, WhichAxis whichAxisX, WhichAxis whichAxisY, char const *traceColor, char const *traceWidth, int dataSetIdx)
{
    if (plotIdx >= _traces.size() || plotIdx < 0) {
        std::cout << __FILE__ " " STRINGIFY(__LINE__) ": Plot Idx " << plotIdx << " out of range for traces array size " << _traces.size() << " (uniqueId " << uniqueId << ")\n";
        return false;
    }
    TracesT& traces = _traces[plotIdx];
    TracesT::iterator ttt = traces.find(uniqueId);
    if (ttt != traces.end())
        traces.erase(ttt);
    // Would comparing trace values rather than always replacing actually be an optimization?
    std::pair<TracesT::iterator, bool> newval = traces.emplace(
        uniqueId, TraceT(filename, fileColX, fileColY, xScale, yScale, colType, traceLabel, whichAxisX, whichAxisY, traceColor, traceWidth, dataSetIdx));
    return newval.second;
}

MultiplotScalarParameters::MultiplotScalarParameters(std::string plotTitle,
                                                std::string xAxisLabel,
                                                double xAxisMin,
                                                double xAxisMax,
                                                double xAxisStep,
                                                std::string yAxisLabel,
                                                double yAxisMin,
                                                double yAxisMax,
                                                double yAxistep,
                                                bool showKey,
                                                bool showGrid,
                                                int numRows,
                                                int numCols) : Multiplot(numRows, numCols, plotTitle)

{
    PerPlotT magPlot{
        plotTitle,
        showKey,
        showGrid,
        {// Axes
         {WhichAxisX1, {WhichAxisX1, xAxisLabel.c_str(), xAxisMin, xAxisMax, xAxisStep}},
         {WhichAxisY1, {WhichAxisY1, yAxisLabel.c_str(), yAxisMin, yAxisMax, yAxistep}}},
    };

    PerPlotTs::iterator iii = _perPlot.begin();
    for(int row = 0; row < numRows; ++ row)
    {
        for (int col = 0; col < numCols; ++col)
         {
            *iii++ = magPlot;
        }
    }
    initPlots(_perPlot);
}


// To add multiple traces with the same traceLabel (e.g. "" or "Limits"), set uniqueId to a different value for each.
// uniqueId needs to be unique across subplots unless they share the same data.
// For legal traceColor names start ltxplot then type "show colornames"
// For trace width start ltxplot then type "test"
bool MultiplotScalarParameters::addTraceSVScalar(int plotIdx, UTL::FloatS1D const& xData, UTL::FloatS1D const& yData, char const *traceLabel, bool plotNow, char const *uniqueId, double xScale, double yScale, WhichAxis whichAxisY, char const *traceColor, char const *traceWidth)
{
    if (!uniqueId)
        uniqueId = traceLabel;
    std::string filename;
    bool ok = buildFreqScalarFile(filename, uniqueId, xData, yData, traceLabel);
    if (ok) {
        ok = addTrace(plotIdx, filename, 1/*FileColX*/, 2/*FileColY*/, traceLabel, uniqueId, ColumnType_Scalar, xScale, yScale, WhichAxisX1, whichAxisY, traceColor, traceWidth);
        if (ok && plotNow)
            plot();
    }
    return ok;
}


// To add multiple traces with the same traceLabel (e.g. "" or "Limits"), set uniqueId to a different value for each.
// uniqueId needs to be unique across subplots unless they share the same data.
// For legal traceColor names start ltxplot then type "show colornames"
// For trace width start ltxplot then type "test"
bool MultiplotScalarParameters::addTraceFileFreqScalar(int plotIdx, std::string filename, char const *traceLabel, bool plotNow, char const *uniqueId, double xScale, double yScale, WhichAxis whichAxisY, char const *traceColor, char const *traceWidth)
{
    if (!uniqueId)
        uniqueId = traceLabel;
    bool ok(addTrace(plotIdx, filename, 1/*FileColX*/, 2/*FileColY*/, traceLabel, uniqueId, ColumnType_Scalar, xScale, yScale, WhichAxisX1, whichAxisY, traceColor, traceWidth));
    if (ok && plotNow)
        plot();
    return ok;
}


// To add multiple traces with the same traceLabel (e.g. "" or "Limits"), set uniqueId to a different value for each.
// uniqueId needs to be unique across subplots unless they share the same data.
// For legal traceColor names start ltxplot then type "show colornames"
// For trace width start ltxplot then type "test"
bool MultiplotScalarParameters::addTraceFileScalar(int plotIdx, std::string filename, char const *traceLabel, bool plotNow, char const *uniqueId, double xScale, double yScale, WhichAxis whichAxisY, char const *traceColor, char const *traceWidth)
{
    if (!uniqueId)
        uniqueId = traceLabel;
    bool ok(addTrace(plotIdx, filename, 0/*FileColX*/, 1/*FileColY*/, traceLabel, uniqueId, ColumnType_Scalar, xScale, yScale, WhichAxisX1, whichAxisY, traceColor, traceWidth));
    if (ok && plotNow)
        plot();
    return ok;
}


MultiplotCplx::MultiplotCplx(
    std::string plotTitle,
    std::string xAxisLabel,
    UnwrapPhase unwrapPhase,
    std::string yAxisLabel,
    double yMin,
    double yMax,
    double yStep,
    bool showKey,
    bool showGrid,
    int numRows,
    int numCols) :
    Multiplot(unwrapPhase == UnwrapPhaseTwoPhaseWindows ? 3*numRows : 2*numRows, numCols, plotTitle)
{
    PerPlotT magPlot {
        "", // Hide subplot titles to make plots themselves larger ("Magnitude")
        showKey,
        showGrid,
        { // Axes
            { WhichAxisX1, { WhichAxisX1, "", 0.0, 0.0, 0.0 } },    // need this to clear any residual settings
            { WhichAxisY1, { WhichAxisY1, yAxisLabel.c_str(),  yMin,  yMax, yStep  } }
        },
    };
    bool twoWindows(unwrapPhase == UnwrapPhaseTwoPhaseWindows);
    PerPlotT phasePlot {   // 2nd plot: Phase
        "",     // "Phase",
        false /*showKey*/,
        showGrid,
        { // Axes
            { WhichAxisX1, { WhichAxisX1, twoWindows ? "" : xAxisLabel, 0.0, 0.0, 0.0 } },
            { WhichAxisY1, { WhichAxisY1, "Phase [degrees]", -180.0, 180.0, 30.0 } }
        },
    };
    PerPlotT phaseUnwrappedPlot {   // 3rd plot: Phase
        "",     // "Unwrapped Phase",
        false /*showKey*/,
        showGrid,
        { // Axes
            { WhichAxisX1, { WhichAxisX1, xAxisLabel, 0.0, 0.0, 0.0 } },
            { WhichAxisY1, { WhichAxisY1, "Unwrapped Phase [deg]", 0.0, 0.0, 0.0 } }
        },
    };
    int numSubRows = twoWindows ? 3 : 2;
    int totalRows = numRows*numSubRows;
    int numPlots = totalRows*numCols;
    PerPlotTs::iterator iii = _perPlot.begin();
    for (int row = 0; row < numRows; ++row) {
        for (int col = 0; col < numCols; ++col) {
            *iii++ = magPlot;
            switch (unwrapPhase) {
            default:
            case UnwrapPhaseOff:            *iii++ = phasePlot; break;
            case UnwrapPhaseOnePhaseWindow: *iii++ = phaseUnwrappedPlot; break;
            case UnwrapPhaseTwoPhaseWindows:*iii++ = phasePlot; *iii++ = phaseUnwrappedPlot; break;
            }
        }
    }
    initPlots(_perPlot);
}


// Plot Magnitude over Phase, given FloatS1D with complex (real, imag) data
// For legal traceColor names start ltxplot then type "show colornames"
// For trace width start ltxplot then type "test"
// row and col are for top left; phase is row+1 and unwrapped phase (if applicable) is row+2
bool MultiplotCplx::addTraceSVRIStacked(UTL::FloatS1D const& cplx, char const *traceLabel,
                                        bool dBMag, bool plotNow, char const *uniqueId,
                                        UnwrapPhase unwrapPhase,
                                        int row, int col,
                                        char const *traceColor,
                                        char const *traceWidth,
                                        int numSegments,
                                        double sampleRate)
{
    if (!uniqueId)
        uniqueId = traceLabel;
    std::string filename;
    bool ok = buildFreqCplxFile(filename, uniqueId, UTL::UTL_VOID/*freqs*/, cplx,
                                unwrapPhase != UnwrapPhaseOff,
                                1/*cplx value per freq*/, nullptr/*headers*/, numSegments,
                                sampleRate);
    if (ok)
        ok = addTraceFileRIStacked(
            filename, 1, traceLabel, dBMag, plotNow, uniqueId,
            unwrapPhase, row, col, traceColor, traceWidth);
    return ok;
}

// Plot Magnitude over Phase, given FloatS1D with complex (real, imag) data
// For legal traceColor names start ltxplot then type "show colornames"
// For trace width start ltxplot then type "test"
// row and col are for top left; phase is row+1 and unwrapped phase (if applicable) is row+2
// File mult have 3 columns if unwrapPhase is not Off: 3rd column is unwrapped phase
bool MultiplotCplx::addTraceFileRIStacked(
    std::string const& filenameRI, int fileColNum,
    char const *traceLabel,
    bool dBMag, bool plotNow, char const *uniqueId,
    UnwrapPhase unwrapPhase,
    int row, int col,
    char const *traceColor,
    char const *traceWidth)
{
    if (!uniqueId)
        uniqueId = traceLabel;
    int idx(rowColIdx(row, col));
    bool ok = addTrace(idx, filenameRI, 0/*freq*/, fileColNum/*real*/, traceLabel, uniqueId, dBMag ? ColumnType_RI_Log : ColumnType_RI_Mag, 0.0/*freqScale*/, 0.0/*yScale*/, WhichAxisX1, WhichAxisY1, traceColor, traceWidth);
    if (!ok)
        return ok;
    idx = rowColIdx(row+1, col);    // Mag above Phase
    int fileColY(UnwrapPhaseOnePhaseWindow == unwrapPhase? fileColNum+2/*unrolled phase*/ : fileColNum/*real*/);
    ColumnType fileColType(UnwrapPhaseOnePhaseWindow == unwrapPhase ? ColumnType_Scalar : ColumnType_RI_Phase);
    ok = addTrace(idx, filenameRI, 0/*freq*/, fileColY, traceLabel, uniqueId, fileColType, 0.0/*freqScale*/, 0.0/*yScale*/, WhichAxisX1, WhichAxisY1, traceColor, traceWidth);
    if (UnwrapPhaseTwoPhaseWindows == unwrapPhase) {
        idx = rowColIdx(row+2, col);    // Mag above Phase
        ok = addTrace(idx, filenameRI, 0/*freq*/, fileColNum+2, traceLabel, uniqueId, ColumnType_Scalar, 0.0/*freqScale*/, 0.0/*yScale*/, WhichAxisX1, WhichAxisY1, traceColor, traceWidth);
    }

    if (ok && plotNow)
        plot();
    return ok;
}


// Add array of strings to allow the magPlot title to change?  e.g. include chan #
MultiplotSParameters::MultiplotSParameters(
    std::string plotTitle,
    std::string freqAxisLabel,
    double freqMin,
    double freqMax,
    double freqStep,
    UnwrapPhase unwrap,
    std::string magAxisLabel,
    double magMin,
    double magMax,
    double magStep,
    bool showKey,
    bool showGrid,
    int numRows,
    int numCols) :
    Multiplot((unwrap == UnwrapPhaseTwoPhaseWindows ? 3 : 2)*numRows, numCols, plotTitle)
{
    PerPlotT magPlot {
//        "Magnitude",        // Allow this to change if numCols > 1?  Traces can be labeled individually
        "", // Hide subplot title to make plots themselves larger
        showKey,
        showGrid,
        { // Axes
            { WhichAxisX1, { WhichAxisX1, ""/*freqAxisLabel.c_str()*/, freqMin, freqMax, freqStep } },
            { WhichAxisY1, { WhichAxisY1, magAxisLabel.c_str(),  magMin,  magMax, magStep  } }
        },
    };
    bool twoWindows(unwrap == UnwrapPhaseTwoPhaseWindows);
    PerPlotT phasePlot {   // 2nd plot: Phase
        "",     // "Phase",
        false /*showKey*/,
        showGrid,
        { // Axes
            { WhichAxisX1, { WhichAxisX1, twoWindows ? "" : freqAxisLabel.c_str(), freqMin, freqMax, freqStep } },
            { WhichAxisY1, { WhichAxisY1, "Phase [degrees]", -180.0, 180.0, 30.0 } }
        },
    };
    PerPlotT unrolledPhasePlot {   // 3rd plot: Phase Unrolled
        "",     // "Unrolled Phase",
        false /*showKey*/,
        showGrid,
        { // Axes
            { WhichAxisX1, { WhichAxisX1, freqAxisLabel.c_str(), freqMin, freqMax, freqStep } },
            { WhichAxisY1, { WhichAxisY1, "Unrolled Phase [deg]", 0.0, 0.0 } } // Y axis autorange
        },
    };
    int numSubRows = twoWindows ? 3 : 2;
    int totalRows = numRows*numSubRows;
    int numPlots = totalRows*numCols;
    PerPlotTs::iterator iii = _perPlot.begin();
    for (int row = 0; row < numRows; ++ row) {
        for (int col = 0; col < numCols; ++col) {
            *iii++ = magPlot;
            switch (unwrap) {
            default:
                std::cout << __FILE__ " " STRINGIFY(__LINE__) ": Error: Unhandled case for UnwrapPhase: " << (int)unwrap << std::endl;
            case UnwrapPhaseOff:
                *iii++ = phasePlot;
                break;
            case UnwrapPhaseOnePhaseWindow:
                *iii++ = unrolledPhasePlot;
                break;
            case UnwrapPhaseTwoPhaseWindows:
                *iii++ = phasePlot;
                *iii++ = unrolledPhasePlot;
                break;
            }
        }
    }
    initPlots(_perPlot);
}


// Plot Magnitude over Phase, given FloatS1D with complex (real, imag) data
// For legal traceColor names start ltxplot then type "show colornames"
// For trace width start ltxplot then type "test"
// row and col are for top left; phase is row+1 and unwrapped phase (if applicable) is row+2
bool MultiplotSParameters::addTraceSVRIStacked(
    UTL::FloatS1D const& freqs,
    double freqScale,
    UTL::FloatS1D const& cplx,
    char const *traceLabel,
    bool dBMag, bool plotNow, char const *uniqueId,
    UnwrapPhase unwrapPhase,
    int row, int col,
    char const *traceColor,
    char const *traceWidth,
    int numSegments)
{
    if (!uniqueId)
        uniqueId = traceLabel;
    std::string filename;
    bool ok = buildFreqCplxFile(
        filename, uniqueId, freqs, cplx,
        unwrapPhase != UnwrapPhaseOff,
        1/*cplx value per freq*/, nullptr/*headers*/, numSegments);
    if (ok) {
        int idx(rowColIdx(row, col));
        ok = addTrace(idx, filename, 1/*freq*/, 2/*real*/, traceLabel, uniqueId, dBMag ? ColumnType_RI_Log : ColumnType_RI_Mag, freqScale, 0.0/*yScale*/, WhichAxisX1, WhichAxisY1, traceColor, traceWidth);
        if (!ok)
            return ok;
        idx = rowColIdx(row+1, col);    // Mag above Phase
        int fileColY(UnwrapPhaseOnePhaseWindow == unwrapPhase? 4/*unrolled phase*/ : 2/*real*/);
        ColumnType fileColType(UnwrapPhaseOnePhaseWindow == unwrapPhase ? ColumnType_Scalar : ColumnType_RI_Phase);
        ok = addTrace(idx, filename, 1/*freq*/, fileColY, traceLabel, uniqueId, fileColType, freqScale, 0.0/*yScale*/, WhichAxisX1, WhichAxisY1, traceColor, traceWidth);
        if (UnwrapPhaseTwoPhaseWindows == unwrapPhase) {
            idx = rowColIdx(row+2, col);    // Mag above Phase
            ok = addTrace(idx, filename, 1/*freq*/, 4, traceLabel, uniqueId, ColumnType_Scalar, freqScale, 0.0/*yScale*/, WhichAxisX1, WhichAxisY1, traceColor, traceWidth);
        }

        if (ok && plotNow)
            plot();
    }
    return ok;
}

// Plot Magnitude over Phase, with optional Unwrapped Phase, given FloatS1Ds
// magPhase is in Polar format
// For legal traceColor names start ltxplot then type "show colornames"
// For trace width start ltxplot then type "test"
// row and col are for top left; phase is row+1 and unwrapped phase (if applicable) is row+2
bool MultiplotSParameters::addTraceSVMAStacked(UTL::FloatS1D const& freqs, double freqScale, UTL::FloatS1D const& magPhase, UTL::FloatS1D const& unwrappedPhase, char const *traceLabel, bool dBMag, bool plotNow, char const *uniqueId, int row, int col, char const *traceColor, char const *traceWidth)
{
    if (!uniqueId)
        uniqueId = traceLabel;
    std::string filename;
    bool ok = buildFreqCplxFile(filename, uniqueId, freqs, magPhase);
    if (ok) {
        int idx(rowColIdx(row, col));
        ok = addTrace(idx, filename, 1/*freq*/, 2/*mag*/  , traceLabel, uniqueId, dBMag ? ColumnType_Scalar_Log : ColumnType_Scalar, freqScale, 0.0/*yScale*/, WhichAxisX1, WhichAxisY1, traceColor, traceWidth);
        if (!ok)
            return ok;
        idx = rowColIdx(row+1, col);    // Mag above Phase
        ok = addTrace(idx, filename, 1/*freq*/, 3/*phase*/, traceLabel, uniqueId, ColumnType_Scalar, freqScale, 0.0/*yScale*/, WhichAxisX1, WhichAxisY1, traceColor, traceWidth);
        if (ok && UTL::UTL_VOID != unwrappedPhase) {
            if (buildFreqScalarFile(filename, (std::string(uniqueId)+"_UnwrappedPhase_").c_str(), freqs, unwrappedPhase)) {
                idx = rowColIdx(row+2, col);    // Unwrapped Phase below Phase
                ok = addTrace(idx, filename, 1/*freq*/, 2/*phase*/, traceLabel, uniqueId, ColumnType_Scalar, freqScale, 0.0/*yScale*/, WhichAxisX1, WhichAxisY1, traceColor, traceWidth);
            }
        }
        if (ok && plotNow)
            plot();
    }
    return ok;
}

// Plot Magnitude over Phase, with optional Unwrapped Phase, given a file (optional phase in SV)
// File is in RI format, with no phase wrapping
// For legal traceColor names start ltxplot then type "show colornames"
// For trace width start ltxplot then type "test"
// row and col are for top left; phase is row+1 and unwrapped phase (if applicable) is row+2
// return value is "ok"
bool MultiplotSParameters::addTraceFileRIStacked(std::string const& filenameRI, int fileColNum, double freqScale, UTL::FloatS1D const& freqs, UTL::FloatS1D const& unwrappedPhase, char const *traceLabel, bool dBMag, bool plotNow, char const *uniqueId, int row, int col, char const *traceColor, char const *traceWidth)
{
    if (!uniqueId)
        uniqueId = traceLabel;
    int idx(rowColIdx(row, col));
    bool ok;
    ok = addTrace(idx, filenameRI, 1/*freq*/, fileColNum, traceLabel, uniqueId, dBMag ? ColumnType_RI_Log : ColumnType_RI_Mag,   freqScale, 0.0/*yScale*/, WhichAxisX1, WhichAxisY1, traceColor, traceWidth);
    if (!ok)
        return ok;
    idx = rowColIdx(row+1, col);    // Mag above Phase
    ok = addTrace(idx, filenameRI, 1/*freq*/, fileColNum, traceLabel, uniqueId, ColumnType_RI_Phase, freqScale, 0.0/*yScale*/, WhichAxisX1, WhichAxisY1, traceColor, traceWidth);
    if (ok &&UTL::UTL_VOID != unwrappedPhase) {
        std::string filename;
        if (buildFreqScalarFile(filename, (std::string(uniqueId)+"_UnwrappedPhase_").c_str(), freqs, unwrappedPhase)) {
            idx = rowColIdx(row+2, col);    // Unwrapped Phase below Phase
            ok = addTrace(idx, filename, 1/*freq*/, 2/*phase*/, traceLabel, uniqueId, ColumnType_Scalar, freqScale, 0.0/*yScale*/, WhichAxisX1, WhichAxisY1, traceColor, traceWidth);
        }
    }
    if (ok && plotNow)
        plot();
    return ok;
}

// Plot Magnitude over Phase, with optional Unwrapped Phase, given a file (optional phase in SV)
// File is in MA format, with no phase wrapping
// For legal traceColor names start ltxplot then type "show colornames"
// For trace width start ltxplot then type "test"
// row and col are for top left; phase is row+1 and unwrapped phase (if applicable) is row+2
// return value is "ok"
bool MultiplotSParameters::addTraceFileMAStacked(std::string const& filenameMA, int fileColNum, double freqScale, UTL::FloatS1D const& freqs, UTL::FloatS1D const& unwrappedPhase, char const *traceLabel, bool dBMag, bool plotNow, char const *uniqueId, int row, int col, char const *traceColor, char const *traceWidth)
{
    if (!uniqueId)
        uniqueId = traceLabel;
    int idx(rowColIdx(row, col));
    bool ok;
    ok = addTrace(idx, filenameMA, 1/*freq*/, fileColNum, traceLabel, uniqueId, dBMag ? ColumnType_Scalar_Log : ColumnType_Scalar, freqScale, 0.0/*yScale*/, WhichAxisX1, WhichAxisY1, traceColor, traceWidth);
    if (!ok)
        return ok;
    idx = rowColIdx(row+1, col);    // Mag above Phase
    ok = addTrace(idx, filenameMA, 1/*freq*/, fileColNum+1, traceLabel, uniqueId, ColumnType_Scalar, freqScale, 0.0/*yScale*/, WhichAxisX1, WhichAxisY1, traceColor, traceWidth);
    if (ok && UTL::UTL_VOID != unwrappedPhase) {
        std::string filename;
        if (buildFreqScalarFile(filename, (std::string(uniqueId)+"_UnwrappedPhase_").c_str(), freqs, unwrappedPhase)) {
            idx = rowColIdx(row+2, col);    // Unwrapped Phase below Phase
            ok = addTrace(idx, filename, 1/*freq*/, 2/*phase*/, traceLabel, uniqueId, ColumnType_Scalar, freqScale, 0.0/*yScale*/, WhichAxisX1, WhichAxisY1, traceColor, traceWidth);
        }
    }
    if (ok && plotNow)
        plot();
    return ok;
}


template <class T>
T* PersistentMultiplotsBase<T>::get(typename Multiplot::PinIdxPair const& pip)
{
    typename PinIdxMap::iterator pimi(_pim.find(pip));
    if (_pim.end() == pimi)
        return nullptr;
    return pimi->second;
}

// Could we use "&&" move operator with mplot?  Figure out args to use emplace?
template <class T>
T* PersistentMultiplotsBase<T>::addOrReplace(Multiplot::PinIdxPair const& pip, T const& mplot)
{
    typename PinIdxMap::iterator pimi(_pim.find(pip));
    if (_pim.end() != pimi)
        _pim.erase(pimi);
    typename std::list<T>::iterator iii;
    iii = _instances.insert(_instances.end(), mplot);
    if (iii != _instances.end()) {
        PinIdxMapInsert newval = _pim.insert(std::pair<Multiplot::PinIdxPair, T*>(pip, &*iii));
        if (newval.second)
            return newval.first->second;
    }
    std::cout << __FILE__ " " STRINGIFY(__LINE__) ": Insertion of new gnuplot instance failed for (" << (char const*)pip.first.GetName() << ", " << pip.second << ")" << std::endl;
    return nullptr;
}

template <class T>
void PersistentMultiplotsBase<T>::clear(Multiplot::PinIdxPair const& pip)
{
    typename PinIdxMap::iterator pimi(_pim.find(pip));
    if (_pim.end() == pimi)
        return;
    _pim.erase(pimi);
    // erase list instance also - but need pim to hold an iterater into the list to do that - unless do an O(n) search
}
