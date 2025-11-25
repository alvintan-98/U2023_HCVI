#pragma once

#include "GDTEditorDefinitions.h"

// #include "wx/bitmap.h"
// #include "wx/dc.h"

#include <string>
#include <set>

namespace GDTEditor
{

typedef std::set<Editable_Data_Of_Controls> EditableDataTypesCont_t;
typedef EditableDataTypesCont_t::iterator EditableDataTypesContIter_t;
typedef EditableDataTypesCont_t::const_iterator EditableDataTypesContConstIter_t;

class GDTEditableControlRepresentation
{
public:
	// Default constructor.
	GDTEditableControlRepresentation();

	// Copy constructor.
	GDTEditableControlRepresentation( const GDTEditableControlRepresentation &a_Obj );

	// Destructor. There is no reason to inherit from this class.
	~GDTEditableControlRepresentation();

	// Assignment operator.
	GDTEditableControlRepresentation& operator=( const GDTEditableControlRepresentation &a_Obj );

	// Data manipulation functions.

	// For family type.
	void setFamilyType( Control_Family_Type a_FamType );
	Control_Family_Type getFamilyType() const;

	// For type.
	void setType( const std::string &a_strType );
	const std::string& getType() const;

	// For name.
	void setName( const std::string &a_strName );
	const std::string& getName() const;

	// For editable data types.
	void setEditableDataType( Editable_Data_Of_Controls a_EditDataType );
	const EditableDataTypesCont_t& getEditableDataTypes() const;
	bool isEditableDataTypeSupported( Editable_Data_Of_Controls a_EditDataType ) const;

	// For additional data checker.
	void setAdditionalDataChecker( bool a_bSumElementsChecker );
	bool getAdditionalDataChecker() const;

	// For additional data.
	void setAdditionalData( const std::string &a_strSubElementsData );
	const std::string& getAdditionalData();

/*
	// For visualization data.
	void setVisualizationData( wxBitmap *a_pVisualizationData );
	wxBitmap* getVisualizationData() const;
*/

/*
	// For icon.
	void createIcon();
	wxBitmap* getIcon() const;
*/

/*
	// Draw control on DC. For this class it will be icon DC.
	void draw( wxDC &a_DrawingDC ) const;
*/

private:
	// Type of family.
	Control_Family_Type m_FamType;

	// Type of object.
	std::string m_strType;

	// Name of data.
	std::string m_strName;

	// Editable data types container.
	EditableDataTypesCont_t m_EditableDataTypesCont;

	// Check if representation contains additional data or not.
	bool m_bAdditionalChecker;

	// Additional data.
	std::string m_strAdditionalData;

/*
	// If this parameter is not null the bitmap is available and drawing functions should use it.
	// End point coordinates should calculated based on this member if it is exists.
	wxBitmap *m_pVisualizationData;
*/

/*
	// Icon which will be used by GUI controls.
	wxBitmap *m_pIconData;
*/
};

} // namespace GDTEditor
