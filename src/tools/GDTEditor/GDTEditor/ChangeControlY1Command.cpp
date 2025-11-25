#include "ChangeControlY1Command.h"
#include "WorkingAreaWindow.h"

namespace GDTEditor
{

// Constructor.
ChangeY1CommandUndoable::ChangeY1CommandUndoable( ChangeControlY1Command *a_pCommand )
: Undoable( a_pCommand )
, m_pWorkingArea( GDT_NULL )
{
}

// Destructor.
ChangeY1CommandUndoable::~ChangeY1CommandUndoable()
{
	m_OldUndoableObjectCont.clear();
	m_NewUndoableObjectCont.clear();
}

// Save data before and after command work.
void
ChangeY1CommandUndoable::saveData( Undoable::SaveUndoableDataMode a_Mode, ActionData *a_pActionData )
{
	bool bTmp;
	saveDataForObjectCoordinates( a_Mode, a_pActionData, m_pWorkingArea, bTmp,
								  m_OldUndoableObjectCont, m_NewUndoableObjectCont );
}

// Undo action.
void
ChangeY1CommandUndoable::undo()
{
	changeObjectsCoordinates( m_OldUndoableObjectCont, m_pWorkingArea );
}

// Redo action.
void
ChangeY1CommandUndoable::redo()
{
	changeObjectsCoordinates( m_NewUndoableObjectCont, m_pWorkingArea );
}

// Default constructor.
ChangeControlY1Command::ChangeControlY1Command()
: Command( ChangeY1_Control_Command )
{
	m_bIsUndoable = true;
}

// Destructor.
ChangeControlY1Command::~ChangeControlY1Command()
{
}

// Command working.
void
ChangeControlY1Command::work( ActionData *a_pActionData )
{
	if( !a_pActionData )
		return;

	// Get editable object, it should be one.
	GDTEditableObjectsCont_t editableObjectsCont = a_pActionData->getEditableObjectsContainer();
	if( editableObjectsCont.empty() )
	{
		throw ErrorProcessor( Err_No_Editable_Objects_For_Processing );
		return;
	}

	WorkingAreaWindow *pWorkingArea = a_pActionData->getWorkingArea();
	if( !pWorkingArea )
		return;

	wxRect updateRect( 0, 0, 0, 0 );

	GDTEditableObjectsContIter_t it = editableObjectsCont.begin();
	GDTEditableObjectsContIter_t endIt = editableObjectsCont.end();
	for( ; it != endIt; ++it )
	{
		if( !(*it) || (*it)->isSubObject() )
			continue;

		// Get control rect before changing.
		updateRect.Union( g_getUpdateRect( *it ) );

		// Change Y1 coordinate of control.
		if( (*it)->isEditableDataTypeSupported( elem_edit_coords_start ) ||
			(*it)->isEditableDataTypeSupported( cntrl_edit_coords_start ) ||
			(*it)->isEditableDataTypeSupported( pic_edit_offy ) ||
			// Come from below compare operator.
			(*it)->isEditableDataTypeSupported( cntrl_edit_coords ) ||
			(*it)->isEditableDataTypeSupported( cntrl_edit_size_height ) ||
			(*it)->isEditableDataTypeSupported( elem_edit_coords ) )
		{
			// Save height of control.
			GDT_EDIT_DOUBLE objectHeight = fabs( (*it)->getEndCoords().y() - (*it)->getStartCoords().y() );

			// TODO: Increase start point on shift point.
			GDT_EDIT_DOUBLE startY = a_pActionData->getStartPoint().y() + (*it)->getShiftPoint().y();
			(*it)->setY1( startY );
			(*it)->setY2( (*it)->getY1() + objectHeight );
		}
		else if( (*it)->isEditableDataTypeSupported( elem_edit_coords_no_size ) )
		{
			GDT_EDIT_DOUBLE dHeight = (*it)->getHeight();
			(*it)->setY1( a_pActionData->getStartPoint().y() );
// 			if( !((*it)->isEditableDataTypeSupported( elem_edit_coords_no_size )) )
// 				normalizeObjectCoordinates( *it, dHeight, true, false );
		}

		// Get new update rect.
		updateRect.Union( g_getUpdateRect( *it ) );

		// Set scrolling area.
		pWorkingArea->SetScrollingArea();

		// Update created custom control if application in corresponding mode.
		if( pWorkingArea->GetInCreateCustomMode() )
			pWorkingArea->ResetBoundaryBoxForCreatedCustomObject();

		// Update global properties.
		if( !(a_pActionData->getFromGlobalPropCallChecker()) )
		{
			pWorkingArea->SetEditableObjectGlobalProp( *it, y1_prop );
			pWorkingArea->SetEditableObjectGlobalProp( *it, offset_y_prop );
		}
		pWorkingArea->SetEditableObjectGlobalProp( *it, y2_prop );
		pWorkingArea->SetEditableObjectGlobalProp( *it, height_prop );
	}

	// Update properties.
	if( !(a_pActionData->getFromPropCallChecker()) )
	{
		pWorkingArea->SetEditableObjectsProp( editableObjectsCont, y1_prop );
		pWorkingArea->SetEditableObjectsProp( editableObjectsCont, offset_y_prop );
	}
	pWorkingArea->SetEditableObjectsProp( editableObjectsCont, y2_prop );
	pWorkingArea->SetEditableObjectsProp( editableObjectsCont, height_prop );

	// Update view.
	pWorkingArea->RefreshRect( updateRect );
}

// Get undoable object.
Undoable*
ChangeControlY1Command::getUndoable()
{
	return (new ChangeY1CommandUndoable( this ));
}

} // namespace GDTEditor
