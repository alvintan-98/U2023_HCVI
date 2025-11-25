#include "GDTEditableControlLabel.h"
#include "WorkingAreaWindow.h"

#include "wx/textctrl.h"
#include "wx/control.h"

namespace GDTEditor
{

// Default constructor.
GDTEditableControlLabel::GDTEditableControlLabel()
: GDTEditableControl()
{
}

// Copy constructor.
GDTEditableControlLabel::GDTEditableControlLabel( const GDTEditableControlLabel &a_Obj )
: GDTEditableControl( a_Obj )
{
}

// Destructor.
GDTEditableControlLabel::~GDTEditableControlLabel()
{
}

// Assignment operator.
GDTEditableControlLabel&
GDTEditableControlLabel::operator=( const GDTEditableControlLabel &a_Obj )
{
	GDTEditableControl::operator=( a_Obj );

	return *this;
}

// Function to create object which should represent control.
wxControl*
GDTEditableControlLabel::createObject()
{
	m_pObject = GDT_NULL;

	try
	{
		if( m_pWorkingAreaWindow )
		{
			// Create label control.
			m_pObject = new wxControl( m_pWorkingAreaWindow, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxBORDER_SIMPLE );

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
