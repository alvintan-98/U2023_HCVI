/////////////////////////////////////////////////////////////////////////////
// Name:        FuncEditor.h
// Purpose:     Function Call editor
// Author:      Mylene Marquez
// Licence:	  LTX Propretiory Licence
/////////////////////////////////////////////////////////////////////////////

#include "include/dev/ToolManager.h"

#ifndef FUNCCALLEDITOR_H
  #include "FuncEditor.h"
#endif

#ifndef IDEFRAME_H
  #include "IdeFrame.h"
#endif
#ifndef SUPPORT_DLOGS_H
  #include <SupportDlogs.h>
#endif

#include <TestProg.hxx>

#include <wx/sheet/sheetspt.h>
#include <wx/sheet/sheetatr.h>
#include <wx/toolbar.h>
#include <EVSODescription.hxx>
#include <UNO_TestGroup.hxx>
#include <UTL_BaseMid.h>
#ifndef DEVICE_HXX
#include <Device.hxx>
#endif

#ifndef SUPPORT_DLOGS_H
#include <SupportDlogs.h>
#endif

#include <wx/clipbrd.h>
#include <wx/dataobj.h>

#include <FindHelper.h>//AA.
#ifndef LIMITTABLEEDITOR_H
#include "LimitTableEditor.h"
#endif
#include "GetVisibleObjectPointers.h"

extern wxString LIST_DOUBLE_CLICK_PROMPT;
extern ev_ExprDisplayMode getDisplayMode() ;
extern ev_SiteNumber getSiteNumber() ;

/// @warn REQUIRED to establish the focus control
BEGIN_EVENT_TABLE ( FuncCallWindow, wxPanel )
EVT_SET_FOCUS(              FuncCallWindow::OnFocusWindow)  // who has the focus?
EVT_SIZE(           FuncCallWindow::OnSize )
// EVT_CONTEXT_MENU(           FuncCallWindow::OnGridContextMenu)
EVT_MENU_RANGE (IDE_POPUP_TESTLIST_FIRST, IDE_POPUP_TESTLIST_LAST, FuncCallWindow::OnCommand )
END_EVENT_TABLE ()

using namespace LTXC::GUI;
extern std::vector<ToolManager::LaunchPoint> mylaunchpoints;
extern ToolManager::LaunchPoint myCharToolLaunchPoint;

/**
*                  F U N C   C A L L    W I N D O W
*/

FuncCallWindow::FuncCallWindow(ewView *vv, wxWindow *parentTab, const wxPoint& pos, 
                               const wxSize& size, signed int )
: UnisonPanel (vv, parentTab, wxID_ANY, pos, size, wxTAB_TRAVERSAL | wxNO_BORDER, wxString(wxT("FuncCallEditor"))),
m_sheet(NULL),m_oldSize(-1, -1),m_imageList(NULL)
{
  FuncCallDocument *tdoc = (FuncCallDocument *) m_view->GetDocument();

  //////////////////////////////////////////////////////////////////
  //////////////////    Main Panel is this    //////////////////////
  //////////////////////////////////////////////////////////////////

  wxBoxSizer *mainSizer = new wxBoxSizer( wxVERTICAL); 


  //////////////////////////////////////////////////////////////////
  //////////////////       Formula Bar        //////////////////////
  //////////////////////////////////////////////////////////////////

  m_command_text = new FormulaBar(this, wxID_ANY);
  m_command_text->Show();

  wxBoxSizer *formulaSizer = new wxBoxSizer( wxHORIZONTAL );
  formulaSizer->Add( m_command_text, wxSizerFlags(1).Align(wxALIGN_CENTER_HORIZONTAL).Expand() ); 
  mainSizer->Add(formulaSizer, 0, wxEXPAND );

  //////////////////////////////////////////////////////////////////
  //////////////            FuncCall                    ////////////
  //////////////////////////////////////////////////////////////////

  m_sheet = new FuncCallSheet( this, wxID_ANY, wxDefaultPosition, wxDefaultSize);
  // Set the height of a row or width of a col, -1 notation for labels
  //  use height/width = -1 to autosize from the row/col labels
  //  if ignore_min_size then set the value as is
  m_sheet->SetRowHeight( -1, 0);
  m_sheet->SetColWidth( -1, 0 );
  m_sheet->SetFormulaBar(m_command_text);
  m_sheet->SetView(m_view);

  if(tdoc)
  {
    FuncCallSheetTable *i_table = tdoc->GetTableData();
    m_sheet->SetTable(i_table, false ); // TRUE
  }

  // this is needed to establish focus in this editor, otherwise
  // the focus would be on the wxPanel, which is almost entirely
  // covered with controls....
  m_sheet->Connect(wxID_ANY, wxEVT_SET_FOCUS,
                   wxFocusEventHandler(FuncCallWindow::OnFocusWindow),(wxObject*) NULL,this);

  m_sheet->Connect(m_sheet->GetId(), wxEVT_UPDATE_UI, 
                   wxUpdateUIEventHandler (FuncCallWindow::OnUpdateUI), NULL, this );

  mainSizer->Add(m_sheet, 1, wxEXPAND );

  //////////////////////////////////////////////////////////////////
  //////////////////        Finish It        //////////////////////
  //////////////////////////////////////////////////////////////////
  SetSizerAndFit(mainSizer);
  m_command_text->SetActiveId(m_sheet->GetId());

}

FuncCallWindow::~FuncCallWindow()
{
  if(m_imageList)
  {
    delete m_imageList;
    m_imageList = NULL;
  }
}
void FuncCallWindow::OnUpdateUI( wxUpdateUIEvent& event)
{
  ewView * view = GetView();

  event.Skip(true);
}


void FuncCallWindow::refreshBlocks(bool flushCache)
{
  ewView *viewx = GetView();
  if(viewx)  // make it wake up and smell the context change?
  {
    FuncCallDocument *tdoc = (FuncCallDocument *)viewx->GetDocument();
    if(tdoc && m_sheet && flushCache && UnisonCanAccessSharedMemory())
    {
      FuncCallSheetTable *block_table = tdoc->GetTableData();
      block_table->FlushCache(); 
	  block_table->makeAll();
      m_sheet->Refresh(); //ForceRefresh ();  
    }
  }
}

// update the visualization of the block spreadsheet
void FuncCallWindow::rebuildBlocks(bool redrawTable)
{
  ewView *viewx = GetView();
  if(viewx)  // make it wake up and smell the context change?
  {
    FuncCallDocument *tdoc = (FuncCallDocument *)viewx->GetDocument();
    if(tdoc && m_sheet && UnisonCanAccessSharedMemory())
    {
      FuncCallSheetTable *block_table = tdoc->GetTableData();
      block_table->Rebuild(redrawTable);

    //  wxLogMessage( wxT("FuncCallWindow::rebuildBlocks() block_table = 0x%X"), (int)block_table );
      if(redrawTable) m_sheet->Refresh(); //ForceRefresh ();  
    }
  }
}


void FuncCallWindow::DoRefresh(int flushWhat)  // get the sheet to redraw
{
//wxLogMessage( wxT("FuncCallWindow::DoRefresh() blockSheet = 0x%X"), (int)m_sheet);
  ewView *viewx = GetView();
  if(viewx)  // make it wake up and smell the context change?
  {
    FuncCallDocument *tdoc = (FuncCallDocument *)viewx->GetDocument();
    if(tdoc)
    {
      refreshBlocks((flushWhat & FuncCallWindow::FC_REBUILD_SHEET_INFO) != FuncCallWindow::FC_REBUILD_SHEET_INFO);
    }
  }

}

void FuncCallWindow::OnSize(wxSizeEvent &event)
{
/**
*   The EVT_SIZE handler function will be called when the window
*   has been resized. You may wish to use this for frames to
*   resize their child windows as appropriate.
*
*   Note that the size passed is of the whole window: call
*   wxWindow::GetClientSize for the area which may be used by
*   the application.
*
*   When a window is resized, usually only a small part of the
*   window is damaged and you may only need to repaint that
*   area. However, if your drawing depends on the size of the
*   window, you may need to clear the DC explicitly and repaint
*   the whole window. In which case, you may need to call
*   wxWindow::Refresh to invalidate the entire window.
*/
  wxSize newSize = event.GetSize();
  if(newSize.GetWidth() != m_oldSize.GetWidth())
  {
	ewView * view = GetView();
	if(view && view->GetDocument())
	{
	  FuncCallDocument *fdoc = (FuncCallDocument*)view->GetDocument();
	  if(fdoc->IsWrapped() && UnisonCanAccessSharedMemory())
	  {
        FuncCallSheetTable * ltxTable = fdoc->GetTableData();
        ltxTable->UserChangedColumnWidth();
	  }
	}
  }

  m_oldSize = newSize;
  event.Skip(true);
}
void FuncCallWindow::OnFocusWindow( wxFocusEvent &event ) 
{ 
  // tell the docmanager that this is the focused view
  ewView *viewx = GetView();
  if(viewx)
  {
    ewDocManager *edm = viewx->GetDocumentManager();
    if(edm)
    {
      edm->ActivateView( viewx, true ); 
    }
  }
  event.Skip(); // text editor did this, we should too?
}



void FuncCallWindow::OnCommand (wxCommandEvent &event )
{
 // wxLogMessage( wxT("FuncCallWindow::OnCommand() id = %d"), event.GetId() );
  ewView *viewx = GetView();
  if(viewx)  // make it wake up and smell the context change?
  {
    FuncCallDocument *tdoc = (FuncCallDocument *)viewx->GetDocument();
    if(tdoc && tdoc->GetCommandProcessor())
    {
      tdoc->UpdateAllViews(NULL, (wxObject *)exVIEW_REASON_TEST_STRUCT);
      return;
    }
  }

  switch(event.GetId())
  {
    case IDE_POPUP_TESTLIST_CUT :
    case IDE_POPUP_TESTLIST_COPY :
    case IDE_POPUP_TESTLIST_PASTE :
      break;
  }
}


/**
*                            F u n c   C a l l    V i e w
*/

IMPLEMENT_DYNAMIC_CLASS(FuncCallView, ewView)
BEGIN_EVENT_TABLE( FuncCallView, ewView)
  EVT_MENU(COMMENTS_MENU_ID, FuncCallView::OnCommand)
  EVT_MENU( TEST_EXECUTE_ID, FuncCallView::OnCommand)

END_EVENT_TABLE ()

FuncCallView::FuncCallView(): ewView(),
m_parent(NULL),
m_panel(NULL),
cachePrivacy(stgcore::Privacy::Public)
{
  Connect( wxID_ANY, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(FuncCallView::OnCommand ) );
  Connect( wxID_ANY, wxEVT_COMMAND_FIND, wxFindDialogEventHandler( FuncCallView::OnFind));
  Connect( wxID_ANY, wxEVT_COMMAND_FIND_NEXT, wxFindDialogEventHandler( FuncCallView::OnFind));

  Connect( wxID_ANY, wxEVT_COMMAND_FIND_REPLACE, wxFindDialogEventHandler( FuncCallView::OnFind));//AA.
  Connect( wxID_ANY, wxEVT_COMMAND_FIND_REPLACE_FIND, wxFindDialogEventHandler( FuncCallView::OnFind));//AA.
  Connect( wxID_ANY, wxEVT_COMMAND_FIND_REPLACE_ALL, wxFindDialogEventHandler( FuncCallView::OnFind));//AA.
}

FuncCallView::~FuncCallView() 
{  
}
void FuncCallView::OnChangeFilename()
{
  FuncCallDocument * fdoc = (FuncCallDocument*)GetDocument();
  if(fdoc)
  {
    ChangeAuiTitle ( fdoc->GetFilename() );
  }
}

BaseSymbol * FuncCallView::GetBaseSymbol()
{
  FuncCallDocument * fdoc = (FuncCallDocument*)GetDocument();
  return(fdoc != NULL)? fdoc->GetObject(): NULL;
}  


/** OnCreate()  ewDocManager or ewDocument creates a ewView via an
    ewDocTemplate. Just after the ewDocTemplate creates the ewView, 
    it calls ewView::OnCreate. In its OnCreate member function, the
    ewView can create a ewDocChildFrame or a derived class. This 
    ewDocChildFrame provides user interface elements to view and/or 
    edit the contents of the ewDocument. By default, simply returns 
    true. If the function returns false, the view will be deleted. 
*/
bool FuncCallView::OnCreate( ewDocument *doc, signed int ) // flags)
{
  bool addpageselect = false;
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  if(frame && frame->GetSettings())
    addpageselect = frame->GetSettings()->GetBool("/Aui/AddPageSelect");

  wxAuiNotebook *editorfarm = (wxAuiNotebook *)wxWindow::FindWindowById(IDE_EDITORFARM);
  if(editorfarm && doc )
  {
    // create the menu table for this test object
    const char** data = ExprFinderMetaObject::GetMenuStrings();
    int ii = 0;
    while (data && data[ii] != NULL)
    {
      m_context_menus.Add(data[ii]);

    //  fprintf(stderr, "menu %d = %s\n", ii, data[ii]);

      ii++;
    }
    m_panel = new FuncCallWindow(this, editorfarm, wxDefaultPosition, wxDefaultSize, 0 ); // m_parent
    if(m_panel)
    {
      SetWindow(m_panel);
      wxString title;
      doc->GetPrintableName(title);
      editorfarm->AddPage( m_panel, title, addpageselect ); 
      ChangeAuiBitmap(  EwIconObject );

      return(true); // success
    }
  }
  return(false); // didnt work
}

/** Override this function to render the view on the given device context. */
void FuncCallView::OnDraw(wxDC *)
{
  // wxLogMessage( wxT("FuncCallWindow::OnDraw()") );
}

int FuncCallView::checkFunctionCall(int hint)
{
  int do_what = FuncCallWindow::FC_DO_NOTHING;

  switch(hint)
  {
    case exVIEW_REASON_CONFIG_ANY:
      {
        // check wrapping TODO: this won't be here b/c eventually the block's will have
        // this setting. if wrapping has changed, we'll have to rebuild all
        do_what |= FuncCallWindow::FC_REBUILD_SHEET_INFO;
      }
      break;
    case exVIEW_REASON_FUNC_CALL_DATA:
    case exVIEW_REASON_DISPLAY_MODE:
      {
        do_what |= FuncCallWindow::FC_REFRESH_SHEET_INFO;
      }
      break;
    case exVIEW_REASON_FUNC_CALL_STRUCT:
      {
        do_what |= FuncCallWindow::FC_REBUILD_SHEET_INFO;
      }
      break;
  }
  return(do_what);
}
bool FuncCallView::doWhat(int bits, int what)
{
  return(bits & what) == what;
}

exIdHandles FuncCallView::GetMenuHandles()
{
  exIdHandles viewMenuHandles;
  bool amCurrentView = GetDocument() == GetDocumentManager()->GetCurrentDocument(); 
  bool canExecGhost = UnisonCanExecGhost();
  bool compileInProcess = UnisonCompileInProcess();

  if (amCurrentView)
  {
    // add Find and Find Again
  //  viewMenuHandles.Add(FIND_MENU_ID);
  //  viewMenuHandles.Add(FINDAGAIN_MENU_ID);
    viewMenuHandles.Add(REPLACE_MENU_ID);//AA. 

    viewMenuHandles.Add(CLOSE_MENU_ID);


    viewMenuHandles.Add(wxID_PRINT_SETUP);
    viewMenuHandles.Add(wxID_PREVIEW);
    viewMenuHandles.Add(wxID_PRINT);
    viewMenuHandles.Add(COPY_PRIMARY_MENU_ID);
    if (canExecGhost && !compileInProcess)
    {
      viewMenuHandles.Add(TEST_EXECUTE_ID);
      viewMenuHandles.Add(CUT_MENU_ID);
      viewMenuHandles.Add(CLONE_MENU_ID);
      viewMenuHandles.Add(RENAME_MENU_ID);
      viewMenuHandles.Add(DELETE_MENU_ID);
      viewMenuHandles.Add(COMMENTS_MENU_ID);
      if (wxTheClipboard->IsSupported( wxDF_TEXT ))viewMenuHandles.Add(PASTE_MENU_ID);
    }
  }
  viewMenuHandles.Add(CLOSE_ALL_MENU_ID);
  return(viewMenuHandles);
}

exIdHandles FuncCallView::GetToolbarHandles()
{
  exIdHandles viewMenuHandles;
  bool amCurrentView = GetDocument() == GetDocumentManager()->GetCurrentDocument(); 
  bool canExecGhost = UnisonCanExecGhost();
  bool compileInProcess = UnisonCompileInProcess();

  if (amCurrentView)
  {
    // add Find and Find Again
 //   viewMenuHandles.Add(FIND_MENU_ID);
  //  viewMenuHandles.Add(FINDAGAIN_MENU_ID);
    viewMenuHandles.Add(REPLACE_MENU_ID);//AA.

    viewMenuHandles.Add(wxID_PRINT);
    viewMenuHandles.Add(COPY_PRIMARY_MENU_ID);
    if (canExecGhost && !compileInProcess)
    {
      viewMenuHandles.Add(TEST_EXECUTE_ID);
      viewMenuHandles.Add(CUT_MENU_ID);
      if (wxTheClipboard->IsSupported( wxDF_TEXT ))viewMenuHandles.Add(PASTE_MENU_ID);
    }
  }
  if(GetDocumentManager()->GetEwdvDebug() & EWDV_DEBUG_07)
  {
    wxLogMessage(wxT("FuncCallView::GetToolbarHandles %s %s"),
                 amCurrentView? "am current view" : "",
                 canExecGhost ? "can access ghost" : "");
  }

  // TODO: Add edit menu when we support the cut/copy/paste/undo etc.
  return(viewMenuHandles);
}

wxString FuncCallView::GetContextMenu(int index)
{
  if(index >=0 && index < m_context_menus.GetCount())
  {
    return m_context_menus[index];
  }

  return wxEmptyString;
}


