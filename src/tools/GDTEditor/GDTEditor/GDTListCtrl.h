#pragma once

#include "GDTEditorDefinitions.h"

#include "wx/control.h"

namespace GDTEditor
{

class GDTListCtrl : public wxControl
{
	enum ScrollBarsDrawing{no_scroll, vertical_scroll, horizontal_scroll, both_scrolls};

public:
	GDTListCtrl( wxWindow *a_pParent, wxWindowID a_ID );
	~GDTListCtrl();

	// Sets simulation enums.
	void SetSimulationEnums( const std::string &a_strSimulateEnums );

protected:
	// Paint event.
	void OnPaint( wxPaintEvent &a_Event );

	// Resize event.
	void OnSize( wxSizeEvent &a_Event );

	// Check which scroll bar should be drawn based on simulate enums string.
	void CheckScrollsDrawing();

private:
	// Checker to draw scroll bars.
	ScrollBarsDrawing m_DrawScrollBars;

	// Simulation strings container.
	SimulationEnumsCont_t m_SimulationEnumsCont;

	// Simulation strings size.
	int m_iSimStringsWidth;
	int m_iSimStringsHeight;
};

} // namespace GDTEditor
