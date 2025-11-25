#pragma once

#include "GDTEditableControl.h"
#include "DataFileManager.h"

namespace GDTEditor
{

class GDTEditableDCPicture;

// Container of GDT editing controls.
typedef std::vector<GDTEditableDCPicture*> GDTEditableSubDCPicturesCont_t;
typedef GDTEditableSubDCPicturesCont_t::iterator GDTEditableSubDCPicturesContIter_t;
typedef GDTEditableSubDCPicturesCont_t::const_iterator GDTEditableSubDCPicturesContConstIter_t;

class GDTEditableCustomControl : public GDTEditableControl, public DataFileManager
{
protected:
	// Static member function to destroy members of pictures.
	static void destroySubPicture( GDTEditableDCPicture *a_pControl );

public:
	// Default constructor.
	GDTEditableCustomControl();

	// Copy constructor.
	GDTEditableCustomControl( const GDTEditableCustomControl &a_Obj );

	// Virtual destructor (the base implementation should be in the child class).
	virtual ~GDTEditableCustomControl();

	// Assignment operator.
	GDTEditableCustomControl& operator=( const GDTEditableCustomControl &a_Obj );

	// Set data from string.
	// In error case should throw IncorrectDataStringExpt exception.
	virtual void setDataFromString( const std::string &a_strDataString,
									const GDT_Edit_Point &a_ShiftPoint = GDT_Edit_Point( 0.0, 0.0 ) );

	// Set data to string.
	virtual std::string setDataInString( const std::string &a_strSpacing = "",
										 bool a_bFromCopyCut = false,
										 const GDT_Edit_Point &a_ShiftPoint =
										 GDT_Edit_Point( INCORRECT_POINT_COORD, INCORRECT_POINT_COORD ) );

	// Draw GDT control.
	virtual void draw( wxDC &a_DrawingDC, bool a_bSelected = false, const GDT_Edit_Point &a_ShiftPoint = GDT_Edit_Point( 0.0, 0.0 ) ) const;

	// Returns container of sub pictures.
	const GDTEditableSubDCPicturesCont_t& getSubPicturesCont() const;

protected:
/*
	// Calculate custom control size.
	virtual void setCustomControlSize();
*/

	// Function to destroy and clear sub controls.
	void destroyAndClearSubControls();

	// Load elements from representation data.
	virtual void loadFromRepData();

	// Load pictures from file data.
	void loadPictures( DataOfEditableObjects_t &a_PicturesCont );

protected:
	// Container of sub controls.
	GDTEditableSubDCPicturesCont_t m_GDTSubDCPicturesCont;

	// Width and height for drawing.
	GDT_EDIT_DOUBLE m_DrawingWidth;
	GDT_EDIT_DOUBLE m_DrawingHeight;
};

} // namespace GDTEditor
