/////////////////////////////////////////////////////////////////////////////
// Name:        IdePlotRenderer.cpp
// Purpose:     Data Analysis and Display viewing component
// Author:      Val Greene
// Licence:	LTXC Licence
/////////////////////////////////////////////////////////////////////////////

#ifndef IDEAPPLICATION_H
#include "IdeApplication.h"
#endif

#ifndef IDEFRAME_H
#endif
 
#ifndef IDEPLOTTER_H
#endif

#ifndef DAHANDLE_H
#endif

#ifndef ICONSUPPORTH
#endif

#include <wx/clipbrd.h>
#include <wx/dataobj.h>
#include <wx/arrimpl.cpp> 
#include <iomanip>
#include <map>
#include <plplotP.h>

#undef TC // why do we define TC in our build options anyway?
using UTL_SV_Helpers::GetVarSetup;

#include <boost/assign/list_of.hpp>
#include "crash_handler/CrashHandler.h"

using namespace boost::assign;
using namespace std;
extern "C" { 
    void plP_gzback( PLINT **zbf, PLINT **zbc, PLFLT **zbt, PLINT **zbw ); 
}
const PLFLT MIN_VALUE = INFINITY; // in the renderer, infinite values are replaced with the min value for the plot
bool isInfinite (PLFLT x) { return !isfinite(x); }
PLFLT myLog10 (PLFLT x) { return (PLFLT)log10(x); }
map<PLOT_DISPLAY_TYPE, string> PLOT_DISPLAY_TYPE_Strings = map_list_of
    (DEFAULT_PLOT_TYPE,"DEFAULT_PLOT_TYPE")
    (SCATTER_PLOT,"SCATTER_PLOT")
    (LINE_PLOT,"LINE_PLOT")
    (LINE_SCATTER_PLOT,"LINE_SCATTER_PLOT")
    (STEP_PLOT,"STEP_PLOT")
    (PAIRS_PLUSES_PLOT,"PAIRS_PLUSES_PLOT")
    (PAIRS_CIRCLES_PLOT,"PAIRS_CIRCLES_PLOT")
    (PAIRS_LINE_PLOT,"PAIRS_LINE_PLOT")
    (PAIRS_LINE_PLUSES_PLOT,"PAIRS_LINE_PLUSES_PLOT")
    (PAIRS_LINE_CIRCLES_PLOT,"PAIRS_LINE_CIRCLES_PLOT")
    (SPECTRUM_PLOT,"SPECTRUM_PLOT")
    (HISTOGRAM_PLOT,"HISTOGRAM_PLOT")
    (SCATTER_3D_PLOT,"SCATTER_3D_PLOT")
    (SURFACE_3D_PLOT,"SURFACE_3D_PLOT")
    (BINARY_RADIX,"BINARY_RADIX")
    (OCTAL_RADIX,"OCTAL_RADIX")
    (DECIMAL_RADIX,"DECIMAL_RADIX")
    (HEX_RADIX,"HEX_RADIX")
    (SCIENTIFIC_FORMAT,"SCIENTIFIC_FORMAT")
    (ENGINEERING_FORMAT,"ENGINEERING_FORMAT")
    (VARIABLE_WIDTH,"VARIABLE_WIDTH")
    (FIXED_WIDTH,"FIXED_WIDTH")
    (HTML_STRING,"HTML_STRING");
map< PLOT_BASIC_TYPE, string> PLOT_BASIC_TYPE_Strings = map_list_of
    (DEFAULT_BASIC_TYPE,"DEFAULT_BASIC_TYPE")
    (WAVEFORM_PLOT,"WAVEFORM_PLOT")
    (WAVEFORM_HISTOGRAM,"WAVEFORM_HISTOGRAM")
    (WAVEFORM_3D,"WAVEFORM_3D")
    (TEXT_PLOT,"TEXT_PLOT")
    (HTML_PLOT,"HTML_PLOT");
map<PLOT_DISPLAY_TYPE,PLOT_BASIC_TYPE> PlotTypeMap = map_list_of
      (DEFAULT_PLOT_TYPE,DEFAULT_BASIC_TYPE)
      (SCATTER_PLOT,WAVEFORM_PLOT)
      (LINE_PLOT,WAVEFORM_PLOT)
      (LINE_SCATTER_PLOT,WAVEFORM_PLOT)
      (STEP_PLOT,WAVEFORM_PLOT)
      (PAIRS_PLUSES_PLOT,WAVEFORM_PLOT)
      (PAIRS_CIRCLES_PLOT,WAVEFORM_PLOT)
      (PAIRS_LINE_PLOT,WAVEFORM_PLOT)
      (PAIRS_LINE_PLUSES_PLOT,WAVEFORM_PLOT)
      (PAIRS_LINE_CIRCLES_PLOT,WAVEFORM_PLOT)
      (SPECTRUM_PLOT,WAVEFORM_PLOT)
      (HISTOGRAM_PLOT,WAVEFORM_HISTOGRAM)
      (SCATTER_3D_PLOT,WAVEFORM_3D)
      (SURFACE_3D_PLOT,WAVEFORM_3D)
      (BINARY_RADIX,TEXT_PLOT)
      (OCTAL_RADIX,TEXT_PLOT)
      (DECIMAL_RADIX,TEXT_PLOT)
      (HEX_RADIX,TEXT_PLOT)
      (SCIENTIFIC_FORMAT,TEXT_PLOT)
      (ENGINEERING_FORMAT,TEXT_PLOT)
      (VARIABLE_WIDTH,TEXT_PLOT)
      (FIXED_WIDTH,TEXT_PLOT)
      (HTML_STRING,HTML_PLOT);
//
// staticly defined buffer class that gets re-used. This saves us from some memory
// allocations of potentially large data.
ReusableBuffer::~ReusableBuffer() 
{
    if (buffer != NULL)
        delete [] buffer;
}

PLFLT *ReusableBuffer::Allocate (int new_size)
{
    if (new_size > allocated_size)
    {
        try
        {
            if (buffer != NULL)
                delete buffer;
            buffer = new PLFLT[new_size];
            allocated_size = new_size;
        }
        catch (std::exception &e)
        {
            buffer = NULL;
            allocated_size = 0;
            throw e;
        }
    }
    return buffer;
}

PLFLT *ReusableBuffer::GetData () {
    return buffer;
}


//
// function for generating data for an x index array. Since we may have
// to do this a bunch we might as well re-use the data instead of generating
// it every time.
PLFLT *ReusableBuffer::MakeXIndex(int new_size)
{
    if (new_size > xindex_data.size())
    {
        xindex_data.resize(new_size);
        for (int idx = 0; idx < new_size; idx++)
            xindex_data[idx] = (PLFLT)idx;
    }
    return &xindex_data.front();
}

std::vector<PLFLT> ReusableBuffer::xindex_data;

//
// This is a utility function to retrieve the contents of an SV and convert the
// data to an array of PLFLT for passing to the plplot rendering functions.
template <class T>
bool
GetSVDataAsPlfltInternal (BasicVar &var, ReusableBuffer &buffer, int &ndim, int &count1, int &count2)
{
    bool rval = false;
    try
    {
        int count3 = 0;
        UTL::SV_CONFIG cfg = UTL::SV_CONFIG_NONE;
        UTL::SV_TYPE type = UTL::SV_TYPE_NONE;
        if (!var.Valid() || !GetVarSetup(var,type,cfg,ndim,count1,count2,count3))
            throw std::runtime_error ("var invalid");

        const T *s=NULL, *e=NULL;
        UTL_SV_Helpers::GetPointers (var, s, e);
        PLFLT *data = buffer.Allocate(e-s);
        for (int idx = 0; idx < (e-s); idx++)
            data[idx] = (PLFLT)s[idx];
        rval = true;
    }
    catch (std::exception &e)
    {
        ostringstream errmsg;
        errmsg << "Exception occurred in GetSVDataAsPlfltInternal: " << e.what();
        wxLogError (errmsg.str().c_str());
    }
    return rval;
}

//
// this function does the same as the previous, but since the internal SV data
// is already an array of doubles we can just return it and skip the copy/cast step.
bool
GetSVDataAsPlfltDouble (BasicVar &var, PLFLT *&data, int &ndim, int &count1, int &count2)
{
    bool rval = false;
    try
    {
        int count3 = 0;
        UTL::SV_CONFIG cfg = UTL::SV_CONFIG_NONE;
        UTL::SV_TYPE type = UTL::SV_TYPE_NONE;
        if (!var.Valid() || !GetVarSetup(var,type,cfg,ndim,count1,count2,count3))
            throw std::runtime_error ("var invalid");

        double *s=NULL, *e=NULL;
        UTL_SV_Helpers::GetPointers (var, s, e);
        data = s;
        rval = true;
    }
    catch (std::exception &e)
    {
        ostringstream errmsg;
        errmsg << "Exception occurred in GetSVDataAsPlfltDouble: " << e.what();
        wxLogError (errmsg.str().c_str());
    }
    return rval;
}


//
// This is a utility function to retrieve the contents of an SV and convert the
// data to an array of PLFLT for passing to the plplot rendering functions.
bool
PlotRenderer::GetSVDataAsPlflt (BasicVar &var, PLFLT *&data, int &ndim, int &count1, int &count2)
{
    bool rval = false;
    if (!var.Valid())
         return rval;

    switch (var.GetConfig())
    {
    case SV_SCALAR_S:
    case SV_ARRAY_S1D:
    case SV_ARRAY_S2D:
    case SV_LIST_S:
        {
            switch (var.GetType())
            {
            case SV_INT:   
                rval = GetSVDataAsPlfltInternal<int> (var, buffer, ndim, count1, count2); 
                data = buffer.GetData();
                break;
            case SV_FLOAT: 
                rval = GetSVDataAsPlfltDouble (var, data, ndim, count1, count2); 
                break;
            case SV_UINT:  
                rval = GetSVDataAsPlfltInternal<unsigned int> (var, buffer, ndim, count1, count2); 
                data = buffer.GetData();
                break;
            default: 
                {
                    ostringstream err;
                    err << "Variable is not a supported type for plotting";
                    LogError (err.str());
                }
            }
        }
    }
    return rval;
}

//
// Utility to get a single site from an SV as a BasicVar.
bool
GetSiteVar (BasicVar &var, UTL::SITE site, BasicVar &siteVar)
{
    bool rval = false;
     if (!var.Valid())
         return false;

     switch (var.GetConfig())
     {
     case SV_SCALAR_M:
     case SV_ARRAY_M1D:
     case SV_ARRAY_M2D:
     case SV_ARRAY_M3D:
     case SV_LIST_M:
         {
             const utl_BasicVar *iVar =  UTL_SV_Helpers::GetPointer(var);
             const BasicVar *slaveVar = (iVar) ? iVar->GetSlaveVar(site) : NULL;
             siteVar = (slaveVar) ? *slaveVar : UTL_VOID;
             rval = true;
         }
     }
     return rval;

}

//
// utility function to get the list of sites from an SV.
bool
GetSVSiteInfo (BasicVar &var, const UTL::SITE *&sites, int &nsites)
{
    bool rval = false;
    if (var.Valid())
    {
        switch (var.GetConfig())
        {
        case SV_SCALAR_M:
        case SV_ARRAY_M1D:
        case SV_ARRAY_M2D:
        case SV_ARRAY_M3D:
        case SV_LIST_M:
            {
                utl_BasicVar *iVar = UTL_SV_Helpers::GetPointer(var);
                sites = (iVar) ? CurrentSites (nsites) : NULL;
                rval = true;
            }
        }
    }
    return rval;
}

// =========================================================
//  val_bin -- a bin function that looks good and can be
//     applied in multiple sets.
// Mine will start at 0 (instead of viewport ymin) and mine
// will make discrete bars, and the last one wont follow 
// the viewport xmax
// =========================================================

void PlotRenderer::val_bin(
                          PLINT nbin,   // number of bins
                          PLFLT *xdata,    // x array indexes
                          PLFLT *ydata,    // y array bin values
                          PLINT flags,  // flags to draw bars and lines 1=draw bar, 2=draw lines, 3=draw both
                          PLINT plline_color, // line color
                          PLINT plfill_color, // bar fill color
                          bool bar_quanta,   // if false bar size is 1, if true bar size = max-min/bars
                          PLFLT startv,   // starting value
                          PLFLT quantav)  // this is the  max-min/nbin value
{
    if (m_pls == NULL || xdata == NULL || ydata == NULL ) // dont pass go
    {
        printf("val_bin: input pointer is NULL\n");
        return;
    }
    /* Check x[i] are in ascending order */
    for (int nn = 0; nn < nbin - 1; nn++)
    {
        if (xdata[nn] >= xdata[nn + 1])
        {
            printf("val_bin: Elements of x array must be increasing\n");
            return;
        }
    }

    PLFLT width = 1.0, start = 0.0;
    if (bar_quanta)
    {
        width = quantav;
        start = startv;
    }


    if ( flags & 0x01 ) // fill it! VG
    {
        vector<PLFLT> xx, yy;
        for (int nn = 0; nn < nbin; nn++)
        {
            xx.push_back(start + (xdata[nn] * width ));
            yy.push_back(0.0);
            xx.push_back(start + (xdata[nn] * width ));
            yy.push_back(ydata[nn]);
            xx.push_back(start + (xdata[nn] * width ) + width);
            yy.push_back(ydata[nn]);
            xx.push_back(start + (xdata[nn] * width ) + width);
            yy.push_back(0.0);
        }
        Fill (plfill_color, nbin, 4, &xx.front(), &yy.front());
    }
    if (flags & 0x02)  // draw lines
    {
        vector<PLFLT> xx, yy;
        xx.push_back(start + (xdata[0] * width ));
        yy.push_back(0.0);
        for (int nn = 0; nn < nbin; nn++)
        {
            xx.push_back(start + (xdata[nn] * width ));
            yy.push_back(ydata[nn]);
            xx.push_back(start + (xdata[nn] * width )+width);
            yy.push_back(ydata[nn]);
            xx.push_back(start + (xdata[nn] * width )+width);
            yy.push_back(0.0);
        }
        RecordMinMax(xx.size(), &xx.front(), &yy.front());
        Line (plline_color, xx.size(), &xx.front(), &yy.front());
    }
}

int 
GetNextColor(int &color, int bgcolor )
{
     color = (color+1) % (DEFINED_COLORS+ADD_COLORS);
    //
    // skip poor color combos here... and be intensity sensitive
    while ( (color == bgcolor) || (ColorIsDark(color) == ColorIsDark(bgcolor)) )
    {
      color = (color+1) % (DEFINED_COLORS+ADD_COLORS);
    }
    return color;
}

int GetNextMarker(int marker )
{
  int index = marker % LAST_PMKR;
  if (index >= 0 && index < LAST_PMKR ) 
    return PLOT_MARKERS[index];
  return PLOT_MARKERS[0];
}


// =========================================================
//
//   PLPlotwindow  -- a the ltxc plplot 
//
// =========================================================

PLPlotwindow::PLPlotwindow(  wxWindow* parent, 
			     wxWindowID id, 
			     const wxPoint& pos,
			     const wxSize& size, 
			     signed int style, 
			     int pl_style )
  : wxWindow( parent, id, pos, size, style | wxFULL_REPAINT_ON_RESIZE ),
    m_object (NULL),
    m_objtrans(0),
    m_me(false), // magic marker enable
    m_mm(0.0), // magic marker x value.
    m_te(true), // magic tracker enable
    m_doom (0),
    m_lts(0),    // left mouse button time stamp 
    m_px(),
    m_py(),
    m_xanchor(0),
    m_yanchor(0),
    m_renderer (false),
    overrideCursor(),
    m_isBusyCursor (false),
    m_isOverrideCursor (false),
    isHandCursor(false), // hnalband: SPR140377
    MemPlotDC(NULL),
    m_width(640),
    m_height(400),
    bitmapWidth(0),
    bitmapHeight(0),
    MemPlotDCBitmap(NULL),
    BufferBitmap(NULL),
    m_backend(0),
    m_interact(false),
    m_zx1(0), 
    m_zy1(0), 
    m_zx2(0), 
    m_zy2(0),
    m_stream(NULL),
    renderProgress(-1),
    // hnalband: SPR140377
    cursorOne(false),
    cursorTwo(false),
    cursorOnePos(),
    cursorTwoPos(),
    cursorOneWx(0.0),
    cursorOneWy(0.0),
    cursorTwoWx(0.0),
    cursorTwoWy(0.0),
    leftClickPos(),
    middleClickPos(),
    rightClickPos(),
    rightClickWx(0.0),
    rightClickWy(0.0),
    cursorMode(true),
    sizeChanged(false),
    lineWidth(5),
    curSelection(SEL_NONE),
    precision(DEFAULT_PRECISION),
    cursorOneSite(-1),
    cursorTwoSite(-1),
    cursorOneVar(-1),
    cursorTwoVar(-1)
{
  SetName( "PLPlotwindow" );

  // create MemoryDC and set size - if size not set (-1, -1) than
  // set size to (640,400)
  MemPlotDC = new wxMemoryDC;
  if ( size.GetWidth() < 0 || size.GetHeight() < 0 )
    {
      m_width  = 640;
      m_height = 400;
    }
  else
    {
      m_width  = size.GetWidth();
      m_height = size.GetHeight();
    }
  bitmapWidth  = m_width;
  bitmapHeight = m_height;
  
  MemPlotDCBitmap = new wxBitmap( bitmapWidth, bitmapHeight, -1 );
  MemPlotDC->SelectObject( *MemPlotDCBitmap );
  
  m_stream = new wxPLplotstream( (wxDC*) MemPlotDC, m_width, m_height, pl_style );
  
  m_stream->cmd( PLESC_GETBACKEND, &m_backend );
  m_backend = 1 << ( m_backend + 2 );
  
  // tell wxWidgets to leave the background painting to this control
  SetBackgroundStyle( wxBG_STYLE_CUSTOM );

  // set the default (white) bgcolor, else it comes up
  // black and changes to white... icky
  m_renderer.SetStream(GetStream());
  m_renderer.SetSize (m_width, m_height);
  m_renderer.SetPanel (SeekPanel());

  daadPanel *daad = NULL;
  wxWindow *seeker = SeekByName( "wsPanel" ); 
  if (seeker)
    daad = (daadPanel *)seeker->GetParent();  // daad name changes, get one of its children...
  
  if ( daad )
    m_renderer.SetSiteSource( daad->GetewView()->GetSiteData() );
}

PLPlotwindow::~PLPlotwindow()
{  
  MemPlotDC->SelectObject( wxNullBitmap );
  
  if ( MemPlotDCBitmap )
    delete MemPlotDCBitmap;
  
  if ( BufferBitmap )
    delete BufferBitmap;

  if ( m_stream )
    delete m_stream;
  
  if ( MemPlotDC )
    delete MemPlotDC;
}


flexiPanel *PLPlotwindow::SeekPanel()  // returns parent flexiPanel
{
  wxWindow *seeker = wxWindow::FindWindowById ( GetId() ); // start at the button....
  while (seeker)
    {
      if ( seeker && seeker->GetName() && seeker->GetName().Cmp("flexiPanel") == 0 ) // found it
	return (flexiPanel *)seeker;
      seeker = seeker->GetParent();
    }
  return NULL;
}

wxWindow *PLPlotwindow::SeekByName( const wxString &name )  // find relative panels
{
  wxWindow *seeker = wxWindow::FindWindowById ( GetId() ); // start at the button....
  while (seeker)
    {
      if ( seeker && seeker->GetName() && seeker->GetName().Cmp(name ) == 0 ) 
	return seeker;
      seeker = seeker->GetParent();
    }
  return NULL;
}


void PLPlotwindow::SetPTObject ( plot_proxy_object *obj )
{ 
  m_object = obj; 
  m_objtrans = 0;  // we have no knowledge of drawing
  m_renderer.SetObj(obj);
}

void PLPlotwindow::Clean()
{
  if (m_renderer.IsRenderInProgress() )
    m_renderer.AbortPlotRender();
  
    SetPTObject(NULL);
    if ( BufferBitmap )
    {
       delete BufferBitmap;
       BufferBitmap = NULL;
    }
    InitRenderer();
}

void PLPlotwindow::InitRenderer()
{
    m_renderer.Init();
}

void PLPlotwindow::SetBusyCursor()
{
    signed int renderTime = m_renderer.GetLastRenderTime();
    if ((renderTime > 500 || renderTime == 0) && m_isBusyCursor == false)
    {
        m_isBusyCursor = true;
        if (!m_isOverrideCursor)
        {
            static wxCursor watchCursor(wxCURSOR_WATCH);
            SetCursor(watchCursor);
        }
     }
}

void PLPlotwindow::UnsetBusyCursor()
{
    if (m_isBusyCursor)
    {
        m_isBusyCursor = false;
        if (!m_isOverrideCursor)
            SetCursor(wxNullCursor);
    }
}

void PLPlotwindow::SetOverrideCursor(wxCursor overrideCursor)
{
    m_isOverrideCursor = true;
    SetCursor (overrideCursor);

}

void PLPlotwindow::UnsetOverrideCursor()
{
    m_isOverrideCursor = false;
    if (m_isBusyCursor)
    {
        static wxCursor watchCursor(wxCURSOR_WATCH);
         SetCursor(watchCursor);
    }
    else
        SetCursor(wxNullCursor);
}

// hnalband: SPR140377
void PLPlotwindow::SetHandCursor()
{
    isHandCursor = true;
    static wxCursor watchCursor(wxCURSOR_HAND);
    SetCursor(watchCursor);
}

// hnalband: SPR140377
void PLPlotwindow::UnsetHandCursor()
{
    isHandCursor = false;
    SetCursor(wxNullCursor);
}

void PLPlotwindow::SavePicture( int mode ) // from plplot example 20
{
  // modes are 0=jpg, 1=png 

  // plscompression(PLINT)
  // The desired compression level. This is a device-dependent value. 
  // Currently only the jpeg and png devices use these values. For jpeg 
  // value is the jpeg quality which should normally be in the range 0-95. 
  // Higher values denote higher quality and hence larger image sizes. 
  // For png values are in the range -1 to 99. Values of 0-9 are taken as 
  // the compression level for zlib. A value of -1 denotes the default zlib 
  // compression level. Values in the range 10-99 are divided by 10 and then 
  // used as the zlib compression level. Higher compression levels correspond 
  // to greater compression and small file sizes at the expense of more 
  // computation.
   switch ( mode )
    {
    case 1: //  1=png 
      {
	m_stream->scompression ( 1 );
	if ( SavePlotImage())
	  wxLogMessage( wxT("saved png image") );
      }
      break;
    default : // 0 = jpg
      {
        m_stream->scompression ( 91 ); // better than average compression level
	if ( SavePlotImage())
	  wxLogMessage( wxT("saved file `plplot_jpgpic.jpg`") );
      }
      break;
    }
}

// hnalband: SPR140377 - event handler for EVT_KEY_DOWN. Only "Ctrl" key is processed here. 
void PLPlotwindow::OnKeyDown( wxKeyEvent& event )
{
    int keycode = event.GetKeyCode();
    if (keycode == WXK_CONTROL)
    {
        wxPoint pos = event.GetPosition();
        wxSize xsize = GetSize();  // get size of window?
        PLFLT ww = (PLFLT)pos.x / (PLFLT)xsize.GetWidth();
        PLFLT wh = (PLFLT)pos.y / (PLFLT)xsize.GetHeight();
        wh = 1.0 - wh; // y is upside down, this fiX0rs this for this axis config...
        PLFLT wx = 0.0, wy= 0.0;
        PlotRenderer::PlotArea plotarea = PlotRenderer::PLOT_NONPLOT;
        m_renderer.calc_world ( ww, wh, wx, wy, plotarea);
        PLOT_BASIC_TYPE basic_type = m_renderer.GetBasicType();

        if ( plotarea == PlotRenderer::PLOT_WINDOW && basic_type == WAVEFORM_PLOT )
        {
            if (cursorMode)
            {
                DrawCrosshairs(pos, wx, wy);
            }
            else
            {
                PLFLT nearestWx = 0.0, nearestWy = 0.0;
                wxPoint cursorPos;
                int selectedVar = -1, selectedSite = -1;

                if(m_renderer.FindNearestPoint(wx, wy, nearestWx, nearestWy, selectedVar, selectedSite))
                {                    
                    m_renderer.CalcPos(nearestWx, nearestWy, (PLFLT)xsize.GetWidth(), (PLFLT)xsize.GetHeight(), cursorPos);
                    DrawCrosshairs(cursorPos, nearestWx, nearestWy);
                }
            }
        }
    }
    event.Skip();
}

// hnalband: SPR140377 - event handler for EVT_KEY_DOWN. Only "Ctrl" key is processed here. 
void PLPlotwindow::OnKeyUp( wxKeyEvent& event )
{
    int keycode = event.GetKeyCode();

    if (keycode == WXK_CONTROL)
    {
        int activeWndId = ((flexiDesktop*)GetParent()->GetParent()->GetParent())->GetActivePlotId();
        if ( activeWndId != 0)
        {
            wxWindow* activeWnd = FindWindowById(activeWndId);
            if(activeWnd != NULL && activeWnd->GetName().Cmp("PLPlotwindow") == 0 && activeWnd->IsShown())
            {
                activeWnd->Refresh();
            }
        }
    }

    event.Skip();
}

// this event handler is not firing ... why?
// we told it it wants chars.
void PLPlotwindow::OnChar( wxKeyEvent& event )
{
  int shifted = event.ShiftDown() ? 10 : 0;
  int keycode = event.GetKeyCode();
  // wxLogMessage( wxT("Zoomwindow::OnChar () got key %c"), (char)keycode );
  if( keycode==WXK_RETURN 
      || keycode==WXK_SPACE 
      || keycode==WXK_ESCAPE )
    {
    }
  else if ( (char) keycode == 'a' || keycode == WXK_HOME ) // zoom orig
    {
      ZoomNone();
      Refresh(); // hnalband: SPR140377
    }
  else if ( (char) keycode == 'b' || (char) keycode == '-' ) // zoom out
    { 
      ZoomOut();       
    }
  else if ( (char) keycode == 'c' || (char) keycode == '+' ) // zoom in
    {
      ZoomIn(); //, wxPoint(-1,-1));
    }
  else if ( (char) keycode == 'd' || keycode == WXK_LEFT ) // pan left
    {
      Pan ( 2 + shifted );
    }
  else if ( (char) keycode == 'e' || keycode == WXK_RIGHT ) // pan right
    {
      Pan ( 3 + shifted  );
    }
  else if ( keycode == WXK_UP ) // pan up
    {
      Pan (1 + shifted );
    }
  else if ( keycode == WXK_DOWN ) // pan down
    {
      Pan (0 + shifted );
    }
  else if ( keycode == WXK_DELETE ) // clear plot
    {
      IdeApplication *app     = (IdeApplication *)wxTheApp;
      daadPanel      *daad    = NULL;
      flexiPanel     *myentry = SeekPanel();
      wxWindow       *seeker  = SeekByName("wsPanel" );

      if ( seeker  ) // found it daad child
        daad = (daadPanel *)seeker->GetParent();  // daad name changes, get one of its children...

      if (app && daad) // we have an app
        {
          IdePlotDocument *pdoc = (IdePlotDocument *) daad->GetewView()->GetDocument();
  
          if ( myentry && pdoc )
           {
             plot_proxy_object *myobject = myentry->GetPTObject(); // which plot_proxy_object
             if ( myobject )
               {
                 myentry->ZapAtlas();
                 pdoc->ClearUserObject ( myobject->GetHandle() );
               }
           }
        }
      // wxLogMessage( wxT("OnChar(): Clearing plot") );
    }
  else if ( (char) keycode == 's' ) // screenshot
    { 
      // wxLogMessage( wxT("Zoomwindow::OnChar(s) screen capture") );
      SavePicture (0);
    }
  else if ( (char) keycode == 't' ) // screenshot
    {
      //wxLogMessage( wxT("Zoomwindow::OnChar(t) screen capture") );
      Refresh();
      SavePicture (1);
    }
  else if ( (char) keycode == 'u' ) // screenshot
    {
      //wxLogMessage( wxT("Zoomwindow::OnChar(u) screen capture") );
      Update();
      SavePicture (2);
    }
  else if ( (char) keycode == 'm' ) // place magic marker
    {
      wxPoint pos = ScreenToClient(::wxGetMousePosition());  // where the mouse?
      wxSize xsize = GetSize();  // get size of window?
      PLFLT ww = (PLFLT)pos.x / (PLFLT)xsize.GetWidth();
      PLFLT wh = (PLFLT)pos.y / (PLFLT)xsize.GetHeight();
      wh = 1.0 - wh; // note the y is upside down, this fiX0rs this for this axis config...
      PLFLT wx = 0.0, wy = 0.0;
      PlotRenderer::PlotArea plotarea = PlotRenderer::PLOT_NONPLOT;
      m_renderer.calc_world ( ww, wh, wx, wy, plotarea ); // where is mr. mouse
      if ( plotarea == PlotRenderer::PLOT_WINDOW ) 
	{
	  m_mm = wx;  // GET DATA X coordinate
	  if (!m_me) 
	    m_me = true;
	  ReplaySetup();
	}
    }
  else
    event.Skip(); 
}

