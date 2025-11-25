#pragma once

#include "DataStructure.h"
#include "UndoRedoEngine.h"

#include "wx/event.h"

#include <map>

class wxCursor;

namespace GDTEditor
{

class WorkingAreaWindow;
class GDTControlRepresentationManager;
class CommandEngine;
class EditingEngine;
class AddControlEngine;
class MoveEngine;
class SelectEngine;
class EditVertexEngine;
class EditEdgeEngine;
class GridEngine;

class GDTEditingEngine
{
public:
	class CustomDataRepresentation;

private:
	// Functor to find data of received custom state.
	class FindCustDataByCustomState
	{
	public:
		FindCustDataByCustomState( int a_iCustomState )
			: m_iCustomState( a_iCustomState )
		{
		}

		bool operator()( CustomDataRepresentation *a_pData )
		{
			if( !a_pData )
				return false;

			// Check current custom state and custom state of current data.
			return (a_pData->m_iCustomState == m_iCustomState);
		}

	private:
		int m_iCustomState;
	};

	// Functor to increment or decrement custom states above than received.
	class ChangeCustomStateInData
	{
	public:
		ChangeCustomStateInData( int a_iCustomState, bool a_bIncrement )
			: m_iCustomState( a_iCustomState )
			, m_bIncrement( a_bIncrement )
		{
		}

		void operator()( CustomDataRepresentation *a_pData )
		{
			if( !a_pData )
				return;

			// Compare current custom state with custom state of current data and
			//increment or decrement checker.
			if( a_pData->m_iCustomState >= m_iCustomState )
			{
				if( m_bIncrement )
					++(a_pData->m_iCustomState);
				else
					--(a_pData->m_iCustomState);
			}
		}

	private:
		int m_iCustomState;
		bool m_bIncrement;
	};

public:
	enum CursorsTypes{ no_cursor, default_cursor, move_cursor, copy_cursor,
					   edit_horizontal_edge_cursor, edit_vertical_edge_cursor,
					   edit_left_to_right_vertex_cursor, edit_right_to_left_vertex_cursor,
					   edit_line_vertex_cursor, create_custom_set_snap_point_custor };

	typedef std::map<CursorsTypes, wxCursor*> CursorsCont_t;
	typedef CursorsCont_t::iterator CursorsContIter_t;
	typedef CursorsCont_t::const_iterator CursorsContConstIter_t;

	// Static function to destroy cursors.
	static void destroyCursor( std::pair<CursorsTypes, wxCursor*> a_pData );

	// Custom control or component representation.
	class CustomDataRepresentation
	{
	public:
		// Constructor.
		CustomDataRepresentation(){}
		// Destructor.
		~CustomDataRepresentation(){}

	public:
		// Current custom state of created object.
		int m_iCustomState;

		// All available objects of current data structure which will be saved.
		GDTEditableObjectsCont_t m_AllSavedObjects;

		// All removed objects of current data structure which will be saved.
		GDTEditableObjectsCont_t m_AllSavedRemovedObjects;

		// Undo redo actions of undo redo engine which should be saved.
		UndoRedoEngine::UndoableCommandsCont_t m_SavedUndoableCommandsCont;

		// Current index of undo redo stack which should be saved.
		int m_iSavedUndoRedoCurrentIndex;

		// Undo redo stack state which should be saved.
		UndoRedoEngine::Undo_Redo_Stack_State m_SavedUndoRedoStackState;
	};

	typedef std::list<CustomDataRepresentation*> CustomDataRepresCont_t;
	typedef CustomDataRepresCont_t::iterator CustomDataRepresContIter_t;
	typedef CustomDataRepresCont_t::const_iterator CustomDataRepresContConstIter_t;

public:
	// Function to create editable object.
	static GDTEditableObject* createEditableObject( GDTEditingEngine *a_pGDTEditingEngine,
													const GDTEditableControlRepresentation *a_pCntrlRep,
													WorkingAreaWindow *a_pWorkingArea,
													bool a_bIncrementID = true );

