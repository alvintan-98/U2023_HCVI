#pragma once

#include "GDTEditableDCElem.h"

namespace GDTEditor
{

class GDTEditableElemBox : public GDTEditableDCElem
{
public:
	// Default constructor.
	GDTEditableElemBox();

	// Copy constructor.
	GDTEditableElemBox( const GDTEditableElemBox &a_Obj );

	// Destructor.
	~GDTEditableElemBox();

	// Assignment operator.
	GDTEditableElemBox& operator=( const GDTEditableElemBox &a_Obj );

	// Draw GDT control.
	virtual void draw( wxDC &a_DrawingDC, bool a_bSelected = false, const GDT_Edit_Point &a_ShiftPoint = GDT_Edit_Point( 0.0, 0.0 ) ) const;

	// Check if given point over object area.
	virtual bool isPointOnObject( const GDT_Edit_Point &a_Point,
								  bool a_bCalculateMargins = false,
								  bool a_bForSelection = false ) const;
};

} // namespace GDTEditor
