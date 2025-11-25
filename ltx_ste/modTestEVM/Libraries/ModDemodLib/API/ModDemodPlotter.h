///////////////////////////////////////////////////////////////////
// Name:          PlotWrapper.h
// Purpose:       Unison Plotter Wrapper
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev          Date            Comment
// ---          ----            -------
// 0.4          May 8, 2014     Modified BasicXY to behave like LockedXY
// 0.3          Mar 5, 2014     Added vector plotting opts
// 0.2          Feb 6, 2012     Updated
// 0.1          Oct 7, 2011     Created
///////////////////////////////////////////////////////////////////
 
 
#ifndef _MOD_PLOT_WRAPPER_H_
#define _MOD_PLOT_WRAPPER_H_

#include "Unison.h"
#include "ModDemodPlotSocket.h"
#include <stdio.h>
#include <vector>
#include <complex>

namespace VSAPlotter {

///@brief A struct encapsulating configuration data for a plot
typedef struct
{
     PlotAxisConfig xaxisconfig; 	///< x axis configuration parameters
     PlotAxisConfig yaxisconfig;	///< y axis configuration parameters
     PlotAxisConfig zaxisconfig;	///< z axis configuration parameters
     PlotDataConfig dataconfig;		///< data configuration parameters
     PlotConfig     plotconfig;		///< overall plot configuration parameters
     PLOT_VIEW_TYPE viewtype;		///< specifies the type of view
}  PlotConfiguration;

///Heading levels for the HTML display
enum TextHeadingLevel   {H1, H2, H3, H4, H5, H6};	 

///Fonts available for the HTML display
enum TextFonts          {HELVETICA, TIMES, COURIER}; 

static PlotConfiguration defaultPlotConfiguration;


///\brief Data Analysis Tool API wrapper
///
///This object provides a simplified wrapper for the DataAnalysis tool API. 
///
///For example:
///\code
///FloatS1D myArray(Nsamples, 0.0);
///FloatS1D myArray2(Nsamples, 1.0);
///VSAPlotter::PLOT.BasicLine("MyTabName", "MyPlotName", "trace1", myArray);  //Plots a simple line plot
///VSAPlotter::PLOT.BasicLine("MyTabName", "MyPlotName", "trace2" myArray2); //Adds another trace to the plot above
///VSAPlotter::PLOT.BasicLine("MyTabName", "NewPlotName", "trace1" ,myArray2); //Creates another plot within the workspace and adds myArray2 as a trace
///
///PlotConfiguration myConfig = VSAPlotter::GetConfigLine(); //Retrieve the default configuration of a line plot
///myconfig.xaxisconfig.Units = "Hz"; //set the x-axis units
///myconfig.xaxisconfig.Multiplier = 10.0; //set the x-axis multiplier
///VSAPlotter::PLOT.BasicLine("MyTabName", "ModifiedPlotName", "trace", myArray2, myconfig); //Create a plot with myArray2 using a modified plot configuration
///\endcode
class PlotWrapper
{
  public:
    PlotWrapper();
   ~PlotWrapper();

    // Pre-built setups for common plot types
    ///\brief Get the default plot configuration for a constellation plot
    PlotConfiguration GetConfigConstellation();
    
    ///\brief Get the default plot configuration for a line plot
    PlotConfiguration GetConfigLine();
    
    ///\brief Get the default plot configuration for a log line plot
    PlotConfiguration GetConfigLog();
    
    ///\brief Get the default text plot configuration
    PlotConfiguration GetConfigText();
    
    ///\brief Get the default configuration for a XY plot
    PlotConfiguration GetConfigXY();
    
    ///\brief Get the default configuration for a 3D plot
    PlotConfiguration GetConfig3D();

    ///\brief Sets the background color of all plots
    ///
    ///@param [in] bgColor Background Color value. Default is -1 (auto)
    void SetGlobalBackgroundColor(const int &bgColor);
    
    ///\brief Get the current background color
    int  GetGlobalBackgroundColor() const {return m_backgroundColor;};

