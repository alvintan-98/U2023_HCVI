////////////////////////////////////////////////////////////////////////////////////
//                                                                                //
//          Confidential and Proprietary.  Copyright 2011 by LTX-Credence         //
//                         San Jose, California.                                  //
//  Unpublished -- All Rights Reserved Under Copyright Laws Of The United States. //
//                         All Rights Reserved.                                   //
//                                                                                //
//    LTX-Credence reserves all rights, title and interest with respect to        //
//    copying, modification or the distribution of such software programs and     //
//    associated documentation.                                                   //
//                                                                                //
////////////////////////////////////////////////////////////////////////////////////
#ifndef LTX_SITE_CONTROL_HXX
#include <LtxcSiteControl.h>
#endif
#include <wx/tipwin.h>
#include <wx/arrimpl.cpp> // this is a magic incantation which must be done!
WX_DEFINE_OBJARRAY(SiteDataSourceObserverArray);
#include "guibuilder.h"  

wxString active_colors[] = {"rgb(0, 0, 0)", "rgb(200, 200, 200)", "rgb(103, 169, 156)"};
int num_active_color_list = sizeof(active_colors)/sizeof(wxString*);

wxString read_only_colors[] = {"rgb(221, 220, 202)", "rgb(184, 64, 61)", "rgb(77, 176, 84)"};
int num_ro_color_list = sizeof(read_only_colors)/sizeof(wxString*);

wxString active_menu_strings[] = { wxT("Set Viewable"), wxT("Unset Viewable"), wxT("Toggle")};
int num_active_menu_strings = sizeof(active_menu_strings)/sizeof(wxString*);




using namespace std;

// Sorry about the global function. Just don't want it multiple places and there wasn't any other
// convenient place to put it.
static bool NeedsForeground(int color_idx, bool isReadOnly)
{
  ///<  TODO Fix this hack, we need Val's intesity code to set this properly
  return (color_idx == 0 && !isReadOnly || color_idx == 1 && isReadOnly);
}

const signed int MiniSiteSheet::ID_TIP_TIMER = wxNewId();

struct SiteDisplaySetup
{
  int _min; ///< minimum number of sites this record defines
  int _max; ///< maximum number of sites this record defines
  int _cols; ///< number of columns for this range of sites
  int _row_pix; ///< number of pixels per row

  bool _uses_grid; ///< let the summary sheet show the grid
  bool _show_font; ///< when cell gets too small, don't show font
};



/// These values were empirically chosen and conform to 30 pixels by SITE_CONTROL_WIDTH pixels
SiteDisplaySetup SiteSetupTable[] =
{
  /// min, max,  cols, rows,  grid, font
    {    0,  10,    10,    1,    true, true },
    {    11, 16,    8,     2,    true, false },
    {    17, 20,    10,    2,    true, false },
    {    21, 36,    18,    2,    true, false },
    {    37, 40,    20,    2,    true, false },
    {    41, 50,    25,    2,    true, false },
    {    51, 60,    20,    3,    true, false },
    {    61, 75,    25,    3,    true, false },
    {    76, 100,   25,    4,    true, false },
    {    101, 125,  25,    5,    false, false },
    {    126, 150,  25,    6,    false, false },
    {    151, 160,  40,    4,    false, false },
    {    161, 200,  50,    4,    false, false },
    {    201, 250,  50,    5,    false, false },
    {    251, 300,  50,    6,    false, false },

    {    301, 400,  40,    10,   false, false },
    {    401, 450,  50,    9,    false, false },
    {    451, 500,  50,    10,   false, false },
    {    501, 600,  100,    6,   false, false },

    {    601, 900,  100,   9,   false, false },
    {    901, 1000, 100,  10,   false, false },
    {    1001, 1200, 200,  6,   false, false },
};
const int MaxNumberOfSiteSetups = sizeof(SiteSetupTable)/sizeof(SiteDisplaySetup);
static SiteDisplaySetup* GetSiteDisplaySetup(int site)
{
  for(int ii = 0; ii < MaxNumberOfSiteSetups; ii++)
  {
    if(site <= SiteSetupTable[ii]._max)
    {
      return &SiteSetupTable[ii];
    }
  }
  return NULL;
}

SiteDataSourceObserver::~SiteDataSourceObserver()
{
  DisconnectFromSource();
}

bool SiteDataSourceObserver::SiteIsDefined(int site) 
{
  return _dataSource && _dataSource->SiteIsDefined(site);
}
bool SiteDataSourceObserver::SiteIsActive(int site) 
{
  return _dataSource && _dataSource->SiteIsActive(site);
}
bool SiteDataSourceObserver::SiteIsViewable(int site) 
{
  return _dataSource && _dataSource->SiteIsViewable(site);
}
bool SiteDataSourceObserver::SiteIsPass(int site)  
{
  return _dataSource && _dataSource->SiteIsPass(site);
}
bool SiteDataSourceObserver::IsReadOnly()
{
  return _dataSource && _dataSource->IsReadOnly();
}
bool SiteDataSourceObserver::IsChecked(int site)
{
  return _dataSource && _dataSource->IsChecked(site);
}
bool SiteDataSourceObserver::IsAllSame()
{
  return _dataSource && _dataSource->IsAllSame();
}
bool SiteDataSourceObserver::CheckAllSame(bool updateObservers)
{
  return _dataSource && _dataSource->CheckAllSame(updateObservers);
}
void SiteDataSourceObserver::ToggleSiteS(int site, bool checkAllSame)
{
  if(_dataSource && _dataSource->SiteIsActive(site))
  {
    _dataSource->SetChecked(site, !_dataSource->IsChecked(site), checkAllSame);
  }
}
void SiteDataSourceObserver::SetChecked(int site, bool checkIt, bool checkAllSame)
{
  if(_dataSource && _dataSource->SiteIsActive(site))
  {
    _dataSource->SetChecked(site, checkIt, checkAllSame);
  }
}
SiteDataSource::SITE_STATE SiteDataSourceObserver::GetSameSiteState()
{
  if(_dataSource)
  {
    return _dataSource->GetSameSiteState();
  }
  return SiteDataSource::SITE_NOT_DEFINED;
}

SiteDataSource::SITE_STATE SiteDataSourceObserver::GetSiteState(int site)
{
  if(_dataSource)
   {
     return _dataSource->GetSiteState(site);
   }
   return SiteDataSource::SITE_NOT_DEFINED;
}
wxColor * SiteDataSourceObserver::GetColorPtr(int color_idx)
{
  if(_dataSource)
  {
    return _dataSource->GetColorPtr(color_idx);
  }
  return NULL;
}

wxColor * SiteDataSourceObserver::GetColor(int site)
{
  if(_dataSource)
  {
    return _dataSource->GetColor(site);
  }
  return NULL;
}
int SiteDataSourceObserver::GetColorIndex(SiteDataSource::SITE_STATE state)
{
  if(_dataSource)
  {
    return _dataSource->GetColorIndex(state);
  }
  return 0;
}

void SiteDataSourceObserver::ConnectToSource(SiteDataSource *datasource)
{
  if(datasource == NULL) return;
  _dataSource = datasource;
  _dataSource->_observers.Add(this);
}

void SiteDataSourceObserver::DisconnectFromSource()
{
  if(_dataSource == NULL) return;

  int num_observers = _dataSource->_observers.GetCount();
  for(int ii = 0; ii < num_observers; ii++)
  {
    SiteDataSourceObserver * ob = _dataSource->_observers[ii];
    if(ob == this)
    {
      _dataSource->_observers.Detach(ii);
      _dataSource->_observers.Shrink();
      break;
    }
  }
  _dataSource = NULL;
}

wxString SiteDataSourceObserver::GetSourceValue(int site)
{
  if(_dataSource)
  {
    return _dataSource->GetValue(site);
  }
  return wxT("?");
}
#ifdef UNUSED_IDE_LIB_CODE
void SiteDataSourceObserver::SetValue(int site, const wxString& str)
{

}
#endif // UNUSED_IDE_LIB_CODE

/**
 *  SiteDataSource - This is the default values
 * 
 * 
 *  */
wxString SiteDataSource::GetValue(int site)
{
  if(SiteIsDefined(site) &&  site != wxNOT_FOUND)
  {
    return wxString::Format("%d", site+1);
  }
  return wxEmptyString;
}

void SiteDataSource::StateChanged()
{
  int num_observers = _observers.GetCount();
  for(int ii = 0; ii < num_observers; ii++)
  {
    SiteDataSourceObserver * observer = _observers[ii];
    observer->StateChanged();
  }
}