	// Function to create editable DC element.
	static GDTEditableDCElem* createEditableDCElement( GDTEditingEngine *a_pGDTEditingEngine,
													   const GDTEditableControlRepresentation *a_pCntrlRep,
													   const GDTEditableDCElem *a_pCopyableDCElem,
													   WorkingAreaWindow *a_pWorkingArea,
													   bool a_bIncrementID = true );

public:
	// Default constructor.
	GDTEditingEngine();

	// Destructor.
	~GDTEditingEngine();

	// Set working area to pass it to editing engines.
	void setWorkingArea( WorkingAreaWindow *a_pWorkingArea );

	// Functions to manipulate with representation manager.
	void setControlRepresentationManager( GDTControlRepresentationManager *a_pControlRepresentationManager );
	GDTControlRepresentationManager* getControlRepresentationManager();

	// Returns command engine.
	CommandEngine* getCommandEngine();

	// Mouse function.
	void mouseLeftButtonPress( wxMouseEvent &a_Event );
	void mouseLeftButtonRelease( wxMouseEvent &a_Event );
	void mouseRightButtonPress( wxMouseEvent &a_Event );
	void mouseMove( wxMouseEvent &a_Event );
	void OnMouseCaptureLost( wxMouseCaptureLostEvent &a_Event );

	// Key functions.
	void keyPress( wxKeyEvent &a_Event );
	void keyRelease( wxKeyEvent &a_Event );

	// Draw function.
	void draw( wxDC &a_DrawingDC ) const;

	// Reset all data.
	void reset();

	// Menu, Tool bar, Properties actions.
	void newArea();
	void load( const std::string &a_strFilePath );
	void save( const std::string &a_strFilePath );
	void copy();
	void cut();
	void paste();
	void remove();
	void undo();
	void redo();
	void selectAll();
	void clearSelection();

	// For grid size.
	void setGridSize( GDT_EDIT_DOUBLE a_GridSize );
	GDT_EDIT_DOUBLE getGridSize() const;

	// For snap to grid checker.
	void setSnapToGridChecker( bool a_bSnapToGridChecker );
	bool getSnapToGridChecker() const;

	// Set current editing control representation data.
	void setRepresentationData( GDTEditableControlRepresentation *a_pCntrlRep );

	// Check if some control object has focus.
	bool checkControlsActivity( const wxWindow *a_pCheckWindow );

	// Get selected objects count.
	unsigned int getSelectedCount();

	// Set intersected selection checker.
	void setSelectIntersectedChecker( bool a_bSelectIntersected );
	// Get intersected selection checker.
	bool getSelectIntersectedChecker() const;

	// Sets clipboard.
	void setClipboard( const std::string &a_strClipboard );
	// Returns clipboard.
	const std::string& getClipboard() const;

	// Functions to manipulate with shift points.
	const GDT_Edit_Point& getCopyCutShiftPoint() const;
	void setPasteShiftPoint( const GDT_Edit_Point &a_ShiftPoint );
	const GDT_Edit_Point& getPasteShiftPoint() const;

	// For color.
	void setColorIndex( Color_Index a_ColorInrex );
	Color_Index getColorIndex() const;

	// For line style.
	void setLineStyle( Line_Style a_LineStyle );
	Line_Style getLineStyle() const;

	// For line width.
	void setLineWidth( unsigned int a_uiLineWidth );
	unsigned int getLineWidth() const;

	// For filling checker.
	void setFillingChecker( bool a_bFill );
	bool getFillingChecker() const;

	// For text font.
	void setTextFontFamily( Font_Family a_TextFontFam );
	Font_Family getTextFontFamily() const;

	// For font points.
	void setTextFontPoints( unsigned int a_uiTextFontPoints );
	unsigned int getTextFontPoints() const;

	// Get undo redo state.
	UndoRedoEngine::Undo_Redo_Stack_State getUndoRedoStackState() const;

