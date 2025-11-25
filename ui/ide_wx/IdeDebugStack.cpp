//
// Copyright (C) LTXC 2009  ALL RIGHTS RESERVED
//
// Author: Val  Greene
// Module: IdeDebugStack.cpp
// Created: May 20, 2009
// Description:
//  debugger stack view
// ######                                   #####
// #     #  ######  #####   #    #   ####  #     #   #####    ##     ####   #    #
// #     #  #       #    #  #    #  #    # #           #     #  #   #    #  #   #
// #     #  #####   #####   #    #  #       #####      #    #    #  #       ####
// #     #  #       #    #  #    #  #  ###       #     #    ######  #       #  #
// #     #  #       #    #  #    #  #    # #     #     #    #    #  #    #  #   #
// ######   ######  #####    ####    ####   #####      #    #    #   ####   #    # VIEW

// #define DEBUG_LEVEL1 1 
// #define DEBUG_ECHO_CMDS 1
//  define DEBUG_CLOSE 1
 
#ifndef IDEDEBUGSERVICE_H
#include "IdeDebugService.h"
#endif
#include <wx/clipbrd.h>

#include <FindHelper.h>//AA.


IMPLEMENT_DYNAMIC_CLASS(DebugStackView, ewView)

BEGIN_EVENT_TABLE ( StkWindow, UnisonPanel )
  EVT_SET_FOCUS(               StkWindow::OnFocusWindow)  // who has the focus?
//  EVT_FIND( wxID_ANY,          DebugStackView::OnFind )//AA.  // find implementation
//  EVT_FIND_NEXT(wxID_ANY,      DebugStackView::OnFind )//AA.
//  EVT_FIND_CLOSE(wxID_ANY,     DebugStackView::OnFind )//AA.
  EVT_SHEET_CELL_RIGHT_DOWN( wxID_ANY, StkWindow::OnCellRightDown )
  EVT_MENU_RANGE ( IDE_DEBUG_STACK1, IDE_DEBUG_STACK9, DebugStackView::OnCommand )
END_EVENT_TABLE ()

/** debug stack editor constructor */
DebugStackView::DebugStackView()
  : ewView(), m_parent(NULL), m_panel(NULL) 
{
  // wxLogMessage( wxT("DebugStackView ctor") ); 
  SetViewName("DebugStackView");

  Connect( wxID_ANY, wxEVT_COMMAND_FIND, wxFindDialogEventHandler( DebugStackView::OnFind));
  Connect( wxID_ANY, wxEVT_COMMAND_FIND_NEXT, wxFindDialogEventHandler( DebugStackView::OnFind));
  Connect( wxID_ANY, wxEVT_COMMAND_FIND_CLOSE, wxFindDialogEventHandler( DebugStackView::OnFind));

}

/** debug stack editor destructor */
DebugStackView::~DebugStackView() 
{
  // wxLogMessage( wxT("DebugStackView dtor") ); 
  m_parent=NULL;
  m_panel=NULL;
}

/** exDocView OnCreate method, for the debug service, its 
    job is to assign the doc pointer into the view. It also 
    biuld the controls for the view and sets it into the 
    AUI framework as a tab + editor.
    @param doc pointer to the associated document type
    @return returns true if successful, false on failure.
*/
bool DebugStackView::OnCreate(ewDocument *doc, signed int  ) 
{
  SetDocument(doc); // this call add the view to the doc 
  wxAuiNotebook *consolefarm = (wxAuiNotebook *)wxWindow::FindWindowById(IDE_CONSOLEFARM );
  if ( consolefarm && doc )
    {
      // 134144 03-15-2011 MEM 
      IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME); 
      if(frame){frame->MakeConsoleVisible();}
      m_panel = new StkWindow( this, consolefarm, wxPoint(0,0), wxSize(640,200), 0 );
      if (m_panel)
	{

	  SetWindow(m_panel);
	  wxString title = "Stack";
	  //doc->GetPrintableName(title);
	  consolefarm->AddPage( m_panel, title ); 
	  ChangeAuiBitmap( EwIconRegular );


	  //  wxLogMessage( wxT("DebugStackView::OnCreate() m_panel = %X"), (int)m_panel ); 
	  return true; // success
	}
    }
  return false; // didnt work  
}

