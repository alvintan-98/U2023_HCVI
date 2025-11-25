#pragma once

// #define RELOAD_CUSTOMS_TOOL

#include "wx/scrolwin.h"
#include "wx/dc.h"

#include "GDTEditingEngine.h"

class ControlsTreeView;
class ControlsProperties;
class ControlsGlobalProperties;
class CustomStateControl;

namespace GDTEditor
{

class WorkingAreaWindow : public wxScrolledWindow
{
public:
	enum Events_IDs
	{
// 		ID_ZOOM_TO_FIT = wxID_HIGHEST + 1,
// 		ID_ZOOM_IN,
// 		ID_ZOOM_OUT
	};

	// Constructor.
	WorkingAreaWindow( wxWindow *a_pParent, wxWindowID a_ID = -1,
					   const wxPoint &a_Pos = wxDefaultPosition,
					   const wxSize &a_Size = wxDefaultSize,
					   signed int a_Style = wxHSCROLL | wxVSCROLL,
					   const wxString &a_strName = _("scrolledWindow") );

	// Destructor.
	~WorkingAreaWindow();

	DECLARE_EVENT_TABLE()

public:
	// Functions to set and get grid size.
	GDT_EDIT_DOUBLE GetGridSize() const;

	// Set editable controls tree view object.
	void SetTreeView( ControlsTreeView *a_pTreeView );

	// Set editable controls properties object.
	void SetProperties( ControlsProperties *a_pProperties );

	// Set editable object properties.
	void SetEditableObjectProp( GDTEditableObject *a_pObject = GDT_NULL, Editable_Property a_PropType = no_prop );

	// Set editable objects properties.
	void SetEditableObjectsProp( const GDTEditableObjectsCont_t &a_ObjectsCont, Editable_Property a_PropType = no_prop );

	// Set editable controls global properties object.
	void SetGlobalProperties( ControlsGlobalProperties *a_pGlobalProperties );

	// Set editable controls global properties.
	void SetEditableControlsGlobalProp( const GDTEditableControlsCont_t &a_ObjectsCont );

	// Set editable custom controls global properties.
	void SetEditableCustomControlsGlobalProp( const GDTEditableCustControlsCont_t &a_ObjectsCont );

	// Set editable DC elements global properties.
	void SetEditableDCElemsGlobalProp( const GDTEditableDCElemsCont_t &a_ObjectsCont );

	// Set editable DC pictures global properties.
	void SetEditableDCPicturesGlobalProp( const GDTEditableDCPicturesCont_t &a_ObjectsCont );

	// Set editable objects global properties.
	void SetEditableObjectsGlobalProp( const GDTEditableObjectsCont_t &a_ObjectsCont );

	// Set editable object global properties.
	void SetEditableObjectGlobalProp( GDTEditableObject *a_pObject, Editable_Property a_PropType = no_prop );

	// Delete object data from global properties.
	void DeleteDataFromGlobalProp( GDTEditableObject *a_pObject );

	// Delete all objects data from global properties.
	void DeleteAllDataFromGlobalProp();

	// Select rows of corresponding objects.
	void SelectRowsOfObgectsOfGlobalProp( const GDTEditableObjectsCont_t &a_ObjectsCont,
										  bool a_bSelect = true );

	// Set control representation manager.
	void SetControlRepresentationManager( GDTControlRepresentationManager *a_pControlRepresentationManager );

	// Returns command engine.
	CommandEngine* GetCommandEngine();

	// Get selected objects count.
	int getSelectedCount();

	// Prepare working area to work.
	void PreapereToWork();

	// For current directory.
	void SaveCurrentDirectory( std::string &a_strSaveData );
	void RestoreCurrentDirectory( const std::string &a_strRestoreData );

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
// 	void OnZoomToFit( wxCommandEvent &a_Event );
// 	void OnZoomIn( wxCommandEvent &a_Event );
// 	void OnZoomOut( wxCommandEvent &a_Event );

	// Deselect all selected editable objects.
	void ClearSelection();

/*
	// Function to process char hook event.
	void OnCharHook( wxKeyEvent &a_Event );
*/

	// Function to process key down event.
	void OnKeyDown( wxKeyEvent &a_Event );

	// Function to process key up event.
	void OnKeyUp( wxKeyEvent &a_Event );

	// Function to process size events.
	void OnSize( wxSizeEvent &a_Event );

	// Functionality of mouse left button down event.
	void MouseLeftButtonDownEventFunctionality( wxMouseEvent &a_Event );

	// Functionality of mouse left button up event.
	void MouseLeftButtonUpEventFunctionality( wxMouseEvent &a_Event );

	// Functionality of mouse right button down event.
	void MouseRightButtonDownEventFunctionality( wxMouseEvent &a_Event );

	// Functionality of mouse move event.
	void MouseMotionEventFunctionality( wxMouseEvent &a_Event );

	// Functionality of key down event.
	void KeyDownEventFunctionality( wxKeyEvent &a_Event );

	// Functionality of key up event.
	void KeyUpEventFunctionality( wxKeyEvent &a_Event );


	// For saving checker.
	void SetSavingChecker( bool a_bIsSaved );
	bool GetSavingChecker() const;

	// For application title.
	void SetApplicationTitle( const wxString &a_strTitle );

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

	// Check if received object is child for current class or not,
	bool IsChildObject( wxControl *a_pObject );

	// Open save question dialog.
	int OpenSaveQuestionDialog();

	// Refresh rectangle.
	void RefreshRect( const wxRect &a_Rect, bool a_bEraseBackground = true );

	// Warp pointer.
	void WarpPointer( int a_iX, int a_iY );

