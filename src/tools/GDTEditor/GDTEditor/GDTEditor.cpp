// GDTEditor.cpp : Defines the entry point for the application.
//

#include "GDTEditor.h"
#include "CustomStateControl.h"
#include "SetCustomStateDialog.h"

#include "ToolBar_icons/Create_Custom_Mode.xpm"
#include "ToolBar_icons/Insert_State.xpm"
#include "ToolBar_icons/Add_State.xpm"
#include "ToolBar_icons/Delete_State.xpm"
#include "ToolBar_icons/Set_Snap_Point.xpm"
#ifdef RELOAD_CUSTOMS_TOOL
#endif
#include "ToolBar_icons/Show_Boundary_Box.xpm"
#include "GDTEditor.xpm"

#include "wx/msgdlg.h"
#include "wx/config.h"

#include <fstream>
#include <sstream>

#define BITMAP_SIZE_WIDTH						16
#define BITMAP_SIZE_HEIGHT						16

#define SEPARATOR_OF_CONFIG_DATA				' '

GDTEditFrame *g_pGDTFrame = GDT_NULL;

//DECLARE_APP( GDTEditApp )
IMPLEMENT_APP( GDTEditApp )

GDTEditApp::GDTEditApp()
: wxApp()
, m_pWorkingAreaWindow( GDT_NULL )
{
}

bool GDTEditApp::OnInit()
{
	try
	{
		GDTEditFrame *pGDTFrame = new GDTEditFrame( NULL, wxID_ANY, wxT( "GDT Editor" ),
													wxDefaultPosition, wxSize( 800, 600 ),
													wxDEFAULT_FRAME_STYLE | wxSUNKEN_BORDER |
													wxNO_FULL_REPAINT_ON_RESIZE );
		g_pGDTFrame = pGDTFrame;
		SetTopWindow( pGDTFrame );
		pGDTFrame->Show();

		// Get working area window.
		m_pWorkingAreaWindow = pGDTFrame->GetWorkingAreaWindow();

		// Open file based on command line data.
		if( argc == 2 )
			pGDTFrame->OpenFileFromCommandLine( wxString( argv[1] ) );
	}
	catch( std::bad_alloc const& )
	{
		return false;
	}

	return true;
}

int GDTEditApp::FilterEvent( wxEvent &a_Event )
{
	if( !m_pWorkingAreaWindow )
		return -1;

	// Get event type.
	wxEventType evtType = a_Event.GetEventType();
	if( (evtType == wxEVT_LEFT_DOWN) ||
		(evtType == wxEVT_LEFT_UP) ||
		(evtType == wxEVT_MOTION) ||
		(evtType == wxEVT_KEY_DOWN) ||
		(evtType == wxEVT_KEY_UP) )
	{
		if( !(m_pWorkingAreaWindow->IsEventsLocked()) )
			return -1;

		// Check if object is working area window child.
		wxControl *pControl = dynamic_cast<wxControl*>( a_Event.GetEventObject() );
		if( !pControl )
			return -1;

		if( m_pWorkingAreaWindow->IsChildObject( pControl ) )
		{
			// Check event type.
			if( evtType == wxEVT_LEFT_DOWN )
			{
				wxMouseEvent &mouseEvent = (wxMouseEvent&)a_Event;
				SetConvertedCoordsInEvent( pControl, mouseEvent );
				m_pWorkingAreaWindow->MouseLeftButtonDownEventFunctionality( mouseEvent );
				return true;
			}
			else if( evtType == wxEVT_LEFT_UP )
			{
				wxMouseEvent &mouseEvent = (wxMouseEvent&)a_Event;
				SetConvertedCoordsInEvent( pControl, mouseEvent );
				m_pWorkingAreaWindow->MouseLeftButtonUpEventFunctionality( mouseEvent );
				return true;
			}
			else if( evtType == wxEVT_MOTION )
			{
				wxMouseEvent& mouseEvent = (wxMouseEvent&)a_Event;
				SetConvertedCoordsInEvent( pControl, mouseEvent );
				m_pWorkingAreaWindow->MouseMotionEventFunctionality( mouseEvent );
				return true;
			}
			else if( evtType == wxEVT_KEY_DOWN )
			{
				m_pWorkingAreaWindow->KeyDownEventFunctionality( (wxKeyEvent&)a_Event );
				return true;
			}
			else if( evtType == wxEVT_KEY_UP )
			{
				m_pWorkingAreaWindow->KeyUpEventFunctionality( (wxKeyEvent&)a_Event );
				return true;
			}
		}
	}

	return -1;
}

// Convert coordinates to working area.
void GDTEditApp::SetConvertedCoordsInEvent( wxControl *a_pControl,
										    wxMouseEvent &a_Event ) const
{
	if( !a_pControl || !m_pWorkingAreaWindow )
		return;

	// Convert coordinates to working area.
	wxPoint eventPoint = a_Event.GetPosition();
	eventPoint = a_pControl->ClientToScreen( eventPoint );
	eventPoint = m_pWorkingAreaWindow->ScreenToClient( eventPoint );
	m_pWorkingAreaWindow->CalcUnscrolledPosition( eventPoint.x, eventPoint.y, &eventPoint.x, &eventPoint.y );
	a_Event.m_x = eventPoint.x;
	a_Event.m_y = eventPoint.y;
}

BEGIN_EVENT_TABLE( GDTEditFrame, wxFrame )
	EVT_ERASE_BACKGROUND( GDTEditFrame::OnEraseBackground )
	EVT_SIZE( GDTEditFrame::OnSize )
	EVT_MENU( wxID_EXIT, GDTEditFrame::OnExit )

	EVT_MENU( wxID_NEW, GDTEditFrame::OnNew )
	EVT_MENU( wxID_OPEN, GDTEditFrame::OnOpen )
	EVT_MENU( wxID_SAVE, GDTEditFrame::OnSave )
	EVT_MENU( wxID_SAVEAS, GDTEditFrame::OnSaveAs )
	EVT_MENU( ID_RELOAD, GDTEditFrame::OnReload )
	EVT_MENU( ID_UNDO, GDTEditFrame::OnUndo )
	EVT_MENU( ID_REDO, GDTEditFrame::OnRedo )
	EVT_MENU( ID_COPY, GDTEditFrame::OnCopy )
	EVT_MENU( ID_CUT, GDTEditFrame::OnCut )
	EVT_MENU( ID_PASTE, GDTEditFrame::OnPaste )
	EVT_MENU( wxID_DELETE, GDTEditFrame::OnDelete )
	EVT_MENU( ID_OPEN_OPTIONS, GDTEditFrame::OnOpenOptions )
	EVT_MENU( ID_SET_EDIT_MODE, GDTEditFrame::OnSetEditMode )
// 	EVT_MENU( GDTEditor::WorkingAreaWindow::ID_ZOOM_TO_FIT, GDTEditFrame::OnZoomToFit )
// 	EVT_MENU( GDTEditor::WorkingAreaWindow::ID_ZOOM_IN, GDTEditFrame::OnZoomIn )
// 	EVT_MENU( GDTEditor::WorkingAreaWindow::ID_ZOOM_OUT, GDTEditFrame::OnZoomOut )

	EVT_MENU( ID_ON_OPEN_PANES, GDTEditFrame::OnOpenPanes )
/*
	EVT_MENU( ID_ON_OPEN_TREE_VIEW, GDTEditFrame::OnOpenTreeView )
	EVT_MENU( ID_ON_OPEN_PROPERTIES, GDTEditFrame::OnOpenProperties )
	EVT_MENU( ID_ON_OPEN_GLOBAL_PROPERTIES, GDTEditFrame::OnOpenGlobalProperties )
*/
	EVT_MENU( ID_SET_CURRENT_CUSTOM_STATE, GDTEditFrame::OnSetCurrentCustomState )
	EVT_MENU( ID_INSERT_CUSTOM_STATE, GDTEditFrame::OnInsertCustomState )
	EVT_MENU( ID_ADD_CUSTOM_STATE, GDTEditFrame::OnAddCustomState )
	EVT_MENU( ID_DELETE_CUSTOM_STATE, GDTEditFrame::OnDeleteCustomState )
	EVT_MENU( ID_SET_SNAP_POINT, GDTEditFrame::OnSetSnapPoint )
#ifdef RELOAD_CUSTOMS_TOOL
	EVT_MENU( ID_RELOAD_CUSTOMS, GDTEditFrame::OnReloadCustomObjectsRepresentations )