/// callable to update the menus based upon the current state of the test editor
void FuncCallView::UpdateMenus()
{
  IdeFrame *mainFrame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
  bool amCurrentView = GetDocument() == GetDocumentManager()->GetCurrentDocument(); 
  bool canExecGhost = UnisonCanExecGhost();
  bool canAccessSharedMemory = UnisonCanAccessSharedMemory();
  bool compileInProcess = UnisonCompileInProcess();

  if(GetDocumentManager()->GetEwdvDebug() & EWDV_DEBUG_07)
  {
    wxLogMessage(wxT("FuncCallView::UpdateMenus %s %s"),
                 amCurrentView? "am current view" : "",
                 canExecGhost ? " cann exec ghost " : "");
  }

  if(mainFrame && mainFrame->GetDocManager() && GetDocument())
  {
    ex_menubar_manager * menu_bar_manager = mainFrame->GetDocManager()->GetMenuManager();
    if(menu_bar_manager)
    {
      exIdHandles viewMenuHandles;
  
      // if we're not the current view, then we're not responsible for keeping these up to date      
      if(amCurrentView)
      {
        // add Find and Find Again
        viewMenuHandles.Add(CLOSE_MENU_ID);
        viewMenuHandles.Add(COPY_PRIMARY_MENU_ID);
        menu_bar_manager->enable_on(viewMenuHandles);
  
        // now the variable stuff
        viewMenuHandles.Empty();
        viewMenuHandles.Add(CUT_MENU_ID);
        viewMenuHandles.Add(PASTE_MENU_ID);
        viewMenuHandles.Add(COMMENTS_MENU_ID);

        if(canAccessSharedMemory)
         {
           menu_bar_manager->enable_on(viewMenuHandles);
         }
         else
         {
           menu_bar_manager->enable_off(viewMenuHandles);
         }
        viewMenuHandles.Empty();

        viewMenuHandles.Add(CLONE_MENU_ID);
        viewMenuHandles.Add(RENAME_MENU_ID);
        viewMenuHandles.Add(DELETE_MENU_ID);
        viewMenuHandles.Add(TEST_EXECUTE_ID);
  
        if(canExecGhost && !compileInProcess)
        {
          menu_bar_manager->enable_on(viewMenuHandles);
        }
        else
        {
          menu_bar_manager->enable_off(viewMenuHandles);
        }
      }
    }
  }
}

void FuncCallView::UpdateToolbars()
{
  IdeFrame *mainFrame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
  bool amCurrentView = GetDocument() == GetDocumentManager()->GetCurrentDocument(); 
  bool canExecGhost = UnisonCanExecGhost();
  bool canAccessSharedMemory = UnisonCanAccessSharedMemory();
  bool compileInProcess = UnisonCompileInProcess();

  if(GetDocumentManager()->GetEwdvDebug() & EWDV_DEBUG_07)
  {
    wxLogMessage(wxT("FuncCallView::UpdateToolbars %s %s"),
                 amCurrentView? "am current view" : "",
                 canExecGhost ? "can exec ghost" : "");
  }

  if(mainFrame && mainFrame->GetDocManager() && GetDocument())
  {
    ex_toolbar_manager * tool_bar_manager = mainFrame->GetDocManager()->GetToolbarManager();
    if(tool_bar_manager)
    {
      exIdHandles viewMenuHandles;
      // don't touch anything if this is not the current view!
      if (amCurrentView)
      {
        viewMenuHandles.Add(wxID_PRINT);
        viewMenuHandles.Add(COPY_PRIMARY_MENU_ID);
        tool_bar_manager->enable_on(viewMenuHandles);

        // now the variable stuff
        viewMenuHandles.Empty();
        viewMenuHandles.Add(CUT_MENU_ID);
        viewMenuHandles.Add(PASTE_MENU_ID);
        if (canAccessSharedMemory)
        {
          tool_bar_manager->enable_on(viewMenuHandles);
        }
        else
        {
          tool_bar_manager->enable_off(viewMenuHandles);
        }

        // now different variable stuff
        viewMenuHandles.Empty();
        viewMenuHandles.Add(TEST_EXECUTE_ID);
        if (canExecGhost && !compileInProcess)
         {
           tool_bar_manager->enable_on(viewMenuHandles);
         }
         else
         {
           tool_bar_manager->enable_off(viewMenuHandles);
         }

        tool_bar_manager->update_manager(true);
      }
    }
  }
}

/** Called when the view should be updated. sender is a pointer to 
    the view that sent the update request, or NULL if no single view 
    requested the update (for instance, when the document is opened).
    hint is as yet unused but may in future contain application-specific
    information for making updating more efficient.
*/
void FuncCallView::OnUpdate(ewView *, wxObject *hint)
{
  // wxLogMessage( wxT("FuncCallWindow::OnUpdate() m_panel = 0x%X"), (int)m_panel );
 // fprintf(stderr, "Enter FuncCallView::OnUpdate hint = %d\n", (int)hint);

  int do_what = FuncCallWindow::FC_DO_NOTHING;

  if(GetEditor() )
  {
    FuncCallWindow* twin = (FuncCallWindow*)GetEditor();
    FuncCallDocument * fdoc = (FuncCallDocument*)GetDocument();


    /// HACK ALERT!!!!!
    /// This is a hack I had to put in. Basically, it avoids a hole in the source breakpoint flags
    /// when we are in the source editor and breakpoint changes are made. Some how, some one else
    /// gets the semaphore and we're deadlocked.
    
    /// TODO: due to the lack of reliable AtSourceBreakpoint, we'll ignore the message for the following hints
    std::intptr_t theHint = reinterpret_cast<std::intptr_t>(hint);
    if(theHint == exVIEW_REASON_BRK_ANY 
       || theHint == exVIEW_REASON_BRK_ADD 
       || theHint == exVIEW_REASON_BRK_DEL 
       || theHint == exVIEW_REASON_BRK_STATE
       || theHint == exVIEW_REASON_DEBUGGER_ANY)
    {
      return;
    }

    UpdateMenus();
    UpdateToolbars();
    ChangeAuiBitmap( EwIconObject );  ///< for aui gui changes

    IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
    if( !UnisonCanAccessSharedMemory())
      {
        return;
      }

    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};

	if (tryShmLock)
	{
	  if (!fdoc->ValidBaseSymbol())
	  {
		// pretty much nothing we can do here. We need OnIdle to come through and close this
		// down
		return; // 152294 2014-03-06
	  }

	  if (theHint == exVIEW_REASON_GLOBAL_REFRESH)
	  {
		fdoc->GlobalRefresh();
		return;
	  }

	  // in the case of exVIEW_REASON_CONFIG_ANY, we have to find out if the view's
	  // structural settings have changed
	  do_what |= checkFunctionCall(theHint);

	  // we need to decide what to do about the message. The hint tells us why we
	  // we are called. However, we need to decide where to act upon it, whether
	  // to do a complete flush and rebuild, or whether to flush just the stored values
	  // and redraw.

	  // now work our way through the do_what bits
	  if(doWhat(do_what, FuncCallWindow::FC_REBUILD_SHEET_INFO))
	  {
		// twin->rebuildBlocks(doWhat(do_what, FuncCallWindow::FC_REBUILD_SHEET_INFO));
		twin->rebuildBlocks(false);
	  }
	  twin->DoRefresh(do_what);
	}
  }
}

///< for aui gui changes 
void FuncCallView::ChangeAuiTitle( const wxString &str )  
{
  // lookup just wtf this things is...
  wxAuiNotebook* ctrl = (wxAuiNotebook*)m_panel->GetParent();
  if(ctrl && GetWindow() != NULL )
  {
    int page = ctrl->GetPageIndex(m_panel);
    if( page >= 0 )
    { 
      ctrl->SetPageText ( page, str);
    }
  }
}

void FuncCallView::ChangeAuiBitmap( ewViewIcons whichicon ) ///< for aui gui changes
{
  wxAuiNotebook* ctrl = (wxAuiNotebook*)m_panel->GetParent();
  if(ctrl && GetWindow() != NULL )
  {
    int page = ctrl->GetPageIndex(m_panel);
    if( page >= 0 )
    {
      // When executing (see UnisonCanExecGhost below), not likely to get semaphore
      // without waiting, so just try to get it. If not, use the cached value
      // as it's not worth holding up execution to change the icon...and there isn't
      // user runtime privacy methods so not worth checking.
      SharedMemory::lock tryShmLock {SharedMemory::try_to_lock};
      if (tryShmLock) 
      {
        BaseSymbol * bs = GetBaseSymbol();
        if (bs)
          cachePrivacy = bs->GetDerivedPrivacy();
      }
      int icon;
      if (cachePrivacy == stgcore::Privacy::Private)
        icon = MINI_16x16_LOCK;
      else
        icon = UnisonCanExecGhost() ?  MINI_FUNCCALL : MINI_LOCKED_FUNCCALL;
      wxBitmap m_bitmap = wxBitmap( mini2xpm(icon) ); // tab_object_xpm ); break;
      if( !m_bitmap.IsOk() )
			{
        m_bitmap = wxArtProvider::GetBitmap( wxART_MISSING_IMAGE );
			}
      ctrl->SetPageBitmap  ( page, m_bitmap );
    }
  }
}



/** Implements closing behaviour. The default implementation calls 
    ewDocument::Close to close the associated document. Does not delete 
    the view. The application may wish to do some cleaning up operations 
    in this function, if a call to ewDocument::Close succeeded. For 
    example, if your views all share the same window, you need to 
    disassociate the window from the view and perhaps clear the window. 
    If deleteWindow is true, delete the frame associated with the view. 
*/
bool FuncCallView::OnClose(bool deleteWindow )
{
  if(!GetDocument()->Close())
    return(false);

  Activate(false);

  FuncCallDocument * doc = (FuncCallDocument*)GetDocument();
  doc->UnregisterObjects();

  if(deleteWindow)
  {
    // tell the aui to remove the page this view occupies
    wxAuiNotebook* ctrl = (wxAuiNotebook*)m_panel->GetParent();
    if(ctrl && GetWindow() != NULL)
    {
      int page = ctrl->GetPageIndex(m_panel);
      if( page >= 0 )
      {
        ctrl->DeletePage(page);
        SetWindow(NULL);
        return(true);
      }
    }
    //     delete m_parent;
    //     return true;
  }
  return(true);
}


void FuncCallView::OnFind(wxFindDialogEvent& event) // find event handlers 3-15-07 VG
{
  event.Skip();

  FuncCallWindow *funcCallWindow = (FuncCallWindow *)GetWindow();
  if(funcCallWindow == NULL)
  {
    return;
  }
  FuncCallSheet * sheet = (FuncCallSheet*)funcCallWindow->GetSheet();
  if(sheet == NULL)
   {
     return;
   }

  sheet->OnFind(event);
}


wxString FuncCallView::GetSelection()//AA.
{
  wxString value= "";

  FuncCallWindow *funcWindow = (FuncCallWindow *)GetWindow();
  if(funcWindow == NULL)
    return "";

  FuncCallSheet* sheet = (FuncCallSheet*)funcWindow->GetSheet();
  wxSheetCoords coords = sheet->GetGridCursorCell();
  
  LTXSheetCacheTable* table = (LTXSheetCacheTable*)sheet->GetTable();

  if(table)
  {
    value = table->GetString(coords);
  }

  return value;
}


#include <wx/clipbrd.h>
#include <wx/dataobj.h>

// edit event handlers
void FuncCallView::OnCommand (wxCommandEvent &event )
{
  if( !UnisonCanAccessSharedMemory() )
    {
        return;
    }

  bool amCurrentView = GetDocument() == GetDocumentManager()->GetCurrentDocument(); 
  wxWindow *eventobject = (wxWindow*)event.GetEventObject();
  if(m_panel)
  {
    if(amCurrentView && event.GetId() == COMMENTS_MENU_ID)
    {
      // this is either coming in from the FuncCallView 
      FuncCallDocument * fdoc = (FuncCallDocument*)GetDocument();
      ewObjectCommentDialog(GetEditor(), fdoc->GetObject());

      // instruct event processing that we have dealt with this event 
       // and to go away and never darken our doors again.
       event.Skip(false);
    }
    else if(amCurrentView && event.GetId() == TEST_EXECUTE_ID)
    {
      FuncCallDocument * fdoc = (FuncCallDocument*)GetDocument();
      if (fdoc && fdoc->GetObject())
      {
        UTL_FunctionCall * fc = (UTL_FunctionCall*)fdoc->GetObject();
        SharedMemory::lock shmLock; // replaced trsemc
        fc->DoExecute();
      }
    }
    else
    {
      event.Skip(); // let the docmanager handle this event
    }
  }
}


/**
*             F U N C   C A L L   D O C U M E N T
*/

/** @note the IMPLEMENT_DYNAMIC_CLASS(className, baseClassName) is
    used in a C++ implementation file to complete the declaration 
    of a class that has run-time type information, and whose 
    instances can be created dynamically.
 */
IMPLEMENT_DYNAMIC_CLASS(FuncCallDocument, ewDocument)


FuncCallDocument::FuncCallDocument()
:ewDocument (),
m_table(NULL),
m_func_call_obj(NULL),
m_func_obj_name()
{
  IdeConfigAccess * access = NULL;
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  if(frame)
  {
    access = frame->GetConfigAccess();
  }

  m_table = new FuncCallSheetTable(access);
}

FuncCallDocument::~FuncCallDocument()
{
  m_table = NULL;
  m_func_call_obj = NULL;
}

void FuncCallDocument::RegisterObjects()
{
// Don't Register or UnRegister...it looks like it works on a BaseSymbol, but
// in the current implementation, it Registers/UnRegister(the dangerous one) the WHOLE 
// of TestTool from BaseSymbol update notifications. Not just this doc/BaseSymbol.

//   SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
//   if(UnisonCanAccessSharedMemory() && tryShmLock)
//   {
//   if(m_func_call_obj && WindowID != 0 && !m_func_call_obj->AmIRegistered())
//   {
//     m_func_call_obj->Register();
//   }
// }
}
// 152294 MEM returns true if its basesymbol is still valid
bool FuncCallDocument::ValidBaseSymbol(bool checkEmpty)
{
  if (checkEmpty && m_func_obj_name.IsEmpty())
    return true;

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock)
  {
    if(!m_func_obj_name.IsEmpty())
    {
	  // 152294 MEM
	  BaseSymbol * bs = FindVisibleObjectPointer( m_func_obj_name.c_str() );
      return ( bs != NULL && bs == m_func_call_obj );      
    }
  }
  return false; // we should only be calling this from the client message processing so, I assume that we have the semaphore.
}

void FuncCallDocument::UnregisterObjects()
{
// Don't Register or UnRegister...it looks like it works on a BaseSymbol, but
// in the current implementation, it Registers/UnRegister(the dangerous one) the WHOLE 
// of TestTool from BaseSymbol update notifications. Not just this doc/BaseSymbol.

//   SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
//   if(UnisonCanAccessSharedMemory() && tryShmLock)
//   {
//   if(m_func_call_obj && WindowID != 0 && m_func_call_obj->AmIRegistered())
//   {
//     m_func_call_obj->UnRegister(WindowID);
//   }
// }
}
bool FuncCallDocument::OnClientMessage(void * client_obj_ptr, int16 message1, int16 message2,
                                       int16 message3, int16 message4, int16 message5)
{

  bool wasHandled = false;
  BaseSymbol * objPtr = (BaseSymbol *)client_obj_ptr;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};

  switch(message1)
  {
    // the BaseSymbol sends out a EV_FUNCTION_CALL as the Notify message (???) but that's ok because of the
    // potential for a double message with test objects in flownodes (keeps all the handling the same)
    // So, we only react to this that's why I didn't ask to have this changed... 2009-07-14 MEM
    case EV_FUNCTION_CALL:

          // there will be no change to this document if it is at a break point.
      if(UnisonCanAccessSharedMemory() && tryShmLock)
        {
          if(GetObject() == objPtr)
          {
            wxString title = objPtr->GetName();
            SetFilename(title, true);
          }
        }
      break;
    case EV_DISPLAY_SITE_CHANGE : // multisite work
      if(UnisonCanAccessSharedMemory() && tryShmLock)
      {
        UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_FUNC_CALL_DATA);
      }
      wasHandled = true;
     break;

    case EV_INTERTOOL:
      {
        if(GetObject() == objPtr && UnisonCanAccessSharedMemory() && tryShmLock)
        {
        switch( message2)
        {
          case UTL_FunctionCall::STRUCTURE_CHANGED:
            {
              UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_FUNC_CALL_STRUCT);
              // wxLogMessage(wxT("FuncCallDocument::OnClientMessage STRUCTURE_CHANGED "));
              wasHandled = true;
            }
            break;
          case UTL_FunctionCall::VALUE_CHANGED:
            {
              UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_FUNC_CALL_DATA);
              // wxLogMessage(wxT("FuncCallDocument::OnClientMessage VALUE_CHANGED "));
              wasHandled = true;
            }
            break;
        }
      }               
      }               
      break;

	case EV_TEST_PROG:
		switch( message2)
		{
		  case EV_TP_NT_SHOW_STATE:
		  case EV_TP_NT_BREAK:
		  case EV_START_OF_TEST:
		  case EV_END_OF_TEST:
  			  UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_FUNC_CALL_DATA);
  		  	wasHandled = true;
  		  break;
    }
    break;

  }
  return(wasHandled);
}

FuncCallSheetTable *FuncCallDocument::GetTableData() 
{
  return(m_table);
}


UTL_FunctionCall *FuncCallDocument::GetObject() 
{
  return(m_func_call_obj);
}

// load,new,close? will call this to change the 
// test object context.
int FuncCallDocument::SetObject( UTL_FunctionCall *fc )
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock)
  {
  if(m_func_call_obj != NULL && m_func_call_obj != fc && WindowID != 0 && m_func_call_obj->AmIRegistered())
  {
    m_func_call_obj->UnRegister(WindowID);
  }

  m_func_obj_name = wxEmptyString;
  m_func_call_obj = fc;
  if(m_func_call_obj != NULL)
  {
    // 147126 MEM 02-27-2013 Check the TestTool's pesistent value for the tag name.
    // if set, then just tell the EV_CURP what the new value should be.
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    if(frame)
    {
      bool show_tag_name = frame->GetSettings()->GetBool(wxT("/TestEditor/TagName"));
      if(EV_CURTP->GetShowTagName() != show_tag_name)
      {
        EV_CURTP->SetShowTagName(show_tag_name);
      }
      m_func_call_obj->SetShowTagName(show_tag_name);
    }

    m_func_call_obj->IsBeingLoadedByTheTool(); // MEM 2009-10-12 126820
    m_func_obj_name = m_func_call_obj->GetName();
  }


  m_table->SetObject( fc );
  RegisterObjects();
  }
  return(0);
}


// Since text windows have their own method for saving to/loading from files,
// we override OnSave/OpenDocument instead of Save/LoadObject

/** Constructs an output file stream for the given filename (which must
    not be empty), and calls SaveObject. If SaveObject returns true, the
    document is set to unmodified; otherwise, an error message box is
    displayed.
*/
bool FuncCallDocument::OnSaveDocument( const wxString& ) // filename
{
  // doesnt need to implement save 
  return(true);
}

/// returns true if ANY of the blocks are wrapped.
bool FuncCallDocument::IsWrapped()
{
  FuncCallSheetTable *table = GetTableData();
  if(table)
  {
	FuncCallSheetAdapter* adapter = table->GetFuncCallSheetAdapter();
	if(adapter)
	{
      return(adapter->IsWrapped());
	}
  }
  return(false);
}


void FuncCallDocument::GlobalRefresh()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock)
  {
  // we need to recover from the global refresh
  UTL_FunctionCall * fun_call_obj = (UTL_FunctionCall*)TR_FindSymbol(m_func_obj_name);
  SetObject( fun_call_obj );
}
}

