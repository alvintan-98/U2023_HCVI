/////////////////////////////////////////////////////////////////////////////
// Name:        IdePlotter.h
// Purpose:     Data Analysis and Display viewing component
// Author:      Val Greene
// Licence:	LTXC Licence
/////////////////////////////////////////////////////////////////////////////
 
#ifndef IDEPLOTTER_H
#define IDEPLOTTER_H   

#ifndef _WX_WX_H_
#include <wx/wx.h>
#endif
#include <wx/aui/aui.h>
#include <wx/textctrl.h>
#include <wx/artprov.h>
#include <wx/html/htmprint.h>
#include "wx/image.h"
#include "wx/sysopt.h"
#include "wx/html/htmlwin.h"
#include "wx/html/htmlproc.h"
#include "wx/fs_inet.h"
#include "wx/filedlg.h"
#include "wx/utils.h"
#include "wx/artprov.h"
#include "wx/fdrepdlg.h" // add find 12-11-06 VG
#include <wx/listctrl.h>
#include <wx/dir.h>
#include <wx/imaglist.h>
#include <wx/image.h>
#include "wx/grid.h"
#include "wx/generic/gridctrl.h"
#include <wx/splitter.h>
#include <wx/listbook.h>
#ifndef _WX_TXTSTREAM_H_
#include "wx/txtstrm.h"
#endif

#ifndef EWDOCVIEWH 
#endif

#ifndef IDETAGS_H
#endif

#ifndef IDEDEBUGSERVICE_H
#include "IdeDebugService.h"  //for SVSheet, SVTable
#endif

#ifndef DAHANDLE_H
#include "DAHandle.h"
#endif

#include "IdePlotConfStructs.h"

#include <iostream>
#include <fstream>
#include <vector>
#include <queue>

// plplot additions  
#include <wx/window.h>
#include <wx/dcmemory.h>
#include <wxPLplotstream.h>
//#include <wxPLplotwindow.h>

// properties additions
#include <wx/propgrid/propgrid.h>
#include <wx/propgrid/advprops.h>
#include <wx/propgrid/propdev.h>
#include <wx/tokenzr.h>
#include <wx/popupwin.h>
#include <wx/html/htmlwin.h>
#include <wx/stattext.h>
#ifndef WXFLATNOTEBOOK_H
#include <wxFlatNotebook.h>
#endif
#include <wx/tipwin.h>
#include <wx/dataobj.h>
#include <wx/dnd.h>

#ifndef __WX__SIZERPROD__
#endif

#ifndef LTX_SITE_CONTROL_HXX
#include <LtxcSiteControl.h>
#endif

// hnalband: SPR140377
#define DEFAULT_PRECISION 3

class PlotRenderer;

const wxColour HIGHLIGHT_COLOR(173, 203, 231);
const wxColour ZOOM_COLOR     (90,  165, 218);

const bool PLCOLOR_DARK[] =
{
  false, //Color[0] = 257.549988 isdark = false
  true,  //Color[1] = 76.500000 isdark = true
  false, //Color[2] = 229.500000 isdark = false
  false, //Color[3] = 153.000000 isdark = false
  false, //Color[4] = 214.419998 isdark = false
  false, //Color[5] = 214.029999 isdark = false
  false, //Color[6] = 226.389999 isdark = false
  false, //Color[7] = 191.899994 isdark = false
  true,  //Color[8] = 79.320000 isdark = true
  true,  //Color[9] = 28.049999 isdark = true
  true,  //Color[10] = 92.059998 isdark = true
  false, //Color[11] = 181.050003 isdark = false
  false, //Color[12] = 176.479996 isdark = false
  true,  //Color[13] = 104.550003 isdark = true
  false, //Color[14] = 164.339996 isdark = false
  false, //Color[15] = 257.549988 isdark = false
  true,  //Color[16] = 0.000000 isdark = true
  false, //Color[17] = 257.549988 isdark = false
  true,  //Color[18] = 88.820000 isdark = true
  true,  //Color[19] = 14.080000 isdark = true
  false, //Color[20] = 193.919998 isdark = false
  true,  //Color[21] = 115.199997 isdark = true
  false, //Color[22] = 153.000000 isdark = false
  true,  //Color[23] = 38.400002 isdark = true
  true,  //Color[24] = 104.669998 isdark = true
  false, //Color[25] = 175.500000 isdark = false
  false, //Color[26] = 225.399994 isdark = false
  false, //Color[27] = 203.160004 isdark = false
  false, //Color[28] = 166.970001 isdark = false
  false, //Color[29] = 212.500000 isdark = false
  false, //Color[30] = 226.389999 isdark = false
  false, //Color[31] = 167.919998 isdark = false
  false, //Color[32] = 132.580002 isdark = false
  true   //Color[33] = DarkGray   isdark = true
};

bool ColorIsDark ( int ); // is the user color index darkish or lightish
 
#define LAST_PMKR 12

// set of markers for scatter plots
const int PLOT_MARKERS[] =
{
  0,  // 0=box
  2,  // 1=plus
  3,  // 2=asterix
  4,  // 3=circle
  5,  // 4=X 
  7,  // 5=triangle
  11, // 6=diamond
//  14, // 7=open plus // no equivalent in the plstring api for legend
  16, // 8=filled box
  9, // 9=circle dot
  12, // 10=star
  35, // 11=pound 
  36  // 12=dollar
};



using namespace std;

class IdePlotView;
class daadPanel;
class filmPanel;
class wsPanel;
class plot_proxy_object;
class workspace_proxy_object;
class flexiDesktop;
class flexiPanel;
class proxyObjectIcon;
class varAtlas; 
class FilmstripCtrl;
class FlexiDataSource;

// hnalband: SPR140377
BEGIN_DECLARE_EVENT_TYPES()
DECLARE_LOCAL_EVENT_TYPE(wxEVT_MY_MOUSEMOVE, -1)
DECLARE_LOCAL_EVENT_TYPE(wxEVT_MY_LEAVEWINDOW, -1)
END_DECLARE_EVENT_TYPES()

WX_DEFINE_ARRAY_INT( int, handle_array ); 
WX_DECLARE_OBJARRAY( wxRect, rect_array );  // wx type array of rectangles 
WX_DECLARE_OBJARRAY( flexiPanel*, panel_array ); // array of panels in desktop
WX_DECLARE_OBJARRAY( proxyObjectIcon*, icon_array );  // array of icons in filmstrip
WX_DECLARE_OBJARRAY( varAtlas*, atlas_array ); // order,config the variables are displayed in the sheet


//// function prototypes for config dialogs
int invoke_defaults_dialog( wxWindow* );
int invoke_plot_dialog( plot_proxy_object *, daadPanel *, flexiPanel * );
int invoke_text_dialog( plot_proxy_object *, daadPanel *, flexiPanel * );



// flexiPanel content types
#define CO_EMPTY        0 // empty
#define CO_PLOT_PLOT    1 // plot mode, plot viewer
#define CO_PLOT_SHEET   2 // plot mode, data sheet
#define CO_TEXT_SHEET   3 // text mode, data sheet
#define CO_TEXT_PRESENT 4 // html viewer
#define CO_LAST         5 // last

// 144051 vsargsya 2013-07-03
enum EExportType
{
	ET_UNKNOWN = -1,
	ET_BINARY,
	ET_CSV,
	ET_AWAV,
};
   
//
// user specified variables to view include attributes for inclusion 
// 
class plot_element
{
 protected :
  DAHandle* m_var; // map of DAHandle instances and their handles
  int m_usage_handle;      // used when accessing the DAHandle
  int m_thumb_handle;      // used when accessing the DAHandle
  int m_config_handle;     // what type of plot, text configuration attrs
  DAPlotDataConfig m_config;
  bool m_receivesUpdates;  // false if this was loaded from a file

 public :
  plot_element ( DAHandle *, int notifyHandle, DAHandleDataRequirements type, int args = -1 );
  plot_element ( const wxString &name, int notifyHandle, DAHandleDataRequirements type, const wxString &file, int line=0, int position=0, int args = -1 );
  plot_element(const plot_element &other, int notifyHandle, DAHandleDataRequirements type);
  ~plot_element();
  DAHandle *GetVar() const; 
  UTL::BasicVar GetData ();
  void SetData (UTL::BasicVar var); // modify the basic var (modifies the source in utlrt)
  bool HasValidData();
  wxString &getName() const; // 144051 vsargsya 2013-07-03
  SyntaxHandle getSyntaxHandle();
  void setLocked ( bool sc );
  bool getLocked();
  bool IsThumbHandle(int idx) { return (idx == m_thumb_handle); };
  bool IsPlotHandle(int idx) { return (idx == m_usage_handle); };
  void SetThumbDependency (int notifyHandle, DAHandleDataRequirements type);
  void GenerateRequest(); // generate a request for a refresh of the data
  DAPlotDataConfig GetConfig() { return m_config; }
  void SetConfig (DAPlotDataConfig config) { m_config = config; }
  bool GetReceivesUpdates() { return m_receivesUpdates; }

  void DebugDump ( const wxString &  );
};


//
// a title object for the flexiPlot  
//
class flexiTitle : public wxPanel
{
 protected :
  DECLARE_EVENT_TABLE() // for mouse interactions
  int m_objhandle;    // handle to the data object
  signed int m_objtrans;    // transaction count
  wxBitmap m_config;  // config icon  
  wxBitmap m_plot;    // view plot icon 
  wxBitmap m_lock;    // freeze icon  
  wxBitmap m_clear;   // view grid icon 
  wxBitmap m_icon;    // icon (hide) plot
  wxBitmap m_all;     // view all icon 
  wxBitmap m_del;     // close icon 
  wxString m_label;   // label for control
  wxString m_tip;     // main tooltip for control
  rect_array m_locations; // geographical item placement
  wxPoint m_drag_pos; // for DND support
  wxBitmap m_unlock;  // unlocked icon  
  bool     m_freeze;  // local lock state
  bool     m_sheet_active; // is the spreadsheet the active view?
  bool     m_html_active; // is the html view active?
  wxBitmap m_sheet;   // no secondary editor for sheet, html
  wxBitmap m_presnt;  // for html
  int      m_view;    // what editor icon to show
  bool     m_full;    // full screened state
  wxBitmap m_fulled;  // view alled icon 

  int GetView() const;
  bool GetLock() const;
  bool GetFull() const;

public:
  flexiTitle(wxWindow* parent);
  virtual ~flexiTitle();
   
  void paintEvent(wxPaintEvent & evt);
  void render(wxDC& dc);

