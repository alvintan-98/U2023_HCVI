#include "GDTCheckBox.h"

#include "wx/renderer.h"
#include "wx/dcclient.h"

namespace GDTEditor
{

GDTCheckBox::GDTCheckBox( wxWindow *a_pParent, wxWindowID a_ID, const wxString &a_strLabel )
: wxControl( a_pParent, a_ID )
, m_strLabel( a_strLabel )
{
	Connect( wxEVT_PAINT, wxPaintEventHandler( GDTCheckBox::OnPaint ) );
	SetWindowStyle( wxBORDER_NONE );
}

GDTCheckBox::~GDTCheckBox()
{
	Disconnect( wxEVT_PAINT, wxPaintEventHandler( GDTCheckBox::OnPaint ) );
}

// Set button label.
void
GDTCheckBox::SetLabel( const wxString &a_strLabel )
{
	m_strLabel = a_strLabel;
	Refresh();
}

// Paint event.
void
GDTCheckBox::OnPaint( wxPaintEvent &/*a_Event*/ )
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

	// Restore old pen and brush.
	paintDC.SetPen( oldPen );
	paintDC.SetBrush( oldBrush );

	wxFont font = paintDC.GetFont();

	// Draw check box.
	wxRendererNative::Get().DrawCheckBox( this, paintDC, wxRect( 0, (clientRect.GetHeight() - CHECK_BOX_SIZE) / 2 + 1,
																 CHECK_BOX_SIZE, CHECK_BOX_SIZE ) );

	// Get drawn text size.
	font.SetPointSize( 10 );
	paintDC.SetFont( font );
	int iTextWidth;
	int iTextHeight;
	paintDC.GetTextExtent( m_strLabel, &iTextWidth, &iTextHeight );

	// Draw text.
	int iTextX = CHECK_BOX_SIZE;
	int iTextY = (clientRect.GetHeight() / 2) - (iTextHeight / 2);
	paintDC.DrawText( m_strLabel, iTextX, iTextY );
}

} // namespace GDTEditor
