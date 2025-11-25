/*  plot.h  -   header defining structures plot package
 *
 *          Copyright 1991, LTX Corporation
 */

/*  Revision:
 *
 *      02-July-29  bji     - Added x_dim to plot_val struct for LTXun21845
 *      02-May-02   bji     - increased the number of PLOT_MAX_GRAPHS to 33
 *      28-Mar-01   lembo   - increased the number of PLOT_MAX_GRAPHS to 17
 *      06-Nov-96   alam    - added stats_all to enable stats on all graphs
 *      10-Mar-95   alb     - added calc_shmoo_step member to PLT_T
 *      04-dec-95   alam    - modified plot_vals to hold the bounding values for x and y
 *                            to locate the cursor in shmoo plots
 *      17-Aug-94   alb     - added PLOT_NO_GRAPH_TYPE
 *      07-mar-94   sherryl Took "extern Widget topLevel" out of this file.
 *      04-mar-94   sherryl Put "extern Widget topLevel" in this file.
 *      02-mar-94   sherryl Original version pushed into 5.0 DSEE src_lib.
 *      93/11/02    RTP     - SPR 4626 Added plots of pairs of points
 *      08/27/93    dmax    - Added 'label' to CLASS_TAB.
 *      08/27/93    dmax    - Added 'offset' to plot_ainfo in order to center
 *                                wafers.
 *      06/23/93    dmax    - Merged in plotg.h.
 *                            10/01/91  REC - Added typedefs for graphics-
 *                                            related types including
 *                                            coordinate, position, etc
 *      06/08/93    dmax    - Removed extraneous function prototypes.
 *      10/01/91    REC     - Added typedefs for graphics-related types
 *                            including coordinate, position, etc
 *      09/06/91    REC     - Added prototype for pf_file_monitor routine
 *      05/08/91    REC     - Ansi conversion.
 *      05/06/91    REC     - Changed all single precision float data in plot
 *                            data types to double precision
 *      06/13/89    judd    - Added x/y_scale_factor.
 *      06/09/89    JRH     - Added tearoff structure.
 *      06/09/89    judd    - Added members to plt_t structure to handle
 *                            multiple plots.
 *      05/08/89    judd    - Changed REServed statistics to ZAP.
 *                          - Added PATTERN axis enumeration value.
 *      08/22/88    JRH     - changed PLT_T struct for zoom.
 *      09/06/88    JRH     - add number of ticks scrolled to PLT_T.
 */

#ifndef PLOT_H
#define PLOT_H

#include <util/ltx_trans_path.h>
#include <float.h>
#include <X11/Xlib.h>
#include <X11/Intrinsic.h>
#include "include/ltx_std.h"

