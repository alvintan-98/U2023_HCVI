//
// Copyright (C) LTXC 2007,2009  ALL RIGHTS RESERVED
//
// Author: Val  Greene
// Module: IdeDebugData.cpp
// Created: May 20, 2009
// Description:
//  debugger data view

// #define DEBUG_LEVEL1 1 
// #define DEBUG_ECHO_CMDS 1
// #define DEBUG_CLOSE 1

#ifndef IDEDEBUGSERVICE_H
#include "IdeDebugService.h"
#endif

#include <FindHelper.h>//AA.

 
#include <wx/arrimpl.cpp> // this is a magic incantation which must be done!
WX_DEFINE_OBJARRAY(debugDataHistory);
WX_DEFINE_OBJARRAY(debugDataWatch);


IMPLEMENT_DYNAMIC_CLASS(DebugDataView, ewView)
IMPLEMENT_CLASS( DebugDataSheet, UnisonSheet )

BEGIN_EVENT_TABLE ( DebugDataWindow, UnisonPanel )
  EVT_SET_FOCUS(                DebugDataWindow::OnFocusWindow)  // who has the focus?
  //EVT_FIND( wxID_ANY,          DebugDataView::OnFind )  // find implementation//AA.
  //EVT_FIND_NEXT(wxID_ANY,      DebugDataView::OnFind )//AA.
  //EVT_FIND_CLOSE(wxID_ANY,     DebugDataView::OnFind )//AA.
  //  EVT_SIZE( DebugDataView::OnSize) // 3-18-09 VG
  EVT_SHEET_CELL_RIGHT_DOWN( wxID_ANY, DebugDataWindow::OnCellRightDown )
  EVT_MENU_RANGE ( IDE_DEBUG_STACK1, IDE_DEBUG_STACK9, DebugDataView::OnCommand )
END_EVENT_TABLE ()

BEGIN_EVENT_TABLE ( DebugDataSheet, UnisonSheet )
EVT_MENU_RANGE (IDE_UTEST_BLOCK_FIRST, IDE_UTEST_BLOCK_LAST,  DebugDataSheet::OnCommand )
EVT_SHEET_CELL_RIGHT_DOWN( -1,  DebugDataSheet::OnCellRightDown )
END_EVENT_TABLE ()


#define ICONOFFSET 5
#define ICONHARDCODE 21
#define LISTRESIZE 16

BEGIN_EVENT_TABLE ( DataHistoryList, UnisonListCtrl )
  EVT_LIST_ITEM_SELECTED(   wxID_ANY, DataHistoryList::OnListSelected)
  EVT_LIST_ITEM_DESELECTED( wxID_ANY, DataHistoryList::OnListSelected)
  EVT_LIST_ITEM_ACTIVATED(  wxID_ANY, DataHistoryList::OnListDClick) 
  EVT_CONTEXT_MENU(                   DataHistoryList::OnContextMenu)
  EVT_SIZE(                           DataHistoryList::OnSize)
  EVT_MENU_RANGE ( IDE_POPUP_TESTLIST_FIRST, IDE_POPUP_TESTLIST_LAST, DataHistoryList::OnCommand )
END_EVENT_TABLE ()

IMPLEMENT_CLASS( DataHistoryList, UnisonListCtrl )




// =========================================================================== 
// 
// DataHistoryList 
//
// =========================================================================== 
// class to contain data history, data watch views 
// the data source lives in the IdeDebugDocument
//class DataHistoryList:: public UnisonListCtrl  
  
/// constructor 
DataHistoryList::DataHistoryList (wxWindow *parent,
				  const wxWindowID id,
				  const wxPoint& pos,
				  const wxSize& size,
				  signed int style,
				  ewView *view ) :
  UnisonListCtrl ( parent,id,pos,size,style,view )
{
  m_blank_row_attr.SetTextColour(*wxLIGHT_GREY);
  InsertColumn(0, "" );
  SetColumnWidth(0, 512 );

  // 146644 MEM 02-12-2013 removed  ifdef'd out icon array storage code
}

/// destructor
DataHistoryList::~DataHistoryList()  
{
  if(!m_iconnumber.IsEmpty())
    m_iconnumber.Clear();
  if (m_imagelist)
    delete m_imagelist;
  m_imagelist = NULL;
  m_view = NULL;
}
 
ewDocument *DataHistoryList::GetDocument() 
{
  if (m_view)
    return m_view->GetDocument();
  return NULL;
}

const ewDocument *DataHistoryList::GetDocument() const 
{
  if (m_view)
    return m_view->GetDocument();
  return NULL;
}