  virtual void SetLabel(const wxString& label);  // set the title string
  virtual wxString GetLabel() const; // get the title string
  void MainToolTip( const wxString& ); 
  virtual void SetPTObject ( int handle );
  virtual int GetPTObject() const;
  void SetHot ( bool );
  void SetLock ( bool );
  void OnFlyCommand ( wxCommandEvent &event );
  void OnSize(wxSizeEvent& event); // fix locations
  int HitTest(const wxPoint& point ) const;
  void mouseMoved(wxMouseEvent& event);
  void mouseDown(wxMouseEvent& event);
  void mouseReleased(wxMouseEvent& event);
  void rightClick(wxMouseEvent& event);
  void mouseLeftWindow(wxMouseEvent& event);
  void OnCommand ( wxCommandEvent &event );

  void refreshView();  // look at object see if we need to refresh data
  void DebugDump ( const wxString & );
  void SetView ( int ); // tell it a story about icons
  void SetFull ( bool );

  flexiPanel *SeekPanel(); // returns parent flexiPanel
  wxWindow *SeekByName( const wxString & ); // find relative panels

  // Methods to keep track of current display
  bool GetSpreadsheetActive() const {return m_sheet_active;}
  void SetSpreadsheetActive(bool setit) {m_sheet_active = setit;}
  bool GetHtmlActive() const {return m_html_active;}
  void SetHtmlActive(bool setit) {m_html_active = setit;}
 };

// class to make programming the legend easier with our distributed
// programming model.
class flexiLegend 
{
 protected :
  PLINT m_rows;
  PLINT m_cols;
  PLINT m_opt;  //contains bits controlling the overall legend.
  PLINT m_position;
  PLFLT m_xx; // Normalized sub-page X position of the upper-left corner of the legend.
  PLFLT m_yy; //Normalized sub-page Y position of the upper-left corner of the legend.
  PLFLT m_plot_width; // Horizontal width in normalized subpage units of the plot area
  PLINT m_bg_color; // The cmap0 index of the background color for the legend 
  PLINT m_nlegend; // Number of legend entries. 
  std::vector<PLINT> m_opt_array; // Array of nlegend options to control each individual plotted area legend entry.
  PLFLT m_text_offset; // Offset of the text area from the plot area in units of character width
  PLFLT m_text_scale; // Character height scale for text annotations
  PLFLT m_text_spacing; // Vertical spacing in units of the character height from one legend entry to the next.
  PLFLT m_test_justification; //Justification parameter used for text justification
  std::vector<PLINT> m_text_colors; // Array of nlegend text colors (cmap0 indices).
  std::vector<std::string> m_text; // Array of nlegend text string annotations.
  std::vector<PLINT> m_box_colors; // Array of nlegend colors (cmap0 indices) for the discrete colored boxes
  std::vector<PLINT> m_box_patterns; // Array of nlegend patterns (plpsty indices) for the discrete colored boxes
  std::vector<PLFLT> m_box_scales; // Array of nlegend scales (units of fraction of char height) for the height of boxes 
  std::vector<PLINT> m_line_colors; // Array of nlegend line colors (cmap0 indices) 
  std::vector<PLINT> m_line_styles; // Array of nlegend line styles (plsty indices)
  std::vector<PLINT> m_line_widths; // Array of nlegend line widths 
  std::vector<PLINT> m_symbol_colors; // Array of nlegend symbol colors (cmap0 indices)
  std::vector<PLFLT> m_symbol_scales; // Array of nlegend scale values for the symbol height 
  std::vector<PLINT> m_symbol_numbers; //Array of nlegend numbers of symbols to be drawn across the width of the plotted area 
  std::vector<string> m_symbols; //Array of nlegend symbols (plpoin indices) 

 public:

  flexiLegend ();
  void Init (DAPlotConfig cfg);
  virtual ~flexiLegend();
  void AddEntry ( const char *varname, int options, int symbol, int plcolor);
  void SetLocation (plstream *pls, ::PLOT_LEGEND legend, PLFLT aspect, PLFLT &width, PLFLT &height);
  void RenderLegend( plstream *pls, PLFLT &width, PLFLT &height );
};


// 
// plplot support structure for native zoom
//
struct zoom_stack
{
public:
  PLFLT xmin; // x min  value
  PLFLT ymin; // y min value
  PLFLT zmin; // z min value
  PLFLT xmax; // x max  value
  PLFLT ymax; // y max value
  PLFLT zmax; // z max value

  zoom_stack() : xmin(TR_NO_FLOAT), ymin(TR_NO_FLOAT), zmin(TR_NO_FLOAT),
		 xmax(TR_NO_FLOAT), ymax(TR_NO_FLOAT), zmax(TR_NO_FLOAT) {};
  bool operator== (const zoom_stack &other) const 
  { return ( xmin == other.xmin 
	    && xmax == other.xmax 
	    && ymin == other.ymin 
	    && ymax == other.ymax
	    && zmin == other.zmin 
	    && zmax == other.zmax ); 
  };
  bool operator!= (const zoom_stack &other) const { return operator== (other) == false; };
  zoom_stack &operator= (const zoom_stack &other) 
  { 
    xmin = other.xmin; 
    xmax = other.xmax; 
    ymin = other.ymin; 
    ymax = other.ymax; 
    zmin = other.zmin; 
    zmax = other.zmax; 
    return *this;
  };
  void init() {
      xmin = TR_NO_FLOAT;
      xmax = TR_NO_FLOAT;
      ymin = TR_NO_FLOAT;
      ymax = TR_NO_FLOAT;
      zmin = TR_NO_FLOAT;
      zmax = TR_NO_FLOAT;
  }
  bool HasValues()
  {
      return (xmin != TR_NO_FLOAT || xmax != TR_NO_FLOAT || 
              ymin != TR_NO_FLOAT || ymax != TR_NO_FLOAT || 
              zmin != TR_NO_FLOAT || zmax != TR_NO_FLOAT);
  }
};

//
// buffer class that gets re-used. This saves up from some memory
// allocations of potentially large data.
class ReusableBuffer
{
private:
    PLFLT *buffer;
    int allocated_size;
    static vector<PLFLT> xindex_data;
public:
    ReusableBuffer() : buffer(NULL), allocated_size(0) {};
    ~ReusableBuffer();
    PLFLT *Allocate (int new_size);
    PLFLT *GetData ();
    //
    // function for generating data for an x index array. Since we may have
    // to do this a bunch we might as well re-use the data instead of generating
    // it every time.
    static PLFLT *MakeXIndex(int new_size);
};

class PlotRenderQueueEntry
{
protected:
    PLINT m_drawcolor;
    plstream *m_pls;

public:
    PlotRenderQueueEntry (plstream *pls, PLINT drawcolor) : m_pls(pls), m_drawcolor(drawcolor) {};
    virtual ~PlotRenderQueueEntry() {};
    void SetColor();
    virtual void Execute(PlotRenderer *renderer) = 0;
    virtual wxString GetName() = 0;
};

class PlotRenderQueueEntryLine : public PlotRenderQueueEntry
{
private:
    PLINT m_count;
    vector<PLFLT> m_xdata;
    vector<PLFLT> m_ydata;
public:
    PlotRenderQueueEntryLine (plstream *pls, PLINT drawcolor, PLINT count, PLFLT *xdata, PLFLT *ydata); 
    ~PlotRenderQueueEntryLine();
    void Execute(PlotRenderer *renderer);
    wxString GetName() { return wxString("PlotRenderQueueEntryLine");}
};

class PlotRenderQueueEntryPoin : public PlotRenderQueueEntry
{
private:
    PLINT m_count;
    vector<PLFLT> m_xdata;
    vector<PLFLT> m_ydata;
    PLINT m_code;
public:
    PlotRenderQueueEntryPoin (plstream *pls, PLINT drawcolor, int count, PLFLT *xdata, PLFLT *ydata, PLINT code); 
    ~PlotRenderQueueEntryPoin();
    void Execute(PlotRenderer *renderer);
    wxString GetName() { return wxString("PlotRenderQueueEntryPoin");}
};

class PlotRenderQueueEntryPoin3 : public PlotRenderQueueEntry
{
private:
    PLINT m_count;
    vector<PLFLT> m_xdata;
    vector<PLFLT> m_ydata;
    vector<PLFLT> m_zdata;
    PLINT m_code;
public:
    PlotRenderQueueEntryPoin3 (plstream *pls, PLINT drawcolor, int count, PLFLT *xdata, PLFLT *ydata, PLFLT *zdata, PLINT code); 
    ~PlotRenderQueueEntryPoin3();
    void Execute(PlotRenderer *renderer);
    wxString GetName() { return wxString("PlotRenderQueueEntryPoin3");}
};

class PlotRenderQueueEntryJoin : public PlotRenderQueueEntry
{
private:
    PLINT m_count;
    vector<PLFLT> m_xdata;
    vector<PLFLT> m_ydata;
    vector<PLFLT> m_xdata2;
    vector<PLFLT> m_ydata2;
public:
    PlotRenderQueueEntryJoin (plstream *pls, PLINT drawcolor, PLINT count, PLFLT *xdata, PLFLT *ydata, PLFLT *xdata2, PLFLT *ydata2); 
    ~PlotRenderQueueEntryJoin();
    void Execute(PlotRenderer *renderer);
    wxString GetName() { return wxString("PlotRenderQueueEntryJoin");}
};

class PlotRenderQueueEntryFill : public PlotRenderQueueEntry
{
private:
    PLINT m_count;
    PLINT m_vertices;
    vector<PLFLT> m_xdata;
    vector<PLFLT> m_ydata;
public:
    PlotRenderQueueEntryFill (plstream *pls, PLINT drawcolor, PLINT count, PLINT vertices, PLFLT *xdata, PLFLT *ydata); 
    ~PlotRenderQueueEntryFill();
    void Execute(PlotRenderer *renderer);
    wxString GetName() { return wxString("PlotRenderQueueEntryFill");}
};

class PlotRenderQueueEntryMesh : public PlotRenderQueueEntry
{
private:
    PLINT m_xcount;
    PLINT m_ycount;
    PLINT m_opt;
    vector<PLFLT> m_xdata;
    vector<PLFLT> m_ydata;
    vector<PLFLT> m_zdata;
public:
    PlotRenderQueueEntryMesh (plstream *pls, PLINT drawcolor, PLFLT *xdata, PLFLT *ydata, PLFLT *zdata, PLINT xcount, PLINT ycount, PLINT opt); 
    ~PlotRenderQueueEntryMesh();
    void Execute(PlotRenderer *renderer);
    wxString GetName() { return wxString("PlotRenderQueueEntryMesh");}
};