bool SiteDataSource::CheckAllSame(bool updateObservers)
{
  int num_sites = GetNumberSites();
  SiteDataSource::SITE_STATE site_state  = SiteDataSource::SITE_NOT_DEFINED;
  int first_defined = -1;

  for(int ii = 0; ii < num_sites; ii++ )
  {
    SiteDataSource::SITE_STATE ii_state = GetSiteState(ii);

    if(ii_state != SiteDataSource::SITE_NOT_DEFINED
       && ii_state != SiteDataSource::SITE_STATE_0)
    {
       first_defined = ii;
       site_state  = (SiteDataSource::SITE_STATE)ii_state;
       break;
    }
  }

  bool allTheSame = true;
  if(first_defined >= 0)
  {
    site_state = GetSiteState(first_defined);
    for(int ii = first_defined; ii < num_sites; ii++ )
    {
      SiteDataSource::SITE_STATE ii_state = GetSiteState(ii);
      if(ii_state != SiteDataSource::SITE_NOT_DEFINED
         && ii_state != SiteDataSource::SITE_STATE_0
         && ii_state != site_state)
      {
        site_state = SiteDataSource::SITE_MIXED;
        allTheSame = false;
        break;
      }
    }
  }
  SetAllSame(allTheSame, site_state);
  if(updateObservers)
  {
    StateChanged();
  }
  return true;
}

wxColor* SiteDataSource::GetColorPtr(int color_idx)
{
  return _color_map.GetColorPtr(color_idx);
}

wxColor* SiteDataSource::GetColor(SiteDataSource::SITE_STATE state)
{
  int index = GetColorIndex(state);
  if(index != wxNOT_FOUND)
  {
    return _color_map.GetColorPtr(index);
  }
  return NULL;
}

wxColor* SiteDataSource::GetColor(int site)
{
  return GetColor(GetSiteState(site));
}

int SiteDataSource::GetColorIndex(SiteDataSource::SITE_STATE state)
{
  switch(state)
  {
    case SiteDataSource::SITE_NOT_DEFINED:
      return wxNOT_FOUND;
    case SiteDataSource::SITE_STATE_0:
      return 0;
    case SiteDataSource::SITE_STATE_1:
      return 1;
    case SiteDataSource::SITE_STATE_2:
      return 2;
    case SiteDataSource::SITE_MIXED:
      return 3;
  }
  return wxNOT_FOUND;
}

#ifdef UNUSED_IDE_LIB_CODE
void SiteDataSource::GetColorString(bool readOnlyColors, wxArrayString& colors)
{
  colors.Empty();
  if(readOnlyColors)
  {
    for(int ii = 0; ii < 3; ii++)
    {
      colors.Add(read_only_colors[ii]);
    }
  }
  else 
  {
    for(int ii = 0; ii < 3; ii++)
     {
      colors.Add(active_colors[ii]);
     }
  }
}
#endif // UNUSED_IDE_LIB_CODE

/**
 *  SiteCtrlColorMap - Color map to use
 * 
 * 
 *  */
SiteCtrlColorMap::SiteCtrlColorMap()
{
}

void SiteCtrlColorMap::SetReadOnly(bool use_ro_colors)
{
  wxArrayString tmpList(3, use_ro_colors? read_only_colors : active_colors);//use_ro_colors ? read_only_colors : active_colors);
  SetColors(tmpList);
}

void SiteCtrlColorMap::SetColors( const wxArrayString& colors)
{
  if(colors.GetCount() == 3)
  {
    _colors.clear();

    for(int which = 0; which < colors.GetCount(); which++)
    {
      wxColor * col = new wxColor(colors[which]);
      _colors.push_back(col); 
    }

    wxColor * mixed_color = new wxColor(wxT("rgb(241, 235, 123)"));
    _colors.push_back(mixed_color); 

  }
}


wxColor* SiteCtrlColorMap::GetColorPtr(int index)
{
  if(index >= 0 && index < GetCount())
  {
    return _colors[index];
  }
  return NULL;
}

/**
 *  SummaryTable - Miniature view's sheet table
 * 
 * 
 *  */
SummaryTable::SummaryTable(SiteDataSource* ds)
:  _rows(1), _cols(1), _row_pixels(10), _col_pixels(10),
 _grid_allowed(false),_show_font(false)
{
  if(ds)
  {
    int num_sites = ds->GetNumberSites();
    SiteDisplaySetup *setup = GetSiteDisplaySetup(num_sites);
    if(setup)
    {
      // this keeps the rows consistently sized, but the columns float
      _cols = num_sites < 8 ? num_sites : setup->_cols;
      _col_pixels = SITE_CONTROL_WIDTH/_cols;
      
      _rows = num_sites/_cols + ( num_sites % _cols == 0 ? 0 : 1);
      _row_pixels = SITE_CONTROL_HEIGHT/_rows;
      _grid_allowed = setup->_uses_grid;
      _show_font = setup->_show_font;
    }
  }
}


SummaryTable::~SummaryTable()
{
}

void SummaryTable::Finalize()
{
  wxSheet * sheet = GetView();
  if(sheet)
  {
    wxSize sheetSize = sheet->GetSize();
    _col_pixels = sheetSize.GetWidth()/_cols;
  }
}

#ifdef UNUSED_IDE_LIB_CODE
int SummaryTable::GetNumberSites() 
{
  MiniSiteSheet * mini_me = dynamic_cast<MiniSiteSheet*>(GetView());
  if(mini_me)
  {
    return mini_me->GetNumberSites();
  }
  return 0;
}
#endif // UNUSED_IDE_LIB_CODE

void SummaryTable::SetValue( const wxSheetCoords& coords, const wxString& )
{
  MiniSiteSheet *mini_me = dynamic_cast<MiniSiteSheet*>(GetView());
  int site = CoordsToSite(coords);
  if (site != wxNOT_FOUND && mini_me)
  {
    mini_me->SetChecked(site, !mini_me->IsChecked(site), true);
  }
}

wxString SummaryTable::GetValue( const wxSheetCoords& coords )
{
  int site = CoordsToSite(coords);
  if(GetShowFont() )
  {
    MiniSiteSheet * mini_me = dynamic_cast<MiniSiteSheet*>(GetView());
    if(mini_me)
    {
      return mini_me->GetSourceValue(site);
    }
    return wxT("?");
  }
  return wxEmptyString;
}


bool SummaryTable::IsChecked(const wxSheetCoords& coords)
{
  MiniSiteSheet * mini_me = dynamic_cast<MiniSiteSheet*>(GetView());
  int site = CoordsToSite(coords);

  if(mini_me && site != wxNOT_FOUND)
  {
    return mini_me->IsChecked(site);
  }
  return false;
}

// column wise
int SummaryTable::CoordsToSite(const wxSheetCoords& coords)
{
  if(coords.GetCol() >= 0 && coords.GetCol() < _cols
     && coords.GetRow() >= 0 && coords.GetRow() < _rows)
  {
    return (_cols * coords.GetRow()) + coords.GetCol();
  }
  return wxNOT_FOUND;
}

SiteDataSource::SITE_STATE SummaryTable::GetSiteState(int site)
{
  MiniSiteSheet * mini_me = dynamic_cast<MiniSiteSheet*>(GetView());
  if(mini_me)
  {
    return mini_me->GetSiteState(site);
  }
  return SiteDataSource::SITE_NOT_DEFINED;
}

bool SummaryTable::SiteIsDefined(int site)
{
  MiniSiteSheet * mini_me = dynamic_cast<MiniSiteSheet*>(GetView());
  return (mini_me && mini_me->SiteIsDefined(site));
}

bool SummaryTable::SiteIsActive(int site)
{
  MiniSiteSheet * mini_me = dynamic_cast<MiniSiteSheet*>(GetView());
  return (mini_me && mini_me->SiteIsActive(site));
}

bool SummaryTable::SiteIsViewable(int site)
{
  MiniSiteSheet * mini_me = dynamic_cast<MiniSiteSheet*>(GetView());
  return (mini_me && mini_me->SiteIsViewable(site));
}
bool SummaryTable::IsReadOnly()
{
  MiniSiteSheet * mini_me = dynamic_cast<MiniSiteSheet*>(GetView());
  return (mini_me && mini_me->IsReadOnly());
}

bool SummaryTable::SiteIsPass(int site)
{
  MiniSiteSheet * mini_me = dynamic_cast<MiniSiteSheet*>(GetView());
  return (mini_me && mini_me->SiteIsPass(site));
}

wxSheetCellAttr SummaryTable::GetAttr(int site )
{
  wxSheetCellAttr attr(true);
  MiniSiteSheet * mini_me = dynamic_cast<MiniSiteSheet*>(GetView());
  if(mini_me)
  {
    wxColor * color = mini_me->GetColor(site);
    if (color != NULL) attr.SetBackgroundColour(*color);
    int color_idx = mini_me->GetColorIndex(GetSiteState(site));

    if(NeedsForeground(color_idx, mini_me->IsReadOnly()))
    {
      attr.SetForegroundColour(*wxWHITE);
    }
    attr.SetReadOnly(true);
    attr.SetOverflow(false);
    attr.SetOverflowMarker(false);

    wxFont zoomFont = attr.GetFont();
    zoomFont.SetPointSize( 8 );
    attr.SetFont(zoomFont);
    attr.SetAlignment(wxALIGN_LEFT, wxALIGN_TOP);

    attr.SetRenderer(new MiniSiteRendererRefData());
    // you need this to fill in the missing attrs, unless attr gets more initialized.
    attr.SetDefaultAttr( mini_me->GetDefaultAttr(wxSheetCoords(0,0)) );
  }
  return attr;
}

wxSheetCellAttr SummaryTable::GetAttr( const wxSheetCoords& coords,wxSheetAttr_Type  )
{
  int site = CoordsToSite(coords);
  return GetAttr(site);
}


