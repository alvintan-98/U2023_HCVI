#include "ChangeControlTextPointsCommand.h"
#include "WorkingAreaWindow.h"

namespace GDTEditor
{

// Constructor.
ChangeTextPointsCommandUndoable::ChangeTextPointsCommandUndoable( ChangeControlTextPointsCommand *a_pCommand )
: Undoable( a_pCommand )
, m_pWorkingArea( GDT_NULL )
{
}

// Destructor.
ChangeTextPointsCommandUndoable::~ChangeTextPointsCommandUndoable()
{
	m_ObjectsCont.clear();
	m_OldDataCont.clear();
	m_NewDataCont.clear();
}

// Save data before and after command work.
void
ChangeTextPointsCommandUndoable::saveData( Undoable::SaveUndoableDataMode a_Mode, ActionData *a_pActionData )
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

		// Save old text points before command call.
		if( a_Mode == before_work )
			m_OldDataCont.insert( std::make_pair( *it, (*it)->getTextFontPoints() ) );
		// Save new text points after command call.
		else if( a_Mode == after_work )
			m_NewDataCont.insert( std::make_pair( *it, (*it)->getTextFontPoints() ) );
	}
}

// Undo action.
void
ChangeTextPointsCommandUndoable::undo()
{
	// Set old text points.
	setValue( m_OldDataCont );
}

// Redo action.
void
ChangeTextPointsCommandUndoable::redo()
{
	// Set new text points.
	setValue( m_NewDataCont );
}

// Set undoable value of control.
void
ChangeTextPointsCommandUndoable::setValue( ObjectToDataCont_t &a_ValCont )
{
	if( m_ObjectsCont.empty() ||
		(m_ObjectsCont.size() != a_ValCont.size()) ||
		!m_pWorkingArea )
	{
		return;
	}

	// Save old update rectangle.
	wxRect updateRect( 0, 0, 0, 0 );

	GDTEditableObjectsContIter_t it = m_ObjectsCont.begin();
	GDTEditableObjectsContIter_t endIt = m_ObjectsCont.end();
	for( ; it != endIt; ++it )
	{
		if( !(*it) )
			continue;

		// Save old update rectangle.
		updateRect.Union( g_getUpdateRect( *it ) );

		// Set text points.
		(*it)->setTextFontPoints( a_ValCont[*it] );

		// Get update rect after name changing.
		updateRect.Union( g_getUpdateRect( *it ) );

		// Update global properties.
		m_pWorkingArea->SetEditableObjectGlobalProp( *it, text_points_prop );
	}

	// Update properties.
	m_pWorkingArea->SetEditableObjectsProp( m_ObjectsCont, text_points_prop );

	// Update view.
	m_pWorkingArea->RefreshRect( updateRect );
}

// Default constructor.
ChangeControlTextPointsCommand::ChangeControlTextPointsCommand()
: Command( ChangeTextPoints_Control_Command )
{
	m_bIsUndoable = true;
}

// Destructor.
ChangeControlTextPointsCommand::~ChangeControlTextPointsCommand()
{
}

// Command working.
void
ChangeControlTextPointsCommand::work( ActionData *a_pActionData )
{
	// Convert to corresponding action data.
	ActionDataTextPoints *pActionData = static_cast<ActionDataTextPoints*>( a_pActionData );
	if( !pActionData )
		return;

	WorkingAreaWindow *pWorkingArea = pActionData->getWorkingArea();
	if( !pWorkingArea )
		return;

	// Get objects container.
	GDTEditableObjectsCont_t objectsCont = a_pActionData->getEditableObjectsContainer();

	if( objectsCont.empty() )
		return;

	wxRect updateRect( 0, 0, 0, 0 );

	GDTEditableObjectsContIter_t it = objectsCont.begin();
	GDTEditableObjectsContIter_t endIt = objectsCont.end();
	for( ; it != endIt; ++it )
	{
		if( !(*it) )
			continue;

		// Save old update rectangle.
		updateRect.Union( g_getUpdateRect( *it ) );

		// Set new text points.
		(*it)->setTextFontPoints( pActionData->getPoints() );

		// Get update rect after name changing.
		updateRect.Union( g_getUpdateRect( *it ) );

		// Update global properties.
		if( !(pActionData->getFromGlobalPropCallChecker()) )
			pWorkingArea->SetEditableObjectGlobalProp( *it, text_points_prop );
	}

	// Update properties.
	if( !(pActionData->getFromPropCallChecker()) )
		pWorkingArea->SetEditableObjectsProp( objectsCont, text_points_prop );

	// Update view.
	pWorkingArea->RefreshRect( updateRect );
}

// Get undoable object.
Undoable*
ChangeControlTextPointsCommand::getUndoable()
{
	return (new ChangeTextPointsCommandUndoable( this ));
}

} // namespace GDTEditor
