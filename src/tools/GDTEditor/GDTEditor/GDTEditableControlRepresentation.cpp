#include "GDTEditableControlRepresentation.h"

#include <algorithm>

namespace GDTEditor
{

// Default constructor.
GDTEditableControlRepresentation::GDTEditableControlRepresentation()
: m_FamType( no_fam_type )
, m_strType( "" )
, m_strName( "" )
, m_bAdditionalChecker( false )
, m_strAdditionalData( "" )
// , m_pVisualizationData( GDT_NULL )
// , m_pIconData( GDT_NULL )
{
}

// Copy constructor.
GDTEditableControlRepresentation::GDTEditableControlRepresentation( const GDTEditableControlRepresentation &a_Obj )
: m_FamType( no_fam_type )
, m_strType( "" )
, m_strName( "" )
, m_bAdditionalChecker( false )
, m_strAdditionalData( "" )
// , m_pVisualizationData( GDT_NULL )
// , m_pIconData( GDT_NULL )
{
	m_FamType = a_Obj.m_FamType;
	m_strType = a_Obj.m_strType;
	m_strName = a_Obj.m_strName;
	m_EditableDataTypesCont = a_Obj.m_EditableDataTypesCont;
	m_bAdditionalChecker = a_Obj.m_bAdditionalChecker;
	m_strAdditionalData = a_Obj.m_strAdditionalData;
/*
	if( a_Obj.m_pVisualizationData )
	{
		try
		{
			m_pVisualizationData = new wxBitmap( *(a_Obj.m_pVisualizationData) );
		}
		catch( std::bad_alloc er )
		{
		}
	}
*/
/*
	if( a_Obj.m_pIconData )
	{
		try
		{
			m_pIconData = new wxBitmap( *(a_Obj.m_pIconData) );
		}
		catch( std::bad_alloc er )
		{
		}
	}
*/
}

// Destructor. There is no reason to inherit from this class.
GDTEditableControlRepresentation::~GDTEditableControlRepresentation()
{
	m_EditableDataTypesCont.clear();
/*
	delete m_pVisualizationData;
*/
/*
	delete m_pIconData;
*/
}

// Assignment operator.
GDTEditableControlRepresentation&
GDTEditableControlRepresentation::operator=( const GDTEditableControlRepresentation &a_Obj )
{
	m_FamType = a_Obj.m_FamType;
	m_strType = a_Obj.m_strType;
	m_strName = a_Obj.m_strName;
	m_EditableDataTypesCont = a_Obj.m_EditableDataTypesCont;
	m_bAdditionalChecker = a_Obj.m_bAdditionalChecker;
	m_strAdditionalData = a_Obj.m_strAdditionalData;
/*
	delete m_pVisualizationData;
	m_pVisualizationData = GDT_NULL;
	if( a_Obj.m_pVisualizationData )
	{
		try
		{
			m_pVisualizationData = new wxBitmap( *(a_Obj.m_pVisualizationData) );
		}
		catch( std::bad_alloc er )
		{
		}
	}
*/
/*
	delete m_pIconData;
	m_pIconData = GDT_NULL;
	if( a_Obj.m_pIconData )
	{
		try
		{
			m_pIconData = new wxBitmap( *(a_Obj.m_pIconData) );
		}
		catch( std::bad_alloc er )
		{
		}
	}
*/

	return *this;
}

// Data manipulation functions.

// For family type.
void
GDTEditableControlRepresentation::setFamilyType( Control_Family_Type a_FamType )
{
	m_FamType = a_FamType;
}

Control_Family_Type
GDTEditableControlRepresentation::getFamilyType() const
{
	return m_FamType;
}

// For type.
void
GDTEditableControlRepresentation::setType( const std::string &a_strType )
{
	m_strType = a_strType;
}

const std::string&
GDTEditableControlRepresentation::getType() const
{
	return m_strType;
}

// For name.
void
GDTEditableControlRepresentation::setName( const std::string &a_strName )
{
	m_strName = a_strName;
}

const std::string&
GDTEditableControlRepresentation::getName() const
{
	return m_strName;
}

// For editable data types.
void
GDTEditableControlRepresentation::setEditableDataType( Editable_Data_Of_Controls a_EditDataType )
{
	// Check if current type is not exists in container add it.
	if( !isEditableDataTypeSupported( a_EditDataType ) )
		m_EditableDataTypesCont.insert( a_EditDataType );
}

const EditableDataTypesCont_t&
GDTEditableControlRepresentation::getEditableDataTypes() const
{
	return m_EditableDataTypesCont;
}

bool
GDTEditableControlRepresentation::isEditableDataTypeSupported( Editable_Data_Of_Controls a_EditDataType ) const
{
	// Check and return true if editable type is supported by current control.
	return ( m_EditableDataTypesCont.find( a_EditDataType ) != m_EditableDataTypesCont.end());
}

// For additional data checker.
void
GDTEditableControlRepresentation::setAdditionalDataChecker( bool a_bAdditionalChecker )
{
	m_bAdditionalChecker = a_bAdditionalChecker;
}

bool
GDTEditableControlRepresentation::getAdditionalDataChecker() const
{
	return m_bAdditionalChecker;
}

// For additional data.
void
GDTEditableControlRepresentation::setAdditionalData( const std::string &a_strAdditionalData )
{
	m_strAdditionalData = a_strAdditionalData;
}

const std::string&
GDTEditableControlRepresentation::getAdditionalData()
{
	return m_strAdditionalData;
}

/*
For visualization data.
void
GDTEditableControlRepresentation::setVisualizationData( wxBitmap *a_pVisualizationData )
{
	if( a_pVisualizationData )
	{
		delete m_pVisualizationData;
		m_pVisualizationData = GDT_NULL;
		try
		{
			m_pVisualizationData = new wxBitmap( *a_pVisualizationData );
		}
		catch( std::bad_alloc er )
		{
		}
	}
}

wxBitmap*
GDTEditableControlRepresentation::getVisualizationData() const
{
	return m_pVisualizationData;
}
*/

/*
// For icon.
void
GDTEditableControlRepresentation::createIcon()
{
}

wxBitmap*
GDTEditableControlRepresentation::getIcon() const
{
	return m_pIconData;
}
*/

/*
// Draw control on DC. For this class it will be icon DC.
void
GDTEditableControlRepresentation::draw( wxDC &/ *a_DrawingDC* / ) const
{
}
*/

} // namespace GDTEditor