/**
 *  MiniSiteSheet - Miniature view of the sites
 * 
 * 
 *  */
const signed int MiniSiteSheet::SITE_SET_ALL= wxNewId();
const signed int MiniSiteSheet::SITE_CLEAR_ALL= wxNewId();
const signed int MiniSiteSheet::SITE_TOGGLE_ALL= wxNewId();

BEGIN_EVENT_TABLE (MiniSiteSheet, wxSheet)
EVT_TIMER       ( MiniSiteSheet::ID_TIP_TIMER, MiniSiteSheet::OnTipTimer)
EVT_SHEET_CELL_RIGHT_DOWN( wxID_ANY, MiniSiteSheet::OnCellRightDown )
EVT_MENU_RANGE (MiniSiteSheet::SITE_SET_ALL, MiniSiteSheet::SITE_TOGGLE_ALL, MiniSiteSheet::OnCommand )

END_EVENT_TABLE ()

IMPLEMENT_CLASS( MiniSiteSheet, wxSheet )


/** MiniSiteSheet contructor */
MiniSiteSheet::MiniSiteSheet(wxWindow *parent, SiteDataSource * datasource, const wxPoint& pos, const wxSize& size,signed int style)
: wxSheet(parent, wxID_ANY, pos, size, style, wxT("MiniSiteSheet")),
  m_tipper(NULL), m_tip_timer(NULL), m_lastDragCoords(-1, -1)
{

  wxSheetCellAttr attr = GetTheDefaultGridAttr();

  // so we don't see the Readonly dash
  SetCursorCellHighlightROPen(wxPen(*wxBLACK, 0, wxTRANSPARENT));
 // SetScrollBarMode(SB_NEVER);

  EnableDragRowSize( false );
  EnableDragColSize( false );
  EnableDragGridSize( false );
  
  wxSheetCellAttr attrDefault;
  attrDefault.Create();
  attrDefault.SetKind(wxSHEET_AttrDefault);
  SetDefaultAttr(wxSheetCoords(0,0), attrDefault);

  // Set the height of a row or width of a col, -1 notation for labels
  //  use height/width = -1 to autosize from the row/col labels
  //  if ignore_min_size then set the value as is
  SetRowHeight( -1, 0);
  SetColWidth( -1, 0 );

  SetTableSource(datasource);
  Finalize();

}

/** MiniSiteSheet destructor */
MiniSiteSheet::~MiniSiteSheet()
{
}

void MiniSiteSheet::OnCommand(wxCommandEvent& event)
{
  int num_sites = GetNumberSites();
  for(int site = 0; site < num_sites; site++)
  {
    if( event.GetId()==  SITE_SET_ALL || event.GetId() == SITE_CLEAR_ALL)
    {
      SetChecked(site,event.GetId() == SITE_SET_ALL, false);
    }
    else if (event.GetId() == SITE_TOGGLE_ALL)
    {
      ToggleSiteS(site, false);
    }
  }
  CheckAllSame(true);
}


void MiniSiteSheet::OnCellRightDown( wxSheetEvent& event )
{
  if(IsReadOnly()){return;}
	wxPoint point = event.GetPosition();
	// If from keyboard
	if(point.x == -1 && point.y == -1) {
		wxSize size = GetSize();
		point.x = size.x / 2;
		point.y = size.y / 2;
	}
	else {
		point = ScreenToClient(point);
	}

  wxMenu menu;
  ///<TODO Realistically, we'll have some constraints from unison
  wxMenuItem *item = menu.Append( SITE_SET_ALL, _T("Set All"));
  menu.Enable(item->GetId(),true);
  item = menu.Append( SITE_CLEAR_ALL, _T("Unset All"));
  menu.Enable(item->GetId(),true);
  item = menu.Append( SITE_TOGGLE_ALL, _T("Toggle All"));
  menu.Enable(item->GetId(),true);

  event.GetEventWindow()->PopupMenu(&menu, event.GetScrolledPosition().x, event.GetScrolledPosition().y);
}

void MiniSiteSheet::StateChanged()
{
  ClearAttrCache();
  Refresh();
}

void MiniSiteSheet::SetTableSource(SiteDataSource *data_source)
{
  DisconnectFromSource();
  ConnectToSource(data_source);

  SummaryTable* sumTable =  new SummaryTable(data_source);
  SetTable(sumTable, true);
  sumTable->Finalize(); // can do this until we have the view hooked up
  ClearAttrCache();
}

void MiniSiteSheet::Finalize()
{
  SummaryTable * sumTable = dynamic_cast<SummaryTable*>(GetTable());
  if(sumTable)
  {
    // leave the rows at a consistent height
    SetDefaultRowHeight( sumTable->GetRowPixels(), true );
    SetDefaultColWidth( sumTable->GetColPixels(), true );

    wxSize mini_size = GetSize();
    int offset = mini_size.GetWidth() - (sumTable->GetColPixels() * sumTable->GetNumberCols());

    while(offset)
    {
      for(int ii = 0; ii < sumTable->GetNumberCols() && offset > 0; ii++)
      {
        int width = GetColWidth(ii);
        SetColWidth( ii, width+1, true );
        offset--;
        int actual = GetColWidth(ii);
      }
    }
    
    for(int ii = 0; ii < sumTable->GetNumberCols(); ii++)
    {
      int width = GetColWidth(ii);
    }

    EnableGridLines(sumTable->GetGridAllowed() ? wxBOTH : 0);
    SetWindowStyle(wxBORDER_NONE);
  }
}


void MiniSiteSheet::ToggleSite(const wxSheetCoords& coords, bool checkAllSame)
{
  int site = CoordsToSite(coords);
  ToggleSiteS(site, checkAllSame);
}

void MiniSiteSheet::ToggleBlock(const wxSheetBlock& block,  bool checkAllSame)
{
  bool setIt = IsChecked(CoordsToSite(GetGridCursorCell()));

  wxArraySheetCoords arrayOfCoords = block.GetArrayCoords();
  for(int ii = 0; ii < arrayOfCoords.GetCount(); ii++)
  {
    if(arrayOfCoords[ii] != GetGridCursorCell())
    {
      SetChecked(CoordsToSite(arrayOfCoords[ii]), setIt, false);
    }
  }

  if (checkAllSame) CheckAllSame(true);
}


int MiniSiteSheet::CoordsToSite(const wxSheetCoords& coords)
{
  SummaryTable * sumTable = dynamic_cast<SummaryTable*>(GetTable());
  if(sumTable)
  {
    return(sumTable->CoordsToSite(coords));
  }
  return(wxNOT_FOUND);
}

void MiniSiteSheet::OnTipTimer(wxTimerEvent& event)
{
  if(m_tipper)
  {
    m_tipper->SetTipWindowPtr(NULL);
    m_tipper->Close();
  }
  m_tipper = new wxTipWindow(this, m_current_tip, 100, &m_tipper, &m_current_rect);
}

void MiniSiteSheet::killTipTimer()
{
  if(m_tipper)
  {
    m_tipper->SetTipWindowPtr(NULL);
    m_tipper->Close();
  }
  m_tipper = NULL;

  if(m_tip_timer)
  {
    if(m_tip_timer->IsRunning())
      m_tip_timer->Stop();

    delete m_tip_timer;
    m_tip_timer = NULL;
  }
}

void MiniSiteSheet::startTipTimer(const wxString& tip, wxRect& cellRect)
{
  // if the site number is already showing, then there is no reason to show the tip
  if(GetShowFont()){return;}

  m_current_tip = tip;
  m_current_rect = cellRect;

  if(!m_tip_timer)
    m_tip_timer = new wxTimer(this, MiniSiteSheet::ID_TIP_TIMER);

  if(!m_tip_timer->IsRunning())
    m_tip_timer->Start(10, true); // one shot
}

void MiniSiteSheet::UpdateToolTipHandler(wxMouseEvent& event, bool killTimer)
{
  int x, y;
  wxPoint mousePos = event.GetPosition();
  CalcUnscrolledPosition( mousePos.x, mousePos.y, &x, &y );
  wxSheetCoords coords(XYToGridCell( x, y ));
  if(killTimer)
  {
    killTipTimer();
  }
  else
  {
    if(GetShowFont())
    {
      // if the site number is already being shown, then there is no need to show the tip
      return;
    }
    static int last_Row = -1, last_Col = -1;
    wxSize cellSize = GetCellSize(coords);

    int eventX = event.GetX();
    int eventY = event.GetY();  
    ClientToScreen(&eventX, &eventY);

    wxRect cellRect(eventX, eventY, cellSize.GetHeight(), cellSize.GetWidth());

    SummaryTable* sumTable = dynamic_cast<SummaryTable*>(GetTable());
    if(sumTable == NULL){
      return;
    }

    // get the cell and see what's in it
    int site = sumTable->CoordsToSite(coords);
    wxString tip = wxString::Format(wxT("Site %d\n"), site+1);
    if(!SiteIsDefined(site)){
      tip += wxT("Not Defined");
    }
    else if (IsReadOnly())
    {
      tip += SiteIsActive(site) ? SiteIsPass(site) ? wxT("Passed") : wxT("Failed") : wxT("No Test");
    }
    else
    {
      tip += SiteIsActive(site) ? SiteIsViewable(site) ? wxT("Viewable") : wxT("Not Viewable") :  wxT("Not Active");
    }
    // now they move again so pop it up again.
    if(last_Row != coords.GetRow() || last_Col != coords.GetCol() ||
       (( m_tip_timer == NULL || !m_tip_timer->IsRunning()) && m_tipper == NULL))
    {
      killTipTimer();
      if(!tip.IsEmpty())
      {
        startTipTimer(tip, cellRect);
      }
    }
    last_Row = coords.GetRow();
    last_Col = coords.GetCol();
    // if the tip timer went NULL, then restart it. This happens when we've dismissed the timer for some reason
  }
}


