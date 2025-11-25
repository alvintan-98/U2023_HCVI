/////////////////////////////////////////////////////////////////////////////
// Name:        BinEditor.h
// Purpose:     Wafer descriptor editor
// Author:      Peter Reiter
// Licence:	LTX Proprietary Licence
/////////////////////////////////////////////////////////////////////////////
#define RED_COLOR_INDEX 2

#ifndef BINEDITOR_H
#include "BinEditor.h"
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
#include <wx/tokenzr.h>
#include <EVSODescription.hxx>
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

using namespace std;

extern ev_ExprDisplayMode getDisplayMode() ;

static const int MAX_COUNT_MAX_VALUE = 2147483647; // no idea what this means, I pulled it from binTool
const int BinSheet::num_bin_color = 10;
const int BinSheet::bin_color_map[] = 
{
    EX_BIN_COLOR_0, // bin color 0 - green
    EX_BIN_COLOR_1, // bin color 1 - yellow
    EX_BIN_COLOR_2, // bin color 2 - red
    EX_BIN_COLOR_3, // bin color 3 - blue
    EX_BIN_COLOR_4, // bin color 4 - yellow/green
    EX_BIN_COLOR_5, // bin color 5 - brick red
    EX_BIN_COLOR_6, // bin color 6 - dk blue
    EX_BIN_COLOR_7, // bin color 7 - dk green
    EX_BIN_COLOR_8, // bin color 8 - purple
    EX_BIN_COLOR_9  // bin color 9 - sky blue
};

/// @warn REQUIRED to establish the focus control
BEGIN_EVENT_TABLE ( BinWindow, wxPanel )
EVT_SET_FOCUS( BinWindow::OnFocusWindow)  // who has the focus?
EVT_SIZE( BinWindow::OnSize )
END_EVENT_TABLE ()

/**
*                  F U N C   C A L L    W I N D O W
*/

BinWindow::BinWindow(ewView *vv, wxWindow *parentTab, const wxPoint& pos, 
                     const wxSize& size, signed int )
: UnisonPanel (vv, parentTab, wxID_ANY, pos, size, wxTAB_TRAVERSAL | wxNO_BORDER, wxString(wxT("BinEditor"))),
m_sheet(NULL),m_oldSize(-1, -1)
{
    BinDocument *bin_doc = (BinDocument *) m_view->GetDocument();

    //////////////////////////////////////////////////////////////////
    //////////////////    Main Panel is this    //////////////////////
    //////////////////////////////////////////////////////////////////

    wxBoxSizer *mainSizer = new wxBoxSizer( wxVERTICAL);     // create sizer


    //////////////////////////////////////////////////////////////////
    //////////////////       Formula Bar        //////////////////////
    //////////////////////////////////////////////////////////////////

    m_command_text = new FormulaBar(this, wxID_ANY);
    m_command_text->Show();
    wxBoxSizer *formulaSizer = new wxBoxSizer( wxHORIZONTAL );
    formulaSizer->Add( m_command_text, wxSizerFlags(1).Align(wxALIGN_CENTER_HORIZONTAL).Expand() ); 
    mainSizer->Add(formulaSizer, 0, wxEXPAND );

    //////////////////////////////////////////////////////////////////
    //////////////////       Tool Bar        //////////////////////
    //////////////////////////////////////////////////////////////////

    m_toolbar = new wxToolBar( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, 
                               wxTB_NODIVIDER | wxTB_TEXT | wxTB_NOICONS, // wxTB_FLAT |
                               "BinmapToolbar" ); 
    if ( m_toolbar )
    {
        m_toolbar->SetToolBitmapSize( wxSize( 17,17) );

        m_toolbar->AddTool( IDE_BIN_MAP, "Bin Map:", wxNullBitmap, "View/Create Bin Map" );
        m_binmap_text = new wxTextCtrl(m_toolbar, wxID_ANY, "", wxDefaultPosition, wxSize(150, wxDefaultCoord), wxTE_PROCESS_ENTER);
        

        m_toolbar->AddControl (m_binmap_text);
        m_toolbar->AddTool( IDE_BIN_MAP_ACTIVE, "Active Bin Map:", wxNullBitmap, "Select Active Bin Map" );   
        m_active_binmap_text = new wxTextCtrl(m_toolbar, wxID_ANY, "", wxDefaultPosition, wxSize(150, wxDefaultCoord), wxTE_PROCESS_ENTER);
 
        m_toolbar->AddControl (m_active_binmap_text);
        m_toolbar->Realize();

        m_toolbar->Connect( IDE_BIN_MAP, wxEVT_COMMAND_MENU_SELECTED,
                            wxCommandEventHandler( BinWindow::OnCommand), NULL, this );
        m_toolbar->Connect( IDE_BIN_MAP_ACTIVE, wxEVT_COMMAND_MENU_SELECTED,
                            wxCommandEventHandler(BinWindow::OnCommand ), NULL, this );

        m_binmap_text->Connect (m_binmap_text->GetId(), wxEVT_COMMAND_TEXT_ENTER,
                                 wxCommandEventHandler( BinWindow::OnCommand), NULL, this );
        m_active_binmap_text->Connect (m_active_binmap_text->GetId(),wxEVT_COMMAND_TEXT_ENTER,
                                       wxCommandEventHandler( BinWindow::OnCommand), NULL, this );
        mainSizer->Add( m_toolbar, 0, wxEXPAND );
    }
    //////////////////////////////////////////////////////////////////
    //////////////            Sheet                       ////////////
    //////////////////////////////////////////////////////////////////
    wxBoxSizer *blockSizer = new wxBoxSizer( wxHORIZONTAL );
    m_sheet = new BinSheet( this, wxID_ANY, wxDefaultPosition, wxDefaultSize);
    // Set the height of a row or width of a col, -1 notation for labels
    //  use height/width = -1 to autosize from the row/col labels
    //  if ignore_min_size then set the value as is
    m_sheet->SetRowHeight( -1, 0);
    m_sheet->SetColWidth( -1, 0 );
    m_sheet->SetFormulaBar(m_command_text);
    m_sheet->SetView(m_view);

    if (bin_doc)
    {
        BinSheetTable *i_table = bin_doc->GetTableData();
        m_sheet->SetTable(i_table, false ); // TRUE
    }

    // this is needed to establish focus in this editor, otherwise
    // the focus would be on the wxPanel, which is almost entirely
    // covered with controls....
    m_sheet->Connect(wxID_ANY, wxEVT_SET_FOCUS,
                     wxFocusEventHandler(BinWindow::OnFocusWindow),(wxObject*) NULL,this);

    m_sheet->Connect(m_sheet->GetId(), wxEVT_UPDATE_UI, 
                     wxUpdateUIEventHandler (BinWindow::OnUpdateUI), NULL, this );

    mainSizer->Add(m_sheet, 1, wxEXPAND );

    //////////////////////////////////////////////////////////////////
    //////////////////        Finish It        //////////////////////
    //////////////////////////////////////////////////////////////////
    SetSizerAndFit(mainSizer);
    SetMinSize(wxDefaultSize);

    m_command_text->SetActiveId(m_sheet->GetId());

}

BinWindow::~BinWindow()
{
}

void BinWindow::OnUpdateUI( wxUpdateUIEvent& event)
{
}

void BinWindow::RefreshBinMap()
{
    ewView *viewx = GetView();

    if (viewx && viewx->GetDocument())
    {
        bool bin_map_is_active = false;
        BinDocument *bin_doc = (BinDocument *)viewx->GetDocument();
        EVO_BinMap *activeBinMap = (EVO_BinMap *)EV_CURTP->GetActiveBinMap();
        //
        // display active binmap
        if (activeBinMap && m_active_binmap_text)
            m_active_binmap_text->SetValue (activeBinMap->GetName());
        //
        // if view binmap is null, set it to the active binmap
        if (activeBinMap && (bin_doc->GetViewBinMap() == NULL))
            bin_doc->SetViewBinMap(activeBinMap);
        //
        // display view binmap
        if (m_binmap_text && !bin_doc->GetViewBinMapName().IsEmpty())
            m_binmap_text->SetValue (bin_doc->GetViewBinMapName());

        // This check is here for no other reason than that it matches
        // legacy behavior.
        bin_map_is_active = activeBinMap && (activeBinMap == bin_doc->GetViewBinMap());
        bin_doc->SetBinMapActive(bin_map_is_active);
    }
}

void BinWindow::DoRefresh()  // get the sheet to redraw
{
//    wxLogMessage( wxT("BinWindow::DoRefresh() blockSheet = 0x%X"), (int)m_sheet);
    ewView *viewx = GetView();
    if (viewx)
    {
        BinDocument *bin_doc = (BinDocument *)viewx->GetDocument();

        // fixed in SPR 132944 since I couldn't properly test that fix until I got this fixed
        SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
        if (bin_doc && UnisonCanAccessSharedMemory() && tryShmLock)
        {
            RefreshBinMap();
            //
            // update sheet
            BinSheetTable *sheet_table = bin_doc->GetTableData();
            if (sheet_table)
                sheet_table->Rebuild(true);
        }
    }

}

void BinWindow::OnSize(wxSizeEvent &event)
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
    if (m_sheet)
    {
       m_sheet->CalcWindowSizes(true);
       m_sheet->BeginBatch();
       m_sheet->EndBatch(true);
    }

    event.Skip(true);
}
void BinWindow::OnFocusWindow( wxFocusEvent &event ) 
{
    // tell the docmanager that this is the focused view
    ewView *viewx = GetView();
    if (viewx)
    {
        ewDocManager *edm = viewx->GetDocumentManager();
        if (edm)
            edm->ActivateView( viewx, true );
    }
    event.Skip(); // text editor did this, we should too?
}


