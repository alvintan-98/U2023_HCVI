#include "GDTEditableControlPlot.h"
#include "WorkingAreaWindow.h"
#include "GDTPlotCtrl.h"

#include "wx/textctrl.h"
#include "wx/control.h"

namespace GDTEditor
{

// Default constructor.
GDTEditableControlPlot::GDTEditableControlPlot()
: GDTEditableControl()
{
}

// Copy constructor.
GDTEditableControlPlot::GDTEditableControlPlot( const GDTEditableControlPlot &a_Obj )
: GDTEditableControl( a_Obj )
{
}

// Destructor.
GDTEditableControlPlot::~GDTEditableControlPlot()
{
}

// Assignment operator.
GDTEditableControlPlot&
GDTEditableControlPlot::operator=( const GDTEditableControlPlot &a_Obj )
{
	GDTEditableControl::operator=( a_Obj );

	return *this;
}

// Function to create object which should represent control.
wxControl*
GDTEditableControlPlot::createObject()
{
	m_pObject = GDT_NULL;

	try
	{
		if( m_pWorkingAreaWindow )
		{
			// Create plot control.
			m_pObject = new GDTPlotCtrl( m_pWorkingAreaWindow, wxID_ANY );

			// Set name and simulation enums.
			static_cast<GDTPlotCtrl*>( m_pObject )->SetName( m_strName );
			static_cast<GDTPlotCtrl*>( m_pObject )->SetSimulationEnums( m_strSimulateEnumsForControls );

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

// This name should be drawn on control.
void
GDTEditableControlPlot::setName( const std::string &a_strName )
{
	GDTEditableControl::setName( a_strName );

	if( m_pObject )
		static_cast<GDTPlotCtrl*>( m_pObject )->SetName( m_strName );
}

// Based on value control should be updated.
void
GDTEditableControlPlot::setSimulateEnumes( const std::string &a_strSimulateEnums )
{
	GDTEditableControl::setSimulateEnumes( a_strSimulateEnums );

	if( m_pObject )
		static_cast<GDTPlotCtrl*>( m_pObject )->SetSimulationEnums( m_strSimulateEnumsForControls );
}

} // namespace GDTEditor
