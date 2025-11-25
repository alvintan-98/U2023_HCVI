#include "GDTEditableControlText.h"
#include "WorkingAreaWindow.h"

#include "wx/textctrl.h"

namespace GDTEditor
{

// Default constructor.
GDTEditableControlText::GDTEditableControlText()
: GDTEditableControl()
{
}

// Copy constructor.
GDTEditableControlText::GDTEditableControlText( const GDTEditableControlText &a_Obj )
: GDTEditableControl( a_Obj )
{
}

// Destructor.
GDTEditableControlText::~GDTEditableControlText()
{
}

// Assignment operator.
GDTEditableControlText&
GDTEditableControlText::operator=( const GDTEditableControlText &a_Obj )
{
	GDTEditableControl::operator=( a_Obj );

	return *this;
}

// Function to create object which should represent control.
wxControl*
GDTEditableControlText::createObject()
{
	m_pObject = GDT_NULL;

	try
	{
		if( m_pWorkingAreaWindow )
		{
			// Create test control.
			m_pObject = new wxTextCtrl( m_pWorkingAreaWindow, wxID_ANY, GDT_EMPTY_WX_STRING );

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
