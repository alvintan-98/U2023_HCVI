#include "GDTComboCtrl.h"
#include "WorkingAreaWindow.h"

#include "wx/dcmemory.h"

namespace GDTEditor
{

GDTComboCtrl::GDTComboCtrl( wxWindow *a_pParent, wxWindowID a_ID,
						    const wxString &a_strValue,
							const wxPoint &a_Pos,
							const wxSize &a_Size,
							signed int a_Style, const wxValidator &a_Validator,
							const wxString &a_strName )
: wxComboCtrl( a_pParent, a_ID, a_strValue, a_Pos, a_Size, a_Style, a_Validator, a_strName )
/*
, m_pBitmap( GDT_NULL )
*/
{
//	m_text->Hide();
	if( m_text )
	{
		m_text->Connect( wxEVT_LEFT_DOWN, wxMouseEventHandler( GDTComboCtrl::OnMouseLeftButtonDownFromCntrl ) );
		m_text->Connect( wxEVT_LEFT_UP, wxMouseEventHandler( GDTComboCtrl::OnMouseLeftButtonUpFromCntrl ) );
		m_text->Connect( wxEVT_MOTION, wxMouseEventHandler( GDTComboCtrl::OnMouseMotionFromCntrl ) );
		m_text->Connect( wxEVT_KEY_DOWN, wxKeyEventHandler( GDTComboCtrl::OnKeyDownFromCntrl ) );
		m_text->Connect( wxEVT_KEY_UP, wxKeyEventHandler( GDTComboCtrl::OnKeyUpFromCntrl ) );
	}

/*
	Connect( wxEVT_PAINT, wxPaintEventHandler( GDTComboCtrl::OnDraw ) );
*/
}

GDTComboCtrl::~GDTComboCtrl()
{
	if( m_text )
	{
		m_text->Disconnect( wxEVT_LEFT_DOWN, wxMouseEventHandler( GDTComboCtrl::OnMouseLeftButtonDownFromCntrl ) );
		m_text->Disconnect( wxEVT_LEFT_UP, wxMouseEventHandler( GDTComboCtrl::OnMouseLeftButtonUpFromCntrl ) );
		m_text->Disconnect( wxEVT_MOTION, wxMouseEventHandler( GDTComboCtrl::OnMouseMotionFromCntrl ) );
		m_text->Disconnect( wxEVT_KEY_DOWN, wxKeyEventHandler( GDTComboCtrl::OnKeyDownFromCntrl ) );
		m_text->Disconnect( wxEVT_KEY_UP, wxKeyEventHandler( GDTComboCtrl::OnKeyUpFromCntrl ) );
	}

/*
	Disconnect( wxEVT_PAINT, wxPaintEventHandler( GDTComboCtrl::OnDraw ) );
*/

/*
	delete m_pBitmap;
*/
}

void
GDTComboCtrl::DoSetPopupControl( wxComboPopup * /*a_pPopup*/ )
{
}

void
GDTComboCtrl::DoShowPopup( const wxRect &/*a_Rect*/, int /*a_Flags*/ )
{
}

/*
// Virtual drawing function.
void
GDTComboCtrl::OnDraw( wxPaintEvent &a_Event )
{
	a_Event.Skip();

	if( m_pBitmap )
	{
		delete m_pBitmap;
		m_pBitmap = GDT_NULL;
	}

	if( !m_pBitmap )
	{
		int iWidth = GetClientRect().GetWidth();
		int iHeight = GetClientRect().GetHeight();
		m_pBitmap = new wxBitmap( iWidth, iHeight );
		wxMemoryDC bitmapDC;
		bitmapDC.SelectObject( *m_pBitmap );

		wxClientDC clientDC( (wxComboCtrl*)a_Event.GetEventObject() );

		bitmapDC.Blit( 0, 0, iWidth, iHeight, &clientDC, 0, 0 );

		bitmapDC.SelectObject( wxNullBitmap );

//		GetParent()->Refresh();
	}
}
*/

// Process mouse events from controls.
void
GDTComboCtrl::OnMouseLeftButtonDownFromCntrl( wxMouseEvent &a_Event )
{
	// a_Event.Skip();
	a_Event.Skip( false );

	// Get control which was generate event.
	wxTextCtrl *pControl = static_cast<wxTextCtrl*>( a_Event.GetEventObject() );
	if( pControl )
	{
		GDTComboCtrl *pCombo = static_cast<GDTComboCtrl*>( pControl->GetParent() );

		if( pCombo )
		{
			WorkingAreaWindow *pWorkingArea = static_cast<WorkingAreaWindow*>( pCombo->GetParent() );
			if( pWorkingArea )
			{
				// Convert coordinates to working area and set in event.
				setConvertedCoordsInEvent( pControl, pWorkingArea, a_Event );

				pWorkingArea->MouseLeftButtonDownEventFunctionality( a_Event );
			}
		}
	}
}

void
GDTComboCtrl::OnMouseLeftButtonUpFromCntrl( wxMouseEvent &a_Event )
{
	a_Event.Skip();

	// Get control which was generate event.
	wxTextCtrl *pControl = static_cast<wxTextCtrl*>( a_Event.GetEventObject() );
	if( pControl )
	{
		GDTComboCtrl *pCombo = static_cast<GDTComboCtrl*>( pControl->GetParent() );

		if( pCombo )
		{
			WorkingAreaWindow *pWorkingArea = static_cast<WorkingAreaWindow*>( pCombo->GetParent() );
			if( pWorkingArea )
			{
				// Convert coordinates to working area and set in event.
				setConvertedCoordsInEvent( pControl, pWorkingArea, a_Event );

				pWorkingArea->MouseLeftButtonUpEventFunctionality( a_Event );
			}
		}
	}
}

void
GDTComboCtrl::OnMouseMotionFromCntrl( wxMouseEvent &a_Event )
{
	a_Event.Skip();

	// Get control which was generate event.
	wxTextCtrl *pControl = static_cast<wxTextCtrl*>( a_Event.GetEventObject() );
	if( pControl )
	{
		GDTComboCtrl *pCombo = static_cast<GDTComboCtrl*>( pControl->GetParent() );

		if( pCombo )
		{
			WorkingAreaWindow *pWorkingArea = static_cast<WorkingAreaWindow*>( pCombo->GetParent() );
			if( pWorkingArea )
			{
				// Convert coordinates to working area and set in event.
				setConvertedCoordsInEvent( pControl, pWorkingArea, a_Event );

				pWorkingArea->MouseMotionEventFunctionality( a_Event );
			}
		}
	}
}

// Process key events from controls.
void
GDTComboCtrl::OnKeyDownFromCntrl( wxKeyEvent &a_Event )
{
	a_Event.Skip();

	// Get control which was generate event.
	wxTextCtrl *pControl = static_cast<wxTextCtrl*>( a_Event.GetEventObject() );
	if( pControl )
	{
		GDTComboCtrl *pCombo = static_cast<GDTComboCtrl*>( pControl->GetParent() );

		if( pCombo )
		{
			WorkingAreaWindow *pWorkingArea = static_cast<WorkingAreaWindow*>( pCombo->GetParent() );
			if( pWorkingArea )
				pWorkingArea->KeyDownEventFunctionality( a_Event );
		}
	}
}

void
GDTComboCtrl::OnKeyUpFromCntrl( wxKeyEvent &a_Event )
{
	a_Event.Skip();

	// Get control which was generate event.
	wxTextCtrl *pControl = static_cast<wxTextCtrl*>( a_Event.GetEventObject() );
	if( pControl )
	{
		GDTComboCtrl *pCombo = static_cast<GDTComboCtrl*>( pControl->GetParent() );

		if( pCombo )
		{
			WorkingAreaWindow *pWorkingArea = static_cast<WorkingAreaWindow*>( pCombo->GetParent() );
			if( pWorkingArea )
				pWorkingArea->KeyUpEventFunctionality( a_Event );
		}
	}
}

// Convert coordinates to working area.
void
GDTComboCtrl::setConvertedCoordsInEvent( wxControl *a_pControl,
										 WorkingAreaWindow *a_pWorkingArea,
										 wxMouseEvent &a_Event ) const
{
	if( !a_pControl || !a_pWorkingArea )
		return;

	// Convert coordinates to working area.
	wxPoint eventPoint = a_Event.GetPosition();
	/*
	eventPoint += a_pControl->GetPosition();
	/*/
	eventPoint = a_pControl->ClientToScreen( eventPoint );
	eventPoint = a_pWorkingArea->ScreenToClient( eventPoint );
	//*/
	a_Event.m_x = eventPoint.x;
	a_Event.m_y = eventPoint.y;
}

} // namespace GDTEditor
