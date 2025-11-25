#include "ChangeControlCoordsCommand.h"
#include "WorkingAreaWindow.h"

namespace GDTEditor
{

// Constructor.
ChangeCoordsCommandUndoable::ChangeCoordsCommandUndoable( ChangeControlCoordsCommand *a_pCommand )
: Undoable( a_pCommand )
, m_pWorkingArea( GDT_NULL )
{
}

// Destructor.
ChangeCoordsCommandUndoable::~ChangeCoordsCommandUndoable()
{
	m_OldUndoableObjectCont.clear();
	m_NewUndoableObjectCont.clear();
}

// Save data before and after command work.
void
ChangeCoordsCommandUndoable::saveData( Undoable::SaveUndoableDataMode a_Mode, ActionData *a_pActionData )
{
	bool bTmpBool;
	saveDataForObjectCoordinates( a_Mode, a_pActionData, m_pWorkingArea, bTmpBool,
								  m_OldUndoableObjectCont, m_NewUndoableObjectCont );
}

// Undo action.
void
ChangeCoordsCommandUndoable::undo()
{
	changeObjectsCoordinates( m_OldUndoableObjectCont, m_pWorkingArea );
}

// Redo action.
void
ChangeCoordsCommandUndoable::redo()
{
	changeObjectsCoordinates( m_NewUndoableObjectCont, m_pWorkingArea );
}

// Default constructor.
ChangeControlCoordsCommand::ChangeControlCoordsCommand()
: Command( ChangeCoords_Control_Command )
{
	m_bIsUndoable = true;
}

// Destructor.
ChangeControlCoordsCommand::~ChangeControlCoordsCommand()
{
}

// Command working.
void
ChangeControlCoordsCommand::work( ActionData *a_pActionData )
{
	if( !a_pActionData )
		return;

	// Get editable object, it should be one.
	GDTEditableObjectsCont_t editableObjectsCont = a_pActionData->getEditableObjectsContainer();
	if( editableObjectsCont.size() != 1 )
	{
		throw ErrorProcessor( Err_No_Editable_Objects_For_Processing );
		return;
	}

	GDTEditableObject *pObject = *(editableObjectsCont.begin());
	if( !pObject )
	{
		throw ErrorProcessor( Err_Incorrect_Editable_Object );
		return;
	}

	if( pObject->isSubObject() )
		return;

	// Get control rect before changing.
	wxRect updateRect = g_getUpdateRect( pObject );

	GDT_Edit_Point actionDataStartPoint = a_pActionData->getStartPoint();
	GDT_Edit_Point actionDataEndPoint = a_pActionData->getEndPoint();

	// Don't allow to work with negative coordinates.
	if( actionDataStartPoint.x() < 0.0 )
		actionDataStartPoint.x() = 0.0;
	if( actionDataStartPoint.y() < 0.0 )
		actionDataStartPoint.y() = 0.0;
	if( actionDataEndPoint.x() < 0.0 )
		actionDataEndPoint.x() = 0.0;
	if( actionDataEndPoint.y() < 0.0 )
		actionDataEndPoint.y() = 0.0;

	GDT_Edit_Point startPoint = actionDataStartPoint;
	if( pObject->getConstantSizeChecker() )
		startPoint += pObject->getShiftPoint();

	// Change coordinates of control.
	if( pObject->isEditableDataTypeSupported( cntrl_edit_coords ) ||
		pObject->isEditableDataTypeSupported( cntrl_edit_size_width ) ||
		pObject->isEditableDataTypeSupported( cntrl_edit_size_height ) ||
		pObject->isEditableDataTypeSupported( elem_edit_coords ) ||
		pObject->isEditableDataTypeSupported( elem_edit_coords_no_size ) )
	{
		// Just set start and end coordinates.
		pObject->setStartCoords( startPoint );
		pObject->setEndCoords( actionDataEndPoint );
	}
	else if( pObject->isEditableDataTypeSupported( elem_edit_coords_start ) ||
			 pObject->isEditableDataTypeSupported( cntrl_edit_coords_start ) ||
			 pObject->isEditableDataTypeSupported( pic_edit_offx ) ||
			 pObject->isEditableDataTypeSupported( pic_edit_offy ) )
	{
		// Get editable object size.
		GDT_EDIT_DOUBLE objectWidth = pObject->getWidth();
		GDT_EDIT_DOUBLE objectHeight = pObject->getHeight();

		// Change only start coordinates, the end coordinates should be recalculated based on start coordinates.
		// TODO: Increase start point on shift point.
		pObject->setStartCoords( startPoint );
		pObject->setEndCoords( pObject->getStartCoords().x() + objectWidth,
							   pObject->getStartCoords().y() + objectHeight );
	}

	// Get new update rect.
	updateRect = updateRect.Union( g_getUpdateRect( pObject ) );
	WorkingAreaWindow *pWorkingArea = a_pActionData->getWorkingArea();
	if( pWorkingArea )
	{
		// Update view.
		pWorkingArea->RefreshRect( updateRect );

		// Set scrolling area.
		pWorkingArea->SetScrollingArea();

		// Update created custom control if application in corresponding mode.
		if( pWorkingArea->GetInCreateCustomMode() )
			pWorkingArea->ResetBoundaryBoxForCreatedCustomObject();

		// Update properties.
		pWorkingArea->SetEditableObjectProp( pObject, x1_prop );
		pWorkingArea->SetEditableObjectProp( pObject, y1_prop );
		pWorkingArea->SetEditableObjectProp( pObject, x2_prop );
		pWorkingArea->SetEditableObjectProp( pObject, y2_prop );
		pWorkingArea->SetEditableObjectProp( pObject, width_prop );
		pWorkingArea->SetEditableObjectProp( pObject, height_prop );
		pWorkingArea->SetEditableObjectProp( pObject, offset_x_prop );
		pWorkingArea->SetEditableObjectProp( pObject, offset_y_prop );

		// Update global properties.
		pWorkingArea->SetEditableObjectGlobalProp( pObject, x1_prop );
		pWorkingArea->SetEditableObjectGlobalProp( pObject, y1_prop );
		pWorkingArea->SetEditableObjectGlobalProp( pObject, x2_prop );
		pWorkingArea->SetEditableObjectGlobalProp( pObject, y2_prop );
		pWorkingArea->SetEditableObjectGlobalProp( pObject, width_prop );
		pWorkingArea->SetEditableObjectGlobalProp( pObject, height_prop );
		pWorkingArea->SetEditableObjectGlobalProp( pObject, offset_x_prop );
		pWorkingArea->SetEditableObjectGlobalProp( pObject, offset_y_prop );
	}
}

// Get undoable object.
Undoable*
ChangeControlCoordsCommand::getUndoable()
{
	return (new ChangeCoordsCommandUndoable( this ));
}

} // namespace GDTEditor
