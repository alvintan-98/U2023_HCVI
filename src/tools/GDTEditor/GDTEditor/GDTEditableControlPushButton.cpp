#include "GDTEditableControlPushButton.h"
#include "WorkingAreaWindow.h"
#include "GDTPushButton.h"

namespace GDTEditor
{

// Default constructor.
GDTEditableControlPushButton::GDTEditableControlPushButton()
: GDTEditableControl()
{
}

// Copy constructor.
GDTEditableControlPushButton::GDTEditableControlPushButton( const GDTEditableControlPushButton &a_Obj )
: GDTEditableControl( a_Obj )
{
}

// Destructor.
GDTEditableControlPushButton::~GDTEditableControlPushButton()
{
}

// Assignment operator.
GDTEditableControlPushButton&
GDTEditableControlPushButton::operator=( const GDTEditableControlPushButton &a_Obj )
{
	GDTEditableControl::operator=( a_Obj );

	return *this;
}

// For name.
void
GDTEditableControlPushButton::setName( const std::string &a_strName )
{
	GDTEditableControl::setName( a_strName );

	if( m_pObject )
		m_pObject->SetLabel( g_stdStr2wxStr( m_strName ) );
}

// Function to create object which should represent control.
wxControl*
GDTEditableControlPushButton::createObject()
{
	m_pObject = GDT_NULL;

	try
	{
		if( m_pWorkingAreaWindow )
		{
			// Create push button.
			m_pObject = new GDTPushButton( m_pWorkingAreaWindow, wxID_ANY, g_stdStr2wxStr( m_strName ) );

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