/** exDocView OnUpdate method 
    Called when the view should be updated. sender is a pointer 
    to the view that sent the update request, or NULL if no single 
    view requested the update (for instance, when the document is 
    opened). hint is as yet unused but may in future contain 
    application-specific information for making updating more efficient.
*/
void DebugStackView::OnUpdate(ewView *, wxObject *hint ) 
{
  //wxLogMessage( wxT("DebugStackView::OnUpdate(hint=%X)"), (int)hint ); 
  StkWindow *panel = (StkWindow*)GetEditor();
  if (panel)
    {
      wxSheet *mysheet = panel->GetSheet();
      IdeDebugDocument *ddoc = (IdeDebugDocument *)GetDocument(); // get doc for ewView
      if ( mysheet && ddoc && ddoc->GetStkTable()) 
	{
	  CacheTableWx *cacheTable = ddoc->GetStkTable()->GetCacheTablePtr(); //clear out the cache, 
	  if (cacheTable) cacheTable->Zap(); // because we have new info in the stack database

	  // do we reinsert the table to make it refresh ?? 
	  // NO! mysheet->SetTable( ddoc->GetStkTable(), false );  
 	  // NO THIS DIDNT DO IT either... mysheet->ForceRefresh ();
	  //int rows = ddoc->GetStackArray()->NumRows(0);
	  //if ( rows > 0)
	  //  {
	  //    mysheet->UpdateRows (0, rows, wxSHEET_UpdateAll );  // this works...
	  //  } 
	  //// NOTE : (this means U val ) you dont have to UpdateRows unless the
	  ////        geometry of the table changes, so unless that has happened since
	  ////        the last OnUpdate, STOP CALLING IT! (move it to were you load the
	  ////        table...) 1-7-09 VG
	  (( stackTable*)mysheet->GetTable())->RefreshTable();

 	}
      panel->Refresh();
      // wxLogMessage( wxT("DebugStackView::OnUpdate()") );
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
bool DebugStackView::OnClose(bool deleteWindow ) 
{
//   if (!GetDocument()->Close())  /// @warn -- this may not work for a multiview document
//     return false;
  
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
      // delete m_parent;
      // return true;
    }
  GetDocument()->RemoveView(this); //multi-view close, tell the doc to stop talking to us
  return true;  
}


/** OnFind event handler
    a standard service for the exView, when the view is the 
    focused view, it may use this event handler to do view
    specific searching
 */
void DebugStackView::OnFind(wxFindDialogEvent& event) 
{
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  frame->SetStatusText("DebugStackView::OnFind");

  event.Skip();
  StkWindow *stWin = (StkWindow *)GetWindow();
  if(stWin == NULL)
  {
    return;
  }

  stWin->OnFind(event);
}


/** OnThreadStack event handler
    @param event  data from the event handler
 */
void DebugStackView::OnThreadStack (wxCommandEvent &event )
{
  // fprintf ( stderr, "DebugStackView::OnThreadStack () id = %d\n", event.GetId() ); 
  if ( event.GetId() >= IDE_DEBUG_THREAD1 && event.GetId() < IDE_DEBUG_THREAD20 )
    {
      IdeDebugDocument *ddoc = (IdeDebugDocument *) GetDocument(); // get doc for ewView
      if (ddoc)
	{
	  ddoc->SetThreadNumber ( (event.GetId() - IDE_DEBUG_THREAD1) );
	}
    }
}


/** OnCommand event handler 
    for stack wxsheet popup menu
    @param event  data from the event handler
*/
void DebugStackView::OnCommand (wxCommandEvent &event ) 
{ 
  // this wont work because this is an event handler on a 
  // stkWindow, which is NOT a DebugStackView, so even though this 
  // line compiles, it will not return a valid IdeDebugDocument...
  // IdeDebugDocument *ddoc = (IdeDebugDocument *) GetDocument();
  IdeDebugDocument *debugme = NULL;
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
  if (frame)
    debugme = (IdeDebugDocument *)frame->GetDocManager() ->FindDocument( "DebugService", ewDOCVIEW_SERVICE );

  switch ( event.GetId() )
    {
    case IDE_DEBUG_STACK1 :  // move up stack
        if (debugme )
            debugme->GetController()->stackup();  // move up in the stack
      break;
    case IDE_DEBUG_STACK2 :  // move down stack 
        if (debugme ) 
            debugme->GetController()->stackdown();  // move down in a stack
      break;
    case IDE_DEBUG_STACK3 :  // copy stack to clipboard
      {
	wxString mycontents;
	stackTable *table = debugme->GetStkTable();
	if (table)
	  {
	    int rr= 0, row=0, cc=0, col = 0; // rows and cols...
	    rr = table->GetNumberRows();
	    cc = table-> GetNumberCols();
	    for ( row=0; row<rr; row++)
	      {
		for ( col=0; col<cc; col++)
		  {           
		    wxSheetCoords foo( row, col);
		    mycontents.Append ( table->GetValue(foo) );
		    mycontents.Append ( "\t" ); // tabs separate cols
		  }
		mycontents.Append ( "\n" ); // newlines separate rows
	      }
	    mycontents.Append ( "\n" ); // add one for good measure
	  }
	
	// now stuff this into the paste buffer
	if(wxTheClipboard->Open())
	  { 
	    // This data objects are held by the clipboard,  
	    // so do not delete them in the app. 
	    wxTheClipboard->SetData( new wxTextDataObject( mycontents ) ); 
	    wxTheClipboard->Close(); 
	  }
      }
      break;
    case IDE_DEBUG_STACK4 :  // verbose mode
      {
        if (debugme) //FYI - this wont refresh until the next stack is viewed
	  {
	    stackTable *table = debugme->GetStkTable();
	    if (table)
	      {
		int got = table->getVerbose();
		if (got==0) table->setVerbose(1);
		else table->setVerbose(0); 
	      }
	  }
      }
      break;
    case IDE_DEBUG_STACK5 : // goto source (code)
      {
	stackTable *table = debugme->GetStkTable();
	if (table) 
	  {
	    UnisonSheet *sheet = (UnisonSheet*)table->GetView();
	    if ( sheet )
	      {
		int row = sheet->GetGridCursorRow(); // lookup where we are 
		
		// find the row in the database, and get out the file and line number
		// data is kept in the IdeDebugDocument StackArray
		
		debugStacks *stbl = debugme->GetStackArray();
		if (stbl)
		  {
		    int isf = stbl->IsSourceFile ( stbl->GetCurrentThread(), row );
		    if ( isf ) 
		      {
			wxString mystr = stbl->GetString ( stbl->GetCurrentThread(), row, IDE_STACK_FILE );
			wxString myline = stbl->GetString ( stbl->GetCurrentThread(), row, IDE_STACK_LINE );
			long line = 1;
			myline.ToLong ( &line );
			if (  line != wxNOT_FOUND && frame->GetDocManager() )
			  {
			    frame->GetDocManager()->CreateDocument( mystr, NULL, wxDOC_SILENT, (int)line );   
			  }
		      }
		  }
	      }
	  }
      }
      break;
    default :
      break;
    }
  event.Skip();
}

/** Changes the string in an AUI tab
    @param str string to display in tab
 */
void DebugStackView::ChangeAuiTitle( const wxString &str ) ///< for aui gui changes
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
void DebugStackView::ChangeAuiBitmap( ewViewIcons whichicon )  ///< for aui gui changes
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

DebugStackSheet::DebugStackSheet(wxWindow* parent, wxWindowID wid, const wxPoint& point,
                                         const wxSize& size, signed int style)
               : UnisonSheet(parent, wid, point, size, style)
{
}

void DebugStackSheet::DoSheetDoubleClickEvent(wxSheetEvent& ev)
{   
    IdeDebugDocument* debugme = NULL;
    IdeFrame* frame = (IdeFrame*)wxWindow::FindWindowById(IDE_IDEFRAME);
    if (!frame)
        return;

    debugme = (IdeDebugDocument*)frame->GetDocManager()->FindDocument("DebugService", ewDOCVIEW_SERVICE);
    debugStacks* stbl = debugme->GetStackArray();
    int row = GetGridCursorRow();
    if (!stbl)
        return;

    int isf = stbl->IsSourceFile (stbl->GetCurrentThread(), row);
    if (!isf)
        return;

    IdeDebugDocument* doc = NULL;
    debugme->GetProcI()-> setDup(debugme, row); 
    
    wxString mystr = stbl->GetString (stbl->GetCurrentThread(), row, IDE_STACK_FILE);
    wxString myline = stbl->GetString (stbl->GetCurrentThread(), row, IDE_STACK_LINE);
    long line = 1;
    myline.ToLong (&line);
    if (line != wxNOT_FOUND && frame->GetDocManager())
        frame->GetDocManager()->CreateDocument(mystr, NULL, wxDOC_SILENT, (int)line);   
}


//  #####                  #     #
// #     #   #####  #    # #  #  #     #    #    #  #####    ####   #    #
// #           #    #   #  #  #  #     #    ##   #  #    #  #    #  #    #
//  #####      #    ####   #  #  #     #    # #  #  #    #  #    #  #    #
//       #     #    #  #   #  #  #     #    #  # #  #    #  #    #  # ## #
// #     #     #    #   #  #  #  #     #    #   ##  #    #  #    #  ##  ##
//  #####      #    #    #  ## ##      #    #    #  #####    ####   #    #

/** StkWindow constructor */
StkWindow::StkWindow( ewView *vv, 
		      wxWindow *parentTab, 
		      const wxPoint &pt, 
		      const wxSize &sz, 
		      signed int args )
  : UnisonPanel ( vv, parentTab, wxID_ANY, pt, sz, args ),
    m_view (vv),
    m_grid(NULL) 
{

  IdeDebugDocument *ddoc = NULL;

  if (m_view) ddoc = (IdeDebugDocument*) m_view->GetDocument();

  // create sizer
  wxBoxSizer *topsizer = new wxBoxSizer(wxVERTICAL); 
  wxToolBar *stoolBar = new wxToolBar(this, IDE_DEBUG_THREAD_TB, wxDefaultPosition, 
				      wxDefaultSize, 
				      wxTB_FLAT | wxTB_NODIVIDER | wxTB_TEXT | wxTB_NOICONS,
				      "Threads" ); 

  
  if(stoolBar)
    {
      stoolBar->SetToolBitmapSize( wxSize( 17,17) );
      stoolBar->SetMargins(2, 1);
      topsizer->Add(stoolBar, 0, wxGROW);
    }
  m_grid = new DebugStackSheet( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, args );
  if (ddoc)
    m_grid->SetTable( ddoc->GetStkTable(), TRUE); 

  m_grid->Connect(wxID_ANY, wxEVT_SET_FOCUS,
                   wxFocusEventHandler(StkWindow::OnFocusWindow),(wxObject*) NULL,this);//AA.

  // the col widths should come from config...
  m_grid->SetColWidth( -1, 22 );  // set the row, col widths AFTER the table is set.
  m_grid->SetDefaultRowHeight ( 18 );
  
  // im assuming this is the correct way of initializing these widths.
  m_grid->DoSheetColSized ( IDE_STACK_LEVEL, 30 ); // level
  m_grid->DoSheetColSized ( IDE_STACK_CURRENT, 30 ); // current
  m_grid->DoSheetColSized ( IDE_STACK_ADDRESS, 75 ); // addr 
  m_grid->DoSheetColSized ( IDE_STACK_FUNCTION, 160 ); // func
  m_grid->DoSheetColSized ( IDE_STACK_FILE, 280 ); // file
  m_grid->DoSheetColSized ( IDE_STACK_LINE, 40 ); // line
  m_grid->DoSheetColSized ( IDE_STACK_FUNCADDR, 70 ); // function address
  m_grid->DoSheetColSized ( IDE_STACK_RESULTS, 30 ); // result
  m_grid->DisableDragRowSize();   	
  m_grid->DisableDragGridSize();   	
  
  topsizer->Add( m_grid, 1, wxEXPAND | wxFIXED_MINSIZE ); //magic 3-23-09  sheetSplitter
  stoolBar->Show();
  topsizer->Fit( this ); 
  SetSizerAndFit( topsizer );
}

/** OnFocusWindow() event handler
    used determine if this view is the focused window
    (does this work? )
*/
void StkWindow::OnFocusWindow( wxFocusEvent & ) 
{ 
  ewView *viewx = GetView();
  if (viewx )
    {
      ewDocManager *edm = viewx->GetDocumentManager();
      if (edm)
	edm->ActivateView( viewx, true ); 
    }
}

void StkWindow::OnFind(wxFindDialogEvent& event) 
{
  event.Skip();
    
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  TTFindReplaceDialog * dlg = (TTFindReplaceDialog*)event.GetDialog();
  frame->SetStatusText("StkWindow::OnFind");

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
void StkWindow::OnCellRightDown( wxSheetEvent& ev )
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
void StkWindow::ShowContextMenu(wxWindow* eventWindow, const wxPoint& pos, const wxSheetCoords& coords)
{
  if(eventWindow == NULL){return;}
  
  wxMenu menu (_T("Stack Operations"));
  //  menu.SetTitle (_T("Stack Operations"));
  menu.Append( IDE_DEBUG_STACK1, _T("Move Up Stack"));
  menu.Append( IDE_DEBUG_STACK2, _T("Move Down Stack"));
  menu.Append( IDE_DEBUG_STACK3, _T("Copy"));
  menu.Append( IDE_DEBUG_STACK4, _T("Toggle Verbose mode"));
  menu.Append( IDE_DEBUG_STACK5, _T("Goto Source"));
  
  eventWindow->PopupMenu(&menu, pos.x, pos.y);
}

 
//   ####    #####    ##     ####   #    #    #       ##    #####   #       ######
//  #          #     #  #   #    #  #   #     #      #  #   #    #  #       #
//   ####      #    #    #  #       ####      #     #    #  #####   #       #####
//       #     #    ######  #       #  #      #     ######  #    #  #       #
//  #    #     #    #    #  #    #  #   #     #     #    #  #    #  #       #
//   ####      #    #    #   ####   #    #    #     #    #  #####   ######  ######


int stackAdapter::SSRowToCache(int ss_row)
{
  return ss_row +1;
}
int stackAdapter::SSColToCache(int ss_col)
{
  return ss_col;
}
int stackAdapter::CacheRowToObj(int cache_row)
{
  // if less than zero, then this is the heading row
  return cache_row-1;
}
int stackAdapter::CacheColToObj(int cache_col)
{
  return cache_col;
}


/** stackTable is the data interface for docs stack database   */
stackTable::stackTable( IdeDebugDocument *doc ) 
  : LTXSheetCacheTable(),
    m_doc(doc), 
    m_verbose(0)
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

  stackAdapter *adapter = new stackAdapter();
  adapter->SetSheetTable(this);
  SetSheetAdapter(adapter);
}

/** stackTable destructor */
stackTable::~stackTable() 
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

int stackTable::getVerbose() const  // 126655
{
  return m_verbose;
}

/** GetNumberRows 
    @bug this does not appear to be called after it is
    connected up to a sheet!!!! 
    @return should return number of rows if there is a valid stack, or
    100 if ther is not.
*/
int stackTable::GetNumberRows() 
{
  // ask dd for num rows for active stack in StackArray	
  if (m_doc)
    {
      debugStacks *stbl = m_doc->GetStackArray();
      if (stbl)
	{
	  return stbl->NumRows(stbl->GetCurrentThread());  
	}
    }
  return 0;
}

int stackTable::GetNumberCols() 
{
  return IDE_STACK_LAST;
}

void stackTable::RefreshTable() 
{  
//   debugStacks *stbl = m_doc->GetStackArray();
//   if (stbl) stbl-> DebugDump();
  
  GetView()->Refresh(); // force redraw on grid???
}

void stackTable::ApplyColumnWidths()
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

void stackTable::Rebuild(bool redrawTable)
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

void stackTable::FlushCache()
{
  CacheTableWx * cacheTable = GetCacheTablePtr();
  if(cacheTable)
    {
      cacheTable->Zap();
    }
}

void stackTable::SetValue( const wxSheetCoords& coords, const wxString & ) 
{
  if  ( coords.GetRow() > IDE_STACK_ROW_NOTHING && coords.GetCol() == IDE_STACK_CURRENT ) 
    {
      // stackTable is a LTXSheetCacheTable derived from wxSheetTable
      wxSheet *mysheet = GetView(); // get wxsheet ...
      if (mysheet)
	{
	  StkWindow *paren = (StkWindow *)mysheet->GetParent()->GetParent(); // get grid parent StkWindow
	  if (paren)
	    {
	      ewView *view = paren->GetView(); // get StkWindow ewView
	      if (view)
		{
		  IdeDebugDocument *ddoc = (IdeDebugDocument *)view->GetDocument(); // get doc for ewView
		  if (ddoc)
		    {
		      ddoc->SetFrameNumber ( coords.GetRow() );
		    }
		}
	    }
	}
    }
}


wxString stackTable::GetValue( const wxSheetCoords& coords ) 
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

wxSheetCellAttr stackTable::GetAttr( const wxSheetCoords &coords, wxSheetAttr_Type kind) 
{
  LTXSheetAttrProvider *aprov = (LTXSheetAttrProvider *)GetAttrProvider();
  if (aprov)
    {
      return aprov->GetAttr( coords, kind );
    }
  return wxNullSheetCellAttr; 
}

void stackTable::makeCell( int grid_row, int grid_col ) 
{
  wxSheetCellBuilder builder(GetConfigAccess());
  CacheCellWx *cell = NULL;
  stackAdapter *adapter = GetAdapter();
  CacheTableWx *cacheTable = GetCacheTablePtr();
  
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
      if ( grid_col == IDE_STACK_LEVEL ) str1 = "Level";
      else if ( grid_col == IDE_STACK_CURRENT ) str1 = "Current";
      else if ( grid_col == IDE_STACK_ADDRESS ) str1="Address";
      else if ( grid_col == IDE_STACK_FUNCTION ) str1="Function";
      else if ( grid_col == IDE_STACK_FILE ) str1="File";
      else if ( grid_col == IDE_STACK_LINE ) str1="Line";
      else if ( grid_col == IDE_STACK_FUNCADDR ) str1="Function Address";
      else if ( grid_col == IDE_STACK_RESULTS ) str1 = "Results"; 
      //      else if (  == STKCOL_THREADID ) return "Thread id"; 
      else  str1 = ""; 
      builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(str1))); 
      //fprintf ( stderr, "stackTable::makeCell(%d,%d)1 set to %s\n", grid_row, grid_col, str1?str1:"NULL" ); 
    }
  else if (m_doc)
    {
      if ( grid_col == 0 || grid_col == 1 ) // you cant change this data
	builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(WX_READ_ONLY)); 

      debugStacks *stbl = m_doc->GetStackArray();
      if (stbl)
	{
	  int isf = stbl->IsSourceFile ( stbl->GetCurrentThread(), obj_row );
	  if ( !isf ) 
	    {
	      builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR)); // 22 GREY, 28 LIGHT GREY
	      builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(WX_STY_PLAIN)); 
	      builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(WX_READ_ONLY)); 
	    }
	  
// 	  const char *str2 = stbl->GetString ( stbl->GetCurrentThread(), obj_row, cache_col);
// 	  builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(str2)));
	  
	  if ( !isf && grid_col > IDE_STACK_CURRENT && m_verbose == 0 )
	    {
	      builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData( SHStrDup("") ) );
	    }
	  else
	    builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData( SHStrDup(stbl->GetString ( stbl->GetCurrentThread(), obj_row, cache_col) )));
	}
    }
  
  cell = builder.MakeCacheCell();
  cacheTable->SetCell(cell, cache_row, cache_col);
}