#endif
	EVT_MENU( ID_SHOW_BOUNDARY_BOX, GDTEditFrame::OnShowBoundaryBoxCustomState )

//	EVT_CHAR_HOOK( GDTEditFrame::OnCharHook )
	EVT_CLOSE( GDTEditFrame::OnClose )
END_EVENT_TABLE()

GDTEditFrame::GDTEditFrame( wxWindow *a_pParent,
						    wxWindowID a_WinID,
							const wxString &a_strTitle,
							const wxPoint &a_Pos,
							const wxSize &a_Size,
							signed int a_Style )
	: wxFrame( a_pParent, a_WinID, a_strTitle, a_Pos, a_Size, a_Style )
	, m_pWorkingArea( GDT_NULL )
	, m_pControlsTreeView( GDT_NULL )
	, m_pControlsProperties( GDT_NULL )
	, m_pControlsGlobalProperties( GDT_NULL )
	, m_pMenuBar( GDT_NULL )
	, m_pFileMenu( GDT_NULL )
	, m_pEditMenu( GDT_NULL )
	, m_pViewMenu( GDT_NULL )
	, m_pToolsMenu( GDT_NULL )
	, m_pCustomMenu( GDT_NULL )
	, m_pToolBar( GDT_NULL )
	, m_pCustomStateControl( GDT_NULL )
	, m_bShowStatesChoosingControl( false )
	, m_pControlRepresentationManager( GDT_NULL )
	, m_ConfigData( false, wxDefaultPosition,
					wxSize( 800, 600 ), "" )
#ifdef RELOAD_CUSTOMS_TOOL
	, m_bReloadCustomsStateEnable( false )
