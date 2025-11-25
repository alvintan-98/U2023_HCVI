/////////////////////////////////////////////////////////////////////////////
// Name:        WaferDesciptor.h
// Purpose:     Wafer descriptor editor
// Author:      Peter Reiter
// Licence:	LTX Proprietary Licence
/////////////////////////////////////////////////////////////////////////////

#ifndef WAFERDESCRIPTOREDITOR_H
#include "WaferDescriptorEditor.h"
#endif

#ifndef IDEFRAME_H
  #include "IdeFrame.h"
#endif
#ifndef SUPPORT_DLOGS_H
  #include <SupportDlogs.h>
#endif


#include <wx/sheet/sheetspt.h>
#include <wx/sheet/sheetatr.h>
#include <wx/toolbar.h>
#include <EVSODescription.hxx>
#include <UTL_BaseMid.h>
#ifndef DEVICE_HXX
#endif

#ifndef SUPPORT_DLOGS_H
#endif

#include <wx/clipbrd.h>
#include <wx/dataobj.h>

#include <FindHelper.h>//AA.

extern ev_ExprDisplayMode getDisplayMode() ;

static const char *orientation_strings[] =
{
    "Unknown",
    "270 degrees",
    "0 degrees",
    "90 degrees",
    "180 degrees"
};

static const char *direction_strings[] =
{
    "Unknown",
    "Left",
    "Right",
    "Up",
    "Down"
};

/// @warn REQUIRED to establish the focus control
BEGIN_EVENT_TABLE ( WaferDescriptorWindow, wxPanel )
EVT_SET_FOCUS(              WaferDescriptorWindow::OnFocusWindow)  // who has the focus?
EVT_SIZE(           WaferDescriptorWindow::OnSize )
END_EVENT_TABLE ()


WaferDescriptorWindow::WaferDescriptorWindow(ewView *vv, wxWindow *parentTab, const wxPoint& pos, 
                                             const wxSize& size, signed int )
: UnisonPanel (vv, parentTab, wxID_ANY, pos, size, wxTAB_TRAVERSAL | wxNO_BORDER, wxString(wxT("WaferDescriptorEditor"))),
m_sheet(NULL),m_oldSize(-1, -1),m_imageList(NULL)
{
    WaferDescriptorDocument *tdoc = (WaferDescriptorDocument *) m_view->GetDocument();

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
    //////////////            WaferDescriptor                    ////////////
    //////////////////////////////////////////////////////////////////

    m_sheet = new WaferDescriptorSheet( this, wxID_ANY, wxDefaultPosition, wxDefaultSize);
    // Set the height of a row or width of a col, -1 notation for labels
    //  use height/width = -1 to autosize from the row/col labels
    //  if ignore_min_size then set the value as is
    m_sheet->SetRowHeight( -1, 0);
    m_sheet->SetColWidth( -1, 0 );
    m_sheet->SetFormulaBar(m_command_text);
    m_sheet->SetView(m_view);

    if (tdoc)
    {
        WaferDescriptorSheetTable *i_table = tdoc->GetTableData();
        m_sheet->SetTable(i_table, false ); // TRUE
    }

    // this is needed to establish focus in this editor, otherwise
    // the focus would be on the wxPanel, which is almost entirely
    // covered with controls....
    m_sheet->Connect(wxID_ANY, wxEVT_SET_FOCUS,
                     wxFocusEventHandler(WaferDescriptorWindow::OnFocusWindow),(wxObject*) NULL,this);

    m_sheet->Connect(m_sheet->GetId(), wxEVT_UPDATE_UI, 
                     wxUpdateUIEventHandler (WaferDescriptorWindow::OnUpdateUI), NULL, this );

    mainSizer->Add(m_sheet, 1, wxEXPAND );

    //////////////////////////////////////////////////////////////////
    //////////////////        Finish It        //////////////////////
    //////////////////////////////////////////////////////////////////
    SetSizerAndFit(mainSizer);
    m_command_text->SetActiveId(m_sheet->GetId());

}

WaferDescriptorWindow::~WaferDescriptorWindow()
{
    if (m_imageList)
    {
        delete m_imageList;
        m_imageList = NULL;
    }
}

void WaferDescriptorWindow::OnUpdateUI( wxUpdateUIEvent& event)
{
}


void WaferDescriptorWindow::DoRefresh(int flushWhat)  // get the sheet to redraw
{
    wxLogMessage( wxT("WaferDescriptorWindow::DoRefresh() blockSheet = 0x%tX"), (uintptr_t)m_sheet);
    ewView *viewx = GetView();
    if (viewx)  // make it wake up and smell the context change?
    {
        WaferDescriptorDocument *tdoc = (WaferDescriptorDocument *)viewx->GetDocument();
        if (tdoc && m_sheet && UnisonCanAccessSharedMemory())
        {
            WaferDescriptorSheetTable *block_table = tdoc->GetTableData();
            block_table->Rebuild(true);

//             wxLogMessage( wxT("WaferDescriptorWindow::DoRefresh() block_table = 0x%X"), (int)block_table );
        }
    }
}

void WaferDescriptorWindow::OnSize(wxSizeEvent &event)
{
    event.Skip();
}


void WaferDescriptorWindow::OnFocusWindow( wxFocusEvent &event ) 
{
    // tell the docmanager that this is the focused view
    ewView *viewx = GetView();
    if (viewx)
    {
        ewDocManager *edm = viewx->GetDocumentManager();
        if (edm)
        {
            edm->ActivateView( viewx, true ); 
        }
    }
    event.Skip();
}




/**
*                            F u n c   C a l l    V i e w
*/

IMPLEMENT_DYNAMIC_CLASS(WaferDescriptorView, ewView)
BEGIN_EVENT_TABLE( WaferDescriptorView, ewView)
EVT_MENU(COMMENTS_MENU_ID, WaferDescriptorView::OnCommand)
EVT_MENU( TEST_EXECUTE_ID, WaferDescriptorView::OnCommand)

END_EVENT_TABLE ()

WaferDescriptorView::WaferDescriptorView(): ewView(),
m_parent(NULL),
m_panel(NULL)
{
    Connect( wxID_ANY, wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler(WaferDescriptorView::OnCommand ) );

    Connect( wxID_ANY, wxEVT_COMMAND_FIND, wxFindDialogEventHandler( WaferDescriptorView::OnFind));//AA.
    Connect( wxID_ANY, wxEVT_COMMAND_FIND_NEXT, wxFindDialogEventHandler( WaferDescriptorView::OnFind));//AA.
    Connect( wxID_ANY, wxEVT_COMMAND_FIND_REPLACE, wxFindDialogEventHandler( WaferDescriptorView::OnFind));//AA.
    Connect( wxID_ANY, wxEVT_COMMAND_FIND_REPLACE_FIND, wxFindDialogEventHandler( WaferDescriptorView::OnFind));//AA.
    Connect( wxID_ANY, wxEVT_COMMAND_FIND_REPLACE_ALL, wxFindDialogEventHandler( WaferDescriptorView::OnFind));//AA.

}