// the mouse wheel has 3 zones of operation
// plot area == equalized x/y zoom in and out.
// left (and right) of plot area ==  y axis zoom in and out
// bottom (and top) of plot area ==  x axis zoom in and out
void PLPlotwindow::OnMouseWheel( wxMouseEvent& event )
{
  //   wxLogMessage( wxT("Zoomwindow::OnMouseWheel (%d) = %d"), 
  // 		event.GetId(), event.GetWheelRotation()  );

  if (GetPTObject() == NULL ) return; // dont crash, genius

  // determine geography in control ...
  //   calc_world can report if we are in the plot area,
  //
  wxPoint pos = event.GetPosition();
  wxSize xsize = GetSize();  // get size of window?
  PLFLT ww = (PLFLT)pos.x / (PLFLT)xsize.GetWidth();
  PLFLT wh = (PLFLT)pos.y / (PLFLT)xsize.GetHeight();
  wh = 1.0 - wh; // y is upside down, this fiX0rs this for this axis config...
  PLFLT wx = 0.0, wy= 0.0;
  PlotRenderer::PlotArea plotarea = PlotRenderer::PLOT_NONPLOT;
  m_renderer.calc_world ( ww, wh, wx, wy, plotarea);
  PLOT_BASIC_TYPE basic_type = m_renderer.GetBasicType();

      if ( event.GetWheelRotation() < 0 ) 
      { 
        if (plotarea == PlotRenderer::PLOT_WINDOW && basic_type == WAVEFORM_PLOT)
          ZoomOut(wx, wy); // Zoom out to the mouse location
        else if (plotarea == PlotRenderer::PLOT_WINDOW && basic_type == WAVEFORM_3D)
          ZoomOut();       // Zoom out centered
      }
      else
      {
        if (plotarea == PlotRenderer::PLOT_WINDOW && basic_type == WAVEFORM_PLOT)
          ZoomIn(wx, wy);  // Zoom in to the mouse location
        else if (plotarea == PlotRenderer::PLOT_WINDOW && basic_type == WAVEFORM_3D)
            ZoomIn();      // Zoom in centered
      }
  event.Skip();
}


void PLPlotwindow::OnMouse (wxMouseEvent &event) 
{
  bool outside_top   = false; // Was mouse outside of the viewport?
  bool outside_bot   = false;
  bool outside_left  = false;
  bool outside_right = false;
  bool bad_zoom      = false; // Started and ended the zoom outside the plot area -- invalid
  wxPoint pos( event.GetPosition() );
  wxPoint usable_pos;         // calc mouse position capped at edge of viewport
  wxSize xsize = GetSize();  // get size of window?

  if (GetPTObject() == NULL ) return; // dont crash, genius

  PLFLT wcx1= 0.0, wcx2= 0.0, wcy1= 0.0, wcy2= 0.0;
  m_renderer.gvpd ( wcx1, wcx2, wcy1, wcy2 ); // get where the viewport lives

  // the plot area is returned from gvpd in percentages between 0..1
  int pd_x1 = (int)((PLFLT)xsize.GetWidth() * wcx1);
  int pd_x2 = (int)((PLFLT)xsize.GetWidth() * wcx2);
  int pd_y1 = (int)((PLFLT)xsize.GetHeight() * (1-wcy2));
  int pd_y2 = (int)((PLFLT)xsize.GetHeight() * (1-wcy1));

  PLOT_BASIC_TYPE basic_type = m_renderer.GetBasicType();
  // Check if mouse pos is outside of the viewport, if so correct the
  // position numbers  135534 RM  5/29/2011
  if      (pos.x <= pd_x1) {
      usable_pos.x = pd_x1+1;
      outside_left = true;
  }
  else if (pos.x >= pd_x2) {
      usable_pos.x = pd_x2;
      outside_right= true;
  }
  else usable_pos.x = pos.x;

  if      (pos.y <= pd_y1) {
      usable_pos.y = pd_y1+1;
      outside_top  = true;
  }
  else if (pos.y >= pd_y2) {
      usable_pos.y = pd_y2;
      outside_bot = true;
  }
  else usable_pos.y = pos.y;

  // need to convert mouse position to 0.0 - 1.0 of the screen 
  PLFLT ww = (PLFLT)usable_pos.x / (PLFLT)xsize.GetWidth();
  PLFLT wh = (PLFLT)usable_pos.y / (PLFLT)xsize.GetHeight();
  wh = 1.0 - wh; // note the y is upside down, this fiX0rs this for this axis config...

  PLFLT wx = 0, wy = 0;
  PlotRenderer::PlotArea plotarea = PlotRenderer::PLOT_NONPLOT;
  m_renderer.calc_world ( ww, wh, wx, wy, plotarea);

  // hnalband: SPR140377
  daadPanel *daad = NULL;
  wxWindow *seeker = SeekByName( "wsPanel" ); 
  if (seeker)
      daad = (daadPanel *)seeker->GetParent();  // daad name changes, get one of its children...

  if ( event.LeftDClick() ) // double click == zoom out 100%
    {
      ZoomNone();
      Refresh(); // hnalband: SPR140377
    }
  else if( event.ButtonDown(wxMOUSE_BTN_LEFT) ) //  zoom op perhaps
    {
      flexiPanel *myentry = SeekPanel(); // returns parent flexiPanel
      // do focus to editor if not there already
      if (myentry) myentry->FocusHotEditor();
      
      m_lts = event.GetTimestamp(); // get the timestamp to make zoom act better

      if ( plotarea == PlotRenderer::PLOT_WINDOW && basic_type == WAVEFORM_PLOT) // were in the plot area
	{ 
       // // hnalband: SPR140377 - adding cursor.
       if (event.ControlDown())
       {
           if (cursorOne && cursorTwo)
           {
                if (daad)
                {
                    daad->GetFilmPanel()->GetCursorStatus()->SetStatusBarText("Can only have two cursors at a time");
                }
           }
           else
           {
               int cursorNumber = !cursorOne ? 1 : 2;
               if (cursorMode)
               {
                   AddCursor(pos, cursorNumber, wx, wy);
               }
               else
               {
                   PLFLT nearestWx = 0.0, nearestWy = 0.0;
                   wxPoint cursorPos;
                   int selectedSite = -1, selectedVar = -1;

                   if(m_renderer.FindNearestPoint(wx, wy, nearestWx, nearestWy, selectedVar, selectedSite))
                   {
                       if (cursorNumber == 1)
                       {
                           cursorOneVar = selectedVar;
                           cursorOneSite = selectedSite;
                       }
                       else
                       {
                           cursorTwoVar = selectedVar;
                           cursorTwoSite = selectedSite;
                       }
                       m_renderer.CalcPos(nearestWx, nearestWy, (PLFLT)xsize.GetWidth(), (PLFLT)xsize.GetHeight(), cursorPos);
                       AddCursor(cursorPos, cursorNumber, nearestWx, nearestWy);
                   }
                   else
                   {
                       if ( daad )
                       {
                           daad->GetFilmPanel()->GetCursorStatus()->SetStatusBarText("No waveform in viewable area for cursor to snap-to-point");
                       }
                   }
               }
           }
       }
       else
       {
           setDataTrackers ( wx, wy );

           if (curSelection == SEL_NONE)    // hnalband: SPR140377 - set OP_ZOOM mode only if mouse is not on cursors vertex/lines.
           {
              // fill in the initial coords for the zoom rect points
              SetZoomAnchor ( pos.x, pos.y ); 
              m_doom = OP_ZOOM;  // start drawing the butter
              SetOverrideCursor( wxCursor(wxCURSOR_MAGNIFIER) ); //  set cursor
           }
           else
           {
               leftClickPos = pos;
           }
       }
	}
    }  
    else if ( event.ButtonUp(wxMOUSE_BTN_LEFT) )
      {
	if (m_doom == OP_ZOOM)  // we were zooming
	  {
	    m_doom = OP_NONE;  // stop drawing the butter
 	    signed int /*delta = 0,*/ cts = event.GetTimestamp(); // reduce zoom hair trigger
	    //delta = cts - m_lts; // check how long since the button down time occured
            zoom_stack current_zoom = m_renderer.GetZoom();
 	    ZoomDone();     
	    UnsetOverrideCursor();  // reset cursor

	    int xval = pos.x;
	    int yval = pos.y;

            if ( plotarea != PlotRenderer::PLOT_WINDOW )
	      {
		if (pos.x < pd_x1) xval = pd_x1;
		if (pos.x > pd_x2) xval = pd_x2;
		if (pos.y < pd_y1) yval = pd_y1;
		if (pos.y > pd_y2) yval = pd_y2;
	      }

	    if ( abs ( GetZoomAnchorX() - xval ) < 3 ) return;  // we didnt meet the draggging reqs  
	    if ( abs ( GetZoomAnchorY() - yval ) < 3 ) return;    

	    PLFLT ax = (PLFLT)GetZoomAnchorX() / (PLFLT)xsize.GetWidth();
	    PLFLT ay = (PLFLT)GetZoomAnchorY() / (PLFLT)xsize.GetHeight();
	    ay = 1.0 - ay; // note the y is upside down, this fiX0rs this for this axis config...

        /*
         * If the zoombox first started (was anchored) outside the plot area,
         * correct it so it starts at the edge of the plot and flag it so
         * we can shift the zoombox later.  135534 RM  5/29/2011
         */
        if (ax < wcx1){
            ax = wcx1;
            if (outside_left) bad_zoom = true; // Did the zoom end outside as well?
            outside_left = true;
        }
        else if (ax > wcx2){
            ax = wcx2;
            if (outside_right) bad_zoom = true; // Did the zoom end outside as well?
            outside_right = true;
        }
        if (ay < wcy1){
            ay = wcy1;
            if (outside_bot) bad_zoom = true; // Did the zoom end outside as well?
            outside_bot = true;
        }
        else if (ay > wcy2){
            ay = wcy2;
            if (outside_top) bad_zoom = true; // Did the zoom end outside as well?
            outside_top = true;
        }

        PLFLT wx1 = 0.0, wy1 = 0.0, wx2 = 0.0, wy2 = 0.0;
	    PlotRenderer::PlotArea plotarea = PlotRenderer::PLOT_NONPLOT;
	    m_renderer.calc_world ( ax, ay, wx1, wy1, plotarea ); // where is mr. mouse
	    m_renderer.calc_world ( ww, wh, wx2, wy2, plotarea ); // where is mr. mouse
	    
        //wxLogMessage( wxT("OnMouse(): pos.x:  %d  pos.y:  %d"), pos.x, pos.y);
        //wxLogMessage( wxT("OnMouse(): real.x: %d  real.y: %d"), usable_pos.x, usable_pos.y);
        //wxLogMessage( wxT("OnMouse(): wcx1 %f  wcx2 %f  wcy1  %f  wcy2  %f"), wcx1, wcx2, wcy1, wcy2);
        //wxLogMessage( wxT("OnMouse(): ax:  %f  ay:  %f  wx1:  %f  wy1:  %f"), ax, ay, wx1, wy1);
        //wxLogMessage( wxT("OnMouse(): ww:  %f  wh:  %f  wx2:  %f  wy2:  %f"), ww, wh, wx2, wy2);

	    current_zoom.xmin = wx1 < wx2 ? wx1 : wx2;
	    current_zoom.xmax = wx1 < wx2 ? wx2 : wx1;
	    current_zoom.ymin = wy1 < wy2 ? wy1 : wy2;
	    current_zoom.ymax = wy1 < wy2 ? wy2 : wy1; 

        /*
         * Last zoombox adjustment:
         * If the zoombox went outside the plot area (either at the start or finish)
         * adjust the outer edge of the box slightly so we can see any data that's
         * against that edge.  135534 RM 5/29/2011
         */
        PLFLT scale_fact = 0.1;     // Move box 10%
        PLFLT x_fix = (current_zoom.xmax - current_zoom.xmin)*scale_fact;
        PLFLT y_fix = (current_zoom.ymax - current_zoom.ymin)*scale_fact;
        if (outside_top) {
            current_zoom.ymax += y_fix;
            //wxLogMessage( wxT("OnMouse(): off top: ymin  %f  ymax:  %f"), current_zoom.ymin, current_zoom.ymax);
        }
        if (outside_bot) {
            current_zoom.ymin -= y_fix;
            //wxLogMessage( wxT("OnMouse(): off bot: ymin  %f  ymax:  %f"), current_zoom.ymin, current_zoom.ymax);
        }
        if (outside_left) {
            current_zoom.xmin -= x_fix;
            //wxLogMessage( wxT("OnMouse(): off left: xmin  %f  xmax:  %f"), current_zoom.xmin, current_zoom.xmax);
        }
        if (outside_right) {
            current_zoom.xmax += x_fix;
            //wxLogMessage( wxT("OnMouse(): off right: xmin  %f  xmax:  %f"), current_zoom.xmin, current_zoom.xmax);
        }
        // Perform the zoom (unless the zoombox was invalid) 135534
        if (bad_zoom)
            Refresh(false); // erase the zoombox
        else {
            m_renderer.SetZoom(current_zoom); // do the zoom!

            // hnalband: SPR140377 - move cursors to the correct positions.
            ChangeCursorsPos();

            ReplaySetup(true);
        }
	  }
	UnsetOverrideCursor();  // reset cursor
      }
  else if( event.ButtonDown(wxMOUSE_BTN_MIDDLE) ) // panxy op perhaps
    { 
      flexiPanel *myentry = SeekPanel(); // returns parent flexiPanel
      // do focus to editor if not there already
      if (myentry) myentry->FocusHotEditor();
 
      middleClickPos = pos; //hnalband: SPR140377 - saves middle button last click position.
      m_xanchor = wx;
      m_yanchor = wy;

      if ( plotarea == PlotRenderer::PLOT_WINDOW ) // were in the plot area 
	 {
	   if ( basic_type == ::WAVEFORM_PLOT ) 
	     {
	       m_doom = OP_PANXY; // -- do panxy
	       SetOverrideCursor ( wxCursor(wxCURSOR_HAND)); //  set cursor
	     }
	   else if ( basic_type == ::WAVEFORM_3D)
	     {
               m_xanchor = pos.x;
               m_yanchor = pos.y;
	       m_doom = OP_3D_AL; // | OP_3D_AZ; // do both
	       SetOverrideCursor ( wxCursor(wxCURSOR_SIZING) ); //  set cursor
               PLFLT altitude=0.0, azimuth=0.0;
	       m_renderer.GetAltAz (altitude, azimuth);
               setDataTrackers ( azimuth, altitude );
	     }
	 }
      else if ( basic_type == ::WAVEFORM_PLOT ) // were gonna do an axis drag op
	{
	  if ( plotarea == PlotRenderer::PLOT_XAXIS ) //decide which axis to pan
	    {
	      m_doom = OP_PANX;
	    }
	  if ( plotarea == PlotRenderer::PLOT_YAXIS )
	    {
	      m_doom = OP_PANY;
	    }
	  SetOverrideCursor( wxCursor(wxCURSOR_HAND) ); //  set cursor
 	}
    }  
    else if ( event.ButtonUp(wxMOUSE_BTN_MIDDLE) )
      {
 	 if ( m_doom == OP_PANX || m_doom == OP_PANY || m_doom == OP_PANXY ) // pan axis 1 or 2
	  {
	    m_doom = OP_NONE;
	  }
	 else if ( m_doom == OP_3D_AL || m_doom ==OP_3D_AZ ) 
	   {
	     m_doom = OP_NONE;
             PLFLT altitude=0.0, azimuth=0.0;
             m_renderer.GetAltAz (altitude, azimuth);
             setDataTrackers ( azimuth, altitude );
	   }
	 UnsetOverrideCursor(); // reset cursor
      }
    else if ( event.ButtonDown(wxMOUSE_BTN_RIGHT) )
      {
	flexiPanel *myentry = SeekPanel(); // returns parent flexiPanel
	// do focus to editor if not there already
	if (myentry) myentry->FocusHotEditor();
 
	// bring up popup menu
	wxMenu menu;
    wxMenu *submenu = new wxMenu;
#if 0  // not concept compliant
	
	menu.Append( PLOT_POPUP2_1, "Rename..." );
	menu.Append( PLOT_POPUP2_2, "Configure...");
	menu.Append( PLOT_POPUP2_3, "Full Screen");
	menu.Append( PLOT_POPUP2_4, "Toggle Primary Editor" );
	menu.Append( PLOT_POPUP2_5, "Lock Data" );
	menu.Append( PLOT_POPUP2_6, "Clear Data" );
	menu.Append( PLOT_POPUP2_7, "Hide plot" );
 	menu.Append( PLOT_POPUP2_8, "Delete plot" );
	//-----------
 	menu.Append( PLOT_POPUP2_9, "Full Zoom" );
 	menu.Append( PLOT_POPUP2_10, "Save As jpg..." );
 	menu.Append( PLOT_POPUP2_11, "Save As png..." );
#else 
 	menu.Append( PLOT_POPUP2_1, "Zoom 100%" );  // added as per Rick 5-17-11

    // hnalband: SPR140377.
    submenu->Append( PLOT_POPUP2_12, "Add Cursor 1" );
    if (cursorOne)
    {
        submenu->Enable(PLOT_POPUP2_12, false);
    }
    submenu->Append( PLOT_POPUP2_13, "Add Cursor 2" );
    if (cursorTwo)
    {
        submenu->Enable(PLOT_POPUP2_13, false);
    }
    submenu->AppendSeparator();
    submenu->Append( PLOT_POPUP2_14, "Delete All" );
    submenu->Append( PLOT_POPUP2_15, "Delete Cursor 1" );
    submenu->Append( PLOT_POPUP2_16, "Delete Cursor 2" );
    submenu->AppendSeparator();
    submenu->AppendRadioItem( PLOT_POPUP2_17, "Snap to data" );
    submenu->AppendRadioItem( PLOT_POPUP2_18, "Place anywhere" ) ;
    if (cursorMode)
        submenu->Check(PLOT_POPUP2_18, true);
    else
        submenu->Check(PLOT_POPUP2_17, true);      

    menu.AppendSubMenu( submenu, "Cursors" );
    if (/*m_renderer.GetNumberOfActiveSites() == 0 || */basic_type != WAVEFORM_PLOT)
    {
        submenu->Enable(PLOT_POPUP2_12, false);
        submenu->Enable(PLOT_POPUP2_13, false);
        submenu->Enable(PLOT_POPUP2_14, false);
        submenu->Enable(PLOT_POPUP2_15, false);
        submenu->Enable(PLOT_POPUP2_16, false);
        submenu->Enable(PLOT_POPUP2_17, false);
        submenu->Enable(PLOT_POPUP2_18, false);
    }
    
    menu.AppendSeparator();

	menu.Append( PLOT_POPUP2_3, "Import Binary...");
    
    submenu = new wxMenu;
    submenu->Append( PLOT_POPUP2_5, "Image (PNG)..." );

// 144051 vsargsya 2013-07-03
	wxMenu *subsubmenu = new wxMenu;
	subsubmenu->Append( PLOT_POPUP2_2, "Binary..." );
	subsubmenu->Append( PLOT_POPUP2_9, "CSV..." );
	subsubmenu->Append( PLOT_POPUP2_7, "AWAV..." );
	submenu->AppendSubMenu(subsubmenu, "Plot Data" );

	subsubmenu = new wxMenu;
	subsubmenu->Append( PLOT_POPUP2_6, "Binary..." );
	subsubmenu->Append( PLOT_POPUP2_10,"CSV..." );
	subsubmenu->Append( PLOT_POPUP2_8, "AWAV..." );
	submenu->AppendSubMenu(subsubmenu, "Workspace Data" );

    menu.AppendSubMenu(submenu, "Export" );

    menu.AppendSeparator();
	menu.Append( PLOT_POPUP2_4, "Print...");

#endif
    // hnalband: SPR140377
    rightClickPos = pos;
    rightClickWx = wx;
    rightClickWy = wy;

	PopupMenu(&menu, event.GetPosition().x, event.GetPosition().y );
      }
    else if( event.Dragging() ) // does not take mouse button
      {
        // hnalband: SPR140377
        if (curSelection != SEL_NONE)
        {
            switch (curSelection)
            {
            case SEL_ONEVERTEX:
                if (cursorMode)
                    ChangeCursorsPos(pos.x - leftClickPos.x, pos.y - leftClickPos.y, wx, wy, 1);
                else
                    ChangeCursorsPos(pos.x - leftClickPos.x, pos.y - leftClickPos.y, wx, wy, 1);
                break;
            case SEL_ONEHOR:
                if (cursorMode)
                    ChangeCursorsPos(0, pos.y - leftClickPos.y, wx, wy, 1);
                else
                    ChangeCursorsPos(0, 0, cursorOneWx, wy, 1);
                break;
            case SEL_ONEVER:
                if (cursorMode)
                    ChangeCursorsPos(pos.x - leftClickPos.x, 0, wx, wy, 1);
                else
                    ChangeCursorsPos(0, 0, wx, cursorOneWy, 1);
                break;
            case SEL_TWOVERTEX:
                if (cursorMode)
                    ChangeCursorsPos(pos.x - leftClickPos.x, pos.y - leftClickPos.y, wx, wy, 2);
                else
                    ChangeCursorsPos(pos.x - leftClickPos.x, pos.y - leftClickPos.y, wx, wy, 2);
                break;
            case SEL_TWOHOR:
                if (cursorMode)
                    ChangeCursorsPos(0, pos.y - leftClickPos.y, wx, wy, 2);
                else
                    ChangeCursorsPos(0, 0, cursorTwoWx, wy, 2);
                
                break;
            case SEL_TWOVER:
                if (cursorMode)
                    ChangeCursorsPos(pos.x - leftClickPos.x, 0, wx, wy, 2);
                else
                    ChangeCursorsPos(0, 0, wx, cursorTwoWy, 2);
                break;
            }

            RefreshCursorStatuses();
            leftClickPos = pos;
            Refresh();
        }
        else
 	if (m_doom==OP_ZOOM)  // we were drag-zooming update rectangle
	  {
	    setDataTrackers ( wx,wy );

	    int xval = pos.x;
	    int yval = pos.y;
            if ( plotarea != PlotRenderer::PLOT_WINDOW )
	      {
		if (pos.x < pd_x1 ) xval = pd_x1;
		if (pos.x > pd_x2 ) xval = pd_x2;
		if (pos.y < pd_y1 ) yval = pd_y1;
		if (pos.y > pd_y2 ) yval = pd_y2;
	      }
	    SetZoomPoint ( xval, yval ); 
	  }
	else if ( m_doom == OP_PANX || m_doom == OP_PANY || m_doom == OP_PANXY )  // in axis areas, continue pan operation
	  {
            zoom_stack current_zoom = m_renderer.GetZoom();
	    if ( m_doom == OP_PANX || m_doom == OP_PANXY )
	      {
                current_zoom.xmin += m_xanchor-wx;
                current_zoom.xmax += m_xanchor-wx;

	      }
	    if ( m_doom == OP_PANY || m_doom == OP_PANXY ) 
	      {
                current_zoom.ymin += m_yanchor-wy;
                current_zoom.ymax += m_yanchor-wy;
	      }
            
        m_renderer.SetZoom(current_zoom);

        // hnalband: SPR140377
        middleClickPos = pos;
        ChangeCursorsPos();
            
            ReplaySetup(false);
	  }
	else if ( m_doom == OP_3D_AL || m_doom == OP_3D_AZ ) // 3d Altitude, Azimuth
	  {
            PLFLT altitude, azimuth;
            m_renderer.GetAltAz (altitude, azimuth);
            altitude -= (m_yanchor - pos.y) * 90 / GetSize().GetHeight();
            altitude = min (90.0, max (altitude, 0.0)); // Altitude must be between 0 and 90 degrees 
            azimuth -= (m_xanchor - pos.x) * 360 / GetSize().GetWidth();
            if (azimuth < 0)                // azimuth wraps around to remain within 0 - 360 degrees
                azimuth += 360.0;
            else if (azimuth > 360.0)
                azimuth -= 360.0;
            m_xanchor = pos.x;
            m_yanchor = pos.y;
            m_renderer.SetAltAz (altitude, azimuth);
            setDataTrackers ( azimuth, altitude );
	    ReplaySetup(false);
	  }
      } 
    else if( event.Moving() ) // does not take mouse button
      {
	if ( plotarea == PlotRenderer::PLOT_WINDOW ) // were in the plot area
	  { // fill in the initial coords for the zoom rect points
	    setDataTrackers ( wx, wy );

        UpdateMouseCoordinates(wx, wy);

        // hnalband: SPR140377 - changes cursor to hand if mouse is on one of added cursors.
        MouseOnCursor(pos);
        if (curSelection != SEL_NONE && !event.ControlDown()) 
        {
            if (!isHandCursor) 
            {
                SetHandCursor();
            }
        }
        else
        {
            if (isHandCursor)
            {
                UnsetHandCursor();
            }
        }

        // hnalband: SPR140377 - draw crosshairs if Ctrl is pressed.

        if (((flexiDesktop*)GetParent()->GetParent()->GetParent())->GetActivePlotId() != 0)
        {
            if (event.ControlDown())
            {
                if (basic_type == WAVEFORM_PLOT && (!outside_top && !outside_bot && !outside_left && !outside_right))
                {
                    ReplaySetup(false);
                    if (cursorMode)
                    {
                        DrawCrosshairs(pos, wx, wy);
                    }
                    else
                    {
                        PLFLT nearestWx = 0.0, nearestWy = 0.0;
                        wxPoint cursorPos;
                        int selectedVar = -1, selectedSite = -1;

                        if(m_renderer.FindNearestPoint(wx, wy, nearestWx, nearestWy, selectedVar, selectedSite))
                        {
                            m_renderer.CalcPos(nearestWx, nearestWy, (PLFLT)xsize.GetWidth(), (PLFLT)xsize.GetHeight(), cursorPos);
                            DrawCrosshairs(cursorPos, nearestWx, nearestWy);
                        }
                    }

                    ((flexiDesktop*)GetParent()->GetParent()->GetParent())->SetActivePlotId(GetId());
                }
            }
        }
	  }	
      }
    else 
      event.Skip(); 
}
 
void PLPlotwindow::setDataTrackers ( PLFLT xx, PLFLT yy )
{
  if ( m_te )
    {
      wxString strX, strY;

      CoordinatesToStr(strX, strY, xx, yy, precision);
      
      // 3D plot x/y trackers are currently not accurate.  Hide them till they work.  RM 2/9/2012
      if (m_renderer.GetBasicType() == WAVEFORM_3D)
      {
        strX = wxEmptyString;
        strY = wxEmptyString;
      }

      daadPanel *daad = NULL;
      wxWindow *seeker = SeekByName( "wsPanel" ); 
      if (seeker)
	daad = (daadPanel *)seeker->GetParent();  // daad name changes, get one of its children...
      
      if ( daad )
	{
	  daad->GetewView()->SetPlotTrackers ( strX, strY );
	}
    }
}

//hnalband: SPR140377 - updates mouse coordinates in CursorStatus panel.
void PLPlotwindow::UpdateMouseCoordinates(PLFLT xx, PLFLT yy)
{
    wxString text = "", strX = "", strY = "";
    daadPanel *daad = NULL;
    wxWindow *seeker = SeekByName( "wsPanel" ); 
    if (seeker)
        daad = (daadPanel *)seeker->GetParent();  // daad name changes, get one of its children...

    CoordinatesToStr(strX, strY, xx, yy, precision);
    
    if (daad && !strX.IsEmpty() && !strY.IsEmpty())
    {
        daad->GetFilmPanel()->GetCursorStatus()->SetGridCellValue(0, 0, strX);
        daad->GetFilmPanel()->GetCursorStatus()->SetGridCellValue(1, 0, strY);
    }
}

