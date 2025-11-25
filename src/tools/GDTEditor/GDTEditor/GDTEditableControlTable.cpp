#include "GDTEditableControlTable.h"
#include "WorkingAreaWindow.h"
#include "GDTTable.h"

namespace GDTEditor
{

// Default constructor.
GDTEditableControlTable::GDTEditableControlTable()
: GDTEditableControl()
{
}

// Copy constructor.
GDTEditableControlTable::GDTEditableControlTable( const GDTEditableControlTable &a_Obj )
: GDTEditableControl( a_Obj )
{
}

// Destructor.
GDTEditableControlTable::~GDTEditableControlTable()
{
}

// Assignment operator.
GDTEditableControlTable&
GDTEditableControlTable::operator=( const GDTEditableControlTable &a_Obj )
{
	GDTEditableControl::operator=( a_Obj );

	return *this;
}

// For name.
void
GDTEditableControlTable::setName( const std::string &a_strName )
{
	GDTEditableControl::setName( a_strName );

	if( m_pObject )
		m_pObject->SetLabel( g_stdStr2wxStr( m_strName ) );
}

// Function to create object which should represent control.
wxControl*
GDTEditableControlTable::createObject()
{
	m_pObject = GDT_NULL;

	try
	{
		if( m_pWorkingAreaWindow )
		{
			// Create table.
			m_pObject = new GDTTable( m_pWorkingAreaWindow, wxID_ANY );

			// Set new sizes.
			updateObject();

			const GDTEditingEngine *pEditingEngine = m_pWorkingAreaWindow->GetGDTEditingEngine();
			if( pEditingEngine )
				pEditingEngine->getCursor( GDTEditingEngine::default_cursor, m_DefaultCursor );
			m_pObject->SetCursor( m_DefaultCursor );

			//m_pObject->SetFocus();
		}
	}
	catch( std::bad_alloc const& )
	{
		throw ErrorProcessor( Err_Control_Of_Editable_Object_Doesnt_Create );
	}

	return m_pObject;
}

} // namespace GDTEditor
