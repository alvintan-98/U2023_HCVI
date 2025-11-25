#ifndef _CSC_OIC_PERCENT_BAR_H_

#include <wx/wx.h>

namespace CSC {
namespace OIC {

class PercentBar : public  wxPanel
{
public:
	PercentBar(wxWindow *parent, wxWindowID id, const wxColor& color1,
	  const wxColor& color2 = wxNullColour,
	  const wxPoint& pos = wxDefaultPosition,
	  const wxSize& size = wxDefaultSize,
	  signed int style = 0, const wxString& name = "OICPercentBar");
	virtual ~PercentBar() {}

	void setPercent1(float percent, bool refresh = true) {
		m_percent1 = percent;
		if (refresh) {
			Refresh();
		}
	}
	float getPercent1(){return m_percent1;}

	void setPercent2(float percent, bool refresh = true) {
		m_percent2 = percent;
		if (refresh) {
			Refresh();
		}
	}

	float getPercent2(){return m_percent2;}

	void setColor1(wxColor color1){m_color1 = color1;}
	void setColor2(wxColor color2){m_color2 = color2;}

	wxColor getColor1(){return m_color1;}
	wxColor getColor2(){return m_color2;}

private:
	PercentBar(const PercentBar& source);
	PercentBar& operator=(PercentBar& source);

	void onPaint(wxPaintEvent& event);

	wxColor m_color1;
	wxColor m_color2;
	float m_percent1;
	float m_percent2;

	DECLARE_EVENT_TABLE()
};

} // namespace OIC
} // namespace CSC

#define  _CSC_OIC_PERCENT_BAR_H_
#endif //_CSC_OIC_PERCENT_BAR_H_