// hnalband: SPR140377 - draw crosshairs.
void PLPlotwindow::DrawCrosshairs(wxPoint mousePos, PLFLT xx, PLFLT yy, bool isCursor)
{
    wxSize xsize = GetSize();  // get size of window?
    PLFLT wcx1 = 0.0, wcx2 = 0.0, wcy1 = 0.0, wcy2 = 0.0;
    m_renderer.gvpd ( wcx1, wcx2, wcy1, wcy2 ); // get where the viewport lives

    //daadPanel *daad = NULL;
    wxWindow *seeker = SeekByName( "wsPanel" ); 
    /*if (seeker)
        daad = (daadPanel *)seeker->GetParent();*/  // daad name changes, get one of its children...

    // the plot area is returned from gvpd in percentages between 0..1
    int pd_x1 = (int)((PLFLT)xsize.GetWidth() * wcx1);
    int pd_x2 = (int)((PLFLT)xsize.GetWidth() * wcx2);
    int pd_y1 = (int)((PLFLT)xsize.GetHeight() * (1-wcy2));
    int pd_y2 = (int)((PLFLT)xsize.GetHeight() * (1-wcy1));

    wxPaintDC dc(this);
    wxPen pen(wxColour(255, 0, 0), 2, wxLONG_DASH);
    wxPen circlePen(wxColour(255, 0, 0), 2);
    wxBrush brush(wxColour(255, 0, 0));

    if ((isCursor && mousePos == cursorTwoPos) || 
        (!isCursor && cursorOne && !cursorTwo))
    {
        pen.SetColour(wxColour(75, 90, 238));
        pen.SetStyle(wxSHORT_DASH);
        circlePen.SetColour(wxColour(75, 90, 238));
        brush.SetColour(wxColour(75, 90, 238));
    }

    dc.SetPen(pen);
    dc.DrawLine(pd_x1, mousePos.y, pd_x2, mousePos.y);
    dc.DrawLine(mousePos.x, pd_y1, mousePos.x, pd_y2);

    dc.SetPen(circlePen);
    dc.SetBrush(brush);
    dc.DrawCircle(mousePos, 3);

    if (m_renderer.GetStream())
    {
        // background color
        PLINT rr=0, gg=0, bb=0;
        m_renderer.GetStream()->gcolbg ( rr, gg, bb );
        float intense = ( ((float) rr * 0.3 ) + ( (float) gg * .6 ) + ( (float) bb * .11 )); // intensity conversion
        if ( intense < 129.0 ) // if the background color is "darker"
            dc.SetTextForeground(wxColour(226, 226, 50)); // then pick yellow as the label color
    }

    wxString strX = "", strY = "", text;
    CoordinatesToStr(strX, strY, xx, yy, precision);
       
    if (!strX.IsEmpty() && !strY.IsEmpty())
    {
        text = strX + ", " + strY;
        dc.DrawText(text, mousePos.x + 4, mousePos.y - 25);
    }
}

// hnalband: SPR140377 - changes position of cursor.
void PLPlotwindow::ChangeCursorsPos(int xDelta, int yDelta, PLFLT wx, PLFLT wy, int cursorNumber)
{
    wxSize xsize = GetSize();
    wxPoint cursorPos;
    PLFLT ww = 0.0, wh = 0.0;
    PlotRenderer::PlotArea plotarea = PlotRenderer::PLOT_NONPLOT;

    //daadPanel *daad = NULL;
    wxWindow *seeker = SeekByName( "wsPanel" ); 
    /*if (seeker)
        daad = (daadPanel *)seeker->GetParent();*/
       
    if (cursorNumber == 1)
    {
        if (cursorMode)
        {
            cursorOnePos.x += xDelta;
            cursorOnePos.y += yDelta;

            if (xDelta != 0 || yDelta != 0)
            {
                ww = (PLFLT)cursorOnePos.x / (PLFLT)xsize.GetWidth();
                wh = (PLFLT)cursorOnePos.y / (PLFLT)xsize.GetHeight();
                wh = 1.0 - wh; // y is upside down

                m_renderer.calc_world ( ww, wh, cursorOneWx, cursorOneWy, plotarea);
            }
            else
            {       
                if (isInfinite(wx))
                    cursorOneWy = wy;
                else
                    cursorOneWx = wx;

                m_renderer.CalcPos(cursorOneWx, cursorOneWy, (PLFLT)xsize.GetWidth(), (PLFLT)xsize.GetHeight(), cursorPos);
                cursorOnePos = cursorPos;
            }

            cursorOneVar = -1;
            cursorOneSite = -1;
        }
        else
        {
            PLFLT nearestWx = 0.0, nearestWy = 0.0;
            if (xDelta == 0 && yDelta ==0)
            {
                if (isInfinite(wx))
                    wx = cursorOneWx;
                else
                    wy = cursorOneWy;
            }

            int selectedVar = cursorOneVar,
                selectedSite = cursorOneSite;

            if(m_renderer.FindNearestPoint(wx, wy, nearestWx, nearestWy, selectedVar, selectedSite))
            {
                m_renderer.CalcPos(nearestWx, nearestWy, (PLFLT)xsize.GetWidth(), (PLFLT)xsize.GetHeight(), cursorPos);
                cursorOnePos = cursorPos;
                cursorOneWx = nearestWx;
                cursorOneWy = nearestWy;                

                cursorOneVar = selectedVar != cursorOneVar ? selectedVar : cursorOneVar;
                cursorOneSite = selectedSite != cursorOneSite ? selectedSite : cursorOneSite;
            }
        } 
    }
    else
    {
        if(cursorNumber == 2)
        {
            if (cursorMode)
            {
                cursorTwoPos.x += xDelta;
                cursorTwoPos.y += yDelta;
            
                if (xDelta != 0 || yDelta != 0)
                {
                    ww = (PLFLT)cursorTwoPos.x / (PLFLT)xsize.GetWidth();
                    wh = (PLFLT)cursorTwoPos.y / (PLFLT)xsize.GetHeight();
                    wh = 1.0 - wh; // y is upside down
            
                    m_renderer.calc_world ( ww, wh, cursorTwoWx, cursorTwoWy, plotarea);
                }
                else
                {       
                    if (isInfinite(wx))
                        cursorTwoWy = wy;
                    else
                        cursorTwoWx = wx;
            
                    m_renderer.CalcPos(cursorTwoWx, cursorTwoWy, (PLFLT)xsize.GetWidth(), (PLFLT)xsize.GetHeight(), cursorPos);
                    cursorTwoPos = cursorPos;
                }
            
                cursorTwoVar = -1;
                cursorTwoSite = -1;
            }
            else
            {
                PLFLT nearestWx = 0.0, nearestWy = 0.0;
                if (xDelta == 0 && yDelta ==0)
                {
                    if (isInfinite(wx))
                        wx = cursorTwoWx;
                    else
                        wy = cursorTwoWy;
                }

                int selectedVar = cursorTwoVar,
                    selectedSite = cursorTwoSite;

                if(m_renderer.FindNearestPoint(wx, wy, nearestWx, nearestWy, selectedVar, selectedSite))
                {
                    m_renderer.CalcPos(nearestWx, nearestWy, (PLFLT)xsize.GetWidth(), (PLFLT)xsize.GetHeight(), cursorPos);
                    cursorTwoPos = cursorPos;
                    cursorTwoWx = nearestWx;
                    cursorTwoWy = nearestWy;                

                    cursorTwoVar = selectedVar != cursorTwoVar ? selectedVar : cursorTwoVar;
                    cursorTwoSite = selectedSite != cursorTwoSite ? selectedSite : cursorTwoSite;
                }
            }
        }
    }
}


// hnalband: SPR140377 - changes position of cursor.
void PLPlotwindow::ChangeCursorsPos()
{
    wxPoint pos;
    wxSize xsize = GetSize();

    if(cursorOne)
    {
        m_renderer.CalcPos(cursorOneWx, cursorOneWy, (PLFLT)xsize.GetWidth(), (PLFLT)xsize.GetHeight(), pos);
        cursorOnePos = pos;
    }
    if(cursorTwo)
    {
        m_renderer.CalcPos(cursorTwoWx, cursorTwoWy, (PLFLT)xsize.GetWidth(), (PLFLT)xsize.GetHeight(), pos);
        cursorTwoPos = pos;
    }
}

// hnalband: SPR140377 - draw added cursors.
void PLPlotwindow::DrawCursors()
{
    wxSize xsize = GetSize();
    PLFLT wcx1 = 0.0, wcx2 = 0.0, wcy1 = 0.0, wcy2 = 0.0;
    m_renderer.gvpd ( wcx1, wcx2, wcy1, wcy2 ); // get where the viewport lives

    // the plot area is returned from gvpd in percentages between 0..1
    int pd_x1 = (int)((PLFLT)xsize.GetWidth() * wcx1);
    int pd_x2 = (int)((PLFLT)xsize.GetWidth() * wcx2);
    int pd_y1 = (int)((PLFLT)xsize.GetHeight() * (1-wcy2));
    int pd_y2 = (int)((PLFLT)xsize.GetHeight() * (1-wcy1));

    if (cursorOne && (cursorOneSite == -1 || m_renderer.IsSiteActive(cursorOneVar, cursorOneSite)) &&
        ((cursorOnePos.x >= pd_x1 && cursorOnePos.x <= pd_x2) && (cursorOnePos.y >= pd_y1 && cursorOnePos.y <= pd_y2)))
    {
        DrawCrosshairs(cursorOnePos, cursorOneWx, cursorOneWy, true);
    }
    if (cursorTwo && (cursorTwoSite == -1 || m_renderer.IsSiteActive(cursorTwoVar, cursorTwoSite)) &&
        ((cursorTwoPos.x >= pd_x1 && cursorTwoPos.x <= pd_x2) && (cursorTwoPos.y >= pd_y1 && cursorTwoPos.y <= pd_y2)))
    {
        DrawCrosshairs(cursorTwoPos, cursorTwoWx, cursorTwoWy, true);
    }
}

// hnalband: SPR140377 - add curser with passed number at the mouse position.
void PLPlotwindow::AddCursor(wxPoint pos, int cursorNumber, PLFLT xx, PLFLT yy)
{
    wxString str, preStr;
    wxString strX, strY;
    PLFLT deltaX, deltaY;
    daadPanel *daad = NULL;
    wsPanel* seeker = (wsPanel* )SeekByName( "wsPanel" );
    if (seeker)
        daad = (daadPanel *)seeker->GetParent();  // daad name changes, get one of its children...

    wxString plotName = "", traceName = "";
    if(m_object)
        plotName = m_object->GetConfig().Title;
    if (seeker)
    {
        int selectedPage = seeker->GetNotebook()->GetSelection();
        traceName = seeker->GetNotebook()->GetPageText(selectedPage);
    }
        
    if (cursorNumber == 1)
    {
        cursorOne = true;
        cursorOnePos = pos;
        cursorOneWx = xx;
        cursorOneWy = yy;

        if (daad)
        {
            daad->GetFilmPanel()->GetCursorStatus()->SetGridCellState(0, 1);
            daad->GetFilmPanel()->GetCursorStatus()->SetGridCellState(1, 1);
            
            CoordinatesToStr(strX, strY, xx, yy, precision);

            if (m_object)
                str = strX + " " + m_object->GetAxisConfig(::X_PLOT_AXIS).Units;
            daad->GetFilmPanel()->GetCursorStatus()->SetGridCellValue(0, 1, str);

            if (m_object)
                str = strY + " " + m_object->GetAxisConfig(::Y_PLOT_AXIS).Units;
            daad->GetFilmPanel()->GetCursorStatus()->SetGridCellValue(1, 1, str);

            if (cursorTwo)
            {
                PLFLT tmpOne = xx, tmpTwo = cursorTwoWx;
                ScaleValue(tmpOne, PL_X_AXIS);
                ScaleValue(tmpTwo, PL_X_AXIS);
                deltaX = abs(tmpOne - tmpTwo);

                tmpOne = yy, tmpTwo = cursorTwoWy;
                ScaleValue(tmpOne, PL_Y_AXIS);
                ScaleValue(tmpTwo, PL_Y_AXIS);
                deltaY = abs(tmpOne - tmpTwo);

                preStr = deltaX >= 1e-3 ? wxString::Format(".%df", precision) : wxString::Format(".%dg", precision);
                str = wxString::Format("%3" + preStr, deltaX);
                if (m_object)
                    str += " " + m_object->GetAxisConfig(::X_PLOT_AXIS).Units;
                daad->GetFilmPanel()->GetCursorStatus()->SetGridCellValue(0, 3, str);

                preStr = deltaY >= 1e-3 ? wxString::Format(".%df", precision) : wxString::Format(".%dg", precision);
                str = wxString::Format("%3" + preStr, deltaY);
                if (m_object)
                    str += " " + m_object->GetAxisConfig(::Y_PLOT_AXIS).Units;
                daad->GetFilmPanel()->GetCursorStatus()->SetGridCellValue(1, 3, str);
            }

            int site = cursorOneSite != -1 ? cursorOneSite + 1 : cursorOneSite; // cursorOneSite + 1 - because cursorOneSite is index in array of sites. So the cursorOneSite + 1 is number of site.
            daad->GetFilmPanel()->GetCursorStatus()->SetTooltipInfo(cursorNumber, site, plotName, traceName); 
        }
        return;
    }
    else
    {
        if (cursorNumber == 2)
        {
            cursorTwo = true;
            cursorTwoPos = pos;
            cursorTwoWx = xx;
            cursorTwoWy = yy;
        
            if (daad)
            {
                daad->GetFilmPanel()->GetCursorStatus()->SetGridCellState(0, 2);
                daad->GetFilmPanel()->GetCursorStatus()->SetGridCellState(1, 2);

                CoordinatesToStr(strX, strY, xx, yy, precision);
        
                if (m_object)
                    str = strX + " " + m_object->GetAxisConfig(::X_PLOT_AXIS).Units;
                daad->GetFilmPanel()->GetCursorStatus()->SetGridCellValue(0, 2, str);
        
                if (m_object)
                    str = strY + " " + m_object->GetAxisConfig(::Y_PLOT_AXIS).Units;
                daad->GetFilmPanel()->GetCursorStatus()->SetGridCellValue(1, 2, str);
            
                if (cursorOne)
                {
                    PLFLT tmpOne = cursorOneWx, tmpTwo = xx;
                    ScaleValue(tmpOne, PL_X_AXIS);
                    ScaleValue(tmpTwo, PL_X_AXIS);
                    deltaX = abs(tmpOne - tmpTwo);

                    tmpOne = cursorOneWy, tmpTwo = yy;
                    ScaleValue(tmpOne, PL_Y_AXIS);
                    ScaleValue(tmpTwo, PL_Y_AXIS);
                    deltaY = abs(tmpOne - tmpTwo);

                    preStr = deltaX >= 1e-3 ? wxString::Format(".%df", precision) : wxString::Format(".%dg", precision);    
                    str = wxString::Format("%3" + preStr, deltaX);
                    if (m_object)
                        str += " " + m_object->GetAxisConfig(::X_PLOT_AXIS).Units;
                    daad->GetFilmPanel()->GetCursorStatus()->SetGridCellValue(0, 3, str);
        
                    preStr = deltaY >= 1e-3 ? wxString::Format(".%df", precision) : wxString::Format(".%dg", precision);
                    str = wxString::Format("%3" + preStr, deltaY);
                    if (m_object)
                        str += " " + m_object->GetAxisConfig(::Y_PLOT_AXIS).Units;
                    daad->GetFilmPanel()->GetCursorStatus()->SetGridCellValue(1, 3, str);
                }
        
                int site = cursorTwoSite != -1 ? cursorTwoSite + 1 : cursorTwoSite; // cursorTwoSite + 1 - because cursorTwoSite is index in array of sites. So the cursorTwoSite + 1 is number of site.
                daad->GetFilmPanel()->GetCursorStatus()->SetTooltipInfo(cursorNumber, site, plotName, traceName);
            }
        }
    }
}

// hnalband: SPR140377 - delete cursor with passed number or all cursors if number is -1.
void PLPlotwindow::DeleteCursor(int cursorNumber)
{
    daadPanel *daad = NULL;
    wxWindow *seeker = SeekByName( "wsPanel" ); 
    if (seeker)
        daad = (daadPanel *)seeker->GetParent();  // daad name changes, get one of its children...
    if (daad)
    {
        daad->GetFilmPanel()->GetCursorStatus()->SetGridCellValue(0, 3, "");        
        daad->GetFilmPanel()->GetCursorStatus()->SetGridCellValue(1, 3, "");        

        daad->GetFilmPanel()->GetCursorStatus()->SetStatusBarText("Cursors -- hold down <CTRL> and press M1 to place");
    }

    if (cursorNumber == 1)
    {
        cursorOne = false;
        cursorOnePos = wxPoint();

        if (daad)
        {
            daad->GetFilmPanel()->GetCursorStatus()->SetGridCellState(0, 1, true);
            daad->GetFilmPanel()->GetCursorStatus()->SetGridCellState(1, 1, true);

            daad->GetFilmPanel()->GetCursorStatus()->SetGridCellValue(0, 1, "");
            daad->GetFilmPanel()->GetCursorStatus()->SetGridCellValue(1, 1, "");
        }
    }
    else
    {
        if (cursorNumber == 2)
        {
            cursorTwo = false;
            cursorTwoPos = wxPoint();
            if (daad)
            {
                daad->GetFilmPanel()->GetCursorStatus()->SetGridCellState(0, 2, true);
                daad->GetFilmPanel()->GetCursorStatus()->SetGridCellState(1, 2, true);

                daad->GetFilmPanel()->GetCursorStatus()->SetGridCellValue(0, 2, "");
                daad->GetFilmPanel()->GetCursorStatus()->SetGridCellValue(1, 2, "");
            }
        }
        else
        {
            if (cursorNumber == -1)
            {
                cursorOne = false;
                cursorOnePos = wxPoint();
                cursorTwo = false;
                cursorTwoPos = wxPoint();
                if (daad)
                {
                    daad->GetFilmPanel()->GetCursorStatus()->SetGridCellState(0, 1, true);
                    daad->GetFilmPanel()->GetCursorStatus()->SetGridCellState(1, 1, true);
                    daad->GetFilmPanel()->GetCursorStatus()->SetGridCellState(0, 2, true);
                    daad->GetFilmPanel()->GetCursorStatus()->SetGridCellState(1, 2, true);

                    daad->GetFilmPanel()->GetCursorStatus()->SetGridCellValue(0, 1, "");
                    daad->GetFilmPanel()->GetCursorStatus()->SetGridCellValue(1, 1, "");
                    daad->GetFilmPanel()->GetCursorStatus()->SetGridCellValue(0, 2, "");
                    daad->GetFilmPanel()->GetCursorStatus()->SetGridCellValue(1, 2, "");
                }
            }
        }
    }
}

// hnalband: SPR140377 - activates "Snap to point" mode.
void PLPlotwindow::SnapToPoint()
{
    daadPanel *daad = NULL;
    wxWindow *seeker = SeekByName( "wsPanel" ); 

    cursorMode = false;
    if (seeker)
    {
        daad = (daadPanel *)seeker->GetParent();  // daad name changes, get one of its children... 
        if (daad)
        {
            daad->GetFilmPanel()->GetCursorStatus()->SetRadioButtonsState(cursorMode);
        }
    }
}

// hnalband: SPR140377 - activates "Place anywhere" mode.
void PLPlotwindow::PlaceAnywhere()
{
    daadPanel *daad = NULL;
    wxWindow *seeker = SeekByName( "wsPanel" ); 

    cursorMode = true;
    if (seeker)
    {
        daad = (daadPanel *)seeker->GetParent();  // daad name changes, get one of its children... 
        if (daad)
        {
            daad->GetFilmPanel()->GetCursorStatus()->SetRadioButtonsState(cursorMode);
        }
    }
}

// hnalband: SPR140377 - determines is mouse on one of cursors (on vertex or on extension lines).
void PLPlotwindow::MouseOnCursor(wxPoint mousePos)
{
    wxSize xsize = GetSize();
    PLFLT wcx1 = 0.0, wcx2 = 0.0, wcy1 = 0.0, wcy2 = 0.0;
    m_renderer.gvpd ( wcx1, wcx2, wcy1, wcy2 ); // get where the viewport lives

    // the plot area is returned from gvpd in percentages between 0..1
    int pd_x1 = (int)((PLFLT)xsize.GetWidth() * wcx1);
    int pd_x2 = (int)((PLFLT)xsize.GetWidth() * wcx2);
    int pd_y1 = (int)((PLFLT)xsize.GetHeight() * (1-wcy2));
    int pd_y2 = (int)((PLFLT)xsize.GetHeight() * (1-wcy1));

    wxRect horRect;
    wxRect verRect;

    curSelection = SEL_NONE;

    if (cursorOne)
    {
        horRect = wxRect(pd_x1, cursorOnePos.y - lineWidth, pd_x2 - pd_x1, 2 * lineWidth);
        verRect = wxRect(cursorOnePos.x - lineWidth, pd_y1, 2 * lineWidth, pd_y2 - pd_y1);
        if (horRect.Contains(mousePos) && verRect.Contains(mousePos)) 
        {
            curSelection = SEL_ONEVERTEX;
        }
        else
        {
            if (horRect.Contains(mousePos))
            {
                curSelection = SEL_ONEHOR;
            }
            if (verRect.Contains(mousePos))
            {
                curSelection = SEL_ONEVER;
            }
        }
    }
    if (curSelection == SEL_NONE && cursorTwo)
    {
        horRect = wxRect(pd_x1, cursorTwoPos.y - lineWidth, pd_x2 - pd_x1, 2 * lineWidth);
        verRect = wxRect(cursorTwoPos.x - lineWidth, pd_y1, 2 * lineWidth, pd_y2 - pd_y1);

        if (horRect.Contains(mousePos) && verRect.Contains(mousePos)) 
        {
            curSelection = SEL_TWOVERTEX;
        }
        else
        {
            if (horRect.Contains(mousePos))
            {
                curSelection = SEL_TWOHOR;
            }
            if (verRect.Contains(mousePos))
            {
                curSelection = SEL_TWOVER;
            }
        }
    }
}

// hnalband: SPR140377 - changes data in CursorStatusPanel.
void PLPlotwindow::RefreshCursorStatuses()
{
    wxString str, preStr;;
    wxString strX, strY;
    PLFLT deltaX, deltaY;
    daadPanel *daad = NULL;
    wsPanel* seeker = (wsPanel* )SeekByName( "wsPanel" );
    if (seeker)
    {
        daad = (daadPanel *)seeker->GetParent();  // daad name changes, get one of its children...
        if (daad)
        {
            wxString plotName = "", traceName = "";
            if(m_object)
                plotName = m_object->GetConfig().Title;

            int selectedPage = seeker->GetNotebook()->GetSelection();
            traceName = seeker->GetNotebook()->GetPageText(selectedPage);

            int site = cursorOneSite != -1 ? cursorOneSite + 1 : cursorOneSite; // cursorOneSite + 1 - because cursorOneSite is index in array of sites. So the cursorOneSite + 1 is number of site.
            daad->GetFilmPanel()->GetCursorStatus()->SetTooltipInfo(1, site, plotName, traceName); 

            site = cursorTwoSite != -1 ? cursorTwoSite + 1 : cursorTwoSite; // cursorTwoSite + 1 - because cursorTwoSite is index in array of sites. So the cursorTwoSite + 1 is number of site.
            daad->GetFilmPanel()->GetCursorStatus()->SetTooltipInfo(2, site, plotName, traceName);            
           
            daad->GetFilmPanel()->GetCursorStatus()->SetActiveWindowId(GetId());

            daad->GetFilmPanel()->GetCursorStatus()->SetRadioButtonsState(cursorMode);
            daad->GetFilmPanel()->GetCursorStatus()->SetStatusBarText("Cursors -- hold down <CTRL> and press M1 to place");

            if (m_object)
            {
                DAPlotConfig config = m_object->GetConfig();
                daad->GetFilmPanel()->GetCursorStatus()->SetActivePlotName(config.Title);
            }

            daad->GetFilmPanel()->GetCursorStatus()->GetStatusGrid()->ClearGrid();
            if (cursorOne)
            {
                CoordinatesToStr(strX, strY, cursorOneWx, cursorOneWy, precision);

                if (m_object)
                    str = strX + " " + m_object->GetAxisConfig(::X_PLOT_AXIS).Units;
                daad->GetFilmPanel()->GetCursorStatus()->SetGridCellValue(0, 1, str);

                if (m_object)
                    str = strY + " " + m_object->GetAxisConfig(::Y_PLOT_AXIS).Units;
                daad->GetFilmPanel()->GetCursorStatus()->SetGridCellValue(1, 1, str);
            }
            if (cursorTwo)
            {
                CoordinatesToStr(strX, strY, cursorTwoWx, cursorTwoWy, precision);

                if (m_object)
                    str = strX + " " + m_object->GetAxisConfig(::X_PLOT_AXIS).Units;
                daad->GetFilmPanel()->GetCursorStatus()->SetGridCellValue(0, 2, str);

                if (m_object)
                    str = strY + " " + m_object->GetAxisConfig(::Y_PLOT_AXIS).Units;
                daad->GetFilmPanel()->GetCursorStatus()->SetGridCellValue(1, 2, str);
            }

            if (cursorOne && cursorTwo)
            {
                PLFLT tmpOne = cursorOneWx, tmpTwo = cursorTwoWx;
                ScaleValue(tmpOne, PL_X_AXIS);
                ScaleValue(tmpTwo, PL_X_AXIS);
                deltaX = abs(tmpOne - tmpTwo);

                tmpOne = cursorOneWy, tmpTwo = cursorTwoWy;
                ScaleValue(tmpOne, PL_Y_AXIS);
                ScaleValue(tmpTwo, PL_Y_AXIS);
                deltaY = abs(tmpOne - tmpTwo);

                preStr = deltaX >= 1e-3 ? wxString::Format(".%df", precision) : wxString::Format(".%dg", precision);
                str = wxString::Format("%3" + preStr, deltaX);
                if (m_object)
                    str += " " + m_object->GetAxisConfig(::X_PLOT_AXIS).Units;
                daad->GetFilmPanel()->GetCursorStatus()->SetGridCellValue(0, 3, str);

                preStr = deltaY >= 1e-3 ? wxString::Format(".%df", precision) : wxString::Format(".%dg", precision);
                str = wxString::Format("%3" + preStr, deltaY);
                if (m_object)
                    str += " " + m_object->GetAxisConfig(::Y_PLOT_AXIS).Units;
                daad->GetFilmPanel()->GetCursorStatus()->SetGridCellValue(1, 3, str);
            }
        }
    }
}

// hnalband: SPR140377 - changes precisions in CursorStatusPanel values.
void PLPlotwindow::SetPrecision(int newPrecision)
{
    precision = newPrecision;
}

// hnalband: SPR140377 - converts coordinates to strings.
void PLPlotwindow::CoordinatesToStr(wxString& strX, wxString& strY, PLFLT xx, PLFLT yy, int precision)
{
    if (!isInfinite(xx) && !isInfinite(yy))
    {        
        ScaleValue(xx, PL_X_AXIS);
        ScaleValue(yy, PL_Y_AXIS);

        // Format text display (correct for small numbers if needed)
        if (xx >= 1e-3)
            strX = wxString::Format("%3." + wxString::Format("%d",precision) + "f", xx);
        else
            strX = wxString::Format("%3." + wxString::Format("%d",precision) + "g", xx);

        if (yy >= 1e-3)
            strY = wxString::Format("%3." + wxString::Format("%d",precision) + "f", yy );
        else
            strY = wxString::Format("%3." + wxString::Format("%d",precision) + "g", yy);
    }
}

// hnalband: SPR140377 - Returns cursor value and unit in accordance with passed index.
wxString PLPlotwindow::GetCursorValue(int index)
{
    wxString preStr, str;
    PLFLT value;

    switch (index)
    {
    case 1:
        value = cursorOneWx;
        break;
    case 2:
        value = cursorOneWy;
        break;
    case 3:
        value = cursorTwoWx;
        break;
    case 4:
        value = cursorTwoWy;
        break;
    default:
        value = cursorOneWx;
        break;
    }

    preStr = value >= 1e-3 ? wxString::Format(".%df", precision) : wxString::Format(".%dg", precision);
    str = wxString::Format("%3" + preStr, value);
    if (m_object)
    {
        if (index % 2 == 0)
            str += " " + m_object->GetAxisConfig(::Y_PLOT_AXIS).Units;
        else
            str += " " + m_object->GetAxisConfig(::X_PLOT_AXIS).Units;
    }

    return str;
}