void BinWindow::OnCommand (wxCommandEvent &event )
{
    // wxLogMessage( wxT("BinWindow::OnCommand() id = %d"), event.GetId() );
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if (UnisonCanAccessSharedMemory() && tryShmLock)
    {
        BinDocument *bin_doc = (BinDocument *) m_view->GetDocument();
        if (bin_doc == NULL) return;

        switch (event.GetId())
        {
        case IDE_BIN_MAP: // view binmap change
            {   
                wxArrayString arrytypes (1, "BinMap");;
                wxString seed = "";
                wxArrayString objectList;
                int num_obj = ewFindObjectName2( this, arrytypes, objectList, seed, true, false);// in ewObjectFinder.cpp

                for ( int obj = 0 ; obj < objectList.GetCount() && num_obj > 0; obj++ )
                {
                    wxString theName = objectList[obj];
                    if ( !theName.IsEmpty() )
                        bin_doc->SetViewBinMapByName (theName);
                }
                bin_doc->UpdateAllViews();
            }
            break;
        case IDE_BIN_MAP_ACTIVE: // active binmap change
            {   
                wxArrayString arrytypes (1, "BinMap");;
                wxString seed = "";
                wxArrayString objectList;
                int num_obj = ewFindObjectName2( this, arrytypes, objectList, seed, false, false);// in ewObjectFinder.cpp

                for ( int obj = 0 ; obj < objectList.GetCount() && num_obj > 0; obj++ )
                {
                    wxString theName = objectList[obj];
                    if ( !theName.IsEmpty() )
                    {
                        EVO_BinMap *binMap = (EVO_BinMap *)TR_FindSymbol(theName.c_str(), EV_BIN_MAP);
                        if (binMap)
                            EV_CURTP->SetActiveBinMap (binMap);

                        RefreshBinMap();
                    }
                }
            }
            break;
        }
    }
}


/**
*                            F u n c   C a l l    V i e w
*/

IMPLEMENT_DYNAMIC_CLASS(BinView, ewView)
BEGIN_EVENT_TABLE( BinView, ewView)
//EVT_MENU( TEST_EXECUTE_ID, BinView::OnCommand)
END_EVENT_TABLE ()

BinView::BinView(): ewView(),
m_parent(NULL),
m_panel(NULL)
{
    Connect( wxID_ANY, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(BinView::OnCommand ) );
    Connect( wxID_ANY, wxEVT_COMMAND_FIND, wxFindDialogEventHandler( BinView::OnFind));
    Connect( wxID_ANY, wxEVT_COMMAND_FIND_NEXT, wxFindDialogEventHandler( BinView::OnFind));
    Connect( wxID_ANY, wxEVT_COMMAND_FIND_REPLACE, wxFindDialogEventHandler( BinView::OnFind));
    Connect( wxID_ANY, wxEVT_COMMAND_FIND_REPLACE_FIND, wxFindDialogEventHandler( BinView::OnFind));
    Connect( wxID_ANY, wxEVT_COMMAND_FIND_REPLACE_ALL, wxFindDialogEventHandler( BinView::OnFind));
    Connect( wxID_ANY, wxEVT_COMMAND_FIND_CLOSE, wxFindDialogEventHandler( BinView::OnFind));
}

BinView::~BinView() 
{
 
}

void BinView::OnFind(wxFindDialogEvent& event) // find event handlers
{
  event.Skip();

  wxEventType type = event.GetEventType();
  BinWindow *binWindow = (BinWindow *)GetWindow();
  if(binWindow == NULL)
  {
    return;
  }
  BinSheet * sheet = (BinSheet*)binWindow->GetSheet();
  if(sheet == NULL)
   {
     return;
   }
  IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
  TTFindReplaceDialog * dlg = (TTFindReplaceDialog*)event.GetDialog();

  wxString strInfo = "";
  bool bGoodInfo = FindHelper::OnFindReplaceInSheet(event, sheet, strInfo );
  if( frame )frame->UnisonStatusText(strInfo);

  if(!bGoodInfo)
  {
    dlg->SetInfoString(strInfo);
  }
}

void BinView::OnChangeFilename()
{
}

