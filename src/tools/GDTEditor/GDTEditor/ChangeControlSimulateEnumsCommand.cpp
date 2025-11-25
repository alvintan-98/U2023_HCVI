#include "ChangeControlSimulateEnumsCommand.h"
#include "WorkingAreaWindow.h"

namespace GDTEditor
{

// Constructor.
ChangeSimulateEnumsCommandUndoable::ChangeSimulateEnumsCommandUndoable( ChangeControlSimulateEnumsCommand *a_pCommand )
: Undoable( a_pCommand )
, m_pWorkingArea( GDT_NULL )
{
}

// Destructor.
ChangeSimulateEnumsCommandUndoable::~ChangeSimulateEnumsCommandUndoable()
{
	m_ObjectsCont.clear();
	m_OldDataCont.clear();
	m_NewDataCont.clear();
}

// Save data before and after command work.
void
ChangeSimulateEnumsCommandUndoable::saveData( Undoable::SaveUndoableDataMode a_Mode, ActionData *a_pActionData )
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

		// Save old simulate enums data before command call.
		if( a_Mode == before_work )
			m_OldDataCont.insert( std::make_pair( *it, std::make_pair( (*it)->getSimulateEnumes(), (*it)->getWidth() ) ) );
		// Save new simulate enums data after command call.
		else if( a_Mode == after_work )
			m_NewDataCont.insert( std::make_pair( *it, std::make_pair( (*it)->getSimulateEnumes(), (*it)->getWidth() ) ) );
	}
}

// Undo action.
void
ChangeSimulateEnumsCommandUndoable::undo()
{
	// Set old simulate enums data.
	setValue( m_OldDataCont );
}

// Redo action.
void
ChangeSimulateEnumsCommandUndoable::redo()
{
	// Set new simulate enums data.
	setValue( m_NewDataCont );
}

// Set undoable value of control.
void
ChangeSimulateEnumsCommandUndoable::setValue( ObjectToDataCont_t &a_ValCont )
{
	if( m_ObjectsCont.empty() ||
		(m_ObjectsCont.size() != a_ValCont.size()) ||
		!m_pWorkingArea )
	{
		return;
	}

	wxRect updateRect( 0, 0, 0, 0 );

	GDTEditableObjectsContIter_t it = m_ObjectsCont.begin();
	GDTEditableObjectsContIter_t endIt = m_ObjectsCont.end();
	for( ; it != endIt; ++it )
	{
		if( !(*it) )
			continue;

		updateRect.Union( g_getRectangleByPoints( (*it)->getStartCoords(), (*it)->getEndCoords(), UPDATE_OFFSET ) );

		// Set width.
		(*it)->setWidth( a_ValCont[*it].second );

		// Set simulate enums data.
		(*it)->setSimulateEnumes( a_ValCont[*it].first );

		updateRect.Union( g_getRectangleByPoints( (*it)->getStartCoords(), (*it)->getEndCoords(), UPDATE_OFFSET ) );

		// Update global properties.
		m_pWorkingArea->SetEditableObjectGlobalProp( *it, simulate_enums_prop );
	}

	// Update properties.
	m_pWorkingArea->SetEditableObjectsProp( m_ObjectsCont, simulate_enums_prop );

	// Update view.
	m_pWorkingArea->RefreshRect( updateRect );
}

// Default constructor.
ChangeControlSimulateEnumsCommand::ChangeControlSimulateEnumsCommand()
: Command( ChangeSimulateEnums_Control_Command )
{
	m_bIsUndoable = true;
}

// Destructor.
ChangeControlSimulateEnumsCommand::~ChangeControlSimulateEnumsCommand()
{
}

// Command working.
void
ChangeControlSimulateEnumsCommand::work( ActionData *a_pActionData )
{
	// Convert to corresponding action data.
	ActionDataSimulateEnums *pActionData = static_cast<ActionDataSimulateEnums*>( a_pActionData );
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

		// Set new simulate enums data.
		(*it)->setSimulateEnumes( pActionData->getSimulateEnums() );

		// Update global properties.
		if( !(pActionData->getFromGlobalPropCallChecker()) )
			pWorkingArea->SetEditableObjectGlobalProp( *it, simulate_enums_prop );
	}

	// Update properties.
	if( !(pActionData->getFromPropCallChecker()) )
		pWorkingArea->SetEditableObjectsProp( objectsCont, simulate_enums_prop );
}

// Get undoable object.
Undoable*
ChangeControlSimulateEnumsCommand::getUndoable()
{
	return (new ChangeSimulateEnumsCommandUndoable( this ));
}

} // namespace GDTEditor
