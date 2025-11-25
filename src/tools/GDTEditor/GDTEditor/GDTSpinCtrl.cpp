#include "GDTSpinCtrl.h"
#include "WorkingAreaWindow.h"

#include "wx/renderer.h"
#include "wx/dcclient.h"

namespace GDTEditor
{

#define SPIN_BUTTON_WIDTH			18
#define SPIN_BUTTON_HEIGHT			15

GDTSpinCtrl::GDTSpinCtrl( wxWindow *a_pParent, wxWindowID a_ID )
: wxControl( a_pParent, a_ID )
, m_strText( GDT_EMPTY_WX_STRING )
, m_bInEditMode( false )
, m_ActiveButton( no_activated )
, m_RefreshedRect( 0, 0, 0, 0 )
{
	Connect( wxEVT_PAINT, wxPaintEventHandler( GDTSpinCtrl::OnPaint ) );
	Connect( wxEVT_LEFT_DOWN, wxMouseEventHandler( GDTSpinCtrl::OnMouseDown ) );
	Connect( wxEVT_LEFT_UP, wxMouseEventHandler( GDTSpinCtrl::OnMouseUp ) );
	Connect( wxEVT_KEY_DOWN, wxKeyEventHandler( GDTSpinCtrl::OnKeyDown ) );
	Connect( wxEVT_KEY_UP, wxKeyEventHandler( GDTSpinCtrl::OnKeyUp ) );
/*
	Connect( wxEVT_KILL_FOCUS, wxFocusEventHandler( GDTSpinCtrl::OnKillFocus ) );
*/
	SetWindowStyle( wxBORDER_NONE );

	m_SimulationEnumsCont.clear();
	m_CurrentPos = m_SimulationEnumsCont.end();
}

GDTSpinCtrl::~GDTSpinCtrl()
{
	Disconnect( wxEVT_PAINT, wxPaintEventHandler( GDTSpinCtrl::OnPaint ) );
	Disconnect( wxEVT_LEFT_DOWN, wxMouseEventHandler( GDTSpinCtrl::OnMouseDown ) );
	Disconnect( wxEVT_LEFT_UP, wxMouseEventHandler( GDTSpinCtrl::OnMouseUp ) );
	Disconnect( wxEVT_KEY_DOWN, wxKeyEventHandler( GDTSpinCtrl::OnKeyDown ) );
	Disconnect( wxEVT_KEY_UP, wxKeyEventHandler( GDTSpinCtrl::OnKeyUp ) );
/*
	Disconnect( wxEVT_KILL_FOCUS, wxFocusEventHandler( GDTSpinCtrl::OnKillFocus ) );
*/

	m_SimulationEnumsCont.clear();
}

// Sets and gets current text in spin text.
void
GDTSpinCtrl::SetText( const wxString &a_strText )
{
	m_strText = a_strText;
	Refresh();
}

// Get coordinates of functional area.
wxRect
GDTSpinCtrl::GetFunctionalArea()
{
	wxRect retRect = GetClientRect();
	retRect.SetLeft( retRect.GetRight() - SPIN_BUTTON_WIDTH );
	retRect.SetWidth( SPIN_BUTTON_WIDTH );
	return retRect;
}

// Function to set GDT control in control edit mode.
void
GDTSpinCtrl::SetControlEditMode( bool a_bEditMode, const wxPoint &a_Point )
{
	m_bInEditMode = a_bEditMode;

	if( m_bInEditMode )
	{
		// Process action.
		MousePressed( a_Point );
	}
	else
	{
		// Reset simulation enums.
		m_SimulationEnumsCont.clear();
		m_CurrentPos = m_SimulationEnumsCont.end();
	}
}

// Sets simulation enums and separate them in container.
void
GDTSpinCtrl::SetSimulationEnums( const std::string &a_strSimulationEnums )
{
	// Reset simulation enums.
	m_SimulationEnumsCont.clear();
	m_CurrentPos = m_SimulationEnumsCont.end();

	// Separate simulation enums into strings and add them to container.
	SubStringsCont_t simulationStringsCont;
	g_separateStringToSubStrings( a_strSimulationEnums, simulationStringsCont, ',' );
	SubStringsContIter_t stdIt = simulationStringsCont.begin();
	SubStringsContIter_t stdEndIt = simulationStringsCont.end();
	for( ; stdIt != stdEndIt; ++stdIt )
	{
		m_SimulationEnumsCont.push_back( g_stdStr2wxStr( *stdIt ) );
	}

	// Set current position based on text value.
	SimulationEnumsContIter_t it = m_SimulationEnumsCont.begin();
	SimulationEnumsContIter_t endIt = m_SimulationEnumsCont.end();
	for( ; it != endIt; ++it )
	{
		if( *it == m_strText )
		{
			m_CurrentPos = it;
			break;
		}
	}
}

// Functions to process mouse and keyboard events.
void
GDTSpinCtrl::OnMouseDown( wxMouseEvent &a_Event )
{
	a_Event.Skip();

	// Process action.
	MousePressed( a_Event.GetPosition() );
}

void
GDTSpinCtrl::OnMouseUp( wxMouseEvent &a_Event )
{
	a_Event.Skip();

	// Process action.
	MouseReleased();
}

void
GDTSpinCtrl::OnKeyDown( wxKeyEvent &a_Event )
{
	a_Event.Skip();

	switch( a_Event.GetKeyCode() )
	{
	case WXK_ESCAPE:
		{
			// Unset in control editing.
			WorkingAreaWindow *pWorkingArea = static_cast<WorkingAreaWindow*>( GetParent() );
			if( pWorkingArea )
				pWorkingArea->UnsetControlEditing( UNSET_CONTROL_EDITING_FROM_KEYBOARD );
		}
		break;

	case WXK_UP:
		// Process action.
		KeyPressed( up_activated );
		break;

	case WXK_DOWN:
		// Process action.
		KeyPressed( down_activated );
		break;

	default:
		break;
	}
}

void
GDTSpinCtrl::OnKeyUp( wxKeyEvent &a_Event )
{
	a_Event.Skip();

	// Process action.
	KeyReleased();
}

/*
// Process focus lost event.
void
GDTSpinCtrl::OnKillFocus( wxFocusEvent &a_Event )
{
	a_Event.Skip();

	// Unset control editing.
	GDTEditor::WorkingAreaWindow *pWorkingArea = static_cast<GDTEditor::WorkingAreaWindow*>( GetParent() );
	if( pWorkingArea )
		pWorkingArea->UnsetControlEditing( UNSET_CONTROL_EDITING );
}
*/

// Paint event.
void
GDTSpinCtrl::OnPaint( wxPaintEvent &/*a_Event*/ )
{
	wxPaintDC paintDC( this );
	wxRect clientRect = GetClientRect();

	// Save old pen and brush.
	wxPen oldPen = paintDC.GetPen();
	wxBrush oldBrush = paintDC.GetBrush();

	// Draw white rectangle.
	paintDC.SetPen( wxPen( wxColor( 255, 255, 255 ) ) );
	paintDC.SetBrush( wxBrush( wxColor( 255, 255, 255 ) ) );
	paintDC.DrawRectangle( clientRect );

	// Draw edit box.
//*
	wxRenderer_DrawTextCtrl( this, paintDC, wxRect( 0, 0, clientRect.GetWidth() - SPIN_BUTTON_WIDTH - 1, clientRect.GetHeight() ) );
/*/
	paintDC.SetPen( wxPen( wxColor( 0, 0, 0 ) ) );
	paintDC.DrawRectangle( wxRect( 0, 0, clientRect.GetWidth() - SPIN_BUTTON_WIDTH - 1, clientRect.GetHeight() ) );
//*/

	// Set transparent brush.
	paintDC.SetBrush( *wxTRANSPARENT_BRUSH );

	// Draw current text.
	if( !(m_strText.IsEmpty()) )
	{
		wxFont font = paintDC.GetFont();

		// Get drawn text size.
		font.SetPointSize( 9 );
		paintDC.SetFont( font );
		int iTextWidth;
		int iTextHeight;
		paintDC.GetTextExtent( m_strText, &iTextWidth, &iTextHeight );

		// Draw text.
		int iTextX = 3;
		int iTextY = (clientRect.GetHeight() / 2) - (iTextHeight / 2);
		paintDC.DrawText( m_strText, iTextX, iTextY );
	}

	// Draw white rectangle under buttons.
	paintDC.SetPen( wxPen( wxColor( 255, 255, 255 ) ) );
	paintDC.SetBrush( wxBrush( wxColor( 255, 255, 255 ) ) );
	paintDC.DrawRectangle( clientRect.GetWidth() - SPIN_BUTTON_WIDTH - 1, 0,
						   SPIN_BUTTON_WIDTH + 1, (SPIN_BUTTON_HEIGHT * 2) + 1 );

	// Draw spin buttons.
	int iUpButtonFlag = 0;
	int iDownButtonFlag = 0;
	if( m_ActiveButton == up_activated )
		iUpButtonFlag = wxCONTROL_PRESSED;
	else if( m_ActiveButton == down_activated )
		iDownButtonFlag = wxCONTROL_PRESSED;

	wxRendererNative::Get().DrawPushButton( this, paintDC, wxRect( clientRect.GetWidth() - SPIN_BUTTON_WIDTH, 0,
																   SPIN_BUTTON_WIDTH, SPIN_BUTTON_HEIGHT ), iUpButtonFlag );
	wxRendererNative::Get().DrawPushButton( this, paintDC, wxRect( clientRect.GetWidth() - SPIN_BUTTON_WIDTH, SPIN_BUTTON_HEIGHT + 1,
																   SPIN_BUTTON_WIDTH, SPIN_BUTTON_HEIGHT ), iDownButtonFlag );

	paintDC.SetPen( wxPen( wxColor( 0, 0, 0 ) ) );
	paintDC.SetBrush( wxBrush( wxColor( 0, 0, 0 ) ) );

	// Draw buttons arrows.
	wxPoint polygonPoints[3];

	// Up button.
	polygonPoints[0] = wxPoint( clientRect.GetWidth() - SPIN_BUTTON_WIDTH + 6, 9 );
	polygonPoints[1] = wxPoint( clientRect.GetWidth() - SPIN_BUTTON_WIDTH + 9, 5 );
	polygonPoints[2] = wxPoint( clientRect.GetWidth() - SPIN_BUTTON_WIDTH + 12, 9 );
	paintDC.DrawPolygon( 3, polygonPoints );

	// Down button.
	polygonPoints[0] = wxPoint( clientRect.GetWidth() - SPIN_BUTTON_WIDTH + 6, SPIN_BUTTON_HEIGHT + 7 );
	polygonPoints[1] = wxPoint( clientRect.GetWidth() - SPIN_BUTTON_WIDTH + 9, SPIN_BUTTON_HEIGHT + 11 );
	polygonPoints[2] = wxPoint( clientRect.GetWidth() - SPIN_BUTTON_WIDTH + 12, SPIN_BUTTON_HEIGHT + 7 );
	paintDC.DrawPolygon( 3, polygonPoints );

	// Restore old pen and brush.
	paintDC.SetPen( oldPen );
	paintDC.SetBrush( oldBrush );
}

// Following functions should process mouse and key actions.
void
GDTSpinCtrl::MousePressed( const wxPoint &a_Coords )
{
	// Check mouse pressed related on buttons.
	wxRect clientRect = GetClientRect();

	wxRect upButtonRect = wxRect( clientRect.GetWidth() - SPIN_BUTTON_WIDTH, 0,
								  SPIN_BUTTON_WIDTH, SPIN_BUTTON_HEIGHT );
	wxRect downButtonRect = wxRect( clientRect.GetWidth() - SPIN_BUTTON_WIDTH, SPIN_BUTTON_HEIGHT + 1,
									SPIN_BUTTON_WIDTH, SPIN_BUTTON_HEIGHT );

	if( upButtonRect.Contains( a_Coords ) )
	{
		m_ActiveButton = up_activated;
		m_RefreshedRect = upButtonRect;
	}
	else if( downButtonRect.Contains( a_Coords ) )
	{
		m_ActiveButton = down_activated;
		m_RefreshedRect = downButtonRect;
	}
	else
	{
		GDTEditor::WorkingAreaWindow *pWorkingArea = static_cast<GDTEditor::WorkingAreaWindow*>( GetParent() );
		if( pWorkingArea )
			pWorkingArea->UnsetControlEditing( UNSET_CONTROL_EDITING_FROM_MOUSE, wxString::Format( _("%d,%d" ), a_Coords.x, a_Coords.y ) );
		return;
	}

	// Set new simulation text.
	if( SetNewSimulationText() )
		Refresh();
	else
		RefreshRect( m_RefreshedRect );
}

void
GDTSpinCtrl::MouseReleased()
{
	m_ActiveButton = no_activated;
	RefreshRect( m_RefreshedRect );
}

void
GDTSpinCtrl::KeyPressed( Active_Button a_Button )
{
	m_ActiveButton = a_Button;

	wxRect clientRect = GetClientRect();

	// Set refresh rect.
	if( m_ActiveButton == up_activated )
		m_RefreshedRect = wxRect( clientRect.GetWidth() - SPIN_BUTTON_WIDTH, 0,
								  SPIN_BUTTON_WIDTH, SPIN_BUTTON_HEIGHT );
	else if( m_ActiveButton == down_activated )
		m_RefreshedRect = wxRect( clientRect.GetWidth() - SPIN_BUTTON_WIDTH, SPIN_BUTTON_HEIGHT + 1,
								  SPIN_BUTTON_WIDTH, SPIN_BUTTON_HEIGHT );

	// Set new simulation text.
	if( SetNewSimulationText() )
		Refresh();
	else
		RefreshRect( m_RefreshedRect );
}

void
GDTSpinCtrl::KeyReleased()
{
	m_ActiveButton = no_activated;
	RefreshRect( m_RefreshedRect );
}

// Set new simulation text.
bool
GDTSpinCtrl::SetNewSimulationText()
{
	if( !(m_SimulationEnumsCont.empty()) )
	{
		if( m_ActiveButton == up_activated )
		{
			if( m_CurrentPos == m_SimulationEnumsCont.begin() )
			{
				return false;
			}
			else
			{
				--m_CurrentPos;
				m_strText = *m_CurrentPos;
				return true;
			}
		}
		else if( m_ActiveButton == down_activated )
		{
			SimulationEnumsContIter_t tmpIt = m_CurrentPos;
			++tmpIt;
 			if( tmpIt == m_SimulationEnumsCont.end() )
			{
				return false;
			}
			else
			{
				++m_CurrentPos;
				m_strText = *m_CurrentPos;
				return true;
			}
		}
	}

	return false;
}

} // namespace GDTEditor