wxListItemAttr serial_attr (*wxBLACK, *wxCYAN, wxNullFont );

// virtual functions and a VIRTUAL list is required
wxListItemAttr *DataHistoryList::OnGetItemAttr(long item) const  ///< get item attribute 
{
  if( item < 0 ) return(NULL);	      

  // if the current serialnum in debugdoc is different than local svt, give back red attrs. (HACKTIME)
  IdeDebugDocument *doc = (IdeDebugDocument*)GetDocument();
  if (doc)
    {
      DataHistoryBlob *dhb = doc->GetDataHistory(item);
      if ( dhb ) // need the doc to get the proci
	{
	  svTransport *svt = dhb->GetSvt(); // get transport object
	  // if the current serialnum in debugdoc is different than local svt, give back red attrs. (HACKTIME)
	  if ( svt && doc->GetCDSerial() != svt->getSerialNumber() )
	    {
 	      return &serial_attr;
	    }
	}
    }
  return(NULL);
}

wxString DataHistoryList::OnGetItemText(long item, long column) const  ///<  returns string
{
  // wxLogMessage( wxT("DataHistoryList::OnGetItemText (%d,%d)"), item, col );
  if( item < 0 ) return(wxEmptyString);
  IdeDebugDocument *doc = (IdeDebugDocument*)GetDocument();
  if (doc)
    {
      DataHistoryBlob *dhb = doc->GetDataHistory(item);
      if (dhb)
	return dhb->GetAnyString();
    }
  return(wxEmptyString);
}

int DataHistoryList::OnGetItemImage(long) const  ///< returns icon index
{
   return(-1);
}

int DataHistoryList::OnGetItemColumnImage(long, long ) const ///< returns icon index
{ 
  return(-1);
}

// value added additions
void DataHistoryList::ClearList() ///< clears the string and icon index arrays
{
  if(!m_iconnumber.IsEmpty())
    m_iconnumber.Clear();  
  SetItemCount(0);
}

void DataHistoryList::DoRefresh() ///< gets fresh composition data from the Doc
{
  ClearList(); 

  IdeDebugDocument *doc = (IdeDebugDocument*)GetDocument();
  if (doc)
    {
      debugDataHistory *dhist = doc->GetDataHistory(); //123340
      if (dhist)
	SetItemCount(dhist->GetCount()); // since we are wxLC_VIRTUAL, we need to update this manually.
    }
}

svTransport *DataHistoryList::GetLastSvt()  ///< make my life a little easier
{
  IdeDebugDocument *doc = (IdeDebugDocument*)GetDocument();
  if (doc)
    {
      DataHistoryBlob *dhb = doc->GetDataHistory( GetItemCount() );
      if (dhb)
	return dhb->GetSvt();
    }
  return NULL;
}


// event handlers
void DataHistoryList::OnListDClick(wxListEvent& event)
{
  wxListItem xinfo;  
  xinfo.SetId(event.m_itemIndex ); // set the index
  xinfo.SetColumn(0);	// set the duration column
  xinfo.SetMask( wxLIST_MASK_TEXT ); // enable GetText()
  GetItem(xinfo);	// get the item from the list 
  
  wxPoint pos = this->ScreenToClient(::wxGetMousePosition());
  
  if( pos.x < ICONHARDCODE ) // we are over the 16x16 icon for this row 
    {
      wxLogMessage(wxT("wxenVisionObjectList::OnListDClick () DOUBLECLICK ICON IN ROW %d"), 
		   (int) event.GetIndex() );   
      {
	IdeDebugDocument *doc = (IdeDebugDocument*)GetDocument();
	if (doc)
	  {
	    DataHistoryBlob *dhb = doc->GetDataHistory( event.m_itemIndex ); // got the row blob
	    if (dhb)
	      {
		SVView *svv = (SVView*)doc->GetDebugView( "SVView" );
		if ( svv )
		  {
		    svv->LoadSV ( dhb->GetSvt() );
		    wxLogMessage(wxT(" DataHistoryList::OnListDClick () DOUBLECLICK ICON () GetSvt = 0x%tX "), (uintptr_t)(dhb->GetSvt()) );
		  }
	      }
    }


      }
    }
  else
    wxLogMessage(wxT("wxenVisionObjectList::OnListDClick() string = %s "), 
		 xinfo.GetText().c_str() );
}


