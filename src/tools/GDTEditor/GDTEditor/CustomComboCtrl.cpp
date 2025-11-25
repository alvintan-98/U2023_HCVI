#include "CustomComboCtrl.h"
#include "WorkingAreaWindow.h"

#include "wx/dcclient.h"

// CustomComboCtrlPopup

BEGIN_EVENT_TABLE( CustomComboCtrlPopup, wxListView )
	EVT_MOTION( CustomComboCtrlPopup::OnMouseMove )
	EVT_LEFT_DOWN( CustomComboCtrlPopup::OnMouseDown )
	EVT_KEY_DOWN( CustomComboCtrlPopup::OnKeyDown )
END_EVENT_TABLE()

CustomComboCtrlPopup::CustomComboCtrlPopup()
{
/*
	Connect( wxEVT_MOTION, wxMouseEventHandler( CustomComboCtrlPopup::OnMouseMove ) );
	Connect( wxEVT_LEFT_DOWN, wxMouseEventHandler( CustomComboCtrlPopup::OnMouseDown ) );
	Connect( wxEVT_KEY_DOWN, wxKeyEventHandler( CustomComboCtrlPopup::OnKeyDown ) );
*/
	SetWindowStyle( GetWindowStyle() | wxWANTS_CHARS );
}

CustomComboCtrlPopup::~CustomComboCtrlPopup()
{
/*
	Disconnect( wxEVT_MOTION, wxMouseEventHandler( CustomComboCtrlPopup::OnMouseMove ) );
	Disconnect( wxEVT_LEFT_DOWN, wxMouseEventHandler( CustomComboCtrlPopup::OnMouseDown ) );
	Disconnect( wxEVT_KEY_DOWN, wxKeyEventHandler( CustomComboCtrlPopup::OnKeyDown ) );
*/
}

// Initialize member variables.
void
CustomComboCtrlPopup::Init()
{
	m_iValue = -1;
	m_iItemHere = -1;
}

// Create popup control.
bool
CustomComboCtrlPopup::Create( wxWindow *a_pParent )
{
	return wxListView::Create( a_pParent, 1, wxPoint( 0, 0 ),
							   wxDefaultSize, wxLC_LIST |
							   wxLC_SINGLE_SEL | wxSIMPLE_BORDER );
}

// Return pointer to the created control.
wxWindow*
CustomComboCtrlPopup::GetControl()
{
	return this;
}

// Translate string into a list selection.
void
CustomComboCtrlPopup::SetStringValue( const wxString &a_strValue )
{
	int iIndex = wxListView::FindItem( -1, a_strValue );
	if( (iIndex >= 0) && (iIndex < wxListView::GetItemCount()) )
		wxListView::Select( iIndex );
}

// Get list selection as a string.
wxString
CustomComboCtrlPopup::GetStringValue() const
{
	if ( m_iValue >= 0 )
		return wxListView::GetItemText( m_iValue );
	return GDT_EMPTY_WX_STRING;
}

// Process popup action.
void
CustomComboCtrlPopup::OnPopup()
{
	wxComboPopup::OnPopup();
	SetFocus();

	wxClientDC clientDC( this );
	int iTextWidth = 0;
	int iTextHeight = 0;
	clientDC.GetTextExtent( _("Wq"), &iTextWidth, &iTextHeight );
	int iHeight = 0;
#ifdef __WINDOWS__
	iHeight = iTextHeight * (GetItemCount() + 1);
#else
	iHeight = iTextHeight * (GetItemCount() + 2);
#endif
	wxRect rct = GetRect();
	rct.SetHeight( iHeight );
	SetSize( rct );

/*
	wxComboPopup::OnPopup();
	SetFocus();
	int iHeight = 0;
	wxClientDC clientDC( this );
	for( int i = 0; i < GetItemCount(); ++i )
	{
		int iTextWidth = 0;
		int iTextHeight = 0;
		clientDC.GetTextExtent( GetItemText( i ), &iTextWidth, &iTextHeight );
		iHeight += iTextHeight;
	}
	iHeight += 10;
	wxRect rct = GetRect();
	rct.SetHeight( iHeight );
	SetSize( rct );
*/
}

// Do mouse hot-tracking.
void
CustomComboCtrlPopup::OnMouseMove( wxMouseEvent &a_Event )
{
	int iResFlags;
	int iItemHere = HitTest( a_Event.GetPosition(), iResFlags );
	if( iItemHere >= 0 )
	{
		wxListView::Select( iItemHere, true );
		m_iItemHere = iItemHere;
	}

	a_Event.Skip();
}

// On mouse left down, set the value and close the popup.
void
CustomComboCtrlPopup::OnMouseDown( wxMouseEvent &WXUNUSED( a_Event ) )
{
	m_iValue = m_iItemHere;

	Dismiss();
}

