#pragma once

#include "GDTEditableObject.h"
#include "GridEngine.h"

namespace GDTEditor
{

class WorkingAreaWindow;
class CommandEngine;
class DataStructure;
class GDTEditingEngine;

class EditingEngine
{
public:
	// Function to normalize points of rectangle.
	static void normalizeRectangle( GDT_Edit_Point &a_StartPoint, GDT_Edit_Point &a_EndPoint );

	// Function to calculate clipping rectangle of received editable objects.
	static wxRect getClippingRect( const GDTEditableObjectsCont_t &a_EditableObjectsCont );

	// Default constructor.
	EditingEngine();

	// Copy constructor.
	EditingEngine( const EditingEngine &a_Obj );

	// Destructor.
	virtual ~EditingEngine();

	// Assignment operator.
	EditingEngine& operator=( const EditingEngine &a_Obj );

	// Sets working area to update it during actions work.
	void setWorkingArea( WorkingAreaWindow *a_pWorkingArea );

	// Sets command engine.
	void setCommandEngine( CommandEngine *a_pCommandEngine );

	// Sets data structure.
	void setDataStructure( DataStructure *a_pDataStructure );

	// Set GDT editing engine.
	void setGDTEditingEngine( GDTEditingEngine *a_pGDTEditingEngine );

	// Sets grid engine.
	void setGridEngine( GridEngine *a_pGridEngine );

	// Sets editing object for future work.
	void setEditingObjects( const GDTEditableObjectsCont_t &a_EditingObjectsCont );

	// Checks if editing already completed.
	bool isEditingCompleted() const;

	// Set selected vertex type.
	void setVertexType( VertexType a_VertexType );

	// Set selected edge type.
	void setEdgeType( EdgeType a_EdgeType );

	// Start working.
	/*
	This function should call end() immediately if m_bOneActionMode checker of
	editable object is true.
	*/
	virtual void start( const wxPoint &a_Point, GDT_EDIT_SHORT a_AccelData = No_Accel );

	// Continue working.
	virtual void process( const wxPoint &a_Point, GDT_EDIT_SHORT a_AccelData = No_Accel );

	// End working.
	virtual void end( const wxPoint &a_Point, GDT_EDIT_SHORT a_AccelData = No_Accel );

	// Interrupt working.
	virtual void interrupt();

	// Will work when some key accelerator is changed.
	virtual void acceleratorIsChanged( GDT_EDIT_SHORT a_AccelData, bool a_bPressed = true );

	// Draw action during process.
	virtual void draw( wxDC &a_DrawingDC ) const;

protected:
	// Working area.
	WorkingAreaWindow *m_pWorkingArea;

	// Command engine.
	CommandEngine *m_pCommandEngine;

	// Data structure.
	DataStructure *m_pDataStructure;

	// GDT editing engine.
	GDTEditingEngine *m_pGDTEditingEngine;

	// Grid engine.
	GridEngine *m_pGridEngine;

	// Editable objects container.
	GDTEditableObjectsCont_t m_EditingObjectsCont;

	GDT_Edit_Point m_StartPoint;
	GDT_Edit_Point m_CurrentPoint;

	// Check if editing already completed.
	bool m_bIsCompleted;

	// Selected vertex type.
	VertexType m_VertexType;

	// Selected edge type.
	EdgeType m_EdgeType;
};

} // namespace GDTEditor
