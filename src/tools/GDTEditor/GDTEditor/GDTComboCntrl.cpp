#include "GDTComboCntrl.h"
#include "GDTEditorDefinitions.h"

#include "wx/renderer.h"
#include "wx/dcclient.h"
#include "wx/settings.h"

namespace GDTEditor
{

GDTComboCntrl::GDTComboCntrl( wxWindow *a_pParent, wxWindowID a_ID )
: wxControl( a_pParent, a_ID )
, m_strText( GDT_EMPTY_WX_STRING )
{
	Connect( wxEVT_PAINT, wxPaintEventHandler( GDTComboCntrl::OnPaint ) );
	SetWindowStyle( wxBORDER_NONE );
}

GDTComboCntrl::~GDTComboCntrl()
{
	Disconnect( wxEVT_PAINT, wxPaintEventHandler( GDTComboCntrl::OnPaint ) );
}

// Set current text in combo box.
void
GDTComboCntrl::SetText( const wxString &a_strText )
{
	m_strText = a_strText;
	Refresh();
}

// Get coordinates of functional area.
wxRect
GDTComboCntrl::GetFunctionalArea()
{
	wxRect retRect = GetClientRect();
	retRect.SetLeft( retRect.GetRight() - COMBO_BOX_DROP_BUTTON_BUTTON_WIDTH + 1 );
	retRect.SetWidth( COMBO_BOX_DROP_BUTTON_BUTTON_WIDTH );
	return retRect;
}

// Paint event.
void
GDTComboCntrl::OnPaint( wxPaintEvent &/*a_Event*/ )
{
	wxPaintDC paintDC( this );
	wxRect clientRect = GetClientRect();

	// Get client width and height.
	int iWidth = clientRect.GetWidth();
	int iHeight = clientRect.GetHeight();

	// Draw white background.
	paintDC.SetPen( wxPen( wxColor( 255, 255, 255 ) ) );
	paintDC.DrawRectangle( clientRect );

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

	// Set system button shadow color.
	paintDC.SetPen( wxPen( wxSystemSettings::GetColour( wxSYS_COLOUR_BTNSHADOW ) ) );

	// Draw edit control.
	paintDC.DrawRectangle( 1, 1, iWidth - COMBO_BOX_DROP_BUTTON_BUTTON_WIDTH, iHeight );

	// Set system button face color.
	paintDC.SetPen( wxPen( wxSystemSettings::GetColour( wxSYS_COLOUR_BTNFACE ) ) );

	// Draw edit control.
	paintDC.DrawRectangle( 0, 0, iWidth - COMBO_BOX_DROP_BUTTON_BUTTON_WIDTH, iHeight );

	// Draw drop button.
	clientRect.SetLeft( clientRect.GetRight() - COMBO_BOX_DROP_BUTTON_BUTTON_WIDTH + 1 );
	clientRect.SetWidth( COMBO_BOX_DROP_BUTTON_BUTTON_WIDTH );
	wxRendererNative::Get().DrawComboBoxDropButton( this, paintDC, clientRect );
}

} // namespace GDTEditor