	// Get editable objects container which contain controls.
	void getEditableControls( GDTEditableControlsCont_t &a_EditableControls );

	// Get all objects clipping rectangle.
	wxRect getAllObjectsClippingRect() const;

	// Update all objects which has custom controls.
	void updateAllControlObjects();

	// Set in or out create custom controls or components mode.
	void setInCreateCustomMode( bool a_bCreateCustomMode );
	// Get create custom controls or components mode state.
	bool getInCreateCustomMode() const;

	// For current custom state of created object.
	void newAreaForCreateCustomMode();
	bool isCustomObjectReadyToSave();
	void saveForCreateCustomMode( std::string a_strCustObjName, bool a_bLocation );
	void setCurrentCustomState( int a_iCurrCustomState );
	int getCurrentCustomState() const;
	int getCustomStatesCount() const;
	void customStateInserted();
	void customStateAdded();
	void customStateDeleted();
	void setSnapPoint( bool a_bSetSnapPoint );
	void destroyCustomObjectData();
	void incrementCustomStates( int a_iCount );
	CustomDataRepresentation* getCustomStateRepByState( int a_iCustomState );
	void reloadCustomObjectsRepresentations();
	void showBoundaryBoxCustomState( bool a_bShow );

	// Function to check if created custom object name is correct.
	bool isCustomObjectNameCorrect( const std::string &a_strCustObjName, std::string &a_strErrorMessage ) const;

	// Function to check if created custom object name is exists.
	bool isCustomObjectNameExists( const std::string &a_strCustObjName ) const;

	// Function to check if undo redo stack is empty in undo redo engine or in some data of custom object.
	// For save.
	bool isUndoRedoStackEmptyForCustom() const;

	// Remove data from custom controls library.
	void removeDataFromCustomControlsLibrary( const std::string &a_strName,
											  Control_Family_Type a_FamType,
											  Library_Location_Checker a_LibraryLocation,
											  bool &a_bGlobalRestored );

	// Reset and redraw boundary box for created custom object.
	void resetBoundaryBoxForCreatedCustomObject();

	// Get global library file path.
	std::string getGlobalLibraryFilePath();

	// Unset edit mode from control.
	void unsetEditModeFromControl();

	// Returns current editable control.
	GDTEditableControl* getCurrentEditableControl();

	// Get cursor by type.
	void getCursor( CursorsTypes a_CursorType, wxCursor &a_RetCursor ) const;

private:
	// Create cursors.
	void createCursors();

	// Destroy cursors.
	void destroyCursors();

	// Get accelerator data based on mouse event state.
	GDT_EDIT_SHORT getAccelerator( wxMouseEvent &a_Event ) const;

	// Get accelerator data based on key event state.
	GDT_EDIT_SHORT getAccelerator( wxKeyEvent &a_Event ) const;

	// Function to start object creating.
	void startCreatingObject( GDT_EDIT_SHORT a_Accel );

	// Function to interrupt editing.
	void interruptEditing();

	// Function to finalize editing.
	void finishEditing();

	// Set cursor based on editing state.
	void setCursor( const GDT_Edit_Point &a_Point, GDT_EDIT_SHORT a_Accel );

	// Set cursor based on received cursor type.
	void setCursor( CursorsTypes a_CursorType );

	// Get objects clipping rect.
	wxRect getObjectsClippingRect( const GDTEditableObjectsCont_t &a_ObjectsCont ) const;

	// Change custom state.
	void changeCustomState( const GDTEditableObjectsCont_t &a_ObjectrsCont ) const;

	// Highlight controls which have custom state.
	void highlightCustomStateControls( bool a_bHighlightCheker );

	// Functions to manipulate with data of data structure and undo redo stack.
	void saveDataOfDataStructureAndUndoRedoStack();
	void restoreDataOfDataStructureAndUndoRedoStack();

