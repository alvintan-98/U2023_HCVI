#include "ChangeControlX2Command.h"
#include "WorkingAreaWindow.h"

namespace GDTEditor
{

// Constructor.
ChangeX2CommandUndoable::ChangeX2CommandUndoable( ChangeControlX2Command *a_pCommand )
: Undoable( a_pCommand )
, m_pWorkingArea( GDT_NULL )
{
}

// Destructor.
ChangeX2CommandUndoable::~ChangeX2CommandUndoable()
{
	m_OldUndoableObjectCont.clear();
	m_NewUndoableObjectCont.clear();
}

// Save data before and after command work.
void
ChangeX2CommandUndoable::saveData( Undoable::SaveUndoableDataMode a_Mode, ActionData *a_pActionData )
{
	bool bTmp;
	saveDataForObjectCoordinates( a_Mode, a_pActionData, m_pWorkingArea, bTmp,
								  m_OldUndoableObjectCont, m_NewUndoableObjectCont );
}

// Undo action.
void
ChangeX2CommandUndoable::undo()
{
	changeObjectsCoordinates( m_OldUndoableObjectCont, m_pWorkingArea );
}

// Redo action.
void
ChangeX2CommandUndoable::redo()
{
	changeObjectsCoordinates( m_NewUndoableObjectCont, m_pWorkingArea );
}

// Default constructor.
ChangeControlX2Command::ChangeControlX2Command()
: Command( ChangeX2_Control_Command )
{
	m_bIsUndoable = true;
}

// Destructor.
ChangeControlX2Command::~ChangeControlX2Command()
{
}

// Command working.
void
ChangeControlX2Command::work( ActionData *a_pActionData )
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

		// Change X2 coordinate of control.
		if( (*it)->isEditableDataTypeSupported( cntrl_edit_coords ) ||
			(*it)->isEditableDataTypeSupported( cntrl_edit_size_width ) ||
			(*it)->isEditableDataTypeSupported( elem_edit_coords ) ||
			(*it)->isEditableDataTypeSupported( elem_edit_coords_no_size ) )
		{
			GDT_EDIT_DOUBLE dWidth = (*it)->getWidth();
			(*it)->setX2( a_pActionData->getEndPoint().x() );
			normalizeObjectCoordinates( *it, dWidth, false );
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
			pWorkingArea->SetEditableObjectGlobalProp( *it, x2_prop );
		pWorkingArea->SetEditableObjectGlobalProp( *it, x1_prop );
		pWorkingArea->SetEditableObjectGlobalProp( *it, width_prop );
		pWorkingArea->SetEditableObjectGlobalProp( *it, offset_x_prop );
	}

	// Update properties.
	if( !(a_pActionData->getFromPropCallChecker()) )
		pWorkingArea->SetEditableObjectsProp( editableObjectsCont, x2_prop );
	pWorkingArea->SetEditableObjectsProp( editableObjectsCont, x1_prop );
	pWorkingArea->SetEditableObjectsProp( editableObjectsCont, width_prop );
	pWorkingArea->SetEditableObjectsProp( editableObjectsCont, offset_x_prop );

	// Update view.
	pWorkingArea->RefreshRect( updateRect );
}

// Get undoable object.
Undoable*
ChangeControlX2Command::getUndoable()
{
	return (new ChangeX2CommandUndoable( this ));
}

} // namespace GDTEditor