// find the view it lives in ...
// get the doc
// get the datahistorylist[selected]
// find the sv editor
// stuff it in.
void DataHistoryList::OnListSelected(wxListEvent& event)
{
  wxListItem xinfo;  
  xinfo.SetId( event.m_itemIndex );	// set the index
  xinfo.SetColumn(0);	// set the duration column
  xinfo.SetMask( wxLIST_MASK_TEXT ); // enable GetText()
  GetItem(xinfo);	// get the item from the list 

  IdeDebugDocument *doc = (IdeDebugDocument*)GetDocument();
  if (doc)
    {
      DataHistoryBlob *dhb = doc->GetDataHistory( event.m_itemIndex ); // got the row blob
      if (dhb)
	{
	  SVView *svv = (SVView*)doc->GetDebugView( "SVView" );
	  if ( svv )
	    {
	    svv->LoadSV ( dhb->GetSvt() );
	    wxLogMessage(wxT(" DataHistoryList::OnListSelected() GetSvt = 0x%tX "), (uintptr_t)(dhb->GetSvt()) );
	    }
	}
    }

//   wxLogMessage(wxT(" DataHistoryList::OnListSelected() Getindex = %d"), (int) event.GetIndex() );
//   wxLogMessage(wxT(" DataHistoryList::OnListSelected() string = %s "), xinfo.GetText().c_str() );
//   wxLogMessage(wxT(" DataHistoryList::OnListSelected() GetPoint = %d,%d "), event.GetPoint().x, event.GetPoint().y );
//   wxLogMessage(wxT(" DataHistoryList::OnListSelected() GetColumn = %d"), event.GetColumn() );
//   wxLogMessage(wxT(" DataHistoryList::OnListSelected() GetKeyCode = %d"), event.GetKeyCode() );
//   wxLogMessage(wxT(" DataHistoryList::OnListSelected() GetImage = %d"), event.GetImage() );
  
  int ww=-1, hh=-1;
  // these functions do not return reality in VIRTUAL mode.
  //   if ( GetItemPosition( event.GetIndex(), ppos) ) // GetItemRect(event.GetIndex(), rect, wxLIST_RECT_ICON ) )
  
  // try getting the image list ? and go after the bitmap size?
  wxImageList *ill = GetImageList(wxIMAGE_LIST_SMALL); 
  if(ill)
    {
      ill->GetSize( event.GetImage(), ww, hh );
    }
  
  if( ww > 0 )
    {
      wxPoint pos = this->ScreenToClient(::wxGetMousePosition());
      
      wxLogMessage(wxT(" DataHistoryList::OnListSelected() icon size = %d,%d, world Point = %d,%d "), 
		   ww, hh, pos.x, pos.y );
      
      if( pos.x < ww+ICONOFFSET )	// we are over the 16x16 icon for this row 
	{
	  wxLogMessage(wxT(" DataHistoryList::OnListSelected() OVER ICON IN ROW %ld"), 
		       event.GetIndex() );      
	}
    }
}

void DataHistoryList::OnSize (wxSizeEvent& event)
{
  SetColumnWidth(0, event.GetSize().GetWidth() - LISTRESIZE );
  event.Skip();
}

void DataHistoryList::OnContextMenu(wxContextMenuEvent& event)
{
  wxPoint point = event.GetPosition();
  // If from keyboard
  if(point.x == -1 && point.y == -1)
    {
      wxSize size = GetSize();
      point.x = size.x / 2;
      point.y = size.y / 2;
    }
  else 
    {
      point = ScreenToClient(point);
    }
  ShowContextMenu(point);
}

void DataHistoryList::ShowContextMenu(const wxPoint& pos)
{
  //wxMenuItem *menuItem = NULL;
  wxMenu menu;
  menu.SetTitle (_T("Operations"));
  /*menuItem =*/ menu.Append( IDE_POPUP_TESTLIST_EXAMINE, _T("Examine..."));
  /*menuItem =*/ menu.Append( IDE_POPUP_TESTLIST_DELETEROW, _T("Delete"));
  PopupMenu(&menu, pos.x, pos.y);
}

void DataHistoryList::OnCommand ( wxCommandEvent& event)
{
  wxString objname;
  signed int item = -1;
  
  switch( event.GetId() )
    {
    default:
      event.Skip();	// let the docmanager handle this event
      break;
    }
}





// ============================================================
//
// DebugDataView support
//
// ============================================================


void DebugDataSheet::ShowContextMenu(wxWindow*, const wxPoint& pos, const wxSheetCoords& coords) 
{
}

DebugDataSheet::DebugDataSheet(wxWindow *parent, wxWindowID id,
			       const wxPoint& pos, const wxSize& size,
			       signed int style, const wxString& name)
  : UnisonSheet( parent,id,pos, size, style, name )
{
}