// hnalband: SPR140377 - Returns cursor unit in accordance with passed index.
wxString PLPlotwindow::GetCursorUnit(int index)
{
    if (m_object)
    {
        switch (index)
        {
        case 1:
        case 3:
            return m_object->GetAxisConfig(::X_PLOT_AXIS).Units;
            break;
        case 2:
        case 4:
            return m_object->GetAxisConfig(::Y_PLOT_AXIS).Units;
            break;
        }
    }

    return "";
}

// hnalband: SPR140377 - compute actual value.
void PLPlotwindow::ScaleValue(PLFLT& value, PLINT axis)
{
    map<char, int> unitPrefixMap = map_list_of('T',12)('G',9)('M',6)('k',3)('K',3)('m',-3)('u',-6)('n',-9)('p',-12)('f',-15);
    map<PLINT, PLOT_AXIS> axisMap = map_list_of (PL_X_AXIS, X_PLOT_AXIS)(PL_Y_AXIS,Y_PLOT_AXIS);
    
    DAPlotAxisConfig axis_config = m_object ? m_object->GetAxisConfig(axisMap[axis]) : DAPlotAxisConfig();
    char possiblePrefix = (axis_config.Units.empty()) ? (char)-1 : axis_config.Units[0];
    int unit_exponent = (unitPrefixMap.count(possiblePrefix) != 0) ? unitPrefixMap[possiblePrefix] : 0;
    if (m_renderer.IsLogAxis(axisMap[axis]))
        value = exp10(value);
       
    value *= axis_config.Multiplier / exp10(unit_exponent);
    value += axis_config.Offset;
}

// hnalband: SPR140377
void PLPlotwindow::UnscaleValue(PLFLT& value, PLINT axis)
{
    map<char, int> unitPrefixMap = map_list_of('T',12)('G',9)('M',6)('k',3)('K',3)('m',-3)('u',-6)('n',-9)('p',-12)('f',-15);
    map<PLINT, PLOT_AXIS> axisMap = map_list_of (PL_X_AXIS, X_PLOT_AXIS)(PL_Y_AXIS,Y_PLOT_AXIS);
    
    DAPlotAxisConfig axis_config = m_object ? m_object->GetAxisConfig(axisMap[axis]) : DAPlotAxisConfig();
    char possiblePrefix = (axis_config.Units.empty()) ? (char)-1 : axis_config.Units[0];
    int unit_exponent = (unitPrefixMap.count(possiblePrefix) != 0) ? unitPrefixMap[possiblePrefix] : 0;
    value *= exp10(unit_exponent) / axis_config.Multiplier;

    if (m_renderer.IsLogAxis(axisMap[axis]))
        value = myLog10(value);
}

void PLPlotwindow::ZoomNone()
{ 
  m_renderer.Init();
  ReplaySetup(true);

  // hnalband: SPR140377 - move cursors to there origin positions.
  ChangeCursorsPos();
}

/*
 * Mouse wheel Zoom IN
 * Aim zoom toward mouse position, keeping the mouse location at the 
 * same x/y/z percentage of the window while zooming.  This appears to
 * freeze the spot under the mouse as we track in.  135534
 * (Haven't tried this with 3D yet)  RM 06/07/2011
 */
void PLPlotwindow::ZoomIn(PLFLT mouse_x, PLFLT mouse_y, PLFLT mouse_z) 
{
  PLFLT zoom_fact = 1.2;     // Zoom in 20%
  PLFLT xw, yw, zw, xhw, yhw, zhw, xz, yz, zz;

  // How much to slide the zoom toward the mouse
  PLFLT slide_fact = 1.0 - (1.0 / zoom_fact);

  // zoom factor
  zoom_stack current_zoom = m_renderer.GetZoom();

  //wxLogMessage( wxT("ZoomIn() start x_min: %f  x_max: %f  y_min: %f  y_max: %f"), current_zoom.xmin, current_zoom.xmax, current_zoom.ymin, current_zoom.ymax);

  // Calculate current widths
  xw = current_zoom.xmax - current_zoom.xmin;
  yw = current_zoom.ymax - current_zoom.ymin;
  zw = current_zoom.zmax - current_zoom.zmin;

  // Calculate mid-points (half-widths)
  xhw = xw/2.0 + current_zoom.xmin;
  yhw = yw/2.0 + current_zoom.ymin;
  zhw = zw/2.0 + current_zoom.zmin;

  // Calculate widths after zoom
  xz = xw / zoom_fact;
  yz = yw / zoom_fact;
  zz = zw / zoom_fact;

  // To zoom purely to the center
  current_zoom.xmin += (xw - xz)/2.0;
  current_zoom.ymin += (yw - yz)/2.0;
  current_zoom.zmin += (zw - zz)/2.0;
  current_zoom.xmax -= (xw - xz)/2.0;
  current_zoom.ymax -= (yw - yz)/2.0;
  current_zoom.zmax -= (zw - zz)/2.0;

  //wxLogMessage( wxT("ZoomIn() zoom ctr x_min: %f  x_max: %f  y_min: %f  y_max: %f"), current_zoom.xmin, current_zoom.xmax, current_zoom.ymin, current_zoom.ymax);

  // If the mouse coords were passed in, use them to aim the zoom
  // and always do the z axis, it wont be visible in the 2d plots
  if ((mouse_x != -1) && (mouse_y != -1)) {

    // Get distance of mouse from center
    PLFLT mx = (mouse_x - xhw) * slide_fact;
    PLFLT my = (mouse_y - yhw) * slide_fact;
    PLFLT mz = (mouse_z - zhw) * slide_fact;

    //wxLogMessage( wxT("mouse_x: %f  mouse_y: %f"), mouse_x, mouse_y);
    //wxLogMessage( wxT("mx: %f  my: %f"), mx, my);

    // Correct zoom for mouse position
    current_zoom.xmin += mx;
    current_zoom.xmax += mx;
    current_zoom.ymin += my;
    current_zoom.ymax += my;
    current_zoom.zmin += mz;
    current_zoom.zmax += mz;

    //wxLogMessage( wxT("x_min: %f  x_max: %f  y_min: %f  y_max: %f"), current_zoom.xmin, current_zoom.xmax, current_zoom.ymin, current_zoom.ymax);
  }

  m_renderer.SetZoom(current_zoom);
  ReplaySetup(true);

  // hnalband: SPR140377 - move cursors to the correct positions.
  ChangeCursorsPos();
}


/*
 * Mouse wheel Zoom OUT
 * Zoom out while centered on the mouse position.  This appears to
 * keep the spot under the mouse fixed as we track out.  135534
 * (Haven't tried this with 3D yet)  RM 06/07/2011
 */
void PLPlotwindow::ZoomOut(PLFLT mouse_x, PLFLT mouse_y, PLFLT mouse_z) 
{
    PLFLT zoom_fact = 1.2;     // Zoom out 20%
    PLFLT xw, yw, zw, xhw, yhw, zhw, xz, yz, zz;

    // How much to slide the zoom toward the mouse
    PLFLT slide_fact = 1.0 - zoom_fact;

    // zoom factor
    zoom_stack current_zoom = m_renderer.GetZoom();

    //wxLogMessage( wxT("ZoomOut() start x_min: %f  x_max: %f  y_min: %f  y_max: %f"), current_zoom.xmin, current_zoom.xmax, current_zoom.ymin, current_zoom.ymax);

    // Calculate current widths
    xw = current_zoom.xmax - current_zoom.xmin;
    yw = current_zoom.ymax - current_zoom.ymin;
    zw = current_zoom.zmax - current_zoom.zmin;

    // Calculate mid-points (half-widths)
    xhw = xw/2.0 + current_zoom.xmin;
    yhw = yw/2.0 + current_zoom.ymin;
    zhw = zw/2.0 + current_zoom.zmin;

    // Calculate widths after zoom
    xz = xw * zoom_fact;
    yz = yw * zoom_fact;
    zz = zw * zoom_fact;

    // To zoom purely to the center
    current_zoom.xmin += (xw - xz)/2.0;
    current_zoom.ymin += (yw - yz)/2.0;
    current_zoom.zmin += (zw - zz)/2.0;
    current_zoom.xmax -= (xw - xz)/2.0;
    current_zoom.ymax -= (yw - yz)/2.0;
    current_zoom.zmax -= (zw - zz)/2.0;

    //wxLogMessage( wxT("ZoomOut() zoom ctr x_min: %f  x_max: %f  y_min: %f  y_max: %f"), current_zoom.xmin, current_zoom.xmax, current_zoom.ymin, current_zoom.ymax);

    // If the mouse coords were passed in, use them to aim the zoom
    // and always do the z axis, it wont be visible in the 2d plots
    if ((mouse_x != -1) && (mouse_y != -1)) {

      // Get distance of mouse from center
      PLFLT mx = (mouse_x - xhw) * slide_fact;
      PLFLT my = (mouse_y - yhw) * slide_fact;
      PLFLT mz = (mouse_z - zhw) * slide_fact;

      //wxLogMessage( wxT("mouse_x: %f  mouse_y: %f"), mouse_x, mouse_y);
      //wxLogMessage( wxT("mx: %f  my: %f"), mx, my);

      // Correct zoom for mouse position
      current_zoom.xmin += mx;
      current_zoom.xmax += mx;
      current_zoom.ymin += my;
      current_zoom.ymax += my;
      current_zoom.zmin += mz;
      current_zoom.zmax += mz;

      //wxLogMessage( wxT("x_min: %f  x_max: %f  y_min: %f  y_max: %f"), current_zoom.xmin, current_zoom.xmax, current_zoom.ymin, current_zoom.ymax);
    }

    m_renderer.SetZoom(current_zoom);
    ReplaySetup(true);

    // hnalband: SPR140377 - move cursors to the correct positions.
    ChangeCursorsPos();
}

 
void PLPlotwindow::Pan ( int direction ) 
{
  // Get the plot type
  PLOT_BASIC_TYPE basic_type = m_renderer.GetBasicType();
  
  // pan view
  zoom_stack current_zoom = m_renderer.GetZoom();
  PLFLT xp = (current_zoom.xmax - current_zoom.xmin) * 0.125;
  PLFLT yp = (current_zoom.ymax - current_zoom.ymin) * 0.125;
  PLFLT xl = (current_zoom.xmax - current_zoom.xmin) * 0.90;
  PLFLT yl = (current_zoom.ymax - current_zoom.ymin) * 0.90;
   
  // For 3D plots, arrow keys will adjust the altitude and azimuth
  PLFLT altitude, azimuth;
  m_renderer.GetAltAz (altitude, azimuth);
  PLFLT sm_altaz = 5.0;     // Adjustments in degrees
  PLFLT lg_altaz = 15.0;

  switch ( direction ) 
    {
    case 0: // down 
      if (basic_type == ::WAVEFORM_3D)
        altitude -= sm_altaz;
      else
      {
        current_zoom.ymin -= yp;
        current_zoom.ymax -= yp;
        current_zoom.zmax -= yp;
      }
      break;
    case 1: // up 
      if (basic_type == ::WAVEFORM_3D)
        altitude += sm_altaz;
      else
      {
        current_zoom.ymin += yp;
        current_zoom.ymax += yp;
        current_zoom.zmax += yp;
      }
      break;
    case 2: // left
      if (basic_type == ::WAVEFORM_3D)
        azimuth += sm_altaz;
      else
      {
        current_zoom.xmin -= xp;
        current_zoom.xmax -= xp;
        current_zoom.zmax -= xp;
      }
      break;
    case 3: // right 
      if (basic_type == ::WAVEFORM_3D)
        azimuth -= sm_altaz;
      else
      {
        current_zoom.xmin += xp;
        current_zoom.xmax += xp;
        current_zoom.zmax += xp;
      }
      break;
    case 10: // down lots
      if (basic_type == ::WAVEFORM_3D)
        altitude -= lg_altaz;
      else
      {
        current_zoom.ymin -= yl;
        current_zoom.ymax -= yl;
        current_zoom.zmax -= yl;
      }
      break;
    case 11: // up lots 
      if (basic_type == ::WAVEFORM_3D)
        altitude += lg_altaz;
      else
      {
        current_zoom.ymin += yl;
        current_zoom.ymax += yl;
        current_zoom.zmax += yl;
      }
      break;
    case 12: // left lots
      if (basic_type == ::WAVEFORM_3D)
        azimuth += lg_altaz;
      else
      {
        current_zoom.xmin -= xl;
        current_zoom.xmax -= xl;
        current_zoom.zmax -= xl;
      }
      break;
    case 13: // right  lots
      if (basic_type == ::WAVEFORM_3D)
        azimuth -= lg_altaz;
      else
      {
        current_zoom.xmin += xl;
        current_zoom.xmax += xl;
        current_zoom.zmax += xl;
      }
      break;
    }

  // If plot was 3D, apply and, if necessary, limit the adjustments
  if (basic_type == ::WAVEFORM_3D)
  {
    altitude = min (90.0, max (altitude, 0.0)); // Altitude must be between 0 and 90 degrees 
    if (azimuth < 0)                // azimuth wraps around to remain within 0 - 360 degrees
      azimuth += 360.0;
    else if (azimuth > 360.0)
      azimuth -= 360.0;
    m_renderer.SetAltAz ( altitude, azimuth );
    setDataTrackers     ( azimuth, altitude );
  }

  m_renderer.SetZoom(current_zoom);
  
  // hnalband: SPR140377 - move cursors to the correct positions.
  ChangeCursorsPos();

  ReplaySetup(true);
}


// fyi cadence plotter colors 
// 0=Brown, 1=red, 2=green, 3=black, 4=blue, 5=orange, 6=yellow, 7=pink, 
// 8=violet, 9=gold, 10=coral, 11=navy, 12=plum, 13=tan, 14=thistle, 15=cyan
// sets the initial palette of colors, these are the plcolors.
void PlotRenderer::SetColors ()
{
    if (!m_pls)
        return;

    m_pls->adv(0); // advance the sub page
    m_pls->scolbg ( 255, 255, 255 );  // start with white
    // enhance colormap so we can have black
    PLINT rr[DEFINED_COLORS+ADD_COLORS], 
    gg[DEFINED_COLORS+ADD_COLORS], 
    bb[DEFINED_COLORS+ADD_COLORS];

    // Load default cmap0 colors into our custom set 
    int ii = 0;
    for ( ii = 0; ii < DEFINED_COLORS; ii++ )
        m_pls->gcol0( (PLINT) ii, rr[ii], gg[ii], bb[ii] );

    // encode new colors by hand!
    rr[ADD_BLACK] = 0;        gg[ADD_BLACK] = 0;         bb[ADD_BLACK] = 0;
    rr[ADD_WHITE] = 255;      gg[ADD_WHITE] = 255;       bb[ADD_WHITE] = 255;
    rr[ADD_RED] = 244;        gg[ADD_RED] = 22;          bb[ADD_RED] = 22;
    rr[ADD_NAVY] = 0;         gg[ADD_NAVY] = 0;          bb[ADD_NAVY] = 128;
    rr[ADD_LEMON] = 255;      gg[ADD_LEMON] = 255;       bb[ADD_LEMON] = 0;
    rr[ADD_OLIVE] = 128;      gg[ADD_OLIVE] = 128;       bb[ADD_OLIVE] = 0;
    rr[ADD_LIME] = 0;         gg[ADD_LIME] = 255;        bb[ADD_LIME] = 0;
    rr[ADD_MAROON] = 128;     gg[ADD_MAROON] = 0;        bb[ADD_MAROON] = 0;
    rr[ADD_DEEPPINK] = 255;   gg[ADD_DEEPPINK] = 20;     bb[ADD_DEEPPINK] = 147;
    rr[ADD_ORANGE] = 255;     gg[ADD_ORANGE] = 165;      bb[ADD_ORANGE] = 0;
    rr[ADD_KHAKI] = 240;      gg[ADD_KHAKI] = 230;       bb[ADD_KHAKI] = 140;
    rr[ADD_THISTLE] = 216;    gg[ADD_THISTLE] = 191;     bb[ADD_THISTLE] = 216;
    rr[ADD_SPRINGGREEN] = 0;  gg[ADD_SPRINGGREEN] = 255; bb[ADD_SPRINGGREEN] = 127;
    rr[ADD_POWDERBLUE] = 176; gg[ADD_POWDERBLUE] = 224;  bb[ADD_POWDERBLUE] = 230;
    rr[ADD_WHEAT] = 245;      gg[ADD_WHEAT] = 222;       bb[ADD_WHEAT] = 179;
    rr[ADD_GOLDENROD] = 218;  gg[ADD_GOLDENROD] = 165;   bb[ADD_GOLDENROD] = 32;
    rr[ADD_BUTTERY] = 32;     gg[ADD_BUTTERY] = 165;     bb[ADD_BUTTERY] = 218; 
    rr[ADD_DARKGRAY] = 100;   gg[ADD_DARKGRAY] = 100;    bb[ADD_DARKGRAY] = 100;
    m_pls->scmap0( rr, gg, bb, DEFINED_COLORS+ADD_COLORS ); // stuff them in the colormap

}

class ReenterPlotException : public std::exception
{
public:
    const char* what() const throw() { return "Attempt to reenter render function."; };
};

class DoNotReenter
{
public:
    static bool m_reentry_flag;
    DoNotReenter() 
    {
        if (m_reentry_flag == true)
            throw ReenterPlotException();
        else 
            m_reentry_flag = true;
    }
    //
    // don't worry, destructor doesn't get called if the constructor throws an exception
    ~DoNotReenter()    { m_reentry_flag = false; }
};
bool DoNotReenter::m_reentry_flag = false;


//
//
void PLPlotwindow::ReplaySetup(bool AbortOnRecursion) 
{
    if (m_object)
    {
        SetBusyCursor();
        bool objectChanged = (m_object->GetDisplayTransaction() != m_objtrans);
        if (m_renderer.RenderPlot(this, objectChanged, AbortOnRecursion))
            m_objtrans = m_object->GetDisplayTransaction();
    }
}  
 
void PLPlotwindow::refreshView()
{
    m_renderer.CheckForSitesChange();
}

void PLPlotwindow::OnCommand ( wxCommandEvent &event ) 
{
  IdeApplication *app = (IdeApplication *)wxTheApp;
  daadPanel *daad = NULL;
  flexiPanel *myentry = SeekPanel();
  flexiDesktop *fdt = ( flexiDesktop *)SeekByName("flexiDesktop"); 
  wxWindow *seeker = SeekByName("wsPanel" );
  if ( seeker  ) // found it daad child
    daad = (daadPanel *)seeker->GetParent();  // daad name changes, get one of its children...
  
  //~ IdePlotDocument *doc = (IdePlotDocument *) daad->GetewView()->GetDocument();
  int slot = (fdt) ? fdt->GetSlotFromPanel (myentry) : -1;
  workspace_proxy_object *ws = (fdt) ? fdt->GetWorkspace() : NULL;
  int ws_handle = (ws) ? ws->GetHandle() : -1;

  switch (event.GetId())
    {

    case PLOT_POPUP2_1 : // "Full Zoom" 
      {
	ZoomNone();
      }
      break;
    case PLOT_POPUP2_2 : // save to file, i.e. export
        event.Skip(true); // this will get propagated to flexiPanel::OnCommand
      break;
    case PLOT_POPUP2_3 : // load from file, i.e. import
        event.Skip(true); // this will get propagated to flexiPanel::OnCommand
      break;
    case PLOT_POPUP2_4 : // print
      {
	wxCommandEvent event( wxEVT_COMMAND_MENU_SELECTED, wxID_PRINT );
	event.SetEventObject( this );
	GetEventHandler()->AddPendingEvent( event ); // Send it
      }
      break;
    case PLOT_POPUP2_5 : // Save image
      SavePlotImage();
      break;
    case PLOT_POPUP2_6 : // Save workspace data
// 144051 vsargsya 2013-05-17
    case PLOT_POPUP2_7 : // Save plot data to awav
    case PLOT_POPUP2_8 : // Save workspace data to awav
// 144051 vsargsya 2013-07-03
    case PLOT_POPUP2_9 : // Save plot data to awav
    case PLOT_POPUP2_10 : // Save workspace data to awav
      event.Skip(true);  // this will get propagated to flexiPanel::OnCommand
      break;
// hnalband: SPR140377
    case PLOT_POPUP2_12 : // Add cursor 1
    {
        stgcore::CommUtils::CrashHandler::getInstance()->addAction("Add plot cursor #1");
        
        if (!cursorOne)
        {
            int cursorNumber = 1;
            if (cursorMode)
            {
                AddCursor(rightClickPos, cursorNumber, rightClickWx, rightClickWy);
            }
            else
            {
                PLFLT nearestWx = 0.0, nearestWy = 0.0;
                wxSize xsize = GetSize();
                wxPoint cursorPos;
                int selectedVar = -1, selectedSite = -1;

                if(m_renderer.FindNearestPoint(rightClickWx, rightClickWy, nearestWx, nearestWy, selectedVar, selectedSite))
                {
                    cursorOneVar = selectedVar;
                    cursorOneSite = selectedSite;

                    m_renderer.CalcPos(nearestWx, nearestWy, (PLFLT)xsize.GetWidth(), (PLFLT)xsize.GetHeight(), cursorPos);
                    AddCursor(cursorPos, cursorNumber, nearestWx, nearestWy);
                }
                else
                {
                    if (daad)
                    {
                        daad->GetFilmPanel()->GetCursorStatus()->SetStatusBarText("No waveform in viewable area for cursor to snap-to-point");
                    }
                }
            }
        }
        else
        {
            if (cursorTwo) 
            {
                if (daad)
                {
                    daad->GetFilmPanel()->GetCursorStatus()->SetStatusBarText("Can only have two cursors at a time");
                }
            }
        }
        break;
    }
    case PLOT_POPUP2_13 :  // Add cursor 2
    {
        stgcore::CommUtils::CrashHandler::getInstance()->addAction("Add plot cursor #2");
        
        if (!cursorTwo) 
        {
            int cursorNumber = 2;
            if (cursorMode)
            {
                AddCursor(rightClickPos, cursorNumber, rightClickWx, rightClickWy);
            }
            else
            {
                PLFLT nearestWx = 0.0, nearestWy = 0.0;
                wxSize xsize = GetSize();
                wxPoint cursorPos;
                int selectedVar = -1, selectedSite = -1;

                if(m_renderer.FindNearestPoint(rightClickWx, rightClickWy, nearestWx, nearestWy, selectedVar, selectedSite))
                {
                    cursorTwoVar = selectedVar;
                    cursorTwoSite = selectedSite;

                    m_renderer.CalcPos(nearestWx, nearestWy, (PLFLT)xsize.GetWidth(), (PLFLT)xsize.GetHeight(), cursorPos);
                    AddCursor(cursorPos, cursorNumber, nearestWx, nearestWy);
                }
                else
                {
                    if (daad)
                    {
                        daad->GetFilmPanel()->GetCursorStatus()->SetStatusBarText("No waveform in viewable area for cursor to snap-to-point");
                    }
                }
            }
        }
        else
        {
            if (cursorOne) 
            {
                if (daad)
                {
                    daad->GetFilmPanel()->GetCursorStatus()->SetStatusBarText("Can only have two cursors at a time");
                }
            }
        }
        break;
    }
    case PLOT_POPUP2_14 :  // Delete cursors
       stgcore::CommUtils::CrashHandler::getInstance()->addAction("Deleting all plot cursors");
       if(cursorOne || cursorTwo)
            DeleteCursor();
        break;
    case PLOT_POPUP2_15 :
        stgcore::CommUtils::CrashHandler::getInstance()->addAction("Deleting cursor #1");
        if(cursorOne)
            DeleteCursor(1);
        break;
    case PLOT_POPUP2_16 :
        stgcore::CommUtils::CrashHandler::getInstance()->addAction("Deleting cursor #2");
        if (cursorTwo)
            DeleteCursor(2);
        break;
    case PLOT_POPUP2_17 :
        stgcore::CommUtils::CrashHandler::getInstance()->addAction("Set cursor snap to point");
        SnapToPoint();
        break;
    case PLOT_POPUP2_18 :
        stgcore::CommUtils::CrashHandler::getInstance()->addAction("Set cursor place anywhere");
        PlaceAnywhere();
      break;
    }
}

void PLPlotwindow::OnRenderComplete ( wxCommandEvent &event ) 
{
    if (event.GetId() == IDE_PLOT_RENDER_COMPLETE)
    {
        if (BufferBitmap)
            delete BufferBitmap;
        //
        // this voodoo avoids the reference-counting wxBitmap copy which doesn't seem to work here

        // Use the PLPlotwindow pane size to calculate the exact bitmap size  RM 07/02/2012
        BufferBitmap = new wxBitmap (MemPlotDCBitmap->GetSubBitmap(wxRect(0, 0, this->GetClientSize().GetWidth(), this->GetClientSize().GetHeight())));

        renderProgress = -1;
        Refresh(false); // trigger OnPaint() callback
        Update();
        UnsetBusyCursor();
    }
    // update the onscreen progress indicator
    else if (event.GetId() == IDE_PLOT_RENDER_PROGRESS)
    {
        renderProgress = event.GetInt();
        Refresh(false); // trigger OnPaint() callback
        Update();
    }
}

//
// 
void PLPlotwindow::OnIdle ( wxIdleEvent &event )
{
    if (!m_object)
      {
	if (m_renderer.IsRenderInProgress() )
	  m_renderer.AbortPlotRender();
        return;
      }
    //
    // If needs redraw is set, start the render, aborting any render in
    // progress if necessary. Or if there is no render going, but the 
    // transaction counts don't match, start a render
    if ( m_renderer.NeedsRedraw() || 
        (m_objtrans != m_object->GetDisplayTransaction()))
    {
        ReplaySetup(true);
        event.RequestMore(); 

        // hnalband: SPR140377 - draw added cursors after window is resized.
        Refresh();
        if (sizeChanged)
        {
            ChangeCursorsPos();
            DrawCursors();   
            sizeChanged = false;
        }
    }
}

//
// the wxPLplotwindow onsize event will invoke replot to redraw the window
// this can take a really long time with large data sets, so we don't really
// want that to happen. If OnSize is going to clear resize the buffer, clear it
// first and flag that it needs to be redrawn.
void PLPlotwindow::OnSize ( wxSizeEvent &event )
{
    int width, height;
    GetClientSize( &width, &height );
    //
    // before the window is displayed on screen, we get bogus onsize events
    // with height and width == 20. This is a pretty kludgy way to filter those
    // out, though. It would be nice to find a better way to detect the bogus
    // OnSize events or prevent them entirely.
    if (width == 20 && height == 20)
        return;
    // the original OnSize code...
  // Check if we window was resized
  if ( ( m_width != width ) || ( m_height != height ) )
    {
      if ( ( width > bitmapWidth ) || ( height > bitmapHeight ) )
        {
	  bitmapWidth  = bitmapWidth > width ? bitmapWidth : width;
	  bitmapHeight = bitmapHeight > height ? bitmapHeight : height;
	  
	  MemPlotDC->SelectObject( wxNullBitmap );
	  if ( MemPlotDCBitmap )
	    delete MemPlotDCBitmap;
	  MemPlotDCBitmap = new wxBitmap( bitmapWidth, bitmapHeight, -1 );
	  MemPlotDC->SelectObject( *MemPlotDCBitmap );
        }
      
      m_stream->SetSize( width, height );
      m_renderer.SetSize (width, height);
      m_width  = width;
      m_height = height;
      SetBusyCursor();
      m_renderer.FlagNeedsRedraw();
      sizeChanged = true; // hnalband: SPR140377      
    }
  else
    {
      m_stream->Update();
      Refresh( false );
    }
}

// hnalband: SPR140377 - event handler for EVT_SET_FOCUS.
void PLPlotwindow::OnFocus(wxFocusEvent& event)
{    
    ((flexiDesktop*)GetParent()->GetParent()->GetParent())->SetActivePlotId(GetId());
    RefreshCursorStatuses();
}

// hnalband: SPR140377 - event handler for EVT_Kill_FOCUS.
void PLPlotwindow::OnKillFocus(wxFocusEvent& event)
{
    ((flexiDesktop*)GetParent()->GetParent()->GetParent())->SetActivePlotId(0);
}

/*! Together with "SetBackgroundStyle( wxBG_STYLE_CUSTOM );" in the constructor this method
 *  is responsible that the background is not erased in order to prevent flickering.
 */
void PLPlotwindow::OnErase( wxEraseEvent &WXUNUSED( event ) )
{
}



/*! Save plot.
 *  Saves the selected plot as PNG.  
 */