class PlotRenderer
{
    static const int QUANTUM_RENDER_POINTS;
public:
    enum PlotArea
    {
        PLOT_WINDOW,
        PLOT_XAXIS,
        PLOT_YAXIS,
        PLOT_NONPLOT
    };
private:
    wxEvtHandler *m_notifyWindow;
    flexiPanel *m_panel;
    wxStopWatch m_timer;
    int m_height, m_width;      // dimensions of the window in pixels
    plstream *m_pls;            // stream to which we will render the plot
    bool m_isThumb;             // thumbnail flag, not everything gets drawn on a thumbnail
    bool m_MinMaxMode;          // in min/max mode, we record min/max values instead of plotting
    plot_proxy_object *m_obj;   // the object to be plotted
    zoom_stack m_zoom;          // m_zoom defines the boundaries of the current window
    zoom_stack m_minmax;        // m_minmax tracks the min and max values of the data
    PLFLT m_rtalt, m_rtaz;      // altitude and azimuth, used for 3d plotting
PLFLT m_3dZoom;            // Mousewheel zoom setting for 3D plots
    bool m_render_in_progress;  // track if we are in a render, so we do not reenter the renderer
    bool m_needs_redraw;        // dirty flag for the render
    bool m_needs_init;          // dirty flag for initialization
    ReusableBuffer buffer;      // buffer used to hold temporary data values
    signed int m_last_render_time;    // time it took for the last render
    bool m_showRenderTime;      // print a log message with the render time
    PLOT_BASIC_TYPE m_basic_type;
    flexiLegend m_legend;
    PLFLT m_vpxmin, m_vpxmax, m_vpymin, m_vpymax; // viewport dimensions
    int m_render_queue_size;    // initial number of render events
    std::queue <PlotRenderQueueEntry*> m_renderQueue;
    FlexiDataSource *m_sites;   // where to get the site to render 
    std::vector<bool> m_siteState; // list of sites currently displayed
    bool m_multiSite;           // current plot is multisite
    static std::set<PlotRenderer*> s_renderList;

public:
    PlotRenderer (bool isThumb);
    ~PlotRenderer ();
    void Init();         // reset zoom, pan, altitude and azimuth
    void SetColors ();   // initialize the stream with our custom colors. SetStream calls this
    //
    // The rendering functions
    bool RenderPlot(wxEvtHandler *notifyWindow, bool objectChanged, bool AbortOnRecursion = false);
    void CalcViewPort(PLFLT &xtick, PLFLT &ytick, PLFLT &ztick);
    bool InitializeZoom(bool objectChanged);
    bool RenderPlotFrame();
    bool RenderVar(wxString name, BasicVar var, int &colorhandle, const DAPlotDataConfig &plotDataConfig);
    //
    // utilities for keeping track of min/max data values
    void InitMinMax ();
    void RecordMinMax (int count, PLFLT *xdata, PLFLT *ydata, PLFLT *zdata = NULL);
    //
    // these are wrappers to plplot APIs that optionally record min/max data values
    void Line(PLINT drawcolor, int count, PLFLT *xdata, PLFLT *ydata);
    void Poin ( PLINT drawcolor, PLINT count, PLFLT *xdata, PLFLT *ydata, PLINT code );
    void Join ( PLINT drawcolor, PLINT count, PLFLT *xdata, PLFLT *ydata, PLFLT *xdata2, PLFLT *ydata2 );
    void Mesh( PLINT drawcolor, PLFLT *xdata, PLFLT *ydata, PLFLT *zdata, PLINT xcount, PLINT ycount, PLINT opt );
    void Poin3( PLINT drawcolor, PLINT count, PLFLT *xdata, PLFLT *ydata, PLFLT *zdata, PLINT code );
    void Fill (PLINT drawcolor, PLINT count, PLINT vertices, PLFLT *xdata, PLFLT *ydata );
    // this is used to plot histograms
    void val_bin( 
              PLINT nbin,   // number of bins
	      PLFLT *xx,    // x array indexes
	      PLFLT *yy,    // y array bin values
	      PLINT flags,  // flags to draw bars and lines 1=draw bar, 2=draw lines, 3=draw both
	      PLINT plline_color, // line color
	      PLINT plfill_color, // bar fill color
	      bool bar_quanta,   // if false bar size is 1, if true bar size = max-min/bars
	      PLFLT startv,   // starting value
	      PLFLT quantav);   // this is the  max-min/nbin value

    // utility for speeding up symbol plots
    void RemoveRedundantPairs (PLINT &count, PLFLT *xdata, PLFLT *ydata);
    bool SplitXYZData ( PLFLT *input, vector<PLFLT> &xdata, vector<PLFLT> &ydata, vector<PLFLT> &zdata, int dim, int npoints, int data_per_point);
    bool ProcessQueue();
    bool RenderQueueEmpty();
    void CloseRenderIfCompleted();
    static bool ProcessRenderQueue();
    // helper function for retrieving data from SVs
    bool GetSVDataAsPlflt (BasicVar &var, PLFLT *&data, int &ndim, int &count1, int &count2);
    // Accessor functions
    void SetObj (plot_proxy_object *obj);  // set the plot_proxy object as the render object
    plot_proxy_object *GetObj();           // get the plot_proxy object
    void SetPanel (flexiPanel *panel);     // panel in which this plot is happening
    void LogError (std::string error);
    void SetStream (plstream *pls);        // set the stream as the render stream and call SetColors
    plstream *GetStream();                 // get the stream
    void SetSize (int width, int height);
    void SetZoom (zoom_stack zoom);        // sets the zoom stack which defines the window bounds
    zoom_stack GetZoom ();                 // get the zoom stack
    void SetAltAz (PLFLT rtalt, PLFLT rtaz);        // set altitude and azimuth for 3d plot types
    void GetAltAz (PLFLT &rtalt, PLFLT &rtaz);      // read altitude and azimuth
    void calc_world( PLFLT rx, PLFLT ry, PLFLT& wx, PLFLT& wy, PlotArea& window );
    void CheckForSitesChange();           // check to see if site list changed and flag redraw if so
    bool NeedsRedraw();                             // read the needs redraw flag
    void FlagNeedsRedraw(bool needs_redraw = true); // set the needs redraw flag
    void AbortPlotRender();                         // set the abort flag
    signed int GetLastRenderTime();                       // read duration of the last render (in mS)
    bool IsRenderInProgress();
    void gvpd ( PLFLT& vpxmin, PLFLT& vpxmax, PLFLT &vpymin, PLFLT &vpymax );
    PLOT_BASIC_TYPE GetBasicType();
    void SetSiteSource ( FlexiDataSource *mysites ) { m_sites = mysites; } 
    bool IsLogAxis ( PLOT_AXIS axis, int idx = 0 );

    // hnalband: SPR140377
    void CalcPos ( PLFLT wx, PLFLT wy, PLFLT windowWidth, PLFLT windowHeight, wxPoint& pos ); // Calculate position in pixels.
    bool FindNearestPoint ( PLFLT wx, PLFLT wy, PLFLT& nearestWx, PLFLT& nearestWy, int& selectedVar, int& selectedSite); // Gets nearest point and variable and site on which point is.
    bool FindNearestPointForVar ( wxString name, BasicVar var, const DAPlotDataConfig &plotDataConfig,
                                  PLFLT wx, PLFLT wy, PLFLT& nearestWx, PLFLT& nearestWy, PLFLT& minDistance, int& selectedSite, bool allSites = true); // Gets newarest point and site on which it is for one varibale.
    void FindNearestForPairsPlot ( PLFLT wx, PLFLT wy, int npoints, 
                                   PLFLT& nearestWx, PLFLT& nearestWy, PLFLT& minDistance, PLFLT* xdata, PLFLT* ydata); // Gets nearest point and site on which it is for one variable for Pairs plot.
    bool IsSiteActive(int varIdx, int siteIdx); // Checks state of site.
};

// plplot pan and zoom modes 
#define OP_NONE  0   // nada
#define OP_PANX  1   // pan only x axis
#define OP_PANY  2   // pan only y axis
#define OP_PANXY 4   // pan x,y at sme time
#define OP_ZOOM  8   // do a zoom 
#define OP_ORIG  16  // zoom to original scaling
#define OP_HIST  32  // histogram -- no mousey actions?
#define OP_3D_AL 64  // 3d Altitude 
#define OP_3D_AZ 128 // 3d Azimuth
 
// hnalband: SPR140377 - shows which line or vertex of cursors is selected.
enum CursorSelection
{
    SEL_NONE = -1,
    SEL_ONEVERTEX,
    SEL_ONEHOR,
    SEL_ONEVER,
    SEL_TWOVERTEX,
    SEL_TWOHOR,
    SEL_TWOVER
};
 
//
// from wxPLplotDemo.cpp, unison-room, the plot control
//
class PLPlotwindow : public wxWindow // was wxPLplotwindow
{
 private:
  DECLARE_EVENT_TABLE()        // for mouse interactions
  plot_proxy_object *m_object; // pointer to the data object that contains the variables
  signed int m_objtrans;             // object transaction count
  // zoom and pan support 4/1/2011
  bool m_me;  // magic marker enable
  PLFLT m_mm; // magic marker x value.
  bool m_te;  // magic tracker enable
  int m_doom;  // mode for drag zoom, axis pan
  signed int m_lts; // left mouse button time stamp 
  PLFLT m_xanchor, m_yanchor;
  PLFLT m_px[4];  // for the zoom butta rect
  PLFLT m_py[4];
  PlotRenderer m_renderer;
  wxCursor overrideCursor;
  bool m_isBusyCursor;
  bool m_isOverrideCursor;
  
  // hnalband: SPR140377
  bool cursorOne; // First cursor state: enabled/disabled.
  bool cursorTwo; // Second cursor state: enabled/disabled.
  bool isHandCursor; // True if mouse is on cursor vertex or line
  wxPoint cursorOnePos; // Position of first cursor.
  wxPoint cursorTwoPos; // Position of second cursor.
  PLFLT cursorOneWx;
  PLFLT cursorOneWy;
  PLFLT cursorTwoWx;
  PLFLT cursorTwoWy;
  wxPoint leftClickPos; // Left button last click position.
  wxPoint middleClickPos; // Middle button last click position.
  wxPoint rightClickPos; // Right button last click position.
  PLFLT rightClickWx;
  PLFLT rightClickWy;
  bool cursorMode; // Last selected mode: false -"Snap to point", true - "Place anywhere".
  bool sizeChanged;
  int lineWidth; // Width for horizontal/vertical lines that should be selectable.
  CursorSelection curSelection; // Selected vertex/line.
  int precision;
  int cursorOneSite; // Site on which is placed first cursor. Used in "Snap to point" mode.
  int cursorTwoSite; // Site on which is placed second cursor. Used in "Snap to point" mode.
  int cursorOneVar;  // Variable on which site is placed first cursor. Used in "Snap to point" mode.
  int cursorTwoVar;  // Variable on which site is placed second cursor. Used in "Snap to point" mode
  