    // Generic plotting functions
    ///\brief Add data to the DataAnalysis tool.
    ///
    ///Add data to the DataAnalysis tool. This is the lowest level plot API in this wrapper. The type of plot
    ///which will appear in the tool depends on the PlotConfiguration passed as the last argument. See GetConfigLine()  , GetConfigConstellation() , GetConfigText() , etc. for 
    ///retrieving default configurations for the various plot types. PlotConfigurations may also be defined by the user for customization.
    ///
    ///@param [in] workspace_name Name of the DataAnalysis workspace where the data shall be added. The workspace is the "tab" in the data analysis tool. The workspace will be created if required.
    ///@param [in] plot_name Name of the plot window within the specified workspace where the data shall be added. The plot will be created if required.
    ///@param [in] trace_name Name which will be assigned to the dataset within the specified plot window and workspace. 
    ///@param [in] data Data to be displayed in the plot
    ///@param [in] pconfig PlotConfiguration which defines the characteristics of the workspace, plot and trace. 
    void Basic       (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &data,                         PlotConfiguration &pconfig);
   
    ///\brief Add HTML data to the DataAnalysis tool.
    ///
    ///Add HTML data to the DataAnalysis tool. NOTE: HTML text will not be added to plot windows already containing  non-HTML plot types. 
    ///
    ///@param [in] workspace_name Name of the DataAnalysis workspace where the data shall be added. The workspace is the "tab" in the data analysis tool. The workspace will be created if required.
    ///@param [in] plot_name Name of the plot window within the specified workspace where the data shall be added. The plot will be created if required.
    ///@param [in] trace_name Name which will be assigned to the dataset within the specified plot window and workspace. 
    ///@param [in] data Data to be displayed in the plot. This parameter should be a StringS variable containing HTML text. 
    ///@param [in] pconfig Optional PlotConfiguration which defines the characteristics of the workspace, plot and trace. 
    void BasicHTML   (const StringS &workspace_name, const StringS &plot_name,                            const BasicVar &data,                         PlotConfiguration &pconfig=defaultPlotConfiguration);
    
    
     ///\brief Add data to the DataAnalysis tool as a line plot
    ///
    ///Add data to the DataAnalysis tool as a line plot 
    ///
    ///@param [in] workspace_name Name of the DataAnalysis workspace where the data shall be added. The workspace is the "tab" in the data analysis tool. The workspace will be created if required.
    ///@param [in] plot_name Name of the plot window within the specified workspace where the data shall be added. The plot will be created if required.
    ///@param [in] trace_name Name which will be assigned to the dataset within the specified plot window and workspace. 
    ///@param [in] data Data to be displayed in the plot. The data provided here must be a Unison structured variable
    ///@param [in] pconfig Optional PlotConfiguration which defines the characteristics of the workspace, plot and trace.
    void BasicLine   (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &data,                         PlotConfiguration &pconfig=defaultPlotConfiguration);//GetConfigLog());
    
