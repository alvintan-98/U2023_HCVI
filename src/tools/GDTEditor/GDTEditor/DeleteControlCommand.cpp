#include "DeleteControlCommand.h"
#include "EditingEngine.h"
#include "WorkingAreaWindow.h"

namespace GDTEditor
{

// Constructor.
DeleteCommandUndoable::DeleteCommandUndoable( DeleteControlCommand *a_pCommand )
: Undoable( a_pCommand )
, m_pDataStructure( GDT_NULL )
, m_pWorkingArea( GDT_NULL )
{
}

// Destructor.
DeleteCommandUndoable::~DeleteCommandUndoable()
{
	m_UndoableObjectsCont.clear();
}

// Save data before and after command work.
void
DeleteCommandUndoable::saveData( Undoable::SaveUndoableDataMode a_Mode, ActionData *a_pActionData )
{
	if( !a_pActionData )
		return;

	// Save undoable data before command work.
	if( a_Mode == before_work )
	{
		m_UndoableObjectsCont = a_pActionData->getEditableObjectsContainer();
		m_pDataStructure = a_pActionData->getDataStructure();
		m_pWorkingArea = a_pActionData->getWorkingArea();
	}
}

// Undo action.
void
DeleteCommandUndoable::undo()
{
	addObjects( m_UndoableObjectsCont, m_pDataStructure, m_pWorkingArea );
}

// Redo action.
void
DeleteCommandUndoable::redo()
{
	removeObjects( m_UndoableObjectsCont, m_pDataStructure, m_pWorkingArea );
}

// Default constructor.
DeleteControlCommand::DeleteControlCommand()
: Command( Delete_Control_Command )
{
	m_bIsUndoable = true;
}

// Destructor.
DeleteControlCommand::~DeleteControlCommand()
{
}

// Command working.
void
DeleteControlCommand::work( ActionData *a_pActionData )
{
	if( !m_pDataStructure || !a_pActionData )
		return;

	// Get editable objects.
	GDTEditableObjectsCont_t editableObjectsCont = a_pActionData->getEditableObjectsContainer();

	// Save update rect.
	wxRect updateRect = EditingEngine::getClippingRect( editableObjectsCont );

	// Remove all editable objects from data structure.
	GDTEditableObjectsContIter_t it = editableObjectsCont.begin();
	GDTEditableObjectsContIter_t endIt = editableObjectsCont.end();
	for( ; it != endIt; ++it )
		m_pDataStructure->removeFromStructure( *it );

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
		pWorkingArea->SetEditableObjectsProp( m_pDataStructure->getSelected() );

		// Remove objects data from global properties.
		GDTEditableObjectsContIter_t it = editableObjectsCont.begin();
		GDTEditableObjectsContIter_t endIt = editableObjectsCont.end();
		for( ; it != endIt; ++it )
		{
			if( !(*it) )
				continue;

			pWorkingArea->DeleteDataFromGlobalProp( *it );
		}

		// If some selected object is exists enable edit menu and tool bar items.
		// In other case disable them.
		bool bEnable = !(m_pDataStructure->getSelected().empty());
		pWorkingArea->EnableCopyCut( bEnable );
		pWorkingArea->EnableDelete( bEnable );
	}
}

// Get undoable object.
Undoable*
DeleteControlCommand::getUndoable()
{
	return (new DeleteCommandUndoable( this ));
}

} // namespace GDTEditor