   // variables regarding double buffering from wxPLplotwindow
  wxMemoryDC* MemPlotDC;        //!< Pointer to wxMemoryDC, used for double buffering
  int       m_width;            //!< Saved width of plot, to find out if size changed.
  int       m_height;           //!< Saved height of plot, to find out if size changed.
  int       bitmapWidth;        //!< Width of bitmap, only changed if plot gets bigger
  int       bitmapHeight;       //!< Height of bitmap, only changed if plot gets bigger
  wxBitmap  *MemPlotDCBitmap;   //!< Pointer to bitmap, used for double buffering.
  wxBitmap  *BufferBitmap;      //!< triple buffering!
  int       m_backend;          //!< technology used for rendering.
  bool      m_interact;         //!< flag to interact with the plot, zooming
  int       m_zx1, m_zy1, m_zx2, m_zy2; //!< raw pixel rectangle to hilight if interacting
  int       renderProgress;     //!< percentage of render complete (0-100), -1 for not rendering

 protected :
  wxPLplotstream* m_stream;  //!< Pointer to the wxPLplotstream which belongs to this plot widget

  virtual void OnPaint( wxPaintEvent& event );                //!< Paint event
  virtual void OnErase( wxEraseEvent & WXUNUSED( event ) );   //!< Erase event

  PLPlotwindow() :
    wxWindow(NULL,-1), m_object(NULL), m_objtrans(0), m_me(false), m_mm(0.0),
    m_te(false), m_doom(0), m_lts(0), m_xanchor(0), m_yanchor(0), 
    m_px(),  m_py(), m_renderer(false),
    overrideCursor(), m_isBusyCursor(false), m_isOverrideCursor(false), isHandCursor(false),
    MemPlotDC(), m_width(0), m_height(0), bitmapWidth(0), bitmapHeight(0), 
    MemPlotDCBitmap(NULL), m_backend(0), m_interact(false),
    m_zx1(0), m_zy1(0), m_zx2(0), m_zy2(0), m_stream(NULL), renderProgress(-1),
    cursorOne(false), cursorTwo(false), cursorOnePos(), cursorTwoPos(), cursorOneWx(0.0), cursorOneWy(0.0),cursorTwoWx(0.0), cursorTwoWy(0.0),
    leftClickPos(), middleClickPos(), rightClickPos(), rightClickWx(0.0), rightClickWy(0.0),
    cursorMode(true), sizeChanged(false), lineWidth(5), curSelection(SEL_NONE), precision(3), 
    cursorOneSite(-1), cursorTwoSite(-1), cursorOneVar(-1), cursorTwoVar(-1)
      {}
  
 public:
  PLPlotwindow( wxWindow* parent = NULL, 
		wxWindowID id = -1, 
		const wxPoint& pos = wxDefaultPosition,
                const wxSize& size = wxDefaultSize, 
		signed int style = wxWANTS_CHARS,
                int pl_style = wxPLPLOT_NONE );

  virtual ~PLPlotwindow();
  
  virtual void ZoomNone();
  virtual void ZoomIn(PLFLT mouse_x=-1.0, PLFLT mouse_y=-1.0, PLFLT mouse_z=-1.0);
  virtual void ZoomOut(PLFLT mouse_x=-1.0, PLFLT mouse_y=-1.0, PLFLT mouse_z=-1.0);
  virtual void Pan ( int );
  virtual void ReplaySetup(bool AbortOnRecursion = false);
  virtual void SavePicture( int mode );
  virtual void SetPTObject ( plot_proxy_object *obj );
  virtual plot_proxy_object *GetPTObject() const { return m_object; }
  virtual void Clean();
  virtual void InitRenderer();

  void SetBusyCursor();
  void SetOverrideCursor(wxCursor overrideCursor);
  void UnsetBusyCursor();
  void UnsetOverrideCursor();

  // hnalband: SPR140377
  void SetHandCursor(); // Changes to hand cursor.
  void UnsetHandCursor(); // Changes to default cursor.

  void refreshView();  // look at object see if we need to refresh data
  void DebugDump ( const wxString &  );

  // hnalband: SPR140377
  void UpdateMouseCoordinates(PLFLT xx = INFINITY, PLFLT yy = INFINITY); // Updates mouse coordinates in CursorStatus panel.
  void DrawCrosshairs(wxPoint mousePos, PLFLT xx = INFINITY, PLFLT yy = INFINITY, bool isCursor = false); // Draw crosshairs.
  void ChangeCursorsPos(int xDelta, int yDelta, PLFLT wx = INFINITY, PLFLT wy = INFINITY, int cursorNumber = 0); // Changes position of cursors.
  void ChangeCursorsPos(); // Changes position of cursors. 
  void DrawCursors(); // Draw added cursors.
  void AddCursor(wxPoint pos, int cursorNumber, PLFLT xx = -1.0, PLFLT yy = -1.0); // Add cursor with passed number.
  void DeleteCursor(int cursorNumber = -1); // Delete cursor with passed number or all cursors if number is -1.
  void SnapToPoint(); // Changes cursor mode to "Snap to point".
  void PlaceAnywhere(); // Changes cursor mode to "Place anywhere".
  void MouseOnCursor(wxPoint mousePos); // Determines is mouse on one of cursors (on vertex or on extension lines).
  void RefreshCursorStatuses(); // Refreshes CursorStatusPanel
  void SetPrecision(int newPrecision); // Changes precisions in CursorStatusPanel values
  void SetCursorMode(bool cursorMode); // Changes cursor mode to SnapToPoint/PlaceAnywhere
  void CoordinatesToStr(wxString& strX, wxString& strY, PLFLT xx = INFINITY, PLFLT yy = INFINITY, int precision = 3); // Converts coordinates to strings.
  wxString GetCursorValue(int index); // Returns cursor value and unit: index = 1 - cursorOneWx, index = 2 - cursorOneWy, index = 3 - cursorTwoWx, index = 4 - cursorTwoWy
  wxString GetCursorUnit(int index); // Returns cursor unit: index = 1 (or 2) - X_PLOT_AXIS unit, index = 3 (or 4) - Y_PLOT_AXIS unit.
  void ScaleValue(PLFLT& value, PLINT axis); // Use axis unit, scale and offset to compute actual value.
  void UnscaleValue(PLFLT& value, PLINT axis); 

  // hnalband: SPR140377
  void OnKeyDown( wxKeyEvent& event ); // Event handler for EVT_KEY_DOWN.
  void OnKeyUp( wxKeyEvent& event ); // Event handler for EVT_KEY_UP.
  void OnFocus ( wxFocusEvent& event ); // Event handler for EVT_SET_FOCUS.
  void OnKillFocus ( wxFocusEvent& event ); // Event handler for EVT_Kill_FOCUS.

  void OnChar( wxKeyEvent& event );
  void OnMouse( wxMouseEvent &event );
  void OnMouseWheel( wxMouseEvent& event ); 
  void setDataTrackers ( PLFLT xx, PLFLT yy );
  void OnCommand ( wxCommandEvent &event ); // popup menu actions
  void OnRenderComplete ( wxCommandEvent &event );
  void OnIdle ( wxIdleEvent &event ); // render plot during onidle event
  void OnSize ( wxSizeEvent &event );

  // methods from wxPLplotwindow
  bool SavePlotImage();    //!< Save plot bitmap as PNG.
  wxPLplotstream* GetStream() { return m_stream; } //!< Get pointer to wxPLplotstream of this widget.
  int getBackend() { return m_backend; }
  void SetZoomAnchor ( int , int ); //!< Sets the interact flag and starts the drawing in OnPaint        
  void SetZoomPoint ( int , int ); //!< Sets the end point for the zoom rectangle
  void ZoomDone(); //!< stops the interaction processing 
  int GetZoomAnchorX() const; //!< returns the interaction Anchor X pixel value 
  int GetZoomAnchorY() const; //!< returns the interaction Anchor Y pixel value
  flexiPanel *SeekPanel(); // returns parent flexiPanel
  wxWindow *SeekByName( const wxString & ); // find relative panels
};

 
// class to describe and order vars in the text view(s)
class varAtlas 
{
 protected:
  plot_element *m_var; // what var are we operating on?  // DAHandle *m_var;  
  bool m_expand; // state of the +- control for arrays
  wxString m_slicer; // string used to define what indexes you want to see
  int m_viewrow_srt, m_viewrow_stp; // slicer total range after parsing
  vector <int> m_indexes; // list of indexes from the results of slicer parsing
  int m_max0;  // cached dim 0 max
  int m_max1;  // cached dim 1 max
  int m_max2;  // cached dim 2 max

  void SetRowViewStart( int val );
  void SetRowViewEnd( int val );
  void GetDefaultSlicerString ( wxString & ); // default string for slicer
  int GetDefaultMax(); // default folded array max size

 public:
  varAtlas( plot_element *var );
  virtual ~varAtlas() { m_var = 0; }
  plot_element *GetVar () const;  // get var it references.
  void SetExpand( bool val );
  bool GetExpand() const;

  int GetRowViewStart() const;
  int GetMaxRows() const;

  SV_CONFIG GetSVConfig () const;
  SV_TYPE GetSVType () const;
  PLOT_DISPLAY_TYPE GetFormat() const;

  void DebugDump();

  void ConfigureFromObject();

  int SetSlicerString ( const wxString &, bool from_user ); // user entered slicer string
  int GetSlicerString ( wxString & ); // string resulting from parsing
  int GetSlicedIndex ( int );  // from slicer parsing

  int NToFolded ( int row, int col = -1, int bank = -1 );  // return folded index based on 1-3D coordinate (-1 = no dimension )
  int FoldedToN ( int folded, int &row, int &col, int &bank ); // calc 1-3D coordinate based on folded index

  int sortkey1() const;
};



//
// presentation text mode control
//
class RicherText : public wxHtmlWindow
{
 private:
  DECLARE_EVENT_TABLE()         // for mouse interactions
  plot_proxy_object *m_object;  // pointer to the data object that contains the variables
  signed int m_objtrans;              // object transaction count
  atlas_array m_atlas;    // array the vars are displayed in, sorted by scalar, SnD, MnD
 public:
  RicherText (wxWindow* parent, 
	      wxWindowID id = wxID_ANY, 
	      const wxPoint& pos = wxDefaultPosition, 
	      const wxSize& size = wxDefaultSize, 
	      signed int style = wxHW_DEFAULT_STYLE, 
	      const wxString& name = "RicherText" );
  virtual ~RicherText();
  virtual void SetPTObject ( plot_proxy_object *obj );
  virtual plot_proxy_object *GetPTObject() const;
  void refreshView();  // look at object see if we need to refresh data
  void DebugDump ( const wxString & );
  flexiPanel *SeekPanel(); // returns parent flexiPanel
  void ClearErrors (); // reset errors from this sheet's flexiPanel
  void ForwardBack( bool goforward ); // forward and back access
};



