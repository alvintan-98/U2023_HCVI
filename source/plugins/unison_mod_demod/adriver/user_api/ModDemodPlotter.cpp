///////////////////////////////////////////////////////////////////
// Name:          PlotWrapper.cpp
// Purpose:       Unison Plotter Wrapper
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev           Date            Comment
// 1.01          Mar 28, 2012    Modified Spectrum() to calculate x-axis scaling
// dynamically from the data
// 1.0           Oct 07, 2011    Created
///////////////////////////////////////////////////////////////////

#include "UTL_ModDemodPlotter.h"
#include "Unison.h"
#include <stdio.h>

namespace UTL {
    namespace APPS {
         namespace VSAPlotter {

PlotWrapper PLOT;

// To keep track of workspace handles
std::map<StringS, int> WorkspaceNameToHandleMap;
std::map<StringS, int> PlotNameToHandleMap;

PlotWrapper::PlotWrapper()
    : m_backgroundColor(-1)
{
    DefaultConstellationConfig = GetConfigConstellation();
    DefaultLineConfig          = GetConfigLine();
    DefaultXYConfig            = GetConfigXY();
    Default3DConfig            = GetConfig3D();
    DefaultLogConfig           = GetConfigLog();
    DefaultTextConfig          = GetConfigText();
}

PlotWrapper::~PlotWrapper()
{
}

PlotConfiguration PlotWrapper::GetConfigLine()
{
    PlotConfiguration pconfig;

    pconfig.xaxisconfig.Mode          = PLOT_SCALE_ON_FIRST; // PLOT_AUTO_SCALE;
    pconfig.xaxisconfig.Label         = "";
    pconfig.xaxisconfig.Units         = "";
    pconfig.xaxisconfig.Multiplier    = 1.0;
    pconfig.xaxisconfig.Offset        = 0.0;
    pconfig.xaxisconfig.TotalTicks    = 10;
    pconfig.xaxisconfig.NumMajorTicks = 5;
    pconfig.xaxisconfig.Width         = 6;
    pconfig.xaxisconfig.Precision     = -1;
    pconfig.xaxisconfig.Min           = UTL_VOID;
    pconfig.xaxisconfig.Max           = UTL_VOID;
    pconfig.xaxisconfig.DisplayAsLog  = false;

    pconfig.yaxisconfig.Mode          = PLOT_SCALE_ON_FIRST; // PLOT_AUTO_SCALE;
    pconfig.yaxisconfig.Label         = "";
    pconfig.yaxisconfig.Units         = "";
    pconfig.yaxisconfig.Multiplier    = 1.0;
    pconfig.yaxisconfig.Offset        = 0.0;
    pconfig.yaxisconfig.TotalTicks    = 10;
    pconfig.yaxisconfig.NumMajorTicks = 5;
    pconfig.yaxisconfig.Width         = 0;
    pconfig.yaxisconfig.Precision     = 6;
    pconfig.yaxisconfig.Min           = UTL_VOID;
    pconfig.yaxisconfig.Max           = UTL_VOID;
    pconfig.yaxisconfig.DisplayAsLog  = false;

    pconfig.dataconfig.Type              = LINE_PLOT;
    pconfig.dataconfig.Color             = -1;
    pconfig.dataconfig.Width             = 0;
    pconfig.dataconfig.Precision         = 3;
    pconfig.dataconfig.XAxisIndex        = 0;
    pconfig.dataconfig.YAxisIndex        = 0;
    pconfig.dataconfig.ZAxisIndex        = 0;
    pconfig.dataconfig.HistogramBinCount = 18;

    pconfig.plotconfig.Title           = "";
    pconfig.plotconfig.SubTitle        = "";
    pconfig.plotconfig.Type            = WAVEFORM_PLOT;
    pconfig.plotconfig.BGColor         = m_backgroundColor;
    pconfig.plotconfig.Persistence     = 1;
    pconfig.plotconfig.Legend          = PLOT_NO_LEGEND;
    pconfig.plotconfig.EnableVertGrid  = true;
    pconfig.plotconfig.EnableHorizGrid = true;
    pconfig.plotconfig.SwapXandY       = false;

    pconfig.viewtype = PLOT_DEFAULT_VIEW;

    return (pconfig);
}

PlotConfiguration PlotWrapper::GetConfigConstellation()
{
    PlotConfiguration pconfig;

    pconfig.xaxisconfig.Mode          = PLOT_AUTO_SCALE;
    pconfig.xaxisconfig.Label         = "";
    pconfig.xaxisconfig.Units         = "";
    pconfig.xaxisconfig.Multiplier    = 1.0;
    pconfig.xaxisconfig.Offset        = 0.0;
    pconfig.xaxisconfig.TotalTicks    = 0;
    pconfig.xaxisconfig.NumMajorTicks = 0;
    pconfig.xaxisconfig.Width         = 0;
    pconfig.xaxisconfig.Precision     = 2;
    pconfig.xaxisconfig.Min           = UTL_VOID;
    pconfig.xaxisconfig.Max           = UTL_VOID;
    pconfig.xaxisconfig.DisplayAsLog  = false;

    pconfig.yaxisconfig.Mode          = PLOT_AUTO_SCALE;
    pconfig.yaxisconfig.Label         = "";
    pconfig.yaxisconfig.Units         = "";
    pconfig.yaxisconfig.Multiplier    = 1.0;
    pconfig.yaxisconfig.Offset        = 0.0;
    pconfig.yaxisconfig.TotalTicks    = 0;
    pconfig.yaxisconfig.NumMajorTicks = 0;
    pconfig.yaxisconfig.Width         = 0;
    pconfig.yaxisconfig.Precision     = 2;
    pconfig.yaxisconfig.Min           = UTL_VOID;
    pconfig.yaxisconfig.Max           = UTL_VOID;
    pconfig.yaxisconfig.DisplayAsLog  = false;

    pconfig.dataconfig.Type              = PAIRS_CIRCLES_PLOT;
    pconfig.dataconfig.Color             = -1;
    pconfig.dataconfig.Width             = 1;
    pconfig.dataconfig.Precision         = 3;
    pconfig.dataconfig.XAxisIndex        = 0;
    pconfig.dataconfig.YAxisIndex        = 0;
    pconfig.dataconfig.ZAxisIndex        = 0;
    pconfig.dataconfig.HistogramBinCount = 18;

    pconfig.plotconfig.Title           = "Default";
    pconfig.plotconfig.SubTitle        = "";
    pconfig.plotconfig.Type            = WAVEFORM_PLOT;
    pconfig.plotconfig.BGColor         = m_backgroundColor;
    pconfig.plotconfig.Persistence     = 1;
    pconfig.plotconfig.Legend          = PLOT_NO_LEGEND;
    pconfig.plotconfig.EnableVertGrid  = false;
    pconfig.plotconfig.EnableHorizGrid = false;
    pconfig.plotconfig.SwapXandY       = false;

    pconfig.viewtype = PLOT_DEFAULT_VIEW;

    return (pconfig);
}

PlotConfiguration PlotWrapper::GetConfigText()
{
    PlotConfiguration pconfig;

    pconfig.dataconfig.Type = HTML_STRING;
    pconfig.plotconfig.Type = HTML_PLOT;

    return (pconfig);
}

PlotConfiguration PlotWrapper::GetConfigXY()
{
    PlotConfiguration pconfig;

    pconfig.dataconfig.Type    = PAIRS_PLUSES_PLOT;
    pconfig.plotconfig.Type    = WAVEFORM_PLOT;
    pconfig.plotconfig.BGColor = m_backgroundColor;

    return (pconfig);
}

PlotConfiguration PlotWrapper::GetConfigLog()
{
    PlotConfiguration pconfig;

    pconfig.dataconfig.Type           = LINE_PLOT;
    pconfig.xaxisconfig.DisplayAsLog  = true;
    pconfig.xaxisconfig.TotalTicks    = 12;
    pconfig.xaxisconfig.NumMajorTicks = 6;
    pconfig.yaxisconfig.TotalTicks    = 12;
    pconfig.yaxisconfig.NumMajorTicks = 6;
    pconfig.yaxisconfig.Precision     = 4;
    pconfig.plotconfig.Type           = WAVEFORM_PLOT;

    return (pconfig);
}

PlotConfiguration PlotWrapper::GetConfig3D()
{
    PlotConfiguration pconfig;
    pconfig.xaxisconfig.Label         = "x axis";
    pconfig.yaxisconfig.Label         = "y axis";
    pconfig.zaxisconfig.Label         = "z axis";
    pconfig.xaxisconfig.TotalTicks    = 12;
    pconfig.xaxisconfig.NumMajorTicks = 6;
    pconfig.yaxisconfig.TotalTicks    = 12;
    pconfig.yaxisconfig.NumMajorTicks = 6;
    pconfig.zaxisconfig.TotalTicks    = 12;
    pconfig.zaxisconfig.NumMajorTicks = 6;
    pconfig.plotconfig.Type           = WAVEFORM_3D;
    pconfig.plotconfig.BGColor        = 16; // Black
    pconfig.plotconfig.Legend         = PLOT_NO_LEGEND;
    pconfig.dataconfig.Type           = SURFACE_3D_PLOT;
    pconfig.dataconfig.Color          = -1; // Auto-color
    return (pconfig);
}


/**
 * Internal method to create concatenate the workspace and plot names
 */
StringS PlotWrapper::getUniquePlotName(const StringS &workspaceName, const StringS &plotName) const
{
    return (workspaceName + plotName);
}

/**
 * Internal method to check if the plot exists in our local map
 */
bool PlotWrapper::plotExists(const StringS &workspaceName, const StringS &plotName) const
{
    return (PlotNameToHandleMap.count(getUniquePlotName(workspaceName, plotName)) > 0);
}

/**
 * Internal method to fetch the workspace object
 */
PlotWS PlotWrapper::getWorkspace(const StringS &workspaceName)
{
    PlotWS workspace;
    int workspace_handle = -1;

    // Check if the workspace is new
    if (WorkspaceNameToHandleMap.count(workspaceName) == 0)
    {
        // Let the new workspace create its own handle
        workspace_handle = workspace.GetWorkspaceHandle();

        // Store the handle
        WorkspaceNameToHandleMap.insert(std::pair<StringS, int>(workspaceName, workspace_handle));
    }
    else
    {
        // The workspace already exists.  Get its handle from our map.
        workspace_handle = WorkspaceNameToHandleMap.find(workspaceName)->second;
    }
    
    // Get the actual workspace object
    return PlotWS::Find(workspace_handle);
}

/**
 * Internal method to fetch the plot object
 */
DataPlot PlotWrapper::getPlot(const StringS &workspaceName, const StringS &plotName)
{
    int plot_handle = -1;

    // Start with a new plot object
    DataPlot dataPlot(plotName);

    // Concatenate the workspace and plot names together
    StringS plot_id_string = getUniquePlotName(workspaceName, plotName);

    // Check if the plot is new
    if (PlotNameToHandleMap.count(plot_id_string) == 0)
    {
        // Let the new workspace create its own handle
        plot_handle = dataPlot.GetPlotHandle();

        // Store the handle
        PlotNameToHandleMap.insert(std::pair<StringS, int>(plot_id_string, plot_handle));
    }
    else
    {
        // The plot already exists.  Get its handle from our map.
        plot_handle = PlotNameToHandleMap.find(plot_id_string)->second;
    }

    // Return the plot object
    return DataPlot::Find(plot_handle);
}


/**
 * Internal method to handle all plotting
 */
void PlotWrapper::createPlot (const StringS &workspaceName,
                              const StringS &plotName,
                              const StringS &traceName,
                              const BasicVar &data,
                              bool lockedWorkspace,
                              PlotConfiguration &pconfig,
                              int xP, int yP, int width, int height)
{
    PlotWS   workspace;
    DataPlot dataPlot;

    bool workspaceIsNew = (WorkspaceNameToHandleMap.count(workspaceName) == 0);

    // Fetch the workspace
    workspace = getWorkspace(workspaceName);
    
    // Fetch the plot
    dataPlot = getPlot(workspaceName, plotName);

    // Make a workspace tab in TestTool
    if (!workspace.IsShownAsTab())
    {
        workspace.ResetWorkspace(lockedWorkspace);
        workspace.SetAsTab(workspaceName);
    }

    // Add plot to the filmstrip using the workspace name as the group
    if (!dataPlot.IsInFinder())
    {
        // Add plot to filmstrip
        dataPlot.AddToFinder(workspaceName);

        // Add plot to workspace
        if (lockedWorkspace)
            workspace.SetPlot(dataPlot, xP, yP, width, height);
        else
            workspace.AddPlot(dataPlot);
    }

    // Configure the data
    dataPlot.SetData       (traceName, data);
    dataPlot.ConfigurePlot (pconfig.plotconfig);
    dataPlot.ConfigureData (traceName, pconfig.dataconfig);

    // Configure the plot
    dataPlot.ConfigureAxis(X_PLOT_AXIS, 0, pconfig.xaxisconfig);
    dataPlot.ConfigureAxis(Y_PLOT_AXIS, 0, pconfig.yaxisconfig);
    dataPlot.ConfigureAxis(Z_PLOT_AXIS, 0, pconfig.zaxisconfig);

    // Give this workspace tab the active focus if it's new
    if (workspaceIsNew)
        workspace.SelectWorkspaceTab();      
}


// Basic Line Plot
void PlotWrapper::Basic(const StringS &workspaceName, 
                        const StringS &plotName, 
                        const StringS &traceName,
                        const BasicVar &data, 
                        PlotConfiguration &pconfig)
{
    createPlot (workspaceName,
                plotName,
                traceName,
                data,
                false,
                pconfig);
}

// Basic HTML display
void PlotWrapper::BasicHTML(const StringS &workspaceName,
                            const StringS &plotName,
                            const BasicVar &data,
                            PlotConfiguration &pconfig)
{
    PlotConfiguration textConfig;

    // If the config argument is omitted, use the default text config
    if (comparePlotConfigs(pconfig, defaultPlotConfiguration))
        textConfig = GetConfigText();
    else
        textConfig = pconfig;

    // Pass the arguments to the basic plot
    Basic(workspaceName, plotName, plotName, data, textConfig);
}

/*
 * Basic XY plot (plotName = traceName)
 */
void PlotWrapper::BasicXY(const StringS &workspaceName,
                          const StringS &plotName,
                          const BasicVar &datax,
                          const BasicVar &datay,
                          PlotConfiguration &pconfig)
{
    PlotConfiguration myConfig;

    // If the config argument is omitted, use the default XY config
    if (comparePlotConfigs(pconfig, defaultPlotConfiguration))
        myConfig = GetConfigXY();
    else
        myConfig = pconfig;

    BasicXY(workspaceName, plotName, plotName, datax, datay, myConfig);
}

/*
 * Basic XY plot (plotName = traceName)
 */
void PlotWrapper::BasicXY(const StringS &workspaceName, 
                          const StringS &plotName,
                          const BasicVar &dataxy,
                          PlotConfiguration &pconfig)
{
    PlotConfiguration myConfig;

    // If the config argument is omitted, use the default XY config
    if (comparePlotConfigs(pconfig, defaultPlotConfiguration))
        myConfig = GetConfigXY();
    else
        myConfig = pconfig;

    BasicXY(workspaceName, plotName, plotName, dataxy, myConfig);
}

/*
 * Basic XY plot (2x M1D)
 */
void PlotWrapper::BasicXY(const StringS &workspaceName,
                          const StringS &plotName,
                          const StringS &traceName,
                          const BasicVar &datax,
                          const BasicVar &datay,
                          PlotConfiguration &pconfig)
{
    FloatM1D dataFloatM1D;
    int arraySize = 0;
    
    // Need to interleave xy
    SV_CONFIG xConfig = datax.GetConfig();
    SV_CONFIG yConfig = datay.GetConfig();
    SV_TYPE   xType   = datax.GetType();
    SV_TYPE   yType   = datay.GetType();

    // Error checking
    if (xConfig != yConfig || xType != yType)
        return;

    // FloatM1D
    if (xConfig == SV_ARRAY_M1D && xType == SV_FLOAT)
    {
        FloatM1D xArray = datax.GetFloatM1D();
        FloatM1D yArray = datay.GetFloatM1D();
        
        arraySize = xArray.GetSize();
        
        // Error check
        if (arraySize != yArray.GetSize())
            return;

        dataFloatM1D.Resize(arraySize*2);

        for(int point=0; point < arraySize; ++point)
        {
            for (SiteIter site = ActiveSites.Begin(); !site.End(); ++site)
            {
                dataFloatM1D[*site][(point*2)]   = xArray[*site][point];
                dataFloatM1D[*site][(point*2)+1] = yArray[*site][point];
            }            
        }

        PlotConfiguration myConfig;

        // If the config argument is omitted, use the default XY config
        if (comparePlotConfigs(pconfig, defaultPlotConfiguration))
            myConfig = GetConfigXY();
        else
            myConfig = pconfig;

        // Pass the arguments to the basic plot
        Basic(workspaceName, plotName, traceName, dataFloatM1D, myConfig);
    }
    else
        std::cout << "\n\nWARNING: VSAPlotter only accepts FloatM1D for BasicXY with two arrays.  Use the single array (interleaved) version for different BasicVar types\n\n" << std::endl;
}

/*
 * Basic XY plot (M2D)
 */
void PlotWrapper::BasicXY(const StringS &workspaceName,
                          const StringS &plotName,
                          const StringS &traceName,
                          const BasicVar &dataxy,
                          PlotConfiguration &pconfig)
{

    PlotConfiguration myConfig;

    // If the config argument is omitted, use the default XY config
    if (comparePlotConfigs(pconfig, defaultPlotConfiguration))
        myConfig = GetConfigXY();
    else
        myConfig = pconfig;

    // Pass the arguments to the basic plot
    Basic(workspaceName, plotName, traceName, dataxy, myConfig);
}

void PlotWrapper::BasicLine(const StringS &workspaceName,
                            const StringS &plotName,
                            const StringS &traceName,
                            const std::vector<double> &data,
                            PlotConfiguration &pconfig)
{
    FloatS1D temparray(data.size());

    for (int i = 0; i < data.size(); i++)
        temparray[i] = data[i];

    BasicLine(workspaceName, plotName, traceName, temparray, pconfig);
}

void PlotWrapper::BasicLine(const StringS &workspaceName,
                            const StringS &plotName,
                            const StringS &traceName,
                            const std::vector<int> &data,
                            PlotConfiguration &pconfig)
{

    IntS1D temparray(data.size());
    for (int i = 0; i < data.size(); i++)
        temparray[i] = data[i];

    BasicLine(workspaceName, plotName, traceName, temparray, pconfig);
}

void PlotWrapper::BasicLine(const StringS &workspaceName,
                            const StringS &plotName,
                            const StringS &traceName,
                            const std::vector<std::complex<double>> &data,
                            PlotConfiguration &pconfig)
{
    FloatS1D temparray(data.size() * 2);
    for (int i = 0; i < data.size(); i++)
    {
        temparray[i * 2]     = std::real(data[i]);
        temparray[i * 2 + 1] = std::imag(data[i]);
    }

    BasicLine(workspaceName, plotName, traceName, temparray, pconfig);
}

/*
 * Basic Line plot
 */
void PlotWrapper::BasicLine(const StringS &workspaceName,
                            const StringS &plotName,
                            const StringS &traceName,
                            const BasicVar &data,
                            PlotConfiguration &pconfig)
{
    PlotConfiguration lineConfig;

    // If the config argument is omitted, use the default line config
    if (comparePlotConfigs(pconfig, defaultPlotConfiguration))
    {
        lineConfig                       = GetConfigLine();
        lineConfig.xaxisconfig.Precision = 5;
        lineConfig.plotconfig.Title      = plotName;
        lineConfig.plotconfig.SubTitle   = "";

        Basic(workspaceName, plotName, traceName, data, lineConfig);
    }
    else
        Basic(workspaceName, plotName, traceName, data, pconfig);
}

/*
 * Basic Log plot
 */
void PlotWrapper::BasicLog(const StringS &workspaceName,
                           const StringS &plotName,
                           const StringS &traceName,
                           const BasicVar &dataxy,
                           PlotConfiguration &pconfig)
{
    if (comparePlotConfigs(pconfig, defaultPlotConfiguration))
        printf("BasicLog using default config\n");

    Basic(workspaceName, plotName, traceName, dataxy, pconfig);
}

/*
 * Basic 3D plot
 */
void PlotWrapper::Basic3D(const StringS &workspaceName,
                          const StringS &plotName,
                          const StringS &traceName,
                          const BasicVar &dataxyz,
                          PlotConfiguration &pconfig)
{
    Basic(workspaceName, plotName, traceName, dataxyz, pconfig);
}

/*
 * -------------------------------------------
 * LOCKED WORKSPACE API
 * -------------------------------------------
 */

// Basic Locked Plot
void PlotWrapper::Locked(const StringS &workspaceName,
                         const StringS &plotName,
                         const StringS &traceName,
                         const BasicVar &data, 
                         const int &xP, const int &yP, const int &width, const int &height,
                         PlotConfiguration &pconfig)
{
    createPlot (workspaceName,
                plotName,
                traceName,
                data,
                true,
                pconfig,
                xP, yP, width, height);
}

/*
 * Locked workspace -- Basic Line plot
 */
void PlotWrapper::LockedLine(const StringS &workspaceName,
                             const StringS &plotName,
                             const StringS &traceName,
                             const BasicVar &data,
                             const int &XP, const int &YP, const int &width, const int &height,
                             PlotConfiguration &pconfig)
{
    PlotConfiguration lineConfig;

    // If the config argument is omitted, use the default line config
    if (comparePlotConfigs(pconfig, defaultPlotConfiguration))
    {
        lineConfig                       = GetConfigLine();
        lineConfig.xaxisconfig.Precision = 5;
        lineConfig.plotconfig.Title      = plotName;
        lineConfig.plotconfig.SubTitle   = "";

        Locked(workspaceName, plotName, traceName, data, XP, YP, width, height, lineConfig);
    }
    else
        Locked(workspaceName, plotName, traceName, data, XP, YP, width, height, pconfig);
}

// Locked workspace -- Basic HTML display
void PlotWrapper::LockedHTML(const StringS &workspaceName, 
                             const StringS &plotName,
                             const BasicVar &data,
                             const int &xP, const int &yP, const int &width, const int &height,
                             PlotConfiguration &pconfig)
{
    PlotConfiguration textConfig;

    // If the config argument is omitted, use the default text config
    if (comparePlotConfigs(pconfig, defaultPlotConfiguration))
        textConfig = GetConfigText();
    else
        textConfig = pconfig;

    // Pass the arguments to the basic locked plot
    Locked(workspaceName, plotName, plotName, data, xP, yP, width, height, textConfig);
}

// Locked workspace -- XY pairs plot
void PlotWrapper::LockedXY(const StringS &workspaceName,
                           const StringS &plotName,
                           const StringS &traceName,
                           const BasicVar &dataxy,
                           const int &XP, const int &YP, const int &width, const int &height,
                           PlotConfiguration &pconfig)
{
    PlotConfiguration myConfig;

    // If the config argument is omitted, use the default text config
    if (comparePlotConfigs(pconfig, defaultPlotConfiguration))
        myConfig = GetConfigXY();
    else
        myConfig = pconfig;

    Locked(workspaceName, plotName, traceName, dataxy, XP, YP, width, height, myConfig);
}

/*
 * Time Domain plot
 */
void PlotWrapper::TimeArray(const StringS &workspaceName, const StringS &plotName, const StringS &traceName,
                            const BasicVar &data, const FloatS &FS)
{
    /*
     * Driver math for calculating the axis scaling
     * (Value * Multiplier)/Units + Offset
     */

    PlotConfiguration pconfig = GetConfigLine();

    // Calculate the unit prefix from the incoming sampling rate
    StringS unitPrefix = calculatePrefix(1. / FS);

    // Override the defaults
    if (unitPrefix != "")
    {
        pconfig.xaxisconfig.Units      = unitPrefix + "s";
        pconfig.xaxisconfig.Label      = "Time";
        pconfig.xaxisconfig.Multiplier = 1. / FS;
        pconfig.xaxisconfig.Offset     = 0.0;
    }

    pconfig.xaxisconfig.Precision = 5;

    // Get SV unit field (if the user programmed it) and use it to label the y-axis
    StringS yUnits = getSvUnits(data);

    if (yUnits == "")
        pconfig.yaxisconfig.Label = "";
    else
        pconfig.yaxisconfig.Label = yUnits;

    pconfig.plotconfig.Title    = plotName;
    pconfig.plotconfig.SubTitle = "";

    Basic(workspaceName, plotName, traceName, data, pconfig);
}

void PlotWrapper::Constellation(const StringS &workspaceName, const StringS &plotName, const StringS &traceName,
                                std::vector<std::complex<double>> &data, const BoolS trajectory)
{
    FloatS1D uniData(data.size() * 2);
    for (int i = 0; i < data.size(); i++)
    {
        uniData[i * 2]     = std::real(data[i]);
        uniData[i * 2 + 1] = std::imag(data[i]);
    }

    Constellation(workspaceName, plotName, traceName, uniData, trajectory);
}

void PlotWrapper::Constellation(const StringS &workspaceName, const StringS &plotName, const StringS &traceName,
                                const BasicVar &data, const BoolS trajectory)
{
    PlotConfiguration pconfig   = GetConfigConstellation();
    pconfig.plotconfig.Title    = plotName;
    pconfig.plotconfig.SubTitle = "";

    if (trajectory)
    {
        pconfig.dataconfig.Type = PAIRS_LINE_PLOT;
        StringS new_trace_name  = traceName + " w/trajectory";

        Basic(workspaceName, plotName, new_trace_name, data, pconfig);
    }

    pconfig.dataconfig.Type = PAIRS_PLUSES_PLOT;

    Basic(workspaceName, plotName, traceName, data, pconfig);
}

void PlotWrapper::Spectrum(const StringS &workspaceName,
                           const StringS &plotName,
                           const StringS &traceName,
                           const BasicVar &data,
                           const FloatS &fourier_freq,
                           const FloatS &offset_freq)
{
    /*
     * Driver math for calculating the axis scaling
     * (Value * Multiplier)/Units + Offset
     */
    StringS           xUnits;
    PlotConfiguration pconfig = GetConfigLine();

    // Override the defaults
    pconfig.xaxisconfig.Precision = 4;
    pconfig.yaxisconfig.Precision = 4;

    // Get the SV unit fields (if the user programmed them) and use it to label
    // each axis
    if (fourier_freq > offset_freq)
        xUnits = calculatePrefix(fourier_freq * calculateSize(data));
    else
        xUnits = calculatePrefix(offset_freq * calculateSize(data));

    // Only display the x-axis labels if the user supplied a fourier freq
    if (fourier_freq != 1)
    {
        pconfig.xaxisconfig.Label      = "Frequency";
        pconfig.xaxisconfig.Multiplier = fourier_freq;
        pconfig.xaxisconfig.Units      = xUnits + "Hz";
        pconfig.xaxisconfig.Offset     = offset_freq / calculateScale(xUnits);
    }

    StringS yUnits = getSvUnits(data);
    if (yUnits == "")
        pconfig.yaxisconfig.Label = "Amplitude";
    else
        pconfig.yaxisconfig.Label = yUnits;

    pconfig.plotconfig.Title    = plotName;
    pconfig.plotconfig.SubTitle = "";

    Basic(workspaceName, plotName, traceName, data, pconfig);
}

void PlotWrapper::Text(const StringS &workspaceName, const StringS &plotName, const StringS &text_data)
{
    PlotConfiguration pconfig = GetConfigText();

    BasicHTML(workspaceName, plotName, text_data, pconfig);
}

void PlotWrapper::ClearText(const StringS &workspaceName, const StringS &plotName)
{
    // NOTE:  this does not seem to update the plot UI (assume it's a bug)
    
    if (plotExists(workspaceName, plotName))
    {
        DataPlot dataPlot = getPlot(workspaceName, plotName);

        // Clear the data
        dataPlot.RemoveData(plotName, true);
    }
}

StringS PlotWrapper::GetText(const StringS &workspaceName, const StringS &plotName)
{
    StringS thestring("");
    BasicVar datavar;

    if (plotExists(workspaceName, plotName))
    {
        DataPlot dataPlot = getPlot(workspaceName, plotName);

        // Check to make sure we have some data
        if (dataPlot.GetNumData()) 
        {
            datavar = dataPlot.GetData(plotName);

            if (datavar == UTL_VOID)
                return ("");

            thestring = datavar.GetStringS();
        }
    }

    return thestring;
}

void PlotWrapper::AddText(const StringS &workspaceName, const StringS &plotName, const StringS &text_data)
{
    StringS textToAdd;
    
    textToAdd = GetText(workspaceName, plotName);
    textToAdd += text_data;

    Text(workspaceName, plotName, textToAdd);
}

void PlotWrapper::AddTextHeader(const StringS &workspaceName, const StringS &plotName, const StringS &header_text,
                                TextHeadingLevel lvl)
{
    StringS ExistingText = GetText(workspaceName, plotName);
    StringS HeadingTagBegin, HeadingTagEnd;
    switch (lvl)
    {
    case H1:
        HeadingTagBegin = "<H1>";
        HeadingTagEnd   = "</H1>";
        break;
    case H2:
        HeadingTagBegin = "<H2>";
        HeadingTagEnd   = "</H2>";
        break;
    case H3:
        HeadingTagBegin = "<H3>";
        HeadingTagEnd   = "</H3>";
        break;
    case H4:
        HeadingTagBegin = "<H4>";
        HeadingTagEnd   = "</H4>";
        break;
    case H5:
        HeadingTagBegin = "<H5>";
        HeadingTagEnd   = "</H5>";
        break;
    case H6:
        HeadingTagBegin = "<H6>";
        HeadingTagEnd   = "</H6>";
        break;
    default:
        HeadingTagBegin = "<H6>";
        HeadingTagEnd   = "</H6>";
        break;
    }

    ExistingText += HeadingTagBegin + header_text + HeadingTagEnd;

    Text(workspaceName, plotName, ExistingText);
}

// Determine best axis scale factor from a given frequency
StringS PlotWrapper::calculatePrefix(const FloatS &value)
{
    if (value >= 1e12)
        return ("T");
    else if (value >= 1000000000.0)
        return ("G");
    else if (value >= 1000000.0)
        return ("M");
    else if (value >= 1000.0)
        return ("k");
    else if (value >= 1.0)
        return ("");
    else if (value >= 1e-5)
        return ("m");
    else if (value >= 1e-8)
        return ("u");
    else if (value >= 1e-11)
        return ("n");
    else if (value >= 1e-14)
        return ("p");
    else if (value > 1e-17)
        return ("f");
    else
        return ("");
}

// Determine best axis scale factor from a given frequency
FloatS PlotWrapper::calculateScale(const StringS &prefix)
{
    if (prefix == "T")
        return (1e12);
    else if (prefix == "G")
        return (1e9);
    else if (prefix == "M")
        return (1e6);
    else if (prefix == "k" || prefix == "K")
        return (1e3);
    else if (prefix == "")
        return (1);
    else if (prefix == "m")
        return (1e-3);
    else if (prefix == "u")
        return (1e-6);
    else if (prefix == "n")
        return (1e-9);
    else if (prefix == "p")
        return (1e-12);
    else if (prefix == "f")
        return (1e-15);
    else
        return (1);
}

// Determine best axis scale factor from a given frequency
FloatS PlotWrapper::calculateSize(const BasicVar &data)
{
    SV_TYPE sv_type = data.GetType();

    if (sv_type == UTL::SV_FLOAT)
    {
        if (data.GetConfig() == SV_ARRAY_S1D)
            return (data.GetFloatS1D().GetSize());
        if (data.GetConfig() == SV_ARRAY_S2D)
            return (data.GetFloatS2D().GetSize());
        if (data.GetConfig() == SV_ARRAY_M1D)
            return (data.GetFloatM1D().GetSize());
        if (data.GetConfig() == SV_ARRAY_M2D)
            return (data.GetFloatM2D().GetSize());
    }

    return (0);
}

// Pull the SV units out of a BasicVar
StringS PlotWrapper::getSvUnits(const BasicVar &data)
{
    SV_TYPE sv_type = data.GetType();

    if (sv_type == UTL::SV_FLOAT)
    {
        if (data.GetConfig() == SV_ARRAY_S1D)
            return (data.GetFloatS1D().GetUnits());
        if (data.GetConfig() == SV_ARRAY_S2D)
            return (data.GetFloatS2D().GetUnits());
        if (data.GetConfig() == SV_ARRAY_M1D)
            return (data.GetFloatM1D().GetUnits());
        if (data.GetConfig() == SV_ARRAY_M2D)
            return (data.GetFloatM2D().GetUnits());
    }

    return ("");
}

void PlotWrapper::SetGlobalBackgroundColor(const int &bgColor) 
{ 
    m_backgroundColor = bgColor; 
}

void PlotWrapper::PrintSvType(SV_TYPE the_type)
{
    switch (the_type)
    {
    case SV_TYPE_NONE:
        printf("SV TYPE NONE\n");
        break;
    case SV_INT:
        printf("SV INT\n");
        break;
    case SV_UINT:
        printf("SV UINT\n");
        break;
    case SV_FLOAT:
        printf("SV FLOAT\n");
        break;
    case SV_BOOL:
        printf("SV BOOL\n");
        break;
    case SV_STRING:
        printf("SV STRING\n");
        break;
    case SV_PIN:
        printf("SV PIN\n");
        break;
    case SV_OBJECT:
        printf("SV OBJECT\n");
        break;
    case SV_ENUM:
        printf("SV ENUM\n");
        break;
    case SV_ARRAY_OF:
        printf("SV ARRAY OF\n");
        break;
    default:
        break;
    }
}

void PlotWrapper::ClearPlot(const StringS &workspaceName, const StringS &plotName)
{
    // NOTE:: similar to ClearText this does not seem to update the UI (the actual plot).
    if (plotExists(workspaceName, plotName))
    {
        DataPlot dataPlot = getPlot(workspaceName, plotName);
        dataPlot.ClearPlot();
    }
}

void PlotWrapper::DeleteWorkspace(const StringS &workspaceName)
{
    PlotWS workspace;
    int workspace_handle = -1;

    // Lookup the workspace handle
    if (WorkspaceNameToHandleMap.count(workspaceName))
    {
        // The workspace already exists.  Get its handle from our map.
        workspace_handle = WorkspaceNameToHandleMap.find(workspaceName)->second;

        // Delete the workspace and remove it and its plots from our local maps
        // Get the workspace object
        workspace = PlotWS::Find(workspace_handle);  

        // Delete the workspace
        workspace.ResetWorkspace(workspace.IsLocked());
        
        // Remove the workspace from our storage
        WorkspaceNameToHandleMap.erase(workspaceName);

        // Remove all the workspace's plots from our storage
        for (auto plotIter = PlotNameToHandleMap.cbegin(), next_it = plotIter; plotIter != PlotNameToHandleMap.cend(); plotIter = next_it)
        {
            ++next_it;

            // If the "plot name" starts with the workspace name delete it
            if (plotIter->first.Find(workspaceName) == 0)
                PlotNameToHandleMap.erase(plotIter);               
        }
    }
}

void PlotWrapper::DeleteAllWorkspaces()
{
    // Delete all workspaces
    PlotWS::ResetAllWorkspaces();
    
    // Clear all our local storage
    PlotNameToHandleMap.clear();
    WorkspaceNameToHandleMap.clear();
}

/**
 * CompareDefaults --
 */
bool PlotWrapper::comparePlotConfigs(const PlotConfiguration &pConfig1, const PlotConfiguration &pConfig2)
{
    if (pConfig1.dataconfig.Type           != pConfig2.dataconfig.Type || 
        pConfig1.plotconfig.Type           != pConfig2.plotconfig.Type ||
        pConfig1.plotconfig.BGColor        != pConfig2.plotconfig.BGColor ||
        pConfig1.plotconfig.Title          != pConfig2.plotconfig.Title ||
        pConfig1.plotconfig.SubTitle       != pConfig2.plotconfig.SubTitle ||
        pConfig1.xaxisconfig.Label         != pConfig2.xaxisconfig.Label ||
        pConfig1.xaxisconfig.Units         != pConfig2.xaxisconfig.Units ||
        pConfig1.xaxisconfig.TotalTicks    != pConfig2.xaxisconfig.TotalTicks ||
        pConfig1.xaxisconfig.NumMajorTicks != pConfig2.xaxisconfig.NumMajorTicks ||
        pConfig1.xaxisconfig.Width         != pConfig2.xaxisconfig.Width ||
        pConfig1.yaxisconfig.Label         != pConfig2.yaxisconfig.Label ||
        pConfig1.yaxisconfig.Units         != pConfig2.yaxisconfig.Units ||
        pConfig1.yaxisconfig.TotalTicks    != pConfig2.yaxisconfig.TotalTicks ||
        pConfig1.yaxisconfig.NumMajorTicks != pConfig2.yaxisconfig.NumMajorTicks ||
        pConfig1.yaxisconfig.Width         != pConfig2.yaxisconfig.Width)
        return (false);
    else
        return (true);
}


DataPlot PlotWrapper::GetDataPlot     (const StringS &workspaceName, const StringS &plotName)
{
    return  ( getPlot(workspaceName, plotName)  );
}

        }; // namespace VSAPlotter
    }; // namespace APPS
}; // namespace UTL         