bool MiniSiteSheet::GetShowFont()
{
  SummaryTable * sumTable = dynamic_cast<SummaryTable*>(GetTable());
  if(sumTable)
  {
    return sumTable->GetShowFont();
  }
  return false;
}

 
#define MOUSE_HYSTERIA 2  // 139768 was 4

void MiniSiteSheet::ProcessGridCellMouseEvent( wxMouseEvent& event )
{
  int x, y;
  m_mousePos = event.GetPosition();
  CalcUnscrolledPosition( m_mousePos.x, m_mousePos.y, &x, &y );
  wxSheetCoords coords(XYToGridCell( x, y ));

  //wxPrintf("Mouse %d %d, %d %d\n", x, y, m_mousePos.x, m_mousePos.y);

  // VZ: if we do this, the mode is reset to WXSHEET_CURSOR_SELECT_CELL
  //     immediately after it becomes WXSHEET_CURSOR_RESIZE_ROW/COL under wxGTK

//////////////////////////////////////////////////////////////////////////////////
/////////////////      E N T E R I N G   A N D   L E A V I N G  //////////////////
//////////////////////////////////////////////////////////////////////////////////
  if( event.Entering() || event.Leaving() )
  {
    if(event.Leaving())
    {
      if (!GetShowFont()) // 139768 no spam
	UpdateToolTipHandler(event, true );
    }
    if( !HasMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL) )
      SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);
    //m_gridWin->SetCursor( *wxSTANDARD_CURSOR );

    return;
  }
//////////////////////////////////////////////////////////////////////////////////
///////////////////////////////// D R A G G I N G ////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////
  if( event.Dragging() && event.LeftIsDown() && GetShowFont())
  {
    // Don't start doing anything until the mouse has been dragged at
    // least 3 pixels in any direction...
    if(!m_isDragging)
    {
      SetCaptureWindow(m_gridWin);

      if(m_startDragPos == wxDefaultPosition)
      {
        m_startDragPos = m_mousePos;
        return;
      }
      if((abs(m_startDragPos.x - m_mousePos.x) < MOUSE_HYSTERIA) &&
         (abs(m_startDragPos.y - m_mousePos.y) < MOUSE_HYSTERIA))
        return;
    }

    m_isDragging = true;
    if( HasMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL) )
    {      
      ///< TODO: At this point we want to toggle anything we run across.
      if( ContainsGridCell(GetSelectingAnchor()) && ContainsGridCell(coords) &&
          !HasSelectionMode(wxSHEET_SelectNone) && m_lastDragCoords != coords )
      {
        if(HasSelectionMode(wxSHEET_SelectSingle))
          HighlightSelectingBlock( GetSelectingAnchor(), GetSelectingAnchor());
        else
        {
          HighlightSelectingBlock( GetSelectingAnchor(), coords );
          ToggleSiteS(CoordsToSite(coords), true);
          m_lastDragCoords = coords;
        }
      }
    }
    return;
  }

  StopMouseTimer();
  SetCaptureWindow(NULL);
  m_isDragging = false;
  m_startDragPos = wxDefaultPosition;


//////////////////////////////////////////////////////////////////////////////////
//////////////////////        L E F T   D O W N         //////////////////////////
//////////////////////////////////////////////////////////////////////////////////
  if( event.LeftDown() && ContainsGridCell(coords) )
  {
    if( SendEvent(wxEVT_SHEET_CELL_LEFT_DOWN, coords, &event) == EVT_SKIPPED)
    {
      m_lastDragCoords = coords;
      if( event.ShiftDown() )
      {
        wxSheetBlock block(GetGridCursorCell(), coords);
        block = FixSelectionBlock(block);

        if(!HasSelectionMode(wxSHEET_SelectNone|wxSHEET_SelectSingle) &&
           SendRangeSelectEvent(wxEVT_SHEET_RANGE_SELECTING,
                                block, true, true, &event) != EVT_VETOED)
        {
          if(GetShowFont())
          {
            ToggleBlock(block, true);
          }
          else
          {
            LTXCSiteControl * siteControl = dynamic_cast<LTXCSiteControl*>(GetParent());
            if(siteControl)
            {
             siteControl->ShowSitesDialog();
            }
          }
        }
      }
      else if( m_dragRowOrCol < 0 ) //(XToEdgeOfGridCol(x) < 0) && (YToEdgeOfGridRow(y) < 0) )
      {
        MakeCellVisible( coords );

        if( !ContainsGridCell(GetSelectingAnchor()) )
          SetSelectingAnchor(coords);

        if(GetGridCursorCell() == coords)
            m_waitForSlowClick = true;

          if (SiteIsDefined(CoordsToSite(coords)))
          {
            SetGridCursorCell( coords );
          }

          ///< Do the cell toggle here if allowed, else pop the site dialog
          if(GetShowFont())
          {
            ToggleSite(coords, true);
          }
          else
          {
            LTXCSiteControl * siteControl = dynamic_cast<LTXCSiteControl*>(GetParent());
            if(siteControl)
            {
             siteControl->ShowSitesDialog();
            }
          }
        }
      }
    }

//////////////////////////////////////////////////////////////////////////////////
/////////////////////    L E F T    D O U B L E   C L I C K      /////////////////
//////////////////////////////////////////////////////////////////////////////////
  else if( event.LeftDClick() && ContainsGridCell(coords) )
  {
    int row = YToEdgeOfGridRow(y);
    int col = XToEdgeOfGridCol(x);
    if( row < 0 && col < 0  &&
        (SendEvent(wxEVT_SHEET_CELL_LEFT_DCLICK, coords, &event) == EVT_SKIPPED))
    {
      if((coords == GetGridCursorCell()) && CanEnableCellControl(GetGridCursorCell()))
      {
        ClearSelection(true);
        EnableCellEditControl(GetGridCursorCell());
        if( IsCellEditControlCreated() )
          GetSheetRefData()->m_cellEditor.StartingClick(event);

        m_waitForSlowClick = false;
      }
    }
    else if(row >= 0 && col < 0)
    {
      // adjust row height depending on label text
      if(CanDragRowSize())
        AutoSizeRowLabelHeight( row );

      SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);
      m_dragLastPos  = -1;
    }
    else if(col >= 0 && row < 0)
    {
      // adjust col width depending on label text
      if(CanDragColSize())
      {  
        AutoSizeCol( col, false );
        SendCellSizeEvent( wxEVT_SHEET_COL_SIZED, wxSheetCoords(-1, m_dragRowOrCol),
                           GetColWidth(m_dragRowOrCol), &event );
      }

      SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);
      m_dragLastPos  = -1;
    }
  }
//////////////////////////////////////////////////////////////////////////////////
//////////////////////////       L E F T    U P       ////////////////////////////
//////////////////////////////////////////////////////////////////////////////////
  else if( event.LeftUp() )
  {
    StopMouseTimer();
    SetCaptureWindow(NULL);
    m_lastDragCoords = wxSheetCoords(-1, -1);

    if( HasMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL) )
    {
      if((coords == GetGridCursorCell()) && m_waitForSlowClick &&
         CanEnableCellControl(GetGridCursorCell()))
      {
        ClearSelection(true);
        EnableCellEditControl(GetGridCursorCell());
        if( IsCellEditControlCreated() )
          GetSheetRefData()->m_cellEditor.StartingClick(event);

        m_waitForSlowClick = false;
      }
      else if( !GetSelectingBlock().IsEmpty() )
      {
        if(!HasSelectionMode(wxSHEET_SelectNone) &&
           SendRangeSelectEvent(wxEVT_SHEET_RANGE_SELECTING,
                                GetSelectingBlock(), true, true, &event) != EVT_VETOED)
        {
          SelectBlock(GetSelectingBlock(), true, true);
          SetSelectingBlock(wxNullSheetBlock);
        }
      }
    }
    else if( HasMouseCursorMode(WXSHEET_CURSOR_RESIZE_ROW) )
    {
      // Note: send event *after* doing default processing in this case
      if(DoEndDragResizeRowCol())
        SendCellSizeEvent( wxEVT_SHEET_ROW_SIZED, wxSheetCoords(m_dragRowOrCol, -1),
                           GetRowHeight(m_dragRowOrCol), &event );

      SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);
    }
    else if( HasMouseCursorMode(WXSHEET_CURSOR_RESIZE_COL) )
    {
      // Note: send event *after* doing default processing in this case
      if(DoEndDragResizeRowCol())
        SendCellSizeEvent( wxEVT_SHEET_COL_SIZED, wxSheetCoords(-1, m_dragRowOrCol),
                           GetColWidth(m_dragRowOrCol), &event );

      SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);
    }

    // Show edit control, if it has been hidden for drag-shrinking.
    if(IsCellEditControlCreated() && !IsCellEditControlShown())
      ShowCellEditControl();

    if(!m_keySelecting)
      SetSelectingAnchor(wxNullSheetCoords);

    m_dragLastPos = -1;

    // send after default processing, they can use own evt handler
    SendEvent(wxEVT_SHEET_CELL_LEFT_UP, coords, &event);
  }