// required for C++ v2.0
#ifdef _LTX_CXX
        extern "C" {
#endif



// Number of fill patterns available
#define MAX_PATS    18
	
#define PLOT_MAX_BINS       29

#define PLOT_MIN_GRAPH      1
#define PLOT_MAX_GRAPHS     33
#define PLOT_MAX_CLASSES    36      // Max size of class table

// Axes types
#define TWOD    1
#define HISTO   2
#define WAFER   3
#define PATTERN 4

// Ways to mark the ticks on x and y axes
#define X_MARK_STYLE_ONE    1   // All short ticks, each one labeled
#define X_MARK_STYLE_TWO    2   // Every other tick long, each one labeled
#define X_MARK_STYLE_THREE  3   // First, last and middle tick labeled
	                        //     (long ticks)-only for odd # of ticks
#define X_MARK_STYLE_FOUR   4   // First and last tick labeled
#define X_MARK_STYLE_FIVE   5   // First and last and middle 3 ticks
				//     labeled-only for odd # of ticks
#define X_MARK_STYLE_SIX    6   // Every third tick long and labeled-only
   				//     for even # of ticks

#define Y_MARK_STYLE_ONE    1   // Each tick labeled
#define Y_MARK_STYLE_TWO    2   // Every other tick labeled
#define Y_MARK_STYLE_THREE  3   // First, last and middle tick labeled
#define Y_MARK_STYLE_FOUR   4   // First and last tick labeled


#define MAX_BAR_WIDTH   50      // Maximum bar width for histos
#define MIN_BAR_WIDTH    4      // Minimum bar width for histos


// Statistical Constants (indices into stats arrays)
#define GRPH            0
#define AXIS            1
#define NO_DEV          2
#define ZAP             3

#define MAX_VAL         4
#define MIN_VAL         5
#define RANGE           6
#define AVG             7

#define STDDEV          8
#define DIFF            9
#define ABSDEV          10
#define SKEW            11

#define NUM_STAT_CHARS  22      // Number of characters in each column
	                        // of statistics


// Which end to clip constants
#define NO_CLIP         0
#define CLIP_HIGH       1
#define CLIP_LOW        2


// Error codes
#define PLOT_UNINIT_CLASS       30
#define PLOT_2SMALL_CLASS_MAX   31
#define PLOT_2LARGE_CLASS_MAX   32


#define GRAPH1  1
#define GRAPH2  2
#define GRAPH3  3
#define GRAPH4  4


// Data types
#define PLOT_1D     BIT0
#define PLOT_2D     BIT1
#define PLOT_3D     BIT2
#define PLOT_4D     BIT3


// plot, graph types
#define PLOT_NO_GRAPH_TYPE 0
#define PLOT_XY         1       // plot or graph type
#define PLOT_SCATTER    2       // graph shorthand (no line w/ point
#define PLOT_HISTOGRAM  3       // plot or graph type
#define PLOT_BAR        4       // graph type
#define PLOT_WAFER      5       // plot or graph type
#define PLOT_SHMOO      6       // plot or graph type
#define PLOT_LINE       7       // graph shorthand (line, no point)
#define PLOT_PICTURE    8       // Picture mode
#define PLOT_PATTERN    9 
#define PLOT_SPECTRUM   10
#define PLOT_STEP       11
#define PLOT_PAIRS_LINE         12  /*  this must be the first 'pair' definition */
#define PLOT_PAIRS_SCATTER_LINE 13
#define PLOT_PAIRS_CIRCLE       14
#define PLOT_PAIRS_CIRCLE_LINE  15
#define PLOT_PAIRS_SCATTER      16  /*  this must be the last 'pair' definition */

// axis types
#define PLOT_X_AXIS     1
#define PLOT_Y_AXIS     2
#define PLOT_Z_AXIS     3 
#define PLOT_W_AXIS     4  

#define PLOT_MAX    1
#define PLOT_MIN    2   


// grid, spacing values
#define PLOT_ON     YES
#define PLOT_OFF    NO 

// Number of pixels for spacing between bars on histograms
#define SPACE_SIZE 3


// Tick types
#define PLOT_DOUBLE      1
#define PLOT_INTEGER    2

// point types
#define PLOT_NONE           0
#define PLOT_CIRCLE         1
#define PLOT_FILL_CIRCLE    2
#define PLOT_BOX            3
#define PLOT_FILL_BOX       4
#define PLOT_X              5
#define PLOT_PLUS           6
#define PLOT_Z              7


// line types
// #define PLOT_NONE        0  (see above);
#define PLOT_SOLID          1
#define PLOT_DASH           2
#define PLOT_DOTTED         3 
#define PLOT_DOT_DASH       4


// Other
#define PLOT_ALL_POINTS -1
#define PLOT_ALL_GRAPHS -1


// CLipping information
#define PLOT_CLIP   1
#define PLOT_DELETE 2


// Class Constants
#define CALC_2D_HISTOGRAM   1   // calc x and y from x (Sol's)
#define CALC_2D_HISTO_LTX   2   // calc x and y from x (LTX77)
#define CALC_Z_VAL_TO_CLASS 3   // change z values to class numbers

#define PLOT_FIXED_CLASS    1   // Classes come from width and count
#define PLOT_VARIABLE_CLASS 2   // Classes come from class list

#define CALC_CLASS_WIDTH    1   // Count specified, calculate width
#define CALC_CLASS_COUNT    2   // Width specified, calculate count


#define PLOT_DEFAULT_PATTERN    1
#define PLOT_ALL_CLASSES       -1
#define PLOT_MIN_OUTLIER       -2
#define PLOT_MAX_OUTLIER       -3

#define NO_ANALYSIS      0
#define CLASS_ANALYSIS   1
#define PATTERN_ANALYSIS 2

// Data storage Structures
typedef struct plot_info    PLOT_INFO;      // Plot id info
typedef struct plot_ainfo   PLOT_AINFO;     // Axis Information
typedef struct plot_pinfo   PLOT_PINFO;     // Plot Parameters
typedef struct plot_linfo   PLOT_LINFO;     // Label Information
typedef struct plot_ginfo   PLOT_GINFO;     // Graph Parameters
typedef struct plot_glist   PLOT_GLIST;     // Graph List - used graphs
typedef struct plot_idlist  PLOT_IDLIST;    // List of used ids
typedef struct plot_dinfo   PLOT_DINFO;     // Data Info
typedef struct plot_vals    PLOT_VALS;      // Data Values list
typedef struct stats_info   STATS_INFO;     // Statistics
typedef struct var_info     VAR_INFO;       // Variable info

typedef PLOT_INFO *PLOT_ID;           
    
// Value structures
typedef struct
    {
    BOOL    data;
    WORD    changed;
    } P_BOOL; 

typedef struct
    {
    COUNT   data;
    WORD    changed;
    } P_COUNT;

typedef struct
    {
    WORD    data;
    WORD    changed;
    } P_ENUM;

typedef struct
    {
    DOUBLE   data;
    WORD    changed;
    } P_DOUBLE;

typedef struct
    {
    TEXT    *data;
    WORD    changed;
    } P_STRING;


// Note for setting strings, SET_P_DATA (struct, strmake (string););;
#define SET_P_DATA(struct, val)    struct.data = val; struct.changed = YES
#define GET_P_DATA(struct, clear)  ((clear) ? \
                                     struct.changed = NO, struct.data :\
                                     struct.data)