#endif
{
	// Set current window as managed window for wxAuiManager.
	m_AuiManager.SetManagedWindow( this );

	// Set application title.
	wxString strTitle = Application_Default_Title;
	strTitle += Application_Title_Separator;
	strTitle += Application_New_Title;
	SetTitle( strTitle );

	// Set icon.
	SetIcon( wxIcon( GDTEditor_xpm ) );

	// TODO: Set frame icon.
	// SetIcon( wxIcon( GDTEditorIcon_xpm ) );

	Connect( wxEVT_AUI_PANE_CLOSE, wxAuiManagerEventHandler( GDTEditFrame::OnPainClose ) );

	try
	{
		// Create menu.
		m_pMenuBar = new wxMenuBar;

		// Create and add file menu.
		m_pFileMenu = new wxMenu;
		m_pFileMenu->Append( wxID_NEW, _("New\tCtrl+N"), _("Creates a new document.") );
		m_pFileMenu->Append( wxID_OPEN, _("Open\tCtrl+O"), _("Opens an existing document.") );
		m_pFileMenu->Append( wxID_SAVE, _("Save\tCtrl+S"), _("Saves the active document.") );
		m_pFileMenu->Append( wxID_SAVEAS, _("Save As..."), _("Saves the active document with a new name.") );
		m_pFileMenu->Append( ID_RELOAD, _("Reload\tF5"), _("Reload the active document.") );
		m_pFileMenu->AppendSeparator();
		m_pFileMenu->Append( wxID_EXIT, _("Exit from application\tAlt+X"), _("Quits from application.") );

		m_pFileMenu->Enable( ID_RELOAD, false );

		// Create and add edit menu.
		m_pEditMenu = new wxMenu;
		m_pEditMenu->Append( ID_UNDO, _("Undo    Ctrl+Z"), _("Undoes the last action.") );
		m_pEditMenu->Append( ID_REDO, _("Redo    Ctrl+Y"), _("Redoes the previously undone action.") );
		m_pEditMenu->AppendSeparator();
		m_pEditMenu->Append( ID_COPY, _("Copy    Ctrl+C"), _("Copies the selection and puts it on the Clipboard.") );
		m_pEditMenu->Append( ID_CUT, _("Cut       Ctrl+X"), _("Cuts the selection and puts it on the Clipboard.") );
		m_pEditMenu->Append( ID_PASTE, _("Paste    Ctrl+V"), _("Pastes the contents from the Clipboard.") );
		m_pEditMenu->AppendSeparator();
		m_pEditMenu->Append( wxID_DELETE, _("Delete   Delete"), _("Deletes the selection.") );

		m_pEditMenu->Enable( ID_UNDO, false );
		m_pEditMenu->Enable( ID_REDO, false );
		m_pEditMenu->Enable( ID_COPY, false );
		m_pEditMenu->Enable( ID_CUT, false );
		m_pEditMenu->Enable( ID_PASTE, false );
		m_pEditMenu->Enable( wxID_DELETE, false );

		// Create and add view menu.
		m_pViewMenu = new wxMenu;
		m_pViewMenu->Append( ID_ON_OPEN_PANES, _("Show panes"), _("Open hided panes.") );
/*
		m_pViewMenu->Append( ID_ON_OPEN_TREE_VIEW, _("Show tree control"), _("Open tree view control.") );
		m_pViewMenu->Append( ID_ON_OPEN_PROPERTIES, _("Show properties control"), _("Open properties control.") );
		m_pViewMenu->Append( ID_ON_OPEN_GLOBAL_PROPERTIES, _("Show global properties control"), _("Open global properties control.") );
*/

		// Create and add tools menu.
		m_pToolsMenu = new wxMenu;
		m_pToolsMenu->Append( ID_OPEN_OPTIONS, _("Options..."), _("Open dialog to change startup parameters of project.") );

#ifdef SET_EDIT_MODE
		m_pToolsMenu->AppendSeparator();
		m_pToolsMenu->Append( ID_SET_EDIT_MODE, _("Set edit mode\tCtrl+E"), _("Set application edit mode."), wxITEM_CHECK );
#endif

		// Create custom menu.
		m_pCustomMenu = new wxMenu;
		m_pCustomMenu->Append( ID_SHOW_BOUNDARY_BOX, _("Show boundary box"), _("Show boundary box of created custom object."), wxITEM_CHECK );
		m_pCustomMenu->Append( ID_SET_SNAP_POINT, _("Set snap point"), _("Set snap point for custom control or component."), wxITEM_CHECK );
#ifdef RELOAD_CUSTOMS_TOOL
		m_pCustomMenu->Append( ID_RELOAD_CUSTOMS, _("Reload customs"), _("Reload representations for custom objects.") );
#endif
		m_pCustomMenu->Append( ID_SET_CURRENT_CUSTOM_STATE, _("Set current state"), _("Set current custom state.") );
		m_pCustomMenu->Append( ID_INSERT_CUSTOM_STATE, _("Insert state"), _("Insert new custom state before current.") );
		m_pCustomMenu->Append( ID_ADD_CUSTOM_STATE, _("Add state"), _("Add new custom state in end of states.") );
		m_pCustomMenu->Append( ID_DELETE_CUSTOM_STATE, _("Delete state"), _("Delete current custom state.") );

#ifdef RELOAD_CUSTOMS_TOOL
		// Disable reload customs objects representation menu item and tool bar button.
		m_pCustomMenu->Enable( ID_RELOAD_CUSTOMS, false );
#endif

		m_pMenuBar->Append( m_pFileMenu, _("File") );
		m_pMenuBar->Append( m_pEditMenu, _("Edit") );
		m_pMenuBar->Append( m_pViewMenu, _("View") );
		m_pMenuBar->Append( m_pToolsMenu, _("Tools") );

		SetMenuBar( m_pMenuBar );

		// Create status bar.
		CreateStatusBar();
		GetStatusBar()->SetStatusText( _("Ready") );

		SetMinSize( wxSize( 400, 300 ) );

		// Create tool bar.
		m_pToolBar = new wxToolBar( this, wxID_ANY );
		m_pToolBar->SetToolBitmapSize( wxSize( 16, 16 ) );

		wxBitmap newBitmap = wxArtProvider::GetBitmap( wxART_NEW, wxART_OTHER, wxSize( 16, 16 ) );
		m_pToolBar->AddTool( wxID_NEW, _("File_New"), newBitmap, _("New") );
		wxBitmap openBitmap = wxArtProvider::GetBitmap( wxART_FILE_OPEN, wxART_OTHER, wxSize( 16, 16 ) );
		m_pToolBar->AddTool( wxID_OPEN, _("File_Open"), openBitmap, _("Open") );
		wxBitmap saveBitmap = wxArtProvider::GetBitmap( wxART_FILE_SAVE, wxART_OTHER, wxSize( 16, 16 ) );
		m_pToolBar->AddTool( wxID_SAVE, _("File_Save"), saveBitmap, _("Save") );
		wxBitmap saveAsBitmap = wxArtProvider::GetBitmap( wxART_FILE_SAVE_AS, wxART_OTHER, wxSize( 16, 16 ) );
		m_pToolBar->AddTool( wxID_SAVEAS, _("File_Save_As"), saveAsBitmap, _("Save As...") );
		wxBitmap reloadBitmap = wxArtProvider::GetBitmap( wxART_HELP_SIDE_PANEL, wxART_OTHER, wxSize( 16, 16 ) );
		m_pToolBar->AddTool( ID_RELOAD, _("Edit_Reload"), reloadBitmap, _("Reload") );
		m_pToolBar->AddSeparator();

		wxBitmap undoBitmap = wxArtProvider::GetBitmap( wxART_UNDO, wxART_OTHER, wxSize( 16, 16 ) );
		m_pToolBar->AddTool( ID_UNDO, _("Edit_Undo"), undoBitmap, _("Undo") );
		wxBitmap redoBitmap = wxArtProvider::GetBitmap( wxART_REDO, wxART_OTHER, wxSize( 16, 16 ) );
		m_pToolBar->AddTool( ID_REDO, _("Edit_Redo"), redoBitmap, _("Redo") );
		m_pToolBar->AddSeparator();
		wxBitmap copyBitmap = wxArtProvider::GetBitmap( wxART_COPY, wxART_OTHER, wxSize( 16, 16 ) );
		m_pToolBar->AddTool( ID_COPY, _("Edit_Copy"), copyBitmap, _("Copy") );
		wxBitmap cutBitmap = wxArtProvider::GetBitmap( wxART_CUT, wxART_OTHER, wxSize( 16, 16 ) );
		m_pToolBar->AddTool( ID_CUT, _("Edit_Cut"), cutBitmap, _("Cut") );
		wxBitmap pasteBitmap = wxArtProvider::GetBitmap( wxART_PASTE, wxART_OTHER, wxSize( 16, 16 ) );
		m_pToolBar->AddTool( ID_PASTE, _("Edit_Paste"), pasteBitmap, _("Paste") );
		m_pToolBar->AddSeparator();
		wxBitmap deleteBitmap = wxArtProvider::GetBitmap( wxART_DELETE, wxART_OTHER, wxSize( 16, 16 ) );
		m_pToolBar->AddTool( wxID_DELETE, _("Edit_Delete"), deleteBitmap, _("Delete") );
		m_pToolBar->AddSeparator();

		wxBitmap optionsBitmap = wxArtProvider::GetBitmap( wxART_REPORT_VIEW, wxART_OTHER, wxSize( 16, 16 ) );
		m_pToolBar->AddTool( ID_OPEN_OPTIONS, _("Tools_Open_Options"), optionsBitmap, _("Open Options") );

#ifdef SET_EDIT_MODE
		m_pToolBar->AddSeparator();

		wxBitmap editModeBitmap( Create_Custom_Mode_xpm );// = wxArtProvider::GetBitmap( wxART_HELP_SETTINGS, wxART_OTHER, wxSize( 16, 16 ) );
		m_pToolBar->AddTool( ID_SET_EDIT_MODE, _("Tools_Set_Edit_Mode"), editModeBitmap, _("Set Edit Mode"), wxITEM_CHECK );
#endif

		// Create custom state control.
		m_pCustomStateControl = new CustomStateControl( m_pToolBar, wxID_ANY );
		m_pToolBar->AddControl( m_pCustomStateControl );
		m_pCustomStateControl->Hide();

		m_pToolBar->Realize();

		m_pToolBar->EnableTool( ID_RELOAD, false );
		m_pToolBar->EnableTool( ID_UNDO, false );
		m_pToolBar->EnableTool( ID_REDO, false );
		m_pToolBar->EnableTool( ID_COPY, false );
		m_pToolBar->EnableTool( ID_CUT, false );
		m_pToolBar->EnableTool( ID_PASTE, false );
		m_pToolBar->EnableTool( wxID_DELETE, false );

		m_pToolBar->Connect( wxEVT_COMMAND_TOOL_CLICKED, wxCommandEventHandler( GDTEditFrame::OnToolBarToolClicked ) );

		SetToolBar( m_pToolBar );

		// Create controls representation manager.
		m_pControlRepresentationManager = new GDTEditor::GDTControlRepresentationManager();

		// Create controls tree view.
		m_pControlsTreeView = CreateControlsTreeView();

		// Create controls properties.
		m_pControlsProperties = CreateControlsProperties();

		// Create controls global properties.
		m_pControlsGlobalProperties = CreateControlsGlobalProperties();

		// Create working area.
		m_pWorkingArea = CreateWorkingArea();

		// Set working area to tree view.
		m_pControlsTreeView->SetWorkingArea( m_pWorkingArea );

		// Set working area to properties.
		m_pControlsProperties->SetWorkingArea( m_pWorkingArea );

		// Set working area to global properties.
		m_pControlsGlobalProperties->SetWorkingArea( m_pWorkingArea );

		// Set working area to custom state control.
		m_pCustomStateControl->SetWorkingArea( m_pWorkingArea );

		// Set custom state control in working area.
		m_pWorkingArea->SetCustomStateControl( m_pCustomStateControl );

		// Add working area.
		m_AuiManager.AddPane( m_pWorkingArea, wxAuiPaneInfo().Name( _("Working_Area") ).CenterPane().PaneBorder( false ) );

		// Add tree control.
		m_AuiManager.AddPane( m_pControlsTreeView, wxAuiPaneInfo().Name( _("Controls_Tree") ).Caption( _( "Elements") ).
							  Left().Layer( 1 ).Position( 0 ).CloseButton( true ).Resizable( true ).PaneBorder( false ) );

		// Add controls properties control.
		m_AuiManager.AddPane( m_pControlsProperties, wxAuiPaneInfo().Name( _("Controls_Properties") ).Caption( _( "Properties") ).
							  Left().Layer( 1 ).Position( 1 ).CloseButton( true ).Resizable( true ).PaneBorder( false ) );

		// Add controls global properties control.
		m_AuiManager.AddPane( m_pControlsGlobalProperties, wxAuiPaneInfo().Name( _("Controls_Global_Properties") ).Caption( _( "Global Properties") ).
							  Bottom().Layer( 1 ).Position( 0 ).CloseButton( true ).Resizable( true ).PaneBorder( false ) );

		// Restore configuration data.
		RestoreConfigData();

		RestoreDockableControlsConfigData( m_ConfigData.m_strDockingControlsData );

		if( m_ConfigData.m_bShowMaximized )
		{
			Maximize();
		}
		else
		{
			SetPosition( m_ConfigData.m_MainFramePos );
			SetSize( m_ConfigData.m_MainFrameSize );
		}

		// Update view menu items.
		UpdateViewMenuItems();
	}
	catch( std::bad_alloc const& )
	{
		return;
	}

	m_AuiManager.Update();
}

GDTEditFrame::~GDTEditFrame()
{
	Disconnect( wxEVT_AUI_PANE_CLOSE, wxAuiManagerEventHandler( GDTEditFrame::OnPainClose ) );

	m_pToolBar->Disconnect( wxEVT_COMMAND_TOOL_CLICKED, wxCommandEventHandler( GDTEditFrame::OnToolBarToolClicked ) );

	m_AuiManager.UnInit();

	delete m_pWorkingArea;
	delete m_pControlsTreeView;
	delete m_pControlsProperties;
	delete m_pControlsGlobalProperties;
	delete m_pToolBar;
	// delete m_pCustomStateControl;
	delete m_pControlRepresentationManager;
}

// Enable or disable reload tool bar tool.
void GDTEditFrame::EnableReloadTool( bool a_bEnable )
{
	if( !m_pFileMenu || !m_pToolBar )
		return;

	if( m_pFileMenu->FindItem( ID_RELOAD ) )
		m_pFileMenu->Enable( ID_RELOAD, a_bEnable );

	m_pToolBar->EnableTool( ID_RELOAD, a_bEnable );
	m_pToolBar->Refresh();
}

// Enable or disable undo tool bar tool.
void GDTEditFrame::EnableUndoTool( bool a_bEnable )
{
	if( !m_pEditMenu || !m_pToolBar )
		return;

	m_pEditMenu->Enable( ID_UNDO, a_bEnable );

	m_pToolBar->EnableTool( ID_UNDO, a_bEnable );
	m_pToolBar->Refresh();
}