//////////////////////////////////////////////////////////////////////////////////
//////////////////////////     R I G H T    D O W N   ////////////////////////////
//////////////////////////////////////////////////////////////////////////////////

  else if( event.RightDown() && ContainsGridCell(coords) )
  {
    if(IsCellEditControlCreated())
      DisableCellEditControl(true);

    if(SendEvent(wxEVT_SHEET_CELL_RIGHT_DOWN, coords, &event) == EVT_SKIPPED)
    {
      // no default action at the moment



      // coords is where the CONTEXT menu was popped up, not where the cursor cell is.

      wxSheetSelection * sel = GetSelection();
      if(!IsCellSelected(coords))
      {
        SelectCell( coords, true );
      }


    }
  }

//////////////////////////////////////////////////////////////////////////////////
////////////////////    R I G H T   D O U B L E   C L I C K      /////////////////
//////////////////////////////////////////////////////////////////////////////////

  else if( event.RightDClick() && ContainsGridCell(coords) )
  {
    if(IsCellEditControlCreated())
      DisableCellEditControl(true);

    if(SendEvent(wxEVT_SHEET_CELL_RIGHT_DCLICK, coords, &event) == EVT_SKIPPED)
    {
      // no default action at the moment
    }
  }
//////////////////////////////////////////////////////////////////////////////////
//////////////////////////      R I G H T    U P      ////////////////////////////
//////////////////////////////////////////////////////////////////////////////////

  else if( event.RightUp() && ContainsGridCell(coords) )
  {
    if(IsCellEditControlCreated())
      DisableCellEditControl(true);

    if(SendEvent(wxEVT_SHEET_CELL_RIGHT_UP, coords, &event) == EVT_SKIPPED)
    {
      // no default action at the moment
    }
  }
//////////////////////////////////////////////////////////////////////////////////
////////////////////////////       M O V I N G      //////////////////////////////
//////////////////////////////////////////////////////////////////////////////////

  else if( event.Moving() && !event.IsButton() )
  {
    if( (coords.GetRow() < 0) || (coords.GetCol() < 0) )
    {
      // out of grid cell area
      SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);

      return;
    }

    if ( !GetShowFont() ) // 139768 dont spam and dis the sweep!
      UpdateToolTipHandler( event, GetMouseCursorMode() != WXSHEET_CURSOR_SELECT_CELL);
    
    if(!HasMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL) )
    {
      SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);
    }
  }
}

wxPoint origPoint = wxDefaultPosition;

/**
 *  SitesDialog - The Controls sub window.
 *  */
IMPLEMENT_DYNAMIC_CLASS(SitesDialog,wxDialog)
BEGIN_EVENT_TABLE(SitesDialog, wxDialog)
EVT_SHOW(SitesDialog::OnShow)
EVT_CLOSE(SitesDialog::OnClose)
END_EVENT_TABLE()

SitesDialog::SitesDialog(LTXCSiteControl *parent, wxWindowID id, const wxString& title, SiteDataSource* data_source, const wxPoint& pos,
             const wxSize& size, signed int style,const wxString& name )
:wxDialog(NULL, id, title, pos, wxDefaultSize, wxCAPTION | wxCLOSE_BOX |wxRESIZE_BORDER, name), m_sites_sheet(NULL)
{
  m_sites_sheet = new SitesSheet(this, this, wxID_ANY, data_source, pos);

  wxGuiBuilder gbf("H{ %w.1a+,1 $1+,1}");
  gbf << wxGbWindowStub( 1, m_sites_sheet );  // Subsitute in the combo widget

  if( gbf.Build(this, wxID_ANY)) // make the dialog appear, if built properly
  {
    SetSizer( gbf.GetSizer()); // install sizer into dialog box at declared dialog box size    
  }

  wxSize sheetSize = m_sites_sheet->GetSize();
  sheetSize = wxSize(sheetSize.GetWidth() + 2, sheetSize.GetHeight() + 2);
  SetSize(sheetSize);
}


void SitesDialog::OnClose(wxCloseEvent& event)
{
  Show(false);
}

SitesDialog::SitesDialog()
{

}

void SitesDialog::Reshape()
{
  if(m_sites_sheet)
   {
     m_sites_sheet->Reshape();
   }
}
void SitesDialog::OnShow(wxShowEvent& event)
{
  if(event.GetShow())
  {
    if(m_sites_sheet)
    {
      m_sites_sheet->ClearSelection();
    }
    Reshape();
  }
}

/**
 *  SitesSheet - The sheet inside the site display
 * 
 * 
 *  */
const signed int SitesSheet::SITE_SET_SELECTED= wxNewId();
const signed int SitesSheet::SITE_CLEAR_SELECTED= wxNewId();
const signed int SitesSheet::SITE_TOGGLE_SELECTED= wxNewId();

BEGIN_EVENT_TABLE (SitesSheet, wxSheet)
EVT_SIZE(SitesSheet::OnSize)
EVT_SHEET_CELL_RIGHT_DOWN( wxID_ANY, SitesSheet::OnCellRightDown )
EVT_SHEET_LABEL_RIGHT_DOWN(wxID_ANY, SitesSheet::OnLabelRightDown )
EVT_SHEET_LABEL_LEFT_DOWN(wxID_ANY, SitesSheet::OnLabelLeftDown )

EVT_MENU_RANGE (SitesSheet::SITE_SET_SELECTED, SitesSheet::SITE_TOGGLE_SELECTED, SitesSheet::OnCommand )
END_EVENT_TABLE ()

IMPLEMENT_CLASS( SitesSheet, wxSheet )
#define SITE_COL_WIDTH 34
#define SITE_ROW_HEIGHT 24

SitesSheet::SitesSheet(wxWindow * parent, SitesDialog *dlog, wxWindowID id, 
                       SiteDataSource * datasource, const wxPoint& pos, const wxString& name)
: wxSheet(parent, id,pos,wxDefaultSize,wxWANTS_CHARS, name), _parent_dlog(dlog), m_lastDragCoords(-1,-1)
{
  ConnectToSource(datasource);

  DisableDragRowSize();
  DisableDragColSize();
  DisableDragGridSize();
  SetScrollBarMode(SB_HORIZ_NEVER);

  // so we don't see the Readonly dash
  SetCursorCellHighlightROPen(wxPen(*wxBLACK, 0, wxTRANSPARENT));

  // cell size is going to be fixed
  SetDefaultRowHeight( SITE_ROW_HEIGHT, true );
  SetDefaultColWidth( SITE_COL_WIDTH, true );

  // Set the height of a row or width of a col, -1 notation for labels
  //  use height/width = -1 to autosize from the row/col labels
  //  if ignore_min_size then set the value as is
  SetRowHeight( -1, getRowHeadingHeight());
  SetColWidth( -1, getColHeadingWidth() );

  int num_sites = GetNumberSites() > 0 ? GetNumberSites() : MIN_DEFINED_SITES;
  int max_cols = getDefaultColumnWrap(num_sites);
  int max_rows = getNumberOfRows(max_cols);

  SetTable(new SitesTable(max_rows, max_cols), true);
  wxSize defaultSize = GetDefaultSize();
  SetSize(defaultSize);
  SetClientSize(defaultSize);
}


void SitesSheet::OnSize(wxSizeEvent& event)
{
  static bool resizing = false;

  if(resizing == false && IsShown())
  {
    resizing = true;
    Reshape();
    resizing = false;
  }
  event.Skip();// pretend we didn't process this
}

void SitesSheet::OnCommand(wxCommandEvent& event)
{
  wxSheetSelection* selection = GetSelection();
  if(HasSelection() && selection)
  {
    wxSheetSelectionIterator selectionIter( *selection );
    wxSheetSelectionIterGet_Type cellType = wxSHEET_SELITER_GET_LEFTTOP;
    while(cellType != wxSHEET_SELITER_GET_END)
    {
      wxSheetCoords coords;
      cellType = selectionIter.GetNext(coords);

      if(cellType != wxSHEET_SELITER_GET_END && coords.GetCol() < GetNumberCols())
      { 
        int site = CoordsToSite(coords);

        if( event.GetId()==  SITE_SET_SELECTED || event.GetId() == SITE_CLEAR_SELECTED)
        {
          SetChecked(site,event.GetId() == SITE_SET_SELECTED, false);
        }
        else if (event.GetId() == SITE_TOGGLE_SELECTED)
        {
          ToggleSiteS(site, false);
        }
      }
    }
  }
  else  // must be working off of the cursor cell
  {
    
    int site = CoordsToSite(GetGridCursorCell());

    if( event.GetId()==  SITE_SET_SELECTED || event.GetId() == SITE_CLEAR_SELECTED)
    {
      SetChecked(site,event.GetId() == SITE_SET_SELECTED, false);
    }
    else if (event.GetId() == SITE_TOGGLE_SELECTED)
    {
      ToggleSiteS(site, false);
    }
  }
  CheckAllSame(true);
  ClearSelection();
}


