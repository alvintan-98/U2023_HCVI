#pragma once

#include <string>
#include <utl_DataPlotSerialize.h> // for utl_PlotConfig definition

// plplot color support defines (for white backgrounds)
// does this flip when you change the background color?
//
#define DEFAULT_COLOR    0 // (default background)
#define MY_RED           1 // (default foreground)
#define MY_YELLOW        2 // yellow
#define MY_GREEN         3 // green
#define MY_AQUAMARINE    4 // aquamarine
#define MY_PINK          5 // pink
#define MY_WHEAT         6 // wheat
#define MY_GRAY          7 // grey
#define MY_BROWN         8 // brown
#define MY_BLUE          9 // blue
#define MY_BLUEVIOLET   10 // BlueViolet
#define MY_CYAN         11 // cyan
#define MY_TURQUOISE    12 // turquoise
#define MY_MAGENTA      13 // magenta
#define MY_SALMON       14 // salmon
#define MY_WHITE        15 // white
#define ADD_BLACK       16 // black
#define ADD_WHITE       17 // white
#define ADD_RED         18 // red    -- red2
#define ADD_NAVY        19 // Navy
#define ADD_LEMON       20 // Lemon        --light
#define ADD_OLIVE       21 // Olive
#define ADD_LIME        22 // Lime         --light
#define ADD_MAROON      23 // Maroon
#define ADD_DEEPPINK    24 // DeepPink
#define ADD_ORANGE      25 // Orange       --light
#define ADD_KHAKI       26 // Khaki        --light
#define ADD_THISTLE     27 // Thistle      --light
#define ADD_SPRINGGREEN 28 // SpringGreen  --light
#define ADD_POWDERBLUE  29 // PowderBlue   --light
#define ADD_WHEAT       30 // Wheat        --light
#define ADD_GOLDENROD   31 // Goldenrod    --light
#define ADD_BUTTERY     32 // blueish -- for zooming
#define ADD_DARKGRAY    33 // Dark Gray

#define DEFINED_COLORS 16  // plplot colors to use
#define ADD_COLORS 18      // additionally defined colors


// Plot Object Defaults Configuration
// This struct is used when new plots are created.
// When these defaults are changed by the user, what happens?
// As shown in section 3.2.2.3 Plot Defaults
// And aio syntax in 3.8.1
// MISSING_IN_CONCEPT : GridColor, LabelColor

struct DAPlotDefaults {        // defaults as defined by concept...
  int BGColor;	               // Background color (Def:-1, range 0-9)
  bool EnableVertGrid;	       // vertical grid at Axis majors (Def: true)
  bool EnableHorizGrid;	       // horizontal grid at Axis majors (Def: true)
  UTL::PLOT_LEGEND Legend;     // Legend setting (Def: PLOT_LEGEND_TOP)
  UTL::PLOT_AXIS_MODE AxisMode;// Auto scaling (Def: PLOT_SCALE_ON_FIRST)
  int AxisTotalTicks;          // Overall number of ticks (Def: 16)
  int AxisNumMajorTicks;       // Number of major steps along scale (Def: 8)
  int AxisWidth;               // Value label width (Def: 0)
  int AxisPrecision;           // Value label precision (Def: 2)
  int TextWidth;               // Fixed width value or 0 for auto (Def: 0)
  int TextPrecision;           // precision if applicable (Def: 3)
 
  DAPlotDefaults () : 
    BGColor(ADD_WHITE),
    Legend(UTL::PLOT_LEGEND_TOP), 
    EnableVertGrid(true), 
    EnableHorizGrid(true),
    AxisMode(UTL::PLOT_SCALE_ON_FIRST),
    AxisTotalTicks(4), 
    AxisNumMajorTicks(8),
    AxisWidth(0), 
    AxisPrecision(0),
    TextWidth(0),
    TextPrecision(3)
  {} 
};


//
// Used to configure Plot object
// defined in concept section 3.3.2
// MISSING_IN_CONCEPT: GridColor, LabelColor
struct DAPlotConfig {
  std::string Title;		// Plot title (Def: "")
  std::string SubTitle;		// Plot sub-title (Def: "")
  UTL::PLOT_BASIC_TYPE Type;	// Overall display type (PLOT,HIST,3D,TEXT,HTML)
  int BGColor;	                // Alternative background (Def: From UIPlotDefaults )
  int Persistence;		// Limited persistence number (Def: 1)
  UTL::PLOT_LEGEND Legend;	// Legend setting (Def: PLOT_LEGEND_TOP)
  bool EnableVertGrid;		// vertical grid at Axis majors (Def: From UIPlotDefaults )
  bool EnableHorizGrid;		// horizontal grid at Axis majors (Def: From UIPlotDefaults )
  bool SwapXandY;               // Display X data on Y axis and vice versa

