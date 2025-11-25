#include "CutControlCommand.h"
#include "EditingEngine.h"
#include "WorkingAreaWindow.h"

#include "wx/dataobj.h"

namespace GDTEditor
{

// Constructor.
CutCommandUndoable::CutCommandUndoable( CutControlCommand *a_pCommand )
: Undoable( a_pCommand )
, m_pDataStructure( GDT_NULL )
, m_pWorkingArea( GDT_NULL )
{
}

// Destructor.
CutCommandUndoable::~CutCommandUndoable()
{
	m_UndoableObjectsCont.clear();
}

// Save data before and after command work.
void
CutCommandUndoable::saveData( Undoable::SaveUndoableDataMode a_Mode, ActionData *a_pActionData )
{
	if( !a_pActionData )
		return;

	// Save undoable data before command work.
	if( a_Mode == after_work )
	{
		m_UndoableObjectsCont = a_pActionData->getEditableObjectsContainer();
		m_pDataStructure = a_pActionData->getDataStructure();
		m_pWorkingArea = a_pActionData->getWorkingArea();
	}
}

// Undo action.
void
CutCommandUndoable::undo()
{
	addObjects( m_UndoableObjectsCont, m_pDataStructure, m_pWorkingArea );
}

// Redo action.
void
CutCommandUndoable::redo()
{
	removeObjects( m_UndoableObjectsCont, m_pDataStructure, m_pWorkingArea );
}

// Default constructor.
CutControlCommand::CutControlCommand()
: Command( Cut_Control_Command )
, DataFileManager()
{
	m_bIsUndoable = true;
}

// Destructor.
CutControlCommand::~CutControlCommand()
{
}

// Command working.
void
CutControlCommand::work( ActionData *a_pActionData )
{
	// Convert to corresponding action data.
	ActionDataCopyCutPaste *pActionData = static_cast<ActionDataCopyCutPaste*>( a_pActionData );
	if( !pActionData || !m_pDataStructure )
		return;

	// Get editable objects.
	GDTEditableObjectsCont_t editableObjectsCont = m_pDataStructure->getSelected();
	// Get all selected if container in action data is empty.
	if( editableObjectsCont.empty() )
		return;

	// Get control rect before changing.
	wxRect updateRect = EditingEngine::getClippingRect( editableObjectsCont );

	// Save selected objects in clipboard.
	std::string strData;
	save( m_pDataStructure, strData, true, true );

	// Fill clipboard data.
	pActionData->setClipboard( strData );

	// For undo/redo.
	a_pActionData->setEditableObjectsContainer( editableObjectsCont );

	// Remove editable objects.
	GDTEditableObjectsContIter_t it = editableObjectsCont.begin();
	GDTEditableObjectsContIter_t endIt = editableObjectsCont.end();
	for( ; it != endIt; ++it )
	{
		m_pDataStructure->removeFromStructure( *it );
	}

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
		pWorkingArea->SetEditableObjectProp();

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
CutControlCommand::getUndoable()
{
	return (new CutCommandUndoable( this ));
}

} // namespace GDTEditor