void SitesSheet::OnLabelLeftDown( wxSheetEvent& event )
{
  if(IsReadOnly()){event.Veto();}
  else event.Skip();
}



void SitesSheet::OnLabelRightDown( wxSheetEvent& event )
{
  if(IsReadOnly()){return;}

	wxPoint point = event.GetPosition();
	// If from keyboard
	if(point.x == -1 && point.y == -1) {
		wxSize size = GetSize();
		point.x = size.x / 2;
		point.y = size.y / 2;
	}
	else {
		point = ScreenToClient(point);
	}

  if(!HasSelection())
  {
    if (event.GetRow() == -1 && event.GetCol() == -1)
    {
      SelectAll(false);
    }
    else if(event.GetRow() != -1)
    {
      SelectRow(event.GetRow(), false);
    }
    else if(event.GetCol() != 1)
    {
      SelectCol(event.GetCol(), false);
    }
  }


  wxMenu menu;
  ///<TODO Realistically, we'll have some constraints from unison
  wxMenuItem *item = menu.Append( SITE_SET_SELECTED, active_menu_strings[0]);
  menu.Enable(item->GetId(),true);
  item = menu.Append( SITE_CLEAR_SELECTED, active_menu_strings[1]);
  menu.Enable(item->GetId(),true);
  item = menu.Append( SITE_TOGGLE_SELECTED, active_menu_strings[2]);
  menu.Enable(item->GetId(),true);

  event.GetEventWindow()->PopupMenu(&menu, event.GetScrolledPosition().x, event.GetScrolledPosition().y);
}

void SitesSheet::OnCellRightDown( wxSheetEvent& event )
{
  if(IsReadOnly()){return;}

	wxPoint point = event.GetPosition();
	// If from keyboard
	if(point.x == -1 && point.y == -1) {
		wxSize size = GetSize();
		point.x = size.x / 2;
		point.y = size.y / 2;
	}
	else {
		point = ScreenToClient(point);
	}

  if(!HasSelection())
  {
    SetGridCursorCell(event.GetCoords());
  }
  wxMenu menu;
  ///<TODO Realistically, we'll have some constraints from unison
  wxMenuItem *item = menu.Append( SITE_SET_SELECTED, active_menu_strings[0]);
  menu.Enable(item->GetId(),true);
  item = menu.Append( SITE_CLEAR_SELECTED, active_menu_strings[1]);
  menu.Enable(item->GetId(),true);
  item = menu.Append( SITE_TOGGLE_SELECTED, active_menu_strings[2]);
  menu.Enable(item->GetId(),true);

  event.GetEventWindow()->PopupMenu(&menu, event.GetScrolledPosition().x, event.GetScrolledPosition().y);
}

int SitesSheet::CoordsToSite(const wxSheetCoords& coords)
{
  SitesTable * sitesTable = dynamic_cast<SitesTable*>(GetTable());
  if(sitesTable)
  {
    return sitesTable->CoordsToSite(coords);
  }
  return wxNOT_FOUND;
}

void SitesSheet::ToggleSite(const wxSheetCoords& coords, bool checkAllSame)
{
  int site = CoordsToSite(coords);
  ToggleSiteS(site, checkAllSame);
}

int SitesSheet::getDefaultColumnWrap(int num_sites)
{
  if (num_sites < 8)
  {
    return num_sites;
  }
  else if (num_sites < 32)
  {
    return 8;
  }
  else 
    return 16;
}

int SitesSheet::getNumberOfRows(int num_cols)
{
  int num_sites = GetNumberSites() > 0 ? GetNumberSites() : MIN_DEFINED_SITES;
  int max_rows = num_sites/num_cols;
  max_rows += (num_sites % num_cols) != 0 ? 1 : 0;
  return max_rows < 1 ? 1 : max_rows;
} 

wxSize SitesSheet::GetDefaultSize()
{
  // the default size is the size that would be used for the default column wrap
  int num_sites = GetNumberSites() > 0 ? GetNumberSites() : MIN_DEFINED_SITES;
  int max_cols = getDefaultColumnWrap(num_sites);

  return wxSize(max_cols * GetColWidth(0) + GetRowLabelWidth(), getNumberOfRows(max_cols) * GetRowHeight(0) + GetColLabelHeight());
}


void SitesSheet::Reshape()
{
  wxSize sheetSize = GetClientSize();
  int sheetWidth = sheetSize.GetWidth() - GetRowLabelWidth();
  int max_cols = sheetWidth/GetColWidth(0);
  int num_sites = GetNumberSites() > 0 ? GetNumberSites() : MIN_DEFINED_SITES;

  if(max_cols < 2){max_cols = 2;} // if the user shrinks to 0 we'll crash due to div by 0
  max_cols = num_sites < max_cols ? num_sites : max_cols;

  int max_rows = getNumberOfRows(max_cols);
  int height = max_rows *  GetRowHeight(0) + GetColLabelHeight();
  if(height > sheetSize.GetHeight())
  {
    // then there will be a scrollbar so start over
    int  sb_width  = m_vertScrollBar->GetSize().x;
    sheetWidth -= sb_width; ///< TODO this is defined in wxsheet somewhere
    max_cols = sheetWidth/GetColWidth(0);
    if(max_cols < 2){max_cols = 2;} // if the user shrinks to 0 we'll crash due to div by 0
    max_rows = getNumberOfRows(max_cols);
  }
  SitesTable * sitesTable = dynamic_cast<SitesTable*>(GetTable());
  if(sitesTable && SetNumberCells(max_rows, max_cols))
  {
    sitesTable->SetNumberOfCells(max_rows, max_cols);
  }
}

void SitesSheet::StateChanged()
{
  ClearAttrCache();
  Refresh();
}

void SitesSheet::ProcessGridCellMouseEvent( wxMouseEvent& event )
{
  int x, y;
  m_mousePos = event.GetPosition();
  CalcUnscrolledPosition( m_mousePos.x, m_mousePos.y, &x, &y );
  wxSheetCoords coords(XYToGridCell( x, y ));
  m_dragRowOrCol = -1; // we don't allow row or column dragging in this, so don't listen to their broken code

  //wxPrintf("Mouse %d %d, %d %d\n", x, y, m_mousePos.x, m_mousePos.y);

  // VZ: if we do this, the mode is reset to WXSHEET_CURSOR_SELECT_CELL
  //     immediately after it becomes WXSHEET_CURSOR_RESIZE_ROW/COL under wxGTK

//////////////////////////////////////////////////////////////////////////////////
/////////////////      E N T E R I N G   A N D   L E A V I N G  //////////////////
//////////////////////////////////////////////////////////////////////////////////
  if( event.Entering() || event.Leaving() )
  {
    if( !HasMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL) )
      SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);
    //m_gridWin->SetCursor( *wxSTANDARD_CURSOR );
    return;
  }
//////////////////////////////////////////////////////////////////////////////////
///////////////////////////////// D R A G G I N G ////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////
  if( event.Dragging() && event.LeftIsDown())
  {
    // Don't start doing anything until the mouse has been dragged at
    // least 3 pixels in any direction...
    if(!m_isDragging)
    {
      SetCaptureWindow(m_gridWin);

      if(m_startDragPos == wxDefaultPosition)
      {
        m_startDragPos = m_mousePos;
        return;
      }
      if((abs(m_startDragPos.x - m_mousePos.x) < 4) &&
         (abs(m_startDragPos.y - m_mousePos.y) < 4))
        return;
    }

    m_isDragging = true;
    if( HasMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL) )
    {      
      ///< TODO: At this point we want to toggle anything we run across.
      if( ContainsGridCell(GetSelectingAnchor()) && ContainsGridCell(coords) &&
          !HasSelectionMode(wxSHEET_SelectNone) && m_lastDragCoords != coords )
      {
          ToggleSiteS(CoordsToSite(coords), true);
          m_lastDragCoords = coords;
      }
    }
    return;
  }

  StopMouseTimer();
  SetCaptureWindow(NULL);
  m_isDragging = false;
  m_startDragPos = wxDefaultPosition;


//////////////////////////////////////////////////////////////////////////////////
//////////////////////        L E F T   D O W N         //////////////////////////
//////////////////////////////////////////////////////////////////////////////////
  if( event.LeftDown() && ContainsGridCell(coords) )
  {
    if( SendEvent(wxEVT_SHEET_CELL_LEFT_DOWN, coords, &event) == EVT_SKIPPED)
    {
      m_lastDragCoords = coords;
      if( event.ShiftDown() )
      {
        wxSheetBlock block(GetGridCursorCell(), coords);
        block = FixSelectionBlock(block);

        if(!HasSelectionMode(wxSHEET_SelectNone|wxSHEET_SelectSingle) &&
           SendRangeSelectEvent(wxEVT_SHEET_RANGE_SELECTING,
                                block, true, true, &event) != EVT_VETOED)
        {
          ///< TODO do your selection here
        }
      }
      else if( m_dragRowOrCol < 0 ) //(XToEdgeOfGridCol(x) < 0) && (YToEdgeOfGridRow(y) < 0) )
      {
        MakeCellVisible( coords );

        if( !ContainsGridCell(GetSelectingAnchor()) )
          SetSelectingAnchor(coords);

        if(GetGridCursorCell() == coords)
            m_waitForSlowClick = true;

          if (SiteIsDefined(CoordsToSite(coords)))
          {
            SetGridCursorCell( coords );
          }

          ToggleSite(coords, true);
          ClearSelection(false);
        }
      }
    }