bool PLPlotwindow::SavePlotImage()
{
  wxString filter;
  wxString lastDirectory = wxEmptyString;

  // Get user's last directory
  IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById ( IDE_IDEFRAME );
  if (frame) lastDirectory = frame->GetLastDirectory();

  // Seed the filename based on the plot name
  wxString fileSeedName = wxT("image");         // Default name, in case
  plot_proxy_object *myobject = GetPTObject();
  if (myobject)
  {
    fileSeedName = myobject->GetName();
    fileSeedName.Replace(" ", "_");             // Replace whitespace with '_'
  }

  // Create file filters
  filter = wxT("Image (PNG)|*.png|ALL|*|");

  wxGenericFileDialog dfile(this, wxT("Save image"), lastDirectory, fileSeedName,
                            filter, wxFD_SAVE | wxFD_OVERWRITE_PROMPT, wxDefaultPosition);

  dfile.SetMessage(wxT("Save Image -- (PNG extension will be appended if missing)"));

  // Show file dialog
  SharedMemory::reverse_lock reverseShmLock;
  if (dfile.ShowModal() == wxID_OK) {
      
    // Add it to the crash log events
    std::string crashLog ("Saving plot: ");
    crashLog += dfile.GetPath().c_str();
    stgcore::CommUtils::CrashHandler::getInstance()->addAction(crashLog);

    // Save the file
    BufferBitmap->SaveFile(dfile.GetPath(), wxBITMAP_TYPE_PNG);

    // Save the user's last directory
    if (frame) frame->SetLastDirectory(dfile.GetDirectory());
  
    return (true);
  }

  return (false);
}

/*! In the OnPaint Method we check if the Windows was resized (will be moved to OnSize() sometimes
 *  later), we also implement our own double buffering here (since the PLplot wxWidgets driver draws
 *  into a wxMemoryDC)
 */
void PLPlotwindow::OnPaint( wxPaintEvent &WXUNUSED( event ) )
{
  wxPaintDC dc( this );
  if (BufferBitmap)
      dc.DrawBitmap (*BufferBitmap, 0, 0, false);

  if (m_interact) // draw an xor rectangle
    {
      if ( m_zx1 != m_zx2 && m_zy1 != m_zy2 ) // same point -- dont draw rect
	{
	  int xx = m_zx1;
	  int yy = m_zy1;
	  int ww = m_zx2 - m_zx1;
	  int hh = m_zy2 - m_zy1;
	  
	  if (m_zx2 < m_zx1 )
	    {
	      xx = m_zx2;
	      ww = m_zx1 - m_zx2;
	    }
	  if ( m_zy2 < m_zy1 )
	    {
	      yy = m_zy2;
	      hh = m_zy1 - m_zy2;
	    }

	  bool dark = false;
	  if ( GetPTObject() ) 
	    {
	      DAPlotConfig pconfig = GetPTObject()->GetConfig();
	      dark = ColorIsDark( pconfig.BGColor );
	    }
	  
	  if ( dark )
	    {
	      wxPen pen( *wxWHITE );  
	      wxBrush brush( *wxWHITE, wxSOLID );
	      dc.SetBrush( brush );
	      dc.SetPen(pen);
	      dc.SetLogicalFunction(wxXOR);
	      dc.DrawRectangle(xx, yy, ww, hh);
	    }
	  else
	    {
	      // The Rick Mancuso zoom selector for light backgrounds
          // Outline the zoom with a thin black line
          wxPen tmp_pen(wxT("black"), 1, wxSOLID);
          tmp_pen.SetCap(wxCAP_ROUND);
          dc.SetPen(tmp_pen);
          dc.SetLogicalFunction(wxINVERT);
          dc.DrawLine(xx,    yy,    xx+ww,   yy);	// top
          dc.DrawLine(xx,    yy+hh, xx+ww, yy+hh);	// bottom
          dc.DrawLine(xx,    yy,    xx,    yy+hh);	// left
          dc.DrawLine(xx+ww, yy,    xx+ww, yy+hh);	// right

	      dc.SetPen(*wxTRANSPARENT_PEN);
	      dc.SetBrush(wxBrush( ZOOM_COLOR, wxSOLID ));
	      dc.SetLogicalFunction(wxAND);
	      dc.DrawRectangle(xx, yy, ww, hh);
	    }
	}
    }
    if (renderProgress >= 0)
    {
        int width = (int)(m_width * .8);
        int height = (int)(m_height * .05);
        int x = (int)(m_width * .1);
        int y = (int)((m_height * .5) - (height / 2));
        dc.SetPen(wxPen(wxT("black"), 1, wxSOLID));
        dc.SetBrush (*wxTRANSPARENT_BRUSH);
        dc.DrawRectangle (x, y, width, height);
        dc.SetPen(*wxTRANSPARENT_PEN);
        dc.SetBrush(wxBrush( ZOOM_COLOR, wxSOLID ));
        dc.SetLogicalFunction(wxAND);
        dc.DrawRectangle (x+1, y+1, (width-2) * renderProgress / 100, height-2);
    }

    // hnalband: SPR140377 - draw added cursors.
    DrawCursors(); 
}


//!< Sets the interact flag and starts the drawing in OnPaint 
void PLPlotwindow::SetZoomAnchor ( int xx, int yy )
{
  m_interact = true;
  m_zx1 = xx;
  m_zy1 = yy;
  m_zx2 = xx;
  m_zy2 = yy;
}

//!< Sets the end point for the zoom rectangle
void PLPlotwindow::SetZoomPoint ( int xx, int yy )  
{
  m_zx2 = xx;
  m_zy2 = yy;

  // and draw it
  wxPaintDC dc( this );
  if (BufferBitmap)
       dc.DrawBitmap (*BufferBitmap, 0, 0, false);

  if (m_interact) // draw an xor rectangle
    {
      if ( m_zx1 != m_zx2 && m_zy1 != m_zy2 ) // same point -- dont draw rect
	{
	  int xx = m_zx1;
	  int yy = m_zy1;
	  int ww = m_zx2 - m_zx1;
	  int hh = m_zy2 - m_zy1;
	  
	  if (m_zx2 < m_zx1 )
	    {
	      xx = m_zx2;
	      ww = m_zx1 - m_zx2;
	    }
	  if ( m_zy2 < m_zy1 )
	    {
	      yy = m_zy2;
	      hh = m_zy1 - m_zy2;
	    }

	  bool dark = false;
	  if ( GetPTObject() ) 
	    {
	      DAPlotConfig pconfig = GetPTObject()->GetConfig();
	      dark = ColorIsDark( pconfig.BGColor );
	    }
	  
	  if ( dark )
	    {
	      wxPen pen( *wxWHITE ); // the buttery color
	      wxBrush brush( *wxWHITE, wxSOLID );
	      dc.SetBrush( brush );
	      dc.SetPen(pen);
	      dc.SetLogicalFunction(wxXOR);
	      dc.DrawRectangle(xx, yy, ww, hh);
	    }
	  else
	    {
	      // The Rick Mancuso zoom selector
          // Outline the zoom with a thin black line
          wxPen tmp_pen(wxT("black"), 1, wxSOLID);
          tmp_pen.SetCap(wxCAP_ROUND);
          dc.SetPen(tmp_pen);
          dc.SetLogicalFunction(wxINVERT);
          dc.DrawLine(xx,    yy,    xx+ww,   yy);	// top
          dc.DrawLine(xx,    yy+hh, xx+ww, yy+hh);	// bottom
          dc.DrawLine(xx,    yy,    xx,    yy+hh);	// left
          dc.DrawLine(xx+ww, yy,    xx+ww, yy+hh);	// right

          dc.SetPen(*wxTRANSPARENT_PEN);
	      dc.SetBrush(wxBrush( ZOOM_COLOR, wxSOLID ));
	      dc.SetLogicalFunction(wxAND);
	      dc.DrawRectangle(xx, yy, ww, hh);
	    }
	}
    }

    // hnalband: SPR140377 - draw added cursors.
    DrawCursors();
}


void PLPlotwindow::ZoomDone() //!< stops the interaction processing 
{
  m_interact = false;
}  

int PLPlotwindow::GetZoomAnchorX() const //!< returns the interaction Anchor X pixel value 
{
  return m_zx1;
}

int PLPlotwindow::GetZoomAnchorY() const //!< returns the interaction Anchor Y pixel value
{
  return m_zy1;
}


void PLPlotwindow::DebugDump ( const wxString &mess  )
{
  wxLogMessage( wxT("PLPlotwindow::DebugDump()  0x%tX  %s"), (uintptr_t)this, mess.c_str() );
  wxLogMessage( wxT("   m_object=0x%tX, handle=%d, `%s` trans=%d"), 
		(uintptr_t)m_object, m_object?m_object->GetHandle():-1, 
		m_object?m_object->GetName().c_str():"(NULL)", m_objtrans );
} 




// converts plot object handle into a thumbnail
// uses plplot with a mem driver to render 
bool proxyObjectIcon::RenderThumbnail()
{
  bool rval = false;
  //wxDateTime startx = wxDateTime::UNow();  //capture render time
  IdeApplication *app = (IdeApplication *)wxTheApp;
  if (app) // we have an app
    {
      plot_proxy_object *ppo = app->GetPlotFromHandle( GetObjHandle() ); 
      if (ppo == NULL)
          return rval;
      
 
//      wxLogMessage (wxString::Format("RENDERING thumbnail for %s, object trans=%d thumbtrans = %d", ppo->GetName().c_str(), GetObjTrans(), ppo->GetThumbnailTransaction()));
      if ( ppo && ppo->GetPType() == PTOBJ_PLOT )  // we have an object for the handle
      {
          rval = true;
          m_renderer.SetObj(ppo);
          m_renderer.Init();
          if (m_renderer.RenderPlot(this, true, true))
              m_objtrans = ppo->GetThumbnailTransaction();
              rval = false;
	}
      else if ( ppo && ppo->GetPType() == PTOBJ_TEXT )  
	{
	  wxMemoryDC temp_dc;
	  temp_dc.SelectObject( m_bitmap ); 
	  int nn = 0, num = ppo->NumVars();
	  if ( num > 6 ) num = 6;
	  temp_dc.SetBrush( *wxLIGHT_GREY ); 
	  temp_dc.SetPen( wxPen( *wxLIGHT_GREY) );
	  temp_dc.DrawRoundedRectangle(0, 0, 64, 64, 4);
	  for ( nn = 0; nn<num; nn++) // add lines in bitmap
	    {
	      temp_dc.SetBrush( *wxBLACK ); 
	      temp_dc.SetPen( wxPen( *wxBLACK ) );
	      temp_dc.DrawRoundedRectangle(4, (nn*10)+4, 54, 7, 4);
	    }
          rval = true;
	}
      else if ( ppo && ppo->GetPType() == PTOBJ_HTML )  
	{
	  wxMemoryDC temp_dc;
	  temp_dc.SelectObject( m_bitmap ); 
	  temp_dc.SetBrush( *wxBLUE ); 
	  temp_dc.SetPen( wxPen( *wxBLUE ) );
	  temp_dc.DrawRoundedRectangle(0, 0, 64, 64, 4);
          rval = true;
	}
      else if ( ppo && ppo->GetPType() == PTOBJ_EMPTY )  
	{
	  wxMemoryDC temp_dc;
	  temp_dc.SelectObject( m_bitmap ); 

	  temp_dc.SetBrush( *wxBLACK ); 
	  temp_dc.SetPen( wxPen( *wxBLACK ) );
	  temp_dc.DrawRoundedRectangle(0, 0, 64, 64, 4);
          rval = true;
	}
      else  
	{
	  wxMemoryDC temp_dc;
	  temp_dc.SelectObject( m_bitmap ); 
	  temp_dc.SetBrush( *wxCYAN ); 
	  temp_dc.SetPen( wxPen( *wxCYAN ) );
	  temp_dc.DrawRoundedRectangle(0, 0, 64, 64, 4);
          rval = true;
	}
    } 
  else  
    {
      wxMemoryDC temp_dc;
      temp_dc.SelectObject( m_bitmap ); 
      temp_dc.SetBrush( *wxCYAN ); 
      temp_dc.SetPen( wxPen( *wxCYAN ) );
      temp_dc.DrawRoundedRectangle(0, 0, 64, 64, 4);
      rval = true;
    }
  //  wxLogMessage( wxT(" proxyObjectIcon::RenderThumbnail() end") ); 
  return rval;
//   wxTimeSpan stopx = startx - wxDateTime::UNow();
//   fprintf ( stderr, "proxyObjectIcon::RenderThumbnail() took %s\n", stopx.Format("%H:%M:%S.%l").c_str() );
}




//==============================================================================
// class to make programming the legend easier with our distributed
// programming model.
//==============================================================================
flexiLegend::flexiLegend () :
  m_opt(PL_LEGEND_BACKGROUND|PL_LEGEND_TEXT_LEFT), //contains bits controlling the overall legend.
  m_xx(0.57), // Normalized sub-page X position of the upper-left corner of the legend.
  m_yy(0.85), //Normalized sub-page Y position of the upper-left corner of the legend.
  m_plot_width(0.08), // This affects the width of the line after the text
  m_bg_color(ADD_WHITE), //BLACK),  // The cmap0 index of the background color for the legend 
  m_text_offset(1.0), // Offset of the text area from the plot area in units of character width
  m_text_scale(1.0), // Character height scale for text annotations
  m_text_spacing(2.0), // Vertical spacing in units of the character height from one legend entry to the next.
  m_test_justification(1.0), //Justification parameter used for text justification
  m_rows(1),
  m_cols(1)
{ 
}

//
// set some global options on the legend and clear the entry list.
void flexiLegend::Init ( DAPlotConfig cfg ) 
{ 
    m_opt = PL_LEGEND_BACKGROUND|PL_LEGEND_TEXT_LEFT;
    signed int bgc = cfg.BGColor;
    if ( bgc <= DEFAULT_COLOR ) bgc = ADD_WHITE;
    m_bg_color = bgc;
    
    m_xx = 0.0;  // seed these, I dont know how they effect the 
    m_yy = 0.0;  // new legend stuff
    m_rows = 1;
    m_cols = 1;

    m_opt_array.clear();
    m_text_colors.clear();
    m_text.clear();
    m_box_colors.clear();
    m_box_patterns.clear();
    m_box_scales.clear();
    m_line_colors.clear();
    m_line_styles.clear();
    m_line_widths.clear();
    m_symbol_colors.clear();
    m_symbol_scales.clear();
    m_symbol_numbers.clear();
    m_symbols.clear();
}

flexiLegend::~flexiLegend()
{
}

void flexiLegend::SetLocation (plstream *pls, ::PLOT_LEGEND legend, PLFLT aspect, PLFLT &width, PLFLT &height)
{
    m_plot_width = 0.06 * aspect;
    m_opt = PL_LEGEND_BACKGROUND | PL_LEGEND_TEXT_LEFT | PL_LEGEND_ROW_MAJOR;
    m_rows = 1;
    m_cols = 1;
    m_xx = 0;
    m_yy = 0;
    m_position = PL_POSITION_SUBPAGE;
    RenderLegend (pls, width, height);   // render legend once just to get height and width
    pls->adv(0);                         // clear the page

    //
    // split the display into multiple columns
    if (legend == PLOT_LEGEND_TOP || legend == PLOT_LEGEND_BOT)
    {
        int num_entries = m_text.size();
        m_cols = min ((int)(.9 / width), num_entries);
        m_rows = (num_entries % m_cols) ? num_entries / m_cols + 1 : num_entries / m_cols;
        height = height / num_entries * m_rows;
        width = width * m_cols;
    }
    switch (legend)
    {
    case PLOT_NO_LEGEND: // disable legend
      m_opt = PL_LEGEND_NONE; 
      break; 
    case PLOT_LEGEND_TOP:            // show legend at top
      m_position = ( PL_POSITION_SUBPAGE | PL_POSITION_TOP  ); 
      break;       
    case PLOT_LEGEND_BOT:            // show legend at bottom
      m_position = ( PL_POSITION_SUBPAGE | PL_POSITION_BOTTOM ); 
      break;       
    case PLOT_LEGEND_LEFT:           // show legend at left side
      m_position = ( PL_POSITION_SUBPAGE | PL_POSITION_LEFT ); 
      break;       
    case PLOT_LEGEND_RIGHT:          // show legend at right side
      m_position = ( PL_POSITION_SUBPAGE | PL_POSITION_RIGHT ); 
      break;       
    case PLOT_LEGEND_TOP_LEFT:       // show legend at inside top left
      m_position = ( PL_POSITION_VIEWPORT| PL_POSITION_LEFT | PL_POSITION_TOP ); 
      break;
    case PLOT_LEGEND_TOP_RIGHT:      // show legend at inside top right  
      m_position = ( PL_POSITION_VIEWPORT| PL_POSITION_RIGHT | PL_POSITION_TOP ); 
      break;
    case PLOT_LEGEND_BOT_LEFT:       // show legend at inside bottom left 
      m_position = ( PL_POSITION_VIEWPORT| PL_POSITION_LEFT | PL_POSITION_BOTTOM ); 
      break;
    case PLOT_LEGEND_BOT_RIGHT:      // show legend at inside bottom right
      m_position = ( PL_POSITION_VIEWPORT| PL_POSITION_RIGHT | PL_POSITION_BOTTOM | PL_POSITION_INSIDE ); 
      break;
    }
}

//
// Add an entry to the legend.
void flexiLegend::AddEntry ( const char *varname, int options, int symbol, int color )
{
    static map<int, const char *> hersheyExceptions = map_list_of (0, "#(841)")(2, "#(845)")(3, "#(847)")(4, "#(840)")(5, "#(846)")(7, "#(842)")(11, "#(843)")(14, "#(866)")(16, "#(144)")(9, "#(171)")(12, "#(844)")(35, "#(733)")(36, "#(719)");
    m_opt_array.push_back(options);
    m_text_colors.push_back(color);
    m_text.push_back(std::string(varname));
    m_box_colors.push_back(0);
    m_box_patterns.push_back(0);
    m_box_scales.push_back(0.0);
    m_line_colors.push_back(color);
    m_line_styles.push_back(1);
    m_line_widths.push_back(1);
    m_symbol_colors.push_back(color);
    m_symbol_scales.push_back(1.0);
    m_symbol_numbers.push_back(3);
    if (hersheyExceptions.count(symbol) == 0)
        m_symbols.push_back("#(841)");
    else
        m_symbols.push_back(hersheyExceptions[symbol]);
}

void flexiLegend::RenderLegend( plstream *pls, PLFLT &legend_width, PLFLT &legend_height )
{
  //   fprintf ( stderr, "flexiLegend::RenderLegend( %d ) %d entries %d max\n", stream, m_nlegend, m_max );

    //
    // copy our std::vector arrays into the simple PLINT/PLFLT arrays that the
    // pllegend function requires.
    int num_entries = m_text.size();
    char **text = new char*[num_entries];  //char **
    for (int ii = 0; ii < num_entries; ii++)
        text[ii] = strdup (m_text[ii].c_str());

    char **symbols = new char*[num_entries];
    for (int ii = 0; ii < num_entries; ii++)
        symbols[ii] = strdup (m_symbols[ii].c_str());
    int vrows=1, vcols=1;

    m_xx = 0;
    m_yy = 0;
    legend_width = 0;
    legend_height = 0;
    
    PLFLT default_height, scaled_height;
    plgchr(&default_height, &scaled_height);    // character height in MM
    PLFLT scale = scaled_height / default_height;

    
  // the legend does NOT stop drawing if you specify PL_POSITION_NONE, so gate it!
  if ( !(m_opt == PL_LEGEND_NONE) && num_entries > 0 ) // and having a seemingly random hole looks bad too.
    {

  pls->legend(
	   &legend_width,   // 1
	   &legend_height,  // 2

	   (PLINT)(m_opt /*| PL_LEGEND_BOUNDING_BOX*/),  //3 contains bits controlling the overall legend.
	   m_position, // 4
	   m_xx, //5 Normalized sub-page X position of the upper-left corner of the legend.
	   m_yy, //6 Normalized sub-page Y position of the upper-left corner of the legend.
	   m_plot_width, //7 This affects the width of the line after the text

	   m_bg_color,  //8 The cmap0 index of the background color for the legend 
	   ADD_BLACK, //9 bb_color, bounding box color
	   0, //10 bb_style, bounding box style

	   ((num_entries % m_cols) ? num_entries/m_cols+1 : num_entries/m_cols), //11 nrow,                  can be used to make rows and columns?
	   m_cols, //12 ncolumn                can be used to make rows and columns?

	   num_entries, //13 Number of legend entries. 
	   &m_opt_array.front(), //14 Array of nlegend options to control each individual plotted area legend entry.

	   m_text_offset,  //15 Offset of the text area from the plot area in units of character width
	   scale,   //16 Character height scale for text annotations
	   m_text_spacing, //17 Vertical spacing in units of the character height from one legend entry to the next.

	   m_test_justification, //18 Justification parameter used for text justification

	   &m_text_colors.front(), //19 Array of nlegend text colors (cmap0 indices).
	   (const char **)text,    //20 Array of nlegend text string annotations.

	   &m_box_colors.front(),   //21 Array of nlegend colors (cmap0 indices) for the discrete colored boxes
	   &m_box_patterns.front(), //22 Array of nlegend patterns (plpsty indices) for the discrete colored boxes

	   &m_box_scales.front(), //23 Array of nlegend scales (units of fraction of char height) for the height of boxes 
	   &m_line_widths.front(),  //24 PLINT *box_line_widths

	   &m_line_colors.front(), //25 Array of nlegend line colors (cmap0 indices) 
	   &m_line_styles.front(), //26 Array of nlegend line styles (plsty indices)

	   &m_line_widths.front(), //27 Array of nlegend line widths 

	   &m_symbol_colors.front(), //28 Array of nlegend symbol colors (cmap0 indices)
	   &m_symbol_scales.front(), //29 Array of nlegend scale values for the symbol height 

	   &m_symbol_numbers.front(), //30 Array of nlegend numbers of symbols to be drawn across the width of the plotted area 
	   (const char **)symbols //31 Array of nlegend symbols (plpoin indices) 
	    );  

    }

  //
  // free the previously allocated arrays
  for ( int nn=0; nn< num_entries; nn++)
  {
      free (text[nn]);
      free (symbols[nn]);  
  }
  delete [] symbols;
  delete [] text;
}

//
// class for rendering plots
PlotRenderer::PlotRenderer (bool isThumb) :
m_obj(NULL),
m_panel(NULL),
m_pls(NULL),
m_isThumb(isThumb),
m_zoom(),
m_rtalt(33.0),
m_rtaz(24.0),
m_render_in_progress(false),
m_needs_init(true),
m_needs_redraw(false),
m_last_render_time(0),
m_vpxmin(.1),
m_vpxmax(.9),
m_vpymin(.1),
m_vpymax(.9),
m_notifyWindow(NULL),
m_MinMaxMode(false),
m_multiSite(false),
m_render_queue_size(0),
m_basic_type(DEFAULT_BASIC_TYPE),
m_showRenderTime(false),
m_3dZoom(0.0),
m_sites(NULL)
{
    s_renderList.insert(this);
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    IdeSettings *settings = frame->GetSettings();
    if (settings)
        m_showRenderTime = settings->GetBool("/Internal/Plotter/ShowRenderTime");
}

set<PlotRenderer*> PlotRenderer::s_renderList;

//
// this global static function acts as a scheduler for processing the queues of the
// individual renderers. This way we can prioritize the order in which the plot
// renders happen.
bool PlotRenderer::ProcessRenderQueue()
{
    bool rval = false;
    //
    // Plots are prioritized as follows:
    // 1. Plots on the currently displayed workspace
    // 2. Plots in the filmstrip
    // 3. Plots on workspaces not currently shown
    for (int pass = 0; pass < 3; pass++)
    {
        std::pair<PlotRenderer*,int> shortestQueue(static_cast<PlotRenderer*>(NULL), 0);
        // Iterate over list of all renderers.
        for (set<PlotRenderer*>::iterator rendererIter = s_renderList.begin(); rendererIter != s_renderList.end(); rendererIter++)
        {
            PlotRenderer *renderer = *rendererIter;
            if (!renderer || renderer->RenderQueueEmpty())
                continue; // this render has no queue, we can skip it.
            bool thumb = renderer->m_isThumb; // whether renderer is in the filmstrip
            bool onscreen = false;            // whether renderer is on screen
            if (!thumb)
            {
                wxWindow* window = (wxWindow*)renderer->m_notifyWindow;
                onscreen = window->IsShownOnScreen();
            }
            // pass 0, only render plots in the currently displayed workspace
            // pass 1, render plots in the filmstrip
            // pass 2, the rest (plots in non-displayed workspaces)
            switch (pass)
            {
            case 0: if (thumb || !onscreen) // skip thumbnails and non-displayed plots
                        continue; 
            break;
            case 1: if (!onscreen)          // skip non-displayed plots
                        continue; 
            break;
            default: ;                      // process the rest
            }
            //
            // find the shortest queue of the qualifying renderers for this pass
            int queueSize = renderer->m_renderQueue.size();
            if (shortestQueue.first == NULL || queueSize < shortestQueue.second)
                shortestQueue = pair<PlotRenderer*,int> (renderer, queueSize);
        }
        //
        // if we found any qualifying renderers in this pass, call ProcessQueue on 
        // the one we found with the shortest queue. Otherwise, continue onward to
        // next pass.
        if (shortestQueue.first != NULL)
            return shortestQueue.first->ProcessQueue();
    }
    return false;
}

PlotRenderer::~PlotRenderer ()
{
    s_renderList.erase(this);
    if (m_render_in_progress == true)
    {
        AbortPlotRender(); // clean up the pending queue
    }
}

void PlotRenderer::Init() {m_needs_init = true;}

//
// Accessor functions
void PlotRenderer::AbortPlotRender() { 
    // clear the pending queue
    while (!RenderQueueEmpty())
    {
        PlotRenderQueueEntry *entry = m_renderQueue.front();
        if (entry)
        {
            delete entry;
            m_renderQueue.pop();
        }
    }
    m_render_in_progress = false;
}
signed int PlotRenderer::GetLastRenderTime() { return m_last_render_time; }
bool PlotRenderer::RenderQueueEmpty() { return m_renderQueue.empty(); }
void PlotRenderer::SetObj (plot_proxy_object *obj) { m_obj = obj; }
plot_proxy_object *PlotRenderer::GetObj () { return m_obj; }
void PlotRenderer::SetPanel (flexiPanel *panel) { m_panel = panel; }
void PlotRenderer::LogError (std::string error) { if (m_panel) m_panel->AddError (error, false); }
void PlotRenderer::SetStream (plstream *pls) { 
    m_pls = pls; 
    SetColors(); // initialize the stream with our custom colors
    pls->vpor (0, 1, 0, 1); // set initial values for viewport
    pls->wind (0, 1, 0, 1); //   and window
    PLStream *p_pls;
    plgpls( &p_pls );
    p_pls->dev_hrshsym = 1; // use hershey symbols, it's faster but uglier
}
plstream *PlotRenderer::GetStream () { return m_pls; }
void PlotRenderer::SetSize (int width, int height) { m_width = width; m_height = height; };
void PlotRenderer::SetZoom (zoom_stack zoom) { m_zoom = zoom; }
zoom_stack PlotRenderer::GetZoom () { return m_zoom; }
void PlotRenderer::SetAltAz (PLFLT rtalt, PLFLT rtaz) { m_rtalt = rtalt; m_rtaz = rtaz; };
void PlotRenderer::GetAltAz (PLFLT &rtalt, PLFLT &rtaz) { rtalt = m_rtalt; rtaz = m_rtaz; };
void PlotRenderer::CheckForSitesChange() {
    if (m_multiSite && m_sites && (m_sites->GetSitesActive() != m_siteState))
        FlagNeedsRedraw(true);
}
bool PlotRenderer::NeedsRedraw() { return m_needs_redraw; }
void PlotRenderer::FlagNeedsRedraw(bool needs_redraw) { m_needs_redraw = needs_redraw; };
void PlotRenderer::InitMinMax (){ m_minmax.init();}
bool PlotRenderer::IsRenderInProgress() { return m_render_in_progress; }
void PlotRenderer::gvpd ( PLFLT& vpxmin, PLFLT& vpxmax, PLFLT &vpymin, PLFLT &vpymax )
{
    vpxmin = m_vpxmin;
    vpxmax = m_vpxmax;
    vpymin = m_vpymin;
    vpymax = m_vpymax;
}
PLOT_BASIC_TYPE PlotRenderer::GetBasicType() { return m_basic_type; }
bool PlotRenderer::IsLogAxis (PLOT_AXIS axis, int idx)
{
    if (m_obj)
    {
        DAPlotAxisConfig axis_config = m_obj->GetAxisConfig(axis, idx);
        return (axis_config.DisplayAsLog && (m_basic_type == WAVEFORM_PLOT || m_basic_type == WAVEFORM_3D));
    }
    return false;
}
void PlotRenderer::calc_world( PLFLT rx, PLFLT ry, PLFLT& wx, PLFLT& wy, PlotArea& window )
{
    wx = (rx - m_vpxmin) / (m_vpxmax-m_vpxmin) * (m_zoom.xmax - m_zoom.xmin) + m_zoom.xmin;
    wy = (ry - m_vpymin) / (m_vpymax-m_vpymin) * (m_zoom.ymax - m_zoom.ymin) + m_zoom.ymin;

    if (wx >= m_zoom.xmin && wx <= m_zoom.xmax && wy >= m_zoom.ymin && wy <= m_zoom.ymax)
    {
        window = PLOT_WINDOW;
    }
    else if (wx < m_zoom.xmin && wy >= m_zoom.ymin && wy <= m_zoom.ymax)
    {
        window = PLOT_YAXIS;
    }
    else if (wy < m_zoom.ymin && wx >= m_zoom.xmin && wx <= m_zoom.xmax)
    {
        window = PLOT_XAXIS;
    }
    else
        window = PLOT_NONPLOT;
}

