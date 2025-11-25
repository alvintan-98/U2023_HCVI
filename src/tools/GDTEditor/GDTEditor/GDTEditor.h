#pragma once

#include "wx/app.h"
#include "wx/spinctrl.h"
//#include "wx/clipbrd.h"
#include "wx/dataobj.h"
#include "wx/dcclient.h"
#include "wx/bmpbuttn.h"
#include "wx/menu.h"
#include "wx/toolbar.h"
#include "wx/statusbr.h"
#include "wx/msgdlg.h"
#include "wx/textdlg.h"

#include "wx/wx.h"
#include "wx/aui/aui.h"

#include "WorkingAreaWindow.h"
#include "ControlsTreeView.h"
#include "ControlsProperties.h"
#include "ControlsGlobalProperties.h"

class CustomStateControl;

class GDTEditApp : public wxApp
{
public:
	GDTEditApp();

private:
	bool OnInit();

	int FilterEvent( wxEvent &a_Event );

private:
	// Convert coordinates to working area.
	void SetConvertedCoordsInEvent( wxControl *a_pControl,
									wxMouseEvent &a_Event ) const;

private:
	GDTEditor::WorkingAreaWindow *m_pWorkingAreaWindow;
};

class GDTEditFrame : public wxFrame
{
	typedef std::map< int, std::pair<wxBitmap*, wxBitmap*> > FromToolIDToBitmapsCont_t;
	typedef FromToolIDToBitmapsCont_t::iterator FromToolIDToBitmapsContIter_t;
	typedef FromToolIDToBitmapsCont_t::const_iterator FromToolIDToBitmapsContConstIter_t;

	typedef struct ConfigurationData_s
	{
		ConfigurationData_s( bool a_bShowMaximized,
							 const wxPoint &a_MainFramePos,
							 const wxSize &a_MainFrameSize,
							 const std::string &a_strDockingControlsData )
		: m_bShowMaximized( a_bShowMaximized )
		, m_MainFramePos( a_MainFramePos )
		, m_MainFrameSize( a_MainFrameSize )
		, m_strDockingControlsData( a_strDockingControlsData )
		{
		}

		// Show main frame maximized checker.
		bool m_bShowMaximized;
		// Position of main frame.
		wxPoint m_MainFramePos;
		// Size of main frame.
		wxSize m_MainFrameSize;
		// Docking controls data.
		std::string m_strDockingControlsData;
	} ConfigurationData_t;

	enum Events_IDs
	{
		ID_ON_OPEN_PANES = wxID_HIGHEST + 20,
		ID_ON_OPEN_TREE_VIEW,
		ID_ON_OPEN_PROPERTIES,
		ID_ON_OPEN_GLOBAL_PROPERTIES,
		ID_ON_OPEN_FILE_TOOL_BAR,
		ID_ON_OPEN_EDIT_TOOL_BAR,
		ID_ON_OPEN_TOOLS_TOOL_BAR,
		ID_ON_OPEN_ZOOM_TOOL_BAR,
		ID_UNDO,
		ID_REDO,
		ID_COPY,
		ID_CUT,
		ID_PASTE,
		ID_RELOAD,
		ID_OPEN_OPTIONS,
		ID_SET_EDIT_MODE,
		ID_SET_CURRENT_CUSTOM_STATE,
		ID_INSERT_CUSTOM_STATE,
		ID_ADD_CUSTOM_STATE,
		ID_DELETE_CUSTOM_STATE,
		ID_SET_SNAP_POINT,
#ifdef RELOAD_CUSTOMS_TOOL
		ID_RELOAD_CUSTOMS,
#endif
		ID_SHOW_BOUNDARY_BOX,
		ID_CUSTOM_STATE_START_TOOL
	};