//////////////////////////////////////////////////////////////////////////////////
/////////////////////    L E F T    D O U B L E   C L I C K      /////////////////
//////////////////////////////////////////////////////////////////////////////////
  else if( event.LeftDClick() && ContainsGridCell(coords) )
  {
    int row = YToEdgeOfGridRow(y);
    int col = XToEdgeOfGridCol(x);
    if( row < 0 && col < 0  &&
        (SendEvent(wxEVT_SHEET_CELL_LEFT_DCLICK, coords, &event) == EVT_SKIPPED))
    {
      if((coords == GetGridCursorCell()) && CanEnableCellControl(GetGridCursorCell()))
      {
        ClearSelection(true);
        EnableCellEditControl(GetGridCursorCell());
        if( IsCellEditControlCreated() )
          GetSheetRefData()->m_cellEditor.StartingClick(event);

        m_waitForSlowClick = false;
      }
    }
    else if(row >= 0 && col < 0)
    {
      // adjust row height depending on label text
      if(CanDragRowSize())
        AutoSizeRowLabelHeight( row );

      SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);
      m_dragLastPos  = -1;
    }
    else if(col >= 0 && row < 0)
    {
      // adjust col width depending on label text
      if(CanDragColSize())
      {  
        AutoSizeCol( col, false );
        SendCellSizeEvent( wxEVT_SHEET_COL_SIZED, wxSheetCoords(-1, m_dragRowOrCol),
                           GetColWidth(m_dragRowOrCol), &event );
      }

      SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);
      m_dragLastPos  = -1;
    }
  }
//////////////////////////////////////////////////////////////////////////////////
//////////////////////////       L E F T    U P       ////////////////////////////
//////////////////////////////////////////////////////////////////////////////////
  else if( event.LeftUp() )
  {
    StopMouseTimer();
    SetCaptureWindow(NULL);
    m_lastDragCoords = wxSheetCoords(-1, -1);

    if(coords.GetRow() < 0 || coords.GetCol() < 0)
    {
      ClearSelection(false);
    }

    if( HasMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL) )
    {
      if((coords == GetGridCursorCell()) && m_waitForSlowClick &&
         CanEnableCellControl(GetGridCursorCell()))
      {
        ClearSelection(true);
        EnableCellEditControl(GetGridCursorCell());
        if( IsCellEditControlCreated() )
          GetSheetRefData()->m_cellEditor.StartingClick(event);

        m_waitForSlowClick = false;
      }
      else if( !GetSelectingBlock().IsEmpty() )
      {
        if(!HasSelectionMode(wxSHEET_SelectNone) &&
           SendRangeSelectEvent(wxEVT_SHEET_RANGE_SELECTING,
                                GetSelectingBlock(), true, true, &event) != EVT_VETOED)
        {
          SelectBlock(GetSelectingBlock(), true, true);
          SetSelectingBlock(wxNullSheetBlock);
        }
      }
    }
    else if( HasMouseCursorMode(WXSHEET_CURSOR_RESIZE_ROW) )
    {
      // Note: send event *after* doing default processing in this case
      if(DoEndDragResizeRowCol())
        SendCellSizeEvent( wxEVT_SHEET_ROW_SIZED, wxSheetCoords(m_dragRowOrCol, -1),
                           GetRowHeight(m_dragRowOrCol), &event );

      SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);
    }
    else if( HasMouseCursorMode(WXSHEET_CURSOR_RESIZE_COL) )
    {
      // Note: send event *after* doing default processing in this case
      if(DoEndDragResizeRowCol())
        SendCellSizeEvent( wxEVT_SHEET_COL_SIZED, wxSheetCoords(-1, m_dragRowOrCol),
                           GetColWidth(m_dragRowOrCol), &event );

      SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);
    }

    // Show edit control, if it has been hidden for drag-shrinking.
    if(IsCellEditControlCreated() && !IsCellEditControlShown())
      ShowCellEditControl();

    if(!m_keySelecting)
      SetSelectingAnchor(wxNullSheetCoords);

    m_dragLastPos = -1;

    // send after default processing, they can use own evt handler
    SendEvent(wxEVT_SHEET_CELL_LEFT_UP, coords, &event);
  }
//////////////////////////////////////////////////////////////////////////////////
//////////////////////////     R I G H T    D O W N   ////////////////////////////
//////////////////////////////////////////////////////////////////////////////////

  else if( event.RightDown() && ContainsGridCell(coords) )
  {
    if(IsCellEditControlCreated())
      DisableCellEditControl(true);

    if(SendEvent(wxEVT_SHEET_CELL_RIGHT_DOWN, coords, &event) == EVT_SKIPPED)
    {
      // no default action at the moment



      // coords is where the CONTEXT menu was popped up, not where the cursor cell is.

      wxSheetSelection * sel = GetSelection();
      if(!IsCellSelected(coords))
      {
        SelectCell( coords, true );
      }


    }
  }

//////////////////////////////////////////////////////////////////////////////////
////////////////////    R I G H T   D O U B L E   C L I C K      /////////////////
//////////////////////////////////////////////////////////////////////////////////

  else if( event.RightDClick() && ContainsGridCell(coords) )
  {
    if(IsCellEditControlCreated())
      DisableCellEditControl(true);

    if(SendEvent(wxEVT_SHEET_CELL_RIGHT_DCLICK, coords, &event) == EVT_SKIPPED)
    {
      // no default action at the moment
    }
  }
//////////////////////////////////////////////////////////////////////////////////
//////////////////////////      R I G H T    U P      ////////////////////////////
//////////////////////////////////////////////////////////////////////////////////

  else if( event.RightUp() && ContainsGridCell(coords) )
  {
    if(IsCellEditControlCreated())
      DisableCellEditControl(true);

    if(SendEvent(wxEVT_SHEET_CELL_RIGHT_UP, coords, &event) == EVT_SKIPPED)
    {
      // no default action at the moment
    }
  }
//////////////////////////////////////////////////////////////////////////////////
////////////////////////////       M O V I N G      //////////////////////////////
//////////////////////////////////////////////////////////////////////////////////

  else if( event.Moving() && !event.IsButton() )
  {
    if( (coords.GetRow() < 0) || (coords.GetCol() < 0) )
    {
      // out of grid cell area
      SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);

      return;
    }

    if(!HasMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL) )
    {
      SetMouseCursorMode(WXSHEET_CURSOR_SELECT_CELL, m_gridWin);
    }
  }
}

/**
 *  SiteTable - Table for the SiteDialog's SiteSheet
 * 
 * 
 *  */

SitesTable::SitesTable(int rows, int cols )
: wxSheetTable(), _rows(rows), _cols(cols)
{
}

void SitesTable::SetNumberOfCells(int rows, int cols)
{
    _rows = rows;
    _cols = cols;
}

void SitesTable::SetValue( const wxSheetCoords& coords, const wxString& )
{
  SitesSheet *sites_sheet = dynamic_cast<SitesSheet*>(GetView());
  int site = CoordsToSite(coords);
  if (site != wxNOT_FOUND && sites_sheet)
  {
    sites_sheet->SetChecked(site, !sites_sheet->IsChecked(site), true);
  }
}

wxString SitesTable::GetValue( const wxSheetCoords& coords )
{
  int site = CoordsToSite(coords);
  SitesSheet *sites_sheet = dynamic_cast<SitesSheet*>(GetView());
  if(sites_sheet && sites_sheet->SiteIsDefined(site))
  {
    return sites_sheet->GetSourceValue(site);
  }
  return wxEmptyString;
}


int SitesTable::CoordsToSite(const wxSheetCoords& coords)
{
  if(coords.GetCol() >= 0 && coords.GetCol() <= _cols
     && coords.GetRow() >= 0 && coords.GetRow() <= _rows)
  {
    return (_cols * coords.GetRow()) + coords.GetCol();
  }
  return wxNOT_FOUND;
}

wxSheetCellAttr SitesTable::GetAttr(int site )
{
  wxSheetCellAttr attr(true);
  SitesSheet * sites_sheet = dynamic_cast<SitesSheet*>(GetView());
  if(sites_sheet && sites_sheet->SiteIsDefined(site) && attr.Ok())
  {
    wxColor * color = sites_sheet->GetColor(site);
    if (color != NULL) attr.SetBackgroundColour(*color);
    int color_idx = sites_sheet->GetColorIndex(sites_sheet->GetSiteState(site));

    ///<  TODO Fix this hack, we need Val's intesity code to set this properly
    if(NeedsForeground(color_idx, sites_sheet->IsReadOnly()))
    {
      attr.SetForegroundColour(*wxWHITE);
    }
    attr.SetReadOnly(true);
    attr.SetOverflow(false);
    attr.SetOverflowMarker(false);

    wxFont sheetFont = attr.GetFont();
    sheetFont.SetPointSize( 8 );
    attr.SetFont(sheetFont);
    attr.SetAlignment(wxALIGN_LEFT, wxALIGN_TOP);

    attr.SetRenderer(new SitesRendererRefData());

    // you need this to fill in the missing attrs, unless attr gets more initialized.
    attr.SetDefaultAttr( sites_sheet->GetDefaultAttr(wxSheetCoords(0,0)) );
    return attr;
  }
 return wxNullSheetCellAttr;
}