/** Constructs an input file stream for the given filename (which must 
    not be empty), and calls LoadObject. If LoadObject returns true, the
    document is set to unmodified; otherwise, an error message box is 
    displayed. The document's views are notified that the filename has 
    changed, to give windows an opportunity to update their titles. All 
    of the document's views are then updated.
 */
bool FuncCallDocument::OnOpenDocument(const wxString& filename)
{

  UTL_FunctionCall *fun_call_obj = NULL;
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock)
  {
  fun_call_obj = (UTL_FunctionCall*) TR_FindSymbol ( filename.c_str() );
  m_func_obj_name = filename;
  }
  if( fun_call_obj == NULL )  // if it fails, return false
  {
    SetObject( NULL );
    SetFilename( "", true);
    //	Modify(false);
    //	UpdateAllViews(NULL,(wxObject*)exVIEW_REASON_TEST_STRUCT);
    return(false);
  }

  // if it loaded, continue.
  SetObject( fun_call_obj );
  SetFilename(filename, true);
//	Modify(false);
  return(true);
}


/** The default implementation calls OnSaveModified and
    DeleteContents, makes a default title for the document, 
    and notifies the views that the filename (in fact, the 
    title) has changed. 

    116488 needed to add new object naming...
    Hmmm this happens too late in the sequence.
*/
bool FuncCallDocument::OnNewDocument()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock)
  {
  // fix the tab, both the filename and (document)title are valid
  if(GetFirstView())
    ((FuncCallView*)GetFirstView())->ChangeAuiTitle ( GetFilename() );


  UTL_FunctionCall *fun_call_obj = (UTL_FunctionCall *)new(BASE_SHMINFO) UTL_FunctionCall( GetFilename().c_str() ); 
  // if it loaded, continue.
  SetObject( fun_call_obj );
  }
  // if it works return true, otherwise return false.
  return(true);
}



/**   You may need to override this if your document view maintains
      its own record of being modified (for example if using wxTextWindow
      to view and edit the document).
      @return  true if the document has been modified since the
      last save, false otherwise.
*/
bool FuncCallDocument::IsModified(void) const
{
  // object are fuuny about modified, they only need
  // to note this for undo...
  return(false);
}

/** You may need to override this if your document view maintains its
    own record of being modified (for example if using wxTextWindow to
    view and edit the document).
    @param mod  Call with true to mark the document as modified
    since the last save, false otherwise. 
*/
void FuncCallDocument::Modify(bool mod)
{  
  ewDocument::Modify(mod);
  /// @bug what to do about this! the STC has no DiscardEdits type function - do we care?
}

void FuncCallDocument::DebugDump()
{
  if( !UnisonCanAccessSharedMemory() )
  {
    return;
  }

  wxLogMessage( wxT("FuncCallDocument::DebugDump()") );
  wxLogMessage( wxT("FuncCallSheetTable = 0x%tX"), (uintptr_t)m_table);
  if(m_table)
  {
    wxLogMessage( wxT("\t-UTL_FunctionCall = 0x%tX"), (uintptr_t)(m_table->GetObject()) );
    wxLogMessage( wxT("\t-Rows = %d"), m_table->GetNumberRows() );
    wxLogMessage( wxT("\t-Cols = %d"), m_table->GetNumberCols() );
  }
  wxLogMessage( wxT("UTL_FunctionCall = 0x%tX"), (uintptr_t)GetObject() ); 
  wxLogMessage( wxT("view = 0x%tX"), (uintptr_t)GetFirstView());
  if(GetFirstView())
  {
    wxLogMessage( wxT("\t-panel = 0x%tX"), (uintptr_t)(((FuncCallView*)GetFirstView())->GetEditor()) );
  }
}

//Rename m_func_obj_name variable  SPR155341 31.10.2014 Lidia
void FuncCallDocument::RenameObject(BaseSymbol*bs)  
{
	if (bs->GetName() != NULL) {
      if (!m_func_obj_name.IsSameAs(bs->GetName()) && bs->GetType() == EV_FUNCTION_CALL) {
	    m_func_obj_name=bs->GetName();
	  }
	}
}

FuncCallSheetAdapter::FuncCallSheetAdapter() 
: m_spannedCells(NULL), m_wrapIt(false), m_min_col_width(90),m_max_col_width(200),
 m_funccall_wrapper(NULL)
{
}

FuncCallSheetAdapter::~FuncCallSheetAdapter()
{
  if(m_spannedCells) delete m_spannedCells;m_spannedCells = NULL;
  if(m_funccall_wrapper) delete m_funccall_wrapper;m_funccall_wrapper = NULL;

}
CacheDisplayWrapper * FuncCallSheetAdapter::ResetWrapper()
{
  if(m_funccall_wrapper)
  {
    delete m_funccall_wrapper;
    m_funccall_wrapper = NULL;
  }
  m_funccall_wrapper = new CacheDisplayWrapper();
  return(m_funccall_wrapper);
}

int FuncCallSheetAdapter::GetNumberRows()
{
  if(m_funccall_wrapper){
    return(m_funccall_wrapper->GetNumDisplayRows());
  }
  return(0);
}
int FuncCallSheetAdapter::GetNumberCols()
{
  if(m_funccall_wrapper){
    return(m_funccall_wrapper->GetNumDisplayCols());
  }
  return(0);
}
/// convenience function to get the test window from the wxsheet
FuncCallWindow * FuncCallSheetAdapter::GetFuncCallWindow()
{
  FuncCallSheetTable * sheetTable = GetFuncCallSheetTable();
  return(sheetTable->GetFuncCallWindow());
}

/// Clears the spanned blocks and applies the newly defined span blocks
void FuncCallSheetAdapter::applySpanning()
{
  wxSheetSelection* sel = GetSpanSelection();
  FuncCallSheetTable * sheetTable = GetFuncCallSheetTable();

  if(sheetTable && sheetTable->HasSpannedCells())
  {
    sheetTable->clearSpans();
  }
  if(sel && sheetTable)
  {
    sheetTable->GetView()->SetDefaultColWidth(m_max_col_width);
    sheetTable->UpdateSheetRowsCols();
    int max_sel = sel->GetCount();
    for(int index = 0; index < max_sel; index++)
    {
      const wxSheetBlock& block = sel->GetBlock(index);
      sheetTable->SetCellSpan(block);
    }
  }
}

/// Based upon the contents of the wrapper, create the spanned blocks for  the sheet
void FuncCallSheetAdapter::makeSpans()
{
  if(m_spannedCells != NULL)
  {
	  delete m_spannedCells;
	  m_spannedCells = NULL;
  }
  if( m_funccall_wrapper == NULL){
    return;
  }

  int sheet_row = 0;
  int num_display_rows = GetNumberRows();
  int num_groups = m_funccall_wrapper->GetNumGroups();
  if(num_display_rows > 0 && num_groups > 0)
  {
    for(int group = 0; group < num_groups; group++)
    {
      CacheDisplayGroup * displayGroupPtr = m_funccall_wrapper->GetDisplayGroup(group);
      if(displayGroupPtr)
      {
        int num_rows = displayGroupPtr->GetDisplayRowCount();
        if(displayGroupPtr->GroupId() != -1)
        {
          if(m_spannedCells == NULL) m_spannedCells = new wxSheetSelection();
          //-----------------------------          start_row, start_column, row count, column count
          m_spannedCells->SelectBlock(wxSheetBlock(sheet_row, 0, num_rows, 1), false);
        }
        sheet_row += num_rows;
      }
    }
  }
}

bool FuncCallSheetAdapter::SSCoordsToCacheCoords(int ss_row, int ss_col, int& cache_row, int& cache_col)
{
  if(m_funccall_wrapper)
  {
    return(m_funccall_wrapper->SSCoordsToCacheCoords(ss_row, ss_col, cache_row, cache_col));
  }
  return(false);
}


/// Do what is necessary to display the context in the currently available space.
/// Clears the adapter map and determines the new map and spanning.
void FuncCallSheetAdapter::Rebuild()
{
  int cache_row = 0;// part of the cache coordinates and should never start over.
  CacheDisplayWrapper * wrapper = GetWrapper();
  FuncCallSheetTable * ltxTable = GetFuncCallSheetTable();
  if(wrapper == NULL || ltxTable == NULL || ltxTable->GetView() == NULL || ltxTable->GetCacheTablePtr() == NULL )
  {
    return;
  }
  wxSheet * sheet = ltxTable->GetView();
  int sheet_width = 0, sheet_height = 0; // determine the width of the sheet so we know how to wrap
  sheet->GetClientSize(&sheet_width, &sheet_height);

  int min_column_width = GetMinColBoundary();
  int max_column_width = GetMaxColBoundary();

  CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
  wxClientDC dc(wxTheApp->GetTopWindow()); // used later in the determination of text width
  wxSheetCellAttr * attr = NULL; // for now, we will only support 1 size of font in the sheet

  // these will pertain to the whole sheet
  wxArrayInt userWidths =  ltxTable->GetUserColumnWidths();
  wxArrayInt columnWidths = ltxTable->GetColumnWidthsArray();
  columnWidths = userWidths;

  int max_valid_column = 0; // determines how wide to make the spreadsheet
  m_wrapIt = false;

  // first we have to determine IF we need to rebuild the wrapper

  // rebuilding the wrapper means updating the max columns on all of the groups.
  int num_groups = wrapper->GetNumGroups();
  for(int group = 0; group < num_groups; group++)
  {
    CacheDisplayGroup* displayGroupPtr = wrapper->GetDisplayGroup(group);
    if(displayGroupPtr)
    {
      int max_group_column = 0;
      int num_cache_rows = displayGroupPtr->GetNumCacheRows();
      int num_cache_cols = displayGroupPtr->GetNumCacheCols();

      // safest easiest way to make sure the arrays are of max width. since I don't want to go
      // the object for any of this data.
      columnWidths.SetCount(num_cache_cols, -1);
      userWidths.SetCount(num_cache_cols, -1);

      for(int row = 0; row < num_cache_rows; row++, cache_row++)
      {
        int cursor = 0;
        for(int col = 0; col < num_cache_cols; col++)
        {
          CacheCellWx * cell = cacheTable->GetCell(cache_row, col);

          // we should only need to go through this once to ge a proper dc
          if(cell && attr == NULL)
          {
            SheetTechCell * sheetTech = cell->GetSheetTechHandler();
            if(sheetTech)
            {
              attr = sheetTech->FetchCellAttrPointer();
              if(attr)
              {
                dc.SetFont(attr->GetFont());
              }
            }         
          }

          ////////////////////////////////////////////////////////////////////////////////////////////////////////
          // 1. Adjust the column widths as follows:
          // 1b.if the currently stored width for the current column is < 0 
          // AND (cursor < sheet_width or NOT wrapping or it's a block heading/value row), then we need to calcualte a new width
          // 1b.else if the cache_row < 4 AND (cursor < sheet_width or NOT wrapping or it's a block heading/value row),
          // then we need to recalculte the width and take the max (<4 is somewhat arbitrary, 
          // but works nicely and the stake holders have agreed to it.)
          // 1c else live with it so no work is needed
          ////////////////////////////////////////////////////////////////////////////////////////////////////////

          m_wrapIt = displayGroupPtr->IsWrapped()? true : m_wrapIt;

          int stored_col_width = columnWidths[col];        
          if((stored_col_width < 0 || (cache_row < 4 && userWidths[col] == -1)) 
             && (cursor < sheet_width || !displayGroupPtr->IsWrapped() || displayGroupPtr->IsBlockHeading()))
          {
            int calculated_width = CalculateCellWidth(cell, &dc, min_column_width, max_column_width, stored_col_width);
            columnWidths[col] = max(calculated_width, stored_col_width);
          }

          ////////////////////////////////////////////////////////////////////////////////////////////////////////
          // 2. Determine if to add column to the group (or will it wrap below)
          // 2a. If this is a block heading or value, then add it.
          // 2b. If the block is NOT wrapped, then add it.
          // 2c. if the currently stored width for the current column is > 0 
          //                AND the cursor + _ColumnWidths[col] < sheet_width, then add it.
          // 2d. else it will be wrapped below.
          ////////////////////////////////////////////////////////////////////////////////////////////////////////
          if(displayGroupPtr->IsBlockHeading() || !displayGroupPtr->IsWrapped() || col < FUNCCALL_HEADING_WIDTH
             || (columnWidths[col] > 0 && columnWidths[col] + cursor < sheet_width))
          {
            // this is the global column widths and max column. That is, it is all of the blocks
            // and will be applied to the spreadsheet as part of its dimensions
            max_valid_column = (max_valid_column < col)?col:max_valid_column;

            // each group  must maintain its own knowledge of what its max column will be since it 
            // is dependent upon the block's wrapping setting and how many columns the group contains
            max_group_column = (max_group_column < col)?col:max_group_column;
          }

          // adjust the width
          cursor += columnWidths[col];
        }
      }
      displayGroupPtr->SetMaxColumn(max_group_column);
    }
  }

  // we will never go beyond this many columns
  wrapper->CalculateDisplay(max_valid_column+1); // the +1 is to convert from index to count
  // wrapper->DebugDump();

  ltxTable->UpdateSheetRowsCols(wxSHEET_UpdateAll);

  /// put the building of the span blocks here
  makeSpans();
}


///////////////////////////////////////////////////////////////////////////////////////////
// 
//                       F u n c C a l l   S h e e t   T a b l e
// 
///////////////////////////////////////////////////////////////////////////////////////////

FuncCallSheetTable::FuncCallSheetTable(LTXConfigAccess *access)
: LTXSheetCacheTable (), m_func_call_obj (NULL), m_default_cell(NULL),
   m_formula_string()
{
  CacheTableWx * cacheTable = new CacheTableWx();
  SetCacheTablePtr(cacheTable);
  SetConfigAccess(access);

  LTXSheetAttrProvider *myattrp = new LTXSheetAttrProvider;
  myattrp->SetGridTablePtr(this);
  SetAttrProvider( myattrp, true );

  FuncCallSheetAdapter * adapter = new FuncCallSheetAdapter();
  adapter->SetSheetTable(this);
  SetSheetAdapter(adapter);
  _ColumnWidths.Empty();
  m_default_cell = makeDefaultCell(0);
  m_insensitive_default_cell = makeDefaultCell(1);
}

FuncCallSheetTable::~FuncCallSheetTable()
{
  freeDefaultCell(0);
  freeDefaultCell(1);

} 
/**
 * doViewRebuild updates the CacheDisplayWrapper, tree, and spanning. It applies
 * any column width changes.
 */
void FuncCallSheetTable::doViewRebuild()
{
  FuncCallSheetAdapter* adapter = GetFuncCallSheetAdapter();
  if(adapter)
  {
    // The cache table stays. We have to recalulate the display stuff, this is done with out
    // rebuilding the cache by determining the new wrap mapping if necessary
	adapter->Rebuild();
    adapter->applySpanning();

    // now update the actual column widths.
    ApplyColumnWidths();
  }
}
void FuncCallSheetTable::UserChangedColumnWidth()
{
  // when the user changes the column widths, all we have to do is update 
  // the view, but not the cache.
  doViewRebuild();
}

bool FuncCallSheetTable::HasExprFinder(ExprFundementalType fund)
{
  switch(fund)
  {
    case EXPR_NONE:
    case EXPR_ANY:
    case EXPR_BASIC_CPLUSPLUS:
    case EXPR_PARAMETRIC_TEST:
    case EXPR_FUNCTIONAL_TEST:
    case EXPR_ILLEGAL_TYPE:
    case EXPR_ARRAY:
    case EXPR_SHMPTR:
      return false;
  }
  return true;
}
bool FuncCallSheetTable::HasAStringFinder(ExprFundementalType fund)
{
  return fund == EXPR_STRING;
}

bool FuncCallSheetTable::HasA(const wxSheetCoords& coords, FuncCallSheetTable::FuncCallCellAttributes attr)
{
  CacheTableWx * cacheTable = GetCacheTablePtr();
  CacheCellWx * cell = cacheTable->GetCell(coords.GetRow(), coords.GetCol());
  return(HasA(cell, attr));
}

bool FuncCallSheetTable::HasA(CacheCellWx * cell, FuncCallSheetTable::FuncCallCellAttributes attr)
{
  if(cell)
  {
    int spare1 = cell->GetSpare1();
    return(spare1 & attr);
  }
  return(false);
}

void FuncCallSheetTable::clearSpans()
{
  // clear selection
  if(m_spannedCells)
  {
    m_spannedCells->Clear();
  }
}

/// helper function to get access to this test window
FuncCallWindow * FuncCallSheetTable::GetFuncCallWindow()
{
  FuncCallSheet *sheet = (FuncCallSheet *)GetView(); // get wxsheet we use ..
  return(sheet->GetFuncCallWindow());
}

void FuncCallSheetTable::ApplyColumnWidths()
{
  FuncCallSheet * sheet = (FuncCallSheet*)GetView();
  if(sheet == NULL){
    return;
  }
  int num_cols = GetNumberCols();
  _ColumnWidths.SetCount(num_cols, -1);
  wxArrayInt userWidths = GetUserColumnWidths();
  userWidths.SetCount(num_cols, -1);

  int col = 0;
  sheet->BeginBatch();
  // regardless whether this is wrapped or not, use what we can
  for(col = 0; col < num_cols; col++)
  {
    // first copy the value into the combined column widths list
    if(userWidths[col] > 0)
    {
      _ColumnWidths[col] = userWidths[col];
    }

    // now figure out what to do about it.
    if(_ColumnWidths[col] > 0) sheet->SetColWidth(col, _ColumnWidths[col]);
    else sheet->AutoSizeCol(col, false);
  }

  sheet->EndBatch();
}


int FuncCallSheetTable::GetNumberRows()
{
  FuncCallSheetAdapter * adapter = GetFuncCallSheetAdapter();

//   wxLogMessage( wxT("FuncCallSheetTable::GetNumberRows(), m_func_call_obj=0x%X "), (int)m_func_call_obj );
  if(adapter)
  {
    return(adapter->GetNumberRows());
  }
  else if(m_func_call_obj)
  {
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if(UnisonCanAccessSharedMemory() && tryShmLock)
    {
    int nrows = m_func_call_obj->GetNumCellRows();
    if(nrows > 0)
    {
      return(nrows);
    };
  }
  }
  return(1);
}

int FuncCallSheetTable::GetNumberCols()
{
//   wxLogMessage( wxT("FuncCallSheetTable::GetNumberCols(), m_func_call_obj=0x%X "), (int)m_func_call_obj );
  FuncCallSheetAdapter * adapter = GetFuncCallSheetAdapter();
  if(adapter)
  {
    return(adapter->GetNumberCols());
  }
  return(2);
}

UTL_FunctionCall *FuncCallSheetTable::GetObject() 
{
//   wxLogMessage( wxT("FuncCallSheetTable::GetObject(), m_func_call_obj=0x%X "), (int)m_func_call_obj );
  return(m_func_call_obj);
}