	static void DestroyToolsBitmaps( std::pair< int, std::pair<wxBitmap*, wxBitmap*> > a_Data )
	{
		delete a_Data.second.first;
		a_Data.second.first = GDT_NULL;
		delete a_Data.second.second;
		a_Data.second.second = GDT_NULL;
	}

public:
	GDTEditFrame( wxWindow *a_pParent,
		wxWindowID a_WinID,
		const wxString &a_strTitle,
		const wxPoint &a_Pos = wxDefaultPosition,
		const wxSize &a_Size = wxDefaultSize,
		signed int a_Style = wxDEFAULT_FRAME_STYLE |
					   wxSUNKEN_BORDER |
					   wxNO_FULL_REPAINT_ON_RESIZE );

	~GDTEditFrame();

	DECLARE_EVENT_TABLE()

public:
	// Enable or disable reload tool bar tool.
	void EnableReloadTool( bool a_bEnable );
	// Enable or disable undo tool bar tool.
	void EnableUndoTool( bool a_bEnable );
	// Enable or disable redo tool bar tool.
	void EnableRedoTool( bool a_bEnable );
	// Enable or disable copy and cut tool bar tools.
	void EnableCopyCut( bool a_bEnable );
	// Enable or disable paste tool bar tool.
	void EnablePaste( bool a_bEnable );
	// Enable or disable delete tool bar tool.
	void EnableDelete( bool a_bEnable );
	// Enable or disable delete and set custom state tool bar tools.
	void EnableDeleteAndSetCustomStateTools( bool a_bEnable );
#ifdef RELOAD_CUSTOMS_TOOL
	// Enable or disable reload customs menu item and tool bar tool.
	void EnableReloadCustoms( bool a_bEnable );
#endif

	// Uncheck bounding box show items.
	void UncheckBoundingBoxShowItems();

	// Returns working area window
	GDTEditor::WorkingAreaWindow* GetWorkingAreaWindow();

	// Open file based on command line data.
	void OpenFileFromCommandLine( const wxString &a_strPathFromCommandLine );

	// Function to manipulate with custom states toolbar buttons.
	void SetCustomStateToolBarButton();
	void SetCustomStateToolBarButtonsCount( int a_iCustomStatesCount );

	// Functions to set and get show states choosing control checker.
	void ShowStatesChoosingControl( bool a_bShowStatesChoosingControl );
	bool GetShowStatesChoosingControlChicker();

	// Unsets created custom object snap point tool.
	void UnsetSnapPoint();

private:
	virtual bool ProcessEvent( wxEvent &a_Event );

	void OnEraseBackground( wxEraseEvent &a_Event );
	void OnSize( wxSizeEvent &a_Event );

	void OnExit( wxCommandEvent &a_Event );

	void OnNew( wxCommandEvent &a_Event );
	void OnOpen( wxCommandEvent &a_Event );
	void OnSave( wxCommandEvent &a_Event );
	void OnSaveAs( wxCommandEvent &a_Event );
	void OnReload( wxCommandEvent &a_Event );
	void OnUndo( wxCommandEvent &a_Event );
	void OnRedo( wxCommandEvent &a_Event );
	void OnCopy( wxCommandEvent &a_Event );
	void OnCut( wxCommandEvent &a_Event );
	void OnPaste( wxCommandEvent &a_Event );
	void OnDelete( wxCommandEvent &a_Event );
	void OnOpenOptions( wxCommandEvent &a_Event );
	void OnSetEditMode( wxCommandEvent &a_Event );
// 	void OnZoomToFit( wxCommandEvent &a_Event );
// 	void OnZoomIn( wxCommandEvent &a_Event );
// 	void OnZoomOut( wxCommandEvent &a_Event );

	void OnOpenPanes( wxCommandEvent &a_Event );
/*
	void OnOpenTreeView( wxCommandEvent &a_Event );
	void OnOpenProperties( wxCommandEvent &a_Event );
	void OnOpenGlobalProperties( wxCommandEvent &a_Event );
*/