// 5/26 for stay-on-screen (span) cell text

class ForeverRendererRefData : public wxSheetCellStringRendererRefData
{
 protected:

  DECLARE_SHEETOBJREFDATA_COPY_CLASS( ForeverRendererRefData, wxSheetCellStringRendererRefData )
    
 public:
  ForeverRendererRefData();
  virtual void Draw(wxSheet& grid,
		    const wxSheetCellAttr& attr,
		    wxDC& dc, 
		    const wxRect& rect,
		    const wxSheetCoords& coords,
		    bool isSelected); 
  bool Copy(const ForeverRendererRefData& other);
};





//
// help class for TextTable
//
class TextAdapter : public SheetAdapterWx
{
 public:
  TextAdapter(){}
  virtual ~TextAdapter(){}
  virtual int SSRowToCache(int ss_row);
  virtual int SSColToCache(int ss_col);
  virtual int CacheRowToObj(int cache_row);
  virtual int CacheColToObj(int cache_col);
};


//
// class for sheet displays in flexiPanels
//
class TextTable : public LTXSheetCacheTable 
{
private:
  IdePlotView *m_view;  // for access to data in the doc
  UTL::SITE m_site;     // site to view  
  plot_proxy_object *m_object; // pointer to the data object that contains the variables
  signed int m_objtrans;      // transaction count
  atlas_array m_atlas;  // array the vars are displayed in, sorted by scalar, SnD, MnD
  bool m_fixed_font;      // use fixed width font 


 public:
  TextTable( IdePlotView *,  plot_proxy_object* );
  virtual ~TextTable();
  IdePlotView *GetSVView() const { return m_view; } // note: this class already has a 
  // GetView() that returns a wxSheet
  virtual void SetPTObject ( plot_proxy_object *obj );
  virtual plot_proxy_object *GetPTObject() const { return m_object; }
  int GetNumberRows();
  int GetNumberCols();
  void SetValue( const wxSheetCoords&, const wxString& ); 
  wxString GetValue( const wxSheetCoords& coords );
  bool IsEmptyCell( const wxSheetCoords& ) { return FALSE; }
  virtual wxSheetCellAttr GetAttr( const wxSheetCoords&, wxSheetAttr_Type );
  virtual wxSheetCellAttr GetOrCreateAttr ( const wxSheetCoords &, wxSheetAttr_Type ) const;
  virtual void makeCell( int grid_row, int grid_col );
  virtual void RefreshTable();
  virtual TextAdapter *GetAdapter() { return (TextAdapter*)GetSheetAdapter(); }
  virtual void SetAdapter(TextAdapter *adapter) { SetSheetAdapter(adapter); }
  virtual void Rebuild(bool redrawTable = true);
  virtual void ApplyColumnWidths();
  virtual void UpdateSettings(){}
  virtual void FlushCache();
  void refreshView();  // look at object see if we need to refresh data
  void DebugDump ( const wxString & );
  void PrepareVarAtlas( bool clear_list = false ); // vars changed in the PPO, recalc view array.
  int InAtlas ( int rown, int &startingrow ); // which var are we in and which row 
  plot_element *GetAtlasVar( int atlas_num ); // return var in atlas 
  void SetAtlasExpand ( int atlas_num, bool );
  bool GetAtlasExpand( int atlas_num );
  int GetAtlasName ( int atlas_num, bool &isarray, wxString &string ); 
  int GetAtlasIndexString ( int atlas_num, int foldedindex, wxString &string ); 
  int GetAtlasDataString ( int atlas_num, int foldedindex, int site, bool &issited, bool &isscalar, wxString &string ); 
  wxString formatElement ( DAPlotDataConfig how, BasicVar var, UTL::SITE site, int row, int col, int bank );
  static wxString formatter ( DAPlotDataConfig how, wxString &string, int value );
  static wxString formatter ( DAPlotDataConfig how, wxString &string, unsigned int value );
  static wxString formatter ( DAPlotDataConfig how, wxString &string, double value );
  static wxString formatter ( DAPlotDataConfig how, wxString &string, bool value );
  static wxString formatter ( DAPlotDataConfig how, wxString &string, std::string value );
  static wxString formatter ( DAPlotDataConfig how, wxString &string, UTL::StringS value );
  void ViewExpandAll();
  void ViewCollapseAll();
  int GetAtlasSlicerString ( int atlas_num, wxString &string ); 
  int SetAtlasSlicerString ( int atlas_num, const wxString &string ); 
  void clearSpans();  // clear all active spans
  int GetAtlasSummaryText ( DAPlotDataConfig cfg, BasicVar data, UTL::SITE site, wxString &string );
  int GetAtlasSummaryString ( int atlas_num, int column, wxString &string );
  void ZapAtlas( void *elem_ptr ); // clear the atlas, -1 = all
  void ClearErrors (); // reset errors from this sheet's flexiPanel
  bool SetAtlasDataString ( int atlas_num, int foldedindex, int col, const wxString & );
};

class TextSheet : public UnisonSheet 
{
 protected:
  DECLARE_CLASS(TextSheet)
  DECLARE_EVENT_TABLE()

  virtual void ShowContextMenu( wxWindow*, const wxPoint&, const wxSheetCoords& );
  
 public:
  TextSheet(wxWindow *parent, wxWindowID id, const wxPoint& pos = wxDefaultPosition,
	  const wxSize& size = wxDefaultSize,signed int style = wxWANTS_CHARS,
	  const wxString& name = wxT("TextSheet"));
  virtual ~TextSheet();
  void OnSheetLeftClickEvent(wxSheetEvent& event);
  flexiPanel *SeekPanel(); // returns parent flexiPanel
};


//
// items in the flexiDesktop panel, supports 
//   empty, plot and text
//
class flexiPanel : public wxPanel
{
  DECLARE_EVENT_TABLE()        // for mouse interactions
  protected:
  IdePlotView *m_ewview;       // pointer to the host ewView 
  plot_proxy_object *m_object; // pointer to the data object that contains the variables 
  int m_content;               // what type of editor(s) is in the flexiPanel
  wxToolBar *m_toolbar;        // a toolbar for entries ( not installed)
  flexiTitle *m_header;        // replacement for titleToolbar
  PLPlotwindow *m_plot;        // used the plot version of an entry 
  RicherText *m_presentation;  // presentation (html) text mode
  TextSheet *m_svgrid;         // wxsheet to show text values
  TextTable *m_table;          // sheet data source for SV viewer
  wxButton *m_errorButton;
  bool m_is_used;              // used by user  
  std::vector<std::string> m_errors;  

 public:
  flexiPanel (IdePlotView *iview,
	      flexiDesktop* parent, 
	      wxWindowID id = wxID_ANY, 
	      const wxPoint& pos = wxDefaultPosition, 
	      const wxSize& size = wxDefaultSize, 
	      signed int style = wxBORDER_SIMPLE, 
	      const wxString& name = "flexiPanel");
  
  virtual ~flexiPanel ();
  virtual wxToolBar *GetToolbar() { return m_toolbar; }
  flexiTitle *getHeader() const { return m_header; }
  PLPlotwindow *get_plot() const { return m_plot; } 
  RicherText *get_presentation() const { return m_presentation; }  // presentation text mode
  TextSheet *get_text() const { return m_svgrid; }
  TextTable *get_table() const { return m_table; } // sheet data source from SV viewer
  void SetewView( IdePlotView *vw ) { m_ewview = vw; }
  IdePlotView *GetewView() const { return m_ewview; }
  virtual void SetPTObject ( plot_proxy_object * );
  virtual plot_proxy_object *GetPTObject() const;
  void refreshView();  // look at object see if we need to refresh data
  void ShowEditor ( bool primary );
  int ShowingEditor() const;
  int GetContent() const;
  void SetContent( int val );
  void Clean(); // clear out old information, prep for being reused.
  void PrepareForContent();
  void PrepareForDrop (); // goes and finds the viewed editor and makes it a drop target
  void SetUsed ( bool set ) { m_is_used = set; }
  bool GetUsed() const { return m_is_used; }
  void UpdateErrorDisplay();
  void AddError (std::string error, bool updateDisplay = true);
  void ClearErrors (bool updateDisplay = true);

  void rightClick(wxMouseEvent& event);
  void OnCommand (wxCommandEvent & ); // event handler for toolbar commands
  void DebugDump ( const wxString & );
  void ViewExpandAll();
  void ViewCollapseAll();
  void ZapAtlas( void *elem_ptr = NULL ); // clear the text atlas, -1 does all
  void FullScreen ( bool ); // delegate full screening down into titlebar
  void FocusHotEditor(); // sets the kbd focus and makes hot the used editor
  void ForwardBack( bool goforward ); // tell ALL html controls the same thing 
  void OnWindowScroll (wxScrollEvent &event); // 181881
};


//
// a toolbar object for the flexiWorkSpace   
//
class flexiToolbar : public wxPanel
{
 protected :
  DECLARE_EVENT_TABLE()  // for mouse interactions
    //  wxBitmap m_ws;         // add ws icon 
  wxBitmap m_add;        // add plot icon 
  wxBitmap m_print;      // print icon 
  wxBitmap m_defaults;       // defaults icon 
  wxBitmap m_clear;      // clear ws icon  
  wxBitmap m_vsites;     // set sites icon 
  rect_array m_locations;  // geographical item placement
  wxArrayString m_labels; // text for icons
  LTXCSiteControl *m_sitectrl;
public:
  flexiToolbar (wxWindow* parent);
  virtual ~flexiToolbar ();
  LTXCSiteControl *GetSiteCtrl() { return m_sitectrl; }
  void paintEvent(wxPaintEvent & evt);
  void render(wxDC& dc);
  void OnSize(wxSizeEvent& event); // fix locations
  int HitTest(const wxPoint& point ) const;
  void mouseMoved(wxMouseEvent& event);
  void mouseDown(wxMouseEvent& event);
  void mouseReleased(wxMouseEvent& event);
  void rightClick(wxMouseEvent& event);
  void mouseLeftWindow(wxMouseEvent& event);
  void DebugDump ( const wxString & );
  void OnCommand (wxCommandEvent & ); // event handler for toolbar commands
};



// a footer object for the flexiSpace
// has text area, x,y trackers
#define PTO_ERROR     600000
#define PTO_WARNING    10000
#define PTO_GOOD       10000
#define PTO_GENERAL     5000