void FuncCallSheetTable::UpdateSettings()
{
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  IdeSettings *settings = frame->GetSettings();  

  FuncCallSheetAdapter* adapter = GetFuncCallSheetAdapter();
  if(adapter && settings)
  {
    adapter->SetColumnBoundaries(settings->GetLong("/TestEditor/ColumnWidth/Minimum"),
                             settings->GetLong("/TestEditor/ColumnWidth/Maximum"));
  }
}

void FuncCallSheetTable::Rebuild(bool redrawTable)
{
  FuncCallSheet * sheet = (FuncCallSheet*)GetView();
  FuncCallSheetAdapter * adapter = GetFuncCallSheetAdapter();

  sheet->BeginBatch();

  // keep this upt to date with any possible configuration changes
  freeDefaultCell(0);
  freeDefaultCell(1);
  m_default_cell = makeDefaultCell(0);
  m_insensitive_default_cell = makeDefaultCell(1);

  // since this is a complete rebuild, dump the cache and the wrapper map
  FlushCache();

  /// TODO: this uses the adapter which hasn't been updated
  // updateColumnWidths();

  // makes the cachetable contents and the test wrapper map contents
  makeAll();

  adapter->applySpanning();

  ApplyColumnWidths();

  sheet->EndBatch();

  if(redrawTable) sheet->Refresh();
}


void FuncCallSheetTable::SetObject( UTL_FunctionCall *fc )
{
  m_func_call_obj = fc;
  UpdateSettings();
  Rebuild();
}

void FuncCallSheetTable::FlushCache()
{
  CacheTableWx * cacheTable = GetCacheTablePtr();
  if(cacheTable)
  {
    cacheTable->Zap();
  }
}

void FuncCallSheetTable::ResetString()
{
  // cause us to reread the cached cell
  m_formula_string = wxEmptyString;
  SetEditMode(wxSheetCoords(wxDefaultCoord, wxDefaultCoord));
}

/// Sets the stored cmd string
void FuncCallSheetTable::SetString(const wxSheetCoords &coords, const wxString& buffer)  
{
  m_formula_string = buffer;
  SetEditMode(coords);
}


wxString FuncCallSheetTable::GetString(const wxSheetCoords &coords )  
{
  if(m_formula_string.IsEmpty() || !IsEditMode(coords))
  {  
    FuncCallSheetAdapter * adapter = GetFuncCallSheetAdapter();
    CacheTableWx * cacheTable = GetCacheTablePtr();
    wxSheet * sheet = GetView();
    wxString buffer = wxEmptyString;

    if(cacheTable && adapter && wxSheet::IsGridCell(coords))
    {
      int cache_row = 0, cache_col = 0;
      if(adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
      {
        CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
        if(cell)
        {
          buffer = cell->FetchCellCmdStr();
        }
      }
    }
    return buffer;
  }
  return m_formula_string;
}

wxString FuncCallSheetTable::GetValue( const wxSheetCoords &coords )  
{
  FuncCallSheetAdapter * adapter = GetFuncCallSheetAdapter();
  CacheTableWx * cacheTable = GetCacheTablePtr();
  wxSheet * sheet = GetView();

  if(sheet->IsCellEditControlShown() || IsEditMode(coords))
    return(GetString(coords));

  if(cacheTable && adapter && wxSheet::IsGridCell(coords))
  {
    int cache_row = 0, cache_col = 0;
    if(adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
	{
      CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
      if(cell)
      {
        ev_ExprDisplayMode  mode = getDisplayMode();
        if(InCopyMode())
        {
          mode = ev_ShowExpr; // override this
        }

        if(mode == ev_ShowValue && cell->FetchCellCacheType() == WX_EXPR_CELL)
        {
          ExprCacheCellWx * exprCell = (ExprCacheCellWx*)cell;
          if(exprCell->FetchCellExprFund() == EXPR_ENUM)
          {
            return(wxString::Format(wxT("%s"), exprCell?exprCell->FetchCellValueString():""));
          }
        }
        return(wxString::Format(wxT("%s"), cell?cell->FetchCellString((ev_ExprDisplayMode)mode):"" ));
      }
    }
  }
  return("");
}

bool FuncCallSheetTable::IsAExec(const wxSheetCoords& coords)
{
  FuncCallSheetAdapter * adapter = GetFuncCallSheetAdapter();
  int cache_row = 0, cache_col = 0;
  if(adapter == NULL || !adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
  {
    return false;
  }

  int obj_row = adapter->CacheRowToObj(cache_row);
  int obj_col = adapter->CacheColToObj(cache_col);
  return (obj_row == FUNC_CALL_HEADING_VALUE_ROW  && obj_col == FUNC_CALL_METHOD_CELL);
}

void FuncCallSheetTable::SetValue( const wxSheetCoords& coords, const wxString &mystr )
{ 
  FuncCallSheetAdapter * adapter = GetFuncCallSheetAdapter();
  CacheTableWx * cacheTable = GetCacheTablePtr();
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};

  if((IsAExec(coords) && !UnisonCanExecGhost()) || UnisonCompileInProcess() || !tryShmLock)
  {
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);

    wxString msg = wxT("Cannot change values in the functionCall object while the system is busy.");
    if(IsAExec(coords) )
    {
      msg = wxT("Cannot change the execution object while the system is busy.");
    }
    if( frame )frame->UnisonStatusText(msg);
    wxLogMessage(msg);   
    return;
  }

  if( wxSheet::IsGridCell(coords) )
  {
    FuncCallWindow *parent = GetFuncCallWindow(); // get its parent (x2)
    if ( parent )
    { 
      FuncCallView *view = (FuncCallView *) parent->GetView(); // get view from parent
      if ( view )
      {
        FuncCallDocument *fdoc = (FuncCallDocument *)view->GetDocument();
        if ( fdoc && fdoc->GetCommandProcessor() && fdoc->GetObject() )
        {
          fdoc->GetCommandProcessor()->Submit( new funcCallEnterCommand( fdoc, coords, mystr ) );
        }
      }
    }
  }
  SetString(coords, mystr);
  UnisonSheet * sheet = (UnisonSheet*)GetView();
  if ( sheet )
    sheet->DoSelectionChanged (sheet->GetGridCursorCell()); // this will update the formula bar
}

// Set value for a block of cells, takes an array of strings
void FuncCallSheetTable::SetValue( const wxSheetBlock& coords, const wxArrayString &mystr )
{ 
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};

  // because the function call is only one "block" we can assume the coordinates of the exec cell is constant.
  // if this changes, we'll have to update these permissions
  if((coords.Contains(FUNC_CALL_SHEET_HEADING_VALUE,FUNC_CALL_METHOD_CELL) && !UnisonCanExecGhost()) 
     || UnisonCompileInProcess() || !tryShmLock)
  {
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);

    wxString msg = wxT("Cannot change values in the functionCall object while the system is busy.");
    if(coords.Contains(FUNC_CALL_SHEET_HEADING_VALUE,FUNC_CALL_METHOD_CELL ))
    {
      msg = wxT("Cannot change the execution object while the system is busy.");
    }
    if( frame )frame->UnisonStatusText(msg);
    wxLogMessage(msg);   
    return;
  }

  if ( !UnisonCanExecGhost() && coords.IsOneCell())
  {
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    if ( frame )frame->UnisonStatusText(wxT("Cannot change multiple objects while the system is busy."));
    wxLogMessage(wxT("Cannot change multiple objects while the system is busy."));   
    return;
  }
  FuncCallWindow *parent = GetFuncCallWindow(); // get its parent (x2)
  if ( parent )
  { 
    FuncCallView *view = (FuncCallView *) parent->GetView(); // get view from parent
    if ( view )
    {
      FuncCallDocument *fdoc = (FuncCallDocument *)view->GetDocument();
      if ( fdoc && fdoc->GetCommandProcessor() && fdoc->GetObject() )
      {
        fdoc->GetCommandProcessor()->Submit( new funcCallEnterCommand( fdoc, coords, mystr ) );
      }
    }
  }
  ResetString();
  UnisonSheet * sheet = (UnisonSheet*)GetView();
  if ( sheet )
    sheet->DoSelectionChanged (sheet->GetGridCursorCell()); // this will update the formula bar
}

wxSheetCellAttr FuncCallSheetTable::GetAttr( const wxSheetCoords& coords, wxSheetAttr_Type kind ) 
{
  FuncCallSheetAdapter * adapter = GetFuncCallSheetAdapter();
  CacheTableWx * cacheTable = GetCacheTablePtr();

  ev_ExprDisplayMode  mode = getDisplayMode();
  if(cacheTable && adapter && wxSheet::IsGridCell(coords))
  {
    int cache_row = 0, cache_col = 0;
    CacheCellWx * cell = NULL;

    if(adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
	{
     cell = cacheTable->GetCell(cache_row, cache_col);
    }
    if(cell)
    {
      SheetTechCell *techHandler = cell->GetSheetTechHandler();
      if(techHandler)
      {
        wxSheetCellAttr attr = techHandler->FetchCellAttr();
        attr.SetOverflow(false);

        // you need this to fill in the missing attrs, unless attr gets more initialized.
        attr.SetDefaultAttr( GetView()->GetDefaultAttr(wxSheetCoords(0,0)) );

        // if the style type is a combobox, add in the string set here
        if(cell->FetchCellStyle() == WX_STY_COMBO_BOX )
        {
          // do nothing ...
          wxSheetCellEditor choiceed = attr.GetEditor(GetView(), coords);
          if(choiceed.Ok()) choiceed.SetParameters ( "" );
        }
        return(attr);
      }
    }
    else {
      CacheCellWx * defaultCell = getDefaultCell(false);
      if(defaultCell != NULL && defaultCell->GetSheetTechHandler() != NULL)
      {
        wxSheetCellAttr attr = defaultCell->GetSheetTechHandler()->FetchCellAttr();
        attr.SetOverflow(false);

        // you need this to fill in the missing attrs, unless attr gets more initialized.
        attr.SetDefaultAttr( GetView()->GetDefaultAttr(wxSheetCoords(0,0)) );
        return(attr);
      }
    }
  }

  wxSheetCellAttr attr;

  // you need this to fill in the missing attrs, unless attr gets more initialized.
  attr.SetDefaultAttr( GetView()->GetDefaultAttr(wxSheetCoords(0,0)) );
  return(attr);
}


void FuncCallSheetTable::freeDefaultCell(int which )
{
  if(which == 1 && m_insensitive_default_cell != NULL)
  {
	delete m_insensitive_default_cell;
	m_insensitive_default_cell = NULL;
  }
  else if(which == 0 && m_default_cell != NULL)
  {
    delete m_default_cell;
    m_default_cell = NULL;
  }
}


CacheCellWx * FuncCallSheetTable::getDefaultCell(bool useInsensitiveDefault) 
{
  if(!useInsensitiveDefault) return(m_default_cell);
  return(m_insensitive_default_cell);
}

CacheCellWx * FuncCallSheetTable::makeDefaultCell(int which )
{
    wxSheetCellBuilder builder(GetConfigAccess());
	int testCellAttribute = FuncCallSheetTable::NO_CELL; // start with no

	builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_META_BUILDER));
	builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_META_CELL));  
	builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("string")));
	builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup("string")));
	builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR));	// 22 GREY
	builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(WX_STY_PLAIN)); 
	builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(WX_READ_ONLY)); 

  if(which == 1)
	{
	  // doing the insensitive default cell
	  testCellAttribute |= FuncCallSheetTable::BLOCK_DISABLED;
	  builder.SetAttribute(ATTR_FG_COLOR, new ColorAData(EX_INSENSITIVE_FONT_COLOR));
	}

   	builder.SetAttribute(ATTR_SPARE_1, new IntAData(testCellAttribute));

	CacheCellWx * cell = builder.MakeCacheCell();
  return(cell);
}

void FuncCallSheetTable::makeAll()
{
  wxSheet *sheet = GetView();
  FuncCallSheetAdapter* adapter = GetFuncCallSheetAdapter();
  CacheTableWx * cacheTable = GetCacheTablePtr();
  if(sheet == NULL || adapter == NULL || cacheTable == NULL)
  {
    // because of the need to figure out the width of the columns, we have to 
    // wait until we have the sheet to get the text extent.
    return;
  }


  CacheDisplayWrapper * wrapper = adapter->ResetWrapper();
  int sheet_width = 0, sheet_height = 0; // determine the width of the sheet so we know how to wrap
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock)
  {
  sheet->GetClientSize(&sheet_width, &sheet_height);

  int cache_row = 0;// part of the cache coordinates and should never start over.
  wxClientDC dc(wxTheApp->GetTopWindow()); // used later in the determination of text width
  wxSheetCellAttr * attr = NULL; // for now, we will only support 1 size of font in the sheet

  // these will pertain to the whole sheet
  wxArrayInt userWidths =  GetUserColumnWidths();
  _ColumnWidths = userWidths;
  int max_valid_column = 0; // determines how wide to make the spreadsheet
  adapter->SetWrap(false);

  int min_column_width = adapter->GetMinColBoundary();
  int max_column_width = adapter->GetMaxColBoundary();

  // these pertain to the block
  int nrows = m_func_call_obj->GetNumCellRows();
  int max_group_column = 0;  // tracks the last column in each group's

  int group = -1;
  // the block heading rows will have -1 as their group number. unlike the the test object,
  // function call objects don't have blocks or groups. We will hard code the "group id" so
  // that the CacheDisplay system from the test editor can be used here.
  int last_group = -1;

  // make this so it is always wide enough and initialize all elements to -1 so
  // we know that the column width has not been calculated
  int max_group_cache_column = max(m_func_call_obj->GetMaxNumCellCols(), FUNC_CALL_MIN_COL);
 
  _ColumnWidths.SetCount(max_group_cache_column, -1);//ensure that the column widths array is at least as large as the block width
  userWidths.SetCount(max_group_cache_column, -1); //ensure that the user widths array is at least as large as the block width

  // start each block with a display group
  CacheDisplayGroup *pg = new CacheDisplayGroup(last_group, cache_row, false);
  bool isWrapped = m_func_call_obj->WrappingIsOn();
  if(isWrapped)
  {
    adapter->SetWrap(true);
  }

  for(int row = 0; row < nrows; row++, cache_row++)
  {
    int cache_col = 0; // restart the cache column index
    int ncols = m_func_call_obj->GetNumCellCols(row);
    group = (row > FUNC_CALL_HEADING_VALUE_ROW) ? 0:-1; // functionCall objects don't have groups, so fake it out.

    // we need to go to a new group now, so finalize the current group and store it
    if(last_group != group)
    {
        if(pg)
      {
        pg->SetWrapped(isWrapped); // although we must tell each group, the wrapping is a product of the block
        pg->SetMaxColumn(max_group_column); ///< indicates the last column handled by this group Used by SSCoordsToCacheCoords
        pg->SetEnding(cache_row-1);   ///< indicates the last cache_row handled by this group. Used by SSCoordsToCacheCoords
        wrapper->AddGroup(pg); // store the group
      }

      last_group = group; // move on to the new group
      max_group_column = 0; // start over
      pg = new CacheDisplayGroup(group, cache_row, false ); // create the new group
      pg->SetWrapped(isWrapped); // although we must tell each group, the wrapping is a product of the block
    }

    int cursor = 0;  // width in pixels for the spaced used for the columns in this row. 
    for(int col = 0; col < ncols; col++, cache_col++ )
    { 
      // make and stored the cell representation
      CacheCellWx *cell = makeCacheCell(row, col);
      cacheTable->SetCell(cell, cache_row, cache_col);
      // if we actually had a cell, then note the column's height, this will mainly be for array-of parameters
        if(!HasA(cell, FuncCallSheetTable::NO_CELL) )
      {
        pg->IncDisplayColumnHeight(col);
      }

      // we should only need to go through this once to ge a proper dc
      if(cell && attr == NULL)
      {
        SheetTechCell * sheetTech = cell->GetSheetTechHandler();
        if(sheetTech)
        {
          attr = sheetTech->FetchCellAttrPointer();
          if(attr)
          {
            dc.SetFont(attr->GetFont());
          }
        }         
      }
      // block heading and value rows are not supposed to be wrapped. only need to do 
      // this on the zeroth column cell. The others in the object's row will have the same settings
      if(col == 0 && 
         (HasA(cell, FuncCallSheetTable::FUNCALL_HEADING_ROW) || 
                              HasA(cell, FuncCallSheetTable::FUNCALL_VALUE_ROW)))
      {
        pg->SetBlockHeading(true); // which means it's not going to wrap
      }
      ////////////////////////////////////////////////////////////////////////////////////////////////////////
      // 1. Adjust the column widths as follows:
      // 1b.if the currently stored width for the current column is < 0 
      // AND (cursor < sheet_width or NOT wrapping or it's a block heading/value row), then we need to calcualte a new width
      // 1b.else if the cache_row < 4 AND (cursor < sheet_width or NOT wrapping or it's a block heading/value row),
      // then we need to recalculte the width and take the max (<4 is somewhat arbitrary, 
      // but works nicely and the stake holders have agreed to it.)
      // 1c else live with it so no work is needed
      ////////////////////////////////////////////////////////////////////////////////////////////////////////

      int stored_col_width = _ColumnWidths[col];        
      if((stored_col_width < 0 || (cache_row < 4 && userWidths[col] == -1))
         && (cursor < sheet_width || !isWrapped || pg->IsBlockHeading()))
      {
        int calculated_width = CalculateCellWidth(cell, &dc, min_column_width, max_column_width, stored_col_width);
        _ColumnWidths[col] = max(calculated_width, stored_col_width);
      }

      ////////////////////////////////////////////////////////////////////////////////////////////////////////
      // 2. Determine if to add column to the group (or will it wrap below)
      // 2a. If this is a block heading or value, then add it.
      // 2b. If the block is NOT wrapped, then add it.
      // 2c. if the currently stored width for the current column is > 0 
      //                AND the cursor + _ColumnWidths[col] < sheet_width, then add it.
      // 2d. else it will be wrapped below.
      ////////////////////////////////////////////////////////////////////////////////////////////////////////
      if(pg->IsBlockHeading() || !isWrapped || col < FUNCCALL_HEADING_WIDTH
         || (_ColumnWidths[col] > 0 && _ColumnWidths[col] + cursor < sheet_width))
      {
        // this is the global column widths and max column. That is, it is all of the blocks
        // and will be applied to the spreadsheet as part of its dimensions
        max_valid_column = (max_valid_column < col)?col:max_valid_column;

        // each group  must maintain its own knowledge of what its max column will be since it 
        // is dependent upon the block's wrapping setting and how many columns the group contains
        max_group_column = (max_group_column < col)?col:max_group_column;
      }

      // adjust the width
      cursor += _ColumnWidths[col];
    }
  }
  // make sure the final group is added
    if(pg)
  {
    pg->SetWrapped(isWrapped); // although we must tell each group, the wrapping is a product of the block
    pg->SetMaxColumn(max_group_column);
    pg->SetEnding(cache_row-1);
    wrapper->AddGroup(pg);
    pg = NULL; // if we cycle through another block, make sure we're using the right group.
  }

  // we will never go beyond this many columns
  wrapper->CalculateDisplay(max_valid_column+1); // the +1 is to convert from index to count

  UpdateSheetRowsCols(wxSHEET_UpdateAll);
  adapter->makeSpans();
}
}