// Process key events.
void
CustomComboCtrlPopup::OnKeyDown( wxKeyEvent &a_Event )
{
	switch( a_Event.GetKeyCode() )
	{
		// Just close popup.
	case WXK_ESCAPE:
		Dismiss();
		break;

		// Set the value and close the popup.
	case WXK_RETURN:
		m_iValue = m_iItemHere;

		Dismiss();
		break;

		// Select above item.
	case WXK_UP:
		{
			int iItemHere = m_iItemHere - 1;
			if( iItemHere >= 0 )
			{
				wxListView::Select( iItemHere, true );
				m_iItemHere = iItemHere;
			}
		}
		break;

		// Select below item.
	case WXK_DOWN:
		{
			int iItemHere = m_iItemHere + 1;
			if( iItemHere < GetItemCount() )
			{
				wxListView::Select( iItemHere, true );
				m_iItemHere = iItemHere;
			}
		}
		break;

	default:
		break;
	}

	a_Event.Skip();
}

// CustomComboCtrl

// Constructor.
CustomComboCtrl::CustomComboCtrl( wxWindow *a_pParent, wxWindowID a_ID,
								 const wxString &a_strValue,
								 const wxPoint &a_Pos, const wxSize &a_Size,
								 signed int a_Style, const wxValidator &a_Validator,
								 const wxString &a_strName )
: wxComboCtrl( a_pParent, a_ID, a_strValue, a_Pos,
			   a_Size, a_Style, a_Validator, a_strName )
, m_pPopupCtrl( GDT_NULL )
{
	m_pPopupCtrl = new CustomComboCtrlPopup();

	// It is important to call SetPopupControl() as soon as possible.
	SetPopupControl( m_pPopupCtrl );

	Connect( wxEVT_LEFT_DOWN, wxMouseEventHandler( CustomComboCtrl::OnMouseDown ) );
	Connect( wxEVT_KEY_DOWN, wxKeyEventHandler( CustomComboCtrl::OnKeyDown ) );
	Connect( wxEVT_KILL_FOCUS, wxFocusEventHandler( CustomComboCtrl::OnKillFocus ) );
}

// Destructor.
CustomComboCtrl::~CustomComboCtrl(void)
{
	// Do not delete this member.
	// delete m_pPopupCtrl;

	Disconnect( wxEVT_LEFT_DOWN, wxMouseEventHandler( CustomComboCtrl::OnMouseDown ) );
	Disconnect( wxEVT_KEY_DOWN, wxKeyEventHandler( CustomComboCtrl::OnKeyDown ) );
	Disconnect( wxEVT_KILL_FOCUS, wxFocusEventHandler( CustomComboCtrl::OnKillFocus ) );
}

// Appends new item into popup control.
void
CustomComboCtrl::AppendItem( const wxString &a_strItem )
{
	if( m_pPopupCtrl )
		m_pPopupCtrl->InsertItem( m_pPopupCtrl->GetItemCount(), a_strItem );
}

// Sets cursor on control.
bool
CustomComboCtrl::SetCursor( const wxCursor &a_Cursor )
{
	bool bRetVal = wxComboCtrl::SetCursor( a_Cursor );
	if( m_pPopupCtrl )
		m_pPopupCtrl->SetCursor( a_Cursor );
	return bRetVal;
}

// Process mouse event.
void
CustomComboCtrl::OnMouseDown( wxMouseEvent &a_Event )
{
	a_Event.Skip();
	wxRect clientRect = GetClientRect();
	clientRect.SetWidth( clientRect.GetWidth() - GetButtonSize().GetWidth() );
	if( clientRect.Contains( a_Event.GetPosition() ) )
	{
		GDTEditor::WorkingAreaWindow *pWorkingArea = static_cast<GDTEditor::WorkingAreaWindow*>( GetParent() );
		if( pWorkingArea )
			pWorkingArea->UnsetControlEditing( UNSET_CONTROL_EDITING_FROM_MOUSE, wxString::Format( _("%d,%d" ), a_Event.m_x, a_Event.m_y ) );
	}
}

// Process key events.
void
CustomComboCtrl::OnKeyDown( wxKeyEvent &a_Event )
{
	a_Event.Skip();

	switch( a_Event.GetKeyCode() )
	{
		// Unset control editing.
	case WXK_ESCAPE:
		{
			GDTEditor::WorkingAreaWindow *pWorkingArea = static_cast<GDTEditor::WorkingAreaWindow*>( GetParent() );
			if( pWorkingArea )
				pWorkingArea->UnsetControlEditing( UNSET_CONTROL_EDITING_FROM_KEYBOARD );
		}
		break;

	default:
		break;
	}
}

// Process focus lost event.
void
CustomComboCtrl::OnKillFocus( wxFocusEvent &a_Event )
{
	a_Event.Skip();

	// Unset control editing.
	GDTEditor::WorkingAreaWindow *pWorkingArea = static_cast<GDTEditor::WorkingAreaWindow*>( GetParent() );
	if( pWorkingArea )
		pWorkingArea->UnsetControlEditing( UNSET_CONTROL_EDITING );
}