// Enable or disable redo tool bar tool.
void GDTEditFrame::EnableRedoTool( bool a_bEnable )
{
	if( !m_pEditMenu || !m_pToolBar )
		return;

	m_pEditMenu->Enable( ID_REDO, a_bEnable );

	m_pToolBar->EnableTool( ID_REDO, a_bEnable );
	m_pToolBar->Refresh();
}

// Enable or disable copy and cut tool bar tools.
void GDTEditFrame::EnableCopyCut( bool a_bEnable )
{
	if( !m_pEditMenu || !m_pToolBar )
		return;

	m_pEditMenu->Enable( ID_COPY, a_bEnable );
	m_pEditMenu->Enable( ID_CUT, a_bEnable );

	m_pToolBar->EnableTool( ID_COPY, a_bEnable );
	m_pToolBar->EnableTool( ID_CUT, a_bEnable );
	m_pToolBar->Refresh();
}

// Enable or disable paste tool bar tool.
void GDTEditFrame::EnablePaste( bool a_bEnable )
{
	if( !m_pEditMenu || !m_pToolBar )
		return;

	m_pEditMenu->Enable( ID_PASTE, a_bEnable );

	m_pToolBar->EnableTool( ID_PASTE, a_bEnable );
	m_pToolBar->Refresh();
}

// Enable or disable delete tool bar tool.
void GDTEditFrame::EnableDelete( bool a_bEnable )
{
	if( !m_pEditMenu || !m_pToolBar )
		return;

	m_pEditMenu->Enable( wxID_DELETE, a_bEnable );

	m_pToolBar->EnableTool( wxID_DELETE, a_bEnable );
	m_pToolBar->Refresh();
}

// Enable or disable delete and set custom state tool bar tools.
void GDTEditFrame::EnableDeleteAndSetCustomStateTools( bool a_bEnable )
{
	if( !m_pCustomMenu || !m_pToolBar )
		return;

	if( m_pCustomMenu->FindItem( ID_DELETE_CUSTOM_STATE ) )
	{
		m_pCustomMenu->Enable( ID_DELETE_CUSTOM_STATE, a_bEnable );
		m_pCustomMenu->Enable( ID_SET_CURRENT_CUSTOM_STATE, a_bEnable );
	}

	m_pToolBar->EnableTool( ID_DELETE_CUSTOM_STATE, a_bEnable );
	m_pToolBar->Refresh();
}

#ifdef RELOAD_CUSTOMS_TOOL
// Enable or disable reload customs menu item and tool bar tool.
void GDTEditFrame::EnableReloadCustoms( bool a_bEnable )
{
	if( !m_pCustomMenu || !m_pToolBar )
		return;

	if( m_pCustomMenu->FindItem( ID_RELOAD_CUSTOMS ) )
		m_pCustomMenu->Enable( ID_RELOAD_CUSTOMS, a_bEnable );

	m_pToolBar->EnableTool( ID_RELOAD_CUSTOMS, a_bEnable );
	m_pToolBar->Refresh();
}
#endif


// Returns working area window
GDTEditor::WorkingAreaWindow* GDTEditFrame::GetWorkingAreaWindow()
{
	return m_pWorkingArea;
}

// Open file based on command line data.
void GDTEditFrame::OpenFileFromCommandLine( const wxString &a_strPathFromCommandLine )
{
	if( m_pWorkingArea )
		m_pWorkingArea->OpenFileFromCommandLine( a_strPathFromCommandLine );
}

// Function to manipulate with custom states toolbar buttons.
void GDTEditFrame::SetCustomStateToolBarButton()
{
	if( !m_pToolBar || !m_pWorkingArea )
		return;

	// Uncheck all custom state tools.
	FromToolIDToBitmapsContIter_t it = m_FromToolIDToBitmapsCont.begin();
	FromToolIDToBitmapsContIter_t endIt = m_FromToolIDToBitmapsCont.end();
	for( ; it != endIt; ++it )
	{
		if( !(it->second.first) )
			continue;

		m_pToolBar->ToggleTool( it->first, false );
		m_pToolBar->SetToolNormalBitmap( it->first, *(it->second.first) );
	}

	// Check current custom state tool.
	int iCurrentID = m_pWorkingArea->GetCurrentCustomState() + ID_CUSTOM_STATE_START_TOOL;
	it = m_FromToolIDToBitmapsCont.find( iCurrentID );
	if( it != m_FromToolIDToBitmapsCont.end() )
	{
		m_pToolBar->ToggleTool( iCurrentID, true );
		if( it->second.second )
			m_pToolBar->SetToolNormalBitmap( iCurrentID, *(it->second.second) );
	}
}

void GDTEditFrame::SetCustomStateToolBarButtonsCount( int a_iCustomStatesCount )
{
	int iCurrentCountOfCustomStates = (int)(m_FromToolIDToBitmapsCont.size());
	if( iCurrentCountOfCustomStates < a_iCustomStatesCount )
	{
		// Add new toolbar buttons.
		for( int i = iCurrentCountOfCustomStates; i < a_iCustomStatesCount; ++i )
			AddCustomStateToolBarButton( i );
	}
	else if( iCurrentCountOfCustomStates > a_iCustomStatesCount )
	{
		// Delete existing toolbar buttons.
		for( int i = (iCurrentCountOfCustomStates - 1); i >= a_iCustomStatesCount; --i )
			DeleteCustomStateToolBarButton( i );
	}

	m_pToolBar->Refresh();

	SetCustomStateToolBarButton();
}

// Functions to set and get show states choosing control checker.
void GDTEditFrame::ShowStatesChoosingControl( bool a_bShowStatesChoosingControl )
{
	if( m_bShowStatesChoosingControl == a_bShowStatesChoosingControl )
		return;

	if( !m_pWorkingArea )
		return;

	m_bShowStatesChoosingControl = a_bShowStatesChoosingControl;

	if( !(m_pWorkingArea->GetInCreateCustomMode()) )
		return;

	if( m_bShowStatesChoosingControl )
	{
		// Delete all toolbar buttons of custom states.
		DeleteCustomStatesToolBarButtons();

		if( m_pCustomStateControl )
		{
			// Show custom states choosing control.
			m_pCustomStateControl->Show();
			m_pCustomStateControl->SetCustomStatesCount( m_pWorkingArea->GetCustomStatesCount() );
			m_pCustomStateControl->SetCurrentCustomState( m_pWorkingArea->GetCurrentCustomState() );
		}
	}
	else
	{
		// Hide custom states choosing control.
		if( m_pCustomStateControl )
			m_pCustomStateControl->Hide();

		// Create toolbar buttons for custom states.
		CreateCustomStateToolBarButtons();
	}
}

bool GDTEditFrame::GetShowStatesChoosingControlChicker()
{
	return m_bShowStatesChoosingControl;
}

// Unsets created custom object snap point tool.
void GDTEditFrame::UnsetSnapPoint()
{
	if( m_pWorkingArea )
		m_pWorkingArea->SetSnapPoint( false );

	if( m_pCustomMenu && m_pCustomMenu->FindItem( ID_SET_SNAP_POINT ) )
		m_pCustomMenu->Check( ID_SET_SNAP_POINT, false );

	if( m_pToolBar )
		m_pToolBar->ToggleTool( ID_SET_SNAP_POINT, false );
}

bool GDTEditFrame::ProcessEvent( wxEvent &a_Event )
{
	return wxFrame::ProcessEvent( a_Event );
}

void GDTEditFrame::OnEraseBackground( wxEraseEvent &WXUNUSED( a_Event ) )
{
}

void GDTEditFrame::OnSize( wxSizeEvent &WXUNUSED( a_Event ) )
{
	Refresh();
}

void GDTEditFrame::OnExit( wxCommandEvent &WXUNUSED( a_Event ) )
{
	Close( true );
}

void GDTEditFrame::OnNew( wxCommandEvent &a_Event )
{
	if( m_pWorkingArea )
		m_pWorkingArea->OnNew( a_Event );
}

void GDTEditFrame::OnOpen( wxCommandEvent &a_Event )
{
	if( m_pWorkingArea )
		m_pWorkingArea->OnOpen( a_Event );
}

void GDTEditFrame::OnSave( wxCommandEvent &a_Event )
{
	if( m_pWorkingArea )
		m_pWorkingArea->OnSave( a_Event );
}

void GDTEditFrame::OnSaveAs( wxCommandEvent &a_Event )
{
	if( m_pWorkingArea )
		m_pWorkingArea->OnSaveAs( a_Event );
}