int FuncCallSheetTable::getMarkerEdges(UTL_ToolCellInfo::CellAttributes cellAttr)
{
  int marker_flags = 0;
  if(cellAttr & UTL_ToolCellInfo::HAS_BOTTOM_EDGE)
  {
    marker_flags |= WX_MK2_BOTBAR;
  }
  if(cellAttr & UTL_ToolCellInfo::HAS_TOP_EDGE)
  {
    marker_flags |= WX_MK2_TOPBAR;
  }
  if(cellAttr & UTL_ToolCellInfo::HAS_LEFT_EDGE)
  {
    marker_flags |= WX_MK2_LCHBAR;
  }
  if(cellAttr & UTL_ToolCellInfo::HAS_RIGHT_EDGE)
  {
    marker_flags |= WX_MK2_RCHBAR;
  }
  return(marker_flags);
}

/// The UTL_ToolCellInfo::CellAttribute have grown beyond their original size. Am decoupling the
/// two enum sets so that the tool and object both have the freedom to do what they need
unsigned int FuncCallSheetTable::UTLCellAttrToFuncCall(UTL_ToolCellInfo::CellAttributes cellAttr)
{
  unsigned int testCellAttr = TestSheetTable::NO_ATTRIBUTES;

  testCellAttr |= (cellAttr & UTL_ToolCellInfo::INPUT_VALUE)? FuncCallSheetTable::INPUT_VALUE : testCellAttr;
  testCellAttr |= (cellAttr & UTL_ToolCellInfo::OUTPUT_VALUE)? FuncCallSheetTable::OUTPUT_VALUE : testCellAttr;
  testCellAttr |= (cellAttr & UTL_ToolCellInfo::PARAM_GROUP_LABEL)? FuncCallSheetTable::PARAM_GROUP_LABEL : testCellAttr;
  return(testCellAttr);
}

CacheCellWx * FuncCallSheetTable::makeCacheCell(int obj_row, int obj_col ) 
{
  CacheCellWx *cell = NULL;
  const char ** bitmap = NULL;    // pointer to icon data if used
  unsigned int testCellAttribute = FuncCallSheetTable::NO_ATTRIBUTES; // start with no
  bool isSensitive = true;        // do we make the cell enabled?
  int menuIndices = 0;// 143787 MEM 2012-10-04 GeneratedFinder support

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};                                
  if( m_func_call_obj != NULL && UnisonCanAccessSharedMemory() && tryShmLock ) // is the semaphore avaliable?)
  {  
    wxSheetCellBuilder builder(GetConfigAccess());
    builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_META_BUILDER));
    builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_META_CELL));  
    builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(WX_STY_PLAIN)); 

    // Set the default settings for the cell. If we actually find something later,
    // we'll override these w/ appropriate values.
    builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("")));
    builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup("")));

    if( m_func_call_obj->ValidCellMatrixIndices (obj_row, obj_col) && 
        obj_col < m_func_call_obj->GetNumCellCols(obj_row) )
    {
      UTL_ToolCellData foo = m_func_call_obj->GetCellData( obj_row, obj_col);
      UTL_ToolCellInfo::CellType celltype = foo.GetCellType();
      UTL_ToolCellInfo::CellAttributes cellAttr = foo.GetCellAttributes();
      
      // start filling up the test cell attribute
      testCellAttribute = UTLCellAttrToFuncCall(cellAttr); // MEM 2009-03-24 124325 convert cellattr to function call attr
      
      if (cellAttr & UTL_ToolCellInfo::NOT_EDITABLE){ 
        builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR)); 
        builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(WX_READ_ONLY));
      } else {
        // create the cell contents base n this spec.
        builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_WHITE)); //  0  WHITE 
      }
      if (obj_row == FUNC_CALL_HEADING_VALUE_ROW) {
        testCellAttribute |= FuncCallSheetTable::FUNCALL_VALUE_ROW;
      }
      const char *dstr = foo.GetDisplayString();
      builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(dstr)));
      
      dstr = foo.GetDisplayString(ev_ShowValue);
      builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(dstr)));
      
      switch( celltype )
      {
        case UTL_ToolCellInfo::NO_CELL:
          builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR));  // 22 GREY
          builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(WX_READ_ONLY));
          testCellAttribute |=  FuncCallSheetTable::NO_CELL;
      
          break;
        case UTL_ToolCellInfo::LABEL:
          {
            if(cellAttr & UTL_ToolCellInfo::PARAM_GROUP_LABEL || obj_row == FUNC_CALL_PARAMETER_LABEL_ROW)
            {
              int style_flags = WX_READ_ONLY;

              builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_PARAMETER_DARK_COLOR)); // 28 Light GREY  
              if(cellAttr & UTL_ToolCellInfo::ARRAY_OF_ELEMENT)
              {
                int marker_flags = getMarkerEdges(cellAttr);
                style_flags |= WX_MARKER_2;
                builder.SetAttribute(ATTR_MARKER2_DRAW,new IntAData(marker_flags));
                builder.SetAttribute(ATTR_MARKER_2_COLOR,new ColorAData(EX_ARRAY_OF_COLOR));
              }
      
              builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(style_flags));
              testCellAttribute |= FuncCallSheetTable::PARAM_HEADING_ROW;
            }
            else if (cellAttr && (obj_row == FUNC_CALL_HEADING_LABEL_ROW))
            {
              int style_flags = 0;
              if ((obj_col == FUNC_CALL_METHOD_CELL) && (m_func_call_obj->WrappingIsOn()))
              {
                testCellAttribute |= FuncCallSheetTable::BLOCK_WRAPPED;
                style_flags = WX_MARKER_1;
                builder.SetAttribute(ATTR_MARKER_1_COLOR,new ColorAData(EX_WRAP_COLOR));
                builder.SetAttribute(ATTR_MARKER_CORNER ,new IntAData(WX_MK1_TOPLEFT));
              }
              else if(obj_col == FUNC_CALL_VALUE_CELL)
              {
                builder.SetAttribute(ATTR_FG_COLOR, new ColorAData(EX_OUTPUT_ARG_TEXT_COLOR));	// 62 TURQUOISE  
              }
              testCellAttribute |= FuncCallSheetTable::FUNCALL_HEADING_ROW;
              builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_BLOCK_HEADER_COLOR)); // 21 GOLDENROD  
              builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(style_flags | WX_MARKER_2 | WX_READ_ONLY));
              builder.SetAttribute(ATTR_MARKER2_DRAW,new IntAData(WX_MK2_TOPBAR));
              builder.SetAttribute(ATTR_MARKER_2_COLOR,new ColorAData(EX_BLACK));
            }
          }
          break;
        case UTL_ToolCellInfo::STRING:
          testCellAttribute |= FuncCallSheetTable::PARAM_VALUE_ROW;
          if(cellAttr & UTL_ToolCellInfo::ARRAY_OF_ELEMENT)
          {
            int style_flags = 0;
            builder.GetIntAttribute(ATTR_STYLE_FLAGS, &style_flags);
            int marker_flags = getMarkerEdges(cellAttr);
            testCellAttribute |= FuncCallSheetTable::ARRAY_OF_GROUP;

            if(marker_flags & WX_MK2_BOTBAR ) testCellAttribute |= FuncCallSheetTable::FAKE_LAST_ROW;

            builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(style_flags | WX_MARKER_2));
            builder.SetAttribute(ATTR_MARKER2_DRAW,new IntAData(marker_flags));
            builder.SetAttribute(ATTR_MARKER_2_COLOR,new ColorAData(EX_ARRAY_OF_COLOR));
          }

          break;
        case UTL_ToolCellInfo::EXPR:
          {
            builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_EXPR_BUILDER));
            builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_EXPR_CELL));  
            builder.SetAttribute(ATTR_DISPLAY_MODE, new IntAData(WX_MIXED_MODE));

            testCellAttribute |= FuncCallSheetTable::PARAM_VALUE_ROW;

            int style_flags = 0;
            Expr * ee = foo.GetExpr();
            // if the expression is filled in get exprType of the expression, else
            // get it from the field's exprType
            const ExprType &etype = (ee) ? ee->GetExprType() : foo.GetExprType();
            builder.FishExpr(ee, etype, getDisplayMode(), getSiteNumber());

            int fund_type = -1;
            builder.GetIntAttribute(ATTR_EXPR_FUND, &fund_type);
            if (fund_type == EXPR_OBJECT_REF || fund_type == EXPR_ANY_OBJECT_REF)
            {
              ev_type obj_type = etype.GetObjectGroupType();  
              builder.SetAttribute(ATTR_EV_OBJ_TYPE, new IntAData(obj_type));
              BaseSymbol* what = NULL;
              if(ee)
              {
                BaseSymbolPtr bs = ee->GetObjectRefValue(getSiteNumber());
                what = bs.dref();
              }
              if (what)
                bitmap = LTXGetObjectBitmapData(obj_type, what->GetDerivedPrivacy());
              else
                bitmap = LTXGetObjectBitmapData(obj_type);
            }
            else
            {
              bitmap = LTXGetExprBitmapData((ExprFundementalType)fund_type);
            }

            if (ee && fund_type == EXPR_ENUM)
            {
              // For expr which are EXPR_ENUM, returns a string containing only the value 
              // portion of the enum, e.g. if the enum value is tm_rslt:PASS, returns "PASS"
              // For a multi-site display, pass in ev_AllSites.
              // If expr is not an EXPR_ENUM, return NULL.
              const char*prettyValue = ee->GetEnumValueOnly(getSiteNumber());
              builder.SetAttribute(ATTR_VALUE_STRING, new StringAData(SHStrDup(prettyValue)));
            }

            // Arrays require some special handling
            if (cellAttr & UTL_ToolCellInfo::ARRAY_OF_ELEMENT)
            {
              testCellAttribute |= FuncCallSheetTable::ARRAY_OF_GROUP;
              // last row has no expression and is there for input purposes only
              int marker_flags = getMarkerEdges(cellAttr);
              if (marker_flags & WX_MK2_BOTBAR ) testCellAttribute |= TestSheetTable::FAKE_LAST_ROW;
              // draw a box around the array
              builder.GetIntAttribute(ATTR_STYLE_FLAGS, &style_flags);
              builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(style_flags | WX_MARKER_2));
              builder.SetAttribute(ATTR_MARKER2_DRAW,new IntAData(marker_flags));
              builder.SetAttribute(ATTR_MARKER_2_COLOR,new ColorAData(EX_ARRAY_OF_COLOR));
            }

            // now that we know the fundamental type, let's figure out if we need 
            // an EXPR_STRING
            if(fund_type == EXPR_STRING)
            {
              // 143787 MEM 2012-10-04 GeneratedFinder support
              ExprFinderMetaObject* metaObject = foo.GetExprFinders();
              if(metaObject)
              {
                const IntArray&  menuArray = metaObject->GetMenuIndices();
                for(int ii = 0; ii < menuArray.GetSize(); ii++)
                {
                  int menu_offset = menuArray[ii];
                  int menu_index = 0x1 << menu_offset;

                  menuIndices |= menu_index;
                }
              }
            }

          }
          break;
        case UTL_ToolCellInfo::OBJECT:
          builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_OBJECT_BUILDER));
          builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_OBJECT_CELL));  
          if (obj_row != FUNC_CALL_HEADING_VALUE_ROW)
            testCellAttribute |= FuncCallSheetTable::PARAM_VALUE_ROW;
          else
            builder.SetAttribute(ATTR_FG_COLOR, new ColorAData(EX_BLACK));   
          builder.SetAttribute(ATTR_DISPLAY_MODE, new IntAData(WX_MIXED_MODE));
          ev_type obj_type = foo.GetObjectType();
          const BaseSymbol* bs = foo.GetObject();
          builder.SetAttribute(ATTR_OBJ_EXISTS, new BoolAData(bs != NULL));
          builder.SetAttribute(ATTR_EV_OBJ_TYPE, new IntAData(obj_type));  
      
          if (bs)
            bitmap = LTXGetObjectBitmapData(obj_type, bs->GetDerivedPrivacy());
          else
            bitmap = LTXGetObjectBitmapData(obj_type);
          if(bitmap == NULL) bitmap = sheet_object;
          break;
      }
      
      if(cellAttr & UTL_ToolCellInfo::OUTPUT_VALUE)
      {
         builder.SetAttribute(ATTR_FG_COLOR, new ColorAData(EX_OUTPUT_ARG_TEXT_COLOR));  // 62 TURQUOISE  
      }
    }
    else
    {   
      builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("")));
      builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup("")));
      
      builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_BLOCK_HEADER_COLOR)); // 21 GOLDENROD  
      builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(WX_MARKER_2|WX_READ_ONLY));
      builder.SetAttribute(ATTR_MARKER2_DRAW,new IntAData(WX_MK2_TOPBAR));
      builder.SetAttribute(ATTR_MARKER_2_COLOR,new ColorAData(EX_BLACK));
      
      testCellAttribute |= FuncCallSheetTable::NO_CELL;
    }

    builder.SetAttribute(ATTR_SPARE_1, new IntAData(testCellAttribute));
    builder.SetAttribute(ATTR_SPARE_2, new IntAData(menuIndices)); // 143787 MEM 2012-10-04 GeneratedFinder support

    cell = builder.MakeCacheCell();

    if(cell && bitmap != NULL)
    {
      SheetTechCell * sheetTech = cell->GetSheetTechHandler();
      if(sheetTech == NULL){
          return(cell); /*we're done here*/
      }

      wxSheetCellAttr * attr = sheetTech->FetchCellAttrPointer();
      if(attr == NULL || !attr->HasRenderer()){
        return(cell); /*we're done here*/
      }

      LtxSheetRendererRefData *renderer = cell->SheetRendererFactory();
      if(renderer)
      {
        renderer->set_bitmap(bitmap);
        renderer->set_offset(20);
        attr->SetRenderer( renderer);
      }
    }
  }
  return(cell);
}


BEGIN_EVENT_TABLE ( FuncCallSheet, UnisonSheet )
// 143787 MEM 2012-10-04 GeneratedFinder support
EVT_MENU_RANGE (IDE_UTEST_STRING_FINDER_0, IDE_UTEST_STRING_FINDER_15, FuncCallSheet::OnStringFinder )
EVT_MENU_RANGE (IDE_FUNC_CALL_FIRST, IDE_FUNC_CALL_LAST, FuncCallSheet::OnCommand )
EVT_MENU_RANGE( CUT_MENU_ID, PASTE_MENU_ID, FuncCallSheet::OnCommand)
EVT_FIND( wxID_ANY, FuncCallSheet::OnFind)
EVT_FIND_NEXT( wxID_ANY, FuncCallSheet::OnFind)
EVT_FIND_CLOSE(wxID_ANY, FuncCallSheet::OnFind)
EVT_SHEET_CELL_RIGHT_DOWN( wxID_ANY, FuncCallSheet::OnCellRightDown )
END_EVENT_TABLE ()


IMPLEMENT_CLASS( FuncCallSheet, UnisonSheet )
FuncCallSheet::FuncCallSheet( wxWindow *parent, wxWindowID id, const wxPoint& pos,
                              const wxSize& size,signed int style,const wxString& name )
: UnisonSheet( parent,id,pos, size, style, name ), _func_call_window((FuncCallWindow*)parent)
{
}

FuncCallSheet::~FuncCallSheet() 
{
}

/// convenience function to get this sheet's FuncCallWindow.
FuncCallWindow * FuncCallSheet::GetFuncCallWindow()
{
  return(_func_call_window);
}

void FuncCallSheet::OnFind(wxFindDialogEvent& event) // find event handlers
{
  event.Skip();
    
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  TTFindReplaceDialog * dlg = (TTFindReplaceDialog*)event.GetDialog();

  wxString strInfo = "";
  bool bGoodInfo = FindHelper::OnFindReplaceInSheet(event, this, strInfo );
  if( frame )frame->UnisonStatusText(strInfo);

  if(!bGoodInfo)
  {
    dlg->SetInfoString(strInfo);
  }
}


void FuncCallSheet::OnCellRightDown( wxSheetEvent& ev )
{
  wxPoint point = ev.GetPosition();
  // If from keyboard
  if(point.x == -1 && point.y == -1) {
    wxSize size = GetSize();
    point.x = size.x / 2;
    point.y = size.y / 2;
  }
  else {
    point = ScreenToClient(point);
  }
  ShowContextMenu(ev.GetEventWindow(), ev.GetScrolledPosition(), ev.GetCoords());
}

