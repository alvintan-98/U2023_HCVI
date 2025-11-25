#include "PasteControlCommand.h"
#include "EditingEngine.h"
#include "WorkingAreaWindow.h"
#include "CommandEngine.h"

#include "wx/dataobj.h"

namespace GDTEditor
{

// Constructor.
PasteCommandUndoable::PasteCommandUndoable( PasteControlCommand *a_pCommand )
: Undoable( a_pCommand )
, m_pDataStructure( GDT_NULL )
, m_pWorkingArea( GDT_NULL )
{
}

// Destructor.
PasteCommandUndoable::~PasteCommandUndoable()
{
	m_UndoableObjectsCont.clear();
}

// Save data before and after command work.
void
PasteCommandUndoable::saveData( Undoable::SaveUndoableDataMode a_Mode, ActionData *a_pActionData )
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
PasteCommandUndoable::undo()
{
	removeObjects( m_UndoableObjectsCont, m_pDataStructure, m_pWorkingArea );
}

// Redo action.
void
PasteCommandUndoable::redo()
{
	addObjects( m_UndoableObjectsCont, m_pDataStructure, m_pWorkingArea );
}

// Default constructor.
PasteControlCommand::PasteControlCommand()
: Command( Paste_Control_Command )
, DataFileManager()
{
	m_bIsUndoable = true;
}

// Destructor.
PasteControlCommand::~PasteControlCommand()
{
}

// Command working.
void
PasteControlCommand::work( ActionData *a_pActionData )
{
	// Convert to corresponding action data.
	ActionDataCopyCutPaste *pActionData = static_cast<ActionDataCopyCutPaste*>( a_pActionData );
	if( !pActionData || !m_pDataStructure )
		return;

	// Get working area.
	WorkingAreaWindow *pWorkingArea = pActionData->getWorkingArea();
	if( !pWorkingArea )
		return;

	// Get editing engine.
	GDTEditingEngine *pEditingEngine = pActionData->getEditingEngine();
	if( !pEditingEngine )
		return;

	// Get command engine.
	CommandEngine *pCommandEngine = pActionData->getCommandEngine();
	if( !pCommandEngine )
		return;

	// Get clipboard data.
	std::string strClipboard = pActionData->getClipboard();
	if( strClipboard.empty() )
	{
		throw ErrorProcessor( Err_Incorrect_Clipboard );
		return;
	}

	// Get editable objects.
	GDTEditableObjectsCont_t editableObjectsCont = m_pDataStructure->getSelected();

	// Get control rect before changing.
	wxRect updateRect = EditingEngine::getClippingRect( editableObjectsCont );

	// Get copy or cut shift point.
	GDT_Edit_Point copyCutShiftPoint = pActionData->getCopyCutShiftPoint();
	// Get paste shift point.
	GDT_Edit_Point pasteShiftPoint = pActionData->getPasteShiftPoint();
	pasteShiftPoint -= copyCutShiftPoint;

	// Deselect all objects before paste.
	ActionData actionData;
	try
	{
		pCommandEngine->runCommand( Deselect_Control_Command, &actionData );
	}
	catch( ErrorProcessor er )
	{
	}

	// Load objects from clipboard.
	load( pWorkingArea, pEditingEngine, m_pDataStructure, strClipboard, pasteShiftPoint );

	// For undo/redo.
	a_pActionData->setEditableObjectsContainer( m_CreatedObjectsCont );

	// Get new update rect and update view.
	updateRect = updateRect.Union( EditingEngine::getClippingRect( m_CreatedObjectsCont ) );
	pWorkingArea->RefreshRect( updateRect );

	// Set scrolling area.
	pWorkingArea->SetScrollingArea();

	// Update created custom control if application in corresponding mode.
	if( pWorkingArea->GetInCreateCustomMode() )
		pWorkingArea->ResetBoundaryBoxForCreatedCustomObject();

	// Update global properties.
	pWorkingArea->SetEditableObjectsGlobalProp( m_CreatedObjectsCont );

	// Select all created objects.
	ActionDataSelect actionDataSel;
	actionDataSel.setByCoordsSelectionChecker( false );
	actionDataSel.setEditableObjectsContainer( m_CreatedObjectsCont );
	actionDataSel.setWorkingArea( pWorkingArea );
	try
	{
		pCommandEngine->runCommand( Select_Control_Command, &actionDataSel );
	}
	catch( ErrorProcessor er )
	{
	}
}

// Get undoable object.
Undoable*
PasteControlCommand::getUndoable()
{
	return (new PasteCommandUndoable( this ));
}

} // namespace GDTEditor