void GDTEditFrame::OnReload( wxCommandEvent &a_Event )
{
	if( m_pWorkingArea )
		m_pWorkingArea->OnReload( a_Event );
}

void GDTEditFrame::OnUndo( wxCommandEvent &a_Event )
{
	if( m_pWorkingArea )
		m_pWorkingArea->OnUndo( a_Event );
}

void GDTEditFrame::OnRedo( wxCommandEvent &a_Event )
{
	if( m_pWorkingArea )
		m_pWorkingArea->OnRedo( a_Event );
}

void GDTEditFrame::OnCopy( wxCommandEvent &a_Event )
{
	if( m_pWorkingArea )
		m_pWorkingArea->OnCopy( a_Event );
}

void GDTEditFrame::OnCut( wxCommandEvent &a_Event )
{
	if( m_pWorkingArea )
		m_pWorkingArea->OnCut( a_Event );
}

void GDTEditFrame::OnPaste( wxCommandEvent &a_Event )
{
	if( m_pWorkingArea )
		m_pWorkingArea->OnPaste( a_Event );
}

void GDTEditFrame::OnDelete( wxCommandEvent &a_Event )
{
	if( m_pWorkingArea )
		m_pWorkingArea->OnDelete( a_Event );
}

void GDTEditFrame::OnOpenOptions( wxCommandEvent &a_Event )
{
	if( m_pWorkingArea )
		m_pWorkingArea->OnOpenOptions( a_Event );
}

void GDTEditFrame::OnSetEditMode( wxCommandEvent &WXUNUSED( a_Event ) )
{
	if( m_pWorkingArea )
		SetInCreateCustomControlsAndComponentsMode( !(m_pWorkingArea->GetInCreateCustomMode()) );
}

// void
// GDTEditFrame::OnZoomToFit( wxCommandEvent &a_Event )
// {
// 		if( m_pWorkingArea )
// 			m_pWorkingArea->OnZoomToFit( a_Event );
// }
//
// void
// GDTEditFrame::OnZoomIn( wxCommandEvent &a_Event )
// {
// 		if( m_pWorkingArea )
// 			m_pWorkingArea->OnZoomIn( a_Event );
// }
//
// void
// GDTEditFrame::OnZoomOut( wxCommandEvent &a_Event )
// {
// 		if( m_pWorkingArea )
// 			m_pWorkingArea->OnZoomOut( a_Event );
// }

void GDTEditFrame::OnOpenPanes( wxCommandEvent &WXUNUSED( a_Event ) )
{
	OpenDockableControl( _("Controls_Tree") );

	OpenDockableControl( _("Controls_Properties") );

	OpenDockableControl( _("Controls_Global_Properties") );
}

/*
void GDTEditFrame::OnOpenTreeView( wxCommandEvent &WXUNUSED( a_Event ) )
{
	OpenDockableControl( _("Controls_Tree") );
}

void GDTEditFrame::OnOpenProperties( wxCommandEvent &a_Event )
{
	OpenDockableControl( _("Controls_Properties") );
}

void GDTEditFrame::OnOpenGlobalProperties( wxCommandEvent &a_Event )
{
	OpenDockableControl( _("Controls_Global_Properties") );
}
*/

void GDTEditFrame::OnSetCurrentCustomState( wxCommandEvent &WXUNUSED( a_Event ) )
{
	if( !m_pWorkingArea )
		return;

	SetCustomStateDialog setCustStateDlg( this, wxID_ANY, _("Set current state"),
										  m_pWorkingArea->GetCustomStatesCount() );

	// Initialize dialog.
	setCustStateDlg.SetCurrentCustomState( m_pWorkingArea->GetCurrentCustomState() );

	// Get custom state and set it as current.
	if( setCustStateDlg.ShowModal() == wxID_OK )
	{
		int iCurrCustomState = setCustStateDlg.GetCurrentCustomState();
		if( (iCurrCustomState >= 0) && (iCurrCustomState < m_pWorkingArea->GetCustomStatesCount()) )
			m_pWorkingArea->CustomStateChanged( iCurrCustomState, false );
	}
}

void GDTEditFrame::OnInsertCustomState( wxCommandEvent &WXUNUSED( a_Event ) )
{
	if( m_pWorkingArea )
		m_pWorkingArea->CustomStateInserted();
}

void GDTEditFrame::OnAddCustomState( wxCommandEvent &WXUNUSED( a_Event ) )
{
	if( m_pWorkingArea )
		m_pWorkingArea->CustomStateAdded();
}

void GDTEditFrame::OnDeleteCustomState( wxCommandEvent &WXUNUSED( a_Event ) )
{
	if( m_pWorkingArea )
		m_pWorkingArea->CustomStateDeleted();
}

void GDTEditFrame::OnSetSnapPoint( wxCommandEvent &a_Event )
{
	bool bIsChecked = a_Event.IsChecked();

	if( m_pWorkingArea )
		m_pWorkingArea->SetSnapPoint( bIsChecked );

	if( m_pCustomMenu && m_pCustomMenu->FindItem( ID_SET_SNAP_POINT ) )
		m_pCustomMenu->Check( ID_SET_SNAP_POINT, bIsChecked );

	if( m_pToolBar )
		m_pToolBar->ToggleTool( ID_SET_SNAP_POINT, bIsChecked );
}

#ifdef RELOAD_CUSTOMS_TOOL
void GDTEditFrame::OnReloadCustomObjectsRepresentations( wxCommandEvent &WXUNUSED( a_Event ) )
{
	if( m_pWorkingArea )
		m_pWorkingArea->ReloadCustomObjectsRepresentations();
}
#endif

void GDTEditFrame::OnShowBoundaryBoxCustomState( wxCommandEvent &a_Event )
{
	bool bIsChecked = a_Event.IsChecked();

	if( m_pWorkingArea )
		m_pWorkingArea->ShowBoundaryBoxCustomState( bIsChecked );

	if( m_pCustomMenu && m_pCustomMenu->FindItem( ID_SHOW_BOUNDARY_BOX ) )
		m_pCustomMenu->Check( ID_SHOW_BOUNDARY_BOX, bIsChecked );

	if( m_pToolBar )
		m_pToolBar->ToggleTool( ID_SHOW_BOUNDARY_BOX, bIsChecked );
}

/*
// Function to process char hook event.
void GDTEditFrame::OnCharHook( wxKeyEvent &a_Event )
{
	// Continue char events processing.
	a_Event.Skip( true );

	if( m_pWorkingArea )
		m_pWorkingArea->OnCharHook( a_Event );
}
*/

ControlsTreeView* GDTEditFrame::CreateControlsTreeView()
{
	// Create tree view.
	ControlsTreeView *pTree = new ControlsTreeView( this, wxID_ANY, wxPoint( 0, 0 ), wxSize( 200, 250 ),
													wxTR_DEFAULT_STYLE | wxNO_FULL_REPAINT_ON_RESIZE |
													/*wxRESIZE_BORDER | */wxBORDER_RAISED | wxTR_HAS_BUTTONS );

	// Set controls representation manager.
	pTree->SetControlRepresentationManager( m_pControlRepresentationManager );

	// Create tree view items.
	pTree->CreateTreeViewItems();

	return pTree;
}

// Creates controls properties.
ControlsProperties* GDTEditFrame::CreateControlsProperties()
{
	// Create properties.
	ControlsProperties *pProperties = new ControlsProperties( this, wxID_ANY, ControlsProperties::no_prop,
															  wxPoint( 0, 0 ), wxSize( 200, 250 ),
															  wxTR_DEFAULT_STYLE | wxNO_FULL_REPAINT_ON_RESIZE |
															  /*wxRESIZE_BORDER | */wxBORDER_RAISED | wxWANTS_CHARS );

	pProperties->Initialize();

	return pProperties;
}

// Creates controls global properties.
ControlsGlobalProperties* GDTEditFrame::CreateControlsGlobalProperties()
{
	// Create properties.
	ControlsGlobalProperties *pGlobalProperties = new ControlsGlobalProperties( this, wxID_ANY, wxPoint( 0, 0 ), wxSize( 800, 200 ),
																				wxTR_DEFAULT_STYLE | wxNO_FULL_REPAINT_ON_RESIZE |
																				/*wxRESIZE_BORDER | */wxBORDER_RAISED | wxWANTS_CHARS );

	pGlobalProperties->Initialize();

	return pGlobalProperties;
}