  DAPlotConfig() 
    : Type(UTL::DEFAULT_BASIC_TYPE), 
      BGColor(ADD_WHITE), 
      Persistence(1), 
      Legend(UTL::PLOT_LEGEND_TOP), 
      EnableVertGrid(true), EnableHorizGrid(true),
      SwapXandY(false)
  {}
  DAPlotConfig (const utl_PlotConfig &other) :
      Title(other.Title.c_str()),
      SubTitle(other.SubTitle.c_str()),
      Type(other.Type),
      BGColor(other.BGColor),
      Persistence(other.Persistence),
      Legend(other.Legend),
      EnableVertGrid(other.EnableVertGrid), EnableHorizGrid(other.EnableHorizGrid),
      SwapXandY(other.SwapXandY)
  {}
};

//
// Used to configure wave, text data within Plot object
// defined in concept section 3.3.2
struct DAPlotDataConfig {
  UTL::PLOT_DISPLAY_TYPE Type;  // Data stream type (Def: DEFAULT_PLOT_TYPE)
  int Color;			// Color(and maker) number or -1 for auto select (Def: -1)
  int Width;			// Fixed width value or 0 for auto (Def: From UIPlotDefaults )
  int Precision;                // precision if applicable (Def:  From UIPlotDefaults )
  std::string Units;		// Unit string for axis (Def: "")
  int XAxisSetting;		// index into axis setup array if applicable
  int YAxisSetting;		// index into axis setup array if applicable
  int ZAxisSetting;		// index into axis setup array if applicable
  int HistogramBinCount;        // Number of bins to use for Histogram plot
  DAPlotDataConfig() 
    : Type(UTL::DEFAULT_PLOT_TYPE), 
      Color(-1), 
      Width(0), 
      Precision(3),
      XAxisSetting(0), 
      YAxisSetting(0), 
      ZAxisSetting(0),
      HistogramBinCount(16)
  {}  
  DAPlotDataConfig(const utl_PlotDataConfig &other) 
     : Type(other.Type), 
       Color(other.Color), 
       Width(other.Width), 
       Precision(other.Precision),
       XAxisSetting(other.XAxisIndex), 
       YAxisSetting(other.YAxisIndex), 
       ZAxisSetting(other.ZAxisIndex),
       HistogramBinCount(other.HistogramBinCount)
   {}  
};

//
// Used to define axis display
// defined in concept section 3.3.2
struct DAPlotAxisConfig {
  UTL::PLOT_AXIS_MODE Mode;	// Auto scaling (Def:  From UIPlotDefaults )
  std::string Label;            // Label for axis (Def: "")
  std::string Units;            // Unit string for axis (Def: "")
  double Multiplier;		// Used to scale (Def: 1.0)
  double Offset;                // Offset added to axis
  int TotalTicks;               // Overall number of ticks (Def: 16)
  int NumMajorTicks;		// Number of major steps along scale (Def: 8)
  int Width;			// Value label width (Def: 0)
  int Precision;                // Value label precision (Def: 2)
  double Min;			// Min value for non autoscale (Def: UTL_VOID)
  double Max;			// Max value for non autoscale (Def: UTL_VOID)
  bool DisplayAsLog;            // Display axis logarithmically

  DAPlotAxisConfig() 
    : Mode(UTL::PLOT_SCALE_ON_FIRST), 
      Multiplier(1), 
      Offset(0),
      TotalTicks(4), 
      NumMajorTicks(8), 
      Width(0), 
      Precision(0), 
      Min(0), 
      Max(1),
      DisplayAsLog(false)
  {}
  DAPlotAxisConfig (const utl_PlotAxisConfig &other)
  :  Mode(other.Mode), 
     Label(other.Label),
     Units(other.Units),
     Multiplier(other.Multiplier), 
     Offset(other.Offset),
     TotalTicks(other.TotalTicks), 
     NumMajorTicks(other.NumMajorTicks), 
     Width(other.Width), 
     Precision(other.Precision), 
     Min(other.Min), 
     Max(other.Max),
     DisplayAsLog(other.DisplayAsLog)
 {}};
