#include "GDTEditableControlSpinText.h"
#include "WorkingAreaWindow.h"
#include "GDTSpinCtrl.h"

namespace GDTEditor
{

// Default constructor.
GDTEditableControlSpinText::GDTEditableControlSpinText()
: GDTEditableControl()
, m_strCurrentSimulate( GDT_EMPTY_WX_STRING )
{
	m_bRectangularShapeChecker = false;
	m_bConstantSizeChecker = true;
	m_bAllowShiftPointOnCreateChecker = false;

	m_bCheckPointOverControl = true;
}

// Copy constructor.
GDTEditableControlSpinText::GDTEditableControlSpinText( const GDTEditableControlSpinText &a_Obj )
: GDTEditableControl( a_Obj )
{
}

// Destructor.
GDTEditableControlSpinText::~GDTEditableControlSpinText()
{
}

// Assignment operator.
GDTEditableControlSpinText&
GDTEditableControlSpinText::operator=( const GDTEditableControlSpinText &a_Obj )
{
	GDTEditableControl::operator=( a_Obj );

	return *this;
}

// Function to create object which should represent control.
wxControl*
GDTEditableControlSpinText::createObject()
{
	m_pObject = GDT_NULL;

	try
	{
		if( m_pWorkingAreaWindow )
		{
			// Create spin control.
			m_pObject = new GDTSpinCtrl( m_pWorkingAreaWindow, wxID_ANY );

			m_Width = 160.0;
			m_Height = 31.0;
			m_EndCoords.x() = m_StartCoords.x() + m_Width;
			m_EndCoords.y() = m_StartCoords.y() + m_Height;

			static_cast<GDTSpinCtrl*>( m_pObject )->SetText( m_strCurrentSimulate );

			// Set checking area coordinates.
			resetCheckingAreaCoords();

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

// Function to set or reset from control in control edit mode.
void
GDTEditableControlSpinText::setControlEditMode( bool a_bSet, const GDT_Edit_Point &a_Point )
{
	if( !m_pObject )
		return;

	m_bControlInEditMode = a_bSet;

	if( m_bControlInEditMode )
	{
		// Convert received coordinates to control coordinates.
		wxPoint controlCoords( a_Point - m_StartCoords );

		// Set simulation enums.
		static_cast<GDTSpinCtrl*>( m_pObject )->SetSimulationEnums( m_strSimulateEnumsForControls );

		// Set edit mode.
		static_cast<GDTSpinCtrl*>( m_pObject )->SetControlEditMode( true, controlCoords );

		// Set correct cursors.
		m_pObject->SetCursor( m_DefaultCursor );
	}
	else
	{
		// Unset edit mode.
		static_cast<GDTSpinCtrl*>( m_pObject )->SetControlEditMode( false );
	}
}

// Based on value control should be updated.
void
GDTEditableControlSpinText::setSimulateEnumes( const std::string &a_strSimulateEnums )
{
	GDTEditableControl::setSimulateEnumes( a_strSimulateEnums );

	if( m_pObject )
		static_cast<GDTSpinCtrl*>( m_pObject )->SetText( GDT_EMPTY_WX_STRING );

	SubStringsCont_t simulationStringsCont;
	g_separateStringToSubStrings( m_strSimulateEnumsForControls, simulationStringsCont, ',' );

	if( simulationStringsCont.size() > 0 )
	{
		m_strCurrentSimulate = g_stdStr2wxStr( *(simulationStringsCont.begin()) );
		if( m_pObject )
			static_cast<GDTSpinCtrl*>( m_pObject )->SetText( m_strCurrentSimulate );
	}
}

// Function to reset checking area coordinates.
void
GDTEditableControlSpinText::resetCheckingAreaCoords()
{
	if( !m_pObject )
		return;

	// Initialize checking area.
	wxRect functionalArea = static_cast<GDTSpinCtrl*>( m_pObject )->GetFunctionalArea();
	m_CheckAreaStartCoords = functionalArea.GetLeftTop();
	m_CheckAreaStartCoords += m_StartCoords;
	m_CheckAreaEndCoords = functionalArea.GetBottomRight();
	m_CheckAreaEndCoords += m_StartCoords;
}

} // namespace GDTEditor
