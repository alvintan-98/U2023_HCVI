#pragma once

#include "GDTEditableObject.h"

namespace GDTEditor
{

// #define NOT_DRAW_UNVISIBLES

class GDTEditableDCElem : public GDTEditableObject
{
public:
	// Default constructor.
	GDTEditableDCElem();

	// Copy constructor.
	GDTEditableDCElem( const GDTEditableDCElem &a_Obj );

	// Virtual destructor (the base implementation should be in the child class).
	virtual ~GDTEditableDCElem();

	// Assignment operator.
	GDTEditableDCElem& operator=( const GDTEditableDCElem &a_Obj );

	// For color.
	virtual void setColorIndex( Color_Index a_ColorInrex );

	// For text font.
	virtual void setTextFontFamily( Font_Family a_TextFontFam );

	// Set data from string.
	// In error case should throw IncorrectDataStringExpt exception.
	virtual void setDataFromString( const std::string &a_strDataString,
									const GDT_Edit_Point &a_ShiftPoint = GDT_Edit_Point( 0.0, 0.0 ) );

	// Set data to string.
	virtual std::string setDataInString( const std::string &a_strSpacing = "",
										 bool a_bFromCopyCut = false,
										 const GDT_Edit_Point &a_ShiftPoint =
										 GDT_Edit_Point( INCORRECT_POINT_COORD, INCORRECT_POINT_COORD ) );

/*
	// Draw GDT control.
	virtual void draw( wxDC &a_DrawingDC, bool a_bSelected = false, const GDT_Edit_Point &a_ShiftPoint = GDT_Edit_Point( 0.0, 0.0 ) ) const;
*/

protected:
	// Current color.
	wxColor m_CurColor;

	// Current text font family.
	wxFontFamily m_CurFontFamily;
};

} // namespace GDTEditor
