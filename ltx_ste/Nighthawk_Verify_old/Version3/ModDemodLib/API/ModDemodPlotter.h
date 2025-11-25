///////////////////////////////////////////////////////////////////
// Name:          PlotWrapper.h
// Purpose:       Unison Plotter Wrapper
// Author:        James Kondel
// Copyright:     (c) LTXC 2011
///////////////////////////////////////////////////////////////////
// Rev          Date            Comment
// ---          ----            -------
// 0.2          Feb 6, 2012     Updated
// 0.1          Oct 7, 2011     Created
///////////////////////////////////////////////////////////////////
 
 
#ifndef _MOD_PLOT_WRAPPER_H_
#define _MOD_PLOT_WRAPPER_H_

#include "Unison.h"
#include "ModDemodPlotSocket.h"
#include <stdio.h>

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

enum TextHeadingLevel   {H1, H2, H3, H4, H5, H6};	 ///< Heading levels for the HTML display
enum TextFonts          {HELVETICA, TIMES, COURIER}; ///< Fonts available for the HTML display

static PlotConfiguration defaultPlotConfiguration;

class PlotWrapper
{
  public:
    PlotWrapper();
   ~PlotWrapper();

    // Pre-built setups for common plot types
    PlotConfiguration GetConfigConstellation();
    PlotConfiguration GetConfigLine();
    PlotConfiguration GetConfigLog();
    PlotConfiguration GetConfigText();
    PlotConfiguration GetConfigXY();
    PlotConfiguration GetConfig3D();

    void SetGlobalBackgroundColor(const int &bgColor);
    int  GetGlobalBackgroundColor() const {return m_backgroundColor;};

    // Generic plotting functions
    void Basic       (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &data,                         PlotConfiguration &pconfig);
    void BasicHTML   (const StringS &workspace_name, const StringS &plot_name,                            const BasicVar &data,                         PlotConfiguration &pconfig=defaultPlotConfiguration);
    void BasicLine   (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &data,                         PlotConfiguration &pconfig=defaultPlotConfiguration);//GetConfigLog());
  //void BasicLine   (const StringS &workspace_name, const StringS &plot_name,                            const BasicVar &data,                         PlotConfiguration &pconfig=defaultPlotConfiguration);//GetConfigLog());
    void BasicLog    (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &data,                         PlotConfiguration &pconfig=defaultPlotConfiguration);//GetConfigLog());
    void BasicLog    (const StringS &workspace_name, const StringS &plot_name,                            const BasicVar &data,                         PlotConfiguration &pconfig=defaultPlotConfiguration);//GetConfigLog());
  //void BasicScatter(const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &datax, const BasicVar &datay, PlotConfiguration &pconfig=defaultPlotConfiguration);//GetConfigXY());
    void BasicXY     (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &datax, const BasicVar &datay, PlotConfiguration &pconfig=defaultPlotConfiguration);//GetConfigXY());
    void BasicXY     (const StringS &workspace_name, const StringS &plot_name,                            const BasicVar &datax, const BasicVar &datay, PlotConfiguration &pconfig=defaultPlotConfiguration);//GetConfigXY());
    void BasicXY     (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &dataxy,                       PlotConfiguration &pconfig=defaultPlotConfiguration);//GetConfigXY());
    void BasicXY     (const StringS &workspace_name, const StringS &plot_name,                            const BasicVar &dataxy,                       PlotConfiguration &pconfig=defaultPlotConfiguration);//GetConfigXY());
    void Basic3D     (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &dataxyz,                      PlotConfiguration &pconfig=defaultPlotConfiguration);//GetConfig3D());
    void Basic3D     (const StringS &workspace_name, const StringS &plot_name,                            const BasicVar &dataxyz,                      PlotConfiguration &pconfig=defaultPlotConfiguration);//GetConfig3D());

    // Locked workspace plotting functions (require pre-defined coordinates)
    void Locked       (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &data,                         const int &XP, const int &YP, const int &width, const int &height, PlotConfiguration &pconfig);
    void LockedHTML   (const StringS &workspace_name, const StringS &plot_name,                            const BasicVar &data,                         const int &XP, const int &YP, const int &width, const int &height, PlotConfiguration &pconfig=defaultPlotConfiguration);
    void LockedLine   (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &data,                         const int &XP, const int &YP, const int &width, const int &height, PlotConfiguration &pconfig=defaultPlotConfiguration);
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
    void Constellation  (const StringS &workspace_name, const StringS &plot_name, const StringS &trace_name, const BasicVar &data, const BoolS trajectory = false);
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

