#include "MoveEngine.h"
#include "CommandEngine.h"
#include "WorkingAreaWindow.h"

#include <algorithm>

namespace GDTEditor
{

// Static function to move objects.
void MoveEngine::moveObject( GDTEditableObject *&a_pObject,
							 const ObjectsCoordsCont_t &a_ObjectstoCoordsCont,
							 const GDT_Edit_Point &a_ShiftPoint )
{
	if( !a_pObject )
		return;

	// Find received object in container.
	ObjectCoords_t *pCoords = GDT_NULL;
	ObjectsCoordsContConstIter_t coordsIt = a_ObjectstoCoordsCont.find( a_pObject );
	if( coordsIt != a_ObjectstoCoordsCont.end() )
		pCoords = (*coordsIt).second;

	if( !pCoords )
		return;

	// Change coordinates of control.
	if( a_pObject->isEditableDataTypeSupported( elem_edit_coords_start ) ||
		a_pObject->isEditableDataTypeSupported( cntrl_edit_coords_start ) ||
		a_pObject->isEditableDataTypeSupported( pic_edit_offx ) ||
		a_pObject->isEditableDataTypeSupported( pic_edit_offy ) )
	{
		// Get editable object size.
		GDT_EDIT_DOUBLE objectWidth = a_pObject->getWidth();
		GDT_EDIT_DOUBLE objectHeight = a_pObject->getHeight();

		// Change only start coordinates, the end coordinates should be recalculated based on start coordinates.
		a_pObject->setStartCoords( pCoords->m_StartPoint + a_ShiftPoint );
		a_pObject->setEndCoords( a_pObject->getStartCoords().x() + objectWidth,
								 a_pObject->getStartCoords().y() + objectHeight );
	}
	else if( a_pObject->isEditableDataTypeSupported( cntrl_edit_coords ) ||
			 a_pObject->isEditableDataTypeSupported( elem_edit_coords ) ||
			 a_pObject->isEditableDataTypeSupported( elem_edit_coords_no_size ) )
	{
		// Get editable object size.
		GDT_EDIT_DOUBLE objectWidth = a_pObject->getWidth();
		GDT_EDIT_DOUBLE objectHeight = a_pObject->getHeight();

		// Just set start and end coordinates.
		GDT_Edit_Point startPoint = pCoords->m_StartPoint + a_ShiftPoint;
		GDT_Edit_Point endPoint = pCoords->m_EndPoint + a_ShiftPoint;
		if( a_pObject->getRectangularShapeChecker() )
			endPoint = GDT_Edit_Point( startPoint.x() + objectWidth, startPoint.y() + objectHeight );

		a_pObject->setStartCoords( startPoint );
		a_pObject->setEndCoords( endPoint );
	}
}

// Default constructor.
MoveEngine::MoveEngine()
: m_bDrawCopying( false )
{
}

// Copy constructor.
MoveEngine::MoveEngine( const MoveEngine &a_Obj )
: EditingEngine( a_Obj )
, m_bDrawCopying( false )
{
	m_bDrawCopying = a_Obj.m_bDrawCopying;
}

// Destructor.
MoveEngine::~MoveEngine()
{
	destroyObjectsCoordinates();

#ifndef DRAW_COPY_CONTOURS
	destroyAllCopyableObjects();
#endif
}

// Assignment operator.
MoveEngine&
MoveEngine::operator=( const MoveEngine &a_Obj )
{
	EditingEngine::operator=( a_Obj );
	m_bDrawCopying = a_Obj.m_bDrawCopying;

	return *this;
}

// Start working.
void
MoveEngine::start( const wxPoint &a_Point, GDT_EDIT_SHORT a_AccelData )
{
	m_bIsCompleted = false;

	// Get current editable object.
	if( m_EditingObjectsCont.empty() || !m_pCommandEngine )
	{
		m_bIsCompleted = true;
		return;
	}

	// Set startup point.
	m_StartPoint = m_CurrentPoint = a_Point;

	// Snap to grid.
	if( m_pGridEngine && (m_pGridEngine->getSnapToGridChecker() && ((a_AccelData & Accel_Shift) != Accel_Shift)) )
		m_StartPoint = m_pGridEngine->snapToGrid( m_StartPoint );

	// Initialize objects coordinates based on received editing objects.
	initializeObjectsCoords();

#ifndef DRAW_COPY_CONTOURS
	createCopyableObjects();
#endif

	// Set moving mode.
	GDTEditableObjectsContConstIter_t it = m_EditingObjectsCont.begin();
	GDTEditableObjectsContConstIter_t endIt = m_EditingObjectsCont.end();
	for( ; it != endIt; ++it )
	{
		if( *it )
			(*it)->setMovingMode( true );
	}

	// Move shapes.
	moveShapes( GDT_Edit_Point( 0.0, 0.0 ) );

	// Join new update rectangle with old one.
	wxRect updateRect = getAllShapesClippingRect();

	// Draw copying objects contours if control is pressed.
	if( (a_AccelData & Accel_Control) == Accel_Control )
	{
		m_bDrawCopying = true;
#ifndef DRAW_COPY_CONTOURS
		createOrDestroyControlObjects( m_bDrawCopying );
#endif
		updateRect.Union( getOriginalCoordsClippingRect() );
	}

	if( m_pGridEngine )
		updateRect.Inflate( g_roundToInt( m_pGridEngine->getGridSize() ) );

	// Update working area.
	if( m_pWorkingArea )
		m_pWorkingArea->RefreshRect( updateRect );
}

// Continue working.
void
MoveEngine::process( const wxPoint &a_Point, GDT_EDIT_SHORT a_AccelData )
{
	if( m_bIsCompleted )
	{
		interrupt();
		return;
	}

	// Save update rectangle before current point changing.
	wxRect updateRect = getAllShapesClippingRect();

	GDT_Edit_Point oldCurrentPoint = m_CurrentPoint;

	m_CurrentPoint = a_Point;

	// Snap to grid.
	if( m_pGridEngine && (m_pGridEngine->getSnapToGridChecker() && ((a_AccelData & Accel_Shift) != Accel_Shift)) )
		m_CurrentPoint = m_pGridEngine->snapToGrid( m_CurrentPoint );

	GDT_Edit_Point stepPoint = m_CurrentPoint - m_StartPoint;

	// Do not allow move object on negative coordinates.
	wxRect clippingRect = getOriginalCoordsClippingRect( 0.0, false );
	if( ((clippingRect.GetLeft() + stepPoint.x()) < 0) ||
		((clippingRect.GetTop() + stepPoint.y()) < 0) )
	{
		return;
	}

	// Move shapes.
	moveShapes( stepPoint );

	// Join new update rectangle with old one.
	updateRect.Union( getAllShapesClippingRect() );

	if( (oldCurrentPoint - m_CurrentPoint) == GDT_Edit_Point( 0.0, 0.0 ) )
		return;

	// Update view.
	if( m_pWorkingArea )
		m_pWorkingArea->RefreshRect( updateRect );
}

// End working.
void
MoveEngine::end( const wxPoint &a_Point, GDT_EDIT_SHORT a_AccelData )
{
	if( m_bIsCompleted )
	{
		interrupt();
		return;
	}

	wxRect updateRect = getAllShapesClippingRect();
	wxRect checkingRect = getAllShapesClippingRect( 0.0, false );

	// Restore shapes.
	restoreObjectsCoordinates();

#ifdef End_With_Shift
	// Set moving and current point.
	m_CurrentPoint = a_Point;
#endif

	updateRect.Union( getAllShapesClippingRect() );
	updateRect.Union( getOriginalCoordsClippingRect() );

#ifdef End_With_Shift
	// Snap to grid.
	if( m_pGridEngine && (m_pGridEngine->getSnapToGridChecker() && ((a_AccelData & Accel_Shift) != Accel_Shift)) )
		m_CurrentPoint = m_pGridEngine->snapToGrid( m_CurrentPoint );
#endif

/*
	// If start and end positions are very closely interrupt creating process.
	if( (fabs( m_StartPoint.x() - m_CurrentPoint.x() ) <= MOUSE_UNUSABLE_DISTANCE) &&
		(fabs( m_StartPoint.y() - m_CurrentPoint.y() ) <= MOUSE_UNUSABLE_DISTANCE) )
	{
		interrupt();
		return;
	}
*/

	// Unset moving mode.
	GDTEditableObjectsContConstIter_t it = m_EditingObjectsCont.begin();
	GDTEditableObjectsContConstIter_t endIt = m_EditingObjectsCont.end();
	for( ; it != endIt; ++it )
	{
		if( *it )
			(*it)->setMovingMode( false );
	}

#ifndef DRAW_COPY_CONTOURS
	destroyAllCopyableObjects();
#endif

	GDT_Edit_Point stepPoint = m_CurrentPoint - m_StartPoint;

	// Do not allow move object on negative coordinates.
	wxRect clippingRect = getOriginalCoordsClippingRect( 0.0, false );
	if( (clippingRect.GetLeft() + stepPoint.x()) < 0 )
	{
		stepPoint.x() -= (clippingRect.GetLeft() + stepPoint.x());
		if( m_pGridEngine && (m_pGridEngine->getSnapToGridChecker() && ((a_AccelData & Accel_Shift) != Accel_Shift)) )
			stepPoint = m_pGridEngine->snapToGrid( stepPoint );
	}
	if( (clippingRect.GetTop() + stepPoint.y()) < 0 )
	{
		stepPoint.y() -= (clippingRect.GetTop() + stepPoint.y());
		if( m_pGridEngine && (m_pGridEngine->getSnapToGridChecker() && ((a_AccelData & Accel_Shift) != Accel_Shift)) )
			stepPoint = m_pGridEngine->snapToGrid( stepPoint );
	}

	if( (clippingRect == checkingRect) && ((a_AccelData & Accel_Control) != Accel_Control) )
	{
		interrupt();
		return;
	}

	if( (a_AccelData & Accel_Control) == Accel_Control )
	{
#ifdef End_With_Shift
		// If start and end positions are very closely interrupt creating process.
		if( (fabs( m_StartPoint.x() - m_CurrentPoint.x() ) <= MOUSE_UNUSABLE_DISTANCE) &&
			(fabs( m_StartPoint.y() - m_CurrentPoint.y() ) <= MOUSE_UNUSABLE_DISTANCE) )
#else
		// If start and end positions are very closely interrupt creating process.
		GDT_Edit_Point distCheckPoint = a_Point;
		// Snap to grid.
		if( m_pGridEngine && (m_pGridEngine->getSnapToGridChecker() && ((a_AccelData & Accel_Shift) != Accel_Shift)) )
			distCheckPoint = m_pGridEngine->snapToGrid( distCheckPoint );
		if( (fabs( m_StartPoint.x() - distCheckPoint.x() ) <= MOUSE_UNUSABLE_DISTANCE) &&
			(fabs( m_StartPoint.y() - distCheckPoint.y() ) <= MOUSE_UNUSABLE_DISTANCE) )
#endif
		{
			ActionDataSelect actionDataSel;
			actionDataSel.setByCoordsSelectionChecker( true );
			// Create action data and call command to select controls.
			actionDataSel.setStartPoint( a_Point );
			actionDataSel.setEndPoint( a_Point );
			actionDataSel.setKeyAccelerator( a_AccelData );
			actionDataSel.setWorkingArea( m_pWorkingArea );

			interrupt();

			// Call invert selection.
			try
			{
				// Call command to select control.
				m_pCommandEngine->runCommand( Select_Control_Command, &actionDataSel );
			}
			catch( ErrorProcessor er )
			{
			}

			return;
		}

		if( !m_pCommandEngine )
		{
			interrupt();
			return;
		}

		// Copy controls.
		ActionDataCopyCutPaste actionDataCopyCutPaste;
		actionDataCopyCutPaste.setCopyCutShiftPoint( m_StartPoint );

		try
		{
			// Call command to copy controls.
			m_pCommandEngine->runCommand( Copy_Control_Command, &actionDataCopyCutPaste );
		}
		catch( ErrorProcessor er )
		{
		}

		std::string strClipboard = actionDataCopyCutPaste.getClipboard();

		// Paste controls.
		actionDataCopyCutPaste.setPasteShiftPoint( m_CurrentPoint );
		actionDataCopyCutPaste.setClipboard( strClipboard );
		actionDataCopyCutPaste.setDataStructure( m_pDataStructure );
		actionDataCopyCutPaste.setWorkingArea( m_pWorkingArea );
		actionDataCopyCutPaste.setCommandEngine( m_pCommandEngine );
		actionDataCopyCutPaste.setEditingEngine( m_pGDTEditingEngine );

		try
		{
			// Call command to paste controls.
			m_pCommandEngine->runCommand( Paste_Control_Command, &actionDataCopyCutPaste );
		}
		catch( ErrorProcessor er )
		{
		}
	}
	else
	{
		GDT_EDIT_DOUBLE distance = 0.0;
		if( m_pGridEngine && (m_pGridEngine->getSnapToGridChecker() && ((a_AccelData & Accel_Shift) != Accel_Shift)) )
		{
			if( m_pGridEngine->getGridSize() <= MOUSE_UNUSABLE_DISTANCE )
				distance = m_pGridEngine->getGridSize() / 2;
			else
				distance = MOUSE_UNUSABLE_DISTANCE;
		}

#ifdef End_With_Shift
		// If start and end positions are very closely interrupt creating process.
		if( (fabs( m_StartPoint.x() - m_CurrentPoint.x() ) <= MOUSE_UNUSABLE_DISTANCE) &&
			(fabs( m_StartPoint.y() - m_CurrentPoint.y() ) <= MOUSE_UNUSABLE_DISTANCE) )
#else
		// If start and end positions are very closely interrupt creating process.
		GDT_Edit_Point distCheckPoint = a_Point;
		// Snap to grid.
		if( m_pGridEngine && (m_pGridEngine->getSnapToGridChecker() && ((a_AccelData & Accel_Shift) != Accel_Shift)) )
			distCheckPoint = m_pGridEngine->snapToGrid( distCheckPoint );

		if( (fabs( m_StartPoint.x() - distCheckPoint.x() ) <= distance) &&
			(fabs( m_StartPoint.y() - distCheckPoint.y() ) <= distance) )
#endif
		{
			interrupt();
			return;
		}

		// Create action data and call command to move controls.
		ActionDataMove actionDataMove;
		actionDataMove.setMovingDistance( stepPoint );
		actionDataMove.setEditableObjectsContainer( m_EditingObjectsCont );
		actionDataMove.setWorkingArea( m_pWorkingArea );

		try
		{
			// Call command to move controls.
			m_pCommandEngine->runCommand( Move_Control_Command, &actionDataMove );
		}
		catch( ErrorProcessor er )
		{
		}
	}

	// Set editing in complete mode.
	m_bIsCompleted = true;

	m_bDrawCopying = false;

#ifndef DRAW_COPY_CONTOURS
	createOrDestroyControlObjects( m_bDrawCopying );
#endif

	// Update view.
	if( m_pWorkingArea )
		m_pWorkingArea->RefreshRect( updateRect );

	// Reset points.
	m_StartPoint = m_CurrentPoint = GDT_Edit_Point( 0.0, 0.0 );

	destroyObjectsCoordinates();

	// Set focus on working area.
	if( m_pWorkingArea )
		m_pWorkingArea->SetFocusIgnoringChildren();
}

// Will work when some key accelerator is changed.
void
MoveEngine::acceleratorIsChanged( GDT_EDIT_SHORT a_AccelData, bool a_bPressed )
{
	bool bOldDrawCopying = m_bDrawCopying;

	// Draw copying objects contours if control is pressed.
	if( (a_AccelData & Accel_Control) == Accel_Control )
		m_bDrawCopying = a_bPressed;

	if( bOldDrawCopying != m_bDrawCopying )
	{
#ifndef DRAW_COPY_CONTOURS
		createOrDestroyControlObjects( m_bDrawCopying );
#endif

		// Update working area.
		if( m_pWorkingArea )
			m_pWorkingArea->RefreshRect( getOriginalCoordsClippingRect() );
	}
}

// Draw action during process.
void
MoveEngine::draw( wxDC &a_DrawingDC ) const
{
	// Draw copying objects contours.
	if( m_bDrawCopying && !m_bIsCompleted )
	{
#ifndef DRAW_COPY_CONTOURS
		// Draw copyable objects.
		GDTEditableObjectsContConstIter_t it = m_CopyableObjectsCont.begin();
		GDTEditableObjectsContConstIter_t endIt = m_CopyableObjectsCont.end();
		for( ; it != endIt; ++it )
		{
			if( !(*it) )
				continue;

			(*it)->draw( a_DrawingDC );
		}
#else
		// Change color of selection.
		wxColor selColor( selected_red, selected_green, selected_blue );

		// Save brush and pen of current drawing dc.
		wxBrush oldBrush = a_DrawingDC.GetBrush();
		wxPen oldPen = a_DrawingDC.GetPen();

		// Set brush to draw selected vertexes.
		a_DrawingDC.SetBrush( *wxTRANSPARENT_BRUSH );
		a_DrawingDC.SetPen( wxPen( selColor, 1, wxSOLID ) );

		ObjectsCoordsContConstIter_t it = m_ObjectstoCoordsCont.begin();
		ObjectsCoordsContConstIter_t endIt = m_ObjectstoCoordsCont.end();
		for( ; it != endIt; ++it )
		{
			if( !((*it).second) )
				continue;

			// Draw copying shapes.
			if( ((*it).second->m_bRectangular) )
			{
				// Draw rectangle.
				a_DrawingDC.DrawRectangle( getRectByOriginalCoords( (*it).second ) );
			}
			else
			{
				// Draw line.
				a_DrawingDC.DrawLine( (*it).second->m_StartPoint, (*it).second->m_EndPoint );
			}
		}

		// Restore brush and pen after drawing.
		a_DrawingDC.SetBrush( oldBrush );
		a_DrawingDC.SetPen( oldPen );
#endif
	}
}

// Interrupt working.
void
MoveEngine::interrupt()
{
	m_bDrawCopying = false;

	wxRect updateRect = getAllShapesClippingRect();
	// Do not snap to grid.
	restoreObjectsCoordinates();
	updateRect.Union( getAllShapesClippingRect() );

	updateRect.Union( getOriginalCoordsClippingRect() );

	m_StartPoint = updateRect.GetLeftTop();
	m_CurrentPoint = updateRect.GetBottomRight();

	destroyObjectsCoordinates();

#ifndef DRAW_COPY_CONTOURS
	destroyAllCopyableObjects();
#endif

	// Unset moving mode.
	GDTEditableObjectsContConstIter_t it = m_EditingObjectsCont.begin();
	GDTEditableObjectsContConstIter_t endIt = m_EditingObjectsCont.end();
	for( ; it != endIt; ++it )
	{
		if( *it )
			(*it)->setMovingMode( false );
	}

	EditingEngine::interrupt();
}

// Initialize shapes based on received editing objects.
void
MoveEngine::initializeObjectsCoords()
{
	destroyObjectsCoordinates();

	GDTEditableObjectsContConstIter_t it = m_EditingObjectsCont.begin();
	GDTEditableObjectsContConstIter_t endIt = m_EditingObjectsCont.end();
	for( ; it != endIt; ++it )
	{
		if( !(*it) )
			continue;

		// Create moving shape.
		ObjectCoords_t *pShape = GDT_NULL;
		try
		{
			pShape = new ObjectCoords_t;
			pShape->m_StartPoint = (*it)->getStartCoords();
			// For dot shape checker.
			pShape->m_bConstantSize = (*it)->getConstantSizeChecker();
			if( pShape->m_bConstantSize )
			{
				pShape->m_ShiftPoint = (*it)->getShiftPoint();
				pShape->m_StartPoint += pShape->m_ShiftPoint;
			}
			pShape->m_bCentered = (*it)->getCenteredShapeChecker();
			pShape->m_Width = (*it)->getWidth();
			pShape->m_Height = (*it)->getHeight();
			pShape->m_EndPoint = (*it)->getEndCoords();
			// Just for copying objects drawing.
			pShape->m_bRectangular = ((*it)->getConstantSizeChecker() ||
									  (*it)->getRectangularShapeChecker());
		}
		catch( std::bad_alloc const& )
		{
			continue;
		}

		// Set coordinates of editable object in corresponding container.
		m_ObjectstoCoordsCont.insert( std::make_pair( *it, pShape ) );
	}
}

// Function to move shapes.
void
MoveEngine::moveShapes( const GDT_Edit_Point &a_ShiftPoint )
{
	// Move shapes.
	std::for_each( m_EditingObjectsCont.begin(),
				   m_EditingObjectsCont.end(),
				   MoveShapesByStep( a_ShiftPoint,
									 m_ObjectstoCoordsCont ) );
}

// Function to restore shapes.
void
MoveEngine::restoreObjectsCoordinates()
{
	// Restore and clear rectangular shapes.
	ObjectsCoordsContIter_t it = m_ObjectstoCoordsCont.begin();
	ObjectsCoordsContIter_t endIt = m_ObjectstoCoordsCont.end();
	for( ; it != endIt; ++it )
	{
		if( !((*it).first) || !((*it).second) )
			continue;

		// Restore coordinates.
		(*it).first->setStartCoords( (*it).second->m_StartPoint );
		(*it).first->setEndCoords( (*it).second->m_EndPoint );
	}
}

// Function to destroy shapes.
void
MoveEngine::destroyObjectsCoordinates()
{
	// Destroy and clear rectangular shapes.
	std::for_each( m_ObjectstoCoordsCont.begin(),
				   m_ObjectstoCoordsCont.end(),
				   destroySavedCoords );
	m_ObjectstoCoordsCont.clear();
}

// Calculates and returns clipping rect for all types of shapes.
wxRect
MoveEngine::getAllShapesClippingRect( GDT_EDIT_DOUBLE a_InflateSize, bool a_bInflate ) const
{
	wxRect updateRect( 0, 0, 0, 0 );

	// Combine update rect.
	GDTEditableObjectsContConstIter_t it = m_EditingObjectsCont.begin();
	GDTEditableObjectsContConstIter_t endIt = m_EditingObjectsCont.end();
	for( ; it != endIt; ++it )
	{
		if( !(*it) )
			continue;

		wxRect objectRect = g_getUpdateRect( (*it), 0.0, a_bInflate );
		updateRect = updateRect.Union( objectRect );
	}

	if( a_InflateSize != 0.0 )
		updateRect.Inflate( (GDT_EDIT_INT)a_InflateSize );

	return updateRect;
}

// Calculates and returns clipping rect for shapes original coordinates.
wxRect
MoveEngine::getOriginalCoordsClippingRect( GDT_EDIT_DOUBLE a_InflateSize, bool a_bInflate ) const
{
	wxRect updateRect( 0, 0, 0, 0 );

	// Combine update rect.
	ObjectsCoordsContConstIter_t it = m_ObjectstoCoordsCont.begin();
	ObjectsCoordsContConstIter_t endIt = m_ObjectstoCoordsCont.end();
	for( ; it != endIt; ++it )
	{
		if( !((*it).second) )
			continue;

		updateRect = updateRect.Union( getRectByOriginalCoords( (*it).second, a_bInflate ) );
	}

	if( a_InflateSize != 0.0 )
		updateRect.Inflate( (GDT_EDIT_INT)a_InflateSize );

	return updateRect;
}

// Calculate and return rectangle based on shape original coordinates.
wxRect
MoveEngine::getRectByOriginalCoords( ObjectCoords_t *a_pShapeCoords, bool a_bInflate ) const
{
	if( !a_pShapeCoords )
		return wxRect( 0, 0, 0, 0 );

	GDT_Edit_Point startPoint = a_pShapeCoords->m_StartPoint;
	GDT_Edit_Point endPoint = a_pShapeCoords->m_EndPoint;
	if( a_pShapeCoords->m_bConstantSize )
		startPoint -= a_pShapeCoords->m_ShiftPoint;
	if( a_pShapeCoords->m_bCentered )
	{
		startPoint -= a_pShapeCoords->m_ShiftPoint;
		endPoint = GDT_Edit_Point( startPoint.x() + a_pShapeCoords->m_Width,
								   startPoint.y() + a_pShapeCoords->m_Height );
	}

	return g_getRectangleByPoints( startPoint, endPoint, 0.0, a_bInflate );
}

#ifndef DRAW_COPY_CONTOURS
// Functions to manipulate with copyable objects.
void
MoveEngine::createCopyableObjects()
{
	destroyAllCopyableObjects();

	// Save selected objects in clipboard.
	std::string strData;
	save( m_pDataStructure, strData, true );

	// Load objects from clipboard.
	load( m_pWorkingArea, m_pGDTEditingEngine, GDT_NULL,
		  strData, GDT_Edit_Point( 0.0, 0.0 ), false );

	// Set copyable objects.
	m_CopyableObjectsCont = m_CreatedObjectsCont;

	// Separate control objects.
	GDTEditableObjectsContIter_t it = m_CopyableObjectsCont.begin();
	GDTEditableObjectsContIter_t endIt = m_CopyableObjectsCont.end();
	for( ; it != endIt; ++it )
	{
		if( !(*it) || ((*it)->getFamilyType() != control_fam_type) )
			continue;

		// Destroy control.
		(*it)->destroyEditingObject();

		// Add object to controls container.
		m_ControlObjectsCont.push_back( *it );
	}
}

void
MoveEngine::destroyAllCopyableObjects()
{
	std::for_each( m_CopyableObjectsCont.begin(),
				   m_CopyableObjectsCont.end(),
				   destroyCopyableObject );
	m_CopyableObjectsCont.clear();

	m_ControlObjectsCont.clear();
}

void
MoveEngine::createOrDestroyControlObjects( bool a_bCreate )
{
	GDTEditableObjectsContIter_t it = m_ControlObjectsCont.begin();
	GDTEditableObjectsContIter_t endIt = m_ControlObjectsCont.end();
	for( ; it != endIt; ++it )
	{
		if( !(*it) )
			continue;

		// Create or destroy control.
		if( a_bCreate )
			(*it)->createEditingObject();
		else
			(*it)->destroyEditingObject();
	}
}
#endif

} // namespace GDTEditor