DebugDataSheet::~DebugDataSheet() // destructor
{
}

void DebugDataSheet::OnCellRightDown( wxSheetEvent& event ) 
{
  wxPoint point = event.GetPosition();
  // If from keyboard
  if(point.x == -1 && point.y == -1)
    {
      wxSize size = GetSize();
      point.x = size.x / 2;
      point.y = size.y / 2;
    }
  else
    {
      point = ScreenToClient(point);
    }
  ShowContextMenu(event.GetEventWindow(), event.GetScrolledPosition(), event.GetCoords());
}

void DebugDataSheet::OnCommand ( wxCommandEvent& event) 
{
}

void DebugDataSheet::DoSheetDoubleClickEvent(wxSheetEvent& event) 
{
  DebugDataTable* ltxTable = (DebugDataTable*)GetTable();
  if(ltxTable == NULL){return;}
  
  IdeDebugDocument *ddoc =  ltxTable->GetDoc();
  if (ddoc)
    {
      DataHistoryBlob *blob = ddoc->GetDataHistory( event.GetCoords().GetRow() );
      if ( blob )  // assign the svt
	{
	  SVView *svv = (SVView*)ddoc->GetDebugView( "SVView" );
	  if ( svv )
	    {
	      svv->LoadSV ( blob->GetSvt() );
	    }
	}
    }
}
 


/** DebugDataWindow constructor */
DebugDataWindow::DebugDataWindow( ewView *vv, 
		      wxWindow *parentTab, 
		      const wxPoint &pt, 
		      const wxSize &sz )
  : UnisonPanel ( vv, parentTab, wxID_ANY, pt, sz ),
    m_view (vv),
    m_grid(NULL),
    m_imageList(NULL)
{
  m_imageList = new wxImageList(95, 20);
  m_imageList->Add(wxBitmap(eye_xpm)); //sv_cell
  wxBoxSizer *topsizer = new wxBoxSizer(wxVERTICAL);  // create sizer
  m_grid = new DebugDataSheet ( this, wxID_ANY, wxDefaultPosition, wxDefaultSize );
  m_grid->SetTable( ((DebugDataView*)m_view)->GetDDTable(), TRUE); 

  m_grid->Connect(wxID_ANY, wxEVT_SET_FOCUS,
                   wxFocusEventHandler(DebugDataWindow::OnFocusWindow),(wxObject*) NULL,this);//AA.

  m_grid->SetColWidth( -1, 22 );  // set the row, col widths AFTER the table is set.
  m_grid->SetDefaultRowHeight ( 18 );
  
  m_grid->DoSheetColSized ( IDE_STACK_LEVEL, 125 ); // variable
  m_grid->DoSheetColSized ( IDE_STACK_CURRENT, 333 ); // value
  //125418 allow rows to be resizable -- m_grid->DisableDragRowSize();   	
  m_grid->DisableDragGridSize(); 
  m_grid->SetToolTip(wxT("Debug data, double click on SV icon to\nexamine Unison Variables.")); 

  topsizer->Add( m_grid, 1, wxEXPAND | wxFIXED_MINSIZE ); //magic 3-23-09
  topsizer->Fit( this ); 
  SetSizerAndFit( topsizer );
}

DebugDataWindow::~DebugDataWindow()
{
    if (m_grid != nullptr)
    {
        delete m_grid;
        m_grid = nullptr;
    }

    if (m_imageList != nullptr)
    {
        delete m_imageList;
        m_imageList = nullptr;
    }
}

/** OnFocusWindow() event handler
    used determine if this view is the focused window
    (does this work? )
*/
void DebugDataWindow::OnFocusWindow( wxFocusEvent & ) 
{ 
  ewView *viewx = GetView();
  if (viewx )
    {
      ewDocManager *edm = viewx->GetDocumentManager();
      if (edm)
	edm->ActivateView( viewx, true ); 
    }
}

void DebugDataWindow::OnFind(wxFindDialogEvent& event) 
{
  event.Skip();
    
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  TTFindReplaceDialog * dlg = (TTFindReplaceDialog*)event.GetDialog();

  wxString strInfo = "";
  bool bFind = FindHelper::OnFindInSheet(event, m_grid, strInfo );
  if( frame )
    frame->UnisonStatusText(strInfo);

  if(!bFind)
  {
    dlg->SetInfoString(strInfo);
  }
}
/** OnCellRightDown event handler
    used to bring up a popup menu in the wxSheet
    @param ev event structure from the handler
*/
void DebugDataWindow::OnCellRightDown( wxSheetEvent& ev )
{
  wxPoint point = ev.GetPosition();
  // If from keyboard
  if (point.x == -1 && point.y == -1) 
    {
      wxSize size = GetSize();
      point.x = size.x / 2;
      point.y = size.y / 2;
    } 
  else 
    {
      point = ScreenToClient(point);
    }
  ShowContextMenu(ev.GetEventWindow(), ev.GetScrolledPosition(), ev.GetCoords());
}

