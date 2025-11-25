#include "AddControlEngine.h"
#include "CommandEngine.h"
#include "WorkingAreaWindow.h"
#include "GDTEditableDCElem.h"

namespace GDTEditor
{

// Default constructor.
AddControlEngine::AddControlEngine()
: m_pCurrObject( GDT_NULL )
{
}

// Copy constructor.
AddControlEngine::AddControlEngine( const AddControlEngine &a_Obj )
: EditingEngine( a_Obj )
, m_pCurrObject( GDT_NULL )
{
	m_pCurrObject = a_Obj.m_pCurrObject;
}

// Destructor.
AddControlEngine::~AddControlEngine()
{
}

// Assignment operator.
AddControlEngine&
AddControlEngine::operator=( const AddControlEngine &a_Obj )
{
	EditingEngine::operator=( a_Obj );
	m_pCurrObject = a_Obj.m_pCurrObject;

	return *this;
}

// Start working.
void
AddControlEngine::start( const wxPoint &a_Point, GDT_EDIT_SHORT a_AccelData )
{
	m_bIsCompleted = false;

	// Get current editable object.
	if( (m_EditingObjectsCont.size() != 1) ||
		!(*(m_EditingObjectsCont.begin())) )
	{
		m_bIsCompleted = true;
		return;
	}
	m_pCurrObject = *(m_EditingObjectsCont.begin());

	// Set startup point.
	m_StartPoint = a_Point;

	if( m_pCurrObject->getConstantSizeChecker() &&
		(m_pCurrObject->getAllowShiftPointOnCreateChecker()) )
	{
		// Shift creating point to move start point to mouse position.
		m_StartPoint += m_pCurrObject->getShiftPoint();
	}

	// Snap to grid.
	if( m_pGridEngine && (m_pGridEngine->getSnapToGridChecker() && ((a_AccelData & Accel_Shift) != Accel_Shift)) )
		m_StartPoint = m_pGridEngine->snapToGrid( m_StartPoint );

	m_CurrentPoint = m_StartPoint;

	// Call end if editing object can be created by one point.
	if( m_pCurrObject->getConstantSizeChecker() )
		end( a_Point );
}

// Continue working.
void
AddControlEngine::process( const wxPoint &a_Point, GDT_EDIT_SHORT a_AccelData )
{
	if( !m_pCurrObject || m_bIsCompleted )
		return;

	// Save update rectangle before current point changing.
	wxRect updateRect = g_getRectangleByPoints( m_StartPoint, m_CurrentPoint, UPDATE_OFFSET );

	GDT_Edit_Point oldCurrentPoint = m_CurrentPoint;

	// Set current point.
	m_CurrentPoint = a_Point;

	// Snap to grid.
	if( m_pGridEngine && (m_pGridEngine->getSnapToGridChecker() && ((a_AccelData & Accel_Shift) != Accel_Shift)) )
		m_CurrentPoint = m_pGridEngine->snapToGrid( m_CurrentPoint );

	// Join new update rectangle with old one.
	updateRect.Union( g_getRectangleByPoints( m_StartPoint, m_CurrentPoint, UPDATE_OFFSET ) );

	if( (oldCurrentPoint - m_CurrentPoint) == GDT_Edit_Point( 0.0, 0.0 ) )
		return;

	// Update view.
	if( m_pWorkingArea )
		m_pWorkingArea->RefreshRect( updateRect );
}

// End working.
void
AddControlEngine::end( const wxPoint &a_Point, GDT_EDIT_SHORT a_AccelData )
{
	if( !m_pCurrObject || m_bIsCompleted )
	{
		interrupt();
		return;
	}

#ifdef End_With_Shift
	// Set current point.
	m_CurrentPoint = a_Point;

	// Snap to grid.
	if( m_pGridEngine && (m_pGridEngine->getSnapToGridChecker() && ((a_AccelData & Accel_Shift) != Accel_Shift)) )
		m_CurrentPoint = m_pGridEngine->snapToGrid( m_CurrentPoint );
#endif

	// If start and end positions are very closely interrupt creating process.
	if( !(m_pCurrObject->getConstantSizeChecker()) )
	{
#ifdef End_With_Shift
			// If start and end positions are very closely interrupt creating process.
		if( (fabs( m_StartPoint.x() - m_CurrentPoint.x() ) <= MOUSE_UNUSABLE_DISTANCE) &&
			(fabs( m_StartPoint.y() - m_CurrentPoint.y() ) <= MOUSE_UNUSABLE_DISTANCE) )
		{
			interrupt();
			return;
		}
		else if( m_pCurrObject->getRectangularShapeChecker() )
		{
			if( (fabs( m_StartPoint.x() - m_CurrentPoint.x() ) <= MOUSE_UNUSABLE_DISTANCE) ||
				(fabs( m_StartPoint.y() - m_CurrentPoint.y() ) <= MOUSE_UNUSABLE_DISTANCE) )
			{
				interrupt();
				return;
			}
		}
#else
		// If start and end positions are very closely interrupt creating process.
		GDT_Edit_Point distCheckPoint = a_Point;
		// Snap to grid.
		if( m_pGridEngine && (m_pGridEngine->getSnapToGridChecker() && ((a_AccelData & Accel_Shift) != Accel_Shift)) )
			distCheckPoint = m_pGridEngine->snapToGrid( distCheckPoint );

		if( (fabs( m_StartPoint.x() - distCheckPoint.x() ) <= MOUSE_UNUSABLE_DISTANCE) &&
			(fabs( m_StartPoint.y() - distCheckPoint.y() ) <= MOUSE_UNUSABLE_DISTANCE) )
		{
			interrupt();
			return;
		}
		else if( m_pCurrObject->getRectangularShapeChecker() )
		{
			if( (fabs( m_StartPoint.x() - distCheckPoint.x() ) <= MOUSE_UNUSABLE_DISTANCE) ||
				(fabs( m_StartPoint.y() - distCheckPoint.y() ) <= MOUSE_UNUSABLE_DISTANCE) )
			{
				interrupt();
				return;
			}
		}
#endif
	}

	if( m_pCommandEngine )
	{
		// If control is rectangular normalize rectangle coordinates.
		if( m_pCurrObject->getRectangularShapeChecker() )
			normalizeRectangle( m_StartPoint, m_CurrentPoint );

		if( m_pCurrObject->getConstantSizeChecker() &&
			(m_pCurrObject->getAllowShiftPointOnCreateChecker()) &&
			m_pGridEngine && (m_pGridEngine->getSnapToGridChecker() &&
			((a_AccelData & Accel_Shift) != Accel_Shift)) )
		{
			// Do not allow to create objects with negative coordinate.
			// This code will not processed if shift key is pressed or if snap to grid is turned off.
			GDT_EDIT_DOUBLE gridSize = m_pWorkingArea->GetGridSize();
			if( gridSize > 0.0 )
			{
				GDT_Edit_Point shiftPoint = m_pCurrObject->getShiftPoint();
				if( (m_StartPoint.x() - shiftPoint.x()) < 0.0 )
					m_StartPoint.x() += gridSize;
				if( (m_StartPoint.y() - shiftPoint.y()) < 0.0 )
					m_StartPoint.y() += gridSize;
			}
		}

		// Check if application in create custom object mode or not
		//and if added object is not a DC element.
		Control_Family_Type famType = m_pCurrObject->getFamilyType();
		if( m_pGDTEditingEngine->getInCreateCustomMode() &&
			(famType != dc_elem_fam_type) )
		{
			// Check current editing object type: it should be custom control or DC picture.
			if( (famType == cust_control_fam_type) ||
				(famType == dc_picture_fam_type) )
			{
				// In create custom object mode decrement current ID index.
				--g_iControlsCurrID;

				// Add custom control to the data structure or to custom control object.
				if( famType == cust_control_fam_type )
				{
					GDTEditableCustomControl *pCustControl = static_cast<GDTEditableCustomControl*>( m_pCurrObject );
					if( pCustControl )
					{
						GDTEditableSubDCPicturesCont_t picturesCont = pCustControl->getSubPicturesCont();

						// Get custom states count of current custom control.
						int iCurrentObjectsCustomStatesCount = (int)(picturesCont.size());

						// Get current state and states count of created custom object.
						int iCurrCustomState = m_pGDTEditingEngine->getCurrentCustomState();
						int iCustomStatesCount = m_pGDTEditingEngine->getCustomStatesCount();

						// Calculate count of incremented states and add them to created custom object.
						int iIncrementedStatesCount = iCurrCustomState +
													  iCurrentObjectsCustomStatesCount -
													  iCustomStatesCount;
						if( iIncrementedStatesCount > 0 )
							m_pGDTEditingEngine->incrementCustomStates( iIncrementedStatesCount );

						GDTEditableSubDCPicturesContIter_t it = picturesCont.begin();
						GDTEditableSubDCPicturesContIter_t beginIt = picturesCont.begin();
						GDTEditableSubDCPicturesContIter_t endIt = picturesCont.end();
						int iCustomDataRepIndex = iCurrCustomState + 1;
						for( ; it != endIt; ++it )
						{
							if( !(*it) )
								continue;

							// Add to data structure if this is a first state.
							if( it == beginIt )
							{
								addElements( (*it)->getSubElementsCont(),
											 m_StartPoint - m_pCurrObject->getShiftPoint(),
											 GDT_NULL );
							}
							else
							{
								// Get custom state representation data.
								GDTEditingEngine::CustomDataRepresentation *pCustomStateRep =
									m_pGDTEditingEngine->getCustomStateRepByState( iCustomDataRepIndex );
								++iCustomDataRepIndex;
								if( !pCustomStateRep )
									continue;
								addElements( (*it)->getSubElementsCont(),
											 m_StartPoint - m_pCurrObject->getShiftPoint(),
											 pCustomStateRep );
							}
						}
					}
				}
				// Add DC picture to the data structure.
				else if( famType == dc_picture_fam_type )
				{
					GDTEditableDCPicture *pDCPicture = static_cast<GDTEditableDCPicture*>( m_pCurrObject );
					if( pDCPicture )
						addElements( pDCPicture->getSubElementsCont(),
									 m_StartPoint - m_pCurrObject->getShiftPoint(),
									 GDT_NULL );
				}

				// Remove current editing object.
				delete m_pCurrObject;
				m_pCurrObject = GDT_NULL;
			}
		}
		else
		{
			// Create action data and call command to add control.
			ActionDataAdd actionData;
			actionData.setStartPoint( m_StartPoint );
			actionData.setEndPoint( m_CurrentPoint );
			actionData.setCommandEngine( m_pCommandEngine );
			actionData.setDataStructure( m_pDataStructure );
			actionData.setEditableObjectsContainer( m_EditingObjectsCont );
			if( m_EditingObjectsCont.size() == 1 )
			{
				ActionData::CoordsData_t coordsData;
				coordsData.m_StartPoint = m_StartPoint;
				coordsData.m_EndPoint = m_CurrentPoint;
				ActionData::ObjectToCoordsCont_t objectToCoordsCont;
				objectToCoordsCont.insert( std::make_pair( *(m_EditingObjectsCont.begin()), coordsData ) );
				actionData.setObjectToCoordsCont( objectToCoordsCont );
				objectToCoordsCont.clear();
			}
			actionData.setWorkingArea( m_pWorkingArea );

			try
			{
				// Call command to add editable control.
				m_pCommandEngine->runCommand( Add_Control_Command, &actionData );
			}
			catch( ErrorProcessor er )
			{
			}
		}
	}

	// Set editing in complete mode.
	m_bIsCompleted = true;

	wxRect updateRect = g_getUpdateRect( m_pCurrObject );
	updateRect.Union( g_getRectangleByPoints( m_StartPoint, m_CurrentPoint, UPDATE_OFFSET ) );

	m_pCurrObject = GDT_NULL;

	// Update view.
	if( m_pWorkingArea )
		m_pWorkingArea->RefreshRect( updateRect );

	// Reset points.
	m_StartPoint = m_CurrentPoint = GDT_Edit_Point( 0.0, 0.0 );
}

// Interrupt working.
void
AddControlEngine::interrupt()
{
	// Correct global IDs.
	correctGlobalIDs();

	delete m_pCurrObject;
	m_pCurrObject = GDT_NULL;

	EditingEngine::interrupt();
}

// Draw action during process.
void
AddControlEngine::draw( wxDC &a_DrawingDC ) const
{
	if( !m_pCurrObject || m_bIsCompleted )
		return;

	// Do not draw rectangular or line control if distance between points is less than unusable distance.
	if( (m_StartPoint.x() == m_CurrentPoint.x()) &&
		(m_StartPoint.y() == m_CurrentPoint.y()) )
	{
		return;
	}

	/*
	// Draw nothing if constant size checker of editable control is true.
	if( !(m_pCurrObject->getConstantSizeChecker()) )
	{
		// Draw rectangle if rectangular shape checker in true.
		if( m_pCurrObject->getRectangularShapeChecker() )
		{
			// Draw rectangle.
			a_DrawingDC.SetBrush( *wxTRANSPARENT_BRUSH );
			wxRect drawingRect = g_getRectangleByPoints( m_StartPoint, m_CurrentPoint, 0.0 );
			a_DrawingDC.DrawRectangle( drawingRect.GetX(), drawingRect.GetY(),
									   drawingRect.GetWidth(), drawingRect.GetHeight() );
		}
		// In other cases draw line.
		else
		{
			// Draw line.
			a_DrawingDC.DrawLine( m_StartPoint, m_CurrentPoint );
		}
	}
	else */
	// Draw rectangle if rectangular shape checker in true.
	if( m_pCurrObject->getRectangularShapeChecker() ||
		m_pCurrObject->getConstantSizeChecker() )
	{
		if( (m_StartPoint.x() == m_CurrentPoint.x()) ||
			(m_StartPoint.y() == m_CurrentPoint.y()) )
		{
			return;
		}

		// Draw rectangle.
		a_DrawingDC.SetBrush( *wxTRANSPARENT_BRUSH );
		wxRect drawingRect = g_getRectangleByPoints( m_StartPoint, m_CurrentPoint, 0.0 );
		// Draw circle if circular shape checker in true.
		if( m_pCurrObject->getCircularShapeChecker() )
			a_DrawingDC.DrawEllipse( drawingRect.GetX(), drawingRect.GetY(),
									 drawingRect.GetWidth(), drawingRect.GetHeight() );
		else
			a_DrawingDC.DrawRectangle( drawingRect.GetX(), drawingRect.GetY(),
									   drawingRect.GetWidth(), drawingRect.GetHeight() );
	}
	// In other cases draw line.
	else
	{
		// Draw line.
		a_DrawingDC.DrawLine( m_StartPoint, m_CurrentPoint );
	}
}

// Correct global IDs.
void
AddControlEngine::correctGlobalIDs()
{
	// Check object type and decrement corresponding ID.
	if( m_pCurrObject )
	{
		if( (m_pCurrObject->getFamilyType() == control_fam_type) ||
			(m_pCurrObject->getFamilyType() == cust_control_fam_type) )
		{
			--g_iControlsCurrID;
		}
		else if( m_pCurrObject->getFamilyType() == dc_elem_fam_type )
		{
			--g_iElementsCurrID;
		}
		else if( m_pCurrObject->getFamilyType() == dc_picture_fam_type )
		{
			--g_iPicturesCurrID;
		}
	}
}

// Add elements to data structure or to custom state.
void
AddControlEngine::addElements( const GDTEditableSubDCElemsCont_t &a_ElementsCont,
							   const GDT_Edit_Point &a_ShiftPoint,
							   GDTEditingEngine::CustomDataRepresentation *a_pCustomDataRep )
{
	if( !m_pGDTEditingEngine || !m_pWorkingArea || !m_pCommandEngine )
		return;

	// New DC elements container.
	GDTEditableObjectsCont_t newDCElemsCont;

	GDTEditableSubDCElemsContConstIter_t it = a_ElementsCont.begin();
	GDTEditableSubDCElemsContConstIter_t endIt = a_ElementsCont.end();
	for( ; it != endIt; ++it )
	{
		if( !(*it) )
			continue;

		// Create new DC element based on received.
		GDTEditableObject *pObj = GDTEditingEngine::createEditableDCElement( m_pGDTEditingEngine,
																			 (*it)->getControlRepresentationObj(),
																			 *it, m_pWorkingArea );
		if( !pObj )
			continue;

		// Set corresponding coordinates in object.
		GDT_Edit_Point shiftPoint = a_ShiftPoint;
		if( pObj->getCenteredShapeChecker() )
			shiftPoint += pObj->getShiftPoint();

		pObj->setStartCoords( pObj->getStartCoords() + shiftPoint );
		pObj->setEndCoords( pObj->getEndCoords() + shiftPoint );

		newDCElemsCont.push_back( pObj );
	}

	// Call command to add new elements to data structure or to custom object.
	ActionDataAdd actionData;
	actionData.setCommandEngine( m_pCommandEngine );
	actionData.setDataStructure( m_pDataStructure );
	actionData.setEditableObjectsContainer( newDCElemsCont );
	actionData.setWorkingArea( m_pWorkingArea );
	actionData.setCustomDataRepChecker( true );
	actionData.setCustomDataRep( a_pCustomDataRep );

	try
	{
		if( a_pCustomDataRep )
			// Call command to add editable control.
			m_pCommandEngine->runCommandForState( Add_Control_Command, &actionData, a_pCustomDataRep );
		else
			// Call command to add editable control.
			m_pCommandEngine->runCommand( Add_Control_Command, &actionData );
	}
	catch( ErrorProcessor er )
	{
	}
}

} // namespace GDTEditor