void FuncCallSheet::DoSheetDoubleClickEvent(wxSheetEvent& event)
{
  if(!HasMouseCursorMode(LTX_CURSOR_HAND))
 	  {
 		event.Skip(true);
 		return;
 	  }
  IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
  FuncCallSheetTable* ltxTable = (FuncCallSheetTable*)GetTable();
  if(ltxTable == NULL){
    return;
  }

  UTL_FunctionCall* fc = ltxTable->GetObject();
  FuncCallSheetAdapter * adapter = ltxTable->GetFuncCallSheetAdapter();
  CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
  if(fc == NULL || adapter == NULL || cacheTable == NULL){
    return;
  }

  int cache_row = 0, cache_col = 0;
  if(!adapter->SSCoordsToCacheCoords(event.GetCoords().GetRow(), event.GetCoords().GetCol(), cache_row, cache_col))
  {
    return;
  }
  CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
  if(cell == NULL){
    return;
  }

  if( !UnisonCanAccessSharedMemory() )
  {
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    if(frame)frame->UnisonStatusText(wxT("Cannot access object while system is busy."));
    wxLogMessage(wxT("Cannot access object while system is busy."));
    return;
  }

  // now, figure out what's in the cell to look at
  const BaseSymbol *what = NULL;
  //ev_type what_type = EV_NOTHING;
  const char * cell_value = cell->FetchCellString(ev_ShowValue);
  const char * cell_expr = cell->FetchCellString(ev_ShowExpr);
  int obj_row = -1;
  int obj_col = -1;
  Expr * ee = NULL;

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if( tryShmLock)
  {
    obj_row = adapter->CacheRowToObj(cache_row);
    obj_col = adapter->CacheColToObj(cache_col);
    UTL_ToolCellData foo = fc->GetCellData( obj_row, obj_col);        
    ee = foo.GetExpr();
    what = TR_FindSymbol( cell_value );
    /*if(what)
    {
      what_type = what->GetType();
    }*/
  }

  // if boolean expression then check the string and toggle if no user setting
  ExprCacheCellWx *exprCell = (ExprCacheCellWx*)cell;
  if(cell->FetchCellCacheType() == WX_EXPR_CELL 
     && exprCell->FetchCellExprFund() == EXPR_BOOLEAN)
  {
    const char * expr_str = (cell_expr && *cell_expr) ? cell_expr : cell_value;
    if (tryShmLock) // is the semaphore avaliable?
    {
      if( expr_str )
      {
        // if there is an existing expression
        if (ee) 
        {
	      //  if the expression is an output expression
          if (ee->IsStatusFlagSet(OUTPUT_EXPR))
          {
            if(frame)frame->UnisonStatusText(wxT("Cannot toggle boolean expressions that defined as output expression.")); 
          }
          else 
          {
            if ( (strcmp(expr_str, "")  == 0) || (strcasecmp(expr_str, "FALSE") == 0) ) 
            { // if empty or false then set it to true
		      ltxTable->SetValue(event.GetCoords(), "TRUE");
            }
            else if ( strcasecmp(expr_str, "TRUE") == 0 )
            {  // if currently True then set to False
              ltxTable->SetValue(event.GetCoords(), "FALSE");
            }
            else
            {
              if(frame)frame->UnisonStatusText(wxT("Cannot toggle boolean expressions that have user changes."));
            }
          }
        }                
        else
        {
          // no expression defined yet, default it to TRUE
          ltxTable->SetValue(event.GetCoords(), "TRUE");
        }
      }
      else
      {
        if(frame)frame->UnisonStatusText(wxT("Cannot toggle empty boolean expressions."));
      }
    }
  }
  else if(cell->FetchCellCacheType() == WX_EXPR_CELL 
     && exprCell->FetchCellExprFund() == EXPR_ENUM)
  {
    wxArrayString EnumItems;
    int seed = 0;
    wxString seedString = exprCell->FetchCellDisplayStr();
    int enum_index = -1;

    if( tryShmLock)
    {
      if(ee)
      {
      // if this is an enum, show the single selection finder 
        enum_index = ee->GetExprType().GetEnumIndex();
        int num_enums = ev_EnumNumberOfElements(enum_index);
        if(num_enums < 1){
          return;
        }

        for(int ii = 0; ii < num_enums; ii++)
        {
          const char *str = ev_EnumGetFullElement(enum_index, ii);
          if( str && *str )
          {
            EnumItems.Add(str);
            if(!seedString.IsEmpty() && seedString.IsSameAs(str))
            {
              seed = ii;
            }
          }
        }
      }
    }

    wxSingleChoiceDialog dlog(this,wxT("Items:"), wxT("Argument Enumeration"),EnumItems);
    dlog.SetSelection(seed);
    SharedMemory::reverse_lock reverseShmLock;
    if(dlog.ShowModal() == wxID_OK)
    {
      // since this was a double click, then mutliple cell are not a problem
       SharedMemory::lock shmLock;
       wxString usersChoice = dlog.GetStringSelection();
       EnumStringToSelection(enum_index, usersChoice);
      }
    }
  else if(cell->FetchCellCacheType() == WX_EXPR_CELL 
          && exprCell->FetchCellExprFund() == EXPR_PIN
          && tryShmLock)
  {
    Loadboard *lb = (Loadboard*)EV_CURTP->GetActiveLoadboard();
    ExamineObject ( lb, NULL ); // loadboards don't have context
  }
  else if(cell->FetchCellCacheType() == WX_OBJECT_CELL
            && ltxTable->HasA(cell, FuncCallSheetTable::FUNCALL_VALUE_ROW)
            && event.GetCoords().GetCol() == FUNC_CALL_METHOD_CELL
            && what != NULL 
            && (what->GetType() == EV_MID_FUNC_DESCRIPTOR))
  {
    wxString filename = GetExecFilename(cell_value, what);
    if(!filename.IsEmpty())
    {
      FuncCallWindow *editor = ltxTable->GetFuncCallWindow(); // get its parent (x2)
      if(editor && editor->GetView() && editor->GetView()->GetDocumentManager())
      {
        ewContext context(cell_value); // needed to seek this function in the file. 125883 
        editor->GetView()->GetDocumentManager()->CreateDocument( filename, &context,wxDOC_SILENT, 0 ); 
      }
      wxLogMessage(wxT("attempting to open %s"), filename.c_str());
    }
    else
    {
      wxLogMessage(wxT("Could not locate a file for the function named %s"), cell_value);
    }
  }
  else if(cell->FetchCellCacheType() == WX_EXPR_CELL 
          && (exprCell->FetchCellExprFund() == EXPR_OBJECT_REF || 
              exprCell->FetchCellExprFund() == EXPR_ANY_OBJECT_REF)
          && tryShmLock)
  {
    if(ee)
    {
      BaseSymbolPtr bs = ee->GetObjectRefValue(getSiteNumber());
      what = bs.dref();
      ExamineObject ( what, NULL ); // I don't think that any of the objects in a functioncall object would have additional context.
    }
  }
}

// 143787 MEM 2012-10-04 GeneratedFinder support
void FuncCallSheet::OnStringFinder(wxCommandEvent& event) 
{
  FuncFinderContext * finderContext = NULL;
  FuncCallSheetTable* ltxTable = (FuncCallSheetTable*)GetTable();
   if(ltxTable == NULL){
     return;
   }

   UTL_FunctionCall* fc = ltxTable->GetObject();
   CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
   FuncCallSheetAdapter * adapter = ltxTable->GetFuncCallSheetAdapter();
   if(cacheTable == NULL || adapter == NULL ||fc == NULL){
     return;
   }
   if(m_context_coords == wxSheetCoords(wxDefaultCoord, wxDefaultCoord))
    {
      m_context_coords = GetGridCursorCell();
    }
   int cache_row = 0, cache_col = 0;
   if(!adapter->SSCoordsToCacheCoords(m_context_coords.GetRow(), m_context_coords.GetCol(), cache_row, cache_col))
   {
     return;
   }
   CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
   if(cell == NULL){
     return;
   }

   int obj_row = adapter->CacheRowToObj(cache_row);
   int obj_col = adapter->CacheColToObj(cache_col);

   // determine which finder was selected by the user
   int which_finder = event.GetId() - IDE_UTEST_STRING_FINDER_0;
   if(which_finder < 0 || which_finder > IDE_UTEST_STRING_FINDER_LAST_DEFINED)
   {
     return;
   }

   SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
   if(UnisonCanAccessSharedMemory() && tryShmLock)
   {
    EVO_Test* tobj = NULL;
    FuncCallDocument * fdoc = NULL;
    FuncCallView *view = NULL;
    FuncCallWindow * fwin = GetFuncCallWindow();
    if(fwin)
    {
      view = (FuncCallView*)fwin->GetView();
      if(view)
      {
        fdoc = (FuncCallDocument*)view->GetDocument();
        if(fdoc)
        {
          ewContext * econ = fdoc->GetContext();
          if(econ && econ->GetBaseSymbolType() == EV_TESTGROUP)
          {
            UNO_TestGroup* tgroup = (UNO_TestGroup*)econ->GetBaseSymbol();
            if(tgroup)
            {
              tobj = tgroup->GetTestGroupExecObj();
            }
          }
        }
      }
    }
    // create the interface to the finder context
    finderContext = new FuncFinderContext(fc, tobj, which_finder, obj_row, obj_col);

    ExprFinderMetaObject* metaObject = NULL;
    UTL_ToolCellData foo = fc->GetCellData( obj_row, obj_col );      
    metaObject = foo.GetExprFinders();
    if(metaObject)
    {
      // actually connect it up
      finderContext->SetMetaData(metaObject->GetFinder((ExprFinderMetaData::FinderType)which_finder));
    }
   }

   // let go of the semaphore here
   // if the above failed, we don't do any of this
   if(finderContext && finderContext->IsValid())
   {
     GeneratedFinder dlog(this, wxID_ANY, finderContext); //internally gets the semaphore and releases before returning
     if(dlog.IsValid()) // will not be valid if ShowsRequiresTestObject returned true
     {
       SharedMemory::reverse_lock reverseShmLock;          
       int answer = dlog.ShowModal();

       if (answer  == wxID_OK && UnisonCanAccessSharedMemory() && tryShmLock)
       {
        // we don't currently have the semaphore
         SharedMemory::lock shmLock;

         wxArrayInt    inttypes;
         wxString finderSelection = dlog.ConvertForInput();

         ExprFundStringToSelection(EXPR_STRING, finderSelection, inttypes);
       }
     }
   }
   if (finderContext)
   {
     delete finderContext;
   }
}