     ///\brief Add data to the DataAnalysis tool as a line plot
    ///
    ///Add a vector of double precision floats to the DataAnalysis tool as a line plot 
    ///
    ///@param [in] workspace_name Name of the DataAnalysis workspace where the data shall be added. The workspace is the "tab" in the data analysis tool. The workspace will be created if required.
    ///@param [in] plot_name Name of the plot window within the specified workspace where the data shall be added. The plot will be created if required.
    ///@param [in] trace_name Name which will be assigned to the dataset within the specified plot window and workspace. 
    ///@param [in] data Data to be displayed in the plot. The data provided here must be a STL vector of doubles.
    ///@param [in] pconfig Optional PlotConfiguration which defines the characteristics of the workspace, plot and trace.
    void BasicLine   (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const std::vector<double> &data,                         PlotConfiguration &pconfig=defaultPlotConfiguration);//GetConfigLog());
    
    
    ///\brief Add complex data to the DataAnalysis tool as a line plot
    ///
    ///Add a vector of complex double precision floats to the DataAnalysis tool as a line plot 
    ///
    ///@param [in] workspace_name Name of the DataAnalysis workspace where the data shall be added. The workspace is the "tab" in the data analysis tool. The workspace will be created if required.
    ///@param [in] plot_name Name of the plot window within the specified workspace where the data shall be added. The plot will be created if required.
    ///@param [in] trace_name Name which will be assigned to the dataset within the specified plot window and workspace. 
    ///@param [in] data Data to be displayed in the plot. The data provided here must be a STL vector of complex doubles.
    ///@param [in] pconfig Optional PlotConfiguration which defines the characteristics of the workspace, plot and trace.
    void BasicLine   (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const std::vector< std::complex<double> > &data,                         PlotConfiguration &pconfig=defaultPlotConfiguration);//GetConfigLog());
 
 
 //void BasicLine   (const StringS &workspace_name, const StringS &plot_name,                            const BasicVar &data,                         PlotConfiguration &pconfig=defaultPlotConfiguration);//GetConfigLog());
   
    ///\brief Add data to the DataAnalysis tool as a line plot with logrithmic x-axis scaling
    ///
    ///Add a Unison structured variable to the DataAnalysis tool as a line plot with logrithmic x-axis scaling
    ///
    ///@param [in] workspace_name Name of the DataAnalysis workspace where the data shall be added. The workspace is the "tab" in the data analysis tool. The workspace will be created if required.
    ///@param [in] plot_name Name of the plot window within the specified workspace where the data shall be added. The plot will be created if required.
    ///@param [in] trace_name Name which will be assigned to the dataset within the specified plot window and workspace. 
    ///@param [in] data Data to be displayed in the plot. The data provided here must be a Unison structured variable
    ///@param [in] pconfig Optional PlotConfiguration which defines the characteristics of the workspace, plot and trace.
    void BasicLog    (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &data,                         PlotConfiguration &pconfig=defaultPlotConfiguration);//GetConfigLog());
    
    //void BasicLog    (const StringS &workspace_name, const StringS &plot_name,                            const BasicVar &data,                         PlotConfiguration &pconfig=defaultPlotConfiguration);//GetConfigLog());
  //void BasicScatter(const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &datax, const BasicVar &datay, PlotConfiguration &pconfig=defaultPlotConfiguration);//GetConfigXY());
    void BasicXY     (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &datax, const BasicVar &datay, PlotConfiguration &pconfig=defaultPlotConfiguration);//GetConfigXY());
    void BasicXY     (const StringS &workspace_name, const StringS &plot_name,                            const BasicVar &datax, const BasicVar &datay, PlotConfiguration &pconfig=defaultPlotConfiguration);//GetConfigXY());
    void BasicXY     (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &dataxy,                       PlotConfiguration &pconfig=defaultPlotConfiguration);//GetConfigXY());
    void BasicXY     (const StringS &workspace_name, const StringS &plot_name,                            const BasicVar &dataxy,                       PlotConfiguration &pconfig=defaultPlotConfiguration);//GetConfigXY());
    void Basic3D     (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &dataxyz,                      PlotConfiguration &pconfig=defaultPlotConfiguration);//GetConfig3D());
    void Basic3D     (const StringS &workspace_name, const StringS &plot_name,                            const BasicVar &dataxyz,                      PlotConfiguration &pconfig=defaultPlotConfiguration);//GetConfig3D());