/** ShowContextMenu creates and shows the popup menu in the 
    stack wxSheet.
    @param eventWindow the control the popup is parented from
    @param pos the x,y position the popup should be created at
    @param coords the row,col in the wxsheet the click originated from
*/
void DebugDataWindow::ShowContextMenu(wxWindow* eventWindow, const wxPoint& pos, const wxSheetCoords& coords)
{
  if(eventWindow == NULL){return;}
  
  wxMenu menu (_T("Data Operations"));
  //  menu.SetTitle (_T("Stack Operations"));
  menu.Append( IDE_DEBUG_STACK1, _T("Set Value"));
  menu.Append( IDE_DEBUG_STACK2, _T("Set SubValue"));
  eventWindow->PopupMenu(&menu, pos.x, pos.y);
}




int DebugDataAdapter::SSRowToCache(int ss_row)
{
  return ss_row +1;
}
int DebugDataAdapter::SSColToCache(int ss_col)
{
  return ss_col;
}
int DebugDataAdapter::CacheRowToObj(int cache_row)
{
  // if less than zero, then this is the heading row
  return cache_row-1;
}
int DebugDataAdapter::CacheColToObj(int cache_col)
{
  return cache_col;
}


/** DebugDataTable is the data interface for debug data database */
DebugDataTable::DebugDataTable( IdeDebugDocument *doc ) 
  : LTXSheetCacheTable(),
    m_doc(doc)
{
  CacheTableWx * cacheTable = new CacheTableWx();
  SetCacheTablePtr(cacheTable);
  
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  if(frame)
    {
      SetConfigAccess(frame->GetConfigAccess());
    }
  
  LTXSheetAttrProvider *myattrp = new LTXSheetAttrProvider;
  myattrp->SetGridTablePtr(this);
  SetAttrProvider( myattrp, true );
  
  DebugDataAdapter *adapter = new DebugDataAdapter();
  adapter->SetSheetTable(this);
  SetSheetAdapter(adapter);
}

/** DebugDataTable destructor */
DebugDataTable::~DebugDataTable() 
{
    auto cacheTable = GetCacheTablePtr();
    if (cacheTable != nullptr)
    {
        delete cacheTable;
        cacheTable = nullptr;
    }

    auto adapter = GetAdapter();
    if (adapter != nullptr)
    {
        delete adapter;
        adapter = nullptr;
    }
}

/** GetNumberRows 
    @return should return number of rows if there is a data history, or
    0 if ther is not.
*/
int DebugDataTable::GetNumberRows() 
{
  // ask dd for num rows for active stack in StackArray	
  if (m_doc)
    {
      return m_doc->NumDataHistory();   
    }
  return 0;
}

int DebugDataTable::GetNumberCols() 
{
  return IDE_STACK_ADDRESS; //IDE_STACK_LAST;
}

void DebugDataTable::RefreshTable() 
{  
  GetView()->Refresh(); // force redraw on grid???
}

void DebugDataTable::ApplyColumnWidths()
{
  wxArrayInt userColWidths = GetUserColumnWidths();
  int last_recorded_col = userColWidths.GetCount();
  UnisonSheet * sheet = (UnisonSheet*)GetView();
  if(sheet == NULL){return;}
  sheet->BeginBatch();
  int num_cols = GetNumberCols();
  int col = 0;
  
  // regardless whether this is wrapped or not, use what we can
  for(col = 0; col < num_cols && col < last_recorded_col; col++)
    {
      if(userColWidths[col] > -1)
	{
	  sheet->SetColWidth(col, userColWidths[col]);
	}
      else
	{
	  sheet->AutoSizeCol(col, false);
	}
    }
  
  // auto size what's left
  for( ; col < num_cols; col++)
    {
      sheet->AutoSizeCol(col, false);
    }
  
  sheet->EndBatch();
}

void DebugDataTable::Rebuild(bool redrawTable)
{
  ApplyColumnWidths();
  FlushCache();
  UpdateSheetRowsCols(wxSHEET_UpdateAll);		  
  
  // keep this upt to date with any possible configuration changes
  //   freeDefaultCell(0);
  //   freeDefaultCell(1);
  //   m_default_cell = makeDefaultCell(0);
  //   m_insensitive_default_cell = makeDefaultCell(1);
  
  if(redrawTable)
    {
      UnisonSheet * sheet = (UnisonSheet*)GetView();
      sheet->Refresh();
    }
}