// hnalband: SPR140377 - calculate position in pixels.
void PlotRenderer::CalcPos(PLFLT wx, PLFLT wy, PLFLT windowWidth, PLFLT windowHeight, wxPoint& pos)
{
    PLFLT ww = (wx - m_zoom.xmin) / (m_zoom.xmax - m_zoom.xmin) * (m_vpxmax - m_vpxmin) + m_vpxmin;
    PLFLT wh = (wy - m_zoom.ymin) / (m_zoom.ymax - m_zoom.ymin) * (m_vpymax - m_vpymin) + m_vpymin;
    wh = 1.0 - wh; // y is upside down

    pos.x = ww * windowWidth;
    pos.y = wh * windowHeight;
}

bool PlotRenderer::FindNearestPoint (PLFLT wx, PLFLT wy, PLFLT& nearestWx, PLFLT& nearestWy, int& selectedVar, int& selectedSite)
{
    // If there is data to plot...
    if (m_obj && m_pls)
    {
        PLFLT tempDistance = INFINITY, minDistance = INFINITY;
        bool allSites = selectedSite == -1 ? true : false;
      
        if (selectedVar == -1)
        {        
            for ( int nn = 0; nn < m_obj->NumVars(); nn++)
            {
                if (m_obj->HasValidData(nn))
                {                 
                    if(FindNearestPointForVar(m_obj->GetVariableName(nn), m_obj->GetData(nn), m_obj->GetElementConfig(nn), wx, wy, nearestWx, nearestWy, tempDistance, selectedSite, allSites))
                    {
                        if(tempDistance < minDistance)
                        {
                            minDistance = tempDistance;
                            selectedVar = nn;
                        }
                    }
                }
            }
        }
        else
        {
            if (m_obj->HasValidData(selectedVar))
            {
                if(FindNearestPointForVar(m_obj->GetVariableName(selectedVar), m_obj->GetData(selectedVar), m_obj->GetElementConfig(selectedVar), wx, wy, nearestWx, nearestWy, tempDistance, selectedSite, allSites))
                {
                    if(tempDistance < minDistance)
                    {
                        minDistance = tempDistance;
                    }
                }
                else
                    return false;
            }
            else
                return false;
        }

        if (minDistance != INFINITY)
        {
            if(IsLogAxis(X_PLOT_AXIS))
                nearestWx = myLog10(nearestWx);
            if (IsLogAxis(Y_PLOT_AXIS))
                nearestWy = myLog10(nearestWy);

            return true;
        }
        else
            return false;
    }
    return false;
}

bool PlotRenderer::FindNearestPointForVar(wxString name, BasicVar var, const DAPlotDataConfig &plotDataConfig, PLFLT wx, PLFLT wy, PLFLT& nearestWx, PLFLT& nearestWy, PLFLT& orgMinDistance, int& selectedSite, bool allSites)
{
    bool rval = false;
    bool isSwapped = false;

    const UTL::SITE *sites = NULL;
    int nsites = 0;

    DAPlotConfig config = m_obj->GetConfig();

    //
    // if multisite var, call this function recursively for each site.
    if (GetSVSiteInfo (var, sites, nsites))
    {
        m_multiSite = true;

        if (allSites)
        {
            for (int siteIdx = 0; siteIdx < nsites; siteIdx++)
            {
                UTL::SITE site = sites[siteIdx];
                if (site <= 0 || site >= m_siteState.size())
                    continue;

                if ( m_siteState[site] ) // match this with the user selected view sites
                {
                    BasicVar siteVar;
                    GetSiteVar (var, site, siteVar);
                    wxString siteName(wxString::Format("%s[%d]", name.c_str(), site));
                    if(FindNearestPointForVar (siteName, siteVar, plotDataConfig, wx, wy, nearestWx, nearestWy, orgMinDistance, selectedSite, allSites))
                        selectedSite = siteIdx;
                }
            }

            if (orgMinDistance != INFINITY)
                rval = true;

            return rval;
        }
        else
        {
            UTL::SITE site = sites[selectedSite];
            if (site > 0 && site < m_siteState.size() && m_siteState[site] ) // match this with the user selected view sites
            {
                BasicVar siteVar;
                GetSiteVar (var, site, siteVar);
                wxString siteName(wxString::Format("%s[%d]", name.c_str(), site));
                if(FindNearestPointForVar (siteName, siteVar, plotDataConfig, wx, wy, nearestWx, nearestWy, orgMinDistance, selectedSite, allSites))
                    rval =  true;
            }   

            return rval;
        }
    }
    else
    {
        if (m_zoom.xmin > m_minmax.xmax || m_zoom.xmax < m_minmax.xmin ||
            m_zoom.ymin > m_minmax.ymax || m_zoom.ymax < m_minmax.ymin)
        {
            return rval;
        }

        // 
        // retrieve the data valus from the BasicVar as an array of PLFLT.
        // This only works for int, unsigned and float types.
        std::vector<PLFLT> xbuf, ybuf, zbuf;
        PLFLT *xdata = NULL, *ydata = NULL, *zdata = NULL;
        //bool xyData = false;

        int ndim = 0, count1 = 0, count2 = 0;
        PLFLT *data = NULL;
        if (!GetSVDataAsPlflt (var, data, ndim, count1, count2) || !data)
        {
            return rval;
        }

        ::PLOT_DISPLAY_TYPE type = plotDataConfig.Type; 

        // switch type based on data
        if (type == ::DEFAULT_PLOT_TYPE)
        {
            if (m_basic_type == WAVEFORM_PLOT)
            {
                if (ndim == 1)
                {
                    type = ::LINE_PLOT;
                }
                else
                {
                    if ((ndim == 2 && ( count1 == 2)))
                    {
                        type = ::PAIRS_LINE_PLOT;                          
                    }
                    else
                    {
                        return rval;
                    }
                }
            }
        }
        else
        {
            if (type == ::HISTOGRAM_PLOT || type == ::SCATTER_3D_PLOT || type == ::SURFACE_3D_PLOT ||
                type == ::BINARY_RADIX || type == ::OCTAL_RADIX || type == ::DECIMAL_RADIX || 
                type == ::HEX_RADIX || type == ::SCIENTIFIC_FORMAT || type == ::ENGINEERING_FORMAT ||  
                type == ::VARIABLE_WIDTH || type == ::FIXED_WIDTH || type == ::HTML_STRING) 
            {
                return rval;
            }
        }

        int npoints = (ndim == 1) ? count1 : (count1*count2);
        //
        // Data is X/Y pairs
	    if (type == ::PAIRS_PLUSES_PLOT || type == ::PAIRS_CIRCLES_PLOT ||
            type == ::PAIRS_LINE_PLOT || type == ::PAIRS_LINE_PLUSES_PLOT ||
            type == ::PAIRS_LINE_CIRCLES_PLOT)
        {
            int data_per_point = 2;
            npoints = (ndim == 1) ? (count1 / data_per_point) : count2;
            if ((ndim == 1 && (count1 % data_per_point != 0)) || 
                (ndim == 2 && (count1 != data_per_point)) ||
                (ndim != 1 && ndim != 2))
            {
                return rval;
            }
            SplitXYZData (data, xbuf, ybuf, zbuf, ndim, npoints, data_per_point);

            //xyData = true;
        }

        ydata = (ybuf.size() > 0) ? &ybuf.front() : data;        

        if (type != ::PAIRS_PLUSES_PLOT       && type != ::PAIRS_CIRCLES_PLOT &&
            type != ::PAIRS_LINE_PLOT         && type != ::PAIRS_LINE_PLUSES_PLOT &&
            type != ::PAIRS_LINE_CIRCLES_PLOT)
        {
            xdata = buffer.MakeXIndex(npoints);
        }
        else
        {
            xdata = (xbuf.size() > 0) ? &xbuf.front() : data;
            RemoveRedundantPairs (npoints, xdata, ydata); 
        }  

        if (config.SwapXandY)
        {
            isSwapped = true;
            std::swap (xdata, ydata);
        }

        PLFLT tempWx = 0.0, tempWy = 0.0, tempDistance = 0.0, minDistance = INFINITY;
        PLFLT zoomXmin = m_zoom.xmin, zoomXmax = m_zoom.xmax, zoomYmin = m_zoom.ymin, zoomYmax = m_zoom.ymax;       

        if (type == ::PAIRS_PLUSES_PLOT       || type == ::PAIRS_CIRCLES_PLOT ||
            type == ::PAIRS_LINE_PLOT         || type == ::PAIRS_LINE_PLUSES_PLOT ||
            type == ::PAIRS_LINE_CIRCLES_PLOT)
        {
            FindNearestForPairsPlot(wx, wy, npoints, nearestWx, nearestWy, minDistance, xdata, ydata);
        }
        else
        {
            vector<PLFLT> xLogData, yLogData;
            if (IsLogAxis(X_PLOT_AXIS))
            {
                wx = pow(10, wx);
                zoomXmin = pow(10, zoomXmin);
                zoomXmax = pow(10, zoomXmax);

                xLogData.resize(npoints);
                transform (xdata, xdata+npoints, xLogData.begin(), myLog10);
            }
            if (IsLogAxis(Y_PLOT_AXIS))
            {
                wy = pow(10, wy);
                zoomYmin = pow(10, zoomYmin);
                zoomYmax = pow(10, zoomYmax);

                yLogData.resize(npoints);
                transform (ydata, ydata+npoints, yLogData.begin(), myLog10);
            }

            // If we're taking the log of the x-axis, set the iterator to element 1
            // so as to skip the INF check for element 0, which will always be TRUE.
            // i.e.  Don't report INF at element 0 as an error to the user.  RM 2/8/2012
            vector<PLFLT>::iterator xDataBegin;
            if (xLogData.begin() == xLogData.end())
              xDataBegin = xLogData.begin();
            else
              xDataBegin = xLogData.begin()+1;

            // check for non-finite values in the log data
            if ((find_if (xDataBegin,         xLogData.end(), isInfinite) != xLogData.end()) ||
                (find_if (yLogData.begin(),   yLogData.end(), isInfinite) != yLogData.end()))
            {
                ostringstream errmsg;
                errmsg << name << ": values <= 0 are not valid with a logarithmic axis type.";
                LogError (errmsg.str());
            }

            if (!isSwapped)
            {
                if (xdata[0] <= wx && wx < xdata[npoints-1])
                {
                    tempWx = xdata[(int)wx];
                    tempWy = ydata[(int)wx];
                }
                else
                {
                    tempWx = wx < xdata[0] ? xdata[0] : xdata[npoints - 1];
                    tempWy = wx < xdata[0] ? ydata[0] : ydata[npoints - 1];
                }
            }
            else
            {
                if (ydata[0] <= wy && wy < ydata[npoints-1])
                {
                    tempWx = xdata[(int)wx];
                    tempWy = ydata[(int)wx];
                }
                else
                {
                    tempWx = wy < ydata[0] ? xdata[0] : xdata[npoints - 1];
                    tempWy = wy < ydata[0] ? ydata[0] : ydata[npoints - 1];
                }
            }

            minDistance = sqrt(pow(wx - xdata[(int)tempWx], 2) + pow(wy - ydata[(int)tempWx], 2));
            nearestWx = tempWx;
            nearestWy = tempWy;                

            int rangeStart, rangeEnd;  
            if (isSwapped)
            {
                rangeStart = wy - minDistance;
                rangeEnd = wy + minDistance;
            }
            else
            {
                rangeStart = wx - minDistance;
                rangeEnd = wx + minDistance;
            }

            for (int i = rangeStart; i < rangeEnd; ++i) 
            {
                if (!isSwapped && (i != (int)wx && (xdata[0] <= i && i < xdata[npoints-1])) ||
                     (isSwapped && (i != (int)wy && (ydata[0] <= i && i < ydata[npoints-1]))))
                {
                    tempDistance = sqrt(pow(wx - xdata[i], 2) + pow(wy - ydata[i], 2));
                    if (tempDistance < minDistance)
                    {
                        minDistance = tempDistance;
                        nearestWx = xdata[i];
                        nearestWy = ydata[i];
                    }
                }
            }
        }

        if (zoomXmin > nearestWx || nearestWx > zoomXmax ||
            zoomYmin > nearestWy || nearestWy > zoomYmax)
        {
            return rval;
        }

        if (minDistance < orgMinDistance)
        {
            orgMinDistance = minDistance;
            rval = true;
        }    
    }

    return rval;
}

void PlotRenderer::FindNearestForPairsPlot(PLFLT wx, PLFLT wy, int npoints, PLFLT& nearestWx, PLFLT& nearestWy, PLFLT& minDistance, PLFLT* xdata, PLFLT* ydata)
{
    PLFLT tempDistance = 0.0;

    for (int i = 0; i < npoints; ++i)
    {
        tempDistance = pow(wx - xdata[i], 2) + pow(wy - ydata[i], 2);
        if (tempDistance < minDistance)
        {
            minDistance = tempDistance;
            nearestWx = xdata[i];
            nearestWy = ydata[i];
        }
    }
}


bool PlotRenderer::IsSiteActive(int varIdx, int siteIdx)
{
    if (m_obj)
    {
        if (m_obj->HasValidData(varIdx))
        {
            BasicVar var = m_obj->GetData(varIdx);
            const UTL::SITE *sites = NULL;
            int nsites = 0;
            if (GetSVSiteInfo (var, sites, nsites))
            {
                UTL::SITE site = sites[siteIdx];
                return m_siteState[site];
            }
        }
    }

    return false;             
}

//
// This is the top level render functions
bool PlotRenderer::RenderPlot(
    wxEvtHandler *notifyWindow, 
    bool objectChanged,    // the object or data changed, as opposed to just a refresh/zoom/pan
    bool AbortOnRecursion) // if we try to re-enter the plot render, abort the current plot
{
    bool rval = true;
    try
    {
        if (m_render_in_progress)
            throw ReenterPlotException();

        m_timer.Start(); // track the execution time of this function

        if (m_panel)                 // clear the error display in plplot
            m_panel->ClearErrors(false);

        m_needs_redraw = false;      // clear the needs redraw flag
        m_render_in_progress = true; // this flag tells us that this window is rendering
        if (m_sites) m_siteState = m_sites->GetSitesActive(); // get the list of sites to display
        m_multiSite = false;         // init multisite flag

        m_notifyWindow = notifyWindow;
        //
        // If there is data to plot...
        if (m_obj && m_pls)
        {
            if (m_needs_init || !m_obj->HasValidData(-1))
            {
                m_zoom.init();   // reset the zoom area
                m_rtalt = 33.0;     // reset altitude
                m_rtaz = 24.0;      // reset azimuth
                m_needs_init = false;
            }
            if (!m_obj->HasValidData(-1))
                m_needs_init = true;

                InitMinMax(); // initialize the min/max tracker
            DAPlotConfig config = m_obj->GetConfig();
            m_legend.Init ( config );  // Initialize legend object

            m_basic_type = config.Type;
            int fgcolor = ADD_RED-1;
            for ( int nn = 0; nn < m_obj->NumVars(); nn++)
                if (m_obj->HasValidData(nn))
                {
                    int start = m_timer.Time();
                    RenderVar ( m_obj->GetVariableName(nn), m_obj->GetData(nn), fgcolor, m_obj->GetElementConfig(nn));
                    if (m_timer.Time() - start > 250)
                         wxLogMessage(wxString::Format("RenderVar took %ldmS", m_timer.Time()-start));
                }
            InitializeZoom(objectChanged);
            RenderPlotFrame();                     // Init the window, draw the grid, etc.
        }
        m_render_queue_size = m_renderQueue.size();  // save the initial size of the queue
        //
        // process the queue for 100mS. This will remove latency for small
        // data sets.
        wxStopWatch renderTime;
        if (m_last_render_time > 0 && m_last_render_time < 200)
            while (ProcessQueue() && renderTime.Time() < 150);
        else
            CloseRenderIfCompleted(); // display the progress bar

        if (m_panel)
             m_panel->UpdateErrorDisplay(); // popup the error button if there were errors
        rval = true;

//        if (m_timer.Time() > 250)
//            wxLogMessage (wxString::Format("RenderPlot took %dmS.", m_timer.Time()));
    }
    catch (ReenterPlotException &e)
    {
        m_needs_redraw = true;
        // if AbortOnRecursion is set, set the flag that tells
        // us to abort the current render and return early.
        if (AbortOnRecursion && m_render_in_progress)
            AbortPlotRender(); 
        rval = false;
    }
    catch (std::exception &e)
    {
        ostringstream err;
        err << "PlotRenderer::RenderPlot " << e.what();
        LogError (err.str());
        m_needs_redraw = true;
        rval = false;
    }
    return rval;
}

void label_func(PLINT axis, PLFLT value, char *label_text, PLINT length, void *data)
{
    static map<char, int> unitPrefixMap = map_list_of/*('Y',24)('Z',21)('E',18)('P',15)*/('T',12)('G',9)('M',6)('k',3)('K',3)('m',-3)('u',-6)('n',-9)('p',-12)('f',-15)/*('a',-18)('z',-21)('y',-24)*/;
    static map<PLINT, PLOT_AXIS> axisMap = map_list_of (PL_X_AXIS, X_PLOT_AXIS)(PL_Y_AXIS,Y_PLOT_AXIS)(PL_Z_AXIS,Z_PLOT_AXIS);
    PlotRenderer *renderer = (PlotRenderer *)data;
    plot_proxy_object *m_obj = (renderer) ? renderer->GetObj() : NULL;
    DAPlotAxisConfig axis_config = m_obj ? m_obj->GetAxisConfig(axisMap[axis]) : DAPlotAxisConfig();
    PLFLT labelValue = value;
    zoom_stack zoom = (renderer) ? renderer->GetZoom () : zoom_stack(); 
    ostringstream label;
    char possiblePrefix = (axis_config.Units.empty()) ? (char)-1 : axis_config.Units[0];
    int unit_exponent = (unitPrefixMap.count(possiblePrefix) != 0) ? unitPrefixMap[possiblePrefix] : 0;

    // plplot sometimes gives us Very Small Values when it should be giving us 0. Try to detect this
    // and round to 0. Just rounding if we are under some arbitrary value is problematic because who is
    // to say that the data values aren't that small? So we compare the value to the range to check.
    double range = 1;
    switch (axis)
    {
    case PL_X_AXIS: 
        if (zoom.xmax != TR_NO_FLOAT && zoom.xmin != TR_NO_FLOAT)
            range = (zoom.xmax - zoom.xmin);
        break;
    case PL_Y_AXIS: 
        if (zoom.ymax != TR_NO_FLOAT && zoom.ymin != TR_NO_FLOAT) 
            range = (zoom.ymax - zoom.ymin);
        break;
    case PL_Z_AXIS: 
        if (zoom.zmax != TR_NO_FLOAT && zoom.zmin != TR_NO_FLOAT) 
            range = (zoom.zmax - zoom.zmin);
        break;
    }
    if (fabs(labelValue / range) < 1e-4)
        labelValue = 0;

    if (renderer && renderer->IsLogAxis (axisMap[axis]))        // don't display the log value on the axis label
        labelValue = exp10(labelValue);
    labelValue *= axis_config.Multiplier / exp10(unit_exponent);
    labelValue += axis_config.Offset;
    int width = axis_config.Width;
    int precision = axis_config.Precision;
    if (precision == 0)
        sprintf (label_text, "%*g", width, labelValue);
    else
        sprintf (label_text, "%*.*g", width, precision, labelValue);

    if (axis_config.Units.size() > 0)
    {
        strcat (label_text, " ");
        strcat (label_text, axis_config.Units.c_str());
    }
}

//
// helper function to calculate the tick spacing based on the user's input and the
// range of values displayed on the plot
double CalcTickSpacing (double range_min, double range_max, int nticks)
{
    if (range_min >= range_max || nticks <= 0)
        return 0.1;

    //
    // this algorithm is an attempt to find a rounded number to use for the tick spacing.
    // Hopefully this makes the axis labels look a bit nicer.
    // 
    // give ourselves a little range from which to pick a step value. The user may not get exactly the number
    // of ticks that they asked for, but they don't have to deal with crazy step values either
    double step_min = (range_max - range_min) / (nticks+1);
    double step_max = (range_max - range_min) / nticks;
    double step_diff = (step_max - step_min);
    //
    // round the step_max down to progressively smaller powers of 10. Pick the first
    // value that falls within the range of acceptable values.
    int exponent = (int)floor(log10(step_diff)) + 1; // our starting point for the test
    double test = 1e-9;
    while (exponent > -100)
    {  
	test = floor (step_max * exp10(-exponent)) / exp10(-exponent); // round value down to the current power of 10
	if (test >= step_min)             // if the rounded value is in the range of legal values then we are golden
	    break;
	else
	    exponent--;  // next time we round to the next smaller power of 10
    }

    // if test is smaller than 1e-9, return a much less smaller number
    if (test < 1e-9)
        return 1e-9;
    return test;
}

//
// Figure out what is going on around the edges of the plot and calculate
// how much room is left for the plot.
// Note:
// All of the numbers are "magic numbers" that were empirically determined.
// Don't fiddle with them without lots of testing on plots with different
// options!
void PlotRenderer::CalcViewPort(PLFLT &xtick, PLFLT &ytick, PLFLT &ztick)
{
    if (!m_obj || !m_pls)
          return;

    const PLFLT DEF = .02; // default buffer around the edge of the screen
    DAPlotConfig config = m_obj->GetConfig();
    DAPlotAxisConfig x_config = m_obj->GetAxisConfig(::X_PLOT_AXIS);
    DAPlotAxisConfig y_config = m_obj->GetAxisConfig(::Y_PLOT_AXIS);
    DAPlotAxisConfig z_config = m_obj->GetAxisConfig(::Z_PLOT_AXIS);
    bool plot3d = (config.Type == ::WAVEFORM_3D); // 3d plotting
    //
    // rather than using the actual dimensions of the plot area, the wxwidgets driver for plplot
    // defines a default size of 10" wide x 7.5" height. This complicates my life.
    const PLFLT CANVAS_WIDTH = 10.0 * 25.4; // default width in MM from <drivers/wxwidgets.h>
    const PLFLT CANVAS_HEIGHT = 7.5 * 25.4; // default height in MM from <drivers/wxwidgets.h>
    //
    // everything in plplot seems to be set up for a default aspect ratio of 4:3. Our 
    // aspect ratio fluctuates. So, calculate our aspect ratio and divide by the default
    // ratio of 4:3.
    PLFLT aspect = (PLFLT)m_height / (PLFLT)m_width / (CANVAS_HEIGHT / CANVAS_WIDTH);
    //
    // Calculate the amount of space needed around the plot for the legend, Title, SubTitle
    // and axis titles
    PLFLT default_mm, char_height_mm;
    plgchr( &default_mm, &char_height_mm );    // character height in MM
    PLFLT char_height = char_height_mm / CANVAS_HEIGHT; // height of a character as a fraction of the total screen height.
    PLFLT char_height_x = char_height_mm / CANVAS_WIDTH; // character height as a fraction of width used for the sideways Y axis label
    double scale = 1.0;
    //
    // Pick a font scaling factor, this is so the X labels won't overlap
    //
    // run the major tick values through the label_func to get an idea how long the resulting
    // labels will be. Size the area for the longest
    if (x_config.NumMajorTicks > 0)
    {
        int numTicks = x_config.NumMajorTicks+1;
        bool labelsOverlap = false;
        do
        {
            numTicks--; // try it with one fewer major ticks

            double XLabelWidth = 0;
            xtick = CalcTickSpacing(m_zoom.xmin, m_zoom.xmax, numTicks);
            if (xtick <= 0) return; // should never happen, but just in case
            int start = int(m_zoom.xmin / xtick) + ((m_zoom.xmin > 0.0) ? 1 : 0);
            int stop = int(m_zoom.xmax / xtick) + ((m_zoom.xmax < 0.0) ? -1 : 0);
            for (int idx = start; idx <= stop; idx++)
            {
                char sample_axis_label[80];
                PLFLT tick_value = idx * xtick;
                label_func(PL_X_AXIS, tick_value, sample_axis_label, 80, this);
                double labelWidthMM = plstrl(sample_axis_label); // label width in MM (not on our screen, but on the virtual plplot canvas of 10in x 7.5in
                                                                 // label width as a fraction of the total width of the screen
                XLabelWidth = std::max(XLabelWidth, labelWidthMM / CANVAS_WIDTH  * aspect);
            }
            double widthPerTick = .75 / numTicks; // Assume that 75% of the window is devoted to the plot
            labelsOverlap = (widthPerTick < XLabelWidth); // true if the X labels don't have enough room
        }
        while (numTicks > 0 && labelsOverlap); 
    }
    //
    // These variables are tracking the space we need to leave at the top/bottom/left/right side
    // of the plot for titles and labels and the legend.
    PLFLT topspace = DEF, bottomspace = DEF, leftspace = DEF*aspect, rightspace = DEF*aspect;

    if (!config.SubTitle.empty())          // Allocate space for plot Subtitle
        topspace += char_height * 2;

     if (!config.Title.empty())             // Allocate space for plot title
         topspace += char_height * 2;
    
    double YLabelWidth = 0;
    double YLabelChars = 0;
        //
        // run the major tick values through the label_func to get an idea how long the resulting
        // labels will be. Size the area for the longest
        if (y_config.NumMajorTicks > 0)
        {
        int numTicks = std::min (y_config.NumMajorTicks, 20); // more than 20 major ticks and the numbers start to overlap.
        ytick = CalcTickSpacing(m_zoom.ymin, m_zoom.ymax, numTicks);
        if (ytick <= 0)
            return; // should never happen, but just in case
        int start = int(m_zoom.ymin / ytick) + ((m_zoom.ymin > 0.0) ? 1 : 0);
        int stop = int(m_zoom.ymax / ytick) + ((m_zoom.ymax < 0.0) ? -1 : 0);
        for (int idx = start; idx <= stop; idx++)
        {
            char sample_axis_label[80];
            PLFLT tick_value = idx * ytick;
            label_func(PL_Y_AXIS, tick_value, sample_axis_label, 80, this);
            double labelWidthMM = plstrl(sample_axis_label); // label width in MM (not on our screen, but on the virtual plplot canvas of 10in x 7.5in
                                                             // label width as a fraction of the total width of the screen
            YLabelWidth = std::max(YLabelWidth, labelWidthMM / CANVAS_WIDTH  * aspect);
            }
            // Add the space for the labels, plus a bit of padding
            leftspace += YLabelWidth + (char_height_x * 2 * aspect); 
        }

    ztick = CalcTickSpacing(m_zoom.zmin, m_zoom.zmax, z_config.NumMajorTicks);

    if (!plot3d) // in 3d plots, the box3d command sets the axis labels
    {
        bottomspace += char_height * 2;        // Allocate space for X-axis values

        if (!x_config.Label.empty())           // Allocate space for X-axis label
            bottomspace += char_height * 2;

        if (!y_config.Label.empty())           // Allocate space for Y-axis Label
            leftspace += char_height_x * 2 * aspect;
    }
    PLFLT legend_height = 0;
    PLFLT legend_width = 0;
    //
    // position the legend
    if (!m_isThumb)
    {
        //
        // calculate the dimension of the legend (note: clears the sub-page!)
        m_legend.SetLocation (m_pls, config.Legend, aspect, legend_width, legend_height);
        // allocate space for the legend
        switch (config.Legend)
        {
        case PLOT_LEGEND_TOP:   topspace += legend_height; break;
        case PLOT_LEGEND_BOT:   bottomspace += legend_height; break;
        case PLOT_LEGEND_LEFT:  leftspace += legend_width; break;
        case PLOT_LEGEND_RIGHT: rightspace += legend_width; break;
        }
    }
    //
    // final viewport dimensions...
    m_vpxmin = leftspace;
    m_vpxmax = 1 - rightspace;
    m_vpymax = 1 - topspace;
    m_vpymin = bottomspace;

    m_pls->vpor (m_vpxmin, m_vpxmax, m_vpymin, m_vpymax); // configure the size of the plot window
    plschr(0, scale); // set the scale factor again, not sure why this is needed. Maybe the vpor command clears it?

    // Put in the titles and subtitles.
    // Them mtex function takes a wierd location parameter: 
    // 
    // "disp (PLFLT, input)
    // Position of the reference point of string, measured outwards from the specified viewport edge in units 
    // of the current character height. Use negative disp to write within the viewport."
    // 
    // So it's the number of lines away from the current plot boundary to place the label.
    // That works alright for labels in the vertical dimension (title, subtitle, x axis label), but it's
    // rather quirky in the horizontal dimension.
    // 
    if (!config.SubTitle.empty())        // Plot Subtitle
         m_pls->mtex ("t", 1.5, .5, .5, config.SubTitle.c_str());

    if (!config.Title.empty())           // Plot title
    {
        PLFLT offset = (!config.SubTitle.empty()) ? 3.5 : 1.5;
        m_pls->mtex ("t", offset, .5, .5, config.Title.c_str());
    }
    //
    // in 3d plots, the box3d command sets the axis labels
    if (!plot3d)
    {
        if (!x_config.Label.empty())         // X axis label
            m_pls->mtex ("b", 3.5, .5, .5, x_config.Label.c_str());

        if (!y_config.Label.empty())         // Y axis label
        {
            double legend = (config.Legend == PLOT_LEGEND_LEFT) ? legend_width : 0;
            // calculate the space to the left of the plot in terms of character heights
            // then subtract off 1.5 to get the position of the y title.
            double ydistance = ((leftspace - legend) / char_height_x) - (1.5 * aspect);
            m_pls->mtex ("l", ydistance, .5, .5, y_config.Label.c_str());
        }
    }
}