class flexiFooter : public wxPanel
{
protected:
  DECLARE_EVENT_TABLE()          // for mouse interactions
  wxStaticText *m_statustracker; // text area ... either a string or a control
  wxStaticText *m_xtracker;      // x tracker ... either a string or a control
  wxStaticText *m_ytracker;      // y tracker ... either a string or a control
  wxBitmapButton *m_toggle;      // toggle filmstrip   
  wxBitmapButton *m_addws;       // add workspace button 
  wxBitmap m_film;               // filmstrip icon
  wxTimer m_messTimer;           // how long regular, and warning messages are displayed
  
 public:
  flexiFooter(wxWindow *);
  virtual ~flexiFooter();

  wxStaticText *GetStatusTracker() { return m_statustracker; } 
  wxStaticText *GetXTracker() { return m_xtracker; }
  wxStaticText *GetYTracker() { return m_ytracker; }
  wxBitmapButton *GetToggle() { return m_toggle; }
  wxBitmapButton *GetAddWs() { return m_addws; }
  
  void SetStatusTrackerText ( const wxString & );
  void SetStatusTrackerColor ( const wxColour & );
  void SetXTrackerText ( const wxString & );
  void SetYTrackerText ( const wxString & );
  void SetMessageTimeout ( int );

  void OnCommand (wxCommandEvent & ); // event handler for wxBitmapButton
  void OnTimer ( wxTimerEvent& );

  size_t GetLengthText() {return xLength + yLength;}   //Length of X + Y SPR143708

 private:
  bool m_filmstrip_minimized;    // Keep track of filmstrip state
  size_t xLength; // Length of X SPR143708
  size_t yLength; // Length of Y SPR143708
};

 
//
// a flexible workspace Window - shows 0-9 flexiPanels
//
#define VLEFT 0x01 // left
#define VRIGT 0x02 // right
#define VTOPP 0x04 // top
#define VBOTM 0x08 // bottom
#define VLR   0x03 // left right
#define VTB   0x0C // top bottom

class flexiDesktop : public wxScrolledWindow  
{
protected:
  DECLARE_EVENT_TABLE()   // for mouse interactions, event handlers
  IdePlotView *m_ewview;  // pointer to the host ewView 
  int m_object_handle;    // workspace handle
  signed int m_objtrans;        // transaction count for object
  wsPanel *m_wspanel;     // pointer to parent container
//  panel_array m_slots;    // array of entrys that are displayed
  std::vector<flexiPanel*> m_slots;
  std::vector<flexiPanel*> m_unused_slots;
  rect_array m_locations; // geographical entrypanel placement
  std::map<int,wxRect> m_custom;    // custom geographical placement
  int m_cnum;             // number requested for custom arrangement
  int m_full_index;       // full screen a contained entry or -1 for off
  int m_drag_slot;        // for DND reordering
  int m_cached_config;    // which configuration for num of panels is being used
  rect_array m_lcr; // values for rects 
  bool m_needChildFocus;  // notify AUI manager that a child has received focus
  // hnalband: SPR140377
  int activePlotWndId; // Id of plot window over which is mouse (can be not focused).
   
 public:
  
  flexiDesktop ( IdePlotView *iview,
	    wxWindow* parent,
	    wxWindowID id = -1, 
	    const wxPoint& pos = wxDefaultPosition, 
	    const wxSize& size = wxDefaultSize, 
	    signed int style = wxHSCROLL | wxVSCROLL, 
	    const wxString& name = "flexiDesktop");
  
  virtual ~flexiDesktop();
  void SetewView( IdePlotView *vw ) { m_ewview = vw; }
  IdePlotView *GetewView() const { return m_ewview; }
  wsPanel *GetWsPanel() const { return m_wspanel; }
  void SetWsPanel( wsPanel *panel ) { m_wspanel = panel; }  
  void SetWorkspace (workspace_proxy_object *);
  workspace_proxy_object *GetWorkspace();
  int ComposeFromObject();  // regets all information from proxy objects

  void fullScreenEntry( int );  // full screening support
  void clearFullScreen();
  int getFullScreen() const;

  void prepareLocations ( bool update=true ); // prepare geometry for layout
  void layoutLocations();  // do layout of entryPanels unhide them
  void SetLocationDefaults( int config ); // installs defaults for a n slot panel configuration.

  void AddHandle ( int objhandle );
  void SetSlotHandle ( int slotnum, int objhandle );
  int GetSlotHandle ( int slotnum );
  int GetSlotFromHandle ( int objhandle );
  int GetSlotFromPanel ( flexiPanel* );
  flexiPanel* GetEntryFromHandle( int objhandle );
  flexiPanel* GetEntryFromSlot( int slot );
  void SwapSlots ( int slot1, int slot2 );
  void RemoveSlot ( int slot );
  void RemovingHandle ( int objhandle );
  void RemovingElement ( void *elem_ptr );

  void OnMouse( wxMouseEvent& ); // add per tile tracker 10-13
  void OnSize(wxSizeEvent& event); // re-layout workspace
  void DebugDump ( const wxString & );
  void refreshViews();  // look at object see if we need to refresh data

  bool AcceptsFocus() const {return true;}  // try this to get rid of the event soak...
  void OnChildFocus(wxChildFocusEvent& event); // try this to get rid of the event soak...
  void OnFocus(wxFocusEvent& event); // try this to get rid of the event soak...
  void OnIdle ( wxIdleEvent &event );

  void PrepareForDrop ( int drag_slot ); // goes and finds the viewers and pressure drops them
  int HitTest ( int, int ); // used for DND drop
  int GetDragSlot() const { return m_drag_slot; }
  void SetCustomLayout ( int slot, wxRect layout );
  void OnCommand (wxCommandEvent & ); // event handler for toolbar commands
  void rightClick(wxMouseEvent& event);
  int vsz ( int total, int percent ); // to calc positions and widths
  void ForwardBack( bool goforward ); // tell ALL html controls the same thing 

  // hnalband: SPR140377
  void SetActivePlotId(int activeWndId) { activePlotWndId = activeWndId; }
  int GetActivePlotId() const { return activePlotWndId; }

}; 


//
// tabbed control for workspaces
//
class flexiNotebook : public wxFlatNotebook
{
 protected:
   DECLARE_EVENT_TABLE()  // for mouse interactions, event handlers
   IdePlotView *m_ewview;  // pointer to the host ewView 
   wsPanel *m_wspanel;     // pointer to parent container
   signed int m_objtrans;        // transaction count for object
 public:
   flexiNotebook( IdePlotView *vw, wxWindow* parent );
   virtual ~flexiNotebook();
   void SetewView( IdePlotView *vw ) { m_ewview = vw; }
   IdePlotView *GetewView() const { return m_ewview; }
   wsPanel *GetWsPanel() const { return m_wspanel; }
   void SetWsPanel( wsPanel *panel ) { m_wspanel = panel; } 
   int ComposeFromObject();  // regets all information from proxy objects
   int GetPageWorkspaceHandle( int ); // gets the workspace_proxy_object handle for a page
   int GetPageFromWorkspaceHandle( int );  //find the page index with the wpo handle
   
   // event handlers
   void OnPageChanging(wxFlatNotebookEvent &);
   void OnPageChanged(wxFlatNotebookEvent &);
   void OnPageClosing(wxFlatNotebookEvent &);
   void OnPageClosed(wxFlatNotebookEvent &);
   void OnContextMenu( wxContextMenuEvent& );

   void OnCommand (wxCommandEvent & ); // event handler for toolbar commands
};

//
// a panel for the notebook+desktops that has a builtin 
// toolbar and footer
//
class wsPanel : public wxPanel
{
 protected:
  DECLARE_EVENT_TABLE()      // for mouse interactions, event handlers
  flexiToolbar *m_toolbar;   // pointer to the toolbar for the workspace
  flexiNotebook *m_notebook; //  pointer to the notebook of workspaces
  flexiFooter *m_footer;     // pointer to the toolbar for the workspace
  IdePlotView *m_ewview;     // pointer to the host ewView 
  daadPanel *m_daad;         // pointer to daadPanel
 public:
  wsPanel ( IdePlotView *iview,
	    wxWindow* parent, 
	    wxWindowID id = wxID_ANY, 
	    const wxPoint& pos = wxDefaultPosition, 
	    const wxSize& size = wxDefaultSize, 
	    signed int style = wxTAB_TRAVERSAL, 
	    const wxString& name = "wsPanel");
  virtual ~wsPanel();
  flexiNotebook *GetNotebook() { return m_notebook; }
  flexiToolbar *GetToolbar() { return m_toolbar; }
  flexiFooter *GetFooter() { return m_footer; }
  void SetewView( IdePlotView *vw ) { m_ewview = vw; }
  IdePlotView *GetewView() const { return m_ewview; }
  void SetDaad( daadPanel *panel) { m_daad = panel; }
  daadPanel *GetDaad() const { return m_daad; }
  void DebugDump ( const wxString & );
};


//
// general drag and drop support class
//
class thumbTextDropTarget : public wxTextDropTarget
{
 protected:
  wxWindow *m_owner;
 public :
  thumbTextDropTarget ( wxWindow * owner ) : wxTextDropTarget(), m_owner(owner) { }
  virtual bool OnDropText ( wxCoord xx, wxCoord yy, const wxString & str );
};


//
// custom bitmap renderer with special Val things...
//
class iconRendererRefData : public wxSheetCellBitmapRendererRefData 
{
 protected :
  wxBitmap m_closer; // closer bitmap 
  bool is_in_workspace; // flag 
 public:  
  iconRendererRefData(const wxBitmap& bitmap = wxNullBitmap, int align = 0);
  virtual void Draw(wxSheet& grid,
		    const wxSheetCellAttr& attr,
		    wxDC& dc, 
		    const wxRect& rect,
		    const wxSheetCoords& coords,
		    bool isSelected );
  void ReallyAlignBmpTextRects(const wxRect& rect, int bmp_align, int text_align,
			       int margin, wxRect& bmpRect, wxRect& textRect);
  bool Copy(const iconRendererRefData& other);
  void SetIsInWorkspace( bool );
  DECLARE_SHEETOBJREFDATA_COPY_CLASS( iconRendererRefData, wxSheetCellBitmapRendererRefData )
};


