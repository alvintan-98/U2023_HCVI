#ifndef _CSC_OIC_STATIC_TEXT_H_

#include <wx/wx.h>

namespace CSC {
namespace OIC {

class OICStaticText : public wxControl
{
public:
	DECLARE_DYNAMIC_CLASS(OICStaticText);

	OICStaticText() {}

	OICStaticText (wxWindow* parent, wxWindowID id, const wxString& txt,
				   const wxPoint& pos = wxDefaultPosition,
				   const wxSize& size = wxDefaultSize, signed int style = 0,
				   const wxString& name = wxPanelNameStr, int iMaxCharCount = 4);

	wxSize DoGetBestSize() const;
	void OnPaint(wxPaintEvent& event);
	void OnMouseEvent(wxMouseEvent& event);
	void SetLabel( const wxString& label );

	bool IsChecked() { return m_bState; }
	bool GetValue() { return m_bState; }
	void SetValue(bool bState);

	void SetCheckedBackgroundColour(const wxColour& colour) { m_cCheckedBackground = colour;}
	const wxColour& getCheckedBackgroundColour() { return m_cCheckedBackground; }

	void SetUnCheckedBackgroundColour(const wxColour& colour) { m_cUnCheckedBackground = colour;}
	const wxColour& getUnCheckedBackgroundColour() { return m_cUnCheckedBackground; }

	void SetCheckedForegroundColour(const wxColour& colour) { m_cCheckedForeground = colour;}
	const wxColour& getCheckedForegroundColour() { return m_cCheckedForeground; }

	void SetUnCheckedForegroundColour(const wxColour& colour) { m_cUnCheckedForeground = colour;}
	const wxColour& getUnCheckedForegroundColour() { return m_cUnCheckedForeground; }

private:
	bool m_bState;
	wxColour m_cCheckedBackground;
	wxColour m_cUnCheckedBackground;
	wxColour m_cCheckedForeground;
	wxColour m_cUnCheckedForeground;
	int m_iMaxCharCount;

	DECLARE_EVENT_TABLE();
};

} // namespace OIC
} // namespace CSC

#define  _CSC_OIC_STATIC_TEXT_H_
#endif //_CSC_OIC_STATIC_TEXT_H_