void FuncCallSheet::OnCommand ( wxCommandEvent& event) 
{
  wxString objname;
  signed int item = -1;

  FuncCallSheetTable* ltxTable = (FuncCallSheetTable*)GetTable();
  if(ltxTable == NULL){
    return;
  }

  UTL_FunctionCall* fc = ltxTable->GetObject();
  FuncCallSheetAdapter * adapter = ltxTable->GetFuncCallSheetAdapter();
  CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();

  if(adapter== NULL || fc == NULL || cacheTable == NULL ){
    return;
  }

  bool editMenuEvent = (event.GetId() == CUT_MENU_ID) || (event.GetId() == COPY_PRIMARY_MENU_ID) || (event.GetId() == PASTE_MENU_ID); 
  bool editPopupEvent = (event.GetId() == IDE_FUNC_CALL_CUT  ) || (event.GetId() == IDE_FUNC_CALL_COPY  ) || (event.GetId() == IDE_FUNC_CALL_PASTE);

  if(!editMenuEvent && !editPopupEvent)
  {
    int cache_row = 0, cache_col = 0;
    if(!adapter->SSCoordsToCacheCoords(m_context_coords.GetRow(), m_context_coords.GetCol(), cache_row, cache_col))
    {
      return;
    }
    CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
    if(cell == NULL){
      return;
    }

    if( !UnisonCanAccessSharedMemory() )
    {
      return;
    }


    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    switch( event.GetId() )
    {
      case IDE_FUNC_CALL_EXPR:
        {
            // Yep. Tucking this inside the case statement cause we don't want to lock
            // the semaphore while a dialog is open (see a later case statement.
          if( tryShmLock)
          {
            int obj_row = adapter->CacheRowToObj(cache_row);
            int obj_col = adapter->CacheColToObj(cache_col);
            Expr * ee = NULL;

            if(obj_row == FUNC_CALL_HEADING_VALUE_ROW  && obj_col == FUNC_CALL_VALUE_CELL)
            {
              ee = (Expr*) fc->GetReturnValueExpr();
            }
            else
            {
              UTL_ToolCellData foo = fc->GetCellData( obj_row, obj_col);        
              ee = foo.GetExpr();
            }
            ExamineExpr(ee);
          }
        }
        break;
      case IDE_FUNC_CALL_EXAMINE:
        {
          const char * name = cell->FetchCellString(ev_ShowValue);
          if(name == NULL){
            return;
          }

          const BaseSymbol *what = NULL;
          ev_type what_type = EV_NOTHING;
          if( tryShmLock)
          {
            what = TR_FindSymbol( name );
            if(what)
            {
              what_type = what->GetType();
            }
          }
          ExprCacheCellWx *exprCell = (ExprCacheCellWx*)cell; // may not be valid so check it first

          if(cell->FetchCellCacheType() == WX_OBJECT_CELL
                  && ltxTable->HasA(cell, FuncCallSheetTable::FUNCALL_VALUE_ROW)
                  && cache_col == FUNC_CALL_METHOD_CELL
                  && what != NULL
                  && (what_type == EV_MID_FUNC_DESCRIPTOR))
          {
            wxString filename = GetExecFilename(name, what);
            if(!filename.IsEmpty())
            {
              FuncCallWindow *editor = ltxTable->GetFuncCallWindow(); // get its parent (x2)
              if(editor && editor->GetView() && editor->GetView()->GetDocumentManager())
              {
                ewContext context(name);
                editor->GetView()->GetDocumentManager()->CreateDocument( filename, &context,wxDOC_SILENT, 0 ); 
              }
              wxLogMessage(wxT("attempting to open %s"), filename.c_str());
            }
            else
            {
              wxLogMessage(wxT("Could not locate a file for the function named %s"), name);
            }
          }
          else if(cell->FetchCellCacheType() == WX_EXPR_CELL 
             && (exprCell->FetchCellExprFund() == EXPR_OBJECT_REF || 
                 exprCell->FetchCellExprFund() == EXPR_ANY_OBJECT_REF))
          {
            int obj_row = adapter->CacheRowToObj(cache_row);
            int obj_col = adapter->CacheColToObj(cache_col);

            if( tryShmLock)
            {
            Expr * ee = NULL;

            if(obj_row == FUNC_CALL_HEADING_VALUE_ROW  && obj_col == FUNC_CALL_VALUE_CELL)
            {
              ee = (Expr*) fc->GetReturnValueExpr();
            }
            else
            {
              UTL_ToolCellData foo = fc->GetCellData( obj_row, obj_col);        
              ee = foo.GetExpr();
            }
            if(ee)
            {
              BaseSymbolPtr bs = ee->GetObjectRefValue(getSiteNumber());
              what = bs.dref();
              ExamineObject ( what, NULL );
            }
          }
        }
        }
        break;
        // 143787 MEM 2012-10-08 Removed IDE_FUNC_CALL_FIND_CAL since it's now handled by the string finder code.

        // 143787 MEM 2012-10-08 Added the find LS handling from the test editor so that the finder support is complete
  	case IDE_FUNC_CALL_FIND_LS_BY_NAME:
  		{
  			// show list of Limitstructs by name
  			if( UnisonCanAccessSharedMemory() && tryShmLock)
  			{
  				UTL_LimitTable *limTab = (UTL_LimitTable *)EV_CURTP->GetActiveLimitTable();
  				UTL_LimitTable::LimitNames names;
  				if (limTab == NULL) {
  					wxMessageBox ("Active LimitTable not set");
  					break;
  			
  				}
  				limTab->GetUniqueLimitNames(names);
  				FuncCallWindow *editor = ltxTable->GetFuncCallWindow();
                SharedMemory::reverse_lock reverseShmLock;          
                wxString str = ShowFinder(editor,names);
  				if (str.Length() > 0) 
  				{
                    SharedMemory::lock shmLock;
                    ltxTable->SetValue(m_context_coords, str );
  					  
  					  // massive changes. should cause a message to go round
  				}
  				//wxMessageBox (str);
  			}
  		}
  		break;
  	case IDE_FUNC_CALL_LS_BY_TESTNUM:
  			if( UnisonCanAccessSharedMemory() && tryShmLock)
  			{
  				UTL_LimitTable *limTab = (UTL_LimitTable *)EV_CURTP->GetActiveLimitTable();
  				UTL_LimitTable::TestNumbers tests;
  				if (limTab == NULL) {
  					wxMessageBox ("Active LimitTable not set.");
  	
  					break;
  			
  				}
  				limTab->GetUniqueTestNumbers(tests);
  				FuncCallWindow *editor = ltxTable->GetFuncCallWindow();
                SharedMemory::reverse_lock reverseShmLock;          
                 wxString str = ShowFinder(editor,tests);
  				if (str.Length() > 0) 
  				{
                    SharedMemory::lock shmLock;
                    ltxTable->SetValue(m_context_coords, str );
  				}
  			}
  		break;

      case IDE_FUNC_CALL_FIND:
        {
          ExprCacheCellWx *exprCell = (ExprCacheCellWx*)cell;
          if(cell->FetchCellCacheType() == WX_EXPR_CELL 
             && (exprCell->FetchCellExprFund() != EXPR_OBJECT_REF &&
                 exprCell->FetchCellExprFund() != EXPR_ANY_OBJECT_REF))
          {
            if(exprCell->FetchCellExprFund() == EXPR_ENUM)
            {
              int obj_row = adapter->CacheRowToObj(cache_row);
              int obj_col = adapter->CacheColToObj(cache_col);

              wxArrayString EnumItems;
              int enum_index = -1;
              int seed = 0;
              wxString seedString = exprCell->FetchCellDisplayStr();
              if( tryShmLock)
              {
                //Expr * ee = NULL;

                if(obj_row == FUNC_CALL_HEADING_VALUE_ROW  && obj_col == FUNC_CALL_VALUE_CELL)
                {
                  //ee = (Expr*) fc->GetReturnValueExpr();
                }
                else
                {
                  UTL_ToolCellData foo = fc->GetCellData( obj_row, obj_col);        
                  //ee = foo.GetExpr();
                }

                // if this is an enum, show the single selection finder 
       //         int enum_index = ee->GetExprType().GetEnumIndex();

                enum_index = exprCell->FetchEnumIndex();
                int num_enums = ev_EnumNumberOfElements(enum_index);
                if(num_enums < 1){
                  return;
                }

                for(int ii = 0; ii < num_enums; ii++)
                {
                  const char *str = ev_EnumGetFullElement(enum_index, ii);
                  if( str && *str )
                  {
                    EnumItems.Add(str);
                    if(!seedString.IsEmpty() && seedString.IsSameAs(str))
                    {
                      seed = ii;
                    }
                  }
                }
              }
              wxSingleChoiceDialog dlog(this,wxT("Items:"), wxT("Argument Enumeration"),EnumItems);
              dlog.SetSelection(seed);

              SharedMemory::reverse_lock reverseShmLock;          
              if(dlog.ShowModal() == wxID_OK)
              {
                SharedMemory::lock shmLock;
                wxString usersChoice = dlog.GetStringSelection();
                EnumStringToSelection(enum_index, usersChoice);
                // ltxTable->SetValue(m_context_coords, usersChoice);
              }
            }
            else if(exprCell->FetchCellExprFund() == EXPR_BOOLEAN)
            {
              // bool will need to be updated appropriately (TRUE, FALSE)
              wxArrayString EnumItems;
              EnumItems.Add("TRUE");
              EnumItems.Add("FALSE");
              wxString seedString = exprCell->FetchCellDisplayStr();
              int seed = seedString.IsEmpty() || seedString.IsSameAs(wxT("TRUE"), false) ? 0 : 1;

              wxSingleChoiceDialog dlog(this,wxT("Items:"), wxT("Argument Enumeration"),EnumItems);
              dlog.SetSelection(seed);

              SharedMemory::reverse_lock reverseShmLock;
              if(dlog.ShowModal() == wxID_OK)
              {
                SharedMemory::lock shmLock;
                wxString usersChoice = dlog.GetStringSelection();
                wxArrayInt    inttypes;

                ExprFundStringToSelection(EXPR_BOOLEAN, usersChoice, inttypes);
              }
            }
            else if(exprCell->FetchCellExprFund() == EXPR_PIN)
            {
              wxString pin_expr_string;
              int obj_row = adapter->CacheRowToObj(cache_row);
              int obj_col = adapter->CacheColToObj(cache_col);

               Expr * ee = NULL;
              if( tryShmLock)
               {
                 UTL_ToolCellData foo = fc->GetCellData( obj_row, obj_col);        
                 ee = foo.GetExpr();
               }

              // ewPinFinder internally gets the semaphore.
              SharedMemory::reverse_lock reverseShmLock;          

               // create the dialog from UnisonPinFinder subclass
              if(ewPinFinder( this, ee, pin_expr_string) == wxID_OK)
               {
                  SharedMemory::lock shmLock;
                 wxArrayInt    inttypes;
                 ExprFundStringToSelection(EXPR_PIN, pin_expr_string, inttypes);
                 //ltxTable->SetValue(m_context_coords, pin_expr_string);
               }
            }
            else
            {
              // no one else claimed you so you -- are -- a -- parameter
              Expr * ee = NULL;
              ExprType expr_type;
              int obj_row = adapter->CacheRowToObj(cache_row);
              int obj_col = adapter->CacheColToObj(cache_col);
  			// 144729 vsargsya 2013_04_25
  			wxString expr_str;
  			wxString value_str;
              if ( tryShmLock)
              {
                UTL_ToolCellData foo = fc->GetCellData( obj_row, obj_col );          
                ee = foo.GetExpr();
                expr_type = foo.GetExprType();
  			  // 144729 vsargsya 2013_04_25
  			  expr_str = (ee) ? ee->DisplayCell(ev_ShowExpr) : "";
  			  value_str = (ee) ? ee->DisplayCell(ev_ShowValue) : "";
              }
              wxString paramValueStr;

              // ewSpecFinder internally gets the semaphore.
              SharedMemory::reverse_lock reverseShmLock;  
                      
             // Create dialog from UnisonSpecFinder class - to select a spec parameter
              int answer = ewSpecFinder(this, expr_str, value_str,NULL,expr_type, paramValueStr);
              if ( (answer == wxID_OK) || (answer == wxID_APPLY) ) {

                  SharedMemory::lock shmLock;

                wxArrayInt    inttypes;
                ExprFundStringToSelection(exprCell->FetchCellExprFund(), paramValueStr, inttypes);
                //ltxTable->SetValue(m_context_coords, paramValueStr);
               }
            }
          }
          else if(cell->FetchCellCacheType() == WX_OBJECT_CELL
                  || ( cell->FetchCellCacheType() == WX_EXPR_CELL 
                       && (exprCell->FetchCellExprFund() == EXPR_OBJECT_REF
                              || exprCell->FetchCellExprFund() == EXPR_ANY_OBJECT_REF)))
          {
            wxArrayString arrytypes;
            wxArrayInt    inttypes;

            ObjectCacheCellWx *objCell = (ObjectCacheCellWx*)cell;
            bool needsAmperstand = false;

            if(cell->FetchCellCacheType() == WX_OBJECT_CELL &&
               cache_col == FUNC_CALL_METHOD_CELL &&
               cache_row == FUNC_CALL_METHOD_CELL_ROW)
            {
              // if this is the exec cell, show the Object Finder but only func descriptors are allowed.
              arrytypes.Add("UTLFunction");  // updated names 2008-09-25 MEM
            }
            else if(cell->FetchCellCacheType() == WX_OBJECT_CELL)
            {
              ev_type eType = (ev_type)objCell->FetchEvObjType();
              wxString eTypeName = ewObjectTypeName(eType);
              arrytypes.Add(eTypeName);
            }
            else if(cell->FetchCellCacheType() == WX_EXPR_CELL 
                      && UnisonCanAccessSharedMemory() 
                      && tryShmLock) // is the semaphore avaliable?)
            {
              ev_type eType = (ev_type)exprCell->FetchEvObjType();
              needsAmperstand = true;

                // get the list of types that it can be
                const ev_type * allowedTypes = BaseSymbol::GetAllowedObjectTypes(exprCell->FetchCellExprFund(), eType);
                while(allowedTypes && *allowedTypes != EV_NOTHING)
                {
                  if(ewIsEvtypeSupported(*allowedTypes))
                  {
                    inttypes.Add(*allowedTypes);
                    wxString eTypeName = ewObjectTypeName(*allowedTypes);
                    arrytypes.Add(eTypeName);
                  }
                  allowedTypes++;
                }
              }
            wxArrayString objectList;
            wxString seed = cell->FetchCellDisplayStr();

            // ewFindObjectName2 internally gets the semaphore.
            SharedMemory::reverse_lock reverseShmLock;  

            // invoke the object finder in single selection and non creation modes
            if(ewFindObjectName2( this, arrytypes, objectList, seed, true, false) > 0)
            {
              wxString objectName = objectList[0];
              if(needsAmperstand && !objectName.IsEmpty())
              {
                objectName.sprintf(wxT("&%s"),objectList[0].c_str()); 
              }

              SharedMemory::lock shmLock;

              if(cell->FetchCellCacheType() == WX_EXPR_CELL)
              {
                ExprFundStringToSelection(exprCell->FetchCellExprFund(), objectName, inttypes);
              }
              else
              {
              ltxTable->SetValue(m_context_coords, objectName );
              }
              // massive changes. should cause a message to go round
            }
          }
        }
        break;
      case IDE_FUNC_CALL_WRAP:
        if( tryShmLock)
        {
           if(fc->WrappingIsOn())
           {
             fc->TurnWrappingOff();
           }
           else
           {
             fc->TurnWrappingOn();
           }
        }
        break;
      case IDE_FUNC_CALL_ROW_INSERT:
        if( tryShmLock)
        {
          int obj_row = adapter->CacheRowToObj(cache_row);
          int obj_col = adapter->CacheColToObj(cache_col);

          fc->InsertArrayOfElem(obj_row, obj_col);
          FuncCallWindow *editor = ltxTable->GetFuncCallWindow(); // get its parent (x2)
  			  if(editor && editor->GetView() && editor->GetView()->GetDocument())
  			  { 
    				FuncCallDocument  * fdoc = (FuncCallDocument*)editor->GetView()->GetDocument();
    				fdoc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_FUNC_CALL_STRUCT);
  			  }
        }
        break;
      case IDE_FUNC_CALL_ROW_APPEND:
        if( tryShmLock)
        {
          int obj_row = adapter->CacheRowToObj(cache_row);
          int obj_col = adapter->CacheColToObj(cache_col);

          fc->AppendArrayOfElem(obj_row, obj_col);

          FuncCallWindow *editor = ltxTable->GetFuncCallWindow(); // get its parent (x2)
  			  if(editor && editor->GetView() && editor->GetView()->GetDocument())
  			  { 
    				FuncCallDocument  * fdoc = (FuncCallDocument*)editor->GetView()->GetDocument();
    				fdoc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_FUNC_CALL_STRUCT);
  			  }
        }

        break;
      case IDE_FUNC_CALL_ROW_DELETE:
        // _T("Delete Row"));
        {
          int answer = wxMessageBox(_T("Ok to delete array of row? It cannot be redone."), _T("Confirm"), wxOK|wxCANCEL);
          
          if(answer == wxOK  && tryShmLock)
          {
            int obj_row = adapter->CacheRowToObj(cache_row);
            int obj_col = adapter->CacheColToObj(cache_col);

            fc->DeleteArrayOfElem( obj_row, obj_col);
            FuncCallWindow *editor = ltxTable->GetFuncCallWindow(); // get its parent (x2)
            if(editor && editor->GetView() && editor->GetView()->GetDocument())
            { 
              FuncCallDocument  * fdoc = (FuncCallDocument*)editor->GetView()->GetDocument();
              fdoc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_FUNC_CALL_STRUCT);
            }
          }
        }
          break;
          // hnalband: SPR162408 - removed "Add to Shmoo Setup" menu item.
          /*
        case IDE_FUNC_CALL_ADD_TO_QUICK_SHMOO_X:
        {
          if( tryShmLock)
          {
            wxString toSend;
            wxSheetCoords coords = GetGridCursorCell();
            UTL_ToolCellData foo = fc->GetCellData(coords.GetRow(), coords.GetCol());    
            Expr * ee = NULL;    
            ee = foo.GetExpr();
            toSend.Append("X, ");
            toSend.Append(ee->GetName());
            toSend.Append(",,,, ");
            try
            {
                myCharToolLaunchPoint.LaunchTool();
                myCharToolLaunchPoint.Message(toSend.ToAscii());
            }
            catch (std::exception&)
            {
            }
          }
        }
        break;
      case IDE_FUNC_CALL_ADD_TO_QUICK_SHMOO_Y:
        {
          if( tryShmLock)
          {
            wxString toSend;
            wxSheetCoords coords = GetGridCursorCell();
            UTL_ToolCellData foo = fc->GetCellData(coords.GetRow(), coords.GetCol());    
            Expr * ee = NULL;    
            ee = foo.GetExpr();
            toSend.Append("Y, ");
            toSend.Append(ee->GetName());
            toSend.Append(",,,, ");
            try
            {
                myCharToolLaunchPoint.LaunchTool();
                myCharToolLaunchPoint.Message(toSend.ToAscii());
            }
            catch (std::exception&)
            {
            }
          }
        }
        break;
      case IDE_FUNC_CALL_ADD_TO_QUICK_SHMOO_Z:
        {
          if( tryShmLock)
          {
            wxString toSend;
            wxSheetCoords coords = GetGridCursorCell();
            UTL_ToolCellData foo = fc->GetCellData(coords.GetRow(), coords.GetCol());    
            Expr * ee = NULL;    
            ee = foo.GetExpr();
            toSend.Append("Z, ");
            toSend.Append(ee->GetName());
            toSend.Append(",,,,");
            try
            {
                myCharToolLaunchPoint.LaunchTool();
                myCharToolLaunchPoint.Message(toSend.ToAscii());
            }
            catch (std::exception&)
            {
            }
          }
        }
        break;
        */
      }
    }
    else
    {
      if( !UnisonCanAccessSharedMemory() )
      {
        return;
      }
      // internally, we work off of the selection or cursor cell
      switch( event.GetId() )
      {
        case IDE_FUNC_CALL_CUT:
        case CUT_MENU_ID:
        if (UnisonCanAccessSharedMemory()) CutCells();
          break;
        case IDE_FUNC_CALL_COPY:
        case COPY_PRIMARY_MENU_ID:
          CopyCells();
          break;
        case IDE_FUNC_CALL_PASTE:
        case PASTE_MENU_ID:
         if (UnisonCanAccessSharedMemory()) PasteCells();
          break;
      }
    }
   event.Skip(false); // let the docmanager handle this event
}

// 143787 MEM 2012-10-04 GeneratedFinder support
wxArrayInt FuncCallSheet::decodeMenuIndices(int encodedMenus)
{
  wxArrayInt decodedMenus;
  for(int ii = 0; ii < 32; ii++)
  {
    int which = 0x1 << ii;
    if(encodedMenus & which)
    {
      decodedMenus.Add(ii);
    }
  }
  return decodedMenus;
}

