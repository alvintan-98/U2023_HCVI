#pragma once

#include "EditingEngine.h"
#include "GDTEditingEngine.h"
#include "GDTEditableCustomControl.h"
#include "GDTEditableDCPicture.h"

namespace GDTEditor
{

class AddControlEngine : public EditingEngine
{
public:
	// Default constructor.
	AddControlEngine();

	// Copy constructor.
	AddControlEngine( const AddControlEngine &a_Obj );

	// Destructor.
	virtual ~AddControlEngine();

	// Assignment operator.
	AddControlEngine& operator=( const AddControlEngine &a_Obj );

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
	// Correct global IDs.
	void correctGlobalIDs();

	// Add elements to data structure or to custom state.
	void addElements( const GDTEditableSubDCElemsCont_t &a_ElementsCont,
					  const GDT_Edit_Point &a_ShiftPoint,
					  GDTEditingEngine::CustomDataRepresentation *a_pCustomDataRep = GDT_NULL );

private:
	// This is control pointer should be gets from received container.
	//For control adding command it should be only one control in the container.
	GDTEditableObject *m_pCurrObject;
};

} // namespace GDTEditor