#define IS_P_CHANGED(struct)        (struct.changed)


// Type of Data Analysis required
typedef short ANALYSIS_METHOD;


typedef struct
    {
    DOUBLE   x;
    DOUBLE   y;
    } POINT_2D;

typedef struct
    {
    DOUBLE   x;
    DOUBLE   y;
    DOUBLE   z;
    } POINT_3D;

typedef struct
    {
    union
        {
        POINT_2D    val_2d;
        POINT_3D    val_3d;
        } typ;
    } POINT_VAL;


//  X coordinate points are  16-bit integer type
typedef COUNT   PA_COORD;                      


//  X position consists of an x and y coordinate
typedef struct  pa_pos_type
    {
    PA_COORD x, y;
    } PA_POS;


// this is just a synonym of previous declaration
typedef struct  gpa_pos_type
    {
    PA_COORD x_coord, y_coord;
    } GPA_POS;


//  offset structure
typedef struct  offset_type
    {
    PA_COORD x_size, y_size;
    } OFFSET;


//  window structure
typedef struct  window_type
    {
    GPA_POS window_base;
    OFFSET  window_size;
    } WINDOW_TYPE;


// Extremes records
typedef struct
    {
    BOOL    valid;
    DOUBLE   min_val;
    DOUBLE   max_val;
    } MIN_MAX;

typedef struct
    {
    BOOL    valid;      // This flag is for the entire record
    MIN_MAX x;          // Individual MIN_MAX valid flags are ignored
    MIN_MAX y;
    MIN_MAX z;
    MIN_MAX w;
    } EXTREMES;


