#include "CSCOICPercentBar.h"
#include "CSCOICDefs.h"
#include <string>

using namespace CSC::OIC;

BEGIN_EVENT_TABLE(PercentBar,  wxPanel)
	EVT_PAINT(PercentBar::onPaint)
END_EVENT_TABLE()

PercentBar::PercentBar(wxWindow *parent, wxWindowID id, const wxColor& color1,
 const wxColor& color2, const wxPoint& pos, const wxSize& size, signed int style,
 const wxString& name)
  : wxPanel(parent, id, pos, size, style | wxFULL_REPAINT_ON_RESIZE, name),
	m_color1(color1),
	m_color2(color2),
	m_percent1(0),
	m_percent2(0)
{
	SetBackgroundColour(*wxWHITE);
}

void PercentBar::onPaint(wxPaintEvent& event)
{
	wxPaintDC dc(this);
	wxColor color1;
	float percent1 = 0;
	wxColor color2;
	float percent2 = 0;
	if (m_color2.Ok() == true) {
		if (m_percent1 >= m_percent2) {
			color1 = m_color1;
			percent1 = m_percent1;
			color2 = m_color2;
			percent2 = m_percent2;
		} else {
			color1 = m_color2;
			percent1 = m_percent2;
			color2 = m_color1;
			percent2 = m_percent1;
		}
	} else {
		color1 = m_color1;
		percent1 = m_percent1;
	}
	dc.SetPen(*wxBLACK_PEN);
	dc.SetBrush(*wxTRANSPARENT_BRUSH);
	dc.DrawRectangle(0, 0, GetRect().width, GetRect().height);
	wxPen pen(color1, 1, wxSOLID);
	dc.SetPen(pen);
	if (color2.Ok() == false || (color2.Ok() == true && (m_percent1 > 0 ||
	  m_percent2 > 0))) {
		dc.DrawRectangle(1, 1, GetRect().width - 2, GetRect().height - 2);
	}
	wxCoord width;
	if (percent1 == 100.0) {
		width = GetClientSize().GetWidth() - 4;
	} else {
		width = static_cast<wxCoord>(
		  static_cast<float>(GetClientSize().GetWidth() - 4) *
		  static_cast<float>(percent1 / 100.0));
	}
	if (width > 0) {
		wxPen rectPen1(color1, 1, wxSOLID);
		dc.SetPen(rectPen1);
		wxBrush brush1(color1, wxSOLID);
		dc.SetBrush(brush1);
		dc.DrawRectangle(2, 2, width, GetClientSize().GetHeight() - 4);
		if (color2.Ok() == true && percent2 > 0) {
			wxPen rectPen2(color2, 1, wxSOLID);
			dc.SetPen(rectPen2);
			wxBrush brush2(color2, wxSOLID);
			dc.SetBrush(brush2);
			width = static_cast<wxCoord>(
			  static_cast<float>(GetClientSize().GetWidth() - 4) *
			  static_cast<float>(percent2 / 100.0));
			dc.DrawRectangle(2, 4, width, GetClientSize().GetHeight() - 8);
		}
	}
	if (IsEnabled() == false) {
		dc.SetLogicalFunction(wxAND);
		wxPen offPen(offColor, 1, wxSOLID);
		dc.SetPen(offPen);
		wxBrush offBrush(offColor, wxSOLID);
		dc.SetBrush(offBrush);
		dc.DrawRectangle(0, 0, GetRect().width, GetRect().height);
	}
}