/** OnCreate()  ewDocManager or ewDocument creates a ewView via an
    ewDocTemplate. Just after the ewDocTemplate creates the ewView, 
    it calls ewView::OnCreate. In its OnCreate member function, the
    ewView can create a ewDocChildFrame or a derived class. This 
    ewDocChildFrame provides user interface elements to view and/or 
    edit the contents of the ewDocument. By default, simply returns 
    true. If the function returns false, the view will be deleted. 
*/
bool BinView::OnCreate( ewDocument *doc, signed int ) // flags)
{
    bool addpageselect = false;
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    if (frame && frame->GetSettings())
        addpageselect = frame->GetSettings()->GetBool("/Aui/AddPageSelect");

    wxAuiNotebook *editorfarm = (wxAuiNotebook *)wxWindow::FindWindowById(IDE_EDITORFARM);
    if (editorfarm && doc )
    {
        m_panel = new BinWindow(this, editorfarm, wxDefaultPosition, wxDefaultSize, 0 ); // m_parent
        if (m_panel)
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
void BinView::OnDraw(wxDC *)
{
    // wxLogMessage( wxT("BinWindow::OnDraw()") );
}

exIdHandles BinView::GetMenuHandles()
{
    exIdHandles viewMenuHandles;
    bool amCurrentView = GetDocument() == GetDocumentManager()->GetCurrentDocument(); 
    bool canExecGhost = UnisonCanExecGhost();
    bool compileInProcess = UnisonCompileInProcess();

    if (amCurrentView)
    {
        viewMenuHandles.Add(wxID_PRINT_SETUP);
        viewMenuHandles.Add(wxID_PREVIEW);
        viewMenuHandles.Add(wxID_PRINT);
        viewMenuHandles.Add(COPY_PRIMARY_MENU_ID);
        if (canExecGhost && !compileInProcess)
        {
            viewMenuHandles.Add(CUT_MENU_ID);
            if (wxTheClipboard->IsSupported( wxDF_TEXT ))viewMenuHandles.Add(PASTE_MENU_ID);
        }
        viewMenuHandles.Add(REPLACE_MENU_ID);//AA.
    }
    viewMenuHandles.Add(CLOSE_ALL_MENU_ID);
    return(viewMenuHandles);
}

exIdHandles BinView::GetToolbarHandles()
{
    exIdHandles viewMenuHandles;
    bool amCurrentView = GetDocument() == GetDocumentManager()->GetCurrentDocument(); 
    bool canExecGhost = UnisonCanExecGhost();
    bool compileInProcess = UnisonCompileInProcess();

    if (amCurrentView)
    {
        viewMenuHandles.Add(wxID_PRINT);
        viewMenuHandles.Add(COPY_PRIMARY_MENU_ID);
        if (canExecGhost && !compileInProcess)
        {
            viewMenuHandles.Add(CUT_MENU_ID);
            if (wxTheClipboard->IsSupported( wxDF_TEXT ))viewMenuHandles.Add(PASTE_MENU_ID);
        }

        viewMenuHandles.Add(REPLACE_MENU_ID);//AA.
    }
    if (GetDocumentManager()->GetEwdvDebug() & EWDV_DEBUG_07)
    {
        wxLogMessage(wxT("BinView::GetToolbarHandles %s %s"),
                     amCurrentView? "am current view" : "",
                     canExecGhost ? "can exec ghost" : "");
    }
    return(viewMenuHandles);
}

/// callable to update the menus based upon the current state of the test editor
void BinView::UpdateMenus()
{
    IdeFrame *mainFrame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
    bool amCurrentView = GetDocument() == GetDocumentManager()->GetCurrentDocument(); 
    bool canExecGhost = UnisonCanExecGhost();
    bool compileInProcess = UnisonCompileInProcess();

    if (GetDocumentManager()->GetEwdvDebug() & EWDV_DEBUG_07)
    {
        wxLogMessage(wxT("BinView::UpdateMenus %s %s"),
                     amCurrentView? "am current view" : "",
                     canExecGhost ? "can exec ghost" : "");
    }

    if (mainFrame && mainFrame->GetDocManager() && GetDocument())
    {
        ex_menubar_manager * menu_bar_manager = mainFrame->GetDocManager()->GetMenuManager();
        if (menu_bar_manager)
        {
            exIdHandles viewMenuHandles;

            // if we're not the current view, then we're not responsible for keeping these up to date      
            if (amCurrentView)
            {
                viewMenuHandles.Add(wxID_PRINT_SETUP);
                viewMenuHandles.Add(wxID_PREVIEW);
                viewMenuHandles.Add(wxID_PRINT);
                viewMenuHandles.Add(COPY_PRIMARY_MENU_ID);
                menu_bar_manager->enable_on(viewMenuHandles);

                // now the variable stuff
                viewMenuHandles.Empty();
                viewMenuHandles.Add(CUT_MENU_ID);
                viewMenuHandles.Add(PASTE_MENU_ID);

                if (canExecGhost && !compileInProcess)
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

void BinView::UpdateToolbars()
{
    IdeFrame *mainFrame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
    bool amCurrentView = GetDocument() == GetDocumentManager()->GetCurrentDocument(); 
    bool canExecGhost = UnisonCanExecGhost();
    bool compileInProcess = UnisonCompileInProcess();

    if (GetDocumentManager()->GetEwdvDebug() & EWDV_DEBUG_07)
    {
        wxLogMessage(wxT("BinView::UpdateToolbars %s %s"),
                     amCurrentView? "am current view" : "",
                     canExecGhost ? "can exec ghost" : "");
    }

    if (mainFrame && mainFrame->GetDocManager() && GetDocument())
    {
        ex_toolbar_manager * tool_bar_manager = mainFrame->GetDocManager()->GetToolbarManager();
        if (tool_bar_manager)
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
void BinView::OnUpdate(ewView *, wxObject *hint)
{
    BinWindow* twin = (BinWindow*)GetEditor();
    if ( twin )
    {
        UpdateMenus();
        UpdateToolbars();
        if ( UnisonCanAccessSharedMemory())
        {
            twin->DoRefresh();
        }
    }
}

///< for aui gui changes 
void BinView::ChangeAuiTitle( const wxString &str )  
{
    // lookup just wtf this things is...
    wxAuiNotebook* ctrl = (wxAuiNotebook*)m_panel->GetParent();
    if (ctrl && GetWindow() != NULL )
    {
        int page = ctrl->GetPageIndex(m_panel);
        if ( page >= 0 )
        {
            ctrl->SetPageText ( page, str);
        }
    }
}

void BinView::ChangeAuiBitmap( ewViewIcons whichicon ) ///< for aui gui changes
{
    wxAuiNotebook* ctrl = (wxAuiNotebook*)m_panel->GetParent();
    if (ctrl && GetWindow() != NULL )
    {
        int page = ctrl->GetPageIndex(m_panel);
        if ( page >= 0 )
        {
            wxBitmap m_bitmap = wxNullBitmap;
            switch (  whichicon )
            {
            case EwIconObject : m_bitmap = wxBitmap( mini2xpm(MINI_BINMAP) ); // tab_object_xpm ); break;
            default : break;
            }
            if ( !m_bitmap.IsOk() )
                m_bitmap = wxArtProvider::GetBitmap( wxART_MISSING_IMAGE );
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
bool BinView::OnClose(bool deleteWindow )
{
    if (!GetDocument()->Close())
        return(false);

    Activate(false);

    BinDocument * doc = (BinDocument*)GetDocument();
    doc->UnregisterObjects();

    if (deleteWindow)
    {
        // tell the aui to remove the page this view occupies
        wxAuiNotebook* ctrl = (wxAuiNotebook*)m_panel->GetParent();
        if (ctrl && GetWindow() != NULL)
        {
            int page = ctrl->GetPageIndex(m_panel);
            if ( page >= 0 )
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


#include <wx/clipbrd.h>
#include <wx/dataobj.h>

// edit event handlers
void BinView::OnCommand (wxCommandEvent &event )
{
    if (event.GetId() == wxID_PRINT || event.GetId() == wxID_PREVIEW || event.GetId() == wxID_PRINT_SETUP)
    {
        event.Skip();      // print events get handled by the doc manager
    }
}

wxString BinView::GetSelection()//AA.
{
  wxString value= "";

  BinWindow *binWindow = (BinWindow *)GetWindow();
  if(binWindow == NULL)
  {
    return "";
  }

  BinSheet* sheet = (BinSheet*)binWindow->GetSheet();
  wxSheetCoords coords = sheet->GetGridCursorCell();
  
  LTXSheetCacheTable* table = (LTXSheetCacheTable*)sheet->GetTable();

  if(table)
  {
    value = table->GetString(coords);
  }

  return value;
}

/**
*             F U N C   C A L L   D O C U M E N T
*/

/** @note the IMPLEMENT_DYNAMIC_CLASS(className, baseClassName) is
    used in a C++ implementation file to complete the declaration 
    of a class that has run-time type information, and whose 
    instances can be created dynamically.
 */
IMPLEMENT_DYNAMIC_CLASS(BinDocument, ewDocument)


BinDocument::BinDocument()
:ewDocument (),
m_table(NULL),
m_bin_obj(),
m_bin_obj_name(),
m_selected_bin(0),
m_view_bin_map(),
m_view_bin_map_obj(NULL),
m_is_active(false)
{
    IdeConfigAccess * access = NULL;
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    if (frame)
        access = frame->GetConfigAccess();

    m_table = new BinSheetTable(this, access);

}

BinDocument::~BinDocument()
{
    m_table = NULL;
}
// 146032 MEM returns true if its basesymbol is still valid
bool BinDocument::ValidBaseSymbol(bool checkEmpty)
{
  if (checkEmpty && m_view_bin_map.IsEmpty())
    return true;

  SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
  if(UnisonCanAccessSharedMemory() && tryShmLock)
  {
    if(!m_view_bin_map.IsEmpty())
    {
      return (TR_FindSymbol( m_view_bin_map.c_str() ) != NULL);      
    }
  }
  return false; // we should only be calling this from the client message processing so, I assume that we have the semaphore.
}
// 146032 MEM sets the base symbol to NULL - DON'T delete, DON'T unregister. our pointer is dead!
void BinDocument::QuitObject()
{
  m_view_bin_map_obj = NULL; // not delete, no unregister our base symbol is dead
}


void BinDocument::RegisterObjects()
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if (UnisonCanAccessSharedMemory() && tryShmLock)
    {
        for (map <wxString, EVO_Bin *>::iterator m_bin_obj_iter = m_bin_obj.begin(); m_bin_obj_iter != m_bin_obj.end(); m_bin_obj_iter++)
        {
            EVO_Bin *bin_obj = (*m_bin_obj_iter).second;
            if (bin_obj && WindowID != 0 && !bin_obj->AmIRegistered())
            {
                bin_obj->Register(WindowID);
            }
        }
    }
}

void BinDocument::UnregisterObjects()
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if (UnisonCanAccessSharedMemory() && tryShmLock)
    {
        for (map <wxString, EVO_Bin *>::iterator m_bin_obj_iter = m_bin_obj.begin(); m_bin_obj_iter != m_bin_obj.end(); m_bin_obj_iter++)
        {
            EVO_Bin *bin_obj = (*m_bin_obj_iter).second;
            if (bin_obj && WindowID != 0 && bin_obj->AmIRegistered())
            {
                bin_obj->UnRegister(WindowID);
            }
        }
    }
}

bool BinDocument::OnClientMessage(void * client_obj_ptr, int16 message1, int16 message2,
                                  int16 message3, int16 message4, int16 message5)
{
    bool wasHandled = true;
    BaseSymbol * objPtr = (BaseSymbol *)client_obj_ptr;
    SharedMemory::lock shmLock;

    switch (message1)
    {
    case EV_TEST_PROG :
        {
            if ( ( message2 == EV_RESET ) || (message2 == EV_TP_NT_SHOW_STATE && message3 == EV_TP_RESET) )
            {
                GetTableData()->RefreshColumn(BIN_COLUMN_COUNT); // reset 
            }
            if ( message2 == EV_TP_NT_SHOW_STATE && message3 == EV_TP_RUNNING )
                GetTableData()->RefreshColumn(BIN_COLUMN_COUNT); // program running

            if ( message2 == EV_TP_NT_SHOW_STATE && message3 == EV_TP_CADENCE_BREAK )
                GetTableData()->RefreshColumn(BIN_COLUMN_COUNT); // program at cadence breakpoint

            if ( message2 == EV_TP_NT_BREAK )  // at a breakpoint?
                GetTableData()->RefreshColumn(BIN_COLUMN_COUNT); // at breakpoint?

            if ( message2 == EV_TP_NT_LOADBOARD )
                GetTableData()->RefreshColumn(BIN_COLUMN_COUNT); //active loadboard changed 

            if ((message2 ==  EV_TP_NT_ENDBATCH) || (message2 == EV_RENAME)) // bin or binmap object got deleted or renamed
            {
              // so this will get updated as well133292 1/17/2011 MEM
              // MEM 146032 04-15-2013 We no longer get the pointer so will need to always do this.
              m_view_bin_map.Empty();
              m_view_bin_map_obj = NULL;
              BinWindow *binWindow = (BinWindow *)GetFirstView()->GetWindow();
              if (binWindow)
                  binWindow->RefreshBinMap();
              GetTableData()->RefreshColumn(BIN_COLUMN_HWBIN);
              UpdateBinList (true);
            }
            if ( message2 == EV_TP_NT_BINMAP )  // active binmap changed
            {
                BinWindow *binWindow = (BinWindow *)GetFirstView()->GetWindow();
                if (binWindow)
                    binWindow->RefreshBinMap();
            }
            if ( message2 == EXEC_SUMMARY )
            {
                GetTableData()->RefreshColumn(BIN_COLUMN_COUNT);
            }
            if (message2 == EV_OBJECT_NEW )
            {
                UpdateBinList (true);
                BinWindow *binWindow = (BinWindow *)GetFirstView()->GetWindow();
                if (binWindow)
                {
                  BinSheet * sheet = (BinSheet*)binWindow->GetSheet();
                  if(sheet)
                  {
                    int last_row = GetBinObjectCount()+1; // only add one so we convert from count to index
                    sheet->SetGridCursorCell(wxSheetCoords(last_row , BIN_COLUMN_NAME));
                  }
                }
            }
        }
        break;
    case EV_BIN:
        GetTableData()->RefreshBinObj((EVO_Bin *)objPtr);
        break;
    case EV_BIN_MAP:
        GetTableData()->RefreshColumn(BIN_COLUMN_HWBIN);
        break;
    case EV_FLOW:
        GetTableData()->RefreshColumn(BIN_COLUMN_COUNT);
        break;
    case EV_ETEST:
        break;
    case EV_GLOBAL_REFRESH :
        UpdateBinList (true);
        break;
    case EV_DISPLAY_SITE_CHANGE :
        GetTableData()->RefreshColumn(BIN_COLUMN_COUNT);
        break;
    case EV_LOADED_SITE_CHANGE :// 12-15-94 VG
        GetTableData()->RefreshColumn(BIN_COLUMN_COUNT);
        break;
    case EV_OBJECT_NEW:
        UpdateBinList (true);
        break;
    case EV_DELETE:
    case EV_OBJECT_DEL: // bin or binmap object got deleted
        if (objPtr == GetViewBinMap())
        {
            m_view_bin_map.Empty();
            m_view_bin_map_obj = NULL;
            BinWindow *binWindow = (BinWindow *)GetFirstView()->GetWindow();
            if (binWindow)
                binWindow->RefreshBinMap();
            GetTableData()->RefreshColumn(BIN_COLUMN_HWBIN);
            UpdateBinList (true);// 133292 1/17/2011 MEM
        }
        else
            UpdateBinList (true);
        break;
    case EV_RENAME: // bin or binmap was renamed
        if (objPtr == GetViewBinMap())
        {
            m_view_bin_map = GetViewBinMap()->GetName();
            BinWindow *binWindow = (BinWindow *)GetFirstView()->GetWindow();
            if (binWindow)
                binWindow->RefreshBinMap();
            GetTableData()->RefreshColumn(BIN_COLUMN_HWBIN);
        }
        else
            UpdateBinList (true);
        break;
    case EV_CHANGE:
        UpdateBinList (true);
        break;
    default : 
        break;
//         cout << "OnClientMessage:" << client_obj_ptr << " [1]=" << message1;
//         cout << " [2]=" << message2;
//         cout  << " [3]=" << message3 << " [4]=" << message4 << " [5]=" << message5;
//         if (objPtr && message1 != EV_OBJECT_DEL)
//             cout << " name=" << objPtr->GetName();
//         cout << endl;
//         cout << "MESSAGE NOT HANDLED" << endl;
//         wasHandled = false;
    } // end switch    switch (message1)
    return wasHandled;
}

BinSheetTable *BinDocument::GetTableData() 
{
    return(m_table);
}


void BinDocument::UpdateBinList( bool update_views )
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if (UnisonCanAccessSharedMemory() && tryShmLock)
    {
        // if view bin map no longer exists, clear it.
        if (GetViewBinMap() == NULL)
            SetViewBinMapByName (_T(""));

        map <wxString, EVO_Bin *> new_bin_obj;
        multimap <int, wxString> swbin_sort;         // a helper to sort bins by soft bin number

        int bin_count = TR_GetNumOfNames(EV_BIN);
        char_list *Params = new char_list ( bin_count, EV_SYMBOL_NAME_LEN );
        if (Params)
        {
            TR_GetNameList ( Params->get_list(), bin_count, EV_SYMBOL_NAME_LEN, EV_BIN);

            for (int bin_idx = 0; bin_idx < bin_count; bin_idx++)
            {
                const char *bin_name = Params->get_entry(bin_idx);
                if (bin_name)
                {
                    EVO_Bin * bin_obj = (EVO_Bin*)TR_FindSymbol(bin_name, EV_BIN);
                    if (bin_obj)
                    {
                        wxString bin_name_string = bin_name;
                        new_bin_obj[bin_name_string] = bin_obj;
                        swbin_sort.insert ( pair<int, wxString> (bin_obj->GetSoftBinNumber(), bin_name));
                    }
                }
            }
        }
        //
        // the list of bin objects has changed
        if (new_bin_obj != m_bin_obj)
        {
            UnregisterObjects();
            m_bin_obj = new_bin_obj;            // Assign the new map to the class member
            RegisterObjects();
        }
        m_bin_obj_name.clear();
        //////////////////////////////////////////////////////////////
        // Rebuilding the name vector 
        //////////////////////////////////////////////////////////////
        for (multimap <int, wxString>::iterator swbin_sort_iter = swbin_sort.begin(); swbin_sort_iter != swbin_sort.end(); swbin_sort_iter++)
            m_bin_obj_name.push_back ((*swbin_sort_iter).second);
    }
    if (update_views)
    {
        UpdateAllViews();
    }
}


// Since text windows have their own method for saving to/loading from files,
// we override OnSave/OpenDocument instead of Save/LoadObject

/** Constructs an output file stream for the given filename (which must
    not be empty), and calls SaveObject. If SaveObject returns true, the
    document is set to unmodified; otherwise, an error message box is
    displayed.
*/
bool BinDocument::OnSaveDocument( const wxString& ) // filename
{
    // doesnt need to implement save 
    return(true);
}

void BinDocument::GlobalRefresh()
{
}

/** Constructs an input file stream for the given filename (which must 
    not be empty), and calls LoadObject. If LoadObject returns true, the
    document is set to unmodified; otherwise, an error message box is 
    displayed. The document's views are notified that the filename has 
    changed, to give windows an opportunity to update their titles. All 
    of the document's views are then updated.
 */
bool BinDocument::OnOpenDocument(const wxString& filename)
{
    UpdateBinList (true);
    return true;
}


/** The default implementation calls OnSaveModified and
    DeleteContents, makes a default title for the document, 
    and notifies the views that the filename (in fact, the 
    title) has changed. 
*/
bool BinDocument::OnNewDocument()
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if (UnisonCanAccessSharedMemory() && tryShmLock)
    {
        wxString filename = GetFilename();
        // fix the tab, both the filename and (document)title are valid
        if (GetFirstView())
            ((BinView*)GetFirstView())->ChangeAuiTitle ( filename );

        UpdateBinList (true);
        return true;
    }
    return false;
}

//
// set the bin as selected
bool BinDocument::SelectBin (wxString binName, bool createIfNotFound)
{
    int found = false;
    UpdateBinList(false);
    for (int ii = 0; ii < GetBinObjectCount(); ii++)
    {
        if (GetBinObjectName(ii) == binName)
        {
            m_selected_bin = ii;
            // Make the selected cell the name of the bin we are selecting.
            // This might break someday, because the spreadsheet coordinates 
            // aren't guaranteed to match the cache coordinates. For now
            // however, we aren't doing anything to make them different.
            wxSheetCoords nameCoords (ii+1, BIN_COLUMN_NAME);
            BinWindow *binWindow = (BinWindow *)GetFirstView()->GetWindow();
            if (binWindow)
            {
                BinSheet *sheet = binWindow->GetSheet();
                if (sheet)
                    sheet->AdjustRightMouseSelection(nameCoords);
            }
            found = true;
        }
    }
    if (!found && createIfNotFound)
    {
      EV_CURTP->Notify(EV_TP_NT_STARTBATCH);// MEM 146032 04-15-2013
      EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 04-15-2013 So no other messages are sent
      XFlush(DisplayP);// MEM 146032 04-15-2013

      EVO_Bin *bin_obj = (EVO_Bin *)new(BASE_SHMINFO) EVO_Bin( binName.c_str() );

	if (bin_obj) bin_obj->PutXColorMapIndex(RED_COLOR_INDEX); //131274.2
  EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 04-15-2013 So other messages will be sent
  EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 04-15-2013
  XFlush(DisplayP);    


        found = SelectBin (binName, false);
        UpdateAllViews();
    }
    return found;
}

//
// set the view bin map
bool BinDocument::SelectBinMap (wxString binMapName)
{
    SetViewBinMapByName(binMapName);
    BinWindow *binWindow = (BinWindow *)GetFirstView()->GetWindow();
    if (binWindow)
        binWindow->RefreshBinMap();
    GetTableData()->RefreshColumn(BIN_COLUMN_HWBIN);
    return true;
}

/**   You may need to override this if your document view maintains
      its own record of being modified (for example if using wxTextWindow
      to view and edit the document).
      @return  true if the document has been modified since the
      last save, false otherwise.
*/
bool BinDocument::IsModified(void) const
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
void BinDocument::Modify(bool mod)
{
    ewDocument::Modify(mod);
}


wxString BinDocument::GetBinObjectName (int which) const
{
    if (which >= 0 && which < m_bin_obj_name.size())
        return m_bin_obj_name[which];
    else
        return wxString();
}

EVO_Bin *BinDocument::GetBinObject (wxString name)
{
    if (m_bin_obj.count(name) != 0)
        return m_bin_obj[name];
    else
        return NULL;
}

EVO_BinMap *BinDocument::GetViewBinMap()
{
    return m_view_bin_map_obj;
}

void BinDocument::SetViewBinMap(EVO_BinMap *binMap)
{
    if (binMap)
        SetViewBinMapByName(binMap->GetName());
}

const wxString &BinDocument::GetViewBinMapName() const
{
    return m_view_bin_map;
}

void BinDocument::SetViewBinMapByName(wxString binMapName)
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if (UnisonCanAccessSharedMemory() && tryShmLock)
    {
        EVO_BinMap * old_view_bin_map_obj = m_view_bin_map_obj;
        m_view_bin_map_obj = (EVO_BinMap*)TR_FindSymbol(binMapName, EV_BIN_MAP);
        if (!m_view_bin_map_obj)
        {
            m_view_bin_map_obj = old_view_bin_map_obj;
        }
        else
        {
            m_view_bin_map = binMapName;

            if (old_view_bin_map_obj && WindowID != 0 && old_view_bin_map_obj->AmIRegistered())
                old_view_bin_map_obj->UnRegister(WindowID);

            if (m_view_bin_map_obj && WindowID != 0 && !m_view_bin_map_obj->AmIRegistered())
                m_view_bin_map_obj->Register(WindowID);
        }
    }
}

int BinDocument::GetBinObjectCount () const
{
    return m_bin_obj.size();
}

void BinDocument::DebugDump()
{
    if ( !UnisonCanAccessSharedMemory() )
    {
        return;
    }
}

///////////////////////////////////////////////////////////////////////////////////////////
// 
//                       F u n c C a l l   S h e e t   T a b l e
// 
///////////////////////////////////////////////////////////////////////////////////////////

BinSheetTable::BinSheetTable(BinDocument *parent, LTXConfigAccess *access)
: LTXSheetCacheTable (), m_document(parent), m_formula_string()
{
    CacheTableWx * cacheTable = new CacheTableWx();
    SetCacheTablePtr(cacheTable);
    SetConfigAccess(access);

    LTXSheetAttrProvider *myattrp = new LTXSheetAttrProvider;
    myattrp->SetGridTablePtr(this);
    SetAttrProvider( myattrp, true );

    BinSheetAdapter * adapter = new BinSheetAdapter();
    adapter->SetSheetTable(this);
    SetSheetAdapter(adapter);
    _ColumnWidths.Empty();
}

BinSheetTable::~BinSheetTable()
{
} 
/**
 * doViewRebuild updates the CacheDisplayWrapper, tree, and spanning. It applies
 * any column width changes.
 */
void BinSheetTable::doViewRebuild()
{
    // now update the actual column widths.
    ApplyColumnWidths();
}
void BinSheetTable::UserChangedColumnWidth()
{
    // when the user changes the column widths, all we have to do is update 
    // the view, but not the cache.
    doViewRebuild();
}

/// helper function to get access to this test window
BinWindow * BinSheetTable::GetBinWindow()
{
    BinSheet *sheet = (BinSheet *)GetView(); // get wxsheet we use ..
    return(sheet->GetBinWindow());
}

void BinSheetTable::ApplyColumnWidths()
{
    BinSheet * sheet = (BinSheet*)GetView();
    if (sheet == NULL)
    {
        return;
    }
    int num_cols = GetNumberCols();
    _ColumnWidths.SetCount(num_cols, -1);
    wxArrayInt userWidths = GetUserColumnWidths();
    userWidths.SetCount(num_cols, -1);

    int col = 0;
    sheet->BeginBatch();
    // regardless whether this is wrapped or not, use what we can
    for (col = 0; col < num_cols; col++)
    {
        // first copy the value into the combined column widths list
        if (userWidths[col] > 0)
        {
            _ColumnWidths[col] = userWidths[col];
        }

        // now figure out what to do about it.
        if (_ColumnWidths[col] > 0) sheet->SetColWidth(col, _ColumnWidths[col]);
        else sheet->AutoSizeCol(col, false);
    }

    sheet->EndBatch();
}


int BinSheetTable::GetNumberRows()
{
  // add one for the heading and one for the blank row
    return(m_document->GetBinObjectCount()+2);
}

int BinSheetTable::GetNumberCols()
{
    return(BIN_COLUMN_MAX);
}

void BinSheetTable::UpdateSettings()
{
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    IdeSettings *settings = frame->GetSettings();  

    BinSheetAdapter* adapter = GetBinSheetAdapter();
    if (adapter && settings)
    {
//         adapter->SetColumnBoundaries(settings->GetLong("/TestEditor/ColumnWidth/Minimum"),
//                                      settings->GetLong("/TestEditor/ColumnWidth/Maximum"));
    }
}

void BinSheetTable::Rebuild(bool redrawTable)
{
    BinSheet * sheet = (BinSheet*)GetView();
    sheet->BeginBatch();
    FlushCache();            // since this is a complete rebuild, dump the cache and the wrapper map
    makeAll();               // makes the cachetable contents and the test wrapper map contents
    sheet->Refresh();
    ApplyColumnWidths();
    sheet->EndBatch();
    if (redrawTable) sheet->Refresh();
}

void BinSheetTable::FlushCache()
{
    CacheTableWx * cacheTable = GetCacheTablePtr();
    if (cacheTable)
    {
        cacheTable->Zap();
    }
}


void BinSheetTable::ResetString()
{
    // cause us to reread the cached cell
    m_formula_string = wxEmptyString;
    SetEditMode(wxSheetCoords(wxDefaultCoord, wxDefaultCoord));
}


/// Sets the stored cmd string
void BinSheetTable::SetString(const wxSheetCoords &coords, const wxString& buffer)  
{
    m_formula_string = buffer;
    SetEditMode(coords);
}


wxString BinSheetTable::GetString(const wxSheetCoords &coords )  
{
    if (m_formula_string.IsEmpty() || !IsEditMode(coords))
    {
        BinSheetAdapter * adapter = GetBinSheetAdapter();
        CacheTableWx * cacheTable = GetCacheTablePtr();
        wxSheet * sheet = GetView();
        wxString buffer = wxEmptyString;

        if (cacheTable && adapter && wxSheet::IsGridCell(coords))
        {
            int cache_row = 0, cache_col = 0;
            if (adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
            {
                CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
                if (cell)
                    buffer = cell->FetchCellCmdStr();
            }
        }
        return buffer;
    }
    return m_formula_string;
}

wxString BinSheetTable::GetValue( const wxSheetCoords &coords )  
{
    BinSheetAdapter * adapter = GetBinSheetAdapter();
    CacheTableWx * cacheTable = GetCacheTablePtr();
    wxSheet * sheet = GetView();

    if (sheet->IsCellEditControlShown() || IsEditMode(coords) || coords.GetCol() ==BIN_COLUMN_PASSFAIL)
        return(GetString(coords));

    if (cacheTable && adapter && wxSheet::IsGridCell(coords))
    {
        int cache_row = 0, cache_col = 0;
        if (adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
        {
            CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
            if (cell)
            {
                ev_ExprDisplayMode  mode = getDisplayMode();
                if (InCopyMode())
                {
                    mode = ev_ShowExpr; // override this
                }

                if (mode == ev_ShowValue && cell->FetchCellCacheType() == WX_EXPR_CELL)
                {
                    ExprCacheCellWx * exprCell = (ExprCacheCellWx*)cell;
                    if (exprCell->FetchCellExprFund() == EXPR_ENUM)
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


void BinSheetTable::SetValue( const wxSheetCoords& coords, const wxString &mystr )
{
    BinSheetAdapter * adapter = GetBinSheetAdapter();
    CacheTableWx * cacheTable = GetCacheTablePtr();

    if (!UnisonCanExecGhost())
    {
        IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
        if (frame)frame->UnisonStatusText(wxT("Cannot access object while system is busy."));
        wxLogMessage(wxT("Cannot access object while system is busy."));
        return;
    }

    wxString currentString = GetString(coords);
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if (!UnisonCanAccessSharedMemory() || !tryShmLock)
    {
        return;
    }
    BinWindow *parent = GetBinWindow(); // get its parent (x2)
    if ( parent )
    {
        BinView *view = (BinView *) parent->GetView(); // get view from parent
        if ( view )
        {
            BinDocument *fdoc = (BinDocument *)view->GetDocument();
            if ( fdoc && fdoc->GetCommandProcessor() )
            {
                fdoc->GetCommandProcessor()->Submit( new binEnterCommand( fdoc, coords, mystr ) );
            }
        }
    }
    ResetString();
    UnisonSheet * sheet = (UnisonSheet*)GetView();
    if ( sheet )
        sheet->DoSelectionChanged (sheet->GetGridCursorCell()); // this will update the formula bar
}


// Set value for a block of cells, takes an array of strings
void BinSheetTable::SetValue( const wxSheetBlock& coords, const wxArrayString &mystr )
{
    if ( !UnisonCanExecGhost() )
    {
        IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
        if ( frame )frame->UnisonStatusText(wxT("Cannot access object while system is busy."));
        wxLogMessage(wxT("Cannot access object while system is busy."));   
        return;
    }
    BinWindow *parent = GetBinWindow(); // get its parent (x2)
    if ( parent )
    {
        BinView *view = (BinView *) parent->GetView(); // get view from parent
        if ( view )
        {
            BinDocument *fdoc = (BinDocument *)view->GetDocument();
            if ( fdoc && fdoc->GetCommandProcessor())
            {
                fdoc->GetCommandProcessor()->Submit( new binEnterCommand( fdoc, coords, mystr ) );
            }
        }
    }
    ResetString();
    UnisonSheet * sheet = (UnisonSheet*)GetView();
    if ( sheet )
        sheet->DoSelectionChanged (sheet->GetGridCursorCell()); // this will update the formula bar
}


//
// call this if you know that one particular bin has new data
void BinSheetTable::RefreshBinObj (EVO_Bin *bin_obj)
{
    wxString obj_name = bin_obj->GetName();
    CacheTableWx * cacheTable = GetCacheTablePtr();
    bool readOnlyRow = false;
    if (obj_name.Cmp("NullBin") == 0)
        readOnlyRow = true;

    // add an extra 2 rows: one for the title row and one for the blank row
    for (int obj_idx = 0; obj_idx < m_document->GetBinObjectCount()+2; obj_idx++)
    {
        if (obj_name == m_document->GetBinObjectName(obj_idx))
        {
            int row = obj_idx + 1; // add one for title row
            int ncols = GetNumberCols();
            for (int col = 0; col < ncols; col++ )
            {
                // make and stored the cell representation
                CacheCellWx *cell = makeCacheCell(row, col, readOnlyRow);
                cacheTable->SetCell(cell, row, col);
            }
            UpdateSheetRowsCols(wxSHEET_UpdateAll);
            break;
        }
    }
}

//
// call this if you know that one particular column has new data
void BinSheetTable::RefreshColumn (int col)
{
    int nrows = GetNumberRows(); // already adds one for a title row and one for the blank row
    CacheTableWx * cacheTable = GetCacheTablePtr();
    bool readOnlyRow = false;
    for (int row = 0; row < nrows; row++)
    {
        if (row >= 1)
            readOnlyRow = (m_document->GetBinObjectName(row-1).Cmp("NullBin") == 0) ? true : false;
        // make and stored the cell representation
        CacheCellWx *cell = makeCacheCell(row, col, readOnlyRow);
        cacheTable->SetCell(cell, row, col);
    }
    BinSheet * sheet = (BinSheet*)GetView();
    if (sheet)
        sheet->RefreshCol(col);
}

void BinSheetTable::makeAll()
{
    CacheTableWx * cacheTable = GetCacheTablePtr();
    if ( cacheTable == NULL)
    {
        // because of the need to figure out the width of the columns, we have to
        // wait until we have the sheet to get the text extent.
        return;
    }
    SharedMemory::lock shmLock;
    int nrows = GetNumberRows(); // already adds one for a title row and one for the blank row
    int ncols = GetNumberCols();
    bool readOnlyRow = false;
    for (int row = 0; row < nrows; row++)
    {
	if (row >= 1)
            readOnlyRow = (m_document->GetBinObjectName(row-1).Cmp("NullBin") == 0) ? true : false;

        for (int col = 0; col < ncols; col++ )
        {
            // make and stored the cell representation
            CacheCellWx *cell = makeCacheCell(row, col, readOnlyRow);
            cacheTable->SetCell(cell, row, col);
        }
    }
    UpdateSheetRowsCols(wxSHEET_UpdateAll);
}

wxSheetCellAttr BinSheetTable::GetAttr( const wxSheetCoords& coords, wxSheetAttr_Type kind ) 
{
  wxSheetCellAttr attr;

  // you need this to fill in the missing attrs, unless attr gets more initialized.
  attr.SetDefaultAttr( GetView()->GetDefaultAttr(wxSheetCoords(0,0)) );
  attr.SetOverflow(false);

  CacheTableWx * cacheTable = GetCacheTablePtr();
  BinSheetAdapter * adapter = GetBinSheetAdapter();

  if(cacheTable && adapter && wxSheet::IsGridCell(coords))
  {
    int cache_row = 0, cache_col = 0;
    CacheCellWx * cell = NULL;

    if(adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
	  {
     cell = cacheTable->GetCell(cache_row, cache_col);
    }
    if(cell ) // since we're not locking the tool out any more,
      // I'm not sure we want to call this so often && UnisonCanAccessSharedMemory())
    {
      SheetTechCell *techHandler = cell->GetSheetTechHandler();
      if(techHandler)
      {
        attr = techHandler->FetchCellAttr();
        attr.SetOverflow(false);

        // you need this to fill in the missing attrs, unless attr gets more initialized.
        attr.SetDefaultAttr( GetView()->GetDefaultAttr(wxSheetCoords(0,0)) );
      }
    }
  }
  return(attr);
}

CacheCellWx * BinSheetTable::makeCacheCell(int obj_row, int obj_col, bool readOnlyRow ) 
{
    CacheCellWx *cell = NULL;
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if ( UnisonCanAccessSharedMemory() && tryShmLock)
    {
        int style_flags = 0;

        wxSheetCellBuilder builder(GetConfigAccess());
        builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_META_BUILDER));
        builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_META_CELL));  
        builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(WX_STY_PLAIN)); 

        // Set the default settings for the cell. If we actually find something later,
        // we'll override these w/ appropriate values.
        builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("")));
        builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup("")));

        int color_index = -1;
        bool set_color = false;  // apply color_index to the cell background
        bool read_only = false;  // read only cell
        bool top_bar = false;    // black bar along top of cell
        wxString display_string, cmd_string; // display string and expression string
        switch (obj_row)
        {
        case BIN_ROW_HEADING:
            {
                int style_flags = 0;
                switch (obj_col)
                {
                case BIN_COLUMN_SOFTBIN: display_string = cmd_string = "SW#"; break;
                case BIN_COLUMN_NAME: display_string = cmd_string = "Bin Name"; break;
                case BIN_COLUMN_COUNT: display_string = cmd_string = "Count"; break;
                case BIN_COLUMN_MAX_COUNT: display_string = cmd_string = "Max Count"; break;
                case BIN_COLUMN_HWBIN: display_string = cmd_string = "HW Bin#"; break;
                case BIN_COLUMN_PASSFAIL: display_string = cmd_string = "P/F"; break;
                case BIN_COLUMN_OVERFLOW_ACTION: display_string = cmd_string = "Overflow Action"; break;
                case BIN_COLUMN_COLOR: display_string = cmd_string = "Color"; break;           
                case BIN_COLUMN_COMMENT: display_string = cmd_string = "Comment"; break;
                }
                top_bar = true;
                read_only = true;
                break;
            }
        default:
            {
              if(obj_row-1 < m_document->GetBinObjectCount())
              {
                wxString bin_obj_name = m_document->GetBinObjectName(obj_row-1);
                bool bin_map_is_active = m_document->IsBinMapActive();

                if (!bin_obj_name.empty())
                {
                    EVO_Bin *bin_obj = m_document->GetBinObject(bin_obj_name);
                    EVO_BinMap *bin_map_obj = NULL;
                    color_index = bin_obj->GetXColorMapIndex();
                    if (bin_obj)
                    {
                        switch (obj_col)
                        {
                        case BIN_COLUMN_SOFTBIN:         
                            display_string = cmd_string = 
                                             wxString::Format ("%d", bin_obj->GetSoftBinNumber()); 
                            set_color = true;
                            break;
                        case BIN_COLUMN_NAME:            
                            display_string = cmd_string = 
                                             wxString::Format ("%s", bin_obj->GetName());
                            set_color = true;
                            break;
                        case BIN_COLUMN_COUNT:           
                            display_string = cmd_string = 
                                             wxString::Format ("%d", bin_obj->GetCount());
                            read_only = true;
                            break;
                        case BIN_COLUMN_MAX_COUNT:       
                            display_string = cmd_string = 
                                             wxString::Format ("%d", bin_obj->GetMaxCount());
                            break;
                        case BIN_COLUMN_HWBIN:
                            if ((bin_map_obj = m_document->GetViewBinMap()))
                                display_string = cmd_string = 
                                                 wxString::Format ("%d", bin_map_obj->GetHWBin(*bin_obj));
                            read_only = !bin_map_is_active;
                            style_flags |= read_only ? WX_READ_ONLY : style_flags;
                            break;
                        case BIN_COLUMN_PASSFAIL:        
                            display_string = cmd_string = 
                                             wxString::Format ("%s", (bin_obj->GetBinType() == EVB_PASS) ? "PASS" : "FAIL");
                            break;
                        case BIN_COLUMN_OVERFLOW_ACTION: 
                            display_string = cmd_string = 
                                             wxString::Format ("%s", bin_obj->GetOverFlow() ? "BYPASS" : "STOP");
                            break;
                        case BIN_COLUMN_COLOR:           
                            display_string = cmd_string = 
                                             wxString::Format ("%d", color_index);
                            break;
                        case BIN_COLUMN_COMMENT:         
                            display_string = cmd_string = 
                                             wxString::Format ("%s", (bin_obj->GetComment() != NULL) ? bin_obj->GetComment() : "");
                            break;
                        }
                    }
                }
              }
              else
              {
                // this is the fake row at the bottom
                if (obj_col == BIN_COLUMN_NAME)            
                {
                    display_string = wxEmptyString;
                    set_color = false;
                    read_only = false;
                }
                else {
                  set_color = false;
                  read_only = true;
                  style_flags |= WX_READ_ONLY;
                }
              }
            }
        }
        if (readOnlyRow)
	{
	    set_color = false;
            read_only = true;
            style_flags |= WX_READ_ONLY;
	}
        builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(display_string.c_str())));
        builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(cmd_string.c_str())));
        if (top_bar)
        {
            // PAR - help, why isn't this bar showing?
            style_flags |= WX_MARKER_2;
            builder.SetAttribute(ATTR_MARKER2_DRAW,new IntAData(WX_MK2_BOTBAR));
            builder.SetAttribute(ATTR_MARKER_2_COLOR,new ColorAData(EX_BLACK));
        }
        if (read_only)
        {
            style_flags |= WX_READ_ONLY;
            builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR));  // 22 GREY
        }
        else if (set_color && color_index >= 0 && color_index < BinSheet::GetNumBinColor())
        {
            builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(BinSheet::GetBinColor(color_index)));
        }
        builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(style_flags));
        cell = builder.MakeCacheCell();
    }
    return(cell);
}