    // Locked workspace plotting functions (require pre-defined coordinates)
     ///\brief Add data to the DataAnalysis tool in a locked workspace
    ///
    ///Add a Unison structured variable to the DataAnalysis tool within a locked workspace. A locked workspace
    ///is one in which the user is able to freely define the placement and size of each plot within the workspace. 
    ///A non-locked workspace evenly divides the available space between all of the plots. A locked workspace
    ///provides a more flexible way to divide the available space between the plots. 
    ///
    ///@param [in] workspace_name Name of the DataAnalysis workspace where the data shall be added. The workspace is the "tab" in the data analysis tool. The workspace will be created if required.
    ///@param [in] plot_name Name of the plot window within the specified workspace where the data shall be added. The plot will be created if required.
    ///@param [in] trace_name Name which will be assigned to the dataset within the specified plot window and workspace. 
    ///@param [in] data Data to be displayed in the plot. The data provided here must be a Unison structured variable
    ///@param [in] XP Placement of the plot along the x-axis of the workspace.
    ///@param [in] YP Placement of the plot along the y-axis of the workspace.
    ///@param [in] width Width of the plot along the x-axis of the workspace. 
    ///@param [in] height Height of the plot along the y-axis of the workspace. 
    ///@param [in] pconfig PlotConfiguration which defines the characteristics of the workspace, plot and trace.
    void Locked       (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &data,                         const int &XP, const int &YP, const int &width, const int &height, PlotConfiguration &pconfig);
   
     ///\brief Add HTML data to the DataAnalysis tool in a locked workspace
    ///
    ///Add a String of HTML data to the DataAnalysis tool within a locked workspace. A locked workspace
    ///is one in which the user is able to freely define the placement and size of each plot within the workspace. 
    ///A non-locked workspace evenly divides the available space between all of the plots. A locked workspace
    ///provides a more flexible way to divide the available space between the plots. 
    ///
    ///@param [in] workspace_name Name of the DataAnalysis workspace where the data shall be added. The workspace is the "tab" in the data analysis tool. The workspace will be created if required.
    ///@param [in] plot_name Name of the plot window within the specified workspace where the data shall be added. The plot will be created if required.
    ///@param [in] trace_name Name which will be assigned to the dataset within the specified plot window and workspace. 
    ///@param [in] data Data to be displayed in the plot. The data provided here must be a Unison string variable containing HTML text data
    ///@param [in] XP Placement of the plot along the x-axis of the workspace.
    ///@param [in] YP Placement of the plot along the y-axis of the workspace.
    ///@param [in] width Width of the plot along the x-axis of the workspace. 
    ///@param [in] height Height of the plot along the y-axis of the workspace. 
    ///@param [in] pconfig Optional PlotConfiguration which defines the characteristics of the workspace, plot and trace.
    void LockedHTML   (const StringS &workspace_name, const StringS &plot_name,                            const BasicVar &data,                         const int &XP, const int &YP, const int &width, const int &height, PlotConfiguration &pconfig=defaultPlotConfiguration);
   
     ///\brief Add data to the DataAnalysis tool in a locked workspace as a line plot
    ///
    ///Add a Unison structured variable to the DataAnalysis tool within a locked workspace as a simple line plot. A locked workspace
    ///is one in which the user is able to freely define the placement and size of each plot within the workspace. 
    ///A non-locked workspace evenly divides the available space between all of the plots. A locked workspace
    ///provides a more flexible way to divide the available space between the plots. 
    ///
    ///@param [in] workspace_name Name of the DataAnalysis workspace where the data shall be added. The workspace is the "tab" in the data analysis tool. The workspace will be created if required.
    ///@param [in] plot_name Name of the plot window within the specified workspace where the data shall be added. The plot will be created if required.
    ///@param [in] trace_name Name which will be assigned to the dataset within the specified plot window and workspace. 
    ///@param [in] data Data to be displayed in the plot. The data provided here must be a Unison structured variable
    ///@param [in] XP Placement of the plot along the x-axis of the workspace.
    ///@param [in] YP Placement of the plot along the y-axis of the workspace.
    ///@param [in] width Width of the plot along the x-axis of the workspace. 
    ///@param [in] height Height of the plot along the y-axis of the workspace. 
    ///@param [in] pconfig Optional PlotConfiguration which defines the characteristics of the workspace, plot and trace.
    void LockedLine   (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &data,                         const int &XP, const int &YP, const int &width, const int &height, PlotConfiguration &pconfig=defaultPlotConfiguration);
    
