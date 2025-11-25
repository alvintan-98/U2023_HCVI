#pragma once

#include "wx/control.h"

namespace GDTEditor
{

class GDTPushButton : public wxControl
{
public:
	GDTPushButton( wxWindow *a_pParent, wxWindowID a_ID, const wxString &a_strLabel = wxEmptyString );
	~GDTPushButton();

	// Set button label.
	void SetLabel( const wxString &a_strLabel );

protected:
	// Paint event.
	void OnPaint( wxPaintEvent &a_Event );

private:
	wxString m_strLabel;
};

} // namespace GDTEditor
