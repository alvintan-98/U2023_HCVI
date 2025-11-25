#include "AddControlCommand.h"
#include "CommandEngine.h"
#include "WorkingAreaWindow.h"

namespace GDTEditor
{

// Constructor.
AddCommandUndoable::AddCommandUndoable( AddControlCommand *a_pCommand )
: Undoable( a_pCommand )
, m_pDataStructure( GDT_NULL )
, m_pWorkingArea( GDT_NULL )
{
}

// Destructor.
AddCommandUndoable::~AddCommandUndoable()
{
	m_UndoableObjectsCont.clear();
}

// Save data before and after command work.
void
AddCommandUndoable::saveData( Undoable::SaveUndoableDataMode a_Mode, ActionData *a_pActionData )
{
	if( a_Mode == after_work )
	{
		// Get editable objects.
		m_UndoableObjectsCont = a_pActionData->getEditableObjectsContainer();
		m_pDataStructure = a_pActionData->getDataStructure();
		m_pWorkingArea = a_pActionData->getWorkingArea();
	}
}

// Undo action.
void
AddCommandUndoable::undo()
{
	removeObjects( m_UndoableObjectsCont, m_pDataStructure, m_pWorkingArea );
}

// Redo action.
void
AddCommandUndoable::redo()
{
	addObjects( m_UndoableObjectsCont, m_pDataStructure, m_pWorkingArea );
}

// Default constructor.
AddControlCommand::AddControlCommand()
: Command( Add_Control_Command )
{
	m_bIsUndoable = true;
}

// Destructor.
AddControlCommand::~AddControlCommand()
{
}

// Command working.
void
AddControlCommand::work( ActionData *a_pActionData )
{
	if( !m_pDataStructure || !a_pActionData )
		return;

	// Convert to corresponding action data.
	ActionDataAdd *pActionData = static_cast<ActionDataAdd*>( a_pActionData );
	if( !pActionData )
		return;

	// Get custom data representation checker.
	bool bCustomDataRepChecker = pActionData->getCustomDataRepChecker();

	// Get editable objects.
	GDTEditableObjectsCont_t editableObjectsCont = pActionData->getEditableObjectsContainer();
	ActionData::ObjectToCoordsCont_t objectToCoordsCont = pActionData->getObjectToCoordsCont();
	if( !bCustomDataRepChecker && (editableObjectsCont.size() != objectToCoordsCont.size()) )
		return;

	// Get custom data representation.
	GDTEditingEngine::CustomDataRepresentation *pCustomDataRep = GDT_NULL;
	if( bCustomDataRepChecker )
		pCustomDataRep = pActionData->getCustomDataRep();

	WorkingAreaWindow *pWorkingArea = pActionData->getWorkingArea();
	if( !pWorkingArea )
		return;

	GDTEditableObjectsContIter_t it = editableObjectsCont.begin();
	GDTEditableObjectsContIter_t endIt = editableObjectsCont.end();
	for( ; it != endIt; ++it )
	{
		if( !(*it) )
			continue;

		if( !bCustomDataRepChecker )
		{
			// Get coordinates data.
			ActionData::ObjectToCoordsContIter_t objToCoordsIt = objectToCoordsCont.find( *it );
			if( objToCoordsIt == objectToCoordsCont.end() )
				continue;

			GDT_Edit_Point actionDataStartPoint = objToCoordsIt->second.m_StartPoint;
			GDT_Edit_Point actionDataEndPoint = objToCoordsIt->second.m_EndPoint;

			// Don't allow to work with negative coordinates.
			if( actionDataStartPoint.x() < 0.0 )
				actionDataStartPoint.x() = 0.0;
			if( actionDataStartPoint.y() < 0.0 )
				actionDataStartPoint.y() = 0.0;
			if( actionDataEndPoint.x() < 0.0 )
				actionDataEndPoint.x() = 0.0;
			if( actionDataEndPoint.y() < 0.0 )
				actionDataEndPoint.y() = 0.0;

			// Set object data and create it.
			if( (*it)->getCenteredShapeChecker() )
				(*it)->setStartCoords( actionDataStartPoint + (*it)->getShiftPoint() );
			else
				(*it)->setStartCoords( actionDataStartPoint );
			(*it)->setEndCoords( actionDataEndPoint );
		}

		try
		{
			if( (*it)->getObjectChecker() )
			{
				(*it)->createObject();
				(*it)->prepareObject();
			}
			else
				(*it)->updateWorkingArea();

			if( bCustomDataRepChecker && pCustomDataRep )
			{
				pCustomDataRep->m_AllSavedObjects.push_back( *it );
			}
			else
			{
				// Add object into data structure.
				m_pDataStructure->addToStructure( (*it) );

				// Update global properties.
				pWorkingArea->SetEditableObjectGlobalProp( (*it) );
			}
		}
		catch( ErrorProcessor er )
		{
		}
	}

	if( !pCustomDataRep )
	{
		// Get command engine.
		CommandEngine *pCommandEngine = pActionData->getCommandEngine();
		if( !pCommandEngine )
			return;

		// Select created object.
		ActionDataSelect actionDataSel;
		actionDataSel.setByCoordsSelectionChecker( false );
		actionDataSel.setEditableObjectsContainer( editableObjectsCont );
		actionDataSel.setWorkingArea( pActionData->getWorkingArea() );
		try
		{
			pCommandEngine->runCommand( Select_Control_Command, &actionDataSel );
		}
		catch( ErrorProcessor er )
		{
		}

		// Set scrolling area.
		pWorkingArea->SetScrollingArea();

		// Update created custom control if application in corresponding mode.
		if( pWorkingArea->GetInCreateCustomMode() )
			pWorkingArea->ResetBoundaryBoxForCreatedCustomObject();
	}
}

// Get undoable object.
Undoable*
AddControlCommand::getUndoable()
{
	return (new AddCommandUndoable( this ));
}

} // namespace GDTEditor
