#include "EditingEngine.h"
#include "WorkingAreaWindow.h"

namespace GDTEditor
{

// Function to normalize points of rectangle.
void
EditingEngine::normalizeRectangle( GDT_Edit_Point &a_StartPoint, GDT_Edit_Point &a_EndPoint )
{
	GDT_EDIT_DOUBLE minX;
	GDT_EDIT_DOUBLE minY;
	GDT_EDIT_DOUBLE maxX;
	GDT_EDIT_DOUBLE maxY;

	// Get maximal and minimal coordinates of rectangle.
	minX = gdt_edit_min( a_StartPoint.x(), a_EndPoint.x() );
	minY = gdt_edit_min( a_StartPoint.y(), a_EndPoint.y() );
	maxX = gdt_edit_max( a_StartPoint.x(), a_EndPoint.x() );
	maxY = gdt_edit_max( a_StartPoint.y(), a_EndPoint.y() );

	// Set new coordinates.
	a_StartPoint.x() = minX;
	a_StartPoint.y() = minY;
	a_EndPoint.x() = maxX;
	a_EndPoint.y() = maxY;
}

// Function to calculate clipping rectangle of received editable objects.
wxRect
EditingEngine::getClippingRect( const GDTEditableObjectsCont_t &a_EditableObjectsCont )
{
	wxRect updateRect( 0, 0, 0, 0 );

	// Combine update rect.
	GDTEditableObjectsContConstIter_t it = a_EditableObjectsCont.begin();
	GDTEditableObjectsContConstIter_t endIt = a_EditableObjectsCont.end();
	for( ; it != endIt; ++it )
	{
		wxRect objectRect = g_getUpdateRect( (*it), 0.0 );
		updateRect = updateRect.Union( objectRect );
	}

	updateRect.Inflate( (GDT_EDIT_INT)UPDATE_OFFSET );

	return updateRect;
}

// Default constructor.
EditingEngine::EditingEngine()
: m_pWorkingArea(GDT_NULL)
, m_pCommandEngine( GDT_NULL )
, m_pDataStructure( GDT_NULL )
, m_pGDTEditingEngine( GDT_NULL )
, m_pGridEngine( GDT_NULL )
, m_StartPoint( 0.0, 0.0 )
, m_CurrentPoint( 0.0, 0.0 )
, m_bIsCompleted( false )
, m_VertexType( no_vertex )
, m_EdgeType( no_edge )
{
}

// Copy constructor.
EditingEngine::EditingEngine( const EditingEngine &a_Obj )
: m_pWorkingArea( GDT_NULL )
, m_pCommandEngine( GDT_NULL )
, m_pDataStructure( GDT_NULL )
, m_pGDTEditingEngine( GDT_NULL )
, m_pGridEngine( GDT_NULL )
, m_StartPoint( 0.0, 0.0 )
, m_CurrentPoint( 0.0, 0.0 )
, m_bIsCompleted( false )
, m_VertexType( no_vertex )
, m_EdgeType( no_edge )
{
	m_pWorkingArea = a_Obj.m_pWorkingArea;
	m_pCommandEngine = a_Obj.m_pCommandEngine;
	m_pDataStructure = a_Obj.m_pDataStructure;
	m_pGDTEditingEngine = a_Obj.m_pGDTEditingEngine;
	m_pGridEngine = a_Obj.m_pGridEngine;
	m_EditingObjectsCont = a_Obj.m_EditingObjectsCont;
	m_StartPoint = a_Obj.m_StartPoint;
	m_CurrentPoint = a_Obj.m_CurrentPoint;
	m_bIsCompleted = a_Obj.m_bIsCompleted;
	m_VertexType = a_Obj.m_VertexType;
	m_EdgeType = a_Obj.m_EdgeType;
}

// Destructor.
EditingEngine::~EditingEngine()
{
	m_EditingObjectsCont.clear();
}

// Assignment operator.
EditingEngine&
EditingEngine::operator=( const EditingEngine &a_Obj )
{
	m_pWorkingArea = a_Obj.m_pWorkingArea;
	m_pCommandEngine = a_Obj.m_pCommandEngine;
	m_pDataStructure = a_Obj.m_pDataStructure;
	m_pGDTEditingEngine = a_Obj.m_pGDTEditingEngine;
	m_pGridEngine = a_Obj.m_pGridEngine;
	m_EditingObjectsCont.clear();
	m_EditingObjectsCont = a_Obj.m_EditingObjectsCont;
	m_StartPoint = a_Obj.m_StartPoint;
	m_CurrentPoint = a_Obj.m_CurrentPoint;
	m_bIsCompleted = a_Obj.m_bIsCompleted;
	m_VertexType = a_Obj.m_VertexType;
	m_EdgeType = a_Obj.m_EdgeType;

	return *this;
}

// Sets working area to update it during actions work.
void
EditingEngine::setWorkingArea( WorkingAreaWindow *a_pWorkingArea )
{
	m_pWorkingArea = a_pWorkingArea;
}

// Sets command engine.
void
EditingEngine::setCommandEngine( CommandEngine *a_pCommandEngine )
{
	m_pCommandEngine = a_pCommandEngine;
}

// Sets data structure.
void
EditingEngine::setDataStructure( DataStructure *a_pDataStructure )
{
	m_pDataStructure = a_pDataStructure;
}

// Set GDT editing engine.
void
EditingEngine::setGDTEditingEngine( GDTEditingEngine *a_pGDTEditingEngine )
{
	m_pGDTEditingEngine = a_pGDTEditingEngine;
}

// Sets grid engine.
void
EditingEngine::setGridEngine( GridEngine *a_pGridEngine )
{
	m_pGridEngine = a_pGridEngine;
}

// Sets editing object for future work.
void
EditingEngine::setEditingObjects( const GDTEditableObjectsCont_t &a_EditingObjectsCont )
{
	m_EditingObjectsCont.clear();
	m_EditingObjectsCont = a_EditingObjectsCont;
}

// Checks if editing already completed.
bool
EditingEngine::isEditingCompleted() const
{
	return m_bIsCompleted;
}

// Set selected vertex type.
void
EditingEngine::setVertexType( VertexType a_VertexType )
{
	m_VertexType = a_VertexType;
}

// Set selected edge type.
void
EditingEngine::setEdgeType( EdgeType a_EdgeType )
{
	m_EdgeType = a_EdgeType;
}

// Start working.
/*
This function should call end() immediately if m_bOneActionMode checker of
editable object is true.
*/
void
EditingEngine::start( const wxPoint &/*a_Point*/, GDT_EDIT_SHORT /*a_AccelData*/ )
{
}

// Continue working.
void
EditingEngine::process( const wxPoint &/*a_Point*/, GDT_EDIT_SHORT /*a_AccelData*/ )
{
}

// End working.
void
EditingEngine::end( const wxPoint &/*a_Point*/, GDT_EDIT_SHORT /*a_AccelData*/ )
{
	// TODO: Check if end mouse position is too closely to start mouse position return from function.
	// TODO: Process mouse click.
}

// Interrupt working.
void
EditingEngine::interrupt()
{
	m_bIsCompleted = true;

	// Update view.
	if( m_pWorkingArea )
		m_pWorkingArea->RefreshRect( g_getRectangleByPoints( m_StartPoint, m_CurrentPoint, UPDATE_OFFSET ) );

	m_StartPoint = m_CurrentPoint = GDT_Edit_Point( 0.0, 0.0 );
}

// Will work when some key accelerator is changed.
void
EditingEngine::acceleratorIsChanged( GDT_EDIT_SHORT /*a_AccelData*/, bool /*a_bPressed*/ )
{
}

// Draw action during process.
void
EditingEngine::draw( wxDC &/*a_DrawingDC*/ ) const
{
}

} // namespace GDTEditor