void DebugDataTable::FlushCache()
{
  CacheTableWx * cacheTable = GetCacheTablePtr();
  if(cacheTable)
    {
      cacheTable->Zap();
    }
}

void DebugDataTable::SetValue( const wxSheetCoords& coords, const wxString &str ) 
{
  if ( coords.GetRow() > IDE_STACK_ROW_NOTHING && coords.GetCol() == IDE_STACK_CURRENT ) 
    {
      if (m_doc) //get the doc  
	{
	  wxSheetCoords ncoord = coords;
	  ncoord.SetCol(coords.GetCol() -1 ); // get variable name to the left.
	  m_doc->SetDebuggerValue ( GetValue(ncoord), str );// change was at least attempted
	  DataHistoryBlob *dhb = m_doc->GetDataHistory( coords.GetRow() );
	  if (dhb) dhb->SetValue(str); // change local copy-ish
	  Rebuild(); // and push it out...
	}
    }
}

wxString DebugDataTable::GetValue( const wxSheetCoords& coords ) 
{
  SheetAdapterWx * adapter = GetSheetAdapter();
  CacheTableWx *cacheTable = GetCacheTablePtr();
  
  if (cacheTable ) // && wxSheet::IsGridCell(coords)) // grid cell excludes title positions
    {
      int cache_row = coords.GetRow();
      int cache_col = coords.GetCol();
      if(adapter)
	{
	  cache_row = adapter->SSRowToCache(coords.GetRow());
	  cache_col = adapter->SSColToCache(coords.GetCol());
	}
      
      CacheCellWx *cell = cacheTable->GetCell( cache_row, cache_col );
      if(cell == NULL)
	{
	  // make cell is expected to work with the adapter, so send in the unconverted coordinates.
	  makeCell( coords.GetRow(), coords.GetCol() );
	  cell = cacheTable->GetCell(cache_row, cache_col);
	}
      if(cell)
	{
	  return(wxString::Format(wxT("%s"), cell?cell->FetchCellDisplayStr():"" ));
	}
    }
  return("");
}

wxSheetCellAttr DebugDataTable::GetAttr( const wxSheetCoords &coords, wxSheetAttr_Type kind) 
{
  LTXSheetAttrProvider *aprov = (LTXSheetAttrProvider *)GetAttrProvider();
  if (aprov)
    {
      return aprov->GetAttr( coords, kind );
    }
  return wxNullSheetCellAttr; 
}

void DebugDataTable::makeCell( int grid_row, int grid_col ) 
{
  wxSheetCellBuilder builder( GetConfigAccess());
  CacheCellWx *cell = NULL;
  DebugDataAdapter *adapter = GetAdapter();
  CacheTableWx *cacheTable = GetCacheTablePtr();
  const char **bitmap = NULL; // pointer to icon data if used
  
  if ( cacheTable == NULL || adapter == NULL ) return;
 
  int cache_row = adapter->SSRowToCache(grid_row);
  int cache_col = adapter->SSColToCache(grid_col);
  int obj_row = adapter->CacheRowToObj(cache_row);

  if( grid_col < 0 || grid_row < IDE_STACK_ROW_NOTHING )  return; // not in the sheet
  // if( cache_col < 0 || cache_row < 0 ) return; // not in the sheet
  
  builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_META_BUILDER));
  builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_META_CELL));  

  if ( grid_row == IDE_STACK_ROW_NOTHING ) // labels
    {
      const char *str1 = NULL;
      if ( grid_col == IDE_STACK_LEVEL ) str1 = "Variable";
      else if ( grid_col == IDE_STACK_CURRENT ) str1 = "Value";
      else  str1 = ""; 
      builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(str1))); 
    }
  else if (m_doc)
    {
      DataHistoryBlob *dhb = m_doc->GetDataHistory( obj_row );
      if (dhb)
	{
	  if (grid_col== IDE_STACK_LEVEL) // variable name
	    {
	      if ( dhb->GetSvt() )
		{
		  if ( m_doc->GetCDSerial() != dhb->GetSvt()->getSerialNumber() ) //context check
		    builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(WX_READ_ONLY)); 
		}
	      builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(dhb->GetName().c_str())));  
	    }
	  else if (grid_col== IDE_STACK_CURRENT ) // value 
	    {
	      if ( dhb->GetSvt() ) // cant enter values with text, must use SVTE
		{
		  builder.SetAttribute(ATTR_DISPLAY_MODE, new IntAData(WX_MIXED_MODE));
		  builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(WX_READ_ONLY));
		  bitmap = eye_xpm; //sv_cell;
		}
	      builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(dhb->GetValue().c_str())));  
	    }
	}
      else
	{
	  if ( grid_col == IDE_STACK_LEVEL || grid_col == IDE_STACK_CURRENT )
	    {
	      builder.SetAttribute(ATTR_STYLE_FLAGS, new IntAData(WX_READ_ONLY)); 
	      builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(WX_STY_PLAIN)); 
	      builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(WX_READ_ONLY));
	    } 
	}
    }
  else
    {
      builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR)); // 22 GREY, 28 LIGHT GREY
      builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(WX_STY_PLAIN)); 
      builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(WX_READ_ONLY)); 
    }
  
  cell = builder.MakeCacheCell();
  cacheTable->SetCell(cell, cache_row, cache_col);

  if(cell && bitmap != NULL)
  {
    SheetTechCell *sheetTech = cell->GetSheetTechHandler();
    if(sheetTech == NULL){ return; /*we're done here*/}

    wxSheetCellAttr *attr = sheetTech->FetchCellAttrPointer();
    if(attr == NULL || !attr->HasRenderer()){ return; /*we're done here*/ }

    LtxSheetRendererRefData *renderer = cell->SheetRendererFactory();
    if(renderer)
    {
      renderer->set_bitmap(bitmap);
      renderer->set_offset(20);
      attr->SetRenderer( renderer);
    }
  }


}