    ///\brief Add data to the DataAnalysis tool in a locked workspace as a line plot with logrithmic x-axis scaling
    ///
    ///Add a Unison structured variable to the DataAnalysis tool within a locked workspace as a simple line plot with logrithmic x-axis scaling. A locked workspace
    ///is one in which the user is able to freely define the placement and size of each plot within the workspace. 
    ///A non-locked workspace evenly divides the available space between all of the plots. A locked workspace
    ///provides a more flexible way to divide the available space between the plots. 
    ///
    ///@param [in] workspace_name Name of the DataAnalysis workspace where the data shall be added. The workspace is the "tab" in the data analysis tool. The workspace will be created if required.
    ///@param [in] plot_name Name of the plot window within the specified workspace where the data shall be added. The plot will be created if required.
    ///@param [in] trace_name Name which will be assigned to the dataset within the specified plot window and workspace. 
    ///@param [in] data Data to be displayed in the plot. The data provided here must be a Unison structured variable
    ///@param [in] XP Placement of the plot along the x-axis of the workspace.
    ///@param [in] YP Placement of the plot along the y-axis of the workspace.
    ///@param [in] width Width of the plot along the x-axis of the workspace. 
    ///@param [in] height Height of the plot along the y-axis of the workspace. 
    ///@param [in] pconfig Optional PlotConfiguration which defines the characteristics of the workspace, plot and trace.
    void LockedLog    (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &data,                         const int &XP, const int &YP, const int &width, const int &height, PlotConfiguration &pconfig=defaultPlotConfiguration);
   
    void LockedLog    (const StringS &workspace_name, const StringS &plot_name,                            const BasicVar &data,                         const int &XP, const int &YP, const int &width, const int &height, PlotConfiguration &pconfig=defaultPlotConfiguration);
  //void LockedScatter(const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &datax, const BasicVar &datay, const int &XP, const int &YP, const int &width, const int &height, PlotConfiguration &pconfig=defaultPlotConfiguration);
    void LockedXY     (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &datax, const BasicVar &datay, const int &XP, const int &YP, const int &width, const int &height, PlotConfiguration &pconfig=defaultPlotConfiguration);
    void LockedXY     (const StringS &workspace_name, const StringS &plot_name,                            const BasicVar &datax, const BasicVar &datay, const int &XP, const int &YP, const int &width, const int &height, PlotConfiguration &pconfig=defaultPlotConfiguration);
    void LockedXY     (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &dataxy,                       const int &XP, const int &YP, const int &width, const int &height, PlotConfiguration &pconfig=defaultPlotConfiguration);
    void LockedXY     (const StringS &workspace_name, const StringS &plot_name,                            const BasicVar &dataxy,                       const int &XP, const int &YP, const int &width, const int &height, PlotConfiguration &pconfig=defaultPlotConfiguration);
    void Locked3D     (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &dataxyz,                      const int &XP, const int &YP, const int &width, const int &height, PlotConfiguration &pconfig=defaultPlotConfiguration);
    void Locked3D     (const StringS &workspace_name, const StringS &plot_name,                            const BasicVar &dataxyz,                      const int &XP, const int &YP, const int &width, const int &height, PlotConfiguration &pconfig=defaultPlotConfiguration);

    // Specific plotting functions with preformatted axis and labels
    ///\brief Add data to the DataAnalysis tool as a constellation plot
    ///
    ///Add data to the DataAnalysis tool as a constellation plot
    ///
    ///@param [in] workspace_name Name of the DataAnalysis workspace where the data shall be added. The workspace is the "tab" in the data analysis tool. The workspace will be created if required.
    ///@param [in] plot_name Name of the plot window within the specified workspace where the data shall be added. The plot will be created if required.
    ///@param [in] trace_name Name which will be assigned to the dataset within the specified plot window and workspace. 
    ///@param [in] data Data to be displayed in the plot. The data provided here must be a Unison structured variable
    ///@param [in] trajectory Optional parameter to enable plotting of the constellation trajectory
    void Constellation  (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &data, const BoolS trajectory = false);
    