//
// helper class for the filmstrip icons
//
class proxyObjectIcon : wxEvtHandler  
{
 protected :
  DECLARE_CLASS( proxyObjectIcon )
  DECLARE_EVENT_TABLE()    // for OnRenderComplete message
  FilmstripCtrl *m_parent; // the filmstrip containing this icon
  int m_parentIdx;         // this icon's index in the filmstrip ctrl
  int m_object_handle;   // proxy object handle
  signed int m_objtrans;       // object transaction count
  wxBitmap m_renderBitmap; // we render into this bitmap
  wxBitmap m_bufferBitmap; // this is for a buffer that we can draw onto
  wxBitmap m_bitmap;     // generated bitmap
  wxMemoryDC *m_dc;
  wxPLplotstream *m_pls;
  PlotRenderer m_renderer;

 public:
   proxyObjectIcon ( FilmstripCtrl *parent, int handle ) ;
  ~proxyObjectIcon();
  wxBitmap GetBitmap();
  int GetObjHandle() const;
  int GetObjTrans() const;
  void SetObjTrans ( signed int );
  bool UpdateBitmap(bool forceRender = false);

  bool RenderThumbnail();  // converts plot object handle into a thumbnail
  bool ProcessRenderQueue();
  void OnRenderComplete ( wxCommandEvent &event );
};


//
// the filmstrip to show the defined plots and texts
//
class FilmstripCtrl : public wxSheet  
{
 protected:
  DECLARE_CLASS( FilmstripCtrl )
  DECLARE_EVENT_TABLE()   // for mouse interactions, event handlers
  IdePlotView *m_ewview;   // pointer to the host ewView 
  filmPanel *m_filmpanel;  // pointer to panel
  wxTipWindow *m_tipper;     // tooltips from TestEditor
  wxTimer * m_tip_timer;   // timer for tooltip
  wxString m_current_tip;  // string for tooltip
  wxRect m_current_rect;   // cell dimensions or tooltip placement
  bool m_show_tool_tips;   // flag to enable the showing of tooltips
  int m_tip_delay;         // how long to wait before displaying the tooltip
  wxDragResult m_dragresult; // dnd support 
  handle_array m_objects;  // array of object handles
  std::map<int,proxyObjectIcon*> m_pics; // map, indexed by handle of bitmaps for cells
  signed int m_objtrans;

  void killTipTimer();
#ifdef REMOVE_MTIPS 
  void startTipTimer(const  wxString& tip, wxRect& cellRect);
#endif
  void NotifyIconUpdate (proxyObjectIcon* poi);

  proxyObjectIcon* GetObjectIcon( int obj_handle );
  void UpdateIcons(bool forceRender = false); 
  
 public:
  FilmstripCtrl();
  FilmstripCtrl( wxWindow* parent, wxWindow* filmPanelParent, wxWindowID id = -1, // hnalband: SPR140377 - Modified constructor. Added one more argument (pointer to filmPanel).
		 const wxPoint& pos = wxDefaultPosition, 
		 const wxSize& size = wxDefaultSize,
		 signed int style = 0 );
  virtual ~FilmstripCtrl();
  
  void SetewView( IdePlotView *vw ) { m_ewview = vw; }
  IdePlotView *GetewView() const { return m_ewview; }
  void SetFilmPanel(filmPanel *panel ) { m_filmpanel = panel; }
  filmPanel *GetFilmPanel() const { return m_filmpanel; }
 
  // Get indexes of all selections, if multi-select
  int GetIndexFromHandle ( int );
  int GetHandleFromIndex ( int );
 
  int ComposeFromObject();  // regets all information from proxy objects
  void RefreshIcon (int index);

  wxColour GetGroupColour(int groupnum);
  
  void OnCommand (wxCommandEvent & );
  void OnIdle ( wxIdleEvent &event );
  void OnMouseWheel( wxMouseEvent& event );  // reverse axis

  //  to get a renderer specific hit test 
  virtual void ProcessGridCellMouseEvent( wxMouseEvent& event );  
  void SetMouseCursorMode(int mode, wxWindow *win);
  //per cell tooltips
#ifdef REMOVE_MTIPS 
  void UpdateToolTipHandler(wxMouseEvent& event, bool killTimer);
#endif
  void OnTipTimer( wxTimerEvent & );
  void DoSheetDoubleClickEvent(wxSheetEvent& event); // to close plots 

  void DebugDump ( const wxString & );

  void ScrollToStart();
  void ScrollToEnd();

  void TagIconsInWorkspace ( int workspace_handle );

};

// hnalband: SPR140377 - Grid with wxEVT_MOTION, wxEVT_LEAVE_WINDOW mouse events
class ToolTipGrid : public wxGrid
{
    private:
        wxTipWindow* tipWnd; // tooltip window
        wxTimer* tipTimer;   // timer for tooltip
        wxString currentTip;  // string for tooltip
        wxRect currentRect;   // cell dimensions or tooltip placement
        bool showToolTips;   // flag to enable the showing of tooltips
        int tipDelay;         // how long to wait before displaying the tooltip

    public:
        ToolTipGrid(wxWindow *parent, const wxWindowID id, const wxPoint& pos, const wxSize& size, signed int style);
        virtual ~ToolTipGrid();

    protected:
        DECLARE_EVENT_TABLE();
      	void GridEventConnector(wxMouseEvent& event);
        void OnMouseMove(wxCommandEvent& event);
        void OnMouseLeave(wxCommandEvent& event);
        void KillTipTimer();
        void StartTipTimer(const  wxString& tip, wxRect& cellRect);
        void OnTipTimer( wxTimerEvent& );
        void OnSize(wxSizeEvent &event);
};

// hnalband: SPR140377 - Precision dialog.
class PrecisionDialog : public wxDialog
{
    protected:
        DECLARE_EVENT_TABLE();
        wxSpinCtrl* precisionSpin;
        wxButton* okButton;
        wxButton* cancelButton;
    public:
        PrecisionDialog(wxWindow* parent, int value);
        virtual ~PrecisionDialog();
        int GetPrecSpinValue() { return precisionSpin->GetValue(); }
};

// hnalband: SPR140377 - Cursors status panel
class CursorStatusPanel : public wxPanel
{
    protected:
        DECLARE_EVENT_TABLE() 
        wxRadioButton* snapToPoint; 
        wxRadioButton* placeAnywhere;
        wxStaticText* activePlotName;
        ToolTipGrid* statusGrid;
        wxStatusBar* statusBar;

        PrecisionDialog* preDlg;
        int precision;
        int activePlotWndId;
        wxString plotName;
        wxString traceName;
        int cursorOneSite;
        int cursorTwoSite;

        bool needChildFocus;  // notify AUI manager that a child has received focus

    public:
        CursorStatusPanel(wxWindow* parent);
        virtual ~CursorStatusPanel();
        wxGrid* GetStatusGrid() { return statusGrid; }
        void SetGridCellState(int row, int col, bool isReadOnly = false);
        void SetGridCellValue(int row, int col, const wxString& str);
        void SetRadioButtonsState(bool cursorMode);
        void SetStatusBarText(wxString text);
        void SetActiveWindowId(int wndId = 0);
        void SetActivePlotName(wxString plotName);
        void SetTooltipInfo(int cursorNumber, int selectedSite, wxString plot, wxString trace);
        void GetTooltipInfo(int cursorNumber, int& selectedSite, wxString& plot, wxString& trace);
        bool IsSnapToPointMode() { return snapToPoint->GetValue(); }

    protected:
        void OnCellRightDown(wxGridEvent& ev); // popup
        void ShowContextMenu(const wxPoint& point);
        void OnCommand (wxCommandEvent& ev); // commands
        void OnRadioButton(wxCommandEvent& ev);
        void OnGridCellChange(wxGridEvent& ev);        

        void OnChildFocus(wxChildFocusEvent& event); // try this to get rid of the event soak...
        void OnFocus(wxFocusEvent& event); // try this to get rid of the event soak...
        void OnIdle ( wxIdleEvent &event ); // try this to get rid of the event soak...
};

//
// a panel that can be oriented all 4 directions,
// end double arrows, and resizes elegantly. 
// 10-26-2010 VG
class filmPanel : public wxPanel
{
 protected:
   DECLARE_EVENT_TABLE()        // for mouse interactions, event handlers
   IdePlotView *m_ewview;       // pointer to the host ewView 
   FilmstripCtrl *m_filmstrip;  // pointer to the filmstrip
   CursorStatusPanel* curStatus; // hnalband: SPR140377 - pointer to cursors status panel.
   wxButton *m_end_left;        // scroll to min button
   wxButton *m_end_right;       // scroll to max button
   daadPanel *m_daad;           // pointer to daadPanel

 public:
   filmPanel (IdePlotView *iview,
	      wxWindow* parent, 
	      wxWindowID id = wxID_ANY, 
	      const wxPoint& pos = wxDefaultPosition, 
	      const wxSize& size = wxDefaultSize, 
	      signed int style = wxTAB_TRAVERSAL, 
	      const wxString& name = "filmPanel");
   virtual ~filmPanel ();
   FilmstripCtrl *GetFilmstrip() { return m_filmstrip; }
   CursorStatusPanel* GetCursorStatus() { return curStatus; } // hnalband: SPR140377 - returns pointer to cursors status panel.
   wxButton *GetArrowLeft() { return m_end_left; }
   wxButton  *GetArrowRight () { return m_end_right; }
   void SetewView( IdePlotView *vw ) { m_ewview = vw; }
   IdePlotView *GetewView() const { return m_ewview; }
   void SetDaad( daadPanel *panel) { m_daad = panel; }
   daadPanel *GetDaad() const { return m_daad; }
   // Helpers - Set the size ( for wxThumbnailCtrl )
   
   void OnToolbarCommand ( wxCommandEvent & ); // event handler for toolbar commands
   // Sizes the visible window to this window ( delegate for m_filmstrip )

   void DebugDump (const wxString & );
};





//
// the collection of light room stuff
//
class daadPanel : public UnisonPanel  
{
 protected:
  DECLARE_EVENT_TABLE()          // for mouse interactions, event handlers
  filmPanel *m_film;             // panel that holds the filmstrip+toolbar
  wsPanel *m_ws;                 // panel that holds the workspace+toolbar
  wxPanel* m_winLeft;            // composition panel 
  IdePlotView *m_ewview;         // pointer to the host ewView 
  int m_orientation;             // which ws+film orientation is wanted
  DAPlotDefaults m_defaults;     // defaults for new plots
  wxTimer m_sitesTimer;          // timer to compress multiple site changes
  