	// Set scrolling area size.
	/*
		This function will be called from commands which are change objects.
	*/
	void SetScrollingArea();

	// Functions to save and restore options data.
	void SaveOptionsData( std::string &a_strSaveData );
	void RestoreOptionsData( const std::string &a_strRestoreData );

	// Open file based on command line data.
	void OpenFileFromCommandLine( const wxString &a_strFile );

	// Set in or out create custom controls or components mode.
	void SetInCreateCustomMode( bool a_bCreateCustomMode );
	// Get create custom controls or components mode state.
	bool GetInCreateCustomMode();

	// Functions to manipulate with custom state control.
	void SetCustomStateControl( CustomStateControl *a_pCustomStateControl );
	void SetCustomStatesCount( int a_iCustomStatesCount );
	void SetCurrentCustomState( int a_iCurrCustomState );
	void CustomStateInserted();
	void CustomStateAdded();
	void CustomStateDeleted();
	void SetSnapPoint( bool a_bSetSnapPoint );
	void ReloadCustomObjectsRepresentations();
	void ShowBoundaryBoxCustomState( bool a_bShow );

	// Process custom state changing in create custom controls and components mode.
	void CustomStateChanged( int a_iCurrCustomState, bool a_bFromControl );
	// Returns current custom state of created object.
	int GetCurrentCustomState() const;
	// Returns count of custom states of created object.
	int GetCustomStatesCount() const;

	// Returns true if custom object is ready to save.
	bool IsCustomObjectReadyToSave();

	// Remove data from custom controls library.
	void RemoveDataFromCustomControlsLibrary( const std::string &a_strName,
											  Control_Family_Type a_FamType,
											  Library_Location_Checker a_LibraryLocation,
											  bool &a_bGlobalRestored );

	// Reset and redraw boundary box for created custom object.
	void ResetBoundaryBoxForCreatedCustomObject();

	// Convert string to integer.
	static bool ConvertStringToInteger( const std::string &a_strData, int &a_iNum );

	// Function to lock or unlock events.
	void LockEvents( bool a_bLockEvents = true );

	// Function returns the state of events locking checker.
	bool IsEventsLocked() const;

	// Unset edit mode from control.
	void UnsetEditModeFromControl();

	// Returns GDT editing engine.
	const GDTEditingEngine* GetGDTEditingEngine() const;

	// Function to send message to unset control editing.
	void UnsetControlEditing( int a_iCode, const wxString &a_strData = GDT_EMPTY_WX_STRING );

	// Returns save succeed checker.
	bool IsSaveSucceeded() const;

	// For saving checker of custom control.
	void SetSavingCheckerOfCustomControl( bool a_bIsSaved );
	bool GetSavingCheckerOfCustomControl() const;

private:
	// Virtual drawing function.
	virtual void OnDraw( wxDC &a_DrawingDC );

	// Function to process mouse left button down events.
	void OnMouseLeftButtonDown( wxMouseEvent &a_Event );

	// Function to process mouse left button up events.
	void OnMouseLeftButtonUp( wxMouseEvent &a_Event );

	// Function to process mouse right button down events.
	void OnMouseRightButtonDown( wxMouseEvent &a_Event );

	// Function to process mouse motion events.
	void OnMouseMotion( wxMouseEvent &a_Event );

	// Function to process mouse capture lost event.
	void OnMouseCaptureLost( wxMouseCaptureLostEvent &a_Event );

	// Function to process unset control editing event.
	void OnUnsetControlEdit( wxCommandEvent &a_Event );

	// Calculates and sets scrolling steps based on scrolling size.
	void CalculateAndSetScrollingSteps();

	// Save data of working area.
	void SaveDataOfWorkingArea();
	// Restore data of working area.
	void RestoreDataOfWorkingArea();

private:
	// GDT editing engine object which should process all editing work.
	GDTEditingEngine *m_pEditingEngine;

	// Editable controls tree view.
	ControlsTreeView *m_pTreeView;

	// Editable controls properties.
	ControlsProperties *m_pProperties;

	// Editable controls global properties.
	ControlsGlobalProperties *m_pGlobalProperties;

	// Current directory for dialog.
	wxString m_strDialogCurDir;

	// Grid drawing mode.
	Grid_Drawing_Modes m_GridDrawingMode;

	// Check if new working area is sets.
	bool m_bNew;

	// Checker for save as action.
	bool m_bIsSaved;

	// Checker for save succeeded.
	bool m_bIsSaveSucceeded;

	// Current opened file path.
	wxString m_strOpenedFilePath;

	// Current opened file name.
	wxString m_strOpenedFileName;

	// Checker to show or hide grid on view.
	bool m_bShowGrid;

	// Checker of custom creation mode.
	bool m_bCreateCustomMode;

	// Custom state control.
	CustomStateControl *m_pCustomStateControl;

	// Saved data.
	bool m_bSavedNew;
	bool m_bSavedIsSaved;
	wxString m_strSavedOpenedFilePath;
	wxString m_strSavedOpenedFileName;
	int m_iSavedControlsCurrID;
	int m_iSavedElementsCurrID;
	int m_iSavedPicturesCurrID;

	// Used to lock or unlock mouse and keyboard events of application.
	bool m_bLockEvents;

	// Check if new created custom control is sets.
	bool m_bNewCustomControl;

	// Checker for save created custom control.
	bool m_bIsCustomControlSaved;

	// Saved custom control name.
	std::string m_strSavedCustomControlName;

	// Custom control saving location.
	bool m_bCustomControlSavingLocation;
};

} // namespace GDTEditor