BEGIN_EVENT_TABLE ( BinSheet, UnisonSheet )
EVT_MENU_RANGE (IDE_BIN_FIRST, IDE_BIN_LAST, BinSheet::OnCommand )
EVT_MENU_RANGE( CUT_MENU_ID, PASTE_MENU_ID, BinSheet::OnCommand)
EVT_SHEET_CELL_RIGHT_DOWN( wxID_ANY, BinSheet::OnCellRightDown )
END_EVENT_TABLE ()


IMPLEMENT_CLASS( BinSheet, UnisonSheet )
BinSheet::BinSheet( wxWindow *parent, wxWindowID id, const wxPoint& pos,
                    const wxSize& size,signed int style,const wxString& name )
: UnisonSheet( parent,id,pos, size, style, name ), _bin_window((BinWindow*)parent)
{
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    if (frame)
    {
        for (int colorIdx = 0; colorIdx < GetNumBinColor(); colorIdx++)
        {
            wxMemoryDC dc;
            color_bitmap[colorIdx].Create (25, 25,-1);
            dc.SelectObject (color_bitmap[colorIdx]);
            wxString colorName = frame->GetSettings()->LookupColorName(GetBinColor(colorIdx));
            wxString colorString = frame->GetSettings()->GetColorString(colorName);
            dc.SetBackground(wxBrush(colorString, wxSOLID));
            dc.Clear();
            dc.SelectObject (wxNullBitmap);
        }
    }
}

