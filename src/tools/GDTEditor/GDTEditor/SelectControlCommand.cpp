#include "SelectControlCommand.h"
#include "EditingEngine.h"
#include "WorkingAreaWindow.h"

namespace GDTEditor
{

// Default constructor.
SelectControlCommand::SelectControlCommand()
: Command( Select_Control_Command )
{
}

// Destructor.
SelectControlCommand::~SelectControlCommand()
{
}

// Command working.
void
SelectControlCommand::work( ActionData *a_pActionData )
{
	// Convert to corresponding action data.
	ActionDataSelect *pActionData = static_cast<ActionDataSelect*>( a_pActionData );
	if( !pActionData || !m_pDataStructure )
		return;

	// Get working area.
	WorkingAreaWindow *pWorkingArea = pActionData->getWorkingArea();

	wxRect updateRect( 0, 0, 0, 0 );

	GDT_EDIT_SHORT keyAccelerator = pActionData->getKeyAccelerator();

	// Deselect all selected objects if control key doesn't pressed.
	if( (keyAccelerator & Accel_Control) != Accel_Control )
	{
		GDTEditableObjectsCont_t selectedObjectsCont = m_pDataStructure->getSelected();
		updateRect = EditingEngine::getClippingRect( selectedObjectsCont );
		selectedObjectsCont.clear();
		m_pDataStructure->clearSelected();
	}

	// Get selection coordinates.
	GDT_Edit_Point StartPoint = pActionData->getStartPoint();
	GDT_Edit_Point EndPoint = pActionData->getEndPoint();

	// Get editable objects.
	GDTEditableObjectsCont_t editableObjectsCont;
	if( pActionData->getByCoordsSelectionChecker() )
	{
		if( (fabs( StartPoint.x() - EndPoint.x() ) <= MOUSE_UNUSABLE_DISTANCE) ||
			(fabs( StartPoint.y() - EndPoint.y() ) <= MOUSE_UNUSABLE_DISTANCE) )
		{
			m_pDataStructure->getEditableObjectsByCoords( editableObjectsCont, EndPoint, true );

			// Find object with minimal area.
			// Priority line: controls, lines, rest objects.
			findMinimalShape( editableObjectsCont );
		}
		else
		{
			m_pDataStructure->getEditableObjectsByCoords( editableObjectsCont, StartPoint, EndPoint,
														  pActionData->getSelectIntersectedChecker() );
		}
	}
	else
	{
		editableObjectsCont = pActionData->getEditableObjectsContainer();
	}

	if( editableObjectsCont.empty() )
	{
		if( pWorkingArea )
		{
			pWorkingArea->RefreshRect( updateRect );

			// Update property.
			pWorkingArea->SetEditableObjectProp();

			// Update global view.
			if( !(pActionData->getFromGlobalPropCallChecker()) )
				pWorkingArea->SelectRowsOfObgectsOfGlobalProp( m_pDataStructure->getSelected(), true );

			// If some selected object is exists enable edit menu and tool bar items.
			// In other case disable them.
			bool bEnable = !(m_pDataStructure->getSelected().empty());
			pWorkingArea->EnableCopyCut( bEnable );
			pWorkingArea->EnableDelete( bEnable );
		}

		return;
	}

	// Change coordinates of control.
	GDTEditableObjectsContIter_t it = editableObjectsCont.begin();
	GDTEditableObjectsContIter_t endIt = editableObjectsCont.end();
	for( ; it != endIt; ++it )
	{
/*
		if( !(*it)->isVisible() )
			continue;
*/

		if( pActionData->getByCoordsSelectionChecker() )
		{
			// Check key accelerator for simple or invert selection.
			if( !(*it)->isSelected() )
				m_pDataStructure->addToSelected( *it );
			else if( (keyAccelerator & Accel_Control) == Accel_Control )
				m_pDataStructure->removeFromSelected( *it );
		}
		else
		{
			if( !(*it)->isSelected() )
				m_pDataStructure->addToSelected( *it );
		}
	}

	// Get new update rect.
	updateRect.Union( EditingEngine::getClippingRect( editableObjectsCont ) );

	// Get selected objects rectangle.
	updateRect.Union( EditingEngine::getClippingRect( m_pDataStructure->getSelected() ) );

	if( pWorkingArea )
	{
		// Update view
		pWorkingArea->RefreshRect( updateRect );

		// Update properties.
		pWorkingArea->SetEditableObjectsProp( m_pDataStructure->getSelected() );

		// Update global view.
		if( !(pActionData->getFromGlobalPropCallChecker()) )
			pWorkingArea->SelectRowsOfObgectsOfGlobalProp( m_pDataStructure->getSelected(), true );

		// If some selected object is exists enable edit menu and tool bar items.
		// In other case disable them.
		bool bEnable = !(m_pDataStructure->getSelected().empty());
		pWorkingArea->EnableCopyCut( bEnable );
		pWorkingArea->EnableDelete( bEnable );
	}
}

// Find object with minimal area.
// Priority line: controls, lines, rest objects.
void
SelectControlCommand::findMinimalShape( GDTEditableObjectsCont_t &a_EditableObjectsCont )
{
	GDTEditableObject *pObject = GDT_NULL;

	GDTEditableObjectsCont_t controlsCont;
	GDTEditableObjectsCont_t linesCont;
	GDTEditableObjectsCont_t objectsCont;

	// Look through selectable objects to separate controls, lines and rest shapes.
	GDTEditableObjectsContIter_t it = a_EditableObjectsCont.begin();
	GDTEditableObjectsContIter_t endIt = a_EditableObjectsCont.end();
	for( ; it != endIt; ++it )
	{
		if( !(*it) )
			continue;

		// Check object type.
		if( ((*it)->getFamilyType() == control_fam_type) ||
			((*it)->getFamilyType() == cust_control_fam_type) )
			controlsCont.push_back( *it );
		else if( (*it)->getType() == Elem_Type_Dot )
			pObject = (*it);
		else if( (*it)->getType() == Elem_Type_Line )
			linesCont.push_back( *it );
		else
			objectsCont.push_back( *it );
	}

	if( !pObject )
	{
		GDT_EDIT_DOUBLE dMinimalArea = MAXIMAL_DOUBLE_VALUE;

		// Find smaller object.
		if( !(controlsCont.empty()) )
		{
			it = controlsCont.begin();
			endIt = controlsCont.end();
			for( ; it != endIt; ++it )
			{
				// Calculate area.
				GDT_EDIT_DOUBLE dArea = fabs( ((*it)->getWidth() * (*it)->getHeight()) );
				if( dMinimalArea > dArea )
				{
					pObject = *it;
					dMinimalArea = dArea;
				}
			}
		}
		else if( !(linesCont.empty()) )
		{
			it = linesCont.begin();
			endIt = linesCont.end();
			for( ; it != endIt; ++it )
			{
				// Calculate distance.
				GDT_EDIT_DOUBLE dArea = fabs( ((*it)->getWidth() * (*it)->getWidth() +
					(*it)->getHeight() * (*it)->getHeight()) );
				if( dMinimalArea > dArea )
				{
					pObject = *it;
					dMinimalArea = dArea;
				}
			}
		}
		else
		{
			it = objectsCont.begin();
			endIt = objectsCont.end();
			for( ; it != endIt; ++it )
			{
				// Calculate area.
				GDT_EDIT_DOUBLE dArea = fabs( ((*it)->getWidth() * (*it)->getHeight()) );
				if( dMinimalArea > dArea )
				{
					pObject = *it;
					dMinimalArea = dArea;
				}
			}
		}
	}

	// Clear containers.
	controlsCont.clear();
	linesCont.clear();
	objectsCont.clear();

	if( pObject )
	{
		a_EditableObjectsCont.clear();
		a_EditableObjectsCont.push_back( pObject );
	}
}

} // namespace GDTEditor
