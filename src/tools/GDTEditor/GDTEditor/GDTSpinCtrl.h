#pragma once

#include "GDTEditorDefinitions.h"

#include "wx/control.h"

#include "string"
#include "vector"

namespace GDTEditor
{

#define CHECK_BOX_SIZE				23

class GDTSpinCtrl : public wxControl
{
	enum Active_Button{ no_activated, up_activated, down_activated };

public:
	GDTSpinCtrl( wxWindow *a_pParent, wxWindowID a_ID );
	~GDTSpinCtrl();

	// Sets and gets current text in spin text.
	void SetText( const wxString &a_strText );
	// Get coordinates of functional area.
	wxRect GetFunctionalArea();

	// Function to set GDT control in control edit mode.
	void SetControlEditMode( bool a_bEditMode = true, const wxPoint &a_Point =
							 wxPoint( (int)INCORRECT_POINT_COORD, (int)INCORRECT_POINT_COORD ) );

	// Sets simulation enums and separate them in container.
	void SetSimulationEnums( const std::string &a_strSimulationEnums );

	// Functions to process mouse and keyboard events.
	void OnMouseDown( wxMouseEvent &a_Event );
	void OnMouseUp( wxMouseEvent &a_Event );
	void OnKeyDown( wxKeyEvent &a_Event );
	void OnKeyUp( wxKeyEvent &a_Event );

/*
	// Process focus lost event.
	void OnKillFocus( wxFocusEvent &a_Event );
*/

protected:
	// Paint event.
	void OnPaint( wxPaintEvent &a_Event );

	// Following functions should process mouse and key actions.
	void MousePressed( const wxPoint &a_Coords );
	void MouseReleased();
	void KeyPressed( Active_Button a_Button );
	void KeyReleased();

	// Set new simulation text.
	bool SetNewSimulationText();

protected:
	// Current text in spin edit text.
	wxString m_strText;

	// Check if control in edit mode.
	bool m_bInEditMode;

	// Active button checker.
	Active_Button m_ActiveButton;

	// Simulation strings container.
	SimulationEnumsCont_t m_SimulationEnumsCont;

	// Current simulation index.
	SimulationEnumsContIter_t m_CurrentPos;

	// Refreshed rect.
	wxRect m_RefreshedRect;
};

} // namespace GDTEditor