BinSheet::~BinSheet() 
{
}

/// convenience function to get this sheet's BinWindow.
BinWindow * BinSheet::GetBinWindow()
{
    return(_bin_window);
}

void BinSheet::OnCellRightDown( wxSheetEvent& ev )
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

void BinSheet::DoSheetDoubleClickEvent(wxSheetEvent& event)
{

}


void BinSheet::OnCommand ( wxCommandEvent& event) 
{
    BinSheetTable* ltxTable = (BinSheetTable*)GetTable();
    if (ltxTable == NULL )  return;

    EVO_Bin *bin_obj = NULL;
    if ( !UnisonCanAccessSharedMemory() )       return;

    wxString theString = event.GetString();
    switch ( event.GetId() )
    {
    case IDE_BIN_PASS:       
        ltxTable->SetValue (m_context_coords, _T("PASS"));
        break;
    case IDE_BIN_FAIL:       
        ltxTable->SetValue (m_context_coords, _T("FAIL"));
        break;
    case IDE_BIN_BYPASS:       
        ltxTable->SetValue (m_context_coords, _T("BYPASS"));
        break;
    case IDE_BIN_STOP:       
        ltxTable->SetValue (m_context_coords, _T("STOP"));
        break;
    case IDE_BIN_RESET:       
        ltxTable->SetValue (m_context_coords, _T("1"));
        break;
    case IDE_BIN_MAX_COUNT:
        {
            wxString max_count_value = wxString::Format ("%d", MAX_COUNT_MAX_VALUE);
            ltxTable->SetValue (m_context_coords, max_count_value);   
        }
        break;
    case CUT_MENU_ID:
        if (UnisonCanExecGhost())
            CutCells();
        break;
    case COPY_PRIMARY_MENU_ID:
        CopyCells();
        break;
    case PASTE_MENU_ID:
        if (UnisonCanExecGhost())
            PasteCells();
        break;
    case IDE_BIN_INSERT_ROW:
        {
            wxString name = ewGenerateName(EV_BIN);
            ewObjectFactory(name, EV_BIN);
        }
        break;
    case IDE_BIN_DELETE_ROW:                 
      {
        // re-wrote this to allow for multiple deletes 133292 1/17/2011 MEM
        CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
        BinSheetAdapter * adapter = ltxTable->GetBinSheetAdapter();
        if (cacheTable == NULL || adapter == NULL)         return;
        BinView *view = (BinView *)GetBinWindow()->GetView();
        if (view == NULL) return;
        BinDocument *bin_document = (BinDocument *)view->GetDocument();
        if (bin_document == NULL) return;

        ewBaseSymbolArray bsArray;
        wxSheetSelection sel = GetEffectiveSelection(true);
        int row = -1;
        wxSheetSelectionIterator selIter(sel);
        wxSheetCoords cellCoord;
        while (selIter.GetNext(cellCoord) != wxSHEET_SELITER_GET_END)
        {
          if(row < cellCoord.m_row)
          {
            wxString bin_obj_name = bin_document->GetBinObjectName(cellCoord.m_row-1);
            bsArray.Add( bin_document->GetBinObject(bin_obj_name));
            row = cellCoord.m_row;
          }
        }

        EV_CURTP->Notify(EV_TP_NT_STARTBATCH);// 146032 04-15-2013 MEM warn there are a bunch of messages coming
        EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 04-15-2013 So no other messages are sent
        XFlush(DisplayP);            // now flush that message out quickly

        for(int ii = 0; ii < bsArray.GetCount(); ii++)
        {
          bin_obj = (EVO_Bin*)bsArray[ii];

    
          if ( bin_obj != NULL)
           ewSafeDestructor(bin_obj);
        }
         EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 04-15-2013 So other messages will be sent
         EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 04-15-2013
         XFlush(DisplayP);   
      }
        break;
      case IDE_BIN_CLONE_ROW:   
        {
          // was up in the common area, but moved to here since delete had to
          // deal with multiple deletions 133292 1/17/2011 MEM
          CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
          BinSheetAdapter * adapter = ltxTable->GetBinSheetAdapter();
          if (cacheTable == NULL || adapter == NULL)         return;

          int cache_row = 0, cache_col = 0;
          if (adapter->SSCoordsToCacheCoords(m_context_coords.GetRow(), m_context_coords.GetCol(), cache_row, cache_col))
          {
              BinView *view = (BinView *)GetBinWindow()->GetView();
              if (view == NULL) return;
              BinDocument *bin_document = (BinDocument *)view->GetDocument();
              if (bin_document == NULL) return;
              wxString bin_obj_name = bin_document->GetBinObjectName(cache_row-1);
              bin_obj = bin_document->GetBinObject(bin_obj_name);
          }

          if (bin_obj != NULL)
          {
              wxString name = ewGenerateName(EV_BIN);
              cloneFactory(name, (BaseSymbol*)bin_obj);   
          }
        }
        break;
    case IDE_BIN_COLOR0:
        ltxTable->SetValue (wxSheetCoords(m_context_coords.GetRow(), BIN_COLUMN_COLOR), _T("0"));
        break;
    case IDE_BIN_COLOR1:
        ltxTable->SetValue (wxSheetCoords(m_context_coords.GetRow(), BIN_COLUMN_COLOR), _T("1"));
        break;
    case IDE_BIN_COLOR2:
        ltxTable->SetValue (wxSheetCoords(m_context_coords.GetRow(), BIN_COLUMN_COLOR), _T("2"));
        break;
    case IDE_BIN_COLOR3:
        ltxTable->SetValue (wxSheetCoords(m_context_coords.GetRow(), BIN_COLUMN_COLOR), _T("3"));
        break;
    case IDE_BIN_COLOR4:
        ltxTable->SetValue (wxSheetCoords(m_context_coords.GetRow(), BIN_COLUMN_COLOR), _T("4"));
        break;
    case IDE_BIN_COLOR5:
        ltxTable->SetValue (wxSheetCoords(m_context_coords.GetRow(), BIN_COLUMN_COLOR), _T("5"));
        break;
    case IDE_BIN_COLOR6:
        ltxTable->SetValue (wxSheetCoords(m_context_coords.GetRow(), BIN_COLUMN_COLOR), _T("6"));
        break;
    case IDE_BIN_COLOR7:
        ltxTable->SetValue (wxSheetCoords(m_context_coords.GetRow(), BIN_COLUMN_COLOR), _T("7"));
        break;
    case IDE_BIN_COLOR8:
        ltxTable->SetValue (wxSheetCoords(m_context_coords.GetRow(), BIN_COLUMN_COLOR), _T("8"));
        break;
    case IDE_BIN_COLOR9:
        ltxTable->SetValue (wxSheetCoords(m_context_coords.GetRow(), BIN_COLUMN_COLOR), _T("9"));
        break;
    }
}