void FuncCallSheet::ShowContextMenu(wxWindow* eventWindow, const wxPoint& pos, const wxSheetCoords& coords)
{
  FuncCallSheetTable* ltxTable = (FuncCallSheetTable*)GetTable();
  if(ltxTable == NULL || eventWindow == NULL){
    return;
  }

  CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
  FuncCallSheetAdapter * adapter = ltxTable->GetFuncCallSheetAdapter();
  if(cacheTable == NULL || adapter == NULL){
    return;
  }

  int cache_row = 0, cache_col = 0;
  if(!adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
  {
    return;
  }
  CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
  if(cell == NULL){
    return;
  }

  FuncCallView *view = NULL;
  FuncCallWindow * fwin = GetFuncCallWindow();
  if(fwin)
  {
    view = (FuncCallView*)fwin->GetView();
  }


  // set up the sheet context prior to causing the menu event
  m_context_point = pos; // point where the context menu was popped.
  m_context_coords = coords; // coords where the context menu was popped.

  bool isSelecting = AdjustRightMouseSelection(m_context_coords);

  bool canAccessSharedMemory = UnisonCanAccessSharedMemory();
  bool canExecGhost = UnisonCanExecGhost();   // must be READY
  bool compileInProgress = UnisonCompileInProcess();

  bool isLast = ltxTable->HasA(cell, FuncCallSheetTable::FAKE_LAST_ROW);

  // coords is where the CONTEXT menu was popped up, not where the cursor cell is.
  if(cell->FetchCellCacheType() == WX_EXPR_CELL)
  {
    ExprCacheCellWx *exprCell = (ExprCacheCellWx*)cell;
    wxMenu menu;
    wxMenuItem* item = NULL;
    menu.SetTitle (_T("Expression")); 

    if(exprCell->FetchCellExprFund() == EXPR_OBJECT_REF || exprCell->FetchCellExprFund() == EXPR_ANY_OBJECT_REF)
    {
      wxString objectName = exprCell->FetchCellString(ev_ShowValue);
      item = menu.Append( IDE_FUNC_CALL_EXAMINE, _T("Examine..."));
      if(item != NULL && (!exprCell->FetchCellExprExists() || objectName.IsEmpty() || isSelecting || !canAccessSharedMemory))
      {
        menu.Enable(item->GetId(), false);
      }
    }

    // 143787 MEM 2012-10-04 GeneratedFinder support
    if(view && ltxTable->HasAStringFinder(exprCell->FetchCellExprFund()))
    {
      wxArrayInt menuIndices = decodeMenuIndices(exprCell->GetSpare2());

      for(int ii = 0; ii < menuIndices.GetCount(); ii++)
      {
        int menu_id = IDE_UTEST_STRING_FINDER_0 + menuIndices[ii]; 
        wxString menuString = view->GetContextMenu(menuIndices[ii]);
        if(!menuString.IsEmpty())
        {
          item = menu.Append(menu_id,menuString);
          menu.Enable(item->GetId(), !compileInProgress && canAccessSharedMemory && ltxTable->HasExprFinder(exprCell->FetchCellExprFund()));
        }
      }
      if (menuIndices.GetCount() > 0)
      {
        menu.AppendSeparator();
      }
    }
    else
    {

      int evTyp = exprCell->FetchEvObjType();
      //wxMessageBox (wxString::Format ("Obj type = %d", evTyp);
      if (evTyp == EV_LIMIT_STRUCT) 
      {
        item = menu.Append( IDE_FUNC_CALL_FIND_LS_BY_NAME, _T("Find by Name..."));
        menu.Enable(item->GetId(), !compileInProgress && canAccessSharedMemory && ltxTable->HasExprFinder(exprCell->FetchCellExprFund()));
        item = menu.Append( IDE_FUNC_CALL_LS_BY_TESTNUM, _T("Find by Test Number..."));
        menu.Enable(item->GetId(), !compileInProgress && canAccessSharedMemory && ltxTable->HasExprFinder(exprCell->FetchCellExprFund()));

      }
      else
      {
    // find must be of enum type or an object ref
    item = menu.Append( IDE_FUNC_CALL_FIND, _T("Find..."));
    menu.Enable(item->GetId(), !compileInProgress && canAccessSharedMemory && ltxTable->HasExprFinder(exprCell->FetchCellExprFund()));

      }
    }
    item = menu.Append( IDE_FUNC_CALL_EXPR, _T("Expr..."));
    if(item != NULL &&  (!exprCell->FetchCellExprExists() || !canAccessSharedMemory || isSelecting))
    {
      menu.Enable(item->GetId(), false);
    }
    menu.AppendSeparator();

    // to cut or copy, you must have something there.
    item = menu.Append( IDE_FUNC_CALL_CUT, _T("Cut"));
    if(item != NULL &&  (!exprCell->FetchCellExprExists() || compileInProgress || !canAccessSharedMemory))
    {
      menu.Enable(item->GetId(), false);
    }
    item = menu.Append( IDE_FUNC_CALL_COPY, _T("Copy"));
    if(item != NULL &&  (!exprCell->FetchCellExprExists() || !canAccessSharedMemory))
    {
      menu.Enable(item->GetId(), false);
    }
    item = menu.Append( IDE_FUNC_CALL_PASTE, _T("Paste"));
    menu.Enable(item->GetId(), canAccessSharedMemory && !compileInProgress);

    // QuickShmoo Context menu entry
    FuncCallSheetTable* ltxTable = (FuncCallSheetTable*)GetTable();
    //wxSheetCoords coords = GetGridCursorCell();

    // hnalband: SPR162408 - removed "Add to Shmoo Setup" menu item.
    /* 
    UTL_FunctionCall* fc = ltxTable->GetObject(); 
    UTL_ToolCellData foo = fc->GetCellData(coords.GetRow(), coords.GetCol());
    UTL_ToolCellInfo::CellAttributes cellAttr = foo.GetCellAttributes();
    if (canAccessSharedMemory && ((exprCell->FetchCellExprFund() == EXPR_REAL) || (exprCell->FetchCellExprFund() == EXPR_INTEGER)
       || (exprCell->FetchCellExprFund() == EXPR_ANY_REAL) || (exprCell->FetchCellExprFund() == EXPR_UNSIGNED))
       && !(cellAttr & UTL_ToolCellInfo::OUTPUT_VALUE))
    {
        menu.AppendSeparator();
        wxMenu *quickShmooMenu = new wxMenu;
        quickShmooMenu->Append(IDE_FUNC_CALL_ADD_TO_QUICK_SHMOO_X, _T("X"));
        quickShmooMenu->Append(IDE_FUNC_CALL_ADD_TO_QUICK_SHMOO_Y, _T("Y"));
        quickShmooMenu->Append(IDE_FUNC_CALL_ADD_TO_QUICK_SHMOO_Z, _T("Z"));
        item = menu.AppendSubMenu(quickShmooMenu, wxString::FromAscii("Add to Shmoo Setup"));

        wxString displayString = (cell->FetchCellDisplayStr()) ? cell->FetchCellDisplayStr() : wxEmptyString;
        if(item != NULL &&  (displayString.IsEmpty() || compileInProgress || !canAccessSharedMemory))
            menu.Enable(item->GetId(), false);
    }*/

    if(ltxTable->HasA(cell, FuncCallSheetTable::ARRAY_OF_GROUP))
    {
        menu.AppendSeparator();

        item = menu.Append( IDE_FUNC_CALL_ROW_INSERT, _T("Insert Row"));
        menu.Enable(item->GetId(), canAccessSharedMemory && !compileInProgress);
        item = menu.Append( IDE_FUNC_CALL_ROW_APPEND, _T("Append Row"));
        menu.Enable(item->GetId(), canAccessSharedMemory && !compileInProgress);
        item = menu.Append( IDE_FUNC_CALL_ROW_DELETE, _T("Delete Row"));
        menu.Enable(item->GetId(), canAccessSharedMemory && !compileInProgress);

        /// TODO: we don't want to turn this off yet. The only time we want to turn this off is
        /// it is a single row 
        // menu.Enable(item->GetId(), false);
    }
    eventWindow->PopupMenu(&menu, pos.x, pos.y);
  }
  else if(cell->FetchCellCacheType() == WX_OBJECT_CELL
          && ltxTable->HasA(cell, FuncCallSheetTable::FUNCALL_VALUE_ROW)
          && coords.GetCol() == FUNC_CALL_METHOD_CELL)
  {
    // special meaning here.... the is the method cell
    ObjectCacheCellWx *objCell = (ObjectCacheCellWx*)cell;
    wxMenu menu;
    menu.SetTitle (_T("Function Method")); 

    wxMenuItem* item = menu.Append( IDE_FUNC_CALL_EXAMINE, _T("Examine Source..."));
    if(item != NULL && (!objCell->FetchObjectExists()|| !canAccessSharedMemory || isSelecting))
    {
      menu.Enable(item->GetId(), false);
    }
    item = menu.Append( IDE_FUNC_CALL_FIND, _T("Find..."));
    menu.Enable(item->GetId(), canAccessSharedMemory && !isSelecting && canExecGhost && !compileInProgress);
    menu.AppendSeparator();

    // to cut or copy, you must have something there.
    item = menu.Append( IDE_FUNC_CALL_CUT, _T("Cut"));
    menu.Enable(item->GetId(), objCell->FetchObjectExists() && canAccessSharedMemory && !isSelecting && canExecGhost && !compileInProgress);

    item = menu.Append( IDE_FUNC_CALL_COPY, _T("Copy"));
    if(item != NULL && (!objCell->FetchObjectExists()|| !canAccessSharedMemory))
    {
      menu.Enable(item->GetId(), false);
    }

    item = menu.Append( IDE_FUNC_CALL_PASTE, _T("Paste"));
    menu.Enable(item->GetId(), canAccessSharedMemory && !isSelecting && canExecGhost && !compileInProgress);

    eventWindow->PopupMenu(&menu, pos.x, pos.y);
  }
  else if(cell->FetchCellCacheType() == WX_META_CELL
          && cache_col == FUNC_CALL_METHOD_CELL
          && cache_row == 0)
  {
    wxMenu menu;
    menu.SetTitle (_T("Function Operations")); 
     wxMenuItem* item = menu.AppendCheckItem( IDE_FUNC_CALL_WRAP, _T("Wrap"));
    menu.Enable(item->GetId(),  canAccessSharedMemory);
    if(menu.IsEnabled(item->GetId()))
    {
      menu.Check(item->GetId(), ltxTable->HasA(cell, FuncCallSheetTable::BLOCK_WRAPPED));
    }
    eventWindow->PopupMenu(&menu, pos.x, pos.y);
  }

  // 145496 MEM 02-25-2013 Added support for tag cells to have ccp and Insert/append/delete context menus
  else if(cell->FetchCellCacheType() == WX_META_CELL
          && ltxTable->HasA(cell, FuncCallSheetTable::PARAM_VALUE_ROW)
          && ltxTable->HasA(cell, FuncCallSheetTable::ARRAY_OF_GROUP))
  {
    wxMenu menu;
    menu.SetTitle (_T("Tag Functions")); 
    wxString displayString = (cell->FetchCellDisplayStr()) ? cell->FetchCellDisplayStr() : wxEmptyString;

    // to cut or copy, you must have something there.
    wxMenuItem* item = menu.Append( IDE_FUNC_CALL_CUT, _T("Cut"));
    if(item != NULL &&  (displayString.IsEmpty() || compileInProgress || !canAccessSharedMemory))
    {
      menu.Enable(item->GetId(), false);
    }
    item = menu.Append( IDE_FUNC_CALL_COPY, _T("Copy"));
    if(item != NULL &&  (displayString.IsEmpty() || !canAccessSharedMemory))
    {
      menu.Enable(item->GetId(), false);
    }
    item = menu.Append( IDE_FUNC_CALL_PASTE, _T("Paste"));
    menu.Enable(item->GetId(), canAccessSharedMemory && !compileInProgress);

    menu.AppendSeparator();

    item = menu.Append( IDE_FUNC_CALL_ROW_INSERT, _T("Insert Row"));
    menu.Enable(item->GetId(), canAccessSharedMemory && !compileInProgress);
    item = menu.Append( IDE_FUNC_CALL_ROW_APPEND, _T("Append Row"));
    menu.Enable(item->GetId(), canAccessSharedMemory && !compileInProgress);
    item = menu.Append( IDE_FUNC_CALL_ROW_DELETE, _T("Delete Row"));
    menu.Enable(item->GetId(), canAccessSharedMemory && !compileInProgress);

    eventWindow->PopupMenu(&menu, pos.x, pos.y);
  }

  m_context_point = wxPoint(-1,-1); // point where the context menu was popped.
  m_context_coords = wxSheetCoords(-1,-1); // coords where the context menu was popped.
}



//   ####    ####   #    #  #    #    ##    #    #  #####    ####
//  #    #  #    #  ##  ##  ##  ##   #  #   ##   #  #    #  #
//  #       #    #  # ## #  # ## #  #    #  # #  #  #    #   ####
//  #       #    #  #    #  #    #  ######  #  # #  #    #       #
//  #    #  #    #  #    #  #    #  #    #  #   ##  #    #  #    #
//   ####    ####   #    #  #    #  #    #  #    #  #####    ####
/// Undo type for undoing spreadsheet entry (including multi-cell cut and paste)



//   FuncCallDocument *m_doc;        // document it resides in 
//   int m_col;                  // abs column in sheet
//   int m_row;                  // abs row in sheet 
//   wxString m_newname;         // name of entered object
//   wxString m_oldname;         // save old object name

funcCallEnterCommand::funcCallEnterCommand(FuncCallDocument *ddoc, const wxSheetBlock& selection, const wxArrayString& objname ) 
: ewCommand( true, "Add Object" ),
m_multicellEnter(true),
m_doc(ddoc),
m_coords(),
m_selection(selection),
m_newname_array(objname),
m_oldname_array(),
m_newname(),
m_oldname()
{
}

funcCallEnterCommand::funcCallEnterCommand(FuncCallDocument *ddoc, const wxSheetCoords& coords, const wxString& objname ) 
: ewCommand( true, "Add Object" ),
m_multicellEnter(false),
m_doc(ddoc),
m_coords(coords),
m_selection(),
m_newname_array(),
m_oldname_array(),
m_newname(objname),
m_oldname()
{
}

funcCallEnterCommand::~funcCallEnterCommand()
{
}

bool funcCallEnterCommand::Do()
{
  bool success = true;
  bool update_all_struct = false;

  if ( !m_doc ) return false;

  UTL_FunctionCall *fc = m_doc->GetObject();
  FuncCallSheetTable * table = m_doc->GetTableData();

  if ( !table ) return false;

  FuncCallSheetAdapter * adapter = table->GetFuncCallSheetAdapter();
  CacheTableWx * cacheTable = table->GetCacheTablePtr();

  if ( !fc || !adapter || !cacheTable || !UnisonCanAccessSharedMemory())
    return false;

  // wxLogMessage( wxT("funcCallEnterCommand::Do() %d:%d:%d:%s "), 
  // m_block, m_row, m_col, m_newname.c_str() ); 
  // is the semaphore avaliable?
  {
      SharedMemory::lock shmLock; // replaced trsemc

    if ( !m_multicellEnter)
    {
      if(!wxSheet::IsGridCell(m_coords))
      {
        return false;
      }
      int num_rows_before = fc->GetNumCellRows();
      int num_cols_before = fc->GetMaxNumCellCols();

      int cache_row = 0, cache_col = 0;
      if( adapter && cacheTable 
          && adapter->SSCoordsToCacheCoords(m_coords.GetRow(), m_coords.GetCol(), cache_row, cache_col))
      {
        CacheCellWx * cell = cacheTable->GetCell( cache_row, cache_col );
        if(cell == NULL) {
          return false;
        }
    
        int obj_row = adapter->CacheRowToObj(cache_row);
        int obj_col = adapter->CacheColToObj(cache_col);  

        switch(obj_row)
        {
          case FUNC_CALL_HEADING_LABEL_ROW: 
            //ignore it - can't change the heading labels
            break;
          case FUNC_CALL_HEADING_VALUE_ROW:
            {
              if(obj_col == FUNC_CALL_METHOD_CELL)
              {
                m_oldname = fc->GetFunctionName();    
                // value hasn't changed, skip this one
                if ( m_oldname.Cmp(m_newname) == 0 ){
                  return true;
                }

                // set the exec here
                fc->PutFuncDescriptor(m_newname.c_str());
                cacheTable->ZapCell(cache_row, cache_col);
              }
              else if(obj_col == FUNC_CALL_VALUE_CELL)
              {
                m_oldname = fc->GetReturnValueExprStr(ev_ShowExpr);    
                // value hasn't changed, skip this one
                if ( m_oldname.Cmp(m_newname) == 0 ){
                  return true;
                }

                // set the return value here
                fc->SetCellValue(obj_row, obj_col, m_newname.c_str());
                cacheTable->ZapCell(cache_row, cache_col);

              }
            }
            break;
          default:
              if(obj_row > FUNC_CALL_HEADING_VALUE_ROW && obj_col >= FUNC_CALL_METHOD_CELL)
              {
                fc->SetCellValue(obj_row, obj_col, m_newname.c_str());
                cacheTable->ZapCell(cache_row, cache_col);             
              }
              break;
        }

        int num_rows_after = fc->GetNumCellRows();
        int num_cols_after = fc->GetMaxNumCellCols();

        if(num_rows_before != num_rows_after || num_cols_before != num_cols_after)
        {
          update_all_struct = true;
        }
      }
    } // if (!m_multicellEnter)
    else
    { // Multicell
      // make sure our input data matches the number of cells to fill
      if ( m_selection.GetWidth() * m_selection.GetHeight() != m_newname_array.GetCount() )
        return false;

      m_oldname_array.Alloc (m_newname_array.GetCount()); // allocate space for old values
      for ( int sel_row = m_selection.GetTop(); sel_row <= m_selection.GetBottom(); sel_row++ )
      {
        for ( int sel_col = m_selection.GetLeft(); sel_col <= m_selection.GetRight(); sel_col++ )
        {
          int idx = (sel_row - m_selection.GetTop()) * m_selection.GetWidth() + (sel_col - m_selection.GetLeft()); // index into value arrays
          if ( wxSheet::IsGridCell(wxSheetCoords(sel_row, sel_col)) )
          {
            int cache_row = 0, cache_col = 0;
            if ( adapter->SSCoordsToCacheCoords(sel_row, sel_col, cache_row, cache_col) )
            {
              CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
              if ( cell )
              { 
                int num_rows_before = fc->GetNumCellRows();
                int num_cols_before = fc->GetMaxNumCellCols();

                /// for now, the addressing has been encoded in spare3 and spare4
                int obj_row = adapter->CacheRowToObj(cache_row);
                int obj_col = adapter->CacheColToObj(cache_col);  

                wxString oldString;

                if(obj_row == FUNC_CALL_HEADING_VALUE_ROW && obj_col == FUNC_CALL_METHOD_CELL)
                {
                  oldString = fc->GetFunctionName();    
                }
                else 
                {
                  UTL_ToolCellData now = fc->GetCellData(obj_row, obj_col );
                  oldString = now.GetDisplayString(); // get the expr string ev_ShowExpr is default mode
                }
                m_oldname_array.Add(oldString); // store old contents for future undo feature

                // only update if value has changed
                if ( oldString.Cmp(m_newname_array[idx]) != 0 )
                {
                  switch(obj_row)
                  {
                      case FUNC_CALL_HEADING_LABEL_ROW: 
                      //ignore it - can't change the heading labels
                      break;
                      case FUNC_CALL_HEADING_VALUE_ROW:
                      {
                        if(obj_col == FUNC_CALL_METHOD_CELL)
                        {
                          // value hasn't changed, skip this one
                          if ( oldString.Cmp(m_newname_array[idx]) == 0 ){
                            continue;
                          }
                          // set the exec here
                          fc->PutFuncDescriptor(m_newname_array[idx].c_str());
                          cacheTable->ZapCell(cache_row, cache_col);
                        }
                      }
                      break;
                    default:
                        if(obj_row > FUNC_CALL_HEADING_VALUE_ROW && obj_col >= FUNC_CALL_METHOD_CELL)
                        {
                          fc->SetCellValue(obj_row, obj_col, m_newname_array[idx].c_str());
                          cacheTable->ZapCell(cache_row, cache_col);             
                        }
                        break;
                  }

                  int num_rows_after = fc->GetNumCellRows();
                  int num_cols_after = fc->GetMaxNumCellCols();

                  if ( num_rows_before != num_rows_after || num_cols_before != num_cols_after )
                    update_all_struct = true;
                }
              } // if( cell ) 
            } // if(adapter->SSCoords...
          } // if( table->IsGridCell(coords) )
        } // for (int sel_col ...
      } // for (int sel_row ...
    } // else Multicell

    if ( update_all_struct )
    {
      m_doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_FUNC_CALL_STRUCT);
    }
    else
    {
      m_doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_FUNC_CALL_DATA);
    }

    return(success);
  } // if(tryShmLock)

  return(false);
}

bool funcCallEnterCommand::Undo() 
{
	//wxLogMessage( wxT("funcCallEnterCommand::Undo() like mike carney...  ") );
	return(false);
}


IMPLEMENT_ABSTRACT_CLASS (FuncCallPrintout, UnisonPrintout)
///////////////////////////////////////////////////////////////////
// PRINTING
// /////////////////////////////////////////////////////////////////
wxPrintout *FuncCallView::OnCreatePrintout()
{
    FuncCallPrintout *rval = NULL;
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};

    if ( UnisonCanAccessSharedMemory() && tryShmLock)
    {
        FuncCallWindow *window = (FuncCallWindow *)this->GetEditor();
        FuncCallDocument *doc = (FuncCallDocument *)GetDocument();
        if (doc && window)
        {
            UTL_FunctionCall *fc = doc->GetObject();
            if (fc)
            {
                wxString funcCallName = wxString::Format ("FuncCall: %s", EV_NS(fc->GetName()));
                rval = new FuncCallPrintout(window, funcCallName, funcCallName, funcCallName);
            }
        }
//    wxLogMessage (wxT("FuncCallView::OnCreatePrintout"));
    }
    return(rval);
}

FuncCallPrintout::FuncCallPrintout(FuncCallWindow* panelCtrl,const wxString& title, wxString header_arg, wxString footer_arg):
                UnisonPrintout(panelCtrl->GetView()->GetDocumentManager(), title, header_arg, footer_arg), m_panel(panelCtrl)
{
    m_minPage = 1;
    m_flags = UnisonSheet::PrintColHeader;
    //
    // get font for header/footer
    int fontSize = 11;
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    if (frame)
        fontSize = frame->GetSettings()->GetLong("/TextEditor/FontSize");

    wxFont headerFont = wxFont(fontSize, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_LIGHT);
    SetFont (headerFont);
}

bool FuncCallPrintout::OnPrintPage(int page){
    return DrawPage(GetDC(),page);
}

bool FuncCallPrintout::HasPage(int page){
    return (page >= m_minPage && page <= m_maxPage);
}

void FuncCallPrintout::GetPageInfo(int *minPage,int *maxPage,int *selPageFrom,int *selPageTo){
    *minPage=m_minPage;
    *maxPage = m_maxPage;
    *selPageFrom=m_minPage;
    *selPageTo=m_maxPage;
}

//
// printout a single page
bool FuncCallPrintout::DrawPage(wxDC *dc,int page)
{
    CalculatePagination();
    PrintHeaderFooter(page); // header, footer and page number
    //
    // draw sheet
    FuncCallSheet *sheet = m_panel->GetSheet();
    if (sheet)
        sheet->PrintSheetPage(dc, m_drawRect, page-m_minPage, UnisonSheet::PrintRowHeader );
    return true;
}

//
// Determine how many pages are in our printout.
void FuncCallPrintout::CalculatePagination() {
    // get the drawable area of the screen after headers and footers
    m_drawRect = GetDrawRect();
    FuncCallSheet *sheet = m_panel->GetSheet();
    if (sheet)
        m_maxPage = sheet->GetNumPages(m_drawRect, m_flags);
}

void FuncCallPrintout::OnPreparePrinting() {
    CalculatePagination();
}

// 143787 MEM 2012-10-04 GeneratedFinder support
///////////////////////  FuncFinderContext ///////////////////////////////////////////////

FuncFinderContext::FuncFinderContext(UTL_FunctionCall* fcobj, EVO_Test * tobj, int which_finder, int row, int col)
: FinderContext(fcobj, which_finder), _row(row), _col(col), _test_obj(tobj)
{
}

// get the cell's expression from the test object
Expr * FuncFinderContext::GetCellExpr()
{
  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};

  if( _bs && UnisonCanAccessSharedMemory() && tryShmLock)
  {
    if(_bs->GetType() == EV_FUNCTION_CALL)
    {
      UTL_FunctionCall * fcobj = (UTL_FunctionCall*)_bs;
      UTL_ToolCellData foo = fcobj->GetCellData( _row, _col );      
      return foo.GetExpr();
    }
  }
  return NULL;
}

// get the evo test object so we get the right thing for functioncall (needs to be able to deal with cctest) -
// just so it doesn't choke on it NOT that it has to support it.
EVO_Test*  FuncFinderContext::GetTestObject()
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};

  if( _test_obj && UnisonCanAccessSharedMemory() && tryShmLock)
  {
    if(_test_obj->GetType() == EV_UTEST || _test_obj->GetType() == EV_CTEST)
    {
      return (EVO_Test*)_test_obj;
    }
  }
  return NULL;
}

// returns the caption string from the object
wxString FuncFinderContext::GetCaption()
{
  if(_finderMetaData)
  {
    EVO_Test* tobj = GetTestObject();
    return _finderMetaData->GetCaption(tobj);
  }
  return wxEmptyString;
}

// checks if we need a test object in order to run this finder.
bool FuncFinderContext::ShowsRequiresTestObject()
{
  if(_finderMetaData)
   {
     EVO_Test* tobj = GetTestObject();
     if(tobj != NULL)
     {
       return false; // we don't even need to check if this requires a test object since we already have one.
     }

     int numberOfLists = GetNumberOfLists();
     for(int ii = 0; ii < numberOfLists; ii++)
     {
       if (_finderMetaData->FinderRequiresTestObject(ii, true))
         return true;
     }
  }
  return false;
}

// gets an array of strings from the object that are the contents of the list indexed by which
ExprFinderListEntryArray*  FuncFinderContext::GetListEntries(int which, Expr *expr)
{
  if(_finderMetaData)
  {
    EVO_Test* tobj = GetTestObject();
    return _finderMetaData->GetListEntries(which, expr, tobj);
  }
  return NULL;
}