	void OnSetCurrentCustomState( wxCommandEvent &a_Event );
	void OnInsertCustomState( wxCommandEvent &a_Event );
	void OnAddCustomState( wxCommandEvent &a_Event );
	void OnDeleteCustomState( wxCommandEvent &a_Event );
	void OnSetSnapPoint( wxCommandEvent &a_Event );
#ifdef RELOAD_CUSTOMS_TOOL
	void OnReloadCustomObjectsRepresentations( wxCommandEvent &a_Event );
#endif
	void OnShowBoundaryBoxCustomState( wxCommandEvent &a_Event );

/*
	// Function to process char hook event.
	void OnCharHook( wxKeyEvent &a_Event );
*/

	// Creates controls tree view.
	ControlsTreeView* CreateControlsTreeView();

	// Creates controls properties.
	ControlsProperties* CreateControlsProperties();

	// Creates controls global properties.
	ControlsGlobalProperties* CreateControlsGlobalProperties();

	// Create working area.
	GDTEditor::WorkingAreaWindow* CreateWorkingArea();

	// Closing function.
	void OnClose( wxCloseEvent &a_Event );

	// Open dockable control.
	void OpenDockableControl( const wxString &a_strControlName );

	// Functions to save and restore configuration data.
	void SaveConfigData();
	void RestoreConfigData();

	// Restore dockable control configuration data.
	void RestoreDockableControlsConfigData( const std::string &a_strConfigData );

	// Pane close event.
	void OnPainClose( wxAuiManagerEvent &a_Event );

	// Update view menu items.
	void UpdateViewMenuItems();

	// Update view menu item.
	void UpdateViewMenuItem( Events_IDs a_EventID, bool a_bEnable = true );

	// Set or unset from create custom controls and components mode.
	void SetInCreateCustomControlsAndComponentsMode( bool a_bModeChecker );

	// Function to process toolbar tool clicking.
	void OnToolBarToolClicked( wxCommandEvent &a_Event );

	// Function to add new toolbar button for custom state.
	void AddCustomStateToolBarButton( int a_iCustomState );

	// Function to delete toolbar button of custom state.
	void DeleteCustomStateToolBarButton( int a_iCustomState );

	// Function to create toolbar button for custom states.
	void CreateCustomStateToolBarButtons();

	// Function to delete toolbar buttons of custom states.
	void DeleteCustomStatesToolBarButtons();

	// Calculate drawing coordinates of custom states texts in toolbar tools.
	wxPoint CalculateTextDrawingCoords( const wxString &a_strText );

private:
	wxAuiManager m_AuiManager;

	// Working area.
	GDTEditor::WorkingAreaWindow *m_pWorkingArea;

	// Controls tree view.
	ControlsTreeView *m_pControlsTreeView;

	// Controls properties.
	ControlsProperties *m_pControlsProperties;

	// Controls global properties.
	ControlsGlobalProperties *m_pControlsGlobalProperties;

	// Menu bar.
	wxMenuBar *m_pMenuBar;

	// File menu.
	wxMenu *m_pFileMenu;

	// Edit menu.
	wxMenu *m_pEditMenu;

	// View menu.
	wxMenu *m_pViewMenu;

	// Tools menu.
	wxMenu *m_pToolsMenu;

	// Custom menu.
	wxMenu *m_pCustomMenu;

	// Tool bar.
	wxToolBar *m_pToolBar;

	// Custom state control.
	CustomStateControl *m_pCustomStateControl;

	// Container from toolbar tool id to bitmaps.
	FromToolIDToBitmapsCont_t m_FromToolIDToBitmapsCont;

	// Checker to show or hide states choosing control.
	bool m_bShowStatesChoosingControl;

	// Class to manipulate with controls representation.
	GDTEditor::GDTControlRepresentationManager *m_pControlRepresentationManager;

	// Configuration data.
	ConfigurationData_t m_ConfigData;

#ifdef RELOAD_CUSTOMS_TOOL
	// Check if reload representation of custom objects should be enabled or disabled.
	bool m_bReloadCustomsStateEnable;
#endif
};
