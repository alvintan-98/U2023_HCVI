#include "RenameControlCommand.h"
#include "WorkingAreaWindow.h"
#include "GDTEditableControl.h"

namespace GDTEditor
{

// Constructor.
RenameCommandUndoable::RenameCommandUndoable( RenameControlCommand *a_pCommand )
: Undoable( a_pCommand )
, m_pControl( GDT_NULL )
, m_strOldName( "" )
, m_strNewName( "" )
, m_pWorkingArea( GDT_NULL )
{
}

// Destructor.
RenameCommandUndoable::~RenameCommandUndoable()
{
}

// Save data before and after command work.
void
RenameCommandUndoable::saveData( Undoable::SaveUndoableDataMode a_Mode, ActionData *a_pActionData )
{
	if( !a_pActionData )
		return;

	// Get working area.
	m_pWorkingArea = a_pActionData->getWorkingArea();

	// Get objects container.
	GDTEditableObjectsCont_t objectsCont = a_pActionData->getEditableObjectsContainer();

	if( objectsCont.size() != 1 )
		return;

	GDTEditableObject *pObject = *(objectsCont.begin());
	if( !pObject )
		return;

	// Cast object to control.
	m_pControl = dynamic_cast<GDTEditableControl*>( pObject );
	if( !m_pControl )
		return;

	// Save old name before command call.
	if( a_Mode == before_work )
		m_strOldName = m_pControl->getName();
	// Save new name after command call.
	else if( a_Mode == after_work )
		m_strNewName = m_pControl->getName();
}

// Undo action.
void
RenameCommandUndoable::undo()
{
	// Set old name.
	setValue( m_strOldName );
}

// Redo action.
void
RenameCommandUndoable::redo()
{
	// Set new name.
	setValue( m_strNewName );
}

// Set undoable value of control.
void
RenameCommandUndoable::setValue( const std::string &a_strValue )
{
	if( !m_pControl )
		return;

	// Save old update rectangle.
	wxRect updateRect = g_getUpdateRect( m_pControl );

	// Set name.
	m_pControl->setName( a_strValue );

	// Get update rect after name changing.
	updateRect.Union( g_getUpdateRect( m_pControl ) );

	if( m_pWorkingArea )
	{
		// Update view.
		m_pWorkingArea->RefreshRect( updateRect );

		// Update properties.
		if( m_pControl->isSelected() )
			m_pWorkingArea->SetEditableObjectProp( m_pControl, name_prop );

		// Update global properties.
		m_pWorkingArea->SetEditableObjectGlobalProp( m_pControl, name_prop );
	}
}

// Default constructor.
RenameControlCommand::RenameControlCommand()
: Command( Rename_Control_Command )
{
	m_bIsUndoable = true;
}

// Destructor.
RenameControlCommand::~RenameControlCommand()
{
}

// Command working.
void
RenameControlCommand::work( ActionData *a_pActionData )
{
	// Convert to corresponding action data.
	ActionDataRename *pActionData = static_cast<ActionDataRename*>( a_pActionData );
	if( !pActionData )
		return;

	// Get objects container.
	GDTEditableObjectsCont_t objectsCont = a_pActionData->getEditableObjectsContainer();

	if( objectsCont.size() != 1 )
		return;

	GDTEditableObject *pObject = *(objectsCont.begin());
	if( !pObject )
		return;

	// Cast object to control.
	GDTEditableControl *pControl = dynamic_cast<GDTEditableControl*>( pObject );
	if( !pControl )
		return;

	// Save old update rectangle.
	wxRect updateRect = g_getUpdateRect( pControl );

	// Set new name.
	pControl->setName( pActionData->getName() );

	// Get update rect after name changing.
	updateRect.Union( g_getUpdateRect( pControl ) );

	WorkingAreaWindow *pWorkingArea = pActionData->getWorkingArea();
	if( pWorkingArea )
	{
		// Update view.
		pWorkingArea->RefreshRect( updateRect );

		// Update properties.
		if( !(pActionData->getFromPropCallChecker()) )
			pWorkingArea->SetEditableObjectProp( pControl, name_prop );

		// Update global properties.
		if( !(pActionData->getFromGlobalPropCallChecker()) )
			pWorkingArea->SetEditableObjectGlobalProp( pControl, name_prop );
	}
}

// Get undoable object.
Undoable*
RenameControlCommand::getUndoable()
{
	return (new RenameCommandUndoable( this ));
}

} // namespace GDTEditor