// Clipping Info
typedef struct
    { 
    P_ENUM  min_clip_type;      // PLOT_CLIP, PLOT_DELETE
    P_ENUM  max_clip_type;      
    P_BOOL  auto_min;           // pick max and min from data
    P_BOOL  auto_max;
    P_DOUBLE min_clip;           // Specified max and min
    P_DOUBLE max_clip;
    P_COUNT min_pattern;
    P_COUNT max_pattern;
    MIN_MAX data;               // Actual data extremes
    } CLIP_INFO;
                        
// Individual graph Info
struct plot_dinfo
    {
    PLOT_DINFO  *next;
    PLOT_ID     id;             // id for this data
    COUNT       graph;          // graph number for this data
    WORD        data_type;      // Copy of ginfo.data_type
    LCOUNT      points;
    PLOT_VALS   *vals;          // data points in a linked list
    PLOT_VALS   *end_vals;
                       
    BOOL        clip_extremes_valid;
    CLIP_INFO   x_clip;
    CLIP_INFO   y_clip;
    CLIP_INFO   z_clip;
    CLIP_INFO   w_clip;

    BOOL        clipping;       // YES if any clipping is on
    BOOL        clip_valid;     // YES if clipped data is valid
    LCOUNT      clip_points;    // Number of clipped data points
    WORD        min_deleted;    // Number of deleted points
    WORD        max_deleted;    
    PLOT_VALS   *clipped;       // data points if clipping is on

    ANALYSIS_METHOD
                calc_data;      // calculate data using what method

    COUNT       width;          // # of significant bits for pattern graphs

    EXTREMES    extremes;       // extremes for all data
    };

// Parameter information for each graph
struct plot_ginfo 
    {
    PLOT_GINFO  *next; 
    COUNT       graph;              // Graph number
    P_ENUM      data_type;
    P_ENUM      graph_type;
    P_ENUM      line_type;
    P_ENUM      point_type;
    P_BOOL      spacing;            // Leave space between bars
    }; 
     
// Data Point Values
struct plot_vals
    {
    PLOT_VALS   *next;
    DOUBLE       x;
    DOUBLE       y;
    DOUBLE       z;
    DOUBLE       w;
    COUNT       x1;             // following four values contain the bounding
    COUNT       y1;             // values for x and y
    COUNT       x2;
    COUNT       y2;
    COUNT       pattern;        // Bar or wafer pattern
    DOUBLE       width;          // Bar width
    BOOL        zapped;
    DOUBLE       x_dim;          // The x array dimension    
    };  

    
// List of used plot_ids
struct plot_idlist
    {
    PLOT_IDLIST *next;
    PLOT_ID     plot_id;    
    BYTE        *more;      // Pointer to more record for plot_id
    };


// List of used graphs
struct plot_glist
    {
    PLOT_GLIST  *next;
    COUNT       graph;      // Graph number
    // The following fields should be used by plot_subs only
    PLOT_GINFO  *ginfo;     // Graph info for this graph
    PLOT_DINFO  *dinfo;     // Data for this graph
    };

    
// Axis info
struct plot_ainfo
    {
    BOOL    valid; 
    BOOL    zooming;     // Plot is magnified by more than 1.0
    DOUBLE  zoom;        // Actual zoom magnification

    DOUBLE   min_tick;   // First tick - uses units (always -> min_val)
    DOUBLE   max_tick;   // Last tick - uses units (< max_val if zoomed)
    LCOUNT   ticks;      // Visible ticks - less than total if zoomed
    LCOUNT   subticks;
    DOUBLE   increment;  // Width between ticks (uses units);

    DOUBLE   min_val;    // Actual Value minimum value after zooming
    DOUBLE   max_val;    // Min_val, max_val are zoomed min, max
    DOUBLE   range;      // Max_val - Min_val
    DOUBLE   inc_val;    // Actual width between ticks (no units)
    
    // Offset is a parameter being used by calc_wafer_axis_info in order 
    // to force an origin different from (0,0)
    DOUBLE   offset;
    };