GDTEditor::WorkingAreaWindow* GDTEditFrame::CreateWorkingArea()
{
	GDTEditor::WorkingAreaWindow *pWorkingArea = new GDTEditor::WorkingAreaWindow( this, wxID_ANY,
																				   wxPoint( 0, 0 ),
																				   wxSize( 150, 250 ),
																				   wxNO_BORDER | wxVSCROLL | wxHSCROLL );

	pWorkingArea->SetBackgroundColour( wxColour( 255, 255, 255 ) );

	// Set editable controls tree view.
	pWorkingArea->SetTreeView( m_pControlsTreeView );

	// Set editable objects properties.
	pWorkingArea->SetProperties( m_pControlsProperties );

	// Set editable objects global properties.
	pWorkingArea->SetGlobalProperties( m_pControlsGlobalProperties );

	// Reset working area.
	pWorkingArea->PreapereToWork();

	// Set controls representation manager.
	pWorkingArea->SetControlRepresentationManager( m_pControlRepresentationManager );

	// Set in normal mode.
	pWorkingArea->SetInCreateCustomMode( false );

	return pWorkingArea;
}

// Closing function.
void GDTEditFrame::OnClose( wxCloseEvent &a_Event )
{
	if( !m_pWorkingArea )
		return;

	// Unset control editing.
	m_pWorkingArea->UnsetEditModeFromControl();

	// Check if application has unsaved custom object revert to create custom object mode.
	if( !(m_pWorkingArea->GetInCreateCustomMode()) && m_pWorkingArea->IsCustomObjectReadyToSave() )
		SetInCreateCustomControlsAndComponentsMode( true );

	// In first will be saved custom object if it is exists, and then GDT.
	if( m_pWorkingArea->GetInCreateCustomMode() )
	{
		// Save custom control or component and revert to standard mode.
		if( m_pWorkingArea->GetSavingCheckerOfCustomControl() )
		{
			switch( m_pWorkingArea->OpenSaveQuestionDialog() )
			{
			case wxID_YES:
				{
					wxCommandEvent evt;
					m_pWorkingArea->OnSave( evt );
				}
				break;

			case wxID_NO:
				break;

			case wxID_CANCEL:
				// a_Event.Skip( false );
				return;

			default:
				break;
			}
		}

		// Revet to standard mode.
		SetInCreateCustomControlsAndComponentsMode( false );
	}

	// Get saving state.
	if( m_pWorkingArea->GetSavingChecker() )
	{
		switch( m_pWorkingArea->OpenSaveQuestionDialog() )
		{
		case wxID_YES:
			{
				wxCommandEvent evt;
				m_pWorkingArea->OnSave( evt );
				if( !m_pWorkingArea->IsSaveSucceeded() )
				{
					// a_Event.Skip( false );
					return;
				}
			}
			break;

		case wxID_NO:
			break;

		case wxID_CANCEL:
			// a_Event.Skip( false );
			return;

		default:
			break;
		}
	}

	// Save configuration data.
	SaveConfigData();

	a_Event.Skip();
}

// Open dockable control.
void GDTEditFrame::OpenDockableControl( const wxString &a_strControlName )
{
	// Get pane info.
	wxAuiPaneInfo auiPaneInfo = m_AuiManager.GetPane( a_strControlName );

	// If pane is closed open it.
	if( !(auiPaneInfo.IsShown()) )
	{
		auiPaneInfo.Show( true );
		m_AuiManager.RestorePane( auiPaneInfo );
		m_AuiManager.Update();
	}

	m_AuiManager.RestorePane( auiPaneInfo );
	m_AuiManager.Update();

	UpdateViewMenuItems();
}

// Functions to save and restore configuration data.
void GDTEditFrame::SaveConfigData()
{
	std::string strConfgData;

	std::stringstream ssData;

	// Save main frame data.
	ssData << open_main_frame;
	if( IsMaximized() )
		ssData << "Maximized";
	else
		ssData << GetPosition().x << SEPARATOR_OF_CONFIG_DATA << GetPosition().y << SEPARATOR_OF_CONFIG_DATA
			   << GetSize().GetWidth() << SEPARATOR_OF_CONFIG_DATA << GetSize().GetHeight();
	ssData << close_main_frame << std::endl;

	// Save docking controls data.
	ssData << open_aui_perspectives;
	ssData << GDTEditor::g_wxStr2stdStr( m_AuiManager.SavePerspective() );
	ssData << close_aui_perspectives << std::endl;

	strConfgData = ssData.str();

	if( m_pWorkingArea )
	{
		std::string strSaveData;

		// Save options data.
		m_pWorkingArea->SaveOptionsData( strSaveData );
		strConfgData += strSaveData;

		// Save current directory.
		m_pWorkingArea->SaveCurrentDirectory( strSaveData );
		strConfgData += strSaveData;
	}

	// Save show states choosing control checker.
	std::stringstream ssShowStatesChoosingControl;

	// Save current directory.
	ssShowStatesChoosingControl << open_show_states_choosing_control
								<< (m_bShowStatesChoosingControl ? "true" : "false" )
								<< close_show_states_choosing_control << std::endl;
	strConfgData += ssShowStatesChoosingControl.str();

	// Save data in file.
/*
	std::ofstream fileOut( "config_data_file.cdf" );
	if( !fileOut.is_open() )
		return;

	fileOut << strConfgData;
	fileOut.close();
*/
	wxConfigBase *pConfig = wxConfigBase::Get();
	if( pConfig )
		pConfig->Write( _("configuration_data"), GDTEditor::g_stdStr2wxStr( strConfgData ) );
}

void GDTEditFrame::RestoreConfigData()
{
	std::string strConfigData;

	// Load data from file.
/*
	std::ifstream fileIn( "config_data_file.cdf" );
	if( !fileIn.is_open() )
		return;

	std::stringstream strFileBuff;
	strFileBuff << fileIn.rdbuf();
	fileIn.close();
	strConfigData = strFileBuff.str();
*/
	wxConfigBase *pConfig = wxConfigBase::Get();
	if( pConfig )
		strConfigData = GDTEditor::g_wxStr2stdStr( pConfig->Read( _("configuration_data"), GDT_EMPTY_WX_STRING ) );

	std::string strData;

	// Restore main frame data.
	GDTEditor::g_getSubString( strConfigData, open_main_frame, close_main_frame, 0, strData );
	m_ConfigData.m_bShowMaximized = (strData == "Maximized");
	if( !(m_ConfigData.m_bShowMaximized) )
	{
		// Get coordinates and size data.
		GDTEditor::SubStringsCont_t subDataCont;
		GDTEditor::g_separateStringToSubStrings( strData, subDataCont, SEPARATOR_OF_CONFIG_DATA );

		if( subDataCont.size() == 4 )
		{
			// Set position.
			int iX;
			int iY;
			if( GDTEditor::WorkingAreaWindow::ConvertStringToInteger( subDataCont[0], iX ) &&
				GDTEditor::WorkingAreaWindow::ConvertStringToInteger( subDataCont[1], iY ) )
			{
				m_ConfigData.m_MainFramePos = wxPoint( iX, iY );
			}

			// Set size.
			int iWidth;
			int iHeight;
			if( GDTEditor::WorkingAreaWindow::ConvertStringToInteger( subDataCont[2], iWidth ) &&
				GDTEditor::WorkingAreaWindow::ConvertStringToInteger( subDataCont[3], iHeight ) )
			{
				m_ConfigData.m_MainFrameSize = wxSize( iWidth, iHeight );
			}
		}
	}

	// Restore data of controls.
	GDTEditor::g_getSubString( strConfigData, open_aui_perspectives,
							   close_aui_perspectives, 0,
							   m_ConfigData.m_strDockingControlsData );

	if( m_pWorkingArea )
	{
		// Restore options data.
		m_pWorkingArea->RestoreOptionsData( strConfigData );

		// Restore current directory.
		m_pWorkingArea->RestoreCurrentDirectory( strConfigData );
	}

	// Set show states choosing control checker.
	std::string strShowControl;
	GDTEditor::g_getSubString( strConfigData, open_show_states_choosing_control, close_show_states_choosing_control, 0, strShowControl );
	ShowStatesChoosingControl( strShowControl == "true" );
}

