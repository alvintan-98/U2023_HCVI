#include "ChangeControlWidthCommand.h"
#include "WorkingAreaWindow.h"

namespace GDTEditor
{

// Constructor.
ChangeWidthCommandUndoable::ChangeWidthCommandUndoable( ChangeControlWidthCommand *a_pCommand )
: Undoable( a_pCommand )
, m_pWorkingArea( GDT_NULL )
{
}

// Destructor.
ChangeWidthCommandUndoable::~ChangeWidthCommandUndoable()
{
	m_OldUndoableObjectCont.clear();
	m_NewUndoableObjectCont.clear();
}

// Save data before and after command work.
void
ChangeWidthCommandUndoable::saveData( Undoable::SaveUndoableDataMode a_Mode, ActionData *a_pActionData )
{
	bool bTmp;
	saveDataForObjectCoordinates( a_Mode, a_pActionData, m_pWorkingArea, bTmp,
								  m_OldUndoableObjectCont, m_NewUndoableObjectCont );
}

// Undo action.
void
ChangeWidthCommandUndoable::undo()
{
	changeObjectsCoordinates( m_OldUndoableObjectCont, m_pWorkingArea );
}

// Redo action.
void
ChangeWidthCommandUndoable::redo()
{
	changeObjectsCoordinates( m_NewUndoableObjectCont, m_pWorkingArea );
}

// Default constructor.
ChangeControlWidthCommand::ChangeControlWidthCommand()
: Command( ChangeWidth_Control_Command )
{
	m_bIsUndoable = true;
}

// Destructor.
ChangeControlWidthCommand::~ChangeControlWidthCommand()
{
}

// Command working.
void
ChangeControlWidthCommand::work( ActionData *a_pActionData )
{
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

		// Change width of control.
		if( (*it)->isEditableDataTypeSupported( cntrl_edit_size ) ||
			(*it)->isEditableDataTypeSupported( cntrl_edit_size_width ) ||
			(*it)->isEditableDataTypeSupported( elem_edit_coords ) )
		{
			(*it)->setWidth( a_pActionData->getControlWidth() );
		}

		// Get new update rect.
		updateRect.Union( g_getUpdateRect( *it ) );

		// Set scrolling area.
		pWorkingArea->SetScrollingArea();

		// Update created custom control if application in corresponding mode.
		if( pWorkingArea->GetInCreateCustomMode() )
			pWorkingArea->ResetBoundaryBoxForCreatedCustomObject();

		if( !(a_pActionData->getFromGlobalPropCallChecker()) )
		{
			// Update global properties.
			pWorkingArea->SetEditableObjectGlobalProp( *it, width_prop );
		}
		pWorkingArea->SetEditableObjectGlobalProp( *it, x2_prop );
	}

	if( !(a_pActionData->getFromPropCallChecker()) )
	{
		// Update properties.
		pWorkingArea->SetEditableObjectsProp( editableObjectsCont, width_prop );
	}
	pWorkingArea->SetEditableObjectsProp( editableObjectsCont, x2_prop );

	// Update view.
	pWorkingArea->RefreshRect( updateRect );
}

// Get undoable object.
Undoable*
ChangeControlWidthCommand::getUndoable()
{
	return (new ChangeWidthCommandUndoable( this ));
}

} // namespace GDTEditor
