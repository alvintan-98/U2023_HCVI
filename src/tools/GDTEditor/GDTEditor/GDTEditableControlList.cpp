#include "GDTEditableControlList.h"
#include "WorkingAreaWindow.h"
#include "GDTListCtrl.h"

namespace GDTEditor
{

// Default constructor.
GDTEditableControlList::GDTEditableControlList()
: GDTEditableControl()
{
}

// Copy constructor.
GDTEditableControlList::GDTEditableControlList( const GDTEditableControlList &a_Obj )
: GDTEditableControl( a_Obj )
{
}

// Destructor.
GDTEditableControlList::~GDTEditableControlList()
{
}

// Assignment operator.
GDTEditableControlList&
GDTEditableControlList::operator=( const GDTEditableControlList &a_Obj )
{
	GDTEditableControl::operator=( a_Obj );

	return *this;
}

// Function to create object which should represent control.
wxControl*
GDTEditableControlList::createObject()
{
	m_pObject = GDT_NULL;

	try
	{
		if( m_pWorkingAreaWindow )
		{
			// Create list control.
			m_pObject = new GDTListCtrl( m_pWorkingAreaWindow, wxID_ANY );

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

// Based on value control should change width and updated.
void
GDTEditableControlList::setSimulateEnumes( const std::string &a_strSimulateEnums )
{
	GDTEditableControl::setSimulateEnumes( a_strSimulateEnums );

	if( m_pObject )
		static_cast<GDTListCtrl*>(m_pObject)->SetSimulationEnums( m_strSimulateEnumsForControls );
}

} // namespace GDTEditor