namespace {

    // SPR 190885
    // Adding this as a plot would cause plplot to error: FloatS1D s1d(10, 340282346638528859811704183484516925440.000 );
    // plplot gets into a bad loop if we just use nextafter() to inc/dec this value

    void adjustMinMaxWhenEqual(double & min, double & max)
    {
        min -= 1;
        max += 1;

        // If we're still the same, ie. very large doubles
        if (min == max)
        {
            double half = std::abs(min / 2);
            min -= half;
            max += half;

            // If for some crazy reason we're still equal... use 0 as our min or max
            if (min == max)
            {
                if (min > 0)
                    min = 0;
                else
                    max = 0;
            }
        }
    }
}

//
// setup the initial zoom factor based on the axis config setting and
// min / max values of the data being plotted
bool PlotRenderer::InitializeZoom(bool objectChanged)
{
    bool rval = true;
    if (!m_obj || !m_pls)
        return false;

    DAPlotAxisConfig x_config = m_obj->GetAxisConfig(::X_PLOT_AXIS);
    DAPlotAxisConfig y_config = m_obj->GetAxisConfig(::Y_PLOT_AXIS);
    DAPlotAxisConfig z_config = m_obj->GetAxisConfig(::Z_PLOT_AXIS);
    //
    // Error checking
    if (x_config.Mode == ::PLOT_NO_AUTO_SCALE && 
          (!isfinite(x_config.Min) || !isfinite(x_config.Max) || (x_config.Max < x_config.Min)))
           LogError ("X axis config specifies Don\'t Autoscale mode and a legal Min Value "
                     "and Max Value were not specified");
    if (y_config.Mode == ::PLOT_NO_AUTO_SCALE && 
          (!isfinite(y_config.Min) || !isfinite(y_config.Max) || (y_config.Max < y_config.Min)))
           LogError ("Y axis config specifies Don\'t Autoscale mode and a legal Min Value "
                     "and Max Value were not specified");
    //
    // we should have collected the min/max data by now, so we can set up the
    // initial zoom_stack if necessary.
    PLFLT padFraction = .025;
    if (m_zoom.xmin == TR_NO_FLOAT || m_zoom.xmax == TR_NO_FLOAT || 
        (objectChanged && (x_config.Mode == ::PLOT_AUTO_SCALE  || 
                           x_config.Mode == ::PLOT_NO_AUTO_SCALE )))
    {
        if (m_minmax.xmin == TR_NO_FLOAT || m_minmax.xmax == TR_NO_FLOAT)
        {
	  m_minmax.xmin = 0;
	  m_minmax.xmax = 1;
        }
        PLFLT xpad = (m_minmax.xmax - m_minmax.xmin) * padFraction;
        //
        // check for no_auto_scale and legal min/max
        if (x_config.Mode == ::PLOT_NO_AUTO_SCALE && 
            isfinite(x_config.Min) && isfinite(x_config.Max) && 
            (x_config.Max > x_config.Min))
        {
            m_zoom.xmin = (x_config.Min - x_config.Offset) / x_config.Multiplier;
            m_zoom.xmax = (x_config.Max - x_config.Offset) / x_config.Multiplier;
        }
        else
        {
            m_zoom.xmin = (m_minmax.xmin - xpad);
            m_zoom.xmax = (m_minmax.xmax + xpad);
        }
        if (m_zoom.xmin == m_zoom.xmax)
        {
            adjustMinMaxWhenEqual(m_zoom.xmin, m_zoom.xmax);
        }
    }
    if (m_zoom.ymin == TR_NO_FLOAT || m_zoom.ymax == TR_NO_FLOAT ||
        (objectChanged && (y_config.Mode == ::PLOT_AUTO_SCALE  || 
                           y_config.Mode == ::PLOT_NO_AUTO_SCALE )))
    {
        if (m_minmax.ymin == TR_NO_FLOAT || m_minmax.ymax == TR_NO_FLOAT)
        {
	  m_minmax.ymin = 0;
	  m_minmax.ymax = 1;
        }
        PLFLT ypad = (m_minmax.ymax - m_minmax.ymin) * padFraction;
        //
        // check for no_auto_scale and legal min/max
        if (y_config.Mode == ::PLOT_NO_AUTO_SCALE && 
            isfinite(y_config.Min) && isfinite(y_config.Max) && 
            (y_config.Max > y_config.Min))
        {
            m_zoom.ymin = (y_config.Min - y_config.Offset) / y_config.Multiplier;
            m_zoom.ymax = (y_config.Max - y_config.Offset) / y_config.Multiplier;
        }
        else
        {
            m_zoom.ymin = (m_minmax.ymin - ypad);
            m_zoom.ymax = (m_minmax.ymax + ypad);
        }
        if (m_zoom.ymin == m_zoom.ymax)
        {
            adjustMinMaxWhenEqual(m_zoom.ymin, m_zoom.ymax);
        }
    }
    if (m_zoom.zmin == TR_NO_FLOAT || m_zoom.zmax == TR_NO_FLOAT ||
        (objectChanged && (z_config.Mode == ::PLOT_AUTO_SCALE  || 
                           z_config.Mode == ::PLOT_NO_AUTO_SCALE )))
    {
        if (m_minmax.zmin == TR_NO_FLOAT || m_minmax.zmax == TR_NO_FLOAT)
        {
	  m_minmax.zmin = 0;
	  m_minmax.zmax = 1;
        }
        PLFLT zpad = (m_minmax.zmax - m_minmax.zmin) * padFraction;
        //
        // check for no_auto_scale and legal min/max
        if (z_config.Mode == ::PLOT_NO_AUTO_SCALE && 
            isfinite(z_config.Min) && isfinite(z_config.Max) && 
            (z_config.Max > z_config.Min))
        {
            m_zoom.zmin = (z_config.Min - z_config.Offset) / z_config.Multiplier;
            m_zoom.zmax = (z_config.Max - z_config.Offset) / z_config.Multiplier;
	      }
	    else
	      {
		m_zoom.zmin = (m_minmax.zmin - zpad);
		m_zoom.zmax = (m_minmax.zmax + zpad);
	      }
        if (m_zoom.zmin == m_zoom.zmax)
        {
            adjustMinMaxWhenEqual(m_zoom.zmin, m_zoom.zmax);
        }
    }
    return rval;
}

//
// This function sets up the window, the grids, labels, etc. Basically everything
// other than the data itself.
bool PlotRenderer::RenderPlotFrame()
{
    bool rval = true;
    if (!m_obj || !m_pls)
        return false;

    //wxDateTime dpwstart = wxDateTime::UNow();  //2-17 calc render time

    DAPlotConfig config = m_obj->GetConfig();
    //
    // background color
    PLINT rr=0, gg=0, bb=0;
    signed int bgc = config.BGColor;
    if ( bgc <= DEFAULT_COLOR ) bgc = ADD_WHITE;
    m_pls->gcol0 ( bgc, rr, gg, bb);
    m_pls->scolbg ( rr, gg, bb );

    //
    // label color
    // for a background color that is "darker"
    signed int lcolor = ADD_WHITE;  // title, subtitle, [xyz] axis label color
    // pick the compliment to the background color for the labels
    // the background color is rr,gg,bb and the data should be 0..255 
    // with this formula, black = 0.0, white = 257.549988, midpoint ought to be 129.0ish.
    m_pls->gcolbg ( rr, gg, bb );
    float intense = ( ((float) rr * 0.3 ) + ( (float) gg * .6 ) + ( (float) bb * .11 )); // intensity conversion
    if ( intense > 129.0 ) // if the background color is "lighter"
        lcolor = ADD_BLACK; // then pick black as the label color

    // For a black background, use gray for the labels (white is too bright) 148864
    if (bgc == ADD_BLACK)
        lcolor = ADD_DARKGRAY;

    m_pls->col0( lcolor ); 

    //
    // calculate major/minor ticks.
    // the ui for this is very misleading... an can result in trash when the 
    // formula used returns non-integer results.
    // NOTE: plplot does not use this setting on logarithmic axes
    DAPlotAxisConfig x_config = m_obj->GetAxisConfig(::X_PLOT_AXIS);
    DAPlotAxisConfig y_config = m_obj->GetAxisConfig(::Y_PLOT_AXIS);
    DAPlotAxisConfig z_config = m_obj->GetAxisConfig(::Z_PLOT_AXIS);

    m_pls->slabelfunc (label_func, this); // setup function for custom axis labels

    m_pls->adv(0); // advance the sub-page, i.e. clear the screen

    PLFLT xtick = 0.0, ytick = 0.0, ztick = 0.0;
    CalcViewPort(xtick, ytick, ztick); // allocate space for screen components, setup viewport, draw labels

    PLINT nxsub = ( xtick != 0 && x_config.TotalTicks > 0 ) ? x_config.TotalTicks : 0;
    PLINT nysub = ( ytick != 0 &&  y_config.TotalTicks > 0 ) ? y_config.TotalTicks : 0;
    PLINT nzsub = ( ztick != 0 &&  z_config.TotalTicks > 0 ) ? z_config.TotalTicks : 0;
    //
    // grid, border color
    signed int gcolor = ADD_DARKGRAY; //MY_GRAY;
    m_pls->col0( gcolor );
    //
    // draw the box around the plot, the ticks, the labels, etc.
    if ( m_basic_type != ::WAVEFORM_3D) // do 2d plot setup
    {
    //
    // this call tells plplot what data values are displayed within the viewport.
    m_pls->wind ( m_zoom.xmin, m_zoom.xmax, m_zoom.ymin, m_zoom.ymax );    // configure the plot coordinates
    //
        // draw box and axis labels
        wxString xoptions = "abco"; // Draws axis, bottom of frame, top of frame, custom labels
        wxString yoptions = "abcvo"; // Draws axis, left of frame, right of frame, custom labels 
 
	if ( xtick != 0.0 ) xoptions.Append ("nt"); // x major ticks
	if ( nxsub > 0 && ( xtick > 0.0 ) ) xoptions.Append ("s"); // x minor ticks
	if ( ytick != 0.0 ) yoptions.Append ("nt"); // y major ticks
 	if ( nysub > 0  && ( ytick > 0.0 ) ) yoptions.Append ("s"); // y minor ticks
        if (config.EnableVertGrid) yoptions.Append ("g"); // draw grid lines
        if (config.EnableHorizGrid) xoptions.Append ("g"); // draw grid lines
        if (IsLogAxis(X_PLOT_AXIS))
	  {
	    xoptions.Append ("l");
	    xoptions.Append ("h"); // draw a minor tick lines too
	  }
        if (IsLogAxis(Y_PLOT_AXIS))
	  {
	    yoptions.Append ("l");
	    yoptions.Append ("h"); // draw a line too
	  }
        m_pls->box  (xoptions.c_str(), xtick, nxsub, yoptions.c_str(), ytick, nysub);
    }
    else // do specific 3d setup
    {
        // w3d() Sets up a window for a three-dimensional surface plot within  
        // the currently defined two-dimensional window. The enclosing box for 
        // the surface plot defined by xmin, xmax, ymin, ymax, zmin and zmax 
        // in user-coordinate space is mapped into a box of world coordinate 
        // size basex by basey by height so that xmin maps to -basex/2, xmax 
        // maps to basex/2, ymin maps to -basey/2, ymax maps to basey/2, zmin 
        // maps to 0 and zmax maps to height. The resulting world-coordinate box 
        // is then viewed by an observer at altitude alt and azimuth az. This 
        // routine must be called before plbox3 or plot3d.
        m_pls->wind(-0.725, 0.9, -.7, 1.7); // Specify world coordinates of viewport boundaries
        m_pls->w3d( 1.0,     // basex  The x coordinate size of the world-coordinate box.
                    1.0,     // basey  The y coordinate size of the world-coordinate box.
                    1.5,     // height The z coordinate size of the world-coordinate box.
                    m_zoom.xmin,    // xmin   The minimum user x coordinate value.
                    m_zoom.xmax,    // xmax   The maximum user x coordinate value.
                    m_zoom.ymin,    // ymin   The minimum user y coordinate value.
                    m_zoom.ymax,    // ymax   The maximum user y coordinate value.
                    m_zoom.zmin,    // zmin   The minimum user z coordinate value.
                    m_zoom.zmax,    // zmax   The maximum user z coordinate value.
                    m_rtalt,   // altitude The viewing altitude in degrees above the XY plane.
                    m_rtaz     // azimuth  The viewing azimuth in degrees. When az=0, the
                  );      //    observer is looking face onto the ZX plane, and as az is 
                          //    increased, the observer moves clockwise around the box 
                          //    when viewed from above the XY plane.
        // Draw a box with axes, etc, in 3-d
        wxString xoptions = "buo";  // Draws axis at base, text label under the axis, custom labels
        wxString yoptions = "buo";  // Draws axis at base, text label under the axis, custom labels 
        wxString zoptions = "bcdvo";// Draws axis on left&right, grid lines, text label on right   

        if ( xtick != 0.0 ) xoptions.Append ("nt"); // x major ticks
        if ( nxsub > 0 && ( xtick > 0.0 ) ) xoptions.Append ("s"); // x minor ticks
        if ( ytick != 0.0 ) yoptions.Append ("nt"); // y major ticks
        if ( nysub > 0  && ( ytick > 0.0 ) ) yoptions.Append ("s"); // y minor ticks
        if ( ztick != 0.0 ) zoptions.Append ("mt"); // z major ticks
        if ( nzsub > 0  && ( ztick > 0.0 ) ) zoptions.Append ("s"); // y minor ticks

        m_pls->box3( xoptions.c_str(), x_config.Label.c_str(), xtick, nxsub,
                     yoptions.c_str(), y_config.Label.c_str(), ytick, nysub,
                     zoptions.c_str(), z_config.Label.c_str(), ztick, nzsub );
        //
        // HACK ALERT: Messing with plplot internals here.
        // plplot has a "feature" that they don't draw the grid lines on 3d plots
        // until after a mesh call. This is so they can intelligently remove occluded
        // lines in the grid. However, not only does this not work too well if you
        // call mesh more than once on the same plot, it doesn't draw the grid lines at
        // all on a scatter plot. So, I am making a dummy call to plmesh here to draw
        // in the lines initially, then I am setting an internal plplot flag which will
        // prevent the grid lines from being drawn in on later calls.

        // Note:  RM  1/28/2012
        //        Removed this code.  While the grid does not properly occlude for 
        //        multiple datasets on the same plot, it does occlude correctly
        //        (most of the time) for the first data set.  And, the 
        //        occlusion makes the 3D plot look MUCH MUCH better.  
        //        Also, the user will almost certainly be looking at multisite data one site at a time
        //        anyway, so the occulusion will again work properly for that case.  
      if (false) {
        PLINT *zbf = NULL, *zbc = NULL, *zbw = NULL;
        PLFLT *zbt = NULL;
        plP_gzback( &zbf, &zbc, &zbt, &zbw );
        *zbf = 1;          // draw the background grid on the 3d plot
        m_pls->col0( 0 );  // draw the dummy mesh in the background color
        PLFLT xmid = (m_zoom.xmin + m_zoom.xmax) / 2;
        PLFLT xstep = (m_zoom.xmax - m_zoom.xmin) / 1000;
        PLFLT ymid = (m_zoom.ymin + m_zoom.ymax) / 2;
        PLFLT ystep = (m_zoom.ymax - m_zoom.ymin) / 1000;
        PLFLT X[2] = {xmid,xmid+xstep}, Y[2] = {ymid, ymid+ystep}, **Z = NULL;
        m_pls->Alloc2dGrid (&Z, 2, 2);
        Z[0][0] = m_zoom.zmin; Z[0][1] = m_zoom.zmin; Z[1][0] = m_zoom.zmin; Z[1][1] = m_zoom.zmin;
        m_pls->mesh(X, Y, Z, 2, 2, DRAW_LINEXY );
        m_pls->Free2dGrid (Z, 2, 2);
        *zbf = 0;          // don't draw the background grid on later mesh calls
      }
    }
    return rval;
}

//
// This function renders the data for a single dataset. The function gets called
// recursively for multisite variables
bool PlotRenderer::RenderVar(wxString name, BasicVar var, int &color, const DAPlotDataConfig &plotDataConfig)
{
    bool rval = true;
    try
    {
        const UTL::SITE *sites = NULL;
        int nsites = 0;
        if (!m_pls)
            return false;

        DAPlotConfig config = m_obj->GetConfig();
        DAPlotAxisConfig x_config = m_obj->GetAxisConfig(::X_PLOT_AXIS, plotDataConfig.XAxisSetting);
        DAPlotAxisConfig y_config = m_obj->GetAxisConfig(::Y_PLOT_AXIS, plotDataConfig.YAxisSetting);
        DAPlotAxisConfig z_config = m_obj->GetAxisConfig(::Z_PLOT_AXIS, plotDataConfig.ZAxisSetting);
        //
        // if multisite var, call this function recursively for each site.
        if (GetSVSiteInfo (var, sites, nsites))
        {
            m_multiSite = true;
	    
            for (int siteIdx = 0; siteIdx < nsites; siteIdx++)
            {

                UTL::SITE site = sites[siteIdx];
                if (site <= 0 || site >= m_siteState.size())
                    continue;
                if ( m_siteState[site] ) // match this with the user selected view sites
                {
                    BasicVar siteVar;
                    GetSiteVar (var, site, siteVar);
                    wxString siteName(wxString::Format("%s[%d]", name.c_str(), site));
                    if (RenderVar (siteName, siteVar, color, plotDataConfig) == false)
                        break;
                }
                else if ( plotDataConfig.Color == -1 )
                    GetNextColor(color, config.BGColor ); // bump the color
            }
        }
        else
        {
            int legend_option = PL_LEGEND_LINE;  // values for the entry to the legend
            int legend_symbol = 1;
            int legend_color=0;
            // 
            // retrieve the data values from the BasicVar as an array of PLFLT.
            // This only works for int, unsigned and float types.
            std::vector<PLFLT> xbuf, ybuf, zbuf;
            PLFLT *xdata = NULL, *ydata = NULL, *zdata = NULL;
            bool xyData = false;

            int ndim = 0, count1 = 0, count2 = 0;
            PLFLT *data = NULL;
            if (!GetSVDataAsPlflt (var, data, ndim, count1, count2) || !data)
            {
                ostringstream errmsg;
                errmsg << name << ": is not a supported type for plotting.";
                LogError (errmsg.str());
                return rval;
            }
            
            ::PLOT_DISPLAY_TYPE type = plotDataConfig.Type;
            //
            // No basic type was specified. Pick one based on the data that was passed in
            if (m_basic_type == DEFAULT_BASIC_TYPE)
            {
                // plot type wasn't specified either, make a guess based on the data 
                if (type == ::DEFAULT_PLOT_TYPE)
                {   // 1D or pairs data
                    if ((ndim == 1) || ((ndim == 2 && (count2 == 2 || count1 == 2 || count2 == 1)))) //162708
                        m_basic_type = WAVEFORM_PLOT;
                    else // 2D data
                        m_basic_type = WAVEFORM_3D;
                }
                else // plot type was specified, use the corresponding basic plot type
                    m_basic_type = PlotTypeMap[type];
            }                                 
            //
            // switch type based on data
            if (type == ::DEFAULT_PLOT_TYPE)
            {
                if (m_basic_type == WAVEFORM_HISTOGRAM)
                    type = HISTOGRAM_PLOT;
                else if (m_basic_type == WAVEFORM_3D)
                {
                    if ((ndim == 2 && ( count1 == 3)))
                        type = ::SCATTER_3D_PLOT;
                    else
                        type = ::SURFACE_3D_PLOT;
                }
                else if (m_basic_type == WAVEFORM_PLOT)
            {
                if (ndim == 1 || (ndim == 2 && count2 == 1)) // 162708
                    type = ::LINE_PLOT;
                else if ((ndim == 2 && ( count1 == 2)))
                     type = ::PAIRS_LINE_PLOT;
                    else
                    {
                        ostringstream errmsg;
                        errmsg << name << ": two dimensional data incompatible with plot type:" << PLOT_BASIC_TYPE_Strings[m_basic_type];
                        LogError (errmsg.str());
                        return rval;
                    }
                }
                else // exception
                    throw runtime_error ("Attempted to render a non-plot type on a plot. Should never happen");
            }
            //
            // Check plot type vs data config type
            if (PlotTypeMap[type] != m_basic_type)
            {
                ostringstream errmsg;
                errmsg << name << ": " << PLOT_DISPLAY_TYPE_Strings[type] << " incompatible with plot type:" << PLOT_BASIC_TYPE_Strings[m_basic_type];
                LogError (errmsg.str());
                return rval;
            }


            int npoints = (ndim == 1) ? count1 : (count1*count2);
            //
            // Data is X/Y pairs or X/Y/Z triplets
            // This could come interleaved in a 1D array, or in a 2D array where
            // the second dimension is 2 (for XY data) or 3 (for XYZ data).
	    if (type == ::PAIRS_PLUSES_PLOT || type == ::PAIRS_CIRCLES_PLOT ||
		type == ::PAIRS_LINE_PLOT || type == ::PAIRS_LINE_PLUSES_PLOT ||
                type == ::PAIRS_LINE_CIRCLES_PLOT || type == ::SCATTER_3D_PLOT)
	      {
                int data_per_point = (type == ::SCATTER_3D_PLOT) ? 3 : 2;
                npoints = (ndim == 1) ? (count1 / data_per_point) : count2;
                if (ndim == 1)
                {
                    if (count1 % data_per_point != 0)
                    {
                        ostringstream errmsg;
                        errmsg << name << ": 1D array length must be a multiple of " << 
                              data_per_point << " for plot type: " << PLOT_DISPLAY_TYPE_Strings[type];
                        LogError (errmsg.str());
                        return rval;
                    }
                }
                else if (ndim == 2)
                {
                    if (count1 != data_per_point)
                    {
                        ostringstream errmsg;
                        errmsg << name << ": 2D array second dimension must be " << 
                              data_per_point << " for plot type: " << PLOT_DISPLAY_TYPE_Strings[type];
                        LogError (errmsg.str());
                        return rval;
                    }
                }
                else
                {
                     ostringstream errmsg;
                     errmsg << name << ": Illegal data type for plot type: " << 
                         PLOT_DISPLAY_TYPE_Strings[type];
                     LogError (errmsg.str());
                     return rval;
                 }
                SplitXYZData (data, xbuf, ybuf, zbuf, ndim, npoints, data_per_point);

                xyData = true;
            }

            if ((type != ::PAIRS_PLUSES_PLOT &&       type != ::PAIRS_CIRCLES_PLOT &&
                 type != ::PAIRS_LINE_PLOT &&         type != ::PAIRS_LINE_PLUSES_PLOT &&
                 type != ::PAIRS_LINE_CIRCLES_PLOT && type != ::SCATTER_3D_PLOT))
            {
                xdata = buffer.MakeXIndex(npoints);
            }
            else
            {
                xdata = (xbuf.size() > 0) ? &xbuf.front() : data;
            }

            if (type == SURFACE_3D_PLOT)
            {
                  ydata = buffer.MakeXIndex(npoints);
            }
            else
            {
                ydata = (ybuf.size() > 0) ? &ybuf.front() : data;
            }

            if (type == ::SCATTER_3D_PLOT || type == ::SURFACE_3D_PLOT)
            {
                zdata = (zbuf.size() > 0) ? &zbuf.front() : data;
            }
            if (config.SwapXandY)
            {
                std::swap (xdata, ydata);
            }

            bool logFailFlag = false;
            vector<PLFLT> xLogData, yLogData, zLogData;
            if (IsLogAxis(X_PLOT_AXIS))
            {
                xLogData.resize(npoints);
                transform (xdata, xdata+npoints, xLogData.begin(), myLog10);
                xdata = &xLogData.front();
            }
            if (IsLogAxis(Y_PLOT_AXIS))
            {
                yLogData.resize(npoints);
                transform (ydata, ydata+npoints, yLogData.begin(), myLog10);
                ydata = &yLogData.front();
            }
            if (IsLogAxis(Z_PLOT_AXIS))
            {
                zLogData.resize(npoints);
                transform (zdata, zdata+npoints, zLogData.begin(), myLog10);
                zdata = &zLogData.front();
            }
            // If we're taking the log of the x-axis, set the iterator to element 1
            // so as to skip the INF check for element 0, which will always be TRUE.
            // i.e.  Don't report INF at element 0 as an error to the user.  RM 2/8/2012
            vector<PLFLT>::iterator xDataBegin;
            if (xLogData.begin() == xLogData.end())
              xDataBegin = xLogData.begin();
            else
              xDataBegin = xLogData.begin()+1;

            // check for non-finite values in the log data
            if ((find_if (xDataBegin,         xLogData.end(), isInfinite) != xLogData.end()) ||
                (find_if (yLogData.begin(),   yLogData.end(), isInfinite) != yLogData.end()) ||
                (find_if (zLogData.begin(),   zLogData.end(), isInfinite) != zLogData.end()))
            {
                ostringstream errmsg;
                errmsg << name << ": values <= 0 are not valid with a logarithmic axis type.";
                LogError (errmsg.str());
            }
	    
            //wxDateTime pvstart = wxDateTime::UNow();  //2-17 calc render time

            //
            // pick a color for the plot
            int drawcolor = ( plotDataConfig.Color == -1) ? 
                            GetNextColor(color, config.BGColor ) : plotDataConfig.Color;
            legend_color = drawcolor;

            switch (type)
            {
            case ::SCATTER_PLOT:            
                if (data && ndim == 1) // 1-D plot
                {
                    legend_option = PL_LEGEND_SYMBOL;
                    legend_symbol = GetNextMarker(drawcolor);

                    RecordMinMax ( npoints, xdata, ydata );
                    Poin ( drawcolor, npoints, xdata, ydata, legend_symbol );
                    rval = true;
                }
                else
                    LogError ("SCATTER_PLOT requires S1D or M1D data."); 
                break;
            case ::LINE_PLOT:
                if (data && (ndim == 1 || (ndim == 2 && count2 == 1))) // 1-D plot 162708
                {
                    legend_option = PL_LEGEND_LINE;
                    RecordMinMax ( npoints, xdata, ydata );
                    Line ( drawcolor, npoints, xdata, ydata );
                    rval = true;
                }
                else
                    LogError ("LINE_PLOT requires S1D or M1D data."); 
                break;
            case ::LINE_SCATTER_PLOT:
                if (data && ndim == 1) // 1-D plot
                {
                    legend_option = PL_LEGEND_LINE | PL_LEGEND_SYMBOL;
                    legend_symbol = GetNextMarker(drawcolor);
                    RecordMinMax ( npoints, xdata, ydata );
                    Line ( drawcolor, npoints, xdata, ydata );
                    Poin ( drawcolor, npoints, xdata, ydata, legend_symbol );
                    rval = true;
                }
                else
                    LogError ("LINE_SCATTER_PLOT requires S1D or M1D data."); 
                break;
            case ::STEP_PLOT:               
                if (data && ndim == 1) // 1-D plot
                {
                    legend_option = PL_LEGEND_LINE;
                    RecordMinMax ( npoints, xdata, ydata );
                    vector<PLFLT> xx, yy;
                    for (int ii = 0; ii < npoints; ii++)
                    {
                        xx.push_back(xdata[ii]);
                        yy.push_back(ydata[ii]);
                        if (ii != npoints-1)
                        {
                            xx.push_back(xdata[ii+1]);
                            yy.push_back(ydata[ii]);
                        }
                    }
                    Line ( drawcolor, xx.size(), &xx.front(), &yy.front());
                    rval = true;
                }
                else
                    LogError ("Waveform type STEP_PLOT: requires S1D or M1D data."); 
                break;  
            case ::PAIRS_PLUSES_PLOT:     // plpoin(2)      
            case ::PAIRS_CIRCLES_PLOT:   // plpoin(4)       
            case ::PAIRS_LINE_PLOT:
            case ::PAIRS_LINE_PLUSES_PLOT:    
            case ::PAIRS_LINE_CIRCLES_PLOT:
                legend_option = 0;
                if (type == PAIRS_LINE_PLOT || type == PAIRS_LINE_PLUSES_PLOT || 
                    type == PAIRS_LINE_CIRCLES_PLOT )
                        legend_option |= PL_LEGEND_LINE;
                if (type == ::PAIRS_PLUSES_PLOT || type == ::PAIRS_CIRCLES_PLOT ||
                    type == ::PAIRS_LINE_PLUSES_PLOT || type == ::PAIRS_LINE_CIRCLES_PLOT)
                {
                        legend_option |= PL_LEGEND_SYMBOL;
                        legend_symbol = (type == ::PAIRS_PLUSES_PLOT ||  type == ::PAIRS_LINE_PLUSES_PLOT) ? 2 : 4;
                }

                if (npoints > 0)
                {
                    RecordMinMax ( npoints, xdata, ydata);
                    if (type == PAIRS_LINE_PLOT || type == PAIRS_LINE_PLUSES_PLOT || 
                        type == PAIRS_LINE_CIRCLES_PLOT )
                    {
                        Line (drawcolor, npoints, xdata, ydata);
                    }
                    if (type == ::PAIRS_PLUSES_PLOT || type == ::PAIRS_CIRCLES_PLOT ||
                        type == ::PAIRS_LINE_PLUSES_PLOT || type == ::PAIRS_LINE_CIRCLES_PLOT)
                    {
                        // as an optimization, remove excess 0, 0 points
                        RemoveRedundantPairs (npoints, xdata, ydata);
                        Poin ( drawcolor, npoints, xdata, ydata, legend_symbol );
                    }
                }
                else
                    LogError ("PAIRS_XXX_PLOT requires S1D or M1D data."); 
                rval = true;
                break; 
            case ::SPECTRUM_PLOT:   
                if (data && ndim == 1) // 1-D plot
                {
                    legend_option = PL_LEGEND_LINE;
                    RecordMinMax ( npoints, xdata, ydata);
                    if (config.SwapXandY)
                    {
                        vector<PLFLT> xx(npoints, MIN_VALUE); // in the render, this will be replaced with xmin
                        Join ( drawcolor, npoints, &xx.front(), ydata, xdata, ydata );
                    }
                    else
                    {
                    PLFLT miny = *std::min_element(ydata, ydata+count1);
                        vector<PLFLT> yy(npoints, MIN_VALUE); // in the render, this will be replaced with ymin
                    Join ( drawcolor, npoints, xdata, &yy.front(), xdata, ydata );
                    }
                    rval = true;
                }
                else
                    LogError ("Waveform type SPECTRUM_PLOT requires S1D or M1D data");
                break;
            case ::HISTOGRAM_PLOT:
                if (data && ndim == 1) // 1-D plot
                {
//                    legend_option = PL_LEGEND_COLOR_BOX; // this doesn't seem to work
                    legend_option = PL_LEGEND_LINE;
                    int nn = 0, bins = plotDataConfig.HistogramBinCount;
                    if (bins <= 0 || bins > 1024)
                    {
                        LogError ("Histogram bin count must be in the range 1-1024");
                        bins = 16;
                    }

                    PLFLT dmin = *min_element (data, data+npoints);
                    PLFLT dmax = *max_element (data, data+npoints);
                    PLFLT *xx = buffer.MakeXIndex(bins);
                    vector<PLFLT> yy(bins, 0.0);

                    PLFLT range = dmax - dmin;
                    PLFLT quanta = range /(PLFLT)bins;
                    int mybin = 0;

                    for ( nn=0; nn<count1; nn++) // binify y
                    {
                        mybin = ( int) ((data[nn]-dmin)/quanta); // which bin
                        if (mybin == bins) mybin--; // the max point
                        if (mybin < 0 ) mybin = 0;  // the min point
                        if (mybin >= 0 && mybin < bins )
                            yy[mybin] += 1.0;
                    }

                    // try some custom drawing...
                    val_bin(
                           bins,   // number of bins
                           xx,     // x array indexes
                           &yy.front(),     // y array bin values
                           3,      // flags to draw bars and lines 1=draw bar, 2=draw lines, 3=draw both
                           ADD_BLACK,   // line color
                           drawcolor,  // pl fill color
                           true,  // bar size, false = 1.0, true = ymax-ymin/nbins
                           dmin,  // starting value
                           quanta); // quanta for bin

                    xx = NULL;
                    rval = true;
                }
                else
                    LogError ("Waveform type HISTOGRAM_PLOT requires S1D or M1D data");

                break;
            case ::SCATTER_3D_PLOT: // "Waveform: 3D Scatter";
                {
                    if (xyData && xdata && ydata && zdata)
                    {
                        legend_option = PL_LEGEND_SYMBOL;
                        legend_symbol = 3;
                        RecordMinMax ( npoints, xdata, ydata, zdata);
                        Poin3( drawcolor, npoints, xdata, ydata, zdata, legend_symbol );
                    }
                }
            break;
            case ::SURFACE_3D_PLOT: // "Waveform: 3D Surface";
                {   // 3-D plot, with 2d data
                    // Note:  The user expects the M2D will behave as z(x,y).
                    //        But Unison packs an M2D as z(y,x) or 
                    //        or z(count2, count1) in the language below, so
                    //        we need to swap count1 and count2.
                    //        x = count2 , y = count1    RM 1/20/2012
                    if (zdata && ndim == 2)
                    {
                        legend_option = PL_LEGEND_LINE;
                        PLFLT *xx = buffer.MakeXIndex(count2);
                        PLFLT *yy = buffer.MakeXIndex(count1);

                        RecordMinMax ( count2, xx, NULL, NULL);
                        RecordMinMax ( count1, NULL, yy, NULL);
                        RecordMinMax ( npoints, NULL, NULL, zdata);
                        Mesh(drawcolor, xx, yy, zdata, count2, count1, DRAW_LINEXY );
                    }
                    else
                        LogError ("Waveform type SCATTER_3D_PLOT,SURFACE_3D_PLOT : requires S2D or M2D data");
                }
                break;
            default:                      
                wxLogError (wxT("Unknown plot type"));
            }

            m_legend.AddEntry ( name.c_str(), legend_option, legend_symbol, legend_color );
        } 
    }
    catch (std::exception &e)
    {
        wxLogError (wxString::Format ("PlotVar::%s exception", e.what()));
        rval = false;
    }
    return rval;
}

