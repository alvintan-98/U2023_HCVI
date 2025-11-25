#pragma once

#include "UnisonVars.h"

namespace UTL
{



   // Plot Enums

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
        PLOT_NO_LEGEND,          // Disable legend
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
        WAVEFORM_3D,          // Scatter, Surface, Contour, etc.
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
        bool EnableVertGrid;    // Vertical grid at Axis majors (Default: true)
        bool EnableHorizGrid;   // Horizontal grid at Axis majors (Default: true)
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


    class DataPlot : public Object
    {
    public:

        DataPlot();


        DataPlot(int PlotHandle);
	

        explicit DataPlot(const MagicVar &magicvar );
	

        DataPlot(const StringS &Name);


        DataPlot(const DataPlot &Other);


        ~DataPlot();


        DataPlot &operator = (const DataPlot &Other);
	

        DataPlot Copy() const;


        static DataPlot Find(int PlotHandle);


        int GetPlotHandle() const;


        void SetView(PLOT_VIEW_TYPE View);


        PLOT_VIEW_TYPE GetView() const;


        void SetName(const StringS &Name);


        const StringS GetName() const;


        void ConfigurePlot(const PlotConfig &Config);


        const PlotConfig GetPlotConfig();
	

        void ConfigureAxis(PLOT_AXIS Axis, int Which, const PlotAxisConfig &Conf);


        const PlotAxisConfig GetAxisConfig(PLOT_AXIS Axis, int Which) const;
	

        void ResetPlot();
	

        void ClearPlot();
	

        int GetNumData() const;
	

	const StringS GetDataName(int Index) const;
	

        int GetDataIndex(const StringS &DataName) const;
	

        bool ConfigureData(const StringS &DataName, const PlotDataConfig &Config);
	

        PlotDataConfig GetDataConfig(const StringS &DataName);


        bool SetData(const StringS &DataName, const BasicVar &Value);
	

        bool SetData(int Index, const BasicVar &Value);


        const BasicVar GetData(const StringS &DataName) const;
	

        const BasicVar GetData(int Index) const;


        bool RemoveData(const StringS &DataName, bool RemoveConfig);


        bool RemoveData(int Index, bool RemoveConfig);


        void AddToFinder(const StringS &GroupName);


        bool IsInFinder() const;
    };


    class PlotWS : public Object
    {
    public:

        static PlotWS Find(int WSHandle);


        static void ResetAllWorkspaces();


        PlotWS();

	
        explicit PlotWS(const MagicVar &magicvar );

	
        PlotWS(int WSHandle);

	
        PlotWS(const PlotWS &Other);

	
        ~PlotWS();


        PlotWS &operator = (const PlotWS &Other);
	

        PlotWS Copy() const;


        int GetWorkspaceHandle() const;


        bool IsLocked() const;


        void ResetWorkspace(bool Lock);


        void ClearWorkspace();



        int AddPlot(const DataPlot &Plot);
	

        int AddPlot(const DataPlot &Plot, int GridIndex);


	int SetPlot(const DataPlot &Plot, int XP, int YP, int Width, int Height);
	    

	int GetPlotIndex(int XP, int YP) const;


        void GetPlotAtLocation(int Index, int & XP, int & YP, int & Width, int & Height) const;


        int GetNumPlots() const;


        const DataPlot GetPlot(int Index) const;


       void SetAsTab(const UTL::StringS & TabName);


        bool IsShownAsTab() const;


        void SelectWorkspaceTab();
    };

}
