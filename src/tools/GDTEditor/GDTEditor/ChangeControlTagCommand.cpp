#include "ChangeControlTagCommand.h"
#include "WorkingAreaWindow.h"

namespace GDTEditor
{

// Constructor.
ChangeTagCommandUndoable::ChangeTagCommandUndoable( ChangeControlTagCommand *a_pCommand )
: Undoable( a_pCommand )
, m_pWorkingArea( GDT_NULL )
{
}

// Destructor.
ChangeTagCommandUndoable::~ChangeTagCommandUndoable()
{
	m_ObjectsCont.clear();
	m_OldDataCont.clear();
	m_NewDataCont.clear();
}

// Save data before and after command work.
void
ChangeTagCommandUndoable::saveData( Undoable::SaveUndoableDataMode a_Mode, ActionData *a_pActionData )
{
	if( !a_pActionData )
		return;

	// Get working area.
	m_pWorkingArea = a_pActionData->getWorkingArea();

	// Get objects container.
	m_ObjectsCont = a_pActionData->getEditableObjectsContainer();

	if( m_ObjectsCont.empty() )
		return;

	if( a_Mode == before_work )
		m_OldDataCont.clear();
	else if( a_Mode == after_work )
		m_NewDataCont.clear();

	GDTEditableObjectsContIter_t it = m_ObjectsCont.begin();
	GDTEditableObjectsContIter_t endIt = m_ObjectsCont.end();
	for( ; it != endIt; ++it )
	{
		if( !(*it) )
			continue;

		// Save old tag data before command call.
		if( a_Mode == before_work )
			m_OldDataCont.insert( std::make_pair( *it, (*it)->getTagData() ) );
		// Save new tag data after command call.
		else if( a_Mode == after_work )
			m_NewDataCont.insert( std::make_pair( *it, (*it)->getTagData() ) );
	}
}

// Undo action.
void
ChangeTagCommandUndoable::undo()
{
	// Set old tag data.
	setValue( m_OldDataCont );
}

// Redo action.
void
ChangeTagCommandUndoable::redo()
{
	// Set new tag data.
	setValue( m_NewDataCont );
}

// Set undoable value of control.
void
ChangeTagCommandUndoable::setValue( ObjectToDataCont_t &a_ValCont )
{
	if( m_ObjectsCont.empty() ||
		(m_ObjectsCont.size() != a_ValCont.size()) ||
		!m_pWorkingArea )
	{
		return;
	}

	GDTEditableObjectsContIter_t it = m_ObjectsCont.begin();
	GDTEditableObjectsContIter_t endIt = m_ObjectsCont.end();
	for( ; it != endIt; ++it )
	{
		if( !(*it) )
			continue;

		// Set tag data.
		(*it)->setTagData( a_ValCont[*it]);

		// Update global properties.
		m_pWorkingArea->SetEditableObjectGlobalProp( *it, tag_prop );
	}

	// Update properties.
	m_pWorkingArea->SetEditableObjectsProp( m_ObjectsCont, tag_prop );
}

// Default constructor.
ChangeControlTagCommand::ChangeControlTagCommand()
: Command( ChangeTag_Control_Command )
{
	m_bIsUndoable = true;
}

// Destructor.
ChangeControlTagCommand::~ChangeControlTagCommand()
{
}

// Command working.
void
ChangeControlTagCommand::work( ActionData *a_pActionData )
{
	// Convert to corresponding action data.
	ActionDataTagData *pActionData = static_cast<ActionDataTagData*>( a_pActionData );
	if( !pActionData )
		return;

	WorkingAreaWindow *pWorkingArea = pActionData->getWorkingArea();
	if( !pWorkingArea )
		return;

	// Get objects container.
	GDTEditableObjectsCont_t objectsCont = a_pActionData->getEditableObjectsContainer();

	if( objectsCont.empty() )
		return;

	GDTEditableObjectsContIter_t it = objectsCont.begin();
	GDTEditableObjectsContIter_t endIt = objectsCont.end();
	for( ; it != endIt; ++it )
	{
		if( !(*it) )
			continue;

		// Set new tag data.
		(*it)->setTagData( pActionData->getTagData() );

		// Update global properties.
		if( !(pActionData->getFromGlobalPropCallChecker()) )
			pWorkingArea->SetEditableObjectGlobalProp( *it, tag_prop );
	}

	// Update properties.
	if( !(pActionData->getFromPropCallChecker()) )
		pWorkingArea->SetEditableObjectsProp( objectsCont, tag_prop );
}

// Get undoable object.
Undoable*
ChangeControlTagCommand::getUndoable()
{
	return (new ChangeTagCommandUndoable( this ));
}

} // namespace GDTEditor
