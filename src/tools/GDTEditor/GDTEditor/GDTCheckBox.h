#pragma once

#include "wx/control.h"

namespace GDTEditor
{

#define CHECK_BOX_SIZE			23

class GDTCheckBox : public wxControl
{
public:
	GDTCheckBox( wxWindow *a_pParent, wxWindowID a_ID, const wxString &a_strLabel = wxEmptyString );
	~GDTCheckBox();

	// Set button label.
	void SetLabel( const wxString &a_strLabel );

protected:
	// Paint event.
	void OnPaint( wxPaintEvent &a_Event );

private:
	wxString m_strLabel;
};

} // namespace GDTEditor
