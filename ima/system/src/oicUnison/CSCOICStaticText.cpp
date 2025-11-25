#include "CSCOICStaticText.h"
#if defined(_MSC_VER)
#include <wx/msw/winundef.h>
#endif
#ifdef __WXGTK__
#include "gtk/gtkwidget.h"
#endif

using namespace CSC;
using namespace CSC::OIC;

IMPLEMENT_DYNAMIC_CLASS(OICStaticText, wxControl);

BEGIN_EVENT_TABLE(OICStaticText, wxControl)
	EVT_PAINT(OICStaticText::OnPaint)
	EVT_LEFT_UP(OICStaticText::OnMouseEvent)
END_EVENT_TABLE()

OICStaticText::OICStaticText(wxWindow* parent, wxWindowID id, const wxString& txt,
							 const wxPoint& pos, const wxSize& size, signed int style,
							 const wxString& name, int iMaxCharCount) :
wxControl(parent, id, pos),
m_bState(false),
m_iMaxCharCount(iMaxCharCount)
{
	m_cCheckedBackground = *wxWHITE;
	m_cCheckedForeground = *wxBLACK;

	m_cUnCheckedBackground = parent->GetBackgroundColour();
	m_cUnCheckedForeground = wxColour(125, 125, 125);

	SetLabel(txt);
	SetSize(DoGetBestSize());
}

wxSize OICStaticText::DoGetBestSize() const
{
	// Do not return any arbitrary default value...
	wxASSERT_MSG( m_widget, wxT("OICStaticText::DoGetBestSize called before creation") );

	wxClientDC dc (const_cast<OICStaticText*> (this));
	wxCoord w = 0;
	wxCoord h = 0;
	dc.GetTextExtent( "#", &w, &h );

	return wxSize( w * m_iMaxCharCount, h );
}

void OICStaticText::OnPaint(wxPaintEvent& WXUNUSED(event))
{
	wxPaintDC dc (this);
	wxCoord width = 0, height = 0;

	GetClientSize( &width, &height );

	wxCoord wT = 0;
	wxCoord hT = 0;
	dc.GetTextExtent( GetLabel(), &wT, &hT );

	int x = (width - wT)/2;

	dc.SetBrush(wxBrush(m_bState ? m_cCheckedBackground : m_cUnCheckedBackground));
	dc.SetPen(wxPen(*wxBLACK));
	dc.DrawRectangle(0, 0, width, height);

	dc.SetTextForeground(m_bState ? m_cCheckedForeground : m_cUnCheckedForeground);
	dc.DrawText(GetLabel(), x, 0);
}

void OICStaticText::OnMouseEvent(wxMouseEvent& WXUNUSED(event))
{
	SetValue(!m_bState);

	wxCommandEvent cmdChkBoxEvent( wxEVT_COMMAND_CHECKBOX_CLICKED, GetId() );
	wxPostEvent(GetParent(), cmdChkBoxEvent);
}

void OICStaticText::SetLabel( const wxString& label )
{
	wxControl::SetLabel( label );
	Refresh ();
}

void OICStaticText::SetValue(bool bState)
{
	m_bState = bState;
	Refresh();
}