//
// utility function to track the min and max values passed in.
void PlotRenderer::RecordMinMax (int count, PLFLT *xdata, PLFLT *ydata, PLFLT *zdata)
{
    if (xdata)
    {
        PLFLT xmin = TR_NO_FLOAT, xmax = TR_NO_FLOAT;
        for (int idx = 0; idx < count; idx++)
            if (isfinite(xdata[idx]))
            {
                xmin = (xmin == TR_NO_FLOAT) ? xdata[idx] : std::min(xmin, xdata[idx]);
                xmax = (xmax == TR_NO_FLOAT) ? xdata[idx] : std::max(xmax, xdata[idx]);
            }
        m_minmax.xmin = (m_minmax.xmin == TR_NO_FLOAT) ? xmin : std::min(xmin,m_minmax.xmin);
        m_minmax.xmax = (m_minmax.xmax == TR_NO_FLOAT) ? xmax : std::max(xmax,m_minmax.xmax);
    }
    if (ydata)
    {
        PLFLT ymin = TR_NO_FLOAT, ymax = TR_NO_FLOAT;
        for (int idx = 0; idx < count; idx++)
            if (isfinite(ydata[idx]))
            {
                ymin = (ymin == TR_NO_FLOAT) ? ydata[idx] : std::min(ymin, ydata[idx]);
                ymax = (ymax == TR_NO_FLOAT) ? ydata[idx] : std::max(ymax, ydata[idx]);
            }
        m_minmax.ymin = (m_minmax.ymin == TR_NO_FLOAT) ? ymin : std::min(ymin,m_minmax.ymin);
        m_minmax.ymax = (m_minmax.ymax == TR_NO_FLOAT) ? ymax : std::max(ymax,m_minmax.ymax);
    }
    if (zdata)
    {
        PLFLT zmin = TR_NO_FLOAT, zmax = TR_NO_FLOAT;
        for (int idx = 0; idx < count; idx++)
            if (isfinite(zdata[idx]))
            {
                zmin = (zmin == TR_NO_FLOAT) ? zdata[idx] : std::min(zmin, zdata[idx]);
                zmax = (zmax == TR_NO_FLOAT) ? zdata[idx] : std::max(zmax, zdata[idx]);
            }
        m_minmax.zmin = (m_minmax.zmin == TR_NO_FLOAT) ? zmin : std::min(zmin,m_minmax.zmin);
        m_minmax.zmax = (m_minmax.zmax == TR_NO_FLOAT) ? zmax : std::max(zmax,m_minmax.zmax);
    }
}

//
// These are wrappers of the plplot calls to render data. They implement a couple
// of special functionalities. 
// First, a special mode where they just calculate min and max rather than doing 
// the actual renders.
// Second, they break up the larger data sets into multiple calls which are queued
// and executed during OnIdle events. This allows the GUI to not freeze when rendering
// large data sets.
void PlotRenderer::Line(PLINT drawcolor, int count, PLFLT *xdata, PLFLT *ydata)
{
    const int LINE_PACKET_SIZE = 300000;
    {
        for (int idx = 0; idx < count; idx += LINE_PACKET_SIZE-1)
        {
            int iteration_count = std::min ( count-idx, LINE_PACKET_SIZE);
            PlotRenderQueueEntryLine *entry = 
                new PlotRenderQueueEntryLine(m_pls, drawcolor, iteration_count, xdata+idx, ydata+idx );
            m_renderQueue.push (entry);
        }
    }
}

void PlotRenderer::Poin ( PLINT drawcolor, PLINT count, PLFLT *xdata, PLFLT *ydata, PLINT code )
{
    // rendering points is slower than lines, so group them into smaller packets
    // to keep the GUI responsive
    const int POINT_PACKET_SIZE = 15000;
    {
        for (int idx = 0; idx < count; idx += POINT_PACKET_SIZE)
        {
            int iteration_count = std::min ( count-idx, POINT_PACKET_SIZE);
            PlotRenderQueueEntryPoin *entry = 
                new PlotRenderQueueEntryPoin(m_pls, drawcolor, iteration_count, xdata+idx, ydata+idx, code );
            m_renderQueue.push (entry);
        }
    }
}

void PlotRenderer::Join ( PLINT drawcolor, PLINT count, PLFLT *xdata, PLFLT *ydata, PLFLT *xdata2, PLFLT *ydata2 )
{
    const int JOIN_PACKET_SIZE = 30000;
    {
        for (int idx = 0; idx < count; idx += JOIN_PACKET_SIZE-1)
        {
             int iteration_count = std::min ( count-idx, JOIN_PACKET_SIZE);
             PlotRenderQueueEntryJoin *entry = 
                 new PlotRenderQueueEntryJoin(m_pls, drawcolor, iteration_count, xdata+idx, ydata+idx, xdata2+idx, ydata2+idx );
             m_renderQueue.push (entry);
        }
    }
}

void PlotRenderer::Mesh( PLINT drawcolor, PLFLT *xdata, PLFLT *ydata, PLFLT *zdata, PLINT xcount, PLINT ycount, PLINT opt )
{
    // split up the mesh call by breaking it up into rows (i.e. the complete range of y)
    // rendering might be more efficient if broke it up into squares with a more equal aspect ratio,
    // but this way I can just index into the zdata array and not incur another copy of the data
    const int MESH_PACKET_SIZE = 10000;         // plot 5000 points at once
    int xstep = MESH_PACKET_SIZE / ycount;
    xstep = std::max (2, xstep);
    for (int xidx = 0; xidx < xcount; xidx += (xstep-1)) // overlap the x index ranges, 
    {                                                    //   so the mesh is connected between calls
        int xitercount = std::min (xstep, xcount-xidx);
        PlotRenderQueueEntryMesh *entry = 
            new PlotRenderQueueEntryMesh(m_pls, drawcolor, xdata+xidx, ydata, zdata+(xidx*ycount), xitercount, ycount, opt );
        m_renderQueue.push (entry);
    }
}

void PlotRenderer::Poin3( PLINT drawcolor, PLINT count, PLFLT *xdata, PLFLT *ydata, PLFLT *zdata, PLINT code )
{
    // rendering points is slower than lines, so group them into smaller packets
    // to keep the GUI responsive
    const int POINT_PACKET_SIZE = 1000;
    {
        for (int idx = 0; idx < count; idx += POINT_PACKET_SIZE)
        {
            int iteration_count = std::min ( count-idx, POINT_PACKET_SIZE);
            PlotRenderQueueEntryPoin3 *entry = 
                new PlotRenderQueueEntryPoin3(m_pls, drawcolor, iteration_count, xdata+idx, ydata+idx, zdata+idx, code );
            m_renderQueue.push (entry);
        }
    }
}

void PlotRenderer::Fill( PLINT drawcolor, PLINT count, PLINT vertices, PLFLT *xdata, PLFLT *ydata )
{
    const int FILL_PACKET_SIZE = 10000;
    {
        for (int idx = 0; idx < count; idx += FILL_PACKET_SIZE)
        {
            int iteration_count = std::min ( count-idx, FILL_PACKET_SIZE);
            int data_offset = idx * vertices;
            PlotRenderQueueEntryFill *entry = 
                new PlotRenderQueueEntryFill(m_pls, drawcolor, iteration_count, vertices, xdata+data_offset, ydata+data_offset );
            m_renderQueue.push (entry);
        }
    }
}

//
// Get a task from the render queue and process it
bool PlotRenderer::ProcessQueue()
{
    if (!m_render_in_progress)
        return false;

    wxStopWatch timer;
    wxString name("NoEntry");
    if (!RenderQueueEmpty())
    {
        size_t numEntries = m_renderQueue.size();
        PlotRenderQueueEntry *entry = m_renderQueue.front();
        if (entry)
        {
            entry->Execute(this);
            name = entry->GetName();
            delete entry;
            m_renderQueue.pop();
        }
    }
    //
    // check if we emptied the queue and 
    // finish the plot if all is complete
    CloseRenderIfCompleted();

    return (!RenderQueueEmpty());
}

void PlotRenderer::CloseRenderIfCompleted()
{
    if (m_render_in_progress && RenderQueueEmpty())
    {
        //
        // do the legend at the end so that it renders on top of the plots
        if (!m_isThumb) // don't render the legend on the thumbnail
        {
            PLFLT width, height;
            PLINT cur_strm = 0;
            plgstrm( &cur_strm );    /* get current stream */
            m_legend.RenderLegend(m_pls, width, height); 
        }
        //
        // send an event so that the other thread knows that we are done
        // Need to use ProcessEvent() here, otherwise the event gets lost 
        // in the queue with the user's mouse interaction  RM 1/19/2012
        wxCommandEvent event(wxEVT_COMMAND_TEXT_UPDATED, IDE_PLOT_RENDER_COMPLETE);
        if (m_notifyWindow)
            m_notifyWindow->ProcessEvent (event);
        m_last_render_time = m_timer.Time(); // track the time it took to render the plot

        if (m_showRenderTime)
            wxLogMessage (wxString::Format ("render of %s took %d mS", m_obj->GetName().c_str(), m_last_render_time));

        m_render_in_progress = false;
    }
    //
    // render isn't finished, update the progress indicator
    else if (m_render_in_progress && m_render_queue_size > 20)
    {
        const int RENDER_PROGRESS_RESOLUTION = 20; // increment in 20% chunks
        int percent = (m_render_queue_size - m_renderQueue.size()) * 100 / m_render_queue_size;
        int oldpercent = (m_render_queue_size - m_renderQueue.size() - 1) * 100 / m_render_queue_size;
        if (m_render_queue_size == m_renderQueue.size() || // draw the initial bar
            ((percent / RENDER_PROGRESS_RESOLUTION) != (oldpercent / RENDER_PROGRESS_RESOLUTION))) 
        {
            //
            // send an event so that the other thread knows that we are done
            wxCommandEvent event(wxEVT_COMMAND_TEXT_UPDATED, IDE_PLOT_RENDER_PROGRESS);
            event.SetInt(percent);
            if (m_notifyWindow)
                m_notifyWindow->AddPendingEvent (event);
        }
    }
}

//
// eliminate redundant 0, 0 points. This does it in place, modifying the data passed in.
void PlotRenderer::RemoveRedundantPairs (PLINT &count, PLFLT *xdata, PLFLT *ydata)
{
    bool found_one = false;
    for (int ii = 0; ii < count; ii++)
    {
        if (xdata[ii] == 0.0 && ydata[ii] == 0.0)
        {
            if (!found_one)
                found_one = true;
            else
            {
                count--;
                xdata[ii] = xdata[count];
                ydata[ii] = ydata[count];
                ii--; // repeat this index in case we copied in a 0, 0
            }
        }
    }
}

//
// take a one-dimensional array of data and split it into X / Y / Z data.
bool PlotRenderer::SplitXYZData ( PLFLT *input, vector<PLFLT> &xdata, vector<PLFLT> &ydata, vector<PLFLT> &zdata, int dim, int npoints, int data_per_point)
{
    xdata.resize(npoints);
    ydata.resize(npoints);
    if (data_per_point == 3)
        zdata.resize(npoints);

    // data is interleaved
    for (int idx = 0, input_idx = 0; idx < npoints; idx++)
    {
        xdata[idx] = input[input_idx++];
        ydata[idx] = input[input_idx++];
        if (data_per_point == 3)
            zdata[idx] = input[input_idx++];
    }
    return true;
}

void PlotRenderQueueEntry::SetColor()
{
    m_pls->col0( m_drawcolor ); 
    m_pls->wid( 0 );  // pen width
}


PlotRenderQueueEntryLine::PlotRenderQueueEntryLine (plstream *pls, PLINT drawcolor, PLINT count, PLFLT *xdata, PLFLT *ydata) :
PlotRenderQueueEntry(pls, drawcolor),
m_count(count)
{
    m_xdata.resize(count);
    memcpy (&m_xdata.front(), xdata, count*sizeof(PLFLT));
    m_ydata.resize(count);
    memcpy (&m_ydata.front(), ydata, count*sizeof(PLFLT));

}

PlotRenderQueueEntryLine::~PlotRenderQueueEntryLine() {}

void PlotRenderQueueEntryLine::Execute(PlotRenderer *renderer)
{
    SetColor();
    //zoom_stack zoom = renderer->GetZoom();
//  Plplot now handles NaN and INF by drawing blank spaces.  Allow users to take advantage of this.
    //std::replace_if (m_xdata.begin(), m_xdata.end(), isInfinite, zoom.xmin);
    //std::replace_if (m_ydata.begin(), m_ydata.end(), isInfinite, zoom.ymin);
    m_pls->line ( m_count, &m_xdata.front(), &m_ydata.front() );
}


 PlotRenderQueueEntryPoin::PlotRenderQueueEntryPoin (plstream *pls, PLINT drawcolor, PLINT count, PLFLT *xdata, PLFLT *ydata, PLINT code) :
PlotRenderQueueEntry(pls, drawcolor),
m_count(count),
m_code(code)
{
    m_xdata.resize(count);
    memcpy (&m_xdata.front(), xdata, count*sizeof(PLFLT));
    m_ydata.resize(count);
    memcpy (&m_ydata.front(), ydata, count*sizeof(PLFLT));

}

PlotRenderQueueEntryPoin::~PlotRenderQueueEntryPoin(){}

void PlotRenderQueueEntryPoin::Execute(PlotRenderer *renderer)
{
    wxStopWatch timer;
    SetColor();
    //zoom_stack zoom = renderer->GetZoom();
//  Plplot now handles NaN and INF by drawing blank spaces.  Allow users to take advantage of this.
    //std::replace_if (m_xdata.begin(), m_xdata.end(), isInfinite, zoom.xmin);
    //std::replace_if (m_ydata.begin(), m_ydata.end(), isInfinite, zoom.ymin);
    m_pls->poin ( m_count, &m_xdata.front(), &m_ydata.front(), m_code );
//    if (timer.Time() < 50 || timer.Time() > 150)
//        wxLogMessage (wxString::Format("%s:%d %ld", GetName().c_str(), m_xdata.size(), timer.Time()));
}

PlotRenderQueueEntryPoin3::PlotRenderQueueEntryPoin3 (plstream *pls, PLINT drawcolor, PLINT count, PLFLT *xdata, PLFLT *ydata, PLFLT *zdata, PLINT code) :
PlotRenderQueueEntry(pls, drawcolor),
m_count(count),
m_code(code)
{
    m_xdata.resize(count);
    memcpy (&m_xdata.front(), xdata, count*sizeof(PLFLT));
    m_ydata.resize(count);
    memcpy (&m_ydata.front(), ydata, count*sizeof(PLFLT));
    m_zdata.resize(count);
    memcpy (&m_zdata.front(), zdata, count*sizeof(PLFLT));

}

PlotRenderQueueEntryPoin3::~PlotRenderQueueEntryPoin3(){}

void PlotRenderQueueEntryPoin3::Execute(PlotRenderer *renderer)
{
    wxStopWatch timer;
    SetColor();
    zoom_stack zoom = renderer->GetZoom();
    std::replace_if (m_xdata.begin(), m_xdata.end(), isInfinite, zoom.xmin);
    std::replace_if (m_ydata.begin(), m_ydata.end(), isInfinite, zoom.ymin);
    std::replace_if (m_zdata.begin(), m_zdata.end(), isInfinite, zoom.zmin);
    m_pls->poin3 ( m_count, &m_xdata.front(), &m_ydata.front(), &m_zdata.front(), m_code );
//    if (timer.Time() < 50 || timer.Time() > 150)
//        wxLogMessage (wxString::Format("%s:%d %ld", GetName().c_str(), m_xdata.size(), timer.Time()));
}

PlotRenderQueueEntryJoin::PlotRenderQueueEntryJoin (plstream *pls, PLINT drawcolor, PLINT count, PLFLT *xdata, PLFLT *ydata, PLFLT *xdata2, PLFLT *ydata2) :
PlotRenderQueueEntry(pls, drawcolor),
m_count(count)
{
    m_xdata.resize(count);
    memcpy (&m_xdata.front(), xdata, count*sizeof(PLFLT));
    m_ydata.resize(count);
    memcpy (&m_ydata.front(), ydata, count*sizeof(PLFLT));
    m_xdata2.resize(count);
    memcpy (&m_xdata2.front(), xdata2, count*sizeof(PLFLT));
    m_ydata2.resize(count);
    memcpy (&m_ydata2.front(), ydata2, count*sizeof(PLFLT));
}

PlotRenderQueueEntryJoin::~PlotRenderQueueEntryJoin(){}

void PlotRenderQueueEntryJoin::Execute(PlotRenderer *renderer)
{
    wxStopWatch timer;
    SetColor();
    zoom_stack zoom = renderer->GetZoom();
    std::replace_if (m_xdata.begin(), m_xdata.end(), isInfinite, zoom.xmin);
    std::replace_if (m_ydata.begin(), m_ydata.end(), isInfinite, zoom.ymin);
    std::replace_if (m_xdata2.begin(), m_xdata2.end(), isInfinite, zoom.xmin);
    std::replace_if (m_ydata2.begin(), m_ydata2.end(), isInfinite, zoom.ymin);
    for (int idx = 0; idx < m_count; idx++)
        m_pls->join ( m_xdata[idx], m_ydata[idx], m_xdata2[idx], m_ydata2[idx] );
//    if (timer.Time() < 50 || timer.Time() > 150)
//        wxLogMessage (wxString::Format("%s:%d %ld", GetName().c_str(), m_xdata.size(), timer.Time()));
}

PlotRenderQueueEntryFill::PlotRenderQueueEntryFill (plstream *pls, PLINT drawcolor, PLINT count, PLINT vertices, PLFLT *xdata, PLFLT *ydata) :
PlotRenderQueueEntry(pls, drawcolor),
m_count(count),
m_vertices(vertices)

{
    m_xdata.resize(count*vertices);
    memcpy (&m_xdata.front(), xdata, count*vertices*sizeof(PLFLT));
    m_ydata.resize(count*vertices);
    memcpy (&m_ydata.front(), ydata, count*vertices*sizeof(PLFLT));
}

PlotRenderQueueEntryFill::~PlotRenderQueueEntryFill(){}

void PlotRenderQueueEntryFill::Execute(PlotRenderer *renderer)
{
    wxStopWatch timer;
    SetColor();
    //zoom_stack zoom = renderer->GetZoom();
//  Plplot now handles NaN and INF by drawing blank spaces.  Allow users to take advantage of this.
    //std::replace_if (m_xdata.begin(), m_xdata.end(), isInfinite, zoom.xmin);
    //std::replace_if (m_ydata.begin(), m_ydata.end(), isInfinite, zoom.ymin);
    for (int nn = 0; nn < m_count; nn++)
    {
        int dataOffset = nn*m_vertices;
        m_pls->fill (m_vertices, &m_xdata[dataOffset], &m_ydata[dataOffset]);
    }
//    if (timer.Time() < 50 || timer.Time() > 150)
//        wxLogMessage (wxString::Format("%s:%d %ld", GetName().c_str(), m_xdata.size(), timer.Time()));
}

PlotRenderQueueEntryMesh::PlotRenderQueueEntryMesh (plstream *pls, PLINT drawcolor, PLFLT *xdata, PLFLT *ydata, PLFLT *zdata, PLINT xcount, PLINT ycount, PLINT opt) :
PlotRenderQueueEntry(pls, drawcolor),
m_xcount(xcount),
m_ycount(ycount),
m_opt(opt)
{
    m_xdata.resize(xcount);
    memcpy (&m_xdata.front(), xdata, xcount*sizeof(PLFLT));
    m_ydata.resize(ycount);
    memcpy (&m_ydata.front(), ydata, ycount*sizeof(PLFLT));
    m_zdata.resize(xcount*ycount);
    memcpy (&m_zdata.front(), zdata, xcount*ycount*sizeof(PLFLT));
}

PlotRenderQueueEntryMesh::~PlotRenderQueueEntryMesh(){}

void PlotRenderQueueEntryMesh::Execute(PlotRenderer *renderer)
{
    wxStopWatch timer;
    PLFLT **zz = NULL;
    SetColor();
    zoom_stack zoom = renderer->GetZoom();
    std::replace_if (m_zdata.begin(), m_zdata.end(), isInfinite, zoom.zmin);
    m_pls->Alloc2dGrid (&zz, m_xcount, m_ycount);
    for (int xidx = 0; xidx < m_xcount; xidx++)
        for (int yidx = 0; yidx < m_ycount; yidx++)
            zz[xidx][yidx] = m_zdata[xidx*m_ycount+yidx];

    m_pls->mesh(&m_xdata.front(), &m_ydata.front(), zz, m_xcount, m_ycount, m_opt );
    m_pls->Free2dGrid (zz, m_xcount, m_ycount); 
//    if (timer.Time() < 50 || timer.Time() > 150)
//        wxLogMessage (wxString::Format("%s:%d %ld", GetName().c_str(), m_zdata.size(), timer.Time()));
}