void BinSheet::ShowContextMenu(wxWindow* eventWindow, const wxPoint& pos, const wxSheetCoords& coords)
{
    BinSheetTable* ltxTable = (BinSheetTable*)GetTable();
    if (ltxTable == NULL || eventWindow == NULL)
    {
        return;
    }

    CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
    BinSheetAdapter * adapter = ltxTable->GetBinSheetAdapter();
    if (cacheTable == NULL || adapter == NULL)
    {
        return;
    }

    int cache_row = 0, cache_col = 0;
    if (!adapter->SSCoordsToCacheCoords(coords.GetRow(), coords.GetCol(), cache_row, cache_col))
    {
        return;
    }
    CacheCellWx * cell = cacheTable->GetCell(cache_row, cache_col);
    if (cell == NULL)
    {
        return;
    }

    // set up the sheet context prior to causing the menu event
    m_context_point = pos; // point where the context menu was popped.
    m_context_coords = coords; // coords where the context menu was popped.
    bool isSelecting = AdjustRightMouseSelection(m_context_coords);
    wxMenu *colors = new wxMenu (_T("Colors"));
    wxMenu menu;
    wxMenuItem* item = NULL;
    for (int colorIdx = 0; colorIdx < GetNumBinColor(); colorIdx++)
    {
        wxMenuItem *item = new wxMenuItem(colors, (IDE_BIN_COLOR0 + colorIdx), wxString::Format("Bin Color %d", colorIdx+1));
        item->SetBitmap(color_bitmap[colorIdx]);
        colors->Append (item);
    }
    wxMenuItem *colorMenu = new wxMenuItem(&menu, IDE_BIN_COLORMENU, _T("Bin &Colors"), _T(""), wxITEM_NORMAL, colors);

    switch (cache_col)
    {
    case BIN_COLUMN_MAX_COUNT: // do nothing
        menu.SetTitle (_T("Max Count")); 
        item = menu.Append( IDE_BIN_RESET, _T("&Reset"));
        item = menu.Append( IDE_BIN_MAX_COUNT, _T("&Maximum"));
        item = menu.AppendSeparator();
        break;
    case BIN_COLUMN_PASSFAIL:
        menu.SetTitle (_T("Pass/Fail")); 
        item = menu.Append( IDE_BIN_PASS, _T("&PASS"));
        item = menu.Append( IDE_BIN_FAIL, _T("&FAIL"));
        item = menu.AppendSeparator();
        break;
    case BIN_COLUMN_OVERFLOW_ACTION:
        menu.SetTitle (_T("Overflow Action")); 
        item = menu.Append( IDE_BIN_BYPASS, _T("&BYPASS"));
        item = menu.Append( IDE_BIN_STOP, _T("&STOP"));
        item = menu.AppendSeparator();
        break;
    default:
        menu.SetTitle (_T("Operations")); 
        break;
    }
    item = menu.Append( CUT_MENU_ID, _T("Cu&t"));
    if (cache_col == BIN_COLUMN_NAME)
        menu.Enable(item->GetId(), false);
    item = menu.Append( COPY_PRIMARY_MENU_ID, _T("&Copy"));
    item = menu.Append( PASTE_MENU_ID, _T("&Paste"));
    item = menu.AppendSeparator();
    item = menu.Append( IDE_BIN_INSERT_ROW, _T("&Insert Row"));
    item = menu.Append( IDE_BIN_DELETE_ROW, _T("&Delete Row"));
    item = menu.Append( IDE_BIN_CLONE_ROW, _T("Cl&one Row"));
    item = menu.AppendSeparator();
    item = menu.Append( colorMenu );
    eventWindow->PopupMenu(&menu, pos.x, pos.y);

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



//   BinDocument *m_doc;        // document it resides in 
//   int m_col;                  // abs column in sheet
//   int m_row;                  // abs row in sheet 
//   wxString m_newname;         // name of entered object
//   wxString m_oldname;         // save old object name

binEnterCommand::binEnterCommand(BinDocument *ddoc, const wxSheetBlock& selection, const wxArrayString& objname ) 
: ewCommand( true, "Add Object" ),
m_multicellEnter(true),
m_doc(ddoc),
m_coords(),
m_selection(selection),
m_newname_array(objname),
m_oldname_array(),
m_newname(objname[0]),
m_oldname()
{
}

binEnterCommand::binEnterCommand(BinDocument *ddoc, const wxSheetCoords& coords, const wxString& objname ) 
: ewCommand( true, "Add Object" ),
m_multicellEnter(false),
m_doc(ddoc),
m_coords(coords),
m_selection(coords, 1, 1),
m_newname_array(1, &objname),
m_oldname_array(),
m_newname(objname),
m_oldname()
{
}

binEnterCommand::~binEnterCommand()
{
}


bool binEnterCommand::Do()
{
    bool success = true;
    int newvalue = TR_NO_INT;

    if ( !m_doc ) return false;

    BinSheetTable * table = m_doc->GetTableData();
    if ( !table ) return false;

    BinSheetAdapter * adapter = table->GetBinSheetAdapter();
    CacheTableWx * cacheTable = table->GetCacheTablePtr();
    if ( !cacheTable || !UnisonCanExecGhost() )
        return false;
    // wxLogMessage( wxT("binEnterCommand::Do() %d:%d:%d:%s "), 
    // m_block, m_row, m_col, m_newname.c_str() ); 
    // is the semaphore avaliable?
    {
        SharedMemory::lock shmLock;
        bool reset_cursor_cell = false;
        int newname_array_size = m_newname_array.size();
        m_oldname_array.Alloc(newname_array_size);
        m_oldname_array.Add(_T(""), newname_array_size); // need to do this so we can use operator[] to assign them
        for (int row = m_selection.GetTop(); row <= m_selection.GetBottom(); row++)
        {
            for (int column = m_selection.GetLeft(); column <= m_selection.GetRight(); column++)
            {
                if (!wxSheet::IsGridCell( wxSheetCoords ( row, column ) ) )
                    return false;

                // 133292 1/17/2011 MEM so we can create just be typing a name
                if(row > m_doc->GetBinObjectCount()+2)
                {
                  return false;
                }

                int index = ((row - m_selection.GetTop()) * m_selection.GetWidth()) + (column - m_selection.GetLeft());
                if (index >= newname_array_size)
                    continue; // error
                wxString newname = (m_multicellEnter) ? m_newname_array[index] : m_newname;
                bool clear = newname.empty();
                int cache_row = 0, cache_col = 0;
                if ( adapter && cacheTable 
                     && adapter->SSCoordsToCacheCoords(row, column, cache_row, cache_col))
                {
                    // 133292 1/17/2011 MEM so we can create just be typing a name
                    if (cache_row != BIN_ROW_HEADING)
                    {
                        CacheCellWx * cell = cacheTable->GetCell( cache_row, cache_col );
                        if (cell)
                        {
                            if (m_multicellEnter)
                                m_oldname_array[index] = cell->FetchCellCmdStr();
                            else
                                m_oldname = cell->FetchCellCmdStr();
                        }
                        if(!newname.IsEmpty() &&
                           column == BIN_COLUMN_NAME && 
                           row == m_doc->GetBinObjectCount()+1) // only add one as we're converting from count
                                                                // to index
                        { 
                          // then we're creating a bin
                          ewObjectFactory(newname, EV_BIN);
                          reset_cursor_cell = true;
                        }
                        else 
                        {
                          wxString bin_obj_name = m_doc->GetBinObjectName(cache_row-1);
                          if (bin_obj_name.empty())
                              return false;
  
                          EVO_Bin *bin_obj = m_doc->GetBinObject(bin_obj_name);
                          if (bin_obj == NULL)
                              return false;
                          EVO_BinMap *bin_map_obj = NULL;
  
                          char buffer[128];
                          bool intValueFound = (clear) ? false : (sscanf (newname.c_str(), "%d", &newvalue) == 1);
                          switch (cache_col)
                          {
                          case BIN_COLUMN_SOFTBIN: 
                              bin_obj->PutSoftBinNumber((!intValueFound) ? -1 : newvalue);
                              break;
                          case BIN_COLUMN_NAME: 
                              if (!clear)
                                  bin_obj->Rename (newname.c_str());
                              break;
                          case BIN_COLUMN_MAX_COUNT: 
                              bin_obj->PutMaxCount((!intValueFound) ? MAX_COUNT_MAX_VALUE : newvalue); 
                              break;
                          case BIN_COLUMN_HWBIN: 
                              bin_map_obj = m_doc->GetViewBinMap();
                              // This check is here for no other reason than that it matches
                              // legacy behavior.
                              if (bin_map_obj != (EVO_BinMap *)EV_CURTP->GetActiveBinMap())
                              {
                                  wxWindow *window = m_doc->GetFirstView()->GetWindow();
                                  LTXMessageDialog(wxT("Make this bin map the active bin map to edit values."), wxT("Error"),wxICON_INFORMATION  , window);
                              }
                              else if (bin_map_obj)
                                  bin_map_obj->AddHWBin (*bin_obj, (!intValueFound) ? -1 : newvalue);
                              break;
                          case BIN_COLUMN_PASSFAIL: 
                            {
                              bin_obj->SetBinType((clear || newname == "PASS" || newname == "1") ? EVB_PASS : EVB_FAIL);
                              break;
                            }
                          case BIN_COLUMN_OVERFLOW_ACTION: bin_obj->SetOverFlow (clear || newname == "BYPASS"); break;
                          case BIN_COLUMN_COLOR: 
                              if (newvalue >= 0 && newvalue < BinSheet::GetNumBinColor())
                              {
                                  m_oldname = wxString::Format("%d", bin_obj->GetXColorMapIndex());
                                  bin_obj->PutXColorMapIndex ((!intValueFound) ? -1 : newvalue);
                              }
                              break;
                          case BIN_COLUMN_COMMENT: bin_obj->PutComment(newname); break;
                          }
                        }
                        m_doc->UpdateAllViews(NULL, reset_cursor_cell? (wxObject*)exVIEW_REASON_BIN_STRUCT : (wxObject*)exVIEW_REASON_BIN_DATA);
                    }
                }
            }

            return(success);
        }
    }
    return(false);
}

bool binEnterCommand::Undo() 
{
    //wxLogMessage( wxT("binEnterCommand::Undo() like mike carney...  ") );
    return(false);
}

IMPLEMENT_ABSTRACT_CLASS (BinPrintout, UnisonPrintout)
///////////////////////////////////////////////////////////////////
// PRINTING
// /////////////////////////////////////////////////////////////////
wxPrintout *BinView::OnCreatePrintout()
{
    BinWindow *window = (BinWindow *)this->GetEditor();
    wxString binName = "Bin List";
    BinPrintout *rval = new BinPrintout(window, binName, binName, binName);

//    wxLogMessage (wxT("BinView::OnCreatePrintout"));
    return(rval);
}

BinPrintout::BinPrintout(BinWindow* panelCtrl,const wxString& title, wxString header_arg, wxString footer_arg):
UnisonPrintout(panelCtrl->GetView()->GetDocumentManager(), title, header_arg, footer_arg), m_panel(panelCtrl)
{
    m_minPage = 1;
    m_binmapHeight = 30;
    //
    // get font for header/footer
    int fontSize = 11;
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    if (frame)
        fontSize = frame->GetSettings()->GetLong("/TextEditor/FontSize");

    wxFont headerFont = wxFont(fontSize, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_LIGHT);
    SetFont (headerFont);
}

bool BinPrintout::OnPrintPage(int page)
{
    return DrawPage(GetDC(),page);
}

bool BinPrintout::HasPage(int page)
{
    return(page >= m_minPage && page <= m_maxPage);
}

void BinPrintout::GetPageInfo(int *minPage,int *maxPage,int *selPageFrom,int *selPageTo)
{
    *minPage=m_minPage;
    *maxPage = m_maxPage;
    *selPageFrom=m_minPage;
    *selPageTo=m_maxPage;
}

//
// printout a single page
bool BinPrintout::DrawPage(wxDC *dc,int page)
{
    CalculatePagination();
    PrintHeaderFooter(page); // header, footer and page number
    //
    // Draw current BinMap name
    BinView *bin_view = NULL;
    BinDocument *bin_doc = NULL;
    wxString bin_map_line;
    if (m_panel)
        bin_view = (BinView *)m_panel->GetView();
    if (bin_view)
        bin_doc = (BinDocument *) bin_view->GetDocument();
    if (bin_doc)
    {
        wxString bin_map_name = bin_doc->GetViewBinMapName();
        bin_map_line = wxString::Format ("Bin Map: %s", bin_map_name.c_str());
    }
    wxFont origFont = dc->GetFont();
    dc->SetFont(GetFont());
    dc->DrawText (bin_map_line, m_drawRect.GetLeft(), m_drawRect.GetTop());
    dc->SetFont(origFont);
    //
    // draw sheet
    wxRect sheetDrawRect(m_drawRect.GetLeft(), m_drawRect.GetTop() + m_binmapHeight, m_drawRect.GetWidth(), m_drawRect.GetHeight()-m_binmapHeight);
    BinSheet *sheet = m_panel->GetSheet();
    if (sheet)
        sheet->PrintSheetPage(dc, sheetDrawRect, page-m_minPage );
    return true;
}

//
// Determine how many pages are in our printout.
void BinPrintout::CalculatePagination()
{
    // get the drawable area of the screen after headers and footers
    m_drawRect = GetDrawRect();
    // remove the space taken by the binmap line
    wxRect sheetDrawRect (m_drawRect.GetLeft(), m_drawRect.GetTop() + m_binmapHeight, m_drawRect.GetWidth(), m_drawRect.GetHeight()-m_binmapHeight);
    // pass remaining area to the sheet and see how many pages worth it has
    BinSheet *sheet = m_panel->GetSheet();
    if (sheet)
        m_maxPage = sheet->GetNumPages(sheetDrawRect);
}

void BinPrintout::OnPreparePrinting()
{
    CalculatePagination();
}