 public:
  daadPanel ( IdePlotView *iview,
	      wxWindow* parent, 
	      wxWindowID id = wxID_ANY, 
	      const wxPoint& pos = wxDefaultPosition, 
	      const wxSize& size = wxDefaultSize, 
	      signed int style = wxTAB_TRAVERSAL, 
	      const wxString& name = "daadPanel",
	      int orient = 0 );
  virtual ~daadPanel();
  flexiNotebook *GetNotebook() { return m_ws->GetNotebook(); }
  FilmstripCtrl *GetFilmstrip() const { return m_film->GetFilmstrip(); }
  filmPanel *GetFilmPanel() const { return m_film; }
  wsPanel *GetWsPanel() const { return m_ws; }
  void SetewView( IdePlotView *vw ) { m_ewview = vw; }
  IdePlotView *GetewView() const { return m_ewview; }
  flexiDesktop *GetHotDesktop();
  int NumDesktops();
  flexiDesktop *GetDesktop( int ); 
  void DebugDump ( const wxString & );
  DAPlotDefaults &GetDefaults ();
  void SetDefaults ( DAPlotDefaults );
  void UpdateForSites(); // start the update for sites timer
  void OnTimer ( wxTimerEvent& );  // event handler for sites timer
  
};


// data module for site display
class FlexiDataSource : public SiteDataSource
{
  wxArrayInt m_site_state_array;
  IdePlotView *m_parent;
  
public:
  FlexiDataSource(int num_sites, SiteDataSource::CONTROL_USE_MODE use_mode, IdePlotView * );
  virtual ~FlexiDataSource(){}
  virtual void SetNumberOfSites(int numsites, bool checkAllSame);
  virtual void SetReadOnly(bool readonly) { _read_only = readonly;}
  virtual void SetUnloaded(int num_unloaded);

  // pure functions
  virtual SiteDataSource::SITE_STATE GetSiteState(int site); // like  bool GetPlotSite ( int site );
  virtual void SetChecked(int site0, bool ckIt, bool ckAllSame ); // like void SetPlotSite ( int site, bool state );
  // convience functions 
  int GetNthSite ( int index ); // returns viewable sites in order
  bool GetPlotSite ( SITE site1 ); // application api that is SITE relative
  void SetSiteActive ( SITE site1 ); // use after setting number of sites 
  void SetSiteUnloaded( SITE site1 );
  void UpdateForSites(); //forward the message to start the update for sites timer
  void DebugDump ( const char * );
  std::vector<bool> GetSitesActive(); // state of sites as a vector of bools. Note: vector is indexed starting at 1
};



// the unison specific ewView which hosts the gui.
class IdePlotView : public ewView
{
 private:
  DECLARE_DYNAMIC_CLASS(IdePlotView )
  DECLARE_EVENT_TABLE()     // for mouse interactions, event handlers
  wxWindow *m_parent;       ///< pointer to the parent wxWindow object
  daadPanel *m_panel;       ///< pointer to the composite parent
  FlexiDataSource *m_sitedata; ///< pointer to site data object

public:  
  IdePlotView();
  virtual ~IdePlotView();
  daadPanel *GetEditor() const { return(m_panel); }
  exIdHandles GetMenuHandles();
  exIdHandles GetToolbarHandles();
  bool OnCreate(ewDocument *doc, signed int flags);
  void OnUpdate( ewView *sender, wxObject *hint = (wxObject *)NULL);
  bool OnClose(bool deleteWindow = true);
  void OnCommand (wxCommandEvent & );
  void OnDraw(wxDC *dc);
  virtual void ChangeAuiTitle( const wxString & ); ///< for aui gui changes
  virtual void ChangeAuiBitmap( ewViewIcons ); ///< for aui gui changes
  void DebugDump ( const wxString &);
  void ToggleFilmstrip();
  void SetPlotStatus ( const wxString &str, int bkg_color = 0 );
  void SetPlotTrackers ( const wxString &strx, const wxString &stry );
  wxPrintout *OnCreatePrintout();
  void ImportFile();  // override missing DocView functionality
  void ViewExpandAll();
  void ViewCollapseAll();
  void ViewForwardBack( bool goforward ); //137493 
  FlexiDataSource *GetSiteData() { return m_sitedata; } // pointer to site data object
  void UpdateForSites(); //forward the message to start the update for sites timer
};


// the unison specific document which hosts the object data 
class IdePlotDocument: public ewDocument
{
 protected:
  DECLARE_DYNAMIC_CLASS(IdePlotDocument)
  int ws_handle;
  int slot;

 public:
  IdePlotDocument();
  virtual ~IdePlotDocument();
  virtual bool OnSaveDocument(const wxString& filename);
  virtual bool OnOpenDocument(const wxString& filename);
// 144051 vsargsya 2013-05-17
  virtual bool ExportDocument(EExportType exportType);
  virtual bool PromptExport(EExportType& exportType, wxString& filepath  );  
  virtual bool OnExportDocument(const wxString filename, EExportType type); //plot 3.2.3.1 save to file
  virtual bool IsModified(void) const;
  virtual void Modify(bool mod);
  bool ImportDocument(const wxString& filename); //plot 3.2.3.1 load file
  
  void AddUserPlot ( const wxString &name, const wxString &file, int line=0, int position=0, int args=-1 );
  void AddUserText ( const wxString &name, const wxString &file, int line=0, int position=0, int args=-1 );

  void RemoveWorkspace ( int ws_handle, bool update );
  void FreezeUserObject( int plot_handle, bool update=true );
  void ClearUserObject( int plot_handle, bool update=true );
  void AddPlotToWorkspace ( int ws_handle, int plot_handle, int slot, bool sethot );
  void SetPlotInWorkspace ( int ws_handle, int plot_handle, int slot );
  void SwapPlotsInWorkspace ( int ws_handle, int slot1, int slot2 );
  void RemovePlotInWorkspace ( int ws_handle, int slot, bool and_delete );
  void RemovePlotInFilmstrip ( int plot_handle );
  void SetPlotToExport ( int ws_handle_arg, int slot_arg ) ;
  void GetPlotToExport( int &ws_handle_arg, int &slot_arg ) const;
  void ClearPlotToExport();

  void ClearWorkspace ( int ws_handle );
  
  void RenamePlot ( int handle, const wxString & ); 
  void RenameWorkspace ( int handle, const wxString & ); 
 
  void DebugDump ( const wxString &);
 
  bool OnClientMessage( void* client_obj_ptr, int16 message1, int16 message2,
			int16 message3, int16 message4, int16 message5 );  // site messages
  
};



class IdePlotPrintout: public UnisonPrintout
{
private:
  DECLARE_ABSTRACT_CLASS(IdePlotPrintout)

protected:
  daadPanel *m_panel; // parent object we are printing
  wxRect m_drawRect;  // rectangle in which to draw sheet page
  int m_minPage;
  int m_maxPage;
  const wxImage mypage_bitmap;

  void CalculatePagination();
  bool DrawPage( wxDC *dc, int page );
  void PrintHeaderFooter(int page);  // print header and footer to the dc
  void SetScale();                   // Guaranteed to be before any other functions are called
  wxRect GetPageRect () { return m_pageRect; } // return drawable area of the page
  wxRect GetDrawRect ();                       // return screen area left over after headers and footers
  
 public:
  IdePlotPrintout( daadPanel* daad, const wxString& title, wxString header, wxString footer, const wxImage & );
  void SetPanel( daadPanel* panelCtrl );
  daadPanel* GetPanel()const;
  virtual bool OnPrintPage(int page);
  virtual bool HasPage(int page);
  virtual void GetPageInfo(int *minPage, int *maxPage, int *selPageFrom, int *selPageTo);
  virtual void OnPreparePrinting();

};


 
class DefDialog : public guibuilderDialog 
{
 protected :
  DECLARE_EVENT_TABLE()     // for event handlers
 public:
  DefDialog( wxWindow* parent, 
	     wxWindowID id, 
	     const wxString& title, 
	     const wxPoint& pos = wxDefaultPosition, 
	     const wxSize& size = wxDefaultSize, 
	     signed int style = wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER | wxSTAY_ON_TOP, 
	     const wxString& name = "Defaults");
  virtual ~DefDialog();
  virtual void MapDialog();

  // dialog event handlers - event handlers are not virtual.
  void OnCheck( wxCommandEvent& event );  
  void OnCombo( wxCommandEvent& event );  
  void OnText( wxCommandEvent& event ); 
  void OnClose( wxCloseEvent& event );
};

typedef std::pair<PLOT_AXIS, int> AxisSelection;
class WaveDialog : public guibuilderDialog 
{
 protected :
  DECLARE_EVENT_TABLE()        // for event handlers
  plot_proxy_object *m_plot;   // pointer to the plot object being configured
  flexiPanel *m_panel;         // pointer to plot for update

  plot_proxy_object *GetPTObject() const { return m_plot; }
  void SetVarUI ( DAPlotDataConfig );
  void SetAxisUI ( DAPlotAxisConfig );

 public:
  WaveDialog( plot_proxy_object *,
	      flexiPanel *panel,
	      daadPanel *parent, 
	      wxWindowID id, 
	      const wxString& title, 
	      const wxPoint& pos = wxDefaultPosition, 
	      const wxSize& size = wxDefaultSize, 
	      signed int style = wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER | wxSTAY_ON_TOP, 
	      const wxString& name = "Defaults");
  virtual ~WaveDialog();
  virtual void MapDialog();
  
  // dialog event handlers - event handlers are not virtual.
  void OnCheck( wxCommandEvent& event );  
  void OnCombo( wxCommandEvent& event );  
  void OnText( wxCommandEvent& event );  
  void OnList( wxCommandEvent& event ); 
  void OnMoveVar( wxCommandEvent& event );  // move var on double click
  void OnButton( wxCommandEvent& event );
  void OnClose( wxCloseEvent& event );
  void UpdatePlot();
  void GetAxisSelection ( std::vector<AxisSelection> &axis_selections );
};

class TextDialog : public guibuilderDialog 
{
 protected:
  DECLARE_EVENT_TABLE()        // for event handlers
  plot_proxy_object *m_plot;   // pointer to the plot object being configured
  flexiPanel *m_panel;         // pointer to plot for update

  plot_proxy_object *GetPTObject() const { return m_plot; }
  void SetVarUI ( DAPlotDataConfig );
  
 public:
  TextDialog( plot_proxy_object *,
	      flexiPanel *panel,
	      daadPanel* parent, 
	      wxWindowID id, 
	      const wxString& title, 
	      const wxPoint& pos = wxDefaultPosition, 
	      const wxSize& size = wxDefaultSize, 
	      signed int style = wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER | wxSTAY_ON_TOP, 
	      const wxString& name = "Defaults");
  virtual ~TextDialog();
  virtual void MapDialog();
  
  // dialog event handlers - event handlers are not virtual.
  void OnCombo( wxCommandEvent& event );  
  void OnText( wxCommandEvent& event );  
  void OnList( wxCommandEvent& event );  
  void OnButton( wxCommandEvent& event );
  void OnClose( wxCloseEvent& event );
  void UpdatePlot();
};


#endif