// ============================================================
//
// DebugDataView
//
// ============================================================

/** debug data viewer constructor */
DebugDataView::DebugDataView()
  : ewView(),
    m_parent(NULL),
    m_editor(NULL),
    m_ddtable(NULL)
{
  SetViewName("DebugDataView");

  Connect( wxID_ANY, wxEVT_COMMAND_FIND, wxFindDialogEventHandler( DebugDataView::OnFind));
  Connect( wxID_ANY, wxEVT_COMMAND_FIND_NEXT, wxFindDialogEventHandler( DebugDataView::OnFind));
  Connect( wxID_ANY, wxEVT_COMMAND_FIND_CLOSE, wxFindDialogEventHandler( DebugDataView::OnFind));
}

/** debug data viewer destructor */
DebugDataView::~DebugDataView() 
{
  m_parent=NULL;
  m_editor=NULL;
}

/** exDocView OnCreate method, for the debug service, its 
    job is to assign the doc pointer into the view. It also 
    biuld the controls for the view and sets it into the 
    AUI framework as a tab + editor.
    @param doc pointer to the associated document type
    @return returns true if successful, false on failure.
*/
bool DebugDataView::OnCreate(ewDocument *doc, signed int )
{
  SetDocument(doc); 

  m_ddtable = new DebugDataTable( (IdeDebugDocument*)doc ); // for SV viewer

  wxAuiNotebook *consolefarm = (wxAuiNotebook *)wxWindow::FindWindowById(IDE_CONSOLEFARM);
  if (consolefarm && doc)
    {
      // 134144 03-15-2011 MEM 
      IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME); 
      if(frame){frame->MakeConsoleVisible();}
      m_editor = new DebugDataWindow ( this, consolefarm, wxDefaultPosition, wxDefaultSize );
      if ( m_editor )
	{

	  SetWindow( m_editor );
	  wxString title = "Debug Data";
	  //doc->GetPrintableName(title);
	  consolefarm->AddPage( m_editor, title ); 
	  ChangeAuiBitmap( EwIconRegular );

	  m_editor->Connect(m_editor->GetId(), wxEVT_SET_FOCUS, 
                        wxFocusEventHandler ( DebugDataView::OnFocusWindow), NULL, this );
	  
	  return true; // success 
	}
    }
  return false; // didnt work  
}

void DebugDataView::OnFocusWindow(wxFocusEvent& event)
{
  // tell the docmanager that this is the focused view
  ewDocManager *edm = GetDocumentManager();
  if(edm)
  {
    edm->ActivateView( this, true ); 
  }
}

