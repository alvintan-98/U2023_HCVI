#include "ChangeControlHeightCommand.h"
#include "WorkingAreaWindow.h"

namespace GDTEditor
{

// Constructor.
ChangeHeightCommandUndoable::ChangeHeightCommandUndoable( ChangeControlHeightCommand *a_pCommand )
: Undoable( a_pCommand )
, m_pWorkingArea( GDT_NULL )
{
}

// Destructor.
ChangeHeightCommandUndoable::~ChangeHeightCommandUndoable()
{
	m_OldUndoableObjectCont.clear();
	m_NewUndoableObjectCont.clear();
}

// Save data before and after command work.
void
ChangeHeightCommandUndoable::saveData( Undoable::SaveUndoableDataMode a_Mode, ActionData *a_pActionData )
{
	bool bTmp;
	saveDataForObjectCoordinates( a_Mode, a_pActionData, m_pWorkingArea, bTmp,
								  m_OldUndoableObjectCont, m_NewUndoableObjectCont );
}

// Undo action.
void
ChangeHeightCommandUndoable::undo()
{
	changeObjectsCoordinates( m_OldUndoableObjectCont, m_pWorkingArea );
}

// Redo action.
void
ChangeHeightCommandUndoable::redo()
{
	changeObjectsCoordinates( m_NewUndoableObjectCont, m_pWorkingArea );
}

// Default constructor.
ChangeControlHeightCommand::ChangeControlHeightCommand()
: Command( ChangeHeight_Control_Command )
{
	m_bIsUndoable = true;
}

// Destructor.
ChangeControlHeightCommand::~ChangeControlHeightCommand()
{
}

// Command working.
void
ChangeControlHeightCommand::work( ActionData *a_pActionData )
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

		// Change height of control.
		if( (*it)->isEditableDataTypeSupported( cntrl_edit_size ) ||
			(*it)->isEditableDataTypeSupported( cntrl_edit_size_height ) ||
			(*it)->isEditableDataTypeSupported( elem_edit_coords ) )
		{
			(*it)->setHeight( a_pActionData->getControlHeight() );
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
			pWorkingArea->SetEditableObjectGlobalProp( *it, height_prop );
		}
		pWorkingArea->SetEditableObjectGlobalProp( *it, y2_prop );
	}

	if( !(a_pActionData->getFromPropCallChecker()) )
	{
		// Update properties.
		pWorkingArea->SetEditableObjectsProp( editableObjectsCont, height_prop );
	}
	pWorkingArea->SetEditableObjectsProp( editableObjectsCont, y2_prop );

	// Update view.
	pWorkingArea->RefreshRect( updateRect );
}

// Get undoable object.
Undoable*
ChangeControlHeightCommand::getUndoable()
{
	return (new ChangeHeightCommandUndoable( this ));
}

} // namespace GDTEditor
