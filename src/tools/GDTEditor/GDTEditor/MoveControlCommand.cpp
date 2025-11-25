#include "MoveControlCommand.h"
#include "EditingEngine.h"
#include "WorkingAreaWindow.h"

namespace GDTEditor
{

// Constructor.
MoveCommandUndoable::MoveCommandUndoable( MoveControlCommand *a_pCommand )
: Undoable( a_pCommand )
, m_pWorkingArea( GDT_NULL )
{
}

// Destructor.
MoveCommandUndoable::~MoveCommandUndoable()
{
	m_OldUndoableObjectCont.clear();
	m_NewUndoableObjectCont.clear();
}

// Save data before and after command work.
void
MoveCommandUndoable::saveData( Undoable::SaveUndoableDataMode a_Mode, ActionData *a_pActionData )
{
	if( a_Mode == before_work )
		m_OldUndoableObjectCont.clear();
	else if( a_Mode == after_work )
		m_NewUndoableObjectCont.clear();

	if( !a_pActionData )
		return;

	// Get working area.
	m_pWorkingArea = a_pActionData->getWorkingArea();

	// Get objects container.
	GDTEditableObjectsCont_t objectsCont = a_pActionData->getEditableObjectsContainer();

	GDTEditableObjectsContIter_t it = objectsCont.begin();
	GDTEditableObjectsContIter_t endIt = objectsCont.end();

	for( ; it != endIt; ++it )
	{
		if( !(*it) )
			continue;

		// Get coordinates of objects.
		CoordinatesToObject_t coordsToObj;
		coordsToObj.m_StartCoord = (*it)->getStartCoords();
		coordsToObj.m_EndCoord = (*it)->getEndCoords();
		coordsToObj.m_pObject = (*it);
		if( (*it)->getConstantSizeChecker() )
			coordsToObj.m_StartCoord += (*it)->getShiftPoint();

		// Save old coordinates before moving.
		if( a_Mode == before_work )
			m_OldUndoableObjectCont.push_back( coordsToObj );
		// Save new coordinates after moving.
		else if( a_Mode == after_work )
			m_NewUndoableObjectCont.push_back( coordsToObj );
	}
}

// Undo action.
void
MoveCommandUndoable::undo()
{
	changeObjectsCoordinates( m_OldUndoableObjectCont, m_pWorkingArea );
}

// Redo action.
void
MoveCommandUndoable::redo()
{
	changeObjectsCoordinates( m_NewUndoableObjectCont, m_pWorkingArea );
}

// Default constructor.
MoveControlCommand::MoveControlCommand()
: Command( Move_Control_Command )
{
	m_bIsUndoable = true;
}

// Destructor.
MoveControlCommand::~MoveControlCommand()
{
}

// Command working.
void
MoveControlCommand::work( ActionData *a_pActionData )
{
	// Convert to corresponding action data.
	ActionDataMove *pActionData = static_cast<ActionDataMove*>( a_pActionData );
	if( !pActionData )
		return;

	// Get editable objects.
	GDTEditableObjectsCont_t editableObjectsCont = pActionData->getEditableObjectsContainer();
	if( editableObjectsCont.empty() )
		return;

	// Get control rect before changing.
	wxRect updateRect = EditingEngine::getClippingRect( editableObjectsCont );

	// Change coordinates of control.
	GDTEditableObjectsContIter_t it = editableObjectsCont.begin();
	GDTEditableObjectsContIter_t endIt = editableObjectsCont.end();
	GDT_Edit_Point movingDistance = pActionData->getMovingDistance();
	for( ; it != endIt; ++it )
	{
		// Just set start and end coordinates.
		GDT_Edit_Point startCoords = (*it)->getStartCoords();
		if( (*it)->getConstantSizeChecker() )
			startCoords += (*it)->getShiftPoint();

		(*it)->setStartCoords( startCoords.x() + movingDistance.x(),
							   startCoords.y() + movingDistance.y() );
		if( !((*it)->getConstantSizeChecker()) ||
			(*it)->getChangeableWidthChecker() ||
			(*it)->getChangeableHeightChecker() )
		{
			(*it)->setEndCoords( (*it)->getEndCoords().x() + movingDistance.x(),
				(*it)->getEndCoords().y() + movingDistance.y() );
		}
	}

	// Get new update rect.
	updateRect = updateRect.Union( EditingEngine::getClippingRect( editableObjectsCont ) );
	WorkingAreaWindow *pWorkingArea = pActionData->getWorkingArea();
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
		pWorkingArea->SetEditableObjectsProp( editableObjectsCont, x1_prop );
		pWorkingArea->SetEditableObjectsProp( editableObjectsCont, y1_prop );
		pWorkingArea->SetEditableObjectsProp( editableObjectsCont, x2_prop );
		pWorkingArea->SetEditableObjectsProp( editableObjectsCont, y2_prop );
		pWorkingArea->SetEditableObjectsProp( editableObjectsCont, offset_x_prop );
		pWorkingArea->SetEditableObjectsProp( editableObjectsCont, offset_y_prop );

		// Update global properties.
		GDTEditableObjectsContIter_t it = editableObjectsCont.begin();
		GDTEditableObjectsContIter_t endIt = editableObjectsCont.end();
		for( ; it != endIt; ++it )
		{
			if( !(*it) )
				continue;

			pWorkingArea->SetEditableObjectGlobalProp( *it, x1_prop );
			pWorkingArea->SetEditableObjectGlobalProp( *it, y1_prop );
			pWorkingArea->SetEditableObjectGlobalProp( *it, x2_prop );
			pWorkingArea->SetEditableObjectGlobalProp( *it, y2_prop );
			pWorkingArea->SetEditableObjectGlobalProp( *it, offset_x_prop );
			pWorkingArea->SetEditableObjectGlobalProp( *it, offset_y_prop );
		}
	}
}

// Get undoable object.
Undoable*
MoveControlCommand::getUndoable()
{
	return (new MoveCommandUndoable( this ));
}

} // namespace GDTEditor