	// Functions to manipulate with data of data structure, undo redo stack and data of custom object.
	void saveCustomObjectData();
	void restoreCustomObjectData();
	void saveCustomObjectDataForGivenCustomDataRep( CustomDataRepresentation *a_pCustDataRep );
	void restoreCustomObjectDataForGivenCustomDataRep( CustomDataRepresentation *a_pCustDataRep );

	// Destroy data of custom state of received custom object.
	void destroyDataForGivenCustomDataRep( CustomDataRepresentation *a_pCustDataRep,
										   bool a_bDeleteChecker = true );

	// Function searches data of custom object based on received state and
	//returns pointer of object which contains data or NULL.
	CustomDataRepresentation* getCustomDataByState( int a_iCustomState );

	// Change custom states after given.
	void changeCustomStatesAfterGiven( int a_iCustomState, bool m_bIncrement = true );

	// Snap point to object coordinates.
	GDT_Edit_Point snapPointToObjectsCoords( const GDT_Edit_Point &a_NewSnapPoint ) const;

	// Check if check point is closer to snap point.
	bool checkIfCheckPointIsCloserToSnapPoint( const GDT_Edit_Point &a_CheckPoint,
											   const GDT_Edit_Point &a_SnapPoint ) const;

	// Calculate distance between check point and snapping point.
	GDT_EDIT_DOUBLE getDistanceBetweenPointAndSnapPoint( const GDT_Edit_Point &a_CheckPoint,
														 const GDT_Edit_Point &a_SnapPoint ) const;

	// Check and set new distance and snapping point.
	void checkAndSetDistanceAndSnapPoint( const GDT_Edit_Point &a_CheckPoint,
										  const GDT_Edit_Point &a_SnapPoint,
										  GDT_EDIT_DOUBLE &a_Distance,
										  GDT_Edit_Point &a_NewSnapPoint ) const;

	// Reset snapping point of created custom object.
	void resetCustomObjSnapPoint( const GDT_Edit_Point &a_NewSnapPoint, bool a_bSnapToObjectsCoords = true );

	// Get created custom object snapping point bounding rectangle.
	wxRect getCustomObjSnapPointBoundingRect( const GDT_Edit_Point &a_SnapPoint,
											  GDT_EDIT_DOUBLE a_Distance ) const;

	// Calculate created custom object's coordinates.
	void calculateCustomObjectCoords();

	// Create DC picture string data for custom object.
	std::string createDCPictureStringData( const std::string &a_strName ) const;

	// Create custom control string data for custom object.
	std::string createCustomControlStringData( const std::string &a_strName ) const;

	// Get start and end points for objects container.
	void getStartAndEndCoordsForObjects( GDT_Edit_Point &a_StartCoord, GDT_Edit_Point &a_EndCoord,
										 const GDTEditableObjectsCont_t &a_ObjectsCont ) const;

	// Get min and max of coordinates.
	void getMinAndMaxOfCoordinates( GDT_EDIT_DOUBLE &a_StartCoordX,
									GDT_EDIT_DOUBLE &a_StartCoordY,
									GDT_EDIT_DOUBLE &a_EndCoordX,
									GDT_EDIT_DOUBLE &a_EndCoordY,
									const GDT_Edit_Point &a_StartCoord,
									const GDT_Edit_Point &a_EndCoord ) const;

	// Function checks if mouse over some selected control and returns it if it is exists.
	bool getSelectedControlByMousePos( GDTEditableControl *&a_pFoundControl, const GDT_Edit_Point &a_MousePoint ) const;

private:
	// Working area.
	WorkingAreaWindow *m_pWorkingArea;

	// Class to manipulate with controls representation.
	GDTControlRepresentationManager *m_pControlRepresentationManager;

	// Cursors container.
	CursorsCont_t m_CursorsCont;

	// Data structure.
	DataStructure *m_pDataStructure;
	// Engine to process undo and redo events.
	UndoRedoEngine *m_pUndoRedoEngine;
	// Engine to work with commands.
	CommandEngine *m_pCommandEngine;
	// Current engine to edit controls.
	EditingEngine *m_pCurrEditingEngine;

