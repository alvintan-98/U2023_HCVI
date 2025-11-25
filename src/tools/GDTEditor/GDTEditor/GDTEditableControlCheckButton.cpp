#include "GDTEditableControlCheckButton.h"
#include "WorkingAreaWindow.h"
#include "GDTCheckBox.h"

#include "wx/dcclient.h"

namespace GDTEditor
{

// Default constructor.
GDTEditableControlCheckButton::GDTEditableControlCheckButton()
: GDTEditableControl()
{
	m_bRectangularShapeChecker = false;
	m_bConstantSizeChecker = true;
	m_bChangeableWidthChecker = true;
	m_bAllowShiftPointOnCreateChecker = false;
}

// Copy constructor.
GDTEditableControlCheckButton::GDTEditableControlCheckButton( const GDTEditableControlCheckButton &a_Obj )
: GDTEditableControl( a_Obj )
{
}

// Destructor.
GDTEditableControlCheckButton::~GDTEditableControlCheckButton()
{
}

// Assignment operator.
GDTEditableControlCheckButton&
GDTEditableControlCheckButton::operator=( const GDTEditableControlCheckButton &a_Obj )
{
	
	GDTEditableControl::operator=( a_Obj );

	return *this;
}

// For name.
void
GDTEditableControlCheckButton::setName( const std::string &a_strName )
{
	GDTEditableControl::setName( a_strName );

	if( !m_pObject )
		return;

	// Automatically resize control based on text size.
	// Get text size.
	wxClientDC clientDC( m_pObject );
	wxFont font = clientDC.GetFont();
	font.SetPointSize( 10 );
	clientDC.SetFont( font );
	int iTextWidth;
	int iTextHeight;
	clientDC.GetTextExtent( g_stdStr2wxStr( m_strName ), &iTextWidth, &iTextHeight );

	m_Width = iTextWidth + CHECK_BOX_SIZE;
	m_Height = 21.0;
	m_EndCoords.x() = m_StartCoords.x() + m_Width;
	m_EndCoords.y() = m_StartCoords.y() + m_Height;

	// Set control label.
	m_pObject->SetLabel( g_stdStr2wxStr( m_strName ) );

	// Set new size.
	updateObject();
}

// Function to create object which should represent control.
wxControl*
GDTEditableControlCheckButton::createObject()
{
	m_pObject = GDT_NULL;

	try
	{
		if( m_pWorkingAreaWindow )
		{
			// Create check box.
			m_pObject = new GDTCheckBox( m_pWorkingAreaWindow, wxID_ANY, g_stdStr2wxStr( m_strName ) );

			// Get text size.
			wxClientDC clientDC( m_pObject );
			wxFont font = clientDC.GetFont();
			font.SetPointSize( 10 );
			clientDC.SetFont( font );
			int iTextWidth;
			int iTextHeight;
			clientDC.GetTextExtent( g_stdStr2wxStr( m_strName ), &iTextWidth, &iTextHeight );

			m_Width = iTextWidth + CHECK_BOX_SIZE;
			m_Height = 21.0;
			m_EndCoords.x() = m_StartCoords.x() + m_Width;
			m_EndCoords.y() = m_StartCoords.y() + m_Height;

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