// Class Overflow bins Info
typedef struct
    {
    BOOL    used;       // This overflow bin being used ?
    DOUBLE   points;     // Points in bin
    DOUBLE   percent;    // Cumulative percentage of total
    DOUBLE   edge;       // Edge of bin (max for min bins)
    DOUBLE   width;      // Width of bin
    WORD    pattern;    // Pattern for bar
    } OVERFLOW_BIN;

typedef struct
    {
    BOOL            valid;      // Data in overflow bins
    OVERFLOW_BIN    min_data;   // Bins for clipped data
    OVERFLOW_BIN    max_data;
    OVERFLOW_BIN    min_bound;  // Class overflow bins
    OVERFLOW_BIN    max_bound;
    } OVERFLOW_BINS;



// Real Estate info
typedef struct 
    {
    COUNT top, left, height, width;
    } EXTENT;
extern  EXTENT zero_extent;

typedef VOID (*IN_HNDLR) (PLOT_ID, XEvent, TEXT, GPA_POS);

typedef struct 
    {
    TEXT        *name;
    EXTENT      extent;
    IN_HNDLR    handle_input;
    } PIECE;

typedef struct 
    {
    PIECE title;
    PIECE time_date;
    PIECE header;
    PIECE x_axis;
    PIECE y_axis;
    PIECE graph_area;
    PIECE statistics;
    PIECE limit_bars;
    PIECE plot_background;
    } REAL_ESTATE;

typedef REAL_ESTATE (*REAL_ESTATE_PTR);


typedef struct
    {
    P_STRING    label;          // Textual label
    P_STRING    units;
    DOUBLE       units_val;      // Amount to scale max and min by

    P_DOUBLE     min_tick;
    P_DOUBLE     max_tick;
    P_BOOL      auto_scale;     // autoscale (for axis labeling)
    P_COUNT     ticks;          // Ticks specified means auto_scale off
    P_ENUM      tick_type;      // PLOT_DOUBLE or PLOT_INTEGER (format)
    P_DOUBLE     zoom;           // Zoom magnification (default 1)
    } LABEL_IN;



/* a structure of additional information which must be known about
 * each plot and will be stored in the 'more' pointer in plot_info
 */
typedef struct
    {
    TEXT                name [MAX_FNAME];
    POINT_2D            zoom;                   // zoom ratio (rb_win/win)
    POINT_2D            zoom_factor;            // zoom and pixel/float
    POINT_2D            old_zoom;               // previuos zoom ratio
    POINT_2D            old_min;                // previous min value
    COUNT               zoom_w;                 // zoom window width
    COUNT               zoom_h;                 // zoom window height
    GPA_POS             zoom_origin;            // GPR coordinate offset
    GPA_POS             zll;                    // zoom lower left point
    POINT_2D            wrb_ll;                 // rubber band lower left
    COUNT               x_scroll_tick;          // no. of ticks to scroll
    COUNT               y_scroll_tick;          // no. of ticks to scroll
    DOUBLE              keep_min_x;             // Axis values
    DOUBLE              keep_min_y;
    DOUBLE              keep_max_x;
    DOUBLE              keep_max_y;

    DOUBLE              x_scale_factor, y_scale_factor;

    PA_POS              ul, ur, ll, lr;

    PLOT_AINFO          x_info;
    PLOT_AINFO          y_info; 

    BOOL                whole_ys, whole_xs;
    BOOL                y_exp_fmt, x_exp_fmt;

    WINDOW_TYPE         cd;                     // coordinate display
    OFFSET              current_offset;
    OFFSET              current_size;

    DOUBLE              x_multiplier;
    DOUBLE              x_offset;
    DOUBLE              x_units, y_units;
    
    DOUBLE   xstep;  // The step value used for shmoo plots.
    DOUBLE   ystep;
    
    BOOL     overrideXTicks, overrideYTicks; // YES if user set ticks value
    BOOL     calc_x_step, calc_y_step;
    } PLT_T;