WaferDescriptorView::~WaferDescriptorView() 
{
}


void WaferDescriptorView::OnChangeFilename()
{
    WaferDescriptorDocument * doc = (WaferDescriptorDocument*)GetDocument();
    if (doc)
    {
        ChangeAuiTitle ( doc->GetFilename() );
    }
}


BaseSymbol * WaferDescriptorView::GetBaseSymbol()
{
    WaferDescriptorDocument * doc = (WaferDescriptorDocument*)GetDocument();
    return(doc != NULL)? doc->GetObject(): NULL;
}  


/** OnCreate()  ewDocManager or ewDocument creates a ewView via an
    ewDocTemplate. Just after the ewDocTemplate creates the ewView, 
    it calls ewView::OnCreate. In its OnCreate member function, the
    ewView can create a ewDocChildFrame or a derived class. This 
    ewDocChildFrame provides user interface elements to view and/or 
    edit the contents of the ewDocument. By default, simply returns 
    true. If the function returns false, the view will be deleted. 
*/
bool WaferDescriptorView::OnCreate( ewDocument *doc, signed int ) // flags)
{
    bool addpageselect = false;
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    if (frame && frame->GetSettings())
        addpageselect = frame->GetSettings()->GetBool("/Aui/AddPageSelect");

    wxAuiNotebook *editorfarm = (wxAuiNotebook *)wxWindow::FindWindowById(IDE_EDITORFARM);
    if (editorfarm && doc )
    {
        m_panel = new WaferDescriptorWindow(this, editorfarm, wxDefaultPosition, wxDefaultSize, 0 ); // m_parent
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



exIdHandles WaferDescriptorView::GetMenuHandles()
{
    exIdHandles viewMenuHandles;
    bool amCurrentView = GetDocument() == GetDocumentManager()->GetCurrentDocument(); 
    bool canExecGhost = UnisonCanExecGhost();
    bool compileInProcess = UnisonCompileInProcess();

    if (amCurrentView)
    {
        viewMenuHandles.Add(CLOSE_MENU_ID);

        viewMenuHandles.Add(wxID_PRINT_SETUP);
        viewMenuHandles.Add(wxID_PREVIEW);
        viewMenuHandles.Add(wxID_PRINT);
        viewMenuHandles.Add(COPY_PRIMARY_MENU_ID);
        viewMenuHandles.Add(REPLACE_MENU_ID);//AA.   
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

exIdHandles WaferDescriptorView::GetToolbarHandles()
{
    exIdHandles viewMenuHandles;
    bool amCurrentView = GetDocument() == GetDocumentManager()->GetCurrentDocument(); 
    bool canExecGhost = UnisonCanExecGhost();
    bool compileInProcess = UnisonCompileInProcess();

    if (amCurrentView)
    {
        viewMenuHandles.Add(wxID_PRINT);
        viewMenuHandles.Add(COPY_PRIMARY_MENU_ID);
        viewMenuHandles.Add(REPLACE_MENU_ID);//AA.   
        if (canExecGhost && !compileInProcess)
        {
            viewMenuHandles.Add(TEST_EXECUTE_ID);
            viewMenuHandles.Add(CUT_MENU_ID);
            if (wxTheClipboard->IsSupported( wxDF_TEXT ))viewMenuHandles.Add(PASTE_MENU_ID);
        }
    }
    if (GetDocumentManager()->GetEwdvDebug() & EWDV_DEBUG_07)
    {
        wxLogMessage(wxT("WaferDescriptorView::GetToolbarHandles %s %s"),
                     amCurrentView? "am current view" : "",
                     canExecGhost ? "can access ghost" : "");
    }

    // TODO: Add edit menu when we support the cut/copy/paste/undo etc.
    return(viewMenuHandles);
}

/// callable to update the menus based upon the current state of the test editor
void WaferDescriptorView::UpdateMenus()
{
    IdeFrame *mainFrame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
    bool amCurrentView = GetDocument() == GetDocumentManager()->GetCurrentDocument(); 
    bool canExecGhost = UnisonCanExecGhost();
    bool compileInProcess = UnisonCompileInProcess();
    bool canAccessSharedMemory = UnisonCanAccessSharedMemory();

    if (GetDocumentManager()->GetEwdvDebug() & EWDV_DEBUG_07)
    {
        wxLogMessage(wxT("WaferDescriptorView::UpdateMenus %s %s"),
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
                viewMenuHandles.Add(CLOSE_MENU_ID);

                viewMenuHandles.Add(wxID_PRINT_SETUP);
                viewMenuHandles.Add(wxID_PREVIEW);
                viewMenuHandles.Add(wxID_PRINT);
                viewMenuHandles.Add(COPY_PRIMARY_MENU_ID);
                menu_bar_manager->enable_on(viewMenuHandles);

                // now the variable stuff
                viewMenuHandles.Empty();
                viewMenuHandles.Add(CUT_MENU_ID);
                viewMenuHandles.Add(PASTE_MENU_ID);
                viewMenuHandles.Add(COMMENTS_MENU_ID);

                if (canAccessSharedMemory)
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

void WaferDescriptorView::UpdateToolbars()
{
    IdeFrame *mainFrame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
    bool amCurrentView = GetDocument() == GetDocumentManager()->GetCurrentDocument(); 
    bool canExecGhost = UnisonCanExecGhost();
    bool compileInProcess = UnisonCompileInProcess();
    bool canAccessSharedMemory = UnisonCanAccessSharedMemory();

    if (GetDocumentManager()->GetEwdvDebug() & EWDV_DEBUG_07)
    {
        wxLogMessage(wxT("WaferDescriptorView::UpdateToolbars %s %s"),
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

                if (canExecGhost)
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
void WaferDescriptorView::OnUpdate(ewView *, wxObject *hint)
{
    // wxLogMessage( wxT("WaferDescriptorWindow::OnUpdate() m_panel = 0x%X"), (int)m_panel );
    // fprintf(stderr, "Enter WaferDescriptorView::OnUpdate hint = %d\n", (int)hint);

    if (GetEditor() )
    {
        std::intptr_t theHint = reinterpret_cast<std::intptr_t>(hint);
        if (theHint == exVIEW_REASON_BRK_ANY 
            || theHint == exVIEW_REASON_BRK_ADD 
            || theHint == exVIEW_REASON_BRK_DEL 
            || theHint == exVIEW_REASON_BRK_STATE
            || theHint == exVIEW_REASON_DEBUGGER_ANY)
        {
            return;
        }

        WaferDescriptorWindow* twin = (WaferDescriptorWindow*)GetEditor();
        WaferDescriptorDocument * doc = (WaferDescriptorDocument*)GetDocument();

        UpdateMenus();
        UpdateToolbars();

        IdeFrame *frame = ( IdeFrame *)wxWindow::FindWindowById (IDE_IDEFRAME );
        if ( !UnisonCanAccessSharedMemory())
        {
            return;
        }

        if (theHint == exVIEW_REASON_GLOBAL_REFRESH)
        {
            doc->GlobalRefresh();
            return;
        }

        twin->DoRefresh(true);
    }
}

///< for aui gui changes 
void WaferDescriptorView::ChangeAuiTitle( const wxString &str )  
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

void WaferDescriptorView::ChangeAuiBitmap( ewViewIcons whichicon ) ///< for aui gui changes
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
            case EwIconObject : m_bitmap = wxBitmap( mini2xpm(MINI_WAFER) ); // tab_object_xpm ); break;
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
bool WaferDescriptorView::OnClose(bool deleteWindow )
{
    if (!GetDocument()->Close())
        return(false);

    Activate(false);

    WaferDescriptorDocument * doc = (WaferDescriptorDocument*)GetDocument();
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

void WaferDescriptorView::OnFind(wxFindDialogEvent& event)	// find event handlers 3-15-07 VG
{
  event.Skip();
  WaferDescriptorWindow *waferWindow = (WaferDescriptorWindow *)GetWindow();  
  if(waferWindow == NULL)
  {
    return;
  }
  WaferDescriptorSheet * sheet = (WaferDescriptorSheet*)waferWindow->GetSheet();
  if(sheet == NULL)
   {
     return;
   }

  sheet->OnFind(event);
}


// edit event handlers
void WaferDescriptorView::OnCommand (wxCommandEvent &event )
{
    if ( !UnisonCanAccessSharedMemory() )
    {
        return;
    }

    bool amCurrentView = GetDocument() == GetDocumentManager()->GetCurrentDocument(); 
    wxWindow *eventobject = (wxWindow*)event.GetEventObject();
    if (m_panel)
    {
        if (amCurrentView && event.GetId() == COMMENTS_MENU_ID)
        {
            // this is either coming in from the WaferDescriptorView 
            WaferDescriptorDocument * doc = (WaferDescriptorDocument*)GetDocument();
            ewObjectCommentDialog(GetEditor(), doc->GetObject());

            // instruct event processing that we have dealt with this event 
            // and to go away and never darken our doors again.
            event.Skip(false);
        }
        else
        {
            event.Skip(); // let the docmanager handle this event
        }
    }
}

wxString WaferDescriptorView::GetSelection()//AA.
{
  wxString value= "";

  WaferDescriptorWindow *waferWindow = (WaferDescriptorWindow *)GetWindow();
  if(waferWindow == NULL)  
    return "";
  
  WaferDescriptorSheet* sheet = (WaferDescriptorSheet*)waferWindow->GetSheet();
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
IMPLEMENT_DYNAMIC_CLASS(WaferDescriptorDocument, ewDocument)


WaferDescriptorDocument::WaferDescriptorDocument()
:ewDocument (),
m_table(NULL),
m_wafer_descriptor_obj(NULL),
m_wafer_descriptor_obj_name()
{
    IdeConfigAccess * access = NULL;
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    if (frame)
        access = frame->GetConfigAccess();

    m_table = new WaferDescriptorSheetTable(access);
}

WaferDescriptorDocument::~WaferDescriptorDocument()
{
    m_table = NULL;
    m_wafer_descriptor_obj = NULL;
}

void WaferDescriptorDocument::RegisterObjects()
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if (UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
    {
        if (m_wafer_descriptor_obj && WindowID != 0 && !m_wafer_descriptor_obj->AmIRegistered())
            m_wafer_descriptor_obj->Register(WindowID);
    }
}

void WaferDescriptorDocument::UnregisterObjects()
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if (UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
    {
        if (m_wafer_descriptor_obj && WindowID != 0 && m_wafer_descriptor_obj->AmIRegistered())
            m_wafer_descriptor_obj->UnRegister(WindowID);
    }
}

bool WaferDescriptorDocument::OnClientMessage(void * client_obj_ptr, int16 message1, int16 message2,
                                              int16 message3, int16 message4, int16 message5)
{

    bool wasHandled = false;
    BaseSymbol * objPtr = (BaseSymbol *)client_obj_ptr;

    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};

    switch (message1)
    {
    case EV_WAFER_DESCRIPTOR:

        // there will be no change to this document if it is at a break point.
        if (UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
        {
            if (GetObject() == objPtr)
            {
                wxString title = objPtr->GetName();
                SetFilename(title, true);
            }
        }
        break;
    case EV_DISPLAY_SITE_CHANGE : // multisite work
        if (UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
        {
            UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_WAFER_DESCRIPTOR_DATA);
        }
        wasHandled = true;
        break;

    case EV_INTERTOOL:        
        break;

    case EV_TEST_PROG:
        switch ( message2)
        {
        case EV_TP_NT_SHOW_STATE:
        case EV_TP_NT_BREAK:
        case EV_START_OF_TEST:
        case EV_END_OF_TEST:
            UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_WAFER_DESCRIPTOR_DATA);
            wasHandled = true;
            break;
        }
        break;

    }
    return(wasHandled);
}

WaferDescriptorSheetTable *WaferDescriptorDocument::GetTableData() 
{
    return(m_table);
}


EVO_WaferDescriptor *WaferDescriptorDocument::GetObject() 
{
    return(m_wafer_descriptor_obj);
}

// load,new,close? will call this to change the 
// test object context.
int WaferDescriptorDocument::SetObject( EVO_WaferDescriptor *wd )
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if (UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
    {
        UnregisterObjects();
        m_wafer_descriptor_obj_name = wxEmptyString;
        m_wafer_descriptor_obj = wd;
        if (m_wafer_descriptor_obj != NULL)
            m_wafer_descriptor_obj_name = m_wafer_descriptor_obj->GetName();
        m_table->SetObject( wd );
        RegisterObjects();
    }
    return(0);
}


// Since text windows have their own method for saving to/loading from files,
// we override OnSave/OpenDocument instead of Save/LoadObject
void WaferDescriptorDocument::GlobalRefresh()
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if (UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
    {
        // we need to recover from the global refresh
        EVO_WaferDescriptor * wafer_descriptor_obj = (EVO_WaferDescriptor*)TR_FindSymbol(m_wafer_descriptor_obj_name);
        SetObject( wafer_descriptor_obj );
    }
}


/** Constructs an input file stream for the given filename (which must 
    not be empty), and calls LoadObject. If LoadObject returns true, the
    document is set to unmodified; otherwise, an error message box is 
    displayed. The document's views are notified that the filename has 
    changed, to give windows an opportunity to update their titles. All 
    of the document's views are then updated.
 */
bool WaferDescriptorDocument::OnOpenDocument(const wxString& filename)
{

    EVO_WaferDescriptor *wafer_descriptor_obj = NULL;
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if (UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
    {
        wafer_descriptor_obj = (EVO_WaferDescriptor*) TR_FindSymbol ( filename.c_str() );
        m_wafer_descriptor_obj_name = filename;
    }
    if ( wafer_descriptor_obj == NULL )  // if it fails, return false
    {
        SetObject( NULL );
        SetFilename( "", true);
        //	Modify(false);
        //	UpdateAllViews(NULL,(wxObject*)exVIEW_REASON_TEST_STRUCT);
        return(false);
    }

    // if it loaded, continue.
    SetObject( wafer_descriptor_obj );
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
bool WaferDescriptorDocument::OnNewDocument()
{
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if (UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
    {
        // fix the tab, both the filename and (document)title are valid
        if (GetFirstView())
            ((WaferDescriptorView*)GetFirstView())->ChangeAuiTitle ( GetFilename() );
        EV_CURTP->Notify(EV_TP_NT_STARTBATCH);// MEM 146032 04-15-2013
        EV_CURTP->SetDoNotify(FALSE);          // MEM 146032 04-15-2013 So no other messages are sent
        XFlush(DisplayP);// MEM 146032 04-15-2013

        EVO_WaferDescriptor *wafer_descriptor_obj = (EVO_WaferDescriptor *)new(BASE_SHMINFO) EVO_WaferDescriptor( GetFilename().c_str() ); 
        EV_CURTP->SetDoNotify(TRUE);          // MEM 146032 04-15-2013 So other messages will be sent
        EV_CURTP->Notify(EV_TP_NT_ENDBATCH, FN_REDRAW_ON_LAST);// MEM 146032 04-15-2013
        XFlush(DisplayP);    

        // if it loaded, continue.
        SetObject( wafer_descriptor_obj );
    }
    // if it works return true, otherwise return false.
    return(true);
}


void WaferDescriptorDocument::DebugDump()
{
    if ( !UnisonCanAccessSharedMemory() )
    {
        return;
    }

    wxLogMessage( wxT("WaferDescriptorDocument::DebugDump()") );
    wxLogMessage( wxT("WaferDescriptorSheetTable = 0x%tX"), (uintptr_t)m_table);
    if (m_table)
    {
        wxLogMessage( wxT("\t-EVO_WaferDescriptor = 0x%tX"), (uintptr_t)m_table->GetObject() );
        wxLogMessage( wxT("\t-Rows = %d"), m_table->GetNumberRows() );
        wxLogMessage( wxT("\t-Cols = %d"), m_table->GetNumberCols() );
    }
    wxLogMessage( wxT("EVO_WaferDescriptor = 0x%tX"), (uintptr_t)GetObject() ); 
    wxLogMessage( wxT("view = 0x%tX"), (uintptr_t)GetFirstView());
    if (GetFirstView())
    {
        wxLogMessage( wxT("\t-panel = 0x%tX"), (uintptr_t)((WaferDescriptorView*)GetFirstView())->GetEditor() );
    }
}

///////////////////////////////////////////////////////////////////////////////////////////
// 
//                       F u n c C a l l   S h e e t   T a b l e
// 
///////////////////////////////////////////////////////////////////////////////////////////

WaferDescriptorSheetTable::WaferDescriptorSheetTable(LTXConfigAccess *access)
: LTXSheetCacheTable (), m_wafer_descriptor_obj (NULL), m_default_cell(NULL),
m_formula_string()
{
    CacheTableWx * cacheTable = new CacheTableWx();
    SetCacheTablePtr(cacheTable);
    SetConfigAccess(access);

    LTXSheetAttrProvider *myattrp = new LTXSheetAttrProvider;
    myattrp->SetGridTablePtr(this);
    SetAttrProvider( myattrp, true );

    WaferDescriptorSheetAdapter * adapter = new WaferDescriptorSheetAdapter();
    adapter->SetSheetTable(this);
    SetSheetAdapter(adapter);
    _ColumnWidths.Empty();
}

WaferDescriptorSheetTable::~WaferDescriptorSheetTable()
{
} 


/**
 * doViewRebuild updates the CacheDisplayWrapper, tree, and spanning. It applies
 * any column width changes.
 */
void WaferDescriptorSheetTable::doViewRebuild()
{
    // now update the actual column widths.
    ApplyColumnWidths();
}

void WaferDescriptorSheetTable::UserChangedColumnWidth()
{
    // when the user changes the column widths, all we have to do is update 
    // the view, but not the cache.
    doViewRebuild();
}


void WaferDescriptorSheetTable::ApplyColumnWidths()
{
    WaferDescriptorSheet * sheet = (WaferDescriptorSheet*)GetView();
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


int WaferDescriptorSheetTable::GetNumberRows()
{

    return(WAFER_DESCRIPTOR_ROW_MAX);
}


int WaferDescriptorSheetTable::GetNumberCols()
{
    return(WAFER_DESCRIPTOR_COLUMN_MAX);
}


EVO_WaferDescriptor *WaferDescriptorSheetTable::GetObject() 
{
//   wxLogMessage( wxT("WaferDescriptorSheetTable::GetObject(), m_wafer_descriptor_obj=0x%X "), (int)m_wafer_descriptor_obj );
    return(m_wafer_descriptor_obj);
}


void WaferDescriptorSheetTable::UpdateSettings()
{

}

void WaferDescriptorSheetTable::Rebuild(bool redrawTable)
{
    WaferDescriptorSheet * sheet = (WaferDescriptorSheet*)GetView();
    sheet->BeginBatch();

    // since this is a complete rebuild, dump the cache
    FlushCache();

    // makes the cachetable contents
    makeAll();

    ApplyColumnWidths();

    sheet->EndBatch();

    if (redrawTable) sheet->Refresh();
}


void WaferDescriptorSheetTable::SetObject( EVO_WaferDescriptor *wd )
{
    m_wafer_descriptor_obj = wd;
    UpdateSettings();
    Rebuild();
}


void WaferDescriptorSheetTable::FlushCache()
{
    CacheTableWx * cacheTable = GetCacheTablePtr();
    if (cacheTable)
    {
        cacheTable->Zap();
    }
}


void WaferDescriptorSheetTable::ResetString()
{
    // cause us to reread the cached cell
    m_formula_string = wxEmptyString;
    SetEditMode(wxSheetCoords(wxDefaultCoord, wxDefaultCoord));
}


/// Sets the stored cmd string
void WaferDescriptorSheetTable::SetString(const wxSheetCoords &coords, const wxString& buffer)  
{
    m_formula_string = buffer;
    SetEditMode(coords);
}


wxString WaferDescriptorSheetTable::GetString(const wxSheetCoords &coords )  
{
    if (m_formula_string.IsEmpty() || !IsEditMode(coords))
    {
        WaferDescriptorSheetAdapter * adapter = GetWaferDescriptorSheetAdapter();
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
                {
                    buffer = cell->FetchCellCmdStr();
                }
            }
        }
        return buffer;
    }
    return m_formula_string;
}


wxString WaferDescriptorSheetTable::GetValue( const wxSheetCoords &coords )  
{
    WaferDescriptorSheetAdapter * adapter = GetWaferDescriptorSheetAdapter();
    CacheTableWx * cacheTable = GetCacheTablePtr();
    wxSheet * sheet = GetView();

    if (sheet->IsCellEditControlShown() || IsEditMode(coords))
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


void WaferDescriptorSheetTable::SetValue( const wxSheetCoords& coords, const wxString &mystr )
{
    WaferDescriptorSheetAdapter * adapter = GetWaferDescriptorSheetAdapter();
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
    if (currentString.Cmp(mystr) == 0 || m_wafer_descriptor_obj == NULL || !UnisonCanAccessSharedMemory() || !tryShmLock)
    {
        return;
    }
    WaferDescriptorSheet * sheet = (WaferDescriptorSheet*)GetView();
    if (!sheet) return;
    WaferDescriptorWindow *parent = sheet->GetWindow(); // get its parent (x2)
    if (!parent) return;
    WaferDescriptorView *view = (WaferDescriptorView *) parent->GetView(); // get view from parent
    if (!view) return;
    WaferDescriptorDocument *doc = (WaferDescriptorDocument *)view->GetDocument();
    if ( doc && doc->GetCommandProcessor() && doc->GetObject() )
    {
        doc->GetCommandProcessor()->Submit( new waferDescriptorEnterCommand( doc, coords, mystr ) );
    }
    ResetString();
    sheet->DoSelectionChanged (sheet->GetGridCursorCell()); // this will update the formula bar
}


// Set value for a block of cells, takes an array of strings
void WaferDescriptorSheetTable::SetValue( const wxSheetBlock& coords, const wxArrayString &mystr )
{
    if ( !UnisonCanExecGhost() )
    {
        IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
        if ( frame )frame->UnisonStatusText(wxT("Cannot access object while system is busy."));
        wxLogMessage(wxT("Cannot access object while system is busy."));   
        return;
    }
    WaferDescriptorSheet * sheet = (WaferDescriptorSheet*)GetView();
    if (!sheet) return;
    WaferDescriptorWindow *parent = sheet->GetWindow(); // get its parent (x2)
    if (!parent) return;
    WaferDescriptorView *view = (WaferDescriptorView *) parent->GetView(); // get view from parent
    if (!view) return;
    WaferDescriptorDocument *doc = (WaferDescriptorDocument *)view->GetDocument();
    if ( doc && doc->GetCommandProcessor() && doc->GetObject() )
    {
        doc->GetCommandProcessor()->Submit( new waferDescriptorEnterCommand( doc, coords, mystr ) );
    }
    ResetString();
    sheet->DoSelectionChanged (sheet->GetGridCursorCell()); // this will update the formula bar
}

void WaferDescriptorSheetTable::makeAll()
{
    wxSheet *sheet = GetView();
    CacheTableWx * cacheTable = GetCacheTablePtr();
    if (sheet == NULL || cacheTable == NULL)
    {
        // because of the need to figure out the width of the columns, we have to
        // wait until we have the sheet to get the text extent.
        return;
    }
    int sheet_width = 0, sheet_height = 0;
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if (UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
    {
        sheet->GetClientSize(&sheet_width, &sheet_height);

        int cache_row = 0;// part of the cache coordinates and should never start over.
        wxSheetCellAttr * attr = NULL; // for now, we will only support 1 size of font in the sheet

        // these will pertain to the whole sheet
        _ColumnWidths =  GetUserColumnWidths();
        int max_valid_column = 0; // determines how wide to make the spreadsheet

        // these pertain to the block
        int nrows = GetNumberRows();
        int ncols = GetNumberCols();
        _ColumnWidths.SetCount(ncols, -1);//ensure that the column widths array is at least as large as the block width
        for (int row = 0; row < nrows; row++, cache_row++)
        {
            int cache_col = 0; // restart the cache column index

            int cursor = 0;  // width in pixels for the spaced used for the columns in this row.
            for (int col = 0; col < ncols; col++, cache_col++ )
            {
                // make and stored the cell representation
                CacheCellWx *cell = makeCacheCell(row, col);
                cacheTable->SetCell(cell, cache_row, cache_col);
            }
        }
        UpdateSheetRowsCols(wxSHEET_UpdateAll);
    }
}


CacheCellWx * WaferDescriptorSheetTable::makeCacheCell(int obj_row, int obj_col ) 
{
    CacheCellWx *cell = NULL;

    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if ( UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
    {
        wxSheetCellBuilder builder(GetConfigAccess());
        builder.SetAttribute(ATTR_BUILDER_ID, new IntAData(WX_META_BUILDER));
        builder.SetAttribute(ATTR_CACHE_CELL, new IntAData(WX_META_CELL));  
        builder.SetAttribute(ATTR_BASE_STYLE,new IntAData(WX_STY_PLAIN)); 

        // Set the default settings for the cell. If we actually find something later,
        // we'll override these w/ appropriate values.
        builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup("")));
        builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup("")));

        bool read_only = false;  // read only cell
        bool top_bar = false;    // black bar along top of cell
        wxString display_string, cmd_string; // display string and expression string

        switch (obj_col)
        {
        case WAFER_DESCRIPTOR_COLUMN_LABEL:
            {
                int style_flags = 0;
                switch (obj_row)
                {
                case WAFER_DESCRIPTOR_ROW_LABEL:             top_bar = true; break;
                case WAFER_DESCRIPTOR_ROW_WAFER_SIZE:        display_string = cmd_string = "Wafer Size"; break;
                case WAFER_DESCRIPTOR_ROW_DIE_X_SIZE:        display_string = cmd_string = "Die X Size"; break;
                case WAFER_DESCRIPTOR_ROW_DIE_Y_SIZE:        display_string = cmd_string = "Die Y Size"; break;
                case WAFER_DESCRIPTOR_ROW_NUM_OF_DIE:        display_string = cmd_string = "Number of Die"; break;
                case WAFER_DESCRIPTOR_ROW_FLAT_ORIENTATION:  display_string = cmd_string = "Flat Orientation"; break;
                case WAFER_DESCRIPTOR_ROW_FIRST_DIE_X_COORD: display_string = cmd_string = "First Die X Coordinate"; break;
                case WAFER_DESCRIPTOR_ROW_FIRST_DIE_Y_COORD: display_string = cmd_string = "First Die Y Coordinate"; break;
                case WAFER_DESCRIPTOR_ROW_FIRST_DIE_X_POS:   display_string = cmd_string = "First Die X Position"; break;
                case WAFER_DESCRIPTOR_ROW_FIRST_DIE_Y_POS:   display_string = cmd_string = "First Die Y Position"; break;
                case WAFER_DESCRIPTOR_ROW_INCREASING_X_DIR:  display_string = cmd_string = "Increasing X Direction"; break;
                case WAFER_DESCRIPTOR_ROW_INCREASING_Y_DIR:  display_string = cmd_string = "Increasing Y Direction"; break;
                }
                read_only = true;
                break;
            }
        case  WAFER_DESCRIPTOR_COLUMN_DATA:
            {
                if (m_wafer_descriptor_obj)
                {
                    Expr *ee = NULL;
                    int intValue = TR_NO_INT;
                    switch (obj_row)
                    {
                    case WAFER_DESCRIPTOR_ROW_LABEL:
                        display_string = cmd_string = "Values";
                        top_bar = true;
                        read_only = true;
                        break;
                    case WAFER_DESCRIPTOR_ROW_WAFER_SIZE:        
                        if ((ee = m_wafer_descriptor_obj->GetDiamterExpr()))
                        {
                            if ((intValue = ee->GetIntValue()) != TR_NO_INT)
                                display_string = wxString::Format ("%d", intValue);
                            cmd_string = ee->GetString();
                        }
                        break;
                    case WAFER_DESCRIPTOR_ROW_DIE_X_SIZE:
                        if ((ee = m_wafer_descriptor_obj->GetDieXExpr()))
                        {
                            if ((intValue = ee->GetIntValue()) != TR_NO_INT)
                                display_string = wxString::Format ("%d", intValue);
                            cmd_string = ee->GetString();
                        }
                        break;
                    case WAFER_DESCRIPTOR_ROW_DIE_Y_SIZE:
                        if ((ee = m_wafer_descriptor_obj->GetDieYExpr()))
                        {
                            if ((intValue = ee->GetIntValue()) != TR_NO_INT)
                                display_string = wxString::Format ("%d", intValue);
                            cmd_string = ee->GetString();
                        }
                        break;
                    case WAFER_DESCRIPTOR_ROW_NUM_OF_DIE:        
                        display_string = cmd_string = wxString::Format ("%d", m_wafer_descriptor_obj->NumberOfDie());
                        break;
                    case WAFER_DESCRIPTOR_ROW_FLAT_ORIENTATION:
                        {
                            ev_wfr_Direction orientation = m_wafer_descriptor_obj->Orientation();
                            if (orientation >= Undefined_direction && orientation <= Bottom)
                                display_string = cmd_string = wxString::Format ("%s", EV_NS(orientation_strings[orientation]));
                            else
                                display_string = cmd_string = wxString::Format ("%s", EV_NS("Illegal value"));
                        }
                        break;
                    case WAFER_DESCRIPTOR_ROW_FIRST_DIE_X_COORD:
                        display_string = cmd_string = wxString::Format ("%d", m_wafer_descriptor_obj->XCoord1stDie());
                        break;
                    case WAFER_DESCRIPTOR_ROW_FIRST_DIE_Y_COORD:
                        display_string = cmd_string = wxString::Format ("%d", m_wafer_descriptor_obj->YCoord1stDie());
                        break;
                    case WAFER_DESCRIPTOR_ROW_FIRST_DIE_X_POS:
                        display_string = cmd_string = wxString::Format ("%d", m_wafer_descriptor_obj->XPosition1stDie());
                        break;
                    case WAFER_DESCRIPTOR_ROW_FIRST_DIE_Y_POS:
                        display_string = cmd_string = wxString::Format ("%d", m_wafer_descriptor_obj->YPosition1stDie());
                        break;
                    case WAFER_DESCRIPTOR_ROW_INCREASING_X_DIR:
                        {
                            ev_wfr_Direction direction = m_wafer_descriptor_obj->IncreasingXDirection();
                            if (direction >= Undefined_direction && direction <= Bottom)
                                display_string = cmd_string = wxString::Format ("%s", EV_NS(direction_strings[direction]));
                            else
                                display_string = cmd_string = wxString::Format ("%s", EV_NS("Illegal value"));
                        }
                        break;
                    case WAFER_DESCRIPTOR_ROW_INCREASING_Y_DIR:
                        {
                            ev_wfr_Direction direction = m_wafer_descriptor_obj->IncreasingYDirection();
                            if (direction >= Undefined_direction && direction <= Bottom)
                                display_string = cmd_string = wxString::Format ("%s", EV_NS(direction_strings[direction]));
                            else
                                display_string = cmd_string = wxString::Format ("%s", EV_NS("Illegal value"));
                        }
                        break;
                    }
                }
            }
        }

        int style_flags = 0;
        builder.SetAttribute(ATTR_DISPLAY_STRING, new StringAData(SHStrDup(display_string.c_str())));
        builder.SetAttribute(ATTR_CMD_STRING, new StringAData(SHStrDup(cmd_string.c_str())));
        if (top_bar)
        {
            style_flags |= WX_MARKER_2;
            builder.SetAttribute(ATTR_MARKER2_DRAW,new IntAData(WX_MK2_TOPBAR));
            builder.SetAttribute(ATTR_MARKER_2_COLOR,new ColorAData(EX_BLACK));
        }
        if (read_only)
        {
            style_flags |= WX_READ_ONLY;
            builder.SetAttribute(ATTR_BG_COLOR, new ColorAData(EX_READ_ONLY_COLOR));  // 22 GREY
        }
        builder.SetAttribute(ATTR_STYLE_FLAGS,new IntAData(style_flags));
        cell = builder.MakeCacheCell();
    }
    return(cell);
}


BEGIN_EVENT_TABLE ( WaferDescriptorSheet, UnisonSheet )
//EVT_MENU_RANGE (IDE_WAFER_DESCRIPTOR_FIRST, IDE_WAFER_DESCRIPTOR_LAST, WaferDescriptorSheet::OnCommand )
EVT_MENU_RANGE( CUT_MENU_ID, PASTE_MENU_ID, WaferDescriptorSheet::OnCommand)
EVT_MENU_RANGE( IDE_WAFER_FIRST, IDE_WAFER_LAST, WaferDescriptorSheet::OnCommand)
EVT_SHEET_CELL_RIGHT_DOWN( wxID_ANY, WaferDescriptorSheet::OnCellRightDown )
END_EVENT_TABLE ()


IMPLEMENT_CLASS( WaferDescriptorSheet, UnisonSheet )
WaferDescriptorSheet::WaferDescriptorSheet( wxWindow *parent, wxWindowID id, const wxPoint& pos,
                                            const wxSize& size,signed int style,const wxString& name )
: UnisonSheet( parent,id,pos, size, style, name ), _wafer_descriptor_window((WaferDescriptorWindow*)parent)
{
}

WaferDescriptorSheet::~WaferDescriptorSheet() 
{
}

void WaferDescriptorSheet::OnCellRightDown( wxSheetEvent& ev )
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

void WaferDescriptorSheet::DoSheetDoubleClickEvent(wxSheetEvent& event)
{

}

void WaferDescriptorSheet::OnFind(wxFindDialogEvent& event) // find event handlers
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

void WaferDescriptorSheet::OnCommand ( wxCommandEvent& event) 
{
    WaferDescriptorSheetTable* ltxTable = (WaferDescriptorSheetTable*)GetTable();
    if (ltxTable == NULL )  return;
    switch ( event.GetId() )
    {
    case IDE_WAFER_270:  ltxTable->SetValue (m_context_coords, _T(orientation_strings[1])); break;
    case IDE_WAFER_0:    ltxTable->SetValue (m_context_coords, _T(orientation_strings[2])); break;
    case IDE_WAFER_90:   ltxTable->SetValue (m_context_coords, _T(orientation_strings[3])); break;
    case IDE_WAFER_180:  ltxTable->SetValue (m_context_coords, _T(orientation_strings[4])); break;
    case IDE_WAFER_LEFT: ltxTable->SetValue (m_context_coords, _T(direction_strings[1])); break;
    case IDE_WAFER_RIGHT:ltxTable->SetValue (m_context_coords, _T(direction_strings[2])); break;
    case IDE_WAFER_UP:   ltxTable->SetValue (m_context_coords, _T(direction_strings[3])); break;
    case IDE_WAFER_DOWN: ltxTable->SetValue (m_context_coords, _T(direction_strings[4])); break;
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
    default:
        event.Skip(false);
    }
}


void WaferDescriptorSheet::ShowContextMenu(wxWindow* eventWindow, const wxPoint& pos, const wxSheetCoords& coords)
{
    WaferDescriptorSheetTable* ltxTable = (WaferDescriptorSheetTable*)GetTable();
    if (ltxTable == NULL || eventWindow == NULL)
    {
        return;
    }

    CacheTableWx * cacheTable = ltxTable->GetCacheTablePtr();
    WaferDescriptorSheetAdapter * adapter = ltxTable->GetWaferDescriptorSheetAdapter();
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
    //wxMenuItem *item = NULL;
    wxMenu menu;
    if (cache_col == WAFER_DESCRIPTOR_COLUMN_DATA)
    {
        menu.SetTitle (_T("Operations")); 
        switch (cache_row)
        {
        case WAFER_DESCRIPTOR_ROW_FLAT_ORIENTATION:
            /*item =*/ menu.Append( IDE_WAFER_270, _T(orientation_strings[1]));
            /*item =*/ menu.Append( IDE_WAFER_0, _T(orientation_strings[2]));
            /*item =*/ menu.Append( IDE_WAFER_90, _T(orientation_strings[3]));
            /*item =*/ menu.Append( IDE_WAFER_180, _T(orientation_strings[4]));
            /*item =*/ menu.AppendSeparator();
            /*item =*/ menu.Append( COPY_PRIMARY_MENU_ID, _T("&Copy"));
            /*item =*/ menu.Append( PASTE_MENU_ID, _T("&Paste"));
            break;
        case WAFER_DESCRIPTOR_ROW_INCREASING_X_DIR:
            /*item =*/ menu.Append( IDE_WAFER_LEFT, _T(direction_strings[1]));
            /*item =*/ menu.Append( IDE_WAFER_RIGHT, _T(direction_strings[2]));
            /*item =*/ menu.AppendSeparator();
            /*item =*/ menu.Append( COPY_PRIMARY_MENU_ID, _T("&Copy"));
            /*item =*/ menu.Append( PASTE_MENU_ID, _T("&Paste"));
            break;
        case WAFER_DESCRIPTOR_ROW_INCREASING_Y_DIR:
            /*item =*/ menu.Append( IDE_WAFER_UP, _T(direction_strings[3]));
            /*item =*/ menu.Append( IDE_WAFER_DOWN, _T(direction_strings[4]));
            /*item =*/ menu.AppendSeparator();
            /*item =*/ menu.Append( COPY_PRIMARY_MENU_ID, _T("&Copy"));
            /*item =*/ menu.Append( PASTE_MENU_ID, _T("&Paste"));
            break;
        default:
            /*item =*/ menu.Append( CUT_MENU_ID, _T("Cu&t"));
            /*item =*/ menu.Append( COPY_PRIMARY_MENU_ID, _T("&Copy"));
            /*item =*/ menu.Append( PASTE_MENU_ID, _T("&Paste"));
            break;
        }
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
waferDescriptorEnterCommand::waferDescriptorEnterCommand(WaferDescriptorDocument *ddoc, const wxSheetBlock& selection, const wxArrayString& objname ) 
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

waferDescriptorEnterCommand::waferDescriptorEnterCommand(WaferDescriptorDocument *ddoc, const wxSheetCoords& coords, const wxString& objname ) 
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

waferDescriptorEnterCommand::~waferDescriptorEnterCommand()
{
}


bool waferDescriptorEnterCommand::Do()
{
    bool success = true;
    int newvalue = 0;

    if ( !m_doc ) return false;

    EVO_WaferDescriptor *wd = m_doc->GetObject();
    WaferDescriptorSheetTable * table = m_doc->GetTableData();
    WaferDescriptorSheetAdapter * adapter = table->GetWaferDescriptorSheetAdapter();

    if ( !table || !wd ) return false;

    CacheTableWx * cacheTable = table->GetCacheTablePtr();

    if ( !cacheTable || !UnisonCanExecGhost() )
        return false;

    // wxLogMessage( wxT("binEnterCommand::Do() %d:%d:%d:%s "), 
    // m_block, m_row, m_col, m_newname.c_str() ); 
    // is the semaphore avaliable?
    {
        SharedMemory::lock shmLock;

        int newname_array_size = m_newname_array.size();
        m_oldname_array.Alloc(newname_array_size);
        m_oldname_array.Add(_T(""), newname_array_size); // need to do this so we can use operator[] to assign them
        for (int row = m_selection.GetTop(); row <= m_selection.GetBottom(); row++)
        {
            for (int column = m_selection.GetLeft(); column <= m_selection.GetRight(); column++)
            {
                if (!wxSheet::IsGridCell( wxSheetCoords ( row, column ) ) )
                    return false;

                int index = ((row - m_selection.GetTop()) * m_selection.GetWidth()) + (column - m_selection.GetLeft());
                if (index >= newname_array_size)
                    continue; // error
                wxString newname = (m_multicellEnter) ? m_newname_array[index] : m_newname;
                bool clear = newname.empty();
                int cache_row = 0, cache_col = 0;
                if ( adapter && cacheTable 
                     && adapter->SSCoordsToCacheCoords(row, column, cache_row, cache_col))
                {
                    CacheCellWx * cell = cacheTable->GetCell( cache_row, cache_col );
                    if (cell == NULL)
                        return false;

                    if (cache_col == WAFER_DESCRIPTOR_COLUMN_DATA)
                    {
                        Expr *ee = NULL;
                        if (m_multicellEnter)
                            m_oldname_array[index] = cell->FetchCellCmdStr();
                        else
                            m_oldname = cell->FetchCellCmdStr();
                        bool noInput = newname.empty();
                        bool intValueFound = (sscanf (newname.c_str(), "%d", &newvalue) == 1);
                        switch (cache_row)
                        {
                        case WAFER_DESCRIPTOR_ROW_WAFER_SIZE:        
                            if ((ee = wd->GetDiamterExpr()))
                                if (m_oldname.Cmp(newname))
                                    ee->Change(newname.c_str());
                            break;
                        case WAFER_DESCRIPTOR_ROW_DIE_X_SIZE:
                            if ((ee = wd->GetDieXExpr()))
                                if (m_oldname.Cmp(newname))
                                    ee->Change(newname.c_str());
                            break;
                        case WAFER_DESCRIPTOR_ROW_DIE_Y_SIZE:
                            if ((ee = wd->GetDieYExpr()))
                                if (m_oldname.Cmp(newname))
                                    ee->Change(newname.c_str());
                            break;
                        case WAFER_DESCRIPTOR_ROW_NUM_OF_DIE:        
                            if (intValueFound || noInput)
                                wd->NumberOfDie(newvalue);
                            break;
                        case WAFER_DESCRIPTOR_ROW_FLAT_ORIENTATION:
                            if (intValueFound && newvalue == Left || newvalue == Right || newvalue == Top || newvalue == Bottom)
                                wd->Orientation((ev_wfr_Direction)newvalue);
                            else for (int ii = Left; ii <= Bottom; ii++)
                                    if (!newname.Cmp(orientation_strings[ii]))
                                        wd->Orientation((ev_wfr_Direction)ii);
                            break;
                        case WAFER_DESCRIPTOR_ROW_FIRST_DIE_X_COORD:
                            if (intValueFound || noInput)
                                wd->XCoord1stDie(newvalue);
                            break;
                        case WAFER_DESCRIPTOR_ROW_FIRST_DIE_Y_COORD:
                            if (intValueFound || noInput)
                                wd->YCoord1stDie(newvalue);
                            break;
                        case WAFER_DESCRIPTOR_ROW_FIRST_DIE_X_POS:
                            if (intValueFound || noInput)
                                wd->XPosition1stDie(newvalue);
                            break;
                        case WAFER_DESCRIPTOR_ROW_FIRST_DIE_Y_POS:
                            if (intValueFound || noInput)
                                wd->YPosition1stDie(newvalue);
                            break;
                        case WAFER_DESCRIPTOR_ROW_INCREASING_X_DIR:
                            if (intValueFound && (newvalue == Left || newvalue == Right))
                                wd->IncreasingXDirection((ev_wfr_Direction)newvalue);
                            else for (int ii = Left; ii <= Right; ii++)
                                    if (!newname.Cmp(direction_strings[ii]))
                                        wd->IncreasingXDirection((ev_wfr_Direction)ii);
                            break;
                        case WAFER_DESCRIPTOR_ROW_INCREASING_Y_DIR:
                            if (intValueFound && (newvalue == Top || newvalue == Bottom))
                                wd->IncreasingYDirection((ev_wfr_Direction)newvalue);
                            else for (int ii = Top; ii <= Bottom; ii++)
                                    if (!newname.Cmp(direction_strings[ii]))
                                        wd->IncreasingYDirection((ev_wfr_Direction)ii);
                            break;
                        }
                    }

                }
            }
        }
        m_doc->UpdateAllViews(NULL, (wxObject*)exVIEW_REASON_BIN_DATA);
    }
    return(success);
}

bool waferDescriptorEnterCommand::Undo() 
{
    //wxLogMessage( wxT("waferDescriptorEnterCommand::Undo() like mike carney...  ") );
    return(false);
}


IMPLEMENT_ABSTRACT_CLASS (WaferDescriptorPrintout, UnisonPrintout)
///////////////////////////////////////////////////////////////////
// PRINTING
// /////////////////////////////////////////////////////////////////
wxPrintout *WaferDescriptorView::OnCreatePrintout()
{
    WaferDescriptorPrintout *rval = NULL;
    SharedMemory::lock tryShmLock{SharedMemory::try_to_lock};
    if ( UnisonCanAccessSharedMemory() &&  tryShmLock ) // is the semaphore avaliable?)
    {
        WaferDescriptorWindow *window = (WaferDescriptorWindow *)this->GetEditor();
        WaferDescriptorDocument *doc = (WaferDescriptorDocument *)GetDocument();
        if (doc && window)
        {
            EVO_WaferDescriptor *wd = doc->GetObject();
            if (wd)
            {
                wxString waferDescriptorName = wxString::Format ("WaferDescriptor: %s", EV_NS(wd->GetName()));
                rval = new WaferDescriptorPrintout(window, waferDescriptorName, waferDescriptorName, waferDescriptorName);
            }
        }
//    wxLogMessage (wxT("WaferDescriptorView::OnCreatePrintout"));
    }
    return(rval);
}

WaferDescriptorPrintout::WaferDescriptorPrintout(WaferDescriptorWindow* panelCtrl,const wxString& title, wxString header_arg, wxString footer_arg):
UnisonPrintout(panelCtrl->GetView()->GetDocumentManager(), title, header_arg, footer_arg), m_panel(panelCtrl)
{
    m_minPage = 1;
    //
    // get font for header/footer
    int fontSize = 11;
    IdeFrame *frame = (IdeFrame *)wxWindow::FindWindowById(IDE_IDEFRAME);
    if (frame)
        fontSize = frame->GetSettings()->GetLong("/TextEditor/FontSize");

    wxFont headerFont = wxFont(fontSize, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_LIGHT);
    SetFont (headerFont);
}

bool WaferDescriptorPrintout::OnPrintPage(int page)
{
    return DrawPage(GetDC(),page);
}

bool WaferDescriptorPrintout::HasPage(int page)
{
    return(page >= m_minPage && page <= m_maxPage);
}

void WaferDescriptorPrintout::GetPageInfo(int *minPage,int *maxPage,int *selPageFrom,int *selPageTo)
{
    *minPage=m_minPage;
    *maxPage = m_maxPage;
    *selPageFrom=m_minPage;
    *selPageTo=m_maxPage;
}

//
// printout a single page
bool WaferDescriptorPrintout::DrawPage(wxDC *dc, int page)
{
    CalculatePagination();
    PrintHeaderFooter(page); // header, footer and page number
    //
    // draw sheet
    WaferDescriptorSheet *sheet = m_panel->GetSheet();
    if (sheet)
        sheet->PrintSheetPage(dc, m_drawRect, page-m_minPage );
    return true;
}

//
// Determine how many pages are in our printout.
void WaferDescriptorPrintout::CalculatePagination()
{
    // get the drawable area of the screen after headers and footers
    m_drawRect = GetDrawRect();
    WaferDescriptorSheet *sheet = m_panel->GetSheet();
    if (sheet)
        m_maxPage = sheet->GetNumPages(m_drawRect);
}

void WaferDescriptorPrintout::OnPreparePrinting()
{
    CalculatePagination();
}


