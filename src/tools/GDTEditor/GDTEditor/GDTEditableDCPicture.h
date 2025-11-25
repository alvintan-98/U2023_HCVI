#pragma once

#include "DataFileManager.h"

namespace GDTEditor
{

class GDTEditableDCElem;

// Container of GDT editing controls.
typedef std::vector<GDTEditableDCElem*> GDTEditableSubDCElemsCont_t;
typedef GDTEditableSubDCElemsCont_t::iterator GDTEditableSubDCElemsContIter_t;
typedef GDTEditableSubDCElemsCont_t::const_iterator GDTEditableSubDCElemsContConstIter_t;

class GDTEditableDCPicture : public GDTEditableObject, public DataFileManager
{
protected:
	// Static member function to destroy members of containers.
	static void destroySubControl( GDTEditableDCElem *a_pControl );

	// Functor to get sub element by type.
	class FindSubElemByType
	{
	public:
		FindSubElemByType( const std::string &a_strType )
			: m_strType( a_strType )
		{
		}

		bool operator()( GDTEditableDCElem *a_pSubElem );

	private:
		std::string m_strType;
	};

public:
	// Default constructor.
	GDTEditableDCPicture();

	// Copy constructor.
	GDTEditableDCPicture( const GDTEditableDCPicture &a_Obj );

	// Virtual destructor (the base implementation should be in the child class).
	virtual ~GDTEditableDCPicture();

	// Assignment operator.
	GDTEditableDCPicture& operator=( const GDTEditableDCPicture &a_Obj );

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

	// Returns container of sub elements.
	const GDTEditableSubDCElemsCont_t& getSubElementsCont() const;

protected:
	// Calculate picture size.
	virtual void setPictureSize();

	// Function to destroy and clear sub controls.
	virtual void destroyAndClearSubControls();

	// Load elements from representation data.
	virtual void loadFromRepData();

	// Load elements from file data.
	void loadElements( DataOfEditableObjects_t &a_ElemsCont );

protected:
	// Container of sub controls.
	GDTEditableSubDCElemsCont_t m_GDTSubControlsCont;
};

} // namespace GDTEditor