// ************************************************************************
//                      STATISTICS RELATED STRUCTURES
// ************************************************************************
typedef struct
    {
    BOOL    valid;
    DOUBLE  sum;
    DOUBLE  sum_sqrd;
    DOUBLE  sum_cubed;
    DOUBLE  diff;
    DOUBLE  m2;             // 2nd moment around the mean
    DOUBLE  m3;             // 3rd moment around the mean
    DOUBLE  sum_norm;       // Sum Normalized to max value
    DOUBLE  sum_sqrd_norm;  // Sum squared Normalized to max value
    } PLOT_SUMS;

struct stats_info
    {
    WORD    type;
    BOOL    valid;          // Stats have been calculated
    DOUBLE   scale;          // Units scale used
    LCOUNT  points;         // Number of points
    LCOUNT  zapped_points;  // Number of zapped points
    DOUBLE  mean;           // v1
    DOUBLE  max_val;
    DOUBLE  min_val;
    DOUBLE  range;          // max - min
    DOUBLE  diff;           // Largest difference between 2 points
    DOUBLE  abs_dev;        // Larger of max - mean or mean - min
    DOUBLE  v2;             // 2nd moment around origin 
                            //    (avg of sum of squares)
    DOUBLE  variance;       // 1/n (moment_2 - sqr (mean))
    DOUBLE  std_dev;        // sqrt (variance)
    DOUBLE  v3;             // 3rd moment around origin (avg of sum of cubes)
    DOUBLE  u3;             // v3 - 3*v2*v1 + 2*(v1*v1*v1)
    DOUBLE  skewness;       // m3 / (m2^1.5)
    };

// Changes which affect valid flags
#define V_NEW_DATA      BIT0
#define V_CLIPPING      BIT1
#define V_AXIS          BIT2
#define V_STATS         BIT3
#define V_CLASS_BOUNDS  BIT4
#define V_CLASS_INFO    BIT5 
#define V_CALC_DATA     BIT6
// ************************************************************************



// ************************************************************************
//                      CLASS RELATED STRUCTURES
// ************************************************************************
typedef struct
    {
    COUNT   bin;        // Bin number
    DOUBLE   min_val;    // Minimum edge of bin
    DOUBLE   max_val;    // Max edge of bin
    DOUBLE   width;      // Width of bin
    LCOUNT  points;     // Number of points in this bin
    } BIN_REC;

typedef struct
    { 
    BOOL    valid;      // bin edges valid
    COUNT   no_bins;    // Total number of bins (not included outliers)
    BIN_REC min_bin;    // min outlier bin
    BIN_REC max_bin;    // max outlier bin
    BIN_REC *hi_bin;    // Points to highest bin in bins
    BIN_REC *bins;
    } CLASS_BINS;

typedef struct
    {
    BOOL        max_valid;
    P_DOUBLE     max_val;
    P_COUNT     pattern;
    P_STRING    label;      // Label for that value
    } CLASS_TAB;
              