/** exDocView OnUpdate method 
    Called when the view should be updated. sender is a pointer 
    to the view that sent the update request, or NULL if no single 
    view requested the update (for instance, when the document is 
    opened). hint is as yet unused but may in future contain 
    application-specific information for making updating more efficient.
*/
void DebugDataView::OnUpdate(ewView *, wxObject *hint ) 
{
  //wxLogMessage( wxT("DebugDataView::OnUpdate(hint=%X)"), (int)hint ); 
  // by existance, we are in the process of source debugging
  //exVIEW_REASON reason = exVIEW_REASON_NO;
  if (hint) 
    {
      std::intptr_t ireason = reinterpret_cast<std::intptr_t>(hint);
      //reason = (exVIEW_REASON)ireason; // why we were called
    }
  
   if ( GetDDTable() ) 
    {
       GetDDTable()->RefreshTable();
    }
}

/** exDocView OnClose method, takes into account being
    embedded into a AUI tab and being part of a multiview
    document. Be warned that this view will be deleted by 
    the exDocView system by the end of this method.
    @param deleteWindow f deleteWindow is true, delete the 
    frame associated with the view
    @return always returns true.
*/
bool DebugDataView::OnClose(bool deleteWindow ) 
{
  Activate(false);
 
  if (deleteWindow && GetEditor())
    {
      // tell the aui to remove the page this view occupies
      wxAuiNotebook* ctrl = (wxAuiNotebook*)GetEditor()->GetParent();
      if (ctrl && GetWindow() != NULL)
	{
	  int page = ctrl->GetPageIndex(GetEditor() );
	  if ( page >= 0 )
	    {
	      ctrl->DeletePage(page);
	      SetWindow(NULL);
	      GetDocument()->RemoveView(this); //multi-view close, tell the doc to stop talking to us
	      return true;
	    }
	}
    }
  GetDocument()->RemoveView(this); //multi-view close, tell the doc to stop talking to us
  return true;  
}


/** OnFind event handler
    a standard service for the exView, when the view is the 
    focused view, it may use this event handler to do view
    specific searching
 */
void DebugDataView::OnFind(wxFindDialogEvent& event) 
{
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  frame->SetStatusText("DebugDataView::OnFind");

  event.Skip();
  DebugDataWindow *ddwWin = (DebugDataWindow *)GetWindow();
  if(ddwWin == NULL)
  {
    return;
  }

  ddwWin->OnFind(event);
}


/** OnCommand event handler 
    for stack wxsheet popup menu
    @param event  data from the event handler
*/
void DebugDataView::OnCommand (wxCommandEvent &event ) 
{
  //  fprintf ( stderr, "DebugDataView::OnCommand() id = %d\n", event.GetId() ); 
  switch ( event.GetId() )
    {
    case IDE_DEBUG_STACK1 :
    case IDE_DEBUG_STACK2 : // no functions for these.
    case IDE_DEBUG_STACK3 :
    case IDE_DEBUG_STACK4 :
    case IDE_DEBUG_STACK5 :
    case IDE_DEBUG_STACK6 :
    case IDE_DEBUG_STACK7 :
    case IDE_DEBUG_STACK8 :
    case IDE_DEBUG_STACK9 :
    default :
      // wxLogMessage( wxT("DebugDataView::OnCommand() id = %d "), event.GetId() ); 
      break;
    }
  event.Skip();
}

/** Changes the string in an AUI tab
    @param str string to display in tab
 */
void DebugDataView::ChangeAuiTitle( const wxString &str ) ///< for aui gui changes
{
  // lookup just wtf this things is...
  wxAuiNotebook* ctrl = (wxAuiNotebook*)GetEditor()->GetParent();
  if (ctrl && GetWindow() != NULL )
    {
      int page = ctrl->GetPageIndex(GetEditor());
      if ( page >= 0 )
	{	
	  ctrl->SetPageText ( page, str );
	}
    }
}

/** Changes the bitmap in an AUI tab
    @param whichicon  icon index to display in tab
 */
void DebugDataView::ChangeAuiBitmap( ewViewIcons whichicon )  ///< for aui gui changes
{
  wxAuiNotebook* ctrl = (wxAuiNotebook*)GetEditor()->GetParent();
  if (ctrl && GetWindow() != NULL )
    {
      int page = ctrl->GetPageIndex( GetEditor() );
      if ( page >= 0 )
	{
	  wxBitmap m_bitmap = wxNullBitmap;
	  switch ( whichicon )
	    {
	    case EwIconRegular : m_bitmap = wxBitmap( tab_blue_xpm ); break;
	    default : break;
	    }
	  if ( !m_bitmap.IsOk() ) 
	    m_bitmap = wxArtProvider::GetBitmap( wxART_MISSING_IMAGE );
	  ctrl->SetPageBitmap ( page, m_bitmap );
	}
    }
}

 
// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:

 

