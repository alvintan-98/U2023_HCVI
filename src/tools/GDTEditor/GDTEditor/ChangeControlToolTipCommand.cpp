#include "ChangeControlToolTipCommand.h"
#include "WorkingAreaWindow.h"

namespace GDTEditor
{

// Constructor.
ChangeToolTipCommandUndoable::ChangeToolTipCommandUndoable( ChangeControlToolTipCommand *a_pCommand )
: Undoable( a_pCommand )
, m_pWorkingArea( GDT_NULL )
{
}

// Destructor.
ChangeToolTipCommandUndoable::~ChangeToolTipCommandUndoable()
{
	m_ObjectsCont.clear();
	m_OldDataCont.clear();
	m_NewDataCont.clear();
}

// Save data before and after command work.
void
ChangeToolTipCommandUndoable::saveData( Undoable::SaveUndoableDataMode a_Mode, ActionData *a_pActionData )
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

		// Save old tool tip data before command call.
		if( a_Mode == before_work )
			m_OldDataCont.insert( std::make_pair( *it, (*it)->getToolTip() ) );
		// Save new tool tip data after command call.
		else if( a_Mode == after_work )
			m_NewDataCont.insert( std::make_pair( *it, (*it)->getToolTip() ) );
	}
}

// Undo action.
void
ChangeToolTipCommandUndoable::undo()
{
	// Set old tool tip data.
	setValue( m_OldDataCont );
}

// Redo action.
void
ChangeToolTipCommandUndoable::redo()
{
	// Set new tool tip data.
	setValue( m_NewDataCont );
}


// Set undoable value of control.
void
ChangeToolTipCommandUndoable::setValue( ObjectToDataCont_t &a_ValCont )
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

		// Set tool tip data.
		(*it)->setToolTip( a_ValCont[*it] );

		// Update global properties.
		m_pWorkingArea->SetEditableObjectGlobalProp( *it, tool_tip_prop );
	}

	// Update properties.
	m_pWorkingArea->SetEditableObjectsProp( m_ObjectsCont, tool_tip_prop );
}

// Default constructor.
ChangeControlToolTipCommand::ChangeControlToolTipCommand()
: Command( ChangeToolTip_Control_Command )
{
	m_bIsUndoable = true;
}

// Destructor.
ChangeControlToolTipCommand::~ChangeControlToolTipCommand()
{
}

// Command working.
void
ChangeControlToolTipCommand::work( ActionData *a_pActionData )
{
	// Convert to corresponding action data.
	ActionDataToolTip *pActionData = static_cast<ActionDataToolTip*>( a_pActionData );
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

		// Set new tool tip data.
		(*it)->setToolTip( pActionData->getToolTipData() );

		// Update global properties.
		if( !(pActionData->getFromGlobalPropCallChecker()) )
			pWorkingArea->SetEditableObjectGlobalProp( *it, tool_tip_prop );
	}

	// Update properties.
	if( !(pActionData->getFromPropCallChecker()) )
		pWorkingArea->SetEditableObjectsProp( objectsCont, tool_tip_prop );
}

// Get undoable object.
Undoable*
ChangeControlToolTipCommand::getUndoable()
{
	return (new ChangeToolTipCommandUndoable( this ));
}

} // namespace GDTEditor
