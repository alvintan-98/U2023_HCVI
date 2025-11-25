#include "WorkingAreaWindow.h"
#include "CommandEngine.h"
#include "EditingEngine.h"

namespace GDTEditor
{

// Default constructor.
Undoable::Undoable( Command *a_pCommand )
: m_pCommand( a_pCommand )
{
}

// Destructor.
Undoable::~Undoable()
{
}

// Save data before and after command work.
void
Undoable::saveData( SaveUndoableDataMode a_Mode, ActionData *a_pActionData )
{
}

// Undo action.
void
Undoable::undo()
{
}

// Redo action.
void
Undoable::redo()
{
}

// Save data for changeable coordinates.
void
Undoable::saveDataForObjectCoordinates( Undoable::SaveUndoableDataMode a_Mode, ActionData *a_pActionData,
									    WorkingAreaWindow *& a_pWorkingArea, bool &a_bFromProperties,
										CoordsToObjectCont_t &a_OldUndoableObjectCont,
										CoordsToObjectCont_t &a_NewUndoableObjectCont )
{
	if( !a_pActionData )
		return;

	// Get working area.
	a_pWorkingArea = a_pActionData->getWorkingArea();

	// Get from properties calling checker.
	a_bFromProperties = a_pActionData->getFromPropCallChecker();

	// Get objects container.
	GDTEditableObjectsCont_t objectsCont = a_pActionData->getEditableObjectsContainer();

	if( objectsCont.empty() )
		return;

	if( a_Mode == before_work )
		a_OldUndoableObjectCont.clear();
	else if( a_Mode == after_work )
		a_NewUndoableObjectCont.clear();

	GDTEditableObjectsContIter_t it = objectsCont.begin();
	GDTEditableObjectsContIter_t endIt = objectsCont.end();
	for( ; it != endIt; ++it )
	{
		if( !(*it) )
			continue;

		// Get coordinates of objects.
		CoordinatesToObject_t coordsToObj;
		coordsToObj.m_StartCoord = (*it)->getStartCoords();
		coordsToObj.m_EndCoord = (*it)->getEndCoords();
		coordsToObj.m_pObject = *it;
		if( (*it)->getConstantSizeChecker() )
			coordsToObj.m_StartCoord += (*it)->getShiftPoint();

		// Save old coordinates before moving.
		if( a_Mode == before_work )
			a_OldUndoableObjectCont.push_back( coordsToObj );
		// Save new coordinates after moving.
		else if( a_Mode == after_work )
			a_NewUndoableObjectCont.push_back( coordsToObj );
	}
}

// Function to change coordinates of objects.
void
Undoable::changeObjectsCoordinates( CoordsToObjectCont_t &a_CoordsToObjectsCont,
								    WorkingAreaWindow *a_pWorkingArea )
{
	// Get editable objects.
	GDTEditableObjectsCont_t editableObjectsCont;
	CoordsToObjectContIter_t it = a_CoordsToObjectsCont.begin();
	CoordsToObjectContIter_t endIt = a_CoordsToObjectsCont.end();
	for( ; it != endIt; ++it )
	{
		if( !((*it).m_pObject) )
			continue;

		editableObjectsCont.push_back( (*it).m_pObject );
	}

	// Get changeable objects clipping rectangle.
	wxRect updateRect = EditingEngine::getClippingRect( editableObjectsCont );

	// Change coordinates of object.
	it = a_CoordsToObjectsCont.begin();
	endIt = a_CoordsToObjectsCont.end();
	for( ; it != endIt; ++it )
	{
		if( !((*it).m_pObject) )
			continue;

		(*it).m_pObject->setStartCoords( (*it).m_StartCoord );
		(*it).m_pObject->setEndCoords( (*it).m_EndCoord );
	}

	// Get changeable objects clipping rectangle after changing.
	updateRect.Union( EditingEngine::getClippingRect( editableObjectsCont ) );

	if( a_pWorkingArea )
	{
		// Update working area.
		a_pWorkingArea->RefreshRect( updateRect );

		// Set scrolling area.
		a_pWorkingArea->SetScrollingArea();

		// Update created custom control if application in corresponding mode.
		if( a_pWorkingArea->GetInCreateCustomMode() )
			a_pWorkingArea->ResetBoundaryBoxForCreatedCustomObject();

		CoordsToObjectContIter_t it = a_CoordsToObjectsCont.begin();
		CoordsToObjectContIter_t endIt = a_CoordsToObjectsCont.end();
		for( ; it != endIt; ++it )
		{
			if( !(it->m_pObject) )
				continue;

			// Update global properties.
			a_pWorkingArea->SetEditableObjectGlobalProp( it->m_pObject, x1_prop );
			a_pWorkingArea->SetEditableObjectGlobalProp( it->m_pObject, y1_prop );
			a_pWorkingArea->SetEditableObjectGlobalProp( it->m_pObject, x2_prop );
			a_pWorkingArea->SetEditableObjectGlobalProp( it->m_pObject, y2_prop );
			a_pWorkingArea->SetEditableObjectGlobalProp( it->m_pObject, width_prop );
			a_pWorkingArea->SetEditableObjectGlobalProp( it->m_pObject, height_prop );
			a_pWorkingArea->SetEditableObjectGlobalProp( it->m_pObject, offset_x_prop );
			a_pWorkingArea->SetEditableObjectGlobalProp( it->m_pObject, offset_y_prop );
		}
	}

	// Update properties.
	a_pWorkingArea->SetEditableObjectsProp( editableObjectsCont, x1_prop );
	a_pWorkingArea->SetEditableObjectsProp( editableObjectsCont, y1_prop );
	a_pWorkingArea->SetEditableObjectsProp( editableObjectsCont, x2_prop );
	a_pWorkingArea->SetEditableObjectsProp( editableObjectsCont, y2_prop );
	a_pWorkingArea->SetEditableObjectsProp( editableObjectsCont, width_prop );
	a_pWorkingArea->SetEditableObjectsProp( editableObjectsCont, height_prop );
	a_pWorkingArea->SetEditableObjectsProp( editableObjectsCont, offset_x_prop );
	a_pWorkingArea->SetEditableObjectsProp( editableObjectsCont, offset_y_prop );

	editableObjectsCont.clear();
}

// Add objects to data structure.
void
Undoable::addObjects( GDTEditableObjectsCont_t &a_AddingObjectsCont,
					  DataStructure *a_pDataStructure,
					  WorkingAreaWindow *a_pWorkingArea )
{
	if( !a_pDataStructure )
		return;

	GDTEditableObjectsContIter_t it = a_AddingObjectsCont.begin();
	GDTEditableObjectsContIter_t endIt = a_AddingObjectsCont.end();
	for( ; it != endIt; ++it )
	{
		if( !(*it) )
			continue;

		// Add object to data structure.
		a_pDataStructure->addToStructure( *it );
	}

	// Get changeable objects clipping rectangle.
	wxRect updateRect = EditingEngine::getClippingRect( a_AddingObjectsCont );

	if( a_pWorkingArea )
	{
		// Update working area.
		a_pWorkingArea->RefreshRect( updateRect );

		// Set scrolling area.
		a_pWorkingArea->SetScrollingArea();

		// Update created custom control if application in corresponding mode.
		if( a_pWorkingArea->GetInCreateCustomMode() )
			a_pWorkingArea->ResetBoundaryBoxForCreatedCustomObject();

		// Update properties.
		a_pWorkingArea->SetEditableObjectsProp( a_pDataStructure->getSelected() );

		// Update global properties.
		a_pWorkingArea->SetEditableObjectsGlobalProp( a_AddingObjectsCont );

		// If some selected object is exists enable edit menu and tool bar items.
		// In other case disable them.
		bool bEnable = !(a_pDataStructure->getSelected().empty());
		a_pWorkingArea->EnableCopyCut( bEnable );
		a_pWorkingArea->EnableDelete( bEnable );

		// Deselect elements.
		clearSelectionFromAllObjects( a_pWorkingArea );
	}
}

// Remove objects from data structure.
void
Undoable::removeObjects( GDTEditableObjectsCont_t &a_RemovingObjectsCont,
						 DataStructure *a_pDataStructure,
						 WorkingAreaWindow *a_pWorkingArea )
{
	if( !a_pDataStructure )
		return;

	// Get changeable objects clipping rectangle.
	wxRect updateRect = EditingEngine::getClippingRect( a_RemovingObjectsCont );

	GDTEditableObjectsContIter_t it = a_RemovingObjectsCont.begin();
	GDTEditableObjectsContIter_t endIt = a_RemovingObjectsCont.end();
	for( ; it != endIt; ++it )
	{
		if( !(*it) )
			continue;

		// Remove object from data structure.
		a_pDataStructure->removeFromStructure( *it );
	}

	if( a_pWorkingArea )
	{
		// Update working area.
		a_pWorkingArea->RefreshRect( updateRect );

		// Set scrolling area.
		a_pWorkingArea->SetScrollingArea();

		// Update created custom control if application in corresponding mode.
		if( a_pWorkingArea->GetInCreateCustomMode() )
			a_pWorkingArea->ResetBoundaryBoxForCreatedCustomObject();

		// Update properties.
		a_pWorkingArea->SetEditableObjectsProp( a_pDataStructure->getSelected() );

		// Update global properties.
		GDTEditableObjectsContIter_t it = a_RemovingObjectsCont.begin();
		GDTEditableObjectsContIter_t endIt = a_RemovingObjectsCont.end();
		for( ; it != endIt; ++it )
		{
			if( !(*it) )
				continue;

			a_pWorkingArea->DeleteDataFromGlobalProp( *it );
		}

		// If some selected object is exists enable edit menu and tool bar items.
		// In other case disable them.
		bool bEnable = !(a_pDataStructure->getSelected().empty());
		a_pWorkingArea->EnableCopyCut( bEnable );
		a_pWorkingArea->EnableDelete( bEnable );

		// Deselect elements.
		clearSelectionFromAllObjects( a_pWorkingArea );
	}
}

// Clear selection from all objects.
void
Undoable::clearSelectionFromAllObjects( WorkingAreaWindow *a_pWorkingArea )
{
	if( !a_pWorkingArea )
		return;

	CommandEngine *pCommandEngine = a_pWorkingArea->GetCommandEngine();
	if( pCommandEngine )
	{
		// Deselect all objects.
		ActionData actionData;
		actionData.setWorkingArea( a_pWorkingArea );
		try
		{
			pCommandEngine->runCommand( Deselect_Control_Command, &actionData );
		}
		catch( ErrorProcessor er )
		{
		}
	}
}

} // namespace GDTEditor