     ///\brief Add data to the DataAnalysis tool as a constellation plot
    ///
    ///Add data to the DataAnalysis tool as a constellation plot
    ///
    ///@param [in] workspace_name Name of the DataAnalysis workspace where the data shall be added. The workspace is the "tab" in the data analysis tool. The workspace will be created if required.
    ///@param [in] plot_name Name of the plot window within the specified workspace where the data shall be added. The plot will be created if required.
    ///@param [in] trace_name Name which will be assigned to the dataset within the specified plot window and workspace. 
    ///@param [in] data Data to be displayed in the plot. The data provided here must be a STL vector of complex doubles. 
    ///@param [in] trajectory Optional parameter to enable plotting of the constellation trajectory
    void Constellation  (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, std::vector< std::complex<double> > &data, const BoolS trajectory = false);
   
   ///\brief Add data to the DataAnalysis tool as a spectrum plot
    ///
    ///Add data to the DataAnalysis tool as a spectrum plot
    ///
    ///@param [in] workspace_name Name of the DataAnalysis workspace where the data shall be added. The workspace is the "tab" in the data analysis tool. The workspace will be created if required.
    ///@param [in] plot_name Name of the plot window within the specified workspace where the data shall be added. The plot will be created if required.
    ///@param [in] trace_name Name which will be assigned to the dataset within the specified plot window and workspace. 
    ///@param [in] data Data to be displayed in the plot. The data provided here must be a Unison structured variable
    ///@param [in] fourier_freq Optional parameter to set the x-axis scaling to the fourier frequency of the spectrum (bin spacing)
    ///@param [in] freq_offset Optional parameter to set the x-axis offset to the start frequency of the spectrum
    void Spectrum       (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &data, const FloatS &fourier_freq = 1.0, const FloatS &freq_offset = 0.0);
    
    void TimeArray      (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &data, const FloatS &sample_rate = 1.0);

    void Text           (const StringS &workspace_name, const StringS &plot_name, const StringS &text_data);
    void AddText        (const StringS &workspace_name, const StringS &plot_name, const StringS &text_data);
    void AddTextHeader  (const StringS &workspace_name, const StringS &plot_name, const StringS &header_text, TextHeadingLevel lvl = H4); 
    void ClearText      (const StringS &workspace_name, const StringS &plot_name);
    
  //void PhaseNoise(const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &pn_data, const BasicVar &offset_freqs);
  //void PhaseNoise(const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &pn_data);

    // Plot eye diagram of data array. Valid inputs should be Arrays only, float, int, unsigned shouldnt matter...
  //void EyeDiagram(const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &data, const IntS &eye_width = 16 );

    StringS GetText     (const StringS &workspace_name, const StringS &plot_name);
        
  private:
    int                 m_backgroundColor;
    StringS             calculatePrefix(const FloatS &value);       // Get the unit prefix from a floating point value
    FloatS              calculateScale (const StringS &prefix);     // Get the scale from the unit prefix
    FloatS              calculateSize  (const BasicVar &data);      // Get the scale from the unit prefix
    StringS             getSvUnits     (const BasicVar &data);      // Get the unit field from a BasicVar
    bool                comparePlotConfigs(const PlotConfiguration &pConfig1, const PlotConfiguration &pConfig2);
    void                PrintSvType    (SV_TYPE the_type);
    PlotConfiguration   DefaultConstellationConfig;
    PlotConfiguration   DefaultLineConfig;
    PlotConfiguration   DefaultXYConfig;
    PlotConfiguration   Default3DConfig;
    PlotConfiguration   DefaultLogConfig;
    PlotConfiguration   DefaultTextConfig;
    
    PlotSocket  m_SocketConnection;
};

extern PlotWrapper PLOT;
}