// Pane close event.
void GDTEditFrame::OnPainClose( wxAuiManagerEvent &a_Event )
{
	if( (a_Event.GetPane() == &(m_AuiManager.GetPane( _("Controls_Tree") ))) ||
		(a_Event.GetPane() == &(m_AuiManager.GetPane( _("Controls_Properties") ))) ||
		(a_Event.GetPane() == &(m_AuiManager.GetPane( _("Controls_Global_Properties") ))) )
	{
		UpdateViewMenuItem( ID_ON_OPEN_PANES );
	}
/*
	if( a_Event.GetPane() == &(m_AuiManager.GetPane( _("Controls_Tree") )) )
		UpdateViewMenuItem( ID_ON_OPEN_TREE_VIEW );
	else if( a_Event.GetPane() == &(m_AuiManager.GetPane( _("Controls_Properties") )) )
		UpdateViewMenuItem( ID_ON_OPEN_PROPERTIES );
	else if( a_Event.GetPane() == &(m_AuiManager.GetPane( _("Controls_Global_Properties") )) )
		UpdateViewMenuItem( ID_ON_OPEN_GLOBAL_PROPERTIES );
*/

	a_Event.Skip();
}

// Restore dockable control configuration data.
void GDTEditFrame::RestoreDockableControlsConfigData( const std::string &a_strConfigData )
{
	if( a_strConfigData.empty() )
		return;

	// Restore pain info.
	m_AuiManager.LoadPerspective( GDTEditor::g_stdStr2wxStr( a_strConfigData ) );
	m_AuiManager.Update();
}

// Update view menu items.
void GDTEditFrame::UpdateViewMenuItems()
{
	bool bEnable = (!(m_AuiManager.GetPane( _("Controls_Tree") ).IsShown()) ||
					!(m_AuiManager.GetPane( _("Controls_Properties") ).IsShown()) ||
					!(m_AuiManager.GetPane( _("Controls_Global_Properties") ).IsShown()) );
	{
		UpdateViewMenuItem( ID_ON_OPEN_PANES, bEnable );
	}
/*
	// Update menu item for tree view control.
	UpdateViewMenuItem( ID_ON_OPEN_TREE_VIEW,
						!(m_AuiManager.GetPane( _("Controls_Tree") ).IsShown()) );

	// Update menu item for properties control.
	UpdateViewMenuItem( ID_ON_OPEN_PROPERTIES,
						!(m_AuiManager.GetPane( _("Controls_Properties") ).IsShown()) );

	// Update menu item for properties control.
	UpdateViewMenuItem( ID_ON_OPEN_GLOBAL_PROPERTIES,
						!(m_AuiManager.GetPane( _("Controls_Global_Properties") ).IsShown()) );
*/
}

// Update view menu item.
void GDTEditFrame::UpdateViewMenuItem( Events_IDs a_EventID, bool a_bEnable )
{
	if( m_pViewMenu )
		m_pViewMenu->Enable( a_EventID, a_bEnable );
}

// Set or unset from create custom controls and components mode.
void GDTEditFrame::SetInCreateCustomControlsAndComponentsMode( bool a_bModeChecker )
{
#ifndef SET_EDIT_MODE
	return;
#endif

	if( !m_pWorkingArea || !m_pMenuBar || !m_pFileMenu ||
		!m_pCustomMenu || !m_pToolsMenu || !m_pToolBar )
	{
		return;
	}

	// Check state of custom controls and components creating mode.
	if( a_bModeChecker )
	{
		// Revet to appropriate mode.
		m_pWorkingArea->SetInCreateCustomMode( true );

		// Remove unusable items from menu bar.
		m_pFileMenu->Enable( wxID_OPEN, false );
		m_pFileMenu->Enable( ID_RELOAD, false );
		m_pFileMenu->SetLabel( wxID_NEW, _("New custom object\tCtrl+N") );
		m_pFileMenu->SetHelpString( wxID_NEW, _("Creates a new area for custom object.") );
		m_pFileMenu->SetLabel( wxID_SAVE, _("Save custom object\tCtrl+S") );
		m_pFileMenu->SetHelpString( wxID_SAVE, _("Saves the current custom object.") );
		m_pFileMenu->SetLabel( wxID_SAVEAS, _("Save custom object As...") );
		m_pFileMenu->SetHelpString( wxID_SAVEAS, _("Saves the current custom object with a new name.") );

		// Add custom menu.
		m_pMenuBar->Append( m_pCustomMenu, _("Custom") );
		// m_pMenuBar->Refresh();

		// Remove unusable buttons from toolbar.
		m_pToolBar->EnableTool( wxID_OPEN, false );
		m_pToolBar->EnableTool( ID_RELOAD, false );
		m_pToolBar->SetToolShortHelp( wxID_NEW, _("New custom object") );
		m_pToolBar->SetToolShortHelp( wxID_SAVE, _("Save custom object") );
		m_pToolBar->SetToolShortHelp( wxID_SAVEAS, _("Save custom object As...") );

		// Add tools to manipulate with custom states.
		wxBitmap showBoundaryBoxBitmap( Show_Boundary_Box_xpm );
		m_pToolBar->InsertTool( m_pToolBar->GetToolsCount() - 1, ID_SHOW_BOUNDARY_BOX,
								showBoundaryBoxBitmap, wxNullBitmap, true, GDT_NULL,
								_("Show boundary box of created custom object") );
		wxBitmap setSnapPointBitmap( Set_Snap_Point_xpm );
		m_pToolBar->InsertTool( m_pToolBar->GetToolsCount() - 1, ID_SET_SNAP_POINT,
								setSnapPointBitmap, wxNullBitmap, true, GDT_NULL,
								_("Set snap point") );
#ifdef RELOAD_CUSTOMS_TOOL
		wxBitmap reloadCustomsBitmap( Reload_Customs_xpm );
		m_pToolBar->InsertTool( m_pToolBar->GetToolsCount() - 1, ID_RELOAD_CUSTOMS,
								reloadCustomsBitmap, wxNullBitmap, false, GDT_NULL,
								_("Reload representations for custom objects") );
#endif
		wxBitmap insertStateBitmap( Insert_State_xpm );
		m_pToolBar->InsertTool( m_pToolBar->GetToolsCount() - 1, ID_INSERT_CUSTOM_STATE,
								insertStateBitmap, wxNullBitmap, false, GDT_NULL,
								_("Insert new state before current") );
		wxBitmap addStateBitmap( Add_State_xpm );
		m_pToolBar->InsertTool( m_pToolBar->GetToolsCount() - 1, ID_ADD_CUSTOM_STATE,
								addStateBitmap, wxNullBitmap, false, GDT_NULL,
								_("Add new state to the end of states") );
		wxBitmap deleteStateBitmap( Delete_State_xpm );
		m_pToolBar->InsertTool( m_pToolBar->GetToolsCount() - 1, ID_DELETE_CUSTOM_STATE,
								deleteStateBitmap, wxNullBitmap, false, GDT_NULL,
								_("Delete current state") );

		if( m_bShowStatesChoosingControl )
		{
			if( m_pCustomStateControl )
			{
				m_pCustomStateControl->Show();
				m_pCustomStateControl->SetCustomStatesCount( m_pWorkingArea->GetCustomStatesCount() );
				m_pCustomStateControl->SetCurrentCustomState( m_pWorkingArea->GetCurrentCustomState() );
			}
		}
		else
		{
			// Function to create toolbar button for custom states.
			CreateCustomStateToolBarButtons();
		}
		EnableDeleteAndSetCustomStateTools( m_pWorkingArea->GetCustomStatesCount() > 1 );
#ifdef RELOAD_CUSTOMS_TOOL
		EnableReloadCustoms( m_bReloadCustomsStateEnable );
#endif

		m_pToolBar->Realize();
	}
	else
	{
		// Add removed items to menu bar.
		m_pFileMenu->Enable( wxID_OPEN, true );
		m_pFileMenu->Enable( ID_RELOAD, true );
		m_pFileMenu->SetLabel( wxID_NEW, _("New\tCtrl+N") );
		m_pFileMenu->SetHelpString( wxID_NEW, _("Creates a new document.") );
		m_pFileMenu->SetLabel( wxID_SAVE, _("Save\tCtrl+S") );
		m_pFileMenu->SetHelpString( wxID_SAVE, _("Saves the active document.") );
		m_pFileMenu->SetLabel( wxID_SAVEAS, _("Save As...") );
		m_pFileMenu->SetHelpString( wxID_SAVEAS, _("Saves the active document with a new name.") );

#ifdef RELOAD_CUSTOMS_TOOL
		// Save reload customs menu item and tool bar tool state.
		if( m_pCustomMenu )
			m_bReloadCustomsStateEnable = m_pCustomMenu->IsEnabled( ID_RELOAD_CUSTOMS );
#endif

		// Delete custom menu.
		/*m_pCustomMenu = */m_pMenuBar->Remove( 4 );
		// m_pMenuBar->Refresh();

		// Remove tools which are work with custom states.
		m_pToolBar->DeleteTool( ID_SHOW_BOUNDARY_BOX );
#ifdef RELOAD_CUSTOMS_TOOL
		m_pToolBar->DeleteTool( ID_RELOAD_CUSTOMS );
#endif
		m_pToolBar->DeleteTool( ID_SET_SNAP_POINT );
		m_pToolBar->DeleteTool( ID_INSERT_CUSTOM_STATE );
		m_pToolBar->DeleteTool( ID_ADD_CUSTOM_STATE );
		m_pToolBar->DeleteTool( ID_DELETE_CUSTOM_STATE );
		if( m_bShowStatesChoosingControl )
		{
			if( m_pCustomStateControl )
			{
				// m_pToolBar->AddControl( m_pCustomStateControl );

				m_pCustomStateControl->Hide();
			}
		}
		else
		{
			// Function to delete toolbar buttons of custom states.
			DeleteCustomStatesToolBarButtons();
		}

		// Add removed buttons to toolbar.
		m_pToolBar->EnableTool( wxID_OPEN, true );
		m_pToolBar->EnableTool( ID_RELOAD, true );
		m_pToolBar->SetToolShortHelp( wxID_NEW, _("New") );
		m_pToolBar->SetToolShortHelp( wxID_SAVE, _("Save") );
		m_pToolBar->SetToolShortHelp( wxID_SAVEAS, _("Save As...") );

		m_pToolBar->Realize();

		// Revet to appropriate mode.
		m_pWorkingArea->SetInCreateCustomMode( false );
	}

	// Change checked state of menu item and toolbar tool.
	m_pToolsMenu->Check( ID_SET_EDIT_MODE, a_bModeChecker );
	m_pToolBar->ToggleTool( ID_SET_EDIT_MODE, a_bModeChecker );
}

