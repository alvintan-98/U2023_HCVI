#include "ChangeControlX1Command.h"
#include "WorkingAreaWindow.h"

namespace GDTEditor
{

// Constructor.
ChangeX1CommandUndoable::ChangeX1CommandUndoable( ChangeControlX1Command *a_pCommand )
: Undoable( a_pCommand )
, m_pWorkingArea( GDT_NULL )
{
}

// Destructor.
ChangeX1CommandUndoable::~ChangeX1CommandUndoable()
{
	m_OldUndoableObjectCont.clear();
	m_NewUndoableObjectCont.clear();
}

// Save data before and after command work.
void
ChangeX1CommandUndoable::saveData( Undoable::SaveUndoableDataMode a_Mode, ActionData *a_pActionData )
{
	bool bTmp;
	saveDataForObjectCoordinates( a_Mode, a_pActionData, m_pWorkingArea, bTmp,
								  m_OldUndoableObjectCont, m_NewUndoableObjectCont );
}

// Undo action.
void
ChangeX1CommandUndoable::undo()
{
	changeObjectsCoordinates( m_OldUndoableObjectCont, m_pWorkingArea );
}

// Redo action.
void
ChangeX1CommandUndoable::redo()
{
	changeObjectsCoordinates( m_NewUndoableObjectCont, m_pWorkingArea );
}

// Default constructor.
ChangeControlX1Command::ChangeControlX1Command()
: Command( ChangeX1_Control_Command )
{
	m_bIsUndoable = true;
}

// Destructor.
ChangeControlX1Command::~ChangeControlX1Command()
{
}

// Command working.
void
ChangeControlX1Command::work( ActionData *a_pActionData )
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

		// Change X1 coordinate of control.
		if( (*it)->isEditableDataTypeSupported( elem_edit_coords_start ) ||
			(*it)->isEditableDataTypeSupported( cntrl_edit_coords_start ) ||
			(*it)->isEditableDataTypeSupported( pic_edit_offx ) ||
			// Come from below compare operator.
			(*it)->isEditableDataTypeSupported( cntrl_edit_coords ) ||
			(*it)->isEditableDataTypeSupported( cntrl_edit_size_width ) ||
			(*it)->isEditableDataTypeSupported( elem_edit_coords ) )
		{
			// Save width of control.
			GDT_EDIT_DOUBLE objectWidth = fabs( (*it)->getEndCoords().x() - (*it)->getStartCoords().x() );

			// Increase start point on shift point.
			GDT_EDIT_DOUBLE startX = a_pActionData->getStartPoint().x() + (*it)->getShiftPoint().x();
			(*it)->setX1( startX );
			(*it)->setX2( (*it)->getX1() + objectWidth );
		}
		else if( (*it)->isEditableDataTypeSupported( elem_edit_coords_no_size ) )
		{
			GDT_EDIT_DOUBLE dWidth = (*it)->getWidth();
			(*it)->setX1( a_pActionData->getStartPoint().x() );
// 			if( !((*it)->isEditableDataTypeSupported( elem_edit_coords_no_size )) )
// 				normalizeObjectCoordinates( *it, dWidth );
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
			pWorkingArea->SetEditableObjectGlobalProp( *it, x1_prop );
			pWorkingArea->SetEditableObjectGlobalProp( *it, offset_x_prop );
		}
		pWorkingArea->SetEditableObjectGlobalProp( *it, x2_prop );
		pWorkingArea->SetEditableObjectGlobalProp( *it, width_prop );
	}

	// Update properties.
	if( !(a_pActionData->getFromPropCallChecker()) )
	{
		pWorkingArea->SetEditableObjectsProp( editableObjectsCont, x1_prop );
		pWorkingArea->SetEditableObjectsProp( editableObjectsCont, offset_x_prop );
	}
	pWorkingArea->SetEditableObjectsProp( editableObjectsCont, x2_prop );
	pWorkingArea->SetEditableObjectsProp( editableObjectsCont, width_prop );

	// Update view.
	pWorkingArea->RefreshRect( updateRect );
}

// Get undoable object.
Undoable*
ChangeControlX1Command::getUndoable()
{
	return (new ChangeX1CommandUndoable( this ));
}

} // namespace GDTEditor
