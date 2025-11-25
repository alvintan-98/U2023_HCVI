#pragma once

#include "GDTEditorDefinitions.h"

#include "wx/combo.h"
#include "wx/textctrl.h"
/*
#include "wx/bitmap.h"
*/
#include "wx/renderer.h"

namespace GDTEditor
{

class WorkingAreaWindow;

class GDTComboCtrl : public wxComboCtrl/*, public GDTEditableControl*/
{
public:
	GDTComboCtrl( wxWindow *a_pParent, wxWindowID a_ID,
				  const wxString &a_strValue = GDT_EMPTY_WX_STRING,
				  const wxPoint &a_Pos = wxDefaultPosition,
				  const wxSize &a_Size = wxDefaultSize,
				  signed int a_Style = 0, const wxValidator &a_Validator = wxDefaultValidator,
				  const wxString &a_strName = _("comboCtrl") );
	~GDTComboCtrl();

	void DoSetPopupControl( wxComboPopup *a_pPopup );
	void DoShowPopup( const wxRect &a_Rect, int a_Flags );

/*
	wxBitmap* getBitmap()
	{
		return m_pBitmap;
	}
*/

protected:
/*
	// Virtual drawing function.
	void OnDraw( wxPaintEvent &a_Event );
*/

	// Process mouse events from controls.
	void OnMouseLeftButtonDownFromCntrl( wxMouseEvent &a_Event );
	void OnMouseLeftButtonUpFromCntrl( wxMouseEvent &a_Event );
	void OnMouseMotionFromCntrl( wxMouseEvent &a_Event );

	// Process key events from controls.
	void OnKeyDownFromCntrl( wxKeyEvent &a_Event );
	void OnKeyUpFromCntrl( wxKeyEvent &a_Event );

	// Convert coordinates to working area.
	void setConvertedCoordsInEvent( wxControl *a_pControl,
									WorkingAreaWindow *a_pWorkingArea,
									wxMouseEvent &a_Event ) const;
/*
protected:
	wxBitmap *m_pBitmap;
*/
};

} // namespace GDTEditor