wxSheetCellAttr SitesTable::GetAttr( const wxSheetCoords& coords,wxSheetAttr_Type  )
{
  int site = CoordsToSite(coords);
  return GetAttr(site);
}


/**
 *  LTXCSiteControl - The main control
 * 
 * 
 *  */

IMPLEMENT_DYNAMIC_CLASS(LTXCSiteControl,wxControl)

LTXCSiteControl::LTXCSiteControl()
: m_mini_sheet(NULL), m_summary(NULL)
{
}

LTXCSiteControl::LTXCSiteControl(wxWindow *parent, wxWindowID id,SiteDataSource *data_source, const wxPoint& pos,
             signed int style, const wxString& name)
: m_mini_sheet(NULL), m_summary(NULL), m_sites_dlog(NULL)
{
  ConnectToSource(data_source);

  // these numbers are set so that things are drawn correctly. Change them and there is a ripple effect.
  Create(parent, id, pos, wxSize(SITE_CONTROL_WIDTH, SITE_CONTROL_HEIGHT), style, wxDefaultValidator, name);
}

LTXCSiteControl::~LTXCSiteControl()
{  
  DisconnectFromSource();

  if(m_sites_dlog)
  {
    m_sites_dlog->Show(false);
    delete m_sites_dlog;
    m_sites_dlog = NULL;
  }
}

#ifdef UNUSED_IDE_LIB_CODE
void LTXCSiteControl::ReplaceDataSource(SiteDataSource *data_source)
{
  DisconnectFromSource();
  ConnectToSource(data_source);

  if(m_mini_sheet)
  {
    m_mini_sheet->SetTableSource(data_source);
    m_mini_sheet->Finalize();
    m_mini_sheet->ForceRefresh();
  }

  if(m_sites_dlog)
  {
    m_sites_dlog->Reshape();
  }
  StateChanged();
}
#endif // UNUSED_IDE_LIB_CODE

void LTXCSiteControl::StateChanged()
{
  if(m_summary && m_mini_sheet)
  {
    wxColor * color = GetColorPtr(GetColorIndex(GetSameSiteState()));
    m_summary->SetBackgroundColour(color != NULL ? *color : *wxWHITE);
  }
}

#define FONT_DOWNGRADE 3


bool LTXCSiteControl::Create( wxWindow *parent, wxWindowID id,
                       const wxPoint &pos, const wxSize &graphicSize,
                       signed int style, const wxValidator& validator, const wxString &name )
{
    m_needParent = true;
    m_acceptsFocus = true;

    wxSize controlSize( SITE_CONTROL_WIDTH+SITE_BUTTON_WIDTH+SITE_SUMMARY_WIDTH, SITE_CONTROL_HEIGHT );
    if (!PreCreation( parent, pos, controlSize ) ||
        !wxControl::Create( parent, id, pos, controlSize, style, validator, name ))
    {
        return false;
    }
    SetClientSize(controlSize);

    wxSize buttonSize( SITE_BUTTON_WIDTH, SITE_CONTROL_HEIGHT); 
    m_sites_button = new wxButton(this, wxID_ANY, "Sites...", pos, buttonSize, wxBU_TOP );  
    m_sites_button->SetToolTip(wxT("Set viewable sites"));

    wxFont myfont = m_sites_button->GetFont();
    int currSize = myfont.GetPointSize();
    myfont.SetPointSize(currSize - FONT_DOWNGRADE);
    m_sites_button->SetFont(myfont);
    buttonSize = m_sites_button->GetSize(); //139768 shrink font size so it will fit in button

    m_sites_button->Connect(m_sites_button->GetId(), wxEVT_COMMAND_BUTTON_CLICKED,
                    wxCommandEventHandler (LTXCSiteControl::OnSitesButton), NULL, this );

    SiteDataSource * dataSource = GetDataSource();
    m_mini_sheet = new MiniSiteSheet(this, dataSource, wxPoint(pos.x + buttonSize.GetWidth()+1, pos.y),
                                     graphicSize, wxBORDER_NONE);
    m_mini_sheet->SetMinSize(graphicSize);
    m_mini_sheet->SetMaxSize(graphicSize);
    m_mini_sheet->SetToolTip("");

    wxSize sum_size = wxSize(SITE_SUMMARY_WIDTH,graphicSize.GetHeight()-1);
    wxPoint sum_pt = wxPoint(controlSize.GetWidth()-SITE_SUMMARY_WIDTH, 0);

    m_summary = new wxTextCtrl(this, wxID_ANY, _(""), sum_pt, sum_size, 
                               wxBORDER_SIMPLE|wxTE_READONLY|wxTE_NO_VSCROLL);
    m_summary->SetCursor(wxCURSOR_ARROW);
    m_summary->SetBackgroundColour(wxColor(255, 0, 0));
    m_summary->SetMinSize(sum_size);
    m_summary->SetMaxSize(sum_size);
    m_summary->SetEditable(false);
    m_summary->Enable(false);
    m_summary->SetToolTip(wxT("Set viewable sites"));

    PostCreation(controlSize);
    SetInitialSize(controlSize); 
    StateChanged();
    SetToolTip("");
    return true;
}

void  LTXCSiteControl::OnSitesButton(wxCommandEvent& event)
{
  ShowSitesDialog();

}
void  LTXCSiteControl::CloseSiteDialog(bool deleteDialog) 
{ 
  if(m_sites_dlog)
  {
    m_sites_dlog->Show(false);
    if (deleteDialog) m_sites_dlog->Destroy();
  }
  if (deleteDialog) m_sites_dlog = NULL;
}

void  LTXCSiteControl::ShowSitesDialog() 
{
  // took me the longest time to find. This is the parent of the SiteControl ????
  wxPoint client2screen = GetParent()->ClientToScreen(GetPosition());

  if(m_sites_dlog == NULL)
  {
    wxString dlog_title = wxT("Viewable Site Selector");
    if(IsReadOnly() )
    {
      dlog_title = wxT("Site Status");
    }
    m_sites_dlog = new SitesDialog(this, wxID_ANY, dlog_title, GetDataSource(), client2screen);
    m_sites_dlog->DoSetSizeHints( 50, 50 );

    wxSize controlSize = GetSize();
    wxSize dialogSize = m_sites_dlog->GetSize();

    //move it over to the center
    client2screen.x += controlSize.GetWidth()/2 - dialogSize.GetWidth()/2;
    m_sites_dlog->Move(client2screen);
  }

  if(m_sites_dlog)
  {
    m_sites_dlog->Show();
    m_sites_dlog->Raise();
  }
}



/**
 *  SummaryRendererRefData - Cell renderer for the Miniature
 *  Sheet
 * 
 * 
 *  */

IMPLEMENT_DYNAMIC_CLASS( MiniSiteRendererRefData, wxSheetCellStringRendererRefData )

MiniSiteRendererRefData::MiniSiteRendererRefData()
: wxSheetCellStringRendererRefData()
{
}

bool MiniSiteRendererRefData::Copy(const MiniSiteRendererRefData& other)
{ 
  return wxSheetCellStringRendererRefData::Copy(other); 
}


// do something that the default renderer doesn't here just to show that it is
// possible to alter the appearance of the cell beyond what the attributes
// allow
void MiniSiteRendererRefData::Draw(wxSheet& sheet, const wxSheetCellAttr& attr,
							wxDC& dc, const wxRect& rect, const wxSheetCoords& coords, 
							bool isSelected)
{
	wxRect m_rect = rect;
  MiniSiteSheet * mini_me = dynamic_cast<MiniSiteSheet*>(&sheet);

  wxSheetCellStringRendererRefData::Draw(sheet, attr, dc, m_rect, coords, false);
}


/**
 *  SummaryRendererRefData - Cell renderer for the Miniature
 *  Sheet
 * 
 * 
 *  */

IMPLEMENT_DYNAMIC_CLASS( SitesRendererRefData, wxSheetCellStringRendererRefData )

SitesRendererRefData::SitesRendererRefData()
: wxSheetCellStringRendererRefData()
{
}

bool SitesRendererRefData::Copy(const SitesRendererRefData& other)
{ 
  return wxSheetCellStringRendererRefData::Copy(other); 
}


// do something that the default renderer doesn't here just to show that it is
// possible to alter the appearance of the cell beyond what the attributes
// allow
void SitesRendererRefData::Draw(wxSheet& sheet, const wxSheetCellAttr& attr,
							wxDC& dc, const wxRect& rect, const wxSheetCoords& coords, 
							bool isSelected)
{
	wxRect m_rect = rect;
  wxSheetCellStringRendererRefData::Draw(sheet, attr, dc, m_rect, coords, isSelected);
}