	// Custom editing engines.
	AddControlEngine *m_pAddControlEngine;
	MoveEngine *m_pMoveEngine;
	SelectEngine *m_pSelectEngine;
	EditVertexEngine *m_pEditVertexEngine;
	EditEdgeEngine *m_pEditEdgeEngine;

	// Grid engine.
	GridEngine *m_pGridEngine;

	// Current editing control representation data.
	GDTEditableControlRepresentation *m_pCurrCntrlRep;

	// Mouse capturing checker.
	bool m_bMouseCapturedChecker;

	// Current state of control editing.
	Control_Editing_State m_CurCntrlEditState;

	// Check if selection should include intersected objects or not.
	bool m_bSelectIntersected;

	// Clipboard data.
	std::string m_strClipboard;

	// Copy and cut shift point.
	GDT_Edit_Point m_CopyCutShiftPoint;
	// Paste shift point.
	GDT_Edit_Point m_PasteShiftPoint;

	// Startup editable point.
	GDT_Edit_Point m_StartEditablePoint;
	// Current editable point.
	GDT_Edit_Point m_CurrentEditablePoint;

	// Current editable vertex type.
	VertexType m_CurVertexType;

	// Current editable edge type.
	EdgeType m_CurEdgeType;

	// Current editable objects.
	GDTEditableObjectsCont_t m_CurEditableObjectsCont;

	// Current editable vertex.
	GDT_Edit_Point m_CurEditableVertex;

	// Current editable edge.
	GDT_Edit_Point m_CurEditableLineStart;
	GDT_Edit_Point m_CurEditableLineEnd;

	// Color index.
	Color_Index m_ColorInrex;

	// Line style.
	Line_Style m_LineStyle;

	// Line width.
	unsigned int m_uiLineWidth;

	// Filling checker
	bool m_bFill;

	// Text font family index.
	Font_Family m_TextFontFam;

	// Font points.
	int m_uiTextFontPoints;

	// Current cursor type.
	CursorsTypes m_CurCursorType;

	// Check if controls which have custom state already highlighted or not.
	bool m_bCustomStateControlsHighlighted;

	// Checker of custom creation mode.
	bool m_bCreateCustomMode;

	// All available objects of current data structure which will be saved.
	GDTEditableObjectsCont_t m_AllSavedObjects;

	// All removed objects of current data structure which will be saved.
	GDTEditableObjectsCont_t m_AllSavedRemovedObjects;

	// Undo redo actions of undo redo engine which should be saved.
	UndoRedoEngine::UndoableCommandsCont_t m_SavedUndoableCommandsCont;

	// Current index of undo redo stack which should be saved.
	int m_iSavedUndoRedoCurrentIndex;

	// Undo redo stack state which should be saved.
	UndoRedoEngine::Undo_Redo_Stack_State m_SavedUndoRedoStackState;

	// Current custom state of created object.
	int m_iCurrCustomState;

	// Container of sub objects of custom object.
	CustomDataRepresCont_t m_CustObjDataCont;

	// Coordinates of created custom object.
	GDT_Edit_Point m_CustObjStartCoords;
	GDT_Edit_Point m_CustObjEndCoords;

	// Check if snap point of custom object already sets or not.
	bool m_bSetCustomObjSnapPointChecker;

	// Snap point for created custom object.
	GDT_Edit_Point m_CustomObjSnapPoint;

	// Stationary snap point for created custom object.
	GDT_Edit_Point m_CustomObjStationarySnapPoint;

	// Show snap point checker.
	bool m_bShowSnapPoint;

	// Checker which sign if snap point of created control already sets.
	bool m_bSnapPointSets;

	// Show boundary box checker.
	bool m_bShowBoundaryBox;

	// Control which should be edited.
	GDTEditableControl *m_pEditedControl;
};

} // namespace GDTEditor
