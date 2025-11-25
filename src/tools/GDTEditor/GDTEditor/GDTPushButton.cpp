#include "GDTPushButton.h"

#include "wx/renderer.h"
#include "wx/dcclient.h"

namespace GDTEditor
{

GDTPushButton::GDTPushButton( wxWindow *a_pParent, wxWindowID a_ID, const wxString &a_strLabel )
: wxControl( a_pParent, a_ID )
, m_strLabel( a_strLabel )
{
	Connect( wxEVT_PAINT, wxPaintEventHandler( GDTPushButton::OnPaint ) );
	SetWindowStyle( wxBORDER_NONE );
}

GDTPushButton::~GDTPushButton()
{
	Disconnect( wxEVT_PAINT, wxPaintEventHandler( GDTPushButton::OnPaint ) );
}

// Set button label.
void
GDTPushButton::SetLabel( const wxString &a_strLabel )
{
	m_strLabel = a_strLabel;
	Refresh();
}

// Paint event.
void
GDTPushButton::OnPaint( wxPaintEvent &/*a_Event*/ )
{
	wxPaintDC paintDC( this );
	wxRect clientRect = GetClientRect();

	wxFont font = paintDC.GetFont();

	// Draw button.
	wxRendererNative::Get().DrawPushButton( this, paintDC, clientRect );

	// Get drawn text size.
	font.SetPointSize( 8 );
	paintDC.SetFont( font );
	int iTextWidth;
	int iTextHeight;
	paintDC.GetTextExtent( m_strLabel, &iTextWidth, &iTextHeight );

	// Draw text.
	int iTextX = (clientRect.GetWidth() / 2) - (iTextWidth / 2);
	int iTextY = (clientRect.GetHeight() / 2) - (iTextHeight / 2);
	paintDC.DrawText( m_strLabel, iTextX, iTextY );
}

} // namespace GDTEditor