// Function to process toolbar tool clicking.
void GDTEditFrame::OnToolBarToolClicked( wxCommandEvent &a_Event )
{
	if( g_pGDTFrame && g_pGDTFrame->m_pWorkingArea )
	{
		int iID = a_Event.GetId();

		// Check if user clicked on some other custom state.
		if( (iID >= ID_CUSTOM_STATE_START_TOOL) &&
			(iID < (ID_CUSTOM_STATE_START_TOOL +
					g_pGDTFrame->m_pWorkingArea->GetCustomStatesCount())) )
		{
			g_pGDTFrame->m_pWorkingArea->CustomStateChanged( iID - ID_CUSTOM_STATE_START_TOOL, true );
			g_pGDTFrame->SetCustomStateToolBarButton();
		}
	}

	a_Event.Skip();
}

// Function to add new toolbar button for custom state.
void GDTEditFrame::AddCustomStateToolBarButton( int a_iCustomState )
{
	try
	{
		std::ostringstream outputStream;
		outputStream << a_iCustomState;
		wxString strText = GDTEditor::g_stdStr2wxStr( outputStream.str() );
		wxPoint textDrawPoint = CalculateTextDrawingCoords( strText );

		// Create bitmaps for both states.
		wxBitmap *pNormalBmp = new wxBitmap( BITMAP_SIZE_WIDTH, BITMAP_SIZE_HEIGHT );
		wxMemoryDC memDCNormBmp;
		memDCNormBmp.SelectObject( *pNormalBmp );
		memDCNormBmp.SetBackground( wxBrush( wxColor( 240, 190, 65 ) ) );
		memDCNormBmp.Clear();
		memDCNormBmp.SetTextBackground( wxColor( 240, 190, 65 ) );
		memDCNormBmp.SetTextForeground( wxColor( 0, 0, 0 ) );
		memDCNormBmp.DrawText( strText, textDrawPoint );
		memDCNormBmp.SelectObject( wxNullBitmap );

		wxBitmap *pCheckedBmp = new wxBitmap( BITMAP_SIZE_WIDTH, BITMAP_SIZE_HEIGHT );
		wxMemoryDC memDCCheckBmp;
		memDCCheckBmp.SelectObject( *pCheckedBmp );
		memDCCheckBmp.SetBackground( wxBrush( wxColor( 240, 240, 175 ) ) );
		memDCCheckBmp.Clear();
		memDCCheckBmp.SetTextBackground( wxColor( 240, 240, 175 ) );
		memDCCheckBmp.SetTextForeground( wxColor( 0, 0, 0 ) );
		memDCCheckBmp.DrawText( strText, textDrawPoint );
		memDCCheckBmp.SelectObject( wxNullBitmap );

		// Add new toolbar tool.
		wxString strHelp = _("Check to set in state ");
		strHelp += strText;
		m_pToolBar->InsertTool( m_pToolBar->GetToolsCount() - 1, ID_CUSTOM_STATE_START_TOOL + a_iCustomState,
								*pNormalBmp, wxNullBitmap, true, GDT_NULL, strHelp );

		// Add bitmaps to container.
		m_FromToolIDToBitmapsCont.insert( std::make_pair( ID_CUSTOM_STATE_START_TOOL + a_iCustomState, std::make_pair( pNormalBmp, pCheckedBmp ) ) );
	}
	catch( std::bad_alloc const& )
	{
	}
}

// Function to delete toolbar button of custom state.
void GDTEditFrame::DeleteCustomStateToolBarButton( int a_iCustomState )
{
	int iCurrentID = a_iCustomState + ID_CUSTOM_STATE_START_TOOL;
	FromToolIDToBitmapsContIter_t it = m_FromToolIDToBitmapsCont.find( iCurrentID );
	if( it != m_FromToolIDToBitmapsCont.end() )
	{
		m_pToolBar->RemoveTool( it->first );

		delete it->second.first;
		it->second.first = GDT_NULL;
		delete it->second.second;
		it->second.second = GDT_NULL;

		m_FromToolIDToBitmapsCont.erase( it->first );
	}
}

// Function to create toolbar button for custom states.
void GDTEditFrame::CreateCustomStateToolBarButtons()
{
	if( !m_pWorkingArea )
		return;

	// Destroy bitmaps from container.
	std::for_each( m_FromToolIDToBitmapsCont.begin(),
				   m_FromToolIDToBitmapsCont.end(),
				   DestroyToolsBitmaps );
	m_FromToolIDToBitmapsCont.clear();

	// For all custom states create bitmaps and toolbar buttons.
	for( int i = 0; i < m_pWorkingArea->GetCustomStatesCount(); ++i )
		AddCustomStateToolBarButton( i );

	SetCustomStateToolBarButton();
}

// Function to delete toolbar buttons of custom states.
void GDTEditFrame::DeleteCustomStatesToolBarButtons()
{
	if( !m_pWorkingArea )
		return;

	// Remove tools from toolbar.
	for( int i = m_pWorkingArea->GetCustomStatesCount() - 1; i >= 0; --i )
		m_pToolBar->RemoveTool( ID_CUSTOM_STATE_START_TOOL + i );

	// Destroy bitmaps from container.
	std::for_each( m_FromToolIDToBitmapsCont.begin(),
				   m_FromToolIDToBitmapsCont.end(),
				   DestroyToolsBitmaps );
	m_FromToolIDToBitmapsCont.clear();
}

// Calculate drawing coordinates of custom states texts in toolbar tools.
wxPoint GDTEditFrame::CalculateTextDrawingCoords( const wxString &a_strText )
{
	wxPoint retPoint( 0, 0 );

	if( !m_pToolBar )
		return retPoint;

	// Get current text size.
	wxClientDC clientDC( m_pToolBar );
	int iTextWidth = 0;
	int iTextHeight = 0;
	clientDC.GetTextExtent( a_strText, &iTextWidth, &iTextHeight );

	// Calculate drawing point.
	int iCoordX = BITMAP_SIZE_WIDTH - iTextWidth;
	if( iCoordX > 0 )
		iCoordX /= 2;
	else
		iCoordX = 0;
	int iCoordY = BITMAP_SIZE_HEIGHT - iTextHeight;
	if( iCoordY > 0 )
		iCoordY /= 2;
	else
		iCoordY = 0;

#ifndef __WINDOWS__
	if( (iCoordX != 0) && (a_strText.size() > 1) )
		iCoordX -= 2;
	iCoordY = -4;
#endif

	retPoint = wxPoint( iCoordX, iCoordY );

	return retPoint;
}