#if 0
    enum PLOT_VIEW_TYPE
    {
        PLOT_DEFAULT_VIEW,    // Default view for the type
        PLOT_TEXT_VIEW,       // HTML view, default for text type
        PLOT_SHEET_VIEW,      // Spreadsheet view
        PLOT_WAVE_VIEW,       // Waveform view, default for wave type
        MAX_PLOT_VIEW_TYPE    // Enum to mark the end of the list
    };

    enum PLOT_LEGEND
    {
        PLOT_NO_LEGEND,          // disable legend
        PLOT_LEGEND_TOP,         // Show legend at top
        PLOT_LEGEND_BOT,         // Show legend at bottom
        PLOT_LEGEND_LEFT,        // Show legend at left side
        PLOT_LEGEND_RIGHT,       // Show legend at right side
	PLOT_LEGEND_TOP_LEFT,    // Show legend at inside top left
	PLOT_LEGEND_TOP_RIGHT,   // Show legend at inside top right  
	PLOT_LEGEND_BOT_LEFT,    // Show legend at inside bottom left 
	PLOT_LEGEND_BOT_RIGHT,   // Show legend at inside bottom right
        MAX_PLOT_LEGEND          // Enum to mark the end of the list 
    };

    enum PLOT_AXIS_MODE
    {
        PLOT_SCALE_ON_FIRST,   // Scale on first data then keep scale
        PLOT_AUTO_SCALE,       // Always auto scale
        PLOT_NO_AUTO_SCALE,    // Scale info passed in
        MAX_PLOT_AXIS_MODE     // Enum to mark the end of the list 
    };

    enum PLOT_BASIC_TYPE
    {
        DEFAULT_BASIC_TYPE,   // Used to infer from data display type
        WAVEFORM_PLOT,        // Scatter, Line, Step, XY, and Pairs
        WAVEFORM_HISTOGRAM,   // Histogram - not compatible with others
        WAVEFORM_3D,          // Scatter, Surface, Contour, etc. (future)
        TEXT_PLOT,            // Integer, unsigned, float, and string
        HTML_PLOT,            // HTML formatted strings
        MAX_PLOT_BASIC_TYPE   // Enum to mark the end of the list 
    };

    enum PLOT_AXIS
    {
        X_PLOT_AXIS,          // X or horizontal axis
        Y_PLOT_AXIS,          // Y or vertical axis
        Z_PLOT_AXIS,          // Z or third dimension axis
        MAX_PLOT_AXIS         // Enum to mark the end of the list 
    };

    enum PLOT_DISPLAY_TYPE
    {
        DEFAULT_PLOT_TYPE,         // Use the default for the basic type
        SCATTER_PLOT,              // Waveform: Scatter 
        LINE_PLOT,                 // Waveform: Line
        LINE_SCATTER_PLOT,         // Waveform: Line + points 
        STEP_PLOT,                 // Waveform: Step
        PAIRS_PLUSES_PLOT,         // Waveform: Pairs with pluses
        PAIRS_CIRCLES_PLOT,        // Waveform: Pairs with circles
        PAIRS_LINE_PLOT,           // Waveform: Pairs with lines
        PAIRS_LINE_PLUSES_PLOT,    // Waveform: Pairs with lines + pluses
        PAIRS_LINE_CIRCLES_PLOT,   // Waveform: Pairs with lines + circles
        SPECTRUM_PLOT,             // Waveform: Spectrum
        HISTOGRAM_PLOT,            // Waveform: Histogram
        SCATTER_3D_PLOT,           // Waveform: 3D Scatter
        SURFACE_3D_PLOT,           // Waveform: 3D Surface
        BINARY_RADIX,              // Text: Binary integer / unsigned
        OCTAL_RADIX,               // Text: Octal integer / unsigned
        DECIMAL_RADIX,             // Text: Decimal integer / unsigned
        HEX_RADIX,                 // Text: Hexadecimal integer / unsigned
        SCIENTIFIC_FORMAT,         // Text: Scientific float
        ENGINEERING_FORMAT,        // Text: Engineering format with units
        VARIABLE_WIDTH,            // Text: Variable width string
        FIXED_WIDTH,               // Text: Fixed width string
        HTML_STRING,               // Text: HTML formatted string
        MAX_PLOT_DISPLAY_TYPE      // Enum to mark the end of the list 
    };

    struct PlotConfig
    {
        StringS Title;          // Plot title (Default: "")
        StringS SubTitle;       // Plot sub-title (Default: "")
        PLOT_BASIC_TYPE Type;   // Overall display type (Default: DEFAULT_BASIC_TYPE)
        int BGColor;            // Alternative background (Default:-1)
        int Persistence;        // Limited persistence number (Default: 1)
        PLOT_LEGEND Legend;     // Legend setting (Default: PLOT_LEGEND_TOP)
        bool EnableVertGrid;    // vertical grid at Axis majors (Default: true)
        bool EnableHorizGrid;   // horizontal grid at Axis majors (Default: true)
        bool SwapXandY;         // Display X data on Y axis and vice versa

        PlotConfig(         const StringS &title = "",       // Title for plot
                            const StringS &subtitle = "",    // Subtitle for plot
                            PLOT_BASIC_TYPE type = DEFAULT_BASIC_TYPE); // Type of Plot
        void SetupWF(       PLOT_LEGEND legend,          // Legend setting
                            bool ena_vert_grid = true,   // vertical grid setting 
                            bool ena_horiz_grid = true); // Horizontal grid setting
			    
    };

    struct PlotDataConfig
    {
        PLOT_DISPLAY_TYPE Type;    // Data stream type (Default: DEFAULT_PLOT_TYPE)
        int Color;                 // Color number or -1 for auto select (Default: -1)
        int Width;                 // Fixed width value or 0 for auto (Default: 0)
        int Precision;             // Precision if applicable (Default: 3)
        int XAxisIndex;            // Index into X axis array (Default: 0)
        int YAxisIndex;            // Index into Y axis array (Default: 0)
        int ZAxisIndex;            // Index into Z axis array (Default: 0)
        int HistogramBinCount;     // Number of bins to use for Histogram plot

        PlotDataConfig( PLOT_DISPLAY_TYPE type = DEFAULT_PLOT_TYPE, // Type of Plot
                        int color = -1,     // Color number or -1 for auto select (Default: -1)
                        int precision = 3,  // Precision if applicable (Default: 3)
                        int x_axis = 0,     // Index into X axis array (Default: 0)
                        int y_axis = 0,     // Index into Y axis array (Default: 0)
                        int z_axis = 0);    // Index into Z axis array (Default: 0)
    };

    struct PlotAxisConfig
    {
        PLOT_AXIS_MODE Mode;       // Axis mode, Auto scaling (Default: PLOT_SCALE_ON_FIRST)
        StringS Label;             // Label for axis (Default: "")
        StringS Units;             // Unit string for axis (Default: "")
        FloatS Multiplier;         // Used to scale (Default: 1.0)
        FloatS Offset;             // Offset added to axis
        int TotalTicks;            // Overall number of ticks (Default: 16)
        int NumMajorTicks;         // Number of major steps along scale (Default: 8)
        int Width;                 // Value label width (Default: 0)
        int Precision;             // Value label precision (Default: 2)
        FloatS Min;                // Min value for non autoscale (Default: UTL_VOID)
        FloatS Max;                // Max value for non autoscale (Default: UTL_VOID)
        bool DisplayAsLog;         // Display axis logarithmically

        PlotAxisConfig(     PLOT_AXIS_MODE mode = PLOT_SCALE_ON_FIRST, // Type of Axis mode
                            const StringS &label = "",        // Label for axis (Default: "")
                            const StringS &units = "",        // Unit string for axis (Default: "")
                            const FloatS &multiplier = 1.0); // Used to scale (Default: 1.0)
        void SetTicks(      int number_ticks,     // Overall number of ticks 
                            int num_major_ticks); // Number of major steps along scale 
        void SetScale(      const FloatS &min,  // Min value for range
                            const FloatS &max); // Max value for range
    };
#endif






#endif