// Class information
typedef struct
    {
    PLOT_ID id;                 // id containing this structure
    COUNT   graph;              // Data associated with classes

    P_ENUM  algorithm;          // translation algorithm to use

    P_BOOL  auto_min;           // pick max and min from data
    P_BOOL  auto_max;           
    P_DOUBLE min_bound;          // Specified max and min
    P_DOUBLE max_bound;          
    P_COUNT min_pattern;        // Pattern for min bound
    P_COUNT max_pattern;        // Pattern for max bound
    BOOL    bounds_valid;
    DOUBLE   min_val;            // Bound val if not auto_m??
    DOUBLE   max_val;            // data val if auto_m??
    DOUBLE   c1_min_edge;        // Min edge of bin 1 for fixed classes

    WORD    class_type;         // FIXED or VARIABLE

    P_BOOL  label_class;        // Label bars or wafers
    P_BOOL  auto_class;         // Calc width and count
    P_DOUBLE class_width;
    P_COUNT class_count;  
 
    WORD    calc_type;          // Calculate width or count
    BOOL    bins_valid;         // Bin width and count valid
    LCOUNT  bins;
    DOUBLE   bin_width;
    DOUBLE   center;

    COUNT           max_class;  // Largest class valid in ctab
    CLASS_TAB       ctab[PLOT_MAX_CLASSES + 1]; // Class 0 NOT used

    CLASS_BINS      class_bins;

    BOOL            data_valid; // Calculated data valid ?
    LCOUNT          points;
    PLOT_VALS       *vals;      // calculated vals
    PLOT_VALS       *end_vals;
    DOUBLE           min_points; // number of points in min bound bin
    DOUBLE           min_percent;
    DOUBLE           max_points; // number of points in max bound bin
    DOUBLE           max_percent;

    OVERFLOW_BINS   overflow;   // overflow bin data

    EXTREMES        extremes;   // Extremes for all generated data
    } CLASS_INFO;
// ************************************************************************








// General plot information - see plot_info.c
// Axis info
typedef struct
    {
    LABEL_IN    label;
    MIN_MAX     extremes;
    PLOT_AINFO  ainfo;
    } LABEL_REC;

struct plot_linfo
    {
    LABEL_REC   x;
    LABEL_REC   y;
    LABEL_REC   z;
    };

// Overall plot info
struct plot_pinfo
    {
    PLOT_PINFO  *next;
    WORD        plot_type;
    P_STRING    name;           // Plot name
    P_STRING    title;
    P_STRING    subtitle;
    P_BOOL      grid;
    P_BOOL      movement;       // Whether point movement is allowed.

    TEXT        header[3][3][256];  // Header information
    DOUBLE      low_limit;          // low limit line
    DOUBLE      high_limit;         // high limit line

    BOOL        timing_bars;    // timing bars on or off
    DOUBLE      lo_timing_bar;  // timing bar values
    DOUBLE      hi_timing_bar;
    GPA_POS     low_timing_bar, high_timing_bar;

    REAL_ESTATE real_estate;    // real estate

    PLOT_LINFO  linfo;          // Axis labeling information

    P_BOOL      stats;          // PLOT_ON || PLOT_OFF
    COUNT       stats_graph;    // Graph which stats are for
    WORD        stats_axis;     // Which set of data stats are for
    BOOL        stats_all;      // calculate stats for all graphs
    PLOT_SUMS   sums;
    STATS_INFO  sinfo;

    CLASS_INFO  class_info;
    COUNT       class_graph;     // Graph which class info is for
 
    PLOT_GLIST  *glist;                     // list of used graphs + actual
                                            // graph info and data
    PLOT_GLIST  *graph[PLOT_MAX_GRAPHS+1];  // Glist rec for graph number
                                            // (Points to rec in glist)
    };
         
// Total information for entire plot
struct plot_info
    {
    PLOT_INFO   *next;
    BYTE        *more;          // For other data
    PLOT_ID     id;             // id for this record
    PLOT_IDLIST *idlist;        // For PLOTTER rec, list of all plots
                                // For Plot rec, pointer to idlist rec
    PLOT_ID     plotter_id;     // For PLOT rec, id of parent PLOTTER
    PLOT_PINFO  *pinfo;         // Plot parameters
    };

// Variable graph info
struct var_info
    {
      VAR_INFO  *next;      
      TEXT      name[256];  // variable name
      int       num;        // graph number
      PLOT_ID   pid;        // plot id for graph
    };

typedef unsigned char  UTEXT;

// This is the current plot structure
extern    PLOT_ID      pltr_id;
extern    PLOT_ID      curr_plot_id;

#ifdef _LTX_CXX
    }
#endif
#endif
