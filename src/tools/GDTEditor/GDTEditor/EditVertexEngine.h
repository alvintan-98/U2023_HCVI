#pragma once

#include "EditingEngine.h"

namespace GDTEditor
{

class EditVertexEngine : public EditingEngine
{
public:
	// Default constructor.
	EditVertexEngine();

	// Copy constructor.
	EditVertexEngine( const EditVertexEngine &a_Obj );

	// Destructor.
	virtual ~EditVertexEngine();

	// Assignment operator.
	EditVertexEngine& operator=( const EditVertexEngine &a_Obj );

	// Start working.
	virtual void start( const wxPoint &a_Point, GDT_EDIT_SHORT a_AccelData = No_Accel );

	// Continue working.
	virtual void process( const wxPoint &a_Point, GDT_EDIT_SHORT a_AccelData = No_Accel );

	// End working.
	virtual void end( const wxPoint &a_Point, GDT_EDIT_SHORT a_AccelData = No_Accel );

	// Interrupt working.
	virtual void interrupt();

	// Draw action during process.
	virtual void draw( wxDC &a_DrawingDC ) const;

private:
	// Set correct object point based on selected vertex type.
	void setCorrectObjectPoints();

private:
	// This is control pointer should be gets from received container.
	//For vertex editing command it should be only one control in the container.
	GDTEditableObject *m_pCurrObject;

	GDT_Edit_Point m_ObjectStartPoint;
	GDT_Edit_Point m_ObjectEndPoint;
};

} // namespace GDTEditor
