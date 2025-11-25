#include "ChangeControlY2Command.h"
#include "WorkingAreaWindow.h"

namespace GDTEditor
{

// Constructor.
ChangeY2CommandUndoable::ChangeY2CommandUndoable( ChangeControlY2Command *a_pCommand )
: Undoable( a_pCommand )
, m_pWorkingArea( GDT_NULL )
{
}

// Destructor.
ChangeY2CommandUndoable::~ChangeY2CommandUndoable()
{
	m_OldUndoableObjectCont.clear();
	m_NewUndoableObjectCont.clear();
}

// Save data before and after command work.
void
ChangeY2CommandUndoable::saveData( Undoable::SaveUndoableDataMode a_Mode, ActionData *a_pActionData )
{
	bool bTmp;
	saveDataForObjectCoordinates( a_Mode, a_pActionData, m_pWorkingArea, bTmp,
								  m_OldUndoableObjectCont, m_NewUndoableObjectCont );
}

// Undo action.
void
ChangeY2CommandUndoable::undo()
{
	changeObjectsCoordinates( m_OldUndoableObjectCont, m_pWorkingArea );
}

// Redo action.
void
ChangeY2CommandUndoable::redo()
{
	changeObjectsCoordinates( m_NewUndoableObjectCont, m_pWorkingArea );
}

// Default constructor.
ChangeControlY2Command::ChangeControlY2Command()
: Command( ChangeY2_Control_Command )
{
	m_bIsUndoable = true;
}

// Destructor.
ChangeControlY2Command::~ChangeControlY2Command()
{
}

// Command working.
void
ChangeControlY2Command::work( ActionData *a_pActionData )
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

		// Change Y2 coordinate of control.
		if( (*it)->isEditableDataTypeSupported( cntrl_edit_coords ) ||
			(*it)->isEditableDataTypeSupported( cntrl_edit_size_height ) ||
			(*it)->isEditableDataTypeSupported( elem_edit_coords ) ||
			(*it)->isEditableDataTypeSupported( elem_edit_coords_no_size ) )
		{
			GDT_EDIT_DOUBLE dHeight = (*it)->getHeight();
			(*it)->setY2( a_pActionData->getEndPoint().y() );
			normalizeObjectCoordinates( *it, dHeight, false, false );
		}

		// Get new update rect.
		updateRect = updateRect.Union( g_getUpdateRect( *it ) );

		// Set scrolling area.
		pWorkingArea->SetScrollingArea();

		// Update created custom control if application in corresponding mode.
		if( pWorkingArea->GetInCreateCustomMode() )
			pWorkingArea->ResetBoundaryBoxForCreatedCustomObject();

		// Update global properties.
		if( !(a_pActionData->getFromGlobalPropCallChecker()) )
			pWorkingArea->SetEditableObjectGlobalProp( *it, y2_prop );
		pWorkingArea->SetEditableObjectGlobalProp( *it, y1_prop );
		pWorkingArea->SetEditableObjectGlobalProp( *it, height_prop );
		pWorkingArea->SetEditableObjectGlobalProp( *it, offset_y_prop );
	}

	// Update properties.
	if( !(a_pActionData->getFromPropCallChecker()) )
		pWorkingArea->SetEditableObjectsProp( editableObjectsCont, y2_prop );
	pWorkingArea->SetEditableObjectsProp( editableObjectsCont, y1_prop );
	pWorkingArea->SetEditableObjectsProp( editableObjectsCont, height_prop );
	pWorkingArea->SetEditableObjectsProp( editableObjectsCont, offset_y_prop );

	// Update view.
	pWorkingArea->RefreshRect( updateRect );
}

// Get undoable object.
Undoable*
ChangeControlY2Command::getUndoable()
{
	return (new ChangeY2CommandUndoable( this ));
}

} // namespace GDTEditor
