#pragma once

#include "wx/control.h"

namespace GDTEditor
{

#define COMBO_BOX_DROP_BUTTON_BUTTON_WIDTH			18

class GDTComboCntrl : public wxControl
{
public:
	GDTComboCntrl( wxWindow *a_pParent, wxWindowID a_ID );
	~GDTComboCntrl();

	// Sets and gets current text in combo box.
	void SetText( const wxString &a_strText );
	// Get coordinates of functional area.
	wxRect GetFunctionalArea();

protected:
	// Paint event.
	void OnPaint( wxPaintEvent &a_Event );

protected:
	// Current text in combo edit box.
	wxString m_strText;
};

} // namespace GDTEditor
